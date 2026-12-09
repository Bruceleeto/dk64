#include "common.h"

typedef struct {
    u8 pad0[0x10 - 0x0];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    f32 unk14;
} RaceStruct1;

extern s16 D_global_asm_80770628[];
extern f32 D_global_asm_80770B68[];
extern f32 D_global_asm_80770BC0[];

typedef struct RaceStruct15 {
    u8 unk0;
    u8 unk1;
    u16 unk2;
} RaceStruct15;

typedef struct {
    u8 unk0[0x37 - 0x0];
    s8 unk37;
    u8 unk38;
    u8 unk39;
    u16 unk3A;
} Struct80027BD0_arg1;

typedef struct {
    u8 unk0[0x24 - 0x0];
    u8 unk24;
} Struct80027BD0_arg2;

typedef struct {
    u8 unk0;
} A180_race_800280E8;

typedef struct {
    u8 unk0[0x14 - 0x0];
    f32 unk14;
} A184_race_800280E8;

typedef struct {
    u8 unk0[0x30 - 0x0];
    Actor *unk30;
} Struct800280E8;

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
} Struct80028E20_arg0;

typedef struct {
    s32 unk0;
    f32 unk4;
    u8 unk8[0x34 - 0x8];
    u8 unk34;
} A178_race_80029054;

typedef struct {
    u8 unk0[0x30 - 0x0];
    Actor *unk30;
} A17C_race_80029054;

// .data
typedef struct {
    f32 unk0;
    f32 unk4;
} Struct8002FBD0;

static Struct8002FBD0 D_race_8002FBD0[] = {
    { -1000.0f, 0.6999999881f },
    { -200.0f, 1.200000048f },
    { -70.0f, 1.200000048f },
    { 0.0f, 1.200000048f },
    { 500.0f, 1.200000048f },
    { 1000.0f, 2.400000095f },
};

static f32 D_race_8002FC00[] = {
    0.7f,
    1.2f,
    2.4f,
};

static s32 D_race_8002FC0C[] = {
    0x00000002,
    0x00000001,
    0x00000004,
    0x00000003,
    0x00000000, // PADDING
};

s32 func_race_800276B0(s32 arg0, RaceStruct15 *arg1, RaceStruct15 *arg2) {
    s32 var_v0;
    s32 sign;
    s32 var_v1;

    var_v1 = arg2->unk2 - arg1->unk2;
    if (var_v1 > 0) {
        var_v0 = var_v1;
    } else {
        var_v0 = -var_v1;
    }
    if ((arg0 / 2) < var_v0) {
        if (var_v1 >= 0) {
            sign = 1;
        } else {
            sign = -1;
        }
        var_v1 -= sign * arg0;
    }
    return var_v1;
}

// Similar to below
#if 1 // NMDRAFT func_race_80027710
#pragma GLOBAL_ASM("asm/nonmatchings/race/code_36B0/func_race_80027710.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_8068EB3C(f32, f32, Struct807F5FD4_unk0 *, M2C_UNK, s32, Struct807F5FD4_unk0 *, Struct807F5FD4_unk0 *, Struct807F5FD4_unk0 *, void *, f32 *, f32 *, f32 *); /* extern */

f32 func_race_80027710(s32 arg0, s32 arg1, RaceStruct15 *arg2) {
    s32 sp74;
    Struct807F5FD4_unk0 *sp68;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    Struct807F5FD4_unk0 *sp48;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp30;
    Struct807F5FD4_unk0 *temp_a0_33;
    Struct807F5FD4_unk0 *temp_a3_37;
    Struct807F5FD4_unk0 *temp_v1_23;
    f32 temp_f0_52;
    f32 temp_f14_61;
    f32 temp_f16_71;
    f32 temp_f18_77;
    f32 temp_f2_56;
    f32 temp_f6_72;
    s32 temp_lo_29;
    s32 temp_v0_7;

    temp_v0_7 = func_race_80025770(arg0, (s32) arg2->unk2);
    sp74 = temp_v0_7;
    temp_v1_23 = D_global_asm_807F5FD4->unk0[arg2->unk0];
    temp_lo_29 = func_race_80025770(arg0, temp_v0_7) * 0xC;
    temp_a0_33 = &temp_v1_23[sp74];
    temp_a3_37 = &temp_v1_23[arg2->unk2];
    sp68 = temp_a3_37;
    sp48 = temp_a0_33;
    func_global_asm_8068EB3C(M2C_FIELD(arg1, f32 *, 0x7C), M2C_FIELD(arg1, f32 *, 0x80), temp_a0_33, 0xC, M2C_FIELD(arg1, s32 *, 0x84), temp_a3_37, temp_a0_33, temp_a0_33, temp_lo_29 + temp_v1_23, &sp54, &sp58, &sp5C);
    temp_f0_52 = sp68->unk0;
    sp40 = temp_f0_52 - sp48->unk0;
    temp_f2_56 = sp68->unk4;
    sp38 = temp_f2_56 - sp48->unk4;
    temp_f14_61 = sp68->unk8;
    sp30 = temp_f14_61 - sp48->unk8;
    temp_f16_71 = temp_f14_61 - sp5C;
    temp_f6_72 = (sp40 * sp40) + (sp38 * sp38) + (sp30 * sp30);
    sp50 = temp_f6_72;
    temp_f18_77 = temp_f0_52 - sp54;
    sp3C = temp_f2_56 - sp58;
    sp4C = (temp_f16_71 * temp_f16_71) + ((temp_f18_77 * temp_f18_77) + (sp3C * sp3C));
    return M2C_BITWISE(f32, M2C_BITWISE(s32, sqrtf(sp4C / temp_f6_72)));
}
#endif

