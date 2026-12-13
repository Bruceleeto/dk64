// Dreamcast backend for the shared F3DEX2 renderer (linux/gfx/gfx.c, gfx_tmem.c): the same display-list
// interpreter as the Linux port, drawing with the PVR where Linux uses GL (gfx_gl.c, gfx_fb.c, gfx_combiner.c).
//
// Basic for now:
// - One PVR scene per graphics task, drawn into the screen. Images the game draws offscreen (the colour
//   image isn't screen-sized) are skipped, and so are CPU reads and writes of the frame (the photo, wipes, blur).
// - Three lists, as DKR does: solid polygons go to the opaque list, alpha-tested cut-outs to punch-through and
//   blended ones to translucent. The opaque list is open for the whole task and written straight to the TA through
//   the store queues (direct rendering); the other two are saved and sent at the task's end (DK64 mixes them
//   throughout a frame). Autosort is off: within a list polygons draw in the game's order.
// - The colour combiner becomes per-vertex colours: (a - b) * c + d is worked out per vertex as K * texel + L
//   (PVR base and offset colours). Exact for the usual modes (shade, prim, texture times shade or prim).
// - No fog, scissor, mipmaps or frame interpolation.
#include "gfx.h"
#include "profile.h"
#include <kos.h>
#include <malloc.h>
#include <stdio.h>
#include <math.h>

#define SCREEN_W 640.0f
#define SCREEN_H 480.0f

extern u32 gPortViWidth;

static int sReady;
static int sInScene;     // a PVR scene is open (begun by the first draw of a task into the screen)
static int sTargetOn;    // the colour image is the screen
static int sTargetDepth; // the colour image is the depth buffer (its clears)
static float sScaleX = 2.0f, sScaleY = 2.0f; // N64 pixels to screen pixels

// ---------------------------------------------------------------- saved lists

enum { L_OP, L_PT, L_TR, L_COUNT };
static const pvr_list_t sListId[L_COUNT] = { PVR_LIST_OP_POLY, PVR_LIST_PT_POLY, PVR_LIST_TR_POLY };
#define BLK_MAX (1024 * 1024 / 32) // 1 MB of headers and vertices per list
static u8 *sBlk[L_COUNT];          // 32-byte blocks (a header or a vertex), 32-aligned
static u32 sBlkCount[L_COUNT], sBlkCap[L_COUNT];
static int sList;           // the list the current header went to
static int sListFull;       // a block didn't fit: drop the rest of that polygon strip (saved lists only)
static int sCulling = PVR_CULLING_NONE;   // the next header's (strips only)
static pvr_poly_hdr_t sHdrLast[3];        // the last header sent to each list this scene
static int sHdrValid[3];
static u32 sHdrSent; // headers sent (sendHeader), so a direct triangle knows whether its own is still the last

// the next block of the current list; NULL when the list is full
static void *blkNext(void) {
    int l = sList;
    if (sBlkCount[l] == sBlkCap[l]) {
        u32 cap = sBlkCap[l] ? sBlkCap[l] * 2 : 4096;
        u8 *n;
        if (cap > BLK_MAX || (n = memalign(32, cap * 32)) == NULL) {
            return NULL;
        }
        if (sBlk[l] != NULL) {
            memcpy(n, sBlk[l], sBlkCount[l] * 32);
            free(sBlk[l]);
        }
        sBlk[l] = n;
        sBlkCap[l] = cap;
    }
    return sBlk[l] + 32 * sBlkCount[l]++;
}

// The next 32 bytes of the current list, and done with them: the opaque list's go straight to the TA (pvr_dr), the
// others' to their saved list. Out of room in a saved list: the strip ends at the last vertex saved, the rest is
// dropped (into sSink).
static pvr_vertex_t sSink __attribute__((aligned(32)));

static inline void *blkOut(void) {
    void *b;
    if (sList == L_OP) {
        return pvr_dr_target();
    }
    if (!sListFull && (b = blkNext()) != NULL) {
        return b;
    }
    if (!sListFull && sBlkCount[sList] > 0) {
        ((pvr_vertex_t *)(sBlk[sList] + 32 * (sBlkCount[sList] - 1)))->flags = PVR_CMD_VERTEX_EOL;
    }
    sListFull = 1;
    return &sSink;
}

static inline void blkDone(void *b) {
    if (sList == L_OP) {
        pvr_dr_commit(b);
    }
}

// ---------------------------------------------------------------- textures

typedef struct {
    u64 key;
    u32 w, h;
    pvr_ptr_t vram;
    u16 pw, ph; // power-of-two size in video memory (the image is at its top left)
    int fmt;
} TexEntry;

#define TEX_MAX 2048
#define TEX_SLOTS 4096
static TexEntry sTex[TEX_MAX];
static int sTexCount;
static u16 sTexHash[TEX_SLOTS]; // index + 1; 0 is empty
static int sTexFlush;           // video memory or the table ran out: free everything before the next scene

static u32 sTexGen = 1; // goes up when every texture is dropped: a TexEntry kept from before is gone

static void texFlush(void) {
    int i;
    for (i = 0; i < sTexCount; i++) {
        pvr_mem_free(sTex[i].vram);
    }
    sTexCount = 0;
    memset(sTexHash, 0, sizeof sTexHash);
    sTexFlush = 0;
    sTexGen++;
}

static u32 texSlot(u64 key, u32 w, u32 h) {
    u64 x = key ^ ((u64)w << 40) ^ ((u64)h << 20);
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdull;
    x ^= x >> 33;
    return (u32)x & (TEX_SLOTS - 1);
}

static u32 pot(u32 v) {
    u32 p = 8;
    while (p < v) {
        p <<= 1;
    }
    return p;
}

static TexEntry *texUpload(const GfxTexImage *img, u32 slot) {
    TexEntry *e;
    u32 pw = pot(img->width), ph = pot(img->height), x, y;
    int opaque = 1;
    u16 *buf;
    pvr_ptr_t vram;

    if (pw > 1024 || ph > 1024) {
        return NULL;
    }
    for (x = 0; x < img->width * img->height; x++) {
        if (img->rgba[x * 4 + 3] != 0xFF) {
            opaque = 0;
            break;
        }
    }
    vram = pvr_mem_malloc(pw * ph * 2);
    if (vram == NULL) {
        sTexFlush = 1;
        return NULL;
    }
    buf = memalign(32, pw * ph * 2);
    if (buf == NULL) {
        pvr_mem_free(vram);
        return NULL;
    }
    // past the image's right and bottom edges the edge texels repeat, so clamped and filtered edges look right
    for (y = 0; y < ph; y++) {
        const u8 *row = img->rgba + (y < img->height ? y : img->height - 1) * img->width * 4;
        for (x = 0; x < pw; x++) {
            const u8 *p = row + (x < img->width ? x : img->width - 1) * 4;
            buf[y * pw + x] = opaque ? (u16)(((p[0] >> 3) << 11) | ((p[1] >> 2) << 5) | (p[2] >> 3))
                                     : (u16)(((p[3] >> 4) << 12) | ((p[0] >> 4) << 8) | ((p[1] >> 4) << 4) | (p[2] >> 4));
        }
    }
    pvr_txr_load_ex(buf, vram, pw, ph, PVR_TXRLOAD_16BPP); // twiddles
    free(buf);
    e = &sTex[sTexCount];
    e->key = img->key;
    e->w = img->width;
    e->h = img->height;
    e->vram = vram;
    e->pw = (u16)pw;
    e->ph = (u16)ph;
    e->fmt = (opaque ? PVR_TXRFMT_RGB565 : PVR_TXRFMT_ARGB4444) | PVR_TXRFMT_TWIDDLED;
    sTexHash[slot] = (u16)(++sTexCount);
    return e;
}

// ---------------------------------------------------------------- pre-converted textures

// tools/pc_textures.c converts captured textures as texUpload does (rebuild pc/textures.bin when texUpload
// changes): on a miss, one found there is copied to video memory as it is, with no decode or twiddle
#ifndef PC_TEX_PATH
#define PC_TEX_PATH "/pc/textures.bin"
#endif

typedef struct {
    u32 keyLo, keyHi;
    u16 w, h, pw, ph;
    u32 flags, offset;
} PackTex;

static FILE *sPackFile;
static PackTex *sPackTex;
static u32 sPackTexCount;
static u16 *sPackBuf; // one texture's texels on their way to video memory

