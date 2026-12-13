// effectWaterUpdateMeshes: C from the decomp_dk64 repo (its src/global/63EC0_effect_water.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_effectWaterUpdateMeshes
#include "common.h"
#include "actor.h"
#include "map.h"
#include "render.h"
#include "sched.h"
#include "water.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/63EC0_effect_water.h"
#include "proto/global/6AD90_collision.h"

enum WaterHeightMode {
    WATER_HEIGHT_WAVES = 0,
    WATER_HEIGHT_RIPPLE = 1,
    WATER_HEIGHT_RIPPLE_EDGE_FADE = 2
};
#define WRITE_GFX(pkt, _w0, _w1) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_w0); _g->words.w1 = (u32)(_w1); }

// One water surface type (WaterSurfaceDef.type indexes D_global_asm_80748A90).
typedef struct EffectTableEntry {
    void (*loadTextures)(u8);
    Gfx *(*buildGdl)(Gfx *, WaterSurface *, u8);
    void (*step)(WaterSurface *);
    void *texture;
    void *texture2; // the CI4 palette (row 1) or the second multi-block texture (row 7)
    u8 loaded;
    u8 heightMode;
    u8 drawPass;
    u8 pad17;
} EffectTableEntry;
extern EffectTableEntry D_global_asm_80748A90[9];
extern s32 sMultiBlockTexShift;


extern WaterSurface *D_global_asm_807F93C0;

extern u8 D_global_asm_807444FC;

extern u8 D_global_asm_807F93C4;

extern f32 D_global_asm_807F93C8[2];

extern f32 gWaterRippleMaxAmplitude;

extern f32 D_global_asm_807F93D4;

extern f32 gWaterRippleAmplitudeRate;

extern f32 D_global_asm_807F93DC;

extern f32 gWaterRippleRadiusRate;

extern f32 D_global_asm_807F93E4;

extern f32 D_global_asm_807F93E8;


extern s32 current_map;
void effectWaterInitNodes(MapFileHeader *mapData);
void effectNodeSetTargetPosition(s32 nodeIndex, f32 targetX, f32 targetY, f32 targetZ);
void effectNodeApproachTargetPos(WaterSurface *node);
u8 effectGetTableFlag(WaterSurface *node);
void effectUpdateNodes(void);


extern f32 D_global_asm_807F5FAC;

extern PlayerStruct *character_change_array;


void effectWaterUpdateMeshes(f32 camX, f32 camY, f32 camZ, u8 playerIndex) {
    WaterSurface *node;
    PlanePoly *bspBounds;
    s32 hasInvertedMtx;
    f32 maxWaveHeight;
    PlanePoly frustumBounds[5];
    f32 baseHeight;
    s32 pad;
    f32 playerMtx[4][4];
    f32 invPlayerMtx[4][4];

    node = D_global_asm_807F93C0;
    hasInvertedMtx = 0;

    if (node != NULL) {
        do {
            if (effectCheckTargetActive(node->sub) != 0 && !(node->flags & 1)) {
                baseHeight = (f32)node->sub->surfaceY + node->level;
                maxWaveHeight = node->sub->waveAmpZ + node->sub->waveAmpX;
                if (node->sub->chunkCount == 1) {
                    bspBounds = &chunk_array_pointer[node->sub->chunkIds[0]].frustum[0];
                } else {
                    if (hasInvertedMtx == 0) {
                        guMtxL2F(playerMtx, &character_change_array[playerIndex].viewMtx[D_global_asm_807444FC]);
                        hasInvertedMtx = 1;
                        matrix4Invert(invPlayerMtx, playerMtx);
                    }
                    bspBounds = frustumBounds;
                    effectNodeComputeBounds(node, camX, camY, camZ, playerIndex, invPlayerMtx, frustumBounds);
                }
                if (mapBspBoxInFrustum(node->sub->minX, (s16)(baseHeight - maxWaveHeight), node->sub->minZ, node->sub->maxX,
                                  (s32)(baseHeight + maxWaveHeight), node->sub->maxZ, camX, camY, camZ, D_global_asm_807F5FAC, bspBounds) != 0 || node->forceVisible != 0) {
                    if (node->sub->wobbleAmpX != 0.0 || node->sub->wobbleAmpZ != 0.0) {
                        effectWaterSetMeshPositionsUV(node->meshVtx[D_global_asm_807444FC], node);
                    }
                    if (node->sub->waveAmpX != 0.0 || node->sub->waveAmpZ != 0.0) {
                        effectWaterSetMeshHeightsAlpha(node->meshVtx[D_global_asm_807444FC], node);
                    }
                    effectWaterSetMeshColors(node->meshVtx[D_global_asm_807444FC], node);
                    node->flags |= 1;
                }
            }
            node = node->next;
        } while (node != NULL);
    }
}
void effectNodeComputeBounds(WaterSurface *node, f32 camX, f32 camY, f32 camZ, u8 playerIndex, f32 (*invMtx)[4], PlanePoly *outBounds);
s32 effectCheckTargetActive(WaterSurfaceDef *subNode);


