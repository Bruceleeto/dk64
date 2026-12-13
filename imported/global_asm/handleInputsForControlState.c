// handleInputsForControlState: C from the decomp_dk64 repo (its src/global/E4090_player_input.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_handleInputsForControlState
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/10E1D0_screen_transition.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/131B0_rumble.h"
#include "proto/global/133A90_prox_path.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/13A7A0_n_sndplayer.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2DE90_screen_wipe.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/5650_timer_queue.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/E4090_player_input.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/FCCD0_slot_queue.h"


extern Actor *gCurrentActorPointer;

extern Actor *gLastSpawnedActor;

extern Actor *gCurrentPlayer;

extern Actor *gPlayerPointer;

extern u8 cc_number_of_players;

extern u8 cc_player_index;

extern PlayerState *extra_player_info_pointer;

extern s16 D_global_asm_807FD584;
void playerHolsterGun(Actor *actor, PlayerState *state, u8 isFirstPerson);
void playerDrawGun(Actor *actor, PlayerState *state, u8 isFirstPerson);
void playerToggleGun(Actor *actor, PlayerState *state, u8 isFirstPerson);
void mathAngleStepToward(s16 *angle, s16 target, s16 rate);
void mathAngleStepTowardThreshold(s16 *angle, s16 target, s16 step, s16 threshold);
void mathAngleStepForward(s16 *angle, s16 target, s16 step);





typedef struct PlayerInputHandlers {
    void (*fn[17])(void);
} PlayerInputHandlers;
#define INPUT_MAX(a, b) ((a) > (b) ? (a) : (b))
#define INPUT_MIN(a, b) ((a) < (b) ? (a) : (b))


extern PlayerStruct *character_change_array;

extern OSContPad *D_global_asm_807ECDEC;

extern u16 D_global_asm_807ECDF0;
extern u16 D_global_asm_80750FF0[2];
extern f32 sZInteractRadiusType3D;
extern f32 sLaneBrakeMaxSpeed;
extern f32 sLaneSteerScale;
extern f32 sHeldActorVineSpeed;
extern PlayerInputHandlers D_global_asm_80751004[107];


