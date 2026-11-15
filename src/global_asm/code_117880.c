#include "common.h"
#include "sprites.h"

extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;
extern OSTime D_global_asm_807445B8;

extern s8 D_global_asm_80750AB8;
extern u8 D_global_asm_80750AC0;
extern s32 D_global_asm_807FBB68;

extern u8 D_global_asm_807FDA1C;

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
} Struct8075E5C0;

extern const Struct8075E5C0 D_global_asm_8075E5C0[] = {
    {0x04, 0x00, 0x01E0},
    {0x00, 0x00, 0x0294},
    {0x01, 0x00, 0x01E0},
    {0x03, 0x00, 0x0258},
    {0x02, 0x00, 0x0258},
};

// data
s8 D_global_asm_807552E0 = 0;
Struct807552E4 D_global_asm_807552E4 = {
    0, 0, 0, 3,
    { 0, 0, 0, 0 },
    0,
};
u16 D_global_asm_80755308 = 0;
u8 D_global_asm_8075530C = 0;
u8 D_global_asm_80755310 = 0;
u8 game_mode_copy = GAME_MODE_NINTENDO_LOGO;
u8 game_mode = GAME_MODE_NINTENDO_LOGO;
u16 D_global_asm_8075531C = 0;
u32 D_global_asm_80755320 = 0;
u8 D_global_asm_80755324 = 0;
u8 D_global_asm_80755328 = 0; // index into D_global_asm_8075E5C0[]
u8 D_global_asm_8075532C = 0;
s8 D_global_asm_80755330 = 0; // prevent_transition
s32 D_global_asm_80755334 = 0;
s32 D_global_asm_80755338 = TRUE; // cutscene_will_play_next_map
s32 D_global_asm_8075533C = 0; // cutscene_to_play_next_map
Struct80755340 D_global_asm_80755340 = {0, 0, 0, 0, 0};
#define MS_TO_SECONDS(m, s) (m * 60) + s
u16 D_global_asm_80755358[] = {
    MS_TO_SECONDS(30, 0),
    MS_TO_SECONDS(20, 0),
    MS_TO_SECONDS(15, 0),
    MS_TO_SECONDS(10, 0),
    MS_TO_SECONDS(5, 0),
    MS_TO_SECONDS(3, 0),
    MS_TO_SECONDS(2, 0),
    MS_TO_SECONDS(1, 0),
    MS_TO_SECONDS(0, 30),
    MS_TO_SECONDS(0, 10),
};
s8 D_global_asm_8075536C = 0;
typedef struct {
    s32 unk0[2];
} Struct80755370;

