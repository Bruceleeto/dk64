// billboardRenderQueued: C from the decomp_dk64 repo (its src/global/61AA0_render_caches.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_billboardRenderQueued
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "render.h"
#include "sched.h"
#include "proto/global/15050_heap.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
extern Gfx sSeg6RenderModesOverride[6][2];
extern Gfx sSeg6RenderModes[6][2];
extern Gfx sSeg6RenderModesFog[6][2];


extern u8 gSegment6Override;
void renderSetSegment6Override(u8 enabled);
void renderReplaceSegment6Commands(Gfx *start, void *end);


extern PlayerStruct *character_change_array;

extern u8 cc_player_index;

extern s32 current_map;
#define R2A_SQ(x) ((x) * (x))
void renderCalcPlayerDistanceAlpha(f32 x, f32 y, f32 z, f32 maxDist, s16 actorType, s16 *outAlpha);


extern f32 gCsFadeLevel;
f32 renderAdjustActorDistance(s16 actorType, f32 dist);
Gfx *renderSetSegment6AndFog(Gfx *gdl, s16 fogAlpha, u8 override);


extern f32 gDefaultFovCos;

extern f32 gViewFovScaledCos;
f32 renderScaleDistanceByFov(f32 dist);


typedef struct {
    s32 lastUsedFrame;
    s16 assetId;
    s16 pad6;
    void *texture;
} BillboardCacheEntry;

extern BillboardCacheEntry D_global_asm_807F8E90[4];

extern u16 gBillboardFlags;
void billboardCacheInit(void);


extern u8 D_global_asm_807F8E88;
void billboardCacheEvictStale(void);
void billboardSetFlags(s16 flags);


typedef struct {
    Mtx matrices[2];
    Vtx verts[2][4];
    u16 renderFlags;
    u8 cacheIndex;
    u8 texWidth;
    u8 texHeight;
    u8 texFormat;
    u8 alpha;
    s8 layer;
} BillboardData;

extern BillboardData D_global_asm_807F7F10[16];

extern u8 D_global_asm_807444FC;
void billboardSubmit(Actor *actor, s16 assetId, s16 texWidth, s16 texHeight, s16 halfWidth, s16 halfHeight, u8 texFormat, s16 fadeDistance, u8 alpha, s16 rotY, f32 xRatio);
void billboardSetVertex(Vtx *vtx, s16 x, s16 z, s16 s, s16 t);


