#include "common.h"

typedef struct CutsceneBank_unk0 {
    u8 pad0[4];
    void *unk4;
} CutsceneBank_unk0;

typedef struct CutsceneBank_FuncBank {
    u8 unk0;
    u8 command;
    u8 unk2;
    u8 unk3;
    s32 params[3];
    u8 pad10[4];
} CutsceneBank_FuncBank;

typedef struct CutsceneBank_CamBank {
    s16 point_count;
    s16 unk2;
    s16 *point_array;
    s16 *length_array;
} CutsceneBank_CamBank;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s32 unk18;
} CutsceneBank_LockRegion;

typedef struct CutsceneBank {
    CutsceneBank_unk0 unk0[24];
    s16 lock_count;
    u8 padC2[2];
    CutsceneBank_LockRegion *lock_regions;
    u8 *lock_chunks;
    s16 cutscene_count;
    u8 padCE[2];
    CutsceneBank_CamBank *camera_bank;
    u8 unkD4[4];
    CutsceneBank_FuncBank *function_bank;
    f32 unkDC;
} CutsceneBank;

void func_global_asm_80622B24(Actor *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, void *);

extern OSTime D_global_asm_807F5CE0; // Needs to be static but that requires bss migration
extern f32 D_global_asm_807574E0;
extern u8 D_global_asm_8076A0B1;
extern u8 D_global_asm_8076A0B3;
extern Actor *D_global_asm_807F5CE8;
extern s16 D_global_asm_807F5CEC;
extern u16 D_global_asm_807F5CF0;
extern u16 D_global_asm_807F5CF4;
extern f32 D_global_asm_807F5CFC;
extern f32 D_global_asm_807F5D00;
extern s16 D_global_asm_807F5D04;
extern s16 D_global_asm_807F5D06;
extern s16 D_global_asm_807F5D08;
extern s16 D_global_asm_807F5D0A;
extern s16 D_global_asm_807476F4;
extern CutsceneBank *D_global_asm_807476FC;
extern u16 D_global_asm_807F5CF4;
extern s16 D_global_asm_807476F8;
extern Actor *D_global_asm_807F5D10;
extern u8 D_global_asm_807476EC;
extern CutsceneBank D_global_asm_807F5B10[2];
extern s16 D_global_asm_807F5CEE;
extern s16 D_global_asm_807F5CF2;
extern u8 D_global_asm_807F5CF6;
extern s8 D_global_asm_807F5CFA;
extern Actor *D_global_asm_807F5D0C;
extern u8 D_global_asm_807F5D14;
extern OSTime D_global_asm_807476D0;
extern u8 D_global_asm_807476D8;
extern s16 D_global_asm_807476E4;
extern s16 D_global_asm_807476F0;
extern u8 D_global_asm_80770DC9;
extern f32 loading_zone_transition_speed;
extern s8 loading_zone_transition_type;
extern f32 D_global_asm_807576E0;
extern s16 D_global_asm_807476DC;
extern s16 D_global_asm_807476E0;
extern s16 D_global_asm_807476E8;

u8 func_global_asm_8061B4B0(void) {
    return D_global_asm_807F5CE0 != 0;
}

// Matches, but D_global_asm_807F5CE0 needs to be static which requires .bss migration
// https://decomp.me/scratch/Ssf91
#if 1 // NMDRAFT func_global_asm_8061B4E4
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_8061B4E4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern u32 D_global_asm_807F5CE4;

void func_global_asm_8061B4E4(void) {
    Struct80747708 *temp_a2_33;
    u32 temp_v1_4;
    u64 temp_ret_15;
    u64 temp_ret_20;
    u64 temp_ret_4;
    u8 temp_t4_46;

    temp_ret_4 = osGetTime();
    temp_v1_4 = (u32) temp_ret_4;
    temp_ret_15 = __ll_mul(/* u64+0x0 */ ((temp_ret_4 - D_global_asm_807F5CE0) - (temp_v1_4 < (u32) D_global_asm_807F5CE4)), /* u64+0x4 */ (temp_v1_4 - D_global_asm_807F5CE4), /* u64+0x0 */ 0, /* u64+0x4 */ 0x40);
    temp_ret_20 = __ull_div(/* u64+0x0 */ temp_ret_15, /* u64+0x4 */ (u32) temp_ret_15, /* u64+0x0 */ 0, /* u64+0x4 */ 0xBB8);
    temp_a2_33 = &D_global_asm_80747708[D_global_asm_807F5D14];
    if ((u32) __ull_div(/* u64+0x0 */ temp_ret_20, /* u64+0x4 */ (u32) temp_ret_20, /* u64+0x0 */ 0, /* u64+0x4 */ 0x2710) >= (u32) temp_a2_33->unk0) {
        func_global_asm_80712524((enum map_e) temp_a2_33->unk4, (s32) temp_a2_33->unk5);
        temp_t4_46 = D_global_asm_807F5D14 + 1;
        D_global_asm_807F5D14 = temp_t4_46;
        if ((temp_t4_46 & 0xFF) >= 6) {
            D_global_asm_807F5CE0 = 0;
            D_global_asm_807F5CE0 = 0;
        }
    }
}
#endif

typedef struct {
    u32 unk0; // TODO: What is this?
    u8 unk4; // Map
    u8 unk5; // Cutscene index
    u8 unk6; // TODO: What is this?
    u8 unk7; // TODO: What is this?
} Struct80747708;

extern Struct80747708 D_global_asm_80747708[];

/*
void func_global_asm_8061B4E4(void) {
    if ((u32)(((((osGetTime() - D_global_asm_807F5CE0) * 64U))) / 3000U / 10000U) >= D_global_asm_80747708[D_global_asm_807F5D14].unk0) {
        func_global_asm_80712524(D_global_asm_80747708[D_global_asm_807F5D14].unk4, D_global_asm_80747708[D_global_asm_807F5D14].unk5);
        if (++D_global_asm_807F5D14 > 5) {
            D_global_asm_807F5CE0 = 0;
        }
    }
}
*/

void func_global_asm_8061B5C4(s16 playerIndex) {
    character_change_array[playerIndex].unk2D0 = character_change_array[playerIndex].unk2C4;
    character_change_array[playerIndex].unk2E9 = 0x18;
}

typedef struct {
    Actor *unk0;
    u8 unk4[0xF3 - 0x4];
    u8 unkF3;
} AAD_8061B610;

void func_global_asm_8061B610(Actor *arg0) {
    AAD_8061B610 *aaD;

    aaD = arg0->additional_actor_data;
    arg0->x_position = aaD->unk0->x_position;
    arg0->y_position = aaD->unk0->y_position + 170.0f;
    arg0->z_position = aaD->unk0->z_position;
    aaD->unkF3 = 7;
}

typedef struct {
    u8 unk0[0xF3 - 0x0];
    u8 unkF3;
} AAD_8061B650;

void func_global_asm_8061B650(Actor *arg0) {
    AAD_8061B650 *aaD = arg0->additional_actor_data;
    aaD->unkF3 = 9;
}

typedef struct {
    u8 unk0[0xB2 - 0x0];
    s16 unkB2;
} Struct8061B660;

void func_global_asm_8061B660(Struct8061B660 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    *arg1 += arg4 * func_global_asm_80612794(object_timer * arg6) * func_global_asm_80612794(arg0->unkB2 + 0x400);
    *arg3 += arg4 * func_global_asm_80612794(object_timer * arg6) * func_global_asm_80612790(arg0->unkB2 + 0x400);
    *arg2 += arg5 * func_global_asm_80612794(object_timer * arg7);
}

typedef struct {
    u8 unk0[0x90 - 0x0];
    f32 unk90;
    u8 unk94[0xFA - 0x94];
    s8 unkFA;
} Struct8061B7E0;

void func_global_asm_8061B7E0(Actor *arg0, Struct8061B7E0 *arg1, f32 x, f32 z) {
    f32 y;

    y = 99999.0f;
    arg1->unkFA = 0;
    func_global_asm_8066635C(arg0, x, y, z, &y);
    arg1->unkFA = func_global_asm_8066715C(&arg1->unk90);
}

void func_global_asm_8061B840(CameraPaad *arg0, s8 arg1) {
    arg0->unkF7 = arg1;
}

typedef struct {
    f32 unk0;
    s16 unk4;
    u8 unk6;
    s8 unk7;
} Struct807F94C0;

extern Struct807F94C0 D_global_asm_807F94C0[];
extern u8 D_global_asm_807F9510;

void func_global_asm_8061B84C(void) {
    s16 i;
    s16 j;
    Struct807F94C0 temp;

    for (i = 1; i < D_global_asm_807F9510; i++) {
        if (D_global_asm_807F94C0[i - 1].unk0 > 10000.0f) {
            D_global_asm_807F94C0[i - 1].unk6 = 0;
        }
        j = i;
        temp = D_global_asm_807F94C0[i];
        while (((j > 0) && (temp.unk0 < D_global_asm_807F94C0[j - 1].unk0)) || ((temp.unk0 == D_global_asm_807F94C0[j - 1].unk0) && (D_global_asm_807F94C0[j - 1].unk6 & 1))) {
            D_global_asm_807F94C0[j] = D_global_asm_807F94C0[j - 1];
            j--;
        }
        if (j != i) {
            D_global_asm_807F94C0[j] = temp;
        }
    }
}

#if 1 // NMDRAFT func_global_asm_8061B9B0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_8061B9B0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
u8 func_global_asm_8061B9B0(Actor *arg0, void *arg1, f32 arg2, f32 *arg3, f32 arg4, u8 arg5) {
    void *sp7C;
    f32 sp78;
    f32 sp74;
    u8 sp73;
    f32 sp6C;
    u8 sp6B;
    u8 sp6A;
    s16 sp64;
    s32 sp48;
    Struct807F94C0 *temp_v0_96;
    f32 temp_f0_103;
    f32 temp_f0_246;
    f32 temp_f0_266;
    f32 temp_f0_485;
    f32 temp_f12_104;
    f32 temp_f12_267;
    f32 temp_f2_109;
    f32 var_f12_154;
    f32 var_f2_239;
    f32 var_f4_480;
    f64 temp_f0_176;
    f64 temp_f2_276;
    f64 var_f2_183;
    f64 var_f6_165;
    s16 temp_a0_200;
    s16 temp_v1_130;
    s16 var_a0_93;
    s32 temp_t9_159;
    s32 temp_v1_305;
    s32 var_v1_458;
    u16 temp_v0_464;
    u8 temp_a1_97;
    u8 temp_v0_330;
    u8 temp_v0_492;
    u8 var_t0_57;
    void *var_t2_59;

    sp73 = 0;
    sp74 = -32768.0f;
    sp78 = 32767.0f;
    M2C_FIELD(arg1, u8 *, 0xFA) = 0U;
    sp6A = 0;
    sp7C = M2C_FIELD(arg1, void **, 0);
    var_t0_57 = sp6A;
    var_t2_59 = sp7C;
    if (func_global_asm_8066635C(arg0, arg2, sp78, arg4, &sp78) != 0) {
        func_global_asm_8061B84C();
        if ((D_global_asm_807F9510 == 1) || (*arg3 < D_global_asm_807F94C0->unk0)) {
            var_t0_57 = 1;
            sp6B = D_global_asm_807F94C0->unk6;
            sp78 = D_global_asm_807F94C0->unk0;
            sp64 = D_global_asm_807F94C0->unk4;
        } else {
            var_a0_93 = 0;
            if ((s32) D_global_asm_807F9510 > 0) {
loop_5:
                temp_v0_96 = &D_global_asm_807F94C0[var_a0_93];
                temp_a1_97 = temp_v0_96->unk6;
                if ((temp_a1_97 & 2) && ((temp_f0_103 = *arg3, temp_f12_104 = temp_v0_96->unk0, (temp_f0_103 < temp_f12_104)) || ((temp_f2_109 = M2C_FIELD(arg1, f32 *, 0xC), (temp_f2_109 != -32768.0f)) && (temp_f2_109 < temp_f0_103)))) {
                    sp74 = temp_f12_104;
                } else {
                    var_a0_93 += 1;
                    if (!(temp_a1_97 & 4) && (temp_a1_97 & 1)) {
                        temp_v1_130 = temp_v0_96->unk4;
                        if (temp_v1_130 >= 0x1F5) {
                            var_t0_57 = (var_t0_57 + 1) & 0xFF;
                            sp64 = temp_v1_130;
                            sp78 = temp_v0_96->unk0;
                        }
                    }
                    if (var_a0_93 < (s32) D_global_asm_807F9510) {
                        goto loop_5;
                    }
                }
                sp6B = temp_a1_97;
            }
        }
        var_f12_154 = 15.0f;
        if (current_map == MAP_FUNGI) {
            temp_t9_159 = object_timer - 0x3C;
            if ((u32) object_timer >= 0x3DU) {
                var_f6_165 = (f64) temp_t9_159;
                if (temp_t9_159 < 0) {
                    var_f6_165 += 4294967296.0;
                }
                temp_f0_176 = var_f6_165 * 0.01;
                if (temp_f0_176 > 1.0) {
                    var_f2_183 = 1.0;
                } else {
                    var_f2_183 = temp_f0_176;
                }
                var_f12_154 = (f32) ((f64) 15.0f + (10.0 * var_f2_183));
            }
        }
        if ((D_global_asm_807FBB64 & 8) && !(sp6B & 8)) {
            temp_a0_200 = sp64 + 0x800;
            sp48 = (s32) temp_a0_200;
            sp6A = var_t0_57;
            sp7C = var_t2_59;
            sp6C = var_f12_154;
            if (((func_global_asm_80612794(temp_a0_200) + 1.0f) * 100.0f) < var_f12_154) {
                goto block_29;
            }
            sp6A = var_t0_57;
            sp7C = var_t2_59;
            var_f2_239 = (func_global_asm_80612794(temp_a0_200) + 1.0f) * 100.0f;
        } else {
block_29:
            var_f2_239 = var_f12_154;
        }
        temp_f0_246 = M2C_FIELD(arg1, f32 *, 0x18);
        if (temp_f0_246 < var_f2_239) {
            M2C_FIELD(arg1, f32 *, 0x18) = var_f2_239;
        } else {
            M2C_FIELD(arg1, f32 *, 0x18) = (f32) ((f64) temp_f0_246 + ((f64) (var_f2_239 - temp_f0_246) * 0.05));
        }
        temp_f0_266 = *arg3;
        temp_f12_267 = sp78 + M2C_FIELD(arg1, f32 *, 0x18);
        if (temp_f0_266 < temp_f12_267) {
            temp_f2_276 = (f64) (sp78 - temp_f0_266);
            sp73 = 1;
            if ((temp_f2_276 < 35.0) || ((D_global_asm_807F9510 == 1) && (sp64 >= 0x1F5) && (temp_f2_276 < 80.0))) {
                *arg3 = temp_f12_267;
                M2C_FIELD(arg1, s32 *, 0xAC) = (s32) (M2C_FIELD(arg1, s32 *, 0xAC) | 0x800);
                sp73 = 2;
            } else {
                temp_v1_305 = M2C_FIELD(arg1, s32 *, 0xAC);
                if (!(temp_v1_305 & 0x82000) && (arg5 == 0) && !(D_global_asm_807FBB64 & 1) && (((M2C_FIELD(var_t2_59, f32 *, 0xC0) < -300.0f) && (M2C_FIELD(var_t2_59, u8 *, 0x154) != 0x59)) || (temp_v0_330 = M2C_FIELD(var_t2_59, u8 *, 0x154), (temp_v0_330 == 0x15)) || (temp_v0_330 == 0x16))) {
                    sp7C = var_t2_59;
                    sp6A = var_t0_57;
                    func_global_asm_80620628(arg0, -2.0f, (s16) (M2C_FIELD(arg1, s16 *, 0xB2) + 0x800), 0U);
                } else if ((D_global_asm_807FBB64 & 1) || ((s32) D_global_asm_807F9510 < 2) || (temp_v1_305 & 0x80000)) {
                    sp73 = 0;
                }
            }
        } else {
            M2C_FIELD(arg1, s32 *, 0xAC) = (s32) (M2C_FIELD(arg1, s32 *, 0xAC) & ~0x800);
        }
    } else if (!(D_global_asm_807FBB68 & 0x80)) {
        sp78 = 32767.0f;
    }
    sp6A = var_t0_57;
    sp7C = var_t2_59;
    M2C_FIELD(arg1, u8 *, 0xFA) = func_global_asm_8066715C(arg1 + 0x90);
    if (arg5 != 0) {
        M2C_FIELD(arg1, u16 *, 0xA) = (u16) M2C_FIELD(arg1, u16 *, 8);
        if ((sp74 != -32768.0f) && (sp78 < sp74)) {
            M2C_FIELD(arg1, u16 *, 8) = (u16) (u32) (sp74 - sp78);
        } else {
            M2C_FIELD(arg1, u16 *, 8) = 0U;
        }
        if (!(D_global_asm_807FBB68 & 0x20) && (M2C_FIELD(arg1, u8 *, 0xF5) == 0)) {
            var_v1_458 = 0xA;
            if (M2C_FIELD(var_t2_59, u8 *, 0x154) == 0x63) {
                var_v1_458 = 0x14;
            }
            temp_v0_464 = M2C_FIELD(arg1, u16 *, 8);
            if (temp_v0_464 != 0) {
                var_f4_480 = (f32) var_v1_458;
                if (var_v1_458 < 0) {
                    var_f4_480 += 4294967296.0f;
                }
                temp_f0_485 = (sp78 + (f32) temp_v0_464) - var_f4_480;
                if (temp_f0_485 < *arg3) {
                    *arg3 = temp_f0_485;
                }
            }
        }
        temp_v0_492 = M2C_FIELD(var_t2_59, u8 *, 0x154);
        if ((temp_v0_492 == 0x44) || (temp_v0_492 == 0x57) || (temp_v0_492 == 0x59)) {
            M2C_FIELD(arg1, f32 *, 0xC) = -32768.0f;
        } else {
            M2C_FIELD(arg1, f32 *, 0xC) = sp74;
        }
    }
    if ((arg5 != 0) && !(M2C_FIELD(arg1, s32 *, 0xAC) & 0x82000) && ((sp78 == 32767.0f) || ((D_global_asm_807F9510 == 1) && (var_t0_57 == 0)))) {
        M2C_FIELD(arg1, f32 *, 0xA0) = (f32) (M2C_FIELD(arg1, f32 *, 0xA0) - 10.0f);
        M2C_FIELD(arg1, s16 *, 0xB2) = (s16) M2C_FIELD(var_t2_59, s16 *, 0xE6);
    }
    return sp73;
}
#endif

typedef struct {
    u8 unk0[0xC - 0x0];
    f32 unkC;
    u8 unk10[0xA8 - 0x10];
    f32 unkA8;
    s32 unkAC;
    u8 unkB0[0xFB - 0xB0];
    u8 unkFB;
} AAD_8061C0FC;

void func_global_asm_8061C0FC(AAD_8061C0FC *arg0) {
    character_change_array[arg0->unkFB].unk2C4 = func_global_asm_80665E48(
        character_change_array[arg0->unkFB].look_at_eye_x,
        character_change_array[arg0->unkFB].look_at_eye_z,
        character_change_array[arg0->unkFB].look_at_at_x,
        character_change_array[arg0->unkFB].look_at_at_z
    );
    arg0->unkA8 = character_change_array[arg0->unkFB].unk2C4;
    switch (is_autowalking) {
        case 0:
            character_change_array[arg0->unkFB].unk2C8 = (arg0->unkA8 * 4096.0) / TWO_PI;
            break;
        case 2:
            func_global_asm_8060B55C(&character_change_array[arg0->unkFB].unk2C8);
            break;
        case 3:
            character_change_array[arg0->unkFB].unk2C8 = (arg0->unkA8 * 4096.0) / TWO_PI;
            break;
    }
    if (character_change_array[arg0->unkFB].unk2E9) {
        character_change_array[arg0->unkFB].unk2E9--;
    }
}

void func_global_asm_8061C2C4(Actor *arg0, s32 arg1) {
    s32 temp;
    temp = arg0->CaaD->unkAC | arg1;
    arg0->CaaD->unkAC = temp;
}

void func_global_asm_8061C2D8(Actor *camera, s32 arg1) {
    CameraPaad *aaD;

    aaD = camera->CaaD;
    aaD->unkAC &= ~arg1;
}

void func_global_asm_8061C2F0(Actor *camera, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, u8 arg7) {
    CameraPaad *aaD;

    aaD = camera->CaaD;
    if ((is_cutscene_active == 1) && (arg7 != 0)) {
        func_global_asm_8061D4E4(camera);
    }
    if ((is_cutscene_active != 1) || (arg7 != 0)) {
        aaD->unkAC |= 0x80000000;
    }
    aaD->unk20 = arg1;
    aaD->unk24 = arg2;
    aaD->unk28 = arg3;
    aaD->unk2C = arg4;
    aaD->unk30 = arg5;
    aaD->unk34 = arg6;
}

void func_global_asm_8061C39C(Actor *camera) {
    CameraPaad *aaD;

    aaD = camera->CaaD;
    character_change_array[aaD->unkFB].look_at_eye_x = aaD->unk20;
    character_change_array[aaD->unkFB].look_at_eye_y = aaD->unk24;
    character_change_array[aaD->unkFB].look_at_eye_z = aaD->unk28;
    character_change_array[aaD->unkFB].look_at_at_x = aaD->unk2C;
    character_change_array[aaD->unkFB].look_at_at_y = aaD->unk30;
    character_change_array[aaD->unkFB].look_at_at_z = aaD->unk34;
}

void func_global_asm_8061C458(Actor *camera, s32 arg1) {
    CameraPaad *aaD;

    aaD = camera->CaaD;
    aaD->unk48 = arg1;
}

typedef struct {
    Actor *unk0;
    Actor *unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    // s16 unk16 padding, appears to be unused
    f32 unk18;
} AAD_8061C464_unk44;

typedef struct {
    s32 *unk0;
    u8 unk4[0x44 - 0x4];
    AAD_8061C464_unk44 unk44; // This is really weird, the function below uses a pointer to the substruct
    u8 unk48[0xF3 - 0x60];
    u8 unkF3;
    u8 unkF4[0xFB - 0xF4];
    u8 unkFB;
} AAD_8061C464;

void func_global_asm_8061C464(Actor *arg0, Actor *arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, f32 argA) {
    AAD_8061C464 *aaD;
    AAD_8061C464_unk44 *aaD44;

    aaD = ((AAD_8061C464*)arg0->additional_actor_data);
    aaD44 = &aaD->unk44;
    if (arg1) {
        aaD44->unk0 = arg1;
        aaD44->unk4 = arg1;
        aaD44->unk8 = arg3;
        aaD44->unkA = arg4;
        aaD44->unkC = arg5;
        aaD44->unkE = arg6;
        aaD44->unk10 = arg7;
        aaD44->unk12 = arg8;
        aaD44->unk14 = arg9;
        aaD44->unk18 = argA;
        if (aaD->unkF3 == 3) {
            func_global_asm_806EAB44(gPlayerPointer, 0);
        }
        aaD->unkF3 = arg2;
    } else {
        func_global_asm_806224CC(arg0, aaD->unk0);
    }
}

void func_global_asm_8061C518(Actor *arg0, Actor *arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, f32 argA) {
    f32 sp3C;

    sp3C = arg1->animation_state->scale[1];
    if (is_cutscene_active == 1) {
        func_global_asm_8061D4E4(arg0);
    }
    D_global_asm_8076A0B3 = 0;
    D_global_asm_8076A0B1 |= 0x10;
    arg1->animation_state->scale[1] = 0.15f;
    func_global_asm_8061C6A8(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, argA);
    arg1->animation_state->scale[1] = sp3C;
    global_properties_bitfield &= ~1;
}

void func_global_asm_8061C600(Actor *arg0, Actor *arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, f32 argA) {
    if (is_cutscene_active == 1) {
        func_global_asm_8061D4E4(arg0);
    }
    D_global_asm_8076A0B3 = 0;
    D_global_asm_8076A0B1 |= 0x10;
    func_global_asm_8061C464(
        arg0,
        arg1,
        arg2,
        arg3,
        arg4,
        arg5,
        arg6,
        arg7,
        arg8,
        arg9,
        argA
    );
}

void func_global_asm_8061C6A8(Actor *arg0, Actor *arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, f32 arg10) {
    AAD_8061C464 *new_var3;
    Actor *new_var2;
    AAD_8061C464 *new_var;
    f32 scale;
    AAD_8061C464_unk44 *aaD44;
    AAD_8061C464 *aaD;

    new_var3 = arg0->additional_actor_data;
    new_var = new_var3;
    aaD = new_var;
    if (arg1 != NULL) {
        aaD44 = &aaD->unk44;
        new_var2 = arg1;

        // fake match
        if (0) {
        }

        scale = new_var2->animation_state->scale_y / 0.15;

        aaD44->unk0 = arg1;
        aaD44->unk4 = arg1;
        aaD44->unk8 = arg3;
        aaD44->unkA = arg4 * scale;
        aaD44->unkC = arg5;
        aaD44->unkE = arg6 * scale;
        aaD44->unk10 = arg7 * scale;
        aaD44->unk12 = arg8 * scale;
        aaD44->unk14 = arg9;
        aaD44->unk18 = arg10;
        if (aaD->unkF3 == 3) {
            func_global_asm_806EAB44(gPlayerPointer, 0);
        }
        aaD->unkF3 = arg2;
        global_properties_bitfield |= 0x2000;
        func_global_asm_8061B5C4(aaD->unkFB);
    } else {
        func_global_asm_806224CC(arg0, aaD->unk0);
    }
}

#if 1 // NMDRAFT func_global_asm_8061C804
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_8061C804.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s16 func_global_asm_8061C804(s16 arg0) {
    s16 spA6;
    u8 spA0;
    s16 sp9E;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    CutsceneBank_CamBank *var_a1_45;
    CutsceneBank_CamBank *var_a2_30;
    s16 temp_s1_85;
    s16 temp_v0_37;
    s16 var_s4_26;
    s32 var_s6_25;
    u16 var_s2_38;
    u8 temp_v1_56;
    void *temp_a0_55;

    spA6 = 0;
    var_s6_25 = 0;
    var_s4_26 = arg0;
    var_a2_30 = D_global_asm_807476FC->camera_bank;
    do {
        spA0 = 0;
        temp_v0_37 = var_a2_30[var_s4_26].point_count;
        var_s2_38 = 0;
        sp9E = temp_v0_37;
        if (temp_v0_37 > 0) {
            do {
                var_a1_45 = &var_a2_30[var_s4_26];
                temp_a0_55 = D_global_asm_807476FC->function_bank + (var_a1_45->point_array[var_s2_38] * 0x14);
                temp_v1_56 = M2C_FIELD(temp_a0_55, u8 *, 1);
                switch (temp_v1_56) {               /* irregular */
                case 6:
                case 14:
                    break;
                case 13:
                    if ((M2C_FIELD(temp_a0_55, s32 *, 4) & 0xFF) == 8) {
                        spA0 = 1;
                        var_s4_26 = (s16) ((u32) M2C_FIELD(temp_a0_55, u32 *, 8) >> 0x10);
                    }
                    break;
                default:
                    if (var_s6_25 == 0) {
                        temp_s1_85 = D_global_asm_807F5CE8->unk168;
                        var_s6_25 = 1;
                        sp94 = character_change_array->look_at_eye[0];
                        sp90 = character_change_array->look_at_eye[1];
                        sp8C = character_change_array->look_at_eye[2];
                        sp88 = character_change_array->look_at_at_x;
                        sp84 = character_change_array->look_at_at_y;
                        D_global_asm_807F5CFC = 1.0f;
                        D_global_asm_807F5D00 = 0.0f;
                        D_global_asm_807476F4 = var_s4_26;
                        D_global_asm_807F5CF0 = var_s2_38;
                        sp80 = character_change_array->look_at_at_z;
                        func_global_asm_8061D898();
                        func_global_asm_80622B24(D_global_asm_807F5D10, &sp94, &sp90, &sp8C, &sp88, &sp84, &sp80, D_global_asm_807F5CE8);
                        D_global_asm_807F5CF0 = 0;
                        D_global_asm_807476F4 = arg0;
                        D_global_asm_807F5D04 = (s16) (s32) sp94;
                        D_global_asm_807F5D06 = (s16) (s32) sp90;
                        D_global_asm_807F5D08 = (s16) (s32) sp8C;
                        D_global_asm_807F5D0A = func_global_asm_80665DE0(sp88, sp80, sp94, sp8C);
                        D_global_asm_807F5CF4 |= 0x20;
                        D_global_asm_807F5CEC = 0;
                        D_global_asm_807F5CE8->unk168 = temp_s1_85;
                        var_a2_30 = D_global_asm_807476FC->camera_bank;
                        var_a1_45 = &var_a2_30[var_s4_26];
                    }
                    spA6 += var_a1_45->length_array[var_s2_38];
                    break;
                }
                var_s2_38 = (u16) (s16) (var_s2_38 + 1);
            } while ((s32) var_s2_38 < sp9E);
        }
    } while (spA0 != 0);
    return spA6;
}
#endif

/*
s16 func_global_asm_8061C804(s16 arg0) {
    s16 spA6;
    u8 spA0;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    s16 temp_s1;
    s16 point_count;
    s16 i;
    s32 var_s4;
    CutsceneBank_CamBank * var_a2;
    s32 var_s6;
    CutsceneBank_FuncBank *temp_a0;
    CutsceneBank_CamBank *cam_bank;

    spA6 = 0;
    var_s6 = 0;
    var_s4 = arg0;
    var_a2 = D_global_asm_807476FC->camera_bank;
    do {
        spA0 = 0;
        point_count = D_global_asm_807476FC->camera_bank[var_s4].point_count;
        for (i = 0; i < point_count; i++) {
            cam_bank = &var_a2[var_s4];
            temp_a0 = &D_global_asm_807476FC->function_bank[cam_bank->point_array[i]];
            switch (temp_a0->command) {
            case 6:
            case 14:
                break;
            case 13:
                if ((temp_a0->params[0] & 0xFF) == 8) {
                    spA0 = 1;
                    var_s4 = temp_a0->params[1] >> 0x10;
                }
                break;
            default:
                if (!var_s6) {
                    temp_s1 = D_global_asm_807F5CE8->unk168;
                    var_s6 = 1;
                    sp94 = character_change_array->look_at_eye_x;
                    sp90 = character_change_array->look_at_eye_y;
                    sp8C = character_change_array->look_at_eye_z;
                    sp88 = character_change_array->look_at_at_x;
                    sp84 = character_change_array->look_at_at_y;
                    D_global_asm_807F5CFC = 1.0f;
                    D_global_asm_807F5D00 = 0.0f;
                    D_global_asm_807476F4 = var_s4;
                    D_global_asm_807F5CF0 = i;
                    sp80 = character_change_array->look_at_at_z;
                    func_global_asm_8061D898();
                    func_global_asm_80622B24(D_global_asm_807F5D10, &sp94, &sp90, &sp8C, &sp88, &sp84, &sp80, D_global_asm_807F5CE8);
                    D_global_asm_807F5CF0 = 0;
                    D_global_asm_807476F4 = arg0;
                    D_global_asm_807F5D04 = sp94;
                    D_global_asm_807F5D06 = sp90;
                    D_global_asm_807F5D08 = sp8C;
                    D_global_asm_807F5D0A = func_global_asm_80665DE0(sp88, sp80, sp94, sp8C);
                    D_global_asm_807F5CF4 |= 0x20;
                    D_global_asm_807F5CEC = 0;
                    D_global_asm_807F5CE8->unk168 = temp_s1;
                    cam_bank = &var_a2[var_s4];
                }
                spA6 += cam_bank[1].point_count;
                break;
            }
        }
    } while (spA0 != 0);
    return spA6;
}
*/

void func_global_asm_8061CAD8(void) {
    if (!(D_global_asm_807F5CF4 & 2)) {
        D_global_asm_807F5CF4 |= 0x40;
    } else {
        D_global_asm_807F5CF4 &= 0xFFFD;
    }
}

void func_global_asm_8061CB08(void) {
    if (D_global_asm_807F5CF4 & 0x40) {
        D_global_asm_807F5CF4 &= 0xFFBF;
    } else {
        D_global_asm_807F5CF4 |= 2;
    }
}

u8 func_global_asm_8061CB38(void) {
    return (D_global_asm_807F5CF4 & 0x40) != 0;
}

u8 func_global_asm_8061CB50(void) {
    return (is_cutscene_active == 1) || (D_global_asm_8076A0B1 & 0x10);
}

u8 func_global_asm_8061CB80(void) {
    return (D_global_asm_807F5CF4 & 4) != 0;
}

u8 func_global_asm_8061CB98(u8 arg0) {
    return (is_cutscene_active == 1) && (arg0 == D_global_asm_807476F8);
}

void func_global_asm_8061CBCC(void) {
    D_global_asm_807476F4 = D_global_asm_807476F8;
    D_global_asm_807F5CF0 = 0;
    func_global_asm_8061D898();
}

u8 func_global_asm_8061CC00(void) {
    if (D_global_asm_807F5D10->CaaD);
    return (D_global_asm_807F5D10->CaaD->unkF3 == 3) || (D_global_asm_807F5D10->CaaD->unkF3 == 0xB);
}

void func_global_asm_8061CC30(void) {
    D_global_asm_807476EC = 1;
}

