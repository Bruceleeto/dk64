// zoneEntrySpawnEffect: C from the decomp_dk64 repo (its src/global/1295B0_spawn_nodes.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
// N64 NON_MATCHING link (tools/nm_link.py): .data at D_global_asm_80755794
#ifndef NMOFF_zoneEntrySpawnEffect
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/1332B0_volume_trigger.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/79890_collision_hit.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/80150_barrels.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/8CA50_anim_list.h"
#include "proto/global/8F4B0.h"
#include "proto/global/CEAE0_player_update.h"

enum ZoneBannerKind {
    ZONE_BANNER_SPRITE_LEFT = 0,
    ZONE_BANNER_SPRITE_RIGHT = 1,
    ZONE_BANNER_ROUND = 10,
    ZONE_BANNER_COUNT_TO_TEN = 11,
    ZONE_BANNER_COUNT_TO_EIGHT = 12,
    ZONE_BANNER_KROOL = 13,
    ZONE_BANNER_SCRIPTED_ACTOR = 20,
    ZONE_BANNER_NAME_DONKEY = 30,
    ZONE_BANNER_NAME_DIDDY = 31,
    ZONE_BANNER_NAME_LANKY = 32,
    ZONE_BANNER_NAME_TINY = 33,
    ZONE_BANNER_NAME_CHUNKY = 34,
    ZONE_BANNER_NAME_KROOL = 35
};


enum SpawnEntryKind {
    SPAWN_KIND_UNSQUASHABLE = 4,
    SPAWN_KIND_IN_WATER = 5,
    SPAWN_KIND_CONTROLLER = 6,
    SPAWN_KIND_NO_FLOOR = 8,
    SPAWN_KIND_HOLD_EXEMPT = 10
};


enum ZoneEntryEffect {
    ZONE_FX_SPARKS = 0,
    ZONE_FX_RING_SHAKE = 1,
    ZONE_FX_LIGHTNING = 2,
    ZONE_FX_CHILD_EFFECT = 3,
    ZONE_FX_SMOKE = 4,
    ZONE_FX_BANNER = 5,
    ZONE_FX_CONFETTI = 6,
    ZONE_FX_NONE = 7,
    ZONE_FX_ORANGE_BURST = 8,
    ZONE_FX_PUFFS = 9,
    ZONE_FX_SCREEN_FLASH = 10,
    ZONE_FX_SPARKLES = 11,
    ZONE_FX_SPLASH = 12,
    ZONE_FX_DEBRIS = 13,
    ZONE_FX_BUBBLES = 14,
    ZONE_FX_SCRIPTED_ACTOR = 15
};


extern Actor *gCurrentActorPointer;

extern Actor *gLastSpawnedActor;

extern Actor *gPlayerPointer;

extern PlayerStruct *character_change_array;


extern ZoneTable D_807FDC80;

extern SpawnNodeList D_807FDC88;

extern EffectGridAsset D_global_asm_8071FFA0, D_global_asm_8071FF40;
extern ZoneTable *D_global_asm_80755690;
extern SpawnNodeList *gSpawnNodeList;
extern u8 gSpawnEntryKind[116];
extern s16 sSpawnControllerStateIds[68];
void actorSetUniformScale(Actor *actor, f32 scale);
void spawnNodesSendVolumeTrigger(u8 subtype, s16 value0, s16 value1, s16 value2, s16 value3);
s32 volumeTriggerApplyActorState(void);
void zoneEntrySetDisabled(u8 zoneId, u8 entryIndex, u8 disabled);
void zoneEntryGetPosition(u8 zoneId, u8 entryIndex, f32 *outX, f32 *outY, f32 *outZ);
void actorKnockbackFromAttacker(s16 speed);
void spawnNodesInitForMap(void *mapData);
void actorAllocBoneRotations(s16 first, s16 count);
void actorAllocBoneOffsets(s16 first, s16 count);
void actorAllocBoneScales(s16 first, s16 count);


extern u8 is_cutscene_active;
void actorTrackBoneTowardTarget(u8 mode);
s32 lineSegmentIntersect2D(s16 x1, s16 z1, s16 x2, s16 z2, s16 x3, s16 z3, s16 x4, s16 z4, f32 *outX, f32 *outZ);
u8 rectContainsPoint2D(s16 px, s16 pz, s16 minX, s16 minZ, s16 maxX, s16 maxZ);
u8 polygonContainsPoint2D(s16 x, s16 z, Zone *zone);
u8 segmentIntersectsCircle2D(s16 x1, s16 z1, s16 x2, s16 z2, s16 cx, s16 cz, s16 radius);
s32 zoneFindBestReachablePoint(u8 mode, Actor *actor, Zone *zone, s16 *outX, s16 *outY, s16 *outZ);
s32 zoneCanReachPoint(Actor *actor, s16 targetX, s16 targetY, s16 targetZ, Zone *zone);
s32 zoneCheckActorInside(Actor *actor, f32 prevX, f32 prevZ, Zone *zone, s16 *unused);
void actorSetPositionFromPoint(Actor *actor, SpawnNode *pt);


