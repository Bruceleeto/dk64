// behaviourProjectileEnemyUpdate: C from the decomp_dk64 repo (its src/global/B2CE0_enemy_attack.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_behaviourProjectileEnemyUpdate
#include "common.h"
#include "actor.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17800_matrix_rotation.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/AA960_pickup_drops.h"
#include "proto/global/B1F60_enemy_patrol.h"
#include "proto/global/B2CE0_enemy_attack.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"

enum ExplosiveAwareState {
    EXPLOSIVE_AWARE_REACT = 40
};


enum KnockbackHopStep {
    HOP_STEP_SLIDE = 0,
    HOP_STEP_LAUNCH = 1,
    HOP_STEP_AIRBORNE = 2,
    HOP_STEP_RECOVER = 3
};


enum AmbushChaseStep {
    AMBUSH_STEP_START = 0,
    AMBUSH_STEP_CHASE = 1,
    AMBUSH_STEP_IDLE_ANIM = 2
};


// Second component (Actor+0x178) of the actor kind run by behaviourProjectileEnemyUpdate (set once at init).
typedef struct PatrolState {
    /* 0x00 */ s16 nearDistSq; // enemyAggroStateUpdate (12E800) leaves state 0x34 for 0x24 once the squared target distance is below it
    /* 0x02 */ u8 unk2;
} PatrolState;


typedef struct PatrolActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ PatrolState *patrol;
} PatrolActor;


extern Actor *gCurrentActorPointer;

extern Actor *gLastSpawnedActor;


extern EffectGridAsset D_global_asm_8071FBC8;
void behaviourTumbleDebrisUpdate(void);
void actorSpawnChildAtNode(s32 actorType, s16 angleOffset, s16 nodeIndex, s16 yawSpeed);
void behaviourSearchlightScan(f32 distOffset, f32 radius);


extern s32 current_map;
void behaviourMeleePatrolEnemyUpdate(void);
void behaviourTryStartShot(void);


