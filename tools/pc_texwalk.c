// The Dreamcast's pre-converted textures, worked out from the game's models at build time (no game run).
//
// Runs the port's own display-list interpreter (linux/gfx/gfx.c, gfx_tmem.c) over every model in the
// game: each map (table 1), object model (table 4) and actor model (table 5), every frame of their
// texture animations included, with a backend that keeps each texture a draw looks up instead of drawing.
// The keys and texels are then the ones the Dreamcast's renderer computes when the game draws the same
// model, by construction; tools/pc_textures.c converts them.
//
// The model layouts and the way the game binds textures follow decomp_dk64 (tools/assets.py and the
// game code it cites): a G_SETTIMG whose address has segment 0 names a table-25 file, which the game
// loads and puts in the command (displayListResolveTextureImages, controllerCommandRelocateAssets,
// mapChunkLoadAssetRefs); map texture animations bind table-7 frames to segments
// (mapChunkAnimateTextures); actor texture animations bind table-25 frames (animListInit,
// animSetSegments).
//
// Layouts are read from the unswapped files (big-endian, as in the ROM); each model is then swapped
// by the game's own swapper (portAssetSwap) and run.
//
// With MODELS.bin, a second pass over the maps converts their display lists (tools/pc_natconv.c).
//
// usage: pc_texwalk PACK.v1 OVERLAYS.bin OUT.bin SOURCES.txt [MODELS.bin]
//   OUT.bin: u64 key, u32 width, u32 height, RGBA8 texels per texture (tools/pc_textures.c's input)
//   SOURCES.txt: per texture, the table and file it was loaded from and its format (to check)
#include "gfx.h"
#include <PR/mbi.h> // _SHIFTL and friends, for the gbi macros below
#include <setjmp.h>

void gfxRunListForTool(u32 dl, const u32 *seg);
// tools/pc_natconv.c
extern int gNatCapturing;
void natCapture(const GfxState *st, const GfxVtx *v, u32 count);
void natBeginFile(int table, u32 index, const u8 *native, u32 size);
void natList(u32 offset, const u32 *seg);
void natEndFile(void);
void natReplaceSegment6Commands(u32 *dl, u32 *end);
void natSection(int seg, const void *on, const void *off);
void natWrite(const char *path);
static int sConvert; // the second pass: convert the lists instead of running them
#define PC_TEXTURE_TAIL 0x400 // port/port.h: zeros after each texture file the game loads
void portAssetSwap(s32 table, s32 index, void *buffer, u32 size);
extern int gPortAssetStrict;

u32 gPortViWidth = 320;

static jmp_buf sFail;
static int sInModel;
static const char *sModelName = "";

void pc_fatal(const char *fmt, ...) {
    va_list ap;
    if (sInModel) {
        longjmp(sFail, 1);
    }
    va_start(ap, fmt);
    fprintf(stderr, "pc_texwalk: ");
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
    exit(1);
}

void pc_log(const char *fmt, ...) {
    (void)fmt;
}

// ---------------------------------------------------------------- the pack (tools/pc_pack.py, version 1)

static u8 *sPack;
static u32 sCount[32], sFirst[32], sEntries;

static u32 rd(u32 off) {
    u32 v;
    memcpy(&v, sPack + off, 4);
    return v;
}

static u32 rd32(const u8 *p) {
    u32 v;
    memcpy(&v, p, 4);
    return v;
}

static const u8 *packFile(int t, u32 k, u32 *size) {
    u32 e;
    if (t < 0 || t >= 32 || k >= sCount[t]) {
        return NULL;
    }
    e = sEntries + (sFirst[t] + k) * 8;
    *size = rd(e + 4) & 0x7FFFFFFF;
    return *size != 0 ? sPack + rd(e) : NULL;
}

static u32 be32(const u8 *b, u32 o) {
    return ((u32)b[o] << 24) | ((u32)b[o + 1] << 16) | ((u32)b[o + 2] << 8) | b[o + 3];
}

static s32 bes32(const u8 *b, u32 o) {
    return (s32)be32(b, o);
}

static s16 bes16(const u8 *b, u32 o) {
    return (s16)((b[o] << 8) | b[o + 1]);
}

// ---------------------------------------------------------------- memory the renderer reads (inside the binary,
// above 0x10000000, as gfxHost wants)

#define ARENA_SIZE (48u << 20)
static u8 sArena[ARENA_SIZE] __attribute__((aligned(16)));
static u32 sArenaUsed;
static u32 sEndDl[0x4000] __attribute__((aligned(16))); // unbound segments: G_ENDDL everywhere

static u8 *arenaPut(const void *p, u32 n) {
    u8 *at;
    sArenaUsed = (sArenaUsed + 15) & ~15u;
    if (sArenaUsed + n + 16 > ARENA_SIZE) {
        pc_fatal("%s: out of arena", sModelName);
    }
    at = sArena + sArenaUsed;
    if (p != NULL) {
        memcpy(at, p, n);
    } else {
        memset(at, 0, n);
    }
    sArenaUsed += n;
    return at;
}

// ---------------------------------------------------------------- textures loaded for the model being walked

typedef struct {
    u32 host, size;
    s16 table;
    s32 index;
} Loaded;

#define MAX_LOADED 4096
static Loaded sLoaded[MAX_LOADED];
static int sLoadedCount;

static u32 texLoad(int table, s32 index) {
    const u8 *p;
    u32 size, i;
    u8 *at;
    for (i = 0; i < (u32)sLoadedCount; i++) {
        if (sLoaded[i].table == table && sLoaded[i].index == index) {
            return sLoaded[i].host;
        }
    }
    if (index < 0 || (p = packFile(table, (u32)index, &size)) == NULL || sLoadedCount == MAX_LOADED) {
        return 0;
    }
    at = arenaPut(p, size);
    arenaPut(NULL, PC_TEXTURE_TAIL); // zeros after it, as the game loads it (port/port.h)
    portAssetSwap(table, index, at, size); // tables 7, 14 and 25: as they are
    sLoaded[sLoadedCount].host = (u32)at;
    sLoaded[sLoadedCount].size = size;
    sLoaded[sLoadedCount].table = (s16)table;
    sLoaded[sLoadedCount].index = index;
    sLoadedCount++;
    return (u32)at;
}

static const Loaded *loadedAt(u32 host) {
    int i;
    for (i = 0; i < sLoadedCount; i++) {
        if (host >= sLoaded[i].host && host < sLoaded[i].host + sLoaded[i].size) {
            return &sLoaded[i];
        }
    }
    return NULL;
}

// the game's load-time pass: G_SETTIMG with a segment-0 address names a table-25 file
static void resolveTextures(u32 *cmd, u32 *end) {
    for (; cmd + 1 < end; cmd += 2) {
        if ((cmd[0] >> 24) == G_SETTIMG && ((cmd[1] >> 24) & 0xF) == 0) {
            u32 host = texLoad(25, (s32)cmd[1]);
            cmd[1] = host != 0 ? host : 0x0F000000u; // unknown file: an unbound segment
        }
    }
}

// ---------------------------------------------------------------- what the draws looked up

// the source of each TMEM load (--wrap'd loads below): TMEM address -> file, for SOURCES.txt
static const Loaded *sTmemSrc[512];

void __real_gfxTmemLoadBlock(const GfxState *st, u32 timg, u32 timgSiz, u32 timgWidth, int tile, u32 uls, u32 ult,
                             u32 lrs, u32 dxt);
void __real_gfxTmemLoadTile(const GfxState *st, u32 timg, u32 timgSiz, u32 timgWidth, int tile, u32 uls, u32 ult,
                            u32 lrs, u32 lrt);

