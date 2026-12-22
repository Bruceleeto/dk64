// renderModelQuadGfx: C from the decomp_dk64 repo (its src/global/36880_model_slot.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_renderModelQuadGfx
#include "common.h"
#include "render.h"
#include "actor.h"
#include "model.h"
#include "sched.h"
#include "proto/global/104F0_eeprom.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/133A90_prox_path.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/136820_fault.h"
#include "proto/global/15050_heap.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/54150_model_anim.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5E020_hash_table.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/63810_light_queue.h"
#include "proto/global/63EC0_effect_water.h"
#include "proto/global/68EA0_model_emitter.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/CEAE0_player_update.h"

enum PosListMode {
    POS_LIST_BUILD = 0,
    POS_LIST_UPDATE = 1
};


enum MapObjectKongOnly {
    MAP_OBJ_DONKEY_ONLY = 2,
    MAP_OBJ_DIDDY_ONLY = 3,
    MAP_OBJ_LANKY_ONLY = 4,
    MAP_OBJ_TINY_ONLY = 5,
    MAP_OBJ_CHUNKY_ONLY = 6
};


typedef struct ModelMapIdValueTriple {
    /* 0x0 */ u16 map;
    /* 0x2 */ u16 id;
    /* 0x4 */ u16 val;
} ModelMapIdValueTriple;


typedef struct ModelMapIdPair {
    /* 0x0 */ u16 map;
    /* 0x2 */ u16 id;
} ModelMapIdPair;
extern u16 D_80747CE0[20][2];
extern ModelMapIdValueTriple gMapModelOverrideValues[5];
extern ModelMapIdPair gMapModelFlagPairs[8];
extern s32 D_global_asm_80747D70;
extern s16 gModelSegmentStepIndex;
extern u8 gModelTypeCountsReady;


extern ModelSlot *D_global_asm_807F6000;


extern PlayerStruct *character_change_array;

extern u8 cc_player_index;

extern s32 current_map;

extern u8 D_global_asm_807444FC;



extern u8 gModelSkipListCount;
void modelSkipListClear(void);


extern s16 gModelSkipList[];
void modelSkipListAdd(s16 modelIndex);
s32 modelSkipListContains(s16 modelIndex);


extern s16 gHubCountedModelCounts[];
s16 modelTypeCountGet(u8 hubIndex);
void modelTypeCountsInit(void);
u16 modelTypeCountBeforeMap(u8 map);
s32 modelTypeIsCounted(u16 type);
void modelAssetGetSubtables(u8 *asset, u8 **entriesOut, u8 **subtablesOut);


extern s16 gModelSlotCapacity;
s16 modelSlotsAllocate(s32 map, u8 allocate);



extern s16 D_global_asm_807F6240[];

extern s32 gModelSlotNextId;


// One model's saved cutscene variables: modelSlotSerializeAll writes these after the slots, modelSlotsLoadMap
// reads them after the map's entry list; an s32 count precedes them.
typedef struct ModelCsVarsRecord {
    /* 0x00 */ s32 modelIndex; // D_global_asm_807F6240 index
    /* 0x04 */ u8 vars[0x20]; // CsState.unk14
} ModelCsVarsRecord;
void modelSlotsLoadMap(u8 *mapData, s32 map, u8 checkSaved, u16 saveIndex, u8 saveFile);


// A model's sprite draw node as modelSlotInit builds it; spriteListBuildDisplayChain reads the same 0x38 bytes as
// SpriteDisplayNode (asset is the texture its key holds; next is its chain link, cleared here).
typedef struct ModelSlotSubNode {
    /* 0x00 */ void *asset;
    /* 0x04 */ f32 scaleXZ;
    /* 0x08 */ u8 texWidth;
    /* 0x09 */ u8 texHeight;
    /* 0x0A */ u8 texFormat;
    /* 0x0B */ u8 texSize;
    /* 0x0C */ s16 baseHalfWidth;
    /* 0x0E */ s16 baseHalfDepth;
    /* 0x10 */ u8 pad10[0x10];
    /* 0x20 */ s16 groundX;
    /* 0x22 */ s16 groundZ;
    /* 0x24 */ s16 animTextureId;
    /* 0x26 */ u8 pad26[2];
    /* 0x28 */ s16 yawOffset;
    /* 0x2A */ s16 fullAlphaDist;
    /* 0x2C */ s16 maxDist;
    /* 0x2E */ u8 baseAlpha;
    /* 0x2F */ u8 pad2F;
    /* 0x30 */ u8 zBuffered;
    /* 0x31 */ u8 pad31[3];
    /* 0x34 */ s32 next;
} ModelSlotSubNode;


// Display-list span starting at a texture's G_SETTIMG command (0xFD).
typedef struct TexImageCmdSpan {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s32 texAddr;
    /* 0x08 */ u8 pad8[0x28];
    /* 0x30 */ s32 tileSizeW0;
} TexImageCmdSpan;


