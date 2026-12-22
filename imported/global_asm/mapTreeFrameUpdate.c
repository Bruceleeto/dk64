// mapTreeFrameUpdate: C from the decomp_dk64 repo (its src/global/2F550_map_render.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_mapTreeFrameUpdate
#include "common.h"
#include "compiler/ido/memory.h"
#include "map.h"
#include "render.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/109660_background.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/126260_command_queue.h"
#include "proto/global/136820_fault.h"
#include "proto/global/15050_heap.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/41090_env_texture.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5DE10_fog.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/63810_light_queue.h"
#include "proto/global/63EC0_effect_water.h"
#include "proto/global/67890_target_table.h"
#include "proto/global/684C0_trigger_zone.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/CC800_player_setup.h"

enum ClipBound {
    CLIP_BOUND_MIN = 0,
    CLIP_BOUND_MAX = 1
};


enum ClipAxis {
    CLIP_AXIS_X = 0,
    CLIP_AXIS_Y = 1,
    CLIP_AXIS_Z = 2
};
extern CamZoomEntry gCamZoomTable[23][4];


extern u8 D_global_asm_807444FC;


extern u8 gGameModeLastFrame;

extern u8 is_cutscene_active;

extern s8 gWidescreenEnabled;

extern s32 current_map;
f32 cameraStepAspectScale(void);
extern u8 *gMapFileBase;
extern struct MapBspNode *gMapBspRoot;
extern s32 D_global_asm_807F5DE8;
extern void *D_global_asm_807F5DEC;
extern f32 D_global_asm_807F5DF0[12];
void frustumCalculateCornerRays(f32 fovY, f32 aspect, f32 depth);
void frustumCornersTransformByInverse(Mtx *mtx);
void frustumOrientPolyNormals(f32 eyeX, f32 eyeY, f32 eyeZ, PlanePoly *planes, f32 *corners);
void polyFlipWinding(PlanePoly *poly);
void planePolyCalcEquation(PlanePoly *poly);
void mapNodeTreeInitSurfaceEffects(MapBspNode *node, s32 *slotCount);


typedef struct MapOffsetSlot {
    /* 0x00 */ Mtx mtx[2];
    /* 0x80 */ f32 value;
    /* 0x84 */ f32 target;
    /* 0x88 */ f32 speed;
    /* 0x8C */ u8 enabled;
    /* 0x8D */ u8 pad8D[3];
} MapOffsetSlot;
 /* 0x90 */

extern MapOffsetSlot *D_global_asm_807F5FB8;

extern s32 D_global_asm_807F5FBC;

extern u8 D_global_asm_807F5FC0;
void mapOffsetSlotsInit(s32 count);
void mapOffsetSlotSetEnabled(s16 slot, u8 enabled);


extern s32 D_global_asm_807F6C28;
void mapOffsetSlotsUpdate(void);
f32 mapOffsetSlotGetValue(s8 slot);
void mapOffsetSlotSetTarget(s32 slot, f32 target, f32 speed);
void mapOffsetSlotAddTarget(s32 slot, f32 delta, f32 speed);
void mapOffsetSlotsGetTargets(f32 *out);
void mapOffsetSlotsSetValues(f32 *values);




enum MapVisMode {
    MAP_VIS_BOTH_SIDES = 0,
    MAP_VIS_CAMERA_SIDE = 1,
    MAP_VIS_FAR_CAMERA_SIDE = 2,
    MAP_VIS_CULLED = 3
};


typedef struct MapVisNode {
    u8 camSide; /* mapBspPlaneSideTest of the camera against the split plane */
    u8 visMode; /* 0 both children drawn, 1/2 one side only, 3 culled */
    u8 pad2[2];
    struct RenderEntry *entries; /* render entry list */
    struct SpriteDisplayNode *sprites; /* sprite chain built from entries */
    struct MapVisNode *child0;
    struct MapVisNode *child1;
} MapVisNode;
MapVisNode *mapTreeCloneShape(MapBspNode *bsp);



