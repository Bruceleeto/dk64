// initializeCharacterSpawnerActor: C from the decomp_dk64 repo (its src/global/12E800_behaviour.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_initializeCharacterSpawnerActor
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/127B00_path_playback.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/166A0_random.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/AA960_pickup_drops.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/FCCD0_slot_queue.h"

enum WaypointPauseStep {
    PAUSE_STEP_START = 0,
    PAUSE_STEP_WAIT = 1
};


enum SquashStep {
    SQUASH_STEP_FLATTEN = 0,
    SQUASH_STEP_FADE = 1,
    SQUASH_STEP_GONE = 2
};


enum PerchStep {
    PERCH_STEP_FIND = 0,
    PERCH_STEP_FLY = 1,
    PERCH_STEP_REST = 2,
    PERCH_STEP_TAKE_OFF = 3,
    PERCH_STEP_END = 4
};


enum PatrolWaypointType {
    WAYPOINT_TELEPORT = 1,
    WAYPOINT_SWOOP = 2,
    WAYPOINT_KILL = 3,
    WAYPOINT_PAUSE = 4,
    WAYPOINT_SET_SPEED = 5,
    WAYPOINT_JUMP = 6,
    WAYPOINT_DESPAWN = 7
};


enum EnemyPathStep {
    PATH_STEP_START = 0,
    PATH_STEP_FOLLOW = 1
};


enum EmergeStep {
    EMERGE_STEP_SINK = 0,
    EMERGE_STEP_RISE = 1
};


extern Actor *gCurrentActorPointer;

extern Actor *gPlayerPointer;

extern PlayerStruct *character_change_array;


extern u8 is_cutscene_active;

extern s32 current_map;


void initializeCharacterSpawnerActor(void) {
    D_global_asm_807FDC90 = gCurrentActorPointer->customState;
    D_global_asm_807FDC94 = D_global_asm_807FDC90->targetActor;
    D_global_asm_807FDC98 = D_global_asm_807FDC90->node;
    D_global_asm_807FDC9C = D_global_asm_807FDC98;
    D_global_asm_807FDCA0 = D_global_asm_807FDC98->zone;
    D_global_asm_807FDC90->stepCount++;
    if (gCurrentActorPointer->flags & 0x20000000) {
        if (gCurrentActorPointer->state != ENEMY_DYING && gCurrentActorPointer->state != ENEMY_EMERGE) {
            if (D_global_asm_807FDC94->sub4->model->animId != D_global_asm_807FDC90->targetAnimId) {
                gCurrentActorPointer->flags &= ~0x20000000;
            }
        }
    }
    if (gCurrentActorPointer->collisionFlags & 2) {
        if ((is_cutscene_active == GAME_MODE_CAM_PATH && (D_global_asm_807FDC98->flags & 8)) || (D_global_asm_807FDC94 != NULL && D_global_asm_807FDC94->state == 0x42)) {
            if (gCurrentActorPointer->state >= 0x23 && gCurrentActorPointer->state < 0x36) {
                gCurrentActorPointer->collisionMode = 1;
                gCurrentActorPointer->state = ENEMY_DISENGAGE;
                gCurrentActorPointer->subState = 0;
            }
        }
        if (D_global_asm_807FBB70.heavyHitReceived) {
            if (gCurrentActorPointer->state != ENEMY_SQUASHED) {
                if (D_global_asm_807FDC98->flags & 0x800) {
                    D_global_asm_807FBB70.damaged = 1;
                } else {
                    actorGlobalStateClearEvents();
                    gCurrentActorPointer->callbackMask = 0;
                    gCurrentActorPointer->flags &= 0xFFFD7FFF;
                    gCurrentActorPointer->collisionMode = 1;
                    gCurrentActorPointer->state = ENEMY_SQUASHED;
                    gCurrentActorPointer->subState = 0;
                    playActorAnimation(gCurrentActorPointer, D_global_asm_807FDC98->animId2);
                    playSoundAtActorPosition(gCurrentActorPointer, 0x16, 0xFF, 0x7F, 0x14);
                    gCurrentActorPointer->speedY = -220.0f;
                }
            }
        }
        if ((D_global_asm_807FDC98->flags & 0x4000) && (gCurrentActorPointer->contactFlags & 4)) {
            if (gCurrentActorPointer->y + gCurrentActorPointer->eyeHeight < gCurrentActorPointer->waterY) {
                D_global_asm_807FBB70.damaged = 1;
            }
        }
        if (current_map == MAP_FUNGI_FOREST) {
            if (D_global_asm_807FDC94->collisionFlags & 1) {
                if ((((PlayerState *)D_global_asm_807FDC94->customState)->stateFlags ^ ((PlayerState *)D_global_asm_807FDC94->customState)->prevStateFlags) & 0x100000) {
                    sfxStopSlotSound(gCurrentActorPointer, 0);
                    gCurrentActorPointer->state = ENEMY_STAND;
                    gCurrentActorPointer->subState = 0;
                    D_global_asm_807FBB70.damaged = 1;
                }
            }
        }
    }
    if (gCurrentActorPointer->actorType != ACTOR_EXPLODING_CHASER && gCurrentActorPointer->state == ENEMY_DYING && gCurrentActorPointer->callbackMask != 0) {
        gCurrentActorPointer->callbackMask = 0;
    }
    collisionClearFlags();
}
void actorApplyGravity(void);
void actorTurnTowardTarget(u8 mode, f32 targetX, f32 targetZ, u16 flags);
void behaviourUpdateShadowAlpha(void);



