#include "common.h"

extern s8 D_global_asm_80745844;
extern s8 D_global_asm_80745844;
extern s8 is_night;
extern s8 is_raining;
extern s8 menu_cutscene_index;
extern s16 menu_cutscene_timer;
extern s8 current_file_selection;
extern const char D_menu_80033BE0[];
extern const char D_menu_80033BE4[];
extern const char D_menu_80033BE8[];

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct800337FC;

typedef struct {
    f32 unk0;
    f32 unk4;
} Menu80033894;

typedef struct DKTheatreWarpStruct {
    s16 map;
    s16 cutscene;
} DKTheatreWarpStruct;

typedef struct MysteryMenuWarpStruct {
    s16 map;
    s16 kong;
} MysteryMenuWarpStruct;

typedef struct MysteryMenuMovesStruct {
    MysteryMenuWarpStruct warp;
    s8 special_moves;
    s8 slam;
    s8 instrument;
    s8 melons;
} MysteryMenuMovesStruct;

static s16 D_menu_80033670 = 0;
static s16 D_menu_80033674 = 250;
static f32 D_menu_80033678[] = {
    0.0f,
    -0.02f,
    0.04f,
    -0.04f,
    0.06f,
    0.06f,
    -0.06f,
    -0.06f,
};
static s8 barrel_visibility_timer = 0;
static f32 dk_screen_transition_height = 0.0f;
static s16 D_menu_800336A0 = 0;
static s16 D_menu_800336A4[64] = {
    -10,
    150,
    -1,
    9,
    90,
    -7,
    170,
    -6,
    150,
    -1,
    -10,
    150,
    -1,
    1,
    55,
    -13,
    450,
    -1,
    2,
    25,
    -13,
    390,
    -1,
    3,
    300,
    -1,
    4,
    280,
    -13,
    330,
    -1,
    5,
    210,
    -9,
    165,
    -13,
    450,
    -1,
    6,
    80,
    -13,
    95,
    -11,
    420,
    -1,
    -4,
    180,
    -12,
    604,
    -5,
    150,
    -1,
    -2,
    30,
    -8,
    300,
    -3,
    150,
    -1,
    -1,
    -1,
    -1,
    -1,
    0,
};
static s16 D_menu_80033724[] = {
    0x034B,
    0x034C,
    0x034D,
    0x034E,
    0x034F,
    0x0350,
    0x0351,
    0x0352,
};
static s8 opening_cutscene_transition = 0;
static s8 D_menu_80033738 = 0;
static f32 D_menu_8003373C[20] = {
    0,
    100,
    0,
    0,
    100,
    85,
    0,
    0,
    85,
    -85,
    0,
    0,
    -85,
    -100,
    0,
    0,
    -100,
    0,
    0,
    0,
};
static f32 D_menu_8003378C[20] = {
    -60,
    -10,
    0,
    0,
    -10,
    60,
    0,
    0,
    60,
    60,
    0,
    0,
    60,
    -10,
    0,
    0,
    -10,
    -60,
    0,
    0,
};
static rgba D_menu_800337DC[5] = {
    { 0xFF, 0x00, 0x00, 0xFF },
    { 0xFF, 0x00, 0x00, 0xFF },
    { 0x16, 0x99, 0xFF, 0xFF },
    { 0xB0, 0x45, 0xFF, 0xFF },
    { 0x41, 0xFF, 0x25, 0xFF },
};
static s8 menu_selection_available = 0;
static s8 inputs_enabled_timer = 0;
static s8 is_in_submenu = 0;
static Struct800337FC D_menu_800337FC = {
    0x0003FFFF,
    0x00C80000,
};
static s8 D_menu_80033804[5] = {
    TRUE, FALSE, FALSE, FALSE,
    FALSE
};
static s32 D_menu_8003380C = 0;
static s32 D_menu_80033810 = 0;
static u32 D_menu_80033814 = 0;
static u8 D_menu_80033818 = 0; // Current input index
static u16 D_menu_8003381C[7] = {
    U_JPAD, L_JPAD,
    U_JPAD, D_JPAD,
    R_JPAD, D_JPAD, 
    Z_TRIG
}; // Required input sequence
static s32 D_menu_8003382C[2] = {
    1, 0, 
};
static s32 D_menu_80033834[6] = {
    4, 2, 1, 0, 3, 5
};
static u8 D_menu_8003384C[4] = {
    2, 1, 4, 0
};
static s8 D_menu_80033850[8] = {
    0, 1, 3, 1,
    1, 2, 0, 0,
};
static s32 D_menu_80033858 = 0;
static s32 D_menu_8003385C[4] = {
    0, 0, 0, 0
};
static s16 D_menu_8003386C[6] = {
    0x0004,
    0x0001,
    0x0006,
    0x0009,
    0x000C,
    0x00DB,
};
static u8 D_menu_80033878 = 0;
static u8 D_menu_8003387C[24] = { // TODO: How many elements here?
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
};
static Menu80033894 D_menu_80033894[4] = {
    { 160, 70  }, 
    { 210, 120 }, 
    { 160, 170 }, 
    { 110, 120 }, 
};
static s32 D_menu_800338B4[3][6] = {
    { 0x06F, 0x133, 0x16C, 0x19E, 0x1DB, 0x1DC },
    { 0x42F, 0x430, 0x431, 0x432, 0x433, 0x434 },
    { 0x435, 0x436, 0x437, 0x438, 0x439, 0x43A },
};
static s8 D_menu_800338FC = 4;

static DKTheatreWarpStruct D_menu_80033900[14] = {
    { MAP_DK_RAP,                       0  },
    { MAP_DK_ISLES_DK_THEATRE,          0  },
    { MAP_HELM_LEVEL_INTROS_GAME_OVER,  15 },
    { MAP_HELM_LEVEL_INTROS_GAME_OVER,  16 },
    { MAP_HELM_LEVEL_INTROS_GAME_OVER,  17 },
    { MAP_HELM_LEVEL_INTROS_GAME_OVER,  18 },
    { MAP_HELM_LEVEL_INTROS_GAME_OVER,  19 },
    { MAP_HELM_LEVEL_INTROS_GAME_OVER,  20 },
    { MAP_HELM_LEVEL_INTROS_GAME_OVER,  21 },
    { MAP_HELM_LEVEL_INTROS_GAME_OVER,  22 },
    { MAP_HELM_LEVEL_INTROS_GAME_OVER,  24 },
    { MAP_DK_ISLES_DK_THEATRE,          9  },
    { MAP_HELM_LEVEL_INTROS_GAME_OVER,  23 },
    { MAP_DK_ISLES_DK_THEATRE,          11 },
};

static MysteryMenuMovesStruct D_menu_80033938[8] = {
    { { MAP_JAPES_ARMY_DILLO,        KONG_DK     }, 1, 3, 1, 1 },
    { { MAP_AZTEC_DOGADON,           KONG_DIDDY  }, 1, 3, 1, 2 },
    { { MAP_FACTORY_MAD_JACK,        KONG_TINY   }, 2, 3, 1, 2 },
    { { MAP_GALLEON_PUFFTOSS,        KONG_LANKY  }, 1, 3, 1, 2 },
    { { MAP_FUNGI_DOGADON,           KONG_CHUNKY }, 3, 3, 1, 2 },
    { { MAP_CAVES_ARMY_DILLO,        KONG_DK     }, 1, 3, 1, 3 },
    { { MAP_CASTLE_KING_KUT_OUT,     KONG_LANKY  }, 1, 3, 1, 3 },
    { { MAP_KROOL_FIGHT_DK_PHASE,    KONG_DK     }, 3, 3, 1, 3 },
};
static MysteryMenuWarpStruct D_menu_80033978[] = {
    { MAP_RAMBI_ARENA,      KONG_RAMBI       },
    { MAP_ENGUARDE_ARENA,   KONG_ENGUARDE    },
    { MAP_DK_ARCADE,        KONG_DK          },
    { MAP_JETPAC,           KONG_DK          },
};
static s8 D_menu_80033988[5] = {
    14, 4, 8, 1, 7
}; // Mys Menu Vertical Max
static s8 D_menu_80033990[5] = {
    2, 6, 10, 15, 20
};
static s16 D_menu_80033998[5] = {
    0, 0, 0, 0, 0
};
static s16 D_menu_800339A4 = -1;
static s8 D_menu_800339A8 = 0;
static char *D_menu_800339AC[] = {
    // TODO: Replace these with the strings?
    D_menu_80033BE0,
    D_menu_80033BE4,
    D_menu_80033BE8,
};
static MysteryMenuWarpStruct D_menu_800339B8[] = {
    { MAP_RAMBI_ARENA,      KONG_RAMBI       },
    { MAP_ENGUARDE_ARENA,   KONG_ENGUARDE    },
};
static s8 D_menu_800339C0 = 0;
static char D_menu_800339C4[] = "???";

// Rodata
// const char D_menu_80033B30[] = "%s";
// const char D_menu_80033B34[] = "%s";
// const char D_menu_80033B38[] = "%s %d";
// const char D_menu_80033B40[] = "%d%%"; // Not yet matched
// const char D_menu_80033B48[] = "%03d"; // Not yet matched
// const char D_menu_80033B50[] = "%03d:%02d"; // Not yet matched
// const char D_menu_80033B5C[] = "%s %d"; // Not yet matched
// const char D_menu_80033B64[] = "%s";
// const char D_menu_80033B68[] = "%s %d";
// const char D_menu_80033B70[] = "%s"; // Not yet matched
// const char D_menu_80033B74[] = "%s %d"; // Not yet matched
// const char D_menu_80033B7C[] = "%s %d"; // Not yet matched
// const char D_menu_80033B84[] = "%d %s"; // Not yet matched
// const char D_menu_80033B8C[] = "%d %s"; // Not yet matched
// const char D_menu_80033B94[] = "%d %s"; // Not yet matched
// const char D_menu_80033B9C[] = "%d %s"; // Not yet matched
// const char D_menu_80033BA4[] = "%d %s"; // Not yet matched
// const char D_menu_80033BAC[] = "%d %s"; // Not yet matched
// const char D_menu_80033BB4[] = "%d"; // Not yet matched
// const char D_menu_80033BB8[] = "P %d"; // Not yet matched
// const char D_menu_80033BC0[] = "%d"; // Not yet matched
// const char D_menu_80033BC4[] = "%d"; // Not yet matched
// const char D_menu_80033BC8[] = "%d"; // Not yet matched
// const char D_menu_80033BCC[] = "%s:%s"; // Not yet matched
// const char D_menu_80033BD4[] = "%s:%s"; // Not yet matched
// const char D_menu_80033BDC[] = "???"; // Not yet matched
// const char D_menu_80033BF0[] = "%s"; // Not yet matched
// const char D_menu_80033BF4[] = "%s %d."; // Not yet matched
// const char D_menu_80033BFC[] = "%d."; // Not yet matched
// const char D_menu_80033C00[] = "%c %c %c"; // Not yet matched
// const char D_menu_80033C0C[] = "%d"; // Not yet matched
// const f64 D_menu_80033C10 = 0.005;
// const f64 D_menu_80033C18 = 0.005;
// const f32 D_menu_80033C20 = 0.45f;
// const f64 D_menu_80033C28 = 0.01;
// const f64 D_menu_80033C30 = 0.83;
// const f64 D_menu_80033C38 = 0.17;
// const f64 D_menu_80033C40 = 0.8;
// const f64 D_menu_80033C48 = 0.2;
// const f64 D_menu_80033C50 = 0.6;
// const f64 D_menu_80033C58 = 0.4;
// const f32 text_transition_speed = 0.3f;
// const f32 text_label_scale = 0.7f;
// const f32 adventure_barrel_scale = 1.2f;
// const f32 options_barrel_scale = 1.2f;
// const f32 mystery_barrel_scale = 1.2f;
// const f32 battle_barrel_scale = 1.2f;
// const f32 sound_barrel_scale = 1.2f;
// const f32 adventure_icon_scale = 0.6f;
// const f32 options_icon_scale = 0.8f;
// const f32 mystery_icon_scale = 0.8f;
// const f32 battle_icon_scale = 0.6f;
// const f32 sound_icon_scale = 0.6f;
// const f32 D_menu_80033C90 = 0.3f;
// const f64 D_menu_80033C98 = 0.85;
// const f32 D_menu_80033CA0 = 0.1f;
// const f32 D_menu_80033CA4 = 0.3f;
// const f32 D_menu_80033CA8 = 0.6f;
// const f32 D_menu_80033CAC = 0.8f;
// const f32 D_menu_80033CB0 = 0.45f;
// const f32 D_menu_80033CB4 = 0.45f;
// const f32 D_menu_80033CB8 = 0.7f;
// const f64 D_menu_80033CC0 = -239.0;
// const f32 D_menu_80033CC8 = 1.8f;
// const f32 D_menu_80033CCC = 1.8f;
// const f32 D_menu_80033CD0 = 1.8f;
// const f32 D_menu_80033CD4 = 0.6f;
// const f32 D_menu_80033CD8 = -479.0f;
// const f32 D_menu_80033CDC = 0.8f;
// const f32 D_menu_80033CE0 = 0.8f;
// const f32 D_menu_80033CE4 = 0.8f;
// const f32 D_menu_80033CE8 = 1.8f;
// const f32 D_menu_80033CEC = 1.8f;
// const f32 D_menu_80033CF0 = 0.6f;
// const f32 D_menu_80033CF4 = 0.6f;
// const f32 D_menu_80033CF8 = 1.8f;
// const f32 D_menu_80033CFC = 1.8f;
// const f64 D_menu_80033D00 = 0.78;
// const f32 D_menu_80033D44 = 13.1f;
// const f64 D_menu_80033D48 = 1.333;
// const f32 D_menu_80033D50 = 0.13f;
// const f32 D_menu_80033D54 = 1.3f;
// const f32 D_menu_80033D58 = 0.2f;
// const f32 menu_rotation_speed_left = -0.1f;
// const f32 menu_rotation_speed_right = 0.1f;
// const f64 D_menu_80033D80 = 0.8;
// const f32 D_menu_80033E0C = 3.141f;
// const f32 D_menu_80033E10 = 0.3f;
// const f32 D_menu_80033E14 = -0.3f;
// const f64 D_menu_80033E68 = 360.0;
// const f64 D_menu_80033E70 = 0.9;
// const f32 D_menu_80033E78 = 1365.0f;
// const f32 D_menu_80033E7C = 1.1f;
// const f32 D_menu_80033E80 = 0.825f;
// const f32 D_menu_80033E84 = 6.2f;
// const f32 D_menu_80033EC0 = 0.1f;
// const f32 D_menu_80033EC4 = 13.1f;
// const f64 D_menu_80033EC8 = 0.1;
// const f32 D_menu_80033ED0 = 10020.0f;
// const f32 DK_barrel_scale = 0.14f;
// const f64 D_menu_80033ED8 = 0.2;
// const f64 D_menu_80033EE0 = 0.4;

extern f32 foreground_shading_intensity;
extern s8 D_menu_80033F38;
extern s8 D_menu_80033F50;
extern f32 day_night_transition;
extern f32 menu_rotation_speed;
extern f32 menu_icon_transition_scale;
extern f32 menu_selection_speed;

void func_menu_80030894(MenuAdditionalActorData*,void*,s32,s32,f32,u8,s32); // Param 1 is ActorAdditionalData

void func_menu_80027E10(void) {
    s32 phi_a0 = 1;
    switch (D_global_asm_80745844) {
        case 0:
            phi_a0 = 2;
            break;
        case 2:
            phi_a0 = 4;
            break;
    }
    func_global_asm_80737C20(phi_a0);
}

void func_menu_80027E60(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;
    s32 phi_v1 = FALSE;

    if (opening_cutscene_transition != 0) {
        opening_cutscene_transition++;
        if (opening_cutscene_transition >= 0xB) {
            phi_v1 = TRUE;
        }
    }
    if ((MaaD->unk0 == 0.0) && (phi_v1 || arg1 & 1)) {
        MaaD->unk12 = 1;
        MaaD->unk16 = -1;
        MaaD->unk0 = 1.0f;
        func_menu_80030340(arg0, 0, NULL, 0);
        func_global_asm_8061D4E4(D_global_asm_807F5D10);
        playSound(0x2C9, 0x7FFF, 63.0f, 1.25f, 0, 0);
        opening_cutscene_transition = 0;
    }
}

Gfx *func_menu_80027F34(Actor *arg0, Gfx *dl) {
    return dl;
}

void func_menu_80027F40(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;
    gPlayerPointer->x_position = 109.0f;
    gPlayerPointer->y_position = 6.0f;
    gPlayerPointer->z_position = 55.0f;
    MaaD->unk0 = 0.0f;
    opening_cutscene_transition = 0;
    global_properties_bitfield |= 0x10000;
}


void func_menu_8002FC1C(Actor*, MenuAdditionalActorData*, s32);
void func_menu_8002FD38(MenuAdditionalActorData*, s32, s32);
void func_menu_8002FE08(MenuAdditionalActorData*, s32);

void func_menu_80027FAC(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD; // sp5C
    Struct800337FC sp54; // sp54
    Actor *sp50;
    s8 sp4F; // sp4F
    f32 var_f16;
    s32 var_v0_2;
    s16 temp;
    s16 i;
    s16 initialMax;
    s16 max;

    MaaD = arg0->additional_actor_data;
    sp54 = D_menu_800337FC;
    sp4F = 0;
    if (inputs_enabled_timer > 0) {
        inputs_enabled_timer--;
    } else {
        inputs_enabled_timer = 0;
    }
    menu_selection_available = 0;
    if (MaaD->unk0 == 0.0f) {
        if (menu_icon_transition_scale == 0.0f) {
            if (inputs_enabled_timer == 0) {
                if (MaaD->unk4 == 0.0f) {
                    menu_selection_available = 1;
                    switch (MaaD->unk17) {
                        case 2:
                            if (!isFlagSet(GLOBALFLAG_MULTIPLAYER_MENU, FLAG_TYPE_GLOBAL)) {
                                menu_selection_available = -1;
                            }
                            break;
                        case 3:
                            if (!isFlagSet(GLOBALFLAG_MYSTERY_MENU, FLAG_TYPE_GLOBAL)) {
                                menu_selection_available = -1;
                            }
                            break;
                    }
                    func_menu_8002FD38(MaaD, 5, arg1);
                }
                func_menu_8002FE08(MaaD, 5);
            }
        }
    }
    current_file_selection = 0;
    if (menu_selection_speed != 0.0f) {
        menu_icon_transition_scale += menu_selection_speed;
        if (menu_icon_transition_scale > 1) {
            menu_icon_transition_scale = 1;
            MaaD->unk16 = 0;
            switch (MaaD->unk17) {
                default:
                    MaaD->unk13 = 2;
                    break;
                case 1:
                    MaaD->unk13 = 8;
                    break;
                case 2:
                    MaaD->unk13 = 6;
                    break;
                case 3:
                    MaaD->unk13 = 0xA;
                    break;
                case 4:
                    MaaD->unk13 = 9;
                    break;
            }
            if (func_global_asm_8061CB50()) {
                func_global_asm_8061D4E4(D_global_asm_807F5D10);
            }
            func_global_asm_80726E60(0x40, 0x3C);
            if (is_raining) {
                sp4F = -1;
            }
            is_night = 0;
        }
    }
    func_menu_8002FC1C(arg0, MaaD, 0);
    menu_cutscene_timer--;
    if (menu_cutscene_timer <= 0) {
        switch (D_menu_800336A4[menu_cutscene_index]) {
            case -2:
                menu_cutscene_timer = D_menu_800336A4[menu_cutscene_index + 1];
                menu_cutscene_index += 2;
                sp4F = 1;
                break;
            case -3:
                menu_cutscene_timer = D_menu_800336A4[menu_cutscene_index + 1];
                menu_cutscene_index += 2;
                sp4F = -1;
                break;
            case -4:
                menu_cutscene_timer = D_menu_800336A4[menu_cutscene_index + 1];
                menu_cutscene_index += 2;
                is_night = 1;
                break;
            case -5:
                menu_cutscene_timer = D_menu_800336A4[menu_cutscene_index + 1];
                menu_cutscene_index += 2;
                is_night = 0;
                break;
            default:
                if (D_menu_800336A4[menu_cutscene_index] < -5) {
                    temp = -6 - D_menu_800336A4[menu_cutscene_index];
                    if (inputs_enabled_timer == 0) {
                        playActorAnimation(gPlayerPointer, D_menu_80033724[temp]);
                    }
                    menu_cutscene_timer = D_menu_800336A4[menu_cutscene_index + 1];
                    menu_cutscene_index += 2;
                } else if (D_menu_800336A4[menu_cutscene_index] >= 0) {
                    playCutscene(NULL, D_menu_800336A4[menu_cutscene_index], 1);
                    menu_cutscene_timer = D_menu_800336A4[menu_cutscene_index + 1];
                    menu_cutscene_index += 2;
                } else {
                    i = 0;
                    max = func_global_asm_806119FC() * 10.0f;
                    menu_cutscene_timer = (func_global_asm_806119A0() & 0x7F) + 300;
                    menu_cutscene_index = 0;
                    if (max >= 0xB) {
                        max = 0;
                    }
                    initialMax = max;
                    while (D_menu_800336A0 & (1 << max)) {
                        max++;
                        if (max == 0xB) {
                            max = 0;
                        }
                        if (max == initialMax) {
                            D_menu_800336A0 = 0;
                        }
                    }
                    D_menu_800336A0 |= (1 << max);
                    while (i != max) {
                        while (D_menu_800336A4[menu_cutscene_index] != -1) {
                            menu_cutscene_index++;
                        }
                        menu_cutscene_index++;
                        i++;
                    }
                }
                break;
        }
    }
    if (sp4F) {
        func_global_asm_8072E7DC(0xC, &sp50);
        if (sp4F < 0) {
            is_raining = 0;
            var_v0_2 = 2;
        } else {
            is_raining = 1;
            var_v0_2 = 1;
        }
        func_global_asm_8067AB20(D_global_asm_807F5D10, sp50, 0x01000000, var_v0_2, &sp54, 0);
    }
    if (is_night) {
        var_f16 = 0.0f;
        day_night_transition = day_night_transition + 0.005;
        if (day_night_transition > 1.0) {
            day_night_transition = 1.0f;
        }
    } else {
        var_f16 = 1.0f;
        if (day_night_transition > 0.0) {
            day_night_transition -= 0.005;
        } else if (is_raining) {
            var_f16 = 0.45f;
        }
    }
    foreground_shading_intensity += ((var_f16 - foreground_shading_intensity) * 0.01);
    func_global_asm_80659670((foreground_shading_intensity * 0.83) + 0.17, (foreground_shading_intensity * 0.8) + 0.2, (foreground_shading_intensity * 0.6) + 0.4, -1);
    func_global_asm_80708574(day_night_transition);
}

extern char **label_string_pointer_array;

s32 func_menu_800317E8(MenuAdditionalActorData *arg0, f32 arg1, f32 arg2, f32 *arg3, f32 *arg4, s32 arg5, s8 arg6, f32 arg7);

