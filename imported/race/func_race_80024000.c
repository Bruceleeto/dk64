// func_race_80024000: C from the decomp_dk64 repo (its src/race/0_opponent_ai.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_race_80024000
#include "common.h"
#include "actor.h"
#include "text.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/166A0_random.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/ACDC0_pause_menu.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/E4090_player_input.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/race/0_opponent_ai.h"
#include "proto/race/7BD0_manager.h"
#include "proto/race/A960_route_gates.h"

enum RaceCoinRivalState {
    RACE_COIN_RIVAL_WAIT_INTRO = 0,
    RACE_COIN_RIVAL_WAIT_START = 1,
    RACE_COIN_RIVAL_RUN = 2,
    RACE_COIN_RIVAL_JUMP_WINDUP = 3,
    RACE_COIN_RIVAL_JUMP_LAUNCH = 4,
    RACE_COIN_RIVAL_JUMP_AIRBORNE = 5,
    RACE_COIN_RIVAL_SLIDE = 6,
    RACE_COIN_RIVAL_SLIDE_EXIT = 7,
    RACE_COIN_RIVAL_RESUME_RUN = 8,
    RACE_COIN_RIVAL_WON = 9,
    RACE_COIN_RIVAL_LOST = 10,
    RACE_COIN_RIVAL_KNOCKED = 20
};



typedef struct RaceRouteEvent { // per-route event row: applied when the racer reaches its waypoint (zone entry)
    s16 waypoint;
    f32 gravity;
    u8 action;
} RaceRouteEvent;



extern s32 current_map;

extern Actor *gCurrentActorPointer;

extern Actor *gCurrentPlayer;
extern RaceRouteEvent D_race_8002FB10[8];
extern RaceRouteEvent D_race_8002FB70[3];


void func_race_80024000(void) {
    f32 speedDelta;
    f32 turnDelta;
    f32 vx;
    f32 vz;
    f32 curSpeed;
    f32 oscSpeed;
    ZoneEntry *zone;
    f32 heightAdjust;
    u8 routeRowIdx;
    RaceRouteEvent *routeRows;
    f32 friction;
    f32 dist;
    f32 heading;
    s16 yawDiff;

    routeRowIdx = D_global_asm_807FDC90->routeRow;
    if (current_map == MAP_CRYSTAL_CAVES_RACE) {
        routeRows = D_race_8002FB10;
    } else {
        routeRows = D_race_8002FB70;
    }
    curSpeed = gCurrentActorPointer->speedXZ;
    oscSpeed = mathSinF(gCurrentActorPointer->floorSlopeFactor * 11.4) * 20.0f;
    zone = &D_global_asm_807FDCA0->entries[D_global_asm_807FDC90->waypointIndex];
    vx = gCurrentActorPointer->x - zone->x;
    vz = gCurrentActorPointer->z - zone->z;
    dist = sqrtf(vz * vz + vx * vx);
    zone = &D_global_asm_807FDCA0->entries[D_global_asm_807FDC90->waypointIndex];
    if (dist < zone->radius) {
        if ((zone->y < gCurrentActorPointer->y ? gCurrentActorPointer->y - zone->y : -(gCurrentActorPointer->y - zone->y)) < 80.0f && D_global_asm_807FDC90->waypointIndex < D_global_asm_807FDCA0->entryCount - 1) {
            if (routeRows[routeRowIdx].waypoint == D_global_asm_807FDC90->waypointIndex) {
                gCurrentActorPointer->accelY = routeRows[routeRowIdx].gravity;
                if (routeRows[routeRowIdx].action == 1) {
                    playActorAnimation(gCurrentActorPointer, 0x286);
                    gCurrentActorPointer->speedY = 200.0f;
                    gCurrentActorPointer->state += 1;
                }
                D_global_asm_807FDC90->routeRow += 1;
            }
            D_global_asm_807FDC90->waypointIndex++;
        }
    }
    zone = &D_global_asm_807FDCA0->entries[D_global_asm_807FDC90->waypointIndex];
    speedDelta = (zone->height - gCurrentActorPointer->speedXZ / 10.0f) * 0.8;
    heightAdjust = (gCurrentActorPointer->y - gCurrentPlayer->y) * 0.25;
    if (heightAdjust > 6.0f) {
        heightAdjust = 6.0f;
    }
    if (heightAdjust < -6.0f) {
        heightAdjust = -6.0f;
    }
    speedDelta += heightAdjust;
    yawDiff = mathAtan2(-vx, -vz) * 4096.0 / 6.2831854820251465;
    yawDiff -= gCurrentActorPointer->moveYaw;
    if (yawDiff >= 0x800) {
        yawDiff -= 4096.0;
    }
    if (yawDiff < -0x800) {
        yawDiff += 4096.0;
    }
    turnDelta = (gCurrentActorPointer->speedXZ * yawDiff) / 10000.0;
    vx = mathSinF(gCurrentActorPointer->moveYaw) * curSpeed; // FAKE: vx/vz (the waypoint offset) reused for the velocity; separate dx/dz offset locals grow .text by 0x50
    vz = mathCosF(gCurrentActorPointer->moveYaw) * curSpeed;
    if (gCurrentActorPointer->contactFlags & 1) {
        vx += mathSinF(gCurrentActorPointer->floorSlopeYaw) * oscSpeed;
        vz += mathCosF(gCurrentActorPointer->floorSlopeYaw) * oscSpeed;
    }
    vx += mathSinF(gCurrentActorPointer->moveYaw) * speedDelta;
    vz += mathCosF(gCurrentActorPointer->moveYaw) * speedDelta;
    vx += mathCosF(gCurrentActorPointer->moveYaw) * turnDelta;
    vz -= mathSinF(gCurrentActorPointer->moveYaw) * turnDelta;
    curSpeed = sqrtf(vx * vx + vz * vz);
    heading = mathAtan2(vx, vz);
    if (gCurrentActorPointer->accelY != -20.0f && gCurrentActorPointer->accelY != -360.0f) {
        gCurrentActorPointer->speedXZ = D_global_asm_807FDCA0->entries[D_global_asm_807FDC90->waypointIndex].height * 10.0;
    } else {
        gCurrentActorPointer->speedXZ = curSpeed;
    }
    gCurrentActorPointer->moveYaw = heading * 4096.0 / 6.2831854820251465;
    if (gCurrentActorPointer->contactFlags & 1) {
        friction = (gCurrentActorPointer->speedXZ * gCurrentActorPointer->speedXZ) / 15000.0;
        gCurrentActorPointer->speedXZ -= friction;
        if (gCurrentActorPointer->speedXZ < 0.0f) {
            gCurrentActorPointer->speedXZ = 0.0f;
        }
    }
}


typedef struct RaceCoinConfig { // component at Actor 0x17C of the coin-race opponent
    u8 pad0[4];
    RaceParticipant *rival;
    u8 pad8[0x18 - 0x8];
    s32 rewardFlag;
    s32 requiredCoins;
} RaceCoinConfig;


extern u16 gMinigameCoinCount;
int raceCheckCoinRequirement(RaceParticipant *controller, RaceCoinConfig *config);



typedef struct RaceCoinRacerActor {
    Actor base;
    RaceParticipant *participant;
    RaceCoinConfig *config;
} RaceCoinRacerActor;



extern Actor *gPlayerPointer;
extern s32 raceResultCamPathIds[5];
void raceOpponentBehaviourUpdate(void);

#endif
