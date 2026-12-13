// screenBlurApply: C from the decomp_dk64 repo (its src/global/2DE90_screen_wipe.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_screenBlurApply
#include "common.h"
#include "proto/boot/3630_string.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/10E1D0_screen_transition.h"
#include "proto/global/15050_heap.h"
#include "proto/global/2DE90_screen_wipe.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/69E60_actor_physics.h"

extern s8 sScreenWipeActive;
extern u8 sScreenWipeCooldown;
extern s32 sScreenWipeMtxReady;
extern s32 D_global_asm_80747B28;
extern u8 *D_global_asm_80747B2C;
extern s32 D_global_asm_80747B30;
extern s32 D_global_asm_80747B34;
extern s32 D_global_asm_80747B38;
extern s32 D_global_asm_80747B3C;
extern u8 sScreenBufferAllocated;
extern f32 sScreenRectWidth;
extern f32 sScreenRectHeight;
extern f32 D_80747B4C;
extern f32 D_80747B50;
void screenWipeReset(void);
u8 screenWipeGetState(void);
u8 screenWipeGetCooldown(void);


extern u16 *D_global_asm_80744470[];

extern s16 D_global_asm_80744490;

extern s16 D_global_asm_80744494;

extern u8 D_global_asm_807444FC;

extern s8 sScreenWipeType;

extern s16 sScreenWipePos;

extern s16 sScreenWipeSplitPos;

extern f32 sScreenWipeInnerRadius;

extern f32 sScreenWipeSweepAngle;

extern u16 *D_global_asm_807F5D80;
void screenWipeStart(u8 arg0);


extern Gfx D_1000118;

extern Mtx D_2000140;

extern u32 D_global_asm_80744478;

extern s16 gGfxScreenLeft;

extern s16 gGfxScreenTop;

extern s16 gGfxScreenRight;

extern s16 gGfxScreenBottom;

extern f32 sScreenWipeOuterRadius;

extern Mtx sScreenWipeScaleMtx;
Gfx *screenWipeDraw(Gfx *glist);
void screenWipeAlphaRadialSweep(s32 x, s32 y, Vtx *vtx);
void screenWipeAlphaFromCorner(s32 x, s32 y, Vtx *vtx);
void screenWipeAlphaFromCentre(s32 x, s32 y, Vtx *vtx);
void screenWipeAlphaByDistance(s32 x, s32 y, Vtx *vtx, s32 originX, s32 originY);
void blurBuildDivTable(void);



// The image's pixels are big-endian (RDRAM order) on the PC too, as in webby-kong's port.
#ifdef TARGET_PC
#define PIX_IN(v) ((u16)__builtin_bswap16(v))
#define PIX_OUT(v) ((u16)__builtin_bswap16(v))
#else
#define PIX_IN(v) (v)
#define PIX_OUT(v) (v)
#endif

void screenBlurApply(void) {
    u16 *src;
    s32 row;
    u16 *dst;
    u8 *lut;
    s32 sumR;
    s32 sumG;
    s32 sumB;
    s32 i;
    s32 idx;
    u32 pix;
    u8 r[0x34];
    u8 g[0x34];
    u8 b[0x34];
    u8 vr;
    u8 vg;
    u8 vb;

    src = D_global_asm_807F5D80;
    dst = D_global_asm_807F5D80;
    lut = D_global_asm_80747B2C;
    if ((D_global_asm_80747B2C == NULL) || (D_global_asm_80747B3C < D_global_asm_80747B38)) {
        if (D_global_asm_80747B2C != NULL) {
            free(D_global_asm_80747B2C);
            D_global_asm_80747B2C = NULL;
        }
    } else {
        for (row = 0; row < D_global_asm_80747B34; row++) {
            sumR = 0;
            sumB = 0;
            sumG = 0;
            for (i = 0; i < D_global_asm_80747B28; i++) {
                r[i] = 0;
                g[i] = 0;
                b[i] = 0;
            }
            idx = D_global_asm_80747B28 / 2;
            for (i = 0; i < D_global_asm_80747B28 / 2; i++, idx++) {
                pix = PIX_IN(*src++);
                vr = (pix >> 11) & 0x1F;
                r[idx] = vr;
                sumR += vr;
                vg = (pix >> 6) & 0x1F;
                g[idx] = vg;
                sumG += vg;
                vb = (pix >> 1) & 0x1F;
                b[idx] = vb;
                sumB += vb;
            }
            idx = 0;
            for (i = 0; i < D_global_asm_80747B30 - D_global_asm_80747B28 / 2; i++, idx++) {
                pix = PIX_IN(*src++);
                if (idx >= D_global_asm_80747B28) {
                    idx = 0;
                }
                vr = (pix >> 11) & 0x1F;
                sumR -= r[idx];
                r[idx] = vr;
                sumR += vr;
                vg = (pix >> 6) & 0x1F;
                sumG -= g[idx];
                g[idx] = vg;
                sumG += vg;
                vb = (pix >> 1) & 0x1F;
                sumB -= b[idx];
                b[idx] = vb;
                sumB += vb;
                *dst++ = PIX_OUT(1 | (lut[sumB] << 1) | (lut[sumG] << 6) | (lut[sumR] << 11));
            }
            for (i = D_global_asm_80747B30 - D_global_asm_80747B28 / 2; i < D_global_asm_80747B30; i++, idx++) {
                if (idx >= D_global_asm_80747B28) {
                    idx = 0;
                }
                sumR -= r[idx];
                sumG -= g[idx];
                sumB -= b[idx];
                r[idx] = 0;
                g[idx] = 0;
                b[idx] = 0;
                *dst++ = PIX_OUT(1 | (lut[sumB] << 1) | (lut[sumG] << 6) | (lut[sumR] << 11));
            }
        }
        D_global_asm_80747B38++;
    }
}


extern u8 *sScreenBuffer;
void screenBufferAllocate(void);
void screenBufferFree(void);
void screenRectSetSize(s32 width, s32 height);
Gfx *gfxPassThrough(Gfx *glist);

#endif