// Spawn-node actors of entry type 6 have a third component; its pointer sits at 0x17C.
typedef struct SpawnControllerActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ void *unk178;
    /* 0x17C */ s16 *controllerState; // the controller state id (sSpawnControllerStateIds entry or controllerLookupModelAssetId)
} SpawnControllerActor;


extern f32 D_global_asm_807502E8;

extern s16 gDefaultActorTerminalSpeedY;

extern s32 D_global_asm_807FBB68;

extern u8 cc_number_of_players;

extern s32 current_map;
void spawnNodeInitActorFromEntry(Actor *act, SpawnNode *node);
u8 spawnNodeHasActor(u8 id);
u8 spawnNodeIsInCooldown(u8 id);
u8 spawnNodeHasState(u8 id, u8 state);
void spawnNodesSetActorStateByFlag(u16 mask, u8 state);
void spawnNodesSetRespawnHold(u8 command);
void spawnNodeActivateAndSetState(s16 id, u8 state, u16 flags);
Actor *getSpawnerTiedActor(s16 id, u16 flags);
u8 spawnNodeIdForActor(Actor *actor);
Actor *spawnNodeSpawnById(s16 id, s16 x, s16 y, s16 z, s16 yaw, s16 speed, s16 speedY);
void spawnNodeSpawnAtTablePoint(s16 id, u8 slot);
void spawnNodeSpawnFacingPoint(s16 id, s16 x, s16 y, s16 z, s16 targetX, s16 targetY, s16 targetZ, s16 duration, s16 speedY);
void spawnNodesProcessVolumeTriggers(void);


extern PlayerState *extra_player_info_pointer;
void spawnNodeSelectEntry(SpawnNode *node);



extern s16 D_global_asm_8076A0AA;
void spawnNodesUpdate(void);
u8 spawnNodeInRangeAndVisible(SpawnNode *node, s32 rangeSq);
u8 spawnNodeActorInRangeAndVisible(SpawnNode *node, s32 rangeSq);
u8 spawnNodeActorOutOfRangeOrHidden(SpawnNode *node, s32 rangeSq);
u8 spawnNodeActorOutOfRangeScaled(SpawnNode *node, s32 rangeSq);
void spawnNodeAssignZone(SpawnNode *node);




// Map-file records copied verbatim: a node's first 0x16 bytes and one 2-byte path step.
typedef struct SpawnNodeRecord {
    s16 v[11];
} SpawnNodeRecord;


typedef struct SpawnPathStep {
    u8 v[2];
} SpawnPathStep;
void spawnNodeListInitFromMap(s16 *data, ZoneTable *zones, SpawnNodeList *nodes);
u8 currentActorAnimTryIdleVariant(u8 anim, u32 *lastFrame);
void currentActorAnimFinish(u8 anim);
void currentActorAnimSetFrame(u8 frame, u8 subframe);


extern EffectGridAsset D_global_asm_8071FB34, D_global_asm_8071FB54, D_global_asm_8071FC0C, D_global_asm_8071FC40, D_global_asm_8071FC58;

extern void *D_global_asm_8074E880[];




