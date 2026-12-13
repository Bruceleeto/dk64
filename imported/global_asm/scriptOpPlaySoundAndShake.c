// scriptOpPlaySoundAndShake: C from the decomp_dk64 repo (its src/global/19A00_actor_script.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_scriptOpPlaySoundAndShake
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/13A7A0_n_sndplayer.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/D5E10_player_states.h"
#include "proto/global/F4C0_map_action.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/FCCD0_slot_queue.h"

enum ScriptEffectMotion {
    SCRIPT_EFFECT_NONE = 0,
    SCRIPT_EFFECT_FLOOR_FALL = 1,
    SCRIPT_EFFECT_WOBBLE_RISE = 2,
    SCRIPT_EFFECT_RANDOM_YAW_DECAL = 3,
    SCRIPT_EFFECT_SINK = 4,
    SCRIPT_EFFECT_SHRINK = 5
};


enum ScriptBranchCase {
    SCRIPT_BRANCH_END = 0,
    SCRIPT_BRANCH_JUMP_IF_EQUAL = 1,
    SCRIPT_BRANCH_JUMP_IF_LESS = 2,
    SCRIPT_BRANCH_JUMP_IF_GREATER = 3,
    SCRIPT_BRANCH_RESULT_IF_EQUAL = 4,
    SCRIPT_BRANCH_RESULT_IF_LESS = 5,
    SCRIPT_BRANCH_RESULT_IF_GREATER = 6,
    SCRIPT_BRANCH_RESULT_ALWAYS = 7
};


extern u8 *D_global_asm_807F5AF0;

extern PlayerState *extra_player_info_pointer;

extern Actor *gLastSpawnedActor;
void scriptSetActorRampTarget(Actor *actor, f32 targetVal, f32 rampTime);
void scriptSetRampValue(Actor *actor, f32 target, f32 rampTime);


extern s32 sScriptContinueRunning;

typedef s32 (*ActorScriptCommand)(Actor *);

typedef void (*ScriptCommandFn)(Actor *);


extern EffectGridAsset D_global_asm_8071FBC8;

extern EffectGridAsset D_global_asm_8071FC0C;

extern EffectGridAsset D_global_asm_8071FC40;

extern EffectGridAsset D_global_asm_8071FC58;

extern EffectGridAsset D_global_asm_8071FC8C;

extern EffectGridAsset gEffectSpriteSparkleGreen;

extern EffectGridAsset gEffectSpriteDustPuff;

extern EffectGridAsset D_global_asm_80720268;

extern EffectGridAsset gEffectSpriteNotePairYellow;

extern EffectGridAsset gEffectSpriteNoteYellow;

extern EffectGridAsset gEffectSpriteNoteGreen;

extern EffectGridAsset gEffectSpriteNotePairPink;

extern EffectGridAsset gEffectSpriteNotePairRed;

extern EffectGridAsset gEffectSpriteNoteRed;

extern EffectGridAsset gEffectSpriteNotePairPaleBlue;

extern EffectGridAsset D_80720AD0;

extern EffectGridAsset D_global_asm_80720BE8;

extern EffectGridAsset sEffectImpactPuffConfig;

extern EffectGridAsset D_global_asm_8071FFA0;

extern EffectGridAsset gEffectSpriteWaterDroplet;
extern EffectGridAsset *sScriptEffectSprites[21];
extern void (*sScriptEffectCallbacks[])();
extern ActorScriptCommand sScriptOpcodeTable[92];
extern u8 sMotionWindowProgress;
extern u8 sScriptSoundChannelTable[4];
extern ScriptCommandFn sScriptCommandTable[44];
extern s16 sKongCompanionSpawnArg[5];
void actorScriptExecute(Actor *actor);