Gfx *billboardRenderQueued(Gfx *gdl, s16 layer) {
    s32 i;
    u8 *prevTex;
    s32 blendMode;
    s32 found;
    u8 *curTex;

    i = 0;
    prevTex = NULL;
    blendMode = 1;
    found = 0;
    while (i < D_global_asm_807F8E88 && found == 0) {
        if (layer == D_global_asm_807F7F10[i].layer) {
            found = 1;
        }
        i++;
    }
    if (found == 0) {
        return gdl;
    }

    gDPPipeSync(gdl++);
    gDPSetRenderMode(gdl++, G_RM_AA_ZB_XLU_DECAL, G_RM_AA_ZB_XLU_DECAL2);
    gSPClearGeometryMode(gdl++, -1);
    gSPSetGeometryMode(gdl++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gDPSetCycleType(gdl++, G_CYC_1CYCLE);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetCombineMode(gdl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);

    for (i = 0; i < D_global_asm_807F8E88; i++) {
        if (layer == D_global_asm_807F7F10[i].layer) {
            gDPPipeSync(gdl++);
            if (blendMode != 0 && (D_global_asm_807F7F10[i].renderFlags & 1)) {
                gDPSetRenderMode(gdl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
                blendMode = 0;
            }
            if (blendMode == 0 && !(D_global_asm_807F7F10[i].renderFlags & 1)) {
                gDPSetRenderMode(gdl++, G_RM_AA_ZB_XLU_DECAL, G_RM_AA_ZB_XLU_DECAL2);
                blendMode = 1;
            }
            gDPSetPrimColor(gdl++, 0, 0, 0, 0, 0, D_global_asm_807F7F10[i].alpha);
            curTex = D_global_asm_807F8E90[D_global_asm_807F7F10[i].cacheIndex].texture;
            if (curTex != prevTex) {
                prevTex = curTex;
                switch (D_global_asm_807F7F10[i].texFormat) {
                case G_IM_SIZ_4b:
                    gDPLoadTextureBlock_4b(
                        gdl++,
                        OS_PHYSICAL_TO_K0(curTex),
                        G_IM_FMT_IA,
                        D_global_asm_807F7F10[i].texWidth,
                        D_global_asm_807F7F10[i].texHeight,
                        0,
                        G_TX_CLAMP,
                        G_TX_CLAMP,
                        G_TX_NOMASK,
                        G_TX_NOMASK,
                        G_TX_NOLOD,
                        G_TX_NOLOD
                    );
                    break;
                case G_IM_SIZ_8b:
                    gDPLoadTextureBlock(
                        gdl++,
                        OS_PHYSICAL_TO_K0(D_global_asm_807F8E90[D_global_asm_807F7F10[i].cacheIndex].texture),
                        G_IM_FMT_IA,
                        G_IM_SIZ_8b,
                        D_global_asm_807F7F10[i].texWidth,
                        D_global_asm_807F7F10[i].texHeight,
                        0,
                        G_TX_CLAMP,
                        G_TX_CLAMP,
                        G_TX_NOMASK,
                        G_TX_NOMASK,
                        G_TX_NOLOD,
                        G_TX_NOLOD
                    );
                    break;
                }
            }
            gSPMatrix(gdl++, osVirtualToPhysical(&D_global_asm_807F7F10[i].matrices[D_global_asm_807444FC]), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
            gSPVertex(gdl++, osVirtualToPhysical(&D_global_asm_807F7F10[i].verts[D_global_asm_807444FC][0]), 4, 0);
            gSP2Triangles(gdl++, 0, 3, 1, 0, 0, 2, 3, 0);
            gSPPopMatrix(gdl++, G_MTX_MODELVIEW);
        }
    }
    gDPPipeSync(gdl++);
    return gdl;
}



typedef struct MatrixCacheNode {
    f32 lightR;
    f32 lightG;
    f32 lightB;
    u32 lastUsedFrame;
    s32 allocSize;
    struct MatrixCacheNode *hashNext;
    struct MatrixCacheNode *hashPrev;
    struct MatrixCacheNode *listNext;
    struct MatrixCacheNode *listPrev;
    s16 cellId;
    s16 vtxCount;
    u8 subType;
    u8 lightCount;
    u8 pad2A[6];
    LightTrigger lights[1];
} MatrixCacheNode;


extern MatrixCacheNode *D_global_asm_807F8EC0[100];

extern MatrixCacheNode *D_global_asm_807F9050;

extern MatrixCacheNode *D_global_asm_807F9054;

extern u32 gMatrixCacheBytes;

extern u16 gMatrixCacheCount;

extern u32 gMatrixCacheLimit;
void matrixCacheInit(s32 limit);
s32 mapIsBonusOrSpecial(void);


extern s16 D_global_asm_807F9058;

extern s16 D_global_asm_807F905A;
void matrixCacheResetStats(void);


extern f32 *D_global_asm_8076A0B4;

extern f32 *D_global_asm_8076A0B8;

extern f32 *D_global_asm_8076A0BC;
#define DIFF(a, b) (((b) < (a)) ? ((a) - (b)) : -((a) - (b)))
void *matrixCacheLookup(s32 lightCount, s32 chunkIndex, s16 cellId, u8 subType);
void *matrixCacheInsert(s32 lightCount, s32 chunkIndex, s16 cellId, u8 subType, s32 vtxCount, u8 insertAtTail);
s32 matrixCacheEvict(u8 checkLimit, s16 minAge);
s32 matrixCacheDecayLimit(void);
s32 matrixCacheHash(s32 lightCount, s16 cellId, u8 subType);


extern u32 gMatrixCacheSavedLimit;
void matrixCacheSetDefaultLimit(void);
void matrixCacheRestoreLimit(void);

#endif
