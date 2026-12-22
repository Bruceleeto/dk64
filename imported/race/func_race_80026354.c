// func_race_80026354: C from the decomp_dk64 repo (its src/race/1770_path_follow.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_race_80026354
#include "common.h"
#include "race.h"
#include "compiler/ido/memory.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/race/1770_path_follow.h"
#include "proto/race/7BD0_manager.h"
s32 func_race_80025770(s32 pathLength, s32 curWaypoint);
s32 func_race_8002578C(s32 pathLength, s32 curWaypoint);


/* Effect node actor spawned by spawnNodeSpawnById: participant, path cursor and the race pair it registers. */
typedef struct RaceNodeActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ RaceParticipant *participant;
    /* 0x17C */ RacePathState *path;
    /* 0x180 */ u8 pad180[4];
    /* 0x184 */ RacePair *pair;
} RaceNodeActor;


extern Actor *gCurrentActorPointer;
void func_race_800257A4(RacePathState *pathState, f32 *outPos, f32 *inPos, s32 nextWaypoint, s32 nextNextWaypoint);


extern s32 D_global_asm_807F5FD0;
void func_race_8002597C(void);


extern u16 gMinigameCoinCount;

extern Actor *gLastSpawnedActor;
void raceInitOpponentEntities(Actor *parent);
void raceInitSplineAndOpponent(void);
void func_race_80026004(RacePathState *pathState, u8 timer, f32 amount);
void func_race_80026050(RacePathState *pathState, RaceParticipant *participant, s32 pathLength);


extern EffectGridAsset D_global_asm_8072006C;
extern EffectNode *D_race_8002FBB0[4];
extern u8 D_race_8002FBC0;
void func_race_80026098(f32 *tgt, f32 *pos);
void func_race_800261E0(RacePathState *pathState);



