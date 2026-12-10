#include "common.h"

// tiny, round float, can't auto decompile
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8070C200)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_110F00/func_global_asm_8070C200.s")
#else
// round.w.s: round to nearest, ties to even (IDO casts truncate)
s32 func_global_asm_8070C200(f32 x) {
    s32 i = (s32)x;
    f32 frac = x - (f32)i;
    if (frac > 0.5f || (frac == 0.5f && (i & 1))) {
        i++;
    } else if (frac < -0.5f || (frac == -0.5f && (i & 1))) {
        i--;
    }
    return i;
}
#endif

void func_global_asm_8070C210(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    func_global_asm_8070CCC4(mf);
    mf[0][0] = arg1;
    mf[1][1] = arg2;
    mf[2][2] = arg3;
    mf[3][3] = 1.0f;
    mf[3][0] = arg4;
    mf[3][1] = arg5;
    mf[3][2] = arg6;
}

void func_global_asm_8070C210(float (*mf)[4], f32, f32, f32, f32, f32, f32);

void func_global_asm_8070C27C(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    f32 sp28[4][4];

    func_global_asm_8070C210(sp28, arg1, arg2, arg3, arg4, arg5, arg6);
    guMtxF2L(sp28, arg0);
}

void func_global_asm_8070C2D8(f32 (*arg0)[4], f32 (*arg1)[4], f32 (*arg2)[4]) {
    f32 r00;
    f32 r01;
    f32 r02;
    f32 r10;
    f32 r11;
    f32 r12;
    f32 r20;
    f32 r21;
    f32 r22;
    f32 r30;
    f32 r31;
    f32 r32;

    r00 = (arg0[0][0] * arg1[0][0]) + (arg0[0][1] * arg1[1][0]) + (arg0[0][2] * arg1[2][0]);
    r01 = (arg0[0][0] * arg1[0][1]) + (arg0[0][1] * arg1[1][1]) + (arg0[0][2] * arg1[2][1]);
    r02 = (arg0[0][0] * arg1[0][2]) + (arg0[0][1] * arg1[1][2]) + (arg0[0][2] * arg1[2][2]);

    r10 = (arg0[1][0] * arg1[0][0]) + (arg0[1][1] * arg1[1][0]) + (arg0[1][2] * arg1[2][0]);
    r11 = (arg0[1][0] * arg1[0][1]) + (arg0[1][1] * arg1[1][1]) + (arg0[1][2] * arg1[2][1]);
    r12 = (arg0[1][0] * arg1[0][2]) + (arg0[1][1] * arg1[1][2]) + (arg0[1][2] * arg1[2][2]);

    r20 = (arg0[2][0] * arg1[0][0]) + (arg0[2][1] * arg1[1][0]) + (arg0[2][2] * arg1[2][0]);
    r21 = (arg0[2][0] * arg1[0][1]) + (arg0[2][1] * arg1[1][1]) + (arg0[2][2] * arg1[2][1]);
    r22 = (arg0[2][0] * arg1[0][2]) + (arg0[2][1] * arg1[1][2]) + (arg0[2][2] * arg1[2][2]);

    r30 = (arg0[3][0] * arg1[0][0]) + (arg0[3][1] * arg1[1][0]) + (arg0[3][2] * arg1[2][0]) + arg1[3][0];
    r31 = (arg0[3][0] * arg1[0][1]) + (arg0[3][1] * arg1[1][1]) + (arg0[3][2] * arg1[2][1]) + arg1[3][1];
    r32 = (arg0[3][0] * arg1[0][2]) + (arg0[3][1] * arg1[1][2]) + (arg0[3][2] * arg1[2][2]) + arg1[3][2];

    arg2[0][0] = r00;
    arg2[1][0] = r10;
    arg2[2][0] = r20;
    arg2[3][0] = r30;
    arg2[0][1] = r01;
    arg2[1][1] = r11;
    arg2[2][1] = r21;
    arg2[3][1] = r31;
    arg2[0][2] = r02;
    arg2[1][2] = r12;
    arg2[2][2] = r22;
    arg2[3][2] = r32;

    arg2[0][3] = 0.0f;
    arg2[1][3] = 0.0f;
    arg2[2][3] = 0.0f;
    arg2[3][3] = 1.0f;
}

