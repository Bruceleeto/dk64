// actorLightPulseUpdate: C from the decomp_dk64 repo (its src/global/A2F10.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorLightPulseUpdate
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "sched.h"
#include "proto/boot/3D20_sprintf.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/684C0_trigger_zone.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/8CA50_anim_list.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/A2F10.h"
#include "proto/global/AA960_pickup_drops.h"
#include "proto/global/EFDC0_player_state_enter.h"

enum GroupBoneState {
    GROUP_BONE_IDLE = 0,
    GROUP_BONE_DELAY = 1,
    GROUP_BONE_PLAY_IN = 2,
    GROUP_BONE_PLAY_OUT = 3,
    GROUP_BONE_HOLD = 10
};


enum ActorShockwaveState {
    ACTOR_SHOCKWAVE_EXPAND = 0,
    ACTOR_SHOCKWAVE_SPAWN_NEXT = 1,
    ACTOR_SHOCKWAVE_FINISH_ANIM = 2,
    ACTOR_SHOCKWAVE_LINGER = 3
};


// This TU's .data (0x807503B0-0x807503EC + 4-byte TU pad), in address order. actorBannerTextRender reads the
// name table sBannerNameWords for banner ids 0x1E..0x26.
extern const char D_8075A410[];

extern const char D_8075A418[];

extern const char D_8075A420[];

extern const char D_8075A428[];

extern const char D_8075A430[];

extern const char D_8075A438[];

extern const char D_8075A440[];

extern const char D_8075A444[];

extern const char D_8075A44C[];
extern const char *sBannerNameWords[9];
extern u8 gActorGroupFirstAnimFrames[12];
extern u8 gActorGroupSecondAnimFrames[12];


extern Actor *gCurrentActorPointer;

extern Actor *gLastSpawnedActor;

extern Actor *gPlayerPointer;


extern Gfx D_1000118;

extern Mtx D_20000C0;

extern u32 D_global_asm_80744478;

extern u8 gBossRoundNumber;
void actorTriggerRampWithSfx(void);
void actorSpawnNodeEntryAtActor(s32 actorType, s16 roll);
void actorPlaceAttachedChildren(s16 yOffset);
void actorAttachChildCallbacks(void);
int actorIsTargetInRange(Actor *target, f32 height, f32 rangeSq);
s32 actorTypeToNodeIndex(s32 actorType);


typedef struct LightPulseState {
    /* 0x000 */ f32 radiusScale;
    /* 0x004 */ u8 pad4[8];
    /* 0x00C */ u16 hostRadius;
    /* 0x00E */ u8 padE[2];
    /* 0x010 */ u8 red;
    /* 0x011 */ u8 green;
    /* 0x012 */ u8 blue;
} LightPulseState;


extern u8 D_global_asm_80750AB8;

extern s32 current_map;

extern u8 cc_number_of_players;

extern PlayerStruct *character_change_array;



