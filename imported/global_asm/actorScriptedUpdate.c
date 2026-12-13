// actorScriptedUpdate: C from the decomp_dk64 repo (its src/global/C4620_npc_kongs.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorScriptedUpdate
#include "common.h"
#include "actor.h"
#include "text.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/126260_command_queue.h"
#include "proto/global/127B00_path_playback.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/8CA50_anim_list.h"
#include "proto/global/8F4B0.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/A2F10.h"
#include "proto/global/C4620_npc_kongs.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/F56F0_player_weapon.h"

enum KongWarpEffectStep {
    KONG_WARP_FX_HIDE_KONG = 1,
    KONG_WARP_FX_FINISH = 3
};


enum WalkOffStep {
    WALK_OFF_STEP_START = 0,
    WALK_OFF_STEP_WAIT = 1,
    WALK_OFF_STEP_PATROL = 2
};


enum WakeUpStep {
    WAKE_UP_STEP_START = 0,
    WAKE_UP_STEP_WAIT = 1,
    WAKE_UP_STEP_DROPLETS = 3
};


enum SleepZStep {
    SLEEP_Z_STEP_IDLE = 0,
    SLEEP_Z_STEP_START = 1,
    SLEEP_Z_STEP_EMIT = 2
};


enum SleepWakeState {
    SLEEP_WAKE_ASLEEP = 0,
    SLEEP_WAKE_AWAKE_WAIT = 5,
    SLEEP_WAKE_WALK_OFF = 18,
    SLEEP_WAKE_WAKE_UP = 39
};


enum SealTalkStep {
    SEAL_TALK_STEP_PLACE = 0,
    SEAL_TALK_STEP_WAIT_NEAR = 1,
    SEAL_TALK_STEP_WAIT_LEAVE = 2,
    SEAL_TALK_STEP_DONE = 3,
    SEAL_TALK_STEP_CUTSCENE = 99
};


enum QuestRewardStep {
    QUEST_REWARD_STEP_START = 0,
    QUEST_REWARD_STEP_TALK = 1
};


enum QuestIntroStep {
    QUEST_INTRO_STEP_FAR = 0,
    QUEST_INTRO_STEP_NEAR = 1
};


enum NpcSealState {
    SEAL_SWIM_OFF = 39,
    SEAL_TALK_SPOT = 40
};


enum NpcKongWarpOutStep {
    KONG_WARP_OUT_STEP_START = 0,
    KONG_WARP_OUT_STEP_SPAWN_WARP = 2,
    KONG_WARP_OUT_STEP_RISE = 3
};


enum NpcKongState {
    NPC_KONG_FALL_WAIT = 5,
    NPC_KONG_TALK_WARP_OUT = 18
};


enum FlagQuestState {
    FLAG_QUEST_INTRO = 30,
    FLAG_QUEST_PROGRESS = 31,
    FLAG_QUEST_DONE = 32,
    FLAG_QUEST_REWARD = 39
};


extern Actor *gCurrentActorPointer;

extern Actor *gPlayerPointer;
#define C46V ((ScriptedActor *)gCurrentActorPointer)
void actorKongChainUpdate(void);
void actorScriptedAnimSideEffects(u16 animId);
void actorStepMotionAndBounds(void);




