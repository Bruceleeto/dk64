#include "common.h"

extern s8 D_global_asm_807F6951;
extern s8 D_global_asm_807F6950;

void func_global_asm_80699070(s16 *arg0, s16 *arg1, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2) {
    f32 dx, dz;

    *arg1 = func_global_asm_80665DE0(x1, z1, x2, z2);
    dx = x2 - x1;
    dz = z2 - z1;
    *arg0 = (func_global_asm_80611BB4(y2 - y1, sqrtf(SQ(dx) + SQ(dz))) * 2048.0) / M_PIF;
}

typedef struct {
    u8 unk0[0x128 - 0x0];
    s16 unk128;
} Struct80699128_arg1;

void func_global_asm_80699128(Gfx *dl, Struct80699128_arg1 *arg1) {
    gSPMatrix(dl++, osVirtualToPhysical(&character_change_array[cc_player_index].unk88[D_global_asm_807444FC]), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(dl++, osVirtualToPhysical(&character_change_array[cc_player_index].unk8[D_global_asm_807444FC]), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPPipeSync(dl++);
    gSPClearGeometryMode(dl++, G_LIGHTING);
    gDPSetPrimColor(dl++, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    func_global_asm_80614B34(func_global_asm_8065D008(dl, arg1->unk128, 1), arg1);
}

u16 *func_global_asm_806FFF88();

typedef struct {
    PlayerAdditionalActorData *unk0;
    s32 unk4;
    s16 *unk8[2];
    u16 unk10;
} AAD_80699284;

void func_global_asm_80699284(void) {
    AAD_80699284 *aaD;
    s16 spEA;
    s16 spE8;
    f32 spA8[4][4];
    f32 sp68[4][4];
    s16 sp66;
    s32 temp_v0;
    u8 sp5F;
    f32 var_f0;

    aaD = gCurrentActorPointer->additional_actor_data;
    sp5F = 0;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        aaD->unk10 = 0x5A;
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        gCurrentActorPointer->draw_distance = 0x3E8;
        aaD->unk4 = func_global_asm_806FFF88();
        func_global_asm_80613C48(gCurrentActorPointer, 0x40B, 0.0f, 0.0f);
        func_global_asm_80614D00(gCurrentActorPointer, 0.15f, 0.0f);
    }
    gCurrentActorPointer->object_properties_bitfield &= ~4;
    sp66 = 0x5A - aaD->unk10;
    if (sp66 == 0xD) {
        func_global_asm_80604CBC(gCurrentActorPointer, 0x222, 0, 0, 0, 0xFF, 1.0f, -1);
    }
    if (sp66 == 0x1B) {
        func_global_asm_80605314(gCurrentActorPointer, 0);
    }
    temp_v0 = sp66 - 0x1E;
    var_f0 = MIN(1.0, (MAX(0, temp_v0) / 60.0f) * 5.0);
    if ((var_f0 < 1.0) && (gCurrentActorPointer->unk58 != ACTOR_UNKNOWN_217)) {
        func_global_asm_807002AC(aaD->unk4, &aaD->unk8[D_global_asm_807444FC], var_f0);
        func_global_asm_80688320(gCurrentActorPointer, 0, 0, aaD->unk8[D_global_asm_807444FC]);
    } else {
        func_global_asm_80688320(gCurrentActorPointer, 0, 0, aaD->unk4);
        if (gCurrentActorPointer->control_state_progress == 0) {
            if (extra_player_info_pointer->unk1EC == 1) {
                changeCollectableCount(0xC, extra_player_info_pointer->unk1A4, 1);
                playSong(MUSIC_46_FAIRY_TICK, 1.0f);
            } else if (extra_player_info_pointer->unk1EC == 2) {
                // fake match
                if (1) {
                }
                playSound(0x98, 0x7FFF, 63.0f, 1.0f, 0, 0x80);
            }
            gCurrentActorPointer->control_state_progress++;
        }
        if ((extra_player_info_pointer->unk1EC != 0xFF) && (aaD->unk10 != 0)) {
            addActorToTextOverlayRenderArray(func_global_asm_806FF628, gCurrentActorPointer, 3);
        }
    }
    func_global_asm_80699070(&spE8, &spEA, character_change_array->look_at_eye_x, character_change_array->look_at_eye_y, character_change_array->look_at_eye_z, character_change_array->look_at_at_x, character_change_array->look_at_at_y, character_change_array->look_at_at_z);
    var_f0 = MIN(30.0, sp66) / 30.0;
    gCurrentActorPointer->y_rotation = spEA;
    gCurrentActorPointer->z_rotation = spE8 - (2048.0f + (-2048.0f * var_f0));
    guRotateF(spA8, (spE8 / 4095.0) * 360.0, 1.0f, 0.0f, 0.0f);
    guRotateF(sp68, (spEA / 4095.0) * 360.0, 0.0f, 1.0f, 0.0f);
    guMtxCatF(spA8, sp68, spA8);
    guTranslateF(sp68, character_change_array->look_at_eye_x, character_change_array->look_at_eye_y, character_change_array->look_at_eye_z);
    guMtxCatF(spA8, sp68, spA8);
    guMtxXFMF(spA8, 0.0f, 0.0f, -30.0f * var_f0, &gCurrentActorPointer->x_position, &gCurrentActorPointer->y_position, &gCurrentActorPointer->z_position);
    if (aaD->unk10 != 0) {
        aaD->unk10--;
    } else {
        gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
        gCurrentActorPointer->shadow_opacity -= 0xA;
        if (gCurrentActorPointer->shadow_opacity <= 0) {
            sp5F = 1;
        }
    }
    if ((sp5F != 0) || !(aaD->unk0->unk1F0 & 0x8000)) {
        if (aaD->unk0->unk1EC == 1) {
            setAction(0x58, NULL, 0);
        }
        func_global_asm_80605314(gCurrentActorPointer, 0);
        aaD->unk0->unk1F0 &= ~0x8000;
        aaD->unk0->unk1EC = 0xFF;
        if (gCurrentActorPointer->unk58 == ACTOR_UNKNOWN_217) {
            func_global_asm_8066B434(aaD->unk4, 0xF6, 0x45);
        } else {
            func_global_asm_8061134C(aaD->unk4);
        }
        aaD->unk0->vehicle_actor_pointer = NULL;
        deleteActor(gCurrentActorPointer);
        return;
    }
    guTranslateF(&gCurrentActorPointer->unkC, 0.0f, -70.0f, 0.0f);
    renderActor(gCurrentActorPointer, 1);
    addActorToTextOverlayRenderArray(func_global_asm_80699128, gCurrentActorPointer, 3);
}

void func_global_asm_806998C8(void) {
    func_global_asm_80699284();
}

void func_global_asm_806998E8(void) {

}

void func_global_asm_806998F0(void) {
    func_global_asm_80699958(8, 0);
}

void func_global_asm_80699914(void) {
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->draw_distance = 1000;
    }
    func_global_asm_80699958(0x1C, 1);
}

// Huge, lots of ActorAnimationState stuff
#if 1 // NMDRAFT func_global_asm_80699958
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_9DD70/func_global_asm_80699958.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_807FBBEC;

void func_global_asm_80699958(s32 arg0, u8 arg1) {
    f32 spBC;
    f32 *temp_v0_583;
    f32 *temp_v0_602;
    f32 *temp_v0_641;
    f32 *temp_v0_660;
    f32 *var_a1_250;
    f32 *var_a1_267;
    f32 *var_a1_794;
    f32 *var_s0_702;
    f32 *var_v0_251;
    f32 *var_v0_266;
    f32 *var_v0_793;
    f32 temp_f0_511;
    f32 temp_f0_561;
    f32 temp_f0_619;
    f32 temp_f0_707;
    f32 temp_f0_796;
    f32 temp_f2_509;
    f32 temp_f2_705;
    f32 temp_f2_797;
    f32 temp_f4_884;
    f32 temp_f6_741;
    f32 var_f12_455;
    f32 var_f20_515;
    f32 var_f20_527;
    f32 var_f20_543;
    f32 var_f20_567;
    f32 var_f20_584;
    f32 var_f20_603;
    f32 var_f20_625;
    f32 var_f20_642;
    f32 var_f20_661;
    f32 var_f20_715;
    f32 var_f20_722;
    f64 temp_f0_471;
    f64 temp_f0_491;
    f64 temp_f0_754;
    f64 var_f6_478;
    f64 var_f8_731;
    s16 temp_v0_220;
    s32 temp_a0_173;
    s32 temp_a0_244;
    s32 temp_s0_33;
    s32 var_a0_292;
    s32 var_a0_355;
    s32 var_a0_791;
    s32 var_a0_87;
    s32 var_a3_399;
    s32 var_s1_458;
    s32 var_s1_696;
    s32 var_s4_243;
    s32 var_s4_778;
    s32 var_v0_291;
    s8 var_s4_42;
    s8 var_v0_133;
    s8 var_v0_97;
    u8 temp_a3_289;
    u8 temp_v0_706;
    void *temp_fp_34;
    void *temp_s2_701;
    void *temp_t1_889;
    void *var_s2_182;
    void *var_s2_191;
    void *var_s2_792;
    void *var_s3_693;
    void *var_v0_363;
    void *var_v1_294;

    temp_s0_33 = arg0 & 0xFF;
    temp_fp_34 = gCurrentActorPointer->AAD_as_array[0];
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        var_s4_42 = 0;
        gCurrentActorPointer->animation_state->unk24 = malloc((temp_s0_33 * 0x10) + 0x10);
        if (temp_s0_33 > 0) {
            if (temp_s0_33 & 1) {
                gCurrentActorPointer->animation_state->unk24->unk0 = 0;
                if (temp_s0_33 != 1) {
                    gCurrentActorPointer->animation_state->unk24->unk1 = 1;
                } else {
                    gCurrentActorPointer->animation_state->unk24->unk1 = 0xFF;
                }
                var_s4_42 = 1;
                gCurrentActorPointer->animation_state->unk24->unk4 = 0.0f;
                gCurrentActorPointer->animation_state->unk24->unkC = 0.0f;
                gCurrentActorPointer->animation_state->unk24->unk8 = 0.0f;
                if (temp_s0_33 != 1) {
                    goto block_7;
                }
            } else {
block_7:
                var_a0_87 = var_s4_42 * 0x10;
                do {
                    *(gCurrentActorPointer->animation_state->unk24 + var_a0_87) = var_s4_42;
                    if (var_s4_42 != (temp_s0_33 - 1)) {
                        var_v0_97 = var_s4_42 + 1;
                        M2C_FIELD((gCurrentActorPointer->animation_state->unk24 + var_a0_87), s8 *, 1) = var_v0_97;
                    } else {
                        var_v0_97 = var_s4_42 + 1;
                        M2C_FIELD((gCurrentActorPointer->animation_state->unk24 + var_a0_87), s8 *, 1) = 0xFF;
                    }
                    M2C_FIELD((gCurrentActorPointer->animation_state->unk24 + var_a0_87), f32 *, 4) = 0.0f;
                    M2C_FIELD((gCurrentActorPointer->animation_state->unk24 + var_a0_87), f32 *, 0xC) = 0.0f;
                    M2C_FIELD((gCurrentActorPointer->animation_state->unk24 + var_a0_87), f32 *, 8) = 0.0f;
                    M2C_FIELD((gCurrentActorPointer->animation_state->unk24 + var_a0_87), s8 *, 0x10) = var_v0_97;
                    if (var_s4_42 != (temp_s0_33 - 2)) {
                        var_v0_133 = var_s4_42 + 2;
                        M2C_FIELD((gCurrentActorPointer->animation_state->unk24 + var_a0_87), s8 *, 0x11) = var_v0_133;
                    } else {
                        var_v0_133 = var_s4_42 + 2;
                        M2C_FIELD((gCurrentActorPointer->animation_state->unk24 + var_a0_87), s8 *, 0x11) = 0xFF;
                    }
                    var_s4_42 = var_v0_133;
                    M2C_FIELD((gCurrentActorPointer->animation_state->unk24 + var_a0_87), f32 *, 0x14) = 0.0f;
                    M2C_FIELD((gCurrentActorPointer->animation_state->unk24 + var_a0_87), f32 *, 0x1C) = 0.0f;
                    M2C_FIELD((gCurrentActorPointer->animation_state->unk24 + var_a0_87), f32 *, 0x18) = 0.0f;
                    var_a0_87 += 0x20;
                } while (var_v0_133 != temp_s0_33);
            }
            var_s4_42 = 0;
        }
        temp_a0_173 = temp_s0_33 & 3;
        gCurrentActorPointer->animation_state->unk24[temp_s0_33].unk0 = 0xFF;
        if (temp_s0_33 > 0) {
            if (temp_a0_173 != 0) {
                var_s2_182 = temp_fp_34 + (0 * 4);
                do {
                    var_s4_42 += 1;
                    M2C_FIELD(var_s2_182, f32 *, 4) = 0.0f;
                    var_s2_182 += 4;
                } while (temp_a0_173 != var_s4_42);
                if (var_s4_42 != temp_s0_33) {
                    goto block_21;
                }
            } else {
block_21:
                var_s2_191 = temp_fp_34 + (var_s4_42 * 4);
                do {
                    var_s4_42 += 4;
                    M2C_FIELD(var_s2_191, f32 *, 8) = 0.0f;
                    M2C_FIELD(var_s2_191, f32 *, 0xC) = 0.0f;
                    M2C_FIELD(var_s2_191, f32 *, 0x10) = 0.0f;
                    var_s2_191 += 0x10;
                    M2C_FIELD(var_s2_191, f32 *, -0xC) = 0.0f;
                } while (var_s4_42 != temp_s0_33);
            }
        }
        M2C_FIELD(temp_fp_34, s16 *, 0) = -1;
        M2C_FIELD(temp_fp_34, u8 *, 0x94) = 0U;
        M2C_FIELD(temp_fp_34, s8 *, 0xB9) = 0;
        M2C_FIELD(temp_fp_34, s8 *, 0xBA) = 0;
        M2C_FIELD(temp_fp_34, s8 *, 0xBB) = 0;
        M2C_FIELD(temp_fp_34, s8 *, 0xB8) = 0;
    }
    if ((func_global_asm_8069A750() != 0) && (M2C_FIELD(temp_fp_34, s16 *, 0) == -1)) {
        M2C_FIELD(temp_fp_34, s16 *, 0) = 0xA;
    }
    temp_v0_220 = M2C_FIELD(temp_fp_34, s16 *, 0);
    if (temp_v0_220 > 0) {
        M2C_FIELD(temp_fp_34, s16 *, 0) = (s16) (temp_v0_220 - 1);
    }
    if (M2C_FIELD(temp_fp_34, s16 *, 0) == 0) {
        func_global_asm_80613C48(gCurrentActorPointer, 0x403, 0.0f, 1.0f);
        func_global_asm_80614D00(gCurrentActorPointer, 4.0f, 1.0f);
        M2C_FIELD(temp_fp_34, s16 *, 0) = -2;
    }
    var_s4_243 = 0;
    if (temp_s0_33 > 0) {
        temp_a0_244 = temp_s0_33 & 3;
        if (temp_a0_244 != 0) {
            var_a1_250 = &(&spC0[0])[0];
            var_v0_251 = &(&sp128[0])[0];
            do {
                var_s4_243 += 1;
                *var_v0_251 = 0.0f;
                *var_a1_250 = 0.0f;
                var_v0_251 += 4;
                var_a1_250 += 4;
            } while (temp_a0_244 != var_s4_243);
            if (var_s4_243 != temp_s0_33) {
                goto block_36;
            }
        } else {
block_36:
            var_v0_266 = &(&sp128[0])[var_s4_243];
            var_a1_267 = &(&spC0[0])[var_s4_243];
            do {
                var_a1_267 += 0x10;
                M2C_FIELD(var_v0_266, f32 *, 4) = 0.0f;
                M2C_FIELD(var_a1_267, f32 *, -0xC) = 0.0f;
                M2C_FIELD(var_v0_266, f32 *, 8) = 0.0f;
                M2C_FIELD(var_a1_267, f32 *, -8) = 0.0f;
                M2C_FIELD(var_v0_266, f32 *, 0xC) = 0.0f;
                M2C_FIELD(var_a1_267, f32 *, -4) = 0.0f;
                var_v0_266 += 0x10;
                M2C_FIELD(var_v0_266, f32 *, -0x10) = 0.0f;
                M2C_FIELD(var_a1_267, f32 *, -0x10) = 0.0f;
            } while (var_a1_267 != &(&spC0[0])[temp_s0_33]);
        }
        var_s4_243 = 0;
    }
    if ((s32) D_global_asm_807FBB70.unk39 > 0) {
        do {
            temp_a3_289 = M2C_FIELD(temp_fp_34, u8 *, 0x94);
            var_v0_291 = 0 * 4;
            var_a0_292 = 0;
            var_v1_294 = temp_fp_34 + var_v0_291;
            if ((s32) temp_a3_289 > 0) {
loop_42:
                if (M2C_FIELD(var_v1_294, s32 *, 0x74) == D_global_asm_807FBB70.unk7C[var_s4_243]) {
                    var_a0_292 = 1;
                } else {
                    var_v0_291 += 4;
                    var_v1_294 += 4;
                }
                if ((var_v0_291 < (temp_a3_289 * 4)) && (var_a0_292 == 0)) {
                    goto loop_42;
                }
            }
            if (var_a0_292 == 0) {
                switch (arg1) {                     /* switch 1; irregular */
                case 0:                             /* switch 1 */
                    func_global_asm_8069A614(M2C_FIELD((&D_global_asm_807FBB70 + (var_s4_243 * 0xC)), f32 *, 0x44), arg1);
                    break;
                case 1:                             /* switch 1 */
                    func_global_asm_8069A614(M2C_FIELD((&D_global_asm_807FBB70 + (var_s4_243 * 0xC)), f32 *, 0x3C), arg1);
                    break;
                }
            }
            var_s4_243 += 1;
        } while (var_s4_243 < (s32) D_global_asm_807FBB70.unk39);
        var_s4_243 = 0;
    }
    if ((s32) M2C_FIELD(temp_fp_34, u8 *, 0x94) > 0) {
        do {
            var_a0_355 = 0;
            if ((s32) D_global_asm_807FBB70.unk39 > 0) {
                var_v0_363 = &D_global_asm_807FBB70 + (0 * 4);
loop_59:
                if (M2C_FIELD((temp_fp_34 + (var_s4_243 * 4)), s32 *, 0x74) == M2C_FIELD(var_v0_363, s32 *, 0x7C)) {
                    var_a0_355 = 1;
                } else {
                    var_v0_363 += 4;
                }
                if (((u32) var_v0_363 < (u32) ((D_global_asm_807FBB70.unk39 * 4) + &D_global_asm_807FBB70)) && (var_a0_355 == 0)) {
                    goto loop_59;
                }
            }
            if (var_a0_355 == 0) {
                func_global_asm_8069A614(M2C_FIELD((temp_fp_34 + (var_s4_243 * 4)), f32 *, 0x84), arg1);
            }
            var_s4_243 += 1;
        } while (var_s4_243 < (s32) M2C_FIELD(temp_fp_34, u8 *, 0x94));
        var_s4_243 = 0;
    }
    memcpy(temp_fp_34 + 0x74, &D_global_asm_807FBBEC, 0x10U);
    var_a3_399 = D_global_asm_807FBB70.unk39 & 0xFF;
    M2C_FIELD(temp_fp_34, u8 *, 0x94) = (u8) D_global_asm_807FBB70.unk39;
    if (var_a3_399 > 0) {
        do {
            switch (arg1) {                         /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                M2C_FIELD((temp_fp_34 + (var_s4_243 * 4)), f32 *, 0x84) = (f32) M2C_FIELD((&D_global_asm_807FBB70 + (var_s4_243 * 0xC)), f32 *, 0x44);
block_75:
                var_a3_399 = (s32) M2C_FIELD(temp_fp_34, u8 *, 0x94);
                break;
            case 1:                                 /* switch 2 */
                M2C_FIELD((temp_fp_34 + (var_s4_243 * 4)), f32 *, 0x84) = (f32) M2C_FIELD((&D_global_asm_807FBB70 + (var_s4_243 * 0xC)), f32 *, 0x44);
                goto block_75;
            }
            var_s4_243 += 1;
        } while (var_s4_243 < var_a3_399);
        var_s4_243 = 0;
    }
    if ((s32) D_global_asm_807FBB70.unk39 > 0) {
        var_f12_455 = spBC;
        do {
            var_s1_458 = 0;
            switch (arg1) {                         /* switch 3; irregular */
            case 0:                                 /* switch 3 */
                temp_f0_471 = (f64) M2C_FIELD((&D_global_asm_807FBB70 + (var_s4_243 * 0xC)), f32 *, 0x44) / 843.0;
                if (temp_f0_471 > 0.0) {
                    var_f12_455 = (f32) temp_f0_471;
                } else {
                    var_f6_478 = -temp_f0_471;
block_89:
                    var_f12_455 = (f32) var_f6_478;
                }
                break;
            case 1:                                 /* switch 3 */
                temp_f0_491 = (f64) M2C_FIELD((&D_global_asm_807FBB70 + (var_s4_243 * 0xC)), f32 *, 0x3C) / 480.0;
                if (temp_f0_491 > 0.0) {
                    var_f12_455 = (f32) temp_f0_491;
                } else {
                    var_f6_478 = -temp_f0_491;
                    goto block_89;
                }
                break;
            }
            var_s4_243 += 1;
            if (temp_s0_33 > 0) {
                if (temp_s0_33 & 1) {
                    temp_f2_509 = (f32) 0;
                    temp_f0_511 = temp_f2_509 - var_f12_455;
                    if (var_f12_455 < temp_f2_509) {
                        var_f20_515 = temp_f0_511;
                    } else {
                        var_f20_515 = -temp_f0_511;
                    }
                    switch (arg1) {                 /* switch 4; irregular */
                    case 0:                         /* switch 4 */
                        var_f20_527 = (f32) (3.0 - (f64) var_f20_515);
                        if ((f64) var_f20_527 < 0.0) {
                            var_f20_527 = 0.0f;
                        }
                        sp128[0] -= 45.0f * var_f20_527;
                        break;
                    case 1:                         /* switch 4 */
                        var_f20_543 = (f32) (7.0 - (f64) var_f20_515);
                        if ((f64) var_f20_543 < 0.0) {
                            var_f20_543 = 0.0f;
                        }
                        sp128[0] -= 70.0f * var_f20_543;
                        break;
                    }
                    var_s1_458 = 1;
                    if (temp_s0_33 != 1) {
                        goto loop_105;
                    }
                } else {
                    do {
loop_105:
                        temp_f0_561 = (f32) var_s1_458;
                        if (var_f12_455 < temp_f0_561) {
                            var_f20_567 = temp_f0_561 - var_f12_455;
                        } else {
                            var_f20_567 = -(temp_f0_561 - var_f12_455);
                        }
                        switch (arg1) {             /* switch 5; irregular */
                        case 0:                     /* switch 5 */
                            temp_v0_583 = &(&sp128[0])[var_s1_458];
                            var_f20_584 = (f32) (3.0 - (f64) var_f20_567);
                            if ((f64) var_f20_584 < 0.0) {
                                var_f20_584 = 0.0f;
                            }
                            *temp_v0_583 -= 45.0f * var_f20_584;
                            break;
                        case 1:                     /* switch 5 */
                            temp_v0_602 = &(&sp128[0])[var_s1_458];
                            var_f20_603 = (f32) (7.0 - (f64) var_f20_567);
                            if ((f64) var_f20_603 < 0.0) {
                                var_f20_603 = 0.0f;
                            }
                            *temp_v0_602 -= 70.0f * var_f20_603;
                            break;
                        }
                        temp_f0_619 = (f32) (var_s1_458 + 1);
                        if (var_f12_455 < temp_f0_619) {
                            var_f20_625 = temp_f0_619 - var_f12_455;
                        } else {
                            var_f20_625 = -(temp_f0_619 - var_f12_455);
                        }
                        switch (arg1) {             /* switch 6; irregular */
                        case 0:                     /* switch 6 */
                            temp_v0_641 = &(&sp128[0])[var_s1_458];
                            var_f20_642 = (f32) (3.0 - (f64) var_f20_625);
                            if ((f64) var_f20_642 < 0.0) {
                                var_f20_642 = 0.0f;
                            }
                            M2C_FIELD(temp_v0_641, f32 *, 4) = (f32) (M2C_FIELD(temp_v0_641, f32 *, 4) - (45.0f * var_f20_642));
                            break;
                        case 1:                     /* switch 6 */
                            temp_v0_660 = &(&sp128[0])[var_s1_458];
                            var_f20_661 = (f32) (7.0 - (f64) var_f20_625);
                            if ((f64) var_f20_661 < 0.0) {
                                var_f20_661 = 0.0f;
                            }
                            M2C_FIELD(temp_v0_660, f32 *, 4) = (f32) (M2C_FIELD(temp_v0_660, f32 *, 4) - (70.0f * var_f20_661));
                            break;
                        }
                        var_s1_458 += 2;
                    } while (var_s1_458 != temp_s0_33);
                }
            }
        } while (var_s4_243 < (s32) D_global_asm_807FBB70.unk39);
        spBC = var_f12_455;
        var_s4_243 = 0;
    }
    var_s3_693 = temp_fp_34;
    do {
        var_s1_696 = 0;
        if (M2C_FIELD(var_s3_693, u8 *, 0xB8) != 0) {
            temp_s2_701 = temp_fp_34 + (var_s4_243 * 4);
            if (temp_s0_33 > 0) {
                var_s0_702 = &spC0[0];
                do {
                    temp_f2_705 = M2C_FIELD(temp_s2_701, f32 *, 0x98);
                    temp_v0_706 = M2C_FIELD(var_s3_693, u8 *, 0xB8);
                    temp_f0_707 = (f32) var_s1_696;
                    if (temp_f2_705 < temp_f0_707) {
                        var_f20_715 = temp_f0_707 - temp_f2_705;
                    } else {
                        var_f20_715 = -(temp_f0_707 - temp_f2_705);
                    }
                    var_f20_722 = (f32) (3.0 - (f64) var_f20_715);
                    if ((f64) var_f20_722 < 0.0) {
                        var_f20_722 = 0.0f;
                    }
                    var_f8_731 = (f64) temp_v0_706;
                    if ((s32) temp_v0_706 < 0) {
                        var_f8_731 += 4294967296.0;
                    }
                    temp_f6_741 = *var_s0_702;
                    var_s1_696 += 1;
                    var_s0_702 += 4;
                    M2C_FIELD(var_s0_702, f32 *, -4) = (f32) (temp_f6_741 + (var_f20_722 * M2C_FIELD(temp_s2_701, f32 *, 0xA8) * func_global_asm_80612D1C((f32) (var_f8_731 * 0.5))));
                } while (var_s1_696 != temp_s0_33);
            }
            temp_f0_754 = (f64) M2C_FIELD(temp_s2_701, f32 *, 0xA8);
            M2C_FIELD(temp_s2_701, f32 *, 0xA8) = (f32) (temp_f0_754 - (temp_f0_754 / 20.0));
            if ((f64) M2C_FIELD(temp_s2_701, f32 *, 0xA8) < 0.5) {
                M2C_FIELD(var_s3_693, u8 *, 0xB8) = 0U;
            } else {
                M2C_FIELD(var_s3_693, u8 *, 0xB8) = (u8) (M2C_FIELD(var_s3_693, u8 *, 0xB8) + 1);
            }
        }
        var_s4_243 += 1;
        var_s3_693 += 1;
    } while (var_s4_243 < 4);
    var_s4_778 = 0;
    if (temp_s0_33 > 0) {
        var_a0_791 = 0;
        var_s2_792 = temp_fp_34;
        var_v0_793 = &sp128[0];
        var_a1_794 = &spC0[0];
        do {
            temp_f0_796 = M2C_FIELD(var_s2_792, f32 *, 4);
            temp_f2_797 = *var_v0_793;
            if (temp_f0_796 < temp_f2_797) {
                switch (arg1) {                     /* switch 7; irregular */
                case 0:                             /* switch 7 */
                    M2C_FIELD(var_s2_792, f32 *, 4) = (f32) ((f64) temp_f0_796 + ((f64) (temp_f2_797 - temp_f0_796) * 0.25));
                    break;
                case 1:                             /* switch 7 */
                    M2C_FIELD(var_s2_792, f32 *, 4) = (f32) ((f64) temp_f0_796 + ((f64) (temp_f2_797 - temp_f0_796) / 15.0));
                    break;
                }
                if (*var_v0_793 < M2C_FIELD(var_s2_792, f32 *, 4)) {
                    M2C_FIELD(var_s2_792, f32 *, 4) = *var_v0_793;
                }
            }
            if (*var_v0_793 < M2C_FIELD(var_s2_792, f32 *, 4)) {
                switch (arg1) {                     /* switch 8; irregular */
                case 0:                             /* switch 8 */
                    M2C_FIELD(var_s2_792, f32 *, 4) = (f32) ((f64) M2C_FIELD(var_s2_792, f32 *, 4) - ((f64) (M2C_FIELD(var_s2_792, f32 *, 4) - *var_v0_793) * 0.5));
                    break;
                case 1:                             /* switch 8 */
                    M2C_FIELD(var_s2_792, f32 *, 4) = (f32) ((f64) M2C_FIELD(var_s2_792, f32 *, 4) - ((f64) (M2C_FIELD(var_s2_792, f32 *, 4) - *var_v0_793) * 0.125));
                    break;
                }
                if (M2C_FIELD(var_s2_792, f32 *, 4) < *var_v0_793) {
                    M2C_FIELD(var_s2_792, f32 *, 4) = *var_v0_793;
                }
            }
            var_s4_778 += 1;
            temp_f4_884 = *var_a1_794 + M2C_FIELD(var_s2_792, f32 *, 4);
            var_s2_792 += 4;
            var_v0_793 += 4;
            var_a1_794 += 4;
            temp_t1_889 = gCurrentActorPointer->animation_state->unk24 + var_a0_791;
            var_a0_791 += 0x10;
            M2C_FIELD(temp_t1_889, f32 *, 8) = temp_f4_884;
        } while (var_s4_778 != temp_s0_33);
    }
    gCurrentActorPointer->animation_state->unk24->unk8 = 0.0f;
    M2C_FIELD(&gCurrentActorPointer->animation_state->unk24[temp_s0_33], f32 *, -8) = 0.0f;
    renderActor(gCurrentActorPointer, 0U);
}
#endif