extern f32 *D_global_asm_8076A0B4;

extern f32 *D_global_asm_8076A0B8;

extern f32 *D_global_asm_8076A0BC;

extern f32 D_global_asm_807F7EEC;

extern f32 D_global_asm_807F7EF0;

extern f32 D_global_asm_807F7EF4;
void effectWaterApplyLights(f32 camX, f32 camY, f32 camZ);
Gfx *effectWaterRenderSurfaces(Gfx *gdl, s32 viewMode, u8 waterType);
Gfx *effectWaterSetScissor(Gfx *gdl, WaterSurface *water);


extern s32 D_global_asm_807F93EC;
void effectWaterBuildMeshGdl(Gfx *meshGdl, Vtx *meshVtx, WaterSurface *water);
void effectWaterSetMeshHeightsAlpha(Vtx *vtx, WaterSurface *water);
void effectWaterSetMeshColors(Vtx *vtx, WaterSurface *water);
#define WATER_ABS(x) ((x) > 0 ? (x) : -(x))
f32 sqrtf(f32);
f32 effectWaterGetHeightAt(WaterSurface *water, s32 worldX, s32 worldZ, u8 type);
#undef WATER_ABS
void effectWaterSetMeshPositionsUV(Vtx *vtx, WaterSurface *water);
s32 mathBitwiseNot(s32 val);


extern s8 D_global_asm_80746834;

extern OSMesgQueue D_global_asm_807655F0;

extern OSIoMesg D_global_asm_807ECE00;
void effectUpdateAndDispatch(void);
void effectNodeSetSubVal(s32 nodeIndex, u8 val);
void effectNodeSetUnk4A(s32 nodeIndex, u8 val);
u8 effectNodeGetUnk4B(s32 nodeIndex);
void effectNodeSetUnk4B(s32 nodeIndex, u8 val);
void effectNodeSetTargetAndStep(s32 nodeIndex, f32 target, f32 step);
void effectNodeAddTargetAndStep(s32 nodeIndex, f32 delta, f32 step);
void effectNodeCopyValues(f32 *dst);
void effectNodeSetValues(f32 *src);
f32 effectNodeGetValue(s32 nodeIndex);
void waterRippleStart(f32 centerX, f32 centerZ, f32 maxAmplitude, f32 amplitudeRate, f32 radiusRate, f32 maxRadius);
void waterRippleStep(void);
void waterRippleStop(void);
void effectInitTextureTableRGBA32(u8 tableIndex);
Gfx *effectBuildGdlTexture32x32RGBA(Gfx *dlist, WaterSurface *node, u8 tableIndex);
Gfx *effectBuildGdlTexture32x32RGBAWithPrim(Gfx *dlist, WaterSurface *node, u8 tableIndex);
void effectNodeStepUVAndPos(WaterSurface *node);
void effectInitTextureTableCI4(u8 tableIndex);
Gfx *effectBuildGdlTexture64x64CI4(Gfx *dlist, WaterSurface *node, u8 tableIndex);
void effectNodeUpdateAlphaOffset(WaterSurface *node);
void effectInitTextureTable0(u8 tableIndex);
Gfx *effectBuildMipmapGdl(Gfx *glist, WaterSurface *node, u8 tableIndex);
void effectNoopCallback1(WaterSurface *node);
void effectInitTextureTable1(u8 tableIndex);
Gfx *effectBuildMipmapGdlWrapper(Gfx *glist, WaterSurface *node, u8 tableIndex);
void effectNoopCallback2(WaterSurface *node);
void effectInitTextureTable2(u8 tableIndex);
Gfx *effectBuildMipmapGdlDup(Gfx *glist, WaterSurface *node, u8 tableIndex);
void effectNoopCallback3(WaterSurface *node);
void effectInitTextureTable3(u8 tableIndex);
Gfx *effectBuildSingleTextureGdl(Gfx *glist, WaterSurface *node, u8 tableIndex);
void effectInitTextureTable4(u8 tableIndex);
Gfx *effectBuildSingleTextureGdlDup(Gfx *glist, WaterSurface *node, u8 tableIndex);
void effectInitTextureTableDual(u8 tableIndex);
Gfx *effectBuildMultiBlockTextureGdl(Gfx *glist, WaterSurface *node, u8 tableIndex);
void effectNodeUpdateDualAlphaOffset(WaterSurface *node);

#endif
