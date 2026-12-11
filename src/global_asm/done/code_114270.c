#include "common.h"

#define WEATHER_VTX(x, y, tcu, tcv) {{{ x, y, -10 }, 0, { tcu, tcv }, { 0x00, 0x00, 0x00, 0x00 }}}

// data
typedef struct Struct807122B4_unk4 {
    s16 unk0;
    u8 pad2[2];
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    f32 unk28;
    u8 pad2C[0x30 - 0x2C];
    Mtx unk30[2];
    u8 unkB0;
    u8 unkB1;
    u8 unkB2;
    u8 unkB3;
    u8 padB4[0xB8 - 0xB4];
} Struct807122B4_unk4;

typedef struct {
    u16 unk0;
    s16 unk2;
    Struct807122B4_unk4 *unk4;
} Struct807122B4;
extern Struct807122B4 D_807FD9E0;
Struct807122B4 *D_global_asm_807550E0 = &D_807FD9E0;
Vtx D_global_asm_807550E8[4] = {
    WEATHER_VTX(-8, -16, 0x0000, 0x07C0),
    WEATHER_VTX(7,  -16, 0x03C0, 0x07C0),
    WEATHER_VTX(7,  15,  0x03C0, 0x0000),
    WEATHER_VTX(-8, 15,  0x0000, 0x0000),
};
Vtx D_global_asm_80755128[4] = {
    WEATHER_VTX(-32, -32, 0x0000, 0x0FC0),
    WEATHER_VTX(31,  -32, 0x0FC0, 0x0FC0),
    WEATHER_VTX(31,  31,  0x0FC0, 0x0000),
    WEATHER_VTX(-32, 31,  0x0000, 0x0000),
};
Vtx D_global_asm_80755168[4] = {
    WEATHER_VTX(-22, -22, 0x0000, 0x0AC0),
    WEATHER_VTX(21,  -22, 0x0AC0, 0x0AC0),
    WEATHER_VTX(21,  21,  0x0AC0, 0x0000),
    WEATHER_VTX(-22, 21,  0x0000, 0x0000),
};
Vtx D_global_asm_807551A8[4] = {
    WEATHER_VTX(-16, -16, 0x0000, 0x07C0),
    WEATHER_VTX(15,  -16, 0x07C0, 0x07C0),
    WEATHER_VTX(15,  15,  0x07C0, 0x0000),
    WEATHER_VTX(-16, 15,  0x0000, 0x0000),
};
Vtx D_global_asm_807551E8[4] = {
    WEATHER_VTX(-16, -8, 0x0000, 0x03C0),
    WEATHER_VTX(15,  -8, 0x07C0, 0x03C0),
    WEATHER_VTX(15,  7,  0x07C0, 0x0000),
    WEATHER_VTX(-16, 7,  0x0000, 0x0000),
};
u16 D_global_asm_80755228[10] = {
    0x173D, 0x173E, 0x173F, 0x1740,
    0x1741, 0x1742, 0x1743, 0x1744,
    0x1745, 0x1746,
};
u16 D_global_asm_8075523C[1] = {0x143B};
u16 D_global_asm_80755240[1] = {0x52C};
u16 D_global_asm_80755244[8] = {
    0x3BB, 0x3BC, 0x3BD, 0x3BE,
    0x3BF, 0x3C0, 0x3C1, 0x3C2,
};
u16 D_global_asm_80755254[1] = {0x173B};
u16 D_global_asm_80755258[6] = {
    0x1735, 0x1736, 0x1737, 0x1738,
    0x1739, 0x173A,
};

extern u8 func_global_asm_8070FCCC(Struct807122B4_unk4 *arg0);
extern u8 func_global_asm_8071006C(Struct807122B4_unk4 *arg0);
extern u8 func_global_asm_80710174(Struct807122B4_unk4 *arg0);
extern u8 func_global_asm_807102AC(Struct807122B4_unk4 *arg0);
extern u8 func_global_asm_807103E0(Struct807122B4_unk4 *arg0);

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    u16 *unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    Vtx *unkC;
    u8 (*unk10)(Struct807122B4_unk4 *);
} Struct80755264;
Struct80755264 D_global_asm_80755264[] = {
    { 1,  1, 0, &D_global_asm_8075523C, 3, 1, 0x10, 0x20, &D_global_asm_807550E8, func_global_asm_8070FCCC },
    { 1,  1, 0, &D_global_asm_80755240, 3, 1, 0x40, 0x40, &D_global_asm_80755128, func_global_asm_80710174 },
    { 8,  0, 0, &D_global_asm_80755244, 0, 2, 0x2C, 0x2C, &D_global_asm_80755168, func_global_asm_8071006C },
    { 1,  1, 0, &D_global_asm_80755254, 3, 1, 0x40, 0x40, &D_global_asm_80755128, func_global_asm_807102AC },
    { 10, 1, 0, &D_global_asm_80755228, 0, 2, 0x20, 0x20, &D_global_asm_807551A8, func_global_asm_807103E0 },
    { 6,  1, 0, &D_global_asm_80755258, 0, 3, 0x20, 0x10, &D_global_asm_807551E8, func_global_asm_807103E0 },
};

