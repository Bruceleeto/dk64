// controllerApplyMotionWindow: C from the decomp_dk64 repo (its src/global/17B90_anim_controller.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_controllerApplyMotionWindow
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
void controllerStepMotionWindows(Actor *actor);


void controllerApplyMotionWindow(Actor *actor, AnimSlot *slot, f32 frame) {
    f32 diff;
    f32 waitFrame;
    f32 prevFrame;
    f32 firstFrame;
    f32 lastFrame;
    s16 frameIndex;
    s32 loopCount;
    s32 pad;
    AnimSlot *watched;
    s32 wrapped;
    s32 bounced;
    s32 waitFlags;
    u16 flags;
    ActorSub4 *anim;

    anim = actor->sub4;
    flags = slot->flags;
    firstFrame = slot->firstFrame;
    lastFrame = slot->lastFrame;
    wrapped = 0;
    bounced = 0;
    if (anim->waitOnLayer != 0) {
        watched = anim->layer;
    } else {
        watched = anim->model;
    }
    if (flags & 8) {
        diff = frame - slot->jumpFrom;
        if (diff > 0) {
            slot->frameFrac = diff;
        } else {
            slot->frameFrac = -diff;
        }
        if (slot->frameFrac < 1.0) {
            slot->frame = frame;
            slot->frameIndex = slot->jumpFrom;
            slot->nextFrameIndex = slot->jumpTo;
            return;
        }
        frame += (slot->jumpTo - slot->jumpFrom) - (s32)diff;
        slot->flags &= ~8;
        if (slot == watched) {
            anim->scriptWaitFlags &= ~0x20;
        }
    }
    if (flags & 4) {
        if (lastFrame < frame) {
            bounced = 1;
            frame = (2 * lastFrame) - frame;
        } else if (frame < firstFrame) {
            bounced = 1;
            wrapped = 1;
            frame = (2 * firstFrame) - frame;
        }
        if (bounced != 0) {
            slot->speed = 0.0f - slot->speed;
            if (slot->speedRampDuration != 0) {
                slot->speedTo = 0.0f - slot->speedTo;
                slot->speedFrom = 0.0f - slot->speedFrom;
            }
            if (slot == watched) {
                anim->scriptWaitFlags &= ~4;
            }
        }
    } else if (flags & 2) {
        if (lastFrame + 1.0 <= frame) {
            wrapped = 1;
            frame -= (1.0f + lastFrame) - firstFrame;
        } else if (frame < firstFrame) {
            wrapped = 1;
            frame += (1.0f + lastFrame) - firstFrame;
        }
    } else if (lastFrame <= frame) {
        frame = lastFrame;
        if (slot->speed >= 0.0f) {
            slot->speed = 0.0f;
            slot->speedRampDuration = 0.0f;
            wrapped = 1;
        }
    } else if (frame < firstFrame) {
        frame = firstFrame;
        wrapped = 1;
        if (slot->speed <= 0.0f) {
            slot->speed = 0.0f;
            slot->speedRampDuration = 0.0f;
        }
    }
    if (slot == watched) {
        waitFlags = anim->scriptWaitFlags;
        if (waitFlags & 0x3F) {
            if (wrapped != 0) {
                loopCount = anim->loopCount;
                anim->scriptWaitFlags = waitFlags & ~1;
                if (loopCount != 0) {
                    anim->loopCount = loopCount - 1;
                    waitFlags = anim->scriptWaitFlags;
                } else {
                    anim->scriptWaitFlags &= ~2;
                    waitFlags = anim->scriptWaitFlags;
                }
            }
            if (waitFlags & 8) {
                waitFrame = anim->waitFrame;
                prevFrame = slot->frame;
                if (frame == waitFrame) {
                    if (prevFrame != waitFrame) {
                        anim->scriptWaitFlags = waitFlags & ~8;
                    }
                } else if (waitFrame < frame) {
                    if ((prevFrame < waitFrame) && (wrapped == 0)) {
                        anim->scriptWaitFlags = waitFlags & ~8;
                    } else if ((waitFrame < prevFrame) && (wrapped != 0)) {
                        anim->scriptWaitFlags = waitFlags & ~8;
                    }
                } else if ((waitFrame < prevFrame) && (wrapped == 0)) {
                    anim->scriptWaitFlags = waitFlags & ~8;
                } else if ((prevFrame < waitFrame) && (wrapped != 0)) {
                    anim->scriptWaitFlags = waitFlags & ~8;
                }
            }
        }
    }
    slot->frame = frame;
    slot->frameIndex = (s16) frame;
    frameIndex = slot->frameIndex;
    slot->nextFrameIndex = frameIndex + 1;
    slot->frameFrac = frame - frameIndex;
    if (lastFrame < slot->nextFrameIndex) {
        if (flags & 2) {
            slot->nextFrameIndex = (s16) firstFrame;
            return;
        }
        slot->nextFrameIndex = frameIndex;
    }
}
f32 actorGetAnimProgress(Actor *actor);


extern u8 D_global_asm_807444FC;
void actorBuildBoneMatrices(Actor *);
void actorCheckWorldBounds(Actor *actor);
Gfx *renderActorDisplayList(Gfx *gdl, Actor *actor);
Gfx *renderEmitSegmentNodes(Gfx *gdl, Actor *actor, AnimInitData *model);

#endif
