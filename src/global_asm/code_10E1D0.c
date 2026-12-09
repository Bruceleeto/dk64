#include "common.h"

typedef struct {
    s32 offset;
    s32 width;
    s32 height;
} TexEntry;

TexEntry D_global_asm_80754F80[] = {
    { 0x00, 4, 4 },
    { 0x10, 4, 4 },
    { 0x20, 4, 4 },
    { 0x30, 4, 4 },
    { 0x40, 4, 4 },
};
Gfx D_global_asm_80754FC0 = gsSPEndDisplayList();
u16 D_global_asm_80754FC8[] = {
    0x0001, 0x0001,
    0x0001, 0x0001,
    0x0001, 0x0001,
    0x0001, 0x0001,
    0x0001, 0x0001,
    0x0001, 0x0001,
    0x0001, 0x0001,
    0x0001, 0x0001,
    0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF,
    0x0843, 0x0843,
    0x0843, 0x0843,
    0x0843, 0x0843,
    0x0843, 0x0843,
    0x0843, 0x0843,
    0x0843, 0x0843,
    0x0843, 0x0843,
    0x0843, 0x0843,
    0x7BDF, 0x7BDF,
    0x7BDF, 0x7BDF,
    0x7BDF, 0x7BDF,
    0x7BDF, 0x7BDF,
    0x7BDF, 0x7BDF,
    0x7BDF, 0x7BDF,
    0x7BDF, 0x7BDF,
    0x7BDF, 0x7BDF,
    0xC631, 0xC631,
    0xC631, 0xC631,
    0xC631, 0xC631,
    0xC631, 0xC631,
    0xC631, 0xC631,
    0xC631, 0xC631,
    0xC631, 0xC631,
    0xC631, 0xC631,
};
s32 D_global_asm_80755068 = 0;
s32 D_global_asm_8075506C = 0;
u8 D_global_asm_80755070 = 0;


extern u8 D_global_asm_807444F4;
extern f32 D_global_asm_807FD9C4;
extern u8 D_global_asm_807FD9BC;
extern u8 D_global_asm_807444F8;
extern u8 D_global_asm_807FD9BD;
extern s32 D_global_asm_8076D1F8;
extern s32 D_global_asm_807FD9C8;

void func_global_asm_807094D0(u8 arg0) { // init zipper
    D_global_asm_807444F4 = is_cutscene_active;
    switch (arg0) {
        case 2:
            D_global_asm_807FD9C4 = 1.0f;
            D_global_asm_807FD9BC = 0;
            D_global_asm_807444F8 = 1;
            is_cutscene_active = 6;
            break;
        case 3:
            D_global_asm_807FD9C4 = 0.5f;
            D_global_asm_807FD9BC = 0;
            D_global_asm_807444F8 = 2;
            is_cutscene_active = 6;
            D_global_asm_807FD9BD = 2;
            if ((D_global_asm_807444F4 == 1) && (D_global_asm_807FBB64 & 1)) {
                func_global_asm_80600BBC(NULL);
            }
            break;
    }
    func_global_asm_80737638(D_global_asm_8076D1F8, 0x1BC, 0x7FFF, 0x3F, 1.0f, 0, &D_global_asm_807FD9C8);
}

extern TexEntry *D_global_asm_807FD9B4;
extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;

void func_global_asm_807095E4(s32 arg0, s32 arg1) {
    s32 temp_t0;
    s32 temp_t1;
    s32 var_a2;
    s32 var_a3;
    s32 var_t2;
    s32 var_t3;
    s32 var_t4;
    s32 var_v0;
    s32 var_v1;

    var_v0 = D_global_asm_80744490 / arg0;
    var_a2 = D_global_asm_80744494 / arg1;
    temp_t0 = D_global_asm_80744490 - (arg0 * var_v0);
    temp_t1 = D_global_asm_80744494 - (arg1 * var_a2);
    if (temp_t0 > 0) {
        var_v0++;
    }
    if (temp_t1 > 0) {
        var_a2++;
    }
    var_t2 = 0;
    if (temp_t1) {
        var_t3 = D_global_asm_80744494 - temp_t1;
    } else {
        var_t3 = D_global_asm_80744494 - arg1;
    }
    for (var_a3 = 0; var_a3 < var_a2; var_a3++) {
        var_v1 = 0;
        for (var_t4 = 0; var_t4 < var_v0; var_t4++) {
            D_global_asm_807FD9B4[var_t2].offset = (D_global_asm_80744490 * var_t3) + var_v1;
            if ((temp_t0) && ((u32)var_v0 == (var_t4 + 1))) {
                D_global_asm_807FD9B4[var_t2].width = temp_t0;
            } else {
                D_global_asm_807FD9B4[var_t2].width = arg0;
            }
            if ((temp_t1) && (!var_a3)) {
                D_global_asm_807FD9B4[var_t2].height = temp_t1;
            } else {
                D_global_asm_807FD9B4[var_t2].height = arg1;
            }
            var_v1 += arg0;
            var_t2++;
        }
        var_t3 -= arg1;
    }
}

