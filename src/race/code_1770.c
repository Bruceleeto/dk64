#include "common.h"

typedef struct {
    u8 pad0[0x10 - 0x0];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    f32 unk14;
} RaceStruct1;

// TODO: Any struct overlap with existing structs?
typedef struct {
    u16 unk0;
    u16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10[4];
    s32 unk20;
    u8 unk24;
    u8 unk25;
    u16 unk26;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s16 unk34;
    s8 unk36;
    s8 unk37;
    s8 unk38;
    s8 unk39;
    u16 unk3A;
} RaceStruct6;

typedef struct {
    s32 unk0;
    f32 unk4;
} AAD_race_800274C0;

typedef struct {
    u8 pad0[0xC];
    Actor *unkC;
} RaceStruct0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} Struct80026098;

extern u16 D_global_asm_80750AC4;

extern s16 D_global_asm_80770628[];
extern f32 D_global_asm_80770B68[];
extern f32 D_global_asm_80770BC0[];

void func_race_8002D338(Actor *arg0, RaceStruct0 *arg1);

// .data
static s32 D_race_8002FBB0[] = {0, 0, 0, 0}; // TODO: Hmm....
static s32 D_race_8002FBC0[] = {0, 0, 0, 0}; // TODO: Hmm....

s32 func_race_80025770(s32 arg0, s32 arg1) {
    s32 temp_v1 = arg1 + 1;
    if (arg0 != temp_v1) {
        return arg1 + 1;
    }
    return 0;
}

s32 func_race_8002578C(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        return arg0 - 1;
    }
    return arg1 - 1;
}

#if 1 // NMDRAFT func_race_800257A4
#pragma GLOBAL_ASM("asm/nonmatchings/race/code_1770/func_race_800257A4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_8068EB3C(f32, f32, s32, Struct807F5FD4_unk0 *, Struct807F5FD4_unk0 *, Struct807F5FD4_unk0 *, Struct807F5FD4_unk0 *, f32 *, M2C_UNK *, M2C_UNK *); /* extern */

void func_race_800257A4(void *arg0, f32 *arg1, void *arg2, s32 arg3, s32 arg4) {
    M2C_UNK sp58;
    M2C_UNK sp54;
    M2C_UNK sp50;
    f32 sp4C;
    s8 sp47;
    Struct807F5FD4_unk0 *temp_t0_43;
    Struct807F5FD4_unk0 *temp_v0_24;
    f32 *var_v0_102;
    f32 *var_v1_106;
    f32 temp_f14_111;
    f32 var_f16_108;
    f32 var_f18_103;
    u8 temp_v1_17;

    temp_v1_17 = M2C_FIELD(arg0, u8 *, 1);
    temp_v0_24 = D_global_asm_807F5FD4->unk0[temp_v1_17];
    sp47 = M2C_FIELD(arg0, u8 *, 0) - temp_v1_17;
    temp_t0_43 = &temp_v0_24[arg3];
    func_global_asm_8068EB3C(M2C_FIELD(arg2, f32 *, 0), M2C_FIELD(arg2, f32 *, 4), M2C_FIELD(arg2, s32 *, 8), &temp_v0_24[M2C_FIELD(arg0, u16 *, 2)], temp_t0_43, temp_t0_43, &temp_v0_24[arg4], &sp4C, &sp50, &sp54);
    M2C_FIELD(arg0, f32 *, 8) = (f32) ((f64) M2C_FIELD(arg0, f32 *, 8) + (0.01 * (f64) gCurrentActorPointer->unkB8));
    if (M2C_FIELD(arg0, f32 *, 8) >= 1.0f) {
        M2C_FIELD(arg0, f32 *, 8) = 1.0f;
        M2C_FIELD(arg0, u8 *, 0) = (u8) M2C_FIELD(arg0, u8 *, 1);
    }
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (func_global_asm_80612794((s16) (s32) (M2C_FIELD(arg0, f32 *, 8) * 2048.0f)) * (f32) (sp47 * 0x12C));
    var_v0_102 = arg1;
    var_f18_103 = *var_v0_102;
    var_v1_106 = &sp4C + 4;
    var_f16_108 = (sp4C - var_f18_103) * M2C_FIELD(arg0, f32 *, 8);
    if (var_v1_106 != &sp58) {
        do {
            temp_f14_111 = var_f16_108 + var_f18_103;
            var_f18_103 = M2C_FIELD(var_v0_102, f32 *, 4);
            var_v1_106 += 4;
            var_v0_102 += 4;
            M2C_FIELD(var_v0_102, f32 *, -4) = temp_f14_111;
            var_f16_108 = (M2C_FIELD(var_v1_106, f32 *, -4) - var_f18_103) * M2C_FIELD(arg0, f32 *, 8);
        } while (var_v1_106 != &sp58);
    }
    M2C_FIELD((var_v0_102 + 4), f32 *, -4) = (f32) (var_f16_108 + var_f18_103);
}
#endif

#if !defined(NONMATCHING) || defined(NMOFF_func_race_8002597C)
#pragma GLOBAL_ASM("asm/nonmatchings/race/code_1770/func_race_8002597C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s32 D_global_asm_807F5FD0;

