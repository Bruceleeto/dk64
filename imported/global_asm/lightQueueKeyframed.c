// lightQueueKeyframed: C from the decomp_dk64 repo (its src/global/63810_light_queue.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_lightQueueKeyframed
#include "common.h"
#include "actor.h"
#include "model.h"
#include "proto/global/5E020_hash_table.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/63810_light_queue.h"

typedef struct QueuedLightEntry {
    s16 lightId;
    u8 pad2[2];
    f32 x;
    f32 y;
    f32 z;
    s16 radius;
    s16 targetId;
    s16 activeRadius;
    u8 r;
    u8 g;
    u8 b;
    u8 pad19[3];
} QueuedLightEntry;


extern QueuedLightEntry D_global_asm_807F9070[];


typedef struct LightKeyframe {
    f32 intensity;
    u8 r;
    u8 g;
    u8 b;
    u8 pad7;
    s16 radius;
    s16 duration;
} LightKeyframe;


typedef struct LightKeyframeSet {
    LightKeyframe keys[5];
} LightKeyframeSet;
extern LightKeyframeSet D_global_asm_80748430[27];
extern s16 D_global_asm_80748A84;


void lightQueueKeyframed(u8 keyframeSetIndex, s16 lightId, f32 x, f32 y, f32 z, s16 activeRadius, f32 fade, s16 targetId) {
    u8 keyCount;
    s32 i;
    s32 cycleLength;
    s32 cyclePos;
    s32 accum;
    s32 next;
    f32 t;
    f32 fadeScale;
    f32 intensity;

    keyframeSetIndex--; // 1-based: model objects store 0 for no keyframed light
    if (D_global_asm_80748A84 == 0x1E) {
        return;
    }

    for (i = 0; i < D_global_asm_80748A84; i++) {
        if (lightId == D_global_asm_807F9070[i].lightId) {
            return;
        }
    }

    cycleLength = 0;
    keyCount = 0;
    for (i = 0; D_global_asm_80748430[keyframeSetIndex].keys[i].duration != 0; keyCount++, i++) {
        cycleLength += D_global_asm_80748430[keyframeSetIndex].keys[i].duration;
    }

    cyclePos = (s32)(lightId + object_timer) % cycleLength;
    accum = D_global_asm_80748430[keyframeSetIndex].keys[0].duration;
    i = 1;
    while (cyclePos >= accum) {
        accum += D_global_asm_80748430[keyframeSetIndex].keys[i].duration;
        i++;
    }

    i--;
    accum -= D_global_asm_80748430[keyframeSetIndex].keys[i].duration;
    cyclePos -= accum;
    t = (f32)cyclePos / D_global_asm_80748430[keyframeSetIndex].keys[i].duration;
    next = i + 1;
    if (next == keyCount) {
        next = 0;
    }

    if (fade < 0.8) {
        fadeScale = 1.0f;
    } else {
        fadeScale = 1.0 - ((fade - 0.8) / (1.0 - 0.8));
    }

    intensity = D_global_asm_80748430[keyframeSetIndex].keys[i].intensity + (D_global_asm_80748430[keyframeSetIndex].keys[next].intensity - D_global_asm_80748430[keyframeSetIndex].keys[i].intensity) * t;
    intensity *= fadeScale;

    D_global_asm_807F9070[D_global_asm_80748A84].r = (D_global_asm_80748430[keyframeSetIndex].keys[i].r + (D_global_asm_80748430[keyframeSetIndex].keys[next].r - D_global_asm_80748430[keyframeSetIndex].keys[i].r) * t) * intensity;
    D_global_asm_807F9070[D_global_asm_80748A84].g = (D_global_asm_80748430[keyframeSetIndex].keys[i].g + (D_global_asm_80748430[keyframeSetIndex].keys[next].g - D_global_asm_80748430[keyframeSetIndex].keys[i].g) * t) * intensity;
    D_global_asm_807F9070[D_global_asm_80748A84].b = (D_global_asm_80748430[keyframeSetIndex].keys[i].b + (D_global_asm_80748430[keyframeSetIndex].keys[next].b - D_global_asm_80748430[keyframeSetIndex].keys[i].b) * t) * intensity;
    D_global_asm_807F9070[D_global_asm_80748A84].radius = D_global_asm_80748430[keyframeSetIndex].keys[i].radius + (D_global_asm_80748430[keyframeSetIndex].keys[next].radius - D_global_asm_80748430[keyframeSetIndex].keys[i].radius) * t;
    D_global_asm_807F9070[D_global_asm_80748A84].x = x;
    D_global_asm_807F9070[D_global_asm_80748A84].y = y;
    D_global_asm_807F9070[D_global_asm_80748A84].z = z;
    D_global_asm_807F9070[D_global_asm_80748A84].targetId = targetId;
    D_global_asm_807F9070[D_global_asm_80748A84].activeRadius = activeRadius;
    D_global_asm_807F9070[D_global_asm_80748A84++].lightId = lightId;
}


extern s32 current_map;

extern Actor *gPlayerPointer;

extern s32 D_global_asm_807FBB68;
void lightFlushQueued(void);


extern ModelSlot *D_global_asm_807F6000;
void actorSetTargetSlotByte(s32 modelId, u8 keyframeSetIndex);

#endif