typedef struct {
    u8 unk0[0x98 - 0x0];
    f32 unk98[4];
    f32 unkA8[4];
    u8 unkB8[4];
} AAD_8069A614;

void func_global_asm_8069A614(f32 arg0, u8 arg1) {
    s16 i;
    s32 found;
    AAD_8069A614 *aaD;

    aaD = gCurrentActorPointer->additional_actor_data;
    found = FALSE;
    i = 0;
    while (i < 4 && !found) {
        if (!aaD->unkB8[i]) {
            found = TRUE;
        } else {
            i++;
        }
    }
    if (found) {
        aaD->unkB8[i] = TRUE;
        switch (arg1) {
            case 0:
                aaD->unkA8[i] = 10.0f;
                aaD->unk98[i] = ABS(arg0 / 843.0);
                break;
            case 1:
                aaD->unkA8[i] = 12.0f;
                aaD->unk98[i] = ABS(arg0 / 480.0);
                break;
        }
    }
}

extern u8 D_global_asm_807FBBA9;

// Always returns 0. Probably debug code.
s32 func_global_asm_8069A750(void) {
    s32 i;

    for (i = 0; i < D_global_asm_807FBBA9; i++) {
        switch (D_global_asm_807FBB70.unk7C[i]->unk58) {
            case 2:
                // Does nothing
                if (!D_global_asm_807FBB70.unk7C) {
                }

                // Does nothing
                if (&D_global_asm_807FBB70 && &D_global_asm_807FBB70) {
                }
            case 3:
                break;
            default:
                break;
        }
    }

    if (gCurrentActorPointer->unk58 == ACTOR_CASTLE_BRIDGE) {
        return 0;
    }
    return 0;
}

