#include "common.h"

// .rodata
const char D_global_asm_8075AA80[] = "JUNGLE";
const char D_global_asm_8075AA88[] = "TEMPLE";
const char D_global_asm_8075AA90[] = "TOY";
const char D_global_asm_8075AA94[] = "WRECK";
const char D_global_asm_8075AA9C[] = "FOREST";
const char D_global_asm_8075AAA4[] = "CRYSTAL";
const char D_global_asm_8075AAAC[] = "SPOOKY";
const char D_global_asm_8075AAB4[] = "WORLD";
const char D_global_asm_8075AABC[] = "HIDEOUT";
const char D_global_asm_8075AAC4[] = "BONUS";
const char D_global_asm_8075AACC[] = "MULTI";
const char D_global_asm_8075AAD4[] = "STORY";
const char D_global_asm_8075AADC[] = "TEST";
const char D_global_asm_8075AAE4[] = "SHARED";
// const char D_global_asm_8075AAEC[] = "q %s";
// const char D_global_asm_8075AAF4[] = "b %s";
// const char D_global_asm_8075AAFC[] = "%d";
// const char D_global_asm_8075AB00[] = "%d";
// const char D_global_asm_8075AB04[] = "%02d";
// const char D_global_asm_8075AB0C[] = "%d";
// const char D_global_asm_8075AB10[] = "%d";
// const char D_global_asm_8075AB14[] = "q %s";
// const char D_global_asm_8075AB1C[] = "b %s";

extern s8 D_global_asm_80750560[];
extern s8 D_global_asm_80750530[];
extern s16 D_global_asm_807505B8[];

extern char **D_global_asm_807FC7E0;
extern s16 D_global_asm_807FC828[];
extern s16 D_global_asm_807FC82A;
extern s16 D_global_asm_807FC82C;
extern s16 D_global_asm_807FC82E;
extern s16 D_global_asm_807FC830;
extern s16 D_global_asm_807FC832;
extern s16 D_global_asm_807FC834;
extern s16 D_global_asm_807FC836;
extern s16 D_global_asm_807FC838;

s32 func_global_asm_806A80C0(s8 arg0) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (arg0 == D_global_asm_80750560[i]) {
            return i;
        }
    }
    return 0;
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_806A8158
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_ACDC0/func_global_asm_806A8158.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern u8 D_global_asm_807467E4;
extern s8 D_global_asm_80750580;
extern M2C_UNK D_global_asm_80750584;
extern M2C_UNK D_global_asm_807505A4;
extern s8 D_global_asm_807505D4;
extern s32 D_global_asm_8076A098;
extern f32 D_global_asm_807FC7FC;
extern s8 D_global_asm_807FC800;
extern s16 D_global_asm_807FC802;
extern f32 D_global_asm_807FC804;
extern f32 D_global_asm_807FC808;
extern s8 D_global_asm_807FC80D;
extern s8 D_global_asm_807FC80E;
extern s16 D_global_asm_807FC83A;
extern s8 D_global_asm_807FC83C;
extern s8 D_global_asm_807FC8B8;
extern M2C_UNK func_global_asm_806A92B4;

