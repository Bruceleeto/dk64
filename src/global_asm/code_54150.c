#include "common.h"


#if 1 // NMDRAFT func_global_asm_8064F450
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_54150/func_global_asm_8064F450.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8064F450(void **arg0, void *arg1) {
    u32 sp40;
    u32 sp34;
    Mtx *var_s1_46;
    Mtx *var_s2_48;
    s32 var_a3_89;
    u32 temp_a0_21;
    u32 temp_a2_31;
    u32 var_s0_45;
    void *temp_a1_62;
    void *temp_s0_32;
    void *temp_v0_15;
    void *temp_v1_30;
    void *var_v0_90;
    void *var_v1_88;

    if (M2C_FIELD(arg1, s32 *, 0x68) != M2C_FIELD(arg1, s32 *, 0x64)) {
        temp_v0_15 = malloc(0xD0U);
        *arg0 = temp_v0_15;
        temp_a0_21 = *(M2C_FIELD(arg1, s32 *, 0x68) + arg1);
        sp40 = temp_a0_21;
        M2C_FIELD(temp_v0_15, void **, 0) = malloc(temp_a0_21);
        M2C_FIELD(temp_v0_15, void **, 4) = malloc(temp_a0_21);
        temp_v1_30 = M2C_FIELD(arg1, s32 *, 0x68) + arg1;
        temp_a2_31 = M2C_FIELD(temp_v1_30, u32 *, 4);
        temp_s0_32 = temp_v1_30 + 8;
        sp34 = temp_a2_31;
        memcpy(M2C_FIELD(temp_v0_15, void **, 0), temp_s0_32, temp_a2_31);
        memcpy(M2C_FIELD(temp_v0_15, void **, 4), temp_s0_32, temp_a2_31);
        var_s0_45 = (u32) (sp40 - temp_a2_31) >> 6;
        var_s1_46 = M2C_FIELD(temp_v0_15, void **, 0) + temp_a2_31;
        var_s2_48 = M2C_FIELD(temp_v0_15, void **, 4) + temp_a2_31;
        if (var_s0_45 != 0) {
            do {
                guMtxIdent(var_s1_46);
                guMtxIdent(var_s2_48);
                var_s0_45 -= 1;
                var_s1_46 += 0x40;
                var_s2_48 += 0x40;
            } while (var_s0_45 != 0);
        }
        temp_a1_62 = M2C_FIELD(arg1, s32 *, 0x64) + arg1;
        M2C_FIELD(temp_v0_15, s8 *, 0x1B) = 0;
        M2C_FIELD(temp_v0_15, s8 *, 0x1A) = 0;
        M2C_FIELD(temp_v0_15, void **, 8) = (void *) (M2C_FIELD(temp_a1_62, s32 *, 0) + temp_a1_62);
        M2C_FIELD(temp_v0_15, s16 *, 0x14) = 1;
        M2C_FIELD(temp_v0_15, s8 *, 0x19) = 0;
        M2C_FIELD(temp_v0_15, s8 *, 0x18) = 0;
        M2C_FIELD(temp_v0_15, s8 *, 0x17) = 0;
        M2C_FIELD(temp_v0_15, s8 *, 0x16) = 0;
        M2C_FIELD(temp_v0_15, s16 *, 0x12) = 0;
        M2C_FIELD(temp_v0_15, s16 *, 0x10) = 0;
        M2C_FIELD(temp_v0_15, f32 *, 0xC) = 0.0f;
        M2C_FIELD(temp_v0_15, s8 *, 0x2F) = 0;
        M2C_FIELD(temp_v0_15, s8 *, 0x2E) = 0;
        M2C_FIELD(temp_v0_15, void **, 0x1C) = (void *) (M2C_FIELD(temp_a1_62, s32 *, 4) + temp_a1_62);
        M2C_FIELD(temp_v0_15, s16 *, 0x28) = 1;
        M2C_FIELD(temp_v0_15, s8 *, 0x2D) = 0;
        M2C_FIELD(temp_v0_15, s8 *, 0x2C) = 0;
        M2C_FIELD(temp_v0_15, s8 *, 0x2B) = 0;
        M2C_FIELD(temp_v0_15, s8 *, 0x2A) = 0;
        M2C_FIELD(temp_v0_15, s16 *, 0x26) = 0;
        M2C_FIELD(temp_v0_15, s16 *, 0x24) = 0;
        var_v1_88 = temp_a1_62 + 8;
        var_a3_89 = 2;
        var_v0_90 = temp_v0_15 + 0x28;
        M2C_FIELD(temp_v0_15, f32 *, 0x20) = 0.0f;
        do {
            M2C_FIELD(var_v0_90, f32 *, 0xC) = 0.0f;
            M2C_FIELD(var_v0_90, s16 *, 0x10) = 0;
            M2C_FIELD(var_v0_90, void **, 8) = (void *) (M2C_FIELD(var_v1_88, s32 *, 0) + temp_a1_62);
            M2C_FIELD(var_v0_90, s16 *, 0x12) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x16) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x17) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x18) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x19) = 0;
            M2C_FIELD(var_v0_90, s16 *, 0x14) = 1;
            M2C_FIELD(var_v0_90, s8 *, 0x1A) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x1B) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x2F) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x2E) = 0;
            M2C_FIELD(var_v0_90, void **, 0x1C) = (void *) (M2C_FIELD(var_v1_88, s32 *, 4) + temp_a1_62);
            M2C_FIELD(var_v0_90, s16 *, 0x28) = 1;
            M2C_FIELD(var_v0_90, s8 *, 0x2D) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x2C) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x2B) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x2A) = 0;
            M2C_FIELD(var_v0_90, s16 *, 0x26) = 0;
            M2C_FIELD(var_v0_90, s16 *, 0x24) = 0;
            M2C_FIELD(var_v0_90, f32 *, 0x20) = 0.0f;
            M2C_FIELD(var_v0_90, s8 *, 0x43) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x42) = 0;
            M2C_FIELD(var_v0_90, void **, 0x30) = (void *) (M2C_FIELD(var_v1_88, s32 *, 8) + temp_a1_62);
            M2C_FIELD(var_v0_90, s16 *, 0x3C) = 1;
            M2C_FIELD(var_v0_90, s8 *, 0x41) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x40) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x3F) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x3E) = 0;
            M2C_FIELD(var_v0_90, s16 *, 0x3A) = 0;
            M2C_FIELD(var_v0_90, s16 *, 0x38) = 0;
            M2C_FIELD(var_v0_90, f32 *, 0x34) = 0.0f;
            var_a3_89 += 4;
            M2C_FIELD(var_v0_90, s8 *, 0x57) = 0;
            M2C_FIELD(var_v0_90, void **, 0x44) = (void *) (M2C_FIELD(var_v1_88, s32 *, 0xC) + temp_a1_62);
            M2C_FIELD(var_v0_90, s8 *, 0x56) = 0;
            M2C_FIELD(var_v0_90, s16 *, 0x50) = 1;
            M2C_FIELD(var_v0_90, s8 *, 0x55) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x54) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x53) = 0;
            M2C_FIELD(var_v0_90, s8 *, 0x52) = 0;
            M2C_FIELD(var_v0_90, s16 *, 0x4E) = 0;
            M2C_FIELD(var_v0_90, s16 *, 0x4C) = 0;
            M2C_FIELD(var_v0_90, f32 *, 0x48) = 0.0f;
            var_v0_90 += 0x50;
            var_v1_88 += 0x10;
        } while (var_a3_89 != 0xA);
        return;
    }
    *arg0 = NULL;
}
#endif

