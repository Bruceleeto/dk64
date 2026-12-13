// throwableBarrelUpdate: C from the decomp_dk64 repo (its src/global/80150_barrels.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_throwableBarrelUpdate
#include "common.h"
#include "sched.h"
#include "actor.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/104F0_eeprom.h"
#include "proto/global/10D2D0_health_hud.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1292F0_path_follow.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/131B0_rumble.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2DE90_screen_wipe.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/80150_barrels.h"
#include "proto/global/8CA50_anim_list.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/8F050_actor_config.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/9DD70.h"
#include "proto/global/A7710_countdown_timer.h"
#include "proto/global/AA960_pickup_drops.h"
#include "proto/global/ACDC0_pause_menu.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/FCCD0_slot_queue.h"

enum TransformBarrelPhase {
    TRANSFORM_BARREL_IDLE = 0,
    TRANSFORM_BARREL_WOBBLE = 1,
    TRANSFORM_BARREL_PAUSE = 2,
    TRANSFORM_BARREL_BURST = 3,
    TRANSFORM_BARREL_EFFECT_ACTIVE = 4,
    TRANSFORM_BARREL_RESPAWN_DELAY = 5,
    TRANSFORM_BARREL_HIDDEN = 20,
    TRANSFORM_BARREL_FADE_IN = 21
};


enum ThrowableBarrelPhase {
    THROWABLE_BARREL_REST = 0,
    THROWABLE_BARREL_HELD = 1,
    THROWABLE_BARREL_DROPPED = 2,
    THROWABLE_BARREL_THROWN = 3,
    THROWABLE_BARREL_BREAK = 4,
    THROWABLE_BARREL_FLOAT = 5,
    THROWABLE_BARREL_SINK = 6,
    THROWABLE_BARREL_SUNK = 7,
    THROWABLE_BARREL_DESTROY = 8,
    THROWABLE_BARREL_EXPLODE = 9
};


enum RocketbarrelPhase {
    ROCKETBARREL_IDLE = 0,
    ROCKETBARREL_ENTER = 1,
    ROCKETBARREL_MOUNT = 2,
    ROCKETBARREL_IN_USE = 3,
    ROCKETBARREL_HIDDEN = 20,
    ROCKETBARREL_FADE_IN = 21
};


enum MovingLaunchBarrelPhase {
    MOVING_LAUNCH_BARREL_IDLE = 0,
    MOVING_LAUNCH_BARREL_AIM = 1,
    MOVING_LAUNCH_BARREL_COOLDOWN = 2,
    MOVING_LAUNCH_BARREL_HIDDEN = 20,
    MOVING_LAUNCH_BARREL_FADE_IN = 21
};


enum LaunchBarrelPhase {
    LAUNCH_BARREL_IDLE = 0,
    LAUNCH_BARREL_LOADED = 1,
    LAUNCH_BARREL_FIRE = 2,
    LAUNCH_BARREL_COOLDOWN = 3,
    LAUNCH_BARREL_HIDDEN = 20,
    LAUNCH_BARREL_FADE_IN = 21
};


enum KongSwapBarrelStep {
    KONG_SWAP_STEP_WAIT = 0,
    KONG_SWAP_STEP_ENTER = 1,
    KONG_SWAP_STEP_INTRO_PENDING = 10,
    KONG_SWAP_STEP_INTRO = 11
};


enum KongSwapBarrelPhase {
    KONG_SWAP_BARREL_IDLE = 0,
    KONG_SWAP_BARREL_SELECT = 1,
    KONG_SWAP_BARREL_EXIT = 2
};


enum CannonPhase {
    CANNON_IDLE = 0,
    CANNON_AWAIT_RIDER = 1,
    CANNON_FIRING = 2,
    CANNON_EXIT = 3
};


enum BonusBarrelPhase {
    BONUS_BARREL_IDLE = 0,
    BONUS_BARREL_ENTER = 1,
    BONUS_BARREL_WARP = 2,
    BONUS_BARREL_GROW = 10,
    BONUS_BARREL_EJECT = 11,
    BONUS_BARREL_BREAK = 12,
    BONUS_BARREL_HIDDEN = 20,
    BONUS_BARREL_FADE_IN = 21,
    BONUS_BARREL_REARM = 30
};


enum BarrelGeneratorPhase {
    BARREL_GENERATOR_IDLE = 0,
    BARREL_GENERATOR_SPAWN = 10,
    BARREL_GENERATOR_CHILD_OUT = 11,
    BARREL_GENERATOR_CHILD_GONE = 20,
    BARREL_GENERATOR_RESPAWN_DELAY = 21
};


typedef struct ActorMapFlag {
    u16 map;
    u8 listId;
    s16 flag;
} ActorMapFlag;




