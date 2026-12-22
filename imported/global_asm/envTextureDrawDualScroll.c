// envTextureDrawDualScroll: C from the decomp_dk64 repo (its src/global/41090_env_texture.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_envTextureDrawDualScroll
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
Gfx *envTextureDrawMipChain(Gfx *g);
void envTextureUpdateScroll78(void);


extern f32 D_global_asm_807F6180;

extern f32 D_global_asm_807F6184;

extern void *D_global_asm_807F6188;

extern void *D_global_asm_807F618C;
void envTextureInitAsset3B7(void);


Gfx *envTextureDrawDualScroll(Gfx *g) {
    gDPPipeSync(g++);
    gDPSetCycleType(g++, G_CYC_2CYCLE);
    gSPClearGeometryMode(g++, -1);
    gSPSetGeometryMode(g++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(g++, G_TL_TILE);
    gSPTexture(g++, 0xFFFF, 0xFFFF, 1, 1, G_ON);
    if (fogGetEnabled()) {
        gSPSetGeometryMode(g++, G_FOG);
        gDPSetRenderMode(g++, G_RM_FOG_SHADE_A, G_RM_ZB_XLU_SURF2);
    } else {
        gDPSetRenderMode(g++, G_RM_PASS, G_RM_ZB_XLU_SURF2);
    }
    gDPSetCombineLERP(g++, 0, 0, 0, 0, 0, 0, 0, 0, TEXEL1, 0, TEXEL0, 0, 0, TEXEL1, 0, PRIMITIVE);
    switch (current_map) {
        case MAP_FUNKYS_STORE:
            gDPSetPrimColor(g++, 0, 0, 255, 255, 255, 0xB4);
            break;
        case 0:
        case 4:
        case MAP_JUNGLE_JAPES:
        case MAP_ANGRY_AZTEC_RACE:
            gDPSetPrimColor(g++, 0, 0, 255, 255, 255, 0x50);
            break;
        case 16:
            gDPSetPrimColor(g++, 0, 0, 255, 255, 255, 0x3C);
            break;
        case 12:
            gDPSetPrimColor(g++, 0, 0, 255, 255, 255, 0x96);
            break;
        default:
            gDPSetPrimColor(g++, 0, 0, 255, 255, 255, 0x50);
            break;
    }
    gDPSetTileSize(g++, 1, 0, (s32)D_global_asm_807F6180, 0x7C, 0x7C);
    gDPSetTextureImage(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_global_asm_807F6188);
    gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_WRAP, 5, G_TX_NOLOD, G_TX_WRAP, 5, G_TX_NOLOD);
    gDPLoadSync(g++);
    gDPLoadBlock(g++, G_TX_LOADTILE, 0, 0, 0x3FF, 0x200);
    gDPTileSync(g++);
    gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, 1, 0, G_TX_WRAP, 5, G_TX_NOLOD, G_TX_WRAP, 5, G_TX_NOLOD);
    gDPSetTileSize(g++, 2, 0, (s32)D_global_asm_807F6184, 0x7C, 0x7C);
    gDPSetTextureImage(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_global_asm_807F618C);
    gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x100, G_TX_LOADTILE, 0, G_TX_WRAP, 5, G_TX_NOLOD, G_TX_WRAP, 5, G_TX_NOLOD);
    gDPLoadSync(g++);
    gDPLoadBlock(g++, G_TX_LOADTILE, 0, 0, 0x3FF, 0x200);
    gDPTileSync(g++);
    gDPSetTile(g++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x100, 2, 0, G_TX_WRAP, 5, G_TX_NOLOD, G_TX_WRAP, 5, G_TX_NOLOD);
    return g;
}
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
