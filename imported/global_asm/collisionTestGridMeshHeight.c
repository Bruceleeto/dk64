// collisionTestGridMeshHeight: C from the decomp_dk64 repo (its src/global/6AD90_collision.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_collisionTestGridMeshHeight
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "model.h"
#include "cutscene.h"
#include "map.h"
#include "collision.h"
#include "water.h"
#include "sched.h"
#include "segment.h"
#include "proto/boot/30E0_gunzip.h"
#include "proto/global/136820_fault.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/5E020_hash_table.h"
#include "proto/global/63EC0_effect_water.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/FE40_asset_dma.h"

enum SurfaceKind {
    SURFACE_KIND_SOLID = 0,
    SURFACE_KIND_WATER = 1,
    SURFACE_KIND_LETHAL_FLOOR = 2,
    SURFACE_KIND_DAMAGE_FLOOR = 3
};
extern s32 D_80748E10;
extern void *sInflateWindow;
extern u8 sAssetTableCompressed[0x28];


typedef struct CollisionStaticTri {
    /* 0x00 */ s16 x[3];
    /* 0x06 */ s16 y[3];
    /* 0x0C */ s16 z[3];
    /* 0x12 */ s16 flags;
    /* 0x14 */ u8 slopeType;
    /* 0x15 */ u8 surface; // surface type: collisionGetFloorTriSurface, Actor.unk78[0]
    /* 0x16 */ u8 tintPath; // low nibble: Actor.tintA level; high nibble: water path id (0xF = none)
    /* 0x17 */ s8 offsetSlot;
} CollisionStaticTri;
 // size = 0x18

// Streamed static-mesh cell: triangles [tris, trisEnd) loaded on demand from romAddr.
typedef struct CollisionBufferEntry {
    /* 0x00 */ CollisionStaticTri *tris;
    /* 0x04 */ CollisionStaticTri *trisEnd;
    /* 0x08 */ u32 lastUsedFrame;
    /* 0x0C */ u32 romAddr;
    /* 0x10 */ u32 size;
} CollisionBufferEntry;
 // size = 0x14

extern CollisionBufferEntry *D_global_asm_807F9514;

extern s32 D_global_asm_807F9518;

extern u8 sCollisionCellsResident;

extern s32 current_map;

extern u8 D_global_asm_807F94B4;
void collisionBuildCellTable(MapFileHeader *header);
void collisionSetQueryMode(u8 mode);


extern u8 D_global_asm_807F94B3;

extern u8 D_global_asm_807F94BC;

extern f32 D_global_asm_807F948C;
void collisionQueryActorFloor(Actor *actor, u8 *hasFloor, f32 *floorY, u8 *hasWater, f32 *waterY, u8 mode);
s32 collisionCheckActorFloor(Actor *actor, f32 x, f32 y, f32 z, f32 *outFloorY);


extern u8 D_global_asm_807F94AE;

extern u8 D_global_asm_807F94AF;

extern u8 D_global_asm_807F94B0;

extern u8 D_global_asm_807F94B7;

extern u8 D_global_asm_807F951D;
void collisionClearFlags(void);
u8 collisionGetFloorSource(void);



extern f32 D_global_asm_807F9460;

extern u8 D_global_asm_807F9464;

extern f32 D_global_asm_807F9468;

extern u8 D_global_asm_807F946C;

extern u8 D_global_asm_807F946D;

extern u8 D_global_asm_807F946E;

extern Actor *D_global_asm_807F9470;

extern f32 D_global_asm_807F9474;

extern f32 D_global_asm_807F9478;

extern f32 D_global_asm_807F947C;

extern u32 D_global_asm_807F9480;

extern u8 D_global_asm_807F9484;

// Per-source floor tables indexed by source (0 mesh, 1 dynamic, 2 box).
extern s16 D_global_asm_807F9490[];

extern s16 D_global_asm_807F9498[];

extern u8 D_global_asm_807F949E[];

extern s16 D_global_asm_807F94A2;

extern s16 D_global_asm_807F94A4;

extern u8 D_global_asm_807F94AA;