static void packOpen(void) {
    u32 head[4], i, most = 0;
    sPackFile = fopen(PC_TEX_PATH, "rb");
    if (sPackFile == NULL) {
        return;
    }
    if (fread(head, 4, 4, sPackFile) != 4 || memcmp(head, "DKTX", 4) != 0 || head[1] != 1 ||
        (sPackTex = malloc(head[2] * sizeof *sPackTex)) == NULL ||
        fread(sPackTex, sizeof *sPackTex, head[2], sPackFile) != head[2]) {
        fclose(sPackFile);
        sPackFile = NULL;
        return;
    }
    for (i = 0; i < head[2]; i++) { // the buffer fits the largest texture in the pack, not the largest possible
        if ((u32)sPackTex[i].pw * sPackTex[i].ph * 2 > most) {
            most = (u32)sPackTex[i].pw * sPackTex[i].ph * 2;
        }
    }
    if ((sPackBuf = memalign(32, most)) == NULL) {
        fclose(sPackFile);
        sPackFile = NULL;
        return;
    }
    sPackTexCount = head[2];
}

static const PackTex *packFind(u64 key, u32 w, u32 h) {
    u32 lo = 0, hi = sPackTexCount;
    while (lo < hi) {
        u32 mid = (lo + hi) / 2;
        const PackTex *p = &sPackTex[mid];
        u64 k = ((u64)p->keyHi << 32) | p->keyLo;
        int c = k != key ? (k < key ? -1 : 1) : p->w != w ? (p->w < w ? -1 : 1) : p->h != h ? (p->h < h ? -1 : 1) : 0;
        if (c == 0) {
            return p;
        }
        if (c < 0) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return NULL;
}

static TexEntry *texFromPack(const GfxTexImage *img, u32 slot) {
    const PackTex *p = sPackFile != NULL ? packFind(img->key, img->width, img->height) : NULL;
    u32 bytes;
    pvr_ptr_t vram;
    TexEntry *e;
    if (p == NULL) {
        return NULL;
    }
    bytes = (u32)p->pw * p->ph * 2;
    vram = pvr_mem_malloc(bytes);
    if (vram == NULL) {
        sTexFlush = 1;
        return NULL;
    }
    if (fseek(sPackFile, p->offset, SEEK_SET) != 0 || fread(sPackBuf, 1, bytes, sPackFile) != bytes) {
        pvr_mem_free(vram);
        return NULL;
    }
    pvr_txr_load(sPackBuf, vram, bytes);
    e = &sTex[sTexCount];
    e->key = img->key;
    e->w = img->width;
    e->h = img->height;
    e->vram = vram;
    e->pw = p->pw;
    e->ph = p->ph;
    e->fmt = (p->flags & 1 ? PVR_TXRFMT_RGB565 : PVR_TXRFMT_ARGB4444) | PVR_TXRFMT_TWIDDLED;
    sTexHash[slot] = (u16)(++sTexCount);
    return e;
}

// the tile's texture in video memory, decoded and uploaded on a miss; NULL when empty or out of room
static TexEntry *texFor(const GfxState *st, int tile) {
    GfxTexImage img;
    TexEntry *e;
    u32 slot;
    if (!gfxTmemKey(st, tile & 7, &img)) {
        return NULL;
    }
    for (slot = texSlot(img.key, img.width, img.height);; slot = (slot + 1) & (TEX_SLOTS - 1)) {
        if (sTexHash[slot] == 0) {
            break;
        }
        e = &sTex[sTexHash[slot] - 1];
        if (e->key == img.key && e->w == img.width && e->h == img.height) {
            return e;
        }
    }
    if (sTexCount == TEX_MAX) {
        sTexFlush = 1;
        return NULL;
    }
    {
        unsigned prof = PROF_ENTER(TexLoad);
        PROF_COUNT(TexLoads, 1);
        if ((e = texFromPack(&img, slot)) == NULL && gfxTmemDecode(st, tile & 7, &img)) {
            e = texUpload(&img, slot);
        }
        PROF_LEAVE(prof);
        return e;
    }
}

// ---------------------------------------------------------------- colour combiner, per vertex

// a value as K * texel + L (texel: the texture's colour in that channel)
typedef struct {
    float k, l;
} Lin;

static Lin lin(float k, float l) {
    Lin r;
    r.k = k;
    r.l = l;
    return r;
}

// The combiner's inputs, as indices into a pool: what doesn't change per vertex is set once per state (combPrepare),
// so a vertex only fills in its shade and runs the arithmetic
enum { P_TEX, P_ZERO, P_ONE, P_PRIM, P_ENV = P_PRIM + 4, P_LOD = P_ENV + 4, P_SHADE, P_COMB = P_SHADE + 4, P_COUNT = P_COMB + 4 };

static int colorIn(int slot, int v, int ch) {
    switch (v) {
    case 0: return P_COMB + ch;
    case 1: case 2: return P_TEX;
    case 3: return P_PRIM + ch;
    case 4: return P_SHADE + ch;
    case 5: return P_ENV + ch;
    }
    switch (slot) {
    case 0: return v == 6 ? P_ONE : P_ZERO;
    case 2:
        switch (v) {
        case 7: return P_COMB + 3;
        case 8: case 9: return P_ONE; // texel alpha as a colour factor: taken as 1 (decal lerps show the texture)
        case 10: return P_PRIM + 3;
        case 11: return P_SHADE + 3;
        case 12: return P_ENV + 3;
        case 14: return P_LOD;
        }
        return P_ZERO;
    case 3: return v == 6 ? P_ONE : P_ZERO;
    }
    return P_ZERO;
}

static int alphaIn(int slot, int v) {
    if (slot == 2 && v == 0) {
        return P_ZERO; // LOD fraction
    }
    if (slot == 2 && v == 6) {
        return P_LOD;
    }
    switch (v) {
    case 0: return P_COMB + 3;
    case 1: case 2: return P_TEX;
    case 3: return P_PRIM + 3;
    case 4: return P_SHADE + 3;
    case 5: return P_ENV + 3;
    case 6: return P_ONE;
    }
    return P_ZERO;
}

// (a - b) * c + d, with texel * texel taken as texel
static Lin combine(Lin a, Lin b, Lin c, Lin d) {
    Lin s = lin(a.k - b.k, a.l - b.l), r;
    r.k = s.k * c.k + s.k * c.l + s.l * c.k + d.k;
    r.l = s.l * c.l + d.l;
    return r;
}

static struct {
    u32 hi, lo, prim, env;
    u8 cycles, lod, valid;
    u8 src[2][4][4]; // [cycle][channel, alpha last][a b c d]
    Lin pool[P_COUNT];
} sComb;

static void combPrepare(const GfxState *st) {
    u32 prim, env;
    int cycles = ((st->otherH >> G_MDSFT_CYCLETYPE) & 3) == 1 ? 2 : 1, cy, ch, i;
    memcpy(&prim, st->prim, 4);
    memcpy(&env, st->env, 4);
    if (sComb.valid && sComb.hi == st->combineHi && sComb.lo == st->combineLo && sComb.prim == prim &&
        sComb.env == env && sComb.lod == st->primLodFrac && sComb.cycles == cycles) {
        return;
    }
    sComb.valid = 1;
    sComb.hi = st->combineHi;
    sComb.lo = st->combineLo;
    sComb.prim = prim;
    sComb.env = env;
    sComb.lod = st->primLodFrac;
    sComb.cycles = cycles;
    for (cy = 0; cy < cycles; cy++) {
        u32 hi = st->combineHi, lo = st->combineLo;
        int a, b, c, d, aa, ab, ac, ad;
        if (cy == 0) {
            a = (hi >> 20) & 0xF; c = (hi >> 15) & 0x1F; aa = (hi >> 12) & 7; ac = (hi >> 9) & 7;
            b = (lo >> 28) & 0xF; d = (lo >> 15) & 7; ab = (lo >> 12) & 7; ad = (lo >> 9) & 7;
        } else {
            a = (hi >> 5) & 0xF; c = hi & 0x1F; aa = (lo >> 21) & 7; ac = (lo >> 18) & 7;
            b = (lo >> 24) & 0xF; d = (lo >> 6) & 7; ab = (lo >> 3) & 7; ad = lo & 7;
        }
        for (ch = 0; ch < 3; ch++) {
            sComb.src[cy][ch][0] = colorIn(0, a, ch);
            sComb.src[cy][ch][1] = colorIn(1, b, ch);
            sComb.src[cy][ch][2] = colorIn(2, c, ch);
            sComb.src[cy][ch][3] = colorIn(3, d, ch);
        }
        sComb.src[cy][3][0] = alphaIn(0, aa);
        sComb.src[cy][3][1] = alphaIn(1, ab);
        sComb.src[cy][3][2] = alphaIn(2, ac);
        sComb.src[cy][3][3] = alphaIn(3, ad);
    }
    sComb.pool[P_TEX] = lin(1, 0);
    sComb.pool[P_ZERO] = lin(0, 0);
    sComb.pool[P_ONE] = lin(0, 1);
    for (i = 0; i < 4; i++) {
        sComb.pool[P_PRIM + i] = lin(0, st->prim[i] / 255.0f);
        sComb.pool[P_ENV + i] = lin(0, st->env[i] / 255.0f);
    }
    sComb.pool[P_LOD] = lin(0, st->primLodFrac / 255.0f);
}

static float clamp01(float v) {
    return v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
}

// through int: float to unsigned goes through double on the SH-4
static inline u32 argb(float r, float g, float b, float a) {
    return ((u32)(int)(clamp01(a) * 255.0f) << 24) | ((u32)(int)(clamp01(r) * 255.0f) << 16) |
           ((u32)(int)(clamp01(g) * 255.0f) << 8) | (u32)(int)(clamp01(b) * 255.0f);
}

// base (times the texel) and offset colours for one vertex; *usesTex when the result depends on the texel
// IN*A_FOG + MEM*(1-A_FOG): props fading out near their draw distance (the Training Grounds' climbable trees) put the
// fade in the fog colour's alpha. 1: alpha = fog alpha; 2 (2-cycle, after IN*A_IN + MEM*(1-A)): alpha *= fog alpha.
// Set by drawMode for the vertexColors calls of the same draw (gfx_gl.c's fogAlpha).
static int sFogAlpha;

// the combiner's output for one shade, per channel (alpha last) as K * texel + L
static void combEval(const GfxState *st, const float shade[4], Lin comb[4]) {
    Lin *pool = sComb.pool;
    int i, cy;
    combPrepare(st);
    for (i = 0; i < 4; i++) {
        pool[P_SHADE + i] = lin(0, shade[i]);
        pool[P_COMB + i] = lin(0, 0);
    }
    for (cy = 0; cy < sComb.cycles; cy++) {
        Lin out[4];
        for (i = 0; i < 4; i++) {
            const u8 *x = sComb.src[cy][i];
            out[i] = combine(pool[x[0]], pool[x[1]], pool[x[2]], pool[x[3]]);
        }
        memcpy(pool + P_COMB, out, sizeof out);
    }
    memcpy(comb, pool + P_COMB, 4 * sizeof *comb);
}

// base (times the texel) and offset colours from the combiner's output (sFogAlpha as drawMode set it); forceTex: the
// polygon shows its texture whatever this vertex's K, so pack it that way
static void colPack(const GfxState *st, const Lin comb[4], u32 *base, u32 *offset, int *usesTex, int forceTex) {
    *usesTex = comb[0].k != 0.0f || comb[1].k != 0.0f || comb[2].k != 0.0f || comb[3].k != 0.0f;
    if (*usesTex || forceTex) {
        // alpha: the PVR only multiplies the texel's by the base, so the base takes K + L
        *base = argb(comb[0].k, comb[1].k, comb[2].k, comb[3].k + comb[3].l);
        *offset = argb(comb[0].l, comb[1].l, comb[2].l, 0.0f);
    } else {
        *base = argb(comb[0].l, comb[1].l, comb[2].l, comb[3].l);
        *offset = 0;
    }
    if (sFogAlpha) {
        // the PVR multiplies the texel's alpha by the base's: with a texture, 1 can only scale it too
        u32 a = sFogAlpha == 1 ? st->fog[3] : ((*base >> 24) * st->fog[3] + 127) / 255;
        *base = (*base & 0xFFFFFFu) | (a << 24);
    }
}

static void vertexColors(const GfxState *st, const float shade[4], u32 *base, u32 *offset, int *usesTex) {
    Lin comb[4];
    combEval(st, shade, comb);
    colPack(st, comb, base, offset, usesTex, 0);
}

// ---------------------------------------------------------------- polygon headers

typedef struct {
    int blend, cutout, zcmp, zupd, decal, linear;
} DrawMode;

static void drawMode(const GfxState *st, int forRect, DrawMode *m) {
    u32 cyc = (st->otherH >> G_MDSFT_CYCLETYPE) & 3, om = st->otherL, blend1 = om >> 16;
    int lastCycleShift = cyc == 1 ? 0 : 2;
    u32 bp = (blend1 >> (12 + lastCycleShift)) & 3, ba = (blend1 >> (8 + lastCycleShift)) & 3;
    u32 bm = (blend1 >> (4 + lastCycleShift)) & 3, bb = (blend1 >> (0 + lastCycleShift)) & 3;
    int alphaTest = (om & 3) == G_AC_THRESHOLD || (om & 3) == G_AC_DITHER ||
                    ((om & ALPHA_CVG_SEL) && (om & CVG_X_ALPHA) && !(om & FORCE_BL));
    // IN*A_IN + MEM*(1-A) under FORCE_BL, as gfx_gl.c; alpha-tested ones without it are punch-through cut-outs
    m->blend = (om & FORCE_BL) && bp == G_BL_CLR_IN && bm == G_BL_CLR_MEM && bb == G_BL_1MA && cyc < 2 &&
               (ba == G_BL_A_IN || ba == G_BL_A_FOG);
    m->cutout = alphaTest && !m->blend;
    sFogAlpha = 0;
    if (m->blend && ba == G_BL_A_FOG) {
        u32 fp = (blend1 >> 12) & 3, fa = (blend1 >> 8) & 3, m1 = (blend1 >> 6) & 3, b1 = (blend1 >> 2) & 3;
        sFogAlpha = cyc == 1 && fp == G_BL_CLR_IN && fa == G_BL_A_IN && m1 == G_BL_CLR_MEM && b1 == G_BL_1MA ? 2 : 1;
    }
    if (cyc >= 2) {
        m->zcmp = m->zupd = 0;
    } else {
        m->zcmp = (om & Z_CMP) && ((st->geometry & G_ZBUFFER) || forRect);
        m->zupd = (om & Z_UPD) != 0;
    }
    m->decal = (om & ZMODE_DEC) == ZMODE_DEC;
    m->linear = (st->otherH & (3u << G_MDSFT_TEXTFILT)) != G_TF_POINT;
}

static void beginScene(void) {
    if (sInScene) {
        return;
    }
    {
        unsigned prof = PROF_ENTER(Wait);
        pvr_wait_ready();
        PROF_LEAVE(prof);
    }
    if (sTexFlush) {
        texFlush(); // the last scene is drawn, so nothing uses the textures now
    }
    pvr_scene_begin();
    pvr_list_begin(PVR_LIST_OP_POLY); // open until the task ends: its polygons go straight to the TA
    sBlkCount[L_OP] = sBlkCount[L_PT] = sBlkCount[L_TR] = 0;
    sHdrValid[L_OP] = sHdrValid[L_PT] = sHdrValid[L_TR] = 0;
    sListFull = 0;
    sInScene = 1;
}

// a header for the current list, unless it's the one that list was sent last
static void sendHeader(int l, const pvr_poly_hdr_t *hdr) {
    const u32 *a = (const u32 *)hdr;
    u32 *h;
    sList = l;
    if (sHdrValid[l]) {
        const u32 *b = (const u32 *)&sHdrLast[l];
        if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3] && a[4] == b[4] && a[5] == b[5] &&
            a[6] == b[6] && a[7] == b[7]) {
            return;
        }
    }
    if (l != L_OP && sListFull) {
        return;
    }
    h = blkOut();
    sHdrSent++;
    PROF_COUNT(Headers, 1);
    h[0] = a[0];
    h[1] = a[1];
    h[2] = a[2];
    h[3] = a[3];
    h[4] = a[4];
    h[5] = a[5];
    h[6] = a[6];
    h[7] = a[7];
    blkDone(h);
    memcpy(&sHdrLast[l], hdr, sizeof *hdr);
    sHdrValid[l] = 1;
}

