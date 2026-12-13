#include "common.h"

// rodata
const char D_global_asm_8075DC20[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ.-?{}:=0123456789<>m)!@#$%^&cab";

typedef struct {
    s16 x_start;
    u8 width;
    u8 unk3;
} Struct80754A18_inner;

typedef struct {
    Struct80754A18_inner character[96];
} Struct80754A18;

extern void **D_global_asm_807FD7F0; // Array of 43 texture pointers
extern u8 *D_global_asm_807FD7F4; // Array of 43 u8's
extern Struct80754A18 *D_global_asm_80754A18[7];
extern Struct80754A34 D_global_asm_80754A34[];

s32 textBlitGlyph(u8, s32, s32, s16, s32, s8 *, s32);

void func_global_asm_806FB480(void) {

}

void textBlitNoop100180(void) {

}

#if !defined(NONMATCHING) || defined(NMOFF_textBlitGlyph)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_100180/textBlitGlyph.s")
#else
// C: imported/global_asm/textBlitGlyph.c (tools/import_fn.py)
#endif

#if !defined(NONMATCHING) || defined(NMOFF_textBlitString)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_100180/textBlitString.s")
#else
// C: imported/global_asm/textBlitString.c (tools/import_fn.py)
#endif

void textBlitDash(s32 arg0) {
    s8 sp2F;

    sp2F = 0;
    textFontLoadSheet(2);
    textBlitGlyph(D_global_asm_80754A18[0]->character[0x5F].width, arg0, (s32)D_global_asm_807FD7F0[2], D_global_asm_80754A18[0]->character[0x5F].x_start, 2, &sp2F, 0x30);
}

s8 textMapCharToGlyph(s16, u8 *);

// Jumptable, doable, string processing
// Matches outside of rodata
#if !defined(NONMATCHING) || defined(NMOFF_textMapCharToGlyph)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_100180/textMapCharToGlyph.s")
#else
// C: imported/global_asm/textMapCharToGlyph.c (tools/import_fn.py)
#endif

typedef struct {
    u8 unk0[57];
} Struct806FB914_0;

typedef struct {
    u8 unk0[58];
} Struct806FB914_1;

typedef struct {
    u8 unk0[48];
} Struct806FB914_2;

typedef struct {
    u8 unk0[13];
} Struct806FB914_3;

extern Struct806FB914_0 D_global_asm_80754A64;
extern Struct806FB914_2 D_global_asm_80754AA0;

/*
s8 textMapCharToGlyph(s16 arg0, u8 *arg1) {
    s8 ret;
    Struct806FB914_0 spA4;
    Struct806FB914_2 sp74;

    ret = 0;
    switch (arg0) {
        case 0:
            switch (*arg1) {
                case 0x2E:
                case 0x67:
                case 0x70:
                case 0x71:
                case 0x80:
                    ret = 2;
                    break;
                case 0x61:
                case 0x79:
                    ret = 1;
                    break;
            }
            *arg1 -= 0x21;
            break;
        case 1:
            spA4 = D_global_asm_80754A64;
            *arg1 = _strchr(spA4.unk0, *arg1) - spA4.unk0;
            break;
        case 6:
            sp74 = D_global_asm_80754AA0;
            *arg1 = _strchr(sp74.unk0, *arg1) - sp74.unk0;
            break;
        case 2:
        {
            const char sp38[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ.-?{}:=0123456789<>m)!@#$%^&cab";
            *arg1 = _strchr(sp38, *arg1) - sp38;
            break;
        }
        case 3:
        case 7:
        {
            const char sp28[] = "0123456789%/";
            *arg1 = _strchr(sp28, *arg1) - sp28;
            break;
        }
        case 4:
            if (*arg1 == 0x40) {
                *arg1 = 0x60;
            } else {
                *arg1 = *arg1 - 0x21;
            }
            break;
        case 5:
            *arg1 -= 0x21;
            break;
    }
    return ret;
}
*/

