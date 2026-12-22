// actorBoneChainSwingUpdate: C from the decomp_dk64 repo (its src/global/9CE20_projectile_behaviours.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorBoneChainSwingUpdate
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/133A90_prox_path.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/9CE20_projectile_behaviours.h"
#include "proto/global/CEAE0_player_update.h"
extern s16 D_global_asm_807502D0;
extern s16 D_807502D4;
extern s16 D_807502D8;
extern s16 D_807502DC;
extern s16 gDefaultActorTerminalSpeedY;
extern f32 D_global_asm_807502E4;
extern f32 D_global_asm_807502E8;
extern f32 gAirPatrolAccelY;
extern f32 D_807502F0;
extern f32 D_global_asm_807502F4;
extern f32 D_global_asm_807502F8;
extern f32 D_807502FC;
extern f32 gVehicleGravity;
extern s16 D_80750304;
extern s16 D_80750308;
extern s16 D_8075030C;
extern s16 D_80750310;
extern s16 D_80750314;
extern s16 D_80750318;
extern s16 D_8075031C;
extern s16 D_80750320;
extern s16 D_80750324;
extern s16 D_80750328;
extern s16 D_8075032C;
extern s16 D_80750330;
extern s16 D_80750334;
extern s16 gLadderJumpSpeed;
extern s16 D_global_asm_8075033C;
extern s16 gFlyPatrolShotInterval;
extern s16 D_global_asm_80750344;
extern s16 D_global_asm_80750348;
extern s16 D_global_asm_8075034C;
extern s16 gHomingShotLifetime;
extern s16 gFeatherShotLifetime;
extern s16 gShotLifetime;
extern s16 gMultiplayerShotLifetime;
extern s16 gCoconutShotLifetime;
extern s16 gHomingShotLongLifetime;
extern s16 gFeatherShotLongLifetime;
extern s16 gShotLongLifetime;
extern s16 gMultiplayerShotLongLifetime;
extern s16 gCoconutShotLongLifetime;
extern s16 gNumberedTargetLifetime;
extern s16 D_global_asm_8075037C;
extern s16 D_global_asm_80750380;
extern s16 sBounceFadeLaunchSpeedXZ;
extern f32 sBounceFadeGravity;
extern s16 sBounceMinSpeedY;
extern s16 D_global_asm_80750390;
extern f32 gSpinningActorGravity;
extern f32 gFallAndBurstGravity;


typedef struct BoneChainData {
    /* 0x00 */ f32 swingAmplitude;
    /* 0x04 */ f32 phaseStep;
    /* 0x08 */ f32 damping;
    /* 0x0C */ f32 phase;
    /* 0x10 */ f32 nodeAngle;
    /* 0x14 */ u8 playerHolding;
    /* 0x15 */ u8 leapTimer;
    /* 0x16 */ u8 sinkTimer;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ f32 spinAngle;
    /* 0x1C */ f32 baseY;
    /* 0x20 */ f32 bobPhase;
    /* 0x24 */ f32 bobSpeed;
    /* 0x28 */ u8 enabled;
} BoneChainData;


extern Actor *gCurrentActorPointer;

extern Actor *gPlayerPointer;

extern PlayerStruct *character_change_array;

extern u32 D_global_asm_80744478;



