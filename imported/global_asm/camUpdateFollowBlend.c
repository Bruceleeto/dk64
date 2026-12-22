// camUpdateFollowBlend: C from the decomp_dk64 repo (its src/global/201B0_camera.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_camUpdateFollowBlend
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "proto/global/10130_demo_playback.h"
#include "proto/global/10E1D0_screen_transition.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/131B0_rumble.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C700_spline.h"
#include "proto/global/2C910.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5650_timer_queue.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/E4090_player_input.h"
#include "proto/global/F56F0_player_weapon.h"

typedef struct CamSplineKeyPosLook {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ s16 lookX;
    /* 0x8 */ s16 lookY;
    /* 0xA */ s16 lookZ;
    /* 0xC */ u8 fov;
    /* 0xD */ s8 pitch;
} CamSplineKeyPosLook;
 // size = 0xE

typedef struct CamSplineKeyPos {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ u8 fov;
    /* 0x7 */ s8 pitch;
} CamSplineKeyPos;
 // size = 0x8

// point types 1 (fixed eye) and 2 (eye at most maxDist from the target, toward x/y/z)
typedef struct CamPathPointPos {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ s16 maxDist;
} CamPathPointPos;


// point type 3: eye on the segment from x/y/z to x+dx/y+dy/z+dz closest to the target
typedef struct CamPathPointSegment {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ s16 dx;
    /* 0x8 */ s16 dy;
    /* 0xA */ s16 dz;
} CamPathPointSegment;


// point types 10, 15, 16: eye at angle/dist/height from the target, each blended start -> end over the step
typedef struct CamPathPointOrbit {
    /* 0x0 */ s16 angleEnd;
    /* 0x2 */ s16 angleStart;
    /* 0x4 */ s16 distEnd;
    /* 0x6 */ s16 distStart;
    /* 0x8 */ s16 heightEnd;
    /* 0xA */ s16 heightStart;
    /* 0xC */ u8 fovEnd;
    /* 0xD */ u8 fovStart;
} CamPathPointOrbit;


typedef struct CamPathPointSpline {
    /* 0x0 */ s16 keyCount;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ void *keys;
} CamPathPointSpline;


enum CamPathPointType {
    CAM_POINT_FIXED_EYE = 1,
    CAM_POINT_TETHER = 2,
    CAM_POINT_SEGMENT = 3,
    CAM_POINT_SPLINE_LOOK = 4,
    CAM_POINT_SPLINE = 5,
    CAM_POINT_SET_LOOK_AHEAD = 6,
    CAM_POINT_BLEND_NEXT = 7,
    CAM_POINT_WAIT = 8,
    CAM_POINT_ORBIT = 10,
    CAM_POINT_END = 11,
    CAM_POINT_SFX = 12,
    CAM_POINT_COMMAND = 13,
    CAM_POINT_SCREEN_FADE = 14,
    CAM_POINT_ORBIT_SNAP = 15,
    CAM_POINT_ORBIT_KEEP_LOOK = 16,
    CAM_POINT_KEEP_EYE = 17
};


typedef struct CamPathPoint {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 type;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ union {
        CamPathPointPos pos;
        CamPathPointSegment seg;
        CamPathPointOrbit orbit;
        CamPathPointSpline spline;
        s32 args[3];
    } u;
} CamPathPoint;
 // size = 0x14

typedef struct CamPathList {
    /* 0x0 */ s16 stepCount;
    /* 0x2 */ u8 pad2[2];
    /* 0x4 */ s16 *nodes;
    /* 0x8 */ s16 *frames;
} CamPathList;
 // size = 0xC

typedef struct CamPathSeg {
    /* 0x00 */ s16 a[3];
    /* 0x06 */ s16 b[3];
    /* 0x0C */ s16 c[3];
} CamPathSeg;
 // size = 0x12

typedef struct CamPathHead {
    /* 0x0 */ s16 count;
    /* 0x2 */ u8 pad2[2];
    /* 0x4 */ CamPathSeg *segs;
} CamPathHead;
 // size = 0x8

