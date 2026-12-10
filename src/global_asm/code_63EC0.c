#include "common.h"

extern u8 D_global_asm_807F93C4;
extern f32 D_global_asm_807F93C8[2]; // x, y (TODO: probably z too)
extern f32 D_global_asm_807F93D0; // z
extern f32 D_global_asm_807F93D4;
extern f32 D_global_asm_807F93D8;
extern f32 D_global_asm_807F93DC;
extern f32 D_global_asm_807F93E0;
extern f32 D_global_asm_807F93E4;
extern f32 D_global_asm_807F93E8;

typedef struct global_asm_struct_18 {
    void (*unk0)(u8);
    Gfx *(*unk4)(Gfx *, GlobalASMStruct58 *, u8);
    void (*unk8)(GlobalASMStruct58 *);
    void* unkC[2];
    u8 unk14[4];
} GlobalASMStruct18;

// TODO: Could this just be an array of void*?
// The offsets overlap in weird ways
extern GlobalASMStruct18 D_global_asm_80748A90[];

typedef struct UnkMapGeom {
    s32 unk0;
    GlobalASMStruct58_unk0 unk4;
} UnkMapGeom;

void func_global_asm_8065F1C0(MapGeometryHeader* arg0) {
    GlobalASMStruct58** var_fp;
    GlobalASMStruct58* temp_v0_2;
    GlobalASMStruct58_unk0* var_v1;
    s32 pad[2];
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_s4;
    u8 temp_v0;
    u8 temp_a0;
    s32 i;

    for (i = 0; i < 9; i++) {
        D_global_asm_80748A90[i].unk14[0] = 0;
    }

    D_global_asm_807F93C0 = 0;
    var_fp = &D_global_asm_807F93C0;
    temp_v0 = ((UnkMapGeom*)(arg0->unk4C + ((u8*)arg0)))->unk0;
    D_global_asm_807F93C4 = 0;
    if (temp_v0) {
        if (1) {}
        var_v1 = &((UnkMapGeom*)((arg0->unk4C + (u8*)arg0)))->unk4;
        for (i = 0; i < temp_v0; i++) {
            temp_v0_2 = malloc(sizeof(GlobalASMStruct58));
            *var_fp = temp_v0_2;
            temp_v0_2->unk0 = &var_v1[i];
            temp_v0_2->unk2C = var_v1[i].unk44;
            temp_v0_2->unk4 = 0.0f;
            temp_v0_2->unkC = 0.0f;
            temp_v0_2->unk8 = 0.0f;
            temp_v0_2->unk30 = 0;
            temp_v0_2->unk34 = 0.0f;
            temp_v0_2->unk38 = 0.0f;
            temp_v0_2->unk3C = 0.0f;
            temp_v0_2->unk4A = 0;
            temp_v0_2->unk4B = 0;
            temp_v0_2->unk10 = var_v1[i].unkC;
            temp_v0_2->unk14 = var_v1[i].unk10;
            temp_v0_2->unk18 = 0.0f;
            temp_v0_2->unk4D = 0;
            var_fp = &temp_v0_2->next;
            if (((current_map == MAP_FUNGI_DOGADON) || (current_map == MAP_AZTEC_DOGADON)) && (i == 0)) {
                temp_v0_2->unk4D = 1;
            }
            temp_s3 = ((var_v1[i].unk4A - var_v1[i].unk46) / var_v1[i].unk44) + 1;
            temp_s4 = ((var_v1[i].unk4C - var_v1[i].unk48) / var_v1[i].unk44) + 1;
            temp_v0_2->unk48 = (temp_s3 + 1) * (temp_s4 + 1);
            temp_v0_2->unk1C[0] = malloc(temp_v0_2->unk48 * 0x10);
            func_global_asm_80660D38(temp_v0_2->unk1C[0], temp_v0_2);
            func_global_asm_80660520(temp_v0_2->unk1C[0], temp_v0_2);
            temp_v0_2->unk1C[1] = malloc(temp_v0_2->unk48 * 0x10);
            func_global_asm_80660D38(temp_v0_2->unk1C[1], temp_v0_2);
            func_global_asm_80660520(temp_v0_2->unk1C[1], temp_v0_2);
            temp_s1 = ((temp_s3 * temp_s4) + ((((temp_s3 / 16) + 1) * temp_s4) * 2)) + 0xC8;
            temp_v0_2->unk24[0] = malloc(temp_s1 * sizeof(Gfx));
            temp_v0_2->unk24[1] = malloc(temp_s1 * sizeof(Gfx));
            temp_a0 = var_v1[i].unk66;
            if (D_global_asm_80748A90[temp_a0].unk14[0] == 0) {
                D_global_asm_80748A90[temp_a0].unk0(temp_a0);
                D_global_asm_80748A90[temp_a0].unk14[0] = 1;
            }
            temp_v0_2->next = 0;
        }
    }
}

void func_global_asm_8065F49C(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        phi_v0->unk10 = arg1;
        phi_v0->unk14 = arg2;
        phi_v0->unk18 = arg3;
    }
}

void func_global_asm_8065F4F4(GlobalASMStruct58 *arg0) {
    if (arg0->unk0->unkC < arg0->unk10) {
        arg0->unk0->unkC += arg0->unk18;
        if (arg0->unk10 < arg0->unk0->unkC) {
            arg0->unk0->unkC = arg0->unk10;
        }
    } else {
        arg0->unk0->unkC -= arg0->unk18;
        if (arg0->unk0->unkC < arg0->unk10) {
            arg0->unk0->unkC = arg0->unk10;
        }
    }
    if (arg0->unk0->unk10 < arg0->unk14) {
        arg0->unk0->unk10 += arg0->unk18;
        if (arg0->unk14 < arg0->unk0->unk10) {
            arg0->unk0->unk10 = arg0->unk14;
        }
    } else {
        arg0->unk0->unk10 -= arg0->unk18;
        if (arg0->unk0->unk10 < arg0->unk14) {
            arg0->unk0->unk10 = arg0->unk14;
        }
    }
}

u8 func_global_asm_8065F5F0(GlobalASMStruct58 *arg0) {
    return D_global_asm_80748A90[arg0->unk0->unk66].unk14[1];
}

void func_global_asm_8065F614(void) {
    GlobalASMStruct58 *phi_s0 = D_global_asm_807F93C0;

    while (phi_s0) {
        phi_s0->unk4C = 0;
        func_global_asm_8065F4F4(phi_s0);
        phi_s0 = phi_s0->next;
    }
    if (!(global_properties_bitfield & 2)) {
        func_global_asm_806615BC();
    }
}

#if 1 // NMDRAFT func_global_asm_8065F678
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/func_global_asm_8065F678.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_8062DBDC(s16, s16, s16, s16, s32, s32, f32, f32, f32, f32, u8 *); /* extern */
M2C_UNK func_global_asm_8062FF10(f32 (*)[4], f32 (*)[4]); /* extern */
M2C_UNK func_global_asm_80660520(s32, GlobalASMStruct58 *); /* extern */
M2C_UNK func_global_asm_80660D38(s32, GlobalASMStruct58 *); /* extern */
extern f32 D_global_asm_807F5FAC;