// Commands a TexAnimNode patches in one copy of a display list (dlFindTextureCommands).
typedef struct TexAnimCmdSet {
    /* 0x0 */ TexImageCmdSpan *texCmd;
    /* 0x4 */ TexImageCmdSpan *texCmd2;
    /* 0x8 */ u32 *primColorCmd;
} TexAnimCmdSet;


enum TexAnimMode {
    TEX_ANIM_MANUAL = 0,
    TEX_ANIM_AUTO = 1
};


// Texture animation of one model texture; its command sets are per display list (A/B) and gfx buffer.
typedef struct TexAnimNode {
    /* 0x00 */ TexAnimCmdSet cmdsA[2];
    /* 0x18 */ TexAnimCmdSet cmdsB[2];
    /* 0x30 */ s32 lastFrame;
    /* 0x34 */ s16 scrollS;
    /* 0x36 */ s16 scrollT;
    /* 0x38 */ s16 scrollSpeedX;
    /* 0x3A */ s16 scrollSpeedY;
    /* 0x3C */ void *textureBuffer;
    /* 0x40 */ void *textureBuffer2;
    /* 0x44 */ void *texture;
    /* 0x48 */ u8 animMode;
    /* 0x49 */ u8 frameChanged;
    /* 0x4A */ u8 findSecond;
    /* 0x4B */ u8 pad4B;
    /* 0x4C */ s32 frameTicks;
    /* 0x50 */ s32 tick;
    /* 0x54 */ s32 frame;
    /* 0x58 */ s32 frameCount;
    /* 0x5C */ s32 frameTextures[29];
    /* 0xD0 */ u8 keepBuffers;
    /* 0xD1 */ u8 padD1[3];
    /* 0xD4 */ struct TexAnimNode *next;
} TexAnimNode;


typedef struct ModelType1Obj {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 rotX;
    /* 0x14 */ f32 rotY;
    /* 0x18 */ f32 rotZ;
    /* 0x1C */ f32 yOffset;
    /* 0x20 */ u8 pad20[0x80];
    /* 0xA0 */ u32 *displayListA;
    /* 0xA4 */ u32 *displayListACopy;
    /* 0xA8 */ u32 *displayListB;
    /* 0xAC */ u32 *displayListBCopy;
    /* 0xB0 */ u8 padB0[6];
    /* 0xB6 */ s16 id;
    /* 0xB8 */ TexAnimNode *texAnims;
    /* 0xBC */ ModelSlotSubNode *subNode;
    /* 0xC0 */ s16 maxDist;
    /* 0xC2 */ u8 fullBright;
    /* 0xC3 */ u8 light;
    /* 0xC4 */ u8 surfaceType;
    /* 0xC5 */ u8 mapFlags;
} ModelType1Obj;


// ModelSlot.unk20 seen as either kind (ModelSlot.unk86 / ModelAssetHeader.unk1C: 1 or 2).
typedef union ModelKindObj {
    ModelType1Obj type1;
    RenderQuadModelObj type2;
} ModelKindObj;
void modelNodeListSyncFlags(RenderEntry *node);
s32 modelTypeAllowedOnMap(s16 type, s32 map);
s32 modelSlotFindByType(s32 type, s32 *cursor, f32 *xOut, f32 *yOut, f32 *zOut, s16 *idOut, s16 *csIdOut);


extern u8 gModelSlotAppendBlocked;
s16 modelSlotAppend(s32 type, f32 x, f32 y, f32 z, f32 yOffset, u8 force);


extern s32 D_global_asm_807FBB68;
s16 modelSlotInit(s32 slot, s32 modelType, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, f32 scale, f32 yOffset, u8 flags, u8 light, struct RenderEntry **renderListInOut);
void modelFlagsApplyMapPairs(s16 id, u8 *flags);
void modelFlagsApplyState(s16 map, s16 id, u8 *flags);
void modelApplyMapOverrideValue(s32 id, ModelAssetHeader *info);
s32 groundSurfaceTypeAt(f32 x, f32 y, f32 z);
void modelSlotUpdateGroundCoords(s16 slot, u8 isId);


typedef struct ModelPathSeg {
    /* 0x00 */ f32 startOffset;
    /* 0x04 */ f32 endOffset;
    /* 0x08 */ s16 minAngle;
    /* 0x0A */ s16 endMinAngle;
    /* 0x0C */ s16 maxAngle;
    /* 0x0E */ s16 endMaxAngle;
    /* 0x10 */ u8 startNode;
    /* 0x11 */ u8 endNode;
    /* 0x12 */ u8 disabled;
    /* 0x13 */ u8 pad13;
} ModelPathSeg;


typedef struct ModelPathEntry {
    /* 0x00 */ f32 moveSpeed;
    /* 0x04 */ f32 exitSpeedXZ;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 attachDist;
    /* 0x10 */ f32 detachDist;
    /* 0x14 */ u8 endBehavior;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 segCount;
    /* 0x17 */ u8 pad17;
    /* 0x18 */ ModelPathSeg segs[8];
} ModelPathEntry;
void modelSlotBuildProxPaths(s16 id, ModelAssetHeader *paths, f32 scale);




