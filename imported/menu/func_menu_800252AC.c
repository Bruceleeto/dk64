// func_menu_800252AC: C from the decomp_dk64 repo (its src/menu/0_main_state.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_menu_800252AC
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "proto/boot/3D20_sprintf.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/104F0_eeprom.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/ACDC0_pause_menu.h"
#include "proto/global/C4620_npc_kongs.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/menu/0_main_state.h"

enum MenuStateStep {
    MENU_STATE_STEP_SHOW_TEXT = 0,
    MENU_STATE_STEP_AWAIT_TEXT = 1,
    MENU_STATE_STEP_AWAIT_SIGNAL = 2,
    MENU_STATE_STEP_HUB_CAM_FIRST = 3
};


enum MenuStateOptionsStep {
    MENU_STATE_OPTIONS_AWARD = 0,
    MENU_STATE_OPTIONS_OVERLAY = 1,
    MENU_STATE_OPTIONS_EXITED = 2,
    MENU_STATE_OPTIONS_PROGRESS_GRID = 3,
    MENU_STATE_OPTIONS_FIRST_ENTRY = 4,
    MENU_STATE_OPTIONS_LAUNCHED = 55
};


enum MenuStateMode {
    MENU_STATE_MODE_FIRST_VISIT = 0,
    MENU_STATE_MODE_NONE_PENDING = 1,
    MENU_STATE_MODE_ALL_AWARDED = 2,
    MENU_STATE_MODE_AWARD_PENDING = 3,
    MENU_STATE_MODE_OPTIONS = 4,
    MENU_STATE_MODE_BONUS_DURATION = 5
};


// The menu actor's 0x180 component: the medal menu's state machine and its falling effect.
typedef struct MenuState {
    /* 0x00 */ u8 mode;
    /* 0x01 */ u8 step;
    /* 0x02 */ u8 medalCount;
    /* 0x03 */ char pad3[3];
    /* 0x06 */ u8 fallState;
    /* 0x07 */ char pad7[1];
    /* 0x08 */ struct EffectNode *fallingEffect;
    /* 0x0C */ f32 velX;
    /* 0x10 */ f32 velY;
    /* 0x14 */ f32 velZ;
    /* 0x18 */ s8 prevStickY; // stick y of the previous frame (menuUpdateOptionsState)
    /* 0x19 */ s8 allMedals;
    /* 0x1A */ u8 pendingMedals;
} MenuState;


extern u8 D_global_asm_8076A0AB;
extern u8 menuReturnFromOption;
extern s32 menuHubCamPaths[14][6];
extern s32 menuMedalCsModels[8];
extern u8 menuOptionTargetStates[12];
extern Mtx *D_menu_800330D0;
extern Vtx *D_menu_800330D4;
extern s16 menuShowProgressGrid;
extern Vtx menuFrameVtxTemplate[20];
extern s16 menuGridEdgeY[4];
extern u8 menuGridRowColors[48];
extern s8 D_menu_80033258;
void menuStartNextCamPath(MenuState *menu);



extern EffectGridAsset D_global_asm_80720268;
void menuSpawnFallingEffect(MenuState *menu);
void menuUpdateFallingActor(MenuState *menu);


extern Actor *gPlayerPointer;
void menuExit(void);


// Per-type view of the menu actor: components after the 0x174 customState (the s16 slide offset).
typedef struct MenuRenderActor {
    Actor base;
    /* 0x178 */ void *unk178;
    /* 0x17C */ ScriptedActorState *scriptState; // actorScriptedCommandUpdate
    /* 0x180 */ MenuState *menuState;
} MenuRenderActor;

extern Actor *gCurrentActorPointer;
void menuMainStateStep(MenuState *menu, s32 playVoice);
void menuTransitionStep();


extern u8 D_1000118[];

extern u8 D_20000C0[];

extern u8 D_2000180[];
Gfx *menuDrawOptionsOverlay(Gfx *glist, MenuRenderActor *actor);


extern OSContPad *D_global_asm_807ECDEC;

extern u8 cc_player_index;
void menuUpdateOptionsState(MenuState *menu);
void menuProcessOptionInput(MenuState *menu);


extern s16 D_global_asm_8076AEF2;
void menuDispatchAction(void);

