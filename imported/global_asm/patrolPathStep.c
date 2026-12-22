// patrolPathStep: C from the decomp_dk64 repo (its src/global/12E800_behaviour.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_patrolPathStep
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


u8 patrolPathStep(u8 state, u8 flags) {
    u8 dir;
    u8 pad;
    u8 key;
    u8 type;
    s16 x;
    s16 y;
    s16 z;
    u8 moved;
    u8 next;
    u8 idx;
    u8 nextKey;
    s16 angle;
    s32 faceKey;

    dir = D_global_asm_807FDC90->waypointIndex & 0x80;
    idx = D_global_asm_807FDC90->waypointIndex & 0x7F;
    key = D_global_asm_807FDC98->path[idx][0];
    type = D_global_asm_807FDC98->path[idx][1];
    x = D_global_asm_807FDCA0->entries[key].x;
    y = D_global_asm_807FDCA0->entries[key].y;
    z = D_global_asm_807FDCA0->entries[key].z;
    moved = ((gCurrentActorPointer->x - x) * (gCurrentActorPointer->x - x)) + ((gCurrentActorPointer->z - z) * (gCurrentActorPointer->z - z)) <
            (D_global_asm_807FDCA0->entries[key].radius * D_global_asm_807FDCA0->entries[key].radius);
    if ((flags & 1) && gCurrentActorPointer->x == gCurrentActorPointer->prevX && gCurrentActorPointer->z == gCurrentActorPointer->prevZ) {
        D_global_asm_807FDC90->stuckFrames++;
        if (D_global_asm_807FDC90->stuckFrames++ > 0x10) {
            moved = 1;
            D_global_asm_807FDC90->stuckFrames = 0;
        }
    } else {
        D_global_asm_807FDC90->stuckFrames = 0;
    }
    switch (state) {
        case 0x49:
            next = (idx + 1 < D_global_asm_807FDC9C->pathCount) ? idx + 1 : 0;
            faceKey = D_global_asm_807FDC98->path[next][0];
            angle = mathAngleBetweenPoints2D(D_global_asm_807FDCA0->entries[faceKey].x, D_global_asm_807FDCA0->entries[faceKey].z, x, z);
            gCurrentActorPointer->moveYaw = angle;
            gCurrentActorPointer->yaw = angle;
        case 0x42:
        case 0x5B:
            D_global_asm_807FDC90->targetX = x;
            D_global_asm_807FDC90->targetY = y;
            D_global_asm_807FDC90->targetZ = z;
            break;
        case ENEMY_PATROL_LOOP:
        case ENEMY_SWOOP:
        case 0x60:
            if (moved) {
                if (type == WAYPOINT_JUMP) {
                    D_global_asm_807FDC90->waypointIndex = D_global_asm_807FDCA0->entries[key].height;
                } else if (idx + 1 < D_global_asm_807FDC9C->pathCount) {
                    D_global_asm_807FDC90->waypointIndex = idx + 1;
                } else {
                    D_global_asm_807FDC90->waypointIndex = 0;
                }
            } else {
                D_global_asm_807FDC90->targetX = x;
                D_global_asm_807FDC90->targetY = y;
                D_global_asm_807FDC90->targetZ = z;
            }
            break;
        case ENEMY_PATROL_PINGPONG:
            if (moved) {
                if (dir) {
                    if (idx > 0) {
                        idx--;
                    } else {
                        idx++;
                        dir = 0;
                    }
                } else if (idx < D_global_asm_807FDC9C->pathCount - 1) {
                    idx++;
                } else {
                    idx--;
                    dir = 0x80;
                }
                D_global_asm_807FDC90->waypointIndex = dir | idx;
            } else {
                D_global_asm_807FDC90->targetX = x;
                D_global_asm_807FDC90->targetY = y;
                D_global_asm_807FDC90->targetZ = z;
            }
            break;
    }
    idx = D_global_asm_807FDC90->waypointIndex & 0x7F;
    if (moved) {
        D_global_asm_807FDC90->flags |= 4;
        switch (type) {
            case WAYPOINT_TELEPORT:
                nextKey = D_global_asm_807FDC98->path[idx][0];
                angle = patrolGetTargetAngle();
                gCurrentActorPointer->moveYaw = angle;
                gCurrentActorPointer->yaw = angle;
                gCurrentActorPointer->x = D_global_asm_807FDCA0->entries[nextKey].x;
                gCurrentActorPointer->y = D_global_asm_807FDCA0->entries[nextKey].y;
                gCurrentActorPointer->z = D_global_asm_807FDCA0->entries[nextKey].z;
                break;
            case WAYPOINT_SWOOP:
                gCurrentActorPointer->state = ENEMY_SWOOP;
                gCurrentActorPointer->subState = 0;
                break;
            case WAYPOINT_PAUSE:
                gCurrentActorPointer->state = ENEMY_WAYPOINT_PAUSE;
                gCurrentActorPointer->subState = 0;
                D_global_asm_807FDC90->timer = D_global_asm_807FDCA0->entries[key].height;
                break;
            case WAYPOINT_SET_SPEED:
                actorSetTargetSpeed(gCurrentActorPointer, D_global_asm_807FDCA0->entries[key].height);
                break;
            case WAYPOINT_DESPAWN:
                gCurrentActorPointer->state = ENEMY_DESPAWN;
                moved = 0;
                break;
            case 8:
                gCurrentActorPointer->state = 0x13;
                gCurrentActorPointer->subState = 0;
                break;
            case WAYPOINT_KILL:
                if (gCurrentActorPointer->actorType == ACTOR_EXPLODING_CHASER) {
                    gCurrentActorPointer->state = ENEMY_DYING;
                    gCurrentActorPointer->subState = 0;
                }
                enemies_killed++;
                gCurrentActorPointer->state = ENEMY_DEAD;
                break;
        }
    } else {
        D_global_asm_807FDC90->flags &= 0xFFFB;
    }
    return moved;
}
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