void func_global_asm_806A8158(void) {
    s32 sp50;
    s32 sp4C;
    s32 sp44;
    s32 sp40;
    s32 sp38;
    s32 sp28;
    Actor *temp_v1_89;
    f32 temp_f0_1024;
    f32 temp_f2_818;
    s16 temp_v1_906;
    s16 var_a1_911;
    s16 var_t0_912;
    s32 temp_lo_907;
    s32 temp_t7_358;
    s32 temp_t7_639;
    s32 temp_t8_349;
    s32 temp_t9_996;
    s32 temp_v0_927;
    s32 var_a0_414;
    s32 var_a0_939;
    s32 var_a1_156;
    s32 var_a1_178;
    s32 var_a1_601;
    s32 var_t0_1002;
    s32 var_v1_157;
    s32 var_v1_179;
    s8 temp_a1_461;
    s8 temp_t8_1114;
    s8 temp_v0_1053;
    s8 temp_v0_278;
    s8 temp_v0_474;
    s8 temp_v0_544;
    s8 temp_v0_734;
    s8 temp_v0_940;
    s8 temp_v1_483;
    u16 temp_t4_361;
    u8 *temp_v0_162;
    u8 *temp_v0_184;
    u8 temp_v0_598;
    u8 var_a2_603;
    void *temp_s0_95;
    void *temp_v0_304;

    temp_v1_89 = gCurrentActorPointer;
    temp_s0_95 = temp_v1_89->AAD_as_array[0];
    switch (current_map) {                          /* switch 1; irregular */
    case MAP_JAPES_MINECART:                        /* switch 1 */
    case MAP_AZTEC_BEETLE_RACE:                     /* switch 1 */
    case MAP_FACTORY_CAR_RACE:                      /* switch 1 */
    case MAP_GALLEON_SEAL_RACE:                     /* switch 1 */
    case MAP_FUNGI_MINECART:                        /* switch 1 */
    case MAP_CAVES_BEETLE_RACE:                     /* switch 1 */
    case MAP_CASTLE_MINECART:                       /* switch 1 */
    case MAP_CASTLE_CAR_RACE:                       /* switch 1 */
        D_global_asm_807505CC = 1;
        break;
    default:                                        /* switch 1 */
        if ((func_global_asm_805FF000(current_map & 0xFF) == 9) || (D_global_asm_807FBB64 & 0x10000000)) {
            D_global_asm_807505CC = 2;
        } else {
            D_global_asm_807505CC = 0;
        }
        break;
    }
    if (!(temp_v1_89->object_properties_bitfield & 0x10)) {
        D_global_asm_807FC7E0 = malloc(0x6CU);
        var_a1_156 = 0;
        var_v1_157 = 0;
        do {
            sp28 = var_v1_157;
            sp50 = var_a1_156;
            temp_v0_162 = getTextString(0x24, var_a1_156, 0);
            var_a1_156 += 1;
            *(D_global_asm_807FC7E0 + var_v1_157) = temp_v0_162;
            var_v1_157 += 4;
        } while (var_a1_156 < 0x1B);
        D_global_asm_807FC7E8 = malloc(0x24U);
        var_a1_178 = 0;
        var_v1_179 = 0;
        do {
            sp28 = var_v1_179;
            sp50 = var_a1_178;
            temp_v0_184 = getTextString(0x23, var_a1_178, 0);
            var_a1_178 += 1;
            *(D_global_asm_807FC7E8 + var_v1_179) = temp_v0_184;
            var_v1_179 += 4;
        } while (var_a1_178 != 9);
        D_global_asm_8076A098 += 1;
        D_global_asm_807FC7FC = character_change_array->look_at_eye[1];
        D_global_asm_807505D4 = 0;
        D_global_asm_807FC8B8 = 0;
        D_global_asm_80750580 = 1;
        D_global_asm_807505D0 = 7;
        if ((D_global_asm_807505D0 >= 0) && (isFlagSet((s16) (D_global_asm_807505D0 + 0x1C5), 0U) == 0)) {
loop_22:
            D_global_asm_807505D0 -= 1;
            if (D_global_asm_807505D0 >= 0) {
                if (isFlagSet((s16) (D_global_asm_807505D0 + 0x1C5), 0U) == 0) {
                    goto loop_22;
                }
            }
        }
        D_global_asm_807505D0 += 1;
        M2C_FIELD(temp_s0_95, s8 *, 0x12) = 0;
        M2C_FIELD(temp_s0_95, s8 *, 0x17) = 0;
        M2C_FIELD(temp_s0_95, s8 *, 0x16) = -1;
        M2C_FIELD(temp_s0_95, f32 *, 0) = 1.0f;
        M2C_FIELD(temp_s0_95, f32 *, 4) = 0.0f;
        M2C_FIELD(temp_s0_95, s8 *, 0x14) = func_global_asm_806C8DE0(0);
        M2C_FIELD(temp_s0_95, s16 *, 8) = func_global_asm_806A80C0(getLevelIndex(D_global_asm_8076A0AB, 1U));
        if (D_global_asm_807505D0 < M2C_FIELD(temp_s0_95, s16 *, 8)) {
            M2C_FIELD(temp_s0_95, s16 *, 8) = 0;
        }
        temp_v0_278 = M2C_FIELD(temp_s0_95, s8 *, 0x14);
        M2C_FIELD(temp_s0_95, s16 *, 0xA) = M2C_FIELD(temp_s0_95, s16 *, 8);
        M2C_FIELD(temp_s0_95, s16 *, 0xC) = 0;
        M2C_FIELD(temp_s0_95, s16 *, 0xE) = 0xF0;
        M2C_FIELD(temp_s0_95, s8 *, 0x15) = 0;
        M2C_FIELD(temp_s0_95, s16 *, 0x10) = (s16) *(&D_global_asm_807505A4 + (temp_v0_278 * 2));
        D_global_asm_807FC802 = 0;
        D_global_asm_807FC800 = temp_v0_278;
        D_global_asm_807FC804 = 0.0f;
        D_global_asm_807FC808 = 0.0f;
        D_global_asm_807FC80C = 0;
        D_global_asm_807FC80D = D_global_asm_807FC80C;
        temp_v0_304 = malloc(0x1E0U);
        D_global_asm_807FC7F0.unk0 = temp_v0_304;
        D_global_asm_807FC7F0.unk4 = temp_v0_304 + 0xF0;
        M2C_FIELD(D_global_asm_807FC7F8, s8 *, 0) = 0;
        M2C_FIELD(D_global_asm_807FC7F8, s8 *, 1) = 0;
        D_global_asm_8075052C = 0;
        D_global_asm_807FC80E = 1;
        func_global_asm_806ABE3C();
        func_global_asm_806AA304((PauseAAD *) temp_s0_95, 0U);
        global_properties_bitfield &= 0xFFFEFFCF;
        func_global_asm_806291B4(7U);
    }
    if ((M2C_FIELD(temp_s0_95, f32 *, 0) == 0.0f) && (D_global_asm_807FC8B8 == 0)) {
        temp_t8_349 = M2C_FIELD(temp_s0_95, s8 *, 0x15) * 2;
        temp_t7_358 = M2C_FIELD((temp_s0_95 + temp_t8_349), s16 *, 8) != M2C_FIELD((temp_s0_95 + -temp_t8_349), s16 *, 0xA);
        sp44 = temp_t7_358;
        temp_t4_361 = character_change_array->new_controller_inputs->button;
        sp40 = (s32) temp_t4_361;
        if ((temp_t7_358 == 0) && (M2C_FIELD(temp_s0_95, f32 *, 4) == 0.0f) && (D_global_asm_807FC80D == D_global_asm_807FC80C)) {
            if (temp_t4_361 & 0x5000) {
                playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                if ((M2C_FIELD(temp_s0_95, s8 *, 0x12) == 0) && (M2C_FIELD(temp_s0_95, s8 *, 0x17) == 3)) {
                    M2C_FIELD(temp_s0_95, s8 *, 0x17) = 2;
                } else {
                    M2C_FIELD(temp_s0_95, s8 *, 0x16) = 1;
                    M2C_FIELD(temp_s0_95, s8 *, 0x13) = -1;
                }
                sp40 = 0;
            }
            if (*D_global_asm_807FC828 > 0) {
                var_a0_414 = 0;
                if (sp40 & 0x10) {
                    M2C_FIELD(temp_s0_95, s8 *, 0x13) = (s8) (M2C_FIELD(temp_s0_95, s8 *, 0x12) + 1);
                    if (M2C_FIELD(temp_s0_95, s8 *, 0x13) >= 4) {
                        M2C_FIELD(temp_s0_95, s8 *, 0x13) = 0;
                    }
                    var_a0_414 = 1;
                } else if (sp40 & 0x2000) {
                    var_a0_414 = 1;
                    M2C_FIELD(temp_s0_95, s8 *, 0x13) = (s8) (M2C_FIELD(temp_s0_95, s8 *, 0x13) - 1);
                    if (M2C_FIELD(temp_s0_95, s8 *, 0x13) < 0) {
                        M2C_FIELD(temp_s0_95, s8 *, 0x13) = 3;
                    }
                }
                if (var_a0_414 != 0) {
                    M2C_FIELD(temp_s0_95, s8 *, 0x16) = 1;
                    D_global_asm_8075052C = 0;
                    sp40 = 0;
                    playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                }
            }
        }
        temp_a1_461 = M2C_FIELD(temp_s0_95, s8 *, 0x12);
        switch (temp_a1_461) {                      /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            temp_v0_474 = M2C_FIELD(temp_s0_95, s8 *, 0x17);
            if (temp_v0_474 != 3) {
                temp_v1_483 = D_global_asm_807ECDEC->stick_y;
                if (temp_v1_483 < -0x32) {
                    if (D_global_asm_807FC80E == 0) {
                        M2C_FIELD(temp_s0_95, s8 *, 0x17) = (s8) (temp_v0_474 + 1);
                        sp40 = 0;
                        if (M2C_FIELD(temp_s0_95, s8 *, 0x17) >= 3) {
                            M2C_FIELD(temp_s0_95, s8 *, 0x17) = 0;
                        }
                        playSound(0x2A0, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                    }
                    D_global_asm_807FC80E = 1;
                } else if (temp_v1_483 >= 0x33) {
                    if (D_global_asm_807FC80E == 0) {
                        M2C_FIELD(temp_s0_95, s8 *, 0x17) = (s8) (temp_v0_474 - 1);
                        sp40 = 0;
                        if (M2C_FIELD(temp_s0_95, s8 *, 0x17) < 0) {
                            M2C_FIELD(temp_s0_95, s8 *, 0x17) = 2;
                        }
                        playSound(0x2A0, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                    }
                    D_global_asm_807FC80E = 1;
                } else {
                    D_global_asm_807FC80E = 0;
                }
                if (sp40 & 0x8000) {
                    temp_v0_544 = M2C_FIELD(temp_s0_95, s8 *, 0x17);
                    if (temp_v0_544 == 2) {
                        M2C_FIELD(temp_s0_95, s8 *, 0x17) = 3;
                    } else if (temp_v0_544 == 1) {
                        if (D_global_asm_807505CC != 0) {
                            func_global_asm_805FF378(current_map, 0);
                        } else if (M2C_FIELD(temp_s0_95, u8 *, 0x18) == 0) {
                            func_global_asm_8060DEC8();
                            M2C_FIELD(temp_s0_95, u8 *, 0x18) = 1U;
                        } else if (D_global_asm_807505D4 == 0) {
                            playSound(0x23C, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                            D_global_asm_807505D4 = 0x2D;
                        }
                    } else {
                        M2C_FIELD(temp_s0_95, s8 *, 0x16) = 1;
                        M2C_FIELD(temp_s0_95, s8 *, 0x13) = -1;
                    }
                }
            } else if (sp40 & 0x8000) {
                temp_v0_598 = getLevelIndex(D_global_asm_8076A0AB, 1U);
                var_a1_601 = temp_v0_598 == 8;
                var_a2_603 = temp_v0_598;
                if (var_a1_601 != 0) {
                    sp38 = (s32) temp_v0_598;
                    var_a2_603 = (u8) sp38;
                    var_a1_601 = func_global_asm_80712628() != 0;
                }
                D_global_asm_807FC8B8 = 1;
                if ((D_global_asm_807505CC == 0) && (var_a2_603 != 7) && (var_a2_603 != 0xD) && (var_a2_603 != 9) && (var_a1_601 == 0)) {
                    if (var_a2_603 == 0xA) {
                        func_global_asm_80712EDC();
                    } else {
                        sp38 = (s32) var_a2_603;
                        if (func_global_asm_805FEF74(current_map) == 0) {
                            temp_t7_639 = D_global_asm_807FBB64 & 1;
                            if ((temp_t7_639 != 0) && (var_a2_603 == 8)) {
                                setFlag(0x5C, 1U, 2U);
                                func_global_asm_805FF378(MAP_DK_ISLES_OVERWORLD, 0xC);
                            } else if ((temp_t7_639 != 0) && (current_map != MAP_FUNGI_SPIDER)) {
                                func_global_asm_805FF378(MAP_TROFF_N_SCOFF, 2);
                            } else {
                                func_global_asm_80600044((s32) var_a2_603);
                            }
                        }
                    }
                } else if (D_global_asm_807505CC != 0) {
                    if (D_global_asm_807505CC == 2) {
                        func_global_asm_805FF898();
                    } else {
                        func_global_asm_805FF544();
                    }
                } else if ((var_a2_603 == 7) || (var_a1_601 != 0)) {
                    func_global_asm_807127B4();
                }
            }
            break;
        case 1:                                     /* switch 2 */
            M2C_FIELD(temp_s0_95, s16 *, 0x10) = (s16) (*(&D_global_asm_807505A4 + (D_global_asm_807FC800 * 2)) + (s32) (D_global_asm_807FC804 * 0.5f * (f32) D_global_asm_807FC802));
            M2C_FIELD(temp_s0_95, s16 *, 0x10) = (s16) (M2C_FIELD(temp_s0_95, s16 *, 0x10) & 0xFFF);
            if (D_global_asm_807FC804 == 0.0f) {
                D_global_asm_807FC802 = 0;
                if (sp44 == 0) {
                    temp_v0_734 = D_global_asm_807ECDEC->stick_x;
                    if (temp_v0_734 < -0x28) {
                        do {
                            D_global_asm_807FC800 += 1;
                            D_global_asm_807FC802 -= 0x333;
                            if (D_global_asm_807FC800 >= 5) {
                                D_global_asm_807FC800 = 0;
                            }
                        } while (D_global_asm_80750530[D_global_asm_807FC800] == 0);
                    } else if (temp_v0_734 >= 0x29) {
                        do {
                            D_global_asm_807FC800 -= 1;
                            D_global_asm_807FC802 += 0x333;
                            if (D_global_asm_807FC800 < 0) {
                                D_global_asm_807FC800 = 4;
                            }
                        } while (D_global_asm_80750530[D_global_asm_807FC800] == 0);
                    }
                    if (M2C_FIELD(temp_s0_95, s8 *, 0x14) != D_global_asm_807FC800) {
                        D_global_asm_807FC804 = 2.0f;
                        playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                    }
                }
            } else {
                D_global_asm_807FC804 -= 0.125f;
                if (D_global_asm_807FC804 < 0.0f) {
                    D_global_asm_807FC804 = 0.0f;
                }
                M2C_FIELD(temp_s0_95, f32 *, 4) = (f32) (D_global_asm_807FC804 - 1.0f);
                temp_f2_818 = M2C_FIELD(temp_s0_95, f32 *, 4);
                if (temp_f2_818 < 0.0f) {
                    M2C_FIELD(temp_s0_95, f32 *, 4) = (f32) -temp_f2_818;
                }
                M2C_FIELD(temp_s0_95, f32 *, 4) = (f32) (1.0f - M2C_FIELD(temp_s0_95, f32 *, 4));
                M2C_FIELD(temp_s0_95, f32 *, 4) = (f32) (M2C_FIELD(temp_s0_95, f32 *, 4) * 1.3f);
                if ((M2C_FIELD(temp_s0_95, f32 *, 4) > 1.2f) && (M2C_FIELD(temp_s0_95, s8 *, 0x14) != D_global_asm_807FC800)) {
                    M2C_FIELD(temp_s0_95, s8 *, 0x14) = (s8) D_global_asm_807FC800;
                    playSound(0x2C9, 0x7FFF, 63.0f, 1.25f, 0U, 0U);
                    func_global_asm_806AA304((PauseAAD *) temp_s0_95, 1U);
                }
                if ((M2C_FIELD(temp_s0_95, s8 *, 0x14) == D_global_asm_807FC800) && (M2C_FIELD(temp_s0_95, f32 *, 4) > 1.0f)) {
                    M2C_FIELD(temp_s0_95, f32 *, 4) = 1.0f;
                }
            }
            func_global_asm_806ABC94((PauseAAD *) temp_s0_95, sp44, sp40);
            break;
        case 2:                                     /* switch 2 */
            M2C_FIELD(temp_s0_95, s16 *, 0x10) = (s16) (M2C_FIELD(temp_s0_95, s16 *, 0x10) + 0x28);
            M2C_FIELD(temp_s0_95, s16 *, 0x10) = (s16) (M2C_FIELD(temp_s0_95, s16 *, 0x10) & 0xFFF);
            func_global_asm_806ABC94((PauseAAD *) temp_s0_95, sp44, sp40);
            break;
        case 3:                                     /* switch 2 */
            temp_v1_906 = -func_global_asm_806CC10C((s16) (D_global_asm_807FC80D * D_global_asm_807FC83A), M2C_FIELD(temp_s0_95, s16 *, 0x10));
            temp_lo_907 = (s16) D_global_asm_807FC83A / 10;
            var_a1_911 = temp_v1_906;
            var_t0_912 = temp_v1_906;
            if (temp_v1_906 > 0) {
                if (temp_lo_907 < temp_v1_906) {
                    var_a1_911 = (s16) temp_lo_907;
                }
                M2C_FIELD(temp_s0_95, s16 *, 0x10) = (s16) (M2C_FIELD(temp_s0_95, s16 *, 0x10) + var_a1_911);
            } else if (temp_v1_906 < 0) {
                temp_v0_927 = -temp_lo_907;
                if (temp_v1_906 < temp_v0_927) {
                    var_a1_911 = (s16) temp_v0_927;
                }
                M2C_FIELD(temp_s0_95, s16 *, 0x10) = (s16) (M2C_FIELD(temp_s0_95, s16 *, 0x10) + var_a1_911);
            } else {
                var_a0_939 = 0;
                temp_v0_940 = D_global_asm_807ECDEC->stick_x;
                if (temp_v0_940 < -0x28) {
                    D_global_asm_807FC80D += 1;
                    if (D_global_asm_807FC80D >= D_global_asm_807FC83C) {
                        D_global_asm_807FC80D = 0;
                    }
                    var_a0_939 = 1;
                } else if (temp_v0_940 >= 0x29) {
                    var_a0_939 = 1;
                    D_global_asm_807FC80D -= 1;
                    if (D_global_asm_807FC80D < 0) {
                        D_global_asm_807FC80D = D_global_asm_807FC83C - 1;
                    }
                }
                if ((var_a0_939 != 0) && (D_global_asm_807FC80C != D_global_asm_807FC80D)) {
                    sp4C = (s32) var_t0_912;
                    playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                }
            }
            M2C_FIELD(temp_s0_95, s16 *, 0x10) = (s16) (M2C_FIELD(temp_s0_95, s16 *, 0x10) & 0xFFF);
            temp_t9_996 = (s16) D_global_asm_807FC83A >> 1;
            if (var_t0_912 < 0) {
                var_t0_912 = -var_t0_912;
            }
            var_t0_1002 = var_t0_912 - temp_t9_996;
            if (var_t0_1002 < 0) {
                var_t0_1002 = -var_t0_1002;
            }
            if (temp_t9_996 < var_t0_1002) {
                var_t0_1002 = temp_t9_996;
            }
            temp_f0_1024 = (f32) (temp_t9_996 - var_t0_1002) / (f32) ((f64) (f32) temp_t9_996 * 0.9);
            M2C_FIELD(temp_s0_95, f32 *, 4) = temp_f0_1024;
            if ((temp_f0_1024 > 1.0f) && (D_global_asm_807FC80C != D_global_asm_807FC80D)) {
                D_global_asm_807FC80C = D_global_asm_807FC80D;
            }
            break;
        }
    }
    if (M2C_FIELD(temp_s0_95, s8 *, 0x16) == 1) {
        M2C_FIELD(temp_s0_95, f32 *, 0) = (f32) (M2C_FIELD(temp_s0_95, f32 *, 0) + 0.13f);
        if (M2C_FIELD(temp_s0_95, f32 *, 0) > 1.3f) {
            temp_v0_1053 = M2C_FIELD(temp_s0_95, s8 *, 0x13);
            M2C_FIELD(temp_s0_95, f32 *, 0) = 1.0f;
            if (temp_v0_1053 == -1) {
                func_global_asm_806A9124();
            } else {
                M2C_FIELD(temp_s0_95, s8 *, 0x12) = temp_v0_1053;
                M2C_FIELD(temp_s0_95, s8 *, 0x16) = -1;
                func_global_asm_806AA304((PauseAAD *) temp_s0_95, 0U);
                playSound(0x2C9, 0x7FFF, 63.0f, 1.25f, 0U, 0U);
            }
        }
    } else if ((M2C_FIELD(temp_s0_95, f32 *, 0) > 0.0f) && (D_global_asm_8075052C == 0)) {
        M2C_FIELD(temp_s0_95, f32 *, 0) = (f32) (M2C_FIELD(temp_s0_95, f32 *, 0) - 0.2f);
        if (M2C_FIELD(temp_s0_95, f32 *, 0) < 0.0f) {
            M2C_FIELD(temp_s0_95, f32 *, 0) = 0.0f;
            D_global_asm_8075052C = 3;
            playSound(0x3C, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
        }
    }
    temp_t8_1114 = D_global_asm_807505D4 - 1;
    D_global_asm_807505D4 = temp_t8_1114;
    if (temp_t8_1114 < 0) {
        D_global_asm_807505D4 = 0;
    }
    if (D_global_asm_807467E4 == 0x1C) {
        playSound(0x23C, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
    }
    if (D_global_asm_8075052C != 0) {
        D_global_asm_8075052C -= 1;
        M2C_FIELD(temp_s0_95, f32 *, 0) = (f32) *(&D_global_asm_80750584 + (D_global_asm_8075052C * 4));
        character_change_array->look_at_eye[1] = (f32) ((f64) D_global_asm_807FC7FC + ((f64) M2C_FIELD(temp_s0_95, f32 *, 0) * 100.0));
    }
    addActorToTextOverlayRenderArray(func_global_asm_806AC048, gCurrentActorPointer, 1U);
    addActorToTextOverlayRenderArray(&func_global_asm_806A92B4, gCurrentActorPointer, 5U);
}
#endif

extern s32 *D_global_asm_807FC7E8;

typedef struct TempStruct807FC7F0 {
    void *unk0;
    s32 unk4;
} TempStruct807FC7F0;

typedef struct TempStruct807FC7F8 {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    s8 unk4;
} TempStruct807FC7F8;

extern TempStruct807FC7F0 D_global_asm_807FC7F0;
extern s8 D_global_asm_807FC7F8[];

void func_global_asm_806A9124(void) {
    s32 temp_t8;
    PlayerAdditionalActorData *new_var;
    s32 i;

    new_var = gPlayerPointer->PaaD;
    temp_t8 = (global_properties_bitfield = global_properties_bitfield | 0x40);
    if (!(new_var->unk1F0 & 0x20000000)) {
        global_properties_bitfield |= 0x10030;
    }
    free(D_global_asm_807FC7F0.unk0);
    D_global_asm_807FC7F0.unk0 = 0;
    D_global_asm_807FC7F0.unk4 = 0;
    D_global_asm_807FC7F8[0] = 0;
    D_global_asm_807FC7F8[1] = 0;
    for (i = 0; i < 27; i++) {
        func_global_asm_8061134C(D_global_asm_807FC7E0[i]);
    }

    func_global_asm_8061134C(D_global_asm_807FC7E0);
    for (i = 0; i < 9; i++) {
        func_global_asm_8061134C(D_global_asm_807FC7E8[i]);
    }

    func_global_asm_8061134C(D_global_asm_807FC7E8);
}

Gfx *func_global_asm_806A921C(Gfx *dl) {
    gSPDisplayList(dl++, &D_1000118);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPMatrix(dl++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    return dl;
}

// Displaylist stuff
typedef struct PauseAAD {
    f32 unk0;
    f32 unk4;
    s16 unk8[2];
    s16 unkC[2];
    s16 unk10;
    s8 unk12;
    u8 unk13;
    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    u8 unk18;
} PauseAAD;

// Declarations for func_global_asm_806A92B4 (C in NON_MATCHING), shared with 806AA304.
extern s8 D_global_asm_80750538;
extern s8 D_global_asm_807FC80C;
extern s16 D_global_asm_8075056C[];
extern s8 D_global_asm_807505CC;
extern s8 D_global_asm_807FC818[];
extern f32 D_global_asm_807FC840[];
extern f32 D_global_asm_807FC868[];
extern f32 D_global_asm_807FC890[];
typedef struct Struct807FC7F0 {
    f32 unk0;
    f32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s8 unk10;
    u8 unk11[7];
} Struct807FC7F0;
// The two text-entry lists, declared elsewhere in this file as TempStruct807FC7F0.
#define gPauseTextLists ((Struct807FC7F0 **)&D_global_asm_807FC7F0)
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_806A92B4)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_ACDC0/func_global_asm_806A92B4.s")
#else


Gfx* func_global_asm_806A92B4(Gfx *dl, Actor *arg1) {
    u8 sp160[0x40];
    PauseAAD* sp15C;
    s16 i;
    s16 j;
    PlayerProgress *player;
    s32 world;
    Gfx* local_dl;
    f32 temp_f0;
    s16 temp_f18;
    Gfx* dl_copy;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f8;
    f32 var_f0;
    f32 var_f14;
    f32 var_f2;
    s16 temp_s0;
    s16 temp_s4_2;
    s16 temp_t1;
    s16 var_s1;
    s32 var_s2_2;
    s16 var_s4;
    s32 gb_count;
    f32 temp_f8_2;
    s32 temp_t7;
    u8 temp_t8; // a8
    s32 temp_t8_2;
    s32 temp_t9_2;
    s32 var_v1;
    s8 health;
    Struct807FC7F0 *temp_v0_2;
    s32 gb_count_0;
    s32 x;
    s32 y;
    s32 offset;

    dl_copy = dl;
    sp15C = arg1->AAD_as_array[0];
    player = &D_global_asm_807FC950[0];
    world = getLevelIndex(D_global_asm_8076A0AB, 1U);
    local_dl = malloc(8000);
    func_global_asm_8061134C(local_dl);
    gSPDisplayList(dl_copy++, local_dl);
    dl = func_global_asm_806A921C(local_dl);
    for (j = 0; j < 2; j++) {
        if (gPauseTextLists[j]) {
            for (i = 0; i < D_global_asm_807FC7F8[j]; i++) {
                var_f0 = sp15C->unk0;
                temp_v0_2 = &gPauseTextLists[j][i];
                if (temp_v0_2->unk10 == 2) {
                    var_f0 += sp15C->unk4;
                }
                x = (temp_v0_2->unk8 * 4) + (s32)(var_f0 * temp_v0_2->unk0) + (s16)(temp_v0_2->unkC * 4);
                y = (temp_v0_2->unkA * 4) + (s32)(var_f0 * temp_v0_2->unk4) + (temp_v0_2->unkE * 4);
                y += (sp15C->unkC[j] * 4);
                dl = printStyledText(dl, 1, x, y, temp_v0_2->unk11, 1U);
            }
        }
    }
    switch (sp15C->unk12) {
    case 0:
        temp_t8 = (player->melons * 0x34) - 0x34;
        health = player->health;
        temp_s4_2 = 0x140;
        temp_s4_2 = 0xA0 - (s32) (temp_s4_2 * sp15C->unk0);
        for (i = 0; i < player->melons; i++) {
            temp_s0 = (i * 1024) + (object_timer * 200);
            temp_f24 = (func_global_asm_80612794(temp_s0) * 0.3f) + 3.0f;
            temp_f20 = (func_global_asm_80612794(temp_s0 + 0x800) * 0.3f) + 3.0f;
            temp_f22 = func_global_asm_80612794((temp_s0 >> 1) + 0x200) * 10.0f;
            temp_f8 = ((func_global_asm_80612794(temp_s0) * 0.5f) + 0.5f) * 30.0f;
            temp_f24 *= 0.75f;
            temp_f8 *= 0.75f;
            gDPPipeSync(dl++);
            gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0x50);
            temp_f8_2 = (((i * 0x69) + 0x280) + (temp_f22 * 0.75f)) - temp_t8;
            dl = displayImage(dl, 0x5DU, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0x30, 0x2A,
                temp_f8_2, temp_s4_2 + (s16)temp_f8,
                temp_f24, -(temp_f20 * 0.75f), 0, 0);
            gDPPipeSync(dl++);
            gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            if (health > 0) {
                var_v1 = MIN(health - 1, 3);
                dl = displayImage(dl, var_v1 + 0x5A, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0x30, 0x2A,
                    temp_f8_2, temp_s4_2 + temp_f8,
                    temp_f24, -(temp_f20 * 0.75f), 0, 0);
            }
            health = MAX(0, health - 4);
        }
        gDPPipeSync(dl++);
        var_s1 = 0x198;
        var_s4 = (1.0f - sp15C->unk0) * 255.0f;
        if (var_s4 < 0) {
            var_s4 = 0;
        }
        if (var_s4 >= 0x100) {
            var_s4 = 0xFF;
        }
        if (sp15C->unk17 != 3) {
            for (i = 0; i < 3; i++) {
                if (i == sp15C->unk17) {
                    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, var_s4);
                } else {
                    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, var_s4 >> 1);
                }
                if ((i == 2) && ((world == 7) || ((world == 8) && (func_global_asm_80712628()) && (D_global_asm_807505CC == 0)))) {
                    i++;
                }
                j = i;
                if ((i == 1) && (D_global_asm_807505CC != 0)) {
                    j = 4;
                }
                if ((j == 2) && (D_global_asm_807505CC != 0)) {
                    j = 5;
                }
                dl = printText(dl, 0x280, var_s1, 0.7f, D_global_asm_807FC7E0[j]);
                var_s1 += 0x44;
            }
        } else {
            gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, var_s4);
            dl = printText(dl, 0x280, 0x198, 0.7f, D_global_asm_807FC7E0[7]);
            _sprintf(sp160, "q %s", D_global_asm_807FC7E0[0x10]);
            dl = printText(dl, 0x280, 0x1E8, 1, sp160);
            _sprintf(sp160, "b %s", D_global_asm_807FC7E0[0x11]);
            dl = printText(dl, 0x280, 0x238, 1, sp160);
        }
        break;
    case 1:
        for (j = 0; j < 2; j++) {
            temp_t8_2 = sp15C->unkC[j] << 2;
            var_s2_2 = -sp15C->unk10;
            temp_f0 = 1.0f - sp15C->unk0;
            if ((temp_t8_2 < 0x3B6) && (temp_t8_2 >= -0x3B5)) {
                if (temp_f0 > 0.05f) {
                    temp_f20 = 180.0f * temp_f0;
                    temp_f0 *= 3;
                    i = 0;
                    while (i < 5) {
                        temp_s0 = (s32) (func_global_asm_80612794(var_s2_2) * temp_f20) + 0x280;
                        temp_f18 = func_global_asm_80612790(var_s2_2) * temp_f20;
                        offset = i + (j * 5);
                        D_global_asm_807FC840[offset] = (s16) (temp_s0 + 32) - (6 * temp_f0);
                        D_global_asm_807FC868[offset] = (s16) ((s32) (((32 * temp_f0) + 480) - temp_f18) + temp_t8_2) - (30 * temp_f0);
                        D_global_asm_807FC890[offset] = temp_f0 * 1.33;
                        if (D_global_asm_80750530[i++]) {
                            D_global_asm_807FC890[offset] *= 0.75;
                        }
                        var_s2_2 += 0x333;                       
                    }
                    gDPPipeSync(dl++);
                }
                dl = func_global_asm_806ABA6C(dl, sp15C, j);
            }
            temp_t1 = sp15C->unk8[j];
            if (temp_t1 != 8) {
                var_f0 = MAX(sp15C->unk0, sp15C->unk4);
                var_f14 = 780.0f;
                if (temp_t8_2 == 0) {
                    var_f14 += (var_f0 * 400.0);
                }
                gb_count_0 = *(s16*)(&player->character_progress[sp15C->unk14].golden_bananas[D_global_asm_80750560[temp_t1]]);
                dl = func_global_asm_806AA09C(0x2A8,
                    temp_t8_2 + var_f14,
                    gb_count_0,
                    5, dl, 0, 0.8f);
            }
        }
        D_global_asm_80750538++;
        if (D_global_asm_80750538 >= 0xE) {
            D_global_asm_80750538 = 0;
        }
        break;
    case 2:
        for (j = 0; j < 2; j++) {
            temp_t9_2 = sp15C->unkC[j] * 4;
            if ((temp_t9_2 < 0x3B6) && (temp_t9_2 >= -0x3B5)) {
                dl = func_global_asm_806ABA6C(dl, sp15C, j);
            }
            gb_count = 0;
            for (i = 0; i < 5; i++) {
                gb_count += player->character_progress[i].golden_bananas[D_global_asm_80750560[sp15C->unk8[j]]];
            }
            if (sp15C->unk8[j] != 8) {
                var_f0 = MAX(sp15C->unk0, sp15C->unk4);
                var_f14 = 780.0f;
                if (temp_t9_2 == 0) {
                    var_f14 += (var_f0 * 400.0);
                }
                dl = func_global_asm_806AA09C(0x2B0, temp_t9_2 + var_f14, gb_count, 0x19, dl, 0, 0.8f);
            }
        }
        break;
    case 3:
        dl = printText(dl, 0x280, 0x74, 0.5f, D_global_asm_807FC7E0[0x12 + D_global_asm_807FC818[D_global_asm_807FC80C]]);
        dl = printText(dl, 0x280, 0x3C, 0.65, D_global_asm_807FC7E0[6]);
        var_f14 = MAX(sp15C->unk4, sp15C->unk0);
        var_f2 = (1.0f - var_f14) * 0.65f;
        if (var_f2 < 0.01f) {
            var_f2 = 0.01f;
        }
        dl = func_global_asm_806AA09C(0x280, 0x33C, D_global_asm_807FC828[D_global_asm_807FC818[D_global_asm_807FC80C]], D_global_asm_8075056C[D_global_asm_807FC818[D_global_asm_807FC80C]], dl, 1, var_f2);
        break;
    }
    gSPEndDisplayList(dl++);
    return dl_copy;
}
#endif

Gfx *func_global_asm_806AA09C(s16 x, s16 y, s16 arg2, s16 arg3, Gfx *dl, s8 arg5, f32 scale) {
    Mtx *spEC;
    s32 var_s0;
    f32 spA8[4][4];
    f32 sp68[4][4];
    char sp60[8];
    char sp58[8];

    spEC = malloc(sizeof(Mtx));
    func_global_asm_8061134C(spEC);
    if (arg2 >= 0x64) {
        var_s0 = 0x7C;
    } else {
        if (arg2 >= 0xA) {
            var_s0 = 0x5C;
        } else {
            var_s0 = 0x3C;
        }
    }
    if (arg5 != 0) {
        x = x - (var_s0 * scale);
    }
    guScaleF(spA8, scale, scale, 1.0f);
    guTranslateF(sp68, x, y, 0.0f);
    guMtxCatF(spA8, sp68, spA8);
    guMtxF2L(spA8, spEC);
    gSPMatrix(dl++, spEC, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    _sprintf(sp60, "%d", arg2);
    _sprintf(sp58, "%d", arg3);
    dl = printStyledText(dl, 1, 0, -0x28, sp60, 0x80);
    dl = printStyledText(dl, 1, var_s0, 0x28, sp58, 0);
    gSPPopMatrix(dl++, G_MTX_MODELVIEW);
    gDPPipeSync(dl++);
    return displayImage(dl, 0x9F, 0, 2, 32, 32, x + ((var_s0 - 16) * scale), y + (45.0f * scale), scale * 3.125, scale * 3.125, 0, 0.0f);
}

// doable
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_806AA304)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_ACDC0/func_global_asm_806AA304.s")
#else
extern u16 D_global_asm_807FCC48;
extern SpriteData *D_global_asm_80750518[];
typedef struct Struct80755DA8 {
    u8 unk0;
    u8 pad1;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 unk7;
} Struct80755DA8;
extern Struct80755DA8 D_global_asm_80755DA8[];
extern s16 D_global_asm_807505A4[];
extern s16 D_global_asm_807505CA;
extern s8 D_global_asm_807505D0;
extern s8 D_global_asm_807FC83C;
extern SpriteData *D_global_asm_807505D8[];
extern s16 D_global_asm_807FC83A;
// From Donkey-Kong-64-Recompiled, minus its sprite-interpolation and alignment hooks.
extern s8 D_global_asm_807FC800;
extern f32 D_global_asm_807FC804;
extern s8 D_global_asm_807FC80D;
extern u16 D_global_asm_807FCC40;
extern u16 D_global_asm_807FCC44;
extern s8 D_global_asm_807FC80F;
void func_global_asm_806AB4EC(PauseAAD *arg0, SpriteData *arg1, s32 arg2, s32 arg3, f32 arg4, u8 arg5, s32 arg6);

void func_global_asm_806AA304(PauseAAD* arg0, u8 arg1) {
    s32 sp8C;
    f32 temp_f6;
    f32 var_f0;
    SpriteData* var_a1;
    s32 sp7C;
    s32 sp74;
    s8 var_v1; // sp6B
    s8 sp64[4];
    s32 sp58;
    CharacterProgress* temp_t0;
    s16 temp_a0;
    s16 temp_t7_2;
    s32 temp_a2;
    s32 temp_v0;
    s32 var_a2;
    s32 var_t0;
    s32 var_t1;
    CharacterProgress* temp_s0;
    s32 i;
    s32 var_v1_2;

    sp8C = (s32) current_character_index[0];
    temp_v0 = func_global_asm_806C8DE0(0);
    current_character_index[0] = arg0->unk14;
    D_global_asm_807FC7F8[arg0->unk15] = 0;
    temp_t7_2 = arg0->unk8[arg0->unk15];
    temp_s0 = &D_global_asm_807FC950->character_progress[temp_v0];
    temp_t0 = &D_global_asm_807FC950->character_progress[arg0->unk14];
    sp7C = D_global_asm_80750560[temp_t7_2];
    var_v1 = 0;
    if (arg1 == 0) {
        D_global_asm_807FC800 = arg0->unk14;
        D_global_asm_807FC80D = D_global_asm_807FC80C;
        arg0->unk10 = 0;
        arg0->unk4 = 0.0f;
        D_global_asm_807FC804 = 0.0f;
    }
    D_global_asm_807FC80F = 1;
    switch (arg0->unk12) {
        case 0:
            current_character_index[0] = sp8C;
            sp7C = getLevelIndex(D_global_asm_8076A0AB, 1U);
            if (sp7C >= 9) {
                sp7C = 7;
            }
            if ((sp7C != 7) && (isFlagSet(0x18B, 0U) != 0)) {
                func_global_asm_806AB808(arg0, 0x1E, 0x1E, 0xC, -0xA, temp_s0->coloured_bananas[sp7C], 1, 0);
                func_global_asm_806AB4EC(arg0, 0, 0x1E, 0x1E, 0.75f, 2, 1);
            }
            if (isFlagSet(0x184, 0U) != 0) {
                func_global_asm_806AB808(arg0, 0x1E, 0x5A, 0xC, -0xA, D_global_asm_807FCC44, 1, 1);
                func_global_asm_806AB4EC(arg0, (SpriteData* )4, 0x1E, 0x5A, 0.75f, 2, 1);
            }
            if (temp_s0->weapon != 0) {
                func_global_asm_806AB808(arg0, 0x1E, 0x7D, 0xC, -0xA, D_global_asm_807FCC40, 1, 1);
                func_global_asm_806AB4EC(arg0, (SpriteData* )2, 0x1E, 0x7D, 0.65f, 2, 1);
            }
            if (func_global_asm_806F6E58((s16) current_character_index[0]) != 0) {
                temp_f6 = func_global_asm_806FA7A4(5);
                func_global_asm_806AB808(arg0, 0x1E, 0xA0, 0xC, -0xA, func_global_asm_80612E40(D_global_asm_807FC950[0].crystals / temp_f6), 1, 1);
                func_global_asm_806AB4EC(arg0, (SpriteData* )5, 0x1E, 0xA0, 0.65f, 2, 1);
            }
            if (isFlagSet(0x18C, 0U)) {
                func_global_asm_806AB808(arg0, 0x122, 0x5A, -0xF, -0xA, temp_s0->coins, 1, 0x80);
                func_global_asm_806AB4EC(arg0, (SpriteData* )1, 0x122, 0x5A, 0.75f, 2, 1);
            }
            if (temp_t0->instrument & 1) {
                func_global_asm_806AB808(arg0, 0x122, 0x7D, -0xC, -0xA, temp_t0->instrument_ammo, 2, 0x81);
                func_global_asm_806AB4EC(arg0, (SpriteData* )7, 0x122, 0x7D, 0.75f, 2, 7);
            }
            if (isFlagSet(0x179, 0U)) {
                func_global_asm_806AB808(arg0, 0x122, 0xA0, -0xC, -0xA, D_global_asm_807FCC48, 1, 0x81);
                func_global_asm_806AB4EC(arg0, (SpriteData* )6, 0x122, 0xA0, 0.65f, 2, 1);
            }
            if (D_global_asm_807FC828[0] > 0) {
                func_global_asm_806AB808(arg0, 0x91, 0xBE, 0xF, -0xA, D_global_asm_807FC828[0], 1, 0);
                func_global_asm_806AB4EC(arg0, (SpriteData* )9, 0x91, 0xBE, 1.0f, 2, 1);
            }
            current_character_index[0] = arg0->unk14;
            break;
        case 1:
            if (sp7C != 7) {
                i = sp7C;
                if (sp7C != 8) {
                    func_global_asm_806AB808(arg0, 0x1E, 0x2A, 0xC, -0xA, temp_t0->coloured_bananas[sp7C] + temp_t0->coloured_bananas_fed_to_tns[sp7C], 2, 0);
                    func_global_asm_806AB4EC(arg0, 0, 0x1E, 0x2A, 0.75f, 2, 2);
                } else {
                    i = 7;
                }
                if (D_global_asm_807FC82E > 0) {
                    if (sp7C != 8) {
                        D_global_asm_807FC80F = (D_global_asm_807FC950[0].character_progress[current_character_index[0]].coloured_bananas[sp7C] + D_global_asm_807FC950[0].character_progress[current_character_index[0]].coloured_bananas_fed_to_tns[sp7C]) >= 0x4B;
                    } else {
                        D_global_asm_807FC80F = func_global_asm_80731A04(0x225, i, i, (s32) current_character_index[0]);
                    }
                    func_global_asm_806AB4EC(arg0, (SpriteData* )0xA, 0x113, 0x7D, 0.75f, 2, 2);
                    if (func_global_asm_80731A04(0x225, i, i, (s32) current_character_index[0]) != 0) {
                        func_global_asm_806AB4EC(arg0, &D_global_asm_80721518, 0x113, 0x7D, 0.35f, 2, 0xD);
                    }
                }
            }
            if (arg1 == 0) {
                for (i = 0; i < 5; i++) {
                    if (D_global_asm_80750530[i] != 0) {
                        var_a1 = D_global_asm_80750518[i];
                    } else {
                        var_a1 = &D_global_asm_807211D0;
                    }
                    func_global_asm_806AB4EC(arg0, var_a1, i, i, 0.75f, 2, 0xA);
                    temp_a2 = i + 5;
                    func_global_asm_806AB4EC(arg0, var_a1, temp_a2, temp_a2, 0.75f, 2, 0xA);
                }
            }
            if (sp7C != 8) {
                func_global_asm_806AB4EC(arg0, (SpriteData* )9, 0x91, 0xCB, 1.0f, 2, 2);
                var_t0 = FALSE;
                for (i = 0; i < 5; i++) {
                    if (func_global_asm_80731A04(0x1D5, 0, 7, i)) {
                        var_t0 = TRUE;
                    }
                }
                for (i = 0; i < 5; i++); // Used for getting the above loop to match
                if (var_t0) {
                    D_global_asm_807FC80F = isFlagSet(func_global_asm_807319D8(0x1D5, sp7C, (s32) current_character_index[0]), 0U);
                    func_global_asm_806AB4EC(arg0, (SpriteData* )0xC, 0x26, 0x7D, 0.75f, 2, 2);
                    if (isFlagSet(func_global_asm_807319D8(0x1FD, sp7C, (s32) current_character_index[0]), 0U) != 0) {
                        func_global_asm_806AB4EC(arg0, &D_global_asm_80721518, 0x26, 0x7D, 0.35f, 2, 0xD);
                    }
                }
            }
            if (arg1 == 0) {
                arg0->unk10 = D_global_asm_807505A4[arg0->unk14];
                func_global_asm_806AB4EC(arg0, &D_global_asm_80720C34, 0xA0, 0x78, 0.75f, 2, 0);
                if (D_global_asm_807505D0 > 0) {
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80720D80, 0xA0, 0x19, 0.5f, 2, 0xB);
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80720D5C, 0xA0, 0x19, 0.5f, 2, 0xC);
                }
            }
            break;
        case 2:
            var_t0 = 0;
            var_v1_2 = 0;
            for (i = 0; i < 5; i++) {
                var_t0 += D_global_asm_807FC950[0].character_progress[i].coloured_bananas[sp7C];
                var_t0 += D_global_asm_807FC950[0].character_progress[i].coloured_bananas_fed_to_tns[sp7C];
                var_v1_2 += D_global_asm_807FC950[0].character_progress[i].golden_bananas[sp7C];
            }
            var_v1 = 0;
            for (i = 0; i < 4; i++) {
                sp64[i] = 0;
            }
            for (i = 0; D_global_asm_80755DA8[i].unk0 != 0xFF; i++) {
                if (sp7C == getLevelIndex(D_global_asm_80755DA8[i].unk0, 1U)) {
                    temp_a0 = D_global_asm_80755DA8[i].unk4;
                    if ((temp_a0 >= 0x24D) && (temp_a0 < 0x261) && (var_v1 < 4)) {
                        sp64[var_v1++] = isFlagSet(temp_a0, 0U);
                    }
                }
            }
            if (sp7C != 7) {
                sp58 = sp7C;
                i = 0;
                if (sp7C != 8) {
                    func_global_asm_806AB808(arg0, 0x24, 0x2A, 0xC, -0xA, var_t0, 1, 0);
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721474, 0x24, 0x2A, 0.75f, 2, 1);
                } else {
                    sp58 = 7;
                }
                for (i = 0; i < 5; i++) {
                    if (sp7C != 8) {
                        D_global_asm_807FC80F = (D_global_asm_807FC950[0].character_progress[i].coloured_bananas_fed_to_tns[sp7C] + D_global_asm_807FC950[0].character_progress[i].coloured_bananas[sp7C]) >= 0x4B;
                    } else {
                        D_global_asm_807FC80F = func_global_asm_80731A04(0x225, sp58, sp58, i);
                    }
                    func_global_asm_806AB4EC(arg0, (SpriteData* )0xA, (s32) D_global_asm_807505A4[i], 0, 0.75f, 2, 3);
                    if (func_global_asm_80731A04(0x225, sp58, sp58, i) != 0) {
                        func_global_asm_806AB4EC(arg0, &D_global_asm_80721518, (s32) D_global_asm_807505A4[i], 0, 0.35f, 2, 0xE);
                    }
                }
                if (D_global_asm_807FC82A > 0) {
                    D_global_asm_807FC80F = isFlagSet(D_global_asm_807505B8[sp7C], 0U);
                    func_global_asm_806AB4EC(arg0, &D_global_asm_807210EC, 0xA0, 0x78, 1.0f, 2, 4);
                }
                if (isFlagSet(0x179, 0U) != 0) {
                    D_global_asm_807FC80F = sp64[0];
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721094, 0x3C, 0x78, 1.0f, 2, 6);
                    D_global_asm_807FC80F = sp64[1];
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721094, 0x104, 0x78, 1.0f, 2, 6);
                }
            } else {
                if (D_global_asm_807FC82A > 0) {
                    D_global_asm_807FC80F = isFlagSet(D_global_asm_807505B8[sp7C], 0U);
                    func_global_asm_806AB4EC(arg0, &D_global_asm_807210EC, 0xA0, 0x55, 1.0f, 2, 4);
                    D_global_asm_807FC80F = isFlagSet(D_global_asm_807505CA, 0U);
                    func_global_asm_806AB4EC(arg0, &D_global_asm_807210EC, 0xA0, 0x91, 1.0f, 2, 4);
                }
                if (isFlagSet(0x179, 0U)) {
                    D_global_asm_807FC80F = sp64[0];
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721094, 0x3C, 0x5A, 1.0f, 2, 6);
                    D_global_asm_807FC80F = sp64[1];
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721094, 0x46, 0x96, 1.0f, 2, 6);
                    D_global_asm_807FC80F = sp64[2];
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721094, 0x104, 0x5A, 1.0f, 2, 6);
                    D_global_asm_807FC80F = sp64[3];
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721094, 0xFA, 0x96, 1.0f, 2, 6);
                }
            }
            if (sp7C != 8) {
                func_global_asm_806AB4EC(arg0, (SpriteData* )9, 0x91, 0xCB, 1.0f, 2, 2);
            }
            if ((arg1 == 0) && (D_global_asm_807505D0 > 0)) {
                func_global_asm_806AB4EC(arg0, &D_global_asm_80720D80, 0xA0, 0x19, 0.5f, 2, 0xB);
                func_global_asm_806AB4EC(arg0, &D_global_asm_80720D5C, 0xA0, 0x19, 0.5f, 2, 0xC);
            }
            break;
        case 3:
            D_global_asm_807FC83C = 0;
            for (i = 0; i < 8; i++) {
                if (D_global_asm_807FC828[i] > 0) {
                    D_global_asm_807FC83C++;
                }
            }
            D_global_asm_807FC83A = (s16) (0x1000 / (s8) D_global_asm_807FC83C);
            var_a2 = 0;
            var_t1 = 0;
            for (i = 0; i < 8; i++) {
                if (D_global_asm_807FC828[i] > 0) {
                    if (i != 5) {
                        var_f0 = 0.75f;
                        var_t0 = 5;
                    } else {
                        var_f0 = 1.0f;
                        var_t0 = 8;
                    }
                    func_global_asm_806AB4EC(arg0, D_global_asm_807505D8[i], var_a2, 0, var_f0, 2, var_t0);
                    D_global_asm_807FC818[var_t1] = i;
                    var_t1 += 1;
                    var_a2 += D_global_asm_807FC83A;
                }
            }
            arg0->unk10 = (s16) (D_global_asm_807FC83A * D_global_asm_807FC80C);
            func_global_asm_806AB4EC(arg0, &D_global_asm_80720C34, 0xA0, 0x78, 0.75f, 2, 0);
            break;
    }
    if ((arg1 == 0) && (D_global_asm_807FC828[0] > 0)) {
        func_global_asm_806AB4EC(arg0, &D_global_asm_80720D38, 0x2D, 0xC8, 1.0f, 2, 1);
        func_global_asm_806AB4EC(arg0, &D_global_asm_8072104C, 0x113, 0xC8, 1.0f, 2, 1);
    }
    current_character_index[0] = sp8C;
}
#endif

