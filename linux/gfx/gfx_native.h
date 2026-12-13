/* Converted display lists (build/models.bin, pc/models.bin on the Dreamcast; tools/pc_natconv.c makes it).
 *
 * A model file's display lists, worked out offline by running them through this renderer: what is left of
 * a list is its vertex loads, its triangles and its G_CULLDLs, with each run of state commands and texture
 * loads replaced by the state they come to, the textures named by their keys. Replaying one draws what
 * the list would, without decoding it or loading TMEM.
 *
 * A state record says which bits the list decides (mask) and which it inherits from whoever called it:
 * the converter runs each list from two opposite starting states and keeps the bits that come out the
 * same. Vertices stay where the game keeps them (they're read through the segments when replayed), so
 * whatever the game does to them (lighting, animation) still shows.
 *
 * Pack, little-endian: 'DKNM', u32 version, u32 sizeof(GfxState), u32 file count, then per file
 * { u32 table << 16 | index; u32 offset; u32 size } sorted, then the blocks. A block (offsets from its start):
 * u32 list count, list offset, op offset, state count, state offset; the lists sorted by offset. */
#ifndef PORT_GFX_NATIVE_H
#define PORT_GFX_NATIVE_H
#include "gfx.h"

#define NAT_VERSION 8
#define NAT_LIVE_MAX 64 /* commands in one NAT_LIVE */
#define NAT_PEND 0x8000 /* NAT_PSTRIP: the strip ends at this corner */
#define NAT_PSTRIP_MAX 16384 /* corners in one NAT_PSTRIP */
#define NAT_POINTS 1024 /* vertices a list loads that NAT_PSTRIP can name: the list's NAT_VTX ops number theirs from 0 */

enum {
    NAT_VTX = 1,   /* w0, w1: the G_VTX */
    NAT_TRI = 2,   /* w0: slots a << 16 | b << 8 | c */
    NAT_CULL = 3,  /* w0, w1: the G_CULLDL */
    NAT_STATE = 4, /* w1: state record */
    NAT_MTX = 5,   /* w0, w1: the G_MTX (run by the interpreter: matrices stay live) */
    NAT_POPMTX = 6, /* w0, w1: the G_POPMTX */
    NAT_CALL = 7,   /* w0, w1: a G_DL through segment 6, run by the interpreter: the render mode for the object's
                       alpha (renderSetSegment6AndFog), patched into object lists by renderReplaceSegment6Commands */
    NAT_SECTION = 8, /* w0, w1: an actor's optional section, a G_DL (no push) through segment 7-15, which points
                        either just after it (drawn) or at its marker, a G_NOOP with w1 = the segment (skipped:
                        replay goes on at the NAT_MARK); renderEmitSegmentNodes picks one per actor */
    NAT_MARK = 9,    /* w1: the segment; where a skipped section goes on */
    NAT_LIVE = 10,   /* w0: count, w1: file offset: commands run by the interpreter from the loaded file, the
                        state commands before a draw whose texture comes through a segment outside the file
                        (animated: eyes, water); the state after them leaves that texture to TMEM */
    NAT_STRIP = 11,  /* w0: vertex count n (3 or more); then (n + 7) / 8 ops of slots, 8 to an op, a byte each,
                        w0 then w1, low byte first. Triangle k is slots k, k+1, k+2, the first two swapped when k is
                        odd: the list's triangles in their order (corners maybe rotated), NAT_TRI's in a run joined */
    NAT_PSTRIP = 12, /* a run of strips under one state, over the list's loaded vertices rather than the 32 slots, so
                        it runs on across vertex loads and matrices (as DKR's batches: one header, the strips' corners
                        one after another). w0: corner count n; then (n + 3) / 4 ops of corners, a u16 each, low half
                        first: the vertex number, NAT_PEND on a strip's last. Vertex v is the v-th the list loaded
                        (NAT_VTX), as it was loaded. A strip's triangle k: corners k, k+1, k+2, the first two swapped
                        when k is odd */
};

typedef struct {
    GfxState value, mask;
    float texScale[2];
    u32 texScaleSet;
} NatState;

typedef struct {
    u32 offset;      /* in the model file */
    u32 op, opCount; /* first op (8 bytes each) and count */
    u8 reqSeg[2];    /* segments the list addresses the file through (0xFF: none) ... */
    u16 texAt;       /* the list's first G_SETTIMG, in commands from its start (0xFFFF: none): still a texture id
                        there means the game never resolved the list's textures, so it draws what it did */
    u32 reqRel[2];   /* ... and where in the file they must point */
    u32 check[2];    /* the list's first command, checked against the file the game loaded */
} NatList;

typedef struct {
    u32 listCount, listOff, opOff, stateCount, stateOff;
} NatBlock;

/* gfx_native.c */
void portNatFileLoaded(s32 table, s32 index, void *buf, u32 size);
const NatList *gfxNatFind(u32 host, const u32 *seg, const NatBlock **block);
extern int gGfxNative; /* 0 off, 1 replay converted lists, 2 also run the list and compare (Linux) */

/* gfx.c: the converter's view of the interpreter */
extern void (*gGfxToolCmd)(u32 w0, u32 w1, int depth); /* every command, before it runs, in draw-all mode */
extern u32 gGfxToolCmdAddr;                            /* ... and where it is */
void gfxRunListForConvert(u32 dl, const u32 *seg, const GfxState *start, const float texScale[2]);
void gfxNatRunForTool(const NatBlock *b, const NatList *l, u32 base, const u32 *seg, const GfxState *start,
                      const float texScale[2]);
void gfxToolTexScale(float *texScale);
void gfxCanonTris(GfxVtx *v, u32 count); /* each triangle turned to start at its least corner: a strip may turn them */

#endif