s32 handleInputsForControlState(s32 handlerSet) {
    f32 minSq;
    f32 maxSq;
    f32 tmp;
    f32 mag;
    s32 pad;
    s32 i;
    s32 prevState;
    s16 angle;

    prevState = gCurrentPlayer->state;
    D_global_asm_807FD610[cc_player_index].heldButtons = inputRemapButtons(D_global_asm_807ECDEC->button, D_global_asm_80750FF0);
    D_global_asm_807FD610[cc_player_index].pressedButtons = inputRemapButtons(D_global_asm_807ECDF0, D_global_asm_80750FF0);
    if (extra_player_info_pointer->stateFlags2 & 0x20) {
        D_global_asm_807FD610[cc_player_index].heldButtons = 0;
        D_global_asm_807FD610[cc_player_index].pressedButtons = 0;
    }
    D_global_asm_807ECDEC->stick_x = INPUT_MIN(INPUT_MAX(D_global_asm_807ECDEC->stick_x, -80), 80);
    D_global_asm_807ECDEC->stick_y = INPUT_MIN(INPUT_MAX(D_global_asm_807ECDEC->stick_y, -80), 80);
    D_global_asm_807FD610[cc_player_index].stickX = D_global_asm_807ECDEC->stick_x;
    D_global_asm_807FD610[cc_player_index].stickY = D_global_asm_807ECDEC->stick_y;
    if (extra_player_info_pointer->stateFlags2 & 0x20) {
        D_global_asm_807FD610[cc_player_index].stickX = 0;
        D_global_asm_807FD610[cc_player_index].stickY = 0;
    }
    if (extra_player_info_pointer->stateFlags & 0x100) {
        D_global_asm_807FD610[cc_player_index].stickX = D_global_asm_807FD610[cc_player_index].stickX * 0.5;
        D_global_asm_807FD610[cc_player_index].stickY = D_global_asm_807FD610[cc_player_index].stickY * 0.5;
    }
    if (extra_player_info_pointer->stateFlags & 0x80) {
        D_global_asm_807FD610[cc_player_index].stickX = -D_global_asm_807FD610[cc_player_index].stickX;
        D_global_asm_807FD610[cc_player_index].stickY = -D_global_asm_807FD610[cc_player_index].stickY;
    }
    if (D_global_asm_807FD610[cc_player_index].stickX > 0) {
        D_global_asm_807FD610[cc_player_index].stickAbsX = D_global_asm_807FD610[cc_player_index].stickX;
    } else {
        D_global_asm_807FD610[cc_player_index].stickAbsX = -D_global_asm_807FD610[cc_player_index].stickX;
    }
    if (D_global_asm_807FD610[cc_player_index].stickY > 0) {
        D_global_asm_807FD610[cc_player_index].stickAbsY = D_global_asm_807FD610[cc_player_index].stickY;
    } else {
        D_global_asm_807FD610[cc_player_index].stickAbsY = -D_global_asm_807FD610[cc_player_index].stickY;
    }
    if (D_global_asm_807FD610[cc_player_index].stickAbsX < 5 && D_global_asm_807FD610[cc_player_index].stickAbsY < 5) {
        D_global_asm_807FD610[cc_player_index].stickX = 0;
        D_global_asm_807FD610[cc_player_index].stickAbsX = 0;
        D_global_asm_807FD610[cc_player_index].stickY = 0;
        D_global_asm_807FD610[cc_player_index].stickAbsY = 0;
    }
    if (D_global_asm_807FD610[cc_player_index].stickAbsX < 2) {
        D_global_asm_807FD610[cc_player_index].stickX = 0;
        D_global_asm_807FD610[cc_player_index].stickAbsX = 0;
    }
    if (D_global_asm_807FD610[cc_player_index].stickAbsY < 2) {
        D_global_asm_807FD610[cc_player_index].stickY = 0;
        D_global_asm_807FD610[cc_player_index].stickAbsY = 0;
    }
    minSq = D_global_asm_807FD610[cc_player_index].stickAbsX * D_global_asm_807FD610[cc_player_index].stickAbsX;
    maxSq = D_global_asm_807FD610[cc_player_index].stickAbsY * D_global_asm_807FD610[cc_player_index].stickAbsY;
    mag = sqrtf(minSq + maxSq);
    if (maxSq < minSq) {
        tmp = minSq;
        minSq = maxSq;
        maxSq = tmp;
    }
    if (maxSq != 0.0f) {
        tmp = 1.0 - (minSq / maxSq) * 0.15;
        mag *= tmp;
    }
    if (mag > 70.0f) {
        mag = 70.0f;
    }
    D_global_asm_807FD610[cc_player_index].stickMagDelta = mag - D_global_asm_807FD610[cc_player_index].stickMag;
    D_global_asm_807FD610[cc_player_index].stickMag = mag;
    if (mag != 0.0f) {
        D_global_asm_807FD610[cc_player_index].stickHeldFrames = 0;
        D_global_asm_807FD610[cc_player_index].stickMagNorm = (mag - 5.0f) / 65.0f;
    } else {
        D_global_asm_807FD610[cc_player_index].stickMagNorm = 0.0f;
        D_global_asm_807FD610[cc_player_index].stickHeldFrames++;
    }
    if (mag != 0.0f) {
        angle = mathAtan2(D_global_asm_807FD610[cc_player_index].stickX, -D_global_asm_807FD610[cc_player_index].stickY) * 4096.0f / 6.2831855f;
        D_global_asm_807FD610[cc_player_index].stickAngle = (character_change_array[cc_player_index].camYawInt + angle) & 0xFFF;
    } else {
        angle = D_global_asm_807FD610[cc_player_index].stickAngleHistory[0];
    }
    for (i = 3; i != 0; i--) {
        D_global_asm_807FD610[cc_player_index].stickAngleHistory[i] = D_global_asm_807FD610[cc_player_index].stickAngleHistory[i - 1];
        D_global_asm_807FD610[cc_player_index].stickMagHistory[i] = D_global_asm_807FD610[cc_player_index].stickMagHistory[i - 1];
    }
    D_global_asm_807FD610[cc_player_index].stickAngleHistory[0] = angle;
    D_global_asm_807FD610[cc_player_index].stickMagHistory[0] = mag;
    D_global_asm_80751004[handlerSet].fn[1]();
    if (D_global_asm_807FD610[cc_player_index].heldButtons & 0x1000) {
        D_global_asm_80751004[handlerSet].fn[0]();
    }
    if (D_global_asm_807FD610[cc_player_index].heldButtons & 0x8000) {
        D_global_asm_80751004[handlerSet].fn[2]();
    } else {
        D_global_asm_80751004[handlerSet].fn[5]();
    }
    if (D_global_asm_807FD610[cc_player_index].heldButtons & 0x4000) {
        D_global_asm_80751004[handlerSet].fn[3]();
    } else {
        D_global_asm_80751004[handlerSet].fn[6]();
    }
    if (D_global_asm_807FD610[cc_player_index].heldButtons & 0x2000) {
        D_global_asm_80751004[handlerSet].fn[4]();
    } else {
        D_global_asm_80751004[handlerSet].fn[7]();
    }
    if (D_global_asm_807FD610[cc_player_index].heldButtons & 0x10) {
        D_global_asm_80751004[handlerSet].fn[9]();
    } else {
        D_global_asm_80751004[handlerSet].fn[11]();
    }
    if (D_global_asm_807FD610[cc_player_index].heldButtons & 0x20) {
        D_global_asm_80751004[handlerSet].fn[8]();
    }
    if (D_global_asm_807FD610[cc_player_index].heldButtons & 8) {
        D_global_asm_80751004[handlerSet].fn[12]();
    }
    if (D_global_asm_807FD610[cc_player_index].heldButtons & 4) {
        D_global_asm_80751004[handlerSet].fn[15]();
    }
    if (D_global_asm_807FD610[cc_player_index].heldButtons & 2) {
        D_global_asm_80751004[handlerSet].fn[13]();
    }
    if (D_global_asm_807FD610[cc_player_index].heldButtons & 1) {
        D_global_asm_80751004[handlerSet].fn[14]();
    }
    D_global_asm_80751004[handlerSet].fn[16]();
    return gCurrentPlayer->state - prevState;
}
u16 inputRemapButtons(u16 buttons, u16 *map);
f32 mathScaleByAngleDeltaCos(f32 value, s16 from, s16 to);
void playerProjectMoveSpeedOntoAngle(s16 angle);
void playerClearMoveTarget(void);
void playerUpdateMoveTargetFromStick(void);
void playerInputUpdateStickFacingYaw(void);
void playerInputUpdateStickFacingYawSlow(void);
f32 inputLerpByStickAbsX(f32 from, f32 to);
f32 inputLerpByStickAbsY(f32 from, f32 to);
void playerInputUpdateStickMoveTarget(void);
void playerStepYawTowardTarget(void);
void playerStepYawTowardAngle(void);
void playerInputUpdateFacingYawNormal(void);
void playerInputUpdateFacingYawOffset(void);