Gfx *func_menu_800286C8(Actor *arg0, Gfx *dl) {
    s32 pad2;
    s32 spD0;
    s32 pad;
    void *aaD = arg0->additional_actor_data;
    f32 spC4;
    f32 spC0;
    s32 pad3;
    f32 sp7C[4][4];
    f32 sp3C[4][4];
    Mtx *sp38;

    global_properties_bitfield |= 0x10;
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    spD0 = func_menu_800317E8(aaD, 160.0f, 20.0f, &spC4, &spC0, 5, 1, 0.3f);
    sp38 = malloc(sizeof(Mtx));
    func_global_asm_8061134C(sp38);
    guScaleF(sp7C, 0.7f, 0.7f, 1.0f);
    guTranslateF(sp3C, spC4 * 4.0, spC0 * 4.0, 0);
    guMtxCatF(sp7C, sp3C, sp7C);
    guMtxF2L(sp7C, sp38);
    gSPMatrix(dl++, sp38, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    return printStyledText(dl, 1, 0, 0, label_string_pointer_array[spD0], 0x80);
}

extern s8 D_8076A0D0[];

void func_menu_80028834(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD;

    MaaD = arg0->MaaD;
    is_in_submenu = 0;
    inputs_enabled_timer = 0;
    gPlayerPointer->control_state = 0x85;
    gPlayerPointer->control_state_progress = 0;
    D_global_asm_80745844 = func_global_asm_8060C6B8(0x1E, 0, 0, 0);
    func_menu_80027E10();
    MaaD->unk17 = D_8076A0D0[1];
    func_menu_80030894(MaaD, &D_global_asm_80720C34, 160, 210, 0.75f, 2, 0);
    func_menu_80030894(MaaD, (s32)&D_global_asm_80721444, 0,   0,   1.2f, 2, 0x12);
    func_menu_80030894(MaaD, (s32)&D_global_asm_80721444, 1,   0,   1.2f, 2, 0x12);
    func_menu_80030894(MaaD, (s32)&D_global_asm_80721444, 2,   0,   1.2f, 2, 0x12);
    func_menu_80030894(MaaD, (s32)&D_global_asm_80721444, 3,   0,   1.2f, 2, 0x12);
    func_menu_80030894(MaaD, (s32)&D_global_asm_80721444, 4,   0,   1.2f, 2, 0x12);
    func_menu_80030894(MaaD, &D_global_asm_8072052C, 0,   0,   0.6f, 2, 6);
    func_menu_80030894(MaaD, &D_global_asm_807211D0, 1,   0,   0.8f, 2, 6);
    // Is the mystery menu not unlocked?
    if (!isFlagSet(GLOBALFLAG_MYSTERY_MENU, FLAG_TYPE_GLOBAL)) {
        D_menu_80033F38 = 0;
    }
    func_menu_80030894(MaaD, &D_global_asm_80721094, 2, 0, 0.8f, 2, 7);
    // Is the multiplayer menu not unlocked?
    if (!isFlagSet(GLOBALFLAG_MULTIPLAYER_MENU, FLAG_TYPE_GLOBAL)) {
        D_menu_80033F38 = 0;
    }
    func_menu_80030894(MaaD, &D_global_asm_807210EC, 3, 0, 0.6f, 2, 6);
    func_menu_80030894(MaaD, &D_global_asm_80721170, 4, 0, 0.6f, 2, 6);
    func_menu_80030894(MaaD, &D_global_asm_80720CF0, 0x122, 0xD2, 0.75f, 2, 0);
    gPlayerPointer->x_position = 700.0f;
    gPlayerPointer->y_position = 100.0f;
    gPlayerPointer->z_position = 70.0f;
    menu_cutscene_index = 0;
    while (D_menu_800336A4[menu_cutscene_index] != -1) {
        menu_cutscene_index++;
    }
    menu_cutscene_timer = 0x1E;
    is_raining = 0;
    is_night = 0;
    day_night_transition = 0.0f;
    foreground_shading_intensity = 1.0f;
    global_properties_bitfield &= 0xFFFEFFFF;
}

void func_menu_80028C18(void) {

}

extern s8 D_menu_80033F48;

void func_menu_80028C20(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD;
    s32 three = 3;

    MaaD = arg0->MaaD;
    if (MaaD->unk0 == 0.0f) {
        if (MaaD->unk4 == 0.0f) {
            if (arg1 & 1) {
                MaaD->unk16 = 0;
                playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
                if (MaaD->unk17 == 2) {
                    MaaD->unk13 = 4;
                } else {
                    D_menu_80033F48 = MaaD->unk17;
                    if (D_menu_80033F48 == three) {
                        D_menu_80033F48 = 2;
                    }
                    MaaD->unk13 = three;
                }
            } else if (arg1 & 2) {
                playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
                MaaD->unk16 = 0;
                MaaD->unk13 = 1;
            } else {
                func_menu_8002FD38(MaaD, 4, arg1);
            }
        }
        func_menu_8002FE08(MaaD, 4);
    }
    func_menu_8002FC1C(arg0, MaaD, 1);
}

Gfx *func_menu_80028D3C(Actor *arg0, Gfx *dl) {
    s32 pad;
    s32 sp100;
    f32 spFC;
    f32 spF8;
    f32 temp3[4][4];
    f32 temp2[4][4];
    f32 temp[4][4];
    void *aaD = arg0->additional_actor_data;
    s32 pad2;
    char sp2C[4]; // TODO: How big?

    global_properties_bitfield &= ~0x10;
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    sp100 = func_menu_800317E8(aaD, 160.0f, 15.0f, &spFC, &spF8, 4, 1, 0.3f);
    if (sp100 == 2) {
        _sprintf(sp2C, "%s", label_string_pointer_array[5]);
    } else {
        if (sp100 == 3) {
            sp100 = 2;
        }
        if (func_menu_800322D0(sp100) != 0) {
            _sprintf(sp2C, "%s", label_string_pointer_array[6]);
        } else {
            _sprintf(sp2C, "%s %d", label_string_pointer_array[7], sp100 + 1);
        }
    }
    return printText(dl, spFC * 4.0f, spF8 * 4.0f, 0.6f, sp2C);
}

void func_menu_80028EA8(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData* MaaD;

    MaaD = arg0->MaaD;
    MaaD->unk17 = current_file_selection;
    func_menu_80030894(MaaD, &D_global_asm_80720C34, 0xA0, 0x78, 0.75f, 2, 4);
    if (func_menu_800322D0(0)) {
        D_menu_80033F38 = 0;
    }
    func_menu_80030894(MaaD, (s32)&D_global_asm_8072052C, 0, 0, 1.0f, 2, 2);
    if (func_menu_800322D0(1)) {
        D_menu_80033F38 = 0;
    }
    func_menu_80030894(MaaD, (s32)&D_global_asm_8072052C, 1, 0, 1.0f, 2, 2);
    if (func_menu_800322D0(2)) {
        D_menu_80033F38 = 0;
    }
    func_menu_80030894(MaaD, (s32)&D_global_asm_8072052C, 3, 0, 1.0f, 2, 2);
    func_menu_80030894(MaaD, &D_global_asm_807204BC, 2, 0, 1.0f, 2, 2);
    func_menu_80030894(MaaD, &D_global_asm_80720CF0, 0x122, 0xD2, 0.75f, 2, 0);
    func_menu_80030894(MaaD, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2, 0);
}

extern s8 gCrashDebuggerEnabled; // Enable stack trace upon crash

// Button code on controller to enable stack trace upon crash
// Accessible from the sound menu
void func_menu_8002907C(void) {
    if (D_menu_8003381C[D_menu_80033818] == newly_pressed_input[0]) {
        D_menu_80033818++;
        if (D_menu_80033818 > 6U) {
            gCrashDebuggerEnabled = TRUE;
            playSound(0x23C, 0x7FFF, 63.0f, 1.0f, 0, 0);
            D_menu_80033818 = 0;
        }
    } else {
        if (newly_pressed_input[0] != 0) {
            D_menu_80033818 = 0;
        }
    }
}

void func_menu_8002FC1C(Actor *, MenuAdditionalActorData *, s32);
void func_global_asm_8060AA58(u8);

void func_menu_80029114(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;

    if ((MaaD->unk0 == 0.0f) && (MaaD->unk4 == 0.0f)) {
        if (arg1 & 1) {
            func_global_asm_8060AA58(1);
            func_global_asm_807144B8(D_menu_80033F48);
        } else if ((arg1 & 2) != 0) {
            playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
            MaaD->unk16 = 0;
            MaaD->unk13 = 2;
        }
    }
    func_menu_8002FC1C(arg0, MaaD, 1);
}

// Displaylist stuff
// https://decomp.me/scratch/KMnAm
#if 1 // NMDRAFT func_menu_800291CC
#pragma GLOBAL_ASM("asm/nonmatchings/menu/code_3E10/func_menu_800291CC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_menu_800291CC(void *arg0, Gfx *arg1) {
    f32 spD0;
    f32 spCC;
    s8 spA4;
    Gfx *temp_s2_174;
    Gfx *temp_s2_195;
    Gfx *temp_s2_223;
    Gfx *temp_v0_278;
    Gfx *temp_v0_318;
    Gfx *temp_v0_352;
    Gfx *var_s2_72;
    Gfx *var_v0_104;
    MenuAdditionalActorData *temp_s4_73;
    f32 temp_f12_266;
    f32 temp_f14_262;
    f32 temp_f20_264;
    f32 temp_f20_292;
    f32 temp_f22_254;
    f32 temp_f24_301;
    f32 temp_f2_245;
    f32 var_f20_47;
    s16 temp_s0_159;
    s16 temp_s0_170;
    s16 temp_s0_190;
    s32 var_s0_75;
    s8 *var_s1_74;

    var_f20_47 = 66.0f;
    var_s2_72 = arg1;
    temp_s4_73 = M2C_FIELD(arg0, MenuAdditionalActorData **, 0x174);
    var_s1_74 = D_menu_80033804;
    var_s0_75 = 0;
    do {
        func_menu_800317E8(temp_s4_73, var_f20_47, 85.0f, &spD0, &spCC, 4, 0, 1.5f);
        if (*var_s1_74 != 0) {
            var_v0_104 = func_menu_8002FB88(var_s2_72, var_s0_75, spD0, spCC, (f32) ((f64) 3.0f * 0.85));
        } else {
            var_v0_104 = func_menu_8002FB88(var_s2_72, var_s0_75 | 0x80, spD0, spCC, 3.0f);
        }
        var_s2_72 = var_v0_104;
        var_s0_75 += 1;
        var_s1_74 += 1;
        var_f20_47 += 55.0f;
    } while (var_s0_75 != 5);
    var_s2_72->words.w1 = -1U;
    var_s2_72->words.w0 = 0xFA000000;
    func_menu_800317E8(temp_s4_73, 160.0f, 180.0f, &spD0, &spCC, 5, 1, 2.0f);
    D_menu_80033F4C = spCC * 4.0f;
    temp_s0_159 = (s32) D_menu_80033F4C - 0x140;
    _sprintf(&spA4, "%d%%", D_menu_80033F51);
    temp_s0_170 = temp_s0_159 + 0x8C;
    temp_s2_174 = printStyledText(var_s2_72 + 8, 1, 0x280, temp_s0_159, (u8 *) &spA4, 0x81U);
    _sprintf(&spA4, "%03d", D_menu_8003380C);
    temp_s0_190 = temp_s0_170 + 0x8C;
    temp_s2_195 = printStyledText(temp_s2_174, 1, 0x280, temp_s0_170, (u8 *) &spA4, 0x81U);
    _sprintf(&spA4, "%03d:%02d", D_menu_80033810, D_menu_80033814);
    temp_s2_223 = printStyledText(temp_s2_195, 1, 0x280, temp_s0_190, (u8 *) &spA4, 0x81U);
    temp_f2_245 = (func_global_asm_80612794((s16) ((object_timer * 0x78) & 0xFFF)) * 0.1f) + 0.5f;
    temp_f22_254 = (f32) (s16) (s32) ((f32) temp_s0_190 + 40.0f);
    temp_f14_262 = 85.0f * 4.0f;
    temp_f20_264 = 0.5f * 4.0f;
    temp_f12_266 = ((temp_f22_254 * 0.25f) + (32.0f * temp_f2_245)) * 4.0f;
    spD0 = temp_f14_262;
    spCC = temp_f12_266;
    temp_v0_278 = displayImage(temp_s2_223, 0xA1U, 3, 0, 0x40, 0x40, (s16) (s32) temp_f14_262, (s16) (s32) temp_f12_266, temp_f20_264, -(temp_f2_245 * 4.0f), 0, 0.0f);
    temp_v0_278->words.w0 = 0xE7000000;
    temp_v0_278->words.w1 = 0;
    spCC = temp_f22_254;
    temp_f20_292 = temp_f20_264 * 0.75f;
    temp_f24_301 = -temp_f20_292;
    spD0 = 340.0f;
    temp_v0_318 = displayImage(temp_v0_278 + 8, 0xA0U, 3, 0, 0x20, 0x20, (s16) (s32) 340.0f, (s16) (s32) spCC, temp_f20_292, temp_f24_301 * 0.5f, (s32) ((u32) object_timer % 360U), 0.0f);
    temp_v0_318->words.w0 = 0xE7000000;
    temp_v0_318->words.w1 = 0;
    temp_v0_352 = displayImage(temp_v0_318 + 8, 0xA0U, 3, 0, 0x20, 0x20, (s16) (s32) spD0, (s16) (s32) spCC, temp_f20_292, temp_f24_301, (s32) ((u32) (object_timer * 0xC) % 360U), 0.0f);
    temp_v0_352->words.w0 = 0xE7000000;
    temp_v0_352->words.w1 = 0;
    M2C_FIELD(temp_v0_352, s32 *, 0xC) = -1;
    M2C_FIELD(temp_v0_352, s32 *, 8) = 0xFA000000;
    func_menu_800317E8(temp_s4_73, 160.0f, 15.0f, &spD0, &spCC, 5, 1, 0.3f);
    _sprintf(&spA4, "%s %d", M2C_FIELD(label_string_pointer_array, s32 *, 0x1C), D_menu_80033F48 + 1);
    printText(temp_v0_352 + 0x10, (s16) (s32) (spD0 * 4.0f), (s16) (s32) (spCC * 4.0f), 0.6f, &spA4);
}
#endif

extern f32 D_menu_80033F4C;
extern s8 D_menu_80033F51;
extern Gfx *func_menu_8002FB88(Gfx *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4);

/*
Gfx *func_menu_800291CC(Actor *arg0, Gfx *dl) {
    s32 pad[4];
    MenuAdditionalActorData *MaaD;
    f32 temp_f22_2;
    f32 var_f20;
    f32 spD0;
    f32 spCC;
    f32 temp_f20;
    s16 temp_f22;
    f32 temp_f24;
    f32 temp_f28;
    f32 temp_f2;
    s16 temp_s0;
    s32 i;
    s32 pad3;
    s16 temp_s0_2;
    s8 pad2;
    s8 spA4;

    var_f20 = 66.0f;
    temp_f22_2 = 3.0f;
    MaaD = arg0->MaaD;
    for (i = 0; i < 5; i++) {
        func_menu_800317E8(MaaD, var_f20, 85.0f, &spD0, &spCC, 4, 0, 1.5f);
        if (D_menu_80033804[i]) {
            dl = func_menu_8002FB88(dl, i, spD0, spCC, temp_f22_2 * 0.85);
        } else {
            dl = func_menu_8002FB88(dl, i | 0x80, spD0, spCC, temp_f22_2);
        }
        var_f20 += 55.0f;
    }
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    func_menu_800317E8(MaaD, 160.0f, 180.0f, &spD0, &spCC, 5, 1, 2.0f);
    D_menu_80033F4C = spCC * 4.0f;
    temp_s0 = (s32) D_menu_80033F4C - 0x140;
    _sprintf(&spA4, "%d%%", D_menu_80033F51);
    dl = printStyledText(dl, 1, 0x280, temp_s0, &spA4, 0x81U);
    temp_s0 += 0x8C;
    _sprintf(&spA4, "%03d", D_menu_8003380C);
    dl = printStyledText(dl, 1, 0x280, temp_s0, &spA4, 0x81U);
    temp_s0 += 0x8C;
    _sprintf(&spA4, "%03d:%02d", D_menu_80033810, D_menu_80033814);
    dl = printStyledText(dl, 1, 0x280, temp_s0, &spA4, 0x81U);
    temp_f2 = func_global_asm_80612794((object_timer * 0x78) & 0xFFF);
    temp_f2 = (temp_f2 * 0.1f) + 0.5f;
    temp_f22 = temp_s0 + 40.0f;
    spD0 = 85.0f * 4.0f;
    temp_f20 = 0.5f * 4.0f;
    spCC = ((temp_f22 * 0.25f) + (32.0f * temp_f2)) * 4.0f;
    dl = displayImage(dl, 0xA1U, 3, 0, 0x40, 0x40, spD0, spCC, temp_f20, -(temp_f2 * 4.0f), 0, 0.0f);
    gDPPipeSync(dl++);
    spCC = temp_f22;
    temp_f20 = temp_f20 * 0.75f;
    temp_f24 = -temp_f20;
    spD0 = 340.0f;
    dl = displayImage(dl, 0xA0U, 3, 0, 0x20, 0x20, 340.0f, spCC, temp_f20, temp_f24 * 0.5f, object_timer % 360U, 0.0f);
    gDPPipeSync(dl++);
    dl = displayImage(dl, 0xA0U, 3, 0, 0x20, 0x20, spD0, spCC, temp_f20, temp_f24, (object_timer * 0xC) % 360U, 0.0f);
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    func_menu_800317E8(MaaD, 160.0f, 15.0f, &spD0, &spCC, 5, 1, 0.3f);
    _sprintf(&spA4, "%s %d", label_string_pointer_array[7], D_menu_80033F48 + 1);
    return printText(dl, spD0 * 4.0f, spCC * 4.0f, 0.6f, &spA4);
}
*/

#define INSTRUCTION_OBSFUSCATE 0x1EFF0

s32 func_menu_800297A8(s32 arg0) {
    return arg0 + INSTRUCTION_OBSFUSCATE;
}

extern void *D_global_asm_80750518[];
extern s16 D_global_asm_807505B0[];
extern u32 D_global_asm_80750AB0;

extern u32 D_global_asm_80750AB0;
extern s8 D_menu_80033804[];
extern s32 D_menu_8003380C;
extern s32 D_menu_80033810;
extern f32 D_menu_80033F4C;
extern s8 D_menu_80033F51;
extern void func_global_asm_80671880(void);

#define INSTRUCTION_OBSFUSCATE 0x1EFF0

void func_menu_800297B8(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD;
    CharacterProgress *var_s4;
    SpriteData *var_a1;
    s32 k;
    s32 j;
    s32 i;
    s32 sp64;
    s32 temp2;
    u8 temp;

    MaaD = arg0->MaaD;
    var_s4 = &D_global_asm_807FC950[0].character_progress[0];
    func_menu_80030894(MaaD, &D_global_asm_80720CF0, 0x122, 0xD2, 0.75f, 2U, 0);
    func_menu_80030894(MaaD, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2U, 0);
    func_menu_80030894(MaaD, &D_global_asm_8072052C, 0x76, 0x91, 0.6f, 2U, 9);
    D_menu_80033F4C = 1600.0f;
    func_global_asm_8060DC3C(D_menu_80033F48, 0);
    D_menu_80033804[0] = 1;
    for (i = 1; i < 5; i++) {
        temp = isFlagSet(D_global_asm_807505B0[i - 1], 0U);
        D_menu_80033804[i] = temp;
    }
    for (i = 0; i < 5; i++) {
        var_a1 = D_menu_80033804[i] ? D_global_asm_80750518[i] : &D_global_asm_807211D0;
        func_menu_80030894(MaaD, var_a1, i, i, 0.8f, 2U, 0xF);
    }
    osPiReadIo(func_menu_800297A8(0xB0000454 - INSTRUCTION_OBSFUSCATE), &sp64);
    temp2 = func_menu_800297A8(0x0109082B - INSTRUCTION_OBSFUSCATE);
    if (sp64 != temp2) {
        // stub func
        *(s32*)func_global_asm_80671880 = 0x03E00008;
    }
    D_menu_8003380C = 0;
    for (j = 0; j < 5; j++) {
        for (k = 0; k < 8; k++) {
            D_menu_8003380C += var_s4->golden_bananas[k];
        }
        var_s4++;
    }
    D_menu_80033814 = D_global_asm_80750AB0 / 60;
    D_menu_80033810 = (s32) D_menu_80033814 / 60;
    D_menu_80033814 -= (D_menu_80033810 * 60);
    D_menu_80033F51 = func_menu_80032304();
}


void func_menu_80029AAC(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;
    if (MaaD->unk0 == 0.0f) {
        if (MaaD->unk4 == 0.0f) {
            if ((arg1 & 1) != 0) {
                if (func_menu_800322D0(MaaD->unk17) == 0) {
                    MaaD->unk16 = 0;
                    MaaD->unk13 = 5;
                    D_menu_80033F48 = MaaD->unk17;
                } else {
                    playSound(0x98, 0x7FFF, 63.0f, 1.0f, 0, 0);
                }
            } else if ((arg1 & 2) != 0) {
                playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
                MaaD->unk16 = 0;
                MaaD->unk13 = 2;
            } else {
                func_menu_8002FD38(MaaD, 3, arg1);
            }
        }
        func_menu_8002FE08(MaaD, 3);
    }
    func_menu_8002FC1C(arg0, MaaD, 1);
}

Gfx *func_menu_80029BB4(Actor *arg0, Gfx *dl) {
    s32 pad124;
    s32 fileIndex;
    s32 pad11C;
    s32 pad118;
    s32 pad114;
    f32 sp110;
    f32 sp10C;
    s16 sp100;
    s32 padFC;
    s32 padF8;
    s16 spFE;
    f32 temp3[4][4];
    f32 temp2[4][4];
    f32 temp[4][4];
    void *aaD = arg0->additional_actor_data;
    char sp34[4];

    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    fileIndex = func_menu_800317E8(aaD, 160.0f, 25.0f, &sp110, &sp10C, 3, 1, 0.45f);
    spFE = sp110 * 4.0f;
    sp100 = sp10C * 4.0f;
    if (func_menu_800322D0(fileIndex)) {
        _sprintf(sp34, "%s", label_string_pointer_array[6]);
    } else {
        _sprintf(sp34, "%s %d", label_string_pointer_array[7], fileIndex + 1);
    }
    dl = printText(dl, spFE, sp100, 0.6f, sp34);
    sp100 -= 0x3C;
    return printText(dl, sp110 * 4.0f, sp100, 0.6f, label_string_pointer_array[8]);
}

