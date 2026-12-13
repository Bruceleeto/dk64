// playerStateLedgeClimb: C from the decomp_dk64 repo (its src/global/D5E10_player_states.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_playerStateLedgeClimb
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/10D2D0_health_hud.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/133A90_prox_path.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/2DE90_screen_wipe.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/ACDC0_pause_menu.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/D5E10_player_states.h"
#include "proto/global/E4090_player_input.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F93B0_void_height.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"

enum WarpShrinkStep {
    WARP_SHRINK_STEP_SHRINK = 1,
    WARP_SHRINK_STEP_TELEPORT = 2,
    WARP_SHRINK_STEP_GROW = 3,
    WARP_SHRINK_STEP_FINISH = 4
};


enum WarpPadStep {
    WARP_PAD_STEP_START_COUNTDOWN = 1,
    WARP_PAD_STEP_PULL_IN = 2,
    WARP_PAD_STEP_HIDE = 3,
    WARP_PAD_STEP_WAIT = 5,
    WARP_PAD_STEP_COUNTDOWN = 6,
    WARP_PAD_STEP_TELEPORT = 7,
    WARP_PAD_STEP_WIPE_WAIT = 8,
    WARP_PAD_STEP_APPEAR = 10,
    WARP_PAD_STEP_DROP_START = 11,
    WARP_PAD_STEP_LAND_SOUND = 14,
    WARP_PAD_STEP_FINISH = 15
};


enum WarpFadeStep {
    WARP_FADE_STEP_OUT = 1,
    WARP_FADE_STEP_TELEPORT = 2,
    WARP_FADE_STEP_WAIT = 3,
    WARP_FADE_STEP_IN = 4,
    WARP_FADE_STEP_FINISH = 5
};


enum UnderwaterSwimStep {
    UNDERWATER_SWIM_STEP_DASH = 1,
    UNDERWATER_SWIM_STEP_IDLE = 2,
    UNDERWATER_SWIM_STEP_MOVE = 3,
    UNDERWATER_SWIM_STEP_STROKE = 4
};


enum TwirlStep {
    TWIRL_STEP_RISE = 1,
    TWIRL_STEP_SPIN = 2,
    TWIRL_STEP_DROP_START = 3,
    TWIRL_STEP_DROP = 4
};


enum SwingLeapStep {
    SWING_LEAP_STEP_FLIGHT = 1,
    SWING_LEAP_STEP_TARGET_CHECK = 2,
    SWING_LEAP_STEP_LANDING = 3
};


enum SwimExitStep {
    SWIM_EXIT_STEP_END = 1
};


enum SwimAnimalUnderwaterChargeStep {
    SWIM_ANIMAL_UNDERWATER_CHARGE_STEP_BURST = 1,
    SWIM_ANIMAL_UNDERWATER_CHARGE_STEP_GLIDE = 2,
    SWIM_ANIMAL_UNDERWATER_CHARGE_STEP_FINISH = 3
};


enum SwimAnimalSurfaceStep {
    SWIM_ANIMAL_SURFACE_STEP_MOVE = 1
};


enum SwimAnimalSurfaceChargeStep {
    SWIM_ANIMAL_SURFACE_CHARGE_STEP_LAUNCH = 1,
    SWIM_ANIMAL_SURFACE_CHARGE_STEP_GLIDE = 2,
    SWIM_ANIMAL_SURFACE_CHARGE_STEP_FINISH = 3
};


enum SurfaceSwimStep {
    SURFACE_SWIM_STEP_IDLE = 1,
    SURFACE_SWIM_STEP_MOVING = 2
};


enum SprintJumpStep {
    SPRINT_JUMP_STEP_TAKEOFF = 1,
    SPRINT_JUMP_STEP_AIRBORNE = 2,
    SPRINT_JUMP_STEP_LANDING = 3
};


enum SprintIdleStep {
    SPRINT_IDLE_STEP_SELECT_NEXT = 1
};


enum SpecialLungeStep {
    SPECIAL_LUNGE_STEP_LAUNCH = 1,
    SPECIAL_LUNGE_STEP_LUNGE = 2,
    SPECIAL_LUNGE_STEP_STOP = 3
};


