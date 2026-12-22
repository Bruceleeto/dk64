// gridCollectActorsInRange: C from the decomp_dk64 repo (its src/global/F9450_grid_nodes.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_gridCollectActorsInRange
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
void gridBuildNodeLists(void);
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



void gridCollectActorsInRange(u8 playerIndex) {
    Actor *player;
    s32 i;
    PlayerState *playerState;
    Actor *actor;
    DropBounceState *pickupState;
    GridBoundsNode *node;
    s32 found;
    s32 isGlobal;
    PlayerState *ps;
    s32 typeIndex;
    s16 modelSlot;
    s16 tableIndex;

    player = character_change_array[playerIndex].actor;
    playerState = player->customState;
    if (D_global_asm_807FC950[playerIndex].health > 0) {
        for (typeIndex = 0; typeIndex < sizeof(D_global_asm_80753EF0) / sizeof(D_global_asm_80753EF0[0]); typeIndex++) {
            if (D_global_asm_80753EF0[typeIndex].actorType != 0) {
                for (i = 0; i < D_global_asm_807FBB34; i++) {
                    actor = D_global_asm_807FB930[i].actor;
                    if ((global_properties_bitfield & 0x10000) && (D_global_asm_80753EF0[typeIndex].actorType == actor->actorType) && ((D_global_asm_80753EF0[typeIndex].requiredActorType == 0) || (D_global_asm_80753EF0[typeIndex].requiredActorType == player->actorType))) {
                        node = D_global_asm_807FD780[playerIndex];
                        found = D_global_asm_80753EF0[typeIndex].radius + D_global_asm_807FD740[playerIndex].radius - 1.0f > camDistance3D(actor->x, D_global_asm_80753EF0[typeIndex].yOffset + actor->y, actor->z, D_global_asm_807FD740[playerIndex].x, D_global_asm_807FD740[playerIndex].y, D_global_asm_807FD740[playerIndex].z);
                        while ((found == 0) && (node != NULL)) {
                            found = D_global_asm_80753EF0[typeIndex].radius + node->bounds.radius - 1.0f > camDistance3D(actor->x, D_global_asm_80753EF0[typeIndex].yOffset + actor->y, actor->z, node->bounds.x, node->bounds.y, node->bounds.z);
                            node = node->next;
                        }
                        if ((actor->state == 0x64) || (found != 0)) {
                            if ((D_global_asm_807FBB64 & 0x10000) && (actorTypeIsRespawnPickup(actor->actorType) != 0)) {
                                delayedSpawnQueueAddActor(actor->actorType, 0x258, actor->x, actor->y, actor->z);
                            }
                            pickupState = actor->customState;
                            if (pickupState->collectable != 0) {
                                if (cc_number_of_players >= 2) {
                                    switch (actor->actorType) {
                                    case ACTOR_BATTLE_CROWN:
                                        playerStateHandleSoundEffects(COLLECTABLE_BATTLE_CROWN, playerIndex);
                                        gridCollectItem(playerIndex, COLLECTABLE_BATTLE_CROWN, 0);
                                        break;
                                    case ACTOR_ABILITY_ENERGY_DROP:
                                        playerStateHandleSoundEffects(COLLECTABLE_ABILITY_ENERGY, playerIndex);
                                        playerState->pendingPickupEffect = MP_PICKUP_LARGE;
                                        break;
                                    case ACTOR_HEALTH_DROP:
                                        playerStateHandleSoundEffects(COLLECTABLE_HEALTH, playerIndex);
                                        gridCollectItem(playerIndex, COLLECTABLE_HEALTH, 0);
                                        break;
                                    case ACTOR_OPPONENT_KNOCKBACK_DROP:
                                        playerStateHandleSoundEffects(COLLECTABLE_STATUS_ATTACK, playerIndex);
                                        playerState->pendingPickupEffect = MP_PICKUP_KNOCKBACK_OTHERS;
                                        break;
                                    case ACTOR_SPEED_BOOST_DROP:
                                        playerStateHandleSoundEffects(0x1CF, playerIndex);
                                        playerState->pendingPickupEffect = MP_PICKUP_SPRINT;
                                        break;
                                    case ACTOR_AMMO_CRATE_DROP:
                                        playerStateHandleSoundEffects(COLLECTABLE_AMMO_CRATE, playerIndex);
                                        if (mpIsMatchType(0) != 0) {
                                            ps = player->customState;
                                            if (ps->gunDrawn == 0) {
                                                playerKongDrawGun(player);
                                                playerResumeLocomotion(player);
                                            }
                                        }
                                        break;
                                    case ACTOR_THROW_AMMO_DROP:
                                        playerStateHandleSoundEffects(COLLECTABLE_THROW_AMMO, playerIndex);
                                        playerState->pendingPickupEffect = MP_PICKUP_LIGHT_PULSE;
                                        break;
                                    case ACTOR_RANDOM_EFFECT_DROP:
                                        playerStateHandleSoundEffects(COLLECTABLE_RANDOM_EFFECT, playerIndex);
                                        playerState->pendingPickupEffect = MP_PICKUP_RANDOM;
                                        break;
                                    }
                                } else {
                                    switch (actor->actorType) {
                                    case ACTOR_HEALTH_DROP:
                                    case ACTOR_DK_KEY:
                                    case ACTOR_CROWN:
                                        isGlobal = 1;
                                        break;
                                    default:
                                        isGlobal = 0;
                                        break;
                                    }
                                    modelSlot = modelSlotAppend(D_global_asm_80753EF0[typeIndex].modelType, actor->x, pickupModelYOffset(actor->actorType) + actor->y, actor->z, 0.0f, 0);
                                    tableIndex = csModelSlotGetTableIndex(modelSlot);
                                    flagTempRegister(D_global_asm_8076A0AA, tableIndex, pickupState->flagId, flagLookupValueById(pickupState->flagId));
                                    tableIndex = csModelSlotGetTableIndex(modelSlot);
                                    modelFlagsApplyState(D_global_asm_8076A0AA, tableIndex, &D_global_asm_807F6000[hashTableLookup(modelSlot)].flags);
                                    gridAddModelNode(modelSlot, D_global_asm_80753EF0[typeIndex].modelType, 0, 1, 0, isGlobal);
                                    actor->parentActor = NULL;
                                }
                                deleteActor(actor);
                            }
                        }
                    }
                }
            }
        }
    }
}


extern Actor *gPlayerPointer;

extern u8 D_global_asm_80745838;
void playerStateHandleSoundEffects(s16 modelType, u8 playerIndex);

#endif
