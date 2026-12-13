// func_race_800257A4: C from the decomp_dk64 repo (its src/race/1770_path_follow.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_race_800257A4
#include "common.h"
#include "race.h"
#include "compiler/ido/memory.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/race/1770_path_follow.h"
#include "proto/race/7BD0_manager.h"
s32 func_race_80025770(s32 pathLength, s32 curWaypoint);
s32 func_race_8002578C(s32 pathLength, s32 curWaypoint);


/* Effect node actor spawned by spawnNodeSpawnById: participant, path cursor and the race pair it registers. */
typedef struct RaceNodeActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ RaceParticipant *participant;
    /* 0x17C */ RacePathState *path;
    /* 0x180 */ u8 pad180[4];
    /* 0x184 */ RacePair *pair;
} RaceNodeActor;


extern Actor *gCurrentActorPointer;


void func_race_800257A4(RacePathState *pathState, f32 *outPos, f32 *inPos, s32 nextWaypoint, s32 nextNextWaypoint) {
    s32 padA;
    s32 padB;
    TargetVec3f *points;
    s32 i;
    f32 closerTarget[3];
    s32 padM;
    s8 laneDiff;
    TargetVec3f *curPoint;

    points = D_global_asm_807F5FD4[pathState->targetLane];
    curPoint = &points[pathState->waypoint];
    laneDiff = pathState->lane - pathState->targetLane;
    mathPickCloserTargetPoint3D(inPos[0], inPos[1], inPos[2], curPoint, &points[nextWaypoint], &points[nextWaypoint], &points[nextNextWaypoint], &closerTarget[0], &closerTarget[1], &closerTarget[2]);
    pathState->laneBlend += 0.01 * gCurrentActorPointer->speedXZ;
    if (pathState->laneBlend >= 1.0f) {
        pathState->laneBlend = 1.0f;
        pathState->lane = pathState->targetLane;
    }
    pathState->laneOffset = mathSinF(pathState->laneBlend * 2048.0f) * (laneDiff * 300);
    for (i = 0; i < 3; i++) {
        outPos[i] = outPos[i] + pathState->laneBlend * (closerTarget[i] - outPos[i]);
    }
}


extern s32 D_global_asm_807F5FD0;
void func_race_8002597C(void);


extern u16 gMinigameCoinCount;

extern Actor *gLastSpawnedActor;
void raceInitOpponentEntities(Actor *parent);
void raceInitSplineAndOpponent(void);
void func_race_80026004(RacePathState *pathState, u8 timer, f32 amount);
void func_race_80026050(RacePathState *pathState, RaceParticipant *participant, s32 pathLength);


extern EffectGridAsset D_global_asm_8072006C;
extern EffectNode *D_race_8002FBB0[4];
extern u8 D_race_8002FBC0;
void func_race_80026098(f32 *tgt, f32 *pos);
void func_race_800261E0(RacePathState *pathState);
void func_race_80026354(RacePathState *pathState, RaceParticipant *participant, u8 spawnSparks);
void func_race_80026B20(RaceParticipant *participant);
void func_race_80026CA8(void);


extern s16 D_global_asm_80770628[];

extern f32 D_global_asm_80770B68[];

extern f32 D_global_asm_80770BC0[];
void func_race_80026D2C(f32 moveSpeed);
Gfx *func_race_80026EE4(Gfx *glist, Actor *actor);


extern Actor *gPlayerPointer;
void func_race_80026F04(void);


extern EffectGridAsset D_global_asm_80720340;

extern EffectGridAsset D_global_asm_8071FFA0;
void raceProjectileBehaviorUpdate(void);

#endif
