// hudPauseMenuUpdate: C from the decomp_dk64 repo (its src/global/ACDC0_pause_menu.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
// N64 NON_MATCHING link (tools/nm_link.py): .data at D_global_asm_80750584+0x4
#ifndef NMOFF_hudPauseMenuUpdate
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/boot/3D20_sprintf.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/104F0_eeprom.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B40_float_ceil.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2DE90_screen_wipe.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/ACDC0_pause_menu.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"

enum PauseIconKind {
    PAUSE_ICON_FADE = 0,
    PAUSE_ICON_FLY_IN = 1,
    PAUSE_ICON_FLY_IN_CAROUSEL = 2,
    PAUSE_ICON_ORBIT = 3,
    PAUSE_ICON_GROW_FADE = 4,
    PAUSE_ICON_ORBIT_SHADED = 5,
    PAUSE_ICON_WANDER = 6,
    PAUSE_ICON_FLY_IN_BOB = 7,
    PAUSE_ICON_ORBIT_BOB = 8,
    PAUSE_ICON_FLY_IN_BOB_MIRRORED = 9,
    PAUSE_ICON_CAROUSEL_SLOT = 10,
    PAUSE_ICON_LABEL_LEFT = 11,
    PAUSE_ICON_LABEL_RIGHT = 12,
    PAUSE_ICON_CHECK_FLY_IN = 13,
    PAUSE_ICON_CHECK_ORBIT = 14,
    PAUSE_ICON_ORBIT_PULSE = 15
};


enum PauseCounterFormat {
    PAUSE_COUNTER_PLAIN = 0,
    PAUSE_COUNTER_TWO_DIGIT = 1,
    PAUSE_COUNTER_CENTERED = 2
};


typedef struct HudTextEntry {
    /* 0x00 */ f32 flyX;
    /* 0x04 */ f32 flyY;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ s16 offsetX;
    /* 0x0E */ s16 offsetY;
    /* 0x10 */ s8 style;
    /* 0x11 */ u8 text[7];
} HudTextEntry;
 // size = 0x18

typedef struct HudTextList {
    /* 0x00 */ HudTextEntry entries[10];
} HudTextList;
 // size = 0xF0

enum PausePage {
    PAUSE_PAGE_INVENTORY = 0,
    PAUSE_PAGE_KONG_LEVEL = 1,
    PAUSE_PAGE_LEVEL_TOTALS = 2,
    PAUSE_PAGE_COLLECTIBLE_TOTALS = 3
};


typedef struct HudEntry {
    /* 0x00 */ f32 fade;
    /* 0x04 */ f32 carouselProgress;
    /* 0x08 */ s16 worldIndex[2];
    /* 0x0C */ s16 slideY[2];
    /* 0x10 */ s16 carouselAngle;
    /* 0x12 */ s8 page;
    /* 0x13 */ s8 nextPage;
    /* 0x14 */ s8 kong;
    /* 0x15 */ s8 buffer;
    /* 0x16 */ s8 fadeDir;
    /* 0x17 */ s8 menuRow;
    /* 0x18 */ u8 saved;
} HudEntry;



extern Gfx D_1000118;

extern Mtx D_2000180;

extern Mtx D_20000C0;


extern HudTextList *D_global_asm_807FC7F0[2];

extern s8 D_global_asm_807FC7F8[2];

extern Actor *gCurrentActorPointer;

extern Actor *gLastSpawnedActor;

extern Actor *gPlayerPointer;

extern u8 **D_global_asm_807FC7E0;

extern u8 **D_global_asm_807FC7E8;

extern s8 sPauseIconList;

extern u8 D_global_asm_807FC810;

extern f32 D_global_asm_807FC808;

extern s8 D_global_asm_8075052C;

extern s8 D_global_asm_807505D0;

extern s16 D_807FC82A;

extern s16 D_807FC838;

extern s16 D_global_asm_80744710[];

extern s16 gKongUnlockFlags[];

extern s8 D_global_asm_807505CC;

extern s8 D_global_asm_80750530[5];

extern s32 current_map;

extern s8 D_global_asm_807FC80E;

extern s8 D_global_asm_807FC8B9;

extern PlayerStruct *character_change_array;

extern s8 D_global_asm_8076A105;
f32 sqrtf(f32);


