// camPathCommandDispatch: C from the decomp_dk64 repo (its src/global/2C910.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_camPathCommandDispatch
#include "common.h"
#include "actor.h"
#include "sched.h"
#define PROTO_SKIP_csModelStateSetFirstByte // ORIG: hides the shared (s16, s16) prototype; the target passes the s32 b unconverted (lw a0,68(sp) at 0x1374), see the declaration below
#define PROTO_SKIP_textSpawnMarkerChecked // ORIG: hides the shared (u8, s16, s16, u8 *, u16, u16, u8, u8) prototype; the target promotes the u16 holdTime argument once (lhu t2,222(sp) at 0x118, sw t2,56(sp) at 0x128), see the declaration below
#include "proto/boot/3630_string.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/10E1D0_screen_transition.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/126260_command_queue.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/1332B0_volume_trigger.h"
#include "proto/global/13A7A0_n_sndplayer.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/2DE90_screen_wipe.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/63EC0_effect_water.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/9DD70.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"

enum CamPathCommand {
    CAM_PATH_CMD_LAUNCH_PLAYER = 0,
    CAM_PATH_CMD_SCRIPT_COMMAND = 4,
    CAM_PATH_CMD_SPAWN_NODE = 5,
    CAM_PATH_CMD_CAM_LOOK_AT_ACTOR = 6,
    CAM_PATH_CMD_CAM_LOOP_PATH_STEP = 7,
    CAM_PATH_CMD_CAM_SET_PATH = 8,
    CAM_PATH_CMD_CAM_ROLL_BLEND = 9,
    CAM_PATH_CMD_SPAWN_ZONE_EFFECT = 11,
    CAM_PATH_CMD_SIGNAL_ACTOR = 14,
    CAM_PATH_CMD_CAM_SHAKE = 16,
    CAM_PATH_CMD_SCREEN_WIPE = 17,
    CAM_PATH_CMD_PLACE_AT_ZONE_ENTRY = 19,
    CAM_PATH_CMD_PLAY_SFX = 20,
    CAM_PATH_CMD_SET_MODEL_STATE = 21,
    CAM_PATH_CMD_RESUME_PLAYER_FROM_ACTOR = 22,
    CAM_PATH_CMD_ALLOC_SFX_CHANNEL = 23,
    CAM_PATH_CMD_SET_RESOURCE_VALUE_ATTACH = 24,
    CAM_PATH_CMD_STOP_SFX_HANDLE = 25,
    CAM_PATH_CMD_STOP_PATH_SFX = 26,
    CAM_PATH_CMD_STOP_SFX_CHANNEL = 27,
    CAM_PATH_CMD_FACE_CAMERA_YAW = 28,
    CAM_PATH_CMD_CAM_PAUSE_PATH = 29,
    CAM_PATH_CMD_SPAWN_RESOURCE_ACTOR = 30,
    CAM_PATH_CMD_PARK_PLAYER_AS_ACTOR = 32,
    CAM_PATH_CMD_CAM_SET_FLAGS = 33,
    CAM_PATH_CMD_MAP_TRANSITION_OR_REFILL = 34,
    CAM_PATH_CMD_SET_SCREEN_FADE = 35,
    CAM_PATH_CMD_SEND_VOLUME_TRIGGER = 36,
    CAM_PATH_CMD_PLAYER_WAYPOINT_PATH = 37,
    CAM_PATH_CMD_SEND_ACTOR_MESSAGE = 38,
    CAM_PATH_CMD_SET_CHUNK_EFFECT_FLAGS = 39,
    CAM_PATH_CMD_MENU_TRANSITION_TO_MAP = 41,
    CAM_PATH_CMD_SET_TRANSITION_STATE = 43,
    CAM_PATH_CMD_FACE_ZONE_ENTRY = 44,
    CAM_PATH_CMD_CAM_SET_LOOK_AHEAD = 45,
    CAM_PATH_CMD_SET_EYE_HEIGHT = 46,
    CAM_PATH_CMD_SET_MODEL_STATES = 47,
    CAM_PATH_CMD_SET_ACTOR_TINT = 48,
    CAM_PATH_CMD_SET_LIGHT_PARAMETERS = 49,
    CAM_PATH_CMD_SET_EFFECT_TARGET = 50,
    CAM_PATH_CMD_START_ACTOR_PARTICLES = 51,
    CAM_PATH_CMD_STOP_ACTOR_PARTICLES = 52,
    CAM_PATH_CMD_SHOW_BANANA_MEDAL_ICON = 53,
    CAM_PATH_CMD_SET_PLAYER_KONG = 54,
    CAM_PATH_CMD_STOP_ACTOR_SFX = 55,
    CAM_PATH_CMD_PLAY_ACTOR_SFX = 56,
    CAM_PATH_CMD_ATTACH_RESOURCE = 57,
    CAM_PATH_CMD_END_MENU_CUTSCENE = 58,
    CAM_PATH_CMD_SET_SEGMENT_FLAGS = 59,
    CAM_PATH_CMD_RETURN_TO_PREVIOUS_MAP = 61,
    CAM_PATH_CMD_MENU_TRANSITION_IF_UNLOCKED = 63,
    CAM_PATH_CMD_MENU_TRANSITION_CREDITS = 64,
    CAM_PATH_CMD_MAP_TRANSITION_MENU_OR_PREVIOUS = 65,
    CAM_PATH_CMD_SHOW_SUBTITLE = 66,
    CAM_PATH_CMD_MENU_TRANSITION_TO_MAP_EXIT = 67,
    CAM_PATH_CMD_SET_SFX_MODE = 68,
    CAM_PATH_CMD_SET_NODE_STATE_BY_FLAG = 69
};


