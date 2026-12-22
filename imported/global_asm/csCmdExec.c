// csCmdExec: C from the decomp_dk64 repo (its src/global/42630_cutscene_interp.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_csCmdExec
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "cutscene.h"
#include "sched.h"
#include "model.h"
#define PROTO_SKIP_hudSpawnCountdownTimer // ORIG: hides the 3-parameter prototype; the target passes a fourth argument (a3 = &D_global_asm_807F61F0 at 0x2600/0x2604 into jal 0x261c), see the declaration in front of csCmdExec
#define PROTO_SKIP_modelAnimEntrySetUnkC // ORIG: hides the (s16, s16, s16) prototype; the target passes h without call-site narrowing into jal 0x29e0, see the declaration in front of csCmdExec
#define PROTO_SKIP_effectSetDepth // ORIG: hides the u8 prototype; the target loads li a0,1 at 0x51cc, see the s8 declaration below
#include "proto/global/10130_demo_playback.h"
#include "proto/global/104F0_eeprom.h"
#include "proto/global/10E1D0_screen_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/127B00_path_playback.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/1332B0_volume_trigger.h"
#include "proto/global/133A90_prox_path.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/478F0_cutscene_cmds.h"
#include "proto/global/54150_model_anim.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5E020_hash_table.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/63810_light_queue.h"
#include "proto/global/63EC0_effect_water.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/8F4B0.h"
#include "proto/global/A7710_countdown_timer.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"

enum CsSnapMode {
    CS_SNAP_TO_GROUND = 0
};


enum CsCompareOp {
    CS_CMP_ABS_DIFF = 0,
    CS_CMP_GREATER = 1,
    CS_CMP_LESS = 2
};


enum CsCamLook {
    CS_CAM_LOOK_PATH_ACTOR = 0,
    CS_CAM_LOOK_PLAYER = 1,
    CS_CAM_LOOK_SPAWN_NODE = 2
};
void effectSetDepth(s8);
 // ORIG: csCmdSpawnSparkAndLight loads the argument with li a0,1 at 0x51cc; the shared u8 prototype gives andi a0,s4,0xff there; owner 119370 stores a0 with sb at 0x354 (type-blind) and an s8 or s32 owner breaks 478F0/80150/89250/9DD70

extern Actor *gCurrentActorPointer;

extern Actor *gPlayerPointer;


typedef struct CsTimer {
    /* 0x0 */ s16 timerId;
    /* 0x2 */ s16 modelIndex;
    /* 0x4 */ s16 value;
    /* 0x6 */ u8 active;
    /* 0x7 */ u8 pad7;
} CsTimer;


typedef struct CsSpawnReq {
    /* 0x0 */ Actor *timerActor;
    /* 0x4 */ Actor *hostActor;
    /* 0x8 */ u8 active;
} CsSpawnReq;
extern CsCmdFunc D_global_asm_80747E70[118];

typedef s32 (*CsCondFunc)(CsState *, s16, s16, s16);
extern CsCondFunc gCsCondTable[19];
extern s8 D_global_asm_80748094;
extern s16 D_80748098;
extern s16 D_global_asm_8074809C[8];
extern s16 D_global_asm_807480AC[8];
extern s16 D_global_asm_807480BC[8];
extern CsTimer gCsTimerQueue[8];
extern CsSpawnReq D_global_asm_807F61F0;
extern f32 D_global_asm_807F61FC;
extern f32 D_global_asm_807F6200;
extern f32 D_global_asm_807F6204;
extern f32 D_global_asm_807F6208;
extern f32 D_global_asm_807F620C;
extern f32 D_global_asm_807F6210;
extern f32 D_global_asm_807F6214;
extern f32 D_global_asm_807F6218;
extern f32 D_global_asm_807F621C;
extern f32 D_global_asm_807F6220;
extern f32 D_global_asm_807F6224;
extern f32 D_global_asm_807F6228;
extern f32 D_global_asm_807F622C;
extern f32 D_global_asm_807F6230;
extern f32 D_global_asm_807F6234;
extern f32 D_global_asm_807F6238;
extern s32 D_807F623C;
extern s16 D_global_asm_807F6240[600];
extern u8 D_global_asm_807F66F0[0x212];
extern s8 D_global_asm_807F6902;
extern u8 D_global_asm_807F6903;
extern s16 D_global_asm_807F6904;
extern s16 D_global_asm_807F6906;
extern s16 D_global_asm_807F6908;
extern s16 D_807F690A;
extern f32 D_global_asm_807F690C;
extern f32 D_global_asm_807F6910;
extern f32 D_global_asm_807F6914;
extern s16 D_global_asm_807F6918[16];
extern u8 D_global_asm_807F6938;
extern u8 D_807F6939;
extern s16 D_global_asm_807F693A;
extern s16 D_global_asm_807F693C;
extern u8 D_global_asm_807F693E;
extern u8 D_global_asm_807F693F;
void csModelIdTableReset(void);


extern ModelSlot *D_global_asm_807F6000;
s16 csModelSlotGetTableIndex(s16 modelId);
s16 csModelIdTableAlloc(s16 modelId, u8 isLowTable);
void csModelStateSetFirstByte(s16 modelIndex, s16 val);
void csModelStateSetByte(s16 modelIndex, s16 val, s16 byteOffset);
void csTimerQueueClear(void);
void csTimerQueueAdd(s16 timerId, s16 modelIndex, s16 val);
void csTimerQueueFire(s16 timerId);
void csScriptLoad(s16 *scriptData);
void csStateFree(CsState *cs);
void csStateInit(CsState *cs);
void csModelStateSetVars(s32 modelIndex, u8 *varsData);
void csStateTickTimers(CsState *cs);
void csStateUpdate(CsState *cs, s16 csId);
void csStateEndUpdate(CsState *cs);
void csStepAlpha(CsState *cs);
void csStateIntegrateMotion(CsState *cs);


