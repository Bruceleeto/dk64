// carryObjectUpdate: C from the decomp_dk64 repo (its src/global/9DD70.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
// N64 NON_MATCHING link (tools/nm_link.py): .data at D_global_asm_807503A4
#ifndef NMOFF_carryObjectUpdate
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "sched.h"
#include "proto/boot/3630_string.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/1025E0_gfx_resource.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/5230_frame_timing.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/8CA50_anim_list.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/9DD70.h"
#include "proto/global/AA960_pickup_drops.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/FCCD0_slot_queue.h"

enum TextMarkerPhase {
    TEXT_MARKER_DELAY = 0,
    TEXT_MARKER_SHOW = 1
};


enum TextMarkerFadeStep {
    TEXT_MARKER_FADE_IN = 0,
    TEXT_MARKER_FADE_HOLD = 1,
    TEXT_MARKER_FADE_OUT = 2,
    TEXT_MARKER_FADE_DONE = 3
};


enum PlayerWarpEffectStep {
    PLAYER_WARP_FX_SPIN_UP = 0,
    PLAYER_WARP_FX_ADVANCE_PLAYER = 1,
    PLAYER_WARP_FX_SPIN_DOWN = 2,
    PLAYER_WARP_FX_START_FADE = 3,
    PLAYER_WARP_FX_FADE_OUT = 4
};


enum CarryDropStep {
    CARRY_DROP_THUD_PENDING = 0,
    CARRY_DROP_THUD_DONE = 1
};


enum SagWaveKind {
    SAG_WAVE_BRIDGE = 0,
    SAG_WAVE_LONG_BRIDGE = 1
};
extern s16 sSpotLightRelightDelay;

extern EffectGridAsset D_global_asm_807212C8, D_global_asm_807212B0;
void mathAngleBetweenPoints3D(s16 *pitch, s16 *yaw, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2);


extern u8 D_global_asm_807444FC;

extern PlayerStruct *character_change_array;

extern u8 cc_player_index;

extern Mtx D_2000180;
Gfx *renderSetupSegmentsAndFog(Gfx *glistp, Actor *actor);


extern PlayerState *extra_player_info_pointer;


typedef struct PanSubState {
    /* 0x00 */ PlayerState *player;
    /* 0x04 */ u16 *texture;
    /* 0x08 */ s16 *fadeTextures[2]; // per-frame-buffer copies of texture
    /* 0x10 */ u16 timer;
} PanSubState;
#define PAN_MIN(a, b) (((a) < (b)) ? (a) : (b))

extern Actor *gCurrentActorPointer;
void actorPhotoUpdate(void);
void actorPhotoUpdateEntry(void);
void func_806998E8(void);
void actorBridgeUpdate(void);
void actorLongBridgeUpdate(void);




typedef struct WaveState {
    /* 0x000 */ s16 collapseTimer;
    /* 0x002 */ u8 pad2[2];
    /* 0x004 */ f32 nodeY[28];
    /* 0x074 */ Actor *trackedActors[4];
    /* 0x084 */ f32 trackedPos[4];
    /* 0x094 */ u8 trackedCount;
    /* 0x095 */ u8 pad95[3];
    /* 0x098 */ f32 slotPos[4];
    /* 0x0A8 */ f32 slotAmp[4];
    /* 0x0B8 */ u8 slotPhase[4];
} WaveState;
void actorSagWaveUpdate(u8 numNodes, u8 waveType);
void actorAddNodeForceSlot(f32 forceMagnitude, u8 slotMode);
s32 actorBridgeCheckCollapse(void);



typedef struct {
    f32 sag;
    u8 prevCount;
    u8 pad5[3];
    f32 bounceAmp;
    s32 bounceTimer;
} ProximityState;
void actorSagSingleUpdate(void);


typedef struct {
    s16 delay;
    u8 pad2[2];
    f32 brightness;
} SpotLightState;


typedef struct {
    f32 rampTarget;
    s32 red;
    s32 green;
    s32 blue;
    f32 fovAngleA;
    f32 fovAngleB;
} SpotLightConfig;


