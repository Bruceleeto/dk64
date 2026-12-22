// actorResolveModelSlotCollision: C from the decomp_dk64 repo (its src/global/70FD0_collision_geometry.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorResolveModelSlotCollision
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "model.h"
#include "cutscene.h"
#include "map.h"
#include "collision.h"
#include "heap.h"
#include "sched.h"
#include "proto/boot/30E0_gunzip.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/5E020_hash_table.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/79890_collision_hit.h"
#include "proto/global/7BBD0_actor_collision.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/FE40_asset_dma.h"

enum CamBoundaryCondition {
    CAM_BOUND_CAMERA = 0,
    CAM_BOUND_NOT_CAMERA = 1,
    CAM_BOUND_NOT_TINY_RESIZED = 2,
    CAM_BOUND_TINY_RESIZED = 3,
    CAM_BOUND_RAMBI = 4,
    CAM_BOUND_ALWAYS = 5,
    CAM_BOUND_DIDDY_HOLDING = 6,
    CAM_BOUND_CHUNKY_RESIZED = 7,
    CAM_BOUND_ENGUARDE = 8
};


enum ArcWrapCase {
    ARC_WRAP_NONE = 0,
    ARC_WRAP_MIN = 1,
    ARC_WRAP_MAX = 2,
    ARC_WRAP_BOTH = 3
};
extern s16 sModelSlotExpireCursor;


typedef struct BufferCacheEntry {
    /* 0x00 */ void *tris;
    /* 0x04 */ void *rawTris;
    /* 0x08 */ u32 lastUsedFrame;
    /* 0x0C */ s32 romAddr;
    /* 0x10 */ s32 size;
    /* 0x14 */ s32 triCount;
} BufferCacheEntry;
 // size = 0x18

typedef struct CollisionTri {
    /* 0x00 */ s16 x0;
    /* 0x02 */ s16 y0;
    /* 0x04 */ s16 z0;
    /* 0x06 */ s16 x1;
    /* 0x08 */ s16 y1;
    /* 0x0A */ s16 z1;
    /* 0x0C */ s16 x2;
    /* 0x0E */ s16 y2;
    /* 0x10 */ s16 z2;
} CollisionTri;
 // size = 0x12

extern BufferCacheEntry *D_global_asm_807FB534;

extern s32 D_global_asm_807FB538;

extern Actor *sWallProbeActor;

extern s16 sWallProbeYaw;

extern u8 sWallProbeOk;

extern u8 D_global_asm_807FB549;

extern u8 sWallProbeActive;




extern u8 D_global_asm_807444FC;

extern ModelSlot *D_global_asm_807F6000;




typedef struct CollisionAssetTri {
    /* 0x00 */ s16 x0;
    /* 0x02 */ s16 y0;
    /* 0x04 */ s16 z0;
    /* 0x06 */ s16 x1;
    /* 0x08 */ s16 y1;
    /* 0x0A */ s16 z1;
    /* 0x0C */ s16 x2;
    /* 0x0E */ s16 y2;
    /* 0x10 */ s16 z2;
    /* 0x12 */ u8 flags;
    /* 0x13 */ u8 partId;
    /* 0x14 */ s8 bone;
} CollisionAssetTri;
void collisionBuildSlotBoxes(s32 slot, ModelAssetHeader *asset, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, f32 scale);
void modelSlotBuildTransformMatrix(s16 slot, s8 bone, f32 (*outMtx)[4]);
void modelBuildBoneChainMatrix(s32 *boneOffsets, u8 *base, f32 (*outMtx)[4]);
void collisionTransformNode(s32 slot, ModelAssetHeader *asset, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, f32 scale);
void dynamicBufferFree(DynamicBuffer *buf);


extern s32 current_map;

extern s32 D_global_asm_807FB530;
void collisionInitStaticCache(MapFileHeader *header);



typedef struct CollisionStaticTriIn {
    /* 0x00 */ s16 x0;
    /* 0x02 */ s16 y0;
    /* 0x04 */ s16 z0;
    /* 0x06 */ s16 x1;
    /* 0x08 */ s16 y1;
    /* 0x0A */ s16 z1;
    /* 0x0C */ s16 x2;
    /* 0x0E */ s16 y2;
    /* 0x10 */ s16 z2;
    /* 0x12 */ s16 normalYaw;
    /* 0x14 */ u8 normalYawFlipped;
    /* 0x15 */ u8 boundaryCondition;
    /* 0x16 */ u8 flags;
} CollisionStaticTriIn;


