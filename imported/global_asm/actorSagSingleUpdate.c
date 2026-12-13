// actorSagSingleUpdate: C from the decomp_dk64 repo (its src/global/9DD70.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorSagSingleUpdate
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







void actorSagSingleUpdate(void) {
    ProximityState *state;
    f32 acc;
    f32 dist;
    f32 value;
    s32 i;

    acc = 0.0f;
    state = gCurrentActorPointer->customState;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        gCurrentActorPointer->flags |= 0x400;
        gCurrentActorPointer->sub4->boneOffsets = malloc(2 * sizeof(BoneVector));
        gCurrentActorPointer->sub4->boneOffsets->bone = 1;
        gCurrentActorPointer->sub4->boneOffsets->lastBone = 0xFF;
        gCurrentActorPointer->sub4->boneOffsets->x = 0.0f;
        gCurrentActorPointer->sub4->boneOffsets->z = 0.0f;
        gCurrentActorPointer->sub4->boneOffsets->y = 0.0f;
        gCurrentActorPointer->sub4->boneOffsets[1].bone = 0xFF;
        gCurrentActorPointer->drawDistance = 0x3E8;
        state->prevCount = 0;
        state->bounceTimer = 0;
        state->sag = 0.0f;
        state->bounceAmp = 0.0f;
    }
    for (i = 0; i < D_global_asm_807FBB70.riderCount; i++) {
        dist = sqrtf((D_global_asm_807FBB70.riderPoints[i][0] * D_global_asm_807FBB70.riderPoints[i][0]) + (D_global_asm_807FBB70.riderPoints[i][2] * D_global_asm_807FBB70.riderPoints[i][2]));
        if (dist > 1347.0f) {
            dist = 1347.0f;
        }
        dist = 1347.0f - dist;
        acc += dist;
        value = D_global_asm_807FBB70.riderActors[i]->speedXZ;
        value *= 0.1;
        if (state->bounceAmp < value) {
            state->bounceAmp = value;
        }
    }
    if (acc > 1347.0f) {
        acc = 1347.0f;
    }
    acc /= 10.0;
    if (state->sag < acc) {
        state->sag += (acc - state->sag) * 0.25;
        if (acc < state->sag) {
            state->sag = acc;
        }
    }
    if (acc < state->sag) {
        state->sag -= (f64)(state->sag - acc) * 0.5f;
        if (state->sag < acc) {
            state->sag = acc;
        }
    }
    state->bounceTimer++;
    if (state->bounceAmp == 0.0) {
        state->bounceTimer = 0;
    }
    if (state->prevCount != D_global_asm_807FBB70.riderCount) {
        state->bounceAmp = 12.0f;
    }
    state->bounceAmp -= state->bounceAmp / 40.0;
    if (state->bounceAmp < 0.5) {
        state->bounceAmp = 0.0f;
    }
    gCurrentActorPointer->sub4->boneOffsets->y = 0.0 - (sinApprox(state->bounceTimer * 0.5) * state->bounceAmp + state->sag);
    state->prevCount = D_global_asm_807FBB70.riderCount;
    renderActor(gCurrentActorPointer, 0);
}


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