enum SpecialDashStep {
    SPECIAL_DASH_STEP_HOP = 1,
    SPECIAL_DASH_STEP_AIRBORNE = 2,
    SPECIAL_DASH_STEP_STOP = 3,
    SPECIAL_DASH_STEP_STOP_RESUME = 4,
    SPECIAL_DASH_STEP_BOUNCE_BACK = 5
};


enum SpecialChargeStep {
    SPECIAL_CHARGE_STEP_CHARGE = 1,
    SPECIAL_CHARGE_STEP_SLOW = 2,
    SPECIAL_CHARGE_STEP_BOUNCE_BACK = 3,
    SPECIAL_CHARGE_STEP_BOUNCE_DECEL = 4
};


enum SlideAirborneStep {
    SLIDE_AIRBORNE_STEP_FALL = 1,
    SLIDE_AIRBORNE_STEP_LANDING = 2
};


enum SkidTurnStep {
    SKID_TURN_STEP_SKID = 1,
    SKID_TURN_STEP_TURN = 2,
    SKID_TURN_STEP_RECOVER = 3
};


enum PlayerStateStep {
    PLAYER_STEP_ENTRY = 0
};


enum PlayInstrumentStep {
    PLAY_INSTRUMENT_STEP_ALLOC_CHANNEL = 1
};


enum PathHangStep {
    PATH_HANG_STEP_IDLE = 1,
    PATH_HANG_STEP_SETTLE = 2,
    PATH_HANG_STEP_FORWARD = 3,
    PATH_HANG_STEP_BACKWARD = 4
};


enum MapWarpStep {
    MAP_WARP_STEP_FADE = 1,
    MAP_WARP_STEP_TRANSITION = 2
};


enum LiftSpinStep {
    LIFT_SPIN_STEP_LIFT = 1,
    LIFT_SPIN_STEP_SPIN = 2,
    LIFT_SPIN_STEP_SPIN_PITCH = 3,
    LIFT_SPIN_STEP_FINISH = 4
};


enum LedgeHangStep {
    LEDGE_HANG_STEP_SHIMMY_LEFT = 1,
    LEDGE_HANG_STEP_STILL = 2,
    LEDGE_HANG_STEP_SHIMMY_RIGHT = 3
};


enum LedgeClimbStep {
    LEDGE_CLIMB_STEP_FINISH = 1
};


enum LaunchedTumbleStep {
    LAUNCHED_TUMBLE_STEP_ANIM_START = 1,
    LAUNCHED_TUMBLE_STEP_FALL = 2,
    LAUNCHED_TUMBLE_STEP_IMPACT = 3,
    LAUNCHED_TUMBLE_STEP_SKID = 4
};


enum JumpStep {
    JUMP_STEP_TAKEOFF = 1,
    JUMP_STEP_AIRBORNE = 2,
    JUMP_STEP_LANDING = 3,
    JUMP_STEP_RECOVER = 4
};


enum HurtSwimStep {
    HURT_SWIM_STEP_STOP = 1,
    HURT_SWIM_STEP_FINISH = 2
};


enum HoverStep {
    HOVER_STEP_LIFT = 1,
    HOVER_STEP_RISE = 2,
    HOVER_STEP_BOOST = 5,
    HOVER_STEP_FALL = 6,
    HOVER_STEP_LANDING = 7
};


enum HoldReleaseStep {
    HOLD_RELEASE_STEP_LET_GO = 1
};


enum HoldPickupStep {
    HOLD_PICKUP_STEP_APPROACH = 1,
    HOLD_PICKUP_STEP_GRAB = 2,
    HOLD_PICKUP_STEP_HOLD = 3,
    HOLD_PICKUP_STEP_TOSS = 4,
    HOLD_PICKUP_STEP_TOSSED = 5,
    HOLD_PICKUP_STEP_REGRAB = 6
};


enum HitReactionStep {
    HIT_REACTION_STEP_STOP = 1,
    HIT_REACTION_STEP_RESUME = 2
};


enum HitFlinchStep {
    HIT_FLINCH_STEP_RESUME = 1
};


enum HitEffectStep {
    HIT_EFFECT_STEP_BEAMS = 1,
    HIT_EFFECT_STEP_DEBRIS = 2
};