typedef struct ModelVert {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ s8 bone;
} ModelVert;
void modelSlotBuildVertPosList(s32 slot, ModelAssetHeader *verts, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, f32 scale, u8 mode);
void modelPosNodeListFree(ModelPosNode *node);
void modelSlotGetNodePos(s32 slot, u8 isId, s32 index, f32 *xOut, f32 *yOut, f32 *zOut);
Mtx *modelSlotGetNodeMatrix(s32 slot, u8 isId, s32 index);
void modelSlotBuildNodePosList(s32 slot, ModelAssetHeader *verts, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, f32 scale, u8 mode);
void modelLinkedNodeListFree(ModelPosNode *node);
void modelSlotClearTail(s32 slot);
void modelSlotUpdateTailKey(s32 slot, u8 isId, u8 newKey, u8 remove);



// One model collision triangle in the asset (ModelAssetHeader.unk50 table, after a 0x10 header); 0x18 bytes.
typedef struct ModelAssetTri {
    /* 0x00 */ s16 v[9]; // three vertices x/y/z
    /* 0x12 */ u8 unk12;
    /* 0x13 */ s8 bone; // -1: in model space
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 pad16[2];
} ModelAssetTri;
void modelSlotBuildTriangleBuffer(s32 slot, ModelAssetHeader *data, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, f32 scale);
void bboxExpandFromTriangle(CollisionTriF *tri, CollisionBoundingBox *bounds);



typedef struct {
    /* 0x00 */ u8 padL80633DC0[0xC];
    /* 0x0C */ f32 minX;
    /* 0x10 */ f32 minY;
    /* 0x14 */ f32 minZ;
    /* 0x18 */ f32 maxX;
    /* 0x1C */ f32 maxY;
    /* 0x20 */ f32 maxZ;
} BoundingBox;
#define MODEL_BOUNDS_OUT ((BoundingBox *)bounds)
#define MODEL_BOUNDS_ACCUMULATE(x, y, z) \
    guMtxXFMF(mtx, (f32)((s16 *)verts)[x], (f32)((s16 *)verts)[y], (f32)((s16 *)verts)[z], &tx, &ty, &tz); \
    if (MODEL_BOUNDS_OUT->minX < tx) { MODEL_BOUNDS_OUT->minX = MODEL_BOUNDS_OUT->minX; } else { MODEL_BOUNDS_OUT->minX = tx; } \
    if (MODEL_BOUNDS_OUT->minY < ty) { MODEL_BOUNDS_OUT->minY = MODEL_BOUNDS_OUT->minY; } else { MODEL_BOUNDS_OUT->minY = ty; } \
    if (MODEL_BOUNDS_OUT->minZ < tz) { MODEL_BOUNDS_OUT->minZ = MODEL_BOUNDS_OUT->minZ; } else { MODEL_BOUNDS_OUT->minZ = tz; } \
    if (tx < MODEL_BOUNDS_OUT->maxX) { MODEL_BOUNDS_OUT->maxX = MODEL_BOUNDS_OUT->maxX; } else { MODEL_BOUNDS_OUT->maxX = tx; } \
    if (ty < MODEL_BOUNDS_OUT->maxY) { MODEL_BOUNDS_OUT->maxY = MODEL_BOUNDS_OUT->maxY; } else { MODEL_BOUNDS_OUT->maxY = ty; } \
    if (tz < MODEL_BOUNDS_OUT->maxZ) { MODEL_BOUNDS_OUT->maxZ = MODEL_BOUNDS_OUT->maxZ; } else { MODEL_BOUNDS_OUT->maxZ = tz; }
void boundsTransformToAabb(f32 (*mtx)[4], void *verts, void *bounds);
s32 modelTriangleTransform(void *src, void *dst, f32 (*mtx)[4]);
void modelSlotTriBufferRelease(ModelTriBuffer *buf);
void modelSlotBuildTriangleBufferThunk(s32 slot, void *data, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, f32 scale);
void modelSlotLinkTexAnimTextures(ModelAssetHeader *asset, ModelSlot *slot);
void *memcpy(void *, const void *, unsigned int);
void modelSlotInitTexAnimNodes(ModelAssetHeader *asset, ModelSlot *slot, s32 type);
void modelSlotSetNodeScrollSpeed(s32 id, s16 node, s16 speedX, s16 speedY);
void modelSlotGetNodeScrollSpeed(s32 id, s16 node, s16 *speedXOut, s16 *speedYOut);
void modelSlotAccessNodeScrollSpeed(s32 id, s16 node, s16 speedX, s16 speedY, s16 *speedXOut, s16 *speedYOut, u8 get);
void modelNodeAccessScrollSpeed(TexAnimNode *list, s16 node, s16 speedX, s16 speedY, s16 *speedXOut, s16 *speedYOut, u8 get);
void modelSlotSetNodeAnimMode(s32 id, s16 node, u8 mode);
void modelSlotGetNodeAnimMode(s32 id, s16 node, u8 *modeOut);
void modelSlotAccessNodeAnimMode(s32 id, s16 node, u8 mode, u8 *modeOut, u8 get);
void modelNodeAccessAnimMode(TexAnimNode *list, s16 node, u8 mode, u8 *modeOut, u8 get);
void modelSlotSetNodeFrame(s32 id, s16 node, s32 frame, s32 tick);
void modelNodeSetFrame(TexAnimNode *list, s16 node, s32 frame, s32 tick);
void dlFindTextureCommands(u32 *dl, s32 len, s32 addr, s32 findSecond, TexImageCmdSpan **imgOut, TexImageCmdSpan **img2Out, u32 **primOut);
s32 dlLengthToEndDL(u32 *dl);



