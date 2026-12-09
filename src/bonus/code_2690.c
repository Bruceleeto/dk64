#include "common.h"

// .data
static s16 D_bonus_8002D8C0[] = {
    0x01B3,
    0x01B4,
    0x01B5,
    0x0000,
};

static s16 D_bonus_8002D8C8[] = {
    0x0004,
    0x0001,
    0x0006,
    0x0009,
    0x000C,
    0x00D5,
};

static s16 D_bonus_8002D8D4[] = {
    0x0336,
    0x0339,
    0x0342,
    0x033F,
    0x033C,
    0xFFFF,
};

static s16 D_bonus_8002D8E0[] = {
    0x0338,
    0x033B,
    0x0344,
    0x0341,
    0x033E,
    0xFFFF,
};

static s16 D_bonus_8002D8EC[] = {
    0x022C,
    0x029B,
    0x00B9,
    0x00C2,
};

static s8 D_bonus_8002D8F4 = 0x32;

static s16 D_bonus_8002D8F8 = 0;

static s16 D_bonus_8002D8FC = 0;

static s16 D_bonus_8002D900[] = {0, 0};

static s8 D_bonus_8002D904 = 0;

static s32 D_bonus_8002D908 = 0; // Padding, unused

static f32 D_bonus_8002D90C = 0.0f;

typedef struct {
    u8 unk0[0x1E - 0];
    s16 unk1E;
    s16 unk20;
} AAD_80026690;