// Cutscene condition evaluator (csCondEval): one CsCond per call, nonzero = condition holds.
// The arguments are read as cond->arg[n] (CsCond), not through CsCmd's named fields: a named field
// is canonicalised to the left compare/addu operand, the indexed read gives the target's `bne field,arg`;
// the active-actor loops use their own pointer local `activeActor` (not `actor`, the player-loop pointer) and index `j`.

// Stride view of character_change_array (PlayerStruct): indexing the shared type directly swaps the
// `addu base,off` operands of the player loops (Q0606); this record type reproduces the target.
typedef struct CsCondPlayer {
    /* 0x000 */ u8 active;
    /* 0x001 */ u8 pad1[3];
    /* 0x004 */ Actor *actor;
    /* 0x008 */ u8 pad8[0x2F0 - 0x8];
} CsCondPlayer;
 /* 0x2F0 */

extern PlayerStruct *character_change_array;

extern u8 cc_number_of_players;

extern u8 cc_player_index;

extern u8 is_cutscene_active;

extern s16 D_global_asm_8076AEF2;
#define CS_COND_PLAYER ((CsCondPlayer *)character_change_array)
u8 csCondEval(CsCond *cond, CsState *cs, s16 csId);


// Cutscene script command interpreter (csCmdExec): one 8-byte command per call.

extern u8 D_global_asm_80744824;

extern s32 current_map;

extern Actor *gLastSpawnedActor;

extern Actor *gCurrentPlayer;

extern u32 D_global_asm_807FBB68;
void hudSpawnCountdownTimer(s32, s32, u8, void *);
void modelAnimEntrySetUnkC(s16 arg0, s16 arg1, s16 arg2);
 // ORIG: case 0x4C passes h in a2 as computed (sll/sra at 0x29cc/0x29d0) into jal 0x29e0; the shared (s16, s16, s16) prototype re-narrows a2 before the call; owner 54150 narrows a0 itself (sll/sra at 0x15c0) and an s32 owner does not fdiff

