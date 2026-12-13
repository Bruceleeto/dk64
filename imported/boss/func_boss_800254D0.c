// func_boss_800254D0: C from the decomp_dk64 repo (its src/boss/0_armydillo.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_boss_800254D0
#include "common.h"
#include "actor.h"
#include "boss.h"
#include "proto/boss/0_armydillo.h"
#include "proto/boss/3840_script.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/63EC0_effect_water.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/80150_barrels.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/8CA50_anim_list.h"
#include "proto/global/8F050_actor_config.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/CEAE0_player_update.h"

enum ArmydilloStep {
    ARMYDILLO_STEP_ENTRY = 0
};


enum ArmydilloSlamStep {
    ARMYDILLO_SLAM_APPROACH = 1,
    ARMYDILLO_SLAM_TURN = 2,
    ARMYDILLO_SLAM_IMPACT = 3,
    ARMYDILLO_SLAM_DONE = 5
};


enum ArmydilloShowCannonsStep {
    ARMYDILLO_SHOW_CANNONS_HOLD = 1
};


enum ArmydilloShedStep {
    ARMYDILLO_SHED_CHARGE = 1,
    ARMYDILLO_SHED_FLY = 2
};


enum ArmydilloRocketStep {
    ARMYDILLO_ROCKET_LIFTOFF = 1,
    ARMYDILLO_ROCKET_HOVER = 2,
    ARMYDILLO_ROCKET_DROP = 3,
    ARMYDILLO_ROCKET_LANDED = 4
};


enum ArmydilloPieceStep {
    ARMYDILLO_PIECES_OPEN_ANIM = 1,
    ARMYDILLO_PIECES_START = 2,
    ARMYDILLO_PIECES_MOVE = 3,
    ARMYDILLO_PIECES_DONE = 4
};


enum ArmydilloPhaseChangeStep {
    ARMYDILLO_PHASE_CHANGE_BEAM = 1,
    ARMYDILLO_PHASE_CHANGE_DOUBLE_BEAM = 2,
    ARMYDILLO_PHASE_CHANGE_FLASH = 3
};


enum ArmydilloOp {
    ARMYDILLO_OP_SLAM = 17,
    ARMYDILLO_OP_FINISH = 30,
    ARMYDILLO_OP_INIT_POSE = 31,
    ARMYDILLO_OP_FLY_PATH = 38,
    ARMYDILLO_OP_DEPLOY_PIECES_SLOW = 39,
    ARMYDILLO_OP_SHED_PIECES = 40,
    ARMYDILLO_OP_DEPLOY_CANNONS = 41,
    ARMYDILLO_OP_STOW_PIECES = 43,
    ARMYDILLO_OP_STOW_CANNONS = 44,
    ARMYDILLO_OP_DEPLOY_PIECES = 45,
    ARMYDILLO_OP_DEPLOY_LOWER_PIECE = 46,
    ARMYDILLO_OP_ROCKET_RISE = 47,
    ARMYDILLO_OP_HOVER_FIRE = 48,
    ARMYDILLO_OP_CANNON_FIRE = 70,
    ARMYDILLO_OP_LEAP_FIRE = 71,
    ARMYDILLO_OP_SHOW_CANNONS = 72,
    ARMYDILLO_OP_PHASE_CHANGE = 77,
    ARMYDILLO_OP_CHARGE_SLAM = 87
};


enum ArmydilloLeapFireStep {
    ARMYDILLO_LEAP_FIRE_LEAP = 1,
    ARMYDILLO_LEAP_FIRE_LANDED = 2,
    ARMYDILLO_LEAP_FIRE_SHOOT = 3,
    ARMYDILLO_LEAP_FIRE_FIRED = 4
};


enum ArmydilloHoverFireStep {
    ARMYDILLO_HOVER_FIRE_WINDUP = 1,
    ARMYDILLO_HOVER_FIRE_SHOOT = 2,
    ARMYDILLO_HOVER_FIRE_PAUSE = 3,
    ARMYDILLO_HOVER_FIRE_RAIN = 4,
    ARMYDILLO_HOVER_FIRE_RAIN_WAIT = 5
};


enum ArmydilloFlightStep {
    ARMYDILLO_FLIGHT_FLY = 1,
    ARMYDILLO_FLIGHT_DONE = 2
};


enum ArmydilloDefeatStep {
    ARMYDILLO_DEFEAT_BEAM = 1,
    ARMYDILLO_DEFEAT_SMOKE = 2,
    ARMYDILLO_DEFEAT_DEBRIS = 3,
    ARMYDILLO_DEFEAT_SHRINK = 4,
    ARMYDILLO_DEFEAT_FINISH = 5
};


enum ArmydilloCannonStep {
    ARMYDILLO_CANNON_SHOT_START = 1,
    ARMYDILLO_CANNON_AIM = 2,
    ARMYDILLO_CANNON_WINDUP = 3,
    ARMYDILLO_CANNON_FIRE = 4,
    ARMYDILLO_CANNON_RECOVER = 5,
    ARMYDILLO_CANNON_SHOT_END = 6
};


enum ArmydilloAnimStep {
    ARMYDILLO_ANIM_PLAYING = 1,
    ARMYDILLO_ANIM_DONE = 2
};