Gfx *func_bonus_80026690(Gfx *dl, Actor *arg1) {
    f32 temp_f20;
    s16 sp6A;
    s16 sp68;
    AAD_80026690 *aaD;

    aaD = arg1->additional_actor_data;
    sp6A = aaD->unk1E;
    sp68 = aaD->unk20;
    gDPPipeSync(dl++);
    gDPSetCombineMode(dl++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gSPDisplayList(dl++, &D_1000118);
    temp_f20 = 3.2f;
    gSPMatrix(dl++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);

    dl =   displayImage(dl, (((object_timer / 2U) % 12U) + 0x83), 0, 2, 0x20, 0x10, (s16)(sp6A - 0x34), (s16)(sp68 - 0x34), temp_f20, temp_f20, 0xE1, 0.0f);
    dl =   displayImage(dl, (((object_timer / 2U) % 12U) + 0x83), 0, 2, 0x20, 0x10, (s16)(sp6A + 0x34), (s16)(sp68 - 0x34), temp_f20, temp_f20, 0x13B, 0.0f);
    dl =   displayImage(dl, (((object_timer / 2U) % 12U) + 0x83), 0, 2, 0x20, 0x10, (s16)(sp6A + 0x34), (s16)(sp68 + 0x34), temp_f20, temp_f20, 0x2D, 0.0f);
    return displayImage(dl, (((object_timer / 2U) % 12U) + 0x83), 0, 2, 0x20, 0x10, (s16)(sp6A - 0x34), (s16)(sp68 + 0x34), temp_f20, temp_f20, 0x87, 0.0f);
}

extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;

typedef struct KremlingKoshAAD {
    void* sprite[5];
    u8 unk14[0x1E - 0x14];
    s16 x;
    s16 y;
    u8 unk22;
    u8 timer;
    u8 unk24;
    u8 unk25;
    u8 unk26;
} KremlingKoshAAD;

typedef struct KremlingKoshInit {
    Actor* slots[8];
    s16 hit_requirement;
    s16 hit_requirement_hud;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 no_spawn_percent;
    u8 green_chance;
    u8 time_limit;
    u8 unk2A[2];
    f32 unk2C;
} KremlingKoshInit;

Gfx *func_bonus_80026940(Gfx *dl, Actor *KoshController) {
    s32 pad7C;
    KremlingKoshInit *init;
    s32 pad74;
    s32 pad70;
    s32 pad68;
    s32 pad68_0;
    u8 *text_str;
    s32 pad[0x6];
    s32 x;
    KremlingKoshAAD *aad;
    s8 *sp64;
    s32 style_height_0;
    s32 style_height_1;
    s32 x_0;
    s32 pad30;
    s32 pad2C;
    

    aad = KoshController->additional_actor_data;
    init = KoshController->unk178;
    if ((KoshController->control_state == 0) && (aad->unk26 != 0)) {
        dl = func_bonus_80026690(dl, KoshController);
    }
    gSPDisplayList(dl++, &D_1000118);
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0xC8, 0xC8, 0xC8, 0xFF);
    gDPSetCombineMode(dl++, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
    gDPSetRenderMode(dl++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    if (KoshController->control_state != 1) {
        dl = func_global_asm_806FE078(dl, init->unk25, 8, 30.0f, 36.0f, 0.0f, 1.5f);
        dl = func_global_asm_8068DC54(
            dl,
            0x26,
            0x32,
            &init->hit_requirement,
            init->hit_requirement_hud,
            &init->unk24);
    }
    if (aad->unk25 != 0) {
        x = D_global_asm_80744490 >> 1;
        text_str = getTextString(0x1AU, 6, 1);
        gDPPipeSync(dl++);
        gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetPrimColor(dl++, 0, 0, 0x00, 0x00, 0x00, aad->unk25);
        gDPSetCombineLERP(dl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        x -= (getCenterOfString(1, text_str) >> 1);
        style_height_0 = func_global_asm_806FD894(1);
        dl = printStyledText(
            dl, 1,
            x * 4,
            ((D_global_asm_80744494 - style_height_0) * 2),
            text_str,
            1U);
        aad->unk25 -= MIN(aad->unk25, 8);
    }
    if (aad->unk24 != 0) {
        x_0 = D_global_asm_80744490 >> 1;
        text_str = getTextString(0x1AU, 8, 1);
        gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetPrimColor(dl++, 0, 0, 0x00, 0x00, 0x00, aad->unk24);
        gDPSetCombineLERP(dl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        x_0 -= getCenterOfString(1, text_str) >> 1;
        dl = printStyledText(
            dl,
            1,
            x_0 * 4,
            ((func_global_asm_806FD894(1) + D_global_asm_80744494) * 2),
            text_str,
            1U);
        aad->unk24 -= MIN(aad->unk24, 8);
    }
    return dl;
}

typedef struct TTTAAD_0 {
    u8 pad0[0x24];
    u8 unk24;
    u8 unk25;
    u8 unk26;
} TTTAAD_0;

typedef struct TTTAAD_1 {
    Actor *unk0[6];
} TTTAAD_1;

typedef struct TempAAD1 {
    u8 unk0[4];
    Actor *unk4;
} TempAAD1;

typedef struct TempAAD2 {
    u8 unk0[5];
    u8 unk5;
    u8 pad6[2];
    s16 unk8;
} TempAAD2;

Gfx *func_bonus_80026CF0(Gfx *dl, Actor *arg1) {
    TTTAAD_0 *aad0;
    TTTAAD_1 *aad1; // 50
    s32 temp_s1;
    s32 i;
    s32 var_s5;
    s8 *temp_v0;
    s16 temp_a0;
    u8 temp_v1;
    Actor *temp_s1_5;
    Actor *tempactor;
    TempAAD2 *temp_s2_2;
    TempAAD1 *temp;
    u8 *str;
    u8 temp1;

    var_s5 = FALSE;
    aad0 = arg1->AAD_as_array[0];
    aad1 = arg1->AAD_as_array[1];
    if ((arg1->control_state == 0) && (aad0->unk26 != 0)) {
        dl = func_bonus_80026690(dl, arg1);
    }
    if (aad0->unk25) {
        temp_s1 = D_global_asm_80744490 >> 1;
        temp_v0 = getTextString(0x1AU, 6, 1);
        gDPPipeSync(dl++);
        gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetPrimColor(dl++, 0, 0, 0x00, 0x00, 0x00, aad0->unk25);
        gDPSetCombineLERP(dl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        temp_s1 -= (getCenterOfString(1, temp_v0) >> 1);
        temp1 = func_global_asm_806FD894(1);
        dl = printStyledText(dl, 1,
            temp_s1 * 4,
            (D_global_asm_80744494 - temp1) * 2,
            temp_v0, 1U);
        aad0->unk25 = aad0->unk25 - MIN(aad0->unk25, 8);
    }
    if (aad0->unk24) {
        temp_s1 = D_global_asm_80744490 >> 1;
        temp_v0 = getTextString(0x1AU, 7, 1);
        gDPPipeSync(dl++);
        gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetPrimColor(dl++, 0, 0, 0x00, 0x00, 0x00, aad0->unk24);
        gDPSetCombineLERP(dl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        temp_s1 -= (getCenterOfString(1, temp_v0) >> 1);
        temp1 = func_global_asm_806FD894(1);
        dl = printStyledText(dl, 1, 
            temp_s1 * 4,
            (temp1 + D_global_asm_80744494) * 2,
            temp_v0, 1U);
        aad0->unk24 = aad0->unk24 - MIN(aad0->unk24, 8);
    }
    for (i = 0; i < 6; i++) {
        tempactor = aad1->unk0[i];
        temp = tempactor->AAD_as_array[0];
        temp_s1_5 = temp->unk4;
        temp_s2_2 = temp_s1_5->AAD_as_array[0];
        if ((temp_s2_2->unk5 != 0) && (arg1->control_state == 0)) {
            if (temp_s2_2->unk8 < 0) {
                str = getTextString(0x1AU, 9, 1);
                temp_s2_2->unk8 = func_global_asm_806FDB8C(1, str, 9,
                    temp_s1_5->x_position * 0.25,
                    temp_s1_5->y_position * 0.25,
                    temp_s1_5->z_position * 0.25);
            }
            if (!var_s5) {
                gSPDisplayList(dl++, &D_1000118);
                gDPPipeSync(dl++);
                gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
                gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
                gDPSetRenderMode(dl++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);
                gSPSetGeometryMode(dl++, G_SHADE | G_SHADING_SMOOTH);
                gDPSetCycleType(dl++, G_CYC_1CYCLE);
                gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                var_s5 = TRUE;
            }
            dl = func_global_asm_806FE078(dl, 
                temp_s2_2->unk8,
                9,
                temp_s1_5->x_position,
                temp_s1_5->y_position + 20.0f,
                temp_s1_5->z_position,
                0.1f);
        } else {
            if (temp_s2_2->unk8 >= 0) {
                func_global_asm_806FDAEC(temp_s2_2->unk8);
                temp_s2_2->unk8 = -1;
            }
        }
    }
    return dl;
}

typedef struct {
    Actor* unk0[4]; // Used, might be bigger
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    u8 unk28; // Used
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    f32 unk2C; // Used
} Struct800271B4;
typedef struct {
    Struct800271B4* unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
} AAD_bonus_800271B4;

void func_bonus_800271B4(s16 arg0, s16 arg1, s16 arg2, u8 arg3, Struct800271B4 *arg4) {
    u8 var_a3;
    AAD_bonus_800271B4 *temp_v1;

    var_a3 = arg4->unk28 < RandClamp(100) ? 1 : 0;
    if (spawnActor(ACTOR_MINIGAME_KREMLING, var_a3 ? 0x32 : 0x33)) {
        temp_v1 = gLastSpawnedActor->additional_actor_data;
        playActorAnimation(gLastSpawnedActor, var_a3 ? 0x211 : 0x20F);
        func_global_asm_80614D00(gLastSpawnedActor, arg4->unk2C, 0);
        gLastSpawnedActor->x_position = arg0;
        gLastSpawnedActor->y_position = arg1 - 0x19;
        gLastSpawnedActor->z_position = arg2;
        gLastSpawnedActor->y_rotation = 0xC00;
        temp_v1->unk9 = arg3;
        temp_v1->unk8 = var_a3;
        temp_v1->unk0 = arg4;
        arg4->unk0[arg3] = gLastSpawnedActor;
    }
}

typedef struct bonus_struct_0 {
    u8 pad0[0x9];
    u8 unk9;
} BonusStruct0;

typedef struct {
    s32 unk0[8]; //is this array 8 in size?
    u16 unk20;
    s16 unk22; // Used
    u8 unk24;
    u8 unk25; // Used
    u16 unk26;
} AAD_bonus_800284C0_unk0;

typedef struct {
    AAD_bonus_800284C0_unk0 *unk0; // Used
    u32 unk4;
    u8 unk8; // Used
    u8 unk9;
} AAD_bonus_800284C0;

void func_bonus_80027308(AAD_bonus_800284C0 *arg0, AAD_bonus_800284C0_unk0 *arg1) {
    arg1->unk0[arg0->unk9] = 0;
    deleteActor(gCurrentActorPointer);
}

typedef struct {
    s32 unk0;
    void *unk4[1];
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s8 unk18[1];
} Struct8002733C;

void func_bonus_8002733C(Struct8002733C *arg0) {
    s16 i;
    s16 x;

    x = 280;
    for (i = 0; i < 5; i++) {
        if (arg0->unk4[i] != NULL) {
            func_global_asm_80715908(arg0->unk4[i]);
        }
        arg0->unk18[i] = 0;
        func_global_asm_8071495C();
        func_global_asm_807149FC(-1);
        func_global_asm_80714998(2);
        func_global_asm_80714944(i * 3);
        func_global_asm_8071498C(func_global_asm_8071A038);
        func_global_asm_80714950(&arg0->unk18[i]);
        arg0->unk4[i] = drawSpriteAtPosition(&D_global_asm_8071FFD4, 1.0f, x, 210.0f, -10.0f);
        x -= 30;
    }
    playSound(0x3E4, 0x7FFF, 63.0f, 1.0f, 5, 0);
}

void func_bonus_800274A0(f32 arg0, f32 arg1, f32 arg2) {
    playSound(0x59, 0x7FFF, 63.0f, 1.0f, 0x1E, 0);
    func_global_asm_806907F0(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position - 10.0f, gCurrentActorPointer->z_position);
    func_global_asm_80690A28(0x23, 1, 0.6f, arg0, arg1, arg2, 385.0f, gCurrentActorPointer);
}

extern Struct807FD610 D_global_asm_807FD610[];

typedef struct {
    s32 unk0;
    s32 unk4[1];
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 unk18[1]; // Used
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    s16 unk1C;
    s16 unk1E; // Used
    s16 unk20; // Used
    u8 unk22; // Used
    u8 unk23; // Used
    s16 unk24;
    s8 unk26; // Used
    s8 unk27;
    s32 unk28;
    s32 unk2C;
} AAD_bonus_80027548;

u8 func_bonus_80027548(f32 arg0, f32 arg1, f32 arg2) {
    AAD_bonus_80027548 *aaD;
    f32 sp4C[3];
    f32 d;
    s16 i;
    u8 unk;
    u8 sp40;

    aaD = gCurrentActorPointer->additional_actor_data;
    sp40 = 0;
    aaD->unk26 = 1;
    func_global_asm_80626F8C(arg0, arg1, arg2, &sp4C[2], &sp4C[1], 0, 4.0f, 0);
    aaD->unk1E = sp4C[2];
    aaD->unk20 = sp4C[1];
    gCurrentActorPointer->y_rotation = func_global_asm_806CC190(gCurrentActorPointer->y_rotation, func_global_asm_80665DE0(arg0, arg2, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position), 10.0f);
    d = sqrtf(SQ(gCurrentActorPointer->x_position - arg0) + SQ(gCurrentActorPointer->z_position - arg2));
    gCurrentActorPointer->z_rotation = func_global_asm_806CC190(gCurrentActorPointer->z_rotation, ((func_global_asm_80611BB4(gCurrentActorPointer->y_position - arg1, d) * 2048.0) / M_PIF) + 150.0, 5.0f);
    if ((D_global_asm_807FD610[0].unk2C & 0xE000) && (gCurrentActorPointer->control_state == 0)) {
        sp40 = 1;
        if (aaD->unk22) {
            if ((aaD->unk23) && (!aaD->unk18[0])) {
                s16 i;
                func_bonus_800274A0(arg0, arg1, arg2);
                aaD->unk23--;
                func_global_asm_80715908(aaD->unk4[aaD->unk23]);
                func_global_asm_8060E7EC(0, 0xFF, 3);
                aaD->unk4[aaD->unk23] = 0;
                for (i = 0; i < aaD->unk23; i++) {
                    aaD->unk18[i] = 0xA;
                }
            } else if ((!aaD->unk23) && (gCurrentActorPointer->control_state_progress == 0)) {
                sp40 = 2;
                gCurrentActorPointer->control_state_progress = 1;
            }
        } else if (aaD->unk23 < 5) {
            aaD->unk23 = 5;
            func_bonus_8002733C(aaD);
            gCurrentActorPointer->control_state_progress = 0;
        }
    }
    return sp40;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
} AAD_bonus_800277F8;

typedef struct {
    s32 unk0[4]; // TODO: Might be bigger
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 unk20;
    s16 unk22;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    f32 unk2C;
} A178_800277F8;

void func_global_asm_806A2A10(s16 arg0, s16 arg1, u8 arg2);

void func_bonus_800277F8(void) {
    AAD_bonus_800277F8 *aaD;
    A178_800277F8 *a178;
    f32 temp_f2;
    f32 var_f12;
    u8 temp_t2;
    Struct807F5FD4_unk0 *temp_v0;

    aaD = gCurrentActorPointer->additional_actor_data;
    a178 = ((A178_800277F8*)gCurrentActorPointer->unk178);
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        a178->unk25 = func_global_asm_806FDB8C(1, getTextString(0x1A, 2, 1), 8, 0.0f, 0.0f, 0.0f);
        func_global_asm_806FDAB8(a178->unk25, 0.0f);
        aaD->unk23 = 5;
        aaD->unk0 = -2;
        aaD->unk22 = 0;
        setAction(0x48, NULL, 0);
        func_global_asm_8061C464(extra_player_info_pointer->unk104, gCurrentActorPointer, 4, 0x800, -7, 0, 0x16, 0x2C, 4, 0, 0.05f);
        playCutscene(NULL, 0, 1);
        gCurrentActorPointer->z_rotation = 0x310;
        switch (current_map) {
            case MAP_KREMLING_KOSH_VERY_EASY:
                a178->unk27 = 0x55;
                a178->unk28 = 0x46;
                a178->unk2C = 0.85f;
                a178->unk20 = 0x12;
                a178->unk22 = a178->unk20;
                a178->unk29 = 0x3C;
                break;
            case MAP_KREMLING_KOSH_EASY:
                a178->unk27 = 0x5A;
                a178->unk28 = 0x46;
                a178->unk2C = 1.0f;
                a178->unk20 = 0x16;
                a178->unk22 = a178->unk20;
                a178->unk29 = 0x3C;
                break;
            case MAP_KREMLING_KOSH_NORMAL:
                a178->unk27 = 0x57;
                a178->unk28 = 0x50;
                a178->unk2C = 1.2f;
                a178->unk20 = 0x19;
                a178->unk22 = a178->unk20;
                a178->unk29 = 0x3C;
                break;
            case MAP_KREMLING_KOSH_HARD:
                a178->unk27 = 0x5C;
                a178->unk28 = 0x50;
                a178->unk2C = 1.3f;
                a178->unk20 = 0x1C;
                a178->unk22 = a178->unk20;
                a178->unk29 = 0x3C;
                break;
        }
    }
    if (aaD->unk0 > 0) {
        aaD->unk22 = 0;
        if ((gCurrentActorPointer->control_state == 0) && ((D_global_asm_807FD610->unk30 >= 0x1F) || (D_global_asm_807FD610->unk31 >= 0x1F))) {
            temp_f2 = ((func_global_asm_80611BB4(D_global_asm_807FD610->unk2F, D_global_asm_807FD610->unk2E) / MATH_2PI_F) * 8.0) + 5.5;
            var_f12 = temp_f2;
            if (temp_f2 > 9.0f) {
                var_f12 = temp_f2 - 8.0f;
            }
            aaD->unk22 = var_f12;
        }
        if (func_bonus_80027548(D_global_asm_807F5FD4->unk0[0][aaD->unk22].unk0, D_global_asm_807F5FD4->unk0[0][aaD->unk22].unk4, D_global_asm_807F5FD4->unk0[0][aaD->unk22].unk8) == 2) {
            aaD->unk25 = 0xFF;
            playSound(0x3BC, 0x7FFF, 63.0f, 1.0f, 0, 0);
        }
        switch (gCurrentActorPointer->control_state) {
            case 0x0:
                if (gCurrentActorPointer->unk11C->control_state == 5) {
                    gCurrentActorPointer->control_state = 0xFF;
                }
                if (a178->unk22 == 0) {
                    func_bonus_800264E0(0, 0);
                    playCutscene(NULL, 1, 0x11);
                    gCurrentActorPointer->control_state = 1;
                } else {
                    if (a178->unk27 < ((rand() >> 0xF) % 100)) {
                        temp_t2 = ((rand() >> 0xF) % 255) % 8;
                        if (a178->unk0[temp_t2] == 0) {
                            temp_v0 = &D_global_asm_807F5FD4->unk0[0][temp_t2 + 1];
                            func_bonus_800271B4(temp_v0->unk0, temp_v0->unk4, temp_v0->unk8, temp_t2, a178);
                        }
                    }
                }
                if ((gCurrentActorPointer->unk11C->control_state == 4) && (gCurrentActorPointer->unk11C->control_state_progress != 0xFF)) {
                    gCurrentActorPointer->control_state = 0xFE;
                }
                break;
            case 0xFE:
                aaD->unk24 = 0xFF;
                playSound(0x142, 0x7FFF, 63.0f, 1.0f, 0, 0);
                gCurrentActorPointer->control_state = 0;
                break;
            case 0xFF:
                func_bonus_800265C0(0, 5);
                playCutscene(NULL, 1, 0x11);
                gCurrentActorPointer->control_state = 1;
                break;
        }
    } else switch (aaD->unk0) {
        case -2:
            if (is_cutscene_active != 1) {
                aaD->unk0++;
                func_global_asm_806A2A10(0xDC, 0x2A, a178->unk29);
                loadText(gCurrentActorPointer, 0, 1);
            }
            break;
        case -1:
            if (!(gCurrentActorPointer->object_properties_bitfield & 0x02000000)) {
                aaD->unk0 = 1;
                func_global_asm_806A2B08(gCurrentActorPointer->unk11C);
                func_bonus_8002733C(aaD);
                playSong(8, 1.0f);
            }
            break;
    }
    if (aaD->unk0 >= -1) {
        addActorToTextOverlayRenderArray(func_bonus_80026940, gCurrentActorPointer, 3);
    }
    renderActor(gCurrentActorPointer, 0);
}

// TODO: Similar to above but for TTT
#if 1 // NMDRAFT func_bonus_80027F14
#pragma GLOBAL_ASM("asm/nonmatchings/bonus/code_2690/func_bonus_80027F14.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_bonus_80027F14(void) {
    void *sp3C;
    void *sp38;
    Actor *temp_a3_17;
    Actor *var_a3_252;
    Actor *var_v0_267;
    Struct807F5FD4_unk0 *temp_v1_203;
    f32 var_f0_206;
    f32 var_f14_204;
    s16 var_v0_138;
    u8 temp_v0_197;
    u8 temp_v0_215;
    u8 temp_v0_227;
    u8 temp_v1_254;
    u8 var_v1_271;
    void *temp_a0_233;
    void *var_t0_21;

    temp_a3_17 = gCurrentActorPointer;
    var_t0_21 = temp_a3_17->AAD_as_array[0];
    sp38 = temp_a3_17->AAD_as_array[1];
    if (!(temp_a3_17->object_properties_bitfield & 0x10)) {
        M2C_FIELD(var_t0_21, s8 *, 0x23) = 5;
        M2C_FIELD(var_t0_21, s16 *, 0) = -2;
        sp3C = var_t0_21;
        setAction(0x48, NULL, 0U);
        func_global_asm_8061C464(extra_player_info_pointer->unk104, gCurrentActorPointer, 4U, 0x800, 0x1A, 0, 0x1F, 0x15, 0x10, 0, 0.05f);
        playCutscene(NULL, 0, 1U);
        gCurrentActorPointer->z_rotation = 0x9A;
        switch (current_map) {                      /* switch 1; irregular */
        case MAP_TEETERING_TURTLE_TROUBLE_VERY_EASY: /* switch 1 */
            M2C_FIELD(sp38, u8 *, 0x1A) = 0x2DU;
            M2C_FIELD(sp38, s8 *, 0x1B) = 0x1E;
            M2C_FIELD(sp38, s8 *, 0x1C) = 0x46;
            M2C_FIELD(sp38, f32 *, 0x20) = 0.5f;
            break;
        case MAP_TEETERING_TURTLE_TROUBLE_EASY:     /* switch 1 */
            M2C_FIELD(sp38, u8 *, 0x1A) = 0x2DU;
            M2C_FIELD(sp38, s8 *, 0x1B) = 0x14;
            M2C_FIELD(sp38, s8 *, 0x1C) = 0x46;
            M2C_FIELD(sp38, f32 *, 0x20) = 0.8f;
            break;
        case MAP_TEETERING_TURTLE_TROUBLE_NORMAL:   /* switch 1 */
            M2C_FIELD(sp38, u8 *, 0x1A) = 0x3CU;
            M2C_FIELD(sp38, s8 *, 0x1B) = 0x14;
            M2C_FIELD(sp38, s8 *, 0x1C) = 0x46;
            M2C_FIELD(sp38, f32 *, 0x20) = 1.0f;
            break;
        case MAP_TEETERING_TURTLE_TROUBLE_HARD:     /* switch 1 */
            M2C_FIELD(sp38, u8 *, 0x1A) = 0x3CU;
            M2C_FIELD(sp38, s8 *, 0x1B) = 0x14;
            M2C_FIELD(sp38, s8 *, 0x1C) = 0x46;
            M2C_FIELD(sp38, f32 *, 0x20) = 1.5f;
            break;
        }
        func_bonus_80028648((ARG0_80028648 *) sp38);
        var_t0_21 = sp3C;
    }
    if (temp_a3_17->control_state == 0) {
        temp_a3_17->unk15F = 1;
    } else {
        temp_a3_17->unk15F = 0;
    }
    var_v0_138 = M2C_FIELD(var_t0_21, s16 *, 0);
    if (var_v0_138 > 0) {
        M2C_FIELD(var_t0_21, u8 *, 0x22) = 0U;
        if ((gCurrentActorPointer->control_state == 0) && (((s32) D_global_asm_807FD610->unk30 >= 0x1F) || ((s32) D_global_asm_807FD610->unk31 >= 0x1F))) {
            if (D_global_asm_807FD610->unk2F > 0) {
                if (D_global_asm_807FD610->unk2E < -0x28) {
                    M2C_FIELD(var_t0_21, u8 *, 0x22) = 1U;
                } else if (D_global_asm_807FD610->unk2E >= 0x29) {
                    M2C_FIELD(var_t0_21, u8 *, 0x22) = 3U;
                } else {
                    M2C_FIELD(var_t0_21, u8 *, 0x22) = 2U;
                }
            } else if (D_global_asm_807FD610->unk2E < -0x28) {
                M2C_FIELD(var_t0_21, u8 *, 0x22) = 4U;
            } else if (D_global_asm_807FD610->unk2E >= 0x29) {
                M2C_FIELD(var_t0_21, u8 *, 0x22) = 5U;
            } else {
                M2C_FIELD(var_t0_21, u8 *, 0x22) = 6U;
            }
        }
        temp_v0_197 = M2C_FIELD(var_t0_21, u8 *, 0x22);
        temp_v1_203 = &D_global_asm_807F5FD4->unk0[0][temp_v0_197];
        var_f14_204 = temp_v1_203->unk4;
        var_f0_206 = temp_v1_203->unk8;
        if (temp_v0_197 != 0) {
            var_f14_204 += 27.0f;
            var_f0_206 -= 8.0f;
        }
        sp3C = var_t0_21;
        temp_v0_215 = func_bonus_80027548(temp_v1_203->unk0, var_f14_204, var_f0_206);
        switch (temp_v0_215) {                      /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            temp_v0_227 = M2C_FIELD(sp3C, u8 *, 0x22);
            if (temp_v0_227 != 0) {
                temp_a0_233 = M2C_FIELD(M2C_FIELD((sp38 + (temp_v0_227 * 4)), void **, -4), void **, 0x174);
                if (M2C_FIELD(temp_a0_233, u8 *, 0x1C) == 0) {
                    M2C_FIELD(temp_a0_233, u8 *, 0x1C) = 6U;
                }
            }
            break;
        case 2:                                     /* switch 2 */
            M2C_FIELD(sp3C, s8 *, 0x25) = 0xFF;
            playSound(0x3BC, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
            break;
        }
        var_a3_252 = gCurrentActorPointer;
        temp_v1_254 = var_a3_252->control_state;
        switch (temp_v1_254) {                      /* switch 3; irregular */
        case 0x0:                                   /* switch 3 */
            var_v0_267 = var_a3_252->unk11C;
            var_v1_271 = var_v0_267->control_state;
            if (var_v1_271 == 5) {
                var_a3_252->control_state = 0xFF;
                var_a3_252 = gCurrentActorPointer;
                var_v0_267 = var_a3_252->unk11C;
                var_v1_271 = var_v0_267->control_state;
            }
            if ((var_v1_271 == 4) && (var_v0_267->control_state_progress != 0xFF)) {
                var_a3_252->control_state = 0xFE;
block_51:
                var_a3_252 = gCurrentActorPointer;
            }
            break;
        case 0x2:                                   /* switch 3 */
            func_bonus_800265C0(0U, 1U);
            playCutscene(NULL, 1, 0x11U);
            gCurrentActorPointer->control_state = 1;
            gCurrentActorPointer->control_state_progress = 0;
            goto block_51;
        case 0xFE:                                  /* switch 3 */
            M2C_FIELD(sp3C, s8 *, 0x24) = 0xFF;
            gCurrentActorPointer->control_state = 0;
            var_a3_252 = gCurrentActorPointer;
            break;
        case 0xFF:                                  /* switch 3 */
            func_bonus_800264E0(0U, 0U);
            playCutscene(NULL, 1, 0x11U);
            gCurrentActorPointer->control_state = 1;
            gCurrentActorPointer->control_state_progress = 1;
            goto block_51;
        }
        var_v0_138 = M2C_FIELD(sp3C, s16 *, 0);
    } else if (var_v0_138 != -2) {
        if (var_v0_138 != -1) {
            var_a3_252 = gCurrentActorPointer;
        } else {
            var_a3_252 = gCurrentActorPointer;
            if (!(var_a3_252->object_properties_bitfield & 0x02000000)) {
                M2C_FIELD(var_t0_21, s16 *, 0) = 1;
                sp3C = var_t0_21;
                func_global_asm_806A2B08(gCurrentActorPointer->unk11C);
                func_bonus_8002733C((Struct8002733C *) sp3C);
                playSong(MUSIC_8_BONUS_MINIGAMES, 1.0f);
                var_a3_252 = gCurrentActorPointer;
                var_v0_138 = M2C_FIELD(sp3C, s16 *, 0);
            }
        }
    } else {
        if (is_cutscene_active != 1) {
            M2C_FIELD(var_t0_21, s16 *, 0) = (s16) (var_v0_138 + 1);
            sp3C = var_t0_21;
            func_global_asm_806A2A10(0xDC, 0x2A, M2C_FIELD(sp38, u8 *, 0x1A));
            loadText(gCurrentActorPointer, 0U, 2U);
            var_v0_138 = M2C_FIELD(sp3C, s16 *, 0);
        }
        var_a3_252 = gCurrentActorPointer;
    }
    if (var_v0_138 >= -1) {
        addActorToTextOverlayRenderArray(func_bonus_80026CF0, var_a3_252, 3U);
        var_a3_252 = gCurrentActorPointer;
    }
    renderActor(var_a3_252, 0U);
}
#endif

extern u8 D_global_asm_807FBB85;

void func_bonus_800284C0(void) {
    AAD_bonus_800284C0 *temp_a2;
    AAD_bonus_800284C0_unk0 *temp_a3;
    s32 var_a1;

    temp_a2 = gCurrentActorPointer->additional_actor_data;
    temp_a3 = temp_a2->unk0;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->noclip_byte = 0x24;
    }
    func_global_asm_8072881C(0, &temp_a2->unk4);
    switch (gCurrentActorPointer->control_state) {
        case 0:
            if (D_global_asm_807FBB85 != 0) {
                temp_a3->unk22 = MAX(0, temp_a3->unk22 - (temp_a2->unk8 ? 2 : 1));
                func_global_asm_806FDAB8(temp_a3->unk25, M_PIF);
                playActorAnimation(gCurrentActorPointer, (temp_a2->unk8 ? 0x212 : 0x210));
                gCurrentActorPointer->control_state = 1;
                gCurrentActorPointer->control_state_progress = 0;
                break;
            }
            if (gCurrentActorPointer->control_state_progress != 0) {
                func_bonus_80027308(temp_a2, temp_a3);
            }
            break;
        case 1:
            if (gCurrentActorPointer->control_state_progress != 0) {
                func_bonus_80027308(temp_a2, temp_a3);
            }
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

typedef struct {
    Actor *unk0[6]; // Used
    s16 unk18;
    u8 unk1A;
    u8 unk1B; // Used
    u8 unk1C; // Used
} ARG0_80028648;

typedef struct {
    Actor* unk0; // Used
    Actor* unk4;
    f32 unk8;
    f32 unkC;
    s8 unk10;
    u8 unk11; // Used
    u8 pad12[2];
    f32 unk14;
    f32 unk18;
    u8 unk1C;
} snakeAAD;

typedef struct {
    Actor* unk0; // Used
    s16 unk4;
    s8 unk6; // Used
    s8 unk7;
    s16 unk8; // Used
} turtleAAD;

void func_bonus_80028648(ARG0_80028648 *arg0) {
    s32 i;
    snakeAAD *snakeAAD;
    turtleAAD *turtleAAD;
    Struct807F5FD4_unk0 *temp;
    Actor *temp2;

    for (i = 1; i < 7; i++) {
        if (spawnActor(ACTOR_SNAKE, 0x15)) {
            snakeAAD = gLastSpawnedActor->additional_actor_data;
            snakeAAD->unk0 = gCurrentActorPointer;
            snakeAAD->unk11 = (RandClamp(32767) % ((arg0->unk1C - arg0->unk1B) + 1)) + arg0->unk1B;
            temp = &D_global_asm_807F5FD4->unk0[0][i];
            playActorAnimation(gLastSpawnedActor, 0x1F5);
            gLastSpawnedActor->x_position = temp->unk0;
            gLastSpawnedActor->y_position = temp->unk4;
            gLastSpawnedActor->z_position = temp->unk8;
            gLastSpawnedActor->object_properties_bitfield |= 0x1000;
            gLastSpawnedActor->y_rotation = 0x800;
            arg0->unk0[i - 1] = gLastSpawnedActor;
            temp2 = gLastSpawnedActor;
            if (spawnActor(ACTOR_TURTLE, 0x16)) {
                turtleAAD = gLastSpawnedActor->additional_actor_data;
                turtleAAD->unk0 = temp2;
                turtleAAD->unk6 = i - 1;
                snakeAAD->unk4 = gLastSpawnedActor;
                turtleAAD->unk8 = -1;
            }
        }
    }
}

#if 1 // NMDRAFT func_bonus_8002881C
#pragma GLOBAL_ASM("asm/nonmatchings/bonus/code_2690/func_bonus_8002881C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_bonus_8002881C(void) {
    void *sp54;
    s16 *sp50;
    void *sp4C;
    s32 sp40;
    AnimationStateUnk1C *sp3C;
    f32 sp38;
    f32 sp30;
    f32 sp28;
    f32 sp1C;
    Actor *temp_a2_187;
    AnimationStateUnk1C *temp_v0_192;
    AnimationStateUnk1C *temp_v0_456;
    AnimationStateUnk1C *var_v0_263;
    AnimationStateUnk1C *var_v0_423;
    f32 temp_f0_138;
    f32 temp_f0_155;
    f32 temp_f0_388;
    f32 temp_f14_228;
    f32 temp_f16_217;
    f32 temp_f2_219;
    f32 var_f12_236;
    f32 var_f16_433;
    f32 var_f2_231;
    f64 temp_f0_405;
    s8 temp_v0_117;
    u8 temp_t9_175;
    u8 temp_v0_172;
    u8 temp_v1_379;
    u8 var_v1_237;
    u8 var_v1_424;
    void *temp_v0_109;
    void *temp_v0_56;
    void *temp_v1_90;
    void *var_a3_53;

    var_a3_53 = gCurrentActorPointer->AAD_as_array[0];
    temp_v0_56 = M2C_FIELD(var_a3_53, void **, 0);
    sp50 = M2C_FIELD(temp_v0_56, s16 **, 0x174);
    sp4C = M2C_FIELD(temp_v0_56, void **, 0x178);
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        gCurrentActorPointer->noclip_byte = 0x24;
        M2C_FIELD(var_a3_53, f32 *, 0xC) = 275.0f;
        M2C_FIELD(var_a3_53, f32 *, 8) = 275.0f;
        M2C_FIELD(var_a3_53, u8 *, 0x10) = (u8) M2C_FIELD(var_a3_53, u8 *, 0x11);
        sp54 = var_a3_53;
        gCurrentActorPointer->animation_state->unk1C = malloc(0x38U);
        func_global_asm_80611690(gCurrentActorPointer->animation_state->unk1C);
    }
    temp_v1_90 = M2C_FIELD(M2C_FIELD(var_a3_53, void **, 4), void **, 0x174);
    if ((D_global_asm_807FBD70 == 4) && (M2C_FIELD(temp_v1_90, u8 *, 4) == 0) && (M2C_FIELD(var_a3_53, s8 *, 0x10) == -1)) {
        M2C_FIELD(var_a3_53, f32 *, 8) = 275.0f;
        M2C_FIELD(var_a3_53, s8 *, 0x10) = (s8) M2C_FIELD(var_a3_53, u8 *, 0x11);
        M2C_FIELD(temp_v1_90, s8 *, 5) = 0;
    }
    if (*sp50 > 0) {
        temp_v0_109 = M2C_FIELD(var_a3_53, void **, 0);
        if (M2C_FIELD(temp_v0_109, u8 *, 0x154) == 0) {
            if (M2C_FIELD(temp_v1_90, u8 *, 4) == 0) {
                temp_v0_117 = M2C_FIELD(var_a3_53, s8 *, 0x10);
                if (temp_v0_117 >= 0) {
                    M2C_FIELD(var_a3_53, s8 *, 0x10) = (s8) (temp_v0_117 - 1);
                }
                if (M2C_FIELD(var_a3_53, s8 *, 0x10) < 0) {
                    M2C_FIELD(var_a3_53, f32 *, 8) = (f32) (M2C_FIELD(var_a3_53, f32 *, 8) - M2C_FIELD(sp4C, f32 *, 0x20));
                }
            } else {
                M2C_FIELD(var_a3_53, f32 *, 8) = (f32) (M2C_FIELD(var_a3_53, f32 *, 8) + 40.0f);
                M2C_FIELD(temp_v0_109, u8 *, 0x154) = 2U;
            }
        }
    }
    temp_f0_138 = M2C_FIELD(var_a3_53, f32 *, 0xC);
    M2C_FIELD(var_a3_53, f32 *, 0xC) = (f32) ((f64) temp_f0_138 + ((f64) (M2C_FIELD(var_a3_53, f32 *, 8) - temp_f0_138) * 0.3));
    if (M2C_FIELD(temp_v1_90, u8 *, 4) != 0) {
        temp_f0_155 = M2C_FIELD(var_a3_53, f32 *, 0x14);
        if (temp_f0_155 < 1.0f) {
            M2C_FIELD(var_a3_53, f32 *, 0x14) = (f32) (temp_f0_155 + 0.1f);
        } else if (temp_f0_155 > 1.0f) {
            M2C_FIELD(var_a3_53, f32 *, 0x14) = 1.0f;
        }
    } else {
        temp_v0_172 = M2C_FIELD(var_a3_53, u8 *, 0x1C);
        temp_t9_175 = temp_v0_172 - 1;
        if (temp_v0_172 != 0) {
            M2C_FIELD(var_a3_53, u8 *, 0x1C) = temp_t9_175;
            if (!(temp_t9_175 & 0xFF)) {
                sp54 = var_a3_53;
                playActorAnimation(gCurrentActorPointer, 0x1F6);
            }
        }
    }
    temp_a2_187 = gCurrentActorPointer;
    temp_v0_192 = temp_a2_187->animation_state->unk1C;
    if (temp_v0_192 != NULL) {
        sp40 = 0;
        sp3C = temp_v0_192;
        sp38 = 1.0f - ((M2C_FIELD(var_a3_53, f32 *, 0xC) - 40.0f) / 235.0f);
        sp54 = var_a3_53;
        temp_f16_217 = (5000.0f * sp38) + 150.0f;
        temp_f2_219 = func_global_asm_80612794(M2C_FIELD(M2C_FIELD(var_a3_53, void **, 4), s16 *, 0xE6)) * temp_f16_217;
        sp1C = temp_f16_217;
        sp30 = temp_f2_219;
        temp_f14_228 = func_global_asm_80612790(M2C_FIELD(M2C_FIELD(var_a3_53, void **, 4), s16 *, 0xE6)) * temp_f16_217;
        var_f2_231 = temp_f2_219;
        var_f12_236 = temp_f14_228;
        var_v1_237 = 4;
        sp28 = (M2C_FIELD(var_a3_53, f32 *, 0x14) * 128.0f) + -128.0f;
        if (var_f2_231 < 0.0f) {
            var_f2_231 += 65535.0f;
        }
        if (temp_f14_228 < 0.0f) {
            var_f12_236 = 65535.0f + temp_f14_228;
        }
        var_v0_263 = &sp3C[sp40];
        do {
            var_v0_263->unk1 = var_v1_237;
            var_v1_237 += 1;
            var_v0_263->unk0 = (s8) (s32) sp28;
            var_v0_263->unk2 = (s16) (u32) var_f2_231;
            var_v0_263->unk4 = 0;
            var_v0_263->unk6 = (s16) (u32) var_f12_236;
            if (var_f2_231 > 32767.0f) {
                var_f2_231 = (f32) ((f64) var_f2_231 + ((f64) (65535.0f - var_f2_231) * 0.5));
            } else {
                var_f2_231 = (f32) ((f64) var_f2_231 * 0.5);
            }
            if (var_f12_236 > 32767.0f) {
                var_f12_236 = (f32) ((f64) var_f12_236 + ((f64) (65535.0f - var_f12_236) * 0.5));
            } else {
                var_f12_236 = (f32) ((f64) var_f12_236 * 0.5);
            }
            var_v0_263 += 8;
        } while ((s32) var_v1_237 < 7);
        temp_v1_379 = gCurrentActorPointer->control_state_progress;
        switch (temp_v1_379) {                      /* irregular */
        case 0:
            temp_f0_388 = M2C_FIELD(var_a3_53, f32 *, 0x18);
            M2C_FIELD(var_a3_53, f32 *, 0x18) = (f32) ((f64) temp_f0_388 + ((f64) (sp38 - temp_f0_388) * 0.1));
            break;
        case 1:
        case 2:
            temp_f0_405 = (f64) M2C_FIELD(var_a3_53, f32 *, 0x18);
            M2C_FIELD(var_a3_53, f32 *, 0x18) = (f32) (temp_f0_405 + ((0.0 - temp_f0_405) * 0.1));
            break;
        }
        var_v0_263->unk1 = 0xE;
        var_v0_263->unk2 = 0x61A8;
        var_v0_263->unk4 = 0;
        var_v0_263->unk6 = 0;
        var_v0_423 = var_v0_263 + 8;
        var_v1_424 = 0xC;
        M2C_FIELD(var_v0_423, s8 *, -8) = (s8) (s32) (M2C_FIELD(var_a3_53, f32 *, 0x18) * -128.0f);
        var_f16_433 = M2C_FIELD(var_a3_53, f32 *, 0x18) * -128.0f;
        if (0xC != 0xC) {
            do {
                var_v0_423->unk1 = var_v1_424;
                var_v0_423->unk2 = -0x2710;
                var_v0_423->unk4 = 0;
                var_v0_423->unk6 = 0;
                var_v1_424 += 1;
                var_v0_423->unk0 = (s8) (s32) var_f16_433;
                var_v0_423 += 0x10;
                var_f16_433 = M2C_FIELD(var_a3_53, f32 *, 0x18) * -128.0f;
            } while (var_v1_424 != 0xC);
        }
        var_v0_423->unk1 = var_v1_424;
        temp_v0_456 = var_v0_423 + 0x10;
        M2C_FIELD(temp_v0_456, s16 *, -0xE) = 0xD8F0;
        M2C_FIELD(temp_v0_456, s16 *, -0xC) = 0;
        M2C_FIELD(temp_v0_456, s16 *, -0xA) = 0;
        M2C_FIELD(temp_v0_456, s8 *, -0x10) = (s8) (s32) var_f16_433;
        M2C_FIELD(var_v0_423, s8 *, 0x10) = 0;
    }
    renderActor(temp_a2_187, 0U);
}
#endif

extern f32 D_bonus_8002DD5C;
extern f32 D_bonus_8002DD60;
extern f64 D_bonus_8002DD68;
extern f32 D_bonus_8002DD70;
extern f32 D_bonus_8002DD74;
extern f32 D_bonus_8002DD78;
extern f32 D_bonus_8002DD7C;
extern f32 D_bonus_8002DD80;
extern f64 D_bonus_8002DD88;
extern f64 D_bonus_8002DD90;
extern u8 D_global_asm_807FBD70;

typedef struct TempAAD3 {
    Actor *unk0;
    u8 unk4;
    u8 unk5;
} TempAAD3;

typedef struct TempAAD4 {
    u8 unk0[0x20];
    f32 unk20;
} TempAAD4;

/*
void func_bonus_8002881C(void) {
    s16 *sp50;
    TempAAD4 *sp4C;
    s32 sp40;
    AnimationStateUnk1C *sp3C;
    f32 sp38;
    f32 sp28;
    AnimationStateUnk1C *temp_v0_5;
    f32 temp_f16;
    f32 temp_f2;
    f32 var_f12;
    f32 var_f16;
    f32 var_f2;
    s32 var_v1;
    TempAAD3 *temp_v1;
    snakeAAD *snakeAAD;

    snakeAAD = gCurrentActorPointer->AAD_as_array[0];
    sp50 = snakeAAD->unk0->AAD_as_array[0];
    sp4C = snakeAAD->unk0->AAD_as_array[1];
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->noclip_byte = 0x24;
        snakeAAD->unkC = D_bonus_8002DD5C;
        snakeAAD->unk8 = D_bonus_8002DD5C;
        snakeAAD->unk10 = snakeAAD->unk11;
        gCurrentActorPointer->animation_state->unk1C = malloc(7 * sizeof(AnimationStateUnk1C));
        func_global_asm_80611690(gCurrentActorPointer->animation_state->unk1C);
    }
    temp_v1 = snakeAAD->unk4->AAD_as_array[0];
    if ((D_global_asm_807FBD70 == 4) && (temp_v1->unk4 == 0) && (snakeAAD->unk10 == -1)) {
        snakeAAD->unk8 = D_bonus_8002DD60;
        snakeAAD->unk10 = snakeAAD->unk11;
        temp_v1->unk5 = 0;
    }
    if (*sp50 > 0) {
        if (snakeAAD->unk0->control_state == 0) {
            if (temp_v1->unk4 == 0) {
                if (snakeAAD->unk10 >= 0) {
                    snakeAAD->unk10--;
                }
                if (snakeAAD->unk10 < 0) {
                    snakeAAD->unk8 -= sp4C->unk20;
                }
            } else {
                snakeAAD->unk8 += 40.0f;
                snakeAAD->unk0->control_state = 2U;
            }
        }
    }
    snakeAAD->unkC += ((snakeAAD->unk8 - snakeAAD->unkC) * D_bonus_8002DD68);
    if (temp_v1->unk4 != 0) {
        if (snakeAAD->unk14 < 1.0f) {
            snakeAAD->unk14 += D_bonus_8002DD70;
        } else if (snakeAAD->unk14 > 1.0f) {
            snakeAAD->unk14 = 1.0f;
        }
    } else {
        if (snakeAAD->unk1C != 0) {
            snakeAAD->unk1C--;
            if (!(snakeAAD->unk1C)) {
                playActorAnimation(gCurrentActorPointer, 0x1F6);
            }
        }
    }
    if (gCurrentActorPointer->animation_state->unk1C) {
        sp40 = 0;
        temp_v0_5 = gCurrentActorPointer->animation_state->unk1C;
        sp38 = 1.0f - ((snakeAAD->unkC - 40.0f) / 235.0f);
        temp_f2 = func_global_asm_80612794(snakeAAD->unk4->x_rotation);
        temp_f16 = (D_bonus_8002DD74 * sp38) + 150.0f;
        temp_f2 *= temp_f16;
        var_f12 = func_global_asm_80612790(snakeAAD->unk4->x_rotation) * temp_f16;
        var_f2 = temp_f2;
        sp28 = (snakeAAD->unk14 * 128.0f) + -128.0f;
        if (var_f2 < 0.0f) {
            var_f2 += D_bonus_8002DD78;
        }
        if (var_f12 < 0.0f) {
            var_f12 += D_bonus_8002DD7C;
        }
        for (var_v1 = 4; var_v1 < 7; var_v1++) {
            temp_v0_5[sp40].unk1 = var_v1;
            temp_v0_5[sp40].unk0 = sp28;
            temp_v0_5[sp40].unk2_u16 = var_f2;
            temp_v0_5[sp40].unk4 = 0;
            temp_v0_5[sp40].unk6_u16 = var_f12;
            if (D_bonus_8002DD80 < var_f2) {
                var_f2 += ((D_bonus_8002DD7C - var_f2) * 0.5);
            } else {
                var_f2 *= 0.5;
            }
            if (D_bonus_8002DD80 < var_f12) {
                var_f12 += ((D_bonus_8002DD7C - var_f12) * 0.5);
            } else {
                var_f12 *= 0.5;
            }
            sp40++;
        }
        switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            snakeAAD->unk18 += ((sp38 - snakeAAD->unk18) * D_bonus_8002DD88);
            break;
        case 1:
        case 2:
            snakeAAD->unk18 += ((0.0 - snakeAAD->unk18) * D_bonus_8002DD90);
            break;
        }
        temp_v0_5[sp40].unk1 = 0xE;
        temp_v0_5[sp40].unk2 = 0x61A8;
        temp_v0_5[sp40].unk4 = 0;
        temp_v0_5[sp40].unk6 = 0;
        var_f16 = snakeAAD->unk18 * -128.0f;
        temp_v0_5[sp40].unk0 = var_f16;
        sp40++;
        for (var_v1 = 0xC; var_v1 < 0xD; var_v1++) {
            temp_v0_5[sp40].unk1 = var_v1;
            temp_v0_5[sp40].unk2 = -0x2710;
            temp_v0_5[sp40].unk4 = 0;
            temp_v0_5[sp40].unk6 = 0;
            temp_v0_5[sp40].unk0 = var_f16;
            sp40 += 2;
            var_f16 = snakeAAD->unk18 * -128.0f;
        }
        temp_v0_5[sp40 - 2].unk1 = var_v1;
        temp_v0_5[sp40 - 2].unk2 = -0x2710;
        temp_v0_5[sp40 - 2].unk4 = 0;
        temp_v0_5[sp40 - 2].unk6 = 0;
        temp_v0_5[sp40 - 2].unk0 = var_f16;
        temp_v0_5[sp40].unk0 = 0;
    }
    renderActor(gCurrentActorPointer, 0U);
}
*/


// close
// https://decomp.me/scratch/IsDEU
#if !defined(NONMATCHING) || defined(NMOFF_func_bonus_80028E3C)
#pragma GLOBAL_ASM("asm/nonmatchings/bonus/code_2690/func_bonus_80028E3C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_bonus_80028E3C(void) {
    void *sp44;
    void *sp40;
    f32 sp3C;
    Actor *temp_v1_183;
    f32 temp_f2_314;
    f32 temp_f2_341;
    f32 var_f0_356;
    f32 var_f0_78;
    f32 var_f2_347;
    f64 temp_f0_220;
    f64 var_f2_226;
    s16 var_a0_302;
    s16 var_a3_109;
    s32 temp_hi_92;
    s32 var_a0_91;
    u8 temp_v0_89;
    void *var_t0_29;

    var_t0_29 = gCurrentActorPointer->AAD_as_array[0];
    sp40 = M2C_FIELD(M2C_FIELD(var_t0_29, void **, 0), void **, 0x174);
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        sp44 = var_t0_29;
        gCurrentActorPointer->y_rotation = (s16) ((s32) (rand() >> 0xF) % 4096);
        gCurrentActorPointer->y_acceleration = -10.0f;
        gCurrentActorPointer->unk6A &= 0xFFFE;
        func_global_asm_80613C48(gCurrentActorPointer, 0x688, 0.0f, 0.0f);
        func_global_asm_80614D00(gCurrentActorPointer, 1.0f, 0.0f);
    }
    if ((M2C_FIELD(sp40, s8 *, 0x10) == -1) && (M2C_FIELD(var_t0_29, u8 *, 4) == 0)) {
        var_f0_78 = M2C_FIELD(sp40, f32 *, 0xC);
        if (var_f0_78 < 220.0f) {
            if (M2C_FIELD(var_t0_29, u8 *, 5) == 0) {
                temp_v0_89 = M2C_FIELD(var_t0_29, u8 *, 6);
                var_a0_91 = 0x7F;
                temp_hi_92 = (s32) temp_v0_89 % 3;
                M2C_FIELD(var_t0_29, u8 *, 5) = 1U;
                var_a3_109 = (s16) temp_hi_92;
                if (((s32) temp_v0_89 / 3) != 0) {
                    var_a3_109 = 2 - (s16) temp_hi_92;
                    var_a0_91 = 0x64;
                }
                sp44 = var_t0_29;
                playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], D_bonus_8002D8C0[var_a3_109], 0xFFU, (s16) var_a0_91, 0U, 0U, 0.0f, 0U);
                var_f0_78 = M2C_FIELD(sp40, f32 *, 0xC);
            }
            if (var_f0_78 < 40.0f) {
                M2C_FIELD(var_t0_29, s8 *, 4) = 1;
                sp44 = var_t0_29;
                playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x1ED, 0xFFU, 0x7F, 0U, 0U, 0.0f, 0U);
                playSoundAtActorPosition(gCurrentActorPointer, 0x76, 0xFFU, 0x7F, 0x1EU);
                gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                gCurrentActorPointer->unkB8 = 10.0f;
                playActorAnimation(M2C_FIELD(var_t0_29, Actor **, 0), 0x1F7);
            }
        }
    }
    temp_v1_183 = gCurrentActorPointer;
    if (M2C_FIELD(var_t0_29, u8 *, 4) == 0) {
        getBonePosition(M2C_FIELD(var_t0_29, Actor **, 0), 1, temp_v1_183->position.f, &temp_v1_183->position.f[1], &temp_v1_183->position.f[2]);
    } else {
        if ((temp_v1_183->unk6A & 1) && !(temp_v1_183->unk6C & 1)) {
            temp_v1_183->y_velocity = M2C_FIELD(var_t0_29, f32 *, 0xC) * -0.8f;
            temp_f0_220 = (f64) -M2C_FIELD(var_t0_29, f32 *, 0xC) * 1.5;
            if (temp_f0_220 > 255.0) {
                var_f2_226 = 255.0;
            } else {
                var_f2_226 = temp_f0_220;
            }
            sp44 = var_t0_29;
            playSoundAtActorPosition(gCurrentActorPointer, 0xFF, (u32) var_f2_226 & 0xFF, 0x7F, 0xAU);
        }
        temp_v1_183->y_velocity += temp_v1_183->y_acceleration;
        M2C_FIELD(var_t0_29, f32 *, 0xC) = (f32) gCurrentActorPointer->y_velocity;
        func_global_asm_8067ACB4(gCurrentActorPointer);
        func_global_asm_806651FC(gCurrentActorPointer);
        func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    }
    gCurrentActorPointer->y_rotation = (s16) (s32) ((f32) gCurrentActorPointer->y_rotation + M2C_FIELD(sp40, f32 *, 0xC));
    var_a0_302 = gCurrentActorPointer->y_rotation;
    if (var_a0_302 >= 0x1000) {
        gCurrentActorPointer->y_rotation = var_a0_302 - 0x1000;
        var_a0_302 = gCurrentActorPointer->y_rotation;
    }
    temp_f2_314 = 30000.0f / M2C_FIELD(sp40, f32 *, 0xC);
    sp3C = temp_f2_314;
    gCurrentActorPointer->x_rotation = (s16) (s32) (func_global_asm_80612794(var_a0_302) * -temp_f2_314);
    gCurrentActorPointer->z_rotation = (s16) (s32) (func_global_asm_80612790(gCurrentActorPointer->y_rotation) * temp_f2_314);
    temp_f2_341 = temp_f2_314 * 0.006666667f;
    if (temp_f2_341 < 1.0f) {
        var_f2_347 = 1.0f;
    } else {
        if (temp_f2_341 > 2.5f) {
            var_f0_356 = 2.5f;
        } else {
            var_f0_356 = temp_f2_341;
        }
        var_f2_347 = var_f0_356;
    }
    func_global_asm_80614D00(gCurrentActorPointer, var_f2_347, 0.0f);
    renderActor(gCurrentActorPointer, 0U);
}
#endif


