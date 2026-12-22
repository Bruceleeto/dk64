// mapChunksApplyLights: C from the decomp_dk64 repo (its src/global/55B20_map_chunk.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_mapChunksApplyLights
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "sched.h"
#include "map.h"
#include "render.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/15050_heap.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5DE10_fog.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/63EC0_effect_water.h"
#include "proto/global/67890_target_table.h"
#include "proto/global/68960_fog_distance.h"
#include "proto/global/6AD90_collision.h"
extern s32 D_807482F0;
extern s32 gMapChunkFrustumCaptureIndex;


typedef struct MapPortalSlot {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 chunk;
    /* 0x4 */ s16 target;
    /* 0x6 */ s16 maxDist;
    /* 0x8 */ u8 seen;
    /* 0x9 */ u8 enabled;
} MapPortalSlot;


extern MapPortalSlot *D_global_asm_807F6C1C;
extern s32 D_global_asm_807F6C20;
extern struct MapGridPoint *D_global_asm_807F6C24;
extern s32 D_global_asm_807F6C28;
extern u8 *D_global_asm_807F6C2C;
extern s16 sMapPortalChunkStack[20];
extern s16 sMapVisibleChunks[20];
extern s32 sMapVisibleChunkCount;
extern s32 D_807F6C84;
 // unreferenced word between the chunk count and sMapClipQuad
typedef struct MapVec3 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} MapVec3;
extern MapVec3 sMapClipQuad[4];
extern u8 D_807F6CB8[0xC0];
extern MapVec3 sMapClippedPoly[20];
extern MapVec3 sMapClipScratchA[20];
extern MapVec3 sMapClipScratchB[20];
extern u8 D_global_asm_807F7048[16];
extern u8 D_global_asm_807F7058;
extern u8 D_global_asm_807F7060[16];
extern u8 D_global_asm_807F7070;
extern Mtx *D_global_asm_807F7074;
extern u8 D_global_asm_807F7078[0x32];
extern u8 D_global_asm_807F70AA;
extern u8 D_global_asm_807F70AB;
extern s32 D_global_asm_807F70AC;


extern f32 *D_global_asm_8076A0B4;

extern f32 *D_global_asm_8076A0B8;

extern f32 *D_global_asm_8076A0BC;

extern f32 *gChunkLightTargetR;

extern f32 *gChunkLightTargetG;

extern f32 *gChunkLightTargetB;
void mapChunkAllocLists(MapFileHeader *header);


typedef struct MapPortal {
    /* 0x0 */ s16 target;
    /* 0x2 */ s16 portal;
    /* 0x4 */ s16 maxDist;
    /* 0x6 */ u8 pad6[2];
    /* 0x8 */ s32 dl0;
    /* 0xC */ s32 dl1;
} MapPortal;


extern s32 D_global_asm_807F5DE8;

extern s16 D_global_asm_807F7138;

extern u8 D_global_asm_807F713A;

extern MapPortal *D_global_asm_807F6C0C;

extern s32 D_global_asm_807F6C10;

enum MapGridProjection {
    GRID_PROJECT_XY = 0,
    GRID_PROJECT_XZ = 1,
    GRID_PROJECT_YZ = 2
};


typedef struct MapGridPoint {
    /* 0x00 */ s64 nx;
    /* 0x08 */ s64 ny;
    /* 0x10 */ s64 nz;
    /* 0x18 */ s64 d;
    /* 0x20 */ f32 len;
    /* 0x24 */ f32 lenSq;
    /* 0x28 */ u8 axis;
    /* 0x29 */ u8 pad29[0x7];
} MapGridPoint;
 /* 0x30 */

typedef struct {
    /* 0x00 */ f32 x[4];
    /* 0x10 */ f32 y[4];
    /* 0x20 */ f32 z[4];
} MapGridVectors;


extern MapGridVectors *D_global_asm_807F6C14;

extern struct MapCell *D_global_asm_807F70B0;

extern struct MapBox *D_global_asm_807F70B4;


typedef struct { s32 offset; s16 minX; s16 minZ; s16 maxX; s16 maxZ; } MapChunkCollEntry;
void mapChunksInitFromMapData(MapFileHeader *data);


