// modelSlotAllocAnimBuffers: C from the decomp_dk64 repo (its src/global/54150_model_anim.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_modelSlotAllocAnimBuffers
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

void modelSlotAllocAnimBuffers(ModelData **outAnim, ModelAssetHeader *asset) {
    Mtx *mtx1;
    u32 frameSize;
    Mtx *mtx0;
    u8 *data;
    u32 dataSize;
    ModelData *anim;
    u32 mtxCount;
    u8 *nodeTable;
    s32 j;
    ModelAnimEntry *entry;

    if (asset->animNodesOff != asset->animDataOff) {
        anim = malloc(sizeof(ModelData));
        *outAnim = anim;
        frameSize = *(u32 *)(asset->animDataOff + (u8 *)asset);
        anim->frames[0] = malloc(frameSize);
        anim->frames[1] = malloc(frameSize);
        data = asset->animDataOff + (u8 *)asset;
        dataSize = *(u32 *)(data + 4);
        memcpy(anim->frames[0], data + 8, dataSize);
        memcpy(anim->frames[1], data + 8, dataSize);
        mtxCount = (frameSize - dataSize) / sizeof(Mtx);
        mtx0 = (Mtx *)(anim->frames[0] + dataSize);
        mtx1 = (Mtx *)(anim->frames[1] + dataSize);
        for (; mtxCount != 0; mtxCount--) {
            guMtxIdent(mtx0);
            guMtxIdent(mtx1);
            mtx0++;
            mtx1++;
        }
        nodeTable = asset->animNodesOff + (u8 *)asset;
        for (j = 0; j < 10; j++) {
            entry = &anim->entries[j];
            entry->node = (ModelAnimNodeHeader *)(nodeTable + ((u32 *)nodeTable)[j]);
            entry->keyFrac = 0.0f;
            entry->loopCount = 0;
            entry->loopLimit = 0;
            entry->active = 0;
            entry->direction = PLAYBACK_DIR_FORWARD;
            entry->loopMode = PLAYBACK_LOOP_WRAP;
            entry->keyIndex = 0;
            entry->speed = 1;
            entry->motionFlags = 0;
            entry->scaleMode = 0;
        }
    } else {
        *outAnim = NULL;
    }
}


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
void modelAnimEntryAdvance(ModelAnimEntry *entry);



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