void func_global_asm_8065F678(f32 arg0, f32 arg1, f32 arg2, u8 arg3) {
    u8 sp120;
    GlobalASMStruct58 *var_s0_5;
    GlobalASMStruct58_unk0 *temp_v0_125;
    GlobalASMStruct58_unk0 *temp_v0_45;
    f32 temp_f20_55;
    f32 temp_f22_53;
    s32 temp_s6_14;
    s32 var_s5_27;
    u8 *var_s1_63;

    var_s0_5 = D_global_asm_807F93C0;
    temp_s6_14 = arg3 & 0xFF;
    var_s5_27 = 0;
    if (var_s0_5 != NULL) {
        do {
            if ((func_global_asm_8065FB04((GlobalASMStruct81 *) var_s0_5->unk0) != 0) && !(var_s0_5->unk4C & 1)) {
                temp_v0_45 = var_s0_5->unk0;
                temp_f22_53 = temp_v0_45->unk10 + temp_v0_45->unkC;
                temp_f20_55 = (f32) temp_v0_45->unk4E + var_s0_5->unk4;
                if (temp_v0_45->unk67 == 1) {
                    var_s1_63 = chunk_array_pointer[temp_v0_45->unk50[0]].pad2;
                } else {
                    var_s1_63 = &sp120;
                    if (var_s5_27 == 0) {
                        var_s5_27 = 1;
                        guMtxL2F((f32 (*)[4]) &spD8[0], &character_change_array[temp_s6_14].unk8[D_global_asm_807444FC]);
                        func_global_asm_8062FF10((f32 (*)[4]) &sp98[0], (f32 (*)[4]) &spD8[0]);
                    }
                    func_global_asm_8065F964(var_s0_5, arg0, arg1, arg2, (u8) temp_s6_14, (f32 (*)[4]) &sp98[0], (s32) &sp120);
                }
                if ((func_global_asm_8062DBDC(var_s0_5->unk0->unk46, (s16) (s32) (temp_f20_55 - temp_f22_53), var_s0_5->unk0->unk48, var_s0_5->unk0->unk4A, (s32) (temp_f20_55 + temp_f22_53), (s32) var_s0_5->unk0->unk4C, arg0, arg1, arg2, D_global_asm_807F5FAC, var_s1_63) != 0) || (var_s0_5->unk4D != 0)) {
                    temp_v0_125 = var_s0_5->unk0;
                    if (((f64) temp_v0_125->unk24 != 0.0) || ((f64) temp_v0_125->unk28 != 0.0)) {
                        func_global_asm_80660D38(var_s0_5->unk1C[D_global_asm_807444FC], var_s0_5);
                    }
                    if (((f64) var_s0_5->unk0->unkC != 0.0) || ((f64) var_s0_5->unk0->unk10 != 0.0)) {
                        func_global_asm_80660520(var_s0_5->unk1C[D_global_asm_807444FC], var_s0_5);
                    }
                    func_global_asm_80660830((Struct80660830_arg0 *) var_s0_5->unk1C[D_global_asm_807444FC], var_s0_5);
                    var_s0_5->unk4C |= 1;
                }
            }
            var_s0_5 = var_s0_5->next;
        } while (var_s0_5 != NULL);
    }
}
#endif


void func_global_asm_806545D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5, f32 arg6, u8 arg7, f32 (*arg8)[4], s32 arg9, f32 *argA);

void func_global_asm_8065F964(GlobalASMStruct58 *arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4, f32 arg5[4][4], s32 arg6) {
    s32 i;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 spB4;
    s32 spB0;
    s32 spAC;
    s32 spA8;
    s32 var_s5;
    s16 idx;
    f32 sp70[3][4];
    GlobalASMStruct58_unk0 *temp;

    temp = arg0->unk0;
    var_s2 = 0;
    var_s3 = 0;
    var_s4 = 0;
    var_s5 = 0;
    for (i = 0; i < temp->unk67; i++) {
        idx = temp->unk50[i];
        if (chunk_array_pointer[idx].loaded == TRUE) {
            func_global_asm_80657E24(var_s2, var_s3, var_s4, var_s5, chunk_array_pointer[idx].deload1, chunk_array_pointer[idx].deload2, chunk_array_pointer[idx].deload3, chunk_array_pointer[idx].deload4, &spB4, &spB0, &spAC, &spA8);
            var_s2 = spB4;
            var_s3 = spB0;
            var_s4 = spAC;
            var_s5 = spA8;
        }
    }
    func_global_asm_806545D4(var_s2, var_s3, var_s4, var_s5, arg1, arg2, arg3, arg4, arg5, arg6, (f32 *)sp70);
    arg0->unk40 = var_s2;
    arg0->unk42 = var_s3;
    arg0->unk44 = var_s4;
    arg0->unk46 = var_s5;
}

typedef struct {
    s32 unk0[4];
    s32 unk10[4];
    s32 unk20[4];
    s32 unk30[4];
    s32 unk40[4];
    s16 unk50[8]; // Used, not sure if count is correct
    s32 unk60;
    s16 unk64;
    s8 unk66;
    u8 unk67; // Used
} GlobalASMStruct81;

s32 func_global_asm_8065FB04(GlobalASMStruct81 *arg0) {
    s32 i;

    for (i = 0; i < arg0->unk67; i++) {
        if (chunk_array_pointer[arg0->unk50[i]].loaded == 1) {
            return TRUE;
        }
    }
    return FALSE;
}

void func_global_asm_8065C990(s32 arg0, s32 arg1, s32 arg2, void *arg3, s32 arg26, s32 arg27);
extern f32 *D_global_asm_8076A0B4;
extern s32 D_global_asm_807F78C0;
extern f32 D_807F7EEC[];

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct8065FB64;

extern f32 *D_global_asm_8076A0B8;
extern f32 *D_global_asm_8076A0BC;
extern f32 D_global_asm_807F7EEC;
extern f32 D_global_asm_807F7EF0;
extern f32 D_global_asm_807F7EF4;

void func_global_asm_8065FB64(f32 arg0, f32 arg1, f32 arg2) {
    GlobalASMStruct58 *current;
    f32 temp_f0;
    u8 sp8F;
    f32 temp_f2;
    s16 temp_s1;
    Struct8065FB64 *temp_a0;
    s32 temp_v0_3;

    for (current = D_global_asm_807F93C0; current != NULL; current = current->next) {
        if ((current->unk4C & 1) && (!(current->unk4C & 2))) {
            temp_s1 = current->unk0->unk50[0];
            if (current->unk0->unk68 != 0) {
                temp_f0 = current->unk0->unk4E + current->unk4;
                temp_f2 = current->unk0->unk10 + current->unk0->unkC;
                temp_v0_3 = func_global_asm_8065BAA0(arg0, arg1, arg2, current->unk0->unk46, temp_f0 - temp_f2,
                                                     current->unk0->unk48, current->unk0->unk4A, temp_f0 + temp_f2,
                                                     current->unk0->unk4C, temp_s1, &sp8F);
                D_global_asm_807F7EEC = D_global_asm_8076A0B4[temp_s1];
                D_global_asm_807F7EF0 = D_global_asm_8076A0B8[temp_s1];
                D_global_asm_807F7EF4 = D_global_asm_8076A0BC[temp_s1];
                if (global_properties_bitfield & 0x10) {
                    temp_a0 = current->unk1C[D_global_asm_807444FC];
                    func_global_asm_8065C990(temp_a0, &temp_a0[current->unk48], 1, &D_global_asm_807F78C0, temp_v0_3, chunk_array_pointer[temp_s1].unk3 == 1);
                }
                current->unk4C |= 2;
            }
        }
    }
}

Gfx *func_global_asm_8065FEB8(Gfx *, GlobalASMStruct58*); /* extern */
void func_global_asm_80660070(Gfx *, s32, GlobalASMStruct58*); /* extern */

Gfx* func_global_asm_8065FD88(Gfx* dl, u8 arg1, u8 arg2) {
    GlobalASMStruct58* var_s0;
    void* temp_v0;

    var_s0 = D_global_asm_807F93C0;
    while (var_s0) {
        if ((var_s0->unk4C & 1) && (arg2 == D_global_asm_80748A90[var_s0->unk0->unk66].unk14[2])) {
            dl = func_global_asm_8065FEB8(dl, var_s0);
            gSPDisplayList(dl++, osVirtualToPhysical(var_s0->unk24[D_global_asm_807444FC]));
            if (!(var_s0->unk4C & 4)) {
                func_global_asm_80660070(var_s0->unk24[D_global_asm_807444FC], var_s0->unk1C[D_global_asm_807444FC], var_s0);
                var_s0->unk4C |= 4;
            }
        }
        var_s0 = var_s0->next;
    }
    return dl;
}

typedef struct {
    u8 unk0[0x50 - 0x0];
    s16 unk50; // Used
    s16 unk52;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    u8 unk64;
    u8 unk65;
    u8 unk66;
    u8 unk67; // Used
} Struct8065FEB8_arg1_unk0;

typedef struct {
    Struct8065FEB8_arg1_unk0 *unk0; // Used
    u8 unk4[0x40 - 0x4];
    s16 unk40; // Used
    s16 unk42; // Used
    s16 unk44; // Used
    s16 unk46; // Used
} Struct8065FEB8_arg1;