void func_race_8002597C(void) {
    Struct807F5FD4 *sp44;
    u32 sp2C;
    Struct807F5FD4 *temp_v0_27;
    Struct807F5FD4 *var_a0_35;
    Struct807F5FD4_unk0 *temp_s1_26;
    Struct807F5FD4_unk0 *temp_s1_62;
    Struct807F5FD4_unk0 *temp_s2_47;
    Struct807F5FD4_unk0 *temp_s2_63;
    Struct807F5FD4_unk0 *temp_v0_115;
    Struct807F5FD4_unk0 *temp_v0_245;
    Struct807F5FD4_unk0 *temp_v1_116;
    Struct807F5FD4_unk0 *temp_v1_246;
    Struct807F5FD4_unk0 *var_v0_141;
    Struct807F5FD4_unk0 *var_v0_74;
    Struct807F5FD4_unk0 *var_v1_142;
    Struct807F5FD4_unk0 *var_v1_34;
    Struct807F5FD4_unk0 *var_v1_75;
    f32 *var_a0_143;
    f32 *var_a0_76;
    f32 temp_f14_159;
    f32 temp_f14_92;
    f64 var_f18_149;
    f64 var_f18_82;
    s32 temp_t0_61;
    s32 temp_t2_65;
    s32 temp_t9_16;
    s32 var_a1_146;
    s32 var_a1_33;
    s32 var_a1_60;
    u32 temp_a2_49;
    void *temp_a0_117;
    void *temp_a0_247;

    temp_t9_16 = (s32) ((s32) (D_global_asm_807F5FD4->unk0[1] - D_global_asm_807F5FD4->unk0[0]) / 12) / 2;
    temp_s1_26 = malloc(temp_t9_16 * 0x24);
    temp_v0_27 = malloc(0x10U);
    var_a1_33 = 0;
    var_v1_34 = temp_s1_26;
    var_a0_35 = temp_v0_27;
    do {
        var_a1_33 += 1;
        var_a0_35->unk0[0] = var_v1_34;
        var_v1_34 += temp_t9_16 * 0xC;
        var_a0_35 += 4;
    } while (var_a1_33 < 4);
    temp_s2_47 = D_global_asm_807F5FD4->unk0[0];
    temp_a2_49 = temp_t9_16 * 0xC;
    sp2C = temp_a2_49;
    sp44 = temp_v0_27;
    memcpy(temp_v0_27->unk0[0], temp_s2_47, temp_a2_49);
    memcpy((void *) temp_v0_27->unk8, &temp_s2_47[temp_t9_16], temp_a2_49);
    var_a1_60 = 0;
    temp_t0_61 = temp_t9_16 & 3;
    temp_s1_62 = temp_v0_27->unk0[1];
    temp_s2_63 = temp_v0_27->unk0[0];
    temp_t2_65 = temp_v0_27->unk8;
    if (temp_t9_16 > 0) {
        if (temp_t0_61 != 0) {
            var_v0_74 = &temp_s1_62[0];
            var_v1_75 = &temp_s2_63[0];
            var_a0_76 = temp_t2_65 + (0 * 0xC);
            var_a1_60 = 1;
            var_f18_82 = (f64) (var_v1_75->unk0 + *var_a0_76) * 0.5;
            if (temp_t0_61 != 1) {
                do {
                    var_a1_60 += 1;
                    var_v0_74 += 0xC;
                    var_v1_75 += 0xC;
                    M2C_FIELD(var_v0_74, f32 *, -0xC) = (f32) var_f18_82;
                    temp_f14_92 = M2C_FIELD(var_a0_76, f32 *, 4);
                    var_a0_76 += 0xC;
                    M2C_FIELD(var_v0_74, f32 *, -8) = (f32) ((f64) (M2C_FIELD(var_v1_75, f32 *, -8) + temp_f14_92) * 0.5);
                    M2C_FIELD(var_v0_74, f32 *, -4) = (f32) ((f64) (M2C_FIELD(var_v1_75, f32 *, -4) + M2C_FIELD(var_a0_76, f32 *, -4)) * 0.5);
                    var_f18_82 = (f64) (var_v1_75->unk0 + M2C_FIELD(var_a0_76, f32 *, 0)) * 0.5;
                } while (temp_t0_61 != var_a1_60);
            }
            temp_v0_115 = var_v0_74 + 0xC;
            temp_v1_116 = var_v1_75 + 0xC;
            temp_a0_117 = var_a0_76 + 0xC;
            M2C_FIELD(temp_v0_115, f32 *, -0xC) = (f32) var_f18_82;
            M2C_FIELD(temp_v0_115, f32 *, -8) = (f32) ((f64) (M2C_FIELD(temp_v1_116, f32 *, -8) + M2C_FIELD(temp_a0_117, f32 *, -8)) * 0.5);
            M2C_FIELD(temp_v0_115, f32 *, -4) = (f32) ((f64) (M2C_FIELD(temp_v1_116, f32 *, -4) + M2C_FIELD(temp_a0_117, f32 *, -4)) * 0.5);
            if (var_a1_60 != temp_t9_16) {
                goto block_7;
            }
        } else {
block_7:
            var_v0_141 = &temp_s1_62[var_a1_60];
            var_v1_142 = &temp_s2_63[var_a1_60];
            var_a0_143 = temp_t2_65 + (var_a1_60 * 0xC);
            var_a1_146 = var_a1_60 + 4;
            var_f18_149 = (f64) (var_v1_142->unk0 + *var_a0_143) * 0.5;
            if (var_a1_146 != temp_t9_16) {
                do {
                    var_a1_146 += 4;
                    var_v0_141 += 0x30;
                    var_v1_142 += 0x30;
                    M2C_FIELD(var_v0_141, f32 *, -0x30) = (f32) var_f18_149;
                    temp_f14_159 = M2C_FIELD(var_a0_143, f32 *, 4);
                    var_a0_143 += 0x30;
                    M2C_FIELD(var_v0_141, f32 *, -0x2C) = (f32) ((f64) (M2C_FIELD(var_v1_142, f32 *, -0x2C) + temp_f14_159) * 0.5);
                    M2C_FIELD(var_v0_141, f32 *, -0x28) = (f32) ((f64) (M2C_FIELD(var_v1_142, f32 *, -0x28) + M2C_FIELD(var_a0_143, f32 *, -0x28)) * 0.5);
                    M2C_FIELD(var_v0_141, f32 *, -0x24) = (f32) ((f64) (M2C_FIELD(var_v1_142, f32 *, -0x24) + M2C_FIELD(var_a0_143, f32 *, -0x24)) * 0.5);
                    M2C_FIELD(var_v0_141, f32 *, -0x20) = (f32) ((f64) (M2C_FIELD(var_v1_142, f32 *, -0x20) + M2C_FIELD(var_a0_143, f32 *, -0x20)) * 0.5);
                    M2C_FIELD(var_v0_141, f32 *, -0x1C) = (f32) ((f64) (M2C_FIELD(var_v1_142, f32 *, -0x1C) + M2C_FIELD(var_a0_143, f32 *, -0x1C)) * 0.5);
                    M2C_FIELD(var_v0_141, f32 *, -0x18) = (f32) ((f64) (M2C_FIELD(var_v1_142, f32 *, -0x18) + M2C_FIELD(var_a0_143, f32 *, -0x18)) * 0.5);
                    M2C_FIELD(var_v0_141, f32 *, -0x14) = (f32) ((f64) (M2C_FIELD(var_v1_142, f32 *, -0x14) + M2C_FIELD(var_a0_143, f32 *, -0x14)) * 0.5);
                    M2C_FIELD(var_v0_141, f32 *, -0x10) = (f32) ((f64) (M2C_FIELD(var_v1_142, f32 *, -0x10) + M2C_FIELD(var_a0_143, f32 *, -0x10)) * 0.5);
                    M2C_FIELD(var_v0_141, f32 *, -0xC) = (f32) ((f64) (M2C_FIELD(var_v1_142, f32 *, -0xC) + M2C_FIELD(var_a0_143, f32 *, -0xC)) * 0.5);
                    M2C_FIELD(var_v0_141, f32 *, -8) = (f32) ((f64) (M2C_FIELD(var_v1_142, f32 *, -8) + M2C_FIELD(var_a0_143, f32 *, -8)) * 0.5);
                    M2C_FIELD(var_v0_141, f32 *, -4) = (f32) ((f64) (M2C_FIELD(var_v1_142, f32 *, -4) + M2C_FIELD(var_a0_143, f32 *, -4)) * 0.5);
                    var_f18_149 = (f64) (var_v1_142->unk0 + M2C_FIELD(var_a0_143, f32 *, 0)) * 0.5;
                } while (var_a1_146 != temp_t9_16);
            }
            temp_v0_245 = var_v0_141 + 0x30;
            temp_v1_246 = var_v1_142 + 0x30;
            temp_a0_247 = var_a0_143 + 0x30;
            M2C_FIELD(temp_v0_245, f32 *, -0x30) = (f32) var_f18_149;
            M2C_FIELD(temp_v0_245, f32 *, -0x2C) = (f32) ((f64) (M2C_FIELD(temp_v1_246, f32 *, -0x2C) + M2C_FIELD(temp_a0_247, f32 *, -0x2C)) * 0.5);
            M2C_FIELD(temp_v0_245, f32 *, -0x28) = (f32) ((f64) (M2C_FIELD(temp_v1_246, f32 *, -0x28) + M2C_FIELD(temp_a0_247, f32 *, -0x28)) * 0.5);
            M2C_FIELD(temp_v0_245, f32 *, -0x24) = (f32) ((f64) (M2C_FIELD(temp_v1_246, f32 *, -0x24) + M2C_FIELD(temp_a0_247, f32 *, -0x24)) * 0.5);
            M2C_FIELD(temp_v0_245, f32 *, -0x20) = (f32) ((f64) (M2C_FIELD(temp_v1_246, f32 *, -0x20) + M2C_FIELD(temp_a0_247, f32 *, -0x20)) * 0.5);
            M2C_FIELD(temp_v0_245, f32 *, -0x1C) = (f32) ((f64) (M2C_FIELD(temp_v1_246, f32 *, -0x1C) + M2C_FIELD(temp_a0_247, f32 *, -0x1C)) * 0.5);
            M2C_FIELD(temp_v0_245, f32 *, -0x18) = (f32) ((f64) (M2C_FIELD(temp_v1_246, f32 *, -0x18) + M2C_FIELD(temp_a0_247, f32 *, -0x18)) * 0.5);
            M2C_FIELD(temp_v0_245, f32 *, -0x14) = (f32) ((f64) (M2C_FIELD(temp_v1_246, f32 *, -0x14) + M2C_FIELD(temp_a0_247, f32 *, -0x14)) * 0.5);
            M2C_FIELD(temp_v0_245, f32 *, -0x10) = (f32) ((f64) (M2C_FIELD(temp_v1_246, f32 *, -0x10) + M2C_FIELD(temp_a0_247, f32 *, -0x10)) * 0.5);
            M2C_FIELD(temp_v0_245, f32 *, -0xC) = (f32) ((f64) (M2C_FIELD(temp_v1_246, f32 *, -0xC) + M2C_FIELD(temp_a0_247, f32 *, -0xC)) * 0.5);
            M2C_FIELD(temp_v0_245, f32 *, -8) = (f32) ((f64) (M2C_FIELD(temp_v1_246, f32 *, -8) + M2C_FIELD(temp_a0_247, f32 *, -8)) * 0.5);
            M2C_FIELD(temp_v0_245, f32 *, -4) = (f32) ((f64) (M2C_FIELD(temp_v1_246, f32 *, -4) + M2C_FIELD(temp_a0_247, f32 *, -4)) * 0.5);
        }
    }
    D_global_asm_807F5FD0 = 3;
    D_global_asm_807F5FD4 = temp_v0_27;
}
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s8 unk34;
    s8 unk35;
    s8 unk36;
    s8 unk37;
} Actor178_race_80025E9C_2;