extern MapVisNode *gMapVisRoot;
void mapUpdateModelNodes(void);
void mapTreeUpdateModelNodes(MapBspNode *node, MapVisNode *vis, u8 allowDefault);


extern struct RenderEntry *gRenderListPending;
u8 mapTestModelFloor(Actor *actor, f32 x, f32 z, f32 y, f32 *outFloorY);
u8 mapTreeTestModelFloor(Actor *actor, MapBspNode *node, MapVisNode *vis, f32 x, f32 z, f32 y, f32 *outFloorY);


extern Gfx D_1000118;

extern u8 D_global_asm_80750AB4;

extern u8 gMapFirstViewPending;

extern u8 gRenderOnePrimitive;

extern u8 cc_player_index;

extern PlayerStruct *character_change_array;
Gfx *playerViewsRender(Gfx *gfx, void *frame);
void mapFrameBegin(void *frame);
void mapFrameEnd(void);



extern s32 D_global_asm_807F5E64;

extern f32 gViewFov;

extern f32 gViewAspect;

extern f32 D_global_asm_807F5FAC;

extern f32 gFrustumDepth;

extern f32 gViewFovScaledCos;

extern f32 gDefaultFovCos;

extern PlanePoly D_global_asm_807F5E68[];

extern struct RenderEntry *gRenderListWorld;

extern Mtx D_2000180;
Gfx *mapRenderPlayerView(Gfx *gfx, f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ, f32 fov, f32 aspect, f32 farClip);
void viewportSetFromRect(s16 *vp, s32 left, s32 top, s32 right, s32 bottom);


extern RenderEntry *gRenderListScreen;

extern u8 D_global_asm_807F6009;
Gfx *renderScreenSpaceEffects(Gfx *gfx, f32 camX, f32 camY, f32 camZ);



extern RenderEntry *D_global_asm_807F5FFC;
Gfx *mapTreeRender(Gfx *gfx, MapBspNode *node, MapVisNode *vis, f32 camX, f32 camY, f32 camZ, s32 renderMask);
Gfx *mapViewDrawPass(Gfx *gfx, MapBspNode *node, u8 pass);
void mapSetDistanceOverride(void *targetId, u8 forceInfiniteDist);
u8 mapTreeSetDistanceOverride(MapBspNode *node, MapVisNode *vis, void *targetId, u8 forceInfiniteDist);
void mapResolveNodeAssets(void);
void mapTreeResolveNodeAssets(MapBspNode *node, MapVisNode *vis);
void renderEntryPurgeObject(void *targetId);
s32 mapPurgeNodeList(void *targetId, s16 *outChunk, u8 all);
u8 mapTreePurgeNodeList(MapBspNode *node, MapVisNode *vis, void *targetId, s16 *outChunk, u8 all);
void mapDistributeEntries(RenderEntry *entries);
void mapTreeDistributeEntries(MapBspNode *node, MapVisNode *vis, RenderEntry *entries);