void csCmdExec(CsCmd *cmd, CsState *cs, s16 csId) {
    void *dm = &csId; // FAKE: unused escape of csId: its word keeps sel at sp+0xB3 and the address-of keeps csId memory-resident (sw a2,208(sp), lh 210(sp) per 0x2D/0x76 loop iteration); a pad gives only the word (Q0174, Q0914, Q1252)
    u8 bit; // one u8 flag: the case 0x1C found flag and the case 0xE/0x7D exclusive bit
    s32 i;
    s32 slot;
    s32 h;
    u8 sel;
    f32 x;
    f32 y;
    f32 z;
    f32 px;
    f32 py;
    f32 pz;
    f32 cr;
    f32 cg;
    f32 cb;
    s16 idx;
    s16 modelId;
    PlayerState *playerState;
    Actor *actor;
    u8 pitch7;
    s32 map;
    u8 range;
    s32 exit;
    s16 flag;
    struct EffectGridAsset *asset;
    s32 hub;
    f32 sx;
    f32 sy;
    f32 sz;
    u8 pitch;
    u8 vol;
    u8 range7;
    f32 cx;
    f32 cy;
    f32 cz;
    u8 vol7;

    bit = 0;
    switch (cmd->op) {
    case CS_CMD_CAM_PATH_LOCK:
        D_global_asm_807F693C = 0x80;
        break;
    case CS_CMD_PLAYER_FORCE_REVERT:
        playerState = character_change_array->actor->customState;
        playerState->stateFlags |= 0x40000800;
        break;
    case CS_CMD_PLAYER_SPEED_SET:
        gPlayerPointer->speedXZ = cmd->a;
        break;
    case CS_CMD_CAM_ZONE_WEIGHT_SET:
        camSetZoneWeight(cmd->a, cmd->b);
        break;
    case CS_CMD_SPAWN_NODE_RESET:
        spawnNodesSendVolumeTrigger(2, cmd->a, 0, 0, 0);
        break;
    case CS_CMD_INVULNERABLE_SET:
        D_global_asm_807F6902 = cmd->a;
        break;
    case CS_CMD_SCRIPT_FLAG_SET:
        D_global_asm_807F6903 = cmd->a;
        break;
    case CS_CMD_BOX_BUFFER_FREE:
        dynamicBufferFree(&D_global_asm_807F6000[hashTableLookup(csId)].boxBuffer);
        break;
    case CS_CMD_TRI_BUFFER_RELEASE:
        modelSlotTriBufferRelease(&D_global_asm_807F6000[hashTableLookup(csId)].triBuffer);
        break;
    case CS_CMD_MAP_RESOLVE_NODE_ASSETS:
        mapResolveNodeAssets();
        break;
    case CS_CMD_SLOT_QUEUE_DISPLAY_MODE_SET:
        slotQueueSetDisplayMode(cmd->a, cmd->b, cmd->c);
        break;
    case CS_CMD_SAVE_PLAYER_DATA:
        eepromSavePlayerData();
        break;
    case CS_CMD_FLAG_BIT_SET:
        D_global_asm_807F693E |= 1 << cmd->a;
        break;
    case CS_CMD_FLAG_BIT_CLEAR:
        D_global_asm_807F693E &= ~(1 << cmd->a);
        break;
    case CS_CMD_PROX_PATH_END_BEHAVIOR_SET:
        switch (cmd->b) { // NUMERIC: proxPathSetEndBehavior bit mask (bits 1/2) from cmd->b, copied to sel
        case 0:
            sel = 0;
            break;
        case 1:
            sel = 1;
            break;
        case 2:
            sel = 2;
            break;
        case 3:
            sel = 3;
            break;
        }
        proxPathSetEndBehavior(csId, cmd->a, sel);
        break;
    case CS_CMD_SFX_NODE_SET:
        D_global_asm_80748094 = cmd->a;
        break;
    case CS_CMD_VOLUME_TRIGGER_TO_NODE:
        modelSlotGetNodePos(csId, 1, cmd->b, &x, &y, &z);
        volumeTriggerSetPosition(cmd->a, x, y, z);
        break;
    case CS_CMD_WATER_ALPHA_SET:
        effectNodeSetSubVal(cmd->a, cmd->b);
        break;
    case CS_CMD_ATTACHED_ACTORS_DAMAGE:
        i = 0;
        for (; i < D_global_asm_807FBB34; i++) {
            actor = D_global_asm_807FB930[i].actor;
            if (!(actor->flags & 0x2000) && actor->attachMode == 1 && actor->cutsceneId == csId) {
                actorAppendCallback(actor, 0, ACTOR_CB_DAMAGE_REACTION, 0, 0, 0);
            }
        }
        break;
    case CS_CMD_VOLUME_TRIGGER_ENABLED_SET:
        volumeTriggerSetEnabled(cmd->a, cmd->b);
        break;
    case CS_CMD_PLAYER_SAVED_POS_FROM_NODE:
        modelSlotGetNodePos(csId, 1, cmd->a, &px, &py, &pz);
        playerState = character_change_array->actor->customState;
        playerState->savedX = px;
        playerState->savedY = py;
        playerState->savedZ = pz;
        break;
    case CS_CMD_MODEL_FLAGS_SET:
        cs->modelFlags |= cmd->a;
        break;
    case CS_CMD_PLAYER_CALLBACK_PARAMS_SET:
        playerStateSetCallbackParameters(0, cmd->a, cmd->b, cmd->c);
        break;
    case CS_CMD_ACTOR_LIST_STATE_SET:
        actorListGetOrSetState(cmd->a, cmd->b, 1);
        break;
    case CS_CMD_CAM_GLOBAL_PATHS_SET:
        D_global_asm_807F693F = cmd->a;
        break;
    case CS_CMD_SCALE_XZ_SET:
        modelSlotSetScaleXZ(csId, 1, cmd->a / 100.0);
        break;
    case CS_CMD_MODEL_SKIP_LIST_ADD:
        modelSkipListAdd(cmd->a);
        break;
    case CS_CMD_SAVE_FLAG_SET:
        setFlag(cmd->a, cmd->b, 0);
        break;
    case CS_CMD_TEMP_FLAG_SET:
        setFlag(cmd->a, cmd->b, 2);
        break;
    case CS_CMD_GLOBAL_SAVE_FLAG_SET:
        setFlag(cmd->a, cmd->b, 1);
        break;
    case CS_CMD_COUNTDOWN_SPAWN:
        if (D_global_asm_807F61F0.active == 0) {
            spawnActor(0xB1, 0);
            actor = gCurrentActorPointer;
            D_global_asm_807F61F0.hostActor = gLastSpawnedActor;
            gCurrentActorPointer = gLastSpawnedActor;
            hudSpawnCountdownTimer(0xDC, 0x2A, cmd->a, &D_global_asm_807F61F0);
            D_global_asm_807F61F0.timerActor = gLastSpawnedActor;
            D_global_asm_807F61F0.active = 1;
            gCurrentActorPointer = actor;
        }
        break;
    case CS_CMD_COUNTDOWN_START:
        if (D_global_asm_807F61F0.active != 0) {
            hudCountdownTimerStart(D_global_asm_807F61F0.timerActor);
        }
        break;
    case CS_CMD_COUNTDOWN_DESPAWN:
        if (D_global_asm_807F61F0.active != 0) {
            deleteActor(D_global_asm_807F61F0.timerActor);
            bit = (s32)D_global_asm_807F61F0.hostActor; if (bit) {} // FAKE: the dead read keeps bit (a3) live between the despawns, splitting the &D_global_asm_807F61F0 lda range: v0 at 0x2670-0x2688, folded lui/lw %lo(D_global_asm_807F61F0+4) at 0x268c/0x2694 (Q1157, Q1253)
            deleteActor(D_global_asm_807F61F0.hostActor);
            D_global_asm_807F61F0.active = 0;
        }
        break;
    case CS_CMD_LIGHT_INDEX_SET:
        D_global_asm_807F693A = cmd->a;
        break;
    case CS_CMD_LIGHT_KEYFRAME_SET:
        actorSetTargetSlotByte(csId, cmd->a);
        break;
    case CS_CMD_PLAYER_FLAGS_SET:
        playerState = character_change_array->actor->customState;
        playerState->stateFlags |= (cmd->a << 16) + cmd->b;
        break;
    case CS_CMD_PLAYER_FLAGS_CLEAR:
        playerState = character_change_array->actor->customState;
        playerState->stateFlags &= ~((cmd->a << 16) + cmd->b);
        break;
    case CS_CMD_PLAYER_FLAGS2_SET:
        playerState = character_change_array->actor->customState;
        playerState->stateFlags2 |= (cmd->a << 16) + cmd->b;
        break;
    case CS_CMD_PLAYER_FLAGS2_CLEAR:
        playerState = character_change_array->actor->customState;
        playerState->stateFlags2 &= ~((cmd->a << 16) + cmd->b);
        break;
    case CS_CMD_TRANSITION_FADE_SET:
        screenSetTransitionFadeType(cmd->a);
        break;
    case CS_CMD_ZONE_ENTRY_DISABLED_SET:
        zoneEntrySetDisabled(cmd->a, cmd->b, cmd->c);
        break;
    case CS_CMD_PLAYER_RESPAWN:
        playerRespawnResetPhysics(cmd->a);
        break;
    case CS_CMD_COLLISION_REBUILD_RADIUS_SET:
        cs->collisionRebuildRadiusX = cmd->a;
        cs->collisionRebuildRadiusY = cmd->b;
        cs->collisionRebuildRadiusZ = cmd->c;
        break;
    case CS_CMD_LIGHT_COLOR_ADD:
        lightGetColor(&cr, &cg, &cb, D_global_asm_807F693A);
        lightSetColor(cmd->a / 1000.0 + cr, cmd->b / 1000.0 + cg, cmd->c / 1000.0 + cb, D_global_asm_807F693A);
        break;
    case CS_CMD_TRACKED_MODEL_ADD:
        if (D_global_asm_807F6938 != 16) {
            if (cmd->a != -2) {
                D_global_asm_807F6918[D_global_asm_807F6938] = cmd->a;
                D_global_asm_807F6938++;
            } else {
                D_global_asm_807F6918[D_global_asm_807F6938] = D_global_asm_807F6000[hashTableLookup(csId)].csModelId;
                D_global_asm_807F6938++;
            }
        }
        break;
    case CS_CMD_SPAWN_POS_FROM_MODEL_NODE:
        if (D_global_asm_807F6240[cmd->a] != -1) {
            modelSlotGetNodePos(D_global_asm_807F6240[cmd->a], 1, cmd->b, &D_global_asm_807F690C, &D_global_asm_807F6910, &D_global_asm_807F6914);
        }
        break;
    case CS_CMD_EFFECT_AT_MODEL_NODE:
        asset = effectGridFindByTargetId(cmd->a);
        effectSetDepth(1);
        effectCreateAtModelNode(asset, cmd->b / 100.0, csId, cmd->c, EFFECT_ANCHOR_NONE);
        break;
    case CS_CMD_ANIM_SPEED_ADD:
        h = (s16)(modelAnimEntryGetUnkC(csId, cmd->a) + cmd->b);
        if (h < 0) {
            h = 0;
        }
        modelAnimEntrySetUnkC(csId, cmd->a, h);
        break;
    case CS_CMD_PROX_PATH_ENABLED_SET:
        proxPathSetEnabled(csId, cmd->a, cmd->b);
        break;
    case CS_CMD_COLLISION_ENABLED_SET:
        cs->collisionEnabled = cmd->a;
        break;
    case CS_CMD_FLOOR_ENABLED_SET:
        cs->floorEnabled = cmd->a;
        break;
    case CS_CMD_DISABLED_PART_UPDATE:
        modelSlotUpdateTailKey(csId, 1, cmd->a, cmd->b);
        break;
    case CS_CMD_ALPHA_FADE_SET:
        cs->alphaOverride = cmd->a;
        cs->alphaTarget = cmd->b;
        cs->alphaStep = cmd->c;
        break;
    case CS_CMD_PAUSE_FLAGS_SET:
        global_properties_bitfield |= ((u16)cmd->a << 16) + (u16)cmd->b;
        break;
    case CS_CMD_GLOBAL_CS_FLAGS_SET:
        D_global_asm_807FBB68 |= ((u16)cmd->a << 16) + (u16)cmd->b;
        break;
    case CS_CMD_GLOBAL_CS_FLAGS_CLEAR:
        D_global_asm_807FBB68 &= ~(((u16)cmd->a << 16) + (u16)cmd->b);
        break;
    case CS_CMD_CONTACT_CALLBACKS_SET:
        cs->contactCallbacks = cmd->a;
        break;
    case CS_CMD_DEFERRED_PUSH_SET:
        cs->deferredPush = cmd->a;
        break;
    case CS_CMD_COLLISION_REBUILD_MODE_SET:
        cs->collisionRebuildMode = cmd->a;
        break;
    case CS_CMD_FLOOR_GRABBABLE_SET:
        cs->floorGrabbable = cmd->a;
        break;
    case CS_CMD_ACTOR_TYPE_ALPHA_SET:
        csSetActorAlphaByType(cmd->a, cmd->b, csId);
        break;
    case CS_CMD_ACTOR_TYPE_SCALE_FADE:
        csSetActorScaleFadeByType(cmd->a, cmd->b, csId);
        break;
    case CS_CMD_MAP_OFFSET_TARGET_SET:
        mapOffsetSlotSetTarget(cmd->a, cmd->b, cmd->c / 100.0f);
        break;
    case CS_CMD_MAP_OFFSET_ENABLED_SET:
        mapOffsetSlotSetEnabled(cmd->a, cmd->b);
        break;
    case CS_CMD_MAP_OFFSET_TARGET_ADD:
        mapOffsetSlotAddTarget(cmd->a, cmd->b, cmd->c / 100.0f);
        break;
    case CS_CMD_WATER_LEVEL_ADD:
        effectNodeAddTargetAndStep(cmd->a, cmd->b, cmd->c / 100.0f);
        break;
    case CS_CMD_WATER_LEVEL_SET:
        effectNodeSetTargetAndStep(cmd->a, cmd->b, cmd->c / 100.0f);
        break;
    case CS_CMD_UPDATE_MODE_SET:
        csSetObjectTrackParam(cs, cmd->a, cmd->b);
        break;
    case CS_CMD_MODEL_UPDATE_MODE_SET:
        slot = hashTableLookup(D_global_asm_807F6240[cmd->a]);
        if (slot != -1) {
            csSetObjectTrackParam(D_global_asm_807F6000[slot].csState, cmd->b, cmd->c);
        }
        break;
    case CS_CMD_CAM_PATH_START:
        csStartCamPath(cs, cmd->a, cmd->b, cmd->c);
        break;
    case CS_CMD_CAM_PATH_ACTOR_DESPAWN:
        if (cs->camPathActor != NULL) {
            deleteActor(cs->camPathActor);
            cs->camPathActor = NULL;
        }
        break;
    case CS_CMD_MAP_TRANSITION:
        mapRequestTransition(cmd->a, 0);
        break;
    case CS_CMD_MAP_THROW_HELD_SAVE_SLOT:
        playerThrowHeldActor(gCurrentPlayer);
        mapSaveSlotAndTransition(MAP_TROFF_N_SCOFF, 0, cmd->a, 2);
        break;
    case CS_CMD_MAP_EXIT_TO_PREVIOUS:
        mapTransitionToPreviousOrExit();
        break;
    case CS_CMD_MAP_WORLD_OR_LOBBY:
        D_global_asm_80744824 = SCREEN_FADE_GRADIENT;
        playerThrowHeldActor(gCurrentPlayer);
        hub = getLevelIndex(current_map, 0);
        if (mapIsLobby(current_map) != 0) {
            map = D_global_asm_8074809C[hub];
            exit = D_global_asm_807480AC[hub];
            if (isFlagSet(D_global_asm_807480BC[hub], 0) == 0) {
                if (map == 0x57) {
                    exit = 0x15;
                } else {
                    exit = 0;
                }
            }
            if (cutsceneTriggerCheck(map) == 0) {
                mapRequestTransition(map, exit);
            }
        } else {
            mapTransitionToWorldHub(hub);
        }
        break;
    case CS_CMD_MAP_SAVE_SLOT_TRANSITION:
        if (cmd->c & 0x100) {
            setIntroStoryPlaying(2);
            screenSetTransitionFadeType(SCREEN_FADE_BLACK);
        }
        switch (cmd->c & 0xFF) { // NUMERIC: low byte of cmd->c indexes the mapSaveSlotAndTransition flags 0/1/3
        case 0:
            flag = 0;
            break;
        case 1:
            flag = 1;
            break;
        case 2:
            flag = 3;
            break;
        }
        mapSaveSlotAndTransition(cmd->a, cmd->b, 0, flag);
        break;
    case CS_CMD_MAP_EXIT_CURRENT:
        mapTransitionExitCurrent(cmd->a, cmd->b);
        break;
    case CS_CMD_DEMO_PLAYBACK_START:
        demoPlaybackStart(gCurrentPlayer, cmd->a);
        break;
    case CS_CMD_ANIM_START:
        modelAnimEntryStart(csId, cmd->a, cmd->b);
        break;
    case CS_CMD_ANIM_STOP:
        modelAnimEntryStop(csId, cmd->a);
        break;
    case CS_CMD_ANIM_TIME_CLEAR:
        modelAnimEntryClearTime(csId, cmd->a);
        break;
    case CS_CMD_ANIM_SPEED_SET:
        modelAnimEntrySetUnkC(csId, cmd->a, cmd->b);
        break;
    case CS_CMD_ANIM_DIRECTION_SET:
        modelAnimEntrySetUnkF(csId, cmd->a, cmd->b);
        break;
    case CS_CMD_ANIM_LOOP_MODE_SET:
        modelAnimEntrySetUnk10(csId, cmd->a, cmd->b);
        break;
    case CS_CMD_ANIM_FRAME_RESET:
        modelAnimEntryResetFrame(csId, cmd->a, cmd->b);
        break;
    case CS_CMD_ANIM_MOTION_FLAGS_SET:
        modelAnimEntrySetUnk12(csId, cmd->a, cmd->b);
        break;
    case CS_CMD_ANIM_TIME_SET:
        modelAnimEntrySetTime(csId, cmd->a, cmd->b, cmd->c / 100.0);
        break;
    case CS_CMD_SFX_SOURCE_START:
        pitch = (cmd->b / 128) & 0xFF;
        vol = (cmd->c / 128) & 0xFF;
        range = cmd->c & 0x7F;
        if (pitch == 0) {
            pitch = 0x7F;
        }
        if (vol == 0) {
            vol = 0xFF;
        }
        i = cmd->b & 1;
        if (cs->sfxSources[i] < 0) {
            bit = cmd->b & 2;
            cs->sfxSources[i] = sfxSlotAllocateSource(csId, cmd->a, range, bit, vol, (u32)pitch / 127.0, 0);
        }
        break;
    case CS_CMD_SFX_SOURCE_START_AT_NODE:
        pitch = (cmd->b / 128) & 0xFF;
        vol = (cmd->c / 128) & 0xFF;
        range = cmd->c & 0x7F;
        if (pitch == 0) {
            pitch = 0x7F;
        }
        if (vol == 0) {
            vol = 0xFF;
        }
        i = cmd->b & 1;
        if (cs->sfxSources[i] < 0) {
            bit = cmd->b & 2;
            cs->sfxSources[i] = sfxSlotAllocateSource(csId, cmd->a, range, bit, vol, (u32)pitch / 127.0, D_global_asm_80748094);
        }
        break;
    case CS_CMD_SFX_PLAY:
        pitch = (cmd->b / 128) & 0xFF;
        vol = (cmd->c / 128) & 0xFF;
        range = cmd->c & 0x7F;
        if (pitch == 0) {
            pitch = 0x7F;
        }
        if (vol == 0) {
            vol = 0xFF;
        }
        i = cmd->b & 0x7F; // the spread, in i as in case 0x7E
        playSoundAtProp(csId, cmd->a, vol, pitch, i, range, 0.3f);
        break;
    case CS_CMD_SFX_PLAY_AT_NODE:
        pitch7 = (cmd->b / 128) & 0xFF;
        vol7 = (cmd->c / 128) & 0xFF;
        range7 = cmd->c & 0x7F;
        if (pitch7 == 0) {
            pitch7 = 0x7F;
        }
        if (vol7 == 0) {
            vol7 = 0xFF;
        }
        i = cmd->b & 0x7F; // ORIG: the spread is spilled to i's home sp+0xBC at 0x3268 (reloaded 0x327c), the slot the case 0x76 actor loop spills its index to (0x2450/0x2460)
        if (D_global_asm_80748094 > 0) {
            modelSlotGetNodePos(csId, 1, D_global_asm_80748094, &sx, &sy, &sz);
            playSoundAtPosition(sx, sy, sz, cmd->a, vol7, pitch7, i, range7, 0.3f, 0);
        } else {
            playSound(cmd->a, 0x7FFF, 63.0f, (u32)pitch7 / 127.0, 0, 0);
        }
        break;
    case CS_CMD_SFX_SOURCE_FREE:
        if (cs->sfxSources[cmd->b] >= 0) {
            sfxSlotFreeSource(cs->sfxSources[cmd->b]);
            cs->sfxSources[cmd->b] = -1;
        }
        break;
    case CS_CMD_SFX_SOURCE_VOLUME_PAN:
        sfxSetVolumeAndPan(cs->sfxSources[cmd->a], cmd->b * 0.0001220703125, cmd->c);
        break;
    case CS_CMD_PUSH_MODE_SET:
        cs->pushMode = cmd->a;
        cs->pushSpeedMax = cmd->b / 100.0f;
        cs->pushAccel = cmd->c / 100.0f;
        break;
    case CS_CMD_PUSH_MIN_SET:
        cs->pushMinX = (f32)cmd->a;
        cs->pushMinZ = (f32)cmd->b;
        break;
    case CS_CMD_PUSH_MAX_SET:
        cs->pushMaxX = (f32)cmd->a;
        cs->pushMaxZ = (f32)cmd->b;
        break;
    case CS_CMD_PUSH_ARC_SET:
        cs->pushArcMin = (f32)cmd->a;
        cs->pushArcMax = (f32)cmd->b;
        break;
    case CS_CMD_SNAP_TO_GROUND:
        if (D_global_asm_807F61FC != D_global_asm_807F621C || D_global_asm_807F6204 != D_global_asm_807F6224) {
            csSnapToGround(cmd->a, csId);
        }
        break;
    case CS_CMD_GROUND_UPDATE:
        D_global_asm_807F6904 = 1;
        break;
    case CS_CMD_VAR_SET:
        cs->vars[cmd->a] = cmd->b / 10.0f;
        break;
    case CS_CMD_ROT_ADD:
        csSetRot(cmd->a, cmd->b, cs, csId, 1);
        break;
    case CS_CMD_POS_ADD:
        csSetPos(cmd->a, cmd->b, cs, csId, 1);
        break;
    case CS_CMD_ROT_SET:
        csSetRot(cmd->a, cmd->b, cs, csId, 0);
        break;
    case CS_CMD_POS_SET:
        csSetPos(cmd->a, cmd->b, cs, csId, 0);
        break;
    case CS_CMD_TIMER_SET:
        if (cmd->a == 0) {
            cs->timers[cmd->c] = cmd->b;
        } else {
            cs->timers[cmd->c] = cs->vars[cmd->b];
        }
        break;
    case CS_CMD_STATE_BYTE_ADD:
        cs->nextStateBytes[cmd->b] += cmd->a;
        break;
    case CS_CMD_STATE_BYTE_SET:
        cs->nextStateBytes[cmd->b] = cmd->a;
        break;
    case CS_CMD_MODEL_STATE_BYTE_SET:
        if (csModelStateTrySetByte(cmd->a, cmd->b, cmd->c) == 0) {
            return;
        }
        break;
    case CS_CMD_ATTACHED_ACTORS_ALPHA_SET:
        i = 0;
        for (; i < D_global_asm_807FBB34; i++) {
            actor = D_global_asm_807FB930[i].actor;
            if (!(actor->flags & 0x2000) && actor->attachMode == 1 && actor->cutsceneId == csId) {
                if (cmd->a != 0) {
                    actor->flags2 |= 4;
                } else {
                    actor->flags2 &= ~4;
                }
            }
        }
        break;
    case CS_CMD_TABLE_CALL:
        D_global_asm_80747E70[cmd->a](cs, csId, cmd->b, cmd->c);
        break;
    case CS_CMD_PLAYER_FORCED_CONTACT:
        actorAppendCallback(character_change_array->actor, 0, ACTOR_CB_FORCED_CONTACT_SPEED, cmd->a, 0, 0);
        break;
    case CS_CMD_PLAYER_QUEUE_STATE:
        setAction(cmd->a, 0, 0);
        break;
    case CS_CMD_PLAYER_DEST_POINT:
        modelSlotGetNodePos(csId, 1, cmd->a, &cx, &cy, &cz);
        actorAppendCallbackVec3f(0, character_change_array->actor, cx, cy, cz);
        break;
    case CS_CMD_DISTANCE_OVERRIDE_SET:
        modelSlotSetDistanceOverride(csId, 1, cmd->a);
        break;
    case CS_CMD_POS_FROM_MODEL_NODE:
        if (D_global_asm_807F6240[cmd->a] != -1) {
            modelSlotGetNodePos(D_global_asm_807F6240[cmd->a], 1, cmd->b, &D_global_asm_807F621C, &D_global_asm_807F6220, &D_global_asm_807F6224);
        }
        break;
    case CS_CMD_MODEL_STATE_BYTE_ADD:
        if (D_global_asm_807F6240[cmd->a] != -1) {
            idx = hashTableLookup(D_global_asm_807F6240[cmd->a]);
            if (idx != -1) {
                if (D_global_asm_807F6000[idx].csState != NULL) {
                    bit = 1;
                    D_global_asm_807F6000[idx].csState->stateBytes[cmd->b] += cmd->c;
                }
            }
        }
        if (bit == 0) {
            return;
        }
        break;
    case CS_CMD_PATH_SPEED_SET:
        pathPlaybackSetSpeed(cs->pathHandle, cmd->a);
        break;
    case CS_CMD_PATH_LOOP_MODE_SET:
        pathPlaybackSetLoopMode(cs->pathHandle, cmd->a);
        break;
    case CS_CMD_PATH_DIRECTION_SET:
        pathPlaybackSetDirection(cs->pathHandle, cmd->a);
        break;
    case CS_CMD_PATH_LOOP_LIMIT_SET:
        pathPlaybackSetLoopLimit(cs->pathHandle, cmd->a);
        break;
    case CS_CMD_PATH_ACTIVE_SET:
        pathPlaybackSetActive(cs->pathHandle, cmd->a);
        break;
    case CS_CMD_PATH_START:
        cs->pathHandle = pathPlaybackStart(0, cmd->a, cmd->b, D_global_asm_807F621C, D_global_asm_807F6220, D_global_asm_807F6224, cmd->c);
        break;
    case CS_CMD_PATH_FREE:
        pathPlaybackFree(cs->pathHandle);
        cs->pathHandle = -1;
        break;
    case CS_CMD_PATH_STEP:
        pathPlaybackAdvance(cs->pathHandle);
        pathPlaybackGetPosition(cs->pathHandle, &D_global_asm_807F621C, &D_global_asm_807F6220, &D_global_asm_807F6224);
        break;
    case CS_CMD_NODE_ANIM_MODE_SET:
        modelSlotSetNodeAnimMode(csId, cmd->a, cmd->b);
        break;
    case CS_CMD_NODE_FRAME_SET:
        modelSlotSetNodeFrame(csId, cmd->a, cmd->b, cmd->c);
        break;
    case CS_CMD_NODE_SCROLL_SPEED_SET:
        modelSlotSetNodeScrollSpeed(csId, cmd->a, cmd->b, cmd->c);
        break;
    case CS_CMD_CAM_SHAKE:
        playerState = character_change_array->actor->customState;
        camStartShakeFromPoint(playerState->camActor, cmd->a, cmd->b, D_global_asm_807F621C, D_global_asm_807F6220, D_global_asm_807F6224, D_global_asm_807F6906, D_global_asm_807F6908);
        break;
    case CS_CMD_SHAKE_RADIUS_SET:
        D_global_asm_807F6906 = cmd->a;
        D_global_asm_807F6908 = cmd->b;
        break;
    case CS_CMD_PUSH_BOTH_SIDES_SET:
        D_global_asm_807F6000[hashTableLookup(csId)].boxBuffer.pushBothSides = cmd->a;
        break;
    case CS_CMD_MAP_CHUNK_ENABLED_SET:
        mapChunkSetEnabled(cmd->a, cmd->b);
        break;
    case CS_CMD_MAP_PORTAL_ENABLED_SET:
        mapPortalSlotSetEnabled(cmd->a, cmd->b, cmd->c);
        break;
    case CS_CMD_SFX_CHANNEL_ALLOCATE:
        if (cmd->c != 0) {
            playSong(cmd->a, cmd->c / 255.0);
        } else {
            playSong(cmd->a, 1.0f);
        }
        break;
    case CS_CMD_SFX_CHANNEL_STOP:
        sfxStopChannel(cmd->a, (u8)cmd->b);
        break;
    case CS_CMD_SEQ_CHANNEL_VOLUME_SET:
        seqRouteChannelVolume(cmd->a, cmd->b / 255.0);
        break;
    case CS_CMD_SFX_CHANNEL_TEMPO_SET:
        sfxSetChannelTempo(cmd->a, cmd->b * 0.0001220703125);
        break;
    case CS_CMD_RIDER_DRIFT_SET:
        if (cmd->a == 1) {
            cs->riderDriftX = cs->vars[cmd->b];
            cs->riderDriftZ = cs->vars[cmd->c];
        } else {
            cs->riderDriftX = cmd->b / 10.0f;
            cs->riderDriftZ = cmd->c / 10.0f;
        }
        break;
    case CS_CMD_PLAYER_EVENT:
        actorAppendEvent(0, character_change_array->actor, cmd->a, cmd->b, cmd->c, D_global_asm_807F621C, D_global_asm_807F6220, D_global_asm_807F6224);
        break;
    case CS_CMD_MODEL_SPAWN:
        modelId = modelSlotAppend(cmd->a, D_global_asm_807F690C, D_global_asm_807F6910, D_global_asm_807F6914, D_global_asm_807F6910 - D_global_asm_807F6218, 0);
        if (cmd->b == 0) {
            csStateShareScript(modelId, csId, cmd->c);
        }
        break;
    case CS_CMD_GRID_MOVE_NODE:
        gridMoveNode(csId, D_global_asm_807F621C, D_global_asm_807F6220, D_global_asm_807F6224);
        break;
    case CS_CMD_ACTOR_MESSAGE_SEND:
        csSendActorMessagePayload(cmd->a, cmd->b);
        break;
    case CS_CMD_ACTOR_TYPE_MESSAGE_SEND:
        csSendMsgByActorType(cmd->a, cmd->b);
        break;
    case CS_CMD_WEATHER_MODE_SET:
        weatherSetMode(cmd->a, cmd->b, cmd->c);
        break;
    case CS_CMD_WEATHER_STOP:
        weatherStop();
        break;
    case CS_CMD_SPAWN_NODE_SPAWN:
        spawnNodesSendVolumeTrigger(1, cmd->a, 0, 0, 0);
        break;
    case CS_CMD_SPAWN_NODE_STATE_SET:
        spawnNodesSendVolumeTrigger(3, cmd->a, cmd->b, 0, 0);
        break;
    case CS_CMD_MAP_SLOT_RECORD_SET:
        if (mapSlotSetModelRecord(cmd->a, cmd->b, cmd->c) == 0) {
            csTimerQueueAdd(cmd->a, cmd->b, cmd->c);
        }
        break;
    case CS_CMD_ANIM_SCALE_MODE_SET:
        modelAnimEntrySetUnk13(csId, cmd->a, cmd->b, cmd->c / 1000.0);
        break;
    }
}
void csSetDamageCooldownForModel(s16 modelId);
void csSendMsgByActorType(s16 actorType, s16 msgParam);
void csSendActorMessagePayload(s16 paramA, s16 paramB);
s32 csModelStateTrySetByte(s16 modelIndex, s16 val, s16 byteOffset);
void csSetObjectTrackParam(CsState *cs, s16 mode, s16 value);
s32 csIsPlayerInCutsceneState(void);
void csFreeTrackedModels(void);
void csStateShareScript(s16 dstModel, s16 srcModel, s16 val);
void csSetActorAlphaByType(s16 actorType, s16 enable, s16 csId);
void csSetActorScaleFadeByType(s16 actorType, s16 mode, s16 csId);
void csStartCamPath(CsState *cs, s16 camIdx, s16 mode, s16 c);
void csCamPathActorUpdate(void);