Struct80755370 D_global_asm_80755370 = {
    { 3, 2 },
};
char D_global_asm_80755378[] = "GAME OVER";
Maps D_global_asm_80755384[] = {
    MAP_KONG_BATTLE_ARENA_1,
    MAP_KONG_BATTLE_ARENA_2,
    MAP_KONG_BATTLE_ARENA_3
};
SpriteData *D_global_asm_80755390[] = {
    &D_global_asm_8071FA80,
    &D_global_asm_8071FAAC,
    &D_global_asm_8071FAD8,
    &D_global_asm_8071FAF0,
    &D_global_asm_8071FB08,
    &D_global_asm_8071FB34,
    &D_global_asm_8071FB54,
    &D_global_asm_8071FB88,
    &D_global_asm_8071FBA0,
    &D_global_asm_8071FBC8,
    &D_global_asm_8071FBF4,
    &D_global_asm_8071FC0C,
    &D_global_asm_8071FC40,
    &D_global_asm_8071FC58,
    &D_global_asm_8071FC8C,
    &D_global_asm_8071FCC0,
    &D_global_asm_8071FCF4,
    &D_global_asm_8071FD50,
    &D_global_asm_8071FDAC,
    &D_global_asm_8071FE08,
    &D_global_asm_8071FE3C,
    &D_global_asm_8071FE64,
    &D_global_asm_8071FE88,
    &D_global_asm_8071FEAC,
    &D_global_asm_8071FED0,
    &D_global_asm_8071FEF4,
    &D_global_asm_8071FF18,
    &D_global_asm_8071FF40,
    &D_global_asm_8071FF58,
    &D_global_asm_8071FF70,
    &D_global_asm_8071FF88,
    &D_global_asm_8071FFA0,
    &D_global_asm_8071FFD4,
    &D_global_asm_80720020,
    &D_global_asm_80720054,
    &D_global_asm_8072006C,
    &D_global_asm_807200A0,
    &D_global_asm_807200D4,
    &D_global_asm_807200EC,
    &D_global_asm_80720120,
    &D_global_asm_8072014C,
    &D_global_asm_80720180,
    &D_global_asm_807201A0,
    &D_global_asm_807201D4,
    &D_global_asm_80720268,
    &D_global_asm_8072029C,
    &D_global_asm_807202D0,
    &D_global_asm_8072030C,
    &D_global_asm_80720340,
    &D_global_asm_8072038C,
    &D_global_asm_807203B0,
    &D_global_asm_807203D4,
    &D_global_asm_807203F8,
    &D_global_asm_8072041C,
    &D_global_asm_80720440,
    &D_global_asm_80720464,
    &D_global_asm_80720488,
    &D_global_asm_807204BC,
    &D_global_asm_80720508,
    &D_global_asm_8072052C,
    &D_global_asm_80720558,
    &D_global_asm_8072057C,
    &D_global_asm_807205A0,
    &D_global_asm_807205C4,
    &D_global_asm_807205E8,
    &D_global_asm_8072060C,
    &D_global_asm_80720630,
    &D_global_asm_80720690,
    &D_global_asm_807206A8,
    &D_global_asm_807206DC,
    &D_global_asm_80720710,
    &D_global_asm_8072073C,
    &D_global_asm_80720768,
    &D_global_asm_807207BC,
    &D_global_asm_807207E0,
    &D_global_asm_80720804,
    &D_global_asm_80720830,
    &D_global_asm_80720854,
    &D_global_asm_80720878,
    &D_global_asm_80720890,
    &D_global_asm_807208A8,
    &D_global_asm_807208C0,
    &D_global_asm_807208D8,
    &D_global_asm_807208F0,
    &D_global_asm_80720914,
    &D_global_asm_80720938,
    &D_global_asm_8072095C,
    &D_global_asm_80720980,
    &D_global_asm_807209A4,
    &D_global_asm_807209C8,
    &D_global_asm_807209EC,
    &D_global_asm_80720A10,
    &D_global_asm_80720A34,
    &D_global_asm_80720A58,
    &D_global_asm_80720A7C,
    &D_global_asm_80720AA0,
    &D_global_asm_80720AB8,
    &D_global_asm_80720AD0,
    &D_global_asm_80720AE8,
    &D_global_asm_80720B00,
    &D_global_asm_80720B24,
    &D_global_asm_80720B58,
    &D_global_asm_80720B70,
    &D_global_asm_80720B88,
    &D_global_asm_80720BA0,
    &D_global_asm_80720BC4,
    &D_global_asm_80720BE8,
    &D_global_asm_80720C34,
    &D_global_asm_80720C64,
    &D_global_asm_80720CD8,
    &D_global_asm_80720CF0,
    &D_global_asm_80720D14,
    &D_global_asm_80720D38,
    &D_global_asm_80720D5C,
    &D_global_asm_80720D80,
    &D_global_asm_80720DA4,
    &D_global_asm_80720DC8,
    &D_global_asm_80720DE0,
    &D_global_asm_80720E14,
    &D_global_asm_80720E2C,
    &D_global_asm_80720E44,
    &D_global_asm_80720E5C,
    &D_global_asm_80720E74,
    &D_global_asm_80720E8C,
    &D_global_asm_80720EA4,
    &D_global_asm_80720EBC,
    &D_global_asm_80720EE8,
    &D_global_asm_80720F14,
    &D_global_asm_80720F40,
    &D_global_asm_80720F6C,
    &D_global_asm_80720F98,
    &D_global_asm_80720FBC,
    &D_global_asm_80720FE0,
    &D_global_asm_80721004,
    &D_global_asm_80721028,
    &D_global_asm_8072104C,
    &D_global_asm_80721070,
    &D_global_asm_80721094,
    &D_global_asm_807210B8,
    &D_global_asm_807210EC,
    &D_global_asm_80721110,
    &D_global_asm_80721134,
    &D_global_asm_80721158,
    &D_global_asm_80721170,
    &D_global_asm_80721194,
    &D_global_asm_807211AC,
    &D_global_asm_807211D0,
    &D_global_asm_80721200,
    &D_global_asm_8072121C,
    &D_global_asm_80721238,
    &D_global_asm_80721250,
    &D_global_asm_8072126C,
    &D_global_asm_80721298,
    &D_global_asm_807212B0,
    &D_global_asm_807212C8,
    &D_global_asm_807212E0,
    &D_global_asm_80721300,
    &D_global_asm_80721318,
    &D_global_asm_80721330,
    &D_global_asm_80721358,
    &D_global_asm_80721378,
    &D_global_asm_8072139C,
    &D_global_asm_807213D0,
    &D_global_asm_807213F4,
    &D_global_asm_8072140C,
    &D_global_asm_8072142C,
    &D_global_asm_80721444,
    &D_global_asm_8072145C,
    &D_global_asm_80721474,
    &D_global_asm_807214A0,
    &D_global_asm_807214B8,
    &D_global_asm_807214D0,
    &D_global_asm_807214E8,
    &D_global_asm_80721500,
    &D_global_asm_80721518,
    &D_global_asm_80721530,
};