// Per-kong animation frame table (gTagBarrelKongAnimFrames), indexed by kong index.
typedef struct KongAnimFrameTable {
    s32 frame[5];
} KongAnimFrameTable;



typedef struct KongActionEntry {
    s16 model;
    s16 kongIndex;
    u8 action;
    u8 pad5;
} KongActionEntry;
extern ActorMapFlag gHiddenBarrelRevealFlags[4];
extern f32 D_8074E7B8;

typedef struct TransformBarrelEntry {
    u8 map;
    u8 listId;
    u8 count;
} TransformBarrelEntry;
extern TransformBarrelEntry D_global_asm_8074E7BC[8];
extern Vec3f D_global_asm_8074E7D4;
extern s16 gTagBarrelDoneFlags[10];
extern f32 gCannonAimDistance;
extern f32 gCannonYawStickScale;
extern f32 gCannonEyeHeight;
extern f32 gCannonPitchStickScale;
extern f32 gCannonAimPitch;
extern f32 gCannonShotSpeed;
extern f32 D_8074E80C;
extern u8 gCannonTimeLimit;
extern KongActionEntry D_global_asm_8074E814[5];
extern KongAnimFrameTable gTagBarrelKongAnimFrames;
extern s32 D_global_asm_8074E848[5];
extern s32 sKongNameTextIds[6];


extern Actor *gCurrentActorPointer;

extern PlayerState *extra_player_info_pointer;

extern Actor *gPlayerPointer;

extern u16 *D_global_asm_807FBB54;

extern s32 current_map;

extern EffectGridAsset D_global_asm_8071FE08;

extern EffectGridAsset D_global_asm_80720120;

extern EffectGridAsset D_global_asm_80720340;

extern EffectGridAsset D_global_asm_8072038C;
s32 tagBarrelIsSpecial(Actor *actor);



// spawnData of the launch barrel (launchBarrelUpdate); a per-kind config, not a SpawnEntry.
typedef struct LaunchBarrelConfig {
    f32 tiltAngle;
    f32 launchSpeed;
    f32 targetX;
    f32 targetY;
    f32 targetZ;
    s32 camPath;
    s32 hidden;
} LaunchBarrelConfig;


// customState of the launch barrel.
typedef struct LaunchBarrelState {
    Actor *rider;
    f32 launchSpeed;
    f32 targetX;
    f32 targetY;
    f32 targetZ;
    u8 timer;
    u8 camPath;
} LaunchBarrelState;



extern EffectGridAsset D_global_asm_8071FBC8;
void launchBarrelUpdate(void);
void tagBarrelPeerUpdate(void);
void tagBarrelAnimSetSpeed(s32 spawnType);
void tagBarrelSpawnType13A(void);
void tagBarrelSpawnType13B(void);
void tagBarrelSpawnType13C(void);
void tagBarrelSpawnType13D(void);
void tagBarrelSpawnType13E(void);
void tagBarrelSpawnType13F(void);
void tagBarrelCheckPlayerState(void);
void tagBarrelSpawnType95(void);


typedef struct TagBarrelFallState {
    /* 0x0 */ u8 inRange;
    /* 0x1 */ u8 falling;
} TagBarrelFallState;
void tagBarrelCheckProximity(void);


typedef struct TagBarrelProximityState {
    /* 0x0 */ s16 spawnType;
    /* 0x2 */ u8 inRange;
    /* 0x3 */ u8 falling;
    /* 0x4 */ u8 triggered;
} TagBarrelProximityState;
void tagBarrelInitDrawDistanceAndState(void);
void tagBarrelCheckProximity1A(void);


extern u8 cc_number_of_players;

extern PlayerStruct *character_change_array;
s32 tagBarrelCheckProximityAndFall(s32 spawnType, u8 *inRange, u8 *falling, u8 *triggered);


typedef struct ActorC2B8State {
    u8 soundPlaying;
    u8 pad1[3];
    f32 targetSpeed;
    u8 pushed;
} ActorC2B8State;
void tagBarrelRotateUpdate(void);
void actorTransformCameraUpdateA(void);
void actorTransformCameraUpdateB(void);
void actorTransformCameraUpdateC(void);
void textMarkerUpdateMatrixWrapper(void);
void actorTransformCameraUpdateD(void);


extern Actor *gLastSpawnedActor;

