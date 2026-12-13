// func_menu_80030C14: C from the decomp_dk64 repo (its src/menu/3E10_screens.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_menu_80030C14
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/boot/3D20_sprintf.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/104F0_eeprom.h"
#include "proto/global/109660_background.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/1332B0_volume_trigger.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/13A7A0_n_sndplayer.h"
#include "proto/global/13C920_csp_output_mode.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/8F050_actor_config.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/ACDC0_pause_menu.h"
#include "proto/global/C4620_npc_kongs.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F600_controller_input.h"
#include "proto/menu/3E10_screens.h"

enum MenuUiFx {
    MENU_FX_INPUT_PROMPT = 0,
    MENU_FX_RING_LARGE = 2,
    MENU_FX_RING_MEDIUM = 3,
    MENU_FX_GROW_FADE = 4,
    MENU_FX_FADE = 5,
    MENU_FX_SPLINE = 6,
    MENU_FX_SPLINE_BOB = 7,
    MENU_FX_ERASE_SLIDER = 8,
    MENU_FX_FOLLOW_SUMMARY_TEXT = 9,
    MENU_FX_RING_SMALL = 10,
    MENU_FX_INPUT_PROMPT_LOWER = 11,
    MENU_FX_Z_PROMPT = 12,
    MENU_FX_INPUT_PROMPT_LOWEST = 13,
    MENU_FX_BOB_MIRRORED = 14,
    MENU_FX_KONG_SLOT = 15,
    MENU_FX_ROW_LAUNCH_PROMPT = 16,
    MENU_FX_ROW_TOGGLE_PROMPT = 17,
    MENU_FX_SPLINE_CLIPPED = 18,
    MENU_FX_INPUT_PROMPT_LOWER_IF_LOWEST = 19
};


enum MenuTitleStep {
    MENU_TITLE_INTRO = 0,
    MENU_TITLE_AUTO_ADVANCE = 4
};


enum MenuOp {
    MENU_OP_INIT = 0,
    MENU_OP_DRAW = 1,
    MENU_OP_UPDATE = 2
};


enum MenuKioskStep {
    MENU_KIOSK_RISE = 0,
    MENU_KIOSK_RISE_WAIT = 1,
    MENU_KIOSK_LAND = 2,
    MENU_KIOSK_IDLE = 3,
    MENU_KIOSK_PRESSED = 4,
    MENU_KIOSK_ENTER_START = 5,
    MENU_KIOSK_ENTERED = 6
};



enum MenuSoundItem {
    MENU_SOUND_OUTPUT_MODE = 0,
    MENU_SOUND_SFX_VOLUME = 1,
    MENU_SOUND_MUSIC_VOLUME = 2,
    MENU_SOUND_RESET_DEFAULTS = 3
};


enum MenuScreen {
    MENU_SCREEN_TITLE = 0,
    MENU_SCREEN_MAIN = 1,
    MENU_SCREEN_FILE_SELECT = 2,
    MENU_SCREEN_FILE_CONFIRM = 3,
    MENU_SCREEN_ERASE_SELECT = 4,
    MENU_SCREEN_ERASE_CONFIRM = 5,
    MENU_SCREEN_MP_MATCH_TYPE = 6,
    MENU_SCREEN_CHARACTER_SELECT = 7,
    MENU_SCREEN_SOUND_OPTIONS = 8,
    MENU_SCREEN_GAME_OPTIONS = 9,
    MENU_SCREEN_CHEATS = 10,
    MENU_SCREEN_MP_RESULTS = 11,
    MENU_SCREEN_HIGH_SCORES = 12
};


enum MenuMainItem {
    MENU_MAIN_ADVENTURE = 0,
    MENU_MAIN_SOUND_OPTIONS = 1,
    MENU_MAIN_MULTIPLAYER = 2,
    MENU_MAIN_CHEATS = 3,
    MENU_MAIN_GAME_OPTIONS = 4
};


enum MenuGameOptionItem {
    MENU_GAME_WIDESCREEN = 0,
    MENU_GAME_SKIP_CUTSCENES = 1,
    MENU_GAME_RESET_CONFIGS = 2,
    MENU_GAME_CAMERA_AUTO_ROTATE = 3,
    MENU_GAME_LANGUAGE = 4
};


