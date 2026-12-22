// lightCheckVolumeBounds: C from the decomp_dk64 repo (its src/global/5E2F0_light.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_lightCheckVolumeBounds
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "render.h"
#include "sched.h"
#include "proto/global/126260_command_queue.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/69E60_actor_physics.h"
extern s16 gLightVolumeCount;
extern s32 gShadowLitAlpha;
extern s32 gShadowAmbientAlpha;


extern u8 gLightNextFlags;

extern s16 gLightNextOwnerId;

extern s16 gLightNextActiveRadius;
void lightSetFlags(u8 flags);
void lightSetTargetId(s16 targetId);
void lightSetRadius(s16 radius);


extern f32 *D_global_asm_8076A0B4;

extern f32 *D_global_asm_8076A0B8;

extern f32 *D_global_asm_8076A0BC;
void lightGetColor(f32 *outR, f32 *outG, f32 *outB, s16 index);


extern s32 D_global_asm_807F6C28;
void lightSetColor(f32 r, f32 g, f32 b, s16 index);


extern f32 *gChunkLightTargetR;

extern f32 *gChunkLightTargetG;

extern f32 *gChunkLightTargetB;
void lightCopyTargetColors(s16 index);
void lightSetTargetColor(f32 r, f32 g, f32 b, s16 index);
void lightLerpColors(f32 r, f32 g, f32 b, f32 t, s16 index);


extern f32 gLightDefaultCosInner;

extern f32 gLightDefaultCosOuter;

extern f32 gLightDefaultConeScale;

extern f32 gLightNextCosInner;

extern f32 gLightNextCosOuter;

extern f32 gLightNextConeScale;

extern f32 gLightNextInnerAngle;

extern f32 gLightNextOuterAngle;

extern s16 gLightNextRange;
void lightInitGlobals(void);
void lightClearCount(void);


extern s16 D_global_asm_807F7EC8;
void lightClearActiveCount(void);
void lightSetFovAngles(f32 angleA, f32 angleB);
void lightSetDistanceThreshold(s16 dist);


typedef struct LightVolume {
    /* 0x00 */ f32 innerAngle;
    /* 0x04 */ f32 cosInner;
    /* 0x08 */ f32 outerAngle;
    /* 0x0C */ f32 cosOuter;
    /* 0x10 */ f32 coneScale;
    /* 0x14 */ f32 radius;
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ f32 z;
    /* 0x24 */ f32 targetX;
    /* 0x28 */ f32 targetY;
    /* 0x2C */ f32 targetZ;
    /* 0x30 */ s16 ownerId;
    /* 0x32 */ s16 activeRadius;
    /* 0x34 */ s16 range;
    /* 0x36 */ u8 r;
    /* 0x37 */ u8 g;
    /* 0x38 */ u8 b;
    /* 0x39 */ u8 type;
    /* 0x3A */ u8 flags;
    /* 0x3B */ u8 pad3B;
} LightVolume;


extern LightVolume gLightVolumes[];
void createLight(f32 x, f32 y, f32 z, f32 targetX, f32 targetY, f32 targetZ, f32 radius, u8 type, u8 r, u8 g, u8 b);


extern u8 cc_number_of_players;
void lightApplyToActors(void);


extern LightTrigger D_global_asm_807F7BC8[];

extern s16 gLightCandidateCount;
s16 lightCollectVolumesInBounds(f32 x, f32 y, f32 z, s16 minX, s16 minY, s16 minZ, s16 maxX, s16 maxY, s16 maxZ, s32 targetId, u8 *outFlag);
void lightAddDedupEntry(s16 index);


extern PlanePoly D_global_asm_807F5E68[];


s32 lightCheckVolumeBounds(LightVolume *light, f32 x, f32 y, f32 z, s16 minX, s16 minY, s16 minZ, s16 maxX, s16 maxY, s16 maxZ, s32 targetId) {
    Mtx viewMtx;
    f32 dx, dy;

    if ((light->flags & 2) && (targetId != light->ownerId) && (minX != -0x8000)) {
        return 0;
    }

    dx = light->x - x;
    dy = light->y - y;
    if (sqrtf((dx * dx) + (dy * dy) + ((light->z - z) * (light->z - z))) < light->activeRadius) {
        if (minX == -0x8000) {
            return 1;
        }
        switch (light->type) {
        case LIGHT_POINT:
            if ((light->x < minX - light->radius) ||
                (light->y < minY - light->radius) ||
                (light->z < minZ - light->radius) ||
                (maxX + light->radius < light->x) ||
                (maxY + light->radius < light->y) ||
                (maxZ + light->radius < light->z)) {
                return 0;
            }
            return 1;
        case LIGHT_SPOT:
            guLookAt(&viewMtx, light->x, light->y, light->z, (light->x == light->targetX) ? (light->targetX + 0.2f) : light->targetX, light->targetY, light->targetZ, 0.0f, 1.0f, 0.0f);
            frustumCalculateCornerRays(light->outerAngle * 2, 1.0f, light->range);
            frustumCornersTransformByInverse(&viewMtx);
            frustumOrientPolyNormals(light->x, light->y, light->z, D_global_asm_807F5E68, D_global_asm_807F5E20[0]);
            planeFromTwoPoints(light->x, light->y, light->z, light->targetX, light->targetY, light->targetZ);
            return mapBspBoxInFrustum(minX, minY, minZ, maxX, maxY, maxZ, light->x, light->y, light->z, light->range, D_global_asm_807F5E68);
        }
        return 0;
    }
    return 0;
}




extern PlayerStruct *character_change_array;

extern u8 D_global_asm_80750AB4;
s32 lightCheckPlayerDistance(LightVolume *light);
void lightSampleColorAtPosition(f32 x, f32 y, f32 z, s16 radius, u8 *outR, u8 *outG, u8 *outB, s16 chunk);

#endif
