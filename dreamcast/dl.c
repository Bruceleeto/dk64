// The game's graphics task, walked on the CPU: F3DEX2 display lists turned into batches of triangles for DKR's
// Dreamcast renderer (dreamcast/gfx.c). Vertices are lit and projected here, textures are decoded straight from
// game RAM (no TMEM), and each batch goes into its PVR list's bin (gfx_list_add), drawn when the scene goes out.
// gfx.c's API is declared below in plain C types (its header brings KOS's).
#include <string.h>
#include "profile.h"
#include <ultra64.h>
#include <PR/gbi.h>
#include <sh4zam/shz_sh4zam.h>

// ---- dreamcast/gfx.c
typedef struct {
    float x, y, z, w;
    float u, v;
    float fog;
    unsigned char r, g, b, a;
} __attribute__((aligned(32))) GfxTriVert;
enum { LIST_OP = 0, LIST_TR = 2, LIST_PT = 4 };
enum { GFX_PLACE_NONE, GFX_PLACE_BACKDROP, GFX_PLACE_OVERLAY, GFX_PLACE_COVER };
void gfx_list_add(int list, void (*draw)(void *data), void *data);
void gfx_frame_queue(void);
void gfx_frame_submitted(void);
unsigned int gfx_create_texture(const void *rgba, int width, int height, int cmS, int cmT);
void gfx_delete_texture(unsigned int handle);
void gfx_bind_texture(unsigned int handle);
void gfx_set_texture_filter(int point);
void gfx_set_texenv_modulate(void);
void gfx_set_fog(int enable, const unsigned char color[4]);
void gfx_set_depth_test(int enable);
void gfx_set_depth_write(int enable);
void gfx_set_depth_offset(int enable);
void gfx_set_alpha_test(float ref);
void gfx_set_place(int place, int layer);
void gfx_disable_scissor(void);
void gfx_set_scissor(float x0, float y0, float x1, float y1);
void gfx_set_fog_depth(float c0, float c1, float maxW);
void gfx_draw_tris(const GfxTriVert *verts, int count);
int gfx_texture_opaque(unsigned int handle);
void pvr_set_bg_color(float r, float g, float b);
void *malloc(unsigned int);
void *memset(void *, int, unsigned int);
int printf(const char *, ...);

extern char _end[];
// game memory: the program and what follows it (gPcRam is in its BSS)
#ifdef _arch_dreamcast
#define DL_RAM_START 0x8C000000u
#else
extern char __executable_start[];
#define DL_RAM_START ((u32)__executable_start)
#endif

// ---- per-frame output: batches of triangles, each one state
#define MAX_TRI_VERTS (3 * 12000)
#define MAX_BATCHES 4096

typedef struct {
    u32 tex;      // gfx handle, 0 untextured
    u32 first, count;
    u8 depthTest, depthWrite, decal, alphaTest, place, point, fog;
    s8 scissor;   // index into sScissors, or -1 for the whole screen
} Batch;

// The frame's scissor rectangles (320x240 pixels), as batches use them.
#define MAX_SCISSORS 64
static float sScissors[MAX_SCISSORS][4];
static int sScissorCount;
// The PVR has one fog colour and table a frame: the last fogged batch's.
static u8 sFogRgba[4];

static GfxTriVert *sVerts;
static u32 sVertCount;
static Batch *sBatches;
static u32 sBatchCount;
static int sFull;

static void batchDraw(void *data) {
    const Batch *b = data;

    gfx_set_place(b->place, 0);
    gfx_bind_texture(b->tex);
    gfx_set_texture_filter(b->point);
    gfx_set_texenv_modulate();
    gfx_set_fog(b->fog, sFogRgba);
    if (b->scissor >= 0) {
        const float *r = sScissors[b->scissor];
        gfx_set_scissor(r[0], r[1], r[2], r[3]);
    } else {
        gfx_disable_scissor();
    }
    gfx_set_depth_test(b->depthTest);
    gfx_set_depth_write(b->depthWrite);
    gfx_set_depth_offset(b->decal);
    gfx_set_alpha_test(b->alphaTest ? 0.5f : 0.0f);
    gfx_draw_tris(&sVerts[b->first], b->count);
}

#define NEAR_W 0.01f

// ---- RSP state
typedef struct {
    float x, y, z, w; // clip space
    float sx, sy;     // screen pixels, when w is past the near plane
    float u, v;       // texels, before the tile's offset
    u8 r, g, b, a;    // shade
    u8 cr, cg, cb, ca; // through the combiner, as of gen
    u32 gen;
} Vert;

/** n vertices (the N64's 16-byte Vtx: x, y, z first) through mvp on the matrix unit, and onto the screen as
 * ax * x / w + bx. */
static void transform(const float *mvp, const Vtx *vtx, int n, Vert *out, float ax, float bx, float ay, float by) {
    int i;

    shz_xmtrx_load_4x4((const shz_mat4x4_t *)mvp);
    for (i = 0; i < n; i++) {
        Vert *d = &out[i];
        shz_vec4_t c = shz_xmtrx_transform_vec4(shz_vec4_init(vtx[i].v.ob[0], vtx[i].v.ob[1], vtx[i].v.ob[2], 1.0f));

        d->x = c.x;
        d->y = c.y;
        d->z = c.z;
        d->w = c.w;
        if (c.w >= NEAR_W) {
            float iw = shz_invf_fsrra(c.w);
            d->sx = c.x * iw * ax + bx;
            d->sy = c.y * iw * ay + by;
        }
    }
}

// The combiner for the batch's state, as a line in the shade colour: out = k0 + k1 * shade, per channel (0..255).
// Made again when the state changes (gen).
static struct {
    float k0[4], k1[4];
    u32 gen;
    int dirty, textured;
} C = { .dirty = 1 };
static void ccCompile(void);
static inline void ccVert(Vert *d) {
    float c;
    c = C.k0[0] + C.k1[0] * d->r; d->cr = c <= 0.0f ? 0 : c >= 255.0f ? 255 : (u8)c;
    c = C.k0[1] + C.k1[1] * d->g; d->cg = c <= 0.0f ? 0 : c >= 255.0f ? 255 : (u8)c;
    c = C.k0[2] + C.k1[2] * d->b; d->cb = c <= 0.0f ? 0 : c >= 255.0f ? 255 : (u8)c;
    c = C.k0[3] + C.k1[3] * d->a; d->ca = c <= 0.0f ? 0 : c >= 255.0f ? 255 : (u8)c;
    d->gen = C.gen;
}

typedef struct {
    u8 fmt, siz, pal, cms, cmt, masks, maskt, shifts, shiftt;
    u16 line, tmem;
    u16 uls, ult, lrs, lrt;
} Tile;

// what a load put at a TMEM address: textures are read from where they came from
typedef struct {
    const u8 *src;
    u32 stride;   // bytes a row in RAM; 0 for a block (rows are the tile's line)
    u16 tmem, words;
    u8 swizzled;  // a block loaded with dxt 0: odd rows have their 32-bit halves swapped in RAM
} Load;

