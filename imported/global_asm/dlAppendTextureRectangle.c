// dlAppendTextureRectangle: C from the decomp_dk64 repo (its src/global/1135F0_dl_texture.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_dlAppendTextureRectangle
#include "common.h"
#include "render.h"
#include "proto/global/1135F0_dl_texture.h"
extern TextureDescriptor *D_global_asm_807550D0;

extern s16 D_global_asm_807FD9D0;

extern s16 D_global_asm_807FD9D2;

extern u8 D_global_asm_807FD9D4;

extern u8 D_global_asm_807FD9D5;
void dlAppendTextureLoad(Gfx **glistp, TextureDescriptor *texture);
void dlSetTextureScaleAndFlip(s16 scaleS, s16 scaleT, u8 flipS, u8 flipT);


void dlAppendTextureRectangle(Gfx **glistp, s16 screenX, s16 screenY) {
    Gfx *dl;
    f32 fx;
    f32 fy;
    f32 sx;
    f32 sy;
    s32 ix;
    s32 iy;
    s32 s;
    s32 t;
    s16 x1;
    s16 y1;
    s16 dsdx;
    s16 dtdy;

    dl = *glistp;
    if (D_global_asm_807550D0 != NULL) {
        fx = screenX * 0.25f;
        fy = screenY * 0.25f;
        ix = fx;
        s = (D_global_asm_807550D0->s - (fx - ix)) * 32.0f;
        iy = fy;
        t = (D_global_asm_807550D0->t - (fy - iy)) * 32.0f;
        sx = 1024.0f / D_global_asm_807FD9D0;
        sy = 1024.0f / D_global_asm_807FD9D2;
        x1 = (ix + D_global_asm_807550D0->rectWidth * sx) * 4.0f;
        y1 = (iy + D_global_asm_807550D0->rectHeight * sy) * 4.0f;
        if (D_global_asm_807FD9D4 != 0) {
            s += (D_global_asm_807550D0->rectWidth << 5) - 0x20;
            dsdx = -D_global_asm_807FD9D0;
        } else {
            dsdx = D_global_asm_807FD9D0;
        }
        if (D_global_asm_807FD9D5 != 0) {
            t += (D_global_asm_807550D0->rectHeight << 5) - 0x20;
            dtdy = -D_global_asm_807FD9D2;
        } else {
            dtdy = D_global_asm_807FD9D2;
        }
        gSPTextureRectangle(dl++, ix * 4, iy * 4, x1, y1, G_TX_RENDERTILE, s, t, dsdx, dtdy);
        *glistp = dl;
    }
}

#endif