extern s8 D_global_asm_80750754;

extern u8 D_global_asm_8077058C;
extern s32 D_global_asm_807FD9F0[];

extern u16 D_global_asm_80755308; // buttons_enabled
extern u8 D_global_asm_8075530C; // joystick_x_bits_enabled
extern u8 D_global_asm_80755310; // joystick_y_bits_enabled
extern s8 D_global_asm_80755330; // prevent_transition
extern s32 D_global_asm_80755338; // cutscene_will_play_next_map
extern s32 D_global_asm_8075533C; // cutscene_to_play_next_map
extern s8 D_global_asm_8075536C; // Exit

extern f32 D_global_asm_807FD9EC;
extern u8 D_global_asm_807FDA1B;
extern s16 D_global_asm_807FDA1E;

extern s32 D_global_asm_807FBB68;

extern u8 D_global_asm_807FDA18;
extern u8 D_global_asm_807FDA19;
extern u8 D_global_asm_807FDA1A;
extern u8 D_global_asm_807FDA1C;

extern void* D_global_asm_807FDA20;
extern s32 (*D_global_asm_807FDA24)(Struct807122B4_unk4*);
extern u8 D_global_asm_807FDA28;
extern u8 D_global_asm_807FDA30[];

void func_global_asm_8060AC34(OSContPad *);

void func_global_asm_8070F570(void) {
    s16 i;

    D_global_asm_807550E0->unk0 = 0;
    D_global_asm_807FDA1C = 6;
    for (i = 0; i < 0x80; i++) {
        D_global_asm_807FDA30[i] = i;
    }
    D_global_asm_807FDA1A = 0x7F;
    D_global_asm_807FDA28 = 0;
}


void func_global_asm_8070F5CC(u8 arg0, s16 arg1, f32 arg2, s16 arg3, s16 arg4, u8 arg5) {
    s16 i;
    u8 temp_a0;
    Struct807122B4_unk4* temp_s0;

    if (D_global_asm_807550E0->unk0 >= 0x80) return;
    if ((D_global_asm_807550E0->unk0 == 0) && (D_global_asm_807FDA28 == 0)) {
        D_global_asm_807550E0->unk4 = malloc(0x5C00);
        func_global_asm_80611690(D_global_asm_807550E0->unk4);
        D_global_asm_807FDA1C = arg0;
        for (i = 0; i < D_global_asm_80755264[arg0].unk0; i++) {
            D_global_asm_807FD9F0[i] = getPointerTableFile(
                D_global_asm_80755264[arg0].unk1 ? TABLE_25_TEXTURES_GEOMETRY : TABLE_07_TEXTURES_UNCOMPRESSED,
                D_global_asm_80755264[arg0].unk4[i], 1U, 1U);
        }
        D_global_asm_807FDA18 = D_global_asm_80755264[arg0].unkA;
        D_global_asm_807FDA19 = D_global_asm_80755264[arg0].unkB;
        D_global_asm_807FDA20 = D_global_asm_80755264[arg0].unkC;
        D_global_asm_807FDA24 = D_global_asm_80755264[arg0].unk10;
        D_global_asm_807FDA28 = 1;
    }
    temp_a0 = D_global_asm_807FDA30[D_global_asm_807FDA1A];
    D_global_asm_807FDA30[D_global_asm_807FDA1A--] = 0xFF;
    temp_s0 = &D_global_asm_807550E0->unk4[temp_a0];
    temp_s0->unkB0 = 1;
    temp_s0->unk4 = arg3;
    temp_s0->unk8 = arg3;
    temp_s0->unkC = arg4;
    temp_s0->unk10 = arg2;
    temp_s0->unk0 = arg1;
    temp_s0->unkB1 = arg5;
    temp_s0->unk14 = character_change_array->unk2C4;
    temp_s0->unk18 = character_change_array->look_at_eye[0];
    temp_s0->unk1C = character_change_array->look_at_eye[2];
    temp_s0->unk20 = RandClamp(32767) % 4095;
    temp_s0->unk22 = RandClamp(32767) % 360;
    switch (D_global_asm_807FDA1C) {
        case 3:
            temp_s0->unk28 = (RandClamp(32767) % 100) * 0.02;
            break;
        case 4:
        case 5:
            temp_s0->unk20 = RandClamp(20) + 5;
            temp_s0->unk28 = RandClamp(70) + 30;
            temp_s0->unk22 = 0;
            if (RandClamp(100) > 80) {
                temp_s0->unkB3 = 0xC8;
            } else {
                temp_s0->unkB3 = (RandClamp(32767) % 6) + 5;
            }
            break;
        default:
            temp_s0->unk28 = (RandClamp(32767) % 100) * 0.1;
            break;
    }
    D_global_asm_807550E0->unk0++;
}

