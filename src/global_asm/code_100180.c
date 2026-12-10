#include "common.h"

// rodata
static const char D_global_asm_8075DC20[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ.-?{}:=0123456789<>m)!@#$%^&cab";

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

s32 func_global_asm_806FB490(u8, s32, s32, s16, s32, s8 *, s32);

void func_global_asm_806FB480(void) {

}

void func_global_asm_806FB488(void) {

}

#if 1 // NMDRAFT func_global_asm_806FB490
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_100180/func_global_asm_806FB490.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_806FB490(u8 arg0, s32 arg1, s32 arg2, s16 arg3, s32 arg4, s8 *arg5, s32 arg6) {
    u8 *sp1C;
    s16 var_a2_39;
    s16 var_s3_35;
    s32 temp_t3_28;
    s32 temp_t6_41;
    s32 temp_t7_115;
    s32 temp_v0_33;
    s32 temp_v1_34;
    s32 var_a2_164;
    s32 var_t0_30;
    s32 var_t1_18;
    u32 temp_t3_17;
    u8 *var_s0_31;
    u8 *var_s2_22;
    u8 temp_t5_16;
    u8 temp_t6_85;
    u8 temp_t7_100;
    u8 temp_t8_48;
    u8 temp_t8_52;
    u8 temp_t8_66;
    u8 temp_t8_73;
    u8 temp_t9_91;
    u8 temp_t9_98;
    u8 var_t8_134;

    temp_t5_16 = (u8) *arg5;
    temp_t3_17 = arg0 & 0xFF;
    var_t1_18 = arg2 + (arg3 >> 1);
    var_s2_22 = ((u8) arg6 * 0x10) + arg1 + ((u8) arg6 * (u8) arg4);
    sp1C = (u8 *) (u8) arg6;
    sp1C = var_s2_22;
    temp_t3_28 = (temp_t3_17 >> 1) & 0xFF;
    var_t0_30 = arg2;
    var_s0_31 = var_s2_22;
    temp_v0_33 = (temp_t5_16 & 1) != 0;
    temp_v1_34 = (temp_t3_17 & 1) != 0;
    var_s3_35 = 0;
    *arg5 = temp_t5_16 + temp_t3_17;
    do {
        var_a2_39 = 0;
        if (temp_t3_28 > 0) {
            temp_t6_41 = arg3 & 1;
            do {
                if ((temp_t6_41 != 0) && (temp_v0_33 == 0)) {
                    temp_t8_48 = *var_t0_30;
                    var_t0_30 += 1;
                    temp_t8_52 = M2C_FIELD(var_s2_22, u8 *, 0) | (temp_t8_48 * 0x10);
                    M2C_FIELD(var_s2_22, u8 *, 0) = temp_t8_52;
                    var_s2_22 += 1;
                    M2C_FIELD(var_s2_22, s8 *, -1) = (s8) (temp_t8_52 | ((s32) (*var_t0_30 & 0xF0) >> 4));
                } else if ((temp_t6_41 != 0) && (temp_v0_33 != 0)) {
                    temp_t8_66 = *var_t0_30;
                    var_t0_30 += 1;
                    M2C_FIELD(var_s2_22, u8 *, 0) |= temp_t8_66 & 0xF;
                    temp_t8_73 = M2C_FIELD(var_s2_22, u8 *, 1);
                    var_s2_22 += 1;
                    *var_s2_22 = temp_t8_73 | (*var_t0_30 & 0xF0);
                } else if ((temp_t6_41 == 0) && (temp_v0_33 != 0)) {
                    temp_t6_85 = M2C_FIELD(var_s2_22, u8 *, 0);
                    var_s2_22 += 1;
                    M2C_FIELD(var_s2_22, s8 *, -1) = (s8) (temp_t6_85 | ((s32) (*var_t0_30 & 0xF0) >> 4));
                    temp_t9_91 = *var_t0_30;
                    var_t0_30 += 1;
                    M2C_FIELD(var_s2_22, u8 *, 0) |= temp_t9_91 * 0x10;
                } else {
                    temp_t9_98 = M2C_FIELD(var_s2_22, u8 *, 0);
                    temp_t7_100 = *var_t0_30;
                    var_t0_30 += 1;
                    var_s2_22 += 1;
                    M2C_FIELD(var_s2_22, s8 *, -1) = (s8) (temp_t9_98 | temp_t7_100);
                }
                var_a2_39 += 1;
            } while (var_a2_39 < temp_t3_28);
        }
        var_t1_18 += 0x100;
        if (temp_v1_34 != 0) {
            temp_t7_115 = arg3 & 1;
            if ((temp_t7_115 != 0) && (temp_v0_33 == 0)) {
                *var_s2_22 |= *var_t0_30 * 0x10;
            } else {
                if ((temp_t7_115 != 0) && (temp_v0_33 != 0)) {
                    var_t8_134 = *var_s2_22 | (*var_t0_30 * 0x10);
                    goto block_25;
                }
                if ((temp_t7_115 == 0) && (temp_v0_33 != 0)) {
                    *var_s2_22 |= (s32) (*var_t0_30 & 0xF0) >> 4;
                } else {
                    var_t8_134 = *var_s2_22 | *var_t0_30;
block_25:
                    *var_s2_22 = var_t8_134;
                }
            }
        }
        var_s3_35 += 1;
        var_s0_31 -= (u8) arg6;
        var_t0_30 = var_t1_18;
        var_s2_22 = var_s0_31;
    } while (var_s3_35 < 0x10);
    var_a2_164 = temp_v0_33;
    if (temp_v0_33 != 0) {
        var_a2_164 = temp_v1_34;
    }
    return var_a2_164 + arg1 + temp_t3_28;
}
#endif

#if 1 // NMDRAFT func_global_asm_806FB714
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_100180/func_global_asm_806FB714.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s32 D_global_asm_807549FC;
extern u8 D_global_asm_80754A35;