extern f32 gKongPathForwardMinSpeeds[];

extern f32 gKongPathForwardMaxSpeeds[];

extern f32 gKongPathBackMinSpeeds[];

extern f32 gKongPathBackMaxSpeeds[];

extern f32 gKongLedgeShimmyMinSpeeds[];

extern f32 gKongLedgeShimmyMaxSpeeds[];

extern u16 *D_global_asm_807FBB54;
void playerInputUpdateMoveTargetClamped(void);
void playerInputUpdateMoveTargetWithDeadzone(void);
void playerTurnByStickX(void);
void playerInputUpdateMoveTargetWithDeadzone2(void);
void playerPathMoveByStickYAndTurn(void);
void playerPathMoveByStickY(void);
void playerClampYawToArc(void);
void playerSetMoveSpeedFromStickX(void);
void playerStepYawAndProjectSpeed(void);
void playerInputNoop(void);



extern SchedStruct D_global_asm_80767A40;

extern f32 D_global_asm_807531FC[];

extern f32 D_global_asm_80753250[];

extern f32 D_global_asm_807535CC[];
void playerInputHandleAButtonSlopeJump(void);
void playerInputHandleAButtonState0(void);
void playerInputHandleAButtonJump(void);
void playerInputHandleAButtonState17(void);
void playerInputHandleAButtonGravity(void);
void playerInputHandleAButtonState41(void);


extern s32 current_map;
void playerInputCheckBButtonChargeCallback(void);
void playerInputHandleAButtonState61(void);




