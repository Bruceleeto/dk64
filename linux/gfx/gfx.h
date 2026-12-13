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
extern u32 gGfxTmemGen; /* goes up whenever TMEM is written */
/* loads are recorded and made only when TMEM's bytes are needed (gfx_tmem.c) */
void gfxTmemSync(void);        /* make the loads still pending */
void gfxTmemForgetLoads(void); /* sync, and stop naming textures by the loads so far (TMEM is about to be copied) */
void gfxTmemDropLoads(void);   /* drop the pending loads (TMEM is about to be overwritten whole) */
void gfxTexFileLoaded(void *buf, u32 size); /* a file the game loaded: its bytes stay put until it goes */
void gfxTexFileFreed(void *p);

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
int gfxNatHas(const u32 natKey[2], u32 w, u32 h); /* the pack has texels for this key and size (Linux) */
u32 gfxTileHeight(const GfxTile *t);

/* backend (gfx_gl.c or gfx_null.c) */
void gfxBackendInit(void);
void gfxGlEnter(void); /* makes the GL context current on this thread (gfx_gl.c) */
void gfxGlLeave(void); /* and lets it go, for the next thread that draws */
void gfxBackendBeginTask(void);
void gfxBackendEndTask(void);
void gfxBackendSetColorImage(u32 addr, u32 width, u32 siz);
void gfxBackendDrawTriangles(const GfxState *st, const GfxVtx *v, u32 count);
/* Converted strips under one state (gfx_native.h's NAT_PSTRIP, NAT_STRIP), as DKR draws a batch: nv vertices, each
 * worked out once, and nc corners, corner[k] the vertex's index, GFX_CORNER_END on a strip's last. A strip's triangle
 * k: its corners k, k+1, k+2, the first two swapped when k is odd. Only called if gGfxBackendStrips (the Dreamcast).
 * The backend culls (st->geometry's G_CULL_FRONT/BACK) and keeps what it works out for a state (header, colour
 * formula, texture) under stateId, the same number whenever st and the texture scale are the same. It writes to
 * skip[] the triangles it didn't draw (behind the near plane, crossing the scissor), as the corner index of the
 * triangle's first corner, GFX_SKIP_ODD when it is an odd triangle of its strip, and returns how many: gfx.c draws
 * those one by one. */
#define GFX_CORNER_END 0x8000
#define GFX_SKIP_ODD 0x80000000u
#define GFX_BATCH_VERTS 2304 /* vertices in one call */
extern int gGfxBackendStrips; /* not const: a const weak 0 is folded into gfx.c, and the backend's 1 never seen */
/* A vertex after the RSP, 32 bytes: what the Dreamcast sends for it (x, y, z, u, v, argb), and its outcode. */
typedef struct {
    float x, y, z;         /* screen position in the backend's pixels (gfxBackendScreenMap), z = 1/w */
    float u, v;            /* texels (render tile scale applied) */
    u32 argb;              /* shade, 8 bits a channel (alpha the fog factor with G_FOG) */
    u32 clip;              /* outcode: 1/2 x, 4/8 y, 16 near, 32 far; GFX_CLIP_NODIRECT */
    float w;               /* clip space w */
} GfxPoint;
#define GFX_CLIP_OUT 63          /* the outcode bits */
#define GFX_CLIP_NODIRECT 64     /* behind the near plane or w <= 0: x, y and z can't be drawn as they are */
/* what only near-plane clipping, G_BRANCH_Z and the debug probe read, kept apart */
typedef struct {
    float x, y, z;         /* clip space (w is the point's) */
    float sz;              /* N64 screen depth, for G_BRANCH_Z */
    s16 ob[3];             /* object-space position, for the debug probe */
} GfxPointCold;
/* N64 pixels of a colour image cimgWidth wide to the backend's: x * ax + bx, y * ay (Linux: N64 pixels) */
void gfxBackendScreenMap(u32 cimgWidth, float *ax, float *bx, float *ay);

/* the backend draws a converted list's strips straight from its vertices (gGfxBackendPoints): corners are indices
 * into p (GFX_CORNER_END on a strip's last); returns the triangles it left to the caller, as gfxBackendDrawBatch */
extern int gGfxBackendPoints;
/* The backend draws a triangle as it comes (the Dreamcast, as OoT's port does): no batch. 0: the caller batches it. */
extern int gGfxBackendDirect;
int gfxBackendTri(const GfxState *st, u32 stateId, const GfxPoint *a, const GfxPoint *b, const GfxPoint *c);
u32 gfxBackendDrawPoints(const GfxState *st, u32 stateId, const GfxPoint *p, u32 np, const u16 *corner, u32 nc,
                         u32 *skip);
u32 gfxBackendDrawBatch(const GfxState *st, u32 stateId, const GfxVtx *v, u32 nv, const u16 *corner, u32 nc,
                        u32 *skip);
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
