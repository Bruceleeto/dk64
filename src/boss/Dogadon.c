#include "common.h"

static const s32 D_boss_800362F0[] = {
    0x09000102,
    0x03040506,
    0x07080000,
};

static const s32 D_boss_800362FC[] = {
    0x274F4B00,
    0x0346042A,
    0x48964350,
};

static const s32 D_boss_80036308[] = {
    0x41024F46,
    0x044B0003,
    0x46042A48,
    0x78434B00,
    0x03500000,
};

static const s32 D_boss_8003631C[] = {
    0x41024F46,
    0x044B0003,
    0x46044B00,
    0x0346042A,
    0x4864434B,
    0x00035000,
};

static const s32 D_boss_80036334[] = {
    0x274F4B00,
    0x0346042A,
    0x48964350,
};

static const s32 D_boss_80036340[] = {
    0x41024F46,
    0x044B0003,
    0x46042A29,
    0x4878434B,
    0x00035000,
};

static const s32 D_boss_80036354[] = {
    0x41024604,
    0x4B000346,
    0x044B0003,
    0x46044B00,
    0x035F0411,
    0x4F282A48,
    0xBE295500,
    0x50294864,
    0x434B0003,
    0x46044B00,
    0x0346044B,
    0x00034604,
    0x4B000350,
};

static const s32 D_boss_80036388[] = {
    0x41022C11,
    0x2B114850,
    0x114F434B,
    0x00034604,
    0x2A485050,
};

static const s32 D_boss_8003639C[] = {
    0x43410155,
    0xFFFF0000,
};

// .data
static void *D_boss_80035A20[] = {
    D_boss_800362FC,
    D_boss_80036308,
    D_boss_8003631C,
    NULL,
    NULL,
};

static void *D_boss_80035A34[] = {
    D_boss_80036334,
    D_boss_80036340,
    D_boss_80036354,
    D_boss_80036388,
    D_boss_8003639C,
};

s32 func_global_asm_80725BA4(s16, s16, s32);

void func_boss_8002A240(void) {
    Actor17C *temp_s0;
    f32 temp_f10;
    s32 temp_t9;
    s32 temp_t1;

    temp_s0 = gCurrentActorPointer->unk17C;
    if (temp_s0->unk4 != 0) {
        temp_s0->unk4--;
        temp_t1 = temp_s0->unk8;
        temp_t9 = (temp_t1 - (temp_t1 ^ 0)) - 0x400;
        temp_f10 = func_global_asm_80612794(((temp_s0->unk4 / 10.0) * temp_t9) + (temp_t1 + 0x400)) * 20.0;
        gCurrentActorPointer->x_position += temp_f10 * func_global_asm_80612794(temp_s0->unk6);
        gCurrentActorPointer->z_position += temp_f10 * func_global_asm_80612790(temp_s0->unk6);
        if (temp_s0->unk4 == 0) {
            temp_s0->unk8 += 0x400;
        }
    } else if (RandChance(0.06)) {
        temp_s0->unk4 = 0xA;
    }
    gCurrentActorPointer->y_position += 8.0 * func_global_asm_80612794(((u32) object_timer) * 200.0);
}

void func_boss_8002A41C(u8 arg0) {
    s32 pad;
    Actor *temp_v0;
    void *sp2C;

    switch (arg0) {
        case 0:
            temp_v0 = func_global_asm_8067ADB4(0x61); // TNT Barrel Spawner (Dogadon)
            if (temp_v0) {
                func_global_asm_8067AB20(gCurrentActorPointer, temp_v0, 0x1000000, 1, &sp2C, 0);
                return;
            }
            return;
        case 1:
            temp_v0 = func_global_asm_8067ADB4(0x60); // Hunky Chunky Barrel (Dogadon)
            if (temp_v0) {
                func_global_asm_8067AB20(gCurrentActorPointer, temp_v0, 0x1000000, 1, &sp2C, 0);
            }
            temp_v0 = func_global_asm_8067ADB4(0x61); // TNT Barrel Spawner (Dogadon)
            if (temp_v0) {
                func_global_asm_8067AB20(gCurrentActorPointer, temp_v0, 0x1000000, 3, &sp2C, 0);
                return;
            }
            break;
        case 2:
            temp_v0 = func_global_asm_8067ADB4(0x60); // Hunky Chunky Barrel (Dogadon)
            if (temp_v0) {
                func_global_asm_8067AB20(gCurrentActorPointer, temp_v0, 0x1000000, 1, &sp2C, 0);
            }
            temp_v0 = func_global_asm_8067ADB4(0x61); // TNT Barrel Spawner (Dogadon)
            if (temp_v0) {
                func_global_asm_8067AB20(gCurrentActorPointer, temp_v0, 0x1000000, 2, &sp2C, 0);
            }
            break;
    }
}

void func_boss_8002A55C(u8 arg0, f32 arg1) {
    if (!(arg0 & object_timer)) {
        func_global_asm_807149B8(1);
        changeActorColor(0xFF, 0xD7, 0x58, 0xFF);
        func_global_asm_80714C08(&D_global_asm_80720120, arg1, gCurrentActorPointer, 1, 0);
    }
}