/*
? func_global_asm_806AB4EC(void *, ? *, s32, s32, f32, s32, s32);
? func_global_asm_806AB808(void *, ?, ?, ?, s32, s32, s32, s32);
extern ? D_global_asm_80720C34;
extern ? D_global_asm_80720D38;
extern ? D_global_asm_80720D5C;
extern ? D_global_asm_80720D80;
extern ? D_global_asm_8072104C;
extern ? D_global_asm_80721094;
extern ? D_global_asm_807210EC;
extern ? D_global_asm_807211D0;
extern ? D_global_asm_80721474;
extern ? D_global_asm_80721518;
extern ? D_global_asm_80750518;
extern s16 D_global_asm_80750530;
extern ? D_global_asm_80750560;
extern s16 D_global_asm_807505A4[];
extern ? D_global_asm_807505B8;
extern s16 D_global_asm_807505CA;
extern s8 D_global_asm_807505D0;
extern ? D_global_asm_807505D8;
extern u8 D_global_asm_80755DA8; // This is part of an array of structs, see code_135D30 (flags)
extern ? D_global_asm_807FC7F8;
extern s8 D_global_asm_807FC800;
extern f32 D_global_asm_807FC804;
extern s8 D_global_asm_807FC80C;
extern s8 D_global_asm_807FC80D;
extern u8 D_global_asm_807FC80F;
extern ? D_global_asm_807FC818;
extern s16 D_global_asm_807FC82A;
extern s16 D_global_asm_807FC82E;
extern ? D_global_asm_807FC838;
extern s16 D_global_asm_807FC83A;
extern s8 D_global_asm_807FC83C;
extern u16 D_global_asm_807FCC40;
extern u16 D_global_asm_807FCC44;
extern u16 D_global_asm_807FCC46;
extern u16 D_global_asm_807FCC48;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s8 unk14;
    s8 unk15;
} Struct806AA304_arg0;

// TODO: Good target, progress made but does not yet compile
void func_global_asm_806AA304(Struct806AA304_arg0 *arg0, s32 arg1) {
    s32 sp8C;
    CharacterProgress *sp84;
    s32 sp7C;
    s32 sp74;
    s8 sp6B;
    ? sp68;
    s8 sp64;
    void *sp5C;
    s32 sp58;
    s32 sp50;
    s32 sp4C;
    s16 *sp3C;
    s16 *sp38;
    s8 *sp34;
    void *var_a1;
    CharacterProgress *temp_t0;
    f32 temp_f6;
    f32 var_f0;
    f32 var_f16;
    s16 *var_v0;
    s16 *var_v1_2;
    s16 *var_v1_3;
    s16 temp_a0;
    s16 temp_t7_2;
    s16 temp_t9_2;
    s32 temp_a2;
    s32 temp_t5;
    s32 temp_t7;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 var_a2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_4;
    s32 var_t0;
    s32 var_t0_2;
    s32 var_t0_3;
    s32 var_t1;
    s8 *temp_v0_6;
    s8 *var_v0_3;
    s8 temp_v1;
    s8 var_s0_7;
    s8 var_v1;
    u16 *temp_s0;
    u16 *var_v0_2;
    u16 temp_t6;
    u16 temp_t9;
    u8 *var_s0_5;
    u8 var_a0;
    u8 var_s0_3;
    u8 var_s0_6;
    void *temp_t4;
    void *temp_v0_4;
    void *temp_v0_5;

    sp8C = current_character_index[0];
    temp_v0 = func_global_asm_806C8DE0(0);
    temp_t7 = temp_v0 * 4;
    current_character_index[0] = arg0->unk14;
    temp_v1 = arg0->unk15;
    temp_s0 = &D_global_asm_807FC950->character_progress_as_shorts[0][((temp_t7 - temp_v0) * 0x10) - temp_v0];
    temp_t7_2 = (arg0 + (temp_v1 * 2))->unk8;
    temp_t0 = &D_global_asm_807FC950->character_progress[arg0->unk14];
    sp7C = temp_t7_2;
    *(&D_global_asm_807FC7F8 + temp_v1) = 0;
    sp7C = D_global_asm_80750560[temp_t7_2];
    if (arg1 == 0) {
        D_global_asm_807FC800 = arg0->unk14;
        D_global_asm_807FC80D = D_global_asm_807FC80C;
        arg0->unk10 = 0;
        arg0->unk4 = 0.0f;
        D_global_asm_807FC804 = 0.0f;
    }
    D_global_asm_807FC80F = 1;
    switch (arg0->unk12) {
        case 0:
            sp84 = temp_t0;
            current_character_index[0] = sp8C;
            temp_v0_3 = getLevelIndex(current_map, 1);
            sp7C = temp_v0_3;
            if (temp_v0_3 >= 9) {
                sp7C = 7;
            }
            if ((sp7C != 7) && isFlagSet(PERMFLAG_PROGRESS_FIRST_AMMO_OR_CB_OR_BUNCH_COLLECTED, FLAG_TYPE_PERMANENT)) {
                func_global_asm_806AB808(arg0, 0x1E, 0x1E, 0xC, -0xA, temp_s0[sp7C].unkA, 1, 0);
                func_global_asm_806AB4EC(arg0, NULL, 0x1E, 0x1E, 0.75f, 2, 1);
            }
            if (isFlagSet(PERMFLAG_ITEM_MOVE_ORANGETHROWING, FLAG_TYPE_PERMANENT)) {
                func_global_asm_806AB808(arg0, 0x1E, 0x5A, 0xC, -0xA, D_global_asm_807FCC44, 1, 1);
                func_global_asm_806AB4EC(arg0, 4, 0x1E, 0x5A, 0.75f, 2, 1);
            }
            if (temp_s0->unk2 != 0) {
                func_global_asm_806AB808(arg0, 0x1E, 0x7D, 0xC, -0xA, D_global_asm_807FCC40, 1, 1);
                func_global_asm_806AB4EC(arg0, 2, 0x1E, 0x7D, 0.6499999762f, 2, 1);
            }
            if (func_global_asm_806F6E58(current_character_index[0]) != 0) {
                temp_f6 = func_global_asm_806FA7A4(5);
                var_f16 = D_global_asm_807FCC46;
                func_global_asm_806AB808(arg0, 0x1E, 0xA0, 0xC, -0xA, func_global_asm_80612E40(var_f16 / temp_f6), 1, 1);
                func_global_asm_806AB4EC(arg0, 5, 0x1E, 0xA0, 0.6499999762f, 2, 1);
            }
            if (isFlagSet(PERMFLAG_PROGRESS_FIRST_COIN_COLLECTED, FLAG_TYPE_PERMANENT)) {
                func_global_asm_806AB808(arg0, 0x122, 0x5A, -0xF, -0xA, temp_s0->unk6, 1, 0x80);
                func_global_asm_806AB4EC(arg0, 1, 0x122, 0x5A, 0.75f, 2, 1);
            }
            if (sp84->instrument & 1) {
                func_global_asm_806AB808(arg0, 0x122, 0x7D, -0xC, -0xA, sp84->instrument_ammo, 2, 0x81);
                func_global_asm_806AB4EC(arg0, 7, 0x122, 0x7D, 0.75f, 2, 7);
            }
            if (isFlagSet(PERMFLAG_ITEM_MOVE_SHOCKWAVE_CAMERA, FLAG_TYPE_PERMANENT)) {
                func_global_asm_806AB808(arg0, 0x122, 0xA0, -0xC, -0xA, D_global_asm_807FCC48, 1, 0x81);
                func_global_asm_806AB4EC(arg0, 6, 0x122, 0xA0, 0.6499999762f, 2, 1);
            }
            if (D_global_asm_807FC828 > 0) {
                func_global_asm_806AB808(arg0, 0x91, 0xBE, 0xF, -0xA, D_global_asm_807FC828, 1, 0);
                func_global_asm_806AB4EC(arg0, 9, 0x91, 0xBE, 1.0f, 2, 1);
            }
            current_character_index[0] = arg0->unk14;
            break;
        case 1:
            if (sp7C != 7) {
                var_s0 = sp7C;
                if (sp7C != 8) {
                    func_global_asm_806AB808(arg0, 0x1E, 0x2A, 0xC, -0xA, temp_t0->coloured_bananas_fed_to_tns[sp7C] + temp_t0->coloured_bananas[sp7C], 2, 0);
                    func_global_asm_806AB4EC(arg0, NULL, 0x1E, 0x2A, 0.75f, 2, 2);
                } else {
                    var_s0 = 7;
                }
                if (D_global_asm_807FC82E > 0) {
                    if (sp7C != 8) {
                        temp_v0_4 = D_global_asm_807FC950->character_progress_as_shorts[current_character_index[0]][sp7C];
                        D_global_asm_807FC80F = ((temp_v0_4->unk26 + temp_v0_4->unkA) < 75) ^ 1;
                    } else {
                        D_global_asm_807FC80F = func_global_asm_80731A04(0x225, var_s0, var_s0, current_character_index[0]);
                    }
                    func_global_asm_806AB4EC(arg0, 0xA, 0x113, 0x7D, 0.75f, 2, 2);
                    if (func_global_asm_80731A04(0x225, var_s0, var_s0, current_character_index[0]) != 0) {
                        func_global_asm_806AB4EC(arg0, &D_global_asm_80721518, 0x113, 0x7D, 0.349999994f, 2, 0xD);
                    }
                }
            }
            var_v0 = &D_global_asm_80750530;
            var_s0_2 = 0;
            if (arg1 == 0) {
                do {
                    if (*var_v0 != 0) {
                        var_a1 = D_global_asm_80750518[var_s0_2];
                    } else {
                        var_a1 = &D_global_asm_807211D0;
                    }
                    sp3C = var_v0;
                    sp5C = var_a1;
                    func_global_asm_806AB4EC(arg0, var_a1, var_s0_2, var_s0_2, 0.75f, 2, 0xA);
                    temp_a2 = var_s0_2 + 5;
                    func_global_asm_806AB4EC(arg0, var_a1, temp_a2, temp_a2, 0.75f, 2, 0xA);
                    var_s0_2 += 1;
                    var_v0 += 1;
                } while (var_s0_2 != 5);
            }
            if (sp7C != 8) {
                func_global_asm_806AB4EC(arg0, 9, 0x91, 0xCB, 1.0f, 2, 2);
                var_t0 = 0;
                var_s0_3 = 0;
                do {
                    sp74 = var_t0;
                    if (func_global_asm_80731A04(PERMFLAG_ITEM_BLUEPRINT_JAPES_DK, 0, 7, var_s0_3) != 0) {
                        var_t0 = 1;
                    }
                    var_s0_3 += 1;
                } while (var_s0_3 < 5);
                if (var_t0 != 0) {
                    D_global_asm_807FC80F = isFlagSet(func_global_asm_807319D8(PERMFLAG_ITEM_BLUEPRINT_JAPES_DK, sp7C, current_character_index[0]), 0);
                    func_global_asm_806AB4EC(arg0, 0xC, 0x26, 0x7D, 0.75f, 2, 2);
                    if (isFlagSet(func_global_asm_807319D8(0x1FD, sp7C, current_character_index[0]), 0) != 0) {
                        func_global_asm_806AB4EC(arg0, &D_global_asm_80721518, 0x26, 0x7D, 0.349999994f, 2, 0xD);
                    }
                }
            }
            if (arg1 == 0) {
                arg0->unk10 = D_global_asm_807505A4[arg0->unk14];
                func_global_asm_806AB4EC(arg0, &D_global_asm_80720C34, 0xA0, 0x78, 0.75f, 2, 0);
                if (D_global_asm_807505D0 > 0) {
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80720D80, 0xA0, 0x19, 0.5f, 2, 0xB);
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80720D5C, 0xA0, 0x19, 0.5f, 2, 0xC);
                }
            }
            break;
        case 2:
            var_t0_2 = 0;
            sp3C = sp7C * 2;
            var_v0_2 = &D_global_asm_807FC950->character_progress_as_shorts[0][sp7C];
            var_s0_4 = 0;
            do {
                temp_t6 = var_v0_2->unk26;
                temp_t9 = var_v0_2->unk42;
                var_s0_4 += 1;
                temp_t5 = var_t0_2 + var_v0_2->unkA;
                var_v0_2 += 0x5E;
                var_t0_2 = temp_t5 + temp_t6;
            } while (var_s0_4 < 5);
            var_v1 = 0;
            var_v0_3 = &sp64;
            do {
                var_v0_3 += 1;
                var_v0_3->unk-1 = 0;
            } while (var_v0_3 < &sp68);
            var_s0_5 = &D_global_asm_80755DA8;
            if (D_global_asm_80755DA8 != 0xFF) {
                var_a0 = D_global_asm_80755DA8;
                do {
                    sp6B = var_v1;
                    sp74 = var_t0_2;
                    if (sp7C == getLevelIndex(var_a0, 1)) {
                        temp_a0 = var_s0_5->unk4;
                        if ((temp_a0 >= 0x24D) && (temp_a0 < 0x261) && (var_v1 < 4)) {
                            sp6B = var_v1;
                            sp74 = var_t0_2;
                            temp_t4 = sp + var_v1;
                            var_v1 += 1;
                            temp_t4->unk64 = isFlagSet(temp_a0, FLAG_TYPE_PERMANENT);
                        }
                    }
                    var_a0 = var_s0_5->unk8;
                    var_s0_5 += 8;
                } while (var_a0 != 0xFF);
            }
            if (sp7C != 7) {
                sp58 = sp7C;
                var_s0_6 = 0;
                if (sp3C != 0x10) {
                    func_global_asm_806AB808(arg0, 0x24, 0x2A, 0xC, -0xA, var_t0_2, 1, 0);
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721474, 0x24, 0x2A, 0.75f, 2, 1);
                } else {
                    sp58 = 7;
                }
                sp38 = &D_global_asm_807505A4;
                do {
                    if (sp3C != 0x10) {
                        temp_v0_5 = (var_s0_6 * 0x5E) + sp3C + D_global_asm_807FC950;
                        D_global_asm_807FC80F = ((temp_v0_5->unk26 + temp_v0_5->unkA) < 0x4B) ^ 1;
                    } else {
                        D_global_asm_807FC80F = func_global_asm_80731A04(0x225, sp58, sp58, var_s0_6);
                    }
                    func_global_asm_806AB4EC(arg0, 0xA, *sp38, 0, 0.75f, 2, 3);
                    if (func_global_asm_80731A04(0x225, sp58, sp58, var_s0_6) != 0) {
                        func_global_asm_806AB4EC(arg0, &D_global_asm_80721518, *sp38, 0, 0.349999994f, 2, 0xE);
                    }
                    var_s0_6 += 1;
                    sp38 += 2;
                } while (var_s0_6 != 5);
                if (D_global_asm_807FC82A > 0) {
                    D_global_asm_807FC80F = isFlagSet(*(&D_global_asm_807505B8 + sp3C), 0);
                    func_global_asm_806AB4EC(arg0, &D_global_asm_807210EC, 0xA0, 0x78, 1.0f, 2, 4);
                }
                if (isFlagSet(PERMFLAG_ITEM_MOVE_SHOCKWAVE_CAMERA, FLAG_TYPE_PERMANENT) != 0) {
                    D_global_asm_807FC80F = sp64;
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721094, 0x3C, 0x78, 1.0f, 2, 6);
                    D_global_asm_807FC80F = sp65;
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721094, 0x104, 0x78, 1.0f, 2, 6);
                }
            } else {
                if (D_global_asm_807FC828[1] > 0) {
                    D_global_asm_807FC80F = isFlagSet(*(&D_global_asm_807505B8 + sp3C), FLAG_TYPE_PERMANENT);
                    func_global_asm_806AB4EC(arg0, &D_global_asm_807210EC, 0xA0, 0x55, 1.0f, 2, 4);
                    D_global_asm_807FC80F = isFlagSet(D_global_asm_807505CA, 0);
                    func_global_asm_806AB4EC(arg0, &D_global_asm_807210EC, 0xA0, 0x91, 1.0f, 2, 4);
                }
                if (isFlagSet(PERMFLAG_ITEM_MOVE_SHOCKWAVE_CAMERA, FLAG_TYPE_PERMANENT) != 0) {
                    D_global_asm_807FC80F = sp64;
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721094, 0x3C, 0x5A, 1.0f, 2, 6);
                    D_global_asm_807FC80F = sp65;
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721094, 0x46, 0x96, 1.0f, 2, 6);
                    D_global_asm_807FC80F = sp66;
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721094, 0x104, 0x5A, 1.0f, 2, 6);
                    D_global_asm_807FC80F = sp67;
                    func_global_asm_806AB4EC(arg0, &D_global_asm_80721094, 0xFA, 0x96, 1.0f, 2, 6);
                }
            }
            if (sp3C != 0x10) {
                func_global_asm_806AB4EC(arg0, 9, 0x91, 0xCB, 1.0f, 2, 2);
            }
            if ((arg1 == 0) && (D_global_asm_807505D0 > 0)) {
                func_global_asm_806AB4EC(arg0, &D_global_asm_80720D80, 0xA0, 0x19, 0.5f, 2, 0xB);
                func_global_asm_806AB4EC(arg0, &D_global_asm_80720D5C, 0xA0, 0x19, 0.5f, 2, 0xC);
            }
            break;
        case 3:
            D_global_asm_807FC83C = 0;
            var_v1_2 = &D_global_asm_807FC828;
            do {
                temp_t9_2 = *var_v1_2;
                var_v1_2 += 2;
                if (temp_t9_2 > 0) {
                    D_global_asm_807FC83C += 1;
                }
            } while (var_v1_2 < &D_global_asm_807FC838);
            D_global_asm_807FC83A = 0x1000 / D_global_asm_807FC83C;
            var_a2 = 0;
            var_t1 = 0;
            var_v1_3 = D_global_asm_807FC828;
            var_s0_7 = 0;
            do {
                if (*var_v1_3 > 0) {
                    temp_v0_6 = var_t1 + &D_global_asm_807FC818;
                    if (var_s0_7 != 5) {
                        var_f0 = 0.75f;
                        var_t0_3 = 5;
                    } else {
                        var_f0 = 1.0f;
                        var_t0_3 = 8;
                    }
                    sp34 = temp_v0_6;
                    sp3C = var_v1_3;
                    sp50 = var_a2;
                    sp4C = var_t1;
                    func_global_asm_806AB4EC(arg0, D_global_asm_807505D8[var_s0_7], var_a2, 0, var_f0, 2, var_t0_3);
                    *temp_v0_6 = var_s0_7;
                    var_t1 += 1;
                    var_a2 += D_global_asm_807FC83A;
                }
                var_s0_7 += 1;
                var_v1_3 += 2;
            } while (var_s0_7 != 8);
            arg0->unk10 = D_global_asm_807FC83A * D_global_asm_807FC80C;
            func_global_asm_806AB4EC(arg0, &D_global_asm_80720C34, 0xA0, 0x78, 0.75f, 2, 0);
            break;
    }
    if ((arg1 == 0) && (D_global_asm_807FC828 > 0)) {
        func_global_asm_806AB4EC(arg0, &D_global_asm_80720D38, 0x2D, 0xC8, 1.0f, 2, 1);
        func_global_asm_806AB4EC(arg0, &D_global_asm_8072104C, 0x113, 0xC8, 1.0f, 2, 1);
    }
    current_character_index[0] = sp8C;
}
*/

