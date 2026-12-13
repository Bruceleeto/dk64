// func_race_80027CE8: C from the decomp_dk64 repo (its src/race/36B0_racer_ai.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_race_80027CE8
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

void func_race_80027CE8(void) {
    RaceParticipant *state;
    RacePathState *cursor;
    Actor *targetActor;
    RacePathState *targetCursor;
    s32 pad44;
    RaceTarget *raceTarget;
    f32 distToTarget;
    f32 targetSpeed;
    u8 laneSettled;
    u8 laneRoll;
    s32 nodeIndex;
    s32 foundCompetitor;
    Actor *competitorActor;
    Actor *leaderActor;
    RaceParticipant *targetState;
    RacePathState *competitorCursor;
    f32 competitorDist;

    state = ((RaceCarActor *)gCurrentActorPointer)->participant;
    cursor = ((RaceCarActor *)gCurrentActorPointer)->path;
    targetActor = cursor->targetActor;
    targetCursor = ((RacePathActor *)targetActor)->path;
    raceTarget = ((RaceCarActor *)gCurrentActorPointer)->raceTarget;
    distToTarget = func_race_80027920(gCurrentActorPointer, cursor, targetActor, targetCursor);
    targetSpeed = func_race_8002E1C8(raceTarget, distToTarget, D_race_8002FBD0, D_race_8002FC00);
    laneSettled = (cursor->lane == cursor->targetLane) && (cursor->laneSettleTimer == 0);
    if (raceTarget->curveMode != RACE_CURVE_FINAL_STRETCH) {
        leaderActor = state->actor;
        if (func_race_80027BD0(cursor, state, leaderActor->customState) > 0.8) {
            func_race_8002DE78(raceTarget, RACE_CURVE_FINAL_STRETCH, D_race_8002FBD0, D_race_8002FC00);
        }
    }
    switch (raceTarget->curveMode) {
    case RACE_CURVE_BOOST:
        func_race_80027C60();
    case RACE_CURVE_FINAL_STRETCH:
    case RACE_CURVE_NORMAL:
        if (laneSettled) {
            laneRoll = (randomLcgNext() & 0xFF) < 0x14;
            if ((D_race_8002FBD0[1].x < distToTarget) && (distToTarget < D_race_8002FBD0[2].x) && (cursor->lane != targetCursor->lane) && laneRoll) {
                func_race_80027AF8(cursor, targetCursor->lane - cursor->lane);
            } else if ((D_race_8002FBD0[3].x < distToTarget) && (distToTarget < D_race_8002FBD0[4].x) && (cursor->lane == targetCursor->lane) && laneRoll) {
                func_race_80027B30(cursor);
            }
            laneSettled = (cursor->lane == cursor->targetLane) && (cursor->laneSettleTimer == 0);
            if (laneSettled) {
                if ((distToTarget < D_race_8002FBD0[1].x) || (D_race_8002FBD0[2].x < distToTarget)) {
                    foundCompetitor = 0;
                    for (nodeIndex = 2; nodeIndex < 7 && foundCompetitor == 0; nodeIndex++) {
                        if (spawnNodeHasActor(nodeIndex) != 0) {
                            competitorActor = getSpawnerTiedActor(nodeIndex, 0);
                            competitorCursor = ((RacePathActor *)competitorActor)->path;
                            if (competitorCursor->lane == cursor->lane) {
                                competitorDist = func_race_80027920(gCurrentActorPointer, cursor, competitorActor, competitorCursor);
                                if ((competitorDist > 20.0f) && (competitorDist < 300.0f)) {
                                    foundCompetitor = 1;
                                    func_race_80027B30(cursor);
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    }
    state->throttle = targetSpeed;
    if ((distToTarget < 0.0f) && (raceTarget->distSq > 0.0f)) {
        if (gCurrentActorPointer->soundSlots[1] == -1) {
            sfxPlayActorSound(gCurrentActorPointer, 0x130, 0, 1, 1, 0xFF, 1.0f, 0);
        }
        gCurrentActorPointer->soundTimer = 0x14;
    }
    if (gCurrentActorPointer->soundTimer > 0) {
        gCurrentActorPointer->soundTimer--;
    } else if (gCurrentActorPointer->soundSlots[1] != -1) {
        sfxStopSlotSound(gCurrentActorPointer, 1);
    }
    if (distToTarget < -7000.0f) {
        targetState = targetActor->customState;
        targetState->eliminated = 1;
    }
    raceTarget->distSq = distToTarget;
}
void func_race_800280E8(RacePathState *cursor);
void func_race_800282D8(void);


extern s16 D_global_asm_80770628[];

extern f32 D_global_asm_80770B68[];

extern f32 D_global_asm_80770BC0[];
void func_race_800283D4(f32 moveSpeed);
extern s32 D_race_8002FC0C[5];
void func_race_80028440(void);


extern PlayerStruct *character_change_array;
void func_race_80028AD0(void);
void raceFindNearestWaypoint(RacePathState *cursor);
void raceObstacleCarBehaviorUpdate(void);

#endif