void func_global_asm_806FB714(s32 arg0, s32 arg1, u8 *arg2) {
    u8 sp63;
    u8 sp61;
    Struct80754A18_inner *temp_v1_68;
    s32 temp_s3_42;
    s32 var_a0_43;
    s32 var_s0_37;
    s32 var_s2_16;
    u8 *var_a2_19;
    u8 temp_t1_94;
    u8 temp_t6_15;
    void *temp_v1_50;

    sp61 = 0;
    temp_t6_15 = *arg2;
    var_s2_16 = arg0;
    var_a2_19 = arg2 + 1;
    sp63 = temp_t6_15;
    if (temp_t6_15 & 0xFF) {
        do {
            if (sp63 != 0x20) {
                var_s0_37 = 1;
                arg2 = var_a2_19;
                temp_s3_42 = func_global_asm_806FB914(0, &sp63) & 0xFF;
                var_a0_43 = D_global_asm_80754A35 + 1;
                if (var_a0_43 >= 2) {
                    do {
                        temp_v1_50 = D_global_asm_807549FC + var_s0_37;
                        if (((s32) sp63 >= (s32) M2C_FIELD(temp_v1_50, u8 *, -1)) && ((s32) sp63 < (s32) M2C_FIELD(temp_v1_50, u8 *, 0))) {
                            func_global_asm_806FBB9C((s16) (var_s0_37 - 1));
                            temp_v1_68 = &(*D_global_asm_80754A18)->character[sp63];
                            var_s2_16 = func_global_asm_806FB490(temp_v1_68->width, var_s2_16, M2C_FIELD(&D_global_asm_807FD7F0[var_s0_37], s32 *, -4), temp_v1_68->x_start, temp_s3_42, (s8 *) &sp61, arg1 & 0xFF);
                            var_a0_43 = D_global_asm_80754A35 + 1;
                        }
                        var_s0_37 += 1;
                    } while (var_s0_37 < var_a0_43);
                }
                var_a2_19 = arg2;
            } else {
                var_s2_16 += 3;
                sp61 += 6;
            }
            temp_t1_94 = *var_a2_19;
            var_a2_19 += 1;
            sp63 = temp_t1_94;
        } while (temp_t1_94 & 0xFF);
    }
}
#endif

void func_global_asm_806FB8B0(s32 arg0) {
    s8 sp2F;

    sp2F = 0;
    func_global_asm_806FBB9C(2);
    func_global_asm_806FB490(D_global_asm_80754A18[0]->character[0x5F].width, arg0, D_global_asm_807FD7F0[2], D_global_asm_80754A18[0]->character[0x5F].x_start, 2, &sp2F, 0x30);
}

s8 func_global_asm_806FB914(s16, u8 *);