extern f64 D_bonus_8002DD98;
extern f32 D_bonus_8002DDA0;
extern f32 D_bonus_8002DDA4;
extern f32 D_bonus_8002DDA8;

typedef struct {
    Actor *unk0;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    s32 unk8;
    f32 unkC;
} AAD_bonus_80028E3C;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 unkC;
    s8 unk10;
} AAD_bonus_80028E3C_2;

/*
void func_bonus_80028E3C(void) {
    AAD_bonus_80028E3C *aaD;
    AAD_bonus_80028E3C_2 *aaD2;
    f32 temp_f2;
    f64 temp_f0;
    f32 var_f0_2;
    f32 var_f2;
    s16 var_a3;
    s32 var_a0;

    aaD = gCurrentActorPointer->additional_actor_data;
    aaD2 = aaD->unk0->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->y_rotation = (rand() >> 0xF) % 4096;
        gCurrentActorPointer->y_acceleration = -10.0f;
        gCurrentActorPointer->unk6A &= 0xFFFE;
        func_global_asm_80613C48(gCurrentActorPointer, 0x688, 0.0f, 0.0f);
        func_global_asm_80614D00(gCurrentActorPointer, 1.0f, 0.0f);
    }
    if (aaD2->unk10 == -1) {
        if (aaD->unk4 == 0) {
            if (aaD2->unkC < 220.0f) {
                if (aaD->unk5 == 0) {
                    var_a0 = 0x7F;
                    aaD->unk5 = 1;
                    var_a3 = aaD->unk6 % 3;
                    if ((aaD->unk6 / 3) != 0) {
                        var_a3 = 2 - var_a3;
                        var_a0 = 0x64;
                    }
                    playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, D_bonus_8002D8C0[var_a3], 0xFF, var_a0, 0, 0, 0.0f, 0);
                }
                if (aaD2->unkC < 40.0f) {
                    aaD->unk4 = 1;
                    playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x1ED, 0xFF, 0x7F, 0, 0, 0.0f, 0);
                    playSoundAtActorPosition(gCurrentActorPointer, 0x76, 0xFF, 0x7F, 0x1E);
                    gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                    gCurrentActorPointer->unkB8 = 10.0f;
                    playActorAnimation(aaD->unk0, 0x1F7);
                }
            }
        }
    }
    if (aaD->unk4 == 0) {
        getBonePosition(aaD->unk0, 1, &gCurrentActorPointer->x_position, &gCurrentActorPointer->y_position, &gCurrentActorPointer->z_position);
    } else {
        if (gCurrentActorPointer->unk6A & 1) {
            if (!(gCurrentActorPointer->unk6C & 1)) {
                f64 temp = D_bonus_8002DD98;
                gCurrentActorPointer->y_velocity = aaD->unkC * D_bonus_8002DDA0;
                playSoundAtActorPosition(gCurrentActorPointer, 0xFF, (u32)MAX(temp, -aaD->unkC * 1.5), 0x7F, 0xA);
            }
        }
        gCurrentActorPointer->y_velocity += gCurrentActorPointer->y_acceleration;
        aaD->unkC = gCurrentActorPointer->y_velocity;
        func_global_asm_8067ACB4(gCurrentActorPointer);
        func_global_asm_806651FC(gCurrentActorPointer);
        func_global_asm_80665564(gCurrentActorPointer, 0);
    }
    gCurrentActorPointer->y_rotation = gCurrentActorPointer->y_rotation + aaD2->unkC;
    if (gCurrentActorPointer->y_rotation >= 0x1000) {
        gCurrentActorPointer->y_rotation = gCurrentActorPointer->y_rotation - 0x1000;
    }
    temp_f2 = D_bonus_8002DDA4 / aaD2->unkC;
    gCurrentActorPointer->x_rotation = func_global_asm_80612794(gCurrentActorPointer->y_rotation) * -temp_f2;
    gCurrentActorPointer->z_rotation = func_global_asm_80612790(gCurrentActorPointer->y_rotation) * temp_f2;
    temp_f2 = temp_f2 * D_bonus_8002DDA8;
    if (temp_f2 < 1) {
        var_f2 = 1;
    } else {
        var_f2 = MIN(2.5f, temp_f2);
    }
    func_global_asm_80614D00(gCurrentActorPointer, var_f2, 0.0f);
    renderActor(gCurrentActorPointer, 0);
}
*/