f32 func_race_80027880(s32 arg0, u16 arg1, u16 arg2) {
    f32 dx;
    f32 dz;
    f32 dy;
    s32 temp;
    Struct807F5FD4_unk0 *t;

    temp = func_race_80025770(arg0, arg2);

    t = D_global_asm_807F5FD4->unk0[arg1];
    // TODO: Better way to write this?
    dx = (t + arg2)->unk0 - (temp + t)->unk0;
    dy = (t + arg2)->unk4 - (temp + t)->unk4;
    dz = (t + arg2)->unk8 - (temp + t)->unk8;
    return sqrtf(SQ(dx) + SQ(dy) + SQ(dz));
}

f32 func_race_80027710(s32, s32, RaceStruct15 *);

f32 func_race_80027920(s32 arg0, RaceStruct15 *arg1, s32 arg2, RaceStruct15 *arg3) {
    f32 temp_f0;
    s32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 var_f20;
    u32 temp_lo;
    s32 var_s0;
    s32 sign;
    u32 var_s2;

    temp_lo = D_global_asm_807F5FD4->unk0[arg3->unk0 + 1] - D_global_asm_807F5FD4->unk0[arg3->unk0];
    sp40 = func_race_800276B0(temp_lo, arg1, arg3);
    sp3C = func_race_80027710(temp_lo, arg0, arg1);
    sp38 = func_race_80027710(temp_lo, arg2, arg3);
    sp34 = func_race_80027880(temp_lo, arg3->unk0, arg1->unk2);
    temp_f0 = func_race_80027880(temp_lo, arg3->unk0, arg3->unk2);
    if (sp40 == 0) {
        var_f20 = (sp38 * temp_f0) - (sp3C * sp34);
    } else {
        if (sp40 > 0) {
            var_f20 = (sp38 * temp_f0) + ((1.0f - sp3C) * sp34);
            var_s0 = func_race_80025770(temp_lo, arg1->unk2);
            var_s2 = arg3->unk2;
        } else {
            var_f20 = (sp3C * sp34) + ((1.0f - sp38) * temp_f0);
            var_s0 = func_race_80025770(temp_lo, arg3->unk2);
            var_s2 = arg1->unk2;
        }
        while (var_s0 != var_s2) {
            var_f20 += func_race_80027880(temp_lo, arg3->unk0, var_s0);
            var_s0 = func_race_80025770(temp_lo, var_s0);
        }
        if (sp40 >= 0) {
            sign = 1;
        } else {
            sign = -1;
        }
        var_f20 = sign * var_f20;
    }
    return var_f20;
}

void func_race_80027AF8(RaceStruct3 *arg0, s8 arg1) {
    if (arg1 > 0) {
        arg0->unk1++;
    } else {
        arg0->unk1--;
    }
    arg0->unk8 = 0.0f;
}

void func_race_80027B30(RaceStruct3 *arg0) {
    switch (arg0->unk0) {
        case 0:
            arg0->unk1++;
            break;
        case 1:
            if ((u8)func_global_asm_806119A0() >= 0x80U) {
                arg0->unk1++;
            } else {
                arg0->unk1--;
            }
            break;
        case 2:
            arg0->unk1--;
            break;
    }
    arg0->unk8 = 0.0f;
}

f32 func_race_80027BD0(u8 *arg0, Struct80027BD0_arg1 *arg1, Struct80027BD0_arg2 *arg2) {
    f32 var_f0;
    f32 var_f12;
    f32 var_f2;
    s32 count;

    var_f2 = 0.0f;
    if (arg1->unk37 > 0) {
        count = (D_global_asm_807F5FD4->unk0[*arg0 + 1] - D_global_asm_807F5FD4->unk0[*arg0]);
        var_f0 = (((arg1->unk37 - 1) * count) + arg1->unk3A);
        var_f12 = (arg2->unk24 * count);
        var_f2 = var_f0 / var_f12;
    }
    return var_f2;
}

void func_race_80027C60(void) {
    s32 i;

    for (i = 1; i != 3; i++) {
        func_global_asm_807149B8(1);
        func_global_asm_80714C08(&D_global_asm_80720120, 1.0f, gCurrentActorPointer, i, 0);
    }
}

