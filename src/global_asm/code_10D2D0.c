#include "common.h"

extern s8 D_global_asm_80744504;

typedef struct global_asm_struct_21 {
    f32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 unk9;
    u8 unkA;
} Struct80708BB8;

// Displaylist stuff
#if 1 // NMDRAFT func_global_asm_807085D0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_10D2D0/func_global_asm_807085D0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
Gfx *func_global_asm_807085D0(Gfx *arg0, void *arg1, M2C_UNK arg2, void *arg3) {
    f32 spE8;
    f32 spA4;
    f32 spA0;
    f32 sp94;
    Gfx *temp_v0_293;
    Gfx *var_s2_105;
    f32 temp_f20_191;
    f32 temp_f20_66;
    f32 temp_f22_269;
    f32 temp_f24_181;
    f32 var_f0_217;
    f32 var_f0_304;
    f32 var_f6_116;
    f64 temp_f6_194;
    f64 var_f6_44;
    s16 temp_s0_156;
    s16 var_s3_106;
    s32 temp_f4_279;
    s32 temp_f6_282;
    s32 temp_s0_64;
    s32 temp_v0_355;
    s32 var_t5_250;
    s32 var_v1_358;
    s8 temp_v0_378;
    s8 var_s4_40;
    u16 temp_t6_38;
    void *temp_s2_198;
    void *temp_s2_76;
    void *temp_s2_82;
    void *temp_s2_94;

    temp_t6_38 = M2C_FIELD(arg3, u16 *, 0x2E0);
    var_s4_40 = M2C_FIELD(arg1, s8 *, 0x2FB);
    var_f6_44 = (f64) temp_t6_38;
    if ((s32) temp_t6_38 < 0) {
        var_f6_44 += 4294967296.0;
    }
    temp_s0_64 = ((M2C_FIELD(arg1, u8 *, 0x2FC) * 0x46) - 0x46) & 0xFF;
    temp_f20_66 = (f32) (var_f6_44 / 65535.0);
    if ((global_properties_bitfield & 3) || (func_global_asm_80714464() != 0)) {
        return arg0;
    }
    temp_s2_76 = arg0 + 8;
    arg0->words.w1 = &D_1000118;
    arg0->words.w0 = 0xDE000000;
    temp_s2_82 = temp_s2_76 + 8;
    M2C_FIELD(arg0, s32 *, 8) = 0xFC119623;
    M2C_FIELD(temp_s2_76, s32 *, 4) = 0xFF2FFFFF;
    temp_s2_94 = temp_s2_82 + 8;
    M2C_FIELD(temp_s2_76, s32 *, 8) = 0xE200001C;
    M2C_FIELD(temp_s2_82, s32 *, 4) = 0x504240;
    M2C_FIELD(temp_s2_82, s32 *, 8) = 0xDA380007;
    M2C_FIELD(temp_s2_94, Mtx **, 4) = &D_20000C0;
    var_s2_105 = temp_s2_94 + 8;
    var_s3_106 = 0;
    if ((s32) M2C_FIELD(arg1, u8 *, 0x2FC) > 0) {
        var_f6_116 = (f32) temp_s0_64;
        spA4 = temp_f20_66 * 511.0f;
        if (temp_s0_64 < 0) {
            var_f6_116 += 4294967296.0f;
        }
        spA0 = var_f6_116;
        sp94 = (f32) (s16) (s32) ((f64) temp_f20_66 * 200.0);
        do {
            temp_s0_156 = (var_s3_106 << 0xA) + (object_timer * 0xC8);
            spE8 = (f32) (((f64) func_global_asm_80612794(temp_s0_156) * 0.3) + 3.0);
            temp_f24_181 = (f32) (((f64) func_global_asm_80612794((s16) (temp_s0_156 + 0x800)) * 0.3) + 3.0);
            temp_f20_191 = (f32) ((f64) func_global_asm_80612794((s16) ((temp_s0_156 >> 1) + 0x200)) * 10.0);
            temp_f6_194 = (f64) func_global_asm_80612794(temp_s0_156) * 0.5;
            temp_s2_198 = var_s2_105 + 8;
            var_s2_105->words.w0 = 0xE7000000;
            var_s2_105->words.w1 = 0;
            M2C_FIELD(var_s2_105, s32 *, 8) = 0xFA000000;
            if (spA4 > 80.0f) {
                var_f0_217 = 80.0f;
            } else {
                var_f0_217 = spA4;
            }
            if (M2C_ERROR(/* cfc1 */) & 0x78) {
                if (!(M2C_ERROR(/* cfc1 */) & 0x78)) {
                    var_t5_250 = (s32) (var_f0_217 - 2.1474836e9f) | 0x80000000;
                } else {
                    goto block_15;
                }
            } else {
                var_t5_250 = (s32) var_f0_217;
                if (var_t5_250 < 0) {
block_15:
                    var_t5_250 = -1;
                }
            }
            M2C_FIELD(temp_s2_198, s32 *, 4) = (s32) ((var_t5_250 & 0xFF) | ~0xFF);
            temp_f22_269 = -temp_f24_181;
            temp_f4_279 = (s32) (sp94 + (f32) ((temp_f6_194 + 0.5) * 30.0));
            temp_f6_282 = (s32) (((f32) ((var_s3_106 * 0x8C) + 0x280) + temp_f20_191) - spA0);
            temp_v0_293 = displayImage(temp_s2_198 + 8, 0x5DU, 0, 2, 0x30, 0x2A, (s16) (s32) (s16) temp_f6_282, (s16) (s32) (s16) temp_f4_279, spE8, temp_f22_269, 0, 0.0f);
            temp_v0_293->words.w0 = 0xE7000000;
            temp_v0_293->words.w1 = 0;
            M2C_FIELD(temp_v0_293, s32 *, 8) = 0xFA000000;
            var_s2_105 = temp_v0_293 + 0x10;
            var_f0_304 = spA4;
            if (spA4 > 255.0f) {
                var_f0_304 = 255.0f;
            }
            M2C_FIELD(temp_v0_293, s32 *, 0xC) = (s32) (((u32) var_f0_304 & 0xFF) | ~0xFF);
            if (var_s4_40 > 0) {
                temp_v0_355 = var_s4_40 - 1;
                var_v1_358 = 3;
                if (temp_v0_355 < 3) {
                    var_v1_358 = temp_v0_355;
                }
                var_s2_105 = displayImage(var_s2_105, (var_v1_358 + 0x5A) & 0xFFFF, 0, 2, 0x30, 0x2A, (s16) (s32) (s16) temp_f6_282, (s16) (s32) (s16) temp_f4_279, spE8, temp_f22_269, 0, 0.0f);
            }
            temp_v0_378 = var_s4_40 - 4;
            if (temp_v0_378 < 0) {
                var_s4_40 = 0;
            } else {
                var_s4_40 = temp_v0_378;
            }
            var_s3_106 += 1;
        } while (var_s3_106 < (s32) M2C_FIELD(arg1, u8 *, 0x2FC));
    }
    var_s2_105->words.w0 = 0xE7000000;
    var_s2_105->words.w1 = 0;
    return var_s2_105 + 8;
}
#endif