// matches, needs properly defined data for D_global_asm_807476D0 and proper bss for D_global_asm_807F5CE0
#if !defined(NONMATCHING) || defined(NMOFF_playCutscene)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/playCutscene.s")
#else
// From Donkey-Kong-64-Recompiled, minus its cutscene-controller fix and callback.
s32 playCutscene(Actor *arg0, s16 arg1, u8 arg2) {
    u16 sp26;

    sp26 = 0;
    if ((is_cutscene_active == 1) && (D_global_asm_807F5CF4 & 0x80)) {
        return 0;
    }

    if ((arg2 & 4) && (current_map != MAP_TEST_MAP)) {
        D_global_asm_807476FC = &D_global_asm_807F5B10[1];
    } else {
        D_global_asm_807476FC = &D_global_asm_807F5B10[0];
    }


    if (spawnActor(ACTOR_CUTSCENE_CONTROLLER, 0)) {
        D_global_asm_807F5D0C = gLastSpawnedActor;
        gLastSpawnedActor->noclip_byte = 1;
    } else {
        return 0;
    }
    
    if ((!(arg2 & 4)) && (D_global_asm_807FBB64 & 1)) {
        func_boss_80029140(&arg1);
    }

    if (arg0 != NULL) {
        D_global_asm_807F5CE8 = arg0;
    } else {
        D_global_asm_807F5CE8 = character_change_array->playerPointer;
    }

    is_cutscene_active = 1;

    if (!(arg2 & 8)) {
        D_global_asm_8076A0B1 |= 0x10;
        D_global_asm_8076A0B3 = 0;
    }

    D_global_asm_807476D0 = osGetTime();
    D_global_asm_807476F4 = arg1;
    D_global_asm_807476F8 = arg1;
    D_global_asm_807F5CF4 = arg2;
    D_global_asm_807F5CFA = 0;
    D_global_asm_807476D8 = 0;
    D_global_asm_807476E4 = 0;
    D_global_asm_807F5CEC = 0;
    D_global_asm_807F5CF0 = 0;
    D_global_asm_807F5CF2 = 0;
    D_global_asm_807F5CEE = 0;
    D_global_asm_807476F0 = 0;
    D_global_asm_807F5CF6 = D_global_asm_80770DC9;
    global_properties_bitfield |= 0x2000;
    global_properties_bitfield &= ~0x1001;
    gPlayerPointer->unkB8 = 0.0f;
    if (current_character_index[0] == 7) {
        gPlayerPointer->y_velocity = 0.0f;
    }
    gPlayerPointer->object_properties_bitfield |= 0x400;
    extra_player_info_pointer->unk10 = 0;
    D_global_asm_807F5D10->x_rotation = 0;
    func_global_asm_80629174();
    if (D_global_asm_807476EC != 0) {
        sp26 = func_global_asm_8061C804(arg1);
    }
    D_global_asm_807476EC = 0;
    if ((arg1 == 0) && (current_map == MAP_DK_ISLES_DK_THEATRE)) {
        func_global_asm_806119F0(0x8E32B6F7U);
        D_global_asm_807F5CE0 = osGetTime();
        D_global_asm_807F5D14 = 0;
    } else if (!isIntroStoryPlaying()) {
        D_global_asm_807F5CE0 = 0;
    }
    return sp26;
}
#endif

/*
s32 playCutscene(Actor *arg0, s16 arg1, u8 arg2) {
    static OSTime D_global_asm_807476D0 = 0;
    u16 sp26;

    sp26 = 0;
    if ((is_cutscene_active == 1) && (D_global_asm_807F5CF4 & 0x80)) {
        return 0;
    }


    if ((arg2 & 4) && (current_map != MAP_TEST_MAP)) {
        D_global_asm_807476FC = &D_807F5B10[1];
    } else {
        D_global_asm_807476FC = &D_807F5B10[0];
    }

    if (spawnActor(ACTOR_CUTSCENE_CONTROLLER, 0)) {
        D_global_asm_807F5D0C = gLastSpawnedActor;
        gLastSpawnedActor->noclip_byte = 1;
    } else {
        return 0;
    }

    if ((!(arg2 & 4)) && (D_global_asm_807FBB64 & 1)) {
        func_boss_80029140(&arg1);
    }

    if (arg0 != NULL) {
        D_global_asm_807F5CE8 = arg0;
    } else {
        D_global_asm_807F5CE8 = character_change_array->playerPointer;
    }

    is_cutscene_active = 1;

    if (!(arg2 & 8)) {
        D_global_asm_8076A0B1 |= 0x10;
        D_global_asm_8076A0B3 = 0;
    }

    D_global_asm_807476D0 = osGetTime();
    D_global_asm_807476F4 = arg1;
    D_global_asm_807476F8 = arg1;
    D_global_asm_807F5CF4 = arg2;
    D_global_asm_807F5CFA = 0;
    D_global_asm_807476D8 = 0;
    D_global_asm_807476E4 = 0;
    D_global_asm_807F5CEC = 0;
    D_global_asm_807F5CF0 = 0;
    D_global_asm_807F5CF2 = 0;
    D_global_asm_807F5CEE = 0;
    D_global_asm_807476F0 = 0;
    D_global_asm_807F5CF6 = D_global_asm_80770DC9;
    global_properties_bitfield |= 0x2000;
    global_properties_bitfield &= ~0x1001;
    gPlayerPointer->unkB8 = 0.0f;
    if (*current_character_index == 7) {
        gPlayerPointer->y_velocity = 0.0f;
    }
    gPlayerPointer->object_properties_bitfield |= 0x400;
    extra_player_info_pointer->unk10 = 0;
    D_global_asm_807F5D10->x_rotation = 0;
    func_global_asm_80629174();
    if (D_global_asm_807476EC != 0) {
        sp26 = func_global_asm_8061C804(arg1);
    }
    D_global_asm_807476EC = 0;
    if ((arg1 == 0) && (current_map == MAP_DK_ISLES_DK_THEATRE)) {
        func_global_asm_806119F0(0x8E32B6F7U);
        D_global_asm_807F5CE0 = osGetTime();
        D_global_asm_807F5D14 = 0;
    } else if (!isIntroStoryPlaying()) {
        D_global_asm_807F5CE0 = 0;
    }
    return sp26;
}
*/

void func_global_asm_8061CF24(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3) {
    if (D_global_asm_807F5CF4 & 0x20) {
        *arg0 = D_global_asm_807F5D04;
        *arg1 = D_global_asm_807F5D06;
        *arg2 = D_global_asm_807F5D08;
        *arg3 = D_global_asm_807F5D0A;
        D_global_asm_807F5CF4 &= 0xFFDF;
    }
}

void func_global_asm_8061CF80(s16 arg0) {
    D_global_asm_807F5CEE = arg0;
}

void func_global_asm_8061CF90(Actor *arg0, s16 arg1) {
    if (arg0 != NULL) {
        D_global_asm_807F5CE8 = arg0;
    } else {
        D_global_asm_807F5CE8 = character_change_array->playerPointer;
    }
    D_global_asm_807F5CFA = arg1;
}

typedef struct {
    Actor *unk0;
    Actor *unk4;
    u8 unk8[0xAC - 0x8];
    s32 unkAC;
} AAD_8061CFCC;

void func_global_asm_8061CFCC(Actor *arg0) {
    AAD_8061CFCC *aaD;

    aaD = D_global_asm_807F5D10->additional_actor_data;
    if (arg0 == D_global_asm_807F5CE8) {
        func_global_asm_8061CF90(NULL, 0);
    }
    if (arg0 == aaD->unk4) {
        aaD->unk4 = NULL;
        aaD->unkAC &= 0xFFFEFFFB;
    }
    if (arg0 == aaD->unk0) {
        aaD->unk0 = gPlayerPointer;
    }
}

void func_global_asm_8061D058(void) {

}

// TODO: Which struct is this?
typedef struct {
    Actor *unk0;
    u8 unk4[0x6C - 0x4];
    f32 unk6C;
    f32 unk70;
    u8 unk74[0xAC - 0x74];
    s32 unkAC;
    u8 unkB0[0xDC - 0xB0];
    f32 unkDC;
} Struct_8061D060_arg0;

void func_global_asm_8061D060(Struct_8061D060_arg0 *arg0) {
    f32 yPosition;
    Actor *actor;

    actor = arg0->unk0;
    if (actor->floor != arg0->unk70) {
        if (arg0->unkAC & 0x100) {
            yPosition = actor->y_position;
            arg0->unk6C = yPosition;
            arg0->unk70 = yPosition;
            global_properties_bitfield |= 0x2000;
        } else if (actor->control_state == 0x59) {
            arg0->unk70 = actor->unkA8;
        } else {
            arg0->unk70 = actor->floor;
        }
    }
    switch (actor->control_state) {
        // TODO: Document control states
        case 0x0:
        case 0x15:
        case 0x16:
        case 0x1E:
        case 0x20:
        case 0x22:
        case 0x2A:
        case 0x31:
        case 0x35:
        case 0x59:
        case 0x5B:
        case 0x5C:
        case 0x63:
        case 0x6E:
            arg0->unk6C = arg0->unkDC;
            break;
        case 0x17:
        case 0x19:
        case 0x1C:
        case 0x1D:
        case 0x29:
        case 0x3E:
        case 0x41:
        case 0x4C:
        case 0x61:
            if (arg0->unk70 < arg0->unk6C) {
                if ((actor->unk9C - actor->y_position) > 50.0f) {
                    arg0->unk6C = arg0->unk6C + ((arg0->unk70 - arg0->unk6C) * 0.3);
                }
            }
            break;
        case 0x44:
        case 0x52:
        case 0x53:
        case 0x54:
            arg0->unk6C = arg0->unk70;
            break;
        default:
            if (arg0->unk70 < arg0->unk6C) {
                arg0->unk6C = arg0->unk6C + ((arg0->unk70 - arg0->unk6C) * 0.3);
            }
            break;
    }
    if (arg0->unk6C <= arg0->unk70) {
        arg0->unk6C = arg0->unk6C + ((arg0->unk70 - arg0->unk6C) * 0.8);
    }
}

void func_global_asm_8061D1FC(Actor* arg0) {
    CameraPaad* CaaD;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f14;

    CaaD = arg0->CaaD;
    temp_f2 = D_global_asm_807FD610[CaaD->unkFB].unk2F * 0.5;
    if (!(CaaD->unkAC & 0x2000) && !(D_global_asm_807FBB64 & 0x40)) {
        if ((CaaD->unk8) && ((s32) CaaD->unk8 < 0x9B) && (CaaD->unkEF)) {
            if (( CaaD->unkA == 0) || ((s32)  CaaD->unkA >= 0x9B)) {
                CaaD->unkF0 = CaaD->unkEE;
            }
            func_global_asm_8062217C(arg0, 1);
            CaaD->unkAC |= 8;
        } else {
            if ((CaaD->unkA) && ((s32) CaaD->unkA < 0x9B)) {
                if (CaaD->unkEF) {
                    if ((CaaD->unkF0) && (CaaD->unkEF != CaaD->unkF0)) {
                        func_global_asm_8062217C(arg0, CaaD->unkF0);
                    }
                    CaaD->unkAC &= ~8;
                }
            }
        }
    }
    if (temp_f2 > 20.0f) {
        var_f14 = temp_f2;
    } else {
        if (temp_f2 < -20.0f) {
            var_f0 = temp_f2;
        } else {
            var_f0 = 0.0f;
        }
        var_f14 = var_f0;
    }
    CaaD->unk98 = ((var_f14 - CaaD->unk98) * 0.05) + CaaD->unk98;
    CaaD->unkA0 += ((CaaD->unkA4 - CaaD->unkA0) * 0.2);
    if (CaaD->unkAC & 0x10) {
        arg0->distance_from_floor += ((300.0f - arg0->distance_from_floor) * 0.2);
    } else {
        arg0->distance_from_floor += ((CaaD->unkB8 - arg0->distance_from_floor) * 0.2);
    }
    if ((CaaD->unkB0) && (CaaD->unkF3 != 2)) {
        if (CaaD->unkB0 > 0) {
            CaaD->unkB2 += 0x66;
            CaaD->unkB0 -= 9;
            if (CaaD->unkB0 < 0) {
                CaaD->unkB0 = 0;
            }
        } else {
            CaaD->unkB2 -= 0x66;
            CaaD->unkB0 += 9;
            if (CaaD->unkB0 > 0) {
                CaaD->unkB0 = 0;
            }
        }
    } else if (CaaD->unkF3 == 2) {
        CaaD->unkB0 = 0;
        CaaD->unkF1 = 0;
    }
}

// Matched but needs .data migrated for D_global_asm_807476C8 to be marked static.
// https://decomp.me/scratch/olW4u
#if 1 // NMDRAFT func_global_asm_8061D4E4
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_8061D4E4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s32 D_global_asm_807476CC;

void func_global_asm_8061D4E4(Actor *arg0) {
    void *sp1C;
    void *temp_v0_9;

    temp_v0_9 = arg0->AAD_as_array[0];
    if (is_cutscene_active == 1) {
        if (D_global_asm_807F5CF4 & 4) {
            D_global_asm_807476FC = D_global_asm_807F5B10;
        }
        sp1C = temp_v0_9;
        func_global_asm_80602488(0U);
        is_cutscene_active = 0;
        D_global_asm_8076A0B1 &= 0xFFEF;
        if (!(D_global_asm_807F5CF4 & 8)) {
            D_global_asm_8076A0B3 = 0xFF;
        }
        sp1C = temp_v0_9;
        deleteActor(D_global_asm_807F5D0C);
        global_properties_bitfield |= 0x1000;
        M2C_FIELD(temp_v0_9, s32 *, 0xAC) = (s32) (M2C_FIELD(temp_v0_9, s32 *, 0xAC) | 0x40000);
        M2C_FIELD(temp_v0_9, f32 *, 0xC) = -32768.0f;
        if (D_global_asm_807F5CF4 & 1) {
            global_properties_bitfield |= 0x2000;
            sp1C = temp_v0_9;
            func_global_asm_8061B5C4((s16) M2C_FIELD(temp_v0_9, u8 *, 0xFB));
        }
        character_change_array[M2C_FIELD(temp_v0_9, u8 *, 0xFB)].fov_y = 45.0f;
        arg0->x_rotation = 0;
        D_global_asm_80770DC9 = D_global_asm_807F5CF6;
        D_global_asm_8076A068 += 0x1869F;
        func_global_asm_80600C68();
        D_global_asm_8076A068 += 0xFFFE7961;
        D_global_asm_807F5CF4 = 0;
        D_global_asm_807476CC = 0;
        D_global_asm_807476CC = 0;
        gPlayerPointer->object_properties_bitfield &= ~0x400;
    }
}
#endif

extern OSTime D_global_asm_807476C8; // TODO: Not 100% on datatype, needs to be static and initialized to 0.
extern s32 D_global_asm_8076A068;

typedef struct {
    u8 unk0[0xC - 0x0];
    f32 unkC;
    u8 unk[0xAC - 0x10];
    s32 unkAC;
    u8 unkB0[0xFB - 0xB0];
    u8 unkFB;
} AAD_8061D4E4;

/*
void func_global_asm_8061D4E4(Actor *arg0) {
    AAD_8061D4E4 *aaD;

    aaD = arg0->additional_actor_data;
    if (is_cutscene_active == 1) {
        if (D_global_asm_807F5CF4 & 4) {
            D_global_asm_807476FC = &D_global_asm_807F5B10;
        }
        func_global_asm_80602488(0);
        is_cutscene_active = 0;
        D_global_asm_8076A0B1 &= 0xFFEF;
        if (!(D_global_asm_807F5CF4 & 8)) {
            D_global_asm_8076A0B3 = 0xFF;
        }
        deleteActor(D_global_asm_807F5D0C);
        global_properties_bitfield |= 0x1000;
        aaD->unkAC |= 0x40000;
        aaD->unkC = -32768.0f;
        if (D_global_asm_807F5CF4 & 1) {
            global_properties_bitfield |= 0x2000;
            func_global_asm_8061B5C4(aaD->unkFB);
        }
        character_change_array[aaD->unkFB].fov_y = 45.0f;
        arg0->x_rotation = 0;
        D_global_asm_80770DC9 = D_global_asm_807F5CF6;
        D_global_asm_8076A068 += 0x1869F;
        func_global_asm_80600C68();
        D_global_asm_8076A068 += 0xFFFE7961;
        D_global_asm_807F5CF4 = 0;
        D_global_asm_807476C8 = 0;
        gPlayerPointer->object_properties_bitfield &= ~0x400;
    }
}
*/

extern f32 D_global_asm_807476A8;
extern f32 D_global_asm_807476AC;
extern f32 D_global_asm_807476B0;

// TODO: Which struct is this?
typedef struct {
    Actor *unk0;
    u8 unk4[0x6C - 0x4];
    f32 unk6C;
    u8 unk70[0x84 - 0x70];
    f32 unk84;
    f32 unk88;
    f32 unk8C;
    u8 unk90[0x94 - 0x90];
    f32 unk94;
} Struct_8061D6A8_arg0;

// TODO: Yuk, clean up stack and temp vars
void func_global_asm_8061D6A8(Struct_8061D6A8_arg0 *arg0) {
    f32 dZ2;
    f32 dZ3;
    f32 dX2;
    f32 sp40; // 40
    f32 sp3C; // 3C
    f32 sp38; // 38
    f32 dX3;
    s32 pad3;
    s32 pad5;
    f32 z;
    f32 x; // 24
    f32 temp_f0_2;
    f32 var_f2;
    Actor *actor;
    f32 temp_f14;
    f32 temp_f18;
    f32 temp_f2_2;

    actor = arg0->unk0;
    D_global_asm_807476A8 = sqrtf(SQ(arg0->unk8C - actor->z_position) + SQ(arg0->unk84 - actor->x_position));
    sp38 = func_global_asm_80612794(actor->y_rotation);
    sp3C = func_global_asm_80612794(actor->y_rotation);
    sp40 = func_global_asm_80612790(actor->y_rotation);
    temp_f0_2 = func_global_asm_80612790(actor->y_rotation);
    temp_f2_2 = arg0->unk94;
    temp_f14 = arg0->unk8C;
    z = actor->z_position;
    temp_f18 = arg0->unk84;
    x = actor->x_position;
    D_global_asm_807476AC = sqrtf(((temp_f14 - ((temp_f0_2 * temp_f2_2) + z)) * (temp_f14 - (z + (temp_f2_2 * sp40)))) + ((temp_f18 - (x + (temp_f2_2 * sp3C))) * (temp_f18 - (x + (temp_f2_2 * sp38)))));
    dZ2 = arg0->unk0->z_position - arg0->unk8C;
    dX2 = actor->x_position - arg0->unk84;
    D_global_asm_807476B0 = func_global_asm_80611BB4(actor->y_position - arg0->unk88, sqrtf(SQ(dZ2) + SQ(dX2)));
    dZ3 = actor->z_position - arg0->unk8C;
    dX3 = actor->x_position - arg0->unk84;
    var_f2 = func_global_asm_80611BB4(arg0->unk6C - arg0->unk88, sqrtf(SQ(dZ3) + SQ(dX3)));
    if (D_global_asm_807476B0 > MATH_PI_F) {
        D_global_asm_807476B0 -= MATH_PI_F;
    } else {
        D_global_asm_807476B0 += MATH_PI_F;
    }
    if (var_f2 > MATH_PI_F) {
        var_f2 = var_f2 - MATH_PI_F;
    } else {
        var_f2 = var_f2 + MATH_PI_F;
    }
    D_global_asm_807476B0 -= var_f2;
}

void func_global_asm_8061D898(void) {
    D_global_asm_807F5D0C->unk168 = 0;
    D_global_asm_807F5D0C->unk160 = 0.0;
    D_global_asm_807F5CF2 = D_global_asm_807476FC->camera_bank[D_global_asm_807476F4].point_array[D_global_asm_807F5CF0];
    D_global_asm_807F5CEC = D_global_asm_807476FC->camera_bank[D_global_asm_807476F4].length_array[D_global_asm_807F5CF0];
    func_global_asm_806F3DB0();
}

void func_global_asm_8061D934(u8 arg0) {
    D_global_asm_807476F4 = arg0;
    D_global_asm_807F5CF0 = 0;
    func_global_asm_8061D898();
}

extern u16 D_global_asm_807F5CF8;

void func_global_asm_8061D968(u8 arg0, u8 arg1) {
    if (D_global_asm_807476D8) {
        if (--D_global_asm_807476D8) {
            D_global_asm_807F5CF0 = D_global_asm_807F5CF8;
            func_global_asm_8061D898();
        }
    } else {
        D_global_asm_807476D8 = arg1;
        D_global_asm_807F5CF8 = arg0;
        D_global_asm_807F5CF0 = arg0;
        func_global_asm_8061D898();
    }
}

void func_global_asm_8061D9EC(s32 arg0, s32 arg1, s32 arg2) {
    loading_zone_transition_type = 0;
    loading_zone_transition_speed = -0.8f;
}

void func_global_asm_8061DA14(s32 arg0, s32 arg1, s32 arg2) {
    D_global_asm_8076A0B1 |= 0x40;
    loading_zone_transition_type = 0;
    loading_zone_transition_speed = 0.8f;
    func_global_asm_8060098C(&func_global_asm_8061D9EC, 0x8000003C, 0, 0, 0);
}

void func_global_asm_8061DA84(s32 arg0, s32 arg1, s32 arg2) {
    func_global_asm_8061CB08();
}

void func_global_asm_8061DAAC(s16 arg0, s16 arg1, u16 arg2) {
    D_global_asm_807476E4 = arg2;
    D_global_asm_807476E8 = arg2;
    D_global_asm_807476DC = (arg0 << 0xC) / 360;
    D_global_asm_807476E0 = (arg1 << 0xC) / 360;
}

void func_global_asm_80620628(Actor *, f32, s16, u8);

typedef struct {
    Actor *unk0;
    u8 unk4[0xAC - 0x4];
    s32 unkAC;
    u8 unkB0[0xF3 - 0xB0];
    u8 unkF3;
    u8 unkF4;
    u8 unkF5;
    u8 unkF6;
} AAD_8061DB64;

void func_global_asm_8061DB64(Actor *arg0) {
    AAD_8061DB64 *aaD;

    aaD = arg0->additional_actor_data;
    func_global_asm_80620628(arg0, -1.0f, aaD->unk0->y_rotation, 0);
    aaD->unkF5 = 0xF;
    aaD->unkF6 = 0xF;
    global_properties_bitfield &= ~0x2000;
    aaD->unkAC &= 0xFFEFFFFF;
}

// jumptable, rodata
typedef struct {
    u8 unk0[0xC0 - 0x0];
    s32 unkC0;
    u8 unkC4[0xF2 - 0xC4];
    u8 unkF2;
} Struct8061EDA0;

typedef struct {
    u8 unk0[0xE8 - 0x0];
    s16 unkE8;
    s16 unkEA;
} AAD_8061F164;

void func_global_asm_8061EDA0(Struct8061EDA0 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4, u8 arg5);
void func_global_asm_8061F164(AAD_8061F164 *aaD, s16 arg1);
void func_global_asm_80622334(Actor*, s16);
void func_global_asm_80627490(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8061DBD4)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_8061DBD4.s")
#else
extern s16 D_global_asm_807F5CD0;
extern f32 D_global_asm_807476A4;
// From Donkey-Kong-64-Recompiled, minus its interpolation lockdowns.
void func_global_asm_80627F04(s32 arg0, s32 arg1, s32 arg2);

// View of CutsceneBank_FuncBank.params as either one s32 or two u16s.
typedef union FuncBank_value {
    s32 vals32;
    struct {
        u16 valu16_0;
        u16 valu16_1;
    } h;
} FuncBank_value;

void func_global_asm_8061DBD4(Actor* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4, f32* arg5, f32* arg6, f32* arg7, f32* arg8, f32* arg9) {
    CameraPaad* AAD;
    OSTime temp_v0_9;
    Actor* temp_v0; // 94
    f32 temp_f0;
    f64 var_f0;
    f32 temp_f14_5;
    FuncBank_value *params;
    f32 sp84, sp80;
    s32 var_s1;
    u16 temp_t0;
    f32 temp_f20;

    AAD = arg0->AAD_as_array[0];
    temp_v0 = AAD->unk0;
    D_global_asm_807F5CD0 = (s16) (s32) (temp_v0->unkAC - temp_v0->floor);
    AAD->unk9E = func_global_asm_806CC190(AAD->unk9E, temp_v0->y_rotation, 4.0f);
    if ((temp_v0->object_properties_bitfield & 0x200) && !(AAD->unkAC & 0x100)) {
        getBonePosition(temp_v0, 8, &AAD->unkD8.x, &AAD->unkD8.y, &AAD->unkD8.z);
    } else {
        AAD->unkD8.x = temp_v0->position.f[0];
        AAD->unkD8.y = temp_v0->position.f[1];
        AAD->unkD8.z = temp_v0->position.f[2];
    }
    temp_f0 = sqrtf(
        SQ(temp_v0->position.f[0] - AAD->unkCC.x) +
        SQ(temp_v0->position.f[1] - AAD->unkCC.y) +
        SQ(temp_v0->position.f[2] - AAD->unkCC.z) 
    );
    AAD->unk10 = (temp_f0 * 40.0f) * (D_global_asm_80744478 * 0.5);
    if (AAD->unkF1 != 0) {
        AAD->unkF1--;
    }
    if (AAD->unkF5 != 0) {
        AAD->unkF5--;
    }
    if (AAD->unkF6 != 0) {
        AAD->unkF6--;
    }
    if (AAD->unkF7 != 0) {
        AAD->unkF7--;
    }
    func_global_asm_8061D060(AAD);
    func_global_asm_8061D1FC(arg0);
    arg0->z_rotation = func_global_asm_806CC190(arg0->z_rotation, temp_v0->z_rotation, 20.0f);
    func_global_asm_8061C0FC(AAD);
    switch (is_cutscene_active) {
        case 0:
            if ((AAD->unkAC & 0x100) == 0) {
                if (loading_zone_transition_speed > 0.0f) {
                    if (!gameIsInDKTVMode()) {
                        return;
                    }
                }
                if (AAD->unkF3 == 9) {
                    return;
                } else if ((temp_v0->control_state == 0x54) && (temp_v0->control_state_progress < 3)) {
                    return;
                } else if ((temp_v0->control_state == 0x52) && (temp_v0->control_state_progress < 8))  {
                    return;
                } else if ((temp_v0->control_state == 0x53) && (temp_v0->control_state_progress < 3))  {
                    return;
                } else {
                    if (temp_v0->control_state == 0x42) {
                        if ((extra_player_info_pointer->unkBC != 0x11) && (extra_player_info_pointer->unkBC != 0x60) && (extra_player_info_pointer->unkBC != 0x49)) {
                            return;
                        }
                    }
                    if (temp_v0->control_state == 0x43) {
                        return;
                    }
                }
            }
            func_global_asm_8061D6A8(AAD);
            if (AAD->unkAC & 0x80000000) {
                func_global_asm_8061C39C(arg0);
            } else {
                func_global_asm_80622B24(arg0, arg0->position.f, &arg0->position.f[1], &arg0->position.f[2], &AAD->unk78, &AAD->unk7C, &AAD->unk80, temp_v0);
                if ((global_properties_bitfield & 0x2000) || (AAD->unkAC & 0x100000)) {
                    if (AAD->unkAC & 0x100000) {
                        temp_f0 = AAD->unk38;
                        AAD->unkAC &= ~0x00100000;
                        arg0->position.f[0] = temp_f0;
                        *arg1 = temp_f0;
                        AAD->unk84 = temp_f0;
                        temp_f0 = AAD->unk3C;
                        arg0->position.f[1] = temp_f0;
                        *arg2 = temp_f0;
                        AAD->unk88 = temp_f0;
                        temp_f0 = AAD->unk40;
                        arg0->position.f[2] = temp_f0;
                        *arg3 = temp_f0;
                        AAD->unk8C = temp_f0;
                        func_global_asm_80602498();
                    } else {
                        *arg1 = arg0->position.f[0];
                        AAD->unk84 = arg0->position.f[0];
                        temp_f14_5 = arg0->position.f[1];
                        *arg2 = temp_f14_5;
                        AAD->unk88 = temp_f14_5;
                        temp_f14_5 = arg0->position.f[2];
                        *arg3 = temp_f14_5;
                        AAD->unk8C = temp_f14_5;
                    }
                    *arg4 = AAD->unk78;
                    *arg5 = AAD->unk7C;
                    *arg6 = AAD->unk80;
                    global_properties_bitfield ^= 0x2000;
                } else {
                    func_global_asm_80625320(arg0, arg1, arg2, arg3, arg4, arg5, arg6);
                }
            }
            break;
        case 1:
            temp_v0_9 = osGetTime();
            D_global_asm_807476C8 = temp_v0_9 - D_global_asm_807476D0;
            D_global_asm_807476D0 = temp_v0_9;
            if (func_global_asm_8061B4B0()) {
                func_global_asm_8061B4E4();
            }
            func_global_asm_8061B7E0(arg0, AAD, *arg1, *arg3);
            if (D_global_asm_807F5CF4 & 0x40) {
                func_global_asm_8061B660(AAD, arg1, arg2, arg3, 0.2f, 0.1f, 50.0f, 40.0f);
            } else {
                if (D_global_asm_807476E4 != 0) {
                    D_global_asm_807476E4--;
                    arg0->x_rotation = D_global_asm_807476E0 + ((f32) (D_global_asm_807476DC - D_global_asm_807476E0) * ((f32) D_global_asm_807476E4 / (f32) D_global_asm_807476E8));
                }
                D_global_asm_807476F0++;
                do {
                    var_s1 = 0;
                    if (D_global_asm_807F5CEC == 0) {
                        func_global_asm_8061D898();
                        D_global_asm_807F5CF0++;
                        if (D_global_asm_807476FC->camera_bank[D_global_asm_807476F4].point_count < D_global_asm_807F5CF0) {
                            if (D_global_asm_807F5CF4 & 0x10) {
                                if ((gPlayerPointer->unk6A & 0x100) == 0) {
                                    gPlayerPointer->unk6A |= 0x100;
                                }
                            } else {
                                func_global_asm_8061D4E4(arg0);
                            }
                        } else {
                            temp_t0 = D_global_asm_807476FC->camera_bank[D_global_asm_807476F4].length_array[D_global_asm_807F5CF0 - 1];
                            params = (FuncBank_value *)&D_global_asm_807476FC->function_bank[D_global_asm_807F5CF2].params[0];
                            switch (D_global_asm_807476FC->function_bank[D_global_asm_807F5CF2].command) {
                                case 10:
                                case 15:
                                case 16:
                                case 17:
                                    global_properties_bitfield |= 0x2000;
                                    break;
                                case 12:
                                    playSong(params[0].h.valu16_0, 1.0f);
                                    if (D_global_asm_807F5CEC == 0) {
                                        func_global_asm_8061D898();
                                        D_global_asm_807F5CEC = 0;
                                        var_s1 = TRUE;
                                    }
                                    break;
                                case 11:
                                    if (D_global_asm_807F5CF4 & 4) {
                                        D_global_asm_807476FC = &D_global_asm_807F5B10[0];
                                    }
                                    func_global_asm_8061D4E4(arg0);
                                    AAD->unkAC &= ~0x40000;
                                    if ((AAD->unkF3 != 0xB) && (AAD->unkF3 != 3)) {
                                        temp_f14_5 = gPlayerPointer->position.f[1];
                                        AAD->unk70 = temp_f14_5;
                                        AAD->unk6C = temp_f14_5;
                                        AAD->unkA0 = sqrtf(SQ(*arg3 - gPlayerPointer->position.f[2]) + SQ(*arg1 - gPlayerPointer->position.f[0]));
                                        AAD->unkA4 = AAD->unkA0;
                                        AAD->unkB2 = func_global_asm_80665DE0(gPlayerPointer->position.f[0], gPlayerPointer->position.f[2], *arg1, *arg3);
                                        temp_f14_5 = *arg2 - gPlayerPointer->position.f[1];
                                        AAD->unkB8 = temp_f14_5;
                                        arg0->distance_from_floor = temp_f14_5;
                                        AAD->unk84 = *arg1;
                                        AAD->unk88 = *arg2;
                                        AAD->unk8C = *arg3;
                                        *arg4 = ((*arg4 - *arg1) * 0.1) + *arg1;
                                        *arg5 = ((*arg5 - *arg2) * 0.1) + *arg2;
                                        *arg6 = ((*arg6 - *arg3) * 0.1) + *arg3;
                                        AAD->unk78 = *arg4;
                                        AAD->unk7C = *arg5;
                                        AAD->unk80 = *arg6;
                                        if (D_global_asm_807FBB64 & 1) {
                                            func_global_asm_8062217C(arg0, 2);
                                        } else {
                                            func_global_asm_80622334(arg0, (s16) (s32) AAD->unkA0);
                                        }
                                        AAD->unk94 = AAD->unkA0 / 3.0;
                                        func_global_asm_8061F164(AAD, 0x1E);
                                        AAD->unkF3 = 1U;
                                        global_properties_bitfield &= ~0x2000;
                                        func_global_asm_8061D6A8(AAD);
                                    }
                                    break;
                                case 14:
                                    func_global_asm_8060098C(func_global_asm_8061DA14,
                                        temp_t0 + 0x80000000, 0, 0, 0);
                                    func_global_asm_8061D898();
                                    D_global_asm_807F5CEC = 0;
                                    var_s1 = TRUE;
                                    break;
                                case 13:
                                    if (temp_t0) {
                                        func_global_asm_8060098C(func_global_asm_80627F04,
                                            temp_t0 + 0x80000000,
                                            params[0].vals32,
                                            params[1].vals32,
                                            params[2].vals32);
                                    } else {
                                        func_global_asm_80627F04(
                                            params[0].vals32,
                                            params[1].vals32,
                                            params[2].vals32);
                                    }
                                    func_global_asm_8061D898();
                                    D_global_asm_807F5CEC = 0;
                                    var_s1 = TRUE;
                                    break;
                                case 6:
                                    D_global_asm_807F5CEE = temp_t0;
                                    func_global_asm_8061D898();
                                    D_global_asm_807F5CEC = 0;
                                    var_s1 = TRUE;
                                    break;
                                case 4:
                                case 5:
                                    break;                            
                            }
                        }
                    }
                } while (var_s1);
                if (is_cutscene_active) {
                    D_global_asm_807F5CFC = D_global_asm_807476FC->camera_bank[D_global_asm_807476F4].length_array[D_global_asm_807F5CF0 - 1];
                    if (D_global_asm_807F5CFC != 1.0f) {
                        D_global_asm_807F5D00 = (D_global_asm_807F5CEC - 1) / (D_global_asm_807F5CFC - 1.0f);
                    } else {
                        D_global_asm_807F5D00 = 0.0f;
                    }
                    if (D_global_asm_807F5CEC > 0) {
                        D_global_asm_807F5CEC--;
                    }
                    switch (D_global_asm_807476FC->function_bank[D_global_asm_807F5CF2].command) {
                        case 8:
                        case 12:
                            break;
                        case 4:
                        case 5:
                            D_global_asm_807F5D0C->position.f[0] = D_global_asm_807F5CE8->position.f[0];
                            D_global_asm_807F5D0C->position.f[1] = D_global_asm_807F5CE8->position.f[1];
                            D_global_asm_807F5D0C->position.f[2] = D_global_asm_807F5CE8->position.f[2];
                            D_global_asm_807F5D0C->unk15E = MIN(0x14, D_global_asm_807F5CE8->unk15E);
                            D_global_asm_807F5D0C->y_rotation = D_global_asm_807F5CE8->y_rotation;
                            func_global_asm_80622B24(arg0, arg1, arg2, arg3, &AAD->unk78, &AAD->unk7C, &AAD->unk80, D_global_asm_807F5D0C);
                            *arg4 = AAD->unk78;
                            *arg5 = AAD->unk7C;
                            *arg6 = AAD->unk80;
                            break;
                        default:
                            D_global_asm_807476A4 = 0.3f;
                            func_global_asm_80622B24(arg0, arg1, arg2, arg3, &AAD->unk78, &AAD->unk7C, &AAD->unk80, D_global_asm_807F5CE8);
    
                            switch (D_global_asm_807476FC->function_bank[D_global_asm_807F5CF2].command) {
                                case 7:
                                case 0xF:
                                case 0x11:
                                    break;
                                default:
                                    var_f0 = D_global_asm_807F5CE8->distance_from_floor != 0.0f ? 0.3 : 0.1;
                                    func_global_asm_80625994(arg0, var_f0, arg4, arg5, arg6);
                                    break;
                            }
                            if ((global_properties_bitfield & 0x2000) == 0) {
                                if ((D_global_asm_807476FC->function_bank[D_global_asm_807F5CF2].command != 7) && (D_global_asm_807476FC->function_bank[D_global_asm_807F5CF2].command != 0xF) && (D_global_asm_807476FC->function_bank[D_global_asm_807F5CF2].command != 0x11)) {
                                    break;
                                }
                            }
                            global_properties_bitfield &= ~0x2000;
                            *arg4 = AAD->unk78;
                            *arg5 = AAD->unk7C;
                            *arg6 = AAD->unk80;
                    }
                    if (AAD->unkF2) {
                        func_global_asm_8061EDA0(AAD, arg1, arg2, arg3, AAD->unkC0, 0);
                    }
                }
            }
            break;
    }
    AAD->unkAC &= 0x7FFDAF0F;
    if (D_global_asm_807FBB64 & 0x8000) {
        AAD->unkAC |= 4;
    } else if ((AAD->unkAC & 0x10000) == 0) {
        AAD->unkAC &= ~4;
    }
    if (AAD->unkF2 != 0) {
        func_global_asm_8061EDA0(AAD, arg4, arg5, arg6, AAD->unkC0 * 0.333, 1);
    }
    if (!(AAD->unkAC & 0x100)) {
        func_global_asm_80627490(&sp84, &sp80, *arg4, *arg5, *arg6, *arg1, *arg2, *arg3);
        temp_f20 = func_global_asm_80612D10(sp80);
        *arg8 = func_global_asm_80612790(arg0->x_rotation);
        *arg7 = func_global_asm_80612794(arg0->x_rotation) * func_global_asm_80612D10(sp84) * temp_f20;
        *arg9 = func_global_asm_80612794(arg0->x_rotation) * func_global_asm_80612D1C(sp84) * temp_f20;
        arg0->unkEC = arg0->x_rotation;
    }
    AAD->unkCC.x = temp_v0->position.f[0];
    AAD->unkCC.y = temp_v0->position.f[1];
    AAD->unkCC.z = temp_v0->position.f[2];
}
#endif