s32 func_global_asm_8064F6C0(s16 arg0) {
    Prop_unk24 *temp_v1;

    temp_v1 = D_global_asm_807F6000[arg0].unk24;
    return *(s32 *) (temp_v1->unk68 + (s32) temp_v1);
}

s32 func_global_asm_806358E8(s16, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);

typedef struct {
    void *unk0;
    void *unk4;
} Prop_unk78_8064F6F8;

void func_global_asm_8064F6F8(void *arg0, s16 arg1) {
    Prop_unk24 *pad;
    Prop_unk78_8064F6F8 *sp68;
    u32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;

    pad = D_global_asm_807F6000[arg1].unk24;
    sp68 = D_global_asm_807F6000[arg1].unk78;
    sp64 = *(s32 *) (pad->unk68 + (s32) pad);
    memcpy(sp68->unk0, arg0, sp64);
    memcpy(sp68->unk4, arg0, sp64);
    func_global_asm_806357F8(arg1, &sp60, &sp5C, &sp58, &sp54, &sp50, &sp4C, &sp48, &sp44, 0);
    func_global_asm_806358E8(arg1, sp60, sp5C, sp58, sp54, sp50, sp4C, sp48, sp44, 0, 0, 0, 0, 1);
}

void func_global_asm_8064F804(Prop_unk78 *arg0) {
    if (arg0) {
        // TODO: Hmm...
        func_global_asm_8061134C(*((s32*)&arg0->unk0));
        func_global_asm_8061134C(*((s32*)&arg0->unk4));
        func_global_asm_80650684(arg0);
        free(arg0);
    }
}

