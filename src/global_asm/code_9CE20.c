#include "common.h"

// doable
#if 1 // NMDRAFT func_global_asm_80698120
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_9CE20/func_global_asm_80698120.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80698120(u8 arg0) {
    void *sp7C;
    AnimationStateUnk1C *sp78;
    s16 sp76;
    void *sp6C;
    u8 sp63;
    s32 sp54;
    s32 sp50;
    Actor *temp_s0_101;
    Actor *temp_s0_1061;
    Actor *temp_s0_345;
    Actor *var_v0_831;
    AnimationStateUnk1C *temp_v0_763;
    AnimationStateUnk1C *temp_v0_795;
    AnimationStateUnk1C *var_t0_349;
    enum actors_e temp_a0_1063;
    enum actors_e temp_a0_704;
    enum actors_e temp_v0_789;
    f32 temp_f0_887;
    f32 temp_f12_818;
    f32 temp_f2_343;
    f32 temp_f2_511;
    f32 var_f0_352;
    f32 var_f0_638;
    f32 var_f2_640;
    f64 temp_f0_1045;
    f64 temp_f0_513;
    f64 temp_f0_941;
    f64 temp_f0_985;
    f64 temp_f16_141;
    f64 var_f16_163;
    s16 temp_t3_307;
    s16 var_v1_193;
    s16 var_v1_299;
    s16 var_v1_749;
    s32 temp_v0_203;
    s8 var_a0_244;
    u32 var_v0_105;
    u8 temp_v1_841;
    u8 var_t0_195;
    void *var_t1_103;
    void *var_t1_192;

    temp_s0_101 = gCurrentActorPointer;
    var_t1_103 = temp_s0_101->AAD_as_array[0];
    sp6C = character_change_array->playerPointer->AAD_as_array[0];
    var_v0_105 = temp_s0_101->object_properties_bitfield;
    if (!(var_v0_105 & 0x10)) {
        M2C_FIELD(var_t1_103, f32 *, 0) = 0.0f;
        M2C_FIELD(var_t1_103, f32 *, 0x10) = 0.0f;
        M2C_FIELD(var_t1_103, f32 *, 4) = 0.10471976f;
        M2C_FIELD(var_t1_103, f32 *, 8) = 0.75f;
        M2C_FIELD(var_t1_103, f32 *, 0xC) = 0.0f;
        M2C_FIELD(var_t1_103, f32 *, 0x20) = 0.0f;
        M2C_FIELD(var_t1_103, f32 *, 0x1C) = (f32) gCurrentActorPointer->position.f[1];
        sp7C = var_t1_103;
        temp_f16_141 = (f64) ((s32) (rand() >> 0xF) % 100) / 1000.0;
        M2C_FIELD(var_t1_103, f32 *, 0x18) = 0.0f;
        M2C_FIELD(var_t1_103, f32 *, 0x24) = (f32) (temp_f16_141 + 0.1);
        gCurrentActorPointer->animation_state->unk1C = malloc(0x80U);
        var_f16_163 = (f64) arg0;
        if ((s32) arg0 < 0) {
            var_f16_163 += 4294967296.0;
        }
        func_global_asm_8072EE7C(gCurrentActorPointer, 0U, 0U, 0U, M2C_ERROR(/* Unable to find stack arg 0x10 in block */), M2C_ERROR(/* Unable to find stack arg 0x14 in block */), (f32) (var_f16_163 * 0.333333), 0.15f, 100.0f, 20.0f, 8.0f, 0U, 0.0f, 0.0f, 0U);
        var_t1_192 = sp7C;
        var_v1_193 = 1;
        var_t0_195 = arg0;
        if ((s32) arg0 > 0) {
            do {
                temp_v0_203 = var_v1_193 + 1;
                sp50 = temp_v0_203;
                sp54 = (s32) var_t0_195;
                sp7C = var_t1_192;
                func_global_asm_8072EF7C(gCurrentActorPointer, 0U, (var_v1_193 - 1) & 0xFF, var_v1_193 & 0xFF, (u8) temp_v0_203, 0.333333f, 0.0f, 0.0f, 0U, 0, 0, 0, 0);
                var_v1_193 = (s16) temp_v0_203;
            } while ((s32) var_t0_195 >= (s16) temp_v0_203);
        }
        gCurrentActorPointer->unk130 = 0x3C;
        gCurrentActorPointer->unk131 = 0xC8;
        M2C_FIELD(var_t1_192, s8 *, 0x14) = 0;
        M2C_FIELD(var_t1_192, s8 *, 0x15) = 0;
        sp7C = var_t1_192;
        var_a0_244 = isFlagSet(0x183, 0U) != 0;
        var_t1_103 = var_t1_192;
        if (var_a0_244 == 0) {
            var_a0_244 = (D_global_asm_807FBB64 & 0x10000000) != 0;
            if (var_a0_244 == 0) {
                sp7C = var_t1_103;
                var_a0_244 = gameIsInDKTVMode() != 0;
            }
        }
        M2C_FIELD(var_t1_103, s8 *, 0x28) = var_a0_244;
        var_v0_105 = gCurrentActorPointer->object_properties_bitfield;
    }
    if ((gPlayerPointer->control_state == 0x63) || (M2C_FIELD(var_t1_103, u8 *, 0x28) == 0) || ((M2C_BITWISE(s32, temp_s0_101->unk124->unk0) == 1) && !(M2C_FIELD(sp6C, s32 *, 0x1F0) & 0x40))) {
        temp_s0_101->object_properties_bitfield = var_v0_105 & 0xFBFFFFFB;
    } else {
        temp_s0_101->object_properties_bitfield = var_v0_105 | 0x04000004;
    }
    var_v1_299 = 0;
    if ((s32) D_global_asm_807FBB70.unk254 > 0) {
        do {
            temp_t3_307 = D_global_asm_807FBB70.unk278[var_v1_299]->unk0;
            var_v1_299 += 1;
            if (temp_t3_307 == 0) {
                M2C_FIELD(var_t1_103, u8 *, 0x16) = 0x50U;
            }
        } while (var_v1_299 < (s32) D_global_asm_807FBB70.unk254);
        var_v1_299 = 0;
    }
    if (M2C_FIELD(var_t1_103, u8 *, 0x16) != 0) {
        gCurrentActorPointer->position.f[1] = (f32) ((f64) gCurrentActorPointer->position.f[1] - 1.0);
        M2C_FIELD(var_t1_103, u8 *, 0x16) = (u8) (M2C_FIELD(var_t1_103, u8 *, 0x16) - 1);
        M2C_FIELD(var_t1_103, f32 *, 0x1C) = (f32) ((f64) M2C_FIELD(var_t1_103, f32 *, 0x1C) - 1.0);
    }
    temp_f2_343 = M2C_FIELD(var_t1_103, f32 *, 0);
    temp_s0_345 = gCurrentActorPointer;
    var_t0_349 = temp_s0_345->animation_state->unk1C;
    if (temp_f2_343 > 2.0f) {
        var_f0_352 = M2C_FIELD(var_t1_103, f32 *, 0xC);
        if ((var_f0_352 < 3.926991f) && ((var_f0_352 + M2C_FIELD(var_t1_103, f32 *, 4)) >= 3.926991f)) {
            if (temp_s0_345->unk58 == ACTOR_CHAIN) {
                sp76 = 0;
                sp78 = var_t0_349;
                sp7C = var_t1_103;
                playSoundAtActorPosition(temp_s0_345, 0x257, (u32) (((f64) temp_f2_343 * 100.0) / (f64) 15.0f) & 0xFF, 0x7F, 5U);
                var_v1_299 = 0;
            } else {
                sp76 = 0;
                sp78 = var_t0_349;
                sp7C = var_t1_103;
                playSoundAtActorPosition(temp_s0_345, 0x1C, (u32) (((f64) temp_f2_343 * 100.0) / (f64) 15.0f) & 0xFF, 0x7F, 5U);
                var_v1_299 = 0;
            }
            var_f0_352 = M2C_FIELD(var_t1_103, f32 *, 0xC);
        }
        if ((var_f0_352 < 0.7853982f) && ((var_f0_352 + M2C_FIELD(var_t1_103, f32 *, 4)) >= 0.7853982f)) {
            temp_f2_511 = M2C_FIELD(var_t1_103, f32 *, 0);
            temp_f0_513 = (f64) 15.0f;
            if (temp_s0_345->unk58 == ACTOR_CHAIN) {
                sp76 = var_v1_299;
                sp78 = var_t0_349;
                sp7C = var_t1_103;
                playSoundAtActorPosition(temp_s0_345, 0x258, (u32) (((f64) temp_f2_511 * 25.0) / temp_f0_513) & 0xFF, 0x7F, 0x14U);
            } else {
                sp76 = var_v1_299;
                sp78 = var_t0_349;
                sp7C = var_t1_103;
                playSoundAtActorPosition(temp_s0_345, 0x1D, (u32) (((f64) temp_f2_511 * 25.0) / temp_f0_513) & 0xFF, 0x7F, 0x14U);
            }
            var_t1_103 = sp7C;
        }
    }
    var_f0_638 = M2C_FIELD(var_t1_103, f32 *, 0xC);
    var_f2_640 = M2C_FIELD(var_t1_103, f32 *, 4);
    if ((temp_s0_345->unk58 != ACTOR_CHAIN) && (M2C_FIELD(var_t1_103, f32 *, 0) > 10.0f)) {
        if ((var_f0_638 < 2.3561945f) && ((var_f0_638 + var_f2_640) >= 2.3561945f)) {
            sp76 = var_v1_299;
            sp78 = var_t0_349;
            sp7C = var_t1_103;
            playSoundAtActorPosition(temp_s0_345, 0x1E, 0xFFU, 0x7F, 0x14U);
            var_f0_638 = M2C_FIELD(var_t1_103, f32 *, 0xC);
            var_f2_640 = M2C_FIELD(var_t1_103, f32 *, 4);
        }
        if ((var_f0_638 < 5.497787f) && ((var_f0_638 + var_f2_640) >= 5.497787f)) {
            sp76 = var_v1_299;
            sp78 = var_t0_349;
            sp7C = var_t1_103;
            playSoundAtActorPosition(temp_s0_345, 0x1E, 0xFFU, 0x7F, 0x14U);
            var_f0_638 = M2C_FIELD(var_t1_103, f32 *, 0xC);
            var_f2_640 = M2C_FIELD(var_t1_103, f32 *, 4);
        }
    }
    temp_a0_704 = temp_s0_345->unk58;
    if (temp_a0_704 != ACTOR_VINE_BROWN) {
        if (temp_a0_704 != ACTOR_UNKNOWN_68) {
            if (temp_a0_704 != ACTOR_VINE) {
                if (temp_a0_704 == ACTOR_CHAIN) {
                    goto block_47;
                }
            } else {
                goto block_48;
            }
        } else {
block_47:
            sp63 = 1;
        }
    } else {
block_48:
        sp63 = 2;
    }
    M2C_FIELD(var_t1_103, f32 *, 0xC) = (f32) ((f64) var_f0_638 + ((f64) (var_f2_640 * (f32) D_global_asm_80744478) * 0.5));
    sp7C = var_t1_103;
    sp78 = var_t0_349;
    sp76 = var_v1_299;
    var_v1_749 = var_v1_299;
    M2C_FIELD(var_t1_103, f32 *, 0x10) = (f32) (func_global_asm_80612D1C(M2C_FIELD(var_t1_103, f32 *, 0xC)) * M2C_FIELD(var_t1_103, f32 *, 0));
    do {
        temp_v0_763 = &var_t0_349[var_v1_749];
        temp_v0_763->unk0 = -0x80;
        temp_v0_763->unk1 = var_v1_749 + sp63;
        temp_v0_763->unk4 = 0;
        temp_v0_763->unk6 = 0;
        var_v1_749 += 1;
        temp_v0_763->unk2 = (s16) (s32) (((f64) M2C_FIELD(var_t1_103, f32 *, 0x10) / 360.0) * 65535.0);
        M2C_FIELD(var_t1_103, f32 *, 0x10) = (f32) (M2C_FIELD(var_t1_103, f32 *, 0x10) * M2C_FIELD(var_t1_103, f32 *, 8));
    } while (var_v1_749 < 0xE);
    temp_v0_789 = gCurrentActorPointer->unk58;
    if ((temp_v0_789 == ACTOR_VINE) || (temp_v0_789 == ACTOR_VINE_BROWN)) {
        temp_v0_795 = &var_t0_349[var_v1_749];
        temp_v0_795->unk0 = -0x80;
        temp_v0_795->unk1 = 1;
        temp_v0_795->unk2 = 0;
        temp_v0_795->unk6 = 0;
        var_v1_749 += 1;
        temp_v0_795->unk4 = (s16) (s32) (((f64) M2C_FIELD(var_t1_103, f32 *, 0x18) / 360.0) * 65535.0);
        M2C_FIELD(var_t1_103, f32 *, 0x18) = (f32) (M2C_FIELD(var_t1_103, f32 *, 0x18) + 20.0f);
        temp_f12_818 = M2C_FIELD(var_t1_103, f32 *, 0x18);
        if (temp_f12_818 > 360.0f) {
            M2C_FIELD(var_t1_103, f32 *, 0x18) = (f32) (temp_f12_818 - 360.0f);
        }
    }
    var_t0_349[var_v1_749].unk0 = 0;
    var_v0_831 = gPlayerPointer;
    if (var_v0_831->control_state == 0x58) {
        M2C_FIELD(var_t1_103, u8 *, 0x15) = 5U;
        goto block_59;
    }
    temp_v1_841 = M2C_FIELD(var_t1_103, u8 *, 0x15);
    if (temp_v1_841 != 0) {
        M2C_FIELD(var_t1_103, u8 *, 0x15) = (u8) (temp_v1_841 - 1);
block_59:
        var_v0_831 = gPlayerPointer;
    }
    if ((var_v0_831->unk6A & 0x40) && (M2C_FIELD(var_t1_103, u8 *, 0x14) == 0) && (gCurrentActorPointer == M2C_FIELD(sp6C, s32 *, 0x130))) {
        M2C_FIELD(var_t1_103, f32 *, 0) = 15.0f;
        sp7C = var_t1_103;
        if (func_global_asm_806CC14C(gPlayerPointer->y_rotation, gCurrentActorPointer->y_rotation) < 0x400) {
            M2C_FIELD(var_t1_103, f32 *, 0xC) = 3.1415927f;
        } else {
            M2C_FIELD(var_t1_103, f32 *, 0xC) = 0.0f;
        }
    }
    temp_f0_887 = M2C_FIELD(var_t1_103, f32 *, 0xC);
    if (temp_f0_887 >= 6.2831855f) {
        M2C_FIELD(var_t1_103, f32 *, 0xC) = (f32) (temp_f0_887 - 6.2831855f);
    }
    if (M2C_FIELD(var_t1_103, f32 *, 0xC) < 0.0f) {
        M2C_FIELD(var_t1_103, f32 *, 0xC) = (f32) (M2C_FIELD(var_t1_103, f32 *, 0xC) + 6.2831855f);
    }
    if ((gPlayerPointer->unk6A & 0x40) && (gCurrentActorPointer == M2C_FIELD(sp6C, s32 *, 0x130))) {
        M2C_FIELD(var_t1_103, u8 *, 0x14) = 1U;
        M2C_FIELD(var_t1_103, f32 *, 0) = (f32) ((f64) M2C_FIELD(var_t1_103, f32 *, 0) + 0.2);
        if (M2C_FIELD(var_t1_103, f32 *, 0) > 15.0f) {
            M2C_FIELD(var_t1_103, f32 *, 0) = 15.0f;
        }
    } else {
        temp_f0_941 = (f64) M2C_FIELD(var_t1_103, f32 *, 0);
        M2C_FIELD(var_t1_103, u8 *, 0x14) = 0U;
        M2C_FIELD(var_t1_103, f32 *, 0) = (f32) (temp_f0_941 + ((0.0 - temp_f0_941) * 0.03));
        if ((f64) M2C_FIELD(var_t1_103, f32 *, 0) < 2.0) {
            M2C_FIELD(var_t1_103, f32 *, 0) = 0.0f;
        }
    }
    if ((gPlayerPointer->unk6A & 0x40) && (gCurrentActorPointer == M2C_FIELD(sp6C, s32 *, 0x130))) {
        if (((f64) M2C_FIELD(sp6C, f32 *, 0x138) < 1.5) && (((temp_f0_985 = (f64) M2C_FIELD(var_t1_103, f32 *, 0xC), (temp_f0_985 > 4.0)) && (temp_f0_985 < 4.71238899230957)) || ((temp_f0_985 < 1.5707963705062866) && (temp_f0_985 > 0.9)))) {
            M2C_FIELD(sp6C, f32 *, 0x14C) = (f32) ((f32) D_global_asm_8075037C * (M2C_FIELD(var_t1_103, f32 *, 0) / 15.0f));
            M2C_FIELD(sp6C, f32 *, 0x150) = (f32) ((f32) D_global_asm_80750380 * (M2C_FIELD(var_t1_103, f32 *, 0) / 15.0f));
        } else {
            M2C_FIELD(sp6C, f32 *, 0x14C) = 200.0f;
            M2C_FIELD(sp6C, f32 *, 0x150) = 200.0f;
        }
        M2C_FIELD(sp6C, s16 *, 0x154) = (s16) (gCurrentActorPointer->y_rotation & 0xFFF);
        temp_f0_1045 = (f64) M2C_FIELD(var_t1_103, f32 *, 0xC);
        if ((temp_f0_1045 < 1.5707963705062866) || (temp_f0_1045 > 4.71238911151886)) {
            M2C_FIELD(sp6C, s16 *, 0x154) = (s16) ((M2C_FIELD(sp6C, s16 *, 0x154) + 0x800) & 0xFFF);
        }
    }
    temp_s0_1061 = gCurrentActorPointer;
    temp_a0_1063 = temp_s0_1061->unk58;
    if ((temp_a0_1063 == ACTOR_VINE_BROWN) || (temp_a0_1063 == ACTOR_VINE)) {
        sp7C = var_t1_103;
        gCurrentActorPointer->position.f[1] = (f32) (((f64) func_global_asm_80612D1C(M2C_FIELD(var_t1_103, f32 *, 0x20)) * 5.0) + (f64) M2C_FIELD(var_t1_103, f32 *, 0x1C));
        M2C_FIELD(var_t1_103, f32 *, 0x20) = (f32) (M2C_FIELD(var_t1_103, f32 *, 0x20) + M2C_FIELD(var_t1_103, f32 *, 0x24));
    }
    renderActor(temp_s0_1061, 0U);
}
#endif