static int headerList(const DrawMode *m) {
    return m->blend ? L_TR : m->cutout ? L_PT : L_OP;
}

static void compileHeader(const DrawMode *m, const TexEntry *t, const GfxTile *tile, int specular,
                          pvr_poly_hdr_t *out) {
    pvr_poly_cxt_t cxt;
    pvr_list_t list = sListId[headerList(m)];
    if (t != NULL) {
        pvr_poly_cxt_txr(&cxt, list, t->fmt, t->pw, t->ph, t->vram,
                         m->linear ? PVR_FILTER_BILINEAR : PVR_FILTER_NEAREST);
        cxt.txr.env = PVR_TXRENV_MODULATEALPHA;
        if (tile != NULL) {
            int flipU = (tile->cms & G_TX_MIRROR) && !(tile->cms & G_TX_CLAMP);
            int flipV = (tile->cmt & G_TX_MIRROR) && !(tile->cmt & G_TX_CLAMP);
            // a padded image can't repeat: clamp it
            int clampU = (tile->cms & G_TX_CLAMP) || t->w != t->pw;
            int clampV = (tile->cmt & G_TX_CLAMP) || t->h != t->ph;
            cxt.txr.uv_flip = flipU && flipV ? PVR_UVFLIP_UV : flipU ? PVR_UVFLIP_U : flipV ? PVR_UVFLIP_V : PVR_UVFLIP_NONE;
            cxt.txr.uv_clamp = clampU && clampV ? PVR_UVCLAMP_UV : clampU ? PVR_UVCLAMP_U : clampV ? PVR_UVCLAMP_V
                                                                                              : PVR_UVCLAMP_NONE;
        }
    } else {
        pvr_poly_cxt_col(&cxt, list);
    }
    cxt.gen.culling = sCulling; // gfx.c culls triangles as the RSP does; strips are left to the PVR
    cxt.gen.specular = specular;
    // the blend each list needs is its default
    // the PVR's depth is 1/w: nearer is greater
    cxt.depth.comparison = !m->zcmp ? PVR_DEPTHCMP_ALWAYS : m->decal ? PVR_DEPTHCMP_GEQUAL : PVR_DEPTHCMP_GREATER;
    // KOS copies this into the hardware bit, which means "don't write depth": use the named values (ENABLE is 0)
    cxt.depth.write = m->zupd ? PVR_DEPTHWRITE_ENABLE : PVR_DEPTHWRITE_DISABLE;
    pvr_poly_compile(out, &cxt);
}