extern const char sLevelNameJungle[], sLevelNameTemple[], sLevelNameToy[], sLevelNameWreck[], sLevelNameForest[], sLevelNameCrystal[], sLevelNameSpooky[];

extern const char sLevelNameWorld[], sLevelNameHideout[], sLevelNameBonus[], sLevelNameMulti[], sLevelNameStory[], sLevelNameTest[], sLevelNameShared[];

extern EffectGridAsset gEffectSpriteDkHead, gEffectSpriteDiddyHead, gEffectSpriteLankyHead, gEffectSpriteTinyHead, gEffectSpriteChunkyHead;
extern const char *sLevelNames[14];
extern void *gKongIconSprites[5];
extern s8 D_global_asm_8075052C;
extern s8 D_global_asm_80750530[5];
extern s8 sPauseCarouselFrame;
extern u8 sPausePulseTable[14];
extern u8 sPauseKongColors[5][4];
extern s8 D_global_asm_80750560[9];
extern s16 sPauseCollectibleTotals[10];
extern s8 D_global_asm_80750580;
extern f32 D_global_asm_80750584[8];
extern PauseKongTables D_global_asm_807505A4;
extern s16 sPauseCrownFlags[10];
extern s8 D_global_asm_807505CC;
extern s8 D_global_asm_807505D0;
s32 hudFindLevelSlot(s8 levelId);



extern OSContPad *D_global_asm_807ECDEC;

extern u8 D_global_asm_807467E4;

extern s32 D_global_asm_8076A098;

extern u8 D_global_asm_8076A0AB;

extern f32 D_global_asm_807FC7FC;

extern s8 D_global_asm_80750580;

extern f32 D_global_asm_80750584[];

extern s8 D_global_asm_807FC800;

extern s16 D_global_asm_807FC802;

extern f32 D_global_asm_807FC804;

extern s8 D_global_asm_807FC80C;

extern s8 D_global_asm_807FC80D;

extern s16 D_global_asm_807FC83A;

extern s8 D_global_asm_807FC83C;

extern s8 D_global_asm_807FC8B8;