// close, doable, float, struct
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8069A7C8)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_9DD70/func_global_asm_8069A7C8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8069A7C8(void) {
    GlobalASMStruct35 *var_s0_95;
    GlobalASMStruct35 *var_s2_88;
    f32 temp_f0_102;
    f32 temp_f0_117;
    f32 temp_f0_142;
    f32 temp_f0_97;
    f32 temp_f24_144;
    f32 temp_f2_98;
    f32 var_f24_34;
    f32 var_f2_105;
    f64 temp_f0_214;
    s32 var_s1_90;
    u32 temp_v1_33;
    void *temp_s3_35;

    temp_v1_33 = gCurrentActorPointer->object_properties_bitfield;
    var_f24_34 = 0.0f;
    temp_s3_35 = gCurrentActorPointer->AAD_as_array[0];
    if (!(temp_v1_33 & 0x10)) {
        gCurrentActorPointer->object_properties_bitfield = temp_v1_33 | 0x400;
        gCurrentActorPointer->animation_state->unk24 = malloc(0x20U);
        gCurrentActorPointer->animation_state->unk24->unk0 = 1;
        gCurrentActorPointer->animation_state->unk24->unk1 = 0xFF;
        gCurrentActorPointer->animation_state->unk24->unk4 = 0.0f;
        gCurrentActorPointer->animation_state->unk24->unkC = 0.0f;
        gCurrentActorPointer->animation_state->unk24->unk8 = 0.0f;
        M2C_FIELD(gCurrentActorPointer->animation_state->unk24, s8 *, 0x10) = 0xFF;
        gCurrentActorPointer->draw_distance = 0x3E8;
        M2C_FIELD(temp_s3_35, u8 *, 4) = 0U;
        M2C_FIELD(temp_s3_35, s32 *, 0xC) = 0;
        M2C_FIELD(temp_s3_35, f32 *, 0) = 0.0f;
        M2C_FIELD(temp_s3_35, f32 *, 8) = 0.0f;
    }
    var_s2_88 = &D_global_asm_807FBB70;
    var_s1_90 = 0;
    if ((s32) D_global_asm_807FBB70.unk39 > 0) {
        var_s0_95 = &D_global_asm_807FBB70;
        do {
            temp_f0_97 = var_s0_95->unk44;
            temp_f2_98 = var_s0_95->unk3C;
            temp_f0_102 = sqrtf((temp_f0_97 * temp_f0_97) + (temp_f2_98 * temp_f2_98));
            var_f2_105 = temp_f0_102;
            if (temp_f0_102 > 1347.0f) {
                var_f2_105 = 1347.0f;
            }
            var_f24_34 += 1347.0f - var_f2_105;
            temp_f0_117 = (f32) ((f64) var_s2_88->unk7C[0]->unkB8 * 0.1);
            if (M2C_FIELD(temp_s3_35, f32 *, 8) < temp_f0_117) {
                M2C_FIELD(temp_s3_35, f32 *, 8) = temp_f0_117;
            }
            var_s1_90 += 1;
            var_s0_95 += 0xC;
            var_s2_88 += 4;
        } while (var_s1_90 < (s32) D_global_asm_807FBB70.unk39);
    }
    if (var_f24_34 > 1347.0f) {
        var_f24_34 = 1347.0f;
    }
    temp_f0_142 = M2C_FIELD(temp_s3_35, f32 *, 0);
    temp_f24_144 = (f32) ((f64) var_f24_34 / 10.0);
    if (temp_f0_142 < temp_f24_144) {
        M2C_FIELD(temp_s3_35, f32 *, 0) = (f32) ((f64) temp_f0_142 + ((f64) (temp_f24_144 - temp_f0_142) * 0.25));
        if (temp_f24_144 < M2C_FIELD(temp_s3_35, f32 *, 0)) {
            M2C_FIELD(temp_s3_35, f32 *, 0) = temp_f24_144;
        }
    }
    if (temp_f24_144 < M2C_FIELD(temp_s3_35, f32 *, 0)) {
        M2C_FIELD(temp_s3_35, f32 *, 0) = (f32) ((f64) M2C_FIELD(temp_s3_35, f32 *, 0) - ((f64) (M2C_FIELD(temp_s3_35, f32 *, 0) - temp_f24_144) * 0.5));
        if (M2C_FIELD(temp_s3_35, f32 *, 0) < temp_f24_144) {
            M2C_FIELD(temp_s3_35, f32 *, 0) = temp_f24_144;
        }
    }
    M2C_FIELD(temp_s3_35, s32 *, 0xC) = (s32) (M2C_FIELD(temp_s3_35, s32 *, 0xC) + 1);
    if ((f64) M2C_FIELD(temp_s3_35, f32 *, 8) == 0.0) {
        M2C_FIELD(temp_s3_35, s32 *, 0xC) = 0;
    }
    if (D_global_asm_807FBB70.unk39 != M2C_FIELD(temp_s3_35, u8 *, 4)) {
        M2C_FIELD(temp_s3_35, f32 *, 8) = 12.0f;
    }
    temp_f0_214 = (f64) M2C_FIELD(temp_s3_35, f32 *, 8);
    M2C_FIELD(temp_s3_35, f32 *, 8) = (f32) (temp_f0_214 - (temp_f0_214 / 40.0));
    if ((f64) M2C_FIELD(temp_s3_35, f32 *, 8) < 0.5) {
        M2C_FIELD(temp_s3_35, f32 *, 8) = 0.0f;
    }
    gCurrentActorPointer->animation_state->unk24->unk8 = (f32) (0.0 - (f64) ((func_global_asm_80612D1C((f32) ((f64) M2C_FIELD(temp_s3_35, s32 *, 0xC) * 0.5)) * M2C_FIELD(temp_s3_35, f32 *, 8)) + M2C_FIELD(temp_s3_35, f32 *, 0)));
    M2C_FIELD(temp_s3_35, u8 *, 4) = (u8) D_global_asm_807FBB70.unk39;
    renderActor(gCurrentActorPointer, 0U);
}
#endif

typedef struct {
    f32 unk0;
    u8 unk4;
    f32 unk8;
    s32 unkC;
} AAD_8069A7C8;

/*
void func_global_asm_8069A7C8(void) {
    GlobalASMStruct35 *var_s0;
    GlobalASMStruct35 *var_s2;
    f32 temp_f0;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 var_f24;
    f32 temp_f2;
    f32 var_f2;
    f64 temp_f0_5;
    s32 i;
    u32 temp_v1;
    AAD_8069A7C8 *aaD;

    temp_v1 = gCurrentActorPointer->object_properties_bitfield;
    aaD = gCurrentActorPointer->additional_actor_data;
    var_f24 = 0.0f;
    if (!(temp_v1 & 0x10)) {
        gCurrentActorPointer->object_properties_bitfield = temp_v1 | 0x400;
        gCurrentActorPointer->animation_state->unk24 = malloc(2 * sizeof(AnimationStateUnk24));
        gCurrentActorPointer->animation_state->unk24[0].unk0 = 1;
        gCurrentActorPointer->animation_state->unk24[0].unk1 = 0xFF;
        gCurrentActorPointer->animation_state->unk24[0].unk4 = 0.0f;
        gCurrentActorPointer->animation_state->unk24[0].unkC = 0.0f;
        gCurrentActorPointer->animation_state->unk24[0].unk8 = 0.0f;
        gCurrentActorPointer->animation_state->unk24[1].unk0 = 0xFF;
        gCurrentActorPointer->draw_distance = 0x3E8;
        aaD->unk0 = 0.0f;
        aaD->unk4 = 0;
        aaD->unk8 = 0.0f;
        aaD->unkC = 0;
    }
    var_s0 = &D_global_asm_807FBB70;
    for (i = 0; i < D_global_asm_807FBB70.unk39; i++) {
        temp_f0 = var_s0->unk44;
        temp_f2 = var_s0->unk3C;
        var_f2 = sqrtf((temp_f0 * temp_f0) + (temp_f2 * temp_f2));
        if (var_f2 > 1347.0f) {
            var_f2 = 1347.0f;
        }
        var_f24 += 1347.0f - var_f2;
        temp_f0_3 = ((Actor*)D_global_asm_807FBB70.unk7C[i])->unkB8 * 0.1;
        if (aaD->unk8 < temp_f0_3) {
            aaD->unk8 = temp_f0_3;
        }
        var_s0++; // += 0xC (f32[3]?)
    }
    if (var_f24 > 1347.0f) {
        var_f24 = 1347.0f;
    }
    var_f24 = var_f24 / 10.0;
    if (aaD->unk0 < var_f24) {
        aaD->unk0 = aaD->unk0 + ((var_f24 - aaD->unk0) * 0.25);
        if (var_f24 < aaD->unk0) {
            aaD->unk0 = var_f24;
        }
    }
    if (var_f24 < aaD->unk0) {
        aaD->unk0 = aaD->unk0 - ((aaD->unk0 - var_f24) * 0.5);
        if (aaD->unk0 < var_f24) {
            aaD->unk0 = var_f24;
        }
    }
    aaD->unkC++;
    if ((f64)aaD->unk8 == 0.0) {
        aaD->unkC = 0;
    }
    if (D_global_asm_807FBB70.unk39 != aaD->unk4) {
        aaD->unk8 = 12.0f;
    }
    aaD->unk8 = aaD->unk8 - (aaD->unk8 / 40.0);
    if (aaD->unk8 < 0.5) {
        aaD->unk8 = 0.0f;
    }
    gCurrentActorPointer->animation_state->unk24->unk8 = 0 - (f64)((func_global_asm_80612D1C(aaD->unkC * 0.5) * aaD->unk8) + aaD->unk0);
    aaD->unk4 = D_global_asm_807FBB70.unk39;
    renderActor(gCurrentActorPointer, 0);
}
*/

extern s16 D_global_asm_807503A0;
extern u8 D_global_asm_807FBD70;

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
} AAD_8069AB74;

void func_global_asm_8069AB74(void) {
    f32 z;
    f32 y;
    f32 x;
    Actor124 *temp_v0;
    s32 pad3;
    s32 pad4;
    u16 red; // 5e
    u16 green; // 5c
    u16 blue; // 5a
    AAD_8069AB74 *aaD; // 54

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        func_global_asm_80613C48(gCurrentActorPointer, 0x402, 0.0f, 1.0f);
        if (current_map == MAP_JAPES_MINECART) {
            playActorAnimation(gCurrentActorPointer, 0x297);
        }
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        aaD->unk0 = 0;
        aaD->unk4 = 1.0f;
    }
    func_global_asm_80614D00(gCurrentActorPointer,
        gCurrentActorPointer->unk124->unk0, 1.0f);
    if (D_global_asm_807FBD70 == 4) {
        aaD->unk0 = D_global_asm_807503A0;
        aaD->unk4 = 0.0f;
    }
    if (aaD->unk0 == 0) {
        temp_v0 = gCurrentActorPointer->unk124;
        red = temp_v0->unk4_s32;
        green = temp_v0->unk8_s32;
        blue = temp_v0->unkC_s32;
        red *= (f64)aaD->unk4;
        green *= (f64)aaD->unk4;
        blue *= (f64)aaD->unk4;
        aaD->unk4 += 0.05;
        if (aaD->unk4 > 1.0) {
            aaD->unk4 = 1.0f;
        }
        if (gCurrentActorPointer->object_properties_bitfield & 0x10) {
            temp_v0 = gCurrentActorPointer->unk124;
            if ((temp_v0->unk10 != 0.0) || (temp_v0->unk14 != 0.0)) {
                func_global_asm_8065A660(temp_v0->unk10, temp_v0->unk14);
            }
            func_global_asm_806595F0(2);
            func_global_asm_80659600(gCurrentActorPointer->unk12C);
            getBonePosition(gCurrentActorPointer, 2, &x, &y, &z);
            createLight(
                gCurrentActorPointer->x_position + 0.3,
                gCurrentActorPointer->y_position,
                gCurrentActorPointer->z_position, 
                x, y, z, 0.0f, 1, red, green, blue);
        }
    } else {
        aaD->unk0--;
    }
    renderActor(gCurrentActorPointer, 0);
}