static void submitHeader(const DrawMode *m, const TexEntry *t, const GfxTile *tile, int specular) {
    pvr_poly_hdr_t hdr;
    compileHeader(m, t, tile, specular, &hdr);
    sendHeader(headerList(m), &hdr);
}

typedef struct {
    float x, y, z, u, v;
    u32 base, offset;
} ScrVtx;

// ---------------------------------------------------------------- scissor
// The PVR clips only to whole 32-pixel tiles, so the game's scissor (G_SETSCISSOR: letterbox bars, the DK TV frame,
// split screens) is done here, on screen-space polygons and rectangles. Screen pixels; x1/y1 exclusive.
static float sClip[4];
static int sClipOn;

// a scissor over the whole screen is left to the PVR, which clips to it anyway
static void setClip(const GfxState *st) {
    static s32 last[4] = { -1, -1, -1, -1 };
    static float lastSx, lastSy;
    s32 x0 = st->scissor[0], y0 = st->scissor[1], x1 = st->scissor[2], y1 = st->scissor[3];
    if (x0 == last[0] && y0 == last[1] && x1 == last[2] && y1 == last[3] && sScaleX == lastSx && sScaleY == lastSy) {
        return;
    }
    last[0] = x0;
    last[1] = y0;
    last[2] = x1;
    last[3] = y1;
    lastSx = sScaleX;
    lastSy = sScaleY;
    sClip[0] = x0 * sScaleX;
    sClip[1] = y0 * sScaleY;
    sClip[2] = x1 * sScaleX;
    sClip[3] = y1 * sScaleY;
    sClipOn = x1 > x0 && y1 > y0 &&
              !(sClip[0] <= 0.0f && sClip[1] <= 0.0f && sClip[2] >= SCREEN_W && sClip[3] >= SCREEN_H);
}

static u32 lerpArgb(u32 a, u32 b, float f) {
    u32 o = 0;
    int sh;
    for (sh = 0; sh < 32; sh += 8) {
        float ca = (float)((a >> sh) & 0xFF), cb = (float)((b >> sh) & 0xFF);
        o |= (u32)(int)(ca + (cb - ca) * f + 0.5f) << sh;
    }
    return o;
}

// z is 1/w: it and u*z, v*z are linear on screen, so u and v stay perspective-correct
static void lerpScr(ScrVtx *o, const ScrVtx *a, const ScrVtx *b, float f) {
    float z = a->z + (b->z - a->z) * f;
    o->x = a->x + (b->x - a->x) * f;
    o->y = a->y + (b->y - a->y) * f;
    if (z != 0.0f) {
        o->u = (a->u * a->z + (b->u * b->z - a->u * a->z) * f) / z;
        o->v = (a->v * a->z + (b->v * b->z - a->v * a->z) * f) / z;
    } else {
        o->u = a->u + (b->u - a->u) * f;
        o->v = a->v + (b->v - a->v) * f;
    }
    o->z = z;
    o->base = lerpArgb(a->base, b->base, f);
    o->offset = lerpArgb(a->offset, b->offset, f);
}

// one edge: keep the side where sign * (coord - lim) >= 0
static int clipEdge(const ScrVtx *in, int n, ScrVtx *out, int axisY, float lim, float sign) {
    int i, m = 0;
    for (i = 0; i < n; i++) {
        const ScrVtx *a = &in[i], *b = &in[(i + 1) % n];
        float da = sign * ((axisY ? a->y : a->x) - lim), db = sign * ((axisY ? b->y : b->x) - lim);
        if (da >= 0.0f) {
            out[m++] = *a;
        }
        if ((da >= 0.0f) != (db >= 0.0f)) {
            lerpScr(&out[m++], a, b, da / (da - db));
        }
    }
    return m;
}

// a convex polygon (up to 4 vertices) against the scissor; out holds up to 8; returns the vertex count
static int clipScissor(const ScrVtx *in, int n, ScrVtx *out) {
    ScrVtx t[8];
    int i, inside = 1;
    if (!sClipOn) {
        memcpy(out, in, n * sizeof *in);
        return n;
    }
    for (i = 0; i < n; i++) {
        if (in[i].x < sClip[0] || in[i].x > sClip[2] || in[i].y < sClip[1] || in[i].y > sClip[3]) {
            inside = 0;
        }
    }
    if (inside) {
        memcpy(out, in, n * sizeof *in);
        return n;
    }
    n = clipEdge(in, n, t, 0, sClip[0], 1.0f);
    n = clipEdge(t, n, out, 0, sClip[2], -1.0f);
    n = clipEdge(out, n, t, 1, sClip[1], 1.0f);
    return clipEdge(t, n, out, 1, sClip[3], -1.0f);
}

static void submitVertex(const ScrVtx *s, int last);

// a convex polygon as one strip: 0 1 n-1 2 n-2 ...
static void submitPoly(const ScrVtx *p, int n) {
    int lo = 1, hi = n - 1, k;
    submitVertex(&p[0], 0);
    for (k = 1; k < n; k++) {
        submitVertex(&p[(k & 1) ? lo++ : hi--], k == n - 1);
    }
}

static void submitVertex(const ScrVtx *s, int last) {
    pvr_vertex_t *v = blkOut();
    v->flags = last ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
    v->x = s->x;
    v->y = s->y;
    v->z = s->z;
    v->u = s->u;
    v->v = s->v;
    v->argb = s->base;
    v->oargb = s->offset;
    blkDone(v);
}

// ---------------------------------------------------------------- triangles

typedef struct {
    float x, y, z, w, s, t;
    float c[4];
} ClipVtx;

static void lerpVtx(ClipVtx *o, const ClipVtx *a, const ClipVtx *b, float f) {
    int i;
    o->x = a->x + (b->x - a->x) * f;
    o->y = a->y + (b->y - a->y) * f;
    o->z = a->z + (b->z - a->z) * f;
    o->w = a->w + (b->w - a->w) * f;
    o->s = a->s + (b->s - a->s) * f;
    o->t = a->t + (b->t - a->t) * f;
    for (i = 0; i < 4; i++) {
        o->c[i] = a->c[i] + (b->c[i] - a->c[i]) * f;
    }
}

// the near plane (z >= -w, as GL clips); returns the polygon's vertex count (0, 3 or 4)
static int clipNear(const ClipVtx *in, ClipVtx *out) {
    int i, n = 0;
    for (i = 0; i < 3; i++) {
        const ClipVtx *a = &in[i], *b = &in[(i + 1) % 3];
        float da = a->z + a->w, db = b->z + b->w;
        if (da >= 0.0f) {
            out[n++] = *a;
        }
        if ((da >= 0.0f) != (db >= 0.0f)) {
            lerpVtx(&out[n++], a, b, da / (da - db));
        }
    }
    return n;
}

static void toScreen(const GfxState *st, const ClipVtx *c, const TexEntry *t, const float *uvScale, ScrVtx *s,
                     int *usesTex) {
    float iw = 1.0f / c->w;
    s->x = (c->x * iw + 1.0f) * 0.5f * SCREEN_W;
    s->y = (1.0f - c->y * iw) * 0.5f * SCREEN_H;
    s->z = iw;
    if (t != NULL) {
        s->u = (c->s * uvScale[0] - uvScale[2]) / t->pw;
        s->v = (c->t * uvScale[1] - uvScale[3]) / t->ph;
    } else {
        s->u = s->v = 0.0f;
    }
    vertexColors(st, c->c, &s->base, &s->offset, usesTex);
}