extern s32 D_global_asm_807F6BE0;
extern s32 D_global_asm_807F6BE4;
extern Prop_unk78 *D_global_asm_807F6BE8;
extern u8 D_global_asm_807F6BEC;

typedef struct Struct8064F84C {
    s32 unk0[2];
    s32 unk8;
    u8 padC[0x14 - 0xC];
    s16 unk14;
    u8 unk16;
} Struct8064F84C;

u8 func_global_asm_8064F84C(s16 arg0) {
    Struct8064F84C *temp_s6;
    Struct8064F84C *var_s0;
    s32 var_s1;

    temp_s6 = D_global_asm_807F6000[func_global_asm_80659470((s32) arg0)].unk78;
    D_global_asm_807F6BEC = 0;
    if (temp_s6 != NULL) {
        var_s1 = 0;
        D_global_asm_807F6BE0 = temp_s6->unk0[D_global_asm_807444FC];
        var_s0 = temp_s6;
        D_global_asm_807F6BE4 = temp_s6->unk0[D_global_asm_807444FC ^ 1];
        D_global_asm_807F6BE8 = temp_s6;
        do {
            if (var_s0->unk16 == 1) {
                func_global_asm_8064F954((s32) &var_s0->unk8);
                D_global_asm_807F6BEC = 1;
            }
            var_s1 += 0x14;
            var_s0 = &var_s0->unk14;
        } while (var_s1 != 0xC8);
        func_global_asm_806506E8(temp_s6);
    }
    return D_global_asm_807F6BEC;
}

void func_global_asm_8064F97C(Struct807FDB00 *arg0);

void func_global_asm_8064F954(s32 arg0) {
    func_global_asm_806500E0();
    func_global_asm_8064F97C((Struct807FDB00 *) arg0);
}

void func_global_asm_8064FB64(u8 arg0, s32 arg1, s32 *arg2, void *arg3, s32 arg4);

typedef struct {
    u8 unk0[0x24]; // unknown fields (if any) until func_global_asm_8064FB64 is decompiled
} Struct8064F97C_unk8;

typedef struct {
    u8* unk0; // used
    s32 unk4;
    Struct8064F97C_unk8 unk8[]; // TODO: How many elements?
} Struct8064F97C;

void func_global_asm_8064F97C(Struct807FDB00 *arg0) {
    s16 temp_s4;
    s32 new_var3;
    Prop_unk78 *new_var2;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_v0;
    s32 i;
    Struct8064F97C *var_s0;
    GlobalASMStruct35 *temp_s3;
    u8 *new_var;
  
    temp_s3 = (GlobalASMStruct35 *) arg0->unk0;
    temp_s4 = (temp_s3->unk0 * (sizeof(Struct8064F97C_unk8))) + (sizeof(Struct8064F97C));
    temp_s5 = D_global_asm_807F6BE0;
    temp_s6 = D_global_asm_807F6BE4;
    for (i = 0, var_s0 = &temp_s3->unk3C; i < temp_s3->unk39; i++, var_s0 = ((s8 *) var_s0) + temp_s4) {
        func_global_asm_8064FB64(arg0->unk11, arg0->unk4, &var_s0->unk0, &var_s0->unk8, arg0->unk13);
        new_var3 = &var_s0->unk0[temp_s6];
        if (arg0->unkE == 0) {
            new_var = &var_s0->unk0[temp_s5];
            func_global_asm_8065054C(D_global_asm_807F6BE8, new_var, new_var3);
        } else {
            func_global_asm_806505F0(new_var3);
        }
    }
}

void func_global_asm_8064FA7C(void *arg0, void *arg1) {
    s16 temp_s4;
    s32 temp_s5;
    s32 temp_s6;
    s32 i;
    u8 flag;
    u8 *arg2;
    Struct8064F97C *var_s0;
    GlobalASMStruct35 *temp_s3;

    temp_s3 = *(GlobalASMStruct35 **) arg1;
    temp_s4 = (temp_s3->unk0 * 36) + 8;
    flag = D_global_asm_807444FC;
    temp_s5 = D_global_asm_807F6BE0 = ((s32 *) arg0)[flag ^ 1];
    temp_s6 = D_global_asm_807F6BE4 = ((s32 *) arg0)[(s32)flag];
    var_s0 = &temp_s3->unk3C;
    for (i = 0; i < temp_s3->unk39; i++) {
        arg2 = &var_s0->unk0[temp_s6];
        func_global_asm_8065054C(arg0, &var_s0->unk0[temp_s5], arg2);
        var_s0 = ((s8 *) var_s0) + temp_s4;
    }
}