extern u8 D_global_asm_80750AB4;
u8 csPosOnScreenOfNearPlayer(s16 radius);


// Stride view of character_change_array (PlayerStruct camX/camY/camZ at 0x210): as CsCondPlayer, the
// shared type swaps the `addu base,off` operands of the loops below.
typedef struct CsPlayerPosView {
    /* 0x000 */ u8 active;
    /* 0x001 */ u8 pad1[3];
    /* 0x004 */ Actor *actor;
    /* 0x008 */ u8 pad8[0x208];
    /* 0x210 */ f32 camX;
    /* 0x214 */ f32 camY;
    /* 0x218 */ f32 camZ;
    /* 0x21C */ u8 pad21C[0x2F0 - 0x21C];
} CsPlayerPosView;
u8 csPosWithinRadius(s16 radius, f32 x, f32 y, f32 z);
s32 csPlayerNearPos(s16 radius);
s32 csPlayerSavedPosNearPos(s16 radius);
s32 csSpawnNodeNearPos(s16 radius, s16 minNodeIndex, s16 maxNodeIndex);
void csSnapToGround(s16 mode, s16 csId);
s32 csCompareVar(f32 *varsArray, s16 packedParam, s16 compareValue);
s32 csEvaluateParamCondition(s16 packedParam, s16 compareValue);
void csSetRot(s16 modeAndAxis, s16 rotValue, CsState *cs, s16 csId, u8 isRelative);
void csSetPos(s16 modeAndAxis, s16 posValue, CsState *cs, s16 csId, u8 isRelative);


extern EffectGridAsset D_global_asm_8071FC58;
void csCmdSpawnSparkAndLight(CsState *cs, s16 csId, s16 b, s16 c);

#endif