void func_global_asm_8069AFF0(void) {
    func_global_asm_8069AB74();
}

extern s16 D_global_asm_80750378;
extern u32 D_global_asm_8076A068;
extern u8 D_global_asm_807FBD70;

typedef struct RaceHoopAAD {
    u32 unk0;
} RaceHoopAAD;

void func_global_asm_8069B010(void) {
    RaceHoopAAD* AAD;
    f32 sp44;

    AAD = gCurrentActorPointer->AAD_as_array[0];
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        gCurrentActorPointer->unk6A &= ~1;
        gCurrentActorPointer->noclip_byte = 2;
        func_global_asm_8066EB40(gCurrentActorPointer, 60.0f);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 60.0f, -1);
        func_global_asm_8066E854(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(1U);
        func_global_asm_8071498C(func_global_asm_8071EEE0);
        func_global_asm_80714C08(&D_global_asm_80720E14, 0.9f, gCurrentActorPointer, 1, 2U);
        AAD->unk0 = D_global_asm_8076A068;
        gCurrentActorPointer->object_properties_bitfield |= 0x80000;
        func_global_asm_8066635C(gCurrentActorPointer,
            gCurrentActorPointer->position.x,
            gCurrentActorPointer->position.y,
            gCurrentActorPointer->position.z,
            &gCurrentActorPointer->floor);
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0x1E, 0x1EU, 1, 0x4B, 0x78, 0, 1.0f);
    if (gCurrentActorPointer->unk11C) {
        if ((gCurrentActorPointer->unk11C->control_state != 2) && (gCurrentActorPointer->unk11C->control_state != 0x26)) {
            deleteActor(gCurrentActorPointer);
            return;
        }
        if (gCurrentActorPointer->unk15F == gCurrentActorPointer->unk11C->unk15F) {
            if ((
                SQ(gCurrentActorPointer->position.x - gPlayerPointer->position.x) + 
                SQ(gCurrentActorPointer->position.z - gPlayerPointer->position.z)
            ) > 900.0f) {
                gCurrentActorPointer->unk11C->unkEC = (
                    func_global_asm_80665AE4(
                        gCurrentActorPointer->position.x,
                        gCurrentActorPointer->position.z,
                        gPlayerPointer->position.x,
                        gPlayerPointer->position.z
                    ) - 
                    func_global_asm_80665AE4(
                        character_change_array->look_at_at_x, 
                        character_change_array->look_at_at_z, 
                        character_change_array->look_at_eye[0], 
                        character_change_array->look_at_eye[2]
                    )
                );
            }
            createLight(
                gCurrentActorPointer->position.x,
                gCurrentActorPointer->position.y,
                gCurrentActorPointer->position.z,
                0.0f, 0.0f, 0.0f, 100.0f, 0U, 0xFFU, 0xFFU, 0U);
        }
        if (D_global_asm_807FBD70 == 9) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x1CE, 0xFFU, 0x7F, 0x1EU);
            drawSpriteAtPosition(&D_global_asm_8071FE08, 1.0f, gCurrentActorPointer->position.x, gCurrentActorPointer->position.y, gCurrentActorPointer->position.z);
            func_global_asm_80679200(gCurrentActorPointer->unk11C, gCurrentActorPointer, 0x02000000, gCurrentActorPointer->unk15F, 0, NULL);
            deleteActor(gCurrentActorPointer);
        }
        if ((current_map != MAP_CAVES) && (current_map != MAP_HELM) && ((u32) (AAD->unk0 + D_global_asm_80750378) < D_global_asm_8076A068)) {
            func_global_asm_80679200(gCurrentActorPointer->unk11C, gCurrentActorPointer, 0x02000000, 0xFFU, 0, NULL);
            deleteActor(gCurrentActorPointer);
        }
        return;
    }
    deleteActor(gCurrentActorPointer);
}

typedef struct {
    s16 unk0; // y rotation
} AAD_8069B3FC;

void func_global_asm_8069B3FC(void) {
    AAD_8069B3FC *aaD;
    s32 j, i;
    f32 x, y, z;
    PlayerAdditionalActorData *PaaD;
    void *sprite;

    aaD = gCurrentActorPointer->additional_actor_data;
    PaaD = gPlayerPointer->PaaD;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->noclip_byte = 1;
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        playActorAnimation(gCurrentActorPointer, 0x298);
        aaD->unk0 = 0;
        playSong(MUSIC_59_GENERIC_TWINKLY_SOUNDS, 1.0f);
    } else {
        getBonePosition(gCurrentActorPointer, 1, &x, &y, &z);
        PaaD->unk210 = x;
        PaaD->unk214 = y;
        PaaD->unk218 = z;
        if (gCurrentActorPointer->control_state_progress < 4) {
            for (i = 2; i < 3; i++) {
                for (j = 0; j < 2; j++) {
                    func_global_asm_8071498C(func_global_asm_80717D4C);
                    func_global_asm_807149B8(1);
                    func_global_asm_80714950((RandClamp(10000) % 120) + 0x50);
                    switch (RandClamp(10000) % 3) {
                        case 0:
                            sprite = &D_global_asm_8071FC58;
                            break;
                        case 1:
                            sprite = &D_global_asm_8071FC8C;
                            break;
                        case 2:
                            sprite = &D_global_asm_8071FCC0;
                            break;
                    }
                    func_global_asm_80714C08(sprite, 0.6f, gCurrentActorPointer, i, 0);
                }
            }
        }
        switch (gCurrentActorPointer->control_state_progress) {
            case 0:
                aaD->unk0 += 0x1E;
                break;
            case 1:
                gPlayerPointer->control_state_progress++;
                gCurrentActorPointer->control_state_progress++;
                break;
            case 2:
                aaD->unk0 -= 0x2A;
                if (aaD->unk0 < 0) {
                    aaD->unk0 = 0;
                }
                break;
            case 3:
                aaD->unk0 -= 0x2A;
                if (aaD->unk0 < 0) {
                    aaD->unk0 = 0;
                }
                gPlayerPointer->control_state_progress++;
                gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
                gCurrentActorPointer->shadow_opacity = 0xFF;
                gCurrentActorPointer->control_state_progress++;
                break;
            case 4:
                aaD->unk0 -= 0x2A;
                if (aaD->unk0 < 0) {
                    aaD->unk0 = 0;
                }
                gCurrentActorPointer->shadow_opacity -= 0x28;
                if (gCurrentActorPointer->shadow_opacity < 0x28) {
                    gPlayerPointer->control_state_progress++;
                    func_global_asm_80602B60(0x3B, 0);
                    deleteActor(gCurrentActorPointer);
                }
                break;
        }
    }
    gCurrentActorPointer->y_rotation += aaD->unk0;
    renderActor(gCurrentActorPointer, 0);
}

s32 func_global_asm_8069B85C(void) {
    Actor *temp_v1;
    ActorCollision *collision = gCurrentActorPointer->collision_queue_pointer;

    while (collision) {
        if ((collision->unk0 == 0x8000) && (func_global_asm_8067AF44(collision->collisionSource))) {
            temp_v1 = collision->collisionSource;
            if (temp_v1->interactable & 1) {
                PlayerAdditionalActorData *PaaD = temp_v1->PaaD;
                if ((D_global_asm_8076A068 - PaaD->unk120) < 2U) {
                    return TRUE;
                }
            }
        }
        collision = collision->next;
    }
    return FALSE;
}

