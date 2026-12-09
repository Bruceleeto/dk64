#include "common.h"

extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80754AD4;

Gfx *func_global_asm_806FD8E0(Gfx *dl, s16 style, char *string, s16 y, u8 extraBitfield) {
    s16 x = (D_global_asm_80744490 - getCenterOfString(style, string)) * 2;
    return printStyledText(dl, style, x, y * 4, string, extraBitfield);
}

Gfx *func_global_asm_806FD950(Gfx *dl, s16 style, char *string, s16 y) {
    return printStyledText(dl, style, 96, y * 4, string, 1);
}

void func_global_asm_806FD9A0(void) {
    D_global_asm_80754AD0 = NULL;
    D_global_asm_80754AD4 = 0;
}

Struct80754AD0 *func_global_asm_806FD9B4(s16 arg0) {
    Struct80754AD0 *current;

    current = D_global_asm_80754AD0;
    while (current != NULL && arg0 != current->unk1C) {
        current = current->next;
    }
    return current;
}

s32 func_global_asm_806FD9FC(Struct806FD9FC *arg0, s16 arg1, s16 arg2) {
    Struct80754AD0 *var_v0;

    var_v0 = func_global_asm_806FD9B4(arg1);
    *arg0 = var_v0->unk8[arg2];
    return arg0;
}

f32 func_global_asm_806FDA8C(s16 arg0) {
    return func_global_asm_806FD9B4(arg0)->unk18;
}

void func_global_asm_806FDAB8(s16 arg0, f32 arg1) {
    func_global_asm_806FD9B4(arg0)->unk18 = arg1;
}

void func_global_asm_806FDAEC(s16 arg0) {
    Struct80754AD0 *var_a1;
    Struct80754AD0 *var_v0;

    var_a1 = D_global_asm_80754AD0;
    var_v0 = NULL;
    while (var_a1 != NULL && arg0 != var_a1->unk1C) {
        var_v0 = var_a1;
        var_a1 = var_a1->next;
    }
    if (var_v0 != NULL) {
        var_v0->next = var_a1->next;
    } else {
        D_global_asm_80754AD0 = var_a1->next;
    }
    free(var_a1->unk4);
    free(var_a1->unk8);
    free(var_a1);
}

extern u8 D_global_asm_8074450C;

s16 func_global_asm_806FDB8C(s16 arg0, u8 *arg1, u8 arg2, f32 arg3, f32 arg4, f32 arg5) {
    Struct80754AD0 *temp_v0;
    Struct80754AD0 *var_v1;
    s16 i;
    u32 len;

    getCenterOfString(arg0, arg1);
    temp_v0 = malloc(sizeof(Struct80754AD0));
    func_global_asm_80611690(temp_v0);
    if (D_global_asm_80754AD0 == NULL) {
        D_global_asm_80754AD0 = temp_v0;
        D_global_asm_80754AD0->next = NULL;
        D_global_asm_80754AD4 = 0;
    } else {
        var_v1 = D_global_asm_80754AD0;
        while (var_v1->next) {
            var_v1 = var_v1->next;
        }
        var_v1->next = temp_v0;
        temp_v0->next = NULL;
    }
    temp_v0->unk1C = D_global_asm_80754AD4++;
    len = strlen(arg1);
    temp_v0->unk4 = malloc(len + 1);
    _strcpy(temp_v0->unk4, arg1);
    temp_v0->unkD = func_global_asm_806FBEAC(arg1);
    temp_v0->unk8 = malloc(temp_v0->unkD * sizeof(Struct806FD9FC));
    func_global_asm_80611690(temp_v0->unk8);
    temp_v0->unkC = arg0;
    for (i = 0; i < temp_v0->unkD; i++) {
        if (arg2 == 3) {
            temp_v0->unk8[i].unk0 = (((rand() >> 0xF) % 1440) - 0x50);
            temp_v0->unk8[i].unk4 = (((rand() >> 0xF) % 1120) - 0x50);
            temp_v0->unk8[i].unk20 = (((rand() >> 0xF) % 6283) / 1000.0);
            temp_v0->unk14 = 0.1f;
        } else {
            temp_v0->unk8[i].unk0 = arg3 * 4.0f;
            temp_v0->unk8[i].unk4 = arg4 * 4.0f;
            temp_v0->unk8[i].unk8 = arg5 * 4.0f;
            temp_v0->unk8[i].unk30 = D_global_asm_8074450C == 2 ? 1.0 : 0.1;
            temp_v0->unk14 = 0.2f;
        }
    }
    return temp_v0->unk1C;
}