typedef struct ModelQuadData {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s16 x[4];
    /* 0x0C */ s16 y[4];
    /* 0x14 */ s16 z[4];
    /* 0x1C */ s16 uv[4][2];
    /* 0x2C */ u8 texWidth; // RenderQuadModelObj.texWidth..texFormat
    /* 0x2D */ u8 texHeight;
    /* 0x2E */ u8 texSize;
    /* 0x2F */ u8 texFormat;
} ModelQuadData;
void modelQuadBuildOutput(ModelSlot *owner, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, f32 scale, f32 yOffset);




// RenderQuadModelObj (kind 2) as the texture loaders see it; same offsets and names. Kept as a view because
// modelSlotLoadAssetTextures/modelSlotClearAssetTextures/modelSlotFreeAssetTextures/modelSlotFreeAssetEntry take it.
typedef struct ModelSlotAsset {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ Mtx *frameMtx0;
    /* 0x18 */ Mtx *frameMtx1;
    /* 0x1C */ Vtx *verts;
    /* 0x20 */ u8 quadCount;
    /* 0x21 */ u8 pad21[3];
    /* 0x24 */ void *textures[4];
    /* 0x34 */ void *palettes[4];
    /* 0x44 */ u8 pad44[0xC];
    /* 0x50 */ TexAnimNode *texAnims;
} ModelSlotAsset;
void modelSlotLoadAssetTextures(ModelAssetHeader *asset, ModelSlotAsset *textures);
void modelSlotClearAssetTextures(ModelAssetHeader *asset, ModelSlotAsset *textures);
void modelSlotsFreeAll(void);
void modelSlotFreeByIndex(s32 arg0, u8 arg1);
void modelSlotGetTransformVectors(s32 slot, f32 *xOut, f32 *yOut, f32 *zOut, f32 *rotXOut, f32 *rotYOut, f32 *rotZOut, f32 *scaleOut, f32 *yOffsetOut, u8 isId);


extern u8 cc_number_of_players;
void modelSlotTransformBoundsAndNodes(s32 slot, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, f32 scale, f32 yOffset, u8 setPos, u8 setRot, u8 setScale, u8 setYOffset, u8 isId);
s32 activeActorBoxOverlapTest(f32 x, f32 y, f32 z, s16 radiusX, s16 radiusY, s16 radiusZ, u16 mask);
void modelSlotSetDistanceOverride(s32 slot, u8 isId, u8 value);
void modelSlotFreeTexAnimNodes(ModelSlot *slot);


typedef struct ModelNodeBufferOwner {
    /* 0x00 */ u8 pad0[0x50];
    /* 0x50 */ TexAnimNode *type2TexAnims;
    /* 0x54 */ u8 pad54[0x64];
    /* 0xB8 */ TexAnimNode *type1TexAnims;
} ModelNodeBufferOwner;
void modelSlotFreeTexAnimBuffers(ModelNodeBufferOwner *owner, u8 type);
void modelSlotFreeAssetTextures(ModelSlotAsset *asset, u8 type);
void modelSlotFreeNestedBuffer(s32 slotIndex, u8 isId);
void modelSlotFreeAssetEntry(void *asset, ModelSlotAsset *textures);


typedef struct DisplayListFreeRecord {
    /* 0x00 */ s32 headStart;
    /* 0x04 */ s32 headEnd;
    /* 0x08 */ s32 tailStart;
    /* 0x0C */ s32 tailEnd;
    /* 0x10 */ ModelAssetHeader *asset;
    /* 0x14 */ s32 freeFrame;
    /* 0x18 */ struct DisplayListFreeRecord *next;
} DisplayListFreeRecord;


extern DisplayListFreeRecord *gDisplayListFreeQueue;
void displayListFreeQueueReset(void);
void displayListFreeQueueAdd(s32 headStart, s32 headEnd, s32 tailStart, s32 tailEnd, ModelAssetHeader *counter);
void displayListFreeQueueProcess(void);


