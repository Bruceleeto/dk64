// gcc replacement for code_17A10.s (handwritten): polynomial sine/cosine.
// Operation order follows the asm so results are bit-identical.
#ifdef __GNUC__
#include "hasm_c.h"

extern f32 D_global_asm_80757320; // pi/2
extern f32 D_global_asm_80757324;
extern f32 D_global_asm_80757328;
extern f32 D_global_asm_8075732C;
extern f32 D_global_asm_80757330;
extern f32 D_global_asm_80757334; // 1/pi
extern f32 D_global_asm_80757338; // pi, high part
extern f32 D_global_asm_8075733C; // pi, low part
extern f32 D_global_asm_80757340;
extern f32 D_global_asm_80757344;
extern f32 D_global_asm_80757348;
extern f32 D_global_asm_8075734C;

// Classifies |x| by (bits >> 22) & 0x1FF: tiny returns x, |x| < 1.5 uses the
// odd polynomial directly, huge returns 0, otherwise reduce by round(x/pi).
f32 func_global_asm_80612D1C(f32 x) {
    s32 e = ((s32)hasm_f32_bits(x) >> 22) & 0x1FF;
    f32 x2, p, fn;
    s32 n;

    if (e < 0xFF) {
        if (e < 0xE6) {
            return x;
        }
        x2 = x * x;
        p = D_global_asm_80757324 * x2;
        p = D_global_asm_80757328 + p;
        p = p * x2;
        p = D_global_asm_8075732C + p;
        p = p * x2;
        p = D_global_asm_80757330 + p;
        p = p * (x2 * x);
        return p + x;
    }
    if (e >= 0x136) {
        return 0.0f;
    }
    n = hasm_cvt_w_s(D_global_asm_80757334 * x);
    fn = (f32)n;
    x = x - D_global_asm_80757338 * fn;
    x = x - D_global_asm_8075733C * fn;
    x2 = x * x;
    p = D_global_asm_80757340 * x2;
    p = D_global_asm_80757344 + p;
    p = p * x2;
    p = D_global_asm_80757348 + p;
    p = p * x2;
    p = D_global_asm_8075734C + p;
    p = p * x2;
    p = p * x;
    p = p + x;
    if (n & 1) {
        p = -p;
    }
    return p;
}

// cos: adds pi/2 and falls into sin.
f32 func_global_asm_80612D10(f32 x) {
    return func_global_asm_80612D1C(x + D_global_asm_80757320);
}
#endif
