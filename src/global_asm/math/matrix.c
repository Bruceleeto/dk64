#include "common.h"

// tiny, round float, can't auto decompile
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8070C200)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/math/matrix/func_global_asm_8070C200.s")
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

void mtxScaleTranslateF(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    mtxIdentityF(mf);
    mf[0][0] = arg1;
    mf[1][1] = arg2;
    mf[2][2] = arg3;
    mf[3][3] = 1.0f;
    mf[3][0] = arg4;
    mf[3][1] = arg5;
    mf[3][2] = arg6;
}

void mtxScaleTranslateF(float (*mf)[4], f32, f32, f32, f32, f32, f32);

void mtxScaleTranslateL(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    f32 sp28[4][4];

    mtxScaleTranslateF(sp28, arg1, arg2, arg3, arg4, arg5, arg6);
    guMtxF2L(sp28, arg0);
}

void mtxMulAffineAliasSafeF(f32 (*arg0)[4], f32 (*arg1)[4], f32 (*arg2)[4]) {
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

void mtxMulAffineF(f32 (*arg0)[4], f32 (*arg1)[4], f32 (*arg2)[4]) {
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

void mtxTransformPointF(float (*mf)[4], f32 *arg1, f32 *arg2, f32 *arg3) {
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

void mtxRotateXRatioF(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f0;
    f32 temp_f2;

    mtxIdentityF(mf);
    temp_f0 = arg2 / arg3;
    temp_f2 = arg1 / arg3;
    mf[1][1] = temp_f2;
    mf[1][2] = temp_f0;
    mf[2][1] = -temp_f0;
    mf[2][2] = temp_f2;
}

void mtxRotateYRatioF(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3) {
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
    mtxIdentityF(mf);
    mf[2][0] = phi_f0;
    mf[0][2] = -phi_f0;
    mf[0][0] = phi_f2;
    mf[2][2] = phi_f2;
}

void mtxRotateZRatioF(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f0;
    f32 temp_f2;

    mtxIdentityF(mf);
    temp_f0 = arg2 / arg3;
    temp_f2 = arg1 / arg3;
    mf[0][0] = temp_f2;
    mf[0][1] = temp_f0;
    mf[1][1] = temp_f2;
    mf[1][0] = -temp_f0;
}

void mtxRotateXRatioL(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sp18[4][4];

    mtxRotateXRatioF(sp18, arg1, arg2, arg3);
    guMtxF2L(sp18, arg0);
}

void mtxRotateYRatioL(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sp18[4][4];

    mtxRotateYRatioF(sp18, arg1, arg2, arg3);
    guMtxF2L(sp18, arg0);
}

void mtxRotateZRatioL(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sp18[4][4];

    mtxRotateZRatioF(sp18, arg1, arg2, arg3);
    guMtxF2L(sp18, arg0);
}

void mtxRotateXDegF(float (*mf)[4], f32 arg1) {
    f32 temp_f12;
    f32 temp_f0;
    f32 sp24;

    temp_f12 = arg1 * (M_PI / 180);
    temp_f0 = sinApprox(temp_f12);
    sp24 = cosApprox(temp_f12);
    mtxIdentityF(mf);
    mf[1][2] = temp_f0;
    mf[2][1] = -temp_f0;
    mf[1][1] = sp24;
    mf[2][2] = sp24;
}

void mtxRotateYDegF(float (*mf)[4], f32 arg1) {
    f32 temp_f12;
    f32 temp_f0;
    f32 sp24;

    temp_f12 = arg1 * (M_PI / 180);
    temp_f0 = sinApprox(temp_f12);
    sp24 = cosApprox(temp_f12);
    mtxIdentityF(mf);
    mf[2][0] = temp_f0;
    mf[0][2] = -temp_f0;
    mf[0][0] = sp24;
    mf[2][2] = sp24;
}

void mtxRotateZDegF(float (*mf)[4], f32 arg1) {
    f32 temp_f12;
    f32 temp_f0;
    f32 sp24;

    temp_f12 = arg1 * (M_PI / 180);
    temp_f0 = sinApprox(temp_f12);
    sp24 = cosApprox(temp_f12);
    mtxIdentityF(mf);
    mf[0][1] = temp_f0;
    mf[1][0] = -temp_f0;
    mf[0][0] = sp24;
    mf[1][1] = sp24;
}

void mtxRotateXDegL(Mtx *arg0, f32 arg1) {
    f32 sp18[4][4];

    mtxRotateXDegF(sp18, arg1);
    guMtxF2L(sp18, arg0);
}

void mtxRotateYDegL(Mtx *arg0, f32 arg1) {
    f32 sp18[4][4];

    mtxRotateYDegF(sp18, arg1);
    guMtxF2L(sp18, arg0);
}

void mtxRotateZDegL(Mtx *arg0, f32 arg1) {
    f32 sp18[4][4];

    mtxRotateZDegF(sp18, arg1);
    guMtxF2L(sp18, arg0);
}

void mtxIdentityF(float (*mf)[4]) {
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

void mtxIdentityL(Mtx *arg0) {
    f32 sp18[4][4];

    mtxIdentityF(sp18);
    guMtxF2L(sp18, arg0);
}

void mtxTranslateF(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3) {
    mtxIdentityF(mf);
    mf[3][0] = arg1;
    mf[3][1] = arg2;
    mf[3][2] = arg3;
}

void mtxTranslateL(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sp18[4][4];

    mtxTranslateF(sp18, arg1, arg2, arg3);
    guMtxF2L(sp18, arg0);
}

// close, fiddly
#if !defined(NONMATCHING) || defined(NMOFF_mtxLookDirF)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/math/matrix/mtxLookDirF.s")
#else
// C: imported/global_asm/mtxLookDirF.c (tools/import_fn.py)
#endif

/*
void mtxLookDirF(f32 (*arg0)[4], f32 (*arg1)[4], f32 arg2, f32 arg3, f32 arg4) {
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
            mtxIdentityF(arg0);
            mtxIdentityF(arg1);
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

void mtxLookDirL(Mtx *arg0, Mtx *arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 sp60[4][4];
    f32 sp20[4][4];

    mtxLookDirF(sp60, sp20, arg2, arg3, arg4);
    guMtxF2L(sp60, arg0);
    guMtxF2L(sp20, arg1);
}

// TODO: It's going to be very similar to mtxLookDirF, better match that one first to get familiar with what it's doing
#if !defined(NONMATCHING) || defined(NMOFF_mtxLookDirPosF)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/math/matrix/mtxLookDirPosF.s")
#else
// C: imported/global_asm/mtxLookDirPosF.c (tools/import_fn.py)
#endif

void mtxLookDirPosL(Mtx *arg0, Mtx *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    f32 sp68[4][4];
    f32 sp28[4][4];

    mtxLookDirPosF(sp68, sp28, arg2, arg3, arg4, arg5, arg6, arg7);
    guMtxF2L(sp68, arg0);
    guMtxF2L(sp28, arg1);
}