typedef struct {
    Actor *unk0;
    RaceAdditionalActorData *unk4;
} Actor184_race_80025E9C;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    Actor *unk30;
    Actor *unk34;
} Actor17C_race_80025E9C;

void func_race_8002BC2C(Actor *arg0, s32 arg1, Actor *arg2, void *arg3);

void func_race_80025E9C(Actor *arg0) {
    RaceAdditionalActorData *aaD;
    Actor178_race_80025E9C_2 *a178;
    Actor17C_race_80025E9C *a17C;
    Actor184_race_80025E9C *a184;
    Actor *playerCar;
    Actor *sp40;
    Actor *raceCamera;
    RaceAdditionalActorData *playerAaD;
    s32 const one = 1;

    aaD = arg0->RaaD;
    func_race_8002BBD0(arg0, 2);
    spawnActor(ACTOR_CAR_FACTORY_PLAYER, 0x95);
    playerCar = gLastSpawnedActor;
    playerAaD = playerCar->RaaD;
    func_race_8002BC2C(arg0, one, playerCar, playerAaD);
    playerAaD->unk37 = 0;
    playerAaD->unk27 = 0;
    playerAaD->unk30 = arg0;
    playerAaD->unk36 = 1;
    playerAaD->unk28 = 0;
    a17C = (Actor17C_race_80025E9C *) playerCar->unk178;
    sp40 = func_global_asm_807271F4(one, 0, 0, 0, 0, 0, 0);
    a17C->unk30 = sp40;
    a184 = (Actor184_race_80025E9C *) sp40->unk184;
    a184->unk4 = playerAaD;
    a184->unk0 = playerCar;
    spawnActor(ACTOR_CAMERA_CARRACE, 0);
    raceCamera = gLastSpawnedActor;
    a17C->unk34 = raceCamera;
    a178 = (Actor178_race_80025E9C_2 *) sp40->unk178;
    func_race_8002BC2C(arg0, 0, sp40, a178);
    a178->unk37 = 0;
    a178->unk27 = one;
    a178->unk30 = arg0;
    a178->unk36 = 0;
    a17C = (Actor17C_race_80025E9C *) sp40->unk17C;
    a17C->unk30 = playerCar;
    a17C->unk34 = raceCamera;
    a178 = (Actor178_race_80025E9C_2 *) raceCamera->RaaD;
    a178->unk30 = arg0;
    a17C = raceCamera->unk178;
    a17C->unk30 = playerCar;
    D_global_asm_80750AC4 = 0;
    aaD->unk25 = one;
}

void func_race_80025FDC(void) {
    func_race_8002597C();
    func_race_8002CFF0();
}