// a178, a17c
#if !defined(NONMATCHING) || defined(NMOFF_func_race_80027CE8)
#pragma GLOBAL_ASM("asm/nonmatchings/race/code_36B0/func_race_80027CE8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_race_8002DE78(void *, M2C_UNK, Struct8002FBD0 *, f32 *); /* extern */
f32 func_race_8002E1C8(void *, f32, Struct8002FBD0 *, f32 *); /* extern */

void func_race_80027CE8(void) {
    void *sp54;
    void *sp4C;
    RaceStruct15 *sp48;
    void *sp40;
    f32 sp3C;
    f32 sp38;
    Actor *temp_s0_229;
    Actor *temp_v0_176;
    RaceStruct15 *temp_a3_178;
    RaceStruct15 *temp_a3_28;
    f32 temp_f0_186;
    f32 temp_f0_31;
    s16 temp_v0_254;
    s16 var_s0_159;
    s32 var_s1_168;
    s32 var_v0_148;
    s32 var_v0_48;
    u32 temp_v0_90;
    u8 temp_s0_105;
    u8 temp_v0_78;
    u8 temp_v1_104;
    void *temp_a2_26;
    void *temp_s2_24;

    sp54 = gCurrentActorPointer->AAD_as_array[1];
    temp_s2_24 = gCurrentActorPointer->AAD_as_array[2];
    temp_a2_26 = M2C_FIELD(temp_s2_24, void **, 0x30);
    temp_a3_28 = M2C_FIELD(temp_a2_26, RaceStruct15 **, 0x178);
    sp40 = gCurrentActorPointer->unk184;
    sp4C = temp_a2_26;
    sp48 = temp_a3_28;
    temp_f0_31 = func_race_80027920((s32) gCurrentActorPointer, (RaceStruct15 *) temp_s2_24, (s32) temp_a2_26, temp_a3_28);
    sp3C = temp_f0_31;
    sp38 = func_race_8002E1C8(sp40, temp_f0_31, D_race_8002FBD0, D_race_8002FC00);
    var_v0_48 = M2C_FIELD(temp_s2_24, u8 *, 1) == M2C_FIELD(temp_s2_24, u8 *, 0);
    if (var_v0_48 != 0) {
        var_v0_48 = M2C_FIELD(temp_s2_24, u8 *, 4) == 0;
    }
    if ((M2C_FIELD(sp40, u8 *, 0xF) != 0) && ((f64) func_race_80027BD0((u8 *) temp_s2_24, (Struct80027BD0_arg1 *) sp54, M2C_FIELD(M2C_FIELD(sp54, void **, 0x30), Struct80027BD0_arg2 **, 0x174)) > 0.8)) {
        func_race_8002DE78(sp40, 0, D_race_8002FBD0, D_race_8002FC00);
    }
    temp_v0_78 = M2C_FIELD(sp40, u8 *, 0xF);
    if ((temp_v0_78 != 0) && (temp_v0_78 != 1)) {
        if (temp_v0_78 == 5) {
            func_race_80027C60();
            goto block_9;
        }
    } else {
block_9:
        if (var_v0_48 & 0xFF) {
            temp_v0_90 = func_global_asm_806119A0();
            if ((M2C_FIELD(D_race_8002FBD0, f32 *, 8) < sp3C) && (sp3C < M2C_FIELD(D_race_8002FBD0, f32 *, 0x10)) && (temp_v1_104 = sp48->unk0, temp_s0_105 = M2C_FIELD(temp_s2_24, u8 *, 0), (temp_v1_104 != temp_s0_105)) && (((u32) (temp_v0_90 & 0xFF) < 0x14U) & 0xFF)) {
                func_race_80027AF8((RaceStruct3 *) temp_s2_24, (s8) (temp_v1_104 - temp_s0_105));
            } else if ((M2C_FIELD(D_race_8002FBD0, f32 *, 0x18) < sp3C) && (sp3C < M2C_FIELD(D_race_8002FBD0, f32 *, 0x20)) && (sp48->unk0 == M2C_FIELD(temp_s2_24, u8 *, 0)) && (((u32) (temp_v0_90 & 0xFF) < 0x14U) & 0xFF)) {
                func_race_80027B30((RaceStruct3 *) temp_s2_24);
            }
            var_v0_148 = M2C_FIELD(temp_s2_24, u8 *, 1) == M2C_FIELD(temp_s2_24, u8 *, 0);
            if (var_v0_148 != 0) {
                var_v0_148 = M2C_FIELD(temp_s2_24, u8 *, 4) == 0;
            }
            if ((var_v0_148 & 0xFF) && ((var_s0_159 = 2, (sp3C < M2C_FIELD(D_race_8002FBD0, f32 *, 8))) || (M2C_FIELD(D_race_8002FBD0, f32 *, 0x10) < sp3C))) {
                var_s1_168 = 0;
loop_27:
                if (func_global_asm_80726D7C(var_s0_159 & 0xFF) != 0) {
                    temp_v0_176 = getSpawnerTiedActor(var_s0_159, 0U);
                    temp_a3_178 = temp_v0_176->AAD_as_array[1];
                    if (M2C_FIELD(temp_s2_24, u8 *, 0) == temp_a3_178->unk0) {
                        temp_f0_186 = func_race_80027920((s32) gCurrentActorPointer, (RaceStruct15 *) temp_s2_24, (s32) temp_v0_176, temp_a3_178);
                        if ((temp_f0_186 > 20.0f) && (temp_f0_186 < 300.0f)) {
                            var_s1_168 = 1;
                            func_race_80027B30((RaceStruct3 *) temp_s2_24);
                        }
                    }
                }
                var_s0_159 += 1;
                if ((var_s0_159 < 7) && (var_s1_168 == 0)) {
                    goto loop_27;
                }
            }
        }
    }
    M2C_FIELD(sp54, f32 *, 4) = sp38;
    if ((sp3C < 0.0f) && (M2C_FIELD(sp40, f32 *, 0x14) > 0.0f)) {
        temp_s0_229 = gCurrentActorPointer;
        if (temp_s0_229->unk70 == -1) {
            func_global_asm_80604CBC(temp_s0_229, 0x130, 0U, 1U, 1U, 0xFFU, 1.0f, 0);
        }
        temp_s0_229->unk72 = 0x14;
    }
    temp_v0_254 = (s16) gCurrentActorPointer->unk72;
    if (temp_v0_254 > 0) {
        gCurrentActorPointer->unk72 = temp_v0_254 - 1;
    } else if (gCurrentActorPointer->unk70 != -1) {
        func_global_asm_80605314(gCurrentActorPointer, 1U);
    }
    if (sp3C < -7000.0f) {
        M2C_FIELD(M2C_FIELD(sp4C, void **, 0x174), s8 *, 0x45) = 1;
    }
    M2C_FIELD(sp40, f32 *, 0x14) = sp3C;
}
#endif