enum MenuCheatRow {
    MENU_CHEAT_WARP = 0,
    MENU_CHEAT_MAP_CHARACTER = 1,
    MENU_CHEAT_LOADOUT = 2,
    MENU_CHEAT_EXTRA_CHARACTER = 3,
    MENU_CHEAT_FLAGS = 4
};


typedef struct MenuScreenState {
    f32 fade;
    f32 scroll;
    char pad8[4];
    s16 scrollY;
    s16 scrollTargetY;
    s16 unk10;
    s8 screen;
    s8 nextScreen;
    char pad14;
    s8 offsetIndex;
    s8 transitionPhase;
    s8 selection;
} MenuScreenState;



typedef struct MenuEffectTarget {
    f32 kind;
    f32 offsetIndex;
    f32 spawnX;
    f32 spawnY;
    f32 slideXOrScale;
    f32 slideY;
    f32 spawnScaleX;
} MenuEffectTarget;


typedef struct {
    s32 unk0;
    s32 unk4;
} BonusMenu_Pair;


typedef struct MenuMapExit { // map/exit pair of a cheats-menu warp
    s16 map;
    s16 exit;
} MenuMapExit;


typedef struct MenuMapCharacter { // map/character pair passed to menuSetupPlayerInventory
    s16 map;
    s16 characterId;
} MenuMapCharacter;


typedef struct MenuMapLoadout { // full menuSetupPlayerInventory argument row
    s16 map;
    s16 characterId;
    s8 inventory0;
    s8 inventory1;
    s8 inventory4;
    s8 shared;
} MenuMapLoadout;


typedef struct MenuUiRgba {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} MenuUiRgba;


extern const u8 D_80033BE0[];

extern const u8 D_80033BE4[];

extern const u8 D_80033BE8[];
extern s16 sMenuLastButtons;
extern s16 D_menu_80033674;
extern f32 sMenuCamShakeOffsets[8];
extern s8 barrel_visibility_timer;
extern f32 sMenuKioskOffsetY;
extern s16 sMenuCameraScriptPlayedMask;
extern s16 sMenuMainCameraScript[64];
extern s16 sMenuMainPlayerScriptIds[8];
extern s8 sMenuTitleAutoAdvanceFrames;
extern s8 D_menu_80033738;
extern f32 D_menu_8003373C[20];
extern f32 D_menu_8003378C[20];
extern MenuUiRgba D_menu_800337DC[5];
extern s8 sMenuMainSelectable;
extern s8 sMenuMainInputLockFrames;
extern s8 D_800337F8;
extern BonusMenu_Pair sMenuWeatherTriggerPayload;
extern s8 D_menu_80033804[5];
extern s32 D_menu_8003380C;
extern s32 D_menu_80033810;
extern s32 D_menu_80033814;
extern u8 sMenuCheatCodePos;
extern u16 sMenuCheatCodeButtons[7];
extern s32 D_menu_8003382C[2];
extern s32 D_menu_80033834[6];
extern u8 D_menu_8003384C[4];

enum MpLimitLabel {
    MP_LIMIT_LABEL_SURVIVAL = 0,
    MP_LIMIT_LABEL_TIME = 1,
    MP_LIMIT_LABEL_CROWNS = 2,
    MP_LIMIT_LABEL_PLAIN = 3
};
extern s8 sMenuMpLimitLabelKinds[8];
extern s32 D_menu_80033858;
extern s32 D_menu_8003385C[4];
extern s16 D_menu_8003386C[6];
extern u8 D_menu_80033878;
extern u8 sMenuResultsCharacters[24];
extern f32 D_menu_80033894[8];
extern s32 D_menu_800338B4[18];
extern s8 sMenuGameOptionCount;
extern MenuMapExit gMenuCheatWarps[14];
extern MenuMapLoadout gMenuCheatLoadouts[8];
extern MenuMapCharacter gMenuCheatMapCharacters[4];
extern s8 sMenuCheatOptionCounts[5];
extern s8 sMenuCheatFairiesRequired[5];
extern s16 sMenuCheatOptionMasks[5];
extern s16 sMenuCheatRowMask;
extern s8 D_menu_800339A8;
extern const u8 *sMenuHighScoreEditCursors[3];
extern MenuMapCharacter D_menu_800339B8[2];
extern s8 D_menu_800339C0;
extern u8 D_menu_800339C4[4];