void mapTreeFrameUpdate(MapBspNode *node, MapVisNode *vis, RenderEntry *entries, f32 camX, f32 camY, f32 camZ, u8 noCull, u8 keepLists, u8 all) {
    RenderEntry *listA;
    RenderEntry *listB;
    s32 kind;
    RenderEntry *closest;
    u8 pad;
    u8 side;

    listA = NULL;
    listB = NULL;
    if (node == NULL) {
        return;
    }
    if (noCull == 0 && mapNodeBoxInFrustum(node, camX, camY, camZ) == 0) {
        vis->visMode = MAP_VIS_CULLED;
        return;
    }
    kind = node->kind;
    if (kind != MAP_BSP_SPLIT) {
        if (kind != MAP_BSP_LEAF) {
            if (kind == MAP_BSP_CHUNKS) {
                vis->visMode = MAP_VIS_BOTH_SIDES;
                mapChunkFrameUpdate(camX, camY, camZ);
                if (keepLists == 0) {
                    mapChunkClearNodeFlags(all);
                    while (entries != NULL) {
                        mapChunkUpdateEntryNode(entries);
                        entries = entries->next;
                    }
                    mapChunkFreeNodeLists(all);
                    mapChunkRebuildNodeLists(camX, camY, camZ, all);
                    mapChunkBuildSpriteChains(camX, camY, camZ, all);
                    D_global_asm_807F5FFC = renderEntryListSortByDistance(D_global_asm_807F5FFC, camX, camY, camZ, &closest);
                }
            }
        } else {
            vis->visMode = MAP_VIS_BOTH_SIDES;
            if (keepLists == 0) {
                renderEntryListClearTouched(vis->entries);
                while (entries != NULL) {
                    vis->entries = renderEntryAddOrUpdate(vis->entries, entries->type, entries->object, entries->x, entries->y, entries->z, entries->maxDist, entries->modelId, entries->autoPurge, entries->chunkIndex, 0);
                    entries = entries->next;
                }
                vis->entries = renderEntryListPurgeUntouched(vis->entries);
                vis->entries = renderEntryListSortByDistance(vis->entries, camX, camY, camZ, &closest);
                vis->sprites = spriteListBuildDisplayChain(vis->entries, 0, camX, camY, camZ);
                D_global_asm_807F5FFC = renderEntryListSortByDistance(D_global_asm_807F5FFC, camX, camY, camZ, &closest);
            }
        }
    } else {
        while (entries != NULL) {
            if (mapBspPlaneSideTest(node, &side, entries->x, entries->y, entries->z) != 0) {
                listB = renderEntryAddOrUpdate(listB, entries->type, entries->object, entries->x, entries->y, entries->z, entries->maxDist, entries->modelId, entries->autoPurge, entries->chunkIndex, 0);
            } else {
                listA = renderEntryAddOrUpdate(listA, entries->type, entries->object, entries->x, entries->y, entries->z, entries->maxDist, entries->modelId, entries->autoPurge, entries->chunkIndex, 0);
            }
            entries = entries->next;
        }
        vis->camSide = mapBspPlaneSideTest(node, &vis->visMode, camX, camY, camZ);
        if (noCull) {
            mapTreeFrameUpdate(node->child0, vis->child0, listA, camX, camY, camZ, noCull, keepLists, all);
            mapTreeFrameUpdate(node->child1, vis->child1, listB, camX, camY, camZ, noCull, keepLists, all);
        } else {
            if (vis->visMode != MAP_VIS_BOTH_SIDES) {
                if (vis->visMode == MAP_VIS_CAMERA_SIDE || vis->visMode == MAP_VIS_FAR_CAMERA_SIDE) {
                    if (vis->camSide != 0) {
                        mapTreeFrameUpdate(node->child1, vis->child1, listB, camX, camY, camZ, noCull, keepLists, all);
                    } else {
                        mapTreeFrameUpdate(node->child0, vis->child0, listA, camX, camY, camZ, noCull, keepLists, all);
                    }
                }
            } else {
                mapTreeFrameUpdate(node->child0, vis->child0, listA, camX, camY, camZ, noCull, keepLists, all);
                mapTreeFrameUpdate(node->child1, vis->child1, listB, camX, camY, camZ, noCull, keepLists, all);
            }
        }
        renderEntryListFree(listA);
        renderEntryListFree(listB);
    }
}
s32 mapNodeBoxInFrustum(MapBspNode *node, f32 camX, f32 camY, f32 camZ);