// Jumptable, matrix stuff, doable
#if 1 // NMDRAFT func_global_asm_8064FB64
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_54150/func_global_asm_8064FB64.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8064FB64(u8 arg0, s32 arg1, s32 *arg2, void *arg3, s32 arg4) {
    s32 spFC;
    f32 spF8;
    f32 spF4;
    f32 spF0;
    f32 spEC;
    f32 spE8;
    f32 spE4;
    f32 spE0;
    f32 spDC;
    f32 spD8;
    f32 temp_f0_167;
    f32 temp_f0_195;
    f32 temp_f0_201;
    f32 temp_f0_207;
    f32 temp_f14_114;
    f32 temp_f14_147;
    f32 temp_f14_72;
    f32 temp_f2_115;
    f32 temp_f2_170;
    f32 temp_f2_186;
    f32 temp_f2_210;
    f32 temp_f2_75;
    f32 temp_f4_107;
    f32 temp_f4_190;
    f32 temp_f8_141;
    f32 var_f16_148;
    f32 var_f16_180;
    f32 var_f18_206;
    f64 temp_f0_116;
    f64 temp_f0_149;
    f64 temp_f0_78;
    s32 temp_t6_57;
    u32 temp_t9_177;
    void *temp_a1_70;
    void *temp_v1_69;

    temp_t6_57 = arg0 & 0xFF;
    temp_v1_69 = arg3 + (temp_t6_57 * 0x24);
    temp_a1_70 = arg3 + (temp_t6_57 * 0x24);
    temp_f14_72 = M2C_FIELD(temp_a1_70, f32 *, 0xC);
    temp_f2_75 = M2C_FIELD(temp_v1_69, f32 *, 0x30) - temp_f14_72;
    temp_f0_78 = (f64) temp_f2_75;
    spF8 = temp_f2_75;
    if (temp_f0_78 < -180.0) {
        spF8 = (f32) (temp_f0_78 + 360.0);
    } else if (temp_f0_78 > 180.0) {
        spF8 = (f32) (temp_f0_78 - 360.0);
    }
    temp_f4_107 = spF8 * M2C_BITWISE(f32, arg1);
    spF8 = temp_f4_107;
    spF8 = temp_f4_107 + temp_f14_72;
    temp_f14_114 = M2C_FIELD(temp_a1_70, f32 *, 0x10);
    temp_f2_115 = M2C_FIELD(temp_v1_69, f32 *, 0x34) - temp_f14_114;
    temp_f0_116 = (f64) temp_f2_115;
    spF4 = temp_f2_115;
    if (temp_f0_116 < -180.0) {
        spF4 = (f32) (temp_f0_116 + 360.0);
    } else if (temp_f0_116 > 180.0) {
        spF4 = (f32) (temp_f0_116 - 360.0);
    }
    temp_f8_141 = spF4 * M2C_BITWISE(f32, arg1);
    spF4 = temp_f8_141;
    spF4 = temp_f8_141 + temp_f14_114;
    temp_f14_147 = M2C_FIELD(temp_a1_70, f32 *, 0x14);
    var_f16_148 = M2C_FIELD(temp_v1_69, f32 *, 0x38) - temp_f14_147;
    temp_f0_149 = (f64) var_f16_148;
    if (temp_f0_149 < -180.0) {
        var_f16_148 = (f32) (temp_f0_149 + 360.0);
    } else if (temp_f0_149 > 180.0) {
        var_f16_148 = (f32) (temp_f0_149 - 360.0);
    }
    temp_f0_167 = M2C_FIELD(temp_a1_70, f32 *, 0x18);
    temp_f2_170 = M2C_FIELD(temp_a1_70, f32 *, 0x1C);
    temp_t9_177 = (u8) arg4 & 0xF;
    var_f16_180 = (var_f16_148 * M2C_BITWISE(f32, arg1)) + temp_f14_147;
    spE8 = ((M2C_FIELD(temp_v1_69, f32 *, 0x40) - temp_f2_170) * M2C_BITWISE(f32, arg1)) + temp_f2_170;
    temp_f2_186 = M2C_FIELD(temp_a1_70, f32 *, 0x20);
    spE4 = M2C_FIELD(temp_v1_69, f32 *, 0x44) - temp_f2_186;
    temp_f4_190 = spE4 * M2C_BITWISE(f32, arg1);
    spE4 = temp_f4_190;
    spE4 = temp_f4_190 + temp_f2_186;
    temp_f0_195 = M2C_FIELD(temp_a1_70, f32 *, 0);
    spE0 = ((M2C_FIELD(temp_v1_69, f32 *, 0x24) - temp_f0_195) * M2C_BITWISE(f32, arg1)) + temp_f0_195;
    temp_f0_201 = M2C_FIELD(temp_a1_70, f32 *, 4);
    spEC = ((M2C_FIELD(temp_v1_69, f32 *, 0x3C) - temp_f0_167) * M2C_BITWISE(f32, arg1)) + temp_f0_167;
    var_f18_206 = ((M2C_FIELD(temp_v1_69, f32 *, 0x28) - temp_f0_201) * M2C_BITWISE(f32, arg1)) + temp_f0_201;
    temp_f0_207 = M2C_FIELD(temp_a1_70, f32 *, 8);
    temp_f2_210 = ((M2C_FIELD(temp_v1_69, f32 *, 0x2C) - temp_f0_207) * M2C_BITWISE(f32, arg1)) + temp_f0_207;
    spD8 = temp_f2_210;
    switch (temp_t9_177) {
    case 1:
        spEC *= (f32) ((f64) (((s32) (u8) arg4 >> 4) & 0xF) * 0.125);
        break;
    case 2:
        spE8 *= (f32) ((f64) (((s32) (u8) arg4 >> 4) & 0xF) * 0.125);
        break;
    case 3:
        spE4 *= (f32) ((f64) (((s32) (u8) arg4 >> 4) & 0xF) * 0.125);
        break;
    case 4:
        spF8 *= (f32) ((f64) (((s32) (u8) arg4 >> 4) & 0xF) * 0.125);
        break;
    case 5:
        spF4 *= (f32) ((f64) (((s32) (u8) arg4 >> 4) & 0xF) * 0.125);
        break;
    case 6:
        var_f16_180 *= (f32) ((f64) (((s32) (u8) arg4 >> 4) & 0xF) * 0.125);
        break;
    case 7:
        spE0 *= (f32) ((f64) (((s32) (u8) arg4 >> 4) & 0xF) * 0.125);
        break;
    case 8:
        var_f18_206 *= (f32) ((f64) (((s32) (u8) arg4 >> 4) & 0xF) * 0.125);
        break;
    case 9:
        spD8 = temp_f2_210 * (f32) ((f64) (((s32) (u8) arg4 >> 4) & 0xF) * 0.125);
        break;
    }
    spDC = var_f18_206;
    spF0 = var_f16_180;
    spFC = D_global_asm_807F6BE0;
    memcpy(&sp7C[0], M2C_FIELD(arg2, s32 *, 4) + D_global_asm_807F6BE0, 0x40U);
    guScaleF((f32 (*)[4]) &sp3C[0], spE0, spDC, spD8);
    guMtxCatF((f32 (*)[4]) &sp7C[0], (f32 (*)[4]) &sp3C[0], (f32 (*)[4]) &sp7C[0]);
    func_global_asm_80612CA0((f32 (*)[4]) &sp3C[0], spF0);
    guMtxCatF((f32 (*)[4]) &sp7C[0], (f32 (*)[4]) &sp3C[0], (f32 (*)[4]) &sp7C[0]);
    func_global_asm_80612C30((f32 (*)[4]) &sp3C[0], spF4);
    guMtxCatF((f32 (*)[4]) &sp7C[0], (f32 (*)[4]) &sp3C[0], (f32 (*)[4]) &sp7C[0]);
    func_global_asm_80612BC0((f32 (*)[4]) &sp3C[0], spF8);
    guMtxCatF((f32 (*)[4]) &sp7C[0], (f32 (*)[4]) &sp3C[0], (f32 (*)[4]) &sp7C[0]);
    guTranslateF((f32 (*)[4]) &sp3C[0], spEC, spE8, spE4);
    guMtxCatF((f32 (*)[4]) &sp7C[0], (f32 (*)[4]) &sp3C[0], (f32 (*)[4]) &sp7C[0]);
    memcpy(&sp3C[0], M2C_FIELD(arg2, s32 *, 4) + spFC + 0x40, 0x40U);
    guMtxCatF((f32 (*)[4]) &sp7C[0], (f32 (*)[4]) &sp3C[0], (f32 (*)[4]) &sp7C[0]);
    guMtxF2L((f32 (*)[4]) &sp7C[0], M2C_FIELD(arg2, s32 *, 0) + spFC);
}
#endif

