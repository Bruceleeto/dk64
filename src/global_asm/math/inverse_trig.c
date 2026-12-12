#include "common.h"

f32 acosApprox(f32 arg0) {
    s16 var_a0;

    if (arg0 >= 1.0f) {
        var_a0 = 0x7FFF;
    } else if (arg0 <= -1.0f) {
        var_a0 = -0x7FFF;
    } else {
        var_a0 = arg0 * 32767.0f;
    }
    return (acosFixed16(var_a0) * M_PIF) / 65535.0f;
}

f32 asinApprox(f32 arg0) {
    s16 phi_a0;

    if (arg0 >= 1.0f) {
        phi_a0 = 0x7FFF;
    } else if (arg0 <= -1.0f) {
        phi_a0 = -0x7FFF;
    } else {
        phi_a0 = arg0 * 32767.0f;
    }
    return (asinFixed16(phi_a0) * M_PIF) / 65535.0f;
}