// zone type 0: up to six other zones (index + 1, 0 = none); the low nibble of weights[i] is ORed into their weight (camApplyZoneWeightLinks)
typedef struct CamZoneWeightLinks {
    /* 0x0 */ u8 zones[6];
    /* 0x6 */ u8 weights[6];
} CamZoneWeightLinks;


// zone type 1: fixed eye position plus the yaw clamp range copied to CamState unkC8/unkCA
typedef struct CamZoneFixedEye {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ s16 yawFrom;
    /* 0x8 */ s16 yawTo;
} CamZoneFixedEye;


// zone types 2 and 8: eye on the segment from ends[0..2] to ends[3..5] closest to the target; type 9: eye at one of the two ends
typedef struct CamZoneRail {
    /* 0x0 */ s16 ends[6]; // x, y, z of the first end, then of the second
    /* 0xC */ s16 yawFrom; // type 2 only
    /* 0xE */ s16 yawTo;
} CamZoneRail;


// zone type 3: eye pulled from the target toward x/y/z, at most maxDist away
typedef struct CamZoneTether {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ s16 maxDist;
    /* 0x8 */ s16 yawFrom;
    /* 0xA */ s16 yawTo;
} CamZoneTether;


// zone type 6: follow distance/height and CamState unkAC bits applied while inside
typedef struct CamZoneFollowOverride {
    /* 0x0 */ u8 followDist; // 0 = keep the current distance
    /* 0x1 */ u8 followHeight;
    /* 0x2 */ u8 stateFlags;
} CamZoneFollowOverride;


enum CamZoneType {
    CAM_ZONE_WEIGHT_LINKS = 0,
    CAM_ZONE_FIXED_EYE = 1,
    CAM_ZONE_RAIL = 2,
    CAM_ZONE_TETHER = 3,
    CAM_ZONE_RETURN_FOLLOW = 4,
    CAM_ZONE_LINK = 5,
    CAM_ZONE_FOLLOW_OVERRIDE = 6,
    CAM_ZONE_CIRCLE = 7,
    CAM_ZONE_FOLLOW_RAIL = 8,
    CAM_ZONE_RAIL_END = 9,
    CAM_ZONE_NONE = 255
};


enum CamZoneDistMode {
    CAM_ZONE_DIST_SPHERE = 0,
    CAM_ZONE_DIST_HORIZONTAL = 1,
    CAM_ZONE_DIST_HORIZONTAL_BAND = 2
};


typedef struct CamZoneEntryFull {
    /* 0x00 */ union {
        CamZoneWeightLinks weightLinks; // type 0
        CamZoneFixedEye fixedEye;       // type 1
        CamZoneRail rail;               // types 2, 8, 9
        CamZoneTether tether;           // type 3
        s16 linkZone;                   // type 5: the zone whose behaviour this one uses
        CamZoneFollowOverride follow;   // type 6
        s16 circleRadius;               // type 7: eye on a circle of this radius around the center
    } u;
    /* 0x10 */ s16 centerX;
    /* 0x12 */ s16 centerY;
    /* 0x14 */ s16 centerZ;
    /* 0x16 */ u8 type;
    /* 0x17 */ u8 flags;
    /* 0x18 */ u8 weight;
    /* 0x19 */ u8 radius;
    /* 0x1A */ u8 height;
    /* 0x1B */ u8 distMode;
} CamZoneEntryFull;
 // size = 0x1C

typedef struct CamPathData {
    /* 0x00 */ CamPathHead segLists[24];
    /* 0xC0 */ s16 zoneCount;
    /* 0xC2 */ u8 padC2[2];
    /* 0xC4 */ CamZoneEntryFull *zones;
    /* 0xC8 */ s8 *zoneChunks;
    /* 0xCC */ s16 pathCount;
    /* 0xCE */ u8 padCE[2];
    /* 0xD0 */ CamPathList *pathLists;
    /* 0xD4 */ s16 nodeCount;
    /* 0xD6 */ u8 padD6[2];
    /* 0xD8 */ CamPathPoint *nodes;
} CamPathData;


extern u8 is_cutscene_active;