extern s8 D_global_asm_807FC80F;
extern void func_global_asm_806AC07C(Struct80717D84 *, u8 *);


typedef struct Struct80717D84_unk384_806AB4EC {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
} Struct80717D84_unk384_806AB4EC;

void func_global_asm_806AB4EC(PauseAAD *arg0, SpriteData *arg1, s32 arg2, s32 arg3, f32 arg4, u8 arg5, s32 arg6) {
    Struct80717D84* var_v0;
    Struct80717D84_unk384_806AB4EC* temp_v0;
    f32 temp_f14;
    f32 temp_f16;
    f32 temp_f0_3;
    s32 var_v0_2;
    void* temp_a0;

    func_global_asm_80714998(arg5);
    func_global_asm_8071495C();
    func_global_asm_807149FC(-1);
    func_global_asm_80714950(arg0);
    func_global_asm_8071498C(&func_global_asm_806AC07C);
    func_global_asm_80714A28(0x101U);
    if ((s32)arg1 < 0) {
        var_v0 = drawSpriteAtPosition(arg1, arg4, arg2, arg3, -10.0f);
    } else {
        temp_a0 = func_global_asm_806FACE8((u32) arg1);
        var_v0 = drawSpriteAtPosition(temp_a0, arg4, arg2, arg3, -10.0f);
    }
    var_v0_2 = 7;
    if (arg6 == 6) {
        var_v0_2 = 0xA;
    }
    temp_v0 = malloc(var_v0_2 * 4);
    var_v0->unk384 = temp_v0;
    if (arg6 == 9) {
        arg6 = 7;
        var_v0->unk360 = -var_v0->unk360;
    }
    temp_v0->unk0 = arg6;
    temp_v0->unk4 = arg0->unk15;
    temp_v0->unk8 = var_v0->unk340;
    temp_v0->unkC = var_v0->unk344;
    switch (arg6) {
    case 1:
    case 2:
    case 7:
    case 13:
        temp_f14 = 640.0f - temp_v0->unk8;;
        temp_f16 = 480.0f - temp_v0->unkC;
        temp_f0_3 = sqrtf((temp_f14 * temp_f14) + (temp_f16 * temp_f16));
        temp_v0->unk10 = (f32) (-(temp_f14 / temp_f0_3) * (1040.0f - temp_f0_3));
        temp_v0->unk14 = (f32) (-(temp_f16 / temp_f0_3) * (1040.0f - temp_f0_3));
        temp_v0->unk18 = (f32) var_v0->unk364;
        if (arg6 == 0xD) {
            temp_v0->unk0 = 2.0f;
            var_v0->unk36C = 0;
            var_v0->unk36B = 0;
            var_v0->unk36A = 0xFF;
        }
        break;
    case 6:
        temp_v0->unk10 = 0.0f;
        temp_v0->unk14 = 0.0f;
        temp_v0->unk18 = 0.0f;
        temp_v0->unk1C = 0.0f;
        temp_v0->unk20 = (f32) (func_global_asm_806119FC() * 4096.0f);
        if (arg2 < 0xA0) {
            var_v0->unk360 = -var_v0->unk360;
        }
        temp_v0->unk24 = 0.0f;
        break;
    case 10:
        temp_v0->unk8 = arg2;
        break;
    case 14:
        temp_v0->unk0 = 3.0f;
        var_v0->unk36C = 0;
        var_v0->unk36B = 0;
        var_v0->unk36A = 0xFF;
    default:
        temp_v0->unk10 = arg4;
        temp_v0->unk14 = 0.0f;
        break;
    }
    if (D_global_asm_807FC80F == 0) {
        var_v0->unk36A = 0x64;
        var_v0->unk36B = 0x64;
        var_v0->unk36C = 0x64;
    }
    D_global_asm_807FC80F = 1;
}