void __wrap_gfxTmemLoadBlock(const GfxState *st, u32 timg, u32 timgSiz, u32 timgWidth, int tile, u32 uls, u32 ult,
                             u32 lrs, u32 dxt) {
    sTmemSrc[st->tiles[tile & 7].tmem & 511] = loadedAt(timg);
    __real_gfxTmemLoadBlock(st, timg, timgSiz, timgWidth, tile, uls, ult, lrs, dxt);
}

void __wrap_gfxTmemLoadTile(const GfxState *st, u32 timg, u32 timgSiz, u32 timgWidth, int tile, u32 uls, u32 ult,
                            u32 lrs, u32 lrt) {
    sTmemSrc[st->tiles[tile & 7].tmem & 511] = loadedAt(timg);
    __real_gfxTmemLoadTile(st, timg, timgSiz, timgWidth, tile, uls, ult, lrs, lrt);
}

typedef struct {
    u64 key;
    u32 w, h;
} Seen;

#define SEEN_SLOTS (1u << 18)
static Seen sSeen[SEEN_SLOTS];
static u32 sTextures, sLookups, sModels, sModelsFailed;
static FILE *sOut, *sSources;

static void lookUpOne(const GfxState *st, int tile) {
    GfxTexImage img;
    const GfxTile *t = &st->tiles[tile & 7];
    const Loaded *src;
    u32 slot;
    sLookups++;
    if (!gfxTmemKey(st, tile & 7, &img)) {
        return;
    }
    for (slot = (u32)(img.key ^ (img.key >> 32) ^ img.width * 31 ^ img.height * 977) & (SEEN_SLOTS - 1);;
         slot = (slot + 1) & (SEEN_SLOTS - 1)) {
        Seen *s = &sSeen[slot];
        if (s->w == 0) {
            s->key = img.key;
            s->w = img.width;
            s->h = img.height;
            break;
        }
        if (s->key == img.key && s->w == img.width && s->h == img.height) {
            return;
        }
    }
    if (++sTextures == SEEN_SLOTS / 2) {
        pc_fatal("too many textures");
    }
    if (!gfxTmemDecode(st, tile & 7, &img)) {
        return;
    }
    fwrite(&img.key, 8, 1, sOut);
    fwrite(&img.width, 4, 1, sOut);
    fwrite(&img.height, 4, 1, sOut);
    fwrite(img.rgba, 4, img.width * img.height, sOut);
    src = sTmemSrc[t->tmem & 511];
    fprintf(sSources, "%016llx %u %u fmt %u siz %u table %d file %d model %s\n", (unsigned long long)img.key,
            img.width, img.height, t->fmt, t->siz, src ? src->table : -1, src ? src->index : -1, sModelName);
}

// A CI texture's key and texels depend on the TLUT mode, which lists often leave to whatever state the game
// drew with before them (the boot map's 0x5E8 is drawn with none). Record each under every mode it can meet.
static void lookUp(const GfxState *st, int tile) {
    static GfxState copy;
    static const u32 modes[] = { G_TT_NONE, G_TT_RGBA16, G_TT_IA16 };
    int i;
    if (st->tiles[tile & 7].fmt != G_IM_FMT_CI) {
        lookUpOne(st, tile);
        return;
    }
    copy = *st;
    for (i = 0; i < 3; i++) {
        copy.otherH = (st->otherH & ~(3u << G_MDSFT_TEXTLUT)) | modes[i];
        lookUpOne(&copy, tile);
    }
}

// ---------------------------------------------------------------- backend: look the textures up, draw nothing

void gfxBackendDrawTriangles(const GfxState *st, const GfxVtx *v, u32 count) {
    if (gNatCapturing) {
        natCapture(st, v, count);
        return;
    }
    if (sConvert) {
        return;
    }
    if (st->texOn) {
        lookUp(st, st->texTile); // as gfx_pvr.c: TEXEL0's tile
    }
}

void gfxBackendTexRect(const GfxState *st, int tile, float ulx, float uly, float lrx, float lry, float s, float t,
                       float dsdx, float dtdy, int flip) {
    (void)ulx, (void)uly, (void)lrx, (void)lry, (void)s, (void)t, (void)dsdx, (void)dtdy, (void)flip;
    lookUp(st, tile);
}

void gfxBackendFillRect(const GfxState *st, float ulx, float uly, float lrx, float lry) {
    (void)st, (void)ulx, (void)uly, (void)lrx, (void)lry;
}
void gfxBackendInit(void) {}
void gfxGlEnter(void) {}
void gfxGlLeave(void) {}
void gfxBackendBeginTask(void) {}
void gfxBackendEndTask(void) {}
void gfxBackendSetColorImage(u32 addr, u32 width, u32 siz) {
    (void)addr, (void)width, (void)siz;
}
void gfxBackendBlankSides(const GfxState *st) {
    (void)st;
}
void gfxBackendPresent(u32 fb, int black) {
    (void)fb, (void)black;
}
void gfxBackendCpuWrote(u32 addr, u32 len) {
    (void)addr, (void)len;
}
void gfxBackendSyncRdram(u32 addr, u32 len) {
    (void)addr, (void)len;
}
int gfxBackendInterpLevel(void) {
    return 0;
}
int gfxBackendSetInterp(int level) {
    (void)level;
    return 0;
}
void gfxBackendInterpBegin(void) {}
int gfxBackendInterpEnd(int slot) {
    (void)slot;
    return 0;
}
int gfxBackendPresentInterp(int slot) {
    (void)slot;
    return 0;
}

// ---------------------------------------------------------------- running a model's lists

static u32 sSeg[16];

static void segReset(void) {
    int i;
    for (i = 0; i < 16; i++) {
        sSeg[i] = (u32)sEndDl;
    }
}

static void run(u32 dl) {
    gfxRunListForTool(dl, sSeg);
}

// [start, end) of a model's native copy as a list of its own, ended with G_ENDDL
static u32 slice(const u8 *native, u32 start, u32 end) {
    u32 *p;
    if (end <= start) {
        return 0;
    }
    p = (u32 *)arenaPut(NULL, end - start + 8);
    memcpy(p, native + start, end - start);
    p[(end - start) / 4] = (u32)G_ENDDL << 24;
    p[(end - start) / 4 + 1] = 0;
    return (u32)p;
}

// a model's file, copied and swapped as the game has it; NULL when the swapper rejects it
static u8 *loadModel(int table, u32 k, const u8 *raw, u32 size) {
    u8 *native = arenaPut(raw, size + 8);
    memset(native + size, 0, 8);
    portAssetSwap(table, (s32)k, native, size);
    return native;
}

// Map texture animations (0x7C-byte records: u8 segment, u8 chunk (0xFF: the tree), u8 delay, u8 frame
// count, s32 table-7 frames at 0xC): the segments as `chunk` draws them at frame f. A segment none of the
// chunk's animations binds keeps the value another chunk set: the first record's for that segment.
static void bindAnims(const u8 *b, u32 ao, s32 anims, u32 chunk, s32 f) {
    s32 i, pass;
    segReset();
    for (pass = 0; pass < 2; pass++) {
        for (i = anims; i-- > 0;) {
            u32 e = ao + 4 + i * 0x7C, seg = b[e] & 0xF, cnt = b[e + 3] ? b[e + 3] : 1, host;
            if (pass == 1 && b[e + 1] != chunk) {
                continue;
            }
            host = texLoad(7, bes32(b, e + 0xC + 4 * (f % cnt)));
            if (host != 0) {
                sSeg[seg] = host;
            }
        }
    }
}