void func_global_asm_8061EA78(void) {
    u8 playerIndex;
    for (playerIndex = 0; playerIndex < cc_number_of_players; playerIndex++) {
        if (character_change_array[playerIndex].does_player_exist) {
            func_global_asm_8061EB04(character_change_array[playerIndex].playerPointer, playerIndex);
        }
    }
}

// rodata, doable
#if 1 // NMDRAFT func_global_asm_8061EB04
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_8061EB04.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_8061DBD4(Actor *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *); /* extern */

s32 func_global_asm_8061EB04(Actor *playerPointer, u8 playerIndex) {
    s32 sp40;
    Actor *temp_v0_29;
    CharacterChange *temp_v1_150;
    f64 var_f8_56;
    s16 var_v0_99;
    s16 var_v1_102;
    s32 temp_v0_167;
    u8 temp_v0_48;
    void *temp_s0_32;

    temp_v0_29 = M2C_FIELD(playerPointer->AAD_as_array[0], Actor **, 0x104);
    temp_s0_32 = temp_v0_29->AAD_as_array[0];
    D_global_asm_807476FC = D_global_asm_807F5B10;
    M2C_FIELD(temp_s0_32, Actor **, 0) = playerPointer;
    M2C_FIELD(temp_s0_32, u8 *, 0xFB) = playerIndex;
    M2C_FIELD(temp_s0_32, f32 *, 0x60) = 5.0f;
    if (is_cutscene_active == 1) {
        func_global_asm_8061D4E4(temp_v0_29);
    }
    temp_v0_48 = temp_v0_29->unk15F;
    if (temp_v0_48 != 0) {
        var_f8_56 = (f64) temp_v0_48;
        if ((s32) temp_v0_48 < 0) {
            var_f8_56 += 4294967296.0;
        }
        M2C_FIELD(temp_s0_32, s16 *, 0xB2) = (s16) (s32) ((var_f8_56 / 255.0) * 4095.0);
    } else {
        M2C_FIELD(temp_s0_32, s16 *, 0xB2) = (s16) (s32) (f64) playerPointer->y_rotation;
    }
    temp_v0_29->unk15F = 0;
    global_properties_bitfield |= 0x2000;
    M2C_FIELD(temp_s0_32, s8 *, 0xF3) = 1;
    M2C_FIELD(temp_s0_32, s16 *, 0x9E) = (s16) playerPointer->y_rotation;
    if (current_map == MAP_FACTORY_MAD_JACK) {
        var_v0_99 = 1;
    } else {
        var_v1_102 = 2;
        if (D_global_asm_807FBB64 & 1) {
            var_v1_102 = 3;
        }
        var_v0_99 = var_v1_102;
    }
    func_global_asm_8062217C(temp_v0_29, var_v0_99);
    M2C_FIELD(temp_s0_32, u8 *, 0xEE) = (u8) M2C_FIELD(temp_s0_32, u8 *, 0xEF);
    M2C_FIELD(temp_s0_32, f32 *, 0xA0) = (f32) M2C_FIELD(temp_s0_32, f32 *, 0xA4);
    temp_v0_29->distance_from_floor = M2C_FIELD(temp_s0_32, f32 *, 0xB8);
    M2C_FIELD(temp_s0_32, s16 *, 0xE8) = 0;
    M2C_FIELD(temp_s0_32, s32 *, 0xAC) = (s32) (M2C_FIELD(temp_s0_32, s32 *, 0xAC) | 0x100);
    M2C_FIELD(temp_s0_32, s16 *, 0xB0) = 0;
    M2C_FIELD(temp_s0_32, f32 *, 0x6C) = 123456.0f;
    M2C_FIELD(temp_s0_32, f32 *, 0x70) = 123456.0f;
    M2C_FIELD(temp_s0_32, s16 *, 0xEA) = (s16) M2C_FIELD(temp_s0_32, s16 *, 0xE8);
    M2C_FIELD(temp_s0_32, f32 *, 0xC) = -32768.0f;
    playerPointer->unk12C = func_global_asm_806531B8(playerPointer->position.f[0], playerPointer->position.f[1], playerPointer->position.f[2], 0);
    temp_v1_150 = &character_change_array[playerIndex];
    sp40 = playerIndex * 0x2F0;
    temp_v0_167 = func_global_asm_8061DBD4(temp_v0_29, temp_v1_150->look_at_eye, &temp_v1_150->look_at_eye[1], &temp_v1_150->look_at_eye[2], &temp_v1_150->look_at_at_x, &temp_v1_150->look_at_at_y, &temp_v1_150->look_at_at_z, &temp_v1_150->look_at_up_x, &temp_v1_150->look_at_up_y, &temp_v1_150->look_at_up_z);
    M2C_FIELD(temp_s0_32, s32 *, 0xAC) = (s32) (M2C_FIELD(temp_s0_32, s32 *, 0xAC) & ~0x100);
    temp_v0_29->unk88 = character_change_array[playerIndex].look_at_eye[0];
    temp_v0_29->unk8C = character_change_array[playerIndex].look_at_eye[1];
    temp_v0_29->unk90 = character_change_array[playerIndex].look_at_eye[2];
    return temp_v0_167;
}
#endif


void func_global_asm_8061EDA0(Struct8061EDA0 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4, u8 arg5) {
    s32 random;
    s32 temp_v1;

    random = rand();
    if (arg4 == 0) {
        arg4 = 1;
    }
    temp_v1 = arg4 >> 1;
    *arg1 = *arg1 + (((random % arg4) - temp_v1) * 0.01);
    *arg2 = *arg2 + ((((random / 100) % arg4) - temp_v1) * 0.01);
    *arg3 = *arg3 + ((((random / 10000) % arg4) - temp_v1) * 0.01);
    if (arg5 != 0) {
        arg0->unkF2 = arg0->unkF2 - 1;
        arg0->unkC0 = arg0->unkC0 - (arg0->unkC0 * 0.111);
        arg0->unkC0 = arg0->unkC0 + 1;
    }
}

void func_global_asm_8061EF4C(Actor *arg0, u8 arg1, u16 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    f32 dX;
    f32 d;
    f32 dZ;
    f32 dY;

    dX = arg3 - arg0->x_position;
    dY = arg4 - arg0->y_position;
    dZ = arg5 - arg0->z_position;
    d = sqrtf(SQ(dX) + SQ(dY) + SQ(dZ));
    if (!(arg7 < d)) {
        if (d < arg6) {
            func_global_asm_8061F0B0(arg0, arg1, arg2);
        } else {
            func_global_asm_8061F0B0(arg0, arg1, (arg2 * ((arg7 - d) / (arg7 - arg6))));
        }
    }
}

typedef struct {
    u8 unk0[0xC0 - 0x0];
    s32 unkC0;
    u8 unkC4[0xF2 - 0xC4];
    u8 unkF2;
    u8 unkF3[0xFB - 0xF3];
    u8 unkFB;
} AAD_8061F0B0;

void func_global_asm_8061F0B0(Actor *arg0, u8 arg1, u16 arg2) {
    AAD_8061F0B0 *aaD;

    aaD = arg0->additional_actor_data;
    if (is_cutscene_active == 1) {
        arg2 >>= 2;
    }
    if (aaD->unkF2 <= arg1) {
        aaD->unkF2 = arg1;
    }
    if (aaD->unkC0 <= arg2 * 100) {
        aaD->unkC0 = arg2 * 100;
    }
    func_global_asm_8060E7EC(aaD->unkFB, MIN(0xFF, arg2 * 9), arg1 + 1);
}


void func_global_asm_8061F164(AAD_8061F164 *aaD, s16 arg1) {
    if (arg1 >= 0xB) {
        aaD->unkE8 = arg1;
        aaD->unkEA = aaD->unkE8;
    }
}

typedef struct {
    Actor *unk0;
} AAD_8061F18C;

void func_global_asm_8061F18C(Actor *arg0, f32 arg1, f32 arg2, f32 arg3) {
    AAD_8061F18C *aaD;
    s16 sp2A;
    s16 pad;
    s16 sp26;
    f32 d;

    aaD = arg0->additional_actor_data;
    sp2A = func_global_asm_80665DE0(aaD->unk0->x_position, aaD->unk0->z_position, arg1, arg3);
    sp26 = func_global_asm_806CC14C(sp2A, func_global_asm_80665DE0(aaD->unk0->x_position, aaD->unk0->z_position, arg0->unk88, arg0->unk90));
    d = sqrtf(SQ(arg1 - arg0->unk88) + SQ(arg2 - arg0->unk8C) + SQ(arg3 - arg0->unk90));
    func_global_asm_8061F164(aaD, d * MAX(1.0, sp26 * 0.0009765625));
}

void func_global_asm_8061F2B8(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 *arg9, f32 *argA, f32 *argB) {
    f32 d2;
    f32 d3;
    f32 d;
    f32 temp_f2_3;

    d = SQ(arg3 - arg6) + SQ(arg4 - arg7) + SQ(arg5 - arg8);
    if (d == 0.0f) {
        *arg9 = arg3;
        *argA = arg4;
        *argB = arg5;
        return;
    }
    d2 = SQ(arg6 - arg0) + SQ(arg7 - arg1) + SQ(arg8 - arg2);
    d3 = SQ(arg3 - arg0) + SQ(arg4 - arg1) + SQ(arg5 - arg2);
    temp_f2_3 = ((d3 + d) - d2) / (2 * d);
    if ((temp_f2_3 >= 1.0f) || (d2 == 0.0f)) {
        *arg9 = arg6;
        *argA = arg7;
        *argB = arg8;
    } else if ((temp_f2_3 <= 0.0f) || (d3 == 0.0f)) {
        *arg9 = arg3;
        *argA = arg4;
        *argB = arg5;
    } else {
        *arg9 = (temp_f2_3 * (arg6 - arg3)) + arg3;
        *argA = (temp_f2_3 * (arg7 - arg4)) + arg4;
        *argB = (temp_f2_3 * (arg8 - arg5)) + arg5;
    }
}

void func_global_asm_8061F4B0(u8 *arg0) {
    u8 *new_var;
    u8 *temp_a2;
    u8 i;
    u8 temp_v1;
    u8 *temp_a1;

    for (i = 0; i < 6; i++) {
        temp_v1 = *((new_var = arg0) + i);
        temp_a1 = new_var + i;
        if (temp_v1 != 0) {
            temp_a2 = &D_global_asm_807476FC->lock_regions[temp_v1];
            temp_a2[-4] |= temp_a1[6] & 0xF;
        }
    }
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s8 unk18;
    s8 unk19;
    s8 unk1A;
    s8 unk1B;
} Struct807F5BD4;

extern Struct807F5BD4 *D_global_asm_807F5BD4;

void func_global_asm_8061F510(u8 arg0, u8 arg1) {
    D_global_asm_807F5BD4[arg0].unk18 = arg1;
}

// jumptable
#if 1 // NMDRAFT func_global_asm_8061F53C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_8061F53C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s16 D_global_asm_807F5CDA;
extern f32 D_global_asm_807FD888;

s32 func_global_asm_8061F53C(Actor *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    s16 sp108;
    f32 sp104;
    s16 spEE;
    u8 *spE8;
    s16 spE6;
    u8 spE3;
    u8 spE2;
    u8 spE0;
    u8 spDF;
    s16 spDC;
    s16 spDA;
    s16 spD8;
    u8 spD4;
    f32 spC0;
    f32 spBC;
    f32 spB8;
    Actor *temp_s4_55;
    CameraPaad *temp_s3_52;
    CutsceneBank_LockRegion *temp_v0_1125;
    CutsceneBank_LockRegion *var_s0_178;
    f32 temp_f0_231;
    f32 temp_f0_250;
    f32 temp_f0_919;
    f32 temp_f0_954;
    f32 temp_f12_248;
    f32 temp_f14_917;
    f32 temp_f22_72;
    f32 temp_f24_60;
    f32 temp_f26_62;
    f32 temp_f2_232;
    f32 temp_f2_247;
    f32 temp_f2_916;
    f32 var_f12_941;
    f32 var_f20_146;
    f32 var_f6_728;
    f32 var_f8_717;
    f64 temp_f2_935;
    s16 *temp_t0_170;
    s16 temp_a0_118;
    s16 temp_s0_606;
    s16 temp_s1_561;
    s16 temp_s1_614;
    s16 temp_s2_526;
    s16 temp_s2_591;
    s16 temp_s5_553;
    s16 temp_v0_193;
    s16 temp_v0_467;
    s16 temp_v0_651;
    s16 var_s0_539;
    s16 var_s1_161;
    s16 var_s7_54;
    s32 temp_f18_286;
    s32 temp_s2_152;
    s32 temp_v1_68;
    s32 temp_v1_973;
    s32 var_a0_976;
    s32 var_a2_190;
    s32 var_s6_479;
    s8 temp_v0_262;
    u32 temp_t3_203;
    u8 temp_a0_209;
    u8 temp_a3_188;
    u8 temp_s6_192;
    u8 temp_t2_180;
    u8 temp_t4_725;
    u8 temp_v0_355;
    u8 temp_v0_711;
    u8 temp_v1_366;
    u8 var_t3_488;
    u8 var_v1_187;
    void *var_t1_160;

    temp_s3_52 = arg0->AAD_as_array[0];
    var_s7_54 = 0;
    temp_s4_55 = temp_s3_52->unk0;
    temp_f24_60 = temp_s4_55->position.f[0];
    temp_f26_62 = temp_s4_55->position.f[2];
    spE6 = 0;
    spDF = 0;
    spD4 = 0xFF;
    temp_v1_68 = temp_s3_52->unkAC;
    temp_f22_72 = temp_s4_55->position.f[1] + (f32) M2C_FIELD(temp_s4_55->AAD_as_array[0], s8 *, 0x10C);
    if (temp_v1_68 & 0x2000) {
        spE2 = 1;
    } else {
        spE2 = 0;
    }
    temp_s3_52->unkAC = temp_v1_68 & ~0x2000;
    temp_a0_118 = (((s32) (temp_f26_62 - (f32) D_global_asm_807F5CD4) / 400) * D_global_asm_807F5CD8) + ((s32) (temp_f24_60 - (f32) D_global_asm_807F5CD2) / 400);
    if (temp_a0_118 < 0) {
        goto block_138;
    }
    if (D_global_asm_807F5CDA > 0) {
        sp108 = 0;
        spEE = temp_a0_118;
        var_f20_146 = sp104;
        do {
            temp_s2_152 = sp108 * 4;
            if (func_global_asm_806259FC(spEE, *(D_global_asm_807476C0 + temp_s2_152)) != 0) {
                var_t1_160 = D_global_asm_807476C0 + temp_s2_152;
                var_s1_161 = M2C_FIELD(var_t1_160, s16 *, 2);
                if (var_s1_161 < M2C_FIELD(var_t1_160, s16 *, 6)) {
                    do {
                        temp_t0_170 = D_global_asm_80747704 + (var_s1_161 * 4);
                        var_s0_178 = &D_global_asm_807476FC->lock_regions[*temp_t0_170];
                        temp_t2_180 = M2C_FIELD(var_s0_178, u8 *, 0x1A);
                        spD8 = var_s0_178->unk10;
                        spDA = var_s0_178->unk12;
                        spDC = var_s0_178->unk14;
                        var_v1_187 = M2C_FIELD(var_s0_178, u8 *, 0x16);
                        temp_a3_188 = M2C_FIELD(var_s0_178, u8 *, 0x1B);
                        var_a2_190 = (M2C_FIELD(var_s0_178, u8 *, 0x19) * 4) & 0xFFFF;
                        temp_s6_192 = var_v1_187;
                        if (var_v1_187 == 5) {
                            temp_v0_193 = M2C_FIELD(var_s0_178, s16 *, 0);
                            spD4 = (u8) temp_v0_193;
                            var_s0_178 = &D_global_asm_807476FC->lock_regions[temp_v0_193];
                            var_v1_187 = M2C_FIELD(var_s0_178, u8 *, 0x16);
                        }
                        temp_t3_203 = var_v1_187 & 0xFF;
                        if ((var_s1_161 == M2C_FIELD(temp_s3_52, s16 *, 0xC4)) && (temp_t3_203 == 8)) {
                            temp_a0_209 = M2C_FIELD(var_s0_178, u8 *, 0x18);
                            if ((s32) temp_a0_209 >= 0xF) {
                                var_a2_190 = (var_a2_190 * (temp_a0_209 - 0xD)) & 0xFFFF;
                            }
                        }
                        if (temp_a3_188 != 0) {
                            if ((temp_a3_188 == 1) || (temp_a3_188 == 2)) {
                                temp_f0_231 = temp_f26_62 - (f32) spDC;
                                temp_f2_232 = temp_f24_60 - (f32) spD8;
                                var_f20_146 = (temp_f0_231 * temp_f0_231) + (temp_f2_232 * temp_f2_232);
                            }
                        } else {
                            temp_f2_247 = temp_f24_60 - (f32) spD8;
                            temp_f12_248 = temp_f22_72 - (f32) spDA;
                            temp_f0_250 = temp_f26_62 - (f32) spDC;
                            var_f20_146 = (temp_f0_250 * temp_f0_250) + ((temp_f2_247 * temp_f2_247) + (temp_f12_248 * temp_f12_248));
                        }
                        temp_v0_262 = (s8) D_global_asm_807476FC->lock_chunks[*temp_t0_170];
                        if (((temp_s4_55->unk12C == temp_v0_262) || (temp_t3_203 == 8) || (temp_v0_262 == -1)) && (((temp_a3_188 == 2) && (var_f20_146 < (f32) (var_a2_190 * var_a2_190)) && (var_s7_54 < (s32) M2C_FIELD(var_s0_178, u8 *, 0x18)) && (temp_f18_286 = (s32) temp_f22_72, (((s16) temp_f18_286 < spDA) == 0)) && ((spDA + (temp_t2_180 * 2)) >= (s16) temp_f18_286)) || ((temp_a3_188 != 2) && (var_f20_146 < (f32) (var_a2_190 * var_a2_190)) && (var_s7_54 < (s32) M2C_FIELD(var_s0_178, u8 *, 0x18))))) {
                            switch (temp_t3_203) {  /* switch 1 */
                            case 4:                 /* switch 1 */
                                spDF = 1;
                                if (var_s1_161 != M2C_FIELD(temp_s3_52, s16 *, 0xC6)) {
                                    func_global_asm_806224CC(arg0, temp_s4_55);
                                }
                                M2C_FIELD(temp_s3_52, s16 *, 0xC6) = var_s1_161;
                                M2C_FIELD(temp_s3_52, s16 *, 0xC4) = -1;
                                var_t1_160 = D_global_asm_807476C0 + temp_s2_152;
                                break;
                            case 0:                 /* switch 1 */
                                spDF = 1;
                                if (var_s1_161 != M2C_FIELD(temp_s3_52, s16 *, 0xC6)) {
                                    func_global_asm_8061F4B0((u8 *) var_s0_178);
                                }
                                M2C_FIELD(temp_s3_52, s16 *, 0xC6) = var_s1_161;
                                var_t1_160 = D_global_asm_807476C0 + temp_s2_152;
                                break;
                            case 1:                 /* switch 1 */
                            case 2:                 /* switch 1 */
                            case 3:                 /* switch 1 */
                            case 7:                 /* switch 1 */
                            case 8:                 /* switch 1 */
                            case 9:                 /* switch 1 */
                                temp_v0_355 = M2C_FIELD(var_s0_178, u8 *, 0x17);
                                if ((!(temp_v0_355 & 0x20) || (temp_s3_52->unkAC & 0x40000)) && (!(temp_v0_355 & 0x10) || ((temp_v1_366 = temp_s4_55->control_state, (temp_v1_366 == 0x54)) && ((s32) temp_s4_55->control_state_progress >= 3)) || ((temp_v1_366 == 0x52) && ((s32) temp_s4_55->control_state_progress >= 8)) || ((temp_v1_366 == 0x53) && ((s32) temp_s4_55->control_state_progress >= 3))) && (!(temp_v0_355 & 2) || !(temp_v0_355 & 4)) && (!(temp_v0_355 & 8) || (!(temp_v0_355 & 4) && (D_global_asm_807FD888 != 0.0f)))) {
                                    if (!(temp_s3_52->unkAC & 2) && !(temp_v0_355 & 1)) {
                                        if (!(object_timer & 8) && (cc_number_of_players == 1)) {
                                            addActorToTextOverlayRenderArray(func_global_asm_8068D8C8, arg0, 3U);
                                            var_t1_160 = D_global_asm_807476C0 + temp_s2_152;
                                        }
                                    } else {
                                        if (!(temp_v0_355 & 0x38) && (cc_number_of_players == 1)) {
                                            addActorToTextOverlayRenderArray(func_global_asm_8068D8C8, arg0, 3U);
                                        }
                                    default:        /* switch 1 */
                                        spE8 = (u8 *) var_s0_178;
                                        spE6 = var_s1_161;
                                        temp_s3_52->padE4[8] = M2C_FIELD(var_s0_178, u8 *, 0x17);
                                        var_s7_54 = (s16) M2C_FIELD(var_s0_178, u8 *, 0x18);
                                        spE0 = temp_s6_192;
                                        var_t1_160 = D_global_asm_807476C0 + temp_s2_152;
                                    }
                                }
                                break;
                            }
                        }
                        var_s1_161 += 1;
                    } while (var_s1_161 < M2C_FIELD(var_t1_160, s16 *, 6));
                }
            }
            temp_v0_467 = sp108 + 1;
            sp108 = temp_v0_467;
        } while (temp_v0_467 < D_global_asm_807F5CDA);
        sp104 = var_f20_146;
    }
    if (var_s7_54 != 0) {
        var_s6_479 = 1;
        if (spE0 != 5) {
            spD4 = 0xFF;
        }
        var_t3_488 = M2C_FIELD(spE8, u8 *, 0x16);
        if ((spE6 != M2C_FIELD(temp_s3_52, s16 *, 0xC4)) || (temp_s3_52->unkF3 != 2)) {
            switch (var_t3_488) {                   /* switch 2; irregular */
            case 8:                                 /* switch 2 */
                spE3 = var_t3_488;
                temp_s2_526 = func_global_asm_80665DE0((f32) M2C_FIELD(spE8, s16 *, 0), (f32) M2C_FIELD(spE8, s16 *, 4), (f32) M2C_FIELD(spE8, s16 *, 6), (f32) M2C_FIELD(spE8, s16 *, 0xA));
                if (D_global_asm_807476A8 > 10.0f) {
                    spE3 = var_t3_488;
                    var_s0_539 = func_global_asm_80665DE0(temp_s4_55->position.f[0], temp_s4_55->position.f[2], *arg1, *arg3);
                } else {
                    var_s0_539 = temp_s3_52->unkB2;
                }
                spE3 = var_t3_488;
                temp_s5_553 = temp_s2_526 + 0x800;
                temp_s1_561 = func_global_asm_806CC14C(var_s0_539, temp_s2_526);
                if (temp_s1_561 < func_global_asm_806CC14C(var_s0_539, temp_s5_553)) {
                    temp_s3_52->unkB2 = temp_s2_526;
                } else {
                    temp_s3_52->unkB2 = temp_s5_553;
                }
                break;
            case 9:                                 /* switch 2 */
                spE3 = var_t3_488;
                temp_s2_591 = func_global_asm_80665DE0(temp_s4_55->position.f[0], temp_s4_55->position.f[2], (f32) M2C_FIELD(spE8, s16 *, 0), (f32) M2C_FIELD(spE8, s16 *, 4));
                temp_s0_606 = func_global_asm_80665DE0(temp_s4_55->position.f[0], temp_s4_55->position.f[2], (f32) M2C_FIELD(spE8, s16 *, 6), (f32) M2C_FIELD(spE8, s16 *, 0xA));
                temp_s1_614 = func_global_asm_806CC14C(temp_s2_591, temp_s3_52->unkB2);
                if (temp_s1_614 < func_global_asm_806CC14C(temp_s0_606, temp_s3_52->unkB2)) {
                    temp_s3_52->padF8[1] = 0;
                } else {
                    temp_s3_52->padF8[1] = 1;
                }
                break;
            }
        }
        switch (var_t3_488) {                       /* switch 3 */
        case 7:                                     /* switch 3 */
            if (temp_s4_55->control_state != 0x20) {
                spE3 = var_t3_488;
                temp_v0_651 = func_global_asm_80665DE0((f32) M2C_FIELD(spE8, s16 *, 0x10), (f32) M2C_FIELD(spE8, s16 *, 0x14), temp_s4_55->position.f[0], temp_s4_55->position.f[2]);
                *arg1 = (f32) M2C_FIELD(spE8, s16 *, 0x10) - (func_global_asm_80612794(temp_v0_651) * (f32) M2C_FIELD(spE8, s16 *, 0));
                *arg3 = (f32) M2C_FIELD(spE8, s16 *, 0x14) - (func_global_asm_80612790(temp_v0_651) * (f32) M2C_FIELD(spE8, s16 *, 0));
                *arg2 = temp_s3_52->unk6C + arg0->distance_from_floor;
                temp_s3_52->unkC8 = 0;
                temp_s3_52->unkCA = 0;
            }
            break;
        case 6:                                     /* switch 3 */
            if (spE2 == 0) {
                temp_s3_52->unkF1 = 0xB;
            }
            var_s6_479 = 0;
            temp_s3_52->unkAC |= M2C_FIELD(spE8, u8 *, 2) | 0x2000;
            temp_v0_711 = M2C_FIELD(spE8, u8 *, 0);
            if (temp_v0_711 != 0) {
                var_f8_717 = (f32) temp_v0_711;
                if ((s32) temp_v0_711 < 0) {
                    var_f8_717 += 4294967296.0f;
                }
                temp_s3_52->unkA4 = var_f8_717;
                temp_t4_725 = M2C_FIELD(spE8, u8 *, 1);
                var_f6_728 = (f32) temp_t4_725;
                if ((s32) temp_t4_725 < 0) {
                    var_f6_728 += 4294967296.0f;
                }
                temp_s3_52->unkB8 = var_f6_728;
            }
            break;
        case 1:                                     /* switch 3 */
            *arg1 = (f32) M2C_FIELD(spE8, s16 *, 0);
            *arg2 = (f32) (s16) M2C_FIELD(spE8, u8 *, 2);
            *arg3 = (f32) M2C_FIELD(spE8, s16 *, 4);
            temp_s3_52->unkC8 = M2C_FIELD(spE8, s16 *, 6);
            temp_s3_52->unkCA = M2C_FIELD(spE8, s16 *, 8);
            break;
        case 9:                                     /* switch 3 */
            *arg1 = (f32) *(spE8 + (temp_s3_52->padF8[1] * 6));
            *arg2 = (f32) M2C_FIELD((spE8 + (temp_s3_52->padF8[1] * 6)), s16 *, 2);
            *arg3 = (f32) M2C_FIELD((spE8 + (temp_s3_52->padF8[1] * 6)), s16 *, 4);
            temp_s3_52->unkC8 = 0;
            temp_s3_52->unkCA = 0;
            break;
        case 2:                                     /* switch 3 */
            spE3 = var_t3_488;
            func_global_asm_8061F2B8(temp_f24_60, temp_f22_72, temp_f26_62, (f32) M2C_FIELD(spE8, s16 *, 0), (f32) (s16) M2C_FIELD(spE8, u8 *, 2), (f32) M2C_FIELD(spE8, s16 *, 4), (f32) M2C_FIELD(spE8, s16 *, 6), (f32) M2C_FIELD(spE8, s16 *, 8), (f32) M2C_FIELD(spE8, s16 *, 0xA), arg1, arg2, arg3);
            temp_s3_52->unkC8 = M2C_FIELD(spE8, s16 *, 0xC);
            temp_s3_52->unkCA = M2C_FIELD(spE8, s16 *, 0xE);
            break;
        case 8:                                     /* switch 3 */
            spE3 = var_t3_488;
            func_global_asm_8062133C(arg0, temp_s4_55, &spC0, &spBC, &spB8, -1.0f);
            func_global_asm_8061F2B8(spC0, spBC, spB8, (f32) M2C_FIELD(spE8, s16 *, 0), (f32) (s16) M2C_FIELD(spE8, u8 *, 2), (f32) M2C_FIELD(spE8, s16 *, 4), (f32) M2C_FIELD(spE8, s16 *, 6), (f32) M2C_FIELD(spE8, s16 *, 8), (f32) M2C_FIELD(spE8, s16 *, 0xA), arg1, arg2, arg3);
            var_t3_488 = spE3;
            temp_s3_52->unkC8 = 0;
            temp_s3_52->unkCA = 0;
            break;
        case 3:                                     /* switch 3 */
            temp_s3_52->unkC8 = M2C_FIELD(spE8, s16 *, 8);
            temp_s3_52->unkCA = M2C_FIELD(spE8, s16 *, 0xA);
            spE3 = var_t3_488;
            temp_f2_916 = temp_f24_60 - (f32) M2C_FIELD(spE8, s16 *, 0);
            temp_f14_917 = temp_f22_72 - (f32) (s16) M2C_FIELD(spE8, u8 *, 2);
            temp_f0_919 = temp_f26_62 - (f32) M2C_FIELD(spE8, s16 *, 4);
            temp_f2_935 = (f64) ((f32) M2C_FIELD(spE8, s16 *, 6) / sqrtf((temp_f0_919 * temp_f0_919) + ((temp_f2_916 * temp_f2_916) + (temp_f14_917 * temp_f14_917))));
            if (temp_f2_935 > 1.0) {
                var_f12_941 = (f32) 1.0;
            } else {
                var_f12_941 = (f32) temp_f2_935;
            }
            *arg1 = (((f32) M2C_FIELD(spE8, s16 *, 0) - temp_f24_60) * var_f12_941) + temp_f24_60;
            temp_f0_954 = temp_s3_52->unk6C;
            *arg2 = (((f32) (s16) M2C_FIELD(spE8, u8 *, 2) - temp_f0_954) * var_f12_941) + temp_f0_954;
            *arg3 = (((f32) M2C_FIELD(spE8, s16 *, 4) - temp_f26_62) * var_f12_941) + temp_f26_62;
            break;
        }
        temp_v1_973 = temp_s3_52->unkAC;
        var_a0_976 = temp_v1_973 & 0x8000;
        if ((var_a0_976 == 0) && (var_s6_479 != 0) && ((spE6 != M2C_FIELD(temp_s3_52, s16 *, 0xC4)) || (temp_s3_52->unkF3 != 2)) && ((spD4 == 0xFF) || ((spD4 != 0xFF) && ((temp_s3_52->padFD[0] != spD4) || (temp_s3_52->unkF3 != 2)) && !(global_properties_bitfield & 0x2000)))) {
            if (is_autowalking == 3) {
                global_properties_bitfield |= 0x2000;
                var_a0_976 = temp_s3_52->unkAC & 0x8000;
            } else if (!(temp_v1_973 & 0x100)) {
                spE3 = var_t3_488;
                func_global_asm_8061F18C(arg0, *arg1, *arg2, *arg3);
                var_a0_976 = temp_s3_52->unkAC & 0x8000;
            }
        }
        if ((var_a0_976 != 0) || (D_global_asm_807FD888 > 27.0f) || (M2C_FIELD(spE8, u8 *, 0x17) & 0x38)) {
            global_properties_bitfield |= 0x2000;
            temp_s3_52->unkAC &= 0xFFFF7FFF;
        }
        if (spDF == 0) {
            M2C_FIELD(temp_s3_52, s16 *, 0xC6) = -1;
        }
        temp_s3_52->padFD[0] = spD4;
        temp_s3_52->padE4[9] = var_t3_488;
        M2C_FIELD(temp_s3_52, s16 *, 0xC4) = spE6;
        return var_s6_479;
    }
    if (temp_s3_52->unkAC & 0x40000) {
        func_global_asm_80620628(arg0, 0.0f, temp_s3_52->unkB2, 0U);
    }
    if ((spE2 != 0) && !(temp_s3_52->unkAC & 0x2000)) {
        func_global_asm_80622334(arg0, (s16) (s32) D_global_asm_807476A8);
    }
    if (temp_s3_52->unkF3 == 2) {
        if (temp_s3_52->padE4[8] & 0xA) {
            temp_v0_1125 = &D_global_asm_807476FC->lock_regions[*(D_global_asm_80747704 + (M2C_FIELD(temp_s3_52, s16 *, 0xC4) * 4))];
            M2C_FIELD(temp_v0_1125, u8 *, 0x17) = (u8) (M2C_FIELD(temp_v0_1125, u8 *, 0x17) | 4);
        }
        if ((temp_s3_52->padE4[9] != 8) || (func_global_asm_806CC14C(temp_s3_52->unkB2, temp_s4_55->y_rotation) >= 0x400)) {
            temp_s3_52->unkB2 = func_global_asm_80665DE0(temp_s4_55->position.f[0], temp_s4_55->position.f[2], *arg1, *arg3);
        }
        if (D_global_asm_807476A8 > 150.0f) {
            func_global_asm_8061B840(temp_s3_52, 0xF);
        }
    }
    if (spDF == 0) {
        M2C_FIELD(temp_s3_52, s16 *, 0xC6) = -1;
    }
    M2C_FIELD(temp_s3_52, s16 *, 0xC4) = -1;
    temp_s3_52->padE4[8] = 0;
    temp_s3_52->padFD[0] = 0xFF;
    temp_s3_52->unkAC &= ~2;
block_138:
    return 0;
}
#endif

