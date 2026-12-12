#include "common.h"

extern u32 D_global_asm_80746A40;

u32 randomLcgNext(void) {
    s64 sp18;
    s64 temp_v0;

    sp18 = D_global_asm_80746A40;
    temp_v0 = (sp18 * 0x01DF5E0D) + 1;
    D_global_asm_80746A40 = temp_v0 & 0xFFFFFFFF;
    return D_global_asm_80746A40;
}

void setRandomSeed(s32 arg0) {
    D_global_asm_80746A40 = arg0;
}

f32 randomFloat(void) {
    return randomLcgNext() * 2.3283064e-10f;
}

s32 rand(void) {
    return randomLcgNext() & 0x7FFFFFFF;
}

void mathNudgeCoords(f32 arg0, f32 arg1, f32 *arg2, f32 *arg3) {
    if ((*arg2 - arg0 < 0.25) && (*arg2 - arg0 >= 0.0)) {
        *arg2 += 0.125;
    }
    if ((*arg3 - arg1 < 0.25) && (*arg3 - arg1 >= 0.0)) {
        *arg3 += 0.125;
    }
    if ((*arg2 - arg0 > -0.25) && (*arg2 - arg0 <= 0.0)) {
        *arg2 -= 0.125;
    }
    if ((*arg3 - arg1 > -0.25) && (*arg3 - arg1 <= 0.0)) {
        *arg3 -= 0.125;
    }
}

f32 mathAtan2(f32 arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f12;
    f32 var_f2;

    if (arg0 == 0.0f) {
        var_f2 = arg1 >= 0.0f ? 0.0f : 3.141592741f;
    } else if (arg1 == 0.0f) {
        var_f2 = arg0 > 0.0f ? 1.570796371f : 4.712388992f;
    } else {
        temp_f0 = sqrtf((arg0 * arg0) + (arg1 * arg1));
        if (arg1 < arg0) {
            var_f2 = acosApprox(arg1 / temp_f0);
            if (arg0 < 0.0f) {
                var_f2 = MATH_2PI_F - var_f2;
            }
        } else {
            temp_f12 = 1.570796371f - acosApprox(arg0 / temp_f0);
            var_f2 = temp_f12;
            if (arg1 < 0.0f) {
                var_f2 = 3.141592741f - temp_f12;
            }
            if (var_f2 < 0.0f) {
                var_f2 += MATH_2PI_F;
            }
        }
    }
    return var_f2;
}