typedef struct DisplayListCmd {
    /* 0x0 */ u32 w0;
    /* 0x4 */ s32 w1;
} DisplayListCmd;


// ModelType1Obj (ModelSlot.unk20, kind 1) with its display-list pointers held as integer addresses.
typedef struct ModelType1ObjAddrs {
    /* 0x00 */ u8 pad0[0xA0];
    /* 0xA0 */ u32 displayListA;
    /* 0xA4 */ u32 displayListACopy;
    /* 0xA8 */ u32 displayListB;
    /* 0xAC */ u32 displayListBCopy;
    /* 0xB0 */ u32 segmentData;
    /* 0xB4 */ s16 modelType;
    /* 0xB6 */ s16 id;
    /* 0xB8 */ TexAnimNode *texAnims;
    /* 0xBC */ s32 subNode;
    /* 0xC0 */ u8 padC0[3];
    /* 0xC3 */ u8 light;
} ModelType1ObjAddrs;


// RenderQuadModelObj (kind 2) with its texture table read as texture keys.
typedef struct RenderQuadTexKeysView {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ s32 textures[8];
    /* 0x44 */ u8 pad44[0xC];
    /* 0x50 */ TexAnimNode *texAnims;
} RenderQuadTexKeysView;
void modelSegmentFreeUnusedTextures(ModelSlot *slot, ModelAssetHeader *asset, ModelType1ObjAddrs *seg);
void dlFreeUnusedTextures(Gfx *arg0, Gfx *arg1, void *arg2, u8 arg3, u8 arg4);


extern u8 D_global_asm_80750AB4;
void modelSlotInitFromAsset(ModelSlot *slot, s32 type);
f32 modelTypeGetDefaultScale(s32 type);
u8 modelTypeNeedsPrivateAsset(s32 type);
void modelSlotReplaceSegment6Commands(ModelSlot *slot);
void dlFreeSegmentCommandTextures(DisplayListCmd *start, DisplayListCmd *end, u8 restore);
void modelSlotsStepSegmentCommands(void);
void modelSlotResolveAssetTextures(ModelSlot *slot, u8 forceLoad, u8 force);
u8 dlResolveNodeTextures(DisplayListCmd *start, DisplayListCmd *end, TexAnimNode *nodes, u8 keep);


// ModelType1Obj (kind 1) as renderModelAnimatedSlot draws it: per-gfx-buffer matrices and display-list copies.
typedef struct ModelType1RenderView {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 rotX;
    /* 0x14 */ f32 rotY;
    /* 0x18 */ f32 rotZ;
    /* 0x1C */ u8 pad1C[4];
    /* 0x20 */ Mtx frameMtx[2];
    /* 0xA0 */ Gfx *displayListsA[2];
    /* 0xA8 */ Gfx *displayListsB[2];
    /* 0xB0 */ void *segmentData;
    /* 0xB4 */ s16 modelType;
    /* 0xB6 */ s16 id;
    /* 0xB8 */ void *texAnims;
    /* 0xBC */ u8 padBC[4];
    /* 0xC0 */ s16 maxDist;
    /* 0xC2 */ u8 fullBright;
    /* 0xC3 */ u8 light;
    /* 0xC4 */ u8 surfaceType;
    /* 0xC5 */ u8 mapFlags;
} ModelType1RenderView;
Gfx *renderModelAnimatedSlot(ModelType1RenderView *obj, Gfx *gfx, f32 camX, f32 camY, f32 camZ, u8 useLight, s16 lightArg, s32 unused);



extern u8 D_global_asm_807F6009;

extern void *D_global_asm_807F600C;

extern s32 D_global_asm_807F5FD8;



