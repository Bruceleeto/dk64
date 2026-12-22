// gridBuildNodeLists: C from the decomp_dk64 repo (its src/global/F9450_grid_nodes.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_gridBuildNodeLists
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "cutscene.h"
#include "sched.h"
#include "proto/global/104F0_eeprom.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/5E020_hash_table.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/AA960_pickup_drops.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"

extern PlayerStruct *character_change_array;

extern u8 cc_number_of_players;

extern u8 cc_player_index;

extern PlayerState *extra_player_info_pointer;

extern s32 current_map;


// A sphere the grid tests nodes against: the player's own (D_global_asm_807FD740) and extra ones
// appended per player (D_global_asm_807FD780 lists).
typedef struct GridBounds {
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
} GridBounds;


typedef struct GridBoundsNode {
    GridBounds bounds;
    struct GridBoundsNode *next;
} GridBoundsNode;


// Collectable model node in a grid cell list (D_global_asm_80754244[cell]) or the global list D_global_asm_807FD72C.
typedef struct GridNode {
    s16 modelSlot;
    s16 modelType;
    s16 requiredActorType;
    s16 flagIndex;
    s16 x;
    s16 y;
    s16 z;
    u8 collected;
    u8 padF;
    s16 delay;
    u8 playSound;
    u8 collisionOverride;
    u8 typeIndex;
    u8 pad15[3];
    struct GridNode *next;
} GridNode;
 // size = 0x1C

// Collected node flying to its queue slot (D_global_asm_807FD730 list).
typedef struct GridActiveNode {
    s16 modelSlot;
    s16 modelType;
    f32 startX;
    f32 startY;
    f32 startZ;
    u8 started;
    u8 pad11[3];
    f32 progress;
    u8 delay;
    u8 playSound;
    u8 collisionOverride;
    u8 pad1B;
    struct GridActiveNode *next;
} GridActiveNode;
 // size = 0x20

// D_global_asm_80753EF0: 0x2A collectable model types.
typedef struct GridTypeEntry {
    s16 modelType;
    s8 queueSlot;
    u8 pad3;
    f32 speed;
    f32 limit;
    s16 requiredActorType;
    s16 actorType;
    s16 yOffset;
    s16 radius;
} GridTypeEntry;
 // size = 0x14

typedef struct DelayedSpawn {
    s32 isActor;
    s32 type;
    s16 x;
    s16 y;
    s16 z;
    s16 padE;
    s32 timer;
} DelayedSpawn;
extern GridTypeEntry D_global_asm_80753EF0[42];
extern u8 gKongAbilityEnergyMoveLevel[8];
extern DelayedSpawn *D_global_asm_80754240;
extern GridNode **D_global_asm_80754244;
extern s32 gRespawnPickupActorTypes[7];
extern s32 gRespawnPickupModelTypes[6];
void gridRebuildNodeLists(void);


extern GridBounds D_global_asm_807FD740[];

extern GridBoundsNode *D_global_asm_807FD780[];


extern u16 D_global_asm_807F9450;

extern u16 D_global_asm_807F9452;

extern u16 D_global_asm_807F9454;

extern u16 D_global_asm_807F9456;

extern s16 D_global_asm_807FD720;

extern s16 D_global_asm_807FD722;

extern s16 D_global_asm_807FD724;

extern s16 D_global_asm_807FD726;

extern s16 D_global_asm_807FD728;

extern GridNode *D_global_asm_807FD72C;

extern GridActiveNode *D_global_asm_807FD730;

extern u8 D_global_asm_807FD738;

extern u8 D_global_asm_807FD798;


