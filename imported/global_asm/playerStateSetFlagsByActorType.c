// playerStateSetFlagsByActorType: C from the decomp_dk64 repo (its src/global/EFDC0_player_state_enter.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_playerStateSetFlagsByActorType
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "race.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/5E020_hash_table.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/8D3E0_actor_list.h"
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

extern u8 cc_number_of_players;

extern u8 cc_player_index;

extern PlayerState *extra_player_info_pointer;

extern s16 D_global_asm_807FD584;

extern s32 current_map;


extern PlayerStruct *character_change_array;


/* Arguments for the next queued player-state callback (playerStateSetCallbackParameters). */
typedef struct EfCallbackParams {
    /* 0x00 */ s32 param0; // cutscene command 0x73's a, playerTryEnterViewMode's view mode, callback 0x2F
                           // playerTakeQueuedDamage's amount; copied to queuedParam0
    /* 0x04 */ s32 param1;
    /* 0x08 */ s32 param2;
} EfCallbackParams;


extern EfCallbackParams gPlayerStateCallbackParams;
s32 setAction(s16 priority, Actor *actor, u8 player);
void playerStateSetCallbackParameters(s32 unused, s32 param0, s32 param1, s32 param2);
extern void (*gPlayerStateCallbacks[])(void);
void playerStateDispatchQueuedCallback(void);
void playerStateInitApproachVelocity(void);
void playerStateEnterCrouchExit(void);
s32 playerCanTakeHit(Actor *actor);
void playerStateInitState23(void);
void playerStateInitState5F(void);
void playerStateInitState60(void);
void playerStateInitLaunchParams(void);
void playerStateInitTumble(void);
void playerEnterViewModeCommon(void);
void playerStateEnterFirstPerson(void);
void playerStateEnterFairyCamera(void);
void playerStateEnterFirstPersonSwim(void);
void playerStateEnterFairyCameraSwim(void);
void playerStateEnterState4F(void);
void playerStateEnterStunState1(void);
void playerStateEnterKnockbackState6(void);
void playerStateEnterElectrocute(void);
void playerStateEnterSquish(void);
void playerStateSetFlag8(void);
void playerStateInitKongAction69(void);
void func_80026004(RacePathState *, u8, f32);
void playerStateBoostRiddenRacer(void);
void playerStateAdjustUpwardVelocity200(void);
void playerStateAdjustUpwardVelocity300(void);
void playerStateInitAnimalTransformation(void);
void playerStateInitKongAction78(void);
void playerStateDropAndResume(void);


extern ModelSlot *D_global_asm_807F6000;

extern s16 gKongDiveFrames[];

extern s16 gKongDiveAngles[];
void playerStateEnterFlattened(void);
void playerStateEnterSlideSlope(void);
void playerStateEnterFrozen(void);
void playerStateEnterState3C(void);


extern f32 gKongMaxTierEnterSpeeds[];

extern f32 D_global_asm_807531FC[];

extern f32 gKongArcContactTargetSpeed[];

extern f32 gKongArcContactAirAccel[];

extern s16 gKongArcContactTurnRate[];

extern f32 gKongWaterJumpVelocityY[];

extern f32 gKongWaterJumpAirAccel[];

extern f32 gKongWaterJumpDecelRates[];

extern f32 D_global_asm_80753D70[];

extern f32 D_global_asm_80753D8C[];

extern SchedStruct D_global_asm_80767A40;

extern f32 D_global_asm_80753250[];

extern s16 D_global_asm_8075388C[];

extern s16 D_global_asm_807538D8[];

extern s16 D_global_asm_807538E8[];

extern s16 D_global_asm_807538F8[];

extern f32 D_global_asm_80753988[];

extern s16 D_global_asm_807539FC[];

extern f32 D_global_asm_80753A5C[];
void playerStateEnterWaterFromAir(void);
void playerStateEnterWaterJump(void);
void playerStateEnterSwimExit(void);
void playerStateEnterHoldPickup(void);
void playerStateEnterGroundImpact(void);
void playerStateEnterAction24(void);
void playerStateEnterLedgeHang(void);
void playerStateEnterSwingHang(void);


extern s32 D_global_asm_807FBB68;

extern f32 D_global_asm_807535CC[];

extern s16 D_global_asm_8075380C[];
void playerStateEnterMapPathHang(void);
void playerStateEnterState17(void);
void playerStateTakeHitAndDamage(void);
void playerStateEnterState10(void);
void playerStateEnterState11(void);


extern s16 gKongSlideLaunchGravityDelays[];

extern s16 gKongSlideLaunchSpeedSteps[];

extern s16 gKongSlideLaunchSpeedMax[];
void playerStateEnterState12(void);
void playerStateEnterState29(void);
void playerStateEnterLaunchWait(void);