void func_global_asm_806FDF1C(s16 arg0, char *arg1) {
    _strcpy(func_global_asm_806FD9B4(arg0)->unk4, arg1);
}

void func_global_asm_806FDF54(f32 *arg0, f32 *arg1) {
    while (*arg1 < 0.0f) {
        *arg1 += MATH_2PI_F;
    }
    while (MATH_2PI_F <= *arg1) {
        *arg1 -= MATH_2PI_F;
    }
    *arg0 = (func_global_asm_806CC190((*arg0 * 2048.0) / 3.14159274101257324, (*arg1 * 2048.0) / 3.14159274101257324, 5.0f) * M_PIF) * 0.00048828125;
}

// Jumptable, Close
#if 1 // NMDRAFT func_global_asm_806FE078
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_1025E0/func_global_asm_806FE078.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_80754A37;

Gfx *func_global_asm_806FE078(Gfx *dl, s16 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    f32 sp7C;
    f32 sp70;
    Gfx *temp_a0_948;
    Gfx *var_a0_959;
    Struct806FD9FC *temp_s1_808;
    Struct806FD9FC *temp_s1_813;
    Struct806FD9FC *temp_s1_818;
    Struct806FD9FC *temp_v0_782;
    Struct806FD9FC *temp_v0_791;
    Struct806FD9FC *temp_v0_800;
    Struct806FD9FC *temp_v0_829;
    Struct80754AD0 *temp_v0_159;
    f32 temp_f0_783;
    f32 temp_f0_830;
    f32 temp_f12_801;
    f32 temp_f18_346;
    f32 temp_f24_542;
    f32 temp_f2_322;
    f32 temp_f2_792;
    f32 temp_f4_669;
    f32 temp_f8_183;
    f32 var_f10_279;
    f32 var_f10_293;
    f32 var_f10_439;
    f32 var_f10_453;
    f32 var_f10_565;
    f32 var_f10_619;
    f32 var_f16_477;
    f32 var_f16_491;
    f32 var_f16_587;
    f32 var_f16_917;
    f32 var_f18_874;
    f32 var_f24_189;
    f32 var_f26_140;
    f32 var_f28_191;
    f32 var_f4_380;
    f32 var_f4_394;
    f32 var_f6_534;
    f32 var_f6_888;
    f32 var_f8_193;
    f32 var_f8_717;
    f64 temp_f20_684;
    f64 temp_f20_742;
    f64 var_f16_852;
    s16 var_s3_162;
    s16 var_s5_201;
    s32 temp_a0_268;
    s32 temp_a1_258;
    s32 temp_a2_261;
    s32 temp_s1_260;
    s32 temp_t6_436;
    s32 var_s6_199;
    s32 var_s7_200;
    u32 temp_v1_229;
    u8 temp_t0_188;
    u8 temp_v0_848;
    u8 temp_v1_213;
    u8 var_a1_205;

    var_f26_140 = arg3;
    temp_v0_159 = func_global_asm_806FD9B4(arg1);
    var_s3_162 = 0;
    temp_f8_183 = ((f32) D_global_asm_80744490 - ((f32) getCenterOfString((s16) temp_v0_159->unkC, temp_v0_159->unk4) * arg6)) / 2.0f;
    sp7C = (f32) ((s16) D_global_asm_80744490 >> 3);
    temp_t0_188 = temp_v0_159->unkD;
    var_f24_189 = temp_v0_159->unk10;
    var_f28_191 = temp_f8_183 + -3.0f;
    var_f8_193 = (f32) temp_t0_188;
    if ((s32) temp_t0_188 < 0) {
        var_f8_193 += 4294967296.0f;
    }
    var_s6_199 = 1;
    var_s7_200 = 1;
    var_s5_201 = 1;
    sp70 = 6.2831855f / var_f8_193;
    var_a1_205 = *temp_v0_159->unk4;
    if (var_a1_205 != 0) {
        do {
            temp_v1_213 = temp_v0_159->unkC;
            if (var_a1_205 != 0x20) {
                temp_v1_229 = (u32) ((f32) func_global_asm_806FD7A8((s16) temp_v1_213, var_a1_205) * arg6);
                temp_a1_258 = temp_v1_229 & 0xFF;
                temp_s1_260 = temp_v1_229 & 0xFF;
                temp_a2_261 = temp_a1_258 / 2;
                temp_a0_268 = temp_a2_261 & 0xFF;
                switch (arg2) {                     /* switch 1 */
                case 8:                             /* switch 1 */
                    var_f10_279 = (f32) temp_a0_268;
                    if (temp_a0_268 < 0) {
                        var_f10_279 += 4294967296.0f;
                    }
                    var_f10_293 = (f32) temp_s1_260;
                    temp_v0_159->unk8[var_s3_162].unkC = (var_f10_279 + var_f26_140) * 4.0f;
                    temp_v0_159->unk8[var_s3_162].unk10 = arg4 * 4.0f;
                    if (temp_s1_260 < 0) {
                        var_f10_293 += 4294967296.0f;
                    }
                    var_f26_140 += var_f10_293;
                    temp_v0_159->unk8[var_s3_162].unk34 = (f32) (((f64) func_global_asm_80612D1C(temp_v0_159->unk18) * 0.5) + (f64) arg6);
                    temp_f2_322 = temp_v0_159->unk18;
                    if (temp_f2_322 > 0.0f) {
                        temp_v0_159->unk18 = (f32) ((f64) temp_f2_322 - 0.1);
                    } else {
                        temp_v0_159->unk18 = 0.0f;
                    }
                    break;
                case 6:                             /* switch 1 */
                    var_s6_199 = 0;
                    temp_f18_346 = (var_f26_140 + 20.0f) * 4.0f;
                    var_s7_200 = 0;
                    var_f26_140 += 28.0f;
                    temp_v0_159->unk8[var_s3_162].unk0 = temp_f18_346;
                    temp_v0_159->unk8[var_s3_162].unk4 = arg4 * 4.0f;
                    temp_v0_159->unk8[var_s3_162].unk20 = (f32) ((f64) func_global_asm_80612D1C(temp_v0_159->unk18) * 0.35);
                    temp_v0_159->unk8[var_s3_162].unk30 = 1.5f;
                    break;
                case 5:                             /* switch 1 */
                    var_s6_199 = 0;
                    var_s7_200 = 0;
                    var_f4_380 = (f32) temp_a0_268;
                    if (temp_a0_268 < 0) {
                        var_f4_380 += 4294967296.0f;
                    }
                    var_f4_394 = (f32) temp_s1_260;
                    temp_v0_159->unk8[var_s3_162].unk0 = (var_f4_380 + var_f28_191) * 4.0f;
                    temp_v0_159->unk8[var_s3_162].unk4 = arg4 * 4.0f;
                    if (temp_s1_260 < 0) {
                        var_f4_394 += 4294967296.0f;
                    }
                    var_f28_191 += var_f4_394;
                    temp_v0_159->unk8[var_s3_162].unk20 = 0.0f;
                    temp_v0_159->unk8[var_s3_162].unk30 = (f32) (((f64) func_global_asm_80612D1C(var_f24_189) * 0.05) + 1.0);
                    var_f24_189 += sp70;
                    temp_v0_159->unk10 = (f32) ((f64) temp_v0_159->unk10 + 0.1);
                    break;
                case 4:                             /* switch 1 */
                    temp_t6_436 = temp_a2_261 & 0xFF;
                    var_f10_439 = (f32) temp_t6_436;
                    if (temp_t6_436 < 0) {
                        var_f10_439 += 4294967296.0f;
                    }
                    var_f10_453 = (f32) temp_a1_258;
                    temp_v0_159->unk8[var_s3_162].unkC = (var_f10_439 + var_f28_191) * 4.0f;
                    temp_v0_159->unk8[var_s3_162].unk10 = arg4 * 4.0f;
                    if (temp_a1_258 < 0) {
                        var_f10_453 += 4294967296.0f;
                    }
                    var_f28_191 += var_f10_453;
                    temp_v0_159->unk8[var_s3_162].unk34 = 1.0f;
                    break;
                case 3:                             /* switch 1 */
                    var_f16_477 = (f32) temp_a0_268;
                    if (temp_a0_268 < 0) {
                        var_f16_477 += 4294967296.0f;
                    }
                    var_f16_491 = (f32) temp_s1_260;
                    temp_v0_159->unk8[var_s3_162].unkC = (var_f16_477 + var_f28_191) * 4.0f;
                    temp_v0_159->unk8[var_s3_162].unk10 = arg4 * 4.0f;
                    if (temp_s1_260 < 0) {
                        var_f16_491 += 4294967296.0f;
                    }
                    var_f28_191 += var_f16_491;
                    temp_v0_159->unk8[var_s3_162].unk2C = 0.0f;
                    temp_v0_159->unk8[var_s3_162].unk34 = (f32) (((f64) func_global_asm_80612D1C(var_f24_189) * 0.3) + 1.2);
                    var_f24_189 += sp70;
                    temp_v0_159->unk10 = (f32) ((f64) temp_v0_159->unk10 + 0.04);
                    break;
                case 1:                             /* switch 1 */
                    var_f6_534 = (f32) temp_a0_268;
                    if (temp_a0_268 < 0) {
                        var_f6_534 += 4294967296.0f;
                    }
                    temp_f24_542 = var_f24_189 - (var_f6_534 * 0.013f);
                    temp_v0_159->unk8[var_s3_162].unkC = ((func_global_asm_80612D1C(temp_f24_542) * sp7C) + var_f26_140) * 4.0f;
                    var_f10_565 = (f32) temp_s1_260;
                    temp_v0_159->unk8[var_s3_162].unk10 = ((func_global_asm_80612D10(temp_f24_542) * sp7C) + arg4) * 4.0f;
                    temp_v0_159->unk8[var_s3_162].unk2C = 3.1415927f - temp_f24_542;
                    if (temp_s1_260 < 0) {
                        var_f10_565 += 4294967296.0f;
                    }
                    var_f24_189 = temp_f24_542 - (var_f10_565 * 0.013f);
                    break;
                case 2:                             /* switch 1 */
                    var_f16_587 = (f32) temp_a0_268;
                    if (temp_a0_268 < 0) {
                        var_f16_587 += 4294967296.0f;
                    }
                    temp_v0_159->unk8[var_s3_162].unkC = (var_f16_587 + var_f28_191) * 4.0f;
                    var_f10_619 = (f32) temp_s1_260;
                    temp_v0_159->unk8[var_s3_162].unk10 = (f32) ((((f64) func_global_asm_80612D1C(var_f24_189 * 2.0f) * 5.0) + (f64) arg4) * 4.0);
                    if (temp_s1_260 < 0) {
                        var_f10_619 += 4294967296.0f;
                    }
                    var_f24_189 += sp70;
                    var_f28_191 += var_f10_619;
                    temp_v0_159->unk8[var_s3_162].unk20 = (f32) ((f64) func_global_asm_80612D1C(var_f24_189 * 2.0f) * 0.5);
                    temp_v0_159->unk10 = (f32) ((f64) temp_v0_159->unk10 - 0.01);
                    temp_v0_159->unk8[var_s3_162].unk34 = arg6;
                    break;
                case 9:                             /* switch 1 */
                    temp_f4_669 = var_f26_140 - (f32) (temp_a0_268 * 4);
                    var_f26_140 -= (f32) (temp_s1_260 * 4);
                    temp_v0_159->unk8[var_s3_162].unkC = temp_f4_669;
                    temp_v0_159->unk8[var_s3_162].unk10 = arg4;
                    temp_v0_159->unk8[var_s3_162].unk14 = arg5;
                    var_f24_189 += sp70;
                    temp_f20_684 = (f64) arg6;
                    temp_v0_159->unk8[var_s3_162].unk34 = (f32) (((f64) func_global_asm_80612D1C(var_f24_189) * (0.2 * temp_f20_684)) + temp_f20_684);
                    temp_v0_159->unk8[var_s3_162].unk2C = 3.1415927f;
                    temp_v0_159->unk10 = (f32) ((f64) temp_v0_159->unk10 - 0.08);
                    break;
                case 10:                            /* switch 1 */
                    var_f8_717 = (f32) temp_s1_260;
                    temp_v0_159->unk8[var_s3_162].unkC = var_f26_140;
                    temp_v0_159->unk8[var_s3_162].unk10 = arg4;
                    if (temp_s1_260 < 0) {
                        var_f8_717 += 4294967296.0f;
                    }
                    temp_v0_159->unk8[var_s3_162].unk14 = var_f8_717 + arg5;
                    var_f24_189 += sp70;
                    arg5 += (f32) (temp_s1_260 * 4);
                    temp_f20_742 = (f64) arg6;
                    temp_v0_159->unk8[var_s3_162].unk34 = (f32) (((f64) func_global_asm_80612D1C(var_f24_189) * (0.2 * temp_f20_742)) + temp_f20_742);
                    temp_v0_159->unk8[var_s3_162].unk24 = 1.5707964f;
                    temp_v0_159->unk8[var_s3_162].unk28 = -1.5707964f;
                    temp_v0_159->unk8[var_s3_162].unk2C = 0.0f;
                    temp_v0_159->unk10 = (f32) ((f64) temp_v0_159->unk10 - 0.08);
                    break;
                }
                if (var_s6_199 != 0) {
                    temp_v0_782 = &temp_v0_159->unk8[var_s3_162];
                    temp_f0_783 = temp_v0_782->unk0;
                    temp_v0_782->unk0 = ((temp_v0_782->unkC - temp_f0_783) * temp_v0_159->unk14) + temp_f0_783;
                    temp_v0_791 = &temp_v0_159->unk8[var_s3_162];
                    temp_f2_792 = temp_v0_791->unk4;
                    temp_v0_791->unk4 = ((temp_v0_791->unk10 - temp_f2_792) * temp_v0_159->unk14) + temp_f2_792;
                    temp_v0_800 = &temp_v0_159->unk8[var_s3_162];
                    temp_f12_801 = temp_v0_800->unk8;
                    temp_v0_800->unk8 = ((temp_v0_800->unk14 - temp_f12_801) * temp_v0_159->unk14) + temp_f12_801;
                    temp_s1_808 = &temp_v0_159->unk8[var_s3_162];
                    func_global_asm_806FDF54(&temp_s1_808->unk18, &temp_s1_808->unk24);
                    temp_s1_813 = &temp_v0_159->unk8[var_s3_162];
                    func_global_asm_806FDF54(&temp_s1_813->unk1C, &temp_s1_813->unk28);
                    temp_s1_818 = &temp_v0_159->unk8[var_s3_162];
                    func_global_asm_806FDF54(&temp_s1_818->unk20, &temp_s1_818->unk2C);
                }
                if (var_s7_200 != 0) {
                    temp_v0_829 = &temp_v0_159->unk8[var_s3_162];
                    temp_f0_830 = temp_v0_829->unk30;
                    temp_v0_829->unk30 = ((temp_v0_829->unk34 - temp_f0_830) * temp_v0_159->unk14) + temp_f0_830;
                }
                var_s3_162 += 1;
            } else {
                temp_v0_848 = *(&D_global_asm_80754A37 + (temp_v1_213 * 6));
                var_f16_852 = (f64) temp_v0_848;
                if ((s32) temp_v0_848 < 0) {
                    var_f16_852 += 4294967296.0;
                }
                switch (arg2) {                     /* switch 2 */
                case 1:                             /* switch 2 */
                    var_f18_874 = (f32) temp_v0_848;
                    if ((s32) temp_v0_848 < 0) {
                        var_f18_874 += 4294967296.0f;
                    }
                    var_f24_189 -= var_f18_874 * 0.013f;
                    break;
                case 2:                             /* switch 2 */
                case 3:                             /* switch 2 */
                case 4:                             /* switch 2 */
                case 5:                             /* switch 2 */
                case 8:                             /* switch 2 */
                    var_f6_888 = (f32) temp_v0_848;
                    if ((s32) temp_v0_848 < 0) {
                        var_f6_888 += 4294967296.0f;
                    }
                    var_f28_191 += var_f6_888;
                    break;
                case 6:                             /* switch 2 */
                    var_f26_140 += 32.0f;
                    break;
                case 10:                            /* switch 2 */
                    arg5 += (f32) temp_v0_848;
                    break;
                default:                            /* switch 2 */
                    var_f16_917 = (f32) temp_v0_848;
                    if ((s32) temp_v0_848 < 0) {
                        var_f16_917 += 4294967296.0f;
                    }
                    var_f26_140 += var_f16_917;
                    break;
                }
                var_f24_189 = (f32) ((f64) var_f24_189 - (var_f16_852 * 0.019));
            }
            if (var_f24_189 < 0.0f) {
                var_f24_189 += 6.2831855f;
            }
            var_a1_205 = *(var_s5_201 + temp_v0_159->unk4);
            var_s5_201 += 1;
        } while (var_a1_205 != 0);
    }
    temp_a0_948 = dl + 8;
    dl->words.w0 = 0xE7000000;
    dl->words.w1 = 0;
    M2C_FIELD(dl, s32 *, 8) = 0xE200001C;
    temp_a0_948->words.w1 = 0x504240;
    var_a0_959 = temp_a0_948 + 8;
    switch (arg2) {                                 /* switch 3; irregular */
    case 0x9:                                       /* switch 3 */
    case 0xA:                                       /* switch 3 */
        return func_global_asm_806FD094(var_a0_959, temp_v0_159);
    case 0xFF:                                      /* switch 3 */
        temp_v0_159->unk10 = (f32) ((f64) temp_v0_159->unk10 + 0.04);
        return func_global_asm_806FD094(var_a0_959, temp_v0_159);
    case 0x8:                                       /* switch 3 */
        dl = var_a0_959;
        if (func_global_asm_805FCA64() == 0) {
            return dl;
        }
        var_a0_959 = dl;
    default:                                        /* switch 3 */
block_80:
        temp_v0_159->unk10 = (f32) ((f64) temp_v0_159->unk10 + 0.04);
        return func_global_asm_806FCC88(var_a0_959, temp_v0_159);
    case 0x1:                                       /* switch 3 */
        temp_v0_159->unk10 = (f32) ((f64) temp_v0_159->unk10 + 0.02);
        goto block_80;
    }
}
#endif

