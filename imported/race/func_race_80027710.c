// func_race_80027710: C from the decomp_dk64 repo (its src/race/36B0_racer_ai.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_race_80027710
#include "common.h"
#include "race.h"
#include "actor.h"
#include "sched.h"
#include "text.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/131B0_rumble.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/126260_command_queue.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/166A0_random.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/80150_barrels.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/ACDC0_pause_menu.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/race/1770_path_follow.h"
#include "proto/race/36B0_racer_ai.h"
#include "proto/race/7BD0_manager.h"


// Race car actors (func_race_80028440, raceObstacleCarBehaviorUpdate): Actor plus their
// component pointers from 0x178 on.
typedef struct RaceCarActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ RaceParticipant *participant;
    /* 0x17C */ RacePathState *path;
    /* 0x180 */ u8 *bumpCooldown; // func_race_800280E8: no new bump while nonzero
    /* 0x184 */ RaceTarget *raceTarget;
} RaceCarActor;


// The racers the cars and the race camera follow: the participant is the customState (0x174),
// the path cursor the second component.
typedef struct RacePathActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ RacePathState *path;
} RacePathActor;


extern Actor *gCurrentActorPointer;
s32 raceGetWaypointDiff(s32 pathLength, RacePathState *curA, RacePathState *curB);


f32 func_race_80027710(s32 pathLength, Actor *actor, RacePathState *cursor) {
    s32 nextIdx;
    s32 nextNextIdx;
    TargetVec3f *points;
    TargetVec3f *cur;
    TargetVec3f *p1;
    TargetVec3f *p2;
    TargetVec3f out;
    f32 d2;
    f32 e2;

    nextIdx = func_race_80025770(pathLength, cursor->waypoint);
    nextNextIdx = func_race_80025770(pathLength, nextIdx);
    points = D_global_asm_807F5FD4[cursor->lane];
    p1 = &points[nextIdx];
    p2 = &points[nextNextIdx];
    cur = &points[cursor->waypoint];
    mathPickCloserTargetPoint3D(actor->x, actor->y, actor->z, cur, p1, p1, p2, &out.x, &out.y, &out.z);
    d2 = SQ(cur->x - p1->x) + SQ(cur->y - p1->y) + SQ(cur->z - p1->z);
    return sqrtf((e2 = SQ(cur->z - out.z) + (SQ(cur->x - out.x) + SQ(cur->y - out.y))) / d2); // ORIG: target stores e2 to its home 76(sp) at 0x1b0 and reloads at 0x1b4
}
f32 raceGetPathDistance(s32 pathLength, u16 laneIndex, u16 waypointIndex);
f32 func_race_80027920(Actor *actorA, RacePathState *curA, Actor *actorB, RacePathState *curB);
void func_race_80027AF8(RacePathState *cursor, s8 dir);
void func_race_80027B30(RacePathState *cursor);
f32 func_race_80027BD0(RacePathState *cursor, RaceParticipant *state, RaceParticipant *leaderState);


extern EffectGridAsset D_global_asm_80720120;
void func_race_80027C60(void);
extern RaceCurvePoint D_race_8002FBD0[6];
extern RaceVec3f D_race_8002FC00[1];
void func_race_80027CE8(void);
void func_race_800280E8(RacePathState *cursor);
void func_race_800282D8(void);


extern s16 D_global_asm_80770628[];

extern f32 D_global_asm_80770B68[];

extern f32 D_global_asm_80770BC0[];
void func_race_800283D4(f32 moveSpeed);
extern s32 D_race_8002FC0C[5];
void func_race_80028440(void);


extern PlayerStruct *character_change_array;
void func_race_80028AD0(void);
void raceFindNearestWaypoint(RacePathState *cursor);
void raceObstacleCarBehaviorUpdate(void);

#endif
