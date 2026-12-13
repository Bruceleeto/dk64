// proxPathActorFollowSpline: C from the decomp_dk64 repo (its src/global/133A90_prox_path.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_proxPathActorFollowSpline
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "model.h"
#include "sched.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/133A90_prox_path.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C700_spline.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/5E020_hash_table.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"

extern Actor *gCurrentActorPointer;

extern Actor *gCurrentPlayer;

extern PlayerStruct *character_change_array;


typedef struct ProxPathSegment {
    /* 0x00 */ u8 startNode;
    /* 0x01 */ u8 endNode;
    /* 0x02 */ u8 pad2[2];
    /* 0x04 */ f32 length;
    /* 0x08 */ f32 param6;
    /* 0x0C */ f32 param7;
    /* 0x10 */ s16 minAngle;
    /* 0x12 */ s16 maxAngle;
    /* 0x14 */ s16 angleB;
    /* 0x16 */ s16 angleC;
    /* 0x18 */ u8 disabled;
    /* 0x19 */ u8 pad19[3];
} ProxPathSegment;
 // size = 0x1C

// A path's owner key: an actor (slotType 0) or a model slot id (slotType 1/2, the
// hashTableLookup/modelSlotGetNodePos key). Lookups by key compare the raw word.
typedef union ProxPathOwner {
    Actor *actor;
    s32 id;
} ProxPathOwner;


enum ProxPathType {
    PROX_PATH_TYPE_SWING = 0,
    PROX_PATH_TYPE_MAP_PATH = 1
};


typedef struct ProxPath {
    /* 0x00 */ ProxPathOwner owner;
    /* 0x04 */ u8 slotType;
    /* 0x05 */ u8 pathIndex;
    /* 0x06 */ u8 pathType;
    /* 0x07 */ u8 segmentCount;
    /* 0x08 */ f32 minDist;
    /* 0x0C */ f32 maxDist;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ f32 moveSpeed;
    /* 0x18 */ u8 endBehavior;
    /* 0x19 */ u8 pad19[3];
    /* 0x1C */ f32 attachDist;
    /* 0x20 */ f32 detachDist;
    /* 0x24 */ f32 actionDist;
    /* 0x28 */ f32 paramC;
    /* 0x2C */ f32 paramD;
    /* 0x30 */ u8 paramE;
    /* 0x31 */ u8 enabled;
    /* 0x32 */ u8 pad32[2];
    /* 0x34 */ ProxPathSegment *segments;
    /* 0x38 */ struct ProxPath *next;
} ProxPath;
 // size = 0x3C

extern ProxPath *gProxPathList;
void proxPathListClear(void);
void proxPathSetEnabled(s32 id, u8 pathIndex, u8 enabled);
void proxPathSetEndBehavior(s32 id, u8 pathIndex, u8 endBehavior);
void proxPathAdd(Actor *actor, u8 slotType, u8 pathIndex, u8 pathType, u8 segmentCount, f32 minDist, f32 maxDist, f32 moveSpeed, f32 attachDist, f32 detachDist, f32 actionDist, u8 endBehavior, f32 paramC, f32 paramD, u8 paramE);
void proxPathSetSegment(Actor *actor, u8 pathIndex, u8 segmentIndex, u8 startNode, u8 endNode, f32 length, f32 param6, f32 param7, u8 disabled, s16 minAngle, s16 maxAngle, s16 angleB, s16 angleC);
void proxPathRemoveOwner(s32 id);


extern u8 cc_number_of_players;
void proxPathUpdateAllPlayers(void);
f32 sqrtf(f32);
void proxPathAttachNearestToPlayer(Actor *playerActor, u8 playerIndex, u8 allowBoss);


extern ModelSlot *D_global_asm_807F6000;
u8 proxPathGetActorPosition(Actor *actor, u8 mode, f32 *outX, f32 *outY, f32 *outZ);


extern s16 D_global_asm_807FD584;

extern s16 gKongProxPathReachBonus[];
s32 proxPathFindNearestSegment(Actor *actor, ProxPath *path, f32 *outDist, u8 *outSegment);
s32 proxPathSegmentAngleCheck(ProxPath *path, s32 segmentIndex, s16 angle);
f32 proxPathAttachToSegment(Actor *actor, PlayerState *state, ProxPath *path, u8 segmentIndex);
void proxPathGetDistanceAt(ProxPath *path, u8 segmentIndex, f32 t, f32 *outDist);
void proxPathFindDistanceSegment(ProxPath *path, f32 dist, u8 *outSegment, f32 *outT);


extern PlayerState *extra_player_info_pointer;

extern u32 D_global_asm_80744478;
void proxPathAdvance(f32 speedMultiplier);
void proxPathFollowerStep(Actor **pActor);




