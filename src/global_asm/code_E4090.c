#include "common.h"

extern u8 D_global_asm_80750AB8;
extern s32 D_global_asm_80750FF0;

// .data
extern f32 D_global_asm_807531E0[];
extern f32 D_global_asm_807531FC[]; // Kong Walking Maximum Velocity
extern f32 D_global_asm_80753250[];
extern s16 D_global_asm_80753354[];
extern f32 D_global_asm_807534B8[];
extern s16 D_global_asm_807534D4[];
extern f32 D_global_asm_807535CC[];
extern f32 D_global_asm_807536E4[];
extern s16 D_global_asm_8075380C[];
extern s16 D_global_asm_8075381C[];
extern s16 D_global_asm_8075382C[];
extern s16 D_global_asm_8075385C[];
extern s16 D_global_asm_8075395C[];
extern f32 D_global_asm_8075396C[];
extern f32 D_global_asm_80753988[];
extern s16 D_global_asm_80753B34[];
extern f32 D_global_asm_80753BA4[];
extern f32 D_global_asm_80753BC0[];
extern f32 D_global_asm_80753BDC[];
extern f32 D_global_asm_80753BF8[];
extern s16 D_global_asm_80753C94[];
extern f32 D_global_asm_80753D08[];
extern f32 D_global_asm_80753DC8[];
extern f32 D_global_asm_80753DE4[];
extern s16 D_global_asm_80753E64[];

extern f64 D_global_asm_8075D328;// = 0.8;
extern u32 D_global_asm_80767CC0;
extern s32 D_global_asm_807FBB68;
extern u8 D_global_asm_807FBB8C;
extern u8 D_global_asm_807FC8B9;
extern f32 D_global_asm_807FD888;

s32 handleInputsForControlState(s32 arg0);
f32 func_global_asm_806E0454(f32, f32);
void func_global_asm_8072FE60(f32);
void func_global_asm_806E1630(void);
void func_global_asm_806DF390(Actor*, PlayerAdditionalActorData*, u8);
void func_global_asm_806DF3D0(Actor*, PlayerAdditionalActorData*, u8);
void func_global_asm_806CD424(s16, f32, f32); // TODO: Is this signature correct?

void func_global_asm_806DF390(Actor *arg0, PlayerAdditionalActorData *arg1, u8 arg2) {
    s32 phi_a3;

    phi_a3 = 0x4A;
    if (arg2) {
        phi_a3 = 0x4C;
    }
    arg1->unk1A3 = 0;
    playAnimation(arg0, phi_a3);
}

void func_global_asm_806DF3D0(Actor *arg0, PlayerAdditionalActorData *arg1, u8 arg2) {
    s32 sp1C = 0x4B;
    s32 phi_a3 = 2;

    if (func_global_asm_806F8AD4(3, arg1->unk1A4)) {
        phi_a3 = 3;
    }
    func_global_asm_806F8BC4(phi_a3, 0, 0);
    if (arg2 != 0) {
        sp1C = 0x4D;
    }
    playAnimation(arg0, sp1C);
}

void func_global_asm_806DF44C(Actor* arg0, PlayerAdditionalActorData *arg1, u8 arg2) {
    if (arg1->unk8C != 0) {
        func_global_asm_806DF390(arg0, arg1, arg2);
        return;
    }
    func_global_asm_806DF3D0(arg0, arg1, arg2);
}

void func_global_asm_806DF494(s16 *arg0, s16 arg1, s16 arg2) {
    s16 var_v0;
    s16 var_a2;

    arg1 &= 0xFFF;
    var_v0 = (arg1 - *arg0);
    if (var_v0) {
        var_a2 = ABS(var_v0);
        var_v0 /= var_a2;
        if (var_a2 >= 0x801) {
            var_a2 = 0x1000 - var_a2;
            var_v0 *= -1;
        }
        if (var_a2 < ABS(arg2)) {
            *arg0 = arg1;
        } else {
            *arg0 += (var_v0 * arg2);
            *arg0 &= 0xFFF;
        }
    }
}

void func_global_asm_806DF5A0(s16 *arg0, s16 arg1, s16 arg2, s16 arg3) {
    s16 var_v0;
    s16 var_a2;

    arg1 &= 0xFFF;
    var_v0 = (arg1 - *arg0);
    if (var_v0) {
        var_a2 = ABS(var_v0);
        var_v0 &= 0xFFF;
        if (var_a2 >= 0x801) {
            var_a2 = 0x1000 - var_a2;
        }
        if (arg2 >= var_a2) {
            *arg0 = arg1;
        } else if (arg3 < var_v0) {
            *arg0 = *arg0 - arg2;
        } else {
            *arg0 = *arg0 + arg2;
        }
        *arg0 &= 0xFFF;
    }
}

void func_global_asm_806DF670(s16 *arg0, s16 arg1, s16 arg2) {
    s16 temp_v0 = arg1 - *arg0;
    if (temp_v0 != 0) {
        // TODO: Is there a better way to express this?
        if (((temp_v0 & 0xFFF) << 0x10 >> 0x10) + arg2 >= 0x1000) {
            *arg0 = arg1;
        } else {
            *arg0 = (*arg0 + arg2) & 0xFFF;
        }
    }
}

// doable, stack, regalloc
// https://decomp.me/scratch/hyCim
#if 1 // NMDRAFT handleInputsForControlState
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_E4090/handleInputsForControlState.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_807FD63A;

s32 handleInputsForControlState(s32 arg0) {
    f32 sp44;
    f32 sp40;
    f32 sp38;
    s32 sp2C;
    ControlStateInputHandler *sp1C;
    ControlStateInputHandler *temp_v0_371;
    Struct807FD610 *temp_a1_118;
    Struct807FD610 *temp_a1_57;
    Struct807FD610 *temp_a3_352;
    Struct807FD610 *var_a1_272;
    f32 *var_v1_354;
    f32 temp_f0_222;
    f32 temp_f12_232;
    f32 temp_f14_215;
    f32 temp_f18_318;
    f32 temp_f2_220;
    f32 temp_f4_361;
    f32 temp_f8_273;
    f32 var_f14_225;
    f32 var_f16_226;
    f32 var_f2_224;
    s16 temp_t7_357;
    s16 var_t0_340;
    s32 temp_f10_333;
    s32 var_a0_355;
    s8 temp_a0_67;
    s8 temp_a0_90;
    s8 temp_v0_162;
    s8 temp_v0_172;
    s8 var_v0_102;
    s8 var_v0_72;
    s8 var_v0_79;
    s8 var_v0_95;
    u16 var_v0_386;
    u16 var_v0_504;
    u8 temp_a2_264;
    u8 temp_v0_208;
    u8 var_v0_181;
    u8 var_v1_200;
    void *var_v0_353;

    sp2C = (s32) gCurrentPlayer->control_state;
    *(&D_global_asm_807FD63A + (cc_player_index * 0x34)) = func_global_asm_806DFF34(D_global_asm_807ECDEC->button, (u16 *) &D_global_asm_80750FF0);
    temp_a1_57 = &D_global_asm_807FD610[cc_player_index];
    temp_a1_57->unk2C = func_global_asm_806DFF34(D_global_asm_807ECDF0, (u16 *) &D_global_asm_80750FF0);
    if (extra_player_info_pointer->unk1F4 & 0x20) {
        temp_a1_57->unk2A = 0;
        temp_a1_57->unk2C = 0;
    }
    temp_a0_67 = D_global_asm_807ECDEC->stick_x;
    if (temp_a0_67 >= -0x4F) {
        var_v0_72 = temp_a0_67;
    } else {
        var_v0_72 = -0x50;
    }
    if (var_v0_72 < 0x50) {
        var_v0_79 = -0x50;
        if (temp_a0_67 >= -0x4F) {
            var_v0_79 = temp_a0_67;
        }
        D_global_asm_807ECDEC->stick_x = var_v0_79;
    } else {
        D_global_asm_807ECDEC->stick_x = 0x50;
    }
    temp_a0_90 = D_global_asm_807ECDEC->stick_y;
    if (temp_a0_90 >= -0x4F) {
        var_v0_95 = temp_a0_90;
    } else {
        var_v0_95 = -0x50;
    }
    if (var_v0_95 < 0x50) {
        var_v0_102 = -0x50;
        if (temp_a0_90 >= -0x4F) {
            var_v0_102 = temp_a0_90;
        }
        D_global_asm_807ECDEC->stick_y = var_v0_102;
    } else {
        D_global_asm_807ECDEC->stick_y = 0x50;
    }
    temp_a1_118 = &D_global_asm_807FD610[cc_player_index];
    temp_a1_118->unk2E = D_global_asm_807ECDEC->stick_x;
    temp_a1_118->unk2F = D_global_asm_807ECDEC->stick_y;
    if (extra_player_info_pointer->unk1F4 & 0x20) {
        temp_a1_118->unk2E = 0;
        temp_a1_118->unk2F = 0;
    }
    if (extra_player_info_pointer->unk1F0 & 0x100) {
        temp_a1_118->unk2E = (s8) (s32) ((f64) temp_a1_118->unk2E * 0.5);
        temp_a1_118->unk2F = (s8) (s32) ((f64) temp_a1_118->unk2F * 0.5);
    }
    if (extra_player_info_pointer->unk1F0 & 0x80) {
        temp_a1_118->unk2E = -temp_a1_118->unk2E;
        temp_a1_118->unk2F = -temp_a1_118->unk2F;
    }
    temp_v0_162 = temp_a1_118->unk2E;
    if (temp_v0_162 > 0) {
        temp_a1_118->unk30 = (u8) temp_v0_162;
    } else {
        temp_a1_118->unk30 = (u8) -temp_v0_162;
    }
    temp_v0_172 = temp_a1_118->unk2F;
    if (temp_v0_172 > 0) {
        temp_a1_118->unk31 = (u8) temp_v0_172;
    } else {
        temp_a1_118->unk31 = (u8) -temp_v0_172;
    }
    var_v0_181 = temp_a1_118->unk30;
    if (((s32) var_v0_181 < 5) && ((s32) temp_a1_118->unk31 < 5)) {
        temp_a1_118->unk2E = 0;
        temp_a1_118->unk30 = 0;
        temp_a1_118->unk2F = 0;
        temp_a1_118->unk31 = 0;
        var_v0_181 = 0 & 0xFF;
    }
    if ((s32) var_v0_181 < 2) {
        temp_a1_118->unk2E = 0;
        temp_a1_118->unk30 = 0;
    }
    var_v1_200 = temp_a1_118->unk31;
    if ((s32) var_v1_200 < 2) {
        temp_a1_118->unk2F = 0;
        temp_a1_118->unk31 = 0;
        var_v1_200 = 0 & 0xFF;
    }
    temp_v0_208 = temp_a1_118->unk30;
    temp_f14_215 = (f32) (temp_v0_208 * temp_v0_208);
    sp44 = temp_f14_215;
    temp_f2_220 = (f32) (var_v1_200 * var_v1_200);
    sp40 = temp_f2_220;
    temp_f0_222 = sqrtf(temp_f14_215 + temp_f2_220);
    var_f2_224 = temp_f2_220;
    var_f14_225 = temp_f14_215;
    var_f16_226 = temp_f0_222;
    if (var_f2_224 < var_f14_225) {
        temp_f12_232 = var_f14_225;
        var_f14_225 = var_f2_224;
        var_f2_224 = temp_f12_232;
    }
    if (var_f2_224 != 0.0f) {
        var_f16_226 = temp_f0_222 * (f32) (1.0 - ((f64) (var_f14_225 / var_f2_224) * 0.15));
    }
    if (var_f16_226 > 70.0f) {
        var_f16_226 = 70.0f;
    }
    temp_a2_264 = cc_player_index;
    var_a1_272 = &D_global_asm_807FD610[temp_a2_264];
    temp_f8_273 = var_a1_272->unk4;
    var_a1_272->unk4 = var_f16_226;
    var_a1_272->unkC = var_f16_226 - temp_f8_273;
    if (var_f16_226 != 0.0f) {
        var_a1_272->unk0 = 0;
        var_a1_272->unk8 = (var_f16_226 - 5.0f) / 65.0f;
    } else {
        var_a1_272->unk8 = 0.0f;
        var_a1_272->unk0 += 1;
    }
    if (var_f16_226 != 0.0f) {
        sp38 = var_f16_226;
        temp_f18_318 = (func_global_asm_80611BB4((f32) var_a1_272->unk2E, (f32) -var_a1_272->unk2F) * 4096.0f) / 6.2831855f;
        var_a1_272 = &D_global_asm_807FD610[cc_player_index];
        temp_f10_333 = (s32) temp_f18_318;
        var_t0_340 = (s16) temp_f10_333;
        var_a1_272->unk28 = (character_change_array[cc_player_index].unk2C8 + temp_f10_333) & 0xFFF;
    } else {
        var_t0_340 = var_a1_272->unk20[0];
    }
    temp_a3_352 = &D_global_asm_807FD610[temp_a2_264];
    var_v0_353 = temp_a3_352 + 6;
    var_v1_354 = &temp_a3_352->unkC;
    var_a0_355 = 3;
    do {
        temp_t7_357 = M2C_FIELD(var_v0_353, s16 *, 0x1E);
        var_a0_355 -= 1;
        var_v0_353 -= 2;
        M2C_FIELD(var_v0_353, s16 *, 0x22) = temp_t7_357;
        temp_f4_361 = M2C_FIELD(var_v1_354, f32 *, 0xC);
        var_v1_354 -= 4;
        M2C_FIELD(var_v1_354, f32 *, 0x14) = temp_f4_361;
    } while (var_a0_355 != 0);
    temp_v0_371 = &D_global_asm_80751004[arg0];
    var_a1_272->unk20[0] = var_t0_340;
    var_a1_272->unk10[0] = var_f16_226;
    sp1C = temp_v0_371;
    temp_v0_371->unk4();
    var_v0_386 = *(&D_global_asm_807FD63A + (cc_player_index * 0x34));
    if (var_v0_386 & 0x1000) {
        sp1C->unk0();
        var_v0_386 = *(&D_global_asm_807FD63A + (cc_player_index * 0x34));
    }
    if (var_v0_386 & 0x8000) {
        sp1C->unk8();
    } else {
        sp1C->unk14();
    }
    if (*(&D_global_asm_807FD63A + (cc_player_index * 0x34)) & 0x4000) {
        sp1C->unkC();
    } else {
        sp1C->unk18();
    }
    if (*(&D_global_asm_807FD63A + (cc_player_index * 0x34)) & 0x2000) {
        sp1C->unk10();
    } else {
        sp1C->unk1C();
    }
    if (*(&D_global_asm_807FD63A + (cc_player_index * 0x34)) & 0x10) {
        sp1C->unk24();
    } else {
        sp1C->unk2C();
    }
    var_v0_504 = *(&D_global_asm_807FD63A + (cc_player_index * 0x34));
    if (var_v0_504 & 0x20) {
        sp1C->unk20();
        var_v0_504 = *(&D_global_asm_807FD63A + (cc_player_index * 0x34));
    }
    if (var_v0_504 & 8) {
        sp1C->unk30();
        var_v0_504 = *(&D_global_asm_807FD63A + (cc_player_index * 0x34));
    }
    if (var_v0_504 & 4) {
        sp1C->unk3C();
        var_v0_504 = *(&D_global_asm_807FD63A + (cc_player_index * 0x34));
    }
    if (var_v0_504 & 2) {
        sp1C->unk34();
        var_v0_504 = *(&D_global_asm_807FD63A + (cc_player_index * 0x34));
    }
    if (var_v0_504 & 1) {
        sp1C->unk38();
    }
    sp1C->unk40();
    return gCurrentPlayer->control_state - sp2C;
}
#endif