#if 1 // NMDRAFT func_global_asm_806AB808
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_ACDC0/func_global_asm_806AB808.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s8 D_global_asm_807FC810;

void func_global_asm_806AB808(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 sp50;
    s32 sp38;
    s8 sp37;
    s8 sp2C;
    f32 sp24;
    f32 sp20;
    f32 temp_f0_121;
    f32 temp_f14_107;
    f32 temp_f16_109;
    f32 temp_f2_130;
    s32 temp_a3_116;
    s32 var_a1_141;
    s8 *temp_v0_181;
    s8 *var_v1_142;
    s8 temp_a2_115;
    s8 temp_v1_108;
    u8 var_a0_165;
    void *temp_v0_134;
    void *var_v0_162;

    sp37 = 0;
    if (arg7 & 0x80) {
        sp37 = 1;
        arg7 &= ~0x80;
    }
    switch (arg7) {                                 /* irregular */
    case 1:
        _sprintf(&sp2C, "%02d", arg5);
        break;
    case 2:
        _sprintf(&sp2C, "%d", arg5);
        arg3 -= getCenterOfString(1, (u8 *) &sp2C) >> 1;
        break;
    default:
        _sprintf(&sp2C, "%d", arg5);
        break;
    }
    if (sp37 != 0) {
        arg3 -= getCenterOfString(1, (u8 *) &sp2C);
    }
    D_global_asm_807FC810 = getCenterOfString(1, (u8 *) &sp2C);
    temp_f14_107 = 640.0f - (f32) (arg1 * 4);
    temp_v1_108 = M2C_FIELD(arg0, s8 *, 0x15);
    temp_f16_109 = 480.0f - (f32) (arg2 * 4);
    temp_a2_115 = D_global_asm_807FC7F8[temp_v1_108];
    temp_a3_116 = *(&D_global_asm_807FC7F0 + (temp_v1_108 * 4));
    sp20 = temp_f16_109;
    sp24 = temp_f14_107;
    sp50 = (s32) temp_a2_115;
    sp38 = temp_a3_116;
    temp_f0_121 = sqrtf((temp_f14_107 * temp_f14_107) + (temp_f16_109 * temp_f16_109));
    temp_f2_130 = 1040.0f - temp_f0_121;
    temp_v0_134 = temp_a3_116 + (temp_a2_115 * 0x18);
    var_a1_141 = 0;
    var_v1_142 = &sp2C;
    M2C_FIELD(temp_v0_134, f32 *, 0) = (f32) (-(temp_f14_107 / temp_f0_121) * temp_f2_130);
    M2C_FIELD(temp_v0_134, f32 *, 4) = (f32) (-(temp_f16_109 / temp_f0_121) * temp_f2_130);
    M2C_FIELD(temp_v0_134, s16 *, 8) = arg1;
    M2C_FIELD(temp_v0_134, s16 *, 0xA) = arg2;
    M2C_FIELD(temp_v0_134, s16 *, 0xC) = arg3;
    M2C_FIELD(temp_v0_134, s16 *, 0xE) = arg4;
    M2C_FIELD(temp_v0_134, s8 *, 0x10) = (s8) arg6;
    var_v0_162 = temp_a3_116 + (temp_a2_115 * 0x18);
    if ((u8) sp2C != 0) {
        var_a0_165 = (u8) *var_v1_142;
        do {
            M2C_FIELD(var_v0_162, u8 *, 0x11) = var_a0_165;
            var_a0_165 = M2C_FIELD(var_v1_142, u8 *, 1);
            var_a1_141 += 1;
            var_v0_162 += 1;
            var_v1_142 += 1;
        } while (var_a0_165 != 0);
    }
    M2C_FIELD((temp_a3_116 + (temp_a2_115 * 0x18) + var_a1_141), s8 *, 0x11) = 0;
    temp_v0_181 = &D_global_asm_807FC7F8[M2C_FIELD(arg0, s8 *, 0x15)];
    *temp_v0_181 += 1;
}
#endif