void func_global_asm_8070C590(f32 (*arg0)[4], f32 (*arg1)[4], f32 (*arg2)[4]) {
    arg2[0][0] = (arg0[0][0] * arg1[0][0]) + (arg0[0][1] * arg1[1][0]) + (arg0[0][2] * arg1[2][0]);
    arg2[0][1] = (arg0[0][0] * arg1[0][1]) + (arg0[0][1] * arg1[1][1]) + (arg0[0][2] * arg1[2][1]);
    arg2[0][2] = (arg0[0][0] * arg1[0][2]) + (arg0[0][1] * arg1[1][2]) + (arg0[0][2] * arg1[2][2]);

    arg2[1][0] = (arg0[1][0] * arg1[0][0]) + (arg0[1][1] * arg1[1][0]) + (arg0[1][2] * arg1[2][0]);
    arg2[1][1] = (arg0[1][0] * arg1[0][1]) + (arg0[1][1] * arg1[1][1]) + (arg0[1][2] * arg1[2][1]);
    arg2[1][2] = (arg0[1][0] * arg1[0][2]) + (arg0[1][1] * arg1[1][2]) + (arg0[1][2] * arg1[2][2]);

    arg2[2][0] = (arg0[2][0] * arg1[0][0]) + (arg0[2][1] * arg1[1][0]) + (arg0[2][2] * arg1[2][0]);
    arg2[2][1] = (arg0[2][0] * arg1[0][1]) + (arg0[2][1] * arg1[1][1]) + (arg0[2][2] * arg1[2][1]);
    arg2[2][2] = (arg0[2][0] * arg1[0][2]) + (arg0[2][1] * arg1[1][2]) + (arg0[2][2] * arg1[2][2]);

    arg2[3][0] = (arg0[3][0] * arg1[0][0]) + (arg0[3][1] * arg1[1][0]) + (arg0[3][2] * arg1[2][0]) + arg1[3][0];
    arg2[3][1] = (arg0[3][0] * arg1[0][1]) + (arg0[3][1] * arg1[1][1]) + (arg0[3][2] * arg1[2][1]) + arg1[3][1];
    arg2[3][2] = (arg0[3][0] * arg1[0][2]) + (arg0[3][1] * arg1[1][2]) + (arg0[3][2] * arg1[2][2]) + arg1[3][2];

    arg2[0][3] = 0.0f;
    arg2[1][3] = 0.0f;
    arg2[2][3] = 0.0f;
    arg2[3][3] = 1.0f;
}

void func_global_asm_8070C808(float (*mf)[4], f32 *arg1, f32 *arg2, f32 *arg3) {
    f32 x = *arg1;
    f32 y = *arg2;
    f32 z = *arg3;
    f32 r1 = (x * mf[0][0]) + (y * mf[1][0]) + (z * mf[2][0]) + mf[3][0];
    f32 r2 = (x * mf[0][1]) + (y * mf[1][1]) + (z * mf[2][1]) + mf[3][1];
    f32 r3 = (x * mf[0][2]) + (y * mf[1][2]) + (z * mf[2][2]) + mf[3][2];
    *arg1 = r1;
    *arg2 = r2;
    *arg3 = r3;
}

void func_global_asm_8070C89C(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f0;
    f32 temp_f2;

    func_global_asm_8070CCC4(mf);
    temp_f0 = arg2 / arg3;
    temp_f2 = arg1 / arg3;
    mf[1][1] = temp_f2;
    mf[1][2] = temp_f0;
    mf[2][1] = -temp_f0;
    mf[2][2] = temp_f2;
}

void func_global_asm_8070C8F4(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3) {
    f32 phi_f0;
    f32 phi_f2;

    phi_f0 = arg2 / arg3;
    phi_f2 = arg1 / arg3;
    if (arg2 == 0.0) {
        phi_f0 = 0.0f;
    }
    if (arg1 == 0.0) {
        phi_f2 = 0.0f;
    }
    func_global_asm_8070CCC4(mf);
    mf[2][0] = phi_f0;
    mf[0][2] = -phi_f0;
    mf[0][0] = phi_f2;
    mf[2][2] = phi_f2;
}

void func_global_asm_8070C990(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f0;
    f32 temp_f2;

    func_global_asm_8070CCC4(mf);
    temp_f0 = arg2 / arg3;
    temp_f2 = arg1 / arg3;
    mf[0][0] = temp_f2;
    mf[0][1] = temp_f0;
    mf[1][1] = temp_f2;
    mf[1][0] = -temp_f0;
}

void func_global_asm_8070C9E8(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sp18[4][4];

    func_global_asm_8070C89C(sp18, arg1, arg2, arg3);
    guMtxF2L(sp18, arg0);
}