extern s32 current_map;
void actorSpotLightUpdate(void);
void actorSpotLightUpdateEntry(void);


extern Actor *gPlayerPointer;

extern s16 gNumberedTargetLifetime;

extern EffectGridAsset D_global_asm_8071FE08;

extern EffectGridAsset gEffectSpriteTargetRing;
void actorNumberedTargetUpdate(void);


extern EffectGridAsset D_global_asm_8071FC58, D_global_asm_8071FC8C, gEffectSpriteSparkleGreen;
void actorPlayerWarpEffectUpdate(void);


extern s16 D_global_asm_80744490;
s32 actorHasCallbackTargetThisFrame(void);



typedef struct CarryObjectState {
    /* 0x00 */ s32 throwFrame;
    /* 0x04 */ f32 homeX;
    /* 0x08 */ f32 homeY;
    /* 0x0C */ f32 homeZ;
    /* 0x10 */ f32 homeScale;
    /* 0x14 */ Actor *holder;
    /* 0x18 */ u8 pad18[4];
    /* 0x1C */ s32 settleTimer;
    /* 0x20 */ f32 holdYaw;
    /* 0x24 */ f32 spinYaw;
    /* 0x28 */ u8 respawns;
    /* 0x29 */ u8 pad29[1];
    /* 0x2A */ u16 spinSpeed;
} CarryObjectState;


typedef struct CarryObjectSpawnData {
    /* 0x00 */ s32 respawns;
    /* 0x04 */ s32 interactionMode;
    /* 0x08 */ s32 flagLockMode; // 1: interactionType 4 once flag 0xFD is set (actorSpawnEffectAndTick)
} CarryObjectSpawnData;


extern s16 D_global_asm_807502D0;

extern f32 D_global_asm_807502E4;

extern EffectGridAsset D_global_asm_80720340;



