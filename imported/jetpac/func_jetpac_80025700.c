// func_jetpac_80025700: C from the decomp_dk64 repo (its src/jetpac/1460_sprite_grid.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_jetpac_80025700
#include "common.h"
#include "jetpac.h"
#include "proto/global/1135F0_dl_texture.h"
#include "proto/jetpac/1460_sprite_grid.h"
#include "proto/jetpac/3060_collision_utils.h"
void jetpacInitGrid(void);
void func_jetpac_800254B8(TextureDescriptor *sprite, s32 x, s32 y, u8 *color, s32 flipFlag);


extern s32 D_jetpac_80045BD0;
void jetpacInitRdp(Gfx **glistp);


extern TextureDescriptor D_jetpac_80042BD0[][256];

extern u8 D_global_asm_807444FC;


void func_jetpac_80025700(TextureDescriptor *sprite, s32 x, s32 y, u8 *color, s32 flipFlag) {
    s32 ya;
    s32 h;
    s32 xd;
    TextureDescriptor *dst;
    s32 w;
    s32 dy;
    s32 yEnd;
    s32 dx;
    s32 xEnd;

    w = sprite->rectWidth - 1;
    h = sprite->rectHeight - 1;

    if (D_jetpac_80045BD0 < 0x100) {
        if (x < 0) {
            x += 0x100;
        }
        dy = 0;
        yEnd = y;
        if (h > 0) {
            do {
                yEnd += 8;
                yEnd &= 0xFFF8;
                yEnd -= y;
                dx = 0;
                xEnd = x;
                yEnd = MIN(yEnd, h);
                if (w > 0) {
                    do {
                        if (D_jetpac_80045BD0 >= 0x100) {
                            return;
                        }
                        dst = &D_jetpac_80042BD0[D_global_asm_807444FC][D_jetpac_80045BD0];
                        *(s32 *)(u32)&D_jetpac_80045BD0 = D_jetpac_80045BD0 + 1; // FAKE: indirect store (a direct str gets a .noalias re-emit that lets as1 hoist the sp reload above the sw)
                        *dst = *sprite;
                        xEnd += 8;
                        xEnd &= 0xFFF8;
                        xEnd -= x;
                        xEnd = MIN(xEnd, w);
                        if (flipFlag != 0) {
                            dst->s += w - xEnd;
                        } else {
                            dst->s += dx;
                        }
                        dst->t += dy;
                        dst->rectWidth = xEnd - dx + 1;
                        dst->rectHeight = yEnd - dy + 1;
                        ya = y + dy;
                        xd = x + dx;
                        xd = (xd >= 0x100) ? xd - 0x100 : xd;
                        func_jetpac_800254B8(dst, xd, ya, color, flipFlag);
                        dx = xEnd;
                        xEnd += x;
                    } while (dx < w);
                }
                dy = yEnd;
                yEnd += y;
            } while (dy < h);
        }
    }
}
void jetpacGridDraw(Gfx **glistp);

#endif
