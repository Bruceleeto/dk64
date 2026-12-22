// transformBarrelUpdate: C from the decomp_dk64 repo (its src/global/80150_barrels.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_transformBarrelUpdate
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



void transformBarrelUpdate(void) {
    TransformBarrelState *state;
    f32 nodeX;
    f32 nodeY;
    f32 nodeZ;
    PlayerState *playerState;
    s32 listId;
    s16 i;
    s16 entry;
    s16 entryCount = sizeof(D_global_asm_8074E7BC) / sizeof(D_global_asm_8074E7BC[0]);
    u8 found;
    Actor *player;
    PlayerState *activePlayerState;
    u8 hide;
    s16 channel;
    PlayerState *riderState;

    state = gCurrentActorPointer->customState;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        entry = 0;
        found = 0;
        listId = actorListFindIdByActor(gCurrentActorPointer);
        state->refillCount = 0;
        do {
            if (current_map == D_global_asm_8074E7BC[entry].map && listId == D_global_asm_8074E7BC[entry].listId) {
                found = 1;
                state->refillCount = D_global_asm_8074E7BC[entry].count;
            } else {
                entry++;
            }
        } while (!found && entry < entryCount);

        if (*(s32 *)gCurrentActorPointer->spawnData == 1) {
            if (tagBarrelIsSpecial(gCurrentActorPointer) == 0) {
                gCurrentActorPointer->state = TRANSFORM_BARREL_HIDDEN;
                gCurrentActorPointer->collisionMode = 1;
                gCurrentActorPointer->flags &= ~0x8000;
                gCurrentActorPointer->alpha = 0;
            }
        }
        gCurrentActorPointer->floorY = gCurrentActorPointer->y;
        actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0.0f);
        gCurrentActorPointer->flags |= 2;
        state->scale = gCurrentActorPointer->sub4->scaleY;
        state->baseScale = gCurrentActorPointer->sub4->scaleY;
        state->wobbleFrame = 0;
        state->spinSpeed = 0;
        state->baseY = gCurrentActorPointer->y;
        if (gCurrentActorPointer->actorType == ACTOR_RAMBI_CRATE || gCurrentActorPointer->actorType == ACTOR_ENGUARDE_CRATE) {
            state->setsFlag = ((s32 *)gCurrentActorPointer->spawnData)[1];
        }
    }
    actorUpdatePrevContactFlags(gCurrentActorPointer);

    if (gCurrentActorPointer->state == TRANSFORM_BARREL_IDLE && D_global_asm_807FBB70.bossFightPhase == 4) {
        playerState = gPlayerPointer->customState;

        sfxStopChannel(0x6B, 1);
        if (gCurrentActorPointer->actorType != ACTOR_DRAGON_CHUNKY_SIZE_BARREL) {
            playSong(0xF, 1.0f);
        }
        if (state->setsFlag != 0) {
            s32 flag = -1;

            if (gCurrentActorPointer->actorType == ACTOR_RAMBI_CRATE) {
                flag = 0xF;
            } else if (gCurrentActorPointer->actorType == ACTOR_ENGUARDE_CRATE) {
                flag = 0x10;
            }
            if (flag >= 0) {
                setFlag(flag, 1, 1);
            }
            playerState->canRevertTransform = 1;
        }
        if (D_global_asm_807FBB68 & 2) {
            state->timer = 0x1E;
        } else {
            switch (gCurrentActorPointer->actorType) {
            case ACTOR_DRAGON_CHUNKY_SIZE_BARREL:
                state->timer = 0x32;
                break;
            case ACTOR_LANKY_SPEED_BARREL:
                state->timer = 0x1E;
                break;
            default:
                state->timer = 0x64;
                break;
            }
        }
        if (state->refillCount != 0) {
            s32 queued = slotQueueGetValue(5, playerState->playerIndex);
            s32 step = slotQueueGetCountStep(5) * state->refillCount;

            if (queued < step) {
                changeCollectableCount(SLOT_ABILITY_ENERGY, playerState->playerIndex, step - queued);
            }
        }
        gCurrentActorPointer->state = TRANSFORM_BARREL_WOBBLE;
        gCurrentActorPointer->collisionMode = 1;
        state->player = D_global_asm_807FBB70.targetActor;
        gCurrentActorPointer->flags |= 0x200000;
        if (!(D_global_asm_807FBB64 & 0x2000)) {
            if (state->player->collisionFlags & 1) {
                riderState = state->player->customState;

                if (riderState->actor != NULL) {
                    deleteActor(riderState->actor);
                    riderState->actor = NULL;
                    camSetFollowMode(riderState->camActor);
                }
            }
        }
        state->player->collisionMode = 1;
    }

    if (gCurrentActorPointer->state < 0x14) {
        s32 itemCount = 0;
        s32 allowed = 0;

        if (current_character_index[0] < 5) {
            itemCount = D_global_asm_807FC950[0].kong[current_character_index[0]].moveLevel;
        }
        player = gPlayerPointer;
        if (player->actorType == ACTOR_PLAYER_TINY && gCurrentActorPointer->actorType == ACTOR_TINY_SIZE_BARREL && itemCount > 0) {
            allowed = 1;
        }
        if (player->actorType == ACTOR_PLAYER_CHUNKY && gCurrentActorPointer->actorType == ACTOR_CHUNKY_SIZE_BARREL && itemCount > 0) {
            allowed = 1;
        }
        if (player->actorType == ACTOR_PLAYER_CHUNKY && gCurrentActorPointer->actorType == ACTOR_DRAGON_CHUNKY_SIZE_BARREL && itemCount > 0) {
            allowed = 1;
        }
        if (player->actorType == ACTOR_PLAYER_LANKY && gCurrentActorPointer->actorType == ACTOR_LANKY_SPEED_BARREL && itemCount >= 3) {
            allowed = 1;
        }
        if (player->actorType == ACTOR_PLAYER_DONKEY && gCurrentActorPointer->actorType == ACTOR_DK_INVINCIBILITY_BARREL && itemCount >= 2) {
            allowed = 1;
        }
        if (player->actorType == ACTOR_PLAYER_LANKY && gCurrentActorPointer->actorType == ACTOR_ENGUARDE_CRATE) {
            allowed = 1;
        }
        if (gCurrentActorPointer->actorType == ACTOR_RAMBI_CRATE) {
            allowed = 1;
        }
        if (gCurrentActorPointer->actorType == ACTOR_BOAT_CRATE && player->actorType == ACTOR_PLAYER_ENGUARDE) {
            activePlayerState = player->customState;
            if (activePlayerState->actor == NULL) {
                allowed = 1;
            }
        }
        if (allowed != 0) {
            gCurrentActorPointer->flags |= 0x8000;
            *(u16 *)&gCurrentActorPointer->interactionType = 1; // FAKE: unsigned u16 store keeps constant 1 out of the hoisted-constant web
        } else {
            gCurrentActorPointer->flags &= ~0x8000;
            gCurrentActorPointer->alpha = 0x78;
            gCurrentActorPointer->interactionType = 2;
        }
    } else {
        gCurrentActorPointer->interactionType = 1;
    }
    if (extra_player_info_pointer->barrelCooldown != 0) {
        gCurrentActorPointer->interactionType = 2;
    }

    switch (gCurrentActorPointer->state) {
    case TRANSFORM_BARREL_IDLE:
        if (gCurrentActorPointer->actorType != ACTOR_RAMBI_CRATE && gCurrentActorPointer->actorType != ACTOR_ENGUARDE_CRATE && gCurrentActorPointer->actorType != ACTOR_BOAT_CRATE) {
            animSetSpeed(gCurrentActorPointer, 0, 0.5f);
            animSetLoopMode(gCurrentActorPointer, 0, 0);
            animSetEndFrame(gCurrentActorPointer, 0, 9);
            animSetLoopLimit(gCurrentActorPointer, 0, 0x32);
        }
        break;

    case TRANSFORM_BARREL_WOBBLE:
        if (state->timer < 0x1E) {
            switch (gCurrentActorPointer->actorType) {
            case ACTOR_CHUNKY_SIZE_BARREL:
            case ACTOR_DRAGON_CHUNKY_SIZE_BARREL:
                state->scale += (gCurrentActorPointer->actorType == ACTOR_CHUNKY_SIZE_BARREL) ? 0.004 : 0.008;
                gCurrentActorPointer->y += 0.6;
                if ((gCurrentActorPointer->y - state->baseY) > 25.0f) {
                    gCurrentActorPointer->y = state->baseY + 25.0f;
                }
                break;
            case ACTOR_TINY_SIZE_BARREL:
                state->scale -= 0.001;
                gCurrentActorPointer->y += 0.6;
                if ((gCurrentActorPointer->y - state->baseY) > 25.0f) {
                    gCurrentActorPointer->y = state->baseY + 25.0f;
                }
                break;
            case ACTOR_RAMBI_CRATE:
            case ACTOR_ENGUARDE_CRATE:
            case ACTOR_BOAT_CRATE:
                state->scale += 0.006;
                break;
            }
        }
        gCurrentActorPointer->sub4->scaleX = sinApprox(state->wobbleFrame * 0.11) * 0.1 + state->scale;
        gCurrentActorPointer->sub4->scaleY = sinApprox(state->wobbleFrame * 0.2352) * 0.1 + state->scale;
        gCurrentActorPointer->sub4->scaleZ = sinApprox(state->wobbleFrame * 0.176) * 0.1 + state->scale;
        state->wobbleFrame++;
        if (gCurrentActorPointer->actorType != ACTOR_RAMBI_CRATE && gCurrentActorPointer->actorType != ACTOR_ENGUARDE_CRATE && gCurrentActorPointer->actorType != ACTOR_BOAT_CRATE) {
            gCurrentActorPointer->yaw += state->spinSpeed;
            state->spinSpeed += 10;
            if (state->spinSpeed >= 0x65) {
                state->spinSpeed = 0x64;
            }
        }
        actorAppendMoveTarget3D(gCurrentActorPointer, state->player, gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 2, 1);
        state->timer--;
        if (state->timer == 0) {
            state->timer = 0xC;
            gCurrentActorPointer->state = TRANSFORM_BARREL_PAUSE;
            if (gCurrentActorPointer->actorType != ACTOR_RAMBI_CRATE && gCurrentActorPointer->actorType != ACTOR_ENGUARDE_CRATE && current_map != MAP_CRYSTAL_CAVES_RACE && !(D_global_asm_807FBB64 & 1)) {
                slotQueueUpdate(SLOT_ABILITY_ENERGY, 1, 0);
            }
        }
        break;

    case TRANSFORM_BARREL_PAUSE:
        state->timer--;
        if (state->timer == 0) {
            gCurrentActorPointer->state = TRANSFORM_BARREL_BURST;
        }
        break;

    case TRANSFORM_BARREL_BURST: {
        s16 sound = 0;
        switch (gCurrentActorPointer->actorType) {
        case ACTOR_TINY_SIZE_BARREL:
            sound = 0x10;
            playSound(0x1A5, 0x58EF, 63.0f, 1.0f, 0, 0);
            break;
        case ACTOR_CHUNKY_SIZE_BARREL:
            sound = 0x11;
            playSound(0xC7, 0x7FFF, 63.0f, 1.0f, 0, 0);
            break;
        case ACTOR_RAMBI_CRATE:
            sound = 0x24;
            playSound(0x2EC, 0x7FFF, 63.0f, 1.0f, 0, 0);
            global_properties_bitfield |= 0x400;
            break;
        case ACTOR_DK_INVINCIBILITY_BARREL:
            sound = 0x47;
            break;
        case ACTOR_LANKY_SPEED_BARREL:
            sound = 0x49;
            break;
        case ACTOR_ENGUARDE_CRATE:
            sound = 0x7C;
            global_properties_bitfield |= 0x400;
            break;
        }
        if (sound != 0 && !(D_global_asm_807FBB68 & 2)) {
            switch (current_map) {
            case 3:
            case MAP_HIDEOUT_HELM:
            case MAP_CRYSTAL_CAVES_RACE:
            case 0xD1:
                break;
            default:
                playSong(sound, 1.0f);
                break;
            }
        }
        playSoundAtActorPosition(gCurrentActorPointer, 0x9C, 0xFF, 0x7F, 0);
        playSoundAtActorPosition(gCurrentActorPointer, 0x9D, 0xFF, 0x7F, 0);
        if (gCurrentActorPointer->actorType != ACTOR_RAMBI_CRATE && gCurrentActorPointer->actorType != ACTOR_ENGUARDE_CRATE && gCurrentActorPointer->actorType != ACTOR_BOAT_CRATE) {
            animResetEndFrame(gCurrentActorPointer, 0);
            animSetFrameAndSubframe(gCurrentActorPointer, 0, 0xA, 0.0f);
        }
        getBonePosition(gCurrentActorPointer, 1, &nodeX, &nodeY, &nodeZ);
        actorAppendCallback(state->player, gCurrentActorPointer, ACTOR_CB_SET_VISIBLE, 1, 0, NULL);
        {
            s16 angle;
            if (gCurrentActorPointer->actorType == ACTOR_RAMBI_CRATE) {
                angle = character_change_array->camYawInt & 0xFFF;
            } else {
                angle = state->player->yaw;
            }
            actorAppendPlayerLaunch(gCurrentActorPointer, state->player, angle, -40.0f, 0);
        }
        actorSetInteractionTimer(state->player);
        tagBarrelDespawnEffects();
        gCurrentActorPointer->state = TRANSFORM_BARREL_EFFECT_ACTIVE;
        if (gCurrentActorPointer->actorType == ACTOR_DK_INVINCIBILITY_BARREL) {
            playSound(0x231, 0x58EF, 63.0f, 1.0f, 0, 0);
        }
        if (gCurrentActorPointer->actorType == ACTOR_LANKY_SPEED_BARREL) {
            playSound(0xD4, 0x58EF, 63.0f, 1.0f, 0, 0);
        }
        break;
    }

    case TRANSFORM_BARREL_EFFECT_ACTIVE: {
        playerState = state->player->customState;
        hide = 0;

        switch (gCurrentActorPointer->actorType) {
        case ACTOR_CHUNKY_SIZE_BARREL:
        case ACTOR_TINY_SIZE_BARREL:
        case ACTOR_DRAGON_CHUNKY_SIZE_BARREL:
            if (character_change_array[playerState->playerIndex].sizeMode != PLAYER_SIZE_NORMAL) {
                hide = 1;
            }
            break;
        case ACTOR_DK_INVINCIBILITY_BARREL:
            if (playerState->stateFlags & 0x10) {
                hide = 1;
            }
            break;
        case ACTOR_LANKY_SPEED_BARREL:
            if (playerState->stateFlags & 0x20) {
                hide = 1;
            }
            break;
        case ACTOR_RAMBI_CRATE:
            if (gPlayerPointer->actorType == ACTOR_PLAYER_RAMBI) {
                hide = 1;
            }
            break;
        case ACTOR_ENGUARDE_CRATE:
            if (gPlayerPointer->actorType == ACTOR_PLAYER_ENGUARDE) {
                hide = 1;
            }
            break;
        case ACTOR_BOAT_CRATE:
            if (playerState->actor != NULL) {
                hide = 1;
            }
            break;
        }

        if (hide != 0) {
            gCurrentActorPointer->flags &= ~0x8000;
            gCurrentActorPointer->alpha = 0;
        } else {
            global_properties_bitfield &= ~0x400;
            if (gCurrentActorPointer->actorType != ACTOR_DRAGON_CHUNKY_SIZE_BARREL) {
                channel = 0;
                switch (gCurrentActorPointer->actorType) {
                case ACTOR_LANKY_SPEED_BARREL:
                    channel = 0x49;
                    break;
                case ACTOR_ENGUARDE_CRATE:
                    channel = 0x7C;
                    break;
                case ACTOR_DK_INVINCIBILITY_BARREL:
                    channel = 0x47;
                    break;
                case ACTOR_RAMBI_CRATE:
                    channel = 0x24;
                    break;
                case ACTOR_CHUNKY_SIZE_BARREL:
                    channel = 0x11;
                    break;
                case ACTOR_TINY_SIZE_BARREL:
                    channel = 0x10;
                    break;
                }
                sfxStopChannel(channel, 0);
                playSong(0xF, 1.0f);
            }
            gCurrentActorPointer->state = TRANSFORM_BARREL_RESPAWN_DELAY;
            if ((D_global_asm_807FBB68 & 2) && gCurrentActorPointer->actorType == ACTOR_CHUNKY_SIZE_BARREL) {
                state->timer = 1;
            } else {
                state->timer = 0x5A;
            }
        }
        break;
    }

    case TRANSFORM_BARREL_RESPAWN_DELAY:
        gCurrentActorPointer->flags &= ~0x8000;
        gCurrentActorPointer->alpha = 0;
        state->timer--;
        if (state->timer == 0) {
            if (current_map == MAP_KROOL_FIGHT_TINY) {
                tagBarrelTriggerRecoil();
            } else {
                tagBarrelResetMovement();
            }
            if (gCurrentActorPointer->actorType != ACTOR_RAMBI_CRATE && gCurrentActorPointer->actorType != ACTOR_ENGUARDE_CRATE) {
                slotQueueCancel(SLOT_ABILITY_ENERGY, 0);
            }
            if (gCurrentActorPointer->actorType == ACTOR_DRAGON_CHUNKY_SIZE_BARREL) {
                deleteActor(gCurrentActorPointer);
            }
        }
        break;

    case TRANSFORM_BARREL_HIDDEN:
        for (i = 0; i < D_global_asm_807FBB70.volumeTriggerQueueCount; i++) {
            if (D_global_asm_807FBB70.volumeTriggerQueueOp[i] == 1 && *D_global_asm_807FBB70.volumeTriggerQueueId[i] != 0xFF) {
                gCurrentActorPointer->collisionMode = 2;
                gCurrentActorPointer->state = TRANSFORM_BARREL_FADE_IN;
            }
        }
        break;

    case TRANSFORM_BARREL_FADE_IN:
        gCurrentActorPointer->alpha += 10;
        if (gCurrentActorPointer->alpha >= 0xF1) {
            gCurrentActorPointer->flags |= 0x8000;
            gCurrentActorPointer->state = TRANSFORM_BARREL_IDLE;
        }
        break;
    }

    billboardSubmit(gCurrentActorPointer, 0x3C8, 0x40, 0x40, gCurrentActorPointer->sub4->scaleX * 100.0f, gCurrentActorPointer->sub4->scaleZ * 100.0f, 1, 0x64, gCurrentActorPointer->alpha * 0.5, 0, 1.0f);
    renderActor(gCurrentActorPointer, 0);
}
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