// customState of a carryable barrel (throwableBarrelUpdate): held, thrown, floats on water, sinks, despawns.
typedef struct ThrowableBarrelState {
    /* 0x00 */ struct Actor *holder;
    /* 0x04 */ s32 throwFrame;
    /* 0x08 */ f32 pitch;
    /* 0x0C */ s32 settleTimer;
    /* 0x10 */ f32 holdYaw;
    /* 0x14 */ f32 spin;
    /* 0x18 */ u8 waterBounces;
    /* 0x19 */ u8 bounceCooldown;
    /* 0x1A */ u16 groundBounces;
    /* 0x1C */ f32 floatBaseY;
    /* 0x20 */ s32 floatFrame;
    /* 0x24 */ f32 floatVelY;
    /* 0x28 */ f32 floatPitch;
    /* 0x2C */ u32 timer;
    /* 0x30 */ u8 tipDir;
    /* 0x31 */ u8 pad31[3];
    /* 0x34 */ f32 sinkSpeed;
    /* 0x38 */ u8 prevState;
    /* 0x39 */ u8 released;
    /* 0x3A */ u8 fadeTimer;
} ThrowableBarrelState;



extern s16 D_global_asm_807FD584;

extern s8 D_critter_80029FA0;
 // lives in the critter overlay: only valid while it is loaded
extern EffectGridAsset D_global_asm_8071FC40;

extern EffectGridAsset D_global_asm_8072030C;

extern s16 D_global_asm_807502D0;

extern f32 D_global_asm_807502E4;

extern s16 D_global_asm_80753444[];