#if 1 // NMDRAFT func_global_asm_806500E0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_54150/func_global_asm_806500E0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_806500E0(void *arg0) {
    f32 temp_f2_14;
    f32 temp_f2_195;
    f32 temp_f2_82;
    f32 var_f12_43;
    f32 var_f6_20;
    f64 var_f8_56;
    s16 temp_a1_101;
    s16 temp_a1_218;
    s32 temp_a1_205;
    s32 temp_a2_94;
    s32 temp_f8_83;
    s8 temp_a2_215;
    s8 temp_v1_13;
    s8 temp_v1_212;
    s8 temp_v1_266;
    s8 temp_v1_90;
    u32 var_a1_35;
    u8 *temp_v0_12;
    u8 temp_a1_135;
    u8 temp_a1_252;
    u8 temp_a1_70;
    u8 temp_a2_17;
    void *temp_a1_16;

    temp_v0_12 = M2C_FIELD(arg0, u8 **, 0);
    temp_v1_13 = M2C_FIELD(arg0, s8 *, 0x11);
    temp_f2_14 = M2C_FIELD(arg0, f32 *, 4);
    temp_a1_16 = temp_v0_12 + temp_v1_13;
    temp_a2_17 = M2C_FIELD(temp_a1_16, u8 *, 1);
    var_f6_20 = (f32) temp_a2_17;
    if ((s32) temp_a2_17 < 0) {
        var_f6_20 += 4294967296.0f;
    }
    var_a1_35 = 4;
    var_f12_43 = (f32) M2C_FIELD(arg0, s16 *, 0xC) * (f32) ((f64) (var_f6_20 + ((f32) (M2C_FIELD(temp_a1_16, u8 *, 2) - temp_a2_17) * temp_f2_14)) / 300.0);
    if ((u32) D_global_asm_80744478 < 4U) {
        var_a1_35 = D_global_asm_80744478;
    }
    if (M2C_FIELD(arg0, u8 *, 0x12) & 1) {
        var_f8_56 = (f64) var_a1_35;
        if ((s32) var_a1_35 < 0) {
            var_f8_56 += 4294967296.0;
        }
        var_f12_43 = (f32) ((f64) var_f12_43 * (var_f8_56 * 0.5));
    }
    temp_a1_70 = M2C_FIELD(arg0, u8 *, 0xF);
    switch (temp_a1_70) {                           /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f2_14 + var_f12_43);
        temp_f2_82 = M2C_FIELD(arg0, f32 *, 4);
        temp_f8_83 = (s32) temp_f2_82;
        M2C_FIELD(arg0, s8 *, 0x11) = (s8) (temp_v1_13 + temp_f8_83);
        temp_v1_90 = M2C_FIELD(arg0, s8 *, 0x11);
        M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f2_82 - (f32) temp_f8_83);
        temp_a2_94 = *temp_v0_12 - 1;
        if (temp_v1_90 >= temp_a2_94) {
            temp_a1_101 = M2C_FIELD(arg0, s16 *, 0xA);
            M2C_FIELD(arg0, s16 *, 8) = (s16) (M2C_FIELD(arg0, s16 *, 8) + (temp_v1_90 / temp_a2_94));
            if ((M2C_FIELD(arg0, s16 *, 8) >= temp_a1_101) && (temp_a1_101 != -1)) {
                M2C_FIELD(arg0, f32 *, 4) = 1.0f;
                M2C_FIELD(arg0, s8 *, 0xE) = 0;
                M2C_FIELD(arg0, s8 *, 0x11) = (s8) (*temp_v0_12 - 2);
                if (M2C_FIELD(arg0, u8 *, 0x10) == 1) {
                    M2C_FIELD(arg0, u8 *, 0xF) = 1U;
                    return;
                }
            } else {
                temp_a1_135 = M2C_FIELD(arg0, u8 *, 0x10);
                switch (temp_a1_135) {              /* switch 2; irregular */
                case 0:                             /* switch 2 */
                    M2C_FIELD(arg0, s8 *, 0x11) = (s8) (temp_v1_90 % (s32) (*temp_v0_12 - 1));
                    return;
                case 1:                             /* switch 2 */
                    if ((temp_v1_90 / (s32) (*temp_v0_12 - 1)) != 0) {
                        M2C_FIELD(arg0, u8 *, 0xF) = 1U;
                        M2C_FIELD(arg0, s8 *, 0x11) = (s8) (*temp_v0_12 - 2);
                        M2C_FIELD(arg0, f32 *, 4) = 1.0f;
                        return;
                    }
                    break;
                }
            }
        } else {
            return;
        }
        break;
    case 1:                                         /* switch 1 */
        M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f2_14 - var_f12_43);
        temp_f2_195 = M2C_FIELD(arg0, f32 *, 4);
        if ((f64) temp_f2_195 < 0.0) {
            temp_a1_205 = (s32) temp_f2_195 - 1;
            M2C_FIELD(arg0, s8 *, 0x11) = (s8) (M2C_FIELD(arg0, s8 *, 0x11) + temp_a1_205);
            M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f2_195 - (f32) temp_a1_205);
        }
        temp_v1_212 = M2C_FIELD(arg0, s8 *, 0x11);
        temp_a2_215 = -temp_v1_212;
        if (temp_v1_212 < 0) {
            temp_a1_218 = M2C_FIELD(arg0, s16 *, 0xA);
            M2C_FIELD(arg0, s16 *, 8) = (s16) (M2C_FIELD(arg0, s16 *, 8) + (temp_a2_215 / (s32) *temp_v0_12) + 1);
            if ((M2C_FIELD(arg0, s16 *, 8) >= temp_a1_218) && (temp_a1_218 != -1)) {
                if (M2C_FIELD(arg0, u8 *, 0x10) == 1) {
                    M2C_FIELD(arg0, u8 *, 0xF) = 0U;
                }
                M2C_FIELD(arg0, f32 *, 4) = 0.0f;
                M2C_FIELD(arg0, s8 *, 0x11) = 0;
                M2C_FIELD(arg0, s8 *, 0xE) = 0;
                return;
            }
            temp_a1_252 = M2C_FIELD(arg0, u8 *, 0x10);
            switch (temp_a1_252) {                  /* switch 3; irregular */
            case 0:                                 /* switch 3 */
                M2C_FIELD(arg0, s8 *, 0x11) = (s8) (temp_a2_215 % (s32) (*temp_v0_12 - 1));
                temp_v1_266 = M2C_FIELD(arg0, s8 *, 0x11);
                if (temp_v1_266 != 0) {
                    M2C_FIELD(arg0, s8 *, 0x11) = (s8) ((*temp_v0_12 - temp_v1_266) - 1);
                    return;
                }
                break;
            case 1:                                 /* switch 3 */
                if (((temp_a2_215 / (s32) *temp_v0_12) + 1) != 0) {
                    M2C_FIELD(arg0, u8 *, 0xF) = 0U;
                    M2C_FIELD(arg0, s8 *, 0x11) = 0;
                    M2C_FIELD(arg0, f32 *, 4) = 0.0f;
                }
                break;
            }
        }
        break;
    }
}
#endif