void zoneEntrySpawnEffect(s16 effect, s16 entryIndex, s16 param, s16 count) {
    Zone *group;
    s16 x;
    s16 y;
    s16 z;
    s16 i;

    group = D_global_asm_80755690->zones;
    x = group->entries[entryIndex].x;
    y = group->entries[entryIndex].y;
    z = group->entries[entryIndex].z;
    switch (effect) {
        case ZONE_FX_SPARKS: {
            f32 offX;
            f32 offY;
            f32 offZ;

            for (i = 0; i < count; i++) {
                offX = (f32)((rand() >> 0xF) % 0x8000 % 40 - 20.0);
                offY = (f32)((rand() >> 0xF) % 0x8000 % 20);
                offZ = (f32)((rand() >> 0xF) % 0x8000 % 40 - 20.0);
                changeActorColor(0xE6, 0xE6, 0xE6, 0xC8);
                effectSetCallback(effectSinkBySpeedUpdate);
                effectSetSpeed(-(i * 20));
                effectSetDepth(1);
                effectSetFrameDelay(param);
                drawSpriteAtPosition(&D_global_asm_8071FFA0, 1.5f, (f32)x + offX, (f32)y + offY, (f32)z + offZ);
            }
            return;
        }
        case ZONE_FX_NONE:
            break;
        case ZONE_FX_RING_SHAKE:
            effectSpawnMultiTierRing(0.36f, 1, (f32)x, (f32)(y + 5), (f32)z);
            camStartShake(D_global_asm_807F5D10, 0x14, 0xF);
            return;
        case ZONE_FX_LIGHTNING:
            weatherTriggerLightningFlash();
            return;
        case ZONE_FX_CHILD_EFFECT:
            actorSpawnEffectChild((f32)x, (f32)y, (f32)z, param * 0.01, count * 0.01, NULL, 0);
            return;
        case ZONE_FX_SMOKE:
            tagBarrelSpawnSmokeAndPuffs((f32)x, (f32)y, (f32)z, param * 0.01, 0, 0);
            return;
        case ZONE_FX_BANNER:
            if (param != ZONE_BANNER_SCRIPTED_ACTOR) {
                spawnActor(0x104, 0);
                gLastSpawnedActor->splineT = count;
            }
            switch (param) {
                case ZONE_BANNER_SPRITE_LEFT:
                    gLastSpawnedActor->x = 450.0f;
                    gLastSpawnedActor->y = 500.0f;
                    gLastSpawnedActor->bannerId = 0x14;
                    break;
                case ZONE_BANNER_SPRITE_RIGHT:
                    gLastSpawnedActor->x = 820.0f;
                    gLastSpawnedActor->y = 500.0f;
                    gLastSpawnedActor->bannerId = 0x15;
                    break;
                case ZONE_BANNER_ROUND:
                    playSound(0x3F3, 0x7FFF, 63.0f, 1.0f, 0, 0);
                    gLastSpawnedActor->bannerId = BANNER_ROUND;
                    gLastSpawnedActor->x = 500.0f;
                    gLastSpawnedActor->y = 80.0f;
                    break;
                case ZONE_BANNER_COUNT_TO_TEN:
                    playSound(0x3F4, 0x7FFF, 63.0f, 1.0f, 0, 0);
                    gLastSpawnedActor->bannerId = 0x89;
                    gLastSpawnedActor->x = 600.0f;
                    gLastSpawnedActor->y = 80.0f;
                    break;
                case ZONE_BANNER_COUNT_TO_EIGHT:
                    playSound(0x3F4, 0x7FFF, 63.0f, 1.0f, 0, 0);
                    gLastSpawnedActor->bannerId = 0x47;
                    gLastSpawnedActor->x = 600.0f;
                    gLastSpawnedActor->y = 80.0f;
                    break;
                case ZONE_BANNER_KROOL:
                    gLastSpawnedActor->bannerId = BANNER_KING;
                    gLastSpawnedActor->x = 600.0f;
                    gLastSpawnedActor->y = 80.0f;
                    break;
                case ZONE_BANNER_SCRIPTED_ACTOR:
                    spawnActor(0x92, 0x73);
                    playActorAnimation(gLastSpawnedActor, 0x42A);
                    return;
                case ZONE_BANNER_NAME_DONKEY:
                case ZONE_BANNER_NAME_DIDDY:
                case ZONE_BANNER_NAME_LANKY:
                case ZONE_BANNER_NAME_TINY:
                case ZONE_BANNER_NAME_CHUNKY:
                case ZONE_BANNER_NAME_KROOL:
                    gLastSpawnedActor->bannerId = param;
                    gLastSpawnedActor->x = 500.0f;
                    gLastSpawnedActor->y = 80.0f;
                    break;
            }
            break;
        case ZONE_FX_SCRIPTED_ACTOR:
            spawnActor(0x92, 0x73);
            playActorAnimation(gLastSpawnedActor, 0x42A);
            return;
        case ZONE_FX_CONFETTI:
            for (i = 0; i < count; i++) {
                void *configs[2] = { &D_global_asm_8071FFA0, &D_global_asm_8071FF40 };
                u8 durations[2] = { 1, 0x12 };
                u8 pick;
                s16 targetX;
                s16 targetZ;
                s16 angle;

                pick = (rand() >> 0xF) % 2;
                targetX = group->entries[param].x;
                targetZ = group->entries[param].z;
                angle = mathAngleBetweenPoints2D((f32)targetX, (f32)targetZ, (f32)x, (f32)z);
                effectSetDepth(1);
                effectSetDuration(durations[pick]);
                effectSetCallback(effectConfettiPhysicsUpdate);
                effectSetSpeed((angle << 16) + 3);
                drawSpriteAtPosition(configs[pick], (f32)((rand() >> 0xF) % 1000 * 0.0005 + 0.2), (f32)x, (f32)(y + 10), (f32)z);
            }
            return;
        case ZONE_FX_SPLASH:
            effectSetMaxDistance(0x7D0);
            effectSetFrameDelay(1);
            drawSpriteAtPosition(&D_global_asm_8071FC0C, param * 0.01, (f32)x, (f32)y, (f32)z);
            return;
        case ZONE_FX_ORANGE_BURST: {
            f32 scale;
            f32 offX;
            f32 offZ;

            scale = param * 0.01;
            for (i = 0; i < count; i++) {
                offX = ((rand() >> 0xF) % 0x8000 % 40 - 20.0) * scale;
                offZ = ((rand() >> 0xF) % 0x8000 % 40 - 20.0) * scale;
                effectSetMaxDistance(0x7D0);
                effectSetDepth(1);
                drawSpriteAtPosition(&D_global_asm_8071FB54, scale * 1.3, (f32)x + offX, (f32)y, (f32)z + offZ);
                changeActorColor(0xD2, 0xD2, 0xD2, 0xC8);
                effectSpawnBoneDefault(NULL, 0, scale * 1.2, (f32)x + offX, (f32)y, (f32)z + offZ, -0xB4);
            }
            return;
        }
        case ZONE_FX_PUFFS:
            for (i = 0; i < param; i++) {
                effectSetFrameDelay(2);
                effectSetCallback(effectPuffRiseUpdate);
                effectSetDepth(1);
                effectSetSpeed(1);
                effectSetStartDelay(i * 3);
                drawSpriteAtPosition(D_global_asm_8074E880[(rand() >> 0xF) % 1000 % 3], count * 0.01, (f32)x, (f32)y, (f32)z);
            }
            return;
        case ZONE_FX_SCREEN_FLASH: {
            s32 rnd;
            f32 posX;
            f32 posY;

            for (i = 0; i < param; i++) {
                rnd = rand() >> 0xF;
                posX = (f32)(rnd % 300);
                posY = (f32)((rand() >> 0xF) % 200);
                effectSetScreenSpace();
                drawSpriteAtPosition(&D_global_asm_8071FB34, count * 0.01, posX, posY, -10.0f);
            }
            return;
        }
        case ZONE_FX_SPARKLES: {
            s8 jitterX;
            s8 jitterY;
            s8 jitterZ;

            for (i = 0; i < param; i++) {
                jitterX = (randomLcgNext() / 10000 % 200) / 10.0 - 10.0;
                jitterY = (randomLcgNext() / 10000 % 200) / 10.0 - 7.0;
                jitterZ = (randomLcgNext() / 10000 % 200) / 10.0 - 10.0;
                effectSetDepth(1);
                effectSetDuration(2);
                effectSetSpeed(0x64);
                effectSetCallback(effectSinkBySpeedUpdate);
                effectSetStartDelay(i / 7);
                drawSpriteAtPosition(&D_global_asm_8071FC58, count * 0.01, (f32)(x + jitterX), (f32)(y + jitterY), (f32)(z + jitterZ));
            }
            return;
        }
        case ZONE_FX_DEBRIS:
            effectSpawnDebrisParticles(NULL, param * 0.01, (f32)x, (f32)y, (f32)z);
            return;
        case ZONE_FX_BUBBLES: {
            f32 offX;
            f32 offY;
            f32 offZ;

            for (i = 0; i < param; i++) {
                offX = (f32)(randomLcgNext() / 10000 % 200) / 10.0 - 5.0;
                offY = (f32)(randomLcgNext() / 10000 % 200) / 10.0 - 5.0;
                offZ = (f32)(randomLcgNext() / 10000 % 200) / 10.0 - 5.0;
                effectSetDepth(1);
                effectSetSpeed(BUBBLE_LARGE);
                effectSetDuration(-1);
                effectSetCallback(effectWobbleRiseUpdate);
                effectSetFlags(4);
                drawSpriteAtPosition(&D_global_asm_8071FC40, 0.0f, (f32)x + offX, (f32)y + offY, (f32)z + offZ);
            }
            break;
        }
    }
}
void spawnNodeSignalActor(u8 id);
extern const SpawnEntry gSpawnEntryTable[113];

#endif
