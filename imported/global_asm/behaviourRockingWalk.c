// behaviourRockingWalk: C from the decomp_dk64 repo (its src/global/BDEE0_armadillo_fairy.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_behaviourRockingWalk
#include "common.h"
#include "sched.h"
#include "actor.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17800_matrix_rotation.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/AA960_pickup_drops.h"
#include "proto/global/B1F60_enemy_patrol.h"
#include "proto/global/BDEE0_armadillo_fairy.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"

enum FairyWanderState {
    FAIRY_WANDER_AWAIT_COMMAND = 0,
    FAIRY_WANDER_INTRO = 1,
    FAIRY_WANDER_SPAWN_FIRST = 2,
    FAIRY_WANDER_AWAIT_FIRST = 3,
    FAIRY_WANDER_SPAWN_PAIR = 4,
    FAIRY_WANDER_AWAIT_PAIR = 5,
    FAIRY_WANDER_SPAWN_SECOND_PAIR = 6,
    FAIRY_WANDER_AWAIT_SECOND_PAIR = 7,
    FAIRY_WANDER_SPAWN_FOLLOWERS = 8,
    FAIRY_WANDER_FADE_OUT = 9,
    FAIRY_WANDER_FADE_IN = 10
};


enum FairyWanderIntroStep {
    FAIRY_WANDER_INTRO_COUNTDOWN = 0,
    FAIRY_WANDER_INTRO_SPARKLE = 2,
    FAIRY_WANDER_INTRO_END = 3
};


enum FairyScaleChaseStep {
    FAIRY_SCALE_STEP_INTRO = 0,
    FAIRY_SCALE_STEP_FOLLOW = 1,
    FAIRY_SCALE_STEP_HOLD = 2
};


enum ArmadilloPatrolState {
    ARMADILLO_PATROL_ROLL_STOP = 24
};


enum ToppleStep {
    TOPPLE_STEP_WOBBLE = 0,
    TOPPLE_STEP_FALL = 1,
    TOPPLE_STEP_DOWN = 2
};


enum PuffParticleMotion {
    PUFF_MOTION_RISE = 0,
    PUFF_MOTION_SINK = 1
};


enum ArmadilloStopStep {
    ARMADILLO_STOP_SPIN = 0,
    ARMADILLO_STOP_PAUSE = 1
};


extern Actor *gCurrentActorPointer;

extern Actor *gPlayerPointer;


// Actor view whose second component (0x178) is an s16 block: [0] roll phase (behaviourArmadilloPatrol counts it
// down as a timer), [1] side, [3]/[4] x/z saved on entering state 0x15 (behaviourArmadilloPatrol,
// behaviourAttachToZoneOccupant, behaviourArmadilloMoveTowardTarget).
typedef struct ArmadilloActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ s16 *rollState;
} ArmadilloActor;
#define ARMADILLO_ACTOR ((ArmadilloActor *)gCurrentActorPointer)

extern s16 D_global_asm_80770628[];

extern f32 D_global_asm_80770B68[];

extern f32 D_global_asm_80770BC0[];


// The fairy cutscene's spawn order: entry i (counted down from 10) is the spawn-node id - 0x22 of the i-th child.
typedef struct FairySpawnOrder {
    u8 nodeOffset[11];
} FairySpawnOrder;
extern u8 D_80750620[8];
extern u8 sAttachAlignTargetNodes[16];
extern FairySpawnOrder gFairySpawnOrder;
void behaviourArmadilloPatrol(void);
void behaviourArmadilloUpdateMatrix(void);


extern void *D_global_asm_8074E880[];
void actorSpawnRandomParticleNearActor(u8 particleType, s8 yOffset);
s32 actorBuildNodeAlignedMatrix(u8 nodeLookupIdx, u8 yOffset, f32 x, f32 y, f32 z);
void behaviourArmadilloInitRollState(void);


extern PlayerStruct *character_change_array;


extern EffectGridAsset D_global_asm_8071FB34;
s32 behaviourAttachToZoneOccupant(u8 yOffset, s16 animId);
void behaviourArmadilloMoveTowardTarget(f32 speedMultiplier);
void behaviourArmadilloStepPatrol(void);


// Second component (0x178) of the rocking idle (behaviourRockingWalk): the s16 block ArmadilloActor.rollState indexes.
typedef struct RockTiltState {
    /* 0x0 */ s16 rollPhase;
    /* 0x2 */ s16 side;
    /* 0x4 */ u16 tilt;
} RockTiltState;


// Actor view whose second component is a RockTiltState (behaviourRockingWalk).
typedef struct RockingActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ RockTiltState *rock;
} RockingActor;
#define ROCKING_ACTOR ((RockingActor *)gCurrentActorPointer)

