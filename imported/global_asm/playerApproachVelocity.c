// playerApproachVelocity: C from the decomp_dk64 repo (its src/global/CEAE0_player_update.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_playerApproachVelocity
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
void playerUpdateHorizontalVelocity(u8 apply);



void playerApproachVelocity(s16 yaw, f32 speed, f32 maxSpeed) {
    f32 vA;
    f32 vB;
    f32 cur;
    f32 tgt;
    f32 dist;
    f32 rate;
    f32 lim1;
    f32 lim2;
    f32 f;
    s16 d;
    s16 prev;
    s16 wrap;

    if (gCurrentActorPointer->speedXZ == 0.0f) {
        gCurrentActorPointer->moveYaw = yaw;
    }
    prev = gCurrentActorPointer->moveYaw;
    f = 0.0f;
    if (gCurrentActorPointer->contactFlags & 1) {
        rate = extra_player_info_pointer->airAccel * (extra_player_info_pointer->traction * 3 + 100) / 400.0f;
        if (extra_player_info_pointer->sharpTurn != 0) {
            d = (yaw - prev) & 0xFFF;
            wrap = d;
            if (d > 0x800) {
                wrap = 0x1000 - d;
            }
            f = extra_player_info_pointer->traction * ((f32)wrap / 2048) / 100.0f;
        }
    } else {
        rate = extra_player_info_pointer->airAccel;
    }
    cur = mathSinF(prev) * gCurrentActorPointer->speedXZ;
    tgt = mathSinF(yaw) * speed;
    if (f != 0.0f) {
        if (cur < tgt) {
            dist = tgt - cur;
        } else {
            dist = -(tgt - cur);
        }
        dist = dist * ((extra_player_info_pointer->traction * 63.0 + 100.0) / 6400.0);
        lim1 = (dist - rate) * f + rate;
    } else {
        if (0.0f < mathSinF(yaw) * rate) {
            lim1 = mathSinF(yaw) * rate;
        } else {
            lim1 = -(mathSinF(yaw) * rate);
        }
        if (0.0f < mathCosF(yaw) * rate) {
            lim2 = mathCosF(yaw) * rate;
        } else {
            lim2 = -(mathCosF(yaw) * rate);
        }
    }
    vA = mathApproachF32(cur, tgt, lim1);
    cur = mathCosF(prev) * gCurrentActorPointer->speedXZ;
    tgt = mathCosF(yaw) * speed;
    if (f != 0.0f) {
        if (cur < tgt) {
            dist = tgt - cur;
        } else {
            dist = -(tgt - cur);
        }
        dist = dist * ((extra_player_info_pointer->traction * 63.0 + 100.0) / 6400.0);
        lim2 = (dist - rate) * f + rate;
    }
    vB = mathApproachF32(cur, tgt, lim2);
    gCurrentActorPointer->speedXZ = sqrtf(vA * vA + vB * vB);
    if (maxSpeed < gCurrentActorPointer->speedXZ) {
        gCurrentActorPointer->speedXZ = maxSpeed;
    }
    if (gCurrentActorPointer->speedXZ != 0.0) {
        gCurrentActorPointer->moveYaw = mathAtan2(vA, vB) * 4096.0 / 6.2831855f;
    }
}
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