void func_global_asm_80712B80(void) {
    if (game_mode == GAME_MODE_DK_TV) {
        func_global_asm_8060B750(D_global_asm_8075E5C0[D_global_asm_80755328].unk0);
        current_character_index[0] = func_global_asm_8060B7C4();
    }
}

// Jumptable, close
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_117880/func_global_asm_80712BD4.s")

extern Mtx D_global_asm_807FDAC0;
extern u8 D_global_asm_807467CC;

/*
void func_global_asm_80712BD4(void) {
    u8 temp_v0;
    s16 temp_a1;
    s16 temp_v0_2;
    u16 temp_a2;
    u8 temp_t6;
    s16 temp;

    temp_v0 = isFlagSet(PERMFLAG_PROGRESS_HELM_SHUTDOWN, FLAG_TYPE_PERMANENT);
    D_global_asm_80755334 = 0;
    D_global_asm_80755330 = 0;
    if (D_global_asm_807467CC == 0) {
        func_global_asm_8060E1A8();
    }
    if ((getLevelIndex(current_map, 1U) == 8) &&
        !(D_global_asm_807FBB68 & 2) &&
        (current_map != MAP_KROOLS_SHOE) &&
        (!func_global_asm_80712628()) &&
        (temp_v0 == 0)) {
        func_global_asm_80712574();
    }
    guScale(&D_global_asm_807FDAC0, 0.5f, 0.5f, 1.0f);
    switch (game_mode_copy) {
        case GAME_MODE_NINTENDO_LOGO:
            D_global_asm_8075531C = 60 * 30;
            D_global_asm_80755308 = 0;
            D_global_asm_80755338 = 1;
            D_global_asm_8075533C = 0;
            break;
        case GAME_MODE_OPENING_CUTSCENE:
            D_global_asm_8075531C = 60 * 30;
            D_global_asm_80755308 = START_BUTTON;
            D_global_asm_80755338 = 1;
            D_global_asm_8075533C = 0;
            break;
        case GAME_MODE_DK_RAP:
            D_global_asm_8075531C = 190 * 30;
            D_global_asm_80755308 = START_BUTTON;
            D_global_asm_80755338 = 1;
            D_global_asm_8075533C = 0;
            break;
        case GAME_MODE_DK_TV:
            D_global_asm_8075532C += 1;
            D_global_asm_8075531C = func_global_asm_8060B49C(character_change_array->playerPointer, D_global_asm_8075E5C0[D_global_asm_80755328].unk0);
            D_global_asm_8075531C = MIN(D_global_asm_8075531C, D_global_asm_8075E5C0[D_global_asm_80755328].unk2);
            D_global_asm_80755328++;
            D_global_asm_80755328 %= 5U;
            D_global_asm_80755308 = START_BUTTON;
            break;
        case GAME_MODE_QUIT_GAME:
            D_global_asm_8075531C = (s32)(34.66666666f * 30);
            game_mode = 9;
            game_mode_copy = 9;
        case GAME_MODE_GAME_OVER:
            D_global_asm_80755308 = START_BUTTON | A_BUTTON;
            break;
        case GAME_MODE_MAIN_MENU:
            D_global_asm_807552E4.unk8 = 0;
        case GAME_MODE_ADVENTURE:
        case GAME_MODE_MYSTERY_MENU_MINIGAME:
        case GAME_MODE_SNIDES_BONUS_GAME:
            D_global_asm_8075531C = 1;
            D_global_asm_80755308 = 0xFFFF;
            D_global_asm_8075530C = 0xFF;
            D_global_asm_80755310 = 0xFF;
            break;
        case GAME_MODE_END_SEQUENCE:
            D_global_asm_8075531C = 1;
            D_global_asm_8075530C = 0;
            D_global_asm_80755310 = 0;
            D_global_asm_80755308 = 0;
            spawnActor(ACTOR_END_SEQUENCE_CONTROLLER, 0);
            break;
        case GAME_MODE_END_SEQUENCE_DK_THEATRE:
            spawnActor(ACTOR_END_SEQUENCE_CONTROLLER, 0);
        case GAME_MODE_DK_THEATRE:
            D_global_asm_8075531C = 0x1E;
            break;
    }
    func_global_asm_8060DEC8();
}
*/