void behaviourRockingWalk(u8 sideOffset, u8 rollAmount, u8 pivotZ)
{
    RockTiltState *rock;
    f32 modelMtx[4][4];
    f32 rotMtx[4][4];
    s16 sgn;
    s32 dir = 0;
    f32 stepDist;
    s16 yawOffset;

    rock = ROCKING_ACTOR->rock;
    if (D_global_asm_807FDC9C->attachNode && behaviourAttachToZoneOccupant(0x64, 0)) {
        return;
    }
    if ((D_global_asm_807FBB70.bossFightPhase == 9 || D_global_asm_807FBB70.damaged != 0) && gCurrentActorPointer->state != ENEMY_DYING) {
        playSoundAtActorPosition(gCurrentActorPointer, 0x1CA, 0xFF, 0x7F, 0x32);
        behaviourCalculateDamageForce(D_global_asm_807FBB70.targetActor, 0);
        D_global_asm_807FDC90->timer = 0xA6;
        rock->tilt = 0x32;
    }
    behaviourArmadilloMoveTowardTarget(gCurrentActorPointer->speedXZ * 5.0f);
    switch (gCurrentActorPointer->state) {
    case ENEMY_LURK:
        rock->rollPhase = rock->rollPhase + (-rock->rollPhase) * 0.3;
        break;
    case ENEMY_DYING:
        actorMoveWithinZone(ENEMY_DYING, 0.0f, 0.0f, 0x12, 0.0f);
        if (gCurrentActorPointer->subState == TOPPLE_STEP_WOBBLE) {
            D_global_asm_807FDC90->timer += rock->tilt;
            if (D_global_asm_807FDC90->timer == 0x196 || D_global_asm_807FDC90->timer == 0x244 || D_global_asm_807FDC90->timer == 0x307 || D_global_asm_807FDC90->timer == 0x3B1 || D_global_asm_807FDC90->timer == 0x45C || D_global_asm_807FDC90->timer == 0x508) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x17D, 0x9B, rock->tilt + 0x5A, 0);
            }
            rock->tilt--;
            if (rock->tilt < 2) {
                gCurrentActorPointer->subState++;
                rock->tilt = 0;
                D_global_asm_807FDC90->scale = 0.0f;
            }
        }
        break;
    }
    if (rock->rollPhase >= 0x801) {
        stepDist = sqrtf((1.0 - cosApprox(0.7853982f)) * (2 * (f32)(sideOffset * 2) * (sideOffset * 2)));
        if (rock->side) {
            dir = 1;
        } else {
            dir = -1;
        }
        rock->rollPhase -= 0x800;
        rock->side ^= 1;
        yawOffset = dir << 8;
        gCurrentActorPointer->x += gCurrentActorPointer->sub4->scaleY * stepDist * mathSinF(gCurrentActorPointer->yaw + yawOffset);
        gCurrentActorPointer->z += gCurrentActorPointer->sub4->scaleY * stepDist * mathCosF(gCurrentActorPointer->yaw + yawOffset);
        playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x1B1, 0xFF, 0x7F, 0xA, 0x3C, 0.3f, 0);
    }
    behaviourArmadilloStepPatrol();
    if (rock->side) {
        sgn = -1;
    } else {
        sgn = 1;
    }
    guTranslateF(modelMtx, sgn * sideOffset, 0.0f, 0.0f);
    matrixMakeRotationZ(rotMtx, mathSinF(rock->rollPhase) * (sgn * rollAmount));
    guMtxCatF(modelMtx, rotMtx, modelMtx);
    if (gCurrentActorPointer->state == ENEMY_DYING) {
        matrixMakeRotationY(rotMtx, sgn * D_global_asm_807FDC90->timer);
    } else {
        matrixMakeRotationY(rotMtx, mathSinF(rock->rollPhase - 0x400) * (-sgn * 0x2D));
    }
    guMtxCatF(modelMtx, rotMtx, modelMtx);
    if (gCurrentActorPointer->state == ENEMY_DYING) {
        switch (gCurrentActorPointer->subState) {
        case TOPPLE_STEP_FALL:
            D_global_asm_807FDC90->timer = mathAngleEaseToward((D_global_asm_807FDC90->timer << 12) / 0x168, 0, 3.0f) * 0x168 / 4096;
            rock->rollPhase = rock->rollPhase + (-rock->rollPhase) * 0.3;
            guTranslateF(rotMtx, 0.0f, 0.0f, -pivotZ);
            guMtxCatF(modelMtx, rotMtx, modelMtx);
            matrixMakeRotationX(rotMtx, rock->tilt);
            guMtxCatF(modelMtx, rotMtx, modelMtx);
            guTranslateF(rotMtx, 0.0f, 0.0f, pivotZ);
            D_global_asm_807FDC90->scale += 2.0f;
            rock->tilt = rock->tilt + D_global_asm_807FDC90->scale;
            if (rock->tilt >= 0x5B) {
                rock->tilt = 0x5A;
                if (D_global_asm_807FDC90->scale < 3.0f) {
                    gCurrentActorPointer->subState++;
                } else {
                    playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x1B1, D_global_asm_807FDC90->scale * 255.0f / 20.0f, D_global_asm_807FDC90->scale + 100.0f, 0, 0x3C, 0.3f, 0);
                    D_global_asm_807FDC90->scale = -(D_global_asm_807FDC90->scale * 0.5);
                }
            }
            break;
        case TOPPLE_STEP_DOWN:
            guTranslateF(rotMtx, 0.0f, 0.0f, -pivotZ);
            guMtxCatF(modelMtx, rotMtx, modelMtx);
            matrixMakeRotationX(rotMtx, 90.0f);
            guMtxCatF(modelMtx, rotMtx, modelMtx);
            guTranslateF(rotMtx, 0.0f, 0.0f, pivotZ);
            break;
        }
        guMtxCatF(modelMtx, rotMtx, modelMtx);
    }
    guTranslateF(rotMtx, -sgn * sideOffset, 0.0f, 0.0f);
    guMtxCatF(modelMtx, rotMtx, gCurrentActorPointer->modelMtx);
    renderActor(gCurrentActorPointer, 1);
}
void behaviourFairyUpdate(void);
void behaviourFairyInitPlayerScale(void);


extern Actor *gLastSpawnedActor;
s32 actorSpawnJitteredChild(u8 nodeId, s16 speed, s16 speedY, Actor *target);
void behaviourFairyPlaySound(void);


extern PlayerState *extra_player_info_pointer;

extern s32 D_global_asm_807FBB68;
void behaviourFairyWanderUpdate(void);
void behaviourFairyIdle1(void);
void behaviourFairyIdle2(void);
void behaviourFairyIdle3(void);
void behaviourFairyIdle4(void);

#endif