void carryObjectUpdate(void) {
    CarryObjectState *state;
    f32 mtxA[4][4];
    f32 mtxB[4][4];
    s32 i;
    s32 timedOut;
    s32 particleIdx;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;

    state = gCurrentActorPointer->customState;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        gCurrentActorPointer->arcSpeedCap = 9999;
        gCurrentActorPointer->floorY = 99999.0f;
        actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0);
        if (actorHasActiveMovementFlags(gCurrentActorPointer) != 0) {
            gCurrentActorPointer->collisionMode = 2;
            gCurrentActorPointer->flags2 |= 1;
            gCurrentActorPointer->state = CARRY_OBJECT_DROPPED;
            gCurrentActorPointer->subState = CARRY_DROP_THUD_DONE;
            state->settleTimer = 0x1E;
        }
        state->respawns = ((CarryObjectSpawnData *)gCurrentActorPointer->spawnData)->respawns;
        if (state->respawns != 0) {
            state->homeX = gCurrentActorPointer->x;
            state->homeY = gCurrentActorPointer->y;
            state->homeZ = gCurrentActorPointer->z;
            state->homeScale = gCurrentActorPointer->sub4->scaleX / 0.15;
        }
        if (((CarryObjectSpawnData *)gCurrentActorPointer->spawnData)->interactionMode == 1) {
            gCurrentActorPointer->interactionType = 2;
        } else {
            gCurrentActorPointer->interactionType = 1;
        }
        switch (gCurrentActorPointer->actorType) {
        case ACTOR_CHUNKY_CANNONBALL:
            if (isFlagSet(0x9A, 0) != 0) {
                actorHideAndDisable(gCurrentActorPointer);
            }
            break;
        case ACTOR_CHUNKY_ROCK:
            if (current_map == 0xC3) {
                if (isFlagSet(0x267, 0) != 0) {
                    actorHideAndDisable(gCurrentActorPointer);
                }
            }
            if (current_map == MAP_ANGRY_AZTEC) {
                gCurrentActorPointer->renderFlags |= 0x400;
            }
            break;
        }
        switch (gCurrentActorPointer->actorType) {
        case ACTOR_URN_TYPE_1:
        case ACTOR_URN_TYPE_2:
        case ACTOR_URN_TYPE_3:
        case ACTOR_URN_TYPE_4:
            gCurrentActorPointer->renderFlags |= 0x420;
            break;
        }
    }
    if (D_global_asm_807FBB70.pickupReceived != 0) {
        state->holder = D_global_asm_807FBB70.holderActor;
        gCurrentActorPointer->state = CARRY_OBJECT_HELD;
        actorCallbackMaskDisable(gCurrentActorPointer, 0x8000);
        actorCollisionEventsCancel(state->holder, COLLISION_EVT_MOVE_TARGET);
        gCurrentActorPointer->collisionMode = 0x2C;
    }
    if (D_global_asm_807FBB70.releaseReceived != 0) {
        gCurrentActorPointer->state = CARRY_OBJECT_DROPPED;
        gCurrentActorPointer->subState = CARRY_DROP_THUD_PENDING;
        state->settleTimer = 0x1E;
        gCurrentActorPointer->collisionMode = 0x3C;
        actorCallbackMaskEnable(gCurrentActorPointer, 0x8000);
        if (current_map == MAP_JUNGLE_JAPES && actorListFindIdByActor(gCurrentActorPointer) == 0x17) {
            actorListSetPosByActor(gCurrentActorPointer, gCurrentActorPointer->x, gCurrentActorPointer->floorY, gCurrentActorPointer->z);
        }
    }
    if (current_map == MAP_DK_ISLES && gCurrentActorPointer->actorType == ACTOR_CHUNKY_ROCK &&
        (gCurrentActorPointer->state == CARRY_OBJECT_RESTING || gCurrentActorPointer->state == CARRY_OBJECT_DROPPED)) {
        if (gCurrentActorPointer->x >= 3242.0 && gCurrentActorPointer->z >= 252.0 &&
            gCurrentActorPointer->x <= 3842.0 && gCurrentActorPointer->z <= 852.0) {
            gCurrentActorPointer->state = CARRY_OBJECT_BREAK;
        }
    }
    if (D_global_asm_807FBB70.damaged != 0 || D_global_asm_807FBB70.bossFightPhase == 9) {
        gCurrentActorPointer->state = CARRY_OBJECT_BREAK;
        actorReleaseFromPlayerHold(gCurrentActorPointer);
    }
    if (D_global_asm_807FBB70.launchReceived != 0) {
        gCurrentActorPointer->state = CARRY_OBJECT_THROWN;
        gCurrentActorPointer->collisionMode = 0x3C;
        actorCallbackMaskEnable(gCurrentActorPointer, 0x8000);
        gCurrentActorPointer->yaw = D_global_asm_807FBB70.launchYaw;
        gCurrentActorPointer->moveYaw = D_global_asm_807FBB70.launchYaw;
        gCurrentActorPointer->speedY = D_global_asm_807FBB70.launchSpeedY;
        gCurrentActorPointer->speedXZ = D_global_asm_807FBB70.launchSpeedXZ;
        actorCollisionEventsCancel(state->holder, COLLISION_EVT_MOVE_TARGET);
        if (gCurrentActorPointer->actorType == ACTOR_CHUNKY_CANNONBALL && current_map == MAP_GLOOMY_GALLEON) {
            gCurrentActorPointer->flags |= 0x200000;
            state->throwFrame = D_global_asm_8076A068;
        }
    }
    if (gCurrentActorPointer->actorType == ACTOR_FLOUR_BARREL) {
        if (actorHasActiveMovementFlags(gCurrentActorPointer) != 0) {
            gCurrentActorPointer->flags |= 0x400;
        } else {
            gCurrentActorPointer->flags &= ~0x400;
        }
    }
    actorUpdatePrevContactFlags(gCurrentActorPointer);
    switch (gCurrentActorPointer->actorType) {
    case ACTOR_URN_TYPE_1:
    case ACTOR_URN_TYPE_2:
    case ACTOR_URN_TYPE_3:
    case ACTOR_URN_TYPE_4:
        for (i = 0; i < D_global_asm_807FBB70.volumeTriggerQueueCount; i++) {
            if (D_global_asm_807FBB70.volumeTriggerQueueOp[i] == 1) {
                state->spinSpeed = 0;
                gCurrentActorPointer->state = CARRY_OBJECT_SPIN;
            }
        }
        break;
    }
    switch (gCurrentActorPointer->state) {
    case CARRY_OBJECT_RESTING:
        gCurrentActorPointer->collisionMode = 2;
        gCurrentActorPointer->renderFlags |= 8;
        gCurrentActorPointer->flags |= 0x80000000;
        gCurrentActorPointer->flags2 |= 1;
        if (actorHasCallbackTargetThisFrame() != 0) {
            gCurrentActorPointer->state = CARRY_OBJECT_BREAK;
        }
        break;
    case CARRY_OBJECT_HELD:
        gCurrentActorPointer->flags2 &= ~1;
        gCurrentActorPointer->renderFlags &= ~8;
        gCurrentActorPointer->flags &= ~0x80000000;
        state->holdYaw = (state->holder->yaw / 4095.0) * 360.0;
        break;
    case CARRY_OBJECT_DROPPED:
        gCurrentActorPointer->renderFlags &= ~8;
        gCurrentActorPointer->flags &= ~0x80000000;
        if (state->settleTimer != 0) {
            state->settleTimer--;
        }
        if (state->settleTimer == 0 && (gCurrentActorPointer->contactFlags & 1)) {
            gCurrentActorPointer->state = CARRY_OBJECT_RESTING;
        } else if (actorHasActiveMovementFlags(gCurrentActorPointer) != 0) {
            state->settleTimer = 0x1E;
        }
        if ((gCurrentActorPointer->contactFlags & 1) && gCurrentActorPointer->subState == CARRY_DROP_THUD_PENDING) {
            if (gCurrentActorPointer->actorType == ACTOR_FLOUR_BARREL) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x8B, 0x64, 0x7F, 0x14);
                playSoundAtActorPosition(gCurrentActorPointer, 0x97, 0x64, 0x7F, 0x14);
            } else {
                playSoundAtActorPosition(gCurrentActorPointer, 0x97, 0xFF, 0x7F, 0x14);
            }
            gCurrentActorPointer->subState++;
        }
        gCurrentActorPointer->speedY = -200.0f;
        gCurrentActorPointer->speedXZ = 0.0f;
        gCurrentActorPointer->flags2 |= 1;
        if (actorHasCallbackTargetThisFrame() != 0) {
            gCurrentActorPointer->state = CARRY_OBJECT_BREAK;
        }
        break;
    case CARRY_OBJECT_THROWN:
        gCurrentActorPointer->speedY += D_global_asm_807502E4;
        if (gCurrentActorPointer->speedY < D_global_asm_807502D0) {
            gCurrentActorPointer->speedY = D_global_asm_807502D0;
        }
        timedOut = 0;
        state->spinYaw -= 10.0f;
        if (gCurrentActorPointer->actorType == ACTOR_CHUNKY_CANNONBALL && current_map == MAP_GLOOMY_GALLEON &&
            D_global_asm_8076A068 - state->throwFrame >= 0x5B) {
            timedOut = 1;
        }
        if (timedOut != 0 || (gCurrentActorPointer->hasArcBounds != 0 && actorAngleInArc(gCurrentActorPointer, gCurrentActorPointer->yaw) == 0)) {
            gCurrentActorPointer->state = CARRY_OBJECT_BREAK;
        }
        gCurrentActorPointer->flags2 &= ~1;
        gCurrentActorPointer->renderFlags &= ~8;
        gCurrentActorPointer->flags &= ~0x80000000;
        break;
    case CARRY_OBJECT_BREAK:
        if (gCurrentActorPointer->actorType == ACTOR_CHUNKY_ROCK && state->respawns == 0) {
            switch (actorListFindIdByActor(gCurrentActorPointer)) { // NUMERIC: map placement id of the broken rock (actorListFindIdByActor) picks its reward
            case 0x17:
                if (isFlagSet(0x19, 0) == 0) {
                    actorSpawnNodeEntryScaled(0x2D, gCurrentActorPointer->x, gCurrentActorPointer->y + 10.0f,
                                  gCurrentActorPointer->z, 0, 2, 0x19, 0);
                    playSong(0x14, 1.0f);
                }
                break;
            case 6:
                if (isFlagSet(0x1D, 0) == 0) {
                    actorSpawnNodeEntryScaled(0x6E, gCurrentActorPointer->x, gCurrentActorPointer->y + 10.0f,
                                  gCurrentActorPointer->z, 0, 2, 0x1D, 0);
                }
                break;
            }
        }
        playSoundAtActorPosition(gCurrentActorPointer, 0x162, 0xFF, 0x7F, 0x1E);
        if (state->respawns == 0) {
            deleteActor(gCurrentActorPointer);
        }
        if (D_global_asm_807FBB70.notifyReceived == 0) {
            EffectGridAsset *debrisSprites[2] = { &D_global_asm_807212C8, &D_global_asm_807212B0 };

            for (particleIdx = 0; particleIdx < 8; particleIdx++) {
                offsetX = ((rand() >> 15) % 8191) / 200.0 - 20.0;
                offsetY = ((rand() >> 15) % 8191) / 200.0 - 20.0;
                offsetZ = ((rand() >> 15) % 8191) / 200.0 - 20.0;
                effectSetStartDelay(particleIdx * 2);
                effectSetDepth(1);
                if (particleIdx == 0) {
                    effectSetSpeed(0x100FA);
                    effectSetCallback(effectLightPulseOscillate);
                } else {
                    effectSetCallback(effectSinkBySpeedUpdate);
                    effectSetSpeed(-150 - ((rand() >> 15) % 50));
                }
                drawSpriteAtPosition(&D_global_asm_80720340, 1.6f, gCurrentActorPointer->x + offsetX,
                              gCurrentActorPointer->y + offsetY, gCurrentActorPointer->z + offsetZ);
                if (gCurrentActorPointer->actorType == ACTOR_CHUNKY_ROCK) {
                    offsetX = (2.0f * randomFloat()) - 1.0f;
                    offsetY = (2.0f * randomFloat()) - 1.0f;
                    offsetZ = (2.0f * randomFloat()) - 1.0f;
                    offsetX *= 30.0f;
                    offsetY *= 30.0f;
                    offsetZ *= 30.0f;
                    offsetY += 30.0f;
                    effectSetDepth(1);
                    effectSetDuration(0x3C);
                    effectSetCallback(effectTumbleBounceUpdate);
                    effectSetFrameDelay(2);
                    effectSetSpeed(2);
                    drawSpriteAtPosition(debrisSprites[(rand() >> 15) % 2],
                                  randomFloat() * 0.5 + 0.2,
                                  gCurrentActorPointer->x + offsetX, gCurrentActorPointer->y + offsetY,
                                  gCurrentActorPointer->z + offsetZ);
                }
            }
            camStartShake(((PlayerState *)gPlayerPointer->customState)->camActor, 0x14, 0xF);
        }
        if (state->respawns != 0) {
            gCurrentActorPointer->state = CARRY_OBJECT_AWAIT_RESPAWN;
            gCurrentActorPointer->callbackMask = 0;
            gCurrentActorPointer->collisionMode = 1;
            gCurrentActorPointer->flags &= ~4;
        }
        break;
    case CARRY_OBJECT_SPIN:
        gCurrentActorPointer->renderFlags &= ~8;
        gCurrentActorPointer->flags &= ~0x80000000;
        gCurrentActorPointer->flags2 &= ~1;
        state->spinSpeed += 2;
        if (state->spinSpeed > 250) {
            state->spinSpeed = 250;
        }
        if (gCurrentActorPointer->soundSlots[0] == -1) {
            sfxPlayActorSound(gCurrentActorPointer, 0x11A, 0x64, 1, 0, 0x64, 1.0f, 0);
        } else {
            sfxSetVolumeAndPan(gCurrentActorPointer->soundSlots[0],
                               state->spinSpeed / 400.0 + 0.5, 2.0f);
        }
        createLight(gCurrentActorPointer->x, gCurrentActorPointer->y + 30.0f, gCurrentActorPointer->z,
                 0, 0.0f, 0.0, (state->spinSpeed / 250.0) * 100.0, LIGHT_POINT, 0xFF, 0xFF, 0);
        gCurrentActorPointer->yaw += state->spinSpeed;
        gCurrentActorPointer->y = gCurrentActorPointer->floorY;
        break;
    case CARRY_OBJECT_AWAIT_RESPAWN:
        if ((gPlayerPointer->z - state->homeZ) * (gPlayerPointer->z - state->homeZ) +
            ((gPlayerPointer->x - state->homeX) * (gPlayerPointer->x - state->homeX) +
             (gPlayerPointer->y - state->homeY) * (gPlayerPointer->y - state->homeY)) > 2500.0f) {
            s32 pad[6];
            s32 spawnArgs[2];

            spawnArgs[0] = state->respawns;
            if (gCurrentActorPointer->interactionType == 2) {
                spawnArgs[1] = 1;
            } else {
                spawnArgs[1] = 0;
            }
            actorListSpawnNodeEntry(gCurrentActorPointer->actorType, state->homeX, state->homeY,
                                    state->homeZ, 0, state->homeScale, NULL, spawnArgs);
            deleteActor(gCurrentActorPointer);
        }
        break;
    case CARRY_OBJECT_HIDDEN:
        break;
    }
    if (gCurrentActorPointer->state == CARRY_OBJECT_DROPPED || gCurrentActorPointer->state == CARRY_OBJECT_THROWN) {
        gCurrentActorPointer->moveYaw = gCurrentActorPointer->yaw;
        actorApplyVelocity(gCurrentActorPointer);
        actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0);
        if (gCurrentActorPointer->state == CARRY_OBJECT_THROWN && (gCurrentActorPointer->contactFlags & 1) && !(gCurrentActorPointer->prevContactFlags & 1)) {
            gCurrentActorPointer->state = CARRY_OBJECT_BREAK;
        }
        if (gCurrentActorPointer->state == CARRY_OBJECT_DROPPED && (gCurrentActorPointer->contactFlags & 4)) {
            gCurrentActorPointer->state = CARRY_OBJECT_BREAK;
        }
        gCurrentActorPointer->floorSlopeYaw = 0x3FF;
        gCurrentActorPointer->floorSlopePitch = 0x3FF;
    } else {
        gCurrentActorPointer->attachMode = 0;
        gCurrentActorPointer->contactFlags &= ~0x408;
    }
    switch (current_map) {
    case MAP_ANGRY_AZTEC:
    case 0x71:
    case MAP_CRYSTAL_CAVES_LOBBY:
        if (gCurrentActorPointer->actorType == ACTOR_CHUNKY_ROCK) {
            if (gCurrentActorPointer->attachMode == 1) {
                gCurrentActorPointer->flags |= 0x200000;
            } else {
                gCurrentActorPointer->flags &= ~0x200000;
            }
        }
        break;
    }
    if (gCurrentActorPointer->state != CARRY_OBJECT_HIDDEN) {
        billboardSubmit(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0x14, 0x14, 1, 0x64, 0x78, 0, 1.0f);
    }
    guScaleF(mtxA, gCurrentActorPointer->sub4->scaleX, gCurrentActorPointer->sub4->scaleY, gCurrentActorPointer->sub4->scaleZ);
    guRotateF(mtxB, state->spinYaw, 0.0, 1.0f, 0.0);
    guMtxCatF(mtxA, mtxB, mtxA);
    guRotateF(mtxB, (gCurrentActorPointer->yaw / 4095.0) * 360.0, 0.0, 1.0f, 0.0);
    guMtxCatF(mtxA, mtxB, mtxA);
    guRotateF(mtxB, 0.0 - D_global_asm_807FBB70.heldAlignPitch, 1.0f, 0.0, 0.0);
    guMtxCatF(mtxA, mtxB, mtxA);
    guRotateF(mtxB, (state->holdYaw + 90.0f) - D_global_asm_807FBB70.heldAlignYaw, 0.0, 1.0f, 0.0);
    guMtxCatF(mtxA, mtxB, mtxA);
    if (gCurrentActorPointer->state == CARRY_OBJECT_THROWN) {
        if (gCurrentActorPointer->floorSlopePitch < 1000) {
            guRotateF(mtxB, -((gCurrentActorPointer->floorSlopeYaw / 4095.0) * 360.0),
                      0.0, 1.0f, 0.0);
            guMtxCatF(mtxA, mtxB, mtxA);
        }
        guRotateF(mtxB, 90.0 - (gCurrentActorPointer->floorSlopePitch / 4095.0) * 360.0, 1.0f, 0.0, 0.0);
        guMtxCatF(mtxA, mtxB, mtxA);
        if (gCurrentActorPointer->floorSlopePitch < 1000) {
            guRotateF(mtxB, (gCurrentActorPointer->floorSlopeYaw / 4095.0) * 360.0,
                      0.0, 1.0f, 0.0);
            guMtxCatF(mtxA, mtxB, mtxA);
        }
    }
    guTranslateF(mtxB, gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z);
    guMtxCatF(mtxA, mtxB, gCurrentActorPointer->modelMtx);
}
void carryObjectUpdateScaled(void);
void actorSpawnEffectAndTick(void);
void carryObjectUpdateWithDrawDistance(void);
void actorUrnType1Update(void);
void actorUrnType2Update(void);
void actorUrnType3Update(void);
void actorUrnType4Update(void);
void actorChunkyCannonballUpdate(void);


