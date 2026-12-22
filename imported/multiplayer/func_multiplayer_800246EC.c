// func_multiplayer_800246EC: C from the decomp_dk64 repo (its src/multiplayer/0_match.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_multiplayer_800246EC
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/boot/3D20_sprintf.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/13A7A0_n_sndplayer.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/AA960_pickup_drops.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/multiplayer/0_match.h"

// Match controller state (actor +0x174 of the controller actor).
typedef struct MpControllerState {
    u64 startTime;
    s32 timeLeft;
    s32 timeLimit;
    s32 blinkTimer;
    char pad14[4];
    Actor *spawnerActor;
    s16 spawnerDelay;
    char pad1E[2];
    ViewportLayout *viewports[4];
    Mtx *hudScaleMtx;
    u32 sfxLastTick;
    u8 sfxStep;
    char pad39[3];
    struct GfSndState *ambientSound;
    s16 volumeTarget;
    s16 volume;
    void *glyphFull;
    void *glyphHalf;
    u8 crownSpawnDelay;
    char pad4D[3];
    struct EffectNode *hudIcons[8];
    u8 hudIconsShown;
} MpControllerState;


extern u8 D_global_asm_80750AB8;

extern s16 D_global_asm_80744490;

extern s16 D_global_asm_80744494;

extern u8 D_1000118[];

extern u8 D_20000C0[];


extern u8 cc_number_of_players;

extern s8 D_global_asm_8076A105;

typedef struct MpSpawnPoint {
    s16 x;
    s16 y;
    s16 z;
    s16 radius;
    s16 respawnTimer;
} MpSpawnPoint;


typedef struct MpMapEntry {
    s32 mapId;
    s32 count;
    MpSpawnPoint *items;
    s32 modelIds[5]; // -1 ends the list; mpResetMapModelStates reads at most 4
} MpMapEntry;


typedef struct MpHudIconTableEntry {
    void *asset;
    f32 scale;
    s32 param;
} MpHudIconTableEntry;


extern EffectGridAsset gEffectSpriteOrange;

extern EffectGridAsset gEffectSpriteCrate;
extern u8 mpSfxFlags;
extern MpSpawnPoint D_80026F74[1];
extern MpSpawnPoint D_80026F80[1];
extern MpSpawnPoint D_80026F8C[1];
extern MpSpawnPoint D_80026F98[1];
extern MpMapEntry mpMapSpawnTable[4];
extern MpHudIconTableEntry mpHudIconTable[2];


extern s32 current_map;

extern Actor *gCurrentActorPointer;

extern PlayerStruct *character_change_array;
Gfx *mpDrawTimer(Gfx *glistp, Actor *controller);
s32 mpCalcKillScore(PlayerInventory *score, s32 playerIndex);
s32 mpGetPlayerScore(s32 playerIndex);
void mpDetermineWinner(MpControllerState *controllerState);
void mpUpdateMatchTimer(void);
void mpCheckScoreLimit(void);
void mpCheckLastPlayerStanding(void);
Gfx *func_multiplayer_800245B0(Gfx *glistp, s16 *pX, s16 y, void *texture, s32 count);


Gfx *func_multiplayer_800246EC(Gfx *glistp, MpControllerState *controllerState, f32 spacing) {
    s16 glyphX;
    s32 i;
    s32 count;
    s32 half;
    s32 rem;
    s16 y;
    s32 alpha;
    ViewportLayout *viewport;
    PlayerInventory *inventory;

    gDPPipeSync(glistp++);
    gSPDisplayList(glistp++, &D_1000118);
    gDPSetRenderMode(glistp++, G_RM_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineMode(glistp++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gSPMatrix(glistp++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gDPSetTextureFilter(glistp++, G_TF_POINT);
    gDPSetTexturePersp(glistp++, G_TP_NONE);
    for (i = 0; i < cc_number_of_players; i++) {
        viewport = controllerState->viewports[i];
        alpha = 0xFF;
        if (character_change_array[i].viewFadingOut != 0) {
            alpha = character_change_array[i].actor->alpha;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            } else {
                alpha = character_change_array[i].actor->alpha & 0xFF;
            }
        }
        if (character_change_array[i].active == 0 || alpha == 0) {
            continue;
        }
        gDPSetPrimColor(glistp++, 0, 0, 255, 255, 255, alpha);
        inventory = &D_global_asm_807FC950[i];
        if (D_global_asm_80750AB8 == SPLIT_SCREEN_PER_PLAYER_VIEW) {
            glyphX = viewport->right - 0x30;
        } else {
            glyphX = (i + 1) * spacing - 20.0;
        }
        y = viewport->top + 8;
        if (inventory->health < 0) {
            count = 0;
        } else {
            count = inventory->health;
        }
        half = count / 2;
        if (half != 0) {
            glistp = func_multiplayer_800245B0(glistp, &glyphX, y, controllerState->glyphFull, half);
        }
        rem = count - half * 2;
        if (rem != 0) {
            glistp = func_multiplayer_800245B0(glistp, &glyphX, y, controllerState->glyphHalf, rem);
        }
    }
    return glistp;
}
Gfx *mpDrawPlayerScores(Gfx *glistp, Actor *controller);
Gfx *mpDrawPlayerViewportHud(Gfx *glist, Actor *controller);
Gfx *mpDrawHud(Gfx *glistp, Actor *controller);
MpMapEntry *mpFindCurrentMapEntry(void);
s32 mpRandomSpawnDelay(void);


extern EffectGridAsset gEffectSpriteDkCoin;
s32 mpUpdateScoreEffects(void);
s32 mpFindModelSlotByType(s32 slotType);
void mpUpdateCrownSpawns(MpControllerState *controllerState);
void mpUpdateItemSpawns(void);
void mpUpdateRandomSpawner(MpControllerState *controllerState);
void mpApplyPendingEffect(s32 playerIndex);
void mpResetMapModelStates(void);
void mpFreeHudIcons(MpControllerState *controllerState);


extern ALBank *D_global_asm_8076D1F8;

extern SchedStruct D_global_asm_80767A40;

extern u64 D_global_asm_807445B0;
void mpUpdate(void);
void mpSetFlags(u8 flags);


extern PlayerState *extra_player_info_pointer;
void mpResetPlayerOnRespawn(Actor *playerActor, PlayerState *kongState, PlayerInventory *playerScore);
void mpDeductDeathPenalty(PlayerState *kongState);
void mpDropCrownOnHit(u8 playerIndex, s8 delta);
void mpApplyDeathPenalty(s32 playerIndex);
s32 mpFindFurthestSpawn(s32 playerIndex);
void mpRespawnPlayer(Actor *playerActor, s32 playerIndex);
void mpCreditKill(u8 victimIndex, s8 delta);

#endif
