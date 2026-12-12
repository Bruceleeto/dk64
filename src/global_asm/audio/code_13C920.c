#include "common.h"

extern u8 D_global_asm_807FF0F0;
extern u8 D_global_asm_807FF0F1;
extern s8 D_global_asm_807FF0F2;
extern u8 D_global_asm_807FF0F4[];
extern u8 D_global_asm_807FF0F6[];
extern u8 D_global_asm_807FF0F8[];

void updateCSPOutputChannelMode(s32 arg0, s32 arg1);

void configureCSPOutputMode(s32 arg0) {
    s32 sp24;

    D_global_asm_807FF0F0 = 0;
    D_global_asm_807FF0F1 = 0;
    D_global_asm_807FF0F2 = 0;
    switch ((u8)arg0) {
        case 1:
            D_global_asm_807FF0F1 = 1;
            break;
        case 3:
            D_global_asm_807FF0F2 = 1;
            break;
        case 4:
            D_global_asm_807FF0F0 = 1;
            break;
    }
    for (sp24 = 0; sp24 < 2; sp24++) {
        updateCSPOutputChannelMode(sp24, 0);
    }
}

void updateCSPOutputChannelMode(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        arg1 = D_global_asm_807FF0F8[arg0];
    }
    D_global_asm_807FF0F4[arg0] = 0;
    D_global_asm_807FF0F6[arg0] = 0;
    switch (arg1) {
        case 2:
            if (D_global_asm_807FF0F0 != 0) {
                D_global_asm_807FF0F6[arg0] = 1;
            }
            break;
        case 3:
            if (D_global_asm_807FF0F0 != 0) {
                D_global_asm_807FF0F4[arg0] = 1;
            }
            break;
        case 4:
            if (D_global_asm_807FF0F1 == 0) {
                D_global_asm_807FF0F4[arg0] = 1;
            }
            break;
        case 5:
            if (D_global_asm_807FF0F1 == 0) {
                D_global_asm_807FF0F4[arg0] = 1;
                D_global_asm_807FF0F6[arg0] = 1;
            }
            break;
    }
    D_global_asm_807FF0F8[arg0] = arg1;
}