#if 1 // NMDRAFT func_global_asm_80709890
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_10E1D0/func_global_asm_80709890.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80709890(void *arg0, void **arg1, void **arg2, void **arg3) {
    void *sp20;
    s32 *temp_a0_107;
    s32 *temp_a0_125;
    s32 *temp_a3_46;
    s32 *temp_t7_126;
    s32 *temp_v0_95;
    s32 *var_v0_49;
    s32 *var_v0_77;
    s32 *var_v0_98;
    s32 temp_t1_109;
    s32 temp_t6_101;
    s32 temp_v0_142;
    s32 temp_v0_62;
    s32 temp_v1_53;
    s32 temp_v1_81;
    s32 var_a1_114;
    s32 var_a2_44;
    s32 var_a2_72;
    s32 var_a3_92;
    s32 var_v1_93;
    void *temp_a0_36;
    void *temp_a0_74;
    void *temp_a1_40;
    void *temp_t2_73;
    void *temp_v0_118;
    void *temp_v1_64;

    if (arg0 == NULL) {
        return 0;
    }
    if (arg1 == NULL) {
        return 0;
    }
    D_global_asm_807FD9B4 = malloc(0x708U);
    M2C_FIELD(arg0, void **, 0x10) = malloc(M2C_FIELD(arg0, s32 *, 0) * 0x10);
    temp_a0_36 = arg0 + 0x2C;
    temp_a1_40 = temp_a0_36 + (M2C_FIELD(arg0, s32 *, 0) * 0xC);
    M2C_FIELD(arg0, void **, 0x14) = malloc(M2C_FIELD(arg0, s32 *, 0) * 0x10);
    M2C_FIELD(arg0, void **, 8) = temp_a0_36;
    M2C_FIELD(arg0, void **, 0xC) = temp_a1_40;
    var_a2_44 = 1;
    temp_a3_46 = temp_a1_40 + (M2C_FIELD(arg0, s32 *, 4) * 0x1C);
    M2C_FIELD(arg0, s32 **, 0x18) = temp_a3_46;
    var_v0_49 = temp_a3_46 + 4;
    if (*temp_a3_46 != 0) {
        do {
            temp_v1_53 = *var_v0_49;
            var_a2_44 += 1;
            var_v0_49 += 4;
        } while (temp_v1_53 != 0);
    }
    temp_v0_62 = var_a2_44 * 4;
    temp_v1_64 = M2C_FIELD(arg0, s32 **, 0x18) + temp_v0_62;
    M2C_FIELD(arg0, void **, 0x20) = temp_v1_64;
    M2C_FIELD(arg0, void **, 0x1C) = (void *) (temp_v1_64 + temp_v0_62);
    *arg1 = arg0;
    if (arg2 != NULL) {
        var_a2_72 = 1;
        temp_t2_73 = M2C_FIELD(arg0, void **, 0x1C) + temp_v0_62;
        temp_a0_74 = temp_t2_73 + 0xC;
        M2C_FIELD(temp_t2_73, void **, 8) = temp_a0_74;
        var_v0_77 = temp_a0_74 + 0x1C;
        if (M2C_FIELD(temp_t2_73, s32 *, 0xC) != 0) {
            do {
                temp_v1_81 = *var_v0_77;
                var_a2_72 += 1;
                var_v0_77 += 0x1C;
            } while (temp_v1_81 != 0);
        }
        var_a3_92 = 1;
        var_v1_93 = 0;
        temp_v0_95 = M2C_FIELD(temp_t2_73, void **, 8) + (var_a2_72 * 0x1C);
        M2C_FIELD(temp_t2_73, s32 **, 0) = temp_v0_95;
        var_v0_98 = temp_v0_95 + 4;
        if (*temp_v0_95 != -1) {
            do {
                temp_t6_101 = *var_v0_98;
                var_a3_92 += 1;
                var_v0_98 += 4;
            } while (temp_t6_101 != -1);
        }
        temp_a0_107 = M2C_FIELD(temp_t2_73, s32 **, 0);
        temp_t1_109 = var_a3_92 * 4;
        var_a2_44 = 0;
        M2C_FIELD(temp_t2_73, void **, 4) = (void *) (temp_a0_107 + temp_t1_109);
        var_a1_114 = 0;
        if (*temp_a0_107 != -1) {
            do {
                temp_v0_118 = M2C_FIELD(temp_t2_73, void **, 4);
                var_a2_44 += 1;
                *(temp_v0_118 + var_v1_93) = temp_v0_118 + temp_t1_109 + (var_a1_114 * 2);
                temp_a0_125 = M2C_FIELD(temp_t2_73, s32 **, 0);
                temp_t7_126 = temp_a0_125 + var_v1_93;
                var_v1_93 += 4;
                var_a1_114 += *temp_t7_126;
            } while (*(temp_a0_125 + var_v1_93) != -1);
        }
        *arg2 = temp_t2_73;
        sp20 = temp_t2_73;
    }
    if (arg3 != NULL) {
        temp_v0_142 = var_a2_44 * 4;
        if (arg2 == NULL) {
            *arg3 = M2C_FIELD(arg0, void **, 0x1C) + temp_v0_142;
        } else {
            *arg3 = M2C_FIELD(sp20, s32 *, 4) + temp_v0_142;
        }
    }
    return 1;
}
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Struct807FD9A8_unkC;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    Struct807FD9A8_unkC *unkC;
    s32 unk10;
    s32 unk14;
    s32 *unk18;
    s32 *unk1C;
    s32 *unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Struct807FD9A8;

s32 func_global_asm_80709ACC(Struct807FD9A8 *arg0) {
    s32 *temp_a1;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 var_a3;
    s32 i;
    s32 var_t1;
    s32 var_v0;
    s32 var_v1;

    var_v1 = 0;
    var_t1 = 0;
    while (arg0->unk18[var_t1] != 0) {
        var_v0 = arg0->unkC[var_v1].unk0;
        var_a3 = arg0->unkC[var_v1].unk0;
        for (i = 0; i < arg0->unk18[var_t1]; i++, var_v1++) {
            if (var_a3 < arg0->unkC[var_v1].unk0) {
                var_a3 = arg0->unkC[var_v1].unk0;
            } else if (arg0->unkC[var_v1].unk0 < var_v0) {
                var_v0 = arg0->unkC[var_v1].unk0;
            }
            if (var_a3 < arg0->unkC[var_v1].unk4) {
                var_a3 = arg0->unkC[var_v1].unk4;
            } else if (arg0->unkC[var_v1].unk4 < var_v0) {
                var_v0 = arg0->unkC[var_v1].unk4;
            }
            if (var_a3 < arg0->unkC[var_v1].unk8) {
                var_a3 = arg0->unkC[var_v1].unk8;
            } else if (arg0->unkC[var_v1].unk8 < var_v0) {
                var_v0 = arg0->unkC[var_v1].unk8;
            }
        }
        arg0->unk20[var_t1] = var_v0;
        arg0->unk1C[var_t1] = var_a3;
        var_t1++;
    }
    return 1;
}