s32 func_global_asm_8062133C(Actor*, void*, f32*, f32*, f32*, f32);
void func_global_asm_80622334(Actor*, s16);
void func_global_asm_80627490(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
extern s32 D_global_asm_807FBB68;

void func_global_asm_80620628(Actor* arg0, f32 arg1, s16 arg2, u8 arg3) {
    CameraPaad* temp_s1;
    f32 temp_f24;
    s16 spBE;
    s16 temp_s0;
    s16 spBA;
    s16 spB8;
    f32 spB4;
    f32 spB0;
    f32 spAC;
    s16 spAA;
    u8 var_s3;
    u8 spA8;
    u8 var_s4;
    u8 spA6;
    u8 spA5;
    s16 spA2;
    f32 var_f30;
    Actor *temp_v1;

    temp_s1 = arg0->AAD_as_array[0];
    temp_v1 = temp_s1->unk0;
    spBE = 0;
    spB8 = 0xFFF;
    spBA = 0;
    temp_s1->unkB2 = arg2;
    spAA = temp_s1->unkB2;
    spA5 = 0;
    spA6 = 0;
    spA2 = 0x80;
    var_f30 = 1.0f;
    if (temp_s1->unkAC & 0x80000) return;
    if (temp_s1->unkAC & 0x12000) return;
    if ((temp_s1->unkF3 != 1) && (temp_s1->unkF3 != 5)) return;
    if (D_global_asm_807FBB68 & 2) return;
    if (temp_s1->unkFF >= 4) return;
    if ((temp_v1->unk58 == 5) && (character_change_array[temp_s1->unkFB].unk2C0 != 1)) {
        var_f30 = 0.333f;
    }
    func_global_asm_8062217C(arg0, 1);
    temp_f24 = var_f30 * 100.0f;
    temp_s1->unkB8 = 10.0f;
    arg0->distance_from_floor = 10.0f;
    temp_s1->unkA0 = 5.0f;
    temp_s1->unkAC |= 0x80000;
    do {
        spA8 = FALSE;
        var_s3 = func_global_asm_8062133C(arg0, temp_s1->unk0, &spB4, &spB0, &spAC, -1.0f) == 1;
        while (
            (temp_s1->unkA0 < temp_f24) &&
            (!var_s3) &&
            (
                var_s4 = func_global_asm_80671E00(spB4, spB0, spAC, 10.0f * var_f30, &spBA, &spB8, 1U, 0xBCU),
                !var_s4
            )
        ) {
            temp_s0 = temp_s1->unkB2;
            temp_s1->unkA0 += 10.0f * var_f30;
            arg0->distance_from_floor += var_f30 * 3.0f;
            var_s3 = func_global_asm_8062133C(arg0, temp_s1->unk0, &spB4, &spB0, &spAC, -1.0f) == 1;
            temp_s1->unkB2 = temp_s0;
        }
        if (var_s4) {
            temp_s1->unkA0 -= (var_f30 * 10.0f);
            arg0->distance_from_floor -= var_f30 * 3.0f;
        }
        if (((var_f30 * 60.0f) < temp_s1->unkA0) && (!var_s3)) {
            spA5 = 1;
        } else if (((var_s4) || (var_s3)) && (spBE < 0x1000)) {
            spA8 = TRUE;
            temp_s1->unkB2 = (((spA6 ? -1 : 1) * spA2) + spAA) & 0xFFF;
            spA6 ^= 1;
            if (!spA6) {
                spA2 += 0x80;
            }
            temp_s1->unkA0 = 5.0f;
            temp_s1->unkB8 = 10.0f;
            arg0->distance_from_floor = 10.0f;
            spBE += 0x80;
        }
    } while (spA8);
    if ((spA5) || ((spBE < 0x1000) && (!var_s3))) {
        temp_s1->unkA4 = temp_s1->unkA0;
        func_global_asm_80622334(arg0, temp_s1->unkA0);
    } else {
        temp_s1->unkFF += arg3;
        spB4 = character_change_array->unk21C;
        spB0 = character_change_array->unk220;
        spAC = character_change_array->unk224;
        func_global_asm_8062217C(arg0, 1);
        temp_s1->unkA0 = temp_s1->unkA4;
        arg0->distance_from_floor = temp_s1->unkB8;
        temp_s1->unkB2 = spAA;
    }
    temp_s1->unkB0 = 0;
    temp_s1->unkAC |= 0x100000;
    temp_s1->unk38 = spB4;
    temp_s1->unk3C = spB0;
    temp_s1->unk40 = spAC;
    temp_s1->unkEE = temp_s1->unkEF;
    temp_s1->unkAC &= ~0x80000;
    temp_s1->unkC = -32768.0f;
    global_properties_bitfield |= 0x2000;
    arg0->unkB8 = 0.0f;
}


// rodata
#if 1 // NMDRAFT func_global_asm_80620B38
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_80620B38.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern u8 D_global_asm_807FB606;

u8 func_global_asm_80620B38(Actor *arg0, f32 arg1, f32 arg2, f32 *arg3, f32 arg4, f32 *arg5, f32 arg6) {
    s16 sp4A;
    s16 sp48;
    s16 sp44;
    s16 sp42;
    s16 sp3A;
    f32 sp30;
    f32 temp_f0_33;
    f32 temp_f0_60;
    f32 temp_f2_190;
    f32 var_f0_75;
    f32 var_f2_43;
    f64 var_f10_64;
    f64 var_f10_83;
    s16 temp_a0_149;
    s16 temp_v0_117;
    s16 temp_v0_160;
    s16 var_v1_111;
    u8 temp_t7_77;
    u8 temp_v0_256;
    u8 temp_v0_51;
    void *temp_s0_26;
    void *temp_v0_214;

    temp_s0_26 = arg0->AAD_as_array[0];
    sp4A = 0;
    sp48 = 0xFFF;
    arg0->unkFC = 0;
    temp_f0_33 = M2C_FIELD(temp_s0_26, f32 *, 0xA0);
    M2C_FIELD(temp_s0_26, s8 *, 0xFC) = 0;
    if (temp_f0_33 > 180.0f) {
        var_f2_43 = 180.0f;
    } else {
        var_f2_43 = temp_f0_33;
    }
    temp_v0_51 = M2C_FIELD(temp_s0_26, u8 *, 0xF5);
    temp_f0_60 = (f32) ((f64) 0.0f + (0.2 * (f64) var_f2_43));
    if (temp_v0_51 != 0) {
        var_f10_64 = (f64) temp_v0_51;
        if ((s32) temp_v0_51 < 0) {
            var_f10_64 += 4294967296.0;
        }
        var_f0_75 = (f32) ((f64) temp_f0_60 - (0.1 * var_f10_64));
    } else {
        temp_t7_77 = M2C_FIELD(temp_s0_26, u8 *, 0xF1);
        var_f10_83 = (f64) temp_t7_77;
        if ((s32) temp_t7_77 < 0) {
            var_f10_83 += 4294967296.0;
        }
        var_f0_75 = (f32) ((f64) temp_f0_60 - (0.1 * var_f10_83));
    }
    if (func_global_asm_80671E00(*arg3, arg4, *arg5, var_f0_75, &sp4A, &sp48, 1U, 0xBCU) != 0) {
        if (D_global_asm_807FB606 != 0) {
            M2C_FIELD(temp_s0_26, s8 *, 0xFC) = 2;
            var_v1_111 = 0;
            sp44 = (arg0->unkEE + 0x800) & 0xFFF;
        } else {
            temp_v0_117 = func_global_asm_80672A70(sp4A, sp48);
            sp3A = temp_v0_117;
            arg1 = (f32) ((f64) arg1 + (0.5 * (f64) func_global_asm_80612794(temp_v0_117)));
            arg2 = (f32) ((f64) arg2 + (0.5 * (f64) func_global_asm_80612790(sp3A)));
            M2C_FIELD(temp_s0_26, s8 *, 0xFC) = 1;
            temp_a0_149 = arg0->unkEE;
            func_global_asm_80672680(temp_a0_149, temp_a0_149, sp4A, sp48, &sp44);
            temp_v0_160 = func_global_asm_80672134(sp4A, sp48, arg0->y_rotation, 0x64);
            if ((f32) temp_v0_160 < arg6) {
                var_v1_111 = temp_v0_160;
            } else {
                var_v1_111 = (s16) (s32) arg6;
            }
        }
        arg0->unkFC = 1;
        sp42 = var_v1_111;
        temp_f2_190 = (f32) var_v1_111;
        *arg3 = (func_global_asm_80612794(sp44) * temp_f2_190) + arg1;
        sp30 = temp_f2_190;
        *arg5 = (func_global_asm_80612790(sp44) * temp_f2_190) + arg2;
        if (M2C_FIELD(temp_s0_26, u8 *, 0xF5) != 0) {
            M2C_FIELD(temp_s0_26, f32 *, 0xA0) = (f32) (M2C_FIELD(temp_s0_26, f32 *, 0xA0) - 5.0f);
        } else {
            temp_v0_214 = M2C_FIELD(temp_s0_26, void **, 0);
            M2C_FIELD(temp_s0_26, s16 *, 0xB2) = func_global_asm_80665DE0(M2C_FIELD(temp_v0_214, f32 *, 0x7C), M2C_FIELD(temp_v0_214, f32 *, 0x84), *arg3, *arg5);
        }
        M2C_FIELD(temp_s0_26, u8 *, 0xF1) = 0U;
        arg0->unkF2 = sp44;
        if (!(M2C_FIELD(temp_s0_26, s32 *, 0xAC) & 0x2008) && !(D_global_asm_807FBB64 & 1) && (D_global_asm_807476AC < M2C_FIELD(temp_s0_26, f32 *, 0xA0))) {
            func_global_asm_80622334(arg0, (s16) (s32) D_global_asm_807476AC);
        }
    } else {
        if (!(M2C_FIELD(temp_s0_26, s32 *, 0xAC) & 0x2000)) {
            temp_v0_256 = M2C_FIELD(temp_s0_26, u8 *, 0xEE);
            if (temp_v0_256 != M2C_FIELD(temp_s0_26, u8 *, 0xEF)) {
                func_global_asm_8062217C(arg0, (s16) temp_v0_256);
            }
        }
        M2C_FIELD(temp_s0_26, f32 *, 0x1C) = 0.0f;
    }
    return arg0->unkFC;
}
#endif

extern f32 D_global_asm_807476A8;

s32 func_global_asm_80620F00(Actor* arg0, u8 arg1, u8 arg2) {
    f32 temp_f2;
    CameraPaad* temp_s0;
    PlayerAdditionalActorData* temp_v0;
    u8 var_a1;
    u8 var_a2;
    u8 var_v1;
    u8 var_t7;

    temp_s0 = arg0->AAD_as_array[0];
    temp_f2 = D_global_asm_807476A8 - character_change_array[temp_s0->unkFB].near;
    temp_v0 = temp_s0->unk0->AAD_as_array[0];
    var_v1 = D_global_asm_807476A8 > 40.0f && temp_v0->unk114 < temp_f2;
    var_a1 = temp_v0->unk118 < temp_f2;
    var_a2 = temp_v0->unk11A < temp_f2;
    var_t7 = temp_v0->unk116 < temp_f2;
    if (arg2 != 0 && !var_a1 && !var_a2) {
        var_v1 = FALSE;
    }
    if (var_v1) {
        if (arg1 && (temp_s0->unk0->unkB8 != 0.0f)) {
            if (var_a1 && !var_a2) {
                temp_s0->unkB2 += 0x32;
                func_global_asm_8061B840(temp_s0, 0xA);
            } else if (var_a2 && !var_a1) {
                temp_s0->unkB2 -= 0x32;
                func_global_asm_8061B840(temp_s0, 0xA);
            }
        }
        temp_s0->unkF4++;
        if (var_t7 && (temp_s0->unkF4 >= 0x15)) {
            temp_s0->unkF4 = 0U;
            if ((temp_s0->unk0->unkB8 != 0.0f) && (temp_s0->unk0->control_state != 0x59)) {
                func_global_asm_80620628(arg0, 0.0f, temp_s0->unkB2, 1);
                return TRUE;
            }
            func_global_asm_80620628(arg0, 0.0f, temp_s0->unk0->y_rotation, 1);
        }
        return TRUE;
    }
    temp_s0->unkFF = 0;
    temp_s0->unkF4 = 0U;
    return FALSE;
}

extern s8 D_global_asm_80744530;

u8 func_global_asm_80621174(s32 arg0, PlayerAdditionalActorData *arg1, Actor *arg2) {
    // Formatting is off here for better manual formatting. Whitespace doesn't affect the match here.
    return (arg2->control_state == 0x5B) || \
           ((D_global_asm_807FBB64 & 0x04000004) && (arg2->unkB8 != 0.0f)) || \
           (D_global_asm_807FBB64 & 0x08000000) || \
           (arg1->unkAC & 4) || \
           ((arg1->unkAC & 8) && (arg2->unkB8 != 0.0f)) || \
           ((D_global_asm_80744530 == 1) && (arg2->unkB8 != 0.0f) && (gameIsInDKTVMode() == 0)) || \
           (arg1->unkF0_u8[3] == 0xA) || \
           (arg1->unkF0_u8[3] == 0xD) || \
           (arg1->unkF0_u8[3] == 5) || \
           (arg1->unkF0_u8[3] == 0xC) || \
           (arg1->unkFC && (arg2->unkB8 != 0.0f)) || \
           (arg2->control_state == 0x6E) || \
           (arg2->unk58 == 8);
}

// jumptable, rodata
#if 1 // NMDRAFT func_global_asm_8062133C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_8062133C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
u8 func_global_asm_8061B9B0(Actor *, void *, f32, f32 *, f32, s32); /* extern */
M2C_UNK func_global_asm_80624978(void *, s16, s16); /* extern */
extern u8 D_global_asm_80750AB4;
extern s16 D_global_asm_807F5CD0;
extern f32 D_global_asm_807FD888;

s32 func_global_asm_8062133C(Actor *arg0, void *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 arg5) {
    void *sp84;
    void *sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    s16 sp72;
    u8 sp71;
    s16 sp6E;
    f32 sp68;
    f32 sp64;
    s16 sp5A;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 temp_f0_636;
    f32 temp_f0_794;
    f32 temp_f12_541;
    f32 temp_f2_542;
    f32 temp_f2_708;
    f32 var_f0_550;
    f32 var_f0_715;
    f32 var_f8_648;
    s16 temp_a0_206;
    s16 temp_v0_303;
    s16 temp_v0_820;
    s16 temp_v1_217;
    s16 var_a0_310;
    s32 temp_v0_168;
    s32 temp_v0_189;
    s32 temp_v0_408;
    s32 var_v0_465;
    s32 var_v0_902;
    u8 temp_t7_613;
    u8 temp_v0_263;
    u8 temp_v0_376;
    u8 temp_v0_419;
    u8 temp_v0_524;
    u8 temp_v0_913;
    void *temp_t7_156;
    void *temp_t9_160;
    void *temp_v0_209;
    void *temp_v0_241;

    temp_t7_156 = arg0->AAD_as_array[0];
    sp84 = temp_t7_156;
    temp_t9_160 = M2C_FIELD(arg1, void **, 0x174);
    sp71 = 0;
    sp78 = 0.0f;
    sp80 = temp_t9_160;
    sp68 = M2C_FIELD(temp_t7_156, f32 *, 0xA0);
    sp64 = M2C_FIELD(temp_t7_156, f32 *, 0x6C);
    temp_v0_168 = M2C_FIELD(temp_t9_160, s32 *, 0x1F0);
    if ((temp_v0_168 & 0x800000) && (M2C_FIELD(arg1, u16 *, 0x6A) & 1) && !(M2C_FIELD(arg1, u16 *, 0x6C) & 1)) {
        M2C_FIELD(temp_t9_160, s32 *, 0x1F0) = (s32) (temp_v0_168 & 0xFF7FFFFF);
    }
    if ((D_global_asm_807FBB64 & 1) && (temp_v0_189 = M2C_FIELD(sp84, s32 *, 0xAC), ((temp_v0_189 & 4) != 0)) && !(temp_v0_189 & 0x4000) && (M2C_FIELD(sp84, u8 *, 0xF3) != 0xA)) {
        sp72 = (s16) (s32) M2C_FIELD(arg1, f32 *, 0xB8);
        temp_a0_206 = M2C_FIELD(sp84, s16 *, 0x12);
        if ((temp_a0_206 != 0) && (temp_v0_209 = M2C_FIELD(sp84, void **, 4), (temp_v0_209 != NULL))) {
            temp_v1_217 = M2C_FIELD(sp84, s16 *, 0x14);
            sp6E = func_global_asm_80665DE0((f32) ((f64) temp_a0_206 + ((f64) (M2C_FIELD(temp_v0_209, f32 *, 0x7C) - (f32) temp_a0_206) * 0.35)), (f32) ((f64) temp_v1_217 + ((f64) (M2C_FIELD(temp_v0_209, f32 *, 0x84) - (f32) temp_v1_217) * 0.35)), M2C_FIELD(arg1, f32 *, 0x7C), M2C_FIELD(arg1, f32 *, 0x84));
        } else {
            temp_v0_241 = M2C_FIELD(sp84, void **, 4);
            if (temp_v0_241 != NULL) {
                sp6E = func_global_asm_80665DE0(M2C_FIELD(temp_v0_241, f32 *, 0x7C), M2C_FIELD(temp_v0_241, f32 *, 0x84), M2C_FIELD(arg1, f32 *, 0x7C), M2C_FIELD(arg1, f32 *, 0x84));
            } else {
                sp6E = M2C_FIELD(arg1, s16 *, 0xE6);
            }
        }
    } else {
        temp_v0_263 = M2C_FIELD(arg1, u8 *, 0x154);
        switch (temp_v0_263) {                      /* switch 1; irregular */
        case 0x57:                                  /* switch 1 */
        case 0x58:                                  /* switch 1 */
            getBonePosition((Actor *) arg1, 0xC, &sp54, &sp50, &sp4C);
            getBonePosition((Actor *) arg1, 1, &sp48, &sp44, &sp40);
            sp5A = func_global_asm_80665DE0(sp54, sp4C, sp48, sp40) & 0xFE00;
            if (func_global_asm_8067AF44(M2C_FIELD(sp80, Actor **, 0x130)) != 0) {
                temp_v0_303 = M2C_FIELD(sp80, Actor **, 0x130)->y_rotation;
                if (sp5A < temp_v0_303) {
                    var_a0_310 = temp_v0_303 - sp5A;
                } else {
                    var_a0_310 = sp5A - temp_v0_303;
                }
                if ((var_a0_310 >= 0x401) && (var_a0_310 < 0xC18)) {
                    sp6E = (temp_v0_303 + 0x92C) & 0xFFF;
                } else {
                    sp6E = (temp_v0_303 + 0x12C) & 0xFFF;
                }
            } else {
                sp6E = M2C_FIELD(arg1, s16 *, 0xE6);
            }
            sp72 = 5;
            break;
        case 0x5B:                                  /* switch 1 */
            sp72 = 0x64;
            sp6E = M2C_FIELD(arg1, s16 *, 0xE6);
            break;
        default:                                    /* switch 1 */
            sp72 = (s16) (s32) M2C_FIELD(arg1, f32 *, 0xB8);
            if (M2C_FIELD(sp84, s32 *, 0xAC) & 0x4000) {
                sp6E = (M2C_FIELD(arg1, s16 *, 0xE6) + 0x800) & 0xFFF;
            } else {
                sp6E = M2C_FIELD(arg1, s16 *, 0xE6);
            }
            break;
        }
    }
    if ((arg5 >= 0.0f) && (M2C_FIELD(sp84, u8 *, 0xF3) != 2)) {
        if (D_global_asm_80750AB4 == 1) {
            temp_v0_376 = M2C_FIELD(arg1, u8 *, 0x154);
            if (temp_v0_376 == 0x4F) {
                func_global_asm_80620F00(arg0, 0U, 1U);
            } else if ((temp_v0_376 == 0x59) || (temp_v0_376 == 0x4E) || (temp_v0_376 == 0x6E)) {
                func_global_asm_80620F00(arg0, 0U, 0U);
            } else if ((func_global_asm_805FCA64() != 0) && (M2C_FIELD(sp84, u8 *, 0xF1) == 0)) {
                temp_v0_408 = M2C_FIELD(arg1, s32 *, 0x58);
                if ((temp_v0_408 != 8) && (temp_v0_408 != 9) && (character_change_array->unk2C0 != 2)) {
                    temp_v0_419 = M2C_FIELD(arg1, u8 *, 0x154);
                    if ((temp_v0_419 != 0xE) && (temp_v0_419 != 0x42) && (temp_v0_419 != 0x57) && (temp_v0_419 != 0x48) && (temp_v0_419 != 0x49) && (temp_v0_419 != 0x4C) && (temp_v0_419 != 0x47) && (temp_v0_419 != 0x3E) && !(M2C_FIELD(sp84, s32 *, 0xAC) & 0x12000) && !(D_global_asm_807FBB68 & 2) && (temp_v0_419 != 0x58) && (temp_v0_419 != 0x63) && (temp_v0_419 != 0x52) && (temp_v0_419 != 0x54) && (temp_v0_419 != 0x53) && (temp_v0_419 != 0x40) && (temp_v0_419 != 0x4F)) {
                        var_v0_465 = 0;
                        if (M2C_FIELD(arg1, f32 *, 0xB8) != 0.0f) {
                            var_v0_465 = 1;
                        }
                        func_global_asm_80620F00(arg0, var_v0_465 & 0xFF, 0U);
                    }
                }
            }
        }
        if (!(M2C_FIELD(sp84, s32 *, 0xAC) & 0x100) && (D_global_asm_807FD888 == 0.0f) && ((2.0 * (f64) M2C_FIELD(sp84, f32 *, 0xA0)) < (f64) D_global_asm_807476AC) && (M2C_FIELD(sp84, s16 *, 0xE8) == 0) && (M2C_FIELD(sp84, u8 *, 0xF3) != 5) && !(D_global_asm_807FBB68 & 2) && !(D_global_asm_807FBB64 & 0x2001)) {
            func_global_asm_80620628(arg0, -1.0f, M2C_FIELD(sp84, s16 *, 0xB2), 0U);
        } else {
            temp_v0_524 = M2C_FIELD(sp84, u8 *, 0xFC);
            if ((temp_v0_524 != 0) && (((f64) M2C_FIELD(sp84, f32 *, 0xA0) * 1.2) < (f64) D_global_asm_807476AC)) {
                temp_f12_541 = M2C_FIELD(sp84, f32 *, 0x90);
                temp_f2_542 = M2C_FIELD(sp84, f32 *, 0x6C);
                if (temp_f12_541 < temp_f2_542) {
                    var_f0_550 = temp_f2_542;
                } else {
                    var_f0_550 = temp_f12_541;
                }
                if (((*arg3 - var_f0_550) > 50.0f) && ((s32) M2C_FIELD(sp84, u8 *, 0xEF) >= 2)) {
                    func_global_asm_8062217C(arg0, 1);
                    arg0->distance_from_floor -= 120.0f;
                } else {
                    arg0->distance_from_floor = (f32) ((f64) arg0->distance_from_floor + 5.0);
                }
            } else if (temp_v0_524 == 2) {
                arg0->distance_from_floor += 20.0f;
            }
        }
    }
    if ((M2C_FIELD(sp84, u8 *, 0xF3) != 2) && (func_global_asm_80621174((s32) arg0, (PlayerAdditionalActorData *) sp84, (Actor *) arg1) != 0)) {
        func_global_asm_80624978(sp84, sp72, sp6E);
    }
    temp_t7_613 = M2C_FIELD(arg1, u8 *, 0x154);
    switch (temp_t7_613) {                          /* switch 2 */
    case 0x63:                                      /* switch 2 */
        if (D_global_asm_807FBB68 & 2) {
            sp68 = 100.0f;
            temp_f0_636 = M2C_FIELD(arg1, f32 *, 0x80);
            var_f8_648 = (f32) ((f64) sp78 + ((f64) (temp_f0_636 + 30.0f) + ((f64) (temp_f0_636 - M2C_FIELD(arg1, f32 *, 0xA4)) * 0.5)));
block_115:
            sp78 = var_f8_648;
        } else {
        case 0x0:                                   /* switch 2 */
        case 0x1A:                                  /* switch 2 */
        case 0x1B:                                  /* switch 2 */
        case 0x22:                                  /* switch 2 */
        case 0x2A:                                  /* switch 2 */
        case 0x31:                                  /* switch 2 */
        case 0x35:                                  /* switch 2 */
        case 0x3E:                                  /* switch 2 */
        case 0x57:                                  /* switch 2 */
        case 0x58:                                  /* switch 2 */
        case 0x5A:                                  /* switch 2 */
        case 0x5B:                                  /* switch 2 */
        case 0x5C:                                  /* switch 2 */
        case 0x6E:                                  /* switch 2 */
        case 0x6F:                                  /* switch 2 */
            sp78 += M2C_FIELD(arg1, f32 *, 0x80) + arg0->distance_from_floor;
        }
        break;
    case 0x59:                                      /* switch 2 */
        if (D_global_asm_807FBB68 & 2) {
            sp78 += M2C_FIELD(sp84, f32 *, 0x6C) + arg0->distance_from_floor;
        } else if ((M2C_FIELD(sp84, s32 *, 0xAC) & 0x2000) && !(M2C_FIELD(arg1, u16 *, 0x6A) & 0x80)) {
            sp78 += M2C_FIELD(arg1, f32 *, 0x80) - M2C_FIELD(sp84, f32 *, 0x98);
        } else {
            sp78 += M2C_FIELD(arg1, f32 *, 0x8C) + 10.0f;
        }
        break;
    case 0x4E:                                      /* switch 2 */
    case 0x7E:                                      /* switch 2 */
    case 0x80:                                      /* switch 2 */
    case 0x82:                                      /* switch 2 */
        temp_f2_708 = arg0->distance_from_floor;
        if (temp_f2_708 < 30.0f) {
            var_f0_715 = 30.0f;
        } else {
            var_f0_715 = temp_f2_708;
        }
        sp78 += M2C_FIELD(arg1, f32 *, 0x80) + var_f0_715;
        break;
    case 0x37:                                      /* switch 2 */
    case 0x43:                                      /* switch 2 */
    case 0x4F:                                      /* switch 2 */
    case 0x7F:                                      /* switch 2 */
    case 0x81:                                      /* switch 2 */
        sp78 += M2C_FIELD(arg1, f32 *, 0x80);
        if ((D_global_asm_807FBB64 & 0x20) && (D_global_asm_807F5CD0 >= 0xC9)) {
            var_f8_648 = sp78 + (80.0f * func_global_asm_80612794(arg0->z_rotation));
            goto block_115;
        }
        break;
    case 0x21:                                      /* switch 2 */
        sp78 += M2C_FIELD(arg1, f32 *, 0xA0);
        break;
    case 0x19:                                      /* switch 2 */
        if (M2C_FIELD(sp80, s32 *, 0x1F0) & 0x800000) {
            sp78 += M2C_FIELD(arg1, f32 *, 0x80) + arg0->distance_from_floor;
        } else {
        case 0x15:                                  /* switch 2 */
        case 0x16:                                  /* switch 2 */
        case 0x17:                                  /* switch 2 */
        case 0x1C:                                  /* switch 2 */
        case 0x1D:                                  /* switch 2 */
        case 0x1E:                                  /* switch 2 */
        case 0x20:                                  /* switch 2 */
        case 0x29:                                  /* switch 2 */
        case 0x41:                                  /* switch 2 */
        case 0x42:                                  /* switch 2 */
        case 0x4C:                                  /* switch 2 */
        case 0x61:                                  /* switch 2 */
            if ((M2C_FIELD(arg1, f32 *, 0x9C) - M2C_FIELD(arg1, f32 *, 0x80)) > 50.0f) {
                sp64 = M2C_FIELD(sp84, f32 *, 0xDC);
            }
        default:                                    /* switch 2 */
            if (M2C_FIELD(arg1, u16 *, 0x6A) & 2) {
                temp_f0_794 = M2C_FIELD(arg1, f32 *, 0xAC);
                if (sp64 < temp_f0_794) {
                    sp64 = temp_f0_794;
                }
            }
            var_f8_648 = sp78 + (sp64 + arg0->distance_from_floor);
            goto block_115;
        }
        break;
    }
    if (M2C_FIELD(sp80, s32 *, 0x1F0) & 0x200) {
        M2C_FIELD(sp84, s16 *, 0x9C) = 0x3C;
    }
    temp_v0_820 = M2C_FIELD(sp84, s16 *, 0x9C);
    if (temp_v0_820 != 0) {
        M2C_FIELD(sp84, s16 *, 0x9C) = (s16) (temp_v0_820 - 1);
        sp78 += 130.0f;
    }
    sp7C = M2C_FIELD(arg1, f32 *, 0x7C) - (func_global_asm_80612794(M2C_FIELD(sp84, s16 *, 0xB2)) * sp68);
    sp74 = M2C_FIELD(arg1, f32 *, 0x84) - (func_global_asm_80612790(M2C_FIELD(sp84, s16 *, 0xB2)) * sp68);
    if (arg5 > 0.0f) {
        sp7C += arg5 * func_global_asm_80612794(M2C_FIELD(sp84, s16 *, 0x9E));
        sp74 += arg5 * func_global_asm_80612790(M2C_FIELD(sp84, s16 *, 0x9E));
    }
    if (M2C_FIELD(sp84, u8 *, 0xF2) != 0) {
        func_global_asm_8061EDA0((Struct8061EDA0 *) sp84, &sp7C, &sp78, &sp74, M2C_FIELD(sp84, s32 *, 0xC0), 0U);
    }
    *arg2 = sp7C;
    *arg3 = sp78;
    *arg4 = sp74;
    if (M2C_FIELD(sp84, u8 *, 0xF3) != 0xC) {
        var_v0_902 = 1;
        if (arg5 >= 0.0f) {
            var_v0_902 = 0;
        }
        temp_v0_913 = func_global_asm_8061B9B0(arg0, sp84, *arg2, &sp78, *arg4, var_v0_902);
        sp71 = temp_v0_913;
        if ((temp_v0_913 != 0) || (sp78 < *arg3)) {
            *arg3 = sp78;
        }
    }
    return (s32) sp71;
}
#endif

// rodata
#if 1 // NMDRAFT func_global_asm_80621E9C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_80621E9C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80621E9C(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    f32 temp_f0_160;
    f32 temp_f0_192;
    f32 temp_f12_174;
    f32 temp_f12_193;
    f32 var_f0_44;
    f32 var_f2_55;
    f32 var_f2_78;
    f64 temp_f2_119;
    f64 var_f0_129;
    f64 var_f0_140;
    f64 var_f12_147;
    s16 var_a1_57;
    u8 temp_v1_30;
    u8 temp_v1_50;
    void *temp_v0_28;
    void *temp_v1_156;

    temp_v0_28 = M2C_FIELD(arg0, void **, 0);
    temp_v1_30 = M2C_FIELD(temp_v0_28, u8 *, 0x154);
    if ((temp_v1_30 == 0x5B) || (temp_v1_30 == 0x59) || (temp_v1_30 == 0x57) || (temp_v1_30 == 0x58) || (temp_v1_30 == 0x3E)) {
        var_f0_44 = (f32) 0.11;
    } else {
        var_f0_44 = (f32) 0.17;
    }
    temp_v1_50 = M2C_FIELD(temp_v0_28, u8 *, 0x15E);
    var_f2_55 = 0.0f;
    if ((s32) temp_v1_50 >= 0x15) {
        var_a1_57 = 0x14;
    } else {
        var_a1_57 = (s16) temp_v1_50;
    }
    if (D_global_asm_807476B0 >= 0.0f) {
        if (var_f0_44 < D_global_asm_807476B0) {
            var_f2_78 = D_global_asm_807476B0 - var_f0_44;
        } else {
            var_f2_78 = 0.0f;
        }
        if ((f64) (var_f2_78 * 2.0f) > 1.0) {
            var_f2_55 = (f32) 1.0;
        } else if (var_f0_44 < D_global_asm_807476B0) {
            var_f2_55 = (f32) (f64) ((D_global_asm_807476B0 - var_f0_44) * 2.0f);
        } else {
            var_f2_55 = (f32) (f64) (0.0f * 2.0f);
        }
    } else if ((f64) D_global_asm_807476B0 < -0.1) {
        temp_f2_119 = (f64) (D_global_asm_807476B0 - var_f0_44) + 0.3;
        if (temp_f2_119 < 0.0) {
            var_f0_129 = temp_f2_119;
        } else {
            var_f0_129 = 0.0;
        }
        if ((var_f0_129 * 2.0) < -1.0) {
            var_f0_140 = -1.0;
        } else {
            if (temp_f2_119 < 0.0) {
                var_f12_147 = temp_f2_119;
            } else {
                var_f12_147 = 0.0;
            }
            var_f0_140 = var_f12_147 * 2.0;
        }
        var_f2_55 = (f32) (0.0 - var_f0_140);
    }
    temp_v1_156 = M2C_FIELD(arg0, void **, 4);
    if (temp_v1_156 != NULL) {
        temp_f0_160 = M2C_FIELD(temp_v1_156, f32 *, 0x7C);
        *arg1 = (f32) ((f64) temp_f0_160 + ((f64) (M2C_FIELD(temp_v0_28, f32 *, 0x7C) - temp_f0_160) * 0.9));
        temp_f12_174 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0x84);
        *arg3 = (f32) ((f64) temp_f12_174 + ((f64) (M2C_FIELD(temp_v0_28, f32 *, 0x84) - temp_f12_174) * 0.9));
    } else {
        *arg1 = M2C_FIELD(temp_v0_28, f32 *, 0x7C);
        *arg3 = M2C_FIELD(temp_v0_28, f32 *, 0x84);
    }
    temp_f0_192 = (f32) var_a1_57;
    temp_f12_193 = M2C_FIELD(arg0, f32 *, 0x6C) + temp_f0_192;
    *arg2 = (((M2C_FIELD(arg0, f32 *, 0xDC) + temp_f0_192) - temp_f12_193) * var_f2_55) + temp_f12_193;
}
#endif

