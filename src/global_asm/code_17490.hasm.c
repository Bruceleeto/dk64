// gcc replacement for code_17490.s (handwritten): table sine/cosine/tangent.
// Angles are 12-bit (0x1000 = full turn); D_global_asm_8061ACA0 is a quarter-wave
// sine table with 0x200 entries at half the angle resolution.
#ifdef __GNUC__
#include <ultra64.h>

extern f32 D_global_asm_8061ACA0[];

f32 func_global_asm_80612794(s16 arg0) {
    s32 a = arg0;
    u32 i = a & 0x3FF;
    f32 f;

    if (a & 0x400) {
        i = 0x400 - i;
    }
    f = D_global_asm_8061ACA0[i >> 1];
    if (a & 1) {
        f = (f + D_global_asm_8061ACA0[(i >> 1) + 1]) * 0.5f;
    }
    if (a & 0x800) {
        f = 0.0f - f;
    }
    return f;
}

f32 func_global_asm_80612790(s16 arg0) {
    // The asm adds 0x400 to the full register; only the low 12 bits matter.
    return func_global_asm_80612794((s16)(arg0 + 0x400));
}

f32 func_global_asm_80612800(s16 arg0) {
    return func_global_asm_80612794(arg0) / func_global_asm_80612790(arg0);
}
#endif