void func_race_800280E8(Struct800280E8 *arg0) {
    Actor *temp_v1;
    void *sp34;
    A180_race_800280E8 *a180;
    A184_race_800280E8 *a184;
    f32 var_f0;

    temp_v1 = arg0->unk30;
    a180 = gCurrentActorPointer->unk180;
    a184 = gCurrentActorPointer->unk184;
    if (temp_v1->unkB8 < gCurrentActorPointer->unkB8) {
        var_f0 = gCurrentActorPointer->unkB8 - temp_v1->unkB8;
    } else {
        var_f0 = gCurrentActorPointer->unkB8 - temp_v1->unkB8;
        var_f0 = -var_f0;
    }
    if (a180->unk0 == 0) {
        var_f0 *= 1.5;
        var_f0 = MIN(10.0, var_f0);
        a180->unk0 = 3;
        func_global_asm_8060E7EC(0, (255.0f * var_f0 * 0.1f), a180->unk0);
        playSound(0x18A, 0x7FFF, 64.0f, 1.0f, 0xA, 0);
        if (a184->unk14 < 0.0f) {
            temp_v1->unkB8 -= var_f0;
            gCurrentActorPointer->unkB8 += var_f0;
        } else {
            temp_v1->unkB8 += var_f0;
            gCurrentActorPointer->unkB8 -= var_f0;
        }
    }
}

void func_race_800282D8(void) {
    s32 pad2;
    s32 pad;
    RaceAdditionalActorData *RaaD;
    Struct800280E8 *a178 = gCurrentActorPointer->unk178;
    Actor *actor = a178->unk30;

    RaaD = actor->RaaD;
    switch (RaaD->unk1C) {
        case 0x5A:
            func_global_asm_80604CBC(gCurrentActorPointer, 0x107, 0, 1, 0, 0xFF, 1.0f, 0);
        case 0x1D:
        case 0x25:
        case 0x2C:
        case 0x30:
        case 0x38:
        case 0x3F:
        case 0x43:
        case 0x47:
        case 0x4E:
        case 0x54:
            playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x187, 0xFF, ((RaaD->unk1C - 0x1D) * 0.5) + 157.0, 0, 0, 0.3f, 0);
            break;
    }
}

void func_race_800283D4(f32 arg0) {
    s32 temp_a0;

    temp_a0 = D_global_asm_80770628[gCurrentActorPointer->unk6E[0]];
    gCurrentActorPointer->unk74 = 1.0f;
    D_global_asm_80770B68[temp_a0] = (arg0 * 0.05f) + 1.0;
    D_global_asm_80770BC0[temp_a0] = 1.0f;
}