// Jumptable, doable, string processing
// Matches outside of rodata
#if 1 // NMDRAFT func_global_asm_806FB914
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_100180/func_global_asm_806FB914.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s8 func_global_asm_806FB914(s16 arg0, u8 *arg1) {
    s8 spDF;
    u8 spA4;
    u8 sp74;
    u8 sp38;
    u8 sp28;
    M2C_UNK *temp_t9_183;
    s8 *temp_t3_161;
    u8 *temp_t6_111;
    u8 *temp_t8_161;
    u8 temp_v1_201;
    u8 temp_v1_77;

    spDF = 0;
    switch (arg0) {                                 /* switch 1 */
    case 0:                                         /* switch 1 */
        temp_v1_77 = *arg1;
        if ((s32) temp_v1_77 >= 0x2F) {
            switch (temp_v1_77) {                   /* switch 2 */
            case 0x61:                              /* switch 2 */
            case 0x79:                              /* switch 2 */
                spDF = 1;
                break;
            }
        } else if (temp_v1_77 == 0x2E) {
        case 0x67:                                  /* switch 2 */
        case 0x70:                                  /* switch 2 */
        case 0x71:                                  /* switch 2 */
        case 0x80:                                  /* switch 2 */
            spDF = 2;
        }
        *arg1 = temp_v1_77 - 0x21;
        break;
    case 1:                                         /* switch 1 */
        M2C_MEMCPY_ALIGNED(&spA4, &D_global_asm_80754A64, 0x30);
        temp_t6_111 = &spA4 + 0x30;
        M2C_FIELD(&spA4, s32 *, 0x30) = (s32) M2C_FIELD(&D_global_asm_80754A64.unk0[0x30], s32 *, 0);
        M2C_FIELD(temp_t6_111, s32 *, 4) = (s32) M2C_FIELD(&D_global_asm_80754A64.unk0[0x30], s32 *, 4);
        M2C_FIELD(temp_t6_111, u8 *, 8) = (u8) M2C_FIELD(&D_global_asm_80754A64.unk0[0x30], u8 *, 8);
        *arg1 = _strchr(&spA4, (s32) *arg1) - &spA4;
        break;
    case 6:                                         /* switch 1 */
        M2C_MEMCPY_ALIGNED(&sp74, &D_global_asm_80754AA0, 0x30);
        *arg1 = _strchr(&sp74, (s32) *arg1) - &sp74;
        break;
    case 2:                                         /* switch 1 */
        M2C_MEMCPY_ALIGNED(&sp38, D_global_asm_8075DC20, 0x30);
        temp_t8_161 = &sp38 + 0x30;
        temp_t3_161 = D_global_asm_8075DC20 + 0x30;
        M2C_FIELD(&sp38, s32 *, 0x30) = (s32) M2C_FIELD(D_global_asm_8075DC20, s32 *, 0x30);
        M2C_FIELD(temp_t8_161, s32 *, 4) = (s32) M2C_FIELD(temp_t3_161, s32 *, 4);
        M2C_FIELD(temp_t8_161, u16 *, 8) = (u16) M2C_FIELD(temp_t3_161, u16 *, 8);
        *arg1 = _strchr(&sp38, (s32) *arg1) - &sp38;
        break;
    case 3:                                         /* switch 1 */
    case 7:                                         /* switch 1 */
        temp_t9_183 = "0123456789%/";
        M2C_FIELD(&sp28, s32 *, 0) = (s32) M2C_FIELD(temp_t9_183, s32 *, 0);
        M2C_FIELD(&sp28, s32 *, 4) = (s32) M2C_FIELD(temp_t9_183, s32 *, 4);
        M2C_FIELD(&sp28, s32 *, 8) = (s32) M2C_FIELD(temp_t9_183, s32 *, 8);
        M2C_FIELD(&sp28, u8 *, 0xC) = (u8) M2C_FIELD(temp_t9_183, u8 *, 0xC);
        *arg1 = _strchr(&sp28, (s32) *arg1) - &sp28;
        break;
    case 4:                                         /* switch 1 */
        temp_v1_201 = *arg1;
        if (temp_v1_201 == 0x40) {
            *arg1 = 0x60;
        } else {
            *arg1 = temp_v1_201 - 0x21;
        }
        break;
    case 5:                                         /* switch 1 */
        *arg1 -= 0x21;
        break;
    }
    return spDF;
}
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
s8 func_global_asm_806FB914(s16 arg0, u8 *arg1) {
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

void func_global_asm_806FBB58(void) {
    D_global_asm_807FD7F0 = malloc(sizeof(s32) * 43);
    func_global_asm_80611690(D_global_asm_807FD7F4 = malloc(sizeof(u8) * 43));
}

void *func_global_asm_806FBB9C(s16 textureIndex) {
    if (!D_global_asm_807FD7F4[textureIndex]) {
        // Texture
        D_global_asm_807FD7F0[textureIndex] = getPointerTableFile(TABLE_14_TEXTURES_HUD, textureIndex, 1, 1);
        D_global_asm_807FD7F4[textureIndex] = 3;
    } else {
        D_global_asm_807FD7F4[textureIndex] = 3;
    }
    return D_global_asm_807FD7F0[textureIndex];
}

void func_global_asm_806FBC34(void) {
    s16 i, k, j;

    i = 0;
    for (j = 0; j < 8; j++) {
        for (k = 0; k < D_global_asm_80754A34[j].file_count; k++) {
            if (D_global_asm_807FD7F4[i++]) {
                if (--D_global_asm_807FD7F4[i - 1] == 0) {
                    func_global_asm_8066B434(D_global_asm_807FD7F0[i - 1], 0x156, 0x23);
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
            func_global_asm_806FB914(renderStyle, &ch);
            len += D_global_asm_80754A18[renderStyle]->character[ch].width;
        }
        len += D_global_asm_80754A34[renderStyle].kerning_character;
    }

    return len;
}

s16 func_global_asm_806FBEAC(u8 *string) {
    s16 count;

    count = 0;
    while (*string++) {
        if (string[-1] != ' ') {
            count++;
        }
    }
    return count;
}

Gfx *func_global_asm_806FBEF0(Gfx *dl, u8 arg1, s16 arg2) {
    s16 textureIndex;

    textureIndex = (D_global_asm_80754A34[arg1].width + arg2) - 1;
    func_global_asm_806FBB9C(textureIndex);
    switch (arg1) {
        case 6:
            gDPLoadTextureBlock(dl++, (s32)D_global_asm_807FD7F0[textureIndex] + 0x80000000,
                     G_IM_FMT_IA, G_IM_SIZ_8b, 176, 13, 0,
                     G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                     G_TX_NOMASK, G_TX_NOMASK,
                     G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 0:
            gDPSetTextureImage(dl++, G_IM_FMT_IA, G_IM_SIZ_16b, 1, (s32)D_global_asm_807FD7F0[textureIndex] + 0x80000000);\
            gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPLoadSync(dl++);\
            gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 2047, 64);\
            gDPPipeSync(dl++);\
            gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_4b, 32, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x07FC, 0x003C);\
            break;
        case 1:
            gDPLoadTextureBlock(dl++, (s32)D_global_asm_807FD7F0[textureIndex] + 0x80000000,
                     G_IM_FMT_RGBA, G_IM_SIZ_16b, 76, 24, 0,
                     G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                     G_TX_NOMASK, G_TX_NOMASK,
                     G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 2:
            gDPSetTextureImage(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, (s32)D_global_asm_807FD7F0[textureIndex] + 0x80000000);\
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPLoadSync(dl++);\
            gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1023, 64);\
            gDPPipeSync(dl++);\
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_4b, 32, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x07FC, 0x001C);\
            break;
        case 3:
        case 7:
            gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, (s32)D_global_asm_807FD7F0[textureIndex] + 0x80000000);\
            gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPLoadSync(dl++);\
            gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1023, 256);\
            gDPPipeSync(dl++);\
            gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x007C, 0x007C);\
            break;
        case 4:
            gDPSetTextureImage(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, (s32)D_global_asm_807FD7F0[textureIndex] + 0x80000000);\
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPLoadSync(dl++);\
            gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 2047, 32);\
            gDPPipeSync(dl++);\
            gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_4b, 64, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
            gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x0FFC, 0x001C);\
            break;
        case 5:
            gDPSetTextureImage(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, (s32)D_global_asm_807FD7F0[textureIndex] + 0x80000000);\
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
#if 1 // NMDRAFT printStyledText
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_100180/printStyledText.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_80704298(void *, u8, u8, s8); /* extern */
extern M2C_UNK D_global_asm_807549FC;