s16 func_global_asm_8070C200(f32);                  /* extern */

typedef struct Struct80709BC4 {
    s32 unk0;
    s32 unk4;
    tuple_f *unk8;
    Struct807FD9A8_unkC *unkC;
    Vtx *unk10[2];
    s32 *unk18;
    s32 *unk1C;
    s32 *unk20;
} Struct80709BC4;

void func_global_asm_80709BC4(Gfx ** dl_ptr, Struct80709BC4* arg1, u16 *arg2) {
    s32 temp_s2;
    s32 temp_v1;
    s32 var_t4;
    s32 j;
    s32 var_fp;
    Gfx *dl;
    s32 i;
    s32 vtx_index; // 9c

    dl = *dl_ptr;
    for (j = 0; j < arg1->unk0; j++) {
        arg1->unk10[D_global_asm_807444FC][j].v.ob[0] = func_global_asm_8070C200(arg1->unk8[j].x);
        arg1->unk10[D_global_asm_807444FC][j].v.ob[1] = func_global_asm_8070C200(arg1->unk8[j].y);
        arg1->unk10[D_global_asm_807444FC][j].v.ob[2] = func_global_asm_8070C200(arg1->unk8[j].z);
    }
    var_t4 = 0;
    for (i = 0; arg1->unk18[i]; i++) {
        temp_s2 = arg1->unk20[i];
        var_fp = -0x63;
        vtx_index = (arg1->unk1C[i] - temp_s2) + 1;
        gSPVertex(dl++, osVirtualToPhysical(&arg1->unk10[D_global_asm_807444FC][temp_s2]), vtx_index, 0);
        for (j = 0; j < arg1->unk18[i]; j++) {
            temp_v1 = arg1->unkC[var_t4].unk18;
            if (temp_v1 != var_fp) {
                var_fp = temp_v1;
                if (temp_v1 < 0) {
                    temp_v1 = -1 - temp_v1;
                    gDPLoadTextureBlock(dl++,
                        &D_global_asm_80754FC8[D_global_asm_80754F80[temp_v1].offset],
                        G_IM_FMT_RGBA, G_IM_SIZ_16b,
                        D_global_asm_80754F80[temp_v1].width, D_global_asm_80754F80[temp_v1].height - 1,
                        0,
                        G_TX_NOMIRROR, G_TX_NOMIRROR,
                        G_TX_NOMASK,   G_TX_NOMASK,
                        G_TX_NOLOD,    G_TX_NOLOD);
                } else {
                    gDPLoadTextureTile(dl++,
                        &arg2[D_global_asm_807FD9B4[temp_v1].offset],
                        G_IM_FMT_RGBA, G_IM_SIZ_16b,
                        320, D_global_asm_807FD9B4[temp_v1].height,
                        0, 0,
                        D_global_asm_807FD9B4[temp_v1].width, D_global_asm_807FD9B4[temp_v1].height - 1,
                        0,
                        G_TX_NOMIRROR, G_TX_NOMIRROR,
                        G_TX_NOMASK,   G_TX_NOMASK,
                        G_TX_NOLOD,    G_TX_NOLOD);
                }
            }
            gSPModifyVertex(dl++, arg1->unkC[var_t4].unk0 - temp_s2, G_MWO_POINT_ST, arg1->unkC[var_t4].unkC);
            gSPModifyVertex(dl++, arg1->unkC[var_t4].unk4 - temp_s2, G_MWO_POINT_ST, arg1->unkC[var_t4].unk10);
            gSPModifyVertex(dl++, arg1->unkC[var_t4].unk8 - temp_s2, G_MWO_POINT_ST, arg1->unkC[var_t4].unk14);
            gSP1Triangle(dl++, arg1->unkC[var_t4].unk0 - temp_s2, arg1->unkC[var_t4].unk4 - temp_s2, arg1->unkC[var_t4].unk8 - temp_s2, 0);
            var_t4++;
        }
    }
    *dl_ptr = dl;
}