typedef struct {
    void (*unk0)(void); // Start Button Pressed Handler
    void (*unk4)(void); // Always Called (before input handlers)
    void (*unk8)(void); // A Button Pressed Handler
    void (*unkC)(void); // B Button Pressed Handler
    void (*unk10)(void); // Z Button Pressed Handler
    void (*unk14)(void); // A Button Released Handler
    void (*unk18)(void); // B Button Released Handler
    void (*unk1C)(void); // Z Button Released Handler
    void (*unk20)(void); // L Button Pressed Handler
    void (*unk24)(void); // R Button Pressed Handler
    void (*unk28)(void);
    void (*unk2C)(void); // R Button Released Handler
    void (*unk30)(void); // C-Up Pressed Handler
    void (*unk34)(void); // C-Left Pressed Handler
    void (*unk38)(void); // C-Right Pressed Handler
    void (*unk3C)(void); // C-Down Pressed Handler
    void (*unk40)(void); // Always Called (after input handlers)
} ControlStateInputHandler;
extern ControlStateInputHandler D_global_asm_80751004[]; // TODO: rodata?

extern u16 D_global_asm_807ECDF0;

/*
s32 handleInputsForControlState(s32 controlState) {
    ControlStateInputHandler *inputHandler;
    f32 temp_f18;
    f32 var_f14; // sp44
    f32 var_f2; // sp40
    f32 temp_f8;
    f32 var_f16; // sp38
    s16 var_t0;
    s32 var_a0;
    s32 oldControlState; // sp2C
    f32 temp_f12;

    oldControlState = gCurrentPlayer->control_state;

    // Read button inputs
    D_global_asm_807FD610[cc_player_index].unk2A = func_global_asm_806DFF34(D_global_asm_807ECDEC->button, &D_global_asm_80750FF0);
    D_global_asm_807FD610[cc_player_index].unk2C = func_global_asm_806DFF34(D_global_asm_807ECDF0, &D_global_asm_80750FF0);

    // Buttons disabled?
    if (extra_player_info_pointer->unk1F4 & 0x20) {
        D_global_asm_807FD610[cc_player_index].unk2A = 0;
        D_global_asm_807FD610[cc_player_index].unk2C = 0;
    }

    // Read joystick inputs and clamp between -80 and 80
    D_global_asm_807ECDEC->stick_x = MIN(MAX(D_global_asm_807ECDEC->stick_x, -80), 80);
    D_global_asm_807ECDEC->stick_y = MIN(MAX(D_global_asm_807ECDEC->stick_y, -80), 80);
    D_global_asm_807FD610[cc_player_index].unk2E = D_global_asm_807ECDEC->stick_x;
    D_global_asm_807FD610[cc_player_index].unk2F = D_global_asm_807ECDEC->stick_y;

    // Joystick disabled?
    if (extra_player_info_pointer->unk1F4 & 0x20) {
        D_global_asm_807FD610[cc_player_index].unk2E = 0;
        D_global_asm_807FD610[cc_player_index].unk2F = 0;
    }
    // Joystick movement halved?
    if (extra_player_info_pointer->unk1F0 & 0x100) {
        D_global_asm_807FD610[cc_player_index].unk2E *= 0.5;
        D_global_asm_807FD610[cc_player_index].unk2F *= 0.5;
    }
    // Joystick inverted?
    if (extra_player_info_pointer->unk1F0 & 0x80) {
        D_global_asm_807FD610[cc_player_index].unk2E = -D_global_asm_807FD610[cc_player_index].unk2E;
        D_global_asm_807FD610[cc_player_index].unk2F = -D_global_asm_807FD610[cc_player_index].unk2F;
    }

    // Compute absolute joystick magnitude
    D_global_asm_807FD610[cc_player_index].unk30 = ABS(D_global_asm_807FD610[cc_player_index].unk2E);
    D_global_asm_807FD610[cc_player_index].unk31 = ABS(D_global_asm_807FD610[cc_player_index].unk2F);

    // Joystick deadzone
    if (D_global_asm_807FD610[cc_player_index].unk30 < 5 && D_global_asm_807FD610[cc_player_index].unk31 < 5) {
        D_global_asm_807FD610[cc_player_index].unk2E = 0;
        D_global_asm_807FD610[cc_player_index].unk30 = 0;
        D_global_asm_807FD610[cc_player_index].unk2F = 0;
        D_global_asm_807FD610[cc_player_index].unk31 = 0;
    }
    if (D_global_asm_807FD610[cc_player_index].unk30 < 2) {
        D_global_asm_807FD610[cc_player_index].unk2E = 0;
        D_global_asm_807FD610[cc_player_index].unk30 = 0;
    }
    if (D_global_asm_807FD610[cc_player_index].unk31 < 2) {
        D_global_asm_807FD610[cc_player_index].unk2F = 0;
        D_global_asm_807FD610[cc_player_index].unk31 = 0;
    }
    var_f14 = D_global_asm_807FD610[cc_player_index].unk30 * D_global_asm_807FD610[cc_player_index].unk30;
    var_f2 = D_global_asm_807FD610[cc_player_index].unk31 * D_global_asm_807FD610[cc_player_index].unk31;
    var_f16 = sqrtf(var_f14 + var_f2);
    if (var_f2 < var_f14) {
        temp_f12 = var_f14;
        var_f14 = var_f2;
        var_f2 = temp_f12;
    }
    if (var_f2 != 0.0f) {
        var_f16 *= (f32)(1.0 - ((var_f14 / var_f2) * 0.15));
    }
    if (var_f16 > 70.0f) {
        var_f16 = 70.0f;
    }
    temp_f8 = D_global_asm_807FD610[cc_player_index].unk4;
    D_global_asm_807FD610[cc_player_index].unk4 = var_f16;
    D_global_asm_807FD610[cc_player_index].unkC = var_f16 - temp_f8;
    if (var_f16 != 0.0f) {
        D_global_asm_807FD610[cc_player_index].unk0 = 0;
        D_global_asm_807FD610[cc_player_index].unk8 = (var_f16 - 5.0f) / 65.0f;
    } else {
        D_global_asm_807FD610[cc_player_index].unk0++;
        D_global_asm_807FD610[cc_player_index].unk8 = 0.0f;
    }
    if (var_f16 != 0.0f) {
        var_t0 = (func_global_asm_80611BB4(D_global_asm_807FD610[cc_player_index].unk2E, -D_global_asm_807FD610[cc_player_index].unk2F) * 4096.0f) / MATH_2PI_F;
        D_global_asm_807FD610[cc_player_index].unk28 = (character_change_array[cc_player_index].unk2C8 + var_t0);
        D_global_asm_807FD610[cc_player_index].unk28 &= 0xFFF;
    } else {
        var_t0 = D_global_asm_807FD610[cc_player_index].unk20[0];
    }
    for (var_a0 = 3; var_a0 != 0; var_a0--) {
        D_global_asm_807FD610[cc_player_index].unk20[var_a0] = D_global_asm_807FD610[cc_player_index].unk20[var_a0 - 1];
        D_global_asm_807FD610[cc_player_index].unk10[var_a0] = D_global_asm_807FD610[cc_player_index].unk10[var_a0 - 1];
    }
    D_global_asm_807FD610[cc_player_index].unk20[var_a0] = var_t0;
    D_global_asm_807FD610[cc_player_index].unk10[var_a0] = var_f16;

    // Handle inputs for this control state
    inputHandler = &D_global_asm_80751004[controlState];
    inputHandler->unk4();
    if (D_global_asm_807FD610[cc_player_index].unk2A & START_BUTTON) {
        inputHandler->unk0();
    }
    if (D_global_asm_807FD610[cc_player_index].unk2A & A_BUTTON) {
        inputHandler->unk8();
    } else {
        inputHandler->unk14();
    }
    if (D_global_asm_807FD610[cc_player_index].unk2A & B_BUTTON) {
        inputHandler->unkC();
    } else {
        inputHandler->unk18();
    }
    if (D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG) {
        inputHandler->unk10();
    } else {
        inputHandler->unk1C();
    }
    if (D_global_asm_807FD610[cc_player_index].unk2A & R_TRIG) {
        inputHandler->unk24();
    } else {
        inputHandler->unk2C();
    }
    if (D_global_asm_807FD610[cc_player_index].unk2A & L_TRIG) {
        inputHandler->unk20();
    }
    if (D_global_asm_807FD610[cc_player_index].unk2A & U_CBUTTONS) {
        inputHandler->unk30();
    }
    if (D_global_asm_807FD610[cc_player_index].unk2A & D_CBUTTONS) {
        inputHandler->unk3C();
    }
    if (D_global_asm_807FD610[cc_player_index].unk2A & L_CBUTTONS) {
        inputHandler->unk34();
    }
    if (D_global_asm_807FD610[cc_player_index].unk2A & R_CBUTTONS) {
        inputHandler->unk38();
    }
    inputHandler->unk40();
    return gCurrentPlayer->control_state - oldControlState;
}
*/

u16 func_global_asm_806DFF34(u16 arg0, u16 *arg1) {
    u16 i;
    u16 j;

    j = 0;
    i = 0;
    while (*arg1) {
        j |= *arg1;
        if (*arg1++ & arg0) {
            i |= *arg1;
        }
        arg1++;
    }
    return (i | (arg0 & ~j));
}

f32 func_global_asm_806DFFA0(f32 arg0, s16 arg1, s16 arg2) {
    return func_global_asm_80612790(arg2 - arg1) * arg0;
}

void func_global_asm_806DFFDC(s16 arg0) {
    f32 temp_f0;

    temp_f0 = func_global_asm_806DFFA0(extra_player_info_pointer->unk4, extra_player_info_pointer->unkA, arg0);
    if (temp_f0 > 0.0f) {
        extra_player_info_pointer->unk4 = temp_f0;
    } else {
        extra_player_info_pointer->unk4 = 0.0f;
    }
    extra_player_info_pointer->unkA = arg0;
}

void func_global_asm_806E0050(void) {
    extra_player_info_pointer->unk4 = 0.0f;
    extra_player_info_pointer->unkA = gCurrentActorPointer->y_rotation;
}

void func_global_asm_806E007C(void) {
    f32 temp_f2;
    f32 phi_f0 = extra_player_info_pointer->unk38;
    if (extra_player_info_pointer->unkC8 == 0) {
        phi_f0 *= 0.5;
    }
    if (extra_player_info_pointer->unkD6 != 0) {
        phi_f0 *= 0.5;
    }
    if ((D_global_asm_807FD610[cc_player_index].unk4 != 0.0f) && ((extra_player_info_pointer->unk1F4 & 8) == 0)) {
        temp_f2 = extra_player_info_pointer->unk34;
        extra_player_info_pointer->unk4 = ((D_global_asm_807FD610[cc_player_index].unk8 * (phi_f0 - temp_f2)) + temp_f2);
        extra_player_info_pointer->unkA = D_global_asm_807FD610[cc_player_index].unk28;
    } else {
        extra_player_info_pointer->unk4 = 0.0f;
        extra_player_info_pointer->unkA = gCurrentActorPointer->y_rotation;
    }
}

void func_global_asm_806E0178(void) {
    f32 phi_f0;
    f32 phi_f2;

    func_global_asm_806E007C();
    phi_f2 = D_global_asm_807FD610[cc_player_index].unk8;
    if (phi_f2 < 0.3) {
        phi_f2 = 0.3f;
    }
    phi_f0 = ABS(gCurrentActorPointer->unkEE - extra_player_info_pointer->unkA);
    if (phi_f0 > 2048) {
        phi_f0 = 4096 - phi_f0;
    }
    phi_f0 = MIN(400, phi_f0);
    phi_f0 *= 0.2;
    func_global_asm_806DF494(&gCurrentActorPointer->unkEE, extra_player_info_pointer->unkA,  phi_f0 * phi_f2);
}

void func_global_asm_806E0294(void) {
    f32 phi_f0;
    f32 phi_f2;

    func_global_asm_806E007C();
    phi_f2 = D_global_asm_807FD610[cc_player_index].unk8;
    if (D_global_asm_807FD610[cc_player_index].unk8 < 0.3) {
        phi_f2 = 0.3f;
    }
    phi_f0 = ABS(gCurrentActorPointer->unkEE - extra_player_info_pointer->unkA);
    if (phi_f0 > 2048.0f) {
        phi_f0 = 4096.0f - phi_f0;
    }
    phi_f0 = MIN(400, phi_f0);
    phi_f0 *= (extra_player_info_pointer->unk48 / 400.0);
    func_global_asm_806DF494(&gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkA, phi_f0 * phi_f2);
}

f32 func_global_asm_806E03C8(f32 arg0, f32 arg1) {
    f32 phi_f2;

    if (D_global_asm_807FD610[cc_player_index].unk30) {
        phi_f2 = MIN(70, D_global_asm_807FD610[cc_player_index].unk30);
        phi_f2 -= 2.0f;
        phi_f2 /= 68.0f;
        return ((arg1 - arg0) * phi_f2) + arg0;
    }
    return 0.0f;
}

f32 func_global_asm_806E0454(f32 arg0, f32 arg1) {
    f32 phi_f2;

    if (D_global_asm_807FD610[cc_player_index].unk31) {
        phi_f2 = MIN(70, D_global_asm_807FD610[cc_player_index].unk31);
        phi_f2 -= 2.0f;
        phi_f2 /= 68.0f;
        return ((arg1 - arg0) * phi_f2) + arg0;
    }
    return 0.0f;
}

void func_global_asm_806E04E0(void) {
    f32 phi_f2;
    f32 phi_f0;
    f32 phi_f3;

    func_global_asm_806E007C();
    if (D_global_asm_807FD610[cc_player_index].unkC > 0.0f) {
        phi_f2 = D_global_asm_807FD610[cc_player_index].unkC;
    } else {
        phi_f2 = -D_global_asm_807FD610[cc_player_index].unkC;
    }
    if (phi_f2 < 14.0f) {
        phi_f3 = (D_global_asm_807FD610[cc_player_index].unk8 * 0.7) + 0.3;
        phi_f0 = ABS(gCurrentActorPointer->y_rotation - extra_player_info_pointer->unkA);
        if (phi_f0 > 2048.0f) {
            phi_f0 = 4096.0f - phi_f0;
        }
        phi_f0 = MIN(400, phi_f0);
        phi_f0 *= (extra_player_info_pointer->unk48 / 400.0);
        phi_f2 = phi_f0 * phi_f3;
        func_global_asm_806DF494(&gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkA, phi_f2);
    }
}

void func_global_asm_806E0654(void) {
    func_global_asm_806E007C();
    func_global_asm_806DF494(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEA, extra_player_info_pointer->unk48);
}

void func_global_asm_806E0694(void) {
    func_global_asm_806E007C();
    func_global_asm_806DF494(&gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkA, extra_player_info_pointer->unk48);
    extra_player_info_pointer->unk4 = 0.0f;
}

void func_global_asm_806E06E8(void) {
    s16 phi_a1;

    if (gCurrentActorPointer->unkDA < 0x3C7) {
        phi_a1 = gCurrentActorPointer->unkD8 + 0x800;
    } else {
        phi_a1 = gCurrentActorPointer->unkEE + 0x800;
    }
    func_global_asm_806DF494(&gCurrentActorPointer->y_rotation, phi_a1, extra_player_info_pointer->unk48 / 4);
    extra_player_info_pointer->unk4 = 0.0f;
}

void func_global_asm_806E077C(void) {
    s16 phi_a1;

    if (gCurrentActorPointer->unkDA < 0x3C7) {
        phi_a1 = gCurrentActorPointer->unkD8;
    } else {
        phi_a1 = gCurrentActorPointer->unkEE;
    }
    func_global_asm_806DF494(&gCurrentActorPointer->y_rotation, phi_a1, extra_player_info_pointer->unk48 / 4);
    extra_player_info_pointer->unk4 = 0.0f;
}