// Stowed pose of one armadillo piece (sArmydilloPiecePoses[arena mode][piece]): bone offset and bone scale.
// func_boss_80024568 moves a piece from it to offset 0, scale 1 and back.
typedef struct BossPiecePose {
    s8 x;
    s8 y;
    s8 z;
    u8 pad3;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
} BossPiecePose;


extern const u8 D_80035C00[18];

extern const u8 D_80035C14[19];

extern const u8 D_80035C28[19];

extern const u8 D_80035C3C[6];

extern const u8 D_80035C44[21];

extern const u8 D_80035C5C[26];

extern const u8 D_80035C78[25];

extern const u8 D_80035C94[34];
extern const u8 *D_boss_800358B0[2][5];
extern u8 sArmydilloPieceBones[5];
extern BossPiecePose sArmydilloPiecePoses[2][5];
extern u8 D_boss_80035980[3];
extern u8 D_boss_80035984[3];
extern u8 D_boss_80035988[2];


extern Actor *gCurrentActorPointer;

extern EffectGridAsset D_global_asm_8071FFA0;
void func_boss_80024000(void);
extern u8 sArmydilloDebrisBones[8];


extern s32 current_map;
void func_boss_8002413C(void);
void func_boss_80024300(void);


enum BossPieceState {
    BOSS_PIECE_IDLE = 0,
    BOSS_PIECE_DEPLOY_START = 1,
    BOSS_PIECE_DEPLOY = 2,
    BOSS_PIECE_STOW_START = 3,
    BOSS_PIECE_STOW = 4,
    BOSS_PIECE_FLY_OFF_START = 5,
    BOSS_PIECE_FLY_OFF = 6
};


// Armadillo piece/cannon animation state (BossArmydilloActor.pieceAnim): per piece a timer, a state, an angle
// and a fly-off velocity.
typedef struct BossPieceAnim {
    /* 0x00 */ u8 endSfxPlayed; // sfx 0x174 played once the cannon-open animation ended (func_boss_800254D0)
    /* 0x01 */ u8 timer[5]; // frames into the detach/attach move (func_boss_80024568 states 1-4)
    /* 0x06 */ u8 state[5];
    /* 0x0B */ u8 pad0B;
    union {
        /* 0x0C */ s16 ang[5]; // fly-off heading per piece (func_boss_80024568 states 5-6)
        struct {
            /* 0x0C */ u8 pad0C[4];
            /* 0x10 */ s16 cannonAngA; // bone 2 rotX (func_boss_800254D0, func_boss_80024524(2, ...))
            /* 0x12 */ s16 cannonAngB; // bone 3 rotX
            /* 0x14 */ u8 pad14[2];
        };
    };
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ f32 speedXZ[5]; // fly-off speed along ang
    /* 0x2C */ f32 speedY[5]; // fly-off vertical speed: -10 per frame, halved and reversed on a bounce
} BossPieceAnim;
void func_boss_8002450C(BossPieceAnim *pieceData, u8 index, u8 state);
void func_boss_80024524(u8 index, s16 angle);
u8 func_boss_80024568(BossPieceAnim *animData, u8 pieceIdx, f32 maxTimer, f32 scriptTimer, f32 endTimer);
u32 actorMoveWithinZone(s32, f32, f32, s32, f32);
void func_boss_80024EAC(void);
void func_boss_80024FA8(void *state, BossPieceAnim *pieceData, const u8 *script, u8 *pieceList);
void func_boss_800251A0(void *state, BossPieceAnim *pieceData, const u8 *script, u8 *pieceList);
void func_boss_8002531C(void);
void func_boss_80025364(void);


extern EffectGridAsset D_global_asm_80720120;
void func_boss_800253AC(void);


// Armadillo boss actor: Actor plus its two component pointers (0x178 script state, 0x17C piece animation state).
typedef struct BossArmydilloActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ BossScriptState *scriptState;
    /* 0x17C */ BossPieceAnim *pieceAnim;
} BossArmydilloActor;


extern Actor *gLastSpawnedActor;

extern Actor *gPlayerPointer;


extern const u8 D_boss_80035CB8[];

extern const u8 D_boss_80035CC0[];

extern u8 is_cutscene_active;

extern u8 D_global_asm_80750190;

extern s16 D_807502D8;

extern f32 D_global_asm_807502F4;

extern s16 D_global_asm_80770628[];

extern s16 D_global_asm_80770710[];
void initializeCharacterSpawnerActor(void);
void behaviourUpdateShadowAlpha(void);
u8 patrolPathStep(u8, u8);