// Matches, requires .data
#if 1 // NMDRAFT func_global_asm_8069B908
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_9DD70/func_global_asm_8069B908.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8069B908(void) {
    s32 unksp72; /* m2c: undeclared stack slot */
    void *sp13C;
    f32 spAC;
    f32 spA4;
    M2C_UNK sp9C;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp70;
    void (*sp6C)(Struct80717D84 *, s32);
    Actor *temp_s0_1387;
    Actor *temp_s0_174;
    Actor *temp_s0_289;
    Actor *temp_s0_425;
    Actor *temp_s0_571;
    Actor *temp_s0_660;
    ActorAnimationState *temp_v0_1309;
    GlobalASMStruct35 *var_v1_439;
    enum actors_e temp_v1_427;
    enum actors_e var_v1_176;
    f32 temp_f0_1154;
    f32 temp_f0_645;
    f32 temp_f12_1157;
    f32 temp_f20_840;
    f32 temp_f20_923;
    f32 temp_f2_1150;
    f32 temp_f4_935;
    f32 temp_t4_138;
    f64 temp_f0_306;
    f64 temp_f2_314;
    f64 var_f18_1071;
    f64 var_f4_1106;
    s16 temp_v0_1052;
    s16 temp_v0_719;
    s16 var_v0_1392;
    s32 temp_t4_550;
    s32 temp_t8_989;
    s32 var_v0_441;
    s32 var_v0_548;
    s32 var_v0_657;
    u16 temp_t3_1065;
    u16 temp_t4_1099;
    u16 temp_t9_1043;
    u8 temp_a0_296;
    u8 var_a0_1210;
    u8 var_a0_460;

    sp13C = gCurrentActorPointer->AAD_as_array[0];
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        gCurrentActorPointer->unkFA = 0x270F;
        gCurrentActorPointer->floor = 99999.0f;
        func_global_asm_80665564(gCurrentActorPointer, 0.0f);
        if (func_global_asm_80672BD4(gCurrentActorPointer) != 0) {
            gCurrentActorPointer->noclip_byte = 2;
            gCurrentActorPointer->unk68 |= 1;
            gCurrentActorPointer->control_state = 2;
            gCurrentActorPointer->control_state_progress = 1;
            M2C_FIELD(sp13C, s32 *, 0x1C) = 0x1E;
        }
        temp_t4_138 = gCurrentActorPointer->unk124->unk0;
        M2C_FIELD(sp13C, u8 *, 0x28) = M2C_BITWISE(u8, temp_t4_138);
        if (M2C_BITWISE(s32, temp_t4_138) & 0xFF) {
            M2C_FIELD(sp13C, f32 *, 4) = (f32) gCurrentActorPointer->position.f[0];
            M2C_FIELD(sp13C, f32 *, 8) = (f32) gCurrentActorPointer->position.f[1];
            M2C_FIELD(sp13C, f32 *, 0xC) = (f32) gCurrentActorPointer->position.f[2];
            M2C_FIELD(sp13C, f32 *, 0x10) = (f32) ((f64) gCurrentActorPointer->animation_state->scale[0] / 0.15);
        }
        if (M2C_BITWISE(s32, gCurrentActorPointer->unk124->unk4) == 1) {
            gCurrentActorPointer->unk132 = 2;
        } else {
            gCurrentActorPointer->unk132 = 1;
        }
        temp_s0_174 = gCurrentActorPointer;
        var_v1_176 = temp_s0_174->unk58;
        if (var_v1_176 != ACTOR_BOULDER) {
            if (var_v1_176 == ACTOR_CANNON_BALL) {
                if (isFlagSet(0x9A, 0U) != 0) {
                    func_global_asm_8068A2FC(gCurrentActorPointer);
                }
                goto block_18;
            }
        } else {
            if ((current_map == MAP_DK_ISLES_SNIDES_ROOM) && (isFlagSet(0x267, 0U) != 0)) {
                func_global_asm_8068A2FC(gCurrentActorPointer);
            }
            if (current_map == MAP_AZTEC) {
                gCurrentActorPointer->unk64 |= 0x400;
            }
block_18:
            var_v1_176 = gCurrentActorPointer->unk58;
        }
        if ((var_v1_176 == ACTOR_VASE_OVAL) || (var_v1_176 == ACTOR_VASE_DOTS) || (var_v1_176 == ACTOR_VASE_TRIANGLE) || (var_v1_176 == ACTOR_VASE_PLUS)) {
            temp_s0_174->unk64 |= 0x420;
        }
    }
    if (D_global_asm_807FBB94 != 0) {
        M2C_FIELD(sp13C, Actor **, 0x14) = (Actor *) D_global_asm_807FBB98;
        gCurrentActorPointer->control_state = 1;
        func_global_asm_806791EC(gCurrentActorPointer, 0x8000);
        func_global_asm_8067A170(M2C_FIELD(sp13C, Actor **, 0x14), 1U);
        gCurrentActorPointer->noclip_byte = 0x2C;
    }
    if (D_global_asm_807FBB95 != 0) {
        gCurrentActorPointer->control_state = 2;
        gCurrentActorPointer->control_state_progress = 0;
        M2C_FIELD(sp13C, s32 *, 0x1C) = 0x1E;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_806791DC(gCurrentActorPointer, 0x8000);
        if ((current_map == MAP_JAPES) && (func_global_asm_80688E68(gCurrentActorPointer) == 0x17)) {
            func_global_asm_80688F74(gCurrentActorPointer, gCurrentActorPointer->position.f[0], gCurrentActorPointer->floor, gCurrentActorPointer->position.f[2]);
        }
    }
    temp_s0_289 = gCurrentActorPointer;
    if ((current_map == MAP_DK_ISLES_OVERWORLD) && (temp_s0_289->unk58 == ACTOR_BOULDER) && ((temp_a0_296 = temp_s0_289->control_state, (temp_a0_296 == 0)) || (temp_a0_296 == 2))) {
        temp_f0_306 = (f64) temp_s0_289->position.f[0];
        if (temp_f0_306 >= 3242.0) {
            temp_f2_314 = (f64) temp_s0_289->position.f[2];
            if ((temp_f2_314 >= 252.0) && (temp_f0_306 <= 3842.0) && (temp_f2_314 <= 852.0)) {
                temp_s0_289->control_state = 4;
            }
        }
    }
    if ((D_global_asm_807FBB85 != 0) || (D_global_asm_807FBD70 == 9)) {
        temp_s0_289->control_state = 4;
        func_global_asm_806CF4B8(gCurrentActorPointer);
    }
    if (D_global_asm_807FBB9C != 0) {
        temp_s0_289->control_state = 3;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_806791DC(gCurrentActorPointer, 0x8000);
        gCurrentActorPointer->y_rotation = D_global_asm_807FBB70.unk36;
        gCurrentActorPointer->unkEE = D_global_asm_807FBB70.unk36;
        gCurrentActorPointer->y_velocity = D_global_asm_807FBB70.unk30;
        gCurrentActorPointer->unkB8 = (f32) D_global_asm_807FBB70.unk34;
        func_global_asm_8067A170(M2C_FIELD(sp13C, Actor **, 0x14), 1U);
        if ((gCurrentActorPointer->unk58 == ACTOR_CANNON_BALL) && (current_map == MAP_GALLEON)) {
            gCurrentActorPointer->object_properties_bitfield |= 0x200000;
            M2C_FIELD(sp13C, u32 *, 0) = (u32) D_global_asm_8076A068;
        }
    }
    if (temp_s0_289->unk58 == ACTOR_STEEL_KEG) {
        if (func_global_asm_80672BD4(temp_s0_289) != 0) {
            gCurrentActorPointer->object_properties_bitfield |= 0x400;
        } else {
            gCurrentActorPointer->object_properties_bitfield &= ~0x400;
        }
    }
    func_global_asm_8067ACB4(temp_s0_289);
    temp_s0_425 = gCurrentActorPointer;
    temp_v1_427 = temp_s0_425->unk58;
    if ((temp_v1_427 == ACTOR_VASE_OVAL) || (temp_v1_427 == ACTOR_VASE_DOTS) || (temp_v1_427 == ACTOR_VASE_TRIANGLE) || (temp_v1_427 == ACTOR_VASE_PLUS)) {
        var_v1_439 = &D_global_asm_807FBB70;
        var_v0_441 = 0;
        if ((s32) D_global_asm_807FBDC4 > 0) {
            do {
                var_v0_441 += 1;
                if (var_v1_439->unk258[0] == 1) {
                    M2C_FIELD(sp13C, u16 *, 0x2A) = 0U;
                    gCurrentActorPointer->control_state = 5;
                }
                var_v1_439 += 4;
            } while (var_v0_441 < (s32) D_global_asm_807FBDC4);
        }
    }
    var_a0_460 = temp_s0_425->control_state;
    switch ((s32) var_a0_460) {                     /* switch 1; irregular */
    case 0x0:                                       /* switch 1 */
        temp_s0_425->noclip_byte = 2;
        gCurrentActorPointer->unk64 |= 8;
        gCurrentActorPointer->object_properties_bitfield |= 0x80000000;
        gCurrentActorPointer->unk68 |= 1;
        if (func_global_asm_8069B85C() != 0) {
            gCurrentActorPointer->control_state = 4;
        }
block_138:
        var_a0_460 = gCurrentActorPointer->control_state;
        break;
    case 0x1:                                       /* switch 1 */
        temp_s0_425->unk68 &= 0xFFFE;
        gCurrentActorPointer->unk64 &= ~8;
        gCurrentActorPointer->object_properties_bitfield &= 0x7FFFFFFF;
        M2C_FIELD(sp13C, f32 *, 0x20) = (f32) (((f64) M2C_FIELD(sp13C, Actor **, 0x14)->y_rotation / 4095.0) * 360.0);
        goto block_138;
    case 0x2:                                       /* switch 1 */
        temp_s0_425->unk64 &= ~8;
        gCurrentActorPointer->object_properties_bitfield &= 0x7FFFFFFF;
        var_v0_548 = M2C_FIELD(sp13C, s32 *, 0x1C);
        temp_t4_550 = var_v0_548 - 1;
        if (var_v0_548 != 0) {
            M2C_FIELD(sp13C, s32 *, 0x1C) = temp_t4_550;
            var_v0_548 = temp_t4_550;
        }
        if ((var_v0_548 == 0) && (gCurrentActorPointer->unk6A & 1)) {
            gCurrentActorPointer->control_state = 0;
        } else if (func_global_asm_80672BD4(gCurrentActorPointer) != 0) {
            M2C_FIELD(sp13C, s32 *, 0x1C) = 0x1E;
        }
        temp_s0_571 = gCurrentActorPointer;
        if ((temp_s0_571->unk6A & 1) && (temp_s0_571->control_state_progress == 0)) {
            if (temp_s0_571->unk58 == ACTOR_STEEL_KEG) {
                playSoundAtActorPosition(temp_s0_571, 0x8B, 0x64U, 0x7F, 0x14U);
                playSoundAtActorPosition(gCurrentActorPointer, 0x97, 0x64U, 0x7F, 0x14U);
            } else {
                playSoundAtActorPosition(temp_s0_571, 0x97, 0xFFU, 0x7F, 0x14U);
            }
            gCurrentActorPointer->control_state_progress += 1;
        }
        temp_s0_571->y_velocity = -200.0f;
        gCurrentActorPointer->unkB8 = 0.0f;
        gCurrentActorPointer->unk68 |= 1;
        if (func_global_asm_8069B85C() != 0) {
            gCurrentActorPointer->control_state = 4;
        }
        goto block_138;
    case 0x3:                                       /* switch 1 */
        temp_s0_425->y_velocity += D_global_asm_807502E4;
        temp_f0_645 = (f32) D_global_asm_807502D0;
        if (gCurrentActorPointer->y_velocity < temp_f0_645) {
            gCurrentActorPointer->y_velocity = temp_f0_645;
        }
        var_v0_657 = 0;
        M2C_FIELD(sp13C, f32 *, 0x24) = (f32) (M2C_FIELD(sp13C, f32 *, 0x24) - 10.0f);
        temp_s0_660 = gCurrentActorPointer;
        if ((temp_s0_660->unk58 == ACTOR_CANNON_BALL) && (current_map == MAP_GALLEON) && ((u32) (D_global_asm_8076A068 - M2C_FIELD(sp13C, u32 *, 0)) >= 0x5BU)) {
            var_v0_657 = 1;
        }
        if (var_v0_657 == 0) {
            if ((temp_s0_660->unkFC != 0) && (func_global_asm_806725A0(temp_s0_660, temp_s0_660->y_rotation) == 0)) {
                goto block_96;
            }
        } else {
block_96:
            temp_s0_660->control_state = 4;
        }
        gCurrentActorPointer->unk68 &= 0xFFFE;
        gCurrentActorPointer->unk64 &= ~8;
        gCurrentActorPointer->object_properties_bitfield &= 0x7FFFFFFF;
        goto block_138;
    case 0x4:                                       /* switch 1 */
        if ((temp_s0_425->unk58 == ACTOR_BOULDER) && (M2C_FIELD(sp13C, u8 *, 0x28) == 0)) {
            temp_v0_719 = func_global_asm_80688E68(temp_s0_425);
            switch (temp_v0_719) {                  /* switch 2; irregular */
            case 23:                                /* switch 2 */
                if (isFlagSet(0x19, 0U) == 0) {
                    func_global_asm_806A5DF0(0x2D, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1] + 10.0f, gCurrentActorPointer->position.f[2], 0, 2U, 0x19, 0);
                    playSong(MUSIC_20_OH_BANANA, 1.0f);
                }
                break;
            case 6:                                 /* switch 2 */
                if (isFlagSet(0x1D, 0U) == 0) {
                    func_global_asm_806A5DF0(0x6E, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1] + 10.0f, gCurrentActorPointer->position.f[2], 0, 2U, 0x1D, 0);
                }
                break;
            }
        }
        playSoundAtActorPosition(temp_s0_425, 0x162, 0xFFU, 0x7F, 0x1EU);
        if (M2C_FIELD(sp13C, u8 *, 0x28) == 0) {
            deleteActor(gCurrentActorPointer);
        }
        if (D_global_asm_807FBB70.unk0 == 0) {
            M2C_FIELD(&sp9C, SpriteData **, 0) = (SpriteData *) M2C_FIELD(D_global_asm_807503A4, SpriteData **, 0);
            M2C_FIELD(&sp9C, s32 *, 4) = (s32) M2C_FIELD(D_global_asm_807503A4, s32 *, 4);
            sp70 = 0;
            do {
                spAC = (f32) (((f64) ((s32) (rand() >> 0xF) % 8191) / 200.0) - 20.0);
                temp_f20_840 = (f32) (((f64) ((s32) (rand() >> 0xF) % 8191) / 200.0) - 20.0);
                spA4 = (f32) (((f64) ((s32) (rand() >> 0xF) % 8191) / 200.0) - 20.0);
                func_global_asm_8071496C(unksp72);
                func_global_asm_807149B8(1U);
                if (sp70 == 0) {
                    sp6C = func_global_asm_8071A8B0;
                    func_global_asm_80714950(0x100FA);
                    func_global_asm_8071498C(sp6C);
                } else {
                    func_global_asm_8071498C(func_global_asm_80717D4C);
                    func_global_asm_80714950(-0x96 - ((s32) (rand() >> 0xF) % 50));
                }
                drawSpriteAtPosition(&D_global_asm_80720340, 1.6f, gCurrentActorPointer->position.f[0] + spAC, gCurrentActorPointer->position.f[1] + temp_f20_840, gCurrentActorPointer->position.f[2] + spA4);
                if (gCurrentActorPointer->unk58 == ACTOR_BOULDER) {
                    spAC = (2.0f * func_global_asm_806119FC()) - 1.0f;
                    temp_f20_923 = (2.0f * func_global_asm_806119FC()) - 1.0f;
                    temp_f4_935 = ((2.0f * func_global_asm_806119FC()) - 1.0f) * 30.0f;
                    spAC *= 30.0f;
                    spA4 = temp_f4_935;
                    func_global_asm_807149B8(1U);
                    func_global_asm_807149FC(0x3C);
                    func_global_asm_8071498C(func_global_asm_8071910C);
                    func_global_asm_80714998(2U);
                    func_global_asm_80714950(2);
                    sp78 = rand();
                    drawSpriteAtPosition(M2C_FIELD((sp + (((s32) (sp78 >> 0xF) % 2) * 4)), void **, 0x9C), (f32) (((f64) func_global_asm_806119FC() * 0.5) + 0.2), gCurrentActorPointer->position.f[0] + spAC, gCurrentActorPointer->position.f[1] + ((temp_f20_923 * 30.0f) + 30.0f), gCurrentActorPointer->position.f[2] + spA4);
                }
                temp_t8_989 = sp70 + 2;
                sp70 = temp_t8_989;
            } while (temp_t8_989 != 0x10);
            func_global_asm_8061F0B0(M2C_FIELD(gPlayerPointer->AAD_as_array[0], Actor **, 0x104), 0x14U, 0xFU);
        }
        if (M2C_FIELD(sp13C, u8 *, 0x28) != 0) {
            gCurrentActorPointer->control_state = 0xA;
            gCurrentActorPointer->unk138 = 0;
            gCurrentActorPointer->noclip_byte = 1;
            gCurrentActorPointer->object_properties_bitfield &= ~4;
        }
        goto block_138;
    case 0x5:                                       /* switch 1 */
        temp_s0_425->unk64 &= ~8;
        gCurrentActorPointer->object_properties_bitfield &= 0x7FFFFFFF;
        gCurrentActorPointer->unk68 &= 0xFFFE;
        temp_t9_1043 = M2C_FIELD(sp13C, u16 *, 0x2A) + 2;
        M2C_FIELD(sp13C, u16 *, 0x2A) = temp_t9_1043;
        if ((temp_t9_1043 & 0xFFFF) >= 0xFB) {
            M2C_FIELD(sp13C, u16 *, 0x2A) = 0xFAU;
        }
        temp_v0_1052 = gCurrentActorPointer->unk6E[0];
        if (temp_v0_1052 == -1) {
            func_global_asm_80604CBC(gCurrentActorPointer, 0x11A, 0x64U, 1U, 0U, 0x64U, 1.0f, 0);
        } else {
            temp_t3_1065 = M2C_FIELD(sp13C, u16 *, 0x2A);
            var_f18_1071 = (f64) temp_t3_1065;
            if ((s32) temp_t3_1065 < 0) {
                var_f18_1071 += 4294967296.0;
            }
            func_global_asm_80604BE8(temp_v0_1052 & 0xFF, (f32) ((var_f18_1071 / 400.0) + 0.5), 2.0f);
        }
        temp_t4_1099 = M2C_FIELD(sp13C, u16 *, 0x2A);
        var_f4_1106 = (f64) temp_t4_1099;
        if ((s32) temp_t4_1099 < 0) {
            var_f4_1106 += 4294967296.0;
        }
        createLight(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1] + 30.0f, gCurrentActorPointer->position.f[2], 0.0f, M2C_ERROR(/* Unable to find stack arg 0x10 in block */), M2C_ERROR(/* Unable to find stack arg 0x14 in block */), (f32) ((var_f4_1106 / 250.0) * 100.0), 0U, 0xFFU, 0xFFU, 0U);
        gCurrentActorPointer->y_rotation += M2C_FIELD(sp13C, u16 *, 0x2A);
        gCurrentActorPointer->position.f[1] = gCurrentActorPointer->floor;
        goto block_138;
    case 0xA:                                       /* switch 1 */
        temp_f2_1150 = gPlayerPointer->position.f[0] - M2C_FIELD(sp13C, f32 *, 4);
        temp_f0_1154 = gPlayerPointer->position.f[2] - M2C_FIELD(sp13C, f32 *, 0xC);
        temp_f12_1157 = gPlayerPointer->position.f[1] - M2C_FIELD(sp13C, f32 *, 8);
        if (((temp_f0_1154 * temp_f0_1154) + ((temp_f2_1150 * temp_f2_1150) + (temp_f12_1157 * temp_f12_1157))) > 2500.0f) {
            sp7C = (s32) M2C_FIELD(sp13C, u8 *, 0x28);
            if (temp_s0_425->unk132 == 2) {
                sp80 = 1;
            } else {
                sp80 = 0;
            }
            func_global_asm_806891D8(M2C_FIELD(temp_s0_425, s16 *, 0x5A), M2C_FIELD(sp13C, f32 *, 4), M2C_FIELD(sp13C, f32 *, 8), M2C_FIELD(sp13C, f32 *, 0xC), 0, M2C_FIELD(sp13C, f32 *, 0x10), NULL, (Struct807500B4 *) &sp7C);
            deleteActor(gCurrentActorPointer);
            goto block_138;
        }
        break;
    }
    if ((var_a0_460 == 2) || (var_a0_460 == 3)) {
        temp_s0_425->unkEE = temp_s0_425->y_rotation;
        func_global_asm_806651FC(gCurrentActorPointer);
        func_global_asm_80665564(gCurrentActorPointer, 0.0f);
        var_a0_1210 = gCurrentActorPointer->control_state;
        if ((var_a0_1210 == 3) && (gCurrentActorPointer->unk6A & 1) && !(gCurrentActorPointer->unk6C & 1)) {
            gCurrentActorPointer->control_state = 4;
            var_a0_1210 = gCurrentActorPointer->control_state;
        }
        if ((var_a0_1210 == 2) && (gCurrentActorPointer->unk6A & 4)) {
            gCurrentActorPointer->control_state = 4;
        }
        gCurrentActorPointer->unkDC = 0x3FF;
        gCurrentActorPointer->unkDE = 0x3FF;
    } else {
        temp_s0_425->locked_to_pad = 0;
        gCurrentActorPointer->unk6A &= 0xFBF7;
    }
    if ((current_map != MAP_AZTEC) && (current_map != MAP_CASTLE_MUSEUM) && (current_map != MAP_CAVES_LOBBY)) {

    } else if (gCurrentActorPointer->unk58 == ACTOR_BOULDER) {
        if (gCurrentActorPointer->locked_to_pad == 1) {
            gCurrentActorPointer->object_properties_bitfield |= 0x200000;
        } else {
            gCurrentActorPointer->object_properties_bitfield &= 0xFFDFFFFF;
        }
    }
    if (gCurrentActorPointer->control_state != 0x63) {
        func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0x14, 0x14, 1U, 0x64, 0x78U, 0, 1.0f);
    }
    temp_v0_1309 = gCurrentActorPointer->animation_state;
    guScaleF((f32 (*)[4]) &spFC[0], temp_v0_1309->scale[0], temp_v0_1309->scale[1], temp_v0_1309->scale[2]);
    guRotateF((f32 (*)[4]) &spBC[0], M2C_FIELD(sp13C, f32 *, 0x24), 0.0f, 1.0f, 0.0f);
    guMtxCatF((f32 (*)[4]) &spFC[0], (f32 (*)[4]) &spBC[0], (f32 (*)[4]) &spFC[0]);
    guRotateF((f32 (*)[4]) &spBC[0], (f32) (((f64) gCurrentActorPointer->y_rotation / 4095.0) * 360.0), 0.0f, 1.0f, 0.0f);
    guMtxCatF((f32 (*)[4]) &spFC[0], (f32 (*)[4]) &spBC[0], (f32 (*)[4]) &spFC[0]);
    guRotateF((f32 (*)[4]) &spBC[0], (f32) (0.0 - (f64) D_global_asm_807FBC60), 1.0f, 0.0f, 0.0f);
    guMtxCatF((f32 (*)[4]) &spFC[0], (f32 (*)[4]) &spBC[0], (f32 (*)[4]) &spFC[0]);
    guRotateF((f32 (*)[4]) &spBC[0], (M2C_FIELD(sp13C, f32 *, 0x20) + 90.0f) - D_global_asm_807FBC64, 0.0f, 1.0f, 0.0f);
    guMtxCatF((f32 (*)[4]) &spFC[0], (f32 (*)[4]) &spBC[0], (f32 (*)[4]) &spFC[0]);
    temp_s0_1387 = gCurrentActorPointer;
    if (temp_s0_1387->control_state == 3) {
        var_v0_1392 = temp_s0_1387->unkDE;
        if (var_v0_1392 < 0x3E8) {
            guRotateF((f32 (*)[4]) &spBC[0], (f32) -(((f64) temp_s0_1387->unkDC / 4095.0) * 360.0), 0.0f, 1.0f, 0.0f);
            guMtxCatF((f32 (*)[4]) &spFC[0], (f32 (*)[4]) &spBC[0], (f32 (*)[4]) &spFC[0]);
            var_v0_1392 = gCurrentActorPointer->unkDE;
        }
        guRotateF((f32 (*)[4]) &spBC[0], (f32) (90.0 - (((f64) var_v0_1392 / 4095.0) * 360.0)), 1.0f, 0.0f, 0.0f);
        guMtxCatF((f32 (*)[4]) &spFC[0], (f32 (*)[4]) &spBC[0], (f32 (*)[4]) &spFC[0]);
        if (gCurrentActorPointer->unkDE < 0x3E8) {
            guRotateF((f32 (*)[4]) &spBC[0], (f32) (((f64) gCurrentActorPointer->unkDC / 4095.0) * 360.0), 0.0f, 1.0f, 0.0f);
            guMtxCatF((f32 (*)[4]) &spFC[0], (f32 (*)[4]) &spBC[0], (f32 (*)[4]) &spFC[0]);
        }
    }
    guTranslateF((f32 (*)[4]) &spBC[0], temp_s0_1387->position.f[0], temp_s0_1387->position.f[1], temp_s0_1387->position.f[2]);
    guMtxCatF((f32 (*)[4]) &spFC[0], (f32 (*)[4]) &spBC[0], (f32 (*)[4]) &gCurrentActorPointer->unkC);
}
#endif