extern s8 gAudioOutputMode;
void menuSetAudioMode(void);
void menuTitleScreenHandleInput(Actor *actor, s32 buttons);
Gfx *menuTitleScreenDraw(void *actor, Gfx *dl);


typedef struct MenuModelActor { // menu actors carry an extra pointer past Actor
    /* 0x000 */ Actor base;
    /* 0x178 */ s32 pad178;
    /* 0x17C */ s16 *model;
} MenuModelActor;


extern Actor *gCurrentActorPointer;

extern Actor *gLastSpawnedActor;

extern Actor *gPlayerPointer;
void menuResetCameraAndFlags(Actor *actor, s32 unused);



extern f32 menu_icon_transition_scale;

extern f32 sMenuMainEnterSpeed;

extern s16 sMenuCameraScriptTimer;

extern s8 sMenuCameraScriptPos;

extern s8 sMenuWeatherOn;

extern s8 sMenuBackgroundBlendOn;

extern f32 sMenuLightLevel;

extern f32 sMenuBackgroundBlend;

extern s8 gMenuScreenSelection[];
void menuUpdateMainScreen(Actor *actor, s32 buttons);


extern u8 **label_string_pointer_array;
Gfx *menuDrawMainScreenTitle(Actor *actor, Gfx *dl);


extern s8 sMenuNextElementBright;

extern EffectGridAsset gEffectSpriteGoldenBanana;

extern EffectGridAsset gControlStickSprite;

extern EffectGridAsset D_global_asm_80720CF0;

extern EffectGridAsset gFairySprite;

extern EffectGridAsset gCrownSprite;

extern EffectGridAsset gEffectSpriteHeadphones;

extern EffectGridAsset gEffectSpriteQuestionMark;

extern EffectGridAsset gEffectSpriteBarrelEnd;
void menuInitMainScreen(Actor *actor, s32 unused);
void menuMainScreenNoop(void);


extern s8 D_menu_80033F48;
void menuHandleSelectionInput(Actor *actor, s32 buttons);
Gfx *menuDrawAdventureFileSelectTitle(Actor *actor, Gfx *dl);


extern EffectGridAsset D_global_asm_80720D14;

extern EffectGridAsset gEffectSpriteOrange;
void menuInitAdventureFileSelect(Actor *actor, s32 unused);



extern u8 gFaultScreenEnabled;
void menuCheckCheatCodeSequence(void);


extern s8 D_menu_80033F48;
void menuHandleConfirmationInput(Actor *actor, s32 buttons);


extern f32 D_menu_80033F4C;

extern s8 D_menu_80033F51;
Gfx *func_menu_800291CC(Actor *actor, Gfx *dl);
s32 menuDecodePiAddressConstant(s32 offset);


extern void *gKongIconSprites[];

extern PauseKongTables D_global_asm_807505A4;

extern u32 gPlayTimeBaseSeconds;
void menuInitFileSummary(Actor *actor, s32 unused);
void menuHandleFileSelectInput(Actor *actor, s32 buttons);
Gfx *menuDrawFileSlotLabel(Actor *actor, Gfx *dl);
void menuInitFileSelect(Actor *actor, s32 unused);


extern EffectGridAsset D_global_asm_8071FBC8;

extern EffectGridAsset D_global_asm_8071FE08;

extern s8 D_menu_80033FAC;
void menuMysteryHandleInput(Actor *actor, s32 buttons);
Gfx *func_menu_8002A088(Actor *actor, Gfx *dl);
void menuMysteryInit(Actor *actor, s32 unused);


extern s8 D_global_asm_80744538;

extern s8 D_global_asm_8076A104;
void menuBossReplayHandleInput(Actor *actor, s32 buttons);
Gfx *menuDrawSubmenuRing(Actor *actor, Gfx *dl);


extern s8 D_global_asm_8076A100[];

extern s8 D_global_asm_8076A0E4[];

