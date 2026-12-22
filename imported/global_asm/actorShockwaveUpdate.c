// actorShockwaveUpdate: C from the decomp_dk64 repo (its src/global/A2F10.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorShockwaveUpdate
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
void actorLightPulseUpdate(void);
s32 actorIsTargetInCylinder(s16 x, s16 y, s16 z, s16 height, f32 radius);


extern u8 is_cutscene_active;

extern s32 D_global_asm_807FBB68;



void actorShockwaveUpdate(void) {
    u8 height;
    u16 radius;
    f32 fade;
    f32 nodeX;
    f32 nodeY;
    f32 nodeZ;
    f32 prevY;

    height = (gCurrentActorPointer->movePitch == 0xBB) ? 0x28 : 0x23;
    radius = (gCurrentActorPointer->movePitch == 0x6A) ? 0x78 : 0x190;
    if (is_cutscene_active == GAME_MODE_CAM_PATH) {
        deleteActor(gCurrentActorPointer);
    }
    if (!(gCurrentActorPointer->flags & 0x10)) {
        gCurrentActorPointer->drawDistance = 0x3E8;
        gCurrentActorPointer->flags |= 0x400;
        animSetLoopLimit(gCurrentActorPointer, 0, 1);
        animSetSpeed(gCurrentActorPointer, 0, 0.5f);
        animSetFinished(gCurrentActorPointer, 0, 1);
        gCurrentActorPointer->moveYaw = 0x3C;
    }
    if (gCurrentActorPointer->yawSpeed != 0) {
        fade = 1.0f;
        if (gCurrentActorPointer->moveYaw < 0x1E) {
            fade = gCurrentActorPointer->moveYaw / 30.0;
        }
        lightSetFlags(1);
        createLight(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0.0f, 0.0f, 0.0f,
                 gCurrentActorPointer->sub4->scaleX * 300.0f, LIGHT_POINT,
                 (u32)(gCurrentActorPointer->tintR * fade),
                 (u32)(gCurrentActorPointer->tintG * fade),
                 (u32)(gCurrentActorPointer->tintB * fade));
        gCurrentActorPointer->sub4->scaleX = gCurrentActorPointer->sub4->scaleX * gCurrentActorPointer->splineT;
        gCurrentActorPointer->sub4->scaleZ = gCurrentActorPointer->sub4->scaleZ * gCurrentActorPointer->splineT;
    }
    switch (gCurrentActorPointer->state) {
    case ACTOR_SHOCKWAVE_EXPAND:
        if (gCurrentActorPointer->yawSpeed == 0) {
            gCurrentActorPointer->sub4->scaleX =
                gCurrentActorPointer->sub4->scaleX * gCurrentActorPointer->splineT;
            gCurrentActorPointer->sub4->scaleZ =
                gCurrentActorPointer->sub4->scaleZ * gCurrentActorPointer->splineT;
        }
        if (gCurrentActorPointer->sub4->model->speed == 0.0f ||
            gCurrentActorPointer->sub4->model->frame > 5.0f) {
            gCurrentActorPointer->state = ACTOR_SHOCKWAVE_SPAWN_NEXT;
            animSetFinished(gCurrentActorPointer, 0, 0);
        }
        break;
    case ACTOR_SHOCKWAVE_SPAWN_NEXT:
        if ((gCurrentActorPointer->sub4->model->speed == 0.0f && animGetNodeByIndex(gCurrentActorPointer, 0)->frame >= 0xE) ||
            gCurrentActorPointer->sub4->model->frame > 9.0f) {
            gCurrentActorPointer->state = ACTOR_SHOCKWAVE_FINISH_ANIM;
            if (gCurrentActorPointer->wavesLeft != 0 && spawnActor(0x102, gCurrentActorPointer->movePitch) != 0) {
                if (gCurrentActorPointer->sub4->model->frame > 9.0f) {
                    controllerAnimSetStateIfChanged(gLastSpawnedActor, 0x4F9, 0.0f, 0.0f);
                    scriptSetActorRampTarget(gLastSpawnedActor, gCurrentActorPointer->sub4->speed, 0.0f);
                }
                moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentActorPointer, gCurrentActorPointer->sub4->scaleY);
                gLastSpawnedActor->movePitch = gCurrentActorPointer->movePitch;
                gLastSpawnedActor->sub4->scaleX = gCurrentActorPointer->sub4->scaleX + 0.02;
                gLastSpawnedActor->sub4->scaleZ = gCurrentActorPointer->sub4->scaleZ + 0.02;
                gLastSpawnedActor->wavesLeft = gCurrentActorPointer->wavesLeft - 1;
                gLastSpawnedActor->splineT = gCurrentActorPointer->splineT;
            }
        }
        break;
    case ACTOR_SHOCKWAVE_FINISH_ANIM:
        if (animIsPlaying(gCurrentActorPointer, 0) == 0) {
            gCurrentActorPointer->state = ACTOR_SHOCKWAVE_LINGER;
            if (gCurrentActorPointer->yawSpeed != 0) {
                gCurrentActorPointer->flags &= ~4;
            } else {
                deleteActor(gCurrentActorPointer);
            }
        }
        break;
    case ACTOR_SHOCKWAVE_LINGER:
        gCurrentActorPointer->moveYaw--;
        if (gCurrentActorPointer->moveYaw == 0) {
            deleteActor(gCurrentActorPointer);
            break;
        }
    }
    if (gCurrentActorPointer->movePitch != 0x6A && !(D_global_asm_807FBB68 & 2)) {
        if ((gCurrentActorPointer->flags & 4) && (gCurrentActorPointer->flags & 0x10)) {
            prevY = gCurrentActorPointer->y;
            getBonePosition(gCurrentActorPointer, 1, &nodeX, &nodeY, &nodeZ);
            nodeY += 50.0f;
            if (collisionCheckGroundAtPoint(nodeX, nodeZ, &nodeY) != 0) {
                if (((nodeY < prevY) ? (prevY - nodeY) : (nodeY - prevY)) < 40.0f || !(gCurrentActorPointer->flags & 0x10)) {
                    gCurrentActorPointer->y = nodeY;
                }
            }
        }
    }
    if (gCurrentActorPointer->yawSpeed == 0 || gCurrentActorPointer->state != ACTOR_SHOCKWAVE_LINGER) {
        if (actorIsTargetInCylinder(gCurrentActorPointer->x, gCurrentActorPointer->y - 20.0f,
                          gCurrentActorPointer->z, height,
                          gCurrentActorPointer->sub4->scaleX * (f32)radius) != 0 &&
            actorIsTargetInCylinder(gCurrentActorPointer->x, gCurrentActorPointer->y - 20.0f,
                          gCurrentActorPointer->z, height,
                          gCurrentActorPointer->sub4->scaleX * (f32)(radius - 0x14)) == 0) {
            setAction(PLAYER_CALLBACK_DAMAGE, gCurrentActorPointer, 0);
        }
    }
    renderActor(gCurrentActorPointer, 0);
}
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
