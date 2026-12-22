// func_race_80028AD0: C from the decomp_dk64 repo (its src/race/36B0_racer_ai.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_race_80028AD0
#include "common.h"
#include "race.h"
#include "actor.h"
#include "sched.h"
#include "text.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/131B0_rumble.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/126260_command_queue.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/166A0_random.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/80150_barrels.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/ACDC0_pause_menu.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/race/1770_path_follow.h"
#include "proto/race/36B0_racer_ai.h"
#include "proto/race/7BD0_manager.h"


// Race car actors (func_race_80028440, raceObstacleCarBehaviorUpdate): Actor plus their
// component pointers from 0x178 on.
typedef struct RaceCarActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ RaceParticipant *participant;
    /* 0x17C */ RacePathState *path;
    /* 0x180 */ u8 *bumpCooldown; // func_race_800280E8: no new bump while nonzero
    /* 0x184 */ RaceTarget *raceTarget;
} RaceCarActor;


// The racers the cars and the race camera follow: the participant is the customState (0x174),
// the path cursor the second component.
typedef struct RacePathActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ RacePathState *path;
} RacePathActor;


extern Actor *gCurrentActorPointer;
s32 raceGetWaypointDiff(s32 pathLength, RacePathState *curA, RacePathState *curB);
f32 func_race_80027710(s32 pathLength, Actor *actor, RacePathState *cursor);
f32 raceGetPathDistance(s32 pathLength, u16 laneIndex, u16 waypointIndex);
f32 func_race_80027920(Actor *actorA, RacePathState *curA, Actor *actorB, RacePathState *curB);
void func_race_80027AF8(RacePathState *cursor, s8 dir);
void func_race_80027B30(RacePathState *cursor);
f32 func_race_80027BD0(RacePathState *cursor, RaceParticipant *state, RaceParticipant *leaderState);


extern EffectGridAsset D_global_asm_80720120;
void func_race_80027C60(void);
extern RaceCurvePoint D_race_8002FBD0[6];
extern RaceVec3f D_race_8002FC00[1];
void func_race_80027CE8(void);
void func_race_800280E8(RacePathState *cursor);
void func_race_800282D8(void);


extern s16 D_global_asm_80770628[];

extern f32 D_global_asm_80770B68[];

extern f32 D_global_asm_80770BC0[];
void func_race_800283D4(f32 moveSpeed);
extern s32 D_race_8002FC0C[5];
void func_race_80028440(void);


extern PlayerStruct *character_change_array;


void func_race_80028AD0(void) {
    s32 pad54[3];
    Actor *targetActor;
    RaceParticipant *targetState;
    RacePathState *targetCursor;
    s32 pad44;
    PlayerState *playerState;
    s32 pad3C;
    s32 pathLength;
    f32 dist;
    f32 gapScale;
    f32 camYOffset;
    f32 distNorm;
    RacePathState *cursor;
    RaceParticipant *state;
    Actor *playerActor;

    cursor = ((RacePathActor *)gCurrentActorPointer)->path;
    state = gCurrentActorPointer->customState;
    targetActor = cursor->targetActor;
    targetState = targetActor->customState;
    targetCursor = ((RacePathActor *)targetActor)->path;
    playerActor = character_change_array[targetState->playerIdx].actor;
    playerState = playerActor->customState;
    pathLength = D_global_asm_807F5FD4[cursor->lane + 1] - D_global_asm_807F5FD4[cursor->lane];
    gapScale = 1.0f;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        cursor->waypoint = func_race_8002578C(pathLength, targetCursor->waypoint);
        cursor->waypoint = func_race_8002578C(pathLength, cursor->waypoint);
        cursor->lane = cursor->targetLane = 1;
        func_race_80026354(cursor, state, 0);
    }
    if (state->raceStatus != targetState->raceStatus) {
        state->raceStatus = targetState->raceStatus;
        state->statusStep = 0;
    }
    dist = func_race_80027920(gCurrentActorPointer, cursor, targetActor, targetCursor);
    if (cursor->targetLane != targetCursor->targetLane) {
        cursor->targetLane = targetCursor->targetLane;
        cursor->laneBlend = 0.0f;
    }
    if ((state->raceStatus >= 2) && (state->raceStatus < 4)) {
        if (targetCursor->boostTimer > 24.0) {
            gapScale = -2.5f;
        } else if (targetCursor->boostAmount > 0.5f) {
            gapScale = 2.5f;
        }
        cursor->stunTimer = targetCursor->stunTimer;
        cursor->boostTimer = targetCursor->boostTimer;
        state->throttle = targetState->throttle + ((dist - (90.0f * gapScale)) * 0.006f);
        if ((dist < 30.0f) && (targetActor->speedXZ < gCurrentActorPointer->speedXZ)) {
            gCurrentActorPointer->speedXZ = targetActor->speedXZ;
        }
        func_race_80026354(cursor, state, 0);
    }
    if ((state->raceStatus < 4) && (state->raceStatus > 0)) {
        distNorm = dist / 90.0f;
        camYOffset = (distNorm < 0.0f) ? 0.0f : (distNorm > 1.0f) ? 1.0f : distNorm;
        camYOffset = (20.0f * camYOffset) + 20.0f;
        camSetFixedView(playerState->camActor, gCurrentActorPointer->x, gCurrentActorPointer->y + camYOffset, gCurrentActorPointer->z, targetActor->x, targetActor->y + 20.0f, targetActor->z, 1);
    }
}
void raceFindNearestWaypoint(RacePathState *cursor);
void raceObstacleCarBehaviorUpdate(void);

#endif