extern u8 is_autowalking;

extern u8 D_global_asm_80750AB8;

extern s32 current_map;

extern u8 D_global_asm_8076A0B1;

extern u8 D_global_asm_8076A0B3;


extern Actor *gCurrentActorPointer;

extern Actor *gPlayerPointer;

extern s32 D_global_asm_807FBB68;

extern PlayerStruct *character_change_array;

extern u8 cc_number_of_players;


typedef struct CamCueStep {
    /* 0x0 */ u32 time;
    /* 0x4 */ u8 map;
    /* 0x5 */ u8 cutscene;
    /* 0x6 */ u8 pad6[2];
} CamCueStep;
 // size = 0x8

typedef struct CamZoneGroup {
    /* 0x0 */ s16 cell;
    /* 0x2 */ s16 first; // index of the first D_global_asm_80747704 entry in this cell
} CamZoneGroup;


typedef struct CamZoneSortEntry {
    /* 0x0 */ s16 zone;
    /* 0x2 */ s16 cell;
} CamZoneSortEntry;
extern CamPathData D_global_asm_807F5B10;
extern CamPathData gCamGlobalPaths;
extern f32 D_global_asm_807F5CCC;
extern s16 D_global_asm_807F5CD0;
extern s16 D_global_asm_807F5CD2;
extern s16 D_global_asm_807F5CD4;
extern s16 D_global_asm_807F5CD6;
extern s16 D_global_asm_807F5CD8;
extern s16 D_global_asm_807F5CDA;
extern u64 D_global_asm_807F5CE0;
extern Actor *D_global_asm_807F5CE8;
extern s16 D_global_asm_807F5CEC;
extern s16 D_global_asm_807F5CEE;
extern u16 D_global_asm_807F5CF0;
extern u16 D_global_asm_807F5CF2;
extern u16 D_global_asm_807F5CF4;
extern u8 D_global_asm_807F5CF6;
extern u16 gCamPathLoopStep;
extern u8 D_global_asm_807F5CFA;
extern f32 D_global_asm_807F5CFC;
extern f32 D_global_asm_807F5D00;
extern s16 D_global_asm_807F5D04;
extern s16 D_global_asm_807F5D06;
extern s16 D_global_asm_807F5D08;
extern s16 D_global_asm_807F5D0A;
extern Actor *D_global_asm_807F5D0C;
extern Actor *D_global_asm_807F5D10;
extern u8 D_global_asm_807F5D14;
extern f32 D_global_asm_807476A0;
extern f32 D_global_asm_807476A4;
extern f32 D_global_asm_807476A8;
extern f32 D_global_asm_807476AC;
extern f32 D_global_asm_807476B0;
extern u8 D_global_asm_807476B4;
extern s16 D_global_asm_807476B8;
extern s16 D_global_asm_807476BC;
extern CamZoneGroup *D_global_asm_807476C0;
extern u64 D_global_asm_807476C8;
extern u64 D_global_asm_807476D0;
extern u8 gCamPathLoopCount;
extern s16 gCamRollStart;
extern s16 gCamRollEnd;
extern s16 D_global_asm_807476E4;
extern s16 gCamRollFrames;
extern u8 gCamPathLengthRequested;
extern s16 gCamPathFrameCount;
extern s16 D_global_asm_807476F4;
extern s16 gCamPathStartIndex;
extern CamPathData *D_global_asm_807476FC;
extern CamPathData *D_global_asm_80747700;
extern s16 *D_global_asm_80747704;
extern CamCueStep D_global_asm_80747708[9];
f32 sqrtf(f32);
u8 camCueTimerIsRunning(void);
void camCueTimerTick(void);
void camResetPlayerViewports(s16 playerIndex);
void camSnapToTargetHeight(Actor *cam);
void camSetHoldMode(Actor *cam);
void camApplySway(CamState *state, f32 *posX, f32 *posY, f32 *posZ, f32 ampXZ, f32 ampY, f32 freqXZ, f32 freqY);
void camSampleFloorHeight(Actor *camActor, CamState *state, f32 sampleX, f32 sampleZ);
void camSetSettleMode(CamState *st, u8 mode);
void camSortFloorHits(void);
#define CAM_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define CAM_MAX(a, b) (((a) < (b)) ? (b) : (a))
u8 camFloorSnap(Actor *camActor, CamState *camState, f32 posX, f32 *outHeight, f32 posZ, u8 snapMode);
void camUpdatePlayerYaw(CamState *st);
s32 camSetFlags(Actor *cam, s32 flags);
void camClearFlags(Actor *cam, s32 flags);
void camSetFixedView(Actor *cam, f32 eyeX, f32 eyeY, f32 eyeZ, f32 focusX, f32 focusY, f32 focusZ, u8 force);
void camApplyFixedView(Actor *cam);
void camSetTargetFocusActor(Actor *cam, Actor *target);
void camSetTarget(Actor *camActor, Actor *targetActor, u8 mode, s16 eyeYaw, s16 eyeDist, s16 focusYaw, s16 focusDist, s16 eyeHeight, s16 focusHeight, s16 duration, f32 stepRatio);
void camSetTargetCutsceneUnscaled(Actor *camActor, Actor *targetActor, u8 mode, s16 eyeYaw, s16 eyeDist, s16 focusYaw, s16 focusDist, s16 eyeHeight, s16 focusHeight, s16 duration, f32 stepRatio);
void camSetTargetCutscene(Actor *camActor, Actor *targetActor, u8 mode, s16 eyeYaw, s16 eyeDist, s16 focusYaw, s16 focusDist, s16 eyeHeight, s16 focusHeight, s16 duration, f32 stepRatio);
void camSetTargetScaled(Actor *camActor, Actor *targetActor, u8 mode, s16 eyeYaw, s16 eyeDist, s16 focusYaw, s16 focusDist, s16 eyeHeight, s16 focusHeight, s16 duration, f32 stepRatio);
s16 camPathGetLength(s16 startPath);
void camPausePath(void);
void camResumePath(void);
u8 camIsPathPaused(void);
u8 camIsCutsceneActive(void);
u8 camIsPathFlag4Active(void);
u8 camIsPlayingPath(u8 pathIndex);
void camRestartPath(void);
u8 camIsFollowingActive(void);
void camRequestPathLength(void);


