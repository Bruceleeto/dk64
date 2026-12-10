#include "common.h"


const u8 D_global_asm_80757F70[] = {    
    0xFF,
    0xFF,
    0xFF,
    0xC8,
    0x00,
    0x32,
    0xDC,
    0xC8,
    0x00,
    0x32,
    0xC8,
    0x00,
    0xCA,
    0x5B,
    0xFF,
    0x00,
    0x96,
    0xFF,
    0x32,
    0x32,
    0xFA,
    0x00,
    0x00,
    0x00,
};

/*
const char D_global_asm_80757F88[] = ":";
const f64 D_global_asm_807580A8 = 0.01;
const f64 D_global_asm_807580B0 = 127.5;
const f64 D_global_asm_807580B8 = 255.0;
const f64 D_global_asm_807580C0 = 32767.0;
const f64 D_global_asm_807580C8 = 16383.5;
const f64 D_global_asm_807580D0 = 127.0;
const f64 D_global_asm_807580D8 = 255.0;
const f64 D_global_asm_807580E0 = 32767.0;
const f64 D_global_asm_807580E8 = 16383.5;
const f64 D_global_asm_807580F0 = 127.0;
const f64 D_global_asm_807580F8 = 255.0;
*/

void func_global_asm_80627C10(u8 arg0) {
    s32 index = arg0 * 3;
    gLastSpawnedActor->unk16A = D_global_asm_80757F70[index + 0];
    gLastSpawnedActor->unk16B = D_global_asm_80757F70[index + 1];
    gLastSpawnedActor->unk16C = D_global_asm_80757F70[index + 2];
}

void func_global_asm_80627C5C(u8 arg0, s16 arg1, u8 arg2) {
    u8 sp98[64];
    u8 sp58[64];
    u8 *var_s0;
    u8 sp44[16];
    s16 sp42;

    var_s0 = getTextString(1, arg0, 1);
    if (_strchr(var_s0, 0x3A) != NULL) {
        _strncpy(sp44, var_s0, sp42 = _strcspn(var_s0, ":") + 1);
        sp44[sp42] = 0;
        func_global_asm_8069D2AC(0xAU, 0x14, 0x18, sp44, 0U, arg1, 0x32U, 0x32U);
        func_global_asm_80627C10(arg2);
        var_s0 += strlen(sp44);
    }
    if (((s16) getCenterOfString(6, var_s0)) >= 0x12D) {
        sp42 = ((s32) strlen(var_s0)) / 2;
        while (var_s0[sp42] != ' ') {
            sp42--;
        }

        _strncpy(sp98, var_s0, sp42);
        sp98[sp42] = 0;
        _strncpy(sp58, (&var_s0[sp42]) + 1, 0xFFU);
        func_global_asm_8069D2AC(0U, 0, 0xCD, sp98, 0U, arg1, 0x32U, 0x32U);
        func_global_asm_80627C10(arg2);
        func_global_asm_8069D2AC(0U, 0, 0xD7, sp58, 0U, arg1, 0x32U, 0x32U);
        func_global_asm_80627C10(arg2);
        return;
    }
    func_global_asm_8069D2AC(0U, 0, 0xCD, var_s0, 0U, arg1, 0x32U, 0x32U);
    func_global_asm_80627C10(arg2);
}

