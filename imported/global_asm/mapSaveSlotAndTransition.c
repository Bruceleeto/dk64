// mapSaveSlotAndTransition: C from the decomp_dk64 repo (its src/global/3C10_map_transition.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_mapSaveSlotAndTransition
#include "common.h"
#include "sched.h"
#include "actor.h"
#include "map.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/136820_fault.h"
#include "proto/global/15050_heap.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/AA960_pickup_drops.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"

typedef struct {
    s32 map;
    s32 targetMap;
    s32 exitIndex;
} Struct807447A0;


typedef struct {
    s32 overlayFlags;
    s32 cutsceneFlags;
    s32 overlayBufferSize;
} Struct8074482C;


typedef struct {
    u16 map;
    u16 targetMap;
    u8 exitIndex;
} Struct8074475C;


typedef struct {
    s32 key;
    s32 value;
} KeyValuePair;


/* Extern variables */
extern u8 is_cutscene_active;

extern u8 gTransitionPhase;

extern s32 gInitialMap;

extern s32 gInitialExit;
extern u8 gMapHubWorldIndex[224];
extern u16 gWorldBananaDeliveryGoals[8];
extern s16 gWorldGoldenBananaGoals[8];
extern s8 gWorldSecretGoalDiscounts[16];
extern u8 D_global_asm_807446F0[16];
extern u16 gWorldBossMaps[8];
extern s16 D_global_asm_80744710[8];
extern s32 gKongUnlockFlags[5];
extern u16 gWorldLobbyMaps[10];
extern u16 gWorldMainMaps[10];
extern Struct8074475C gDeathRespawnOverrides[11];
extern Struct807447A0 gMapExitDestinations[8];
extern KeyValuePair gKongActorTypeFlags[4];
extern u8 gPendingLoadSpawnCount;
extern u8 D_global_asm_80744824;
extern u8 gHasPendingTransition;
extern Struct8074482C gMapLevelSettings[221];
extern const u8 gMapTitleMaps[80];
extern const u8 gMapTitleTextIds[80];

extern s32 current_map;

extern u8 D_global_asm_8076A0AB;

extern u8 D_global_asm_8076A0B1;

extern s8 gMapLoadCountdown;

extern u8 *gSavedMapModelData;

extern Actor *gPlayerPointer;

extern s32 D_global_asm_807FBB68;

extern u16 gLevelCollectibleCounts[];

extern f32 loading_zone_transition_speed;
void func_8002920C(void);
extern Struct8076A160 D_global_asm_8076A160[18];
extern u8 loading_zone_transition_type;
extern u8 D_8076AEE1;
extern s16 gSavedSlotSpawnFlags;
extern f32 gSavedSlotSpawnX;
extern f32 gSavedSlotSpawnY;
extern f32 gSavedSlotSpawnZ;
extern s16 gSavedSlotSpawnYaw;
extern s16 D_global_asm_8076AEF2;
extern u16 gPendingTransitionMap;
extern u8 gPendingTransitionExit;
extern u8 D_8076AEF7;
extern u8 D_8076AEF8[8];
s32 playerGetActorTypeFlag(s32 *outValue);
s32 mapIsLobby(s32 map);
u8 mapGetWorldIndex(u8 map);
s32 mapGetConfigValue(s32 unused, s32 index);
u8 getLevelIndex(u8 map, u8 checkBossMap);
u8 mapHasCollectedSufficientItems(void);
void mapSlotArrayInit(void);
void screenSetTransitionFadeType(u8 fadeType);
void screenApplyTransitionFadeType(void);
void mapSetPendingTransition(s16 map, u8 exitIndex);
void mapExecuteDeathTransition(s32 unused);
void mapExecuteVoidTransition(void);
void mapRequestTransition(s32 map, s32 exitIndex);
void mapRequestTransitionFast(s32 map, s32 exitIndex);
void mapCheckAutoTransition(void);
void mapLoadSavedSlotSpawn(s32 map);
void mapTransitionExitCurrent(s32 map, s32 exitIndex);
void mapSetTransitionExtraCounter(u8 count);
void mapSpawnPendingPickups(void);
s32 mapFindPreviousSavedMap(s32 *outMap, s32 *outExitIndex);
void mapTransitionToPreviousOrExit(void);
void mapTransitionToMenuOrPrevious(void);
s32 mapFindSlotByMap(s16 target);


