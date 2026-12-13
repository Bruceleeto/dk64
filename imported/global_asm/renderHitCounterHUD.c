// renderHitCounterHUD: C from the decomp_dk64 repo (its src/global/90D80_render_callbacks.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_renderHitCounterHUD
#include "common.h"
#include "actor.h"
#include "cutscene.h"
#include "sched.h"
#include "proto/boot/3D20_sprintf.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/15050_heap.h"
#include "proto/global/17800_matrix_rotation.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/90D80_render_callbacks.h"
extern u8 gRenderCallbackCount;
extern Vtx gRotatedQuadVtx[4];
extern f32 gBackdropScrollT;
extern f32 gBackdropScrollS;
extern Vtx gBackdropQuadVtx[4];


typedef struct TexCacheEntry {
    /* 0x0 */ void *tex;
    /* 0x4 */ u16 texId;
    /* 0x6 */ u8 framesLeft;
    /* 0x7 */ u8 pad7;
} TexCacheEntry;
#define TEX_CACHE_SIZE 32

extern TexCacheEntry gTexCache[TEX_CACHE_SIZE];
void texCacheReset(void);
void texCacheUpdate(void);
void *texCacheFindOrLoad(u16 texId);


typedef struct RenderCallbackEntry {
    /* 0x0 */ Gfx *(*func)(Gfx *, void *);
    /* 0x4 */ void *actor;
    /* 0x8 */ u8 layer;
} RenderCallbackEntry;


extern RenderCallbackEntry gRenderCallbacks[];
Gfx *renderCallbacksExecute(Gfx *glist, u8 layer);
void renderCallbacksReset(void);
void renderCallbacksDisableForActor(Actor *actor);
void addActorToTextOverlayRenderArray(void *func, void *actor, u8 layer);


typedef f32 RenderMtxF[4][4];
Gfx *renderRotatedQuad(Gfx *glist, void *tex, s16 x, s16 y, s16 angle);


extern u16 D_global_asm_807FC79E;

extern Mtx D_2000080;

extern Mtx D_2000180;
Gfx *displayImage(Gfx *glist, u16 texId, s32 fmt, u32 siz, u8 width, u8 height, s16 x, s16 y, f32 scaleX, f32 scaleY, s32 angle, f32 texScale);


extern PlayerStruct *character_change_array;

extern u32 D_global_asm_80744478;

extern s32 current_map;
Gfx *renderScrollingBackdropQuad(Gfx *glist, f32 *alpha);


extern Gfx D_1000118;
Gfx *renderBonusTargetMarker(Gfx *glist, Actor *actor);



Gfx *renderHitCounterHUD(Gfx *glist, CsCountdown *countdown) {
    u8 leftStr[12];
    u8 firedStr[4];

    gSPDisplayList(glist++, &D_1000118);
    gDPSetCombineMode(glist++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(glist++, 0, 0, 0xFF, 0xFF, 0xFF, 0x96);
    _sprintf(leftStr, "%d", (s32)countdown->left);
    glist = printStyledText(glist, TEXT_FONT_DIGITS, 0x424, 0x50, leftStr, 1);
    glist = printStyledText(glist, TEXT_FONT_LABEL, 0x50, 0x50, (const u8 *)"HIT", 1);
    _sprintf(firedStr, "%d", (s32)countdown->fired);
    return printStyledText(glist, TEXT_FONT_DIGITS, 0x50, 0xB0, firedStr, 1);
}
Gfx *renderRemainingShotsHUD(Gfx *glist, u8 *shots);
Gfx *renderCountdownTimerHUD(Gfx *glist, CsCountdown *countdown);
Gfx *hudDrawRollingCounter(Gfx *glist, s16 x, s16 y, s16 *curVal, s16 targetVal, u8 *timer);



extern Mtx D_20000C0;



// The owner's component (Actor.customState) as actorDrawAnimatedEffect reads it: a byte pointer at 0x34.
typedef struct AnimatedEffectOwnerState {
    u8 pad[0x34];
    u8 *routeCursor;
} AnimatedEffectOwnerState;
#define ANIM_TEX (((object_timer >> 1) % 12) + 0x83)
Gfx *actorDrawAnimatedEffect(Gfx *glist, Actor *actor);
Gfx *renderTimerMinutesSecondsHUD(Gfx *glist, f32 x, f32 y, s32 totalSeconds);

#endif
