#include "common.h"

extern s16 D_global_asm_80750AC4;
extern s16 D_global_asm_8076AEF2;
extern void *D_global_asm_8076D1F8;
extern u8 D_global_asm_807FBDC4;

// .data
static s32 D_bonus_8002D860[17] = {
    0x0E,
    0x0F,
    0x11,
    0x10,
    0x0D,
    0x12,
    0x13,
    0x15,
    0x16,
    0x17,
    0x18,
    0x19,
    0x1A,
    0x1B,
    0x1C,
    0x1D,
    0x1E,
};

typedef struct {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6[0x9 - 0x6];
    u8 unk9;
} A178_80024158;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
} A178_80024000;

typedef struct {
    u16 unk0;
    s16 unk2;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u16 unk18;
} A178_80024E38;

void func_global_asm_806A2A10(s32, s32, s32);
void func_global_asm_806C8E58(s16 arg0);

Gfx *func_bonus_80024000(Gfx *dl, Actor *arg1) {
    A178_80024000 *a178;
    a178 = arg1->unk178;
    if (func_global_asm_805FCA64()) {
        gSPDisplayList(dl++, &D_1000118);
        dl = func_global_asm_8070068C(dl);
        gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
        gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        dl = func_global_asm_806FE078(dl, a178->unk9, 8, 30.0f, 36.0f, 0.0f, 1.5f);
        dl = func_global_asm_8068DC54(dl, 0x26, 0x32, &a178->unk2, a178->unk4, &a178->unk8);
    }
    return dl;
}

void func_bonus_800240F0(void) {
    func_global_asm_8072707C(1, 0x40, 0);
    func_global_asm_8072707C(2, 0x40, 0);
    func_global_asm_8072707C(3, 0x40, 0);
    func_global_asm_8072707C(4, 0x40, 0);
    func_global_asm_8072707C(5, 0x40, 0);
}

