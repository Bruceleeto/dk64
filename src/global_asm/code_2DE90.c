#include "common.h"

extern s32 D_global_asm_80744470[];
extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;
extern s16 D_global_asm_80744498;
extern s16 D_global_asm_8074449C;
extern s16 D_global_asm_807444A0;
extern s16 D_global_asm_807444A4;

extern u8 D_global_asm_80747B20;
extern s32 D_global_asm_80747B24;
extern s32 D_global_asm_80747B28;
extern u8 *D_global_asm_80747B2C;
extern s32 D_global_asm_80747B38;

extern u8 D_global_asm_80747B40;
extern f32 D_global_asm_80747B44;
extern f32 D_global_asm_80747B48;
extern f32 D_global_asm_80747B4C;
extern f32 D_global_asm_80747B50;

extern void *D_global_asm_807F5D80;
extern s8 D_global_asm_807F5D84;
extern s8 D_global_asm_807F5D85;
extern s16 D_global_asm_807F5D86;
extern s16 D_global_asm_807F5D88;
extern f32 D_global_asm_807F5D8C;
extern f32 D_global_asm_807F5D90;
extern f32 D_global_asm_807F5D94;
extern Mtx D_global_asm_807F5D98;
extern void *D_global_asm_807F5DD8;

void func_global_asm_807024E0(Gfx **, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, s32, s32, s32, void (*)(s32, s32, void *));
void func_global_asm_80704130(void*, u8, u8, u8, u8, u8);

void func_global_asm_80629190(void) {
    D_global_asm_807F5D84 = 0;
}

u8 func_global_asm_8062919C(void) {
    return D_global_asm_807F5D84;
}

u8 func_global_asm_806291A8(void) {
    return D_global_asm_80747B20;
}

void func_global_asm_806291B4(u8 arg0) {
    if ((D_global_asm_807F5D84 == 0) || (arg0 == 7)) {
        if (D_global_asm_807F5D84 == 0) {
            D_global_asm_807F5D80 = malloc(D_global_asm_80744490 * D_global_asm_80744494 * 2);
        }
        func_global_asm_8070A848(D_global_asm_807F5D80, D_global_asm_80744470[D_global_asm_807444FC]);
        D_global_asm_807F5D84 = 1;
        D_global_asm_80747B20 = 5;
        switch (arg0) {
            case 1:
                D_global_asm_807F5D86 = 0xFF;
                break;
            case 2:
                D_global_asm_807F5D86 = 0;
                break;
            case 0:
                D_global_asm_807F5D86 = 0x136;
                break;
            case 3:
                D_global_asm_807F5D86 = 0xA0;
                D_global_asm_807F5D88 = 0xA0;
                break;
            case 4:
            case 5:
                D_global_asm_807F5D8C = -5.0f;
                break;
            case 6:
                D_global_asm_807F5D94 = 0.0f;
                break;
            case 7:
                func_global_asm_8062A348();
                break;
        }
        D_global_asm_807F5D85 = arg0;
    }
}