#if !defined(NONMATCHING) || defined(NMOFF_func_bonus_80029364)
#pragma GLOBAL_ASM("asm/nonmatchings/bonus/code_2690/func_bonus_80029364.s")
#else
// From Donkey-Kong-64-Recompiled, with its lag-scaled timers put back.
typedef struct krazykk_aad_struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    void *unk4[5];
    u8 unk18;
    u8 pad19[0x1E - 0x19];
    s16 unk1E;
    s16 unk20;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
} krazykk_aad_struct;

typedef struct krazykk_gameinfo_struct {
    s16 unk0;
    u8 pad2[0x4-0x2];
    f32 unk4;
    s8 unk8[6];
    s16 unkE;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    s16 unk14;
    s16 unk16;
} krazykk_gameinfo_struct;

void func_bonus_80029364(void) {
    krazykk_aad_struct* aad;
    krazykk_gameinfo_struct* gameinfo; // 50
    f32 var_f0_2;
    f32 var_f14;
    s32 var_a0;
    s16 temp;
    s32 i;
    s32 i_copy;
    s32 temp_v0_5;
    u8 *str;

    aad = (krazykk_aad_struct *)gCurrentActorPointer->AAD_as_array[0];
    gameinfo =(krazykk_gameinfo_struct *)gCurrentActorPointer->AAD_as_array[1];
    if ((gCurrentActorPointer->object_properties_bitfield & 0x10) == 0) {
        aad->unk23 = 5;
        aad->unk0 = -2;
        switch (current_map) {
            case MAP_KRAZY_KONG_KLAMOUR_EASY:
                gameinfo->unk16 = 10;
                D_bonus_8002D8F4 = 48;
                break;
            case MAP_KRAZY_KONG_KLAMOUR_NORMAL:
                gameinfo->unk16 = 15;
                D_bonus_8002D8F4 = 48;
                break;
            case MAP_KRAZY_KONG_KLAMOUR_HARD:
                gameinfo->unk16 = 5;
                D_bonus_8002D8F4 = 30;
                break;
            case MAP_KRAZY_KONG_KLAMOUR_INSANE:
                gameinfo->unk16 = 10;
                D_bonus_8002D8F4 = 30;
            default:
                break;
        }
        gameinfo->unk14 = gameinfo->unk16;
        gameinfo->unkE = 60;
        gameinfo->unk12 = 0;
        str = getTextString(0x1AU, 2, 1);
        gameinfo->unk11 = func_global_asm_806FDB8C(1, str, 8, 0.0f, 0.0f, 0.0f);
        func_global_asm_806FDAB8(gameinfo->unk11, 0.0f);
        gameinfo->unk0 = 60;
        gameinfo->unk4 = 1.0f;
        setAction(0x48, NULL, 0U);
        func_global_asm_8061C464(extra_player_info_pointer->unk104, gCurrentActorPointer, 4U, 0x800, 0x1A, 0, 0x1F, 0x15, 0x10, 0, 0.05f);
        playCutscene(NULL, 0, 1U);
        gCurrentActorPointer->z_rotation = 0x9A;
        gCurrentActorPointer->object_properties_bitfield |= 0x800000;
        gCurrentActorPointer->unk16A = 0xFF;
        gCurrentActorPointer->unk16B = 0xFF;
        gCurrentActorPointer->unk16C = 0xFF;
        for (i = 0; i < 6; i++) {
            gameinfo->unk8[i] = i | 0x80;
        }
        func_bonus_80029E54(gCurrentActorPointer);
    }
    if (aad->unk0 > 0) {
        if (gCurrentActorPointer->control_state == 0) {
           
            gameinfo->unk0--;
        } else {
            gameinfo->unk0 = 0x3C;
        }
        if (gameinfo->unk0 > 0) {
            gameinfo->unk4 += 0.2f;
        } else {
            gameinfo->unk4 -= 0.2f;
        }
        if (gameinfo->unk4 > 1.0) {
            gameinfo->unk4 = 1.0f;
        }
        if (gameinfo->unk4 < 0.0) {
            gameinfo->unk4 = 0.0f;
        }
        func_global_asm_80659670(gameinfo->unk4, gameinfo->unk4, gameinfo->unk4, 0);
        if (gameinfo->unk4 == 0.0f) {
            temp = D_bonus_8002D8F8;
            temp--;
            D_bonus_8002D8F8 = temp;
            if (temp <= 0) {
                playSound(0x1A1, 0x7FFF, 63.0f, 1.0f, 0x50U, 0U);
                D_bonus_8002D8F8 = (func_global_asm_806119A0() & 3) + 2;
            }
            temp = D_bonus_8002D8FC;
            temp++;
            D_bonus_8002D8FC = temp;
            if (temp == 0xE) {
                playSound(D_bonus_8002D8EC[func_global_asm_806119A0() & 3], 0x7FFF, 63.0f, 1.0f, 0x14U, 0U);
            }
        } else {
            D_bonus_8002D8FC = func_global_asm_806119FC() < 0.5f ? 0 : -0x64;
            D_bonus_8002D8F8 = 1;
        }
        if (gameinfo->unk0 < -30) {
            gameinfo->unk0 = D_bonus_8002D8F4;
            i = 0;
            while (i < 6) {
                gameinfo->unk8[i] = -1;
                i++;
            }
            i_copy = 0;
            for (i = 0; i < 6; i++) {
                i_copy = i;
                var_a0 = func_global_asm_806119A0() & 7;
                while (var_a0 >= 0) {
                    if (gameinfo->unk8[i_copy] == -1) {
                        var_a0--;
                        if (var_a0 >= 0) {
                            i_copy++;
                        }
                    } else {
                        i_copy++;
                    }
                    if (i_copy >= 6) {
                        i_copy = 0;
                    }
                }
                gameinfo->unk8[i_copy] = i | 0x80;
            }
        }
        aad->unk22 = 0U;
        if ((gCurrentActorPointer->control_state == 0) && (((s32) D_global_asm_807FD610->unk30 >= 0x1F) || ((s32) D_global_asm_807FD610->unk31 >= 0x1F))) {
            if (D_global_asm_807FD610->unk2F > 0) {
                if (D_global_asm_807FD610->unk2E < -0x28) {
                    aad->unk22 = 1U;
                } else if (D_global_asm_807FD610->unk2E >= 0x29) {
                    aad->unk22 = 3U;
                } else {
                    aad->unk22 = 2U;
                }
            } else if (D_global_asm_807FD610->unk2E < -0x28) {
                aad->unk22 = 4U;
            } else if (D_global_asm_807FD610->unk2E >= 0x29) {
                aad->unk22 = 5U;
            } else {
                aad->unk22 = 6U;
            }
        }
        var_f14 = D_global_asm_807F5FD4->unk0[0][aad->unk22].unk4;
        var_f0_2 = D_global_asm_807F5FD4->unk0[0][aad->unk22].unk8;
        if (aad->unk22) {
            var_f14 += 27.0f;
            var_f0_2 -= 8.0f;
        }
        temp_v0_5 = func_bonus_80027548(D_global_asm_807F5FD4->unk0[0][aad->unk22].unk0, var_f14, var_f0_2);
        if ((temp_v0_5 != 1) && (temp_v0_5 == 2)) {
            aad->unk25 = 0xFF;
            playSound(0x3BC, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
        }
        switch (gCurrentActorPointer->control_state) {
        case 0:
            if (gameinfo->unk14 == 0) {
                gCurrentActorPointer->control_state = 2;
            }
            if (gCurrentActorPointer->unk11C->control_state == 5) {
                gCurrentActorPointer->control_state = 1;
            }
            break;
        case 1:
            func_bonus_800265C0(0U, 1U);
            playCutscene(NULL, 1, 0x11U);
            gCurrentActorPointer->control_state = 3;
            break;
        case 2:
            func_bonus_800264E0(0U, 0U);
            playCutscene(NULL, 1, 0x11U);
            gCurrentActorPointer->control_state = 3;
            break;
        }
    } else {
        switch (aad->unk0) {
            case -2:
                if (is_cutscene_active != 1) {
                    aad->unk0++;
                    func_global_asm_806A2A10(0xDC, 0x2A, gameinfo->unkE);
                    loadText(gCurrentActorPointer, 0U, 9U);
                }
                break;
            case -1:
                if ((gCurrentActorPointer->object_properties_bitfield & 0x02000000) == 0) {
                    aad->unk0 = 1;
                    func_global_asm_806A2B08(gCurrentActorPointer->unk11C);
                    func_bonus_8002733C(aad);
                    playSong(MUSIC_8_BONUS_MINIGAMES, 1.0f);
                }
                break;
        }
    }
    addActorToTextOverlayRenderArray(func_bonus_80029B9C, gCurrentActorPointer, 3U);
    renderActor(gCurrentActorPointer, 0U);
}
#endif

typedef struct KrazyKKAAD {
    u8 pad0[0x25];
    u8 unk25;
    u8 unk26;
    u8 unk27;
    s16 unk28;
    s16 unk2A;
} KrazyKKAAD;

typedef struct KrazyKKAAD178 {
    u8 pad0[0x3];
    u8 unk3;
    u8 pad4[0x6 - 0x4];
    u8 unk6;
    u8 unk7;
    s16 unk8;
    s16 unkA;
    u8 padC[0x11 - 0xC];
    u8 unk11;
    u8 unk12;
    u8 unk13;
    s16 unk14;
    s16 unk16;
} KrazyKKAAD178;

Gfx* func_bonus_80029B9C(Gfx* dl, Actor* arg1) {
    KrazyKKAAD* aad_copy;
    KrazyKKAAD178* aad178_copy;
    KrazyKKAAD178* aad178;
    KrazyKKAAD* aad;

    aad = arg1->AAD_as_array[0];
    aad_copy = arg1->AAD_as_array[0];
    aad178_copy = arg1->AAD_as_array[1];
    aad178 = arg1->AAD_as_array[1];
    if (arg1->unk58 != ACTOR_FLYSWATTER && arg1->control_state == 0 && aad_copy->unk26) {
        dl = func_bonus_80026690(dl, arg1);
    }
    gSPDisplayList(dl++, &D_1000118);
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0xC8, 0xC8, 0xC8, 0xFF);
    gDPSetCombineMode(dl++, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
    gDPSetRenderMode(dl++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    switch (arg1->unk58) {
        case ACTOR_BARRELGUN_KRAZYKONGKLAMOUR:
            if (arg1->control_state != 3) {
                dl = func_global_asm_806FE078(dl, aad178_copy->unk11, 8, 30.0f, 36.0f, 0.0f, 1.5f);
                dl = func_global_asm_8068DC54(dl, 0x26, 0x32, &aad178_copy->unk14, aad178_copy->unk16, &aad178_copy->unk12);
            }
            break;
        case ACTOR_BARRELGUN_PERILPATHPANIC:
            if (arg1->control_state != 3) {
                dl = func_global_asm_806FE078(dl, aad178->unk3, 8, 30.0f, 36.0f, 0.0f, 1.5f);
                dl = func_global_asm_8068DC54(dl, 0x26, 0x32, &aad178->unk8, aad178->unkA, &aad178->unk6);
                break;
            }
            break;
        case ACTOR_FLYSWATTER:
            switch (arg1->control_state) {
                case 7:
                    break;
                case 0:
                case 1:
                case 2:
                    dl = func_global_asm_806FE078(dl, aad->unk25, 8, 30.0f, 36.0f, 0.0f, 1.5f);
                    dl = func_global_asm_8068DC54(dl, 0x26, 0x32, &aad->unk28, aad->unk2A, &aad->unk26);
                    break;
            }
            break;
        }
    return dl;
}

typedef struct {
    u8 unk0[0x25 - 0x0]; // Unused
    u8 unk25;
    u8 unk26;
    u8 unk27; // Unused
    u8 unk28;
    s16 unk2A;
} AAD_80029B9C;

typedef struct {
    u8 unk0[0x3 - 0x0]; // Unused
    u8 unk3;
    u8 unk4[0x6 - 0x4]; // Unused
    u8 unk6;
    u8 unk7; // Unused
    u8 unk8;
    u8 unk9; // Unused
    s16 unkA;
    u8 unkC[0x11 - 0xC]; // Unused
    u8 unk11;
    u8 unk12;
    u8 unk13; // Unused
    u8 unk14;
    s16 unk16;
} A178_80029B9C;

/*
Gfx *func_bonus_80029B9C(Gfx *dl, Actor *arg1) {
    s32 pad;
    A178_80029B9C *a178;
    AAD_80029B9C *aaD;

    a178 = arg1->unk178;
    aaD = arg1->additional_actor_data;
    if ((arg1->unk58 != 0x7E) && (arg1->control_state == 0) && aaD->unk26) {
        dl = func_bonus_80026690(dl, arg1);
    }
    gSPDisplayList(dl++, &D_1000118);
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0xC8, 0xC8, 0xC8, 0xFF);
    gDPSetCombineLERP(dl++, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED);
    gDPSetRenderMode(dl++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    switch (arg1->unk58) {
        case 0x7D:
            if (arg1->control_state != 3) {
                dl = func_global_asm_806FE078(dl, a178->unk11, 8, 30.0f, 36.0f, 0.0f, 1.5f);
                dl = func_global_asm_8068DC54(dl, 0x26, 0x32, &a178->unk14, a178->unk16, &a178->unk12);
            }
            break;
        case 0x7C:
            if (arg1->control_state != 3) {
                dl = func_global_asm_806FE078(dl, a178->unk3, 8, 30.0f, 36.0f, 0.0f, 1.5f);
                dl = func_global_asm_8068DC54(dl, 0x26, 0x32, &a178->unk8, a178->unkA, &a178->unk6);
            }
            break;
        case 0x7E:
            switch (arg1->control_state) {
                case 7:
                    break;
                case 0:
                case 1:
                case 2:
                    dl = func_global_asm_806FE078(dl, aaD->unk25, 8, 30.0f, 36.0f, 0.0f, 1.5f);
                    dl = func_global_asm_8068DC54(dl, 0x26, 0x32, &aaD->unk28, aaD->unk2A, &aaD->unk26);
                    break;
            }
            break;
    }
    return dl;
}
*/

typedef struct KrazyKK_KongAAD {
    Actor *unk0;
    u8 unk4;
} KrazyKK_KongAAD;

typedef struct KrazyKK_ControllerAAD178 {
    s16 unk0;
    u8 pad2[2];
    f32 unk4;
    s8 unk8[6];
    s16 unkE;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    s16 unk14;
    s16 unk16;
} KrazyKK_ControllerAAD178;

void func_bonus_80029E54(Actor *arg0) {
    KrazyKK_KongAAD *aaD;
    f32 temp_f22;
    KrazyKK_ControllerAAD178 *temp_s7;
    f32 var_f0;
    s16 *a17C;
    Actor *new_var;
    s32 i;
    tuple_f *temp_a0;
    new_var = arg0;

    temp_s7 = new_var->unk178;
    for (i = 1; i < 7; i++) {
        if (spawnActor(ACTOR_MINIGAME_KRAZYKONGKLAMOUR_KONG, D_bonus_8002D8C8[i - 1])) {
            aaD = gLastSpawnedActor->additional_actor_data;
            a17C = gLastSpawnedActor->unk17C;
            *a17C = D_bonus_8002D8C8[i - 1];
            aaD->unk0 = arg0;
            aaD->unk0 = new_var;
            aaD->unk4 = i - 1;
            temp_a0 = &D_global_asm_807F5FD4->unk0[0][(temp_s7->unk8[aaD->unk4] & 0x7F) + 1];
            gLastSpawnedActor->x_position = temp_a0->x;
            gLastSpawnedActor->y_position = temp_a0->y;
            gLastSpawnedActor->z_position = temp_a0->z;
            gLastSpawnedActor->control_state = 0;
            gLastSpawnedActor->object_properties_bitfield |= 0x1000;
            gLastSpawnedActor->y_rotation = 0x800;
            if (i != 6) {
                func_global_asm_806F0C18(gLastSpawnedActor);
                playActorAnimation(gLastSpawnedActor, D_bonus_8002D8D4[i - 1]);
            }
            if (i != 6) {
                var_f0 = 0.25f;
            } else {
                var_f0 = 0.04f;
            }
            gLastSpawnedActor->animation_state->scale[0] = var_f0;
            gLastSpawnedActor->animation_state->scale[1] = var_f0;
            gLastSpawnedActor->animation_state->scale[2] = var_f0;
        }
    }
}

void func_bonus_8002A010(void) {
    Actor *new_var;
    KrazyKK_KongAAD *temp_t6;
    tuple_f *temp_v0;
    KrazyKK_ControllerAAD178 *temp_t0;
    f32 x;
    f32 y;
    f32 z;
    f32 var_f0;
    s8 var_a3;

    temp_t6 = gCurrentActorPointer->AAD_as_array[0];
    new_var = temp_t6->unk0;
    temp_t0 = new_var->unk178;
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        if (temp_t6->unk4 != 5) {
            func_global_asm_8066EABC(gCurrentActorPointer);
            func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 50.0f, 0.0f, 80.0f, -1);
        }
        gCurrentActorPointer->noclip_byte = 0x24;
    }
    temp_v0 = &D_global_asm_807F5FD4->unk0[0][(temp_t0->unk8[temp_t6->unk4] & 0x7F) + 1];
    gCurrentActorPointer->x_position = temp_v0->x;
    gCurrentActorPointer->y_position = temp_v0->y;
    gCurrentActorPointer->z_position = temp_v0->z;
    func_global_asm_80659620(&x, &y, &z, 0);
    if (x < 0.1f) {
        gCurrentActorPointer->noclip_byte = 0;
    } else {
        gCurrentActorPointer->noclip_byte = 0x24;
    }
    var_a3 = 0;
    if ((D_global_asm_807FBB85 == 1) && (temp_t0->unk0 >= (-9))) {
        var_a3 = 1;
    }
    if (temp_t6->unk4 != 5) {
        if (temp_t0->unk8[temp_t6->unk4] & 0x80) {
            temp_t0->unk8[temp_t6->unk4] &= 0x7F;
            playActorAnimation(gCurrentActorPointer, D_bonus_8002D8D4[temp_t6->unk4]);
        } else if ((x < 0.05f) && (gCurrentActorPointer->animation_state->unk68 != 0)) {
            playActorAnimation(gCurrentActorPointer, 0);
        }
        if (var_a3) {
            playActorAnimation(gCurrentActorPointer, D_bonus_8002D8E0[temp_t6->unk4]);
            playSound(0x2A2, 0x7FFFU, 63.0f, 1.0f, 0, 0);
            if (temp_t0->unk16) {
                temp_t0->unk16++;
            }
        }
        func_global_asm_806BF920();
    } else {
        gCurrentActorPointer->object_properties_bitfield |= 0x1000;
        gCurrentActorPointer->y_rotation += 0x12C;
        if (temp_t0->unk0 < (-0x1C)) {
            gCurrentActorPointer->control_state = 0;
        }

        var_f0 = gCurrentActorPointer->animation_state->scale[0];
        if (gCurrentActorPointer->control_state == 1) {
            var_f0 -= 0.005;
            if (var_f0 < 0.0) {
                var_f0 = 0.0f;
            }
        } else {
            var_f0 = 0.04f;
        }
        gCurrentActorPointer->animation_state->scale[0] = var_f0;
        gCurrentActorPointer->animation_state->scale[1] = var_f0;
        gCurrentActorPointer->animation_state->scale[2] = var_f0;
        if (var_a3 != 0) {
            playSound(0x2A1, 0x7FFFU, 63.0f, 1, 0, 0);
            temp_t0->unk0 = 0;
            temp_t0->unk16--;
            gCurrentActorPointer->control_state = 1;
        }
    }
    renderActor(gCurrentActorPointer, 0U);
}