void func_boss_8002A5CC(void) {
    f32 x, y, z;
    s16 i;

    getBonePosition(gCurrentActorPointer, 1, &x, &y, &z);
    x += RandClamp(80) - 40;
    y += RandClamp(100) + 50;
    z += RandClamp(80) - 40;
    func_global_asm_807149B8(1);
    func_global_asm_8071498C(func_global_asm_8071EDEC);
    func_global_asm_80714950((s32)gCurrentActorPointer);
    changeActorColor(0xFF, 0xD7, 0x58, 0xFF);
    drawSpriteAtPosition(&D_global_asm_80720120, 1.5f, x, y, z);
    for (i = 0; i < 4; i++) {
        func_global_asm_80714998(2);
        func_global_asm_8071498C(func_global_asm_8071720C);
        func_global_asm_807149B8(1);
        func_global_asm_80714C08(
            D_global_asm_8074E880[RandClamp(1000) % 3],
            1.5f,
            gCurrentActorPointer,
            (RandClamp(32767) % 22) + 2,
            0
        );
    }
}

void func_boss_8002A8B8(s32 arg0) {
    if (func_global_asm_80725BA4(gPlayerPointer->x_position, gPlayerPointer->z_position, arg0) == 0) {
        gPlayerPointer->x_position = gPlayerPointer->unk88;
        gPlayerPointer->z_position = gPlayerPointer->unk90;
    }
}

// Jumptable, huge
#if 1 // NMDRAFT func_boss_8002A92C
#pragma GLOBAL_ASM("asm/nonmatchings/boss/Dogadon/func_boss_8002A92C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_boss_80027BA8(void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_global_asm_806D0468(Actor *, M2C_UNK); /* extern */
M2C_UNK func_global_asm_80729EB0(M2C_UNK, f32, f32, M2C_UNK); /* extern */
M2C_UNK func_global_asm_8072A450();                 /* extern */
M2C_UNK func_global_asm_80737924(s32);              /* extern */
extern f32 D_807502FC;
extern f32 D_global_asm_807502E8;
extern ALBank *D_global_asm_8076D1F8;

