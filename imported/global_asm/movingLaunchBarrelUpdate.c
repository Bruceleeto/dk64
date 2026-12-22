// movingLaunchBarrelUpdate: C from the decomp_dk64 repo (its src/global/80150_barrels.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_movingLaunchBarrelUpdate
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
void throwableBarrelUpdate(void);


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



void movingLaunchBarrelUpdate(void) {
    f64 pad;
    f32 dirX;
    f32 dirZ;
    Actor *cam;
    s32 pad2;
    s16 viewYaw;
    MovingLaunchBarrelState *sub;
    u8 forceView;
    f32 camY;
    s16 i;

    sub = gCurrentActorPointer->customState;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        gCurrentActorPointer->drawDistance = 0x320;
        gCurrentActorPointer->cullMarginX = 0x14;
        gCurrentActorPointer->cullMarginY = 0x14;
        sub->pitch = 90.0f;
        sub->baseY = gCurrentActorPointer->y;
        sub->frequency = ((MovingLaunchBarrelSpawnData *)gCurrentActorPointer->spawnData)->frequency / 200.0;
        sub->amplitude = ((MovingLaunchBarrelSpawnData *)gCurrentActorPointer->spawnData)->amplitude;
        // Start the sine at 3*pi/2 (its low point).
        sub->phase = (sub->frequency != 0.0) ? 4.71238899230957031 / sub->frequency : 0;
        sub->mode = ((MovingLaunchBarrelSpawnData *)gCurrentActorPointer->spawnData)->mode;
        sub->baseYaw = gCurrentActorPointer->yaw;
        gCurrentActorPointer->floorY = 99999.0f;
        collisionCheckGroundAtPoint(gCurrentActorPointer->x, gCurrentActorPointer->z, &gCurrentActorPointer->floorY);
        if (sub->mode == MOVING_LAUNCH_MODE_AUTO_FIRE) {
            gCurrentActorPointer->interactionType = 2;
        } else {
            gCurrentActorPointer->interactionType = 1;
        }
        if (((MovingLaunchBarrelSpawnData *)gCurrentActorPointer->spawnData)->hidden == 1) {
            gCurrentActorPointer->state = MOVING_LAUNCH_BARREL_HIDDEN;
            gCurrentActorPointer->collisionMode = 1;
            gCurrentActorPointer->flags &= ~0x8000;
            gCurrentActorPointer->alpha = 0;
        }
    }
    if (D_global_asm_807FBB70.bossFightPhase == 4) {
        sub->rider = D_global_asm_807FBB70.targetActor;
        gCurrentActorPointer->state = MOVING_LAUNCH_BARREL_AIM;
        gCurrentActorPointer->collisionMode = 1;
        gCurrentActorPointer->flags |= 0x400;
        sub->animDelay = 2;
        if (sub->mode == MOVING_LAUNCH_MODE_AUTO_FIRE) {
            sub->launchDelay = 1;
        } else {
            sub->launchDelay = 2;
        }
    }
    switch (gCurrentActorPointer->state) {
    case MOVING_LAUNCH_BARREL_IDLE:
        tagBarrelDespawnOnKongDeselect();
        break;
    case MOVING_LAUNCH_BARREL_AIM:
        gCurrentActorPointer->flags |= 0x8000;
        switch (sub->mode) {
        case MOVING_LAUNCH_MODE_BOB_ABOVE:
        case MOVING_LAUNCH_MODE_BOB:
            if (sub->mode == MOVING_LAUNCH_MODE_BOB_ABOVE) {
                gCurrentActorPointer->y = sinApprox(sub->phase * sub->frequency) * sub->amplitude + (sub->baseY + sub->amplitude);
            } else {
                gCurrentActorPointer->y = sinApprox(sub->phase * sub->frequency) * sub->amplitude + sub->baseY;
            }
            actorAppendMoveTarget3D(gCurrentActorPointer, sub->rider, gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 2, 1);
            viewYaw = gCurrentActorPointer->yaw;
            sub->phase++;
            break;
        case MOVING_LAUNCH_MODE_SPIN:
            gCurrentActorPointer->yaw = (gCurrentActorPointer->yaw + (s32)(sub->frequency * 200.0f)) & 0xFFF;
            viewYaw = (gCurrentActorPointer->yaw + (s32)(sub->frequency * 200.0f)) & 0xFFF;
            break;
        case MOVING_LAUNCH_MODE_SWAY:
            gCurrentActorPointer->yaw = ((s16)(sinApprox(sub->phase * sub->frequency) * ((sub->amplitude * 4096.0f) / 360.0f)) + sub->baseYaw) & 0xFFF;
            sub->phase++;
            viewYaw = ((s16)(sinApprox(sub->phase * sub->frequency) * ((sub->amplitude * 4096.0f) / 360.0f)) + sub->baseYaw) & 0xFFF;
            break;
        case MOVING_LAUNCH_MODE_AUTO_FIRE:
            viewYaw = gCurrentActorPointer->yaw;
            break;
        }
        dirX = mathSinF(viewYaw) * 50.0f;
        dirZ = mathCosF(viewYaw) * 50.0f;
        if (sub->animDelay == 1) {
            controllerAnimLoadStateAsset(gCurrentActorPointer, 0x75);
        }
        if (sub->animDelay) {
            sub->animDelay--;
        }
        if (sub->launchDelay) {
            sub->launchDelay--;
        }
        if (((D_global_asm_807FD610[0].pressedButtons & 0xE000) || sub->mode == MOVING_LAUNCH_MODE_AUTO_FIRE) && sub->launchDelay == 0) {
            PlayerState *riderState;
            playSoundAtActorPosition(gCurrentActorPointer, 0x18, 0xFF, 0x7F, 1);
            riderState = sub->rider->customState;
            controllerAnimFreeStateAsset(gCurrentActorPointer);
            if (!(D_global_asm_807FBB68 & 2)) {
                camSetTargetScaled(riderState->camActor, sub->rider, CAM_MODE_TARGET, 0x800, (sub->mode == MOVING_LAUNCH_MODE_AUTO_FIRE) ? 0x64 : 0x32, 0, 0, 0x1E, 0x14, 0x50, 0.3f);
            }
            gCurrentPlayer->yaw = gCurrentActorPointer->yaw;
            gCurrentPlayer->moveYaw = gCurrentActorPointer->yaw;
            actorAppendCallback(sub->rider, gCurrentActorPointer, ACTOR_CB_SET_VISIBLE, 1, 0, 0);
            actorAppendPlayerLaunch(gCurrentActorPointer, sub->rider, gCurrentActorPointer->yaw, 0.0f, (D_global_asm_807FBB68 & 2) ? 0x1F4 : 0x2BC);
            actorQueueDelayedCallback(gCurrentActorPointer, gCurrentActorPointer, ACTOR_CB_COLLISION_MODE, 2, 0, 0, 0xA);
            effectSetFrameDelay(2);
            effectCreateAtActorBone(&D_global_asm_8071FBC8, 1.6f, gCurrentActorPointer, 1, EFFECT_ANCHOR_ACTOR_BONE);
            gCurrentActorPointer->flags &= ~0x400;
            gCurrentActorPointer->state = MOVING_LAUNCH_BARREL_COOLDOWN;
            gCurrentActorPointer->subState = 0x1E;
        } else {
            cam = ((PlayerState *)sub->rider->customState)->camActor;
            switch (sub->mode) {
            case MOVING_LAUNCH_MODE_BOB_ABOVE:
                camY = sinApprox(sub->phase * sub->frequency) * sub->amplitude + (sub->baseY + sub->amplitude);
                break;
            case MOVING_LAUNCH_MODE_BOB:
                camY = sinApprox(sub->phase * sub->frequency) * sub->amplitude + sub->baseY;
                break;
            default:
                camY = gCurrentActorPointer->y;
                break;
            }
            if (D_global_asm_807FBB68 & 2) {
                forceView = 0;
            } else {
                forceView = 1;
            }
            camSetFixedView(
                cam,
                gCurrentActorPointer->x - dirX / 5.0,
                camY,
                gCurrentActorPointer->z - dirZ / 5.0,
                gCurrentActorPointer->x + dirX,
                camY,
                gCurrentActorPointer->z + dirZ,
                forceView
            );
            if (camIsCutsceneActive() == 0) {
                addActorToTextOverlayRenderArray(playerViewDrawCrosshair, gPlayerPointer, 3);
            }
        }
        break;
    case MOVING_LAUNCH_BARREL_COOLDOWN:
        tagBarrelDespawnOnKongDeselect();
        gCurrentActorPointer->subState--;
        if (gCurrentActorPointer->subState == 0) {
            gCurrentActorPointer->y = sub->baseY;
            sub->phase = (sub->frequency != 0.0) ? 4.71238899230957031 / sub->frequency : 0;
            gCurrentActorPointer->yaw = sub->baseYaw;
            gCurrentActorPointer->state = MOVING_LAUNCH_BARREL_IDLE;
        }
        break;
    case MOVING_LAUNCH_BARREL_HIDDEN:
        for (i = 0; i < D_global_asm_807FBB70.volumeTriggerQueueCount; i++) {
            if (D_global_asm_807FBB70.volumeTriggerQueueOp[i] == 1 && *D_global_asm_807FBB70.volumeTriggerQueueId[i] == 0) {
                gCurrentActorPointer->collisionMode = 2;
                gCurrentActorPointer->state = MOVING_LAUNCH_BARREL_FADE_IN;
            }
        }
        break;
    case MOVING_LAUNCH_BARREL_FADE_IN:
        gCurrentActorPointer->alpha += 10;
        if (gCurrentActorPointer->alpha >= 0xF1) {
            gCurrentActorPointer->flags |= 0x8000;
            gCurrentActorPointer->state = MOVING_LAUNCH_BARREL_IDLE;
        }
        break;
    }
    if (current_map == MAP_KROOL_FIGHT_DONKEY) {
        gCurrentActorPointer->flags |= 0x400;
    }
    guRotateF(gCurrentActorPointer->modelMtx, sub->pitch, 1.0f, 0.0f, 0.0f);
    renderActor(gCurrentActorPointer, 1);
}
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