void func_race_80026004(RaceStruct1 *arg0, u8 arg1, f32 arg2) {
    arg0->unk10 = arg1;
    arg0->unk14 = arg2;
    playSound(0x1EB, 0x7FFF, 64.0f, 1.0f, 0, 0);
}

void func_race_80026050(RaceStruct6 *arg0, RaceStruct6 *arg1, s32 arg2) {
    if (arg2 != (arg0->unk2 + 1)) {
        arg0->unk2++;
    } else {
        arg0->unk2 = 0;
        if (arg1 != 0) {
            arg1->unk37++;
        }
    }
    if (arg1 != 0) {
        arg1->unk3A = arg0->unk2 + 1;
    }
}

void func_race_80026098(Struct80026098 *arg0, Struct80026098 *arg1) {
    s16 sp2E;
    f32 temp;
    f32 sp24;

    sp2E = (func_global_asm_80665E48(arg0->unk0, arg0->unk8, arg1->unk0, arg1->unk8) * 2048.0) / M_PIF;
    temp = sqrtf(((arg1->unk8 - arg0->unk8) * (arg1->unk8 - arg0->unk8)) + ((arg1->unk0 - arg0->unk0) * (arg1->unk0 - arg0->unk0)));
    sp24 = gCurrentActorPointer->unkB8 * 0.03 * temp;
    gCurrentActorPointer->x_position = arg1->unk0 + (sp24 * func_global_asm_80612794(sp2E));
    gCurrentActorPointer->z_position = arg1->unk8 + (sp24 * func_global_asm_80612790(sp2E));
    gCurrentActorPointer->y_position = (0.8 * (arg0->unk4 - gCurrentActorPointer->y_position)) + gCurrentActorPointer->y_position;
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 unkC;
    s32 unk10;
    s32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
} Struct800261E0_arg0;

void func_race_800261E0(Struct800261E0_arg0 *arg0) {
    s16 temp;
    s16 sp24;
    f32 sp20;
    f32 temp_f0;
    s16 temp_t2;

    temp_t2 = ((arg0->unk18 + arg0->unkC));
    sp24 = func_global_asm_806CC10C(0, arg0->unk1C);
    temp_t2 &= 0xFFF;
    sp20 = func_global_asm_80612790(temp_t2);
    temp_f0 = func_global_asm_80612794(temp_t2);
    gCurrentActorPointer->y_rotation = gCurrentActorPointer->unkEE + temp_t2;
    gCurrentActorPointer->y_rotation &= 0xFFF;
    gCurrentActorPointer->z_rotation = sp24 * sp20;
    gCurrentActorPointer->z_rotation = gCurrentActorPointer->z_rotation + arg0->unk20;
    gCurrentActorPointer->z_rotation &= 0xFFF;
    gCurrentActorPointer->x_rotation = sp24 * temp_f0;
    gCurrentActorPointer->x_rotation = gCurrentActorPointer->x_rotation + arg0->unk24;
    gCurrentActorPointer->x_rotation &= 0xFFF;
}

#if 1 // NMDRAFT func_race_80026354
#pragma GLOBAL_ASM("asm/nonmatchings/race/code_1770/func_race_80026354.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_8068EB3C(f32, f32, f32, Struct807F5FD4_unk0 *, Struct807F5FD4_unk0 *, Struct807F5FD4_unk0 *, Struct807F5FD4_unk0 *, Struct80026098 *, f32 *, f32 *); /* extern */
M2C_UNK func_race_800257A4(RaceStruct6 *, Struct80026098 *, f32 *, s32, s32); /* extern */
extern M2C_UNK func_global_asm_8071A674;