Gfx *renderModelQuadGfx(RenderQuadModelObj *obj, Gfx *gfx, f32 camX, f32 camY, f32 camZ, u8 useLight, s16 lightArg, s32 unused) {
    f32 modelMtx[4][4];
    f32 tmpMtx[4][4];
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    s32 texA;
    s32 texB;
    u8 dualTex;
    s16 primLod;
    f32 dx;
    f32 screenX;
    f32 screenY;
    f32 dist;
    f32 dy;
    f32 dz;
    s32 pad0;
    f32 scale;
    s16 limit;
    s32 i;
    s32 vtxOffset;
    s16 pad16;
    s16 alpha;
    u8 usedTlut;
    u8 opaque;
    u8 red;
    u8 green;
    u8 blue;
    Mtx *mtx;
    s32 pad[1];

    vtxOffset = 0;
    usedTlut = 0;
    if (useLight) {
        dx = camX - obj->x;
        dy = camY - obj->y;
        dz = camZ - obj->z;
        dx *= dx;
        dy *= dy;
        dz *= dz;
        dist = sqrtf(dx + dy + dz);
        limit = renderScaleDistanceByFov(obj->maxDist);
        if (limit < dist) {
            return gfx;
        }
    }
    if (obj->light != 0) {
        lightQueueKeyframed(obj->light, obj->id, obj->x, obj->y, obj->z, obj->maxDist, dist / limit, lightArg);
    }
    if (useLight) {
        if (mapPointOutsideClipBounds(obj->x, obj->y, obj->z, 0, 0) != 0) {
            return gfx;
        }
    } else {
        limit = -0x8000;
        dist = 1.0f;
    }
    if (obj->flags & 0x10) {
        return gfx;
    }
    if (obj->flags & 8) {
        camProjectToScreen(obj->x, obj->y, obj->z, &screenX, &screenY, 0, 1.0f, cc_player_index);
        mapSearchTableAddProbe(obj, screenX, screenY, dist);
        if (mapSearchTableGetValue(obj) != 0) {
            return gfx;
        }
    }
    D_global_asm_807F5FD8 += 1;
    if (obj->textures[0] == NULL) {
        modelSlotLoadAssetTextures(D_global_asm_807F6000[(s16)hashTableLookup(obj->id)].asset, (ModelSlotAsset *)obj);
    }
    modelCalcFacingAngles(obj->x, obj->y, obj->z, camX, camY, camZ, &angleX, &angleY, &angleZ, obj->flags & 4);
    guTranslateF(modelMtx, 0.0f, -obj->averageY, 0.0f);
    if (angleX != 0.0) {
        guRotateF(tmpMtx, angleX, 1.0f, 0.0f, 0.0f);
        guMtxCatF(modelMtx, tmpMtx, modelMtx);
    }
    if (angleY != 0.0) {
        guRotateF(tmpMtx, angleY, 0.0f, 1.0f, 0.0f);
        guMtxCatF(modelMtx, tmpMtx, modelMtx);
    }
    if (obj->scale != 1.0) {
        guScaleF(tmpMtx, obj->scale, obj->scale, obj->scale);
        guMtxCatF(modelMtx, tmpMtx, modelMtx);
    }
    guTranslateF(tmpMtx, obj->x, obj->y + obj->averageY * obj->scale, obj->z);
    guMtxCatF(modelMtx, tmpMtx, modelMtx);
    switch (D_global_asm_807444FC) { // NUMERIC: double-buffer index (D_global_asm_807444FC ^= 1 each frame): picks frameMtx0 or frameMtx1
    case 0:
        mtx = obj->frameMtx0 + cc_player_index;
        break;
    case 1:
        mtx = obj->frameMtx1 + cc_player_index;
        break;
    }
    guMtxF2L(modelMtx, mtx);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, ~0);
    gSPMatrix(gfx++, osVirtualToPhysical(mtx), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    if (dist < (limit * 3) / 4) {
        opaque = 1;
        alpha = 0xFF;
    } else {
        opaque = 0;
        alpha = ((dist - (limit * 3) / 4) / ((f32)limit - (limit * 3) / 4)) * 255.0f;
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        alpha = 0xFF - alpha;
    }
    modelKongVisibilityCheck(obj->modelType, &opaque, &alpha);
    if (useLight && obj->fullBright == 0) {
        lightSampleColorAtPosition(obj->x, obj->y, obj->z, 0, &red, &green, &blue, lightArg);
        scale = obj->surfaceType / 15.0f;
        red = red * scale;
        green = green * scale;
        blue = blue * scale;
    } else {
        red = green = blue = 0xFF;
    }
    for (i = 0; i < obj->quadCount; i++) {
        texAnimFindNodeFrame((RenderQuadTexKeysView *)obj, i, &texA, &texB, &dualTex, &primLod);
        gDPPipeSync(gfx++);
        if (obj->flags & 2) {
            if (opaque != 0) {
                gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_AA_ZB_TEX_EDGE2);
            } else {
                gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_ZB_XLU_SURF2);
            }
        } else if (obj->flags & 1) {
            gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_ZB_XLU_SURF2);
        } else {
            gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_XLU_SURF2);
        }
        gDPSetCycleType(gfx++, G_CYC_2CYCLE);
        if ((obj->flags & 1) || (obj->flags & 2)) {
            gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_FOG | G_SHADING_SMOOTH);
        } else {
            gSPSetGeometryMode(gfx++, G_SHADE | G_FOG | G_SHADING_SMOOTH);
        }
        gDPSetPrimColor(gfx++, 0, primLod, red, green, blue, alpha);
        switch (dualTex) {
        case 0:
            gDPSetCombineMode(gfx++, G_CC_MODULATEIA_PRIM, G_CC_PASS2);
            gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
            if (D_global_asm_807F6009 != 2 || texA != (s32)D_global_asm_807F600C) {
                switch (obj->texSize) {
                case G_IM_SIZ_4b:
                    gDPLoadTextureBlock_4b(gfx++, OS_PHYSICAL_TO_K0(texA), obj->texFormat, obj->texWidth, obj->texHeight, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    if (obj->texFormat == 2) {
                        gDPSetTextureImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, obj->palettes[i]);
                        gDPTileSync(gfx++); gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 0x100, G_TX_LOADTILE, 0, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
                        gDPLoadSync(gfx++);
                        gDPLoadTLUTCmd(gfx++, G_TX_LOADTILE, 15); gDPPipeSync(gfx++);
                        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
                        usedTlut = 1;
                    }
                    break;
                case G_IM_SIZ_8b:
                    gDPLoadTextureBlock(gfx++, OS_PHYSICAL_TO_K0(texA), obj->texFormat, G_IM_SIZ_8b, obj->texWidth, obj->texHeight, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    if (obj->texFormat == 2) {
                        gDPSetTextureImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, obj->palettes[i]);
                        gDPTileSync(gfx++); gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 0x100, G_TX_LOADTILE, 0, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
                        gDPLoadSync(gfx++);
                        gDPLoadTLUTCmd(gfx++, G_TX_LOADTILE, 255); gDPPipeSync(gfx++);
                        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
                        usedTlut = 1;
                    }
                    break;
                case G_IM_SIZ_16b:
                    gDPLoadTextureBlock(gfx++, OS_PHYSICAL_TO_K0(texA), obj->texFormat, G_IM_SIZ_16b, obj->texWidth, obj->texHeight, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    break;
                case G_IM_SIZ_32b:
                    gDPLoadTextureBlock(gfx++, OS_PHYSICAL_TO_K0(texA), obj->texFormat, G_IM_SIZ_32b, obj->texWidth, obj->texHeight, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    break;
                }
            }
            D_global_asm_807F600C = (void *)texA;
            break;
        case 1:
            gDPSetCombineLERP(gfx++, TEXEL1, TEXEL0, PRIM_LOD_FRAC, TEXEL0, TEXEL1, TEXEL0, PRIM_LOD_FRAC, TEXEL0, COMBINED, 0, PRIMITIVE, 0, COMBINED, 0, 0, COMBINED);
            gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
            gDPSetTextureLOD(gfx++, G_TL_TILE);
            gDPSetTextureImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, texA);
            gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
            gDPLoadSync(gfx++);
            gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, ((obj->texWidth * obj->texHeight * 2) >> 1) - 1, CALC_DXT(obj->texWidth, 2));
            gDPSetTextureImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, texB);
            gDPTileSync(gfx++);
            gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x100, G_TX_LOADTILE, 0, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
            gDPLoadSync(gfx++);
            gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, ((obj->texWidth * obj->texHeight * 2) >> 1) - 1, CALC_DXT(obj->texWidth, 2));
            gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, obj->texWidth / 4, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPSetTileSize(gfx++, G_TX_RENDERTILE, 2, 2, ((obj->texWidth - 1) << 2) + 2, ((obj->texHeight - 1) << 2) + 2);
            gDPSetTile(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, obj->texWidth / 4, 0x100, 1, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPSetTileSize(gfx++, 1, 2, 2, ((obj->texWidth - 1) << 2) + 2, ((obj->texHeight - 1) << 2) + 2);
            D_global_asm_807F600C = NULL;
            break;
        }
        gSPVertex(gfx++, osVirtualToPhysical(obj->verts + vtxOffset), 4, 0);
        gSP2Triangles(gfx++, 0, 1, 2, 0, 0, 2, 3, 0);
        vtxOffset += 4;
        D_global_asm_807F6009 = 2;
    }
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetTextureLOD(gfx++, G_TL_LOD);
    if (usedTlut != 0) {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
    }
    gDPSetDepthSource(gfx++, G_ZS_PIXEL);
    return gfx;
}
void modelKongVisibilityCheck(s16 type, u8 *visibleOut, s16 *alphaOut);
void modelSlotSetTranslucent(s32 slot, u8 isId, u8 enable);
void texAnimUpdateNodes(ModelType1ObjAddrs *seg);
void texAnimFindNodeFrame(RenderQuadTexKeysView *owner, s32 index, s32 *texAOut, s32 *texBOut, u8 *dualOut, s16 *lodOut);
void texAnimNodeUpdateBuffers(TexAnimNode *node, s32 *texAOut, s32 *texBOut, u8 *dualOut, s16 *lodOut);
s32 texAnimNodeAdvance(TexAnimNode *node, s32 *frameOut, s32 *nextFrameOut);