Gfx *printStyledText(Gfx *dl, s16 style, s16 x, s16 y, u8 *string, u32 extraBitfield) {
    u8 spC7;
    u8 spC6;
    u8 spC5;
    s16 spC2;
    u8 *spBC;
    void *spAC;
    s8 spAB;
    u8 spAA;
    u8 spA9;
    s8 sp83;
    s16 sp7E;
    s16 sp7A;
    s16 sp78;
    s32 sp5C;
    Struct80754A34 *sp58;
    Struct80754A18 **sp50;
    Gfx *temp_s0_101;
    Gfx *temp_s0_85;
    Gfx *temp_s2_303;
    Gfx *temp_s2_430;
    Gfx *temp_v0_126;
    Gfx *var_s0_141;
    Gfx *var_s0_56;
    Struct80754A18_inner *temp_v1_183;
    Struct80754A34 *var_t3_134;
    s16 temp_a0_268;
    s16 temp_a1_269;
    s16 temp_a2_270;
    s16 temp_s2_197;
    s16 temp_s3_189;
    s16 temp_t0_196;
    s16 temp_t6_371;
    s16 temp_t8_271;
    s16 temp_t9_360;
    s16 temp_v0_25;
    s16 temp_v0_264;
    s16 temp_v1_262;
    s16 var_a1_54;
    s16 var_s5_11;
    s16 var_t1_365;
    s32 temp_t0_330;
    s32 temp_t0_456;
    s32 temp_t1_339;
    s32 temp_t1_465;
    s32 temp_t5_439;
    s32 temp_t6_454;
    s32 temp_t7_313;
    s32 temp_t8_328;
    s32 temp_t9_204;
    s32 temp_v1_221;
    s32 var_a0_320;
    s32 var_a0_446;
    s32 var_a1_321;
    s32 var_a1_447;
    s32 var_a2_322;
    s32 var_a2_448;
    s32 var_fp_23;
    s32 var_t5_378;
    s32 var_v1_323;
    s32 var_v1_449;
    s8 temp_a3_180;
    u32 temp_t5_464;
    u32 temp_t7_338;
    u8 temp_a0_184;
    u8 temp_a1_185;
    u8 temp_t5_413;
    u8 temp_t7_480;
    u8 temp_t8_151;
    void *temp_a0_432;
    void *temp_v0_32;
    void *var_s1_34;

    var_s5_11 = x;
    spC6 = 0;
    spC2 = x;
    var_fp_23 = 0;
    spAA = 0;
    spBC = string;
    temp_v0_25 = func_global_asm_806FBEAC(string);
    if (temp_v0_25 == 0) {
        return dl;
    }
    temp_v0_32 = malloc(temp_v0_25 << 6);
    var_s1_34 = temp_v0_32;
    func_global_asm_8061134C(temp_v0_32);
    spAC = var_s1_34;
    if ((u8) extraBitfield & 0x80) {
        (s8) extraBitfield &= 0xFF7F;
        var_s5_11 -= getCenterOfString(style, string) * 2;
        spC2 = var_s5_11;
        sp5C = (s32) (u8) extraBitfield;
    }
    var_a1_54 = style;
    var_s0_56 = dl + 8;
    if (var_a1_54 & 0x80) {
        var_a1_54 ^= 0x80;
        spAA = 1;
    }
    dl->words.w1 = 0x2000;
    dl->words.w0 = 0xE3001201;
    if (!((u8) extraBitfield & 4)) {
        M2C_FIELD(dl, s32 *, 8) = 0xDA380007;
        var_s0_56->words.w1 = (u32) &D_20000C0;
        var_s0_56 += 8;
    }
    if ((u8) extraBitfield & 0x12) {
        temp_s0_85 = var_s0_56 + 8;
        var_s0_56->words.w0 = 0xE7000000;
        var_s0_56->words.w1 = 0;
        M2C_FIELD(var_s0_56, s32 *, 8) = 0xFC121824;
        temp_s0_85->words.w1 = 0xFF33FFFF;
        var_s0_56 = temp_s0_85 + 8;
    }
    if ((u8) extraBitfield & 0x20) {
        temp_s0_101 = var_s0_56 + 8;
        var_s0_56->words.w0 = 0xE7000000;
        var_s0_56->words.w1 = 0;
        M2C_FIELD(var_s0_56, s32 *, 8) = 0xFC121803;
        temp_s0_101->words.w1 = 0xFF0FFFFF;
        var_s0_56 = temp_s0_101 + 8;
    }
    if ((u8) extraBitfield & 1) {
        var_s0_56->words.w0 = 0xDA380003;
        var_s0_56->words.w1 = (u32) &D_2000180;
        var_s0_56 += 8;
    }
    style = var_a1_54;
    sp5C = (s32) (u8) extraBitfield;
    temp_v0_126 = func_global_asm_805FD030(var_s0_56);
    var_t3_134 = &D_global_asm_80754A34[style];
    spC7 = 1;
    var_s0_141 = temp_v0_126;
    if ((var_t3_134->file_count + 1) >= 2) {
        do {
            var_s0_141->words.w0 = 0xE7000000;
            var_s0_141->words.w1 = 0;
            spA9 = 0;
            var_s0_141 += 8;
            temp_t8_151 = *string;
            string += 1;
            spC5 = temp_t8_151;
            if (temp_t8_151 & 0xFF) {
                do {
                    if (spC5 != 0x20) {
                        sp50 = &D_global_asm_80754A18[style];
                        sp58 = var_t3_134;
                        temp_a3_180 = func_global_asm_806FB914(style, &spC5) * 4;
                        var_t3_134 = sp58;
                        temp_v1_183 = &(*sp50)->character[spC5];
                        temp_a0_184 = temp_v1_183->width;
                        temp_a1_185 = var_t3_134->height;
                        temp_s3_189 = temp_a0_184 * 4;
                        temp_t0_196 = temp_a1_185 * 4;
                        temp_s2_197 = temp_v1_183->x_start;
                        if (spAA != 0) {
                            temp_t9_204 = (s32) ((var_t3_134->kerning_animation * 4) - temp_s3_189) / 2;
                            if (temp_t9_204 < 0) {
                                spAB = 0;
                            } else {
                                spAB = (s8) temp_t9_204;
                            }
                            var_s5_11 += spAB;
                        }
                        temp_v1_221 = *((style * 4) + &D_global_asm_807549FC);
                        if (((s32) spC5 >= (s32) M2C_FIELD((temp_v1_221 + spC7), u8 *, -1)) && ((s32) spC5 < (s32) *(temp_v1_221 + spC7))) {
                            if (spA9 == 0) {
                                spA9 = 1;
                                sp83 = temp_a3_180;
                                sp7E = temp_t0_196;
                                sp7A = (s16) temp_a0_184;
                                sp78 = (s16) temp_a1_185;
                                var_s0_141 = func_global_asm_806FBEF0(var_s0_141, (u8) style, (s16) spC7);
                            }
                            M2C_FIELD(var_s1_34, s16 *, 0) = var_s5_11;
                            temp_v1_262 = temp_a3_180 + y;
                            temp_v0_264 = (temp_v1_262 + temp_t0_196) - 1;
                            M2C_FIELD(var_s1_34, s16 *, 2) = temp_v0_264;
                            M2C_FIELD(var_s1_34, s16 *, 0x12) = temp_v0_264;
                            temp_a0_268 = temp_s2_197 << 6;
                            temp_a1_269 = (s16) temp_a1_185 << 6;
                            temp_a2_270 = (var_s5_11 + temp_s3_189) - 1;
                            temp_t8_271 = (temp_s2_197 + (s16) temp_a0_184) << 6;
                            M2C_FIELD(var_s1_34, s16 *, 4) = -5;
                            M2C_FIELD(var_s1_34, s16 *, 0xA) = temp_a1_269;
                            M2C_FIELD(var_s1_34, s16 *, 8) = temp_a0_268;
                            M2C_FIELD(var_s1_34, s16 *, 0x10) = temp_a2_270;
                            M2C_FIELD(var_s1_34, s16 *, 0x14) = -5;
                            M2C_FIELD(var_s1_34, s16 *, 0x18) = temp_t8_271;
                            M2C_FIELD(var_s1_34, s16 *, 0x1A) = temp_a1_269;
                            M2C_FIELD(var_s1_34, s16 *, 0x20) = temp_a2_270;
                            M2C_FIELD(var_s1_34, s16 *, 0x22) = temp_v1_262;
                            M2C_FIELD(var_s1_34, s16 *, 0x24) = -5;
                            M2C_FIELD(var_s1_34, s16 *, 0x28) = temp_t8_271;
                            M2C_FIELD(var_s1_34, s16 *, 0x2A) = 0;
                            M2C_FIELD(var_s1_34, s16 *, 0x32) = temp_v1_262;
                            M2C_FIELD(var_s1_34, s16 *, 0x30) = var_s5_11;
                            M2C_FIELD(var_s1_34, s16 *, 0x34) = -5;
                            M2C_FIELD(var_s1_34, s16 *, 0x38) = temp_a0_268;
                            M2C_FIELD(var_s1_34, s16 *, 0x3A) = 0;
                            var_s1_34 += 0x40;
                            if (sp5C & 0x32) {
                                sp58 = var_t3_134;
                                func_global_asm_80704298(var_s1_34 - 0x40, spC6, (u8) extraBitfield, temp_a3_180);
                            }
                            var_fp_23 += 4;
                            temp_s2_303 = var_s0_141;
                            if (var_fp_23 >= 0x20) {
                                temp_s2_303->words.w0 = 0x01020040;
                                sp58 = var_t3_134;
                                var_s0_141 += 8;
                                temp_s2_303->words.w1 = osVirtualToPhysical(spAC);
                                temp_t7_313 = var_fp_23 / 4;
                                if (temp_t7_313 > 0) {
                                    var_a0_320 = (temp_t7_313 - 1) * 8;
                                    var_a1_321 = var_a0_320 + 2;
                                    var_a2_322 = var_a0_320 + 4;
                                    var_v1_323 = var_a0_320 + 6;
                                    do {
                                        temp_t8_328 = (var_a0_320 & 0xFF) << 0x10;
                                        temp_t0_330 = var_a2_322 & 0xFF;
                                        temp_t7_338 = temp_t8_328 | (temp_t0_330 << 8) | (var_v1_323 & 0xFF);
                                        temp_t1_339 = var_v1_323 < 0xE;
                                        var_v1_323 -= 8;
                                        var_s0_141->words.w1 = temp_t7_338;
                                        var_s0_141->words.w0 = temp_t8_328 | ((var_a1_321 & 0xFF) << 8) | temp_t0_330 | 0x07000000;
                                        var_s0_141 += 8;
                                        var_a2_322 -= 8;
                                        var_a1_321 -= 8;
                                        var_a0_320 -= 8;
                                    } while (temp_t1_339 == 0);
                                }
                                var_fp_23 = 0;
                                spAC = var_s1_34;
                            }
                        }
                        if (spAA != 0) {
                            temp_t9_360 = var_t3_134->kerning_animation * 4;
                            if (temp_s3_189 < temp_t9_360) {
                                var_t1_365 = temp_s3_189;
                            } else {
                                var_t1_365 = temp_t9_360;
                            }
                            temp_t6_371 = var_s5_11 + var_t1_365;
                            var_s5_11 = temp_t6_371;
                            if (temp_s3_189 < temp_t9_360) {
                                var_t5_378 = (((temp_t6_371 + temp_t9_360) - spAB) - temp_s3_189) << 0x10;
                                goto block_44;
                            }
                        } else {
                            var_s5_11 += ((*sp50)->character[spC5].width + var_t3_134->kerning_character) * 4;
                        }
                    } else if (spAA != 0) {
                        var_s5_11 += var_t3_134->kerning_animation * 4;
                    } else {
                        var_t5_378 = (var_s5_11 + (var_t3_134->kerning_space * 4)) << 0x10;
block_44:
                        var_s5_11 = (s16) (var_t5_378 >> 0x10);
                    }
                    spC6 += 1;
                    temp_t5_413 = *string;
                    string += 1;
                    spC5 = temp_t5_413;
                } while (temp_t5_413 & 0xFF);
                spC6 = 0;
            }
            var_s5_11 = spC2;
            if (var_fp_23 != 0) {
                temp_s2_430 = var_s0_141;
                temp_s2_430->words.w0 = ((var_fp_23 & 0xFF) << 0xC) | 0x01000000 | ((var_fp_23 & 0x7F) * 2);
                temp_a0_432 = spAC;
                spAC = var_s1_34;
                sp58 = var_t3_134;
                var_s0_141 += 8;
                temp_s2_430->words.w1 = osVirtualToPhysical(temp_a0_432);
                temp_t5_439 = var_fp_23 / 4;
                if (temp_t5_439 > 0) {
                    var_a0_446 = (temp_t5_439 - 1) * 8;
                    var_a1_447 = var_a0_446 + 2;
                    var_a2_448 = var_a0_446 + 4;
                    var_v1_449 = var_a0_446 + 6;
                    do {
                        temp_t6_454 = (var_a0_446 & 0xFF) << 0x10;
                        temp_t0_456 = var_a2_448 & 0xFF;
                        temp_t5_464 = temp_t6_454 | (temp_t0_456 << 8) | (var_v1_449 & 0xFF);
                        temp_t1_465 = var_v1_449 < 0xE;
                        var_v1_449 -= 8;
                        var_s0_141->words.w1 = temp_t5_464;
                        var_s0_141->words.w0 = temp_t6_454 | ((var_a1_447 & 0xFF) << 8) | temp_t0_456 | 0x07000000;
                        var_s0_141 += 8;
                        var_a2_448 -= 8;
                        var_a1_447 -= 8;
                        var_a0_446 -= 8;
                    } while (temp_t1_465 == 0);
                }
                var_fp_23 = 0;
            }
            temp_t7_480 = spC7 + 1;
            string = spBC;
            spC7 = temp_t7_480;
        } while ((temp_t7_480 & 0xFF) < (var_t3_134->file_count + 1));
    }
    var_s0_141->words.w0 = 0xE7000000;
    var_s0_141->words.w1 = 0;
    return var_s0_141 + 8;
}
#endif

