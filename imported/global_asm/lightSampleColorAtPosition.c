// lightSampleColorAtPosition: C from the decomp_dk64 repo (its src/global/5E2F0_light.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_lightSampleColorAtPosition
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
s32 lightCheckVolumeBounds(LightVolume *light, f32 x, f32 y, f32 z, s16 minX, s16 minY, s16 minZ, s16 maxX, s16 maxY, s16 maxZ, s32 targetId);




extern PlayerStruct *character_change_array;

extern u8 D_global_asm_80750AB4;
s32 lightCheckPlayerDistance(LightVolume *light);





void lightSampleColorAtPosition(f32 x, f32 y, f32 z, s16 radius, u8 *outR, u8 *outG, u8 *outB, s16 chunk) {
    s32 i;
    f32 r;
    f32 g;
    f32 b;
    f32 dist;
    f32 dot;
    f32 factor;
    if (mapChunkIsInUse(chunk) == 0) {
        *outR = *outG = *outB = 0xFF;
        return;
    }
    if (D_global_asm_807F7EC8 == 0) {
        *outR = (s32)(D_global_asm_8076A0B4[chunk] * 255.0f);
        *outG = (s32)(D_global_asm_8076A0B8[chunk] * 255.0f);
        *outB = (s32)(D_global_asm_8076A0BC[chunk] * 255.0f);
        return;
    }
    r = D_global_asm_8076A0B4[chunk]; g = D_global_asm_8076A0B8[chunk]; b = D_global_asm_8076A0BC[chunk];  // LAYOUT: one line changes as1 scheduling of the three loads

    for (i = 0; i < D_global_asm_807F7EC8; i++) {
        switch (D_global_asm_807F7BC8[i].type) {
        case LIGHT_SPOT: {
            f32 d[3];
            f32 n[3];
            d[0] = x - D_global_asm_807F7BC8[i].x / 3;
            d[1] = y - D_global_asm_807F7BC8[i].y / 3;
            d[2] = z - D_global_asm_807F7BC8[i].z / 3;
            dist = sqrtf((d[0] * d[0]) + (d[1] * d[1]) + (d[2] * d[2]));
            if (dist == 0.0f) {
                dist = 0.1f;
            }
            n[0] = d[0] / dist;
            n[1] = d[1] / dist;
            n[2] = d[2] / dist;
            dot = (n[0] * D_global_asm_807F7BC8[i].dirX) + (n[1] * D_global_asm_807F7BC8[i].dirY) + (n[2] * D_global_asm_807F7BC8[i].dirZ);
            if (dot < 0.0f) {
                dot = 0.0f;
            }
            if (D_global_asm_807F7BC8[i].cosOuter <= dot) {
                if (D_global_asm_807F7BC8[i].cosInner <= dot) {
                    dot = 1.0f;
                } else {
                    dot -= D_global_asm_807F7BC8[i].cosOuter;
                    dot *= D_global_asm_807F7BC8[i].coneScale;
                }
                if (dist > 300.0) {
                    if (dist > 1100.0) {
                        dot = 0.0f;
                    } else {
                        dot = dot * (1.0 - ((dist - 300.0) / 800.0));
                    }
                }
                r += D_global_asm_807F7BC8[i].r * dot;
                g += D_global_asm_807F7BC8[i].g * dot;
                b += D_global_asm_807F7BC8[i].b * dot;
            }
            break;
        }
        case LIGHT_POINT: {
            f32 dx;
            f32 dy;
            f32 dz;
            f32 edgeDist;
            f32 range;
            f32 fadeLength;
            dz = (D_global_asm_807F7BC8[i].z / 3) - z;
            dx = (D_global_asm_807F7BC8[i].x / 3) - x;
            dy = (D_global_asm_807F7BC8[i].y / 3) - y;
            dist = sqrtf((dz * dz) + ((dx * dx) + (dy * dy)));
            edgeDist = dist - radius;
            if (dist <= radius) {
                edgeDist = 0.1f;
            }
            range = D_global_asm_807F7BC8[i].fadeStart / 3.0f;
            if (edgeDist < range) {
                r += D_global_asm_807F7BC8[i].r;
                g += D_global_asm_807F7BC8[i].g;
                b += D_global_asm_807F7BC8[i].b;
            } else {
                edgeDist -= range;
                fadeLength = (1.0f / D_global_asm_807F7BC8[i].invFadeLength) / 3.0f;
                fadeLength -= range;
                if (edgeDist < fadeLength) {
                    factor = 1.0f - (edgeDist / fadeLength);
                    r += D_global_asm_807F7BC8[i].r * factor;
                    g += D_global_asm_807F7BC8[i].g * factor;
                    b += D_global_asm_807F7BC8[i].b * factor;
                }
            }
            break;
        }
        }
    }
    if (r > 1.0f) {
        r = 1.0f;
    }
    if (g > 1.0f) {
        g = 1.0f;
    }
    if (b > 1.0f) {
        b = 1.0f;
    }
    *outR = (s32)(r * 255.0f);
    *outG = (s32)(g * 255.0f);
    *outB = (s32)(b * 255.0f);
}

#endif