typedef struct MapTriangle {
    /* 0x00 */ s16 x0;
    /* 0x02 */ s16 x1;
    /* 0x04 */ s16 x2;
    /* 0x06 */ s16 y0;
    /* 0x08 */ s16 y1;
    /* 0x0A */ s16 y2;
    /* 0x0C */ s16 z0;
    /* 0x0E */ s16 z1;
    /* 0x10 */ s16 z2;
} MapTriangle;


typedef struct MapVertex {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} MapVertex;


typedef struct MapZone {
    /* 0x00 */ MapVertex *verts;
    /* 0x04 */ s16 vertCount;
    /* 0x06 */ u8 pad6[0x2];
    /* 0x08 */ MapTriangle *tris;
    /* 0x0C */ s16 triCount;
    /* 0x0E */ s16 height;
    /* 0x10 */ s16 minY;
    /* 0x12 */ s16 maxY;
    /* 0x14 */ s16 exitCells[16];
    /* 0x34 */ u8 exitCount;
    /* 0x36 */ s16 enterCells[16];
    /* 0x56 */ u8 enterCount;
    /* 0x58 */ s16 links[8];
    /* 0x68 */ u8 linkCount;
} MapZone;
 /* 0x6C */

extern MapZone *D_global_asm_807F70B8[];
void mapFaceBuildTriangleFan(s32 faceId);



typedef struct MapDlCommand {
    /* 0x0 */ u32 w0;
    /* 0x4 */ s32 w1;
} MapDlCommand;


typedef struct MapCell {
    /* 0x00 */ s16 chunk;
    /* 0x02 */ s16 id;
    /* 0x04 */ s16 parent;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 vtxOffset[4];
    /* 0x10 */ s16 vtxCount[4];
    /* 0x18 */ u8 visible;
    /* 0x19 */ u8 seen;
    /* 0x1A */ u8 pad1A[0x2];
} MapCell;
void mapChunkBuildCellTable(s32 list, s32 size, MapChunkCell *buf, s32 *count, u8 kind, s32 chunk);
u8 mapChunkIsInUse(s16 chunk);
void mapChunkSetEnabled(s16 chunk, u8 enabled);
void mapPortalSlotSetEnabled(s16 pair, u8 side, u8 enabled);
void mapGridTriangleBuildPlane(s32 tri, MapGridPoint *plane);
void mapChunkResetFlags(void);
void mapChunkClearBounds(void);
s32 mapChunkContainsPoint(s16 x, s16 y, s16 chunk);
void mapChunkUpdateEntryNode(RenderEntry *entry);
void mapChunkMarkRenderEntry(void *targetId, u8 forceInfiniteDist);
u8 mapChunkPurgeNodeList(void *targetId, s16 *outChunk, u8 all);


extern u8 D_global_asm_807F7140;
void mapChunkClearNodeFlags(u8 all);
void mapChunkFreeNodeLists(u8 all);
void mapChunkRebuildNodeLists(f32 x, f32 y, f32 z, u8 all);
void mapChunkResolveNodeAssets(void);
void mapChunkBuildSpriteChains(f32 x, f32 y, f32 z, u8 all);
void mapChunkUpdateModelNodes(void);
u8 mapChunkCheckActorCollision(Actor *actor, f32 x, f32 z, f32 y, f32 *outFloorY);
s32 mapPointIsInRenderedChunk(f32 x, f32 y, f32 z);
u8 mapChunkIsVisible(s16 chunk);
u8 mapChunkIsActive(s16 chunk);
u8 mapChunkIsVisibleForPlayer(s16 player, s16 chunk);
s16 mapChunkFindAtPoint(f32 x, f32 y, f32 z, s16 hint);


typedef struct MapBox {
    /* 0x00 */ s16 minX;
    /* 0x02 */ s16 minY;
    /* 0x04 */ s16 minZ;
    /* 0x06 */ s16 maxX;
    /* 0x08 */ s16 maxY;
    /* 0x0A */ s16 maxZ;
} MapBox;
void mapCellFindAtPoint(f32 x, f32 y, f32 z, s16 chunk, s16 parent, s16 *outCell);


typedef struct {
    /* 0x0 */ s16 id;
    /* 0x2 */ u8 pad2[2];
    /* 0x4 */ f32 dist;
} MapChunkCandidate;
s16 mapChunkFindByPosition(f32 x, f32 y, f32 z, s16 hint);
s32 mapFloorHeightIsBetter(f32 curY, f32 candY, f32 refY);