// Sprite draw node (the ModelSlotSubNode a model owns): chained by spriteListBuildDisplayChain in ascending texture
// key order (spriteListInsertByTexture) so spriteListRender reloads a texture only when the key changes; 0x38 bytes.
typedef struct SpriteDisplayNode {
    /* 0x00 */ u32 key;
    /* 0x04 */ f32 scaleXZ;
    /* 0x08 */ u8 texWidth;
    /* 0x09 */ u8 texHeight;
    /* 0x0A */ u8 texFormat;
    /* 0x0B */ u8 texSize;
    /* 0x0C */ s16 baseHalfWidth;
    /* 0x0E */ s16 baseHalfDepth;
    /* 0x10 */ s16 halfWidth;
    /* 0x12 */ s16 halfDepth;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ f32 z;
    /* 0x20 */ s16 groundX;
    /* 0x22 */ s16 groundZ;
    /* 0x24 */ s16 animTextureId;
    /* 0x26 */ s16 yaw;
    /* 0x28 */ s16 yawOffset;
    /* 0x2A */ s16 fullAlphaDist;
    /* 0x2C */ s16 maxDist;
    /* 0x2E */ u8 baseAlpha;
    /* 0x2F */ u8 alpha;
    /* 0x30 */ u8 zBuffered;
    /* 0x31 */ u8 pad31[3];
    /* 0x34 */ struct SpriteDisplayNode *next;
} SpriteDisplayNode;
void modelCalcFacingAngles(f32 x, f32 y, f32 z, f32 targetX, f32 targetY, f32 targetZ, f32 *angleXOut, f32 *angleYOut, f32 *angleZOut, u8 mode);


