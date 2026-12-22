// playerTakeDamage: C from the decomp_dk64 repo (its src/global/EFDC0_player_state_enter.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_playerTakeDamage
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


void playerTakeDamage(s16 damage) {
    s16 yaw;
    f32 depth;
    f32 deepThreshold;
    u8 isDeep;
    s32 isDead;
    s8 healthDelta;

    isDeep = 0;
    if (gCurrentPlayer->contactFlags & 4) {
        depth = gCurrentActorPointer->waterY - gCurrentActorPointer->floorY;
        if (character_change_array[cc_player_index].sizeMode == PLAYER_SIZE_NORMAL) {
            deepThreshold = D_global_asm_8075386C[D_global_asm_807FD584];
        } else {
            deepThreshold = D_global_asm_8075389C[D_global_asm_807FD584];
        }
        isDeep = deepThreshold < depth;
    }
    if (playerCanTakeHit(gCurrentPlayer) != 0) {
        sfxStopChannel(0x6B, 0);
        gCurrentPlayer->flags |= 4;
        extra_player_info_pointer->targetSpeed = D_global_asm_807531FC[D_global_asm_807FD584];
        gCurrentPlayer->contactFlags &= ~0x40;
        slotQueueCancel(SLOT_CAMERA_FILM, 1);
        if (extra_player_info_pointer->surfaceTimer == 0) {
            playerClearCarriedItemState();
            playerDropHeldActor(gCurrentPlayer);
            if ((extra_player_info_pointer->actor != NULL) &&
                ((extra_player_info_pointer->actor->actorType == ACTOR_MINECART) || (extra_player_info_pointer->actor->actorType == ACTOR_BONUS_MINECART) ||
                 (extra_player_info_pointer->actor->actorType == ACTOR_CHUNKY_MINECART) || (extra_player_info_pointer->actor->actorType == ACTOR_DONKEY_MINECART))) {
                extra_player_info_pointer->surfaceTimer = D_global_asm_807530E0[D_global_asm_807FD584];
                playActorAnimation(extra_player_info_pointer->actor, 0x292);
                sfxPlayScriptActorSoundForPlayer(gCurrentPlayer, 0x11, 0);
                if (extra_player_info_pointer->actor->actorType != ACTOR_BONUS_MINECART) {
                    behaviourAddSlotQueueValueB(3);
                }
            } else {
                isDead = 0;
                if (cc_number_of_players >= 2) {
                    if (playerHitSourceIsStale(character_change_array[cc_player_index].queuedState) == 0) {
                        return;
                    }
                    playerRecordHitSource(gCurrentPlayer, character_change_array[cc_player_index].queuedActor,
                                  character_change_array[cc_player_index].queuedState);
                    if ((mpIsMatchType(0) != 0) && (gCurrentPlayer->state == PLAYER_STATE_CROUCH) &&
                        (character_change_array[cc_player_index].queuedState != PLAYER_CALLBACK_HIT)) {
                        extra_player_info_pointer->effectTimer -= damage * 0xA;
                        if (extra_player_info_pointer->effectTimer < 0) {
                            extra_player_info_pointer->effectTimer = 0;
                        }
                        if (extra_player_info_pointer->effectTimer != 0) {
                            return;
                        }
                    }
                }
                if (((cc_number_of_players != 1) || (character_change_array[cc_player_index].queuedState != PLAYER_CALLBACK_LIGHT_HIT)) &&
                    (gameIsInDKTVMode() == 0)) {
                    healthDelta = playerResolveHitDamage(-damage, gCurrentPlayer);
                    if (healthDelta < 0) {
                        isDead = playerAddHealthDelta(cc_player_index, healthDelta);
                    }
                }
                if (isDead != 0) {
                    if (gCurrentPlayer->contactFlags & 4) {
                        playAnimation(gCurrentPlayer, 0x29);
                    } else {
                        playAnimation(gCurrentPlayer, 0x27);
                    }
                    gCurrentPlayer->state = PLAYER_STATE_DEATH;
                    gCurrentPlayer->subState = 0;
                    if (mpIsMatchType(0) != 0) {
                        gCurrentPlayer->speedY = D_global_asm_80753128[D_global_asm_807FD584] * 5.0f;
                        gCurrentPlayer->speedXZ = D_global_asm_80753144[D_global_asm_807FD584] * 5.0f;
                        extra_player_info_pointer->targetSpeed = D_global_asm_807531FC[D_global_asm_807FD584] * 5.0f;
                        gCurrentPlayer->accelY = D_global_asm_8075310C[D_global_asm_807FD584];
                    }
                } else {
                    switch (character_change_array[cc_player_index].queuedState) {
                    case PLAYER_CALLBACK_HIT:
                        gCurrentPlayer->state = PLAYER_STATE_HURT_HIT;
                        gCurrentPlayer->subState = 0;
                        playAnimation(gCurrentPlayer, 0x26);
                        gCurrentPlayer->accelY = D_global_asm_8075310C[D_global_asm_807FD584];
                        break;
                    case PLAYER_CALLBACK_HIT_BY_LARGER:
                        if (isDeep != 0) {
                            gCurrentPlayer->state = PLAYER_STATE_HURT_SWIM;
                            gCurrentPlayer->subState = 0;
                            playAnimation(gCurrentPlayer, 0x28);
                        } else {
                            gCurrentPlayer->state = PLAYER_STATE_HURT_BY_LARGER;
                            gCurrentPlayer->subState = 0;
                            playSoundAtActorPosition(gCurrentActorPointer, 0x16, 0xFF, 0x7F, 0);
                            playAnimation(gCurrentActorPointer, 0x1E);
                        }
                        break;
                    case PLAYER_CALLBACK_LIGHT_HIT:
                        if (isDeep != 0) {
                            gCurrentPlayer->state = PLAYER_STATE_HURT_SWIM;
                            gCurrentPlayer->subState = 0;
                            playAnimation(gCurrentPlayer, 0x28);
                        } else {
                            gCurrentPlayer->state = PLAYER_STATE_HURT_LIGHT_HIT;
                            gCurrentPlayer->subState = 0;
                            playAnimation(gCurrentPlayer, 0x25);
                        }
                        break;
                    case 0x32:
                        if (isDeep != 0) {
                            gCurrentPlayer->state = PLAYER_STATE_HURT_SWIM;
                            gCurrentPlayer->subState = 0;
                            playAnimation(gCurrentPlayer, 0x28);
                        } else {
                            gCurrentPlayer->state = 0x35;
                            gCurrentPlayer->subState = 0;
                            playAnimation(gCurrentPlayer, 0x26);
                        }
                        break;
                    case 0x37:
                        gCurrentPlayer->state = 0x33;
                        gCurrentPlayer->subState = 0;
                        playActorAnimation(gCurrentPlayer, 4);
                        break;
                    case PLAYER_CALLBACK_DAMAGE:
                    case PLAYER_CALLBACK_PARAM_DAMAGE:
                        if (isDeep != 0) {
                            if (current_map == MAP_GLOOMY_GALLEON_BOSS) {
                                gCurrentPlayer->state = 0x38;
                                gCurrentPlayer->subState = 0;
                                playActorAnimation(gCurrentPlayer, 0x3B5);
                                playActorAnimation(extra_player_info_pointer->actor, 0x3BB);
                                extra_player_info_pointer->rideSpin = (object_timer & 1) ? -0xFA : 0xFA;
                            } else {
                                gCurrentPlayer->state = PLAYER_STATE_HURT_SWIM;
                                gCurrentPlayer->subState = 0;
                                playAnimation(gCurrentPlayer, 0x28);
                            }
                        } else if (gCurrentPlayer->state != PLAYER_STATE_THRUST_FLIGHT) {
                            gCurrentPlayer->state = PLAYER_STATE_HURT_DAMAGE;
                            gCurrentPlayer->subState = 0;
                            playAnimation(gCurrentPlayer, 0x24);
                        } else {
                            playActorAnimation(gCurrentPlayer, 0x81);
                        }
                        break;
                    }
                }
                if (character_change_array[cc_player_index].queuedActor != NULL) {
                    yaw = mathAngleBetweenPoints2D(gCurrentPlayer->x, gCurrentPlayer->z,
                                                      character_change_array[cc_player_index].queuedActor->x,
                                                      character_change_array[cc_player_index].queuedActor->z);
                } else {
                    yaw = (gCurrentPlayer->moveYaw + 0x800) & 0xFFF;
                }
                gCurrentPlayer->moveYaw = yaw;
                switch (character_change_array[cc_player_index].queuedState) {
                case PLAYER_CALLBACK_DAMAGE:
                case PLAYER_CALLBACK_PARAM_DAMAGE:
                    if (gCurrentPlayer->contactFlags & 4) {
                        gCurrentPlayer->speedXZ = D_global_asm_8075305C[D_global_asm_807FD584];
                        extra_player_info_pointer->surfaceTimer = D_global_asm_807530B0[D_global_asm_807FD584];
                    } else {
                        if (cc_number_of_players >= 2) {
                            playerSetRecentAttacker(actorResolveKillCreditOwner(character_change_array[cc_player_index].queuedActor),
                                          extra_player_info_pointer);
                        }
                        gCurrentPlayer->speedY = D_global_asm_80753040[D_global_asm_807FD584];
                        gCurrentPlayer->speedXZ = D_global_asm_8075305C[D_global_asm_807FD584];
                        extra_player_info_pointer->surfaceTimer = D_global_asm_807530B0[D_global_asm_807FD584];
                        gCurrentPlayer->accelY = D_global_asm_80753024[D_global_asm_807FD584];
                    }
                    break;
                case 0x32:
                    if (cc_number_of_players >= 2) {
                        playerSetRecentAttacker(actorResolveKillCreditOwner(character_change_array[cc_player_index].queuedActor),
                                      extra_player_info_pointer);
                    }
                    extra_player_info_pointer->surfaceTimer = D_global_asm_807530D0[D_global_asm_807FD584];
                    gCurrentPlayer->speedXZ = D_global_asm_807530F0[D_global_asm_807FD584];
                    gCurrentPlayer->accelY = D_global_asm_8075310C[D_global_asm_807FD584];
                    break;
                case PLAYER_CALLBACK_HIT:
                    if (cc_number_of_players >= 2) {
                        playerSetRecentAttacker(actorResolveKillCreditOwner(character_change_array[cc_player_index].queuedActor),
                                      extra_player_info_pointer);
                    }
                    if (mpIsMatchType(0) != 0) {
                        gCurrentPlayer->speedY = D_global_asm_80753128[D_global_asm_807FD584] * 10.0f;
                        gCurrentPlayer->speedXZ = D_global_asm_80753144[D_global_asm_807FD584] * 10.0f;
                        extra_player_info_pointer->targetSpeed = D_global_asm_807531FC[D_global_asm_807FD584] * 10.0f;
                        extra_player_info_pointer->surfaceTimer = 0xA;
                        gCurrentPlayer->accelY = D_global_asm_8075310C[D_global_asm_807FD584];
                    } else {
                        gCurrentPlayer->speedY = D_global_asm_80753128[D_global_asm_807FD584];
                        gCurrentPlayer->speedXZ = D_global_asm_80753144[D_global_asm_807FD584];
                        if (damage != 0) {
                            extra_player_info_pointer->surfaceTimer = D_global_asm_80753160[D_global_asm_807FD584];
                        }
                        gCurrentPlayer->accelY = D_global_asm_8075310C[D_global_asm_807FD584];
                    }
                    break;
                case 0x37:
                    extra_player_info_pointer->surfaceTimer = D_global_asm_807530B0[D_global_asm_807FD584];
                    break;
                case PLAYER_CALLBACK_LIGHT_HIT: // ORIG: target's jump table starts at 0x2B (addiu t6,v0,-43; sltiu at,t6,13 at 0x4360), its .rodata+0x210 entry is the switch exit 0x46bc
                    break;
                }
                if ((cc_number_of_players >= 2) && (isDead == 0)) {
                    extra_player_info_pointer->surfaceTimer = 0x3C;
                }
                if (gCurrentPlayer->state == PLAYER_STATE_DEATH) {
                    if (gCurrentPlayer->contactFlags & 4) {
                        gCurrentPlayer->speedY = D_global_asm_80753078[D_global_asm_807FD584] / 4;
                    } else {
                        gCurrentPlayer->speedY = D_global_asm_80753078[D_global_asm_807FD584];
                    }
                }
                extra_player_info_pointer->gravityDelay = 0;
            }
        }
    }
}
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
void playerStateSetFlagsByActorType(void);
void playerStateEnterFairyReward(void);
void playerStateEnterShrinkToSavedPoint(void);
void playerStateEnterGrowFromSavedPoint(void);
void playerStateEnterBoostedJump(void);
void playerStateEnterSlideBrake(void);
void playerStateEnterSlideReverse(void);
extern const EfKongScriptIds gKongNewMoveScriptIds;

#endif
