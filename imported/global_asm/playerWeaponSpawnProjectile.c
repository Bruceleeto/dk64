// playerWeaponSpawnProjectile: C from the decomp_dk64 repo (its src/global/F56F0_player_weapon.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_playerWeaponSpawnProjectile
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/8F050_actor_config.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/E4090_player_input.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F9450_grid_nodes.h"
extern struct WaypointNode;

extern Actor *gCurrentActorPointer;

extern Actor *gLastSpawnedActor;

extern Actor *gCurrentPlayer;

extern PlayerStruct *character_change_array;

extern u8 cc_number_of_players;

extern u8 cc_player_index;

extern PlayerState *extra_player_info_pointer;

extern s16 D_global_asm_807FD584;

extern s32 current_map;
extern s8 gDiddyChainAnimWeights[0x130];
extern u16 gWeaponRecoilAnglesDual[8];
extern u16 gWeaponRecoilAnglesBone4[4];
extern u16 gWeaponRecoilAnglesBone1[4];
extern u16 gWeaponRecoilAnglesBone1XY[6];
extern f32 D_global_asm_80752F4C;
extern s16 D_80752F50[8];
extern f32 D_80752F60[7];
extern f32 gKongCeilingMaxHeights[7];
extern f32 gKongCeilingMinHeights[7];
extern f32 gKongSmallCeilingMaxHeights[7];
extern f32 gKongSmallCeilingMinHeights[7];
extern f32 gKongGiantCeilingMaxHeights[7];
extern f32 gKongGiantCeilingMinHeights[7];
extern f32 D_global_asm_80753024[7];
extern f32 D_global_asm_80753040[7];
extern f32 D_global_asm_8075305C[7];
extern f32 D_global_asm_80753078[7];
extern f32 gKongSwimStrokeMaxSpeeds[7];
extern s16 D_global_asm_807530B0[8];
extern s16 D_807530C0[8];
extern s16 D_global_asm_807530D0[8];
extern s16 D_global_asm_807530E0[8];
extern f32 D_global_asm_807530F0[7];
extern f32 D_global_asm_8075310C[7];
extern f32 D_global_asm_80753128[7];
extern f32 D_global_asm_80753144[7];
extern s16 D_global_asm_80753160[8];
extern f32 gKongStopSpeeds[7];
extern f32 D_global_asm_8075318C[7];
extern f32 gKongHighTierExitSpeeds[7];
extern f32 gKongMaxTierEnterSpeeds[7];
extern f32 gKongMaxTierExitSpeeds[7];
extern f32 D_global_asm_807531FC[7];
extern f32 gKongSprintSpeeds[7];
extern f32 gKongAirAccel[7];
extern f32 D_global_asm_80753250[7];
extern s16 gKongTurnRate[8];
extern f32 gKongSkidTurnDecelRates[7];
extern s16 gKongSkidTurnRates[8];
extern s16 gKongPickupApproachRadius[8];
extern f32 gKongCarryStopSpeeds[7];
extern f32 gKongCarryTargetSpeed[7];
extern f32 gKongCarryAirAccel[7];
extern f32 gKongCarryDecelRate[7];
extern s16 gKongCarryTurnRate[8];
extern f32 gKongGunDrawnTargetSpeed[7];
extern s16 gKongCrouchTurnRate[8];
extern f32 gKongHoldReleaseSpeeds[7];
extern f32 gKongHoldReleaseDecels[7];
extern f32 gKongHoldPutDownOffsets[7];
extern f32 gKongHoldPutDownAngles[7];
extern f32 gKongHoldThrowOffsets[7];
extern f32 gKongHoldThrowAngles[7];
extern f32 gKongThrowLaunchSpeedXZ[7];
extern f32 gKongThrowLaunchSpeedY[7];
extern s16 D_global_asm_80753444[8];
extern f32 gKongUnderwaterRampTargetSpeed[7];
extern f32 gKongUnderwaterRampAirAccel[7];
extern f32 gKongUnderwaterRampDecelRate[7];
extern s16 gKongUnderwaterRampTurnRate[8];
extern f32 gKongUnderwaterPaddleDecelRate[7];
extern s16 gKongUnderwaterPaddleTurnRate[8];
extern f32 gKongArcContactTargetSpeed[7];
extern f32 gKongArcContactAirAccel[7];
extern s16 gKongArcContactTurnRate[8];
extern f32 gKongSlideBounceSpeeds[7];
extern s16 gKongChargeStopDecelRates[8];
extern s16 gKongRunAttackStopDecelRates[8];
extern s16 gKongSteepSlideLaunchSpeeds[8];
extern f32 gKongAccelY[7];
extern f32 gKongJumpReleaseAccelY[7];
extern f32 gKongJumpAccelY[7];
extern f32 D_global_asm_807535CC[7];
extern f32 gKongTerminalSpeedY[7];
extern f32 gKongAirJumpVelocity[7];
extern f32 gKongFlapGlideTargetSpeed[7];
extern f32 gKongFlapGlideAccelY[7];
extern f32 gKongFlapGlideFallAccelY[7];
extern f32 gKongHoverStartSpeedY[7];
extern f32 gKongHoverStartAccelY[7];
extern f32 gKongHoverLaunchVelocityY[7];
extern f32 gKongHoverTargetSpeeds[7];
extern f32 gKongLightGravity[7];
extern f32 gKongHoverFallAccelY[7];
extern f32 gKongCrouchHighJumpVelocityY[7];
extern f32 gKongCrouchHighJumpAccelY[7];
extern f32 gKongCrouchJumpFallAccelY[7];
extern f32 gKongCrouchLeapSpeeds[7];
extern f32 gKongCrouchLeapVelocityY[7];
extern f32 gKongCrouchLeapAccelY[7];
extern f32 gKongDiveLandDecelRates[7];
extern f32 gKongRideJumpVelocityY[7];
extern s16 gKongSlideLaunchGravityDelays[8];
extern s16 D_global_asm_8075380C[8];
extern s16 D_global_asm_8075381C[8];
extern s16 D_global_asm_8075382C[8];
extern s16 gKongSlideLaunchSpeedSteps[8];
extern s16 gKongSlideLaunchSpeedMax[8];
extern s16 D_global_asm_8075385C[8];
extern s16 D_global_asm_8075386C[8];
extern s16 gKongNormalSwimExitDepths[8];
extern s16 D_global_asm_8075388C[8];
extern f32 D_global_asm_8075389C[7];
extern s16 gKongSwimExitDepths[8];
extern s16 D_global_asm_807538C8[8];
extern s16 D_global_asm_807538D8[8];
extern s16 D_global_asm_807538E8[8];
extern s16 D_global_asm_807538F8[8];
extern f32 gKongWaterJumpVelocityY[7];
extern f32 gKongWaterJumpAirAccel[7];
extern f32 gKongWaterJumpDecelRates[7];
extern s16 gKongSurfaceSwimThrustFrames[8];
extern f32 gKongUnderwaterEntryThrustSpeeds[7];
extern f32 D_global_asm_80753988[7];
extern f32 gKongSurfaceSwimRiseRates[7];
extern f32 gKongUnderwaterEntryDecelRates[7];
extern s16 gKongDiveFrames[8];
extern s16 gKongDiveAngles[8];
extern s16 D_global_asm_807539FC[8];
extern s16 gKongNormalWaterRippleDepths[8];
extern s16 gKongWaterRippleDepths[8];
extern s16 D_global_asm_80753A2C[8];
extern s16 gKongNormalUnderwaterFloorRadii[8];
extern s16 gKongUnderwaterFloorRadii[8];
extern f32 D_global_asm_80753A5C[7];
extern s16 D_global_asm_80753A78[8];
extern s16 D_global_asm_80753A88[8];
extern s16 gKongSurfaceStrokeFrames[8];
extern f32 gKongSurfaceStrokeRepeatSpeeds[7];
extern f32 gKongSurfaceStrokeSpeeds[7];
extern f32 D_global_asm_80753AE0[7];
extern f32 D_global_asm_80753AFC[7];
extern f32 gKongUnderwaterDecelRates[7];
extern s16 gKongStickTurnRates[8];
extern s16 gKongStickRollAngles[8];
extern s16 gKongUnderwaterIdleTurnPitchAngles[8];
extern s16 gKongUnderwaterIdleRollAngles[8];
extern s16 gKongProxPathReachBonus[8];
extern s16 D_80753B84[8];
extern s16 D_80753B94[8];
extern f32 gKongPathForwardMinSpeeds[7];
extern f32 gKongPathForwardMaxSpeeds[7];
extern f32 gKongPathBackMinSpeeds[7];
extern f32 gKongPathBackMaxSpeeds[7];
extern f32 D_80753C14[7];
extern f32 gKongPathAccelUp[7];
extern f32 gKongPathAccelDown[7];
extern f32 gKongPathAccelNeutral[7];
extern s16 D_80753C84[8];
extern s16 gKongCannonLaunchSpeeds[8];
extern s16 D_80753CA4[8];
extern f32 gKongKnockbackSpeeds[7];
extern f32 D_global_asm_80753CD0[7];
extern f32 D_80753CEC[7];
extern f32 gKongCannonLaunchTimers[7];
extern f32 D_80753D24[7];
extern s16 D_80753D40[8];
extern s16 D_global_asm_80753D50[8];
extern s16 D_global_asm_80753D60[8];
extern f32 D_global_asm_80753D70[7];
extern f32 D_global_asm_80753D8C[7];
extern s16 D_global_asm_80753DA8[8];
extern s16 D_global_asm_80753DB8[8];
extern f32 gKongLedgeShimmyMinSpeeds[7];
extern f32 gKongLedgeShimmyMaxSpeeds[7];
extern s16 gKongLedgeGrabOffsetY[8];
extern f32 gKongLedgeGrabMaxSpeeds[7];
extern f32 gKongProjectileSpeed[7];
extern f32 gKongThrowSpeeds[7];
extern s16 gKongMaxActiveProjectiles[8];
extern s16 D_80753E74[8];
extern s32 D_80753E84[3];

