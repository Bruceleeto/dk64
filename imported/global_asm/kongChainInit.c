// kongChainInit: C from the decomp_dk64 repo (its src/global/CC800_player_setup.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_kongChainInit
#include "common.h"
#include "actor.h"
#include "proto/global/10D2D0_health_hud.h"
#include "proto/global/126260_command_queue.h"
#include "proto/global/131B0_rumble.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/5650_timer_queue.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/E4090_player_input.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F600_controller_input.h"
#include "proto/global/FCCD0_slot_queue.h"


extern Actor *gLastSpawnedActor;

extern Actor *gCurrentPlayer;

extern Actor *gPlayerPointer;

extern u8 cc_number_of_players;

extern u8 cc_player_index;

extern PlayerState *extra_player_info_pointer;

extern s16 D_global_asm_807FD584;


extern s16 gLevelCollectibleCounts[];


typedef struct ChainOffsets8 {
    /* 0x00 */ f32 offsetX[8];
} ChainOffsets8;


typedef struct ChainOffsets11 {
    /* 0x00 */ f32 offsetX[11];
} ChainOffsets11;


typedef struct ChainOffsets4 {
    /* 0x00 */ f32 offsetX[4];
} ChainOffsets4;
extern FillRectEntry gSplitScreenDividerRects[22];
extern ViewportLayout gViewportLayouts[30];
extern s32 gPlayTimeBaseSeconds;
extern u8 D_global_asm_80750AB4;
extern u8 D_global_asm_80750AB8;
extern u8 D_global_asm_80750ABC;
extern u8 D_global_asm_80750AC0;
extern u16 gMinigameCoinCount;
extern u16 D_global_asm_80750AC8;
extern u8 D_global_asm_80750ACC;
extern u8 D_global_asm_80750AD0;
extern u8 gBossRoundNumber;
extern ChainOffsets8 D_global_asm_80750AD8;
extern ChainOffsets11 D_global_asm_80750AF8;
extern ChainOffsets4 D_global_asm_80750B24;
extern s32 sRefillSlotIds[5];
void collectibleCountsClear(void);
s32 playerGetModelAssetId(void);


typedef struct LinkedActorState {
    /* 0x0 */ Actor *rider;
    /* 0x4 */ Actor *target;
    /* 0x8 */ u8 riderPlayer;
} LinkedActorState;
void playerSpawnMinecart(s32 actorType, u8 riderPlayer, Actor *parent);
void playerMountBarrel(Actor *rider, Actor *target);


extern PlayerStruct *character_change_array;
void playerSetupViewports(void);
ViewportLayout *cameraFindViewportEntry(u8 playerIndex);


extern OSContPad D_global_asm_807ECD10[];

extern u32 gViModeIndexByTvType[];

extern f32 gGfxFarClip;

extern u32 D_global_asm_807FBB68;

extern u16 D_global_asm_807FD570;
void playerAllocSlots(s32 spawnIndex);
void playerRestoreHeldActor(void);
void cameraSetViewportYRange(s16 top, s16 bottom);


void kongChainInit(s32 mode, KongChain *chains, u32 kind) {
    f32 pad;
    ChainOffsets8 tbl8 = D_global_asm_80750AD8;
    ChainOffsets11 tbl11 = D_global_asm_80750AF8;
    ChainOffsets4 tbl4 = D_global_asm_80750B24;
    s32 count = 1; s32 n = 4; // FAKE: dead defaults (every case overwrites count/n, default returns) steer the pre-switch li v1,4 and frame order (Q0784)
    KongChain *chain = chains; // FAKE: redundant cursor alias of chains steers regalloc/frame (chains is never read again; dropping the alias: .text 8928 -> 8944)
    f32 sign = 1.0f;
    f32 *offsets;
    s32 i;
    s32 j;
    KongChainNode *node;

    switch (kind) {
    case ACTOR_PLAYER_DIDDY:
        count = 1;
        n = 11;
        offsets = tbl11.offsetX;
        break;
    case ACTOR_PLAYER_TINY:
        count = 2;
        n = 8;
        offsets = tbl8.offsetX;
        break;
    case ACTOR_PLAYER_DONKEY:
        count = 1;
        n = 4;
        offsets = tbl4.offsetX;
        break;
    default:
        return;
    }
    for (i = 0; i < count; i++) {
        node = chain->nodes;
        chain->holdTimer = 2;
        chain->kind = kind;
        chain->sway = 0.0f;
        chain->prevVelY = 0.0f;
        chain->prevY = 0.0f;
        chain->prevAngle = 0.0f;
        chain->weight = -128.0f;
        for (j = 0; j < n; j++, node++) {
            node->springX.angle = 0.0;
            node->springX.offset = offsets[j] * sign;
            node->springX.velocity = 0.0;
            node->springY.angle = node->springY.offset = node->springY.velocity = 0.0f;
        }
        chain++;
        sign = -sign;
    }
}
#define KONG_ACTOR ((KongActor *)gCurrentPlayer)

extern s32 current_map;

extern f32 gKongAccelY[];

extern f32 gKongTerminalSpeedY[];
void playerSetupCharacterForSlot(s32 spawnIndex, u8 playerIndex);


extern s16 gKongCrouchTurnRate[];
void func_80028840(void);
void playerSpawnMapHelpers(void);
void actorSetInteractionTimer(Actor *actor);
u8 playerLookupKongByActorType(s16 actorType);
s32 playerGetResolvedKongId(s32 playerIndex);
void playerSetKongByActorType(s16 actorType);
void playerCycleKongDebug(void);
void playerApplyCharacterModel(const KongCharacterEntry *row);


extern s16 gSavedSlotSpawnFlags;

extern u8 D_global_asm_80770DC9;
void playerWarpToSpawnPoint(s32 spawnIndex);
void playerRespawnResetPhysics(s32 spawnIndex);
void playerRevertAnimalTransformation(Actor *actor, PlayerState *ps);
void playerRestoreKongState(Actor *actor, PlayerState *ps);
void func_800268DC(Actor *, PlayerState *, PlayerInventory *);
void playerSyncInventoryOnSpawn(s32 spawnIndex);


extern SpawnPoint *gMapSpawnPoints;

extern u8 gMapSpawnPointCount;

extern SpawnPoint gMapDefaultSpawnPoint;

extern SpawnPoint gMapHeaderSpawnPos;
void playerLoadSpawnerAsset(s32 mapId);
void playerCheckSpawnerFlagFixup(s32 mapId);


extern f32 gSavedSlotSpawnX;

extern f32 gSavedSlotSpawnY;

extern f32 gSavedSlotSpawnZ;

extern s16 gSavedSlotSpawnYaw;

extern SpawnPoint gSavedSlotSpawnPoint;
SpawnPoint *mapGetSpawnPoint(s32 spawnIndex);
void func_multiplayer_800268C0(u8 flags);
s8 playerResolveHitDamage(s8 delta, Actor *actor);
void func_80026E20(u8, s8);
s32 playerAddHealthDelta(u8 playerIndex, s8 delta);


extern s32 D_global_asm_807FD56C;
void playerResetSpawnGlobals(void);
void playerRefillConsumables(s32 playerIndex);
void playerDebugMaxKongAbilities(s32 playerIndex, s32 unused1, s32 unused2);
void playerCopyCameraToEye(u8 playerIndex);
s32 playerKongHasWorldGoldenBanana(void);
extern const KongCharacterEntry gKongCharacterTable[10];

#endif