extern Vtx *D_80033F10;
void menuUpdateProgressGrid(void);


extern u8 D_global_asm_807444FC;


Gfx *func_menu_800252AC(Gfx *g, MenuRenderActor *actor) {
    s32 pad;
    void *tex;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s16 *pSlideY = actor->base.customState;
    Vtx *v;
    s32 k;
    f32 mf[4][4];
    s8 allCollected;

    gDPPipeSync(g++);
    gSPDisplayList(g++, D_1000118);
    gDPSetCycleType(g++, G_CYC_2CYCLE);
    gDPSetRenderMode(g++, G_RM_NOOP, G_RM_OPA_SURF2);
    gDPSetPrimColor(g++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPSetCombineMode(g++, G_CC_MODULATEIA, G_CC_MODULATEIA_PRIM2);
    gSPMatrix(g++, D_20000C0, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    guTranslateF(mf, 8.0f, *pSlideY, 0.0f);
    guMtxF2L(mf, &D_menu_800330D0[D_global_asm_807444FC]);
    gSPMatrix(g++, &D_menu_800330D0[D_global_asm_807444FC], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetTextureFilter(g++, G_TF_POINT);
    tex = texCacheFindOrLoad(0xA3);
    v = D_80033F10;
    i = 0;
    allCollected = 1;
    for (y = 0; y < 150; y += 30, i++) {
        j = 0;
        for (x = 0; x < 240; x += 30) {
            gDPPipeSync(g++);
            if (isFlagSet(flagGridIndex(0x1FD, j, i), 0) != 0) {
                gDPSetPrimColor(g++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            } else {
                allCollected = 0;
                gDPSetPrimColor(g++, 0, 0, 0, 0, 0, 0);
            }
            gDPLoadTextureTile_4b(g++, tex, G_IM_FMT_I, 240, 150, x, y, x + 30, y + 30, 0,
                                  G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPVertex(g++, osVirtualToPhysical(v), 8, 0);
            gSP2Triangles(g++, 0, 1, 2, 0, 1, 3, 2, 0);
            gSP2Triangles(g++, 2, 3, 4, 0, 3, 5, 4, 0);
            gSP2Triangles(g++, 4, 5, 6, 0, 5, 7, 6, 0);
            v += 8;
            j++;
        }
    }
    gDPPipeSync(g++);
    gDPSetCycleType(g++, G_CYC_1CYCLE);
    gDPSetCombineMode(g++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(g++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPSetTextureFilter(g++, G_TF_BILERP);
    tex = texCacheFindOrLoad(0xA2);
    gDPLoadTextureBlock(g++, tex, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_WRAP | G_TX_NOMIRROR,
                        G_TX_WRAP | G_TX_NOMIRROR, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gSPVertex(g++, osVirtualToPhysical(D_menu_800330D4), 20, 0);
    gSP2Triangles(g++, 0, 1, 2, 0, 0, 2, 3, 0);
    gSP2Triangles(g++, 4, 5, 6, 0, 4, 6, 7, 0);
    gSP2Triangles(g++, 8, 9, 10, 0, 8, 10, 11, 0);
    gSP2Triangles(g++, 12, 13, 14, 0, 12, 14, 15, 0);
    gDPPipeSync(g++);
    if (allCollected != 0 && (object_timer & 0x1F) < 20) {
        tex = texCacheFindOrLoad(0x44);
        gDPSetPrimColor(g++, 0, 0, 0, 0xFF, 0, 0xFF);
        gDPSetRenderMode(g++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPLoadTextureBlock(g++, tex, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, 0, G_TX_WRAP | G_TX_NOMIRROR,
                            G_TX_WRAP | G_TX_NOMIRROR, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
        gSP2Triangles(g++, 16, 17, 18, 0, 16, 18, 19, 0);
        if (D_menu_80033258 == 0) {
            for (k = 0; k < 0x140; k++) {
                D_80033F10[k].v.cn[0] = 0;
                D_80033F10[k].v.cn[1] = 0xFF;
                D_80033F10[k].v.cn[2] = 0xFF;
            }
            D_menu_80033258 = 1;
        }
    }
    gSPMatrix(g++, D_2000180, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    return g;
}
void menuProgressGridNoop(void);

#endif