#if 1 // NMDRAFT func_global_asm_8070A220
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_10E1D0/func_global_asm_8070A220.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8070A220(Struct807FD9A8 *arg0, void *arg1, s32 arg2) {
    f32 temp_f0_119;
    f32 temp_f0_57;
    f32 temp_f10_175;
    f32 temp_f10_222;
    f32 temp_f10_268;
    f32 temp_f10_318;
    f32 temp_f12_121;
    f32 temp_f12_174;
    f32 temp_f12_266;
    f32 temp_f12_60;
    f32 temp_f16_223;
    f32 temp_f16_317;
    f32 temp_f20_72;
    f32 temp_f2_120;
    f32 temp_f2_59;
    f32 temp_f8_176;
    f32 temp_f8_221;
    f32 temp_f8_271;
    f32 temp_f8_316;
    s16 var_s5_19;
    s32 *var_a1_22;
    s32 *var_t2_14;
    s32 temp_a2_104;
    s32 temp_lo_114;
    s32 temp_lo_215;
    s32 temp_lo_310;
    s32 temp_lo_361;
    s32 temp_lo_365;
    s32 temp_t1_26;
    s32 temp_t4_102;
    s32 temp_v0_32;
    s32 temp_v0_360;
    s32 temp_v0_370;
    s32 temp_v0_375;
    s32 temp_v0_49;
    s32 temp_v1_33;
    s32 var_lo_166;
    s32 var_s1_163;
    s32 var_s1_53;
    s32 var_s3_21;
    s32 var_t0_28;
    u16 *temp_a3_106;
    u16 *var_a1_161;
    void *temp_a0_62;
    void *temp_v0_118;
    void *temp_v0_173;
    void *temp_v0_220;
    void *temp_v0_265;
    void *temp_v0_315;
    void *temp_v1_56;

    var_t2_14 = M2C_FIELD(arg1, s32 **, 8);
    var_s5_19 = 0;
    var_s3_21 = 0;
    if (*var_t2_14 != 0) {
        var_a1_22 = var_t2_14;
        do {
            temp_t1_26 = M2C_FIELD(var_a1_22, s32 *, 8);
            var_t0_28 = arg2;
            if (arg2 >= temp_t1_26) {
                temp_v0_32 = M2C_FIELD(var_a1_22, s32 *, 0xC);
                temp_v1_33 = M2C_FIELD(var_a1_22, s32 *, 0);
                if (temp_v0_32 < arg2) {
                    var_t0_28 = temp_v0_32;
                }
                switch (temp_v1_33) {               /* irregular */
                case 1:
                    temp_v0_49 = arg0->unk8;
                    var_s1_53 = 0;
                    temp_v1_56 = temp_v0_49 + (M2C_FIELD(var_a1_22, s32 *, 0x14) * 0xC);
                    temp_f0_57 = M2C_FIELD(temp_v1_56, f32 *, 0);
                    temp_f2_59 = M2C_FIELD(temp_v1_56, f32 *, 4);
                    temp_f12_60 = M2C_FIELD(temp_v1_56, f32 *, 8);
                    temp_a0_62 = temp_v0_49 + (M2C_FIELD(var_a1_22, s32 *, 0x18) * 0xC);
                    temp_f20_72 = M2C_FIELD(var_a1_22, f32 *, 0x10) * (f32) (temp_t1_26 - var_t0_28);
                    func_global_asm_8070D07C((f32 (*)[4]) &sp1B8[0], (f32 (*)[4]) &sp138[0], -(M2C_FIELD(temp_a0_62, f32 *, 0) - temp_f0_57), -(M2C_FIELD(temp_a0_62, f32 *, 4) - temp_f2_59), -(M2C_FIELD(temp_a0_62, f32 *, 8) - temp_f12_60), -temp_f0_57, -temp_f2_59, -temp_f12_60);
                    func_global_asm_8070CBA4((f32 (*)[4]) &sp178[0], temp_f20_72);
                    func_global_asm_8070C590((f32 (*)[4]) &sp178[0], (f32 (*)[4]) &sp1B8[0], (f32 (*)[4]) &spB8[0]);
                    func_global_asm_8070C590((f32 (*)[4]) &sp138[0], (f32 (*)[4]) &spB8[0], (f32 (*)[4]) &spF8[0]);
                    var_t2_14 = M2C_FIELD(arg1, s32 **, 8);
                    temp_t4_102 = M2C_FIELD((var_t2_14 + var_s3_21), s32 *, 4) * 4;
                    temp_a2_104 = *(M2C_FIELD(arg1, s32 *, 0) + temp_t4_102);
                    temp_a3_106 = *(M2C_FIELD(arg1, s32 *, 4) + temp_t4_102);
                    if (temp_a2_104 > 0) {
                        if (!(temp_a2_104 & 1) || (temp_lo_114 = *temp_a3_106 * 0xC, var_s1_53 = 1, temp_v0_118 = arg0->unk8 + temp_lo_114, temp_f0_119 = M2C_FIELD(temp_v0_118, f32 *, 0), temp_f2_120 = M2C_FIELD(temp_v0_118, f32 *, 4), temp_f12_121 = M2C_FIELD(temp_v0_118, f32 *, 8), M2C_FIELD(temp_v0_118, f32 *, 0) = (f32) (sp128 + ((temp_f0_119 * spF8[0]) + (temp_f2_120 * sp108) + (temp_f12_121 * sp118))), M2C_FIELD((arg0->unk8 + temp_lo_114), f32 *, 4) = (f32) (sp12C + ((temp_f0_119 * spF8[1]) + (temp_f2_120 * sp10C) + (temp_f12_121 * sp11C))), M2C_FIELD((arg0->unk8 + temp_lo_114), f32 *, 8) = (f32) (sp130 + ((temp_f0_119 * spF8[2]) + (temp_f2_120 * sp110) + (temp_f12_121 * sp120))), (temp_a2_104 != 1))) {
                            var_a1_161 = temp_a3_106 + (var_s1_53 * 2);
                            var_s1_163 = var_s1_53 + 2;
                            var_lo_166 = *var_a1_161 * 0xC;
                            if (var_s1_163 != temp_a2_104) {
                                do {
                                    temp_v0_173 = arg0->unk8 + var_lo_166;
                                    temp_f12_174 = M2C_FIELD(temp_v0_173, f32 *, 0);
                                    temp_f10_175 = M2C_FIELD(temp_v0_173, f32 *, 4);
                                    temp_f8_176 = M2C_FIELD(temp_v0_173, f32 *, 8);
                                    var_s1_163 += 2;
                                    var_a1_161 += 4;
                                    M2C_FIELD(temp_v0_173, f32 *, 0) = (f32) (sp128 + ((temp_f12_174 * spF8[0]) + (temp_f10_175 * sp108) + (temp_f8_176 * sp118)));
                                    M2C_FIELD((arg0->unk8 + var_lo_166), f32 *, 4) = (f32) (sp12C + ((temp_f12_174 * spF8[1]) + (temp_f10_175 * sp10C) + (temp_f8_176 * sp11C)));
                                    M2C_FIELD((arg0->unk8 + var_lo_166), f32 *, 8) = (f32) (sp130 + ((temp_f12_174 * spF8[2]) + (temp_f10_175 * sp110) + (temp_f8_176 * sp120)));
                                    temp_lo_215 = M2C_FIELD(var_a1_161, u16 *, -2) * 0xC;
                                    temp_v0_220 = arg0->unk8 + temp_lo_215;
                                    temp_f8_221 = M2C_FIELD(temp_v0_220, f32 *, 0);
                                    temp_f10_222 = M2C_FIELD(temp_v0_220, f32 *, 4);
                                    temp_f16_223 = M2C_FIELD(temp_v0_220, f32 *, 8);
                                    M2C_FIELD(temp_v0_220, f32 *, 0) = (f32) (sp128 + ((temp_f8_221 * spF8[0]) + (temp_f10_222 * sp108) + (temp_f16_223 * sp118)));
                                    M2C_FIELD((arg0->unk8 + temp_lo_215), f32 *, 4) = (f32) (sp12C + ((temp_f8_221 * spF8[1]) + (temp_f10_222 * sp10C) + (temp_f16_223 * sp11C)));
                                    M2C_FIELD((arg0->unk8 + temp_lo_215), f32 *, 8) = (f32) (sp130 + ((temp_f8_221 * spF8[2]) + (temp_f10_222 * sp110) + (temp_f16_223 * sp120)));
                                    var_lo_166 = M2C_FIELD(var_a1_161, u16 *, 0) * 0xC;
                                } while (var_s1_163 != temp_a2_104);
                            }
                            temp_v0_265 = arg0->unk8 + var_lo_166;
                            temp_f12_266 = M2C_FIELD(temp_v0_265, f32 *, 0);
                            temp_f10_268 = M2C_FIELD(temp_v0_265, f32 *, 4);
                            temp_f8_271 = M2C_FIELD(temp_v0_265, f32 *, 8);
                            M2C_FIELD(temp_v0_265, f32 *, 0) = (f32) (sp128 + ((temp_f12_266 * spF8[0]) + (temp_f10_268 * sp108) + (temp_f8_271 * sp118)));
                            M2C_FIELD((arg0->unk8 + var_lo_166), f32 *, 4) = (f32) (sp12C + ((temp_f12_266 * spF8[1]) + (temp_f10_268 * sp10C) + (temp_f8_271 * sp11C)));
                            M2C_FIELD((arg0->unk8 + var_lo_166), f32 *, 8) = (f32) (sp130 + ((temp_f12_266 * spF8[2]) + (temp_f10_268 * sp110) + (temp_f8_271 * sp120)));
                            temp_lo_310 = M2C_FIELD((var_a1_161 + 4), u16 *, -2) * 0xC;
                            temp_v0_315 = arg0->unk8 + temp_lo_310;
                            temp_f8_316 = M2C_FIELD(temp_v0_315, f32 *, 0);
                            temp_f16_317 = M2C_FIELD(temp_v0_315, f32 *, 8);
                            temp_f10_318 = M2C_FIELD(temp_v0_315, f32 *, 4);
                            M2C_FIELD(temp_v0_315, f32 *, 0) = (f32) (sp128 + ((temp_f8_316 * spF8[0]) + (temp_f10_318 * sp108) + (temp_f16_317 * sp118)));
                            M2C_FIELD((arg0->unk8 + temp_lo_310), f32 *, 4) = (f32) (sp12C + ((temp_f8_316 * spF8[1]) + (temp_f10_318 * sp10C) + (temp_f16_317 * sp11C)));
                            M2C_FIELD((arg0->unk8 + temp_lo_310), f32 *, 8) = (f32) (sp130 + ((temp_f8_316 * spF8[2]) + (temp_f10_318 * sp110) + (temp_f16_317 * sp120)));
                        }
block_16:
                        var_t2_14 = M2C_FIELD(arg1, s32 **, 8);
                    }
                    break;
                case 2:
                    temp_v0_360 = arg0->unk8;
                    temp_lo_361 = M2C_FIELD(var_a1_22, s32 *, 0x14) * 0xC;
                    temp_lo_365 = M2C_FIELD(var_a1_22, s32 *, 0x18) * 0xC;
                    *(temp_v0_360 + temp_lo_361) = *(temp_v0_360 + temp_lo_365);
                    temp_v0_370 = arg0->unk8;
                    M2C_FIELD((temp_v0_370 + temp_lo_361), f32 *, 4) = (f32) M2C_FIELD((temp_v0_370 + temp_lo_365), f32 *, 4);
                    temp_v0_375 = arg0->unk8;
                    M2C_FIELD((temp_v0_375 + temp_lo_361), f32 *, 8) = (f32) M2C_FIELD((temp_v0_375 + temp_lo_365), f32 *, 8);
                    goto block_16;
                }
            }
            var_s5_19 += 1;
            var_s3_21 = var_s5_19 * 0x1C;
            var_a1_22 = var_t2_14 + var_s3_21;
        } while (*var_a1_22 != 0);
    }
}
#endif

extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
} Struct8070A848;

void func_global_asm_8070A848(Struct8070A848 *arg0, Struct8070A848 *arg1) {
    s32 i;
    Struct8070A848 *src = arg1;
    Struct8070A848 *dst = arg0;

    for (i = 0; i < ((D_global_asm_80744490 * D_global_asm_80744494) / 16); i++) {
        dst->unk0 = src->unk0 | 0x10001;
        dst->unk4 = src->unk4 | 0x10001;
        dst->unk8 = src->unk8 | 0x10001;
        dst->unkC = src->unkC | 0x10001;
        dst->unk10 = src->unk10 | 0x10001;
        dst->unk14 = src->unk14 | 0x10001;
        dst->unk18 = src->unk18 | 0x10001;
        dst->unk1C = src->unk1C | 0x10001;
        dst++;
        src++;
    }
}

u8 func_global_asm_8070B7EC(Gfx **arg0, s32 arg1, s32 arg2);
typedef struct Struct80767CE8 {
    Mtx unk0;
    u8 pad40[0xDB0 - 0x40];
    Gfx unkDB0;
    u8 padDB8[0x11B0 - 0xDB8];
} Struct80767CE8;

extern u8 D_global_asm_807444F4;
extern u8 D_global_asm_807444F8;
extern Struct80767CE8 D_global_asm_80767CE8[2];
extern Struct80767CE8 *D_global_asm_8076A048;
extern s32 D_global_asm_8076A088;
extern s32 D_global_asm_8076A08C;
extern u8 D_global_asm_8076A0A4;
extern u8 D_global_asm_8076A0B1;
extern u8 D_global_asm_8076A0B2;
extern f32 D_global_asm_807FD888;
extern Struct807FD9A8 *D_global_asm_807FD9A8;
extern void* D_global_asm_807FD9B0;
extern void* D_global_asm_807FD9B8;
extern u8 D_global_asm_807FD9BD;