void func_menu_80029D30(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;
    s32 temp;

    MaaD->unk17 = 0;
    func_menu_80030894(MaaD, &D_global_asm_80720CF0, 0x122, 0xD2, 0.75f, 2, 0);
    func_menu_80030894(MaaD, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2, 0);
    if (func_menu_800322D0(0)) {
        D_menu_80033F38 = 0;
    }
    func_menu_80030894(MaaD, (s32)&D_global_asm_8072052C, 0, 0, 1.0f, 2, 3);
    if (func_menu_800322D0(1)) {
        D_menu_80033F38 = 0;
    }
    func_menu_80030894(MaaD, (s32)&D_global_asm_8072052C, 1, 0, 1.0f, 2, 3);
    if (func_menu_800322D0(2)) {
        D_menu_80033F38 = 0;
    }
    func_menu_80030894(MaaD, (s32)&D_global_asm_8072052C, 2, 0, 1.0f, 2, 3);
    func_menu_80030894(MaaD, &D_global_asm_807204BC, 0xA0, 0x78, 1.0f, 2, 4);
    func_menu_80030894(MaaD, &D_global_asm_80720C34, 0xA0, 0xD2, 0.75f, 2, 0);
}

extern s8 D_menu_80033FAC;

void func_menu_80029EF8(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;
    if ((MaaD->unk0 == 0.0f) && (MaaD->unk4 == 0.0f)) {
        if (arg1 & 1) {
            if ((arg1 & 8) && (D_menu_80033FAC != 0)) {
                func_global_asm_8071495C();
                drawSpriteAtPosition(&D_global_asm_8071FBC8, 10.3f, 240.0f, 120.0f, -10.0f);
                func_global_asm_8071495C();
                drawSpriteAtPosition(&D_global_asm_8071FE08, 10.3f, 240.0f, 120.0f, -10.0f);
                playSound(0xF6, 0x7FFF, 63.0f, 1.0f, 0, 0);
                func_global_asm_8060C830(D_menu_80033F48, 1);
                MaaD->unk16 = 0;
                MaaD->unk13 = 2;
            } else if ((arg1 & 4) && (D_menu_80033FAC != 0)) {
                playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
                MaaD->unk16 = 0;
                MaaD->unk13 = 2;
            }
        } else if (arg1 & 2) {
            playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
            MaaD->unk16 = 0;
            MaaD->unk13 = 2;
        }
    }
    func_menu_8002FC1C(arg0, MaaD, 1);
}

// Displaylist stuff, close, doable
// https://decomp.me/scratch/6uUtt
#if 1 // NMDRAFT func_menu_8002A088
#pragma GLOBAL_ASM("asm/nonmatchings/menu/code_3E10/func_menu_8002A088.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_menu_8002A088(void *arg0, void *arg1) {
    MenuAdditionalActorData *sp12C;
    f32 sp118;
    f32 sp114;
    s16 sp106;
    s8 sp3C;
    Gfx *temp_s0_119;
    Gfx *temp_s0_153;
    MenuAdditionalActorData *temp_a0_29;
    s32 temp_f4_57;

    temp_a0_29 = M2C_FIELD(arg0, MenuAdditionalActorData **, 0x174);
    M2C_FIELD(arg1, s32 *, 4) = -1;
    M2C_FIELD(arg1, s32 *, 0) = 0xFA000000;
    sp12C = temp_a0_29;
    func_menu_800317E8(temp_a0_29, 160.0f, 25.0f, &sp118, &sp114, 5, 0, 0.45f);
    temp_f4_57 = (s32) (sp114 * 4.0f);
    sp106 = (s16) (s32) (sp118 * 4.0f);
    if (func_menu_800322D0((s32) D_menu_80033F48) != 0) {
        _sprintf(&sp3C, "%s", M2C_FIELD(label_string_pointer_array, s32 *, 0x18));
    } else {
        _sprintf(&sp3C, "%s %d", M2C_FIELD(label_string_pointer_array, s32 *, 0x1C), D_menu_80033F48 + 1);
    }
    temp_s0_119 = printText(printText(arg1 + 8, sp106, (s16) temp_f4_57, 0.6f, &sp3C), (s16) (s32) (sp118 * 4.0f), (s16) ((s16) temp_f4_57 - 0x3C), 0.6f, M2C_FIELD(label_string_pointer_array, s8 **, 0x20));
    func_menu_800317E8(sp12C, 160.0f, 80.0f, &sp118, &sp114, 5, 0, 2.0f);
    temp_s0_153 = printText(temp_s0_119, (s16) (s32) (sp118 * 4.0f), (s16) (s32) (sp114 * 4.0f), 0.6f, M2C_FIELD(label_string_pointer_array, s8 **, 0x24));
    func_menu_800317E8(sp12C, 80.0f, 120.0f, &sp118, &sp114, 5, 0, 2.0f);
    printText(printText(temp_s0_153, (s16) (s32) (sp118 * 4.0f), (s16) (s32) (sp114 * 4.0f), 0.6f, M2C_FIELD(label_string_pointer_array, s8 **, 0x28)), (s16) (0x500 - (s32) (sp118 * 4.0f)), (s16) (s32) (sp114 * 4.0f), 0.6f, M2C_FIELD(label_string_pointer_array, s8 **, 0x2C));
}
#endif

/*
Gfx *func_menu_8002A088(Actor *arg0, Gfx *dl) {
    MenuAdditionalActorData *aaD;
    s32 pad[3];
    u32 temp_f4;
    f32 sp118;
    f32 sp114;
    u8 unk108[0x114 - 0x108];
    s16 sp106;
    s8 sp3C[0x106 - 0x3C];

    aaD = arg0->additional_actor_data;
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    func_menu_800317E8(aaD, 160.0f, 25.0f, &sp118, &sp114, 5, 0, 0.45f);
    sp106 = sp118 * 4.0f;
    temp_f4 = (s16)(sp114 * 4.0f);
    if (func_menu_800322D0(D_menu_80033F48)) {
        _sprintf(&sp3C, "%s", label_string_pointer_array[6]);
    } else {
        _sprintf(&sp3C, "%s %d", label_string_pointer_array[7], D_menu_80033F48 + 1);
    }
    dl = printText(dl, sp106, temp_f4, 0.6f, &sp3C);
    dl = printText(dl, sp118 * 4.0f, temp_f4 - 60, 0.6f, label_string_pointer_array[8]);
    func_menu_800317E8(aaD, 160.0f, 80.0f, &sp118, &sp114, 5, 0, 2.0f);
    dl = printText(dl, sp118 * 4.0f, sp114 * 4.0f, 0.6f, label_string_pointer_array[9]);
    func_menu_800317E8(aaD, 80.0f, 120.0f, &sp118, &sp114, 5, 0, 2.0f);
    dl = printText(dl, sp118 * 4.0f, sp114 * 4.0f, 0.6f, label_string_pointer_array[10]);
    return printText(dl, 1280 - (s32)(sp118 * 4.0f), sp114 * 4.0f, 0.6f, label_string_pointer_array[11]);
}
*/

void func_menu_8002A36C(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;

    D_menu_80033FAC = 0;
    MaaD->unk17 = 0;
    func_menu_80030894(MaaD, &D_global_asm_80720CF0, 0x122, 0xD2, 0.75f, 2, 0);
    func_menu_80030894(MaaD, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2, 0);
    func_menu_80030894(MaaD, &D_global_asm_807204BC, 0xA0, 0x80, 1.0f, 2, 8);
    func_menu_80030894(MaaD, &D_global_asm_80720C34, 0xA0, 0xD2, 0.75f, 2, 0);
}

extern s8 D_global_asm_80744538;
extern s8 D_global_asm_8076A104;

void func_menu_8002A468(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;
    if (MaaD->unk0 == 0.0f) {
        if (MaaD->unk4 == 0.0f) {
            if ((arg1 & 1) != 0) {
                playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
                MaaD->unk16 = 0;
                MaaD->unk13 = 7;
            } else if ((arg1 & 2) != 0) {
                playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
                MaaD->unk16 = 0;
                MaaD->unk13 = 1;
                barrel_visibility_timer = 3;
            } else {
                func_menu_8002FD38(MaaD, 2, arg1);
            }
            if (MaaD->unk17 == 0) {
                if (((D_menu_80033670 & 0x10) == 0) && ((arg1 & 0x10) != 0)) {
                    playSound(0x75, 0x7FFF, 63.0f, 1.0f, 0, 0);
                    D_global_asm_80744538++;
                    if (D_global_asm_80744538 >= 3) {
                        D_global_asm_80744538 = 0;
                    }
                } else if ((( D_menu_80033670 & 0x20) == 0) && ((arg1 & 0x20) != 0)) {
                    playSound(0x75, 0x7FFF, 63.0f, 1.0f, 0, 0);
                    D_global_asm_80744538 += -1;
                    if (D_global_asm_80744538 < 0) {
                        D_global_asm_80744538 = 2;
                    }
                }
            }
        }
        func_menu_8002FE08(MaaD, 2);
    }
    D_global_asm_8076A104 = MaaD->unk17;
    func_menu_8002FC1C(arg0, MaaD, 1);
}

Gfx *func_menu_8002A638(Actor* arg0, Gfx* dl) {
    MenuAdditionalActorData* MaaD;
    s32 i;
    s32 var_s0;
    s32 temp_v0;
    s32 pad[2];
    f32 sp174;
    f32 sp170;
    char sp98[0x170 - 0x98];
    s32 temp_v0_2;

    MaaD = arg0->MaaD;
    global_properties_bitfield &= ~0x10;
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    temp_v0 = func_menu_800317E8(MaaD, 160.0f, 20.0f, &sp174, &sp170, 2, 1, 0.7f);
    dl = printStyledText(dl, 1, sp174 * 4.0f, sp170 * 4.0f, label_string_pointer_array[12 + temp_v0], 0x81U);
    if (temp_v0 == 0) {
        _sprintf(&sp98, "%s %d", label_string_pointer_array[14], D_global_asm_80744538 + 1);
        func_menu_800317E8(MaaD, 160.0f, 207.0f, &sp174, &sp170, 2, 0, 0.7f);
        dl = printText(dl, sp174 * 4.0f, sp170 * 4.0f, 0.6f, &sp98);
    }
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    for (i = 0; i < 0x1000; i += 0x800) {
        temp_v0_2 = i - (MaaD->unk17 * 0x800);
        temp_v0_2 -= (s32) (MaaD->unk4 * 2048.0);
        sp174 = 160.0 - (func_global_asm_80612794(temp_v0_2) * 50.0);
        sp170 = 120.0 - (func_global_asm_80612790(temp_v0_2) * 50.0);
        func_menu_800317E8(MaaD, sp174, sp170, &sp174, &sp170, 2, 0, 1.5f);
        sp174 += 12.0;
        sp174 *= 4.0f;
        sp170 += 28.0;
        sp170 *= 4.0f;
        if (i == 0) {
            var_s0 = D_global_asm_80744538 + 0xB2;
        } else {
            var_s0 = 0xB1;
        }
        dl = displayImage(dl, var_s0, 0, 2, 0x20, 0x40, sp174 - 96.0, sp170, 3.0f, -3.0f, 0, 0.0f);
        dl = displayImage(dl, var_s0 + 4, 0, 2, 0x20, 0x40, sp174, sp170, 3.0f, -3.0f, 0, 0.0f);
    }
    return dl;
}

typedef struct {
    s8 unk0[4];
} Struct8076A0E8;

extern s8 D_global_asm_8076A0E4[];
extern Struct8076A0E8 D_global_asm_8076A0E8[];
extern s8 D_global_asm_8076A100[];

void func_menu_8002AA98(s32 arg0, s32 arg1) {
    s32 var_a2;
    s32 i;
    s8 temp_v0 = D_global_asm_8076A0E4[arg0];

    var_a2 = FALSE;
    if (D_global_asm_8076A100[arg0] >= 0) {
        D_global_asm_8076A0E8[temp_v0].unk0[D_global_asm_8076A100[arg0]] = -1;
    }
    for (i = 0; i < 4 && !var_a2; i++) {
        if (D_global_asm_8076A0E8[arg1].unk0[i] == -1) {
            var_a2 = TRUE;
            D_global_asm_8076A100[arg0] = i;
            D_global_asm_8076A0E8[arg1].unk0[i] = arg0;
        }
    }
    D_global_asm_8076A0E4[arg0] = arg1;
}

void func_menu_8002AB28(s32 arg0) {
    s8 temp_v0;

    temp_v0 = D_global_asm_8076A0E4[arg0];
    if (D_global_asm_8076A100[arg0] >= 0) {
        if (!(temp_v0 & 0x80)) {
            D_global_asm_8076A0E8[temp_v0].unk0[D_global_asm_8076A100[arg0]] = -1;
        }
    }
    D_global_asm_8076A100[arg0] = -1;
    D_global_asm_8076A0E4[arg0] = -0x80;
}

extern s8 D_8076A0D6;

void func_menu_8002AB80(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *temp_s0;
    Struct8076A0E8 *var_v0;
    s32 var_s0;
    s32 i;

    temp_s0 = arg0->additional_actor_data;
    temp_s0->unk17 = D_8076A0D6;
    func_menu_80030894(temp_s0, &D_global_asm_80720CF0, 0x122, 0xD2, 0.75f, 2, 0);
    func_menu_80030894(temp_s0, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2, 0);
    func_menu_80030894(temp_s0, &D_global_asm_80720C34, 0xA0, 0x78, 0.75f, 2, 4);
    for (i = 0; i < 6; i++) {
        for (var_s0 = 0; var_s0 < 4; var_s0++) {\
            D_global_asm_8076A0E8[i].unk0[var_s0] = -1;
        }
    }
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            func_menu_8002AA98(i, i);
        } else {
            D_global_asm_8076A0E4[i] = -0x80;
            func_menu_8002AB28(i);
        }
    }
}

s32 func_menu_8002ACD4(s32 arg0) {
    s32 found;
    s32 var_v1;
    s32 temp;

    temp = D_global_asm_8076A0E4[arg0];
    var_v1 = D_global_asm_8076A100[arg0];
    found = FALSE;
    D_global_asm_8076A0E8[temp].unk0[var_v1] = -1;
    while (!found) {
        var_v1++;
        if (var_v1 >= 4) {
            var_v1 = 0;
        }
        if (D_global_asm_8076A0E8[temp].unk0[var_v1] == -1) {
            found = TRUE;
            D_global_asm_8076A100[arg0] = var_v1;
            D_global_asm_8076A0E8[temp].unk0[var_v1] = arg0;
        }
    }
    return var_v1;
}

s32 func_menu_8002AD50(s32 arg0) {
    s32 found;
    s32 var_v1;
    s32 temp;

    temp = D_global_asm_8076A0E4[arg0];
    var_v1 = D_global_asm_8076A100[arg0];
    found = FALSE;
    D_global_asm_8076A0E8[temp].unk0[var_v1] = -1;
    while (!found) {
        var_v1--;
        if (var_v1 < 0) {
            var_v1 = 3;
        }
        if (D_global_asm_8076A0E8[temp].unk0[var_v1] == -1) {
            found = TRUE;
            D_global_asm_8076A100[arg0] = var_v1;
            D_global_asm_8076A0E8[temp].unk0[var_v1] = arg0;
        }
    }
    return var_v1;
}

// Huge, something to do with inputs
// https://decomp.me/scratch/Paol2
#if 1 // NMDRAFT func_menu_8002ADC8
#pragma GLOBAL_ASM("asm/nonmatchings/menu/code_3E10/func_menu_8002ADC8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern u8 D_global_asm_80750ABC;
extern u8 D_global_asm_80750AC0;
extern u8 D_global_asm_807ECD09;
extern M2C_UNK D_global_asm_807ECD10;