void throwableBarrelUpdate(void) {
    ThrowableBarrelState *state;
    f32 mtx[4][4];
    f32 rot[4][4];
    f32 bob;
    f32 accel;
    f32 brightness;
    s16 yaw;
    PlayerState *holderState;

    state = gCurrentActorPointer->customState;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        gCurrentActorPointer->arcSpeedCap = 0x270F;
        state->prevState = 0;
        state->released = 0;
        if (gCurrentActorPointer->actorType == ACTOR_TNT_BARREL) {
            gCurrentActorPointer->flags |= 0x1000;
            effectSetDepth(1);
            effectSetDuration(-1);
            effectSetMaxDistance(gCurrentActorPointer->drawDistance * 0.75);
            effectCreateAtActorBone(&D_global_asm_8072030C, 0.14f, gCurrentActorPointer, 1, EFFECT_ANCHOR_ACTOR_BONE);
            actorClearNodeFlag(gCurrentActorPointer, 3);
        }
        gCurrentActorPointer->floorY = 99999.0f;
        actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0.0f);
        if (actorHasActiveMovementFlags(gCurrentActorPointer)) {
            gCurrentActorPointer->state = THROWABLE_BARREL_DROPPED;
            gCurrentActorPointer->flags2 |= 1;
            state->settleTimer = 0x1E;
            gCurrentActorPointer->collisionMode = 2;
            state->pitch = 360.0f;
            state->spin = 0.0f;
        }
        gCurrentActorPointer->flags2 |= 0x40;
    }

    if (D_global_asm_807FBB70.pickupReceived != 0) {
        if (state->released == 0) {
            state->holder = D_global_asm_807FBB70.holderActor;
            gCurrentActorPointer->state = THROWABLE_BARREL_HELD;
            state->pitch = 360.0f;
            actorCallbackMaskDisable(gCurrentActorPointer, 0x8000);
            actorCollisionEventsCancel(state->holder, COLLISION_EVT_MOVE_TARGET);
            gCurrentActorPointer->collisionMode = 0x2C;
            pathFollowFree(gCurrentActorPointer);
        } else {
            actorReleaseFromPlayerHold(gCurrentActorPointer);
        }
    }

    if (D_global_asm_807FBB70.releaseReceived != 0) {
        gCurrentActorPointer->state = THROWABLE_BARREL_DROPPED;
        state->settleTimer = 0x1E;
        gCurrentActorPointer->collisionMode = 0x3C;
        actorCallbackMaskEnable(gCurrentActorPointer, 0x8000);
    }

    if (((D_global_asm_807FBB70.damaged != 0) || (D_global_asm_807FBB70.bossFightPhase == 9)) && (state->released == 0)) {
        gCurrentActorPointer->state = THROWABLE_BARREL_BREAK;
        actorReleaseFromPlayerHold(gCurrentActorPointer);
    }

    if (state->released != 0 && (D_global_asm_807FBB70.damaged != 0 || D_global_asm_807FBB70.bossFightPhase == 9)) {
        gCurrentActorPointer->collisionMode = 1;
    }

    if (D_global_asm_807FBB70.launchReceived != 0) {
        gCurrentActorPointer->state = THROWABLE_BARREL_THROWN;
        gCurrentActorPointer->collisionMode = 0x3C;
        actorCallbackMaskEnable(gCurrentActorPointer, 0x8000);
        gCurrentActorPointer->yaw = D_global_asm_807FBB70.launchYaw;
        gCurrentActorPointer->moveYaw = D_global_asm_807FBB70.launchYaw;
        gCurrentActorPointer->speedY = D_global_asm_807FBB70.launchSpeedY;
        state->throwFrame = object_timer;
        state->waterBounces = 0;
        state->groundBounces = 0;
        gCurrentActorPointer->speedXZ = D_global_asm_807FBB70.launchSpeedXZ;
        actorCollisionEventsCancel(state->holder, COLLISION_EVT_MOVE_TARGET);
    }

    actorUpdatePrevContactFlags(gCurrentActorPointer);
    switch (gCurrentActorPointer->state) {
    case THROWABLE_BARREL_REST:
        gCurrentActorPointer->collisionMode = 2;
        state->pitch = 360.0f;
        state->spin = 0.0f;
        actorSetTriangleEnableById(gCurrentActorPointer, 0, 1);
        actorSetTriangleEnableById(gCurrentActorPointer, 1, 0);
        gCurrentActorPointer->flags2 |= 1;
        break;
    case THROWABLE_BARREL_HELD:
        actorSetTriangleEnableById(gCurrentActorPointer, 0, 0);
        actorSetTriangleEnableById(gCurrentActorPointer, 1, 0);
        holderState = state->holder->customState;
        state->pitch = holderState->holdPitch;
        if (state->pitch < 0.0) {
            state->pitch += 360.0;
        }
        state->holdYaw = state->holder->yaw / 4095.0 * 360.0;
        gCurrentActorPointer->flags2 &= ~1;
        break;
    case THROWABLE_BARREL_DROPPED:
        actorSetTriangleEnableById(gCurrentActorPointer, 0, 1);
        actorSetTriangleEnableById(gCurrentActorPointer, 1, 0);
        if (--state->settleTimer == 0) {
            gCurrentActorPointer->state = THROWABLE_BARREL_REST;
        } else if (actorHasActiveMovementFlags(gCurrentActorPointer)) {
            state->settleTimer = 0x1E;
        }
        state->pitch += 16.0;
        if (state->pitch > 360.0) {
            state->pitch = 360.0f;
        }
        gCurrentActorPointer->speedY = -200.0f;
        gCurrentActorPointer->speedXZ = 0.0f;
        gCurrentActorPointer->flags2 |= 1;
        break;
    case THROWABLE_BARREL_THROWN:
        actorSetTriangleEnableById(gCurrentActorPointer, 0, 1);
        actorSetTriangleEnableById(gCurrentActorPointer, 1, 1);
        gCurrentActorPointer->speedY += D_global_asm_807502E4;
        if (gCurrentActorPointer->speedY < D_global_asm_807502D0) {
            gCurrentActorPointer->speedY = D_global_asm_807502D0;
        }
        state->spin -= 10.0f;
        if (gCurrentActorPointer->hasArcBounds != 0 && actorAngleInArc(gCurrentActorPointer, gCurrentActorPointer->yaw) == 0) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x23, 0xFF, 0x7F, 1);
            playSoundAtActorPosition(gCurrentActorPointer, 0x17, 0xFF, 0x7F, 1);
            gCurrentActorPointer->state = THROWABLE_BARREL_DESTROY;
        }
        gCurrentActorPointer->flags2 &= ~1;
        break;
    case THROWABLE_BARREL_BREAK:
        state->released = 1;
        gCurrentActorPointer->state = THROWABLE_BARREL_DESTROY;
        break;
    case THROWABLE_BARREL_FLOAT:
        actorSetTriangleEnableById(gCurrentActorPointer, 0, 1);
        actorSetTriangleEnableById(gCurrentActorPointer, 1, 1);
        state->floatPitch -= 3.0;
        if (state->floatPitch < 270.0) {
            state->floatPitch = 270.0f;
        }
        bob = sinApprox((f32)state->floatFrame / 12.6);
        gCurrentActorPointer->y = state->floatBaseY + (f32)(bob * 1.5);
        bob = sinApprox((f32)state->floatFrame / 9.34);
        state->pitch = state->floatPitch + bob * 7.0f;
        state->floatFrame++;
        accel = -5.0 - state->floatVelY;
        accel = accel / -5.0;
        accel = accel * -0.5;
        if (D_global_asm_807FBB70.riderCount == 0) {
            accel = -0.5 - accel;
            accel = 0.0 - accel;
        }
        state->floatVelY += accel;
        gCurrentActorPointer->y += state->floatVelY;
        if (--state->timer == 0 || state->timer == 5 || state->timer == 10 ||
            state->timer == 15 || state->timer == 20 || state->timer == 26) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x55, 0xFF, 0xA7 - state->timer * 2, 0);
        }
        if (state->timer == 0 || gCurrentActorPointer->waterY < gCurrentActorPointer->floorY) {
            gCurrentActorPointer->state = THROWABLE_BARREL_SINK;
            if (sinApprox((f32)state->floatFrame / 9.34) > 0.0) {
                state->tipDir = 1;
            } else {
                state->tipDir = 0;
            }
            state->sinkSpeed = 0.1f;
        }
        gCurrentActorPointer->speedY = 0.0f;
        gCurrentActorPointer->speedXZ = 35.0f;
        gCurrentActorPointer->flags2 |= 1;
        pathFollowUpdateHeading(gCurrentActorPointer, 0);
        if (gCurrentActorPointer->pathFollow->done == 0) {
            gCurrentActorPointer->moveYaw = gCurrentActorPointer->pathFollow->yaw;
            gCurrentActorPointer->speedXZ = gCurrentActorPointer->pathFollow->speed;
        } else {
            gCurrentActorPointer->speedXZ = 0.0f;
        }
        if (gCurrentActorPointer->hasArcBounds != 0) {
            yaw = gCurrentActorPointer->moveYaw;
            mathAngleClampToArc(yaw, yaw, gCurrentActorPointer->arcYawMin, gCurrentActorPointer->arcYawMax, &gCurrentActorPointer->arcMoveYaw);
            gCurrentActorPointer->moveYaw = gCurrentActorPointer->arcMoveYaw;
        }
        break;
    case THROWABLE_BARREL_SINK:
        if ((randomLcgNext() / 100000 % 3) == 0) {
            effectSetDepth(1);
            effectSetDuration(-1);
            effectSetCallback(effectWobbleRiseUpdate);
            drawSpriteAtPosition(&D_global_asm_8071FC40, 0.0f, gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z);
        }
        if (state->tipDir != 0) {
            if (state->tipDir == 1) {
                state->pitch += 1.5;
                if (state->pitch > 360.0) {
                    state->pitch = 360.0f;
                }
            }
        } else {
            state->pitch -= 1.5;
            if (state->pitch < 0.0) {
                state->pitch = 0.0f;
            }
        }
        state->timer++;
        if ((state->timer & 3) == 0 && state->timer < 29) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x55, 0xC0 - state->timer * 6, state->timer * 2 + 0x50, 0);
        }
        state->sinkSpeed += 2.0;
        if (state->sinkSpeed > 40.0) {
            state->sinkSpeed = 40.0f;
        }
        gCurrentActorPointer->speedY = -state->sinkSpeed;
        gCurrentActorPointer->speedXZ = 0.0f;
        if (gCurrentActorPointer->distToFloor < 0.5) {
            gCurrentActorPointer->state = THROWABLE_BARREL_SUNK;
            state->timer = 0x78;
        }
        gCurrentActorPointer->flags2 &= ~1;
        break;
    case THROWABLE_BARREL_SUNK:
        gCurrentActorPointer->y -= 0.15;
        if (--state->timer == 0) {
            gCurrentActorPointer->state = THROWABLE_BARREL_BREAK;
        }
        gCurrentActorPointer->flags2 &= ~1;
        break;
    case THROWABLE_BARREL_DESTROY:
        if ((D_global_asm_807FBB64 & 1) && camIsCutsceneActive()) {
            deleteActor(gCurrentActorPointer);
        } else {
            switch (gCurrentActorPointer->actorType) {
            case ACTOR_TNT_BARREL:
                tagBarrelSpawnActorSmokePuffs(1, 1);
                gCurrentActorPointer->flags &= ~0x8000;
                gCurrentActorPointer->alpha = 0;
                gCurrentActorPointer->state = THROWABLE_BARREL_EXPLODE;
                state->fadeTimer = 0x14;
                if (!(D_global_asm_807FBB64 & 1)) {
                    actorSetNodeFlag(gCurrentActorPointer, 3);
                }
                actorClearNodeFlag(gCurrentActorPointer, 1);
                actorClearNodeFlag(gCurrentActorPointer, 2);
                break;
            case ACTOR_SKIN_BARREL:
                spawnActor(0xDE, 0xE5);
                moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentActorPointer, 0.15f);
                gLastSpawnedActor->parentActor = gCurrentActorPointer->parentActor;
                gCurrentActorPointer->parentActor = NULL;
                gLastSpawnedActor->y = gCurrentActorPointer->floorY;
                goto block_despawn;
            case ACTOR_TRAINING_THROW_BARREL:
                D_critter_80029FA0--;
            default:
            block_despawn:
                tagBarrelDespawnEffects();
                deleteActor(gCurrentActorPointer);
                break;
            }
        }
        break;
    case THROWABLE_BARREL_EXPLODE:
        if (state->fadeTimer == 0) {
            deleteActor(gCurrentActorPointer);
        } else {
            state->fadeTimer--;
        }
        brightness = state->fadeTimer / 20.0f * 200.0;
        if (brightness > 130.0) {
            brightness = 200.0f;
        }
        createLight(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0.0f, 0.0f, 0.0f, brightness, LIGHT_POINT, 0xFF, 0xFF, 0xFF);
        camStartShakeFromPoint(((PlayerState *)gPlayerPointer->customState)->camActor, 5, 10, gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 200.0f, 400.0f);
        break;
    }

    if (gCurrentActorPointer->state == THROWABLE_BARREL_DROPPED || gCurrentActorPointer->state == THROWABLE_BARREL_THROWN || gCurrentActorPointer->state == THROWABLE_BARREL_FLOAT || gCurrentActorPointer->state == THROWABLE_BARREL_SINK) {
        if (gCurrentActorPointer->state != THROWABLE_BARREL_FLOAT) {
            gCurrentActorPointer->moveYaw = gCurrentActorPointer->yaw;
        }
        actorApplyVelocity(gCurrentActorPointer);
        actorUpdateFloorContactAndTilt(gCurrentActorPointer, 7.0f);
        if (gCurrentActorPointer->state == THROWABLE_BARREL_DROPPED && state->pitch == 360.0f && (gCurrentActorPointer->y - gCurrentActorPointer->prevY) < -2.0f && (D_global_asm_807FBB64 & 1)) {
            actorReleaseFromPlayerHold(gCurrentActorPointer);
            gCurrentActorPointer->state = THROWABLE_BARREL_BREAK;
            state->released = 1;
        }
        if (gCurrentActorPointer->state == THROWABLE_BARREL_THROWN && gCurrentActorPointer->actorType == ACTOR_TNT_BARREL && D_global_asm_80753444[D_global_asm_807FD584] < object_timer - state->throwFrame) {
            gCurrentActorPointer->state = THROWABLE_BARREL_BREAK;
        }
        if (gCurrentActorPointer->state == THROWABLE_BARREL_THROWN && (gCurrentActorPointer->contactFlags & 1) && !(gCurrentActorPointer->prevContactFlags & 1)) {
            gCurrentActorPointer->speedY = 140.0f;
            state->groundBounces++;
            if ((gCurrentActorPointer->actorType == ACTOR_TNT_BARREL && state->groundBounces == 4) || (gCurrentActorPointer->actorType == ACTOR_SKIN_BARREL && state->groundBounces == 2)) {
                gCurrentActorPointer->state = THROWABLE_BARREL_BREAK;
            }
            playSoundAtActorPosition(gCurrentActorPointer, 0x32, 0xFF, 0x7F, 1);
        }
        if (gCurrentActorPointer->state == THROWABLE_BARREL_DROPPED && (gCurrentActorPointer->contactFlags & 4)) {
            gCurrentActorPointer->state = THROWABLE_BARREL_FLOAT;
            gCurrentActorPointer->y = gCurrentActorPointer->waterY;
            state->timer = 1000;
            state->floatBaseY = gCurrentActorPointer->y - 1.5;
            state->floatFrame = 0;
            state->floatPitch = state->pitch;
        }
        if (gCurrentActorPointer->state == THROWABLE_BARREL_FLOAT) {
            state->floatBaseY = gCurrentActorPointer->waterY;
        }
        if (gCurrentActorPointer->state == THROWABLE_BARREL_THROWN && (gCurrentActorPointer->contactFlags & 4) && state->bounceCooldown == 0) {
            switch (state->waterBounces) { // NUMERIC: water bounces so far (waterBounces: reset on throw, incremented after each bounce)
            case 0:
                gCurrentActorPointer->speedY = 180.0f;
                break;
            case 1:
                gCurrentActorPointer->speedY = 140.0f;
                break;
            case 2:
                gCurrentActorPointer->speedY = 100.0f;
                break;
            default:
                gCurrentActorPointer->state = THROWABLE_BARREL_FLOAT;
                gCurrentActorPointer->y = gCurrentActorPointer->waterY;
                state->timer = 1000;
                state->floatBaseY = gCurrentActorPointer->y - 1.5;
                state->floatFrame = 0;
                state->floatPitch = state->pitch;
                break;
            }
            state->waterBounces++;
            state->bounceCooldown = 3;
            gCurrentActorPointer->speedXZ -= 20.0;
        } else if (state->bounceCooldown != 0) {
            state->bounceCooldown--;
        }
        gCurrentActorPointer->floorSlopeYaw = 0x3FF;
        gCurrentActorPointer->floorSlopePitch = 0x3FF;
    } else {
        gCurrentActorPointer->attachMode = 0;
        gCurrentActorPointer->contactFlags &= ~0x408;
    }

    state->prevState = gCurrentActorPointer->state;
    if (gCurrentActorPointer->state != THROWABLE_BARREL_EXPLODE) {
        billboardSubmit(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0xC, 0xC, 1, 0x64, 0x78, 0, 1.0f);
    }
    guScaleF(mtx, gCurrentActorPointer->sub4->scaleX, gCurrentActorPointer->sub4->scaleY, gCurrentActorPointer->sub4->scaleZ);
    guRotateF(rot, state->spin, 0.0f, 1.0f, 0.0f);
    guMtxCatF(mtx, rot, mtx);
    guRotateF(rot, gCurrentActorPointer->yaw / 4095.0 * 360.0, 0.0f, 1.0f, 0.0f);
    guMtxCatF(mtx, rot, mtx);
    guRotateF(rot, state->pitch - D_global_asm_807FBB70.heldAlignPitch, 1.0f, 0.0f, 0.0f);
    guMtxCatF(mtx, rot, mtx);
    guRotateF(rot, (state->holdYaw + 90.0f) - D_global_asm_807FBB70.heldAlignYaw, 0.0f, 1.0f, 0.0f);
    guMtxCatF(mtx, rot, mtx);

    if (gCurrentActorPointer->state == THROWABLE_BARREL_THROWN) {
        if (gCurrentActorPointer->floorSlopePitch < 1000) {
            guRotateF(rot, -(gCurrentActorPointer->floorSlopeYaw / 4095.0 * 360.0), 0.0f, 1.0f, 0.0f);
            guMtxCatF(mtx, rot, mtx);
        }
        guRotateF(rot, 90.0 - gCurrentActorPointer->floorSlopePitch / 4095.0 * 360.0, 1.0f, 0.0f, 0.0f);
        guMtxCatF(mtx, rot, mtx);
        if (gCurrentActorPointer->floorSlopePitch < 1000) {
            guRotateF(rot, gCurrentActorPointer->floorSlopeYaw / 4095.0 * 360.0, 0.0f, 1.0f, 0.0f);
            guMtxCatF(mtx, rot, mtx);
        }
    }
    guTranslateF(rot, gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z);
    guMtxCatF(mtx, rot, gCurrentActorPointer->modelMtx);
}


