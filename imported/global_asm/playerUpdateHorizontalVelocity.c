// playerUpdateHorizontalVelocity: C from the decomp_dk64 repo (its src/global/CEAE0_player_update.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_playerUpdateHorizontalVelocity
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "render.h"
#include "race.h"
#include "proto/global/10D2D0_health_hud.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/133A90_prox_path.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/16550_inverse_trig.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/8CA50_anim_list.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/D5E10_player_states.h"
#include "proto/global/E4090_player_input.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"

enum ChildEffectMotion {
    CHILD_EFFECT_FOLLOW_TARGET = 0,
    CHILD_EFFECT_RISE = 1,
    CHILD_EFFECT_FALL = 2,
    CHILD_EFFECT_SPIRAL_AWAY = 3
};


enum PlayerMoveTier {
    MOVE_TIER_STOPPED = 0,
    MOVE_TIER_STOPPED_STILL = 1,
    MOVE_TIER_STOPPED_SHOP = 2,
    MOVE_TIER_LOW = 3,
    MOVE_TIER_HIGH = 4,
    MOVE_TIER_MAX = 5,
    MOVE_TIER_AIRBORNE = 6
};


enum PlayerCarryMoveTier {
    CARRY_MOVE_TIER_STOPPED = 0,
    CARRY_MOVE_TIER_MOVING = 1
};


extern Actor *gCurrentActorPointer;

extern Actor *gCurrentPlayer;

extern u8 cc_number_of_players;

extern u8 cc_player_index;

extern PlayerState *extra_player_info_pointer;

extern s16 D_global_asm_807FD584;


// Player state table (indexed by Actor.state): handler and its flags.
typedef struct PlayerStateFn {
    /* 0x0 */ void (*fn)(void);
    /* 0x4 */ s16 flags;
    /* 0x6 */ s16 pad6;
} PlayerStateFn;
extern PlayerStateFn D_global_asm_80750B50[138];
extern f32 D_80750FA0[2];
extern f32 gPlayerLargeModeScale;
void playerUpdateSoundEffect0(void);
void playerUpdateSoundEffect2(void);
void playerUpdateSoundEffect3(void);
void playerUpdateSoundEffect4(void);
void playerUpdateSoundEffect6(void);
void playerUpdateSoundEffect1(void);
void playerUpdateSoundEffect7(void);
void playerUpdateSoundEffect5(void);
void playerCheckAndResetCarriedActor(Actor *actor);
Actor *actorResolveKillCreditOwner(Actor *actor);
void playerSetRecentAttacker(Actor *attacker, PlayerState *state);
void playerRecordHitSource(Actor *player, Actor *source, s32 strength);



extern PlayerStruct *character_change_array;
s32 playerHitSourceIsStale(s32 minStrength);
void playerClearStaleHitSource(void);
void playerClearCarriedItemState(void);
void playerCheckAndClearCarriedItem(void);
void playerUpdateSlopeSlidePhysics(void);


extern s32 D_global_asm_8076A090;

extern s32 D_global_asm_8076A094;

extern s32 D_global_asm_8076A098;

extern s32 current_map;

extern u8 D_global_asm_80770560[4];

extern u8 is_autowalking;

extern s16 D_global_asm_807F5FE4;

extern s16 D_global_asm_807F5FE6;

extern s16 D_global_asm_807F5FE8;

extern s16 D_global_asm_807F5FEA;

extern EffectGridAsset D_global_asm_80720020;
void func_multiplayer_80026D40(void *, u8);
f32 sqrtf(f32);
void playerUpdateCommon(s32 mode);



extern f32 D_global_asm_807531FC[];

extern f32 gKongAirAccel[];

extern s16 gKongTurnRate[];

extern f32 gKongSprintSpeeds[];

extern s32 current_map;

extern EffectGridAsset D_global_asm_8071FB08;

extern EffectGridAsset D_global_asm_8071FFA0;
void playerUpdateScaleAndPhysics(void);
void playerCheckQueueDropCallback(void);


extern f32 D_global_asm_80753250[];
void playerCheckLandingSfx(void);
s16 mathAngleSignedDistance(s16 from, s16 to);
s16 mathAngleDistance(s16 from, s16 to);
s16 mathAngleEaseToward(s16 angle, s16 target, f32 step);
s16 mathAngleLerp(s16 angle, s16 target, f32 t);