void func_menu_8002ADC8(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *sp84;
    s32 sp64;
    s8 *sp44;
    MenuAdditionalActorData *temp_t7_11;
    s16 temp_a2_14;
    s16 temp_t5_232;
    s16 temp_t8_26;
    s16 temp_v1_13;
    s16 temp_v1_249;
    s16 var_v0_210;
    s32 *temp_a1_282;
    s32 temp_s0_30;
    s32 temp_s1_313;
    s32 temp_t5_307;
    s32 temp_v0_252;
    s32 var_a1_348;
    s32 var_a1_389;
    s32 var_a3_90;
    s32 var_s0_260;
    s32 var_v0_100;
    s32 var_v0_16;
    s32 var_v0_268;
    s32 var_v1_477;
    s8 *temp_t0_284;
    s8 *var_a0_99;
    s8 temp_a0_275;
    s8 temp_a0_293;
    s8 temp_a1_103;
    s8 temp_t6_574;
    void *temp_v1_274;

    temp_t7_11 = arg0->AAD_as_array[0];
    sp84 = temp_t7_11;
    temp_v1_13 = temp_t7_11->unkC;
    temp_a2_14 = temp_t7_11->unkE;
    var_v0_16 = temp_a2_14 - temp_v1_13;
    if (var_v0_16 >= 0x15) {
        var_v0_16 = 0x14;
    }
    if (var_v0_16 < -0x14) {
        var_v0_16 = -0x14;
    }
    temp_t8_26 = temp_v1_13 + var_v0_16;
    sp84->unkC = temp_t8_26;
    temp_s0_30 = temp_a2_14 - temp_t8_26;
    if ((var_v0_16 != 0) && (temp_s0_30 == 0)) {
        playSound(0x3C, 0x4E20, 63.0f, 1.0f, 0U, 0U);
        D_menu_80033F50 = 3;
    }
    if (D_menu_80033FAE != 0) {
        arg1 = 0;
    }
    if ((sp84->unk0 == 0.0f) && (temp_s0_30 == 0)) {
        sp64 = 5;
        if (M2C_FIELD(&current_file_selection, s8 *, 0x32) == 0) {
            sp64 = 6;
        }
        if (sp84->unk4 == 0.0f) {
            if ((arg1 & 1) && (var_a3_90 = 0, ((D_menu_80033FAD < 2) == 0))) {
                D_global_asm_80750AC0 = 0;
                var_a0_99 = &current_file_selection + 0x12;
                var_v0_100 = 0;
                do {
                    temp_a1_103 = *var_a0_99;
                    if (!(temp_a1_103 & 0x80)) {
                        current_character_index[var_v0_100] = (u8) temp_a1_103;
                        D_global_asm_807552E4.unk10[D_global_asm_80750AC0] = (s32) (&current_file_selection + 0x2E)[var_v0_100];
                        var_a3_90 = (var_a3_90 | (1 << var_v0_100)) & 0xFF;
                        D_global_asm_80750AC0 += 1;
                    }
                    var_v0_100 += 1;
                    var_a0_99 += 1;
                } while (var_v0_100 != 4);
                func_global_asm_8060AA58(var_a3_90 & 0xFF);
                D_global_asm_807552E4.unk0 = D_menu_8003382C[M2C_FIELD(&current_file_selection, s8 *, 0x32)];
                D_global_asm_807552E4.unk4 = D_menu_80033834[D_global_asm_8074451C];
                D_global_asm_807552E4.unkC = (s32) D_80744520;
                D_global_asm_807552E4.unk20 = (s32) D_global_asm_80744538;
                D_global_asm_80750ABC = D_menu_8003384C[D_80744534];
                D_menu_80033FAE = 1;
                D_global_asm_80744514 = 2;
                func_global_asm_8071458C();
            } else if (arg1 & 2) {
                playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                sp84->unk16 = 0;
                sp84->unk13 = 6;
            } else if (arg1 & 0x40) {
                sp84->unkE -= 0xF0;
                if (((D_menu_80033FAD == 2) || (D_menu_80033FAD == 3)) && (M2C_FIELD(&current_file_selection, s8 *, 0x32) != 1)) {
                    var_v0_210 = -0x1E0;
                } else {
                    var_v0_210 = -0xF0;
                }
                if (sp84->unkE < var_v0_210) {
                    sp84->unkE = var_v0_210;
                } else {
                    playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                }
            } else if (arg1 & 0x80) {
                temp_t5_232 = sp84->unkE + 0xF0;
                sp84->unkE = temp_t5_232;
                if (temp_t5_232 > 0) {
                    sp84->unkE = 0;
                } else {
                    playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                }
            }
            temp_v1_249 = sp84->unkC;
            temp_v0_252 = (arg1 ^ D_menu_80033858) & arg1;
            if ((temp_v1_249 == 0) && (D_menu_80033FAE == 0)) {
                var_s0_260 = 0;
                do {
                    var_v0_268 = 0;
                    if (D_global_asm_807ECD09 & (1 << var_s0_260)) {
                        temp_v1_274 = (var_s0_260 * 6) + &D_global_asm_807ECD10;
                        temp_a0_275 = M2C_FIELD(temp_v1_274, s8 *, 2);
                        temp_a1_282 = &D_menu_8003385C[var_s0_260];
                        temp_t0_284 = &(&current_file_selection + 0x12)[var_s0_260];
                        if (temp_a0_275 < -0x28) {
                            var_v0_268 = 4;
                        } else if (temp_a0_275 >= 0x29) {
                            var_v0_268 = 8;
                        }
                        temp_a0_293 = M2C_FIELD(temp_v1_274, s8 *, 3);
                        if (temp_a0_293 < -0x28) {
                            var_v0_268 |= 0x20;
                        } else if (temp_a0_293 >= 0x29) {
                            var_v0_268 |= 0x10;
                        }
                        temp_t5_307 = *temp_a1_282;
                        *temp_a1_282 = var_v0_268;
                        temp_s1_313 = (temp_t5_307 ^ var_v0_268) & var_v0_268;
                        if (*temp_t0_284 & 0x80) {
                            if (newly_pressed_input[var_s0_260] & 0x1000) {
                                playSound(0x75, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                                func_menu_8002AA98(var_s0_260, 0);
                            }
                        } else {
                            if (temp_s1_313 & 8) {
                                sp44 = temp_t0_284;
                                playSound(0x74, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                                var_a1_348 = *temp_t0_284 + 1;
                                if (var_a1_348 >= 6) {
                                    var_a1_348 = 0;
                                }
                                if (!(D_menu_80033FAF & (1 << var_a1_348))) {
                                    do {
                                        var_a1_348 += 1;
                                        if (var_a1_348 >= 6) {
                                            var_a1_348 = 0;
                                        }
                                    } while (!(D_menu_80033FAF & (1 << var_a1_348)));
                                }
                                sp44 = temp_t0_284;
                                func_menu_8002AA98(var_s0_260, var_a1_348);
                            }
                            if (temp_s1_313 & 4) {
                                sp44 = temp_t0_284;
                                playSound(0x74, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                                var_a1_389 = *temp_t0_284 - 1;
                                if (var_a1_389 < 0) {
                                    var_a1_389 = 5;
                                }
                                if (!(D_menu_80033FAF & (1 << var_a1_389))) {
                                    do {
                                        var_a1_389 -= 1;
                                        if (var_a1_389 < 0) {
                                            var_a1_389 = 5;
                                        }
                                    } while (!(D_menu_80033FAF & (1 << var_a1_389)));
                                }
                                func_menu_8002AA98(var_s0_260, var_a1_389);
                            }
                            if (temp_s1_313 & 0x10) {
                                playSound(0x74, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                                func_menu_8002ACD4(var_s0_260);
                            }
                            if (temp_s1_313 & 0x20) {
                                playSound(0x74, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                                func_menu_8002AD50(var_s0_260);
                            }
                            if ((var_s0_260 != 0) && (newly_pressed_input[var_s0_260] & 0x1000)) {
                                playSound(0x75, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                                func_menu_8002AB28(var_s0_260);
                            }
                        }
                    }
                    var_s0_260 += 1;
                } while (var_s0_260 != 4);
            } else if (temp_v1_249 == -0xF0) {
                if (temp_v0_252 & 0x10) {
                    var_v1_477 = 5;
                    if (D_menu_80033834[D_global_asm_8074451C] == 5) {
                        var_v1_477 = 4;
                    }
                    if (D_80744520 < var_v1_477) {
                        D_80744520 += 1;
                        playSound(0x74, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                    }
                } else if ((temp_v0_252 & 0x20) && (D_80744520 >= 2)) {
                    D_80744520 -= 1;
                    playSound(0x74, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                }
                func_menu_8002FD38(sp84, sp64, temp_v0_252);
            } else if (temp_v1_249 == -0x1E0) {
                if (temp_v0_252 & 0x10) {
                    D_80744534 += 1;
                    if (D_80744534 >= 3) {
                        D_80744534 = 0;
                    }
                    playSound(0x74, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                } else if (temp_v0_252 & 0x20) {
                    D_80744534 -= 1;
                    if (D_80744534 < 0) {
                        D_80744534 = 2;
                    }
                    playSound(0x74, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                }
            }
        }
        func_menu_8002FE08(sp84, sp64);
    }
    D_menu_80033858 = arg1;
    temp_t6_574 = sp84->unk17;
    D_global_asm_8074451C = temp_t6_574;
    if ((D_menu_80033834[temp_t6_574] == 5) && (D_80744520 >= 5)) {
        D_80744520 = 4;
    }
    func_menu_8002FC1C(arg0, sp84, 1);
    global_properties_bitfield |= 0x10000;
    func_menu_8002F8EC();
    D_menu_80033FAD = 0;
    if (!(M2C_FIELD(&current_file_selection, s8 *, 0x12) & 0x80)) {
        D_menu_80033FAD += 1;
    }
    if (!(M2C_FIELD(&current_file_selection, s8 *, 0x13) & 0x80)) {
        D_menu_80033FAD += 1;
    }
    if (!(M2C_FIELD(&current_file_selection, s8 *, 0x14) & 0x80)) {
        D_menu_80033FAD += 1;
    }
    if (!(M2C_FIELD(&current_file_selection, s8 *, 0x15) & 0x80)) {
        D_menu_80033FAD += 1;
    }
}
#endif

extern s8 D_menu_80033FAD;
extern s8 D_80744520;
extern s8 D_80744534;

Gfx* func_menu_8002B708(Actor* arg0, Gfx* dl) {
    MenuAdditionalActorData* MaaD;
    f32 var_f0_2;
    s32 var_t0;
    s32 temp_t1;
    f32 sp154;
    f32 sp150;
    s32 pad[5];
    s16 pad2;
    s16 sp138;
    char sp70[0x138 - 0x70];

    MaaD = arg0->MaaD;
    if (MaaD->unkC > -239.0) {
        if (D_global_asm_8076A0E4[1] & 0x80) {
            func_menu_800317E8(MaaD, 210, 120, &sp154, &sp150, 2, 0, 1.8f);
            dl = func_menu_8002FB88(dl, 0x81, sp154 + 8.0, sp150 + 32.0f, 3.0f);
        }
        if (D_global_asm_8076A0E4[2] & 0x80) {
            func_menu_800317E8(MaaD, 160, 170, &sp154, &sp150, 2, 0, 1.8f);
            dl = func_menu_8002FB88(dl, 0x82, sp154 + 8.0, sp150 + 32.0f, 3.0f);
        }
        if (D_global_asm_8076A0E4[3] & 0x80) {
            func_menu_800317E8(MaaD, 110, 120, &sp154, &sp150, 2, 0, 1.8f);
            dl = func_menu_8002FB88(dl, 0x83, sp154 + 8.0, sp150 + 32.0f, 3.0f);
        }
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
        func_menu_800317E8(MaaD, 160, 25, &sp154, &sp150, 2, 0, 0.6f);
        dl = printStyledText(dl, 1, sp154 * 4, sp150 * 4, label_string_pointer_array[12 + D_global_asm_8076A104], 0x81U);
    }
    if ((MaaD->unkC < -1.0f) && (MaaD->unkC > -479.0f)) {
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
        func_menu_800317E8(MaaD, 160, 30, &sp154, &sp150, 2, 0, 1.5f);
        sp150 += 240;
        dl = printStyledText(dl, 1, 0x280, sp150 * 4, label_string_pointer_array[15], 0x81U);
        var_t0 = MaaD->unk17;
        if (MaaD->unk4 != 0.0f) {
            if (MaaD->unk4 > 0.5f) {
                var_t0++;
            }
            if (var_t0 >= 4) {
                var_t0 = 0;
            }
        }
        var_f0_2 = MaaD->unk4 - 0.5f;
        if (var_f0_2 < 0.0f) {
            var_f0_2 = -var_f0_2;
        }
        var_f0_2 = (0.5f - var_f0_2);
        var_f0_2 *= 700.0f;
        if (menu_rotation_speed < 0.0f) {
            var_f0_2 = -var_f0_2;
        }
        func_menu_800317E8(MaaD, var_f0_2 + 160.0, 80, &sp154, &sp150, 2, 0, 2);
        sp150 += 240;
        dl = printStyledText(dl, 1, sp154 * 4.0f, sp150 * 4.0f, label_string_pointer_array[16 + var_t0], 0x81U);
        func_menu_800317E8(MaaD, 160.0 - var_f0_2, 160, &sp154, &sp150, 2, 0, 1.5f);
        sp150 += 240;
        sp138 = sp150 * 4;
        switch (D_menu_80033850[var_t0]) {
        case 0:
            if (D_80744520 >= 2) {
                _sprintf(&sp70, "%d %s", D_80744520, label_string_pointer_array[23]);
            } else {
                _sprintf(&sp70, "%d %s", D_80744520, label_string_pointer_array[22]);
            }
            break;
        case 1:
            if (D_80744520 >= 2) {
                _sprintf(&sp70, "%d %s", D_80744520, label_string_pointer_array[25]);
            } else {
                _sprintf(&sp70, "%d %s", D_80744520, label_string_pointer_array[24]);
            }
            break;
        case 2:
            if (D_80744520 >= 2) {
                _sprintf(&sp70, "%d %s", D_80744520, label_string_pointer_array[27]);
            } else {
                _sprintf(&sp70, "%d %s", D_80744520, label_string_pointer_array[26]);
            }
            break;
        case 3:
            _sprintf(&sp70, "%d", D_80744520);
            break;
        }
        dl = printStyledText(dl, 1, sp154 * 4.0f, sp138, &sp70, 0x81U);
    }
    if (MaaD->unkC < -241.0f) {
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
        func_menu_800317E8(MaaD, 160, 40, &sp154, &sp150, 2, 0, 1.5f);
        sp150 += 480;
        dl = printStyledText(dl, 1, 0x280, sp150 * 4.0f, label_string_pointer_array[28], 0x81U);
        func_menu_800317E8(MaaD, 160, 180, &sp154, &sp150, 2, 0, 1.5f);
        sp150 = (sp150 + 480) * 4;
        sp154 = (sp154 + 16) * 4;
        temp_t1 = (D_menu_80033FAD * 6) + (D_80744534 * 2) + 0x98;
        gDPPipeSync(dl++);
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
        dl = displayImage(dl, temp_t1, 0, 2, 0x20, 0x40, sp154 - 128.0, sp150, 4.0f, -4.0f, 0, 0.0f);
        temp_t1++;
        gDPPipeSync(dl++);
        dl = displayImage(dl, temp_t1, 0, 2, 0x20, 0x40, sp154, sp150, 4.0f, -4.0f, 0, 0.0f);
    }
    return dl;
}

extern s16 D_menu_8003386C[];
extern s8 D_menu_80033FAE;
extern s8 D_menu_80033FAF;
extern s8 D_global_asm_8074451C;
extern s16 D_global_asm_80744544;

typedef struct {
    u8 unk0[0x17 - 0x0];
    u8 unk17;
} AAD_menu_8002C0C8;

typedef struct {
    Actor *unk0;
    s32 unk4;
    s8 unk8;
} AAD_MultiplayerMenuKong;

void func_menu_8002C0C8(Actor *arg0, s32 arg1) {
    s32 globalFlagIndex;
    s32 i;
    AAD_menu_8002C0C8 *temp_s6;
    AAD_MultiplayerMenuKong *temp_v1;

    temp_s6 = arg0->additional_actor_data;
    func_menu_8002F8EC();
    D_menu_80033FAF = 1;
    globalFlagIndex = GLOBALFLAG_MULTIPLAYER_DIDDY;
    for (i = 1; i < 5; i++) {
        if (isFlagSet(globalFlagIndex, FLAG_TYPE_GLOBAL)) {
            D_menu_80033FAF |= 1 << i;
        }
        globalFlagIndex++;
    }
    if (D_global_asm_80744544 & 1) {
        D_menu_80033FAF |= 0x20;
    }
    D_menu_80033FAE = 0;
    D_menu_80033FAD = 0;
    if (D_global_asm_8076A104 != 0) {
        if (D_global_asm_8074451C >= 5) {
            D_global_asm_8074451C = 0;
        }
    }
    temp_s6->unk17 = D_global_asm_8074451C;
    for (i = 0; i < 4; i++) {
        Actor17C *temp;
        spawnActor(ACTOR_MAIN_MENU_MULTIPLAYER_KONG, D_menu_8003386C[D_global_asm_8076A0E4[i] & 0x7F]);
        temp = gLastSpawnedActor->unk17C;
        temp->unk0_s16[0] = D_menu_8003386C[D_global_asm_8076A0E4[i] & 0x7F];
        gLastSpawnedActor->control_state = i;
        gLastSpawnedActor->control_state_progress = D_global_asm_8076A0E4[i] & 0x7F;
        temp_v1 = gLastSpawnedActor->additional_actor_data;
        temp_v1->unk0 = arg0;
        temp_v1->unk8 = 0;
    }
    func_menu_80030894(temp_s6, &D_global_asm_80720CF0, 0x122, 0xD2, 0.75f, 2, 0);
    func_menu_80030894(temp_s6, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2, 0);
    func_menu_80030894(temp_s6, &D_global_asm_80720C34, 0xA0, 0x7D, 0.75f, 2, 4);
    func_menu_80030894(temp_s6, &D_global_asm_80720D80, 0xA0, 0x10, 0.5f, 2, 0);
    func_menu_80030894(temp_s6, &D_global_asm_807211AC, 0xA0, 0xDC, 0.75f, 2, 0);
    func_menu_80030894(temp_s6, &D_global_asm_807211D0, 1, 1, 0.8f, 2, 0xF);
    func_menu_80030894(temp_s6, &D_global_asm_807211D0, 2, 2, 0.8f, 2, 0xF);
    func_menu_80030894(temp_s6, &D_global_asm_807211D0, 3, 3, 0.8f, 2, 0xF);
    func_menu_80030894(temp_s6, &D_global_asm_80720CF0, 0x122, 0xD2, 0.75f, 2, 0xB);
    func_menu_80030894(temp_s6, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2, 0xB);
    func_menu_80030894(temp_s6, &D_global_asm_80720C34, 0xA0, 0x16D, 0.75f, 2, 4);
    func_menu_80030894(temp_s6, &D_global_asm_80720D5C, 0xA0, 0xDC, 0.5f, 2, 0xB);
    func_menu_80030894(temp_s6, &D_global_asm_80720D80, 0xA0, 0x10, 0.5f, 2, 0x13);
    func_menu_80030894(temp_s6, &D_global_asm_80720CF0, 0x122, 0xD2, 0.75f, 2, 0xD);
    func_menu_80030894(temp_s6, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2, 0xD);
    func_menu_80030894(temp_s6, &D_global_asm_80720C34, 0xA0, 0x23F, 0.75f, 2, 4);
    func_menu_80030894(temp_s6, &D_global_asm_80720D5C, 0xA0, 0xDC, 0.5f, 2, 0xD);
}

void func_menu_8002FC1C(Actor*, MenuAdditionalActorData*, s32);

void func_menu_8002C584(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;

    if (MaaD->unk0 == 0.0 && arg1 & 1) {
        playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
        MaaD->unk16 = 0;
        MaaD->unk13 = 7;
    }
    func_menu_8002FC1C(arg0, MaaD, 0);
    func_menu_8002F8EC();
    global_properties_bitfield &= ~0x10;
    global_properties_bitfield |= 0x10000;
}

// Displaylist stuff
#if 1 // NMDRAFT func_menu_8002C634
#pragma GLOBAL_ASM("asm/nonmatchings/menu/code_3E10/func_menu_8002C634.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_menu_8002C634(void *arg0, void *arg1) {
    f32 sp13C;
    f32 sp138;
    f32 sp134;
    s16 sp12C;
    s8 sp64;
    Gfx *temp_s4_176;
    Gfx *var_s4_57;
    MenuAdditionalActorData *temp_s0_48;
    s16 var_s0_105;
    s32 temp_f18_106;
    s32 temp_lo_89;
    s32 var_s1_111;
    u8 *var_s2_108;

    temp_s0_48 = M2C_FIELD(arg0, MenuAdditionalActorData **, 0x174);
    M2C_FIELD(arg1, s32 *, 4) = -1;
    M2C_FIELD(arg1, s32 *, 0) = 0xFA000000;
    var_s4_57 = arg1 + 8;
    func_menu_800317E8(temp_s0_48, 160.0f, 45.0f, &sp13C, &sp138, 2, 0, 1.8f);
    func_menu_800317E8(temp_s0_48, 160.0f, 185.0f, &sp13C, &sp134, 2, 0, 1.8f);
    temp_lo_89 = 0x11D / (s32) D_menu_80033878;
    var_s0_105 = (temp_lo_89 * 2) + 0x46;
    temp_f18_106 = (s32) ((f64) sp138 * 4.0);
    var_s2_108 = D_menu_80033F20;
    var_s1_111 = 0;
    sp12C = (s16) (s32) ((f64) sp134 * 4.0);
    if ((s32) D_menu_80033878 > 0) {
        do {
            _sprintf(&sp64, "P %d", *var_s2_108 + 1);
            temp_s4_176 = printText(printText(var_s4_57, var_s0_105, (s16) temp_f18_106, 0.6f, &sp64), var_s0_105, (s16) ((s16) temp_f18_106 + 0x30), 0.6f, M2C_FIELD(&label_string_pointer_array[var_s1_111 == D_global_asm_8076A105], s8 **, 0x74));
            _sprintf(&sp64, "%d", D_80744524[*var_s2_108]);
            var_s1_111 += 1;
            var_s2_108 += 1;
            var_s4_57 = printText(temp_s4_176, var_s0_105, sp12C, 0.6f, &sp64);
            var_s0_105 += temp_lo_89 * 4;
        } while (var_s1_111 < (s32) D_menu_80033878);
    }
    printText(var_s4_57, 0x280, (s16) (sp12C - 0x50), 0.6f, M2C_FIELD(label_string_pointer_array, s8 **, 0x7C));
}
#endif

extern u8 D_menu_80033F20[];
extern u8 D_menu_80033F24[];
extern s16 D_80744524[];
extern s8 D_global_asm_8076A105;

typedef struct MultiKongAAD {
    Actor *controller;
    s32 unk4;
    s8 unk8;
} MultiKongAAD;

typedef struct {
    u16 unk0;
} AAD_8002C91C;

void func_menu_8002C91C(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;
    s32 i;
    MultiKongAAD *temp_v0;
    AAD_8002C91C *a17C;

    for (i = 0; i < 4; i++) {
        if (!(D_global_asm_8076A0E4[i] & 0x80)) {
            D_menu_8003387C[D_menu_80033878] = D_global_asm_8076A0E4[i] & 0x7F;
            D_menu_80033F20[D_menu_80033878] = i;
            D_menu_80033F24[i] = D_menu_80033878;
            if (D_menu_80033878 == D_global_asm_8076A105) D_80744524[i]++;
            D_menu_80033878++;
        }
    }
    func_menu_8002F8EC();
    MaaD->unk17 = 0;
    for (i = 0; i < D_menu_80033878; i++) {
        spawnActor(ACTOR_MAIN_MENU_MULTIPLAYER_KONG, D_menu_8003386C[D_menu_8003387C[i]]);
        a17C = gLastSpawnedActor->unk17C;
        a17C->unk0 = D_menu_8003386C[D_menu_8003387C[i]];
        gLastSpawnedActor->control_state = D_menu_80033F20[i] | 0x80;
        gLastSpawnedActor->control_state_progress = D_menu_8003387C[i];
        temp_v0 = gLastSpawnedActor->additional_actor_data;
        temp_v0->controller = arg0;
        temp_v0->unk8 = (i == D_global_asm_8076A105) + 1;
    }
    func_menu_80030894(MaaD, &D_global_asm_80720CF0, 0x122, 0xD2, 0.75f, 2, 0);
}

// TODO: Huge, very doable, need energy
#if 1 // NMDRAFT func_menu_8002CB18
#pragma GLOBAL_ASM("asm/nonmatchings/menu/code_3E10/func_menu_8002CB18.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_menu_8002CB18(void) {
    MenuAdditionalActorData *sp5C;
    f32 sp54;
    f32 sp50;
    s8 sp4F;
    s16 sp4C;
    s16 *sp38;
    Actor *temp_a0_32;
    ActorAnimationState *temp_v0_37;
    ActorAnimationState *temp_v0_43;
    ActorAnimationState *temp_v0_48;
    Menu80033894 *temp_v0_157;
    f32 temp_f10_267;
    f32 temp_f4_273;
    s16 *temp_a2_126;
    s16 temp_t7_119;
    s32 temp_s1_239;
    s8 *temp_v0_69;
    s8 temp_a2_98;
    u8 var_t0_89;
    void *temp_s1_26;

    temp_s1_26 = gCurrentActorPointer->AAD_as_array[0];
    sp4F = 0;
    sp5C = M2C_FIELD(M2C_FIELD(temp_s1_26, void **, 0), MenuAdditionalActorData **, 0x174);
    func_global_asm_806BF920();
    temp_a0_32 = gCurrentActorPointer;
    if (!(temp_a0_32->object_properties_bitfield & 0x10)) {
        temp_v0_37 = temp_a0_32->animation_state;
        temp_v0_37->scale[0] *= 2.0f;
        temp_v0_43 = gCurrentActorPointer->animation_state;
        temp_v0_43->scale[1] *= 2.0f;
        temp_v0_48 = gCurrentActorPointer->animation_state;
        temp_v0_48->scale[2] *= 2.0f;
        playActorAnimation(gCurrentActorPointer, *(D_menu_800338B4 + (((s16) (M2C_FIELD(temp_s1_26, s8 *, 8) * 6) * 4) + ((gCurrentActorPointer->control_state_progress & 0xF) * 4))));
        func_global_asm_806F0C18(gCurrentActorPointer);
        temp_v0_69 = &current_file_selection + 0x2E;
        gCurrentActorPointer->object_properties_bitfield |= 0x1000;
        M2C_FIELD(temp_s1_26, s32 *, 4) = (s32) temp_v0_69[gCurrentActorPointer->control_state & 0xF];
        func_global_asm_8068A4C8(gCurrentActorPointer, gCurrentActorPointer->control_state_progress + 2, (s32) temp_v0_69[gCurrentActorPointer->control_state & 0xF]);
    }
    var_t0_89 = temp_a0_32->control_state;
    if (!(var_t0_89 & 0x80)) {
        temp_a2_98 = (&current_file_selection + 0x2E)[var_t0_89];
        if (M2C_FIELD(temp_s1_26, s32 *, 4) != temp_a2_98) {
            func_global_asm_8068A4C8(temp_a0_32, temp_a0_32->control_state_progress + 2, (s32) temp_a2_98);
            M2C_FIELD(temp_s1_26, s32 *, 4) = (s32) (&current_file_selection + 0x2E)[gCurrentActorPointer->control_state];
            var_t0_89 = gCurrentActorPointer->control_state;
        }
        temp_t7_119 = (&current_file_selection + 0x12)[var_t0_89] & 0x7F;
        if (temp_t7_119 != temp_a0_32->control_state_progress) {
            temp_a2_126 = &D_menu_8003386C[temp_t7_119];
            sp38 = temp_a2_126;
            sp4C = temp_t7_119;
            spawnActor(ACTOR_MAIN_MENU_MULTIPLAYER_KONG, (s32) *temp_a2_126);
            *gLastSpawnedActor->AAD_as_array[2] = (s16) *temp_a2_126;
            gLastSpawnedActor->control_state = gCurrentActorPointer->control_state;
            gLastSpawnedActor->control_state_progress = (u8) sp4C;
            *gLastSpawnedActor->AAD_as_array[0] = (void *) M2C_FIELD(temp_s1_26, void **, 0);
            sp4F = 1;
            var_t0_89 = gCurrentActorPointer->control_state;
        }
        temp_v0_157 = &D_menu_80033894[var_t0_89];
        func_menu_800317E8(sp5C, temp_v0_157->unk0, temp_v0_157->unk4, &sp54, &sp50, 2, 0, 1.8f);
        gCurrentActorPointer->position.f[0] = gPlayerPointer->position.f[0] + (sp54 - 160.0f);
        gCurrentActorPointer->position.f[1] = (gPlayerPointer->position.f[1] - (sp50 - 120.0f)) - 20.0f;
        gCurrentActorPointer->position.f[2] = gPlayerPointer->position.f[2] - 300.0f;
        if ((&current_file_selection + 0x12)[gCurrentActorPointer->control_state] & 0x80) {
            gCurrentActorPointer->object_properties_bitfield &= ~4;
        } else {
            gCurrentActorPointer->object_properties_bitfield |= 4;
        }
    } else {
        temp_s1_239 = 0x140 / (s32) D_menu_80033878;
        sp4C = (s16) D_menu_80033F24[var_t0_89 & 0xF];
        func_menu_800317E8(sp5C, 160.0f, 150.0f, &sp54, &sp50, 2, 0, 1.8f);
        temp_f10_267 = (f32) (((sp4C * temp_s1_239) + (temp_s1_239 >> 1)) - 0xA0);
        sp54 = temp_f10_267;
        temp_f4_273 = (f32) ((f64) temp_f10_267 * 0.78);
        sp54 = temp_f4_273;
        gCurrentActorPointer->position.f[0] = gPlayerPointer->position.f[0] + temp_f4_273;
        gCurrentActorPointer->position.f[1] = (gPlayerPointer->position.f[1] - (sp50 - 120.0f)) + 16.0f;
        gCurrentActorPointer->position.f[2] = gPlayerPointer->position.f[2] - 300.0f;
    }
    if (sp5C->unk0 > 1.0f) {
        sp4F = 1;
    }
    if (sp4F != 0) {
        deleteActor(gCurrentActorPointer);
    }
    renderActor(gCurrentActorPointer, 0U);
}
#endif

extern u8 D_menu_80033F24[];
extern u8 D_menu_80033878;

/*
void func_menu_8002CB18(void) {
    ActorAnimationState *temp_v0;
    f32 temp_f10;
    MenuAdditionalActorData *aad2;
    MultiKongAAD *aaD1;
    s8 delete_actor;
    f32 x, y;
    s16 temp_t7;
    s32 temp_s1_2;
    u8 var_t0;
    Menu80033894 *temp_v0_4;

    aaD1 = gCurrentActorPointer->additional_actor_data;
    aad2 = aaD1->controller->additional_actor_data;
    delete_actor = FALSE;
    func_global_asm_806BF920();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->animation_state->scale[0] *= 2.0f;
        gCurrentActorPointer->animation_state->scale[1] *= 2.0f;
        gCurrentActorPointer->animation_state->scale[2] *= 2.0f;
        playActorAnimation(gCurrentActorPointer, D_menu_800338B4[aaD1->unk8][gCurrentActorPointer->control_state_progress & 0xF]);
        func_global_asm_806F0C18(gCurrentActorPointer);
        gCurrentActorPointer->object_properties_bitfield |= 0x1000;
        aaD1->unk4 = D_global_asm_8076A100[gCurrentActorPointer->control_state & 0xF];
        func_global_asm_8068A4C8(gCurrentActorPointer, gCurrentActorPointer->control_state_progress + 2, D_global_asm_8076A100[gCurrentActorPointer->control_state & 0xF]);
    }
    if (!(gCurrentActorPointer->control_state & 0x80)) {
        if (aaD1->unk4 != D_global_asm_8076A100[gCurrentActorPointer->control_state]) {
            func_global_asm_8068A4C8(gCurrentActorPointer, gCurrentActorPointer->control_state_progress + 2, D_global_asm_8076A100[var_t0]);
            aaD1->unk4 = D_global_asm_8076A100[gCurrentActorPointer->control_state];
        }
        temp_t7 = D_global_asm_8076A0E4[gCurrentActorPointer->control_state] & 0x7F;
        if (temp_t7 != gCurrentActorPointer->control_state_progress) {
            spawnActor(ACTOR_MAIN_MENU_MULTIPLAYER_KONG, D_menu_8003386C[temp_t7]);
            gLastSpawnedActor->unk17C->unk0_s16[0] = D_menu_8003386C[temp_t7];
            gLastSpawnedActor->control_state = gCurrentActorPointer->control_state;
            gLastSpawnedActor->control_state_progress = temp_t7;
            ((MultiKongAAD *)gLastSpawnedActor->additional_actor_data)->controller = aaD1->controller;
            delete_actor = TRUE;
        }
        temp_v0_4 = &D_menu_80033894[gCurrentActorPointer->control_state];
        func_menu_800317E8(aad2, temp_v0_4->unk0, temp_v0_4->unk4, &x, &y, 2, 0, 1.8f);
        gCurrentActorPointer->x_position = gPlayerPointer->x_position + (x - 160.0f);
        gCurrentActorPointer->y_position = (gPlayerPointer->y_position - (y - 120.0f)) - 20.0f;
        gCurrentActorPointer->z_position = gPlayerPointer->z_position - 300.0f;
        if (D_global_asm_8076A0E4[gCurrentActorPointer->control_state] & 0x80) {
            gCurrentActorPointer->object_properties_bitfield &= ~4;
        } else {
            gCurrentActorPointer->object_properties_bitfield |= 4;
        }
    } else {
        temp_s1_2 = 0x140 / D_menu_80033878;
        func_menu_800317E8(aad2, 160.0f, 150.0f, &x, &y, 2, 0, 1.8f);
        temp_f10 = ((D_menu_80033F24[gCurrentActorPointer->control_state & 0xF] * temp_s1_2) + (temp_s1_2 >> 1)) - 0xA0;
        gCurrentActorPointer->x_position = gPlayerPointer->x_position + (temp_f10 * 0.78);
        gCurrentActorPointer->y_position = (gPlayerPointer->y_position - (y - 120.0f)) + 16.0f;
        gCurrentActorPointer->z_position = gPlayerPointer->z_position - 300.0f;
    }
    if (aad2->unk0 > 1.0f) {
        delete_actor = TRUE;
    }
    if (delete_actor) {
        deleteActor(gCurrentActorPointer);
    }
    renderActor(gCurrentActorPointer, 0);
}
*/

extern s16 D_menu_80033670;
extern s8 D_global_asm_8074583C;
extern s8 D_global_asm_80745840;
extern s8 D_global_asm_80745844;

extern Struct80757044 D_global_asm_80744548[];
extern Struct80757044 D_global_asm_80744568[];

void func_global_asm_8060A398(s32);

void func_menu_8002CFA4(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;
    s8 sp23 = FALSE;

    func_menu_8002907C();
    if (MaaD->unk0 == 0.0f) {
        if (MaaD->unk4 == 0.0f) {
            switch (MaaD->unk17) {
                case 0:
                    if (!(D_menu_80033670 & 0x10) && (arg1 & 0x10)) {
                        D_global_asm_80745844++;
                        if (D_global_asm_80745844 > 2) {
                            D_global_asm_80745844 = 0;
                        }
                        sp23 = TRUE;
                    } else if (!(D_menu_80033670 & 0x20) && (arg1 & 0x20)) {
                        D_global_asm_80745844--;
                        if (D_global_asm_80745844 < 0) {
                            D_global_asm_80745844 = 2;
                        }
                        sp23 = TRUE;
                    }
                    if (sp23) {
                        func_menu_80027E10();
                    }
                    break;
                case 1:
                    if (arg1 & 0x10) {
                        D_global_asm_8074583C++;
                        playSound(0x2A0, 0x7FFF, 63.0f, 1.0f, 0, 0);
                        if (D_global_asm_8074583C > 0x28) {
                            D_global_asm_8074583C = 0x28;
                        }
                    } else if (arg1 & 0x20) {
                        D_global_asm_8074583C--;
                        playSound(0x2A0, 0x7FFF, 63.0f, 1.0f, 0, 0);
                        if (D_global_asm_8074583C < 0) {
                            D_global_asm_8074583C = 0;
                        }
                    }
                    func_global_asm_80737B58(0, ((D_global_asm_8074583C * 0x61A8) / 40));
                    func_global_asm_80737B58(1, ((D_global_asm_8074583C * 0x61A8) / 40));
                    func_global_asm_80737B58(2, ((D_global_asm_8074583C * 0x61A8) / 40));
                    func_global_asm_80737B58(3, ((D_global_asm_8074583C * 0x61A8) / 40));
                    break;
                case 2:
                    if (arg1 & 0x10) {
                        D_global_asm_80745840++;
                        if (D_global_asm_80745840 >= 0x29) {
                            D_global_asm_80745840 = 0x28;
                        }
                    } else if (arg1 & 0x20) {
                        D_global_asm_80745840--;
                        if (D_global_asm_80745840 < 0) {
                            D_global_asm_80745840 = 0;
                        }
                    }
                    func_global_asm_8060A398(0);
                    func_global_asm_8060A398(2);
                    break;
                case 3:
                    if (arg1 & 0x100) {
                        D_global_asm_80745844 = 0;
                        D_global_asm_8074583C = 0x28;
                        D_global_asm_80745840 = 0x28;
                        func_global_asm_80737B58(0, ((D_global_asm_8074583C * 0x61A8) / 40));
                        func_global_asm_80737B58(1, ((D_global_asm_8074583C * 0x61A8) / 40));
                        func_global_asm_80737B58(2, ((D_global_asm_8074583C * 0x61A8) / 40));
                        func_global_asm_80737B58(3, ((D_global_asm_8074583C * 0x61A8) / 40));
                        func_global_asm_8060A398(0);
                        func_global_asm_8060A398(2);
                        sp23 = 1;
                        func_menu_80027E10();
                    }
                    break;
            }
            if (arg1 & 2) {
                if (func_global_asm_8060C6B8(0x1E, 0, 0, 0) != D_global_asm_80745844) {
                    func_global_asm_8060C648(0x1E, 0, 0, 0, D_global_asm_80745844);
                    func_global_asm_8060DEA8();
                }
                playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
                MaaD->unk16 = 0;
                MaaD->unk13 = 1;
            } else {
                func_menu_8002FD38(MaaD, 4, arg1);
            }
        }
        func_menu_8002FE08(MaaD, 4);
    }
    func_menu_8002FC1C(arg0, MaaD, 1);
    if (sp23) {
        playSound(0x74, 0x7FFF, 63.0f, 1.0f, 0, 0);
    }
}

Gfx *func_menu_8002F980(Gfx *, MenuAdditionalActorData *, s8 **, s8, u32 *, s32, f32 *, f32, s32);
extern s8 D_global_asm_8074583C;
extern s8 D_global_asm_80745840;
extern s8 D_global_asm_80745844;

Gfx *func_menu_8002D520(Actor *arg0, Gfx *dl) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;
    s32 sp60;
    s8 pad[4];
    f32 sp58;
    f32 sp54;
    f32 sp50;
    s16 pad4;
    s16 temp_f10;
    s8 pad3[2];
    s8 var_v0;
    char sp40[4];

    global_properties_bitfield &= ~0x10;
    func_menu_800317E8(MaaD, 160.0f, 20.0f, &sp58, &sp54, 2, 0, 1.5f);
    dl = printStyledText(dl, 1, 0x280, sp54 * 4.0f, label_string_pointer_array[32], 0x81U);
    dl = func_menu_8002F980(dl, MaaD, &label_string_pointer_array[33], 4, &sp60, 1, &sp50, 80.0f, -1);
    D_menu_80033674 = 0x3E8;
    dl = dl;
    func_menu_800317E8(MaaD, 160.0f, 150.0f, &sp58, &sp54, 2, 0, 1.5f);
    temp_f10 = sp54 * 4.0f;
    sp58 = (sp58 - sp50) * 4.0f;
    switch (sp60) {
        case 0:
            dl = printStyledText(dl, 1, sp58, temp_f10, label_string_pointer_array[D_global_asm_80745844 + 37], 0x81U);
            break;
        case 1:
        case 2:
            dl = printStyledText(dl, 1, sp58, temp_f10, label_string_pointer_array[40], 0x81U);
            var_v0 = sp60 == 1 ? D_global_asm_8074583C : D_global_asm_80745840;
            _sprintf(sp40, "%d", (var_v0 + 1) >> 1);
            dl = printStyledText(dl, 1, sp58, temp_f10 + 0x78, &sp40, 0x81U);
            break;
        case 3:
            D_menu_80033674 = 0;
            break;
    }
    return dl;
}

void func_menu_8002D7EC(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;

    MaaD->unk17 = 0;
    func_menu_80030894(MaaD, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2, 0);
    func_menu_80030894(MaaD, &D_global_asm_80720C34, 0xA0, 0x7D, 0.75f, 2, 4);
    func_menu_80030894(MaaD, &D_global_asm_80720D38, 0xA0, 0xC8, 1.0f, 2, 0xC);
}

extern u8 D_global_asm_80744530;
extern s16 D_global_asm_80744544;
extern u8 D_global_asm_807550C8;
extern s16 D_menu_80033670;

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 unk8[0x13 - 0x8];
    u8 unk13;
    u8 unk14; // Unused?
    u8 unk15; // Unused?
    u8 unk16;
    u8 unk17;
} AAD_8002D8AC;

void func_menu_8002D8AC(Actor *arg0, s32 arg1) {
    AAD_8002D8AC *aaD;
    s8 optionChanged;
    s32 i;

    aaD = arg0->additional_actor_data;
    optionChanged = FALSE;
    if (aaD->unk0 == 0.0f) {
        if (aaD->unk4 == 0.0f) {
            switch (aaD->unk17) {
                case 0:
                    if ((arg1 & 0x30) && !(D_menu_80033670 & 0x30)) {
                        widescreen_enabled = 1 - widescreen_enabled;
                        optionChanged = TRUE;
                    }
                    break;
                case 1:
                    if ((arg1 & 0x30) && !(D_menu_80033670 & 0x30)) {
                        story_skip = 1 - story_skip;
                        optionChanged = TRUE;
                    }
                    break;
                case 2:
                    if (arg1 & 0x100) {
                        func_global_asm_8060C8AC(0xFF);
                        playSound(0x23C, 0x7FFF, 63.0f, 1.0f, 0, 0);
                    }
                    break;
                case 3:
                    if ((arg1 & 0x30) && !(D_menu_80033670 & 0x30)) {
                        D_global_asm_80744530 = 1 - D_global_asm_80744530;
                        optionChanged = TRUE;
                    }
                    break;
                case 4:
                    if ((arg1 & 0x10) && !(D_menu_80033670 & 0x10)) {
                        D_global_asm_807550C8++;
                        optionChanged = TRUE;
                    }
                    if ((arg1 & 0x20) && !(D_menu_80033670 & 0x20)) {
                        D_global_asm_807550C8--;
                        optionChanged = TRUE;
                    }
                    D_global_asm_807550C8 &= 3;
                    if (optionChanged) {
                        for (i = 0; i < 101; i++) {
                            func_global_asm_8061134C((label_string_pointer_array[i]));
                        }
                        func_global_asm_8061134C(label_string_pointer_array);
                        func_menu_800324CC();
                    }
                    break;
            }
            if (arg1 & 2) {
                func_global_asm_8060C648(0x1F, 0, 0, 0, D_global_asm_807550C8);
                func_global_asm_8060C648(0x20, 0, 0, 0, D_global_asm_80744530);
                func_global_asm_8060DEA8();
                playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
                aaD->unk16 = 0;
                aaD->unk13 = 1;
            } else {
                func_menu_8002FD38(aaD, D_menu_800338FC, arg1);
            }
        }
        func_menu_8002FE08(aaD, D_menu_800338FC);
    }
    func_menu_8002FC1C(arg0, aaD, 1);
    if (newly_pressed_input_copy & (U_CBUTTONS | D_CBUTTONS)) {
        D_global_asm_80744544 ^= 0x100;
    }
    if (optionChanged) {
        playSound(0x74, 0x7FFF, 63.0f, 1.0f, 0, 0);
    }
}

extern s16 D_menu_80033674;

Gfx *func_menu_8002DBDC(Actor *arg0, Gfx *dl) {
    MenuAdditionalActorData *aaD;
    u32 sp68;
    f32 x;
    f32 sp60;
    f32 sp5C;
    s32 pad6;
    s16 y;
    s32 pad;
    s32 pad2;
    s32 pad3;
    s32 pad4;
    s32 pad5;
    s32 pad7;

    aaD = arg0->additional_actor_data;
    global_properties_bitfield &= ~0x10;
    func_menu_800317E8(aaD, 160.0f, 20.0f, &x, &sp60, D_menu_800338FC, 0, 1.5f);
    dl = printStyledText(dl, 1, 640, sp60 * 4.0f, label_string_pointer_array[41], 0x81);
    dl = func_menu_8002F980(dl, aaD, &label_string_pointer_array[42], D_menu_800338FC, &sp68, 1, &sp5C, 80.0f, -1);
    D_menu_80033674 = 1000;
    func_menu_800317E8(aaD, 160.0f, 150.0f, &x, &sp60, 2, 0, 1.5f);
    y = sp60 * 4.0f;
    x = (x - sp5C) * 4.0f;
    switch (sp68) {
        case 0:
            dl = printStyledText(dl, 1, x, y + 64, label_string_pointer_array[47 + widescreen_enabled], 0x81);
            break;
        case 1:
            dl = printStyledText(dl, 1, x, y + 64, label_string_pointer_array[49 + story_skip], 0x81);
            break;
        case 2:
            D_menu_80033674 = 0;
            break;
        case 3:
            dl = printStyledText(dl, 1, x, y + 64, label_string_pointer_array[52 + D_global_asm_80744530], 0x81);
            break;
        case 4:
            dl = printStyledText(dl, 1, x, y + 64, label_string_pointer_array[51], 0x81);
            break;
    }
    return dl;
}

void func_menu_8002DEE8(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;

    MaaD->unk17 = 0;
    func_menu_80030894(MaaD, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2, 0);
    func_menu_80030894(MaaD, &D_global_asm_80720C34, 0xA0, 0x7D, 0.75f, 2, 4);
    func_menu_80030894(MaaD, &D_global_asm_80720D38, 0xA0, 0xC8, 1.0f, 2, 0xC);
}

extern u8 D_global_asm_80744514;
extern s8 D_8074453C[];
extern s16 D_global_asm_80744544;
extern s16 D_menu_80033670;
extern s8 barrel_visibility_timer;

void func_menu_8002DFA8(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD = arg0->MaaD;
    s8 sp3B;
    s8 max_vertical;
    s8 sp39;
    s8 screen;
    s32 temp_a0_2;

    sp3B = FALSE;
    if (MaaD->unk0 == 0.0f) {
        if (MaaD->unk4 == 0.0f) {
            screen = MaaD->unk17;
            max_vertical = D_menu_80033988[screen];
            if (max_vertical > 0) {
                if ((arg1 & 0x10) && !(D_menu_80033670 & 0x10) && (max_vertical != 1)) {
                    sp3B = TRUE;
                    do {
                        D_8074453C[screen]++;
                        if (D_8074453C[screen] >= max_vertical) {
                            D_8074453C[screen] = 0;
                        }
                    } while (!(D_menu_80033998[screen] & (1 << D_8074453C[screen])));
                }
                if ((arg1 & 0x20) && !(D_menu_80033670 & 0x20) && (max_vertical != 1)) {
                    sp3B = TRUE; \
                    do {
                        D_8074453C[screen]--;
                        if (D_8074453C[screen] < 0) {
                            D_8074453C[screen] = max_vertical - 1;
                        }
                    } while (!(D_menu_80033998[screen] & (1 << D_8074453C[screen])));
                }
                sp39 = D_8074453C[screen];
                if (arg1 & 1) {
                    switch (screen) {
                    case 0:
                        if (sp39 != 0xD) {
                            func_global_asm_80712634(
                                D_menu_80033900[sp39].map,
                                D_menu_80033900[sp39].cutscene);
                        } else {
                            // End Sequence
                            func_global_asm_807127F4(1);
                        }
                        D_global_asm_80744514 = 3;
                        break;
                    case 1:
                        switch (D_menu_80033978[sp39].map) {
                            case MAP_RAMBI_ARENA:
                                playSound(0x2C9, 0x7FFFU, 63.0f, 1.0f, 0, 0);
                                MaaD->unk16 = 0;
                                MaaD->unk13 = 0xC;
                                D_menu_800339A8 = 0;
                                break;
                            case MAP_ENGUARDE_ARENA:
                                playSound(0x2C9, 0x7FFFU, 63.0f, 1.0f, 0, 0);
                                MaaD->unk16 = 0;
                                MaaD->unk13 = 0xC;
                                D_menu_800339A8 = 1;
                                break;
                            default:
                                func_global_asm_807126B0(
                                    D_menu_80033978[sp39].map, 0,
                                    D_menu_80033978[sp39].kong, 3, 3, 1, 3);
                                    D_global_asm_80744514 = 5;
                                break;
                        }
                        break;
                    case 2:
                        func_global_asm_807126B0(
                            D_menu_80033938[sp39].warp.map,
                            0,
                            D_menu_80033938[sp39].warp.kong,
                            D_menu_80033938[sp39].special_moves,
                            D_menu_80033938[sp39].slam,
                            D_menu_80033938[sp39].instrument,
                            D_menu_80033938[sp39].melons);
                            D_global_asm_80744514 = 4;
                        break;
                    }
                }
                if (arg1 & 0x100) {
                    if (screen == 3) {
                        D_global_asm_80744544 ^= 1;
                        sp3B = TRUE;
                    } else if (screen == 4) {
                        temp_a0_2 = 1 << (sp39 + 1);
                        sp3B = TRUE;
                        D_global_asm_80744544 ^= temp_a0_2;
                        if (sp39 == 6) {
                            if (D_global_asm_80744544 & temp_a0_2) {
                                D_global_asm_80744544 |= 0xFEFE;
                            } else {
                                D_global_asm_80744544 &= 1;
                            }
                        }
                    }
                }
            }
            if (arg1 & 2) {
                playSound(0x2C9, 0x7FFFU, 63.0f, 1.0f, 0, 0);
                MaaD->unk16 = 0;
                MaaD->unk13 = 1;
                barrel_visibility_timer = 3;
            } else {
                func_menu_8002FD38(MaaD, 5, arg1);
            }
        }
        func_menu_8002FE08(MaaD, 5);
    }
    func_menu_8002FC1C(arg0, MaaD, 1);
    if (sp3B) {
        playSound(0x74, 0x7FFFU, 63.0f, 1.0f, 0, 0);
    }
}

extern s8 D_8074453D;
extern s8 D_8074453E;
extern s8 D_80744540;

Gfx *func_menu_8002E420(Actor *arg0, Gfx *dl) {
    MenuAdditionalActorData *MaaD;
    u32 sp118;
    f32 sp114;
    f32 sp110;
    f32 sp10C;
    s16 pad10a;
    s16 sp108;
    s8 sp40[200];

    MaaD = arg0->MaaD;
    global_properties_bitfield &= ~0x10;
    func_menu_800317E8(MaaD, 160.0f, 20.0f, &sp114, &sp110, 2, 0, 1.5f);
    sp108 = sp110 * 4.0f;
    dl = printStyledText(dl, 1, 0x280, sp108, label_string_pointer_array[54], 0x81U);
    dl = func_menu_8002F980(dl, MaaD, &label_string_pointer_array[55], 5, &sp118, 1, &sp10C, 140.0f, D_menu_800339A4);
    _sprintf(&sp40, "%d", D_menu_80033990[sp118]);
    dl = printStyledText(dl, 3, 0x2A8, sp108 + 0xC8, &sp40, 1U);
    D_menu_80033674 = 0x3E8;
    func_menu_800317E8(MaaD, 160.0f, 160.0f, &sp114, &sp110, 1, 0, 1.5f);
    sp108 = sp110 * 4.0f;
    sp114 = (sp114 - sp10C) * 4.0f;
    if (D_menu_80033988[sp118] > 0) {
        switch (sp118) {
        case 0:
            dl = printStyledText(dl, 1, sp114, sp108 + 0x40, label_string_pointer_array[0x3C + *D_8074453C], 0x81U);
            break;
        case 1:
            dl = printStyledText(dl, 1, sp114, sp108 + 0x40, label_string_pointer_array[0x52 + D_8074453D], 0x81U);
            break;
        case 2:
            dl = printStyledText(dl, 1, sp114, sp108 + 0x40, label_string_pointer_array[0x4A + D_8074453E], 0x81U);
            break;
        case 3:
            _sprintf(&sp40, "%s:%s", label_string_pointer_array[0x5E], label_string_pointer_array[0x31 + (D_global_asm_80744544 & 1)]);
            dl = printStyledText(dl, 1, sp114, sp108 + 0x40, (u8 *) &sp40, 0x81U);
            break;
        case 4:
            _sprintf(&sp40, "%s:%s", label_string_pointer_array[0x56 + D_80744540], label_string_pointer_array[0x31 + (((1 << (D_80744540 + 1)) & D_global_asm_80744544) != 0)]);
            dl = printStyledText(dl, 1, sp114, sp108 + 0x40, (u8 *) &sp40, 0x81U);
            break;
        }
    } else {
        dl = printStyledText(dl, 1, sp114, sp108 + 0x40, "???", 0x81U);
    }
    return dl;
}

// rodata
const char D_menu_80033BE0[] = "-"; // Not yet matched
const char D_menu_80033BE4[] = "  -"; // Not yet matched
const char D_menu_80033BE8[] = "    -"; // Not yet matched

void func_menu_8002E8B8(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD;
    s32 i;
    s32 j;

    MaaD = arg0->MaaD;
    MaaD->unk17 = D_8076A0D0[10];
    switch (D_global_asm_80744514) {
        case 0:
            break;
        default:
            MaaD->unk17 = 0;
            break;
        case 4:
            MaaD->unk17 = 2;
            break;
        case 5:
            MaaD->unk17 = 1;
            break;
    }
    func_menu_80030894(MaaD, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2U, 0);
    func_menu_80030894(MaaD, &D_global_asm_80720C34, 0xA0, 0x78, 0.75f, 2U, 4);
    func_menu_80030894(MaaD, &D_global_asm_80721094, 0x78, 0x50, 1.25f, 2U, 0xE);
    func_menu_80030894(MaaD, &D_global_asm_80720D38, 0x11D, 0xD2, 0.75f, 2U, 0x11);
    func_menu_80030894(MaaD, &D_global_asm_80720CF0, 0x11D, 0xD2, 0.75f, 2U, 0x10);
    D_menu_80033988[0] = 0xE;
    D_menu_80033988[1] = 4;
    D_menu_80033988[2] = 8;
    D_menu_80033988[3] = 1;
    D_menu_80033988[4] = 7;
    D_menu_80033998[0] = -1;
    D_menu_80033998[1] = -1;
    D_menu_80033998[2] = -1;
    D_menu_80033998[3] = -1;
    D_menu_80033998[4] = -1;
    D_menu_800339A4 = 0;
    if (isFlagSet(1, 1U)) {
        D_menu_800339A4 |= 1;
        D_menu_80033998[0] = 3;
        j = 4;
        for (i = 2; i < 0xE; i++) {
            if (isFlagSet(i, 1U)) {
                D_menu_80033998[0] |= j;
            }
            j <<= 1;
        }
    } else {
        D_menu_80033988[0] = 0;
    }
    if (isFlagSet(0xE, 1U)) {
        D_menu_800339A4 |= 2;
        D_menu_80033998[1] = 0;
        for (i = 0xF, j = 1; i < 0x13; i++) {
            if (isFlagSet(i, 1U)) {
                D_menu_80033998[1] |= j;
            }
            j <<= 1;
        }
    } else {
        D_menu_80033988[1] = 0;
    }
    if (isFlagSet(0x13, 1U)) {
        D_menu_800339A4 |= 4;
        D_menu_80033998[2] = 0;
        for (i = 0x14, j = 1; i < 0x1C; i++) {
            if (isFlagSet(i, 1U)) {
                D_menu_80033998[2] |= j;
            }
            j <<= 1;
        }
    } else {
        D_menu_80033988[2] = 0;
    }
    if (!isFlagSet(0x21, 1U)) {
        D_menu_80033988[3] = 0;
    } else {
        D_menu_800339A4 |= 8;
    }
    if (!isFlagSet(0x22, 1U)) {
        D_menu_80033988[4] = 0;
    } else {
        D_menu_800339A4 |= 0x10;
    }
    for (j = 0; j < 5; j++) {
        while ((D_menu_80033988[j] > 0) && ((D_menu_80033998[j] & (1 << D_8074453C[j])) == 0)) {
            D_8074453C[j]++;
            if (D_8074453C[j] >= D_menu_80033988[j]) {
                D_8074453C[j] = 0;
                D_menu_80033988[j] = 0;
            }
        }
    }
}

void func_menu_8002ECE8(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        D_global_asm_80744548[i].score = func_global_asm_8060C6B8(0x19, 0, i, 0);
        D_global_asm_80744548[i].initials[0] = func_global_asm_8060C6B8(0x16, 0, i, 0);
        D_global_asm_80744548[i].initials[1] = func_global_asm_8060C6B8(0x17, 0, i, 0);
        D_global_asm_80744548[i].initials[2] = func_global_asm_8060C6B8(0x18, 0, i, 0);
        D_global_asm_80744548[i].pad = 0;
        D_global_asm_80744568[i].score = func_global_asm_8060C6B8(0x1D, 0, i, 0);
        D_global_asm_80744568[i].initials[0] = func_global_asm_8060C6B8(0x1A, 0, i, 0);
        D_global_asm_80744568[i].initials[1] = func_global_asm_8060C6B8(0x1B, 0, i, 0);
        D_global_asm_80744568[i].initials[2] = func_global_asm_8060C6B8(0x1C, 0, i, 0);
        D_global_asm_80744568[i].pad = 0;
    }
}

void func_menu_8002EE18(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        func_global_asm_8060C648(0x19, 0, i, 0, D_global_asm_80744548[i].score);
        func_global_asm_8060C648(0x16, 0, i, 0, D_global_asm_80744548[i].initials[0]);
        func_global_asm_8060C648(0x17, 0, i, 0, D_global_asm_80744548[i].initials[1]);
        func_global_asm_8060C648(0x18, 0, i, 0, D_global_asm_80744548[i].initials[2]);
        func_global_asm_8060C648(0x1D, 0, i, 0, D_global_asm_80744568[i].score);
        func_global_asm_8060C648(0x1A, 0, i, 0, D_global_asm_80744568[i].initials[0]);
        func_global_asm_8060C648(0x1B, 0, i, 0, D_global_asm_80744568[i].initials[1]);
        func_global_asm_8060C648(0x1C, 0, i, 0, D_global_asm_80744568[i].initials[2]);
    }
    func_global_asm_8060DEA8();
}

#if 1 // NMDRAFT func_menu_8002EF68
#pragma GLOBAL_ASM("asm/nonmatchings/menu/code_3E10/func_menu_8002EF68.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_menu_8002EF68(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *sp2C;
    MysteryMenuWarpStruct *temp_v0_38;
    Struct80757044 *var_a2_15;
    s32 var_v0_84;
    s8 var_v1_79;
    u8 *temp_v1_113;
    u8 temp_a0_114;
    u8 temp_a0_140;

    sp2C = arg0->AAD_as_array[0];
    if (D_menu_800339A8 == 0) {
        var_a2_15 = D_global_asm_80744548;
    } else {
        var_a2_15 = D_global_asm_80744568;
    }
    if (sp2C->unk0 == 0.0f) {
        if (D_menu_80033F60 < 0) {
            if (arg1 & 1) {
                temp_v0_38 = &D_menu_800339B8[D_menu_800339A8];
                func_global_asm_807126B0((enum map_e) temp_v0_38->map, 0, (s32) temp_v0_38->kong, 3, 3, 1, 3);
                D_global_asm_80744514 = D_menu_800339A8 + 6;
            }
            if (arg1 & 2) {
                playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                sp2C->unk16 = 0;
                sp2C->unk13 = 0xA;
            }
        } else {
            if (arg1 & 0xC) {
                var_v1_79 = D_menu_800339C0 + 1;
            } else {
                var_v1_79 = 0;
            }
            var_v0_84 = 0;
            if ((var_v1_79 == 1) || (D_menu_800339C0 = var_v1_79, ((var_v1_79 < 0x10) == 0))) {
                D_menu_800339C0 = var_v1_79;
                var_v0_84 = arg1;
                if (var_v1_79 >= 0x10) {
                    D_menu_800339C0 = 0xF;
                    if (!(object_timer & 1)) {
                        var_v0_84 = 0;
                    }
                }
            }
            temp_v1_113 = &var_a2_15[D_menu_80033F60].initials[D_menu_80033F61];
            if (var_v0_84 & 4) {
                temp_a0_114 = *temp_v1_113;
                switch (temp_a0_114) {              /* switch 1; irregular */
                default:                            /* switch 1 */
                    *temp_v1_113 = temp_a0_114 - 1;
                    break;
                case 0x20:                          /* switch 1 */
                    *temp_v1_113 = 0x2E;
                    break;
                case 0x2E:                          /* switch 1 */
                    *temp_v1_113 = 0x5A;
                    break;
                case 0x41:                          /* switch 1 */
                    *temp_v1_113 = 0x20;
                    break;
                }
            } else if (var_v0_84 & 8) {
                temp_a0_140 = *temp_v1_113;
                switch (temp_a0_140) {              /* switch 2; irregular */
                default:                            /* switch 2 */
                    *temp_v1_113 = temp_a0_140 + 1;
                    break;
                case 0x20:                          /* switch 2 */
                    *temp_v1_113 = 0x41;
                    break;
                case 0x2E:                          /* switch 2 */
                    *temp_v1_113 = 0x20;
                    break;
                case 0x5A:                          /* switch 2 */
                    *temp_v1_113 = 0x2E;
                    break;
                }
            }
            if (arg1 & 1) {
                D_menu_80033F61 += 1;
                if (D_menu_80033F61 == 3) {
                    D_menu_80033F60 = -1;
                    func_menu_80030894(sp2C, &D_global_asm_80720CF0, 0x122, 0xD2, 0.75f, 2U, 0);
                    func_menu_80030894(sp2C, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2U, 0);
                    func_menu_8002EE18();
                }
            } else if ((arg1 & 2) && (D_menu_80033F61 > 0)) {
                D_menu_80033F61 -= 1;
            }
        }
    }
    func_menu_8002FC1C(arg0, sp2C, 1);
}
#endif

extern s8 D_menu_80033F60;
extern s8 D_menu_80033F61;

/*
void func_menu_8002EF68(Actor *arg0, s32 arg1) {
    MenuAdditionalActorData *MaaD;
    Struct80757044 *var_a2;
    s32 var_v0;
    s8 var_v1;
    u8 *temp_v1;

    MaaD = arg0->MaaD;
    if (D_menu_800339A8 == 0) {
        var_a2 = D_global_asm_80744548;
    } else {
        var_a2 = D_global_asm_80744568;
    }
    if (MaaD->unk0 == 0.0f) {
        if (D_menu_80033F60 < 0) {
            if (arg1 & 1) {
                func_global_asm_807126B0(D_menu_800339B8[D_menu_800339A8].map, 0, D_menu_800339B8[D_menu_800339A8].kong, 3, 3, 1, 3);
                D_global_asm_80744514 = D_menu_800339A8 + 6;
            }
            if (arg1 & 2) {
                playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                MaaD->unk16 = 0;
                MaaD->unk13 = 0xA;
            }
        } else {
            var_v1 = arg1 & 0xC ? D_menu_800339C0 + 1 : 0;
            var_v0 = 0;
            if ((var_v1 == 1) || (var_v1 > 0xF)) {
                D_menu_800339C0 = var_v1;
                var_v0 = arg1;
                if (var_v1 > 0xF) {
                    D_menu_800339C0 = 0xF;
                    if ((object_timer & 1) == 0) {
                        var_v0 = 0;
                    }
                }
            }
            temp_v1 = &var_a2[D_menu_80033F60].initials[D_menu_80033F61];
            if (var_v0 & 4) {
                switch (*temp_v1) {
                default:
                    *temp_v1 = *temp_v1 - 1;
                    break;
                case ' ':
                    *temp_v1 = '.';
                    break;
                case '.':
                    *temp_v1 = 'Z';
                    break;
                case 'A':
                    *temp_v1 = ' ';
                    break;
                }
            } else if (var_v0 & 8) {
                switch (*temp_v1) {
                default:
                    *temp_v1 = *temp_v1 + 1;
                    break;
                case ' ':
                    *temp_v1 = 'A';
                    break;
                case '.':
                    *temp_v1 = ' ';
                    break;
                case 'Z':
                    *temp_v1 = '.';
                    break;
                }
            }
            if (arg1 & 1) {
                if (++D_menu_80033F61 == 3) {
                    D_menu_80033F60 = -1;
                    func_menu_80030894(MaaD, &D_global_asm_80720CF0, 0x122, 0xD2, 0.75f, 2U, 0);
                    func_menu_80030894(MaaD, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2U, 0);
                    func_menu_8002EE18();
                }
            } else if ((arg1 & 2) && (D_menu_80033F61 > 0)) {
                D_menu_80033F61--;
            }
        }
    }
    func_menu_8002FC1C(arg0, MaaD, 1);
}
*/

extern s16 D_global_asm_80744518;

Gfx *func_menu_8002F284(Actor *arg0, Gfx *dl) {
    MenuAdditionalActorData *temp_s0;
    f32 sp140;
    f32 sp13C;
    s16 new_var;
    s16 var_s2;
    s16 var_s3;
    s16 temp_f16;
    Struct80757044 *sp130;    
    s8 sp68[0xC8];
    s16 temp_s6;


    temp_s0 = arg0->MaaD;
    global_properties_bitfield &= ~0x10;
    func_menu_800317E8(temp_s0, 160.0f, 20.0f, &sp140, &sp13C, 2, 0, 1.0f);
    dl = printStyledText(dl, 1, 0x280, sp13C * 4.0, (u8 *) label_string_pointer_array[95 + D_menu_800339A8], 0x81);
    func_menu_800317E8(temp_s0, 160.0f, 205.0f, &sp140, &sp13C, 2, 0, 1.0f);
    var_s3 = sp13C * 4.0;

    var_s2 = 0;
    if (D_menu_80033F60 >= 0) {
        _sprintf(sp68, "%s", label_string_pointer_array[99]);
        var_s2 = 1;
    } else if (D_menu_80033F60 == (-2)) {
        _sprintf(sp68, "%s %d.", label_string_pointer_array[100], D_global_asm_80744518);
        var_s2 = 1;
    }
    if (var_s2) {
        dl = printText(dl, 0x280, var_s3, 0.6f, sp68);
    }
    func_menu_800317E8(temp_s0, 20.0f, 120.0f, &sp140, &sp13C, 2, 0, 2.0f);
    var_s3 = 0xC8;
    temp_f16 = sp140 * 4.0f;

    if (!D_menu_800339A8) {
        sp130 = D_global_asm_80744548;
    } else {
        sp130 = D_global_asm_80744568;
    }
    temp_s6 = temp_f16 + 0x118;
    new_var = 0x3E8 - temp_f16;
    for (var_s2 = 0; var_s2 < 5; var_s2++) {
        _sprintf(sp68, "%d.", var_s2 + 1);
        dl = printStyledText(dl, 1, temp_f16 + 0x50, var_s3, sp68, 1);
        _sprintf(sp68, "%c %c %c", sp130[var_s2].initials[0], sp130[var_s2].initials[1], sp130[var_s2].initials[2]);
        dl = printStyledText(dl, 0x81, temp_s6, var_s3, sp68, 1);
        _sprintf(sp68, "%d", sp130[var_s2].score);
        dl = printStyledText(dl, 0x81, new_var, var_s3, sp68, 1);
        if ((var_s2 == D_menu_80033F60) && ((object_timer % 32) < 20)) {
            dl = printStyledText(dl, 0x81, temp_s6, var_s3 + 0x34, D_menu_800339AC[D_menu_80033F61], 1);
        }
        var_s3 += 0x6C;
    }

    return dl;
}


void func_menu_8002F6C8(Actor *arg0, s32 arg1) {
    PlayerAdditionalActorData* PaaD = arg0->PaaD; // TODO: Might be MaaD

    if (D_menu_80033F60 == -1) {
        func_menu_80030894(PaaD, &D_global_asm_80720CF0, 0x122, 0xD2, 0.75f, 2, 0);
        func_menu_80030894(PaaD, &D_global_asm_80720D14, 0x23, 0xD2, 0.75f, 2, 0);
    }
}

extern s8 D_menu_800339A8;
extern s16 D_global_asm_80744518;

void func_menu_8002F75C(void) {
    Struct80757044 *var_v0;
    s32 var_a2;
    s32 i;

    if (D_menu_800339A8 == 0) {
        var_v0 = D_global_asm_80744548;
    } else {
        var_v0 = D_global_asm_80744568;
    }

    for (i = 0; i < 5; i++) {
        if (D_global_asm_80744518 >= var_v0[i].score) {
            for (var_a2 = 4; var_a2 > i; var_a2--) {\
                var_v0[var_a2].score = var_v0[var_a2 - 1].score;\
                var_v0[var_a2].initials[0] = var_v0[var_a2 - 1].initials[0];\
                var_v0[var_a2].initials[1] = var_v0[var_a2 - 1].initials[1];\
                var_v0[var_a2].initials[2] = var_v0[var_a2 - 1].initials[2];
            }

            var_v0[i].score = D_global_asm_80744518;
            var_v0[i].initials[0] = '.';
            var_v0[i].initials[1] = '.';
            var_v0[i].initials[2] = '.';
            D_menu_80033F60 = i;
            D_menu_80033F61 = 0;
            return;
        }
    }

    D_menu_80033F60 = -1;
}

void func_menu_8002F8EC(void) {
    character_change_array->look_at_eye_x = gPlayerPointer->x_position;
    character_change_array->look_at_eye_y = gPlayerPointer->y_position + 13.1f;
    character_change_array->look_at_eye_z = gPlayerPointer->z_position - 50.0f;
    character_change_array->look_at_at_x = gPlayerPointer->x_position;
    character_change_array->look_at_at_y = character_change_array->look_at_eye_y;
    character_change_array->look_at_at_z = gPlayerPointer->z_position - 100.0f;
}

#if !defined(NONMATCHING) || defined(NMOFF_func_menu_8002F980)
#pragma GLOBAL_ASM("asm/nonmatchings/menu/code_3E10/func_menu_8002F980.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
Gfx *func_menu_8002F980(Gfx *arg0, MenuAdditionalActorData *arg1, s8 **arg2, s8 arg3, u32 *arg4, s32 arg5, f32 *arg6, f32 arg7, s32 arg8) {
    u32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    Gfx *var_v0_102;
    f32 temp_f2_8;
    f32 var_f0_36;
    f32 var_f0_51;
    s32 temp_f10_81;
    s8 var_v1_12;

    temp_f2_8 = arg1->unk4;
    var_v1_12 = arg1->unk17;
    if (temp_f2_8 != 0.0f) {
        if (temp_f2_8 > 0.5f) {
            var_v1_12 += 1;
        }
        if (var_v1_12 >= arg3) {
            var_v1_12 = 0;
        }
    }
    var_f0_36 = temp_f2_8 - 0.5f;
    if (var_f0_36 < 0.0f) {
        var_f0_36 = -var_f0_36;
    }
    var_f0_51 = (0.5f - var_f0_36) * 800.0f;
    if (menu_rotation_speed < 0.0f) {
        var_f0_51 = -var_f0_51;
    }
    sp44 = (u32) var_v1_12;
    sp40 = var_f0_51;
    func_menu_800317E8(arg1, (f32) ((f64) var_f0_51 + 160.0), arg7, &sp3C, &sp38, 2, 0, 2.0f);
    temp_f10_81 = (s32) (sp38 * 4.0f);
    if ((s16) arg8 & (1 << sp44)) {
        var_v0_102 = printStyledText(arg0, (s16) arg5, (s16) (s32) (sp3C * 4.0f), (s16) temp_f10_81, (u8 *) arg2[sp44], 0x81U);
    } else {
        var_v0_102 = printStyledText(arg0, (s16) arg5, (s16) (s32) (sp3C * 4.0f), (s16) temp_f10_81, (u8 *) D_menu_800339C4, 0x81U);
    }
    *arg6 = sp40;
    *arg4 = sp44;
    return var_v0_102;
}
#endif

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    s8 unk17;
} Struct8002F980_arg1;

/*
// TODO: Progress made, kinda fiddly
s32 func_menu_8002F980(Gfx *arg0, Struct8002F980_arg1 *arg1, s32 *arg2, s32 arg3, s32 *arg4, s16 arg5, f32 *arg6, f32 arg7, s16 arg8) {
    s32 var_v1;
    f32 var_f0;
    f32 sp3C;
    f32 sp38;

    var_v1 = arg1->unk17;
    if (arg1->unk4 != 0.0f) {
        if (arg1->unk4 > 0.5f) {
            var_v1++;
        }
        if (var_v1 >= arg3) {
            var_v1 = 0;
        }
    }
    var_f0 = arg1->unk4 - 0.5f;
    if (var_f0 < 0.0f) {
        var_f0 = -var_f0;
    }
    var_f0 = (0.5f - var_f0) * 800.0f;
    if (menu_rotation_speed < 0.0f) {
        var_f0 = -var_f0;
    }
    // func_menu_800317E8(0.0f, 0.5f, arg1, var_f0 + 160.0, arg7, &sp3C, &sp38, 2, 0, 2.0f);
    func_menu_800317E8(arg1, var_f0 + 160.0, arg7, &sp3C, &sp38, 2, 0, 2.0f);
    if (arg8 & (1 << var_v1)) {
        arg0 = printStyledText(arg0, arg5, sp3C * 4.0f, sp38 * 4.0f, arg2[var_v1], 0x81);
    } else {
        arg0 = printStyledText(arg0, arg5, sp3C * 4.0f, sp38 * 4.0f, &D_menu_800339C4, 0x81);
    }
    *arg6 = var_f0;
    *arg4 = var_v1;
    return arg0;
}
*/

// TODO: Also used in arcade?
extern f32 D_menu_80033F68[];
extern f32 D_menu_80033F80[];
extern f32 D_menu_80033F98[];

Gfx *func_menu_8002FB88(Gfx *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    arg1 &= 0x7F;
    arg2 *= 4.0f;
    arg3 *= 4.0f;
    D_menu_80033F68[arg1] = arg2 - 32.0;
    D_menu_80033F80[arg1] = arg3 - 100.0;
    D_menu_80033F98[arg1] = arg4 * 1.333;
    return arg0;
}

void func_menu_8002FC1C(Actor *arg0, MenuAdditionalActorData *MaaD, s32 arg2) {
    if (MaaD->unk16 == 0) {
        MaaD->unk0 += 0.13f;
        if (1.3f < MaaD->unk0) {
            MaaD->unk0 = 1.0f;
            MaaD->unk12 = MaaD->unk13;
            MaaD->unk16 = -1;
            func_menu_80030340(arg0, 0, NULL, 0);
            playSound(0x2C9, 0x7FFF, 63.0f, 1.25f, 0, 0);
        }
    } else {
        if (MaaD->unk0 > 0.0f) {
            MaaD->unk0 -= 0.2f;
            if (MaaD->unk0 < 0.0f) {
                MaaD->unk0 = 0.0f;
                if (arg2 != 0) {
                    playSound(0x3C, 0x61A8, 63.0f, 1.0f, 0, 0);
                    D_menu_80033F50 = 3;
                }
            }
        }
    }
}

void func_menu_8002FD38(MenuAdditionalActorData *MaaD, s32 arg1, s32 arg2) {
    if (arg2 & 4) {
        playSound(0x2C9, 0x7FFF, 63.0f, 1.25f, 0, 0);
        menu_rotation_speed = -0.1f;
        MaaD->unk17--;
        MaaD->unk4 = 1.0f;
        if (MaaD->unk17 < 0) {
            MaaD->unk17 += arg1;
        }
        menu_selection_available = 0;
    } else if (arg2 & 8) {
        playSound(0x2C9, 0x7FFF, 63.0f, 1.25f, 0, 0);
        menu_rotation_speed = 0.1f;
        menu_selection_available = 0;
    }
}

void func_menu_8002FE08(MenuAdditionalActorData *MaaD, s32 arg1) {
    if (menu_rotation_speed > 0.0f) {
        MaaD->unk4 += menu_rotation_speed;
        if (MaaD->unk4 >= 1.0f) {
            MaaD->unk4 = 0.0f;
            MaaD->unk17++;
            if (MaaD->unk17 >= arg1) {
                MaaD->unk17 -= arg1;
            }
            menu_rotation_speed = 0.0f;
        }
    } else if (menu_rotation_speed < 0.0f) {
        MaaD->unk4 += menu_rotation_speed;
        if (MaaD->unk4 <= 0.0f) {
            menu_rotation_speed = 0.0f;
            MaaD->unk4 = 0.0f;
        }
    }
}

extern s8 D_menu_80033F30;
extern void *D_menu_80033F34;

extern s8 D_menu_800339A8;
extern s8 D_menu_80033F50;
extern s8 D_menu_80033F60;

// Main Menu Controller Code
void func_menu_8002FEBC(void) {
    MenuAdditionalActorData *MaaD;
    PlayerAdditionalActorData *PaaD;
    s32 i;

    MaaD = gCurrentActorPointer->MaaD;
    PaaD = gPlayerPointer->PaaD;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        global_properties_bitfield |= 0x10;
        func_menu_800324CC();
        func_menu_8002ECE8();
        if (D_global_asm_80744514 == 0) {
            for (i = 0; i < 0xD; i++) D_8076A0D0[i] = 0;
        } else {
            gPlayerPointer->x_position = 700.0f;
            gPlayerPointer->y_position = 0.0f;
            gPlayerPointer->z_position = 70.0f;
        }
        D_menu_80033F50 = 0;
        D_menu_80033738 = 0;
        D_menu_80033F60 = -1;
        dk_screen_transition_height = 0.0f;
        spawnActor(ACTOR_BARREL_MAIN_MENU, 0xD7);
        MaaD = MaaD;
        gLastSpawnedActor->x_position = gPlayerPointer->x_position;
        gLastSpawnedActor->y_position = gPlayerPointer->y_position;
        gLastSpawnedActor->z_position = gPlayerPointer->z_position;
        gLastSpawnedActor->y_rotation = gPlayerPointer->y_rotation;
        if (D_global_asm_80744514) {
            D_menu_80033738 = 0x15;
            gPlayerPointer->control_state = 0x85;
            gPlayerPointer->control_state_progress = 0;
            playActorAnimation(gPlayerPointer, 0x347);
            gPlayerPointer->control_state_progress = 6;
            func_global_asm_8061B650(D_global_asm_807F5D10);
            menu_icon_transition_scale = 1.0f;
            PaaD->unk23C = 0x50;
        }
        switch (D_global_asm_80744514) {
            case 1:
                MaaD->unk12 = 1;
                break;
            case 2:
                MaaD->unk12 = 0xB;
                break;
            case 3:
            case 4:
            case 5:
                MaaD->unk12 = 0xA;
                break;
            case 6:
            case 7:
                MaaD->unk12 = 0xC;
                D_menu_800339A8 = D_global_asm_80744514 - 6;
                func_menu_8002F75C();
                break;
            default:
                playActorAnimation(gLastSpawnedActor, 0x349);
                gPlayerPointer->control_state = 0x86;
                gPlayerPointer->control_state_progress = 0;
                MaaD->unk12 = 0;
                break;
        }
        gPlayerPointer->animation_state->scale[0] *= 0.8;
        gPlayerPointer->animation_state->scale[1] *= 0.8;
        gPlayerPointer->animation_state->scale[2] *= 0.8;
        MaaD->unk17 = 0;
        MaaD->unkC = 0;
        MaaD->unkE = 0;
        MaaD->unk16 = 1;
        MaaD->unk10 = 0;
        MaaD->unk0 = 1.0f;
        MaaD->unk4 = 0.0f;
        D_menu_80033F34 = malloc(0x80);
        D_menu_80033F30 = 0;
        func_menu_80030340(gCurrentActorPointer, 0, NULL, 0);
        D_global_asm_80744514 = 0;
        func_global_asm_8060AA58(0xFF);
        func_global_asm_8060CB9C();
    }
    func_menu_80030340(gCurrentActorPointer, 2, NULL, 0);
    addActorToTextOverlayRenderArray(func_menu_80030258, gCurrentActorPointer, 3U);
}

void func_menu_80030250(void) {

}

Gfx *func_menu_80030258(Gfx *dl, Actor *arg1) {
    gDPPipeSync(dl++);
    gSPDisplayList(dl++, &D_1000118);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gSPMatrix(dl++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    return func_menu_80030340(arg1, 1, dl, 0);
}

extern s8 D_8076A0D0[];

typedef struct {
    u8 unk0[0xC - 0x0];
    s16 unkC; // Used
    s16 unkE; // Used
    u8 unk10;
    u8 unk11;
    s8 unk12; // Used
    u8 unk13;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    s8 unk17; // Used
} AAD_80030340;

Gfx *func_menu_80030340(Actor *actor, s32 arg1, Gfx *dl, s32 arg3) {
    AAD_80030340 *aaD;
    u32 sp18;
    u16 temp_v0;

    aaD = actor->additional_actor_data;
    sp18 = 0;
    if (character_change_array->new_controller_inputs->button & A_BUTTON) {
        sp18 = 1;
    }
    if (character_change_array->new_controller_inputs->button & B_BUTTON) {
        sp18 |= 2;
    }
    if (character_change_array->new_controller_inputs->button & U_CBUTTONS) {
        sp18 |= 0x40;
    }
    if (character_change_array->new_controller_inputs->button & D_CBUTTONS) {
        sp18 |= 0x80;
    }
    if (character_change_array->new_controller_inputs->button & Z_TRIG) {
        sp18 |= 0x100;
    }
    if (D_global_asm_807ECDEC->stick_x < -40) {
        sp18 |= 4;
    } else if (D_global_asm_807ECDEC->stick_x >= 41) {
        sp18 |= 8;
    }
    if (D_global_asm_807ECDEC->stick_y < -40) {
        sp18 |= 0x20;
    } else if (D_global_asm_807ECDEC->stick_y >= 41) {
        sp18 |= 0x10;
    }
    switch (arg1) {
        case 0:
            D_menu_80033F38 = 1;
            menu_rotation_speed = 0.0f;
            menu_selection_speed = 0.0f;
            menu_icon_transition_scale = 0.0f;
            global_properties_bitfield &= 0xFFFEFFFF;
            aaD->unkC = 0;
            aaD->unkE = 0;
            is_in_submenu = 1;
            break;
        case 1:
            break;
        case 2:
            D_8076A0D0[aaD->unk12] = aaD->unk17;
            func_global_asm_80659670(1.0f, 1.0f, 1.0f, 0);
            break;
    }
    switch (aaD->unk12) {
        case 0:
            if (arg1 == 1) {
                func_menu_80027F34(actor, dl);
                return;
            }
            if (arg1 == 2) {
                func_menu_80027E60(actor, sp18);
            } else {
                func_menu_80027F40(actor, arg3);
            }
            break;
        case 1:
            if (arg1 == 1) {
                func_menu_800286C8(actor, dl);
                return;
            }
            if (arg1 == 2) {
                func_menu_80027FAC(actor, sp18);
            } else {
                func_menu_80028834(actor, arg3);
            }
            break;
        case 2:
            if (arg1 == 1) {
                func_menu_80028D3C(actor, dl);
                return;
            }
            if (arg1 == 2) {
                func_menu_80028C20(actor, sp18);
            } else {
                func_menu_80028EA8(actor, arg3);
            }
            break;
        case 3:
            if (arg1 == 1) {
                func_menu_800291CC(actor, dl);
                return;
            }
            if (arg1 == 2) {
                func_menu_80029114(actor, sp18);
            } else {
                func_menu_800297B8(actor, arg3);
            }
            break;
        case 4:
            if (arg1 == 1) {
                func_menu_80029BB4(actor, dl);
                return;
            }
            if (arg1 == 2) {
                func_menu_80029AAC(actor, sp18);
            } else {
                func_menu_80029D30(actor, arg3);
            }
            break;
        case 5:
            if (arg1 == 1) {
                func_menu_8002A088(actor, dl);
                return;
            }
            if (arg1 == 2) {
                func_menu_80029EF8(actor, sp18);
            } else {
                func_menu_8002A36C(actor, arg3);
            }
            break;
        case 6:
            if (arg1 == 1) {
                func_menu_8002A638(actor, dl);
                return;
            }
            if (arg1 == 2) {
                func_menu_8002A468(actor, sp18);
            } else {
                func_menu_8002AB80(actor, arg3);
            }
            break;
        case 7:
            if (arg1 == 1) {
                func_menu_8002B708(actor, dl);
                return;
            }
            if (arg1 == 2) {
                func_menu_8002ADC8(actor, sp18);
            } else {
                func_menu_8002C0C8(actor, arg3);
            }
            break;
        case 11:
            if (arg1 == 1) {
                func_menu_8002C634(actor, dl);
                return;
            }
            if (arg1 == 2) {
                func_menu_8002C584(actor, sp18);
            } else {
                func_menu_8002C91C(actor, arg3);
            }
            break;
        case 8:
            if (arg1 == 1) {
                func_menu_8002D520(actor, dl);
                return;
            }
            if (arg1 == 2) {
                func_menu_8002CFA4(actor, sp18);
            } else {
                func_menu_8002D7EC(actor, arg3);
            }
            break;
        case 9:
            if (arg1 == 1) {
                func_menu_8002DBDC(actor, dl);
                return;
            }
            if (arg1 == 2) {
                func_menu_8002D8AC(actor, sp18);
            } else {
                func_menu_8002DEE8(actor, arg3);
            }
            break;
        case 10:
            if (arg1 == 1) {
                func_menu_8002E420(actor, dl);
                return;
            }
            if (arg1 == 2) {
                func_menu_8002DFA8(actor, sp18);
            } else {
                func_menu_8002E8B8(actor, arg3);
            }
            break;
        case 12:
            if (arg1 == 1) {
                func_menu_8002F284(actor, dl);
                return;
            }
            if (arg1 == 2) {
                func_menu_8002EF68(actor, sp18);
            } else {
                func_menu_8002F6C8(actor, arg3);
            }
            break;
        default:
            break;
    }
    if (D_menu_80033F50 > 0) {
        D_menu_80033F50--;
    }
    D_menu_80033670 = sp18;
    return dl;
}

extern int func_menu_80030C14(); // TODO: Signature

typedef struct {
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
} Struct80717D84_80030894;

void func_menu_80030894(MenuAdditionalActorData *arg0, void *sprite, s32 x, s32 y, f32 scale, u8 arg5, s32 arg6) {
    Struct80717D84 *sp3C;
    Struct80717D84_80030894 *temp_v0;
    f32 dX;
    f32 dY;
    f32 d;
    f32 temp_f2;

    func_global_asm_80714998(arg5);
    func_global_asm_8071495C();
    func_global_asm_807149FC(-1);
    func_global_asm_80714950((s32)arg0);
    func_global_asm_8071498C(func_menu_80030C14);
    func_global_asm_80714A28(1);
    sp3C = drawSpriteAtPosition(sprite, scale, x, y, -10.0f);
    temp_v0 = malloc(sizeof(Struct80717D84_80030894));
    sp3C->unk384 = temp_v0;
    temp_v0->unk0 = arg6;
    temp_v0->unk4 = arg0->unk15;
    temp_v0->unk8 = sp3C->unk340;
    temp_v0->unkC = sp3C->unk344;
    switch (arg6) {
        case 14:
            sp3C->unk360 = -sp3C->unk360;
            // fallthrough
        case 0:
        case 1:
        case 11:
        case 12:
        case 13:
        case 16:
        case 17:
        case 19:
            dX = 640.0f - temp_v0->unk8;
            dY = 480.0f - temp_v0->unkC;
            d = sqrtf(SQ(dX) + SQ(dY));
            temp_f2 = 1040.0f - d;
            temp_v0->unk10 = -(dX / d) * temp_f2;
            temp_v0->unk14 = -(dY / d) * temp_f2;
            temp_v0->unk18 = sp3C->unk360;
            break;
        case 2:
        case 3:
        case 10:
            temp_v0->unk8 = x;
            temp_v0->unk10 = scale;
            temp_v0->unk14 = 0.0f;
            break;
        case 15:
            temp_v0->unk8 = x;
            break;
        default:
            temp_v0->unk10 = scale;
            temp_v0->unk14 = 0.0f;
            break;
    }
    if (D_menu_80033F38 == 0) {
        sp3C->unk36A = 0x80;
        sp3C->unk36B = 0x80;
        sp3C->unk36C = 0x80;
    }
    D_menu_80033F38 = 1;
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} Struct80030A90_malloc;

void func_menu_80030A90(Struct80717D84 *arg0, s32 arg1) {
    s32 temp;
    s16 sp72;
    float sp30[4][4];
    Struct80030A90_malloc *var_v0;

    if (arg0->unk384 == NULL) {
        arg0->unk384 = malloc(0x10);
        var_v0 = arg0->unk384;
        sp72 = func_global_asm_806119A0() * 0x10;
        var_v0->unk0 = func_global_asm_80612794(sp72) * 60.0f;
        var_v0->unk4 = func_global_asm_80612790(sp72) * 60.0f;
        var_v0->unk8 = func_global_asm_806119FC() * 3.141f;
        arg0->unk340 += (var_v0->unk0 * 3.0f);
        arg0->unk344 += (var_v0->unk4 * 3.0f);
        if (var_v0->unk0 > 0.0f) {
            var_v0->unkC = 0.3f;
        } else {
            var_v0->unkC = -0.3f;
        }
    }
    var_v0 = arg0->unk384;
    arg0->unk340 += var_v0->unk0;
    arg0->unk344 += var_v0->unk4;
    var_v0->unk8 += var_v0->unkC;
    guRotateF(sp30, var_v0->unk8, 0, 0, 1.0f);
    guMtxF2L(sp30, &arg0->unk128[0][D_global_asm_807444FC]);
}

// Jumptable
#if 1 // NMDRAFT func_menu_80030C14
#pragma GLOBAL_ASM("asm/nonmatchings/menu/code_3E10/func_menu_80030C14.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_menu_8003155C(M2C_UNK, MenuAdditionalActorData *, s32, void *, void *, f32 *, s16 *, s16 *); /* extern */

void func_menu_80030C14(void *arg0, s8 *arg1) {
    MenuAdditionalActorData *sp74;
    void *sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    s32 sp50;
    s32 sp4C;
    s16 sp4A;
    s16 sp48;
    s32 sp3C;
    s32 sp34;
    MenuAdditionalActorData *temp_t6_54;
    f32 *temp_a0_637;
    f32 *temp_a2_638;
    f32 *temp_v1_635;
    f32 temp_f0_66;
    f32 temp_f2_578;
    f32 var_f2_209;
    f32 var_f2_333;
    f32 var_f2_74;
    rgba *temp_v0_655;
    s16 temp_a1_555;
    s32 temp_f16_627;
    s32 temp_f18_81;
    s32 temp_f6_540;
    s32 temp_f6_68;
    s32 temp_v1_116;
    s8 temp_v0_253;
    void *temp_v1_57;

    temp_t6_54 = M2C_FIELD(arg0, MenuAdditionalActorData **, 0x35C);
    sp74 = temp_t6_54;
    temp_v1_57 = M2C_FIELD(arg0, void **, 0x384);
    if (temp_v1_57 != NULL) {
        temp_f0_66 = temp_t6_54->unk0;
        temp_f6_68 = (s32) M2C_FIELD(temp_v1_57, f32 *, 0);
        var_f2_74 = temp_f0_66;
        temp_f18_81 = (s32) ((f64) M2C_FIELD((temp_t6_54 + ((s32) M2C_FIELD(temp_v1_57, f32 *, 4) * 2)), s16 *, 0xC) * 4.0);
        switch (temp_f6_68) {                       /* switch 1 */
        case 6:                                     /* switch 1 */
        case 7:                                     /* switch 1 */
        case 18:                                    /* switch 1 */
            sp6C = var_f2_74;
            sp70 = temp_v1_57;
            sp34 = temp_f6_68;
            var_f2_74 = sp6C;
            temp_v1_116 = func_menu_8003155C(0, sp74, (s32) M2C_FIELD(temp_v1_57, f32 *, 8) >> 2, arg0 + 0x340, arg0 + 0x344, &sp64, &sp4A, &sp48);
            M2C_FIELD(arg0, f32 *, 0x360) = (f32) (M2C_FIELD(sp70, f32 *, 0x10) * sp64 * 4.0f);
            M2C_FIELD(arg0, f32 *, 0x364) = (f32) M2C_FIELD(arg0, f32 *, 0x360);
            if (sp34 == 7) {
                sp50 = temp_v1_116;
                M2C_FIELD(arg0, f32 *, 0x344) = (f32) (M2C_FIELD(arg0, f32 *, 0x344) + (func_global_asm_80612794((s16) ((object_timer * 0x78) & 0xFFF)) * 10.0f));
            }
            if (sp34 == 0x12) {
                M2C_FIELD(arg0, u8 *, 0x36A) = (u8) sp4A;
                M2C_FIELD(arg0, u8 *, 0x36B) = (u8) sp4A;
                M2C_FIELD(arg0, u8 *, 0x36C) = (u8) sp4A;
                M2C_FIELD(arg0, s8 *, 0x36D) = (s8) sp48;
                M2C_FIELD(arg0, s16 *, 0x38E) = (s16) character_change_array->unk270[0];
                M2C_FIELD(arg0, s16 *, 0x392) = (s16) character_change_array->unk270[2];
                if ((f64) M2C_FIELD(arg0, f32 *, 0x344) < 360.0) {
                    if ((f64) M2C_FIELD(arg0, f32 *, 0x340) < 640.0) {
                        M2C_FIELD(arg0, s16 *, 0x392) = 0x78;
                    } else {
                        M2C_FIELD(arg0, s16 *, 0x38E) = 0xC8;
                    }
                }
                if (((f64) menu_icon_transition_scale != 0.0) && (temp_v1_116 == 0)) {
                    M2C_FIELD(arg0, s16 *, 0x392) = 0;
                }
            }
            break;
        case 4:                                     /* switch 1 */
        case 5:                                     /* switch 1 */
        case 8:                                     /* switch 1 */
            var_f2_209 = (f32) (1.0 - (f64) temp_f0_66);
            if (var_f2_209 < 0.0f) {
                var_f2_209 = 0.0f;
            }
            if (var_f2_209 > 1.0f) {
                var_f2_209 = 1.0f;
            }
            M2C_FIELD(arg0, s8 *, 0x36D) = (s8) (s32) (var_f2_209 * 255.0f);
            if (temp_f6_68 == 4) {
                M2C_FIELD(arg0, f32 *, 0x360) = (f32) ((f64) (M2C_FIELD(temp_v1_57, f32 *, 0x10) * var_f2_209) * 4.0);
                M2C_FIELD(arg0, f32 *, 0x364) = (f32) M2C_FIELD(arg0, f32 *, 0x360);
            }
            var_f2_74 = 0.0f;
            M2C_FIELD(arg0, f32 *, 0x344) = (f32) (M2C_FIELD(temp_v1_57, f32 *, 0xC) + (f32) temp_f18_81);
            if (temp_f6_68 == 8) {
                D_menu_80033FAC = 0;
                temp_v0_253 = D_global_asm_807ECDEC->stick_x;
                if (temp_v0_253 >= 0xB) {
                    M2C_FIELD(arg0, f32 *, 0x340) = (f32) (M2C_FIELD(arg0, f32 *, 0x340) + (f32) temp_v0_253);
                    if (M2C_FIELD(arg0, f32 *, 0x340) > 960.0f) {
                        M2C_FIELD(arg0, f32 *, 0x340) = 960.0f;
                        D_menu_80033FAC = 1;
                    }
                } else if (temp_v0_253 < -0xA) {
                    M2C_FIELD(arg0, f32 *, 0x340) = (f32) (M2C_FIELD(arg0, f32 *, 0x340) + (f32) temp_v0_253);
                    if (M2C_FIELD(arg0, f32 *, 0x340) < 320.0f) {
                        M2C_FIELD(arg0, f32 *, 0x340) = 320.0f;
                        D_menu_80033FAC = 1;
                    }
                } else {
                    M2C_FIELD(arg0, f32 *, 0x340) = (f32) ((((f64) M2C_FIELD(arg0, f32 *, 0x340) - 640.0) * 0.9) + 640.0);
                }
            } else {
                M2C_FIELD(arg0, f32 *, 0x340) = (f32) M2C_FIELD(temp_v1_57, f32 *, 8);
            }
            break;
        case 0:                                     /* switch 1 */
        case 1:                                     /* switch 1 */
        case 9:                                     /* switch 1 */
        case 11:                                    /* switch 1 */
        case 12:                                    /* switch 1 */
        case 13:                                    /* switch 1 */
        case 14:                                    /* switch 1 */
        case 16:                                    /* switch 1 */
        case 17:                                    /* switch 1 */
        case 19:                                    /* switch 1 */
            if ((temp_f6_68 != 0) && (temp_f6_68 != 0xB) && (temp_f6_68 != 0x13) && (temp_f6_68 != 0xD) && (temp_f6_68 != 0xE)) {
                var_f2_333 = (2.0f * ((var_f2_74 * 0.5f) + sp74->unk4)) - 1.0f;
                if (var_f2_333 < 0.0f) {
                    var_f2_333 = -var_f2_333;
                }
                var_f2_74 = 1.0f - var_f2_333;
                if (var_f2_74 < 0.0f) {
                    var_f2_74 = 0.0f;
                }
            }
            M2C_FIELD(arg0, f32 *, 0x340) = (f32) ((M2C_FIELD(temp_v1_57, f32 *, 0x10) * var_f2_74) + M2C_FIELD(temp_v1_57, f32 *, 8));
            M2C_FIELD(arg0, f32 *, 0x344) = (f32) ((M2C_FIELD(temp_v1_57, f32 *, 0x14) * var_f2_74) + M2C_FIELD(temp_v1_57, f32 *, 0xC) + (f32) temp_f18_81);
            if (temp_f6_68 == 9) {
                M2C_FIELD(arg0, f32 *, 0x344) = (f32) (D_menu_80033F4C - 140.0f);
            }
            if (temp_f6_68 == 0xC) {
                M2C_FIELD(arg0, f32 *, 0x344) = (f32) (M2C_FIELD(arg0, f32 *, 0x344) + (f32) D_menu_80033674);
            }
            if (temp_f6_68 == 0) {
                if (temp_f18_81 < -0x3BC) {
                    M2C_FIELD(arg0, f32 *, 0x364) = 0.0f;
                } else {
                    M2C_FIELD(arg0, f32 *, 0x364) = (f32) M2C_FIELD(arg0, f32 *, 0x360);
                }
            }
            if ((temp_f6_68 == 0xB) || (temp_f6_68 == 0x13)) {
                M2C_FIELD(arg0, f32 *, 0x344) = (f32) (M2C_FIELD(arg0, f32 *, 0x344) + 960.0f);
                if ((temp_f18_81 >= -3) || (temp_f18_81 < -0x77C)) {
                    M2C_FIELD(arg0, f32 *, 0x364) = 0.0f;
                } else {
                    M2C_FIELD(arg0, f32 *, 0x364) = (f32) M2C_FIELD(arg0, f32 *, 0x360);
                }
            }
            if (temp_f6_68 == 0xD) {
                M2C_FIELD(arg0, f32 *, 0x344) = (f32) (M2C_FIELD(arg0, f32 *, 0x344) + 1920.0f);
                if (temp_f18_81 >= -0x3C3) {
                    M2C_FIELD(arg0, f32 *, 0x364) = 0.0f;
                } else {
                    M2C_FIELD(arg0, f32 *, 0x364) = (f32) M2C_FIELD(arg0, f32 *, 0x360);
                }
            }
            if (temp_f6_68 == 0xE) {
                sp34 = temp_f6_68;
                sp6C = var_f2_74;
                M2C_FIELD(arg0, f32 *, 0x344) = (f32) (M2C_FIELD(arg0, f32 *, 0x344) + (func_global_asm_80612794((s16) ((object_timer * 0x78) & 0xFFF)) * 10.0f));
            }
            if ((temp_f6_68 == 0x13) && ((D_menu_80033FAD == 4) || (D_menu_80033FAD == 1) || (M2C_FIELD(&current_file_selection, s8 *, 0x32) == 1))) {
                M2C_FIELD(arg0, f32 *, 0x340) = -400.0f;
            }
            if ((temp_f6_68 == 0x10) && (sp74->unk17 >= 3)) {
                M2C_FIELD(arg0, f32 *, 0x340) = -400.0f;
            }
            if ((temp_f6_68 == 0x11) && (sp74->unk17 < 3)) {
                M2C_FIELD(arg0, f32 *, 0x340) = -400.0f;
            }
            break;
        case 2:                                     /* switch 1 */
        case 3:                                     /* switch 1 */
        case 10:                                    /* switch 1 */
            switch (temp_f6_68) {                   /* switch 2; irregular */
            case 2:                                 /* switch 2 */
                sp4C = 4;
                sp64 = 1024.0f;
                sp68 = 65.0f;
                break;
            case 3:                                 /* switch 2 */
                sp4C = 3;
                sp64 = 1365.0f;
                sp68 = 55.0f;
                break;
            case 10:                                /* switch 2 */
                sp4C = 2;
                sp64 = 2048.0f;
                sp68 = 50.0f;
                break;
            }
            temp_f6_540 = (s32) sp64;
            sp70 = temp_v1_57;
            temp_a1_555 = (((s32) M2C_FIELD(temp_v1_57, f32 *, 8) * temp_f6_540) - (sp74->unk17 * temp_f6_540)) - (s32) (sp74->unk4 * sp64);
            sp3C = (s32) temp_a1_555;
            M2C_FIELD(arg0, f32 *, 0x340) = (f32) (160.0f - (func_global_asm_80612794(temp_a1_555) * sp68));
            temp_f2_578 = 120.0f - (func_global_asm_80612790((s16) sp3C) * sp68);
            M2C_FIELD(arg0, f32 *, 0x344) = temp_f2_578;
            if (func_menu_800317E8(sp74, M2C_FIELD(arg0, f32 *, 0x340), temp_f2_578, arg0 + 0x340, arg0 + 0x344, sp4C, 0, 1.0f) == (s32) M2C_FIELD(temp_v1_57, f32 *, 8)) {
                sp64 = 1.1f;
            } else {
                sp64 = 0.825f;
            }
            var_f2_74 = 0.0f;
            M2C_FIELD(arg0, f32 *, 0x340) = (f32) (M2C_FIELD(arg0, f32 *, 0x340) * 4.0f);
            M2C_FIELD(arg0, f32 *, 0x344) = (f32) (M2C_FIELD(arg0, f32 *, 0x344) * 4.0f);
            M2C_FIELD(arg0, f32 *, 0x360) = (f32) (M2C_FIELD(temp_v1_57, f32 *, 0x10) * 4.0f * sp64);
            M2C_FIELD(arg0, f32 *, 0x364) = (f32) M2C_FIELD(arg0, f32 *, 0x360);
            break;
        case 15:                                    /* switch 1 */
            temp_f16_627 = (s32) M2C_FIELD(temp_v1_57, f32 *, 8);
            temp_v1_635 = &D_menu_80033F68[temp_f16_627];
            temp_a0_637 = &D_menu_80033F80[temp_f16_627];
            temp_a2_638 = &D_menu_80033F98[temp_f16_627];
            M2C_FIELD(arg0, f32 *, 0x340) = (f32) *temp_v1_635;
            M2C_FIELD(arg0, f32 *, 0x344) = (f32) *temp_a0_637;
            M2C_FIELD(arg0, f32 *, 0x360) = (f32) *temp_a2_638;
            M2C_FIELD(arg0, f32 *, 0x364) = (f32) *temp_a2_638;
            *temp_v1_635 = -200.0f;
            *temp_a0_637 = -200.0f;
            temp_v0_655 = &D_menu_800337DC[temp_f16_627];
            if (D_menu_80033804[temp_f16_627] == 0) {
                M2C_FIELD(arg0, u8 *, 0x36A) = (u8) temp_v0_655->red;
                M2C_FIELD(arg0, u8 *, 0x36B) = (u8) temp_v0_655->as_array[1];
                M2C_FIELD(arg0, u8 *, 0x36C) = (u8) temp_v0_655->as_array[2];
            }
            break;
        }
        if ((var_f2_74 > 1.0f) || (sp74->unk0 > 1.0f)) {
            *arg1 = 1;
        }
    }
}
#endif

#if 1 // NMDRAFT func_menu_8003155C
#pragma GLOBAL_ASM("asm/nonmatchings/menu/code_3E10/func_menu_8003155C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_menu_8003155C(void *arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4, s16 *arg5, s16 *arg6) {
    s32 sp30;
    s32 sp2C;
    f32 *sp28;
    f32 *temp_a3_35;
    f32 *temp_v0_31;
    f32 temp_f0_58;
    f32 var_f0_77;
    s32 temp_t7_26;
    s32 var_s0_20;

    var_s0_20 = arg1 + M2C_FIELD(arg0, s8 *, 0x17);
    if (var_s0_20 >= 5) {
        var_s0_20 -= 5;
    }
    temp_t7_26 = var_s0_20 * 4;
    temp_v0_31 = &D_menu_8003378C[temp_t7_26];
    temp_a3_35 = &D_menu_8003373C[temp_t7_26];
    sp30 = var_s0_20;
    M2C_FIELD(temp_a3_35, f32 *, 8) = (f32) -M2C_FIELD(temp_v0_31, f32 *, 0);
    M2C_FIELD(temp_a3_35, f32 *, 0xC) = (f32) -M2C_FIELD(temp_v0_31, f32 *, 4);
    M2C_FIELD(temp_v0_31, f32 *, 8) = (f32) M2C_FIELD(temp_a3_35, f32 *, 0);
    M2C_FIELD(temp_v0_31, f32 *, 0xC) = (f32) M2C_FIELD(temp_a3_35, f32 *, 4);
    sp2C = temp_t7_26 * 4;
    sp28 = temp_a3_35;
    *arg2 = func_menu_80031980((Struct80031980 *) &D_menu_8003373C[temp_t7_26], M2C_FIELD(arg0, f32 *, 4), NULL);
    temp_f0_58 = func_menu_80031980((Struct80031980 *) &D_menu_8003378C[temp_t7_26], M2C_FIELD(arg0, f32 *, 4), NULL);
    *arg3 = temp_f0_58;
    if (temp_f0_58 < -40.0f) {
        var_f0_77 = -*arg3 - 40.0f;
        if (var_f0_77 > 20.0f) {
            var_f0_77 = 20.0f;
        }
        *arg4 = (var_f0_77 / 60.0f) + 1.0f;
        *arg5 = (s32) (var_f0_77 * 6.2f) + 0x80;
    } else {
        *arg4 = 1.0f;
        *arg5 = 0x80;
    }
    *arg6 = 0xFF;
    if (temp_a3_35 == D_menu_8003373C) {
        *arg3 *= 1.0f - menu_icon_transition_scale;
        *arg4 += menu_icon_transition_scale * 3.5f;
        if (menu_icon_transition_scale != 0.0f) {
            *arg6 = 0xFF - (s32) (M2C_FIELD(arg0, f32 *, 0) * 255.0f);
            if (*arg6 < 0) {
                *arg6 = 0;
            }
        }
    }
    *arg2 *= 4.0f + (M2C_FIELD(arg0, f32 *, 0) * 4.0f);
    *arg3 *= 4.0f + (M2C_FIELD(arg0, f32 *, 0) * 4.0f);
    *arg2 += 640.0f;
    *arg3 += 480.0f;
    return sp30;
}
#endif

s32 func_menu_800317E8(MenuAdditionalActorData *arg0, f32 arg1, f32 arg2, f32 *arg3, f32 *arg4, s32 arg5, s8 arg6, f32 arg7) {
    f32 var_f0;
    f32 var_f18;
    s32 var_v1;

    arg1 -= 160.0f;
    arg2 -= 120.0f;
    var_f18 = sqrtf((arg1 * arg1) + (arg2 * arg2));
    if (var_f18 < 20.0f) {
        var_f18 = 20.0f;
    }
    var_v1 = arg0->unk17;
    if (arg0->unk4 != 0.0f) {
        if (arg0->unk4 > 0.5f) {
            var_v1++;
        }
        if (var_v1 >= arg5) {
            var_v1 -= arg5;
        }
    }
    var_f0 = arg0->unk0 * 0.5f;
    if (arg6 == 1) {
        var_f0 += arg0->unk4;
    }
    var_f0 = (2.0f * var_f0) - 1.0f;
    if (var_f0 < 0.0f) {
        var_f0 = -var_f0;
    }
    var_f0 = 1.0f - var_f0;
    if (var_f0 < 0.0f) {
        var_f0 = 0.0f;
    }
    var_f0 = ((100.0f / var_f18) * var_f0 * arg7) + 1.0f;
    *arg3 = (arg1 * var_f0) + 160.0f;
    *arg4 = (arg2 * var_f0) + 120.0f;
    *arg4 = (arg2 * var_f0) + 120.0f + arg0->unkC;
    return var_v1;
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} Struct80031980;

f32 func_menu_80031980(Struct80031980 *arg0, f32 arg1, f32 *arg2) {
    f32 sp[4];

    sp[0] = arg0->unkC + (((arg0->unk0 + arg0->unk0) + ((-2.0f) * arg0->unk4)) + arg0->unk8);
    sp[1] = ((((-3.0f) * arg0->unk0) + (3.0f * arg0->unk4)) + ((-2.0f) * arg0->unk8)) - (*arg0).unkC;
    sp[2] = arg0->unk8;
    sp[3] = arg0->unk0;
    if (arg2 != NULL) {
        *arg2 = ((((3.0f * sp[0]) * arg1) + (sp[1] + sp[1])) * arg1) + ((0, sp[2]));
    }
    return (((((sp[0] * arg1) + sp[1]) * arg1) + sp[2]) * arg1) + sp[3];
}

void func_menu_80031A5C(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            playActorAnimation(gCurrentActorPointer, 0x345);
            gCurrentActorPointer->y_rotation = 0;
            gCurrentActorPointer->control_state_progress = 1;
            playCutscene(gCurrentActorPointer, 0x13, 5);
            return;
        case 2:
            gCurrentActorPointer->control_state_progress++;
            return;
        case 4:
            if (opening_cutscene_transition == 0) {
                opening_cutscene_transition = 1;
            }
            // fallthrough
        default:
        case 1:
        case 3:
            return;
    }
}