Gfx *func_global_asm_806FCC88(Gfx *, Struct80754AD0 *);
Gfx *func_global_asm_806FD094(Gfx *, Struct80754AD0 *);
s32 func_global_asm_806FD7A8(s16, u8);
extern Struct80754A34 D_global_asm_80754A34[];

/*
Gfx *func_global_asm_806FE078(Gfx *dl, s16 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    Struct80754AD0 *temp_v0;
    f32 var_f24;
    f32 var_f26;
    f32 var_f28;
    f32 sp7C;
    s16 i, var_s5;
    u8 var_s7;
    f32 sp70;
    u8 var_s6;
    u8 temp_a0;
    u8 temp_v1_2;
    u8 ch;
    f32 center;

    var_f26 = arg3;
    temp_v0 = func_global_asm_806FD9B4(arg1);
    i = 0;
    center = getCenterOfString(temp_v0->unkC, temp_v0->unk4);
    var_f28 = ((D_global_asm_80744490 - (center * arg6)) / 2) + -3.0f;
    sp7C = D_global_asm_80744490 >> 3;
    var_f24 = temp_v0->unk10;
    sp70 = MATH_2PI_F / temp_v0->unkD;
    var_s5 = 1;
    var_s6 = TRUE;
    var_s7 = TRUE;
    ch = temp_v0->unk4[0];
    while (ch) {
        if (ch != ' ') {
            temp_v1_2 = func_global_asm_806FD7A8(temp_v0->unkC, ch) * arg6;
            temp_a0 = temp_v1_2 / 2;
            switch (arg2) {
            case 8:
                temp_v0->unk8[i].unkC = (temp_a0 + var_f26) * 4.0f;
                temp_v0->unk8[i].unk10 = arg4 * 4.0f;
                var_f26 += temp_v1_2;
                temp_v0->unk8[i].unk34 = (func_global_asm_80612D1C(temp_v0->unk18) * 0.5) + arg6;
                if (temp_v0->unk18 > 0.0f) {
                    temp_v0->unk18 -= 0.1;
                } else {
                    temp_v0->unk18 = 0.0f;
                }
                break;
            case 6:
                var_s6 = FALSE;
                var_s7 = FALSE;
                temp_v0->unk8[i].unk0 = (var_f26 + 20.0f) * 4.0f;
                temp_v0->unk8[i].unk4 = arg4 * 4.0f;
                var_f26 += 28.0f;
                temp_v0->unk8[i].unk20 = func_global_asm_80612D1C(temp_v0->unk18) * 0.35;
                temp_v0->unk8[i].unk30 = 1.5f;
                break;
            case 5:
                var_s6 = FALSE;
                var_s7 = FALSE;
                temp_v0->unk8[i].unk0 = (temp_a0 + var_f28) * 4.0f;
                temp_v0->unk8[i].unk4 = arg4 * 4.0f;
                var_f28 += temp_v1_2;
                temp_v0->unk8[i].unk20 = 0.0f;
                temp_v0->unk8[i].unk30 = (func_global_asm_80612D1C(var_f24) * 0.05) + 1.0;
                var_f24 += sp70;
                temp_v0->unk10 += 0.1;
                break;
            case 4:
                temp_v0->unk8[i].unkC = (temp_a0 + var_f28) * 4.0f;
                temp_v0->unk8[i].unk10 = arg4 * 4.0f;
                var_f28 += temp_v1_2;
                temp_v0->unk8[i].unk34 = 1.0f;
                break;
            case 3:
                temp_v0->unk8[i].unkC = (temp_a0 + var_f28) * 4.0f;
                temp_v0->unk8[i].unk10 = arg4 * 4.0f;
                var_f28 += temp_v1_2;
                temp_v0->unk8[i].unk2C = 0.0f;
                temp_v0->unk8[i].unk34 = (func_global_asm_80612D1C(var_f24) * 0.3) + 1.2;
                var_f24 += sp70;
                temp_v0->unk10 += 0.04;
                break;
            case 1:
                var_f24 -= (temp_a0 * 0.013f);
                temp_v0->unk8[i].unkC = (((func_global_asm_80612D1C(var_f24) * sp7C) + var_f26) * 4.0f);
                temp_v0->unk8[i].unk10 = (((func_global_asm_80612D10(var_f24) * sp7C) + arg4) * 4.0f);
                temp_v0->unk8[i].unk2C = (3.1415927f - var_f24);
                var_f24 -= (temp_v1_2 * 0.013f);
                break;
            case 2:
                temp_v0->unk8[i].unkC = ((temp_a0 + var_f28) * 4.0f);
                temp_v0->unk8[i].unk10 = ((func_global_asm_80612D1C(var_f24 * 2) * 5.0) + arg4) * 4.0;
                var_f28 += temp_v1_2;
                var_f24 += sp70;
                temp_v0->unk8[i].unk20 = (func_global_asm_80612D1C(var_f24 * 2) * 0.5);
                temp_v0->unk10 -= 0.01;
                temp_v0->unk8[i].unk34 = arg6;
                break;
            case 9:
                temp_v0->unk8[i].unkC = var_f26 - temp_a0 * 4;
                temp_v0->unk8[i].unk10 = arg4;
                temp_v0->unk8[i].unk14 = arg5;
                var_f26 -= temp_v1_2 * 4;
                var_f24 += sp70;
                temp_v0->unk8[i].unk34 = ((func_global_asm_80612D1C(var_f24) * (0.2 * arg6)) + arg6);
                temp_v0->unk8[i].unk2C = MATH_PI_F;
                temp_v0->unk10 -= 0.08;
                break;
            case 10:
                temp_v0->unk8[i].unkC = var_f26;
                temp_v0->unk8[i].unk10 = arg4;
                temp_v0->unk8[i].unk14 = (temp_v1_2 + arg5);
                arg5 += (temp_v1_2 * 4);
                var_f24 += sp70;
                temp_v0->unk8[i].unk34 = ((func_global_asm_80612D1C(var_f24) * (0.2 * arg6)) + arg6);
                temp_v0->unk8[i].unk24 = MATH_HALFPI_F;
                temp_v0->unk8[i].unk28 = -MATH_HALFPI_F;
                temp_v0->unk8[i].unk2C = 0.0f;
                temp_v0->unk10 -= 0.08;
                break;
            }
            if (var_s6) {
                temp_v0->unk8[i].unk0 = temp_v0->unk8[i].unk0 + (temp_v0->unk8[i].unkC - temp_v0->unk8[i].unk0) * temp_v0->unk14;
                temp_v0->unk8[i].unk4 = temp_v0->unk8[i].unk4 + (temp_v0->unk8[i].unk10 - temp_v0->unk8[i].unk4) * temp_v0->unk14;
                temp_v0->unk8[i].unk8 = temp_v0->unk8[i].unk8 + (temp_v0->unk8[i].unk14 - temp_v0->unk8[i].unk8) * temp_v0->unk14;
                func_global_asm_806FDF54(&temp_v0->unk8[i].unk18, &temp_v0->unk8[i].unk24);
                func_global_asm_806FDF54(&temp_v0->unk8[i].unk1C, &temp_v0->unk8[i].unk28);
                func_global_asm_806FDF54(&temp_v0->unk8[i].unk20, &temp_v0->unk8[i].unk2C);
            }
            if (var_s7) {
                temp_v0->unk8[i].unk30 = temp_v0->unk8[i].unk30 + (temp_v0->unk8[i].unk34 - temp_v0->unk8[i].unk30) * temp_v0->unk14;
            }
            i++;
        } else {
            switch (arg2) {
            case 1:
                var_f24 -= D_global_asm_80754A34[temp_v0->unkC].kerning_space * 0.013f;
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 8:
                var_f28 += D_global_asm_80754A34[temp_v0->unkC].kerning_space;
                break;
            case 6:
                var_f26 += 32.0f;
                break;
            case 10:
                arg5 += D_global_asm_80754A34[temp_v0->unkC].kerning_space;
                break;
            default:
                var_f26 += D_global_asm_80754A34[temp_v0->unkC].kerning_space;
                break;
            }
            var_f24 -= (D_global_asm_80754A34[temp_v0->unkC].kerning_space * 0.019);
        }
        if (var_f24 < 0.0f) {
            var_f24 += MATH_2PI_F;
        }
        ch = temp_v0->unk4[var_s5++];
    }
    gDPPipeSync(dl++);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    switch (arg2) {
    case 0x9:
    case 0xA:
        return func_global_asm_806FD094(dl, temp_v0);
    case 0xFF:
        temp_v0->unk10 += 0.04;
        return func_global_asm_806FD094(dl, temp_v0);
    case 0x8:
        if (!func_global_asm_805FCA64()) {
            return dl;
        }
        break;
    case 0x1:
        temp_v0->unk10 += 0.02;
        break;
    }
    temp_v0->unk10 += 0.04;
    return func_global_asm_806FCC88(dl, temp_v0);
}
*/