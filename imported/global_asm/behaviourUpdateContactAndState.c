// behaviourUpdateContactAndState: C from the decomp_dk64 repo (its src/global/12E800_behaviour.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_behaviourUpdateContactAndState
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
void initializeCharacterSpawnerActor(void);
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


void behaviourUpdateContactAndState(s32 scriptId) {
    actorUpdatePrevContactFlags(gCurrentActorPointer);
    switch (gCurrentActorPointer->state) {
        case ENEMY_WANDER_RANDOM_SPEED:
            D_global_asm_807FDC98->flags |= 0x2040;
            D_global_asm_807FDC98->flags &= 0xFFF7;
            D_global_asm_807FDC90->wanderTimer = 0x64;
            gCurrentActorPointer->state = ENEMY_WANDER;
            gCurrentActorPointer->subState = 0;
            gCurrentActorPointer->speedXZ = (rand() >> 15) % 50 + 60;
            break;
        case ENEMY_FOLLOW_PATH:
            switch (gCurrentActorPointer->subState) {
                case PATH_STEP_START:
                    gCurrentActorPointer->pathHandle = pathPlaybackStart(gCurrentActorPointer, D_global_asm_807FDC9C->yaw, 0, 0.0f, 0.0f, 0.0f, 0);
                    pathPlaybackSetSpeed(gCurrentActorPointer->pathHandle, D_global_asm_807FDC9C->targetSpeed * 0.1);
                    pathPlaybackSetLooping(gCurrentActorPointer->pathHandle, 1);
                    pathPlaybackSetLoopLimit(gCurrentActorPointer->pathHandle, -1);
                    pathPlaybackSetActive(gCurrentActorPointer->pathHandle, 1);
                    gCurrentActorPointer->subState++;
                case PATH_STEP_FOLLOW:
                    pathPlaybackAdvance(gCurrentActorPointer->pathHandle);
                    pathPlaybackGetPosition(gCurrentActorPointer->pathHandle, &gCurrentActorPointer->x, &gCurrentActorPointer->y, &gCurrentActorPointer->z);
                    if (D_global_asm_807FDC98->animSpeedScale != 0.0f) {
                        gCurrentActorPointer->speedXZ = sqrtf((gCurrentActorPointer->x - gCurrentActorPointer->prevX) * (gCurrentActorPointer->x - gCurrentActorPointer->prevX) + (gCurrentActorPointer->y - gCurrentActorPointer->prevY) * (gCurrentActorPointer->y - gCurrentActorPointer->prevY) + (gCurrentActorPointer->z - gCurrentActorPointer->prevZ) * (gCurrentActorPointer->z - gCurrentActorPointer->prevZ)) * 40.0f;
                        actorUpdateAnimSpeedFromSpeed(0);
                        actorAlignToMotion(6.0f);
                    } else {
                        actorAlignToMotion(0.0f);
                    }
                    break;
            }
            break;
        case ENEMY_PERCH:
            switch (gCurrentActorPointer->subState) {
                case PERCH_STEP_FIND:
                    if (zoneFindBestReachablePoint(2, gCurrentActorPointer, D_global_asm_807FDCA0, &D_global_asm_807FDC90->targetX, &D_global_asm_807FDC90->targetY, &D_global_asm_807FDC90->targetZ) == 0) {
                        gCurrentActorPointer->state = D_global_asm_807FDC9C->actorState;
                        gCurrentActorPointer->subState = 0;
                        break;
                    }
                    gCurrentActorPointer->subState = PERCH_STEP_FLY;
                case PERCH_STEP_FLY:
                    actorPitchEaseTowardPoint(ENEMY_PATROL_LOOP, 0, D_global_asm_807FDC90->targetX, D_global_asm_807FDC90->targetY, D_global_asm_807FDC90->targetZ, 0x1E, 3.3f, 100.0f, 0x2240);
                    if ((gCurrentActorPointer->z - D_global_asm_807FDC90->targetZ) * (gCurrentActorPointer->z - D_global_asm_807FDC90->targetZ) + ((gCurrentActorPointer->x - D_global_asm_807FDC90->targetX) * (gCurrentActorPointer->x - D_global_asm_807FDC90->targetX) + (gCurrentActorPointer->y - D_global_asm_807FDC90->targetY) * (gCurrentActorPointer->y - D_global_asm_807FDC90->targetY)) < 225.0f) {
                        playActorAnimation(gCurrentActorPointer, D_global_asm_807FDC98->animId0);
                        gCurrentActorPointer->subState = PERCH_STEP_REST;
                    }
                    break;
                case PERCH_STEP_REST:
                    if ((rand() >> 15) % 1000 >= 996) {
                        playActorAnimation(gCurrentActorPointer, D_global_asm_807FDC98->animId2);
                        gCurrentActorPointer->subState = PERCH_STEP_TAKE_OFF;
                    }
                    break;
                case PERCH_STEP_END:
                    actorSetDefaultState(D_global_asm_807FDC98->animId1);
                    break;
            }
            break;
        case ENEMY_SQUASHED:
            scriptSetActorRampTarget(gCurrentActorPointer, 0.0f, 0.0f);
            switch (gCurrentActorPointer->subState) {
                case SQUASH_STEP_FLATTEN:
                    actorMoveWithinZone(ENEMY_STAND, 0.0f, 0.0f, 0x202, 0.0f);
                    gCurrentActorPointer->sub4->scaleY *= 0.7;
                    gCurrentActorPointer->sub4->scaleX *= 1.07;
                    gCurrentActorPointer->sub4->scaleZ *= 1.07;
                    if (gCurrentActorPointer->sub4->scaleY < 0.01) {
                        gCurrentActorPointer->subState = SQUASH_STEP_FADE;
                    }
                    break;
                case SQUASH_STEP_FADE:
                    behaviourFadeOutWithinZone(0xA);
                    break;
                case SQUASH_STEP_GONE:
                    gCurrentActorPointer->state = ENEMY_DEAD;
                    enemies_killed++;
                    break;
            }
            break;
        case ENEMY_STAND:
            actorMoveWithinZone(ENEMY_STAND, 0.0f, 0.0f, 0x202, 0.0f);
            if (gCurrentActorPointer->subState == 0) {
                actorSetTargetSpeed(gCurrentActorPointer, 0);
                playActorAnimation(gCurrentActorPointer, D_global_asm_807FDC98->animId0);
                gCurrentActorPointer->subState = 1;
            }
            actorTrackBoneTowardTarget(HEAD_TRACK_PLAYER);
            break;
        case ENEMY_WAYPOINT_PAUSE:
            actorMoveWithinZone(ENEMY_STAND, 0.0f, 0.0f, 0x202, 0.0f);
            if (D_global_asm_807FDC90->timer % 15 == 0) {
                D_global_asm_807FDC90->wanderAngle = (rand() >> 15) % 180;
            }
            actorTrackBoneTowardTarget(HEAD_TRACK_LOOK_AROUND);
            switch (gCurrentActorPointer->subState) {
                case PAUSE_STEP_START:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    playActorAnimation(gCurrentActorPointer, D_global_asm_807FDC98->animId0);
                    gCurrentActorPointer->subState = PAUSE_STEP_WAIT;
                    break;
                case PAUSE_STEP_WAIT:
                    if (D_global_asm_807FDC90->timer != 0) {
                        D_global_asm_807FDC90->timer--;
                    } else {
                        actorSetDefaultState(D_global_asm_807FDC98->animId1);
                    }
                    break;
            }
            break;
        case ENEMY_LEAP_IN:
            if ((gCurrentActorPointer->contactFlags & 1) || gCurrentActorPointer->hasArcBounds != 0) {
                actorSetTargetSpeed(gCurrentActorPointer, D_global_asm_807FDC9C->chaseSpeed);
                gCurrentActorPointer->speedXZ = D_global_asm_807FDC90->targetSpeed;
                D_global_asm_807FDC90->flags &= 0xFFFD;
                gCurrentActorPointer->state = ENEMY_CHASE;
                gCurrentActorPointer->subState = 0;
                playActorAnimation(gCurrentActorPointer, D_global_asm_807FDC98->animId2);
            } else {
                gCurrentActorPointer->yaw += gCurrentActorPointer->speedXZ * 2;
                actorMoveWithinZone(ENEMY_LEAP_IN, 0.0f, 0.0f, (D_global_asm_807FDC90->flags & 2) ? 0x1020 : 0x20, 0.0f);
            }
            break;
        case ENEMY_DISENGAGE:
            if (gCurrentActorPointer->subState == 0) {
                if (D_global_asm_807FBB70.damaged == 0) {
                    scriptSetActorRampTarget(gCurrentActorPointer, 0.0f, 8.0f);
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                }
                gCurrentActorPointer->subState++;
            } else if (is_cutscene_active == GAME_MODE_PLAY && D_global_asm_807FDC94->state != 0x42) {
                gCurrentActorPointer->interactionType = 1;
                gCurrentActorPointer->collisionMode = 0x24;
                gCurrentActorPointer->state = D_global_asm_807FDC9C->actorState;
                gCurrentActorPointer->subState = 0;
                playActorAnimation(gCurrentActorPointer, D_global_asm_807FDC98->animId1);
                scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 0.0f);
                actorSetTargetSpeed(gCurrentActorPointer, D_global_asm_807FDC9C->targetSpeed);
            }
            break;
        case ENEMY_SPIN_RISE:
            if (gCurrentActorPointer->subState == 0) {
                gCurrentActorPointer->subState++;
            } else {
                gCurrentActorPointer->yaw += 0x64;
                if (object_timer & 1) {
                    gCurrentActorPointer->y += 1.0f;
                }
                if (gPlayerPointer->state != 0x67) {
                    actorQueueDelayedCallback(gCurrentActorPointer, 0, ACTOR_CB_DAMAGE_REACTION, 0, 0, 0, 1);
                }
            }
            break;
        case ENEMY_EMERGE:
            switch (gCurrentActorPointer->subState) {
                case EMERGE_STEP_SINK:
                    gCurrentActorPointer->flags &= ~0x28000;
                    gCurrentActorPointer->callbackMask &= ~0x8000;
                    gCurrentActorPointer->alpha = 0;
                    D_global_asm_807FDC90->emergeTimer = 0x5A;
                    D_global_asm_807FDC90->emergeDepth = gCurrentActorPointer->sub4->scaleY * gCurrentActorPointer->collision->scaledRadius;
                    gCurrentActorPointer->y -= D_global_asm_807FDC90->emergeDepth;
                    gCurrentActorPointer->soundTimer = 0;
                    gCurrentActorPointer->subState++;
                    break;
                case EMERGE_STEP_RISE:
                    effectSetCallback(effectSinkBySpeedUpdate);
                    effectSetDepth(1);
                    effectSetSpeed(-40 - (rand() >> 15) % 10000 % 120);
                    drawSpriteAtPosition(&D_global_asm_8071FC58, 0.5f, (rand() >> 15) % 20 + D_global_asm_807FDC9C->x - 10, D_global_asm_807FDC9C->y, (rand() >> 15) % 20 + D_global_asm_807FDC9C->z - 10);
                    if (D_global_asm_807FDC90->emergeTimer != 0) {
                        f32 t;

                        D_global_asm_807FDC90->emergeTimer--;
                        t = D_global_asm_807FDC90->emergeTimer / 90.0f;
                        gCurrentActorPointer->y = D_global_asm_807FDC9C->y + (D_global_asm_807FDC9C->y - D_global_asm_807FDC90->emergeDepth - D_global_asm_807FDC9C->y) * t;
                        if (gCurrentActorPointer->soundSlots[0] == -1) {
                            gCurrentActorPointer->soundSlots[0] = sfxSlotAllocateActor(gCurrentActorPointer, 0x131, 0, 0, 0xFF, 1.0f, 0);
                        }
                        gCurrentActorPointer->soundVolume = D_global_asm_807FDC9C->y - gCurrentActorPointer->y;
                        gCurrentActorPointer->soundTimer++;
                        gCurrentActorPointer->yaw += (D_global_asm_807FDC9C->y - gCurrentActorPointer->y) * 60.0f;
                        gCurrentActorPointer->alpha = -255.0f * t + 255.0f;
                    } else {
                        sfxStopSlotSound(gCurrentActorPointer, 0);
                        gCurrentActorPointer->state = D_global_asm_807FDC9C->actorState;
                        gCurrentActorPointer->subState = 0;
                        gCurrentActorPointer->flags |= 0x28000;
                        gCurrentActorPointer->callbackMask |= 0x8000;
                        gCurrentActorPointer->alpha = 0xFF;
                        gCurrentActorPointer->y = D_global_asm_807FDC9C->y;
                    }
                    break;
            }
            break;
        case ENEMY_HOLD_ENTER:
            actorSetBehaviourState(ENEMY_HOLD, 0, scriptId);
            break;
        case ENEMY_WANDER_RESUME:
            actorSetBehaviourState(ENEMY_WANDER, D_global_asm_807FDC9C->targetSpeed, scriptId);
            break;
        case ENEMY_HOLD:
            actorTrackBoneTowardTarget(HEAD_TRACK_PLAYER);
            break;
    }
}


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