typedef struct {
    Prop_unk78* unk0; // Used
    void *unk4; // TODO: Which struct?
    void *unk8; // TODO: Which struct?
    u8 unkC; // Used
    s8 unkD;
    s8 unkE;
    s8 unkF;
} GlobalASMStruct10;

extern GlobalASMStruct10 D_global_asm_807F6960[];

void func_global_asm_8065051C(void) {
    s32 i;
    for (i = 0; i < 0x28; i++) {
        D_global_asm_807F6960[i].unk0 = NULL;
    }
}

void func_global_asm_8065054C(Prop_unk78 *arg0, void *arg1, void *arg2) {
    s32 found = FALSE;
    s32 i = 0;

    while (!found && i < 0x28) {
        if (!D_global_asm_807F6960[i].unk0) {
            found = TRUE;
        } else {
            i++;
        }
    }
    if (found) {
        D_global_asm_807F6960[i].unk0 = arg0;
        D_global_asm_807F6960[i].unk4 = arg1;
        D_global_asm_807F6960[i].unk8 = arg2;
        D_global_asm_807F6960[i].unkC = D_global_asm_807444FC ^ 1;
    } else {
        raiseException(0xB, 0, 0, 0);
    }
}

void func_global_asm_806505F0(Prop_unk78 *arg0) {
    s32 i;
    for (i = 0; i < 0x28; i++) {
        if (D_global_asm_807F6960[i].unk0 && arg0 == D_global_asm_807F6960[i].unk8) {
            D_global_asm_807F6960[i].unk0 = NULL;
        }
    }
}

