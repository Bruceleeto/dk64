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

#if 1 // NMDRAFT func_global_asm_80722294
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_126260/func_global_asm_80722294.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80721814(s32, ActorRecolorStruct *, f32, f32, f32, s32); /* extern */
extern f32 D_global_asm_807444CC;
extern f32 D_global_asm_807444D0;
extern f32 D_global_asm_807444D4;
extern f32 D_global_asm_807444D8;
extern f32 D_global_asm_807444DC;
extern f32 D_global_asm_807444E0;
extern s32 D_global_asm_8076A048;
extern s32 D_global_asm_8076A0B4;
extern s32 D_global_asm_8076A0B8;
extern s32 D_global_asm_8076A0BC;

void *func_global_asm_80722294(void *arg0, Actor *arg1, s16 arg2) {
    u8 spB7;
    s32 spB0;
    void *spA8;
    s16 sp9E;
    s16 sp9C;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    CharacterChange *temp_v0_452;
    f32 temp_f14_503;
    f32 temp_f2_513;
    f32 var_f12_122;
    f32 var_f14_72;
    f32 var_f16_74;
    f32 var_f18_77;
    f32 var_f6_605;
    f32 var_f8_130;
    f32 var_f8_587;
    f32 var_f8_623;
    f64 var_f0_215;
    f64 var_f0_278;
    f64 var_f0_336;
    f64 var_f0_396;
    f64 var_f0_412;
    f64 var_f0_428;
    f64 var_f10_150;
    f64 var_f10_163;
    f64 var_f10_176;
    f64 var_f10_284;
    f64 var_f6_344;
    f64 var_f8_226;
    s16 temp_a0_460;
    s16 var_a1_79;
    s16 var_s0_637;
    s16 var_v1_112;
    s32 temp_f10_439;
    s32 temp_lo_742;
    s32 temp_t1_781;
    s32 temp_t9_727;
    s32 temp_v0_189;
    s32 var_s2_39;
    u32 temp_v0_239;
    u32 temp_v0_297;
    u32 temp_v0_357;
    u8 temp_t4_160;
    u8 temp_t5_173;
    u8 temp_t6_126;
    u8 temp_t8_144;
    u8 temp_t9_780;
    u8 temp_v1_42;
    void *temp_s1_748;
    void *temp_s1_750;
    void *temp_s4_48;
    void *temp_v0_45;
    void *temp_v0_712;
    void *var_s1_21;
    void *var_t0_46;

    var_s1_21 = arg0;
    if (arg1 == gPlayerPointer) {
        spB7 = 1;
    } else {
        spB7 = 0;
    }
    var_s2_39 = 1;
    spB0 = D_global_asm_8076A048;
    temp_v1_42 = arg1->unkCD;
    temp_v0_45 = D_global_asm_8076A048 + (D_global_asm_807FDB75 * 0x78);
    var_t0_46 = temp_v0_45 + 0x270;
    temp_s4_48 = temp_v0_45 + 0x278;
    if (temp_v1_42 != 0) {
        spA8 = var_t0_46;
        getBonePosition(arg1, (s32) temp_v1_42, &sp74, &sp70, &sp6C);
        var_t0_46 = spA8;
    } else {
        sp74 = arg1->position.f[0];
        sp70 = arg1->position.f[1];
        sp6C = arg1->position.f[2];
    }
    if (spB7 != 0) {
        var_f14_72 = D_global_asm_80755684;
        var_f16_74 = D_global_asm_8075568C;
        var_f18_77 = D_global_asm_80755688;
        var_a1_79 = D_global_asm_80755680;
    } else {
        var_a1_79 = 0;
        var_f14_72 = (f32) (u8) D_global_asm_807FDB7E;
        var_f16_74 = (f32) D_global_asm_807FDB7F;
        if ((s32) D_global_asm_807FDB7F < 0) {
            var_f16_74 += 4294967296.0f;
        }
        var_f18_77 = (f32) D_global_asm_807FDB80;
        if ((s32) D_global_asm_807FDB80 < 0) {
            var_f18_77 += 4294967296.0f;
        }
    }
    var_v1_112 = arg1->unk12C;
    if (var_v1_112 == -1) {
        var_v1_112 = 0;
    }
    if (arg1->unk64 & 1) {
        var_f12_122 = 1.0f;
    } else {
        temp_t6_126 = arg1->unk16D;
        var_f8_130 = (f32) temp_t6_126;
        if ((s32) temp_t6_126 < 0) {
            var_f8_130 += 4294967296.0f;
        }
        var_f12_122 = var_f8_130 / 15.0f;
    }
    if (arg1->object_properties_bitfield & 0x800000) {
        temp_t8_144 = arg1->unk16A;
        var_f10_150 = (f64) temp_t8_144;
        if ((s32) temp_t8_144 < 0) {
            var_f10_150 += 4294967296.0;
        }
        sp60 = (f32) (var_f10_150 / 255.0);
        temp_t4_160 = arg1->unk16B;
        var_f10_163 = (f64) temp_t4_160;
        if ((s32) temp_t4_160 < 0) {
            var_f10_163 += 4294967296.0;
        }
        sp64 = (f32) (var_f10_163 / 255.0);
        temp_t5_173 = arg1->unk16C;
        var_f10_176 = (f64) temp_t5_173;
        if ((s32) temp_t5_173 < 0) {
            var_f10_176 += 4294967296.0;
        }
        sp68 = (f32) (var_f10_176 / 255.0);
    } else {
        temp_v0_189 = var_v1_112 * 4;
        sp60 = *(D_global_asm_8076A0B4 + temp_v0_189);
        sp64 = *(D_global_asm_8076A0B8 + temp_v0_189);
        sp68 = *(D_global_asm_8076A0BC + temp_v0_189);
    }
    if ((u8) D_global_asm_807FDB7C != 0) {
        var_f0_215 = (f64) (sp60 * var_f12_122);
    } else {
        var_f0_215 = 1.0;
    }
    var_f8_226 = (f64) (u8) D_global_asm_807FDB60.unkB;
    if ((s32) (u8) D_global_asm_807FDB60.unkB < 0) {
        var_f8_226 += 4294967296.0;
    }
    temp_v0_239 = (u32) (var_f0_215 * var_f8_226);
    M2C_FIELD(var_t0_46, s8 *, 4) = (s8) temp_v0_239;
    M2C_FIELD(var_t0_46, s8 *, 0) = (s8) temp_v0_239;
    if ((u8) D_global_asm_807FDB7C != 0) {
        var_f0_278 = (f64) (sp64 * var_f12_122);
    } else {
        var_f0_278 = m2c_glue_f64(0x3FF00000U, 0U);
    }
    var_f10_284 = (f64) (u8) D_global_asm_807FDB60.unkC;
    if ((s32) (u8) D_global_asm_807FDB60.unkC < 0) {
        var_f10_284 += 4294967296.0;
    }
    temp_v0_297 = (u32) (var_f0_278 * var_f10_284);
    M2C_FIELD(var_t0_46, s8 *, 5) = (s8) temp_v0_297;
    M2C_FIELD(var_t0_46, s8 *, 1) = (s8) temp_v0_297;
    if ((u8) D_global_asm_807FDB7C != 0) {
        var_f0_336 = (f64) (sp68 * var_f12_122);
    } else {
        var_f0_336 = m2c_glue_f64(0x3FF00000U, 0U);
    }
    var_f6_344 = (f64) (u8) D_global_asm_807FDB60.unkD;
    if ((s32) (u8) D_global_asm_807FDB60.unkD < 0) {
        var_f6_344 += 4294967296.0;
    }
    temp_v0_357 = (u32) (var_f0_336 * var_f6_344);
    M2C_FIELD(var_t0_46, s8 *, 6) = (s8) temp_v0_357;
    M2C_FIELD(var_t0_46, s8 *, 2) = (s8) temp_v0_357;
    if ((u8) D_global_asm_807FDB7D != 0) {
        var_f0_396 = (f64) (sp60 * var_f12_122);
    } else {
        var_f0_396 = m2c_glue_f64(0x3FF00000U, 0U);
    }
    M2C_FIELD(temp_v0_45, u8 *, 0x278) = (u8) (s32) (var_f0_396 * (f64) var_f14_72);
    if ((u8) D_global_asm_807FDB7D != 0) {
        var_f0_412 = (f64) (sp64 * var_f12_122);
    } else {
        var_f0_412 = m2c_glue_f64(0x3FF00000U, 0U);
    }
    M2C_FIELD(temp_s4_48, u8 *, 1) = (u8) (s32) (var_f0_412 * (f64) var_f16_74);
    if ((u8) D_global_asm_807FDB7D != 0) {
        spA8 = var_t0_46;
        var_f0_428 = (f64) (sp68 * var_f12_122);
    } else {
        var_f0_428 = m2c_glue_f64(0x3FF00000U, 0U);
        spA8 = var_t0_46;
    }
    M2C_FIELD(temp_s4_48, u8 *, 4) = (u8) M2C_FIELD(temp_v0_45, u8 *, 0x278);
    M2C_FIELD(temp_s4_48, u8 *, 5) = (u8) M2C_FIELD(temp_s4_48, u8 *, 1);
    temp_f10_439 = (s32) (var_f0_428 * (f64) var_f18_77);
    M2C_FIELD(temp_s4_48, s8 *, 2) = (s8) temp_f10_439;
    M2C_FIELD(temp_s4_48, s8 *, 6) = (s8) temp_f10_439;
    temp_v0_452 = &character_change_array[arg2];
    sp9E = var_a1_79;
    temp_a0_460 = func_global_asm_80665DE0(sp74, sp6C, temp_v0_452->unk21C, temp_v0_452->unk224) + D_global_asm_807FDB76;
    sp9C = temp_a0_460;
    sp94 = (character_change_array[arg2].unk21C - (func_global_asm_80612794(temp_a0_460) * (f32) D_global_asm_807FDB78)) - sp74;
    sp90 = (f32) (var_a1_79 + D_global_asm_807FDB7A);
    temp_f14_503 = (character_change_array[arg2].unk224 - (func_global_asm_80612790(temp_a0_460) * (f32) D_global_asm_807FDB78)) - sp6C;
    sp8C = temp_f14_503;
    temp_f2_513 = 127.0f / sqrtf((sp94 * sp94) + (sp90 * sp90) + (temp_f14_503 * temp_f14_503));
    M2C_FIELD(temp_s4_48, s8 *, 8) = (s8) (s32) (sp94 * temp_f2_513);
    M2C_FIELD(temp_s4_48, s8 *, 9) = (s8) (s32) (sp90 * temp_f2_513);
    M2C_FIELD(temp_s4_48, s8 *, 0xA) = (s8) (s32) (temp_f14_503 * temp_f2_513);
    if (spB7 != 0) {
        D_global_asm_807444CC = (f32) M2C_FIELD(temp_s4_48, s8 *, 8);
        D_global_asm_807444D0 = (f32) M2C_FIELD(temp_s4_48, s8 *, 9);
        D_global_asm_807444D4 = (f32) M2C_FIELD(temp_s4_48, s8 *, 0xA);
        D_global_asm_807444D8 = 10.0f;
        D_global_asm_807444DC = -10.0f;
        D_global_asm_807444E0 = 10.0f;
        D_global_asm_80755680 = (s16) (s32) ((f64) D_global_asm_80755680 + ((f64) -D_global_asm_80755680 * 0.05));
        var_f8_587 = (f32) (u8) D_global_asm_807FDB7E;
        if ((s32) (u8) D_global_asm_807FDB7E < 0) {
            var_f8_587 += 4294967296.0f;
        }
        D_global_asm_80755684 = (f32) ((f64) D_global_asm_80755684 + ((f64) (var_f8_587 - D_global_asm_80755684) * 0.05));
        var_f6_605 = (f32) D_global_asm_807FDB7F;
        if ((s32) D_global_asm_807FDB7F < 0) {
            var_f6_605 += 4294967296.0f;
        }
        D_global_asm_80755688 = (f32) ((f64) D_global_asm_80755688 + ((f64) (var_f6_605 - D_global_asm_80755688) * 0.05));
        var_f8_623 = (f32) D_global_asm_807FDB80;
        if ((s32) D_global_asm_807FDB80 < 0) {
            var_f8_623 += 4294967296.0f;
        }
        D_global_asm_8075568C = (f32) ((f64) D_global_asm_8075568C + ((f64) (var_f8_623 - D_global_asm_8075568C) * 0.05));
    }
    var_s0_637 = 0;
    if ((s32) D_global_asm_807FDB74 > 0) {
        do {
            if ((arg1 == D_global_asm_807FDB70[var_s0_637].unk0) && (func_global_asm_80721814(var_s2_39 & 0xFF, &D_global_asm_807FDB70[var_s0_637], sp74, sp70, sp6C, (s32) arg2) != 0)) {
                var_s2_39 = (var_s2_39 + 1) & 0xFF;
            }
            var_s0_637 += 1;
        } while (var_s0_637 < (s32) D_global_asm_807FDB74);
        var_s0_637 = 0;
    }
    if (!(global_properties_bitfield & 2) && (arg1->interactable & 1) && (M2C_FIELD(arg1->AAD_as_array[0], s16 *, 0xD4) != 0) && (object_timer & 2)) {
        M2C_FIELD(temp_v0_45, u8 *, 0x278) = 0U;
        M2C_FIELD(temp_s4_48, u8 *, 1) = 0U;
        M2C_FIELD(temp_s4_48, s8 *, 2) = 0;
        M2C_FIELD(temp_s4_48, u8 *, 4) = 0U;
        M2C_FIELD(temp_s4_48, u8 *, 5) = 0U;
        M2C_FIELD(temp_s4_48, s8 *, 6) = 0;
        M2C_FIELD(spA8, s8 *, 2) = 0;
        M2C_FIELD(spA8, s8 *, 1) = 0;
        M2C_FIELD(spA8, s8 *, 0) = 0;
        M2C_FIELD(spA8, s8 *, 6) = 0;
        M2C_FIELD(spA8, s8 *, 5) = 0;
        M2C_FIELD(spA8, s8 *, 4) = 0;
    }
    if (var_s2_39 > 0) {
        do {
            temp_v0_712 = var_s1_21;
            var_s1_21 += 8;
            M2C_FIELD(temp_v0_712, s32 *, 0) = (s32) (((((s32) ((var_s0_637 * 0x18) + 0x30) / 8) & 0xFF) << 8) | 0xDC080000 | 0xA);
            temp_t9_727 = var_s0_637 * 0x10;
            var_s0_637 += 1;
            M2C_FIELD(temp_v0_712, s32 *, 4) = (s32) (spB0 + (D_global_asm_807FDB75 * 0x78) + temp_t9_727 + 0x278);
        } while (var_s0_637 < var_s2_39);
    }
    temp_lo_742 = var_s2_39 * 0x18;
    temp_s1_748 = var_s1_21 + 8;
    temp_s1_750 = temp_s1_748 + 8;
    M2C_FIELD(var_s1_21, s32 *, 0) = (s32) (((((s32) (temp_lo_742 + 0x30) / 8) & 0xFF) << 8) | 0xDC080000 | 0xA);
    M2C_FIELD(var_s1_21, s32 *, 4) = (s32) (spB0 + (D_global_asm_807FDB75 * 0x78) + 0x270);
    M2C_FIELD(temp_s1_748, s32 *, 4) = temp_lo_742;
    M2C_FIELD(var_s1_21, s32 *, 8) = 0xDB020000;
    M2C_FIELD(temp_s1_750, s32 *, 4) = 0;
    M2C_FIELD(temp_s1_748, s32 *, 8) = 0xE7000000;
    temp_t9_780 = D_global_asm_807FDB75 + 1;
    temp_t1_781 = temp_t9_780 & 0xFF;
    D_global_asm_807FDB75 = temp_t9_780;
    if (temp_t1_781 >= 0x18) {
        D_global_asm_807FDB75 = temp_t1_781 - 1;
    }
    return temp_s1_750 + 8;
}
#endif