void func_boss_800254D0(void) {
    s32 pad_top[1];
    BossPieceAnim *pieceAnim;
    const u8 *scriptData;
    s32 pad_mid;
    u8 cannonBone;
    u8 playSfx;
    s32 pad_bot[1];
    BossScriptState *state;

    state = ((BossArmydilloActor *)gCurrentActorPointer)->scriptState;
    pieceAnim = ((BossArmydilloActor *)gCurrentActorPointer)->pieceAnim;
    scriptData = D_boss_800358B0[(current_map == MAP_JUNGLE_JAPES_BOSS) ? 0 : 1][state->phase];
    cannonBone = (state->flags & 1) ? 1 : 2;
    playSfx = 0;
    initializeCharacterSpawnerActor();
    if (!(gCurrentActorPointer->flags & 0x10)) {
        D_global_asm_807FDC98->animSpeedScale = 0.002f;
        camSetSecondTarget(D_global_asm_807F5D10, 0, 0);
        func_boss_80027840(D_boss_80035CC0);
        gCurrentActorPointer->accelY = D_global_asm_807502F4;
        gCurrentActorPointer->terminalSpeedY = D_807502D8;
        func_boss_8002531C();
        D_global_asm_807FDC98->turnAnimScale = 0.01f;
        D_global_asm_807FDC98->shadowScale = 3.0f;
        gCurrentActorPointer->drawDistance = 0x3E8;
        animSetSpeed(gCurrentActorPointer, 1, 0.2f);
        animSetLoopMode(gCurrentActorPointer, 1, 1);
        gCurrentActorPointer->segmentFlags = 0;
        func_boss_8002413C();
        gCurrentActorPointer->speedXZ = 0.0f;
        scriptSetActorRampTarget(gCurrentActorPointer, 0.0f, 0.0f);
        gCurrentActorPointer->state = scriptData[state->scriptPos++];
        gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
        // Anti-tamper check: sum the code words from effectUpdateAndDispatch up to effectNodeSetSubVal; on a mismatch,
        // overwrite the first instruction of camPathCommandDispatch with 0x27BDFF38 (addiu sp,sp,-0xC8).
        {
            u32 checkPtr = (u32)effectUpdateAndDispatch;
            u32 end = (u32)effectNodeSetSubVal;
            s32 checksum = 0;

            while (checkPtr < end) {
                checksum += *(s32 *)checkPtr;
                checkPtr += 4;
            }
            if (0 /* anti-tamper off: code moves */ && checksum != 0x3D6E227F) {
                *(s32 *)camPathCommandDispatch = 0x27BDFF38;
            }
        }
    }
    currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->idleAnimFrame);
    if ((D_global_asm_807FBB70.bossFightPhase == 9) || (D_global_asm_807FBB70.damaged != 0)) {
        tagBarrelSpawnNodeSmokePuffs(gCurrentActorPointer, 0xC, 2.0f);
        gCurrentActorPointer->callbackMask = 0;
        gCurrentActorPointer->collisionMode = 1;
        currentActorClearFlag();
        playActorAnimation(gCurrentActorPointer, 0x262);
        playCutscene(gCurrentActorPointer, 9, 1);
        gCurrentActorPointer->state = BOSS_OP_DEFEATED;
        gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
    } else if (D_global_asm_807FBB70.bossFightPhase == 4) {
        func_boss_8002531C();
        gCurrentActorPointer->state = ARMYDILLO_OP_PHASE_CHANGE;
        gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
        gCurrentActorPointer->callbackMask = 0;
        D_global_asm_80750190 = 1;
        tagBarrelSpawnNodeSmokePuffs(gCurrentActorPointer, 0xC, 2.0f);
        playActorAnimation(gCurrentActorPointer, 0x262);
        state->scriptPos = 0;
        state->phase++;
        scriptData = D_boss_800358B0[(current_map == MAP_JUNGLE_JAPES_BOSS) ? 0 : 1][state->phase];
        playCutscene(gCurrentActorPointer, 4, 1);
    }
    switch (gCurrentActorPointer->state) {
    case ARMYDILLO_OP_INIT_POSE:
        controllerAnimSetStateIfChanged(gCurrentActorPointer, 0x39A, 0.0f, 0.0f);
        scriptSetActorRampTarget(gCurrentActorPointer, 0.0f, 0.0f);
        gCurrentActorPointer->segmentFlags = 3;
        gCurrentActorPointer->state = scriptData[state->scriptPos++];
        gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
        break;
    case ARMYDILLO_OP_FINISH:
        if (currentActorTestClearFlag() != 0) {
            gCurrentActorPointer->state = ENEMY_DEAD;
            func_boss_80028478(0x1A, D_global_asm_807FDCA0->entries[4].x, D_global_asm_807FDCA0->entries[4].y, D_global_asm_807FDCA0->entries[4].z, 0x800, 6);
        }
        break;
    case BOSS_OP_DEFEATED:
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_DEFEAT_BEAM:
            effectSpawnJointBeam(0xD, 0x11, 0x12, 0x16);
            break;
        case ARMYDILLO_DEFEAT_SMOKE:
            if (!(object_timer & 3)) {
                tagBarrelSpawnNodeSmokePuffs(gCurrentActorPointer, ((rand() >> 15) % 32767 % 10) + 0xD, 1.0f);
            }
            if (currentActorTestClearFlag() != 0) {
                func_boss_80024000();
                playActorAnimation(gCurrentActorPointer, 0x263);
                D_global_asm_807FDC90->timer = 0x14;
                gCurrentActorPointer->subState = ARMYDILLO_DEFEAT_DEBRIS;
                gCurrentActorPointer->flags |= 0x800000;
                gCurrentActorPointer->tintR = 0x1E;
                gCurrentActorPointer->tintG = 0x1E;
                gCurrentActorPointer->tintB = 0x1E;
            }
            break;
        case ARMYDILLO_DEFEAT_DEBRIS:
            if (D_global_asm_807FDC90->timer != 0) {
                D_global_asm_807FDC90->timer--;
                func_boss_80024300();
            } else if (currentActorTestClearFlag() != 0) {
                if (gCurrentActorPointer->soundSlots[1] == -1) {
                    sfxPlayActorSound(gCurrentActorPointer, 0x131, 0x3C, 1, 1, 0xFF, 1.0f, 0);
                }
                gCurrentActorPointer->soundTimer = 0;
                gCurrentActorPointer->subState = ARMYDILLO_DEFEAT_SHRINK;
                controllerAnimSetState(gCurrentActorPointer, 0x39A, 0.0f, 30.0f);
                gCurrentActorPointer->moveYaw = 0;
            }
            func_boss_80027770();
            break;
        case ARMYDILLO_DEFEAT_SHRINK:
            gCurrentActorPointer->soundTimer++;
            effectSpawnBoneDebris((rand() >> 15) % 32767 % 7 + 0x1D, 1);
            gCurrentActorPointer->yaw += gCurrentActorPointer->moveYaw;
            if (gCurrentActorPointer->moveYaw + 10 > 500) {
                gCurrentActorPointer->moveYaw = 500;
            } else {
                gCurrentActorPointer->moveYaw += 10;
            }
            actorSetUniformScale(gCurrentActorPointer, gCurrentActorPointer->sub4->scaleX * 0.99);
            gCurrentActorPointer->y += (356.0f - gCurrentActorPointer->y) * 0.03;
            if (gCurrentActorPointer->sub4->scaleY < 0.04) {
                gCurrentActorPointer->subState = ARMYDILLO_DEFEAT_FINISH;
            }
            break;
        case ARMYDILLO_DEFEAT_FINISH:
            sfxStopSlotSound(gCurrentActorPointer, 1);
            gCurrentActorPointer->state = ENEMY_DEAD;
            func_boss_80028478(0x124, gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, mathAngleBetweenPoints2D(D_global_asm_807FDCA0->entries[13].x, D_global_asm_807FDCA0->entries[13].z, gCurrentActorPointer->x, gCurrentActorPointer->z), 5);
            break;
        }
        break;
    case ARMYDILLO_OP_DEPLOY_PIECES_SLOW:
        if (isFlagSet(0x68, 2) != 0) {
            gCurrentActorPointer->state = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
            break;
        }
        /* fallthrough */
    case ARMYDILLO_OP_DEPLOY_CANNONS:
    case ARMYDILLO_OP_DEPLOY_PIECES:
    case ARMYDILLO_OP_DEPLOY_LOWER_PIECE:
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_STEP_ENTRY:
            if ((is_cutscene_active != GAME_MODE_CAM_PATH) || (currentActorTestClearFlag() != 0)) {
                animSetLoopLimit(gCurrentActorPointer, 1, 1);
                pieceAnim->endSfxPlayed = 0;
                gCurrentActorPointer->subState = ARMYDILLO_PIECES_OPEN_ANIM;
                playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x3A, 0xFF, 0x7F, 1, 0x1E, 0.3f, 0);
            }
            break;
        case ARMYDILLO_PIECES_OPEN_ANIM:
            if ((animIsPlaying(gCurrentActorPointer, 1) == 0) && (pieceAnim->endSfxPlayed == 0)) {
                playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x174, 0xC8, 0x7F, 1, 0x1E, 0.3f, 0);
                pieceAnim->endSfxPlayed = 1;
            }
            if ((is_cutscene_active != GAME_MODE_CAM_PATH) || (currentActorTestClearFlag() != 0)) {
                gCurrentActorPointer->subState = ARMYDILLO_PIECES_START;
            }
            break;
        case ARMYDILLO_PIECES_START:
        case ARMYDILLO_PIECES_MOVE:
            if (gCurrentActorPointer->state == ARMYDILLO_OP_DEPLOY_CANNONS) {
                func_boss_80024FA8(state, pieceAnim, scriptData, D_boss_80035984);
            } else if (gCurrentActorPointer->state == ARMYDILLO_OP_DEPLOY_LOWER_PIECE) {
                func_boss_80024FA8(state, pieceAnim, scriptData, D_boss_80035988);
            } else {
                func_boss_80024FA8(state, pieceAnim, scriptData, D_boss_80035980);
            }
            break;
        case ARMYDILLO_PIECES_DONE:
            if ((is_cutscene_active != GAME_MODE_CAM_PATH) || (currentActorTestClearFlag() != 0)) {
                gCurrentActorPointer->state = scriptData[state->scriptPos++];
                gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
            }
            break;
        }
        break;
    case ARMYDILLO_OP_SHED_PIECES:
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_STEP_ENTRY:
            currentActorClearFlag();
            controllerAnimSetStateIfChanged(gCurrentActorPointer, 0x3AF, 0.0f, 4.0f);
            gCurrentActorPointer->subState = ARMYDILLO_SHED_CHARGE;
            /* fallthrough */
        case ARMYDILLO_SHED_CHARGE:
            if (!(object_timer & 7)) {
                effectSpawnJointBeam(0xD, 0x16, 0x17, 0x1C);
            }
            if (currentActorTestClearFlag() != 0) {
                tagBarrelSpawnNodeSmokePuffs(gCurrentActorPointer, 6, 1.0f);
                tagBarrelSpawnNodeSmokePuffs(gCurrentActorPointer, 7, 1.0f);
                playActorAnimation(gCurrentActorPointer, 0x26C);
                func_boss_8002450C(pieceAnim, 0, BOSS_PIECE_FLY_OFF_START);
                func_boss_8002450C(pieceAnim, 1, BOSS_PIECE_FLY_OFF_START);
                playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x22, 0xFF, 0x7F, 1, 0x1E, 0.3f, 0);
                playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x3C, 0xFF, 0x7F, 1, 0x1E, 0.3f, 0);
                gCurrentActorPointer->subState = ARMYDILLO_SHED_FLY;
            }
            break;
        case ARMYDILLO_SHED_FLY:
            func_boss_80024568(pieceAnim, 0, 50.0f, 70.0f, 90.0f);
            if (func_boss_80024568(pieceAnim, 1, 50.0f, 70.0f, 90.0f) != 0) {
                gCurrentActorPointer->state = scriptData[state->scriptPos++];
                gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
            }
            break;
        }
        break;
    case 0x13:
    case 0x1A:
    case 0x1B:
    case ARMYDILLO_OP_ROCKET_RISE:
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_STEP_ENTRY:
            if (pieceAnim->cannonAngA >= -0x3FFF) {
                pieceAnim->cannonAngA -= 0x190;
                if (gCurrentActorPointer->soundSlots[1] == -1) {
                    sfxPlayActorSound(gCurrentActorPointer, 0x1F0, 1, 1, 1, 0xFF, 1.0f, 0);
                }
            } else {
                if (gCurrentActorPointer->state == ARMYDILLO_OP_ROCKET_RISE) {
                    playActorAnimation(gCurrentActorPointer, 0x268);
                }
                sfxStopSlotSound(gCurrentActorPointer, 1);
                gCurrentActorPointer->subState = ARMYDILLO_ROCKET_LIFTOFF;
                D_global_asm_807FDC90->riseSpeed = 0;
                gCurrentActorPointer->speedXZ = 0.0f;
            }
            pieceAnim->cannonAngB = pieceAnim->cannonAngA;
            func_boss_80024524(2, pieceAnim->cannonAngA);
            func_boss_80024524(3, pieceAnim->cannonAngB);
            break;
        case ARMYDILLO_ROCKET_LIFTOFF:
            D_global_asm_807FDC90->riseSpeed += (gCurrentActorPointer->state == ARMYDILLO_OP_ROCKET_RISE) ? 10 : 4;
            if (D_global_asm_807FDC90->riseSpeed > 300) {
                D_global_asm_807FDC90->riseSpeed = 300;
            }
            gCurrentActorPointer->speedY = D_global_asm_807FDC90->riseSpeed;
            func_boss_800253AC();
            playSfx = 1;
            actorMoveWithinZone(0x45, 510.0f, 480.0f, 0x292, 0.0f);
            if (gCurrentActorPointer->distToFloor > 30.0f) {
                gCurrentActorPointer->speedXZ = 100.0f;
            }
            if (gCurrentActorPointer->distToFloor > 150.0f) {
                gCurrentActorPointer->subState = ARMYDILLO_ROCKET_HOVER;
            }
            break;
        case ARMYDILLO_ROCKET_HOVER:
            actorMoveWithinZone(0x45, 510.0f, 480.0f, 0x292, 0.0f);
            if (object_timer & 8) {
                func_boss_800253AC();
                playSfx = 1;
                gCurrentActorPointer->speedY = 100.0f;
            }
            if ((is_cutscene_active != GAME_MODE_CAM_PATH) || (currentActorTestClearFlag() != 0)) {
                if (gCurrentActorPointer->state == ARMYDILLO_OP_ROCKET_RISE) {
                    gCurrentActorPointer->state = scriptData[state->scriptPos++];
                    gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
                } else {
                    gCurrentActorPointer->subState = ARMYDILLO_ROCKET_DROP;
                }
            }
            break;
        case ARMYDILLO_ROCKET_DROP:
            actorMoveWithinZone(0x45, 510.0f, 480.0f, 0x292, 0.0f);
            if (gCurrentActorPointer->contactFlags & 1) {
                projectileSpawnWithShockwave(0xB8, 0.14f, 0x64, 0xFF, 0x96, 7, 1.04f, 40.0f, 8.0f, 600.0f);
                playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x221, 0xC8, 0x7F, 1, 0, 0.3f, 0);
                controllerAnimSetStateIfChanged(gLastSpawnedActor, 0x4F9, 0.0f, 0.0f);
                scriptSetActorRampTarget(gLastSpawnedActor, 0.5f, 0.0f);
                playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x24A, 0xFF, 0x7F, 1, 0x1E, 0.3f, 0);
                playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x36, 0xFF, 0x7F, 1, 0x1E, 0.3f, 0);
                gCurrentActorPointer->subState = ARMYDILLO_ROCKET_LANDED;
                D_global_asm_807FDC90->timer = 0x3C;
            }
            break;
        case ARMYDILLO_ROCKET_LANDED:
            if ((D_global_asm_807FDC90->timer == 0x28) || (D_global_asm_807FDC90->timer == 0x32)) {
                playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x1C1, 0xB4, 0x7F, 1, 0x1E, 0.3f, 0);
            }
            if (D_global_asm_807FDC90->timer != 0) {
                D_global_asm_807FDC90->timer--;
            } else {
                gCurrentActorPointer->state = scriptData[state->scriptPos++];
                gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
            }
            break;
        }
        break;
    case ARMYDILLO_OP_STOW_CANNONS:
        {
            s32 pad;
            pieceAnim->cannonAngA = -pieceAnim->cannonAngA * 0.1 + pieceAnim->cannonAngA;
            pieceAnim->cannonAngB = -pieceAnim->cannonAngB * 0.1 + pieceAnim->cannonAngB;
            func_boss_80024524(3, pieceAnim->cannonAngB);
            func_boss_80024524(2, pieceAnim->cannonAngA);
        }
        /* fallthrough */
    case ARMYDILLO_OP_STOW_PIECES:
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_STEP_ENTRY:
            animSetLoopLimit(gCurrentActorPointer, 1, 1);
            gCurrentActorPointer->subState = ARMYDILLO_PIECES_START;
            playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x3A, 0xFF, 0x7F, 1, 0x1E, 0.3f, 0);
            break;
        case ARMYDILLO_PIECES_START:
        case ARMYDILLO_PIECES_MOVE:
            func_boss_800251A0(state, pieceAnim, scriptData, (gCurrentActorPointer->state == ARMYDILLO_OP_STOW_PIECES) ? D_boss_80035980 : D_boss_80035984);
            break;
        case ARMYDILLO_PIECES_DONE:
            gCurrentActorPointer->state = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
            break;
        }
        break;
    case 0x2A:
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_STEP_ENTRY:
            playActorAnimation(gCurrentActorPointer, 0x257);
            gCurrentActorPointer->subState = ARMYDILLO_ANIM_PLAYING;
            break;
        case ARMYDILLO_ANIM_DONE:
            gCurrentActorPointer->state = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
            break;
        }
        break;
    case ARMYDILLO_OP_SLAM:
    case ARMYDILLO_OP_CHARGE_SLAM:
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_STEP_ENTRY:
            playActorAnimation(gCurrentActorPointer, (gCurrentActorPointer->state == ARMYDILLO_OP_CHARGE_SLAM) ? 0x258 : 0x259);
            gCurrentActorPointer->subState = ARMYDILLO_SLAM_APPROACH;
            /* fallthrough */
        case ARMYDILLO_SLAM_APPROACH:
            actorMoveWithinZone(0x45, D_global_asm_807FDC94->x, D_global_asm_807FDC94->z, (gCurrentActorPointer->state == ARMYDILLO_OP_CHARGE_SLAM) ? 0x210 : 0x212, 0.0f);
            break;
        case ARMYDILLO_SLAM_TURN:
            actorMoveWithinZone(0x45, D_global_asm_807FDC94->x, D_global_asm_807FDC94->z, 0x212, 0.0f);
            break;
        case ARMYDILLO_SLAM_IMPACT:
            if (gCurrentActorPointer->state == ARMYDILLO_OP_SLAM) {
                waterRippleStart(gCurrentActorPointer->x, gCurrentActorPointer->z, 20.0f, 2.0f, 8.0f, 400.0f);
            }
            camStartShake(D_global_asm_807F5D10, 5, 0x14);
            break;
        case ARMYDILLO_SLAM_DONE:
            gCurrentActorPointer->speedXZ = 0.0f;
            gCurrentActorPointer->state = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
            break;
        }
        break;
    case ARMYDILLO_OP_HOVER_FIRE:
        actorMoveWithinZone(0x45, 510.0f, 480.0f, 0x292, 0.0f);
        if (object_timer & 8) {
            func_boss_800253AC();
            playSfx = 1;
            gCurrentActorPointer->speedY = 100.0f;
        }
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_STEP_ENTRY:
            state->byteVars[0] = scriptData[state->scriptPos++];
            state->byteVars[1] = state->byteVars[0];
            gCurrentActorPointer->subState = ARMYDILLO_HOVER_FIRE_WINDUP;
            playActorAnimation(gCurrentActorPointer, 0x269);
            break;
        case ARMYDILLO_HOVER_FIRE_SHOOT:
            projectileGetTargetCoords(gCurrentActorPointer, 5);
            projectileSpawnNodeEntry(0x1E, 5, 1.2f, gCurrentActorPointer->yaw, 600.0f, 300.0f, gCurrentActorPointer);
            playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0xF6, 0xFF, 0x7F, 1, 0x1E, 0.3f, 0);
            effectSpawnBoneWhite(gCurrentActorPointer, 5, 2.0f, 0.0f, 0.0f, 0.0f, -0x50);
            if (state->byteVars[1] != 0) {
                state->byteVars[1]--;
                gCurrentActorPointer->subState = ARMYDILLO_HOVER_FIRE_WINDUP;
            } else {
                playActorAnimation(gCurrentActorPointer, 0);
                controllerAnimSetStateIfChanged(gCurrentActorPointer, 0x3A8, 0.0f, 10.0f);
                gCurrentActorPointer->subState = ARMYDILLO_HOVER_FIRE_PAUSE;
                D_global_asm_807FDC90->timer = 0x1E;
            }
            break;
        case ARMYDILLO_HOVER_FIRE_PAUSE:
            if (D_global_asm_807FDC90->timer != 0) {
                D_global_asm_807FDC90->timer--;
            } else {
                gCurrentActorPointer->subState = ARMYDILLO_HOVER_FIRE_RAIN;
            }
            break;
        case ARMYDILLO_HOVER_FIRE_RAIN:
            projectileSetTargetCoords((rand() >> 15) % 20 + D_global_asm_807FDC94->x, D_global_asm_807FDC94->y + 400.0f, (rand() >> 15) % 20 + D_global_asm_807FDC94->z);
            projectileAimAndSpawn(0x1E, 0xA, 1.2f, D_global_asm_807FDC94->x, D_global_asm_807FDC94->y, D_global_asm_807FDC94->z, 600.0f, gCurrentActorPointer);
            D_global_asm_807FDC90->timer = 0x14;
            gCurrentActorPointer->subState = ARMYDILLO_HOVER_FIRE_RAIN_WAIT;
            /* fallthrough */
        case ARMYDILLO_HOVER_FIRE_RAIN_WAIT:
            if (D_global_asm_807FDC90->timer == 0xF) {
                playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0xF4, 0xFF, 0x7F, 1, 0x1E, 0.3f, 0);
            }
            if (D_global_asm_807FDC90->timer != 0) {
                D_global_asm_807FDC90->timer--;
            } else {
                state->byteVars[0]--;
                if (state->byteVars[0] != 0) {
                    gCurrentActorPointer->subState = ARMYDILLO_HOVER_FIRE_RAIN;
                } else {
                    gCurrentActorPointer->state = scriptData[state->scriptPos++];
                    gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
                }
            }
            break;
        }
        break;
    case ARMYDILLO_OP_CANNON_FIRE:
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_STEP_ENTRY:
            state->flags |= 1;
            state->byteVars[0] = scriptData[state->scriptPos++];
            state->byteVars[1] = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = ARMYDILLO_CANNON_SHOT_START;
            /* fallthrough */
        case ARMYDILLO_CANNON_SHOT_START:
            D_global_asm_807FDC90->timer = state->byteVars[1];
            if (!(state->flags & 1) && (state->phase != 0)) {
                D_global_asm_807FDC90->timer = 0;
                state->byteVars[0]++;
            }
            gCurrentActorPointer->subState = ARMYDILLO_CANNON_AIM;
            /* fallthrough */
        case ARMYDILLO_CANNON_AIM:
            if (D_global_asm_807FDC90->timer != 0) {
                func_boss_80024EAC();
                D_global_asm_807FDC90->timer--;
            } else {
                playActorAnimation(gCurrentActorPointer, (cannonBone == 1) ? 0x25D : 0x25E);
                gCurrentActorPointer->subState = ARMYDILLO_CANNON_WINDUP;
            }
            break;
        case ARMYDILLO_CANNON_FIRE:
            projectileGetTargetCoords(gCurrentActorPointer, cannonBone);
            projectileClampAngleAndSpawn(gCurrentActorPointer->yaw, 0x320, 0x1E, 1, 0.7f, D_global_asm_807FDC94->x, D_global_asm_807FDC94->y + 5.0f, D_global_asm_807FDC94->z, state->phase * 0x50 + 0x1F4, gCurrentActorPointer);
            playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x18, 0xFF, 0x7F, 1, 0x1E, 0.3f, 0);
            effectSpawnBoneWhite(gCurrentActorPointer, cannonBone, 2.0f, 0.0f, 0.0f, 0.0f, -0x50);
            state->flags ^= 1;
            gCurrentActorPointer->subState = ARMYDILLO_CANNON_RECOVER;
            break;
        case ARMYDILLO_CANNON_SHOT_END:
            if (state->byteVars[0] != 0) {
                state->byteVars[0]--;
                gCurrentActorPointer->subState = ARMYDILLO_CANNON_SHOT_START;
                break;
            }
            gCurrentActorPointer->state = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
            break;
        }
        break;
    case ARMYDILLO_OP_SHOW_CANNONS:
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_STEP_ENTRY:
            gCurrentActorPointer->callbackMask = -1;
            func_boss_80025364();
            D_global_asm_807FDC90->timer = scriptData[state->scriptPos++];
            if (camIsCutsceneActive() != 0) {
                playActorAnimation(gCurrentActorPointer, 0x267);
            } else {
                playActorAnimation(gCurrentActorPointer, 0x261);
            }
            gCurrentActorPointer->subState = ARMYDILLO_SHOW_CANNONS_HOLD;
            /* fallthrough */
        case ARMYDILLO_SHOW_CANNONS_HOLD:
            if (D_global_asm_807FDC90->timer != 0) {
                D_global_asm_807FDC90->timer--;
                break;
            }
            func_boss_8002531C();
            gCurrentActorPointer->state = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
            break;
        }
        break;
    case ARMYDILLO_OP_PHASE_CHANGE:
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_STEP_ENTRY:
            currentActorClearFlag();
            actorMoveWithinZone(0x4D, 0.0f, 0.0f, 0x12, 0.0f);
            break;
        case ARMYDILLO_PHASE_CHANGE_BEAM:
            actorMoveWithinZone(0x4D, 0.0f, 0.0f, 0x12, 0.0f);
            effectSpawnJointBeam(0xD, 0x16, 0x17, 0x1C);
            break;
        case ARMYDILLO_PHASE_CHANGE_DOUBLE_BEAM:
            if (currentActorTestClearFlag() != 0) {
                playActorAnimation(gCurrentActorPointer, 0x263);
                gCurrentActorPointer->subState = ARMYDILLO_PHASE_CHANGE_FLASH;
            }
            effectSpawnJointBeam(0xD, 0x16, 0x17, 0x1C);
            effectSpawnJointBeam(9, 0xB, 0xC, 0xC);
            break;
        case ARMYDILLO_PHASE_CHANGE_FLASH:
            effectSpawnBoneWhite(gCurrentActorPointer, ((rand() >> 15) % 32767 % 20) + 9, 2.0f, 0.0f, 0.0f, 0.0f, -0x50);
            if (currentActorTestClearFlag() != 0) {
                gCurrentActorPointer->callbackMask = -1;
                gCurrentActorPointer->state = scriptData[state->scriptPos++];
                gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
                D_global_asm_80750190 = 0;
            }
            break;
        }
        break;
    case ARMYDILLO_OP_FLY_PATH:
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_STEP_ENTRY:
            func_boss_80027840(D_boss_80035CB8);
            gCurrentActorPointer->subState = ARMYDILLO_FLIGHT_FLY;
            /* fallthrough */
        case ARMYDILLO_FLIGHT_FLY:
            actorMoveWithinZone(0x42, D_global_asm_807FDC90->targetX, D_global_asm_807FDC90->targetZ, 0x290, 0.0f);
            if (object_timer & 8) {
                func_boss_800253AC();
                playSfx = 1;
                gCurrentActorPointer->speedY = 100.0f;
            }
            if (patrolPathStep(gCurrentActorPointer->state, 0) != 0) {
                gCurrentActorPointer->subState = ARMYDILLO_FLIGHT_DONE;
            }
            break;
        case ARMYDILLO_FLIGHT_DONE:
            gCurrentActorPointer->state = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
            break;
        }
        break;
    case 0x43:
    case 0x44:
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_STEP_ENTRY:
            playActorAnimation(gCurrentActorPointer, (gCurrentActorPointer->state == 0x44) ? 0x25C : 0x25B);
            gCurrentActorPointer->subState = ARMYDILLO_ANIM_PLAYING;
            break;
        case ARMYDILLO_ANIM_DONE:
            if (gCurrentActorPointer->state == 0x44) {
                waterRippleStart(gCurrentActorPointer->x, gCurrentActorPointer->z, 20.0f, 2.0f, 8.0f, 400.0f);
                playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x36, 0xFF, 0x7F, 1, 0x1E, 0.3f, 0);
            }
            gCurrentActorPointer->state = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
            break;
        }
        break;
    case ARMYDILLO_OP_LEAP_FIRE:
        switch (gCurrentActorPointer->subState) {
        case ARMYDILLO_LEAP_FIRE_LANDED:
        case ARMYDILLO_LEAP_FIRE_FIRED:
            break;
        case ARMYDILLO_STEP_ENTRY:
            playActorAnimation(gCurrentActorPointer, 0x26A);
            gCurrentActorPointer->subState = ARMYDILLO_LEAP_FIRE_LEAP;
            /* fallthrough */
        case ARMYDILLO_LEAP_FIRE_LEAP:
            actorMoveWithinZone(0x45, D_global_asm_807FDC94->x, D_global_asm_807FDC94->z, 0x292, 0.0f);
            if (gCurrentActorPointer->contactFlags & 1) {
                playActorAnimation(gCurrentActorPointer, 0x26B);
                gCurrentActorPointer->subState = ARMYDILLO_LEAP_FIRE_LANDED;
            }
            break;
        case ARMYDILLO_LEAP_FIRE_SHOOT:
            projectileGetTargetCoords(gCurrentActorPointer, 5);
            projectileAimAndSpawn(0x59, 1, 1.5f, gPlayerPointer->x, gPlayerPointer->y + 2.0f, gPlayerPointer->z, 300.0f, gCurrentActorPointer);
            playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x128, 0xFF, 0x7F, 1, 0x1E, 0.3f, 0);
            playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x188, 0xFF, 0x7F, 1, 0x1E, 0.3f, 0);
            gCurrentActorPointer->subState = ARMYDILLO_LEAP_FIRE_FIRED;
            break;
        default:
            gCurrentActorPointer->state = scriptData[state->scriptPos++];
            gCurrentActorPointer->subState = ARMYDILLO_STEP_ENTRY;
            break;
        }
        break;
    case BOSS_OP_CHASE:
    case BOSS_OP_PATROL:
        if (gCurrentActorPointer->sub4->model->animId != 0x39A) {
            playActorAnimation(gCurrentActorPointer, 0x256);
        }
        /* fallthrough */
    default:
        func_boss_80027BA8(scriptData, 0x10, 0.0f);
        break;
    }
    if (playSfx != 0) {
        if ((gCurrentActorPointer->soundSlots[1] != -1) && (D_global_asm_80770710[D_global_asm_80770628[gCurrentActorPointer->soundSlots[1]]] != 0x114)) {
            sfxStopSlotSound(gCurrentActorPointer, 1);
        }
        if (gCurrentActorPointer->soundSlots[1] == -1) {
            sfxPlayActorSound(gCurrentActorPointer, 0x114, 1, 1, 1, 0xFF, 0.5f, 0);
        }
    } else if ((gCurrentActorPointer->soundSlots[1] != -1) && (D_global_asm_80770710[D_global_asm_80770628[gCurrentActorPointer->soundSlots[1]]] == 0x114)) {
        sfxStopSlotSound(gCurrentActorPointer, 1);
    }
    behaviourUpdateShadowAlpha();
    renderActor(gCurrentActorPointer, 0);
}
void func_boss_80027770(void);
extern const u8 D_80035C00[18];
extern const u8 D_80035C14[19];
extern const u8 D_80035C28[19];
extern const u8 D_80035C3C[6];
extern const u8 D_80035C44[21];
extern const u8 D_80035C5C[26];
extern const u8 D_80035C78[25];
extern const u8 D_80035C94[34];
extern const u8 D_boss_80035CB8[6];
extern const u8 D_boss_80035CC0[5];

#endif
