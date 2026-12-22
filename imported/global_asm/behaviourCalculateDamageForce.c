// behaviourCalculateDamageForce: C from the decomp_dk64 repo (its src/global/12E800_behaviour.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_behaviourCalculateDamageForce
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
void enemyAggroStateUpdate(s32 aggroDist, s32 returnScriptId, s32 chaseScriptId);
void patrolGetNextWaypointPos(s16 *outX, s16 *outY, s16 *outZ);
s32 patrolGetTargetAngle(void);
u8 patrolPathStep(u8 state, u8 flags);
void func_bonus_8002D7E8(s16);


void behaviourCalculateDamageForce(Actor *attacker, s32 scriptId) {
    f64 pad;
    f64 f;
    s32 mask;
    f64 raw;
    f32 rounded;
    f32 x;
    f32 cur;

    mask = 0xFFFF7FFF;
    if (attacker != NULL) {
        raw = (gCurrentActorPointer->health - 1) * -0.6;
        f = (2.0 < raw) ? 2.0 : raw;
        gCurrentActorPointer->moveYaw = (attacker->moveYaw + 0x800) & 0xFFF;
        if (attacker == D_global_asm_807FDC94) {
            if (mathAngleDistance(attacker->moveYaw, attacker->yaw) > 0x400) {
                gCurrentActorPointer->moveYaw += 0x800;
            }
        }
        actorSetBehaviourState(ENEMY_DYING, 0, scriptId);
        rounded = (f + 0.5);
        cur = attacker->speedXZ;
        x = 66.0f * rounded;
        gCurrentActorPointer->speedXZ = -(((x < attacker->speedXZ ? attacker->speedXZ : x) < 150.0f) ? (x < attacker->speedXZ ? attacker->speedXZ : x) : 150.0f);
        if (attacker->sub4 != NULL) {
            gCurrentActorPointer->speedXZ = gCurrentActorPointer->speedXZ * (attacker->sub4->scaleY / 0.15);
        }
    } else {
        actorSetBehaviourState(ENEMY_DYING, 0, scriptId);
        gCurrentActorPointer->speedXZ = -60.0f;
    }
    gCurrentActorPointer->callbackMask &= mask;
    gCurrentActorPointer->flags &= 0xFFFF7FFF;
    if (attacker == NULL || attacker == D_global_asm_807FDC94 || attacker->actorType == 0x2B) {
        behaviourSpawnPuffParticle();
    }
    enemies_killed++;
    if (current_map == MAP_RAMBI_BONUS) {
        func_bonus_8002D7E8(gCurrentActorPointer->actorType);
    }
}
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
