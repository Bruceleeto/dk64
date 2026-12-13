// func_menu_80027988: C from the decomp_dk64 repo (its src/menu/1AF0_shop.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_menu_80027988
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
void func_menu_800270E0(void);
s32 menuDecodeAddressConstant(s32 val);
void menuUpdateCandyShopActor(void);
void menuUpdateFunkyShopActor(void);



extern Mtx D_2000180;
Gfx *func_menu_80027808(Gfx *dl, Actor *widgetActor);



void func_menu_80027988(void) {
    MenuWidgetState *widget = gCurrentActorPointer->customState;
    s32 done = 0;
    MenuShopState *st = NULL;
    f32 mA[4][4];
    f32 mB[4][4];
    MenuTextIdPair textIds;
    s32 i;
    s32 lineHeight;

    if (widget->shopActor == NULL) {
        widget->shopActor = (MenuShopActor *)getSpawnerTiedActor(1, 0);
    }
    if (widget->shopActor != NULL) {
        st = widget->shopActor->shop;
    }
    if (st != NULL) {
        if (!(gCurrentActorPointer->flags & 0x10)) {
            textIds = D_menu_8003365C;
            guScaleF(mA, 0.6f, 0.6f, 1.0f);
            guTranslateF(mB, 640.0f, 800.0f, 0.0f);
            guMtxCatF(mA, mB, mA);
            guMtxF2L(mA, &widget->mtx[0]);
            lineHeight = textGetFontHeight(D_menu_8003353C[1].font);
            guTranslateF(mB, 0.0f, lineHeight * 4, 0);
            guMtxCatF(mA, mB, mA);
            guMtxF2L(mA, &widget->mtx[1]);
            if (st->itemSlot == SHOP_SLOT_MOVES) {
                for (i = 0; i < 2; i++) {
                    textIds.id[i] = D_menu_80033544[current_character_index[0]][st->itemLevel][i];
                }
            } else if (st->itemSlot == SHOP_SLOT_SLAM) {
                for (i = 0; i < 2; i++) {
                    textIds.id[i] = D_menu_800335E4[st->itemLevel][i];
                }
            } else if (st->itemSlot == SHOP_SLOT_WEAPON) {
                widget->timer = 0x82;
                if (st->itemLevel >= 2) {
                    textIds.id[0] = D_menu_80033618[st->itemLevel];
                } else {
                    textIds.id[0] = D_menu_80033604[current_character_index[0]];
                }
            } else if (st->itemSlot == SHOP_SLOT_AMMO_BELT) {
                widget->timer = 0x82;
                textIds.id[0] = D_menu_80033628[st->itemLevel];
            } else if (st->itemSlot == SHOP_SLOT_INSTRUMENT) {
                widget->timer = 0x82;
                if (st->itemLevel == 1) {
                    textIds.id[0] = D_menu_80033634[current_character_index[0]];
                } else if (st->requirementUnmet == 0) {
                    textIds.id[0] = D_menu_80033648[st->itemLevel];
                } else {
                    textIds.id[0] = 0x32;
                }
            }
            for (i = 0; i < 2; i++) {
                if (textIds.id[i] >= 0) {
                    widget->text[i] = getTextString(0x27, textIds.id[i], 0);
                } else {
                    widget->text[i] = NULL;
                }
            }
        }
        if (widget->timer != 0) {
            widget->timer--;
            if (widget->timer == 0) {
                done = 1;
            }
        }
        switch (widget->timer) { // NUMERIC: frames left of the 130-frame caption timer: fade in at 120, fade out at 30
        case 0x78:
            gCurrentActorPointer->state = SHOP_CAPTION_FADE_IN;
            break;
        case 0x1E:
            gCurrentActorPointer->state = SHOP_CAPTION_FADE_OUT;
            break;
        }
        switch (gCurrentActorPointer->state) {
        case SHOP_CAPTION_FADE_IN:
            widget->alpha += (0xFF - widget->alpha > 0x10) ? 0x10 : 0xFF - widget->alpha;
            break;
        case SHOP_CAPTION_FADE_OUT:
            widget->alpha -= (widget->alpha > 0x10) ? 0x10 : widget->alpha;
            break;
        }
        if (done == 0) {
            if (gCurrentActorPointer->state != SHOP_CAPTION_HIDDEN) {
                addActorToTextOverlayRenderArray(func_menu_80027808, gCurrentActorPointer, 3);
            }
            if (gCurrentActorPointer->actorType == 0x140) {
                renderActor(gCurrentActorPointer, 0);
            }
        } else {
            deleteActor(gCurrentActorPointer);
        }
    }
}
void menuUpdateOverlayWidgetActor(void);

#endif