extern u8 D_global_asm_807F94AB;

extern u8 D_global_asm_807F94AC;

extern u8 D_global_asm_807F94AD;

extern u8 D_global_asm_807F94B2;

extern u8 D_global_asm_807F94B6;

extern PlayerState *D_global_asm_807F94B8;
u8 collisionFindFloorAtPoint(Actor *actor, f32 x, f32 y, f32 z, u8 *outHasFloor, f32 *outFloorY, u8 *outHasWater, f32 *outWaterY, u8 mode);


extern u8 D_global_asm_807F94B1;
u8 collisionGetHitStatus(void);
u8 collisionGetHazardFloorContact(void);
u8 collisionGetHazardFloorKind(void);
u8 collisionIsBelowHazardSurface(void);
u8 collisionGetVoidFloorContact(void);
void collisionGetFloorTilt(s16 *outYaw, s16 *outPitch);
u8 collisionGetFloorTriSurface(void);
u8 collisionIsFloorGrabbable(void);


extern s16 sLastNormalYaw;

extern s16 sLastNormalPitch;
void collisionStoreSurfaceNormalAngles(Actor *actor, f32 normalX, f32 normalY, f32 normalZ, u8 slopeType, u8 record, u8 source);


extern PlayerStruct *character_change_array;

extern u8 cc_player_index;

extern s16 D_global_asm_807FD584;

extern f32 gKongCeilingMaxHeights[];

extern f32 gKongCeilingMinHeights[];

extern f32 gKongSmallCeilingMaxHeights[];

extern f32 gKongSmallCeilingMinHeights[];

extern f32 gKongGiantCeilingMaxHeights[];

extern f32 gKongGiantCeilingMinHeights[];
void collisionCheckSlopeAngle(f32 refY, f32 floorY, u8 scaled, Actor *actor, u8 halveMin);
s32 collisionGetFloorTriangleNormal(f32 refY, f32 floorY, u8 scaled, u8 slopeType);
s32 collisionPickCloserFloor(f32 firstY, f32 secondY, f32 threshold, u8 wide);


extern f32 D_global_asm_807F9488;

extern u8 D_global_asm_807F94B5;
u8 collisionCheckGroundAtPoint(f32 x, f32 z, f32 *yInOut);
u8 collisionGetWaterSurface(f32 *outY);
u8 collisionGetFloorLightLevel(void);
u8 collisionTestSubmeshBoundary(f32 x, f32 z, f32 *yInOut, Actor *actor);


extern WaterSurface *D_global_asm_807F93C0;