// rodata, doable
#if 1 // NMDRAFT func_bonus_8002A398
#pragma GLOBAL_ASM("asm/nonmatchings/bonus/code_2690/func_bonus_8002A398.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_bonus_8002A398(void) {
    void *sp54;
    void *sp50;
    s32 sp3C;
    Actor *var_a1_387;
    Struct807F5FD4_unk0 *temp_a0_170;
    Struct807F5FD4_unk0 *temp_a0_356;
    f32 var_f0_359;
    f32 var_f14_357;
    s16 temp_v0_209;
    s16 temp_v1_205;
    s32 var_v1_143;
    s8 temp_v0_100;
    u8 temp_v0_350;
    u8 temp_v0_369;
    u8 temp_v0_390;
    void *temp_a0_240;
    void *temp_a0_252;
    void *temp_v0_159;
    void *var_a3_33;
    void *var_t0_36;

    var_a3_33 = gCurrentActorPointer->AAD_as_array[0];
    var_t0_36 = gCurrentActorPointer->AAD_as_array[1];
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        M2C_FIELD(var_a3_33, s8 *, 0x23) = 5;
        M2C_FIELD(var_a3_33, s16 *, 0) = -2;
        D_bonus_8002D904 = 0;
        switch (current_map) {                      /* switch 1; irregular */
        case MAP_PERIL_PATH_PANIC_VERY_EASY:        /* switch 1 */
            M2C_FIELD(var_t0_36, s16 *, 0xA) = 6;
            *D_bonus_8002D900 = 0x15;
            break;
        case MAP_PERIL_PATH_PANIC_EASY:             /* switch 1 */
            M2C_FIELD(var_t0_36, s16 *, 0xA) = 8;
            *D_bonus_8002D900 = 0x12;
            break;
        case MAP_PERIL_PATH_PANIC_NORMAL:           /* switch 1 */
            M2C_FIELD(var_t0_36, s16 *, 0xA) = 0xA;
            *D_bonus_8002D900 = 0xF;
            break;
        case MAP_PERIL_PATH_PANIC_HARD:             /* switch 1 */
            M2C_FIELD(var_t0_36, s16 *, 0xA) = 0xC;
            *D_bonus_8002D900 = 0xC;
            break;
        }
        M2C_FIELD(var_t0_36, s16 *, 4) = 0x3C;
        M2C_FIELD(var_t0_36, s8 *, 6) = 0;
        M2C_FIELD(var_t0_36, s16 *, 8) = (s16) M2C_FIELD(var_t0_36, s16 *, 0xA);
        sp50 = var_t0_36;
        sp54 = var_a3_33;
        temp_v0_100 = func_global_asm_806FDB8C(1, getTextString(0x1A, 4, 1), 8U, 0.0f, 0.0f, 0.0f);
        M2C_FIELD(sp50, s8 *, 3) = temp_v0_100;
        func_global_asm_806FDAB8(temp_v0_100 & 0xFF, 0.0f);
        M2C_FIELD(sp50, s16 *, 0) = 0x1E;
        setAction(0x48, NULL, 0U);
        func_global_asm_8061C464(extra_player_info_pointer->unk104, gCurrentActorPointer, 4U, 0x800, 0x1A, 0, 0x1F, 0x15, 0x10, 0, 0.05f);
        playCutscene(NULL, 0, 1U);
        var_v1_143 = 1;
        gCurrentActorPointer->z_rotation = 0x9A;
        do {
            sp3C = var_v1_143;
            if (spawnActor(ACTOR_MINIGAME_PERILPATHPANIC_KLAPTRAP, 0x21) != 0) {
                temp_v0_159 = gLastSpawnedActor->AAD_as_array[0];
                M2C_FIELD(temp_v0_159, Actor **, 0) = (Actor *) gCurrentActorPointer;
                M2C_FIELD(temp_v0_159, s8 *, 4) = (s8) var_v1_143;
                temp_a0_170 = &D_global_asm_807F5FD4->unk0[0][var_v1_143];
                gLastSpawnedActor->position.f[0] = temp_a0_170->unk0;
                gLastSpawnedActor->position.f[1] = temp_a0_170->unk4;
                gLastSpawnedActor->position.f[2] = (f32) ((f64) temp_a0_170->unk8 + 45.0);
                gLastSpawnedActor->control_state = 0;
                gLastSpawnedActor->y_rotation = 0x800;
                gLastSpawnedActor->animation_state->scale[0] = 0.45f;
                gLastSpawnedActor->animation_state->scale[1] = 0.45f;
                gLastSpawnedActor->animation_state->scale[2] = 0.45f;
            }
            var_v1_143 += 1;
        } while (var_v1_143 != 7);
        var_t0_36 = sp50;
        var_a3_33 = sp54;
    }
    temp_v1_205 = *var_a3_33;
    if (temp_v1_205 > 0) {
        temp_v0_209 = M2C_FIELD(var_t0_36, s16 *, 0);
        if (temp_v0_209 > 0) {
            M2C_FIELD(var_t0_36, s16 *, 0) = (s16) (temp_v0_209 - 1);
        } else {
            sp54 = var_a3_33;
            sp50 = var_t0_36;
            if (spawnActor(ACTOR_MINIGAME_PERILPATHPANIC_FAIRY, 0x3D) != 0) {
                *gLastSpawnedActor->AAD_as_array[0] = (Actor *) gCurrentActorPointer;
                temp_a0_240 = D_global_asm_807F5FD4->unk0[0] + (D_bonus_8002D904 * 0x24);
                temp_a0_252 = temp_a0_240 + 0xC;
                gLastSpawnedActor->position.f[0] = (f32) ((f64) M2C_FIELD(temp_a0_240, f32 *, 0xC) + 50.0);
                gLastSpawnedActor->position.f[1] = (f32) ((f64) M2C_FIELD(temp_a0_252, f32 *, 4) + 12.0);
                gLastSpawnedActor->position.f[2] = (f32) ((f64) M2C_FIELD(temp_a0_252, f32 *, 8) - 5.0);
                gLastSpawnedActor->y_rotation = -0x400;
                gLastSpawnedActor->animation_state->scale[0] = 0.08f;
                gLastSpawnedActor->animation_state->scale[1] = 0.08f;
                gLastSpawnedActor->animation_state->scale[2] = 0.08f;
            }
            var_t0_36 = sp50;
            M2C_FIELD(var_t0_36, s16 *, 0) = 0x5A;
            D_bonus_8002D904 = 1 - D_bonus_8002D904;
            var_a3_33 = sp54;
        }
        M2C_FIELD(var_a3_33, u8 *, 0x22) = 0U;
        if ((gCurrentActorPointer->control_state == 0) && (((s32) D_global_asm_807FD610->unk30 >= 0x1F) || ((s32) D_global_asm_807FD610->unk31 >= 0x1F))) {
            if (D_global_asm_807FD610->unk2F > 0) {
                if (D_global_asm_807FD610->unk2E < -0x28) {
                    M2C_FIELD(var_a3_33, u8 *, 0x22) = 1U;
                } else if (D_global_asm_807FD610->unk2E >= 0x29) {
                    M2C_FIELD(var_a3_33, u8 *, 0x22) = 3U;
                } else {
                    M2C_FIELD(var_a3_33, u8 *, 0x22) = 2U;
                }
            } else if (D_global_asm_807FD610->unk2E < -0x28) {
                M2C_FIELD(var_a3_33, u8 *, 0x22) = 4U;
            } else if (D_global_asm_807FD610->unk2E >= 0x29) {
                M2C_FIELD(var_a3_33, u8 *, 0x22) = 5U;
            } else {
                M2C_FIELD(var_a3_33, u8 *, 0x22) = 6U;
            }
        }
        temp_v0_350 = M2C_FIELD(var_a3_33, u8 *, 0x22);
        temp_a0_356 = &D_global_asm_807F5FD4->unk0[0][temp_v0_350];
        var_f14_357 = temp_a0_356->unk4;
        var_f0_359 = temp_a0_356->unk8;
        if (temp_v0_350 != 0) {
            var_f14_357 += 27.0f;
            var_f0_359 -= 8.0f;
        }
        sp50 = var_t0_36;
        sp54 = var_a3_33;
        temp_v0_369 = func_bonus_80027548(temp_a0_356->unk0, var_f14_357, var_f0_359);
        if ((temp_v0_369 != 1) && (temp_v0_369 == 2)) {
            M2C_FIELD(sp54, s8 *, 0x25) = 0xFF;
            playSound(0x3BC, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
        }
        var_a1_387 = gCurrentActorPointer;
        temp_v0_390 = var_a1_387->control_state;
        switch (temp_v0_390) {                      /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            if (M2C_FIELD(sp50, s16 *, 8) == 0) {
                var_a1_387->control_state = 2;
                var_a1_387 = gCurrentActorPointer;
            }
            if (var_a1_387->unk11C->control_state == 5) {
                var_a1_387->control_state = 1;
                goto block_58;
            }
            break;
        case 1:                                     /* switch 2 */
            func_bonus_800265C0(0U, 1U);
            playCutscene(NULL, 1, 0x11U);
            gCurrentActorPointer->control_state = 3;
            goto block_58;
        case 2:                                     /* switch 2 */
            func_bonus_800264E0(0U, 0U);
            playCutscene(NULL, 1, 0x11U);
            gCurrentActorPointer->control_state = 3;
            goto block_58;
        }
    } else if (temp_v1_205 != -2) {
        var_a1_387 = gCurrentActorPointer;
        if (temp_v1_205 != -1) {

        } else if (!(var_a1_387->object_properties_bitfield & 0x02000000)) {
            *var_a3_33 = 1;
            sp54 = var_a3_33;
            func_global_asm_806A2B08(gCurrentActorPointer->unk11C);
            func_bonus_8002733C((Struct8002733C *) sp54);
            playSong(MUSIC_8_BONUS_MINIGAMES, 1.0f);
            goto block_58;
        }
    } else {
        if (is_cutscene_active != 1) {
            *var_a3_33 = (s16) (temp_v1_205 + 1);
            func_global_asm_806A2A10(0xDC, 0x2A, M2C_FIELD(var_t0_36, u8 *, 5));
            loadText(gCurrentActorPointer, 0U, 0xBU);
        }
block_58:
        var_a1_387 = gCurrentActorPointer;
    }
    addActorToTextOverlayRenderArray(func_bonus_80029B9C, var_a1_387, 3U);
    renderActor(gCurrentActorPointer, 0U);
}
#endif

