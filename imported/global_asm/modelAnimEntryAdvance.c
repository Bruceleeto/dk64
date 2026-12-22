// modelAnimEntryAdvance: C from the decomp_dk64 repo (its src/global/54150_model_anim.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_modelAnimEntryAdvance
#include "common.h"
#include "model.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "proto/global/136820_fault.h"
#include "proto/global/15050_heap.h"
#include "proto/global/17800_matrix_rotation.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/54150_model_anim.h"
#include "proto/global/5E020_hash_table.h"
void modelSlotAllocAnimBuffers(ModelData **outAnim, ModelAssetHeader *asset);


extern ModelSlot *D_global_asm_807F6000;
u32 modelSlotDataSize(s16 slot);
void modelSlotCopyData(u8 *src, s16 slot);
void modelSlotFree(ModelData *anim);


extern u8 *D_global_asm_807F6BE0;

extern u8 *gModelAnimDstFrame;

extern ModelData *gModelAnimStepGroup;

extern u8 gModelAnimChanged;

extern u8 D_global_asm_807444FC;
u8 modelSlotStepAnimations(s16 modelId);
void modelAnimEntryStep(ModelAnimEntry *entry);


// Head of one matrix record of an animation node; node->keyCount ModelBKeys follow it.
// Both offsets are relative to the animation frame buffers (ModelData.frames).
typedef struct ModelBTrack {
    /* 0x00 */ u32 mtxOffset; // the node's output Mtx
    /* 0x04 */ u32 mtxPairOffset; // two f32 4x4 matrices composed before and after the key transform
} ModelBTrack;


// One key of a matrix record: scale, rotation (degrees), translation.
typedef struct ModelBKey {
    /* 0x00 */ f32 scaleX;
    /* 0x04 */ f32 scaleY;
    /* 0x08 */ f32 scaleZ;
    /* 0x0C */ f32 rotX;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ f32 rotZ;
    /* 0x18 */ f32 posX;
    /* 0x1C */ f32 posY;
    /* 0x20 */ f32 posZ;
} ModelBKey;
void modelAnimEntryBuildNodeMatrices(ModelAnimEntry *entry);
void modelAnimEntryQueueMatrixCopies(ModelData *group, ModelAnimEntry *entry);
void modelAnimEntryBuildKeyMatrix(u8 key, f32 t, ModelBTrack *track, ModelBKey *keys, u8 scaleMode);


extern u32 D_global_asm_80744478;


void modelAnimEntryAdvance(ModelAnimEntry *entry) {
    ModelAnimNodeHeader *node;
    u32 limit;
    f32 rate;
    f32 step;
    s32 whole;
    s32 loops;

    node = entry->node;
    rate = ((node->times[entry->keyIndex + 1] - node->times[entry->keyIndex]) * entry->keyFrac + node->times[entry->keyIndex]) / 300.0;
    step = entry->speed * rate;
    if (D_global_asm_80744478 < 4) {
        limit = D_global_asm_80744478;
    } else {
        limit = 4;
    }
    if (entry->motionFlags & 1) {
        step *= limit * 0.5;
    }
    switch (entry->direction) {
    case PLAYBACK_DIR_FORWARD:
        entry->keyFrac += step;
        whole = entry->keyFrac;
        entry->keyIndex += whole;
        entry->keyFrac -= whole;
        if (entry->keyIndex < node->keyCount - 1) {
            return;
        }
        entry->loopCount += entry->keyIndex / (node->keyCount - 1);
        if (entry->loopCount >= entry->loopLimit && entry->loopLimit != -1) {
            entry->keyFrac = 1.0f;
            entry->keyIndex = node->keyCount - 2;
            entry->active = 0;
            if (entry->loopMode == PLAYBACK_LOOP_PING_PONG) {
                entry->direction = PLAYBACK_DIR_REVERSE;
            }
        } else {
            switch (entry->loopMode) {
            case PLAYBACK_LOOP_WRAP:
                entry->keyIndex = entry->keyIndex % (node->keyCount - 1);
                break;
            case PLAYBACK_LOOP_PING_PONG:
                loops = entry->keyIndex / (node->keyCount - 1);
                if (loops != 0) {
                    entry->direction = PLAYBACK_DIR_REVERSE;
                    entry->keyIndex = node->keyCount - 2;
                    entry->keyFrac = 1.0f;
                }
                break;
            }
        }
        break;
    case PLAYBACK_DIR_REVERSE:
        entry->keyFrac -= step;
        if (entry->keyFrac < 0.0) {
            whole = (s32)entry->keyFrac - 1;
            entry->keyIndex += whole;
            entry->keyFrac -= whole;
        }
        if (entry->keyIndex < 0) {
            entry->loopCount += (-entry->keyIndex) / node->keyCount + 1;
            if (entry->loopCount >= entry->loopLimit && entry->loopLimit != -1) {
                if (entry->loopMode == PLAYBACK_LOOP_PING_PONG) {
                    entry->direction = PLAYBACK_DIR_FORWARD;
                }
                entry->keyFrac = 0.0f;
                entry->keyIndex = 0;
                entry->active = 0;
            } else {
                switch (entry->loopMode) {
                case PLAYBACK_LOOP_WRAP:
                    entry->keyIndex = (-entry->keyIndex) % (node->keyCount - 1);
                    if (entry->keyIndex != 0) {
                        entry->keyIndex = node->keyCount - entry->keyIndex - 1;
                    }
                    break;
                case PLAYBACK_LOOP_PING_PONG:
                    loops = (-entry->keyIndex) / node->keyCount + 1;
                    if (loops != 0) {
                        entry->direction = PLAYBACK_DIR_FORWARD;
                        entry->keyIndex = 0;
                        entry->keyFrac = 0.0f;
                    }
                    break;
                }
            }
        }
        break;
    }
}



// One deferred 4x4 matrix copy (mtxCopyQueueFlush runs it when its gfx buffer comes round).
typedef struct MtxCopyRequest {
    /* 0x00 */ ModelData *group;
    /* 0x04 */ void *src;
    /* 0x08 */ void *dst;
    /* 0x0C */ u8 bufferIndex;
    /* 0x0D */ u8 padD[3];
} MtxCopyRequest;


extern MtxCopyRequest gMtxCopyQueue[0x28];
void mtxCopyQueueReset(void);
void mtxCopyQueuePush(ModelData *group, void *src, void *dst);
void mtxCopyQueueCancelDest(void *dst);
void mtxCopyQueueCancelGroup(ModelData *group);
void mtxCopyQueueFlush(ModelData *group);
void modelAnimEntrySetUnk13(s16 modelId, s16 index, u8 channel, f32 scale);
void modelAnimEntryStart(s16 modelId, s16 index, s16 value);
void modelAnimEntryStop(s16 modelId, s16 index);
void modelAnimEntryClearTime(s16 modelId, s16 index);
void modelAnimEntrySetUnkC(s16 modelId, s16 index, s16 value);
s16 modelAnimEntryGetUnkC(s16 modelId, s16 index);
void modelAnimEntrySetTime(s16 modelId, s16 index, s16 key, f32 time);
void modelAnimEntrySetUnkF(s16 modelId, s16 index, s16 value);
void modelAnimEntrySetUnk10(s16 modelId, s16 index, s16 value);
void modelAnimEntryResetFrame(s16 modelId, s16 index, s16 value);
void modelAnimEntrySetUnk12(s16 modelId, s16 index, s16 value);
u8 modelAnimEntryIsActive(s16 modelId, s16 index);
void modelAnimEntryGetState(s16 modelId, s16 index, s16 *outKey, f32 *outTime, u8 *outState);

#endif
