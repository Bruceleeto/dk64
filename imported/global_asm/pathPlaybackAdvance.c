// pathPlaybackAdvance: C from the decomp_dk64 repo (its src/global/127B00_path_playback.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_pathPlaybackAdvance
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
s32 pathPlaybackStart(Actor *owner, s32 pathId, u8 prependStartPoint, f32 x, f32 y, f32 z, u8 pointFlag);
void pathPlaybackSetSpeed(s32 slot, u8 stepSpeed);
void pathPlaybackSetLooping(s32 slot, u8 isLooping);
void pathPlaybackSetLoopMode(s32 slot, u8 loopMode);
void pathPlaybackSetLoopLimit(s32 slot, s32 loopLimit);
void pathPlaybackSetActive(s32 slot, u8 active);
void pathPlaybackSetDirection(s32 slot, u8 direction);
void pathPlaybackStopForActor(Actor *actor);
void pathPlaybackFree(s32 slot);


void pathPlaybackAdvance(s32 slot) {
    PathPlayback *pb;
    PathEntry *path;
    f32 step;
    f32 ratio;
    s32 next;
    s32 tmp;
    s32 limit;
    s32 quot;
    s32 loops;
    s32 whole;
    s32 span;

    if (slot != -1 && D_global_asm_807FDBF8[slot] != NULL && (pb = D_global_asm_807FDBF8[slot])->active != 0) {
        path = &pb->path;
        if (pb->isLooping == 0) {
            next = pb->pointIndex + 1;
        } else {
            tmp = pb->pointIndex + 1;
            if (tmp >= path->count) {
                next = tmp % (path->count - 1);
            } else {
                next = tmp;
            }
        }
        ratio = ((path->points[next].speed - path->points[pb->pointIndex].speed) * pb->t + path->points[pb->pointIndex].speed) / 300.0;
        step = pb->stepSpeed * ratio;
        switch (pb->direction) {
        case PLAYBACK_DIR_FORWARD:
            pb->t += step;
            pb->pointIndex += (s32)pb->t;
            pb->t -= (s32)pb->t;
            if (pb->isLooping == 0) {
                limit = pb->path.count - 1;
            } else {
                limit = pb->path.count;
            }
            if (pb->pointIndex >= limit) {
                span = pb->path.count - 1;
                quot = pb->pointIndex / span;
                pb->loopCount += quot;
                if (pb->loopCount >= pb->loopLimit && pb->loopLimit != -1) {
                    pb->pointIndex = pb->path.count - 2;
                    pb->active = 0;
                    pb->t = 1.0f;
                    if (pb->loopMode == PLAYBACK_LOOP_PING_PONG) {
                        pb->direction = PLAYBACK_DIR_REVERSE;
                    }
                } else {
                    switch (pb->loopMode) {
                    case PLAYBACK_LOOP_WRAP:
                        if (pb->isLooping == 0) {
                            pb->pointIndex = pb->pointIndex % span;
                        } else {
                            pb->pointIndex = pb->pointIndex % pb->path.count;
                        }
                        break;
                    case PLAYBACK_LOOP_PING_PONG:
                        if (quot != 0) {
                            pb->direction = PLAYBACK_DIR_REVERSE;
                            pb->pointIndex = pb->path.count - 2;
                            pb->t = 1.0f;
                        }
                        break;
                    }
                }
            }
            break;
        case PLAYBACK_DIR_REVERSE:
            pb->t -= step;
            if (pb->t < 0.0) {
                whole = (s32)pb->t - 1;
                pb->pointIndex += whole;
                pb->t -= whole;
            }
            if (pb->pointIndex < 0) {
                pb->loopCount += -pb->pointIndex / pb->path.count + 1;
                if (pb->loopCount >= pb->loopLimit && pb->loopLimit != -1) {
                    pb->pointIndex = 0;
                    pb->active = 0;
                    pb->t = 0.0f;
                    if (pb->loopMode == PLAYBACK_LOOP_PING_PONG) {
                        pb->direction = PLAYBACK_DIR_FORWARD;
                    }
                } else {
                    switch (pb->loopMode) {
                    case PLAYBACK_LOOP_WRAP:
                        pb->pointIndex = -pb->pointIndex % (pb->path.count - 1);
                        if (pb->pointIndex != 0) {
                            pb->pointIndex = pb->path.count - pb->pointIndex - 1;
                        }
                        break;
                    case PLAYBACK_LOOP_PING_PONG:
                        loops = -pb->pointIndex / pb->path.count + 1;
                        if (loops) {
                            pb->direction = PLAYBACK_DIR_FORWARD;
                            pb->pointIndex = 0;
                            pb->t = 0.0f;
                        }
                        break;
                    }
                }
            }
            break;
        }
    }
}
void pathPlaybackGetPosition(s32 slot, f32 *outX, f32 *outY, f32 *outZ);
u8 pathPlaybackIsActive(s32 slot);
void pathSplineSample(s32 pathId, s32 pointIndex, f32 t, f32 *outX, f32 *outY, f32 *outZ);
void pathFindClosestPoint(s32 pathId, f32 x, f32 y, f32 z, s32 *outPointIndex, f32 *outT);
void pathRefineClosestPoint(s32 pathId, f32 x, f32 y, f32 z, s32 *outPointIndex, f32 *outT);
f32 pathSplineDistance(s32 pathId, f32 x, f32 y, f32 z, s32 pointIndex, f32 t);
s16 pathEntryCount(s32 pathId);

#endif