void func_global_asm_80650684(Prop_unk78 *arg0) {
    s32 i;
    for (i = 0; i < 0x28; i++) {
        if (arg0 == D_global_asm_807F6960[i].unk0) {
            D_global_asm_807F6960[i].unk0 = NULL;
        }
    }
}

void func_global_asm_806506E8(Prop_unk78 *arg0) {
    s32 i;
    for (i = 0; i < 0x28; i++) {
        if (arg0 == D_global_asm_807F6960[i].unk0 && D_global_asm_807F6960[i].unkC == D_global_asm_807444FC) {
            // TODO: Sizeof which struct?
            memcpy(D_global_asm_807F6960[i].unk8, D_global_asm_807F6960[i].unk4, 0x40);
            D_global_asm_807F6960[i].unk0 = NULL;
            D_global_asm_807F6BEC = 1;
        }
    }
}

void func_global_asm_80650794(s16 arg0, s16 arg1, u8 arg2, f32 arg3) {
    Prop_unk78 *temp_v1;
    u8 var_a0;

    temp_v1 = D_global_asm_807F6000[func_global_asm_80659470(arg0)].unk78;
    if (temp_v1 != NULL) {
        var_a0 = 8.0f * arg3;
        if (var_a0 >= 0x10) {
            var_a0 = 0xF;
        }
        temp_v1[arg1 + 1].unk7 = (var_a0 * 0x10) + arg2;
    }
}