extern s16 gKongNormalUnderwaterFloorRadii[];

extern s16 gKongUnderwaterFloorRadii[];
#define ABSF(x) ((x) > 0.0f ? (x) : -(x))
void playerClampToWaterSurface(u8 clampFall);


extern f32 gKongUnderwaterEntryDecelRates[];
void playerDecelerateAndApplyMotion(void);


extern s16 D_global_asm_80753A2C[];

extern f32 D_global_asm_80753A5C[];
void playerApplyDecelVelocityVector(f32 unused);


extern u8 D_global_asm_807FD586;
void playerSetUnk586Flag(void);
void playerApplyFullPhysics(void);
void playerApplyMotionWithHorizontalVelocity(void);
void playerApplyHorizontalMotion(void);
void playerApplyGravityAndMotion(void);
f32 sqrtf(f32);

extern u32 D_global_asm_80744478;
#define MAXF(a, b) ((a) < (b) ? (b) : (a))
void playerApplyMotion(void);
void playerApplyGravity(void);
void playerApproachOrApplyMotion(void);
s32 playerIsDamageOrKnockbackState(void);


void playerUpdateHorizontalVelocity(u8 apply) {
    f32 forward;
    f32 lateral;
    f32 vx;
    f32 vz;
    f32 speed;
    f32 slope;
    s16 ang;
    s16 yawDiff;
    RaceParticipant *tracker;

    switch (gCurrentActorPointer->state) {
        case PLAYER_STATE_SLIDE:
        case PLAYER_STATE_SLIDE_STEER_LEFT:
        case PLAYER_STATE_SLIDE_STEER_RIGHT:
        case PLAYER_STATE_SLIDE_STEER_FORWARD:
        case PLAYER_STATE_SLIDE_STEER_BACK:
        case PLAYER_STATE_SLIDE_AIRBORNE:
            speed = gCurrentActorPointer->speedXZ;
            ang = gCurrentActorPointer->moveYaw;
            tracker = extra_player_info_pointer->actor->customState;
            extra_player_info_pointer->prevHasArcBounds = gCurrentActorPointer->hasArcBounds;
            D_global_asm_807FD586 = 0;
            slope = mathSinF(gCurrentActorPointer->floorSlopeFactor * 11.4) * 10.0;
            forward = D_global_asm_807FD610[cc_player_index].stickY;
            if (forward < 0.0f) {
                forward *= gCurrentActorPointer->speedXZ / 1600.0;
                if (gCurrentActorPointer->speedXZ < 210.0f) {
                    forward = 0.0f;
                }
            } else {
                forward /= 10.0;
            }
            yawDiff = (ang - gCurrentActorPointer->floorSlopeYaw > 0 ? ang - gCurrentActorPointer->floorSlopeYaw : -(ang - gCurrentActorPointer->floorSlopeYaw)) % 4096;
            if ((yawDiff >= 0x401 && yawDiff < 0xC00) || !(gCurrentActorPointer->contactFlags & 0x200)) {
                forward = 0.0f;
            }
            lateral = -D_global_asm_807FD610[cc_player_index].stickX / 5.5;
            if (gCurrentActorPointer->speedXZ < 50.0f) {
                lateral *= 0.21739130434782608;
            } else if (gCurrentActorPointer->speedXZ < 230.0f) {
                lateral = (gCurrentActorPointer->speedXZ * lateral) / 230.0;
            }
            if (tracker->progressScore < tracker->maxProgressScore) {
                forward = 0.0f;
            }
            vx = mathSinF(ang) * speed;
            vz = mathCosF(ang) * speed;
            if (gCurrentActorPointer->contactFlags & 1) {
                vx += mathSinF(gCurrentActorPointer->floorSlopeYaw) * slope;
                vz += mathCosF(gCurrentActorPointer->floorSlopeYaw) * slope;
                vx += mathSinF(gCurrentActorPointer->moveYaw) * forward;
                vz += mathCosF(gCurrentActorPointer->moveYaw) * forward;
                vx += mathCosF(gCurrentActorPointer->moveYaw) * lateral;
                vz -= mathSinF(gCurrentActorPointer->moveYaw) * lateral;
            } else if ((gCurrentActorPointer->distToFloor > 30.0f || slope == 0.0f || yawDiff < 0x400 || yawDiff >= 0xC01) &&
                       tracker->maxProgressScore == tracker->progressScore) {
                vx += (mathSinF(extra_player_info_pointer->targetYaw) * extra_player_info_pointer->maxSpeed) / 40.0;
                vz += (mathCosF(extra_player_info_pointer->targetYaw) * extra_player_info_pointer->maxSpeed) / 40.0;
            }
            speed = sqrtf(vx * vx + vz * vz);
            if (!(gCurrentActorPointer->contactFlags & 0x1000) && speed > 700.0f) {
                speed = 700.0f;
            }
            ang = (mathAtan2(vx, vz) * 4096.0) / 6.2831855f;
            if (apply != 0) {
                gCurrentActorPointer->speedXZ = speed;
                gCurrentActorPointer->moveYaw = ang;
                if (gCurrentActorPointer->contactFlags & 1) {
                    if (!(gCurrentActorPointer->contactFlags & 0x200)) {
                        extra_player_info_pointer->decelRate = 20.0f;
                    } else {
                        extra_player_info_pointer->decelRate = (gCurrentActorPointer->speedXZ * gCurrentActorPointer->speedXZ) / 35000.0;
                    }
                    playerApplyDeceleration();
                }
            }
            break;
        default:
            if (extra_player_info_pointer->slopeFrames >= 0x15) {
                slope = gCurrentActorPointer->floorSlopeFactor;
            } else {
                slope = 0.0f;
            }
            if (slope != 0.0f && extra_player_info_pointer->slopeFrames >= 0x15 && (gCurrentActorPointer->contactFlags & 1)) {
                speed = gCurrentActorPointer->speedXZ;
                ang = gCurrentActorPointer->moveYaw;
            } else {
                speed = extra_player_info_pointer->maxSpeed;
                ang = extra_player_info_pointer->targetYaw;
            }
            if (D_global_asm_807FD586 == 0 && extra_player_info_pointer->prevHasArcBounds != 0 && gCurrentActorPointer->hasArcBounds == 0) {
                gCurrentActorPointer->moveYaw = ang;
            }
            extra_player_info_pointer->prevHasArcBounds = gCurrentActorPointer->hasArcBounds;
            D_global_asm_807FD586 = 0;
            forward = mathSinF(ang) * speed; // ORIG: the target spills this product to the forward home 76(sp) at 0x3530 (the case arm keeps the stick forward there, 0x3108); a new local makes the frame 0x58
            vx = mathSinF(gCurrentActorPointer->floorSlopeYaw) * slope;
            vx = forward + vx;
            forward = mathCosF(ang) * speed;
            vz = mathCosF(gCurrentActorPointer->floorSlopeYaw) * slope;
            vz = forward + vz;
            speed = sqrtf(vx * vx + vz * vz);
            ang = (mathAtan2(vx, vz) * 4096.0) / 6.2831855f;
            if (apply != 0) {
                if (speed != 0.0f) {
                    playerApproachVelocity(ang, speed, extra_player_info_pointer->targetSpeed);
                } else {
                    playerApplyDeceleration();
                }
            }
            break;
    }
}
void playerApproachVelocity(s16 yaw, f32 speed, f32 maxSpeed);
f32 mathApproachF32(f32 current, f32 target, f32 step);
void playerApplyDeceleration(void);
s16 actorGetStateFlags(Actor *actor);