extern u16 *D_global_asm_807FBB54;
void playAnimation(Actor *actor, s32 slot);
void playActorAnimation(Actor *actor, s32 scriptId);
void getAnimationArg8(void *dst);
void getAnimationArg16(void *dst);
void scriptReadU24(void *dst);
void scriptReadU32(void *dst);
s32 scriptOpNop(Actor *actor);
s32 scriptOpYield(Actor *actor);
s32 scriptOpSetRegister(Actor *actor);
s32 scriptOpDecrementRegister(Actor *actor);
s32 scriptOpWaitRegisterCountdown(Actor *actor);
s32 scriptOpCheckSelectorActive(Actor *actor);
s32 scriptOpSetCountdownFromByte(Actor *actor);
s32 scriptOpSetRandomByteInRange(Actor *actor);
s32 scriptOpEnableFlag4(Actor *actor);
s32 scriptOpOrFlags(Actor *actor);
s32 scriptOpSetRampTarget(Actor *actor);
s32 scriptOpApproachRampTarget(Actor *actor);
s32 scriptOpEnableValueState10(Actor *actor);
s32 scriptOpStepRampValue(Actor *actor);
s32 scriptOpWaitRegisterNonZero(Actor *actor);
s32 scriptOpWaitRegisterZero(Actor *actor);
s32 scriptOpWaitValueZero(Actor *actor);
s32 scriptOpWaitValueEqual(Actor *actor);
s32 scriptOpSetActionVelocity(Actor *actor);
s32 scriptOpAccelerateAction(Actor *actor);
s32 scriptOpApproachActionTarget(Actor *actor);
s32 scriptOpAnimResetFrameRange(Actor *actor);
s32 scriptOpAnimSetRemapDefault(Actor *actor);
s32 scriptOpAnimSetRemapDirectDefault(Actor *actor);
s32 scriptOpAnimSetStateDefault(Actor *actor);
s32 scriptOpAnimSetRemapBlend(Actor *actor);
s32 scriptOpAnimScaleInterpolate(Actor *actor);
s32 scriptOpAnimSetDirect(Actor *actor);
s32 scriptOpAnimSetStateRemap(Actor *actor);
s32 scriptOpAnimSetStateRemapBlend(Actor *actor);
s32 scriptOpAnimSetFromTable(Actor *actor);
s32 scriptOpReadRampInterpolation(Actor *actor);
s32 scriptOpApplyMotionWindowStep(Actor *actor);
s32 scriptOpUpdateMotionDelta(Actor *actor);
s32 scriptOpRemapMotionFrame(Actor *actor);
s32 scriptOpSetMotionAngleFlags(Actor *actor);
s32 scriptOpClearMotionAngleFlags(Actor *actor);
s32 scriptOpScaleMotionVelocity(Actor *actor);
s32 scriptOpAccelerateMotionVelocity(Actor *actor);
s32 scriptOpCapMotionVelocityMax(Actor *actor);
s32 scriptOpCapMotionVelocityMin(Actor *actor);
s32 scriptOpSetActorRampTarget(Actor *actor);
s32 scriptOpCallScriptByIndex(Actor *actor);
s32 scriptOpGotoScript(Actor *actor);
s32 scriptOpEnableFlag8000(Actor *actor);
s32 scriptOpResetRampVelocity(Actor *actor);
s32 scriptOpCompareStateToU16(Actor *actor);
s32 scriptOpCompareSubStateToU16(Actor *actor);
s32 scriptOpCompareAnimIdToU16(Actor *actor);
s32 scriptOpCompareGlobalCountdown(Actor *actor);
s32 scriptOpJump(Actor *actor);
s32 scriptOpJumpIfRegisterNonZero(Actor *actor);
s32 scriptOpJumpIfRegisterZero(Actor *actor);
s32 scriptOpJumpIfRegisterPositive(Actor *actor);
s32 scriptOpJumpIfRegisterNegative(Actor *actor);
s32 scriptOpRestart(Actor *actor);
s32 scriptOpJumpTable(Actor *actor);
s32 scriptOpCallSaveReturn(Actor *actor);
s32 scriptOpCall(Actor *actor);
s32 scriptOpReturn(Actor *actor);
s32 scriptOpRunCommand(Actor *actor);
s32 scriptOpSetCommandHandler(Actor *actor);
s32 scriptOpPlaySoundOnFreeSlot(Actor *actor);
s32 scriptOpSetActorState(Actor *actor);
s32 scriptOpIncrementActorState(Actor *actor);
s32 scriptOpSetActorSubState(Actor *actor);
s32 scriptOpIncrementActorSubState(Actor *actor);
s32 scriptOpIncrementChildActorSubState(Actor *actor);
s32 scriptOpSetRegisterRandom(Actor *actor);
s32 scriptOpEnableFlag84(Actor *actor);
s32 scriptOpDisableFlag84(Actor *actor);


