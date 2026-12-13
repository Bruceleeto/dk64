// controllerAnimSetState: C from the decomp_dk64 repo (its src/global/17B90_anim_controller.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_controllerAnimSetState
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "proto/global/15050_heap.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/8CA50_anim_list.h"

extern u16 gModelCacheCount;

extern PlayerState *extra_player_info_pointer;
extern u8 D_global_asm_80746B60;
extern u8 gDefaultModelBone[0x1C];
AnimInitData *controllerAnimStateLoadAsset(Actor *arg0, s32 arg1, u8 arg2);
void gfxSwapGeometryModeCullBits(Gfx *cmdStart, void *cmdEnd);
void controllerAnimLoadStateAsset(Actor *actor, s16 assetId);
void controllerAnimLoadStateAsset1(Actor *actor, s16 assetId);
void controllerAnimFreeStateAsset(Actor *actor);



typedef struct ControllerSubNode {
    Gfx *partDl;
    Gfx *skipDl;
    u8 segment;
    struct ControllerSubNode *next;
} ControllerSubNode;
void controllerBuildSubcommandList(Gfx *cmdStart, void *cmdEnd, ControllerSubNode **pNodeList);
void controllerSetCommand(Actor *actor, s32 commandIndex, Gfx *command);
void controllerCommandRelocateAssets(Gfx *cmdStart, void *cmdEnd);
s32 controllerLookupModelAssetId(Actor *actor);


// The block controllerAnimInit allocates for an actor's animation state; two arrays of
// boneCount bone matrices (one per gfx buffer) follow it.
typedef struct AnimStateBlock {
    /* 0x00 */ ActorSub4 anim;
    /* 0x90 */ AnimSlot slots[4];
} AnimStateBlock;
s32 controllerAnimInit(Actor *actor, u16 assetId);
void controllerAnimFree(Actor *actor);
void controllerAnimFreeModel(Actor *actor, u8 modelIndex);
void controllerAnimCacheFree(Actor *actor, AnimSlot *slot);
void controllerAnimScaleInterpolate(Actor *actor, s8 offset);


extern u16 *gActorScriptAnimTable;
void controllerAnimSetStateRemap(Actor *actor, s16 animIndex, f32 animSpeed, f32 blend);
void controllerAnimSetStateRemapDirect(Actor *actor, s16 animIndex, f32 animSpeed, f32 blend);
void controllerAnimSetStateIfChanged(Actor *actor, s16 animId, f32 animSpeed, f32 blend);


void controllerAnimSetState(Actor *actor, s16 animId, f32 animSpeed, f32 blend) {
    void *pad;
    ActorSub4 *anim;
    AnimSlot *oldModel;
    AnimSlot *oldLayer;
    AnimSlot *newModel;
    AnimSlot *newLayer;
    AnimClip *clip;
    f32 speed;
    u8 oldLayerWeight;

    anim = actor->sub4;
    oldModel = anim->model;
    newModel = anim->blendFrom;
    oldLayer = anim->layer;
    newLayer = anim->blendFromLayer;

    if (newModel->clip != NULL) {
        controllerAnimCacheFree(actor, newModel);
    }
    if (newLayer->clip != NULL) {
        controllerAnimCacheFree(actor, newLayer);
    }

    if ((animId & 0x4000) == 0x4000) {
        animId -= 0x4000;
        if (oldLayer->clip != NULL) {
            newLayer->clip = controllerAnimCacheGetOrLoad(oldLayer->animId);
            newLayer->frame = oldLayer->frame;
            newLayer->frameFrac = oldLayer->frameFrac;
            newLayer->frameIndex = oldLayer->frameIndex;
            newLayer->nextFrameIndex = oldLayer->nextFrameIndex;
            newLayer->animId = oldLayer->animId;
            newLayer->flags = oldLayer->flags;
            newLayer->firstFrame = oldLayer->firstFrame;
            newLayer->lastFrame = oldLayer->lastFrame;
            newLayer->speedRampDuration = oldLayer->speedRampDuration;
            newLayer->speed = oldLayer->speed;
            newLayer->speedTo = oldLayer->speedTo;
            newLayer->speedFrom = oldLayer->speedFrom;
            newLayer->speedRampTime = oldLayer->speedRampTime;
            anim->blendFromLayerWeight = anim->layerWeight;
        } else {
            anim->blendFromLayerWeight = 0;
        }
    }

    if (blend > 0.0f) {
        speed = anim->speed;
        if (speed > 0) {
            anim->blendTime = speed;
        } else {
            anim->blendTime = -speed;
        }
        if (anim->blendTime < blend) {
            anim->blendDuration = blend;
        } else {
            anim->blendDuration = anim->blendTime;
        }
        anim->blendWeight = (anim->blendDuration - anim->blendTime) / anim->blendDuration;
    } else {
        if (oldModel->clip != NULL) {
            controllerAnimCacheFree(actor, oldModel);
        }
        if (oldLayer->clip != NULL) {
            controllerAnimCacheFree(actor, oldLayer);
        }
    }

    clip = controllerAnimCacheGetOrLoad(animId);
    if (clip != NULL) {
        newModel->clip = clip;
        newModel->animId = animId;
        newModel->flags = clip->flags;
        newModel->firstFrame = 0.0f;
        newModel->lastFrame = clip->frameCount - 1;
        newModel->speedRampDuration = 0.0f;
        newModel->speed = clip->speed;
        newModel->speedTo = clip->speed;
        newModel->speedFrom = clip->speed;
        newModel->speedRampTime = 0.0f;
    } else {
        newModel->clip = NULL;
        newModel->animId = -1;
        newModel->flags = 0;
        newModel->firstFrame = 0.0f;
        newModel->lastFrame = 0.0;
        newModel->speedRampDuration = 0.0f;
        newModel->speed = 0.0f;
        newModel->speedTo = 0.0f;
        newModel->speedFrom = 0.0f;
        newModel->speedRampTime = 0.0f;
    }

    anim->scriptWaitFlags = 0;
    anim->loopCount = 0;
    anim->waitFrame = 0.0;
    anim->blendFrom = oldModel;
    oldLayerWeight = anim->layerWeight;
    anim->blendFromLayer = oldLayer;
    anim->model = newModel;
    anim->layer = newLayer;
    anim->layerWeight = anim->blendFromLayerWeight;
    anim->blendFromLayerWeight = oldLayerWeight;
    controllerApplyMotionWindow(actor, newModel, animSpeed);
}
void controllerAnimSetFromTable(Actor *actor, u16 animIndex, f32 animSpeed, u8 flags);
void controllerAnimSetDirect(Actor *actor, u16 animId, f32 animSpeed, u8 flags);
AnimClip *controllerAnimCacheGetOrLoad(s32 id);


extern u32 D_global_asm_80744478;
void controllerStepMotionWindows(Actor *actor);
void controllerApplyMotionWindow(Actor *actor, AnimSlot *slot, f32 frame);
f32 actorGetAnimProgress(Actor *actor);


extern u8 D_global_asm_807444FC;
void actorBuildBoneMatrices(Actor *);
void actorCheckWorldBounds(Actor *actor);
Gfx *renderActorDisplayList(Gfx *gdl, Actor *actor);
Gfx *renderEmitSegmentNodes(Gfx *gdl, Actor *actor, AnimInitData *model);

#endif