void func_global_asm_8072EF7C(Actor *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, f32 arg5, f32 arg6, f32 arg7, u8 arg8, s16 arg9, s16 argA, s16 argB, s16 argC);

extern s16 D_global_asm_8075037C;
extern s16 D_global_asm_80750380;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    u8 unk28;
} AAD_global_asm_80698120;

/*
void func_global_asm_80698120(u8 arg0) {
    PlayerAdditionalActorData *PaaD;
    u8 sp63;
    s16 i;
    f32 var_f2;
    s16 var_t0;
    AnimationStateUnk1C *temp_v0;
    AAD_global_asm_80698120 *aaD;
    s32 pad2;
    s32 pad;

    aaD = gCurrentActorPointer->additional_actor_data;
    PaaD = character_change_array->playerPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        aaD->unk0 = 0.0f;
        aaD->unk4 = 0.104719758f;
        aaD->unkC = 0;
        aaD->unk8 = 0.75f;
        aaD->unk10 = 0.0f;
        aaD->unk1C = gCurrentActorPointer->y_position;
        aaD->unk20 = 0.0f;
        aaD->unk24 = RandClamp(100) / 1000.0 + 0.1;
        aaD->unk18 = 0.0f;
        gCurrentActorPointer->animation_state->unk1C = malloc(0x80);
        func_global_asm_8072EE7C(
            gCurrentActorPointer,
            0,
            0,
            0,
            0,
            arg0 * 0.33333299999999999,
            0.15f,
            100.0f,
            20.0f,
            8.0f,
            0.0f,
            0,
            0.0f,
            0.0f,
            0
        );
        for (i = 1; i < arg0; i++) {
            func_global_asm_8072EF7C(gCurrentActorPointer, 0, i + 1, i - 1, i, 0.3333329856f, 0.0f, 0.0f, 0, 0, 0, 0, 0);
        }
        gCurrentActorPointer->unk130 = 0x3C;
        gCurrentActorPointer->unk131 = 0xC8;
        aaD->unk14 = 0;
        aaD->unk15 = 0;
        aaD->unk28 = isFlagSet(PERMFLAG_ITEM_MOVE_VINES, FLAG_TYPE_PERMANENT)
            || (D_global_asm_807FBB64 & 0x10000000)
            || gameIsInDKTVMode();
    }
    if ((gPlayerPointer->control_state == 0x63) || (aaD->unk28 == 0) || ((reinterpret_cast(s32, gCurrentActorPointer->unk124->unk0) == 1) && !(PaaD->unk1F0 & 0x40))) {
        gCurrentActorPointer->object_properties_bitfield &= 0xFBFFFFFB;
    } else {
        gCurrentActorPointer->object_properties_bitfield |= 0x04000004;
    }
    for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
        if (D_global_asm_807FBB70.unk278[i] == 0) {
            aaD->unk16 = 0x50;
        }
    }
    i = 0;
    if (aaD->unk16) {
        gCurrentActorPointer->y_position = gCurrentActorPointer->y_position - 1.0;
        aaD->unk16 = aaD->unk16 - 1;
        aaD->unk1C = aaD->unk1C - 1.0;
    }
    temp_v0 = gCurrentActorPointer->animation_state->unk1C;
    if (aaD->unk0 > 2.0f) {
        if ((aaD->unkC < 3.926990986f) && (3.926990986f <= (aaD->unkC + aaD->unk4))) {
            if (gCurrentActorPointer->unk58 == ACTOR_CHAIN) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x257, ((aaD->unk0 * 100.0) / 15.0f), 0x7F, 5);
                i = 0;
            } else {
                playSoundAtActorPosition(gCurrentActorPointer, 0x1C, ((aaD->unk0 * 100.0) / 15.0f), 0x7F, 5);
                i = 0;
            }
        }
        if ((aaD->unkC < 0.7853981853f) && (0.7853981853f <= (aaD->unkC + aaD->unk4))) {
            if (gCurrentActorPointer->unk58 == ACTOR_CHAIN) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x258, ((aaD->unk0 * 25.0) / 15.0f), 0x7F, 0x14);
            } else {
                playSoundAtActorPosition(gCurrentActorPointer, 0x1D, ((aaD->unk0 * 25.0) / 15.0f), 0x7F, 0x14);
            }
        }
    }
    if ((gCurrentActorPointer->unk58 != ACTOR_CHAIN) && (aaD->unk0 > 10.0f)) {
        if ((aaD->unkC < 2.356194496f) && (2.356194496f <= (aaD->unkC + aaD->unk4))) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x1E, 0xFF, 0x7F, 0x14);
        }
        if ((aaD->unkC < 5.497786999f) && (5.497786999f <= (aaD->unkC + aaD->unk4))) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x1E, 0xFF, 0x7F, 0x14);
        }
    }

    switch (gCurrentActorPointer->unk58) {
        case ACTOR_CHAIN:
        case ACTOR_UNKNOWN_68:
            sp63 = 1;
            break;
        case ACTOR_VINE:
        case ACTOR_VINE_BROWN:
            sp63 = 2;
            break;
    }

    aaD->unkC += ((aaD->unk4 * D_global_asm_80744478) * 0.5);
    aaD->unk10 = func_global_asm_80612D1C(aaD->unkC) * aaD->unk0;
    for (;i < 0xE; i++) {
        temp_v0 = &temp_v0[i];
        temp_v0->unk0 = -0x80;
        temp_v0->unk1 = i + sp63;
        temp_v0->unk4 = 0;
        temp_v0->unk6 = 0;
        temp_v0->unk2 = (aaD->unk10 / 360.0) * 65535.0;
        aaD->unk10 = aaD->unk10 * aaD->unk8;
    }

    // Vines (brown and green)
    if ((gCurrentActorPointer->unk58 == ACTOR_VINE) || (gCurrentActorPointer->unk58 == ACTOR_VINE_BROWN)) {
        temp_v0 = &temp_v0[i];
        temp_v0->unk0 = -0x80;
        temp_v0->unk1 = 1;
        temp_v0->unk2 = 0;
        temp_v0->unk6 = 0;
        temp_v0->unk4 = (aaD->unk18 / 360.0) * 65535.0;
        i++;
        aaD->unk18 += 20.0f;
        if (aaD->unk18 > 360.0f) {
            aaD->unk18 -= 360.0f;
        }
    }
    temp_v0[i].unk0 = 0;

    // Leaving vine
    if (gPlayerPointer->control_state == 0x58) {
        aaD->unk15 = 5;
    } else {
        if (aaD->unk15) {
            aaD->unk15--;
        }
    }
    if ((gPlayerPointer->unk6A & 0x40) && (aaD->unk14 == 0) && (gCurrentActorPointer == PaaD->unk130)) {
        aaD->unk0 = 15.0f;
        if (func_global_asm_806CC14C(gPlayerPointer->y_rotation, gCurrentActorPointer->y_rotation) < 0x400) {
            aaD->unkC = 3.141592741f;
        } else {
            aaD->unkC = 0.0f;
        }
    }
    if (MATH_2PI_F <= aaD->unkC) {
        aaD->unkC -= MATH_2PI_F;
    }
    if (aaD->unkC < 0.0f) {
        aaD->unkC += MATH_2PI_F;
    }
    if ((gPlayerPointer->unk6A & 0x40) && (gCurrentActorPointer == PaaD->unk130)) {
        aaD->unk14 = 1;
        aaD->unk0 += 0.2;
        if (aaD->unk0 > 15.0f) {
            aaD->unk0 = 15.0f;
        }
    } else {
        aaD->unk14 = 0;
        aaD->unk0 = aaD->unk0 + ((0.0 - aaD->unk0) * 0.03);
        if (aaD->unk0 < 2.0) {
            aaD->unk0 = 0.0f;
        }
    }
    if ((gPlayerPointer->unk6A & 0x40) && (gCurrentActorPointer == PaaD->unk130)) {
        if ((PaaD->unk138 < 1.5) && ((((aaD->unkC > 4.0)) && (aaD->unkC < 4.71238899230957031)) || ((aaD->unkC < 1.57079637050628662) && (0.9 < aaD->unkC)))) {
            PaaD->unk14C = D_global_asm_8075037C * (aaD->unk0 / 15.0f);
            PaaD->unk150 = D_global_asm_80750380 * (aaD->unk0 / 15.0f);
        } else {
            PaaD->unk14C = 200.0f;
            PaaD->unk150 = 200.0f;
        }
        PaaD->unk154 = gCurrentActorPointer->y_rotation & 0xFFF;
        if ((aaD->unkC < 1.57079637050628662) || (4.71238911151885986 < aaD->unkC)) {
            PaaD->unk154 = (PaaD->unk154 + 0x800) & 0xFFF;
        }
    }
    // Vines (brown and green)
    if ((gCurrentActorPointer->unk58 == ACTOR_VINE_BROWN) || (gCurrentActorPointer->unk58 == ACTOR_VINE)) {
        gCurrentActorPointer->y_position = (func_global_asm_80612D1C(aaD->unk20) * 5.0) + aaD->unk1C;
        aaD->unk20 += aaD->unk24;
    }
    renderActor(gCurrentActorPointer, 0);
}
*/

void func_global_asm_80698FEC(void) {
    func_global_asm_80698120(0xE);
}

void func_global_asm_8069900C(void) {
    func_global_asm_80698120(0xB);
}

void func_global_asm_8069902C(void) {
    func_global_asm_80698120(0xB);
}

void func_global_asm_8069904C(void) {
    func_global_asm_80698120(0xE);
}