extern Actor *gLastSpawnedActor;


typedef struct {
    u8 r;
    u8 g;
    u8 b;
} Rgb8;
extern const Rgb8 gSubtitleTintPalette[8];
extern u16 D_global_asm_80747750[210];
extern Rgb8 sScriptTintColors[5];
extern u16 sScriptAnimBase[254];
extern Rgb8 sScriptParticleColors[8];
void actorSetTintFromPalette(u8 paletteIdx);
void textSpawnMarkerChecked(u8 arg0, s16 arg1, s16 arg2, char *arg3, u16 arg4, u16 arg5, u8 arg6, u8 arg7);
void textSpawnSubtitle(u8 arg0, s16 arg1, u8 arg2);


extern Actor *gPlayerPointer;
Actor *actorFromSpawnNodeOrDefault(s16 nodeId);



extern struct GfSndState *D_global_asm_807457E4[];

extern s8 D_global_asm_8075536C;

extern u8 loading_zone_transition_type;

extern s16 D_global_asm_8076AEF2;

extern ALBank *D_global_asm_8076D1F8;

extern ALBank *D_global_asm_8076D1FC;


extern struct GfSndState *D_global_asm_807F5D70[];

extern s16 D_global_asm_807F5D7C;

extern Actor *gCurrentPlayer;

extern s32 D_global_asm_807FBB68;

extern PlayerStruct *character_change_array;

extern f32 loading_zone_transition_speed;
void func_critter_80028EE8(s32, s32, s32, s32, s32, s32, s32, s32);
void csModelStateSetFirstByte(s32, s16);
 // ORIG: the original TU declared an int-width first and an s16 second parameter: call 2 passes the s32 b unconverted (lw a0,68(sp) at 0x1374, jal at 0x1380; the shared (s16, s16) prototype adds sll a0,v0,0x10 / sra t2,a0,0x10), while each call narrows its second argument on its own (lh a1,58(sp) at 0x1370/0x1384/0x139c, lh a1,70(sp) at 0x13b8); explicit (s16) casts under an unprototyped declaration share one narrowing spilled to 0x48