extern Actor *gLastSpawnedActor;

extern u8 D_global_asm_80770DC9;

extern PlayerState *extra_player_info_pointer;
void func_80029140(s16 *);
u16 playCutscene(Actor *actor, s16 pathIndex, u8 flags);
void camGetPathStartPose(s16 *outX, s16 *outY, s16 *outZ, s16 *outYaw);
void camSetPathLookAhead(s16 distance);
void camSetPathLookActor(Actor *actor, s16 node);
void camClearActorRefs(void *actor);
void camNoop201B0(void);
void camUpdateFollowHeight(CamState *cam);
void camUpdateFollowTargetDistance(Actor *camActor);
void camEndPath(Actor *camActor);
void camCalculateTargetDistanceAndAngles(CamState *cam);
void camLoadPathPoint(void);
void camSetPath(u8 pathIndex);


extern u8 loading_zone_transition_type;

extern f32 loading_zone_transition_speed;
void camLoopPathStep(u8 loopStep, u8 loopCount);
void screenFadeOutCompleteCallback(s32 unused0, s32 unused1, s32 unused2);
void screenFadeInStartCallback(s32 unused0, s32 unused1, s32 unused2);
void camResumePathCallback(s32 unused0, s32 unused1, s32 unused2);
void camSetRollBlend(s16 startDeg, s16 endDeg, u16 frames);
void camSnapBehindTarget(Actor *camActor);


extern u32 D_global_asm_80744478;
#define CAM_PATH_NODE (D_global_asm_807476FC->nodes[D_global_asm_807F5CF2])
#define CAM_PATH_STEP_LIST (D_global_asm_807476FC->pathLists[D_global_asm_807476F4])
void camUpdate(Actor *camActor, f32 *eyeX, f32 *eyeY, f32 *eyeZ, f32 *focusX, f32 *focusY, f32 *focusZ, f32 *upX,
               f32 *upY, f32 *upZ);