extern f32 gKongStopSpeeds[];

extern f32 D_global_asm_8075318C[];

extern f32 gKongHighTierExitSpeeds[];

extern f32 gKongMaxTierEnterSpeeds[];

extern f32 gKongMaxTierExitSpeeds[];

extern u8 is_cutscene_active;
s16 playerSelectMoveTier(Actor *actor, f32 targetSpeed, f32 speed, s16 tier, s16 character);
s16 playerSelectWalkRunState(Actor *actor, f32 targetSpeed, f32 speed, s32 unused);
s16 playerSelectCarryState(Actor *actor, f32 targetSpeed, f32 speed, s32 unused);
s16 playerSelectSurfaceState(Actor *actor, f32 targetSpeed, f32 speed, s32 unused);
s16 playerSelectSurfaceMoveTier(Actor *actor, f32 targetSpeed, f32 speed, s16 tier, s16 character);
s16 playerSelectCarryMoveState(Actor *actor, f32 targetSpeed, f32 speed, s32 unused);


extern f32 gKongCarryStopSpeeds[];
s32 playerSelectCarryMoveTier(f32 targetSpeed, f32 speed);


extern s16 gKongPickupApproachRadius[];
void playerStartPickupApproach(Actor *target);
void playerRegisterHeldActorFollow(f32 blend);
void playerComputePickupHoldPitch(void);
void playerHeldActorFollowStep(HeldActorFollowArg *follow);
void playerRegisterHeldActorAlign(void);
void playerHeldActorAlignStep(HeldActorAlignArg *align);
void playerGetHoldNodeIndices(s32 *nodeA, s32 *nodeB);