enum GroundPoundStep {
    GROUND_POUND_STEP_DROP = 1,
    GROUND_POUND_STEP_FALL = 2,
    GROUND_POUND_STEP_IMPACT = 3,
    GROUND_POUND_STEP_IMPACT_HOLD = 4,
    GROUND_POUND_STEP_RECOVER_START = 5,
    GROUND_POUND_STEP_RECOVER = 6
};


enum FloatStep {
    FLOAT_STEP_BOB = 1
};


enum FlapGlideStep {
    FLAP_GLIDE_STEP_FLAP = 1,
    FLAP_GLIDE_STEP_GLIDE = 2,
    FLAP_GLIDE_STEP_DESCEND = 3,
    FLAP_GLIDE_STEP_LANDING = 4
};


enum FallStep {
    FALL_STEP_LANDED = 1
};


enum FairyRewardStep {
    FAIRY_REWARD_STEP_SPAWN_LIGHT = 1,
    FAIRY_REWARD_STEP_RING = 2,
    FAIRY_REWARD_STEP_REFILL = 3
};


enum DeathStep {
    DEATH_STEP_KNOCKBACK = 1,
    DEATH_STEP_LAND = 2,
    DEATH_STEP_SPIRAL = 3
};


enum DamageFadeStep {
    DAMAGE_FADE_STEP_COUNTDOWN = 1,
    DAMAGE_FADE_STEP_REFILL = 2
};


enum CrouchChargeStep {
    CROUCH_CHARGE_STEP_SLOW = 1,
    CROUCH_CHARGE_STEP_BOUNCE_BACK = 2,
    CROUCH_CHARGE_STEP_BOUNCE_DECEL = 3
};


enum AttackStep {
    ATTACK_STEP_SWING = 1,
    ATTACK_STEP_CHAIN = 2
};


enum AttackFinishStep {
    ATTACK_FINISH_STEP_SWING = 1,
    ATTACK_FINISH_STEP_STOP = 2
};


enum AirBoostStep {
    AIR_BOOST_STEP_DESCEND = 1,
    AIR_BOOST_STEP_FLOAT = 2
};


enum AirAttackStep {
    AIR_ATTACK_STEP_FALL = 1,
    AIR_ATTACK_STEP_LANDING = 2
};


extern Actor *gCurrentActorPointer;

extern Actor *gLastSpawnedActor;

extern Actor *gCurrentPlayer;

extern Actor *gPlayerPointer;

extern u8 cc_number_of_players;

extern u8 cc_player_index;

extern PlayerState *extra_player_info_pointer;

extern s16 D_global_asm_807FD584;


// Actor types playerStateSquishDeath looks for (mapFindClosestTargetNearSavedPos) around the saved exit position.
typedef struct ActorTypeTriple {
    s16 types[3];
} ActorTypeTriple;
extern ActorTypeTriple sSquishDeathExitTypes;
extern s32 D_80750FB8[2];
extern f32 gSlopeSlideParticleScale;
extern s32 gSlopeSlideParticleSinkSpeed;
extern s32 gSlopeSlideParticleSpreadX;
extern s32 gSlopeSlideParticleSpreadY;
extern s32 gSlopeSlideParticleSpreadZ;
extern u8 gSlopeSlideParticleCount;
extern f32 gSlopeSlideParticleMinSpeed;
extern s32 gCutscenePauseDecelRate;
extern s32 gConsumableRefillSlots[4];
#define KONG_ACTOR ((KongActor *)gCurrentActorPointer)
void playerStateCarried(void);
void playerClampYAboveFloor(void);
void playerInputUpdate66(void);
void playerInputUpdateNoop(void);
void playerInputUpdate1AndCheckLocomotion(void);
void playerStateSwimAnimalSurface(void);
void playerStateSwimAnimalLeap(void);


extern f32 D_global_asm_80753AFC[];

extern s16 D_global_asm_80753A78[];
void playerStateSwimAnimalUnderwater(void);
void playerStateSwimAnimalSurfaceCharge(void);
void playerStateSwimAnimalUnderwaterCharge(void);
void playerInputUpdate65(void);
void playerStateDamageFall(void);
void playerStateDeathTransition(void);
void playerStateExitTransition(void);
void playerStateGameOver(void);
void playerStateSquishDeath(void);
void playerInputUpdate0(void);
void playerInputUpdate1InitScript0(void);
void playerInputUpdate1(void);
void playerInputUpdate62(void);
void actorRegisterCurrentActorGlobalCallback(void *callbackFn);
void actorRegisterSnapToBoneCallback(void);