/*
Gfx *func_global_asm_807085D0(Gfx *dl, PlayerProgress *arg1, CharacterProgress *arg2, CharacterChange *arg3) {
    f32 temp0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 inv_y_scale;
    f32 temp_f6;
    f32 x_scale; // e8
    s16 a;
    f32 y;
    s16 i;
    u8 temp_s0;
    s8 health;
    s32 x;
    s32 pad;
    f32 temp2;
    f32 temp1;

    health = arg1->health;
    temp_f20 = arg3->unk2E0 / 65535.0;
    temp_s0 = ((arg1->melons * 70) - 70);
    if ((global_properties_bitfield & 3) || (func_global_asm_80714464())) {
        return dl;
    }
    gSPDisplayList(dl++, &D_1000118);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gSPMatrix(dl++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    for (i = 0; i < arg1->melons; i++) {
        a = (i * 0X400) + (object_timer * 200);
        x_scale = (func_global_asm_80612794(a) * 0.3) + 3.0;
        inv_y_scale = (func_global_asm_80612794(a + 0x800) * 0.3) + 3.0;
        temp_f20_2 = func_global_asm_80612794((a >> 1) + 0x200) * 10.0;
        temp_f6 = ((func_global_asm_80612794(a) * 0.5) + 0.5) * 30.0;
        gDPPipeSync(dl++);
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, MIN(80.0f, temp_f20 * 511.0f));
        x = (((i * 140) + 0x280) + temp_f20_2) - temp_s0;
        y = (s16)(temp_f20 * 200.0) + temp_f6;
        dl = displayImage(dl, 0x5D, 
            0, 2, 0x30, 0x2A, x, y, 
            x_scale, -inv_y_scale, 0, 0.0f);
        gDPPipeSync(dl++);
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, MIN(255.0f, temp_f20 * 511.0f));
        if (health > 0) {
            dl = displayImage(dl, 
                MIN(health - 1, 3) + 0x5A, 0, 2,
                0x30, 0x2A, x, y,
                x_scale, -inv_y_scale, 0, 0.0f);
        }
        health = MAX(0, health - 4);
    }
    gDPPipeSync(dl++);
    return dl;
}
*/

