#include "common.h"


#if 1 // NMDRAFT func_global_asm_8065C990
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_61690/func_global_asm_8065C990.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern f32 D_global_asm_807F7EEC;
extern f32 D_global_asm_807F7EF0;
extern f32 D_global_asm_807F7EF4;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x0, 0x4, 0x4, 0x8, 0x8, 0xc, 0xc, 0x10, 0x10, 0x14, 0x14, 0x18, 0x18, 0x1c, 0x1c, 0x20, 0x20, 0x24, 0x24, 0x28, 0x28, 0x2c, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x54], gap at: 0x4. */
void func_global_asm_8065C990(s32 arg0, s32 arg1, s32 arg2, void *arg3, s32 arg38, s32 arg39) {
    f32 temp_f0_225;
    f32 temp_f10_186;
    f32 temp_f12_184;
    f32 temp_f26_100;
    f32 temp_f2_233;
    f32 temp_f6_115;
    f32 temp_f8_102;
    f32 var_f0_52;
    f32 var_f10_195;
    f32 var_f24_39;
    f32 var_f2_54;
    f32 var_f4_61;
    f32 var_f6_119;
    s16 temp_t5_56;
    s16 temp_t6_57;
    s16 temp_t7_58;
    s32 temp_s4_85;
    s32 var_a0_0;
    s32 var_t5_243;
    s32 var_t5_252;
    s32 var_t5_261;
    s64 temp_s0_165;
    s64 temp_s0_71;
    s64 temp_s1_167;
    s64 temp_s1_73;
    s64 temp_s2_168;
    s64 temp_s2_74;
    void *var_t2_59;

    var_a0_0 = arg0;
    var_f24_39 = 255.0f;
loop_1:
    if (var_a0_0 < arg1) {
        var_f0_52 = D_global_asm_807F7EEC;
        var_f2_54 = D_global_asm_807F7EF0;
        temp_t5_56 = M2C_FIELD(var_a0_0, s16 *, 0);
        temp_t6_57 = M2C_FIELD(var_a0_0, s16 *, 2);
        temp_t7_58 = M2C_FIELD(var_a0_0, s16 *, 4);
        var_t2_59 = arg3;
        var_f4_61 = D_global_asm_807F7EF4;
loop_3:
        if (var_t2_59 != ((arg38 * 0x40) + arg3)) {
            if (M2C_FIELD(var_t2_59, u8 *, 0x3E) != 0) {
                temp_s0_71 = temp_t5_56 - M2C_FIELD(var_t2_59, s16 *, 0x38);
                temp_s1_73 = temp_t6_57 - M2C_FIELD(var_t2_59, s16 *, 0x3A);
                temp_s2_74 = temp_t7_58 - M2C_FIELD(var_t2_59, s16 *, 0x3C);
                temp_s4_85 = (temp_s0_71 * temp_s0_71) + (temp_s1_73 * temp_s1_73) + (temp_s2_74 * temp_s2_74);
                if ((M2C_FIELD(var_t2_59, s32 *, 0x18) >= temp_s4_85) && (temp_s4_85 != 0)) {
                    M2C_ERROR(/* unknown instruction: dmtc1 $s4, $f8 */);
                    temp_f26_100 = sqrtf(M2C_ERROR(/* unknown instruction: cvt.s.l $f8, $f8 */));
                    temp_f8_102 = 1.0f / temp_f26_100;
                    temp_f6_115 = ((f32) temp_s0_71 * temp_f8_102 * M2C_FIELD(var_t2_59, f32 *, 0xC)) + ((f32) temp_s1_73 * temp_f8_102 * M2C_FIELD(var_t2_59, f32 *, 0x10)) + ((f32) temp_s2_74 * temp_f8_102 * M2C_FIELD(var_t2_59, f32 *, 0x14));
                    if (temp_f6_115 < M2C_FIELD(var_t2_59, f32 *, 0)) {
                        var_f6_119 = 0.0f;
                    } else {
                        if (temp_f6_115 < M2C_FIELD(var_t2_59, f32 *, 4)) {
                            var_f6_119 = (temp_f6_115 - M2C_FIELD(var_t2_59, f32 *, 0)) * M2C_FIELD(var_t2_59, f32 *, 8);
                        } else {
                            var_f6_119 = 1.0f;
                        }
                        if (!(temp_f26_100 < 300.0f)) {
                            if (temp_f26_100 < 1100.0f) {
                                var_f6_119 *= 1.0f - ((temp_f26_100 - 300.0f) / 800.0f);
                            } else {
                                var_f6_119 = 0.0f;
                            }
                        }
                    }
                    goto block_22;
                }
            } else {
                temp_s0_165 = temp_t5_56 - M2C_FIELD(var_t2_59, s16 *, 0x38);
                temp_s1_167 = temp_t6_57 - M2C_FIELD(var_t2_59, s16 *, 0x3A);
                temp_s2_168 = temp_t7_58 - M2C_FIELD(var_t2_59, s16 *, 0x3C);
                if (M2C_FIELD(var_t2_59, s32 *, 0x18) >= ((temp_s0_165 * temp_s0_165) + (temp_s1_167 * temp_s1_167) + (temp_s2_168 * temp_s2_168))) {
                    M2C_ERROR(/* unknown instruction: dmtc1 $s0, $f10 */);
                    temp_f12_184 = M2C_FIELD(var_t2_59, f32 *, 0x20);
                    temp_f10_186 = sqrtf(M2C_ERROR(/* unknown instruction: cvt.s.l $f10, $f10 */));
                    if (temp_f10_186 < temp_f12_184) {
                        var_f6_119 = 1.0f;
                    } else {
                        var_f10_195 = (temp_f10_186 - temp_f12_184) * M2C_FIELD(var_t2_59, f32 *, 0x1C);
                        if (!(var_f10_195 < 1.0f)) {
                            var_f10_195 = 1.0f;
                        }
                        var_f6_119 = 1.0f - var_f10_195;
                    }
block_22:
                    var_f0_52 += M2C_FIELD(var_t2_59, f32 *, 0x2C) * var_f6_119;
                    var_f2_54 += M2C_FIELD(var_t2_59, f32 *, 0x30) * var_f6_119;
                    var_f4_61 += M2C_FIELD(var_t2_59, f32 *, 0x34) * var_f6_119;
                }
            }
            var_t2_59 += 0x40;
            goto loop_3;
        }
        if (arg39 != 0) {
            var_f24_39 = (f32) M2C_FIELD(var_a0_0, u8 *, 0xC);
        }
        temp_f0_225 = var_f0_52 * var_f24_39;
        if (arg39 != 0) {
            var_f24_39 = (f32) M2C_FIELD(var_a0_0, u8 *, 0xD);
        }
        temp_f2_233 = var_f2_54 * var_f24_39;
        if (arg39 != 0) {
            var_f24_39 = (f32) M2C_FIELD(var_a0_0, u8 *, 0xE);
        }
        var_t5_243 = (s32) temp_f0_225;
        if (var_t5_243 > 0xFF) {
            var_t5_243 = 0xFF;
        }
        M2C_FIELD(var_a0_0, u8 *, 0xC) = (u8) var_t5_243;
        var_t5_252 = (s32) temp_f2_233;
        if (var_t5_252 > 0xFF) {
            var_t5_252 = 0xFF;
        }
        M2C_FIELD(var_a0_0, u8 *, 0xD) = (u8) var_t5_252;
        var_t5_261 = (s32) (var_f4_61 * var_f24_39);
        if (var_t5_261 > 0xFF) {
            var_t5_261 = 0xFF;
        }
        M2C_FIELD(var_a0_0, u8 *, 0xE) = (u8) var_t5_261;
        var_a0_0 += arg2 * 0x10;
        goto loop_1;
    }
}
#endif
