// func_race_8002A0AC: C from the decomp_dk64 repo (its src/race/52B0_competitor_motion.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_race_8002A0AC
#include "common.h"
#include "actor.h"
#include "race.h"
#include "sched.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/166A0_random.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/ACDC0_pause_menu.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/race/52B0_competitor_motion.h"
#include "proto/race/7BD0_manager.h"
#include "proto/race/A960_route_gates.h"

enum RaceOppWaypointAction {
    RACE_OPP_WAYPOINT_CHASE = 0,
    RACE_OPP_WAYPOINT_LEAD_SPRINT = 2,
    RACE_OPP_WAYPOINT_LEAP = 3
};
extern RaceCurvePoint D_race_8002FC20[6];
extern RaceVec3f D_race_8002FC50;
extern s32 raceOpponentFinishCamIds[5];


// Opponent racers (func_race_8002A0AC, spawnNodeSpawnById(1, ...) in competitor races): the
// participant record at 0x178, motion state at 0x17C and the rubber-band target at 0x180.
typedef struct RaceOpponentActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ RaceParticipant *participant;
    /* 0x17C */ struct VehicleMotion *motion;
    /* 0x180 */ RaceTarget *target;
} RaceOpponentActor;


extern u8 cc_number_of_players;

extern Actor *gCurrentActorPointer;

extern Actor *gLastSpawnedActor;

extern PlayerStruct *character_change_array;
Gfx *raceRacerRenderCallback(Gfx *gfx, Actor *actor);
void raceSpawnCompetitors(Actor *actor);
void raceInitCompetitorsAndManager(void);
void raceCompetitorMotionUpdate(void);


extern s16 D_global_asm_80750AC8;
f32 func_race_8002978C(void);
void func_race_80029F88(Actor *actor, RaceParticipant *racerState, f32 relSpeed, f32 leadDelta, f32 targetDist);
s32 func_race_8002A080(RaceParticipant *racerState, RaceParticipant *chased);



void func_race_8002A0AC(void) {
    RaceParticipant *participant;
    struct VehicleMotion *motion;
    RaceTarget *target;
    f32 leadDistance;
    f64 pad;
    RaceParticipant *managerData;
    Actor *manager;
    RaceParticipant *chased;
    u8 idx;
    s32 raceResult;
    s32 pathFrames;
    f32 rampSpeed;

    participant = ((RaceOpponentActor *)gCurrentActorPointer)->participant;
    motion = ((RaceOpponentActor *)gCurrentActorPointer)->motion;
    target = ((RaceOpponentActor *)gCurrentActorPointer)->target;
    leadDistance = 0.0f;
    initializeCharacterSpawnerActor();
    if (!(gCurrentActorPointer->flags & 0x10)) {
        manager = participant->actor;
        managerData = manager->customState;
        participant->steerGain = 1.0f;
        gCurrentActorPointer->flags &= ~0x20001;
        gCurrentActorPointer->drawDistance = 0x5DC;
        func_race_8002DE78(target, RACE_CURVE_BOOST, D_race_8002FC20, &D_race_8002FC50);
        participant->raceStatus = RACE_STATUS_INTRO;
        camRequestPathLength();
        pathFrames = playCutscene(gCurrentActorPointer, 1, 1) - 0x3C;
        managerData->phaseTimer = pathFrames;
        target->startCountdown = pathFrames;
        participant->throttle = 1.0f;
        D_global_asm_807FDC90->waypointIndex = D_global_asm_807FDC9C->pathCount - 5;
        idx = D_global_asm_807FDC98->path[D_global_asm_807FDC90->waypointIndex][0];
        gCurrentActorPointer->x = D_global_asm_807FDCA0->entries[idx].x;
        gCurrentActorPointer->y = D_global_asm_807FDCA0->entries[idx].y;
        gCurrentActorPointer->z = D_global_asm_807FDCA0->entries[idx].z;
        D_global_asm_80750AC8 = 0xA;
    }
    if (target->startCountdown != 0) {
        target->startCountdown--;
    }
    if (participant->raceStatus < 5) {
        leadDistance = func_race_8002978C();
        if (participant->raceStatus == RACE_STATUS_RACING) {
            func_race_8002E644(target);
        } else if (participant->raceStatus == RACE_STATUS_FINISH_CAMERA && target->finishCamStarted == 0) {
            target->finishCamStarted = 1;
            if (isFlagSet(0xA5, 0) == 0) {
                playCutscene(target->actor, 0, 1);
                currentActorClearFlag();
            } else {
                mapCheckAutoTransition();
            }
        }
        vehicleUpdateMotion(participant, motion, 0, 0);
    } else if (participant->raceStatus == RACE_STATUS_POST_RACE) {
        switch (participant->statusStep) { // NUMERIC: step index within the participant's current race status sequence (advanced by statusStep++ as each wait ends)
        case 0:
            if (isFlagSet(0xA5, 0) == 0) {
                setAction(0x55, 0, 0);
                gCurrentActorPointer->pitch = 0;
                gCurrentActorPointer->roll = 0;
                playActorAnimation(gCurrentActorPointer, 0x29A);
            }
            participant->statusStep++;
            break;
        case 1:
            if (currentActorTestClearFlag() != 0) {
                chased = target->participant;
                currentActorClearFlag();
                loadText(gCurrentActorPointer, 0x12, func_race_8002A080(participant, chased));
                participant->statusStep++;
            }
            break;
        case 2:
            if (!(gCurrentActorPointer->flags & 0x02000000)) {
                camResumePath();
                participant->statusStep++;
            }
            break;
        case 3:
            if (currentActorTestClearFlag() != 0) {
                RaceParticipant *rival = target->participant;

                raceResult = func_race_8002A080(participant, rival);
                currentActorClearFlag();
                if (raceResult == 0) {
                    csModelStateSetFirstByte(0x3B, 0xA);
                    setFlag(0xA5, 1, 0);
                } else {
                    hudSpawnTextScreen(TEXT_SCREEN_NO_REWARD);
                    participant->statusStep++;
                }
                participant->statusStep++;
            }
            break;
        case 4:
            if (currentActorTestClearFlag() != 0) {
                currentActorClearFlag();
                mapCheckAutoTransition();
                participant->statusStep++;
            }
            break;
        }
    }
    switch (gCurrentActorPointer->sub4->animId) {
    case 0x29E:
    case 0x2A2:
        rampSpeed = gCurrentActorPointer->speedXZ * 0.0025f;
        rampSpeed = rampSpeed < 0.1 ? 0.1 : rampSpeed;
        scriptSetActorRampTarget(gCurrentActorPointer, rampSpeed, 10.0f);
        break;
    case 0x2A0:
        if (gCurrentActorPointer->sub4->model->animId == 0x4A7) {
            func_race_80029F88(gCurrentActorPointer, participant, gCurrentActorPointer->speedXZ - target->actor->speedXZ, (leadDistance - D_race_8002FC20[2].x) * 40.0f, 23.0f);
            break;
        }
    default:
        if (gCurrentActorPointer->sub4->model->animId != 0x49B) {
            scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 10.0f);
        }
        break;
    }
    renderActor(gCurrentActorPointer, 0);
    currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->idleAnimFrame);
}

#endif