void func_global_asm_80708BB8(Struct80708BB8 *arg0) {
    if ((D_global_asm_807FBB64 & 0x800)) {
        arg0->unk6 = 0x20;
    } else {
        arg0->unk6 = 1;
    }
    if (gameIsInDKTVMode()) {
        arg0->unk6 = 0x20;
    }
    arg0->unkA = 0;
    arg0->unk8 = 0;
    arg0->unk4 = 0;
    arg0->unk0 = 4.0f;
}

void func_global_asm_80708C24(s32 playerIndex, CharacterChange *arg1, PlayerProgress *arg2, s32 arg3) {
    s32 segmentsPerMelon;
    u8 sp28;

    sp28 = arg1->unk2DC.unk6;
    if (sp28 & 0x10) {
        arg1->unk2DC.unk6 ^= 0x10;
        if (arg2->unk2FD > 0) {
            segmentsPerMelon = func_global_asm_8070943C();
            arg2->health = MIN(arg2->health + arg2->unk2FD, arg2->melons * segmentsPerMelon);
        } else if (arg2->unk2FD < 0) {
            if (gameIsInAdventureMode() || gameIsInMysteryMenuMinigameMode()) {
                arg2->health += arg2->unk2FD;
            }
            if (arg2->health <= 0) {
                arg2->health = 0;
                arg1->unk2DC.unkA = 0xC;
                if (cc_number_of_players >= 2) {
                    func_multiplayer_80026B0C(playerIndex);
                }
            } else {
                playSound(0x24B, 0x7FFF, 63.0f, 1.0f, 0, 0);
            }
        }
        arg2->unk2FD = 0;
    }
    if ((!(global_properties_bitfield & 2) && func_global_asm_805FCA64()) || (sp28 & 0x80)) {
        arg1->unk2DC.unk9--;
        if (arg1->unk2DC.unk9 == 0) {
            arg1->unk2DC.unk9 = 0x11;
            arg1->unk2DC.unk8 = 3;
        }
    }
}

// doable
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80708DA4)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_10D2D0/func_global_asm_80708DA4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
Gfx *func_global_asm_807085D0(Gfx *, PlayerProgress *, CharacterProgress *, CharacterChange *); /* extern */