extern EffectGridAsset gEffectSpriteBarrelDebrisDark;

extern EffectGridAsset gEffectSpriteBarrelDebrisLight;

extern EffectGridAsset gEffectSpriteBarrelDebrisPlank;
void tagBarrelDespawnEffects(void);
void tagBarrelSpawnSmokeAndPuffs(f32 x, f32 y, f32 z, f32 scale, u8 spray, u8 playSound);
void tagBarrelSpawnActorSmokePuffs(u8 spray, u8 playSound);
void tagBarrelSpawnNodeSmokePuffs(Actor *unused, u8 node, f32 scale);


typedef struct TransformBarrelState {
    s16 timer;
    s16 pad2;
    Actor *player;
    s16 wobbleFrame;
    s16 padA;
    f32 baseScale;
    f32 scale;
    f32 baseY;
    s16 spinSpeed;
    s16 setsFlag;
    u8 refillCount;
} TransformBarrelState;
void tagBarrelResetMovement(void);
void tagBarrelTriggerRecoil(void);
void tagBarrelCheckRecoil(void);
void tagBarrelUpdateRecoilState0(void);
void transformBarrelInitScale(void);
void tagBarrelUpdateAndCheckRecoil(void);
void transformBarrelWrapperUpdateA(void);
void transformBarrelWrapperUpdateB(void);
void transformBarrelWrapperUpdateC(void);
void transformBarrelUpdateNear(void);
void transformBarrelWrapperUpdateD(void);



