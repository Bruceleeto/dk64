// envTextureDrawMipChain: C from the decomp_dk64 repo (its src/global/41090_env_texture.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_envTextureDrawMipChain
#include "common.h"
#include "actor.h"
#include "proto/global/41090_env_texture.h"
#include "proto/global/5DE10_fog.h"
#include "proto/global/6AD90_collision.h"

extern s32 current_map;


typedef struct {
    void (*init)(void);
    Gfx *(*draw)(Gfx *);
    void (*update)(void);
    u8 active;
} MapSurfaceEffect;


typedef struct {
    s16 assetId;
    void *data;
} AssetRef;
extern MapSurfaceEffect gMapSurfaceEffects[8];
extern f32 gEnvLayeredFastScroll;
extern f32 gEnvLayeredSlowScroll;
extern s16 gEnvLayeredFogAlpha;
extern AssetRef gEnvFlipbookFrames[11];
extern s32 D_80747E64;
 // unreferenced; its label is gEnvFlipbookFrames's loop-end address
extern f32 gEnvWaterFastScroll;

extern f32 gEnvWaterSlowScroll;

extern f32 D_global_asm_807F6178;

extern void *D_global_asm_807F617C;
void mapSurfaceEffectsReset(void);
void mapSurfaceEffectInit(s16 effectIdx);
Gfx *mapSurfaceEffectDraw(Gfx *gdl, s16 effectIdx);
void mapSurfaceEffectsUpdate(void);
void envTextureInitWater(void);
Gfx *envTextureDrawWater(Gfx *g);
void envTextureUpdateWaterScroll(void);
void envTextureInitAsset565(void);


Gfx *envTextureDrawMipChain(Gfx *g) {
    s32 i;
    s32 w;
    s32 h;
    s32 tmem;
    s32 maskBits;
    s32 line;

    tmem = 0;
    w = 0x20;
    h = 0x20;
    maskBits = 5;
    gDPPipeSync(g++);
    gDPSetCycleType(g++, G_CYC_2CYCLE);
    gSPClearGeometryMode(g++, -1);
    gSPSetGeometryMode(g++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gDPSetTextureImage(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_global_asm_807F617C);
    gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE, 0, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
    gDPLoadSync(g++);
    gDPLoadBlock(g++, G_TX_LOADTILE, 0, 0, 0x7FF, 0);
    tmem = 0;
    for (i = 0; i < 4; i++) {
        line = (w + 3) / 4;
        gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, line, tmem, i, 0, G_TX_WRAP, maskBits, i, G_TX_WRAP, maskBits, i);
        gDPSetTileSize(g++, i, 2, (s32)D_global_asm_807F6178, ((w - 1) << 2) + 2, ((h - 1) << 2) + 2);
        tmem += line * h;
        w >>= 1; h >>= 1; // LAYOUT: both shifts on one line keep as1's sra order (split: the two sra swap)
        maskBits--;
    }
    gDPSetTextureLOD(g++, G_TL_LOD);
    if (fogGetEnabled()) {
        gSPSetGeometryMode(g++, G_FOG);
        gDPSetRenderMode(g++, G_RM_FOG_SHADE_A, G_RM_ZB_OPA_SURF2);
    } else {
        gDPSetRenderMode(g++, G_RM_PASS, G_RM_ZB_OPA_SURF2);
    }
    gDPSetCombineMode(g++, G_CC_TRILERP, G_CC_MODULATEIA2);
    gSPTexture(g++, 0xFFFF, 0xFFFF, 3, G_TX_RENDERTILE, G_ON);
    return g;
}
void envTextureUpdateScroll78(void);


extern f32 D_global_asm_807F6180;

extern f32 D_global_asm_807F6184;

extern void *D_global_asm_807F6188;

extern void *D_global_asm_807F618C;
void envTextureInitAsset3B7(void);
Gfx *envTextureDrawDualScroll(Gfx *g);
void envTextureUpdateScroll80(void);


extern void *gEnvLayeredTexture;
void envTextureInitAsset3B9(void);
Gfx *envTextureDrawLayered(Gfx *g);
void envTextureUpdateScroll8C(void);


extern u8 gEnvFlipbookFrame;
void envTextureInitAsset3BB(void);
Gfx *envTextureDrawFlipbook(Gfx *g);
void envTextureUpdateScroll98(void);


extern f32 gEnvScrollOnlyOffset;
void envTextureInitAsset3BC(void);
Gfx *envTextureDrawScrollOnly(Gfx *g);
void envTextureUpdateScrollA0(void);


extern void *gEnvSingleTexture;

extern f32 gEnvSingleScroll;
void envTextureInitAsset3BD(void);
Gfx *envTextureDrawSingleScroll(Gfx *g);
void envTextureUpdateScrollAC(void);

#endif
