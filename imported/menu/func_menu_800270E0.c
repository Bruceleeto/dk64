// func_menu_800270E0: C from the decomp_dk64 repo (its src/menu/1AF0_shop.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_menu_800270E0
#include "common.h"
#include "proto/boot/3D20_sprintf.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/104F0_eeprom.h"
#include "proto/global/10D2D0_health_hud.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/C4620_npc_kongs.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F600_controller_input.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/menu/1AF0_shop.h"
#include "sched.h"

enum ShopCaptionFade {
    SHOP_CAPTION_HIDDEN = 0,
    SHOP_CAPTION_FADE_IN = 1,
    SHOP_CAPTION_FADE_OUT = 2
};


enum CrankyShopPhase {
    CRANKY_PHASE_SHOP = 0,
    CRANKY_PHASE_REWARD = 255
};


enum CrankyArenaRewardState {
    CRANKY_REWARD_INTRO_TEXT = 0,
    CRANKY_REWARD_AWAIT_EXIT = 1,
    CRANKY_REWARD_EXITED = 2,
    CRANKY_REWARD_PROGRESS_TEXT = 3,
    CRANKY_REWARD_GRANT_TEXT = 4,
    CRANKY_REWARD_AWAIT_GRANT_TEXT = 5,
    CRANKY_REWARD_CELEBRATE = 6,
    CRANKY_REWARD_CLOSING_TEXT = 7
};


enum MenuShopPurchaseStep {
    SHOP_PURCHASE_STEP_AWAIT_SIGNAL = 0,
    SHOP_PURCHASE_STEP_PROMPT_OPEN = 1,
    SHOP_PURCHASE_STEP_PROMPT = 5,
    SHOP_PURCHASE_STEP_CONFIRMED = 10,
    SHOP_PURCHASE_STEP_DECLINED = 15
};


enum MenuShopOfferStep {
    SHOP_OFFER_STEP_SHOW_TEXT = 0,
    SHOP_OFFER_STEP_AWAIT_TEXT = 1
};


enum MenuShopMode {
    SHOP_MODE_OFFER = 0,
    SHOP_MODE_PURCHASE = 1,
    SHOP_MODE_DIALOGUE = 2,
    SHOP_MODE_EXITING = 3
};


enum MenuShopItemSlot {
    SHOP_SLOT_MOVES = 0,
    SHOP_SLOT_SLAM = 1,
    SHOP_SLOT_WEAPON = 2,
    SHOP_SLOT_AMMO_BELT = 3,
    SHOP_SLOT_INSTRUMENT = 4
};


enum MenuShopExitingStep {
    SHOP_EXITING_STEP_AWAIT_TEXT = 0,
    SHOP_EXITING_STEP_CHECK_REFILL = 1,
    SHOP_EXITING_STEP_AWAIT_REFILL_TEXT = 2,
    SHOP_EXITING_STEP_LEAVE = 3,
    SHOP_EXITING_STEP_AWAIT_SIGNAL = 4,
    SHOP_EXITING_STEP_DONE = 10
};


enum MenuShopDialogueStep {
    SHOP_DIALOGUE_STEP_SHOW_TEXT = 0,
    SHOP_DIALOGUE_STEP_AWAIT_TEXT = 1,
    SHOP_DIALOGUE_STEP_AWAIT_SIGNAL = 2
};


typedef struct MenuShopState {
    char pad0[4];
    s16 price;
    char pad6[4];
    u8 submenuEntered;
    s8 itemSlot;
    u8 hubWorld;
    u8 mode;
    u8 step;
    u8 nextMode;
    u8 melonsBefore;
    u8 itemLevel;
    u8 requirementUnmet;
} MenuShopState;


// Shop actors (Cranky/Funky/Candy): one component.
typedef struct MenuShopActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ MenuShopState *shop;
} MenuShopActor;


typedef struct {
    s16 slot;
    s16 level;
    s16 price;
} MenuShopOffer;

typedef struct { s16 unk0; s16 font; } MenuWidgetTextStyle;

