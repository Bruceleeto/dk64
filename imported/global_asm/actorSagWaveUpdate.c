// actorSagWaveUpdate: C from the decomp_dk64 repo (its src/global/9DD70.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorSagWaveUpdate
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



void actorSagWaveUpdate(u8 numNodes, u8 waveType) {
    s32 pad[3];
    f32 wave;
    f32 posOffsets[28]; // numNodes is 8 or 28 (actorBridgeUpdate, actorLongBridgeUpdate)
    f32 nodeForces[26]; // too small for 28 nodes: [26]/[27] land on posOffsets[0]/[1], as in the target (bases sp+0xC0/sp+0x128)
    f32 waveForce;
    WaveState *state;
    s32 i;
    s32 j;
    u8 found;
    f32 dist;

    state = gCurrentActorPointer->customState;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        gCurrentActorPointer->sub4->boneOffsets = malloc((numNodes + 1) * sizeof(BoneVector));
        for (i = 0; i < numNodes; i++) {
            gCurrentActorPointer->sub4->boneOffsets[i].bone = i;
            if (i != numNodes - 1) {
                gCurrentActorPointer->sub4->boneOffsets[i].lastBone = i + 1;
            } else {
                gCurrentActorPointer->sub4->boneOffsets[i].lastBone = 0xFF;
            }
            gCurrentActorPointer->sub4->boneOffsets[i].x = 0.0f;
            gCurrentActorPointer->sub4->boneOffsets[i].z = 0.0f;
            gCurrentActorPointer->sub4->boneOffsets[i].y = 0.0f;
        }
        gCurrentActorPointer->sub4->boneOffsets[numNodes].bone = 0xFF;
        for (i = 0; i < numNodes; i++) {
            state->nodeY[i] = 0.0f;
        }
        state->collapseTimer = -1;
        state->trackedCount = 0;
        for (i = 0; i < 4; i++) {
            state->slotPhase[i] = 0;
        }
    }
    if (actorBridgeCheckCollapse() && state->collapseTimer == -1) {
        state->collapseTimer = 10;
    }
    if (state->collapseTimer > 0) {
        state->collapseTimer--;
    }
    if (state->collapseTimer == 0) {
        controllerAnimSetStateIfChanged(gCurrentActorPointer, 0x403, 0, 1.0f);
        scriptSetActorRampTarget(gCurrentActorPointer, 4.0f, 1.0f);
        state->collapseTimer = -2;
    }
    for (i = 0; i < numNodes; i++) {
        posOffsets[i] = 0.0f;
        nodeForces[i] = 0.0f;
    }
    for (i = 0; i < D_global_asm_807FBB70.riderCount; i++) {
        found = 0;
        j = 0;
        while (j < state->trackedCount && !found) {
            if (state->trackedActors[j] == D_global_asm_807FBB70.riderActors[i]) {
                found = 1;
            } else {
                j++;
            }
        }
        if (!found) {
            switch (waveType) {
            case SAG_WAVE_BRIDGE:
                actorAddNodeForceSlot(D_global_asm_807FBB70.riderPoints[i][2], waveType);
                break;
            case SAG_WAVE_LONG_BRIDGE:
                actorAddNodeForceSlot(D_global_asm_807FBB70.riderPoints[i][0], waveType);
                break;
            }
        }
    }
    for (i = 0; i < state->trackedCount; i++) {
        found = 0;
        j = 0;
        while (j < D_global_asm_807FBB70.riderCount && !found) {
            if (state->trackedActors[i] == D_global_asm_807FBB70.riderActors[j]) {
                found = 1;
            } else {
                j++;
            }
        }
        if (!found) {
            actorAddNodeForceSlot(state->trackedPos[i], waveType);
        }
    }
    memcpy(state->trackedActors, D_global_asm_807FBB70.riderActors, sizeof(state->trackedActors));
    state->trackedCount = D_global_asm_807FBB70.riderCount;
    for (i = 0; i < state->trackedCount; i++) {
        switch (waveType) {
        case SAG_WAVE_BRIDGE:
            state->trackedPos[i] = D_global_asm_807FBB70.riderPoints[i][2];
            break;
        case SAG_WAVE_LONG_BRIDGE: // z again, unlike the x point type 1 uses elsewhere: the target loads riderPoints[i][2] here too (0xebc)
            state->trackedPos[i] = D_global_asm_807FBB70.riderPoints[i][2];
            break;
        }
    }
    for (i = 0; i < D_global_asm_807FBB70.riderCount; i++) {
        switch (waveType) {
        case SAG_WAVE_BRIDGE:
            if (D_global_asm_807FBB70.riderPoints[i][2] / 843.0 > 0) {
                waveForce = D_global_asm_807FBB70.riderPoints[i][2] / 843.0;
            } else {
                waveForce = -(D_global_asm_807FBB70.riderPoints[i][2] / 843.0);
            }
            break;
        case SAG_WAVE_LONG_BRIDGE:
            if (D_global_asm_807FBB70.riderPoints[i][0] / 480.0 > 0) {
                waveForce = D_global_asm_807FBB70.riderPoints[i][0] / 480.0;
            } else {
                waveForce = -(D_global_asm_807FBB70.riderPoints[i][0] / 480.0);
            }
            break;
        }
        for (j = 0; j < numNodes; j++) {
            if (waveForce < j) {
                dist = j - waveForce;
            } else {
                dist = -(j - waveForce);
            }
            switch (waveType) {
            case SAG_WAVE_BRIDGE:
                dist = 3.0 - dist;
                if (dist < 0.0) {
                    dist = 0.0f;
                }
                posOffsets[j] -= 45.0f * dist;
                break;
            case SAG_WAVE_LONG_BRIDGE:
                dist = 7.0 - dist;
                if (dist < 0.0) {
                    dist = 0.0f;
                }
                posOffsets[j] -= 70.0f * dist;
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (state->slotPhase[i] != 0) {
            for (j = 0; j < numNodes; j++) {
                if (state->slotPos[i] < j) {
                    dist = j - state->slotPos[i];
                } else {
                    dist = -(j - state->slotPos[i]);
                }
                dist = 3.0 - dist;
                if (dist < 0.0) {
                    dist = 0.0f;
                }
                wave = sinApprox(state->slotPhase[i] * 0.5);
                nodeForces[j] += dist * state->slotAmp[i] * wave;
            }
            state->slotAmp[i] -= state->slotAmp[i] / 20.0;
            if (state->slotAmp[i] < 0.5) {
                state->slotPhase[i] = 0;
            } else {
                state->slotPhase[i]++;
            }
        }
    }
    for (i = 0; i < numNodes; i++) {
        if (state->nodeY[i] < posOffsets[i]) {
            switch (waveType) {
            case SAG_WAVE_BRIDGE:
                state->nodeY[i] += (posOffsets[i] - state->nodeY[i]) / 4.0;
                break;
            case SAG_WAVE_LONG_BRIDGE:
                state->nodeY[i] += (posOffsets[i] - state->nodeY[i]) / 15.0;
                break;
            }
            if (posOffsets[i] < state->nodeY[i]) {
                state->nodeY[i] = posOffsets[i];
            }
        }
        if (posOffsets[i] < state->nodeY[i]) {
            switch (waveType) {
            case SAG_WAVE_BRIDGE:
                state->nodeY[i] -= (state->nodeY[i] - posOffsets[i]) / 2.0;
                break;
            case SAG_WAVE_LONG_BRIDGE:
                state->nodeY[i] -= (state->nodeY[i] - posOffsets[i]) / 8.0;
                break;
            }
            if (state->nodeY[i] < posOffsets[i]) {
                state->nodeY[i] = posOffsets[i];
            }
        }
        gCurrentActorPointer->sub4->boneOffsets[i].y = state->nodeY[i] + nodeForces[i];
    }
    gCurrentActorPointer->sub4->boneOffsets[0].y = 0.0f;
    gCurrentActorPointer->sub4->boneOffsets[numNodes - 1].y = 0.0f;
    renderActor(gCurrentActorPointer, 0);
}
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
void carryObjectUpdate(void);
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