// Table 1, the map geometry (`MapFileHeader`): see decomp_dk64 tools/assets.py map_parts.
static void walkMap(u32 k, const u8 *b, u32 size, u8 *n) {
    u32 tree = be32(b, 0x30), dlb = be32(b, 0x34), vtx = be32(b, 0x38), dlEnd = size, o, i;
    s32 chunks = 0, ao = bes32(b, 0x48), anims = ao > 0 && (u32)ao + 4 <= size ? bes32(b, ao) : 0, frames = 1, f;
    s32 lists[512];
    s32 nLists = 0, c, layer;
    if (tree >= size || dlb >= size || vtx >= size) {
        return;
    }
    // the display lists run from dlBase to the next section of the file
    for (o = 0x30; o < 0x80; o += 4) {
        u32 v = be32(b, o);
        if (v > dlb && v < dlEnd) {
            dlEnd = v;
        }
    }
    resolveTextures((u32 *)(n + dlb), (u32 *)(n + (dlEnd & ~7u)));
    if (be32(b, 0x64) + 4 <= size) {
        chunks = bes32(b, be32(b, 0x64));
    }
    for (i = 0; i < (u32)anims; i++) {
        u32 e = ao + 4 + i * 0x7C;
        if (b[e + 3] > frames) {
            frames = b[e + 3];
        }
    }

    // tree node lists: a leaf draws +8, +C, +14, +10, +18, a chunk root +8; then the surfaces
    {
        static const u8 leaf[] = { 0x08, 0x0C, 0x14, 0x10, 0x18 };
        int nOff = b[tree + 0xB8] == 2 ? 1 : 5;
        for (i = 0; i < (u32)nOff; i++) {
            s32 d = bes32(b, tree + leaf[i]);
            if (d != -1 && nLists < 512) {
                lists[nLists++] = d;
            }
        }
        for (i = 0; i < b[tree + 0xC5] && nLists < 512; i++) {
            lists[nLists++] = bes32(b, tree + 0x1C + 4 * i);
        }
        o = be32(b, 0x70); // portals: dl0/dl1 at +8/+0xC of 0x10-byte entries
        if (o + 4 <= size) {
            for (i = 0; i < be32(b, o) && nLists < 510; i++) {
                s32 d0 = bes32(b, o + 4 + i * 0x10 + 8), d1 = bes32(b, o + 4 + i * 0x10 + 12);
                if (d0 != -1) {
                    lists[nLists++] = d0;
                }
                if (d1 != -1) {
                    lists[nLists++] = d1;
                }
            }
        }
    }

    if (sConvert) {
        frames = 1;
    }
    for (f = 0; f < frames; f++) {
        bindAnims(b, ao, anims, 0xFF, f);
        sSeg[7] = (u32)(n + dlb);
        sSeg[6] = (u32)(n + vtx);
        for (c = 0; c < nLists; c++) {
            if ((u32)lists[c] < dlEnd - dlb) {
                if (sConvert) {
                    natList(dlb + lists[c], sSeg);
                } else {
                    run((u32)(n + dlb + lists[c]));
                }
            }
        }
        // chunks: layer L list offset/size at 0xC + 8L of the 0x34-byte records; vertices at 0x2C from vtxBase
        for (c = 0; c < chunks && c < 4096; c++) {
            u32 e = be32(b, 0x68) + c * 0x34;
            if (e + 0x34 > size) {
                break;
            }
            bindAnims(b, ao, anims, (u32)c, f);
            sSeg[7] = (u32)(n + dlb);
            sSeg[6] = (u32)(n + vtx + be32(b, e + 0x2C));
            for (layer = 0; layer < 4; layer++) {
                s32 d = bes32(b, e + 0x0C + 8 * layer), len = bes32(b, e + 0x10 + 8 * layer);
                if (d == -1 || len <= 0 || dlb + d + len > dlEnd) {
                    continue;
                }
                // one list per cell, each opened by a 00000000 0000000N marker (a no-op) and closed by its own
                // G_ENDDL: run them all, not just the first
                {
                    u32 from = dlb + d, at;
                    if (sConvert) {
                        // what the game calls: the layer's start (most chunks) or each cell's list, past its
                        // 00000000 0000000N marker (mapChunkBuildCellTable)
                        natList(from, sSeg);
                    }
                    for (at = from; at < dlb + d + len; at += 8) {
                        if (n[at + 3] == G_ENDDL) { // native words: the opcode is the top byte
                            if (sConvert) {
                                if (at + 8 < dlb + d + len && *(u32 *)(n + at + 8) == 0) {
                                    natList(at + 16, sSeg);
                                }
                            } else {
                                run(slice(n, from, at + 8));
                            }
                            from = at + 8;
                        }
                    }
                    if (sConvert) {
                        if (*(u32 *)(n + dlb + d) == 0) {
                            natList(dlb + d + 8, sSeg);
                        }
                    } else if (from < dlb + d + len) {
                        run(slice(n, from, dlb + d + len));
                    }
                }
            }
        }
        if (anims == 0) {
            break;
        }
    }
    (void)k;
}

// Table 4, object models: DL0 (segment 10) then DL1; vertices in segment 8 (tools/assets.py model2_parts)
static Gfx sDl[64]; // the code-drawn loads below build their commands here
static void runCode(Gfx *g);
static Gfx *loadBlock(Gfx *g, u32 tex, int fmt, int siz, int w, int h, int cms, int cmt, int masks, int maskt);
static void clamped(int table, s32 id, int fmt, int siz, int w, int h);