void proxPathActorFollowSpline(Actor *actor, PlayerState *state, ProxPath *path, u8 segmentIndex, f32 t) {
    f32 pad1[21];
    f32 p2[3];
    f32 p1[3];
    f32 p0[3];
    s8 idx2;
    f32 a;
    f32 b;
    s16 slot;
    f32 modelF[4][4];
    f32 stepF[4][4];
    s32 pad3;
    f32 yawRotF[4][4];
    f32 ox;
    f32 oy;
    f32 oz;
    f32 yaw;
    f32 pad2[4];
    Mtx blendMtx;
    s8 idx;
    f32 savedScale;
    Mtx prevMtx;
    Mtx curMtx;
    splineSetBasisTension(0.5f);
    idx = segmentIndex;
    a = t - 0.1;
    if (a < 0.0) {
        a += 1.0;
        idx--;
        if (idx < 0) {
            a = 0.0f;
            idx = 0;
        }
    }
    proxPathInterpolatePosition(idx, a, path, &p0[0], &p0[1], &p0[2]);
    b = t + 0.1;
    idx2 = segmentIndex;
    if (b > 1.0) {
        b -= 1.0;
        idx2++;
        if (idx2 == path->segmentCount) {
            idx2 = path->segmentCount - 1;
            b = 1.0;
        }
    }
    proxPathInterpolatePosition(idx2, b, path, &p1[0], &p1[1], &p1[2]);
    proxPathInterpolatePosition(segmentIndex, t, path, &p2[0], &p2[1], &p2[2]);
    savedScale = state->pathAttachBlend;
    state->pathAttachBlend = 1.0;
    actor->x = (p2[0] - state->pathAttachX) * state->pathAttachBlend + state->pathAttachX;
    actor->y = (p2[1] - state->pathAttachY) * state->pathAttachBlend + state->pathAttachY;
    actor->z = (p2[2] - state->pathAttachZ) * state->pathAttachBlend + state->pathAttachZ;
    mathNudgeCoords(p0[0], p0[2], &p1[0], &p1[2]);
    yaw = mathAtan2(p1[0] - p0[0], p1[2] - p0[2]) * 57.29577637f + 180.0f;
    guTranslateF(modelF, 0.0f, state->pathAttachBlend * -80.0f, 0.0f);
    guScaleF(stepF, actor->sub4->scaleX, actor->sub4->scaleY, actor->sub4->scaleZ);
    guMtxCatF(modelF, stepF, modelF);
    guRotateF(stepF, actor->yaw / 4095.0 * 360.0, 0.0f, 1.0, 0.0f);
    guMtxCatF(modelF, stepF, modelF);
    guRotateF(stepF, -90.0f, 1.0, 0.0f, 0.0f);
    guMtxCatF(modelF, stepF, modelF);
    guAlignF(stepF, yaw, p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]);
    guMtxCatF(modelF, stepF, modelF);
    guRotateF(yawRotF, actor->yaw / 4095.0 * 360.0, 0.0f, 1.0, 0.0f);
    yaw = path->segments[segmentIndex].param6 + (path->segments[segmentIndex].param7 - path->segments[segmentIndex].param6) * t;
    guMtxXFMF(yawRotF, 0.0f, 0.0f, -yaw * state->pathAttachBlend, &ox, &oy, &oz);
    guTranslateF(stepF, ox, oy, oz);
    guMtxCatF(modelF, stepF, modelF);
    guMtxCatF(modelF, stepF, modelF);
    guTranslateF(stepF, actor->x, actor->y, actor->z);
    guMtxCatF(modelF, stepF, actor->modelMtx);
    state->pathAttachBlend = savedScale;
    if (savedScale < 1.0) {
        guMtxF2L(state->pathAttachMtx, &prevMtx);
        guMtxF2L(actor->modelMtx, &curMtx);
        mtxLerpL(&prevMtx, &curMtx, 1.0 - state->pathAttachBlend, &blendMtx);
        guMtxL2F(actor->modelMtx, &blendMtx);
    }
    state->pathAttachBlend += 0.1;
    if (state->pathAttachBlend > 1.0) {
        state->pathAttachBlend = 1.0;
    }
    state->pathYawMin = (s16)(path->segments[segmentIndex].minAngle + (path->segments[segmentIndex].maxAngle - path->segments[segmentIndex].minAngle) * t);
    state->pathYawMax = (s16)(path->segments[segmentIndex].angleB + (path->segments[segmentIndex].angleC - path->segments[segmentIndex].angleB) * t);
    switch (path->slotType) {
    case PROX_PATH_OWNER_MODEL_SLOT:
    case 2:
        slot = hashTableLookup(path->owner.id);
        state->pathYawMin = ((s32)(D_global_asm_807F6000[slot].rotY * 4096.0f / 360.0f) + state->pathYawMin) & 0xFFF;
        state->pathYawMax = ((s32)(D_global_asm_807F6000[slot].rotY * 4096.0f / 360.0f) + state->pathYawMax) & 0xFFF;
        break;
    case PROX_PATH_OWNER_ACTOR:
        state->pathYawMin = (state->pathYawMin + path->owner.actor->yaw) & 0xFFF;
        state->pathYawMax = (state->pathYawMax + path->owner.actor->yaw) & 0xFFF;
        break;
    }
}
void proxPathInterpolatePosition(u8 segmentIndex, f32 t, ProxPath *path, f32 *outX, f32 *outY, f32 *outZ);
void proxPathGetSegmentMatrices(Actor *actor, u8 slotType, u8 nodeA, u8 nodeB, void **outMtxA, void **outMtxB);
void mtxLerpL(Mtx *from, Mtx *to, f32 t, Mtx *dst);

#endif