extern s16 D_global_asm_807502D0;
extern f32 D_global_asm_807502E4;
extern SpriteData *D_global_asm_807503A4[];
extern u8 D_global_asm_807FBB85;
extern u8 D_global_asm_807FBB94;
extern u8 D_global_asm_807FBB95;
extern Actor* D_global_asm_807FBB98;
extern u8 D_global_asm_807FBB9C;
extern f32 D_global_asm_807FBC60;
extern f32 D_global_asm_807FBC64;
extern u8 D_global_asm_807FBDC4;
extern void func_global_asm_8071910C(Struct80717D84 *arg0, s32 arg1);

typedef struct ChunkyGrabbableAAD {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    Actor *unk14;
    u8 pad18[0x1C - 0x18];
    s32 unk1C;
    f32 unk20;
    f32 unk24;
    u8 unk28;
    u8 pad29;
    u16 unk2A;
} ChunkyGrabbableAAD;

/*
void func_global_asm_8069B908(void) {
    ChunkyGrabbableAAD* AAD;
    f32 spFC[4][4];
    f32 spBC[4][4];
    s32 var_v0_3;
    s32 var_v0;
    s32 pad;

    AAD = gCurrentActorPointer->AAD_as_array[0];
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        gCurrentActorPointer->unkFA = 0x270F;
        gCurrentActorPointer->floor = 99999.0f;
        func_global_asm_80665564(gCurrentActorPointer, 0.0f);
        if (func_global_asm_80672BD4(gCurrentActorPointer) != 0) {
            gCurrentActorPointer->noclip_byte = 2;
            gCurrentActorPointer->unk68 |= 1;
            gCurrentActorPointer->control_state = 2;
            gCurrentActorPointer->control_state_progress = 1;
            AAD->unk1C = 0x1E;
        }
        AAD->unk28 = gCurrentActorPointer->unk124->unk0_s32;
        if (AAD->unk28) {
            AAD->unk4 = gCurrentActorPointer->position.x;
            AAD->unk8 = gCurrentActorPointer->position.y;
            AAD->unkC = gCurrentActorPointer->position.z;
            AAD->unk10 = gCurrentActorPointer->animation_state->scale[0] / 0.15;
        }
        if (gCurrentActorPointer->unk124->unk4_s32 - 1 == 0) {
            gCurrentActorPointer->unk132 = 2;
        } else {
            gCurrentActorPointer->unk132 = 1;
        }
        switch (gCurrentActorPointer->unk58) {
            case ACTOR_CANNON_BALL:
                if (isFlagSet(0x9A, FLAG_TYPE_PERMANENT)) {
                    func_global_asm_8068A2FC(gCurrentActorPointer);
                }
                break;
            case ACTOR_BOULDER:
                if ((current_map == MAP_DK_ISLES_SNIDES_ROOM) && (isFlagSet(PERMFLAG_ITEM_CROWN_ISLES_SNIDE, FLAG_TYPE_PERMANENT))) {
                    func_global_asm_8068A2FC(gCurrentActorPointer);
                }
                if (current_map == MAP_AZTEC) {
                    gCurrentActorPointer->unk64 |= 0x400;
                }
                break;
            default:
                break;
        }
        switch (gCurrentActorPointer->unk58) {
            case ACTOR_VASE_OVAL:
            case ACTOR_VASE_DOTS:
            case ACTOR_VASE_TRIANGLE:
            case ACTOR_VASE_PLUS:
                gCurrentActorPointer->unk64 |= 0x420;
                break;
            default:
                break;
        }
    }
    if (D_global_asm_807FBB94 != 0) {
        AAD->unk14 = D_global_asm_807FBB98;
        gCurrentActorPointer->control_state = 1;
        func_global_asm_806791EC(gCurrentActorPointer, 0x8000);
        func_global_asm_8067A170(AAD->unk14, 1);
        gCurrentActorPointer->noclip_byte = 0x2C;
    }
    if (D_global_asm_807FBB95 != 0) {
        gCurrentActorPointer->control_state = 2;
        gCurrentActorPointer->control_state_progress = 0;
        AAD->unk1C = 0x1E;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_806791DC(gCurrentActorPointer, 0x8000);
        if ((current_map == MAP_JAPES) && (func_global_asm_80688E68(gCurrentActorPointer) == 0x17)) {
            func_global_asm_80688F74(gCurrentActorPointer, gCurrentActorPointer->position.x, gCurrentActorPointer->floor, gCurrentActorPointer->position.z);
        }
    }
    if ((current_map == MAP_DK_ISLES_OVERWORLD) && (gCurrentActorPointer->unk58 == ACTOR_BOULDER) && (((gCurrentActorPointer->control_state == 0)) || (gCurrentActorPointer->control_state == 2))) {
        if (gCurrentActorPointer->position.x >= 3242.0) {
            if ((gCurrentActorPointer->position.z >= 252.0) && (gCurrentActorPointer->position.x <= 3842.0) && (gCurrentActorPointer->position.z <= 852.0)) {
                gCurrentActorPointer->control_state = 4;
            }
        }
    }
    if ((D_global_asm_807FBB85 != 0) || (D_global_asm_807FBD70 == 9)) {
        gCurrentActorPointer->control_state = 4;
        func_global_asm_806CF4B8(gCurrentActorPointer);
    }
    if (D_global_asm_807FBB9C != 0) {
        gCurrentActorPointer->control_state = 3;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_806791DC(gCurrentActorPointer, 0x8000);
        gCurrentActorPointer->y_rotation = D_global_asm_807FBB70.unk36;
        gCurrentActorPointer->unkEE = D_global_asm_807FBB70.unk36;
        gCurrentActorPointer->y_velocity = D_global_asm_807FBB70.unk30;
        gCurrentActorPointer->unkB8 = D_global_asm_807FBB70.unk34;
        func_global_asm_8067A170(AAD->unk14, 1);
        if ((gCurrentActorPointer->unk58 == ACTOR_CANNON_BALL) && (current_map == MAP_GALLEON)) {
            gCurrentActorPointer->object_properties_bitfield |= 0x200000;
            AAD->unk0 = D_global_asm_8076A068;
        }
    }
    if (gCurrentActorPointer->unk58 == ACTOR_STEEL_KEG) {
        if (func_global_asm_80672BD4(gCurrentActorPointer) != 0) {
            gCurrentActorPointer->object_properties_bitfield |= 0x400;
        } else {
            gCurrentActorPointer->object_properties_bitfield &= ~0x400;
        }
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    switch (gCurrentActorPointer->unk58) {
        case ACTOR_VASE_OVAL:
        case ACTOR_VASE_DOTS:
        case ACTOR_VASE_TRIANGLE:
        case ACTOR_VASE_PLUS:
            for (var_v0 = 0; var_v0 < D_global_asm_807FBDC4; var_v0++) {
                if (D_global_asm_807FBB70.unk258[var_v0] - 1 == 0) {
                    AAD->unk2A = 0;
                    gCurrentActorPointer->control_state = 5;
                }
            }
            break;
        default:
            break;
    }
    switch (gCurrentActorPointer->control_state) {
    case 0x0:
        gCurrentActorPointer->noclip_byte = 2;
        gCurrentActorPointer->unk64 |= 8;
        gCurrentActorPointer->object_properties_bitfield |= 0x80000000;
        gCurrentActorPointer->unk68 |= 1;
        if (func_global_asm_8069B85C()) {
            gCurrentActorPointer->control_state = 4;
        }
        break;
    case 0x1:
        gCurrentActorPointer->unk68 &= ~1;
        gCurrentActorPointer->unk64 &= ~8;
        gCurrentActorPointer->object_properties_bitfield &= ~0x80000000;
        AAD->unk20 = (AAD->unk14->y_rotation / 4095.0) * 360.0;
        break;
    case 0x2:
        gCurrentActorPointer->unk64 &= ~8;
        gCurrentActorPointer->object_properties_bitfield &= ~0x80000000;
        if (AAD->unk1C) {
            AAD->unk1C--;
        }
        if ((AAD->unk1C == 0) && (gCurrentActorPointer->unk6A & 1)) {
            gCurrentActorPointer->control_state = 0;
        } else if (func_global_asm_80672BD4(gCurrentActorPointer)) {
            AAD->unk1C = 0x1E;
        }
        if ((gCurrentActorPointer->unk6A & 1) && (gCurrentActorPointer->control_state_progress == 0)) {
            if (gCurrentActorPointer->unk58 == ACTOR_STEEL_KEG) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x8B, 0x64U, 0x7F, 0x14U);
                playSoundAtActorPosition(gCurrentActorPointer, 0x97, 0x64U, 0x7F, 0x14U);
            } else {
                playSoundAtActorPosition(gCurrentActorPointer, 0x97, 0xFFU, 0x7F, 0x14U);
            }
            gCurrentActorPointer->control_state_progress += 1;
        }
        gCurrentActorPointer->y_velocity = -200.0f;
        gCurrentActorPointer->unkB8 = 0.0f;
        gCurrentActorPointer->unk68 |= 1;
        if (func_global_asm_8069B85C()) {
            gCurrentActorPointer->control_state = 4;
        }
        break;
    case 0x3:
        gCurrentActorPointer->y_velocity += D_global_asm_807502E4;
        if (gCurrentActorPointer->y_velocity < D_global_asm_807502D0) {
            gCurrentActorPointer->y_velocity = D_global_asm_807502D0;
        }
        AAD->unk24 -= 10.0f;
        var_v0_3 = FALSE;
        if ((gCurrentActorPointer->unk58 == ACTOR_CANNON_BALL) && (current_map == MAP_GALLEON) && ((u32) (D_global_asm_8076A068 - AAD->unk0) >= 0x5BU)) {
            var_v0_3 = TRUE;
        }
        if (
            (var_v0_3) ||
            (gCurrentActorPointer->unkFC) && (!func_global_asm_806725A0(gCurrentActorPointer, gCurrentActorPointer->y_rotation))
        ) {
            gCurrentActorPointer->control_state = 4;
        }
        gCurrentActorPointer->unk68 &= ~1;
        gCurrentActorPointer->unk64 &= ~8;
        gCurrentActorPointer->object_properties_bitfield &= ~0x80000000;
        break;
    case 0x4:
        if ((gCurrentActorPointer->unk58 == ACTOR_BOULDER) && (AAD->unk28 == 0)) {
            switch (func_global_asm_80688E68(gCurrentActorPointer)) {
            case 23:
                if (!isFlagSet(0x19, FLAG_TYPE_PERMANENT)) {
                    func_global_asm_806A5DF0(0x2D, gCurrentActorPointer->position.x, gCurrentActorPointer->position.y + 10.0f, gCurrentActorPointer->position.z, 0, 2U, 0x19, 0);
                    playSong(MUSIC_20_OH_BANANA, 1.0f);
                }
                break;
            case 6:
                if (!isFlagSet(0x1D, FLAG_TYPE_PERMANENT)) {
                    func_global_asm_806A5DF0(0x6E, gCurrentActorPointer->position.x, gCurrentActorPointer->position.y + 10.0f, gCurrentActorPointer->position.z, 0, 2U, 0x1D, 0);
                }
                break;
            }
        }
        playSoundAtActorPosition(gCurrentActorPointer, 0x162, 0xFFU, 0x7F, 0x1EU);
        if (AAD->unk28 == 0) {
            deleteActor(gCurrentActorPointer);
        }
        if (D_global_asm_807FBB70.unk0 == 0) {
            f32 spAC;
            f32 temp_f20;
            f32 spA4;
            SpriteData *sp9C[] = { &D_global_asm_807212C8, &D_global_asm_807212B0 };
            s32 sp70;

            for (sp70 = 0; sp70 < 8; sp70++) {
                spAC = (((rand() >> 0xF) % 8191) / 200.0) - 20.0;
                temp_f20 = (((rand() >> 0xF) % 8191) / 200.0) - 20.0;
                spA4 = (((rand() >> 0xF) % 8191) / 200.0) - 20.0;
                func_global_asm_8071496C(sp70 * 2);
                func_global_asm_807149B8(1);
                if (sp70 == 0) {
                    func_global_asm_80714950(0x100FA);
                    func_global_asm_8071498C(func_global_asm_8071A8B0);
                } else {
                    func_global_asm_8071498C(func_global_asm_80717D4C);
                    func_global_asm_80714950(-0x96 - ((s32) (rand() >> 0xF) % 50));
                }
                drawSpriteAtPosition(&D_global_asm_80720340, 1.6f, gCurrentActorPointer->position.x + spAC, gCurrentActorPointer->position.y + temp_f20, gCurrentActorPointer->position.z + spA4);
                if (gCurrentActorPointer->unk58 == ACTOR_BOULDER) {
                    spAC = (2.0f * func_global_asm_806119FC()) - 1.0f;
                    temp_f20 = (2.0f * func_global_asm_806119FC()) - 1.0f;
                    spA4 = (2.0f * func_global_asm_806119FC()) - 1.0f;
                    spAC *= 30.0f;
                    temp_f20 *= 30.0f;
                    temp_f20 += 30.0f;
                    spA4 *= 30.0f;
                    func_global_asm_807149B8(1);
                    func_global_asm_807149FC(0x3C);
                    func_global_asm_8071498C(&func_global_asm_8071910C);
                    func_global_asm_80714998(2U);
                    func_global_asm_80714950(2);
                    drawSpriteAtPosition(
                        sp9C[(rand() >> 0xF) % 2],
                        (func_global_asm_806119FC() * 0.5) + 0.2,
                        gCurrentActorPointer->position.x + spAC,
                        gCurrentActorPointer->position.y + temp_f20,
                        gCurrentActorPointer->position.z + spA4);
                }
            }
            func_global_asm_8061F0B0(gPlayerPointer->PaaD->unk104, 0x14, 0xF);
        }
        if (AAD->unk28 != 0) {
            gCurrentActorPointer->control_state = 0xA;
            gCurrentActorPointer->unk138 = 0;
            gCurrentActorPointer->noclip_byte = 1;
            gCurrentActorPointer->object_properties_bitfield &= ~4;
        }
        break;
    case 0x5:
        gCurrentActorPointer->unk64 &= ~8;
        gCurrentActorPointer->object_properties_bitfield &= ~0x80000000;
        gCurrentActorPointer->unk68 &= ~1;
        AAD->unk2A += 2;
        if (AAD->unk2A >= 0xFB) {
            AAD->unk2A = 0xFAU;
        }
        if (gCurrentActorPointer->unk6E[0] == -1) {
            func_global_asm_80604CBC(gCurrentActorPointer, 0x11A, 0x64U, 1, 0U, 0x64U, 1.0f, 0);
        } else {
            func_global_asm_80604BE8(gCurrentActorPointer->unk6E[0], (f32) ((AAD->unk2A / 400.0) + 0.5), 2.0f);
        }
        createLight(
            gCurrentActorPointer->position.x,
            gCurrentActorPointer->position.y + 30.0f,
            gCurrentActorPointer->position.z, 0.0f,
            0, 0.0f, (f32) ((AAD->unk2A / 250.0) * 100.0),
            0U, 0xFFU, 0xFFU, 0U);
        gCurrentActorPointer->y_rotation += AAD->unk2A;
        gCurrentActorPointer->position.y = gCurrentActorPointer->floor;
        break;
    case 0xA: {
        s32 pad[5];
        s32 sp7C[2];
        if ((SQ(gPlayerPointer->position.z - AAD->unkC) + (SQ(gPlayerPointer->position.x - AAD->unk4) + SQ(gPlayerPointer->position.y - AAD->unk8))) > 2500.0f) {
            sp7C[0] = AAD->unk28;
            if (gCurrentActorPointer->unk132 == 2) {
                sp7C[1] = 1;
            } else {
                sp7C[1] = 0;
            }
            func_global_asm_806891D8(
                gCurrentActorPointer->unk58,
                AAD->unk4, AAD->unk8, AAD->unkC,
                0, AAD->unk10, NULL,
                sp7C);
            deleteActor(gCurrentActorPointer);
            break;
        }
        break;
    }
    case 0x63:
        break;
    }
    if ((gCurrentActorPointer->control_state == 2) || (gCurrentActorPointer->control_state == 3)) {
        gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
        func_global_asm_806651FC(gCurrentActorPointer);
        func_global_asm_80665564(gCurrentActorPointer, 0.0f);
        if ((gCurrentActorPointer->control_state == 3) && (gCurrentActorPointer->unk6A & 1) && !(gCurrentActorPointer->unk6C & 1)) {
            gCurrentActorPointer->control_state = 4;
        }
        if ((gCurrentActorPointer->control_state == 2) && (gCurrentActorPointer->unk6A & 4)) {
            gCurrentActorPointer->control_state = 4;
        }
        gCurrentActorPointer->unkDC = 0x3FF;
        gCurrentActorPointer->unkDE = 0x3FF;
    } else {
        gCurrentActorPointer->locked_to_pad = 0;
        gCurrentActorPointer->unk6A &= ~0x408;
    }
    switch (current_map) {
        default:
            break;
        case MAP_AZTEC:
        case MAP_CASTLE_MUSEUM:
        case MAP_CAVES_LOBBY:
            if (gCurrentActorPointer->unk58 == ACTOR_BOULDER) {
                if (gCurrentActorPointer->locked_to_pad == 1U) {
                    gCurrentActorPointer->object_properties_bitfield |= 0x200000;
                } else {
                    gCurrentActorPointer->object_properties_bitfield &= ~0x200000;
                }
            }
            break;
    }
    if (gCurrentActorPointer->control_state != 0x63) {
        func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0x14, 0x14U, 1, 0x64, 0x78, 0, 1.0f);
    }
    guScaleF(spFC, gCurrentActorPointer->animation_state->scale[0], gCurrentActorPointer->animation_state->scale[1], gCurrentActorPointer->animation_state->scale[2]);
    guRotateF(spBC, AAD->unk24, 0.0f, 1.0f, 0.0f);
    guMtxCatF(spFC, spBC, spFC);
    guRotateF(spBC, (gCurrentActorPointer->y_rotation / 4095.0) * 360.0, 0.0f, 1.0f, 0.0f);
    guMtxCatF(spFC, spBC, spFC);
    guRotateF(spBC, 0.0 - D_global_asm_807FBC60, 1.0f, 0.0f, 0.0f);
    guMtxCatF(spFC, spBC, spFC);
    guRotateF(spBC, (AAD->unk20 + 90.0f) - D_global_asm_807FBC64, 0.0f, 1.0f, 0.0f);
    guMtxCatF(spFC, spBC, spFC);
    if (gCurrentActorPointer->control_state == 3) {
        if (gCurrentActorPointer->unkDE < 0x3E8) {
            guRotateF(spBC, -((gCurrentActorPointer->unkDC / 4095.0) * 360.0), 0.0f, 1.0f, 0.0f);
            guMtxCatF(spFC, spBC, spFC);
        }
        guRotateF(spBC, 90.0 - ((gCurrentActorPointer->unkDE / 4095.0) * 360.0), 1.0f, 0.0f, 0.0f);
        guMtxCatF(spFC, spBC, spFC);
        if (gCurrentActorPointer->unkDE < 0x3E8) {
            guRotateF(spBC, (gCurrentActorPointer->unkDC / 4095.0) * 360.0, 0.0f, 1.0f, 0.0f);
            guMtxCatF(spFC, spBC, spFC);
        }
    }
    guTranslateF(spBC, gCurrentActorPointer->position.x, gCurrentActorPointer->position.y, gCurrentActorPointer->position.z);
    guMtxCatF(spFC, spBC, &gCurrentActorPointer->unkC);
}
*/