void func_global_asm_8070CA2C(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sp18[4][4];

    func_global_asm_8070C8F4(sp18, arg1, arg2, arg3);
    guMtxF2L(sp18, arg0);
}

void func_global_asm_8070CA70(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sp18[4][4];

    func_global_asm_8070C990(sp18, arg1, arg2, arg3);
    guMtxF2L(sp18, arg0);
}

void func_global_asm_8070CAB4(float (*mf)[4], f32 arg1) {
    f32 temp_f12;
    f32 temp_f0;
    f32 sp24;

    temp_f12 = arg1 * (M_PI / 180);
    temp_f0 = func_global_asm_80612D1C(temp_f12);
    sp24 = func_global_asm_80612D10(temp_f12);
    func_global_asm_8070CCC4(mf);
    mf[1][2] = temp_f0;
    mf[2][1] = -temp_f0;
    mf[1][1] = sp24;
    mf[2][2] = sp24;
}

void func_global_asm_8070CB2C(float (*mf)[4], f32 arg1) {
    f32 temp_f12;
    f32 temp_f0;
    f32 sp24;

    temp_f12 = arg1 * (M_PI / 180);
    temp_f0 = func_global_asm_80612D1C(temp_f12);
    sp24 = func_global_asm_80612D10(temp_f12);
    func_global_asm_8070CCC4(mf);
    mf[2][0] = temp_f0;
    mf[0][2] = -temp_f0;
    mf[0][0] = sp24;
    mf[2][2] = sp24;
}

void func_global_asm_8070CBA4(float (*mf)[4], f32 arg1) {
    f32 temp_f12;
    f32 temp_f0;
    f32 sp24;

    temp_f12 = arg1 * (M_PI / 180);
    temp_f0 = func_global_asm_80612D1C(temp_f12);
    sp24 = func_global_asm_80612D10(temp_f12);
    func_global_asm_8070CCC4(mf);
    mf[0][1] = temp_f0;
    mf[1][0] = -temp_f0;
    mf[0][0] = sp24;
    mf[1][1] = sp24;
}

void func_global_asm_8070CC1C(Mtx *arg0, f32 arg1) {
    f32 sp18[4][4];

    func_global_asm_8070CAB4(sp18, arg1);
    guMtxF2L(sp18, arg0);
}

void func_global_asm_8070CC54(Mtx *arg0, f32 arg1) {
    f32 sp18[4][4];

    func_global_asm_8070CB2C(sp18, arg1);
    guMtxF2L(sp18, arg0);
}

void func_global_asm_8070CC8C(Mtx *arg0, f32 arg1) {
    f32 sp18[4][4];

    func_global_asm_8070CBA4(sp18, arg1);
    guMtxF2L(sp18, arg0);
}

void func_global_asm_8070CCC4(float (*mf)[4]) {
    mf[0][0] = 1.0f;
    mf[1][0] = 0.0f;
    mf[2][0] = 0.0f;
    mf[3][0] = 0.0f;
    mf[0][1] = 0.0f;
    mf[1][1] = 1.0f;
    mf[2][1] = 0.0f;
    mf[3][1] = 0.0f;
    mf[0][2] = 0.0f;
    mf[1][2] = 0.0f;
    mf[2][2] = 1.0f;
    mf[3][2] = 0.0f;
    mf[0][3] = 0.0f;
    mf[1][3] = 0.0f;
    mf[2][3] = 0.0f;
    mf[3][3] = 1.0f;
}

void func_global_asm_8070CD14(Mtx *arg0) {
    f32 sp18[4][4];

    func_global_asm_8070CCC4(sp18);
    guMtxF2L(sp18, arg0);
}

void func_global_asm_8070CD44(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3) {
    func_global_asm_8070CCC4(mf);
    mf[3][0] = arg1;
    mf[3][1] = arg2;
    mf[3][2] = arg3;
}

void func_global_asm_8070CD8C(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sp18[4][4];

    func_global_asm_8070CD44(sp18, arg1, arg2, arg3);
    guMtxF2L(sp18, arg0);
}