typedef struct {
    u8 unk0[0x9E - 0x0];
    s16 unk9E;
} Struct8062210C;

void func_global_asm_8062210C(Struct8062210C *arg0, f32 *arg1, s32 arg2, f32 *arg3, f32 arg4) {
    func_global_asm_80621E9C(arg0, arg1, arg2);
    *arg1 += arg4 * func_global_asm_80612794(arg0->unk9E);
    *arg3 += arg4 * func_global_asm_80612790(arg0->unk9E);
}


typedef struct {
    u16 unk0;
    u16 unk2;
} Struct80747B60;

extern Struct80747B60 D_global_asm_80747B60[][4];
extern s32 D_global_asm_807FBB68;

u8 func_global_asm_8062217C(Actor *arg0, s16 arg1) {
    CameraPaad *CaaD;
    u8 temp_v0;
    s16 mode;
    u8 temp_v0_2;
    u8 old;

    CaaD = arg0->AAD_as_array[0];
    temp_v0 = CaaD->unkFB;
    mode = (current_character_index[temp_v0] * 2) + (character_change_array[temp_v0].unk2C0 != 1) + 7;
    old = CaaD->unkEF;
    if ((CaaD->unkAC & 0x2000) && (arg1 >= 2)) {
        arg1 = 1;
    }
    if ((D_global_asm_807FBB64 & 0x10) && (arg1 >= 2)) {
        arg1 = 1;
    }
    if (current_map == MAP_FACTORY_MAD_JACK) {
        mode = 0;
    } else if (D_global_asm_807FBB68 & 2) {
        mode = 2;
    } else if ((D_global_asm_807FBB64 & 1) && (current_map != MAP_GALLEON_PUFFTOSS)) {
        mode = 3;
    } else if (D_global_asm_807FBB64 & 0x80) {
        mode = 4;
    } else {
        if ((CaaD->unkAC & 0x20000) != 0) {
            mode = 5;
        } else if (D_global_asm_807FBB64 & 0x04000000) {
            mode = 6;
        } else {
            temp_v0_2 = CaaD->unkF3;
            if (((temp_v0_2 == 5) || (temp_v0_2 == 0xC)) || (temp_v0_2 == 0xA)) {
                mode = 1;
            }
        }
    }
    CaaD->unkA4 = D_global_asm_80747B60[mode][arg1].unk2;
    CaaD->unkB8 = D_global_asm_80747B60[mode][arg1].unk0;
    CaaD->unkEF = arg1;
    return old;
}


void func_global_asm_80622334(Actor *arg0, s16 arg1) {
    s16 var_a2;
    s16 var_a3;
    s16 var_v0;
    u8 temp_v0;
    u8 temp_v0_2;
    CameraPaad *temp_t0;
    s32 new_var;

    temp_t0 = arg0->AAD_as_array[0];
    temp_v0 = temp_t0->unkFB;
    var_a3 = ((character_change_array[temp_v0].unk2C0 != 1) + (current_character_index[temp_v0] * 2)) + (new_var = 7);
    var_a2 = 1;
    if (current_map == MAP_FACTORY_MAD_JACK) {
        var_a3 = 0;
    } else if (D_global_asm_807FBB68 & 2) {
        var_a3 = 2;
    } else if ((D_global_asm_807FBB64 & 1) && (current_map != MAP_GALLEON_PUFFTOSS)) {
        var_a3 = 3;
    } else if (D_global_asm_807FBB64 & 0x80) {
        var_a3 = 4;
    } else {
        if ((temp_t0->unkAC & 0x20000) != 0) {
            var_a3 = 5;
        } else if (D_global_asm_807FBB64 & 0x04000000) {
            var_a3 = 6;
        } else {
            temp_v0_2 = temp_t0->unkF3;
            if (((temp_v0_2 == 5) || (temp_v0_2 == 0xC)) || (temp_v0_2 == 0xA)) {
                var_a3 = 1;
            }
        }
    }

    for (var_v0 = 2; var_v0 < 4; var_v0++) {
        if (arg1 >= ((s32) D_global_asm_80747B60[var_a3][var_v0].unk2)) {
            var_a2 = var_v0;
        }
    }

    func_global_asm_8062217C(arg0, var_a2);
}

typedef struct {
    u8 unk0[0xC - 0x0];
    f32 unkC;
    u8 unk10[0x44 - 0x10];
    s32 unk44;
    u8 unk48[0xB0 - 0x48];
    s16 unkB0;
    s16 unkB2;
    u8 unkB4[0xED - 0xB4];
    u8 unkED;
    u8 unkEE[0xF3 - 0xEE];
    u8 unkF3;
} AAD_806224CC;

void func_global_asm_806224CC(Actor *arg0, Actor *arg1) {
    AAD_806224CC *aaD;
    s32 pad2;
    s32 pad3;
    u8 pad;
    u8 oldF3Value;

    aaD = arg0->additional_actor_data;
    oldF3Value = aaD->unkF3;
    if (gCurrentPlayer->unk6E[0] != -1) {
        func_global_asm_80605314(gCurrentPlayer, 0);
    }
    aaD->unk44 = 0;
    aaD->unkB0 = 0;
    aaD->unkF3 = 1;
    aaD->unkC = -32768.0f;
    // TODO: Sort this out, possibly a switch case or an else if situation
    if (oldF3Value != 2) {
        if ((oldF3Value == 3) || (oldF3Value == 0xB)) {
            func_global_asm_8061F164(aaD, 0xA);
            aaD->unkB2 = arg1->y_rotation;
            return;
        }
        goto block_10;
    }
    if ((aaD->unkED == 8) && (func_global_asm_806CC14C(aaD->unkB2, arg1->y_rotation) < 0x400)) {
        func_global_asm_8061DB64(arg0);
    }
    aaD->unkED = 0xFF;
block_10:
    func_global_asm_8061F164(aaD, 0x14);
}

typedef struct {
    u8 unk0[0x44 - 0x0];
    s32 unk44;
    u8 unk48[0xF3 - 0x48];
    u8 unkF3;
} AAD_806225C0;

void func_global_asm_806225C0(Actor *arg0) {
    AAD_806225C0 *aaD;

    aaD = arg0->additional_actor_data;
    aaD->unk44 = 0;
    aaD->unkF3 = 1;
}

#if 1 // NMDRAFT func_global_asm_806225D4
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_806225D4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_806225D4(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    void *sp34;
    s16 sp2E;
    void *sp28;
    s8 sp27;
    void *sp18;
    Actor *temp_v0_108;
    Actor *temp_v0_16;
    s16 temp_v0_100;
    u8 temp_v1_20;
    void *temp_t0_7;
    void *temp_v1_29;

    temp_t0_7 = M2C_FIELD(arg0, void **, 0x174);
    sp2E = (M2C_FIELD(M2C_FIELD(temp_t0_7, void **, 0x44), s16 *, 0xE6) + M2C_FIELD(temp_t0_7, s16 *, 0x4C)) & 0xFFF;
    temp_v0_16 = M2C_FIELD(temp_t0_7, Actor **, 0);
    sp27 = 1;
    sp28 = temp_v0_16->AAD_as_array[0];
    temp_v1_20 = temp_v0_16->control_state;
    if ((temp_v1_20 != 0x21) && (temp_v1_20 != 0x38)) {
        sp34 = temp_t0_7;
        temp_v1_29 = temp_t0_7 + 0x44;
        *arg1 = (func_global_asm_80612794(sp2E) * (f32) M2C_FIELD(temp_v1_29, s16 *, 0xA)) + M2C_FIELD(M2C_FIELD(temp_t0_7, void **, 0x44), f32 *, 0x7C);
        sp18 = temp_v1_29;
        *arg3 = (func_global_asm_80612790(sp2E) * (f32) M2C_FIELD(temp_v1_29, s16 *, 0xA)) + M2C_FIELD(M2C_FIELD(temp_t0_7, void **, 0x44), f32 *, 0x84);
        *arg2 = M2C_FIELD(M2C_FIELD(temp_t0_7, void **, 0x44), f32 *, 0x80) + (f32) M2C_FIELD(temp_v1_29, s16 *, 0x10);
        if ((current_map == MAP_JAPES_MINECART) || (current_map == MAP_AZTEC_BEETLE_RACE) || (current_map == MAP_FUNGI_MINECART) || (current_map == MAP_CASTLE_MINECART)) {
            if (M2C_FIELD(sp28, s32 *, 0x1F0) & 0x10000002) {
                sp27 = -1;
            }
            sp34 = temp_t0_7;
            sp18 = temp_v1_29;
            *arg2 += (f32) (sp27 * M2C_FIELD(temp_v1_29, s16 *, 0xA)) * func_global_asm_80612794(M2C_FIELD(M2C_FIELD(temp_t0_7, void **, 0x44), s16 *, 0xE8));
        }
        temp_v0_100 = M2C_FIELD(temp_v1_29, s16 *, 0x14);
        if ((temp_v0_100 != 0) && ((M2C_FIELD(temp_v1_29, s16 *, 0x14) = (s16) (temp_v0_100 - 1), (M2C_FIELD(temp_v1_29, s16 *, 0x14) == 0)) || ((temp_v0_108 = M2C_FIELD(temp_t0_7, Actor **, 0), ((temp_v0_108->unk6C & 1) == 0)) && (temp_v0_108->unk6A & 1)))) {
            M2C_FIELD(temp_t0_7, void **, 0x44) = NULL;
            func_global_asm_8061EB04(M2C_FIELD(temp_t0_7, Actor **, 0), M2C_FIELD(temp_t0_7, u8 *, 0xFB));
            global_properties_bitfield |= 0x2000;
            if (D_global_asm_8076A0B1 & 0x10) {
                D_global_asm_8076A0B1 &= 0xFFEF;
                D_global_asm_8076A0B3 = 0xFF;
            }
        }
    }
}
#endif

typedef struct {
    Actor *unk0;
    Actor *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 unk16[0xAC - 0x16];
    s32 unkAC;
    s16 unkB0;
    s16 unkB2;
} AAD_806228BC;

typedef struct {
    u8 unk0[0x44 - 0x0];
    AAD_806228BC unk44; // TODO: Is this the right struct?
} Struct806227F0_arg0;

void func_global_asm_806227F0(Struct806227F0_arg0 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    AAD_806228BC *aaD = &arg0->unk44;
    s16 angle;

    angle = (aaD->unk0->y_rotation + aaD->unkC) & 0xFFF;
    *arg1 = (func_global_asm_80612794(angle) * aaD->unkE) + aaD->unk4->x_position;
    *arg3 = (func_global_asm_80612790(angle) * aaD->unkE) + aaD->unk4->z_position;
    *arg2 = aaD->unk4->y_position + aaD->unk12;
}

void func_global_asm_806228BC(Actor *actor, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, f32 *arg6) {
    AAD_806228BC *aaD;
    Actor *aaDActor;
    s16 temp_v0_5;
    s32 var_v1;

    aaD = actor->additional_actor_data;
    aaDActor = aaD->unk0;
    *arg1 = aaDActor->x_position;
    if ((aaDActor->control_state == 3) || (aaDActor->control_state == 5)) {
        *arg2 = MAX(0xF, aaDActor->unk15E) + aaDActor->y_position;
    } else if (current_map == MAP_FUNGI) {
        *arg2 = MAX(0x16, aaDActor->unk15E) + aaDActor->y_position;
    } else {
        *arg2 = MAX(0xA, aaDActor->unk15E) + aaDActor->y_position;
    }
    *arg3 = aaDActor->z_position;
    if (aaDActor->unkFC != 0) {
        temp_v0_5 = func_global_asm_80672A70(aaDActor->unkF4, aaDActor->unkF6);
        *arg1 += (5.0 * func_global_asm_80612794(temp_v0_5));
        *arg3 += (5.0 * func_global_asm_80612790(temp_v0_5));
    }
    *arg4 = aaDActor->x_position - (func_global_asm_80612794(aaD->unkB2) * 50.0f);
    *arg5 = aaDActor->y_position - (actor->distance_from_floor - 138.0f);
    *arg6 = aaDActor->z_position - (func_global_asm_80612790(aaD->unkB2) * 50.0f);
}

f32 func_global_asm_80622ABC(f32 arg0, f32 arg1, f32 arg2) {
    f32 temp_f0;

    temp_f0 = arg0 - arg1;
    if (3.141592741f < temp_f0) {
        arg1 += MATH_2PI_F;
    } else if (temp_f0 < -3.141592741f) {
        arg0 += MATH_2PI_F;
    }
    return ((arg1 - arg0) * arg2) + arg0;
}

#if 1 // NMDRAFT func_global_asm_80622B24
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_80622B24.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_8061F53C(Actor *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *); /* extern */
M2C_UNK func_global_asm_80621E9C(void *, f32 *, f32 *, f32 *); /* extern */
M2C_UNK func_global_asm_806225D4(Actor *, f32 *, f32 *, f32 *); /* extern */
M2C_UNK func_global_asm_80626CAC(void *, f32 *, f32 *, f32, f32, f32); /* extern */
f32 func_global_asm_80627A00(f64, f32, s16 *, s16 *, s16 *, f32, f32, f32); /* extern */
extern u8 D_global_asm_80750AB8;
extern s16 D_global_asm_807F5CD0;
extern f32 D_global_asm_807F5D18;
extern f32 D_global_asm_807F5D1C;
extern f32 D_global_asm_807F5D20;
extern f32 D_global_asm_807F5D24;
extern f32 D_global_asm_807F5D28;
extern f32 D_global_asm_807F5D2C;