typedef struct {
    s32 unk0;
    s8 unk4;
} AAD_PPPFairy;

typedef struct {
    u8 unk0[0x06 - 0x0];
    s16 unk6;
} AAD_bonus_8002AAA4;

void func_bonus_8002AAA4(void) {
    AAD_bonus_8002AAA4 *aaD;
    s32 pad;
    s32 pad2;
    Actor *fairy;
    s32 sp54;
    AnimationStateUnk0 *sp50;
    ActorAnimationState *animationState;
    GlobalASMStruct53 *var_s0;
    f32 dy;
    f32 dx;
    s32 i;
    AAD_PPPFairy *fairyAAD;

    aaD = gCurrentActorPointer->additional_actor_data;
    animationState = gCurrentActorPointer->animation_state;
    sp50 = animationState->unk0;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        playActorAnimation(gCurrentActorPointer, 0x239);
        gCurrentActorPointer->noclip_byte = 0x24;
        animationState = gCurrentActorPointer->animation_state;
    }
    sp54 = animationState->unk64;
    if (sp54 == 0x239) {
        for (i = 0; i < D_global_asm_807FBB34; i++) {
            fairy = D_global_asm_807FB930[i].unk0;
            if (fairy->unk58 == ACTOR_MINIGAME_PERILPATHPANIC_FAIRY) {
                dx = fairy->x_position - gCurrentActorPointer->x_position;
                dy = fairy->y_position - gCurrentActorPointer->y_position;
                if (dx < 5.0 && dx > -5.0 ) {
                    if (dy < 20.0f && dy > -20.0) {
                        fairyAAD = fairy->additional_actor_data;
                        fairyAAD->unk4 = 8;
                        playActorAnimation(gCurrentActorPointer, 0x23B);
                    }
                }
            }
        }
    }
    if (sp54 == 0x239 || sp54 == 0x23B || (sp54 == 0x238 && sp50 != NULL && sp50->unk4 > 48.0f)) {
        if (D_global_asm_807FBB85 == 1) {
            playActorAnimation(gCurrentActorPointer, 0x23C);
            aaD->unk6 = D_bonus_8002D900[0] * ((func_global_asm_806119A0() & 7) + 6);
        }
    }
    if (sp54 == 0x23A) {
        aaD->unk6--;
        if (aaD->unk6 == 0) {
            playActorAnimation(gCurrentActorPointer, 0x238);
        }
    }
    renderActor(gCurrentActorPointer, 0);
}

typedef struct {
    Actor *unk0;
    s8 unk4;
} aaD_bonus_8002AD10;

typedef struct {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
} a8D_bonus_8002AD10;

void func_bonus_8002AD10(void) {
    Struct807F5FD4_unk0 *pad1;
    aaD_bonus_8002AD10 *var_t0;
    Actor *pad2;
    a8D_bonus_8002AD10 *temp_a2;

    var_t0 = gCurrentActorPointer->additional_actor_data;
    pad2 = var_t0->unk0;
    temp_a2 = pad2->unk178;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        playActorAnimation(gCurrentActorPointer, 0x2B5);
    }
    if (var_t0->unk4 == 0 || var_t0->unk4 >= 5) {
        gCurrentActorPointer->x_position -= 1.5;
    }
    pad1 = &D_global_asm_807F5FD4->unk0[0][3];
    if (gCurrentActorPointer->x_position < pad1->unk0 - 50.0) {
        if (temp_a2->unkA > 0) {
            temp_a2->unkA--;
        }
        deleteActor(gCurrentActorPointer);
    }
    if (var_t0->unk4 != 0) {
        var_t0->unk4--;
        if (var_t0->unk4 < 4) {
            f32 temp;
            if (var_t0->unk4 == 3) {
                playSound(0x2D2, 0x7FFF, 63.0f, 7.12f, 0, 1);
            }
            temp = 0.8f;
            gCurrentActorPointer->animation_state->scale_x *= temp;
            gCurrentActorPointer->animation_state->scale_y *= temp;
            gCurrentActorPointer->animation_state->scale_z *= temp;
        }
        if (var_t0->unk4 == 0) {
            deleteActor(gCurrentActorPointer);
        }
    }
    renderActor(gCurrentActorPointer, 0);
}

typedef struct {
    /* 0x00 */ f32 x_position;
    /* 0x04 */ f32 z_position;
    /* 0x08 */ f32 x_velocity;
    /* 0x0C */ f32 z_velocity;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ u8  unk1A[0x1C - 0x1A];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ u8  unk20[0x22 - 0x20];
    /* 0x22 */ s16 seconds_left;
    /* 0x24 */ u8  unk24;
    /* 0x25 */ u8  unk25;
    /* 0x26 */ s8  unk26;
    /* 0x27 */ u8  unk27[0x28 - 0x27];
    /* 0x28 */ s16 flys_left;
    /* 0x2A */ s16 flys_to_swat;
    /* 0x2C */ s8  unk2C;
    /* 0x2D */ s8  unk2D[1];
} BigBugBashAAD;

typedef struct {
    /* 0x00 */ Actor *parent;
    /* 0x04 */ f32 x_position;
    /* 0x08 */ f32 z_position;
    /* 0x0C */ u8 unkC[0xE - 0xC];
    /* 0x0E */ u16 unkE;
} BigBugBashBugAAD;

typedef struct {
    /* 0x00 */ Actor *parent;
} BigBugBashFlyswatterAAD;

void func_bonus_8002AED8(void) {
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f20;
    f32 pad2;
    f32 temp_f22_2;
    f32 temp_f22;
    f32 temp_f16; // sp6C
    AnimationStateUnk0 *sp68;
    f32 copy;
    s32 var_s3;
    BigBugBashBugAAD *temp_s0;
    BigBugBashFlyswatterAAD *blah;
    BigBugBashAAD *temp_s4;
    s16 temp_v1;

    sp68 = gCurrentActorPointer->animation_state->unk0;
    temp_s4 = (BigBugBashAAD*) gCurrentActorPointer->additional_actor_data;
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        gPlayerPointer->control_state = 0x77;
        gPlayerPointer->control_state_progress = 0;
        temp_s4->x_position = gCurrentActorPointer->x_position + 10.0;
        temp_s4->z_position = gCurrentActorPointer->z_position + 8.0;
        gCurrentActorPointer->y_position += 50.0;
        switch (current_map) {                      /* switch 1; irregular */
        case MAP_BIG_BUG_BASH_VERY_EASY:            /* switch 1 */
            temp_s4->flys_to_swat = 4;
            break;
        case MAP_BIG_BUG_BASH_EASY:                 /* switch 1 */
            temp_s4->flys_to_swat = 6;
            break;
        case MAP_BIG_BUG_BASH_NORMAL:               /* switch 1 */
            temp_s4->flys_to_swat = 8;
            break;
        case MAP_BIG_BUG_BASH_HARD:                 /* switch 1 */
            temp_s4->flys_to_swat = 0xA;
            break;
        }
        temp_s4->unk26 = 0;
        temp_s4->seconds_left = 0x3C;
        temp_s4->flys_left = temp_s4->flys_to_swat;
        temp_s4->unk25 = func_global_asm_806FDB8C(1, getTextString(0x1AU, 2, 1), 8, 0, 0, 0);
        func_global_asm_806FDAB8(temp_s4->unk25, 0);
        func_global_asm_80659670(1.0f, 1.0f, 1.0f, -1);
        gCurrentActorPointer->z_rotation = 0;
        gCurrentActorPointer->y_rotation = 0x800;
        func_global_asm_80613C48(gCurrentActorPointer, 0x5FB, 0.0f, 0.0f);
        gCurrentActorPointer->animation_state->scale[0] = 0.2f;
        gCurrentActorPointer->animation_state->scale[1] = 0.2f;
        gCurrentActorPointer->animation_state->scale[2] = 0.2f;
        playCutscene(0, 0, 1U);
        gCurrentActorPointer->control_state = 3;
        temp_s4->unk1C = 0.0f;
        temp_s4->unk10 = 0.0f;
        temp_s4->unk14 = 0.0f;
        temp_s4->x_velocity = 0.0f;
        temp_s4->z_velocity = 0.0f;
        spawnActor(ACTOR_FLYSWATTER_SHADOW, 0x55);
        blah = (BigBugBashFlyswatterAAD*)gLastSpawnedActor->additional_actor_data;
        blah->parent = (Actor *) gCurrentActorPointer;
        temp_s4->unk2C = 0x3C;
        for (var_s3 = 0; var_s3 < 1; var_s3++) temp_s4->unk2D[var_s3] = 1;
    }

    for (var_s3 = 0; var_s3 < 1; var_s3++) {
        if (temp_s4->unk2D[var_s3] > 0) {
            temp_s4->unk2D[var_s3]--;
            if ((temp_s4->unk2D[var_s3] == 0) && (spawnActor(ACTOR_MINIGAME_BIGBUGBASH_BUG, 0x53) != 0)) {
                temp_s0 = (BigBugBashBugAAD*) gLastSpawnedActor->additional_actor_data;
                temp_s0->parent = (Actor *) gCurrentActorPointer;
                temp_s0->x_position = gLastSpawnedActor->x_position;
                temp_s0->z_position = gLastSpawnedActor->z_position;
                temp_s0->unkE = 2;
                temp_v1 = func_global_asm_80665DE0(temp_s4->x_position, temp_s4->z_position, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position) + 0x800;
                temp_s0->x_position = (func_global_asm_80612794(temp_v1) * 70.0) + temp_s4->x_position;
                temp_s0->z_position = (func_global_asm_80612790(temp_v1) * 70.0) + temp_s4->z_position;
                if (temp_s4->unk2C == 0) {
                    gLastSpawnedActor->x_position = temp_s0->x_position;
                    gLastSpawnedActor->y_position = gCurrentActorPointer->y_position - 30.0;
                    gLastSpawnedActor->z_position = temp_s0->z_position;
                } else {
                    gLastSpawnedActor->x_position = temp_s4->x_position - 30.0;
                    gLastSpawnedActor->z_position = temp_s4->x_position;
                    gLastSpawnedActor->y_position = gCurrentActorPointer->y_position - 30.0;
                }
            }
        }
    }
    if (temp_s4->unk2C != 0) {
        temp_s4->unk2C--;
    }
    temp_s4->unk18 += 0x19;
    if (gCurrentActorPointer->control_state < 2) {
        temp_f22_2  = func_global_asm_80612794(character_change_array[cc_player_index].unk2C8);
        temp_f0  = func_global_asm_80612790(character_change_array[cc_player_index].unk2C8);
        temp_f20 = D_global_asm_807ECDEC->stick_x * 0.04f;
        temp_f2 = D_global_asm_807ECDEC->stick_y * 0.04f;
        temp_f16 = ((temp_f20 * temp_f0) - (temp_f2 * temp_f22_2)) - temp_s4->unk10;
        temp_s4->unk10 += temp_f16 * 0.125f;
        temp_s4->unk14 += (((temp_f20 * temp_f22_2) + (temp_f2 * temp_f0)) - temp_s4->unk14) * 0.25f;
        temp_s4->x_velocity += temp_s4->unk10;
        temp_s4->z_velocity -= temp_s4->unk14;
    }

    switch (gCurrentActorPointer->control_state) {
    case 0:
        copy = temp_s4->unk1C;
        temp_s4->unk1C += ((-temp_f16 * 4.0f) - copy) * 0.125f;
        if (temp_s4->unk1C < 0.0f) {
            if (temp_s4->unk1C < -8.0f) {
                temp_s4->unk1C = -8.0f;
            }
            if (copy >= 0.0f) {
                func_global_asm_80613C48(gCurrentActorPointer, 0x5FC, 0.0f, 0.0f);
            }
            if (sp68 != 0) {
                func_global_asm_80614644(gCurrentActorPointer, sp68, -temp_s4->unk1C);
            }
        } else {
            if (temp_s4->unk1C > 8.0f) {
                temp_s4->unk1C = 8.0f;
            }
            if (copy < 0.0f) {
                func_global_asm_80613C48(gCurrentActorPointer, 0x5FB, 0.0f, 0.0f);
            }
            if (sp68 != 0) {
                func_global_asm_80614644(gCurrentActorPointer, sp68, temp_s4->unk1C);
            }
        }
        if (temp_s4->flys_left == 0) {
            gCurrentActorPointer->control_state = 5;
        }
        if (gCurrentActorPointer->unk11C->control_state == 5) {
            gCurrentActorPointer->control_state = 6;
        }
        if ((gCurrentActorPointer->control_state == 0) && (character_change_array[cc_player_index].new_controller_inputs->button & 0xE000)) {
            playSound(0x25, 0x7FFF, 63.0f, 0.51f, 0U, 0U);
            func_global_asm_80613C48(gCurrentActorPointer, 0x5FD, 0.0f, 1.0f);
            gCurrentActorPointer->control_state = 1;
        }
        break;
    case 1:
    case 2:
        if ((sp68->unk4 > 10.0f) && (sp68->unk4 < 14.0f)) {
            gCurrentActorPointer->control_state = 2;
        } else {
            gCurrentActorPointer->control_state = 1;
        }
        if (sp68->unk24 == 0.0f) {
            func_global_asm_80613C48(gCurrentActorPointer, 0x5FC, 0.0f, 1.0f);
            gCurrentActorPointer->control_state = 0;
            temp_s4->unk1C = 0.0f;
        }
        break;
    case 3:
        if (is_cutscene_active != 1) {
            gCurrentActorPointer->control_state = 4;
            func_global_asm_806A2A10(0xDC, 0x2A, temp_s4->seconds_left);
            loadText(gCurrentActorPointer, 0U, 0xAU);
        }
        break;
    case 4:
        if (!(gCurrentActorPointer->object_properties_bitfield & 0x02000000)) {
            gCurrentActorPointer->control_state = 0;
            func_global_asm_806A2B08(gCurrentActorPointer->unk11C);
            playSong(MUSIC_8_BONUS_MINIGAMES, 1.0f);
        }
        break;
    case 5:
    case 6:
        if (gCurrentActorPointer->control_state == 6) {
            func_bonus_800265C0(0U, 1U);
        } else {
            func_bonus_800264E0(0U, 0U);
        }
        playCutscene(0, 1, 0x11U);
        gCurrentActorPointer->control_state = 7;
        break;
    }
    temp_f20 = temp_s4->x_velocity * 0.85;
    temp_f22 = temp_s4->z_velocity - 40.0;
    temp_f16 = sqrtf((temp_f20 * temp_f20) + (temp_f22 * temp_f22));
    if (temp_f16 > 80.0f) {
        temp_f16 = 80.0f / temp_f16;
        temp_s4->x_velocity = (temp_f20 * temp_f16) / 0.85;
        temp_s4->z_velocity = (temp_f22 * temp_f16) + 40.0;
    }
    gCurrentActorPointer->x_position = (5.0 * func_global_asm_80612794(temp_s4->unk18))     + (temp_s4->x_position + (temp_s4->x_velocity * 0.8));
    gCurrentActorPointer->z_position = (2.0 * func_global_asm_80612790(temp_s4->unk18 * 2)) + (temp_s4->z_position + (temp_s4->z_velocity * 0.9));
    gPlayerPointer->x_position = temp_s4->x_position + (temp_s4->x_velocity * 0.5f);
    gPlayerPointer->y_position = gCurrentActorPointer->y_position;
    gPlayerPointer->z_position = temp_s4->z_position + (temp_s4->z_velocity * 0.5f);
    addActorToTextOverlayRenderArray(func_bonus_80029B9C, gCurrentActorPointer, 3U);
    renderActor(gCurrentActorPointer, 0U);
}

