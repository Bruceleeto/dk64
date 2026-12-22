// collisionTestStaticMeshFloor: C from the decomp_dk64 repo (its src/global/6AD90_collision.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_collisionTestStaticMeshFloor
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
s32 collisionTestGridMeshHeight(f32 posX, f32 posZ, f32 *height, Actor *actor);
f32 collisionTriangleHeightAtXZ(CollisionStaticTri *tri, f32 x, f32 z);


extern u16 D_global_asm_807F9450;

extern u16 D_global_asm_807F9452;

extern u16 D_global_asm_807F9454;

extern u16 D_global_asm_807F9456;

extern u8 D_global_asm_807F5FC0;
#define PLANE_PROBE_FRACTION(x, z, nx, ny, nz, d) \
    (0.0 - ((((x) * (nx)) + ((ny) * -1000.0) + ((nz) * (z)) + (d)) / ((ny) * 2000.0)))

u8 collisionTestStaticMeshFloor(f32 x, f32 z, f32 *yInOut, Actor *actor) {
    f32 offset;
    CollisionStaticTri *triEnd;
    CollisionStaticTri *hitTri;
    s32 cell;
    CollisionStaticTri *tri;
    s32 padH[2];
    f64 h2;
    f64 nx;
    f64 ny;
    f64 padD;
    f64 d;
    f64 dx01, dy01, dz01, dx02, dy02, dz02;
    f64 val;
    f32 diff;
    f32 t;
    f32 floorY;
    u8 hit;
    f32 threshold;
    s32 padB[1];
    u8 closer;
    s32 padC[3];
    f32 startY;
    s32 iz;
    s32 ix;

    hit = 0;
    floorY = 999999.0f;
    cell = ((s32)z / D_global_asm_807F9452) * D_global_asm_807F9454 + (s32)x / D_global_asm_807F9450;
    startY = *yInOut;
    threshold = *yInOut + 4.0;
    threshold *= 6.0f;
    if (cell >= D_global_asm_807F9518) {
        return 0;
    }
    if (D_global_asm_807F9454 <= x / D_global_asm_807F9450 || x < 0.0) {
        if (current_map == MAP_CREEPY_CASTLE && actor != NULL) {
            return collisionTestHardcodedFloorPlane(&floorY, threshold, startY, yInOut);
        }
        return 0;
    }
    if (D_global_asm_807F9456 <= z / D_global_asm_807F9452 || z < 0.0) {
        if (current_map == MAP_CREEPY_CASTLE && actor != NULL) {
            return collisionTestHardcodedFloorPlane(&floorY, threshold, startY, yInOut);
        }
        return 0;
    }
    collisionCellEnsureLoaded(cell);
    x = x * 6.0f;
    z = z * 6.0f;
    if (actor != NULL && actor->floorTriangle != NULL && collisionCheckTriangleXZBoundsS16(actor->floorTriangle, x, z) != 0 &&
        collisionPointInTriangleXZS16(actor->floorTriangle, x, z) != 0 && D_global_asm_807F5FC0 == 0) {
        tri = actor->floorTriangle;
        triEnd = tri + 1;
    } else {
        tri = D_global_asm_807F9514[cell].tris;
        triEnd = D_global_asm_807F9514[cell].trisEnd;
    }
    iz = z;
    ix = x;
    while (tri != triEnd) {
        if (collisionCheckTriangleXZBoundsS16(tri, ix, iz) != 0 && collisionPointInTriangleXZS16(tri, x, z) != 0) {
            dx01 = tri->x[0] - tri->x[1];
            dy01 = tri->y[0] - tri->y[1];
            dz01 = tri->z[0] - tri->z[1];
            dx02 = tri->x[0] - tri->x[2];
            dy02 = tri->y[0] - tri->y[2];
            dz02 = tri->z[0] - tri->z[2];
            nx = (dy01 * dz02) - (dz01 * dy02);
            ny = (dz01 * dx02) - (dx01 * dz02);
            d = -((nx * tri->x[1]) + (ny * tri->y[1]) + (((dx01 * dy02) - (dy01 * dx02)) * tri->z[1]));
            if (ny * 2000.0 > 0.01 || ny * 2000.0 < -0.01) {
                val = PLANE_PROBE_FRACTION(x, z, nx, ny, (dx01 * dy02) - (dy01 * dx02), d);
                h2 = (2000.0 * val) - 1000.0;
                if (tri->flags & 4) {
                    offset = mapOffsetSlotGetValue(tri->offsetSlot) * 6.0f;
                    val = PLANE_PROBE_FRACTION(x, z, nx, ny, (dx01 * dy02) - (dy01 * dx02), d);
                    h2 = ((2000.0 * val) - 1000.0) + offset;
                }
                if ((tri->flags & 0x4000) && actor != NULL && (actor->collisionFlags & 1)) {
                    D_global_asm_807F94B7 = 1;
                }
                if ((tri->flags & 0x80) && *yInOut * 6.0f < h2) {
                    D_global_asm_807F94B0 = 1;
                }
                if ((tri->flags & 0x100) && actor != NULL && (actor->collisionFlags & 1)) {
                    if (*yInOut * 6.0f < h2 && ((diff = h2 - *yInOut * 6.0f) < 600.0f)) {
                        D_global_asm_807F94B8->stateFlags |= 0x2000;
                    }
                }
                if ((tri->flags & 0xA00) && actor != NULL && (actor->collisionFlags & 1)) {
                    if (*yInOut * 6.0f < h2 && ((diff = h2 - *yInOut * 6.0f) < 800.0f)) {
                        D_global_asm_807F94B8->stateFlags |= 0x4000;
                    }
                }
                if (tri->flags & 0x4850) {
                    if (actor != NULL) {
                        if (h2 < *yInOut * 6.0f) {
                            diff = *yInOut * 6.0f - h2;
                        } else {
                            diff = -(*yInOut * 6.0f - h2);
                        }
                        if ((tri->flags & 0x10) && diff < 40.0f) {
                            D_global_asm_807F94AE = 1;
                        }
                        if ((tri->flags & 0x40) && diff < 40.0f) {
                            D_global_asm_807F94AF = HAZARD_FLOOR_DAMAGE;
                        }
                    }
                } else {
                    if (D_global_asm_807F94BC != 0) {
                        collisionRecordTriangleS(tri, h2);
                    }
                    if (!(tri->flags & 1)) {
                        collisionCheckSlopeAngle(*yInOut * 6.0f, h2, 1, actor, 0);
                        collisionGetFloorTriangleNormal(*yInOut * 6.0f, h2, 1, tri->slopeType);
                        closer = collisionPickCloserFloor(floorY, h2, threshold, 1);
                        if (collisionCheckTriangleWindingS16(tri) != 0 && closer != 0) {
                            hit = 1;
                            floorY = h2;
                            hitTri = tri;
                            D_global_asm_807F94B5 = tri->tintPath & 0xF;
                            if (h2 < *yInOut * 6.0f) {
                                diff = *yInOut * 6.0f - h2;
                            } else {
                                diff = -(*yInOut * 6.0f - h2);
                            }
                            if (diff > 30.0f) {
                                t = (diff - 30.0f) / 120.0f;
                                if (t > 1.0) {
                                    D_global_asm_807F94B5 = 0xF;
                                } else {
                                    D_global_asm_807F94B5 += (0xF - D_global_asm_807F94B5) * t;
                                }
                            }
                            collisionStoreTriangleNormalAnglesS16(actor, tri, 1);
                            if (actor != NULL) {
                                actor->floorTriSurface[0] = tri->surface;
                                actor->tintA = D_global_asm_807F94B5;
                            }
                            D_global_asm_807F94B1 = tri->surface;
                            if (tri->flags & 2) {
                                *yInOut = floorY / 6.0f;
                                if (!(tri->flags & 8)) {
                                    D_global_asm_807F94AB = 1;
                                }
                                if (tri->flags & 0x2000) {
                                    D_global_asm_807F946E = 1;
                                }
                                if (actor != NULL && (tri->flags & 0x1000)) {
                                    actor->renderFlags |= 0x40;
                                }
                                if (actor != NULL) {
                                    actor->floorTriangle = tri;
                                }
                                return 1;
                            }
                        }
                    } else {
                        if (actor != NULL) {
                            if (actor->y * 6.0f < h2) {
                                actor->contactFlags |= 4;
                                actor->waterPathId[0] = tri->tintPath >> 4;
                                if (actor->waterPathId[0] == 0xF) {
                                    actor->waterPathId[0] = -1;
                                }
                            }
                            actor->contactFlags |= 2;
                            actor->waterY = h2 / 6.0;
                        }
                        if (tri->flags & 0x20) {
                            collisionCheckSlopeAngle(*yInOut * 6.0f, h2, 1, actor, 1);
                        }
                        D_global_asm_807F9484 = 1;
                        D_global_asm_807F9488 = h2 / 6.0;
                    }
                }
            }
        }
        tri++;
    }
    if (hit) {
        *yInOut = floorY / 6.0f;
        if (!(hitTri->flags & 8)) {
            D_global_asm_807F94AB = 1;
        }
        if (hitTri->flags & 0x2000) {
            D_global_asm_807F946E = 1;
        }
        if (actor != NULL && (hitTri->flags & 0x1000)) {
            actor->renderFlags |= 0x40;
        }
    }
    if (current_map == MAP_CREEPY_CASTLE && actor != NULL) {
        hit |= collisionTestHardcodedFloorPlane(&floorY, threshold, startY, yInOut);
    }
    if (actor != NULL) {
        actor->floorTriangle = NULL;
    }
    return hit;
}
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