// what 36880_model_slot.c draws for an object besides its lists: the ground sprite (modelSlotInit: header 0x28,
// a clamped block of 0x32 x 0x33, format 0x34, size 0x35) and the quads of a quad model (renderModelQuadGfx:
// 0x30-byte records after the count at quadsOff 0x70, texture and palette ids at +0 and +2 from table 7 when
// the model has texture animations, else 25; every quad is loaded with the LAST record's 0x2C..0x2F
// width/height/size/format, as modelQuadBuildOutput leaves them)
static void walkModel2Extras(const u8 *b, u32 size) {
    s16 sprite = bes16(b, 0x28);
    u32 qo = be32(b, 0x70), ta = be32(b, 0x6C), cnt, i, last;
    int table;
    if (sprite != -1) {
        clamped(25, sprite, b[0x34], b[0x35], b[0x32], b[0x33]);
    }
    if (qo + 4 > size || ta + 4 > size) {
        return;
    }
    cnt = be32(b, qo);
    if (cnt == 0 || cnt > 64 || qo + 4 + cnt * 0x30 > size) {
        return;
    }
    table = be32(b, ta) != 0 ? 7 : 25;
    last = qo + 4 + (cnt - 1) * 0x30;
    for (i = 0; i < cnt; i++) {
        u32 r = qo + 4 + i * 0x30, tex = texLoad(table, bes16(b, r)), pal;
        int w = b[last + 0x2C], h = b[last + 0x2D], siz = b[last + 0x2E], fmt = b[last + 0x2F];
        Gfx *g = sDl;
        if (tex == 0 || siz > G_IM_SIZ_32b || w == 0 || h == 0) {
            continue;
        }
        g = loadBlock(g, tex, fmt, siz, w, h, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK);
        if (fmt == G_IM_FMT_CI && siz <= G_IM_SIZ_8b) {
            if (bes16(b, r + 2) == -1 || (pal = texLoad(table, bes16(b, r + 2))) == 0) {
                continue;
            }
            gDPSetTextureImage(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, pal);
            gDPTileSync(g++);
            gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 0x100, G_TX_LOADTILE, 0, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
            gDPLoadSync(g++);
            gDPLoadTLUTCmd(g++, G_TX_LOADTILE, siz == G_IM_SIZ_4b ? 15 : 255);
            gDPPipeSync(g++);
            gDPSetTextureLUT(g++, G_TT_RGBA16);
        }
        runCode(g);
    }

    // animated quads (texAnimFindNodeFrame): a quad whose texture id is an animation's key shows each of its frames
    // (table 7); with findSecond, frame f and f + 1 blend: both RGBA16, at TMEM 0 and 0x100, clamped render tiles 0
    // and 1 of line width / 4 (renderModelQuadGfx case 1)
    if (table == 7) {
        u32 na = be32(b, ta), a, f;
        int w = b[last + 0x2C], h = b[last + 0x2D], siz = b[last + 0x2E], fmt = b[last + 0x2F];
        if (na > 32 || ta + 4 + na * 0x84 > size) {
            return;
        }
        for (a = 0; a < na; a++) {
            u32 e = ta + 4 + a * 0x84, key = be32(b, e), second = be32(b, e + 4), fc = be32(b, e + 0xC);
            if (fc == 0 || fc > 29) {
                continue;
            }
            for (f = 0; f < fc; f++) {
                u32 fa = f == 0 ? key : be32(b, e + 0xC + 4 * f), nf = (f + 1) % fc;
                u32 fb = nf == 0 ? key : be32(b, e + 0xC + 4 * nf);
                u32 texA = texLoad(7, (s32)fa), texB;
                Gfx *g = sDl;
                if (texA == 0) {
                    continue;
                }
                if (!second) {
                    if (siz <= G_IM_SIZ_32b && w && h && fmt != G_IM_FMT_CI) {
                        runCode(loadBlock(g, texA, fmt, siz, w, h, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK));
                    }
                    continue;
                }
                if ((texB = texLoad(7, (s32)fb)) == 0 || w == 0 || h == 0) {
                    continue;
                }
                gDPSetTextureImage(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, texA);
                gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
                gDPLoadSync(g++);
                gDPLoadBlock(g++, G_TX_LOADTILE, 0, 0, ((w * h * 2) >> 1) - 1, CALC_DXT(w, 2));
                gDPSetTextureImage(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, texB);
                gDPTileSync(g++);
                gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x100, G_TX_LOADTILE, 0, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
                gDPLoadSync(g++);
                gDPLoadBlock(g++, G_TX_LOADTILE, 0, 0, ((w * h * 2) >> 1) - 1, CALC_DXT(w, 2));
                gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, w / 4, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
                gDPSetTileSize(g++, G_TX_RENDERTILE, 2, 2, ((w - 1) << 2) + 2, ((h - 1) << 2) + 2);
                gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, w / 4, 0x100, 1, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
                gDPSetTileSize(g++, 1, 2, 2, ((w - 1) << 2) + 2, ((h - 1) << 2) + 2);
                runCode(g);
            }
            (void)key;
        }
    }
}

static void walkModel2(const u8 *b, u32 size, u8 *n) {
    u32 dl0, dl1, vtx;
    if (size >= 0x74) {
        walkModel2Extras(b, size);
    }
    if (size < 0x50 || b[0x1C] != 1) {
        return;
    }
    dl0 = be32(b, 0x40);
    dl1 = be32(b, 0x44);
    vtx = be32(b, 0x48);
    if (dl0 >= dl1 || dl1 > vtx || vtx > size) {
        return;
    }
    resolveTextures((u32 *)(n + dl0), (u32 *)(n + vtx));
    segReset();
    sSeg[10] = (u32)(n + dl0);
    sSeg[8] = (u32)(n + vtx);
    run(slice(n, dl0, dl1));
    run(slice(n, dl1, vtx));

    // texture animations (36880_model_slot.c modelSlotInitTexAnimNodes): at 0x6C, a count then 0x84-byte entries
    // { s32 key, findSecond, ticks, frameCount, frames 1.. at +0x10 } of table-7 ids, frame 0 being the key. In each
    // of the two lists the first G_SETTIMG naming the key shows the current frame; with findSecond the next one
    // shows the frame after it (dlFindTextureCommands)
    {
        u32 ta = be32(b, 0x6C), i, cnt, f, frames = 0;
        u32 at[2][2][32];
        if (ta + 4 > size) {
            return;
        }
        cnt = be32(b, ta);
        if (cnt > 32 || ta + 4 + cnt * 0x84 > size) {
            return;
        }
        for (i = 0; i < cnt; i++) {
            u32 e = ta + 4 + i * 0x84, key = be32(b, e), second = be32(b, e + 4), fc = be32(b, e + 0xC), l, o, k;
            if (fc > 29) {
                return;
            }
            if (fc > frames) {
                frames = fc;
            }
            for (l = 0; l < 2; l++) {
                u32 from = l == 0 ? dl0 : dl1, to = l == 0 ? dl1 : vtx;
                at[l][0][i] = at[l][1][i] = 0;
                for (k = 0, o = from; o + 8 <= to && k < (second ? 2u : 1u); o += 8) {
                    if (b[o] == G_SETTIMG && be32(b, o + 4) == key) {
                        at[l][k++][i] = o;
                    }
                    if (b[o] == G_ENDDL) {
                        break;
                    }
                }
            }
        }
        for (f = 0; f < frames; f++) {
            for (i = 0; i < cnt; i++) {
                u32 e = ta + 4 + i * 0x84, fc = be32(b, e + 0xC), l, k;
                for (k = 0; k < 2; k++) {
                    u32 fr = fc ? (f + k) % fc : 0, id = fr == 0 ? be32(b, e) : be32(b, e + 0xC + 4 * fr);
                    u32 host = texLoad(7, (s32)id);
                    for (l = 0; l < 2; l++) {
                        if (at[l][k][i] != 0) {
                            ((u32 *)(n + at[l][k][i]))[1] = host != 0 ? host : 0x0F000000u;
                        }
                    }
                }
            }
            run(slice(n, dl0, dl1));
            run(slice(n, dl1, vtx));
        }
    }
}