extern EffectGridAsset D_global_asm_8071FBC8;

extern EffectGridAsset gEffectSpriteMuzzleFlash;

extern f32 gKongProjectileSpeed[];

extern s16 gKongMaxActiveProjectiles[];
void playerFireWeapon(u8 isFirstPerson, u8 force);
u8 actorTestNodeSegmentCollision(Actor *actor);
void playerInputToggleActiveState(Actor *actor);
u8 playerInputCanFireWeapon(void);
void playerInputHandlerCheckZAndTriggerState2C(void);
void playerFireWeaponIfOwned(void);
void playerFireWeaponFirstPerson(void);
void playerInputHandlerCheckBAndFireWeapon(void);


extern s16 gKongCrouchTurnRate[];
void playerInputHandleZButtonCrouch(void);
void playerInputCheckZButtonResume(void);


extern f32 gKongCrouchHighJumpVelocityY[];

extern f32 gKongCrouchLeapVelocityY[];
void playerInputHandleAButtonKong(void);
void playerInputHandleAButtonSub17(void);
void playerInputHandleAButtonSub61(void);
void playerInputHandleAButtonSub58(void);
void playerFlipHeading180(void);



extern s16 gKongCannonLaunchSpeeds[];

extern f32 gKongCannonLaunchTimers[];
void playerInputInitCannonLaunch(void);
void playerInputHandleAButtonSub5A(void);
void playerInputUpdateCannonAim(void);
void playerInputClearVelocity(void);
void playerInputSetBaseGravity(void);



extern f32 gKongLightGravity[];
void playerInputStepCannonPitch(void);
void playerInputHandleCannonBButton(void);
void playerInputHandlerResumeDecel(void);
void playerInputStopSoundOnZRelease(void);
void playerInputResetCannonPitch(void);
void playerStepPitchAngleToward(f32 target);
void playerInputHandleStickAction(void);
void playerInputHandlerStartScript15(void);




extern f32 gKongMaxTierExitSpeeds[];

extern f32 D_global_asm_8075318C[];

extern f32 gKongUnderwaterPaddleDecelRate[];

extern s16 gKongUnderwaterPaddleTurnRate[];

extern s16 D_global_asm_8075380C[];

extern s16 D_global_asm_8075381C[];

extern s16 D_global_asm_8075382C[];

extern s16 D_global_asm_8075385C[];
void playerInputHandleBButtonGun(void);
s32 playerInputCheckBButtonTarget(void);
void playerInputHandleBButtonPunch(void);
void playerInputHandleBButtonSpecial(void);
void playerInputHandleZButtonInteract(void);
void playerInputHandleZButtonState4B(void);
void playerInputThrowHeldActor(void);
void playerInputHandleAButtonFire(void);
void playerInputHandleZButtonFire(void);
void playerInputHandleZButtonShoot(void);
void playerInputUpdateStickSwimming(void);
s32 actorAnyActiveHasFlag2000000(void);


extern s32 D_global_asm_807FBB68;
void playerInputCheckInstrumentPlayback(void);
u8 playerInputCheckTargetMoved(Actor *mob);
int playerIsOnOwnInstrumentPad(Actor *mob);



extern s32 D_global_asm_8076A094;

extern u8 gMapLoadCountdown;

extern f32 gKongHoverLaunchVelocityY[];

extern EffectGridAsset D_global_asm_8072014C;
s32 playerInputCheckMultiplayerPlayerTarget(void);
void playerInputStartTransitionToMap(s32 mapId, s32 fade, s32 unused);



extern u8 D_global_asm_80750AB8;
int playerInputCanSlam(void);
void playerInputCheckGroundPound(void);
void playerInputHandlerNoop1(void);
void playerInputHandlerNoop2(void);
void playerInputQueueCrouchCallback(void);
void playerInputQueueCrouchCallbackDirect(void);
void playerInputQueueGunState5F(void);
void playerInputQueueGunAimState60(void);
void playerInputHandleRButtonCameraLock(void);
void playerInputHandleRButtonReleaseCameraLock(void);


extern u8 D_global_asm_807FC8B9;

extern f32 D_global_asm_807FD888;
void playerInputRequestPause(void);




extern f32 D_global_asm_80753988[];

