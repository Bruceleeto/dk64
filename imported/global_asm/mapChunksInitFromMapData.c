// mapChunksInitFromMapData: C from the decomp_dk64 repo (its src/global/55B20_map_chunk.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_mapChunksInitFromMapData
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


void mapChunksInitFromMapData(MapFileHeader *data) {
    s32 i;
    s32 collOff;
    s32 dlBase;
    u8 *p;
    u8 *file;
    u32 total;
    s32 n;
    s32 chunksOff;
    s32 cellsOff;
    s32 boxesOff;
    s32 vecsOff;
    s32 portalsOff;
    s32 relocsOff;
    s32 entryOff;
    u8 buf[0xE28];
    s32 count;
    s32 k;
    s32 size;

    D_global_asm_807F70AC = 0;
    D_global_asm_807F713A = 0;
    D_global_asm_807F70AB = 0;
    if (D_global_asm_807F6C28 != 0) {
        file = (u8 *)data;
        D_global_asm_807F7138 = data->fogDist;
        D_global_asm_807F7074 = malloc(0x40);
        guScale(D_global_asm_807F7074, 1.0f / 3.0f, 1.0f / 3.0f, 1.0f / 3.0f);
        cellsOff = data->cellsOff;
        D_global_asm_807F70AC = *(s32 *)(file + cellsOff);
        D_global_asm_807F70B0 = (struct MapCell *)(file + cellsOff + 4);
        boxesOff = data->boxesOff;
        D_global_asm_807F70B4 = (struct MapBox *)(file + boxesOff + 4);
        vecsOff = data->vecsOff;
        D_global_asm_807F6C14 = (MapGridVectors *)(file + vecsOff);
        if (data) {}  // FAKE: uopt block boundary (boxes holder gets a0, no call in its block)
        collOff = data->collOff;
        chunksOff = data->chunksOff;
        dlBase = data->dlBase;
        portalsOff = data->portalsOff;
        D_global_asm_807F6C20 = *(s32 *)(file + portalsOff);
        D_global_asm_807F6C1C = (MapPortalSlot *)(file + portalsOff + 4);
        D_global_asm_807F6C2C = malloc(D_global_asm_807F6C20);
        relocsOff = data->relocsOff;
        D_global_asm_807F6C10 = *(s32 *)(file + relocsOff);
        D_global_asm_807F6C0C = (MapPortal *)(file + relocsOff + 4);
        for (i = 0; i < D_global_asm_807F6C10; i++) {
            if (D_global_asm_807F6C0C[i].dl0 != -1) {
                D_global_asm_807F6C0C[i].dl0 += (s32)(file + dlBase);
            }
            if (D_global_asm_807F6C0C[i].dl1 != -1) {
                D_global_asm_807F6C0C[i].dl1 += (s32)(file + dlBase);
            }
        }
        chunk_array_pointer = malloc(D_global_asm_807F6C28 * sizeof(MapChunk));
        p = file + chunksOff;
        for (n = 0; n < D_global_asm_807F6C28; n++) {
            count = 0;
            chunk_array_pointer[n].state = 0;
            chunk_array_pointer[n].playerMask = 0;
            chunk_array_pointer[n].opaqueList = NULL;
            chunk_array_pointer[n].translucentList = NULL;
            chunk_array_pointer[n].sprites = NULL;
            chunk_array_pointer[n].streamFlags = 4;
            chunk_array_pointer[n].baseVtx = (u8 *)(*(s32 *)(p + 0x2C) + D_global_asm_807F5DE8);
            chunk_array_pointer[n].curVtx = chunk_array_pointer[n].baseVtx;
            lightSetTargetColor(p[0] / 255.0, p[1] / 255.0, p[2] / 255.0, n);
            lightCopyTargetColors(n);
            chunk_array_pointer[n].noSprites = p[3];
            p += 0xC;
            chunk_array_pointer[n].kind = p[-8];
            chunk_array_pointer[n].lightMode = *(s32 *)(p - 4);
            if (*(s32 *)p != -1) {
                *(s32 *)p += (s32)(file + dlBase);
            }
            chunk_array_pointer[n].layerDl0 = *(s32 *)p;
            p += 8;
            chunk_array_pointer[n].layerSize0 = *(s32 *)(p - 4);
            total = chunk_array_pointer[n].layerSize0;
            if (chunk_array_pointer[n].kind == 2) {
                D_global_asm_807F713A = 1;
                mapChunkBuildCellTable(chunk_array_pointer[n].layerDl0, chunk_array_pointer[n].layerSize0, (MapChunkCell *)buf, &count, 0, n);
            }
            if (*(s32 *)p != -1) {
                *(s32 *)p += (s32)(file + dlBase);
            }
            chunk_array_pointer[n].layerDl1 = *(s32 *)p;
            p += 8;
            chunk_array_pointer[n].layerSize1 = *(s32 *)(p - 4);
            size = chunk_array_pointer[n].layerSize1;
            total += size;
            if (chunk_array_pointer[n].kind == 2) {
                mapChunkBuildCellTable(chunk_array_pointer[n].layerDl1, size, (MapChunkCell *)buf, &count, 1, n);
            }
            if (*(s32 *)p != -1) {
                *(s32 *)p += (s32)(file + dlBase);
            }
            chunk_array_pointer[n].layerDl2 = *(s32 *)p;
            p += 8;
            chunk_array_pointer[n].layerSize2 = *(s32 *)(p - 4);
            size = chunk_array_pointer[n].layerSize2;
            total += size;
            if (chunk_array_pointer[n].kind == 2) {
                mapChunkBuildCellTable(chunk_array_pointer[n].layerDl2, size, (MapChunkCell *)buf, &count, 2, n);
            }
            if (*(s32 *)p != -1) {
                *(s32 *)p += (s32)(file + dlBase);
            }
            chunk_array_pointer[n].layerDl3 = *(s32 *)p;
            p += 8;
            chunk_array_pointer[n].layerSize3 = *(s32 *)(p - 4);
            total += chunk_array_pointer[n].layerSize3;
            chunk_array_pointer[n].loadCursor = (u8 *)chunk_array_pointer[n].layerDl0 + ((total >> 3) << 3);
            chunk_array_pointer[n].loadStart = (u8 *)chunk_array_pointer[n].layerDl0;
            chunk_array_pointer[n].loadEnd = chunk_array_pointer[n].loadCursor;
            if (chunk_array_pointer[n].kind == 2) {
                mapChunkBuildCellTable(chunk_array_pointer[n].layerDl3, chunk_array_pointer[n].layerSize3, (MapChunkCell *)buf, &count, 3, n);
            }
            chunk_array_pointer[n].vtxSize = *(s32 *)(p + 4);
            p += 8;
            chunk_array_pointer[n].litVtx[0] = NULL;
            chunk_array_pointer[n].litVtx[1] = NULL;
            entryOff = n * sizeof(MapChunkCollEntry);
            chunk_array_pointer[n].collStart = (struct MapCollisionNode *)(((MapChunkCollEntry *)((u8 *)((s32)file + collOff + 4) + entryOff))->offset + ((s32)file + collOff));
            chunk_array_pointer[n].collEnd = (struct MapCollisionNode *)(((MapChunkCollEntry *)((u8 *)((s32)file + collOff + 4) + entryOff))[1].offset + ((s32)file + collOff));
            chunk_array_pointer[n].minX = ((MapChunkCollEntry *)((u8 *)((s32)file + collOff + 4) + entryOff))->minX;
            chunk_array_pointer[n].minZ = ((MapChunkCollEntry *)((u8 *)((s32)file + collOff + 4) + entryOff))->minZ;
            chunk_array_pointer[n].maxX = ((MapChunkCollEntry *)((u8 *)((s32)file + collOff + 4) + entryOff))->maxX;
            chunk_array_pointer[n].maxZ = ((MapChunkCollEntry *)((u8 *)((s32)file + collOff + 4) + entryOff))->maxZ;
            chunk_array_pointer[n].lastSeenFrame = -1;
            if (count != 0) {
                chunk_array_pointer[n].cells = malloc(count * sizeof(MapChunkCell));
                memcpy(chunk_array_pointer[n].cells, buf, count * sizeof(MapChunkCell));
                for (i = 0; i < count; i++) {
                    chunk_array_pointer[n].cells[i].layerMask = 0xFF;
                }
            }
            chunk_array_pointer[n].cellCount = count;
        }
        D_global_asm_807F6C24 = malloc(D_global_asm_807F6C20 / 2 * sizeof(MapGridPoint));
        for (k = 0; k < D_global_asm_807F6C20 / 2; k++) {
            mapGridTriangleBuildPlane(k, &D_global_asm_807F6C24[k]);
        }
        if (chunk_array_pointer) {}  // FAKE: stretches the lda chunk_array_pointer web over the plane loop so the chunk record pointer p takes s2 before it
        k = 0;
        do {
            D_global_asm_807F7078[k] = 1;
            k++;
        } while (k < 0x32);
        D_global_asm_807F70AA = 0;
    } else {
        chunk_array_pointer = NULL;
    }
}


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
void mapChunksApplyLights(f32 x, f32 y, f32 z);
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
