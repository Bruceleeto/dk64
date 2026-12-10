#ifndef HASM_C_H
#define HASM_C_H
// Helpers for the C replacements of handwritten asm (*.hasm.c, gcc builds only).

#include <ultra64.h>

// cvt.w.s with the FCSR default rounding (nearest, ties to even), as the asm
// relies on. Plain C casts truncate (trunc.w.s).
static inline s32 hasm_cvt_w_s(f32 v) {
    s32 i = (s32)v;
    f32 r = v - (f32)i; // exact: |v| < 2^23, or v is already integral

    if (r > 0.5f || (r == 0.5f && (i & 1))) {
        i++;
    } else if (r < -0.5f || (r == -0.5f && (i & 1))) {
        i--;
    }
    return i;
}

// cvt.l.s, same rounding.
static inline s64 hasm_cvt_l_s(f32 v) {
    s64 i = (s64)v;
    f32 r = v - (f32)i; // exact, as above

    if (r > 0.5f || (r == 0.5f && (i & 1))) {
        i++;
    } else if (r < -0.5f || (r == -0.5f && (i & 1))) {
        i--;
    }
    return i;
}

static inline u32 hasm_f32_bits(f32 v) {
    union { f32 f; u32 u; } x;
    x.f = v;
    return x.u;
}

#endif