// regalloc, stack
// https://decomp.me/scratch/kcLfg
#if 1 // NMDRAFT func_bonus_8002B920
#pragma GLOBAL_ASM("asm/nonmatchings/bonus/code_2690/func_bonus_8002B920.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_bonus_8002B920(void) {
    void *sp48;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    Actor *temp_s0_21;
    f32 temp_f10_175;
    f32 temp_f12_267;
    f32 temp_f2_250;
    f32 temp_f2_265;
    f64 temp_f0_270;
    f64 temp_f0_283;
    s16 temp_s0_160;
    s16 temp_s0_167;
    s16 temp_v0_297;
    s16 temp_v0_68;
    s32 var_v0_305;
    s8 temp_v0_64;
    void *temp_s1_25;
    void *temp_s2_30;
    void *temp_t6_27;
    void *temp_v1_306;

    temp_s0_21 = gCurrentActorPointer;
    temp_s1_25 = temp_s0_21->AAD_as_array[0];
    temp_t6_27 = M2C_FIELD(temp_s1_25, void **, 0);
    sp48 = temp_t6_27;
    temp_s2_30 = M2C_FIELD(temp_t6_27, void **, 0x174);
    if (!(temp_s0_21->object_properties_bitfield & 0x10)) {
        playActorAnimation(temp_s0_21, 0x32F);
        gCurrentActorPointer->animation_state->scale[0] = 0.06f;
        gCurrentActorPointer->animation_state->scale[1] = 0.06f;
        gCurrentActorPointer->animation_state->scale[2] = 0.06f;
        func_global_asm_80604CBC(gCurrentActorPointer, 0x10E, 0x3CU, 1U, 0U, 0xFFU, 1.0f, 0);
    }
    if (temp_s0_21->control_state == 0) {
        temp_v0_64 = M2C_FIELD(temp_s2_30, s8 *, 0x2C);
        if (temp_v0_64 == 0) {
            temp_v0_68 = M2C_FIELD(temp_s1_25, s16 *, 0xC);
            if (temp_v0_68 > 0) {
                if (temp_v0_68 == 0x28) {
                    func_global_asm_8060866C(temp_s0_21, 0x801, 0xFFU, 3.0f, 2U, 0U);
                }
                M2C_FIELD(temp_s1_25, s16 *, 0xC) = (s16) (M2C_FIELD(temp_s1_25, s16 *, 0xC) - 1);
                sp40 = 5.0f;
            } else {
                sp40 = 3.0f;
            }
            gCurrentActorPointer->y_rotation -= func_global_asm_806CC10C((s16) (func_global_asm_80665DE0(temp_s0_21->position.f[0], temp_s0_21->position.f[2], M2C_FIELD(temp_s1_25, f32 *, 4), M2C_FIELD(temp_s1_25, f32 *, 8)) + 0x800), gCurrentActorPointer->y_rotation) >> 3;
            gCurrentActorPointer->position.f[0] += func_global_asm_80612794(gCurrentActorPointer->y_rotation) * sp40;
            gCurrentActorPointer->position.f[2] += func_global_asm_80612790(gCurrentActorPointer->y_rotation) * sp40;
            M2C_FIELD(temp_s1_25, s16 *, 0xE) = (s16) (M2C_FIELD(temp_s1_25, s16 *, 0xE) - 1);
            if (M2C_FIELD(temp_s1_25, s16 *, 0xE) <= 0) {
                if (M2C_FIELD(temp_s1_25, s16 *, 0xC) > 0) {
                    M2C_FIELD(temp_s1_25, s16 *, 0xE) = (s16) ((func_global_asm_806119A0() & 7) + 0xA);
                } else {
                    M2C_FIELD(temp_s1_25, s16 *, 0xE) = (s16) ((func_global_asm_806119A0() & 0x3F) + 0xF);
                }
                temp_s0_160 = func_global_asm_80665DE0(M2C_FIELD(temp_s2_30, f32 *, 0), M2C_FIELD(temp_s2_30, f32 *, 4), M2C_FIELD(temp_s1_25, f32 *, 4), M2C_FIELD(temp_s1_25, f32 *, 8));
                temp_s0_167 = temp_s0_160 + ((func_global_asm_806119A0() & 7) << 8) + 0x400;
                temp_f10_175 = (f32) ((f64) func_global_asm_806119FC() * 70.0);
                sp3C = temp_f10_175;
                M2C_FIELD(temp_s1_25, f32 *, 4) = (f32) ((func_global_asm_80612794(temp_s0_167) * sp3C) + M2C_FIELD(temp_s2_30, f32 *, 0));
                M2C_FIELD(temp_s1_25, f32 *, 8) = (f32) ((func_global_asm_80612790(temp_s0_167) * temp_f10_175) + M2C_FIELD(temp_s2_30, f32 *, 4));
            }
        } else {
            if (temp_v0_64 == 0x28) {
                func_global_asm_8060866C(temp_s0_21, 0x801, 0xFFU, 3.0f, 2U, 0U);
            }
            gCurrentActorPointer->position.f[1] = (f32) (((f64) func_global_asm_80612794(M2C_FIELD(temp_s2_30, s16 *, 0x18)) * 5.0) + ((f64) M2C_FIELD(sp48, f32 *, 0x80) - 30.0));
        }
    } else {
        temp_s0_21->shadow_opacity -= 4;
        if (gCurrentActorPointer->shadow_opacity < 5) {
            gCurrentActorPointer->shadow_opacity = 0;
            deleteActor(gCurrentActorPointer);
        }
    }
    if (M2C_FIELD(sp48, u8 *, 0x154) == 2) {
        temp_f2_250 = (func_global_asm_80612794(M2C_FIELD(sp48, s16 *, 0xE6)) * 65.0f) + M2C_FIELD(sp48, f32 *, 0x7C);
        sp38 = temp_f2_250;
        temp_f2_265 = temp_f2_250 - gCurrentActorPointer->position.f[0];
        temp_f12_267 = ((func_global_asm_80612790(M2C_FIELD(sp48, s16 *, 0xE6)) * 65.0f) + M2C_FIELD(sp48, f32 *, 0x84)) - gCurrentActorPointer->position.f[2];
        if (gCurrentActorPointer->control_state == 0) {
            temp_f0_270 = (f64) temp_f2_265;
            if ((temp_f0_270 < 12.0) && (temp_f0_270 > -12.0) && (temp_f0_283 = (f64) temp_f12_267, (temp_f0_283 < 12.0)) && (temp_f0_283 > -12.0)) {
                func_global_asm_80605314(gCurrentActorPointer, 0U);
                playActorAnimation(gCurrentActorPointer, 0x331);
                temp_v0_297 = M2C_FIELD(temp_s2_30, s16 *, 0x2A);
                if (temp_v0_297 != 0) {
                    M2C_FIELD(temp_s2_30, s16 *, 0x2A) = (s16) (temp_v0_297 - 1);
                }
                var_v0_305 = 0;
                do {
                    temp_v1_306 = temp_s2_30 + var_v0_305;
                    if (M2C_FIELD(temp_v1_306, s8 *, 0x2D) == 0) {
                        M2C_FIELD(temp_v1_306, s8 *, 0x2D) = 0x1E;
                        var_v0_305 = 1;
                    }
                    var_v0_305 += 1;
                } while (var_v0_305 <= 0);
                gCurrentActorPointer->control_state = 1;
                func_global_asm_8060866C(gCurrentActorPointer, 0x16, 0xFFU, 1.0f, 0x14U, 0U);
                gCurrentActorPointer->shadow_opacity = 0xFF;
                gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
            } else if (((temp_f2_265 * temp_f2_265) + (temp_f12_267 * temp_f12_267)) < 900.0f) {
                M2C_FIELD(temp_s1_25, s16 *, 0xC) = 0x3C;
                M2C_FIELD(temp_s1_25, s16 *, 0xE) = 1;
            }
        }
    }
    renderActor(gCurrentActorPointer, 0U);
}
#endif

extern f32 D_bonus_8002DE40;
extern f64 D_bonus_8002DE48;

typedef struct {
    Actor* unk0;
    f32 unk4;
    f32 unk8;
    s16 unkC;
    s16 unkE;
} AAD_bonus_8002B920;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s16 unk18;
    s16 unk1A;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s16 unk28;
    s16 unk2A;
    s8 unk2C;
    s8 unk2D[1];
} AAD_bonus_8002B920_2;

/*
void func_bonus_8002B920(void) {
    AAD_bonus_8002B920 *aaD1;
    AAD_bonus_8002B920_2 *aaD2;
    Actor *temp_t6;

    aaD1 = gCurrentActorPointer->additional_actor_data;
    temp_t6 = aaD1->unk0;
    aaD2 = temp_t6->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        f32 temp;
        playActorAnimation(gCurrentActorPointer, 0x32F);
        gCurrentActorPointer->animation_state->scale_z = \
        gCurrentActorPointer->animation_state->scale_y = \
        gCurrentActorPointer->animation_state->scale_x = temp = D_bonus_8002DE40;
        func_global_asm_80604CBC(gCurrentActorPointer, 0x10E, 0x3C, 1, 0, 0xFF, 1.0f, 0);
    }
    if (gCurrentActorPointer->control_state == 0) {
        f32 sp40;
        if (aaD2->unk2C == 0) {
            if (aaD1->unkC > 0) {
                if (aaD1->unkC == 0x28) {
                    func_global_asm_8060866C(gCurrentActorPointer, 0x801, 0xFF, 3.0f, 2, 0);
                }
                aaD1->unkC--;
                sp40 = 5.0f;
            } else {
                sp40 = 3.0f;
            }
            gCurrentActorPointer->y_rotation -= func_global_asm_806CC10C(func_global_asm_80665DE0(gCurrentActorPointer->x_position, gCurrentActorPointer->z_position, aaD1->unk4, aaD1->unk8) + 0x800, gCurrentActorPointer->y_rotation) >> 3;
            gCurrentActorPointer->x_position += func_global_asm_80612794(gCurrentActorPointer->y_rotation) * sp40;
            gCurrentActorPointer->z_position += func_global_asm_80612790(gCurrentActorPointer->y_rotation) * sp40;
            aaD1->unkE--;
            if (aaD1->unkE <= 0) {
                s32 temp_s0_3;
                f32 temp_f10;
                if (aaD1->unkC > 0) {
                    aaD1->unkE = (func_global_asm_806119A0() & 7) + 0xA;
                } else {
                    aaD1->unkE = (func_global_asm_806119A0() & 0x3F) + 0xF;
                }
                temp_s0_3 = func_global_asm_80665DE0(aaD2->unk0, aaD2->unk4, aaD1->unk4, aaD1->unk8) + ((func_global_asm_806119A0() & 7) << 8) + 0x400;
                temp_f10 = func_global_asm_806119FC() * D_bonus_8002DE48;
                aaD1->unk4 = (func_global_asm_80612794(temp_s0_3) * temp_f10) + aaD2->unk0;
                aaD1->unk8 = (func_global_asm_80612790(temp_s0_3) * temp_f10) + aaD2->unk4;
            }
        } else {
            if (aaD2->unk2C == 0x28) {
                func_global_asm_8060866C(gCurrentActorPointer, 0x801, 0xFF, 3.0f, 2, 0);
            }
            gCurrentActorPointer->y_position = (func_global_asm_80612794(aaD2->unk18) * 5.0) + (temp_t6->y_position - 30.0);
        }
    } else {
        gCurrentActorPointer->shadow_opacity -= 4;
        if (gCurrentActorPointer->shadow_opacity < 5) {
            gCurrentActorPointer->shadow_opacity = 0;
            deleteActor(gCurrentActorPointer);
        }
    }
    if (temp_t6->control_state == 2) {
        f32 dz;
        f32 dx;
        dx = ((func_global_asm_80612794(temp_t6->y_rotation) * 65.0f) + temp_t6->x_position) - gCurrentActorPointer->x_position;
        dz = ((func_global_asm_80612790(temp_t6->y_rotation) * 65.0f) + temp_t6->z_position) - gCurrentActorPointer->z_position;
        if (gCurrentActorPointer->control_state == 0) {
            if ((dx < 12.0) && (dx > -12.0) && ((dz < 12.0)) && (dz > -12.0)) {
                s32 var_v0;
                func_global_asm_80605314(gCurrentActorPointer, 0);
                playActorAnimation(gCurrentActorPointer, 0x331);
                if (aaD2->unk2A != 0) {
                    aaD2->unk2A--;
                }
                var_v0 = 0;
                do {
                    if (aaD2->unk2D[var_v0] == 0) {
                        aaD2->unk2D[var_v0] = 0x1E;
                        var_v0 = 1;
                    }
                    var_v0++;
                } while (var_v0 <= 0);
                gCurrentActorPointer->control_state = 1;
                func_global_asm_8060866C(gCurrentActorPointer, 0x16, 0xFF, 1.0f, 0x14, 0);
                gCurrentActorPointer->shadow_opacity = 0xFF;
                gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
            } else if ((SQ(dx) + SQ(dz)) < SQ(30.0f)) {
                aaD1->unkC = 0x3C;
                aaD1->unkE = 1;
            }
        }
    }
    renderActor(gCurrentActorPointer, 0);
}
*/

typedef struct BonusStruct1 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s16 unk10;
} BonusStruct1;

