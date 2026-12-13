// func_boss_8002A92C: C from the decomp_dk64 repo (its src/boss/6240_pufftoss.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_boss_8002A92C
#include "common.h"
#include "actor.h"
#include "boss.h"
#include "sched.h"
#include "proto/boss/3840_script.h"
#include "proto/boss/6240_pufftoss.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/13A7A0_n_sndplayer.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/63EC0_effect_water.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/9BF30_projectile_ring.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/FCCD0_slot_queue.h"

enum DragonBarrelCue {
    DRAGON_BARREL_CUE_SIZE_BARRELS = 0,
    DRAGON_BARREL_CUE_TNT = 1,
    DRAGON_BARREL_CUE_STOP = 2
};


enum PufftossSparkStep {
    PUFFTOSS_SPARK_START = 0,
    PUFFTOSS_SPARK_WINDUP = 1,
    PUFFTOSS_SPARK_EMIT = 2,
    PUFFTOSS_SPARK_SPARKLE = 3,
    PUFFTOSS_SPARK_FIRE = 5,
    PUFFTOSS_SPARK_END = 7
};


enum PufftossShotStep {
    PUFFTOSS_SHOT_LOAD = 0,
    PUFFTOSS_SHOT_AIM = 1,
    PUFFTOSS_SHOT_CHARGE = 2,
    PUFFTOSS_SHOT_FIRE = 3,
    PUFFTOSS_SHOT_FIRED = 4,
    PUFFTOSS_SHOT_NEXT = 5
};


enum PufftossOp {
    PUFFTOSS_OP_WAIT_FACING = 17,
    PUFFTOSS_OP_INTRO = 39,
    PUFFTOSS_OP_SPARK_ATTACK = 40,
    PUFFTOSS_OP_SHOCKWAVE = 41,
    PUFFTOSS_OP_LEAP = 42,
    PUFFTOSS_OP_MODEL_TRIGGER = 43,
    PUFFTOSS_OP_LEAP_CAM = 44,
    PUFFTOSS_OP_RISE = 67,
    PUFFTOSS_OP_FIRE_SHOTS = 70,
    PUFFTOSS_OP_HOLD_ANIM = 72,
    PUFFTOSS_OP_HIT_SINK = 77,
    PUFFTOSS_OP_INFLATED = 86
};


enum PufftossLeapStep {
    PUFFTOSS_LEAP_START = 0,
    PUFFTOSS_LEAP_SWIM = 1,
    PUFFTOSS_LEAP_JUMP = 2,
    PUFFTOSS_LEAP_END = 3
};


enum PufftossIntroStep {
    PUFFTOSS_INTRO_START = 0,
    PUFFTOSS_INTRO_ASLEEP = 1,
    PUFFTOSS_INTRO_WAKE = 2,
    PUFFTOSS_INTRO_AWAKE = 3,
    PUFFTOSS_INTRO_RISE_ANIM = 4,
    PUFFTOSS_INTRO_RISE = 5,
    PUFFTOSS_INTRO_SKIPPED = 6
};


enum PufftossHitStep {
    PUFFTOSS_HIT_GLOW = 1,
    PUFFTOSS_HIT_SINK = 2,
    PUFFTOSS_HIT_SUNK = 3,
    PUFFTOSS_HIT_RISE = 4,
    PUFFTOSS_HIT_FLAMES = 5,
    PUFFTOSS_HIT_SMOKE = 6,
    PUFFTOSS_HIT_END = 7
};


extern const u8 D_800362FC[12];

extern const u8 D_80036308[18];

extern const u8 D_8003631C[23];

extern const u8 D_80036334[12];

extern const u8 D_80036340[19];

extern const u8 D_80036354[52];

extern const u8 D_80036388[20];

extern const u8 D_8003639C[6];
extern const u8 *sPufftossStateScripts[2][5];


typedef struct PufftossSwingState {
    char pad[4];
    u8 swingTimer;
    u8 pad5;
    s16 swingYaw;
    s16 swingAngle;
} PufftossSwingState;