void func_bonus_80024158(void) {
    s16 i;
    s32 pad;
    u8 sp6F;
    u8 sp6E;
    s16 pad1;
    char *aString;
    u8 boolVal2;
    u8 temp_v1_2;
    u8 boolVal1;
    char *bString;
    s16 temp_v0_2;
    MUSIC_E song;
    char *cString;
    s32 var_v1;
    s32 var_v2;
    A178_80024158 *a178;

    a178 = gCurrentActorPointer->unk178;
    initializeCharacterSpawnerActor();
    sp6F = *D_global_asm_807FDC9C[1].pad0;
    sp6E = D_global_asm_807FDC9C->unkA_u8[0];
    addActorRecolor(
        gPlayerPointer,
        gPlayerPointer->x_position,
        gPlayerPointer->y_position + 30.0f,
        gPlayerPointer->z_position,
        0xFF, 0xFF, 0xFF, 0xFF,
        0
    );
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        boolVal2 = FALSE;
        func_global_asm_80629174();
        D_global_asm_807FDC98->properties_bitfield |= 0x80;
        func_global_asm_806FB370(2, 0, 1);
        func_global_asm_806FB370(5, 0, 1);
        func_global_asm_806FB370(4, 0, 2);
        gCurrentActorPointer->control_state = 0;
        func_global_asm_806A2A10(0xDC, 0x2A, D_global_asm_807FDC9C->unkA_u8[1]);
        switch (sp6F) {
            case 14:
                func_global_asm_8063DA78(RandClamp(32767) % 4, 1, 1);
                // fallthrough
            case 0:
            case 4:
            case 13:
block_4:
                aString = getTextString(0x1A, 2, 1);
                boolVal2 = TRUE;
                break;
            case 15:
                func_global_asm_806C8E58(8);
                gCurrentPlayer->control_state = 0xC;
                gCurrentPlayer->control_state_progress = 0;
                playAnimation(gCurrentPlayer, 9);
                gCurrentPlayer->unkB8 = 0.0f;
                func_global_asm_806D03BC();
                goto block_4;
            case 1:
            case 10:
            case 12:
            case 16:
                a178->unk2 = 0;
                break;
            case 3:
                func_bonus_800240F0();
                break;
            case 5:
                func_bonus_800240F0();
                // fallthrough
            case 2:
            case 6:
            case 7:
            case 8:
            case 11:
                D_global_asm_80750AC4 = 0;
                aString = getTextString(0x1A, 3, 1);
                boolVal2 = TRUE;
                break;
            case 9:
                getSpawnerTiedActor((RandClamp(32767) % 8) + 0x11, 0)->unk15F = 1;
                break;
        }
        if (boolVal2) {
            a178->unk9 = func_global_asm_806FDB8C(1, aString, 8, 0.0f, 0.0f, 0.0f);
            func_global_asm_806FDAB8(a178->unk9, 0.0f);
            a178->unk4 = sp6E;
            a178->unk2 = sp6E;
        }
    }
    if (gCurrentActorPointer->control_state == 0) {
        for (i = 0; i < D_global_asm_807FBDC4; i++) {
            if (D_global_asm_807FBB70.unk258[i] == 3) {
                boolVal1 = TRUE;
                temp_v1_2 = D_global_asm_807FBB70.unk278[i]->unk2;
                switch (sp6F) {
                    case 0:
                        if (a178->unk4 != 0) {
                            if (a178->unk4 >= 2) {
                                aString = getTextString(0x1A, 0xF, 1);
                                bString = malloc(strlen(aString) + 5);
                                func_global_asm_8061134C(bString);
                                _sprintf(bString, "%d %s", a178->unk4, aString);
                            } else {
                                bString = getTextString(0x1A, 0x10, 1);
                            }
                            func_global_asm_8069D2AC(0, 0, 0x8C, bString, 0, 0x28, 8, 8);
                            boolVal1 = FALSE;
                        }
                        break;
                    case 16:
                        if ((a178->unk2 == 0) && (temp_v1_2 != 0x28)) {
                            func_global_asm_8069D2AC(0, 0, 0x8C, getTextString(0x1A, 0x17, 1), 0, 0x28, 8, 8);
                            boolVal1 = FALSE;
                        }
                        if (temp_v1_2 == 0x28) {
                            boolVal1 = FALSE;
                        }
                        break;
                    case 2:
                        boolVal1 = TRUE;
                        if (func_global_asm_806F8AD4(0xB, 0) < sp6E) {
                            if (a178->unk4 >= 2) {
                                aString = getTextString(0x1A, 0x11, 1);
                                cString = malloc(strlen(aString) + 5);
                                _sprintf(cString, "%d %s", sp6E - func_global_asm_806F8AD4(0xB, 0), aString);
                            } else {
                                cString = getTextString(0x1A, 0x12, 1);
                            }
                            func_global_asm_8069D2AC(0, 0, 0x8C, cString, 0, 0x28, 8, 8);
                            boolVal1 = FALSE;
                        }
                        break;
                    case 7:
                    case 8:
                    case 9:
                    case 11:
                    case 15:
                        boolVal1 = FALSE;
                        break;
                    case 12:
                    case 13:
                        boolVal1 = FALSE;
                        if (temp_v1_2 != 0x12) {
                            if (temp_v1_2 == 0x27) {
                                gCurrentActorPointer->unk15F++;
                                if (gCurrentActorPointer->unk15F >= 3) {
                                    boolVal1 = FALSE;
                                    func_global_asm_8063DA40(2, 0xA);
                                }
                            } else {
                                boolVal1 = FALSE;
                                func_bonus_800265C0(1, 1);
                            }
                        }
                        break;
                }
                if (boolVal1) {
                    func_bonus_800264E0(1, 0xE);
                    func_global_asm_80726EE0(0);
                }
            }
        }
    }
    if (gCurrentActorPointer->control_state == 0) {
        switch (sp6F) {
            case 15:
                func_global_asm_80724A20();
                // fallthrough
            case 4:
            case 11:
            case 13:
            case 14:
                if (a178->unk4 == 0) {
                    func_bonus_800264E0(1, 0xE);
                }
                // fallthrough
            case 0:
                if (a178->unk4 != MAX(0, sp6E - enemies_killed)) {
                    func_global_asm_806FDAB8(a178->unk9, MATH_PI_F);
                    a178->unk4 = MAX(0, sp6E - enemies_killed);
                }
                goto block_71;
            case 7:
            case 8:
                func_global_asm_80724A20();
                goto block_71;
            case 5:
                if ((current_map == MAP_SPLISH_SPLASH_SALVAGE_EASY) && (a178->unk4 == 1)) {
                    if (gCurrentActorPointer->control_state_progress == 0) {
                        gCurrentActorPointer->control_state_progress++;
                        func_global_asm_80641874(0, 0);
                        func_global_asm_80641874(1, 0);
                        func_global_asm_80641874(2, 0);
                    }
                }
                // fallthrough
            case 6:
                if (a178->unk4 == 0) {
                    func_bonus_800264E0(1, 0xE);
                }
                // fallthrough
            case 2:
                if (a178->unk4 != MAX(0, sp6E - func_global_asm_806F8AD4(0xB, 0))) {
                    func_global_asm_806FDAB8(a178->unk9, MATH_PI_F);
                    a178->unk4 = MAX(0, sp6E - func_global_asm_806F8AD4(0xB, 0));
                }
block_71:
                if (a178->unk0 >= 2) {
                    addActorToTextOverlayRenderArray(func_bonus_80024000, gCurrentActorPointer, 3);
                }
                break;
            case 9:
            case 10:
            case 12:
            case 16:
                func_global_asm_80724A20();
                break;
        }
    }
    switch (a178->unk0) {
        case 0:
            if (func_global_asm_80629148() != 0) {
                func_global_asm_80629174();
                if (D_global_asm_8076AEF2 == 0x11) {
                    func_global_asm_8070E8DC(2);
                }
                loadText(gCurrentActorPointer, 0, D_bonus_8002D860[sp6F]);
                a178->unk0++;
            }
            break;
        case 1:
            if (!(gCurrentActorPointer->object_properties_bitfield & 0x02000000)) {
                func_global_asm_8061CB08();
                func_global_asm_806A2B08(gCurrentActorPointer->unk11C);
                switch (current_map) {
                    case MAP_KROOL_BARREL_TINY_MUSHROOM_GAME:
                    case MAP_KROOL_BARREL_DK_TARGET_GAME:
                    case MAP_KROOL_BARREL_LANKY_MAZE:
                    case MAP_KROOL_BARREL_DIDDY_KREMLING_GAME:
                    case MAP_KROOL_BARREL_DIDDY_ROCKETBARREL_GAME:
                    case MAP_KROOL_BARREL_LANKY_SHOOTING_GAME:
                    case MAP_KROOL_BARREL_CHUNKY_HIDDEN_KREMLING_GAME:
                    case MAP_KROOL_BARREL_TINY_PONY_TAIL_TWIRL_GAME:
                    case MAP_KROOL_BARREL_CHUNKY_SHOOTING_GAME:
                    case MAP_KROOL_BARREL_DK_RAMBI_GAME:
                        song = MUSIC_117_HIDEOUT_HELM_BONUS_BARRELS;
                        break;
                    default:
                        if (sp6F != 0) {
                            if (sp6F != 1) {
                                song = MUSIC_8_BONUS_MINIGAMES;
                            } else {
                                song = MUSIC_89_STEALTHY_SNOOP;
                            }
                        } else {
                            song = MUSIC_82_MAD_MAZE_MAUL;
                        }
                        break;
                }
                playSong(song, 1.0f);
                a178->unk0++;
            }
            break;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x0:
            if (((sp6F == 1) || (sp6F == 0) || (sp6F == 2) || (sp6F == 0x10)) && (gPlayerPointer->y_position < 0.0f)) {
                func_bonus_800265C0(1, 1);
            } else if ((sp6F == 4) && (gPlayerPointer->y_position < -20.0f)) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x362, 0xFF, 0x7F, 0);
                func_bonus_800265C0(0, 1);
                playCutscene(gCurrentActorPointer, 1, 1);
            } else if (gPlayerPointer->control_state == 0x73) {
                if (sp6F == 1) {
                    func_bonus_800265C0(1, 0x13);
                } else {
                    func_bonus_800265C0(1, 1);
                }
            } else if ((sp6F == 3) && (gPlayerPointer->control_state == 0x31)) {
                func_bonus_800265C0(1, 0x14);
            } else if (gCurrentActorPointer->unk11C->control_state == 5) {
                if (sp6F == 3) {
                    func_bonus_800264E0(1, 0x15);
                } else {
                    func_bonus_800265C0(1, 0x16);
                }
            }
            break;
        default:
            break;
        case 0x1:
            gCurrentActorPointer->unk11C->control_state = 0;
            gCurrentActorPointer->control_state++;
            break;
        case 0x27:
            func_global_asm_806FDAB8(a178->unk9, MATH_PI_F);
            a178->unk4--;
            if (a178->unk4 == 0) {
                func_bonus_800264E0(1, 0xE);
            } else {
                gCurrentActorPointer->control_state = 0;
            }
            break;
        case 0x28:
            a178->unk2 = 1;
            gCurrentActorPointer->control_state = 0;
            break;
        case 0x37:
            func_bonus_800265C0(1, 1);
            break;
        case 0x12:
            func_bonus_800264E0(1, 0xE);
            break;
    }
}