void func_global_asm_8069B908();

void func_global_asm_8069CD9C(void) {
    f32 dz, dx, dy;
    f32 phi_f0;

    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        phi_f0 = (gCurrentActorPointer->animation_state->scale_x / 0.15);
        phi_f0 -= 1.0;
        if (phi_f0 < 0.0) {
            phi_f0 = 0.0f;
        }
        gCurrentActorPointer->unk130 = 80 * phi_f0;
        gCurrentActorPointer->unk131 = 80 * phi_f0;
        gCurrentActorPointer->draw_distance = 700;
    }
    dz = gCurrentActorPointer->z_position - character_change_array->look_at_eye_z;
    dx = gCurrentActorPointer->x_position - character_change_array->look_at_eye_x;
    dy = gCurrentActorPointer->y_position - character_change_array->look_at_eye_y;
    if ((SQ(dz) + (SQ(dx) + SQ(dy))) < 18000.0) {
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
    } else {
        gCurrentActorPointer->object_properties_bitfield &= ~0x400;
    }
    func_global_asm_8069B908();
}

// Apple Code
void func_global_asm_8069CF54(void) {
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk130 = 0x3C;
        gCurrentActorPointer->unk131 = 0x3C;
        func_global_asm_80689114(0x83, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0, 1.0f, gCurrentActorPointer);
    }
    func_global_asm_8069B908();
    if ((!(gCurrentActorPointer->object_properties_bitfield & 0x10)) && (gCurrentActorPointer->unk124->unk8_s32 == 1) && isFlagSet(PERMFLAG_ITEM_GB_FUNGI_APPLE, FLAG_TYPE_PERMANENT)) {
        gCurrentActorPointer->unk132 = 4;
    }
}

void func_global_asm_8069D018(void) {
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->draw_distance = 700;
    }
    func_global_asm_8069B908();
}

void func_global_asm_8069D058(void) {
    func_global_asm_8069D018();
}

void func_global_asm_8069D078(void) {
    func_global_asm_8069D018();
}

void func_global_asm_8069D098(void) {
    func_global_asm_8069D018();
}

void func_global_asm_8069D0B8(void) {
    func_global_asm_8069D018();
}

void func_global_asm_8069D0D8(void) {
    func_global_asm_8069B908();
}

extern s16 D_global_asm_80744490;

// TODO: Put in aaD union
typedef struct {
    void* unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 unk9;
    u8 unkA;
} GlobalASMStruct_8069D0F8;

void func_global_asm_8069D0F8(u8 arg0, s16 arg1, s16 arg2, char *arg3, u16 arg4, u16 arg5, u8 arg6, u8 arg7) {
    GlobalASMStruct_8069D0F8 *temp_s0;

    if (spawnActor(ACTOR_TEXT_OVERLAY, 0)) {
        temp_s0 = gLastSpawnedActor->additional_actor_data;
        if (arg0 & 0x80) {
            temp_s0->unkA = func_global_asm_806FDB8C(arg0 & 0xff7f, arg3, 2, 160.0f, arg2, 0.0f);
            gLastSpawnedActor->unkEE = 1;
            gLastSpawnedActor->y_position = arg2;
            return;
        }
        if (arg1 == 0) {
            gLastSpawnedActor->x_position = (D_global_asm_80744490 - getCenterOfString(arg0, arg3)) * 2;
        } else {
            gLastSpawnedActor->x_position = arg1 * 4;
        }
        gLastSpawnedActor->y_position = arg2 * 4;
        gLastSpawnedActor->z_position = arg0;
        gLastSpawnedActor->unk16A = 0xFF;
        gLastSpawnedActor->unk16B = 0xFF;
        gLastSpawnedActor->unk16C = 0xFF;
        temp_s0->unk0 = malloc(strlen(arg3) + 1);
        _strcpy(temp_s0->unk0, arg3);
        temp_s0->unk4 = arg4;
        temp_s0->unk6 = arg5;
        temp_s0->unk8 = arg6;
        temp_s0->unk9 = arg7;
    }
}