// close, fiddly
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8070CDD0)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_110F00/func_global_asm_8070CDD0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8070CDD0(f32 (*arg0)[4], f32 (*arg1)[4], f32 arg2, f32 arg3, f32 arg4) {
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 temp_f0_67;
    f32 temp_f12_79;
    f32 temp_f14_57;
    f32 temp_f16_56;
    f32 temp_f16_89;
    f32 temp_f18_61;
    f32 temp_f20_59;
    f32 temp_f6_78;
    f32 temp_f8_90;
    f32 var_f12_35;
    f32 var_f14_30;
    f32 var_f16_31;
    f32 var_f18_32;
    f32 var_f20_29;

    if ((arg2 == 0.0f) && (arg4 == 0.0f)) {
        if (arg3 == 0.0f) {
            func_global_asm_8070CCC4(arg0);
            func_global_asm_8070CCC4(arg1);
            return;
        }
        var_f20_29 = -1.0f;
        var_f14_30 = 0.0f;
        var_f16_31 = 0.0f;
        var_f18_32 = 0.0f;
        sp34 = 0.0f;
        sp2C = 0.0f;
        var_f12_35 = 1.0f;
        sp30 = 1.0f;
        goto block_6;
    }
    temp_f16_56 = (f32) (1.0 / (f64) sqrtf((arg2 * arg2) + (arg3 * arg3) + (arg4 * arg4)));
    temp_f14_57 = arg2 * temp_f16_56;
    temp_f20_59 = arg3 * temp_f16_56;
    temp_f18_61 = arg4 * temp_f16_56;
    arg2 = temp_f14_57;
    arg4 = temp_f18_61;
    temp_f0_67 = sqrtf((temp_f14_57 * temp_f14_57) + (temp_f18_61 * temp_f18_61));
    sp3C = temp_f0_67;
    temp_f6_78 = -arg4;
    temp_f12_79 = -arg2;
    sp28 = temp_f6_78;
    sp44 = temp_f12_79;
    var_f18_32 = sp3C;
    sp2C = temp_f6_78;
    temp_f16_89 = (f32) (1.0 / (f64) temp_f0_67);
    temp_f8_90 = temp_f6_78 * temp_f16_89;
    var_f16_31 = sp44;
    sp20 = temp_f8_90;
    sp4C = temp_f8_90;
    var_f12_35 = temp_f8_90;
    sp24 = temp_f12_79 * temp_f16_89;
    sp48 = temp_f20_59 * sp24;
    var_f14_30 = sp48;
    sp38 = -temp_f20_59;
    sp34 = -sp24;
    var_f20_29 = sp38;
    sp30 = temp_f20_59 * temp_f8_90;
block_6:
    arg0[0][0] = var_f12_35;
    M2C_FIELD(arg0, f32 *, 0x10) = var_f14_30;
    M2C_FIELD(arg0, f32 *, 0x20) = var_f16_31;
    M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    arg0[0][1] = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x14) = var_f18_32;
    M2C_FIELD(arg0, f32 *, 0x24) = var_f20_29;
    M2C_FIELD(arg0, f32 *, 0x34) = 0.0f;
    arg0[0][2] = sp34;
    M2C_FIELD(arg0, f32 *, 0x18) = sp30;
    M2C_FIELD(arg0, f32 *, 0x38) = 0.0f;
    arg0[0][3] = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x1C) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x2C) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x3C) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x28) = sp2C;
    arg1[0][0] = var_f12_35;
    M2C_FIELD(arg1, f32 *, 0x10) = 0.0f;
    M2C_FIELD(arg1, f32 *, 0x30) = 0.0f;
    arg1[0][1] = var_f14_30;
    M2C_FIELD(arg1, f32 *, 0x14) = var_f18_32;
    M2C_FIELD(arg1, f32 *, 0x20) = sp34;
    M2C_FIELD(arg1, f32 *, 0x34) = 0.0f;
    arg1[0][2] = var_f16_31;
    M2C_FIELD(arg1, f32 *, 0x18) = var_f20_29;
    M2C_FIELD(arg1, f32 *, 0x24) = sp30;
    M2C_FIELD(arg1, f32 *, 0x38) = 0.0f;
    arg1[0][3] = 0.0f;
    M2C_FIELD(arg1, f32 *, 0x1C) = 0.0f;
    M2C_FIELD(arg1, f32 *, 0x2C) = 0.0f;
    M2C_FIELD(arg1, f32 *, 0x3C) = 1.0f;
    M2C_FIELD(arg1, f32 *, 0x28) = sp2C;
}
#endif

