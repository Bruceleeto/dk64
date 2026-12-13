// csStateUpdate: C from the decomp_dk64 repo (its src/global/42630_cutscene_interp.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_csStateUpdate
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


void csStateUpdate(CsState *cs, s16 csId) {
    CsNode *node;
    s32 i;
    s32 j;
    u8 ok;
    s32 stepped;
    u8 moved;
    u8 rotated;
    u8 scaleXZ;
    u8 scaleY;

    node = cs->nodes;
    if (node != NULL) {
        modelSlotGetTransformVectors(csId, &D_global_asm_807F61FC, &D_global_asm_807F6200, &D_global_asm_807F6204, &D_global_asm_807F6208, &D_global_asm_807F620C,
                                     &D_global_asm_807F6210, &D_global_asm_807F6214, &D_global_asm_807F6218, 1);
        modelSlotGetTransformVectors(csId, &D_global_asm_807F621C, &D_global_asm_807F6220, &D_global_asm_807F6224, &D_global_asm_807F6228, &D_global_asm_807F622C,
                                     &D_global_asm_807F6230, &D_global_asm_807F6234, &D_global_asm_807F6238, 1);
        csStateIntegrateMotion(cs);
        D_global_asm_807F6904 = 0;
        D_global_asm_807F6908 = 0x7FFF;
        D_global_asm_807F6906 = D_global_asm_807F6908;
        D_global_asm_807F690C = D_global_asm_807F61FC;
        D_global_asm_807F6910 = D_global_asm_807F6200;
        D_global_asm_807F6914 = D_global_asm_807F6204;
        while (node != NULL) {
            i = 0;
            ok = 1;
            while (i < node->condCount && ok) {
                ok = csCondEval(&node->conds[i], cs, csId);
                i++;
            }
            if (ok) {
                for (j = 0; j < node->cmdCount; j++) {
                    csCmdExec(&node->cmds[j], cs, csId);
                }
            }
            node = node->next;
        }
        stepped = modelSlotStepAnimations(csId);
        if (D_global_asm_807F61FC != D_global_asm_807F621C || D_global_asm_807F6200 != D_global_asm_807F6220 || D_global_asm_807F6204 != D_global_asm_807F6224 ||
            D_global_asm_807F6208 != D_global_asm_807F6228 || D_global_asm_807F620C != D_global_asm_807F622C || D_global_asm_807F6210 != D_global_asm_807F6230 ||
            D_global_asm_807F6214 != D_global_asm_807F6234 || stepped != 0) {
            moved = D_global_asm_807F61FC != D_global_asm_807F621C || D_global_asm_807F6200 != D_global_asm_807F6220 || D_global_asm_807F6204 != D_global_asm_807F6224;
            rotated = D_global_asm_807F6208 != D_global_asm_807F6228 || D_global_asm_807F620C != D_global_asm_807F622C || D_global_asm_807F6210 != D_global_asm_807F6230;
            scaleXZ = D_global_asm_807F6214 != D_global_asm_807F6234;
            scaleY = D_global_asm_807F6218 != D_global_asm_807F6238;
            modelSlotTransformBoundsAndNodes(csId, D_global_asm_807F621C, D_global_asm_807F6220, D_global_asm_807F6224, D_global_asm_807F6228, D_global_asm_807F622C, D_global_asm_807F6230, D_global_asm_807F6234,
                          D_global_asm_807F6238, moved, rotated, scaleXZ, scaleY, 1);
            cs->transformChanged = 1;
        }
        if (D_global_asm_807F6904 != 0) {
            modelSlotUpdateGroundCoords(csId, 1);
        }
        csStateEndUpdate(cs);
    }
}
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
void csCmdExec(CsCmd *cmd, CsState *cs, s16 csId);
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
