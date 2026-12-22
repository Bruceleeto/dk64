#include "common.h"

f32 powfInt(f32 arg0, s16 arg1) {
    f32 var_f2;
    s16 i;

    var_f2 = 1.0f;
    if (arg1) {
        for (i = 0; i < arg1; i++) {
            var_f2 *= arg0;
        }
    }
    return var_f2;
}

f32 floorLog10(s16 arg0) {
    s16 i = 0;
    while (arg0) {
        arg0 /= 10;
        i++;
    }
    return i - 1;
}

void matrixMakeRotationX(f32 (*arg0)[4], f32 arg1) {
    f32 sp24;
    f32 sp20;

    arg1 *= (MATH_PI_F / 180.0f);
    sp24 = sinApprox(arg1);
    sp20 = cosApprox(arg1);
    guMtxIdentF(arg0);
    arg0[1][2] = sp24;
    arg0[2][1] = -sp24;
    arg0[1][1] = sp20;
    arg0[2][2] = sp20;
}

void matrixMakeRotationY(f32 (*arg0)[4], f32 arg1) {
    f32 sp24;
    f32 sp20;

    arg1 *= (MATH_PI_F / 180.0f);
    sp24 = sinApprox(arg1);
    sp20 = cosApprox(arg1);
    guMtxIdentF(arg0);
    arg0[2][0] = sp24;
    arg0[0][2] = -sp24;
    arg0[0][0] = sp20;
    arg0[2][2] = sp20;
}

void matrixMakeRotationZ(f32 (*arg0)[4], f32 arg1) {
    f32 sp24;
    f32 sp20;

    arg1 *= (MATH_PI_F / 180.0f);
    sp24 = sinApprox(arg1);
    sp20 = cosApprox(arg1);
    guMtxIdentF(arg0);
    arg0[0][1] = sp24;
    arg0[1][0] = -sp24;
    arg0[0][0] = sp20;
    arg0[1][1] = sp20;
}
