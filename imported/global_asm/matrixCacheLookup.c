// matrixCacheLookup: C from the decomp_dk64 repo (its src/global/61AA0_render_caches.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_matrixCacheLookup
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
Gfx *billboardRenderQueued(Gfx *gdl, s16 layer);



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

void *matrixCacheLookup(s32 lightCount, s32 chunkIndex, s16 cellId, u8 subType) {
    MatrixCacheNode *node;
    s32 i;
    s32 j;
    u8 mismatch;
    LightTrigger *cand;
    LightTrigger *lights;

    D_global_asm_807F9058++;
    node = D_global_asm_807F8EC0[matrixCacheHash(lightCount, cellId, subType)];
    while (node != NULL) {
        if (lightCount == node->lightCount && cellId == node->cellId && node->subType == subType) {
            if (node->lightR == D_global_asm_8076A0B4[chunkIndex] && node->lightG == D_global_asm_8076A0B8[chunkIndex] && node->lightB == D_global_asm_8076A0BC[chunkIndex]) {
                lights = node->lights;
                i = 0;
                mismatch = 0;
                for (; !mismatch && i < lightCount; i++) {
                    mismatch = 1;
                    for (j = 0; mismatch && j < lightCount; j++) {
                        cand = &D_global_asm_807F78C0[j];
                        if (cand->type == LIGHT_SPOT) {
                            if (lights[i].x == cand->x && lights[i].y == cand->y && lights[i].z == cand->z &&
                                DIFF(cand->dirX, lights[i].dirX) < 0.05 &&
                                DIFF(cand->dirY, lights[i].dirY) < 0.05 &&
                                DIFF(cand->dirZ, lights[i].dirZ) < 0.05 &&
                                DIFF(cand->r, lights[i].r) < 0.05 &&
                                DIFF(cand->g, lights[i].g) < 0.05 &&
                                DIFF(cand->b, lights[i].b) < 0.05 &&
                                lights[i].cosOuter == cand->cosOuter && lights[i].cosInner == cand->cosInner) {
                                mismatch = 0;
                            }
                        } else if (lights[i].x == cand->x && lights[i].y == cand->y && lights[i].z == cand->z &&
                                   DIFF(cand->r, lights[i].r) < 0.05 &&
                                   DIFF(cand->g, lights[i].g) < 0.05 &&
                                   DIFF(cand->b, lights[i].b) < 0.05 &&
                                   lights[i].invFalloffLength == cand->invFalloffLength) {
                            mismatch = 0;
                        }
                    }
                }
                if (!mismatch) {
                    node->lastUsedFrame = object_timer;
                    D_global_asm_807F905A++;
                    if (node->listPrev != NULL) {
                        if (node->listNext == NULL) {
                            D_global_asm_807F9054 = node->listPrev;
                        }
                        node->listPrev->listNext = node->listNext;
                        if (node->listNext != NULL) {
                            node->listNext->listPrev = node->listPrev;
                        }
                        D_global_asm_807F9050->listPrev = node;
                        node->listPrev = NULL;
                        node->listNext = D_global_asm_807F9050;
                        D_global_asm_807F9050 = node;
                    }
                    return &lights[lightCount];
                }
            }
        }
        node = node->hashNext;
    }
    return NULL;
}
void *matrixCacheInsert(s32 lightCount, s32 chunkIndex, s16 cellId, u8 subType, s32 vtxCount, u8 insertAtTail);
s32 matrixCacheEvict(u8 checkLimit, s16 minAge);
s32 matrixCacheDecayLimit(void);
s32 matrixCacheHash(s32 lightCount, s16 cellId, u8 subType);


extern u32 gMatrixCacheSavedLimit;
void matrixCacheSetDefaultLimit(void);
void matrixCacheRestoreLimit(void);

#endif