typedef struct ScriptTarget {
    u8 pad0[0xD];
    u8 flags;
} ScriptTarget;


// Script-driven actor: its third component (0x17C) is the ScriptTarget scriptOpOrComponentFlags flags.
typedef struct ScriptTargetActor {
    Actor base;
    void *secondComponent;
    ScriptTarget *scriptTarget;
} ScriptTargetActor;
s32 scriptOpHalt(Actor *actor);
s32 scriptOpOrComponentFlags(Actor *actor);


extern PlayerStruct *character_change_array;




s32 scriptOpPlaySoundAndShake(Actor *actor) {
    s16 sfxId;
    u8 volume;
    s16 pitch;
    u8 spread;
    u8 range;
    u8 pad;

    D_global_asm_807F5AF0++;
    getAnimationArg16(&sfxId);
    getAnimationArg8(&volume);
    getAnimationArg16(&pitch);
    getAnimationArg8(&spread);
    if (character_change_array[extra_player_info_pointer->playerIndex].sizeMode == PLAYER_SIZE_LARGE) {
        range = 0xA;
        if (sfxId == 1) {
            volume *= 0.5;
        }
        camStartShakeFromPoint(extra_player_info_pointer->camActor, 0xA, 8, actor->x, actor->y, actor->z, 100.0f, 800.0f);
    } else if (character_change_array[extra_player_info_pointer->playerIndex].sizeMode == PLAYER_SIZE_SMALL) {
        range = 0xFF;
        volume *= 0.5;
    } else {
        switch (actor->actorType) {
        case ACTOR_PLAYER_CHUNKY:
        case ACTOR_PLAYER_KRUSHA:
            range = 0x46;
            break;
        case ACTOR_PLAYER_RAMBI:
            range = 0x5A;
            break;
        case ACTOR_PLAYER_DONKEY:
        case ACTOR_PLAYER_LANKY:
            range = 0x32;
            break;
        default:
            range = 0x50;
            break;
        }
    }
    sfxId = mapActionLookupEntry(sfxId, actor, actor->floorTriSurface[0]);
    if ((sfxId == 2) || (sfxId == 8)) {
        spread = 0xA;
    }
    playSoundAtPosition(actor->x, actor->y, actor->z, sfxId, volume, pitch, spread, range, 0.3f, 0);
    return 1;
}


extern struct GfSndState *gSfxPositionalHandle;
s32 scriptOpPlayMapActionSound(Actor *actor);
s32 scriptOpPlayPositionalSoundPlayerStateVolume(Actor *actor);
s32 scriptOpPlayPositionalSound(Actor *actor);
s32 scriptOpPlayPositionalSoundAtNode(Actor *actor);
s32 scriptOpPlayDistanceVolumeSound(Actor *actor);


