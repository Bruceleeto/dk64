// meshApplyAnimation: C from the decomp_dk64 repo (its src/global/10E1D0_screen_transition.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_meshApplyAnimation
#include "common.h"
#include "actor.h"
#include "render.h"
#include "proto/global/10E1D0_screen_transition.h"
#include "proto/global/110F00_matrix.h"
#include "proto/global/13A7A0_n_sndplayer.h"
#include "proto/global/14CF0_gfx_task.h"
#include "proto/global/15050_heap.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/5650_timer_queue.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/7130_sfx.h"

extern u8 D_global_asm_8076A0B1;

extern s16 D_global_asm_80744490;

extern s16 D_global_asm_80744494;

extern u8 gTransitionPhase;

extern u8 D_global_asm_807444FC;

extern u8 is_cutscene_active;

extern u8 gPrevGameMode;

extern ALBank *D_global_asm_8076D1F8;

extern u8 sTransitionStarted;

extern u8 sTransitionRenderDelay;

extern union { f32 f; s32 bits; } sTransitionSoundPitch;
 // sound pitch, posted as raw event bits
extern struct GfSndState *sTransitionSound;
void transitionStart(u8 arg0);


/* A texture tile: texel offset into its RGBA16 image (the framebuffer or sSolidTileTexels), width and height. */
typedef struct TexTile {
    s32 offset;
    s32 width;
    s32 height;
} TexTile;


extern TexTile *D_global_asm_807FD9B4;
void fbBuildTileTable(s32 tileWidth, s32 tileHeight);


typedef struct MeshVertex {
    f32 x;
    f32 y;
    f32 z;
} MeshVertex;


typedef struct MeshCell {
    s32 v0, v1, v2, st0, st1, st2, texture;
} MeshCell;


/* Header of the transition mesh asset; the vertex, cell and column arrays follow it in the blob. */
typedef struct MeshBlob {
    /* 0x00 */ s32 vertexCount;
    /* 0x04 */ s32 cellCount;
    /* 0x08 */ MeshVertex *vertices;
    /* 0x0C */ MeshCell *cells;
    /* 0x10 */ Vtx *screenVerts[2];
    /* 0x18 */ s32 *columnCounts;
    /* 0x1C */ s32 *columnEnds;
    /* 0x20 */ s32 *columnStarts;
    /* 0x24 */ s32 tileWidth;
    /* 0x28 */ s32 tileHeight;
} MeshBlob;


enum AnimEntryKind {
    ANIM_ENTRY_END = 0,
    ANIM_ENTRY_ROTATE_GROUP = 1,
    ANIM_ENTRY_COPY_VERTEX = 2
};


typedef struct AnimEntry {
    s32 kind;
    s32 group;
    s32 start;
    s32 end;
    f32 scale;
    u32 source;
    u32 destination;
} AnimEntry;


/* Animation tail of the blob, after the mesh's column arrays. */
typedef struct AnimTable {
    s32 *counts;
    u16 **indices;
    AnimEntry *entries;
} AnimTable;
s32 meshBlobParse(MeshBlob *blob, MeshBlob **outMesh, AnimTable **outAnim, void **outEnd);
s32 meshComputeVertexRanges(MeshBlob *mesh);
extern TexTile sSolidTileTable[];
extern Gfx D_80754FC0[];
extern u16 sSolidTileTexels[];
s16 func_8070C200(f32);
void meshDrawTextured(Gfx **gdl, MeshBlob *mesh, u16 *framebuffer);


typedef f32 AnimMatrix[4][4];