/*
void func_global_asm_806AB808(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 sp50;
    s32 sp38;
    s8 sp37;
    u8 sp2C;
    f32 sp24;
    f32 sp20;
    f32 temp_f0;
    f32 temp_f14;
    f32 temp_f16;
    f32 temp_f2;
    s32 temp_a3;
    s32 var_a1;
    s8 *temp_v0_2;
    s8 temp_a2;
    s8 temp_v1;
    u8 *var_v1;
    u8 var_a0;
    void *temp_v0;
    void *var_v0;

    sp37 = 0;
    if (arg7 & 0x80) {
        sp37 = 1;
        arg7 &= ~0x80;
    }
    switch (arg7) {
        case 1:
            _sprintf(&sp2C, "%02d", arg5);
            break;
        case 2:
            _sprintf(&sp2C, "%d", arg5);
            arg3 -= getCenterOfString(1, &sp2C) >> 1;
            break;
        default:
            _sprintf(&sp2C, "%d", arg5);
            break;
    }
    if (sp37 != 0) {
        arg3 -= getCenterOfString(1, &sp2C);
    }
    D_global_asm_807FC810 = getCenterOfString(1, &sp2C);
    temp_f14 = 640.0f - (arg1 * 4);
    temp_v1 = arg0->unk15;
    temp_f16 = 480.0f - (arg2 * 4);
    temp_a2 = D_global_asm_807FC7F8[temp_v1];
    temp_a3 = D_global_asm_807FC7F0[temp_v1];
    sp20 = temp_f16;
    sp24 = temp_f14;
    sp50 = temp_a2;
    sp38 = temp_a3;
    temp_f0 = sqrtf((temp_f14 * temp_f14) + (temp_f16 * temp_f16));
    temp_f2 = 1040.0f - temp_f0;
    temp_v0 = temp_a3 + (temp_a2 * 0x18);
    var_a1 = 0;
    var_v1 = &sp2C;
    temp_v0->unk0 = -(temp_f14 / temp_f0) * temp_f2;
    temp_v0->unk4 = -(temp_f16 / temp_f0) * temp_f2;
    temp_v0->unk8 = arg1;
    temp_v0->unkA = arg2;
    temp_v0->unkC = arg3;
    temp_v0->unkE = arg4;
    temp_v0->unk10 = arg6;
    var_v0 = temp_a3 + (temp_a2 * 0x18);
    if (sp2C != 0) {
        var_a0 = *var_v1;
        do {
            var_v0->unk11 = var_a0;
            var_a0 = var_v1->unk1;
            var_a1 += 1;
            var_v0 += 1;
            var_v1 += 1;
        } while (var_a0 != 0);
    }
    (temp_a3 + (temp_a2 * 0x18) + var_a1)->unk11 = 0;
    temp_v0_2 = arg0->unk15 + &D_global_asm_807FC7F8;
    *temp_v0_2 += 1;
}
*/

