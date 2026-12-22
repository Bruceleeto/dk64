// actorCollisionGetNodeHitPoint: C from the decomp_dk64 repo (its src/global/79890_collision_hit.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorCollisionGetNodeHitPoint
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "proto/global/15050_heap.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/79890_collision_hit.h"
#include "proto/global/7CA80_actor_manager.h"

typedef struct CollisionHitRecordNode {
    f32 dist;
    f32 localX;
    f32 localY;
    f32 localZ;
    s32 sourceNodeIndex;
    s32 nodeIndex;
    s32 sourceId;
    struct CollisionHitRecordNode *next;
} CollisionHitRecordNode;



extern u8 D_global_asm_807FB606;

extern CollisionHitRecordNode *gCollisionHitListHead;

extern CollisionHitRecordNode *gCollisionHitListTail;

extern s32 gCollisionHitCount;

extern u8 D_global_asm_807444FC;
s32 collisionSpheresOverlap(s32, s32, s32, s32, s32, s32, s32, s32);


u8 actorCollisionGetNodeHitPoint(Actor *self, Actor *other, f32 *outX, f32 *outZ) {
    ActorCallbackNode *cb;
    f32 otherX;
    f32 otherY;
    f32 otherZ;
    s32 pad[3];
    CollisionHitRecord *hit;
    ModelNode *node;
    ActorSub140 *collision;
    s32 i;
    s32 j;
    f32 hitDist;
    s32 pad2;
    u8 foundCb;
    u8 matched;

    cb = self->callbacks;
    matched = 0;
    foundCb = 0;
    D_global_asm_807FB606 = 0;
    collision = self->collision;
    actorUpdateCollisionSpheres(self, 1);
    if (!actorTableContains(other)) {
        return 0;
    }

    otherX = other->x;
    otherY = other->y;
    otherZ = other->z;

    while (cb != NULL && !foundCb) {
        if (cb->eventType == ACTOR_CB_COLLISION_HIT && cb->source == other) {
            hit = cb->payload;
            for (j = 0; j < cb->payloadCount; j++, hit++) {
                hitDist = hit->dist;
                node = collision->nodes;
                for (i = hit->nodeIndex - 1; i != 0; i--) {
                    node = node->next;
                }
                if (collisionSpheresOverlap(otherX * 8.0f, otherY * 8.0f, otherZ * 8.0f, hitDist * 8.0f,
                                            node->scaledX, node->scaledY, node->scaledZ, node->scaledRadius)) {
                    matched = 1;
                    collisionNodeLocalToWorldXZ(self, hit, outX, outZ);
                }
                collisionComputeArcYawBounds(otherX * 8.0f, otherZ * 8.0f, node->scaledX, node->scaledZ, &other->arcYawMin, &other->arcYawMax);
                other->hasArcBounds = 1;
                other->collisionHit = 1;
            }
            foundCb = 1;
        }
        cb = cb->next;
    }

    if (D_global_asm_807FB606 != 0) {
        other->renderFlags |= 0x100;
    }
    return matched;
}
void actorCollisionCheckNodeSpheres(Actor *self);
void collisionWorldToNodeLocal(ActorSub140 *owner, f32 worldX, f32 worldY, f32 worldZ, ModelNode *node, f32 *outX, f32 *outY, f32 *outZ);
f32 collisionPointToSphereDistance(s32 ptX, s32 ptY, s32 ptZ, s32 sphereX, s32 sphereY, s32 sphereZ, s32 sphereRadius);
void collisionHitRecordAppend(s32 sourceId, f32 dist, f32 localX, f32 localY, f32 localZ, s32 node1Idx, s32 node2Idx);
void collisionHitRecordsFlush(Actor *self, Actor *otherActor);
void collisionNodeLocalToWorldXZ(Actor *owner, CollisionHitRecord *record, f32 *outWorldX, f32 *outWorldZ);
void func_806742C0(s16, s16, s16 *, s16 *);
void collisionComputeArcYawBounds(s32 x1, s32 y1, s32 x2, s32 y2, s16 *outMinAngle, s16 *outMaxAngle);

#endif