void func_global_asm_8070FA58(Struct807122B4_unk4 *arg0) {
    f32 sp30;
    f32 temp_f2_2;
    f32 temp_f0;
    f32 temp_f2;
    s16 sp26;
    f32 sp20;
    f32 var_f12;

    temp_f0 = character_change_array->look_at_eye_z - arg0->unk1C;
    temp_f2 = character_change_array->look_at_eye_x - arg0->unk18;
    temp_f2_2 = sqrtf((temp_f0 * temp_f0) + (temp_f2 * temp_f2));
    arg0->unk18 = character_change_array->look_at_eye_x;
    arg0->unk1C = character_change_array->look_at_eye_z;
    var_f12 = character_change_array->unk2C4 - arg0->unk14;
    if (3.141592741f < var_f12) {
        var_f12 = MATH_2PI_F - var_f12;
    }
    if (var_f12 < -3.141592741f) {
        var_f12 = -MATH_2PI_F - var_f12;
    }
    arg0->unk4 += ((var_f12 * 180.0f) - (0.3 * D_global_asm_807FDA1E));
    sp30 = temp_f2_2;
    arg0->unk4 += (4.0f * temp_f2_2 * func_global_asm_80612D1C(var_f12));
    sp26 = func_global_asm_80665DE0(character_change_array->look_at_eye_x, character_change_array->look_at_eye_z, character_change_array->unk21C, character_change_array->unk224);
    temp_f0 = character_change_array->look_at_eye_z - character_change_array->unk224;
    temp_f2 = character_change_array->look_at_eye_x - character_change_array->unk21C;
    sp20 = sqrtf((temp_f0 * temp_f0) + (temp_f2 * temp_f2));
    arg0->unk4 -= (2.0 * sp20 * func_global_asm_80612794(func_global_asm_806CC10C(character_change_array->unk2C8, sp26)));
    arg0->unk14 = character_change_array->unk2C4;
}

void func_global_asm_8070FC40(Struct807122B4_unk4 *arg0) {
    f32 temp2 = arg0->unk4; // TODO: Hmm...
    f32 temp = 315.0f;

    if (arg0->unk4 > temp) {
        arg0->unk4 = (arg0->unk4 - temp) + 2.0f;
    }
    if (arg0->unk4 < 2.0f) {
        arg0->unk4 = temp - arg0->unk4;
    }
    arg0->unk4 = (s32)arg0->unk4 % 320;
}

u8 func_global_asm_8070FCCC(Struct807122B4_unk4 *arg0) {
    f32 temp_f0_2;
    f32 temp_f0;
    f32 sp34;
    f32 var_f2;
    f32 sp2C;
    f32 sp28;

    if ((D_global_asm_807F5D10->CaaD->unkFA != 0) && (character_change_array->look_at_eye[1] < (D_global_asm_807F5D10->CaaD->unk90 + 3.0f))) {
        sp34 = gPlayerPointer->unkAC;
    } else {
        sp34 = ABS(character_change_array->look_at_eye[1] - gPlayerPointer->unkA8) < ABS(character_change_array->look_at_eye[1] - gPlayerPointer->unkAC) ? gPlayerPointer->unkA8 : gPlayerPointer->unkAC;
    }
    func_global_asm_8070FA58(arg0);
    func_global_asm_8070FC40(arg0);
    arg0->unk8 = arg0->unk4;
    if (arg0->unkB0++ >= 0x10) {
        if (arg0->unkB1 >= 80) {
            arg0->unkB1 -= 80;
        }
    }
    temp_f0_2 = (1.0 / (arg0->unk10 * 4.0)) * 60.0;
    temp_f0 = ((30.0f - (temp_f0_2 - 30.0f)) + 30.0f) * 0.25;
    var_f2 = MAX(temp_f0, 5.0);
    arg0->unkC += var_f2;
    if ((arg0->unkB1 < 80) && (RandClamp(128) > 85)) {
        if (ABS(character_change_array->look_at_eye[1] - sp34) < 50.0f) {
            sp2C = ((RandClamp(60) - 30) * 0.017453292f) + character_change_array->unk2C4;
            sp28 = RandClamp(130);
            if ((D_global_asm_807FBB68 & 8) == 0) {
                func_global_asm_807149B8(1U);
                func_global_asm_8071498C(func_global_asm_80718380);
                func_global_asm_80714A58(arg0->unk0);
                func_global_asm_80714A28(4U);
                drawSpriteAtPosition(&D_global_asm_8071FEF4, 0.3f,
                    character_change_array->look_at_eye[0] - (func_global_asm_80612D1C(sp2C) * sp28),
                    sp34 + 1.0,
                    character_change_array->look_at_eye[2] - (func_global_asm_80612D10(sp2C) * sp28)
                );
            }
            return TRUE;
        }
    }
    
    return (D_global_asm_807FD9EC < arg0->unkC);
}

u8 func_global_asm_8071006C(Struct807122B4_unk4 *arg0) {
    f32 temp;
    func_global_asm_8070FA58(arg0);
    func_global_asm_8070FC40(arg0);
    arg0->unk8 = arg0->unk4;
    if (arg0->unkB0++ >= 0xF) {
        if (arg0->unkB1 >= 0x50) {
            arg0->unkB1 -= 0x50;
        }
    }
    temp = 1.0f / ((f64)arg0->unk10 * 4.0f) * 60.0f;
    arg0->unkC += (((30.0f - ((temp) - 30.0f)) + 30.0f) * 0.2);
    return (arg0->unkC > 240.0f || arg0->unkB1 < 0x50);
}