void func_global_asm_80712EDC(void) {
    D_global_asm_80750AC0 = 1;
    func_global_asm_80712490(MAP_MAIN_MENU, 0, GAME_MODE_MAIN_MENU);
}

void func_global_asm_80712F10(Maps *arg0, s32 *arg1) {
    if ((game_mode_copy == GAME_MODE_MYSTERY_MENU_MINIGAME)
        && (((D_global_asm_807FBB68 & 2) == 0)
            || (current_map == MAP_KROOL_FIGHT_CHUNKY_PHASE)
            || (*arg0 == MAP_DK_ISLES_OVERWORLD))) {
        *arg0 = MAP_MAIN_MENU;
        *arg1 = 0;
        game_mode = GAME_MODE_MAIN_MENU;
        return;
    }
    if ((game_mode_copy == GAME_MODE_SNIDES_BONUS_GAME) && (current_map != *arg0)) {
        *arg0 = MAP_SNIDES_HQ;
        *arg1 = 0;
        game_mode = GAME_MODE_ADVENTURE;
        return;
    }
    if (D_global_asm_80755330 != 0) {
        *arg0 = -1;
    }
}

void func_global_asm_80712FC8(void) {
    Maps map;
    s32 exit;

    if ((D_global_asm_80755334 >= 0x5A) && (newly_pressed_input[0] & START_BUTTON)) {
        func_global_asm_80712EDC();
        return;
    }
    if (D_global_asm_8075531C == 0) {
        if (D_global_asm_8075532C >= 3) {
            func_global_asm_807124B8(MAP_NINTENDO_LOGO, 0, GAME_MODE_OPENING_CUTSCENE);
            return;
        }
        func_global_asm_8060B750(D_global_asm_8075E5C0[D_global_asm_80755328].unk0);
        func_global_asm_8060B7D0(&map, &exit);
        func_global_asm_805FF158(1);
        func_global_asm_805FF378(map, exit);
    }
}

void func_global_asm_80713088(void) {
    D_global_asm_8075531C = 0x1E;
    if (newly_pressed_input_copy & A_BUTTON) {
        setIntroStoryPlaying(0);
        func_global_asm_80712490(MAP_MAIN_MENU, 0, GAME_MODE_MAIN_MENU);
    }
}

void func_global_asm_807130D4(void) {
    if (func_global_asm_8061CB50()) {
        D_global_asm_8075531C = 0x1E;
    }
    if ((D_global_asm_80755330 == 1) || (D_global_asm_8075531C == 0) || (newly_pressed_input_copy & A_BUTTON)) {
        setIntroStoryPlaying(0);
        D_global_asm_80755330 = 0;
        func_global_asm_80712490(MAP_MAIN_MENU, 0, GAME_MODE_MAIN_MENU);
        D_global_asm_80755330 = 2;
    }
}

void func_global_asm_80713168(void) {
    if ((D_global_asm_80755334 < 0x1E) || ((newly_pressed_input_copy & (A_BUTTON | START_BUTTON)) == 0)) {
        if (D_global_asm_8075531C == 0) {
            block_3:
            func_global_asm_807124B8(MAP_NINTENDO_LOGO, 0, GAME_MODE_OPENING_CUTSCENE);
        }
    } else {
        goto block_3; // TODO: Yikes, this matches, but we should remove this goto
    }
}

void func_global_asm_807131BC(void) {
    Maps map;
    s32 exit;

    D_global_asm_8075532C = 0;
    func_global_asm_8060B750(D_global_asm_8075E5C0[D_global_asm_80755328].unk0);
    func_global_asm_8060B7D0(&map, &exit);
    func_global_asm_805FF158(1);
    func_global_asm_80712490(map, exit, GAME_MODE_DK_TV);
}

void func_global_asm_8071321C(void) {
    if ((D_global_asm_8075531C == 0) || ((D_global_asm_80755334 >= 0xA) && (newly_pressed_input[0] & START_BUTTON))) {
        func_global_asm_807131BC();
    }
}

