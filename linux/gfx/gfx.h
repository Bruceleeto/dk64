#ifndef PORT_GFX_H
#define PORT_GFX_H
#include "port_internal.h"

/* ---- RDP state snapshot handed to the backend with every batch ---- */
typedef struct {
    u8 fmt, siz, palette, cms, cmt, masks, maskt, shifts, shiftt;
    u16 line, tmem;
    u16 uls, ult, lrs, lrt; /* 10.2 */
    u32 natKey[2];          /* converted lists (gfx_native.c): the texture's key, lo/hi; 0 = hash TMEM */
} GfxTile;

typedef struct {
    u32 cimg, cimgWidth, cimgSiz;
    u32 zimg;
    u32 combineHi, combineLo;
    u32 otherH, otherL;
    u32 geometry;
    u8 prim[4], env[4], fog[4], blend[4];
    u8 primLodFrac;
    u32 fillColor;
    u16 primDepth;
    s32 scissor[4]; /* ulx, uly, lrx, lry in screen pixels (N64 space) */
    int texOn;
    int texTile;
    int texLevels; /* G_TEXTURE max mip level: texture LOD uses tiles texTile..texTile + texLevels */
    GfxTile tiles[8];
} GfxState;

/* one vertex as drawn: clip-space position, shade color (0..1), texture coords in texels of the render tile */
typedef struct {
    float x, y, z, w;
    float r, g, b, a;
    float s, t;
} GfxVtx;

/* decoded texture (RGBA8, rows top-down); key identifies TMEM contents + params */
typedef struct {
    u32 width, height;
    u64 key;
    const u8 *rgba;
} GfxTexImage;

extern GfxState gGfx;
extern float gGfxTargetWide; /* current colour image: FBO width / (N64 width * GfxFb.scale), >= 1 */
extern u8 gGfxTmem[4096];

/* gfx_tmem.c */
void gfxTmemLoadBlock(const GfxState *st, u32 timg, u32 timgSiz, u32 timgWidth, int tile, u32 uls, u32 ult, u32 lrs, u32 dxt);
void gfxTmemLoadTile(const GfxState *st, u32 timg, u32 timgSiz, u32 timgWidth, int tile, u32 uls, u32 ult, u32 lrs, u32 lrt);
void gfxTmemLoadTlut(const GfxState *st, u32 timg, u32 timgSiz, u32 timgWidth, int tile, u32 uls, u32 ult, u32 lrs, u32 lrt);
/* decode tile `t` into an RGBA8 image (pointer valid until next decode); returns 0 if empty */
int gfxTmemDecode(const GfxState *st, int t, GfxTexImage *out);
/* the size and key gfxTmemDecode would return, without decoding (rgba NULL); 0 if empty */
int gfxTmemKey(const GfxState *st, int t, GfxTexImage *out);
u32 gfxTileWidth(const GfxTile *t);
/* whether the combiner can read the tile after texTile (TEXEL1 in either cycle; in the second cycle TEXEL0 too,
 * conservatively): when it can't, that tile's texture doesn't matter */
static inline int gfxUsesTile1(const GfxState *st) {
    u32 h = st->combineHi, l = st->combineLo, i;
    u32 c0[8] = { h >> 20 & 15, l >> 28 & 15, h >> 15 & 31, l >> 15 & 7, h >> 12 & 7, l >> 12 & 7, h >> 9 & 7, l >> 9 & 7 };
    u32 c1[8] = { h >> 5 & 15, l >> 24 & 15, h & 31, l >> 6 & 7, l >> 21 & 7, l >> 3 & 7, l >> 18 & 7, l & 7 };
    for (i = 0; i < 8; i++) {
        if (c0[i] == 2 || (i == 2 && c0[i] == 9)) {
            return 1;
        }
    }
    if (((st->otherH >> 20) & 3) == 1) {
        for (i = 0; i < 8; i++) {
            if (c1[i] == 1 || c1[i] == 2 || (i == 2 && (c1[i] == 8 || c1[i] == 9))) {
                return 1;
            }
        }
    }
    return 0;
}

/* gfx_native.c: texels for a converted list's texture key (Linux reads them from the Dreamcast's texture pack);
 * returns 0 when it has none */
int gfxNatTexels(u64 key, u32 w, u32 h, u8 *rgba);
u32 gfxTileHeight(const GfxTile *t);

/* backend (gfx_gl.c or gfx_null.c) */
void gfxBackendInit(void);
void gfxGlEnter(void); /* makes the GL context current on this thread (gfx_gl.c) */
void gfxGlLeave(void); /* and lets it go, for the next thread that draws */
void gfxBackendBeginTask(void);
void gfxBackendEndTask(void);
void gfxBackendSetColorImage(u32 addr, u32 width, u32 siz);
void gfxBackendDrawTriangles(const GfxState *st, const GfxVtx *v, u32 count);
/* A strip (gfx_native.h's NAT_STRIP): triangle k is v[k], v[k+1], v[k+2], the first two swapped when k is odd. The
 * backend culls (st->geometry's G_CULL_FRONT/BACK) and returns 0, having drawn nothing, if it can't take it whole
 * (it crosses the scissor): gfx.c then draws its triangles. Only called if gGfxBackendStrips (the Dreamcast). */
extern const int gGfxBackendStrips;
int gfxBackendDrawStrip(const GfxState *st, const GfxVtx *v, u32 count);
/* screen-space rectangle in N64 pixels (lrx/lry exclusive) */
void gfxBackendFillRect(const GfxState *st, float ulx, float uly, float lrx, float lry);
void gfxBackendTexRect(const GfxState *st, int tile, float ulx, float uly, float lrx, float lry,
                       float s, float t, float dsdx, float dtdy, int flip);
/* PORT_GFX_BLANK_SIDES: black a widened colour image left and right of the game's scissor */
void gfxBackendBlankSides(const GfxState *st);
void gfxBackendPresent(u32 fb, int black);
void gfxBackendCpuWrote(u32 addr, u32 len);
void gfxBackendSyncRdram(u32 addr, u32 len);
/* frame interpolation (gfx.c): the backend draws a VI-image task's matrix-blended replays into the in-between image
 * (offscreen images and RDRAM are left alone), keeps each in a slot and presents a slot on request. The null
 * backend has none. */
int gfxBackendInterpLevel(void); /* the player setting: 0 = 30 fps; 1, 2, 3 = up to 60, 120, 240 */
int gfxBackendSetInterp(int level); /* returns the value in effect */
void gfxBackendInterpBegin(void);
int gfxBackendInterpEnd(int slot); /* 1 when the replay drew the VI image, now kept in `slot` */
int gfxBackendPresentInterp(int slot);
void gfxInterpReset(void);
int gfxInterpQsRanges(QsRange *out);

void gfxWarnOnce(const char *key, const char *fmt, ...);
u8 *gfxHost(u32 segAddr);

/* debug pixel probe (web/src/game/debug/api.ts): the next gfx task records the RDP state of every triangle covering
 * N64 pixel (x, y); gfxProbeResult is "" until that task ran */
void gfxProbeArm(float x, float y);
const char *gfxProbeResult(void);
#endif