typedef struct {
    s32 id[2];
} MenuTextIdPair;
extern MenuShopOffer D_menu_80033260[35];
extern MenuShopOffer D_menu_80033334[35];
extern MenuShopOffer D_menu_80033408[35];
extern u8 gShopInstrumentMelons[8];
extern u16 D_menu_800334E4[4];
extern u16 gShopCrankyTextLines[10];
extern u16 gShopCandyTextLines[10];
extern u16 gShopFunkyTextLines[10];
extern u16 gShopFunkyAmmoBeltTextLines[10];
extern MenuWidgetTextStyle D_menu_8003353C[2];
extern s32 D_menu_80033544[5][4][2];
extern s32 D_menu_800335E4[4][2];
extern s32 D_menu_80033604[5];
extern s32 D_menu_80033618[4];
extern s32 D_menu_80033628[3];
extern s32 D_menu_80033634[5];
extern s32 D_menu_80033648[5];
extern MenuTextIdPair D_menu_8003365C;
s32 func_menu_80025AF0(MenuShopState *state, s32 bitOffset);
extern const u16 D_menu_80033A50[5][4];
extern const u16 gShopCrankySlamTextIds[4];


extern Gfx D_1000118[];

extern Mtx D_20000C0;
Gfx *menuDrawShopCostPrompt(Gfx *dl, MenuShopActor *actor);



typedef struct {
    u8 *text[2];
    u8 alpha;
    char pad9[7];
    Mtx mtx[2];
    s32 timer;
    MenuShopActor *shopActor;
} MenuWidgetState;


extern Actor *gCurrentActorPointer;
void menuSetBitgridValue(MenuShopState *state, s32 slot);
void menuSetBitgridBit(MenuShopState *state, s32 slot);
void menuApplyUpgradeToAllKongs(MenuShopState *state, u8 asBit);


extern PlayerStruct *character_change_array;
void func_menu_80025E04(MenuShopState *state, u8 *inventory);



extern u8 D_global_asm_8076A0AB;
void func_menu_80025FB4(MenuShopState *state, u8 *inventory, s32 firstVisit);
s32 menuGetOptionAvailability(MenuShopState *state, s32 hasSecondAction);
s32 menuIsSpecialMovePurchased(MenuShopState *state);
void menuResetSubmenuState(MenuShopState *state, s32 *outAvailability);
void menuFormatShopPurchaseText(MenuShopState *state, void *inventory, s32 hasSecondAction);
void menuDispatchSubmenuAction(MenuShopState *state, u8 *inventory, s32 firstVisit);



extern Actor *gPlayerPointer;
s32 func_menu_800266F0(MenuShopState *state, u8 *inventory, s32 flagId);
void func_menu_80026804(MenuShopState *state, u8 *inventory);
void menuUpdateShopPurchaseStep(MenuShopState *state, u8 *inventory);
void func_menu_80026B28(MenuShopState *state, void *inventory, s32 flagId);
void menuUpdateShopExitingStep(MenuShopState *state, u8 *inventory, s32 flagId);
void func_menu_80027028(MenuShopState *state, u8 *inventory, s32 flagId);


extern s32 current_map;