void func_global_asm_806508B4(s16 arg0, s16 arg1, s16 arg2) {
    Prop_unk78 *temp_v0;
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[func_global_asm_80659470(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1].unk12 = arg2;
        temp_v1[arg1 + 1].unk2 = 1;
        temp_v1[arg1].unk10 = 0;
    }
}

void func_global_asm_8065092C(s16 arg0, s16 arg1) {
    Prop_unk78 *temp_a0;

    temp_a0 = D_global_asm_807F6000[func_global_asm_80659470(arg0)].unk78;
    if (temp_a0 != 0) {
        // Same as temp_a0[arg1 + 1].unk2 = 0 but matches.
        ((temp_a0 + arg1) + 1)->unk2 = 0;
        func_global_asm_8064FA7C(temp_a0, &temp_a0[arg1].unk8);
    }
}

void func_global_asm_80650998(s16 arg0, s16 arg1) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[func_global_asm_80659470(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1 + 1].unk5 = 0;
        temp_v1[arg1].unkC = 0;
    }
}

void func_global_asm_80650A04(s16 arg0, s16 arg1, s16 arg2) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[func_global_asm_80659470(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1 + 1].unk0 = arg2;
    }
}

s16 func_global_asm_80650A70(s16 arg0, s16 arg1) {
    s16 var_v0;
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[func_global_asm_80659470(arg0)].unk78;
    var_v0 = 0;
    if (temp_v1 != NULL) {
        return temp_v1[arg1 + 1].unk0;
    }
    return var_v0;
}

void func_global_asm_80650AD8(s16 arg0, s16 arg1, s16 arg2, f32 arg3) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[func_global_asm_80659470(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1].unkC = arg3;
        temp_v1[arg1 + 1].unk5 = arg2;
    }
}

void func_global_asm_80650B50(s16 arg0, s16 arg1, s16 arg2) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[func_global_asm_80659470(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1 + 1].unk3 = arg2;
    }
}

void func_global_asm_80650BBC(s16 arg0, s16 arg1, s16 arg2) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[func_global_asm_80659470(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1 + 1].unk4 = arg2;
    }
}

void func_global_asm_80650C28(s16 arg0, s16 arg1, s16 arg2) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[func_global_asm_80659470(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1].unk10 = 0;
        temp_v1[arg1].unk12 = arg2;
    }
}

void func_global_asm_80650C98(s16 arg0, s16 arg1, s16 arg2) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[func_global_asm_80659470(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1 + 1].unk6 = arg2;
    }
}

u8 func_global_asm_80650D04(s16 arg0, s16 arg1) {
    Prop_unk78 *temp_v1;
    s32 var_v0;

    temp_v1 = D_global_asm_807F6000[func_global_asm_80659470(arg0)].unk78;
    if (temp_v1 != NULL) {
        return temp_v1[arg1 + 1].unk2 == 1 ? 1 : 0;
    }
    return 0;
}

void func_global_asm_80650D8C(s16 arg0, s16 arg1, s16 *arg2, f32 *arg3, u8 *arg4) {
    Prop_unk78 *temp_v0;
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[func_global_asm_80659470(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v0 = &temp_v1[arg1];
        *arg3 = temp_v1[arg1].unkC;
        *arg2 = temp_v1[arg1 + 1].unk5;
        *arg4 = temp_v1[arg1 + 1].unk3;
    }
}
