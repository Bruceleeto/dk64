#include "common.h"

// rodata
/*
extern f64 D_global_asm_8075EB00 = 0.1;
extern f64 D_global_asm_8075EB08 = 0.001;
extern f64 D_global_asm_8075EB10 = 0.001;
extern f64 D_global_asm_8075EB18 = 0.1;
extern f64 D_global_asm_8075EB20 = 0.02;
extern f64 D_global_asm_8075EB28 = 255;
extern f64 D_global_asm_8075EB30 = 0.05;
*/

// .data
static s16 D_global_asm_80755680 = 0;
static f32 D_global_asm_80755684 = 255.0f;
static f32 D_global_asm_80755688 = 255.0f;
static f32 D_global_asm_8075568C = 255.0f;

typedef struct struct807FDB60 {
    u8 pad[0x4];
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA;
    s8 unkB;
    s8 unkC;
    s8 unkD;
    s8 unkE;
} struct807FDB60;

typedef struct ActorRecolorStruct {
    Actor *unk0;
    s16 x;
    s16 y;
    s16 z;
    u8 alpha;
    u8 red;
    u8 green;
    u8 blue;
    u8 unkE;
    u8 unkF;
} ActorRecolorStruct;

extern struct807FDB60 D_global_asm_807FDB60;
extern ActorRecolorStruct *D_global_asm_807FDB70;
extern s16 D_global_asm_807FDB76;
extern s16 D_global_asm_807FDB78;
extern s16 D_global_asm_807FDB7A;
extern s8 D_global_asm_807FDB7C;
extern s8 D_global_asm_807FDB7D;
extern s8 D_global_asm_807FDB7E;
extern u8 D_global_asm_807FDB7F;
extern u8 D_global_asm_807FDB80;

void func_global_asm_80721560(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5) {
    D_global_asm_807FDB76 = arg0;
    D_global_asm_807FDB78 = arg1;
    D_global_asm_807FDB7A = arg2;
    D_global_asm_807FDB7E = arg3;
    D_global_asm_807FDB7F = arg4;
    D_global_asm_807FDB80 = arg5;
}

void func_global_asm_807215AC(s8 arg0, s8 arg1, s8 arg2) {
    D_global_asm_807FDB60.unkB = arg0;
    D_global_asm_807FDB60.unkC = arg1;
    D_global_asm_807FDB60.unkD = arg2;
}

void func_global_asm_807215D0(s8 arg0, s8 arg1) {
    D_global_asm_807FDB7C = arg0;
    D_global_asm_807FDB7D = arg1;
}

void func_global_asm_807215EC(void) {
    D_global_asm_807FDB60.unk8 = 0;
    D_global_asm_807FDB60.unkB = 0x6B;
    D_global_asm_807FDB60.unkC = 0x30;
    D_global_asm_807FDB60.unkD = 0x50;
    D_global_asm_807FDB60.unkE = 7;
    D_global_asm_807FDB60.unk6 = D_global_asm_807FDB60.unk8;
    D_global_asm_807FDB60.unk4 = D_global_asm_807FDB60.unk8;
    D_global_asm_807FDB70 = malloc(sizeof(ActorRecolorStruct) * 0x20);
    func_global_asm_80721560(0x320, 0x82, 0, 0xFF, 0xFF, 0xFF);
    func_global_asm_807215D0(1, 1);
}

void func_global_asm_8072167C(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_global_asm_80755680 += (arg3 - D_global_asm_80755680) * 0.1;
    D_global_asm_80755684 += (arg0 - D_global_asm_80755684) * 0.1;
    D_global_asm_80755688 += (arg1 - D_global_asm_80755688) * 0.1;
    D_global_asm_8075568C += (arg2 - D_global_asm_8075568C) * 0.1;
}

extern u8 D_global_asm_807FDB74;
extern u8 D_global_asm_807FDB75;