void func_race_80026354(RacePathState *pathState, RaceParticipant *participant, u8 spawnSparks) {
    s32 count;
    s32 next;
    s32 next2;
    TargetVec3f *points;
    TargetVec3f *cur;
    TargetVec3f *nxt;
    TargetVec3f *nxt2;
    f32 pos[3];
    f32 tgt[3];
    f32 ang;
    f32 thrust;
    f32 oldAng;
    f32 drag;
    f32 dist;
    u8 stunned;
    s16 yawDelta;
    f32 sparkX;
    f32 sparkY;
    f32 sparkZ;

    count = D_global_asm_807F5FD4[pathState->lane + 1] - D_global_asm_807F5FD4[pathState->lane];
    next = func_race_80025770(count, pathState->waypoint);
    next2 = func_race_80025770(count, next);
    points = D_global_asm_807F5FD4[pathState->lane];
    cur = &points[pathState->waypoint];
    nxt2 = &points[next2];
    nxt = &points[next];
    oldAng = gCurrentActorPointer->moveYaw;
    stunned = pathState->stunTimer;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        gCurrentActorPointer->x = cur->x;
        gCurrentActorPointer->y = cur->y;
        gCurrentActorPointer->z = cur->z;
        gCurrentActorPointer->speedXZ = 0.0f;
        gCurrentActorPointer->yaw = mathAngleBetweenPointsRad(nxt->x, nxt->z, gCurrentActorPointer->x, gCurrentActorPointer->z) * 2048.0 / 3.1415927f;
        gCurrentActorPointer->moveYaw = gCurrentActorPointer->yaw;
        pathState->bankAngle = 0.0f;
    }
    if (stunned != 0) {
        thrust = 0.0f;
        pathState->stunTimer--;
        gCurrentActorPointer->speedXZ = 0.0f;
        pathState->boostAmount = 0.0f;
        pathState->boostTimer = 0;
    } else {
        thrust = participant->throttle;
    }
    if (pathState->boostTimer != 0) {
        pathState->boostTimer--;
    } else {
        pathState->boostAmount *= 0.7;
    }
    drag = gCurrentActorPointer->speedXZ * gCurrentActorPointer->speedXZ * 0.0033333334f + 0.2;
    gCurrentActorPointer->speedXZ += thrust - drag;
    if (gCurrentActorPointer->speedXZ < 0.0f) {
        gCurrentActorPointer->speedXZ = 0.0f;
    }
    ang = mathAngleBetweenPointsRad(nxt->x, nxt->z, cur->x, cur->z) * 2048.0 / 3.1415927f;
    pos[0] = mathSinF(gCurrentActorPointer->moveYaw) * gCurrentActorPointer->speedXZ + gCurrentActorPointer->x;
    pos[2] = mathCosF(gCurrentActorPointer->moveYaw) * gCurrentActorPointer->speedXZ + gCurrentActorPointer->z;
    pos[1] = gCurrentActorPointer->y;
    dist = sqrtf((cur->x - nxt->x) * (cur->x - nxt->x) + (cur->z - nxt->z) * (cur->z - nxt->z));
    pathState->pitchAngle = mathAngleEaseToward(pathState->pitchAngle, mathAtan2(cur->y - nxt->y, dist) * 2048.0 / 3.1415927f, 3.0f);
    if (gCurrentActorPointer->speedXZ > 0.001) {
        gCurrentActorPointer->moveYaw = mathAngleEaseToward(gCurrentActorPointer->moveYaw, ang, 50.0f / gCurrentActorPointer->speedXZ);
    }
    if (mathPickCloserTargetPoint3D(pos[0], pos[1], pos[2], cur, nxt, nxt, nxt2, &tgt[0], &tgt[1], &tgt[2]) != 0) {
        func_race_80026050(pathState, participant, count);
        next = func_race_80025770(count, pathState->waypoint);
        next2 = func_race_80025770(count, next);
        cur = &points[pathState->waypoint];
        nxt2 = &points[next2];
    }
    if (pathState->lane != pathState->targetLane) {
        func_race_800257A4(pathState, tgt, pos, next, next2);
    } else if (pathState->laneSettleTimer != 0) {
        pathState->laneSettleTimer--;
    }
    func_race_80026098(tgt, pos);
    yawDelta = mathAngleSignedDistance(gCurrentActorPointer->moveYaw, (s16)oldAng);
    pathState->bankVelocity += -0.04f * gCurrentActorPointer->speedXZ * yawDelta * mathCosF(pathState->bankAngle);
    pathState->bankVelocity -= 10.0f * gCurrentActorPointer->speedXZ * mathSinF(pathState->bankAngle);
    pathState->bankVelocity *= 0.7f;
    pathState->bankAngle += pathState->bankVelocity;
    func_race_800261E0(pathState);
    if (spawnSparks != 0) {
        if ((randomLcgNext() & 0xFF) < gCurrentActorPointer->speedXZ * 0.3 && pathState->lane == pathState->targetLane) {
            mathPickCloserTargetPoint3D(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, cur, &points[next], &points[next], nxt2, &sparkX, &sparkY, &sparkZ);
            effectSetSpeed((s32)gCurrentActorPointer);
            effectSetCallback(timedLightOrbitUpdate);
            D_race_8002FBB0[D_race_8002FBC0] = drawSpriteAtPosition(&D_global_asm_8072006C, 0.4f, sparkX, sparkY, sparkZ);
            D_race_8002FBC0++;
            D_race_8002FBC0 = D_race_8002FBC0 % 4;
            playSoundAtPosition(sparkX, sparkY, sparkZ, 0x8A, 0x96, 0x7F, 0x14, 0x50, 0.3f, 0);
        }
    }
    if (participant != NULL) {
        nxt = &points[next];
        participant->nextPointDist = (gCurrentActorPointer->x - nxt->x) * (gCurrentActorPointer->x - nxt->x) + (gCurrentActorPointer->y - nxt->y) * (gCurrentActorPointer->y - nxt->y) + (gCurrentActorPointer->z - nxt->z) * (gCurrentActorPointer->z - nxt->z);
    }
}
void func_race_80026B20(RaceParticipant *participant);
void func_race_80026CA8(void);


extern s16 D_global_asm_80770628[];

extern f32 D_global_asm_80770B68[];

extern f32 D_global_asm_80770BC0[];
void func_race_80026D2C(f32 moveSpeed);
Gfx *func_race_80026EE4(Gfx *glist, Actor *actor);


extern Actor *gPlayerPointer;
void func_race_80026F04(void);


extern EffectGridAsset D_global_asm_80720340;

extern EffectGridAsset D_global_asm_8071FFA0;
void raceProjectileBehaviorUpdate(void);

#endif
