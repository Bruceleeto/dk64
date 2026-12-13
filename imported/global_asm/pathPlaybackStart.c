// pathPlaybackStart: C from the decomp_dk64 repo (its src/global/127B00_path_playback.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_pathPlaybackStart
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "proto/global/127B00_path_playback.h"
#include "proto/global/15050_heap.h"
#include "proto/global/2C700_spline.h"
#include "proto/global/6AD90_collision.h"

typedef struct PathPoint {
    s16 floorY;
    s16 x;
    s16 y;
    s16 z;
    u8 speed;
    u8 unk9;
} PathPoint;


typedef struct PathEntry {
    PathPoint *points;
    s16 count;
} PathEntry;



typedef struct PathPlayback {
    Actor *owner;
    PathEntry path;
    f32 t;
    s32 pointIndex;
    u8 direction;
    u8 loopMode;
    u8 isLooping;
    u8 pad17;
    s32 loopLimit;
    s32 loopCount;
    u8 stepSpeed;
    u8 active;
    u8 pad22[0xA];
} PathPlayback;


extern PathEntry *D_global_asm_807FDB90[];
void pathFreeAsset(s32 assetId);


extern PathPlayback *D_global_asm_807FDBF8[];
void pathTableLoad(s16 *src);
s32 pathExists(u8 pathId);



s32 pathPlaybackStart(Actor *owner, s32 pathId, u8 prependStartPoint, f32 x, f32 y, f32 z, u8 pointFlag) {
    PathEntry *path;
    s32 i;
    s32 found;
    PathPlayback *pad;
    PathPoint startPoint;
    s32 extra;
    s32 j;
    s32 dstOff;
    s32 srcOff;

    i = 0;
    found = 0;
    extra = 0;
    if (D_global_asm_807FDB90[pathId] == NULL) {
        return -1;
    }
    while (i < 0x20 && !found) {
        if (D_global_asm_807FDBF8[i] == NULL) {
            found = 1;
        } else {
            i++;
        }
    }
    if (!found) {
        return -1;
    }
    if (D_global_asm_807FDB90[pathId]->count == 1 && !prependStartPoint) {
        return -1;
    }
    D_global_asm_807FDBF8[i] = malloc(sizeof(PathPlayback));
    path = &D_global_asm_807FDBF8[i]->path;
    path->count = D_global_asm_807FDB90[pathId]->count;
    path->points = malloc(path->count * sizeof(PathPoint) + sizeof(PathPoint));
    if (prependStartPoint != 0) {
        path->count++;
        startPoint.speed = pointFlag;
        startPoint.x = x;
        startPoint.y = y;
        startPoint.z = z;
        memcpy(path->points, &startPoint, sizeof(PathPoint));
        extra = 1;
    }
    for (j = 0, dstOff = extra * sizeof(PathPoint), srcOff = 0; j < D_global_asm_807FDB90[pathId]->count; j++) {
        memcpy((u8 *)path->points + dstOff, (u8 *)D_global_asm_807FDB90[pathId]->points + srcOff, sizeof(PathPoint));
        srcOff += sizeof(PathPoint);
        dstOff += sizeof(PathPoint);
    }
    D_global_asm_807FDBF8[i]->owner = owner;
    D_global_asm_807FDBF8[i]->t = 0.0f;
    D_global_asm_807FDBF8[i]->loopCount = 0;
    D_global_asm_807FDBF8[i]->pointIndex = 0;
    D_global_asm_807FDBF8[i]->isLooping = 0;
    D_global_asm_807FDBF8[i]->loopMode = PLAYBACK_LOOP_WRAP;
    D_global_asm_807FDBF8[i]->direction = PLAYBACK_DIR_FORWARD;
    D_global_asm_807FDBF8[i]->loopLimit = 1;
    D_global_asm_807FDBF8[i]->active = 0;
    D_global_asm_807FDBF8[i]->stepSpeed = 1;
    return i;
}
void pathPlaybackSetSpeed(s32 slot, u8 stepSpeed);
void pathPlaybackSetLooping(s32 slot, u8 isLooping);
void pathPlaybackSetLoopMode(s32 slot, u8 loopMode);
void pathPlaybackSetLoopLimit(s32 slot, s32 loopLimit);
void pathPlaybackSetActive(s32 slot, u8 active);
void pathPlaybackSetDirection(s32 slot, u8 direction);
void pathPlaybackStopForActor(Actor *actor);
void pathPlaybackFree(s32 slot);
void pathPlaybackAdvance(s32 slot);
void pathPlaybackGetPosition(s32 slot, f32 *outX, f32 *outY, f32 *outZ);
u8 pathPlaybackIsActive(s32 slot);
void pathSplineSample(s32 pathId, s32 pointIndex, f32 t, f32 *outX, f32 *outY, f32 *outZ);
void pathFindClosestPoint(s32 pathId, f32 x, f32 y, f32 z, s32 *outPointIndex, f32 *outT);
void pathRefineClosestPoint(s32 pathId, f32 x, f32 y, f32 z, s32 *outPointIndex, f32 *outT);
f32 pathSplineDistance(s32 pathId, f32 x, f32 y, f32 z, s32 pointIndex, f32 t);
s16 pathEntryCount(s32 pathId);

#endif