void func_global_asm_806E07F8(void) {
    f32 phi_f0;
    s16 temp_v0_3;
    u8 phi_v0;
    s8 temp;

    func_global_asm_806E007C();
    phi_f0 = ABS(gCurrentActorPointer->y_rotation - gCurrentActorPointer->unkEE);
    if (phi_f0 > 2048.0f) {
        phi_f0 = 4096.0f - phi_f0;
    }
    phi_f0 = MIN(400.0f, phi_f0);
    phi_f0 *= (0.25 + (0.75 * (gCurrentActorPointer->unkB8 / extra_player_info_pointer->unk38)));

    // TODO: Can we get rid of this?
    if(phi_f0);

    func_global_asm_806DF494(
        &gCurrentActorPointer->y_rotation,
        gCurrentActorPointer->unkEE,
        extra_player_info_pointer->unk48 / 4);
    if (gCurrentActorPointer->control_state == 0x14) {
        return;
    }
    if (gCurrentActorPointer->control_state == 0xF) {
        temp_v0_3 = gCurrentActorPointer->animation_state->unk0->unk10;
        if ((temp_v0_3 == 0x1F2) || (temp_v0_3 == 0x1B3)) {
            if (D_global_asm_807FD610[cc_player_index].unk2E < -0x1E) {
                playAnimation(gCurrentActorPointer, 0x61);
                gCurrentActorPointer->control_state = 0x10;
                gCurrentActorPointer->control_state_progress = 0;
            } else if (D_global_asm_807FD610[cc_player_index].unk2E >= 0x1F) {
                playAnimation(gCurrentActorPointer, 0x5F);
                gCurrentActorPointer->control_state = 0x11;
                gCurrentActorPointer->control_state_progress = 0;
            } else if (D_global_asm_807FD610[cc_player_index].unk2F >= 0x1F) {
                playAnimation(gCurrentActorPointer, 0x63);
                gCurrentActorPointer->control_state = 0x12;
                gCurrentActorPointer->control_state_progress = 0;
            } else if (D_global_asm_807FD610[cc_player_index].unk2F < -0x1E) {
                playAnimation(gCurrentActorPointer, 0x65);
                gCurrentActorPointer->control_state = 0x13;
                gCurrentActorPointer->control_state_progress = 0;
            }
        }
    }
    // Joystick range check
    if (((D_global_asm_807FD610[cc_player_index].unk2E < 0x1E) && ((gCurrentActorPointer->control_state == 0x11))) || ((((D_global_asm_807FD610[cc_player_index].unk2F > -0x1E) )) && ((gCurrentActorPointer->control_state == 0x13))) || ((D_global_asm_807FD610[cc_player_index].unk2F < 0x1E) && (gCurrentActorPointer->control_state == 0x12)) || ((D_global_asm_807FD610[cc_player_index].unk2E >= -0x1D) && (gCurrentActorPointer->control_state == 0x10))) {
        if ((current_character_index[cc_player_index] == 2) && (gCurrentActorPointer->control_state != 0x12)) {
            playActorAnimation(gCurrentActorPointer, 0x191);
        } else {
            if (gCurrentActorPointer->control_state_progress == 1) {
                switch (gCurrentActorPointer->control_state) {
                    case 17:
                        playAnimation(gCurrentActorPointer, 0x60);
                        break;
                    case 16:
                        playAnimation(gCurrentActorPointer, 0x62);
                        break;
                    case 18:
                        playAnimation(gCurrentActorPointer, 0x64);
                        break;
                    case 19:
                        playAnimation(gCurrentActorPointer, 0x66);
                        break;
                }
            } else {
                playAnimation(gCurrentActorPointer, 0x68);
            }
        }

        gCurrentActorPointer->control_state = 0xF;
        gCurrentActorPointer->control_state_progress = 0;
    }
}

void func_global_asm_806E0BEC(void) {
    f32 phi_f0;
    f32 phi_f2;

    func_global_asm_806E007C();
    if (extra_player_info_pointer->unk4 != 0.0f) {
        phi_f2 = D_global_asm_807FD610[cc_player_index].unk8;
        phi_f2 *= phi_f2;
        if (phi_f2 < 0.2) {
            phi_f2 = 0.2f;
        }
        phi_f0 = ABS(gCurrentActorPointer->y_rotation - extra_player_info_pointer->unkA);
        if (phi_f0 > 2048.0f) {
            phi_f0 = 4096.0f - phi_f0;
        }
        phi_f0 = MIN(400, phi_f0);
        phi_f0 *= extra_player_info_pointer->unk48 / 400.0;
        func_global_asm_806DF494(&gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkA, phi_f0 * phi_f2);
    }
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_806E0D40)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_E4090/func_global_asm_806E0D40.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_806E0D40(void) {
    Struct807FD610 *temp_a1_114;
    f32 var_f0_47;
    s16 temp_v1_37;
    s16 var_v1_92;
    s32 temp_a0_42;

    func_global_asm_806E007C();
    if (extra_player_info_pointer->unk4 != 0.0f) {
        temp_v1_37 = gCurrentActorPointer->y_rotation;
        temp_a0_42 = temp_v1_37 - extra_player_info_pointer->unkA;
        if (temp_a0_42 > 0) {
            var_f0_47 = (f32) temp_a0_42;
        } else {
            var_f0_47 = (f32) -temp_a0_42;
        }
        if (var_f0_47 > 2048.0f) {
            var_f0_47 = 4096.0f - var_f0_47;
        }
        if (var_f0_47 > 400.0f) {

        }
        gCurrentActorPointer->y_rotation = (s16) (s32) ((f32) temp_v1_37 - (f32) ((s32) (D_global_asm_807FD610[cc_player_index].unk2E * extra_player_info_pointer->unk48) / 400));
        var_v1_92 = gCurrentActorPointer->y_rotation;
        if (var_v1_92 >= 0x1000) {
            gCurrentActorPointer->y_rotation = var_v1_92 - 0x1000;
            var_v1_92 = gCurrentActorPointer->y_rotation;
        }
        if (var_v1_92 < 0) {
            gCurrentActorPointer->y_rotation = var_v1_92 + 0x1000;
        }
    }
    temp_a1_114 = &D_global_asm_807FD610[cc_player_index];
    if (!(temp_a1_114->unk2A & 0x2000)) {
        extra_player_info_pointer->unk1A0 = (u16) (u32) (((f64) (temp_a1_114->unk2F * 0xCC) * 0.6) + 63000.0);
    }
}
#endif

/*
// TODO: Something missing...
void func_global_asm_806E0D40(void) {
    f32 var_f0;

    func_global_asm_806E007C();
    if (extra_player_info_pointer->unk4 != 0.0f) {
        var_f0 = ABS( gCurrentActorPointer->y_rotation - extra_player_info_pointer->unkA);
        if (var_f0 > 2048.0f) {
            var_f0 = 4096.0f - var_f0;
        }
        if (var_f0 > 400.0f) {

        }
        gCurrentActorPointer->y_rotation -= ((D_global_asm_807FD610[cc_player_index].unk2E * extra_player_info_pointer->unk48) / 400);
        if (gCurrentActorPointer->y_rotation >= 0x1000) {
            gCurrentActorPointer->y_rotation -= 0x1000;
        }
        if (gCurrentActorPointer->y_rotation < 0) {
            gCurrentActorPointer->y_rotation += 0x1000;
        }
    }
    if (!(D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG)) {
        extra_player_info_pointer->unk1A0 = ((D_global_asm_807FD610[cc_player_index].unk2F * 0xCC) * 0.599999999999999978) + 63000.0;
    }
}
*/

// TODO: Good progress
#if 1 // NMDRAFT func_global_asm_806E0FAC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_E4090/func_global_asm_806E0FAC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_807FD618;

void func_global_asm_806E0FAC(void) {
    f32 sp1C;
    Actor *temp_a3_135;
    PlayerAdditionalActorData *var_v1_20;
    f32 temp_f0_111;
    f32 temp_f2_44;
    f32 var_f0_63;
    f32 var_f2_117;
    f32 var_f2_47;
    s16 temp_a1_55;
    u16 temp_a1_148;
    u16 temp_a1_178;
    u16 temp_a1_218;
    u16 temp_a1_238;
    u8 temp_v0_138;
    u8 temp_v0_208;

    func_global_asm_806E007C();
    var_v1_20 = extra_player_info_pointer;
    if ((var_v1_20->unk4 != 0.0f) && (gCurrentActorPointer->unkB8 == 0.0f)) {
        temp_f2_44 = *(&D_global_asm_807FD618 + (cc_player_index * 0x34));
        var_f2_47 = temp_f2_44 * temp_f2_44;
        if ((f64) var_f2_47 < 0.2) {
            var_f2_47 = 0.2f;
        }
        temp_a1_55 = var_v1_20->unkA;
        var_f0_63 = (f32) (gCurrentActorPointer->y_rotation - temp_a1_55);
        if (var_f0_63 >= 2048.0f) {
            var_f0_63 -= 4096.0f;
        }
        if (var_f0_63 <= -2048.0f) {
            var_f0_63 += 4096.0f;
        }
        if (var_f0_63 > 400.0f) {
            var_f0_63 = 400.0f;
        }
        if (var_f0_63 < -400.0f) {
            var_f0_63 = -400.0f;
        }
        temp_f0_111 = (f32) ((f64) var_f0_63 * ((f64) var_v1_20->unk48 / 400.0)) * var_f2_47;
        if (temp_f0_111 > 0.0f) {
            var_f2_117 = temp_f0_111;
        } else {
            var_f2_117 = -temp_f0_111;
        }
        sp1C = temp_f0_111;
        func_global_asm_806DF494(&gCurrentActorPointer->y_rotation, temp_a1_55, (s16) (s32) var_f2_117);
        if (temp_f0_111 != 0.0f) {
            temp_a3_135 = gCurrentActorPointer;
            temp_v0_138 = temp_a3_135->control_state;
            if (temp_v0_138 != 0x3C) {
                if (temp_v0_138 == 0x62) {
                    temp_a1_148 = M2C_FIELD((D_global_asm_807FBB54 + (temp_a3_135->unk58 * 2)), u16 *, 0x478);
                    if (temp_a1_148 != temp_a3_135->animation_state->unk64) {
                        sp1C = temp_f0_111;
                        playActorAnimation(temp_a3_135, (s32) temp_a1_148);
                    }
                    func_global_asm_80614D00(temp_a3_135, (f32) ((f64) temp_f0_111 / 80.0), 0.0f);
                }
            } else {
                temp_a1_178 = M2C_FIELD((D_global_asm_807FBB54 + (temp_a3_135->unk58 * 2)), u16 *, 0xA4);
                if (temp_a1_178 != temp_a3_135->animation_state->unk64) {
                    sp1C = temp_f0_111;
                    playActorAnimation(temp_a3_135, (s32) temp_a1_178);
                }
                func_global_asm_80614D00(temp_a3_135, (f32) ((f64) temp_f0_111 / 80.0), 0.0f);
            }
        }
        goto block_32;
    }
    temp_v0_208 = gCurrentActorPointer->control_state;
    if (temp_v0_208 != 0x3C) {
        if (temp_v0_208 == 0x62) {
            temp_a1_218 = M2C_FIELD((D_global_asm_807FBB54 + (gCurrentActorPointer->unk58 * 2)), u16 *, 0x486);
            if (temp_a1_218 != gCurrentActorPointer->animation_state->unk64) {
                playActorAnimation(gCurrentActorPointer, (s32) temp_a1_218);
                goto block_32;
            }
        }
    } else if (gCurrentActorPointer->control_state_progress == 1) {
        temp_a1_238 = M2C_FIELD((D_global_asm_807FBB54 + (gCurrentActorPointer->unk58 * 2)), u16 *, 0x96);
        if (temp_a1_238 != gCurrentActorPointer->animation_state->unk64) {
            playActorAnimation(gCurrentActorPointer, (s32) temp_a1_238);
block_32:
            var_v1_20 = extra_player_info_pointer;
        }
    }
    var_v1_20->unk4 = 0.0f;
}
#endif

typedef struct {
    u8 unk0[0x96 - 0x0];
    u16 unk96[1]; // TODO: How many elements?
    u8 unk98[0xA4 - 0x98];
    u16 unkA4[1]; // TODO: How many elements?
    u8 unkA6[0x478 - 0xA6];
    u16 unk478[1]; // TODO: How many elements?
    u16 unk47A;
    s32 unk47C;
    s32 unk480;
    s16 unk484;
    u16 unk486[1]; // TODO: How many elements?
} Struct807FBB54;

extern Struct807FBB54 D_global_asm_807FBB54;

/*
void func_global_asm_806E0FAC(void) {
    f32 sp1C;
    f32 temp_f0;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f2;
    f32 var_f2_2;
    s16 temp_a1;
    u16 temp_a1_2;
    u16 temp_a1_3;
    u16 temp_a1_4;
    u16 temp_a1_5;

    func_global_asm_806E007C();
    if (extra_player_info_pointer->unk4 != 0.0f) {
        if (gCurrentActorPointer->unkB8 == 0.0f) {
            temp_f2 = D_global_asm_807FD610[cc_player_index].unk8;
            var_f2 = temp_f2 * temp_f2;
            if (var_f2 < 0.2) {
                var_f2 = 0.2f;
            }
            var_f0 = gCurrentActorPointer->y_rotation - extra_player_info_pointer->unkA;
            if (var_f0 >= 2048.0f) {
                var_f0 -= 4096.0f;
            }
            if (var_f0 <= -2048.0f) {
                var_f0 += 4096.0f;
            }
            if (var_f0 > 400.0f) {
                var_f0 = 400.0f;
            }
            if (var_f0 < -400.0f) {
                var_f0 = -400.0f;
            }
            temp_f0 = (var_f0 * (extra_player_info_pointer->unk48 / 400.0)) * var_f2;
            func_global_asm_806DF494(&gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkA, ABS(temp_f0));
            if (temp_f0 != 0.0f) {
                if (gCurrentActorPointer->control_state != 0x3C) {
                    if (gCurrentActorPointer->control_state == 0x62) {
                        temp_a1_2 = D_global_asm_807FBB54.unk478[gCurrentActorPointer->unk58];
                        if (temp_a1_2 != gCurrentActorPointer->animation_state->unk64) {
                            playActorAnimation(gCurrentActorPointer, temp_a1_2);
                        }
                        func_global_asm_80614D00(gCurrentActorPointer, temp_f0 / 80.0, 0.0f);
                    }
                } else {
                    temp_a1_3 = D_global_asm_807FBB54.unkA4[gCurrentActorPointer->unk58];
                    if (temp_a1_3 != gCurrentActorPointer->animation_state->unk64) {
                        playActorAnimation(gCurrentActorPointer, temp_a1_3);
                    }
                    func_global_asm_80614D00(gCurrentActorPointer, temp_f0 / 80.0, 0.0f);
                }
            }
            // goto block_32;
        }
        // goto block_25;
    }
block_25:
    if (gCurrentActorPointer->control_state != 0x3C) {
        if (gCurrentActorPointer->control_state == 0x62) {
            temp_a1_4 = D_global_asm_807FBB54.unk486[gCurrentActorPointer->unk58];
            if (temp_a1_4 != gCurrentActorPointer->animation_state->unk64) {
                playActorAnimation(gCurrentActorPointer, temp_a1_4);
            }
        }
    } else if (gCurrentActorPointer->control_state_progress == 1) {
        temp_a1_5 = D_global_asm_807FBB54.unk96[gCurrentActorPointer->unk58];
        if (temp_a1_5 != gCurrentActorPointer->animation_state->unk64) {
            playActorAnimation(gCurrentActorPointer, temp_a1_5);
        }
    }
    extra_player_info_pointer->unk4 = 0.0f;
}
*/