u8 func_global_asm_80710174(Struct807122B4_unk4 *arg0) {
    f32 temp;
    func_global_asm_8070FA58(arg0);
    arg0->unk4 += func_global_asm_80612794(arg0->unk20) * arg0->unk28;
    func_global_asm_8070FC40(arg0);
    arg0->unk8 = arg0->unk4;
    arg0->unk20 += 0x14;
    temp = 1.0 / (arg0->unk10 * 4.0) * 8.0;
    arg0->unkC = arg0->unkC + ((10.0f - (((temp) - 10.0f)) + 10.0f) * 0.25);
    if (arg0->unkB0++ >= 0x3D) {
        if (arg0->unkB1 >= 0xA) {
            arg0->unkB1 -= 0xA;
        }
    }
    return (arg0->unkC > 240.0f || arg0->unkB1 < 0xA);
}

u8 func_global_asm_807102AC(Struct807122B4_unk4 *arg0) {
    s32 var_v1;
    f32 temp;

    func_global_asm_8070FA58(arg0);
    arg0->unk4 += (func_global_asm_80612794(arg0->unk20) * arg0->unk28);
    func_global_asm_8070FC40(arg0);
    arg0->unk8 = arg0->unk4;
    temp = ((1.0 / (arg0->unk10 * 3.0)) * 8.0);
    arg0->unkC = arg0->unkC + ((10.0f - (((temp) - 10.0f)) + 10.0f) * 0.07);
    arg0->unk20 += 0x32;
    if (arg0->unkB0++ >= 0x6F) {
        if (arg0->unkB1 >= 0xA) {
            arg0->unkB1 -= 0xA;
        }
    }
    var_v1 = 0;
    if (D_global_asm_807FD9EC < arg0->unkC) {
        var_v1 = 1;
    }
    if (var_v1 == 0) {
        var_v1 = arg0->unkB1 < 0xA;
    }
    return var_v1;
}

u8 func_global_asm_807103E0(Struct807122B4_unk4 *arg0) {
    s32 negB3;

    func_global_asm_8070FA58(arg0); // TODO: Consolidate structs?
    arg0->unk4 += func_global_asm_80612794(arg0->unk22 * 0.5) * ((f32) (arg0->unk28 * 0.05));
    func_global_asm_8070FC40(arg0); // TODO: Consolidate structs?
    arg0->unk8 = arg0->unk4;
    arg0->unkC += (1.0 + func_global_asm_80612794(arg0->unk22)) * ((f32) (1.0 + (arg0->unk20 * 0.08)));
    arg0->unk22 += 0x64;
    arg0->unk24 = (((func_global_asm_80612794(arg0->unk22 * 0.5) * 0.5) + 0.5) * ((arg0->unkB3 * 4) - ((-arg0->unkB3) * 4))) + ((-arg0->unkB3) * 4);
    if (((ABS(arg0->unk10)) * 140.0f) < arg0->unkC) {
        if (arg0->unkB1 >= 0xA) {
            arg0->unkB1 -= 0xA;
        }
    }
    return (D_global_asm_807FD9EC < arg0->unkC) || (arg0->unkB1 < 0xA);
}

Gfx* func_global_asm_807105D4(Gfx* dl, u8 arg1) {
    switch (D_global_asm_80755264[D_global_asm_807FDA1C].unk9) {
    case 1:
        gDPLoadTextureBlock(dl++, D_global_asm_807FD9F0[arg1],
            D_global_asm_80755264[D_global_asm_807FDA1C].unk8, G_IM_SIZ_8b,
            D_global_asm_807FDA18, D_global_asm_807FDA19,
            0,
            G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
            G_TX_NOMASK, G_TX_NOMASK,
            G_TX_NOLOD, G_TX_NOLOD
        );
        break;
    case 2:
        gDPLoadTextureBlock(dl++, D_global_asm_807FD9F0[arg1],
            D_global_asm_80755264[D_global_asm_807FDA1C].unk8, G_IM_SIZ_16b,
            D_global_asm_807FDA18, D_global_asm_807FDA19,
            0,
            G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
            G_TX_NOMASK, G_TX_NOMASK,
            G_TX_NOLOD, G_TX_NOLOD
        );
        break;
    case 3:
        gDPLoadTextureBlock(dl++, D_global_asm_807FD9F0[arg1],
            D_global_asm_80755264[D_global_asm_807FDA1C].unk8, G_IM_SIZ_32b,
            D_global_asm_807FDA18, D_global_asm_807FDA19,
            0,
            G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
            G_TX_NOMASK, G_TX_NOMASK,
            G_TX_NOLOD, G_TX_NOLOD
        );
        break;
    }
    return dl;
}

extern Struct807122B4_unk4* D_global_asm_807FDAB0;
extern s16 D_global_asm_807FDAB4;