typedef struct bonus_additional_actor_data {
    Actor* unk0;
    BonusStruct1* unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 pad0[0x7C - 0x14];
    f32 x_position;
    f32 y_position;
    f32 z_position;
} BonusAdditionalActorData;

void func_bonus_8002BE44(void) {
    BonusAdditionalActorData *temp_a0;
    Actor *new_var7;
    AnimationStateUnk0 *sp24;
    AnimationStateUnk0 *temp_t8;
    f32 temp_f0;
    s16 phi_a1;

    temp_a0 = (BonusAdditionalActorData *) gCurrentActorPointer->additional_data_pointer;
    new_var7 = temp_a0->unk0;
    sp24 = gCurrentActorPointer->animation_state->unk0;
    temp_t8 = new_var7->animation_state->unk0;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->z_rotation = 0;
        gCurrentActorPointer->y_rotation = 0x800;
        func_global_asm_80613C48(gCurrentActorPointer, 0x5FB, 0, 0);
        temp_f0 = 0.2f;
        gCurrentActorPointer->animation_state->scale_x = temp_f0;
        gCurrentActorPointer->animation_state->scale_y = temp_f0;
        gCurrentActorPointer->animation_state->scale_z = temp_f0;
    }
    gCurrentActorPointer->x_position = new_var7->x_position;
    gCurrentActorPointer->y_position = new_var7->y_position - 35.0;
    gCurrentActorPointer->z_position = new_var7->z_position;
    if (sp24 && temp_t8) {
        phi_a1 = temp_t8->unk10;
        if (phi_a1 == 0x5FD) {
            phi_a1 = 0x5FE;
        }
        if (phi_a1 != sp24->unk10) {
            func_global_asm_80613C48(gCurrentActorPointer, phi_a1, 0, 0);
        }
        func_global_asm_80614644(gCurrentActorPointer, sp24, temp_t8->unk4);
    }
    renderActor(gCurrentActorPointer, 0);
}

typedef struct {
    /* 0x00 */ f32 x_position;
    /* 0x04 */ f32 y_position;
    /* 0x08 */ f32 z_position;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 seconds_left;
    /* 0x22 */ u8  unk22;
    /* 0x23 */ u8  unk23;
    /* 0x24 */ u8  unk24;
    /* 0x25 */ u8  unk25;
    /* 0x26 */ s16 kalptraps_left;
    /* 0x28 */ s16 kalptraps_to_find;
    /* 0x2A */ s8  unk2A[1];
} SearchlightSeekAAD;

typedef struct {
    /* 0x00 */ Actor *parent;
    /* 0x04 */ s16 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s16 unkC;
} SearchlightSeekKlaptrapAAD;

void func_bonus_8002BF98(void) {
    f32 sp84;
    f32 temp_f0;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f16;
    f32 temp_f18;
    s32 var_s2;
    SearchlightSeekKlaptrapAAD *temp_s0;
    s16 temp_a0;
    SearchlightSeekAAD *temp_s5;
    temp_s5 = (SearchlightSeekAAD *) gCurrentActorPointer->additional_data_pointer;
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        gPlayerPointer->control_state = 0x77;
        gPlayerPointer->control_state_progress = 0;
        gPlayerPointer->noclip_byte = 1;
        temp_s5->x_position = 1.0f;
        temp_s5->y_position = gCurrentActorPointer->x_position;
        temp_s5->z_position = gCurrentActorPointer->z_position;
        switch (current_map) {
            case MAP_SEARCHLIGHT_SEEK_VERY_EASY:
                temp_s5->kalptraps_to_find = 4;
                D_bonus_8002D90C = 1.0f;
                break;

            case MAP_SEARCHLIGHT_SEEK_EASY:
                temp_s5->kalptraps_to_find = 6;
                D_bonus_8002D90C = 1.3f;
                break;

            case MAP_SEARCHLIGHT_SEEK_NORMAL:
                temp_s5->kalptraps_to_find = 8;
                D_bonus_8002D90C = 1.6f;
                break;

            case MAP_SEARCHLIGHT_SEEK_HARD:
                temp_s5->kalptraps_to_find = 0xA;
                D_bonus_8002D90C = 1.9f;
                break;
        }

        temp_s5->unk24 = 0;
        temp_s5->kalptraps_left = temp_s5->kalptraps_to_find;
        temp_s5->seconds_left = 0x3C;
        temp_s5->unk23 = func_global_asm_806FDB8C(1, getTextString(0x1AU, 2, 1), 8, 0, 0, 0);
        func_global_asm_806FDAB8(temp_s5->unk23, 0);
        gCurrentActorPointer->animation_state->scale[0] = 0.33f;
        gCurrentActorPointer->animation_state->scale[1] = 0.33f;
        gCurrentActorPointer->animation_state->scale[2] = 0.33f;
        func_global_asm_8061C464(extra_player_info_pointer->unk104, gCurrentActorPointer, 4U, 0x800, 0x1A, 0, 0x1F, 0x15, 0x10, 0, 0.05f);
        playCutscene(0, 0, 1U);
        gCurrentActorPointer->control_state = 3;
        temp_s5->unk14 = 0.0f;
        temp_s5->unk18 = 0.0f;
        temp_s5->unk0C = 0.0f;
        temp_s5->unk10 = 0.0f;
        temp_s5->x_position = 1.0f;
        for (var_s2 = 0; var_s2 < 1; var_s2++) temp_s5->unk2A[var_s2] = 1;
    }

    for (var_s2 = 0; var_s2 < 1; var_s2++) {
        if (temp_s5->unk2A[var_s2] > 0) {
            temp_s5->unk2A[var_s2]--;
            if ((temp_s5->unk2A[var_s2] == 0) && (spawnActor(ACTOR_MINIGAME_SEARCHLIGHTSEEK_KLAPTRAP, 0x21) != 0)) {
                temp_s0 = (SearchlightSeekKlaptrapAAD *) gLastSpawnedActor->additional_data_pointer;
                temp_s0->parent = gCurrentActorPointer;
                temp_s0->unkC = 2;
                temp_s0->unkC = (func_global_asm_806119A0() % 64) + 0xF;
                temp_s0->unk4 = func_global_asm_806119A0() % 16;
                temp_s0->unk8 = (func_global_asm_806119FC() * 40.0) + 15.0;
                temp_a0 = (temp_s0->unk4 * 0xC8) - 0x578;
                gLastSpawnedActor->x_position = (func_global_asm_80612794(temp_a0) * temp_s0->unk8) + temp_s5->y_position;
                gLastSpawnedActor->y_position = gCurrentActorPointer->y_position;
                gLastSpawnedActor->z_position = (func_global_asm_80612790(temp_a0) * temp_s0->unk8) + temp_s5->z_position;
            }
        }
    }

    temp_s5->unk1C += 0x19;
    if ((gCurrentActorPointer->control_state == 0) || (gCurrentActorPointer->control_state == 1)) {
        temp_s5->x_position -= 0.03333333333333333;
        if (temp_s5->x_position < 0.0) {
            temp_s5->x_position = 0.0f;
        }
    }
    else {
        temp_s5->x_position += 0.03333333333333333;
        if (temp_s5->x_position > 1.0) {
            temp_s5->x_position = 1.0f;
        }
    }
    func_global_asm_80659670(temp_s5->x_position, temp_s5->x_position, temp_s5->x_position, -1);
    switch (gCurrentActorPointer->control_state) {
        case 0:
            sp84 = func_global_asm_80612794(character_change_array[cc_player_index].unk2C8);
            temp_f0 = func_global_asm_80612790(character_change_array[cc_player_index].unk2C8);
            sp74 = D_global_asm_807ECDEC->stick_x * 0.06f;
            temp_f12 = D_global_asm_807ECDEC->stick_y * 0.06f;
            temp_f18 = temp_f12;
            temp_f12 = ((sp74 * temp_f0) - (temp_f18 * sp84)) - temp_s5->unk14;
            temp_s5->unk14 += temp_f12 * 0.155f;
            temp_s5->unk18 += (((sp74 * sp84) + (temp_f18 * temp_f0)) - temp_s5->unk18) * 0.25f;
            temp_s5->unk0C += temp_s5->unk14;
            temp_s5->unk10 -= temp_s5->unk18;
            if (temp_s5->kalptraps_left == 0) {
                gCurrentActorPointer->control_state = 5;
            }
            if (gCurrentActorPointer->unk11C->control_state == 5) {
                gCurrentActorPointer->control_state = 6;
            }
            if (temp_s5->unk1E > 0) {
                temp_s5->unk1E--;
            }
            if ((temp_s5->unk1E <= 0) && (character_change_array[cc_player_index].new_controller_inputs->button & 0xE000)) {
                playSound(0x59, 0x7FFF, 63.0f, 1.0f, 0x1EU, 0U);
                sp7C = character_change_array->look_at_eye[0] + (func_global_asm_80612794(character_change_array->unk2C8) * 30.0f);
                sp78 = character_change_array->look_at_eye[1] - 25.0f;
                sp74 = character_change_array->look_at_eye[2] + (func_global_asm_80612790(character_change_array->unk2C8) * 30.0f);
                func_global_asm_806907F0(sp7C, sp78, sp74);
                func_global_asm_80690A28(0x23, 1, 0.8f, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 625.0f, gCurrentActorPointer);
                temp_s5->unk1E = 0x1E;
            }
            break;

        case 3:
            if (is_cutscene_active != 1) {
                gCurrentActorPointer->control_state = 4;
                func_global_asm_806A2A10(0xDC, 0x2A, temp_s5->seconds_left);
                loadText(gCurrentActorPointer, 0U, 0xCU);
            }
            break;

        case 4:
            if (!(gCurrentActorPointer->object_properties_bitfield & 0x02000000)) {
                gCurrentActorPointer->control_state = 0;
                func_global_asm_806A2B08(gCurrentActorPointer->unk11C);
                playSong(MUSIC_8_BONUS_MINIGAMES, 1.0f);
            }
            break;

        case 5:
        case 6:
            if (gCurrentActorPointer->control_state == 6) {
                func_bonus_800265C0(0U, 1U);
            }
            else {
                func_bonus_800264E0(0U, 0U);
            }
            playCutscene(0, 1, 0x11U);
            gCurrentActorPointer->control_state = 7;
            break;
    }

    sp7C = temp_s5->unk0C;
    sp74 = temp_s5->unk10;
    temp_f0 = sqrtf((sp7C * sp7C) + (sp74 * sp74));
    if (temp_f0 > 110.0f) {
        temp_f12 = 110.0f / temp_f0;
        temp_s5->unk0C = sp7C * temp_f12;
        temp_s5->unk10 = sp74 * temp_f12;
    }
    gCurrentActorPointer->x_position = (func_global_asm_80612794(temp_s5->unk1C) * 5.0) + (temp_s5->y_position + temp_s5->unk0C);
    gCurrentActorPointer->z_position = (2.0 * func_global_asm_80612790(temp_s5->unk1C * 2)) + (temp_s5->z_position + temp_s5->unk10);
    gPlayerPointer->x_position = temp_s5->y_position + (temp_s5->unk0C * 0.5f);
    gPlayerPointer->y_position = gCurrentActorPointer->y_position;
    gPlayerPointer->z_position = temp_s5->z_position + (temp_s5->unk10 * 0.5f);
    addActorToTextOverlayRenderArray(func_bonus_8002CC08, gCurrentActorPointer, 3U);
    temp_f12 = gCurrentActorPointer->x_position;
    sp74 = gCurrentActorPointer->y_position;
    temp_f0 = gCurrentActorPointer->z_position;
    createLight(temp_f12, sp74 + 25.0, temp_f0, temp_f12, sp74, temp_f0, 25.0f, 1U, 0xFFU, 0xFFU, 0xFFU);
}

extern f32 D_bonus_8002D90C;
extern u8 D_global_asm_807FBB85;

typedef struct {
    Actor* unk0;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    s16 unkC;
} AAD_bonus_8002C8EC;

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s16 unk28;
    s8 unk2A[1];
    s32 unk2C;
} AAD_bonus_8002C8EC_2;

void func_bonus_8002C8EC(void) {
    s32 pad[3];
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    s16 temp_s0_2;
    s32 var_v0;
    Actor *temp;
    AAD_bonus_8002C8EC *temp_s2;
    AAD_bonus_8002C8EC_2 *temp_s3;
    AAD_bonus_8002C8EC_2 *temp_v1_2;

    temp_s2 = gCurrentActorPointer->additional_actor_data;
    temp = temp_s2->unk0;
    temp_s3 = temp->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        playActorAnimation(gCurrentActorPointer, 0x232);
        gCurrentActorPointer->noclip_byte = 0x24;
        gCurrentActorPointer->animation_state->scale_x = 0.25f;
        gCurrentActorPointer->animation_state->scale_y = 0.25f;
        gCurrentActorPointer->animation_state->scale_z = 0.25f;
    }
    if (gCurrentActorPointer->control_state == 0) {
        sp40 = D_bonus_8002D90C;
        temp_s0_2 = (temp_s2->unk4 * 200) - 1400;
        sp30 = (func_global_asm_80612794(temp_s0_2) * temp_s2->unk8) + temp_s3->unk4;
        sp34 = (func_global_asm_80612790(temp_s0_2) * temp_s2->unk8) + temp_s3->unk8;
        gCurrentActorPointer->y_rotation -= func_global_asm_806CC10C(func_global_asm_80665DE0(gCurrentActorPointer->x_position, gCurrentActorPointer->z_position, sp30, sp34) + 0x800, gCurrentActorPointer->y_rotation) >> 5;
        gCurrentActorPointer->x_position += func_global_asm_80612794(gCurrentActorPointer->y_rotation) * sp40;
        gCurrentActorPointer->z_position += func_global_asm_80612790(gCurrentActorPointer->y_rotation) * sp40;
        temp_s2->unkC--;
        if (temp_s2->unkC <= 0) {
            temp_s2->unkC = (func_global_asm_806119A0() & 0x3F) + 0xF;
            temp_s2->unk4 += (func_global_asm_806119A0() & 0xF) + 3;
            temp_s2->unk8 = (func_global_asm_806119FC() * 40.0) + 10.0;
        }
        if (D_global_asm_807FBB85 == 1) {
            gCurrentActorPointer->shadow_opacity = 0xFF;
            gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
            playActorAnimation(gCurrentActorPointer, 0x332);
            gCurrentActorPointer->control_state = 1;
            playSound(0x16, 0x7FFF, 63.0f, 1.0f, 0, 0);
            if (temp_s3->unk28 != 0) {
                temp_s3->unk28--;
            }
            for (var_v0 = 0; var_v0 <= 0; var_v0++) {
                if (temp_s3->unk2A[var_v0] == 0) {
                    temp_s3->unk2A[var_v0] = 0x1E;
                    var_v0 = 1;
                }
            }
        }
    } else {
        gCurrentActorPointer->shadow_opacity -= 4;
        if (gCurrentActorPointer->shadow_opacity < 5) {
            gCurrentActorPointer->shadow_opacity = 0;
            deleteActor(gCurrentActorPointer);
        }
    }
    renderActor(gCurrentActorPointer, 0);
}

typedef struct {
    u8 unk0[0x23 - 0x0];
    u8 unk23;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27;
    s16 unk28;
} AAD_8002CC08;

Gfx *func_bonus_8002CC08(Gfx *dl, Actor *arg1) {
    AAD_8002CC08 *aaD;
    f32 sp80;
    f32 sp7C;
    f32 temp_f20;
    s16 temp_f18;
    s16 temp_f16;

    aaD = arg1->additional_actor_data;
    func_global_asm_80626F8C(arg1->x_position, arg1->y_position, arg1->z_position, &sp80, &sp7C, 0, 1.0f, cc_player_index);
    temp_f18 = (f32)(sp80 * 4.0);
    temp_f16 = (f32)(sp7C * 4.0);
    gDPPipeSync(dl++);
    gDPSetCombineMode(dl++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gSPDisplayList(dl++, &D_1000118);
    gSPMatrix(dl++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    if ((arg1->control_state == 0) || (arg1->control_state == 1)) {
        dl = displayImage(dl, (((object_timer >> 1) % 12) + 0x83), 0, 2, 0x20, 0x10, (temp_f18 - 0x34), (temp_f16 - 0x34), 3.2f, 3.2f, 0xE1, 0.0f);
        dl = displayImage(dl, (((object_timer >> 1) % 12) + 0x83), 0, 2, 0x20, 0x10, (temp_f18 + 0x34), (temp_f16 - 0x34), 3.2f, 3.2f, 0x13B, 0.0f);
        dl = displayImage(dl, (((object_timer >> 1) % 12) + 0x83), 0, 2, 0x20, 0x10, (temp_f18 + 0x34), (temp_f16 + 0x34), 3.2f, 3.2f, 0x2D, 0.0f);
        dl = displayImage(dl, (((object_timer >> 1) % 12) + 0x83), 0, 2, 0x20, 0x10, (temp_f18 - 0x34), (temp_f16 + 0x34), 3.2f, 3.2f, 0x87, 0.0f);
    }
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    switch (arg1->control_state) {
        case 7:
            break;
        case 0:
        case 1:
            dl = func_global_asm_806FE078(dl, aaD->unk23, 8, 30.0f, 36.0f, 0.0f, 1.5f);
            dl = func_global_asm_8068DC54(dl, 0x26, 0x32, &aaD->unk26, aaD->unk28, &aaD->unk24);
            break;
    }
    return dl;
}