enum ScriptCommandOpcode {
    SCRIPT_CMD_SET_VERTICAL_SPEED = 0,
    SCRIPT_CMD_RUN_ANIM_SCRIPT = 2,
    SCRIPT_CMD_SET_ANIM = 3,
    SCRIPT_CMD_RAMP_ANIM_SPEED = 4,
    SCRIPT_CMD_WALK_TO_WAYPOINT = 5,
    SCRIPT_CMD_PLACE_AT_ZONE_ENTRY = 6,
    SCRIPT_CMD_SET_GROUND_VELOCITY = 7,
    SCRIPT_CMD_TURN_YAW = 8,
    SCRIPT_CMD_SPAWN_NODE_ACTOR = 9,
    SCRIPT_CMD_SET_LERP_STEPS = 11,
    SCRIPT_CMD_LERP_ZONE_XZ = 12,
    SCRIPT_CMD_BLEND_TO_ANIM = 13,
    SCRIPT_CMD_LERP_ZONE_XYZ = 14,
    SCRIPT_CMD_SET_TINT = 15,
    SCRIPT_CMD_SCALE = 16,
    SCRIPT_CMD_FADE_OUT = 17,
    SCRIPT_CMD_CLEAR_TINT = 18,
    SCRIPT_CMD_TURN_PITCH = 19,
    SCRIPT_CMD_TURN_ROLL = 20,
    SCRIPT_CMD_START_FALL = 21,
    SCRIPT_CMD_RESUME_WALK = 22,
    SCRIPT_CMD_FOLLOW_PATH = 23,
    SCRIPT_CMD_PATH_PARTICLES = 24,
    SCRIPT_CMD_SET_PARTICLE_SPRITE = 25,
    SCRIPT_CMD_ATTACH_TO_SPAWNED_ACTOR = 26
};


typedef struct ScriptCommand {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u16 opcode;
    /* 0x04 */ s16 args[2];
} ScriptCommand;



extern u8 is_cutscene_active;

extern s32 current_map;

extern f32 D_global_asm_807502E8;

extern u16 D_global_asm_80747750[];

extern u16 sScriptAnimBase[];

// RGB colours, indexed by the script colour id (particles and opcode 15 actor tints)
typedef struct ScriptColor {
    u8 r;
    u8 g;
    u8 b;
} ScriptColor;


extern ScriptColor sScriptParticleColors[];

extern ScriptColor sScriptTintColors[];

extern void *sScriptEffectSprites[];
void actorScriptedCommandUpdate(void);



extern Actor *gLastSpawnedActor;
void actorNpcKongTalkThenWarpOut(u8 paramA, u16 actionId, s16 scriptId);
void actorNpcKongWarpEffectUpdate(void);
void actorSetAnimForMoveTier(s16 threshold, s16 animLow, s16 animMid, s16 animHigh, s16 animMax);
void actorShowTextOnceWhenNear(u16 actionId, u8 actionParam, s16 flagId);
void actorNpcKongInit(void);
void actorNpcDonkeyUpdate(void);


extern EffectGridAsset D_global_asm_8071FB08;

extern EffectGridAsset gEffectSpriteMuzzleFlash;
void actorNpcDiddyUpdate(void);


extern EffectGridAsset gEffectSpriteDustPuffBrown;
void actorNpcLankyUpdate(void);


extern EffectGridAsset D_global_asm_8071FB34;
void actorNpcTinyUpdate(void);
void actorNpcChunkyUpdate(void);


extern EffectGridAsset gEffectSpriteSleepZ;

extern EffectGridAsset gEffectSpriteWaterDroplet;
void actorNpcSleepWakePatrolUpdate(void);


extern f32 D_global_asm_807502F4;

extern s16 D_global_asm_807F6240[];

extern EffectGridAsset D_global_asm_8071FC40;
void actorNpcSealUpdate(void);
void actorPlaySoundSpawnBoneEffects(void);
void actorSpawnOctagonRingsByTimer(void);
void effectSpawnColoredParticleAtPoint(u8 r, u8 g, u8 b, f32 x, f32 y, f32 z, void *particleGfx, f32 scale);
void actorSpawnParticlesAlongNodeLoop(u8 startNode, u8 endNode, u8 colorIndex, void *particleGfx);


extern EffectGridAsset D_global_asm_8071FFA0;
void actorSpawnParticlesAlongNodeRanges(void);




extern s32 D_global_asm_807FBB68;