static void tileScale(const GfxTile *t, float *p) {
    p[0] = t->shifts == 0 ? 1.0f : t->shifts <= 10 ? 1.0f / (float)(1 << t->shifts) : (float)(1 << (16 - t->shifts));
    p[1] = t->shiftt == 0 ? 1.0f : t->shiftt <= 10 ? 1.0f / (float)(1 << t->shiftt) : (float)(1 << (16 - t->shiftt));
    p[2] = t->uls / 4.0f;
    p[3] = t->ult / 4.0f;
}

// the texture the combiner reads (TEXEL0's tile, or the next one if only TEXEL1 is used); NULL for none
static TexEntry *texForDraw(const GfxState *st, int tile, const GfxTile **tileOut, float *uvScale) {
    TexEntry *t = texFor(st, tile);
    *tileOut = &st->tiles[tile & 7];
    tileScale(*tileOut, uvScale);
    return t;
}

void gfxBackendDrawTriangles(const GfxState *st, const GfxVtx *v, u32 count) {
    DrawMode m;
    const GfxTile *tile = NULL;
    TexEntry *t = NULL;
    float uvScale[4] = { 1, 1, 0, 0 };
    u32 i;
    int hdrTex = -1, hdrSpec = -1;
    unsigned prof;
    if (!sTargetOn || count < 3) {
        return;
    }
    beginScene();
    prof = PROF_ENTER(Triangles);
    PROF_COUNT(TrianglesSlow, count / 3);
    setClip(st);
    drawMode(st, 0, &m);
    if (st->texOn) {
        t = texForDraw(st, st->texTile, &tile, uvScale);
    }
    for (i = 0; i + 2 < count; i += 3) {
        ClipVtx in[3], poly[4];
        ScrVtx s[4], c[8];
        int n, k, tex = 0, spec = 0, useTex;
        for (k = 0; k < 3; k++) {
            const GfxVtx *g = &v[i + k];
            in[k].x = g->x;
            in[k].y = g->y;
            in[k].z = g->z;
            in[k].w = g->w;
            in[k].s = g->s;
            in[k].t = g->t;
            in[k].c[0] = g->r;
            in[k].c[1] = g->g;
            in[k].c[2] = g->b;
            in[k].c[3] = g->a;
        }
        n = clipNear(in, poly);
        if (n < 3) {
            continue;
        }
        for (k = 0; k < n; k++) {
            toScreen(st, &poly[k], t, uvScale, &s[k], &useTex);
            tex |= useTex;
            spec |= s[k].offset != 0;
        }
        tex = tex && t != NULL;
        if (!tex) {
            // no texture to read: the texel is white, base + offset
            for (k = 0; k < n; k++) {
                u32 b = s[k].base, o = s[k].offset, c = b & 0xFF000000u;
                int sh;
                for (sh = 0; sh < 24; sh += 8) {
                    u32 x = ((b >> sh) & 0xFF) + ((o >> sh) & 0xFF);
                    c |= (x > 0xFF ? 0xFF : x) << sh;
                }
                s[k].base = c;
                s[k].offset = 0;
            }
            spec = 0;
        }
        if ((n = clipScissor(s, n, c)) < 3) {
            continue;
        }
        if (tex != hdrTex || spec != hdrSpec) {
            submitHeader(&m, tex ? t : NULL, tile, spec);
            hdrTex = tex;
            hdrSpec = spec;
        }
        submitPoly(c, n);
    }
    PROF_LEAVE(prof);
}

int gGfxBackendStrips = 1;

// ---------------------------------------------------------------- converted strips
// As DKR's native models: what a strip's state comes to (its header, texture, and the combiner as a formula in the
// shade) is worked out once and kept under gfx.c's stateId, so a corner costs its screen position, two multiply-adds
// for the texture coordinates and the formula for its colour.

// The combiner's K and L per channel as a linear function of the shade: X = X0 + sum over j of dX[j] * shade[j].
// Most combiners are; one that isn't (shade times shade alpha) runs the combiner per corner.
typedef struct {
    float k0[4], l0[4], dk[4][4], dl[4][4]; // [channel][shade component]
    u8 linear, diagonal;                   // diagonal: channel c depends on shade c only
    u8 anyK, anyL;                         // some K (the texel shows) / some colour L (an offset) can be non-zero
} ColForm;

typedef struct {
    // what a corner reads first, in reach of a short displacement
    float uMul, vMul, uAdd, vAdd;
    u32 colAnd, colOr;     // COL_SHADE: base = shade & colAnd | colOr
    u32 cBase, cOff;       // COL_CONST
    u8 colKind;            // COL_*: how a corner's colours come from its shade
    u8 tex, spec;          // the strips show the texture; with an offset colour
    u8 fogAlpha, culling, list, liveTex;
    u32 stateId, texGen, tmemGen;
    DrawMode m;
    TexEntry *t;
    const GfxTile *tile;
    float uvScale[4];
    ColForm f;
    u8 hdrOk;              // which of hdr[] are compiled: bit tex * 2 + spec
    pvr_poly_hdr_t hdr[4]; // [tex * 2 + spec]
} StateBake;

#define STATE_BAKES 1024
static StateBake sStateBake[STATE_BAKES];

static void colForm(const GfxState *st, ColForm *f) {
    static const float test[2][4] = { { 0.3f, 0.6f, 0.9f, 0.45f }, { 1.0f, 1.0f, 1.0f, 1.0f } };
    Lin c0[4], cj[4], ct[4];
    float zero[4] = { 0, 0, 0, 0 };
    int c, j, i;
    combEval(st, zero, c0);
    for (c = 0; c < 4; c++) {
        f->k0[c] = c0[c].k;
        f->l0[c] = c0[c].l;
    }
    for (j = 0; j < 4; j++) {
        float e[4] = { 0, 0, 0, 0 };
        e[j] = 1.0f;
        combEval(st, e, cj);
        for (c = 0; c < 4; c++) {
            f->dk[c][j] = cj[c].k - c0[c].k;
            f->dl[c][j] = cj[c].l - c0[c].l;
        }
    }
    f->linear = 1;
    for (i = 0; i < 2 && f->linear; i++) {
        combEval(st, test[i], ct);
        for (c = 0; c < 4; c++) {
            float k = f->k0[c], l = f->l0[c];
            for (j = 0; j < 4; j++) {
                k += f->dk[c][j] * test[i][j];
                l += f->dl[c][j] * test[i][j];
            }
            if (fabsf(k - ct[c].k) > 1e-4f || fabsf(l - ct[c].l) > 1e-4f) {
                f->linear = 0;
            }
        }
    }
    f->diagonal = 1;
    f->anyK = f->anyL = 0;
    for (c = 0; c < 4; c++) {
        f->anyK |= f->k0[c] != 0.0f;
        f->anyL |= c < 3 && f->l0[c] != 0.0f;
        for (j = 0; j < 4; j++) {
            f->diagonal &= j == c || (f->dk[c][j] == 0.0f && f->dl[c][j] == 0.0f);
            f->anyK |= f->dk[c][j] != 0.0f;
            f->anyL |= c < 3 && f->dl[c][j] != 0.0f;
        }
    }
    if (!f->linear) {
        f->anyK = f->anyL = 1; // decided per corner: assume both
    }
}

enum { COL_SLOW, COL_SHADE, COL_CONST };

static void cornerColors(const GfxState *st, const StateBake *e, const float s[4], int tex, u32 *base, u32 *offset);

// what the strips under this state show, and how their corners' colours come (stateBake, and when the texture changes)
static void stateColors(const GfxState *st, StateBake *e) {
    const ColForm *f = &e->f;
    int c, j, shade = f->linear, flat = f->linear;
    e->tex = f->anyK && e->t != NULL;
    e->spec = e->tex && f->anyL;
    for (c = 0; c < 4; c++) {
        for (j = 0; j < 4; j++) {
            float one = j == c ? 1.0f : 0.0f;
            flat &= f->dk[c][j] == 0.0f && f->dl[c][j] == 0.0f;
            // with the texture: K is the shade, L nothing; without: the PVR's colour is K + L, the shade
            shade &= e->tex ? f->dk[c][j] == one && f->dl[c][j] == 0.0f : f->dk[c][j] + f->dl[c][j] == one;
        }
        shade &= e->tex ? f->k0[c] == 0.0f && f->l0[c] == 0.0f : f->k0[c] + f->l0[c] == 0.0f;
    }
    if (flat) {
        static const float zero[4] = { 0, 0, 0, 0 };
        sFogAlpha = e->fogAlpha;
        cornerColors(st, e, zero, e->tex, &e->cBase, &e->cOff);
        e->colKind = COL_CONST;
    } else if (shade && e->fogAlpha != 2) {
        e->colKind = COL_SHADE;
        e->colAnd = e->fogAlpha ? 0x00FFFFFFu : 0xFFFFFFFFu;
        e->colOr = e->fogAlpha ? (u32)st->fog[3] << 24 : 0;
    } else {
        e->colKind = COL_SLOW;
    }
}

