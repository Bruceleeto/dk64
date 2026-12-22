// displayImage: C from the decomp_dk64 repo (its src/global/90D80_render_callbacks.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_displayImage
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


Gfx *displayImage(Gfx *glist, u16 texId, s32 fmt, u32 siz, u8 width, u8 height, s16 x, s16 y, f32 scaleX, f32 scaleY, s32 angle, f32 texScale) {
    void *tex;
    s16 tileSize;
    u16 bpp;
    Vtx *vtx;
    s32 halfW;
    s32 halfH;
    f32 scaledW;
    f32 scaledH;
    RenderMtxF scaleMtx;
    RenderMtxF tempMtx;
    Mtx *mtx;

    siz &= ~0xC000;
    if (texId == 0) {
        texId = D_global_asm_807FC79E;
    }

    switch (siz) {
    case G_IM_SIZ_4b:
        bpp = 4;
        break;
    case G_IM_SIZ_8b:
        bpp = 8;
        break;
    case G_IM_SIZ_32b:
        bpp = 32;
        break;
    default:
        bpp = 16;
        break;
    }

    tex = texCacheFindOrLoad(texId);

    if (((bpp * width * height) >> 3) > 0x1000) {
        gSPMatrix(glist++, &D_2000180, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(glist++, &D_2000080, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPPipeSync(glist++);
        tileSize = (bpp < 32) ? 32 : 30;
        gfxDrawTexturedTileGridSimple(&glist, tex, fmt, width, height, tileSize, tileSize, 0.0f, 0.0f, width, height,
                                      x - (width >> 1), y - (height >> 1), 1, bpp);
    } else {
        mtx = malloc(sizeof(Mtx));
        heapFreeDeferred(mtx);
        vtx = malloc(4 * sizeof(Vtx));
        heapFreeDeferred(vtx);

        switch (siz) {
        case G_IM_SIZ_4b:
            gDPLoadTextureBlock_4b(glist++, OS_PHYSICAL_TO_K0(tex), fmt, width, height, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case G_IM_SIZ_8b:
            gDPLoadTextureBlock(glist++, OS_PHYSICAL_TO_K0(tex), fmt, G_IM_SIZ_8b, width, height, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case G_IM_SIZ_16b:
            gDPLoadTextureBlock(glist++, OS_PHYSICAL_TO_K0(tex), fmt, G_IM_SIZ_16b, width, height, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        }

        guScaleF(scaleMtx, (scaleX > 0.0f) ? scaleX : -scaleX, (scaleY > 0.0f) ? scaleY : -scaleY, 0.0f);
        matrixMakeRotationZ(tempMtx, (s16)angle);
        guMtxCatF(scaleMtx, tempMtx, scaleMtx);
        guTranslateF(tempMtx, x, y, 0.0f);
        guMtxCatF(scaleMtx, tempMtx, scaleMtx);
        guMtxF2L(scaleMtx, mtx);

        gSPMatrix(glist++, mtx, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);

        scaledW = width * texScale;
        scaledH = height * texScale;

        if (scaleY > 0.0f) {
            halfW = width >> 1;
            halfH = height >> 1;

            vtxSetPosTex(vtx++, -halfW, halfH, 0.0f - scaledW, (height - 1) + scaledH, 6);
            vtxSetPosTex(vtx++, halfW, halfH, (width - 1) + scaledW, (height - 1) + scaledH, 6);
            vtxSetPosTex(vtx++, halfW, -halfH, (width - 1) + scaledW, 0.0f - scaledH, 6);
            vtxSetPosTex(vtx++, -halfW, -halfH, 0.0f - scaledW, 0.0f - scaledH, 6);
        } else {
            vtxSetPosTex(vtx++, -(width >> 1), 0, 0.0f - scaledW, (height - 1) + scaledH, 6);
            vtxSetPosTex(vtx++, width >> 1, 0, (width - 1) + scaledW, (height - 1) + scaledH, 6);
            vtxSetPosTex(vtx++, width >> 1, -height, (width - 1) + scaledW, 0.0f - scaledH, 6);
            vtxSetPosTex(vtx++, -(width >> 1), -height, 0.0f - scaledW, 0.0f - scaledH, 6);
        }

        gSPVertex(glist++, osVirtualToPhysical(vtx - 4), 4, 0);
        gSP2Triangles(glist++, 0, 1, 2, 0, 0, 2, 3, 0);
        gDPPipeSync(glist++);
    }

    return glist;
}


extern PlayerStruct *character_change_array;

extern u32 D_global_asm_80744478;

extern s32 current_map;
Gfx *renderScrollingBackdropQuad(Gfx *glist, f32 *alpha);


extern Gfx D_1000118;
Gfx *renderBonusTargetMarker(Gfx *glist, Actor *actor);
Gfx *renderHitCounterHUD(Gfx *glist, CsCountdown *countdown);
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