extern EffectGridAsset D_global_asm_80720120;

extern u16 enemies_killed;
void behaviourCheckGroundImpactEffects(void);
void actorUpdateStationaryTimer(void);
void actorSetPitchVelocity(s16 state, f32 targetX, f32 targetZ, f32 speed, u16 flags);
void actorPitchEaseTowardPoint(s16 state, s16 pitchYOffset, f32 targetX, f32 targetY, f32 targetZ, u8 minDist, f32 easeRate, f32 speed, u16 flags);
void behaviourPickRandomTargetY(void);
u32 actorMoveWithinZone(u8 state, f32 centerX, f32 centerZ, u16 flags, f32 floorYOffset);
void actorSetTargetSpeed(Actor *actor, s32 speed);
void actorUpdateAnimSpeedFromSpeed(u16 flags);
void actorApproachTargetSpeed(u16 flags);
void actorSetBehaviourState(u8 state, s16 speed, s32 scriptId);
void actorAddPulsingLight(void);
void behaviourSetAnimIds(s16 anim0, s16 anim1, s16 anim2);


extern EffectGridAsset D_global_asm_8071FC58;
void behaviourUpdateContactAndState(s32 scriptId);


extern u8 cc_number_of_players;
u8 behaviourCheckTargetCollisionMode(u8 checkMode, u8 *outTarget);
void behaviourSetChaseState(u8 state, u8 speed, s32 scriptId);


typedef struct TwoComponentActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ s16 *secondComponent; // second component pointer
} TwoComponentActor;
#define CURRENT_TWO_COMPONENT_ACTOR ((TwoComponentActor *)gCurrentActorPointer)
void enemyAggroStateUpdate(s32 aggroDist, s32 returnScriptId, s32 chaseScriptId);
void patrolGetNextWaypointPos(s16 *outX, s16 *outY, s16 *outZ);
s32 patrolGetTargetAngle(void);
u8 patrolPathStep(u8 state, u8 flags);
void func_bonus_8002D7E8(s16);
void behaviourCalculateDamageForce(Actor *attacker, s32 scriptId);
void behaviourSetFloorAndState40(void);


extern EffectGridAsset D_global_asm_8071FB34;
void behaviourSpawnPuffParticle(void);
void sfxPlayAtFBD6CPosition(void);


extern EffectGridAsset gEffectSpriteDustPuff;
void behaviourSpawnDropParticle(void);


extern u8 cc_player_index;
void behaviourAddSlotQueueValueB(s32 value);
void behaviourFadeOutWithinZone(u8 step);
s32 actorIsTargetWithinAngleDeg(Actor *self, Actor *target, u16 maxDiff);
s32 behaviourIsTargetWithinAngle(u16 maxDiff);
void actorSetDefaultState(s32 scriptId);
void behaviourSpawnExplosionAndSound(s32 scriptId, u8 state, Actor *attacker);
void actorRollEaseZero(void);
u8 behaviourIsTargetWithinRadiusAndAngle(s32 radius, s16 maxAngle);
void actorTurnTowardActorYaw(u8 rate, Actor *target);
u8 actorIsTargetWithinDistance(u16 radius);
void actorGetNodePosOrPosition(Actor *actor, f32 *outX, f32 *outY, f32 *outZ);
#define E2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define E2_MIN(a, b) ((a) < (b) ? (a) : (b))
void actorAlignToMotion(f32 tiltScale);
u8 behaviourCheckRandomAnimTrigger(void);

#endif