void camResetAllPlayers(void);
void camResetPlayer(Actor *player, u8 playerIndex);
void camApplyShake(CamState *st, f32 *x, f32 *y, f32 *z, s32 range, u8 decay);
void camStartShakeFromPoint(Actor *cam, u8 frames, u16 strength, f32 srcX, f32 srcY, f32 srcZ, f32 innerRadius, f32 outerRadius);
void camStartShake(Actor *camActor, u8 frames, u16 strength);
void camStartBlendRamp(CamState *st, s16 frames);
void camStartBlendRampToEye(Actor *camActor, f32 targetX, f32 targetY, f32 targetZ);
void camClosestPointOnSegment(f32 px, f32 py, f32 pz, f32 ax, f32 ay, f32 az, f32 bx, f32 by, f32 bz, f32 *outX, f32 *outY, f32 *outZ);
void camApplyZoneWeightLinks(CamZoneWeightLinks *links);
void camSetZoneWeight(u8 zoneIndex, u8 weight);


extern f32 D_global_asm_807FD888;
#define CAM_ZONE_SORT ((CamZoneSortEntry *)D_global_asm_80747704)
s32 camEvaluateZones(Actor *camActor, f32 *eyeX, f32 *eyeY, f32 *eyeZ, f32 *focusX, f32 *focusY, f32 *focusZ);
void camFindClearYaw(Actor *camActor, f32 unused, s16 yaw, u8 failCount);


extern u8 D_global_asm_807FB606;
u8 camResolveWallCollision(Actor *camActor, f32 prevX, f32 prevZ, f32 *eyeX, f32 eyeY, f32 *eyeZ, f32 maxPush);
s32 camHandleOcclusion(Actor *camActor, u8 allowNudge, u8 requireSide);


extern s8 D_global_asm_80744530;
u8 camShouldAutoRotate(Actor *camActor, CamState *st, Actor *target);


extern u8 D_global_asm_80750AB4;

extern f32 D_global_asm_807FD888;
u8 camComputeFollowPos(Actor *camActor, Actor *target, f32 *outX, f32 *outY, f32 *outZ, f32 lookAhead);
void camComputeFocusPos(CamState *st, f32 *outX, f32 *outY, f32 *outZ);
void camComputeFocusPosOffset(CamState *st, f32 *outX, f32 *outY, f32 *outZ, f32 offset);
u8 camSetZoomLevel(Actor *cam, s16 level);
void camSetZoomForDistance(Actor *cam, s16 distance);


extern Actor *gCurrentPlayer;
void camReturnToFollow(Actor *camActor, Actor *targetActor);
void camSetFollowMode(Actor *camActor);
void camComputeTargetEyePos(Actor *camActor, f32 *outX, f32 *outY, f32 *outZ);
void camComputeTargetFocusPos(CamState *st, f32 *outX, f32 *outY, f32 *outZ);
void camComputeFirstPersonEyeFocus(Actor *camActor, f32 *eyeX, f32 *eyeY, f32 *eyeZ, f32 *focusX, f32 *focusY, f32 *focusZ);
f32 camAngleLerpRad(f32 a, f32 b, f32 t);
void camComputeEyeFocus(Actor *camActor, f32 *eyeX, f32 *eyeY, f32 *eyeZ, f32 *focusX, f32 *focusY, f32 *focusZ, Actor *target);
void camTurnYawToward(CamState *st, s16 speed, s16 targetYaw);
#define CAM_SQ(x) ((x) * (x))