typedef struct MapCollisionNode {
    /* 0x00 */ s16 x0;
    /* 0x02 */ s16 x1;
    /* 0x04 */ s16 x2;
    /* 0x06 */ s16 y0;
    /* 0x08 */ s16 y1;
    /* 0x0A */ s16 y2;
    /* 0x0C */ s16 z0;
    /* 0x0E */ s16 z1;
    /* 0x10 */ s16 z2;
    /* 0x12 */ u8 flags;
    /* 0x13 */ u8 pad13[1];
} MapCollisionNode;
s32 mapChunkFindNodeAtPoint(f32 x, f32 y, f32 z, s16 chunk, u8 *outBlocked, f32 *outHeight);
s32 mapNodeBoxContainsPoint(MapCollisionNode *box, f32 x, f32 z);
u8 mapNodeTriangleContainsPoint(MapCollisionNode *tri, f32 x, f32 z);


extern PlayerStruct *character_change_array;

extern u8 cc_player_index;
void mapChunkActivate(s16 chunkIndex);
void mapChunkSetIndexOverride(s8 fromActor);


extern PlanePoly D_global_asm_807F5E68[];

extern u8 D_global_asm_807444FC;

extern f32 gViewFov;

extern f32 gViewAspect;

extern u8 sMapVisiblePortalCount;
void mapChunkFrameUpdate(f32 x, f32 y, f32 z);
u8 *mapChunkLoadAssetRefs(u8 *cmd, u8 *end, s16 limit);
void mapChunkReleaseAssets(u8 *cmd, u8 *end);
void mapChunkRequestStreaming(s16 chunk);


extern u32 D_global_asm_807FBB68;
void mapChunkUpdateAssetStreaming(void);
void mapChunkRenderNodes(f32 x, f32 y, f32 z);


extern f32 D_global_asm_807F5FAC;

extern PlanePoly sMapSelectedChunkFrustum[];
void mapChunkBuildClipFrusta(f32 x, f32 y, f32 z);


typedef struct FrustumCorners {
    /* 0x00 */ f32 c0x;
    /* 0x04 */ f32 c0y;
    /* 0x08 */ f32 c0z;
    /* 0x0C */ f32 c1x;
    /* 0x10 */ f32 c1y;
    /* 0x14 */ f32 c1z;
    /* 0x18 */ f32 c2x;
    /* 0x1C */ f32 c2y;
    /* 0x20 */ f32 c2z;
    /* 0x24 */ f32 c3x;
    /* 0x28 */ f32 c3y;
    /* 0x2C */ f32 c3z;
} FrustumCorners;


extern FrustumCorners D_global_asm_807F5DF0;
void mapScreenRectBuildFrustum(s32 left, s32 top, s32 right, s32 bottom, f32 x, f32 y, f32 z, u8 player, f32 (*mtx)[4], PlanePoly *planes, f32 (*out)[3]);
void mapTriggerCollectZonesAtPoint(f32 x, f32 y, f32 z);
void mapTriggerApplyZones(f32 x, f32 y, f32 z);
void mapCellSetFlag(s32 id, u8 visible);
f32 mapTriangleHeightAtPoint(MapTriangle *tri, f32 x, f32 z);
s32 mapTriangleBoundsContainPoint(MapTriangle *tri, f32 x, f32 z);
u8 mapTriangleContainsPoint(MapTriangle *tri, f32 x, f32 z);
void mapCellUpdateVisibility(f32 x, f32 y, f32 z, s32 parent);



extern f32 D_global_asm_807F7EEC;

extern f32 D_global_asm_807F7EF0;

extern f32 D_global_asm_807F7EF4;