Gfx *func_global_asm_8065FEB8(Gfx *dl, GlobalASMStruct58 *arg1) {
    s16 chunkIndex;
    Struct8065FEB8_arg1_unk0 *temp_v1;

    gDPPipeSync(dl++);
    temp_v1 = arg1->unk0;
    if (temp_v1->unk67 == 1) {
        chunkIndex = temp_v1->unk50;
        gDPSetScissor(
            dl++,
            G_SC_NON_INTERLACE,
            chunk_array_pointer[chunkIndex].deload1,
            chunk_array_pointer[chunkIndex].deload2,
            chunk_array_pointer[chunkIndex].deload3,
            chunk_array_pointer[chunkIndex].deload4
        );
    } else {
        gDPSetScissor(
            dl++,
            G_SC_NON_INTERLACE,
            arg1->unk40,
            arg1->unk42,
            arg1->unk44,
            arg1->unk46
        );
    }
    return dl;
}

// Displaylist stuff
#if 1 // NMDRAFT func_global_asm_80660070
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/func_global_asm_80660070.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_80748A94;
extern s32 D_global_asm_807F93EC;

void func_global_asm_80660070(Gfx *arg0, s32 arg1, GlobalASMStruct58 *arg2) {
    s32 sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp7C;
    u8 sp6B;
    s32 sp40;
    GlobalASMStruct58_unk0 *temp_v1_29;
    s16 temp_a0_30;
    s32 temp_a0_195;
    s32 temp_a0_219;
    s32 temp_a0_243;
    s32 temp_a1_201;
    s32 temp_a1_225;
    s32 temp_a1_249;
    s32 temp_a1_56;
    s32 temp_a3_136;
    s32 temp_a3_170;
    s32 temp_a3_190;
    s32 temp_a3_214;
    s32 temp_a3_238;
    s32 temp_s7_94;
    s32 temp_t0_141;
    s32 temp_t0_175;
    s32 temp_t0_196;
    s32 temp_t0_220;
    s32 temp_t0_244;
    s32 temp_t2_124;
    s32 temp_t6_128;
    s32 temp_v0_187;
    s32 temp_v0_211;
    s32 temp_v0_235;
    s32 temp_v0_79;
    s32 temp_v1_188;
    s32 temp_v1_212;
    s32 temp_v1_236;
    s32 var_a0_133;
    s32 var_a0_167;
    s32 var_a1_134;
    s32 var_a1_168;
    s32 var_ra_40;
    s32 var_s1_83;
    s32 var_s4_81;
    s32 var_s5_85;
    s32 var_t3_59;
    s32 var_t4_35;
    s32 var_t5_60;
    s32 var_v0_131;
    s32 var_v0_165;
    s32 var_v1_132;
    s32 var_v1_166;
    u8 temp_a2_20;
    void *temp_fp_113;
    void *temp_s0_104;
    void *temp_s0_200;
    void *temp_s0_224;
    void *temp_s0_248;
    void *temp_s0_290;
    void *var_s0_31;

    D_global_asm_807F93EC = 0;
    temp_a2_20 = arg2->unk0->unk66;
    temp_v1_29 = arg2->unk0;
    temp_a0_30 = arg2->unk2C;
    var_s0_31 = *(&D_global_asm_80748A94 + (temp_a2_20 * 0x18))(arg2, temp_a2_20);
    var_t4_35 = 0;
    var_ra_40 = ((s32) (temp_v1_29->unk4A - temp_v1_29->unk46) / temp_a0_30) + 1;
    temp_a1_56 = var_ra_40 + 1;
    var_t3_59 = temp_a1_56;
    var_t5_60 = 0;
    sp6B = 0;
    sp40 = temp_a1_56 * (((s32) (temp_v1_29->unk4C - temp_v1_29->unk48) / temp_a0_30) + 1 + 1);
    do {
        temp_v0_79 = (var_ra_40 - var_t5_60) + 1;
        var_s4_81 = 0;
        var_s1_83 = 0;
        if (temp_v0_79 >= 0x11) {
            var_s5_85 = 0x10;
        } else {
            var_s5_85 = temp_v0_79;
        }
        temp_s7_94 = ((var_s5_85 & 0xFF) << 0xC) | 0x01000000;
        M2C_FIELD(var_s0_31, s32 *, 0) = (s32) (temp_s7_94 | ((var_s5_85 & 0x7F) * 2));
        sp84 = var_ra_40;
        sp7C = var_t5_60;
        sp8C = var_t4_35;
        sp88 = var_t3_59;
        temp_s0_104 = var_s0_31 + 8;
        M2C_FIELD(var_s0_31, u32 *, 4) = osVirtualToPhysical((var_t4_35 * 0x10) + arg1);
        temp_fp_113 = temp_s0_104;
        M2C_FIELD(var_s0_31, s32 *, 8) = (s32) (temp_s7_94 | (((var_s5_85 + 0x10) & 0x7F) * 2));
        var_s0_31 = temp_s0_104 + 8;
        temp_t2_124 = var_s5_85 - 1;
        M2C_FIELD(temp_fp_113, u32 *, 4) = osVirtualToPhysical((var_t3_59 * 0x10) + arg1);
        if (temp_t2_124 > 0) {
            temp_t6_128 = (var_s5_85 - 1) & 3;
            if (temp_t6_128 != 0) {
                var_v0_131 = 0 * 2;
                var_v1_132 = var_v0_131 + 2;
                var_a0_133 = var_v0_131 + 0x20;
                var_a1_134 = var_v0_131 + 0x22;
                do {
                    temp_a3_136 = var_v1_132 & 0xFF;
                    temp_t0_141 = var_a0_133 & 0xFF;
                    M2C_FIELD(var_s0_31, s32 *, 0) = (s32) ((temp_a3_136 << 0x10) | ((var_v0_131 & 0xFF) << 8) | temp_t0_141 | 0x06000000);
                    M2C_FIELD(var_s0_31, s32 *, 4) = (s32) ((temp_t0_141 << 0x10) | ((var_a1_134 & 0xFF) << 8) | temp_a3_136);
                    var_s1_83 += 1;
                    var_s0_31 += 8;
                    D_global_asm_807F93EC += 2;
                    var_a1_134 += 2;
                    var_a0_133 += 2;
                    var_v0_131 += 2;
                    var_v1_132 += 2;
                    var_s4_81 += 1;
                } while (temp_t6_128 != var_s1_83);
                if (var_s1_83 != temp_t2_124) {
                    goto block_9;
                }
            } else {
block_9:
                var_v0_165 = var_s4_81 * 2;
                var_v1_166 = var_v0_165 + 2;
                var_a0_167 = var_v0_165 + 0x20;
                var_a1_168 = var_v0_165 + 0x22;
                do {
                    temp_a3_170 = var_v1_166 & 0xFF;
                    temp_t0_175 = var_a0_167 & 0xFF;
                    M2C_FIELD(var_s0_31, s32 *, 0) = (s32) ((temp_a3_170 << 0x10) | ((var_v0_165 & 0xFF) << 8) | temp_t0_175 | 0x06000000);
                    M2C_FIELD(var_s0_31, s32 *, 4) = (s32) ((temp_t0_175 << 0x10) | ((var_a1_168 & 0xFF) << 8) | temp_a3_170);
                    temp_v0_187 = var_v0_165 + 2;
                    temp_v1_188 = var_v1_166 + 2;
                    temp_a3_190 = temp_v1_188 & 0xFF;
                    D_global_asm_807F93EC += 2;
                    temp_a0_195 = var_a0_167 + 2;
                    temp_t0_196 = temp_a0_195 & 0xFF;
                    temp_s0_200 = var_s0_31 + 8;
                    temp_a1_201 = var_a1_168 + 2;
                    M2C_FIELD(var_s0_31, s32 *, 8) = (s32) ((temp_a3_190 << 0x10) | ((temp_v0_187 & 0xFF) << 8) | temp_t0_196 | 0x06000000);
                    M2C_FIELD(temp_s0_200, s32 *, 4) = (s32) ((temp_t0_196 << 0x10) | ((temp_a1_201 & 0xFF) << 8) | temp_a3_190);
                    temp_v0_211 = temp_v0_187 + 2;
                    temp_v1_212 = temp_v1_188 + 2;
                    temp_a3_214 = temp_v1_212 & 0xFF;
                    D_global_asm_807F93EC += 2;
                    temp_a0_219 = temp_a0_195 + 2;
                    temp_t0_220 = temp_a0_219 & 0xFF;
                    temp_s0_224 = temp_s0_200 + 8;
                    temp_a1_225 = temp_a1_201 + 2;
                    M2C_FIELD(temp_s0_200, s32 *, 8) = (s32) ((temp_a3_214 << 0x10) | ((temp_v0_211 & 0xFF) << 8) | temp_t0_220 | 0x06000000);
                    M2C_FIELD(temp_s0_224, s32 *, 4) = (s32) ((temp_t0_220 << 0x10) | ((temp_a1_225 & 0xFF) << 8) | temp_a3_214);
                    temp_v0_235 = temp_v0_211 + 2;
                    temp_v1_236 = temp_v1_212 + 2;
                    temp_a3_238 = temp_v1_236 & 0xFF;
                    D_global_asm_807F93EC += 2;
                    temp_a0_243 = temp_a0_219 + 2;
                    temp_t0_244 = temp_a0_243 & 0xFF;
                    temp_s0_248 = temp_s0_224 + 8;
                    temp_a1_249 = temp_a1_225 + 2;
                    M2C_FIELD(temp_s0_224, s32 *, 8) = (s32) ((temp_a3_238 << 0x10) | ((temp_v0_235 & 0xFF) << 8) | temp_t0_244 | 0x06000000);
                    M2C_FIELD(temp_s0_248, s32 *, 4) = (s32) ((temp_t0_244 << 0x10) | ((temp_a1_249 & 0xFF) << 8) | temp_a3_238);
                    var_s1_83 += 4;
                    var_s0_31 = temp_s0_248 + 8;
                    D_global_asm_807F93EC += 2;
                    var_a1_168 = temp_a1_249 + 2;
                    var_a0_167 = temp_a0_243 + 2;
                    var_v0_165 = temp_v0_235 + 2;
                    var_v1_166 = temp_v1_236 + 2;
                } while (var_s1_83 != temp_t2_124);
            }
        }
        var_t5_60 = (var_t5_60 + var_s5_85) - 1;
        var_t3_59 = (var_t3_59 + var_s5_85) - 1;
        var_t4_35 = (var_t4_35 + var_s5_85) - 1;
        if (var_t5_60 == var_ra_40) {
            var_t5_60 = 0;
            var_t4_35 += 1;
            var_t3_59 += 1;
        }
        if (var_t3_59 == sp40) {
            sp6B = 1;
        }
    } while (sp6B == 0);
    temp_s0_290 = var_s0_31 + 8;
    M2C_FIELD(var_s0_31, s32 *, 0) = 0xE7000000;
    M2C_FIELD(var_s0_31, s32 *, 4) = 0;
    M2C_FIELD(var_s0_31, s32 *, 8) = 0xE3001001;
    M2C_FIELD(temp_s0_290, s32 *, 4) = 0;
    M2C_FIELD(temp_s0_290, s32 *, 8) = 0xDF000000;
    M2C_FIELD(temp_s0_290, s32 *, 0xC) = 0;
}
#endif

