// controllerStepMotionWindows: C from the decomp_dk64 repo (its src/global/17B90_anim_controller.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_controllerStepMotionWindows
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
void controllerAnimSetState(Actor *actor, s16 animId, f32 animSpeed, f32 blend);
void controllerAnimSetFromTable(Actor *actor, u16 animIndex, f32 animSpeed, u8 flags);
void controllerAnimSetDirect(Actor *actor, u16 animId, f32 animSpeed, u8 flags);
AnimClip *controllerAnimCacheGetOrLoad(s32 id);


extern u32 D_global_asm_80744478;


void controllerStepMotionWindows(Actor *actor) {
    ActorSub4 *anim;
    AnimSlot *model;
    AnimSlot *layer;
    AnimSlot *blendFrom;
    AnimSlot *blendFromLayer;
    f32 frame;
    f32 rate;
    f32 step;

    anim = actor->sub4;
    model = anim->model;
    layer = anim->layer;
    blendFrom = anim->blendFrom;
    blendFromLayer = anim->blendFromLayer;
    frame = model->frame;
    if (anim->motionFlags & 1) {
        rate = D_global_asm_80744478 * 0.5;
    } else {
        rate = 1.0f;
    }
    anim->motionFlags &= ~1;
    if (D_global_asm_80746B60 == 0) {
        anim->motionFlags |= (anim->model->flags & 1);
    }
    if (anim->speedRampDuration > 0.0f) {
        anim->speedRampTime += rate;
        if (anim->speedRampTime < anim->speedRampDuration) {
            anim->speed = anim->speedFrom + (((anim->speedTo - anim->speedFrom) * anim->speedRampTime) / anim->speedRampDuration);
        } else {
            anim->speedRampDuration = 0.0f;
            anim->speed = anim->speedTo;
        }
    }
    step = anim->speed * rate;
    if (model->speedRampDuration > 0.0f) {
        model->speedRampTime += (step > 0) ? step : -step;
        if (model->speedRampTime < model->speedRampDuration) {
            model->speed = model->speedFrom + (((model->speedTo - model->speedFrom) * model->speedRampTime) / model->speedRampDuration);
        } else {
            model->speedRampDuration = 0.0f;
            model->speed = model->speedTo;
        }
    }
    if (layer->speedRampDuration > 0.0f) {
        layer->speedRampTime += (step > 0) ? step : -step;
        if (layer->speedRampTime < layer->speedRampDuration) {
            layer->speed = layer->speedFrom + (((layer->speedTo - layer->speedFrom) * layer->speedRampTime) / layer->speedRampDuration);
        } else {
            layer->speedRampDuration = 0.0f;
            layer->speed = layer->speedTo;
        }
    }
    if (blendFrom->clip != NULL) {
        anim->blendTime += (step > 0) ? step : -step;
        if (anim->blendTime < anim->blendDuration) {
            anim->blendWeight = (anim->blendDuration - anim->blendTime) / anim->blendDuration;
        } else {
            controllerAnimCacheFree(actor, blendFrom);
            controllerAnimCacheFree(actor, blendFromLayer);
            anim->scriptWaitFlags &= ~0x10;
        }
        frame += ((step * model->speed) / 2) * (1.0f - anim->blendWeight);
    } else {
        frame += step * model->speed;
    }
    controllerApplyMotionWindow(actor, model, frame);
    if (layer->clip != NULL) {
        if (anim->layerWeight < anim->layerWeightTarget) {
            anim->layerWeight += anim->layerWeightStep;
            if (anim->layerWeight > anim->layerWeightTarget) {
                anim->layerWeight = anim->layerWeightTarget;
            }
        } else if (anim->layerWeight > anim->layerWeightTarget) {
            anim->layerWeight -= anim->layerWeightStep;
            if (anim->layerWeight < anim->layerWeightTarget) {
                anim->layerWeight = anim->layerWeightTarget;
            }
        }
        frame = layer->frame + layer->speed;
        controllerApplyMotionWindow(actor, layer, frame);
        if ((layer->speed == 0) && (layer->flags & 0x10)) {
            anim->layerWeightTarget = 0;
            if (anim->layerWeight == 0) {
                controllerAnimCacheFree(actor, layer);
            }
        }
    }
    actorScriptExecute(actor);
}
void controllerApplyMotionWindow(Actor *actor, AnimSlot *slot, f32 frame);
f32 actorGetAnimProgress(Actor *actor);


extern u8 D_global_asm_807444FC;
void actorBuildBoneMatrices(Actor *);
void actorCheckWorldBounds(Actor *actor);
Gfx *renderActorDisplayList(Gfx *gdl, Actor *actor);
Gfx *renderEmitSegmentNodes(Gfx *gdl, Actor *actor, AnimInitData *model);

#endif