/*
void func_global_asm_8070CDD0(f32 (*arg0)[4], f32 (*arg1)[4], f32 arg2, f32 arg3, f32 arg4) {
    f32 sp30;
    f32 sp2C;
    f32 sp24;
    f32 temp_f0;
    f32 temp_f16;
    f32 temp_f16_2;
    f32 temp_f20;
    f32 temp_f8;
    f32 phi_f12;
    f32 phi_f14;
    f32 phi_f16;
    f32 phi_f18;
    f32 phi_f20;

    if ((arg2 == 0.0f) && (arg4 == 0.0f)) {
        if (arg3 == 0.0f) {
            func_global_asm_8070CCC4(arg0);
            func_global_asm_8070CCC4(arg1);
            return;
        }
        sp24 = 0.0f;
        sp2C = 0.0f;
        sp30 = 1.0f;
        phi_f12 = 1.0f;
        phi_f14 = 0.0f;
        phi_f16 = 0.0f;
        phi_f18 = 0.0f;
        phi_f20 = -1.0f;
    } else {
        temp_f16 = 1.0 / sqrtf(arg2 * arg2 + (arg3 * arg3) + (arg4 * arg4));
        temp_f20 = arg3 * temp_f16;
        arg2 *= temp_f16;
        arg4 *= temp_f16;
        temp_f0 = sqrtf((arg2 * arg2) + (arg4 * arg4));
        temp_f16_2 = 1.0 / temp_f0;
        temp_f8 = -arg4 * temp_f16_2;
        sp24 = -arg2 * temp_f16_2;
        sp2C = -arg4;
        sp30 = temp_f20 * temp_f8;
        phi_f12 = temp_f8;
        phi_f14 = temp_f20 * sp24;
        phi_f16 = -arg2;
        phi_f18 = temp_f0;
        phi_f20 = -temp_f20;
    }

    // Setup matrix 1
    arg0[0][0] = phi_f12;
    arg0[1][0] = phi_f14;
    arg0[2][0] = phi_f16;
    arg0[3][0] = 0.0f;
    arg0[0][1] = 0.0f;
    arg0[1][1] = phi_f18;
    arg0[2][1] = phi_f20;
    arg0[3][1] = 0.0f;
    arg0[0][2] = -sp24;
    arg0[1][2] = sp30;
    arg0[3][2] = 0.0f;
    arg0[0][3] = 0.0f;
    arg0[1][3] = 0.0f;
    arg0[2][3] = 0.0f;
    arg0[3][3] = 1.0f;
    arg0[2][2] = sp2C;

    // Setup matrix 2
    arg1[0][0] = phi_f12;
    arg1[1][0] = 0.0f;
    arg1[3][0] = 0.0f;
    arg1[0][1] = phi_f14;
    arg1[1][1] = phi_f18;
    arg1[2][0] = -sp24;
    arg1[3][1] = 0.0f;
    arg1[0][2] = phi_f16;
    arg1[1][2] = phi_f20;
    arg1[2][1] = sp30;
    arg1[3][2] = 0.0f;
    arg1[0][3] = 0.0f;
    arg1[1][3] = 0.0f;
    arg1[2][3] = 0.0f;
    arg1[3][3] = 1.0f;
    arg1[2][2] = sp2C;
}
*/

void func_global_asm_8070D020(Mtx *arg0, Mtx *arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 sp60[4][4];
    f32 sp20[4][4];

    func_global_asm_8070CDD0(sp60, sp20, arg2, arg3, arg4);
    guMtxF2L(sp60, arg0);
    guMtxF2L(sp20, arg1);
}