extern s16 gKongStickTurnRates[];

extern f32 gKongUnderwaterEntryThrustSpeeds[];

extern f32 gKongSurfaceStrokeSpeeds[];

extern f32 gKongSurfaceStrokeRepeatSpeeds[];

extern s16 gKongSurfaceStrokeFrames[];

extern s16 gKongSurfaceSwimThrustFrames[];

extern s16 gKongStickRollAngles[];
void playerInputRecordAPress(void);
void playerInputRecordBPress(void);
void playerInputCalculateStickForwardSpeed(void);
void playerInputCalculateStickTurnRate(void);


extern s16 gKongUnderwaterIdleTurnPitchAngles[];

extern s16 gKongUnderwaterIdleRollAngles[];
void playerInputStepTurnFacingAngle(void);
void playerInputUpdateStickTurnYaw(void);
void playerInputUpdateStickTurnYawFast(void);
void playerInputCalculateTurnStep(void);
void playerInputHandleAButtonJumpQueue(void);
void playerInputInitDashParams(void);
void playerInputCheckAButtonScriptTrigger(void);
void playerInputHandleBButtonDiveAttack(void);
void playerInputHandleBButtonRollingAttack(void);
void playerInputHandleBButtonSlideAttack(void);
void playerInputSetSubstate6(void);
void playerInputHandleBButtonComboPunch(void);
void playerInputHandleBButtonAttack(void);


typedef struct ClimbActorState {
    /* 0x00 */ s16 inputLocked;
    /* 0x02 */ s16 stickX;
    /* 0x04 */ u8 pad4[0x28];
    /* 0x2C */ f32 junctionBlend;
    /* 0x30 */ u8 pad30[4];
    /* 0x34 */ u8 *flagsPtr;
    /* 0x38 */ u8 pad38[6];
    /* 0x3E */ u8 climbSpeed;
    /* 0x3F */ u8 rung;
    /* 0x40 */ u8 prevRung;
    /* 0x41 */ u8 pad41;
    /* 0x42 */ u8 leanDir;
} ClimbActorState;
void playerInputHandleAButtonSuperJump(void);


extern f32 gKongUnderwaterDecelRates[];
void playerInputHandleAButtonSuperJump2(void);
void playerInputHandleBButtonDashAttack(void);
void playerInputHandleCDownFairyCheck(void);
u8 func_global_asm_806E770C(void);



extern s16 D_global_asm_8075386C[];

extern f32 D_global_asm_8075389C[];
void playerInputHandleCDownCameraSnap(void);
void playerInputSetCharacterDecelRate(void);
void playerInputResetDecelRate(void);
void playerInputSurfaceSwimBButtonNoop(void);
void playerInputHandleLadderClimb(void);
void playerInputUpdateLadderState(void);
void playerInputStepLadderClimb(void);


extern s16 gLadderJumpSpeed;
void playerInputCheckLadderTopOrBottom(void);


typedef struct LaneComponent {
    u8 lane;
    u8 targetLane;
    u8 pad2[2];
    u8 action;
    u8 pad5[3];
    f32 actionProgress;
    u8 padC[8];
    f32 boostAmount;
} LaneComponent;


typedef struct LaneActorState {
    u8 pad0[2];
    s16 stickInput;
    f32 throttle;
    f32 vineSpeed;
    f32 steer;
    f32 steerGain;
    u8 pad14[0xC];
    s32 braking;
    u8 pad24[1];
    u8 throttleHoldTimer;
    u8 pad26[3];
    u8 fireRequested;
    u8 pad2A[6];
    Actor *manager;
    u8 mode;
    u8 pad35[9];
    u8 targetSpeed;
    u8 pad3F[3];
    u8 stickDirection;
    u8 pad43[2];
    u8 inputLocked;
} LaneActorState;


