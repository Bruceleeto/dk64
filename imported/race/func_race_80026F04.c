// func_race_80026F04: C from the decomp_dk64 repo (its src/race/1770_path_follow.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_race_80026F04
#include "common.h"
#include "race.h"
#include "compiler/ido/memory.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/race/1770_path_follow.h"
#include "proto/race/7BD0_manager.h"
s32 func_race_80025770(s32 pathLength, s32 curWaypoint);
s32 func_race_8002578C(s32 pathLength, s32 curWaypoint);


/* Effect node actor spawned by spawnNodeSpawnById: participant, path cursor and the race pair it registers. */
typedef struct RaceNodeActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ RaceParticipant *participant;
    /* 0x17C */ RacePathState *path;
    /* 0x180 */ u8 pad180[4];
    /* 0x184 */ RacePair *pair;
} RaceNodeActor;


extern Actor *gCurrentActorPointer;
void func_race_800257A4(RacePathState *pathState, f32 *outPos, f32 *inPos, s32 nextWaypoint, s32 nextNextWaypoint);


extern s32 D_global_asm_807F5FD0;
void func_race_8002597C(void);


extern u16 gMinigameCoinCount;

extern Actor *gLastSpawnedActor;
void raceInitOpponentEntities(Actor *parent);
void raceInitSplineAndOpponent(void);
void func_race_80026004(RacePathState *pathState, u8 timer, f32 amount);
void func_race_80026050(RacePathState *pathState, RaceParticipant *participant, s32 pathLength);


extern EffectGridAsset D_global_asm_8072006C;
extern EffectNode *D_race_8002FBB0[4];
extern u8 D_race_8002FBC0;
void func_race_80026098(f32 *tgt, f32 *pos);
void func_race_800261E0(RacePathState *pathState);
void func_race_80026354(RacePathState *pathState, RaceParticipant *participant, u8 spawnSparks);
void func_race_80026B20(RaceParticipant *participant);
void func_race_80026CA8(void);


extern s16 D_global_asm_80770628[];

extern f32 D_global_asm_80770B68[];

extern f32 D_global_asm_80770BC0[];
void func_race_80026D2C(f32 moveSpeed);
Gfx *func_race_80026EE4(Gfx *glist, Actor *actor);


extern Actor *gPlayerPointer;


void func_race_80026F04(void) {
    s32 len;
    RacePathState *pathState;
    RaceParticipant *participant;
    s16 shakeAngle;
    f32 nodeYOffset;
    f32 bonus;
    Actor *manager;
    RaceParticipant *managerData;
    s32 i;
    f32 nodeX;
    f32 nodeY;
    f32 nodeZ;

    participant = gCurrentActorPointer->customState;
    pathState = ((RaceRacerActor *)gCurrentActorPointer)->path;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        len = D_global_asm_807F5FD4[pathState->lane + 1] - D_global_asm_807F5FD4[pathState->lane];
        participant->projectileAmmo = 3;
        gCurrentActorPointer->collisionMode = 0x3C;
        pathState->waypoint = func_race_8002578C(len, 0);
        func_race_80026354(pathState, participant, 1);
        if (gameIsInDKTVMode() != 0 || isFlagSet(0x12, 2) != 0) {
            setAction(0x4B, gCurrentActorPointer, participant->playerIdx);
        } else {
            playerWaypointPathStartPacked(gPlayerPointer, gCurrentActorPointer, 0, 0x4B);
        }
        actorClearNodeFlag(gCurrentActorPointer, 2);
        func_race_80026CA8();
    }
    if (D_global_asm_807FBB70.bossFightPhase == 5 && pathState->stunTimer == 0) {
        if (participant->raceStatus == RACE_STATUS_RACING) {
            behaviourAddSlotQueueValueB(3);
        }
        pathState->stunTimer = 0x1E;
    }
    if (participant->statusStep == 0) {
        if (participant->raceStatus == RACE_STATUS_COUNTDOWN) {
            slotQueueUpdate(SLOT_MINIGAME_COINS, 1, 0);
            participant->statusStep++;
        } else if (participant->raceStatus == RACE_STATUS_POST_RACE) {
            slotQueueCancel(SLOT_MINIGAME_COINS, 0);
            participant->statusStep++;
        }
    }
    if (participant->raceStatus == RACE_STATUS_COUNTDOWN) {
        manager = participant->actor;
        managerData = manager->customState;
        if (managerData->phaseTimer == 8 || managerData->phaseTimer == 0x13) {
            playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x187, 0xFF, 0x7F, 0, 0, 0.3f, 0);
        }
        func_race_80026D2C(participant->boostCharge * 1.5);
    } else if (participant->raceStatus < 5) {
        shakeAngle = 0;
        if (participant->boostCharge != 0) {
            bonus = func_race_8002D2C0(participant);
            if (bonus != 0) {
                bonus = 1.5f * bonus + 1.5f;
                func_race_80026004(pathState, 0x1E, bonus);
            }
            participant->boostCharge = 0;
        }
        if (pathState->stunTimer != 0) {
            if (pathState->stunTimer > 10.0f) {
                shakeAngle = (pathState->stunTimer - 10.0f) * 204.8f;
                pathState->shakeRoll = mathSinF(shakeAngle) * 300.0f;
                pathState->shakePitch = mathSinF(shakeAngle * 2) * 300.0f;
            } else {
                pathState->shakeRoll = 0.0f;
                pathState->shakePitch = 0.0f;
            }
        }
        func_race_80026354(pathState, participant, 1);
        gCurrentActorPointer->y += 20.0f * mathSinF(shakeAngle * 0.5f);
        func_race_80026D2C(gCurrentActorPointer->speedXZ);
    } else if (participant->raceStatus == RACE_STATUS_POST_RACE) {
        gCurrentActorPointer->flags &= ~4;
        gCurrentActorPointer->speedXZ = 0.0f;
        for (i = 0; i < 2; i++) {
            if (gCurrentActorPointer->soundSlots[i] != -1) {
                sfxStopSlotSound(gCurrentActorPointer, i);
            }
        }
    }
    if (participant->fireRequested != 0) {
        func_race_80026B20(participant);
    }
    if (participant->raceStatus < 5) {
        if (participant->raceStatus == RACE_STATUS_RACING) {
            nodeYOffset = 10.0;
        } else {
            nodeYOffset = -200.0f;
        }
        nodeX = gCurrentActorPointer->x;
        nodeZ = gCurrentActorPointer->z;
        nodeY = gCurrentActorPointer->y + nodeYOffset;
        gridSetNodeBounds(participant->playerIdx, nodeX, nodeY, nodeZ, 12.0f);
        nodeX += gCurrentActorPointer->prevX;
        nodeX *= 0.5;
        nodeZ += gCurrentActorPointer->prevZ;
        nodeZ *= 0.5;
        gridAppendPositionNode(participant->playerIdx, nodeX, nodeY, nodeZ, 12.0f);
    }
    if (gCurrentActorPointer->flags & 4) {
        actorSpawnNodeEffectFacingCamera(1, 0xC8);
        actorSpawnNodeEffectFacingCamera(2, 0xC8);
    }
    renderActor(gCurrentActorPointer, 0);
    if (participant->raceStatus > 0 && participant->raceStatus < 5) {
        addActorToTextOverlayRenderArray(func_race_80026EE4, gCurrentActorPointer, 3);
    }
}


extern EffectGridAsset D_global_asm_80720340;

extern EffectGridAsset D_global_asm_8071FFA0;
void raceProjectileBehaviorUpdate(void);

#endif