void func_global_asm_80622B24(Actor *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, f32 *arg6, void *arg7) {
    s16 sp126;
    CutsceneBank_FuncBank *sp110;
    f32 sp10C;
    f32 sp108;
    f32 sp104;
    s8 spFF;
    s8 spFE;
    u8 spFD;
    s8 spFC;
    f32 spF8;
    f32 spF4;
    f32 spF0;
    f32 spEC;
    f32 spE8;
    f32 spE4;
    f32 spDC;
    f32 spD4;
    f32 spD0;
    s16 spCE;
    s16 *spB8;
    s16 *spB4;
    s16 *spB0;
    s16 *spAC;
    s16 *spA8;
    s16 *spA4;
    s16 *spA0;
    s16 *sp9C;
    f32 sp98;
    f32 sp90;
    f32 sp8C;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp70;
    f32 sp68;
    f32 sp64;
    s32 sp5C;
    CutsceneBank_FuncBank *temp_a0_637;
    CutsceneBank_FuncBank *var_t1_213;
    f32 temp_f0_1862;
    f32 temp_f0_2131;
    f32 temp_f0_900;
    f32 temp_f0_936;
    f32 temp_f10_1518;
    f32 temp_f10_793;
    f32 temp_f12_945;
    f32 temp_f14_1585;
    f32 temp_f14_1601;
    f32 temp_f14_1613;
    f32 temp_f14_1636;
    f32 temp_f14_1658;
    f32 temp_f14_1673;
    f32 temp_f14_907;
    f32 temp_f16_1633;
    f32 temp_f16_1652;
    f32 temp_f16_1670;
    f32 temp_f2_1583;
    f32 temp_f2_1598;
    f32 temp_f2_1611;
    f32 temp_f2_1626;
    f32 temp_f2_1649;
    f32 temp_f2_1667;
    f32 temp_f2_1864;
    f32 temp_f2_903;
    f32 temp_f2_954;
    f32 temp_f4_1692;
    f32 var_f10_1207;
    f32 var_f12_2031;
    f32 var_f14_1177;
    f32 var_f14_1350;
    f32 var_f14_932;
    f32 var_f2_2033;
    f32 var_f2_739;
    f32 var_f4_1380;
    f32 var_f4_833;
    f64 temp_f0_244;
    f64 temp_f2_924;
    s16 *temp_a0_1025;
    s16 *temp_a0_1269;
    s16 *temp_a1_1032;
    s16 *temp_a1_1270;
    s16 *temp_a1_632;
    s16 *temp_a2_1039;
    s16 *temp_a2_1281;
    s16 *temp_t0_1048;
    s16 *temp_v1_1276;
    s16 temp_a0_964;
    s16 temp_s0_1527;
    s16 temp_s0_1574;
    s16 temp_s1_1545;
    s16 temp_v0_224;
    s16 temp_v0_774;
    s16 temp_v0_798;
    s16 temp_v0_965;
    s16 temp_v1_265;
    s16 temp_v1_786;
    s16 temp_v1_975;
    s16 var_t2_228;
    s16 var_v0_250;
    s32 *temp_v0_822;
    s32 *temp_v0_916;
    s32 temp_v0_1021;
    s32 temp_v0_1263;
    s8 temp_v0_286;
    s8 temp_v0_295;
    s8 temp_v0_740;
    s8 temp_v0_749;
    s8 temp_v1_276;
    u8 temp_t0_206;
    u8 temp_t4_1344;
    u8 temp_t4_2057;
    u8 temp_t6_1204;
    u8 temp_t6_2027;
    u8 temp_t7_1770;
    u8 temp_t8_1171;
    u8 temp_t9_1377;
    u8 temp_t9_2044;
    u8 temp_v0_1464;
    u8 temp_v0_1946;
    u8 temp_v0_313;
    u8 temp_v0_339;
    u8 temp_v0_552;
    u8 temp_v0_616;
    u8 temp_v1_1998;
    u8 temp_v1_216;
    u8 temp_v1_532;
    u8 temp_v1_645;
    u8 temp_v1_762;
    u8 temp_v1_830;
    u8 var_v0_2001;
    u8 var_v1_306;
    void *temp_s0_200;

    temp_s0_200 = arg0->AAD_as_array[0];
    sp10C = *arg1;
    temp_t0_206 = is_cutscene_active;
    sp108 = *arg2;
    var_t1_213 = &D_global_asm_807476FC->function_bank[(u16) D_global_asm_807F5CF2];
    sp104 = *arg3;
    if ((temp_t0_206 == 1) && ((temp_v1_216 = var_t1_213->command, (temp_v1_216 == 4)) || (temp_v1_216 == 5))) {
        temp_v0_224 = M2C_FIELD(var_t1_213, s16 *, 4) - 1;
        if (temp_v0_224 < 0) {
            var_t2_228 = 0;
        } else {
            var_t2_228 = temp_v0_224;
        }
        temp_f0_244 = (f64) ((f32) var_t2_228 + ((f32) -var_t2_228 * D_global_asm_807F5D00));
        M2C_FIELD(arg7, f64 *, 0x160) = temp_f0_244;
        M2C_FIELD(arg7, s16 *, 0x168) = (s16) (s32) temp_f0_244;
        var_v0_250 = M2C_FIELD(arg7, s16 *, 0x168);
        M2C_FIELD(arg7, f64 *, 0x160) = (f64) (temp_f0_244 - (f64) var_v0_250);
    } else {
        temp_v1_265 = D_global_asm_807476FC->unk0[M2C_FIELD(arg7, u8 *, 0x15F)] - 1;
        if (temp_v1_265 < 0) {
            var_t2_228 = 0;
        } else {
            var_t2_228 = temp_v1_265;
        }
        var_v0_250 = M2C_FIELD(arg7, s16 *, 0x168);
    }
    temp_v1_276 = var_v0_250 - 1;
    if (temp_v1_276 < 0) {
        spFC = 0;
    } else {
        spFC = temp_v1_276;
    }
    spFD = (u8) ((Actor *) arg7)->unk168;
    temp_v0_286 = ((Actor *) arg7)->unk168 + 1;
    if (temp_v0_286 >= var_t2_228) {
        spFE = (s8) var_t2_228;
    } else {
        spFE = temp_v0_286;
    }
    temp_v0_295 = ((Actor *) arg7)->unk168 + 2;
    if (temp_v0_295 >= var_t2_228) {
        spFF = (s8) var_t2_228;
    } else {
        spFF = temp_v0_295;
    }
    if (temp_t0_206 != 1) {
        var_v1_306 = M2C_FIELD(temp_s0_200, u8 *, 0xF3);
        if ((var_v1_306 == 3) || (var_v1_306 == 0xB)) {
            temp_v0_313 = ((Actor *) arg7)->control_state;
            if ((temp_v0_313 != 2) && (temp_v0_313 != 3) && (temp_v0_313 != 4) && (temp_v0_313 != 5) && (temp_v0_313 != 0x64) && (temp_v0_313 != 0x65)) {
                sp110 = var_t1_213;
                sp126 = var_t2_228;
                func_global_asm_8062773C(arg0);
                global_properties_bitfield |= 0x2000;
                var_v1_306 = M2C_FIELD(temp_s0_200, u8 *, 0xF3);
            }
        } else {
            temp_v0_339 = ((Actor *) arg7)->control_state;
            switch ((s32) temp_v0_339) {            /* switch 1; irregular */
            case 0x36:                              /* switch 1 */
                if (((s32) cc_number_of_players >= 2) && (D_global_asm_80750AB8 != 0)) {

                }
                break;
            case 0x57:                              /* switch 1 */
            case 0x58:                              /* switch 1 */
                if (var_v1_306 == 1) {
                    sp110 = var_t1_213;
                    sp126 = var_t2_228;
                    func_global_asm_8061F164((AAD_8061F164 *) temp_s0_200, 0x50);
                    M2C_FIELD(temp_s0_200, u8 *, 0xF3) = 0xCU;
                    func_global_asm_8062217C(arg0, 2);
                    var_v1_306 = M2C_FIELD(temp_s0_200, u8 *, 0xF3);
                }
                break;
            case 0x43:                              /* switch 1 */
            case 0x4E:                              /* switch 1 */
            case 0x4F:                              /* switch 1 */
            case 0x7F:                              /* switch 1 */
            case 0x81:                              /* switch 1 */
                if ((var_v1_306 == 1) || (var_v1_306 == 0xC)) {
                    sp110 = var_t1_213;
                    sp126 = var_t2_228;
                    func_global_asm_8061F164((AAD_8061F164 *) temp_s0_200, 0x50);
                    M2C_FIELD(temp_s0_200, u8 *, 0xF3) = 5U;
                    M2C_FIELD(temp_s0_200, s32 *, 0xAC) = (s32) (M2C_FIELD(temp_s0_200, s32 *, 0xAC) | 0x40);
                    var_v1_306 = 5 & 0xFF;
                }
                break;
            case 0x63:                              /* switch 1 */
                if ((var_v1_306 != 0xA) && (var_v1_306 != 2)) {
                    M2C_FIELD(temp_s0_200, u8 *, 0xF3) = 0xAU;
                    sp126 = var_t2_228;
                    sp110 = var_t1_213;
                    func_global_asm_8061F164((AAD_8061F164 *) temp_s0_200, 0x1E);
                    var_v1_306 = M2C_FIELD(temp_s0_200, u8 *, 0xF3);
                }
                break;
            case 0x62:                              /* switch 1 */
                if (!(D_global_asm_807FBB64 & 0x80) && (var_v1_306 != 0xD) && (var_v1_306 != 2)) {
                    M2C_FIELD(temp_s0_200, u8 *, 0xF3) = 0xDU;
                    sp126 = var_t2_228;
                    sp110 = var_t1_213;
                    func_global_asm_8061F164((AAD_8061F164 *) temp_s0_200, 0x1E);
                    var_v1_306 = M2C_FIELD(temp_s0_200, u8 *, 0xF3);
                }
                break;
            default:                                /* switch 1 */
                if ((var_v1_306 == 0xA) || (var_v1_306 == 0xC) || (var_v1_306 == 0xD)) {
                    sp126 = var_t2_228;
                    sp110 = var_t1_213;
                    func_global_asm_80622334(arg0, (s16) (s32) M2C_FIELD(temp_s0_200, f32 *, 0xA0));
                    func_global_asm_8061F164((AAD_8061F164 *) temp_s0_200, 0x14);
                    M2C_FIELD(temp_s0_200, u8 *, 0xF3) = 1U;
                    var_v1_306 = 1 & 0xFF;
                    M2C_FIELD(temp_s0_200, f32 *, 0x6C) = (f32) ((Actor *) arg7)->position.f[1];
                }
                break;
            }
        }
        if ((var_v1_306 != 6) && (var_v1_306 != 9) && (!(D_global_asm_8076A0B1 & 0x10) || (is_autowalking == 3)) && (var_v1_306 != 8) && (var_v1_306 != 7) && (M2C_FIELD(temp_s0_200, u8 *, 0xEF) != 0)) {
            sp110 = var_t1_213;
            sp126 = var_t2_228;
            if (func_global_asm_8061F53C(arg0, arg1, arg2, arg3, arg4, arg5, arg6) != 0) {
                M2C_FIELD(temp_s0_200, u8 *, 0xF3) = 2U;
            } else if (M2C_FIELD(temp_s0_200, s32 *, 0x44) != 0) {
                M2C_FIELD(temp_s0_200, u8 *, 0xF3) = 4U;
            } else {
                temp_v1_532 = M2C_FIELD(temp_s0_200, u8 *, 0xF3);
                if ((temp_v1_532 == 3) || (temp_v1_532 == 2)) {
                    sp110 = var_t1_213;
                    sp126 = var_t2_228;
                    func_global_asm_806224CC(arg0, (Actor *) arg7);
                } else if (temp_v1_532 == 5) {
                    temp_v0_552 = ((Actor *) arg7)->control_state;
                    switch ((s32) temp_v0_552) {    /* switch 2; irregular */
                    case 0x37:                      /* switch 2 */
                    case 0x43:                      /* switch 2 */
                    case 0x4E:                      /* switch 2 */
                    case 0x4F:                      /* switch 2 */
                    case 0x51:                      /* switch 2 */
                    case 0x7F:                      /* switch 2 */
                    case 0x81:                      /* switch 2 */
                    case 0x82:                      /* switch 2 */
                        break;
                    default:                        /* switch 2 */
                    case 0x38:                      /* switch 2 */
                    case 0x39:                      /* switch 2 */
                    case 0x3A:                      /* switch 2 */
                    case 0x3B:                      /* switch 2 */
                    case 0x3C:                      /* switch 2 */
                    case 0x3D:                      /* switch 2 */
                    case 0x3E:                      /* switch 2 */
                    case 0x3F:                      /* switch 2 */
                    case 0x40:                      /* switch 2 */
                    case 0x41:                      /* switch 2 */
                    case 0x42:                      /* switch 2 */
                    case 0x44:                      /* switch 2 */
                    case 0x45:                      /* switch 2 */
                    case 0x46:                      /* switch 2 */
                    case 0x47:                      /* switch 2 */
                    case 0x48:                      /* switch 2 */
                    case 0x49:                      /* switch 2 */
                    case 0x4A:                      /* switch 2 */
                    case 0x4B:                      /* switch 2 */
                    case 0x4C:                      /* switch 2 */
                    case 0x4D:                      /* switch 2 */
                    case 0x50:                      /* switch 2 */
                        sp110 = var_t1_213;
                        sp126 = var_t2_228;
                        func_global_asm_80622334(arg0, (s16) (s32) D_global_asm_807476A8);
                        M2C_FIELD(temp_s0_200, u8 *, 0xF3) = 1U;
                        M2C_FIELD(temp_s0_200, s32 *, 0xAC) = (s32) (M2C_FIELD(temp_s0_200, s32 *, 0xAC) | 0x20);
                        M2C_FIELD(temp_s0_200, f32 *, 0xC) = -32768.0f;
                        break;
                    }
                }
            }
        }
        M2C_FIELD(temp_s0_200, s32 *, 0xAC) = (s32) (M2C_FIELD(temp_s0_200, s32 *, 0xAC) & 0xFFFBFFFF);
    }
    if (temp_t0_206 != 0) {
        if (temp_t0_206 == 1) {
            temp_v0_616 = var_t1_213->command;
            sp5C = (s32) temp_v0_616;
            if (temp_v0_616 == 7) {
                temp_a1_632 = D_global_asm_807476FC->camera_bank[D_global_asm_807476F4].point_array;
                temp_a0_637 = D_global_asm_807476FC->function_bank;
                var_t1_213 = &temp_a0_637[M2C_FIELD(&temp_a1_632[D_global_asm_807F5CF0], s16 *, 0)];
                temp_v1_645 = var_t1_213->command;
                if ((temp_v1_645 == 8) || (temp_v1_645 == 0xC)) {
                    var_t1_213 = &temp_a0_637[M2C_FIELD(&temp_a1_632[D_global_asm_807F5CF0], s16 *, 2)];
                }
                if (D_global_asm_807F5CFC == (f32) (D_global_asm_807F5CEC + 1)) {
                    D_global_asm_807F5D18 = *arg1;
                    D_global_asm_807F5D1C = *arg2;
                    D_global_asm_807F5D20 = *arg3;
                    D_global_asm_807F5D24 = *arg4;
                    D_global_asm_807F5D28 = *arg5;
                    D_global_asm_807F5D2C = *arg6;
                }
            } else if (D_global_asm_807F5CFC == (f32) (D_global_asm_807F5CEC + 1)) {
                D_global_asm_807F5D24 = *arg4 - *arg1;
                D_global_asm_807F5D28 = *arg5 - *arg2;
                D_global_asm_807F5D2C = *arg6 - *arg3;
            }
            if (sp5C == 7) {
                ((Actor *) arg7)->unk168 = 0;
                ((Actor *) arg7)->unk160 = 0.0;
                spFC = 0;
                spFD = 0;
                var_f2_739 = 1.0f;
                temp_v0_740 = ((Actor *) arg7)->unk168 + 1;
                if (temp_v0_740 >= var_t2_228) {
                    spFE = (s8) var_t2_228;
                } else {
                    spFE = temp_v0_740;
                }
                temp_v0_749 = ((Actor *) arg7)->unk168 + 2;
                if (temp_v0_749 >= var_t2_228) {
                    spFF = (s8) var_t2_228;
                } else {
                    spFF = temp_v0_749;
                }
            } else {
                var_f2_739 = D_global_asm_807F5D00;
            }
            temp_v1_762 = var_t1_213->command;
            switch (temp_v1_762) {                  /* switch 3 */
            case 10:                                /* switch 3 */
            case 15:                                /* switch 3 */
            case 16:                                /* switch 3 */
                temp_v0_774 = M2C_FIELD(var_t1_213, s16 *, 0xA);
                spD4 = (f32) temp_v0_774 + ((f32) (M2C_FIELD(var_t1_213, s16 *, 8) - temp_v0_774) * var_f2_739);
                temp_v1_786 = M2C_FIELD(var_t1_213, s16 *, 0xE);
                temp_f10_793 = (f32) temp_v1_786 + ((f32) (M2C_FIELD(var_t1_213, s16 *, 0xC) - temp_v1_786) * var_f2_739);
                spD0 = temp_f10_793;
                spDC = var_f2_739;
                sp110 = var_t1_213;
                temp_v0_798 = func_global_asm_806CC284(M2C_FIELD(var_t1_213, s16 *, 6), M2C_FIELD(var_t1_213, s16 *, 4), var_f2_739);
                spCE = temp_v0_798;
                spF8 = (func_global_asm_80612794((s16) (((Actor *) arg7)->y_rotation - temp_v0_798)) * spD4) + ((Actor *) arg7)->position.f[0];
                temp_v0_822 = var_t1_213->params;
                spF0 = (func_global_asm_80612790((s16) (((Actor *) arg7)->y_rotation - spCE)) * spD4) + ((Actor *) arg7)->position.f[2];
                spF4 = ((Actor *) arg7)->position.f[1] + temp_f10_793;
                temp_v1_830 = M2C_FIELD(temp_v0_822, u8 *, 0xD);
                var_f4_833 = (f32) temp_v1_830;
                if ((s32) temp_v1_830 < 0) {
                    var_f4_833 += 4294967296.0f;
                }
                character_change_array[M2C_FIELD(temp_s0_200, u8 *, 0xFB)].fov_y = var_f4_833 + ((f32) (M2C_FIELD(temp_v0_822, u8 *, 0xC) - temp_v1_830) * var_f2_739);
                if (var_t1_213->command == 0x10) {
                    spEC = spF8 + D_global_asm_807F5D24;
                    spE8 = spF4 + D_global_asm_807F5D28;
                    spE4 = spF0 + D_global_asm_807F5D2C;
                } else {
block_135:
                    if ((u8) D_global_asm_807F5CFA == 0) {
                        spEC = (func_global_asm_80612794(((Actor *) arg7)->y_rotation) * (f32) D_global_asm_807F5CEE) + ((Actor *) arg7)->position.f[0];
                        spE4 = (func_global_asm_80612790(((Actor *) arg7)->y_rotation) * (f32) D_global_asm_807F5CEE) + ((Actor *) arg7)->position.f[2];
                        temp_v0_1464 = ((Actor *) arg7)->unk15E;
                        if (temp_v0_1464 != 0) {
                            spE8 = ((Actor *) arg7)->position.f[1] + (f32) temp_v0_1464;
                        } else {
                            spE8 = ((Actor *) arg7)->position.f[1];
                        }
                    } else {
                        getBonePosition(D_global_asm_807F5CE8, (s32) (u8) D_global_asm_807F5CFA, &spEC, &spE8, &spE4);
                    }
                }
                break;
            case 1:                                 /* switch 3 */
                spF8 = (f32) M2C_FIELD(var_t1_213, s16 *, 4);
                spF4 = (f32) M2C_FIELD(var_t1_213, s16 *, 6);
                spF0 = (f32) M2C_FIELD(var_t1_213, s16 *, 8);
                goto block_135;
            case 2:                                 /* switch 3 */
                temp_f0_900 = ((Actor *) arg7)->position.f[2] - (f32) M2C_FIELD(var_t1_213, s16 *, 8);
                temp_f2_903 = ((Actor *) arg7)->position.f[0] - (f32) M2C_FIELD(var_t1_213, s16 *, 4);
                sp110 = var_t1_213;
                temp_f14_907 = ((Actor *) arg7)->position.f[1] - (f32) M2C_FIELD(var_t1_213, s16 *, 6);
                temp_v0_916 = var_t1_213->params;
                temp_f2_924 = (f64) ((f32) M2C_FIELD(temp_v0_916, s16 *, 6) / sqrtf((temp_f0_900 * temp_f0_900) + ((temp_f2_903 * temp_f2_903) + (temp_f14_907 * temp_f14_907))));
                if (temp_f2_924 > 1.0) {
                    var_f14_932 = (f32) 1.0;
                } else {
                    var_f14_932 = (f32) temp_f2_924;
                }
                temp_f0_936 = ((Actor *) arg7)->position.f[0];
                spF8 = (((f32) M2C_FIELD(temp_v0_916, s16 *, 0) - temp_f0_936) * var_f14_932) + temp_f0_936;
                temp_f12_945 = ((Actor *) arg7)->floor;
                spF4 = (((f32) M2C_FIELD(temp_v0_916, s16 *, 2) - temp_f12_945) * var_f14_932) + temp_f12_945;
                temp_f2_954 = ((Actor *) arg7)->position.f[2];
                spF0 = (((f32) M2C_FIELD(temp_v0_916, s16 *, 4) - temp_f2_954) * var_f14_932) + temp_f2_954;
                goto block_135;
            case 3:                                 /* switch 3 */
                temp_a0_964 = M2C_FIELD(var_t1_213, s16 *, 6);
                temp_v0_965 = M2C_FIELD(var_t1_213, s16 *, 4);
                temp_v1_975 = M2C_FIELD(var_t1_213, s16 *, 8);
                func_global_asm_8061F2B8(((Actor *) arg7)->position.f[0], ((Actor *) arg7)->position.f[1], ((Actor *) arg7)->position.f[2], (f32) temp_v0_965, (f32) temp_a0_964, (f32) temp_v1_975, (f32) (temp_v0_965 + M2C_FIELD(var_t1_213, s16 *, 0xA)), (f32) (temp_a0_964 + M2C_FIELD(var_t1_213, s16 *, 0xC)), (f32) (temp_v1_975 + M2C_FIELD(var_t1_213, s16 *, 0xE)), &spF8, &spF4, &spF0);
                goto block_135;
            case 17:                                /* switch 3 */
                spF8 = *arg1;
                spF4 = *arg2;
                spF0 = *arg3;
                goto block_135;
            case 4:                                 /* switch 3 */
                temp_v0_1021 = var_t1_213->params[1];
                temp_a0_1025 = ((u8) spFC * 0xE) + temp_v0_1021;
                temp_a1_1032 = (spFD * 0xE) + temp_v0_1021;
                temp_a2_1039 = ((u8) spFE * 0xE) + temp_v0_1021;
                temp_t0_1048 = ((u8) spFF * 0xE) + temp_v0_1021;
                spAC = temp_t0_1048;
                spB0 = temp_a2_1039;
                spB4 = temp_a1_1032;
                spB8 = temp_a0_1025;
                spF8 = func_global_asm_80627A00(((Actor *) arg7)->unk160, (f32) *temp_a0_1025, temp_a0_1025, temp_a1_1032, temp_a2_1039, (f32) *temp_a1_1032, (f32) *temp_a2_1039, (f32) *temp_t0_1048);
                spF4 = func_global_asm_80627A00(((Actor *) arg7)->unk160, (f32) M2C_FIELD(spB8, s16 *, 2), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spB0, s16 *, 2)), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spAC, s16 *, 2)));
                spF0 = func_global_asm_80627A00(((Actor *) arg7)->unk160, (f32) M2C_FIELD(spB8, s16 *, 4), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spB0, s16 *, 4)), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spAC, s16 *, 4)));
                spEC = func_global_asm_80627A00(((Actor *) arg7)->unk160, (f32) M2C_FIELD(spB8, s16 *, 6), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spB0, s16 *, 6)), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spAC, s16 *, 6)));
                spE8 = func_global_asm_80627A00(((Actor *) arg7)->unk160, (f32) M2C_FIELD(spB8, s16 *, 8), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spB0, s16 *, 8)), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spAC, s16 *, 8)));
                spE4 = func_global_asm_80627A00(((Actor *) arg7)->unk160, (f32) M2C_FIELD(spB8, s16 *, 0xA), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spB0, s16 *, 0xA)), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spAC, s16 *, 0xA)));
                temp_t8_1171 = M2C_FIELD(spB8, u8 *, 0xC);
                var_f14_1177 = (f32) temp_t8_1171;
                if ((s32) temp_t8_1171 < 0) {
                    var_f14_1177 += 4294967296.0f;
                }
                if ((s32) M2C_FIELD(spB4, u8 *, 0xC) < 0) {

                }
                if ((s32) M2C_FIELD(spB0, u8 *, 0xC) < 0) {

                }
                temp_t6_1204 = M2C_FIELD(spAC, u8 *, 0xC);
                var_f10_1207 = (f32) temp_t6_1204;
                if ((s32) temp_t6_1204 < 0) {
                    var_f10_1207 += 4294967296.0f;
                }
                character_change_array[M2C_FIELD(temp_s0_200, u8 *, 0xFB)].fov_y = func_global_asm_80627A00(((Actor *) arg7)->unk160, var_f14_1177, M2C_BITWISE(s16 *, var_f10_1207));
                if (D_global_asm_807476E4 == 0) {
                    arg0->x_rotation = (s16) (s32) (((f64) func_global_asm_80627A00(((Actor *) arg7)->unk160, (f32) M2C_FIELD(spB8, s8 *, 0xD), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spB0, s8 *, 0xD)), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spAC, s8 *, 0xD))) / 127.0) * 2048.0);
                }
                break;
            case 5:                                 /* switch 3 */
                temp_v0_1263 = var_t1_213->params[1];
                temp_a0_1269 = (spFD * 8) + temp_v0_1263;
                temp_a1_1270 = ((u8) spFE * 8) + temp_v0_1263;
                temp_v1_1276 = ((u8) spFC * 8) + temp_v0_1263;
                temp_a2_1281 = ((u8) spFF * 8) + temp_v0_1263;
                sp9C = temp_a2_1281;
                spA0 = temp_a1_1270;
                spA4 = temp_a0_1269;
                spA8 = temp_v1_1276;
                spF8 = func_global_asm_80627A00(((Actor *) arg7)->unk160, (f32) *temp_v1_1276, temp_a0_1269, temp_a1_1270, temp_a2_1281, (f32) *temp_a0_1269, (f32) *temp_a1_1270, (f32) *temp_a2_1281);
                spF4 = func_global_asm_80627A00(((Actor *) arg7)->unk160, (f32) M2C_FIELD(spA8, s16 *, 2), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spA0, s16 *, 2)), M2C_BITWISE(s16 *, (f32) M2C_FIELD(sp9C, s16 *, 2)));
                spF0 = func_global_asm_80627A00(((Actor *) arg7)->unk160, (f32) M2C_FIELD(spA8, s16 *, 4), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spA0, s16 *, 4)), M2C_BITWISE(s16 *, (f32) M2C_FIELD(sp9C, s16 *, 4)));
                temp_t4_1344 = M2C_FIELD(spA8, u8 *, 6);
                var_f14_1350 = (f32) temp_t4_1344;
                if ((s32) temp_t4_1344 < 0) {
                    var_f14_1350 += 4294967296.0f;
                }
                if ((s32) M2C_FIELD(spA4, u8 *, 6) < 0) {

                }
                if ((s32) M2C_FIELD(spA0, u8 *, 6) < 0) {

                }
                temp_t9_1377 = M2C_FIELD(sp9C, u8 *, 6);
                var_f4_1380 = (f32) temp_t9_1377;
                if ((s32) temp_t9_1377 < 0) {
                    var_f4_1380 += 4294967296.0f;
                }
                character_change_array[M2C_FIELD(temp_s0_200, u8 *, 0xFB)].fov_y = func_global_asm_80627A00(((Actor *) arg7)->unk160, var_f14_1350, M2C_BITWISE(s16 *, var_f4_1380));
                if (D_global_asm_807476E4 == 0) {
                    arg0->x_rotation = (s16) (s32) (((f64) func_global_asm_80627A00(((Actor *) arg7)->unk160, (f32) M2C_FIELD(spA8, s8 *, 7), M2C_BITWISE(s16 *, (f32) M2C_FIELD(spA0, s8 *, 7)), M2C_BITWISE(s16 *, (f32) M2C_FIELD(sp9C, s8 *, 7))) / 127.0) * 2048.0);
                }
                goto block_135;
            }
            if (sp5C == 7) {
                temp_f10_1518 = (f32) ((f64) func_global_asm_80612794((s16) (s32) ((D_global_asm_807F5D00 * 1024.0f) + 3072.0f)) + 1.0);
                sp98 = temp_f10_1518;
                temp_s0_1527 = func_global_asm_80665DE0(D_global_asm_807F5D24, D_global_asm_807F5D2C, D_global_asm_807F5D18, D_global_asm_807F5D20);
                temp_s1_1545 = func_global_asm_80665DE0(spEC, spE4, spF8, spF0);
                sp90 = func_global_asm_80665E94(D_global_asm_807F5D18, D_global_asm_807F5D1C, D_global_asm_807F5D20, D_global_asm_807F5D24, D_global_asm_807F5D28, D_global_asm_807F5D2C, 0);
                sp8C = func_global_asm_80665E94(spF8, spF4, spF0, spEC, spE8, spE4, 0);
                temp_s0_1574 = func_global_asm_806CC284(temp_s1_1545, temp_s0_1527, sp98);
                temp_f2_1583 = spEC - spF8;
                sp84 = func_global_asm_80622ABC(sp8C, sp90, sp98);
                temp_f14_1585 = spE4 - spF0;
                temp_f2_1598 = D_global_asm_807F5D24 - D_global_asm_807F5D18;
                sp64 = sqrtf((temp_f2_1583 * temp_f2_1583) + (temp_f14_1585 * temp_f14_1585));
                temp_f14_1601 = D_global_asm_807F5D2C - D_global_asm_807F5D20;
                temp_f2_1611 = spEC - spF8;
                sp68 = sqrtf((temp_f2_1598 * temp_f2_1598) + (temp_f14_1601 * temp_f14_1601));
                temp_f14_1613 = spE4 - spF0;
                temp_f2_1626 = spEC - spF8;
                sp80 = ((sp68 - sqrtf((temp_f2_1611 * temp_f2_1611) + (temp_f14_1613 * temp_f14_1613))) * temp_f10_1518) + sp64;
                temp_f16_1633 = spE8 - spF4;
                temp_f14_1636 = spE4 - spF0;
                temp_f2_1649 = D_global_asm_807F5D24 - D_global_asm_807F5D18;
                temp_f16_1652 = D_global_asm_807F5D28 - D_global_asm_807F5D1C;
                sp64 = sqrtf((temp_f2_1626 * temp_f2_1626) + (temp_f16_1633 * temp_f16_1633) + (temp_f14_1636 * temp_f14_1636));
                temp_f14_1658 = D_global_asm_807F5D2C - D_global_asm_807F5D20;
                temp_f2_1667 = spEC - spF8;
                temp_f16_1670 = spE8 - spF4;
                sp68 = sqrtf((temp_f2_1649 * temp_f2_1649) + (temp_f16_1652 * temp_f16_1652) + (temp_f14_1658 * temp_f14_1658));
                temp_f14_1673 = spE4 - spF0;
                temp_f4_1692 = ((sp68 - sqrtf((temp_f2_1667 * temp_f2_1667) + (temp_f16_1670 * temp_f16_1670) + (temp_f14_1673 * temp_f14_1673))) * sp98) + sp64;
                sp7C = temp_f4_1692;
                *arg1 = ((D_global_asm_807F5D18 - spF8) * sp98) + spF8;
                *arg2 = ((D_global_asm_807F5D1C - spF4) * sp98) + spF4;
                *arg3 = ((D_global_asm_807F5D20 - spF0) * sp98) + spF0;
                *arg4 = (func_global_asm_80612794(temp_s0_1574) * sp80) + *arg1;
                *arg6 = (func_global_asm_80612790(temp_s0_1574) * sp80) + *arg3;
                *arg5 = (func_global_asm_80612D1C(sp84) * temp_f4_1692) + *arg2;
                return;
            }
            if ((sp5C != 8) && (sp5C != 0xC) && (sp5C != 6)) {
                *arg1 = spF8;
                *arg2 = spF4;
                *arg3 = spF0;
                *arg4 = spEC;
                *arg5 = spE8;
                *arg6 = spE4;
            }
        }
    } else {
        temp_t7_1770 = M2C_FIELD(temp_s0_200, u8 *, 0xF3);
        switch (temp_t7_1770) {                     /* switch 4 */
        case 4:                                     /* switch 4 */
        case 6:                                     /* switch 4 */
            func_global_asm_806227F0((Struct806227F0_arg0 *) temp_s0_200, arg4, arg5, arg6);
            func_global_asm_806225D4(arg0, arg1, arg2, arg3);
            func_global_asm_8061B7E0(arg0, (Struct8061B7E0 *) temp_s0_200, *arg1, *arg3);
            break;
        case 8:                                     /* switch 4 */
            func_global_asm_80621E9C(temp_s0_200, arg4, arg5, arg6);
            func_global_asm_806225D4(arg0, arg1, arg2, arg3);
            break;
        case 7:                                     /* switch 4 */
            func_global_asm_80621E9C(temp_s0_200, arg4, arg5, arg6);
            break;
        case 2:                                     /* switch 4 */
            func_global_asm_8062210C((Struct8062210C *) temp_s0_200, arg4, (s32) arg5, arg6, (f32) (u8) D_global_asm_807476B4);
            if (current_map == MAP_KROOLS_SHOE) {
                *arg5 += 50.0f;
            }
            if ((M2C_FIELD(temp_s0_200, s16 *, 0xC8) != 0) || (M2C_FIELD(temp_s0_200, s16 *, 0xCA) != 0)) {
                temp_f0_1862 = *arg3 - *arg6;
                temp_f2_1864 = *arg1 - *arg4;
                func_global_asm_80626CAC(temp_s0_200, arg4, arg6, *arg1, *arg3, (f32) (s32) sqrtf((temp_f0_1862 * temp_f0_1862) + (temp_f2_1864 * temp_f2_1864)));
            }
            if (M2C_FIELD(temp_s0_200, u8 *, 0xF2) != 0) {
                func_global_asm_8061EDA0((Struct8061EDA0 *) temp_s0_200, arg1, arg2, arg3, M2C_FIELD(temp_s0_200, s32 *, 0xC0), 0U);
            }
            func_global_asm_8061B7E0(arg0, (Struct8061B7E0 *) temp_s0_200, *arg1, *arg3);
            break;
        case 3:                                     /* switch 4 */
        case 11:                                    /* switch 4 */
            func_global_asm_806228BC(arg0, arg1, arg2, arg3, arg4, arg5, arg6);
            if (M2C_FIELD(temp_s0_200, u8 *, 0xF2) != 0) {
                func_global_asm_8061EDA0((Struct8061EDA0 *) temp_s0_200, arg1, arg2, arg3, M2C_FIELD(temp_s0_200, s32 *, 0xC0), 0U);
            }
            func_global_asm_8061B7E0(arg0, (Struct8061B7E0 *) temp_s0_200, *arg1, *arg3);
            break;
        case 5:                                     /* switch 4 */
        case 10:                                    /* switch 4 */
        case 12:                                    /* switch 4 */
            *arg4 = ((Actor *) arg7)->position.f[0];
            *arg6 = ((Actor *) arg7)->position.f[2];
            temp_v0_1946 = ((Actor *) arg7)->control_state;
            if (((temp_v0_1946 == 0x37) || (temp_v0_1946 == 0x43) || (temp_v0_1946 == 0x4F) || (temp_v0_1946 == 0x7F) || (temp_v0_1946 == 0x81)) && (D_global_asm_807FBB64 & 0x20) && (D_global_asm_807F5CD0 >= 0xC9)) {
                *arg5 = (func_global_asm_80612794(arg0->z_rotation) * -20.0f) + ((Actor *) arg7)->position.f[1];
            } else {
                *arg5 = ((Actor *) arg7)->position.f[1];
            }
            func_global_asm_8062133C(arg0, (Actor *) arg7, arg1, arg2, arg3, 0.0f);
            break;
        case 13:                                    /* switch 4 */
            *arg4 = ((Actor *) arg7)->position.f[0];
            temp_v1_1998 = ((Actor *) arg7)->unk15E;
            var_v0_2001 = temp_v1_1998;
            if ((s32) temp_v1_1998 >= 0x15) {
                var_v0_2001 = 0x14;
            }
            *arg5 = (f32) var_v0_2001 + ((Actor *) arg7)->position.f[1];
            *arg6 = ((Actor *) arg7)->position.f[2];
            func_global_asm_8062133C(arg0, (Actor *) arg7, arg1, arg2, arg3, 30.0f);
            break;
        case 1:                                     /* switch 4 */
            temp_t6_2027 = ((Actor *) arg7)->control_state;
            var_f12_2031 = 0.0f;
            var_f2_2033 = 0.0f;
            switch (temp_t6_2027) {                 /* switch 5 */
            case 0x6E:                              /* switch 5 */
            case 0x6F:                              /* switch 5 */
                temp_t9_2044 = gCurrentActorPointer->unk15E;
                var_f2_2033 = (f32) temp_t9_2044;
                if ((s32) temp_t9_2044 < 0) {
                    var_f2_2033 += 4294967296.0f;
                }
                break;
            case 0x52:                              /* switch 5 */
            case 0x54:                              /* switch 5 */
                temp_t4_2057 = gCurrentActorPointer->unk15E;
                var_f2_2033 = (f32) temp_t4_2057;
                if ((s32) temp_t4_2057 < 0) {
                    var_f2_2033 += 4294967296.0f;
                }
                break;
            case 0x59:                              /* switch 5 */
                if (!(D_global_asm_807FBB68 & 2)) {
                    if ((M2C_FIELD(temp_s0_200, s32 *, 0xAC) & 0x2000) && !(((Actor *) arg7)->unk6A & 0x80)) {
                        var_f2_2033 = M2C_FIELD(temp_s0_200, f32 *, 0x98) + -10.0f;
                    }
                } else {
block_186:
                    if (D_global_asm_807FBB64 & 1) {
                        if ((s32) M2C_FIELD(temp_s0_200, u8 *, 0xEF) >= 2) {
                            var_f2_2033 = 30.0f;
                        }
                        if (M2C_FIELD(temp_s0_200, s32 *, 0xAC) & 0x10000) {
                            sp70 = var_f2_2033;
                            addActorToTextOverlayRenderArray(func_global_asm_8068D8C8, arg0, 3U);
                            var_f12_2031 = (f32) ((f64) M2C_FIELD(temp_s0_200, f32 *, 0xA0) / 10.0);
                        }
                    }
                }
                break;
            default:                                /* switch 5 */
                var_f12_2031 = (f32) ((f64) M2C_FIELD(temp_s0_200, f32 *, 0xA0) / 3.0);
                goto block_186;
            }
            if (M2C_FIELD(temp_s0_200, u8 *, 0xFC) != 0) {
                var_f12_2031 = 0.0f;
            }
            temp_f0_2131 = M2C_FIELD(temp_s0_200, f32 *, 0x94);
            M2C_FIELD(temp_s0_200, f32 *, 0x94) = (f32) ((f64) temp_f0_2131 + ((f64) (var_f12_2031 - temp_f0_2131) * 0.1));
            sp70 = var_f2_2033;
            func_global_asm_8062210C((Struct8062210C *) temp_s0_200, arg4, (s32) arg5, arg6, M2C_FIELD(temp_s0_200, f32 *, 0x94));
            func_global_asm_8062133C(arg0, (Actor *) arg7, arg1, arg2, arg3, M2C_FIELD(temp_s0_200, f32 *, 0x94));
            if (current_map == MAP_CASTLE) {
                sp70 = var_f2_2033;
                func_global_asm_8061B660((Struct8061B660 *) temp_s0_200, arg1, arg2, arg3, 3.0f, 5.0f, 40.0f, 60.0f);
            }
            *arg5 += var_f2_2033;
            break;
        }
        if ((D_global_asm_807476B8 != 0) && (((Actor *) arg7)->position.f[1] < (f32) D_global_asm_807476B8)) {
            *arg1 = sp10C;
            *arg2 = sp108;
            *arg3 = sp104;
            return;
        }
        if ((D_global_asm_807476BC != 0) && ((f32) D_global_asm_807476BC < ((Actor *) arg7)->position.f[1])) {
            *arg2 = sp108;
        }
    }
}
#endif

#if 1 // NMDRAFT func_global_asm_80624978
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_80624978.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern f32 D_global_asm_807F5CCC;

void func_global_asm_80624978(void *arg0, s16 arg1, s32 arg2) {
    s16 sp36;
    s32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 temp_f16_100;
    f32 temp_f4_193;
    f32 var_f0_232;
    f32 var_f12_110;
    f32 var_f2_149;
    f32 var_f4_87;
    s16 temp_t1_58;
    s16 var_t0_55;
    s32 var_v0_77;
    s32 var_v1_64;
    u8 temp_t6_151;

    var_t0_55 = M2C_FIELD(arg0, s16 *, 0xB2);
    temp_t1_58 = arg2 - var_t0_55;
    if (temp_t1_58 > 0) {
        var_v1_64 = temp_t1_58 & 0xFFFF;
    } else {
        var_v1_64 = -temp_t1_58 & 0xFFFF;
    }
    if (var_v1_64 >= 0x801) {
        var_v0_77 = (0x1000 - var_v1_64) & 0xFFFF;
    } else {
        var_v0_77 = var_v1_64 & 0xFFFF;
    }
    var_f4_87 = (f32) var_v0_77;
    if (var_v0_77 < 0) {
        var_f4_87 += 4294967296.0f;
    }
    temp_f16_100 = (((f32) arg1 / 3000.0f) * var_f4_87) + 5.7f;
    if ((((M2C_FIELD(arg0, s32 *, 0xAC) & 4) || (M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x58) == 8)) && ((var_f12_110 = (f32) var_v1_64, !(var_f12_110 >= 569.0f)) || !(var_f12_110 <= 3527.0f))) || (var_f12_110 = (f32) var_v1_64, ((D_global_asm_807FBB64 & 0x8000) != 0)) || (M2C_FIELD(M2C_FIELD(arg0, void **, 0), u8 *, 0x154) == 0x82)) {
        var_f2_149 = D_global_asm_807F5CCC;
    } else {
        temp_t6_151 = M2C_FIELD(arg0, u8 *, 0xF3);
        switch (temp_t6_151) {
        case 1:
        case 5:
            if ((var_f12_110 >= 569.0f) && (var_f12_110 <= 3527.0f)) {
                sp20 = var_v1_64;
                sp36 = temp_t1_58;
                sp18 = var_f12_110;
                sp1C = temp_f16_100;
                temp_f4_193 = func_global_asm_80612790((s16) (s32) (((var_f12_110 - 569.0f) / 2958.0f) * 4096.0f)) * 0.5f;
                var_t0_55 = M2C_FIELD(arg0, s16 *, 0xB2);
                var_f2_149 = temp_f4_193 + 0.5f;
            } else if (var_v1_64 < 0x14) {
                var_f2_149 = var_f12_110 / 20.0f;
            } else {
                var_f2_149 = 1.0f;
            }
            break;
        case 10:
            var_f2_149 = 6.0f;
            break;
        case 12:
            var_f2_149 = 8.0f;
            break;
        case 13:
            var_f2_149 = 15.0f;
            break;
        default:
            var_f2_149 = 1.0f;
            break;
        }
    }
    var_f0_232 = temp_f16_100 * var_f2_149;
    if (var_f12_110 < var_f0_232) {
        var_f0_232 = var_f12_110;
    }
    if (temp_t1_58 != 0) {
        if (((temp_t1_58 > 0) && (var_v1_64 < 0x800)) || ((temp_t1_58 < 0) && (var_v1_64 >= 0x800))) {
            M2C_FIELD(arg0, s16 *, 0xB2) = (s16) (s32) ((f32) var_t0_55 + var_f0_232);
        } else {
            M2C_FIELD(arg0, s16 *, 0xB2) = (s16) (s32) ((f32) var_t0_55 - var_f0_232);
        }
        var_t0_55 = M2C_FIELD(arg0, s16 *, 0xB2);
    }
    M2C_FIELD(arg0, s16 *, 0xB2) = (s16) (var_t0_55 & 0xFFF);
}
#endif

#if 1 // NMDRAFT func_global_asm_80624CA4
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_80624CA4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern f32 D_global_asm_807476A0;

