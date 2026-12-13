// enemyAggroStateUpdate: C from the decomp_dk64 repo (its src/global/12E800_behaviour.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_enemyAggroStateUpdate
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
void behaviourUpdateContactAndState(s32 scriptId);


extern u8 cc_number_of_players;
u8 behaviourCheckTargetCollisionMode(u8 checkMode, u8 *outTarget);
void behaviourSetChaseState(u8 state, u8 speed, s32 scriptId);


typedef struct TwoComponentActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ s16 *secondComponent; // second component pointer
} TwoComponentActor;
#define CURRENT_TWO_COMPONENT_ACTOR ((TwoComponentActor *)gCurrentActorPointer)

void enemyAggroStateUpdate(s32 aggroDist, s32 returnScriptId, s32 chaseScriptId) {
    PlayerState *playerState;
    s32 dist;
    u8 pad0;
    u8 type;
    u8 hasTarget;
    s16 ang;
    u32 ret;
    s32 near;
    Actor *me;
    s16 *range;

    playerState = D_global_asm_807FDC94->customState;
    me = gCurrentActorPointer;
    dist = (SQ(me->x - D_global_asm_807FDC94->x) + SQ(me->y - D_global_asm_807FDC94->y) + SQ(me->z - D_global_asm_807FDC94->z));
    near = dist < aggroDist;
    if (near == 0) {
        near = (D_global_asm_807FDC98->flags & 4) != 0;
    }
    if (D_global_asm_807FDC90->targetYaw < me->moveYaw) {
        ang = me->moveYaw - D_global_asm_807FDC90->targetYaw;
    } else {
        ang = D_global_asm_807FDC90->targetYaw - me->moveYaw;
    }
    if ((zoneCanReachPoint(me, D_global_asm_807FDC94->x, D_global_asm_807FDC94->y, D_global_asm_807FDC94->z, D_global_asm_807FDCA0) != 0) && !(D_global_asm_807FDC98->flags & 0x2000) && !(playerState->stateFlags & 0x8000)) {
        D_global_asm_807FDC90->flags |= 0x400;
    } else {
        D_global_asm_807FDC90->flags &= 0xFBFF;
    }
    ret = behaviourCheckTargetCollisionMode(dist < 0x1388, &hasTarget);
    type = ret;
    if (ang != 0) {} // FAKE: class-2 dead use of ang reorders colouring (Q0589)
    switch (gCurrentActorPointer->state) {
        case ENEMY_WANDER:
        case ENEMY_PATROL_LOOP:
        case ENEMY_PATROL_PINGPONG:
            if (gCurrentActorPointer->sub4->animId == D_global_asm_807FDC98->animId0) {
                playActorAnimation(gCurrentActorPointer, D_global_asm_807FDC98->animId1);
            }
            if (D_global_asm_807FDC90->targetSpeed != D_global_asm_807FDC9C->targetSpeed) {
                actorSetTargetSpeed(gCurrentActorPointer, D_global_asm_807FDC9C->targetSpeed);
            }
        case ENEMY_LURK:
        case ENEMY_IDLE_ANIM:
        case ENEMY_WAYPOINT_PAUSE:
            if ((near & 0xFF) && (gCurrentActorPointer->flags & 0x100) && (hasTarget != 0) && (D_global_asm_807FDC90->flags & 0x400)) { // ORIG: target masks near (word slot 64(sp)) with andi t9,t4,0xff at 0x305c/0x3080 before this test; plain near drops all four andi (157 lines)
                if (D_global_asm_807FDC90->flags & 0x800) {
                    if (behaviourIsTargetWithinAngle(0x2710) != 0) {
                        actorSetBehaviourState(type, D_global_asm_807FDC9C->chaseSpeed, chaseScriptId);
                        return;
                    }
                }
                if (!(D_global_asm_807FDC90->flags & 0x800)) {
                    actorSetBehaviourState(type, D_global_asm_807FDC9C->chaseSpeed, chaseScriptId);
                    return;
                }
            }
            break;
        case ENEMY_APPROACH:
            range = CURRENT_TWO_COMPONENT_ACTOR->secondComponent;
            if (dist < *range) {
                actorSetBehaviourState(ENEMY_IN_RANGE, 0, returnScriptId);
                return;
            }
        case ENEMY_CHASE:
            if ((ret ^ 0) != D_global_asm_807FDC90->chaseState && (hasTarget == 0 || (s32)ret >= 7)) { // FAKE: the uxor makes ret an op, so the chaseState load is the first beq operand (beq t5,v0 at 0x3170); u32 ret + (s32) keeps the call result in v0 for the signed slti at 0x317c (Q1524)
                behaviourSetChaseState(type, D_global_asm_807FDC9C->chaseSpeed, chaseScriptId);
                return;
            }
            if (near & 0xFF) { // ORIG: andi t7,t4,0xff at 0x3168
                if (!(D_global_asm_807FDC90->flags & 0x400)) {
                    actorSetBehaviourState(ENEMY_SEARCH, (D_global_asm_807FDC9C->targetSpeed * 0.667), returnScriptId);
                    D_global_asm_807FDC90->searchTimer = 0x3C;
                    D_global_asm_807FDC90->targetX = D_global_asm_807FDC94->prevX;
                    D_global_asm_807FDC90->targetY = D_global_asm_807FDC94->prevY;
                    D_global_asm_807FDC90->targetZ = D_global_asm_807FDC94->prevZ;
                    return;
                }
                if (D_global_asm_807FDC90->targetSpeed < D_global_asm_807FDC9C->chaseSpeed) {
                    actorSetBehaviourState(type, D_global_asm_807FDC9C->chaseSpeed, chaseScriptId);
                    return;
                }
            } else {
                actorSetBehaviourState(D_global_asm_807FDC9C->actorState, D_global_asm_807FDC9C->targetSpeed, returnScriptId);
                return;
            }
            break;
        case ENEMY_CHARGE:
            if ((!(near & 0xFF) || !(D_global_asm_807FDC90->flags & 0x400)) && (gCurrentActorPointer->contactFlags & 1)) { // ORIG: andi t7,t4,0xff at 0x32d8
                actorSetBehaviourState(D_global_asm_807FDC9C->actorState, D_global_asm_807FDC9C->targetSpeed, returnScriptId);
                return;
            }
            break;
        case ENEMY_FLEE_TO_POINT:
            if ((SQ(gCurrentActorPointer->z - D_global_asm_807FDC90->targetZ) + SQ(gCurrentActorPointer->x - D_global_asm_807FDC90->targetX)) < 400.0f) {
                if (!(D_global_asm_807FDC90->flags & 0x80)) {
                    actorSetDefaultState(D_global_asm_807FDC98->animId1);
                } else {
                    behaviourSetChaseState(ENEMY_FLEE_TO_POINT, D_global_asm_807FDC9C->chaseSpeed, chaseScriptId);
                }
            }
        case ENEMY_FLEE:
            if (type != D_global_asm_807FDC90->chaseState) {
                behaviourSetChaseState(type, D_global_asm_807FDC9C->chaseSpeed, chaseScriptId);
            }
            if (near & 0xFF) { // ORIG: andi t7,t4,0xff at 0x33f4/0x341c
                if (!(D_global_asm_807FDC90->flags & 0x400)) {
                    actorSetBehaviourState(D_global_asm_807FDC9C->actorState, D_global_asm_807FDC9C->targetSpeed, returnScriptId);
                    return;
                }
            } else {
                actorSetBehaviourState(D_global_asm_807FDC9C->actorState, D_global_asm_807FDC9C->targetSpeed, returnScriptId);
                return;
            }
            break;
        case ENEMY_SEARCH:
            if (D_global_asm_807FDC90->flags & 0x400) {
                actorSetBehaviourState(type, D_global_asm_807FDC9C->chaseSpeed, chaseScriptId);
                return;
            }
            near = (D_global_asm_807FDC90->searchTimer-- == 0); // FAKE: reuses near (t4) for the 0x35 countdown flag: the extra def/use lifts near's adjsave to 0.615 (= type's), so it is coloured before type, t4 whole; its own local leaves near uncoloured, reloaded from 64(sp) at each test (185-221)
            if (near) {
                actorSetBehaviourState(D_global_asm_807FDC9C->actorState, D_global_asm_807FDC9C->targetSpeed, returnScriptId);
            }
            break;
    }
}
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