void func_global_asm_806E1334(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2F < 0) {
        extra_player_info_pointer->unk4 = func_global_asm_806E0454(D_global_asm_80753BDC[D_global_asm_807FD584], D_global_asm_80753BF8[D_global_asm_807FD584]);
    } else {
        extra_player_info_pointer->unk4 = func_global_asm_806E0454(D_global_asm_80753BA4[D_global_asm_807FD584], D_global_asm_80753BC0[D_global_asm_807FD584]);
    }
    if (extra_player_info_pointer->unk4 != 0.0f) {
        extra_player_info_pointer->unk8 = extra_player_info_pointer->unk4 > 0.0f ? 1 : -1;
    } else {
        extra_player_info_pointer->unk8 = 0;
    }
    func_global_asm_8072FE60(D_global_asm_807FD610[cc_player_index].unk2F / 80.0);
    gCurrentActorPointer->y_rotation += D_global_asm_807FD610[cc_player_index].unk2E;
    gCurrentActorPointer->y_rotation &= 0xFFF;
    func_global_asm_806E1630();
}

void func_global_asm_806E14DC(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2F < 0) {
        extra_player_info_pointer->unk4 = func_global_asm_806E0454(D_global_asm_80753BDC[D_global_asm_807FD584], D_global_asm_80753BF8[D_global_asm_807FD584]);
    } else {
        extra_player_info_pointer->unk4 = func_global_asm_806E0454(D_global_asm_80753BA4[D_global_asm_807FD584], D_global_asm_80753BC0[D_global_asm_807FD584]);
    }
    if (extra_player_info_pointer->unk4 != 0.0f) {
        extra_player_info_pointer->unk8 = extra_player_info_pointer->unk4 > 0.0f ? 1 : -1;
    } else {
        extra_player_info_pointer->unk8 = 0;
    }
    func_global_asm_8072FE60(D_global_asm_807FD610[cc_player_index].unk2F / 80.0);
}

void func_global_asm_806E1630(void) {
    s16 phi_a1 = FALSE;
    if (extra_player_info_pointer->unk19C < extra_player_info_pointer->unk19E) {
        if ((gCurrentActorPointer->y_rotation < extra_player_info_pointer->unk19C) || (extra_player_info_pointer->unk19E < gCurrentActorPointer->y_rotation)) {
            phi_a1 = TRUE;
        }
    } else {
        if ((extra_player_info_pointer->unk19E < gCurrentActorPointer->y_rotation) && (gCurrentActorPointer->y_rotation < extra_player_info_pointer->unk19C)) {
            phi_a1 = TRUE;
        }
    }
    if (phi_a1) {
        if (func_global_asm_806CC14C(gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk19C) < func_global_asm_806CC14C(gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk19E)) {
            gCurrentActorPointer->y_rotation = extra_player_info_pointer->unk19C;
        } else {
            gCurrentActorPointer->y_rotation = extra_player_info_pointer->unk19E;
        }
    }
}

void func_global_asm_806E1728(void) {
    f32 temp_f0 = func_global_asm_806E03C8(D_global_asm_80753DC8[D_global_asm_807FD584], D_global_asm_80753DE4[D_global_asm_807FD584]);
    if (D_global_asm_807FD610[cc_player_index].unk2E < 0) {
        extra_player_info_pointer->unk4 = -temp_f0;
        extra_player_info_pointer->unk8 = -1;
    } else {
        extra_player_info_pointer->unk4 = temp_f0;
        if (temp_f0 != 0.0f) {
            extra_player_info_pointer->unk8 = 1;
        } else {
            extra_player_info_pointer->unk8 = 0;
        }
    }
}

void func_global_asm_806E17F4(void) {
    func_global_asm_806E007C();
    func_global_asm_806DF494(&gCurrentActorPointer->unkEE, extra_player_info_pointer->unkA, extra_player_info_pointer->unk48);
    func_global_asm_806DF494(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, extra_player_info_pointer->unk48);
    func_global_asm_806DFFDC(gCurrentActorPointer->y_rotation);
}

void func_global_asm_806E1864(void) {

}

void func_global_asm_806E186C(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    gCurrentActorPointer->z_rotation = 0;
    gCurrentActorPointer->x_rotation = 0;
    if (((D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU) && (extra_player_info_pointer->unkC8 == -1)) {
        if (gCurrentActorPointer->unkE0 != 0.0f) {
            gCurrentActorPointer->unkEE = gCurrentActorPointer->unkDC;
            gCurrentActorPointer->unkB8 = 200.0f;
            extra_player_info_pointer->unk3E = 0x1E;
            extra_player_info_pointer->unk40 = gCurrentActorPointer->unkDC;
            extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584] * 0.5;
        } else {
            extra_player_info_pointer->unk3C = 0;
            extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584];
        }
        extra_player_info_pointer->unk38 = D_global_asm_807531FC[D_global_asm_807FD584];
        extra_player_info_pointer->unk30 = D_global_asm_80753250[D_global_asm_807FD584];
        gCurrentActorPointer->control_state = 0x17;
        gCurrentActorPointer->control_state_progress = 0;
        extra_player_info_pointer->unk50 = 0;
        playAnimation(gCurrentActorPointer, 0x10);
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
    }
}

void func_global_asm_806E1A50(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    // TODO: Get rid of this typecast if possible
    if ((u32) (D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU) {
        if (((gCurrentActorPointer->unk6A & 1) == 0) ||
             (gCurrentActorPointer->unkE0 == 0.0f)) {
            extra_player_info_pointer->unk38 = D_global_asm_807531FC[D_global_asm_807FD584];
            extra_player_info_pointer->unk30 = D_global_asm_80753250[D_global_asm_807FD584];
            gCurrentActorPointer->control_state = 0x17;
            gCurrentActorPointer->control_state_progress = 0;
            extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584];
            extra_player_info_pointer->unk50 = 0;
            playActorAnimation(gCurrentActorPointer, 0xB0);
            extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
        }
    }
}

void func_global_asm_806E1BA4(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    if (((D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU) && (!(gCurrentActorPointer->unk6A & 1) || (gCurrentActorPointer->unkE0 == 0.0f))) {
        if (0) {}
        extra_player_info_pointer->unk38 = D_global_asm_807531FC[D_global_asm_807FD584];
        gCurrentActorPointer->unkB8 = MIN(gCurrentActorPointer->unkB8, extra_player_info_pointer->unk38);
        extra_player_info_pointer->unk30 = D_global_asm_80753250[D_global_asm_807FD584];
        extra_player_info_pointer->unk2C = 20.0f;
        gCurrentActorPointer->control_state = 0x17;
        gCurrentActorPointer->control_state_progress = 0;
        extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584];
        extra_player_info_pointer->unk50 = 0;
        playAnimation(gCurrentActorPointer, 0x10);
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
    }
}

void func_global_asm_806E1D38(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    if (((D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU) && (!(gCurrentActorPointer->unk6A & 1) || (gCurrentActorPointer->unkE0 == 0.0f))) {
        gCurrentActorPointer->control_state = 0x17;
        gCurrentActorPointer->control_state_progress = 0;
        extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584];
        extra_player_info_pointer->unk50 = 0;
        playActorAnimation(gCurrentActorPointer, 0xAF);
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
    }
}

void func_global_asm_806E1E54(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    if ((D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU) {
        if (gCurrentActorPointer->y_acceleration == -260.0f) {
            gCurrentActorPointer->y_acceleration = -31.0f;
        } else {
            setYAccelerationFrom80753578();
        }
        gCurrentActorPointer->control_state = 0x14;
        gCurrentActorPointer->control_state_progress = 0;
        extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584];
        extra_player_info_pointer->unk50 = 0;
        playAnimation(gCurrentActorPointer, 0x67);
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
    }
}

void func_global_asm_806E1F8C(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    if (((D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU) && (extra_player_info_pointer->unk8D == 0)) {
        gCurrentActorPointer->control_state = 0x41;
        gCurrentActorPointer->control_state_progress = 0;
        extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584];
        extra_player_info_pointer->unk50 = 0;
        playActorAnimation(gCurrentActorPointer, 0x156);
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
    }
}

void func_global_asm_806E208C(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) && D_global_asm_807FC950[cc_player_index].character_progress[3].moves >= 2 && current_map != MAP_AZTEC_BEETLE_RACE) {
        setAction(9, NULL, cc_player_index);
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
    }
}

void func_global_asm_806E2140(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON)) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    if (D_global_asm_80767CC0 - extra_player_info_pointer->unk58 < 0xFU && (!(gCurrentActorPointer->unk6A & 1) || gCurrentActorPointer->unkE0 == 0.0f)) {
        gCurrentActorPointer->control_state = 0x61;
        gCurrentActorPointer->control_state_progress = 0;
        extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584];
        extra_player_info_pointer->unk50 = 0;
        playAnimation(gCurrentActorPointer, 0x50);
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
    }
}

u8 func_global_asm_806E2B20(Actor*);          /* extern */
extern f32 D_global_asm_80753E2C[];
extern s16 D_global_asm_80753E64[];

void func_global_asm_806E225C(u8 arg0, u8 arg1) {
    s16 sp6E;
    f32 sp68;
    u16 var_v0;
    u8 var_v1;
    f32 temp_f0;
    f32 temp_f2;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    s32 temp_t1;
    s32 sp48;
    s16 var_a1;
    f32 temp_f0_2;

    if ((D_global_asm_807FD610[cc_player_index].unk2C & 0x4000) || (arg1)) {
        temp_t1 = D_global_asm_807FD568->weapon;
        if ((temp_t1 & 2) && (func_global_asm_806F8AD4(3, cc_player_index))) {
            sp48 = 3;
        } else {
            temp_t1 &= ~2;
            sp48 = 2;
        }
        if (!arg0) {
            temp_t1 &= ~4;
        }
        func_global_asm_806F8BC4(sp48, 0, 0);
        if (func_global_asm_806F8AD4(sp48, cc_player_index)) {
            if (func_global_asm_8067ACDC(gCurrentActorPointer, 4, func_global_asm_806951B0) < D_global_asm_80753E64[D_global_asm_807FD584]) {
                changeCollectableCount(sp48, cc_player_index, -1);
                if (!arg0) {
                    if (extra_player_info_pointer->unk8F + 1 > 0x14) {
                        extra_player_info_pointer->unk8F = 0x14;
                    } else {
                        extra_player_info_pointer->unk8F += 1;
                    }
                }
                func_global_asm_8060E7EC(extra_player_info_pointer->unk1A4, 0xFF, 3);
                switch (gCurrentActorPointer->unk58) {
                    case ACTOR_KRUSHA:
                        sp6E = 0xAB;
                        sp68 = 0.5f;
                        extra_player_info_pointer->unk8E = 0x1A;
                        var_v0 = 0x2A5;
                        var_v1 = 5;
                        if (!arg0) {
                            func_global_asm_8061F0B0(extra_player_info_pointer->unk104, 7, 7);
                            var_v0 = 0x2A5;
                            var_v1 = 5;
                        }
                        break;
                    case ACTOR_CHUNKY:
                        sp6E = 0x26;
                        sp68 = 0.5f;
                        extra_player_info_pointer->unk8E = 0x1A;
                        var_v0 = 0x2A5;
                        var_v1 = 5;
                        if (!arg0) {
                            func_global_asm_8061F0B0(extra_player_info_pointer->unk104, 7, 7);
                            var_v0 = 0x2A5;
                            var_v1 = 5;
                        }
                        break;
                    case ACTOR_LANKY:
                        var_v0 = 0x77;
                        var_v1 = 2;
                        sp6E = 0x2A;
                        sp68 = 0.5f;
                        break;
                    case ACTOR_TINY:
                        sp6E = 0x2B;
                        sp68 = 0.36f;
                        var_v0 = 0xEF;
                        var_v1 = 0;
                        extra_player_info_pointer->unk8E = 4;
                        break;
                    case ACTOR_DK:
                        sp6E = 0x30;
                        sp68 = 0.3f;
                        var_v0 = 0x7B;
                        var_v1 = 5;
                        extra_player_info_pointer->unk8E = 0x1A;
                        break;
                    default:
                        sp6E = 0x24;
                        sp68 = 0.3f;
                        var_v0 = 0x7A;
                        var_v1 = 5;
                        extra_player_info_pointer->unk8E = 0x1A;
                        break;
                }
                if (arg0) {
                    playSound(var_v0, 0x7FFF, 63.0f, 1.0f, var_v1, 0);
                } else {
                    playSoundAtActorPosition(gCurrentActorPointer, var_v0, 0xFF, 0x7F, var_v1);
                }
                if (temp_t1 & 2) {
                    if (arg0) {
                        playSound(0x1EE, 0x7FFF, 63.0f, 1.0f, 0x1E, 0);
                    } else {
                        playSoundAtActorPosition(gCurrentActorPointer, 0x1EE, 0xFF, 0x7F, 0xA);
                    }
                }
                extra_player_info_pointer->unk91 = extra_player_info_pointer->unk90;
                if (arg0) {
                    var_a1 = func_global_asm_80665DE0(character_change_array[cc_player_index].look_at_at_x, character_change_array[cc_player_index].look_at_at_z, character_change_array[cc_player_index].look_at_eye[0], character_change_array[cc_player_index].look_at_eye[2]);
                } else {
                    var_a1 = gCurrentActorPointer->y_rotation;
                }
                if (gCurrentActorPointer->unk58 == ACTOR_LANKY) {
                    if ((!arg0 && (func_global_asm_806E2B20(gCurrentActorPointer))) || (func_global_asm_80672630(gCurrentActorPointer, var_a1, 0) == 0)) {
                        func_global_asm_806907E0();
                    }
                } else if (func_global_asm_80672630(gCurrentActorPointer, var_a1, 0) == 0) {
                    func_global_asm_806907E0();
                }
                if (arg0) {
                    temp_f0_2 = character_change_array[cc_player_index].look_at_eye[2];
                    func_global_asm_806907F0(character_change_array[cc_player_index].look_at_eye[0], character_change_array[cc_player_index].look_at_eye[1], temp_f0_2);
                    temp_f0 = character_change_array[cc_player_index].look_at_at_z - character_change_array[cc_player_index].look_at_eye[2];
                    temp_f2 = character_change_array[cc_player_index].look_at_at_x - character_change_array[cc_player_index].look_at_eye[0];
                    sp58 = func_global_asm_80611BB4(character_change_array[cc_player_index].look_at_at_y - character_change_array[cc_player_index].look_at_eye[1], sqrtf((temp_f0 * temp_f0) + (temp_f2 * temp_f2)));
                    sp50 = D_global_asm_80753E2C[D_global_asm_807FD584] * func_global_asm_80612D1C(sp58);
                    sp54 = D_global_asm_80753E2C[D_global_asm_807FD584] * func_global_asm_80612D10(sp58);
                    func_global_asm_8069084C(sp6E, temp_t1, sp68, func_global_asm_80665DE0(character_change_array[cc_player_index].look_at_at_x, character_change_array[cc_player_index].look_at_at_z, character_change_array[cc_player_index].look_at_eye[0], character_change_array[cc_player_index].look_at_eye[2]), sp54, sp50, gCurrentPlayer);
                } else {
                    if ((gCurrentActorPointer->unk58 == ACTOR_DK) || (gCurrentActorPointer->unk58 == ACTOR_DIDDY) || (gCurrentActorPointer->unk58 == ACTOR_CHUNKY) || (gCurrentActorPointer->unk58 == ACTOR_KRUSHA)) {
                        func_global_asm_807149B8(1);
                        func_global_asm_80714950(0x50);
                        func_global_asm_8071498C(func_global_asm_8071A8B0);
                        func_global_asm_80714C08(&D_global_asm_807200D4, 0.5f, gCurrentPlayer, extra_player_info_pointer->unk90 + 9, 2);
                        if (((gCurrentActorPointer->unk58 == ACTOR_CHUNKY)) || (gCurrentActorPointer->unk58 == ACTOR_KRUSHA)) {
                            func_global_asm_807149B8(1);
                            func_global_asm_80714950(0x50);
                            func_global_asm_8071498C(func_global_asm_8071A8B0);
                            func_global_asm_80714C08(&D_global_asm_8071FBC8, 0.5f, gCurrentPlayer, 9, 2);
                        }
                    }
                    func_global_asm_80690814(gCurrentPlayer, extra_player_info_pointer->unk90 + 9);
                    func_global_asm_8069084C(sp6E, temp_t1, sp68, gCurrentPlayer->y_rotation, D_global_asm_80753E2C[D_global_asm_807FD584], 0.0f, gCurrentPlayer);
                }
                if ((func_global_asm_80714608(0)) && (func_global_asm_806F8AD4(sp48, cc_player_index) == 0)) {
                    func_global_asm_806F0C18(gCurrentActorPointer);
                    func_global_asm_806CFF9C(gCurrentActorPointer);
                }
                func_global_asm_806E2C74(gCurrentActorPointer);
            }
        } else {
            switch (gCurrentActorPointer->unk58) {
                case ACTOR_CHUNKY:
                case ACTOR_KRUSHA:
                    var_v0 = 0x190;
                    var_v1 = 5;
                    break;
                case ACTOR_LANKY:
                    var_v0 = 0x77;
                    var_v1 = 2;
                    break;
                case ACTOR_TINY:
                    var_v0 = 0x7C;
                    var_v1 = 0;
                    break;
                case ACTOR_DK:
                    var_v0 = 0xB0;
                    var_v1 = 0xA;
                    extra_player_info_pointer->unk8E = 0x1A;
                    break;
                default:
                    var_v0 = 0x83;
                    var_v1 = 5;
                    break;
            }
            if (arg0) {
                playSound(var_v0, 0x7FFF, 63.0f, 1.0f, var_v1, 0);
                return;
            }
            playSoundAtActorPosition(gCurrentActorPointer, var_v0, 0xFF, 0x7F, var_v1);
        }
    }
}