// Displaylist stuff
#if 1 // NMDRAFT func_global_asm_806ABA6C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_ACDC0/func_global_asm_806ABA6C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern f32 D_global_asm_807FC808;

Gfx *func_global_asm_806ABA6C(void *arg0, void *arg1, s32 arg2) {
    s32 sp60;
    s32 sp5C;
    s32 sp2C;
    Gfx *temp_s0_70;
    s16 temp_t0_42;
    s32 temp_t2_31;
    s8 var_v1_33;
    void *temp_v0_15;

    temp_v0_15 = arg1 + (arg2 * 2);
    temp_t2_31 = D_global_asm_807FC7E8[D_global_asm_80750560[M2C_FIELD(temp_v0_15, s16 *, 8)]];
    if (M2C_FIELD(arg1, s8 *, 0x12) == 1) {
        var_v1_33 = M2C_FIELD(arg1, s8 *, 0x14);
    } else {
        var_v1_33 = 5;
    }
    M2C_FIELD(arg0, s32 *, 4) = -1;
    M2C_FIELD(arg0, s32 *, 0) = 0xFA000000;
    temp_t0_42 = (M2C_FIELD(temp_v0_15, s16 *, 0xC) * 4) + 0x40;
    sp2C = (s32) temp_t0_42;
    sp5C = temp_t2_31;
    sp60 = (s32) var_v1_33;
    temp_s0_70 = printText(printText(arg0 + 8, 0x280, temp_t0_42, 0.7f, (s8 *) temp_t2_31), 0x280, (s16) (temp_t0_42 + 0x38), 0.5f, M2C_FIELD(&D_global_asm_807FC7E0[var_v1_33], s8 **, 0x24));
    D_global_asm_807FC808 = (f32) ((f64) (f32) getCenterOfString(1, (u8 *) sp5C) * 1.4);
    return temp_s0_70;
}
#endif

Gfx *printText(Gfx *dl, s16 x, s16 y, f32 scale, char *string) {
    f32 sp70[4][4];
    f32 sp30[4][4];
    Mtx *mtx;

    mtx = malloc(sizeof(Mtx));
    func_global_asm_8061134C(mtx);
    guScaleF(sp70, scale, scale, 1.0f);
    guTranslateF(sp30, x, y, 0.0f);
    guMtxCatF(sp70, sp30, sp70);
    guMtxF2L(sp70, mtx);
    gSPMatrix(dl++, mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    dl = printStyledText(dl, 1, 0, 0, string, 0x80);
    gSPPopMatrix(dl++, G_MTX_MODELVIEW);
    return dl;
}

void func_global_asm_806AA304(PauseAAD*, u8);
extern s8 D_global_asm_8075052C;
extern s8 D_global_asm_807505D0;
   
s32 func_global_asm_806ABC94(PauseAAD* arg0, s32 arg1, s32 arg2) {
    s32 var_v1;
    s32 var_v0;

    if (arg1 == 0) {
        var_v1 = 0;
        if (arg2 & 8) {
            var_v1 = 1;
        } else if (arg2 & 4) {
            var_v1 = -1;
        }
        if (var_v1 != 0) {
            var_v0 = arg0->unk8[arg0->unk15] + var_v1;
            // FAKE
            if (var_v0) {}
            if (var_v0 < 0) {
                var_v0 = D_global_asm_807505D0;
            }
            if (D_global_asm_807505D0 < var_v0) {
                var_v0 = 0;
            }
            if (var_v0 != arg0->unk8[arg0->unk15]) {
                arg0->unk15 = 1 - arg0->unk15;
                arg0->unk8[arg0->unk15] = var_v0;
                arg0->unkC[arg0->unk15] = var_v1 * 250;
                func_global_asm_806AA304(arg0, 0);
                playSound(0x2C9, 0x7FFF, 63, 1, 0, 0);
            }
        }
    }
    if (arg1 != 0) {
        var_v1 = arg0->unkC[arg0->unk15];
        if (var_v1 > 0x14) {
            var_v1 = 0x14;
        }
        if (var_v1 < -0x14) {
            var_v1 = -0x14;
        }
        arg0->unkC[0] -= var_v1;
        arg0->unkC[1] -= var_v1;
        if (arg0->unkC[arg0->unk15] == 0) {
            arg0->unk8[1 - arg0->unk15] = arg0->unk8[arg0->unk15];
            D_global_asm_807FC7F8[1 - arg0->unk15] = 0;
            arg1 = 0;
            playSound(0x97, 0x4650, 63, 1, 0, 0);
            D_global_asm_8075052C = 3;
        }
    }
    return arg1;
}

extern s16 D_global_asm_807505B0[]; // TODO: Is this a real symbol?

void func_global_asm_806ABE3C(void) {
    CharacterProgress *var_a1;
    s32 var_s0;
    s32 i;
    s32 j;

    for (i = 0; i < 7; i++) {
        D_global_asm_807FC828[i] = 0;
    }
    var_s0 = 0;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 14; j++) {
            var_s0 += D_global_asm_807FC950[0].character_progress[i].golden_bananas[j];
        }
    }
    D_global_asm_807FC828[0] = var_s0;
    var_s0 = 0;
    for (i = 0; i < 8; i++) {
        if (isFlagSet(D_global_asm_80744710[i], FLAG_TYPE_PERMANENT) != 0) {
            var_s0++;
        }
    }
    D_global_asm_807FC82C = var_s0;
    D_global_asm_807FC832 = countSetFlags(PERMFLAG_ITEM_FAIRY_JAPES_POOL, 20, FLAG_TYPE_PERMANENT);
    D_global_asm_807FC82E = countSetFlags(PERMFLAG_ITEM_MEDAL_JAPES_DK, 40, FLAG_TYPE_PERMANENT);

    if (var_s0);

    var_s0 = 0;
    for (i = 0; i < 10; i++) {
        if ((D_global_asm_807505B8[i] >= 0) && (isFlagSet(D_global_asm_807505B8[i], FLAG_TYPE_PERMANENT) != FALSE)) {
            var_s0++;
        }
    }
    D_global_asm_807FC82A = var_s0;
    D_global_asm_807FC834 = isFlagSet(PERMFLAG_ITEM_NINTENDO_COIN, FLAG_TYPE_PERMANENT);
    D_global_asm_807FC830 = isFlagSet(PERMFLAG_ITEM_RAREWARE_COIN, FLAG_TYPE_PERMANENT);
    D_global_asm_807FC836 = countSetFlags(PERMFLAG_ITEM_GB_JAPES_BLUEPRINT_DK, 40, FLAG_TYPE_PERMANENT);
    D_global_asm_80750530[0] = 1;
    for (i = 1; i < 5; i++) {
        // TODO: Fakematch? D_global_asm_807505B0 symbol might not be real
        D_global_asm_80750530[i] = isFlagSet(D_global_asm_807505B0[i - 1], FLAG_TYPE_PERMANENT);
    }
    D_global_asm_807FC838 = 1;
}

Gfx *func_global_asm_806AC048(Gfx *dl, Actor *arg1) {
    return func_global_asm_80703374(dl, 0, 0, 0, 0x46);
}