// Displaylist stuff
#if 1 // NMDRAFT func_global_asm_806FCC88
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_100180/func_global_asm_806FCC88.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_807549FC;
extern M2C_UNK D_global_asm_80754A35;
extern M2C_UNK D_global_asm_80754A36;

Gfx *func_global_asm_806FCC88(void *arg0, void *arg1) {
    s32 unkspC6; /* m2c: undeclared stack slot */
    s32 spC4;
    u8 spC3;
    u8 spC2;
    s32 spBC;
    void *spB4;
    void *spB0;
    Gfx *temp_s1_149;
    Gfx *temp_s1_167;
    Gfx *temp_s1_195;
    Gfx *temp_s1_200;
    Gfx *temp_s1_244;
    Gfx *temp_s1_256;
    Gfx *temp_v0_49;
    Gfx *var_s1_56;
    Mtx *temp_s3_140;
    Struct80754A18_inner *temp_v0_114;
    s16 temp_a0_157;
    s16 temp_a1_162;
    s16 temp_a2_158;
    s16 temp_a3_161;
    s16 temp_s5_116;
    s16 temp_t0_163;
    s16 temp_t1_159;
    s16 temp_t2_166;
    s16 temp_t6_165;
    s16 temp_v0_164;
    s32 temp_t4_230;
    s32 var_fp_72;
    u8 temp_a1_88;
    u8 temp_s2_117;
    u8 temp_s4_115;
    u8 temp_t4_73;
    u8 temp_t8_221;
    void *temp_a2_93;
    void *temp_v0_133;
    void *temp_v0_29;
    void *temp_v0_37;
    void *var_s0_31;

    spBC = 0;
    temp_v0_29 = malloc(M2C_FIELD(arg1, u8 *, 0xD) << 6);
    var_s0_31 = temp_v0_29;
    func_global_asm_8061134C(temp_v0_29);
    temp_v0_37 = malloc(M2C_FIELD(arg1, u8 *, 0xD) << 6);
    spB0 = temp_v0_37;
    func_global_asm_8061134C(temp_v0_37);
    spB4 = var_s0_31;
    M2C_FIELD(arg0, s32 *, 4) = 0x2000;
    M2C_FIELD(arg0, s32 *, 0) = 0xE3001201;
    temp_v0_49 = func_global_asm_8070068C(arg0 + 8);
    spC4 = 1;
    var_s1_56 = temp_v0_49;
    if ((*(&D_global_asm_80754A35 + (M2C_FIELD(arg1, u8 *, 0xC) * 6)) + 1) >= 2) {
        do {
            spC2 = 0;
            var_fp_72 = 1;
            temp_t4_73 = *M2C_FIELD(arg1, u8 **, 4);
            spC3 = temp_t4_73;
            if (temp_t4_73 & 0xFF) {
                do {
                    if (spC3 != 0x20) {
                        func_global_asm_806FB914((s16) M2C_FIELD(arg1, u8 *, 0xC), &spC3);
                        temp_a1_88 = M2C_FIELD(arg1, u8 *, 0xC);
                        temp_a2_93 = *(&D_global_asm_807549FC + (temp_a1_88 * 4)) + spC4;
                        if (((s32) spC3 >= (s32) M2C_FIELD(temp_a2_93, u8 *, -1)) && ((s32) spC3 < (s32) M2C_FIELD(temp_a2_93, u8 *, 0))) {
                            temp_v0_114 = &D_global_asm_80754A18[temp_a1_88]->character[spC3];
                            temp_s4_115 = temp_v0_114->width;
                            temp_s5_116 = temp_v0_114->x_start;
                            temp_s2_117 = *(&D_global_asm_80754A36 + (temp_a1_88 * 6));
                            if (spC2 == 0) {
                                spC2 = 1;
                                var_s1_56 = func_global_asm_806FBEF0(var_s1_56, temp_a1_88, unkspC6);
                            }
                            temp_v0_133 = M2C_FIELD(arg1, s32 *, 8) + (spBC * 0x38);
                            temp_s3_140 = (spBC << 6) + spB0;
                            guPosition(temp_s3_140, 0.0f, 0.0f, M2C_FIELD(temp_v0_133, f32 *, 0x20) * 57.295776f, M2C_FIELD(temp_v0_133, f32 *, 0x30), M2C_FIELD(temp_v0_133, f32 *, 0), M2C_FIELD(temp_v0_133, f32 *, 4), 0.0f);
                            temp_s1_149 = var_s1_56 + 8;
                            var_s1_56->words.w0 = 0xDA380000;
                            var_s1_56->words.w1 = (u32) temp_s3_140;
                            M2C_FIELD(var_s1_56, s32 *, 8) = 0xE7000000;
                            temp_s1_149->words.w1 = 0;
                            temp_a0_157 = temp_s4_115 * 2;
                            temp_a2_158 = temp_s2_117 * 2;
                            temp_t1_159 = temp_s2_117 << 6;
                            temp_a3_161 = temp_a2_158 - 1;
                            temp_a1_162 = -temp_a0_157;
                            temp_t0_163 = temp_s5_116 << 6;
                            temp_v0_164 = temp_a0_157 - 1;
                            temp_t6_165 = (temp_s5_116 + temp_s4_115) << 6;
                            temp_t2_166 = -temp_a2_158;
                            temp_s1_167 = temp_s1_149 + 8;
                            M2C_FIELD(var_s0_31, s16 *, 0) = temp_a1_162;
                            M2C_FIELD(var_s0_31, s16 *, 2) = temp_a3_161;
                            M2C_FIELD(var_s0_31, s16 *, 4) = -5;
                            M2C_FIELD(var_s0_31, s16 *, 8) = temp_t0_163;
                            M2C_FIELD(var_s0_31, s16 *, 0xA) = temp_t1_159;
                            M2C_FIELD(var_s0_31, s16 *, 0x10) = temp_v0_164;
                            M2C_FIELD(var_s0_31, s16 *, 0x12) = temp_a3_161;
                            M2C_FIELD(var_s0_31, s16 *, 0x14) = -5;
                            M2C_FIELD(var_s0_31, s16 *, 0x18) = temp_t6_165;
                            M2C_FIELD(var_s0_31, s16 *, 0x1A) = temp_t1_159;
                            M2C_FIELD(var_s0_31, s16 *, 0x22) = temp_t2_166;
                            M2C_FIELD(var_s0_31, s16 *, 0x20) = temp_v0_164;
                            M2C_FIELD(var_s0_31, s16 *, 0x24) = -5;
                            M2C_FIELD(var_s0_31, s16 *, 0x28) = temp_t6_165;
                            M2C_FIELD(var_s0_31, s16 *, 0x2A) = 0;
                            M2C_FIELD(var_s0_31, s16 *, 0x32) = temp_t2_166;
                            M2C_FIELD(var_s0_31, s16 *, 0x30) = temp_a1_162;
                            M2C_FIELD(var_s0_31, s16 *, 0x34) = -5;
                            M2C_FIELD(var_s0_31, s16 *, 0x38) = temp_t0_163;
                            M2C_FIELD(var_s0_31, s16 *, 0x3A) = 0;
                            M2C_FIELD(temp_s1_149, s32 *, 8) = 0x01004008;
                            var_s0_31 += 0x40;
                            temp_s1_195 = temp_s1_167 + 8;
                            temp_s1_167->words.w1 = osVirtualToPhysical(spB4);
                            temp_s1_200 = temp_s1_195 + 8;
                            temp_s1_195->words.w1 = 0x406;
                            M2C_FIELD(temp_s1_167, s32 *, 8) = 0x07000204;
                            temp_s1_200->words.w1 = 0x40;
                            M2C_FIELD(temp_s1_195, s32 *, 8) = 0xD8380002;
                            var_s1_56 = temp_s1_200 + 8;
                            spB4 = var_s0_31;
                        }
                        spBC += 1;
                    }
                    temp_t8_221 = *(var_fp_72 + M2C_FIELD(arg1, u8 **, 4));
                    var_fp_72 += 1;
                    spC3 = temp_t8_221;
                } while (temp_t8_221 & 0xFF);
                spBC = 0;
            }
            temp_t4_230 = spC4 + 1;
            spC4 = temp_t4_230;
        } while (temp_t4_230 < (*(&D_global_asm_80754A35 + (M2C_FIELD(arg1, u8 *, 0xC) * 6)) + 1));
    }
    temp_s1_244 = var_s1_56 + 8;
    var_s1_56->words.w0 = 0xDA380007;
    var_s1_56->words.w1 = (u32) &D_2000000;
    temp_s1_256 = temp_s1_244 + 8;
    M2C_FIELD(var_s1_56, s32 *, 8) = 0xDA380005;
    temp_s1_244->words.w1 = (u32) &D_2000200;
    M2C_FIELD(temp_s1_244, s32 *, 8) = 0xE7000000;
    temp_s1_256->words.w1 = 0;
    return temp_s1_256 + 8;
}
#endif