Gfx* func_global_asm_80710CA0(Gfx* dl, Actor* arg1) {
    u16 temp_s0;
    u16 var_s6;
    CameraPaad* temp_a2;
    f32 sp108[4][4];
    f32 spC8[4][4];
    f32 temp_f0;
    f32 var_f2;
    u8 spBF;
    u8 spBE;
    s16 var_s5 = 0x80;
    Struct807122B4_unk4* temp_s0_2;

    temp_s0 = D_global_asm_807550E0->unk0;
    temp_a2 = D_global_asm_807F5D10->AAD_as_array[0];
    spBE = FALSE;
    spBF = FALSE;
    var_s6 = 0;
    if ((gPlayerPointer->control_state == 3) || (gPlayerPointer->control_state == 5)) {
        temp_f0 = D_global_asm_807F5D10->distance_from_floor;
        if (temp_f0 > 180.0f) {
            var_f2 = 0.0f;
        } else {
            var_f2 = 180.0f - temp_f0;
        }
        D_global_asm_807FD9EC = var_f2 * 0.02 * 240.0;
    } else {
        D_global_asm_807FD9EC = 240.0f;
    }
    if (gPlayerPointer->control_state == 0x42) {
        if ((extra_player_info_pointer->unkBC == 0x62) || (extra_player_info_pointer->unkBC == 0x88)) {
            spBE = TRUE;
        }
    }
    if ((temp_a2->unkFA != 0) && (character_change_array->look_at_eye[1] < (temp_a2->unk90 + 3.0f))) {
        spBF = TRUE;
    }
    gDPPipeSync(dl++);
    gSPDisplayList(dl++, &D_1000118);
    gSPDisplayList(dl++, &D_1000020);
    gSPMatrix(dl++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPTexture(dl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetTextureFilter(dl++, G_TF_BILERP);
    gDPSetRenderMode(dl++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    
    if (D_global_asm_80755264[D_global_asm_807FDA1C].unk0 == 1) {
        dl = func_global_asm_807105D4(dl, 0);
    }
    while ((--var_s5 >= 0) && (var_s6 != temp_s0)) {
        temp_s0_2 = &D_global_asm_807550E0->unk4[var_s5];
        D_global_asm_807FDAB0 = temp_s0_2;
        D_global_asm_807FDAB4 = D_global_asm_807FDA1E;
        if ((temp_s0_2->unkB0 != 0) && (((temp_s0_2->unk0 == -1)) || (func_global_asm_806522CC(temp_s0_2->unk8, temp_s0_2->unkC, temp_s0_2->unk0))) && (!spBF) && (!spBE)) {
            gDPSetPrimColor(dl++, 0, 0, D_global_asm_807FDA1B, D_global_asm_807FDA1B, D_global_asm_807FDA1B, temp_s0_2->unkB1);
            if (D_global_asm_807FDA1C == 4) {
                switch (temp_s0_2->unk20) {
                    case 8:
                    case 10:
                    case 12:
                        dl = func_global_asm_807105D4(dl, ((temp_s0_2->unkB2++ >> 2) % 8) + 2);
                        break;
                    case 15:
                    case 18:
                    case 22:
                        dl = func_global_asm_807105D4(dl, 0);
                        break;
                    default:
                        dl = func_global_asm_807105D4(dl, 1);
                        break;
                }
            } else {
                if (D_global_asm_80755264[D_global_asm_807FDA1C].unk0 > 1) {
                    dl = func_global_asm_807105D4(dl, temp_s0_2->unkB2++ % D_global_asm_80755264[D_global_asm_807FDA1C].unk0);
                }
            }

            guScaleF(sp108, temp_s0_2->unk10 * 4.0, ABS_D(temp_s0_2->unk10 * 4.0), 1.0f);
            switch (D_global_asm_807FDA1C) {
                case 3:
                    temp_s0_2->unk22 += temp_s0_2->unk28;
                    func_global_asm_80612CA0(spC8, temp_s0_2->unk22);
                    break;
                case 4:
                    func_global_asm_80612CA0(spC8, temp_s0_2->unk24);
                    break;
                default:
                    func_global_asm_80612CA0(spC8, D_global_asm_807FDA1E);
                    break;
            }
            guMtxCatF(sp108, spC8, sp108);
            guTranslateF(spC8, temp_s0_2->unk8 * 4.0, temp_s0_2->unkC * 4.0, -50.0f);
            guMtxCatF(sp108, spC8, sp108);
            guMtxF2L(sp108, &temp_s0_2->unk30[D_global_asm_807444FC]);
            gSPMatrix(dl++, &temp_s0_2->unk30[D_global_asm_807444FC], G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPVertex(dl++, osVirtualToPhysical(D_global_asm_807FDA20), 4, 0);
            gSP2Triangles(dl++, 0, 1, 2, 0, 0, 2, 3, 0);
            gDPPipeSync(dl++);
        }
        if (temp_s0_2->unkB0) {
            var_s6++;
#ifdef TARGET_PC
            // the table's functions return u8 (Struct80755264.unk10); x86 sets only the low byte
            if ((u8)D_global_asm_807FDA24(temp_s0_2) || (temp_s0_2->unk10 < 0.01)) {
#else
            if (D_global_asm_807FDA24(temp_s0_2) || (temp_s0_2->unk10 < 0.01)) {
#endif
                temp_s0_2->unkB0 = 0U;
                D_global_asm_807FDA30[++D_global_asm_807FDA1A] = var_s5;
                D_global_asm_807550E0->unk0--;
            }
        }
    }
    return dl;
}

extern f64 D_global_asm_8075E550;
extern f64 D_global_asm_8075E558;
extern f64 D_global_asm_8075E560;
extern f64 D_global_asm_8075E568;
extern f32 *D_global_asm_8076A0B4;

void func_global_asm_80711410(f32 arg0, s16 arg1, f32 arg2, s16 arg3, f32 arg4) {
    f32 temp_f22;
    f64 temp_f12;
    s32 i;
    s32 var_s5;

    if (global_properties_bitfield & 0x10) {
        D_global_asm_807FDA1E = func_global_asm_80612D10(character_change_array->unk2C4) * arg1;
        temp_f12 = ((f64) arg0 * ((f32) 255.0)) / 3.9;
        D_global_asm_8077058C = MIN(255.0, temp_f12) * arg2;
        if ((f64) arg0 < 1.0) {
            arg0 = arg0 * 100.0f;
            var_s5 = (RandClamp(32767) % 100) < arg0 ? 1 : 0;
        } else {
            var_s5 = arg0;
        }
        D_global_asm_807FDA1B = (*D_global_asm_8076A0B4 * 100.0f) + 100.0f;
        for (i = 0; i < var_s5; i++) {
            temp_f22 = RandClamp(32767) % 320;
            func_global_asm_8070F5CC(0, arg3,
                                     ((((f32) ((RandClamp(32767) % 125) / 800.0)) + 0.1) * 2.5) * arg4,
                                     temp_f22, -0xA, 90.0f * arg4);
        }

        if (D_global_asm_807550E0->unk0 != 0) {
            addActorToTextOverlayRenderArray(func_global_asm_80710CA0, 0, 1);
        }
    }
}

void func_global_asm_80711950(f32 arg0, s16 arg1, s16 arg2) {
    f64 var_f18;
    f32 new_var;
    s32 var_s0;
    s32 var_s4;
    u32 temp_hi;
    s32 r;

    if (global_properties_bitfield & 0x10) {
        D_global_asm_807FDA1E = func_global_asm_80612D10(character_change_array->unk2C4) * ((f32) arg1);
        if (arg0 < 1.0) {
            arg0 = arg0 * 100.0f;
            r = (func_global_asm_806119A0() / 10000U) % 100U;
            if (r < arg0) {
                var_s4 = 1;
            } else {
                var_s4 = 0;
            }
        } else {
            var_s4 = arg0;
        }
        D_global_asm_807FDA1B = 0xFF;
        var_s0 = 0;
        for (var_s0 = 0; var_s0 < var_s4; var_s0++) {
            var_f18 = (func_global_asm_806119A0() / 10000U) % 125U;
            new_var = (f32) (var_f18 / 1000.0);
            func_global_asm_8070F5CC(1, arg2, new_var + 0.075, (func_global_asm_806119A0() / 10000U) % 320U, -0xA, 0xC8U);
        }

        if (D_global_asm_807550E0->unk0 != 0) {
            addActorToTextOverlayRenderArray(func_global_asm_80710CA0, NULL, 1U);
        }
    }
}

void func_global_asm_80711BD0(f32 arg0, s16 arg1, s16 arg2, u8 arg3) {
    f32 var_f20;
    s32 var_s0;
    s32 var_s1;

    if ((global_properties_bitfield & 0x10) == 0) return;
    if ((arg3 == 3) && (RandChance(0.015))) {
        func_global_asm_807149FC(-1);
        func_global_asm_8071498C(func_global_asm_8071F444);
        func_global_asm_8071495C();
        drawSpriteAtPosition(&D_global_asm_807212E0,
            (RandClamp(100) * 0.01) + 0.4,
            RandClamp(320), 0.0f, -5.0f);
    }
    D_global_asm_807FDA1E = func_global_asm_80612D10(character_change_array->unk2C4) * arg1;
    if (arg0 < 1.0) {
        arg0 *= 100.0f;
        if ((s32)((u32) (func_global_asm_806119A0() / 10000U) % 100U) < arg0) {
            var_s1 = 1;
        } else {
            var_s1 = 0;
        }
    } else {
        var_s1 = arg0;
    }
    D_global_asm_807FDA1B = 0xFF;
    for (var_s0 = 0; var_s0 < var_s1; var_s0++) {
        var_f20 = (RandClamp(32767) % 80) * 0.005;
        if (D_global_asm_807FDA1C != 3) {
            var_f20 = MIN(MAX(var_f20 * 3.0, 0.3), 2.0);
        }
        var_f20 += 0.2;
        if ((D_global_asm_807FDA1C == 4) && (RandClamp(100) >= 0x33)) {
            var_f20 *= -1.0f;
        }
        func_global_asm_8070F5CC(arg3, arg2, var_f20, ((u32) (func_global_asm_806119A0() / 10000U) % 320U), -0xA, 0xC8U);
    }
    if (D_global_asm_807550E0->unk0 != 0) {
        addActorToTextOverlayRenderArray(func_global_asm_80710CA0, NULL, 1U);
    }
}

void func_global_asm_80711F90(f32 arg0, s16 arg1, f32 arg2, s16 arg3, f32 arg4) {
    f32 temp_f22;
    s32 i;
    s32 var_s4;

    D_global_asm_807FDA1E = func_global_asm_80612D10(character_change_array->unk2C4) * arg1;
    if (arg0 < 1.0) {
        arg0 = arg0 * 100.0f;
        if ((RandClamp(32767) % 100) < arg0) {
            var_s4 = 1;
        } else {
            var_s4 = 0;
        }
    } else {
        var_s4 = arg0;
    }
    D_global_asm_807FDA1B = 0xFF;
    for (i = 0; i < var_s4; i++) {
        temp_f22 = RandClamp(0x7FFF) % 320;
        func_global_asm_8070F5CC(2, arg3, ((((f32) (((RandClamp(0x7FFF)) % 125) / 800.0)) + 0.1) * 2.5) * arg4, temp_f22, -0xA, 0xFF);
    }
    if (D_global_asm_807550E0->unk0 != 0) {
        addActorToTextOverlayRenderArray(func_global_asm_80710CA0, NULL, 1);
    }
}

s32 func_global_asm_807122B4(void) {
    s16 i;

    if (D_global_asm_807550E0->unk0 != 0) {
        D_global_asm_8077058C = D_global_asm_8077058C * 0.9;
        addActorToTextOverlayRenderArray(func_global_asm_80710CA0, NULL, 1);
        return FALSE;
    }
    if (D_global_asm_807FDA1C != 6) {
        D_global_asm_8077058C = 0;
        func_global_asm_8061134C(D_global_asm_807550E0->unk4);
        for (i = 0; i < D_global_asm_80755264[D_global_asm_807FDA1C].unk0; i++) {
            func_global_asm_8066B434(D_global_asm_807FD9F0[i], 0x34A, 0x64);
        }
        D_global_asm_807FDA1C = 6;
        D_global_asm_807FDA28 = 0;
        return TRUE;
    }
    // BUG: Missing return?
}

void func_global_asm_80712490(Maps newMap, s32 newExit, u8 newGameMode) {
    func_global_asm_805FF378(newMap, newExit);
    game_mode = newGameMode;
}

void func_global_asm_807124B8(Maps newMap, s32 cutsceneIndex, u8 newGameMode) {
    if (!func_global_asm_80712798()) {
        func_global_asm_805FF158(0);
        func_global_asm_80712490(newMap, D_global_asm_8075536C, newGameMode);
        D_global_asm_80755338 = 1;
        D_global_asm_8075533C = cutsceneIndex;
        D_global_asm_8075536C = 0;
    }
}

void func_global_asm_80712524(Maps newMap, s32 cutsceneIndex) {
    func_global_asm_807124B8(newMap, cutsceneIndex, game_mode);
}

// getHelmTimerStartTime()
s32 func_global_asm_80712548(void) {
    // Count blueprints turned + 10
    return countSetFlags(PERMFLAG_ITEM_GB_JAPES_BLUEPRINT_DK, 40, FLAG_TYPE_PERMANENT) + 10;
}

extern Struct80755340 D_global_asm_80755340;
extern u16 D_global_asm_80755358[];

void func_global_asm_80712574(void) {
    u32 i;
    s32 found;

    found = FALSE;
    D_global_asm_80755340.unk10 = 1;
    D_global_asm_80755340.unk11 = 0;
    D_global_asm_80755340.unk0 = osGetTime();
    D_global_asm_80755340.unkC = func_global_asm_80712548() * 0x3C;
    for (i = 0; i < 10 && !found; i++) {
        if (D_global_asm_80755358[i] < D_global_asm_80755340.unkC) {
            D_global_asm_80755340.unk11 = i;
            found = TRUE;
        }
    }
}

void func_global_asm_8071261C(void) {
    D_global_asm_80755340.unk10 = 0;
}

u8 func_global_asm_80712628(void) {
    return D_global_asm_80755340.unk10;
}

void func_global_asm_80712634(Maps newMap, s32 arg1) {
    func_global_asm_807124B8(newMap, arg1, GAME_MODE_DK_THEATRE);
    D_global_asm_80755330 = 0;
}

// TODO: Why can't this return s32?
int gameIsInDKTheatreMode(void) {
    return game_mode_copy == GAME_MODE_DK_THEATRE || game_mode == GAME_MODE_DK_THEATRE;
}

void func_global_asm_8071268C(void) {
    if (game_mode_copy == GAME_MODE_DK_THEATRE) {
        D_global_asm_80755330 = 1;
    }
}

void func_global_asm_807126B0(Maps newMap, s32 newExit, s32 characterIndex, s8 moves, s8 simianSlam, s8 instrument, s8 melons) {
    s32 kongIndex;

    current_character_index[0] = characterIndex;
    D_global_asm_807FC950[0].melons = melons;
    D_global_asm_807FC950[0].health = melons * 4;

    for (kongIndex = 0; kongIndex < 5; kongIndex++) {
        D_global_asm_807FC950[0].character_progress[kongIndex].moves = moves;
        D_global_asm_807FC950[0].character_progress[kongIndex].simian_slam = simianSlam;
        D_global_asm_807FC950[0].character_progress[kongIndex].instrument = instrument;
    }

    func_global_asm_80712490(newMap, newExit, GAME_MODE_MYSTERY_MENU_MINIGAME);
}

void func_global_asm_80712774(Maps newMap) {
    func_global_asm_80712490(newMap, 0, GAME_MODE_SNIDES_BONUS_GAME);
}

s32 func_global_asm_80712798(void) {
    return game_mode_copy != game_mode;
}

void func_global_asm_807127B4(void) {
    func_global_asm_805FFFC8();
    // Dummy flag to give the game over cutscene in the mystery menu
    setFlag(PERMFLAG_PROGRESS_HAS_QUIT_GAME, TRUE, FLAG_TYPE_PERMANENT);
    func_global_asm_807124B8(MAP_HELM_LEVEL_INTROS_GAME_OVER, 0x17, GAME_MODE_QUIT_GAME); // initMapFade()
}

void func_global_asm_807127F4(s32 isDKTheatre) {
    u8 newGameMode;

    if (!isDKTheatre) {
        newGameMode = GAME_MODE_END_SEQUENCE;
    } else {
        newGameMode = GAME_MODE_END_SEQUENCE_DK_THEATRE;
    }
    func_global_asm_807124B8(MAP_DK_ISLES_DK_THEATRE, 0xB, newGameMode); // initMapFade()
    D_global_asm_80750754 = -2;
}

void func_global_asm_80712830(Actor *arg0, s32 exit) {
    Actor *temp_a2; // TODO: This is just padding too... hmm
    Maps map;
    s32 stackpad;
    Maps sp20;
    s32 sp1C;

    func_global_asm_80709464(exit);
    if (D_global_asm_807FBB64 & 1) {
        arg0->control_state_progress++;
        if (D_global_asm_807FBB68 & 2) {
            // K. Rool: Reset Tiny Phase Progress Flags and Round Counter
            setFlag(TEMPFLAG_RESET_TINY_PHASE, TRUE, FLAG_TYPE_TEMPORARY);
            map = MAP_DK_ISLES_OVERWORLD;
            exit = 0xC;
        } else {
            map = MAP_TROFF_N_SCOFF;
            if (current_map == MAP_FUNGI_SPIDER) {
                map = MAP_FUNGI_REAR_PART_OF_MILL;
                exit = 1;
            } else {
                exit = 2;
            }
        }
        func_global_asm_805FF378(map, exit);
        return;
    }
    if (D_global_asm_807FBB64 & 0x400) {
        arg0->control_state_progress++;
#ifdef TARGET_PC
        // No barrel to return to (warp menu): don't load a garbage map number.
        if (!func_global_asm_805FF800(&sp20, &sp1C)) {
            sp20 = MAP_DK_ISLES_OVERWORLD;
            sp1C = 0;
        }
#else
        func_global_asm_805FF800(&sp20, &sp1C);
#endif
        func_global_asm_805FF378(sp20, sp1C);
        return;
    }
    if (cc_number_of_players >= 2) {
        func_multiplayer_80026D40(arg0, exit);
    } else {
        func_global_asm_805FF1B0(exit);
    }
}

void func_global_asm_80712944(OSContPad *arg0) {
    s32 i;

    func_global_asm_8060AC34(arg0); // wrapper for subdragHookFunction()
    for (i = 0; i < 4; i++) {
        arg0[i].stick_x &= D_global_asm_8075530C;
        arg0[i].stick_y &= D_global_asm_80755310;
        arg0[i].button &= D_global_asm_80755308;
    }
}

extern OSTime D_global_asm_807445B8;
extern OSTime D_global_asm_807445C0;
extern s8 D_global_asm_80746B60;
extern s32 D_global_asm_80755320;
extern s8 D_global_asm_80755324;

void func_global_asm_80712A40(void) {
    OSTime delta;

    func_global_asm_8060B6CC();
    if ((game_mode == 3) || (game_mode == 4)) {
        func_global_asm_806119F0(0x8E32B6F7U);
        D_global_asm_80746B60 = 1;
    } else {
        func_global_asm_806119F0(osGetTime());
        D_global_asm_80746B60 = 0;
    }
    D_global_asm_8075530C = 0;
    D_global_asm_80755310 = 0;
    game_mode_copy = game_mode;
    D_global_asm_80755324 = 0;
    D_global_asm_80755320 = 0;
    if (global_properties_bitfield & 2) {
        delta = osGetTime() - D_global_asm_807445C0;
        D_global_asm_807445B8 += delta;
        if (D_global_asm_80755340.unk10 != 0) {
            D_global_asm_80755340.unk0 += delta;
        }
    }
}