void actorBoneChainSwingUpdate(u8 nodeCount)
{
    BoneChainData *data;
    BoneRotation *node;
    s16 i;
    f32 padA;
    PlayerState *player;
    f32 padC;
    s16 *p;
    u8 dir;
    f32 maxAmplitude = 15.0f;

    data = gCurrentActorPointer->customState;
    player = character_change_array->actor->customState;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        data->swingAmplitude = 0.0f;
        data->phaseStep = 0.10471976f;
        data->damping = 0.75f;
        data->nodeAngle = 0.0;
        data->phase = 0.f; // FAKE: literal spelling; cfe keeps f32 literal text, so `0.f` is its own zero constant (Q0473): mtc1 zero,$f16 at 0x5c instead of sharing the 0.0f/0.0 register
        data->baseY = gCurrentActorPointer->y;
        data->bobPhase = 0.000f; // FAKE: literal spelling; a fourth distinct zero constant (Q0473) for mtc1 zero,$f4 at 0x78; `0.0f`/`0.0`/`0`/`0.0F` share a web with swingAmplitude or nodeAngle (257-263)
        data->bobSpeed = ((rand() >> 15) % 100) / 1000.0 + 0.1;
        data->spinAngle = 0.0f;
        gCurrentActorPointer->sub4->boneRotations = malloc(0x80);
        proxPathAdd(gCurrentActorPointer, PROX_PATH_OWNER_ACTOR, 0, 0, nodeCount, 0.0f, nodeCount * 0.333333, 0.15f, 100.0f, 20.0f, 8.0f, 0, 0.0f, 0.0f, 0);
        for (i = 1; i <= nodeCount; i++) {
            proxPathSetSegment(gCurrentActorPointer, 0, i - 1, i, i + 1, 0.333333f, 0.0f, 0.0f, 0, 0, 0, 0, 0);
        }
        gCurrentActorPointer->cullMarginX = 0x3C;
        gCurrentActorPointer->cullMarginY = 0xC8;
        data->playerHolding = 0;
        data->leapTimer = 0;
        data->enabled = isFlagSet(0x183, 0) || (D_global_asm_807FBB64 & 0x10000000) || gameIsInDKTVMode();
    }
    if (gPlayerPointer->state == PLAYER_STATE_THRUST_FLIGHT || !data->enabled ||
        (*(s32 *)gCurrentActorPointer->spawnData == 1 && !(player->stateFlags & 0x40))) {
        gCurrentActorPointer->flags &= ~0x04000004;
    } else {
        gCurrentActorPointer->flags |= 0x04000004;
    }
    for (i = 0; i < D_global_asm_807FBB70.volumeTriggerQueueCount; i++) {
        p = D_global_asm_807FBB70.volumeTriggerQueueId[i];
        switch (*p) { // FAKE: one-case switch whose case ends in continue (the loop tail, so same as break) shapes the store-path blocks; break 261, plain if 149
        case 0:
            data->sinkTimer = 0x50;
            continue;
        }
    }
    if (data->sinkTimer != 0) {
        gCurrentActorPointer->y -= 1.0;
        data->sinkTimer--;
        data->baseY -= 1.0;
    }
    node = gCurrentActorPointer->sub4->boneRotations;
    if (data->swingAmplitude > 2.0f) {
        if (data->phase < 3.926991f && data->phase + data->phaseStep >= 3.926991f) {
            if (gCurrentActorPointer->actorType == ACTOR_CHAIN_ROPE) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x257, data->swingAmplitude * 100.0 / maxAmplitude, 0x7F, 5);
            } else {
                playSoundAtActorPosition(gCurrentActorPointer, 0x1C, data->swingAmplitude * 100.0 / maxAmplitude, 0x7F, 5);
            }
        }
        if (data->phase < 0.7853982f && data->phase + data->phaseStep >= 0.7853982f) {
            if (gCurrentActorPointer->actorType == ACTOR_CHAIN_ROPE) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x258, data->swingAmplitude * 25.0 / maxAmplitude, 0x7F, 0x14);
            } else {
                playSoundAtActorPosition(gCurrentActorPointer, 0x1D, data->swingAmplitude * 25.0 / maxAmplitude, 0x7F, 0x14);
            }
        }
    }
    if (gCurrentActorPointer->actorType != ACTOR_CHAIN_ROPE && data->swingAmplitude > 10.0f) {
        if (data->phase < 2.3561945f && data->phase + data->phaseStep >= 2.3561945f) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x1E, 0xFF, 0x7F, 0x14);
        }
        if (data->phase < 5.497787f && data->phase + data->phaseStep >= 5.497787f) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x1E, 0xFF, 0x7F, 0x14);
        }
    }
    switch (gCurrentActorPointer->actorType) {
    case 0x44:
    case ACTOR_CHAIN_ROPE:
        dir = 1;
        break;
    case ACTOR_HELI_ROPE:
    case ACTOR_HELI_VINE:
        dir = 2;
        break;
    }
    data->phase += data->phaseStep * D_global_asm_80744478 * 0.5;
    data->nodeAngle = sinApprox(data->phase) * data->swingAmplitude;
    for (i = 0; i < 0xE; i++) {
        node[i].weight = -0x80;
        node[i].bone = i + dir;
        node[i].rotY = 0;
        node[i].rotX = (s16)(data->nodeAngle / 360.0 * 65535.0);
        node[i].rotZ = 0;
        data->nodeAngle *= data->damping;
    }
    if (gCurrentActorPointer->actorType == ACTOR_HELI_VINE || gCurrentActorPointer->actorType == ACTOR_HELI_ROPE) {
        node[i].weight = -0x80;
        node[i].bone = 1;
        node[i].rotY = (s16)(data->spinAngle / 360.0 * 65535.0);
        node[i].rotX = 0;
        node[i].rotZ = 0;
        i++;
        data->spinAngle += 20.0f;
        if (data->spinAngle > 360.0f) {
            data->spinAngle -= 360.0f;
        }
    }
    node[i].weight = 0;
    if (gPlayerPointer->state == PLAYER_STATE_SWING_LEAP) {
        data->leapTimer = 5;
    } else if (data->leapTimer != 0) {
        data->leapTimer--;
    }
    if ((gPlayerPointer->contactFlags & 0x40) && data->playerHolding == 0 && gCurrentActorPointer == player->pathOwner) {
        data->swingAmplitude = maxAmplitude;
        if (mathAngleDistance(gPlayerPointer->yaw, gCurrentActorPointer->yaw) < 0x400) {
            data->phase = 3.1415927f;
        } else {
            data->phase = 0.0f;
        }
    }
    if (data->phase >= 6.2831855f) {
        data->phase -= 6.2831855f;
    }
    if (data->phase < 0.0f) {
        data->phase += 6.2831855f;
    }
    if ((gPlayerPointer->contactFlags & 0x40) && gCurrentActorPointer == player->pathOwner) {
        data->playerHolding = 1;
        data->swingAmplitude += 0.2;
        if (data->swingAmplitude > maxAmplitude) {
            data->swingAmplitude = maxAmplitude;
        }
    } else {
        data->playerHolding = 0;
        data->swingAmplitude += (0.0 - data->swingAmplitude) * 0.03;
        if (data->swingAmplitude < 2.0) {
            data->swingAmplitude = 0.0f;
        }
    }
    if ((gPlayerPointer->contactFlags & 0x40) && gCurrentActorPointer == player->pathOwner) {
        if (player->pathDist < 1.5 && ((data->phase > 4.0 && (f64)data->phase < 4.712389f) ||
                                     ((f64)data->phase < 1.5707964f && data->phase > 0.9))) {
            player->leapSpeedXZ = D_global_asm_8075037C * (data->swingAmplitude / maxAmplitude);
            player->leapSpeedY = D_global_asm_80750380 * (data->swingAmplitude / maxAmplitude);
        } else {
            player->leapSpeedXZ = 200.0f;
            player->leapSpeedY = 200.0f;
        }
        player->leapYaw = gCurrentActorPointer->yaw & 0xFFF;
        if ((f64)data->phase < 1.5707964f || data->phase > 4.71238911151886) {
            player->leapYaw = (player->leapYaw + 0x800) & 0xFFF;
        }
    }
    switch (gCurrentActorPointer->actorType) {
    case ACTOR_HELI_ROPE:
    case ACTOR_HELI_VINE:
        gCurrentActorPointer->y = sinApprox(data->bobPhase) * 5.0 + data->baseY;
        data->bobPhase += data->bobSpeed;
        break;
    }
    renderActor(gCurrentActorPointer, 0);
}
void projectileBehaviourEntryA(void);
void projectileBehaviourEntryB(void);
void projectileBehaviourEntryC(void);
void projectileBehaviourEntryD(void);

#endif
