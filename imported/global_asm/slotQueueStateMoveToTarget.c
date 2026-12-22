// slotQueueStateMoveToTarget: C from the decomp_dk64 repo (its src/global/FCCD0_slot_queue.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_slotQueueStateMoveToTarget
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/boot/3D20_sprintf.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/17B40_float_ceil.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"



extern Actor *gCurrentActorPointer;

extern Actor *gLastSpawnedActor;

extern Actor *gCurrentPlayer;

extern Actor *gPlayerPointer;

extern PlayerStruct *character_change_array;

extern u8 cc_number_of_players;

extern u8 cc_player_index;

extern s32 current_map;

extern u8 D_global_asm_8076A0AB;

extern u8 D_global_asm_8076A0B1;

extern s16 D_global_asm_80744490;

extern s16 D_global_asm_80744494;

extern u8 D_global_asm_807444FC;




/* A sprite (type 1) or label (type 0) node hanging off a slot's nodes list. */
typedef struct SlotQueueNode {
    s32 type;
    f32 dirX;
    f32 dirY;
    s32 delay;
    s16 fade;
    u8 pad12[2];
    void *data;
    struct SlotQueueNode *next;
} SlotQueueNode;


/* A sprite node's data (0xC bytes). */
typedef struct SlotQueueEffectNode {
    u8 alpha;
    u8 pad1;
    s16 phase;
    u8 wave;
    u8 pad5[3];
    EffectNode *effect;
} SlotQueueEffectNode;


/* A label node's data (0x88 bytes): screen position plus one translate matrix per gfx buffer. */
typedef struct SlotQueueLabel {
    s32 x;
    s32 y;
    Mtx mtx[2];
} SlotQueueLabel;



enum SlotState {
    SLOT_STATE_HIDDEN = 0,
    SLOT_STATE_FADE_IN = 1,
    SLOT_STATE_COUNT = 2,
    SLOT_STATE_FADE_OUT = 3
};


/* One queue entry; D_global_asm_80754280 holds 15 per player (0x2D0 bytes). */
typedef struct SlotQueueSlot {
    u16 *value;
    u16 shown;
    u8 visible;
    u8 timer;
    s32 x;
    s32 y;
    f32 worldX;
    f32 worldY;
    f32 worldZ;
    u8 pending;
    u8 pad1D[3];
    s32 state;
    s32 showArg;
    SlotQueueNode *nodes;
    u8 displayMode;
    u8 locked;
    u8 pad2E[2];
} SlotQueueSlot;
extern SlotQueueSlot *D_global_asm_80754280;


typedef struct SlotQueueMaskNode {
    s32 flags;
    struct SlotQueueMaskNode *next;
} SlotQueueMaskNode;
extern SlotQueueMaskNode *gSlotQueueMaskList;
extern s32 gSlotQueueResourceKong;
SlotQueueSlot *slotQueueGetAddress(u8 player);
void slotQueueAnglesToViewPoint(f32 pitch, f32 yaw, f32 *outX, f32 *outY, f32 *outZ);
void slotQueueGetPosition(s32 slot, f32 *x, f32 *y, f32 *z);
void slotQueueUpdateGoldenBananaTotal(u8 player);



extern s16 gCheatFlags;

extern u16 gMinigameCoinCount;
void slotQueueInit(s32 reset);
void slotQueueSetShownValue(u8 slot, u8 player, s32 value);
s32 slotQueueGetValue(u8 index, u8 player);
void slotQueueUpdate(s32 slot, u8 show, s32 delay);
void slotQueueStaggerNodeDelays(s32 slot);
void slotQueueClearFlags(s32 HUDItemIndex, s32 arg1);
void slotQueueCancel(s32 HUDItemIndex, s32 arg1);
void slotQueueSetIconAlpha(u8 *alpha, s32 count, s32 slot);
s32 countBananaFairies(void);
u16 slotQueueGetMaxValue(s32 slot, s32 player);
void changeCollectableCount(s32 slot, u8 player, s16 delta);
void bitfieldSetMappedFlag(u16 *bits, s32 map);
void bitfieldClearMappedFlag(u16 *bits, s32 map);
u8 bitfieldHasMappedFlag(u16 bits, s32 map);
void slotQueueNormalizeSpriteScale(EffectNode *effect, s32 slot);
void slotQueueReleaseSlot(s32 slot);
void slotQueueReleaseAll(void);
void slotQueueAllocSpriteNode(SlotQueueNode **link);
void slotQueueAllocLabelNode(SlotQueueNode **link);
void effectSetDirection(SlotQueueNode *node, u32 slot);
void effectSpawnSprite(SlotQueueNode *node, s32 slot, f32 x, f32 y, s32 param);
void slotQueueSpawnNodes(s32 slot);



extern f32 gSlotQueueKongIconX[];

extern f32 gSlotQueueKongIconY[];

extern f32 gSlotQueueKongIconScale[];
void effectSpriteUpdatePosition(EffectNode *effect, u8 *done);