extern s32 D_global_asm_807FBB68;
void transformBarrelUpdate(void);
void tagBarrelDespawnOnKongDeselect(void);


// Spawn data and customState of the moving launch barrel (movingLaunchBarrelUpdate): bobs, spins or sways by mode, fires the rider.
typedef struct MovingLaunchBarrelSpawnData {
    s32 frequency;
    s32 amplitude;
    s32 mode;
    s32 hidden;
} MovingLaunchBarrelSpawnData;



enum MovingLaunchBarrelMode {
    MOVING_LAUNCH_MODE_BOB_ABOVE = 0,
    MOVING_LAUNCH_MODE_SWAY = 1,
    MOVING_LAUNCH_MODE_SPIN = 2,
    MOVING_LAUNCH_MODE_AUTO_FIRE = 3,
    MOVING_LAUNCH_MODE_BOB = 4
};


typedef struct MovingLaunchBarrelState {
    Actor *rider;
    u32 phase;
    f32 baseY;
    f32 pitch;
    f32 amplitude;
    f32 frequency;
    s16 baseYaw;
    u8 launchDelay;
    u8 animDelay;
    u8 mode;
} MovingLaunchBarrelState;


extern Actor *gCurrentPlayer;
void movingLaunchBarrelUpdate(void);
void tagBarrelUpdateInteractable(void);
void tagBarrelCheckPlayerCollision(void);
u8 tagBarrelGetKongType(void);