void func_race_80026354(RaceStruct6 *arg0, RaceStruct6 *arg1, u8 arg2) {
    s32 sp9C;
    s32 sp98;
    s32 sp94;
    Struct807F5FD4_unk0 *sp90;
    Struct807F5FD4_unk0 *sp8C;
    Struct807F5FD4_unk0 *sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    Struct80026098 sp6C;
    f32 sp68;
    f32 sp60;
    u8 sp57;
    s16 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    Struct807F5FD4_unk0 *sp40;
    Struct807F5FD4_unk0 *temp_a1_101;
    Struct807F5FD4_unk0 *temp_t0_125;
    Struct807F5FD4_unk0 *temp_t0_162;
    Struct807F5FD4_unk0 *temp_t0_480;
    Struct807F5FD4_unk0 *temp_t0_546;
    Struct807F5FD4_unk0 *temp_t1_87;
    f32 temp_f0_193;
    f32 temp_f0_297;
    f32 temp_f0_551;
    f32 temp_f12_556;
    f32 temp_f14_257;
    f32 temp_f2_256;
    f32 temp_f2_554;
    f32 var_f12_164;
    f64 var_f10_448;
    s32 temp_lo_71;
    s32 temp_t9_444;
    s32 temp_v0_341;
    s32 temp_v0_345;
    s32 temp_v0_74;
    s32 temp_v0_78;
    u8 temp_a0_105;
    u8 temp_t4_509;
    u8 temp_v0_176;
    u8 temp_v0_374;
    u8 temp_v1_59;

    temp_v1_59 = M2C_FIELD(arg0, u8 *, 0);
    temp_lo_71 = (s32) (M2C_FIELD(&D_global_asm_807F5FD4->unk0[temp_v1_59], s32 *, 4) - M2C_FIELD(&D_global_asm_807F5FD4->unk0[temp_v1_59], Struct807F5FD4_unk0 **, 0)) / 12;
    sp9C = temp_lo_71;
    temp_v0_74 = func_race_80025770(temp_lo_71, (s32) arg0->unk2);
    sp98 = temp_v0_74;
    temp_v0_78 = func_race_80025770(temp_lo_71, temp_v0_74);
    sp94 = temp_v0_78;
    temp_t1_87 = D_global_asm_807F5FD4->unk0[M2C_FIELD(arg0, u8 *, 0)];
    sp84 = &temp_t1_87[temp_v0_78];
    temp_a1_101 = &temp_t1_87[arg0->unk2];
    sp60 = (f32) gCurrentActorPointer->unkEE;
    temp_a0_105 = arg0->unk39;
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        gCurrentActorPointer->position.f[0] = temp_a1_101->unk0;
        gCurrentActorPointer->position.f[1] = temp_a1_101->unk4;
        gCurrentActorPointer->position.f[2] = temp_a1_101->unk8;
        gCurrentActorPointer->unkB8 = 0.0f;
        temp_t0_125 = &temp_t1_87[sp98];
        sp90 = temp_t1_87;
        sp8C = temp_a1_101;
        sp57 = temp_a0_105;
        gCurrentActorPointer->y_rotation = (s16) (s32) (((f64) func_global_asm_80665E48(temp_t0_125->unk0, temp_t0_125->unk8, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[2]) * 2048.0) / 3.1415927410125732);
        gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
        arg0->unk10[2] = 0;
    }
    temp_t0_162 = &temp_t1_87[sp98];
    if (temp_a0_105 != 0) {
        var_f12_164 = 0.0f;
        arg0->unk39 -= 1;
        gCurrentActorPointer->unkB8 = 0.0f;
        arg0->unk10[1] = 0.0f;
        M2C_FIELD(arg0, u8 *, 0x10) = 0U;
    } else {
        var_f12_164 = arg1->unk4;
    }
    temp_v0_176 = M2C_FIELD(arg0, u8 *, 0x10);
    if (temp_v0_176 != 0) {
        M2C_FIELD(arg0, u8 *, 0x10) = (u8) (temp_v0_176 - 1);
    } else {
        arg0->unk10[1] = (f32) ((f64) arg0->unk10[1] * 0.7);
    }
    temp_f0_193 = gCurrentActorPointer->unkB8;
    gCurrentActorPointer->unkB8 = temp_f0_193 + (var_f12_164 - (f32) ((f64) (temp_f0_193 * temp_f0_193 * 0.0033333334f) + 0.2));
    if (gCurrentActorPointer->unkB8 < 0.0f) {
        gCurrentActorPointer->unkB8 = 0.0f;
    }
    sp90 = temp_t1_87;
    sp40 = temp_t0_162;
    sp8C = temp_a1_101;
    sp68 = (f32) (((f64) func_global_asm_80665E48(temp_t0_162->unk0, temp_t0_162->unk8, temp_a1_101->unk0, temp_a1_101->unk8) * 2048.0) / 3.1415927410125732);
    sp78 = (func_global_asm_80612794(gCurrentActorPointer->unkEE) * gCurrentActorPointer->unkB8) + gCurrentActorPointer->position.f[0];
    sp80 = (func_global_asm_80612790(gCurrentActorPointer->unkEE) * gCurrentActorPointer->unkB8) + gCurrentActorPointer->position.f[2];
    sp7C = gCurrentActorPointer->position.f[1];
    temp_f2_256 = sp8C->unk0 - temp_t0_162->unk0;
    temp_f14_257 = sp8C->unk8 - temp_t0_162->unk8;
    arg0->unk10[3] = (f32) func_global_asm_806CC190((s16) (s32) arg0->unk10[3], (s16) (s32) (((f64) func_global_asm_80611BB4(sp8C->unk4 - temp_t0_162->unk4, sqrtf((temp_f2_256 * temp_f2_256) + (temp_f14_257 * temp_f14_257))) * 2048.0) / 3.1415927410125732), 3.0f);
    temp_f0_297 = gCurrentActorPointer->unkB8;
    if ((f64) temp_f0_297 > 0.001) {
        sp40 = temp_t0_162;
        gCurrentActorPointer->unkEE = func_global_asm_806CC190(gCurrentActorPointer->unkEE, (s16) (s32) sp68, 50.0f / temp_f0_297);
    }
    if (func_global_asm_8068EB3C(sp78, sp7C, sp80, sp8C, temp_t0_162, temp_t0_162, sp84, &sp6C, &sp6C.unk4, &sp6C.unk8) != 0) {
        func_race_80026050(arg0, arg1, sp9C);
        temp_v0_341 = func_race_80025770(sp9C, (s32) arg0->unk2);
        sp98 = temp_v0_341;
        temp_v0_345 = func_race_80025770(sp9C, temp_v0_341);
        sp94 = temp_v0_345;
        sp8C = &sp90[arg0->unk2];
        sp84 = &sp90[temp_v0_345];
    }
    if (M2C_FIELD(arg0, u8 *, 1) != M2C_FIELD(arg0, u8 *, 0)) {
        func_race_800257A4(arg0, &sp6C, &sp78, sp98, sp94);
    } else {
        temp_v0_374 = M2C_FIELD(arg0, u8 *, 4);
        if (temp_v0_374 != 0) {
            M2C_FIELD(arg0, u8 *, 4) = (u8) (temp_v0_374 - 1);
        }
    }
    func_race_80026098(&sp6C, (Struct80026098 *) &sp78);
    sp54 = func_global_asm_806CC10C(gCurrentActorPointer->unkEE, (s16) (s32) sp60);
    arg0->unk28 = M2C_BITWISE(s32, (m2c_bits_to_f32(arg0->unk28) + (-0.04f * gCurrentActorPointer->unkB8 * (f32) sp54 * func_global_asm_80612790((s16) (s32) arg0->unk10[2]))));
    arg0->unk28 = M2C_BITWISE(s32, (m2c_bits_to_f32(arg0->unk28) - (10.0f * gCurrentActorPointer->unkB8 * func_global_asm_80612794((s16) (s32) arg0->unk10[2]))));
    arg0->unk28 = M2C_BITWISE(s32, (m2c_bits_to_f32(arg0->unk28) * 0.7f));
    arg0->unk10[2] = M2C_BITWISE(s32, (m2c_bits_to_f32(arg0->unk10[2]) + m2c_bits_to_f32(arg0->unk28)));
    func_race_800261E0((Struct800261E0_arg0 *) arg0);
    if (arg2 != 0) {
        temp_t9_444 = func_global_asm_806119A0() & 0xFF;
        var_f10_448 = (f64) temp_t9_444;
        if (temp_t9_444 < 0) {
            var_f10_448 += 4294967296.0;
        }
        if ((var_f10_448 < ((f64) gCurrentActorPointer->unkB8 * 0.3)) && (M2C_FIELD(arg0, u8 *, 1) == M2C_FIELD(arg0, u8 *, 0))) {
            temp_t0_480 = &sp90[sp98];
            func_global_asm_8068EB3C(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], sp8C, temp_t0_480, temp_t0_480, sp84, (Struct80026098 *) &sp50, &sp4C, &sp48);
            func_global_asm_80714950((s32) gCurrentActorPointer);
            func_global_asm_8071498C(&func_global_asm_8071A674);
            temp_t4_509 = *D_race_8002FBC0 + 1;
            D_race_8002FBB0[*D_race_8002FBC0] = drawSpriteAtPosition(&D_global_asm_8072006C, 0.4f, sp50, sp4C, sp48);
            *D_race_8002FBC0 = temp_t4_509;
            *D_race_8002FBC0 = (u8) ((s32) (temp_t4_509 & 0xFF) % 4);
            playSoundAtPosition(sp50, sp4C, sp48, 0x8A, 0x96U, 0x7F, 0x14U, 0x50U, 0.3f, 0U);
        }
    }
    if (arg1 != NULL) {
        temp_t0_546 = &sp90[sp98];
        temp_f0_551 = gCurrentActorPointer->position.f[0] - temp_t0_546->unk0;
        temp_f2_554 = gCurrentActorPointer->position.f[1] - temp_t0_546->unk4;
        temp_f12_556 = gCurrentActorPointer->position.f[2] - temp_t0_546->unk8;
        M2C_FIELD(arg1, f32 *, 0x40) = (f32) ((temp_f0_551 * temp_f0_551) + (temp_f2_554 * temp_f2_554) + (temp_f12_556 * temp_f12_556));
    }
}
#endif

