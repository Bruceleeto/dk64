#include "common.h"


// handwritten asm, to rewrite in C
#ifndef __GNUC__
#pragma GLOBAL_ASM("hasm/global_asm/func_global_asm_8065C990.s")
#else
#include "hasm_c.h"

typedef struct {
    /* 0x00 */ f32 cosOuter;
    /* 0x04 */ f32 cosInner;
    /* 0x08 */ f32 coneScale;
    /* 0x0C */ f32 dirX;
    /* 0x10 */ f32 dirY;
    /* 0x14 */ f32 dirZ;
    /* 0x18 */ s32 rangeSq;
    /* 0x1C */ f32 invFalloffLength;
    /* 0x20 */ f32 falloffStart;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 r;
    /* 0x30 */ f32 g;
    /* 0x34 */ f32 b;
    /* 0x38 */ s16 x;
    /* 0x3A */ s16 y;
    /* 0x3C */ s16 z;
    /* 0x3E */ u8 type; // 0 point, else spot
    /* 0x3F */ u8 unk3F;
} LightSource;

extern f32 D_global_asm_807F7EEC; // ambient r
extern f32 D_global_asm_807F7EF0; // ambient g
extern f32 D_global_asm_807F7EF4; // ambient b

static u8 lightByte(f32 v) {
    s32 i = hasm_cvt_w_s(v);

    if (i > 0xFF) {
        i = 0xFF; // no lower clamp: sb keeps the low byte
    }
    return i;
}

// Vertex lighting: for each vertex in [start, end) (stride in vertices), ambient
// plus each light's colour times its intensity, scaled by 255 or by the vertex
// colour, written back as the vertex colour. Squared distances are 64-bit.
void func_global_asm_8065C990(Vtx *start, Vtx *end, s32 stride, LightSource *lights, s32 lightCount, s32 useVertexColor) {
    u8 *v = (u8 *)start;
    LightSource *lightsEnd = lights + lightCount;
    f32 scale = 255.0f; // only replaced by vertex colours, and kept across vertices

    while (v < (u8 *)end) {
        Vtx *vtx = (Vtx *)v;
        f32 r = D_global_asm_807F7EEC;
        f32 g = D_global_asm_807F7EF0;
        f32 b = D_global_asm_807F7EF4;
        s32 vx = vtx->v.ob[0];
        s32 vy = vtx->v.ob[1];
        s32 vz = vtx->v.ob[2];
        LightSource *l;

        for (l = lights; l != lightsEnd; l++) {
            s32 dx = vx - l->x;
            s32 dy = vy - l->y;
            s32 dz = vz - l->z;
            s64 d2 = (s64)dx * dx + (s64)dy * dy + (s64)dz * dz;
            f32 dist, t, k;

            if ((s64)l->rangeSq < d2) {
                continue;
            }
            if (l->type != 0) {
                f32 inv, dot;

                if (d2 == 0) {
                    continue;
                }
                dist = sqrtf((f32)d2);
                inv = 1.0f / dist;
                dot = ((f32)dx * inv) * l->dirX + ((f32)dy * inv) * l->dirY;
                dot = dot + ((f32)dz * inv) * l->dirZ;
                if (dot < l->cosOuter) {
                    k = 0.0f;
                } else {
                    if (dot < l->cosInner) {
                        k = (dot - l->cosOuter) * l->coneScale;
                    } else {
                        k = 1.0f;
                    }
                    if (!(dist < 300.0f)) {
                        if (dist < 1100.0f) {
                            k = k * (1.0f - (dist - 300.0f) / 800.0f);
                        } else {
                            k = 0.0f;
                        }
                    }
                }
            } else {
                dist = sqrtf((f32)d2);
                if (dist < l->falloffStart) {
                    k = 1.0f;
                } else {
                    t = (dist - l->falloffStart) * l->invFalloffLength;
                    if (!(t < 1.0f)) {
                        t = 1.0f;
                    }
                    k = 1.0f - t;
                }
            }
            r = r + l->r * k;
            g = g + l->g * k;
            b = b + l->b * k;
        }
        if (useVertexColor) {
            scale = vtx->v.cn[0];
        }
        r = r * scale;
        if (useVertexColor) {
            scale = vtx->v.cn[1];
        }
        g = g * scale;
        if (useVertexColor) {
            scale = vtx->v.cn[2];
        }
        b = b * scale;
        vtx->v.cn[0] = lightByte(r);
        vtx->v.cn[1] = lightByte(g);
        vtx->v.cn[2] = lightByte(b);
        v += stride << 4;
    }
}
#endif