extern s8 gMenuCharacterVariantOwner[][4];
void func_menu_8002AA98(s32 playerIdx, s32 slotIdx);
void func_menu_8002AB28(s32 playerIdx);
void menuInitControllerSlots(Actor *actor, s32 unused);
s32 func_menu_8002ACD4(s32 playerIdx);
s32 func_menu_8002AD50(s32 playerIdx);


extern s8 D_menu_80033FAD;

extern s8 D_80744520;

extern s8 D_80744534;

extern s8 D_menu_80033FAE;

extern s8 D_menu_80033F50;

enum MenuReturnContext {
    MENU_RETURN_NONE = 0,
    MENU_RETURN_MAIN = 1,
    MENU_RETURN_MP_RESULTS = 2,
    MENU_RETURN_CHEAT_WARP = 3,
    MENU_RETURN_CHEAT_LOADOUT = 4,
    MENU_RETURN_CHEAT_MAP_CHARACTER = 5,
    MENU_RETURN_HIGH_SCORES_RAMBI = 6,
    MENU_RETURN_HIGH_SCORES_ENGUARDE = 7
};


extern u8 D_global_asm_80744514;

extern s8 D_menu_80033FAF;

extern s8 D_global_asm_8074451C;

extern u8 D_global_asm_80750ABC;

extern u8 D_global_asm_80750AC0;

extern u8 D_global_asm_807ECD09;

extern OSContPad D_global_asm_807ECD10[];
void func_menu_8002ADC8(Actor *actor, s32 buttons);



extern f32 menu_rotation_speed;

extern s8 D_menu_80033FAD;
Gfx *menuDrawCharacterSelect(Actor *actor, Gfx *dl);


typedef struct MenuCharacterKongState { // customState of the character-select kong actors
    Actor *parent; // parent menu actor
    s32 animFrame;
    s8 animSet;
} MenuCharacterKongState;

extern s8 D_menu_80033FAE;

extern s8 D_menu_80033FAF;

extern s16 gCheatFlags;

extern EffectGridAsset gCDownButtonSprite;

extern EffectGridAsset gCUpButtonSprite;

extern EffectGridAsset gStartButtonSprite;
void menuInitCharacterSelect(Actor *actor, s32 unused);
void menuMultiplayerResultsHandleInput(Actor *actor, s32 buttons);


extern u8 D_menu_80033F20[];

extern s16 D_80744524[];

extern s8 D_global_asm_8076A105;
Gfx *func_menu_8002C634(Actor *actor, Gfx *dl);



extern u8 D_menu_80033F24[];
void menuInitMultiplayerResults(Actor *actor, s32 unused);
void func_menu_8002CB18(void);


extern s8 gSfxVolume;

extern s8 gMusicVolume;
void menuHandleSoundOptionsInput(Actor *actor, s32 buttons);


extern s8 gAudioOutputMode;
Gfx *menuFormatOptionValues(Actor *actor, Gfx *dl);


extern EffectGridAsset gZButtonSprite;
void menuInitSoundOptions(Actor *actor, s32 unused);


extern s8 gWidescreenEnabled;

extern s8 gSkipCutscenes;

extern u8 D_global_asm_80744530;

extern u8 D_global_asm_807550C8;

extern u16 newly_pressed_input_copy;
void menuHandleGameOptionsInput(Actor *actor, s32 buttons);
Gfx *menuDrawGameOptions(Actor *actor, Gfx *dl);
void menuInitGameOptions(Actor *actor, s32 unused);



extern s8 gMenuCheatOptions[];
void menuHandleCheatsInput(Actor *actor, s32 buttons);
Gfx *menuDrawCheats(Actor *actor, Gfx *dl);
void menuInitCheats(Actor *actor, s32 unused);


extern MenuHighScoreEntry D_global_asm_80744548[];

extern MenuHighScoreEntry D_global_asm_80744568[];
void menuLoadHighScores(void);
void func_menu_8002EE18(void);


extern s8 D_menu_80033F60;

extern s8 D_menu_80033F61;
void func_menu_8002EF68(Actor *actor, s32 buttons);
extern const u8 D_80033BE0[4];
extern const u8 D_80033BE4[4];
extern const u8 D_80033BE8[8];