extern s32 current_map;
void playerInputUpdateByMap(void);
void playerInputUpdate5D(void);
void playerInputUpdate5E(void);
void playerInputUpdateByMapDirect(void);
void playerInputUpdateNode3(void);
void playerInputUpdateNode2(void);
void playerSyncParentAndInputUpdate(s32 inputId);
void playerInputUpdate61(void);
void playerInputUpdate63(void);
void playerStateRidingActor(void);
void playerInputUpdate64(void);
void playerInputUpdateWaitC9(void);
void playerRegisterWeaponHudRenderCallback(s16 inputId);
void playerRegisterInstrumentHudRenderCallback(s16 inputId);
void playerRegisterCameraHudRenderCallback(s16 nextState);
void playerStateFairyPhoto(void);
void playerStateFairyPhotoSwim(void);


extern u8 is_autowalking;
void playerStateFirstPerson(void);
void playerStateFairyCamera(void);


extern f32 D_global_asm_80753A5C[];
void playerStateFirstPersonSwim(void);
void playerStateFairyCameraSwim(void);
void playerStateIdle(void);


extern f32 gKongLightGravity[];

extern s32 D_global_asm_807FBB68;
void playerStateThrustFlight(void);
void playerStateGunIdle(void);
void playerStateGunCrouch(void);


extern f32 gKongMaxTierExitSpeeds[];
void playerStateMove(void);
void playerStateGunMove(void);
void playerUpdateFallTimer(void);
void playerUpdateFallAndStepSounds(void);
void playerStateFall(void);
void playerStateGunFall(void);
void playerStateLongFall(void);
void playerApplyImpactRumble(s32 inputId);
void playerStateSlideCameraInit(void);
void playerStateSlide(void);
void playerStateSlideSteep(void);
void playerStateSlideMedium(void);
void playerStateSlideGentle(void);
void playerStateFellOut(void);
void playerStateSlideFall(void);
void playerStateSlideBrake(void);
void playerStateSlideReverse(void);


extern f32 gKongSkidTurnDecelRates[];

extern s16 gKongSkidTurnRates[];
void playerStateSkidTurn(void);
void playerUpdateTargetYawFromStick(void);


extern SchedStruct D_global_asm_80767A40;

extern f32 gKongAirJumpVelocity[];
void playerStateBoostedJump(void);
void playerInputUpdate5(void);


extern f32 gKongAirAccel[];
void playerStateJump(void);
void playerStateSprintJump(void);
void playerStateAirAttack(void);
void playerStateGunJump(void);
void playerStateBackflip(void);


extern f32 gKongFlapGlideTargetSpeed[];

extern f32 gKongFlapGlideAccelY[];
void playerStateFlapGlide(void);


extern f32 gKongHoverStartSpeedY[];

extern f32 gKongHoverStartAccelY[];

extern f32 gKongHoverTargetSpeeds[];
void playerStateHover(void);
void playerStateGroundPound(void);
void playerStateTurnDecel(void);


extern void *D_global_asm_8074E880[];

extern f32 gKongSlideBounceSpeeds[];
void playerStateSlopeSlide(void);
void playerInputUpdate1WithZeroUnk4(void);
void playerStateAttack(void);
void playerStateWalkDecel(void);
void playerStateBrake(void);


extern f32 D_global_asm_807531FC[];
void playerStateRunAttack(void);


extern s16 gKongRunAttackStopDecelRates[];

extern s16 gKongSteepSlideLaunchSpeeds[];
void playerStateSteepSlide(void);


extern s16 gKongChargeStopDecelRates[];
void playerStateDecelMotion(void);


extern f32 D_global_asm_8075305C[];

extern f32 D_global_asm_807530F0[];

extern f32 D_global_asm_80753144[];

extern s16 D_global_asm_807538C8[];
s32 playerCheckSlopeLaunchArc(void);


extern EffectGridAsset gEffectSpriteDustPuff;
void playerStateSlopeSlideArc(void);
void playerInputUpdate8(void);
void playerStateSwimTurn(void);
void playerStateSwimTread(void);
void playerStateSwimIdle(void);
void playerStateSwimDrown(void);
void playerStateSwimPaddle(void);
void playerStateHurtSwim(void);
void playerStateSurfaceSwimSprint(void);
void playerStateSwimSink(void);
void playerStateSwimDrift(void);


