// func_race_8002978C: C from the decomp_dk64 repo (its src/race/52B0_competitor_motion.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_race_8002978C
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
 // ORIG: this file declares it s16: the target keeps li t5,10 (0xf80, stored by sh at 0xfb8) apart from the idx * 10 sll/addu/sll at 0xf30-0xf3c, which the shared u16 extern in text.h merges into a multu

f32 func_race_8002978C(void) {
    s32 idx;
    RaceParticipant *participant;
    RaceTarget *target;
    Actor *manager;
    RaceParticipant *managerData;
    RaceRoute *route;
    s32 pad[2];
    f32 leadDistance;
    f32 targetSpeed;
    f32 dx;
    f32 dz;
    f32 distToWaypoint;
    f32 approachWidth;
    u8 onGround;
    u8 prevCurveMode;
    u8 prevSubPhase;
    f32 pastRadius;
    f32 approachRadius;
    f32 approachFrac;
    s16 ang;

    participant = ((RaceOpponentActor *)gCurrentActorPointer)->participant;
    target = ((RaceOpponentActor *)gCurrentActorPointer)->target;
    manager = participant->actor;
    managerData = manager->customState;
    route = func_race_8002E960(managerData->route);
    leadDistance = func_race_8002F784(route, participant, target->participant);
    targetSpeed = 0.0f;
    onGround = gCurrentActorPointer->contactFlags & 1;
    prevSubPhase = participant->statusStep;
    idx = D_global_asm_807FDC98->path[D_global_asm_807FDC90->waypointIndex][0];
    dx = D_global_asm_807FDCA0->entries[idx].x - gCurrentActorPointer->x;
    dz = D_global_asm_807FDCA0->entries[idx].z - gCurrentActorPointer->z;
    distToWaypoint = sqrtf(dx * dx + dz * dz);
    if (distToWaypoint < D_global_asm_807FDCA0->entries[idx].radius) {
        D_global_asm_807FDC90->waypointIndex++;
        D_global_asm_807FDC90->waypointIndex %= D_global_asm_807FDC9C->pathCount;
        target->chaseEnabled = (D_global_asm_807FDCA0->entries[idx].height == RACE_OPP_WAYPOINT_CHASE) && (target->curveMode != RACE_CURVE_FINAL_STRETCH);
        switch (D_global_asm_807FDCA0->entries[idx].height) {
            case RACE_OPP_WAYPOINT_LEAD_SPRINT:
                if (leadDistance < 0.0f) {
                    playActorAnimation(gCurrentActorPointer, 0x29E);
                    if (target->curveMode >= 2) {
                        func_race_8002DE78(target, RACE_CURVE_NORMAL, D_race_8002FC20, &D_race_8002FC50);
                    }
                    participant->statusStep = 1;
                }
                break;
            case RACE_OPP_WAYPOINT_LEAP:
                playActorAnimation(gCurrentActorPointer, 0x2A1);
                break;
        }
    }
    ang = mathAngleDiscrete(D_global_asm_807FDCA0->entries[idx].x, D_global_asm_807FDCA0->entries[idx].z, gCurrentActorPointer->x, gCurrentActorPointer->z, distToWaypoint);
    ang = mathAngleSignedDistance(ang, participant->heading);
    approachRadius = D_global_asm_807FDCA0->entries[idx].radius * 1.2;
    if (distToWaypoint < approachRadius) {
        pastRadius = distToWaypoint - D_global_asm_807FDCA0->entries[idx].radius;
        approachWidth = approachRadius - D_global_asm_807FDCA0->entries[idx].radius;
        approachFrac = pastRadius / approachWidth;
        ang = ang * (1.0 + (1.0f - approachFrac) * 1.5 * (2.0f * participant->throttle));
    }
    participant->steer += (ang * 0.0033333334f - participant->steer) * 0.5f;
    if (participant->raceStatus < 2 || participant->raceStatus >= 5) {
        return leadDistance;
    }
    if (target->curveMode != RACE_CURVE_FINAL_STRETCH && func_race_8002F90C(route, participant, managerData) > 0.75) {
        func_race_8002DE78(target, RACE_CURVE_FINAL_STRETCH, D_race_8002FC20, &D_race_8002FC50);
    }
    switch (target->curveMode) {
        case RACE_CURVE_FINAL_STRETCH:
        case RACE_CURVE_NORMAL:
            switch (participant->statusStep) { // NUMERIC: step index within the participant's current race status sequence (advanced by statusStep++ as each wait ends)
                case 0:
                    if (gCurrentActorPointer->sub4->animId == 0x29E && target->chaseEnabled != 0 && D_race_8002FC20[1].x < leadDistance && leadDistance < D_race_8002FC20[2].x && (randomLcgNext() & 0xFF) < 0xF) {
                        playActorAnimation(gCurrentActorPointer, 0x29F);
                    }
                    break;
                case 1:
                    targetSpeed = D_race_8002FC50.z;
                    gCurrentActorPointer->accelY = -50.0f;
                    break;
                case 2:
                    gCurrentActorPointer->speedY = 500.0f;
                    participant->statusStep++;
                    break;
                case 4:
                    if (onGround) {
                        playActorAnimation(gCurrentActorPointer, 0x2A2);
                        participant->statusStep++;
                        gCurrentActorPointer->accelY = -30.0f;
                    }
                    break;
                case 5:
                    if (gCurrentActorPointer->y <= gCurrentActorPointer->waterY) {
                        playActorAnimation(gCurrentActorPointer, 0x29D);
                        participant->statusStep = 0;
                        target->chaseEnabled = target->curveMode != RACE_CURVE_FINAL_STRETCH;
                    }
                    break;
            }
            break;
        case RACE_CURVE_CHASE_PACE:
            ang = 0;
            switch (participant->statusStep) { // NUMERIC: step index within the participant's current race status sequence (advanced by statusStep++ as each wait ends)
                case 1:
                    participant->statusStep++;
                    break;
                case 2:
                    ang = mathAngleBetweenPoints2D(gCurrentActorPointer->x, gCurrentActorPointer->z, target->actor->x, target->actor->z) - participant->heading;
                    ang &= 0xFFF;
                    break;
                case 4:
                    func_race_8002DE78(target, RACE_CURVE_BOOST, D_race_8002FC20, &D_race_8002FC50);
                    participant->yawOffset = 0;
                    break;
            }
            participant->yawOffset = mathAngleEaseToward(participant->yawOffset, ang, 5.0f);
            break;
    }
    if (targetSpeed == 0.0f) {
        prevCurveMode = target->curveMode;
        targetSpeed = func_race_8002DF38(target, leadDistance, D_race_8002FC20, &D_race_8002FC50);
        if (prevCurveMode == RACE_CURVE_CHASE && target->curveMode == RACE_CURVE_CHASE_NEAR) {
            playActorAnimation(gCurrentActorPointer, 0x2A0);
        }
        if (prevCurveMode == RACE_CURVE_CHASE_NEAR && target->curveMode == RACE_CURVE_CHASE_PACE) {
            participant->statusStep = prevSubPhase;
        }
    }
    if (onGround != 0) {
        targetSpeed *= 0.9;
        participant->brake = 0.1f;
        gCurrentActorPointer->speedXZ = (gCurrentActorPointer->speedXZ < 350.0f) ? gCurrentActorPointer->speedXZ : 350.0f;
    } else {
        participant->brake = 0.0f;
    }
    participant->throttle = targetSpeed;
    return leadDistance;
}
void func_race_80029F88(Actor *actor, RaceParticipant *racerState, f32 relSpeed, f32 leadDelta, f32 targetDist);
s32 func_race_8002A080(RaceParticipant *racerState, RaceParticipant *chased);
void func_race_8002A0AC(void);

#endif