// TODO: It's going to be very similar to func_global_asm_8070CDD0, better match that one first to get familiar with what it's doing
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8070D07C)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_110F00/func_global_asm_8070D07C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8070D07C(f32 (*mf)[4], f32 (*mf2)[4], f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 temp_f0_70;
    f32 temp_f14_60;
    f32 temp_f16_59;
    f32 temp_f16_89;
    f32 temp_f18_64;
    f32 temp_f20_62;
    f32 var_f14_37;
    f32 var_f16_30;
    f32 var_f18_38;
    f32 var_f22_40;
    f32 var_f24_34;
    f32 var_f26_35;
    f32 var_f28_36;
    f32 var_f30_33;
    f64 temp_f4_77;

    if ((arg2 == 0.0f) && (arg4 == 0.0f)) {
        if (arg3 == 0.0f) {
            func_global_asm_8070CCC4(mf);
            func_global_asm_8070CCC4(mf2);
            return;
        }
        var_f16_30 = 1.0f;
        var_f30_33 = -1.0f;
        var_f24_34 = 0.0f;
        var_f26_35 = 0.0f;
        var_f28_36 = 0.0f;
        var_f14_37 = 0.0f;
        var_f18_38 = 0.0f;
        var_f22_40 = 1.0f;
        goto block_6;
    }
    temp_f16_59 = (f32) (1.0 / (f64) sqrtf((arg2 * arg2) + (arg3 * arg3) + (arg4 * arg4)));
    temp_f14_60 = arg2 * temp_f16_59;
    temp_f20_62 = arg3 * temp_f16_59;
    temp_f18_64 = arg4 * temp_f16_59;
    arg2 = temp_f14_60;
    arg4 = temp_f18_64;
    temp_f0_70 = sqrtf((temp_f14_60 * temp_f14_60) + (temp_f18_64 * temp_f18_64));
    temp_f4_77 = 1.0 / (f64) temp_f0_70;
    var_f26_35 = -arg2;
    sp50 = -arg4;
    var_f18_38 = sp50;
    var_f28_36 = temp_f0_70;
    var_f30_33 = -temp_f20_62;
    sp54 = var_f18_38;
    temp_f16_89 = (f32) temp_f4_77;
    var_f22_40 = var_f18_38 * temp_f16_89;
    sp48 = var_f22_40;
    sp4C = var_f26_35 * temp_f16_89;
    var_f24_34 = temp_f20_62 * sp4C;
    var_f14_37 = -sp4C;
    sp5C = var_f14_37;
    sp58 = temp_f20_62 * var_f22_40;
    var_f16_30 = sp58;
block_6:
    mf[0][0] = var_f22_40;
    M2C_FIELD(mf, f32 *, 0x30) = (f32) -arg5;
    M2C_FIELD(mf, f32 *, 0x10) = var_f24_34;
    M2C_FIELD(mf, f32 *, 0x20) = var_f26_35;
    M2C_FIELD(mf, f32 *, 0x34) = (f32) -arg6;
    mf[0][1] = 0.0f;
    M2C_FIELD(mf, f32 *, 0x14) = var_f28_36;
    M2C_FIELD(mf, f32 *, 0x24) = var_f30_33;
    mf[0][2] = var_f14_37;
    M2C_FIELD(mf, f32 *, 0x18) = var_f16_30;
    M2C_FIELD(mf, f32 *, 0x28) = var_f18_38;
    mf[0][3] = 0.0f;
    M2C_FIELD(mf, f32 *, 0x3C) = 1.0f;
    M2C_FIELD(mf, f32 *, 0x1C) = 0.0f;
    M2C_FIELD(mf, f32 *, 0x2C) = 0.0f;
    M2C_FIELD(mf, f32 *, 0x38) = (f32) -arg7;
    mf2[0][0] = var_f22_40;
    M2C_FIELD(mf2, f32 *, 0x30) = (f32) ((arg5 * var_f22_40) + (arg7 * var_f14_37));
    M2C_FIELD(mf2, f32 *, 0x10) = 0.0f;
    M2C_FIELD(mf2, f32 *, 0x20) = var_f14_37;
    mf2[0][1] = var_f24_34;
    M2C_FIELD(mf2, f32 *, 0x14) = var_f28_36;
    M2C_FIELD(mf2, f32 *, 0x24) = var_f16_30;
    M2C_FIELD(mf2, f32 *, 0x34) = (f32) ((arg5 * var_f24_34) + (arg6 * var_f28_36) + (arg7 * var_f16_30));
    mf2[0][2] = var_f26_35;
    M2C_FIELD(mf2, f32 *, 0x18) = var_f30_33;
    M2C_FIELD(mf2, f32 *, 0x28) = var_f18_38;
    mf2[0][3] = 0.0f;
    M2C_FIELD(mf2, f32 *, 0x1C) = 0.0f;
    M2C_FIELD(mf2, f32 *, 0x3C) = 1.0f;
    M2C_FIELD(mf2, f32 *, 0x38) = (f32) ((arg5 * var_f26_35) + (arg6 * var_f30_33) + (arg7 * var_f18_38));
    M2C_FIELD(mf2, f32 *, 0x2C) = 0.0f;
}
#endif

void func_global_asm_8070D300(Mtx *arg0, Mtx *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    f32 sp68[4][4];
    f32 sp28[4][4];

    func_global_asm_8070D07C(sp68, sp28, arg2, arg3, arg4, arg5, arg6, arg7);
    guMtxF2L(sp68, arg0);
    guMtxF2L(sp28, arg1);
}