u8 func_global_asm_806E2B20(Actor *arg0) {
    f32 x;
    f32 y;
    f32 z;
    f32 phi_f20;
    f32 bone10X;
    f32 bone4X;
    f32 bone10Y;
    f32 bone4Y;
    f32 bone10Z;
    f32 bone4Z;
    s16 sp66;
    s16 sp64;
    u8 phi_v1;

    phi_v1 = 0;
    phi_f20 = 0;
    getBonePosition(arg0, 4, &bone4X, &bone4Y, &bone4Z);
    getBonePosition(arg0, 10, &bone10X, &bone10Y, &bone10Z);
    while ((phi_f20 <= 1.0) && (!phi_v1)) {
        z = bone4Z;
        x = bone4X + ((bone10X - bone4X) * phi_f20);
        y = bone4Y + (phi_f20 * (bone10Y - bone4Y));

        // fake match
        if (0) {
        }

        z = z + ((bone10Z - bone4Z) * phi_f20);
        phi_v1 = func_global_asm_80671E00(x, y, z, 10.0f, &sp66, &sp64, 0, 0);
        phi_f20 += 0.2;
    }

    return phi_v1;
}

void func_global_asm_806E2C74(Actor *arg0) {
    PlayerAdditionalActorData *PaaD;

    PaaD = arg0->PaaD;
    switch (arg0->unk58) {
        case ACTOR_DK:
        case ACTOR_LANKY:
        case ACTOR_TINY:
        case ACTOR_CHUNKY:
        case ACTOR_KRUSHA:
            PaaD->unk90 = 1;
            return;
        default:
            PaaD->unk90 = 1 - PaaD->unk90;
            return;
    }
}

u8 playerCanThrowOrange(void) {
    return !func_global_asm_80714608(0)
        && !(D_global_asm_807FBB64 & 0x200)
        && func_global_asm_806F8AD4(4, cc_player_index)
        && current_character_index[cc_player_index] < 6
        && func_global_asm_8067ACDC(gCurrentActorPointer, 4, 0) < D_global_asm_80753E64[D_global_asm_807FD584]
        && (isFlagSet(PERMFLAG_ITEM_MOVE_ORANGETHROWING, FLAG_TYPE_PERMANENT) // Is orange barrel completed?
            || (D_global_asm_807FBB64 & 0x10000000)
            || (cc_number_of_players > 1)
            || gameIsInDKTVMode()
            || gameIsInMysteryMenuMinigameMode());
}

void func_global_asm_806E2DE8(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & R_CBUTTONS) && playerCanThrowOrange()) {
        playAnimation(gCurrentActorPointer, 0x47);
        gCurrentActorPointer->control_state = 0x2C; // Throwing orange
        gCurrentActorPointer->control_state_progress = 0;
    }
}

void func_global_asm_806E2E6C(void) {
    if (D_global_asm_807FD568->weapon & 1) {
        func_global_asm_806E225C(0, 0);
    }
}

void func_global_asm_806E2EA8(void) {
    func_global_asm_806E225C(1, 0);
}

void func_global_asm_806E2ECC(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & (A_BUTTON | B_BUTTON)) == B_BUTTON) {
        playAnimation(gCurrentActorPointer, 0x54);
    } else {
        func_global_asm_806E225C(0, 0);
    }
}

void func_global_asm_806E2F3C(void) {
    s32 phi_v1 = 1;
    if (cc_number_of_players >= 2) {
        phi_v1 = !func_global_asm_806E56EC();
    }
    if (phi_v1 != 0) {
        if ((gCurrentActorPointer->control_state != 0x62) && (gCurrentActorPointer->unk6A & 1)) {
            extra_player_info_pointer->unk48 = D_global_asm_80753354[D_global_asm_807FD584];
            gCurrentActorPointer->control_state = 0x62;
            gCurrentActorPointer->control_state_progress = 0;
            playAnimation(gCurrentActorPointer, 0x52);
        }
    }
}

void func_global_asm_806E2FE8(void) {
    if (!(D_global_asm_807FD610[cc_player_index].unk2C & Z_TRIG)) {
        func_global_asm_806CFF9C(gCurrentActorPointer);
    }
}

extern f32 D_global_asm_8075371C[];
extern f32 D_global_asm_8075378C[];

void func_global_asm_806E3040(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    if (((D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU)) {
        if (current_character_index[cc_player_index] != 6) {
            if (!(gCurrentActorPointer->unk6A & 1) || (gCurrentActorPointer->unkE0 == 0.0f)) {
                if (extra_player_info_pointer->unk20 > 70.0f) {
                    gCurrentActorPointer->control_state = 0x1D;
                    gCurrentActorPointer->control_state_progress = 0;
                    extra_player_info_pointer->unk54 = D_global_asm_8075378C[D_global_asm_807FD584];
                    extra_player_info_pointer->unk50 = 0;
                    playAnimation(gCurrentActorPointer, 0x1A);
                    extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
                } else {
                    // Regalloc fix
                    if ((!gCurrentActorPointer) && (!gCurrentActorPointer))
                    {
                    }

                    gCurrentActorPointer->control_state = 0x3E;
                    gCurrentActorPointer->control_state_progress = 0;
                    extra_player_info_pointer->unk54 = D_global_asm_8075371C[D_global_asm_807FD584];
                    extra_player_info_pointer->unk50 = 0;
                    playAnimation(gCurrentActorPointer, 0xE);
                    extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
                }
            }
        }
    }
}

void func_global_asm_806E31FC(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    if ((D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU) {
        if ((gCurrentActorPointer->control_state == 0x17) && (((gCurrentActorPointer->unk6A & 1) == 0) || (gCurrentActorPointer->unkE0 == 0.0f))) {
            gCurrentActorPointer->control_state = 0x17;
            gCurrentActorPointer->control_state_progress = 0;
            extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584];
            extra_player_info_pointer->unk50 = 0;
            playAnimation(gCurrentActorPointer, 0x10);
        }
    }
}

void func_global_asm_806E330C(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    if ((D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU) {
        if ((gCurrentActorPointer->control_state == 0x61) && (((gCurrentActorPointer->unk6A & 1) == 0) || (gCurrentActorPointer->unkE0 == 0.0f))) {
            gCurrentActorPointer->control_state = 0x61;
            gCurrentActorPointer->control_state_progress = 0;
            extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584];
            extra_player_info_pointer->unk50 = 0;
            playAnimation(gCurrentActorPointer, 0x50);
        }
    }
}

void func_global_asm_806E341C(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767A40.unk280;
    }
    if ((D_global_asm_80767A40.unk280 - extra_player_info_pointer->unk58) < 0xFU) {
        gCurrentActorPointer->control_state = 0x58;
        gCurrentActorPointer->control_state_progress = 0;
        extra_player_info_pointer->unk50 = 0;
        extra_player_info_pointer->unk3E = 0;
        extra_player_info_pointer->unk58 = D_global_asm_80767A40.unk280 - 0x1E;
    }
}

void func_global_asm_806E34D8(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & R_TRIG) {
        gCurrentActorPointer->unkEE = (gCurrentActorPointer->unkEE + 0x800) & 0xFFF;
    }
}

void func_global_asm_806E352C(void) {
    gCurrentActorPointer->unk6A &= ~0x40;
    extra_player_info_pointer->unk100 = D_global_asm_80753C94[D_global_asm_807FD584];
    gCurrentActorPointer->control_state = 0x17;
    gCurrentActorPointer->control_state_progress = 0;
    gCurrentActorPointer->unkB8 = 0.0f;
    extra_player_info_pointer->unk54 = D_global_asm_80753D08[D_global_asm_807FD584];
    extra_player_info_pointer->unk50 = 0;
    playAnimation(gCurrentActorPointer, 0x10);
}