static void stateTexture(const GfxState *st, StateBake *e) {
    TexEntry *t = texForDraw(st, st->texTile, &e->tile, e->uvScale);
    if (t != e->t) {
        e->t = t;
        e->hdrOk = 0;
    }
    if (t != NULL) {
        e->uMul = e->uvScale[0] / t->pw;
        e->vMul = e->uvScale[1] / t->ph;
        e->uAdd = -e->uvScale[2] / t->pw;
        e->vAdd = -e->uvScale[3] / t->ph;
    } else {
        e->uMul = e->vMul = e->uAdd = e->vAdd = 0.0f;
    }
    e->tmemGen = gGfxTmemGen;
}

static StateBake *stateBake(const GfxState *st, u32 stateId) {
    StateBake *e = &sStateBake[stateId & (STATE_BAKES - 1)];
    if (e->stateId == stateId && e->texGen == sTexGen) {
        if (e->liveTex && e->tmemGen != gGfxTmemGen) {
            stateTexture(st, e); // TMEM's texture: it can change without the state changing
            stateColors(st, e);
        }
        sFogAlpha = e->fogAlpha;
        return e;
    }
    PROF_COUNT(StateBakes, 1);
    e->stateId = stateId;
    e->texGen = sTexGen;
    drawMode(st, 0, &e->m);
    e->fogAlpha = sFogAlpha;
    e->list = headerList(&e->m);
    e->t = NULL;
    e->tile = NULL;
    e->uMul = e->vMul = e->uAdd = e->vAdd = 0.0f;
    e->liveTex = 0;
    e->hdrOk = 0;
    if (st->texOn) {
        const GfxTile *tt = &st->tiles[st->texTile & 7];
        stateTexture(st, e);
        e->liveTex = !(tt->natKey[0] | tt->natKey[1]);
    }
    // the N64's front faces turn anticlockwise on screen: G_CULL_BACK takes the clockwise ones
    e->culling = (st->geometry & G_CULL_BACK) ? PVR_CULLING_CW : (st->geometry & G_CULL_FRONT) ? PVR_CULLING_CCW
                                                                                              : PVR_CULLING_NONE;
    colForm(st, &e->f);
    stateColors(st, e);
    sFogAlpha = e->fogAlpha;
    return e;
}

static const pvr_poly_hdr_t *stateHeader(StateBake *e, int tex, int spec) {
    int i = tex * 2 + spec;
    if (!(e->hdrOk & (1 << i))) {
        sCulling = e->culling;
        compileHeader(&e->m, tex ? e->t : NULL, e->tile, spec, &e->hdr[i]);
        sCulling = PVR_CULLING_NONE;
        e->hdrOk |= 1 << i;
    }
    return &e->hdr[i];
}

// a corner's base and offset colours; tex: the strip shows its texture (else the texel is white: base + offset)
static void cornerColors(const GfxState *st, const StateBake *e, const float s[4], int tex, u32 *base, u32 *offset) {
    const ColForm *f = &e->f;
    Lin comb[4];
    int c, useTex;
    if (!f->linear) {
        combEval(st, s, comb);
    } else if (f->diagonal) {
        for (c = 0; c < 4; c++) {
            comb[c].k = f->k0[c] + f->dk[c][c] * s[c];
            comb[c].l = f->l0[c] + f->dl[c][c] * s[c];
        }
    } else {
        for (c = 0; c < 4; c++) {
            comb[c].k = f->k0[c] + f->dk[c][0] * s[0] + f->dk[c][1] * s[1] + f->dk[c][2] * s[2] + f->dk[c][3] * s[3];
            comb[c].l = f->l0[c] + f->dl[c][0] * s[0] + f->dl[c][1] * s[1] + f->dl[c][2] * s[2] + f->dl[c][3] * s[3];
        }
    }
    colPack(st, comb, base, offset, &useTex, tex);
    if (!tex) {
        u32 b = *base, o = *offset, x = b & 0xFF000000u;
        int sh;
        for (sh = 0; sh < 24; sh += 8) {
            u32 y = ((b >> sh) & 0xFF) + ((o >> sh) & 0xFF);
            x |= (y > 0xFF ? 0xFF : y) << sh;
        }
        *base = x;
        *offset = 0;
    }
}

static u32 sSlowOffset; // cornerSlow's offset colour

// a corner's base colour (its offset in sSlowOffset) through the combiner: what COL_SHADE and COL_CONST don't cover
static u32 __attribute__((noinline)) cornerSlow(const GfxState *st, const StateBake *e, u32 argb) {
    float sh[4] = { ((argb >> 16) & 0xFF) * (1.0f / 255.0f), ((argb >> 8) & 0xFF) * (1.0f / 255.0f),
                    (argb & 0xFF) * (1.0f / 255.0f), (argb >> 24) * (1.0f / 255.0f) };
    u32 base;
    cornerColors(st, e, sh, e->tex, &base, &sSlowOffset);
    return base;
}

// a PVR vertex in eight stores, from its end (as DKR's nat_vertex_put: the SH-4 has no displacement for fmov)
static inline void vertexPut(pvr_vertex_t *vt, u32 flags, float x, float y, float z, float u, float v, u32 argb,
                             u32 oargb) {
    u8 *top = (u8 *)vt + 32;
    __asm__ __volatile__("mov.l %[oargb], @-%[p]\n\t"
                         "mov.l %[argb], @-%[p]\n\t"
                         "fmov.s %[v], @-%[p]\n\t"
                         "fmov.s %[u], @-%[p]\n\t"
                         "fmov.s %[z], @-%[p]\n\t"
                         "fmov.s %[y], @-%[p]\n\t"
                         "fmov.s %[x], @-%[p]\n\t"
                         "mov.l %[flags], @-%[p]"
                         : [p] "+r"(top), "+m"(*vt)
                         : [oargb] "r"(oargb), [argb] "r"(argb), [v] "f"(v), [u] "f"(u), [z] "f"(z), [y] "f"(y),
                           [x] "f"(x), [flags] "r"(flags));
}

// one corner, as the PVR takes it, into the current list
static inline void cornerOut(const GfxState *st, const StateBake *e, const GfxPoint *q, u32 flags) {
    u32 base, offset;
    pvr_vertex_t *o;
    if (e->colKind == COL_SHADE) {
        base = (q->argb & e->colAnd) | e->colOr;
        offset = 0;
    } else if (e->colKind == COL_CONST) {
        base = e->cBase;
        offset = e->cOff;
    } else {
        base = cornerSlow(st, e, q->argb);
        offset = sSlowOffset;
    }
    o = blkOut();
    vertexPut(o, flags, q->x, q->y, q->z, q->u * e->uMul + e->uAdd, q->v * e->vMul + e->vAdd, base, offset);
    blkDone(o);
}

static inline int outsideClip(const GfxPoint *q) {
    return q->x < sClip[0] || q->x > sClip[2] || q->y < sClip[1] || q->y > sClip[3];
}

// the strips of a batch: corners index pt (bad: behind the near plane or outside the scissor). Each strip goes out
// as runs of good triangles, each one PVR strip; a run starting at an odd triangle repeats its first corner, so that
// the PVR's alternating winding lines up with the strip's. The bad triangles go to skip[], for the caller.
static u32 emitStrips(const GfxState *st, StateBake *e, const GfxPoint *pt, const u8 *bad, const u16 *corner, u32 nc,
                      u32 *skip) {
    u32 k, ns = 0, start;
    sendHeader(e->list, stateHeader(e, e->tex, e->spec));
    for (start = 0; start < nc;) {
        u32 end = start, n, run = 0xFFFFFFFF;
        while (end < nc && !(corner[end] & GFX_CORNER_END)) {
            end++;
        }
        n = end + 1 - start; // corners start .. end
        for (k = 0; k + 2 < n + 1; k++) {
            int good = k + 2 < n && !bad[corner[start + k] & 0x7FFF] && !bad[corner[start + k + 1] & 0x7FFF] &&
                       !bad[corner[start + k + 2] & 0x7FFF];
            if (good && run == 0xFFFFFFFF) {
                run = k;
            } else if (!good && run != 0xFFFFFFFF) {
                u32 first = (run & 1) ? run - 1 : run, last = k + 1, j; // triangles run .. k - 1
                if (sListFull && e->list != L_OP) {
                    return ns;
                }
                for (j = first; j <= last; j++) {
                    cornerOut(st, e, &pt[corner[start + (j < run ? run : j)] & 0x7FFF],
                              j == last ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX);
                }
                PROF_COUNT(StripPvrVertices, last + 1 - first);
                run = 0xFFFFFFFF;
            }
            if (!good && k + 2 < n) {
                skip[ns++] = (start + k) | ((k & 1) ? GFX_SKIP_ODD : 0);
            }
        }
        start = end + 1;
    }
    return ns;
}