#if 1 // NMDRAFT func_global_asm_80660520
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/func_global_asm_80660520.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
f32 func_global_asm_806608FC(void *, s16, s16, u8); /* extern */
extern M2C_UNK D_global_asm_80748AA5;

void func_global_asm_80660520(void *arg0, void *arg1) {
    s32 sp9C;
    s32 sp98;
    s16 sp90;
    s32 sp84;
    u8 sp73;
    u8 sp72;
    u8 sp71;
    s32 sp6C;
    f32 temp_f0_131;
    f32 temp_f10_134;
    f32 temp_f24_60;
    f32 temp_f26_62;
    f32 temp_f4_140;
    s16 temp_s4_26;
    s16 temp_s5_31;
    s16 temp_s7_18;
    s16 temp_v1_28;
    s16 var_s0_92;
    s16 var_s3_58;
    s32 temp_a2_53;
    s32 temp_t3_189;
    s32 temp_t6_47;
    s32 var_s1_93;
    void *temp_v0_19;
    void *var_s2_21;

    temp_s7_18 = M2C_FIELD(arg1, s16 *, 0x2C);
    temp_v0_19 = M2C_FIELD(arg1, void **, 0);
    var_s2_21 = arg0;
    sp90 = M2C_FIELD(temp_v0_19, s16 *, 0x46);
    temp_s4_26 = M2C_FIELD(temp_v0_19, s16 *, 0x4A);
    temp_v1_28 = M2C_FIELD(temp_v0_19, s16 *, 0x48);
    temp_s5_31 = M2C_FIELD(temp_v0_19, s16 *, 0x4C);
    sp73 = M2C_FIELD(temp_v0_19, u8 *, 0x65);
    sp72 = M2C_FIELD(temp_v0_19, u8 *, 0x64);
    temp_t6_47 = ((s32) (temp_s4_26 - sp90) / temp_s7_18) + 1;
    temp_a2_53 = ((s32) (temp_s5_31 - temp_v1_28) / temp_s7_18) + 1;
    sp6C = temp_t6_47;
    sp9C = temp_t6_47;
    sp98 = temp_a2_53;
    var_s3_58 = temp_v1_28;
    sp84 = 0;
    temp_f24_60 = (f32) M2C_FIELD(temp_v0_19, s16 *, 0x4E) + M2C_FIELD(arg1, f32 *, 4);
    sp71 = *(&D_global_asm_80748AA5 + (M2C_FIELD(temp_v0_19, u8 *, 0x66) * 0x18));
    temp_f26_62 = M2C_FIELD(temp_v0_19, f32 *, 0x10) + M2C_FIELD(temp_v0_19, f32 *, 0xC);
    if (temp_a2_53 >= 0) {
        do {
            var_s0_92 = sp90;
            var_s1_93 = 0;
            if (sp6C >= 0) {
                do {
                    if (temp_s4_26 < var_s0_92) {
                        var_s0_92 = temp_s4_26;
                    }
                    if (temp_s5_31 < var_s3_58) {
                        var_s3_58 = temp_s5_31;
                    }
                    temp_f0_131 = func_global_asm_806608FC(arg1, var_s0_92, var_s3_58, sp71);
                    temp_f10_134 = temp_f0_131 * 3.0f;
                    var_s1_93 += 1;
                    temp_f4_140 = (temp_f0_131 - temp_f24_60) / temp_f26_62;
                    var_s0_92 += temp_s7_18;
                    M2C_FIELD(var_s2_21, s16 *, 2) = (s16) (s32) temp_f10_134;
                    M2C_FIELD(var_s2_21, s8 *, 0xF) = (s8) (u32) ((temp_f4_140 * (f32) sp73) + (f32) sp72);
                    var_s2_21 += 0x10;
                } while ((sp9C + 1) != var_s1_93);
            }
            temp_t3_189 = sp84 + 1;
            sp84 = temp_t3_189;
            var_s3_58 += temp_s7_18;
        } while (sp98 >= temp_t3_189);
    }
}
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s8 unkC;
    s8 unkD;
    s8 unkE;
    s8 unkF;
} Struct80660830_arg0;