// gCurrentActorPointer (Puftoss) with its two components
typedef struct BossPufftossActor {
    Actor base;
    BossScriptState *scriptState;
    PufftossSwingState *swing;
} BossPufftossActor;







extern Actor *gCurrentActorPointer;
void func_boss_8002A240(void);
void func_boss_8002A41C(u8 targetIndex);


extern EffectGridAsset D_global_asm_80720120;
void func_boss_8002A55C(u8 sparkleInterval, f32 scale);


extern void *D_global_asm_8074E880[];
void func_boss_8002A5CC(void);


extern Actor *gPlayerPointer;
void func_boss_8002A8B8(Zone *zone);



extern const u8 D_boss_800362F0[];

extern EffectGridAsset D_global_asm_8071FB34;

extern f32 D_global_asm_807502E8;

extern f32 D_807502FC;

extern s32 current_map;

extern ALBank *D_global_asm_8076D1F8;


extern Actor *gLastSpawnedActor;

extern PlayerStruct *character_change_array;

extern PlayerState *extra_player_info_pointer;



void func_boss_8002A92C(void) {
    BossScriptState *state;
    PufftossSwingState *swing;
    const u8 *scriptData;
    f32 prevY;
    u8 checkFloor;
    u8 updateY;
    f32 nodeX;
    f32 nodeY;
    f32 nodeZ;
    u16 roll;
    s16 sndId;
    f32 floorCheckX;
    f32 floorCheckY;
    f32 floorCheckZ;

    state = ((BossPufftossActor *)gCurrentActorPointer)->scriptState;
    swing = ((BossPufftossActor *)gCurrentActorPointer)->swing;
    scriptData = sPufftossStateScripts[(current_map == MAP_ANGRY_AZTEC_BOSS) ? 0 : 1][state->phase];
    prevY = gCurrentActorPointer->y;
    updateY = checkFloor = 1;
    initializeCharacterSpawnerActor();
    if (!(gCurrentActorPointer->flags & 0x10)) {
        camSetSecondTarget(D_global_asm_807F5D10, 0, 0);
        slotQueueSetDisplayMode(SLOT_ABILITY_ENERGY, 0, SLOT_DISPLAY_INFINITE);
        currentActorClearFlag();
        playerSetLargeModeScale(1.2f);
        loadModelAssetTable();
        gCurrentActorPointer->floorNodeId = 2;
        func_boss_80027840(D_boss_800362F0);
        D_global_asm_807FDC98->shadowScale = 3.0f;
        gCurrentActorPointer->speedXZ = 0.0f;
        gCurrentActorPointer->flags |= 0x800000;
        D_global_asm_807FDC98->flags |= 0x20;
        state->sndHandle = 0;
        gCurrentActorPointer->state = scriptData[state->scriptPos++];
        gCurrentActorPointer->subState = 0;
    }
    extra_player_info_pointer->surfaceTimer = (extra_player_info_pointer->surfaceTimer < 50) ? extra_player_info_pointer->surfaceTimer : 50;
    gCurrentActorPointer->tintR = mathSinF(object_timer * 0x64) * 50.0 + 200.0;
    gCurrentActorPointer->tintG = gCurrentActorPointer->tintR;
    gCurrentActorPointer->tintB = gCurrentActorPointer->tintR;
    if (gCurrentActorPointer->state == BOSS_OP_WAIT_FRAMES) {
        gCurrentActorPointer->interactionType = 2;
    } else {
        gCurrentActorPointer->interactionType = 1;
    }
    gCurrentActorPointer->collisionMode = 0x24;
    if (D_global_asm_807FBB70.bossFightPhase == 4) {
        if (state->phase == 3) {
            actorGetOrSetNodeScale(gCurrentActorPointer, 1, 200.0f);
            func_boss_8002A41C(DRAGON_BARREL_CUE_SIZE_BARRELS);
            gCurrentActorPointer->state = PUFFTOSS_OP_INFLATED;
            gCurrentActorPointer->subState = 0;
            playActorAnimation(gCurrentActorPointer, 0x2D1);
            D_global_asm_807FDC90->timer = 0x12C;
        } else {
            effectFreeAll();
            waterRippleStop();
            gCurrentActorPointer->state = PUFFTOSS_OP_HIT_SINK;
            gCurrentActorPointer->subState = 0;
            gCurrentActorPointer->accelY = D_807502FC;
            playActorAnimation(gCurrentActorPointer, 0x2CD);
            D_global_asm_807FDC90->targetY = -0x2BC;
            state->scriptPos = 0;
            state->phase++;
            scriptData = sPufftossStateScripts[1][state->phase];
            if ((state->phase == 3) && (current_map == MAP_ANGRY_AZTEC_BOSS)) {
                playCutscene(gCurrentActorPointer, 8, 1);
            } else {
                playCutscene(gCurrentActorPointer, 2, 1);
            }
        }
    } else if ((D_global_asm_807FBB70.bossFightPhase == 5) && (character_change_array->sizeMode != PLAYER_SIZE_NORMAL)) {
        sndId = 0x14B;
        playActorAnimation(gCurrentActorPointer, 0x2D2);
        getBonePosition(gCurrentActorPointer, 2, &nodeX, &nodeY, &nodeZ);
        if (gCurrentActorPointer->health == 1) {
            D_global_asm_807FDC90->flags |= 0x8000;
        }
        D_global_asm_807FDC90->targetAnimId = D_global_asm_807FDC94->sub4->model->animId;
        gCurrentActorPointer->flags |= 0x20000000;
        drawSpriteAtPosition(&D_global_asm_8071FB34, 2.0f, ((rand() >> 15) % 30 + nodeX) - 15.0f, ((rand() >> 15) % 30 + nodeY) - 15.0f, ((rand() >> 15) % 30 + nodeZ) - 15.0f);
        playSound(0x1CA, 0x7FFF, 63.0f, 1.0f, 0, 0);
        roll = (rand() >> 15) % 2048;
        if (roll < 0x2A8) {
            sndId = 0x14E;
        } else if (roll < 0x550) {
            sndId = 0x14D;
        }
        if (state->sndHandle != 0) {
            func_global_asm_80737924(state->sndHandle);
        }
        func_global_asm_80737638(D_global_asm_8076D1F8, sndId, 0x7FFF, 0x3F, 1.0f, 0, &state->sndHandle);
    } else if (((D_global_asm_807FBB70.bossFightPhase == 9) || (D_global_asm_807FBB70.damaged != 0)) && (actorTableContains(D_global_asm_807FBB70.targetActor) != 0) && (D_global_asm_807FBB70.targetActor->collisionFlags == ACTOR_CLASS_PLAYER)) {
        playerSetSizeMode(gPlayerPointer, PLAYER_SIZE_LARGE);
        func_boss_8002A41C(DRAGON_BARREL_CUE_TNT);
        csModelStateSetFirstByte(0, 0xA);
        camSetFollowMode(D_global_asm_807F5D10);
        playCutscene(gCurrentActorPointer, 8, 1);
        gCurrentActorPointer->state = BOSS_OP_DEFEATED;
        gCurrentActorPointer->subState = 0;
        gCurrentActorPointer->flags &= ~4;
    }
    if (!(state->flags & 1) && (effectNodeGetValue(1) > 640.0f) && (gPlayerPointer->state != PLAYER_STATE_LAUNCH_WAIT)) {
        if (character_change_array->sizeMode != PLAYER_SIZE_NORMAL) {
            playerSetSizeMode(gPlayerPointer, PLAYER_SIZE_NORMAL);
            extra_player_info_pointer->scaleChangeRate = 0.1f;
        }
        playCutscene(gCurrentActorPointer, 0xA, 1);
        state->flags |= 1;
        state->phase = 4;
        state->scriptPos = 0;
        scriptData = sPufftossStateScripts[(current_map == MAP_ANGRY_AZTEC_BOSS) ? 0 : 1][state->phase];
        gCurrentActorPointer->state = scriptData[state->scriptPos++];
        gCurrentActorPointer->subState = 0;
    }
    switch (gCurrentActorPointer->state) {
    case BOSS_OP_HALT:
        break;
    case PUFFTOSS_OP_INFLATED:
        updateY = 0;
        gCurrentActorPointer->interactionType = 4;
        actorMoveWithinZone(0x45, 606.0f, 566.0f, 0x292, 0.0f);
        if (gCurrentActorPointer->subState == 1) {
            func_boss_8002A8B8(&D_global_asm_807FDCA0[1]);
        }
        if ((gCurrentActorPointer->subState == 0) && (gPlayerPointer->state == PLAYER_STATE_LAUNCH_WAIT)) {
            gCurrentActorPointer->subState = 1;
            camSetTarget(D_global_asm_807F5D10, gCurrentActorPointer, CAM_MODE_TARGET, 0xD48, 0x320, 0, 0, 0xC8, 0x64, 0, 0.03f);
            camSetTargetFocusActor(D_global_asm_807F5D10, gPlayerPointer);
        }
        if (!(D_global_asm_807FDC90->flags & 0x8000)) {
            if (D_global_asm_807FDC90->timer != 0) {
                if (D_global_asm_807FDC90->timer == 100) {
                    func_boss_8002A41C(DRAGON_BARREL_CUE_STOP);
                }
                if (D_global_asm_807FDC90->timer < 21) {
                    gCurrentActorPointer->flags |= 0x20000000;
                }
                if (D_global_asm_807FDC90->timer == 20) {
                    if (character_change_array->sizeMode != PLAYER_SIZE_NORMAL) {
                        extra_player_info_pointer->surfaceTimer = 0x64;
                    }
                    camReturnToFollow(D_global_asm_807F5D10, gPlayerPointer);
                    playerSetSizeMode(gPlayerPointer, PLAYER_SIZE_NORMAL);
                    extra_player_info_pointer->scaleChangeRate = 0.04f;
                }
                D_global_asm_807FDC90->timer--;
            } else {
                gCurrentActorPointer->flags &= ~0x20000000;
                actorGetOrSetNodeScale(gCurrentActorPointer, 1, 64.0f);
                func_boss_8002A41C(DRAGON_BARREL_CUE_TNT);
                state->scriptPos = state->loopPos;
                gCurrentActorPointer->state = scriptData[state->scriptPos++];
                gCurrentActorPointer->subState = 0;
            }
        }
        break;
    case BOSS_OP_DEFEATED:
        checkFloor = 0;
        updateY = 0;
        gCurrentActorPointer->interactionType = 4;
        func_boss_8002A8B8(&D_global_asm_807FDCA0[1]);
        if ((gCurrentActorPointer->subState == 0) && (currentActorTestClearFlag() != 0)) {
            gCurrentActorPointer->subState++;
            func_boss_80028478(0xEC, D_global_asm_807FDCA0->entries[16].x, D_global_asm_807FDCA0->entries[16].y + 0x14, D_global_asm_807FDCA0->entries[16].z, 0x5DC, 4);
        }
        break;
    case PUFFTOSS_OP_INTRO:
        updateY = 0;
        switch (gCurrentActorPointer->subState) {
        case PUFFTOSS_INTRO_START:
            if ((current_map == MAP_ANGRY_AZTEC_BOSS) || (isFlagSet(0x69, 2) != 0)) {
                if (current_map == MAP_ANGRY_AZTEC_BOSS) {
                    gCurrentActorPointer->flags &= ~4;
                } else {
                    playActorAnimation(gCurrentActorPointer, 0x2C6);
                }
                gCurrentActorPointer->subState = PUFFTOSS_INTRO_SKIPPED;
            } else {
                controllerAnimSetStateIfChanged(gCurrentActorPointer, 0x539, 0, 0);
                scriptSetActorRampTarget(gCurrentActorPointer, 0, 0);
                gCurrentActorPointer->subState = PUFFTOSS_INTRO_ASLEEP;
            }
            break;
        case PUFFTOSS_INTRO_ASLEEP:
            if (currentActorTestClearFlag() != 0) {
                playActorAnimation(gCurrentActorPointer, 0x2C4);
                scriptSetActorRampTarget(gCurrentActorPointer, 0.5f, 0);
                gCurrentActorPointer->subState = PUFFTOSS_INTRO_WAKE;
            }
            break;
        case PUFFTOSS_INTRO_AWAKE:
            if (currentActorTestClearFlag() != 0) {
                D_global_asm_807FDC90->targetY = 0x1F4;
                playActorAnimation(gCurrentActorPointer, 0x2C5);
                gCurrentActorPointer->subState = PUFFTOSS_INTRO_RISE_ANIM;
            }
            break;
        case PUFFTOSS_INTRO_RISE:
            if ((gCurrentActorPointer->floorY + 180.0f) < gCurrentActorPointer->y) {
                gCurrentActorPointer->state = PUFFTOSS_OP_WAIT_FACING;
                gCurrentActorPointer->subState = 0;
            }
            gCurrentActorPointer->y += ((gCurrentActorPointer->floorY + 200.0f) - gCurrentActorPointer->y) * 0.12;
            break;
        case PUFFTOSS_INTRO_SKIPPED:
            if (currentActorTestClearFlag() != 0) {
                gCurrentActorPointer->state = scriptData[state->scriptPos++];
                gCurrentActorPointer->subState = 0;
            }
            break;
        }
        break;
    case PUFFTOSS_OP_MODEL_TRIGGER:
        gCurrentActorPointer->interactionType = 2;
        switch (gCurrentActorPointer->subState) {
        case ACTION_STEP_START:
            playActorAnimation(gCurrentActorPointer, 0x2CF);
            gCurrentActorPointer->subState = ACTION_STEP_WINDUP;
            break;
        case ACTION_STEP_ACTIVE:
            if (currentActorTestClearFlag() != 0) {
                csModelStateSetFirstByte(0, 1);
                gCurrentActorPointer->state = scriptData[state->scriptPos++];
                gCurrentActorPointer->subState = 0;
            }
            break;
        }
        break;
    case PUFFTOSS_OP_SHOCKWAVE:
        gCurrentActorPointer->interactionType = 2;
        switch (gCurrentActorPointer->subState) {
        case ACTION_STEP_START:
            playActorAnimation(gCurrentActorPointer, 0x2CE);
            gCurrentActorPointer->subState = ACTION_STEP_WINDUP;
            break;
        case ACTION_STEP_ACTIVE:
            playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x14A, 0xFF, 0x7F, 0, 0, 0, 0);
            playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x221, 0xFF, 0x7F, 0, 0, 0, 0);
            projectileSpawnWithShockwave(0xBB, 0.14f, 0xFF, 0x96, 0x64, 6, 1.04f, 40.0f, 8.0f, 600.0f);
            controllerAnimSetStateIfChanged(gLastSpawnedActor, 0x4F9, 0, 0);
            scriptSetActorRampTarget(gLastSpawnedActor, 0.5f, 0);
            gCurrentActorPointer->state = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = 0;
            break;
        }
        break;
    case PUFFTOSS_OP_SPARK_ATTACK:
        actorTurnTowardTarget(BOSS_OP_CHASE, 606.0f, 566.0f, 0);
        switch (gCurrentActorPointer->subState) {
        case PUFFTOSS_SPARK_START:
            D_global_asm_807FDC90->waypointIndex += 4;
            patrolPathStep(BOSS_OP_PATROL, 0);
            D_global_asm_807FDC90->waypointIndex -= 4;
            playActorAnimation(gCurrentActorPointer, 0x2CB);
            gCurrentActorPointer->subState = PUFFTOSS_SPARK_WINDUP;
            D_global_asm_807FDC90->timer = 0;
            break;
        case PUFFTOSS_SPARK_EMIT:
            effectSpawnChildAtNode(2, (rand() >> 15) % 2048 + gCurrentActorPointer->yaw - 0x400, (rand() >> 15) % 2048);
            /* fallthrough */
        case PUFFTOSS_SPARK_SPARKLE:
            func_boss_8002A5CC();
            break;
        case PUFFTOSS_SPARK_FIRE:
            projectileGetTargetCoords(gCurrentActorPointer, 1);
            if (D_global_asm_807FDC90->timer != 0) {
                projectileAimAndSpawn(0x51, 1, (rand() >> 15) % 10 / 20.0 + 0.8, D_global_asm_807FDC90->targetX, D_global_asm_807FDC90->targetY, D_global_asm_807FDC90->targetZ, 500.0f, gCurrentActorPointer);
            } else {
                projectileAimAndSpawn(0x1E, 0x14, 0.2f, D_global_asm_807FDC90->targetX, D_global_asm_807FDC90->targetY, D_global_asm_807FDC90->targetZ, 500.0f, gCurrentActorPointer);
            }
            D_global_asm_807FDC90->timer = 1;
            break;
        case PUFFTOSS_SPARK_END:
            gCurrentActorPointer->state = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = 0;
            break;
        }
        break;
    case PUFFTOSS_OP_LEAP:
    case PUFFTOSS_OP_LEAP_CAM:
        updateY = 0;
        gCurrentActorPointer->interactionType = 2;
        switch (gCurrentActorPointer->subState) {
        case PUFFTOSS_LEAP_START:
            D_global_asm_807FDC90->waypointIndex += 4;
            gCurrentActorPointer->subState = PUFFTOSS_LEAP_SWIM;
            /* fallthrough */
        case PUFFTOSS_LEAP_SWIM:
            actorMoveWithinZone(BOSS_OP_PATROL, D_global_asm_807FDC90->targetX, D_global_asm_807FDC90->targetZ, 0x291, 0.0f);
            if (patrolPathStep(BOSS_OP_PATROL, 0) != 0) {
                gCurrentActorPointer->speedY = 100.0f;
                playActorAnimation(gCurrentActorPointer, 0x2C8);
                gCurrentActorPointer->subState = PUFFTOSS_LEAP_JUMP;
                D_global_asm_807FDC90->waypointIndex -= 4;
                if (gCurrentActorPointer->state == PUFFTOSS_OP_LEAP_CAM) {
                    playCutscene(gCurrentActorPointer, 6, 1);
                }
            }
            break;
        case PUFFTOSS_LEAP_JUMP:
            actorMoveWithinZone(0x45, 606.0f, 566.0f, 0x292, 0.0f);
            break;
        case PUFFTOSS_LEAP_END:
            gCurrentActorPointer->state = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = 0;
            break;
        }
        break;
    case PUFFTOSS_OP_HOLD_ANIM:
        gCurrentActorPointer->interactionType = 2;
        switch (gCurrentActorPointer->subState) {
        case BOSS_HOLD_LOAD:
            playActorAnimation(gCurrentActorPointer, 0x2C9);
            D_global_asm_807FDC90->timer = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = BOSS_HOLD_COUNT;
            /* fallthrough */
        case BOSS_HOLD_COUNT:
            if (D_global_asm_807FDC90->timer != 0) {
                D_global_asm_807FDC90->timer--;
            } else {
                gCurrentActorPointer->state = scriptData[state->scriptPos++];
                gCurrentActorPointer->subState = 0;
            }
            break;
        }
        break;
    case PUFFTOSS_OP_RISE:
        gCurrentActorPointer->interactionType = 2;
        switch (gCurrentActorPointer->subState) {
        case ACTION_STEP_START:
            playActorAnimation(gCurrentActorPointer, 0x2CA);
            gCurrentActorPointer->subState = ACTION_STEP_WINDUP;
            break;
        case ACTION_STEP_ACTIVE:
            if ((gCurrentActorPointer->floorY + 180.0f) < gCurrentActorPointer->y) {
                actorSetTargetSpeed(gCurrentActorPointer, D_global_asm_807FDC9C->targetSpeed);
                gCurrentActorPointer->state = scriptData[state->scriptPos++];
                gCurrentActorPointer->subState = 0;
            }
            gCurrentActorPointer->y += ((gCurrentActorPointer->floorY + 200.0f) - gCurrentActorPointer->y) * 0.12;
            updateY = 0;
            break;
        }
        break;
    case PUFFTOSS_OP_WAIT_FACING:
        actorMoveWithinZone(0x45, D_global_asm_807FDC94->x, D_global_asm_807FDC94->z, 0x293, 0.0f);
        if (currentActorTestClearFlag() != 0) {
            gCurrentActorPointer->state = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = 0;
        }
        break;
    case PUFFTOSS_OP_FIRE_SHOTS:
        actorMoveWithinZone(0x45, D_global_asm_807FDC94->x, D_global_asm_807FDC94->z, 0x293, 0.0f);
        switch (gCurrentActorPointer->subState) {
        case PUFFTOSS_SHOT_LOAD:
            state->byteVars[0] = scriptData[state->scriptPos++];
            swing->swingYaw = mathAngleBetweenPoints2D(606.0f, 566.0f, gCurrentActorPointer->x, gCurrentActorPointer->z) + 0x400;
            gCurrentActorPointer->subState = PUFFTOSS_SHOT_AIM;
            /* fallthrough */
        case PUFFTOSS_SHOT_AIM:
            playActorAnimation(gCurrentActorPointer, 0x2C7);
            gCurrentActorPointer->subState = PUFFTOSS_SHOT_CHARGE;
            break;
        case PUFFTOSS_SHOT_CHARGE:
            func_boss_8002A55C(0, gCurrentActorPointer->sub4->model->frame * 0.06 + 2.0);
            break;
        case PUFFTOSS_SHOT_FIRE:
            projectileGetTargetCoords(gCurrentActorPointer, 1);
            projectileClampAngleAndSpawn(gCurrentActorPointer->yaw, 0x320, 0x1E, 0xB, 1.2f, D_global_asm_807FDC94->x, D_global_asm_807FDC94->y + 30.0f, D_global_asm_807FDC94->z, state->phase * 0x50 + 0x2BC, gCurrentActorPointer);
            gCurrentActorPointer->subState = PUFFTOSS_SHOT_FIRED;
            break;
        case PUFFTOSS_SHOT_NEXT:
            if (state->byteVars[0]--) {
                gCurrentActorPointer->subState = PUFFTOSS_SHOT_AIM;
            } else {
                gCurrentActorPointer->state = scriptData[state->scriptPos++];
                gCurrentActorPointer->subState = 0;
            }
            break;
        }
        func_boss_8002A240();
        break;
    case PUFFTOSS_OP_HIT_SINK:
        updateY = 0;
        switch (gCurrentActorPointer->subState) {
        case PUFFTOSS_HIT_GLOW:
            func_boss_8002A55C(3, 3.0f);
            break;
        case PUFFTOSS_HIT_SINK:
            checkFloor = 0;
            actorApplyGravity();
            gCurrentActorPointer->y += gCurrentActorPointer->speedY;
            if (gCurrentActorPointer->y < D_global_asm_807FDC90->targetY) {
                gCurrentActorPointer->subState = PUFFTOSS_HIT_SUNK;
                playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0xC, 0xFF, 0x50, 0, 0, 0, 0);
            }
            if ((current_map == MAP_ANGRY_AZTEC_BOSS) && (state->phase == 3) && (currentActorTestClearFlag() != 0)) {
                func_boss_80028478(0x4A, D_global_asm_807FDCA0->entries[16].x, D_global_asm_807FDCA0->entries[16].y + 0x14, D_global_asm_807FDCA0->entries[16].z, 0x5DC, 4);
            }
            break;
        case PUFFTOSS_HIT_SUNK:
            checkFloor = 0;
            if (currentActorTestClearFlag() != 0) {
                if ((current_map == MAP_ANGRY_AZTEC_BOSS) && (state->phase == 3)) {
                    gCurrentActorPointer->state = BOSS_OP_DEFEATED;
                    gCurrentActorPointer->subState = 1;
                } else {
                    gCurrentActorPointer->accelY = D_global_asm_807502E8;
                    playActorAnimation(gCurrentActorPointer, 0x2CC);
                    gCurrentActorPointer->subState = PUFFTOSS_HIT_RISE;
                    D_global_asm_807FDC90->targetY = 0xC8;
                }
            }
            break;
        case PUFFTOSS_HIT_RISE:
            effectSpawnActorBoneEffects(BONE_FX_FIRE);
            checkFloor = 0;
            gCurrentActorPointer->y = ((D_global_asm_807FDC90->targetY + 5) - gCurrentActorPointer->y) * 0.12 + gCurrentActorPointer->y;
            actorTurnTowardTarget(BOSS_OP_CHASE, D_global_asm_807FDC94->x, D_global_asm_807FDC94->z, 0);
            if ((D_global_asm_807FDC90->targetY - 300) < gCurrentActorPointer->y) {
                if (gCurrentActorPointer->soundSlots[0] == -1) {
                    sfxPlayActorSound(gCurrentActorPointer, 0x10F, 0, 1, 0, 0xFF, 0.8f, 0);
                }
                controllerAnimSetStateIfChanged(gCurrentActorPointer, 0x53D, 0, 24.0f);
            }
            if (D_global_asm_807FDC90->targetY < gCurrentActorPointer->y) {
                playActorAnimation(gCurrentActorPointer, 0x2D0);
                gCurrentActorPointer->subState = PUFFTOSS_HIT_FLAMES;
            }
            break;
        case PUFFTOSS_HIT_FLAMES:
            effectSpawnActorBoneEffects(BONE_FX_FIRE);
            break;
        case PUFFTOSS_HIT_SMOKE:
            effectSpawnActorBoneEffects(BONE_FX_GREY_SPARKS);
            break;
        case PUFFTOSS_HIT_END:
            actorSetTargetSpeed(gCurrentActorPointer, D_global_asm_807FDC9C->targetSpeed);
            gCurrentActorPointer->state = PUFFTOSS_OP_WAIT_FACING;
            gCurrentActorPointer->subState = 0;
            break;
        }
        break;
    case BOSS_OP_PATROL:
        gCurrentActorPointer->collisionMode = 1;
        if (gCurrentActorPointer->sub4->animId != 0x2C6) {
            playActorAnimation(gCurrentActorPointer, 0x2C6);
        }
        /* fallthrough */
    default:
        func_boss_80027BA8(scriptData, 0x291, 0);
        break;
    }
    if (updateY != 0) {
        if (gCurrentActorPointer->y < D_global_asm_807FDC90->targetY) {
            gCurrentActorPointer->y = (D_global_asm_807FDC90->targetY - prevY) * 0.03 + prevY;
            gCurrentActorPointer->speedY = 0.0f;
        } else {
            actorApplyGravity();
            if (D_global_asm_807FDC90->targetY < gCurrentActorPointer->y) {
                actorApplyVelocityCustom(gCurrentActorPointer, 0, gCurrentActorPointer->speedY);
            }
        }
    }
    currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->idleAnimFrame);
    if (checkFloor != 0) {
        getBonePosition(gCurrentActorPointer, gCurrentActorPointer->floorNodeId, &floorCheckX, &floorCheckY, &floorCheckZ);
        collisionCheckActorFloor(gCurrentActorPointer, floorCheckX, floorCheckY, floorCheckZ, &gCurrentActorPointer->floorY);
        behaviourUpdateShadowAlpha();
    }
    if (camIsCutsceneActive() != 0) {
        gCurrentActorPointer->collisionMode = 1;
    }
    renderActor(gCurrentActorPointer, 0);
}
extern const u8 D_boss_800362F0[10];
extern const u8 D_800362FC[12];
extern const u8 D_80036308[18];
extern const u8 D_8003631C[23];
extern const u8 D_80036334[12];
extern const u8 D_80036340[19];
extern const u8 D_80036354[52];
extern const u8 D_80036388[20];
extern const u8 D_8003639C[6];

#endif
