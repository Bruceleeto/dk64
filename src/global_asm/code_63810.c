#include "common.h"

extern s16 D_global_asm_80748A84;

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 unk16;
    u8 unk17;
    u8 unk18;
    u8 unk19;
    s16 unk1A;
} GlobalASMStruct51;

extern GlobalASMStruct51 D_global_asm_807F9070[];

extern s32 D_global_asm_807FBB68;

// needs ctx from this file for GlobalASMStruct51
#if 1 // NMDRAFT func_global_asm_8065EB10
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63810/func_global_asm_8065EB10.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_80748430;

void func_global_asm_8065EB10(u8 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4, s16 arg5, f32 arg6, s16 arg7) {
    GlobalASMStruct51 *temp_t0_162;
    GlobalASMStruct51 *var_v0_35;
    f32 temp_f0_121;
    f32 temp_f18_148;
    f32 temp_f2_167;
    f32 var_f16_135;
    f32 var_f8_171;
    f32 var_f8_222;
    f32 var_f8_276;
    f64 temp_f2_126;
    s16 temp_t1_321;
    s16 temp_t3_52;
    s16 temp_t4_111;
    s16 temp_t8_97;
    s16 var_s0_92;
    s16 var_t4_61;
    s32 temp_hi_75;
    s32 temp_t0_106;
    s32 temp_t8_26;
    s32 var_t0_33;
    s32 var_t0_93;
    s32 var_t1_112;
    s32 var_t1_53;
    s32 var_t2_54;
    u8 temp_a0_267;
    u8 temp_t2_151;
    u8 temp_t3_213;
    void *temp_a0_95;
    void *temp_a3_133;
    void *temp_v0_110;
    void *var_v0_60;
    void *var_v0_96;

    temp_t8_26 = (arg0 - 1) & 0xFF;
    if (D_global_asm_80748A84 != 0x1E) {
        var_t0_33 = 0;
        if (D_global_asm_80748A84 > 0) {
            var_v0_35 = D_global_asm_807F9070;
loop_3:
            var_t0_33 += 1;
            if (arg1 != *var_v0_35) {
                var_v0_35 += 0x1C;
                if (var_t0_33 >= D_global_asm_80748A84) {
                    goto block_6;
                }
                goto loop_3;
            }
        } else {
block_6:
            temp_t3_52 = M2C_FIELD(((temp_t8_26 * 0x3C) + &D_global_asm_80748430), s16 *, 0xA);
            var_t1_53 = 0;
            var_t2_54 = 0;
            if (temp_t3_52 != 0) {
                var_v0_60 = (temp_t8_26 * 0x3C) + &D_global_asm_80748430;
                var_t4_61 = M2C_FIELD(var_v0_60, s16 *, 0xA);
                do {
                    var_t1_53 += var_t4_61;
                    var_t4_61 = M2C_FIELD(var_v0_60, s16 *, 0x16);
                    var_t2_54 = (var_t2_54 + 1) & 0xFF;
                    var_v0_60 += 0xC;
                } while (var_t4_61 != 0);
            }
            temp_hi_75 = (s32) (arg1 + object_timer) % var_t1_53;
            var_s0_92 = temp_t3_52;
            var_t0_93 = 1;
            temp_a0_95 = (temp_t8_26 * 0x3C) + &D_global_asm_80748430;
            if (temp_hi_75 >= temp_t3_52) {
                var_v0_96 = temp_a0_95 + 0xC;
                do {
                    temp_t8_97 = M2C_FIELD(var_v0_96, s16 *, 0xA);
                    var_t0_93 += 1;
                    var_v0_96 += 0xC;
                    var_s0_92 += temp_t8_97;
                } while (temp_hi_75 >= var_s0_92);
            }
            temp_t0_106 = var_t0_93 - 1;
            temp_v0_110 = temp_a0_95 + (temp_t0_106 * 0xC);
            temp_t4_111 = M2C_FIELD(temp_v0_110, s16 *, 0xA);
            var_t1_112 = temp_t0_106 + 1;
            temp_f0_121 = (f32) (temp_hi_75 - (var_s0_92 - temp_t4_111)) / (f32) temp_t4_111;
            if (var_t1_112 == var_t2_54) {
                var_t1_112 = 0;
            }
            temp_f2_126 = (f64) arg6;
            temp_a3_133 = temp_a0_95 + (var_t1_112 * 0xC);
            if (temp_f2_126 < 0.8) {
                var_f16_135 = 1.0f;
            } else {
                var_f16_135 = (f32) (1.0 - ((temp_f2_126 - 0.8) / 0.19999999999999996));
            }
            temp_f18_148 = M2C_FIELD(temp_v0_110, f32 *, 0);
            temp_t2_151 = M2C_FIELD(temp_v0_110, u8 *, 4);
            temp_t0_162 = &D_global_asm_807F9070[D_global_asm_80748A84];
            temp_f2_167 = (((M2C_FIELD(temp_a3_133, f32 *, 0) - temp_f18_148) * temp_f0_121) + temp_f18_148) * var_f16_135;
            var_f8_171 = (f32) temp_t2_151;
            if ((s32) temp_t2_151 < 0) {
                var_f8_171 += 4294967296.0f;
            }
            temp_t3_213 = M2C_FIELD(temp_v0_110, u8 *, 5);
            temp_t0_162->unk16 = (u8) (u32) ((((f32) (M2C_FIELD(temp_a3_133, u8 *, 4) - temp_t2_151) * temp_f0_121) + var_f8_171) * temp_f2_167);
            var_f8_222 = (f32) temp_t3_213;
            if ((s32) temp_t3_213 < 0) {
                var_f8_222 += 4294967296.0f;
            }
            temp_a0_267 = M2C_FIELD(temp_v0_110, u8 *, 6);
            temp_t0_162->unk17 = (u8) (u32) ((((f32) (M2C_FIELD(temp_a3_133, u8 *, 5) - temp_t3_213) * temp_f0_121) + var_f8_222) * temp_f2_167);
            var_f8_276 = (f32) temp_a0_267;
            if ((s32) temp_a0_267 < 0) {
                var_f8_276 += 4294967296.0f;
            }
            temp_t1_321 = M2C_FIELD(temp_v0_110, s16 *, 8);
            temp_t0_162->unk18 = (u8) (u32) ((((f32) (M2C_FIELD(temp_a3_133, u8 *, 6) - temp_a0_267) * temp_f0_121) + var_f8_276) * temp_f2_167);
            temp_t0_162->unk4 = arg2;
            temp_t0_162->unk8 = arg3;
            D_global_asm_80748A84 += 1;
            M2C_FIELD(temp_t0_162, s16 *, 0) = arg1;
            temp_t0_162->unk12 = arg7;
            temp_t0_162->unk14 = arg5;
            temp_t0_162->unkC = arg4;
            temp_t0_162->unk10 = (s16) (s32) (((f32) (M2C_FIELD(temp_a3_133, s16 *, 8) - temp_t1_321) * temp_f0_121) + (f32) temp_t1_321);
        }
    }
}
#endif