Gfx *func_global_asm_80708DA4(Gfx *dl, s16 arg1, CharacterChange *arg2) {
    CharacterProgress *sp38;
    u8 sp37;
    PlayerProgress *sp28;
    s32 sp24;
    PlayerProgress *temp_t9_50;
    f64 var_f10_328;
    f64 var_f18_248;
    f64 var_f4_173;
    f64 var_f6_97;
    s32 temp_a0_55;
    u16 temp_t3_227;
    u8 temp_t3_168;
    u8 temp_t3_91;
    u8 temp_t4_321;
    u8 temp_t5_242;
    u8 temp_v0_303;
    u8 temp_v0_382;
    u8 var_t0_56;

    temp_t9_50 = &D_global_asm_807FC950[arg1];
    sp38 = &temp_t9_50->character_progress[func_global_asm_806C8DE0((s32) arg1)];
    sp28 = temp_t9_50;
    temp_a0_55 = cc_number_of_players == 1;
    var_t0_56 = arg2->unk2DC.unk8;
    if (temp_a0_55 == 0) {
        var_t0_56 = 0;
    }
    if (temp_a0_55 == 0) {
        sp37 = var_t0_56;
        func_global_asm_80708C24((s32) arg1, arg2, sp28, (s32) sp38);
        arg2->unk2DC.unk6 &= 0xFFEA;
    }
    if ((s32) M2C_FIELD(arg2, u8 *, 0x2E3) & 0x10) {
        switch (var_t0_56) {                        /* switch 1; irregular */
        case 2:                                     /* switch 1 */
            arg2->unk2DC.unk9 = 0x32;
            break;
        case 3:                                     /* switch 1 */
            temp_t3_91 = arg2->unk2DC.unk9;
            var_f6_97 = (f64) temp_t3_91;
            if ((s32) temp_t3_91 < 0) {
                var_f6_97 += 4294967296.0;
            }
            arg2->unk2DC.unk9 = (u8) (u32) (18.0 - var_f6_97);
            arg2->unk2DC.unk8 = 1;
            break;
        }
    }
    if ((s32) M2C_FIELD(arg2, u8 *, 0x2E3) & 1) {
        arg2->unk2DC.unk6 ^= 1;
        switch (var_t0_56) {                        /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            break;
        case 0:                                     /* switch 2 */
            arg2->unk2DC.unk9 = 0x12;
            arg2->unk2DC.unk8 = 1;
            break;
        case 3:                                     /* switch 2 */
            temp_t3_168 = arg2->unk2DC.unk9;
            var_f4_173 = (f64) temp_t3_168;
            if ((s32) temp_t3_168 < 0) {
                var_f4_173 += 4294967296.0;
            }
            arg2->unk2DC.unk9 = (u8) (u32) (18.0 - var_f4_173);
            arg2->unk2DC.unk8 = 1;
            break;
        }
    } else if ((s32) M2C_FIELD(arg2, u8 *, 0x2E3) & 4) {
        arg2->unk2DC.unk9 = 1;
        arg2->unk2DC.unk8 = 2;
        temp_t3_227 = arg2->unk2DC.unk6 ^ 4;
        arg2->unk2DC.unk6 = temp_t3_227;
        arg2->unk2DC.unk6 = temp_t3_227 & 8;
    } else {
        switch (var_t0_56) {                        /* switch 3; irregular */
        case 1:                                     /* switch 3 */
            temp_t5_242 = arg2->unk2DC.unk9;
            var_f18_248 = (f64) temp_t5_242;
            if ((s32) temp_t5_242 < 0) {
                var_f18_248 += 4294967296.0;
            }
            sp24 = (s32) M2C_FIELD(arg2, u8 *, 0x2E3);
            temp_v0_303 = arg2->unk2DC.unk9;
            arg2->unk2DC.unk4 = (u16) (u32) ((f64) func_global_asm_80612D1C((f32) (((var_f18_248 / 18.0) * 1.5707963705062866) + 1.5707963705062866)) * 65535.0);
            arg2->unk2DC.unk9 = temp_v0_303 - 1;
            if (temp_v0_303 == 0) {
                arg2->unk2DC.unk8 = 2;
                arg2->unk2DC.unk9 = 0x32;
            }
            break;
        case 2:                                     /* switch 3 */
            sp24 = (s32) M2C_FIELD(arg2, u8 *, 0x2E3);
            func_global_asm_80708C24((s32) arg1, arg2, sp28, (s32) sp38);
            break;
        case 3:                                     /* switch 3 */
            temp_t4_321 = arg2->unk2DC.unk9;
            var_f10_328 = (f64) temp_t4_321;
            if ((s32) temp_t4_321 < 0) {
                var_f10_328 += 4294967296.0;
            }
            sp24 = (s32) M2C_FIELD(arg2, u8 *, 0x2E3);
            temp_v0_382 = arg2->unk2DC.unk9;
            arg2->unk2DC.unk4 = (u16) (u32) ((f64) func_global_asm_80612D1C((f32) ((1.5707963705062866 - ((var_f10_328 / 18.0) * 1.5707963705062866)) + 1.5707963705062866)) * 65535.0);
            arg2->unk2DC.unk9 = temp_v0_382 - 1;
            if (temp_v0_382 == 0) {
                arg2->unk2DC.unk8 = 0;
            }
            break;
        }
    }
    sp24 = (s32) M2C_FIELD(arg2, u8 *, 0x2E3);
    if (((func_global_asm_805FCA64() != 0) || ((s32) M2C_FIELD(arg2, u8 *, 0x2E3) & 0x80)) && ((arg2->unk2DC.unk8 != 0) || (arg2->unk2DC.unk6 != 0))) {
        dl = func_global_asm_807085D0(dl, sp28, sp38, arg2);
    }
    return dl;
}
#endif