extern s16 D_global_asm_807530B0[];
#define ABSF(x) ((x) > 0.0f ? (x) : -(x))
void playerStateDamageTargetCheck(void);
void playerStateDamageCheck4(void);
void playerStatePlayFirstAnimalCutscene(u16 damageType);
void playerStatePlayFirstUseCutscene(Actor *attacker);
void playerStateSetLaunchVelocity(void);
void playerRevertToSavedKong(void);
void playerStateThrowHeldActorAndResume(void);
void playerStateThrowHeldActorWithScript(void);
void playerStateEnterDamageTake(void);
void playerStateEnterLongFall(void);
void playerStateEnterFellOut(void);
void playerStateDamageSelector(void);
void playerTakeFallDamage(void);
void playerStateStopSfxAndClearCarried(void);
void playerStateEnterFallAndSetGravity(void);
void playerStateEnterWarpPad(void);
void playerStateEnterFadeWarp(void);
void playerStateEnterWarpShrink(void);
void playerStateDamageCheck(void);
void playerTakeQueuedDamage(void);
void playerStateCutsceneDamageCheck(void);
void playerStateDamageCheck5(void);
void playerStateTakeDamageAndDrop(void);
void playerStateDamageCheck2(void);
void playerStateDamageCheck3(void);


extern f32 D_global_asm_80753024[], D_global_asm_80753040[], D_global_asm_8075305C[], D_global_asm_80753078[];

extern s16 D_global_asm_807530D0[], D_global_asm_807530E0[], D_global_asm_80753160[], D_global_asm_8075386C[];

extern f32 D_global_asm_807530F0[], D_global_asm_8075310C[], D_global_asm_80753128[], D_global_asm_80753144[], D_global_asm_8075389C[];
void playerTakeDamage(s16 damage);
void playerStateEnterDamageReaction(void);
void playerStateEnterDamageReaction2(void);
void playerStateSetCartDamage(void);
void playerStateEnterBarrelBlast(void);


typedef struct EfKongScriptIds {
    u16 values[5];
} EfKongScriptIds;


extern const EfKongScriptIds gKongNewMoveScriptIds;
void playerStateSpawnParticles(void);
void playerStateStopChannelAndClearCarried(void);
void playerStateDropHeldActor(void);
void playerStateDropHeldActorAndScript(void);
void playerStateDropHeldActorSetKong(void);
void playerStateDropHeldActorSetKong2(void);
void playerStateNoop1(void);
void playerStateNoop2(void);
void playerStateEnterMpEliminated(void);
void playerStateClearCarriedSetFlags(void);
void playerStateLockMovementAndResume(void);
void playerStateEnterCutscenePause(void);
void playerStateClearCarriedAndCallF00BC(void);
void playerStateEnterClimbTree(void);
void playerStateEnterKnockbackState(void);
void playerStateEnterPulseForm(void);


void playerStateSetFlagsByActorType(void) {
    s32 camPath;

    /* The original leaves camPath unset on the default path (other actor types); playCutscene reads it. */
    switch (gCurrentPlayer->actorType) {
    case ACTOR_PLAYER_DONKEY:
        camPath = 7;
        break;
    case ACTOR_PLAYER_DIDDY:
        camPath = 0;
        break;
    case ACTOR_PLAYER_LANKY:
        extra_player_info_pointer->stateFlags |= 0x100;
        camPath = 4;
        break;
    case ACTOR_PLAYER_TINY:
        if (character_change_array[cc_player_index].sizeMode == PLAYER_SIZE_NORMAL) {
            camPath = 8;
        } else {
            camPath = 0x1F;
        }
        break;
    case ACTOR_PLAYER_CHUNKY:
        camPath = 9;
        break;
    default: // ORIG: own default block at +0x16c..+0x190 (character_change_array[cc_player_index] address, 10 insns) before the join +0x194, reached by the bound check beqz at +0x1c; each case keeps its own copy (playerStateSetFlagsByActorType 0x5304)
        break;
    }
    gCurrentPlayer->yaw = mathAngleBetweenPoints2D(character_change_array[cc_player_index].camX, character_change_array[cc_player_index].camZ,
                                                  gCurrentPlayer->x, gCurrentPlayer->z);
    if (D_global_asm_807FBB68 & 2) {
        extra_player_info_pointer->stateFlags &= ~0x100;
        playActorAnimation(gCurrentPlayer, 0x165);
    } else {
        if (gCurrentPlayer->state != 0x56) {
            playCutscene(gCurrentPlayer, camPath, 5);
        }
        playAnimation(gCurrentPlayer, 0x5A);
    }
    gCurrentPlayer->state = PLAYER_STATE_PLAY_INSTRUMENT;
    gCurrentPlayer->subState = 0;
}
void playerStateEnterFairyReward(void);
void playerStateEnterShrinkToSavedPoint(void);
void playerStateEnterGrowFromSavedPoint(void);
void playerStateEnterBoostedJump(void);
void playerStateEnterSlideBrake(void);
void playerStateEnterSlideReverse(void);
extern const EfKongScriptIds gKongNewMoveScriptIds;

#endif