void addActorRecolor(Actor *actor, s16 x, s16 y, s16 z, u8 alpha, u8 red, u8 green, u8 blue, u8 arg8) {
    u8 var_v0;
    ActorRecolorStruct *temp_v1;

    if (D_global_asm_807FDB74 >= 0x20) {
        D_global_asm_807FDB74--;
    }
    temp_v1 = &D_global_asm_807FDB70[D_global_asm_807FDB74++];
    temp_v1->unk0 = actor;
    temp_v1->x = x;
    temp_v1->y = y;
    temp_v1->z = z;
    temp_v1->alpha = alpha;
    temp_v1->red = red;
    temp_v1->green = green;
    temp_v1->blue = blue;
    temp_v1->unkE = arg8;
}

#if 1 // NMDRAFT func_global_asm_80721814
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_126260/func_global_asm_80721814.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s32 D_global_asm_8076A048;

s32 func_global_asm_80721814(s32 arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4) {
    void *sp24;
    void *sp20;
    void *sp1C;
    f32 temp_f0_179;
    f32 temp_f0_64;
    f32 temp_f0_702;
    f32 temp_f14_183;
    f32 temp_f2_187;
    f32 temp_f2_67;
    f32 var_f10_110;
    f32 var_f10_560;
    f32 var_f10_608;
    f32 var_f10_656;
    f32 var_f14_128;
    f32 var_f18_82;
    f32 var_f2_105;
    f32 var_f4_335;
    f32 var_f6_228;
    f32 var_f8_281;
    f64 temp_f0_108;
    f64 temp_f0_151;
    f64 temp_f0_99;
    f64 temp_f12_122;
    f64 temp_f12_216;
    f64 temp_f2_194;
    f64 temp_f2_73;
    f64 var_f0_388;
    f64 var_f0_494;
    f64 var_f2_157;
    f64 var_f2_441;
    s16 temp_v0_132;
    s32 temp_t6_30;
    s32 temp_v0_33;
    s32 var_v0_551;
    u32 temp_v0_242;
    u32 temp_v0_296;
    u32 temp_v0_350;
    u32 temp_v0_405;
    u32 temp_v0_458;
    u32 temp_v0_511;
    u32 temp_v0_572;
    u32 temp_v0_620;
    u32 temp_v0_668;
    u8 temp_a0_274;
    u8 temp_a1_328;
    u8 temp_t2_435;
    u8 temp_t3_603;
    u8 temp_t5_488;
    u8 temp_t6_651;
    u8 temp_t7_381;
    u8 temp_t8_556;
    u8 temp_v0_86;
    u8 temp_v1_221;
    void *temp_a3_42;
    void *temp_t0_43;
    void *temp_t1_45;

    temp_t6_30 = arg0 & 0xFF;
    temp_v0_33 = D_global_asm_8076A048 + (D_global_asm_807FDB75 * 0x78);
    temp_a3_42 = temp_v0_33 + 0x278;
    temp_t0_43 = temp_v0_33 + 0x270;
    temp_t1_45 = temp_v0_33 + (temp_t6_30 * 0x10) + 0x278;
    if (temp_t6_30 >= 7) {
        return 0;
    }
    if (M2C_FIELD(arg1, u8 *, 0xE) == 5) {
        sp1C = temp_t1_45;
        sp20 = temp_t0_43;
        sp24 = temp_a3_42;
        temp_f0_64 = arg2 - (f32) M2C_FIELD(arg1, s16 *, 4);
        temp_f2_67 = arg4 - (f32) M2C_FIELD(arg1, s16 *, 8);
        temp_f2_73 = (f64) sqrtf((temp_f0_64 * temp_f0_64) + (temp_f2_67 * temp_f2_67));
        if (temp_f2_73 > 0.001) {
            var_f18_82 = (f32) temp_f2_73;
        } else {
            var_f18_82 = (f32) 0.001;
        }
        temp_v0_86 = M2C_FIELD(arg1, u8 *, 0xA);
        temp_f0_99 = (f64) (var_f18_82 - (f32) ((s32) temp_v0_86 / 2));
        if (temp_f0_99 < 1.0) {
            var_f2_105 = (f32) 1.0;
        } else {
            var_f2_105 = (f32) temp_f0_99;
        }
        temp_f0_108 = (f64) var_f2_105;
        var_f10_110 = (f32) temp_v0_86;
        if ((s32) temp_v0_86 < 0) {
            var_f10_110 += 4294967296.0f;
        }
        temp_f12_122 = (f64) var_f10_110 / (0.5 * temp_f0_108 * temp_f0_108);
        if (temp_f12_122 > 1.0) {
            var_f14_128 = (f32) 1.0;
        } else {
            var_f14_128 = (f32) temp_f12_122;
        }
        temp_v0_132 = M2C_FIELD(arg1, s16 *, 6);
        if ((f32) (temp_v0_132 + 0x32) < arg3) {
            temp_f0_151 = (f64) ((arg3 - (f32) temp_v0_132) - 50.0f);
            if (temp_f0_151 > 20.0) {
                var_f2_157 = 20.0;
            } else {
                var_f2_157 = temp_f0_151;
            }
            var_f14_128 = (f32) ((f64) var_f14_128 * (1.0 - (var_f2_157 / 20.0)));
        }
    } else {
        sp1C = temp_t1_45;
        sp20 = temp_t0_43;
        sp24 = temp_a3_42;
        temp_f0_179 = arg2 - (f32) M2C_FIELD(arg1, s16 *, 4);
        temp_f14_183 = arg3 - (f32) M2C_FIELD(arg1, s16 *, 6);
        temp_f2_187 = arg4 - (f32) M2C_FIELD(arg1, s16 *, 8);
        temp_f2_194 = (f64) sqrtf((temp_f0_179 * temp_f0_179) + (temp_f14_183 * temp_f14_183) + (temp_f2_187 * temp_f2_187));
        if (temp_f2_194 > 0.001) {
            var_f18_82 = (f32) temp_f2_194;
        } else {
            var_f18_82 = (f32) 0.001;
        }
        var_f14_128 = 1.0f;
    }
    if (M2C_FIELD(arg1, u8 *, 0xE) == 5) {
        temp_f12_216 = (f64) var_f14_128;
        if (temp_f12_216 > 0.1) {
            temp_v1_221 = *temp_a3_42;
            var_f6_228 = (f32) temp_v1_221;
            if ((s32) temp_v1_221 < 0) {
                var_f6_228 += 4294967296.0f;
            }
            temp_v0_242 = (u32) (((f32) (M2C_FIELD(arg1, u8 *, 0xB) - temp_v1_221) * var_f14_128) + var_f6_228);
            M2C_FIELD(temp_a3_42, s8 *, 4) = (s8) temp_v0_242;
            *temp_a3_42 = (u8) temp_v0_242;
            temp_a0_274 = M2C_FIELD(temp_a3_42, u8 *, 1);
            var_f8_281 = (f32) temp_a0_274;
            if ((s32) temp_a0_274 < 0) {
                var_f8_281 += 4294967296.0f;
            }
            temp_v0_296 = (u32) (((f32) (M2C_FIELD(arg1, u8 *, 0xC) - temp_a0_274) * var_f14_128) + var_f8_281);
            M2C_FIELD(temp_a3_42, s8 *, 5) = (s8) temp_v0_296;
            M2C_FIELD(temp_a3_42, u8 *, 1) = (u8) temp_v0_296;
            temp_a1_328 = M2C_FIELD(temp_a3_42, u8 *, 2);
            var_f4_335 = (f32) temp_a1_328;
            if ((s32) temp_a1_328 < 0) {
                var_f4_335 += 4294967296.0f;
            }
            temp_v0_350 = (u32) (((f32) (M2C_FIELD(arg1, u8 *, 0xD) - temp_a1_328) * var_f14_128) + var_f4_335);
            M2C_FIELD(temp_a3_42, s8 *, 6) = (s8) temp_v0_350;
            M2C_FIELD(temp_a3_42, u8 *, 2) = (u8) temp_v0_350;
            temp_t7_381 = *temp_t0_43;
            var_f0_388 = (f64) temp_t7_381;
            if ((s32) temp_t7_381 < 0) {
                var_f0_388 += 4294967296.0;
            }
            temp_v0_405 = (u32) ((((var_f0_388 * 0.5) - var_f0_388) * temp_f12_216) + var_f0_388);
            temp_t2_435 = M2C_FIELD(temp_t0_43, u8 *, 1);
            M2C_FIELD(temp_t0_43, s8 *, 4) = (s8) temp_v0_405;
            *temp_t0_43 = (u8) temp_v0_405;
            var_f2_441 = (f64) temp_t2_435;
            if ((s32) temp_t2_435 < 0) {
                var_f2_441 += 4294967296.0;
            }
            temp_v0_458 = (u32) ((((var_f2_441 * 0.5) - var_f2_441) * temp_f12_216) + var_f2_441);
            temp_t5_488 = M2C_FIELD(temp_t0_43, u8 *, 2);
            M2C_FIELD(temp_t0_43, s8 *, 5) = (s8) temp_v0_458;
            M2C_FIELD(temp_t0_43, u8 *, 1) = (u8) temp_v0_458;
            var_f0_494 = (f64) temp_t5_488;
            if ((s32) temp_t5_488 < 0) {
                var_f0_494 += 4294967296.0;
            }
            temp_v0_511 = (u32) ((((var_f0_494 * 0.5) - var_f0_494) * temp_f12_216) + var_f0_494);
            M2C_FIELD(temp_t0_43, s8 *, 6) = (s8) temp_v0_511;
            M2C_FIELD(temp_t0_43, u8 *, 2) = (u8) temp_v0_511;
        }
        return 0;
    }
    var_v0_551 = 0;
    if ((f64) var_f14_128 > 0.02) {
        temp_t8_556 = M2C_FIELD(arg1, u8 *, 0xB);
        var_f10_560 = (f32) temp_t8_556;
        if ((s32) temp_t8_556 < 0) {
            var_f10_560 += 4294967296.0f;
        }
        temp_v0_572 = (u32) (var_f10_560 * var_f14_128);
        M2C_FIELD(temp_t1_45, s8 *, 4) = (s8) temp_v0_572;
        *temp_t1_45 = (s8) temp_v0_572;
        temp_t3_603 = M2C_FIELD(arg1, u8 *, 0xC);
        var_f10_608 = (f32) temp_t3_603;
        if ((s32) temp_t3_603 < 0) {
            var_f10_608 += 4294967296.0f;
        }
        temp_v0_620 = (u32) (var_f10_608 * var_f14_128);
        M2C_FIELD(temp_t1_45, s8 *, 5) = (s8) temp_v0_620;
        M2C_FIELD(temp_t1_45, s8 *, 1) = (s8) temp_v0_620;
        temp_t6_651 = M2C_FIELD(arg1, u8 *, 0xD);
        var_f10_656 = (f32) temp_t6_651;
        if ((s32) temp_t6_651 < 0) {
            var_f10_656 += 4294967296.0f;
        }
        temp_v0_668 = (u32) (var_f10_656 * var_f14_128);
        M2C_FIELD(temp_t1_45, s8 *, 6) = (s8) temp_v0_668;
        temp_f0_702 = 127.0f / var_f18_82;
        M2C_FIELD(temp_t1_45, s8 *, 2) = (s8) temp_v0_668;
        var_v0_551 = 1;
        M2C_FIELD(temp_t1_45, s8 *, 8) = (s8) (s32) (((f32) M2C_FIELD(arg1, s16 *, 4) - arg2) * temp_f0_702);
        M2C_FIELD(temp_t1_45, s8 *, 9) = (s8) (s32) (((f32) M2C_FIELD(arg1, s16 *, 6) - arg3) * temp_f0_702);
        M2C_FIELD(temp_t1_45, s8 *, 0xA) = (s8) (s32) (((f32) M2C_FIELD(arg1, s16 *, 8) - arg4) * temp_f0_702);
    }
    return var_v0_551;
}
#endif

void func_global_asm_80722280(void) {
    D_global_asm_807FDB74 = 0;
    D_global_asm_807FDB75 = 0;
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80722294)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_126260/func_global_asm_80722294.s")
#else
// C: imported/global_asm/func_global_asm_80722294.c (tools/import_fn.py)
#endif