extern f32 D_global_asm_80753024[];

extern f32 gKongSwimStrokeMaxSpeeds[];
void playerStateDeath(void);
void playerStateUnderwaterPaddle(void);
void playerStateSprintIdle(void);
void playerStateSprintMove(void);
void playerStateScriptTransition(void);
void playerStateCrouchExit(void);


extern f32 gKongUnderwaterRampTargetSpeed[];

extern f32 gKongUnderwaterRampAirAccel[];

extern f32 gKongUnderwaterRampDecelRate[];

extern s16 gKongUnderwaterRampTurnRate[];

extern f32 gKongCrouchHighJumpAccelY[];
void playerStateCrouchHighJump(void);


extern f32 gKongCrouchLeapSpeeds[];

extern f32 gKongCrouchLeapAccelY[];

extern f32 gKongDiveLandDecelRates[];
void playerStateCrouchLeap(void);


extern PlayerStruct *character_change_array;

extern s16 gKongNormalSwimExitDepths[];

extern s16 D_global_asm_8075388C[];

extern s16 gKongSwimExitDepths[];

extern s16 gKongDiveFrames[];

extern s16 gKongDiveAngles[];
s32 playerSwimSurfaceCheck(void);


extern f32 D_global_asm_80753988[];

extern f32 gKongSurfaceSwimRiseRates[];
void playerStateSurfaceSwim(void);
void playerStateSwimExit(void);


extern s16 D_global_asm_80753A88[];

extern f32 D_global_asm_80753AE0[];
void playerStateSurfaceTreadWater(void);
void playerStateWaterJump(void);
void playerStateLaunchWait(void);
void playerStateLaunchWaitSwim(void);


extern EffectGridAsset D_global_asm_8072014C;
void playerStateLaunched(void);


extern f32 D_global_asm_80753CD0[];

extern f32 D_global_asm_80753250[];
void playerStateDamageFallTumble(void);
void playerApproachAirVelocity(void);
void playerUpdateAirTumble(void);
void playerClearPitchRollFlags(Actor *actor);
void playerStateCutsceneIdle(void);


extern f32 gKongHoldPutDownAngles[];


extern EffectGridAsset D_global_asm_8071FC8C;
void playerStateTransformSparkles(void);
void playerStatePonytailFloat(void);
void playerStatePonytailTwirl(void);
void playerStateHoldMoveRamp(void);
void playerStateThrowCarried(void);
void playerStateHoldPickup(void);
void playerStateCrouch(void);
void playerStateCrawl(void);
void playerStateHoldWalk(void);
void playerStateHoldRun(void);
void playerStateHoldIdle(void);


extern f32 gKongHoldReleaseSpeeds[];

extern f32 gKongHoldReleaseDecels[];

extern f32 gKongHoldPutDownOffsets[];
void playerStateHoldPutDown(void);


extern f32 gKongHoldThrowOffsets[];

extern f32 gKongHoldThrowAngles[];
void playerStateHoldThrow(void);
void playerStateHoldJump(void);
void playerInputUpdate12(void);


extern s16 gKongTurnRate[];
void playerStateWalkToDestPoint(void);
void playerStateWarpFade(void);
void playerStateWarpPad(void);


extern EffectGridAsset D_global_asm_8071FC58;

extern EffectGridAsset gEffectSpriteSparkleGreen;
void playerStateKnockbackTumble(void);
void playerStateWarpShrink(void);
void playerStepForwardSpeedTowardTarget(f32 step);


extern s16 D_80753C84[];

extern f32 gKongPathAccelUp[];

extern f32 gKongPathAccelDown[];

extern f32 gKongPathAccelNeutral[];
void playerStateSwingHang(void);
void playerStateSwingLeap(void);
void playerFindClosestTargetActor(void);


extern s16 D_80753CA4[];
void playerStateMapPathHang(void);


extern f32 gKongKnockbackSpeeds[];
void playerStateMapPathJumpOff(void);


extern f32 D_global_asm_80753D70[];

extern f32 D_global_asm_80753D8C[];

extern s16 D_global_asm_80753DA8[];

extern s16 D_global_asm_80753DB8[];
void playerStateLedgeHang(void);


