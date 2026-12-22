// func_boss_80033AF0: C from the decomp_dk64 repo (its src/boss/F0D0_common.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_boss_80033AF0
#include "common.h"
#include "actor.h"
#include "boss.h"
#define PROTO_SKIP_csModelStateSetFirstByte // ORIG: hides the shared (s16, s16) prototype; the target passes the u8 stateByte unextended (lbu a1,39(sp) at 0x81c), see the declaration below
#include "proto/boss/3840_script.h"
#include "proto/boss/F0D0_common.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/1332B0_volume_trigger.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/166A0_random.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"

enum WaypointBossStep {
    WAYPOINT_BOSS_STEP_ENTRY = 0
};


enum WaypointBossRestartStep {
    WAYPOINT_BOSS_RESTART_WAIT = 1
};


enum WaypointBossPauseStep {
    WAYPOINT_BOSS_PAUSE_WAIT_PLAYER = 3
};


enum WaypointBossOp {
    WAYPOINT_BOSS_OP_INTRO_LIGHTS = 30,
    WAYPOINT_BOSS_OP_INTRO_WAIT = 31,
    WAYPOINT_BOSS_OP_INTRO_ENTER = 32,
    WAYPOINT_BOSS_OP_FIRE = 37,
    WAYPOINT_BOSS_OP_HIT = 39,
    WAYPOINT_BOSS_OP_PILLAR_ATTACK = 40,
    WAYPOINT_BOSS_OP_FADE = 41,
    WAYPOINT_BOSS_OP_WAIT_RESTART = 43
};


enum WaypointBossIntroStep {
    WAYPOINT_BOSS_INTRO_LANDED = 1,
    WAYPOINT_BOSS_INTRO_PATH_START = 2,
    WAYPOINT_BOSS_INTRO_HOP_START = 3,
    WAYPOINT_BOSS_INTRO_HOP = 4,
    WAYPOINT_BOSS_INTRO_HOP_END = 5,
    WAYPOINT_BOSS_INTRO_FACE_PLAYER = 6,
    WAYPOINT_BOSS_INTRO_ANIM_START = 7,
    WAYPOINT_BOSS_INTRO_ANIM_WAIT = 8,
    WAYPOINT_BOSS_INTRO_GROW = 9,
    WAYPOINT_BOSS_INTRO_READY = 11,
    WAYPOINT_BOSS_INTRO_BEGIN_FIGHT = 13
};


enum WaypointBossHopStep {
    WAYPOINT_BOSS_HOP_START = 1,
    WAYPOINT_BOSS_HOP_MOVE = 2,
    WAYPOINT_BOSS_HOP_LAND = 3
};


enum WaypointBossHitStep {
    WAYPOINT_BOSS_HIT_BEAMS = 4,
    WAYPOINT_BOSS_HIT_DEBRIS = 5,
    WAYPOINT_BOSS_HIT_RECOVER = 6,
    WAYPOINT_BOSS_HIT_NEXT_PHASE = 8
};


enum WaypointBossFadeStep {
    WAYPOINT_BOSS_FADE_DEBRIS = 2,
    WAYPOINT_BOSS_FADE_DEBRIS_BURST = 3,
    WAYPOINT_BOSS_FADE_ALPHA = 4,
    WAYPOINT_BOSS_FADE_DONE = 5
};


enum WaypointBossDefeatStep {
    WAYPOINT_BOSS_DEFEAT_CAM_WAIT = 1,
    WAYPOINT_BOSS_DEFEAT_FADE_IN = 2,
    WAYPOINT_BOSS_DEFEAT_PILLAR = 3,
    WAYPOINT_BOSS_DEFEAT_SMOKE = 4,
    WAYPOINT_BOSS_DEFEAT_FINISH = 5
};


enum WaypointBossAttackStep {
    WAYPOINT_BOSS_ATTACK_WINDUP = 2,
    WAYPOINT_BOSS_ATTACK_CHARGE = 3,
    WAYPOINT_BOSS_ATTACK_RELEASE = 4,
    WAYPOINT_BOSS_ATTACK_NEXT_SHOT = 6,
    WAYPOINT_BOSS_ATTACK_COOLDOWN = 7,
    WAYPOINT_BOSS_ATTACK_END = 9,
    WAYPOINT_BOSS_ATTACK_DONE = 11
};