static struct {
    u32 seg[16];
    float mvp[4][4] __attribute__((aligned(32)));
    float mv[10][4][4], proj[4][4];
    int mvDepth, mvpDirty;
    float vpScale[3], vpTrans[3];
    float fbScale; // 320 / the colour image's width: the boot logo draws to a 640-wide one
    Vert vtx[64];
    u32 geometry, otherH, otherL, combine0, combine1;
    u32 prim, env, fill, fog;
    s16 fogMul, fogOff;   // G_MW_FOG: the RSP's fog factor is fogMul * z/w + fogOff (0..255)
    float scissor[4];     // G_SETSCISSOR, in the colour image's pixels
    int scissorIndex;     // in sScissors, -1 while it covers the screen, -2 when not yet recorded
    u32 rdpHalf1, rdpHalf2;
    u16 texScaleS, texScaleT;
    u8 texTile, texOn;
    Tile tile[8];
    const u8 *timg;
    u8 timgSiz;
    u16 timgWidth;
    Load loads[8];
    int loadNext;
    Load tluts[4];
    int tlutNext;
    int numLights;
    u8 lightCol[8][3];
    s8 lightDir[8][3];
    float lightObj[8][3];
    s8 lookat[2][3];      // G_MVO_LOOKATX/Y: the camera's x and y axes, for G_TEXTURE_GEN
    float lookatObj[2][3];
    int lightsDirty;
    const u8 *cimg, *zimg;
    int seenDepth;
    u32 frame;
} R;

static u8 *host(u32 a) {
    u32 p = a >= 0x10000000 ? a : R.seg[(a >> 24) & 0xF] + (a & 0x00FFFFFF);
    if (p < DL_RAM_START || p >= (u32)_end) {
        return NULL;
    }
    return (u8 *)p;
}

static void mtxMul(float out[4][4], float a[4][4], float b[4][4]) {
    float t[4][4];
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            t[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + a[i][3] * b[3][j];
        }
    }
    shz_memcpy(out, t, sizeof(t));
}

static void mtxLoad(float out[4][4], const u8 *p) {
    const u32 *w = (const u32 *)p;
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j += 2) {
            u32 iw = w[i * 2 + j / 2];
            u32 fw = w[8 + i * 2 + j / 2];
            s32 a = (s32)((iw & 0xFFFF0000u) | (fw >> 16));
            s32 b = (s32)((iw << 16) | (fw & 0xFFFFu));
            out[i][j] = a / 65536.0f;
            out[i][j + 1] = b / 65536.0f;
        }
    }
}

static void lightsUpdate(void) {
    float (*m)[4] = R.mv[R.mvDepth];
    int i;
    for (i = 0; i < R.numLights; i++) {
        float x = R.lightDir[i][0], y = R.lightDir[i][1], z = R.lightDir[i][2];
        float ox = m[0][0] * x + m[0][1] * y + m[0][2] * z;
        float oy = m[1][0] * x + m[1][1] * y + m[1][2] * z;
        float oz = m[2][0] * x + m[2][1] * y + m[2][2] * z;
        float len = ox * ox + oy * oy + oz * oz;
        len = len > 0.0f ? shz_inv_sqrtf(len) : 0.0f;
        R.lightObj[i][0] = ox * len;
        R.lightObj[i][1] = oy * len;
        R.lightObj[i][2] = oz * len;
    }
    for (i = 0; i < 2; i++) {
        float x = R.lookat[i][0], y = R.lookat[i][1], z = R.lookat[i][2];
        float ox = m[0][0] * x + m[0][1] * y + m[0][2] * z;
        float oy = m[1][0] * x + m[1][1] * y + m[1][2] * z;
        float oz = m[2][0] * x + m[2][1] * y + m[2][2] * z;
        float len = ox * ox + oy * oy + oz * oz;
        len = len > 0.0f ? shz_inv_sqrtf(len) : 0.0f;
        R.lookatObj[i][0] = ox * len;
        R.lookatObj[i][1] = oy * len;
        R.lookatObj[i][2] = oz * len;
    }
    R.lightsDirty = 0;
}

static float shiftScale(u8 shift) {
    return shift == 0 ? 1.0f : shift <= 10 ? 1.0f / (float)(1 << shift) : (float)(1 << (16 - shift));
}

static void loadVertices(u32 addr, int n, int v0) {
    const Vtx *src = (const Vtx *)host(addr);
    int i;
    if (src == NULL || v0 < 0 || v0 + n > 64) {
        return;
    }
    if (R.mvpDirty) {
        mtxMul(R.mvp, R.mv[R.mvDepth], R.proj);
        R.mvpDirty = 0;
    }
    if ((R.geometry & G_LIGHTING) && R.lightsDirty) {
        lightsUpdate();
    }
    if (C.dirty) {
        ccCompile();
    }
    // R.mvp is row vectors times the matrix: XMTRX's column-major layout as it is
    transform(&R.mvp[0][0], src, n, &R.vtx[v0], R.vpScale[0] * R.fbScale,
                 R.vpTrans[0] * R.fbScale, -R.vpScale[1] * R.fbScale, R.vpTrans[1] * R.fbScale);
    {
    float su = R.texScaleS / (32.0f * 65536.0f), sv = R.texScaleT / (32.0f * 65536.0f);
    for (i = 0; i < n; i++) {
        const Vtx_t *v = &src[i].v;
        Vert *d = &R.vtx[v0 + i];
        d->u = v->tc[0] * su;
        d->v = v->tc[1] * sv;
        if (R.geometry & G_LIGHTING) {
            const Vtx_tn *t = &src[i].n;
            float nx = t->n[0], ny = t->n[1], nz = t->n[2];
            float r = R.lightCol[R.numLights][0], g = R.lightCol[R.numLights][1], b = R.lightCol[R.numLights][2];
            int l;
            for (l = 0; l < R.numLights; l++) {
                float dot = (nx * R.lightObj[l][0] + ny * R.lightObj[l][1] + nz * R.lightObj[l][2]) / 127.0f;
                if (dot > 0.0f) {
                    r += R.lightCol[l][0] * dot;
                    g += R.lightCol[l][1] * dot;
                    b += R.lightCol[l][2] * dot;
                }
            }
            d->r = r > 255.0f ? 255 : (u8)r;
            d->g = g > 255.0f ? 255 : (u8)g;
            d->b = b > 255.0f ? 255 : (u8)b;
            d->a = t->a;
            if (R.geometry & G_TEXTURE_GEN) {
                // Environment mapping: the normal against the camera's x and y axes picks the texel, 0..1 across
                // the texture's scale (0x7C0 spans a 32-texel one), arccos-spaced when linear.
                float s = (nx * R.lookatObj[0][0] + ny * R.lookatObj[0][1] + nz * R.lookatObj[0][2]) / 127.0f;
                float tt = (nx * R.lookatObj[1][0] + ny * R.lookatObj[1][1] + nz * R.lookatObj[1][2]) / 127.0f;
                s = s > 1.0f ? 1.0f : s < -1.0f ? -1.0f : s;
                tt = tt > 1.0f ? 1.0f : tt < -1.0f ? -1.0f : tt;
                if (R.geometry & G_TEXTURE_GEN_LINEAR) {
                    s = shz_acosf(-s) * (1.0f / SHZ_F_PI);
                    tt = shz_acosf(-tt) * (1.0f / SHZ_F_PI);
                } else {
                    s = (s + 1.0f) * 0.5f;
                    tt = (tt + 1.0f) * 0.5f;
                }
                d->u = s * R.texScaleS * (1.0f / 64.0f);
                d->v = tt * R.texScaleT * (1.0f / 64.0f);
            }
        } else {
            d->r = v->cn[0];
            d->g = v->cn[1];
            d->b = v->cn[2];
            d->a = v->cn[3];
        }
        ccVert(d);
    }
    }
}