// Jumptable, doable
#if 1 // NMDRAFT func_race_80028440
#pragma GLOBAL_ASM("asm/nonmatchings/race/code_36B0/func_race_80028440.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_race_80026354(void *, void *, M2C_UNK); /* extern */
M2C_UNK func_race_80027CE8();                       /* extern */
M2C_UNK func_race_8002DE78(void *, M2C_UNK, Struct8002FBD0 *, f32 *); /* extern */
s32 func_race_8002E8EC(void *, s32, M2C_UNK);       /* extern */
extern s16 D_global_asm_80750AC8;
extern u8 D_global_asm_807FBD70;

void func_race_80028440(void) {
    void *sp6C;
    void *sp68;
    Actor *sp60;
    s32 sp34;
    f32 temp_f0_148;
    s16 var_s0_288;
    s32 temp_a0_60;
    s32 var_s0_369;
    s32 var_v1_372;
    u8 temp_t2_261;
    u8 temp_t7_244;
    u8 temp_v0_138;
    u8 temp_v0_143;
    u8 temp_v0_171;
    u8 temp_v0_225;
    u8 temp_v1_229;
    u8 temp_v1_348;
    u8 temp_v1_42;
    u8 var_a0_232;
    void *temp_s0_27;
    void *temp_s1_26;

    temp_s1_26 = gCurrentActorPointer->AAD_as_array[1];
    temp_s0_27 = gCurrentActorPointer->AAD_as_array[2];
    sp6C = gCurrentActorPointer->AAD_as_array[3];
    sp68 = gCurrentActorPointer->unk184;
    sp60 = M2C_FIELD(temp_s1_26, Actor **, 0x30);
    initializeCharacterSpawnerActor();
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        temp_v1_42 = M2C_FIELD(temp_s0_27, u8 *, 0);
        gCurrentActorPointer->noclip_byte = 0x3C;
        temp_a0_60 = (s32) (M2C_FIELD(&D_global_asm_807F5FD4->unk0[temp_v1_42], s32 *, 4) - M2C_FIELD(&D_global_asm_807F5FD4->unk0[temp_v1_42], Struct807F5FD4_unk0 **, 0)) / 12;
        gCurrentActorPointer->object_properties_bitfield &= ~1;
        M2C_FIELD(temp_s0_27, u8 *, 0) = 2U;
        M2C_FIELD(temp_s0_27, s8 *, 1) = 2;
        M2C_FIELD(sp68, f32 *, 0x14) = 0.0f;
        M2C_FIELD(temp_s0_27, s16 *, 2) = func_race_8002578C(temp_a0_60, 0);
        M2C_FIELD(sp68, s8 *, 0x10) = 1;
        func_race_8002DE78(sp68, 5, D_race_8002FBD0, D_race_8002FC00);
        M2C_FIELD(temp_s1_26, u8 *, 0x34) = 0U;
        if ((isFlagSet(0x12, 2U) == 0) && (isFlagSet(0x8B, 0U) == 0) && (gameIsInDKTVMode() == 0)) {
            playCutscene(gCurrentActorPointer, 0, 1U);
            setFlag(0x12, 1U, 2U);
        } else {
            M2C_FIELD(temp_s1_26, u8 *, 0x35) = 3U;
        }
        func_global_asm_80629174();
        D_global_asm_80750AC8 = 0xA;
        func_global_asm_8066EA90(gCurrentActorPointer, 4);
    }
    if (D_global_asm_807FBD70 == 4) {
        func_race_800280E8((Struct800280E8 *) temp_s0_27);
    } else if (D_global_asm_807FBD70 == 5) {
        M2C_FIELD(temp_s0_27, u8 *, 0x39) = 0x1EU;
        M2C_FIELD(temp_s0_27, f32 *, 0x20) = 0.0f;
    }
    temp_v0_138 = *sp6C;
    if (temp_v0_138 != 0) {
        *sp6C = (u8) (temp_v0_138 - 1);
    }
    temp_v0_143 = M2C_FIELD(temp_s0_27, u8 *, 0x39);
    if (temp_v0_143 != 0) {
        temp_f0_148 = (f32) temp_v0_143;
        if (temp_f0_148 > 10.0f) {
            M2C_FIELD(temp_s0_27, f32 *, 0x20) = (f32) ((temp_f0_148 - 10.0f) * 204.8f);
        } else {
            M2C_FIELD(temp_s0_27, f32 *, 0x20) = 0.0f;
        }
    } else {
        temp_v0_171 = M2C_FIELD(temp_s1_26, u8 *, 0x34);
        if (((s32) temp_v0_171 >= 2) && ((s32) temp_v0_171 < 4)) {
            func_race_80027CE8();
        }
    }
    if (M2C_FIELD(temp_s1_26, u8 *, 0x34) == 1) {
        func_race_800282D8();
    }
    if ((s32) M2C_FIELD(temp_s1_26, u8 *, 0x34) < 5) {
        func_race_80026354(temp_s0_27, temp_s1_26, 1);
        gCurrentActorPointer->position.f[1] += 50.0f * func_global_asm_80612794((s16) (s32) (M2C_FIELD(temp_s0_27, f32 *, 0x20) * 0.5f));
    } else {
        gCurrentActorPointer->unkB8 = 0.0f;
    }
    func_race_800283D4(gCurrentActorPointer->unkB8);
    temp_v0_225 = M2C_FIELD(temp_s1_26, u8 *, 0x34);
    if (temp_v0_225 == 0) {
        temp_v1_229 = M2C_FIELD(temp_s1_26, u8 *, 0x35);
        var_a0_232 = temp_v1_229;
        switch (temp_v1_229) {                      /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            temp_t7_244 = temp_v1_229 + 1;
            if (gCurrentActorPointer->object_properties_bitfield & 0x02000000) {
                M2C_FIELD(temp_s1_26, u8 *, 0x35) = temp_t7_244;
                var_a0_232 = temp_t7_244 & 0xFF;
            }
            break;
        case 1:                                     /* switch 1 */
            if (!(gCurrentActorPointer->object_properties_bitfield & 0x02000000)) {
                func_global_asm_8061CB08();
                temp_t2_261 = M2C_FIELD(temp_s1_26, u8 *, 0x35) + 1;
                M2C_FIELD(temp_s1_26, u8 *, 0x35) = temp_t2_261;
                var_a0_232 = temp_t2_261 & 0xFF;
            }
            break;
        case 2:                                     /* switch 1 */
            if (func_global_asm_80629148() != 0) {
                func_global_asm_80629174();
                M2C_FIELD(temp_s1_26, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s1_26, u8 *, 0x35) + 1);
            }
            var_a0_232 = M2C_FIELD(temp_s1_26, u8 *, 0x35);
            break;
        }
        if ((s32) var_a0_232 < 3) {
            func_race_8002D72C(sp60);
        } else {
            func_race_8002D754(sp60);
            var_s0_288 = 2;
            do {
                func_global_asm_807271F4(var_s0_288, 0, 0, 0, 0, 0, 0);
                var_s0_288 += 1;
            } while (var_s0_288 != 7);
        }
    } else if (temp_v0_225 == 4) {
        if (M2C_FIELD(temp_s1_26, u8 *, 0x35) == 0) {
            if (isFlagSet(0x8B, 0U) == 0) {
                playCutscene(gCurrentActorPointer, (s16) D_race_8002FC0C[func_race_8002E8EC(temp_s1_26, M2C_FIELD(sp68, s32 *, 4), 0xA)], 1U);
                func_global_asm_80629174();
            } else {
                func_global_asm_805FF544();
            }
            M2C_FIELD(temp_s1_26, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s1_26, u8 *, 0x35) + 1);
        }
    } else if (temp_v0_225 == 5) {
        temp_v1_348 = M2C_FIELD(temp_s1_26, u8 *, 0x35);
        switch (temp_v1_348) {                      /* switch 2 */
        case 0:                                     /* switch 2 */
            if (isFlagSet(0x8B, 0U) == 0) {
                setAction(0x55, NULL, 0U);
                var_s0_369 = 0;
                gCurrentActorPointer->x_rotation = 0;
                var_v1_372 = 0;
                gCurrentActorPointer->z_rotation = 0;
                do {
                    if (M2C_FIELD((gCurrentActorPointer + var_v1_372), s16 *, 0x6E) != -1) {
                        sp34 = var_v1_372;
                        func_global_asm_80605314(gCurrentActorPointer, var_s0_369 & 0xFF);
                    }
                    var_s0_369 += 1;
                    var_v1_372 += 2;
                } while (var_s0_369 != 2);
            }
            M2C_FIELD(temp_s1_26, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s1_26, u8 *, 0x35) + 1);
            break;
        case 1:                                     /* switch 2 */
            if (gCurrentActorPointer->object_properties_bitfield & 0x02000000) {
                M2C_FIELD(temp_s1_26, u8 *, 0x35) = (u8) (temp_v1_348 + 1);
            }
            break;
        case 2:                                     /* switch 2 */
            if (!(gCurrentActorPointer->object_properties_bitfield & 0x02000000)) {
                func_global_asm_8061CB08();
                if ((M2C_FIELD(temp_s1_26, u8 *, 0x36) == 0) || (func_global_asm_806F8AD4(0xBU, 0U) < 0xA)) {
                    M2C_FIELD(temp_s1_26, u8 *, 0x35) = 3U;
                }
                M2C_FIELD(temp_s1_26, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s1_26, u8 *, 0x35) + 1);
            }
            break;
        case 3:                                     /* switch 2 */
            if (func_global_asm_80629148() != 0) {
                func_global_asm_80629174();
                func_global_asm_8063DA40(0x62, 0xA);
                M2C_FIELD(temp_s1_26, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s1_26, u8 *, 0x35) + 1);
            }
            break;
        case 4:                                     /* switch 2 */
            if (func_global_asm_80629148() != 0) {
                func_global_asm_80629174();
                if (isFlagSet(0x8B, 0U) != 0) {
                    func_global_asm_805FF544();
                } else {
                    func_global_asm_806ACC00(1U);
                }
                M2C_FIELD(temp_s1_26, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s1_26, u8 *, 0x35) + 1);
            }
            break;
        }
    }
    renderActor(gCurrentActorPointer, 0U);
}
#endif