// Jumptable
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_806AC07C)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_ACDC0/func_global_asm_806AC07C.s")
#else
extern f32 D_global_asm_807FC808;
extern rgba D_global_asm_8075054C[];
// From Donkey-Kong-64-Recompiled, minus its interpolation toggle.
void func_global_asm_806AC07C(Struct80717D84* arg0, u8* arg1) {
    PauseAAD* temp_t6; // 54
    f32* temp_a2; // 50
    f32 var_f14; // 4C
    f32 var_f2;
    f32 temp_f2_2;
    s32 sp40;
    s32 temp_t2; // 3C
    s32 temp_v0;
    s32 temp_f10;
    s32 var_v0_2;
    f32 temp_f;


    temp_t6 = (PauseAAD*)arg0->unk35C;
    temp_a2 = (f32*)arg0->unk384;
    if (!temp_a2) {
        return;
    }
    var_f14 = temp_t6->unk0;
    sp40 = temp_t6->unkC[(s32)temp_a2[1]] * 4.0;
    temp_f10 = temp_a2[0];
    switch (temp_f10) {
        case 0:
        case 4:
        case 11:
        case 12:
            var_f14 = 1.0 - var_f14;
            if (var_f14 < 0.0f) {
                var_f14 = 0.0f;
            }
            if (var_f14 > 1.0f) {
                var_f14 = 1.0f;
            }
            arg0->unk36D = var_f14 * 255.0f;
            if (temp_f10 == 4) {
                arg0->unk360 = (temp_a2[4] * var_f14) * 4.0;
                arg0->unk364 = arg0->unk360;
            }
            var_f14 = 0.0f;
            arg0->unk340 = temp_a2[2];
            arg0->unk344 = temp_a2[3] + sp40;
            if (temp_f10 == 0xB) {
                arg0->unk340 = 600.0 - D_global_asm_807FC808;
            }
            if (temp_f10 == 0xC) {
                arg0->unk340 = D_global_asm_807FC808 + 680.0;
            }
            break;
        case 1:
        case 2:
        case 7:
            if (temp_f10 != 1) {
                var_f14 += temp_t6->unk4;
            }
            if (temp_f10 == 7) {
                arg0->unk364 = temp_a2[6] + (func_global_asm_80612794(((object_timer * 0x78) & 0xFFF)) * 0.35);
            }
            arg0->unk340 = (temp_a2[4] * var_f14) + temp_a2[2];
            arg0->unk344 = (temp_a2[5] * var_f14) + temp_a2[3] + sp40;
            break;
        case 3:
        case 5:
        case 8:
        case 15:
            var_f14 = 1.0 - var_f14;
            if (var_f14 < 0) {
                var_f14 = 0;
            }
            if (var_f14 > 1) {
                var_f14 = 1;
            }
            temp_v0 = (s32) (temp_a2[2] * 0.25) - temp_t6->unk10;
            var_f2 = 180.0f;
            if (temp_f10 != 3) {
                var_f2 = 240.0f;
            }
            var_f2 *= var_f14;
            arg0->unk360 = (temp_a2[4] * var_f14) * 4.0;
            arg0->unk364 = arg0->unk360;
            arg0->unk340 = (func_global_asm_80612794(temp_v0) * var_f2) + 640.0;
            var_f14 = 0;
            arg0->unk344 = (480.0 - (func_global_asm_80612790(temp_v0) * var_f2)) + sp40;
            if (temp_f10 == 8) {
                var_f14 = 0;
                arg0->unk344 += (func_global_asm_80612794((s16) ((object_timer * 0x78) & 0xFFF)) * 10.0f);
            }
            if (temp_f10 == 0xF) {
                var_f14 = 0;
                arg0->unk364 *= (1.0 + (func_global_asm_80612794(((object_timer * 0x78) & 0xFFF)) * 0.2));
            }
            if ((temp_f10 == 5) || (temp_f10 == 8) || (temp_f10 == 0xF)) {
                var_v0_2 = 0xFF - (s32) ((arg0->unk344 - 240.0) * 1.5);
                if (var_v0_2 < 0x5F) {
                    var_v0_2 = 0x5F;
                }
                if (var_v0_2 > 0xFF) {
                    var_v0_2 = 0xFF;
                }
                arg0->unk36A = var_v0_2;
                arg0->unk36B = var_v0_2;
                arg0->unk36C = var_v0_2;
            }
            break;
        case 6:
            if ((SQ(temp_a2[4] - temp_a2[6]) + SQ(temp_a2[5] - temp_a2[7])) < 400.0f) {
                temp_a2[9] -= 1.0;
                if (temp_a2[9] < 0.0) {
                    temp_a2[8] += (1000.0 + (func_global_asm_806119FC() * 2000.0));
                    temp_t2 = (s32) temp_a2[8] & 0xFFF;
                    temp_a2[8] = temp_t2;
                    temp_f2_2 = ((func_global_asm_806119FC() * 40.0) + 20.0) * 4.0;
                    temp_a2[6] = (func_global_asm_80612794(temp_t2) * (temp_f2_2 * 0.8));
                    temp_a2[7] = func_global_asm_80612790(temp_t2) * temp_f2_2;
                    if (func_global_asm_806119FC() < 0.25) {
                        temp_a2[9] = (func_global_asm_806119FC() * 40.0) + 15.0;
                    } else {
                        temp_a2[9] = 0.0f;
                    }
                }
            }
            var_f2 = (temp_a2[6] - temp_a2[4]) * 0.1;
            if (var_f2 < -8.0) {
                var_f2 = -8.0;
            }
            if (var_f2 > 8.0) {
                var_f2 = 8.0;
            }
            temp_a2[4] += var_f2;
            var_f2 = (temp_a2[7] - temp_a2[5]) * 0.1;
            if (var_f2 < -8.0) {
                var_f2 = -8.0;
            }
            if (var_f2 > 8.0) {
                var_f2 = 8.0;
            }
            temp_a2[5] += var_f2;
            arg0->unk340 = temp_a2[4] + temp_a2[2];
            temp_f = func_global_asm_80612794((object_timer * 0x78) & 0xFFF) * 10.0f;
            arg0->unk344 = (temp_f + (temp_a2[3] + temp_a2[5] + sp40 + (960.0f * var_f14)));
            var_f14 = 0;
            break;
        case 10:
            var_v0_2 = (s32) temp_a2[2];
            arg0->unk340 = D_global_asm_807FC840[var_v0_2];
            arg0->unk344 = D_global_asm_807FC868[var_v0_2];
            arg0->unk360 = D_global_asm_807FC890[var_v0_2];
            arg0->unk364 = D_global_asm_807FC890[var_v0_2];
            D_global_asm_807FC840[var_v0_2] = -200.0f;
            D_global_asm_807FC868[var_v0_2] = -200.0f;
            if (var_v0_2 >= 5) {
                var_v0_2 -= 5;
            }
            if (D_global_asm_80750530[var_v0_2] == 0) {
                arg0->unk36A = D_global_asm_8075054C[var_v0_2].red;
                arg0->unk36B = D_global_asm_8075054C[var_v0_2].green;
                arg0->unk36C = D_global_asm_8075054C[var_v0_2].blue;
            }
            break;
    }
    if ((temp_t6->unk15 != (s32) temp_a2[1]) && ((sp40 < -0x3C0) || (sp40 >= 0x3C1))) {
        *arg1 = 1;
    }
    if ((var_f14 > 1.0f) || (temp_t6->unk0 > 1.0f)) {
        *arg1 = 1;
    }
}
#endif

Gfx *func_global_asm_806ACA88(Gfx *dl, Actor *arg1) {
    char sp40[40];

    arg1->shadow_opacity += MIN(8, 0xFF - arg1->shadow_opacity);
    dl = func_global_asm_80703374(dl, 0, 0, 0, MIN(0x7F, arg1->shadow_opacity));
    dl = func_global_asm_806A921C(dl);
    gDPSetCombineLERP(dl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, arg1->shadow_opacity);
    dl = printStyledText(dl, 1, 0x168, 0x104, D_global_asm_807FC7E0[0], 1);
    _sprintf(sp40, "q %s", D_global_asm_807FC7E0[1]);
    dl = printStyledText(dl, 1, 0x208, 0x190, sp40, 1);
    _sprintf(sp40, "b %s", D_global_asm_807FC7E0[2]);
    return printStyledText(dl, 1, 0x208, 0x21C, sp40, 1);
}

void func_global_asm_806ACC00(u8 arg0) {
    spawnActor(ACTOR_TRY_AGAIN_DIALOG, 0);
    gLastSpawnedActor->unk15F = arg0;
    gLastSpawnedActor->unk64 |= 2;
    global_properties_bitfield |= 0x40001;
}

void func_global_asm_806ACC64(void) {
    s16 i;

    global_properties_bitfield |= 0x40;
    for (i = 0; i < 3; i++) {
        func_global_asm_8061134C(D_global_asm_807FC7E0[i]);
    }
    func_global_asm_8061134C(D_global_asm_807FC7E0);
    deleteActor(gCurrentActorPointer);
}

void func_global_asm_806ACCE8(void) {
    s32 i;

    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk168 = 0x1E;
        gCurrentActorPointer->shadow_opacity = 0;
        gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
        D_global_asm_807FC7E0 = malloc(0xC);
        for (i = 0; i < 3; i++) {
            D_global_asm_807FC7E0[i] = getTextString(0x24, i + 0xF, 0);
        }
    }
    if (gCurrentActorPointer->unk168 != 0) {
        gCurrentActorPointer->unk168--;
    } else if (gCurrentActorPointer->control_state == 0) {
        if (D_global_asm_807ECD58.button & 0x8000) {
            switch (gCurrentActorPointer->unk15F) {
                case 2:
                    playCutscene(NULL, 0x20, 1);
                    func_global_asm_806ACC64();
                    break;
                case 3:
                case 4:
                    func_global_asm_80724994(3, 7, 0x30, 0, 0);
                    func_global_asm_806ACC64();
                    break;
                default:
                    func_global_asm_805FF378(current_map, 0);
                    break;
            }
            gCurrentActorPointer->control_state = 1;
        } else if (D_global_asm_807ECD58.button & 0x4000) {
            switch (gCurrentActorPointer->unk15F) {
                case 3:
                case 4:
                    func_global_asm_80724994(3, 7, 0x3C, 0, 0);
                case 2:
                    func_global_asm_806ACC64();
                    break;
                case 1:
                    func_global_asm_805FF544();
                    break;
                default:
                    func_global_asm_805FF898();
                    break;
            }
            gCurrentActorPointer->control_state = 1;
        }
    }
    addActorToTextOverlayRenderArray(func_global_asm_806ACA88, gCurrentActorPointer, 5);
}

extern u8 D_global_asm_807505F8[2]; // at least 2

Gfx *func_global_asm_806ACF10(Gfx* dl, Actor *arg1) {
    u8 controlStateProgressIsZero;
    u8 shade;

    dl = func_global_asm_806A921C(dl);
    controlStateProgressIsZero = arg1->control_state_progress == 0;
    shade = D_global_asm_807505F8[controlStateProgressIsZero];
    gDPSetPrimColor(dl++, 0, 0, shade, shade, shade, 0xFF);

    dl = printText(dl, 640, 440, 0.7f, D_global_asm_807FC7E0[0]);
    shade = D_global_asm_807505F8[1 - controlStateProgressIsZero];
    gDPSetPrimColor(dl++, 0, 0, shade, shade, shade, 0xFF);
    return printText(dl, 640, 520, 0.7f, D_global_asm_807FC7E0[3]);
}

// close, something up with the last loop
#if 1 // NMDRAFT func_global_asm_806ACFFC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_ACDC0/func_global_asm_806ACFFC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s8 D_global_asm_807FC80E;

void func_global_asm_806ACFFC(void) {
    Actor *var_s0_5;
    CharacterChange *var_v1_60;
    s32 temp_s2_59;
    s32 var_s0_117;
    s32 var_s0_20;
    s32 var_s1_19;
    s8 temp_v0_64;
    u8 *temp_v0_25;
    u8 temp_v0_106;

    var_s0_5 = gCurrentActorPointer;
    if (!(var_s0_5->object_properties_bitfield & 0x10)) {
        D_global_asm_807FC7E0 = malloc(0x10U);
        var_s1_19 = 0;
        var_s0_20 = 0;
        do {
            temp_v0_25 = getTextString(0x24, var_s1_19, 0);
            var_s1_19 += 1;
            *(D_global_asm_807FC7E0 + var_s0_20) = temp_v0_25;
            var_s0_20 += 4;
        } while (var_s1_19 != 4);
        global_properties_bitfield &= 0xFFFEFFCF;
        func_global_asm_806291B4(7U);
        D_global_asm_807FC80E = 0;
        gCurrentActorPointer->control_state_progress = 0;
        var_s0_5 = gCurrentActorPointer;
    }
    temp_s2_59 = D_global_asm_807FC8B9 * 0x2F0;
    var_v1_60 = &character_change_array[D_global_asm_807FC8B9];
    temp_v0_64 = var_v1_60->unk294->stick_y;
    if ((temp_v0_64 >= 0x33) || (temp_v0_64 < -0x32)) {
        if (!(D_global_asm_807FC80E & 1)) {
            var_s0_5->control_state_progress = 1 - var_s0_5->control_state_progress;
            D_global_asm_807FC80E |= 1;
            playSound(0x2A0, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
            var_s0_5 = gCurrentActorPointer;
            var_v1_60 = character_change_array + temp_s2_59;
        }
    } else {
        D_global_asm_807FC80E &= 0xFFFE;
    }
    if (var_v1_60->new_controller_inputs->button & 0x8000) {
        temp_v0_106 = var_s0_5->control_state_progress;
        if (temp_v0_106 == 0) {
            global_properties_bitfield |= 0x10070;
            var_s0_117 = 0;
            do {
                func_global_asm_8061134C(*(D_global_asm_807FC7E0 + var_s0_117));
                var_s0_117 += 4;
            } while (var_s0_117 != 0x10);
            func_global_asm_8061134C(D_global_asm_807FC7E0);
            goto block_16;
        }
        if (temp_v0_106 == 1) {
            D_global_asm_8076A105 = -1;
            func_global_asm_80714638();
            gCurrentActorPointer->control_state_progress = 2;
block_16:
            var_s0_5 = gCurrentActorPointer;
        }
    }
    addActorToTextOverlayRenderArray(func_global_asm_806AC048, var_s0_5, 1U);
    addActorToTextOverlayRenderArray(func_global_asm_806ACF10, gCurrentActorPointer, 5U);
}
#endif

extern s8 D_global_asm_8076A105;
extern s8 D_807FC80E;
extern s8 D_global_asm_807FC8B9;

/*
void func_global_asm_806ACFFC(void) {
    s32 i;
    s8 joystickY;
    s32 playerIndex;
    u16 inputs;
    char *string;

    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        D_global_asm_807FC7E0 = malloc(4 * sizeof(char*));
        for (i = 0; i != 4;) {
            D_global_asm_807FC7E0[i] = getTextString(0x24, i, 0);
            i++;
        }
        global_properties_bitfield &= ~0x10030;
        func_global_asm_806291B4(7);
        D_global_asm_807FC80E = 0;
        gCurrentActorPointer->control_state_progress = 0;
    }
    playerIndex = D_global_asm_807FC8B9;
    joystickY = character_change_array[playerIndex].unk294->stick_y;
    if ((joystickY > 0x32) || (joystickY < -0x32)) {
        if (!(D_807FC80E & 1)) {
            gCurrentActorPointer->control_state_progress = 1 - gCurrentActorPointer->control_state_progress;
            D_807FC80E |= 1;
            playSound(0x2A0, 0x7FFF, 63.0f, 1.0f, 0, 0);
        }
    } else {
        D_807FC80E &= ~0x1;
    }
    inputs = character_change_array[playerIndex].new_controller_inputs->button;
    if (inputs & A_BUTTON) {
        if (gCurrentActorPointer->control_state_progress == 0) {
            global_properties_bitfield |= 0x10070;
            for (i = 0; i != 4; i++){
                func_global_asm_8061134C(D_global_asm_807FC7E0[i]);
            }
            func_global_asm_8061134C(D_global_asm_807FC7E0);
        } else if (gCurrentActorPointer->control_state_progress == 1) {
            D_global_asm_8076A105 = -1;
            func_global_asm_80714638();
            gCurrentActorPointer->control_state_progress = 2;
        }
    }
    addActorToTextOverlayRenderArray(func_global_asm_806AC048, gCurrentActorPointer, 1);
    addActorToTextOverlayRenderArray(func_global_asm_806ACF10, gCurrentActorPointer, 5);
}
*/
