// func_race_80028440: C from the decomp_dk64 repo (its src/race/36B0_racer_ai.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_race_80028440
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


void func_race_80028440(void) {
    s32 pad70[2];
    u8 *bumpCooldown;
    RaceTarget *raceTarget;
    s32 count;
    Actor *targetActor;
    RaceParticipant *state;
    RacePathState *cursor;
    u8 stunTimer;
    s32 idx;
    s32 pathId;
    s32 pad44[2];

    state = ((RaceCarActor *)gCurrentActorPointer)->participant;
    cursor = ((RaceCarActor *)gCurrentActorPointer)->path;
    bumpCooldown = ((RaceCarActor *)gCurrentActorPointer)->bumpCooldown;
    raceTarget = ((RaceCarActor *)gCurrentActorPointer)->raceTarget;
    targetActor = state->actor;
    initializeCharacterSpawnerActor();
    if (!(gCurrentActorPointer->flags & 0x10)) {
        count = D_global_asm_807F5FD4[cursor->lane + 1] - D_global_asm_807F5FD4[cursor->lane];
        gCurrentActorPointer->collisionMode = 0x3C;
        gCurrentActorPointer->flags &= ~1;
        cursor->lane = cursor->targetLane = 2;
        raceTarget->distSq = 0.0f;
        cursor->waypoint = func_race_8002578C(count, 0);
        raceTarget->chaseEnabled = 1;
        func_race_8002DE78(raceTarget, RACE_CURVE_BOOST, D_race_8002FBD0, D_race_8002FC00);
        state->raceStatus = RACE_STATUS_INTRO;
        if ((isFlagSet(0x12, 2) == 0) && (isFlagSet(0x8B, 0) == 0) && (gameIsInDKTVMode() == 0)) {
            playCutscene(gCurrentActorPointer, 0, 1);
            setFlag(0x12, 1, 2);
        } else {
            state->statusStep = 3;
        }
        currentActorClearFlag();
        D_global_asm_80750AC8 = 0xA;
        actorClearNodeFlag(gCurrentActorPointer, 4);
    }
    if (D_global_asm_807FBB70.bossFightPhase == 4) {
        func_race_800280E8(cursor);
    } else if (D_global_asm_807FBB70.bossFightPhase == 5) {
        cursor->stunTimer = 0x1E;
        cursor->shakeRoll = 0.0f;
    }
    if (*bumpCooldown != 0) {
        (*bumpCooldown)--;
    }
    stunTimer = cursor->stunTimer;
    if (stunTimer != 0) {
        if (stunTimer > 10.0f) {
            cursor->shakeRoll = (stunTimer - 10.0f) * 204.8f;
        } else {
            cursor->shakeRoll = 0.0f;
        }
    } else if ((state->raceStatus >= 2) && (state->raceStatus < 4)) {
        func_race_80027CE8();
    }
    if (state->raceStatus == RACE_STATUS_COUNTDOWN) {
        func_race_800282D8();
    }
    if (state->raceStatus < 5) {
        func_race_80026354(cursor, state, 1);
        gCurrentActorPointer->y += 50.0f * mathSinF(cursor->shakeRoll * 0.5f);
    } else {
        gCurrentActorPointer->speedXZ = 0.0f;
    }
    func_race_800283D4(gCurrentActorPointer->speedXZ);
    if (state->raceStatus == RACE_STATUS_INTRO) {
        switch (state->statusStep) { // NUMERIC: step index within the participant's current race status sequence (advanced by statusStep++ as each wait ends)
        case 0:
            if (gCurrentActorPointer->flags & 0x02000000) {
                state->statusStep++;
            }
            break;
        case 1:
            if (!(gCurrentActorPointer->flags & 0x02000000)) {
                camResumePath();
                state->statusStep++;
            }
            break;
        case 2:
            if (currentActorTestClearFlag() != 0) {
                currentActorClearFlag();
                state->statusStep++;
            }
            break;
        }
        if (state->statusStep < 3) {
            func_race_8002D72C(targetActor);
        } else {
            func_race_8002D754(targetActor);
            for (idx = 2; idx < 7; idx++) {
                spawnNodeSpawnById(idx, 0, 0, 0, 0, 0, 0);
            }
        }
    } else if (state->raceStatus == RACE_STATUS_FINISH_CAMERA) {
        if (state->statusStep == 0) {
            if (isFlagSet(0x8B, 0) == 0) {
                pathId = D_race_8002FC0C[func_race_8002E8EC(state, raceTarget->participant, 0xA)];
                playCutscene(gCurrentActorPointer, pathId, 1);
                currentActorClearFlag();
            } else {
                mapCheckAutoTransition();
            }
            state->statusStep++;
        }
    } else if (state->raceStatus == RACE_STATUS_POST_RACE) {
        switch (state->statusStep) { // NUMERIC: step index within the participant's current race status sequence (advanced by statusStep++ as each wait ends)
        case 0:
            if (isFlagSet(0x8B, 0) == 0) {
                setAction(0x55, 0, 0);
                gCurrentActorPointer->pitch = 0;
                gCurrentActorPointer->roll = 0;
                for (idx = 0; idx < 2; idx++) {
                    if (gCurrentActorPointer->soundSlots[idx] != -1) {
                        sfxStopSlotSound(gCurrentActorPointer, idx);
                    }
                }
            }
            state->statusStep++;
            break;
        case 1:
            if (gCurrentActorPointer->flags & 0x02000000) {
                state->statusStep++;
            }
            break;
        case 2:
            if (!(gCurrentActorPointer->flags & 0x02000000)) {
                camResumePath();
                if ((state->place == 0) || (slotQueueGetValue(SLOT_MINIGAME_COINS, 0) < 0xA)) {
                    state->statusStep = 3;
                }
                state->statusStep++;
            }
            break;
        case 3:
            if (currentActorTestClearFlag() != 0) {
                currentActorClearFlag();
                csModelStateSetFirstByte(0x62, 0xA);
                state->statusStep++;
            }
            break;
        case 4:
            if (currentActorTestClearFlag() != 0) {
                currentActorClearFlag();
                if (isFlagSet(0x8B, 0) != 0) {
                    mapCheckAutoTransition();
                } else {
                    hudSpawnTextScreen(TEXT_SCREEN_NO_REWARD);
                }
                state->statusStep++;
            }
            break;
        }
    }
    renderActor(gCurrentActorPointer, 0);
}


extern PlayerStruct *character_change_array;
void func_race_80028AD0(void);
void raceFindNearestWaypoint(RacePathState *cursor);
void raceObstacleCarBehaviorUpdate(void);

#endif