extern void *gKongIconSprites[];
void slotQueueInitEffectSprites(s32 slot);
void slotQueueSpawnSingleNode(s32 slot);



extern Gfx D_1000118;

extern Mtx D_2000080;

extern u8 gSlotQueueLabelAlpha;
Gfx *slotQueueDrawLabel(s32 slot, SlotQueueNode *node, Gfx *gfx);


extern PauseKongTables D_global_asm_807505A4;

extern Gfx D_2000180;
Gfx *slotQueueDrawPlayerLabels(s32 slot, SlotQueueNode *node, Gfx *gfx);
Gfx *slotQueueNodeUpdate(s32 slot, SlotQueueNode *node, s32 index, Gfx *gfx);
Gfx *slotQueueStateFadeIn(s32 slot, Gfx *gfx);
s32 slotQueueGetCountStep(s32 arg0);



Gfx *slotQueueStateMoveToTarget(s32 slot, Gfx *gfx) {
    s32 index;
    SlotQueueNode *node;
    u8 reached;
    u16 *value;
    s32 target;
    s32 step;
    s32 shown;
    s32 dist;

    node = D_global_asm_80754280[slot].nodes;
    index = 0;
    value = D_global_asm_80754280[slot].value;
    if (value != NULL) {
        reached = *value == D_global_asm_80754280[slot].shown;
    } else {
        reached = 1;
    }
    while (node != NULL) {
        gfx = slotQueueNodeUpdate(slot, node, index, gfx);
        if (node->type == 1) {
            index++;
        }
        node = node->next;
    }
    if (reached == 0) {
        if (*D_global_asm_80754280[slot].value == 0) {} // FAKE: hoists the *value load above the null test
        if (D_global_asm_80754280[slot].value != NULL) {
            target = *D_global_asm_80754280[slot].value;
            shown = D_global_asm_80754280[slot].shown;
            step = slotQueueGetCountStep(slot);
            if ((((target - shown) > 0) ? (target - shown) : -(target - shown)) < step) {
                dist = (((target - shown) > 0) ? (target - shown) : -(target - shown));
                step = dist;
            }
            D_global_asm_80754280[slot].shown += (((target - shown) >= 0) ? 1 : -1) * step;
        }
        reached = *D_global_asm_80754280[slot].value == D_global_asm_80754280[slot].shown;
    }
    if ((D_global_asm_80754280[slot].timer == 0) && (reached != 0)) {
        D_global_asm_80754280[slot].state = SLOT_STATE_FADE_OUT;
        slotQueueStaggerNodeDelays(slot);
        if (slot == SLOT_GOLDEN_BANANAS) {
            slotQueueCancel(SLOT_GOLDEN_BANANA_TOTAL, 5);
        }
        return gfx;
    } else if ((D_global_asm_80754280[slot].timer != 0) && (D_global_asm_80754280[slot].visible == 0)) {
        D_global_asm_80754280[slot].timer = D_global_asm_80754280[slot].timer - 1;
    }
    return gfx;
}
Gfx *slotQueueStateFadeOut(s32 slot, Gfx *gfx);
Gfx *slotQueueBuildDisplayList(Gfx *gfx);
void slotQueueSelectPlayerResource(u8 player);


extern EffectGridAsset gEffectSpritePeanut, gEffectSpritePineapple, D_global_asm_80720268, gEffectSpriteGrape, gEffectSpriteCoinRed, gEffectSpriteCoinGreen, gEffectSpriteCoinBlue, gEffectSpriteCoinYellow, gEffectSpriteCoinPurple, gEffectSpriteFilm, gEffectSpriteOrange, gEffectSpriteCrystal, gEffectSpriteGoldenBanana, gEffectSpriteBananaMedal, gEffectSpriteBananaRed, gEffectSpriteBananaGreen, gEffectSpriteBananaBlue, gEffectSpriteBananaYellow, gEffectSpriteBananaPurple, gEffectSpriteCoconut, gEffectSpriteDkCoin, gEffectSpriteBlueprintBlue, gEffectSpriteFeather, gEffectSpriteGuitar, gEffectSpriteBongos, gEffectSpriteSaxophone, gEffectSpriteTriangle, gEffectSpriteTrombone, gEffectSpriteBlueprintRed, gEffectSpriteBlueprintGreen, gEffectSpriteBlueprintYellow, gEffectSpriteBlueprintPurple, gEffectSpriteCandyHead, gEffectSpriteCrankyHead, gEffectSpriteFunkyHead, D_8072145C, gEffectSpriteDkHead, gEffectSpriteDiddyHead, gEffectSpriteLankyHead, gEffectSpriteTinyHead, gEffectSpriteChunkyHead;
void *slotQueueGetSpriteAsset(s32 slot);
void slotQueuePushActiveMask(void);
void slotQueueClearAllFlags(void);
void slotQueueReset(void);
void slotQueuePopActiveMask(void);
void slotQueueSetDisplayMode(u8 slot, u8 player, u8 mode);
u8 slotQueueGetDisplayMode(u8 slot, u8 player);
s32 inventoryGetGoldenBananaTotal(void);

#endif