void behaviourProjectileEnemyUpdate(void) {
    PatrolState *patrolState;
    f32 scaleFactor;

    patrolState = ((PatrolActor *)gCurrentActorPointer)->patrol;
    scaleFactor = gCurrentActorPointer->sub4->scaleY / 0.15;
    initializeCharacterSpawnerActor();
    if (!(gCurrentActorPointer->flags & 0x10)) {
        patrolState->nearDistSq = 0x2710;
        patrolState->unk2 = 0x20;
        behaviourSetAnimIds(0x2AD, 0x2AB, 0x2AC);
        actorAllocBoneRotations(2, 1);
    }
    if (gCurrentActorPointer->state != ENEMY_KNOCKBACK_HOP || D_global_asm_807FBB70.damaged != 0) {
        if ((D_global_asm_807FBB70.bossFightPhase == 9 || D_global_asm_807FBB70.damaged != 0) && gCurrentActorPointer->state != ENEMY_DYING) {
            behaviourCalculateDamageForce(D_global_asm_807FBB70.targetActor, 0x2AE);
            D_global_asm_807FDC90->timer = 0x1C2;
        } else if (D_global_asm_807FBB70.bossFightPhase == 4) {
            behaviourSpawnExplosionAndSound(0x2B2, ENEMY_KNOCKBACK, D_global_asm_807FBB70.targetActor);
            gCurrentActorPointer->speedXZ = 0.0f;
        } else if (D_global_asm_807FBB70.bossFightPhase == 5) {
            behaviourSpawnExplosionAndSound(0x2B1, ENEMY_KNOCKBACK, D_global_asm_807FBB70.targetActor);
            gCurrentActorPointer->speedXZ = 0.0f;
        }
    }
    switch (gCurrentActorPointer->state) {
        case ENEMY_KNOCKBACK:
            if (gCurrentActorPointer->subState != 0 || gCurrentActorPointer->sub4->model->speed == 0.0f) {
                actorSetDefaultState(0x2AB);
            }
            actorMoveWithinZone(ENEMY_STAND, 0.0f, 0.0f, 0x4200, 0.0f);
            break;
        case ENEMY_IDLE_ANIM:
            actorTrackBoneTowardTarget(HEAD_TRACK_FORWARD);
            switch (gCurrentActorPointer->subState) {
                case IDLE_STEP_START:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    playActorAnimation(gCurrentActorPointer, 0x2B0);
                    gCurrentActorPointer->subState = IDLE_STEP_SLOW;
                    /* fallthrough */
                case IDLE_STEP_SLOW:
                    actorMoveWithinZone(ENEMY_IDLE_ANIM, D_global_asm_807FDC94->x, D_global_asm_807FDC94->z, 0x200, 0.0f);
                    if (gCurrentActorPointer->speedXZ < 1.0f) {
                        gCurrentActorPointer->subState++;
                    }
                    break;
                case IDLE_STEP_WAIT:
                    behaviourTryStartShot();
                    behaviourUpdateShadowAlpha();
                    if ((rand() >> 15) % 1000 >= 991 && gCurrentActorPointer->sub4->model->animId != 0x4C4) {
                        actorSetDefaultState(0x2AB);
                    }
            }
            break;
        case ENEMY_ATTACK:
            switch (gCurrentActorPointer->subState) {
                case ACTION_STEP_START:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    gCurrentActorPointer->speedXZ = 0.0f;
                    playActorAnimation(gCurrentActorPointer, 0x2B4);
                    gCurrentActorPointer->subState = ACTION_STEP_WINDUP;
                    break;
                case ACTION_STEP_ACTIVE:
                    gCurrentActorPointer->interactionType = 2;
                    break;
                case ACTION_STEP_RECOVER:
                    gCurrentActorPointer->interactionType = 1;
                    break;
                case ACTION_STEP_END:
                    actorSetDefaultState(0x2AB);
                    break;
            }
            actorMoveWithinZone(gCurrentActorPointer->state, D_global_asm_807FDC94->x, D_global_asm_807FDC94->z, 0x200, 0.0f);
            break;
        case ENEMY_SHOOT:
            actorTrackBoneTowardTarget(HEAD_TRACK_PLAYER);
            switch (gCurrentActorPointer->subState) {
                case ACTION_STEP_START:
                    playActorAnimation(gCurrentActorPointer, 0x2B3);
                    gCurrentActorPointer->subState = ACTION_STEP_WINDUP;
                    break;
                case ACTION_STEP_ACTIVE:
                    projectileGetTargetCoords(gCurrentActorPointer, 2);
                    projectileSpawnNodeEntry(0x32, 0x63, scaleFactor * 0.4, gCurrentActorPointer->yaw, 300.0f, 280.0f, gCurrentActorPointer);
                    gCurrentActorPointer->subState = ACTION_STEP_RECOVER;
                    break;
                case ACTION_STEP_END:
                    actorSetDefaultState(0x2AB);
                    break;
            }
            break;
        case ENEMY_WANDER:
            if (behaviourCheckRandomAnimTrigger() != 0) {
                gCurrentActorPointer->state = ENEMY_IDLE_ANIM;
                gCurrentActorPointer->subState = 0;
            }
            /* fallthrough */
        case ENEMY_CHASE:
            if (D_global_asm_807FBB70.bossFightPhase == 2 && behaviourIsTargetWithinAngle(0x1388) != 0) {
                gCurrentActorPointer->state = ENEMY_ATTACK;
                gCurrentActorPointer->subState = 0;
            }
            /* fallthrough */
        case ENEMY_FLEE:
            behaviourTryStartShot();
            actorTrackBoneTowardTarget(gCurrentActorPointer->state == ENEMY_WANDER ? HEAD_TRACK_LOOK_AROUND : HEAD_TRACK_PLAYER);
            actorMoveWithinZone(gCurrentActorPointer->state, D_global_asm_807FDC94->x, D_global_asm_807FDC94->z, 0, 0.0f);
            break;
        case ENEMY_PATROL_LOOP:
        case ENEMY_PATROL_PINGPONG:
        case ENEMY_FLEE_TO_POINT:
        case ENEMY_SEARCH:
            actorTrackBoneTowardTarget(gCurrentActorPointer->state == ENEMY_SEARCH ? HEAD_TRACK_LOOK_AROUND : HEAD_TRACK_POINT);
            actorMoveWithinZone(gCurrentActorPointer->state, D_global_asm_807FDC90->targetX, D_global_asm_807FDC90->targetZ, 0, 0.0f);
            break;
        case ENEMY_DYING:
            switch (gCurrentActorPointer->subState) {
                case DYING_STEP_KNOCKBACK:
                    gCurrentActorPointer->yaw += D_global_asm_807FDC90->timer;
                    D_global_asm_807FDC90->timer = D_global_asm_807FDC90->timer * 0.95;
                    break;
                case DYING_STEP_DROP:
                    sfxSpawnTableNodes(gCurrentActorPointer);
                    gCurrentActorPointer->subState++;
                    /* fallthrough */
                case DYING_STEP_FADE:
                    behaviourFadeOutWithinZone(5);
                    break;
                case DYING_STEP_GONE:
                    gCurrentActorPointer->state = ENEMY_DEAD;
                    break;
            }
            break;
        case ENEMY_DEAD:
            break;
        default:
            behaviourUpdateContactAndState(0x2AB);
            break;
    }
    switch (gCurrentActorPointer->state) {
        case ENEMY_IN_RANGE:
        case ENEMY_SHOOT:
        case ENEMY_DYING:
        case ENEMY_DEAD:
            break;
        case ENEMY_PATROL_LOOP:
        case ENEMY_PATROL_PINGPONG:
            patrolPathStep(gCurrentActorPointer->state, 1);
            /* fallthrough */
        default:
            enemyAggroStateUpdate(0x6400, 0x2AB, 0x2AC);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}
void behaviourSearchlightGuardUpdate(void);


extern EffectGridAsset gEffectSpriteShardGold;
void effectSpawnActorParticleBurst(u8 nodeIndex);
void behaviourArmoredEnemyUpdate(void);
void behaviourSimplePatrolEnemyUpdate(void);
void behaviourAmbushEnemyUpdate(void);
s32 behaviourDetectNearbyExplosive(void);


extern Actor *gPlayerPointer;
void behaviourExplosiveAwareEnemyUpdate(void);

#endif