void func_global_asm_80713270(void) {
    if ((D_global_asm_80755324 != 0) || ((game_mode_copy == GAME_MODE_OPENING_CUTSCENE) && (D_global_asm_80755334 >= 0x5A) && newly_pressed_input[0] & START_BUTTON)) {
        func_global_asm_807124B8(MAP_DK_RAP, 0, GAME_MODE_DK_RAP);
    }
}

Gfx *func_global_asm_807132DC(Gfx *dl) {
    dl = func_global_asm_805FD030(dl);
    gSPDisplayList(dl++, &D_1000118);
    gSPMatrix(dl++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPPipeSync(dl++);
    gDPSetCombineMode(dl++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPSetScissor(dl++, G_SC_NON_INTERLACE, 10, 10, 309, 229);
    return dl;
}

extern Mtx D_global_asm_807FDAC0; // TODO: Correct datatype?

Gfx *func_global_asm_8071338C(Gfx *dl) {
    char *string;
    f32 temp;

    string = getTextString(0xC, 0, 1);
    gDPSetCombineMode(dl++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gSPMatrix(dl++, &D_global_asm_807FDAC0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    temp = 20.0f;
    temp *= 2.0f;
    temp *= 4.0f;
    return printStyledText(dl, 1, 0x118, temp, string, 4);
}

Gfx *func_global_asm_80713438(Gfx *dl, u8 arg1) {
    char *sp34;
    char *sp30;
    s32 pad2C;
    f32 sp28;
    f32 temp_f16;
    s32 size;

    sp30 = getTextString(0xC, 1, 1);
    size = strlen(sp30) + 2;
    sp28 = D_global_asm_80744490 * 0.5 * 2;
    temp_f16 = 418.0f;
    sp34 = malloc(size);
    func_global_asm_8061134C(sp34);
    _sprintf(sp34, "%c%s", 0x63, sp30);
    sp28 -= 0.5 * getCenterOfString(1, sp34);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetPrimColor(dl++, 0, 0, 0x00, 0x00, 0x00, arg1);
    gDPSetCombineLERP(dl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    return printStyledText(dl, 1, sp28 * 4.0f, temp_f16 * 4.0f, sp34, 4);
}

extern u8 D_global_asm_8074450C;

extern u8 D_global_asm_807ECD09;

Gfx *func_global_asm_807135B4(Gfx *dl) {
    char *string;
    s32 sp40;
    Struct80755370 sp38;
    f32 sp34;
    f32 sp30;

    sp40 = 0;
    if ((((s32)object_timer - 0x5A) >= 0) && !(((s32)object_timer - 0x5A) & 0x10)) {
        sp38 = D_global_asm_80755370;
        sp34 = D_global_asm_80744490;
        sp30 = 0xBD - func_global_asm_806FD894(6);
        if (D_global_asm_807ECD09) {
            if (!gameIsInDKTVMode() || current_map == MAP_DK_RAP) {
                return dl;
            } else {
                sp40 = 1;
            }
        }
        sp34 *= 0.5;
        gDPSetCombineMode(dl++, G_CC_DECALRGBA, G_CC_DECALRGBA);
        string = getTextString(0xC, sp38.unk0[sp40], 1);
        dl = printText(dl, sp34 * 4.0f, ((f32)D_global_asm_8074450C) * sp30 * 4.0f, 0.7f, string);
    }
    return dl;
}

s32 func_global_asm_8071375C(s32 arg0) {
    return arg0;
}

Gfx *func_global_asm_80713764(Gfx *dl, u8 arg1, f32 arg2) {
    f32 temp;
    f32 temp2;
    temp = D_global_asm_80744490 * 0.5;
    temp2 = (D_global_asm_80744494 * 0.5) + -20.0 + arg2;
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, arg1);
    gDPSetCombineLERP(dl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetTextureFilter(dl++, G_TF_POINT);
    return displayImage(dl, 0x2C, 0, 2, 0xE0, 0x80, temp, temp2, 1.0f, 1.0f, 0, 0.0f);
}

Gfx *func_global_asm_807138A4(Gfx *dl) {
    return func_global_asm_807135B4(func_global_asm_807132DC(dl));
}

Gfx *func_global_asm_806FF144(Gfx *);

Gfx *func_global_asm_807138CC(Gfx *dl) {
    void *temp_v0;
    f32 temp_f0;
    u8 temp_t2;

    temp_v0 = malloc(0x10);
    func_global_asm_8061134C(temp_v0);
    func_global_asm_8062C99C(temp_v0, 0xA, 0xA, 0x135, 0xE5);
    dl = func_global_asm_807132DC(dl);
    dl = func_global_asm_807135B4(dl);
    dl = func_global_asm_8071338C(dl);
    D_global_asm_80755320++;
    if (D_global_asm_80755320 < 0xD3U) {
        temp_f0 = ((f32) (0xD2 - D_global_asm_80755320)) * 0.033333335f;
        temp_f0 = CLAMP(temp_f0, 0.0f, 1.0f);
        temp_t2 = 255.0f * temp_f0;
        dl = func_global_asm_80713438(dl, temp_t2);
        dl = func_global_asm_80713764(dl, temp_t2, 0);
    }
    gSPViewport(dl++, temp_v0);
    dl = func_global_asm_806FF144(dl);
    return dl;
}

Gfx *func_global_asm_80713AA8(Gfx *dl) {
    gDPPipeSync(dl++);
    gSPDisplayList(dl++, &D_1000118);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gSPMatrix(dl++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    return dl;
}

Gfx *func_global_asm_80713B40(Gfx *dl) {
    s16 temp_t0;
    s8 new_var;
    s16 alpha;
    f32 temp_f0;
    s16 temp_v0;
    s32 diff;

    temp_t0 = D_global_asm_8075531C - 140;
    new_var = 5;
    if ((temp_t0 >= 0) && (temp_t0 < 150)) {
        temp_v0 = temp_t0 - 90;
        if (temp_v0 < 0) {
            alpha = 0xFF;
        } else {

            temp_v0 = 60 - temp_v0;
            diff = temp_v0;
            temp_v0 = 60 - temp_v0;

            // fake match
            if (1) {
            }

            alpha = ((((((((((diff & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) * new_var;
        }
        if (temp_t0 < 60) {
            alpha = temp_t0 * new_var;
        }
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        dl = func_global_asm_80713AA8(dl);
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, alpha);
        temp_f0 = (150 - temp_t0) / 40.0;
        // print "GAME OVER"
        dl = printText(dl, 640, 480.0 - (temp_f0 * 32.0), temp_f0, &D_global_asm_80755378);
    }
    return dl;
}

extern OSTime D_global_asm_807445B0;

void func_global_asm_80713C8C(void) {
    OSTime temp_ret;
    s32 new_var;

    D_global_asm_8075531C = 1;
    if (!D_global_asm_80755340.unk10) {
        return;
    }
    if (isFlagSet(PERMFLAG_PROGRESS_HELM_SHUTDOWN, 0U)) {
        func_global_asm_8071261C();
        playSong(MUSIC_116_HIDEOUT_HELM_BLAST_O_MATIC_OFF, 1.0f);
        return;
    }
    D_global_asm_80755340.unk0 += D_global_asm_807445B0;
    if (global_properties_bitfield & 2) {
        return;
    }
    temp_ret = (osGetTime() - D_global_asm_80755340.unk0) * 64;
    new_var = (temp_ret / 3000) / 1000000;
    D_global_asm_80755340.unk8 = D_global_asm_80755340.unkC - new_var;
    if ((D_global_asm_80755340.unk11 < 0xAU) && (D_global_asm_80755340.unk8 == D_global_asm_80755358[D_global_asm_80755340.unk11])) {
        playSound(0x2D4, 0x7FFFU, 63.0f, 1.0f, 0, 0);
        D_global_asm_80755340.unk11++;
    }
    if (D_global_asm_80755340.unk8 <= 0) {
        func_global_asm_807127B4();
    }
}

Gfx *func_global_asm_80713DFC(Gfx *dl) { // displayHelmTimer()
    s32 stackPad0;
    s32 stackPad1;
    s32 stackPad2;
    s32 stackPad3;
    s32 stackPad4;
    s32 stackPad5;
    s32 stackPad6;
    s32 stackPad7;
    f32 sp1C;

    if (func_global_asm_80712628()) {
        if (!(global_properties_bitfield & 3)) {
            sp1C = D_global_asm_80744490 * 0.5f;
            dl = func_global_asm_807132DC(dl);
            gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
            gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            dl = func_global_asm_8068E7B4(dl++, sp1C, 214.0f, D_global_asm_80755340.unk8); // drawHelmTimer()
        }
    }
    return dl;
}

s32 func_global_asm_80713EA8(s32 arg0) {
    return arg0;
}

// close
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_117880/func_global_asm_80713EB0.s")

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Struct80713EB0;

extern s16 D_global_asm_807FC828;
extern s16 D_global_asm_807FC82A;
extern s16 D_global_asm_807FC82C;

/*
void func_global_asm_80713EB0(Maps arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;
    Struct80713EB0 *t;

    if (arg0 >= 0) {
        if (game_mode_copy == 0xE) {
            if (arg2 == 1) {
                if (isFlagSet(GLOBALFLAG_ENDING_KLUMSY, FLAG_TYPE_GLOBAL) == FALSE) {
                    arg0 = -1;
                }
            }
            if (arg2 == 2) {
                if (isFlagSet(GLOBALFLAG_ENDING_BLOOPERS, FLAG_TYPE_GLOBAL) == FALSE) {
                    arg0 = -1;
                }
            }
        } else {
            func_global_asm_806ABE3C();
            // TODO: Issue is here
            t = &D_global_asm_807FC828;
            temp_v1 = D_global_asm_807FC828 + D_global_asm_807FC82A + D_global_asm_807FC82C + t->unk0 + t->unk2 + t->unk4 + t->unk6;
            if (arg2 == 1) {
                if (temp_v1 < 0x118) {
                    arg0 = -1;
                } else {
                    setFlag(GLOBALFLAG_ENDING_KLUMSY, TRUE, FLAG_TYPE_GLOBAL);
                }
            }
            if (arg2 == 2) {
                if (temp_v1 < 0x119) {
                    arg0 = -1;
                } else {
                    setFlag(GLOBALFLAG_ENDING_BLOOPERS, TRUE, FLAG_TYPE_GLOBAL);
                }
            }
        }
        if (arg0 >= 0) {
            func_global_asm_80712524(arg0, arg1);
            return;
        }
    }
    if (game_mode_copy == GAME_MODE_END_SEQUENCE_DK_THEATRE) {
        setIntroStoryPlaying(0);
        func_global_asm_80712490(MAP_MAIN_MENU, 0, GAME_MODE_MAIN_MENU);
    } else {
        func_global_asm_807124B8(MAP_NINTENDO_LOGO, 0, 1);
    }
}
*/


Gfx *func_global_asm_80714060(Gfx *dl) {
    s8 sp38[0x28];

    if ((D_global_asm_80755338) && (object_timer == 1)) {
        D_global_asm_80755338 = 0;
        if (D_global_asm_8075533C >= 0) {
            playCutscene(NULL, D_global_asm_8075533C, 1U);
        }
    }
    if (D_global_asm_807552E0) {
        dl = func_global_asm_807132DC(dl);
        _sprintf(&sp38, "SECURITY %d", D_global_asm_807552E0);
        dl = printText(dl, 0x280, 0x1E0, 1.0f, &sp38);
    }
    D_global_asm_807552E0 = 0;
    gDPPipeSync(dl++);
    if (D_global_asm_80755334 < 0x5A) {
        D_global_asm_80755334 += 1;
    }
    if ((func_global_asm_80712628()) && (game_mode_copy != GAME_MODE_ADVENTURE)) {
        func_global_asm_8071261C();
    }
    if ((D_global_asm_8075531C) && (game_mode_copy == game_mode)) {
        D_global_asm_8075531C--;
        switch (game_mode_copy) {
            case GAME_MODE_NINTENDO_LOGO:
            case GAME_MODE_OPENING_CUTSCENE:
                func_global_asm_80713270();
                break;
            case GAME_MODE_DK_RAP:
                func_global_asm_8071321C();
                break;
            case GAME_MODE_DK_TV:
                func_global_asm_80712FC8();
                break;
            case GAME_MODE_QUIT_GAME:
            case GAME_MODE_GAME_OVER:
                func_global_asm_80713168();
                break;
            case GAME_MODE_END_SEQUENCE_DK_THEATRE:
                func_global_asm_80713088();
                break;
            case GAME_MODE_DK_THEATRE:
                func_global_asm_807130D4();
                break;
            case GAME_MODE_ADVENTURE:
                func_global_asm_80713C8C();
                break;
        }
    }
    switch (game_mode_copy) {
        case GAME_MODE_NINTENDO_LOGO:
        case GAME_MODE_OPENING_CUTSCENE:
            dl = func_global_asm_8071375C(dl);
            break;
        case GAME_MODE_DK_RAP:
            dl = func_global_asm_807138A4(dl);
            break;
        case GAME_MODE_DK_TV:
            dl = func_global_asm_807138CC(dl);
            break;
        case GAME_MODE_QUIT_GAME:
        case GAME_MODE_GAME_OVER:
            dl = func_global_asm_80713B40(dl);
            break;
        case GAME_MODE_ADVENTURE:
            dl = func_global_asm_80713DFC(dl);
            break;
        case GAME_MODE_MAIN_MENU:
            dl = func_global_asm_80713EA8(dl);
            break;
        case GAME_MODE_DK_THEATRE:
            break;
    }
    return dl;
}

// TODO: Why can't these return s32?
int gameIsInDKTVMode(void) {
    return game_mode == GAME_MODE_DK_TV
        || game_mode == GAME_MODE_UNKNOWN_4
        || game_mode_copy == GAME_MODE_DK_TV
        || game_mode_copy == GAME_MODE_UNKNOWN_4;
}

int gameIsInAdventureMode(void) {
    return game_mode_copy == GAME_MODE_ADVENTURE || game_mode == GAME_MODE_ADVENTURE;
}

int func_global_asm_80714360(void) {
    return game_mode_copy == GAME_MODE_UNKNOWN_8 || game_mode == GAME_MODE_UNKNOWN_8;
}

int gameIsInQuitGameMode(void) {
    return (game_mode_copy == GAME_MODE_QUIT_GAME || game_mode == GAME_MODE_QUIT_GAME) || (game_mode_copy == GAME_MODE_GAME_OVER || game_mode == GAME_MODE_GAME_OVER);
}

int gameIsInSnidesBonusGameMode(void) {
    return game_mode_copy == GAME_MODE_SNIDES_BONUS_GAME || game_mode == GAME_MODE_SNIDES_BONUS_GAME;
}

int gameIsInMysteryMenuMinigameMode(void) {
    return game_mode_copy == GAME_MODE_MYSTERY_MENU_MINIGAME || game_mode == GAME_MODE_MYSTERY_MENU_MINIGAME;
}

int gameIsInMainMenuMode(void) {
    return game_mode_copy == GAME_MODE_MAIN_MENU;
}

int func_global_asm_80714464(void) {
    return game_mode_copy == GAME_MODE_END_SEQUENCE
        || game_mode_copy == GAME_MODE_END_SEQUENCE_DK_THEATRE
        || game_mode == GAME_MODE_END_SEQUENCE
        || game_mode == GAME_MODE_END_SEQUENCE_DK_THEATRE;
}

void func_global_asm_807144B8(s8 arg0) {
    Maps map;
    s32 exit;

    D_global_asm_807445B8 = osGetTime();
    D_global_asm_80755340.unk10 = 0;
    func_global_asm_806C9AE0();
    func_global_asm_80731030(); // clearTemporaryFlags()
    func_global_asm_8060DC3C(arg0, 1);
    current_character_index[0] = 0; // DK
    if (func_global_asm_8060C6B8(0xD, 0, 0, current_file) || story_skip) {
        // Flag: Isles: Escape Cutscene
        if (isFlagSet(PERMFLAG_CUTSCENE_ISLES_FTCS, FLAG_TYPE_PERMANENT)) {
            map = MAP_DK_ISLES_OVERWORLD;
            exit = 0;
        } else {
            map = MAP_TRAINING_GROUNDS;
            exit = 1;
        }
    } else {
        D_global_asm_80755338 = 1;
        map = MAP_DK_ISLES_DK_THEATRE;
        D_global_asm_8075533C = 0;
        exit = 0;
    }
    func_global_asm_805FF4D8(map, exit); // initMapChange()
    game_mode = GAME_MODE_ADVENTURE;
}

void func_global_asm_8071458C(void) {
    Maps map;

    func_global_asm_806C9AE0();
    D_global_asm_80750AB8 = 0;
    if (D_global_asm_807552E4.unk0 == 0) {
        D_global_asm_80750AB8 = 1;
        map = MAP_KONG_BATTLE_BATTLE_ARENA;
    } else {
        map = D_global_asm_80755384[D_global_asm_807552E4.unk20];
    }
    func_global_asm_80712490(map, 0, GAME_MODE_ADVENTURE);
}

void func_global_asm_807145F8(void) {
    D_global_asm_80755324 = 1;
}

int func_global_asm_80714608(s32 arg0) {
    return (cc_number_of_players >= 2) && arg0 == D_global_asm_807552E4.unk0;
}

void func_global_asm_80714638(void) {
    func_global_asm_80712EDC();
    D_global_asm_807552E4.unk8 = 3;
}

void func_global_asm_80714660(void) {

}