void mapChunksApplyLights(f32 x, f32 y, f32 z) {
    s32 i;
    s32 lightCount;
    Vtx *cellVtx;
    u8 *src;
    s16 key;
    s32 pad0;
    MapChunkCell *node;
    s16 boxIdx;
    s32 j;
    s32 k;
    s32 nodeIdx;
    s32 found;
    u8 hit;
    s32 pad1;
    u8 pad2;
    u8 flag;
    flag = 0;
    matrixCacheResetStats();
    lightClearActiveCount();
    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if ((chunk_array_pointer[i].lightMode != 0) && (chunk_array_pointer[i].state == 1) && (chunk_array_pointer[i].lightsDone == 0)) {
            chunk_array_pointer[i].lightsDone = 1;
            if (chunk_array_pointer[i].kind == 2) {
                flag = 0;
                for (k = 0; k < D_global_asm_807F70AC; k++) {
                    if ((i == D_global_asm_807F70B0[k].chunk) && (D_global_asm_807F70B0[k].seen != 0)) {
                        for (j = 0; j < 2; j++) {
                            if (D_global_asm_807F70B0[k].vtxCount[j] != 0) {
                                boxIdx = D_global_asm_807F70B0[k].id;
                                lightCount = lightCollectVolumesInBounds(x, y, z, D_global_asm_807F70B4[boxIdx].minX, D_global_asm_807F70B4[boxIdx].minY, D_global_asm_807F70B4[boxIdx].minZ, D_global_asm_807F70B4[boxIdx].maxX, D_global_asm_807F70B4[boxIdx].maxY, D_global_asm_807F70B4[boxIdx].maxZ, i, &hit);
                                nodeIdx = 0;
                                found = 0;
                                key = D_global_asm_807F70B0[k].id; node = chunk_array_pointer[i].cells;  // LAYOUT: same-line statements steer scheduling
                                do {
                                    if (key == node->id) {
                                        found = 1;
                                    } else {
                                        nodeIdx++;
                                        node++;
                                    }
                                } while (found == 0);
                                if (global_properties_bitfield & 0x10) {
                                    chunk_array_pointer[i].cells[nodeIdx].vtx[j] = matrixCacheLookup(lightCount, i, boxIdx, j);
                                    if (chunk_array_pointer[i].cells[nodeIdx].vtx[j] == NULL) {
                                        chunk_array_pointer[i].cells[nodeIdx].vtx[j] = matrixCacheInsert(lightCount, i, boxIdx, j, D_global_asm_807F70B0[k].vtxCount[j], hit);
                                        src = chunk_array_pointer[i].baseVtx + D_global_asm_807F70B0[k].vtxOffset[j] * 0x10;
                                        memcpy(chunk_array_pointer[i].cells[nodeIdx].vtx[j], src, D_global_asm_807F70B0[k].vtxCount[j] * 0x10);
                                        cellVtx = chunk_array_pointer[i].cells[nodeIdx].vtx[j];
                                        D_global_asm_807F7EEC = D_global_asm_8076A0B4[i];
                                        D_global_asm_807F7EF0 = D_global_asm_8076A0B8[i];
                                        D_global_asm_807F7EF4 = D_global_asm_8076A0BC[i];
                                        lightApplyToVertices((s32)cellVtx, (s32)(cellVtx + D_global_asm_807F70B0[k].vtxCount[j]), 1, D_global_asm_807F78C0, lightCount, chunk_array_pointer[i].lightMode == 1);
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                if (flag == 0) {
                    lightCount = lightCollectVolumesInBounds(x, y, z, -0x8000, -0x8000, -0x8000, -0x8000, -0x8000, -0x8000, -1, &hit);
                    flag = 1;
                }
                if (chunk_array_pointer[i].litVtx[D_global_asm_807444FC] == NULL) {
                    chunk_array_pointer[i].litVtx[D_global_asm_807444FC] = malloc(chunk_array_pointer[i].vtxSize);
                }
                memcpy(chunk_array_pointer[i].litVtx[D_global_asm_807444FC], chunk_array_pointer[i].baseVtx, chunk_array_pointer[i].vtxSize);
                D_global_asm_807F7EEC = D_global_asm_8076A0B4[i];
                D_global_asm_807F7EF0 = D_global_asm_8076A0B8[i];
                D_global_asm_807F7EF4 = D_global_asm_8076A0BC[i];
                if (global_properties_bitfield & 0x10) {
                    lightApplyToVertices((s32)chunk_array_pointer[i].litVtx[D_global_asm_807444FC], (s32)((u8 *)chunk_array_pointer[i].litVtx[D_global_asm_807444FC] + chunk_array_pointer[i].vtxSize), 1, D_global_asm_807F78C0, lightCount, chunk_array_pointer[i].lightMode == 1);
                }
            }
            chunk_array_pointer[i].curVtx = chunk_array_pointer[i].litVtx[D_global_asm_807444FC];
        }
    }
    effectWaterApplyLights(x, y, z);
}
void mapChunkFreeIdleBuffers(void);
void mapChunkReleaseAndAdvance(void);
s32 mapPortalChunkStackContains(s16 id, s32 count);


extern s16 sMapVisiblePortals[];





extern u8 gMapFirstViewPending;

extern void *D_global_asm_807F5DEC;

extern u8 D_global_asm_807F6009;

extern void *D_global_asm_807F600C;

extern struct RenderEntry *D_global_asm_807F5FFC;

extern Gfx D_2000180;
Gfx *func_80027034(Gfx *);
Gfx *mapChunksRender(Gfx *gfx, MapBspNode *view, f32 x, f32 y, f32 z, s32 flags);
Gfx *mapChunkEmitLayerDisplayLists(Gfx *gfx, s32 chunk, u8 layer);
void mapChunkEffectSetFlag(s16 chunk, s16 cellId, u8 layer, u8 set);
void mapChunkTraversePortals(s16 chunk, s32 depth, s32 left, s32 top, s32 right, s32 bottom, f32 x, f32 y, f32 z);
s32 mapPortalIsUnblocked(s32 id);
void mapVisiblePortalAdd(s32 id);
void mapVisibleChunkAdd(s16 id);



typedef struct MapGridQuad {
    /* 0x00 */ f32 x[4];
    /* 0x10 */ f32 y[4];
    /* 0x20 */ f32 px;
    /* 0x24 */ f32 py;
} MapGridQuad;
u8 mapGridPointEmit(s32 tri, f32 x, f32 y, f32 z);
s32 mapGridQuadContainsPoint(MapGridQuad *quad);
void mapGridPointBuildVectors(s32 tri, f32 x, f32 y, f32 z, MapGridQuad *quad);
void mapGridPlaneProjectPoint(s32 tri, f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ);
void mapRectIntersect(s32 left0, s32 top0, s32 right0, s32 bottom0, s32 left1, s32 top1, s32 right1, s32 bottom1, s32 *outLeft, s32 *outTop, s32 *outRight, s32 *outBottom);
s32 mapRectOverlapTest(s32 left0, s32 top0, s32 right0, s32 bottom0, s32 left1, s32 top1, s32 right1, s32 bottom1, s32 *outLeft, s32 *outTop, s32 *outRight, s32 *outBottom);
u8 mapGridPointPlaneDistanceWithin(s32 tri, f32 x, f32 y, f32 z, s16 maxDist);
s32 mapGridQuadClipToFrustum(s32 tri, f32 x, f32 y, f32 z);
void mapPolyClipToFrustumPlane(MapVec3 *in, MapVec3 *out, s32 count, s32 *outCount, s32 planeIdx);
void mapFrustumPlaneIntersectEdge(f32 *a, f32 *b, s32 planeIdx, f32 *out);
void mapPolyProjectToScreenRect(s32 count, s32 *outLeft, s32 *outTop, s32 *outRight, s32 *outBottom);
void mapLoadNodeAsset(s32 id);
void mapNodeAssetParse(u8 *data);


extern s16 sMapClipLeft;

extern s16 sMapClipTop;

extern s16 sMapClipRight;

extern s16 sMapClipBottom;
s16 mapPortalCollectTargets(s8 chunk, s8 *out, s16 max);


typedef struct MapSearchEntry {
    /* 0x000 */ void *key;
    /* 0x004 */ s16 x;
    /* 0x006 */ s16 y;
    /* 0x008 */ s16 maxDepth;
    /* 0x00A */ u8 padA[0x2];
    /* 0x00C */ u32 frame;
    /* 0x010 */ u8 active;
    /* 0x011 */ u8 visible;
    /* 0x012 */ u8 pad12[0x2];
} MapSearchEntry;


extern MapSearchEntry D_807F72B8[];

extern MapSearchEntry gMapSearchTable[];
void mapSearchTableReset(void);
void mapSearchTableAddProbe(void *key, s16 x, s16 y, s16 maxDepth);
void mapSearchTableUpdateVisibility(void);


extern u8 D_807F72A1;

extern void *D_807F72A4;

extern u8 D_807F72B5;
u8 mapSearchTableGetValue(void *key);
void mapSetClipBounds(s16 left, s16 top, s16 right, s16 bottom);
s32 mapPointOutsideClipBounds(f32 x, f32 y, f32 z, u8 marginX, u8 marginY);

#endif