typedef struct {
    u8 unk0[0x29 - 0x0];
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    Actor *unk2C;
} Struct80026B20;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
} A178_race_80026B20;

typedef struct {
    s32 unk0;
    s32 unk4;
    Actor *unk8;
    Actor *unkC;
} A17C_race_80026B20;

void func_race_80026B20(Struct80026B20 *arg0) {
    A178_race_80026B20 *a178_2;
    A178_race_80026B20 *a178;
    A17C_race_80026B20 *a17C;

    if (arg0->unk2C == NULL && arg0->unk2A != 0) {
        a178 = gCurrentActorPointer->unk178;
        arg0->unk2A--;
        spawnActor(ACTOR_MISSILE_CAR, 0x96);
        a178_2 = gLastSpawnedActor->unk178;
        a17C = gLastSpawnedActor->unk17C;
        a17C->unkC = gCurrentActorPointer;
        a17C->unk8 = func_race_8002D360(gCurrentActorPointer);
        arg0->unk2C = gLastSpawnedActor;
        gLastSpawnedActor->x_position = gCurrentActorPointer->x_position;
        gLastSpawnedActor->y_position = gCurrentActorPointer->y_position;
        gLastSpawnedActor->z_position = gCurrentActorPointer->z_position;
        gLastSpawnedActor->unkEE = gCurrentActorPointer->unkEE;
        gLastSpawnedActor->y_rotation = gCurrentActorPointer->y_rotation;
        gLastSpawnedActor->unkB8 = gCurrentActorPointer->unkB8;
        *a178_2 = *a178;
        playSound(0x18B, 0x7FFF, 64.0f, 1.0f, 0, 0);
    } else {
        playSound(0xE2, 0x7FFF, 64.0f, 1.0f, 0, 0);
    }
    arg0->unk29 = 0;
}

void func_race_80026CA8(void) {
    func_global_asm_80604CBC(gCurrentActorPointer, 0x12D, 0, 1, 0, 0xFF, 1.0f, 0);
    func_global_asm_80604CBC(gCurrentActorPointer, 0x12E, 0, 1, 1, 0xFF, 1.0f, 0);
}

void func_race_80026D2C(f32 arg0) {
    s16 temp;
    s32 pad;
    temp = D_global_asm_80770628[gCurrentActorPointer->unk6E[0]];
    D_global_asm_80770B68[temp] = (arg0 / 20.0) + 1.0;
    D_global_asm_80770BC0[temp] = 1.0f;
    temp = D_global_asm_80770628[gCurrentActorPointer->unk70];
    gCurrentActorPointer->unk74 = arg0 / 20.0;
    if (gCurrentActorPointer->unk74 > 1.0) {
        gCurrentActorPointer->unk74 = 1.0f;
    }
    if (gCurrentActorPointer->unk74 < 0.0) {
        gCurrentActorPointer->unk74 = 0.0f;
    }

    if (D_global_asm_80770BC0[temp] == 0.0f) {
        D_global_asm_80770B68[temp] = ((((u32)func_global_asm_806119A0() / 4294967295.0) * 0.05) + 0.975) * (0.2 + (arg0 / 15.0));
        D_global_asm_80770BC0[temp] = 3.0f;
    }
}

Gfx *func_race_80026EE4(Gfx *dl, Actor *arg1) {
    return func_race_8002CAC8(dl, arg1, arg1->RaaD);
}

// close
#if 1 // NMDRAFT func_race_80026F04
#pragma GLOBAL_ASM("asm/nonmatchings/race/code_1770/func_race_80026F04.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_race_80026354(void *, void *, M2C_UNK); /* extern */