/*
Gfx *func_global_asm_80708DA4(Gfx *dl, s16 playerIndex, CharacterChange* arg2) {
    CharacterProgress *sp38;
    PlayerProgress *sp28;
    s32 temp_a0;
    u8 temp;
    u8 var_t0;

    sp38 = &D_global_asm_807FC950[playerIndex].character_progress[func_global_asm_806C8DE0(arg1)];
    sp28 = &D_global_asm_807FC950[playerIndex];
    temp_a0 = cc_number_of_players == 1;
    var_t0 = arg2->unk2E4;
    temp = arg2->unk2DC.unk6;
    if (!temp_a0) {
        var_t0 = 0;
    }
    if (!temp_a0) {
        func_global_asm_80708C24(playerIndex, arg2, sp28, sp38);
        arg2->unk2DC.unk6 &= 0xFFEA;
    }
    if (temp & 0x10) {
        switch (var_t0) {
            case 2:
                arg2->unk2E5 = 0x32;
                break;
            case 3:
                arg2->unk2E5 = 18.0 - arg2->unk2E5;
                arg2->unk2E4 = 1;
                break;
        }
    }
    if (temp & 1) {
        arg2->unk2DC.unk6 ^= 1;
        switch (var_t0) {
            case 1:
                break;
            case 0:
                arg2->unk2E5 = 0x12;
                arg2->unk2E4 = 1;
                break;
            case 3:
                arg2->unk2E5 = 18.0 - arg2->unk2E5;
                arg2->unk2E4 = 1;
                break;
        }
    } else if (temp & 4) {
        arg2->unk2E5 = 1;
        arg2->unk2E4 = 2;
        arg2->unk2DC.unk6 ^= 4;
        arg2->unk2DC.unk6 &= 8;
    } else {
        switch (var_t0) {
            case 1:
                arg2->unk2E0 = func_global_asm_80612D1C(((arg2->unk2E5 / 18.0) * 1.57079637050628662) + 1.57079637050628662) * 65535.0;
                if (arg2->unk2E5-- == 0) {
                    arg2->unk2E4 = 2;
                    arg2->unk2E5 = 0x32;
                }
                break;
            case 2:
                func_global_asm_80708C24(playerIndex, arg2, sp28, sp38);
                break;
            case 3:
                arg2->unk2E0 = func_global_asm_80612D1C((1.57079637050628662 - ((arg2->unk2E5 / 18.0) * 1.57079637050628662)) + 1.57079637050628662) * 65535.0;
                if (arg2->unk2E5-- == 0) {
                    arg2->unk2E4 = 0;
                }
                break;
        }
    }
    if (func_global_asm_805FCA64() || (arg2->unk2DC.unk6 & 0x80)) {
        if (arg2->unk2E4 != 0 || arg2->unk2DC.unk6 != 0) {
            dl = func_global_asm_807085D0(dl, sp28, sp38, arg2);
        }
    }
    return dl;
}
*/

Gfx *func_global_asm_80709344(Gfx *dl) {
    s16 i;
    for (i = 0; i < cc_number_of_players; i++) {
        if (character_change_array[i].does_player_exist) {
            if (!(character_change_array[i].unk2DC.unk6 & 0x20)
            && (((character_change_array[i].unk2DC.unk8
                || character_change_array[i].unk2DC.unk6)
                && (D_global_asm_80744504 == 0))
                || (character_change_array[i].unk2DC.unk6 & 0x10))) {
                dl = func_global_asm_80708DA4(dl, i, &character_change_array[i]);
            }
        }
    }
    return dl;
}

// Segments per melon
s32 func_global_asm_8070943C(void) {
    return cc_number_of_players > 1 ? 10 : 4;
}

void func_global_asm_80709464(u8 playerIndex) {
    PlayerProgress *temp = &D_global_asm_807FC950[playerIndex];
    temp->health = temp->melons * func_global_asm_8070943C();
    temp->unk2FD = 0;
}