void gridBuildNodeLists(void) {
    s32 cursor;
    s32 found;
    f32 posX;
    f32 posY;
    f32 posZ;
    s16 modelId;
    s16 type;
    GridNode *head;
    GridTypeEntry *typeEntry;
    GridNode *node;
    GridNode *tail;
    GridNode *copy;
    s16 zMin;
    s32 cellIdx;
    s32 xi;
    s32 zi;
    s32 i;
    s32 pad;
    s32 idx;
    u8 *asset;
    u8 *entryData;
    u8 *unusedOut;
    s32 entryCount;
    ModelAssetEntry *entries;
    u16 baseCount;
    u16 count;
    s16 mapObjectId;

    tail = NULL;
    head = NULL;
    entryCount = 0;
    D_global_asm_807FD738 = 0;
    if (D_global_asm_807FBB64 & 0x10000) {
        D_global_asm_80754240 = malloc(60 * sizeof(DelayedSpawn));
        heapClearBlock(D_global_asm_80754240);
    } else {
        D_global_asm_80754240 = NULL;
    }
    baseCount = modelTypeCountBeforeMap(current_map);
    asset = getPointerTableFile(9, current_map, 1, 1);
    if (asset != NULL) {
        modelAssetGetSubtables(asset, &entryData, &unusedOut);
        entryCount = *(s32 *) entryData;
        entries = (ModelAssetEntry *) (entryData + 4);
    }
    D_global_asm_807FD726 = 0;
    D_global_asm_807FD728 = 0;
    D_global_asm_807FD730 = NULL;
    D_global_asm_807FD72C = NULL;
    for (i = 0; i < cc_number_of_players; i++) {
        D_global_asm_807FD740[i].x = 0.0f;
        D_global_asm_807FD740[i].y = 0.0f;
        D_global_asm_807FD740[i].z = 0.0f;
        D_global_asm_807FD740[i].radius = 0.0f;
        D_global_asm_807FD780[i] = NULL;
    }
    D_global_asm_807FD798 = 0;
    slotQueueInit(1);
    typeEntry = D_global_asm_80753EF0;
    for (i = 0; i < sizeof(D_global_asm_80753EF0) / sizeof(D_global_asm_80753EF0[0]); i++) {
        type = typeEntry->modelType;
        cursor = 0;
        while (modelSlotFindByType(type, &cursor, &posX, &posY, &posZ, &modelId, &mapObjectId) != 0) {
            node = malloc(sizeof(GridNode));
            node->x = posX;
            node->y = posY;
            node->z = posZ;
            node->modelSlot = modelId;
            node->requiredActorType = typeEntry->requiredActorType;
            node->modelType = type;
            node->collected = 0;
            node->delay = 0;
            node->playSound = 1;
            node->collisionOverride = 0;
            node->typeIndex = i;
            if (modelTypeIsCounted(typeEntry->modelType) != 0) {
                found = 0;
                idx = 0;
                count = 0;
                while (found == 0 && idx < entryCount) {
                    if (mapObjectId == entries[idx].mapObjectId) {
                        found = 1;
                    } else {
                        idx++;
                    }
                    if (found == 0 && modelTypeIsCounted(entries[idx - 1].modelType) != 0) {
                        count++;
                    }
                }
                if (found != 0) {
                    node->flagIndex = baseCount + count;
                } else {
                    node->flagIndex = -1;
                }
            } else {
                node->flagIndex = -1;
            }
            node->next = NULL;
            if (tail != NULL) {
                tail->next = node;
            } else {
                head = node;
            }
            tail = node;
        }
        typeEntry++;
    }
    D_global_asm_807FD726 = D_global_asm_807F9450 * D_global_asm_807F9454;
    D_global_asm_807FD728 = D_global_asm_807F9452 * D_global_asm_807F9456;
    D_global_asm_807FD722 = D_global_asm_807FD726 / 500 + 1;
    D_global_asm_807FD724 = D_global_asm_807FD728 / 500 + 1;
    D_global_asm_807FD720 = D_global_asm_807FD722 * D_global_asm_807FD724;
    D_global_asm_80754244 = malloc(D_global_asm_807FD720 * sizeof(GridNode *));
    cellIdx = 0;
    for (zi = 0; zi < D_global_asm_807FD724; zi++) {
        for (xi = 0; xi < D_global_asm_807FD722; xi++) {
            D_global_asm_80754244[cellIdx] = NULL;
            tail = NULL;
            for (node = head; node != NULL; node = node->next) {
                if (node->x >= (s16) (xi * 500) && node->x < (s16) (xi * 500 + 500)) {
                    zMin = zi * 500;
                    if (node->z >= zMin && node->z < (s16) (zi * 500 + 500)) {
                        copy = malloc(sizeof(GridNode));
                        memcpy(copy, node, sizeof(GridNode));
                        copy->next = NULL;
                        if (tail != NULL) {
                            tail->next = copy;
                        } else {
                            D_global_asm_80754244[cellIdx] = copy;
                        }
                        tail = copy;
                    }
                }
            }
            cellIdx++;
        }
    }
    while (head != NULL) {
        node = head;
        head = node->next;
        free(node);
    }
    if (entryCount != 0) {
        assetSetImmediateFree();
        assetFreeBuffer(asset, 0x1C0, 0x14);
    }
}
void gridSetNodeBounds(u8 playerIndex, f32 x, f32 y, f32 z, f32 radius);
void gridAppendPositionNode(u8 playerIndex, f32 x, f32 y, f32 z, f32 radius);
s32 gridTypeEntryIndex(s16 modelType);
s32 gridCoordsToIndex(f32 x, f32 z);
void gridMoveNode(s16 modelSlot, f32 x, f32 y, f32 z);
void gridAddModelNode(s16 modelSlot, s16 modelType, s16 delay, u8 playSound, u8 collisionOverride, u8 isGlobal);
void gridFreeAllNodeLists(void);
void gridFreeAllActiveNodes(void);
GridActiveNode *gridActiveNodeCreate(GridNode *src);
s32 gridResolveQueueSlot(s32 slot, s32 modelType, u8 override);
void cutsceneStartFlag16CPath(void);