void textFontInitTables(void) {
    D_global_asm_807FD7F0 = malloc(sizeof(s32) * 43);
    heapClearBlock(D_global_asm_807FD7F4 = malloc(sizeof(u8) * 43));
}

void *textFontLoadSheet(s16 textureIndex) {
    if (!D_global_asm_807FD7F4[textureIndex]) {
        // Texture
        D_global_asm_807FD7F0[textureIndex] = getPointerTableFile(TABLE_14_TEXTURES_HUD, textureIndex, 1, 1);
        D_global_asm_807FD7F4[textureIndex] = 3;
    } else {
        D_global_asm_807FD7F4[textureIndex] = 3;
    }
    return D_global_asm_807FD7F0[textureIndex];
}

void textFontAgeSheets(void) {
    s16 i, k, j;

    i = 0;
    for (j = 0; j < 8; j++) {
        for (k = 0; k < D_global_asm_80754A34[j].file_count; k++) {
            if (D_global_asm_807FD7F4[i++]) {
                if (--D_global_asm_807FD7F4[i - 1] == 0) {
                    assetFreeBuffer(D_global_asm_807FD7F0[i - 1], 0x156, 0x23);
                }
            }
        }
    }
}

s32 getCenterOfString(s16 renderStyle, u8 *string) {
    u32 len;
    u8 ch;

    len = 0;
    if (renderStyle & 0x80) {
        renderStyle ^= 0x80;
        return strlen(string) * D_global_asm_80754A34[renderStyle].kerning_animation;
    }

    while (ch = *string++) {
        if (ch == ' ') {
            len += D_global_asm_80754A34[renderStyle].kerning_space;
        } else {
            textMapCharToGlyph(renderStyle, &ch);
            len += D_global_asm_80754A18[renderStyle]->character[ch].width;
        }
        len += D_global_asm_80754A34[renderStyle].kerning_character;
    }

    return len;
}

s16 textCountNonSpace(u8 *string) {
    s16 count;

    count = 0;
    while (*string++) {
        if (string[-1] != ' ') {
            count++;
        }
    }
    return count;
}

Gfx *textLoadFontSheetGfx(Gfx *dl, u8 arg1, s16 arg2) {
    s16 textureIndex;

    textureIndex = (D_global_asm_80754A34[arg1].width + arg2) - 1;
    textFontLoadSheet(textureIndex);
    switch (arg1) {
        case 6:
            gDPLoadTextureBlock(dl++, OS_PHYSICAL_TO_K0(D_global_asm_807FD7F0[textureIndex]),
                     G_IM_FMT_IA, G_IM_SIZ_8b, 176, 13, 0,
                     G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                     G_TX_NOMASK, G_TX_NOMASK,
                     G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 0:
            gDPSetTextureImage(dl++, G_IM_FMT_IA, G_IM_SIZ_16b, 1, OS_PHYSICAL_TO_K0(D_global_asm_807FD7F0[textureIndex]));\
            gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPLoadSync(dl++);\
            gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 2047, 64);\
            gDPPipeSync(dl++);\
            gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_4b, 32, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x07FC, 0x003C);\
            break;
        case 1:
            gDPLoadTextureBlock(dl++, OS_PHYSICAL_TO_K0(D_global_asm_807FD7F0[textureIndex]),
                     G_IM_FMT_RGBA, G_IM_SIZ_16b, 76, 24, 0,
                     G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                     G_TX_NOMASK, G_TX_NOMASK,
                     G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 2:
            gDPSetTextureImage(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, OS_PHYSICAL_TO_K0(D_global_asm_807FD7F0[textureIndex]));\
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPLoadSync(dl++);\
            gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1023, 64);\
            gDPPipeSync(dl++);\
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_4b, 32, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x07FC, 0x001C);\
            break;
        case 3:
        case 7:
            gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, OS_PHYSICAL_TO_K0(D_global_asm_807FD7F0[textureIndex]));\
            gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPLoadSync(dl++);\
            gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1023, 256);\
            gDPPipeSync(dl++);\
            gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x007C, 0x007C);\
            break;
        case 4:
            gDPSetTextureImage(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, OS_PHYSICAL_TO_K0(D_global_asm_807FD7F0[textureIndex]));\
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPLoadSync(dl++);\
            gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 2047, 32);\
            gDPPipeSync(dl++);\
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_4b, 64, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x0FFC, 0x001C);\
            break;
        case 5:
            gDPSetTextureImage(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, OS_PHYSICAL_TO_K0(D_global_asm_807FD7F0[textureIndex]));\
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPLoadSync(dl++);\
            gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 2047, 32);\
            gDPPipeSync(dl++);\
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_4b, 64, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x0FFC, 0x001C);\
            break;
    }
    return dl;
}