typedef struct TagBarrelActorState {
    /* 0x00 */ f32 baseY;
    /* 0x04 */ s16 bobPhase;
    /* 0x06 */ s16 destMap;
    /* 0x08 */ s16 spinSpeed;
    /* 0x0A */ s16 flagIndex;
    /* 0x0C */ u8 spawnsKong;
    /* 0x0D */ u8 timer;
    /* 0x0E */ u8 riseTimer;
} TagBarrelActorState;


typedef struct TagBarrelSpawnParams {
    /* 0x00 */ s32 destMap;
    /* 0x04 */ s32 hidden;
    /* 0x08 */ s32 flagIndex;
    /* 0x0C */ u8 pad0C[0xC];
    /* 0x18 */ f32 mountMode;
    /* 0x1C */ f32 appearMode;
} TagBarrelSpawnParams;



extern u8 D_global_asm_8076A0B1;

extern EffectGridAsset D_global_asm_8071FC58;



extern s16 D_global_asm_80750390;
void tagBarrelActorUpdate(void);
void tagBarrelCheckDespawn(void);
void tagBarrelUpdateStateCheck(void);


typedef struct RocketbarrelState {
    s16 timer;
    s16 pad2;
    Actor *rider;
} RocketbarrelState;
void rocketbarrelUpdate(void);