void hudPauseMenuUpdate(void) {
    static s8 sPauseSaveCooldown = 0;
    HudEntry *hud;
    s32 i;
    s32 diff;
    s32 flag;
    s32 moved;
    s32 buttons;
    s8 x;
    s8 stickY;
    s32 hubWorld;
    s32 step;
    s32 credits;

    hud = gCurrentActorPointer->customState;
    switch (current_map) {
        case MAP_JUNGLE_JAPES_MINECART:
        case MAP_ANGRY_AZTEC_RACE:
        case MAP_FRANTIC_FACTORY_RACE:
        case MAP_GLOOMY_GALLEON_RACE:
        case MAP_FUNGI_FOREST_MINECART:
        case MAP_CRYSTAL_CAVES_RACE:
        case MAP_CREEPY_CASTLE_MINECART:
        case MAP_CREEPY_CASTLE_RACE:
            D_global_asm_807505CC = 1;
            break;
        default:
            if (mapGetWorldIndex(current_map) == 9 || (D_global_asm_807FBB64 & 0x10000000)) {
                D_global_asm_807505CC = 2;
            } else {
                D_global_asm_807505CC = 0;
            }
            break;
    }
    if (!(gCurrentActorPointer->flags & 0x10)) {
        D_global_asm_807FC7E0 = malloc(0x6C);
        for (i = 0; i < 0x1B; i++) {
            D_global_asm_807FC7E0[i] = getTextString(0x24, i, 0);
        }
        D_global_asm_807FC7E8 = malloc(0x24);
        for (i = 0; i < 9; i++) {
            D_global_asm_807FC7E8[i] = getTextString(0x23, i, 0);
        }
        D_global_asm_8076A098++;
        D_global_asm_807FC7FC = character_change_array->camY;
        sPauseSaveCooldown = 0;
        D_global_asm_807FC8B8 = 0;
        D_global_asm_80750580 = 1;
        D_global_asm_807505D0 = 7;
        while (D_global_asm_807505D0 >= 0 && isFlagSet(D_global_asm_807505D0 + 0x1C5, 0) == 0) {
            D_global_asm_807505D0--;
        }
        D_global_asm_807505D0++;
        hud->page = PAUSE_PAGE_INVENTORY;
        hud->menuRow = 0;
        hud->fadeDir = -1;
        hud->fade = 1.0f;
        hud->carouselProgress = 0.0f;
        hud->kong = playerGetResolvedKongId(0);
        hubWorld = getLevelIndex(D_global_asm_8076A0AB, 1);
        hud->worldIndex[0] = hudFindLevelSlot(hubWorld);
        if (D_global_asm_807505D0 < hud->worldIndex[0]) {
            hud->worldIndex[0] = 0;
        }
        hud->worldIndex[1] = hud->worldIndex[0];
        hud->slideY[0] = 0;
        hud->slideY[1] = 0xF0;
        hud->buffer = 0;
        hud->carouselAngle = D_global_asm_807505A4.carouselAngle[hud->kong];
        D_global_asm_807FC800 = hud->kong;
        D_global_asm_807FC802 = 0;
        D_global_asm_807FC804 = 0.0f;
        D_global_asm_807FC808 = 0.0f;
        D_global_asm_807FC80D = D_global_asm_807FC80C = 0;
        D_global_asm_807FC7F0[0] = malloc(sizeof(HudTextList) * 2);
        D_global_asm_807FC7F0[1] = D_global_asm_807FC7F0[0] + 1;
        D_global_asm_807FC7F8[0] = 0;
        D_global_asm_807FC7F8[1] = 0;
        D_global_asm_8075052C = 0;
        D_global_asm_807FC80E = 1;
        hudPauseMenuRefreshTotals();
        hudPauseMenuBuildPage(hud, 0);
        global_properties_bitfield &= 0xFFFEFFCF;
        screenWipeStart(SCREEN_WIPE_BLUR);
    }
    if (hud->fade == 0.0f && D_global_asm_807FC8B8 == 0) {
        moved = hud->worldIndex[hud->buffer] != hud->worldIndex[1 - hud->buffer];
        buttons = *character_change_array->pressedButtonsPtr;
        if (moved == 0 && hud->carouselProgress == 0.0f && D_global_asm_807FC80C == D_global_asm_807FC80D) {
            if (buttons & 0x5000) {
                playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
                if (hud->page == PAUSE_PAGE_INVENTORY && hud->menuRow == 3) {
                    hud->menuRow = 2;
                } else {
                    hud->fadeDir = 1;
                    hud->nextPage = -1;
                }
                buttons = 0;
            }
            if (D_global_asm_807FC828[0] > 0) {
                flag = 0;
                if (buttons & 0x10) {
                    hud->nextPage = hud->page + 1;
                    if (hud->nextPage >= 4) {
                        hud->nextPage = 0;
                    }
                    flag = 1;
                } else if (buttons & 0x2000) {
                    hud->nextPage--;
                    if (hud->nextPage < 0) {
                        hud->nextPage = 3;
                    }
                    flag = 1;
                }
                if (flag != 0) {
                    hud->fadeDir = 1;
                    D_global_asm_8075052C = 0;
                    buttons = 0;
                    playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
                }
            }
        }
        switch (hud->page) {
            case PAUSE_PAGE_INVENTORY:
                if (hud->menuRow != 3) {
                    stickY = D_global_asm_807ECDEC->stick_y;
                    if (stickY < -0x32) {
                        if (D_global_asm_807FC80E == 0) {
                            hud->menuRow++;
                            buttons = 0;
                            if (hud->menuRow >= 3) {
                                hud->menuRow = 0;
                            }
                            playSound(0x2A0, 0x7FFF, 63.0f, 1.0f, 0, 0);
                        }
                        D_global_asm_807FC80E = 1;
                    } else if (stickY >= 0x33) {
                        if (D_global_asm_807FC80E == 0) {
                            hud->menuRow--;
                            buttons = 0;
                            if (hud->menuRow < 0) {
                                hud->menuRow = 2;
                            }
                            playSound(0x2A0, 0x7FFF, 63.0f, 1.0f, 0, 0);
                        }
                        D_global_asm_807FC80E = 1;
                    } else {
                        D_global_asm_807FC80E = 0;
                    }
                    if (buttons & 0x8000) {
                        if (hud->menuRow == 2) {
                            hud->menuRow = 3;
                        } else if (hud->menuRow == 1) {
                            if (D_global_asm_807505CC != 0) {
                                mapRequestTransition(current_map, 0);
                            } else if (hud->saved == 0) {
                                eepromSavePlayerData();
                                hud->saved = 1;
                            } else if (sPauseSaveCooldown == 0) {
                                playSound(0x23C, 0x7FFF, 63.0f, 1.0f, 0, 0);
                                sPauseSaveCooldown = 0x2D;
                            }
                        } else {
                            hud->fadeDir = 1;
                            hud->nextPage = -1;
                        }
                    }
                } else if (buttons & 0x8000) {
                    hubWorld = getLevelIndex(D_global_asm_8076A0AB, 1);
                    credits = hubWorld == 8 && menuGetTimerFlag() != 0;
                    D_global_asm_807FC8B8 = 1;
                    if (D_global_asm_807505CC == 0 && hubWorld != 7 && hubWorld != 0xD && hubWorld != 9 && credits == 0) {
                        if (hubWorld == 0xA) {
                            menuReturnToTitle();
                        } else if (mapIsLobby(current_map) == 0) {
                            if ((D_global_asm_807FBB64 & 1) && hubWorld == 8) {
                                setFlag(0x5C, 1, 2);
                                mapRequestTransition(MAP_DK_ISLES, 0xC);
                            } else if ((D_global_asm_807FBB64 & 1) && current_map != 0x3C) {
                                mapRequestTransition(MAP_TROFF_N_SCOFF, 2);
                            } else {
                                mapTransitionToWorldHub(hubWorld);
                            }
                        }
                    } else if (D_global_asm_807505CC != 0) {
                        if (D_global_asm_807505CC == 2) {
                            mapTransitionToPreviousOrExit();
                        } else {
                            mapCheckAutoTransition();
                        }
                    } else if (hubWorld == 7 || credits != 0) {
                        menuResetAndTransitionToCredits();
                    }
                }
                break;
            case PAUSE_PAGE_KONG_LEVEL:
                hud->carouselAngle = D_global_asm_807505A4.carouselAngle[D_global_asm_807FC800] + (s16)(D_global_asm_807FC804 * 0.5f * D_global_asm_807FC802);
                hud->carouselAngle &= 0xFFF;
                if (D_global_asm_807FC804 == 0.0f) {
                    D_global_asm_807FC802 = 0;
                    if (moved == 0) {
                        x = D_global_asm_807ECDEC->stick_x;
                        if (x < -0x28) {
                            do {
                                D_global_asm_807FC802 -= 0x333;
                                D_global_asm_807FC800 += 1;
                                if (D_global_asm_807FC800 >= 5) {
                                    D_global_asm_807FC800 = 0;
                                }
                            } while (D_global_asm_80750530[D_global_asm_807FC800] == 0);
                        } else if (x >= 0x29) {
                            do {
                                D_global_asm_807FC802 += 0x333;
                                D_global_asm_807FC800 -= 1;
                                if (D_global_asm_807FC800 < 0) {
                                    D_global_asm_807FC800 = 4;
                                }
                            } while (D_global_asm_80750530[D_global_asm_807FC800] == 0);
                        }
                        if (D_global_asm_807FC800 != hud->kong) {
                            D_global_asm_807FC804 = 2.0f;
                            playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
                        }
                    }
                } else {
                    D_global_asm_807FC804 -= 0.125f;
                    if (D_global_asm_807FC804 < 0.0f) {
                        D_global_asm_807FC804 = 0.0f;
                    }
                    hud->carouselProgress = D_global_asm_807FC804 - 1.0f;
                    if (hud->carouselProgress < 0.0f) {
                        hud->carouselProgress = -hud->carouselProgress;
                    }
                    hud->carouselProgress = 1.0f - hud->carouselProgress;
                    hud->carouselProgress *= 1.3f;
                    if (hud->carouselProgress > 1.2f && D_global_asm_807FC800 != hud->kong) {
                        hud->kong = D_global_asm_807FC800;
                        playSound(0x2C9, 0x7FFF, 63.0f, 1.25f, 0, 0);
                        hudPauseMenuBuildPage(hud, 1);
                    }
                    if (D_global_asm_807FC800 == hud->kong && hud->carouselProgress > 1.0f) {
                        hud->carouselProgress = 1.0f;
                    }
                }
                hudPauseMenuSlidePage(hud, moved, buttons);
                break;
            case PAUSE_PAGE_LEVEL_TOTALS:
                hud->carouselAngle += 0x28;
                hud->carouselAngle &= 0xFFF;
                hudPauseMenuSlidePage(hud, moved, buttons);
                break;
            case PAUSE_PAGE_COLLECTIBLE_TOTALS:
                diff = step = -mathAngleSignedDistance(D_global_asm_807FC80D * D_global_asm_807FC83A, hud->carouselAngle);
                flag = D_global_asm_807FC83A / 10; // FAKE: step limit reuses flag (a0, move a0,t5 at 0xc94); a dedicated s32 limit local grows frame 0x58->0x60 (credits holds the freed word)
                if (diff > 0) {
                    if (flag < diff) {
                        step = flag;
                    }
                    hud->carouselAngle += step;
                } else if (diff < 0) {
                    if (diff < -flag) {
                        step = -flag;
                    }
                    hud->carouselAngle += step;
                } else {
                    flag = 0;
                    x = D_global_asm_807ECDEC->stick_x;
                    if (x < -0x28) {
                        D_global_asm_807FC80D += 1;
                        if (D_global_asm_807FC80D >= D_global_asm_807FC83C) {
                            D_global_asm_807FC80D = 0;
                        }
                        flag = 1;
                    } else if (x >= 0x29) {
                        D_global_asm_807FC80D -= 1;
                        if (D_global_asm_807FC80D < 0) {
                            D_global_asm_807FC80D = D_global_asm_807FC83C - 1;
                        }
                        flag = 1;
                    }
                    if (flag != 0 && D_global_asm_807FC80D != D_global_asm_807FC80C) {
                        playSound(0x2C9, 0x7FFF, 63.0f, 1.0f, 0, 0);
                    }
                }
                hud->carouselAngle &= 0xFFF;
                flag = D_global_asm_807FC83A >> 1; // FAKE: half span reuses flag (a0, move a0,t9 at 0xdc0); a dedicated s32 half local grows frame 0x58->0x60 (credits holds the freed word)
                if (diff < 0) {
                    diff = -diff;
                }
                diff -= flag;
                if (diff < 0) {
                    diff = -diff;
                }
                if (flag < diff) {
                    diff = flag;
                }
                diff = flag - diff;
                hud->carouselProgress = diff / (f32)((f32)flag * 0.9);
                if (hud->carouselProgress > 1.0f && D_global_asm_807FC80D != D_global_asm_807FC80C) {
                    D_global_asm_807FC80C = D_global_asm_807FC80D;
                }
                break;
        }
    }
    if (hud->fadeDir == 1) {
        hud->fade += 0.13f;
        if (hud->fade > 1.3f) {
            hud->fade = 1.0f;
            if (hud->nextPage == -1) {
                hudFreeBuffers();
            } else {
                hud->page = hud->nextPage;
                hud->fadeDir = -1;
                hudPauseMenuBuildPage(hud, 0);
                playSound(0x2C9, 0x7FFF, 63.0f, 1.25f, 0, 0);
            }
        }
    } else if (hud->fade > 0.0f && D_global_asm_8075052C == 0) {
        hud->fade -= 0.2f;
        if (hud->fade < 0.0f) {
            hud->fade = 0.0f;
            D_global_asm_8075052C = 3;
            playSound(0x3C, 0x7FFF, 63.0f, 1.0f, 0, 0);
        }
    }
    sPauseSaveCooldown--;
    if (sPauseSaveCooldown < 0) {
        sPauseSaveCooldown = 0;
    }
    if (D_global_asm_807467E4 == 0x1C) {
        playSound(0x23C, 0x7FFF, 63.0f, 1.0f, 0, 0);
    }
    if (D_global_asm_8075052C != 0) {
        D_global_asm_8075052C -= 1;
        hud->fade = D_global_asm_80750584[D_global_asm_8075052C];
        character_change_array->camY = D_global_asm_807FC7FC + hud->fade * 100.0;
    }
    addActorToTextOverlayRenderArray(hudDrawDimOverlay, gCurrentActorPointer, 1);
    addActorToTextOverlayRenderArray(hudPauseMenuRender, gCurrentActorPointer, 5);
}
void hudFreeBuffers(void);
Gfx *hudSetupTextState(Gfx *dl);
extern const char sLevelNameJungle[7];
extern const char sLevelNameTemple[7];
extern const char sLevelNameToy[4];
extern const char sLevelNameWreck[6];
extern const char sLevelNameForest[7];
extern const char sLevelNameCrystal[8];
extern const char sLevelNameSpooky[7];
extern const char sLevelNameWorld[6];
extern const char sLevelNameHideout[8];
extern const char sLevelNameBonus[6];
extern const char sLevelNameMulti[6];
extern const char sLevelNameStory[6];
extern const char sLevelNameTest[5];
extern const char sLevelNameShared[7];