extern s16 D_global_asm_80754CE0;
extern f32 dk_screen_transition_height;
extern s8 D_menu_80033738;

typedef struct {
    u8 unk0[0x23C - 0x0];
    u16 unk23C;
} AAD_80031B08;

void func_menu_80031B08(void) {
    AAD_80031B08 *aaD;
    s32 i;

    aaD = gCurrentActorPointer->additional_actor_data;
    dk_screen_transition_height += 4.5f;
    if (dk_screen_transition_height > 0.0f) {
        dk_screen_transition_height = 0.0f;
    }
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->y_rotation = 0x800;
            gCurrentActorPointer->control_state_progress = 1;
            playActorAnimation(gCurrentActorPointer, 0x346);
            func_global_asm_8061B650(D_global_asm_807F5D10);
            dk_screen_transition_height = -35.0f;
            break;
        case 1:
            if (dk_screen_transition_height == 0.0f) {
                playActorAnimation(gCurrentActorPointer, 0x347);
                gCurrentActorPointer->control_state_progress = 2;
                aaD->unk23C = 0;
            }
            break;
        case 2:
            aaD->unk23C++;
            if (aaD->unk23C == 3) {
                playSound(0x3C, 0x61A8, 63.0f, 1.0f, 0, 0);
                D_menu_80033F50 = 3;
            }
            break;
        case 3:
            if (character_change_array->new_controller_inputs->button & 0x8000) {
                if (menu_selection_available == 1) {
                    playActorAnimation(gCurrentActorPointer, 0x348);
                    gCurrentActorPointer->control_state_progress = 4;
                    inputs_enabled_timer = 0x3C;
                } else if (menu_selection_available == -1) {
                    playSound(0x98, 0x61A8, 63.0f, 1.0f, 0, 0);
                }
            }
            break;
        case 5:
            menu_selection_speed = 0.1f;
            menu_icon_transition_scale = menu_selection_speed;
            inputs_enabled_timer = 0;
            aaD->unk23C = 0;
            gCurrentActorPointer->control_state_progress = 6;
            break;
        case 6:
        case 7:
        case 8:
            aaD->unk23C++;
            if (aaD->unk23C >= 0x3E9) {
                aaD->unk23C = 0x3E8;
            }
            if (aaD->unk23C == 8) {
                func_global_asm_8071495C();
                drawSpriteAtPosition(&D_global_asm_8071FE08, 8.3f, 160.0f, 120.0f, -10.0f);
                playSound(0x23, 0x7FFF, 63.0f, 1.0f, 0, 0);
                playSound(0x17, 0x7FFF, 63.0f, 1.0f, 0, 0);
                for (i = 0; i != 5; i++) {
                    func_global_asm_8071498C(func_menu_80030A90);
                    func_global_asm_8071495C();
                    drawSpriteAtPosition(&D_global_asm_8071FE64, 1.8f, 160.0f, 120.0f, -10.0f);
                }
            }
            if (aaD->unk23C >= 0xC) {
                global_properties_bitfield &= 0xFFFEFFFF;
            }
            break;
    }
    if (barrel_visibility_timer != 0) {
        barrel_visibility_timer -= 1;
    }
    if (gCurrentActorPointer->control_state_progress < 6) {
        if (dk_screen_transition_height > -30.0) {
            global_properties_bitfield |= 0x10000;
        } else {
            barrel_visibility_timer = 3;
        }
    }
    D_menu_80033738 = 0x14;
    gCurrentActorPointer->y_position = -dk_screen_transition_height;
    character_change_array->look_at_eye_x = gCurrentActorPointer->x_position;
    character_change_array->look_at_eye_y = ((D_menu_80033678[D_menu_80033F50] * 50.0) + (gCurrentActorPointer->y_position + 13.1f + dk_screen_transition_height)) - 0.1;
    character_change_array->look_at_eye_z = gCurrentActorPointer->z_position - 50.0f;
    character_change_array->look_at_at_x = gCurrentActorPointer->x_position;
    character_change_array->look_at_at_y = character_change_array->look_at_eye_y;
    character_change_array->look_at_at_z = 10020.0f;
    D_global_asm_80754CE0 = D_menu_80033678[D_menu_80033F50] * 400.0f;
    renderActor(gCurrentActorPointer, 0);
}