void func_global_asm_806E35D8(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    // TODO: Get rid of this typecast if possible
    if ((u32) (D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU) {
        gCurrentActorPointer->control_state = 0x5A;
        gCurrentActorPointer->control_state_progress = 0;
        extra_player_info_pointer->unk3E = 0;
        extra_player_info_pointer->unk50 = 0;
        playAnimation(gCurrentActorPointer, 0x74);
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
    }
}

// Jumptable, close
#if 1 // NMDRAFT func_global_asm_806E36B4
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_E4090/func_global_asm_806E36B4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_806E36B4(void) {
    enum actors_e temp_v0_85;

    if (*(D_global_asm_807FD63C + (cc_player_index * 0x34)) & 0x8000) {
        extra_player_info_pointer->unk58 = (s32) D_global_asm_80767CC0;
    }
    if ((u32) (D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU) {
        gCurrentActorPointer->control_state = 0x4C;
        gCurrentActorPointer->control_state_progress = 0;
        extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584];
        extra_player_info_pointer->unk50 = 0;
        temp_v0_85 = extra_player_info_pointer->unk1AC->unk58;
        switch ((u32) temp_v0_85) {                 /* irregular */
        case 0x3D:
        case 0x3F:
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x55:
        case 0x82:
            playActorAnimation(gCurrentActorPointer, 0x1CB);
            break;
        default:
            playAnimation(gCurrentActorPointer, 0x30);
            break;
        }
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
    }
}
#endif

/*
void func_global_asm_806E36B4(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON)) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    if ((u32) (D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU) {
        gCurrentActorPointer->control_state = 0x4C;
        gCurrentActorPointer->control_state_progress = 0;
        extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584];
        extra_player_info_pointer->unk50 = 0;
        switch ((u32)extra_player_info_pointer->unk1AC->unk58) {
            // TODO: Use Actors enum
            case 0x3D:
            case 0x3F:
            case 0x40:
            case 0x41:
            case 0x42:
            case 0x55:
            case 0x82:
                playActorAnimation(gCurrentActorPointer, 0x1CB);
                break;
            default:
                playAnimation(gCurrentActorPointer, 0x30);
                break;
        }
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
    }
}
*/

void func_global_asm_806E380C(void) {
    func_global_asm_806CFEA4();
}

void func_global_asm_806E382C(void) {
    setYAccelerationFrom80753578();
}

void func_global_asm_806E384C(void) {
    s32 temp_f18;
    f32 temp_f2;
    f32 phi_f0;

    phi_f0 = extra_player_info_pointer->unk1A0 + 0x9E8;
    if (phi_f0 >= 32768) {
        phi_f0 -= 65536;
    }
    phi_f0 /= 16;
    if (gCurrentActorPointer->unk6E[0] == -1) {
        func_global_asm_80604CBC(gCurrentActorPointer, 0x114, 0, 0, 0, 0xFF, 1.0f, 0);
    }
    gCurrentActorPointer->y_acceleration = (-2 * D_global_asm_807536E4[D_global_asm_807FD584] * func_global_asm_80612790(phi_f0)) + D_global_asm_807536E4[D_global_asm_807FD584];
    if (gCurrentActorPointer->y_velocity < 0) {
        gCurrentActorPointer->y_acceleration -= (gCurrentActorPointer->y_velocity / 100.0);
    }
    if (gCurrentActorPointer->unk6A & 1) {
        extra_player_info_pointer->unk30 = D_global_asm_80753250[D_global_asm_807FD584];
    } else {
        temp_f2 = func_global_asm_80612794(phi_f0) * 8.0f;
        if (temp_f2 >= 0) {
            phi_f0 = gCurrentActorPointer->y_rotation;
        } else {
            phi_f0 = gCurrentActorPointer->y_rotation + 0x800;
            if (phi_f0 > 4096) {
                phi_f0 -= 4096;
            }
        }
        extra_player_info_pointer->unk2C = ABS(temp_f2);
        func_global_asm_806CD424(phi_f0, 900, extra_player_info_pointer->unk38);
        extra_player_info_pointer->unk30 = ((gCurrentActorPointer->unkB8 * gCurrentActorPointer->unkB8) / 10000.0f) + 1.0f;
    }
    extra_player_info_pointer->unk1A2 = 1;
}

void func_global_asm_806E3B00(void) {
    if (!(D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG)) {
        if (func_global_asm_806F8AD4(5, cc_player_index) && (extra_player_info_pointer->unk1A3)) {
            func_global_asm_806E384C();
        } else {
            func_global_asm_80605314(gCurrentActorPointer, 0);
            gCurrentActorPointer->y_acceleration = D_global_asm_807536E4[D_global_asm_807FD584];
            extra_player_info_pointer->unk30 = ((gCurrentActorPointer->unkB8 * gCurrentActorPointer->unkB8) / 10000.0f) + 1.0f;
        }
    } else {
        gCurrentActorPointer->y_acceleration = D_global_asm_807536E4[D_global_asm_807FD584];
    }
    func_global_asm_806CD8EC();
}

void func_global_asm_806E3C14(void) {
    func_global_asm_806F142C(gCurrentActorPointer);
}

void func_global_asm_806E3C38(void) {
    f32 temp_f0;

    if (!(D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG)) {
        func_global_asm_80605314(gCurrentActorPointer, 0);
    }
    gCurrentActorPointer->y_acceleration = D_global_asm_807536E4[D_global_asm_807FD584];
    temp_f0 = gCurrentActorPointer->unkB8;
    extra_player_info_pointer->unk30 = ((temp_f0 * temp_f0) / 10000.0f) + 1.0f;
    func_global_asm_806CD8EC();
}

void func_global_asm_806E3CEC(void) {
    extra_player_info_pointer->unk30 = D_global_asm_80753250[D_global_asm_807FD584];
}

void func_global_asm_806E3D14(f32 arg0) {
    f32 phi_f0;

    if (extra_player_info_pointer->unk1A0 < 0x8000) {
        phi_f0 = extra_player_info_pointer->unk1A0 + 0x10000;
    } else {
        phi_f0 = extra_player_info_pointer->unk1A0;
    }
    if (arg0 < phi_f0) {
        phi_f0 -= 3000.0f;
        phi_f0 = MAX(arg0, phi_f0);
    }
    if (phi_f0 < arg0) {
        phi_f0 += 3000.0f;
        phi_f0 = MIN(arg0, phi_f0);
    }
    extra_player_info_pointer->unk1A0 = phi_f0;
}

// rodata regalloc close
// https://decomp.me/scratch/Tovqc
#if 1 // NMDRAFT func_global_asm_806E3E40
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_E4090/func_global_asm_806E3E40.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_806E3E40(void) {
    s32 unksp1E; /* m2c: undeclared stack slot */
    f32 sp34;
    s32 sp1C;
    f32 temp_f14_151;
    f32 temp_f2_86;
    f32 var_f12_110;
    f32 var_f12_122;
    f32 var_f12_162;
    f32 var_f12_174;
    f32 var_f12_195;
    f32 var_f12_212;
    f32 var_f12_96;
    f32 var_f14_62;
    f32 var_f2_147;
    s32 temp_f8_71;
    u8 temp_t5_239;

    if ((func_global_asm_806F8AD4(5U, cc_player_index) != 0) && (extra_player_info_pointer->unk1A3 != 0)) {
        if (*(D_global_asm_807FD63C + (cc_player_index * 0x34)) & 0x2000) {
            D_global_asm_807FD6E0 = 0;
            D_global_asm_807FD6E1 = 0;
        }
        var_f14_62 = (f32) (gCurrentActorPointer->unkEE - gCurrentActorPointer->y_rotation);
        if (var_f14_62 < 0.0f) {
            var_f14_62 += 4096.0f;
        }
        temp_f8_71 = (s32) var_f14_62;
        sp34 = var_f14_62;
        sp1C = (s32) (s16) temp_f8_71;
        temp_f2_86 = func_global_asm_80612794((s16) temp_f8_71) * gCurrentActorPointer->unkB8;
        if (temp_f2_86 > 0.0f) {
            var_f12_96 = temp_f2_86;
        } else {
            var_f12_96 = -temp_f2_86;
        }
        if (var_f12_96 > 10.0f) {
            if (var_f14_62 > 2048.0f) {
                var_f12_110 = 1024.0f;
            } else {
                var_f12_110 = 3072.0f;
            }
            var_f12_122 = var_f12_110 + (f32) gCurrentActorPointer->y_rotation;
            if (var_f12_122 >= 4096.0f) {
                var_f12_122 -= 4096.0f;
            }
            extra_player_info_pointer->unk2C = 8.0f;
            func_global_asm_806CD424((s16) (s32) var_f12_122, 0.0f, extra_player_info_pointer->unk38);
        }
        var_f2_147 = gCurrentActorPointer->y_velocity;
        temp_f14_151 = func_global_asm_80612790(unksp1E) * gCurrentActorPointer->unkB8;
        if (var_f2_147 > 0.0f) {
            var_f2_147 = 0.0f;
        }
        if (temp_f14_151 > 0.0f) {
            var_f12_162 = temp_f14_151;
        } else {
            var_f12_162 = -temp_f14_151;
        }
        if (var_f12_162 > 10.0f) {
            if (var_f2_147 > 0.0f) {
                var_f12_174 = var_f2_147;
            } else {
                var_f12_174 = -var_f2_147;
            }
            sp34 = temp_f14_151;
            var_f12_195 = (f32) ((((f64) (func_global_asm_80611BB4(var_f12_174, temp_f14_151) - 1.5707964f) * 16384.0) / 1.5707963705062866) + 63000.0);
        } else {
            var_f12_195 = 63000.0f;
        }
        sp34 = temp_f14_151;
        func_global_asm_806E3D14(var_f12_195);
        if (temp_f14_151 > 0.0f) {
            var_f12_212 = temp_f14_151;
        } else {
            var_f12_212 = -temp_f14_151;
        }
        if (((var_f12_212 > 10.0f) || (gCurrentActorPointer->y_velocity < 0.0f)) && (D_global_asm_807FD6E1 == 0)) {
            D_global_asm_807FD6E0 = 4;
        }
        if (D_global_asm_807FD6E0 != 0) {
            temp_t5_239 = (D_global_asm_807FD6E0 - 1) & 0xFF;
            D_global_asm_807FD6E0 = temp_t5_239;
            if (temp_t5_239 == 0) {
                D_global_asm_807FD6E1 = 8;
            }
            func_global_asm_806E384C();
        } else {
            func_global_asm_80605314(gCurrentActorPointer, 0U);
        }
        if (D_global_asm_807FD6E1 != 0) {
            D_global_asm_807FD6E1 -= 1;
        }
    }
}
#endif

extern u8 D_global_asm_807FD6E0;
extern u8 D_global_asm_807FD6E1;

/*
void func_global_asm_806E3E40(void) {
    f32 sp34; // sp34
    s32 pad; // sp30
    f32 var_f12;
    f32 var_f2;

    if (!func_global_asm_806F8AD4(5, cc_player_index) || !extra_player_info_pointer->unk1A3) {
        return;
    }

    if (D_global_asm_807FD610[cc_player_index].unk2C & 0x2000) {
        D_global_asm_807FD6E0 = 0;
        D_global_asm_807FD6E1 = 0;
    }
    sp34 = (gCurrentActorPointer->unkEE - gCurrentActorPointer->y_rotation);
    if (sp34 < 0) {
        sp34 += 4096;
    }
    var_f2 = func_global_asm_80612794(sp34) * gCurrentActorPointer->unkB8;
    if (ABS(var_f2) > 10) {
        var_f12 = sp34 > 2048 ? 1024 : 3072;
        var_f12 += gCurrentActorPointer->y_rotation;
        if (var_f12 >= 4096) {
            var_f12 -= 4096;
        }
        extra_player_info_pointer->unk2C = 8;
        func_global_asm_806CD424(var_f12, 0, extra_player_info_pointer->unk38);
    }
    sp34 = func_global_asm_80612790(sp34) * gCurrentActorPointer->unkB8;
    var_f2 = gCurrentActorPointer->y_velocity;
    if (var_f2 > 0) {
        var_f2 = 0;
    }
    if (ABS(sp34) > 10) {
        var_f12 = 63000.0 + (((func_global_asm_80611BB4(ABS(var_f2), sp34) - 1.570796371f) * 16384.0) / 1.57079637050628662);
    } else {
        var_f12 = 63000.0f;
    }
    func_global_asm_806E3D14(var_f12);
    if (((ABS(sp34) > 10) || (gCurrentActorPointer->y_velocity < 0))) {
        if (D_global_asm_807FD6E1 == 0) {
            D_global_asm_807FD6E0 = 4;
        }
    }
    if (D_global_asm_807FD6E0 != 0) {
        D_global_asm_807FD6E0 -= 1;
        if (D_global_asm_807FD6E0 == 0) {
            D_global_asm_807FD6E1 = 8;
        }
        func_global_asm_806E384C();
    } else {
        func_global_asm_80605314(gCurrentActorPointer, 0);
    }
    if (D_global_asm_807FD6E1 != 0) {
        D_global_asm_807FD6E1--;
    }
}
*/

void func_global_asm_806E41B4(void) {
    playAnimation(gCurrentActorPointer, 0x15);
    gCurrentActorPointer->control_state_progress = 7;
}

void func_global_asm_806E41EC(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & B_BUTTON) {
        extra_player_info_pointer->unk5C = D_global_asm_80767CC0;
    }
    // Barrel Barrel Complete Flag Check
    if ((D_global_asm_807FBB8C != 0) && (isFlagSet(PERMFLAG_ITEM_MOVE_BARRELTHROWING, FLAG_TYPE_PERMANENT) || ((D_global_asm_807FBB64 * 8) < 0) || (cc_number_of_players >= 2) || gameIsInMysteryMenuMinigameMode())) {
        setAction(3, NULL, cc_player_index);
        return;
    }
    if (!func_global_asm_806E4580() && (D_global_asm_807FD610[cc_player_index].unk2C & B_BUTTON) && (gCurrentActorPointer->unk6A & 1)) {
        if (current_character_index[cc_player_index] == 6) {
            if (D_global_asm_807FD610[cc_player_index].unk2A & 0x2000) {
                gCurrentActorPointer->control_state = 0x2F;
                gCurrentActorPointer->control_state_progress = 0;
                playAnimation(gCurrentActorPointer, 0x48);
                extra_player_info_pointer->unk68 = D_global_asm_8075380C[D_global_asm_807FD584];
                extra_player_info_pointer->unk38 = D_global_asm_8075381C[D_global_asm_807FD584];
                extra_player_info_pointer->unk30 = D_global_asm_8075382C[D_global_asm_807FD584];
                extra_player_info_pointer->unk48 = D_global_asm_8075385C[D_global_asm_807FD584];
                gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                return;
            }
            gCurrentActorPointer->control_state = 0x29;
            gCurrentActorPointer->control_state_progress = 0;
            playActorAnimation(gCurrentActorPointer, 0x1DF);
            extra_player_info_pointer->unk64 = 0;
            extra_player_info_pointer->unk68 = D_global_asm_8075380C[D_global_asm_807FD584];
            return;
        }
        if (!func_global_asm_80714608(0) && D_global_asm_807531E0[D_global_asm_807FD584] <= extra_player_info_pointer->unk20 && (gCurrentActorPointer->unkE0 == 0.0f)) {
            playAnimation(gCurrentActorPointer, 0x44);
            gCurrentActorPointer->control_state = 0x29;
            gCurrentActorPointer->control_state_progress = 0;
            gCurrentActorPointer->unkEA = gCurrentActorPointer->unkEE;
            gCurrentActorPointer->unkB8 = 150.0f;
            extra_player_info_pointer->unk38 = 150.0f;
        } else {
            playAnimation(gCurrentActorPointer, 0x3F);
            gCurrentActorPointer->control_state = 0x26;
            gCurrentActorPointer->control_state_progress = 0;
        }
        extra_player_info_pointer->unkC8 = 0x32;
        extra_player_info_pointer->unk64 = 0;
    }
}

s32 func_global_asm_806E4580(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & B_BUTTON) && D_global_asm_807FBB70.unk2 && D_global_asm_807FBB70.unk14 == 8) {
        extra_player_info_pointer->unk220 = D_global_asm_807FBB70.unk4;
        extra_player_info_pointer->unk224 = D_global_asm_807FBB70.unk8;
        extra_player_info_pointer->unk228 = D_global_asm_807FBB70.unkC;
        setAction(0x1F, NULL, cc_player_index);
        return TRUE;
    }
    return FALSE;
}

void func_global_asm_806E4634(void) {
    f32 temp_f2;
    f32 phi_f0;

    if (D_global_asm_807FD610[cc_player_index].unk2C & B_BUTTON) {
        extra_player_info_pointer->unk5C = D_global_asm_80767CC0;
    }
    if (D_global_asm_807FD610[cc_player_index].unk2C & B_BUTTON) {
        phi_f0 = gCurrentActorPointer->distance_from_floor;
        if (gCurrentActorPointer->unk6A & 2) {
            temp_f2 = gCurrentActorPointer->y_position - gCurrentActorPointer->unkAC;
            if (!(phi_f0 < temp_f2)) {
                phi_f0 = temp_f2;
            }
        }
        if ((phi_f0 > 3.0f) && current_character_index[cc_player_index] != 6) {
            setAction(0xF, NULL, cc_player_index);
        }
    }
}

// regalloc
// https://decomp.me/scratch/3Zy9S
#if 1 // NMDRAFT func_global_asm_806E4740
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_E4090/func_global_asm_806E4740.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_806E4740(void) {
    u8 temp_v0_33;
    u8 temp_v0_72;

    if (*(D_global_asm_807FD63C + (cc_player_index * 0x34)) & 0x4000) {
        if ((D_global_asm_8075318C[D_global_asm_807FD584] < extra_player_info_pointer->unk20) && ((temp_v0_33 = current_character_index[cc_player_index], (temp_v0_33 == 3)) || (temp_v0_33 == 0) || (temp_v0_33 == 5))) {
            if (temp_v0_33 == 3) {
                gCurrentActorPointer->y_velocity = 200.0f;
            }
            setYAccelerationFrom80753578();
            gCurrentActorPointer->control_state = 0x2B;
            gCurrentActorPointer->control_state_progress = 0;
            playAnimation(gCurrentActorPointer, 0x45);
            extra_player_info_pointer->unkC8 = 0x32;
            return;
        }
        temp_v0_72 = current_character_index[cc_player_index];
        switch (temp_v0_72) {                       /* irregular */
        case 2:
            if ((s32) *(D_global_asm_807FCA0C + (cc_player_index * 0x306)) > 0) {
                setAction(0x25, NULL, cc_player_index);
                return;
            }
            break;
        case 4:
            if ((s32) *(D_global_asm_807FCAC8 + (cc_player_index * 0x306)) >= 2) {
                setAction(0x26, NULL, cc_player_index);
                return;
            }
            break;
        case 1:
            if ((s32) *(D_global_asm_807FC9AE + (cc_player_index * 0x306)) > 0) {
                extra_player_info_pointer->unk48 = 0x64;
                gCurrentActorPointer->control_state = 0x2E;
                gCurrentActorPointer->control_state_progress = 0;
                playAnimation(gCurrentActorPointer, 0x48);
                extra_player_info_pointer->unk68 = (f32) (D_global_asm_8075380C[D_global_asm_807FD584] * 4);
                extra_player_info_pointer->unk38 = (f32) (D_global_asm_8075381C[D_global_asm_807FD584] * 2);
                extra_player_info_pointer->unk30 = (f32) D_global_asm_8075382C[D_global_asm_807FD584];
                return;
            }
            break;
        case 6:
            gCurrentActorPointer->control_state = 0x2F;
            gCurrentActorPointer->control_state_progress = 0;
            playAnimation(gCurrentActorPointer, 0x48);
            extra_player_info_pointer->unk68 = (f32) D_global_asm_8075380C[D_global_asm_807FD584];
            extra_player_info_pointer->unk38 = (f32) D_global_asm_8075381C[D_global_asm_807FD584];
            extra_player_info_pointer->unk30 = (f32) D_global_asm_8075382C[D_global_asm_807FD584];
            extra_player_info_pointer->unk48 = D_global_asm_8075385C[D_global_asm_807FD584];
            gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
            break;
        }
    }
}
#endif

extern f32 D_global_asm_8075318C[];
extern u16 D_global_asm_807FD63C[];
extern u8 D_global_asm_807FC9AE[];
extern u8 D_global_asm_807FCA0C[];
extern u8 D_global_asm_807FCAC8[];

/*
void func_global_asm_806E4740(void) {
    u8 playerIndex = cc_player_index;
    u16 new_var2;

    new_var2 = D_global_asm_807FD63C[playerIndex * 0x1A];
    // new_var2 = ((((((D_global_asm_807FD63C[playerIndex * 0x1A] & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF;

    if (new_var2 & B_BUTTON) {
        if (D_global_asm_8075318C[D_global_asm_807FD584] < extra_player_info_pointer->unk20) {
            if (((current_character_index[cc_player_index] == 3) || (current_character_index[cc_player_index] == 0))
                || (current_character_index[cc_player_index] == 5)) {

                if (current_character_index[cc_player_index] == 3) {
                    gCurrentActorPointer->y_velocity = 200.0f;
                }
                setYAccelerationFrom80753578();
                gCurrentActorPointer->control_state = 0x2B;
                gCurrentActorPointer->control_state_progress = 0;
                playAnimation(gCurrentActorPointer, 0x45);
                extra_player_info_pointer->unkC8 = 0x32;
                return;
            }
        }

        switch (current_character_index[cc_player_index]) {
            case 2:
                // character_progres[2].moves
                if (D_global_asm_807FCA0C[cc_player_index * 0x306] > 0) {
                    setAction(0x25, NULL, cc_player_index);
                }
                break;

            case 4:
                // character_progres[4].moves
                if (D_global_asm_807FCAC8[cc_player_index * 0x306] > 1) {
                    setAction(0x26, NULL, cc_player_index);
                }
                break;

            case 1:
                // character_progres[1].moves
                if (D_global_asm_807FC9AE[cc_player_index * 0x306] > 0) {
                    extra_player_info_pointer->unk48 = 0x64;
                    gCurrentActorPointer->control_state = 0x2E;
                    gCurrentActorPointer->control_state_progress = 0;
                    playAnimation(gCurrentActorPointer, 0x48);
                    extra_player_info_pointer->unk68 = D_global_asm_8075380C[D_global_asm_807FD584] * 4;
                    extra_player_info_pointer->unk38 = D_global_asm_8075381C[D_global_asm_807FD584] * 2;
                    extra_player_info_pointer->unk30 = D_global_asm_8075382C[D_global_asm_807FD584];
                }
                break;

            case 6:
                gCurrentActorPointer->control_state = 0x2F;
                gCurrentActorPointer->control_state_progress = 0;
                playAnimation(gCurrentActorPointer, 0x48);
                extra_player_info_pointer->unk68 = D_global_asm_8075380C[D_global_asm_807FD584];
                extra_player_info_pointer->unk38 = D_global_asm_8075381C[D_global_asm_807FD584];
                extra_player_info_pointer->unk30 = D_global_asm_8075382C[D_global_asm_807FD584];
                extra_player_info_pointer->unk48 = D_global_asm_8075385C[D_global_asm_807FD584];
                gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                break;
        }
    }
}
*/