extern s16 *D_global_asm_807FBB5C;
void sfxPlayScriptActorSoundForPlayer(Actor *actor, s16 sound, u8 slot);
s32 scriptOpPlayActorSoundForPlayer(Actor *actor);
s32 scriptOpRestartSlotSound(Actor *actor);
s32 scriptOpSetSoundVolumeAndPan(Actor *actor);
s32 scriptOpStopSlotSound(Actor *actor);
s32 scriptOpPlaySlotSound(Actor *actor);
s32 scriptOpAllocateSoundChannel(Actor *actor);
s32 scriptOpStopSoundChannel(Actor *actor);
s32 scriptOpSetActorTextState(Actor *actor);
s32 scriptOpNoopReturn1(Actor *actor);
s32 scriptOpBranchOnFrame(Actor *actor);
s32 scriptOpBranchOnResult(Actor *actor);
void scriptSkipBranchCases(Actor *actor);
s32 scriptOpBranchOnCondition(Actor *actor, s16 value);
s32 scriptOpSetTimer(Actor *actor);


extern u32 D_global_asm_80744478;
s32 scriptOpWaitTimer(Actor *actor);
void scriptCmdNop(Actor *actor);


extern f32 gKongThrowSpeeds[];

extern s16 gKongMaxActiveProjectiles[];

extern Actor *gCurrentPlayer;

extern u8 cc_player_index;

extern s16 D_global_asm_807FD584;
void projectileTrySpawnFromSlot(Actor *actor);


extern EffectGridAsset D_global_asm_8071FE08;

extern f32 sSavedLightColorR[3];
void scriptCmdSpawnDownwardDriftEffect(Actor *actor);
void scriptCmdEnablePlayerFlag40000(Actor *actor);
void scriptCmdSpawnUpwardDriftEffect(Actor *actor);
void scriptCmdSpawnSineDriftEffect(Actor *actor);


extern s32 D_global_asm_807FBB68;

extern EffectGridAsset D_global_asm_8072006C;
void scriptCmdSpawnAttachedActor(Actor *actor);
void scriptCmdSpawnBoneEffects(Actor *actor);
void scriptCmdSetActorShadowScale(Actor *actor);
void scriptCmdSetActorFlag146(Actor *actor);
void scriptCmdClearActorFlag146(Actor *actor);
void scriptCmdPlayActorSound(Actor *actor);


// Actor type 0x134: actorGetRacerParticipant returns its second component (0x178).
typedef struct SecondComponentActor {
    Actor base;
    void *secondComponent;
} SecondComponentActor;
void scriptCmdCheckGlobalToggle(Actor *actor);
void scriptCmdCheckFalling(Actor *actor);
void scriptCmdResetActorScale(Actor *actor);
void scriptCmdSetActorSpeedY(Actor *actor);
void scriptCmdSetActorAccelY(Actor *actor);


extern u8 is_cutscene_active;
void scriptCmdActorCamShake(Actor *actor);
void scriptCmdSetActorAlpha(Actor *actor);
void actorSpawnFloorEffectAtNode(Actor *actor, u8 node);
void scriptCmdSpawnActorParticleBurst(Actor *actor);
void scriptCmdSetActorNodeFlag(Actor *actor);
void scriptCmdClearActorNodeFlag(Actor *actor);
void scriptCmdSpawnOrbitEffects(Actor *actor);
void scriptCmdToggleActorVisibility(Actor *actor);
void scriptCmdSpawnCharacterCompanion(Actor *actor);
void scriptCmdSpawnSmokeRing(Actor *actor);
void scriptCmdSpawnSplashPuff(Actor *actor);


extern u8 D_global_asm_80750AD0;
void scriptCmdSpawnFallingEffect(Actor *actor);


typedef struct ChildEffectNodeState {
    s16 scriptA;
    s16 scriptB;
    Actor *parent;
    s32 parentInstanceId;
    s16 parentAnimId;
    u8 padE[2];
    f32 yOffset;
} ChildEffectNodeState;
void scriptCmdSpawnEffectChildAndNode(Actor *actor);
void scriptCmdDespawnActor(Actor *actor);
void *actorGetRacerParticipant(Actor *actor);
void scriptCmdSetActorResultByte35(Actor *actor);
void scriptCmdIncrementActorResultByte35(Actor *actor);
void scriptCmdCheckSlopePitch(Actor *actor);

#endif