void actorScriptedUpdate(void) {
    ScriptedActorState *state;
    f32 nodePosX;
    f32 nodePosY;
    f32 nodePosZ;
    f32 scale;

    state = C46V->scriptState;
    initializeCharacterSpawnerActor();
    if (!(gCurrentActorPointer->flags & 0x10)) {
        scale = gCurrentActorPointer->sub4->scaleY;
        controllerAnimFree(gCurrentActorPointer);
        controllerAnimInit(gCurrentActorPointer, state->animAssetId);
        gCurrentActorPointer->collision = actorSub140CreateFromModel(gCurrentActorPointer);
        gCurrentActorPointer->segmentFlags = 0;
        gCurrentActorPointer->drawDistance = 0xFA0;
        D_global_asm_807FDC98->flags |= 0x20;
        gCurrentActorPointer->flags &= ~0x01000000;
        gCurrentActorPointer->collisionMode = 1;
        switch (state->animAssetId) {
            case 0x21:
                if (current_map == 0x98 || current_map == MAP_LEVEL_INTROS) {
                    gCurrentActorPointer->flags |= 0x400;
                    D_global_asm_807FDC98->flags |= 0x100;
                }
                /* fallthrough */
            case 0x22:
            case 0x23:
                actorAllocBoneRotations(2, 1);
                break;
            case MODEL_ASSET_DIDDY:
            case MODEL_ASSET_DONKEY:
            case MODEL_ASSET_LANKY:
            case MODEL_ASSET_TINY:
            case MODEL_ASSET_CHUNKY:
                D_global_asm_807FDC98->flags |= 0x1000;
                gCurrentActorPointer->flags |= 0x400;
                gCurrentActorPointer->floorNodeId = 1;
                gCurrentActorPointer->flags |= 0x1000;
                actorAllocBoneRotations(2, 1);
                playerKongHolsterGun(gCurrentActorPointer);
                break;
            case 0x17:
                gCurrentActorPointer->floorNodeId = 1;
                /* fallthrough */
            case MODEL_ASSET_ENGUARDE:
            case 0x49:
                state->anchorNode = 9;
                /* fallthrough */
            case 0x6B:
            case 0x88:
                gCurrentActorPointer->flags |= 0x1000;
                /* fallthrough */
            case MODEL_ASSET_ARMYDILLO:
            case MODEL_ASSET_PROJECTILE_ENEMY:
            case MODEL_ASSET_PUFFTOSS:
            case 0x58:
                D_global_asm_807FDC98->flags |= 0x100;
                /* fallthrough */
            case 0x27:
            case 0x2D:
            case 0x66:
                gCurrentActorPointer->flags |= 0x400;
                break;
            case 0x31:
                if (D_global_asm_807FBB68 & 2) {
                    animSetLoopLimit(gCurrentActorPointer, 1, 1);
                    animSetFinished(gCurrentActorPointer, 1, 1);
                    animSetFrameAndSubframe(gCurrentActorPointer, 1, 1, 0);
                }
                D_global_asm_807FDC98->flags |= 0x1000;
                D_global_asm_807FDC98->flags |= 0x100;
                gCurrentActorPointer->flags |= 0x400;
                break;
            case MODEL_ASSET_FUNKY:
                gCurrentActorPointer->floorNodeId = 1;
                if (!(D_global_asm_807FBB68 & 2)) {
                    gCurrentActorPointer->segmentFlags = 1;
                }
                break;
            case MODEL_ASSET_CHAIN_ROPE:
                gCurrentActorPointer->flags |= 0x800000;
                D_global_asm_807FDC98->flags |= 0x100;
                gCurrentActorPointer->flags |= 0x400;
                break;
            case 0x37:
                gCurrentActorPointer->flags |= 0x400;
                animSetLoopLimit(gCurrentActorPointer, 0, 1);
                animSetFinished(gCurrentActorPointer, 0, 1);
                animSetFrameAndSubframe(gCurrentActorPointer, 0, D_global_asm_807FDC9C->respawnDelay, 0);
                break;
            case 0x45:
                scale *= 10.0f;
                /* fallthrough */
            case MODEL_ASSET_BANANA_FAIRY:
                gCurrentActorPointer->floorNodeId = 2;
                gCurrentActorPointer->flags |= 0x400;
                break;
            case MODEL_ASSET_MAD_JACK:
                gCurrentActorPointer->terminalSpeedY = -10.0f;
                gCurrentActorPointer->flags |= 0x400;
                break;
            case 0x25:
                gCurrentActorPointer->terminalSpeedY = -2000.0f;
                gCurrentActorPointer->flags |= 0x400;
                gCurrentActorPointer->segmentFlags = -1;
                break;
            case MODEL_ASSET_CRANKY:
                D_global_asm_807FDC98->flags |= 0x1000;
                if (current_map == MAP_DK_RAP) {
                    gCurrentActorPointer->segmentFlags = 0;
                } else {
                    gCurrentActorPointer->segmentFlags = 2;
                }
                /* fallthrough */
            case MODEL_ASSET_CANDY:
            case 0xDC:
            case 0xDD:
            case 0xDE:
            case 0xDF:
            case 0xE3:
                gCurrentActorPointer->flags |= 0x400;
                break;
            case 0xE2:
                scale *= 8.0f;
                actorSetUniformScale(gCurrentActorPointer, scale);
                gCurrentActorPointer->roll = 0xC8;
                actorStepMotionAndBounds();
                actorSpawnParticlesAlongNodeRanges();
                break;
            case MODEL_ASSET_KROOL:
                if (current_map == MAP_KROOL_FIGHT_LANKY) {
                    gCurrentActorPointer->segmentFlags = 1;
                } else {
                    gCurrentActorPointer->segmentFlags = 5;
                }
                /* fallthrough */
            case 0x70:
                D_global_asm_807FDC98->flags |= 0x1000;
                gCurrentActorPointer->floorNodeId = 1;
                /* fallthrough */
            case 0x69:
                gCurrentActorPointer->flags |= 0x400;
                gCurrentActorPointer->flags |= 0x1000;
                break;
        }
        actorSetUniformScale(gCurrentActorPointer, scale);
        if (current_map == 0xD0) {
            D_global_asm_807FDC98->flags |= 0x100;
            gCurrentActorPointer->flags &= ~0x01000000;
        }
    }
    actorGetNodePosOrPosition(gCurrentActorPointer, &nodePosX, &nodePosY, &nodePosZ);
    actorKongChainUpdate();
    actorScriptedCommandUpdate();
    gCurrentActorPointer->contactFlags = 0;
    gCurrentActorPointer->prevContactFlags = 0;
    if (D_global_asm_807FDC94 != gPlayerPointer) {
        actorTrackBoneTowardTarget(HEAD_TRACK_TARGET);
    }
    switch (gCurrentActorPointer->sub4->model->animId) {
        case 0x3EA:
            gCurrentActorPointer->segmentFlags = 0;
            break;
        case 0x8E:
        case 0x320:
        case 0x32F:
        case 0x341:
        case 0x3CC:
        case 0x52F:
        case 0x63A:
            if (D_global_asm_807FDC98->flags & 0x1000) {
                D_global_asm_807FDC98->flags &= ~0x1000;
                currentActorAnimFinish(0);
                if (state->animAssetId == MODEL_ASSET_KROOL) {
                    currentActorAnimFinish(1);
                }
            }
            break;
        case 0x530:
            currentActorAnimSetFrame(1, 0);
            break;
        case 0x531:
        case 0x62C:
            if (!(D_global_asm_807FDC98->flags & 0x1000)) {
                D_global_asm_807FDC98->flags |= 0x1000;
                currentActorAnimSetFrame(0, 0);
            }
            break;
        case 0x92:
            if (!(D_global_asm_807FDC98->flags & 0x1000) && gCurrentActorPointer->sub4->model->frame >= 127.0f) {
                D_global_asm_807FDC98->flags |= 0x1000;
                currentActorAnimSetFrame(0, 0);
            }
            break;
        case 0x434:
            if (gCurrentActorPointer->sub4->model->frame < 60.0f) {
                break;
            }
            /* fallthrough */
        case 0x436:
            if (!(object_timer & 1)) {
                effectSetMaxDistance(0x7D0);
                effectSetFrameDelay(3);
                changeActorColor(0x32, 0x32, 0x32, 0xFF);
                effectSpawnBoneDefault(gCurrentActorPointer, 1, 1.3f, 0, 0, 0, -0x50);
            }
            break;
        case 0x4DA:
        case 0x4DB:
        case 0x4DC:
        case 0x4DD:
        case 0x4DE:
            if (!(object_timer & 3)) {
                effectSetDepth(1);
                effectSetCallback(effectShrinkFadeMatrixUpdate);
                effectCreateAtActorBone(&D_global_asm_8071FB08, 0.6f, gCurrentActorPointer, 2, EFFECT_ANCHOR_NONE);
            }
            break;
        case 0x4C7:
            if (gCurrentActorPointer->sub4->model->frame >= 23.0f && gCurrentActorPointer->subState != 0) {
                gCurrentActorPointer->subState = 0;
                projectileGetTargetCoords(gCurrentActorPointer, 2);
                projectileSpawnNodeEntry(0x29, 0xCB, 0.4f, gCurrentActorPointer->yaw, 400.0f, 0, gCurrentActorPointer);
            }
            break;
        case 0x54D:
            if (gCurrentActorPointer->sub4->model->speed == 0) {
                gCurrentActorPointer->state = ENEMY_DEAD;
            } else if (gCurrentActorPointer->sub4->model->frame < 210.0f) {
                effectSpawnActorBoneEffects(BONE_FX_FIRE_SKIP_LOW_BONES);
            } else if (gCurrentActorPointer->sub4->model->frame < 235.0f) {
                effectSpawnActorBoneEffects(BONE_FX_GREY_SPARKS_SKIP_LOW_BONES);
            }
            break;
        case 0x549:
            if (gCurrentActorPointer->sub4->model->frame > 65.0f && gCurrentActorPointer->sub4->model->frame < 101.0f) {
                effectSpawnChildAtNode(2, (rand() >> 15) % 2048 + gCurrentActorPointer->yaw - 0x400, (rand() >> 15) % 2048);
            }
            break;
        case 0x498:
            if (gCurrentActorPointer->sub4->model->frame < 2.0f) {
                effectSpawnActorScale(gCurrentActorPointer);
            }
            effectActorCheckGroundScaleSpawn(gCurrentActorPointer);
            break;
        case 0x43E:
            actorSpawnOctagonRingsByTimer();
            break;
        case 0x43D:
        case 0x440:
            actorPlaySoundSpawnBoneEffects();
            break;
        case 0x43F:
            if (gCurrentActorPointer->sub4->model->frame < 68.0f) {
                actorPlaySoundSpawnBoneEffects();
            }
            if (gCurrentActorPointer->sub4->model->frame > 65.0f) {
                sfxStopSlotSound(gCurrentActorPointer, 0);
            }
            break;
        case 0x52E:
            if (gCurrentActorPointer->sub4->model->frame < 2.0f) {
                effectCreateAtActorBone(&D_global_asm_8071FB34, 1.5f, gCurrentActorPointer, 6, EFFECT_ANCHOR_NONE);
            }
            break;
        case 0x527:
        case 0x528:
            actorSetGroupState(3, 0xA);
            break;
        case 0x52A:
            actorSetGroupState(3, 3);
            break;
    }
    if (current_map == 0xD0 && (gCurrentActorPointer->flags & 0x1000)) {
        addActorRecolor(gCurrentActorPointer, gCurrentActorPointer->x, gCurrentActorPointer->y + 30.0f, gCurrentActorPointer->z, 0xFF, 0xFF, 0xFF, 0xFF, 0);
    }
    if (gCurrentActorPointer->sub4->animId == 0x22A) {
        if ((rand() >> 15) % 100 >= 0x47 || gCurrentActorPointer->subState != 0) {
            effectSpawnJointBeam(7, 0xB, 0x11, 0x20);
            effectSpawnJointBeam(0xC, 0x10, 0x11, 0x20);
            playSoundAtPosition(gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, 0x8A, 0x64, 0x7F, 0x28, 0, 0.3f, 0);
            gCurrentActorPointer->flags |= 4;
        } else {
            gCurrentActorPointer->flags &= ~4;
            sfxStopSlotSound(gCurrentActorPointer, 0);
        }
    }
    renderActor(gCurrentActorPointer, 0);
}
void actorNpcFlagCountQuestUpdate(void);

#endif