enum ShockwaveStep {
    SHOCKWAVE_DAMAGE = 1,
    SHOCKWAVE_DESPAWN = 3
};


extern Actor *gCurrentActorPointer;

extern Actor *gPlayerPointer;


extern void *D_global_asm_8074E880[];

typedef struct {
    u8 b[4];
} BossWaypointPick;


extern const u8 D_80036C10[8];

extern const u8 D_80036C18[8];

extern const u8 D_80036C20[8];

extern const u8 D_80036C28[8];

extern const u8 D_80036C30[16];
extern BossWaypointPick gBossCenterWaypoints;
extern const u8 *D_boss_80035B84[5];
extern u16 D_boss_80035B98[32];
extern u8 D_boss_80035BD8[4];
extern u8 gBossPlainPillarObjects[8];
extern u8 gBossSpecialPillarObjects[8];
extern u8 D_boss_80035BEC[16];


// Waypoint component of the boss actor (Actor+0x17C): indices into the 16 D_global_asm_807FDCA0 pillar entries.
typedef struct BossWaypointState {
    /* 0x00 */ u8 current;
    /* 0x01 */ u8 next; // func_boss_800330D0 result; func_boss_800334A4 moves current -> next
    /* 0x02 */ u8 previous;
    /* 0x03 */ u8 playerNearest; // entry nearest to the player
    /* 0x04 */ u8 objectA; // lit object pair (func_boss_80033784), 0x10 + entry
    /* 0x05 */ u8 objectB;
    /* 0x06 */ u8 playerWasAbove;
} BossWaypointState;
u8 func_boss_800330D0(BossScriptState *scriptState, BossWaypointState *waypoints);
void func_boss_8003340C(BossWaypointState *waypoints);
void func_boss_800334A4(BossWaypointState *waypoints, f32 progress);
void func_boss_800336C0(void);
void csModelStateSetFirstByte(s16, u8);
void func_boss_80033784(BossWaypointState *waypoints, u8 stateByte);
void func_boss_8003392C(BossWaypointState *waypoints);
s32 func_boss_800339D8(BossScriptState *scriptState, const u8 *scriptOpcodes);
void func_boss_80033A80(s8 healthDelta);


// Boss actor with its script state (0x178) and waypoint state (0x17C) components.
typedef struct BossWaypointActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ BossScriptState *scriptState;
    /* 0x17C */ BossWaypointState *waypoints;
} BossWaypointActor;


extern u8 D_boss_80036DD0[];

extern const f32 D_boss_80036C40[];

extern s16 D_807502DC;

extern f32 D_807502F0;

extern EffectGridAsset D_global_asm_8071FC58;

extern EffectGridAsset D_global_asm_80720054;

extern EffectGridAsset D_global_asm_80720BE8;