// ---- the combiner: what the vertex colour is, with the texel taken as 1 (the PVR multiplies the texture in)
static float ccColor(int sel, int ch, const float *shade, const float *comb) {
    switch (sel) {
        case 0: return comb[ch];
        case 1: case 2: return 1.0f;
        case 3: return ((R.prim >> (24 - ch * 8)) & 0xFF) / 255.0f;
        case 4: return shade[ch];
        case 5: return ((R.env >> (24 - ch * 8)) & 0xFF) / 255.0f;
        case 6: return 1.0f;
        default: return 0.0f;
    }
}

static float ccMul(int sel, int ch, const float *shade, const float *comb) {
    if (sel < 7) {
        return sel == 6 ? 1.0f : ccColor(sel, ch, shade, comb);
    }
    switch (sel) {
        case 7: return comb[3];
        case 8: case 9: return 1.0f;
        case 10: return (R.prim & 0xFF) / 255.0f;
        case 11: return shade[3];
        case 12: return (R.env & 0xFF) / 255.0f;
        default: return 0.0f;
    }
}

static float ccAlpha(int sel, const float *shade, const float *comb, int isC) {
    switch (sel) {
        case 0: return isC ? 0.0f : comb[3];
        case 1: case 2: return 1.0f;
        case 3: return (R.prim & 0xFF) / 255.0f;
        case 4: return shade[3];
        case 5: return (R.env & 0xFF) / 255.0f;
        case 6: return isC ? 0.0f : 1.0f;
        default: return 0.0f;
    }
}

static int ccUsesTexel(void) {
    u32 w0 = R.combine0, w1 = R.combine1;
    int two = ((R.otherH >> G_MDSFT_CYCLETYPE) & 3) == 1;
    int a0 = (w0 >> 20) & 0xF, c0 = (w0 >> 15) & 0x1F, b0 = (w1 >> 28) & 0xF, d0 = (w1 >> 15) & 7;
    int a1 = (w0 >> 5) & 0xF, c1 = w0 & 0x1F, b1 = (w1 >> 24) & 0xF, d1 = (w1 >> 6) & 7;
    int Aa0 = (w0 >> 12) & 7, Ac0 = (w0 >> 9) & 7, Ab0 = (w1 >> 12) & 7, Ad0 = (w1 >> 9) & 7;
#define TX(x) ((x) == 1 || (x) == 2)
#define TXC(x) (TX(x) || (x) == 8 || (x) == 9)
    if (TX(a0) || TX(b0) || TXC(c0) || TX(d0) || TX(Aa0) || TX(Ab0) || TX(Ac0) || TX(Ad0)) {
        return 1;
    }
    return two && (TX(a1) || TX(b1) || TXC(c1) || TX(d1));
#undef TX
#undef TXC
}

static void combineShade(const float *shade, float *comb) {
    u32 w0 = R.combine0, w1 = R.combine1;
    int two = ((R.otherH >> G_MDSFT_CYCLETYPE) & 3) == 1;
    float out[4];
    int cyc, ch;
    comb[0] = comb[1] = comb[2] = comb[3] = 0.0f;
    for (cyc = 0; cyc <= two; cyc++) {
        int a = cyc ? (w0 >> 5) & 0xF : (w0 >> 20) & 0xF;
        int c = cyc ? w0 & 0x1F : (w0 >> 15) & 0x1F;
        int b = cyc ? (w1 >> 24) & 0xF : (w1 >> 28) & 0xF;
        int d = cyc ? (w1 >> 6) & 7 : (w1 >> 15) & 7;
        int Aa = cyc ? (w1 >> 21) & 7 : (w0 >> 12) & 7;
        int Ac = cyc ? (w1 >> 18) & 7 : (w0 >> 9) & 7;
        int Ab = cyc ? (w1 >> 3) & 7 : (w1 >> 12) & 7;
        int Ad = cyc ? w1 & 7 : (w1 >> 9) & 7;
        for (ch = 0; ch < 3; ch++) {
            float va = a == 7 || a > 7 ? 0.0f : ccColor(a, ch, shade, comb);
            float vb = b >= 6 ? 0.0f : ccColor(b, ch, shade, comb);
            float vd = d == 7 ? 0.0f : ccColor(d, ch, shade, comb);
            out[ch] = (va - vb) * ccMul(c, ch, shade, comb) + vd;
        }
        out[3] = (ccAlpha(Aa, shade, comb, 0) - ccAlpha(Ab, shade, comb, 0)) * ccAlpha(Ac, shade, comb, 1) +
                 ccAlpha(Ad, shade, comb, 0);
        for (ch = 0; ch < 4; ch++) {
            comb[ch] = out[ch] < 0.0f ? 0.0f : out[ch] > 1.0f ? 1.0f : out[ch];
        }
    }
}

static void ccCompile(void) {
    static const float zero[4] = { 0, 0, 0, 0 }, one[4] = { 1, 1, 1, 1 };
    float a[4], b[4];
    int ch;
    combineShade((R.geometry & G_SHADE) ? zero : one, a);
    combineShade(one, b);
    for (ch = 0; ch < 4; ch++) {
        C.k0[ch] = a[ch] * 255.0f;
        C.k1[ch] = b[ch] - a[ch];
    }
    C.textured = R.texOn && ccUsesTexel();
    C.gen++;
    C.dirty = 0;
}

static void combine(const Vert *v, GfxTriVert *o) {
    float shade[4], comb[4];
    if (R.geometry & G_SHADE) {
        shade[0] = v->r / 255.0f;
        shade[1] = v->g / 255.0f;
        shade[2] = v->b / 255.0f;
        shade[3] = v->a / 255.0f;
    } else {
        shade[0] = shade[1] = shade[2] = shade[3] = 1.0f;
    }
    combineShade(shade, comb);
    o->r = (u8)(comb[0] * 255.0f);
    o->g = (u8)(comb[1] * 255.0f);
    o->b = (u8)(comb[2] * 255.0f);
    o->a = (u8)(comb[3] * 255.0f);
}

// ---- textures
static u32 rgba16(u16 c) {
    u32 r = (c >> 11) & 0x1F, g = (c >> 6) & 0x1F, b = (c >> 1) & 0x1F;
    return (((r << 3) | (r >> 2)) << 0) | (((g << 3) | (g >> 2)) << 8) | (((b << 3) | (b >> 2)) << 16) |
           ((c & 1) ? 0xFF000000u : 0);
}

static u32 ia(u32 i, u32 a) {
    return i | (i << 8) | (i << 16) | (a << 24);
}

#define TEX_CACHE 1024
typedef struct {
    const u8 *src, *pal;
    u32 key, hash, frame;
    u32 handle;
} TexEntry;
static TexEntry sTex[TEX_CACHE];
static u32 sTexRgba[256 * 256];

static void texEvict(u32 age) {
    int i;
    for (i = 0; i < TEX_CACHE; i++) {
        if (sTex[i].handle != 0 && R.frame - sTex[i].frame >= age) {
            gfx_delete_texture(sTex[i].handle);
            sTex[i].handle = 0;
            sTex[i].src = NULL;
        }
    }
}

// The depth image the last frame drew to (R.zimg is cleared at each frame's start).
static const u8 *sDepthImage;