Actor *func_global_asm_80627EA8(s16 spawn_trigger) {
    Actor *actor;

    if (spawn_trigger) {
        actor = getSpawnerTiedActor(spawn_trigger, 0);
    }
    if (!spawn_trigger || !actor) {
        actor = gPlayerPointer;
    }
    return actor;
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_80627F04
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2C910/func_global_asm_80627F04.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_807F5D70;
extern s16 D_global_asm_807F5D7C;

void func_global_asm_80627F04(s32 arg0, u32 arg1, u32 arg2) {
    s32 unksp3A; /* m2c: undeclared stack slot */
    s32 unksp3E; /* m2c: undeclared stack slot */
    s32 unksp3F; /* m2c: undeclared stack slot */
    s32 unksp46; /* m2c: undeclared stack slot */
    s32 unksp47; /* m2c: undeclared stack slot */
    s32 unksp4B; /* m2c: undeclared stack slot */
    s16 spA6;
    s16 spA4;
    s16 spA2;
    s16 spA0;
    void *sp9C;
    Actor *sp98;
    Actor *sp94;
    Actor *sp90;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    s16 sp72;
    s32 sp48;
    s32 sp44;
    s32 sp3C;
    s32 sp38;
    Actor *temp_v0_1237;
    Actor *temp_v0_488;
    Actor *temp_v0_662;
    Actor *temp_v0_711;
    Actor *temp_v0_761;
    Actor *temp_v0_771;
    Actor *temp_v0_776;
    Actor *var_v0_506;
    Actor *var_v1_863;
    AnimationStateUnk0 *temp_v0_790;
    f64 var_f0_1044;
    f64 var_f0_1318;
    f64 var_f0_875;
    f64 var_f0_964;
    f64 var_f2_1030;
    f64 var_f2_950;
    s16 temp_v1_526;
    s16 var_v0_1109;
    s16 var_v0_1116;
    s16 var_v1_1119;
    s16 var_v1_509;
    s32 temp_lo_841;
    s32 var_a2_1000;
    s32 var_a2_1081;
    s32 var_v0_1162;
    s32 var_v0_183;
    s32 var_v0_880;
    u32 temp_a1_142;
    u32 temp_t2_148;
    u32 temp_t9_153;
    void *temp_v1_1210;
    void *temp_v1_232;

    sp9C = gPlayerPointer->AAD_as_array[0];
    func_global_asm_8072E7DC(0xC, &sp94);
    temp_a1_142 = arg1 >> 0x10;
    temp_t2_148 = arg2 >> 0x10;
    spA0 = (s16) temp_a1_142;
    temp_t9_153 = arg0 & 0xFF;
    sp44 = (s32) (s16) arg1;
    spA2 = (s16) arg1;
    sp3C = (s32) (s16) temp_t2_148;
    spA4 = (s16) temp_t2_148;
    sp38 = (s32) (s16) arg2;
    spA6 = (s16) arg2;
    switch (temp_t9_153) {
    case 0x45:
        func_global_asm_80726E60(2U, 0x40U);
        return;
    case 0x42:
        var_v0_183 = 0x5A;
        if (sp44 != 0) {
            var_v0_183 = sp44;
        }
        func_global_asm_80627C5C((s16) temp_a1_142 & 0xFF, (s16) var_v0_183, unksp3F);
        return;
    case 0x41:
        func_global_asm_805FF8F8();
        return;
    case 0x3D:
        func_global_asm_805FF378((enum map_e) D_global_asm_8076AEF2, 0);
        return;
    case 0x3E:
        func_global_asm_805FF378(MAP_DK_ISLES_OVERWORLD, 0xC);
        return;
    case 0x40:
        func_global_asm_807127F4(0);
        return;
    case 0x36:
        func_global_asm_806C8E58((s16) ((s16) temp_a1_142 + 2));
        func_global_asm_806F0C18(gPlayerPointer);
        return;
    case 0x33:
        temp_v1_232 = func_global_asm_80627EA8((s16) temp_a1_142)->AAD_as_array[2];
        M2C_FIELD(temp_v1_232, s8 *, 0x30) = 0xFE;
        M2C_FIELD(temp_v1_232, s8 *, 0x33) = (s8) sp44;
        M2C_FIELD(temp_v1_232, s8 *, 0x22) = (s8) sp3C;
        M2C_FIELD(temp_v1_232, s8 *, 0x31) = 1;
        M2C_FIELD(temp_v1_232, s8 *, 0x32) = (s8) sp38;
        return;
    case 0x34:
        M2C_FIELD(func_global_asm_80627EA8((s16) temp_a1_142)->AAD_as_array[2], s8 *, 0x30) = 0xFF;
        return;
    case 0x0:
        M2C_FIELD(sp9C, s16 *, 0x70) = (s16) gPlayerPointer->y_rotation;
        M2C_FIELD(sp9C, f32 *, 0x6C) = (f32) (s16) temp_a1_142;
        M2C_FIELD(sp9C, f32 *, 0x74) = (f32) sp44;
        setAction(0x17, NULL, 0U);
        return;
    case 0x1:
        func_critter_80028EE8((sp3C + 6) & 0xFF, 0, 0xC8, (s16) temp_a1_142 & 0xFF, 0U, (u16) (sp44 + 0x28), 0x64U, 0xFFU);
        return;
    case 0x2:
        M2C_FIELD(sp9C, s32 *, 0x1F0) = (s32) (M2C_FIELD(sp9C, s32 *, 0x1F0) | 8);
        return;
    case 0x3:
        M2C_FIELD(sp9C, s32 *, 0x1F0) = (s32) (M2C_FIELD(sp9C, s32 *, 0x1F0) & ~8);
        return;
    case 0x24:
        func_global_asm_80724994(1U, (s16) temp_a1_142, unksp46, unksp3E, (s16) sp38);
        return;
    case 0x5:
        func_global_asm_807271F4((s16) temp_a1_142, 0, 0, 0, 0, 0, 0);
        return;
    case 0x4:
        if ((s16) temp_a1_142 != 0) {
            func_global_asm_80724994(3U, (s16) temp_a1_142, unksp46, unksp3E, (s16) sp38);
            return;
        }
        if (sp44 == 2) {
            gCurrentPlayer->animation_state->unk0->unk10 = -1;
            playActorAnimation(gCurrentPlayer, (s32) D_global_asm_80747750[sp3C]);
            if (sp38 != 0) {
                func_global_asm_80614D00(gCurrentPlayer, (f32) ((f64) sp38 / 100.0), 0.0f);
                return;
            }
        }
    default:
        return;
    case 0x6:
        func_global_asm_8061CF90(getSpawnerTiedActor((s16) temp_a1_142, 0U), unksp46);
        return;
    case 0x7:
        func_global_asm_8061D968((s16) temp_a1_142 & 0xFF, unksp47);
        return;
    case 0x2D:
        func_global_asm_8061CF80((s16) temp_a1_142);
        return;
    case 0x2E:
        func_global_asm_80627EA8((s16) temp_a1_142)->unk15E = (u8) sp44;
        return;
    case 0x25:
        func_global_asm_806F397C(gPlayerPointer, NULL, (s16) temp_a1_142, 0);
        return;
    case 0x26:
        func_global_asm_80641874((s16) temp_a1_142, unksp46);
        return;
    case 0x27:
        sp48 = (s32) unksp3F;
        func_global_asm_80656E58((s16) temp_a1_142, unksp46, 0U, unksp3F);
        func_global_asm_80656E58((s16) temp_a1_142, unksp46, 1U, unksp4B);
        func_global_asm_80656E58((s16) temp_a1_142, unksp46, 2U, unksp4B);
        func_global_asm_80656E58((s16) temp_a1_142, unksp46, 3U, unksp4B);
        return;
    case 0x8:
        func_global_asm_8061D934((s16) temp_a1_142 & 0xFF);
        return;
    case 0x2B:
        setIntroStoryPlaying((s16) temp_a1_142 & 0xFF);
        return;
    case 0x9:
        func_global_asm_8061DAAC((s16) temp_a1_142, unksp46, unksp3E);
        return;
    case 0x10:
        func_global_asm_8061F0B0(D_global_asm_807F5D10, unksp47, (s16) temp_a1_142 & 0xFFFF);
        return;
    case 0xA:
        if ((s16) temp_a1_142 != 0) {
            temp_v0_488 = getSpawnerTiedActor((s16) temp_a1_142, 0U);
            if (sp44 != 0) {
                temp_v0_488->object_properties_bitfield |= 4;
                return;
            }
            temp_v0_488->object_properties_bitfield &= ~4;
            return;
        }
        sp72 = 2;
        var_v0_506 = getSpawnerTiedActor(1, 0U);
        var_v1_509 = 2;
        if (var_v0_506 != NULL) {
            do {
                if (sp44 != 0) {
                    var_v0_506->object_properties_bitfield |= 4;
                } else {
                    var_v0_506->object_properties_bitfield &= ~4;
                }
                temp_v1_526 = var_v1_509 + 1;
                sp72 = temp_v1_526;
                var_v0_506 = getSpawnerTiedActor(var_v1_509, 0U);
                var_v1_509 = temp_v1_526;
            } while (var_v0_506 != NULL);
            return;
        }
        break;
    case 0xB:
        func_global_asm_807289E8((s16) temp_a1_142, unksp46, unksp3E, unksp3A);
        return;
    case 0x11:
        func_global_asm_806291B4(temp_a1_142 & 0xFF);
        return;
    case 0xC:
        func_global_asm_8067AB20(D_global_asm_807F5D10, sp94, 0x01000000, 1U, &spA0, 0U);
        return;
    case 0xD:
        func_global_asm_8067AB20(D_global_asm_807F5D10, sp94, 0x01000000, 0x10U, &spA0, 0U);
        spA6 = -1;
        func_global_asm_8067AB20(D_global_asm_807F5D10, sp94, 0x01000000, 0xEU, &spA0, 0U);
        return;
    case 0x12:
        func_global_asm_8067AB20(D_global_asm_807F5D10, sp94, 0x01000000, 0x14U, &spA0, 0U);
        return;
    case 0x31:
        if (sp38 != 0) {
            func_global_asm_80721560(0x320, 0x82, 0, 0x64U, 0x64U, 0x64U);
            func_global_asm_807215D0(1, 1);
            return;
        }
        func_global_asm_80721560(0x320, 0x82, 0, (s16) temp_a1_142 & 0xFF, (u8) sp44, (u8) sp3C);
        func_global_asm_807215D0(1, 0);
        return;
    case 0x32:
        func_global_asm_8065F49C((s32) (s16) temp_a1_142, (f32) sp44, (f32) sp3C, (f32) ((f64) sp38 * 0.01));
        return;
    case 0xE:
        func_global_asm_80729AA4((s16) temp_a1_142 & 0xFF);
        return;
    case 0x16:
        temp_v0_662 = getSpawnerTiedActor((s16) temp_a1_142, 0U);
        if (temp_v0_662 != NULL) {
            if (D_global_asm_807FBB68 & 2) {
                sp98 = temp_v0_662;
                moveAndScaleActorToAnother(gPlayerPointer, temp_v0_662, temp_v0_662->animation_state->scale[1]);
            } else {
                sp98 = temp_v0_662;
                moveAndScaleActorToAnother(gPlayerPointer, temp_v0_662, 0.15f);
                character_change_array->unk2C0 = 1;
            }
            func_global_asm_806CFF9C(gPlayerPointer);
            gPlayerPointer->object_properties_bitfield |= 4;
            sp98->control_state = 0x40;
            return;
        }
        break;
    case 0x20:
        temp_v0_711 = getSpawnerTiedActor((s16) temp_a1_142, 0U);
        if (temp_v0_711 != NULL) {
            moveAndScaleActorToAnother(temp_v0_711, gPlayerPointer, gPlayerPointer->animation_state->scale[1]);
            gPlayerPointer->control_state = 0x77;
            gPlayerPointer->control_state_progress = 0;
            return;
        }
        break;
    case 0x29:
        if (func_global_asm_8061B4B0() == 0) {
            func_global_asm_80712524((enum map_e) (s16) temp_a1_142, sp44);
            return;
        }
        break;
    case 0x43:
        if (func_global_asm_8061B4B0() == 0) {
            D_global_asm_8075536C = (s8) sp3C;
            func_global_asm_80712524((enum map_e) (s16) temp_a1_142, sp44);
            return;
        }
        break;
    case 0x3F:
        func_global_asm_80713EB0((s16) temp_a1_142, sp44, sp3C);
        return;
    case 0x2A:
        temp_v0_761 = getSpawnerTiedActor((s16) temp_a1_142, 0U);
        if (temp_v0_761 != NULL) {
            temp_v0_761->control_state = 0x3C;
            return;
        }
        break;
    case 0x28:
        temp_v0_771 = getSpawnerTiedActor((s16) temp_a1_142, 0U);
        sp98 = temp_v0_771;
        if (temp_v0_771 != NULL) {
            temp_v0_776 = getSpawnerTiedActor(unksp46, 0U);
            if (temp_v0_776 != NULL) {
                sp90 = temp_v0_776;
                moveAndScaleActorToAnother(sp98, temp_v0_776, temp_v0_776->animation_state->scale[1]);
                temp_v0_790 = sp90->animation_state->unk0;
                func_global_asm_80613CA8(sp98, temp_v0_790->unk10, temp_v0_790->unk4, 0.0f);
                func_global_asm_8061421C(sp98);
                sp98->object_properties_bitfield |= 4;
                temp_v0_776->object_properties_bitfield &= ~4;
                return;
            }
        }
        break;
    case 0x13:
        if ((s16) temp_a1_142 != 0) {
            sp98 = getSpawnerTiedActor((s16) temp_a1_142, 0U);
        } else {
            sp98 = gPlayerPointer;
            func_global_asm_80672C30(gPlayerPointer);
        }
        func_global_asm_80724B5C(unksp47, unksp3F, sp98->position.f, &sp98->position.f[1], &sp98->position.f[2]);
        func_global_asm_8067A69C(NULL, sp98, sp98->position.f[0], sp98->position.f[2], 2U, 1U);
        temp_lo_841 = (s32) (sp38 << 0xC) / 360;
        sp98->unkEE = (s16) temp_lo_841;
        sp98->y_rotation = (s16) temp_lo_841;
        sp98->unk9C = sp98->position.f[1];
        renderActor(sp98, 0U);
        func_global_asm_80614A64(sp98);
        return;
    case 0x14:
        if ((s16) temp_a1_142 >= 0) {
            if ((s16) temp_a1_142 != 0) {
                var_v1_863 = getSpawnerTiedActor((s16) temp_a1_142, 0U);
            } else {
                var_v1_863 = gPlayerPointer;
                sp98 = var_v1_863;
            }
            if (sp3C != 0) {
                var_f0_875 = (f64) sp3C;
            } else {
                var_f0_875 = 127.5;
            }
            var_v0_880 = 0x7F;
            if (sp38 != 0) {
                var_v0_880 = sp38;
            }
            D_global_asm_807F5D7C = playSoundAtPosition(var_v1_863->position.f[0], var_v1_863->position.f[1], var_v1_863->position.f[2], unksp46, (u8) (u32) var_f0_875, (s16) var_v0_880, 0U, 0U, 0.0f, 0U);
            return;
        }
        if (sp44 < 0x800) {
            if (sp3C != 0) {
                var_f2_950 = ((f64) sp3C / 255.0) * 32767.0;
            } else {
                var_f2_950 = 16383.5;
            }
            if (sp38 != 0) {
                var_f0_964 = (f64) sp38 / 127.0;
            } else {
                var_f0_964 = 0.0;
            }
            if (M2C_ERROR(/* cfc1 */) & 0x78) {
                if (!(M2C_ERROR(/* cfc1 */) & 0x78)) {
                    var_a2_1000 = (s32) (var_f2_950 - 2147483648.0) | 0x80000000;
                } else {
                    goto block_96;
                }
            } else {
                var_a2_1000 = (s32) var_f2_950;
                if (var_a2_1000 < 0) {
block_96:
                    var_a2_1000 = -1;
                }
            }
            func_global_asm_80737638((ALBank *) D_global_asm_8076D1F8, unksp46, var_a2_1000 & 0xFFFF, 0x3FU, (f32) var_f0_964, 0U, -((s16) temp_a1_142 * 4) + D_global_asm_807F5D6C);
            return;
        }
        if (sp3C != 0) {
            var_f2_1030 = ((f64) sp3C / 255.0) * 32767.0;
        } else {
            var_f2_1030 = 16383.5;
        }
        if (sp38 != 0) {
            var_f0_1044 = (f64) sp38 / 127.0;
        } else {
            var_f0_1044 = 0.0;
        }
        if (M2C_ERROR(/* cfc1 */) & 0x78) {
            if (!(M2C_ERROR(/* cfc1 */) & 0x78)) {
                var_a2_1081 = (s32) (var_f2_1030 - 2147483648.0) | 0x80000000;
            } else {
                goto block_108;
            }
        } else {
            var_a2_1081 = (s32) var_f2_1030;
            if (var_a2_1081 < 0) {
block_108:
                var_a2_1081 = -1;
            }
        }
        func_global_asm_80737638((ALBank *) D_global_asm_8076D1FC, (s16) (sp44 - 0x7FF), var_a2_1081 & 0xFFFF, 0x3FU, (f32) var_f0_1044, 0U, -((s16) temp_a1_142 * 4) + D_global_asm_807F5D6C);
        return;
    case 0x19:
        if ((s16) temp_a1_142 > 0) {
            var_v0_1109 = (s16) temp_a1_142;
        } else {
            var_v0_1109 = -(s16) temp_a1_142;
        }
        if (var_v0_1109 <= 0) {
            var_v0_1116 = 0;
        } else {
            var_v1_1119 = -(s16) temp_a1_142;
            if ((s16) temp_a1_142 > 0) {
                var_v1_1119 = (s16) temp_a1_142;
            }
            var_v0_1116 = var_v1_1119 - 1;
        }
        func_global_asm_80737924(*(&D_global_asm_807F5D70 + (var_v0_1116 * 4)));
        return;
    case 0x1A:
        func_global_asm_80737924(D_global_asm_807457E4[D_global_asm_807F5D7C]);
        return;
    case 0x38:
        if ((s16) temp_a1_142 != 0) {
            sp98 = getSpawnerTiedActor((s16) temp_a1_142, 0U);
        } else {
            sp98 = gPlayerPointer;
        }
        if (sp3C != 0) {
            var_v0_1162 = sp3C;
        } else {
            var_v0_1162 = 0xFF;
        }
        func_global_asm_80604CBC(sp98, unksp46, 0U, 1U, 0U, (u8) var_v0_1162, 1.0f, (s8) sp38);
        return;
    case 0x37:
        if ((s16) temp_a1_142 != 0) {
            sp98 = getSpawnerTiedActor((s16) temp_a1_142, 0U);
        } else {
            sp98 = gPlayerPointer;
        }
        func_global_asm_80605314(sp98, 0U);
        return;
    case 0x1B:
        func_global_asm_80602B60((s32) (s16) temp_a1_142, 0U);
        return;
    case 0x44:
        func_global_asm_80602488((s16) temp_a1_142 & 0xFF);
        return;
    case 0x3C:
        temp_v1_1210 = getSpawnerTiedActor(1, 0U)->AAD_as_array[2];
        M2C_FIELD(temp_v1_1210, u8 *, 0xD) = (u8) (M2C_FIELD(temp_v1_1210, u8 *, 0xD) | (s16) temp_a1_142);
        return;
    case 0x3B:
        func_global_asm_80627EA8((s16) temp_a1_142)->unk146 = (u16) sp44;
        return;
    case 0x1C:
        func_global_asm_80627EA8((s16) temp_a1_142)->y_rotation = character_change_array->unk2C8 & 0xFFF;
        return;
    case 0x30:
        temp_v0_1237 = func_global_asm_80627EA8((s16) temp_a1_142);
        if (sp44 >= 0) {
            temp_v0_1237->unk16A = (u8) sp44;
            temp_v0_1237->object_properties_bitfield |= 0x800000;
            temp_v0_1237->unk16B = (u8) sp3C;
            temp_v0_1237->unk16C = (u8) sp38;
            return;
        }
        temp_v0_1237->object_properties_bitfield &= 0xFF7FFFFF;
        return;
    case 0x2C:
        sp98 = func_global_asm_80627EA8((s16) temp_a1_142);
        func_global_asm_80724B5C(unksp47, unksp3F, &sp84, &sp80, &sp7C);
        sp98->y_rotation = func_global_asm_80665DE0(sp84, sp7C, sp98->position.f[0], sp98->position.f[2]);
        return;
    case 0x2F:
        func_global_asm_8063DA40((s16) temp_a1_142, unksp3A);
        if (sp44 != 0) {
            func_global_asm_8063DA40((s16) sp44, unksp3A);
        }
        if (sp3C != 0) {
            func_global_asm_8063DA40(unksp3E, unksp3A);
            return;
        }
        break;
    case 0x15:
        func_global_asm_8063DA40((s16) temp_a1_142, unksp46);
        return;
    case 0x17:
        if (sp44 != 0) {
            var_f0_1318 = (f64) sp44 / 255.0;
        } else {
            var_f0_1318 = 0.0;
        }
        playSong((enum music_e) (s16) temp_a1_142, (f32) var_f0_1318);
        return;
    case 0x18:
        func_global_asm_8070E8DC(1U);
        /* fallthrough */
    case 0x39:
        loadText(func_global_asm_80627EA8((s16) temp_a1_142), unksp46, unksp3F);
        return;
    case 0x1E:
        spawnActor(ACTOR_SQUAWKS_1, 0x1D);
        gLastSpawnedActor->unkF0 = (s16) sp3C;
        loadText(gLastSpawnedActor, (s16) temp_a1_142 & 0xFFFF, unksp47);
        return;
    case 0x1D:
        func_global_asm_8061CAD8();
        return;
    case 0x21:
        func_global_asm_8061C2C4(D_global_asm_807F5D10, 0x8000);
        return;
    case 0x22:
        if ((s16) temp_a1_142 != 0) {
            func_global_asm_805FF378((enum map_e) (s16) temp_a1_142, sp44);
            return;
        }
        func_global_asm_80712830(gPlayerPointer, 0);
        return;
    case 0x23:
        loading_zone_transition_type = (s8) (s16) temp_a1_142;
        loading_zone_transition_speed = (f32) ((f64) sp44 / 100.0);
        return;
    case 0x3A:
        func_global_asm_8071268C();
        return;
    case 0x35:
        if ((s16) temp_a1_142 == 0) {
            func_global_asm_80687C48();
        }
        break;
    }
}
/* Warning: struct N_PVoice_s is not defined (only forward-declared) */
#endif

void func_critter_80028EE8(u8, s32, s16, u8, u16, u16, u8, u8);
void func_global_asm_80613CA8(Actor*, s16, f32, f32);
void func_global_asm_8061421C(Actor *);
void func_global_asm_806C8E58(s16);
void func_global_asm_80713EB0(s16, s32, s32);
void func_global_asm_807289E8(s16, s16, s16, s16);
void func_global_asm_80737924(SoundState *);
void func_global_asm_80627C5C(u8, s16, u8);
extern void *D_global_asm_8076D1FC;
extern f32 D_global_asm_807F5D6C[];
extern SoundState *D_807F5D70[];
extern s16 D_807F5D7C;
extern SoundState *D_global_asm_807457E4[];
extern u16 D_global_asm_80747750[];
extern s8 D_global_asm_8075536C;
extern s16 D_global_asm_8076AEF2;
extern void *D_global_asm_8076D1F8;
extern s32 D_global_asm_807FBB68;
extern f32 loading_zone_transition_speed;
extern s8 loading_zone_transition_type;

typedef struct Struct80627F04_17C {
    u8 unk0[0xD];
    u8 unkD;
    u8 unkE[0x22 - 0xE];
    u8 unk22;
    u8 unk23[0x30 - 0x23];
    s8 unk30;
    s8 unk31;
    s8 unk32;
    s8 unk33;
} Struct80627F04_17C;

// I hate this
typedef union Struct80627F04_dp {
    s32 dp_32;
    struct {
        u16 dp_16u;
        u16 dp_16l;
    };
    struct {
        u8 dp_8u[3];
        u8 dp_8l;
    };
} Struct80627F04_dp;

/*
void func_global_asm_80627F04(s32 arg0, s32 arg1, s32 arg2) {
    s16 spA6;
    s16 spA4;
    s16 spA2;
    s16 spA0;
    PlayerAdditionalActorData *sp9C;
    Actor *actor_v2;
    Actor *sp94;
    Actor *sp90;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    s16 i; // 72
    f32 var_f0;
    f32 var_f2;
    s16 var_v1_3;
    s32 temp_lo;
    s32 var_a2;
    s32 var_v0;
    s32 var_v0_3;
    u8 tmp;
    Actor *actor_v;
    s32 temp_s0; // Not on stack
    Struct80627F04_17C *temp_v1;
    Struct80627F04_dp sp48;
    Struct80627F04_dp sp44;
    Struct80627F04_dp sp3C;
    Struct80627F04_dp sp38;

    sp9C = gPlayerPointer->additional_actor_data;
    func_global_asm_8072E7DC(0xC, &sp94);
    temp_s0 = arg1 >> 0x10;
    sp3C.dp_32 = (s16)arg2 >> 0x10;
    spA0 = temp_s0;
    tmp = arg0;
    sp44.dp_32 = (s16)arg1;
    spA2 = (s16)arg1;
    spA4 = arg2;
    sp38.dp_32 = (s16)arg2;
    spA6 = (s16)arg2;
    switch (tmp) {
    case 0x45:
        func_global_asm_80726E60(2U, 0x40U);
        return;
    case 0x42:
        var_v0 = sp44.dp_32 ? sp44.dp_16l : 0x5A;
        func_global_asm_80627C5C(temp_s0, var_v0, sp3C.dp_8l);
        return;
    case 0x41:
        func_global_asm_805FF8F8();
        return;
    case 0x3D:
        func_global_asm_805FF378(D_global_asm_8076AEF2, 0);
        return;
    case 0x3E:
        func_global_asm_805FF378(MAP_DK_ISLES_OVERWORLD, 0xC);
        return;
    case 0x40:
        func_global_asm_807127F4(0);
        return;
    case 0x36:
        func_global_asm_806C8E58(temp_s0 + 2);
        func_global_asm_806F0C18(gPlayerPointer);
        return;
    case 0x33:
        temp_v1 = func_global_asm_80627EA8(temp_s0)->unk17C;
        temp_v1->unk30 = -2;
        temp_v1->unk33 = sp44.dp_32;
        temp_v1->unk22 = sp3C.dp_32;
        temp_v1->unk31 = 1;
        temp_v1->unk32 = sp38.dp_32;
        return;
    case 0x34:
        temp_v1 = func_global_asm_80627EA8(temp_s0)->unk17C;
        temp_v1->unk30 = -1;
        return;
    case 0x0:
        sp9C->unk70 = gPlayerPointer->y_rotation;
        sp9C->unk6C = temp_s0;
        sp9C->unk74 = sp44.dp_32;
        setAction(0x17, NULL, 0U);
        return;
    case 0x1:
        func_critter_80028EE8(sp3C.dp_32 + 6, 0, 0xC8, temp_s0, 0, sp44.dp_32 + 0x28, 0x64, 0xFF);
        return;
    case 0x2:
        sp9C->unk1F0 |= 8;
        return;
    case 0x3:
        sp9C->unk1F0 &= ~8;
        return;
    case 0x24:
        func_global_asm_80724994(1U, temp_s0, sp44.dp_32, sp3C.dp_32, sp38.dp_32);
        return;
    case 0x5:
        func_global_asm_807271F4(temp_s0, 0, 0, 0, 0, 0, 0);
        return;
    case 0x4:
        if (temp_s0 != 0) {
            func_global_asm_80724994(3U, temp_s0, sp44.dp_32, sp3C.dp_32, sp38.dp_32);
            return;
        }
        if (sp44.dp_32 == 2) {
            gCurrentPlayer->animation_state->unk0->unk10 = -1;
            playActorAnimation(gCurrentPlayer, D_global_asm_80747750[sp3C.dp_32]);
            if (sp38.dp_32 != 0) {
                func_global_asm_80614D00(gCurrentPlayer, (f64)sp38.dp_32 / 100.0, 0.0f);
                return;
            }
        }
    default:
        return;
    case 0x6:
        actor_v = getSpawnerTiedActor(temp_s0, 0U);
        func_global_asm_8061CF90(actor_v, sp44.dp_32);
        return;
    case 0x7:
        func_global_asm_8061D968(temp_s0, sp44.dp_32);
        return;
    case 0x2D:
        func_global_asm_8061CF80(temp_s0);
        return;
    case 0x2E:
        func_global_asm_80627EA8(temp_s0)->unk15E = sp44.dp_32;
        return;
    case 0x25:
        func_global_asm_806F397C(gPlayerPointer, NULL, temp_s0, 0);
        return;
    case 0x26:
        func_global_asm_80641874(temp_s0, sp44.dp_32);
        return;
    case 0x27:
        func_global_asm_80656E58(temp_s0, sp44.dp_32, 0U, sp3C.dp_32);
        func_global_asm_80656E58(temp_s0, sp44.dp_32, 1U, sp3C.dp_32);
        func_global_asm_80656E58(temp_s0, sp44.dp_32, 2U, sp3C.dp_32);
        func_global_asm_80656E58(temp_s0, sp44.dp_32, 3U, sp3C.dp_32);
        return;
    case 0x8:
        func_global_asm_8061D934(temp_s0);
        return;
    case 0x2B:
        setIntroStoryPlaying(temp_s0);
        return;
    case 0x9:
        func_global_asm_8061DAAC(temp_s0, sp44.dp_32, sp3C.dp_32);
        return;
    case 0x10:
        func_global_asm_8061F0B0(D_global_asm_807F5D10, sp44.dp_32, temp_s0);
        return;
    case 0xA:
        if (temp_s0) {
            actor_v = getSpawnerTiedActor(temp_s0, 0U);
            if (sp44.dp_32) {
                actor_v->object_properties_bitfield |= 4;
            } else {
                actor_v->object_properties_bitfield &= ~4;
            }
            return;
        }
        actor_v = getSpawnerTiedActor(1, 0);
        i = 2;
        while (actor_v) {
            if (sp44.dp_32) {
                actor_v->object_properties_bitfield |= 4;
            } else {
                actor_v->object_properties_bitfield &= ~4;
            }
            actor_v = getSpawnerTiedActor(i++, 0);
        }
        break;
    case 0xB:
        func_global_asm_807289E8(temp_s0, sp44.dp_32, sp3C.dp_32, sp38.dp_32);
        return;
    case 0x11:
        func_global_asm_806291B4(temp_s0);
        return;
    case 0xC:
        func_global_asm_8067AB20(D_global_asm_807F5D10, sp94, 0x01000000, 1U, &spA0, 0U);
        return;
    case 0xD:
        func_global_asm_8067AB20(D_global_asm_807F5D10, sp94, 0x01000000, 0x10U, &spA0, 0U);
        spA6 = -1;
        func_global_asm_8067AB20(D_global_asm_807F5D10, sp94, 0x01000000, 0xEU, &spA0, 0U);
        return;
    case 0x12:
        func_global_asm_8067AB20(D_global_asm_807F5D10, sp94, 0x01000000, 0x14U, &spA0, 0U);
        return;
    case 0x31:
        if (sp38.dp_32) {
            func_global_asm_80721560(0x320, 0x82, 0, 0x64, 0x64, 0x64);
            func_global_asm_807215D0(1, 1);
            return;
        }
        func_global_asm_80721560(0x320, 0x82, 0, temp_s0, sp44.dp_32, sp3C.dp_32);
        func_global_asm_807215D0(1, 0);
        return;
    case 0x32:
        func_global_asm_8065F49C(temp_s0, sp44.dp_32, sp3C.dp_32, sp38.dp_32 * 0.01);
        return;
    case 0xE:
        func_global_asm_80729AA4(temp_s0);
        return;
    case 0x16:
        actor_v2 = getSpawnerTiedActor(temp_s0, 0U);
        if (actor_v2 != NULL) {
            if (D_global_asm_807FBB68 & 2) {
                moveAndScaleActorToAnother(gPlayerPointer, actor_v2, actor_v2->animation_state->scale[1]);
            } else {
                moveAndScaleActorToAnother(gPlayerPointer, actor_v2, 0.15f);
                character_change_array->unk2C0 = 1;
            }
            func_global_asm_806CFF9C(gPlayerPointer);
            gPlayerPointer->object_properties_bitfield |= 4;
            actor_v2->control_state = 0x40;
            return;
        }
        break;
    case 0x20:
        actor_v = getSpawnerTiedActor(temp_s0, 0U);
        if (actor_v != NULL) {
            moveAndScaleActorToAnother(actor_v, gPlayerPointer, gPlayerPointer->animation_state->scale[1]);
            gPlayerPointer->control_state = 0x77;
            gPlayerPointer->control_state_progress = 0;
            return;
        }
        break;
    case 0x29:
        if (!func_global_asm_8061B4B0()) {
            func_global_asm_80712524(temp_s0, sp44.dp_32);
            return;
        }
        break;
    case 0x43:
        if (func_global_asm_8061B4B0() == 0) {
            D_global_asm_8075536C = sp3C.dp_32;
            func_global_asm_80712524(temp_s0, sp44.dp_32);
            return;
        }
        break;
    case 0x3F:
        func_global_asm_80713EB0(temp_s0, sp44.dp_32, sp3C.dp_32);
        return;
    case 0x2A:
        actor_v = getSpawnerTiedActor(temp_s0, 0U);
        if (actor_v != NULL) {
            actor_v->control_state = 0x3C;
            return;
        }
        break;
    case 0x28:
        actor_v2 = getSpawnerTiedActor(temp_s0, 0U);
        if (actor_v2 != NULL) {
            actor_v = getSpawnerTiedActor(sp44.dp_32, 0U);
            if (actor_v != NULL) {
                sp90 = actor_v;
                moveAndScaleActorToAnother(actor_v2, actor_v, actor_v->animation_state->scale[1]);
                func_global_asm_80613CA8(actor_v2, sp90->animation_state->unk0->unk10, sp90->animation_state->unk0->unk4, 0);
                func_global_asm_8061421C(actor_v2);
                actor_v2->object_properties_bitfield |= 4;
                actor_v->object_properties_bitfield &= ~4;
                return;
            }
        }
        break;
    case 0x13:
        if (temp_s0 != 0) {
            actor_v2 = getSpawnerTiedActor(temp_s0, 0U);
        } else {
            actor_v2 = gPlayerPointer;
            func_global_asm_80672C30(gPlayerPointer);
        }
        func_global_asm_80724B5C(sp44.dp_32, sp3C.dp_32, &actor_v2->x_position, &actor_v2->y_position, &actor_v2->z_position);
        func_global_asm_8067A69C(NULL, actor_v2, actor_v2->x_position, actor_v2->z_position, 2U, 1U);
        temp_lo = (s32) (sp38.dp_32 << 0xC) / 360;
        actor_v2->unkEE = temp_lo;
        actor_v2->y_rotation = temp_lo;
        actor_v2->unk9C = actor_v2->y_position;
        renderActor(actor_v2, 0U);
        func_global_asm_80614A64(actor_v2);
        return;
    case 0x14:
        if (temp_s0 >= 0) {
            if (temp_s0 != 0) {
                actor_v2 = getSpawnerTiedActor(temp_s0, 0U);
            } else {
                actor_v2 = gPlayerPointer;
            }
            if (sp3C.dp_32 != 0) {
                var_f0 = (f64)sp3C.dp_32;
            } else {
                var_f0 = 127.5;
            }
            var_v0_3 = 0x7F;
            if (sp38.dp_32 != 0) {
                var_v0_3 = sp38.dp_32;
            }
            D_global_asm_807F5D7C = playSoundAtPosition(
                actor_v2->x_position,
                actor_v2->y_position,
                actor_v2->z_position,
                sp44.dp_32,
                var_f0,
                var_v0_3,
                0U, 0U, 0.0f, 0U);
            return;
        }
        if (sp44.dp_32 < 0x800) {
            if (sp3C.dp_32 != 0) {
                var_f2 = (sp3C.dp_32 / 255.0) * 32767.0;
            } else {
                var_f2 = 16383.5;
            }
            if (sp38.dp_32 != 0) {
                var_f0 = sp38.dp_32 / 127.0;
            } else {
                var_f0 = 0.0;
            }
            func_global_asm_80737638(D_global_asm_8076D1F8, sp44.dp_32, var_f2, 0x3FU, var_f0, 0U, &D_global_asm_807F5D6C[-temp_s0]);
            return;
        }
        if (sp3C.dp_32 != 0) {
            var_f2 = (sp3C.dp_32 / 255.0) * 32767.0;
        } else {
            var_f2 = 16383.5;
        }
        if (sp38.dp_32 != 0) {
            var_f0 = sp38.dp_32 / 127.0;
        } else {
            var_f0 = 0.0;
        }
        func_global_asm_80737638(D_global_asm_8076D1FC, sp44.dp_32 - 0x7FF, var_f2, 0x3FU, var_f0, 0U, &D_global_asm_807F5D6C[temp_s0]);
        return;
    case 0x19:
        var_v1_3 = ABS(temp_s0);
        if (var_v1_3 <= 0) {
            var_v1_3 = 0;
        } else {
            var_v1_3--;
        }
        func_global_asm_80737924(D_807F5D70[var_v1_3]);
        return;
    case 0x1A:
        func_global_asm_80737924(D_global_asm_807457E4[D_807F5D7C]);
        return;
    case 0x38:
        if (temp_s0 != 0) {
            actor_v2 = getSpawnerTiedActor(temp_s0, 0U);
        } else {
            actor_v2 = gPlayerPointer;
        }
        if (sp3C.dp_32 != 0) {
            var_v0_3 = sp3C.dp_32;
        } else {
            var_v0_3 = 0xFF;
        }
        func_global_asm_80604CBC(actor_v2, sp44.dp_32, 0U, 1U, 0U, var_v0_3, 1.0f, sp38.dp_32);
        return;
    case 0x37:
        if (temp_s0 != 0) {
            actor_v2 = getSpawnerTiedActor(temp_s0, 0U);
        } else {
            actor_v2 = gPlayerPointer;
        }
        func_global_asm_80605314(actor_v2, 0U);
        return;
    case 0x1B:
        func_global_asm_80602B60(temp_s0, 0U);
        return;
    case 0x44:
        func_global_asm_80602488(temp_s0);
        return;
    case 0x3C:
        temp_v1 = getSpawnerTiedActor(1, 0U)->unk17C;
        temp_v1->unkD |= temp_s0;
        return;
    case 0x3B:
        func_global_asm_80627EA8(temp_s0)->unk146 = sp44.dp_32;
        return;
    case 0x1C:
        func_global_asm_80627EA8(temp_s0)->y_rotation = character_change_array->unk2C8 & 0xFFF;
        return;
    case 0x30:
        actor_v = func_global_asm_80627EA8(temp_s0);
        if (sp44.dp_32 >= 0) {
            actor_v->unk16A = sp44.dp_32;
            actor_v->object_properties_bitfield |= 0x800000;
            actor_v->unk16B = sp3C.dp_32;
            actor_v->unk16C = sp38.dp_32;
            return;
        }
        actor_v->object_properties_bitfield &= ~0x800000;
        return;
    case 0x2C:
        actor_v2 = func_global_asm_80627EA8(temp_s0);
        func_global_asm_80724B5C(sp44.dp_32, sp3C.dp_32, &sp84, &sp80, &sp7C);
        actor_v2->y_rotation = func_global_asm_80665DE0(sp84, sp7C, actor_v2->x_position, actor_v2->z_position);
        return;
    case 0x2F:
        func_global_asm_8063DA40(temp_s0, sp38.dp_32);
        if (sp44.dp_32 != 0) {
            func_global_asm_8063DA40(sp44.dp_32, sp38.dp_32);
        }
        if (sp3C.dp_32 != 0) {
            func_global_asm_8063DA40(sp3C.dp_32, sp38.dp_32);
            return;
        }
        break;
    case 0x15:
        func_global_asm_8063DA40(temp_s0, sp44.dp_32);
        return;
    case 0x17:
        if (sp44.dp_32 != 0) {
            var_f0 = sp44.dp_32 / 255.0;
        } else {
            var_f0 = 0.0;
        }
        playSong(temp_s0, var_f0);
        return;
    case 0x18:
        func_global_asm_8070E8DC(1U);
    case 0x39:
        loadText(func_global_asm_80627EA8(temp_s0), sp44.dp_32, sp3C.dp_32);
        return;
    case 0x1E:
        spawnActor(ACTOR_SQUAWKS_1, 0x1D);
        gLastSpawnedActor->unkF0 = sp3C.dp_32;
        loadText(gLastSpawnedActor, temp_s0, sp44.dp_32);
        return;
    case 0x1D:
        func_global_asm_8061CAD8();
        return;
    case 0x21:
        func_global_asm_8061C2C4(D_global_asm_807F5D10, 0x8000);
        return;
    case 0x22:
        if (temp_s0 != 0) {
            func_global_asm_805FF378(temp_s0, sp44.dp_32);
            return;
        }
        func_global_asm_80712830(gPlayerPointer, 0);
        return;
    case 0x23:
        loading_zone_transition_type = temp_s0;
        loading_zone_transition_speed = sp44.dp_32 / 100.0;
        return;
    case 0x3A:
        func_global_asm_8071268C();
        return;
    case 0x35:
        if (temp_s0 == 0) {
            func_global_asm_80687C48();
        }
        break;
    }
}
*/

s32 func_global_asm_80629148(void) {
    s32 phi_v1 = FALSE;
    if (gCurrentActorPointer->unk6A & 0x100) {
        gCurrentActorPointer->unk6A &= ~0x100;
        phi_v1 = TRUE;
    }
    return phi_v1;
}

void func_global_asm_80629174(void) {
    gCurrentActorPointer->unk6A &= ~0x100;
}