extern u8 D_global_asm_8076A0AB;

extern s8 sPauseCollectibleSlots[];

extern f32 sPauseCarouselSlotX[];

extern f32 sPauseCarouselSlotY[];

extern f32 sPauseCarouselSlotScale[];
Gfx *hudPauseMenuRender(Gfx *dl, Actor *actor);
Gfx *hudDrawCountPair(s16 x, s16 y, s16 n1, s16 n2, Gfx *dl, s8 flag, f32 scale);


extern s8 D_global_asm_807FC800;

extern f32 D_global_asm_807FC804;

extern s8 D_global_asm_807FC80D;

extern s16 D_global_asm_807FC83A;

extern s8 D_global_asm_807FC83C;

extern void *gKongIconSprites[];

extern EffectGridAsset gControlStickSprite;

extern EffectGridAsset gZButtonSprite;

extern EffectGridAsset gCDownButtonSprite;

extern EffectGridAsset gCUpButtonSprite;

extern EffectGridAsset gRButtonSprite;

extern EffectGridAsset gFairySprite;

extern EffectGridAsset gEffectSpriteKey;

extern EffectGridAsset gCrownSprite;

extern EffectGridAsset gEffectSpriteRareCoin;

extern EffectGridAsset gEffectSpriteNintendoCoin;