#if 1 // NMDRAFT func_race_80028AD0
#pragma GLOBAL_ASM("asm/nonmatchings/race/code_36B0/func_race_80028AD0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_race_80026354(void *, void *, M2C_UNK, RaceStruct15 *); /* extern */

void func_race_80028AD0(void) {
    void *sp50;
    void *sp4C;
    RaceStruct15 *sp48;
    void *sp40;
    s32 sp38;
    f32 sp34;
    f32 sp30;
    RaceStruct15 *temp_a3_29;
    f32 temp_f0_163;
    f32 temp_f0_184;
    f32 temp_f0_87;
    f32 temp_f2_91;
    f32 var_f0_192;
    f32 var_f2_202;
    f64 var_f16_111;
    s16 temp_v0_59;
    s32 temp_lo_47;
    u8 temp_a0_39;
    u8 temp_t6_105;
    u8 temp_v0_78;
    u8 temp_v0_92;
    u8 temp_v0_98;
    void *temp_s0_17;
    void *temp_s1_18;
    void *temp_t6_20;
    void *temp_t8_24;

    temp_s0_17 = gCurrentActorPointer->AAD_as_array[1];
    temp_s1_18 = gCurrentActorPointer->AAD_as_array[0];
    temp_t6_20 = M2C_FIELD(temp_s0_17, void **, 0x30);
    sp50 = temp_t6_20;
    temp_t8_24 = M2C_FIELD(temp_t6_20, void **, 0x174);
    sp4C = temp_t8_24;
    temp_a3_29 = M2C_FIELD(temp_t6_20, RaceStruct15 **, 0x178);
    sp40 = character_change_array[M2C_FIELD(temp_t8_24, u8 *, 0x28)].playerPointer->AAD_as_array[0];
    temp_a0_39 = M2C_FIELD(temp_s0_17, u8 *, 0);
    temp_lo_47 = (s32) (M2C_FIELD(&D_global_asm_807F5FD4->unk0[temp_a0_39], s32 *, 4) - M2C_FIELD(&D_global_asm_807F5FD4->unk0[temp_a0_39], Struct807F5FD4_unk0 **, 0)) / 12;
    sp30 = 1.0f;
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        sp48 = temp_a3_29;
        sp38 = temp_lo_47;
        temp_v0_59 = func_race_8002578C(temp_lo_47, (s32) temp_a3_29->unk2);
        M2C_FIELD(temp_s0_17, s16 *, 2) = temp_v0_59;
        M2C_FIELD(temp_s0_17, s16 *, 2) = func_race_8002578C(sp38, temp_v0_59 & 0xFFFF);
        M2C_FIELD(temp_s0_17, u8 *, 1) = 1U;
        M2C_FIELD(temp_s0_17, u8 *, 0) = 1U;
        func_race_80026354(temp_s0_17, temp_s1_18, 0);
    }
    temp_v0_78 = M2C_FIELD(sp4C, u8 *, 0x34);
    if (temp_v0_78 != M2C_FIELD(temp_s1_18, u8 *, 0x34)) {
        M2C_FIELD(temp_s1_18, u8 *, 0x34) = temp_v0_78;
        M2C_FIELD(temp_s1_18, s8 *, 0x35) = 0;
    }
    sp48 = temp_a3_29;
    temp_f0_87 = func_race_80027920((s32) gCurrentActorPointer, (RaceStruct15 *) temp_s0_17, (s32) sp50, temp_a3_29);
    temp_f2_91 = temp_f0_87;
    temp_v0_92 = temp_a3_29->unk1;
    if (temp_v0_92 != M2C_FIELD(temp_s0_17, u8 *, 1)) {
        M2C_FIELD(temp_s0_17, u8 *, 1) = temp_v0_92;
        M2C_FIELD(temp_s0_17, f32 *, 8) = 0.0f;
    }
    temp_v0_98 = M2C_FIELD(temp_s1_18, u8 *, 0x34);
    if (((s32) temp_v0_98 >= 2) && ((s32) temp_v0_98 < 4)) {
        temp_t6_105 = M2C_FIELD(temp_a3_29, u8 *, 0x10);
        var_f16_111 = (f64) temp_t6_105;
        if ((s32) temp_t6_105 < 0) {
            var_f16_111 += 4294967296.0;
        }
        if (var_f16_111 > 24.0) {
            sp30 = -2.5f;
        } else if (M2C_FIELD(temp_a3_29, f32 *, 0x14) > 0.5f) {
            sp30 = 2.5f;
        }
        M2C_FIELD(temp_s0_17, u8 *, 0x39) = (u8) M2C_FIELD(temp_a3_29, u8 *, 0x39);
        M2C_FIELD(temp_s0_17, u8 *, 0x10) = (u8) M2C_FIELD(temp_a3_29, u8 *, 0x10);
        M2C_FIELD(temp_s1_18, f32 *, 4) = (f32) (M2C_FIELD(sp4C, f32 *, 4) + ((temp_f0_87 - (90.0f * sp30)) * 0.006f));
        if (temp_f0_87 < 30.0f) {
            temp_f0_163 = M2C_FIELD(sp50, f32 *, 0xB8);
            if (temp_f0_163 < gCurrentActorPointer->unkB8) {
                gCurrentActorPointer->unkB8 = temp_f0_163;
            }
        }
        sp34 = temp_f2_91;
        func_race_80026354(temp_s0_17, temp_s1_18, 0, temp_a3_29);
    }
    if (((s32) M2C_FIELD(temp_s1_18, u8 *, 0x34) < 4) && ((s32) M2C_FIELD(temp_s1_18, u8 *, 0x34) > 0)) {
        temp_f0_184 = temp_f2_91 / 90.0f;
        if (temp_f0_184 < 0.0f) {
            var_f0_192 = 0.0f;
        } else {
            if (temp_f0_184 > 1.0f) {
                var_f2_202 = 1.0f;
            } else {
                var_f2_202 = temp_f0_184;
            }
            var_f0_192 = var_f2_202;
        }
        func_global_asm_8061C2F0(M2C_FIELD(sp40, Actor **, 0x104), gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1] + ((20.0f * var_f0_192) + 20.0f), gCurrentActorPointer->position.f[2], M2C_FIELD(sp50, f32 *, 0x7C), M2C_FIELD(sp50, f32 *, 0x80) + 20.0f, M2C_FIELD(sp50, f32 *, 0x84), 1U);
    }
}
#endif