typedef struct TextMarkerState {
    /* 0x0 */ u8 *text;
    /* 0x4 */ u16 startDelay;  // frames before the fade-in starts
    /* 0x6 */ u16 holdTime;    // frames shown at full alpha
    /* 0x8 */ u8 fadeInStep;   // alpha added per frame
    /* 0x9 */ u8 fadeOutStep;  // alpha removed per frame
    /* 0xA */ u8 resourceId;   // gfxResourceCreate handle (fontStyle & 0x80)
} TextMarkerState;


extern Actor *gLastSpawnedActor;
void textSpawnMarker(u8 fontStyle, s16 x, s16 y, u8 *textStr, u16 startDelay, u16 holdTime, u8 fadeInStep, u8 fadeOutStep);


extern u8 cc_number_of_players;
void textSpawnMarkerChecked(u8 fontStyle, s16 x, s16 y, u8 *textStr, u16 startDelay, u16 holdTime, u8 fadeInStep, u8 fadeOutStep);
Gfx *renderAppendScaledMatrix(Gfx *glistp, Actor *actor, s16 xOffset, f32 scale);


extern Gfx D_1000118;


extern void *D_global_asm_8074E880[];
Gfx *textMarkerRenderString(Gfx *gfx, Actor *actor);
Gfx *textMarkerRender(Gfx *gfx, Actor *actor);
void textMarkerUpdate(void);
void textCopyGlyphBlock(s32 *dst, s32 *src, u8 rowWidth);
void *textBuildDigitNode(u8 baseFont, void *nodeBuffer, u8 nodeSlot, u8 digit, u8 glyphWidth);


extern u8 D_global_asm_8076A0AB;

extern u16 gLevelCollectibleCounts[];

extern u16 gWorldBananaDeliveryGoals[];
void textUpdateThreeDigitCounter(void);
void textUpdateTwoDigitCounter(void);
void actorUpdateModelMatrixOnly(void);
void actorPlaySoundAndFinish(void);



extern s8 gCsHintIndex;

extern s8 gCsHintFinished;
void actorHintTextUpdate(void);

#endif