Gfx *func_bonus_80024D3C(Gfx *dl, s32 arg1) {
    gSPDisplayList(dl++, &D_1000118);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    return dl;
}

// Returns a permanent flag index
s32 func_bonus_80024D8C(void) {
    switch (current_map) {
        case MAP_BATTLE_ARENA_BEAVER_BRAWL:
            return 0x261;
        case MAP_BATTLE_ARENA_KRITTER_KARNAGE:
            return 0x262;
        case MAP_BATTLE_ARENA_ARENA_AMBUSH:
            return 0x263;
        case MAP_BATTLE_ARENA_MORE_KRITTER_KARNAGE:
            return 0x264;
        case MAP_BATTLE_ARENA_KAMIKAZE_KREMLINGS:
            return 0x265;
        case MAP_BATTLE_ARENA_FOREST_FRACAS:
            return 0x266;
        case MAP_BATTLE_ARENA_BISH_BASH_BRAWL:
            return 0x267;
        case MAP_BATTLE_ARENA_PLINTH_PANIC:
            return 0x268;
        case MAP_BATTLE_ARENA_PINNACLE_PALAVER:
            return 0x269;
        case MAP_BATTLE_ARENA_SHOCKWAVE_SHOWDOWN:
            return 0x26A;
        default:
            return -1;
    }
}