s32 collisionTestGridMeshHeight(f32 posX, f32 posZ, f32 *height, Actor *actor) {
    f32 pz;
    u8 tableFlag;
    f32 pad[2]; // pad: reproduces frame 0xF8 (unused)
    f32 x[4];
    f32 y[4];
    f32 z[4];
    CollisionStaticTri tri; // 0x18 slot puts x/y/z at 0xB8
    u8 hit;
    f32 bestY;
    WaterSurface *node;
    f32 floorY;
    f32 threshold;
    s32 cellX;
    s32 cellZ;
    f32 px;

    hit = 0;
    bestY = 999999.0f;
    node = D_global_asm_807F93C0;
    threshold = *height + 4.0;
    while (node != NULL) {
        if (node->sub->minX <= posX && node->sub->minZ <= posZ && posX <= node->sub->maxX && posZ <= node->sub->maxZ) {
            px = posX * 6.0f;
            pz = posZ * 6.0f;
            tableFlag = effectGetTableFlag(node);
            cellX = (posX - node->sub->minX) / node->gridStep;
            cellZ = (posZ - node->sub->minZ) / node->gridStep;

            x[0] = node->gridStep * cellX + node->sub->minX;
            z[0] = node->gridStep * cellZ + node->sub->minZ;
            y[0] = effectWaterGetHeightAt(node, x[0], z[0], tableFlag);

            x[1] = (cellX + 1) * node->gridStep + node->sub->minX;
            z[1] = z[0];
            y[1] = effectWaterGetHeightAt(node, x[1], z[1], tableFlag);
            x[2] = x[0];
            z[2] = (cellZ + 1) * node->gridStep + node->sub->minZ;
            y[2] = effectWaterGetHeightAt(node, x[2], z[2], tableFlag);

            x[3] = x[1];
            z[3] = z[2];
            y[3] = effectWaterGetHeightAt(node, x[3], z[3], tableFlag);

            tri.x[0] = x[0] * 6.0f;
            tri.y[0] = y[0] * 6.0f;
            tri.z[0] = z[0] * 6.0f;

            tri.x[1] = x[1] * 6.0f;
            tri.y[1] = y[1] * 6.0f;
            tri.z[1] = z[1] * 6.0f;

            tri.x[2] = x[3] * 6.0f;
            tri.y[2] = y[3] * 6.0f;
            tri.z[2] = z[3] * 6.0f;

            if (collisionPointInTriangleXZS16(&tri, px, pz) != 0) {
                floorY = collisionTriangleHeightAtXZ(&tri, px, pz) / 6.0f;
            } else {
                tri.x[1] = x[2] * 6.0f;
                tri.y[1] = y[2] * 6.0f;
                tri.z[1] = z[2] * 6.0f;
                floorY = collisionTriangleHeightAtXZ(&tri, px, pz) / 6.0f;
            }

            switch (node->sub->collisionKind) {
            case SURFACE_KIND_SOLID:
            case SURFACE_KIND_LETHAL_FLOOR:
            case SURFACE_KIND_DAMAGE_FLOOR:
                if ((node->sub->collisionKind == SURFACE_KIND_LETHAL_FLOOR || node->sub->collisionKind == SURFACE_KIND_DAMAGE_FLOOR) && (floorY < *height ? *height - floorY : -(*height - floorY)) < 6.0f) {
                    switch (node->sub->collisionKind) {
                    case SURFACE_KIND_LETHAL_FLOOR:
                        D_global_asm_807F94AF = HAZARD_FLOOR_LETHAL;
                        break;
                    case SURFACE_KIND_DAMAGE_FLOOR:
                        D_global_asm_807F94AF = HAZARD_FLOOR_DAMAGE;
                        break;
                    }
                }
                hit = 1;
                if (collisionPickCloserFloor(bestY, floorY, threshold, 0) != 0) {
                    bestY = floorY;
                }
                break;
            case SURFACE_KIND_WATER:
                if (actor != NULL) {
                    if (actor->y < floorY) {
                        actor->contactFlags |= 4;
                        actor->waterPathId[0] = -1;
                        if (node->hazardFlags & 1) {
                            D_global_asm_807F94B0 = 1;
                        }
                    }
                    actor->waterY = floorY;
                    actor->contactFlags |= 2;
                }
                D_global_asm_807F9484 = 1;
                D_global_asm_807F9488 = floorY;
                break;
            }
        }
        node = node->next;
    }
    if (hit) {
        *height = bestY;
    }
    return hit;
}
f32 collisionTriangleHeightAtXZ(CollisionStaticTri *tri, f32 x, f32 z);


extern u16 D_global_asm_807F9450;

extern u16 D_global_asm_807F9452;

extern u16 D_global_asm_807F9454;

extern u16 D_global_asm_807F9456;

extern u8 D_global_asm_807F5FC0;
#define PLANE_PROBE_FRACTION(x, z, nx, ny, nz, d) \
    (0.0 - ((((x) * (nx)) + ((ny) * -1000.0) + ((nz) * (z)) + (d)) / ((ny) * 2000.0)))
u8 collisionTestStaticMeshFloor(f32 x, f32 z, f32 *yInOut, Actor *actor);
u8 collisionTestHardcodedFloorPlane(f32 *bestY, f32 threshold, f32 refY, f32 *yInOut);
void collisionRecordTriangleS(CollisionStaticTri *tri, f32 height);
void collisionCellEnsureLoaded(s32 index);
void collisionCellPurgeExpired(void);
void collisionCellClearActorRefs(s32 cell);
s32 collisionCheckTriangleWindingS16(CollisionStaticTri *tri);
void collisionStoreTriangleNormalAnglesS16(Actor *actor, CollisionStaticTri *tri, u8 record);
s32 collisionCheckTriangleXZBoundsS16(CollisionStaticTri *tri, s32 x, s32 z);
u8 collisionPointInTriangleXZS16(CollisionStaticTri *tri, f32 x, f32 z);