Gfx *func_global_asm_80629300(Gfx *dl) {
    s32 sp54;

    sp54 = D_global_asm_80744478 * 0.5f;
    if (D_global_asm_80747B24 == 0) {
        guScale(&D_global_asm_807F5D98, 2.0f, 2.0f, 1.0f);
        D_global_asm_80747B24 = 1;
    }
    if ((D_global_asm_807F5D84 == 0) && (D_global_asm_80747B20 != 0)) {
        D_global_asm_80747B20--;
    }
    if (D_global_asm_807F5D84 < 0) {
        D_global_asm_807F5D84++;
        if (D_global_asm_807F5D84 == 0) {
            func_global_asm_8061134C(D_global_asm_807F5D80);
        }
    } else {
        if (D_global_asm_807F5D84 > 0) {
            gSPDisplayList(dl++, &D_1000118);
            dl = func_global_asm_805FD030(dl);
            gSPMatrix(dl++, &D_2000140, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
            gSPMatrix(dl++, &D_global_asm_807F5D98, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gDPPipeSync(dl++);
            gDPSetTextureFilter(dl++, G_TF_POINT);
            gDPSetColorDither(dl++, G_CD_DISABLE);
            gDPSetScissor(dl++, G_SC_NON_INTERLACE, D_global_asm_80744498, D_global_asm_8074449C, D_global_asm_807444A0, D_global_asm_807444A4);
            gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
            switch (D_global_asm_807F5D85) {
                case 7:
                    func_global_asm_8062A3F0();
                    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
                    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
                    func_global_asm_807023E8(&dl, D_global_asm_807F5D80, 0, 0x140, 0xF0, 0x20, 0x20, 0.0f, 0.0f, 319.0f, 239.0f, 0.0f, 0.0f);
                    if (global_properties_bitfield & 0x40) {
                        D_global_asm_807F5D84 = -2;
                    }
                    break;
                case 1:
                    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
                    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, D_global_asm_807F5D86);
                    func_global_asm_807023E8(&dl, D_global_asm_807F5D80, 0, 0x140, 0xF0, 0x20, 0x20, 0.0f, 0.0f, 319.0f, 239.0f, 0.0f, 0.0f);
                    D_global_asm_807F5D86 -= sp54 * 5;
                    if (D_global_asm_807F5D86 < 0) {
                        D_global_asm_807F5D84 = -2;
                    }
                    break;
                case 2:
                    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
                    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
                    func_global_asm_807023E8(&dl, D_global_asm_807F5D80, 0, 0x140, 0xF0, 0x20, 0x20, D_global_asm_807F5D86, 0.0f, 319.0f, 239.0f, D_global_asm_807F5D86, 0.0f);
                    gDPPipeSync(dl++);
                    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
                    if (D_global_asm_807F5D86 >= 0x11) {
                        func_global_asm_807024E0(&dl, D_global_asm_807F5D80, 0, 0x140, 0xF0, 0x10, 0x50, (D_global_asm_807F5D86 - 0x10), 0.0f, D_global_asm_807F5D86, 239.0f, (D_global_asm_807F5D86 - 0x10), 0.0f, 1, 0x10, 1, NULL);
                    }
                    D_global_asm_807F5D86 += (sp54 * 0xA);
                    if (D_global_asm_807F5D86 >= 0x137) {
                        D_global_asm_807F5D84 = -2;
                    }
                    break;
                case 0:
                    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
                    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
                    func_global_asm_807023E8(&dl, D_global_asm_807F5D80, 0, 0x140, 0xF0, 0xA, 0x50, 0.0f, 0.0f, D_global_asm_807F5D86, 239.0f, 0.0f, 0.0f);
                    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
                    if (D_global_asm_807F5D86 < 0x131) {
                        func_global_asm_807024E0(&dl, D_global_asm_807F5D80, 0, 0x140, 0xF0, 0x10, 0x20, D_global_asm_807F5D86, 0.0f, D_global_asm_807F5D86 + 0x10, 239.0f, D_global_asm_807F5D86, 0.0f, 1, 0x10, 2, NULL);
                    }
                    D_global_asm_807F5D86 -= (sp54 * 0xA);
                    if (D_global_asm_807F5D86 < 0xB) {
                        D_global_asm_807F5D84 = -2;
                    }
                    break;
                case 3:
                    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
                    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
                    func_global_asm_807023E8(&dl, D_global_asm_807F5D80, 0, 0x140, 0xF0, 0x20, 0x20, D_global_asm_807F5D86, 0.0f, 319.0f, 239.0f, D_global_asm_807F5D86, 0.0f);
                    func_global_asm_807023E8(&dl, D_global_asm_807F5D80, 0, 0x140, 0xF0, 0xA, 0x50, 0.0f, 0.0f, D_global_asm_807F5D88, 239.0f, 0.0f, 0.0f);
                    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
                    if (D_global_asm_807F5D86 >= 0x11) {
                        func_global_asm_807024E0(&dl, D_global_asm_807F5D80, 0, 0x140, 0xF0, 0x10, 0x50, (D_global_asm_807F5D86 - 0x10), 0.0f, D_global_asm_807F5D86, 239.0f, (D_global_asm_807F5D86 - 0x10), 0.0f, 1, 0x10, 1, NULL);
                    }
                    if (D_global_asm_807F5D88 < 0x131) {
                        func_global_asm_807024E0(&dl, D_global_asm_807F5D80, 0, 0x140, 0xF0, 0x10, 0x20, D_global_asm_807F5D88, 0.0f, D_global_asm_807F5D88 + 0x10, 239.0f, D_global_asm_807F5D88, 0.0f, 1, 0x10, 2, NULL);
                    }
                    D_global_asm_807F5D86 += (sp54 * 0xA);
                    D_global_asm_807F5D88 -= (sp54 * 0xA);
                    if (D_global_asm_807F5D86 >= 0x137) {
                        D_global_asm_807F5D84 = -2;
                    }
                    break;
                case 4:
                    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
                    D_global_asm_807F5D8C = D_global_asm_807F5D8C + (5.0 * sp54);
                    D_global_asm_807F5D90 = D_global_asm_807F5D8C + 40.0f;
                    func_global_asm_807024E0(&dl, D_global_asm_807F5D80, 0, 0x140, 0xF0, 0x20, 0x20, 0.0f, 0.0f, 320.0f, 239.0f, 0.0f, 0.0f, 1, 0x10, 1, func_global_asm_8062A24C);
                    if (D_global_asm_807F5D8C > 170.0f) {
                        D_global_asm_807F5D84 = -2;
                    }
                    break;
                case 5:
                    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
                    D_global_asm_807F5D8C = D_global_asm_807F5D8C + (12.0 * sp54);
                    D_global_asm_807F5D90 = D_global_asm_807F5D8C + 40.0f;
                    func_global_asm_807024E0(&dl, D_global_asm_807F5D80, 0, 0x140, 0xF0, 0x20, 0x20, 0.0f, 0.0f, 320.0f, 239.0f, 0.0f, 0.0f, 1, 0x10, 1, func_global_asm_8062A228);
                    if (D_global_asm_807F5D8C > 350.0f) {
                        D_global_asm_807F5D84 = -2;
                    }
                    break;
                case 6:
                    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
                    D_global_asm_807F5D94 = D_global_asm_807F5D94 + (15.0 * sp54);
                    func_global_asm_807024E0(&dl, D_global_asm_807F5D80, 0, 0x140, 0xF0, 0x20, 0x20, 0.0f, 0.0f, 320.0f, 239.0f, 0.0f, 0.0f, 1, 0x10, 1, func_global_asm_8062A130);
                    if (D_global_asm_807F5D94 > 350.0f) {
                        D_global_asm_807F5D84 = -2;
                    }
                    break;
            }
            gDPPipeSync(dl++);
            gDPSetColorDither(dl++, G_CD_MAGICSQ);
            gDPSetTextureFilter(dl++, G_TF_BILERP);
        }
    }
    return dl;
}

void func_global_asm_8062A130(s32 arg0, s32 arg1, void* arg2) {
    f32 temp_f0;
    s32 phi_v0;

    temp_f0 = func_global_asm_80665AE4(0xA0, 0x78, arg0, arg1);
    if (D_global_asm_807F5D94 < 20.0) {
        func_global_asm_80704130(arg2, 0xFF, 0xFF, 0xFF, 0xFF, 0);
        return;
    }
    phi_v0 = 0;
    if (D_global_asm_807F5D94 < temp_f0) {
        if ((temp_f0 - D_global_asm_807F5D94) < 25.0) {
            phi_v0 = (s16) (((temp_f0 - D_global_asm_807F5D94) / 25.0) * 255.0);
        } else {
            phi_v0 = 0xFF;
        }
    } else {
        phi_v0 = 0;
    }
    func_global_asm_80704130(arg2, 0xFF, 0xFF, 0xFF, phi_v0, 0);
}

void func_global_asm_8062A228(s32 arg0, s32 arg1, void *arg2) {
    func_global_asm_8062A274(arg0, arg1, arg2, 0, 0);
}

void func_global_asm_8062A24C(s32 arg0, s32 arg1, void *arg2) {
    func_global_asm_8062A274(arg0, arg1, arg2, 0xA0, 0x78);
}

void func_global_asm_8062A274(s32 arg0, s32 arg1, void *arg2, s32 arg3, s32 arg4) {
    f32 temp_f0;
    s32 temp_v0;
    s32 temp_v1;
    s16 phi_v0;

    temp_v0 = arg0 - arg3;
    temp_v1 = arg1 - arg4;
    temp_f0 = sqrtf(SQ(temp_v0) + SQ(temp_v1));
    if (temp_f0 < D_global_asm_807F5D8C) {
        phi_v0 = 0;
    } else if (D_global_asm_807F5D90 < temp_f0) {
        phi_v0 = 0xFF;
    } else {
        phi_v0 = ((temp_f0 - D_global_asm_807F5D8C) / (D_global_asm_807F5D90 - D_global_asm_807F5D8C)) * 255.0f;
    }
    func_global_asm_80704130(arg2, 0xFF, 0xFF, 0xFF, phi_v0, 0);
}

void func_global_asm_8062A348(void) {
    s32 phi_v1;

    D_global_asm_80747B2C = malloc((D_global_asm_80747B28 << 5) + 1);
    phi_v1 = 0;
    while (D_global_asm_80747B28 << 5 >= phi_v1) {
        // TODO: Might be better as array notation
        *(D_global_asm_80747B2C + phi_v1) = phi_v1 / D_global_asm_80747B28;
        phi_v1++;
    }
    D_global_asm_80747B38 = 0;
}

// https://decomp.me/scratch/LCH91
#if 1 // NMDRAFT func_global_asm_8062A3F0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2DE90/func_global_asm_8062A3F0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s32 D_global_asm_80747B30;
extern s32 D_global_asm_80747B34;
extern s32 D_global_asm_80747B3C;

void func_global_asm_8062A3F0(void) {
    s32 sp120;
    M2C_UNK spCC;
    M2C_UNK sp98;
    M2C_UNK sp64;
    M2C_UNK *var_a0_63;
    M2C_UNK *var_v0_60;
    M2C_UNK *var_v1_62;
    s32 temp_s5_53;
    s32 temp_t5_128;
    s32 temp_v0_220;
    s32 var_s4_59;
    s32 var_t1_107;
    s32 var_t2_174;
    s32 var_t2_52;
    s32 var_t3_49;
    s32 var_t4_50;
    s32 var_t5_51;
    s8 *var_v0_76;
    s8 temp_t6_85;
    s8 temp_t6_92;
    s8 temp_t8_91;
    u16 temp_a1_110;
    u16 temp_a1_81;
    u8 *temp_a0_127;
    u8 *temp_a0_187;
    u8 *temp_v0_115;
    u8 *temp_v0_182;
    u8 *temp_v1_119;
    u8 *temp_v1_185;
    u8 temp_t6_188;
    u8 temp_t7_129;
    u8 temp_t7_186;
    u8 temp_t8_125;
    u8 temp_t8_136;
    u8 temp_t9_118;
    void *temp_a1_61;
    void *var_a0_78;
    void *var_s1_20;
    void *var_s2_9;
    void *var_v1_79;

    var_s2_9 = D_global_asm_807F5D80;
    var_s1_20 = var_s2_9;
    if ((D_global_asm_80747B2C == NULL) || (D_global_asm_80747B3C < D_global_asm_80747B38)) {
        if (D_global_asm_80747B2C != NULL) {
            free(D_global_asm_80747B2C);
            D_global_asm_80747B2C = NULL;
        }
    } else {
        sp120 = 0;
        if (D_global_asm_80747B34 > 0) {
            do {
                var_t3_49 = 0;
                var_t4_50 = 0;
                var_t5_51 = 0;
                var_t2_52 = 0;
                temp_s5_53 = (s32) D_global_asm_80747B28 / 2;
                var_s4_59 = D_global_asm_80747B30 - temp_s5_53;
                if (D_global_asm_80747B28 > 0) {
                    var_v0_60 = &sp64;
                    temp_a1_61 = D_global_asm_80747B28 + var_v0_60;
                    var_v1_62 = &spCC;
                    var_a0_63 = &sp98;
                    do {
                        var_v0_60 += 1;
                        var_v1_62 += 1;
                        var_a0_63 += 1;
                        M2C_FIELD(var_v1_62, s8 *, -1) = 0;
                        M2C_FIELD(var_a0_63, s8 *, -1) = 0;
                        M2C_FIELD(var_v0_60, s8 *, -1) = 0;
                    } while ((u32) var_v0_60 < (u32) temp_a1_61);
                    var_t2_52 = 0;
                }
                var_v0_76 = &spCC + temp_s5_53;
                if (temp_s5_53 > 0) {
                    var_a0_78 = temp_s5_53 + &sp64;
                    var_v1_79 = &sp98 + temp_s5_53;
                    do {
                        temp_a1_81 = *var_s1_20;
                        var_t2_52 += 1;
                        temp_t6_85 = (temp_a1_81 >> 0xB) & 0x1F;
                        *var_v0_76 = temp_t6_85;
                        var_t3_49 += temp_t6_85 & 0xFF;
                        temp_t8_91 = (temp_a1_81 >> 6) & 0x1F;
                        temp_t6_92 = (temp_a1_81 >> 1) & 0x1F;
                        var_v0_76 += 1;
                        var_v1_79 += 1;
                        var_a0_78 += 1;
                        var_s1_20 += 2;
                        M2C_FIELD(var_v1_79, s8 *, -1) = temp_t8_91;
                        var_t5_51 += temp_t8_91 & 0xFF;
                        M2C_FIELD(var_a0_78, s8 *, -1) = temp_t6_92;
                        var_t4_50 += temp_t6_92 & 0xFF;
                    } while (var_t2_52 < temp_s5_53);
                    var_t2_52 = 0;
                }
                var_t1_107 = 0;
                if (var_s4_59 > 0) {
                    do {
                        temp_a1_110 = *var_s1_20;
                        var_s1_20 += 2;
                        if (var_t1_107 >= D_global_asm_80747B28) {
                            var_t1_107 = 0;
                        }
                        temp_v0_115 = &spCC + var_t1_107;
                        temp_t9_118 = (temp_a1_110 >> 0xB) & 0x1F;
                        temp_v1_119 = &sp98 + var_t1_107;
                        var_t3_49 = (var_t3_49 - *temp_v0_115) + (temp_t9_118 & 0xFF);
                        temp_t8_125 = (temp_a1_110 >> 6) & 0x1F;
                        temp_a0_127 = var_t1_107 + &sp64;
                        temp_t5_128 = var_t5_51 - *temp_v1_119;
                        temp_t7_129 = *temp_a0_127;
                        *temp_v0_115 = temp_t9_118;
                        *temp_v1_119 = temp_t8_125;
                        temp_t8_136 = (temp_a1_110 >> 1) & 0x1F;
                        *temp_a0_127 = temp_t8_136;
                        var_t5_51 = temp_t5_128 + (temp_t8_125 & 0xFF);
                        var_t4_50 = (var_t4_50 - temp_t7_129) + (temp_t8_136 & 0xFF);
                        var_t2_52 += 1;
                        var_t1_107 += 1;
                        *var_s2_9 = (s16) ((D_global_asm_80747B2C[var_t3_49] << 0xB) | 1 | (D_global_asm_80747B2C[var_t4_50] * 2) | (D_global_asm_80747B2C[var_t5_51] << 6));
                        var_s2_9 += 2;
                        var_s4_59 = D_global_asm_80747B30 - ((s32) D_global_asm_80747B28 / 2);
                    } while (var_t2_52 < var_s4_59);
                }
                var_t2_174 = var_s4_59;
                if (var_s4_59 < D_global_asm_80747B30) {
                    do {
                        if (var_t1_107 >= D_global_asm_80747B28) {
                            var_t1_107 = 0;
                        }
                        temp_v0_182 = &spCC + var_t1_107;
                        temp_v1_185 = &sp98 + var_t1_107;
                        temp_t7_186 = *temp_v1_185;
                        temp_a0_187 = var_t1_107 + &sp64;
                        temp_t6_188 = *temp_a0_187;
                        var_t3_49 -= *temp_v0_182;
                        *temp_v0_182 = 0;
                        *temp_v1_185 = 0;
                        *temp_a0_187 = 0;
                        var_t5_51 -= temp_t7_186;
                        var_t4_50 -= temp_t6_188;
                        var_t2_174 += 1;
                        var_t1_107 += 1;
                        *var_s2_9 = (s16) ((D_global_asm_80747B2C[var_t3_49] << 0xB) | 1 | (D_global_asm_80747B2C[var_t4_50] * 2) | (D_global_asm_80747B2C[var_t5_51] << 6));
                        var_s2_9 += 2;
                    } while (var_t2_174 < D_global_asm_80747B30);
                }
                temp_v0_220 = sp120 + 1;
                sp120 = temp_v0_220;
            } while (temp_v0_220 < D_global_asm_80747B34);
        }
        D_global_asm_80747B38 += 1;
    }
}
#endif

void func_global_asm_8062A774(void) {
    if (!D_global_asm_80747B40) {
        D_global_asm_807F5DD8 = malloc(0x25800);
        memset(D_global_asm_807F5DD8, 0, 0x25800);
        D_global_asm_80747B40 = 1;
    }
}

void func_global_asm_8062A7D0(void) {
    if (D_global_asm_80747B40) {
        func_global_asm_8061134C(D_global_asm_807F5DD8);
        D_global_asm_80747B40 = 0;
    }
}

void func_global_asm_8062A808(s32 arg0, s32 arg1) {
    D_global_asm_80747B4C = 2.0f;
    D_global_asm_80747B50 = 2.0f;
    D_global_asm_80747B44 = arg0;
    D_global_asm_80747B48 = arg1;
}

Gfx *func_global_asm_8062A844(Gfx *dl) {
    return dl;
}