void func_bonus_80024E38(void) {
    A178_80024E38 *a178;

    a178 = gCurrentActorPointer->unk178;
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        a178->unk0 = 0x12C;
        a178->unkA = 0;
        a178->unk8 = 0;
        func_global_asm_80737638(D_global_asm_8076D1F8, 0x1E6, 0, 0x40, 1.0f, 0x80, &a178->unk4);
        func_global_asm_806A2A10(0xDC, 0x2A, D_global_asm_807FDC9C->unkA_u8[1]);
        func_global_asm_8072707C(1, 0x40, 0x10);
        func_global_asm_8072707C(2, 0x40, 0x10);
        func_global_asm_8072707C(3, 0x40, 0x10);
        func_global_asm_8072707C(4, 0x40, 0x10);
        gCurrentActorPointer->control_state = 0;
        gCurrentActorPointer->control_state_progress = 0;
        func_global_asm_8061CC30();
        a178->unk18 = playCutscene(NULL, 0, 1);
    }
    switch (gCurrentActorPointer->control_state) {
        case 0:
            if (a178->unk18 != 0) {
                a178->unk18--;
            } else {
                func_global_asm_806A2B08(gCurrentActorPointer->unk11C);
                gCurrentActorPointer->control_state = 1;
            }
            break;
        case 1:
            if (gCurrentActorPointer->unk11C->control_state == 5) {
                func_global_asm_8069D2AC(0x81, 0, 0x78, getTextString(0x1A, 0x15, 1), 0, 0x28, 8, 8);
                func_global_asm_80726EE0(0);
                playSong(MUSIC_40_SUCCESS, 1.0f);
                func_global_asm_806A5DF0(0x56, 588.0f, 240.0f, 582.0f, 0, 0, func_bonus_80024D8C(), 0);
                gCurrentActorPointer->control_state = 2;
            }
            if (gPlayerPointer->control_state == 0x39) {
                func_global_asm_805FF898();
                func_global_asm_806C9974(0, 0x40);
                gCurrentActorPointer->control_state = 2;
            }
            break;
    }
    a178->unk0--;
    a178->unk8 = MAX(8000, a178->unk8 - 150);
    a178->unkA = MIN(a178->unk8, a178->unkA + 1000);
    func_global_asm_80737AC4(a178->unk4, 8, a178->unkA);
    if (extra_player_info_pointer->unk1F0 & 0xC0000) {
        if (a178->unk0 < 0x129) {
            a178->unk0 = 0x12C;
            if (extra_player_info_pointer->unk1F0 & 0x40000) {
                if (RandClamp(1000) & 1) {
                    playSound(0x1E7, 0x7FFF, 64.0f, 1.0f, 0x14, 0x80);
                } else {
                    playSound(0x1EA, 0x7FFF, 64.0f, 1.0f, 0x14, 0x80);
                }
            } else {
                playSound(0x1E8, 0x7FFF, 64.0f, 1.0f, 0x14, 0x80);
            }
        }
        a178->unk8 = MIN(0x7FFF, a178->unk8 + 18000);
        extra_player_info_pointer->unk1F0 &= 0xFFF3FFFF;
    }
    switch (a178->unk0) {
        case 0x0:
        case 0x14:
        case 0x28:
        case 0x3C:
        case 0x50:
            playSound(0x1E9, 0x7FFFU - ((u32)a178->unk0 * 150U), 64.0f, 1.0f, 0xA, 0x80);
            if (a178->unk0 == 0) {
                a178->unk0 = 0xC8;
            }
            break;
    }
}