extern struct WaypointPathTable D_807FD700;
extern struct WaypointPathTable *gWaypointPaths;
void playerKongStopAudioChannels(Actor *actor, u16 actorType);
void playerKongPlayHolsterSfx(Actor *actor);
void playerKongHolsterGun(Actor *actor);
void playerKongDrawGun(Actor *actor);
void playerKongClearFlagsByActorType(Actor *actor);
void playerKongSpawnTransformationSmoke(Actor *actor);


extern s32 D_global_asm_807FBB68;
void playerTransformAnimalStartSfx(Actor *actor);
void playerTransformAnimalEndSfx(Actor *actor);
void playerFireWeaponPrimary(Actor *actor);
void playerScriptCmdNop(Actor *actor);
void scriptCmdCompareSpeedXZ(Actor *actor);
void scriptCmdCompareMoveTier(Actor *actor);
void playerResumeLocomotionDecel(Actor *actor);
void playerD0150Wrapper(Actor *actor);
void playerKongCalculateHealthScale(Actor *actor);
s32 mathCalculateRatioClamped(f32 distance, f32 speed, f32 maxSpeed, f32 accel);
void playerWeaponCalculateTrajectory7(Actor *actor, BoneRotation *slots, s32 *count);
void playerWeaponCalculateTrajectory4(Actor *actor, BoneRotation *slots, s32 *count);
void playerWeaponCalculateTrajectory22(Actor *actor, BoneRotation *slots, s32 *count);
void playerWeaponCalculateTrajectory23(Actor *actor, BoneRotation *slots, s32 *count);
void playerWeaponCalculateTrajectory24(f32 force, f32 damping, KongSpring *spring, f32 *angle);
f32 playerWeaponCalculateTrajectory25(Actor *actor, KongChain *state, f32 scale);
s32 playerWeaponCalculateTrajectory26(Actor *actor, KongChain *state, s32 mode);
f32 mathAngleRadDeltaTurns(f32 *prevAngle, f32 angle);