extern f32 gKongThrowLaunchSpeedY[];

extern f32 gKongThrowLaunchSpeedXZ[];
void playerThrowHeldActor(Actor *thrower);
void playerDropHeldActor(Actor *player);
void actorReleaseFromPlayerHold(Actor *actor);


extern u8 D_global_asm_80750AD0;

extern EffectGridAsset D_global_asm_8071FC40;
void playerUpdateIdleVariantsAndBubbles(void);
void playerSpawnJumpTrailEffects(void);


extern EffectGridAsset D_global_asm_8071FF40;
void playerSpawnSpiralDriftEffects(void);



extern f32 gKongLedgeGrabMaxSpeeds[];

extern s16 gKongLedgeGrabOffsetY[];
void playerCheckLedgeGrab(void);
u8 playerProbeLedgeAhead(Actor *actor, f32 *outFloorY, u8 forward, f32 distance);
void playerSetBaseGravityIfFalling(void);


extern f32 gKongHoverFallAccelY[];
void playerSetTerminalVelocity700(void);


extern f32 gKongFlapGlideFallAccelY[];
void playerSetTerminalVelocity658(void);


extern f32 gKongCrouchJumpFallAccelY[];
void playerSetTerminalVelocity754(void);


extern f32 gKongAccelY[];
void setYAccelerationFrom80753578(void);


extern f32 gKongJumpReleaseAccelY[];
void playerSetTerminalVelocity594(void);


extern f32 gKongJumpAccelY[];
void playerSetTerminalVelocity5B0(void);


extern f32 gKongLightGravity[];
void playerSetTerminalVelocity6E4(void);
void playerEnterFall(Actor *actor);
void playerResumeLocomotion(Actor *actor);
void playerEnterBarrelTransition(Actor *actor);


extern s16 gKongCarryTurnRate[];

extern f32 gKongCarryAirAccel[];

extern f32 gKongCarryDecelRate[];

extern f32 gKongCarryTargetSpeed[];
void playerSetCarryMoveParams(void);


extern f32 gKongGunDrawnTargetSpeed[];
void playerSetNormalMoveParams(void);
void playerSetTerminalVelocity578(void);
void playerInitMoveParams(void);
void playerInitNormalMoveParams(void);
void playerSetLargeModeScale(f32 scale);
void playerSetSizeMode(Actor *actor, u8 mode);
void playerScaleTransitionStep(void);
s32 playerSlotMatchesSizeMask(s32 mask, u8 playerIndex);


extern s32 D_global_asm_807FBB68;
void playerOverrideUnderwaterSlopeType(Actor *actor);
void playerSetRenderFlag4(Actor *actor, s32 enable, s32 unused);


typedef struct ChildEffectState {
    /* 0x00 */ u16 scriptA;
    /* 0x02 */ u16 scriptB;
    /* 0x04 */ Actor *target;
    /* 0x08 */ s32 targetId;
    /* 0x0C */ u16 targetAnim;
    /* 0x0E */ u8 padE[2];
    /* 0x10 */ f32 yOffset;
} ChildEffectState;
void actorChildEffectUpdate(void);
u8 playerIsSmallerThanAttacker(Actor *victim, Actor *attacker);


extern s16 D_global_asm_8075388C[];

extern s16 D_global_asm_807538C8[];

extern s16 gKongNormalSwimExitDepths[];

extern s16 gKongSwimExitDepths[];
void playerClampWaterSurfaceHeight(Actor *unused);
s16 mathAngleFromVector2D(f32 x, f32 z);
s32 playerCanCollideWithActor(Actor *actor);

#endif