typedef struct CannonState {
    u8 shotsLeft;
    u8 resetTimer;
    u8 active;
    u8 used;
    Actor *rider;
    s16 aimYaw;
} CannonState;
void cannonUpdate(void);


typedef struct TagBarrelData {
    /* 0x00 */ Actor *player;
    /* 0x04 */ u16 timer;
    /* 0x06 */ s8 selected;
    /* 0x07 */ s8 previous;
    /* 0x08 */ Actor *kongs[5];
    /* 0x1C */ Actor *marker;
    /* 0x20 */ s8 direction;
    /* 0x21 */ u8 pad21;
    /* 0x22 */ s16 baseYaw;
    /* 0x24 */ f32 baseY;
    /* 0x28 */ s16 bobPhase;
    /* 0x2A */ u8 pad2A[2];
    /* 0x2C */ f32 lightR;
    /* 0x30 */ f32 lightG;
    /* 0x34 */ f32 lightB;
    /* 0x38 */ s16 playerYaw;
    /* 0x3A */ u8 pad3A[2];
    /* 0x3C */ u32 frames;
} TagBarrelData;
void tagBarrelOrbitKongs(TagBarrelData *orbit);
void actorScriptStartByKongIndex(void *actor, u16 *kongIndex, s32 index);
void tagBarrelSpawnKongs(TagBarrelData *orbit);
void tagBarrelUpdateSelectedKong(void);


// customState of the tag-barrel weapon model (tagBarrelInteractiveUpdate).
typedef struct TagBarrelWeaponState {
    u16 kind;
    u16 pad2;
    void (*callback)(Actor *, BoneRotation *, s32 *);
    u32 lastFrame;
} TagBarrelWeaponState;


// Two-component accessor of the same actor: 0x178 is its second component.
typedef struct TagBarrelWeaponActor {
    Actor base;
    void *chains;
} TagBarrelWeaponActor;
void tagBarrelInteractiveUpdate(void);
s32 tagBarrelCheckKongFlag(s32 kongType, s32 setFlag);
void tagBarrelStartSelection(TagBarrelData *data);
void tagBarrelUpdateSelection(TagBarrelData *data);
u8 *tagBarrelGetKongName(TagBarrelData *data, s32 slot);


extern Gfx D_1000118;

extern Mtx D_20000C0;

extern Mtx D_2000180;

extern s16 D_global_asm_80744490;

extern s16 D_global_asm_80744494;
Gfx *tagBarrelRenderSelectionHud(Gfx *gfx, Actor *actor);
void tagBarrelInitUnlockedKongs(Actor *actor);



extern EffectGridAsset D_global_asm_8071FC8C;
void tagBarrelUpdate(void);
void tagBarrelWrapperUpdateA(void);
void tagBarrelWrapperUpdateB(void);
void tagBarrelWrapperUpdateC(void);

#endif