// Per-type view: 0x178 is this actor type's second component pointer (see Actor).
typedef struct F56AActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ KongChain *weaponState;
} F56AActor;
void playerWeaponAimTarget(Actor *actor, BoneRotation *slots, s32 *count);



void playerWeaponSpawnProjectile(Actor *actor, BoneRotation *slots, s32 *count) {
    KongChain *state = ((F56AActor *) actor)->weaponState;
    KongChainNode *node;
    f32 target;
    f32 trajectory;
    s32 index;
    s32 kind;
    s8 value;
    s32 i;
    s32 k;
    f32 angle0;
    f32 angle1;
    f32 turnDelta;
    f32 angle;
    f32 pos[2][3];
    f32 turnSpeed;
    f32 velY;
    f32 accelY;
    KongChain *cur;
    s32 active;
    f32 boost;
    f32 accel0;
    f32 accel1;

    index = *count;
    turnDelta = 0;
    kind = 0x16;
    cur = state;
    active = playerWeaponCalculateTrajectory26(actor, state, ACTOR_PLAYER_TINY);
    value = -0x80;
    getBonePosition(actor, 0xD, &pos[0][0], &pos[0][1], &pos[0][2]);
    getBonePosition(actor, 0xE, &pos[1][0], &pos[1][1], &pos[1][2]);
    angle = mathAtan2(pos[0][2] - pos[1][2], pos[0][0] - pos[1][0]);
    if (active == 0) {
        for (k = 0; k != 2; k++) {
            cur[k].prevAngle = angle;
            cur[k].prevY = pos[k][1];
        }
        if ((state->holdTimer != 0) && (actor->flags & 0x100) && (state->kind == ACTOR_PLAYER_TINY)) {
            state->holdTimer -= 1;
        }
    } else {
        s16 idx = actor->sub4->model->animId;

        if (idx >= 0) {
            target = gDiddyChainAnimWeights[idx - 0x131];
        } else {
            target = -128.0f;
        }
        state->weight += (target - state->weight) * 0.3;
        value = state->weight;
        turnDelta = mathAngleRadDeltaTurns(&state->prevAngle, angle);
        trajectory = playerWeaponCalculateTrajectory25(actor, state, 0.02f);
    }
    for (k = 0; k != 2; k++, cur++) {
        accel1 = 0.0f;
        accel0 = 0.0f;
        angle0 = 0.0f;
        angle1 = 0.0f;
        node = cur->nodes;
        if (active != 0) {
            velY = pos[k][1] - cur->prevY;
            accelY = velY - cur->prevVelY;
            cur->prevY = pos[k][1];
            cur->prevVelY = velY;
            boost = 0.4f * turnDelta;
            turnSpeed = (turnDelta > 0) ? turnDelta : -turnDelta;
            if (k != 0) {
                accel0 = -trajectory;
                accel1 = -((turnSpeed * 0.3f) + (-0.015f * accelY - 0.0008f * velY));
            } else {
                accel0 = trajectory;
                accel1 = (turnSpeed * 0.3f) + (-0.015f * accelY - 0.0008f * velY);
            }
            accel0 += boost;
        }
        for (i = 0; i != 8; i++) {
            if (active != 0) {
                playerWeaponCalculateTrajectory24(accel1, 0.06f, &node->springX, &angle0);
                playerWeaponCalculateTrajectory24(accel0, 0.06f, &node->springY, &angle1);
            }
            slots[index].weight = value;
            slots[index].bone = kind;
            slots[index].rotX = 0;
            slots[index].rotY = (s32) ((node->springY.angle + node->springY.offset) * 10430.218905280077);
            slots[index].rotZ = (s32) ((node->springX.angle + node->springX.offset) * 10430.218905280077);
            node++;
            index++;
            kind++;
        }
    }
    *count = index;
}
void kongChainUpdateDiddy(Actor *actor, BoneRotation *slots, s32 *count);
void playerWeaponCrosshairUpdate(Actor *actor, BoneRotation *slots, s32 *count);
void playerWeaponCrosshairRender(Actor *actor, BoneVector *entries, s32 *count);
void playerWeaponUpdateHomingTarget(Actor *actor, BoneRotation *slots, s32 *count);
void playerWeaponFireGun(Actor *actor, BoneVector *entries, s32 *count, u8 kind0, u8 kind1, f32 charge, f32 amplitude);
void playerWeaponReload(Actor *actor, PlayerState *ps, u16 weapon);