void func_global_asm_80624CA4(void *arg0) {
    void *sp2C;
    f32 sp1C;
    f32 temp_f0_189;
    f32 temp_f0_335;
    f32 temp_f2_192;
    f32 var_f0_165;
    f32 var_f12_349;
    f32 var_f12_362;
    f32 var_f16_337;
    f32 var_f2_528;
    f64 temp_f0_356;
    f64 temp_f0_420;
    f64 temp_f12_206;
    f64 temp_f18_555;
    f64 temp_f2_371;
    f64 temp_f2_421;
    f64 temp_f4_523;
    f64 var_f0_212;
    f64 var_f6_373;
    s16 var_v0_479;
    s32 temp_t3_368;
    u8 temp_t2_367;
    u8 temp_t6_151;
    u8 temp_t8_486;
    u8 temp_v0_306;
    u8 temp_v0_365;
    u8 temp_v0_393;
    void *temp_a1_150;
    void *temp_v0_172;
    void *temp_v1_152;

    temp_a1_150 = M2C_FIELD(arg0, void **, 0x174);
    temp_t6_151 = M2C_FIELD(temp_a1_150, u8 *, 0xF3);
    temp_v1_152 = M2C_FIELD(temp_a1_150, void **, 0);
    switch (temp_t6_151) {                          /* switch 1 */
    case 6:                                         /* switch 1 */
    case 9:                                         /* switch 1 */
        var_f0_165 = 1.0f;
        D_global_asm_807476A0 = 1.0f;
block_56:
        D_global_asm_807476A4 = var_f0_165;
        break;
    case 4:                                         /* switch 1 */
    case 8:                                         /* switch 1 */
        temp_v0_172 = temp_a1_150 + 0x44;
        D_global_asm_807476A0 = M2C_FIELD(temp_v0_172, f32 *, 0x18);
        D_global_asm_807476A4 = M2C_FIELD(temp_v0_172, f32 *, 0x18);
        break;
    case 3:                                         /* switch 1 */
    case 11:                                        /* switch 1 */
        if (M2C_FIELD(temp_v1_152, u8 *, 0x110) == 1) {
            temp_f0_189 = M2C_FIELD(temp_v1_152, f32 *, 0x84) - M2C_FIELD(temp_a1_150, f32 *, 0x8C);
            temp_f2_192 = M2C_FIELD(temp_v1_152, f32 *, 0x7C) - M2C_FIELD(temp_a1_150, f32 *, 0x84);
            temp_f12_206 = (f64) (s32) ((temp_f0_189 * temp_f0_189) + (temp_f2_192 * temp_f2_192)) * 0.001;
            if (temp_f12_206 > 1.0) {
                var_f0_212 = 1.0;
            } else {
                var_f0_212 = temp_f12_206;
            }
            D_global_asm_807476A0 = (f32) ((var_f0_212 * -0.8) + 1.0);
        } else {
            D_global_asm_807476A0 = 0.2f;
        }
        var_f0_165 = 0.3f;
        goto block_56;
    case 2:                                         /* switch 1 */
        var_f0_165 = 0.3f;
        D_global_asm_807476A0 = 0.3f;
        if (M2C_FIELD(temp_v1_152, u8 *, 0x154) == 0x62) {
            var_f0_165 = 0.05f;
            goto block_56;
        }
        if (!(M2C_FIELD(temp_a1_150, s32 *, 0xAC) & 0x80)) {
            goto block_56;
        }
        break;
    case 1:                                         /* switch 1 */
        if ((M2C_FIELD(temp_a1_150, s16 *, 0xB0) != 0) || (M2C_FIELD(temp_a1_150, u8 *, 0xF1) != 0) || (current_map == MAP_GALLEON_SEAL_RACE) || (M2C_FIELD(temp_a1_150, u8 *, 0xF6) != 0)) {
            var_f0_165 = 0.3f;
            D_global_asm_807476A0 = 0.3f;
            goto block_56;
        }
        if (M2C_FIELD(temp_a1_150, u8 *, 0xF7) != 0) {
            var_f0_165 = 0.2f;
            D_global_asm_807476A0 = 0.2f;
            goto block_56;
        }
        if ((M2C_FIELD(temp_a1_150, s32 *, 0xAC) & 4) || (M2C_FIELD(temp_v1_152, s32 *, 0x58) == 8)) {
            var_f0_165 = 0.2f;
            D_global_asm_807476A0 = 0.1f;
            goto block_56;
        }
        temp_v0_306 = M2C_FIELD(temp_v1_152, u8 *, 0x154);
        if (temp_v0_306 == 0x22) {
            var_f0_165 = 0.2f;
            D_global_asm_807476A0 = 0.4f;
            goto block_56;
        }
        if ((temp_v0_306 == 0xE) || (temp_v0_306 == 0x59)) {
            D_global_asm_807476A0 = 0.1f;
            D_global_asm_807476A4 = 0.08f;
        } else {
            temp_f0_335 = M2C_FIELD(arg0, f32 *, 0xB8);
            var_f16_337 = 0.03f;
            if (temp_f0_335 != 0.0f) {
                var_f12_349 = (f32) M2C_FIELD(temp_a1_150, s16 *, 0x10) / temp_f0_335;
            } else {
                var_f12_349 = 0.0f;
            }
            temp_f0_356 = (f64) var_f12_349 / 20.0;
            if (temp_f0_356 > 1.0) {
                var_f12_362 = (f32) 1.0;
            } else {
                var_f12_362 = (f32) temp_f0_356;
            }
            temp_v0_365 = M2C_FIELD(temp_a1_150, u8 *, 0xF8);
            temp_t2_367 = temp_v0_365 - 1;
            if (temp_v0_365 != 0) {
                temp_t3_368 = temp_t2_367 & 0xFF;
                M2C_FIELD(temp_a1_150, u8 *, 0xF8) = temp_t2_367;
                temp_f2_371 = (f64) var_f12_362;
                var_f6_373 = (f64) temp_t3_368;
                if (temp_t3_368 < 0) {
                    var_f6_373 += 4294967296.0;
                }
                var_f12_362 = (f32) (temp_f2_371 + ((1.0 - temp_f2_371) * (var_f6_373 / 30.0)));
            }
            if (((M2C_FIELD(M2C_FIELD(temp_v1_152, void **, 0x174), s32 *, 0x1F0) & 0x800000) || (temp_v0_393 = M2C_FIELD(temp_v1_152, u8 *, 0x154), (temp_v0_393 == 0x1E)) || (temp_v0_393 == 0x1C) || (temp_v0_393 == 0x20) || (temp_v0_393 == 0x1B) || (temp_v0_393 == 0x1A) || (temp_v0_393 == 0x6E) || (temp_v0_393 == 0x3E)) && !(M2C_FIELD(temp_v1_152, u16 *, 0x6A) & 1)) {
                var_f16_337 = 0.3f;
            }
            temp_f0_420 = (f64) var_f16_337;
            temp_f2_421 = (f64) var_f12_362;
            D_global_asm_807476A0 = (f32) (temp_f0_420 + ((0.6 - temp_f0_420) * temp_f2_421));
            D_global_asm_807476A4 = (f32) (temp_f0_420 + ((0.4 - temp_f0_420) * temp_f2_421));
        }
        break;
    case 7:                                         /* switch 1 */
        var_f0_165 = 0.05f;
        D_global_asm_807476A0 = 0.05f;
        goto block_56;
    case 5:                                         /* switch 1 */
        var_f0_165 = 0.2f;
        D_global_asm_807476A0 = 0.2f;
        goto block_56;
    case 10:                                        /* switch 1 */
        var_f0_165 = 0.3f;
        D_global_asm_807476A0 = 0.3f;
        goto block_56;
    case 12:                                        /* switch 1 */
        var_f0_165 = 0.6f;
        D_global_asm_807476A0 = 0.6f;
        goto block_56;
    case 13:                                        /* switch 1 */
        var_f0_165 = 0.2f;
        D_global_asm_807476A0 = 0.2f;
        goto block_56;
    }
    var_v0_479 = M2C_FIELD(temp_a1_150, s16 *, 0xE8);
    if (var_v0_479 != 0) {
        temp_t8_486 = M2C_FIELD(temp_a1_150, u8 *, 0xF3);
        switch (temp_t8_486) {                      /* switch 2 */
        case 3:                                     /* switch 2 */
        case 6:                                     /* switch 2 */
        case 7:                                     /* switch 2 */
        case 8:                                     /* switch 2 */
        case 9:                                     /* switch 2 */
        case 11:                                    /* switch 2 */
            sp1C = 1.0f;
            break;
        case 1:                                     /* switch 2 */
        case 4:                                     /* switch 2 */
        case 5:                                     /* switch 2 */
        case 10:                                    /* switch 2 */
        case 12:                                    /* switch 2 */
        case 13:                                    /* switch 2 */
            sp2C = temp_a1_150;
            temp_f4_523 = (f64) func_global_asm_80612794((s16) (s32) ((1.0 - (f64) ((f32) var_v0_479 / (f32) M2C_FIELD(temp_a1_150, s16 *, 0xEA))) * 1024.0)) * 0.8;
            var_v0_479 = M2C_FIELD(temp_a1_150, s16 *, 0xE8);
            var_f2_528 = (f32) (temp_f4_523 + 0.2);
block_63:
            sp1C = var_f2_528;
            break;
        case 2:                                     /* switch 2 */
            sp2C = temp_a1_150;
            temp_f18_555 = (f64) func_global_asm_80612794((s16) (s32) ((1.0 - (f64) ((f32) var_v0_479 / (f32) M2C_FIELD(temp_a1_150, s16 *, 0xEA))) * 1024.0)) * 0.9;
            var_v0_479 = M2C_FIELD(temp_a1_150, s16 *, 0xE8);
            var_f2_528 = (f32) (temp_f18_555 + 0.1);
            goto block_63;
        }
        M2C_FIELD(temp_a1_150, s16 *, 0xE8) = (s16) (var_v0_479 - 1);
        D_global_asm_807476A0 *= sp1C;
        D_global_asm_807476A4 *= sp1C;
    }
}
#endif

f32 func_global_asm_806252CC(f32 arg0, f32 arg1, f32 arg2) {
    if (arg0 < arg1) {
        arg0 = arg0 + arg2;
        if (arg1 < arg0) {
            arg0 = arg1;
        }
    } else {
        arg0 = arg0 - arg2;
        if (arg0 < arg1) {
            arg0 = arg1;
        }
    }
    return arg0;
}

#if 1 // NMDRAFT func_global_asm_80625320
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_80625320.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_80624CA4(f32, f32);         /* extern */
M2C_UNK func_global_asm_806256D0(Actor *, f32, f32, s32, s32); /* extern */
extern f32 D_global_asm_807476A0;

void func_global_asm_80625320(f32 arg1, Actor *arg0, s32 arg2, s32 arg3, f32 *arg4, f32 *arg5, f32 *arg6) {
    void *sp30;
    void *sp2C;
    f32 sp24;
    f32 sp20;
    f32 temp_f0_122;
    f32 temp_f0_141;
    f32 temp_f12_154;
    f32 temp_f12_33;
    f32 temp_f14_137;
    f32 temp_f2_136;
    f32 temp_f2_32;
    f32 var_f0_39;
    f32 var_f0_80;
    f32 var_f14_0;
    f32 var_f14_149;
    f32 var_f16_97;
    f32 var_f2_208;
    f64 temp_f0_216;
    f64 var_f0_59;
    void *temp_v0_31;
    void *temp_v1_28;

    var_f14_0 = arg1;
    temp_v1_28 = arg0->AAD_as_array[0];
    temp_v0_31 = M2C_FIELD(temp_v1_28, void **, 0);
    temp_f2_32 = M2C_FIELD(temp_v1_28, f32 *, 0xD0);
    temp_f12_33 = M2C_FIELD(temp_v0_31, f32 *, 0x80);
    if (temp_f2_32 < temp_f12_33) {
        var_f0_39 = temp_f12_33 - temp_f2_32;
    } else {
        var_f0_39 = temp_f2_32 - temp_f12_33;
    }
    if (((f64) var_f0_39 * 0.08) > 0.03) {
        if (temp_f2_32 < temp_f12_33) {
            var_f14_0 = temp_f12_33 - temp_f2_32;
            var_f0_59 = (f64) var_f14_0 * 0.08;
        } else {
            var_f14_0 = temp_f2_32 - temp_f12_33;
            var_f0_59 = (f64) var_f14_0 * 0.08;
        }
    } else {
        var_f0_59 = 0.03;
    }
    if (var_f0_59 < 1.0) {
        if (temp_f2_32 < temp_f12_33) {
            var_f0_80 = temp_f12_33 - temp_f2_32;
        } else {
            var_f0_80 = temp_f2_32 - temp_f12_33;
        }
        if (((f64) var_f0_80 * 0.08) > 0.03) {
            if (temp_f2_32 < temp_f12_33) {
                var_f14_0 = temp_f12_33 - temp_f2_32;
                var_f16_97 = (f32) ((f64) var_f14_0 * 0.08);
            } else {
                var_f14_0 = temp_f2_32 - temp_f12_33;
                var_f16_97 = (f32) ((f64) var_f14_0 * 0.08);
            }
        } else {
            var_f16_97 = (f32) 0.03;
        }
    } else {
        var_f16_97 = (f32) 1.0;
    }
    sp2C = temp_v0_31;
    sp30 = temp_v1_28;
    sp24 = var_f16_97;
    func_global_asm_80624CA4(temp_f12_33, var_f14_0);
    temp_f0_122 = M2C_FIELD(temp_v1_28, f32 *, 0xE4);
    M2C_FIELD(temp_v1_28, f32 *, 0xE4) = (f32) ((f64) temp_f0_122 + ((f64) (var_f16_97 - temp_f0_122) * 0.1));
    temp_f2_136 = arg0->position.f[2] - M2C_FIELD(temp_v1_28, f32 *, 0x8C);
    temp_f14_137 = arg0->position.f[0] - M2C_FIELD(temp_v1_28, f32 *, 0x84);
    temp_f0_141 = sqrtf((temp_f2_136 * temp_f2_136) + (temp_f14_137 * temp_f14_137));
    var_f14_149 = temp_f0_141;
    if ((f64) temp_f0_141 < 0.1) {
        var_f14_149 = 0.0f;
    }
    temp_f12_154 = arg0->unkB8;
    if (temp_f12_154 < var_f14_149) {
        sp30 = temp_v1_28;
        arg0->unkB8 = func_global_asm_806252CC(temp_f12_154, var_f14_149, M2C_FIELD(temp_v1_28, f32 *, 0x60));
    } else {
        arg0->unkB8 = var_f14_149;
    }
    sp30 = temp_v1_28;
    arg0->unkEE = func_global_asm_80665DE0(arg0->position.f[0], arg0->position.f[2], M2C_FIELD(temp_v1_28, f32 *, 0x84), M2C_FIELD(temp_v1_28, f32 *, 0x8C));
    arg0->y_rotation = arg0->unkEE;
    if ((M2C_FIELD(temp_v1_28, s16 *, 0xB0) != 0) || (M2C_FIELD(temp_v1_28, u8 *, 0xF1) != 0) || (current_map == MAP_GALLEON_SEAL_RACE) || (M2C_FIELD(temp_v1_28, u8 *, 0xF6) != 0) || (M2C_FIELD(temp_v1_28, s16 *, 0xE8) != 0) || (M2C_FIELD(temp_v1_28, s32 *, 0xAC) & 0x100) || (M2C_FIELD(temp_v1_28, u8 *, 0xF3) != 1)) {
        var_f2_208 = D_global_asm_807476A0;
        M2C_FIELD(temp_v1_28, f32 *, 0xE4) = var_f2_208;
    } else {
        temp_f0_216 = (f64) M2C_FIELD(temp_v1_28, f32 *, 0xE4);
        if (temp_f0_216 > 1.0) {
            var_f2_208 = (f32) 1.0;
        } else {
            var_f2_208 = (f32) temp_f0_216;
        }
    }
    sp30 = temp_v1_28;
    sp20 = var_f2_208;
    func_global_asm_806256D0(arg0, var_f2_208, arg1, arg2, arg3);
    if ((M2C_FIELD(sp2C, u8 *, 0x110) == 1) && (M2C_FIELD(temp_v1_28, s16 *, 0x10) != 0)) {
        func_global_asm_80625994(arg0, 0.5f, arg4, arg5, arg6);
        return;
    }
    if (M2C_FIELD(temp_v1_28, u8 *, 0xF3) == 1) {
        func_global_asm_80625994(arg0, var_f2_208, arg4, arg5, arg6);
        return;
    }
    func_global_asm_80625994(arg0, D_global_asm_807476A4, arg4, arg5, arg6);
}
#endif

#if 1 // NMDRAFT func_global_asm_806256D0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_806256D0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_8061B9B0(f32, f32, void *, void *, f32, f32 *, f32, s32); /* extern */
M2C_UNK func_global_asm_80620B38(void *, f32, f32, void *, f32, void *, f32); /* extern */
extern f32 D_global_asm_807476A0;

void func_global_asm_806256D0(void *arg0, f32 arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    s16 sp5A;
    f32 sp54;
    f32 sp50;
    f32 sp48;
    f32 temp_f0_154;
    f32 temp_f0_188;
    f32 temp_f0_196;
    f32 temp_f0_204;
    f32 temp_f12_116;
    f32 temp_f12_180;
    f32 temp_f14_141;
    f32 temp_f14_200;
    f32 temp_f2_131;
    f32 temp_f2_153;
    f32 temp_f2_191;
    f32 temp_f2_79;
    s16 var_a0_40;
    u8 temp_t7_48;
    void *temp_s0_38;

    temp_s0_38 = M2C_FIELD(arg0, void **, 0x174);
    if (M2C_FIELD(arg0, u8 *, 0xFC) != 0) {
        var_a0_40 = M2C_FIELD(arg0, s16 *, 0xF2);
    } else {
        var_a0_40 = M2C_FIELD(arg0, s16 *, 0xEE);
    }
    sp54 = M2C_FIELD(temp_s0_38, f32 *, 0x84);
    sp50 = M2C_FIELD(temp_s0_38, f32 *, 0x8C);
    temp_t7_48 = M2C_FIELD(temp_s0_38, u8 *, 0xF3);
    switch (temp_t7_48) {
    case 1:
    case 5:
    case 10:
    case 12:
    case 13:
        sp5A = var_a0_40;
        M2C_FIELD(temp_s0_38, f32 *, 0x84) = (f32) (M2C_FIELD(temp_s0_38, f32 *, 0x84) + (D_global_asm_807476A0 * M2C_FIELD(arg0, f32 *, 0xB8) * func_global_asm_80612794(var_a0_40)));
        temp_f2_79 = M2C_FIELD(temp_s0_38, f32 *, 0x88);
        M2C_FIELD(temp_s0_38, f32 *, 0x8C) = (f32) (M2C_FIELD(temp_s0_38, f32 *, 0x8C) + (D_global_asm_807476A0 * M2C_FIELD(arg0, f32 *, 0xB8) * func_global_asm_80612790(var_a0_40)));
        M2C_FIELD(temp_s0_38, f32 *, 0x88) = (f32) (((M2C_FIELD(arg0, f32 *, 0x80) - temp_f2_79) * arg1) + temp_f2_79);
        if ((M2C_FIELD(temp_s0_38, u8 *, 0xF3) != 0xC) && !(D_global_asm_807FBB68 & 2)) {
            func_global_asm_80620B38(arg0, sp54, sp50, temp_s0_38 + 0x84, M2C_FIELD(temp_s0_38, f32 *, 0x88), temp_s0_38 + 0x8C, M2C_FIELD(arg0, f32 *, 0xB8) * D_global_asm_807476A0);
        }
        temp_f12_116 = *arg2;
        *arg2 = (f32) (((f64) (M2C_FIELD(temp_s0_38, f32 *, 0x84) - temp_f12_116) * 0.3) + (f64) temp_f12_116);
        temp_f2_131 = *arg3;
        *arg3 = (f32) (((f64) (M2C_FIELD(temp_s0_38, f32 *, 0x88) - temp_f2_131) * 0.3) + (f64) temp_f2_131);
        temp_f14_141 = *arg4;
        *arg4 = (f32) (((f64) (M2C_FIELD(temp_s0_38, f32 *, 0x8C) - temp_f14_141) * 0.3) + (f64) temp_f14_141);
        if (M2C_FIELD(temp_s0_38, u8 *, 0xF3) != 0xC) {
            temp_f2_153 = *arg3;
            temp_f0_154 = M2C_FIELD(M2C_FIELD(temp_s0_38, void **, 0), f32 *, 0x80);
            if (temp_f2_153 < temp_f0_154) {
                sp48 = temp_f0_154;
            } else {
                sp48 = temp_f2_153;
            }
            if ((func_global_asm_8061B9B0(temp_f12_116, temp_f14_141, arg0, temp_s0_38, *arg2, &sp48, *arg4, 1) != 0) || (sp48 < *arg3)) {
                *arg3 = sp48;
                return;
            }
        } else {
            return;
        }
        break;
    default:
        temp_f12_180 = *arg2;
        temp_f0_188 = ((M2C_FIELD(arg0, f32 *, 0x7C) - temp_f12_180) * D_global_asm_807476A0) + temp_f12_180;
        *arg2 = temp_f0_188;
        M2C_FIELD(temp_s0_38, f32 *, 0x84) = temp_f0_188;
        temp_f2_191 = *arg3;
        temp_f0_196 = ((M2C_FIELD(arg0, f32 *, 0x80) - temp_f2_191) * D_global_asm_807476A0) + temp_f2_191;
        *arg3 = temp_f0_196;
        M2C_FIELD(temp_s0_38, f32 *, 0x88) = temp_f0_196;
        temp_f14_200 = *arg4;
        temp_f0_204 = ((M2C_FIELD(arg0, f32 *, 0x84) - temp_f14_200) * D_global_asm_807476A0) + temp_f14_200;
        *arg4 = temp_f0_204;
        M2C_FIELD(temp_s0_38, f32 *, 0x8C) = temp_f0_204;
        break;
    }
}
#endif

extern f32 D_global_asm_807476A4;

typedef struct {
    u8 unk0[0x78 - 0x0];
    f32 unk78;
    f32 unk7C;
    f32 unk80;
} AAD_80625994;

void func_global_asm_80625994(Actor *arg0, f32 arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    AAD_80625994 *aaD;

    aaD = arg0->additional_actor_data;
    *arg2 = *arg2 + ((aaD->unk78 - *arg2) * D_global_asm_807476A4);
    *arg3 = *arg3 + ((aaD->unk7C - *arg3) * arg1);
    *arg4 = *arg4 + ((aaD->unk80 - *arg4) * D_global_asm_807476A4);
}

extern s16 D_global_asm_807F5CD2;
extern s16 D_global_asm_807F5CD4;
extern s16 D_global_asm_807F5CD8;

