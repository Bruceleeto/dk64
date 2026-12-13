// func_race_8002F784: C from the decomp_dk64 repo (its src/race/A960_route_gates.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_race_8002F784
#include "common.h"
#include "race.h"
#include "sched.h"
#include "compiler/ido/memory.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/race/1770_path_follow.h"
#include "proto/race/52B0_competitor_motion.h"
#include "proto/race/7BD0_manager.h"
#include "proto/race/A960_route_gates.h"

typedef struct RaceRouteTable {
    /* 0x00 */ u8 routeCount;
    /* 0x01 */ u8 pad1[3];
    /* 0x04 */ RaceRoute *routes;
    /* 0x08 */ u16 waypointCount;
    /* 0x0A */ u8 pad2[2];
    /* 0x0C */ RaceWaypoint *waypoints;
} RaceRouteTable;
extern RaceRouteTable *sRaceRouteTable;

extern Actor *gCurrentActorPointer;

extern Actor *gLastSpawnedActor;

extern PlayerStruct *character_change_array;

extern u8 cc_number_of_players;
RaceRoute *func_race_8002E960(u8 idx);
RaceWaypoint *func_race_8002E9AC(u8 idx);
void raceLoadRouteData(u8 *data);


extern u16 gMinigameCoinCount;
void raceInitRoute(s32 routeAssetId);
void raceScaleVelocity(Actor *actor, f32 scaleFactor);
void raceSpawnGateActor(f32 scaleFactor, s32 kind, u8 mode);
void raceInitGateActors(RaceWaypoint *node);
f32 raceLineIntersectParam(f32 x1, f32 y1, f32 dx1, f32 dy1, f32 x2, f32 y2, f32 dx2, f32 dy2);
u8 raceCheckGateCrossed(RaceWaypoint *node);
u8 raceIsFacingWaypoint(RaceWaypoint *node);
f32 func_race_8002F304(RaceWaypoint *node, f32 x, f32 z);
void raceActivateNextGate(RaceParticipant *tracker, RaceRoute *route);
void raceAdvanceActiveGate(RaceParticipant *tracker, RaceRoute *route);
void raceUpdateLapAndWaypointTracker(RaceParticipant *tracker);


f32 func_race_8002F784(RaceRoute *route, RaceParticipant *trackerA, RaceParticipant *trackerB) {
    s32 diff;
    f32 acc;
    f32 prevX;
    f32 prevZ;
    s32 first;
    s32 cur;
    s32 end;
    RaceWaypoint *node;
    s32 idx;
    u16 val;

    cur = trackerA->lap * route->count + trackerA->routePos;
    end = trackerB->lap * route->count + trackerB->routePos;
    diff = end - cur;
    acc = trackerA->nextPointDist - trackerB->nextPointDist;
    if (diff < 0) {
        cur ^= end;
        end ^= cur;
        cur ^= end;
        acc = -acc;
    }
    first = 1;
    if (cur != end) {
        for (; cur <= end; cur++) {
            idx = cur % route->count;
            val = route->items[idx];
            node = func_race_8002E9AC(val);
            if (!first) {
                acc += func_race_8002F304(node, prevX, prevZ);
            }
            first = 0;
            prevX = node->x;
            prevZ = node->z;
        }
    }
    acc *= diff >= 0 ? 1 : -1;
    return acc;
}
f32 func_race_8002F90C(RaceRoute *route, RaceParticipant *tracker, RaceParticipant *actorState);
void func_race_8002F950(RaceParticipant *actorState);

#endif