void func_global_asm_8069D2AC(u8 arg0, s16 arg1, s16 arg2, char *arg3, u16 arg4, u16 arg5, u8 arg6, u8 arg7) {
    if ((cc_number_of_players < 2)
        && !gameIsInMainMenuMode()
        && !gameIsInDKTVMode()
        && (gameIsInAdventureMode() || gameIsInDKTheatreMode())) {
        func_global_asm_8069D0F8(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
}

Gfx *func_global_asm_8069D358(Gfx *dl, Actor *arg1, s16 xOffset, f32 scale) {
    Mtx *spA4;
    f32 sp64[4][4];
    f32 sp24[4][4];

    spA4 = malloc(sizeof(Mtx));
    func_global_asm_8061134C(spA4);
    guScaleF(sp64, scale, scale, 1.0f);
    guTranslateF(sp24, arg1->x_position + (2.0 * xOffset), arg1->y_position, 0.0f);
    guMtxCatF(sp64, sp24, sp64);
    guMtxF2L(sp64, spA4);
    gSPMatrix(dl++, spA4, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    return dl;
}

// Displaylist stuff
#if 1 // NMDRAFT func_global_asm_8069D424
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_9DD70/func_global_asm_8069D424.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK func_global_asm_80717404;

Gfx *func_global_asm_8069D424(Gfx *dl, Actor *arg1) {
    void *sp5C;
    u8 sp57;
    u8 sp56;
    s16 sp54;
    s16 sp4A;
    f64 sp30;
    s32 sp2C;
    Gfx *temp_s0_257;
    Gfx *temp_s0_26;
    Gfx *var_s0_71;
    f32 temp_f12_87;
    f32 temp_f4_22;
    f64 temp_f0_112;
    f64 var_f16_100;
    f64 var_f2_119;
    s16 temp_v0_229;
    s16 temp_v0_276;
    s16 var_a2_207;
    s16 var_a3_210;
    s32 var_t9_50;
    u8 temp_a2_69;
    u8 temp_t8_94;
    u8 var_t0_199;

    sp57 = 3;
    sp5C = arg1->AAD_as_array[0];
    temp_f4_22 = arg1->position.f[2];
    temp_s0_26 = dl + 8;
    if (M2C_ERROR(/* cfc1 */) & 0x78) {
        if (!(M2C_ERROR(/* cfc1 */) & 0x78)) {
            var_t9_50 = (s32) (temp_f4_22 - 2.1474836e9f) | 0x80000000;
        } else {
            goto block_3;
        }
    } else {
        var_t9_50 = (s32) temp_f4_22;
        if (var_t9_50 < 0) {
block_3:
            var_t9_50 = -1;
        }
    }
    sp56 = (u8) var_t9_50;
    dl->words.w1 = (u32) &D_1000118;
    dl->words.w0 = 0xDE000000;
    M2C_FIELD(dl, s32 *, 8) = 0xFC119623;
    temp_s0_26->words.w1 = 0xFF2FFFFF;
    temp_a2_69 = arg1->control_state_progress;
    var_s0_71 = temp_s0_26 + 8;
    if (temp_a2_69 != 0) {
        if (temp_a2_69 == 2) {
            func_global_asm_807040D0((u16) (s16) ((arg1->unk15F * 3) + 0x4000));
        } else {
            goto block_15;
        }
    } else {
        temp_f12_87 = arg1->position.f[2];
        if (temp_f12_87 == 1.0f) {
            temp_t8_94 = arg1->unk15F;
            var_f16_100 = (f64) temp_t8_94;
            if ((s32) temp_t8_94 < 0) {
                var_f16_100 += 4294967296.0;
            }
            temp_f0_112 = var_f16_100 * 0.0078125;
            if (temp_f0_112 > 1.0) {
                var_f2_119 = 1.0;
            } else {
                var_f2_119 = temp_f0_112;
            }
            sp30 = var_f2_119;
            sp4A = (s16) (s32) (((f64) getCenterOfString((s16) (s32) temp_f12_87, *sp5C) * (var_f2_119 * 0.9)) + ((f64) arg1->position.f[0] * 0.25));
            func_global_asm_807149B8(1U);
            func_global_asm_8071498C(&func_global_asm_80717404);
            func_global_asm_80714950(0xA);
            func_global_asm_8071495C();
            drawSpriteAtPosition(D_global_asm_8074E880[(s32) ((s32) (rand() >> 0xF) % 1000) % 3], 1.0f, (f32) sp4A, (f32) (((f64) arg1->position.f[1] * 0.25) + 12.0), -5.0f);
        }
block_15:
        func_global_asm_807040D0((u16) (s16) (arg1->unk15F * 3));
    }
    var_t0_199 = sp56;
    var_a2_207 = (s16) (s32) arg1->position.f[0];
    var_a3_210 = (s16) (s32) arg1->position.f[1];
    switch (var_t0_199) {                           /* irregular */
    case 1:
        sp2C = (s32) var_t0_199;
        temp_v0_229 = getCenterOfString((s16) (s32) arg1->position.f[2], *sp5C);
        sp54 = temp_v0_229;
        sp57 = 0x13;
        var_s0_71 = func_global_asm_8069D358(var_s0_71, arg1, temp_v0_229, 0.8f);
        sp57 &= 0xFFFE;
        var_a2_207 = sp54 * -2;
        var_a3_210 = 0;
        break;
    case 6:
        sp57 = 0x23;
        temp_s0_257 = var_s0_71 + 8;
        var_s0_71->words.w1 = 0x100000;
        M2C_FIELD(temp_s0_26, s32 *, 8) = 0xE3000A01;
        M2C_FIELD(var_s0_71, s32 *, 8) = 0xE200001C;
        temp_s0_257->words.w1 = 0x0C184240;
        var_s0_71 = temp_s0_257 + 8;
        break;
    case 0:
        sp56 = 6;
        temp_v0_276 = getCenterOfString(6, *sp5C);
        sp54 = temp_v0_276;
        arg1->position.f[0] = (f32) ((D_global_asm_80744490 - temp_v0_276) * 2);
        var_s0_71 = func_global_asm_8069D358(var_s0_71, arg1, temp_v0_276, 0.8f);
        sp57 = 0;
        var_a2_207 = sp54 * -2;
        var_a3_210 = 0;
        var_t0_199 = sp56;
        break;
    case 10:
        sp56 = 6;
        var_s0_71 = func_global_asm_8069D358(var_s0_71, arg1, 0, 0.8f);
        sp57 = 0;
        var_a2_207 = 0;
        var_a3_210 = 0;
        var_t0_199 = 6;
        break;
    }
    var_s0_71->words.w0 = 0xFA000000;
    var_s0_71->words.w1 = (arg1->unk16A << 0x18) | (arg1->unk16B << 0x10) | (arg1->unk16C << 8) | arg1->unk15F;
    return printStyledText(var_s0_71 + 8, (s16) var_t0_199, var_a2_207, var_a3_210, *sp5C, (u32) sp57);
}
#endif

typedef struct {
    u8 unk0[0xA - 0x0];
    u8 unkA;
} AAD_global_asm_8069D930;

Gfx *func_global_asm_8069D930(Gfx *dl, Actor *arg1) {
    AAD_global_asm_8069D930 *aaD;

    aaD = arg1->additional_actor_data;
    gSPDisplayList(dl++, &D_1000118);
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPSetCombineMode(dl++, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    if (arg1->unk168++ < 0x64) {
        dl = func_global_asm_806FE078(dl, aaD->unkA, 2, 160.0f, arg1->y_position, 0.0f, 1.0f);
    } else {
        dl = func_global_asm_806FE078(dl, aaD->unkA, 1, 160.0f, arg1->y_position, 0.0f, 1.0f);
    }
    return dl;
}

typedef struct {
    void *unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 unk9;
} AAD_global_asm_8069DA54;

void func_global_asm_8069DA54(void) {
    AAD_global_asm_8069DA54 *aaD;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (gCurrentActorPointer->unkEE != 0) {
        addActorToTextOverlayRenderArray(func_global_asm_8069D930, gCurrentActorPointer, 3);
        return;
    }
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk168 = aaD->unk4;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0:
            if (gCurrentActorPointer->unk168 != 0) {
                gCurrentActorPointer->unk168--;
            } else {
                gCurrentActorPointer->control_state = 1;
            }
            break;
        case 1:
            if (gCurrentActorPointer->control_state_progress != 3) {
                addActorToTextOverlayRenderArray(func_global_asm_8069D424, gCurrentActorPointer, 3);
            }
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    if ((0xFF - aaD->unk8) >= gCurrentActorPointer->unk15F) {
                        gCurrentActorPointer->unk15F = gCurrentActorPointer->unk15F + aaD->unk8;
                    } else {
                        gCurrentActorPointer->unk15F = 0xFF;
                        gCurrentActorPointer->control_state_progress++;
                        gCurrentActorPointer->unk168 = aaD->unk6;
                    }
                    break;
                case 1:
                    if (gCurrentActorPointer->unk168 != 0) {
                        gCurrentActorPointer->unk168--;
                    } else {
                        gCurrentActorPointer->control_state_progress++;
                    }
                    break;
                case 2:
                    if (gCurrentActorPointer->unk15F >= aaD->unk9) {
                        gCurrentActorPointer->unk15F -= aaD->unk9;
                    } else {
                        gCurrentActorPointer->control_state_progress++;
                        gCurrentActorPointer->unk15F = 0;
                    }
                    break;
                case 3:
                    free(aaD->unk0);
                    deleteActor(gCurrentActorPointer);
                    break;
            }
            break;
    }
}

void func_global_asm_8069DC10(s32 *arg0, s32 *arg1, u8 arg2);

void func_global_asm_8069DC10(s32 *arg0, s32 *arg1, u8 arg2) {
    s16 i;
    s16 j;

    for (i = 0; i < 0x20; i++) {
        for (j = 0; j < arg2; j++) {
            *arg0++ = arg1[j + (i * arg2)];
        }
    }
}

void *func_global_asm_8069DC80(u8 arg0, void *arg1, u8 arg2, u8 arg3, u8 arg4) {
    void *sp24;

    sp24 = func_global_asm_806FBB9C(arg0 + arg3);
    if (arg1) {
        func_global_asm_8061134C(arg1);
    }
    arg1 = malloc(arg4 << 7);
    func_global_asm_8069DC10(arg1, sp24, arg4);
    func_global_asm_8068842C(gCurrentActorPointer, arg2, -1);
    func_global_asm_80688370(gCurrentActorPointer, arg2, 0);
    func_global_asm_80688320(gCurrentActorPointer, arg2, 0, arg1);
    return arg1;
}

extern s16 D_global_asm_807FC930[];

// TODO: Add to aaD union
typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
} AAD_global_asm_8069DD40;

void func_global_asm_8069DD40(void) {
    s32 pad[3]; // TODO: Can we get rid of this somehow?
    AAD_global_asm_8069DD40 *temp_s1;
    u16 temp_s0;
    s32 levelIndex;

    temp_s1 = gCurrentActorPointer->additional_actor_data;
    if (((gCurrentActorPointer->object_properties_bitfield & 0x10) == 0) || (extra_player_info_pointer->unk1F0 & 0x20000)) {
        levelIndex = getLevelIndex(current_map, FALSE);
        if (levelIndex >= 8) {
            levelIndex = 0;
        }
        temp_s0 = D_global_asm_807FC930[levelIndex];
        temp_s1->unk0 = func_global_asm_8069DC80(0x21, temp_s1->unk0, 0, (temp_s0 / 100), 0x20);
        temp_s1->unk4 = func_global_asm_8069DC80(0x21, temp_s1->unk4, 1, ((temp_s0 % 100) / 10), 0x20);
        temp_s1->unk8 = func_global_asm_8069DC80(0x21, temp_s1->unk8, 2, (temp_s0 % 10), 0x20);
        gCurrentActorPointer->unk16A = 0xFF;
        gCurrentActorPointer->unk16B = 0xFF;
        gCurrentActorPointer->unk16C = 0xFF;
        gCurrentActorPointer->object_properties_bitfield |= 0x800000;
        extra_player_info_pointer->unk1F0 &= ~0x20000;
        if (temp_s0 >= D_global_asm_807446C0[levelIndex]) {
            gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
            gCurrentActorPointer->shadow_opacity = 0;
            gCurrentActorPointer->noclip_byte = 1;
            func_global_asm_8063DA40(8, 2);
            func_global_asm_8063DA40(9, 0xA);
            func_global_asm_8063DA40(0xA, 0xA);
            func_global_asm_8063DA40(0xB, 0xA);
            func_global_asm_8063DA40(0xD, 0xA);
            func_global_asm_8063DA40(0xC, 0xA);
        }
    }
    renderActor(gCurrentActorPointer, 0);
}

// TODO: Add to aaD union
typedef struct {
    void *unk0;
    void *unk4;
} AAD_global_asm_8069DF58;

void func_global_asm_8069DF58(void) {
    AAD_global_asm_8069DF58 *aaD;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        aaD->unk0 = func_global_asm_8069DC80(0x14, aaD->unk0, 0, (gCurrentActorPointer->control_state_progress / 10), 0x10);
        aaD->unk4 = func_global_asm_8069DC80(0x14, aaD->unk4, 1, (gCurrentActorPointer->control_state_progress % 10), 0x10);
    }
    renderActor(gCurrentActorPointer, 0);
}

void func_global_asm_8069E018(void) {
    renderActor(gCurrentActorPointer, 0);
}

void func_global_asm_8069E040(void) {
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        playActorAnimation(gCurrentActorPointer, 0x299);
    }
    renderActor(gCurrentActorPointer, 0);
}

void func_global_asm_8069E088(void) {
    s16 textIndex;

    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        func_global_asm_80613C48(gCurrentActorPointer, 0x5ED, 0, 0);
    }
    gCurrentActorPointer->unk15E = 0x14;
    if (gCurrentActorPointer->control_state < 0x1E) {
        gCurrentActorPointer->control_state++;
    }
    if (gCurrentActorPointer->control_state == 0x1E) {
        textIndex = 0;
        gCurrentActorPointer->control_state = 0x64;
        func_global_asm_8070E8DC(1);
        if (!isFlagSet(PERMFLAG_FTT_WRINKLY, FLAG_TYPE_PERMANENT)) { // Wrinkly FTT
            setFlag(PERMFLAG_FTT_WRINKLY, TRUE, FLAG_TYPE_PERMANENT);
        } else {
            textIndex = (func_global_asm_80600530() * 5) + D_global_asm_807F6951 + 1;
        }
        loadText(gCurrentActorPointer, 0x29, textIndex);
    }
    if (D_global_asm_807F6950 != 0) {
        deleteActor(gCurrentActorPointer);
    }
    gCurrentActorPointer->animation_state->scale_x = 0.0f;
    gCurrentActorPointer->animation_state->scale_y = 0.0f;
    gCurrentActorPointer->animation_state->scale_z = 0.0f;
    renderActor(gCurrentActorPointer, 0);
}