// The game reads single depth pixels (func_global_asm_80700AE4: the camera checks that nothing is between it and
// the player, and pulls in when something is). The PVR's depth buffer can't be read back, so they read as the far
// plane, a cleared pixel (G_MAXFBZ << 2, as GPACK_ZDZ packs it): nothing in front. Left as they were, RDRAM held a
// stale value and the camera snapped in and out. Framebuffer copies (photo, wipes) aren't drawn yet.
void portGfxSyncRdram(const void *p, unsigned int len) {
    const u8 *a = p;
    u32 i;
    if (sDepthImage == NULL || a < sDepthImage || a + len > sDepthImage + 640 * 480 * 2 || len > 64) {
        return;
    }
    for (i = 0; i + 1 < len; i += 2) {
        *(u16 *)(a + i) = GPACK_ZDZ(G_MAXFBZ, 0);
    }
}

// The game freed a heap block: textures read from it (or with their palette in it) go too, as DKR's
// pc_gfx_invalidate_range does. Without this, video memory only ever filled up.
void portGfxFreed(void *p, s32 size) {
    u32 lo = (u32)p, hi = lo + (u32)size;
    int i;
    for (i = 0; i < TEX_CACHE; i++) {
        TexEntry *e = &sTex[i];
        if (e->handle != 0 && (((u32)e->src >= lo && (u32)e->src < hi) || ((u32)e->pal >= lo && (u32)e->pal < hi))) {
            gfx_delete_texture(e->handle);
            e->handle = 0;
            e->src = NULL;
        }
    }
}

// A load replaces what TMEM held where it lands: the older loads it overlaps are forgotten.
static void loadOverwrites(Load *list, int n, const Load *l) {
    u32 end = l->tmem + (l->words ? l->words : 1);
    int i;
    for (i = 0; i < n; i++) {
        Load *o = &list[i];
        if (o != l && o->src != NULL && o->tmem < end && l->tmem < o->tmem + (o->words ? o->words : 1)) {
            o->src = NULL;
        }
    }
}

static const Load *findLoad(const Load *list, int n, u16 tmem) {
    int i;
    for (i = 0; i < n; i++) {
        if (list[i].src != NULL && tmem >= list[i].tmem && tmem < list[i].tmem + (list[i].words ? list[i].words : 1)) {
            return &list[i];
        }
    }
    return NULL;
}

static const u8 *texel(const Load *l, u32 rowBytes, int x4, int y) {
    // x4: byte offset in the row times 2 (4-bit texels)
    u32 off;
    if (l->stride) {
        off = y * l->stride + (x4 >> 1);
    } else {
        off = y * rowBytes + (x4 >> 1);
        if (l->swizzled && (y & 1)) {
            off ^= 4;
        }
    }
    return l->src + off;
}

static u16 palEntry(int i) {
    const Load *t = findLoad(R.tluts, 4, 256 + i);
    const u8 *p;
    if (t == NULL) {
        return 0;
    }
    p = t->src + (256 + i - t->tmem) * 2;
    return (u16)((p[0] << 8) | p[1]);
}

// A texture can start at any byte (a load from inside a file): the SH4 faults on a misaligned word read.
static u32 load32(const u8 *p) {
    u32 v;
    shz_memcpy1(&v, p, 4);
    return v;
}

static u32 hashBytes(const u8 *p, u32 n) {
    u32 h = 2166136261u, i;
    for (i = 0; i + 4 <= n; i += 4) {
        h = (h ^ load32(p + i)) * 16777619u;
    }
    return h;
}

// whether a texture changed: 32 words spread over it, not all of it, each frame
static u32 hashSample(const u8 *p, u32 n) {
    u32 h = 2166136261u, i, step;
    if (n <= 128) {
        return hashBytes(p, n);
    }
    step = (n / 32) & ~3u;
    for (i = 0; i < 32; i++) {
        h = (h ^ load32(p + i * step)) * 16777619u;
    }
    return (h ^ load32(p + ((n - 4) & ~3u))) * 16777619u;
}

// A tile's size in texels. Its corners are 12-bit (10.2) and wrap: the game scrolls water by moving the
// upper left past the lower right, and the mask then sets the size.
static int tileSpan(u16 ul, u16 lr) {
    return (((lr - ul) & 0xFFF) >> 2) + 1;
}

static u32 textureFor(int ti, int *w, int *h) {
    const Tile *t = &R.tile[ti];
    const Load *l = findLoad(R.loads, 8, t->tmem);
    int tw = tileSpan(t->uls, t->lrs), th = tileSpan(t->ult, t->lrt);
    // A 32-bit texture's rows are split across TMEM's two halves, so its tile line counts half of each.
    u32 rowBytes = t->line * (t->siz == G_IM_SIZ_32b ? 16 : 8), bytes, key, hash, slot, i;
    int tlutType = (R.otherH >> G_MDSFT_TEXTLUT) & 3;
    const u8 *pal = NULL;
    TexEntry *e;
    int x, y;
    unsigned prof;

    if (l == NULL || tw <= 0 || th <= 0) {
        return 0;
    }
    if (t->masks && (1 << t->masks) < tw) tw = 1 << t->masks;
    if (t->maskt && (1 << t->maskt) < th) th = 1 << t->maskt;
    if (tw > 256) tw = 256;
    if (th > 256) th = 256;
    *w = tw;
    *h = th;
    if ((u32)l->src < DL_RAM_START || l->src >= (const u8 *)_end) {
        return 0;
    }
    if (rowBytes == 0) {
        rowBytes = (tw << t->siz) >> 1;
    }
    bytes = (l->stride ? l->stride : rowBytes) * th;
    if (bytes > 8192) bytes = 8192;
    if (t->fmt == G_IM_FMT_CI) {
        const Load *tl = findLoad(R.tluts, 4, 256 + (t->siz == G_IM_SIZ_4b ? t->pal * 16 : 0));
        pal = tl ? tl->src : NULL;
    }
    key = t->fmt | (t->siz << 3) | (tw << 5) | (th << 14) | (tlutType << 23) | (t->cms << 25) | (t->cmt << 27) |
          (l->swizzled << 29) | ((t->pal & 3) << 30);
    key ^= rowBytes * 0x9E3779B1u ^ l->stride * 0x85EBCA77u;
    slot = (((u32)l->src >> 3) ^ key ^ ((u32)pal >> 2)) % TEX_CACHE;
    for (i = 0; i < 8; i++) {
        e = &sTex[(slot + i) % TEX_CACHE];
        if (e->handle == 0 || (e->src == l->src && e->key == key && e->pal == pal)) {
            break;
        }
    }
    if (i == 8) {
        e = &sTex[slot];
        e->frame = 0;
    }
    if (e->handle != 0 && e->src == l->src && e->key == key && e->pal == pal) {
        if (e->frame == R.frame) {
            return e->handle;
        }
        hash = hashSample(l->src, bytes) ^ (pal ? hashBytes(pal, 32) : 0);
        e->frame = R.frame;
        if (hash == e->hash) {
            return e->handle;
        }
    } else {
        hash = hashSample(l->src, bytes) ^ (pal ? hashBytes(pal, 32) : 0);
    }
    if (e->handle != 0) {
        gfx_delete_texture(e->handle);
        e->handle = 0;
    }
    prof = PROF_ENTER(Textures); // decoding and uploading (gfx_create_texture)
    PROF_COUNT(TexDecodes, 1);
    for (y = 0; y < th; y++) {
        for (x = 0; x < tw; x++) {
            u32 c;
            const u8 *p;
            switch (t->siz) {
                case G_IM_SIZ_4b: {
                    u8 n;
                    p = texel(l, rowBytes, x, y);
                    n = (x & 1) ? (*p & 0xF) : (*p >> 4);
                    if (t->fmt == G_IM_FMT_CI) {
                        u16 pe = palEntry(t->pal * 16 + n);
                        c = tlutType == 3 ? ia(pe >> 8, pe & 0xFF) : rgba16(pe);
                    } else if (t->fmt == G_IM_FMT_IA) {
                        u32 i3 = (n >> 1) * 255 / 7;
                        c = ia(i3, (n & 1) ? 255 : 0);
                    } else {
                        c = ia(n * 17, n * 17);
                    }
                    break;
                }
                case G_IM_SIZ_8b:
                    p = texel(l, rowBytes, x * 2, y);
                    if (t->fmt == G_IM_FMT_CI) {
                        u16 pe = palEntry(*p);
                        c = tlutType == 3 ? ia(pe >> 8, pe & 0xFF) : rgba16(pe);
                    } else if (t->fmt == G_IM_FMT_IA) {
                        c = ia((*p >> 4) * 17, (*p & 0xF) * 17);
                    } else {
                        c = ia(*p, *p);
                    }
                    break;
                case G_IM_SIZ_16b:
                    p = texel(l, rowBytes, x * 4, y);
                    c = t->fmt == G_IM_FMT_IA ? ia(p[0], p[1]) : rgba16((u16)((p[0] << 8) | p[1]));
                    break;
                default:
                    p = texel(l, rowBytes, x * 8, y);
                    c = p[0] | (p[1] << 8) | (p[2] << 16) | ((u32)p[3] << 24);
                    break;
            }
            sTexRgba[y * tw + x] = c;
        }
    }
    e->handle = gfx_create_texture(sTexRgba, tw, th, t->cms, t->cmt);
    if (e->handle == 0) {
        // video memory or the renderer's slots are full: drop what this frame and the last haven't drawn
        texEvict(2);
        e->handle = gfx_create_texture(sTexRgba, tw, th, t->cms, t->cmt);
    }
    e->src = l->src;
    e->pal = pal;
    e->key = key;
    e->hash = hash;
    e->frame = R.frame;
    PROF_LEAVE(prof);
    return e->handle;
}