void func_boss_8002A92C(void) {
    void *sp88;
    void *sp84;
    f32 sp80;
    u8 sp7F;
    u8 sp7E;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    s16 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    s32 sp54;
    Actor *temp_s0_1546;
    Actor *temp_s0_1646;
    Actor *temp_s0_1923;
    Actor *temp_s0_746;
    Actor *temp_s0_776;
    Struct807FDC90 *var_v1_821;
    Struct807FDCA0_unk14 *temp_v0_1844;
    Struct807FDCA0_unk14 *temp_v0_939;
    enum map_e temp_v0_966;
    f32 temp_f0_1902;
    f32 temp_f0_2030;
    f32 var_f0_1042;
    f32 var_f0_1565;
    f32 var_f0_1925;
    f32 var_f2_1041;
    f32 var_f2_1563;
    s16 temp_v0_1524;
    s16 temp_v1_300;
    s16 var_v0_1924;
    s16 var_v0_826;
    s32 temp_a0_610;
    s32 temp_s0_1269;
    s32 temp_s0_512;
    s32 temp_v0_439;
    s32 temp_v1_598;
    s32 var_v0_219;
    s32 var_v0_723;
    u8 temp_t0_438;
    u8 temp_t1_955;
    u8 temp_t2_1773;
    u8 temp_t2_749;
    u8 temp_t2_897;
    u8 temp_t3_1647;
    u8 temp_t8_1232;
    u8 temp_v0_1091;
    u8 temp_v0_1131;
    u8 temp_v0_1399;
    u8 temp_v0_1496;
    u8 temp_v0_1547;
    u8 temp_v0_1657;
    u8 temp_v1_1745;
    u8 var_v1_779;
    void *temp_s1_215;
    void *temp_t3_734;

    temp_s1_215 = gCurrentActorPointer->AAD_as_array[1];
    sp88 = gCurrentActorPointer->AAD_as_array[2];
    if (current_map == MAP_AZTEC_DOGADON) {
        var_v0_219 = 0;
    } else {
        var_v0_219 = 1;
    }
    sp84 = *(D_boss_80035A20 + ((var_v0_219 * 0x14) + (M2C_FIELD(temp_s1_215, u8 *, 0x14) * 4)));
    sp7E = 1;
    sp7F = 1;
    sp80 = gCurrentActorPointer->position.f[1];
    initializeCharacterSpawnerActor();
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        func_global_asm_80626110(D_global_asm_807F5D10, 0, 0);
        func_global_asm_806FB370(5U, 0U, 1U);
        func_global_asm_80629174();
        func_global_asm_806D0430(1.2f);
        func_global_asm_806978FC();
        gCurrentActorPointer->unkCC = 2;
        func_boss_80027840((u8 *) D_boss_800362F0);
        D_global_asm_807FDC98->unk30 = 3.0f;
        gCurrentActorPointer->unkB8 = 0.0f;
        gCurrentActorPointer->object_properties_bitfield |= 0x800000;
        D_global_asm_807FDC98->properties_bitfield |= 0x20;
        M2C_FIELD(temp_s1_215, s32 *, 0x1C) = 0;
        gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_215, u8 *, 0x15) + sp84);
        M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_215, u8 *, 0x15) + 1);
        gCurrentActorPointer->control_state_progress = 0;
    }
    temp_v1_300 = extra_player_info_pointer->unkD4;
    if (temp_v1_300 < 0x32) {
        extra_player_info_pointer->unkD4 = temp_v1_300;
    } else {
        extra_player_info_pointer->unkD4 = 0x32;
    }
    gCurrentActorPointer->unk16A = (u8) (u32) (((f64) func_global_asm_80612794((s16) (object_timer * 0x64)) * 50.0) + 200.0);
    gCurrentActorPointer->unk16B = gCurrentActorPointer->unk16A;
    gCurrentActorPointer->unk16C = gCurrentActorPointer->unk16A;
    if (gCurrentActorPointer->control_state == 0x55) {
        gCurrentActorPointer->unk132 = 2;
    } else {
        gCurrentActorPointer->unk132 = 1;
    }
    gCurrentActorPointer->noclip_byte = 0x24;
    if (D_global_asm_807FBB70.unk200 == 4) {
        if (M2C_FIELD(temp_s1_215, u8 *, 0x14) == 3) {
            func_global_asm_8066E9EC(gCurrentActorPointer, 1, 200.0f);
            func_boss_8002A41C(0U);
            gCurrentActorPointer->control_state = 0x56;
            gCurrentActorPointer->control_state_progress = 0;
            playActorAnimation(gCurrentActorPointer, 0x2D1);
            D_global_asm_807FDC90->unk2C = 0x12C;
        } else {
            func_global_asm_807158C0();
            func_global_asm_8066164C();
            gCurrentActorPointer->control_state = 0x4D;
            gCurrentActorPointer->control_state_progress = 0;
            gCurrentActorPointer->y_acceleration = D_807502FC;
            playActorAnimation(gCurrentActorPointer, 0x2CD);
            D_global_asm_807FDC90->unkC = -0x2BC;
            M2C_FIELD(temp_s1_215, u8 *, 0x15) = 0U;
            temp_t0_438 = M2C_FIELD(temp_s1_215, u8 *, 0x14) + 1;
            temp_v0_439 = temp_t0_438 & 0xFF;
            M2C_FIELD(temp_s1_215, u8 *, 0x14) = temp_t0_438;
            sp84 = D_boss_80035A34[temp_v0_439];
            if ((temp_v0_439 == 3) && (current_map == MAP_AZTEC_DOGADON)) {
                playCutscene(gCurrentActorPointer, 8, 1U);
            } else {
                playCutscene(gCurrentActorPointer, 2, 1U);
            }
        }
    } else if ((D_global_asm_807FBB70.unk200 == 5) && (character_change_array->unk2C0 != 1)) {
        sp6C = 0x14B;
        playActorAnimation(gCurrentActorPointer, 0x2D2);
        getBonePosition(gCurrentActorPointer, 2, &sp78, &sp74, &sp70);
        if (gCurrentActorPointer->health == 1) {
            D_global_asm_807FDC90->unk1A |= 0x8000;
        }
        D_global_asm_807FDC90->unk16 = D_global_asm_807FDC94->animation_state->unk0->unk10;
        gCurrentActorPointer->object_properties_bitfield |= 0x20000000;
        sp54 = rand();
        temp_s0_512 = rand();
        drawSpriteAtPosition(&D_global_asm_8071FB34, 2.0f, ((f32) ((s32) (sp54 >> 0xF) % 30) + sp78) - 15.0f, ((f32) ((s32) (temp_s0_512 >> 0xF) % 30) + sp74) - 15.0f, ((f32) ((s32) (rand() >> 0xF) % 30) + sp70) - 15.0f);
        playSound(0x1CA, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
        temp_v1_598 = ((s32) (rand() >> 0xF) % 2048) & 0xFFFF;
        if (temp_v1_598 < 0x2A8) {
            sp6C = 0x14E;
        } else if (temp_v1_598 < 0x550) {
            sp6C = 0x14D;
        }
        temp_a0_610 = M2C_FIELD(temp_s1_215, s32 *, 0x1C);
        if (temp_a0_610 != 0) {
            func_global_asm_80737924(temp_a0_610);
        }
        func_global_asm_80737638(D_global_asm_8076D1F8, sp6C, 0x7FFFU, 0x3FU, 1.0f, 0U, temp_s1_215 + 0x1C);
    } else if (((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0)) && (func_global_asm_8067AF44(D_global_asm_807FBB70.unk1FC) != 0) && (D_global_asm_807FBB70.unk1FC->interactable == 1)) {
        func_global_asm_806D0468(gPlayerPointer, 2);
        func_boss_8002A41C(1U);
        func_global_asm_8063DA40(0, 0xA);
        func_global_asm_806225C0(D_global_asm_807F5D10);
        playCutscene(gCurrentActorPointer, 8, 1U);
        gCurrentActorPointer->control_state = 0x37;
        gCurrentActorPointer->control_state_progress = 0;
        gCurrentActorPointer->object_properties_bitfield &= ~4;
    }
    if (!(M2C_FIELD(temp_s1_215, u16 *, 0x12) & 1) && (func_global_asm_806614D0(1) > 640.0f) && (gPlayerPointer->control_state != 0x42)) {
        if (character_change_array->unk2C0 != 1) {
            func_global_asm_806D0468(gPlayerPointer, 1);
            extra_player_info_pointer->unk1D8 = 0.1f;
        }
        playCutscene(gCurrentActorPointer, 0xA, 1U);
        M2C_FIELD(temp_s1_215, u8 *, 0x14) = 4U;
        M2C_FIELD(temp_s1_215, u16 *, 0x12) = (u16) (M2C_FIELD(temp_s1_215, u16 *, 0x12) | 1);
        M2C_FIELD(temp_s1_215, u8 *, 0x15) = 0U;
        var_v0_723 = 1;
        if (current_map == MAP_AZTEC_DOGADON) {
            var_v0_723 = 0;
        }
        temp_t3_734 = *(D_boss_80035A20 + ((var_v0_723 * 0x14) + (M2C_FIELD(temp_s1_215, u8 *, 0x14) * 4)));
        sp84 = temp_t3_734;
        gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_215, u8 *, 0x15) + temp_t3_734);
        M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_215, u8 *, 0x15) + 1);
        gCurrentActorPointer->control_state_progress = 0;
    }
    temp_s0_746 = gCurrentActorPointer;
    temp_t2_749 = temp_s0_746->control_state;
    switch (temp_t2_749) {                          /* switch 1 */
    case 0x6A:                                      /* switch 1 */
block_178:
        var_v1_821 = D_global_asm_807FDC90;
        break;
    case 0x56:                                      /* switch 1 */
        sp7E = 0;
        temp_s0_746->unk132 = 4;
        func_global_asm_8072AB74(0x45U, 606.0f, 566.0f, 0x292U, 0.0f);
        temp_s0_776 = gCurrentActorPointer;
        var_v1_779 = temp_s0_776->control_state_progress;
        if (var_v1_779 == 1) {
            func_boss_8002A8B8((s32) (D_global_asm_807FDCA0 + 0x24));
            var_v1_779 = gCurrentActorPointer->control_state_progress;
        }
        if ((var_v1_779 == 0) && (gPlayerPointer->control_state == 0x42)) {
            temp_s0_776->control_state_progress = 1;
            func_global_asm_8061C464(D_global_asm_807F5D10, gCurrentActorPointer, 4U, 0xD48, 0x320, 0, 0, 0xC8, 0x64, 0, 0.03f);
            func_global_asm_8061C458(D_global_asm_807F5D10, (s32) gPlayerPointer);
        }
        var_v1_821 = D_global_asm_807FDC90;
        if (!(var_v1_821->unk1A & 0x8000)) {
            var_v0_826 = var_v1_821->unk2C;
            if (var_v0_826 != 0) {
                if (var_v0_826 == 0x64) {
                    func_boss_8002A41C(2U);
                    var_v0_826 = D_global_asm_807FDC90->unk2C;
                }
                if (var_v0_826 < 0x15) {
                    gCurrentActorPointer->object_properties_bitfield |= 0x20000000;
                    var_v0_826 = D_global_asm_807FDC90->unk2C;
                }
                if (var_v0_826 == 0x14) {
                    if (character_change_array->unk2C0 != 1) {
                        extra_player_info_pointer->unkD4 = 0x64;
                    }
                    func_global_asm_806224CC(D_global_asm_807F5D10, gPlayerPointer);
                    func_global_asm_806D0468(gPlayerPointer, 1);
                    extra_player_info_pointer->unk1D8 = 0.04f;
                    var_v0_826 = D_global_asm_807FDC90->unk2C;
                }
                D_global_asm_807FDC90->unk2C = var_v0_826 - 1;
            } else {
                gCurrentActorPointer->object_properties_bitfield &= 0xDFFFFFFF;
                func_global_asm_8066E9EC(gCurrentActorPointer, 1, 64.0f);
                func_boss_8002A41C(1U);
                temp_t2_897 = M2C_FIELD(temp_s1_215, u8 *, 0x16);
                M2C_FIELD(temp_s1_215, u8 *, 0x15) = temp_t2_897;
                gCurrentActorPointer->control_state = *((temp_t2_897 & 0xFF) + sp84);
                M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_215, u8 *, 0x15) + 1);
                gCurrentActorPointer->control_state_progress = 0;
            }
            goto block_178;
        }
        break;
    case 0x37:                                      /* switch 1 */
        sp7F = 0;
        sp7E = 0;
        temp_s0_746->unk132 = 4;
        func_boss_8002A8B8((s32) (D_global_asm_807FDCA0 + 0x24));
        if ((gCurrentActorPointer->control_state_progress == 0) && (func_global_asm_80629148() != 0)) {
            gCurrentActorPointer->control_state_progress += 1;
            temp_v0_939 = D_global_asm_807FDCA0->unk14;
            func_boss_80028478(0xECU, M2C_FIELD(temp_v0_939, s16 *, 0xA0), (s16) (M2C_FIELD(temp_v0_939, s16 *, 0xA2) + 0x14), M2C_FIELD(temp_v0_939, s16 *, 0xA4), 0x5DC, 4U);
        }
        goto block_178;
    case 0x27:                                      /* switch 1 */
        sp7E = 0;
        temp_t1_955 = temp_s0_746->control_state_progress;
        switch (temp_t1_955) {                      /* switch 2 */
        case 0:                                     /* switch 2 */
            temp_v0_966 = current_map;
            if (temp_v0_966 != MAP_AZTEC_DOGADON) {
                if (isFlagSet(0x69, 2U) != 0) {
                    goto block_71;
                }
                func_global_asm_80613C48(gCurrentActorPointer, 0x539, 0.0f, 0.0f);
                func_global_asm_80614D00(gCurrentActorPointer, 0.0f, 0.0f);
                gCurrentActorPointer->control_state_progress = 1;
            } else {
block_71:
                if (temp_v0_966 == MAP_AZTEC_DOGADON) {
                    temp_s0_746->object_properties_bitfield &= ~4;
                } else {
                    playActorAnimation(temp_s0_746, 0x2C6);
                }
                gCurrentActorPointer->control_state_progress = 6;
            }
            break;
        case 1:                                     /* switch 2 */
            if (func_global_asm_80629148() != 0) {
                playActorAnimation(gCurrentActorPointer, 0x2C4);
                func_global_asm_80614D00(gCurrentActorPointer, 0.5f, 0.0f);
                gCurrentActorPointer->control_state_progress = 2;
            }
            break;
        case 3:                                     /* switch 2 */
            if (func_global_asm_80629148() != 0) {
                D_global_asm_807FDC90->unkC = 0x1F4;
                playActorAnimation(gCurrentActorPointer, 0x2C5);
                gCurrentActorPointer->control_state_progress = 4;
            }
            break;
        case 5:                                     /* switch 2 */
            var_f2_1041 = temp_s0_746->floor;
            var_f0_1042 = temp_s0_746->position.f[1];
            if ((var_f2_1041 + 180.0f) < var_f0_1042) {
                temp_s0_746->control_state = 0x11;
                gCurrentActorPointer->control_state_progress = 0;
                var_f0_1042 = gCurrentActorPointer->position.f[1];
                var_f2_1041 = gCurrentActorPointer->floor;
            }
            temp_s0_746->position.f[1] = (f32) ((f64) var_f0_1042 + ((f64) ((var_f2_1041 + 200.0f) - var_f0_1042) * 0.12));
            break;
        case 6:                                     /* switch 2 */
            if (func_global_asm_80629148() != 0) {
                gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_215, u8 *, 0x15) + sp84);
                M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_215, u8 *, 0x15) + 1);
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        }
        goto block_178;
    case 0x2B:                                      /* switch 1 */
        temp_s0_746->unk132 = 2;
        temp_v0_1091 = gCurrentActorPointer->control_state_progress;
        switch (temp_v0_1091) {                     /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            playActorAnimation(gCurrentActorPointer, 0x2CF);
            gCurrentActorPointer->control_state_progress = 1;
            break;
        case 2:                                     /* switch 3 */
            if (func_global_asm_80629148() != 0) {
                func_global_asm_8063DA40(0, 1);
                gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_215, u8 *, 0x15) + sp84);
                M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_215, u8 *, 0x15) + 1);
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        }
        goto block_178;
    case 0x29:                                      /* switch 1 */
        temp_s0_746->unk132 = 2;
        temp_v0_1131 = gCurrentActorPointer->control_state_progress;
        switch (temp_v0_1131) {                     /* switch 4; irregular */
        case 0:                                     /* switch 4 */
            playActorAnimation(gCurrentActorPointer, 0x2CE);
            gCurrentActorPointer->control_state_progress = 1;
            break;
        case 2:                                     /* switch 4 */
            playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x14A, 0xFFU, 0x7F, 0U, 0U, 0.0f, 0U);
            playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x221, 0xFFU, 0x7F, 0U, 0U, 0.0f, 0U);
            func_global_asm_80691830(0xBB, 0.14f, 0xFFU, 0x96U, 0x64U, 6U, 1.04f, 40.0f, 8.0f, 600.0f);
            func_global_asm_80613C48(gLastSpawnedActor, 0x4F9, 0.0f, 0.0f);
            func_global_asm_80614D00(gLastSpawnedActor, 0.5f, 0.0f);
            gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_215, u8 *, 0x15) + sp84);
            M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_215, u8 *, 0x15) + 1);
            gCurrentActorPointer->control_state_progress = 0;
            break;
        }
        goto block_178;
    case 0x28:                                      /* switch 1 */
        func_global_asm_80729EB0(0x23, 606.0f, 566.0f, 0);
        temp_t8_1232 = gCurrentActorPointer->control_state_progress;
        switch (temp_t8_1232) {                     /* switch 5 */
        case 0:                                     /* switch 5 */
            D_global_asm_807FDC90->unk25 += 4;
            func_global_asm_8072D13C(0x42U, 0);
            D_global_asm_807FDC90->unk25 -= 4;
            playActorAnimation(gCurrentActorPointer, 0x2CB);
            gCurrentActorPointer->control_state_progress = 1;
            D_global_asm_807FDC90->unk2C = 0;
            break;
        case 2:                                     /* switch 5 */
            temp_s0_1269 = rand();
            func_global_asm_80686F90(2U, (s16) ((((s32) (temp_s0_1269 >> 0xF) % 2048) + gCurrentActorPointer->y_rotation) - 0x400), (s16) ((s32) (rand() >> 0xF) % 2048));
            /* fallthrough */
        case 3:                                     /* switch 5 */
            func_boss_8002A5CC();
            break;
        case 5:                                     /* switch 5 */
            func_global_asm_80690814(gCurrentActorPointer, 1);
            if (D_global_asm_807FDC90->unk2C != 0) {
                func_global_asm_80690A28(0x51, 1, (f32) (((f64) ((s32) (rand() >> 0xF) % 10) / 20.0) + 0.8), (f32) D_global_asm_807FDC90->unkA, (f32) D_global_asm_807FDC90->unkC, (f32) D_global_asm_807FDC90->unkE, 500.0f, gCurrentActorPointer);
            } else {
                func_global_asm_80690A28(0x1E, 0x14, 0.2f, (f32) D_global_asm_807FDC90->unkA, (f32) D_global_asm_807FDC90->unkC, (f32) D_global_asm_807FDC90->unkE, 500.0f, gCurrentActorPointer);
            }
            D_global_asm_807FDC90->unk2C = 1;
            break;
        case 7:                                     /* switch 5 */
            gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_215, u8 *, 0x15) + sp84);
            M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_215, u8 *, 0x15) + 1);
            gCurrentActorPointer->control_state_progress = 0;
            break;
        }
        goto block_178;
    case 0x2A:                                      /* switch 1 */
    case 0x2C:                                      /* switch 1 */
        sp7E = 0;
        temp_s0_746->unk132 = 2;
        temp_v0_1399 = gCurrentActorPointer->control_state_progress;
        switch (temp_v0_1399) {                     /* switch 6; irregular */
        case 0:                                     /* switch 6 */
            D_global_asm_807FDC90->unk25 += 4;
            gCurrentActorPointer->control_state_progress = 1;
            /* fallthrough */
        case 1:                                     /* switch 6 */
            func_global_asm_8072AB74(0x42U, (f32) D_global_asm_807FDC90->unkA, (f32) D_global_asm_807FDC90->unkE, 0x291U, 0.0f);
            if (func_global_asm_8072D13C(0x42U, 0) != 0) {
                gCurrentActorPointer->y_velocity = 100.0f;
                playActorAnimation(gCurrentActorPointer, 0x2C8);
                gCurrentActorPointer->control_state_progress = 2;
                D_global_asm_807FDC90->unk25 -= 4;
                if (gCurrentActorPointer->control_state == 0x2C) {
                    playCutscene(gCurrentActorPointer, 6, 1U);
                }
            }
            break;
        case 2:                                     /* switch 6 */
            func_global_asm_8072AB74(0x45U, 606.0f, 566.0f, 0x292U, 0.0f);
            break;
        case 3:                                     /* switch 6 */
            gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_215, u8 *, 0x15) + sp84);
            M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_215, u8 *, 0x15) + 1);
            gCurrentActorPointer->control_state_progress = 0;
            break;
        }
        goto block_178;
    case 0x48:                                      /* switch 1 */
        temp_s0_746->unk132 = 2;
        temp_v0_1496 = gCurrentActorPointer->control_state_progress;
        switch (temp_v0_1496) {                     /* switch 7; irregular */
        case 0:                                     /* switch 7 */
            playActorAnimation(gCurrentActorPointer, 0x2C9);
            D_global_asm_807FDC90->unk2C = (s16) *(M2C_FIELD(temp_s1_215, u8 *, 0x15) + sp84);
            M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_215, u8 *, 0x15) + 1);
            gCurrentActorPointer->control_state_progress = 1;
            /* fallthrough */
        case 1:                                     /* switch 7 */
            temp_v0_1524 = D_global_asm_807FDC90->unk2C;
            if (temp_v0_1524 != 0) {
                D_global_asm_807FDC90->unk2C = temp_v0_1524 - 1;
            } else {
                gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_215, u8 *, 0x15) + sp84);
                M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_215, u8 *, 0x15) + 1);
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        }
        goto block_178;
    case 0x43:                                      /* switch 1 */
        temp_s0_746->unk132 = 2;
        temp_s0_1546 = gCurrentActorPointer;
        temp_v0_1547 = temp_s0_1546->control_state_progress;
        switch (temp_v0_1547) {                     /* switch 8; irregular */
        case 0:                                     /* switch 8 */
            playActorAnimation(temp_s0_1546, 0x2CA);
            gCurrentActorPointer->control_state_progress = 1;
            break;
        case 2:                                     /* switch 8 */
            var_f2_1563 = temp_s0_1546->floor;
            var_f0_1565 = temp_s0_1546->position.f[1];
            if ((var_f2_1563 + 180.0f) < var_f0_1565) {
                func_global_asm_8072B324(temp_s0_1546, (s32) D_global_asm_807FDC9C->unkC);
                gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_215, u8 *, 0x15) + sp84);
                M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_215, u8 *, 0x15) + 1);
                gCurrentActorPointer->control_state_progress = 0;
                var_f0_1565 = gCurrentActorPointer->position.f[1];
                var_f2_1563 = gCurrentActorPointer->floor;
            }
            temp_s0_1546->position.f[1] = (f32) ((f64) var_f0_1565 + ((f64) ((var_f2_1563 + 200.0f) - var_f0_1565) * 0.12));
            sp7E = 0;
            break;
        }
        goto block_178;
    case 0x11:                                      /* switch 1 */
        func_global_asm_8072AB74(0x45U, D_global_asm_807FDC94->position.f[0], D_global_asm_807FDC94->position.f[2], 0x293U, 0.0f);
        if (func_global_asm_80629148() != 0) {
            gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_215, u8 *, 0x15) + sp84);
            M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_215, u8 *, 0x15) + 1);
            gCurrentActorPointer->control_state_progress = 0;
        }
        goto block_178;
    case 0x46:                                      /* switch 1 */
        func_global_asm_8072AB74(0x45U, D_global_asm_807FDC94->position.f[0], D_global_asm_807FDC94->position.f[2], 0x293U, 0.0f);
        temp_s0_1646 = gCurrentActorPointer;
        temp_t3_1647 = temp_s0_1646->control_state_progress;
        switch (temp_t3_1647) {                     /* switch 9 */
        case 0:                                     /* switch 9 */
            temp_v0_1657 = M2C_FIELD(temp_s1_215, u8 *, 0x15);
            M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (temp_v0_1657 + 1);
            M2C_FIELD(temp_s1_215, u8 *, 0x18) = (u8) *(temp_v0_1657 + sp84);
            M2C_FIELD(sp88, s16 *, 6) = (s16) (func_global_asm_80665DE0(606.0f, 566.0f, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[2]) + 0x400);
            gCurrentActorPointer->control_state_progress = 1;
            /* fallthrough */
        case 1:                                     /* switch 9 */
            playActorAnimation(temp_s0_1646, 0x2C7);
            gCurrentActorPointer->control_state_progress = 2;
            break;
        case 2:                                     /* switch 9 */
            func_boss_8002A55C(0U, (f32) (((f64) temp_s0_1646->animation_state->unk0->unk4 * 0.06) + 2.0));
            break;
        case 3:                                     /* switch 9 */
            func_global_asm_80690814(temp_s0_1646, 1);
            func_global_asm_80690AB0(gCurrentActorPointer->y_rotation, 0x320, 0x1E, 0xB, 1.2f, D_global_asm_807FDC94->position.f[0], D_global_asm_807FDC94->position.f[1] + 30.0f, D_global_asm_807FDC94->position.f[2], (f32) ((M2C_FIELD(temp_s1_215, u8 *, 0x14) * 0x50) + 0x2BC), gCurrentActorPointer);
            gCurrentActorPointer->control_state_progress = 4;
            break;
        case 5:                                     /* switch 9 */
            temp_v1_1745 = M2C_FIELD(temp_s1_215, u8 *, 0x18);
            M2C_FIELD(temp_s1_215, u8 *, 0x18) = (u8) (temp_v1_1745 - 1);
            if (temp_v1_1745 != 0) {
                gCurrentActorPointer->control_state_progress = 1;
            } else {
                gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_215, u8 *, 0x15) + sp84);
                M2C_FIELD(temp_s1_215, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_215, u8 *, 0x15) + 1);
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        }
        func_boss_8002A240();
        goto block_178;
    case 0x4D:                                      /* switch 1 */
        sp7E = 0;
        temp_t2_1773 = temp_s0_746->control_state_progress;
        switch (temp_t2_1773) {                     /* switch 10 */
        case 1:                                     /* switch 10 */
            func_boss_8002A55C(3U, 3.0f);
            break;
        case 2:                                     /* switch 10 */
            sp7F = 0;
            func_global_asm_80729E6C();
            gCurrentActorPointer->position.f[1] += gCurrentActorPointer->y_velocity;
            if (gCurrentActorPointer->position.f[1] < (f32) D_global_asm_807FDC90->unkC) {
                gCurrentActorPointer->control_state_progress = 3;
                playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0xC, 0xFFU, 0x50, 0U, 0U, 0.0f, 0U);
            }
            if ((current_map == MAP_AZTEC_DOGADON) && (M2C_FIELD(temp_s1_215, u8 *, 0x14) == 3) && (func_global_asm_80629148() != 0)) {
                temp_v0_1844 = D_global_asm_807FDCA0->unk14;
                func_boss_80028478(0x4AU, M2C_FIELD(temp_v0_1844, s16 *, 0xA0), (s16) (M2C_FIELD(temp_v0_1844, s16 *, 0xA2) + 0x14), M2C_FIELD(temp_v0_1844, s16 *, 0xA4), 0x5DC, 4U);
            }
            break;
        case 3:                                     /* switch 10 */
            sp7F = 0;
            if (func_global_asm_80629148() != 0) {
                if ((current_map == MAP_AZTEC_DOGADON) && (M2C_FIELD(temp_s1_215, u8 *, 0x14) == 3)) {
                    gCurrentActorPointer->control_state = 0x37;
                    gCurrentActorPointer->control_state_progress = 1;
                } else {
                    gCurrentActorPointer->y_acceleration = D_global_asm_807502E8;
                    playActorAnimation(gCurrentActorPointer, 0x2CC);
                    gCurrentActorPointer->control_state_progress = 4;
                    D_global_asm_807FDC90->unkC = 0xC8;
                }
            }
            break;
        case 4:                                     /* switch 10 */
            func_global_asm_806871DC(0U);
            sp7F = 0;
            temp_f0_1902 = gCurrentActorPointer->position.f[1];
            gCurrentActorPointer->position.f[1] = (f32) (((f64) ((f32) (D_global_asm_807FDC90->unkC + 5) - temp_f0_1902) * 0.12) + (f64) temp_f0_1902);
            func_global_asm_80729EB0(0x23, D_global_asm_807FDC94->position.f[0], D_global_asm_807FDC94->position.f[2], 0);
            temp_s0_1923 = gCurrentActorPointer;
            var_v0_1924 = D_global_asm_807FDC90->unkC;
            var_f0_1925 = temp_s0_1923->position.f[1];
            if ((f32) (var_v0_1924 - 0x12C) < var_f0_1925) {
                if (temp_s0_1923->unk6E[0] == -1) {
                    func_global_asm_80604CBC(temp_s0_1923, 0x10F, 0U, 1U, 0U, 0xFFU, 0.8f, 0);
                }
                func_global_asm_80613C48(temp_s0_1923, 0x53D, 0.0f, 24.0f);
                var_v0_1924 = D_global_asm_807FDC90->unkC;
                var_f0_1925 = gCurrentActorPointer->position.f[1];
            }
            if ((f32) var_v0_1924 < var_f0_1925) {
                playActorAnimation(temp_s0_1923, 0x2D0);
                gCurrentActorPointer->control_state_progress = 5;
            }
            break;
        case 5:                                     /* switch 10 */
            func_global_asm_806871DC(0U);
            break;
        case 6:                                     /* switch 10 */
            func_global_asm_806871DC(1U);
            break;
        case 7:                                     /* switch 10 */
            func_global_asm_8072B324(temp_s0_746, (s32) D_global_asm_807FDC9C->unkC);
            gCurrentActorPointer->control_state = 0x11;
            gCurrentActorPointer->control_state_progress = 0;
            break;
        }
        goto block_178;
    case 0x42:                                      /* switch 1 */
        temp_s0_746->noclip_byte = 1;
        if (gCurrentActorPointer->animation_state->unk64 != 0x2C6) {
            playActorAnimation(gCurrentActorPointer, 0x2C6);
        }
        /* fallthrough */
    default:                                        /* switch 1 */
        func_boss_80027BA8(sp84, 0x291, 0);
        goto block_178;
    }
    if (sp7E != 0) {
        temp_f0_2030 = (f32) var_v1_821->unkC;
        if (gCurrentActorPointer->position.f[1] < temp_f0_2030) {
            gCurrentActorPointer->position.f[1] = (f32) (((f64) (temp_f0_2030 - sp80) * 0.03) + (f64) sp80);
            gCurrentActorPointer->y_velocity = 0.0f;
            goto block_184;
        }
        func_global_asm_80729E6C();
        var_v1_821 = D_global_asm_807FDC90;
        if ((f32) var_v1_821->unkC < gCurrentActorPointer->position.f[1]) {
            func_global_asm_806653C0(gCurrentActorPointer, 0.0f, gCurrentActorPointer->y_velocity);
block_184:
            var_v1_821 = D_global_asm_807FDC90;
        }
    }
    func_global_asm_8072881C(0U, (u32 *) &var_v1_821->unk28);
    if (sp7F != 0) {
        getBonePosition(gCurrentActorPointer, (s32) gCurrentActorPointer->unkCC, &sp68, &sp64, &sp60);
        func_global_asm_8066635C(gCurrentActorPointer, sp68, sp64, sp60, &gCurrentActorPointer->floor);
        func_global_asm_8072A450();
    }
    if (func_global_asm_8061CB50() != 0) {
        gCurrentActorPointer->noclip_byte = 1;
    }
    renderActor(gCurrentActorPointer, 0U);
}
/* Warning: struct N_PVoice_s is not defined (only forward-declared) */
#endif