// TODO: float & stack nonsense, close
// https://decomp.me/scratch/Rb4u3
#if !defined(NONMATCHING) || defined(NMOFF_func_menu_80032024)
#pragma GLOBAL_ASM("asm/nonmatchings/menu/code_3E10/func_menu_80032024.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_menu_80032024(void) {
    void *sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp54;
    f32 sp50;
    Actor *sp34;
    f32 temp_f0_125;
    void *temp_v0_19;

    temp_v0_19 = gCurrentActorPointer->AAD_as_array[0];
    sp34 = gPlayerPointer;
    if ((s32) gPlayerPointer->control_state_progress < 6) {
        if (D_menu_80033738 == 0x14) {
            deleteActor(gCurrentActorPointer);
            D_menu_80033738 += 1;
            spawnActor(ACTOR_BARREL_MAIN_MENU, 0xD7);
            gLastSpawnedActor->animation_state->scale[0] = 0.14f;
            gLastSpawnedActor->animation_state->scale[1] = 0.14f;
            gLastSpawnedActor->animation_state->scale[2] = 0.14f;
        } else if (D_menu_80033738 == 0x15) {
            sp74 = temp_v0_19;
            getBonePosition(sp34, 2, &sp6C, &sp64, &sp5C);
            getBonePosition(gPlayerPointer, 3, &sp70, &sp68, &sp60);
            gCurrentActorPointer->position.f[0] = (sp70 + sp6C) * 0.5f;
            gCurrentActorPointer->position.f[1] = sp64;
            gCurrentActorPointer->position.f[2] = (sp60 + sp5C) * 0.5f;
            M2C_FIELD(sp74, f32 *, 0) = (f32) gCurrentActorPointer->position.f[0];
            M2C_FIELD(sp74, f32 *, 4) = (f32) gCurrentActorPointer->position.f[1];
            M2C_FIELD(sp74, f32 *, 8) = (f32) gCurrentActorPointer->position.f[2];
            gCurrentActorPointer->y_rotation = 0;
            gCurrentActorPointer->z_rotation = 0x400;
            func_global_asm_80626F8C(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], &sp54, &sp50, 0, 1.0f, 0);
            temp_f0_125 = sp50 - 120.0f;
            sp50 = temp_f0_125;
            if (temp_f0_125 < -35.0f) {
                sp50 = temp_f0_125;
                if (temp_f0_125 > -75.0f) {
                    M2C_FIELD(D_menu_8003378C, f32 *, 0) = temp_f0_125;
                    D_menu_8003378C[0x11] = temp_f0_125;
                    sp50 = temp_f0_125;
                }
            }
        }
    } else {
        gCurrentActorPointer->position.f[0] = M2C_FIELD(temp_v0_19, f32 *, 0);
        gCurrentActorPointer->position.f[1] = M2C_FIELD(temp_v0_19, f32 *, 4) - (menu_icon_transition_scale * 19.0f);
        gCurrentActorPointer->position.f[2] = M2C_FIELD(temp_v0_19, f32 *, 8) - (menu_icon_transition_scale * 50.0f);
    }
    renderActor(gCurrentActorPointer, 0U);
    if (barrel_visibility_timer != 0) {
        gCurrentActorPointer->object_properties_bitfield &= ~4;
        return;
    }
    gCurrentActorPointer->object_properties_bitfield |= 4;
}
#endif