void actorLightPulseUpdate(void) {
    u16 lightRadius;
    f32 rangeSq;
    u8 despawned;
    PlayerState *hostState;
    u8 isAttached;
    Actor *host;
    s32 *hostFlags;
    LightPulseState *light;
    Actor *attachedTo;
    f32 wobble;
    PlayerState *playerState;
    s32 callbackId;
    s32 i;
    Actor *target;

    lightRadius = 0x12C;
    despawned = 0;
    isAttached = 0;
    attachedTo = gCurrentActorPointer->parentActor;
    light = gCurrentActorPointer->customState;
    if (attachedTo != NULL && (attachedTo->collisionFlags & 1)) {
        host = attachedTo;
        isAttached = 1;
    } else {
        host = gPlayerPointer;
    }
    hostState = host->customState;
    if (cc_number_of_players >= 2 && D_global_asm_80750AB8 == SPLIT_SCREEN_SHARED_VIEW) {
        playerState = gPlayerPointer->customState;
        hostFlags = &playerState->stateFlags;
    } else {
        hostFlags = &hostState->stateFlags;
    }
    if (!(gCurrentActorPointer->flags & 0x10)) {
        light->hostRadius = host->collision->radius;
        gCurrentActorPointer->drawDistance = 0x3E8;
        gCurrentActorPointer->flags |= 0x400;
        animSetLoopLimit(gCurrentActorPointer, 0, 1);
        animSetSpeed(gCurrentActorPointer, 0, 1.0f);
        animSetFinished(gCurrentActorPointer, 0, 1);
        *hostFlags |= 0x02000000;
        gCurrentActorPointer->flags |= 0x800000;
        gCurrentActorPointer->tintR = 0xFF;
        gCurrentActorPointer->tintG = 0xFF;
        gCurrentActorPointer->tintB = 0xFF;
        switch (controllerLookupModelAssetId(gCurrentActorPointer)) {
        case 0xAD:
            light->red = 0xFF;
            light->green = 0xFF;
            light->blue = 0x32;
            break;
        case 0xAE:
            light->red = 0xFF;
            light->green = 0x32;
            light->blue = 0x32;
            break;
        case 0xD1:
            light->red = 0xCA;
            light->green = 0x5B;
            light->blue = 0xFF;
            break;
        case 0xD0:
            light->red = 0;
            light->green = 0x96;
            light->blue = 0xFF;
            break;
        case 0xCF:
            light->red = 0x32;
            light->green = 0xFF;
            light->blue = 0x32;
            break;
        }
        if (isAttached) {
            light->radiusScale = 2.0f;
        } else {
            light->radiusScale = 1.5f;
        }
        if (gCurrentActorPointer->hasOwnHitNode != 0) {
            actorAppendModelNode(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 1.0f, 0);
        }
    }
    if (camIsCutsceneActive() != 0) {
        camStartShake(hostState->camActor, 0xA, 0xA);
    }
    gCurrentActorPointer->sub4->scaleX *= gCurrentActorPointer->splineT;
    gCurrentActorPointer->sub4->scaleZ = gCurrentActorPointer->sub4->scaleX;
    gCurrentActorPointer->sub4->scaleY *= 1.04;
    wobble = mathSinF(gCurrentActorPointer->moveYaw);
    gCurrentActorPointer->sub4->scaleY += 0.01 * wobble;
    gCurrentActorPointer->moveYaw += 0x1F4;
    gCurrentActorPointer->yaw += 0x32;
    gCurrentActorPointer->state++;
    if (gCurrentActorPointer->state == gCurrentActorPointer->yawSpeed) {
        animSetFinished(gCurrentActorPointer, 0, 0);
    } else if (gCurrentActorPointer->yawSpeed < gCurrentActorPointer->state) {
        lightRadius = 0x12C - (gCurrentActorPointer->state - gCurrentActorPointer->yawSpeed) * 0x28;
        if (animIsPlaying(gCurrentActorPointer, 0) == 0) {
            despawned = 1;
            *hostFlags &= ~0x02000000;
            actorSetCollisionRadius(host, light->hostRadius);
            actorGetOrSetNodeScale(host, actorTypeToNodeIndex(host->actorType), 0.0f);
            deleteActor(gCurrentActorPointer);
        }
    }
    lightSetFlags(1);
    createLight(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0.0f,
             0.0f, 0.0f, gCurrentActorPointer->sub4->scaleX * lightRadius * light->radiusScale, LIGHT_POINT,
             light->red, light->green, light->blue);
    if (current_map != MAP_DK_RAP) {
        if (!isAttached || gCurrentActorPointer->hasOwnHitNode != 0) {
            callbackId = PLAYER_CALLBACK_DAMAGE;
            if (mpIsMatchType(0) != 0) {
                callbackId = PLAYER_CALLBACK_HIT;
            }
            rangeSq = gCurrentActorPointer->sub4->scaleX * lightRadius;
            rangeSq = rangeSq * rangeSq;
            for (i = 0; i < cc_number_of_players; i++) {
                target = character_change_array[i].actor;
                if (isAttached &&
                    (i == hostState->playerIndex || target->state == PLAYER_STATE_MP_ELIMINATED)) {
                    continue;
                }
                if (actorIsTargetInRange(target, target->eyeHeight, rangeSq) != 0) {
                    setAction(callbackId, gCurrentActorPointer, i);
                }
            }
            if (gCurrentActorPointer->hasOwnHitNode != 0) {
                actorSetCollisionRadius(
                    gCurrentActorPointer,
                    2.0 * ((gCurrentActorPointer->sub4->scaleX * lightRadius) * 6.66666667));
                actorGetOrSetNodeScale(
                    gCurrentActorPointer, 1,
                    (gCurrentActorPointer->sub4->scaleX * lightRadius) * 6.66666667);
            }
        } else if (despawned == 0) {
            actorSetCollisionRadius(
                gCurrentActorPointer->parentActor,
                2.0 * ((gCurrentActorPointer->sub4->scaleX * lightRadius) * 6.66666667));
            actorGetOrSetNodeScale(
                gCurrentActorPointer->parentActor, actorTypeToNodeIndex(host->actorType),
                (gCurrentActorPointer->sub4->scaleX * lightRadius) * 6.66666667);
            actorOrNodeFlags(host, actorTypeToNodeIndex(host->actorType), 3);
        }
    }
    renderActor(gCurrentActorPointer, 0);
}
s32 actorIsTargetInCylinder(s16 x, s16 y, s16 z, s16 height, f32 radius);


extern u8 is_cutscene_active;

extern s32 D_global_asm_807FBB68;
void actorShockwaveUpdate(void);
Gfx *renderScaledSprite(Gfx *dl, Actor *actor);
extern const char D_8075A410[7];
extern const char D_8075A418[6];
extern const char D_8075A420[6];
extern const char D_8075A428[5];
extern const char D_8075A430[7];
extern const char D_8075A438[5];
extern const char D_8075A440[3];
extern const char D_8075A444[5];
extern const char D_8075A44C[5];
Gfx *actorBannerTextRender(Gfx *dl, Actor *actor);
void actorUpdateBannerFade(void);


typedef struct {
    f32 speedXZ;
    f32 moveYaw;
    f32 speedY;
} LaunchParams;


typedef struct {
    s32 pitchSpeed;
    s32 rollSpeed;
} SpinState;


typedef struct ActorModel {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ u8 boneCount;
} ActorModel;


extern f32 gSpinningActorGravity;
void actorUpdateSpinAndVelocity(void);
void actorUpdateSpinAndVelocityWrapperA(void);
void actorUpdateSpinAndVelocityWrapperB(void);


typedef struct {
    f32 z;
    f32 y;
    f32 x;
    u8 padC[0x24];
} NodePosition;



extern f32 gFallAndBurstGravity;

extern EffectGridAsset D_global_asm_80720BE8;
void actorFallAndBurstUpdate(void);
void actorUpdateModelMatrixCurrent(void);
void actorShadowFollowUpdate(void);
void actorSpawnAttachedTo(Actor *parent);


extern u8 D_global_asm_807444FC;
void actorMirrorParentModelY(void);
void actorMirrorParentModelAxis(void);
void animSetChannelFrames(void *actor, u8 frame0, u8 frame1);
void actorSetGroupState(u8 group, u8 state);


typedef struct BoneFrameState {
    f32 *frames;
} BoneFrameState;
void actorSetNodeValuesForFrame(BoneFrameState *state);
void actorGroupBoneFrameUpdate(void);

#endif