void meshApplyAnimation(MeshBlob *model, AnimTable *table, s32 frame) {
    u32 sidx;
    u32 didx;
    AnimMatrix lookMtx;
    AnimMatrix rotMtx;
    AnimMatrix lookInvMtx;
    AnimMatrix xformMtx;
    AnimMatrix tmpMtx;
    s16 idx;
    s32 i;
    s32 count;
    u16 *indices;
    s32 clampedFrame;
    MeshVertex *src;
    MeshVertex *dst;
    f32 angle;
    f32 pivotX;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 x;
    f32 y;
    f32 z;
    u32 j;

    idx = 0;
    for (; table->entries[idx].kind != ANIM_ENTRY_END; idx++) {
        clampedFrame = frame;
        if (frame < table->entries[idx].start) {
            continue;
        }
        if (table->entries[idx].end < frame) {
            clampedFrame = table->entries[idx].end;
        }
        switch (table->entries[idx].kind) {
        case ANIM_ENTRY_ROTATE_GROUP:
            sidx = table->entries[idx].source;
            didx = table->entries[idx].destination;
            src = &model->vertices[sidx];
            dst = &model->vertices[didx];
            pivotX = src->x;
            dx = dst->x - pivotX;
            dy = dst->y - src->y;
            dz = dst->z - src->z;
            angle = (table->entries[idx].start - clampedFrame) * table->entries[idx].scale;
            mtxLookDirPosF(lookMtx, lookInvMtx,
                -dx, -dy, -dz,
                -pivotX, -src->y, -src->z);
            mtxRotateZDegF(rotMtx, angle);
            mtxMulAffineF(rotMtx, lookMtx, tmpMtx);
            mtxMulAffineF(lookInvMtx, tmpMtx, xformMtx);
            count = table->counts[table->entries[idx].group];
            indices = table->indices[table->entries[idx].group];
            for (i = 0; i < count; i++) {
                j = indices[i];
                x = model->vertices[j].x;
                y = model->vertices[j].y;
                z = model->vertices[j].z;
                model->vertices[j].x = x * xformMtx[0][0] + y * xformMtx[1][0] + z * xformMtx[2][0] + xformMtx[3][0];
                model->vertices[j].y = x * xformMtx[0][1] + y * xformMtx[1][1] + z * xformMtx[2][1] + xformMtx[3][1];
                model->vertices[j].z = x * xformMtx[0][2] + y * xformMtx[1][2] + z * xformMtx[2][2] + xformMtx[3][2];
            }
            break;
        case ANIM_ENTRY_COPY_VERTEX:
            sidx = table->entries[idx].source;
            didx = table->entries[idx].destination;
            model->vertices[sidx].x = model->vertices[didx].x;
            model->vertices[sidx].y = model->vertices[didx].y;
            model->vertices[sidx].z = model->vertices[didx].z;
            break;
        }
    }
}
void fbCopySetAlpha(void *dstBuf, void *srcBuf);


extern FrameMatrices *D_global_asm_8076A048;

extern Gfx *D_global_asm_8076A050[];

extern s32 D_global_asm_8076A088;

extern s32 D_global_asm_8076A08C;

extern u8 D_global_asm_8076A0A4;

extern u8 gMapLoadCountdown;

extern FrameMatrices D_global_asm_80767CE8[];

extern f32 D_global_asm_807FD888;

extern MeshBlob *sTransitionMesh;

extern u16 *sTransitionFramebufferCopy;

extern void *sTransitionMeshAsset;
void transitionRunFrame(s32 map, s32 exit);


extern void *gSegment1Data;

extern u16 gPerspNorm;

extern Gfx D_1000090[];
void transitionBeginDisplayList(FrameMatrices *frame, Gfx **outDl);
extern s32 gTransitionProgress;
extern s32 sTransitionMeshOffsetY;

extern MeshVertex *sTransitionMeshRestVertices;

extern AnimTable *sTransitionAnim;

extern u16 *D_global_asm_80744470[];
void transitionInit(void);
extern u8 sTransitionState;
void transitionMaskFramebuffer(u16 *framebuffer);
void setIntroStoryPlaying(u8 state);
u8 transitionGetState(void);


extern s8 gSfxVolume;
void transitionSetAudioVolume(f32 volumeScale, s32 isGroupActive, s32 *channels);


typedef struct TransitionChannels {
    s32 ids[4];
} TransitionChannels;
extern TransitionChannels sTransitionChannels;

extern s32 sTransitionBarY;

extern void *sTransitionBarTexture;

extern Gfx D_1000020[];

extern Mtx D_2000000;

extern Mtx D_2000200;
u8 transitionRender(Gfx **gdl, void *asset, u16 *framebuffer);

#endif