typedef struct CollisionStaticTriOut {
    /* 0x00 */ s64 nx;
    /* 0x08 */ s64 ny;
    /* 0x10 */ s64 nz;
    /* 0x18 */ s64 d;
    /* 0x20 */ f32 len;
    /* 0x24 */ s16 minY;
    /* 0x26 */ s16 maxY;
} CollisionStaticTriOut;
void collisionLoadStaticCell(s32 cell);


extern s32 D_global_asm_80747D70;
void modelSlotExpireNextBuffers(void);
void collisionBufferCacheUpdate(void);
void collisionPurgeExpiredBuffers(void);
s32 collisionTransformTriangle(CollisionAssetTri *tri, CollisionBox *out, f32 (*mtx)[4]);
s32 collisionIsTriangleDegenerate(CollisionTri *tri);
s8 collisionTriangleSlopeClass(s16 *a);
s16 collisionTriangleNormalYaw(s16 *verts, u8 *outFlag);
s32 collisionBuildStaticTri(void *inData, void *outData);
s32 collisionBuildPlane(CollisionBox *box);
void actorSub140Free(ActorSub140 *sub);


typedef struct ActorSub140Tri {
    /* 0x00 */ f32 x[9];
    /* 0x24 */ f32 out[9];
    /* 0x48 */ u32 boneOffset[3];
    /* 0x54 */ s16 id;
    /* 0x56 */ u8 enabled;
    /* 0x57 */ u8 pad57;
} ActorSub140Tri;
 // size = 0x58

typedef struct ActorSub140SrcTri {
    /* 0x00 */ f32 x[9];
    /* 0x24 */ s32 boneOffset;
    /* 0x28 */ s16 id;
    /* 0x2A */ u8 enabled;
    /* 0x2B */ u8 pad2B;
} ActorSub140SrcTri;
ActorSub140 *actorSub140CreateFromData(f32 x, f32 y, f32 z, f32 scale, f32 radius, f32 height, void *boxBounds, Mtx *mtx0, Mtx *mtx1, u8 *data);
void actorSetNodeValue(Actor *actor, s32 index, u16 value);
void actorOrNodeFlags(Actor *actor, s32 index, u8 flags);
void actorClearNodeFlags(Actor *actor, s32 index, u8 flags);
void actorSetBoxEnableById(Actor *actor, s32 id, u8 value);
void actorSetTriangleEnableById(Actor *actor, s32 id, u8 enabled);
ActorSub140 *actorSub140Alloc(f32 x, f32 y, f32 z, f32 scale, f32 radius, f32 height, void *boxBounds, Mtx *mtx0, Mtx *mtx1);
void actorAppendModelSubNode(Actor *actor, f32 x, f32 y, f32 z, s32 value);
void actorAppendModelNode(Actor *actor, f32 x, f32 y, f32 z, f32 scale, s32 mtxOffset);
void actorFreeModelNodeList(Actor *actor);
f32 actorGetOrSetNodeScale(Actor *actor, s32 index, f32 scale);
void actorSetNodeFlag(Actor *actor, s32 nodeIndex);
void actorClearNodeFlag(Actor *actor, s32 nodeIndex);
void actorClearAllNodeFlags(Actor *actor);
ModelNode *actorGetModelNodeByIndex(Actor *actor, s32 index);
ActorSub140 *actorSetCollisionRadius(Actor *actor, f32 radius);
void actorSub140SetVectors(Actor *actor, f32 x, f32 y, f32 z, f32 scale);
void actorUpdateModelMatrices(Actor *actor);
void actorSub140BuildBoxes(ActorSub140 *sub);
s32 collisionBuildBoxFromMatrix(f32 *m, CollisionBox *box);
void actorSub140TransformTriangles(ActorSub140 *sub);
u8 actorSetTargetAngleAndCheck(Actor *actor, s16 angle);
u8 actorClearTargetAngle(Actor *actor, s16 *arcMin, s16 *arcMax, u8 *hit);


