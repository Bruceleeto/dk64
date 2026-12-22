// func_race_8002B180: C from the decomp_dk64 repo (its src/race/6650_participant_motion.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_race_8002B180
#include "common.h"
#include "actor.h"
#include "race.h"
#include "sched.h"
#include "text.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/166A0_random.h"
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
#include "proto/global/ACDC0_pause_menu.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/race/1770_path_follow.h"
#include "proto/race/36B0_racer_ai.h"
#include "proto/race/6650_participant_motion.h"
#include "proto/race/7BD0_manager.h"
#include "proto/race/A960_route_gates.h"

extern u8 cc_number_of_players;

extern Actor *gLastSpawnedActor;

extern Actor *gCurrentActorPointer;

extern PlayerStruct *character_change_array;
extern RaceCurvePoint D_race_8002FC70[6];
extern RaceVec3f D_race_8002FCA0;
void actorSpawnNodeEffectFacingCamera(s32, u8);
void actorInitFromSpawnPoint(void *, void *);
void raceInitParticipants(Actor *manager);
void raceUpdateRacerMotion(RaceParticipant *racerState);
Gfx *raceParticleRenderCallback(Gfx *glist, Actor *actor);
void raceParticipantMotionUpdate(void);


void func_race_8002B180(RaceParticipant *racerState, RaceTarget *target) {
    f32 steerAngle;
    f32 zoneWidth;
    f32 angle;
    f32 distToWaypoint;
    f32 waypointThreshold;
    f32 dx;
    f32 dz;
    f32 targetThrottle;
    f32 zoneDist;
    RaceParticipant *managerData;
    RaceRoute *route;
    f32 gapToTarget;
    ZoneEntry *waypoint;
    u8 idx;
    Actor *manager;

    manager = racerState->actor;
    managerData = manager->customState;
    route = func_race_8002E960(managerData->route);
    gapToTarget = func_race_8002F784(route, racerState, target->participant);
    idx = D_global_asm_807FDC98->path[D_global_asm_807FDC90->waypointIndex][0];
    waypoint = &D_global_asm_807FDCA0->entries[idx];
    dx = waypoint->x - gCurrentActorPointer->x;
    dz = waypoint->z - gCurrentActorPointer->z;
    distToWaypoint = sqrtf((dx * dx) + (dz * dz));
    if (distToWaypoint < D_global_asm_807FDCA0->entries[idx].radius) {
        D_global_asm_807FDC90->waypointIndex++;
        D_global_asm_807FDC90->waypointIndex %= D_global_asm_807FDC9C->pathCount;
    }
    angle = mathAngleDiscrete(D_global_asm_807FDCA0->entries[idx].x, D_global_asm_807FDCA0->entries[idx].z, gCurrentActorPointer->x, gCurrentActorPointer->z, distToWaypoint);
    angle = mathAngleSignedDistance(angle, gCurrentActorPointer->yaw);
    steerAngle = angle;
    waypointThreshold = D_global_asm_807FDCA0->entries[idx].radius * 1.2f;
    if (distToWaypoint < waypointThreshold) {
        zoneDist = distToWaypoint - D_global_asm_807FDCA0->entries[idx].radius;
        zoneWidth = waypointThreshold - D_global_asm_807FDCA0->entries[idx].radius;
        steerAngle = angle * (1.0 + ((1.0f - (zoneDist / zoneWidth)) * 1.5 * (2.0f * racerState->throttle)));
    }
    racerState->steer += ((steerAngle * 0.0033333334f) - racerState->steer) * 0.5f;
    if (racerState->raceStatus >= 2 && racerState->raceStatus < 5) {
        if (target->curveMode != RACE_CURVE_FINAL_STRETCH && func_race_8002F90C(route, racerState, managerData) > 0.75) {
            func_race_8002DE78(target, RACE_CURVE_FINAL_STRETCH, D_race_8002FC70, &D_race_8002FCA0);
        }
        targetThrottle = func_race_8002E1C8(target, gapToTarget, D_race_8002FC70, &D_race_8002FCA0);
        gCurrentActorPointer->speedXZ = (gCurrentActorPointer->speedXZ < 650.0f) ? gCurrentActorPointer->speedXZ : 650.0f;
        racerState->throttle = targetThrottle;
    }
}
void raceUpdateCountdownState(RaceParticipant *racerState);
void racePlayIntroCameraCutscene(RaceParticipant *racerState, RaceTarget *target);
extern s32 raceRivalResultTextIds[5];
s32 raceGetFinishCameraId(RaceParticipant *racerState, RaceParticipant *chased);
void raceFinishCameraCutscene(RaceParticipant *racerState, RaceParticipant *chased);
void raceHandlePostRaceFinished(RaceParticipant *racerState, RaceParticipant *chased);
void raceOpponentRacerMotionUpdate(void);

#endif