void func_global_asm_80660830(Struct80660830_arg0 *arg0, GlobalASMStruct58 *arg1) {
    u32 count;
    u32 temp1;
    u32 temp2;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 step;
    s32 temp61;
    s32 temp62;
    s32 temp63;

    temp61 = arg1->unk0->unk61;
    temp62 = arg1->unk0->unk62;
    temp63 = arg1->unk0->unk63;
    x0 = arg1->unk0->unk46;
    y0 = arg1->unk0->unk48;
    x1 = arg1->unk0->unk4A;
    y1 = arg1->unk0->unk4C;
    step = arg1->unk2C;
    temp1 = ((x1 - x0) / step) + 2;
    temp2 = ((y1 - y0) / step) + 2;
    count = temp1 * temp2;
    while (count--) {
        arg0->unkC = temp61;
        arg0->unkD = temp62;
        arg0->unkE = temp63;
        arg0++;
    }
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_806608FC)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/func_global_asm_806608FC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
f32 func_global_asm_806608FC(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp50;
    f32 sp28;
    s32 sp24;
    f32 temp_f0_92;
    f32 temp_f0_98;
    f32 temp_f2_94;
    f32 var_f0_239;
    f32 var_f0_257;
    f32 var_f0_275;
    f32 var_f12_165;
    f32 var_f14_123;
    f32 var_f18_110;
    f32 var_f18_167;
    f32 var_f2_226;
    f64 temp_f0_139;
    f64 temp_f0_192;
    f64 temp_f0_286;
    f64 temp_f2_153;
    s32 temp_t6_14;
    s32 temp_v1_221;
    s32 temp_v1_234;
    s32 temp_v1_252;
    s32 temp_v1_270;
    void *temp_v0_31;
    void *temp_v0_63;

    temp_t6_14 = arg3 & 0xFF;
    switch (temp_t6_14) {                           /* irregular */
    case 0:
        temp_v0_31 = M2C_FIELD(arg0, void **, 0);
        sp50 = (s32) (M2C_FIELD(temp_v0_31, f32 *, 8) * (f32) arg2);
        sp28 = func_global_asm_80612794((s16) ((s32) (M2C_FIELD(arg0, s32 *, 0x30) + (s32) (M2C_FIELD(temp_v0_31, f32 *, 4) * (f32) arg1)) % 4095));
        temp_v0_63 = M2C_FIELD(arg0, void **, 0);
        return (func_global_asm_80612794((s16) ((s32) (M2C_FIELD(arg0, s32 *, 0x34) + sp50) % 4095)) * M2C_FIELD(temp_v0_63, f32 *, 0x10)) + ((f32) M2C_FIELD(temp_v0_63, s16 *, 0x4E) + M2C_FIELD(arg0, f32 *, 4) + (M2C_FIELD(temp_v0_63, f32 *, 0xC) * sp28));
    case 1:
    case 2:
        if (D_global_asm_807F93C4 != 0) {
            sp24 = temp_t6_14;
            temp_f0_92 = (f32) arg2 - D_global_asm_807F93C8[1];
            temp_f2_94 = (f32) arg1 - M2C_FIELD(D_global_asm_807F93C8, f32 *, 0);
            temp_f0_98 = sqrtf((temp_f0_92 * temp_f0_92) + (temp_f2_94 * temp_f2_94));
            if (temp_f0_98 < D_global_asm_807F93DC) {
                var_f18_110 = D_global_asm_807F93DC - temp_f0_98;
            } else {
                var_f18_110 = -(D_global_asm_807F93DC - temp_f0_98);
            }
            if (D_global_asm_807F93DC < D_global_asm_807F93E8) {
                var_f14_123 = D_global_asm_807F93D4;
            } else if (D_global_asm_807F93E4 < D_global_asm_807F93DC) {
                var_f14_123 = 0.0f;
            } else {
                temp_f0_139 = (f64) D_global_asm_807F93D4;
                var_f14_123 = (f32) (temp_f0_139 + ((0.0 - temp_f0_139) * (f64) ((D_global_asm_807F93DC - D_global_asm_807F93E8) / (D_global_asm_807F93E4 - D_global_asm_807F93E8))));
            }
            temp_f2_153 = (f64) var_f18_110;
            if (temp_f2_153 < 50.0) {
                var_f12_165 = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x4E) + M2C_FIELD(arg0, f32 *, 4);
                var_f18_167 = var_f12_165 + var_f14_123;
            } else {
                if (temp_f2_153 > 150.0) {
                    var_f12_165 = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x4E) + M2C_FIELD(arg0, f32 *, 4);
                    goto block_20;
                }
                temp_f0_192 = (f64) var_f14_123;
                var_f12_165 = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x4E) + M2C_FIELD(arg0, f32 *, 4);
                var_f18_167 = (f32) ((f64) var_f12_165 + (temp_f0_192 + ((0.0 - temp_f0_192) * ((temp_f2_153 - 50.0) / 100.0))));
            }
        } else {
            var_f12_165 = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x4E) + M2C_FIELD(arg0, f32 *, 4);
block_20:
            var_f18_167 = var_f12_165;
        }
        if (temp_t6_14 == 2) {
            temp_v1_221 = arg1 - M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x46);
            if (temp_v1_221 > 0) {
                var_f2_226 = (f32) temp_v1_221;
            } else {
                var_f2_226 = (f32) -temp_v1_221;
            }
            temp_v1_234 = arg1 - M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x4A);
            if (temp_v1_234 > 0) {
                var_f0_239 = (f32) temp_v1_234;
            } else {
                var_f0_239 = (f32) -temp_v1_234;
            }
            if (var_f0_239 < var_f2_226) {
                var_f2_226 = var_f0_239;
            }
            temp_v1_252 = arg2 - M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x4C);
            if (temp_v1_252 > 0) {
                var_f0_257 = (f32) temp_v1_252;
            } else {
                var_f0_257 = (f32) -temp_v1_252;
            }
            if (var_f0_257 < var_f2_226) {
                var_f2_226 = var_f0_257;
            }
            temp_v1_270 = arg2 - M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x48);
            if (temp_v1_270 > 0) {
                var_f0_275 = (f32) temp_v1_270;
            } else {
                var_f0_275 = (f32) -temp_v1_270;
            }
            if (var_f0_275 < var_f2_226) {
                var_f2_226 = var_f0_275;
            }
            temp_f0_286 = (f64) var_f2_226;
            if (temp_f0_286 < 100.0) {
                var_f18_167 = (f32) ((f64) var_f12_165 + ((f64) (var_f18_167 - var_f12_165) * (temp_f0_286 / 100.0)));
            }
        }
        return var_f18_167;
    default:
        return 0.0f;
    }
}
#endif

#if 1 // NMDRAFT func_global_asm_80660D38
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/func_global_asm_80660D38.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s16 func_global_asm_80660D38(void *arg0, void *arg1) {
    s32 sp94;
    s32 sp90;
    s16 sp8A;
    s16 sp88;
    s32 sp7C;
    s32 sp5C;
    s32 sp50;
    f32 temp_f20_88;
    f32 temp_f22_94;
    f32 temp_f2_144;
    f32 temp_f8_132;
    s16 temp_fp_26;
    s16 temp_s5_122;
    s16 temp_s7_24;
    s16 var_s0_67;
    s16 var_s6_62;
    s16 var_v0_25;
    s32 temp_a2_46;
    s32 temp_f10_134;
    s32 temp_s4_105;
    s32 temp_t0_191;
    s32 temp_t2_45;
    s32 var_s3_68;
    void *temp_v1_19;
    void *temp_v1_76;
    void *var_s2_17;

    var_s2_17 = arg0;
    sp8A = M2C_FIELD(arg1, s16 *, 0x2C);
    temp_v1_19 = M2C_FIELD(arg1, void **, 0);
    sp88 = M2C_FIELD(temp_v1_19, s16 *, 0x46);
    temp_s7_24 = M2C_FIELD(temp_v1_19, s16 *, 0x4A);
    var_v0_25 = M2C_FIELD(temp_v1_19, s16 *, 0x48);
    temp_fp_26 = M2C_FIELD(temp_v1_19, s16 *, 0x4C);
    temp_t2_45 = ((s32) (temp_s7_24 - sp88) / sp8A) + 1;
    temp_a2_46 = ((s32) (temp_fp_26 - var_v0_25) / sp8A) + 1;
    sp5C = temp_t2_45;
    sp94 = temp_t2_45;
    sp90 = temp_a2_46;
    var_s6_62 = var_v0_25;
    sp7C = 0;
    if (temp_a2_46 >= 0) {
        do {
            var_s0_67 = sp88;
            var_s3_68 = 0;
            if (sp5C >= 0) {
                sp50 = sp94 + 1;
                do {
                    temp_v1_76 = M2C_FIELD(arg1, void **, 0);
                    if (temp_s7_24 < var_s0_67) {
                        var_s0_67 = temp_s7_24;
                    }
                    if (temp_fp_26 < var_s6_62) {
                        var_s6_62 = temp_fp_26;
                    }
                    temp_f20_88 = (f32) var_s0_67;
                    temp_f22_94 = (f32) var_s6_62;
                    temp_s4_105 = (s32) (M2C_FIELD(temp_v1_76, f32 *, 0x20) * temp_f22_94);
                    temp_s5_122 = (s16) (s32) ((func_global_asm_80612794((s16) ((M2C_FIELD(arg1, s32 *, 0x38) + (s32) (M2C_FIELD(temp_v1_76, f32 *, 0x1C) * temp_f20_88)) & 0xFFF)) * M2C_FIELD(M2C_FIELD(arg1, void **, 0), f32 *, 0x24)) + temp_f20_88);
                    var_s3_68 += 1;
                    var_s2_17 += 0x10;
                    temp_f8_132 = (func_global_asm_80612794((s16) ((M2C_FIELD(arg1, s32 *, 0x3C) + temp_s4_105) & 0xFFF)) * M2C_FIELD(M2C_FIELD(arg1, void **, 0), f32 *, 0x28)) + temp_f22_94;
                    M2C_FIELD(var_s2_17, s16 *, -0x10) = (s16) (temp_s5_122 * 3);
                    temp_f10_134 = (s32) temp_f8_132;
                    var_v0_25 = (s16) temp_f10_134;
                    M2C_FIELD(var_s2_17, s16 *, -0xC) = (s16) ((s16) temp_f10_134 * 3);
                    temp_f2_144 = M2C_FIELD(M2C_FIELD(arg1, void **, 0), f32 *, 0);
                    M2C_FIELD(var_s2_17, s16 *, -8) = (s16) ((s32) (temp_f20_88 * temp_f2_144) % 32767);
                    M2C_FIELD(var_s2_17, s16 *, -6) = (s16) ((s32) (temp_f22_94 * temp_f2_144) % 32767);
                    var_s0_67 += sp8A;
                } while (sp50 != var_s3_68);
            }
            temp_t0_191 = sp7C + 1;
            sp7C = temp_t0_191;
            var_s6_62 += sp8A;
        } while (sp90 >= temp_t0_191);
    }
    return var_v0_25;
}
#endif