typedef struct LaneActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ LaneComponent *component;
} LaneActor;
void playerInputRegisterAnimatedEffect(void);
void playerInputSetClimbTimer20(void);
void playerInputSetClimbTimer100(void);
void playerInputSetClimbTimer50(void);
void playerInputUpdateSteerAnim(LaneActorState *st, s32 idleAnim, s32 moveAnim);
void playerInputReadLaneSteer(LaneActor *actor, LaneActorState *st);
void playerInputUpdateHeldActorVineClimb(void);
void playerInputSetHeldActorVineSpeed(void);
void playerInputClearHeldActorVineSpeed(void);
void playerInputPlayHeldActorClimbSfx(void);
void playerInputScaleHeldActorVineClimb(void);
void playerInputHandleZButtonReleaseVehicleThrottle(void);
void playerInputHandleAButtonVehicleJump(void);
void playerInputHandleRButtonVehicleSharpTurn(void);
void playerInputHandleRButtonReleaseVehicleSharpTurn(void);
void playerInputStepLane(void);
void playerInputHandleZButtonLaneRaceThrottle(void);
void playerInputHandleZButtonReleaseLaneRaceThrottle(void);
void playerInputHandleAButtonLaneRaceFire(void);
void playerInputHandleZButtonRideCrouch(void);


typedef struct LockableActorState {
    /* 0x00 */ s16 locked;
} LockableActorState;




extern f32 gKongRideJumpVelocityY[];

extern s16 gKongDiveFrames[];

extern s16 gKongDiveAngles[];
void playerInputHandleZButtonReleaseRideCrouch(void);
void playerInputHandleAButtonJumpOff(void);
void playerInputHandleAButtonLadderJump(void);
void playerInputHandleRButtonFixedLook(void);
void playerInputHandleBButtonSurfaceCharge(void);
void playerInputHandleBButtonUnderwaterCharge(void);
void playerInputDiveFromSurface(void);


extern s16 D_global_asm_8075388C[];

extern s16 D_global_asm_807538C8[];
s32 playerInputPostUpdate(void);
void playerInputTryEnterFairyCamera(s16 callbackId);
void playerInputTryEnterFairyCameraOnLand(void);
void playerInputHandleCDownFairyCamera(void);
void playerLeaveFairyCamera(PlayerState *ps);
void playerInputHandleCUpLeaveFairyCamera(void);
void playerInputHandleCDownLeaveFairyCamera(void);
void playerInputHandleZButtonLeaveFairyCamera(void);
void playerInputTakeFairyPhoto(s32 newState);
void playerInputHandleBButtonFairyPhoto(void);
void playerInputHandleBButtonFairyPhotoInWater(void);
s32 playerTryEnterViewMode(s16 callbackId, u8 param1, u8 param2);
void playerInputHandleCUpCameraZoomIn(void);
void playerInputHandleCLeftEnterFirstPerson(void);
void playerInputHandleCUpMode7(void);
void playerInputHandleCUpEnterFirstPersonInWater(void);
void playerInputCycleCameraZoom(void);
void playerInputCamRotateLeft(void);
void playerInputCamRotateRight(void);
f32 aimStickSpeedScale(void);
void cameraZoomIn(void);
void cameraZoomOut(void);
void cameraZoomStopSound(void);
void playerInputPostUpdateFirstPerson(void);
void playerInputUpdateStickFirstPersonAim(void);
void aimUpdateFromStick(void);
void playerInputHandleAButtonAimRight(void);
void playerInputHandleBButtonAimLeft(void);
void playerInputHandleAButtonAimUp(void);
void playerInputHandleBButtonAimDown(void);
void playerInputHandleCUpLeaveFirstPerson(void);
void playerInputHandleCDownLeaveFirstPerson(void);
void playerInputHandleCUpLeaveFirstPersonInWater(void);
void playerInputHandleCDownLeaveFirstPersonInWater(void);
void playerLeaveViewMode(Actor *actor, u8 isFirstPerson);


typedef struct LinkedComponent {
    /* 0x00 */ u8 pad0[0xE];
    /* 0x0E */ u8 mode;
} LinkedComponent;


typedef struct LinkedComponentActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ LinkedComponent *component;
} LinkedComponentActor;
void playerInputHandleAButtonShopConfirm(void);
void playerInputHandleBButtonShopDecline(void);
void playerInputHandleAButtonGroundJump(void);
void playerInputHandleBButtonPulse(void);
void playerInputWiggleOffStatusEffect(void);
void playerInputHandleAButtonReelGame(void);
void playerInputHandlerNoop3(void);
void playerInputHandleCUpRotate120(void);
void playerInputHandleCDownRotateMinus120(void);

#endif