extern ModelSlot *D_global_asm_807F6000;
u8 collisionTestDynamicActorFloor(Actor *actor, s32 slotId, f32 x, f32 z, f32 refY, f32 *floorYOut);
void collisionRecordTriangleF(CollisionTriF *tri, f32 height);
s32 collisionCheckSurfaceFilter(u8 surface, u8 *excluded);
void actorCheckNearbyNodeInteractions(Actor *actor, s16 slot, ModelPosNode *node);
void collisionStoreTriangleNormalAnglesF32(Actor *actor, CollisionTriF *tri, u8 record);
s32 collisionCheckTriangleWindingF32(CollisionTriF *tri);
void collisionAttachActorToObjectNode(Actor *actor, s16 slot, s8 bone, u8 surface, f32 x, f32 y, f32 z);
void actorUpdateSubnodeRotationAndMtx(Actor *actor);
s32 collisionCheckBoundingBoxXZ(CollisionBoundingBox *box, f32 x, f32 z);
s32 collisionCheckBoundingBoxY(CollisionBoundingBox *box, f32 y);
s32 collisionCheckTriangleBoundingBoxXZ(CollisionTriF *tri, f32 x, f32 z);
u8 collisionCheckTriangleContainsPointXZ(CollisionTriF *tri, f32 x, f32 z);


extern s32 sAssetLoadPool;

extern u8 sAssetLoadPersistent;

extern u8 sAssetFreeImmediate;

extern void **sAssetCachedBuffers[];

extern s32 *sAssetInflatedSizes[];

typedef struct {
    void *dmaDst;
    void *buffer;
    u8 compressed;
} DmaQueueEntry;


// Actor collision box triangle (ActorSub140.triangles, stride 0x58). 70FD0 views the same record as
// CollisionBox with s32/s16 fields; here the world-space triangle is read as f32.
typedef struct CollisionBoxTri {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 x0;
    /* 0x28 */ f32 x1;
    /* 0x2C */ f32 x2;
    /* 0x30 */ f32 y0;
    /* 0x34 */ f32 y1;
    /* 0x38 */ f32 y2;
    /* 0x3C */ f32 z0;
    /* 0x40 */ f32 z1;
    /* 0x44 */ f32 z2;
    /* 0x48 */ u32 mtxOffset0; // per-vertex matrix byte offsets (0x40 per Mtx), -1 = box bounds
    /* 0x4C */ u32 mtxOffset1;
    /* 0x50 */ u32 mtxOffset2;
    /* 0x54 */ u8 pad54[2];
    /* 0x56 */ u8 enabled; // 0 = ignored by floor tests (70FD0 ActorSub140Tri.enabled)
    /* 0x57 */ u8 pad57;
} CollisionBoxTri;
s32 collisionTestActorBoxFloor(Actor *self, f32 x, f32 z, f32 refY, f32 *outFloorY);
void collisionRecordBoxTriangle(CollisionBoxTri *tri, f32 height);


extern u8 D_global_asm_807444FC;
void collisionTransformPointToActorLocal(Actor *actor, Actor *target, CollisionBoxTri *tri, f32 x, f32 y, f32 z);
void collisionTransformPointByActorMtx(Actor *actor, u32 mtxOffset, f32 *xInOut, f32 yIn, f32 *zInOut);
s32 collisionCheckBoxTriangleBoundsXZ(CollisionBoxTri *tri, f32 x, f32 z);
u8 collisionCheckBoxTriangleContainsPointXZ(CollisionBoxTri *tri, f32 x, f32 z);
s32 collisionCheckBoxTriangleWinding(CollisionBoxTri *tri);
void collisionStoreBoxTriangleNormalAngles(Actor *actor, CollisionBoxTri *tri, u8 record);