s32 func_global_asm_8066104C(s32 arg0) {
    return ~arg0;
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80661054)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/func_global_asm_80661054.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s8 D_global_asm_80746834;
extern OSMesgQueue D_global_asm_807655F0;
extern OSIoMesg D_global_asm_807ECE00;

void func_global_asm_80661054(void) {
    M2C_UNK sp64;
    M2C_UNK sp60;
    GlobalASMStruct58 *var_s0_11;
    M2C_UNK *var_s1_4;
    f32 temp_f0_92;
    f32 temp_f2_90;
    s32 temp_s2_16;
    s32 temp_t1_51;
    s32 temp_t3_52;
    u32 temp_s1_64;
    u32 temp_s2_66;

    var_s1_4 = &sp60;
    var_s0_11 = D_global_asm_807F93C0;
    if ((s32) var_s1_4 & 7) {
        var_s1_4 = &sp64;
    }
    temp_s2_16 = func_global_asm_8066104C(-0xF81);
    osWritebackDCache(var_s1_4, 0x10);
    osPiStartDma(&D_global_asm_807ECE00, 0, 0, (u32) temp_s2_16, var_s1_4, 0x10U, &D_global_asm_807655F0);
    D_global_asm_80746834 = 6;
    osRecvMesg(&D_global_asm_807655F0, NULL, 1);
    D_global_asm_80746834 = 0;
    osInvalDCache(var_s1_4, 0x10);
    temp_t1_51 = M2C_FIELD(var_s1_4, s32 *, 0) - 0x3E0EF0F0;
    temp_t3_52 = M2C_FIELD(var_s1_4, s32 *, 4) - 0x3E0EF0F0;
    M2C_FIELD(var_s1_4, s32 *, 0) = temp_t1_51;
    M2C_FIELD(var_s1_4, s32 *, 4) = temp_t3_52;
    if ((temp_t1_51 != 0x3050A14A) || (temp_t3_52 != 0xBCFCF506)) {
        temp_s1_64 = func_global_asm_806119A0();
        temp_s2_66 = func_global_asm_806119A0();
        osPiStartDma(&D_global_asm_807ECE00, 0, 0, temp_s1_64 & 0xFFFF, (temp_s2_66 & 0xFFFFE) + 0x80500000, (func_global_asm_806119A0() & 0xFF) + 0x100, &D_global_asm_807655F0);
    }
    if (var_s0_11 != NULL) {
        do {
            temp_f2_90 = var_s0_11->unk8;
            temp_f0_92 = var_s0_11->unk4;
            if (temp_f2_90 != temp_f0_92) {
                if (temp_f0_92 < temp_f2_90) {
                    var_s0_11->unk4 = temp_f0_92 + var_s0_11->unkC;
                    if (temp_f2_90 < var_s0_11->unk4) {
                        goto block_12;
                    }
                } else {
                    var_s0_11->unk4 = temp_f0_92 - var_s0_11->unkC;
                    if (var_s0_11->unk4 < temp_f2_90) {
block_12:
                        var_s0_11->unk4 = temp_f2_90;
                    }
                }
            }
            D_global_asm_80748A90[var_s0_11->unk0->unk66].unk8(var_s0_11);
            var_s0_11 = var_s0_11->next;
        } while (var_s0_11 != NULL);
    }
}
#endif

void func_global_asm_80661264(s32 arg0, u8 arg1) {
    GlobalASMStruct58 *current;
    current = D_global_asm_807F93C0;
    while (current != NULL && arg0 != 0) {
        current = current->next;
        arg0 -= 1;
    }
    if (current != NULL) {
        current->unk0->unk64 = arg1;
    }
}

void func_global_asm_806612B4(s32 arg0, u8 arg1) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        phi_v0->unk4A = arg1;
    }
}

u8 func_global_asm_80661300(s32 arg0) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        return phi_v0->unk4B;
    }
    return 0;
}

void func_global_asm_8066134C(s32 arg0, u8 arg1) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        phi_v0->unk4B = arg1;
    }
}

void func_global_asm_80661398(s32 arg0, f32 arg1, f32 arg2) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        phi_v0->unk8 = arg1;
        phi_v0->unkC = arg2;
    }
}

void func_global_asm_806613E8(s32 arg0, f32 arg1, f32 arg2) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        phi_v0->unk8 += arg1;
        phi_v0->unkC = arg2;
    }
}

void func_global_asm_80661440(f32 *arg0) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;
    s32 phi_a1 = 0;

    while (phi_v0 && phi_a1 < 32) {
        arg0[phi_a1++] = phi_v0->unk8;
        phi_v0 = phi_v0->next;
    }
}

void func_global_asm_80661484(f32 *arg0) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;
    s32 phi_a1 = 0;

    while (phi_v0 && phi_a1 < 32) {
        phi_v0->unk8 = arg0[phi_a1++];
        phi_v0->unk4 = phi_v0->unk8;
        phi_v0 = phi_v0->next;
    }
}

f32 func_global_asm_806614D0(s32 arg0) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        return phi_v0->unk4;
    }
    return 0.0f;
}

void func_global_asm_80661520(f32 x, f32 y, f32 z, f32 arg3, f32 arg4, f32 arg5) {
    if (D_global_asm_807F93C4 == 0) {
        D_global_asm_807F93C8[0] = x;
        D_global_asm_807F93C8[1] = y;
        D_global_asm_807F93D4 = 0.0f;
        D_global_asm_807F93D0 = z;
        D_global_asm_807F93D8 = arg3;
        D_global_asm_807F93DC = 0.0f;
        D_global_asm_807F93E0 = arg4;
        D_global_asm_807F93E4 = arg5;
        D_global_asm_807F93E8 = (arg5 * 2) / 3.0f;
        D_global_asm_807F93C4 = 1;
    }
}

void func_global_asm_806615BC(void) {
    if (D_global_asm_807F93C4 != 0) {
        D_global_asm_807F93D4 += D_global_asm_807F93D8;
        if (D_global_asm_807F93D0 < D_global_asm_807F93D4) {
            D_global_asm_807F93D4 = D_global_asm_807F93D0;
        }
        D_global_asm_807F93DC += D_global_asm_807F93E0;
        if (D_global_asm_807F93E4 < D_global_asm_807F93DC) {
            D_global_asm_807F93C4 = 0;
        }
    }
}

void func_global_asm_8066164C(void) {
    D_global_asm_807F93C4 = 0;
}