void func_race_80026F04(void) {
    void *sp78;
    s32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    s32 sp44;
    Actor *temp_s0_323;
    f32 temp_f0_183;
    f32 temp_f0_210;
    f32 temp_f0_338;
    f32 temp_f14_340;
    f32 temp_f2_339;
    f32 var_f12_329;
    f64 var_f8_161;
    s16 var_s0_180;
    s32 var_v0_290;
    s32 var_v1_291;
    u16 temp_a0_136;
    u8 temp_t2_155;
    u8 temp_v0_105;
    u8 temp_v0_125;
    u8 temp_v0_205;
    u8 temp_v0_321;
    u8 temp_v0_395;
    u8 temp_v1_32;
    void *temp_s1_24;
    void *temp_t6_23;

    temp_t6_23 = gCurrentActorPointer->AAD_as_array[1];
    temp_s1_24 = gCurrentActorPointer->AAD_as_array[0];
    sp78 = temp_t6_23;
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        temp_v1_32 = *temp_t6_23;
        M2C_FIELD(temp_s1_24, s8 *, 0x2A) = 3;
        gCurrentActorPointer->noclip_byte = 0x3C;
        M2C_FIELD(sp78, s16 *, 2) = func_race_8002578C((s32) (M2C_FIELD(&D_global_asm_807F5FD4->unk0[temp_v1_32], s32 *, 4) - M2C_FIELD(&D_global_asm_807F5FD4->unk0[temp_v1_32], Struct807F5FD4_unk0 **, 0)) / 12, 0);
        func_race_80026354(sp78, temp_s1_24, 1);
        if ((gameIsInDKTVMode() != 0) || (isFlagSet(0x12, 2U) != 0)) {
            setAction(0x4B, gCurrentActorPointer, M2C_FIELD(temp_s1_24, u8 *, 0x28));
        } else {
            func_global_asm_806F397C(gPlayerPointer, gCurrentActorPointer, 0, 0x4B);
        }
        func_global_asm_8066EA90(gCurrentActorPointer, 2);
        func_race_80026CA8();
    }
    if ((D_global_asm_807FBD70 == 5) && (M2C_FIELD(sp78, u8 *, 0x39) == 0)) {
        if (M2C_FIELD(temp_s1_24, u8 *, 0x34) == 2) {
            func_global_asm_8072DB68(3);
        }
        M2C_FIELD(sp78, u8 *, 0x39) = 0x1EU;
    }
    if (M2C_FIELD(temp_s1_24, u8 *, 0x35) == 0) {
        temp_v0_105 = M2C_FIELD(temp_s1_24, u8 *, 0x34);
        if (temp_v0_105 == 1) {
            func_global_asm_806F8BC4(0xB, 1U, 0);
            M2C_FIELD(temp_s1_24, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s1_24, u8 *, 0x35) + 1);
        } else if (temp_v0_105 == 5) {
            func_global_asm_806F8D58(0xB, 0);
            M2C_FIELD(temp_s1_24, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s1_24, u8 *, 0x35) + 1);
        }
    }
    temp_v0_125 = M2C_FIELD(temp_s1_24, u8 *, 0x34);
    if (temp_v0_125 == 1) {
        temp_a0_136 = M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s1_24, void **, 0x30), void **, 0x174), u16 *, 0x1C);
        if ((temp_a0_136 == 8) || (temp_a0_136 == 0x13)) {
            playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x187, 0xFFU, 0x7F, 0U, 0U, 0.3f, 0U);
        }
        temp_t2_155 = M2C_FIELD(temp_s1_24, u8 *, 0x26);
        var_f8_161 = (f64) temp_t2_155;
        if ((s32) temp_t2_155 < 0) {
            var_f8_161 += 4294967296.0;
        }
        func_race_80026D2C((f32) (var_f8_161 * 1.5));
    } else if ((s32) temp_v0_125 < 5) {
        var_s0_180 = 0;
        if (M2C_FIELD(temp_s1_24, u8 *, 0x26) != 0) {
            temp_f0_183 = func_race_8002D2C0(temp_s1_24);
            if (temp_f0_183 != 0.0f) {
                func_race_80026004((RaceStruct1 *) sp78, 0x1EU, (1.5f * temp_f0_183) + 1.5f);
            }
            M2C_FIELD(temp_s1_24, u8 *, 0x26) = 0U;
        }
        temp_v0_205 = M2C_FIELD(sp78, u8 *, 0x39);
        if (temp_v0_205 != 0) {
            temp_f0_210 = (f32) temp_v0_205;
            if (temp_f0_210 > 10.0f) {
                var_s0_180 = (s16) (s32) ((temp_f0_210 - 10.0f) * 204.8f);
                M2C_FIELD(sp78, f32 *, 0x20) = (f32) (func_global_asm_80612794(var_s0_180) * 300.0f);
                M2C_FIELD(sp78, f32 *, 0x24) = (f32) (func_global_asm_80612794((s16) (var_s0_180 * 2)) * 300.0f);
            } else {
                M2C_FIELD(sp78, f32 *, 0x20) = 0.0f;
                M2C_FIELD(sp78, f32 *, 0x24) = 0.0f;
            }
        }
        func_race_80026354(sp78, temp_s1_24, 1);
        gCurrentActorPointer->position.f[1] += 20.0f * func_global_asm_80612794((s16) (s32) ((f32) var_s0_180 * 0.5f));
        func_race_80026D2C(gCurrentActorPointer->unkB8);
    } else if (temp_v0_125 == 5) {
        var_v0_290 = 0;
        var_v1_291 = 0;
        gCurrentActorPointer->object_properties_bitfield &= ~4;
        gCurrentActorPointer->unkB8 = 0.0f;
        do {
            if (M2C_FIELD((gCurrentActorPointer + var_v1_291), s16 *, 0x6E) != -1) {
                sp5C = var_v0_290;
                sp44 = var_v1_291;
                func_global_asm_80605314(gCurrentActorPointer, var_v0_290 & 0xFF);
            }
            var_v0_290 += 1;
            var_v1_291 += 2;
        } while (var_v0_290 != 2);
    }
    if (M2C_FIELD(temp_s1_24, u8 *, 0x29) != 0) {
        func_race_80026B20((Struct80026B20 *) temp_s1_24);
    }
    temp_v0_321 = M2C_FIELD(temp_s1_24, u8 *, 0x34);
    temp_s0_323 = gCurrentActorPointer;
    if ((s32) temp_v0_321 < 5) {
        if (temp_v0_321 == 2) {
            var_f12_329 = 10.0f;
        } else {
            var_f12_329 = -200.0f;
        }
        temp_f0_338 = temp_s0_323->position.f[0];
        temp_f2_339 = temp_s0_323->position.f[2];
        temp_f14_340 = temp_s0_323->position.f[1] + var_f12_329;
        sp54 = temp_f14_340;
        sp58 = temp_f0_338;
        sp50 = temp_f2_339;
        func_global_asm_806F4D70(M2C_FIELD(temp_s1_24, u8 *, 0x28), temp_f0_338, temp_f14_340, temp_f2_339, 12.0f);
        func_global_asm_806F4DC0((s32) M2C_FIELD(temp_s1_24, u8 *, 0x28), (f32) ((f64) (temp_f0_338 + gCurrentActorPointer->unk88) * 0.5), M2C_BITWISE(u8, temp_f14_340), (f32) ((f64) (temp_f2_339 + gCurrentActorPointer->unk90) * 0.5), 12.0f, M2C_ERROR(/* Unable to find stack arg 0x14 in block */), M2C_ERROR(/* Unable to find stack arg 0x18 in block */));
    }
    if (temp_s0_323->object_properties_bitfield & 4) {
        func_global_asm_8068ECF4(1, 0xC8U);
        func_global_asm_8068ECF4(2, 0xC8U);
    }
    renderActor(temp_s0_323, 0U);
    temp_v0_395 = M2C_FIELD(temp_s1_24, u8 *, 0x34);
    if (((s32) temp_v0_395 > 0) && ((s32) temp_v0_395 < 5)) {
        addActorToTextOverlayRenderArray(func_race_80026EE4, gCurrentActorPointer, 3U);
    }
}
#endif

s32 func_global_asm_806F4DC0(s32, f32, u8, f32, f32, f32, f32);
f32 func_race_8002D2C0(void *);
extern u8 D_global_asm_807FBD70;

typedef struct {
    u8 unk0[0x26 - 0x0];
    u8 unk26; // Used
    u8 unk27;
    u8 unk28; // Used
    u8 unk29; // Used
    u8 unk2A; // Used
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    Actor *unk30; // Used
    u8 unk34; // Used
    u8 unk35; // Used
} AAD_80026F04;

typedef struct {
    u8 unk0; // Used
    u8 unk1;
    s16 unk2; // Used
    u8 unk4[0x20 - 0x4];
    f32 unk20; // Used
    f32 unk24; // Used
    u8 unk28[0x39 - 0x28];
    u8 unk39; // Used
} A178_80026F04;