// Displaylist stuff
#if !defined(NONMATCHING) || defined(NMOFF_printStyledText)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_100180/printStyledText.s")
#else
// C: imported/global_asm/printStyledText.c (tools/import_fn.py)
#endif

// Displaylist stuff
#if !defined(NONMATCHING) || defined(NMOFF_textObjectDrawFlat)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_100180/textObjectDrawFlat.s")
#else
// C: imported/global_asm/textObjectDrawFlat.c (tools/import_fn.py)
#endif

// Displaylist stuff
#if !defined(NONMATCHING) || defined(NMOFF_textObjectDrawRotated)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_100180/textObjectDrawRotated.s")
#else
// C: imported/global_asm/textObjectDrawRotated.c (tools/import_fn.py)
#endif

Gfx* textDrawString(Gfx* dl, u8 arg1, s16 x, s16 y, u8* arg4) {
    u8 sp7F;
    u8 var_s7;
 
    var_s7 = 0;
    if (arg1 & 0x80) {
        var_s7 = 1;
        arg1 ^= 0x80;
    }
    gDPPipeSync(dl++);
    gDPSetTextureFilter(dl++, G_TF_POINT);
    gSPMatrix(dl++, &D_2000080, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPSetTexturePersp(dl++, G_TP_NONE);
    dl = textLoadFontSheetGfx(dl, arg1, 1);
    while ((sp7F = *arg4++)) {
        if (sp7F != ' ') {
            textMapCharToGlyph(arg1, &sp7F);
            gSPTextureRectangle(dl++,
                x * 4,
                y * 4,
                (x + D_global_asm_80754A18[arg1]->character[sp7F].width) * 4,
                (y + D_global_asm_80754A34[arg1].height) * 4,
                G_TX_RENDERTILE,
                D_global_asm_80754A18[arg1]->character[sp7F].x_start << 5,
                0,
                0x400,
                0x400
            );
            if (var_s7) {
                x += D_global_asm_80754A34[arg1].kerning_animation;
            } else {
                x += D_global_asm_80754A18[arg1]->character[sp7F].width + D_global_asm_80754A34[arg1].kerning_character;
            }
        } else if (var_s7) {
            x += D_global_asm_80754A34[arg1].kerning_animation;
        } else {
            x += D_global_asm_80754A34[arg1].kerning_space;
        }
    }
    gDPPipeSync(dl++);
    gSPMatrix(dl++, &D_2000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gDPSetTexturePersp(dl++, G_TP_PERSP);
    return dl;
}

s16 textGetCharAdvance(s16 arg0, u8 arg1) {
    s16 var_v1;

    if (arg0 & 0x80) {
        arg0 ^= 0x80;
        var_v1 = D_global_asm_80754A34[arg0].kerning_animation;
    } else if (arg1 == ' ') {
        var_v1 = D_global_asm_80754A34[arg0].kerning_space;
    } else {
        textMapCharToGlyph((s16)(s32)arg0, &arg1);
        var_v1 = D_global_asm_80754A18[arg0]->character[arg1].width;
    }
    var_v1 += D_global_asm_80754A34[arg0].kerning_character;
    return var_v1;
}

u8 textGetFontHeight(s16 arg0) {
    if (arg0 & 0x80) {
        arg0 ^= 0x80;
    }
    return D_global_asm_80754A34[arg0].height;
}