// Table 5, actor models (tools/assets.py actor_parts): stored pointers P are blob offsets P - [0] + 0x28;
// vertices at 0x28 (segment 3); the list runs from the first DL pointer to the pointer array. Optional
// sections (`DE 01 0X000000`, X >= 7, skipped unless a flag is set) are all drawn.
static void walkActor(const u8 *b, u32 size, u8 *n) {
    u32 base, arr, anim, dl0, pc, frames = 1, f;
    struct {
        s16 seg, flag, num;
        u32 at; // offset of the s16 frame list
    } nodes[64];
    int nNodes = 0, i;
    if (size < 0x28) {
        return;
    }
    base = be32(b, 0);
    arr = be32(b, 4) - base + 0x28;
    anim = be32(b, 0x10) - base + 0x28;
    if (arr + 4 > size) {
        return;
    }
    dl0 = be32(b, arr) - base + 0x28;
    if (dl0 >= arr) {
        return;
    }
    if (be32(b, 0x10) != 0 && anim + 2 <= size) {
        u32 o = anim + 2;
        s16 count = bes16(b, anim);
        for (i = 0; i < count && nNodes < 64 && o + 6 <= size; i++) {
            s16 num = bes16(b, o), seg = bes16(b, o + 2), flag = bes16(b, o + 4);
            nodes[nNodes].seg = seg;
            nodes[nNodes].flag = flag;
            nodes[nNodes].num = num;
            nodes[nNodes].at = o + 6;
            nNodes++;
            if ((u32)num > frames) {
                frames = num;
            }
            o += 6 + 2 * (num > 0 ? num : 0);
        }
    }
    resolveTextures((u32 *)(n + dl0), (u32 *)(n + arr));
    for (pc = dl0; pc + 8 <= arr; pc += 8) {
        u32 *w = (u32 *)(n + pc);
        if ((w[0] >> 24) == G_DL && ((w[0] >> 16) & 0xFF) == 1 && ((w[1] >> 24) & 0xF) >= 7) {
            w[0] = w[1] = 0; // draw the optional section: a no-op instead of the branch past it
        }
    }
    for (f = 0; f < frames; f++) {
        segReset();
        sSeg[3] = (u32)(n + 0x28);
        // a flagged node binds its segment to its current frame; the unflagged nodes after it address their
        // textures as offsets into that segment, back to back after it (models 140 and 142)
        for (i = 0; i < nNodes; i++) {
            u32 total = 0, k;
            u8 *group;
            int j;
            if (!nodes[i].flag || nodes[i].num <= 0) {
                continue;
            }
            for (j = i; j < nNodes && (j == i || !nodes[j].flag); j++) {
                if (nodes[j].num > 0) {
                    u32 sz;
                    s32 idx = bes16(b, nodes[j].at + 2 * (j == i ? f % nodes[i].num : 0));
                    if (packFile(25, (u32)idx, &sz) != NULL) {
                        total += (sz + 15) & ~15u;
                    }
                }
            }
            group = arenaPut(NULL, total + PC_TEXTURE_TAIL);
            for (k = 0, j = i; j < nNodes && (j == i || !nodes[j].flag); j++) {
                if (nodes[j].num > 0) {
                    u32 sz;
                    s32 idx = bes16(b, nodes[j].at + 2 * (j == i ? f % nodes[i].num : 0));
                    const u8 *p = packFile(25, (u32)idx, &sz);
                    if (p != NULL) {
                        memcpy(group + k, p, sz);
                        if (sLoadedCount < MAX_LOADED) {
                            sLoaded[sLoadedCount].host = (u32)(group + k);
                            sLoaded[sLoadedCount].size = sz;
                            sLoaded[sLoadedCount].table = 25;
                            sLoaded[sLoadedCount].index = idx;
                            sLoadedCount++;
                        }
                        k += (sz + 15) & ~15u;
                    }
                }
            }
            sSeg[nodes[i].seg & 0xF] = (u32)group;
        }
        run(slice(n, dl0, arr));
        if (nNodes == 0) {
            break;
        }
    }
}


// ---------------------------------------------------------------- textures the game's C code draws
//
// HUD, fonts, sprites, effects and the like aren't in any model: game functions load them by file and
// build the load commands themselves. Each site below builds the same commands as the function it
// names (decomp_dk64 file and function), with the same macros, so the keys match. IDs the code takes
// from tables are read from those tables in the overlays as the ROM has them (tools/pc_pack.py
// --overlays).

enum { OV_GLOBAL, OV_MENU, OV_MULTIPLAYER, OV_MINECART, OV_BONUS, OV_RACE, OV_CRITTER, OV_BOSS, OV_ARCADE, OV_JETPAC };
static u8 *sOvl;

static const u8 *ovl(int o, u32 addr, u32 n) {
    const u8 *e = sOvl + 8 + 12 * o;
    u32 vram = rd32(e), size = rd32(e + 4), off = rd32(e + 8);
    if (addr < vram || addr + n > vram + size) {
        pc_fatal("overlay %d has no 0x%08x", o, addr);
    }
    return sOvl + off + (addr - vram);
}

static u8 ovU8(int o, u32 a) {
    return *ovl(o, a, 1);
}

static s16 ovS16(int o, u32 a) {
    return bes16(ovl(o, a, 2), 0);
}

static s32 ovS32(int o, u32 a) {
    return bes32(ovl(o, a, 4), 0);
}


// runs sDl up to g and looks up every tile it set (the backend looks up whichever tile G_TEXTURE picks)
static void runCode(Gfx *g) {
    int t;
    gSPEndDisplayList(g);
    memset(gGfx.tiles, 0, sizeof gGfx.tiles);
    segReset();
    run((u32)sDl);
    for (t = 0; t < 7; t++) {
        lookUp(&gGfx, t);
    }
}