/*
void func_menu_80032024(void) {
    MenuAdditionalActorData *MaaD;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    s32 pad4;
    f32 sp54;
    f32 sp50;
    f32 newX;
    f32 newZ;
    s32 pad3;
    s32 pad2;
    s32 pad;

    MaaD = gCurrentActorPointer->MaaD;
    if (gPlayerPointer->control_state_progress < 6) {
        if (D_menu_80033738 == 0x14) {
            deleteActor(gCurrentActorPointer);
            D_menu_80033738++;
            spawnActor(ACTOR_BARREL_MAIN_MENU, 0xD7);
            gLastSpawnedActor->animation_state->scale_x = 0.14f;
            gLastSpawnedActor->animation_state->scale_y = 0.14f;
            gLastSpawnedActor->animation_state->scale_z = 0.14f;
        } else if (D_menu_80033738 == 0x15) {
            getBonePosition(gPlayerPointer, 2, &sp6C, &sp64, &sp5C);
            getBonePosition(gPlayerPointer, 3, &sp70, &sp68, &sp60);
            newX = (sp70 + sp6C);
            newZ = (sp60 + sp5C);
            gCurrentActorPointer->x_position = newX * 0.5f;
            gCurrentActorPointer->y_position = sp64;
            gCurrentActorPointer->z_position = newZ * 0.5f;
            MaaD->unk0 = gCurrentActorPointer->x_position;
            MaaD->unk4 = gCurrentActorPointer->y_position;
            MaaD->unk8 = gCurrentActorPointer->z_position;
            gCurrentActorPointer->y_rotation = 0;
            gCurrentActorPointer->z_rotation = 0x400;
            func_global_asm_80626F8C(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, &sp54, &sp50, 0, 1.0f, 0);
            sp50 -= 120.0f;
            if (sp50 < -35.0f && sp50 > -75.0f) {
                D_menu_8003378C[0] = sp50;
                D_menu_8003378C[17] = sp50;
            }
        }
    } else {
        gCurrentActorPointer->x_position = MaaD->unk0;
        gCurrentActorPointer->y_position = MaaD->unk4 - (menu_icon_transition_scale * 19.0f);
        gCurrentActorPointer->z_position = MaaD->unk8 - (menu_icon_transition_scale * 50.0f);
    }
    renderActor(gCurrentActorPointer, 0);
    if (barrel_visibility_timer != 0) {
        gCurrentActorPointer->object_properties_bitfield &= ~4;
    } else {
        gCurrentActorPointer->object_properties_bitfield |= 4;
    }
}
*/