s32 func_global_asm_806259FC(s16 arg0, s16 arg1) {
    s16 i;
    s16 j;

    for (i = -1; i < 2; i++) {
        for (j = -1; j < 2; j++) {
            if (arg0 == (arg1 + (i * D_global_asm_807F5CD8) + j)) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

s16 func_global_asm_80625A80(s32 lockRegionIndex) {
    CutsceneBank_LockRegion *lockRegion;

    lockRegion = &D_global_asm_807476FC->lock_regions[lockRegionIndex];
    return ((lockRegion->unk10 - D_global_asm_807F5CD2) / 400) + (((lockRegion->unk14 - D_global_asm_807F5CD4) / 400) * D_global_asm_807F5CD8);
}

void func_global_asm_80625B3C(s16 *arg0, s16 *arg1, s16 *arg2) {
    s16 i;

    *arg0 = 0x7FFF;
    *arg2 = 0x7FFF;
    *arg1 = -0x8000;
    for (i = 0; i < D_global_asm_807476FC->lock_count; i++) {
        if (D_global_asm_807476FC->lock_regions[i].unk10 < *arg0) {
            *arg0 = D_global_asm_807476FC->lock_regions[i].unk10;
        }
        if (*arg1 < D_global_asm_807476FC->lock_regions[i].unk10) {
            *arg1 = D_global_asm_807476FC->lock_regions[i].unk10;
        }
        if (D_global_asm_807476FC->lock_regions[i].unk14 < *arg2) {
            *arg2 = D_global_asm_807476FC->lock_regions[i].unk14;
        }
    }
    *arg0 -= 200;
    *arg1 += 200;
    *arg2 -= 200;
}

#if 1 // NMDRAFT func_global_asm_80625C30
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_80625C30.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s16 D_global_asm_807F5CD6;
extern s16 D_global_asm_807F5CDA;

void func_global_asm_80625C30(void) {
    CutsceneBank_LockRegion *temp_v1_168;
    CutsceneBank_LockRegion *temp_v1_206;
    s16 temp_a0_296;
    s16 temp_t1_142;
    s16 temp_t5_186;
    s16 temp_v0_141;
    s16 temp_v1_196;
    s16 var_a1_155;
    s16 var_a1_281;
    s16 var_s0_107;
    s16 var_s0_134;
    s16 var_s0_245;
    s16 var_s0_283;
    s16 var_v1_108;
    s16 var_v1_288;
    s32 temp_t6_157;
    s32 temp_t6_194;
    s32 temp_t8_114;
    s32 temp_t9_222;
    s32 temp_v0_277;
    s32 temp_v0_301;
    s32 temp_v0_321;
    s32 var_a0_160;
    void *temp_t0_140;
    void *temp_t0_251;
    void *temp_t0_295;
    void *temp_v0_188;
    void *var_v0_158;

    func_global_asm_80625B3C(&D_global_asm_807F5CD2, &D_global_asm_807F5CD6, &D_global_asm_807F5CD4);
    D_global_asm_807F5CD6 = (((s16) D_global_asm_807F5CD6 / 400) * 0x190) + 0x190;
    D_global_asm_807F5CD2 = ((s16) D_global_asm_807F5CD2 / 400) * 0x190;
    D_global_asm_807F5CD8 = (s16) ((s32) (D_global_asm_807F5CD6 - D_global_asm_807F5CD2) / 400);
    D_global_asm_807F5CD4 = ((s16) D_global_asm_807F5CD4 / 400) * 0x190;
    if (D_global_asm_80747704 != 0) {
        free((void *) D_global_asm_80747704);
    }
    D_global_asm_80747704 = malloc((D_global_asm_807476FC->lock_count * 4) + 4);
    var_s0_107 = 0;
    var_v1_108 = D_global_asm_807476FC->lock_count;
    if (var_v1_108 > 0) {
        do {
            temp_t8_114 = var_s0_107 * 4;
            *(D_global_asm_80747704 + temp_t8_114) = var_s0_107;
            M2C_FIELD((D_global_asm_80747704 + temp_t8_114), s16 *, 2) = func_global_asm_80625A80((s32) var_s0_107);
            var_s0_107 += 1;
            var_v1_108 = D_global_asm_807476FC->lock_count;
        } while (var_s0_107 < var_v1_108);
    }
    var_s0_134 = 1;
    if (var_v1_108 >= 2) {
        do {
            temp_t0_140 = D_global_asm_80747704 + (var_s0_134 * 4);
            temp_v0_141 = M2C_FIELD(temp_t0_140, s16 *, 2);
            temp_t1_142 = M2C_FIELD(temp_t0_140, s16 *, 0);
            var_a1_155 = var_s0_134;
            if ((var_s0_134 > 0) && ((temp_t6_157 = var_s0_134 * 4, var_v0_158 = D_global_asm_80747704 + temp_t6_157, var_a0_160 = temp_t6_157, ((temp_v0_141 < M2C_FIELD(var_v0_158, s16 *, -2)) != 0)) || ((temp_v0_141 == M2C_FIELD(temp_t0_140, s16 *, -2)) && (temp_v1_168 = D_global_asm_807476FC->lock_regions, (((s32) M2C_FIELD((temp_v1_168 + (M2C_FIELD(temp_t0_140, s16 *, -4) * 0x1C)), u8 *, 0x18) < (s32) M2C_FIELD((temp_v1_168 + (temp_t1_142 * 0x1C)), u8 *, 0x18)) != 0))))) {
loop_10:
                M2C_FIELD(var_v0_158, s16 *, 0) = (s16) M2C_FIELD(var_v0_158, s16 *, -4);
                temp_t5_186 = var_a1_155 - 1;
                var_a1_155 = temp_t5_186;
                temp_v0_188 = D_global_asm_80747704 + var_a0_160;
                M2C_FIELD(temp_v0_188, s16 *, 2) = (s16) M2C_FIELD(temp_v0_188, s16 *, -2);
                if (temp_t5_186 > 0) {
                    temp_t6_194 = temp_t5_186 * 4;
                    var_v0_158 = D_global_asm_80747704 + temp_t6_194;
                    temp_v1_196 = M2C_FIELD(var_v0_158, s16 *, -2);
                    var_a0_160 = temp_t6_194;
                    if ((temp_v0_141 < temp_v1_196) || ((temp_v0_141 == temp_v1_196) && (temp_v1_206 = D_global_asm_807476FC->lock_regions, (((s32) M2C_FIELD(&temp_v1_206[M2C_FIELD(var_v0_158, s16 *, -4)], u8 *, 0x18) < (s32) M2C_FIELD(&temp_v1_206[M2C_FIELD(var_v0_158, s16 *, 0)], u8 *, 0x18)) != 0)))) {
                        goto loop_10;
                    }
                }
            }
            if (var_a1_155 != var_s0_134) {
                temp_t9_222 = var_a1_155 * 4;
                *(D_global_asm_80747704 + temp_t9_222) = temp_t1_142;
                M2C_FIELD((D_global_asm_80747704 + temp_t9_222), s16 *, 2) = temp_v0_141;
            }
            var_s0_134 += 1;
        } while (var_s0_134 < D_global_asm_807476FC->lock_count);
    }
    D_global_asm_807F5CDA = 1;
    var_s0_245 = D_global_asm_807476FC->lock_count - 1;
    if (var_s0_245 > 0) {
        do {
            temp_t0_251 = D_global_asm_80747704 + (var_s0_245 * 4);
            var_s0_245 -= 1;
            if (M2C_FIELD(temp_t0_251, s16 *, 2) != M2C_FIELD(temp_t0_251, s16 *, -2)) {
                D_global_asm_807F5CDA += 1;
            }
        } while (var_s0_245 > 0);
    }
    if (D_global_asm_807476C0 != 0) {
        free((void *) D_global_asm_807476C0);
    }
    temp_v0_277 = malloc((D_global_asm_807F5CDA * 4) + 4);
    D_global_asm_807476C0 = temp_v0_277;
    var_a1_281 = 1;
    var_s0_283 = 1;
    *temp_v0_277 = (s16) M2C_FIELD(D_global_asm_80747704, s16 *, 2);
    M2C_FIELD(D_global_asm_807476C0, s16 *, 2) = 0;
    var_v1_288 = D_global_asm_807476FC->lock_count;
    if (var_v1_288 >= 2) {
        do {
            temp_t0_295 = D_global_asm_80747704 + (var_s0_283 * 4);
            temp_a0_296 = M2C_FIELD(temp_t0_295, s16 *, 2);
            if (temp_a0_296 != M2C_FIELD(temp_t0_295, s16 *, -2)) {
                temp_v0_301 = var_a1_281 * 4;
                *(D_global_asm_807476C0 + temp_v0_301) = temp_a0_296;
                var_a1_281 += 1;
                M2C_FIELD((D_global_asm_807476C0 + temp_v0_301), s16 *, 2) = var_s0_283;
                var_v1_288 = D_global_asm_807476FC->lock_count;
            }
            var_s0_283 += 1;
        } while (var_s0_283 < var_v1_288);
    }
    temp_v0_321 = var_a1_281 * 4;
    *(D_global_asm_807476C0 + temp_v0_321) = -1;
    M2C_FIELD((D_global_asm_807476C0 + temp_v0_321), s16 *, 2) = (s16) D_global_asm_807476FC->lock_count;
}
#endif

typedef struct {
    Actor *unk0;
    Actor *unk4;
    u8 unk8[0x12 - 0x8];
    s16 unk12;
    s16 unk14;
    u8 unk16[0xAC - 0x16];
    s32 unkAC;
    s16 unkB0;
    s16 unkB2;
} AAD_80626110;

void func_global_asm_80626110(Actor *arg0, s16 arg1, s16 arg2) {
    AAD_80626110 *aaD;

    aaD = arg0->additional_actor_data;
    aaD->unk4 = getSpawnerTiedActor(1, 0);
    if (aaD->unk4 != NULL) {
        aaD->unkB2 = func_global_asm_80665DE0(aaD->unk4->x_position, aaD->unk4->z_position, aaD->unk0->x_position, aaD->unk0->z_position);
    } else {
        aaD->unkB2 = aaD->unk0->y_rotation;
    }
    if (arg1 != 0) {
        aaD->unk12 = arg1;
        aaD->unk14 = arg2;
        aaD->unkB2 = func_global_asm_80665DE0(arg1, arg2, aaD->unk0->x_position, aaD->unk0->z_position);
    }
    aaD->unkAC |= 0x10004;
}

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8[0xAC - 0x8];
    s32 unkAC;
} AAD_806261CC;

void func_global_asm_806261CC(Actor *arg0) {
    AAD_806261CC *aaD;

    aaD = arg0->additional_actor_data;
    aaD->unk4 = 0;
    aaD->unkAC &= 0xFFFEFFFB;
}

s32 func_global_asm_806264DC(s32, void*, u8);

typedef struct {
    u8 unk0[0x3C1 - 0x0];
    u8 unk3C1;
    u8 unk3C2[0x3D5 - 0x3C2];
    u8 unk3D5;
    u8 unk3D6[0x3E9 - 0x3D6];
    u8 unk3E9;
    u8 unk3EA[0x3FD - 0x3EA];
    u8 unk3FD;
    u8 unk3FE[0x411 - 0x3FE];
    u8 unk411;
    u8 unk412[0x425 - 0x412];
    u8 unk425;
} Struct806261EC_arg1_unkD8;

typedef struct {
    u8 unk0[0xD8 - 0x0];
    Struct806261EC_arg1_unkD8 *unkD8;
} Struct806261EC_arg1;

void func_global_asm_806261EC(s32 arg0, Struct806261EC_arg1 *arg1, u8 arg2) {
    func_global_asm_806264DC(arg0, arg1, arg2);
    arg1->unkD8->unk3C1 = 0xE;
    arg1->unkD8->unk3D5 = 0xB;
    arg1->unkD8->unk3E9 = 6;
    arg1->unkD8->unk3FD = 0x11;
    arg1->unkD8->unk411 = 7;
    arg1->unkD8->unk425 = 8;
}

// jumptable, rodata, close, doable
#if 1 // NMDRAFT func_global_asm_80626264
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_80626264.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s32 D_global_asm_807476CC;
extern s32 D_global_asm_807476D4;
extern f32 D_global_asm_807F5CCC;

void func_global_asm_80626264(s32 arg0) {
    void *sp1C;

    sp1C = getPointerTableFile(TABLE_08_CUTSCENES, 0, 1U, 1U);
    func_global_asm_80627B58(0.5f);
    D_global_asm_807476FC = D_global_asm_807F5B10;
    D_global_asm_807F5CF4 = 0;
    D_global_asm_807476C0 = 0;
    D_global_asm_80747704 = 0;
    func_global_asm_806261EC(arg0, (Struct806261EC_arg1 *) D_global_asm_807476FC, 1U);
    func_global_asm_806261EC((s32) sp1C, D_global_asm_80747700, 0U);
    func_global_asm_8066B434(sp1C, 0x10B4, 0xC);
    func_global_asm_80625C30();
    D_global_asm_807476B4 = 0;
    D_global_asm_807476B8 = 0;
    D_global_asm_807476BC = 0;
    D_global_asm_807F5CCC = 6.0f;
    if (D_global_asm_807FBB64 & 1) {
        D_global_asm_807F5CCC = 12.0f;
    }
    switch (current_map) {                          /* irregular */
    case MAP_BUSY_BARREL_BARRAGE_EASY:
    case MAP_BUSY_BARREL_BARRAGE_NORMAL:
    case MAP_BUSY_BARREL_BARRAGE_HARD:
        D_global_asm_807476B4 = 0x1E;
        break;
    case MAP_JAPES_BARREL_BLAST:
    case MAP_AZTEC_BARREL_BLAST:
        D_global_asm_807476B8 = 0x1F4;
        break;
    case MAP_GALLEON_BARREL_BLAST:
        D_global_asm_807476B8 = 0xFA;
        break;
    case MAP_FACTORY_BARREL_BLAST:
        D_global_asm_807476B8 = 0x226;
        break;
    case MAP_CAVES_BARREL_BLAST:
        D_global_asm_807476B8 = 0xFA;
        break;
    case MAP_CASTLE_BARREL_BLAST:
    case MAP_FUNGI_BARREL_BLAST:
        D_global_asm_807476B8 = 0x12C;
        break;
    case MAP_GALLEON_SEAL_RACE:
        D_global_asm_807F5CCC = 10.0f;
        break;
    case MAP_GALLEON_MERMAID:
        D_global_asm_807476BC = 0x78;
        break;
    }
    D_global_asm_807476CC = 0;
    D_global_asm_807476CC = 0;
    D_global_asm_807476D4 = 0;
    D_global_asm_807476D4 = 0;
}
#endif

void func_global_asm_80625C30();
extern f32 D_807F5CCC;
extern s8 D_global_asm_807476B4;
extern s16 D_global_asm_807476B8;
extern s16 D_global_asm_807476BC;
extern s32 D_global_asm_807476C0;
extern Struct806261EC_arg1 *D_global_asm_80747700;
extern s32 D_global_asm_80747704;

/*
void func_global_asm_80626264(s32 arg0) {
    void *sp1C;

    sp1C = getPointerTableFile(8, 0, 1, 1);
    func_global_asm_80627B58(0.5f);
    D_global_asm_807476FC = D_807F5B10;
    D_global_asm_807F5CF4 = 0;
    D_global_asm_807476C0 = 0;
    D_global_asm_80747704 = 0;
    func_global_asm_806261EC(arg0, D_global_asm_807476FC, 1);
    func_global_asm_806261EC(sp1C, D_global_asm_80747700, 0);
    func_global_asm_8066B434(sp1C, 0x10B4, 0xC);
    func_global_asm_80625C30();
    D_global_asm_807476B4 = 0;
    D_global_asm_807476B8 = 0;
    D_global_asm_807476BC = 0;
    D_global_asm_807F5CCC = 6.0f;
    if (D_global_asm_807FBB64 & 1) {
        D_global_asm_807F5CCC = 12.0f;
    }
    switch (current_map) {
        case MAP_BUSY_BARREL_BARRAGE_EASY:
        case MAP_BUSY_BARREL_BARRAGE_NORMAL:
        case MAP_BUSY_BARREL_BARRAGE_HARD:
            D_global_asm_807476B4 = 0x1E;
            break;
        case MAP_JAPES_BARREL_BLAST:
        case MAP_AZTEC_BARREL_BLAST:
            D_global_asm_807476B8 = 0x1F4;
            break;
        case MAP_GALLEON_BARREL_BLAST:
            D_global_asm_807476B8 = 0xFA;
            break;
        case MAP_FACTORY_BARREL_BLAST:
            D_global_asm_807476B8 = 0x226;
            break;
        case MAP_CAVES_BARREL_BLAST:
            D_global_asm_807476B8 = 0xFA;
            break;
        case MAP_CASTLE_BARREL_BLAST:
        case MAP_FUNGI_BARREL_BLAST:
            D_global_asm_807476B8 = 0x12C;
            break;
        case MAP_GALLEON_SEAL_RACE:
            D_global_asm_807F5CCC = 10.0f;
            break;
        case MAP_GALLEON_MERMAID:
            D_global_asm_807476BC = 0x78;
            break;
    }
    // TODO: Issue with these writes
    D_global_asm_807476C8 = 0;
    D_global_asm_807476D0 = 0;
}
*/

void func_global_asm_80626478(s16 *arg0, s16 *arg1) {
    arg0 += 2;
    arg1 += 2;
    arg0[-2] = arg1[-2];
    arg0[-1] = arg1[-1];
    arg0[0] = arg1[0];
}

void *func_global_asm_8062649C(u8 *src, void *dest, u16 size) {
    memcpy(dest, &src[4], size);
    return &src[4] + size;
}

#if 1 // NMDRAFT func_global_asm_806264DC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_806264DC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_806264DC(s32 arg0, void *arg1, u8 arg2) {
    s16 spB6;
    s16 spB2;
    s16 sp78;
    s16 sp72;
    s16 sp6C;
    s32 sp44;
    M2C_UNK temp_at_415;
    s16 *temp_s1_99;
    s16 temp_s3_254;
    s16 temp_s4_248;
    s16 temp_t3_284;
    s16 temp_v0_170;
    s16 temp_v0_296;
    s16 temp_v1_182;
    s16 var_s0_257;
    s16 var_s0_400;
    s16 var_s0_444;
    s16 var_s0_75;
    s16 var_s1_129;
    s16 var_s1_223;
    s16 var_s1_307;
    s16 var_s1_55;
    s16 var_v0_47;
    s32 temp_lo_249;
    s32 temp_lo_331;
    s32 temp_lo_412;
    s32 temp_t3_89;
    s32 temp_v0_276;
    s32 var_s2_41;
    s32 var_s5_333;
    u32 temp_s5_253;
    u8 *var_s0_154;
    u8 *var_s1_399;
    u8 *var_s1_443;
    u8 *var_s2_128;
    u8 *var_s3_323;
    u8 *var_s3_43;
    u8 temp_t5_345;
    void *temp_s2_339;
    void *temp_s2_343;
    void *temp_s5_62;
    void *temp_t1_184;
    void *temp_t8_421;
    void *temp_t8_459;
    void *temp_v0_314;
    void *temp_v1_332;

    var_s2_41 = arg0;
    if (arg0 != 0) {
        var_s3_43 = arg0 + 0x30;
    } else {
        var_s3_43 = NULL;
    }
    var_v0_47 = 0;
    do {
        if (var_s2_41 != 0) {
            var_s1_55 = *var_s2_41;
            var_s2_41 += 2;
        } else {
            var_s1_55 = 0;
        }
        temp_s5_62 = arg1 + (var_v0_47 * 8);
        M2C_FIELD(temp_s5_62, s16 *, 0) = var_s1_55;
        spB2 = var_s1_55;
        spB6 = var_v0_47;
        if (arg2 != 0) {
            sp44 = (s32) var_s1_55;
            var_s0_75 = 0;
            spB6 = var_v0_47;
            M2C_FIELD(temp_s5_62, void **, 4) = malloc(var_s1_55 * 0x12);
            if (sp44 > 0) {
                do {
                    M2C_FIELD(&sp6C, s32 *, 0) = (s32) M2C_UNALIGNED32(M2C_FIELD(var_s3_43, u8 *, 0));
                    temp_t3_89 = M2C_UNALIGNED32(M2C_FIELD(var_s3_43, M2C_UNK *, 4));
                    var_s3_43 += 0x12;
                    M2C_FIELD(&sp6C, s32 *, 4) = temp_t3_89;
                    M2C_FIELD(&sp6C, s32 *, 8) = (s32) M2C_UNALIGNED32(M2C_FIELD(var_s3_43, M2C_UNK *, -0xA));
                    temp_s1_99 = M2C_FIELD(temp_s5_62, void **, 4) + (var_s0_75 * 0x12);
                    M2C_FIELD(&sp6C, s32 *, 0xC) = (s32) M2C_UNALIGNED32(M2C_FIELD(var_s3_43, M2C_UNK *, -6));
                    M2C_FIELD(&sp6C, u16 *, 0x10) = (u16) M2C_FIELD(var_s3_43, u16 *, -2);
                    func_global_asm_80626478(temp_s1_99, &sp6C);
                    func_global_asm_80626478(temp_s1_99 + 0xC, &sp78);
                    func_global_asm_80626478(temp_s1_99 + 6, &sp72);
                    var_s0_75 += 1;
                } while (var_s0_75 < spB2);
            }
        }
        var_v0_47 = spB6 + 1;
    } while (var_v0_47 < 0x18);
    var_s2_128 = var_s3_43;
    if (var_s3_43 != NULL) {
        var_s1_129 = *var_s3_43;
        var_s2_128 = var_s3_43 + 2;
    } else {
        var_s1_129 = 0;
    }
    M2C_FIELD(arg1, s16 *, 0xC0) = var_s1_129;
    spB2 = var_s1_129;
    if (arg2 != 0) {
        sp44 = (s32) var_s1_129;
        M2C_FIELD(arg1, void **, 0xC8) = malloc((u32) var_s1_129);
        var_s0_154 = var_s2_128;
        M2C_FIELD(arg1, void **, 0xC4) = malloc(var_s1_129 * 0x1C);
        spB6 = 0;
        if (sp44 > 0) {
            do {
                temp_v0_170 = func_global_asm_806531B8((f32) M2C_FIELD(var_s0_154, s16 *, 0x10), (f32) M2C_FIELD(var_s0_154, s16 *, 0x12), (f32) M2C_FIELD(var_s0_154, s16 *, 0x14), 0);
                var_s0_154 += 0x1C;
                *(M2C_FIELD(arg1, void **, 0xC8) + spB6) = (s8) temp_v0_170;
                temp_v1_182 = spB6 + 1;
                temp_t1_184 = M2C_FIELD(arg1, void **, 0xC4) + (spB6 * 0x1C);
                M2C_FIELD(temp_t1_184, M2C_UNK *, 0) = M2C_UNALIGNED32(M2C_FIELD(var_s0_154, M2C_UNK *, -0x1C));
                M2C_FIELD(temp_t1_184, M2C_UNK *, 4) = M2C_UNALIGNED32(M2C_FIELD(var_s0_154, M2C_UNK *, -0x18));
                M2C_FIELD(temp_t1_184, M2C_UNK *, 8) = M2C_UNALIGNED32(M2C_FIELD(var_s0_154, M2C_UNK *, -0x14));
                M2C_FIELD(temp_t1_184, M2C_UNK *, 0xC) = M2C_UNALIGNED32(M2C_FIELD(var_s0_154, M2C_UNK *, -0x10));
                M2C_FIELD(temp_t1_184, M2C_UNK *, 0x10) = M2C_UNALIGNED32(M2C_FIELD(var_s0_154, M2C_UNK *, -0xC));
                M2C_FIELD(temp_t1_184, M2C_UNK *, 0x14) = M2C_UNALIGNED32(M2C_FIELD(var_s0_154, M2C_UNK *, -8));
                M2C_FIELD(temp_t1_184, M2C_UNK *, 0x18) = M2C_UNALIGNED32(M2C_FIELD(var_s0_154, M2C_UNK *, -4));
                spB6 = temp_v1_182;
            } while (temp_v1_182 < spB2);
        }
        var_s2_128 = var_s0_154;
    }
    spB6 = 0;
    if (var_s2_128 != NULL) {
        var_s1_223 = *var_s2_128;
        var_s2_128 += 2;
    } else {
        var_s1_223 = 0;
    }
    M2C_FIELD(arg1, s16 *, 0xCC) = var_s1_223;
    spB2 = var_s1_223;
    sp44 = (s32) var_s1_223;
    M2C_FIELD(arg1, void **, 0xD0) = malloc(var_s1_223 * 0xC);
    if (sp44 > 0) {
        do {
            temp_s4_248 = *var_s2_128;
            temp_lo_249 = spB6 * 0xC;
            temp_s5_253 = temp_s4_248 * 2;
            temp_s3_254 = temp_s4_248;
            var_s2_128 += 2;
            var_s0_257 = 0;
            *(M2C_FIELD(arg1, void **, 0xD0) + temp_lo_249) = temp_s4_248;
            M2C_FIELD((M2C_FIELD(arg1, void **, 0xD0) + temp_lo_249), void **, 4) = malloc(temp_s5_253);
            M2C_FIELD((M2C_FIELD(arg1, void **, 0xD0) + temp_lo_249), void **, 8) = malloc(temp_s5_253);
            if (temp_s4_248 > 0) {
                do {
                    temp_v0_276 = var_s0_257 * 2;
                    *(M2C_FIELD((M2C_FIELD(arg1, void **, 0xD0) + temp_lo_249), s32 *, 4) + temp_v0_276) = M2C_FIELD(var_s2_128, s16 *, 0);
                    temp_t3_284 = M2C_FIELD(var_s2_128, s16 *, 2);
                    var_s0_257 += 1;
                    var_s2_128 += 4;
                    *(M2C_FIELD((M2C_FIELD(arg1, void **, 0xD0) + temp_lo_249), s32 *, 8) + temp_v0_276) = temp_t3_284;
                } while (var_s0_257 < temp_s3_254);
            }
            temp_v0_296 = spB6 + 1;
            spB6 = temp_v0_296;
        } while (temp_v0_296 < spB2);
        spB6 = 0;
    }
    if (var_s2_128 != NULL) {
        var_s1_307 = *var_s2_128;
        var_s2_128 += 2;
    } else {
        var_s1_307 = 0;
    }
    M2C_FIELD(arg1, s16 *, 0xD4) = var_s1_307;
    spB2 = var_s1_307;
    temp_v0_314 = malloc(0x6400U);
    M2C_FIELD(arg1, void **, 0xD8) = temp_v0_314;
    func_global_asm_80611690(temp_v0_314);
    var_s3_323 = var_s2_128;
    if (var_s1_307 != 0) {
        do {
            temp_lo_331 = spB6 * 0x14;
            temp_v1_332 = M2C_FIELD(arg1, void **, 0xD8);
            var_s5_333 = 0;
            M2C_FIELD((temp_v1_332 + temp_lo_331), u8 *, 1) = (u8) M2C_FIELD(var_s3_323, u8 *, 1);
            temp_s2_339 = temp_v1_332 + temp_lo_331;
            *(M2C_FIELD(arg1, void **, 0xD8) + temp_lo_331) = M2C_FIELD(var_s3_323, u8 *, 0);
            temp_s2_343 = temp_s2_339 + 4;
            temp_t5_345 = M2C_FIELD((M2C_FIELD(arg1, void **, 0xD8) + temp_lo_331), u8 *, 1);
            switch (temp_t5_345) {
            case 13:
                var_s3_323 = func_global_asm_8062649C(var_s3_323, temp_s2_343, 0xCU);
                break;
            case 12:
                var_s3_323 = func_global_asm_8062649C(var_s3_323, temp_s2_343, 2U);
                break;
            case 10:
            case 15:
            case 16:
                var_s3_323 = func_global_asm_8062649C(var_s3_323, temp_s2_343, 0xE & 0xFFFF);
                break;
            case 1:
                var_s3_323 = func_global_asm_8062649C(var_s3_323, temp_s2_343, 6U);
                break;
            case 2:
                var_s3_323 = func_global_asm_8062649C(var_s3_323, temp_s2_343, 8U);
                break;
            case 3:
                var_s3_323 = func_global_asm_8062649C(var_s3_323, temp_s2_343, 0xCU);
                break;
            case 4:
                var_s1_399 = var_s3_323 + 0x20;
                var_s0_400 = 0;
                M2C_FIELD(temp_s2_339, s16 *, 4) = (s16) M2C_FIELD(var_s3_323, s16 *, 4);
                M2C_FIELD(temp_s2_343, void **, 4) = malloc(M2C_FIELD(temp_s2_339, s16 *, 4) * 0xE);
                if (M2C_FIELD(temp_s2_339, s16 *, 4) > 0) {
                    do {
                        temp_lo_412 = var_s0_400 * 0xE;
                        temp_at_415 = M2C_UNALIGNED32(*var_s1_399);
                        var_s0_400 += 1;
                        var_s1_399 += 0xE;
                        temp_t8_421 = M2C_FIELD(temp_s2_343, void **, 4) + temp_lo_412;
                        M2C_FIELD(temp_t8_421, M2C_UNK *, 0) = M2C_UNALIGNED32(temp_at_415);
                        M2C_FIELD(temp_t8_421, M2C_UNK *, 4) = M2C_UNALIGNED32(M2C_FIELD(var_s1_399, M2C_UNK *, -0xA));
                        M2C_FIELD(temp_t8_421, M2C_UNK *, 8) = M2C_UNALIGNED32(M2C_FIELD(var_s1_399, M2C_UNK *, -6));
                        M2C_FIELD(temp_t8_421, u16 *, 0xC) = (u16) M2C_FIELD(var_s1_399, u16 *, -2);
                    } while (var_s0_400 < M2C_FIELD(temp_s2_339, s16 *, 4));
                }
                var_s3_323 = var_s1_399;
                break;
            case 5:
                var_s1_443 = var_s3_323 + 0x14;
                var_s0_444 = 0;
                M2C_FIELD(temp_s2_339, s16 *, 4) = (s16) M2C_FIELD(var_s3_323, s16 *, 4);
                M2C_FIELD(temp_s2_343, void **, 4) = malloc(M2C_FIELD(temp_s2_339, s16 *, 4) * 8);
                if (M2C_FIELD(temp_s2_339, s16 *, 4) > 0) {
                    do {
                        temp_t8_459 = M2C_FIELD(temp_s2_343, void **, 4) + (var_s0_444 * 8);
                        M2C_FIELD(temp_t8_459, M2C_UNK *, 0) = M2C_UNALIGNED32(M2C_FIELD(var_s1_443, u8 *, 0));
                        M2C_FIELD(temp_t8_459, M2C_UNK *, 4) = M2C_UNALIGNED32(M2C_FIELD(var_s1_443, M2C_UNK *, 4));
                        var_s0_444 += 1;
                        var_s1_443 += 8;
                    } while (var_s0_444 < M2C_FIELD(temp_s2_339, s16 *, 4));
                }
                var_s3_323 = var_s1_443;
                break;
            default:
                var_s3_323 = func_global_asm_8062649C(var_s3_323, temp_s2_343, 0U);
                var_s5_333 = 1;
                break;
            }
            if (var_s5_333 == 0) {
                spB2 -= 1;
            }
            spB6 += 1;
        } while (spB2 != 0);
    }
}
#endif

s32 func_global_asm_80626BC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u64 pad[3];

    return sqrtf((SQ((s64)(arg1 - arg4)) + (SQ((s64)(arg0 - arg3)) + SQ((s64)(arg2 - arg5)))));
}

#if 1 // NMDRAFT func_global_asm_80626CAC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_80626CAC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s16 func_global_asm_80626CAC(void *arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4, f32 arg5) {
    s16 sp44;
    u8 sp39;
    f64 sp28;
    f64 sp20;
    f64 temp_f0_131;
    f64 temp_f2_133;
    s16 temp_a2_26;
    s16 temp_t0_27;
    s16 temp_t5_52;
    s16 temp_t6_58;
    s16 temp_t8_57;
    s16 temp_v0_21;
    s16 var_a3_81;
    s16 var_s0_37;
    s16 var_t1_69;
    s32 temp_f6_41;
    u8 var_t2_38;

    temp_v0_21 = func_global_asm_80665DE0(*arg1, *arg2, arg3, arg4);
    temp_a2_26 = M2C_FIELD(arg0, s16 *, 0xC8);
    temp_t0_27 = M2C_FIELD(arg0, s16 *, 0xCA);
    var_s0_37 = temp_v0_21;
    var_t2_38 = 0;
    temp_f6_41 = (s32) ((f64) temp_a2_26 + ((f64) (temp_t0_27 - temp_a2_26) * 0.5));
    sp44 = (s16) temp_f6_41;
    if (temp_a2_26 < temp_t0_27) {
        sp44 = (temp_f6_41 + 0x800) & 0xFFF;
    }
    temp_t5_52 = (temp_a2_26 - sp44) & 0xFFF;
    temp_t8_57 = (temp_t0_27 - sp44) & 0xFFF;
    temp_t6_58 = (temp_v0_21 - sp44) & 0xFFF;
    if (temp_t6_58 < temp_t5_52) {
        var_t1_69 = temp_t5_52 - temp_t6_58;
    } else {
        var_t1_69 = temp_t6_58 - temp_t5_52;
    }
    if (temp_t6_58 < temp_t8_57) {
        var_a3_81 = temp_t8_57 - temp_t6_58;
    } else {
        var_a3_81 = temp_t6_58 - temp_t8_57;
    }
    if (temp_t5_52 < temp_t8_57) {
        if ((temp_t5_52 < temp_t6_58) && (temp_t6_58 < temp_t8_57)) {
            if (var_t1_69 < var_a3_81) {
                var_s0_37 = temp_a2_26;
                var_t2_38 = 1;
            } else {
                var_s0_37 = temp_t0_27;
                var_t2_38 = 1;
            }
        }
    } else if ((temp_t6_58 < temp_t5_52) && (temp_t8_57 < temp_t6_58)) {
        var_t2_38 = 1;
        if (var_t1_69 < var_a3_81) {
            var_s0_37 = temp_a2_26;
        } else {
            var_s0_37 = temp_t0_27;
        }
    }
    if (arg5 < 40.0f) {
        temp_f0_131 = (f64) arg5;
        temp_f2_133 = temp_f0_131 / 40.0;
        sp28 = temp_f0_131;
        sp39 = var_t2_38;
        sp20 = temp_f2_133;
        var_s0_37 = func_global_asm_806CC284(sp44, var_s0_37, (f32) temp_f2_133);
        D_global_asm_807476A4 = (f32) ((temp_f2_133 * 0.25) + 0.05);
        if (var_t2_38 == 0) {
            if (temp_f0_131 > 1.0) {
                arg5 = (f32) temp_f0_131;
            } else {
                arg5 = (f32) 1.0;
            }
        }
        M2C_FIELD(arg0, s32 *, 0xAC) = (s32) (M2C_FIELD(arg0, s32 *, 0xAC) | 0x80);
    }
    *arg1 = (func_global_asm_80612794(var_s0_37) * arg5) + arg3;
    *arg2 = (func_global_asm_80612790(var_s0_37) * arg5) + arg4;
    return var_s0_37;
}
#endif

#if 1 // NMDRAFT func_global_asm_80626F8C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_201B0/func_global_asm_80626F8C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80626F8C(f32 arg0, f32 arg1, f32 arg2, f32 *arg3, f32 *arg4, s32 arg5, f32 arg6, s32 arg7) {
    f32 sp44;
    CharacterChange *temp_v0_119;
    f32 temp_f0_203;
    f32 temp_f10_146;
    f32 temp_f10_172;
    f32 temp_f16_150;
    f32 temp_f18_142;
    f32 temp_f18_163;
    f32 temp_f18_197;
    f32 temp_f2_141;
    f32 temp_f4_144;
    f32 temp_f6_152;
    f32 temp_f6_266;
    f32 temp_f8_184;
    f32 temp_f8_264;
    f32 var_f0_213;
    f32 var_f0_240;
    f64 var_f4_126;
    s32 var_v0_222;
    s32 var_v0_248;
    u16 temp_t6_120;

    sp44 = 1.0f;
    if (arg5 != 0) {
        func_global_asm_80627388((Mtx *) arg5, arg0, arg1, arg2, 0x3F800000, &arg0, &arg1, &arg2, &sp44);
    }
    func_global_asm_80627388(&character_change_array[(u8) arg7].unk8[D_global_asm_807444FC], arg0, arg1, arg2, M2C_BITWISE(s32, sp44), &arg0, &arg1, &arg2, &sp44);
    if ((f64) arg2 >= 0.0) {
        *arg3 = 16384.0f;
        *arg4 = 16384.0f;
        return 1;
    }
    func_global_asm_80627388(&character_change_array[(u8) arg7].unk88[D_global_asm_807444FC], arg0, arg1, arg2, M2C_BITWISE(s32, sp44), &arg0, &arg1, &arg2, &sp44);
    temp_v0_119 = &character_change_array[(u8) arg7];
    temp_t6_120 = temp_v0_119->unk188;
    var_f4_126 = (f64) temp_t6_120;
    if ((s32) temp_t6_120 < 0) {
        var_f4_126 += 4294967296.0;
    }
    temp_f2_141 = (f32) (var_f4_126 / 65535.0);
    temp_f18_142 = arg0 * temp_f2_141;
    temp_f4_144 = arg1 * temp_f2_141;
    temp_f10_146 = sp44 * temp_f2_141;
    arg0 = temp_f18_142;
    arg1 = temp_f4_144;
    temp_f16_150 = temp_f18_142 / temp_f10_146;
    sp44 = temp_f10_146;
    temp_f6_152 = temp_f4_144 / temp_f10_146;
    arg0 = temp_f16_150;
    arg1 = temp_f6_152;
    temp_f18_163 = (f32) ((f64) temp_v0_119->unk278_arr[0] * 0.5 * (f64) temp_f16_150);
    arg0 = temp_f18_163;
    temp_f10_172 = (f32) ((f64) temp_v0_119->unk278_arr[1] * 0.5 * (f64) temp_f6_152);
    arg1 = temp_f10_172;
    temp_f8_184 = (f32) (((f64) temp_v0_119->unk278_arr[0] * 0.5) + (f64) temp_v0_119->unk270[0] + (f64) temp_f18_163);
    arg0 = temp_f8_184;
    temp_f18_197 = (f32) (((f64) temp_v0_119->unk278_arr[1] * 0.5) + (f64) temp_v0_119->unk270[1] + (f64) temp_f10_172);
    arg1 = temp_f18_197;
    temp_f0_203 = (f32) temp_v0_119->unk270[1];
    arg1 = temp_f0_203 + ((f32) temp_v0_119->unk278_arr[1] - (temp_f18_197 - temp_f0_203));
    if (temp_f8_184 > 0.0f) {
        var_f0_213 = temp_f8_184;
    } else {
        var_f0_213 = -arg0;
    }
    if (var_f0_213 >= 16384.0f) {
        var_v0_222 = -1;
        if (arg0 >= 0.0f) {
            var_v0_222 = 1;
        }
        arg0 = (f32) (var_v0_222 << 0xE);
    }
    if (arg1 > 0.0f) {
        var_f0_240 = arg1;
    } else {
        var_f0_240 = -arg1;
    }
    if (var_f0_240 >= 16384.0f) {
        var_v0_248 = -1;
        if (arg1 >= 0.0f) {
            var_v0_248 = 1;
        }
        arg1 = (f32) (var_v0_248 << 0xE);
    }
    temp_f8_264 = arg0 * arg6;
    temp_f6_266 = arg1 * arg6;
    arg0 = temp_f8_264;
    arg1 = temp_f6_266;
    *arg3 = temp_f8_264;
    *arg4 = temp_f6_266;
    return 0;
}
#endif

// TODO: Is the unused argument correct?
void func_global_asm_80627388(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3, s32 unused, f32 *arg5, f32 *arg6, f32 *arg7, f32 *arg8) {
    f32 sp18[4][4];
    guMtxL2F(sp18, arg0);
    *arg5 = ((sp18[0][0] * arg1) + (sp18[1][0] * arg2) + (sp18[2][0] * arg3)) + sp18[3][0];
    *arg6 = ((sp18[0][1] * arg1) + (sp18[1][1] * arg2) + (sp18[2][1] * arg3)) + sp18[3][1];
    *arg7 = ((sp18[0][2] * arg1) + (sp18[1][2] * arg2) + (sp18[2][2] * arg3)) + sp18[3][2];
    *arg8 = ((sp18[0][3] * arg1) + (sp18[1][3] * arg2) + (sp18[2][3] * arg3)) + sp18[3][3];
}

void func_global_asm_80627490(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    f32 temp_f14;
    f32 temp_f2;

    *arg0 = func_global_asm_80665AE4(arg5, arg7, arg2, arg4) * (MATH_PI_F / 180.0f);
    temp_f2 = arg2 - arg5;
    temp_f14 = arg4 - arg7;
    *arg1 = func_global_asm_80611BB4(arg3 - arg6, sqrtf(SQ(temp_f2) + SQ(temp_f14)));
}

void func_global_asm_8062754C(f32 arg0) {
    s16 playerIndex;

    func_global_asm_8061F2B8(
        character_change_array->look_at_at_x,
        character_change_array->look_at_at_y,
        character_change_array->look_at_at_z,
        517.0f,
        312.0f,
        346.0f,
        347.0f,
        312.0f,
        494.0f,
        &character_change_array->look_at_eye_x,
        &character_change_array->look_at_eye_y,
        &character_change_array->look_at_eye_z
    );
    playerIndex = 0;
    character_change_array->look_at_eye_x = ((character_change_array->look_at_eye_x - character_change_array->look_at_at_x) * arg0) + character_change_array->look_at_at_x;
    character_change_array->look_at_eye_y = ((character_change_array->look_at_eye_y - character_change_array->look_at_at_y) * arg0) + character_change_array->look_at_at_y;
    character_change_array->look_at_eye_z = ((character_change_array->look_at_eye_z - character_change_array->look_at_at_z) * arg0) + character_change_array->look_at_at_z;
    while (++playerIndex < cc_number_of_players) {
        character_change_array[playerIndex].look_at_eye_x = character_change_array->look_at_eye_x;
        character_change_array[playerIndex].look_at_eye_y = character_change_array->look_at_eye_y;
        character_change_array[playerIndex].look_at_eye_z = character_change_array->look_at_eye_z;
    }
}

f32 func_global_asm_806276AC(void) {
    s16 playerIndex;

    for (playerIndex = 0; playerIndex < cc_number_of_players; playerIndex++) {
        character_change_array[playerIndex].look_at_at_x = 586.0f;
        character_change_array[playerIndex].look_at_at_y = 205.0f;
        character_change_array[playerIndex].look_at_at_z = 584.0f;
    }
    return 1.0f;
}

typedef struct {
    Actor *unk0;
    u8 unk4[0x78 - 0x4];
    f32 unk78;
    f32 unk7C;
    f32 unk80;
    u8 unk84[0x94 - 0x84];
    f32 unk94;
    u8 unk98[0xA0 - 0x98];
    f32 unkA0;
    u8 unkA4[0xB2 - 0xA4];
    s16 unkB2;
    s16 unkB4;
    u8 unkB6[0xB8 - 0xB6];
    f32 unkB8;
    u8 unkBC[0xF0 - 0xBC];
    u8 unkF0;
    u8 unkF1;
    u8 unkF2;
    u8 unkF3;
    u8 unkF4[0xFB - 0xF4];
    u8 unkFB;
} AAD_8062773C;

s16 func_global_asm_8062773C(Actor *arg0) {
    AAD_8062773C *aaD;
    s16 sp22;

    aaD = arg0->additional_actor_data;
    sp22 = aaD->unkB2 + 0x800;
    if (aaD->unkF0 != 0) {
        func_global_asm_8062217C(arg0, aaD->unkF0);
    } else {
        func_global_asm_8062217C(arg0, 1);
    }
    arg0->distance_from_floor = aaD->unkB8;
    aaD->unkF1 = 0xB;
    aaD->unkF3 = 1;
    func_global_asm_80627888(arg0);
    aaD->unk94 = aaD->unkA0 / 3.0;
    character_change_array[aaD->unkFB].fov_y = 45.0f;
    aaD->unk78 = aaD->unk0->x_position;
    aaD->unk7C = aaD->unk0->y_position + aaD->unk0->unk15E;
    aaD->unk80 = aaD->unk0->z_position;
    func_global_asm_8061B840(aaD, 0xB);
    func_global_asm_80605314(aaD->unk0, 0);
    aaD->unk0->unk6A &= 0xDFFF;
    return sp22;
}

typedef struct {
    u8 unk0[0xB2 - 0x0];
    s16 unkB2;
    s16 unkB4;
} AAD_80627878;

void func_global_asm_80627878(Actor *arg0) {
    AAD_80627878 *aaD;

    aaD = arg0->additional_actor_data;
    aaD->unkB4 = aaD->unkB2;
}

typedef struct {
    u8 unk0[0xB2 - 0x0];
    s16 unkB2;
    s16 unkB4;
} AAD_80627888;

void func_global_asm_80627888(Actor *arg0) {
    AAD_80627888 *aaD;

    aaD = arg0->additional_actor_data;
    aaD->unkB2 = aaD->unkB4;
    arg0->unk15F = (aaD->unkB2 / 4095.0) * 255.0;
}

void func_global_asm_80627948(Actor *arg0, u8 arg1, u8 arg2, u8 arg3) {
    s16 sp2E;
    s16 sp2C;

    if (func_global_asm_80671E00(arg0->x_position, arg0->y_position, arg0->z_position, 80.0f, &sp2E, &sp2C, 1, 0xBC)) {
        arg0->y_rotation = func_global_asm_80665DE0(character_change_array->look_at_eye_x, character_change_array->look_at_eye_z, arg0->x_position, arg0->z_position);
        playCutscene(arg0, arg2, arg3);
    } else {
        playCutscene(arg0, arg1, arg3);
    }
}