// Displaylist stuff
#if 1 // NMDRAFT func_global_asm_806FD094
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_100180/func_global_asm_806FD094.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_807549FC;
extern M2C_UNK D_global_asm_80754A35;
extern M2C_UNK D_global_asm_80754A36;

Gfx *func_global_asm_806FD094(void *arg0, void *arg1) {
    s32 unkspC6; /* m2c: undeclared stack slot */
    s32 spC4;
    u8 spC3;
    u8 spC2;
    s32 spBC;
    void *spB4;
    void *spB0;
    Gfx *temp_s1_174;
    Gfx *temp_s1_191;
    Gfx *temp_s1_219;
    Gfx *var_s1_78;
    Mtx *temp_s3_164;
    Struct80754A18_inner *temp_v0_133;
    s16 temp_a0_181;
    s16 temp_a1_186;
    s16 temp_a2_182;
    s16 temp_a3_185;
    s16 temp_s5_135;
    s16 temp_t0_187;
    s16 temp_t1_183;
    s16 temp_t2_190;
    s16 temp_t7_189;
    s16 temp_v0_188;
    s32 temp_t4_246;
    s32 var_s7_92;
    u8 temp_a1_105;
    u8 temp_s2_136;
    u8 temp_s4_134;
    u8 temp_t3_237;
    u8 temp_t8_93;
    void *temp_a2_112;
    void *temp_s1_47;
    void *temp_s1_52;
    void *temp_s1_64;
    void *temp_v0_149;
    void *temp_v0_31;
    void *temp_v0_38;
    void *var_s0_33;

    spBC = 0;
    temp_v0_31 = malloc(M2C_FIELD(arg1, u8 *, 0xD) << 6);
    var_s0_33 = temp_v0_31;
    func_global_asm_8061134C(temp_v0_31);
    temp_v0_38 = malloc(M2C_FIELD(arg1, u8 *, 0xD) << 6);
    spB0 = temp_v0_38;
    func_global_asm_8061134C(temp_v0_38);
    spB4 = var_s0_33;
    temp_s1_47 = arg0 + 8;
    M2C_FIELD(arg0, s32 *, 4) = 0x2000;
    M2C_FIELD(arg0, s32 *, 0) = 0xE3001201;
    temp_s1_52 = temp_s1_47 + 8;
    M2C_FIELD(arg0, s32 *, 8) = 0xDA380007;
    M2C_FIELD(temp_s1_47, Mtx **, 4) = &D_2000000;
    temp_s1_64 = temp_s1_52 + 8;
    M2C_FIELD(temp_s1_47, s32 *, 8) = 0xDA380005;
    M2C_FIELD(temp_s1_52, Mtx **, 4) = &D_2000200;
    M2C_FIELD(temp_s1_64, Mtx **, 4) = &D_2000180;
    M2C_FIELD(temp_s1_52, s32 *, 8) = 0xDA380003;
    spC4 = 1;
    var_s1_78 = temp_s1_64 + 8;
    if ((*(&D_global_asm_80754A35 + (M2C_FIELD(arg1, u8 *, 0xC) * 6)) + 1) >= 2) {
        do {
            spC2 = 0;
            var_s7_92 = 1;
            temp_t8_93 = *M2C_FIELD(arg1, u8 **, 4);
            spC3 = temp_t8_93;
            if (temp_t8_93 & 0xFF) {
                do {
                    if (spC3 != 0x20) {
                        func_global_asm_806FB914((s16) M2C_FIELD(arg1, u8 *, 0xC), &spC3);
                        temp_a1_105 = M2C_FIELD(arg1, u8 *, 0xC);
                        temp_a2_112 = *(&D_global_asm_807549FC + (temp_a1_105 * 4)) + spC4;
                        if (((s32) spC3 >= (s32) M2C_FIELD(temp_a2_112, u8 *, -1)) && ((s32) spC3 < (s32) M2C_FIELD(temp_a2_112, u8 *, 0))) {
                            temp_v0_133 = &D_global_asm_80754A18[temp_a1_105]->character[spC3];
                            temp_s4_134 = temp_v0_133->width;
                            temp_s5_135 = temp_v0_133->x_start;
                            temp_s2_136 = *(&D_global_asm_80754A36 + (temp_a1_105 * 6));
                            if (spC2 == 0) {
                                spC2 = 1;
                                var_s1_78 = func_global_asm_806FBEF0(var_s1_78, temp_a1_105, unkspC6);
                            }
                            temp_v0_149 = M2C_FIELD(arg1, s32 *, 8) + (spBC * 0x38);
                            temp_s3_164 = (spBC << 6) + spB0;
                            guPosition(temp_s3_164, M2C_FIELD(temp_v0_149, f32 *, 0x18) * 57.295776f, M2C_FIELD(temp_v0_149, f32 *, 0x1C) * 57.295776f, M2C_FIELD(temp_v0_149, f32 *, 0x20) * 57.295776f, M2C_FIELD(temp_v0_149, f32 *, 0x30), M2C_FIELD(temp_v0_149, f32 *, 0), M2C_FIELD(temp_v0_149, f32 *, 4), M2C_FIELD(temp_v0_149, f32 *, 8));
                            temp_s1_174 = var_s1_78 + 8;
                            var_s1_78->words.w0 = 0xDA380003;
                            var_s1_78->words.w1 = (u32) temp_s3_164;
                            M2C_FIELD(var_s1_78, s32 *, 8) = 0xE7000000;
                            temp_s1_174->words.w1 = 0;
                            temp_a0_181 = temp_s4_134 * 2;
                            temp_a2_182 = temp_s2_136 * 2;
                            temp_t1_183 = temp_s2_136 << 6;
                            temp_a3_185 = temp_a2_182 - 1;
                            temp_a1_186 = -temp_a0_181;
                            temp_t0_187 = temp_s5_135 << 6;
                            temp_v0_188 = temp_a0_181 - 1;
                            temp_t7_189 = (temp_s5_135 + temp_s4_134) << 6;
                            temp_t2_190 = -temp_a2_182;
                            temp_s1_191 = temp_s1_174 + 8;
                            M2C_FIELD(var_s0_33, s16 *, 0) = temp_a1_186;
                            M2C_FIELD(var_s0_33, s16 *, 2) = temp_a3_185;
                            M2C_FIELD(var_s0_33, s16 *, 4) = 0;
                            M2C_FIELD(var_s0_33, s16 *, 8) = temp_t0_187;
                            M2C_FIELD(var_s0_33, s16 *, 0xA) = temp_t1_183;
                            M2C_FIELD(var_s0_33, s16 *, 0x10) = temp_v0_188;
                            M2C_FIELD(var_s0_33, s16 *, 0x12) = temp_a3_185;
                            M2C_FIELD(var_s0_33, s16 *, 0x14) = 0;
                            M2C_FIELD(var_s0_33, s16 *, 0x18) = temp_t7_189;
                            M2C_FIELD(var_s0_33, s16 *, 0x1A) = temp_t1_183;
                            M2C_FIELD(var_s0_33, s16 *, 0x22) = temp_t2_190;
                            M2C_FIELD(var_s0_33, s16 *, 0x20) = temp_v0_188;
                            M2C_FIELD(var_s0_33, s16 *, 0x24) = 0;
                            M2C_FIELD(var_s0_33, s16 *, 0x28) = temp_t7_189;
                            M2C_FIELD(var_s0_33, s16 *, 0x2A) = 0;
                            M2C_FIELD(var_s0_33, s16 *, 0x32) = temp_t2_190;
                            M2C_FIELD(var_s0_33, s16 *, 0x30) = temp_a1_186;
                            M2C_FIELD(var_s0_33, s16 *, 0x34) = 0;
                            M2C_FIELD(var_s0_33, s16 *, 0x38) = temp_t0_187;
                            M2C_FIELD(var_s0_33, s16 *, 0x3A) = 0;
                            M2C_FIELD(temp_s1_174, s32 *, 8) = 0x01004008;
                            var_s0_33 += 0x40;
                            temp_s1_219 = temp_s1_191 + 8;
                            temp_s1_191->words.w1 = osVirtualToPhysical(spB4);
                            temp_s1_219->words.w1 = 0x406;
                            M2C_FIELD(temp_s1_191, s32 *, 8) = 0x07000204;
                            var_s1_78 = temp_s1_219 + 8;
                            spB4 = var_s0_33;
                        }
                        spBC += 1;
                    }
                    temp_t3_237 = *(var_s7_92 + M2C_FIELD(arg1, u8 **, 4));
                    var_s7_92 += 1;
                    spC3 = temp_t3_237;
                } while (temp_t3_237 & 0xFF);
                spBC = 0;
            }
            temp_t4_246 = spC4 + 1;
            spC4 = temp_t4_246;
        } while (temp_t4_246 < (*(&D_global_asm_80754A35 + (M2C_FIELD(arg1, u8 *, 0xC) * 6)) + 1));
    }
    var_s1_78->words.w0 = 0xE7000000;
    var_s1_78->words.w1 = 0;
    return var_s1_78 + 8;
}
#endif

Gfx* func_global_asm_806FD490(Gfx* dl, u8 arg1, s16 x, s16 y, u8* arg4) {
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
    dl = func_global_asm_806FBEF0(dl, arg1, 1);
    while ((sp7F = *arg4++)) {
        if (sp7F != ' ') {
            func_global_asm_806FB914(arg1, &sp7F);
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

s16 func_global_asm_806FD7A8(s16 arg0, u8 arg1) {
    s16 var_v1;

    if (arg0 & 0x80) {
        arg0 ^= 0x80;
        var_v1 = D_global_asm_80754A34[arg0].kerning_animation;
    } else if (arg1 == ' ') {
        var_v1 = D_global_asm_80754A34[arg0].kerning_space;
    } else {
        func_global_asm_806FB914((s16)(s32)arg0, &arg1);
        var_v1 = D_global_asm_80754A18[arg0]->character[arg1].width;
    }
    var_v1 += D_global_asm_80754A34[arg0].kerning_character;
    return var_v1;
}

u8 func_global_asm_806FD894(s16 arg0) {
    if (arg0 & 0x80) {
        arg0 ^= 0x80;
    }
    return D_global_asm_80754A34[arg0].height;
}