void func_global_asm_80661658(u8 arg0) {
    // Texture (Uncompressed)
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3C5, 1, 0);
}

// Displaylist stuff, similar to below
#if 1 // NMDRAFT func_global_asm_806616A0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/func_global_asm_806616A0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_80748A9C;

void *func_global_asm_806616A0(void *arg0, void **arg1, s32 arg2) {
    s32 temp_t8_120;
    void *temp_a0_23;
    void *temp_a0_43;
    void *temp_a0_82;
    void *temp_a3_10;
    void *temp_t0_60;
    void *temp_t0_95;
    void *temp_t1_104;
    void *temp_t1_17;
    void *temp_t1_33;
    void *temp_t1_64;
    void *temp_t2_36;
    void *temp_t2_74;
    void *temp_t3_105;
    void *temp_t3_77;
    void *temp_t4_47;
    void *temp_v0_28;
    void *temp_v1_57;
    void *temp_v1_94;

    M2C_FIELD(arg0, s32 *, 0) = 0xE7000000;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    temp_a3_10 = arg0 + 8;
    M2C_FIELD(arg0, s32 *, 8) = 0xFD180000;
    temp_t1_17 = temp_a3_10 + 8;
    M2C_FIELD(temp_a3_10, s32 *, 4) = (s32) *(&D_global_asm_80748A9C + ((arg2 & 0xFF) * 0x18));
    M2C_FIELD(temp_a3_10, s32 *, 8) = 0xF5180000;
    temp_a0_23 = temp_t1_17 + 8;
    M2C_FIELD(temp_t1_17, s32 *, 4) = 0x0701785E;
    M2C_FIELD(temp_t1_17, s32 *, 8) = 0xE6000000;
    M2C_FIELD(temp_a0_23, s32 *, 4) = 0;
    temp_v0_28 = temp_a0_23 + 8;
    M2C_FIELD(temp_a0_23, s32 *, 8) = 0xF3000000;
    temp_t1_33 = temp_v0_28 + 8;
    M2C_FIELD(temp_v0_28, s32 *, 4) = 0x073FF080;
    M2C_FIELD(temp_v0_28, s32 *, 8) = 0xE7000000;
    temp_t2_36 = temp_t1_33 + 8;
    M2C_FIELD(temp_t1_33, s32 *, 4) = 0;
    M2C_FIELD(temp_t2_36, s32 *, 4) = 0x1785E;
    temp_a0_43 = temp_t2_36 + 8;
    M2C_FIELD(temp_t1_33, s32 *, 8) = 0xF5181000;
    temp_t4_47 = temp_a0_43 + 8;
    M2C_FIELD(temp_t2_36, s32 *, 8) = 0xF2000000;
    M2C_FIELD(temp_a0_43, s32 *, 4) = 0x7C07C;
    M2C_FIELD(temp_t4_47, s32 *, 4) = 0xFF13F3FF;
    M2C_FIELD(temp_a0_43, s32 *, 8) = 0xFC20FE04;
    temp_v1_57 = temp_t4_47 + 8;
    temp_t0_60 = temp_v1_57 + 8;
    M2C_FIELD(temp_v1_57, s32 *, 4) = 0x100000;
    M2C_FIELD(temp_t4_47, s32 *, 8) = 0xE3000A01;
    temp_t1_64 = temp_t0_60 + 8;
    M2C_FIELD(temp_v1_57, s32 *, 8) = 0xD9000000;
    M2C_FIELD(temp_t0_60, s32 *, 4) = 0;
    M2C_FIELD(temp_t0_60, s32 *, 8) = 0xD9FFFFFF;
    M2C_FIELD(temp_t1_64, s32 *, 4) = 0x200005;
    temp_t2_74 = temp_t1_64 + 8;
    temp_t3_77 = temp_t2_74 + 8;
    M2C_FIELD(temp_t1_64, s32 *, 8) = 0xE3000F00;
    M2C_FIELD(temp_t2_74, s32 *, 4) = 0;
    temp_a0_82 = temp_t3_77 + 8;
    M2C_FIELD(temp_t3_77, s32 *, 4) = -1;
    M2C_FIELD(temp_t2_74, s32 *, 8) = 0xD7000902;
    M2C_FIELD(temp_a0_82, s32 *, 4) = 0x0C184A50;
    M2C_FIELD(temp_t3_77, s32 *, 8) = 0xE200001C;
    temp_v1_94 = temp_a0_82 + 8;
    temp_t0_95 = temp_v1_94 + 8;
    M2C_FIELD(temp_v1_94, s32 *, 4) = 0x0107C07C;
    temp_t1_104 = temp_t0_95 + 8;
    temp_t3_105 = temp_t1_104 + 8;
    M2C_FIELD(temp_a0_82, s32 *, 8) = (s32) (((s32) M2C_FIELD(*arg1, f32 *, 0x3C) & 0xFFF) | 0xF2000000);
    M2C_FIELD(temp_t0_95, s32 *, 4) = 0x0101785E;
    M2C_FIELD(temp_v1_94, s32 *, 8) = 0xF5181000;
    M2C_FIELD(temp_t1_104, s32 *, 4) = 0x0207C07C;
    temp_t8_120 = (s32) M2C_FIELD(*arg1, f32 *, 0x40) & 0xFFF;
    M2C_FIELD(temp_t0_95, s32 *, 8) = (s32) (temp_t8_120 | 0xF2000000 | (temp_t8_120 << 0xC));
    M2C_FIELD(temp_t3_105, s32 *, 4) = 0x0201745D;
    M2C_FIELD(temp_t1_104, s32 *, 8) = 0xF5181000;
    return temp_t3_105 + 8;
}
#endif

// TODO: Could this just be an array of void*?
// The offsets overlap in weird ways

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    u8 unk44[0x64 - 0x44];
    u8 unk64;
} Struct80661AB4_2;

typedef struct {
    Struct80661AB4_2 *unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
} Struct80661AB4_1;


Gfx *func_global_asm_806618A0(Gfx *dl, Struct80661AB4_1 *arg1, u8 arg2) {
    gDPPipeSync(dl++);
    gDPLoadTextureBlock(dl++, D_global_asm_80748A90[arg2].unkC[0], G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 5, 5, 14, 14);
    gDPSetCombineLERP(dl++, TEXEL1, 0, TEXEL0, 0, 0, 0, 0, TEXEL0, COMBINED, 0, SHADE, 0, COMBINED, 0, PRIMITIVE, 0);
    gDPSetPrimColor(dl++, 0, 0, 0, 0, 0, arg1->unk0->unk64);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_FOG | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_TILE);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 1, 1, G_ON);
    gDPSetRenderMode(dl++, G_RM_FOG_SHADE_A, G_RM_ZB_XLU_SURF2);
    gDPSetTileSize(dl++, 1, 0, (s32)arg1->unk0->unk3C, 0x007C, 0x007C);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0x0000, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, 14, G_TX_NOMIRROR | G_TX_WRAP, 5, 14);
    gDPSetTileSize(dl++, 2, (s32)arg1->unk0->unk40, (s32)(*arg1).unk0->unk40, 0x007C, 0x007C);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0x0000, 2, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, 13, G_TX_NOMIRROR | G_TX_WRAP, 5, 13);
    return dl;
}

void func_global_asm_80661AB4(Struct80661AB4_1 *arg0) {
    arg0->unk0->unk3C -= arg0->unk0->unk34;
    if (arg0->unk0->unk3C < 0.0) {
        arg0->unk0->unk3C = 255.0f;
    }
    arg0->unk0->unk40 -= arg0->unk0->unk38;
    if (arg0->unk0->unk40 < 0.0) {
        arg0->unk0->unk40 = 255.0f;
    }
    arg0->unk30 += arg0->unk0->unk14;
    arg0->unk34 += arg0->unk0->unk18;
    arg0->unk38 += arg0->unk0->unk2C;
    arg0->unk3C += arg0->unk0->unk30;
}

void func_global_asm_80661B84(u8 arg0) {
    // Textures
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0x2EE, 1, 0);
    D_global_asm_80748A90[arg0].unkC[1] = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0x2EF, 1, 0);
}