// ---- batches
static Batch *sCur;

static int blended(void) {
    u32 l = R.otherL;
    int a = (l >> 24) & 3, b = (l >> 16) & 3;
    return (l & FORCE_BL) && a == 0 && b == 0;
}

// The scissor as the renderer takes it (320x240 pixels), recorded once per G_SETSCISSOR.
static int scissorIndex(void) {
    float r[4];
    int i;

    if (R.scissorIndex != -2) {
        return R.scissorIndex;
    }
    for (i = 0; i < 4; i++) {
        r[i] = R.scissor[i] * R.fbScale;
    }
    if (r[0] <= 0.0f && r[1] <= 0.0f && r[2] >= 320.0f && r[3] >= 240.0f) {
        R.scissorIndex = -1;
    } else if (sScissorCount < MAX_SCISSORS) {
        shz_memcpy(sScissors[sScissorCount], r, sizeof(r));
        R.scissorIndex = sScissorCount++;
    } else {
        R.scissorIndex = -1;
    }
    return R.scissorIndex;
}

// A fogged batch sets the frame's fog: its colour, and where it lies in w. The RSP's factor is
// fogMul * z/w + fogOff. The game's projection has the camera in it, but z is still a * w + b: its column is the
// w column times a plus a constant, so z/w = a + b / w.
static void fogFrame(void) {
    const float (*m)[4] = R.proj;
    float a = 0.0f, b, far, best = 0.0f;
    int i;

    for (i = 0; i < 3; i++) {
        float d = m[i][3] < 0.0f ? -m[i][3] : m[i][3];
        if (d > best) {
            best = d;
            a = m[i][2] / m[i][3];
        }
    }
    b = m[3][2] - a * m[3][3];
    far = (1.0f - a) != 0.0f ? b / (1.0f - a) : 0.0f; // w where z/w reaches 1
    if (far <= 0.0f) {
        far = 10000.0f;
    }
    sFogRgba[0] = R.fog >> 24, sFogRgba[1] = R.fog >> 16, sFogRgba[2] = R.fog >> 8, sFogRgba[3] = R.fog;
    gfx_set_fog_depth(R.fogOff + R.fogMul * a, R.fogMul * b, far);
}

static Batch *batchOpen(int textured, int is2d) {
    Batch *b;
    u32 tex = 0;
    int list, tw, th;
    int depthTest = !is2d && (R.geometry & G_ZBUFFER) && (R.otherL & Z_CMP);

    if (sFull || sBatchCount == MAX_BATCHES) {
        sFull = 1;
        return NULL;
    }
    if (textured) {
        tex = textureFor(R.texTile, &tw, &th);
    }
    if (blended()) {
        list = LIST_TR;
    } else if ((R.otherL & CVG_X_ALPHA) || (R.otherL & 3) == G_AC_THRESHOLD || (tex && !gfx_texture_opaque(tex))) {
        list = LIST_PT;
    } else {
        list = LIST_OP;
    }
    b = &sBatches[sBatchCount];
    b->tex = tex;
    b->first = sVertCount;
    b->count = 0;
    b->depthTest = depthTest;
    b->depthWrite = !is2d && (R.otherL & Z_UPD) != 0;
    b->decal = (R.otherL & ZMODE_DEC) == ZMODE_DEC;
    b->alphaTest = list == LIST_PT;
    b->point = ((R.otherH >> G_MDSFT_TEXTFILT) & 3) == 0;
    b->fog = !is2d && (R.geometry & G_FOG) && ((R.otherL >> 30) & 3) == G_BL_CLR_FOG;
    if (b->fog) {
        fogFrame();
    }
    b->scissor = scissorIndex();
    b->place = GFX_PLACE_NONE;
    if (!depthTest) {
        if (!R.seenDepth) {
            b->place = GFX_PLACE_BACKDROP;
        } else {
            b->place = GFX_PLACE_OVERLAY;
            list = LIST_TR;
        }
    } else {
        R.seenDepth = 1;
    }
    sBatchCount++;
    PROF_COUNT(Batches, 1);
    gfx_list_add(list, batchDraw, b);
    return b;
}

static void emit(Batch *b, const GfxTriVert *t) {
    if (sVertCount + 3 > MAX_TRI_VERTS) {
        sFull = 1;
        return;
    }
    shz_memcpy(&sVerts[sVertCount], t, 3 * sizeof(GfxTriVert));
    sVertCount += 3;
    b->count += 3;
}

static void lerpVert(const Vert *a, const Vert *b, float f, Vert *o) {
    o->x = a->x + (b->x - a->x) * f;
    o->y = a->y + (b->y - a->y) * f;
    o->z = a->z + (b->z - a->z) * f;
    o->w = a->w + (b->w - a->w) * f;
    o->u = a->u + (b->u - a->u) * f;
    o->v = a->v + (b->v - a->v) * f;
    o->r = (u8)(a->r + (b->r - a->r) * f);
    o->g = (u8)(a->g + (b->g - a->g) * f);
    o->b = (u8)(a->b + (b->b - a->b) * f);
    o->a = (u8)(a->a + (b->a - a->a) * f);
}