typedef struct CollisionBstNode {
    /* 0x00 */ s32 key;
    /* 0x04 */ s32 table;
    /* 0x08 */ s32 index;
    /* 0x0C */ s32 refCount;
    /* 0x10 */ u8 persistent;
    /* 0x14 */ struct CollisionBstNode *left;
    /* 0x18 */ struct CollisionBstNode *right;
} CollisionBstNode;


extern u32 *sAssetTableStarts;

extern s32 *sAssetTableOffsets[];

extern CollisionBstNode *sAssetRefBuckets[];

extern s32 sDmaQueueCount;

extern u8 sAssetFreeHistoryTail;

extern u8 sAssetFreeHistoryHead;
void assetInitTables(void);
void assetInflateAndFree(void *compressed, void *out);


extern DmaQueueEntry sDmaQueue[];

extern s8 D_global_asm_80746834;

extern OSMesgQueue gAssetDmaDoneQueue;
void dmaDrainQueueAndFreeBuffer(void);
s32 assetGetRomAddress(s32 table, s32 index);
s32 assetGetCachedSizeOrResolve(s32 table, s32 index);
void assetSetLoadPersistent(void);
void assetSetLoadPool(s32 pool);


extern OSIoMesg sDmaIoMesgs[];
void *getPointerTableFile(s32 table, s32 index, u8 sync, u8 noCache);
void assetSetImmediateFree(void);
void assetFreeBuffer(void *buffer, s32 line, s32 fileId);
void assetSetTableEntry(s32 table, s32 index, void *buffer);
s32 assetResolveRomRange(s32 tableId, s32 assetIndex, s32 *outRomAddr, u32 *outSize);
void *assetGetTableEntry(s32 table, s32 index);
void assetEnsureTableLoaded(s32 tableIndex);
s32 assetRefBstCountNodes(CollisionBstNode *node);
void assetRefBstLookupByHash(s32 key, s32 *outTable, s32 *outIndex);
void assetRefBstLookupOrAssert(CollisionBstNode *node, u32 key, s32 *outTable, s32 *outIndex);
void assetRefBstInsertByHash(void *buffer, s32 table, s32 index);
CollisionBstNode *assetRefBstInsert(CollisionBstNode *node, u32 key, s32 table, s32 index);
s32 assetRefBstLookupAndDecrementByHash(void *buffer);


typedef struct CollisionQueueEntry {
    s32 frame;
    s32 key;
    u16 index;
    u8 table;
} CollisionQueueEntry;


extern CollisionQueueEntry sAssetFreeHistory[];
void assetFreeHistorySearch(s32 key, u8 *outTable, u16 *outIndex, s32 *outFrame);
void assetFreeHistoryAppend(s32 key, u8 table, u16 index);
s32 assetRefBstLookupAndDecrement(CollisionBstNode *node, u32 key);
void assetRefBstDeleteByHash(void *buffer, s32 *table, s32 *index);
CollisionBstNode *assetRefBstDelete(CollisionBstNode *node, u32 key, s32 *outTable, s32 *outIndex);
CollisionBstNode *assetRefBstExtractMin(CollisionBstNode *node, s32 *outKey, s32 *outTable, s32 *outIndex, s32 *outRefCount, u8 *outPersistent);
void assetRefBstRebalanceAll(void);


typedef struct CollisionBstFlatItem {
    /* 0x00 */ u32 key;
    /* 0x04 */ s32 table;
    /* 0x08 */ s32 index;
    /* 0x0C */ s32 refCount;
    /* 0x10 */ u8 persistent;
} CollisionBstFlatItem;
void assetRefBstRebalanceBucket(s32 bucket);
void assetRefBstFreeTree(CollisionBstNode *node);
CollisionBstNode *assetRefBstBuildBalanced(CollisionBstFlatItem *buffer, s32 start, s32 end);
void assetRefBstFlatten(CollisionBstNode *node, CollisionBstFlatItem *buffer, s32 *index);
void assetRefBstSortFlatItems(CollisionBstFlatItem *arr, s32 low, s32 high);
u32 assetRefBucketIndex(u32 key);

#endif