void camUpdateFollowBlend(Actor *camActor) {
    CamState *st = camActor->customState;
    Actor *target = st->followActor;
    PlayerState *targetState = target->customState;
    CamTargetBlock *tgt = &st->target;
    f32 scale;
    f32 speedRatio;
    f32 base;
    s32 distSq;
    f64 distScale;
    f64 clampedScale;

    switch (st->mode) {
        case CAM_MODE_TARGET_LOCKED:
        case CAM_MODE_HOLD:
            D_global_asm_807476A0 = 1.0f;
            D_global_asm_807476A4 = 1.0f;
            break;
        case CAM_MODE_TARGET:
        case CAM_MODE_TARGET_EYE:
            D_global_asm_807476A0 = tgt->stepRatio;
            D_global_asm_807476A4 = tgt->stepRatio;
            break;
        case CAM_MODE_FIRST_PERSON:
        case CAM_MODE_FAIRY_CAMERA:
            if (target->attachMode == 1) {
                distSq = CAM_SQ(target->z - st->eyeGoalZ) + CAM_SQ(target->x - st->eyeGoalX);
                distScale = distSq * 0.001;
                clampedScale = (distScale > 1.0) ? 1.0 : distScale;
                D_global_asm_807476A0 = clampedScale * -0.8 + 1.0;
            } else {
                D_global_asm_807476A0 = 0.2f;
            }
            D_global_asm_807476A4 = 0.3f;
            break;
        case CAM_MODE_ZONE:
            D_global_asm_807476A0 = 0.3f;
            if (target->state == PLAYER_STATE_GUN_CROUCH) {
                D_global_asm_807476A4 = 0.05f;
            } else if (!(st->flags & 0x80)) {
                D_global_asm_807476A4 = 0.3f;
            }
            break;
        case CAM_MODE_FOLLOW:
            if (st->pendingTurn != 0 || st->repositionFrames != 0 || current_map == MAP_GLOOMY_GALLEON_RACE || st->fastBlendFrames != 0) {
                D_global_asm_807476A0 = 0.3f;
                D_global_asm_807476A4 = 0.3f;
            } else if (st->settleFrames != 0) {
                D_global_asm_807476A0 = 0.2f;
                D_global_asm_807476A4 = 0.2f;
            } else if ((st->flags & 4) || target->actorType == ACTOR_PLAYER_RAMBI) {
                D_global_asm_807476A0 = 0.1f;
                D_global_asm_807476A4 = 0.2f;
            } else if (target->state == 0x22) {
                D_global_asm_807476A0 = 0.4f;
                D_global_asm_807476A4 = 0.2f;
            } else if (target->state == PLAYER_STATE_SKID_TURN || target->state == PLAYER_STATE_MAP_PATH_HANG) {
                D_global_asm_807476A0 = 0.1f;
                D_global_asm_807476A4 = 0.08f;
            } else {
                base = 0.03f;
                if (camActor->speedXZ != 0.0f) {
                    speedRatio = st->targetMoveSpeed / camActor->speedXZ;
                } else {
                    speedRatio = 0.0f;
                }
                speedRatio = (speedRatio / 20.0 > 1.0) ? 1.0 : speedRatio / 20.0;
                if (st->unkF8 != 0) {
                    speedRatio += (1.0 - speedRatio) * (--st->unkF8 / 30.0);
                }
                if ((targetState->stateFlags & 0x800000) || target->state == PLAYER_STATE_FALL || target->state == PLAYER_STATE_GROUND_POUND ||
                    target->state == PLAYER_STATE_LONG_FALL || target->state == PLAYER_STATE_HOVER || target->state == PLAYER_STATE_FLAP_GLIDE || target->state == PLAYER_STATE_TWIRL ||
                    target->state == PLAYER_STATE_CROUCH_HIGH_JUMP) {
                    if (!(target->contactFlags & 1)) {
                        base = 0.3f;
                    }
                }
                D_global_asm_807476A0 = base + (0.6 - base) * speedRatio;
                D_global_asm_807476A4 = base + (0.4 - base) * speedRatio;
            }
            break;
        case CAM_MODE_FIXED_EYE:
            D_global_asm_807476A0 = 0.05f;
            D_global_asm_807476A4 = 0.05f;
            break;
        case CAM_MODE_SWIM:
            D_global_asm_807476A0 = 0.2f;
            D_global_asm_807476A4 = 0.2f;
            break;
        case CAM_MODE_THRUST_FLIGHT:
            D_global_asm_807476A0 = 0.3f;
            D_global_asm_807476A4 = 0.3f;
            break;
        case CAM_MODE_PATH_ATTACHED:
            D_global_asm_807476A0 = 0.6f;
            D_global_asm_807476A4 = 0.6f;
            break;
        case CAM_MODE_GUN_CROUCH:
            D_global_asm_807476A0 = 0.2f;
            D_global_asm_807476A4 = 0.2f;
            break;
    }
    if (st->blendRampFramesLeft != 0) {
        switch (st->mode) {
            case CAM_MODE_FIRST_PERSON:
            case CAM_MODE_TARGET_LOCKED:
            case CAM_MODE_FIXED_EYE:
            case CAM_MODE_TARGET_EYE:
            case CAM_MODE_HOLD:
            case CAM_MODE_FAIRY_CAMERA:
                scale = 1.0f;
                break;
            case CAM_MODE_FOLLOW:
            case CAM_MODE_TARGET:
            case CAM_MODE_SWIM:
            case CAM_MODE_THRUST_FLIGHT:
            case CAM_MODE_PATH_ATTACHED:
            case CAM_MODE_GUN_CROUCH:
                scale = mathSinF((s16)((1.0 - (f32)st->blendRampFramesLeft / (f32)st->blendRampFrames) * 1024.0)) * 0.8 + 0.2;
                break;
            case CAM_MODE_ZONE:
                scale = mathSinF((s16)((1.0 - (f32)st->blendRampFramesLeft / (f32)st->blendRampFrames) * 1024.0)) * 0.9 + 0.1;
                break;
        }
        st->blendRampFramesLeft--;
        D_global_asm_807476A0 *= scale;
        D_global_asm_807476A4 *= scale;
    }
}
f32 camApproachFloat(f32 value, f32 target, f32 step);
#define CAM_ABSDIFF(a, b) (((a) < (b)) ? (b) - (a) : (a) - (b))
void camUpdateFollow(Actor *camActor, f32 *eyeX, f32 *eyeY, f32 *eyeZ, f32 *focusX, f32 *focusY, f32 *focusZ);
void camUpdateEyePos(Actor *camActor, f32 blendY, f32 *eyeX, f32 *eyeY, f32 *eyeZ);
void camUpdateFocusPos(Actor *camActor, f32 blendY, f32 *focusX, f32 *focusY, f32 *focusZ);
s32 camIsCellNeighbour(s16 cell, s16 center);
s16 camGetZoneCell(s32 zone);
void camGetZoneBounds(s16 *outMinX, s16 *outMaxX, s16 *outMinZ);
void camInitZones(void);
void camSetSecondTarget(Actor *cam, s16 targetX, s16 targetZ);
void camClearSecondTarget(Actor *cam);
void camLoadPathTable(void *src, CamPathData *paths, u8 allocate);
void camInit(void *mapPathSrc);
void camCopyVec3s(s16 *dst, s16 *src);
void *camCopyPathPayload(u8 *src, void *dst, u16 size);
void camLoadPathData(void *src, CamPathData *paths, u8 allocate);
s32 camDistance3D(s32 x1, s32 y1, s32 z1, s32 x2, s32 y2, s32 z2);
s16 camClampEyeAngle(CamState *camState, f32 *eyeX, f32 *eyeZ, f32 focusX, f32 focusZ, f32 dist);


extern u8 D_global_asm_807444FC;
s32 camProjectToScreen(f32 x, f32 y, f32 z, f32 *screenX, f32 *screenY, Mtx *modelMtx, f32 scaleFactor, u8 playerIndex);
void camTransformPoint(Mtx *mtx, f32 x, f32 y, f32 z, f32 w, f32 *outX, f32 *outY, f32 *outZ, f32 *outW);
void camPolarFromPoints(f32 *outYaw, f32 *outPitch, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2);
void camSetSharedViewEye(f32 t);
f32 camSetSharedViewFocus(void);
s32 camExitFirstPerson(Actor *cam);
void camSaveYaw(Actor *cam);
void camRestoreYaw(Actor *cam);
void camStartPathNearWall(Actor *camActor, u8 openPath, u8 wallPath, u8 flags);

#endif