extern u8 D_global_asm_807FD716;
void playerWeaponSpawnMuzzleFlash(Actor *actor, u16 weapon);
void playerWaypointPathsLoad(s16 pathsId);


typedef struct WaypointNode {
    s16 x;
    s16 y;
    s16 z;
    u8 timer0;
    u8 timer1;
    u8 timer2;
    u8 speed;
    s16 timer3;
    s16 timer4;
    s16 timer5;
    s16 delay;
} WaypointNode;
void actorSetPositionAndFacingAngle(Actor *actor, WaypointNode *node);


typedef struct WaypointPath {
    s16 count;
    u8 pad2[2];
    WaypointNode *nodes;
} WaypointPath;


typedef struct WaypointPathTable {
    s16 count;
    u8 pad2[2];
    WaypointPath *paths;
} WaypointPathTable;


extern u8 is_autowalking;

extern u8 D_global_asm_8076A0B1;

extern WaypointPath *D_global_asm_807FD708;

extern WaypointNode *D_global_asm_807FD70C;

extern Actor *D_global_asm_807FD710;

extern s16 D_global_asm_807FD714;

extern s16 D_global_asm_807FD718;

extern void *D_global_asm_807FD71C;
void playerWaypointPathStart(u8 pathIndex, Actor *actor, void *callbackParam, s16 callbackId, u8 skipPlace);



typedef struct F5DDeferredEntry {
    s16 count;
    u8 pad2[2];
    void *data;
} F5DDeferredEntry;
void deferredEntryFree(F5DDeferredEntry *entry);
void playerWaypointPathStartPacked(Actor *actor, void *callbackParam, s16 packedPath, s16 callbackId);
void playerWaypointPathStartLineFromPoint(Actor *actor, SpawnPoint *spawn, u8 length);
void playerWaypointPathStartLineFromActor(Actor *actor, s16 targetX, s16 targetZ, u8 length);
void playerWaypointSnapInput(void);
void timerDecrementOrSetFlag(u16 *flags, s16 *timer, u8 *count, u16 bit);
#define WAYPOINT_MAX(a, b) ((a) > (b) ? (a) : (b))
#define WAYPOINT_MIN(a, b) ((a) < (b) ? (a) : (b))
#define WAYPOINT_CLAMP_S8(x) WAYPOINT_MIN(WAYPOINT_MAX(x, -128.0f), 127.0f)

extern u8 is_cutscene_active;

extern u8 D_global_asm_8076A0B3;
void playerStateWaypointAimUpdate(OSContPad *control, OSContPad *unused);
void playerWaypointPathsParse(void *data);

#endif