extern u8 D_global_asm_80750ACC;

extern s32 D_global_asm_807F6C28;

extern s32 D_global_asm_807FD56C;

extern s16 D_global_asm_807FD570;


void mapSaveSlotAndTransition(s32 map, s32 exitIndex, s32 returnExitIndex, s16 flags) {
    Actor *player;
    s32 serializedSize;
    s32 i;
    s32 found;
    s32 k;
    f32 r;
    f32 g;
    f32 b;
    s32 pad;
    PlayerState *playerState;

    found = 0;
    i = 0;
    while (i < 18 && !found) {
        if (D_global_asm_8076A160[i].inUse != 0 && current_map == D_global_asm_8076A160[i].map) {
            found = 1;
        } else {
            i++;
        }
    }
    if (found) {
        mapSlotFree(current_map);
    } else {
        found = 0;
        i = 0;
        while (i < 18 && !found) {
            if (D_global_asm_8076A160[i].inUse == 0) {
                found = 1;
            } else {
                i++;
            }
        }
        if (!found) {
            raiseException(0xA, 0, 0, 0);
        }
    }
    gridFreeAllActiveNodes();
    modelSlotSerializeAll(&D_global_asm_8076A160[i].modelData, &serializedSize);
    heapRegisterSurvivor(&D_global_asm_8076A160[i].modelData);
    modelSlotsPackRecords(&D_global_asm_8076A160[i].records, &D_global_asm_8076A160[i].recordSize);
    if (D_global_asm_8076A160[i].records != NULL) {
        heapRegisterSurvivor(&D_global_asm_8076A160[i].records);
    }
    D_global_asm_8076A160[i].flags = flags;
    if (flags & 1) {
        player = gPlayerPointer;
        D_global_asm_8076A160[i].x = player->x;
        D_global_asm_8076A160[i].y = player->y;
        D_global_asm_8076A160[i].z = player->z;
        D_global_asm_8076A160[i].yaw = player->yaw;
    }
    D_global_asm_8076A160[i].map = current_map;
    if (flags & 2) {
        D_global_asm_8076A160[i].returnExitIndex = returnExitIndex;
    }
    for (k = 0; k < D_global_asm_807F6C28; k++) {
        lightGetColor(&r, &g, &b, k);
        D_global_asm_8076A160[i].rgb[k][0] = r * 255.0;
        D_global_asm_8076A160[i].rgb[k][1] = g * 255.0;
        D_global_asm_8076A160[i].rgb[k][2] = b * 255.0;
    }
    D_global_asm_80750ACC = TRUE;
    playerState = gPlayerPointer->customState;
    D_global_asm_807FD56C = playerState->stateFlags;
    if (playerState->heldActor != NULL) {
        D_global_asm_807FD570 = playerState->heldActor->actorType;
    } else {
        D_global_asm_807FD570 = 0;
    }
    D_global_asm_8076A160[i].inUse = TRUE;
    mapRequestTransition(map, exitIndex);
}
s32 mapSlotSetModelRecord(s32 map, s16 recordId, s16 value);
void mapSlotFree(s32 map);
void mapSlotArrayResetAll(void);
void mapTransitionToWorldHub(s32 index);
s32 mapFindSlotIndex(s32 map);
s16 mapFindSavedPositionSlot(f32 *outX, f32 *outY, f32 *outZ);
s32 mapFindClosestTargetNearSavedPos(s16 *typeList, u8 typeCount, s32 *outMap);
void mapApplyLevelFlags(s16 index);
s32 mapGetOverlayBufferSize(s16 index);
u8 mapTitleCheckShow(s16 id, u8 *outVal);

#endif