extern s8 D_menu_80033F60;

extern s8 D_menu_80033F61;

extern s16 gMinigameScore;
Gfx *menuDrawHighScoreTable(Actor *actor, Gfx *dl);


extern s8 D_menu_80033F60;
void menuInitHighScores(Actor *actor, s32 unused);


extern s8 D_menu_80033F61;
void menuInsertHighScore(void);



extern PlayerStruct *character_change_array;
void func_menu_8002F8EC(void);
Gfx *func_menu_8002F980(Gfx *dl, MenuScreenState *state, u8 **strTable, s32 itemCount, u32 *outIdx, s16 textFlag, f32 *outOffset, f32 posY, s16 enabledMask);


extern f32 D_menu_80033F68[];

extern f32 D_menu_80033F80[];

extern f32 D_menu_80033F98[];
Gfx *func_menu_8002FB88(Gfx *dl, s32 elemIdx, f32 posX, f32 posY, f32 scale);
void func_menu_8002FC1C(void *actor, MenuScreenState *state, s32 hasSfx);
void func_menu_8002FD38(MenuScreenState *state, s32 itemCount, s32 buttons);
void func_menu_8002FE08(MenuScreenState *state, s32 itemCount);


typedef struct MenuKioskState { // customState of the menu kiosk actors (gPlayerPointer and the kiosk pod)
    f32 homeX;
    f32 homeY;
    f32 homeZ;
    char padC[0x23C - 0xC];
    u16 phaseFrames;
} MenuKioskState;


extern void *sMenuUnusedBlock;

extern s8 sMenuUnusedFlag;
void menuInit(void);
void func_8003026C(void);


extern Gfx D_1000118;

extern Mtx D_20000C0;
Gfx *menuInitGfxState(Gfx *glistp, Actor *menuActor);



extern OSContPad *D_global_asm_807ECDEC;
Gfx *menuUpdateStateDispatch(Actor *actor, s32 opMode, Gfx *dl, s32 subArg);
f32 sqrtf(f32);
void func_menu_80030894(MenuScreenState *state, void *assetPtr, s32 posX, s32 posY, f32 elemScale, s32 flags, s32 fxType);


typedef struct MenuSparkleState { // malloc'd allocation of a menuSparkleParticleUpdate effect
    f32 vx;
    f32 vy;
    f32 ang;
    f32 dir;
} MenuSparkleState;


extern u8 D_global_asm_807444FC;
void menuSparkleParticleUpdate(EffectNode *spinner, u8 *isDone);



