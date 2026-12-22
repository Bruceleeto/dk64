// behaviourExplosiveAwareEnemyUpdate: C from the decomp_dk64 repo (its src/global/B2CE0_enemy_attack.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_behaviourExplosiveAwareEnemyUpdate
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
void behaviourProjectileEnemyUpdate(void);
void behaviourSearchlightGuardUpdate(void);


extern EffectGridAsset gEffectSpriteShardGold;
void effectSpawnActorParticleBurst(u8 nodeIndex);
void behaviourArmoredEnemyUpdate(void);
void behaviourSimplePatrolEnemyUpdate(void);
void behaviourAmbushEnemyUpdate(void);
s32 behaviourDetectNearbyExplosive(void);


extern Actor *gPlayerPointer;


void behaviourExplosiveAwareEnemyUpdate(void) {
    initializeCharacterSpawnerActor();
    if (!(gCurrentActorPointer->flags & 0x10)) {
        f64 cullMargin;

        cullMargin = gCurrentActorPointer->sub4->scaleY / 0.15 * 100.0;
        gCurrentActorPointer->cullMarginX = cullMargin > 255.0 ? 255.0 : cullMargin;
        cullMargin = gCurrentActorPointer->sub4->scaleY / 0.15 * 100.0;
        gCurrentActorPointer->cullMarginY = cullMargin > 255.0 ? 255.0 : cullMargin;
        behaviourSetAnimIds(0x35E, 0x35F, 0x360);
    }
    if ((D_global_asm_807FBB70.bossFightPhase == 9 || D_global_asm_807FBB70.damaged != 0) && gCurrentActorPointer->state != ENEMY_DYING) {
        behaviourCalculateDamageForce(D_global_asm_807FBB70.targetActor, 0x367);
        gCurrentActorPointer->callbackMask &= ~0x8000;
    } else if (D_global_asm_807FBB70.bossFightPhase == 4) {
        behaviourSpawnExplosionAndSound(0x365, ENEMY_KNOCKBACK, D_global_asm_807FBB70.targetActor);
    } else if (D_global_asm_807FBB70.bossFightPhase == 5) {
        behaviourSpawnExplosionAndSound(0x366, ENEMY_KNOCKBACK, D_global_asm_807FBB70.targetActor);
    }
    if (gCurrentActorPointer->state == ENEMY_LURK) {
        gCurrentActorPointer->state = ENEMY_WANDER;
    }
    switch (gCurrentActorPointer->state) {
        case ENEMY_DYING:
            gCurrentActorPointer->yaw = mathAngleEaseToward(gCurrentActorPointer->yaw, gCurrentActorPointer->moveYaw, 7.0f);
            switch (gCurrentActorPointer->subState) {
                case DYING_STEP_KNOCKBACK:
                    actorMoveWithinZone(ENEMY_DYING, 0.0f, 0.0f, 0x202, 0.0f);
                    break;
                case DYING_STEP_DROP:
                    sfxSpawnTableNodes(gCurrentActorPointer);
                    gCurrentActorPointer->subState++;
                    /* fallthrough */
                case DYING_STEP_FADE:
                    behaviourFadeOutWithinZone(8);
                    break;
                case DYING_STEP_GONE:
                    gCurrentActorPointer->state = ENEMY_DEAD;
                    break;
            }
            break;
        case ENEMY_KNOCKBACK:
            if (gCurrentActorPointer->subState != 0 || gCurrentActorPointer->sub4->model->speed == 0.0f) {
                actorSetDefaultState(0x35F);
            }
            actorMoveWithinZone(ENEMY_STAND, 0.0f, 0.0f, 0x4200, 0.0f);
            break;
        case ENEMY_ATTACK:
            actorMoveWithinZone(gCurrentActorPointer->state, D_global_asm_807FDC94->x, D_global_asm_807FDC94->z, 0x200, 0.0f);
            switch (gCurrentActorPointer->subState) {
                case ACTION_STEP_START:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    playActorAnimation(gCurrentActorPointer, (object_timer & 1) ? 0x362 : 0x361);
                    gCurrentActorPointer->subState = ACTION_STEP_WINDUP;
                    break;
                case ACTION_STEP_ACTIVE:
                    gCurrentActorPointer->interactionType = gCurrentActorPointer->sub4->animId == 0x362 ? 4 : 2;
                    break;
                case ACTION_STEP_RECOVER:
                    gCurrentActorPointer->interactionType = gCurrentActorPointer->sub4->animId == 0x362 ? 8 : 1;
                    break;
                case ACTION_STEP_END:
                    gCurrentActorPointer->interactionType = 1;
                    actorSetDefaultState(0x35F);
                    break;
            }
            break;
        case EXPLOSIVE_AWARE_REACT:
            actorTurnTowardActorYaw(0xA, D_global_asm_807FDC94);
            actorMoveWithinZone(gCurrentActorPointer->state, D_global_asm_807FDC94->x, D_global_asm_807FDC94->z, 0x200, 0.0f);
            switch (gCurrentActorPointer->subState) {
                case ACTION_STEP_START:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    playActorAnimation(gCurrentActorPointer, 0x363);
                    gCurrentActorPointer->subState = ACTION_STEP_WINDUP;
                    break;
                case ACTION_STEP_ACTIVE:
                    gCurrentActorPointer->subState++;
                    break;
                case ACTION_STEP_END:
                    D_global_asm_807FDC90->targetActor = gPlayerPointer;
                    actorSetDefaultState(0x35F);
                    break;
            }
            break;
        case ENEMY_IDLE_ANIM:
            if (behaviourDetectNearbyExplosive() == 0) {
                switch (gCurrentActorPointer->subState) {
                    case IDLE_STEP_START:
                        actorSetTargetSpeed(gCurrentActorPointer, 0);
                        playActorAnimation(gCurrentActorPointer, 0x35E);
                        gCurrentActorPointer->subState++;
                        /* fallthrough */
                    case IDLE_STEP_SLOW:
                        actorMoveWithinZone(gCurrentActorPointer->state, D_global_asm_807FDC94->x, D_global_asm_807FDC94->z, 0x200, 0.0f);
                        if (gCurrentActorPointer->speedXZ < 1.0f) {
                            gCurrentActorPointer->subState++;
                        }
                        break;
                    case IDLE_STEP_WAIT:
                        behaviourUpdateShadowAlpha();
                        if ((rand() >> 15) % 1000 >= 996) {
                            actorSetDefaultState(0x35F);
                        }
                        break;
                }
            }
            break;
        case ENEMY_WANDER:
            if (behaviourCheckRandomAnimTrigger() != 0) {
                gCurrentActorPointer->state = ENEMY_IDLE_ANIM;
                gCurrentActorPointer->subState = 0;
            }
            /* fallthrough */
        case ENEMY_CHASE:
            if (actorIsTargetWithinDistance(0x50) != 0 && behaviourIsTargetWithinAngle(0x1770) != 0) {
                gCurrentActorPointer->state = ENEMY_ATTACK;
                gCurrentActorPointer->subState = 0;
            }
            /* fallthrough */
        case ENEMY_FLEE:
            behaviourDetectNearbyExplosive();
            actorMoveWithinZone(gCurrentActorPointer->state, D_global_asm_807FDC94->x, D_global_asm_807FDC94->z, 0, 0.0f);
            break;
        case ENEMY_PATROL_LOOP:
        case ENEMY_PATROL_PINGPONG:
        case ENEMY_FLEE_TO_POINT:
        case ENEMY_SEARCH:
            actorMoveWithinZone(gCurrentActorPointer->state, D_global_asm_807FDC90->targetX, D_global_asm_807FDC90->targetZ, 0, 0.0f);
            break;
        default:
            behaviourUpdateContactAndState(0x2D7);
            break;
    }
    switch (gCurrentActorPointer->state) {
        case ENEMY_KNOCKBACK:
        case ENEMY_DYING:
        case ENEMY_DEAD:
            break;
        case ENEMY_PATROL_LOOP:
        case ENEMY_PATROL_PINGPONG:
            patrolPathStep(gCurrentActorPointer->state, 1);
            /* fallthrough */
        default:
            enemyAggroStateUpdate(0x6400, 0x35F, 0x360);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

#endif