s32 func_menu_800322D0(s32 fileIndex) {
    return !func_global_asm_8060C6B8(0xD, 0, 0, fileIndex);
}

extern s16 D_global_asm_807FC828[];

// Calculate game percentage
s32 func_menu_80032304(void) {
    f32 completionPercentage;

    func_global_asm_806ABE3C();
    completionPercentage = 0.0f;
    completionPercentage += ((f32)D_global_asm_807FC828[0] * 0.4);
    completionPercentage += ((f32)D_global_asm_807FC828[2] * 0.25);
    completionPercentage += ((f32)D_global_asm_807FC828[5] * 0.2);
    completionPercentage += ((f32)D_global_asm_807FC828[3] * 0.2);
    completionPercentage += ((f32)D_global_asm_807FC828[1] * 0.5);
    completionPercentage += ((f32)D_global_asm_807FC828[4] * 0.5);
    completionPercentage += ((f32)D_global_asm_807FC828[6] * 0.5);
    if (D_global_asm_807FC828[0] == 201) {
        completionPercentage -= 0.4;
    }
    if (completionPercentage == 100.0) {
        if (isFlagSet(PERMFLAG_ITEM_ISLES_RAREWARE_GB, FLAG_TYPE_PERMANENT)) {
            if (isFlagSet(PERMFLAG_ITEM_ISLES_RAREWARE_GB, FLAG_TYPE_PERMANENT)) {
                completionPercentage += 1.0;
            }
        }
    }
    return completionPercentage;
}

void func_menu_800324CC(void) {
    s32 temp_v0;
    s32 i;

    label_string_pointer_array = malloc(101 * sizeof(s32));
    i = 0;
    while (i != 101) {
        label_string_pointer_array[i++] = getTextString(0x25, i, 0);
    }
}