void func_menu_80030C14(EffectNode *elemActor, u8 *outFlag) {
    MenuScreenState *state = elemActor->data;
    MenuEffectTarget *target;
    f32 progress;
    f32 radius;
    f32 stepOrScale;
    s32 offsetY;
    s32 type;
    s32 t;
    s32 idx;
    s32 slot;
    s32 splineStep;
    s16 colorComponent;
    s16 alphaVal;

    if (elemActor->allocation != NULL) {
        target = elemActor->allocation;
        progress = state->fade;
        offsetY = (&state->scrollY)[(s32)target->offsetIndex] * 4.0;
        type = target->kind;

        switch (type) {
        case MENU_FX_SPLINE:
        case MENU_FX_SPLINE_BOB:
        case MENU_FX_SPLINE_CLIPPED: {
            idx = (s32)target->spawnX >> 2;
            slot = func_menu_8003155C(state, idx, &elemActor->x, &elemActor->y, &stepOrScale, &colorComponent, &alphaVal);
            elemActor->scaleX = target->slideXOrScale * stepOrScale * 4.0f;
            elemActor->scaleY = elemActor->scaleX;
            if (type == MENU_FX_SPLINE_BOB) {
                t = (object_timer * 0x78) & 0xFFF;
                elemActor->y += mathSinF(t) * 10.0f;
            }
            if (type == MENU_FX_SPLINE_CLIPPED) {
                elemActor->red = colorComponent;
                elemActor->green = colorComponent;
                elemActor->blue = colorComponent;
                elemActor->alpha = alphaVal;
                elemActor->minX = character_change_array->rect[0];
                elemActor->maxX = character_change_array->rect[2];
                if (elemActor->y < 360.0) {
                    if ((f64)elemActor->x < 640) {
                        elemActor->maxX = 0x78;
                    } else {
                        elemActor->minX = 0xC8;
                    }
                }
                if (menu_icon_transition_scale != 0.0 && slot == 0) {
                    elemActor->maxX = 0;
                }
            }
            break;
        }
        case MENU_FX_GROW_FADE:
        case MENU_FX_FADE:
        case MENU_FX_ERASE_SLIDER:
            progress = 1.0 - state->fade;
            if (progress < 0.0f) {
                progress = 0.0f;
            }
            if (progress > 1.0f) {
                progress = 1.0f;
            }
            elemActor->alpha = (s32)(progress * 255.0f);
            if (type == MENU_FX_GROW_FADE) {
                elemActor->scaleX = target->slideXOrScale * progress * 4.0;
                elemActor->scaleY = elemActor->scaleX;
            }
            progress = 0;
            elemActor->y = target->spawnY + offsetY;
            if (type == MENU_FX_ERASE_SLIDER) {
                D_menu_80033FAC = 0;
                t = D_global_asm_807ECDEC->stick_x;
                if (t >= 0xB) {
                    elemActor->x += t;
                    if (elemActor->x > 960.0f) {
                        elemActor->x = 960.0f;
                        D_menu_80033FAC = 1;
                    }
                } else if (t < -0xA) {
                    elemActor->x += t;
                    if (elemActor->x < 320.0f) {
                        elemActor->x = 320.0f;
                        D_menu_80033FAC = 1;
                    }
                } else {
                    elemActor->x = (elemActor->x - 640.0) * 0.9 + 640.0;
                }
            } else {
                elemActor->x = target->spawnX;
            }
            break;
        case MENU_FX_INPUT_PROMPT:
        case 1:
        case MENU_FX_FOLLOW_SUMMARY_TEXT:
        case MENU_FX_INPUT_PROMPT_LOWER:
        case MENU_FX_Z_PROMPT:
        case MENU_FX_INPUT_PROMPT_LOWEST:
        case MENU_FX_BOB_MIRRORED:
        case MENU_FX_ROW_LAUNCH_PROMPT:
        case MENU_FX_ROW_TOGGLE_PROMPT:
        case MENU_FX_INPUT_PROMPT_LOWER_IF_LOWEST:
            if (type != MENU_FX_INPUT_PROMPT && type != MENU_FX_INPUT_PROMPT_LOWER && type != MENU_FX_INPUT_PROMPT_LOWER_IF_LOWEST && type != MENU_FX_INPUT_PROMPT_LOWEST && type != MENU_FX_BOB_MIRRORED) {
                progress *= 0.5f;
                progress += state->scroll;
                progress = 2.0f * progress - 1.0f;
                if (progress < 0.0f) {
                    progress = -progress;
                }
                progress = 1.0f - progress;
                if (progress < 0.0f) {
                    progress = 0.0f;
                }
            }
            elemActor->x = target->slideXOrScale * progress + target->spawnX;
            elemActor->y = target->slideY * progress + target->spawnY + offsetY;
            if (type == MENU_FX_FOLLOW_SUMMARY_TEXT) {
                elemActor->y = D_menu_80033F4C - 140.0f;
            }
            if (type == MENU_FX_Z_PROMPT) {
                elemActor->y += D_menu_80033674;
            }
            if (type == MENU_FX_INPUT_PROMPT) {
                if (offsetY < -0x3BC) {
                    elemActor->scaleY = 0.0f;
                } else {
                    elemActor->scaleY = elemActor->scaleX;
                }
            }
            if (type == MENU_FX_INPUT_PROMPT_LOWER || type == MENU_FX_INPUT_PROMPT_LOWER_IF_LOWEST) {
                elemActor->y += 960;
                if (offsetY >= -3 || offsetY < -0x77C) {
                    elemActor->scaleY = 0.0f;
                } else {
                    elemActor->scaleY = elemActor->scaleX;
                }
            }
            if (type == MENU_FX_INPUT_PROMPT_LOWEST) {
                elemActor->y += 1920.0f;
                if (offsetY >= -0x3C3) {
                    elemActor->scaleY = 0.0f;
                } else {
                    elemActor->scaleY = elemActor->scaleX;
                }
            }
            if (type == MENU_FX_BOB_MIRRORED) {
                t = (object_timer * 0x78) & 0xFFF;
                elemActor->y += mathSinF(t) * 10.0f;
            }
            if (type == MENU_FX_INPUT_PROMPT_LOWER_IF_LOWEST && (D_menu_80033FAD == 4 || D_menu_80033FAD == 1 || D_global_asm_8076A104 == 1)) {
                elemActor->x = -400.0f;
            }
            if (type == MENU_FX_ROW_LAUNCH_PROMPT && state->selection >= 3) {
                elemActor->x = -400.0f;
            }
            if (type == MENU_FX_ROW_TOGGLE_PROMPT && state->selection < 3) {
                elemActor->x = -400.0f;
            }
            break;
        case MENU_FX_RING_LARGE:
        case MENU_FX_RING_MEDIUM:
        case MENU_FX_RING_SMALL: {
            idx = target->spawnX;
            switch (type) {
            case MENU_FX_RING_LARGE:
                splineStep = 4;
                stepOrScale = 1024.0f;
                radius = 65.0f;
                break;
            case MENU_FX_RING_MEDIUM:
                splineStep = 3;
                stepOrScale = 1365.0f;
                radius = 55.0f;
                break;
            case MENU_FX_RING_SMALL:
                splineStep = 2;
                stepOrScale = 2048.0f;
                radius = 50.0f;
                break;
            }
            idx *= (s32)stepOrScale;
            idx -= state->selection * (s32)stepOrScale;
            idx -= (s32)(state->scroll * stepOrScale);
            t = (s16)idx;
            elemActor->x = 160.0f - mathSinF(t) * radius;
            elemActor->y = 120.0f - mathCosF(t) * radius;
            if (func_menu_800317E8(state, elemActor->x, elemActor->y, &elemActor->x, &elemActor->y, splineStep, 0, 1.0f) == (s32)target->spawnX) {
                stepOrScale = 1.1f;
            } else {
                stepOrScale = 0.825f;
            }
            progress = 0.0f;
            elemActor->x *= 4.0f;
            elemActor->y *= 4.0f;
            elemActor->scaleX = target->slideXOrScale * 4.0f * stepOrScale;
            elemActor->scaleY = elemActor->scaleX;
            break;
        }
        case MENU_FX_KONG_SLOT: {
            idx = target->spawnX;
            elemActor->x = D_menu_80033F68[idx];
            elemActor->y = D_menu_80033F80[idx];
            elemActor->scaleX = D_menu_80033F98[idx];
            elemActor->scaleY = D_menu_80033F98[idx];
            D_menu_80033F68[idx] = -200.0f;
            D_menu_80033F80[idx] = -200.0f;
            if (D_menu_80033804[idx] == 0) {
                elemActor->red = (D_menu_800337DC + idx)->r;
                elemActor->green = (D_menu_800337DC + idx)->g;
                elemActor->blue = (D_menu_800337DC + idx)->b;
            }
            break;
        }
        }
        if (progress > 1.0f || state->fade > 1.0f) {
            *outFlag = 1;
        }
    }
}
s32 func_menu_8003155C(MenuScreenState *state, s32 index, f32 *outPosX, f32 *outPosY, f32 *outScale, s16 *outColor, s16 *outAlpha);
s32 func_menu_800317E8(MenuScreenState *state, f32 baseX, f32 baseY, f32 *outPosX, f32 *outPosY, s32 count, s8 mode, f32 factor);
f32 func_menu_80031980(f32 *coeffs, f32 t, f32 *outDeriv);
void menuActorStateDispatch(void);




extern s16 gBgScrollShakeY;

extern EffectGridAsset gEffectSpriteBarrelDebrisDark;
void menuUpdateKioskActor(void);
void func_menu_80032024(void);
s32 func_menu_800322D0(s32 fileSlot);
s32 menuCalculateGamePercentage(void);
void menuLoadTextTable(void);

#endif