void func_global_asm_8070A934(enum map_e arg0, s32 arg1) {
    Gfx* sp34;
    Gfx* sp30;
    u8 temp_t1;
    u8 temp_t5;

    func_global_asm_80610044(D_global_asm_8076A050[D_global_asm_807444FC], D_global_asm_8076A088, 3U, 1U, 0x4D2, 1U);
    D_global_asm_807444FC ^= 1;
    object_timer += 1;
    D_global_asm_8076A048 = &D_global_asm_80767CE8[D_global_asm_807444FC];
    sp30 = &D_global_asm_8076A048->unkDB0;
    switch (D_global_asm_807FD9BC) {                /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        break;
    case 0:                                         /* switch 1 */
        D_global_asm_807FD9BC = 1;
        func_global_asm_8070AF24();
        break;
    }
    if ((D_global_asm_8076A0B1 & 1) && (D_global_asm_807FD888 == 31.0f)) {
        sp34 = D_global_asm_8076A050[D_global_asm_807444FC];
        if (D_global_asm_8076A0B2 == 1) {
            is_cutscene_active = D_global_asm_807444F4;
        }
    } else {
        func_global_asm_8070AC74(&D_global_asm_8076A048->unk0, &sp34);
        if (func_global_asm_8070B7EC(&sp34, D_global_asm_807FD9B8, D_global_asm_807FD9B0) != 0) {
            switch (D_global_asm_807444F8) {        /* switch 2; irregular */
            case 1:                                 /* switch 2 */
                osViBlack(1U);
                func_global_asm_805FF378(arg0, arg1);
                D_global_asm_807FD888 = 31.0f;
                D_global_asm_807444F8 = 2;
                break;
            case 2:                                 /* switch 2 */
                func_global_asm_8061134C(D_global_asm_807FD9B0);
                func_global_asm_8061134C(D_global_asm_807FD9A8->unk8);
                func_global_asm_8061134C(D_global_asm_807FD9B4);
                func_global_asm_8061134C(D_global_asm_807FD9A8->unk10);
                func_global_asm_8061134C(D_global_asm_807FD9A8->unk14);
                func_global_asm_8066B434(D_global_asm_807FD9B8, 0x24B, 0x4A);
                is_cutscene_active = D_global_asm_807444F4;
                if ((is_cutscene_active == 1) && (D_global_asm_807FBB64 & 1)) {
                    func_global_asm_8061CBCC();
                }
                D_global_asm_807444F8 = 3;
                D_global_asm_807FD888 = 0.0f;
                break;
            }
        }
    }
    if (D_global_asm_807FD9BD != 0) {
        D_global_asm_807FD9BD--;
        if (!D_global_asm_807FD9BD) {
            D_global_asm_8076A0B1 |= 2;
        }
    }
    if ((D_global_asm_8076A0A4 != 0) && (is_cutscene_active != 6)) {
        func_global_asm_805FE71C(sp34, D_global_asm_807444FC, &D_global_asm_8076A088, 0U);
        func_global_asm_805FE7B4(sp30, (Gfx* ) D_global_asm_8076A048, &D_global_asm_8076A08C, 1U);
        return;
    }
    func_global_asm_805FE71C(sp34, D_global_asm_807444FC, &D_global_asm_8076A088, 1U);
}

Gfx *func_global_asm_805FE398(Gfx *);
extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;
extern void *D_global_asm_8076A080;
extern u16 D_global_asm_8076A09C;