// the batch's texture coordinates: u = s * ku + bu, over the tile's size
static float sKu, sBu, sKv, sBv;

static void batchUv(void) {
    const Tile *t = &R.tile[R.texTile];
    float tw = 1.0f, th = 1.0f;
    if (C.textured) {
        tw = tileSpan(t->uls, t->lrs);
        th = tileSpan(t->ult, t->lrt);
        if (t->masks && (1 << t->masks) < tw) tw = 1 << t->masks;
        if (t->maskt && (1 << t->maskt) < th) th = 1 << t->maskt;
    }
    sKu = shiftScale(t->shifts) / tw;
    sBu = -(t->uls / 4.0f) / tw;
    sKv = shiftScale(t->shiftt) / th;
    sBv = -(t->ult / 4.0f) / th;
}

static inline void corner(Vert *v, GfxTriVert *o) {
    if (v->gen != C.gen) {
        ccVert(v);
    }
    o->x = v->sx;
    o->y = v->sy;
    o->z = 0.0f;
    o->w = v->w;
    o->u = v->u * sKu + sBu;
    o->v = v->v * sKv + sBv;
    o->fog = 0.0f;
    o->r = v->cr;
    o->g = v->cg;
    o->b = v->cb;
    o->a = v->ca;
}

static __attribute__((noinline)) void triangleNear(Vert **in) {
    Vert poly[4];
    GfxTriVert out[4], tri[3];
    int n = 0, i;

    for (i = 0; i < 3; i++) {
        const Vert *a = in[i], *b = in[(i + 1) % 3];
        int ain = a->w >= NEAR_W, bin = b->w >= NEAR_W;
        if (ain) {
            poly[n++] = *a;
        }
        if (ain != bin) {
            lerpVert(a, b, (NEAR_W - a->w) / (b->w - a->w), &poly[n]);
            poly[n].gen = 0;
            n++;
        }
    }
    for (i = 0; i < n; i++) {
        float iw = 1.0f / poly[i].w;
        poly[i].sx = (poly[i].x * iw * R.vpScale[0] + R.vpTrans[0]) * R.fbScale;
        poly[i].sy = (-poly[i].y * iw * R.vpScale[1] + R.vpTrans[1]) * R.fbScale;
        corner(&poly[i], &out[i]);
    }
    tri[0] = out[0];
    tri[1] = out[1];
    tri[2] = out[2];
    emit(sCur, tri);
    if (n == 4) {
        tri[1] = out[2];
        tri[2] = out[3];
        emit(sCur, tri);
    }
}

static void triangle(int i0, int i1, int i2) {
    Vert *in[3] = { &R.vtx[i0], &R.vtx[i1], &R.vtx[i2] };
    int near = (in[0]->w < NEAR_W) + (in[1]->w < NEAR_W) + (in[2]->w < NEAR_W);
    GfxTriVert *o;

    if (near == 3 || (R.cimg != NULL && R.cimg == R.zimg)) {
        return;
    }
    if (C.dirty) {
        ccCompile();
    }
    if (near == 0 && (R.geometry & (G_CULL_FRONT | G_CULL_BACK))) {
        float area = (in[1]->sx - in[0]->sx) * (in[2]->sy - in[0]->sy) - (in[2]->sx - in[0]->sx) * (in[1]->sy - in[0]->sy);
        if (R.vpScale[0] * R.vpScale[1] < 0.0f) {
            area = -area;
        }
        // y runs down the screen: a front face (anticlockwise in the N64's view) has a negative area here
        if (area < 0.0f ? (R.geometry & G_CULL_FRONT) : (R.geometry & G_CULL_BACK)) {
            return;
        }
    }
    if (sCur == NULL) {
        sCur = batchOpen(C.textured, 0);
        if (sCur == NULL) {
            return;
        }
        batchUv();
    }
    if (near) {
        triangleNear(in);
        return;
    }
    if (sVertCount + 3 > MAX_TRI_VERTS) {
        sFull = 1;
        return;
    }
    o = &sVerts[sVertCount];
    corner(in[0], &o[0]);
    corner(in[1], &o[1]);
    corner(in[2], &o[2]);
    sVertCount += 3;
    sCur->count += 3;
}

static void rect(float x0, float y0, float x1, float y1, float s0, float t0, float s1, float t1, int textured) {
    Batch *b;
    GfxTriVert v[4], tri[3];
    Vert c;
    int i, tw, th;
    const Tile *t = &R.tile[R.texTile];
    u32 save = R.geometry;

    R.geometry &= ~G_SHADE;
    memset(&c, 0, sizeof(c));
    combine(&c, &v[0]);
    R.geometry = save;
    b = batchOpen(textured, 1);
    if (b == NULL) {
        return;
    }
    if (textured && b->tex) {
        tw = tileSpan(t->uls, t->lrs);
        th = tileSpan(t->ult, t->lrt);
        if (t->masks && (1 << t->masks) < tw) tw = 1 << t->masks;
        if (t->maskt && (1 << t->maskt) < th) th = 1 << t->maskt;
        s0 = (s0 - t->uls / 4.0f) / tw;
        s1 = (s1 - t->uls / 4.0f) / tw;
        t0 = (t0 - t->ult / 4.0f) / th;
        t1 = (t1 - t->ult / 4.0f) / th;
    }
    for (i = 0; i < 4; i++) {
        v[i] = v[0];
        v[i].x = ((i & 1) ? x1 : x0) * R.fbScale;
        v[i].y = ((i & 2) ? y1 : y0) * R.fbScale;
        v[i].u = (i & 1) ? s1 : s0;
        v[i].v = (i & 2) ? t1 : t0;
        v[i].z = 0.0f;
        v[i].w = 1.0f;
        v[i].fog = 0.0f;
    }
    tri[0] = v[0], tri[1] = v[1], tri[2] = v[2];
    emit(b, tri);
    tri[0] = v[1], tri[1] = v[3], tri[2] = v[2];
    emit(b, tri);
}

// ---- the walk
static void setOther(u32 *mode, u32 w0, u32 w1) {
    u32 len = (w0 & 0xFF) + 1, shift = 32 - ((w0 >> 8) & 0xFF) - len;
    u32 mask = (len >= 32 ? 0xFFFFFFFFu : ((1u << len) - 1)) << shift;
    *mode = (*mode & ~mask) | (w1 & mask);
}

static void dirty(void) {
    sCur = NULL;
    C.dirty = 1;
}