void func_boss_80033AF0(void) {
    BossScriptState *scriptState;
    BossWaypointState *waypoints;
    const u8 *tbl;
    u8 playerAbove;
    u8 pad2[3];
    u8 debrisSfx;
    u8 pad1;
    u8 nextIdx;
    u8 red;
    u8 green;
    f32 sx;
    f32 sy;
    u8 idx;
    u8 count;
    s16 i;
    f32 boneX;
    f32 boneY;
    f32 boneZ;
    u8 left;
    u8 bright;

    scriptState = ((BossWaypointActor *)gCurrentActorPointer)->scriptState;
    waypoints = ((BossWaypointActor *)gCurrentActorPointer)->waypoints;
    tbl = D_boss_80035B84[scriptState->phase];
    if (gPlayerPointer->y < gCurrentActorPointer->y - 10.0f) {
        playerAbove = 1;
    } else {
        playerAbove = 0;
    }
    debrisSfx = 0;
    initializeCharacterSpawnerActor();
    actorUpdatePrevContactFlags(gCurrentActorPointer);
    if (!(gCurrentActorPointer->flags & 0x10)) {
        gCurrentActorPointer->floorNodeId = 1;
        gCurrentActorPointer->collisionMode = 0x24;
        if (isFlagSet(0x6A, 2) != 0) {
            playActorAnimation(gCurrentActorPointer, 0x226);
            playCutscene(gCurrentActorPointer, 0x14, 1);
            waypoints->current = 9;
            waypoints->previous = 5;
            gCurrentActorPointer->state = WAYPOINT_BOSS_OP_INTRO_ENTER;
            gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
            gCurrentActorPointer->subState = WAYPOINT_BOSS_INTRO_READY;
            gCurrentActorPointer->attachMode = 0;
        } else {
            gCurrentActorPointer->segmentFlags = 0;
            D_global_asm_807FDC90->scale = gCurrentActorPointer->sub4->scaleY;
            actorSetUniformScale(gCurrentActorPointer, D_global_asm_807FDC90->scale * 0.333);
            gCurrentActorPointer->state = WAYPOINT_BOSS_OP_INTRO_LIGHTS;
            gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
            gCurrentActorPointer->y += 650.0f;
            gCurrentActorPointer->flags &= ~0x8000;
            waypoints->current = 0xF;
        }
        gCurrentActorPointer->contactFlags &= ~1;
        gCurrentActorPointer->accelY = D_807502F0;
        gCurrentActorPointer->terminalSpeedY = D_807502DC;
    }
    if (scriptState->phase < 2) {
        if (waypoints->objectA != 0) {
            idx = waypoints->objectA - 0x10;
            nextIdx = waypoints->objectB - 0x10;
            if (D_boss_80035BEC[idx] != 0) {
                red = 0x46;
            } else {
                red = 0xFF;
            }
            if (D_boss_80035BEC[idx] != 0) {
                green = 0xA0;
            } else {
                green = 0xFF;
            }
            if (idx != waypoints->playerNearest) {
                lightSetRadius(0x1388);
                createLight(D_global_asm_807FDCA0->entries[idx].x, D_global_asm_807FDCA0->entries[idx].y - 0x32, D_global_asm_807FDCA0->entries[idx].z, 0.0f, 0.0f, 0.0f, 240.0f, LIGHT_POINT, red, green, 0xFF);
            }
            if (nextIdx != waypoints->playerNearest) {
                lightSetRadius(0x1388);
                createLight(D_global_asm_807FDCA0->entries[nextIdx].x, D_global_asm_807FDCA0->entries[nextIdx].y - 0x32, D_global_asm_807FDCA0->entries[nextIdx].z, 0.0f, 0.0f, 0.0f, 240.0f, LIGHT_POINT, red, green, 0xFF);
            }
        }
    }
    if ((gCurrentActorPointer->state == WAYPOINT_BOSS_OP_HIT && scriptState->phase == 4) || (D_global_asm_807FBB70.damaged != 0 && gCurrentActorPointer->state != BOSS_OP_DEFEATED)) {
        if (gPlayerPointer->state == PLAYER_STATE_DEATH) {
            gCurrentActorPointer->state = WAYPOINT_BOSS_OP_WAIT_RESTART;
            gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
        } else {
            playActorAnimation(gCurrentActorPointer, 0x226);
            gCurrentActorPointer->state = BOSS_OP_DEFEATED;
            gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
        }
    }
    if (gCurrentActorPointer->state == BOSS_OP_CHASE && gCurrentActorPointer->subState == WAYPOINT_BOSS_HOP_START && playerAbove == 0 && waypoints->playerWasAbove != 0) {
        gCurrentActorPointer->state = WAYPOINT_BOSS_OP_WAIT_RESTART;
        gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
    }
    switch (gCurrentActorPointer->state) {
    case WAYPOINT_BOSS_OP_INTRO_LIGHTS:
        for (i = 0; i < 0x10; i++) {
            if (D_boss_80035B98[D_global_asm_807FDC90->timer & 0x1F] & (1 << i)) {
                D_boss_80036DD0[i] = 0xFA;
            }
            if (D_boss_80036DD0[i] != 0) {
                sx = D_boss_80035BEC[i] != 0 ? 0.27 : 1.0;
                sy = D_boss_80035BEC[i] != 0 ? 0.62 : 1.0;
                lightSetRadius(0x1388);
                createLight(D_global_asm_807FDCA0->entries[i].x, D_global_asm_807FDCA0->entries[i].y - 0x28A, D_global_asm_807FDCA0->entries[i].z, 0, 0.0f, 0.0f, 240.0f, LIGHT_POINT, D_boss_80036DD0[i] * sx, D_boss_80036DD0[i] * sy, D_boss_80036DD0[i]);
                D_boss_80036DD0[i] -= 0x19;
            }
        }
        if (!(object_timer & 7)) {
            D_global_asm_807FDC90->timer++;
        }
        if (D_global_asm_807FBB70.volumeTriggerQueueCount != 0) {
            gCurrentActorPointer->state = WAYPOINT_BOSS_OP_INTRO_WAIT;
            gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
        }
        break;
    case WAYPOINT_BOSS_OP_INTRO_WAIT:
        bright = mathSinF(object_timer * 0x7D) * 100.0f + 155.0f;
        lightSetRadius(0x1388);
        createLight(D_global_asm_807FDCA0->entries[5].x, D_global_asm_807FDCA0->entries[5].y - 0x28A, D_global_asm_807FDCA0->entries[5].z, 0.0f, 0.0f, 0.0f, 240.0f, LIGHT_POINT, bright, bright, bright);
        if (currentActorTestClearFlag() != 0) {
            playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x19C, 0x64, 0x7F, 0, 0, 0.0f, 0);
            gCurrentActorPointer->state = WAYPOINT_BOSS_OP_INTRO_ENTER;
            gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
        }
        break;
    case WAYPOINT_BOSS_OP_INTRO_ENTER:
        behaviourUpdateShadowAlpha();
        switch (gCurrentActorPointer->subState) {
        case WAYPOINT_BOSS_STEP_ENTRY:
            effectSpawnBoneDebris(4, 1);
            debrisSfx = 1;
            actorApplyGravity();
            actorApplyVelocityCustom(gCurrentActorPointer, 0.0f, gCurrentActorPointer->speedY);
            actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0.0f);
            if (gCurrentActorPointer->attachMode == 1) {
                gCurrentActorPointer->subState++;
            }
            break;
        case WAYPOINT_BOSS_INTRO_LANDED:
            if (currentActorTestClearFlag() != 0) {
                gCurrentActorPointer->subState++;
            }
            break;
        case WAYPOINT_BOSS_INTRO_PATH_START:
            playActorAnimation(gCurrentActorPointer, 0x225);
            actorScriptExecute(gCurrentActorPointer);
            scriptState->byteVars[0] = 2;
            waypoints->next = D_boss_80035BD8[scriptState->byteVars[0]];
            waypoints->previous = 0xFF;
            gCurrentActorPointer->subState++;
            gCurrentActorPointer->contactFlags |= 1;
        case WAYPOINT_BOSS_INTRO_HOP_START:
            scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 0.0f);
            gCurrentActorPointer->subState++;
        case WAYPOINT_BOSS_INTRO_HOP:
            actorUpdatePrevContactFlags(gCurrentActorPointer);
            actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0.0f);
            func_boss_800334A4(waypoints, 0.025f);
            if (gCurrentActorPointer->sub4->model->frame >= 40.0f) {
                gCurrentActorPointer->contactFlags |= 1;
            } else {
                gCurrentActorPointer->contactFlags = 0;
                effectSpawnBoneDebris(4, 1);
                debrisSfx = 1;
            }
            break;
        case WAYPOINT_BOSS_INTRO_HOP_END:
            waypoints->current = waypoints->next;
            count = scriptState->byteVars[0];
            left = count - 1;
            if (count) {
                scriptState->byteVars[0] = left;
                waypoints->next = D_boss_80035BD8[left];
                gCurrentActorPointer->subState = WAYPOINT_BOSS_INTRO_HOP_START;
            } else {
                playActorAnimation(gCurrentActorPointer, 0x224);
                gCurrentActorPointer->subState++;
            }
            break;
        case WAYPOINT_BOSS_INTRO_FACE_PLAYER:
            actorTurnTowardActorYaw(0xA, gPlayerPointer);
            break;
        case WAYPOINT_BOSS_INTRO_ANIM_START:
            playActorAnimation(gCurrentActorPointer, 0x222);
            gCurrentActorPointer->subState++;
        case WAYPOINT_BOSS_INTRO_ANIM_WAIT:
            if (currentActorTestClearFlag() != 0) {
                gCurrentActorPointer->subState++;
                playSoundAtActorPosition(gCurrentActorPointer, 0x128, 0xFF, 0x19, 0);
            }
            break;
        case WAYPOINT_BOSS_INTRO_GROW:
            if (gCurrentActorPointer->sub4->scaleY < D_global_asm_807FDC90->scale) {
                actorSetUniformScale(gCurrentActorPointer, gCurrentActorPointer->sub4->scaleY * 1.01);
                func_boss_800336C0();
                debrisSfx = 1;
            } else {
                playActorAnimation(gCurrentActorPointer, 0x227);
                gCurrentActorPointer->subState++;
            }
            break;
        case WAYPOINT_BOSS_INTRO_READY:
            gCurrentActorPointer->contactFlags &= ~1;
            if (currentActorTestClearFlag() != 0) {
                playActorAnimation(gCurrentActorPointer, 0x22C);
                gCurrentActorPointer->subState++;
            }
            break;
        case WAYPOINT_BOSS_INTRO_BEGIN_FIGHT:
            camSetSecondTarget(D_global_asm_807F5D10, D_global_asm_807FDCA0->entries[17].x, D_global_asm_807FDCA0->entries[17].z);
            scriptState->phase = 0;
            scriptState->scriptPos = 0;
            gCurrentActorPointer->state = tbl[scriptState->scriptPos++];
            gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
            waypoints->previous = 5;
            break;
        }
        break;
    case 0:
        switch (gCurrentActorPointer->subState) {
        case WAYPOINT_BOSS_STEP_ENTRY:
        case 1:
        case 2:
            func_boss_80033784(waypoints, 0);
            playActorAnimation(gCurrentActorPointer, 0x226);
            gCurrentActorPointer->subState = WAYPOINT_BOSS_PAUSE_WAIT_PLAYER;
            break;
        case WAYPOINT_BOSS_PAUSE_WAIT_PLAYER:
            if (gPlayerPointer->state != 0x33) {
                scriptState->scriptPos = scriptState->loopPos;
                gCurrentActorPointer->state = tbl[scriptState->scriptPos++];
                gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
            }
            break;
        }
        break;
    case BOSS_OP_CHASE:
        behaviourUpdateShadowAlpha();
        switch (gCurrentActorPointer->subState) {
        case WAYPOINT_BOSS_STEP_ENTRY:
            scriptState->byteVars[0] = tbl[scriptState->scriptPos++];
            scriptState->byteVars[1] = scriptState->byteVars[0];
            func_boss_8003340C(waypoints);
            waypoints->next = func_boss_800330D0(scriptState, waypoints);
            gCurrentActorPointer->subState = WAYPOINT_BOSS_HOP_START;
            gCurrentActorPointer->contactFlags |= 1;
        case WAYPOINT_BOSS_HOP_START:
            gCurrentActorPointer->subState = WAYPOINT_BOSS_HOP_MOVE;
            scriptSetActorRampTarget(gCurrentActorPointer, D_boss_80036C40[scriptState->phase], 0.0f);
            waypoints->playerWasAbove = playerAbove;
        case WAYPOINT_BOSS_HOP_MOVE:
            actorUpdatePrevContactFlags(gCurrentActorPointer);
            actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0.0f);
            func_boss_800334A4(waypoints, gCurrentActorPointer->sub4->animId == 0x223 ? 0.02173913f : 0.041666664f);
            if ((gCurrentActorPointer->sub4->animId == 0x223 ? 0x35 : 0x17) <= gCurrentActorPointer->sub4->model->frame) {
                gCurrentActorPointer->contactFlags |= 1;
            } else {
                gCurrentActorPointer->contactFlags = 0;
                effectSpawnBoneDebris(4, 1);
                debrisSfx = 1;
            }
            break;
        case WAYPOINT_BOSS_HOP_LAND:
            waypoints->previous = waypoints->current;
            waypoints->current = waypoints->next;
            if (playerAbove != 0) {
                scriptState->byteVars[0] = scriptState->byteVars[1];
            }
            if (scriptState->byteVars[0] != 0) {
                waypoints->next = func_boss_800330D0(scriptState, waypoints);
                scriptState->byteVars[0]--;
                func_boss_8003340C(waypoints);
                gCurrentActorPointer->subState = WAYPOINT_BOSS_HOP_START;
            } else {
                gCurrentActorPointer->state = tbl[scriptState->scriptPos++];
                gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
            }
            break;
        }
        break;
    case WAYPOINT_BOSS_OP_FIRE:
    case WAYPOINT_BOSS_OP_PILLAR_ATTACK:
        actorTurnTowardActorYaw(0xA, gPlayerPointer);
        if (func_boss_800339D8(scriptState, tbl) != 0) {
            func_boss_80033784(waypoints, 0);
        } else if (volumeTriggerApplyActorState() == 0) {
            switch (gCurrentActorPointer->subState) {
            case WAYPOINT_BOSS_STEP_ENTRY:
                func_boss_80033784(waypoints, 0xA);
                scriptState->byteVars[0] = tbl[scriptState->scriptPos++] - 1;
                scriptState->byteVars[1] = tbl[scriptState->scriptPos++];
                playActorAnimation(gCurrentActorPointer, 0x229);
                gCurrentActorPointer->subState = 1;
                break;
            case WAYPOINT_BOSS_ATTACK_WINDUP:
                if (gCurrentActorPointer->state == WAYPOINT_BOSS_OP_FIRE) {
                    playActorAnimation(gCurrentActorPointer, 0x228);
                } else {
                    if (!(D_global_asm_807FDC90->flags & 0x8000)) {
                        if (gPlayerPointer->attachMode != 1) {
                            break;
                        }
                        playCutscene(gCurrentActorPointer, 0xF, 1);
                        D_global_asm_807FDC90->flags |= 0x8000;
                    }
                    playActorAnimation(gCurrentActorPointer, 0x22F);
                }
                gCurrentActorPointer->subState = WAYPOINT_BOSS_ATTACK_CHARGE;
                break;
            case WAYPOINT_BOSS_ATTACK_CHARGE:
                if (gCurrentActorPointer->state == WAYPOINT_BOSS_OP_FIRE) {
                    effectSpawnBoneDebris(3, 1);
                    debrisSfx = 1;
                } else {
                    getBonePosition(gCurrentActorPointer, 1, &boneX, &boneY, &boneZ);
                    boneX += (rand() >> 15) % 100 - 0x32;
                    boneY += (rand() >> 15) % 100 + 0x32;
                    boneZ += (rand() >> 15) % 100 - 0x32;
                    effectSetDepth(1);
                    effectSetCallback(effectEaseToTargetNodeUpdate);
                    effectSetSpeed((s32)gCurrentActorPointer);
                    drawSpriteAtPosition(&D_global_asm_8071FC58, 1.5f, boneX, boneY, boneZ);
                    effectCreateAtActorBone(&D_global_asm_80720054, 3.0f, gCurrentActorPointer, 1, EFFECT_ANCHOR_ACTOR_BONE);
                }
                break;
            case WAYPOINT_BOSS_ATTACK_RELEASE:
                if (gCurrentActorPointer->state == WAYPOINT_BOSS_OP_FIRE) {
                    projectileGetTargetCoords(gCurrentActorPointer, 3);
                    projectileAimAndSpawn(0x3B, 1, 1.2f, gPlayerPointer->x, gPlayerPointer->y + 5.0f, gPlayerPointer->z, 900.0f, gCurrentActorPointer);
                } else {
                    waypoints->next = func_boss_800330D0(scriptState, waypoints);
                    func_boss_8003392C(waypoints);
                }
                gCurrentActorPointer->subState = 5;
                break;
            case WAYPOINT_BOSS_ATTACK_NEXT_SHOT:
                count = scriptState->byteVars[0];
                if (count) {
                    scriptState->byteVars[0] = count - 1;
                    D_global_asm_807FDC90->timer = scriptState->byteVars[1];
                    gCurrentActorPointer->subState = WAYPOINT_BOSS_ATTACK_COOLDOWN;
                } else {
                    playActorAnimation(gCurrentActorPointer, 0x22D);
                    gCurrentActorPointer->subState = 8;
                }
                break;
            case WAYPOINT_BOSS_ATTACK_COOLDOWN:
                if (D_global_asm_807FDC90->timer != 0) {
                    if (gPlayerPointer->state == 0x33) {
                        D_global_asm_807FDC90->timer = scriptState->byteVars[1];
                    } else {
                        D_global_asm_807FDC90->timer--;
                    }
                } else {
                    gCurrentActorPointer->subState = WAYPOINT_BOSS_ATTACK_WINDUP;
                }
                break;
            case WAYPOINT_BOSS_ATTACK_END:
                func_boss_80033784(waypoints, 0);
                playActorAnimation(gCurrentActorPointer, 0x22C);
                gCurrentActorPointer->subState = 0xA;
                break;
            case WAYPOINT_BOSS_ATTACK_DONE:
                gCurrentActorPointer->state = tbl[scriptState->scriptPos++];
                gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
                break;
            }
        }
        break;
    case WAYPOINT_BOSS_OP_HIT:
        switch (gCurrentActorPointer->subState) {
        case WAYPOINT_BOSS_STEP_ENTRY:
        case 1:
        case 2:
            actorAppendActiveCallback8();
            func_boss_80033784(waypoints, 0);
            playActorAnimation(gCurrentActorPointer, 0x22E);
            playCutscene(gCurrentActorPointer, 2, 1);
            actorSpawnAttachment(gCurrentActorPointer, 1.2f);
            playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x305, 0xFF, 0x7F, 0, 0, 0.0f, 0);
            gCurrentActorPointer->subState = 3;
            break;
        case WAYPOINT_BOSS_HIT_BEAMS:
            effectSpawnJointBeam(7, 0xB, 0x11, 0x20);
            effectSpawnJointBeam(0xC, 0x10, 0x11, 0x20);
            break;
        case WAYPOINT_BOSS_HIT_DEBRIS:
            effectSpawnRandomBoneDebris(7, 0x20);
            if (currentActorTestClearFlag() != 0 || camIsCutsceneActive() == 0) {
                gCurrentActorPointer->subState++;
            }
            break;
        case WAYPOINT_BOSS_HIT_RECOVER:
            if (scriptState->phase < 3) {
                playActorAnimation(gCurrentActorPointer, 0x22C);
            } else {
                gCurrentActorPointer->subState++;
            }
            gCurrentActorPointer->subState++;
            break;
        case WAYPOINT_BOSS_HIT_NEXT_PHASE:
            currentActorClearFlag();
            scriptState->scriptPos = 0;
            scriptState->phase++;
            tbl = D_boss_80035B84[scriptState->phase];
            gCurrentActorPointer->state = tbl[scriptState->scriptPos++];
            gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
            break;
        }
        break;
    case WAYPOINT_BOSS_OP_FADE:
        switch (gCurrentActorPointer->subState) {
        case WAYPOINT_BOSS_STEP_ENTRY:
            gCurrentActorPointer->flags &= ~0x8000;
            playActorAnimation(gCurrentActorPointer, 0x231);
            scriptState->vars[0] = (s8)tbl[scriptState->scriptPos++];
            gCurrentActorPointer->subState++;
            break;
        case WAYPOINT_BOSS_FADE_DEBRIS:
            effectSpawnBoneDebris(2, 1);
            effectSpawnBoneDebris(3, 1);
            debrisSfx = 1;
            break;
        case WAYPOINT_BOSS_FADE_DEBRIS_BURST:
            effectSpawnBoneDebrisScaled(2, (rand() >> 15) % 0x7FFF % 6 + 5, 0x28);
            effectSpawnBoneDebrisScaled(3, (rand() >> 15) % 0x7FFF % 6 + 5, 0x28);
            debrisSfx = 1;
            break;
        case WAYPOINT_BOSS_FADE_ALPHA:
            func_boss_80033A80(scriptState->vars[0]);
            break;
        case WAYPOINT_BOSS_FADE_DONE:
            gCurrentActorPointer->state = tbl[scriptState->scriptPos++];
            gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
            break;
        }
        break;
    case WAYPOINT_BOSS_OP_WAIT_RESTART:
        switch (gCurrentActorPointer->subState) {
        case WAYPOINT_BOSS_STEP_ENTRY:
            playActorAnimation(gCurrentActorPointer, 0x222);
            D_global_asm_807FDC90->timer = 0x5A;
            gCurrentActorPointer->subState++;
            break;
        case WAYPOINT_BOSS_RESTART_WAIT:
            if (D_global_asm_807FDC90->timer != 0) {
                D_global_asm_807FDC90->timer--;
            } else {
                scriptState->scriptPos = scriptState->loopPos;
                gCurrentActorPointer->state = tbl[scriptState->scriptPos++];
                gCurrentActorPointer->subState = WAYPOINT_BOSS_STEP_ENTRY;
            }
            break;
        }
        break;
    case BOSS_OP_DEFEATED:
        switch (gCurrentActorPointer->subState) {
        case WAYPOINT_BOSS_STEP_ENTRY:
            playCutscene(gCurrentActorPointer, 6, 0x81);
            gCurrentActorPointer->subState++;
            break;
        case WAYPOINT_BOSS_DEFEAT_CAM_WAIT:
            if (currentActorTestClearFlag() != 0) {
                gCurrentActorPointer->subState++;
            }
            break;
        case WAYPOINT_BOSS_DEFEAT_FADE_IN:
            func_boss_80033A80(5);
            break;
        case WAYPOINT_BOSS_DEFEAT_PILLAR:
            if (currentActorTestClearFlag() != 0) {
                csModelStateSetFirstByte(waypoints->current, 0x1E);
                gCurrentActorPointer->subState++;
            }
            break;
        case WAYPOINT_BOSS_DEFEAT_SMOKE:
            if (currentActorTestClearFlag() != 0) {
                effectSpawnScatterRandom(&D_global_asm_80720BE8, 0, 6.0f, 6, 0x50, 0x64, gCurrentActorPointer->x, gPlayerPointer->y + 100.0f, gCurrentActorPointer->z);
                effectSpawnScatterRandom(&D_global_asm_80720BE8, 0x14, 6.0f, 8, 0x96, 0x46, gCurrentActorPointer->x, gPlayerPointer->y + 100.0f, gCurrentActorPointer->z);
                gCurrentActorPointer->subState++;
            }
            break;
        case WAYPOINT_BOSS_DEFEAT_FINISH:
            if (camIsCutsceneActive() == 0) {
                func_boss_80033784(waypoints, 0);
                for (i = 0; i < 0x10; i++) {
                    if (i != waypoints->current) {
                        csModelStateSetFirstByte(i, 0x28);
                    }
                }
                func_boss_80028478(0x8A, D_global_asm_807FDCA0->entries[waypoints->current].x, D_global_asm_807FDCA0->entries[waypoints->current].y, D_global_asm_807FDCA0->entries[waypoints->current].z, 0x5DC, 1);
                gCurrentActorPointer->state = ENEMY_DEAD;
                for (i = 0; i < 7; i++) {
                    volumeTriggerSetEnabled(i, 0);
                }
            }
            break;
        }
        break;
    default:
        func_boss_80027BA8(tbl, 0, 0.0f);
        break;
    }
    if (debrisSfx != 0) {
        if (gCurrentActorPointer->soundSlots[0] == -1) {
            sfxPlayActorSound(gCurrentActorPointer, 0x135, 0x4B, 1, 0, 0xB4, 1.0f, 0);
        }
    } else {
        sfxStopSlotSound(gCurrentActorPointer, 0);
    }
    renderActor(gCurrentActorPointer, 0);
}
void bossShockwaveTriggerDamage(void);
extern const u8 D_80036C10[8];
extern const u8 D_80036C18[8];
extern const u8 D_80036C20[8];
extern const u8 D_80036C28[8];
extern const u8 D_80036C30[16];
extern const f32 D_boss_80036C40[5];

#endif