void func_global_asm_8070AC74(Mtx *arg0, Gfx **dlp) {
    Gfx *dl;
    dl = D_global_asm_8076A050[D_global_asm_807444FC];
    gSPSegment(dl++, 0x00, 0x00000000);
    gSPSegment(dl++, 0x02, osVirtualToPhysical(arg0));
    gSPSegment(dl++, 0x01, osVirtualToPhysical(D_global_asm_8076A080));
    gSPDisplayList(dl++, &D_1000090);
    dl = func_global_asm_805FCFD8(dl);
    dl = func_global_asm_805FE398(dl);
    gDPPipeSync(dl++);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    guTranslate(&arg0[6], 0.0f, 0.0f, 0.0f);
    guLookAt(&arg0[8], 0.0f, 0.0f, 200.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    guPerspective(arg0, &D_global_asm_8076A09C, 61.9f, 1.3333334f, 10.0f, 1000.0f, 1.0f);
    gDPPipeSync(dl++);
    dl = func_global_asm_805FE4D4(dl);
    gDPSetColorDither(dl++, G_CD_MAGICSQ);
    gDPSetAlphaDither(dl++, G_AD_PATTERN);
    gDPSetScissor(dl++, G_SC_NON_INTERLACE, 10, 10, 309, 229);
    gDPSetFillColor(dl++, 0xFFC1FFC1);
    gDPSetRenderMode(dl++, G_RM_NOOP, G_RM_NOOP2);
    gSPClearGeometryMode(dl++, G_ZBUFFER);
    gDPFillRectangle(dl++, 0, 0, D_global_asm_80744490 - 1, D_global_asm_80744494 - 1);
    gSPPerspNormalize(dl++, D_global_asm_8076A09C);
    gSPClipRatio(dl++, FRUSTRATIO_2);
    *dlp = dl;
}

extern s32 D_global_asm_80744470[];
extern s16 D_global_asm_80744494;
extern void *D_global_asm_807FD9A4;

extern void *D_global_asm_807FD9AC;
extern void *D_global_asm_807FD9B0;
extern void *D_global_asm_807FD9B8;

void func_global_asm_8070AF24(void) {
    switch (D_global_asm_807444F8) {
        case 1:
            D_global_asm_80755068 = 0;
            D_global_asm_8075506C = 0;
            break;
        case 2:
            D_global_asm_80755068 = 0x78;
            break;
    }
    D_global_asm_807FD9B8 = getPointerTableFile(TABLE_19_UNKNOWN, 1, 1, 1);
    D_global_asm_807FD9B0 = malloc(D_global_asm_80744490 * D_global_asm_80744494 * 2);
    func_global_asm_8070A848(D_global_asm_807FD9B0, D_global_asm_80744470[D_global_asm_807444FC]);
    func_global_asm_80709890(D_global_asm_807FD9B8, &D_global_asm_807FD9A8, &D_global_asm_807FD9AC, 0);
    func_global_asm_80709ACC(D_global_asm_807FD9A8);
    D_global_asm_807FD9A4 = D_global_asm_807FD9A8->unk8;
    D_global_asm_807FD9A8->unk8 = malloc(D_global_asm_807FD9A8->unk0 * 0xC);
    func_global_asm_807095E4(D_global_asm_807FD9A8->unk24, D_global_asm_807FD9A8->unk28);
}

typedef struct Struct80755074 {
    u16 unk0[0x18];
} Struct80755074;

extern s32 D_global_asm_80755068;
void func_global_asm_8070B05C(u16 *arg0);

void func_global_asm_8070B05C(u16 *arg0) {
    u16 sp20[4 * 6] = { 
        0xFFFF, 0xFFFE,
        0xFFFF, 0xFFFF,
        0xFFFE, 0xFFFF,
        0xFFFF, 0xFFFF,
        0xFFFF, 0xFFFE,
        0xFFFE, 0xFFFE,
        0xFFFF, 0xFFFE,
        0xFFFF, 0xFFFF,
        0xFFFE, 0xFFFF,
        0xFFFE, 0xFFFE,
        0xFFFE, 0xFFFF,
        0xFFFF, 0xFFFF, 
    };
    s32 temp_lo;
    s32 i;
    u16* var_v0;
    s32 j;
    s32 var_v1;

    var_v0 = &arg0[0x9D];
    var_v1 = D_global_asm_80755068 - 5;
    temp_lo = (s32) (var_v1 * 240) / 80;
    for (i = 0; i < temp_lo; i++) {
        var_v0[0] = var_v0[0] & sp20[((i & 3) * 6) + 0];
        var_v0[1] = var_v0[1] & sp20[((i & 3) * 6) + 1];
        var_v0[2] = var_v0[2] & sp20[((i & 3) * 6) + 2];
        var_v0[3] = var_v0[3] & sp20[((i & 3) * 6) + 3];
        var_v0[4] = var_v0[4] & sp20[((i & 3) * 6) + 4];
        var_v0[5] = var_v0[5] & sp20[((i & 3) * 6) + 5];
        var_v0 += 320;
    }

    for (i = temp_lo; i < 240; i++) {
        var_v0[0] |= 1;
        var_v0[1] |= 1;
        var_v0[2] |= 1;
        var_v0[3] |= 1;
        var_v0[4] |= 1;
        var_v0[5] |= 1;
        var_v0 += 320;
    }
}

void setIntroStoryPlaying(u8 arg0) {
    D_global_asm_80755070 = arg0;
}

u8 isIntroStoryPlaying(void) {
    return D_global_asm_80755070;
}

extern s8 D_global_asm_8074583C;
extern u8 D_global_asm_8076A0B1;
extern s32 D_global_asm_807550A4;

void func_global_asm_8070B324(f32 arg0, s32 arg1, s32 *arg2) {
    static s32 D_global_asm_807550A4 = 1;
    s32 sp34;
    s32 i;
    u16 temp_s0;
    u16 temp_t7;

    temp_t7 = 25000.0f * arg0;
    temp_s0 = (temp_t7 * D_global_asm_8074583C) / 40.0;

    sp34 = osGetThreadPri(0);
    osSetThreadPri(0, 0x1A);

    func_global_asm_80737B58(0, temp_s0);

    if (arg1) {
        D_global_asm_807550A4 = 1;
        func_global_asm_80737B58(2, temp_s0);
        if ((D_global_asm_80755070 == 0) && ((D_global_asm_8076A0B1 & 1) || !(D_global_asm_8076A0B1 & 0x40))) {
            func_global_asm_8060A4D0(0, arg0);
        }
    } else {
        func_global_asm_80737B58(3, (temp_t7 * D_global_asm_8074583C) / 40.0);
        if (D_global_asm_807550A4) {
            D_global_asm_807550A4 = 0;
            func_global_asm_80737B58(2, (D_global_asm_8074583C * 25000) / 40.0);
            func_global_asm_80737B58(1, (D_global_asm_8074583C * 25000) / 40.0);
        }
    }

    for (i = 0; arg2 && arg2[i]; i++) {
        func_global_asm_8060A4D0(arg2[i], arg0);
    }

    osSetThreadPri(0, sp34);
}

typedef struct {
    s32 unk0;
    s32 unk4;
} UnkStruct;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} ItemStruct;

typedef struct {
    s32 unk0;
    s32 unk4;
    ItemStruct* unk8;
    s32 unkC;
} UnkStruct4;

extern void func_global_asm_8070A220(Struct807FD9A8*, void*, s32);     /* extern */
extern void func_global_asm_8070B324(f32, s32, s32*);            /* extern */
extern void func_global_asm_80737924(s32);            /* extern */
extern s32 D_global_asm_807FD9A0;
extern UnkStruct* D_global_asm_807FD9C0;

typedef struct Struct807550A8 {
    s32 unk0[4];
} Struct807550A8;
Struct807550A8 D_global_asm_807550A8 = {
    1, 2, 3, 0
};

