// csCmdPointHitEffectSpawn: C from the decomp_dk64 repo (its src/global/478F0_cutscene_cmds.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_csCmdPointHitEffectSpawn
#include "common.h"
#include "actor.h"
#include "cutscene.h"
#include "sched.h"
#include "proto/global/114270_sprite_particles.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C700_spline.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/478F0_cutscene_cmds.h"
#include "proto/global/5230_frame_timing.h"
#include "proto/global/54150_model_anim.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5E020_hash_table.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/63EC0_effect_water.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/80150_barrels.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/AA960_pickup_drops.h"
#include "proto/global/C0EE0_enemy_grid.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/FCCD0_slot_queue.h"

enum CsShopkeeperHead {
    CS_HEAD_CANDY = 0,
    CS_HEAD_CRANKY = 1,
    CS_HEAD_FUNKY = 2,
    CS_HEAD_SNIDE = 3
};


enum CsNodeAction {
    CS_NODE_ACTION_RESET = 0,
    CS_NODE_ACTION_ANIMATE = 1,
    CS_NODE_ACTION_SPAWN = 2
};


enum CsBurstLightMode {
    CS_BURST_LIGHT_FULL = 0,
    CS_BURST_AT_NODE = 10,
    CS_BURST_AT_CUTSCENE_POS = 11
};


extern Actor *gCurrentActorPointer;

extern Actor *gPlayerPointer;

extern f32 D_global_asm_807F621C;

extern f32 D_global_asm_807F6220;

extern f32 D_global_asm_807F6224;

extern PlayerStruct *character_change_array;

extern EffectGridAsset gEffectSpriteDustPuff;

extern EffectGridAsset D_global_asm_8071FFA0;
void csCmdSpawnFixedNodeEffects(CsState *cs, s16 csId, s16 b, s16 c);