void func_global_asm_8065EFF0(void) {
    s32 i;

    if (!(current_map != MAP_FUNGI || gPlayerPointer->PaaD->unk1F0 & 0x100000)) {
        D_global_asm_80748A84 = 0;
    } else {
        if (!(global_properties_bitfield & 2)) {
            for (i = 0; i < D_global_asm_80748A84; i++) {
                if (!(D_global_asm_807FBB68 & 4)) {
                    func_global_asm_806595F0(2);
                }
                func_global_asm_80659600(D_global_asm_807F9070[i].unk12);
                func_global_asm_80659610(D_global_asm_807F9070[i].unk14);
                createLight(
                    D_global_asm_807F9070[i].unk4,
                    D_global_asm_807F9070[i].unk8,
                    D_global_asm_807F9070[i].unkC,
                    0.0f,
                    0.0f,
                    0.0f,
                    D_global_asm_807F9070[i].unk10,
                    0,
                    D_global_asm_807F9070[i].unk16,
                    D_global_asm_807F9070[i].unk17,
                    D_global_asm_807F9070[i].unk18
                );
            }
        }
        D_global_asm_80748A84 = 0;
    }
}

void func_global_asm_8065F134(s32 arg0, u8 arg1) {
    u8 *sp1C;
    s32 temp_v0;

    temp_v0 = func_global_asm_80659470(arg0);
    if (temp_v0 != -1) {
        switch (D_global_asm_807F6000[temp_v0].unk86) {
            case 2:
                sp1C = &D_global_asm_807F6000[temp_v0].model_pointer->unk5B;
                break;
            case 1:
                sp1C = &D_global_asm_807F6000[temp_v0].model_pointer->unkC3;
                break;
        }
        *sp1C = arg1;
    }
}