static u32 packArgb(float r, float g, float b, float a) {
    return ((u32)(int)(clamp01(a) * 255.0f + 0.5f) << 24) | ((u32)(int)(clamp01(r) * 255.0f + 0.5f) << 16) |
           ((u32)(int)(clamp01(g) * 255.0f + 0.5f) << 8) | (u32)(int)(clamp01(b) * 255.0f + 0.5f);
}

u32 gfxBackendDrawBatch(const GfxState *st, u32 stateId, const GfxVtx *v, u32 nv, const u16 *corner, u32 nc,
                        u32 *skip) {
    static GfxPoint pt[GFX_BATCH_VERTS];
    static u8 bad[GFX_BATCH_VERTS];
    StateBake *e;
    u32 k, ns;
    if (!sTargetOn || nv > GFX_BATCH_VERTS) {
        return 0;
    }
    beginScene();
    setClip(st);
    e = stateBake(st, stateId);
    unsigned prof = PROF_ENTER(BatchVertsPvr);
    for (k = 0; k < nv; k++) {
        const GfxVtx *c = &v[k];
        GfxPoint *o = &pt[k];
        float iw;
        if (c->z + c->w < 0.0f) {
            bad[k] = 1;
            continue;
        }
        iw = 1.0f / c->w;
        o->x = (c->x * iw + 1.0f) * 0.5f * SCREEN_W;
        o->y = (1.0f - c->y * iw) * 0.5f * SCREEN_H;
        o->z = iw;
        o->u = c->s;
        o->v = c->t;
        o->argb = packArgb(c->r, c->g, c->b, c->a);
        bad[k] = sClipOn && outsideClip(o);
    }
    PROF_ENTER(BatchCorners);
    ns = emitStrips(st, e, pt, bad, corner, nc, skip);
    PROF_LEAVE(prof);
    return ns;
}

// N64 pixels of the colour image to the PVR's (gfx.c puts its vertices there)
void gfxBackendScreenMap(u32 cimgWidth, float *ax, float *bx, float *ay) {
    float fbW = (float)(int)(cimgWidth ? cimgWidth : 320);
    *ax = SCREEN_W / (fbW * gGfxTargetWide);
    *bx = 0.5f * SCREEN_W * (1.0f - 1.0f / gGfxTargetWide);
    *ay = SCREEN_H / (fbW * 0.75f);
}

// One triangle as it comes, as OoT's port draws: its header only when the state changed since the last one sent,
// then its three corners as one PVR strip. A corner outside the scissor leaves it to gfxBackendDrawTriangles (0).
int gGfxBackendDirect = 1;

int gfxBackendTri(const GfxState *st, u32 stateId, const GfxPoint *a, const GfxPoint *b, const GfxPoint *c) {
    static StateBake *e;
    static u32 lastId, lastTexGen, lastSent = 0xFFFFFFFF;
    if (!sTargetOn) {
        return 0;
    }
    beginScene();
    setClip(st);
    if (stateId != lastId || sTexGen != lastTexGen || e == NULL || (e->liveTex && e->tmemGen != gGfxTmemGen)) {
        e = stateBake(st, stateId);
        lastId = stateId;
        lastTexGen = sTexGen;
        lastSent = 0xFFFFFFFF;
    } else {
        sFogAlpha = e->fogAlpha;
    }
    if (sClipOn && (outsideClip(a) || outsideClip(b) || outsideClip(c))) {
        return 0;
    }
    if (lastSent != sHdrSent || sList != e->list) {
        sendHeader(e->list, stateHeader(e, e->tex, e->spec));
        lastSent = sHdrSent;
    }
    if (sListFull && e->list != L_OP) {
        return 1;
    }
    if (e->list == L_OP && e->colKind == COL_SHADE) {
        // the usual case, its values in registers: three stores to the TA through the store queues
        const GfxPoint *q[3] = { a, b, c };
        float um = e->uMul, vm = e->vMul, ua = e->uAdd, va = e->vAdd;
        u32 cand = e->colAnd, cor = e->colOr, sq = pvr_dr_addr;
        int k;
        for (k = 0; k < 3; k++) {
            const GfxPoint *r = q[k];
            pvr_vertex_t *o;
            sq ^= 32;
            o = (pvr_vertex_t *)sq;
            vertexPut(o, k == 2 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX, r->x, r->y, r->z, r->u * um + ua, r->v * vm + va,
                      (r->argb & cand) | cor, 0);
            pvr_dr_commit(o);
        }
        pvr_dr_addr = sq;
    } else {
        cornerOut(st, e, a, PVR_CMD_VERTEX);
        cornerOut(st, e, b, PVR_CMD_VERTEX);
        cornerOut(st, e, c, PVR_CMD_VERTEX_EOL);
    }
    PROF_COUNT(TrisDirect, 1);
    return 1;
}

// A converted list's strips straight from its vertices, as DKR's models: each corner is written to the PVR from its
// vertex (screen position as the RSP left it, the state's texture coordinates and colours).
int gGfxBackendPoints = 1;

u32 gfxBackendDrawPoints(const GfxState *st, u32 stateId, const GfxPoint *p, u32 np, const u16 *corner, u32 nc,
                         u32 *skip) {
    static u8 bad[GFX_BATCH_VERTS];
    StateBake *e;
    u32 k, ns, clipAll = GFX_CLIP_OUT;
    if (!sTargetOn || np > GFX_BATCH_VERTS) {
        return 0;
    }
    for (k = 0; k < nc; k++) {
        if ((corner[k] & 0x7FFF) >= np) {
            return 0; // not this list's: models.bin is wrong
        }
    }
    beginScene();
    setClip(st);
    e = stateBake(st, stateId);
    unsigned prof = PROF_ENTER(BatchVertsPvr);
    for (k = 0; k < np; k++) {
        clipAll &= p[k].clip;
        bad[k] = (p[k].clip & GFX_CLIP_NODIRECT) || (sClipOn && outsideClip(&p[k]));
    }
    if (clipAll != 0) {
        PROF_LEAVE(prof);
        return 0; // all off one side of the view
    }
    PROF_ENTER(BatchCorners);
    ns = emitStrips(st, e, p, bad, corner, nc, skip);
    PROF_LEAVE(prof);
    return ns;
}

// ---------------------------------------------------------------- rectangles

// screen-space quad (N64 pixels); z is 1/w for the depth compare
static void quad(const DrawMode *m, const TexEntry *t, const GfxTile *tile, float ulx, float uly, float lrx, float lry,
                 const float *u, const float *v, u32 base, u32 offset, float z) {
    ScrVtx s[4];
    int k;
    float x0 = ulx * sScaleX, y0 = uly * sScaleY, x1 = lrx * sScaleX, y1 = lry * sScaleY;
    float cx0 = x0, cy0 = y0, cx1 = x1, cy1 = y1, xs[4], ys[4], fx[4], fy[4];
    if (sClipOn) {
        cx0 = x0 > sClip[0] ? x0 : sClip[0];
        cy0 = y0 > sClip[1] ? y0 : sClip[1];
        cx1 = x1 < sClip[2] ? x1 : sClip[2];
        cy1 = y1 < sClip[3] ? y1 : sClip[3];
        if (cx1 <= cx0 || cy1 <= cy0) {
            return;
        }
    }
    xs[0] = xs[2] = cx0;
    xs[1] = xs[3] = cx1;
    ys[0] = ys[1] = cy0;
    ys[2] = ys[3] = cy1;
    for (k = 0; k < 4; k++) {
        fx[k] = x1 > x0 ? (xs[k] - x0) / (x1 - x0) : 0.0f;
        fy[k] = y1 > y0 ? (ys[k] - y0) / (y1 - y0) : 0.0f;
    }
    submitHeader(m, t, tile, offset != 0);
    for (k = 0; k < 4; k++) {
        // the corners' u, v (ul ur ll lr) at the clipped corner
        s[k].x = xs[k];
        s[k].y = ys[k];
        s[k].z = z;
        s[k].u = u != NULL ? (u[0] + (u[1] - u[0]) * fx[k]) + ((u[2] + (u[3] - u[2]) * fx[k]) - (u[0] + (u[1] - u[0]) * fx[k])) * fy[k] : 0.0f;
        s[k].v = v != NULL ? (v[0] + (v[1] - v[0]) * fx[k]) + ((v[2] + (v[3] - v[2]) * fx[k]) - (v[0] + (v[1] - v[0]) * fx[k])) * fy[k] : 0.0f;
        s[k].base = base;
        s[k].offset = offset;
        submitVertex(&s[k], k == 3);
    }
}