void camPathCommandDispatch(s32 cmd, s32 params01, s32 params23) {
    s16 params[4];
    PlayerState *playerState;
    Actor *actor;
    Actor *camTarget;
    Actor *q;
    s32 a;
    s32 b;
    f32 posX;
    f32 posY;
    f32 posZ;
    s32 c;
    s32 d;
    s16 idx;
    s16 chunk;
    s16 slot;
    s16 firstByte;
    u32 hi;
    ScriptedActorState *comp;

    playerState = gPlayerPointer->customState;
    actorFindActiveByType(0xC, &camTarget);
    hi = (u32)params01 >> 16;
    b = (s16)(params01 & 0xFFFF);
    a = (s16)hi;
    params[0] = a;
    params[1] = b;
    c = (s16)((u32)params23 >> 16);
    params[2] = c;
    d = (s16)(params23 & 0xFFFF);
    params[3] = d;
    firstByte = d;
    switch (cmd & 0xFF) {
        case CAM_PATH_CMD_SET_NODE_STATE_BY_FLAG:
            spawnNodesSetActorStateByFlag(2, ENEMY_DEAD);
            return;
        case CAM_PATH_CMD_SHOW_SUBTITLE:
            textSpawnSubtitle(a & 0xFF, (s16)(b != 0 ? b : 0x5A), (u8)c);
            return;
        case CAM_PATH_CMD_MAP_TRANSITION_MENU_OR_PREVIOUS:
            mapTransitionToMenuOrPrevious();
            return;
        case CAM_PATH_CMD_RETURN_TO_PREVIOUS_MAP:
            mapRequestTransition(D_global_asm_8076AEF2, 0);
            return;
        case 0x3E:
            mapRequestTransition(MAP_DK_ISLES, 0xC);
            return;
        case CAM_PATH_CMD_MENU_TRANSITION_CREDITS:
            menuTransitionToCreditsOrMap28(0);
            return;
        case CAM_PATH_CMD_SET_PLAYER_KONG:
            playerSetKongByActorType(a + 2);
            playerKongHolsterGun(gPlayerPointer);
            return;
        case CAM_PATH_CMD_START_ACTOR_PARTICLES:
            comp = ((ScriptedActor *)actorFromSpawnNodeOrDefault(a))->scriptState;
            comp->particlePath = PARTICLE_PATH_ACTOR_NODE;
            comp->particleSprite = b;
            comp->particleScalePct = c;
            comp->particleColor = d;
            comp->particleCount = 1;
            return;
        case CAM_PATH_CMD_STOP_ACTOR_PARTICLES:
            comp = ((ScriptedActor *)actorFromSpawnNodeOrDefault(a))->scriptState;
            comp->particlePath = PARTICLE_PATH_NONE;
            return;
        case CAM_PATH_CMD_LAUNCH_PLAYER:
            playerState->launchYaw = gPlayerPointer->yaw;
            playerState->launchSpeedY = b;
            playerState->launchSpeedXZ = a;
            setAction(PLAYER_CALLBACK_LAUNCH, 0, 0);
            return;
        case 0x1:
            func_critter_80028EE8((c + 6) & 0xFF, 0, 0xC8, a & 0xFF, 0, b + 0x28, 0x64, 0xFF);
            return;
        case 0x2:
            playerState->stateFlags |= 8;
            return;
        case 0x3:
            playerState->stateFlags &= ~8;
            return;
        case CAM_PATH_CMD_SEND_VOLUME_TRIGGER:
            spawnNodesSendVolumeTrigger(1, a, b, c, d);
            return;
        case CAM_PATH_CMD_SPAWN_NODE:
            spawnNodeSpawnById(a, 0, 0, 0, 0, 0, 0);
            return;
        case CAM_PATH_CMD_SCRIPT_COMMAND:
            if (a != 0) {
                spawnNodesSendVolumeTrigger(3, a, b, c, d);
            } else if (b == 2) {
                gCurrentPlayer->sub4->model->animId = -1;
                playActorAnimation(gCurrentPlayer, D_global_asm_80747750[c]);
                if (d != 0) {
                    scriptSetActorRampTarget(gCurrentPlayer, d / 100.0, 0);
                }
            }
            return;
        default:
            return;
        case CAM_PATH_CMD_CAM_LOOK_AT_ACTOR:
            camSetPathLookActor(getSpawnerTiedActor(a, 0), b);
            return;
        case CAM_PATH_CMD_CAM_LOOP_PATH_STEP:
            camLoopPathStep(a, b);
            return;
        case CAM_PATH_CMD_CAM_SET_LOOK_AHEAD:
            camSetPathLookAhead(a);
            return;
        case CAM_PATH_CMD_SET_EYE_HEIGHT:
            actorFromSpawnNodeOrDefault(a)->eyeHeight = b;
            return;
        case CAM_PATH_CMD_PLAYER_WAYPOINT_PATH:
            playerWaypointPathStartPacked(gPlayerPointer, 0, a, 0);
            return;
        case CAM_PATH_CMD_SEND_ACTOR_MESSAGE:
            csSendActorMessagePayload(a, b);
            return;
        case CAM_PATH_CMD_SET_CHUNK_EFFECT_FLAGS:
            chunk = a;
            idx = b;
            mapChunkEffectSetFlag(chunk, idx, 0, c);
            mapChunkEffectSetFlag(chunk, idx, 1, c);
            mapChunkEffectSetFlag(chunk, idx, 2, c);
            mapChunkEffectSetFlag(chunk, idx, 3, c);
            return;
        case CAM_PATH_CMD_CAM_SET_PATH:
            camSetPath(a);
            return;
        case CAM_PATH_CMD_SET_TRANSITION_STATE:
            setIntroStoryPlaying(a);
            return;
        case CAM_PATH_CMD_CAM_ROLL_BLEND:
            camSetRollBlend(a, b, c);
            return;
        case CAM_PATH_CMD_CAM_SHAKE:
            camStartShake(D_global_asm_807F5D10, b, a);
            return;
        case 0xA:
            if (a != 0) {
                actor = getSpawnerTiedActor(a, 0);
                if (b != 0) {
                    actor->flags |= 4;
                } else {
                    actor->flags &= ~4;
                }
                return;
            }
            idx = 1;
            while ((actor = getSpawnerTiedActor(idx++, 0)) != NULL) {
                if (b != 0) {
                    actor->flags |= 4;
                } else {
                    actor->flags &= ~4;
                }
            }
            return;
        case CAM_PATH_CMD_SPAWN_ZONE_EFFECT:
            zoneEntrySpawnEffect(a, b, c, d);
            return;
        case CAM_PATH_CMD_SCREEN_WIPE:
            screenWipeStart(hi & 0xFF);
            return;
        case 0xC:
            actorAppendCallbackMemcpy8(D_global_asm_807F5D10, camTarget, ACTOR_CB_VOLUME_TRIGGER, 1, params, 0);
            return;
        case 0xD:
            actorAppendCallbackMemcpy8(D_global_asm_807F5D10, camTarget, ACTOR_CB_VOLUME_TRIGGER, 0x10, params, 0);
            params[3] = -1;
            actorAppendCallbackMemcpy8(D_global_asm_807F5D10, camTarget, ACTOR_CB_VOLUME_TRIGGER, 0xE, params, 0);
            return;
        case 0x12:
            actorAppendCallbackMemcpy8(D_global_asm_807F5D10, camTarget, ACTOR_CB_VOLUME_TRIGGER, 0x14, params, 0);
            return;
        case CAM_PATH_CMD_SET_LIGHT_PARAMETERS:
            if (d != 0) {
                commandSetParameters(0x320, 0x82, 0, 0x64, 0x64, 0x64);
                commandSetFlags(1, 1);
            } else {
                commandSetParameters(0x320, 0x82, 0, a, b, c);
                commandSetFlags(1, 0);
            }
            return;
        case CAM_PATH_CMD_SET_EFFECT_TARGET:
            effectNodeSetTargetPosition(a, b, c, d * 0.01);
            return;
        case CAM_PATH_CMD_SIGNAL_ACTOR:
            spawnNodeSignalActor(a);
            return;
        case CAM_PATH_CMD_RESUME_PLAYER_FROM_ACTOR:
            actor = getSpawnerTiedActor(a, 0);
            if (actor != NULL) {
                if (D_global_asm_807FBB68 & 2) {
                    moveAndScaleActorToAnother(gPlayerPointer, actor, actor->sub4->scaleY);
                } else {
                    moveAndScaleActorToAnother(gPlayerPointer, actor, 0.15f);
                    character_change_array->sizeMode = PLAYER_SIZE_NORMAL;
                }
                playerResumeLocomotion(gPlayerPointer);
                gPlayerPointer->flags |= 4;
                actor->state = ENEMY_DEAD;
            }
            break;
        case CAM_PATH_CMD_PARK_PLAYER_AS_ACTOR:
            actor = getSpawnerTiedActor(a, 0);
            if (actor != NULL) {
                moveAndScaleActorToAnother(actor, gPlayerPointer, gPlayerPointer->sub4->scaleY);
                gPlayerPointer->state = PLAYER_STATE_PARKED;
                gPlayerPointer->subState = 0;
            }
            break;
        case CAM_PATH_CMD_MENU_TRANSITION_TO_MAP:
            if (camCueTimerIsRunning() == 0) {
                menuTransitionToMap(a, b);
            }
            break;
        case CAM_PATH_CMD_MENU_TRANSITION_TO_MAP_EXIT:
            if (camCueTimerIsRunning() == 0) {
                D_global_asm_8075536C = c;
                menuTransitionToMap(a, b);
            }
            break;
        case CAM_PATH_CMD_MENU_TRANSITION_IF_UNLOCKED:
            menuTransitionToMapIfUnlocked(a, b, c);
            return;
        case 0x2A:
            actor = getSpawnerTiedActor(a, 0);
            if (actor != NULL) {
                actor->state = 0x3C;
            }
            break;
        case 0x28:
            actor = getSpawnerTiedActor(a, 0);
            if (actor != NULL) {
                q = getSpawnerTiedActor(b, 0);
                if (q != NULL) {
                    moveAndScaleActorToAnother(actor, q, q->sub4->scaleY);
                    controllerAnimSetState(actor, q->sub4->model->animId, q->sub4->model->frame, 0.0f);
                    controllerStepMotionWindows(actor);
                    actor->flags |= 4;
                    q->flags &= ~4;
                }
            }
            break;
        case CAM_PATH_CMD_PLACE_AT_ZONE_ENTRY:
            if (a != 0) {
                actor = getSpawnerTiedActor(a, 0);
            } else {
                actor = gPlayerPointer;
                actorClearMovementFlags(actor);
            }
            zoneEntryGetPosition(b, c, &actor->x, &actor->y, &actor->z);
            actorAppendMoveTarget2D(0, actor, actor->x, actor->z, 2, 1);
            actor->moveYaw = (d << 12) / 360;
            actor->yaw = (d << 12) / 360;
            actor->peakY = actor->y;
            renderActor(actor, 0);
            actorCheckWorldBounds(actor);
            return;
        case CAM_PATH_CMD_PLAY_SFX:
            if (a >= 0) {
                if (a != 0) {
                    actor = getSpawnerTiedActor(a, 0);
                } else {
                    actor = gPlayerPointer;
                }
                D_global_asm_807F5D7C = playSoundAtPosition(actor->x, actor->y, actor->z, b, c != 0 ? c : 127.5, d != 0 ? d : 0x7F, 0, 0, 0.0f, 0);
            } else if (b < 0x800) {
                func_global_asm_80737638(D_global_asm_8076D1F8, b, c != 0 ? c / 255.0 * 32767.0 : 16383.5, 0x3F, d != 0 ? d / 127.0 : 1.0, 0, &D_global_asm_807F5D70[-1 - a]);
            } else {
                func_global_asm_80737638(D_global_asm_8076D1FC, b - 0x7FF, c != 0 ? c / 255.0 * 32767.0 : 16383.5, 0x3F, d != 0 ? d / 127.0 : 1.0, 0, &D_global_asm_807F5D70[-1 - a]);
            }
            return;
        case CAM_PATH_CMD_STOP_SFX_HANDLE:
            slot = (a > 0 ? a : -a) <= 0 ? 0 : (a > 0 ? a : -a) - 1;
            func_global_asm_80737924(D_global_asm_807F5D70[slot]);
            return;
        case CAM_PATH_CMD_STOP_PATH_SFX:
            func_global_asm_80737924(D_global_asm_807457E4[D_global_asm_807F5D7C]);
            return;
        case CAM_PATH_CMD_PLAY_ACTOR_SFX:
            if (a != 0) {
                actor = getSpawnerTiedActor(a, 0);
            } else {
                actor = gPlayerPointer;
            }
            sfxPlayActorSound(actor, b, 0, 1, 0, c != 0 ? c : 0xFF, 1.0f, d);
            return;
        case CAM_PATH_CMD_STOP_ACTOR_SFX:
            if (a != 0) {
                actor = getSpawnerTiedActor(a, 0);
            } else {
                actor = gPlayerPointer;
            }
            sfxStopSlotSound(actor, 0);
            return;
        case CAM_PATH_CMD_STOP_SFX_CHANNEL:
            sfxStopChannel(a, 0);
            return;
        case CAM_PATH_CMD_SET_SFX_MODE:
            sfxSetMode(a & 0xFF);
            return;
        case 0x3C:
            comp = ((ScriptedActor *)getSpawnerTiedActor(1, 0))->scriptState;
            comp->rollToLo |= a;
            return;
        case CAM_PATH_CMD_SET_SEGMENT_FLAGS:
            actorFromSpawnNodeOrDefault(a)->segmentFlags = b;
            return;
        case CAM_PATH_CMD_FACE_CAMERA_YAW:
            actorFromSpawnNodeOrDefault(a)->yaw = character_change_array->camYawInt & 0xFFF;
            return;
        case CAM_PATH_CMD_SET_ACTOR_TINT:
            actor = actorFromSpawnNodeOrDefault(a);
            if (b >= 0) {
                actor->tintR = b;
                actor->flags |= 0x800000;
                actor->tintG = c;
                actor->tintB = d;
            } else {
                actor->flags &= ~0x800000;
            }
            return;
        case CAM_PATH_CMD_FACE_ZONE_ENTRY:
            actor = actorFromSpawnNodeOrDefault(a);
            zoneEntryGetPosition(b, c, &posX, &posY, &posZ);
            actor->yaw = mathAngleBetweenPoints2D(posX, posZ, actor->x, actor->z);
            return;
        case CAM_PATH_CMD_SET_MODEL_STATES:
            csModelStateSetFirstByte((s16)a, firstByte);
            if (b != 0) {
                csModelStateSetFirstByte(b, firstByte);
            }
            if (c != 0) {
                csModelStateSetFirstByte((s16)c, firstByte);
            }
            break;
        case CAM_PATH_CMD_SET_MODEL_STATE:
            csModelStateSetFirstByte((s16)a, b);
            return;
        case CAM_PATH_CMD_ALLOC_SFX_CHANNEL:
            playSong(a, b != 0 ? b / 255.0 : 1.0);
            return;
        case CAM_PATH_CMD_SET_RESOURCE_VALUE_ATTACH:
            resQueueSetValue(1);
            /* fallthrough */
        case CAM_PATH_CMD_ATTACH_RESOURCE:
            loadText(actorFromSpawnNodeOrDefault(a), b, c);
            return;
        case CAM_PATH_CMD_SPAWN_RESOURCE_ACTOR:
            spawnActor(0x108, 0x1D);
            gLastSpawnedActor->movePitch = c;
            loadText(gLastSpawnedActor, a, b);
            return;
        case CAM_PATH_CMD_CAM_PAUSE_PATH:
            camPausePath();
            return;
        case CAM_PATH_CMD_CAM_SET_FLAGS:
            camSetFlags(D_global_asm_807F5D10, 0x8000);
            return;
        case CAM_PATH_CMD_MAP_TRANSITION_OR_REFILL:
            if (a != 0) {
                mapRequestTransition(a, b);
            } else {
                playerRefillHealth(gPlayerPointer, 0);
            }
            return;
        case CAM_PATH_CMD_SET_SCREEN_FADE:
            loading_zone_transition_type = a;
            loading_zone_transition_speed = b / 100.0;
            return;
        case CAM_PATH_CMD_END_MENU_CUTSCENE:
            menuSetTransitionTypeBFlag();
            return;
        case CAM_PATH_CMD_SHOW_BANANA_MEDAL_ICON:
            if (a == 0) {
                effectShowBananaMedalIcon();
            }
            break;
    }
}



extern Actor *gCurrentActorPointer;
s32 currentActorTestClearFlag(void);
void currentActorClearFlag(void);

#endif