Gfx *func_global_asm_80661BF0(Gfx *dl, Struct80661AB4_1 *arg1, u8 arg2) {
    GlobalASMStruct18 *temp_v0 = &D_global_asm_80748A90[arg2];

    gDPPipeSync(dl++);
    gDPLoadTextureBlock_4b(dl++, temp_v0->unkC[0], G_IM_FMT_CI, 64, 64, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, (s32)arg1->unk0->unk3C, 0x00FC, 0x00FC);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0x0000, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, 14, G_TX_NOMIRROR | G_TX_WRAP, 5, 14);
    gDPLoadTLUT_pal16(dl++, 0, temp_v0->unkC[1]);
    gDPSetTextureLUT(dl++, G_TT_RGBA16);
    return dl;
}

void func_global_asm_80661E34(Struct80661AB4_1 *arg0) {
    arg0->unk0->unk3C -= arg0->unk0->unk34;
    if (arg0->unk0->unk3C < 0.0) {
        arg0->unk0->unk3C = 255.0f;
    }
    arg0->unk30 += arg0->unk0->unk14;
    arg0->unk34 += arg0->unk0->unk18;
    arg0->unk38 += arg0->unk0->unk2C;
    arg0->unk3C += arg0->unk0->unk30;
}

void func_global_asm_80661EC4(u8 arg0) {
    // Texture
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0xF0, 1, 0);
}

Gfx *func_global_asm_80661F0C(Gfx *dl, s32 arg1, u8 arg2) {
    gDPPipeSync(dl++);
    gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_global_asm_80748A90[arg2].unkC[0]);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
    gDPLoadSync(dl++);
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1359, 0);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0x0002, 0x0002, 0x007E, 0x007E);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 0x0100, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 4, 1, G_TX_NOMIRROR | G_TX_WRAP, 4, 1);
    gDPSetTileSize(dl++, 1, 0x0002, 0x0002, 0x003E, 0x003E);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 2, 0x0140, 2, 0, G_TX_NOMIRROR | G_TX_WRAP, 3, 2, G_TX_NOMIRROR | G_TX_WRAP, 3, 2);
    gDPSetTileSize(dl++, 2, 0x0002, 0x0002, 0x001E, 0x001E);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, 0x0150, 3, 0, G_TX_NOMIRROR | G_TX_WRAP, 2, 3, G_TX_NOMIRROR | G_TX_WRAP, 2, 3);
    gDPSetTileSize(dl++, 3, 0x0002, 0x0002, 0x000E, 0x000E);
    gDPSetCombineMode(dl++, G_CC_TRILERP, G_CC_MODULATEIA2);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 3, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_PASS, G_RM_ZB_OPA_SURF2);
    return dl;
}

void func_global_asm_80662108(s32 arg0) {

}

void func_global_asm_80662110(u8 arg0) {
    // Texture
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0xAF4, 1, 0);
}

void func_global_asm_80662158(Gfx *dl, s32 arg1, u8 arg2) {
    func_global_asm_80661F0C(dl, arg1, arg2);
}

void func_global_asm_80662180(s32 arg0) {

}

void func_global_asm_80662188(u8 arg0) {
    // Texture
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0x75C, 1, 0);
}

Gfx *func_global_asm_806621D0(Gfx *dl, s32 arg1, u8 arg2) {
    gDPPipeSync(dl++);
    gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_global_asm_80748A90[arg2].unkC[0]);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
    gDPLoadSync(dl++);
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1359, 0);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0x0002, 0x0002, 0x007E, 0x007E);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 0x0100, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 4, 1, G_TX_NOMIRROR | G_TX_WRAP, 4, 1);
    gDPSetTileSize(dl++, 1, 0x0002, 0x0002, 0x003E, 0x003E);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 2, 0x0140, 2, 0, G_TX_NOMIRROR | G_TX_WRAP, 3, 2, G_TX_NOMIRROR | G_TX_WRAP, 3, 2);
    gDPSetTileSize(dl++, 2, 0x0002, 0x0002, 0x001E, 0x001E);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, 0x0150, 3, 0, G_TX_NOMIRROR | G_TX_WRAP, 2, 3, G_TX_NOMIRROR | G_TX_WRAP, 2, 3);
    gDPSetTileSize(dl++, 3, 0x0002, 0x0002, 0x000E, 0x000E);
    gDPSetCombineMode(dl++, G_CC_TRILERP, G_CC_MODULATEIA2);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 3, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_PASS, G_RM_ZB_OPA_SURF2);
    return dl;
}

void func_global_asm_806623CC(s32 arg0) {

}

void func_global_asm_806623D4(u8 arg0) {
    // Texture (Uncompressed)
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3B9, 1, 0);
}

typedef struct {
    u8 unk0[0x3C - 0];
    f32 unk3C;
} Struct8066241C_arg1_unk0;

typedef struct {
    Struct8066241C_arg1_unk0 *unk0;
} Struct8066241C_arg1;

Gfx *func_global_asm_8066241C(Gfx *dl, Struct8066241C_arg1 *arg1, u8 arg2) {
    gDPPipeSync(dl++);
    gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_global_asm_80748A90[arg2].unkC[0]);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
    gDPLoadSync(dl++);\
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1023, 256);\
    gDPPipeSync(dl++);\
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);\
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x007C, 0x007C);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, (s32)(arg1->unk0->unk3C), 0x007C, 0x007C);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, 14, G_TX_NOMIRROR | G_TX_WRAP, 5, 14);
    return dl;
}

void func_global_asm_806625D0(u8 arg0) {
    // Texture (Uncompressed)
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3D2, 1, 0);
}

Gfx *func_global_asm_80662618(Gfx *dl, Struct80661AB4_1 *arg1, u8 arg2) {
    gDPPipeSync(dl++);
    gDPLoadTextureBlock(dl++, D_global_asm_80748A90[arg2].unkC[0], G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, (s32)arg1->unk0->unk3C, 0x007C, 0x007C);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, 14, G_TX_NOMIRROR | G_TX_WRAP, 5, 14);
    return dl;
}

void func_global_asm_806627CC(u8 arg0) {
    // Texture (Uncompressed)
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3BA, 1, 0);
    D_global_asm_80748A90[arg0].unkC[1] = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3DB, 1, 0);
}

typedef struct Struct80662838 {
    u8 pad0[0x4B];
    u8 unk4B;
} Struct80662838;
extern s32 D_global_asm_80748B68;

Gfx* func_global_asm_80662838(Gfx* dl, Struct80662838* arg1, u8 arg2) {
    gDPPipeSync(dl++);
    gDPLoadTextureBlock(dl++,
        D_global_asm_80748A90[arg2].unkC[0],
        G_IM_FMT_RGBA, G_IM_SIZ_16b,
        32, 32, 0,
        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP,
        5, 5, 14, 14);
    gDPLoadMultiBlock(dl++,
        D_global_asm_80748A90[arg2].unkC[1],
        0x0100,
        1,
        G_IM_FMT_RGBA, G_IM_SIZ_16b,
        32, 32, 0,
        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP,
        5, 5, D_global_asm_80748B68, D_global_asm_80748B68);
    gDPSetPrimColor(dl++, 0, arg1->unk4B, 0xFF, 0xFF, 0xFF, 0x64);
    gDPSetCombineLERP(dl++, TEXEL1, TEXEL0, PRIM_LOD_FRAC, TEXEL0, TEXEL1, TEXEL0, PRIM_LOD_FRAC, TEXEL0, COMBINED, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);
    gSPLoadGeometryMode(dl++, 0);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_TILE);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 1, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_PASS, G_RM_ZB_XLU_SURF2);

    return dl;
}

void func_global_asm_80662AB4(Struct80661AB4_1 *arg0) {
    arg0->unk0->unk3C -= arg0->unk0->unk34;
    if (arg0->unk0->unk3C < 0.0) {
        arg0->unk0->unk3C = 255.0f;
    }
    arg0->unk0->unk40 -= arg0->unk0->unk38;
    if (arg0->unk0->unk40 < 0.0) {
        arg0->unk0->unk40 = 255.0f;
    }
    arg0->unk30 += arg0->unk0->unk14;
    arg0->unk34 += arg0->unk0->unk18;
    arg0->unk38 += arg0->unk0->unk2C;
    arg0->unk3C += arg0->unk0->unk30;
}