void gfxBackendFillRect(const GfxState *st, float ulx, float uly, float lrx, float lry) {
    u32 cyc = (st->otherH >> G_MDSFT_CYCLETYPE) & 3;
    DrawMode m;
    static const float zero[4] = { 0, 0, 0, 0 };
    u32 base, offset;
    int useTex;
    setClip(st);
    if (sTargetDepth) {
        if (cyc == 3 && sInScene) {
            // a depth clear mid-frame: an invisible full-screen quad that writes the far depth
            memset(&m, 0, sizeof m);
            m.zupd = 1;
            m.blend = 1;
            quad(&m, NULL, NULL, ulx, uly, lrx, lry, NULL, NULL, 0, 0, 0.00001f);
        }
        return;
    }
    if (!sTargetOn) {
        return;
    }
    beginScene();
    if (cyc == 3) {
        u16 c = (u16)(st->fillColor >> 16);
        memset(&m, 0, sizeof m);
        quad(&m, NULL, NULL, ulx, uly, lrx, lry, NULL, NULL,
             0xFF000000u | ((u32)(((c >> 11) & 0x1F) * 255 / 31) << 16) | ((u32)(((c >> 6) & 0x1F) * 255 / 31) << 8) |
                 (u32)(((c >> 1) & 0x1F) * 255 / 31),
             0, 0.00001f);
        return;
    }
    // rectangles have no shade: a SHADE input reads 0
    drawMode(st, 1, &m);
    vertexColors(st, zero, &base, &offset, &useTex);
    if (useTex) {
        base = (base & 0xFF000000u) | (offset & 0xFFFFFFu); // no texture: the texel reads 0
    }
    quad(&m, NULL, NULL, ulx, uly, lrx, lry, NULL, NULL, base, 0, (st->otherL & G_ZS_PRIM) ? 1.0f : 0.00001f);
}

void gfxBackendTexRect(const GfxState *st, int tile, float ulx, float uly, float lrx, float lry, float s, float t,
                       float dsdx, float dtdy, int flip) {
    static const float zero[4] = { 0, 0, 0, 0 };
    DrawMode m;
    TexEntry *e;
    const GfxTile *ti;
    float uvScale[4], s1, t1, u[4], v[4];
    u32 base, offset, cyc = (st->otherH >> G_MDSFT_CYCLETYPE) & 3;
    int useTex, k;
    if (!sTargetOn) {
        return;
    }
    beginScene();
    setClip(st);
    drawMode(st, 1, &m);
    e = texForDraw(st, tile, &ti, uvScale);
    if (cyc == 2) {
        // copy mode: the texel as it is
        base = 0xFFFFFFFFu;
        offset = 0;
        useTex = 1;
    } else {
        vertexColors(st, zero, &base, &offset, &useTex);
    }
    s1 = s + dsdx * (flip ? (lry - uly) : (lrx - ulx));
    t1 = t + dtdy * (flip ? (lrx - ulx) : (lry - uly));
    if (!flip) {
        float ss[4] = { s, s1, s, s1 }, tt[4] = { t, t, t1, t1 };
        memcpy(u, ss, sizeof u);
        memcpy(v, tt, sizeof v);
    } else {
        float ss[4] = { s, s, s1, s1 }, tt[4] = { t, t1, t, t1 };
        memcpy(u, ss, sizeof u);
        memcpy(v, tt, sizeof v);
    }
    if (e == NULL || !useTex) {
        quad(&m, NULL, NULL, ulx, uly, lrx, lry, NULL, NULL, base, 0, 0.00001f);
        return;
    }
    for (k = 0; k < 4; k++) {
        u[k] = (u[k] * uvScale[0] - uvScale[2]) / e->pw;
        v[k] = (v[k] * uvScale[1] - uvScale[3]) / e->ph;
    }
    quad(&m, e, ti, ulx, uly, lrx, lry, u, v, base, offset, (st->otherL & G_ZS_PRIM) ? 1.0f : 0.00001f);
}

// ---------------------------------------------------------------- tasks, images, present

void gfxGlEnter(void) {
}

void gfxGlLeave(void) {
}

void gfxBackendInit(void) {
    pvr_init_params_t params = {
        // OP, OP_MOD, TR, TR_MOD, PT
        { PVR_BINSIZE_32, PVR_BINSIZE_0, PVR_BINSIZE_32, PVR_BINSIZE_0, PVR_BINSIZE_32 },
        1024 * 1024, // vertex buffer
        0,           // no DMA: the store queues
        0,           // no FSAA
        1,           // autosort off: polygons draw in submission order
        3,           // OPB overflow count
        0,
    };
    if (sReady) {
        return;
    }
    pvr_init(&params);
    pvr_set_bg_color(0.0f, 0.0f, 0.0f);
    profOverlayInit();
    packOpen();
    // punch-through draws texels with alpha >= this (KOS names the register, PVR_PT_ALPHA_REF, but has no setter)
    *(volatile u32 *)(0xA05F8000 + PVR_PT_ALPHA_REF) = 0x80;
    sReady = 1;
}

void gfxBackendBeginTask(void) {
    sTargetOn = 0;
    sTargetDepth = 0;
}

void gfxBackendEndTask(void) {
    if (sInScene) {
        int l;
        pvr_list_finish(); // the opaque list, sent as it was drawn
        for (l = L_PT; l < L_COUNT; l++) {
            int overlay = l == L_TR && profOverlayVisible(); // the profiler, over everything
            if (sBlkCount[l] != 0 || overlay) {
                pvr_list_begin(sListId[l]);
                if (sBlkCount[l] != 0) {
                    pvr_prim(sBlk[l], sBlkCount[l] * 32);
                }
                if (overlay) {
                    profOverlayDraw();
                }
                pvr_list_finish();
            }
        }
        PROF_VALUE(BlocksPunch, sBlkCount[L_PT]);
        PROF_VALUE(BlocksTrans, sBlkCount[L_TR]);
        pvr_scene_finish();
        sInScene = 0;
        profEndFrame();
    }
}

// the images the game has shown (its framebuffers); drawing into any other is offscreen
static u32 sScreens[4];
static int sScreenCount;

static int isScreen(u32 addr) {
    int i;
    for (i = 0; i < sScreenCount; i++) {
        if (sScreens[i] == addr) {
            return 1;
        }
    }
    return 0;
}

void gfxBackendSetColorImage(u32 addr, u32 width, u32 siz) {
    (void)siz;
    sTargetDepth = addr == gGfx.zimg;
    sTargetOn = !sTargetDepth && (isScreen(addr) || (sScreenCount == 0 && width >= gPortViWidth));
    if (sTargetOn) {
        sScaleX = SCREEN_W / (float)width;
        sScaleY = SCREEN_H / ((float)width * 3.0f / 4.0f);
    }
}

void gfxBackendBlankSides(const GfxState *st) {
    (void)st;
}

void gfxBackendPresent(u32 fb, int black) {
    // the PVR shows each scene when it finishes drawing it
    (void)black;
    if (fb != 0 && !isScreen(fb)) {
        static int next;
        sScreens[next] = fb;
        next = (next + 1) & 3;
        if (sScreenCount < 4) {
            sScreenCount++;
        }
    }
}

void gfxBackendCpuWrote(u32 addr, u32 len) {
    (void)addr;
    (void)len;
}

// The PVR's depth buffer can't be read back. The game reads single depth pixels (zbufferReadDepth: the
// camera checks that nothing is in front of the player, and pulls in when something is); those read as the far plane
// (a cleared pixel: G_MAXFBZ << 2, as GPACK_ZDZ packs it), nothing in front. Left as it was, RDRAM held a stale value and the camera snapped in and out.
void gfxBackendSyncRdram(u32 addr, u32 len) {
    u32 z = gGfx.zimg, i;
    if (z == 0 || addr < z || addr + len > z + 640 * 480 * 2 || len > 64) {
        return;
    }
    for (i = 0; i + 1 < len; i += 2) {
        *(u16 *)(addr + i) = GPACK_ZDZ(G_MAXFBZ, 0);
    }
}

int gfxBackendInterpLevel(void) {
    return 0;
}

int gfxBackendSetInterp(int level) {
    (void)level;
    return 0;
}

void gfxBackendInterpBegin(void) {
}

int gfxBackendInterpEnd(int slot) {
    (void)slot;
    return 0;
}

int gfxBackendPresentInterp(int slot) {
    (void)slot;
    return 0;
}

void portGfxPumpEvents(void) {
}

