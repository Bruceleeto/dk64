// playerUpdateCommon: C from the decomp_dk64 repo (its src/global/CEAE0_player_update.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_playerUpdateCommon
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


void playerUpdateCommon(s32 mode) {
    f32 dist;
    f32 screenX;
    f32 screenY;
    u8 heavyImpact;
    u8 groundImpact;
    u8 floorType;
    u8 materialType;
    Actor *attacker;
    EffectNode *fx;
    f32 nodeX;
    f32 nodeY;
    f32 nodeZ;
    s16 flags;
    f32 projX;
    f32 projY;

    attacker = gCurrentActorPointer;
    extra_player_info_pointer = gCurrentActorPointer->customState;
    switch (is_autowalking) {
        case INPUT_SOURCE_PAD:
            gCurrentActorPointer->flags |= 0x400000;
            break;
        default:
            gCurrentActorPointer->flags &= ~0x400000;
            break;
    }
    gCurrentActorPointer->flags &= ~0x08000000;
    character_change_array[cc_player_index].prevFov = character_change_array[cc_player_index].fov;
    if (gCurrentActorPointer->renderFlags & 0x100) {
        extra_player_info_pointer->lastFrame = D_global_asm_8076A068;
    }
    if (extra_player_info_pointer->targetScale[0] == extra_player_info_pointer->currentScale[0] && gCurrentActorPointer->state != PLAYER_STATE_WARP_SHRINK) {
        if (gCurrentActorPointer->actorType == ACTOR_PLAYER_LANKY) {
            gCurrentActorPointer->eyeHeight = 0xB;
        } else {
            gCurrentActorPointer->eyeHeight = gCurrentActorPointer->collision->scaledRadius * 0.15 * 0.5;
        }
    }
    playerCheckQueueDropCallback();
    flags = D_global_asm_80750B50[gCurrentActorPointer->state].flags;
    if (flags & 8) {
        gCurrentActorPointer->flags2 |= 2;
    } else {
        gCurrentActorPointer->flags2 &= ~2;
    }
    if ((flags & 0x20) && extra_player_info_pointer->invulnTimer == 0 && gCurrentActorPointer->actorType != ACTOR_PLAYER_RAMBI && gCurrentActorPointer->actorType != ACTOR_PLAYER_ENGUARDE) {
        gCurrentActorPointer->flags2 |= 0x10;
    } else {
        gCurrentActorPointer->flags2 &= ~0x10;
        gCurrentActorPointer->flags &= ~0x800;
    }
    if (extra_player_info_pointer->invulnTimer != 0) {
        extra_player_info_pointer->invulnTimer--;
    }
    if (flags & 0x40) {
        gCurrentActorPointer->flags |= 0x4000;
    } else {
        gCurrentActorPointer->flags &= ~0x4000;
    }
    if ((flags & 0x80) && extra_player_info_pointer->respawnTimer == 0 && gCurrentActorPointer->actorType != ACTOR_PLAYER_RAMBI && gCurrentActorPointer->actorType != ACTOR_PLAYER_ENGUARDE) {
        gCurrentActorPointer->flags2 |= 0x20;
    } else {
        gCurrentActorPointer->flags2 &= ~0x20;
    }
    if (extra_player_info_pointer->respawnTimer != 0) {
        extra_player_info_pointer->respawnTimer--;
    }
    if (extra_player_info_pointer->damageCooldown != 0) {
        extra_player_info_pointer->damageCooldown--;
    }
    playerUpdateScaleAndPhysics();
    playerCheckAndClearCarriedItem();
    playerUpdateSlopeSlidePhysics();
    if (D_global_asm_80770560[1] == 0x6B && gCurrentActorPointer->state != PLAYER_STATE_TWIRL) {
        sfxStopChannel(0x6B, 0);
    }
    if (extra_player_info_pointer->barrelCooldown != 0) {
        extra_player_info_pointer->barrelCooldown--;
    }
    if (gCurrentActorPointer->flags2 & 0x20) {
        proxPathUpdateAllPlayers();
    }
    gridSetNodeBounds(cc_player_index, gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, gCurrentActorPointer->sub4->scaleY / 0.15 * 20.0);
    if (cc_number_of_players == 1) {
        if (gCurrentActorPointer->renderFlags & 0x1000) {
            gCurrentActorPointer->renderFlags |= 0x200;
        }
    }
    gCurrentActorPointer->renderFlags &= ~0x1000;
    D_global_asm_80750B50[gCurrentActorPointer->state].fn();
    extra_player_info_pointer->hitStatus = collisionGetHitStatus();
    if (cc_number_of_players == 1) {
        gCurrentActorPointer->renderFlags &= ~0x200;
    }
    if ((extra_player_info_pointer->stateFlags & 0x01000000) && D_global_asm_807FBB70.grabCandidateReceived != 0 && gCurrentActorPointer->state != PLAYER_STATE_HOLD_PICKUP) {
        setAction(PLAYER_CALLBACK_HOLD_PICKUP, NULL, cc_player_index);
    }
    heavyImpact = collisionGetHazardFloorKind();
    groundImpact = collisionGetHazardFloorContact();
    floorType = collisionIsBelowHazardSurface();
    materialType = collisionGetVoidFloorContact();
    if (gCurrentActorPointer->flags2 & 0x10) {
        playerCheckLedgeGrab();
    }
    extra_player_info_pointer->stateStep = 0;
    extra_player_info_pointer->stateFlags &= ~0x40000000;
    playerUpdateIdleVariantsAndBubbles();
    extra_player_info_pointer->prevState = gCurrentPlayer->state;
    if (cc_number_of_players >= 2) {
        if (gCurrentActorPointer->contactFlags & 1) {
            if (extra_player_info_pointer->attackTimer != 0) {
                extra_player_info_pointer->attackTimer--;
            } else {
                extra_player_info_pointer->attackerPlayerIndex = -1;
                extra_player_info_pointer->attackerSpawnNodeId = 0;
            }
        }
        playerClearStaleHitSource();
        if (extra_player_info_pointer->attackerPlayerIndex >= 0 && extra_player_info_pointer->attackerPlayerIndex != extra_player_info_pointer->playerIndex) {
            attacker = character_change_array[extra_player_info_pointer->attackerPlayerIndex].actor;
        } else if (extra_player_info_pointer->attackerSpawnNodeId > 0) {
            attacker = getSpawnerTiedActor(extra_player_info_pointer->attackerSpawnNodeId, 0);
        }
        if (D_global_asm_807552E4.matchType == 0) {
            if (gCurrentPlayer->state == PLAYER_STATE_CROUCH) {
                if (extra_player_info_pointer->effectTimer != 0) {
                    extra_player_info_pointer->effectTimer--;
                }
                if (extra_player_info_pointer->effectObj == NULL) {
                    effectSetDuration(-1);
                    effectSetFrameDelay(0);
                    changeActorColor(0xFF, 0xFF, 0xFF, 0x78);
                    effectSetScreenSpace();
                    extra_player_info_pointer->effectObj = drawSpriteAtPosition(&D_global_asm_80720020, 0.7f, gCurrentPlayer->x, gCurrentPlayer->y, gCurrentPlayer->z);
                }
            } else {
                if (extra_player_info_pointer->effectTimer < 0x78) {
                    extra_player_info_pointer->effectTimer++;
                }
                if (extra_player_info_pointer->effectObj != NULL) {
                    fx = extra_player_info_pointer->effectObj;
                    extra_player_info_pointer->effectObj = NULL;
                    effectFreeAndUnlink(fx);
                }
            }
            fx = extra_player_info_pointer->effectObj;
            if (fx != NULL) {
                getBonePosition(gCurrentPlayer, 1, &nodeX, &nodeY, &nodeZ);
                camProjectToScreen(nodeX, nodeY, nodeZ, &projX, &projY, NULL, 1.0f, 0);
                fx->x = projX * 4.0f;
                fx->y = projY * 4.0f;
                fx->z = 5.0f;
                dist = sqrtf(SQ(character_change_array[0].camX - nodeX) + SQ(character_change_array[0].camY - nodeY) + SQ(character_change_array[0].camZ - nodeZ));
                fx->scaleX = gCurrentActorPointer->sub4->scaleX * (1000.0f / dist) * 6.666666666666667 * 0.7 * 0.008333334f * (f32)extra_player_info_pointer->effectTimer;
                fx->scaleY = fx->scaleX;
            }
        }
    }
    if (extra_player_info_pointer->surfaceTimer != 0) {
        extra_player_info_pointer->surfaceTimer--;
    }
    if (groundImpact != 0) {
        setAction(PLAYER_CALLBACK_HAZARD_FLOOR_CONTACT, attacker, cc_player_index);
    }
    switch (heavyImpact) {
        default:
            extra_player_info_pointer->breathTimer = 0;
            break;
        case HAZARD_FLOOR_DAMAGE:
            if (extra_player_info_pointer->stateFlags & 0x10) {
                extra_player_info_pointer->breathTimer = 0;
            } else {
                extra_player_info_pointer->breathTimer++;
                setAction(PLAYER_CALLBACK_DAMAGE, attacker, cc_player_index);
                if (gCurrentActorPointer->state != PLAYER_STATE_DEATH && gCurrentActorPointer->state != 0x3B && extra_player_info_pointer->surfaceTimer == 0) {
                    s16 snd = 0x2C0;
                    if (current_map == MAP_FUNGI_FOREST) {
                        snd = 0x3B0;
                    }
                    playSoundAtActorPosition(gCurrentActorPointer, snd, 0xFF, 0x7F, 0);
                }
            }
            break;
        case HAZARD_FLOOR_LETHAL:
            extra_player_info_pointer->stateFlags |= 0x1000;
            if (!(extra_player_info_pointer->stateFlags & 0x10)) {
                if (gCurrentActorPointer->state != PLAYER_STATE_DEATH && gCurrentActorPointer->state != 0x3B && extra_player_info_pointer->surfaceTimer == 0) {
                    playSoundAtActorPosition(gCurrentActorPointer, 0x2C0, 0xFF, 0x7F, 0);
                }
                if (current_map == MAP_FUNGI_FOREST_BOSS || current_map == MAP_ANGRY_AZTEC_BOSS) {
                    setAction(0x40, attacker, cc_player_index);
                } else {
                    setAction(PLAYER_CALLBACK_HEAVY_DAMAGE, attacker, cc_player_index);
                }
            }
            break;
    }
    if (floorType != 0) {
        setAction(PLAYER_CALLBACK_HAZARD_SURFACE_DAMAGE, attacker, cc_player_index);
        if (extra_player_info_pointer->surfaceTimer == 0) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x2C0, 0xFF, 0x7F, 0);
        }
    }
    getBonePosition(gCurrentPlayer, 6, &((PlayerStruct *)character_change_array)[cc_player_index].headX, &character_change_array[cc_player_index].headY, &character_change_array[cc_player_index].headZ); // FAKE: redundant (PlayerStruct *) cast on the first character_change_array address steers regalloc
    camProjectToScreen(gCurrentPlayer->x, character_change_array[cc_player_index].headY, gCurrentPlayer->z, &screenX, &screenY, NULL, 1.0f, cc_player_index);
    extra_player_info_pointer->headScreenX = screenX;
    extra_player_info_pointer->headScreenY = screenY;
    camProjectToScreen(gCurrentPlayer->x, gCurrentPlayer->y, gCurrentPlayer->z, &screenX, &screenY, NULL, 1.0f, cc_player_index);
    extra_player_info_pointer->feetScreenY = screenY;
    extra_player_info_pointer->prevStateFlags = extra_player_info_pointer->stateFlags;
    if (extra_player_info_pointer->transitionTimer != 0) {
        extra_player_info_pointer->transitionTimer--;
    }
    if ((gCurrentActorPointer->x < D_global_asm_807F5FE4 || gCurrentActorPointer->z < D_global_asm_807F5FE6 || gCurrentActorPointer->x > D_global_asm_807F5FE8 || gCurrentActorPointer->z > D_global_asm_807F5FEA || materialType != 0) && extra_player_info_pointer->idleTimeoutFlag == 0 && object_timer >= 0x65 && !(D_global_asm_807FBB64 & 0x4000) && current_map != MAP_ANGRY_AZTEC_RACE) {
        if (cc_number_of_players == 1) {
            if (isFlagSet(0x186, 0) == 0) {
                mapSetPendingTransition(MAP_TRAINING_GROUNDS, 1);
            }
            healthRefill(cc_player_index);
            mapExecuteDeathTransition(cc_player_index);
            extra_player_info_pointer->idleTimeoutFlag = 1;
        } else {
            func_multiplayer_80026D40(gCurrentActorPointer, cc_player_index);
        }
    }
    if (cc_player_index == 0) {
        switch (current_map) {
            case MAP_JUNGLE_JAPES:
            case MAP_FRANTIC_FACTORY:
            case MAP_GLOOMY_GALLEON:
            case MAP_DK_ISLES:
            case MAP_ANGRY_AZTEC:
            case MAP_FUNGI_FOREST:
            case MAP_CRYSTAL_CAVES:
            case MAP_CREEPY_CASTLE:
                if (D_global_asm_8076A094 >= 0x5DD && extra_player_info_pointer->idleTimeoutFlag == 0) {
                    mapExecuteVoidTransition();
                    extra_player_info_pointer->idleTimeoutFlag = 1;
                }
                if (D_global_asm_8076A098 >= 0x5DD && !(global_properties_bitfield & 2) && extra_player_info_pointer->idleTimeoutFlag == 0) {
                    mapExecuteVoidTransition();
                    extra_player_info_pointer->idleTimeoutFlag = 1;
                }
                if ((gCurrentActorPointer->x != gCurrentActorPointer->prevX || gCurrentActorPointer->y != gCurrentActorPointer->prevY || gCurrentActorPointer->z != gCurrentActorPointer->prevZ || D_global_asm_807FD610[cc_player_index].heldButtons != 0 || D_global_asm_807FD610[cc_player_index].stickX != 0 || D_global_asm_807FD610[cc_player_index].stickY != 0) && !(global_properties_bitfield & 2)) {
                    if (++D_global_asm_8076A090 == 0x69780) {
                        mapExecuteVoidTransition();
                        extra_player_info_pointer->idleTimeoutFlag = 1;
                    }
                }
                break;
        }
    }
}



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