extern ModelSlot *D_global_asm_807F6000;
void csCmdSpawnSparksAtNodes(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdFlickerLight(CsState *cs, s16 csId, s16 b, s16 c);


typedef struct CsBounce {
    /* 0x0 */ f32 vy;
    /* 0x4 */ f32 angle;
    /* 0x8 */ f32 speed;
    /* 0xC */ f32 padC;
} CsBounce;

extern f32 D_global_asm_807F6234;
void csCmdBouncePos(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdPeriodicNodeEffect(CsState *cs, s16 csId, s16 b, s16 c);
void csPeriodicPointEffect(s32 a, s32 b, u32 c);
void csCmdBobbingLights(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdPeriodicPointEffect(CsState *cs, s16 csId, s16 b, s16 c);


typedef struct CsCursor {
    /* 0x0 */ s32 timer;
    /* 0x4 */ s32 idx;
} CsCursor;

extern EffectGridAsset D_global_asm_8071FB54;
void csCmdPointCycleEffect(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdTagBarrelSpawnSmokeAndPuffs(CsState *cs, s16 csId, s16 b, s16 c);


extern EffectGridAsset D_global_asm_8071FE08;

extern EffectGridAsset gEffectSpriteBarrelDebrisDark;

extern EffectGridAsset gEffectSpriteBarrelDebrisLight;

extern EffectGridAsset gEffectSpriteBarrelDebrisPlank;
void csCmdSpawnBurstAtNodeOrPos(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdPeriodicEffectPair(CsState *cs, s16 csId, s16 b, s16 c);


extern EffectGridAsset gEffectSpriteFlame;
void csCmdLightPulse(CsState *cs, s16 csId, s16 b, s16 c);


extern void *D_global_asm_8074E880[];
void csCmdSpawnEffectsAtPos(CsState *cs, s16 csId, s16 b, s16 c);


enum CsPeriodicSfxPhase {
    CS_PERIODIC_SFX_WINDUP = 0,
    CS_PERIODIC_SFX_LOOP = 1,
    CS_PERIODIC_SFX_DONE = 4
};


typedef struct {
    u32 phase;
    s32 frame;
    s32 ticks;
} CsSfxState;
void csCmdPeriodicSfxAlloc(CsState *cs, s16 csId, s16 b, s16 c);
extern s16 gCsSpotLightRed;
extern s16 gCsSpotLightGreen;
extern s16 gCsSpotLightBlue;
void csCmdNodeSpotLight(CsState *cs, s16 csId, s16 b, s16 c);



typedef struct CsFlicker {
    /* 0x0 */ s32 timer;
    /* 0x4 */ f32 red;
    /* 0x8 */ f32 green;
    /* 0xC */ f32 blue;
} CsFlicker;


extern u8 is_cutscene_active;
extern f32 gCsStormRainRange;

extern u8 D_global_asm_8077058C[];

extern u8 D_global_asm_80770DC9;

extern f32 D_global_asm_80770DCC;

extern f32 D_global_asm_80770DD0;

extern f32 D_global_asm_80770DD4;
void csCmdStormLightningRain(CsState *cs, s16 csId, s16 b, s16 c);


extern EffectGridAsset D_global_asm_8071FBC8;
void csCmdSpawnEffectAtNode(CsState *cs, s16 csId, s16 b, s16 c);
void csSplineLightStep(f32 *cursor, s16 path, s16 count, f32 step);
void csCmdSplineLights(CsState *cs, s16 csId, s16 b, s16 c);
extern f32 gCsSpotLightInnerAngle;
extern f32 gCsSpotLightOuterAngle;
void csCmdNodeSpotLightFov(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSpawnRandomEffectAtPos(CsState *cs, s16 csId, s16 b, s16 c);


extern EffectGridAsset D_global_asm_80720A7C;
void csCmdRandomPointEffects(CsState *cs, s16 csId, s16 b, s16 c);
extern f32 gCsDripScale;
extern u8 gCsDripColor[4];

extern EffectGridAsset gEffectSpriteWaterDrip;
void csCmdGroundPointEffect(CsState *cs, s16 csId, s16 b, s16 c);


extern EffectGridAsset gEffectSpriteStrawTuft;

extern EffectGridAsset gEffectSpriteStrawBundle;

extern EffectGridAsset D_80720E74;

extern EffectGridAsset gEffectSpriteStrawWisp;
void csCmdSpawnMultiRingParticles(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdChanceNodeEffect(CsState *cs, s16 csId, s16 b, s16 c);


typedef struct CsFloatPair {
    f32 a;
    f32 b;
} CsFloatPair;


extern EffectGridAsset D_global_asm_80720BC4;
void csCmdInterpolateFloatPair(CsState *cs, s16 csId, s16 b, s16 c);



extern f32 D_global_asm_807F622C;
void csCmdPeriodicIntervalEffects(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSpawnEffectsAtNodeRange(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdPeriodicSfx(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdNodeTargetLights(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdExtraObjectAttach(CsState *cs, s16 csId, s16 b, s16 c);


extern EffectGridAsset gEffectSpriteCloud;
void csCmdPeriodicProximityEffects(CsState *cs, s16 csId, s16 b, s16 c);


typedef struct CsPointHitState {
    /* 0x00 */ s32 idx;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 active;
    /* 0x0C */ s32 delay;
    /* 0x10 */ s32 count;
    /* 0x14 */ s32 introWave;
    /* 0x18 */ s32 stopped;
    /* 0x1C */ s32 countingDown;
} CsPointHitState;
extern f32 D_global_asm_807480F0;
extern s32 D_global_asm_807480F4;
extern s32 D_global_asm_807480F8;
extern s32 D_global_asm_807480FC;
extern s32 D_global_asm_80748100;
extern f32 D_global_asm_80748104;
extern u8 D_global_asm_80748108;
extern s32 D_global_asm_8074810C;
extern s32 D_global_asm_80748110;
extern s32 D_global_asm_80748114;
extern f32 D_80748118;


void csCmdPointHitEffectSpawn(CsState *cs, s16 csId, s16 b, s16 c) {
    s32 start;
    u8 hit;
    CsPointHitState *p;
    s32 pad0;
    f32 t;
    s32 pad1;
    Actor *a;
    u8 ok;
    s32 pad2;
    s32 s;
    f32 u;
    s32 pad3[2];
    f32 vec[3];

    hit = 0;
    if (cs->data == NULL) {
        p = malloc(0x1C);
        cs->data = p;
        p->idx = 0;
        p->timer = D_global_asm_807480F4;
        p->active = 0;
        p->delay = 0;
        p->count = 0;
        p->introWave = 0;
        p->stopped = 0;
        p->countingDown = 0;
    }
    p = cs->data;
    if (b == 0) {
        if (D_global_asm_80748108 != 0) {
            return;
        }
        if (p->active != 0 && p->introWave == 0) {
            return;
        }
        start = p->idx;
        p->idx++;
        if (p->idx == 0x36) {
            p->idx = 0;
        }
        while (!hit && start != p->idx) {
            if (sqrtf((character_change_array->camX - D_global_asm_807F5FD4[0][p->idx].x) * (character_change_array->camX - D_global_asm_807F5FD4[0][p->idx].x) + (character_change_array->camY - D_global_asm_807F5FD4[0][p->idx].y) * (character_change_array->camY - D_global_asm_807F5FD4[0][p->idx].y) +
                      (character_change_array->camZ - D_global_asm_807F5FD4[0][p->idx].z) * (character_change_array->camZ - D_global_asm_807F5FD4[0][p->idx].z)) < D_global_asm_807480F0) {
                effectSetDepth(1);
                effectSetFrameDelay(3);
                effectSetSpeed(0);
                effectSetCallback(effectLightGrowShrinkUpdate);
                effectSetMaxDistance(0x320);
                drawSpriteAtPosition(&D_global_asm_80720BC4, 2.5f, D_global_asm_807F5FD4[0][p->idx].x, D_global_asm_807F5FD4[0][p->idx].y, D_global_asm_807F5FD4[0][p->idx].z);
                hit = 1;
            } else {
                p->idx++;
                if (p->idx == 0x36) {
                    p->idx = 0;
                }
            }
        }
        return;
    }
    if ((~global_properties_bitfield & 0x10) || gPlayerPointer->state == 0x63) {
        if (p->timer < 200) {
            p->timer = D_global_asm_807480F4;
        }
        sfxStopChannel(0x54, 0);
        p->active = 0;
        return;
    }
    if (p->active != 0) {
        if (p->delay == 0) {
            if (p->introWave != 0) {
                t = (rand() >> 15) % 800 - 400.0;
                u = (rand() >> 15) % 800 - 400.0;
                actorListSpawnNodeEntry(0x5C, 1820.0f + t, 500.0f, 3614.0f + u, 0, D_global_asm_80748104, 0, vec);
            } else {
                t = (rand() >> 15) % D_global_asm_8074810C - D_global_asm_8074810C * 0.5;
                u = (rand() >> 15) % D_global_asm_8074810C - D_global_asm_8074810C * 0.5;
                actorListSpawnNodeEntry(0x5C, gPlayerPointer->x + t, gPlayerPointer->y + D_global_asm_80748100, gPlayerPointer->z + u, 0, D_global_asm_80748104, 0, vec);
            }
            if (p->introWave) {
                p->delay = D_global_asm_80748114;
            } else {
                p->delay = D_global_asm_807480FC;
            }
            p->count--;
            if (p->count == 0) {
                if (isFlagSet(0x12B, 0) == 0) {
                    p->timer = 0x50;
                } else {
                    p->timer = D_global_asm_807480F4;
                    sfxStopChannel(0x54, 0);
                }
                p->active = 0;
                p->introWave = 0;
                setFlag(0x12B, 1, 0);
            }
        } else {
            p->delay--;
        }
        if (p->introWave != 0) {
            return;
        }
        if (gPlayerPointer->state == 0x63) {
            return;
        }
        s = gPlayerPointer->chunkIndex;
        if (s == 0 || s == 7 || s == 2 || s == 3) {
            sfxStopChannel(0x54, 0);
            p->timer = D_global_asm_807480F4;
            p->active = 0;
        }
    } else {
        if (p->stopped == 0 && isFlagSet(0x12C, 0)) {
            p->stopped = 1;
        }
        if (gPlayerPointer->chunkIndex == 0xD) {
            ok = 0;
            a = getSpawnerTiedActor(0x1F, 0);
            if (a != NULL && a->state == 0x27 && a->sub4->animId == 0x362 && a->subState == 2) {
                p->timer = 0x65;
                ok = 1;
            }
        } else {
            ok = 1;
        }
        if (ok == 0 && p->countingDown == 0) {
            return;
        }
        if (p->stopped != 0) {
            return;
        }
        s = gPlayerPointer->chunkIndex;
        if (s == 0) {
            return;
        }
        if (s == 7 || s == 2 || s == 3) {
            return;
        }
        p->countingDown = 1;
        p->timer--;
        if (p->timer == 0x64) {
            if (isFlagSet(0x12C, 0) == 0) {
                playSong(0x54, 1.0f);
            }
        }
        if (p->timer == 0x32) {
            if (isFlagSet(0x12B, 0) == 0) {
                playCutscene(0, 0x17, 1);
                p->introWave = 1;
            }
        }
        if (p->timer == 0) {
            p->active = 1;
            p->countingDown = 0;
            p->count = p->introWave ? D_global_asm_80748110 : D_global_asm_807480F8;
            p->delay = 0;
        }
    }
}
void csCmdPlayerProximityPointCheck(CsState *cs, s16 csId, s16 b, s16 c);
extern f32 D_global_asm_8074811C;
extern f32 D_global_asm_80748120;
extern f32 D_global_asm_80748124;
extern f32 D_global_asm_80748128;
extern s32 D_global_asm_8074812C;
extern s32 D_global_asm_80748130;
extern s32 D_80748134;
extern f32 D_80748138;
extern s32 D_8074813C;
extern f32 D_global_asm_80748140;
extern f32 D_global_asm_80748144;
extern s32 D_global_asm_80748148;
extern f32 D_global_asm_8074814C;
extern s32 D_global_asm_80748150;
extern u8 D_global_asm_80748154[20];

extern EffectGridAsset D_global_asm_80720BE8;
void csCmdSpawnDirectionalEffects(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSpawnScaledSphereEffects(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSpawnModelNodeEffects(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdGetModelNodeAndProject(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSpawnRandomJitterEffects(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSpawnEffectAtRandomNode(CsState *cs, s16 csId, s16 b, s16 c);


extern EffectGridAsset gEffectSpriteBurstGreen;
void csCmdPointListEffect(CsState *cs, s16 csId, s16 b, s16 c);
extern u8 gCsFallingSparkleColor[4];
extern f32 gCsFallingSparkleScale;
void csCmdSpawnFallingSparkles(CsState *cs, s16 csId, s16 b, s16 c);


extern EffectGridAsset gEffectSpritePlankRed;
void csCmdSpawnTumbleBounceRing(CsState *cs, s16 csId, s16 b, s16 c);


extern EffectGridAsset D_global_asm_8071FC8C;
void csCmdSpawnOrbitingPuffs(CsState *cs, s16 csId, s16 b, s16 c);


typedef struct CsBlink {
    /* 0x0 */ u32 time;
    /* 0x4 */ s32 state;
} CsBlink;
void csCmdBlinkNodeFrames(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSpawnPointParticles(CsState *cs, s16 csId, s16 b, s16 c);


extern EffectGridAsset D_global_asm_8071FC40;
void csCmdSpawnDustPuffs(CsState *cs, s16 csId, s16 b, s16 c);



typedef struct CsLookAt {
    /* 0x00 */ f32 mtx[4][4];
    /* 0x40 */ f32 y;
} CsLookAt;
#define RAND_FRACTION(n) ((f32)((rand() >> 15) % (n)) / (f64)(n))
void csCmdCameraLookAtMatrixUpdate(CsState *cs, s16 csId, s16 b, s16 c);


typedef struct CsOrbitCounters { // angle counters; mathSinF takes their low 16 bits
    /* 0x0 */ s32 scaleX;
    /* 0x4 */ s32 scaleY;
    /* 0x8 */ s32 bob;
} CsOrbitCounters;

extern EffectGridAsset gEffectSpriteCandyHead;

extern EffectGridAsset gEffectSpriteCrankyHead;

extern EffectGridAsset gEffectSpriteSnideHead;

extern EffectGridAsset gEffectSpriteFunkyHead;

extern EffectGridAsset gEffectSpriteArrow;
void csCmdSpawnOrbitingSparks(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSpawnSphereEffects(CsState *cs, s16 csId, s16 b, s16 c);


extern EffectGridAsset D_global_asm_807212B0;

extern EffectGridAsset D_global_asm_807212C8;

extern EffectGridAsset D_global_asm_80720340;
void csCmdSpawnPuffBurst(CsState *cs, s16 csId, s16 b, s16 c);
s32 csIsCamChunk4OrC(void);



enum CsFadePhase {
    CS_FADE_WAIT = 0,
    CS_FADE_RISE = 1,
    CS_FADE_FALL = 2
};


typedef struct CsFade {
    /* 0x0 */ u8 phase;
    /* 0x2 */ u16 timer;
    /* 0x4 */ f32 level;
} CsFade;



extern PlayerState *extra_player_info_pointer;

extern s32 current_map;

extern s16 gFogNear;

extern f32 gCsFadeLevel;
void csCmdSfxFadeLoop(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSpawnFallingWhiteSparks(CsState *cs, s16 csId, s16 b, s16 c);



extern u8 D_global_asm_8076A0AB;

extern u8 D_global_asm_807446F0[];

extern s16 D_global_asm_80744710[];

extern PauseKongTables D_global_asm_807505A4;
void csCmdHubWorldItemsAdjust(CsState *cs, s16 csId, s16 b, s16 c);



extern EffectGridAsset gEffectSpriteTwinkle;
void csCmdSpawnRandomNodeParticles(CsState *cs, s16 csId, s16 b, s16 c);

extern u16 gWorldBananaDeliveryGoals[];

extern u16 gLevelCollectibleCounts[];
void csCmdShowRemainingDigits(CsState *cs, s16 csId, s16 b, s16 c);




typedef struct CsPartF32 {
    /* 0x00 */ f32 frames;
    /* 0x04 */ f32 t;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 z;
    /* 0x14 */ f32 dx;
    /* 0x18 */ f32 dy;
    /* 0x1C */ f32 dz;
    /* 0x20 */ f32 t2;
    /* 0x24 */ f32 rate;
} CsPartF32;
void csCmdCameraVectorTargetUpdate(CsState *cs, s16 csId, s16 b, s16 c);
extern s32 D_8074817C;
extern s16 D_global_asm_80748180[16][2];
void csCmdStepSequenceProgress(CsState *cs, s16 csId, s16 b, s16 c);
extern s16 gCsModelKeyValues[13][2];
void csCmdLookupSlotKey(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSetParam49(CsState *cs, s16 csId, s16 b, s16 c);


extern s16 D_global_asm_807F6240[];
extern s16 gCsModelStepOrder[16];
void csCmdModelStepAnimation(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSetModelSlotByte5F(CsState *cs, s16 csId, s16 b, s16 c);


extern u64 D_global_asm_807445B0;

extern u64 osGetTime(void);
void csCmdCountdownTimer(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdNop(CsState *cs, s16 csId, s16 b, s16 c);
extern u8 gCsModelCycleOrder[24];
void csCmdFindSlotIdMatch(CsState *cs, s16 csId, s16 b, s16 c);



extern u64 osGetTime(void);

typedef struct CsFxEnt {
    /* 0x0 */ u8 state;
    /* 0x1 */ u8 pad1;
    /* 0x2 */ s16 timer;
    /* 0x4 */ u8 active;
    /* 0x5 */ u8 pad5;
} CsFxEnt;
 /* 0x6 */
typedef struct CsFx {
    /* 0x00 */ u64 last;
    /* 0x08 */ s64 duration;
    /* 0x10 */ s64 left;
    /* 0x18 */ CsFxEnt ent[9];
    /* 0x4E */ u8 unk4E;
    /* 0x4F */ u8 cool;
} CsFx;
 /* 0x50 */
extern f32 D_global_asm_80770BC0[];
void csCmdStepCameraFrac(CsState *cs, s16 csId, s16 b, s16 c);


typedef struct CsNodePair {
    /* 0x0 */ s16 a;
    /* 0x2 */ s16 b;
} CsNodePair;
extern s16 gCsPairStateIds[6][2];
extern CsNodePair gCsPairSlotNodes[15];
void csCmdResolveNodePair(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdEnemyGridCellSet(CsState *cs, s16 csId, s16 b, s16 c);
s32 csCondSyncActorAnim(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdStepMultiModelAnimations(CsState *cs, s16 csId, s16 b, s16 c);
void func_8002D6F8(s16);
void csCmdFreeModelSlotIndex(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdVarAdd(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdCopyTargetPosSub10(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdVarIncrement(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdStoreAttachLocalPos(CsState *cs, s16 csId, s16 b, s16 c);


extern f32 D_global_asm_807F6228;

extern f32 D_global_asm_807F6230;

extern f32 D_global_asm_807F6238;

typedef struct CsSavedTransform {
    /* 0x00 */ f32 v[10];
} CsSavedTransform;
void csCmdTransformSave(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdTransformRestore(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdVarSlotDelta(CsState *cs, s16 csId, s16 b, s16 c);


extern s16 D_global_asm_807F6240[];
void csCmdPosFromNode(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSlotQueueSelectPlayer(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSetSpawnRespawnHold(CsState *cs, s16 csId, s16 b, s16 c);
extern f32 gCsLightColorMin[3];
extern f32 gCsLightColorMax[3];
extern s32 D_80748298;
extern s32 D_8074829C;
extern s32 D_807482A0;
extern f32 gCsLightColorStep;
extern s32 D_807482A8;
extern s32 D_807482AC;

extern s32 D_global_asm_807F6C28;
void csCmdStepLightColor(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSetCartDamage(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdNoop(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdAllocSlotPointer(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdEnableEffectNodes5And6(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdResetEffectNodes5And6(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdEffectNodeStepAlpha(CsState *cs, s16 csId, s16 b, s16 c);


extern Actor *gLastSpawnedActor;
void csCmdSpawnActorNodeByCase(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSetPositionPreset(CsState *cs, s16 csId, s16 b, s16 c);
u8 csCondVarLess(CsState *cs, s16 csId, s16 b, s16 c);
u8 csCondCollectedSufficientItems(CsState *cs, s16 csId, s16 b, s16 c);
u8 csCondWorldHubFlagSet(CsState *cs, s16 csId, s16 b, s16 c);
u8 csCondActorFacingPos(CsState *cs, s16 csId, s16 b, s16 c);


extern u8 cc_number_of_players;
s32 csFindPlayerSlotByModel(s32 cutsceneId, s32 b);
s32 csCondFindPlayerSlotByModel(CsState *cs, s16 csId, s16 b, s16 c);
u8 csCondIsMpGameMode5(CsState *cs, s16 csId, s16 b, s16 c);
s32 csCondDepositItem(CsState *cs, s16 csId, s16 b, s16 c);
s32 csCondPlayerNearFixedPoint(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdDecayTargetPosCoord(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdRotXAdjust(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSpawnFourNodeEntries(CsState *cs, s16 csId, s16 b, s16 c);


typedef struct CsShakeCounter {
    /* 0x0 */ s32 armed;
    /* 0x4 */ s32 shakesLeft;
} CsShakeCounter;

typedef struct CsAnimPair {
    /* 0x0 */ s32 lastAnimA;
    /* 0x4 */ s32 lastAnimB;
} CsAnimPair;
void csCmdCamShakeOnAnim(CsState *cs, s16 csId, s16 b, s16 c);


extern s16 D_global_asm_80770628[];

extern f32 D_global_asm_80770B68[];
void csCmdPlayAnimSlotB(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdPlayAnimSlot1(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdAllocAnimTracking(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdCameraShakeOnModelAnim(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSpawnSparksOnModelAnim(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSpawnPuffsOnModelAnim(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSfxOnAnimChange(CsState *cs, s16 csId, s16 b, s16 c);


typedef struct {
    f32 x, y, z;
} CsTrailPoint;


typedef struct {
    CsTrailPoint pts[30];
    s32 anim[2];
} CsTrail;


extern f32 D_global_asm_807F61FC;

extern f32 D_global_asm_807F6200;

extern f32 D_global_asm_807F6204;
extern s16 gCsTrailHeadIndex;
void csCmdSpawnParticleTrail(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSetCeilAndFloorAtPos(CsState *cs, s16 csId, s16 b, s16 c);


typedef struct {
    s32 pause;
    s32 cooldown;
    s32 angle;
} CsSineState;
void csCmdSineMotionUpdate(CsState *cs, s16 csId, s16 b, s16 c);
extern s32 gCsBeatRampPeak;
extern s32 gCsBeatRampInterval;
extern s32 gCsBeatTopSpeedHold;
extern s32 gCsBeatCoastSpeed;
extern s32 gCsBeatInitialPeriod;
extern s32 gCsBeatPeriodStep;
extern f32 gCsBeatStopTolerance;
extern s32 gCsBeatRampStep;
extern s32 D_807482D4;
extern f32 gCsBeatAltStopTime;


enum CsBeatPhase {
    CS_BEAT_RAMP_UP = 0,
    CS_BEAT_TOP_SPEED = 1,
    CS_BEAT_COAST_TO_STOP = 2,
    CS_BEAT_WAIT = 3
};


typedef struct {
    s32 phase;
    s32 timer;
    s32 parity;
    s32 period;
    s32 lastBeat;
    s32 ambientTimer;
} CsBeatState;
void csCmdBeatSyncAnimation(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdAnimProgressFromCounter(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdAnimProgressFromHubItems(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdAnimStepInterpolate(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdFindNearestActorToCamera(CsState *cs, s16 csId, s16 b, s16 c);



typedef struct CsPatBuf {
    /* 0x0 */ u8 buf[4];
    /* 0x4 */ u8 head;
    /* 0x5 */ u8 tail;
} CsPatBuf;
void csCmdPatternBufferMatch(CsState *cs, s16 csId, s16 b, s16 c);


typedef struct CsSeqBuf {
    /* 0x0 */ u8 buf[5];
    /* 0x5 */ u8 head;
    /* 0x6 */ u8 tail;
} CsSeqBuf;
void csSeqMatch(CsState *cs, s16 csId, s16 val, u8 *pat, s32 len, s16 okId, s16 failId);
void csCmdSeqMatchPattern4(CsState *cs, s16 csId, s16 val, s16 c);
void csCmdSeqMatchPattern5(CsState *cs, s16 csId, s16 val, s16 c);
void csCmdSeqMatchPattern3(CsState *cs, s16 csId, s16 val, s16 c);
void csCmdSeqMatchPattern4B(CsState *cs, s16 csId, s16 val, s16 c);
void csCmdRandomizeCutsceneTimer(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSpawnBurstColoredLights(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSlotQueuePurchaseFlag(CsState *cs, s16 csId, s16 b, s16 c);
void csCmdSumFlagsE6ThroughEA(CsState *cs, s16 csId, s16 b, s16 c);
s32 csCondFlags82Or83(CsState *cs, s16 csId, s16 b, s16 c);
u8 csCondCheckSlotMapIndex(CsState *cs, s16 csId, s16 b, s16 c);


extern s16 gWorldGoldenBananaGoals[];
u8 csCondCheckFrameTimingMap(CsState *cs, s16 csId, s16 b, s16 c);
u8 csCondCheckKongItems(CsState *cs, s16 csId, s16 b, s16 c);
s32 csCondCheckAllKongs(CsState *cs, s16 csId, s16 b, s16 c);


enum CsBobPulsePhase {
    CS_BOB_PULSE_GROW = 0,
    CS_BOB_PULSE_SHOW = 1,
    CS_BOB_PULSE_PAUSED = 2,
    CS_BOB_PULSE_SHRINK = 3
};


// Per-effect state of csEffectBobAndPulseUpdate, malloc'd into EffectNode.allocation on the first frame.
typedef struct CsBobPulseState {
    /* 0x0 */ s16 phase;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ f32 baseY; // spawn height the effect bobs around
} CsBobPulseState;


extern s8 gCsHintFinished;

extern s8 gCsHintIndex;
void csEffectBobAndPulseUpdate(EffectNode *e, u8 *flag);


extern EffectGridAsset gEffectSpriteWrinkly;
void csCmdSpawnActorAtPoint(CsState *cs, s16 csId, s16 b, s16 c);
u8 csCondAudioFlag(CsState *cs, s16 csId, s16 b, s16 c);
u8 csCondActorInFront(CsState *cs, s16 csId, s16 b, s16 c);
u8 csCondTrue(CsState *cs, s16 csId, s16 b, s16 c);


extern s8 gActiveRingIdx;
void csCmdSetFlag1C1Or1C2(CsState *cs, s16 csId, s16 b, s16 c);


extern u8 cc_player_index;
u8 csCondKongHasHubItems(CsState *cs, s16 csId, s16 b, s16 c);
u8 csCondCountFlags261Ge4(CsState *cs, s16 csId, s16 b, s16 c);

#endif