extern f32 D_global_asm_80750FF4;

void func_global_asm_806E4AD8(void) {
    s16 sp3E;
    s16 sp3C;
    u8 temp2;
    u8 var_t0;
    f32 var_f0;
    var_t0 = 1;
    if ((D_global_asm_807FD610[cc_player_index].unk2C & Z_TRIG) && (extra_player_info_pointer->unk1AC->unkFC == 0)) {
        var_f0 = extra_player_info_pointer->unk1AC->unk58 == ACTOR_BOULDER ? D_global_asm_80750FF4 : 30.0f;
        if ((func_global_asm_80671E00(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, var_f0, &sp3E, &sp3C, 1, 0)) && !func_global_asm_806725E4(sp3E, sp3C, gCurrentActorPointer->y_rotation, 0)) {
            var_t0 = 0;
        }
        if (var_t0) {
            gCurrentActorPointer->control_state = 0x4A;
            gCurrentActorPointer->control_state_progress = 0;
            switch ((u32)extra_player_info_pointer->unk1AC->unk58) {
                case ACTOR_BOULDER:
                case ACTOR_VASE_OVAL:
                case ACTOR_VASE_DOTS:
                case ACTOR_VASE_TRIANGLE:
                case ACTOR_VASE_PLUS:
                case ACTOR_STEEL_KEG:
                case ACTOR_APPLE:
                    playActorAnimation(gCurrentActorPointer, 0x1CD);
                    return;
                default:
                    playAnimation(gCurrentActorPointer, 0x2C);
                    break;
            }
        }
    }
}

void func_global_asm_806E4C6C(void) {
    if ((extra_player_info_pointer->unk1AC->unk58 != ACTOR_STEEL_KEG) && (extra_player_info_pointer->unk1AC->unk58 != ACTOR_APPLE)) {
        gCurrentActorPointer->control_state = 0x4B;
        gCurrentActorPointer->control_state_progress = 0;
        switch (extra_player_info_pointer->unk1AC->unk58) {
            case ACTOR_BOULDER:
            case ACTOR_VASE_OVAL:
            case ACTOR_VASE_DOTS:
            case ACTOR_VASE_TRIANGLE:
            case ACTOR_VASE_PLUS:
                playActorAnimation(gCurrentActorPointer, 0x1CC);
                return;
            default:
                playAnimation(gCurrentActorPointer, 0x2D);
                break;
        }
    }
}

void func_global_asm_806E4D14(void) {
    u32 actorBehaviourIndex = extra_player_info_pointer->unk1AC->unk58;
    if ((actorBehaviourIndex != ACTOR_STEEL_KEG) && (actorBehaviourIndex != ACTOR_APPLE)) {
        gCurrentActorPointer->y_velocity = 200.0f;
        gCurrentActorPointer->control_state = 0x4D;
        gCurrentActorPointer->control_state_progress = 0;
        playAnimation(gCurrentActorPointer, 0x2D);
    }
}

void func_global_asm_806E4D84(void) {
    if (!func_global_asm_806E56EC()) {
        if (extra_player_info_pointer->unkC8 == -1) {
            if (current_character_index[cc_player_index] != 6 || gCurrentActorPointer->unkB8 < D_global_asm_807531E0[D_global_asm_807FD584]) {
                gCurrentActorPointer->control_state = 0x3C;
                gCurrentActorPointer->control_state_progress = 0;
                playAnimation(gCurrentActorPointer, 0xA);
                extra_player_info_pointer->unk48 = D_global_asm_807534D4[D_global_asm_807FD584];
            }
            extra_player_info_pointer->unk30 = D_global_asm_807534B8[D_global_asm_807FD584];
        }
    }
}

void func_global_asm_806E4E88(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & R_CBUTTONS) && playerCanThrowOrange()) {
        func_global_asm_80618104(gCurrentActorPointer);
        func_global_asm_80617770(gCurrentActorPointer, 0x21, 0x19);
    }
    if (D_global_asm_807FD610[cc_player_index].unk2C & L_CBUTTONS) {
        if ((D_global_asm_80767CC0 - extra_player_info_pointer->unk60) < 0xFU) {
            if (extra_player_info_pointer->unk8C != 0) {
                func_global_asm_806F0B34(gCurrentActorPointer);
            }
            extra_player_info_pointer->unk8C = 0;
            func_global_asm_806EAB44(gCurrentActorPointer, 0);
        } else if (!func_global_asm_80714608(0) && !(D_global_asm_807FBB64 & 0x80000200) && (D_global_asm_807FD568->weapon & 1)) {
            if (((extra_player_info_pointer->unk1F0 & 0x30) == 0) && (character_change_array[cc_player_index].unk2C0 == 1)) {
                func_global_asm_806DF44C(gCurrentActorPointer, extra_player_info_pointer, 1);
            }
        }
        extra_player_info_pointer->unk60 = D_global_asm_80767CC0;
    }
}

void func_global_asm_806E5044(void) {
    if (((D_global_asm_807FD610[cc_player_index].unk2C & R_CBUTTONS)) && (playerCanThrowOrange())) {
        func_global_asm_80618104(gCurrentActorPointer);
        func_global_asm_80617770(gCurrentActorPointer, 0x21, 0x19);
    }
    if ((D_global_asm_807FD610[cc_player_index].unk2C & L_CBUTTONS)) {
        if ((D_global_asm_80767CC0 - extra_player_info_pointer->unk60) < 0xFU) {
            if (extra_player_info_pointer->unk8C != 0) {
                func_global_asm_806F0B34(gCurrentActorPointer);
            }
            extra_player_info_pointer->unk8C = 0;
            func_global_asm_806EAB44(gCurrentActorPointer, 0);
        } else if (!func_global_asm_80714608(0) && !(D_global_asm_807FBB64 & 0x200) && (D_global_asm_807FD568->weapon & 1) && (character_change_array[cc_player_index].unk2C0 == 1)) {
            func_global_asm_806DF44C(gCurrentActorPointer, extra_player_info_pointer, 1);
            character_change_array[cc_player_index].fov_y = 45.0f;
        }
        extra_player_info_pointer->unk60 = D_global_asm_80767CC0;
    }
}

void func_global_asm_806E521C(void) {
    if (func_global_asm_80714608(0)) {
        switch (gCurrentActorPointer->control_state) {
            case 0x31:
            case 0x32:
                if (extra_player_info_pointer->unk8C == 0) {
                    func_global_asm_806E4D84();
                }
        }
    }
}

s32 func_global_asm_806E527C(void) {
    Actor *temp_v0;
    s32 var_v1;
    s32 i;

    var_v1 = 0;
    for (i = 0; i < D_global_asm_807FBB34 && var_v1 == 0; i++) {
        temp_v0 = D_global_asm_807FB930[i].unk0;
        var_v1 = temp_v0->object_properties_bitfield & 0x02000000;
    }
    return var_v1;
}

s32 func_global_asm_806E5488(Actor *arg0);

void func_global_asm_806E52D0(void) {
    u8 temp_v1;
    u32 temp_v0;

    if ((D_global_asm_807FD610[cc_player_index].unk2C & U_CBUTTONS)
        && (object_timer >= 3U)
        && (D_global_asm_807FD568->instrument & 1)
        && !(D_global_asm_807FBB64 & 0x4000)
        && !(D_global_asm_807FBB68 & 1)
        && (character_change_array[cc_player_index].unk2C0 != 2)
        && (func_global_asm_806E5488(gCurrentActorPointer) == 0)
        && (func_global_asm_806E527C() == 0)
        && (extra_player_info_pointer->unk245 == 0)) {
        temp_v0 = func_global_asm_806E560C(gCurrentActorPointer);
        temp_v1 = temp_v0;
        if (current_map != MAP_KROOL_FIGHT_LANKY_PHASE || temp_v0) {
            if (func_global_asm_806F8AD4(7, cc_player_index) || temp_v1) {
                setAction(0x53, NULL, extra_player_info_pointer->unk1A4);
                if (!(D_global_asm_807FBB68 & 2)) {
                    gCurrentActorPointer->noclip_byte = 1;
                }
                if (!temp_v1) {
                    changeCollectableCount(7, cc_player_index, -1);
                }
            }
            if (!temp_v1) {
                func_global_asm_806F8BC4(7, 0, 0);
            }
        }
    }
}

s32 func_global_asm_806E5488(Actor *arg0) {
    if (arg0->locked_to_pad == 1) {
        f32 dx = arg0->unk94 - arg0->unk88;
        f32 dz = arg0->unk98 - arg0->unk90;
        if (sqrtf(SQ(dx) + SQ(dz)) > 1.0) {
            return TRUE;
        }
    }
    if (arg0->unk6A & 8) {
        f32 dx = arg0->x_position - arg0->unk88;
        f32 dy = arg0->y_position - arg0->unk8C;
        f32 dz = arg0->z_position - arg0->unk90;
        if (sqrtf(SQ(dx) + SQ(dy) + SQ(dz)) > 1.0) {
            return TRUE;
        }
    }
    // Prop Behavior: Mushroom (0x88)
    if ((arg0->locked_to_pad == 1) && (func_global_asm_8063C328(arg0->unk10C) == 0x88)) {
        return TRUE;
    }
    // Prop Behavior: Wooden Platform (Castle) (0x219)
    if ((arg0->locked_to_pad == 1) && (func_global_asm_8063C328(arg0->unk10C) == 0x219)) {
        return TRUE;
    }
    // Prop Behavior: Metal Platform (0x132)
    if ((arg0->locked_to_pad == 1) && (func_global_asm_8063C328(arg0->unk10C) == 0x132)) {
        return TRUE;
    }
    return FALSE;
}

u8 func_global_asm_806E560C(Actor *arg0) {
    u8 sp1F;

    sp1F = FALSE;
    if (arg0->locked_to_pad == 1) {
        switch (func_global_asm_8063C328(arg0->unk10C)) {
            case 0xA8:
                if (arg0->unk58 == ACTOR_DK) {
                    sp1F = TRUE;
                }
                break;
            case 0xA9:
                if (arg0->unk58 == ACTOR_DIDDY) {
                    sp1F = TRUE;
                }
                break;
            case 0xAA:
                if (arg0->unk58 == ACTOR_TINY) {
                    sp1F = TRUE;
                }
                break;
            case 0xAB:
                if (arg0->unk58 == ACTOR_CHUNKY) {
                    sp1F = TRUE;
                }
                break;
            case 0xAC:
                if (arg0->unk58 == ACTOR_LANKY) {
                    sp1F = TRUE;
                }
                break;
        }
    }
    return sp1F;
}

extern u8 D_global_asm_807F6903;
extern f32 D_global_asm_807536AC[];
extern s32 D_global_asm_8076A094;
extern u8 D_global_asm_8076A0B2;

s32 func_global_asm_806E56EC(void) {
    s32 i;

    if (D_global_asm_807FBB70.unk2 != 0) {
        switch (D_global_asm_807FBB70.unk14) {
            case 9:
                if (extra_player_info_pointer->unk268 == 0) {
                    extra_player_info_pointer->unk204 = D_global_asm_807FBB70.unk4;
                    extra_player_info_pointer->unk208 = D_global_asm_807FBB70.unk8;
                    extra_player_info_pointer->unk20C = D_global_asm_807FBB70.unkC;
                    extra_player_info_pointer->unk21C = D_global_asm_807FBB70.unk10;
                    setAction(0x1E, NULL, cc_player_index);
                    func_global_asm_806C93E4(gCurrentActorPointer, extra_player_info_pointer);
                    return TRUE;
                }
                break;
            case 5:
                if (D_global_asm_807F6903 == 0) {
                    D_global_asm_8076A094++;
                    if (D_global_asm_8076A094 < 0x5DD) {
                        extra_player_info_pointer->unk204 = D_global_asm_807FBB70.unk4;
                        extra_player_info_pointer->unk208 = D_global_asm_807FBB70.unk8;
                        extra_player_info_pointer->unk20C = D_global_asm_807FBB70.unkC;
                        setAction(0x1C, NULL, cc_player_index);
                        func_global_asm_806C93E4(gCurrentActorPointer, extra_player_info_pointer);
                        return TRUE;
                    }
                }
                break;
            case 3:
                if (D_global_asm_807F6903 == 0) {
                    D_global_asm_8076A094++;
                    if (D_global_asm_8076A094 < 0x5DD) {
                        extra_player_info_pointer->unk204 = D_global_asm_807FBB70.unk4;
                        extra_player_info_pointer->unk208 = D_global_asm_807FBB70.unk8;
                        extra_player_info_pointer->unk20C = D_global_asm_807FBB70.unkC;
                        setAction(0x1D, NULL, cc_player_index);
                        func_global_asm_806C93E4(gCurrentActorPointer, extra_player_info_pointer);
                        return TRUE;
                    }
                }
                break;
            case 10:
                if (D_global_asm_8076A0B2 == 0) {
                    playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0xE6, 0xFF, 0x7F, 0, 0, 0.3f, 0);
                    func_global_asm_805FF158(0);
                    func_global_asm_805FF9AC(D_global_asm_807FBB70.unk10, D_global_asm_807FBB70.unk12, 0, 0);
                }
                return TRUE;
            case 4:
                if (!(extra_player_info_pointer->unk1F0 & 0x40)) {
                    func_global_asm_806F1250(gPlayerPointer);
                    extra_player_info_pointer->unk1FE = D_global_asm_807FBB70.unk10;
                }
                return TRUE;
            case 0:
                if ((u32)object_timer >= 4) {
                    playCutscene(gCurrentActorPointer, 0x26, 5);
                    playSoundAtActorPosition(gCurrentActorPointer, 0x18, 0xFF, 0x7F, 0x19);
                    gCurrentActorPointer->control_state = 0x18;
                    gCurrentActorPointer->control_state_progress = 0;
                    gCurrentActorPointer->noclip_byte = 1;
                    extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584] * 2.5;
                    extra_player_info_pointer->unk50 = 0x28;
                    playAnimation(gCurrentActorPointer, 0x22);
                    func_global_asm_8060098C(func_global_asm_806E5C2C, 0x14, D_global_asm_807FBB70.unk10, D_global_asm_807FBB70.unk12, 0);
                    for (i = 0; i != 0x14; i++) {
                        func_global_asm_807149B8(1);
                        func_global_asm_8071498C(func_global_asm_8071F034);
                        func_global_asm_8071496C(i);
                        drawSpriteAtPosition(&D_global_asm_8072014C, 0.8f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
                    }
                    func_global_asm_80686CF8(gPlayerPointer);
                    return TRUE;
                }
                break;
            case 2:
                gCurrentActorPointer->control_state = 0x1B;
                gCurrentActorPointer->control_state_progress = 0;
                extra_player_info_pointer->unk54 = D_global_asm_807536AC[D_global_asm_807FD584];
                extra_player_info_pointer->unk50 = 0;
                playAnimation(gCurrentActorPointer, 0x14);
                return TRUE;
            case 6:
                gCurrentActorPointer->control_state = 0x6E;
                gCurrentActorPointer->control_state_progress = 0;
                gCurrentActorPointer->y_velocity = 0.0f;
                gCurrentActorPointer->y_acceleration = (D_global_asm_807FBB70.unk10 * 0.2) + 2.0;
                extra_player_info_pointer->unkC0 = D_global_asm_807FBB70.unk12;
                playActorAnimation(gCurrentActorPointer, 0x169);
                return TRUE;
            case 7:
                gCurrentActorPointer->noclip_byte = 1;
                extra_player_info_pointer->unk242 = D_global_asm_807FBB70.unk10;
                gCurrentActorPointer->control_state = 0x76;
                gCurrentActorPointer->control_state_progress = 0;
                playAnimation(gCurrentActorPointer, 0x86);
                return TRUE;
            default:
                break;
        }
    }
    return FALSE;
}