static void run(const u32 *cmd) {
    const u32 *stack[18];
    int depth = 0;

    for (;;) {
        u32 w0 = cmd[0], w1 = cmd[1];
        cmd += 2;
        switch (w0 >> 24) {
            case G_VTX: {
                int n = (w0 >> 12) & 0xFF;
                loadVertices(w1, n, ((w0 >> 1) & 0x7F) - n);
                break;
            }
            case G_MODIFYVTX: {
                int vi = (w0 & 0xFFFF) / 2, where = (w0 >> 16) & 0xFF;
                if (vi < 64) {
                    if (where == G_MWO_POINT_RGBA) {
                        R.vtx[vi].r = w1 >> 24, R.vtx[vi].g = w1 >> 16, R.vtx[vi].b = w1 >> 8, R.vtx[vi].a = w1;
                        R.vtx[vi].gen = C.gen - 1; // its combined colour is stale (the menu's sky gradient)
                    } else if (where == G_MWO_POINT_ST) {
                        R.vtx[vi].u = (s16)(w1 >> 16) / 32.0f;
                        R.vtx[vi].v = (s16)w1 / 32.0f;
                    }
                }
                break;
            }
            case G_TRI1:
                triangle(((w0 >> 16) & 0xFF) / 2, ((w0 >> 8) & 0xFF) / 2, (w0 & 0xFF) / 2);
                break;
            case G_TRI2:
            case G_QUAD:
                triangle(((w0 >> 16) & 0xFF) / 2, ((w0 >> 8) & 0xFF) / 2, (w0 & 0xFF) / 2);
                triangle(((w1 >> 16) & 0xFF) / 2, ((w1 >> 8) & 0xFF) / 2, (w1 & 0xFF) / 2);
                break;
            case G_CULLDL:
                break;
            case G_BRANCH_Z: {
                const u32 *to = (const u32 *)host(R.rdpHalf1);
                if (to != NULL) {
                    cmd = to;
                }
                break;
            }
            case G_DL: {
                const u32 *to = (const u32 *)host(w1);
                if (to == NULL) {
                    break;
                }
                if (((w0 >> 16) & 0xFF) == G_DL_PUSH) {
                    if (depth == 18) {
                        break;
                    }
                    stack[depth++] = cmd;
                }
                cmd = to;
                break;
            }
            case G_ENDDL:
                if (depth == 0) {
                    return;
                }
                cmd = stack[--depth];
                break;
            case G_MTX: {
                const u8 *p = host(w1);
                u32 param = (w0 & 0xFF) ^ G_MTX_PUSH;
                float m[4][4];
                if (p == NULL) {
                    break;
                }
                mtxLoad(m, p);
                if (param & G_MTX_PROJECTION) {
                    if (param & G_MTX_LOAD) {
                        shz_memcpy(R.proj, m, sizeof(m));
                    } else {
                        mtxMul(R.proj, m, R.proj);
                    }
                } else {
                    if ((param & G_MTX_PUSH) && R.mvDepth < 9) {
                        shz_memcpy(R.mv[R.mvDepth + 1], R.mv[R.mvDepth], sizeof(m));
                        R.mvDepth++;
                    }
                    if (param & G_MTX_LOAD) {
                        shz_memcpy(R.mv[R.mvDepth], m, sizeof(m));
                    } else {
                        mtxMul(R.mv[R.mvDepth], m, R.mv[R.mvDepth]);
                    }
                    R.lightsDirty = 1;
                }
                R.mvpDirty = 1;
                break;
            }
            case G_POPMTX: {
                int n = w1 / 64;
                R.mvDepth = R.mvDepth > n ? R.mvDepth - n : 0;
                R.mvpDirty = 1;
                R.lightsDirty = 1;
                break;
            }
            case G_MOVEWORD: {
                int index = (w0 >> 16) & 0xFF, offset = w0 & 0xFFFF;
                if (index == G_MW_SEGMENT) {
                    R.seg[(offset / 4) & 0xF] = w1;
                } else if (index == G_MW_FOG) {
                    R.fogMul = (s16)(w1 >> 16);
                    R.fogOff = (s16)(w1 & 0xFFFF);
                    dirty();
                } else if (index == G_MW_NUMLIGHT) {
                    R.numLights = w1 / 24;
                    if (R.numLights > 7) R.numLights = 7;
                    R.lightsDirty = 1;
                }
                break;
            }
            case G_MOVEMEM: {
                int index = w0 & 0xFF, offset = ((w0 >> 8) & 0xFF) * 8;
                const u8 *p = host(w1);
                if (p == NULL) {
                    break;
                }
                if (index == G_MV_VIEWPORT) {
                    const s16 *vp = (const s16 *)p;
                    R.vpScale[0] = vp[0] / 4.0f, R.vpScale[1] = vp[1] / 4.0f, R.vpScale[2] = vp[2] / 4.0f;
                    R.vpTrans[0] = vp[4] / 4.0f, R.vpTrans[1] = vp[5] / 4.0f, R.vpTrans[2] = vp[6] / 4.0f;
                } else if (index == G_MV_LIGHT && offset < 48) {
                    int l = offset / 24;
                    R.lookat[l][0] = p[8], R.lookat[l][1] = p[9], R.lookat[l][2] = p[10];
                    R.lightsDirty = 1;
                } else if (index == G_MV_LIGHT && offset >= 48) {
                    int l = (offset - 48) / 24;
                    if (l < 8) {
                        R.lightCol[l][0] = p[0], R.lightCol[l][1] = p[1], R.lightCol[l][2] = p[2];
                        R.lightDir[l][0] = p[8], R.lightDir[l][1] = p[9], R.lightDir[l][2] = p[10];
                        R.lightsDirty = 1;
                    }
                }
                break;
            }
            case G_TEXTURE:
                R.texScaleS = w1 >> 16;
                R.texScaleT = w1 & 0xFFFF;
                R.texTile = (w0 >> 8) & 7;
                R.texOn = ((w0 >> 1) & 0x7F) != 0;
                dirty();
                break;
            case G_GEOMETRYMODE:
                R.geometry = (R.geometry & (w0 | 0xFF000000u)) | w1;
                dirty();
                break;
            case G_SETOTHERMODE_H:
                setOther(&R.otherH, w0, w1);
                dirty();
                break;
            case G_SETOTHERMODE_L:
                setOther(&R.otherL, w0, w1);
                dirty();
                break;
            case G_RDPSETOTHERMODE:
                R.otherH = w0 & 0xFFFFFF;
                R.otherL = w1;
                dirty();
                break;
            case G_SETCOMBINE:
                R.combine0 = w0 & 0xFFFFFF;
                R.combine1 = w1;
                dirty();
                break;
            case G_SETPRIMCOLOR:
                R.prim = w1;
                dirty();
                break;
            case G_SETENVCOLOR:
                R.env = w1;
                dirty();
                break;
            case G_SETFOGCOLOR:
                R.fog = w1;
                break;
            case G_SETSCISSOR:
                R.scissor[0] = ((w0 >> 12) & 0xFFF) / 4.0f;
                R.scissor[1] = (w0 & 0xFFF) / 4.0f;
                R.scissor[2] = ((w1 >> 12) & 0xFFF) / 4.0f;
                R.scissor[3] = (w1 & 0xFFF) / 4.0f;
                R.scissorIndex = -2;
                dirty();
                break;
            case G_SETFILLCOLOR:
                R.fill = w1;
                break;
            case G_SETTIMG:
                R.timg = host(w1);
                R.timgSiz = (w0 >> 19) & 3;
                R.timgWidth = (w0 & 0xFFF) + 1;
                break;
            case G_SETTILE: {
                Tile *t = &R.tile[(w1 >> 24) & 7];
                t->fmt = (w0 >> 21) & 7, t->siz = (w0 >> 19) & 3, t->line = (w0 >> 9) & 0x1FF, t->tmem = w0 & 0x1FF;
                t->pal = (w1 >> 20) & 0xF, t->cmt = (w1 >> 18) & 3, t->maskt = (w1 >> 14) & 0xF;
                t->shiftt = (w1 >> 10) & 0xF, t->cms = (w1 >> 8) & 3, t->masks = (w1 >> 4) & 0xF, t->shifts = w1 & 0xF;
                dirty();
                break;
            }
            case G_SETTILESIZE: {
                Tile *t = &R.tile[(w1 >> 24) & 7];
                t->uls = (w0 >> 12) & 0xFFF, t->ult = w0 & 0xFFF, t->lrs = (w1 >> 12) & 0xFFF, t->lrt = w1 & 0xFFF;
                dirty();
                break;
            }
            case G_LOADBLOCK:
            case G_LOADTILE:
            case G_LOADTLUT: {
                const Tile *t = &R.tile[(w1 >> 24) & 7];
                u32 uls = (w0 >> 12) & 0xFFF, ult = w0 & 0xFFF, lrs = (w1 >> 12) & 0xFFF, lrt = w1 & 0xFFF;
                u32 bpp2 = R.timgSiz == G_IM_SIZ_4b ? 1 : 2 << (R.timgSiz - 1); // bytes per texel times 2
                Load *l;
                if (R.timg == NULL) {
                    break;
                }
                if ((w0 >> 24) == G_LOADTLUT) {
                    l = &R.tluts[R.tlutNext++ & 3];
                    l->src = R.timg + (uls >> 2) * 2;
                    l->stride = 0;
                    l->tmem = t->tmem;
                    l->words = ((lrs - uls) >> 2) + 1;
                    l->swizzled = 0;
                    loadOverwrites(R.tluts, 4, l);
                    dirty();
                    break;
                }
                l = &R.loads[R.loadNext++ & 7];
                l->tmem = t->tmem;
                if ((w0 >> 24) == G_LOADBLOCK) {
                    l->src = R.timg + (ult * R.timgWidth + uls) * bpp2 / 2;
                    l->stride = 0;
                    l->words = ((lrs + 1) * bpp2 / 2 + 7) / 8;
                    l->swizzled = (w1 & 0xFFF) == 0;
                } else {
                    l->src = R.timg + ((ult >> 2) * R.timgWidth + (uls >> 2)) * bpp2 / 2;
                    l->stride = R.timgWidth * bpp2 / 2;
                    l->words = (((lrt - ult) >> 2) + 1) * t->line;
                    l->swizzled = 0;
                }
                loadOverwrites(R.loads, 8, l);
                dirty();
                break;
            }
            case G_RDPHALF_1:
                R.rdpHalf1 = w1;
                break;
            case G_RDPHALF_2:
                R.rdpHalf2 = w1;
                break;
            case G_TEXRECT:
            case G_TEXRECTFLIP: {
                float x1 = ((w0 >> 12) & 0xFFF) / 4.0f, y1 = (w0 & 0xFFF) / 4.0f;
                float x0 = ((w1 >> 12) & 0xFFF) / 4.0f, y0 = (w1 & 0xFFF) / 4.0f;
                u32 st = cmd[1], d = cmd[3];
                float s = (s16)(st >> 16) / 32.0f, t = (s16)st / 32.0f;
                float dsdx = (s16)(d >> 16) / 1024.0f, dtdy = (s16)d / 1024.0f;
                int cycle = (R.otherH >> G_MDSFT_CYCLETYPE) & 3;
                u8 saveTile = R.texTile;
                cmd += 4;
                if (R.cimg != NULL && R.cimg == R.zimg) {
                    break;
                }
                if (cycle == 2) { // copy: 4 texels a pixel, edges inclusive
                    dsdx /= 4.0f;
                    x1 += 1.0f;
                    y1 += 1.0f;
                }
                R.texTile = (w1 >> 24) & 7;
                sCur = NULL;
                rect(x0, y0, x1, y1, s, t, s + dsdx * (x1 - x0), t + dtdy * (y1 - y0), 1);
                R.texTile = saveTile;
                sCur = NULL;
                break;
            }
            case G_FILLRECT: {
                float x1 = ((w0 >> 12) & 0xFFF) / 4.0f + 1.0f, y1 = (w0 & 0xFFF) / 4.0f + 1.0f;
                float x0 = ((w1 >> 12) & 0xFFF) / 4.0f, y0 = (w1 & 0xFFF) / 4.0f;
                u32 c = R.fill >> 16, savePrim = R.prim, save0 = R.combine0, save1 = R.combine1;
                if (R.cimg != NULL && R.cimg == R.zimg) {
                    break;
                }
                if (((R.otherH >> G_MDSFT_CYCLETYPE) & 3) == 3) {
                    u32 rgba = rgba16(c);
                    if (x0 <= 0.0f && y0 <= 0.0f && x1 * R.fbScale >= 320.0f && y1 * R.fbScale >= 240.0f) {
                        pvr_set_bg_color((rgba & 0xFF) / 255.0f, ((rgba >> 8) & 0xFF) / 255.0f,
                                         ((rgba >> 16) & 0xFF) / 255.0f);
                        break;
                    }
                    R.prim = ((rgba & 0xFF) << 24) | (((rgba >> 8) & 0xFF) << 16) | (((rgba >> 16) & 0xFF) << 8) | 0xFF;
                    // (PRIM - 0) * 1 + 0
                    R.combine0 = (3 << 20) | (6 << 15) | (3 << 12) | (7 << 9);
                    R.combine1 = (8u << 28) | (7 << 15) | (7 << 12) | (7 << 9);
                }
                sCur = NULL;
                rect(x0, y0, x1, y1, 0, 0, 0, 0, 0);
                sCur = NULL;
                R.prim = savePrim;
                R.combine0 = save0;
                R.combine1 = save1;
                break;
            }
            case G_SETCIMG:
                R.cimg = host(w1);
                R.fbScale = 320.0f / ((w0 & 0xFFF) + 1);
                dirty();
                break;
            case G_SETZIMG:
                R.zimg = host(w1);
                sDepthImage = R.zimg;
                break;
            default:
                break;
        }
    }
}