// ModelKindObj as spriteListBuildDisplayChain reads it: kind-2 fields at their RenderQuadModelObj offsets, type1* at ModelType1Obj's.
typedef struct ModelSpriteSource {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 type2YOffset;
    /* 0x14 */ f32 type1RotY;
    /* 0x18 */ u8 pad18[4];
    /* 0x1C */ f32 type1YOffset;
    /* 0x20 */ u8 pad20[0x2E];
    /* 0x4E */ u8 flags;
    /* 0x4F */ u8 pad4F;
    /* 0x50 */ TexAnimNode *texAnims;
    /* 0x54 */ SpriteDisplayNode *subNode;
    /* 0x58 */ u8 pad58[0x60];
    /* 0xB8 */ TexAnimNode *type1TexAnims;
    /* 0xBC */ SpriteDisplayNode *type1SubNode;
} ModelSpriteSource;
SpriteDisplayNode *spriteListBuildDisplayChain(RenderEntry *listA, RenderEntry *listB, f32 camX, f32 camY, f32 camZ);
SpriteDisplayNode *spriteListInsertByTexture(SpriteDisplayNode *head, SpriteDisplayNode *node);
void modelSlotSetScaleXZ(s16 slot, u8 isId, f32 value);
u32 osVirtualToPhysical(void *);
Gfx *spriteListRender(Gfx *gfx, SpriteDisplayNode *list);



extern s16 D_global_asm_807F6028;

extern s16 D_global_asm_807F60A8;

extern u8 D_global_asm_807F6938;
void modelPendingCountsReset(void);


typedef struct ModelPendingQueueEntry {
    /* 0x0 */ s16 id;
    /* 0x2 */ s16 key;
    /* 0x4 */ u8 done;
    /* 0x5 */ u8 pad5;
} ModelPendingQueueEntry;


extern ModelPendingQueueEntry D_global_asm_807F6030[];

extern s16 D_global_asm_807F60B0[];


extern u8 D_global_asm_807F7140;
void modelPendingQueueInsert(RenderEntry *entry, u8 allowDefault);
void modelPendingEntriesProcess(void);


// One ModelSlot as modelSlotSerializeAll saves it.
typedef struct ModelSlotSerializedOut {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 scale;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ f32 rotX;
    /* 0x1C */ f32 rotY;
    /* 0x20 */ f32 rotZ;
    /* 0x24 */ f32 yOffset;
    /* 0x28 */ s16 modelType;
    /* 0x2A */ s16 csModelId;
    /* 0x2C */ s16 kind;
    /* 0x2E */ u8 light;
    /* 0x2F */ u8 flags;
} ModelSlotSerializedOut;
 /* 0x30 */


extern u8 *gSavedMapModelData;

extern u8 D_global_asm_807F66F0[];
void modelSlotSerializeAll(u8 **bufOut, s32 *sizeOut);
void modelSlotsPackRecords(u8 **bufOut, s32 *countOut);
void modelRecordFindAndSet(u8 *records, s32 count, s16 id, s16 value);


// The CsState fields modelSlotsApplyRecords keeps across a restored record.
typedef struct ModelSlotStateSnapshot {
    /* 0x00 */ void *heapBlock;
    /* 0x04 */ u8 pad4[0xC];
    /* 0x10 */ s16 sfxSources[2];
    /* 0x14 */ u8 pad14[0x80];
    /* 0x94 */ Actor *camPathActor;
    /* 0x98 */ u8 pad98[4];
} ModelSlotStateSnapshot;
void modelSlotsApplyRecords(u8 *records, s32 count);
void modelSlotOrFlags(s32 csId, u8 flags);
void modelSlotClearFlags(s32 csId, u8 flags);
s32 modelSlotIsAlphaVisible(s16 id);
s16 modelSlotGetType(s16 id);

#endif