// gDPLoadTextureBlock(_4b) (the size has to be a literal token in the macro)
static Gfx *loadBlock(Gfx *g, u32 tex, int fmt, int siz, int w, int h, int cms, int cmt, int masks, int maskt) {
    switch (siz) {
    case G_IM_SIZ_4b:
        gDPLoadTextureBlock_4b(g++, tex, fmt, w, h, 0, cms, cmt, masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
        break;
    case G_IM_SIZ_8b:
        gDPLoadTextureBlock(g++, tex, fmt, G_IM_SIZ_8b, w, h, 0, cms, cmt, masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
        break;
    case G_IM_SIZ_16b:
        gDPLoadTextureBlock(g++, tex, fmt, G_IM_SIZ_16b, w, h, 0, cms, cmt, masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
        break;
    default:
        gDPLoadTextureBlock(g++, tex, fmt, G_IM_SIZ_32b, w, h, 0, cms, cmt, masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
        break;
    }
    return g;
}

static void block(int table, s32 id, int fmt, int siz, int w, int h, int cms, int cmt, int masks, int maskt) {
    u32 tex = texLoad(table, id);
    if (tex != 0) {
        runCode(loadBlock(sDl, tex, fmt, siz, w, h, cms, cmt, masks, maskt));
    }
}

static void clamped(int table, s32 id, int fmt, int siz, int w, int h) {
    block(table, id, fmt, siz, w, h, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK);
}

// 103AB0_view_effects.c gfxDrawTexturedTileGrid over the region (0, 0)-(w, h): one load per piece
static void tileGrid(u32 tex, int fmt, int bpp, u32 w, u32 h, u32 tileW, u32 tileH) {
    s32 xe = w * 32, ye = h * 32, tw = tileW << 5, th = tileH << 5, x, y;
    for (y = 0; y < ye; y += th) {
        for (x = 0; x < xe; x += tw) {
            s32 uls = (x >> 5) - 1 > 0 ? (x >> 5) - 1 : 0;
            s32 lrs = (x >> 5) + (s32)tileW < (xe >> 5) - 1 ? (x >> 5) + (s32)tileW : (xe >> 5) - 1;
            s32 ult = (y >> 5) - 1 > 0 ? (y >> 5) - 1 : 0;
            s32 lrt = (y >> 5) + (s32)tileH < (ye >> 5) - 1 ? (y >> 5) + (s32)tileH : (ye >> 5) - 1;
            Gfx *g = sDl;
            switch (bpp) {
            case 8:
                gDPLoadTextureTile(g++, tex, fmt, G_IM_SIZ_8b, w, 0, uls, ult, lrs, lrt, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                break;
            case 16:
                gDPLoadTextureTile(g++, tex, fmt, G_IM_SIZ_16b, w, 0, uls, ult, lrs, lrt, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                break;
            case 32:
                gDPLoadTextureTile(g++, tex, fmt, G_IM_SIZ_32b, w, 0, uls, ult, lrs, lrt, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                break;
            default:
                gDPLoadTextureTile_4b(g++, tex, fmt, w, 0, uls, ult, lrs, lrt, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                break;
            }
            runCode(g);
        }
    }
}

// 90D80_render_callbacks.c renderRotatedSprite: a table-14 image, in one block, or as a tile grid past 4 KB
static void sprite(s32 id, int fmt, int siz, int w, int h) {
    static const u8 bppOf[4] = { 4, 8, 16, 32 };
    int bpp = bppOf[siz & 3];
    u32 tex;
    if (((bpp * w * h) >> 3) <= 0x1000) {
        clamped(14, id, fmt, siz, w, h);
    } else if ((tex = texLoad(14, id)) != 0) {
        tileGrid(tex, fmt, bpp, w, h, bpp < 32 ? 32 : 30, bpp < 32 ? 32 : 30);
    }
}

static void sprites(s32 first, s32 last, int fmt, int siz, int w, int h) {
    s32 id;
    for (id = first; id <= last; id++) {
        sprite(id, fmt, siz, w, h);
    }
}

static void codeTextures(void) {
    s32 i, k;

    // 100180_text_font.c textFontLoadSheet / its draw: gTextFonts[font] = { firstSheet, lineCount, ... }
    for (i = 0; i < 8; i++) {
        u32 e = 0x80754A34 + 6 * i;
        s32 first = ovU8(OV_GLOBAL, e), lines = ovU8(OV_GLOBAL, e + 1);
        for (k = 0; k < lines; k++) {
            s32 sheet = first + k;
            switch (i) {
            case 6: clamped(14, sheet, G_IM_FMT_IA, G_IM_SIZ_8b, 176, 13); break;
            case 0: clamped(14, sheet, G_IM_FMT_IA, G_IM_SIZ_4b, 512, 16); break;
            case 1: clamped(14, sheet, G_IM_FMT_RGBA, G_IM_SIZ_16b, 76, 24); break;
            case 2: clamped(14, sheet, G_IM_FMT_I, G_IM_SIZ_4b, 512, 8); break;
            case 3:
            case 7: clamped(14, sheet, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32); break;
            default: clamped(14, sheet, G_IM_FMT_I, G_IM_SIZ_4b, 1024, 8); break; // 4, 5
            }
        }
    }

    // 114270_sprite_particles.c: gEffectSpriteTextureSetups[6], 0x14 bytes: u8 count, u8 type (table 25 if
    // set, else 7), u16 *images, u8 format, u8 size, u8 width, u8 height
    for (i = 0; i < 6; i++) {
        u32 e = 0x80755264 + 0x14 * i, images = (u32)ovS32(OV_GLOBAL, e + 4);
        for (k = 0; k < ovU8(OV_GLOBAL, e); k++) {
            clamped(ovU8(OV_GLOBAL, e + 1) ? 25 : 7, (u16)ovS16(OV_GLOBAL, images + 2 * k), ovU8(OV_GLOBAL, e + 8),
                    ovU8(OV_GLOBAL, e + 9), ovU8(OV_GLOBAL, e + 10), ovU8(OV_GLOBAL, e + 11));
        }
    }

    // 119370_effect_grid.c: gEffectGridAssets[176] -> EffectGridAsset: u8 width, height, format, size at 4,
    // u8 altCategory at 0xD (table 25 if set, else 7), s16 cellW, cellH, frameCount at 0xE, then
    // frameCount * width * height s16 ids; each cell drawn as a clamped block
    for (i = 0; i < 176; i++) {
        u32 a = (u32)ovS32(OV_GLOBAL, 0x80755390 + 4 * i), n;
        int table, fmt, siz, cw, ch;
        if (a == 0) {
            continue;
        }
        n = ovU8(OV_GLOBAL, a + 4) * ovU8(OV_GLOBAL, a + 5) * ovS16(OV_GLOBAL, a + 0x12);
        table = ovU8(OV_GLOBAL, a + 0xD) ? 25 : 7;
        fmt = ovU8(OV_GLOBAL, a + 6);
        siz = ovU8(OV_GLOBAL, a + 7);
        cw = ovS16(OV_GLOBAL, a + 0xE);
        ch = ovS16(OV_GLOBAL, a + 0x10);
        for (k = 0; k < (s32)n; k++) {
            clamped(table, ovS16(OV_GLOBAL, a + 0x14 + 2 * k), fmt, siz, cw, ch);
        }
    }

    // 61AA0_render_caches.c billboardSubmit: every caller passes 0x3C8 or 0x3C9, 64x64, texFormat 1 (IA8)
    clamped(7, 0x3C8, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64);
    clamped(7, 0x3C9, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64);
    // 67890_target_table.c
    block(7, 0x3C7, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, G_TX_WRAP, G_TX_WRAP, 6, 6);
    // 9BF30_projectile_ring.c: 0x30 frames from 0x1654
    for (i = 0; i < 0x30; i++) {
        clamped(25, 0x1654 + i, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32);
    }
    // 109660_background.c: gBgScrollTileAssets[8]
    for (i = 0; i < 8; i++) {
        clamped(25, ovS16(OV_GLOBAL, 0x80754CEC + 2 * i), G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 64);
    }
    // 10E1D0_screen_transition.c: bar 0x6A - (0..9)
    for (i = 0x61; i <= 0x6A; i++) {
        block(14, i, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 32, G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK);
    }
    // 103AB0_view_effects.c
    clamped(14, 0x5F, G_IM_FMT_I, G_IM_SIZ_4b, 64, 64);
    // multiplayer/0_match.c mpDrawGlyph
    block(14, 0xB9, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 8, G_TX_WRAP, G_TX_CLAMP, 3, 3);
    block(14, 0xBA, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 8, G_TX_WRAP, G_TX_CLAMP, 3, 3);
    // 90D80_render_callbacks.c
    block(25, 0x173C, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, G_TX_WRAP, G_TX_WRAP, 6, 6);

    // 41090_env_texture.c
    block(7, 0x3E0, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, G_TX_WRAP, G_TX_WRAP, 6, 6);
    for (i = 0; i < 11; i++) { // gEnvFlipbookFrames[11]: { s32 assetId, void *data }
        block(7, ovS32(OV_GLOBAL, 0x80747E0C + 8 * i), G_IM_FMT_IA, G_IM_SIZ_8b, 64, 32, G_TX_WRAP, G_TX_WRAP, 6, 5);
    }
    block(25, 0x1765, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, G_TX_WRAP, G_TX_WRAP, 5, 5);
    {
        // envTextureDrawDual: two 32x32 RGBA16 textures at TMEM 0 and 0x100, tiles 1 and 2
        u32 fast = texLoad(7, 0x3B7), slow = texLoad(7, 0x3B8);
        if (fast && slow) {
            Gfx *g = sDl;
            gDPSetTextureImage(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, fast);
            gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_WRAP, 5, G_TX_NOLOD, G_TX_WRAP, 5, G_TX_NOLOD);
            gDPLoadSync(g++);
            gDPLoadBlock(g++, G_TX_LOADTILE, 0, 0, 0x3FF, 0x200);
            gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, 1, 0, G_TX_WRAP, 5, G_TX_NOLOD, G_TX_WRAP, 5, G_TX_NOLOD);
            gDPSetTextureImage(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, slow);
            gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x100, G_TX_LOADTILE, 0, G_TX_WRAP, 5, G_TX_NOLOD, G_TX_WRAP, 5, G_TX_NOLOD);
            gDPLoadSync(g++);
            gDPLoadBlock(g++, G_TX_LOADTILE, 0, 0, 0x3FF, 0x200);
            gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x100, 2, 0, G_TX_WRAP, 5, G_TX_NOLOD, G_TX_WRAP, 5, G_TX_NOLOD);
            runCode(g);
        }
    }

    // 63EC0_effect_water.c
    block(7, 0x3C5, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, G_TX_WRAP, G_TX_WRAP, 5, 5);
    block(7, 0x3B9, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, G_TX_WRAP, G_TX_WRAP, 5, 5);
    block(7, 0x3D2, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, G_TX_WRAP, G_TX_WRAP, 5, 5);
    {
        // CI4 64x64 with a 16-colour palette
        u32 tex = texLoad(25, 0x2EE), pal = texLoad(25, 0x2EF);
        if (tex && pal) {
            Gfx *g = sDl;
            gDPSetTextureLUT(g++, G_TT_RGBA16);
            gDPLoadTextureBlock_4b(g++, tex, G_IM_FMT_CI, 64, 64, 0, G_TX_WRAP, G_TX_WRAP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
            gDPLoadTLUT_pal16(g++, 0, pal);
            runCode(g);
        }
    }
    {
        // the 0x3BA / 0x3DB pair: a block, then a second texture at TMEM 256 for tile 1
        u32 a = texLoad(7, 0x3BA), b = texLoad(7, 0x3DB);
        if (a && b) {
            Gfx *g = sDl;
            gDPLoadTextureBlock(g++, a, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_WRAP, G_TX_WRAP, 5, 5, 14, 14);
            gDPLoadMultiBlock(g++, b, 256, 1, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_WRAP, G_TX_WRAP, 5, 5, 0, 0);
            runCode(g);
        }
    }
    for (i = 0; i < 2; i++) {
        // 0xF0 and 0x75C: a 32x32 RGBA16 mip chain loaded in one block (0x550 texels)
        u32 tex = texLoad(25, i ? 0x75C : 0xF0);
        if (tex) {
            Gfx *g = sDl;
            gDPSetTextureImage(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, tex);
            gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
            gDPLoadSync(g++);
            gDPLoadBlock(g++, G_TX_LOADTILE, 0, 0, 0x54F, 0);
            gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, G_TX_RENDERTILE, 0, G_TX_WRAP, 5, G_TX_NOLOD, G_TX_WRAP, 5, G_TX_NOLOD);
            gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 0x100, 1, 0, G_TX_WRAP, 4, 1, G_TX_WRAP, 4, 1);
            gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 2, 0x140, 2, 0, G_TX_WRAP, 3, 2, G_TX_WRAP, 3, 2);
            gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, 0x150, 3, 0, G_TX_WRAP, 2, 3, G_TX_WRAP, 2, 3);
            runCode(g);
        }
    }

    // renderRotatedSprite callers (fmt, size, width, height as each passes them)
    sprite(0x2C, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0xE0, 0x80);                  // 117190_menu_transition.c
    sprites(0x2F, 0x2F, G_IM_FMT_IA, G_IM_SIZ_8b, 0x40, 0x40);              // 103AB0_view_effects.c
    sprite(0x35, G_IM_FMT_IA, G_IM_SIZ_8b, 0x40, 0x40);                     // 109660_background.c
    sprites(0x38, 0x3A, G_IM_FMT_IA, G_IM_SIZ_8b, 0x40, 0x40);              // 103AB0, BC3B0_cursor_emitters.c
    sprite(0x3B, G_IM_FMT_IA, G_IM_SIZ_8b, 0x30, 0x30);
    sprite(0x3C, G_IM_FMT_IA, G_IM_SIZ_8b, 0x40, 0x40);
    sprites(0x42, 0x49, G_IM_FMT_IA, G_IM_SIZ_8b, 0x40, 0x40);              // 103AB0, BC3B0, race minimap 0x46-0x49
    sprite(0x4A, G_IM_FMT_IA, G_IM_SIZ_8b, 0x10, 0x10);                     // race/7BD0_manager.c
    sprite(0x4B, G_IM_FMT_IA, G_IM_SIZ_8b, 0x40, 0x40);
    for (i = 0; i < 13; i++) { // 103AB0 lens flare: gLensFlareSprites[13] (0x10 bytes), texOffset (s8 at 0xC) + 0x4D
        sprite(0x4D + (s8)ovU8(OV_GLOBAL, 0x80754AF0 + i * 0x10 + 0xC), G_IM_FMT_IA, G_IM_SIZ_8b, 0x40, 0x40);
    }
    sprites(0x5A, 0x5D, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0x30, 0x2A);           // 10D2D0_health_hud.c, pause menu
    sprite(0x60, G_IM_FMT_I, G_IM_SIZ_4b, 0x40, 0x40);                      // multiplayer/0_match.c
    sprites(0x61, 0x61 + 38, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0x28, 0x33);      // A2F10.c: bannerId (0-38) + 0x61
    sprites(0x83, 0x8E, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0x20, 0x10);           // ANIM_TEX: %12 + 0x83
    sprites(0x8F, 0x9E, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0x20, 0x20);           // 90D80: & 0xF + 0x8F
    sprite(0x9F, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0x20, 0x20);                  // ACDC0_pause_menu.c
    sprite(0xA0, G_IM_FMT_IA, G_IM_SIZ_4b, 0x20, 0x20);                     // menu/3E10_screens.c
    sprite(0xA1, G_IM_FMT_IA, G_IM_SIZ_4b, 0x40, 0x40);

    // A8400_text_box.c renderTextureSprite: 14:(animFrame % 16 / 2) + 0x52, IA8 96x64 in 32x32 pieces
    for (i = 0; i < 8; i++) {
        u32 tex = texLoad(14, 0x52 + i);
        if (tex) {
            tileGrid(tex, G_IM_FMT_IA, 8, 96, 64, 32, 32);
        }
    }

    // critter/0_groups.c: RGBA16 clamped blocks. Type 1 (0x7A/0x7B, or 0x80/0x81 for the other flapper) body 32x16
    // and wings 32x48; type 3 (0x77-0x79) 32x32; type 2 (0x7C-0x7F) 48x32; type 4 (0x82) 32x16
    {
        static const s16 body[] = { 0x7A, 0x80, 0x82 }, wings[] = { 0x7B, 0x81 };
        for (i = 0; i < 3; i++) {
            block(14, body[i], G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 16, G_TX_CLAMP, G_TX_CLAMP, 5, 4);
        }
        for (i = 0; i < 2; i++) {
            block(14, wings[i], G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 48, G_TX_CLAMP, G_TX_CLAMP, 5, 6);
        }
        for (i = 0x77; i <= 0x79; i++) {
            block(14, i, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, G_TX_CLAMP, G_TX_CLAMP, 5, 5);
        }
        for (i = 0x7C; i <= 0x7F; i++) {
            block(14, i, G_IM_FMT_RGBA, G_IM_SIZ_16b, 48, 32, G_TX_CLAMP, G_TX_CLAMP, 6, 5);
        }
    }

    // menu/3E10_screens.c: 32x64 RGBA16 sprite pairs. Split-screen pick: id = players * 6 + split * 2 + 0x98 and
    // id + 1; multiplayer map pick: 0xB2 + map with id + 4, or 0xB1 with 0xB5. Every 4096-byte file in 0x98..0xB8
    for (i = 0x98; i <= 0xB8; i++) {
        u32 size;
        if (packFile(14, i, &size) != NULL && size == 0x1000) {
            sprite(i, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0x20, 0x40);
        }
    }

    // menu/E550_option_lights.c: 0xB0 (I4, 204 wide) in 0x66 x 0x29 pieces, x 0 and 0x66, y 0 and 0x29
    {
        u32 tex = texLoad(14, 0xB0);
        s32 x, y;
        for (y = 0; tex && y != 0x52; y += 0x29) {
            for (x = 0; x != 0xCC; x += 0x66) {
                Gfx *g = sDl;
                gDPLoadTextureTile_4b(g++, tex, G_IM_FMT_I, 204, 0, x, y, x + 0x66, y + 0x29, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                runCode(g);
            }
        }
    }
    // menu/0_main_state.c: 0xA3 (I4, 240x150) in 30x30 pieces; 0xA2 and 0x44 as blocks
    {
        u32 tex = texLoad(14, 0xA3);
        s32 x, y;
        for (y = 0; tex && y < 150; y += 30) {
            for (x = 0; x < 240; x += 30) {
                Gfx *g = sDl;
                gDPLoadTextureTile_4b(g++, tex, G_IM_FMT_I, 240, 150, x, y, x + 30, y + 30, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                runCode(g);
            }
        }
    }
    block(14, 0xA2, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, 5, 5);
    block(14, 0x44, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, 6, 6);
}

// table 4 as renderModelAnimatedSlot draws it (modelSlotInitFromAsset): segment 10 at list A, 8 at the
// vertices, then G_DL to list A and list B, both in the file. With texture animations it draws per-frame
// copies of the lists instead, so those objects aren't converted.
static void convertModel2(const u8 *b, u32 size, u8 *n) {
    u32 dl0, dl1, vtx, ta;
    if (size < 0x74 || b[0x1C] != 1) {
        return;
    }
    dl0 = be32(b, 0x40);
    dl1 = be32(b, 0x44);
    vtx = be32(b, 0x48);
    ta = be32(b, 0x6C);
    if (dl0 >= dl1 || dl1 > vtx || vtx > size || (ta + 4 <= size && be32(b, ta) != 0)) {
        return;
    }
    resolveTextures((u32 *)(n + dl0), (u32 *)(n + vtx));
    natReplaceSegment6Commands((u32 *)(n + dl0), (u32 *)(n + vtx));
    segReset();
    sSeg[10] = (u32)(n + dl0);
    sSeg[8] = (u32)(n + vtx);
    natList(dl0, sSeg);
    natList(dl1, sSeg);
}

// Table 5, actor models, as controllerAnimStateLoadAsset prepares them and renderActorDisplayList draws them:
// segment 3 the vertices (0x28), 4 the bone matrices (G_MTX, run live), 7-15 the optional sections
// (controllerBuildSubcommandList; renderEmitSegmentNodes points each at the section or at its marker)
static void convertActor(const u8 *b, u32 size, u8 *n) {
    u32 base, arr, dl0, pc, i, cnt;
    if (size < 0x28) {
        return;
    }
    base = be32(b, 0);
    arr = be32(b, 4) - base + 0x28;
    cnt = b[0x21];
    if (cnt == 0 || arr + 4 * cnt > size) {
        return;
    }
    dl0 = be32(b, arr) - base + 0x28;
    if (dl0 >= arr || dl0 < 0x28) {
        return;
    }
    resolveTextures((u32 *)(n + dl0), (u32 *)(n + arr));
    natReplaceSegment6Commands((u32 *)(n + dl0), (u32 *)(n + arr));
    for (pc = dl0; pc + 8 <= arr; pc += 8) {
        const u32 *w = (const u32 *)(n + pc);
        if ((w[0] >> 24) == G_DL && ((w[0] >> 16) & 0xFF) == G_DL_NOPUSH) {
            u32 seg = (w[1] << 4) >> 28, m;
            for (m = dl0; m + 8 <= arr; m += 8) {
                const u32 *c = (const u32 *)(n + m);
                if ((c[0] >> 24) == 0 && c[1] == seg) {
                    break;
                }
            }
            if (seg >= 7 && m + 8 <= arr && (w[1] & 0x00FFFFFF) == 0) {
                natSection((int)seg, w + 2, n + m);
            }
        }
    }
    segReset();
    sSeg[3] = (u32)(n + 0x28);
    for (i = 0; i < cnt; i++) {
        u32 at = be32(b, arr + 4 * i) - base + 0x28;
        if (at >= dl0 && at < arr) {
            natList(at, sSeg);
        }
    }
}

static void walkTable(int table) {
    u32 k, size;
    char name[32];
    for (k = 0; k < sCount[table]; k++) {
        const u8 *raw = packFile(table, k, &size);
        u32 mark = sArenaUsed;
        u8 *native;
        if (raw == NULL || size < 0x80) {
            continue;
        }
        snprintf(name, sizeof name, "%d/%u", table, k);
        sModelName = name;
        sLoadedCount = 0;
        memset(sTmemSrc, 0, sizeof sTmemSrc);
        sInModel = 1;
        if (setjmp(sFail)) {
            sInModel = 0;
            sArenaUsed = mark;
            sModelsFailed++;
            continue;
        }
        native = loadModel(table, k, raw, size);
        if (sConvert) {
            if (table == 1 || table == 4 || table == 5) {
                natBeginFile(table, k, native, size);
                if (table == 1) {
                    walkMap(k, raw, size, native);
                } else if (table == 4) {
                    convertModel2(raw, size, native);
                } else {
                    convertActor(raw, size, native);
                }
                natEndFile();
            }
        } else if (table == 1) {
            walkMap(k, raw, size, native);
        } else if (table == 4) {
            walkModel2(raw, size, native);
        } else {
            walkActor(raw, size, native);
        }
        sInModel = 0;
        sArenaUsed = mark;
        sModels++;
    }
}

static u8 *readAll(const char *path, long *lenOut) {
    FILE *f = fopen(path, "rb");
    long len;
    u8 *p;
    if (f == NULL) {
        pc_fatal("can't open %s", path);
    }
    fseek(f, 0, SEEK_END);
    len = ftell(f);
    fseek(f, 0, SEEK_SET);
    p = malloc(len);
    if (p == NULL || fread(p, 1, len, f) != (size_t)len) {
        pc_fatal("can't read %s", path);
    }
    fclose(f);
    if (lenOut != NULL) {
        *lenOut = len;
    }
    return p;
}

int main(int argc, char **argv) {
    u32 t, i, total = 0;
    if (argc != 5 && argc != 6) {
        pc_fatal("usage: pc_texwalk PACK.v1 OVERLAYS.bin OUT.bin SOURCES.txt [MODELS.bin]");
    }
    sOvl = readAll(argv[2], NULL);
    if (memcmp(sOvl, "DKOV", 4) != 0) {
        pc_fatal("%s isn't an overlay file", argv[2]);
    }
    sPack = readAll(argv[1], NULL);
    if (memcmp(sPack, "DKPK", 4) != 0 || rd(4) != 1) {
        pc_fatal("%s isn't a version 1 pack", argv[1]);
    }
    sEntries = rd(rd(8) + 4);
    for (t = 0; t < 32; t++) {
        sCount[t] = rd(rd(8) + t * 8);
        sFirst[t] = total;
        total += sCount[t];
    }
    for (i = 0; i < sizeof sEndDl / 4; i += 2) {
        sEndDl[i] = (u32)G_ENDDL << 24;
    }
    gPortAssetStrict = 0;
    sOut = fopen(argv[3], "wb");
    sSources = fopen(argv[4], "w");
    if (sOut == NULL || sSources == NULL) {
        pc_fatal("can't write %s or %s", argv[3], argv[4]);
    }
    walkTable(1);
    walkTable(4);
    walkTable(5);
    {
        u32 mark = sArenaUsed;
        sModelName = "code";
        sLoadedCount = 0;
        codeTextures();
        sArenaUsed = mark;
    }
    if (fclose(sOut) != 0 || fclose(sSources) != 0) {
        pc_fatal("can't write %s", argv[3]);
    }
    printf("pc_texwalk: %u models (%u rejected), %u lookups, %u textures\n", sModels, sModelsFailed, sLookups,
           sTextures);
    if (argc == 6) {
        sConvert = 1;
        walkTable(1);
        walkTable(4);
        walkTable(5);
        natWrite(argv[5]);
    }
    return 0;
}