u8 func_global_asm_8070B7EC(Gfx **arg0, s32 arg1, s32 arg2) {
    Gfx* spF4;
    Gfx* spF0;
    Gfx* spEC;
    Mtx* spE8;
    f32 temp_f12;
    f32 var_f0;
    s8 spDF;
    s32 var_a1;
    s32 spD4;
    Struct807550A8 spC4;

    spEC = *arg0;
    spDF = D_global_asm_807444F8 == 1 ? 3 : -4;
    spC4 = D_global_asm_807550A8;
    spF4 = malloc(sizeof(Gfx) * 0x900);
    func_global_asm_8061134C(spF4);
    spF0 = spF4;
    if (D_global_asm_807FD9C8 != 0) {
        if (D_global_asm_807444F8 == 1) {
            D_global_asm_807FD9C4 = (0.9 / (((D_global_asm_80755068 - 20.0) * 0.001 * (D_global_asm_80755068 - 20.0)) + 1.0)) + 0.6;
            if (D_global_asm_80755068 < 0x3C) {
                spD4 = 0x7FFF;
            } else {
                spD4 = 0x7FFF - ((s32) ((D_global_asm_80755068 * 0x7FFF) + 0xFFE2003C) / 60);
            }
        } else {
            temp_f12 = 0x78 - D_global_asm_80755068;
            D_global_asm_807FD9C4 = ((1.5 / (((temp_f12 - 40.0f) * 0.001 * (temp_f12 - 40.0f)) + 1.0)) + (0.0002 * (temp_f12 - 30.0f) * (temp_f12 - 30.0f))) - 0.2;
            if (temp_f12 < 110.0f) {
                spD4 = 0x7FFF;
            } else {
                spD4 = (s32) (32767.0f - (((temp_f12 - 110.0f) * 32767.0f) / 10.0f));
            }
        }
        // hacky cast of D_global_asm_807FD9C4
        func_global_asm_80737AC4(D_global_asm_807FD9C8, 0x10, *((s32*)&D_global_asm_807FD9C4));
        func_global_asm_80737AC4(D_global_asm_807FD9C8, 8, spD4);
    }

    var_f0 = D_global_asm_80755068 / 120.0;
    func_global_asm_8070B324(1.0f - var_f0, D_global_asm_807444F8 == 1, &spC4);
    gDPSetCycleType(spF4++, G_CYC_1CYCLE);
    gSPGeometryMode(spF4++, -1, 0);
    gSPGeometryMode(spF4++, 0, 0x200005);
    gDPSetRenderMode(spF4++, 0x553078, 0);
    gDPSetCombine(spF4++, 0xFFFFFF, 0xFFFCF279);
    gSPTexture(spF4++, 0x8000, 0x8000, 0, 0, 1);
    gDPSetTexturePersp(spF4++, G_TP_PERSP);
    gSPDisplayList(spF4++, &D_1000020);
    gDPPipeSync(spF4++);
    for (var_a1 = 0; var_a1 < D_global_asm_807FD9A8->unk0; var_a1++) {
        (((UnkStruct4*)D_global_asm_807FD9A8)->unk8 + var_a1)->unk0 = (((ItemStruct*)D_global_asm_807FD9A4) + var_a1)->unk0;
        (((UnkStruct4*)D_global_asm_807FD9A8)->unk8 + var_a1)->unk4 = (((ItemStruct*)D_global_asm_807FD9A4) + var_a1)->unk4;
        (((UnkStruct4*)D_global_asm_807FD9A8)->unk8 + var_a1)->unk8 = (((ItemStruct*)D_global_asm_807FD9A4) + var_a1)->unk8;
    }
    func_global_asm_8070A220(D_global_asm_807FD9A8, D_global_asm_807FD9AC, D_global_asm_80755068);
    if (spDF < 0) {
        D_global_asm_807FD9A0 = ((D_global_asm_80755068 * 0xF0) - 0x960) / 80;
    } else {
        D_global_asm_807FD9A0 = ((D_global_asm_80755068 * 0xF0) - 0x4B0) / 80;
    }
    if ((D_global_asm_80755068 >= 5) && (D_global_asm_80755068 < 0x56)) {
        func_global_asm_8070B05C(arg2);
    }
    if ((D_global_asm_80755068 >= 0x6D) && ((f64) D_global_asm_80755068 <= 120.0)) {
        D_global_asm_8075506C = 0xDC - (D_global_asm_80755068 * 2);
    }
    gSPMatrix(spF4++, &D_2000000, 6);
    gSPMatrix(spF4++, &D_2000200, 4);
    gSPPerspNormalize(spF4++, D_global_asm_8076A09C);
    spE8 = malloc(sizeof(Mtx));
    func_global_asm_8061134C(spE8);
    guTranslate(spE8, 0.0f, D_global_asm_8075506C, 0.0f);
    gSPMatrix(spF4++, spE8, 2);

    gDPSetColorDither(spF4++, G_CD_DISABLE);
    gDPSetAlphaDither(spF4++, G_AD_DISABLE);
    func_global_asm_80709BC4(&spF4, D_global_asm_807FD9A8, arg2);
    D_global_asm_80755068 += spDF;
    D_global_asm_807FD9C0 = getPointerTableFile(TABLE_14_TEXTURES_HUD, 0x6A - MIN(MAX((s16)(D_global_asm_807FD9A0 / 26), 0), 9), 1U, 1U);
    func_global_asm_8066B434(D_global_asm_807FD9C0, 0x381, 0x4A);
    gDPPipeSync(spF4++);
    gDPSetCycleType(spF4++, G_CYC_1CYCLE);
    gDPSetTexturePersp(spF4++, G_TP_NONE);
    gDPSetCombine(spF4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetRenderMode(spF4++, 0x5041C8, 0);
    gDPPipeSync(spF4++);
    gDPLoadTextureBlock(
        spF4++,
        /*timg*/D_global_asm_807FD9C0,
        /*fmt*/0,
        /*siz*/G_IM_SIZ_16b,
        /*width*/16,
        /*height*/32,
		/*pal*/0,
        /*cms*/0,
        /*cmt*/0,
        /*masks*/0,
        /*maskt*/0,
        /*shifts*/0,
        /*shiftt*/0
    );

    gSPScisTextureRectangle(
        spF4++,
        /*xl*/0x260,
        /*yl*/D_global_asm_807FD9A0 << 2,
        /*xh*/0x2A0,
        /*yh*/(D_global_asm_807FD9A0 + 0x1F) << 2,
        /*tile*/0,
        /*s*/0,
        /*t*/0,
        /*dsdx*/0x400,
        /*dtdy*/0x400
    );

    gSPEndDisplayList(spF4++);
    gSPDisplayList((spEC)++, spF0);
    *arg0 = spEC;
    if (D_global_asm_80755068 < 0 || D_global_asm_80755068 > 120.0) {
        func_global_asm_80737924(D_global_asm_807FD9C8);
    }
    return D_global_asm_80755068 < 0 || D_global_asm_80755068 > 120.0;
}