extern f32 sViewPlane[];
void planeFromTwoPoints(f32 fromX, f32 fromY, f32 fromZ, f32 toX, f32 toY, f32 toZ);
s32 mapBspBoxInFrustum(s16 minX, s16 minY, s16 minZ, s16 maxX, s16 maxY, s16 maxZ, f32 x, f32 y, f32 z, f32 range, PlanePoly *planes);
f32 boxMinCornerDistance(s16 minX, s16 minY, s16 minZ, s16 maxX, s16 maxY, s16 maxZ, f32 x, f32 y, f32 z);
s32 clipPolyToBox(s32 planeIdx, s16 minX, s16 minY, s16 minZ, s16 maxX, s16 maxY, s16 maxZ, PlanePoly *planes);
void clipPolyAgainstAxis(s16 (*src)[3], s16 (*dst)[3], s32 srcCount, s32 *dstCount, u8 axis, f64 bound, u8 isMax);
s32 clipVertexTestAxis(s16 *vtx, u8 axis, f64 bound, u8 isMax);
void clipVertexAppend(void *vtx, s32 *count, void *dst);
void clipEdgeIntersectAxis(s16 *from, s16 *to, u8 axis, f64 bound, s16 *out);
u8 mapBspPlaneSideTest(MapBspNode *node, u8 *outVisMode, f32 x, f32 y, f32 z);
s32 mapBspPlaneDistanceCheck(MapBspNode *node, f32 x, f32 y, f32 z);



typedef struct MapChunkAnim {
    /* 0x00 */ u8 segment;
    /* 0x01 */ u8 chunk;
    /* 0x02 */ u8 frameDelay;
    /* 0x03 */ u8 frameCount;
    /* 0x04 */ u8 timer;
    /* 0x05 */ u8 frame;
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ void *texture;
    /* 0x0C */ s32 textureIds[28];
} MapChunkAnim;
 /* 0x7C */

extern u8 sMapChunkAnimCount;

extern MapChunkAnim *sMapChunkAnims;
Gfx *mapChunkEmitSegmentCommands(Gfx *gfx, u8 chunk);
void mapChunkAnimateTextures(u8 chunk);
void mapChunkFreeHiddenBuffers(void);



extern f32 gGfxFarClip;

extern s32 gStaticCollisionCellSizeX;

extern s32 gStaticCollisionCellSizeZ;

extern s16 gStaticCollisionCellsX;

extern s16 gStaticCollisionCellsZ;

extern s16 D_global_asm_807F9450;

extern s16 D_global_asm_807F9452;

extern s16 D_global_asm_807F9454;

extern s16 D_global_asm_807F9456;

extern s16 gMapHeaderSpawnPos;

extern s16 gMapHeaderSpawnY;

extern s16 gMapHeaderSpawnZ;

extern s16 D_global_asm_807F5FE4;

extern s16 D_global_asm_807F5FE6;

extern s16 D_global_asm_807F5FE8;

extern s16 D_global_asm_807F5FEA;

extern s32 D_global_asm_807F5FD0;

extern s32 sMapSoundEmitterCount;

extern LevelSoundEmitter *sMapSoundEmitters;
void mapHeaderLoad(MapFileHeader *header);
void renderEnableOnePrimitiveMode(void);
void mapRelocateOffsetTable(s32 base);
s32 mapGetSoundEmitters(LevelSoundEmitter **outEmitters);
void displayListResolveTextureImages(Gfx *cmd, Gfx *end);
void mapTreeRelocate(MapBspNode *node, s32 base, s32 dlBase);
void matrix3SwapRows(f32 (*mtx)[3], s32 pivot0, s32 pivot1, s32 pivot2);
s32 matrix3InvertEliminateRest(f32 (*mtx)[3], f32 (*out)[3], s32 pivot0);
s32 matrix3Invert(f32 (*mtx)[3], f32 (*out)[3]);
s32 matrix4NormalizeProjective(f32 (*mtx)[4], f32 *outOffset, f32 *outScale, s32 *outSwapRow);
s32 matrix4Invert(f32 (*out)[4], f32 (*mtx)[4]);

#endif