void func_global_asm_806E5C2C(Maps map, s32 arg1, s32 arg2) {
    if (arg1 != 0) {
        setIntroStoryPlaying(2);
        func_global_asm_805FF158(0);
    }
    func_global_asm_805FF9AC(map, 0, 0, 0);
}

int func_global_asm_806E5C74(void) {
    f32 temp_f2;
    f32 phi_f0;

    phi_f0 = gCurrentActorPointer->distance_from_floor;
    if (gCurrentActorPointer->unk6A & 2) {
        temp_f2 = gCurrentActorPointer->y_position - gCurrentActorPointer->unkAC;
        if (!(phi_f0 < temp_f2)) {
            phi_f0 = temp_f2;
        }
    }
    return D_global_asm_807FD610[cc_player_index].unk2C & Z_TRIG
        && extra_player_info_pointer->unk1CC * 66.0 < phi_f0
        && current_character_index[cc_player_index] != 6
        && D_global_asm_807FD568->simian_slam != 0;
}

void func_global_asm_806E5D60(void) {
    if (func_global_asm_806E5C74()) {
        switch (D_global_asm_807FD568->simian_slam) {
            case 2:
                playAnimation(gCurrentActorPointer, 0x17);
                func_global_asm_80613AF8(gCurrentActorPointer, 0x18, 0, 3.0f);
                func_global_asm_80614D00(gCurrentActorPointer, 1.35f, 0);
                break;
            case 3:
                playAnimation(gCurrentActorPointer, 0x19);
                break;
            default:
                playAnimation(gCurrentActorPointer, 0x16);
                func_global_asm_80613AF8(gCurrentActorPointer, 0x17, 0, 3.0f);
                func_global_asm_80614D00(gCurrentActorPointer, 1.35f, 0);
                break;
        }
        gCurrentActorPointer->control_state = 0x1C;
        gCurrentActorPointer->control_state_progress = 0;
    }
}

void func_global_asm_806E5E58(void) {

}

void func_global_asm_806E5E60(void) {

}

void func_global_asm_806E5E68(void) {
    if (!(extra_player_info_pointer->unk1F0 & 0x20)) {
        setAction(0x24, NULL, cc_player_index);
    }
}

void func_global_asm_806E5EA8(void) {
    setAction(0x24, NULL, cc_player_index);
}

void func_global_asm_806E5ED4(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & L_CBUTTONS)
        && (D_global_asm_807FD568->weapon & 1)
        && (character_change_array[cc_player_index].unk2C0 == 1)
        && !(extra_player_info_pointer->unk1F0 & 0x30)
        && !func_global_asm_80714608(0)) {
        setAction(0x14, NULL, cc_player_index);
    }
}

void func_global_asm_806E5FA0(void) {
    if (((D_global_asm_807FD610[cc_player_index].unk2C & L_CBUTTONS))
        && (D_global_asm_807FD568->weapon & 1)
        && !(D_global_asm_807FBB64 & 0x200)
        && (character_change_array[cc_player_index].unk2C0 == 1)
        && !(extra_player_info_pointer->unk1F0 & 0x30)
        && !func_global_asm_80714608(0)) {
        setAction(0x15, NULL, cc_player_index);
    }
}

void func_global_asm_806E607C(void) {
    PlayerAdditionalActorData *temp_v0; // TODO: Probably not actually a PaaD

    temp_v0 = extra_player_info_pointer->unk104->PaaD;
    temp_v0->unkAC |= 4;
    if (((D_global_asm_807FD610[cc_player_index].unk2C & R_TRIG))) {
        if ((D_global_asm_807FBB64 & 1) || ((cc_number_of_players >= 2) && (D_global_asm_80750AB8 == 0))) {
            if (temp_v0->unkAC & 0x10000) {
                func_global_asm_806261CC(extra_player_info_pointer->unk104);
                return;
            }
            func_global_asm_80626110(extra_player_info_pointer->unk104, 0, 0);
            return;
        }
        if ((temp_v0->unkAC & 0x4000) == 0) {
            temp_v0->unkAC ^= 2;
            if ((temp_v0->unkF0_u8[1] < 3) && (temp_v0->unkF4_u8[1] == 0) && (temp_v0->unkF0_u8[3] != 2)) {
                temp_v0->unkF0_u8[1] = 0x14;
                temp_v0->unkB2 = gCurrentActorPointer->y_rotation;
                extra_player_info_pointer->unk104->distance_from_floor = temp_v0->unkB8;
                temp_v0->unkF4_u8[1] = 0xA;
            }
        }
    }
}

// TODO: Add to aaD union
typedef struct {
    s32 unk0; s32 unk4; s32 unk8; s32 unkC;
    s32 unk10; s32 unk14; s32 unk18; s32 unk1C;
    s32 unk20; s32 unk24; s32 unk28; s32 unk2C;
    s32 unk30; s32 unk34; s32 unk38; s32 unk3C;
    s32 unk40; s32 unk44; s32 unk48; s32 unk4C;
    s32 unk50; s32 unk54; s32 unk58; s32 unk5C;
    s32 unk60; s32 unk64; s32 unk68; s32 unk6C;
    s32 unk70; s32 unk74; s32 unk78; s32 unk7C;
    s32 unk80; s32 unk84; s32 unk88; s32 unk8C;
    s32 unk90; s32 unk94; s32 unk98; s32 unk9C;
    s32 unkA0; s32 unkA4; s32 unkA8; s32 unkAC;
} AAD_global_asm_806E61D0;

void func_global_asm_806E61D0(void) {
    AAD_global_asm_806E61D0 *temp_v0;

    if (((D_global_asm_807FBB64 & 1) == 0) && ((cc_number_of_players < 2) || (D_global_asm_80750AB8 != 0))) {
        temp_v0 = extra_player_info_pointer->unk104->additional_actor_data;
        temp_v0->unk4 = 0;
        temp_v0->unkAC &= ~4;
    }
}

void func_global_asm_806E6234(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & START_BUTTON)
        && !func_global_asm_8061CB50()
        && (D_global_asm_807FD888 == 0.0f)
        && (gameIsInAdventureMode() || gameIsInMysteryMenuMinigameMode() || gameIsInDKTVMode())
        && !func_global_asm_8062919C()
        && !func_global_asm_806291A8()) {
        D_global_asm_807FC8B9 = cc_player_index;
        global_properties_bitfield |= 1;
    }
}

void func_global_asm_806E6318(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
}

void func_global_asm_806E6368(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & B_BUTTON) {
        extra_player_info_pointer->unk5C = D_global_asm_80767CC0;
    }
}

void func_global_asm_806E63B8(void) {
    f32 temp_f0;

    if (D_global_asm_807FD610[cc_player_index].unk4 != 0.0f) {
        temp_f0 = extra_player_info_pointer->unk34;
        extra_player_info_pointer->unk4 = (D_global_asm_807FD610[cc_player_index].unk8 * (extra_player_info_pointer->unk38 - temp_f0)) + temp_f0;
    } else {
        extra_player_info_pointer->unk4 = 0.0f;
    }
    extra_player_info_pointer->unk4 /= 4;
    if (D_global_asm_807FD610[cc_player_index].unk4 != 0.0f) {
        func_global_asm_806DF494(&gCurrentActorPointer->y_rotation, D_global_asm_807FD610[cc_player_index].unk28, extra_player_info_pointer->unk48);
    }
    func_global_asm_806DF494(&gCurrentActorPointer->z_rotation, 0, 0x10);
    func_global_asm_806DF494(&gCurrentActorPointer->x_rotation, 0, 0x10);
}

void func_global_asm_806E64D0(void) {
    s16 phi_a1;
    s32 phi_v0;

    if (D_global_asm_807FD610[cc_player_index].unk30) {
        phi_a1 = D_global_asm_80753B34[D_global_asm_807FD584] * (D_global_asm_807FD610[cc_player_index].unk2E >= 0 ? 1 : -1);
        phi_a1 &= 0xFFF;
    } else {
        phi_a1 = 0;
    }
    func_global_asm_806DF494(&gCurrentActorPointer->x_rotation, phi_a1, 0x10);
    func_global_asm_806DF494(&gCurrentActorPointer->z_rotation, extra_player_info_pointer->unk12, 0x10);
    extra_player_info_pointer->unk38 = D_global_asm_80753988[D_global_asm_807FD584];
}

extern s16 D_global_asm_80753B44[];
extern s16 D_global_asm_80753B54[];
extern s16 D_global_asm_80753B64[];

// TODO: Surely they didn't & 0xFFF a bunch, right?
void func_global_asm_806E65BC(void) {
    s32 phi_v0;
    s16 phi_a1;
    s16 phi_t1;
    s16 temp;

    phi_v0 = gCurrentActorPointer->y_rotation;

    phi_t1 = 0x10;
    if (current_character_index[cc_player_index] == 7) {
        phi_t1 = 0x19;
    }
    if (D_global_asm_807FD610[cc_player_index].unk30) {
        gCurrentActorPointer->y_rotation = ((phi_v0 - (D_global_asm_807FD610[cc_player_index].unk2E / 2)) & 0xFFF) & 0xFFF;
        phi_v0 = D_global_asm_807FD610[cc_player_index].unk2E >= 0 ? 1 : -1; \
        phi_v0 *= D_global_asm_80753B54[D_global_asm_807FD584];
        phi_a1 = phi_v0 & 0xFFF & 0xFFF & 0xFFF & 0xFFF;
    } else {
        phi_a1 = 0;
    }
    func_global_asm_806DF494(&gCurrentActorPointer->x_rotation, phi_a1, 0x10);
    if (D_global_asm_807FD610[cc_player_index].unk2F) {
        temp = ((D_global_asm_80753B44[D_global_asm_807FD584] * D_global_asm_807FD610[cc_player_index].unk2F) / 70) & 0xFFF & 0xFFF & 0xFFF;
        func_global_asm_806DF494(
            &gCurrentActorPointer->z_rotation, 
            temp,
            ABS(D_global_asm_807FD610[cc_player_index].unk2F * 0.125) + phi_t1);
        return;
    }
    func_global_asm_806DF494(&gCurrentActorPointer->z_rotation, D_global_asm_80753B64[D_global_asm_807FD584], 0x10);
}

void func_global_asm_806E67D8(void) {
    f32 phi_f0;
    f32 phi_f0_2;

    func_global_asm_806E007C();
    if (extra_player_info_pointer->unk4 != 0.0f) {
        phi_f0_2 = ((D_global_asm_807FD610[cc_player_index].unk8 * 0.5) + 0.5);
        phi_f0 = ABS(gCurrentActorPointer->y_rotation - extra_player_info_pointer->unkA);
        if (phi_f0 > 2048.0f) {
            phi_f0 = 4096.0f - phi_f0;
        }
        phi_f0 = MIN(400, phi_f0);
        phi_f0 *= (extra_player_info_pointer->unk48 / 400.0);
        func_global_asm_806DF494(&gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkA, phi_f0 * phi_f0_2);
    }
    func_global_asm_806DF494(&gCurrentActorPointer->z_rotation, 0, 0x10);
    func_global_asm_806DF494(&gCurrentActorPointer->x_rotation, 0, 0x10);
    extra_player_info_pointer->unk12 = 0;
    extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
    extra_player_info_pointer->unk10 = D_global_asm_8075395C[D_global_asm_807FD584];
    extra_player_info_pointer->unk38 = D_global_asm_80753988[D_global_asm_807FD584] * D_global_asm_807FD610[cc_player_index].unk8;
    if ((D_global_asm_807FD610[cc_player_index].unk2A & B_BUTTON)) {
        extra_player_info_pointer->unk38 *= 1.33;
    }
}

void func_global_asm_806E6A38(void) {
    f32 phi_f0;
    f32 phi_f0_2;
    f32 phi_f0_3;
    f32 temp;

    func_global_asm_806E007C();
    if (extra_player_info_pointer->unk4 != 0.0f) {
        temp = ((D_global_asm_807FD610[cc_player_index].unk8 * 0.5) + 0.5);
        phi_f0 = ABS(gCurrentActorPointer->y_rotation - extra_player_info_pointer->unkA);
        if (phi_f0 > 2048.0f) {
            phi_f0 = 4096.0f - phi_f0;
        }
        if (phi_f0 > 400.0f) {
            phi_f0 = 400.0f;
        }
        phi_f0 *= 0.45;
        func_global_asm_806DF494(&gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkA, phi_f0 * temp);
    }
    func_global_asm_806DF494(&gCurrentActorPointer->z_rotation, 0, 0x10);
    func_global_asm_806DF494(&gCurrentActorPointer->x_rotation, 0, 0x10);
}

void func_global_asm_806E6B98(void) {
    s16 phi_v0;
    s8 pad;
    s16 rot;
    s16 phi_a2;

    phi_v0 = gCurrentActorPointer->y_rotation;
    phi_a2 = 0x10;
    if (D_global_asm_807FD610[cc_player_index].unk30 != 0) {
        if (current_character_index[cc_player_index] == 7) {
            phi_v0 -= (D_global_asm_807FD610[cc_player_index].unk2E * 0.8);
        } else {
            phi_v0 -= (D_global_asm_807FD610[cc_player_index].unk2E * 0.5);
        }
        gCurrentActorPointer->y_rotation = phi_v0 & 0xFFF;
        if (D_global_asm_807FD610[cc_player_index].unk2E >= 0) {
            phi_v0 = 1;
        } else {
            phi_v0 = -1;
        }
        rot = phi_v0;
        rot *= D_global_asm_80753B34[D_global_asm_807FD584];
        rot &= 0xFFF;
    } else {
        rot = 0;
    }
    func_global_asm_806DF494(&gCurrentActorPointer->x_rotation, rot, phi_a2);
    rot = ((D_global_asm_80753B44[D_global_asm_807FD584] * D_global_asm_807FD610[cc_player_index].unk2F) / 70);
    rot &= 0xFFF;
    if (current_character_index[cc_player_index] == 7) {
        phi_a2 = (ABS(0.5 * D_global_asm_807FD610[cc_player_index].unk2F)) + 16.0;
    }
    func_global_asm_806DF494(&gCurrentActorPointer->z_rotation, rot, phi_a2);
}

void func_global_asm_806E6DE8(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    if ((D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU) {
        setAction(1, NULL, cc_player_index);
    }
}

void func_global_asm_806E6E7C(void) {
    extra_player_info_pointer->unk12 = 0;
    extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
    if (extra_player_info_pointer->unk10 == 0) {
        extra_player_info_pointer->unk10 = 1;
        extra_player_info_pointer->unk38 = D_global_asm_8075396C[D_global_asm_807FD584];
    }
}