extern EffectGridAsset gEffectSpriteQuestionMark;

extern EffectGridAsset gEffectSpriteBananaBunchRainbow;

extern EffectGridAsset gCheckMarkSprite;
void hudPauseMenuBuildPage(HudEntry *hud, s32 refresh);
void hudPauseMenuSpawnIcon(HudEntry *hud, s32 sprite, s32 x, s32 y, f32 scale, u8 mode, s32 kind);
void hudPauseMenuAddCounter(HudEntry *hud, s16 x, s16 y, s16 dx, s16 dy, s32 value, s32 style, s32 format);
Gfx *hudDrawItemLabel(Gfx *dl, HudEntry *entry, s32 itemIndex);
Gfx *printText(Gfx *dl, s16 x, s16 y, f32 scale, void *text);
s32 hudPauseMenuSlidePage(HudEntry *hud, s32 sliding, s32 buttons);
void hudPauseMenuRefreshTotals(void);
Gfx *hudDrawDimOverlay(Gfx *dl, Actor *actor);


// Per-icon state hudPauseMenuSpawnIcon heapAllocs into the icon effect's allocation (f32 slots).
typedef struct {
    f32 kind;
    f32 buffer;
    f32 startX;
    f32 startY;
    union {
        f32 offsetX;   // kinds 1/2/7: fly-out x offset; kind 6: wander x offset (both added to startX)
        f32 baseScale; // default kinds: the spawn's scale (kinds 3/4/5/8/15 scale by it)
    };
    f32 offsetY;
    union {
        f32 baseScaleY;    // kinds 1/2/7: the effect's spawn scaleY (kind 7 wobbles around it)
        f32 wanderTargetX; // kind 6: x offset offsetX steps toward
    };
    f32 wanderTargetY;
    f32 wanderAngle;
    f32 wanderPause;
} HudIconState;
void hudPauseMenuIconUpdate(EffectNode *effect, u8 *done);
Gfx *hudDrawTextScreen(Gfx *dl, Actor *actor);
void hudSpawnTextScreen(u8 textId);
void hudFreeTextAndDespawn(void);
void hudTextScreenUpdate(void);
Gfx *hudDrawTwoOptionMenu(Gfx *dl, Actor *actor);
void hudTwoOptionMenuUpdate(void);

#endif