static int sReady;

static void init(void) {
    sVerts = malloc(MAX_TRI_VERTS * sizeof(GfxTriVert) + 32);
    sVerts = (GfxTriVert *)(((u32)sVerts + 31) & ~31u);
    sBatches = malloc(MAX_BATCHES * sizeof(Batch));
    sReady = sVerts != NULL && sBatches != NULL;
    if (!sReady) {
        printf("dl: no memory for the frame's batches\n");
    }
}

void portGfxDisplayListRan(void); // port_gfx.c

void portGfxRunTask(OSTask *task) {
    int i, j;

    if (!sReady) {
        init();
        if (!sReady) {
            return;
        }
    }
    sVertCount = 0;
    sBatchCount = 0;
    sFull = 0;
    sCur = NULL;
    R.frame++;
    R.mvDepth = 0;
    R.mvpDirty = 1;
    R.seenDepth = 0;
    R.cimg = R.zimg = NULL;
    R.fbScale = 1.0f;
    R.scissor[0] = R.scissor[1] = 0.0f;
    R.scissor[2] = 320.0f, R.scissor[3] = 240.0f;
    R.scissorIndex = -1;
    sScissorCount = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            R.mv[0][i][j] = R.proj[i][j] = i == j;
        }
    }
    portGfxDisplayListRan();
    run((const u32 *)task->t.data_ptr);
    if (sFull) {
        static int warned;
        if (!warned) {
            warned = 1;
            printf("dl: frame's batches full (%u vertices, %u batches)\n", (unsigned)sVertCount, (unsigned)sBatchCount);
        }
    }
    gfx_frame_queue();
    gfx_frame_submitted();
}