void func_race_80028E20(Struct80028E20_arg0 *arg0) {
    Struct807F5FD4_unk0 *p;
    s32 count;
    s32 i;
    s32 j;
    f32 lowest;
    f32 x;
    f32 y;
    f32 z;

    count = ((s32) ((u8 *) D_global_asm_807F5FD4->unk0[1] - (u8 *) D_global_asm_807F5FD4->unk0[0])) /
            ((s32) sizeof(Struct807F5FD4_unk0));

    lowest = 10000000.0f;
    p = D_global_asm_807F5FD4->unk0[0];

    x = gCurrentActorPointer->x_position;
    y = gCurrentActorPointer->y_position;
    z = gCurrentActorPointer->z_position;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < count; j++, p++) {
            f32 dist;

            dist = SQ(x - p->unk0) + SQ(y - p->unk4) + SQ(z - p->unk8);

            if (dist < lowest) {
                arg0->unk2 = j;
                arg0->unk0 = i;
                arg0->unk1 = i;
                lowest = dist;
            }
        }
    }
}

void func_race_80029054(void) {
    A178_race_80029054 *a178;
    A17C_race_80029054 *a17C;
    Actor *temp;
    A178_race_80029054 *sp48;
    f32 z, y, x;

    a178 = gCurrentActorPointer->unk178;
    a17C = gCurrentActorPointer->unk17C;
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        func_race_80028E20(a17C);
        gCurrentActorPointer->noclip_byte = 0x3C;
        a178->unk4 = 0.5f;
        func_global_asm_8066EA90(gCurrentActorPointer, 1);
        a17C->unk30 = getSpawnerTiedActor(1, 0);
        gCurrentActorPointer->object_properties_bitfield &= ~1;
    }
    temp = a17C->unk30;
    sp48 = temp->unk178;
    if (!(D_global_asm_807FBB70.unk200 != 9 && D_global_asm_807FBB70.unk15 == 0)) {
        func_global_asm_8067E278(0, 1);
        gCurrentActorPointer->control_state = 0x40;
    }
    getBonePosition(gCurrentActorPointer, 6, &x, &y, &z);
    addActorRecolor(gCurrentActorPointer, x, y, z, 0xFF, 0xFF, 0xFF, 0xFF, 0);
    getBonePosition(gCurrentActorPointer, 0xB, &x, &y, &z);
    addActorRecolor(gCurrentActorPointer, x, y, z, 0xFF, 0xFF, 0xFF, 0xFF, 0);
    func_race_80026354(a17C, a178, 1);
    if (a178->unk34 == 0 && sp48->unk34 == 5) {
        D_global_asm_807FDC9C[1].pad0[0] = 0;
        gCurrentActorPointer->control_state = 0x40;
        a178->unk34++;
    }
    renderActor(gCurrentActorPointer, 0);
}