extern s8 D_critter_80029FA0;
 // lives in the critter overlay: only valid while it is loaded
extern u8 D_global_asm_8076A0AB;
void gridCollectItem(u8 playerIndex, s32 modelType, u8 collisionOverride);
void gridSpawnBunchItems(u8 playerIndex, s16 modelSlot, Actor *player);
void gridSpawnAmmoCrateItems(u8 playerIndex, s16 modelSlot, Actor *player, u16 parentType);
s32 actorTypeIsRespawnPickup(s32 actorType);
s32 modelTypeIsRespawnPickup(s32 modelType);
void respawnPickRandomPickup(s32 *actorType, s32 *delay);
void delayedSpawnQueueAdd(s32 type, s32 isActor, s16 x, s16 y, s16 z, s32 delay);
s32 delayedSpawnQueueContains(s32 type, s32 isActor, s16 x, s16 y, s16 z);
void delayedSpawnQueueAddActor(s32 type, s32 delay, s16 x, s16 y, s16 z);
void delayedSpawnQueueAddRandomEffectPickup(s16 x, s16 y, s16 z);
void delayedSpawnQueueAddModel(s32 type, s16 x, s16 y, s16 z, s32 delay);
void delayedSpawnQueueTick(void);


extern GridActiveNode *D_global_asm_807FD734;
void gridCollectNodesInBounds(GridNode *node, u8 playerIndex, GridBounds *bounds);
void gridDispatchRect(u8 playerIndex, GridBounds *bounds);


extern ModelSlot *D_global_asm_807F6000;
s32 gridCheckNodeCondition(s16 modelSlot, u8 playerIndex, u16 modelType);


extern s16 D_global_asm_807FD790[];

extern u8 D_global_asm_807444FC;

extern s16 D_global_asm_8076A0AA;
void gridUpdatePlayerNodes(u8 playerIndex);
s32 kongUsesAbilityEnergy(s16 kong);
s32 anyKongUsesAbilityEnergy(void);
void gridTickPlayers(void);
s32 listContainsS16(s16 value);



extern EffectGridAsset D_global_asm_8071FC58;
void effectSpawnRandomSpread(f32 x, f32 y, f32 z, f32 scale, f32 spread, s32 count);
f32 pickupModelYOffset(u32 actorType);
void gridCollectActorsInRange(u8 playerIndex);


extern Actor *gPlayerPointer;

extern u8 D_global_asm_80745838;
void playerStateHandleSoundEffects(s16 modelType, u8 playerIndex);

#endif