void func_menu_800270E0(void) {
    s32 i;
    s32 count;
    s32 camPathId;
    MenuShopState *st;
    s32 pad;
    u8 *inventory;
    s32 flagId;
    s32 scriptId;

    initializeCharacterSpawnerActor();
    if (current_map == MAP_CRANKYS_LAB) {
        st = ((MenuShopActor *)gCurrentActorPointer)->shop;
        inventory = D_global_asm_807FC950[0].kong[current_character_index[0]].upgrades;
        if (!(gCurrentActorPointer->flags & 0x10)) {
            if (isFlagSet(0x180, 0) != 0) {
                gCurrentActorPointer->subState = CRANKY_PHASE_SHOP;
            } else {
                gCurrentActorPointer->subState = CRANKY_PHASE_REWARD;
            }
        }
        if (gCurrentActorPointer->subState != CRANKY_PHASE_REWARD) {
            flagId = 0x17F;
            if (getLevelIndex(D_global_asm_8076A0AB, 0) != 7) {
                flagId = 0x177;
            }
            scriptId = 0x26E;
            if (!(gCurrentActorPointer->flags & 0x10)) {
                if (func_menu_800266F0(st, inventory, flagId) != 0) {
                    scriptId = 0x26F;
                }
                playActorAnimation(gCurrentActorPointer, scriptId);
            }
            func_menu_80027028(st, inventory, flagId);
        } else {
            if (!(gCurrentActorPointer->flags & 0x10)) {
                st->hubWorld = 7;
                if (isFlagSet(0x17F, 0) == 0) {
                    playActorAnimation(gCurrentActorPointer, 0x26E);
                    playCutscene(0, 5, 1);
                    gCurrentActorPointer->state = CRANKY_REWARD_INTRO_TEXT;
                    setFlag(0x64, 1, 2);
                } else {
                    count = 0;
                    i = 0;
                    do {
                        count += isFlagSet(i + 0x182, 0) != 0;
                        i++;
                    } while (i != 4);
                    if (count != 4) {
                        camPathId = 0;
                        gCurrentActorPointer->state = CRANKY_REWARD_PROGRESS_TEXT;
                    } else {
                        camPathId = 6;
                        gCurrentActorPointer->state = CRANKY_REWARD_GRANT_TEXT;
                        st->itemSlot = SHOP_SLOT_SLAM;
                        st->price = 0;
                        st->itemLevel = 1;
                        func_menu_80025E04(st, inventory);
                        setFlag(0x180, 1, 0);
                    }
                    playerWaypointPathStartPacked(gPlayerPointer, gCurrentActorPointer, 0, 0x1B);
                    playCutscene(0, camPathId, 1);
                    currentActorClearFlag();
                    playActorAnimation(gCurrentActorPointer, 0x26E);
                }
            }
            switch (gCurrentActorPointer->state) {
            case CRANKY_REWARD_INTRO_TEXT:
                if (currentActorTestClearFlag() != 0) {
                    loadText(gCurrentActorPointer, 8, 0x1C);
                    gCurrentActorPointer->state = CRANKY_REWARD_AWAIT_EXIT;
                }
                break;
            case CRANKY_REWARD_AWAIT_EXIT:
                if (!(gCurrentActorPointer->flags & 0x02000000)) {
                    playerResumeLocomotion(gPlayerPointer);
                    currentActorClearFlag();
                    playCutscene(0, 1, 1);
                    mapTransitionToPreviousOrExit();
                    gCurrentActorPointer->state = CRANKY_REWARD_EXITED;
                }
                break;
            case CRANKY_REWARD_PROGRESS_TEXT:
                if (currentActorTestClearFlag() != 0) {
                    loadText(gCurrentActorPointer, 8, 0x1D);
                    gCurrentActorPointer->state = CRANKY_REWARD_AWAIT_EXIT;
                }
                break;
            case CRANKY_REWARD_GRANT_TEXT:
                if (currentActorTestClearFlag() != 0) {
                    loadText(gCurrentActorPointer, 8, 0x1E);
                    gCurrentActorPointer->state = CRANKY_REWARD_AWAIT_GRANT_TEXT;
                }
                break;
            case CRANKY_REWARD_AWAIT_GRANT_TEXT:
                if (!(gCurrentActorPointer->flags & 0x02000000)) {
                    camResumePath();
                    gCurrentActorPointer->state = CRANKY_REWARD_CELEBRATE;
                }
                break;
            case CRANKY_REWARD_CELEBRATE:
                if (currentActorTestClearFlag() != 0) {
                    setAction(0x52, 0, 0);
                    global_properties_bitfield &= ~0x10030;
                    character_change_array->actor->flags |= 0x40000000;
                    gCurrentActorPointer->state = CRANKY_REWARD_CLOSING_TEXT;
                    currentActorClearFlag();
                    playCutscene(character_change_array->actor, 2, 1);
                }
                break;
            case CRANKY_REWARD_CLOSING_TEXT:
                if (currentActorTestClearFlag() != 0) {
                    global_properties_bitfield |= 0x10030;
                    D_global_asm_80750AC8 = 0xF;
                    loadText(gCurrentActorPointer, 8, 0x1F);
                    gCurrentActorPointer->state = CRANKY_REWARD_AWAIT_EXIT;
                }
                break;
            }
        }
    }
    if (gCurrentActorPointer->flags & 0x10000000) {
        initializeCharacterSpawnerActor();
        actorScriptedCommandUpdate();
    }
    renderActor(gCurrentActorPointer, 0);
}
s32 menuDecodeAddressConstant(s32 val);
void menuUpdateCandyShopActor(void);
void menuUpdateFunkyShopActor(void);



extern Mtx D_2000180;
Gfx *func_menu_80027808(Gfx *dl, Actor *widgetActor);
void func_menu_80027988(void);
void menuUpdateOverlayWidgetActor(void);

#endif
