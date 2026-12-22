// modelAnimEntryBuildKeyMatrix: C from the decomp_dk64 repo (its src/global/54150_model_anim.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_modelAnimEntryBuildKeyMatrix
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



void modelAnimEntryBuildKeyMatrix(u8 key, f32 t, ModelBTrack *track, ModelBKey *keys, u8 scaleMode)
{
    u8 *frame;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 tx;
    f32 ty;
    f32 tz;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 factor;
    f32 next;
    f32 prev;
    f32 next2;
    f32 prev2;
    s32 pad[2];
    f32 work[4][4];
    f32 mtx[4][4];

    frame = D_global_asm_807F6BE0;
    next = keys[key + 1].rotX;
    prev = keys[key].rotX;
    rx = next - prev;
    if (rx < -180.0) {
        rx += 360.0;
    } else if (rx > 180.0) {
        rx -= 360.0;
    }
    rx *= t;
    rx += prev;
    next = keys[key + 1].rotY;
    prev = keys[key].rotY;
    ry = next - prev;
    if (ry < -180.0) {
        ry += 360.0;
    } else if (ry > 180.0) {
        ry -= 360.0;
    }
    ry *= t;
    ry += prev;
    next = keys[key + 1].rotZ;
    prev = keys[key].rotZ;
    rz = next - prev;
    if (rz < -180.0) {
        rz += 360.0;
    } else if (rz > 180.0) {
        rz -= 360.0;
    }
    rz *= t;
    rz += prev;
    tx = keys[key + 1].posX - keys[key].posX;
    tx *= t;
    tx += keys[key].posX;
    ty = keys[key + 1].posY - keys[key].posY;
    ty *= t;
    ty += keys[key].posY;
    tz = keys[key + 1].posZ - keys[key].posZ;
    tz *= t;
    tz += keys[key].posZ;
    next2 = keys[key + 1].scaleX;
    prev2 = keys[key].scaleX;
    sx = (next2 - prev2) * t + prev2;
    next2 = keys[key + 1].scaleY;
    prev2 = keys[key].scaleY;
    sy = (next2 - prev2) * t + prev2;
    next2 = keys[key + 1].scaleZ;
    prev2 = keys[key].scaleZ;
    sz = (next2 - prev2) * t + prev2;
    factor = ((scaleMode >> 4) & 0xF) * 0.125;
    switch (scaleMode & 0xF) {
    case ANIM_SCALED_NONE:
        break;
    case ANIM_SCALED_POS_X:
        tx *= factor;
        break;
    case ANIM_SCALED_POS_Y:
        ty *= factor;
        break;
    case ANIM_SCALED_POS_Z:
        tz *= factor;
        break;
    case ANIM_SCALED_ROT_X:
        rx *= factor;
        break;
    case ANIM_SCALED_ROT_Y:
        ry *= factor;
        break;
    case ANIM_SCALED_ROT_Z:
        rz *= factor;
        break;
    case ANIM_SCALED_SCALE_X:
        sx *= factor;
        break;
    case ANIM_SCALED_SCALE_Y:
        sy *= factor;
        break;
    case ANIM_SCALED_SCALE_Z:
        sz *= factor;
        break;
    }
    memcpy(work, frame + track->mtxPairOffset, sizeof(work));
    guScaleF(mtx, sx, sy, sz);
    guMtxCatF(work, mtx, work);
    matrixMakeRotationZ(mtx, rz);
    guMtxCatF(work, mtx, work);
    matrixMakeRotationY(mtx, ry);
    guMtxCatF(work, mtx, work);
    matrixMakeRotationX(mtx, rx);
    guMtxCatF(work, mtx, work);
    guTranslateF(mtx, tx, ty, tz);
    guMtxCatF(work, mtx, work);
    memcpy(mtx, frame + track->mtxPairOffset + sizeof(mtx), sizeof(mtx));
    guMtxCatF(work, mtx, work);
    guMtxF2L(work, (Mtx *)(frame + track->mtxOffset));
}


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