extern PlayerStruct *character_change_array;

extern u8 D_global_asm_807FB547;

extern u8 D_global_asm_807FB602;

extern u8 sBoundaryTwoSided;

extern u8 D_global_asm_807FB606;
void func_global_asm_80672E90(s32, s32, s32);
u8 actorCheckTargetAngle(Actor *actor, s16 *arcMin, s16 *arcMax, u8 *actorHit);
void actorQueueCollisionCallbacks(Actor *actor);
s32 collisionSpheresOverlap(s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_global_asm_80673708(s32, s32, s32, s32, CollisionBox *, CollisionBox *, s16 *, s16 *);

extern u8 D_global_asm_807FB548;

extern u8 D_global_asm_807FB5FD;

extern u8 D_global_asm_807FB5FF;

extern u8 D_global_asm_807FB600;

extern u8 D_global_asm_807FB601;

extern u8 D_global_asm_807FB61C;
u8 actorCollideModelSlots(Actor *actor, s16 *arcMin, s16 *arcMax);



extern s32 D_global_asm_807FB5C4;

extern s32 D_global_asm_807FB5C8;

extern s32 D_global_asm_807FB5CC;

extern s32 D_global_asm_807FB5D0;

extern CollisionBox *D_global_asm_807FB5D8;
s32 func_global_asm_806744A8(CollisionBox *, s32, s32, s32, s32);
void actorBuildCollisionHit(s32 slot, Actor *actor, CollisionBox *boxes);
void actorReflectCollisionAngle(Actor *actor, CollisionBox *box, ActorSub140 *coll);
s32 actorGetCollisionThreshold(Actor *actor);


extern Actor *gCurrentActorPointer;
void modelSlotUpdateFacingTrigger(s32 slot);


extern u8 D_global_asm_807FB603;
s32 func_global_asm_806738D0(s32, s32, s32, s32, CollisionBox *, CollisionBox *);


s32 actorResolveModelSlotCollision(Actor *actor) {
    ActorSub140 *sub;
    s8 pad;
    s16 slot;
    DynamicBuffer *buf;
    f32 px[3];
    f32 py[3];
    f32 pz[3];
    f32 x;
    f32 y;
    f32 z;
    f32 pad1[8];
    f32 mtx[4][4];
    f32 pad2[16];
    f32 e1[3];
    f32 e2[3];
    f32 n[3];
    f32 out[3];
    s32 i;
    f32 scale;
    s32 ret;
    ModelNode *node;
    f32 inv;
    CsState *hit;

    {
        u8 kind;

        kind = 0;
        sub = actor->collision;
        ret = 0;
        slot = hashTableLookup(sub->hitSlotId);
        if (slot != -1) {
            buf = &D_global_asm_807F6000[slot].boxBuffer;
            if (!(buf->flags & 1)) {
                return 0;
            }
            D_global_asm_807FB603 = buf->pushBothSides;
            D_global_asm_807FB5FD = 1;
            D_global_asm_807FB600 = 1;
            D_global_asm_807FB602 = 0;
            func_global_asm_80672E90(sub->scaledX, sub->scaledY, sub->scaledZ);
            actorSetCameraBoundaryMode(actor->actorType);
            hit = D_global_asm_807F6000[slot].csState;
            if (hit != NULL) {
                if (hit->modelFlags & 4) {
                    kind = 1;
                }
                if (hit->modelFlags & 8) {
                    kind = 2;
                }
                if (hit->modelFlags & 0x10) {
                    kind = 3;
                }
                if (hit->modelFlags & 0x20) {
                    kind = 4;
                }
            }
            if (hit != NULL && hit->prevPushInput != 0) {
                ret = func_global_asm_80673708(sub->scaledX, sub->scaledY, sub->scaledZ, sub->hitRadius, buf->box_start, buf->box_end, &actor->arcYawMin, &actor->arcYawMax) & 0xFF;
            } else {
                actorSetTargetAngleBounds(buf->box_start + sub->hitBoxIndex);
                switch (kind) {
                case 0:
                    ret = func_global_asm_806738D0(sub->scaledX, sub->scaledY, sub->scaledZ, sub->hitRadius, buf->box_start, buf->box_end) & 0xFF;
                    func_global_asm_80673708(sub->scaledX, sub->scaledY, sub->scaledZ, sub->hitRadius, buf->box_start, buf->box_end, &actor->arcYawMin, &actor->arcYawMax);
                    break;
                case 1:
                case 2:
                    ret = func_global_asm_80673708(sub->scaledX, sub->scaledY, sub->scaledZ, sub->hitRadius, buf->box_start, buf->box_end, &actor->arcYawMin, &actor->arcYawMax) & 0xFF;
                    break;
                case 3:
                case 4:
                    ret = func_global_asm_80673708(sub->scaledX, sub->scaledY, sub->scaledZ, 0x64, buf->box_start, buf->box_end, &actor->arcYawMin, &actor->arcYawMax) & 0xFF;
                    break;
                }
            }
            if (D_global_asm_807FB601 != 0 && hit != NULL) {
                D_global_asm_807F6000[slot].csState->hitId = D_global_asm_807FB601;
                D_global_asm_807F6000[slot].csState->hitActorType = actor->actorType;
            }
            if (D_global_asm_807F6000[slot].csState != NULL && D_global_asm_807F6000[slot].csState->contactCallbacks != 0) {
                actorQueueCollisionCallbacks(actor);
            }
            if (hit != NULL && hit->prevPushInput != 0 && D_global_asm_807FD610[playerFindIndexByActor(actor)].stickMag > 30.0) {
                ret = 1;
            }
            if (actor->collisionFlags & 1) {
                actorCalcPlaneContactPoint(actor, slot, sub);
            }
            if (ret != 0) {
                modelSlotBuildTransformMatrix(slot, sub->hitMtxIndex, mtx);
                guMtxXFMF(mtx, sub->hitPosX, sub->hitPosY, sub->hitPosZ, &x, &y, &z);
                if (kind == 1 || kind == 4) {
                    actor->x = x;
                    actor->z = z;
                } else {
                    for (i = 0; i < 3; i++) {
                        guMtxXFMF(mtx, sub->hitTriX[i], sub->hitTriY[i], sub->hitTriZ[i], &px[i], &py[i], &pz[i]);
                    }
                    e1[0] = px[2] - px[0];
                    e1[1] = py[2] - py[0];
                    e1[2] = pz[2] - pz[0];
                    e2[0] = px[1] - px[0];
                    e2[1] = py[1] - py[0];
                    e2[2] = pz[1] - pz[0];
                    n[0] = (e1[1] * e2[2]) - (e1[2] * e2[1]);
                    n[1] = (e1[2] * e2[0]) - (e1[0] * e2[2]);
                    n[2] = (e1[0] * e2[1]) - (e1[1] * e2[0]);
                    inv = 1.0f / sqrtf(((n[0] * n[0]) + (n[1] * n[1])) + (n[2] * n[2]));
                    out[0] = n[0] * inv;
                    out[1] = n[1] * inv;
                    out[2] = n[2] * inv;
                    if (sub->slotPushDist != 0) {
                        D_global_asm_807FB5D0 = sub->slotPushDist + 5;
                        if (sub->maxPushDist < D_global_asm_807FB5D0) {
                            D_global_asm_807FB5D0 = sub->maxPushDist;
                        }
                    } else {
                        D_global_asm_807FB5D0 = sub->hitRadius;
                        if (D_global_asm_807FB5D0 < 0xF) {
                            D_global_asm_807FB5D0 = 0xF;
                        }
                        if (sub->maxPushDist < D_global_asm_807FB5D0) {
                            D_global_asm_807FB5D0 = sub->maxPushDist;
                        }
                    }
                    if (kind == 3) {
                        D_global_asm_807FB5D0 = 0x46;
                    }
                    sub->slotPushDist = D_global_asm_807FB5D0;
                    scale = (f32)D_global_asm_807FB5D0 / 8;
                    out[0] = out[0] * scale;
                    out[1] = out[1] * scale;
                    out[2] = out[2] * scale;
                    if (kind == 3 || actorCheckPointInAngleArc(actor, x - out[0], z - out[2]) != 0) {
                        actor->x = x - out[0];
                        actor->z = z - out[2];
                    }
                }
            } else {
                node = sub->nodes;
                while (node != NULL) {
                    if (node->active != 0) {
                        i = func_global_asm_80673708(node->scaledX, node->scaledY, node->scaledZ, node->scaledRadius, buf->box_start, buf->box_end, &actor->arcYawMin, &actor->arcYawMax); ret = (ret | i) & 0xFF; // LAYOUT: same-line call-result keeps 'or ret,ret,v0' operand order and no extra result var
                    }
                    node = node->next;
                }
            }
        }
    }
    return ret;
}


extern s16 D_global_asm_80753D50[];

extern s16 D_global_asm_80753D60[];

extern u8 cc_player_index;

extern s16 D_global_asm_807FD584;
void actorCalcPlaneContactPoint(Actor *actor, s16 slot, ActorSub140 *hit);


extern s16 sHitBoxYawMin;

extern s16 sHitBoxYawMax;

extern s16 sHitBoxBackYawMin;

extern s16 sHitBoxBackYawMax;
void actorSetTargetAngleBounds(CollisionBox *box);
u8 func_806730A4(s32, s32, s32, s32);
u8 func_806734E4(s32, s32, s32, s32, s16 *, s16 *);
s32 actorCheckTargetAngleBounds(Actor *actor, s16 *arcMin, s16 *arcMax);


extern PlayerState *extra_player_info_pointer;

extern s32 D_global_asm_807FB5DC;

extern s16 D_global_asm_807FB5F6;
CollisionBox *collisionBuildHitBox(s32, s16);
void actorUpdateFacingAndOffset(CollisionBox *box, s32 unused1, s32 unused2, s32 unused3);
void actorUpdateCollisionExtents(Actor *actor);
void actorUpdateSubActorOffsets(Actor *actor, u8 useHitBox);


extern CollisionBox *D_global_asm_807FB5D4;
void actorComputeBoxNormal(Actor *actor, f32 *outX, f32 *outY, f32 *outZ, u8 useHitBox);
s32 actorGetPlayerThreshold(Actor *actor);
void actorUpdateCollisionSpheres(Actor *actor, u8 force);
void actorUpdateNodePositions(ActorSub140 *sub, u8 force);
s32 getBonePosition(Actor *actor, s32 index, f32 *outX, f32 *outY, f32 *outZ);
void actorGetSubNodePos(Actor *actor, s32 index, f32 *outX, f32 *outY, f32 *outZ);
s32 actorStepSubNodeList(Actor *actor, s32 index);
u8 collisionTestSphere(f32 x, f32 y, f32 z, f32 radius, s16 *arcMin, s16 *arcMax, u8 testSlots, u16 boundaryMode);

extern s32 sColliderActorType;
u8 collisionTestSphereSlots(f32 fx, f32 fy, f32 fz, f32 fradius, s16 *arcMin, s16 *arcMax);
s16 mathAngleArcProximityScale(s16 angle, s16 arcMin, s16 arcMax, s16 maxValue);
s32 actorCheckPointInAngleArc(Actor *actor, f32 x, f32 z);
s32 actorAngleInArc(Actor *actor, s16 angle);
s32 mathAngleInArcWithMargin(s16 arcMin, s16 arcMax, s16 angle, s16 margin);
s32 actorAngleInArcWithMargin(Actor *actor, s16 angle, s16 margin);
s32 mathAngleClampToArc(s16 unused, s16 angle, s16 arcMin, s16 arcMax, s16 *out);
s32 mathAngleClampToArcWithMargin(s32 unused, s16 angle, s16 arcMin, s16 arcMax, s16 *out, s16 margin);
s16 mathAngleNearestArcPoint(s16 arcMin, s16 arcMax, s16 angle);
s16 mathAngleArcMidpoint(s16 start, s16 end);
void actorTouchSub140Timestamp(Actor *actor);
void actorUpdateMovementFlags(Actor *actor);
u8 actorHasActiveMovementFlags(Actor *actor);
void actorClearMovementFlags(Actor *actor);


extern s16 sCollisionTriMinYMargin;

extern s16 sCollisionTriMaxYMargin;
void actorSetCameraBoundaryMode(s32 mode);


extern Actor *gPlayerPointer;
s32 actorCheckCameraBoundaryCondition(s8 condition);
void actorBoundaryStub(void);
s32 actorRng(void);

#endif
