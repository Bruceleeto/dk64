// hudTwoOptionMenuUpdate: C from the decomp_dk64 repo (its src/global/ACDC0_pause_menu.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_hudTwoOptionMenuUpdate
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
void hudPauseMenuUpdate(void);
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


void hudTwoOptionMenuUpdate(void) {
    s32 i;
    u16 btn;

    if (!(gCurrentActorPointer->flags & 0x10)) {
        D_global_asm_807FC7E0 = malloc(0x10);
        i = 0;
        do {
            D_global_asm_807FC7E0[i] = getTextString(0x24, i, 0);
            i++;
        } while (i != 4);
        global_properties_bitfield &= ~0x10030;
        screenWipeStart(SCREEN_WIPE_BLUR);
        D_global_asm_807FC80E = 0;
        gCurrentActorPointer->optionCursor = 0;
    }
    i = D_global_asm_807FC8B9;
    if (character_change_array[i].contPad->stick_y >= 0x33 || character_change_array[i].contPad->stick_y < -0x32) {
        if (!(D_global_asm_807FC80E & 1)) {
            gCurrentActorPointer->optionCursor = 1 - gCurrentActorPointer->optionCursor;
            D_global_asm_807FC80E |= 1;
            playSound(0x2A0, 0x7FFF, 63.0f, 1.0f, 0, 0);
        }
    } else {
        D_global_asm_807FC80E &= ~1;
    }
    btn = *character_change_array[i].pressedButtonsPtr;
    if (btn & 0x8000) {
        if (gCurrentActorPointer->optionCursor == 0) {
            global_properties_bitfield |= 0x10070;
            for (i = 0; i < 4; i++) {
                heapFreeDeferred(D_global_asm_807FC7E0[i]);
            }
            heapFreeDeferred(D_global_asm_807FC7E0);
        } else if (gCurrentActorPointer->optionCursor == 1) {
            D_global_asm_8076A105 = -1;
            menuReturnToTitleWithMode3();
            gCurrentActorPointer->optionCursor = 2;
        }
    }
    addActorToTextOverlayRenderArray(hudDrawDimOverlay, gCurrentActorPointer, 1);
    addActorToTextOverlayRenderArray(hudDrawTwoOptionMenu, gCurrentActorPointer, 5);
}

#endif