/*
void func_race_80026F04(void) {
    f32 temp_f0;
    A178_80026F04 *a178;
    f32 x;
    f32 y;
    f32 z;
    f32 var_f12;
    s16 var_s0;
    s32 i;
    u16 temp_a0;
    AAD_80026F04 *aaD;
    s32 temp;

    aaD = gCurrentActorPointer->additional_actor_data;
    a178 = gCurrentActorPointer->unk178;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        Struct807F5FD4_unk0 *temp7F5unk0 = &D_global_asm_807F5FD4->unk0;
        temp = (temp7F5unk0[a178->unk0].unk4_s32 - temp7F5unk0[a178->unk0].unk0_s32) / 12;
        aaD->unk2A = 3;
        gCurrentActorPointer->noclip_byte = 0x3C;
        a178->unk2 = func_race_8002578C(temp, 0);
        func_race_80026354(a178, aaD, 1);
        if ((gameIsInDKTVMode()) || (isFlagSet(TEMPFLAG_FACTORY_CAR_RACE_INTRO, FLAG_TYPE_TEMPORARY))) {
            setAction(0x4B, gCurrentActorPointer, aaD->unk28);
        } else {
            func_global_asm_806F397C(gPlayerPointer, gCurrentActorPointer, 0, 0x4B);
        }
        func_global_asm_8066EA90(gCurrentActorPointer, 2);
        func_race_80026CA8();
    }
    if ((D_global_asm_807FBD70 == 5) && (a178->unk39 == 0)) {
        if (aaD->unk34 == 2) {
            func_global_asm_8072DB68(3);
        }
        a178->unk39 = 0x1E;
    }
    if (aaD->unk35 == 0) {
        if (aaD->unk34 == 1) {
            func_global_asm_806F8BC4(0xB, 1, 0);
            aaD->unk35++;
        } else if (aaD->unk34 == 5) {
            func_global_asm_806F8D58(0xB, 0);
            aaD->unk35++;
        }
    }
    if (aaD->unk34 == 1) {
        Actor *tempActor = aaD->unk30;
        RaceAdditionalActorData *tempRaaD = tempActor->RaaD;
        temp_a0 = tempRaaD->unk1C;
        if ((temp_a0 == 8) || (temp_a0 == 0x13)) {
            playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x187, 0xFF, 0x7F, 0, 0, 0.3f, 0);
        }
        func_race_80026D2C(aaD->unk26 * 1.5);
    } else if (aaD->unk34 < 5) {
        var_s0 = 0;
        if (aaD->unk26 != 0) {
            temp_f0 = func_race_8002D2C0(aaD);
            if (temp_f0 != 0.0f) {
                func_race_80026004(a178, 0x1E, (1.5f * temp_f0) + 1.5f);
            }
            aaD->unk26 = 0;
        }
        if (a178->unk39 != 0) {
            if (a178->unk39 > 10.0f) {
                var_s0 = (a178->unk39 - 10.0f) * 204.8f;
                a178->unk20 = func_global_asm_80612794(var_s0) * 300.0f;
                a178->unk24 = func_global_asm_80612794(var_s0 * 2) * 300.0f;
            } else {
                a178->unk20 = 0.0f;
                a178->unk24 = 0.0f;
            }
        }
        func_race_80026354(a178, aaD, 1);
        gCurrentActorPointer->y_position += 20.0f * func_global_asm_80612794(var_s0 * 0.5f);
        func_race_80026D2C(gCurrentActorPointer->unkB8);
    } else if (aaD->unk34 == 5) {
        gCurrentActorPointer->object_properties_bitfield &= ~4;
        gCurrentActorPointer->unkB8 = 0.0f;
        for (i = 0; i != 2; i++) {
            if (gCurrentActorPointer->unk6E[i] != -1) {
                func_global_asm_80605314(gCurrentActorPointer, i);
            }
        }
    }
    if (aaD->unk29 != 0) {
        func_race_80026B20(aaD);
    }
    if (aaD->unk34 < 5) {
        if (aaD->unk34 == 2) {
            var_f12 = 10.0f;
        } else {
            var_f12 = -200.0f;
        }
        x = gCurrentActorPointer->x_position;
        y = gCurrentActorPointer->y_position + var_f12;
        z = gCurrentActorPointer->z_position;
        func_global_asm_806F4D70(aaD->unk28, x, y, z, 12.0f);
        func_global_asm_806F4DC0(0, y, aaD->unk28, (x + gCurrentActorPointer->unk88) * 0.5, y, (z + gCurrentActorPointer->unk90) * 0.5, 12.0f);
    }
    if (gCurrentActorPointer->object_properties_bitfield & 4) {
        func_global_asm_8068ECF4(1, 0xC8);
        func_global_asm_8068ECF4(2, 0xC8);
    }
    renderActor(gCurrentActorPointer, 0);
    if ((aaD->unk34 > 0) && (aaD->unk34 < 5)) {
        addActorToTextOverlayRenderArray(func_race_80026EE4, gCurrentActorPointer, 3);
    }
}
*/

void func_race_800274C0(void) {
    AAD_race_800274C0 *sp4C;
    Actor178 *sp48;
    s32 temp;
    Actor17C *temp_s1;
    u8 temp2[3];
    u8 var_v1;

    var_v1 = FALSE;
    sp4C = gCurrentActorPointer->additional_actor_data;
    sp48 = gCurrentActorPointer->unk178;
    temp_s1 = gCurrentActorPointer->unk17C;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        temp_s1->unk0_u16[0] = 0x78;
        gCurrentActorPointer->object_properties_bitfield |= 0x10;
        gCurrentActorPointer->noclip_byte = 0x3C;
        sp4C->unk4 = 5.0f;
    }
    if (D_global_asm_807FBB70.unk200 == 9 || D_global_asm_807FBB70.unk15 != 0 || D_global_asm_807FBB70.unk200 == 5) {
        func_global_asm_807149B8(1);
        drawSpriteAtPosition(&D_global_asm_80720340, 3.0f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
        playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0xF6, 0xFF, 0x7F, 0x14, 0x32, 0.3f, 0);
        var_v1 = TRUE;
    }
    func_race_80026354(sp48, sp4C, 0);
    gCurrentActorPointer->y_position += 5.0f;
    if (temp_s1->unk0_u16[0] != 0) {
        func_global_asm_807149B8(1);
        drawSpriteAtPosition(&D_global_asm_8071FFA0, 1.0f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 10.0f, gCurrentActorPointer->z_position);
        temp_s1->unk0_u16[0]--;
        if (!(temp_s1->unk0_u16[0])) {
            var_v1 = TRUE;
        }
    }
    if (var_v1) {
        func_race_8002D338(gCurrentActorPointer, temp_s1);
    }
    renderActor(gCurrentActorPointer, 0);
}