void playerStateLedgeClimb(void) {
    f32 nodeZ;
    f32 nodeY;
    f32 nodeX;
    f32 heightDelta;
    f32 ledgeY;
    f32 nodeHeight;

    gCurrentActorPointer->speedY = 0.0f;
    gCurrentActorPointer->speedXZ = 0.0f;
    handleInputsForControlState(1);
    if (playerProbeLedgeAhead(gCurrentActorPointer, &ledgeY, 1, 15.0f) != 0) {
        extra_player_info_pointer->ledgeY = ledgeY;
    }
    if (extra_player_info_pointer->ledgeY < extra_player_info_pointer->prevLedgeY) {
        heightDelta = extra_player_info_pointer->prevLedgeY - extra_player_info_pointer->ledgeY;
    } else {
        heightDelta = -(extra_player_info_pointer->prevLedgeY - extra_player_info_pointer->ledgeY);
    }
    if (heightDelta > 20.0) {
        playerEnterFall(gCurrentActorPointer);
        renderActor(gCurrentActorPointer, 0);
        return;
    }
    extra_player_info_pointer->prevLedgeY = extra_player_info_pointer->ledgeY;
    gCurrentActorPointer->flags |= 0x08000000;
    renderActor(gCurrentActorPointer, 0);
    actorCheckBoundsAndMotion(gCurrentActorPointer);
    switch (gCurrentActorPointer->subState) {
    case PLAYER_STEP_ENTRY:
        switch (gCurrentActorPointer->actorType) {
        case ACTOR_PLAYER_LANKY:
            if (gCurrentActorPointer->sub4->model->frame < 25.0f) {
                getBonePosition(gCurrentActorPointer, 7, &nodeX, &nodeY, &nodeZ);
                nodeHeight = nodeY - gCurrentActorPointer->y;
                gCurrentActorPointer->y = extra_player_info_pointer->ledgeY - nodeHeight;
            }
            if (gCurrentActorPointer->sub4->model->frame < 25.0f) {
                gCurrentActorPointer->x = extra_player_info_pointer->wallContactX;
                gCurrentActorPointer->z = extra_player_info_pointer->wallContactZ;
            } else if (gCurrentActorPointer->sub4->model->frame < 31.0f) {
                gCurrentActorPointer->moveYaw = gCurrentActorPointer->yaw;
                gCurrentActorPointer->speedXZ = 70.0f;
                gCurrentActorPointer->y = extra_player_info_pointer->ledgeY;
            } else {
                gCurrentActorPointer->y = extra_player_info_pointer->ledgeY;
            }
            break;
        case ACTOR_PLAYER_TINY:
            if (gCurrentActorPointer->sub4->model->frame < 17.0f) {
                getBonePosition(gCurrentActorPointer, 7, &nodeX, &nodeY, &nodeZ);
                nodeHeight = nodeY - gCurrentActorPointer->y;
                gCurrentActorPointer->y = extra_player_info_pointer->ledgeY - nodeHeight;
            }
            if (gCurrentActorPointer->sub4->model->frame < 19.0f) {
                gCurrentActorPointer->x = extra_player_info_pointer->wallContactX;
                gCurrentActorPointer->z = extra_player_info_pointer->wallContactZ;
            } else if (gCurrentActorPointer->sub4->model->frame < 29.0f) {
                gCurrentActorPointer->moveYaw = gCurrentActorPointer->yaw;
                gCurrentActorPointer->speedXZ = 40.0f;
                gCurrentActorPointer->y = extra_player_info_pointer->ledgeY;
            } else {
                gCurrentActorPointer->y = extra_player_info_pointer->ledgeY;
            }
            break;
        case ACTOR_PLAYER_DONKEY:
            getBonePosition(gCurrentActorPointer, 7, &nodeX, &nodeY, &nodeZ);
            nodeHeight = nodeY - gCurrentActorPointer->y;
            gCurrentActorPointer->y = extra_player_info_pointer->ledgeY - nodeHeight;
            if (gCurrentActorPointer->sub4->model->frame > 16.0f) {
                gCurrentActorPointer->moveYaw = gCurrentActorPointer->yaw;
                gCurrentActorPointer->y = extra_player_info_pointer->ledgeY;
                gCurrentActorPointer->speedXZ = 30.0f;
            } else {
                gCurrentActorPointer->x = extra_player_info_pointer->wallContactX;
                gCurrentActorPointer->z = extra_player_info_pointer->wallContactZ;
            }
            break;
        case ACTOR_PLAYER_CHUNKY:
        case ACTOR_PLAYER_KRUSHA:
            if (gCurrentActorPointer->sub4->model->frame < 18.0f) {
                getBonePosition(gCurrentActorPointer, 7, &nodeX, &nodeY, &nodeZ);
                nodeHeight = nodeY - gCurrentActorPointer->y;
                gCurrentActorPointer->y = extra_player_info_pointer->ledgeY - nodeHeight;
                gCurrentActorPointer->x = extra_player_info_pointer->wallContactX;
                gCurrentActorPointer->z = extra_player_info_pointer->wallContactZ;
            } else if (gCurrentActorPointer->sub4->model->frame < 26.0f) {
                gCurrentActorPointer->moveYaw = gCurrentActorPointer->yaw;
                gCurrentActorPointer->speedXZ = 50.0f;
                gCurrentActorPointer->y = extra_player_info_pointer->ledgeY;
            } else {
                if (extra_player_info_pointer->ledgeY < gCurrentActorPointer->floorY) {
                    heightDelta = gCurrentActorPointer->floorY - extra_player_info_pointer->ledgeY;
                } else {
                    heightDelta = -(gCurrentActorPointer->floorY - extra_player_info_pointer->ledgeY);
                }
                if (heightDelta >= 20.0) {
                    playerEnterFall(gCurrentActorPointer);
                } else {
                    gCurrentActorPointer->y = gCurrentActorPointer->floorY;
                }
            }
            break;
        default:
            getBonePosition(gCurrentActorPointer, 7, &nodeX, &nodeY, &nodeZ);
            nodeHeight = nodeY - gCurrentActorPointer->y;
            gCurrentActorPointer->y = extra_player_info_pointer->ledgeY - nodeHeight;
            if (gCurrentActorPointer->sub4->model->frame > 14.0f) {
                gCurrentActorPointer->moveYaw = gCurrentActorPointer->yaw;
                gCurrentActorPointer->speedXZ = 10.0f;
                gCurrentActorPointer->y = extra_player_info_pointer->ledgeY;
            } else {
                gCurrentActorPointer->x = extra_player_info_pointer->wallContactX;
                gCurrentActorPointer->z = extra_player_info_pointer->wallContactZ;
            }
            break;
        }
        playerApplyMotion();
        break;
    case LEDGE_CLIMB_STEP_FINISH:
        playerApplyMotion();
        if (extra_player_info_pointer->ledgeY < gCurrentActorPointer->floorY) {
            heightDelta = gCurrentActorPointer->floorY - extra_player_info_pointer->ledgeY;
        } else {
            heightDelta = -(gCurrentActorPointer->floorY - extra_player_info_pointer->ledgeY);
        }
        if (heightDelta < 20.0) {
            gCurrentActorPointer->y = gCurrentActorPointer->floorY;
            gCurrentActorPointer->contactFlags |= 1;
            gCurrentActorPointer->speedY = -50.0f;
            playerResumeLocomotion(gCurrentActorPointer);
        } else {
            playerEnterFall(gCurrentActorPointer);
        }
        break;
    }
    renderActor(gCurrentActorPointer, 0);
    actorCheckWorldBounds(gCurrentActorPointer);
}
void playerStateCutsceneTransition(void);
void playerStateCutscenePause(void);
void playerStateBarrelBlast(void);
void playerStateResumeFromCutscene(void);


typedef struct G20Light {
    /* 0x00 */ f32 savedR;
    /* 0x04 */ f32 savedG;
    /* 0x08 */ f32 savedB;
    /* 0x0C */ Actor *effectActor;
    /* 0x10 */ Actor *owner;
    /* 0x14 */ s16 pitch;
    /* 0x16 */ s16 roll;
    /* 0x18 */ s32 chunk;
    /* 0x1C */ u8 pad1C[2];
    /* 0x1E */ u8 allFairies; // all 20 banana fairies found
} G20Light;
void playerStateDialogueWait(void);


extern u8 D_global_asm_80750AB8;
void playerStateDialogueHold(void);
void playerStateShrinkToPoint(void);
void playerStateGrowFromPoint(void);

#endif
