// func_minecart_80024B00: C from the decomp_dk64 repo (its src/minecart/0_player_cart.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_minecart_80024B00
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/126260_command_queue.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17800_matrix_rotation.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/9DD70.h"
#include "proto/global/A7710_countdown_timer.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/minecart/0_player_cart.h"

enum MinecartRideState {
    MINECART_RIDE_WAIT_RIDER = 0,
    MINECART_RIDE_BOARD = 1,
    MINECART_RIDE_SEAT_RIDER = 2,
    MINECART_RIDE_ROLLING = 3,
    MINECART_RIDE_ROUTE_END = 4,
    MINECART_RIDE_RETURN_LEG = 5,
    MINECART_RIDE_START_TIMER = 10
};


// A track point is a TargetVec3f (mathPickCloserTargetPoint3D's point type).
typedef TargetVec3f MinecartTrackPoint;


// Track cursor of a minecart, the cart actor customState (minecart/25F0.c views part of it).
typedef struct MinecartCart {
    /* 0x00 */ s16 jumpHeight;
    /* 0x02 */ s16 yawDeltaOverride;
    /* 0x04 */ Actor *rider;
    /* 0x08 */ u8 riderPlayer; // player index of the rider (setAction)
    /* 0x09 */ char pad9[3];
    /* 0x0C */ MinecartTrackPoint *prevPoint;
    /* 0x10 */ s16 pointIndex;
    /* 0x12 */ char pad12[2];
    /* 0x14 */ f32 tilt;
    /* 0x18 */ f32 tiltTarget;
    /* 0x1C */ f32 tiltReturnRate;
    /* 0x20 */ f32 tiltRate;
    /* 0x24 */ f32 tiltAccel;
    /* 0x28 */ f32 tiltRateMax;
    /* 0x2C */ f32 junctionBlend;
    /* 0x30 */ u8 *route; // track indices ending in 0xFF; bits 0x80 and 0x40 shift the lane
    /* 0x34 */ u8 *routeCursor;
    /* 0x38 */ char pad38[1];
    /* 0x39 */ u8 peakTilt;
    /* 0x3A */ u8 passBySfxTimer;
    /* 0x3B */ u8 pad3B;
    /* 0x3C */ s16 prevTargetDist;
    /* 0x3E */ u8 targetSpeed;
    /* 0x3F */ u8 laneOffset;
    /* 0x40 */ u8 junctionOffset;
    /* 0x41 */ u8 junctionPoint;
    /* 0x42 */ u8 branchSide;
} MinecartCart;


// A junction branch: on reaching point atPoint the route becomes {track, nextTrack}, nextTrack entered at point startPoint.
typedef struct MinecartElem {
    u8 atPoint;
    u8 nextTrack;
    u8 startPoint;
    u8 track;
} MinecartElem;


extern Actor *gCurrentActorPointer;

extern Actor *gPlayerPointer;

extern PlayerStruct *character_change_array;

extern PlayerState *extra_player_info_pointer;

extern s32 current_map;

extern u16 gMinigameCoinCount;

extern s16 D_global_asm_807502D0;

extern f32 D_global_asm_807502F8;

extern s16 gLadderJumpSpeed;

extern s32 D_global_asm_807F5FD0;

extern EffectGridAsset D_global_asm_8072006C;

extern struct GfSndState *D_global_asm_807457E4[];

extern s16 D_global_asm_80770628[];

extern f32 D_global_asm_80770B68[];
extern MinecartElem D_80028B90[4];
extern MinecartElem D_80028BA0[4];
extern MinecartElem D_80028BB0[4];
extern MinecartElem D_80028BC0[4];
extern MinecartElem *gMinecartJunctionTable[4];
extern MinecartElem D_80028BE0[4];
extern MinecartElem D_80028BF0[4];
extern MinecartElem D_80028C00[4];
extern MinecartElem D_80028C10[4];
extern MinecartElem *sMinecartJunctionTable[4];
extern EffectNode *gMinecartWheelEffect;
extern u8 sMinecartRouteMap06[8];
extern u8 sMinecartDefaultRoute[4];
extern u8 sMinecartRouteMap37[8];
extern u8 D_minecart_80028C48[8];
extern u8 D_minecart_80028C50[8];
void minecartTriggerLoss(u8 useCutsceneCam, u8 textIndex);
void minecartTriggerWin(u8 useCutsceneCam, u8 textIndex);
void func_minecart_800241A0(MinecartCart *cart, u8 side, u8 probabilityThreshold);
void minecartStepSpeedToTarget(MinecartCart *cart);
void func_minecart_8002430C(u8 startPoint, u8 *route, s16 yawDeltaOverride, u8 maxTiltLimit);
void func_minecart_80024768(void);
void minecartUpdateHeadlightAndSpeed(void);
void minecartUpdatePhysics(void);


void func_minecart_80024B00(void) {
    s32 padA;
    f32 scaleFactor;
    s16 prevJumpHeight;
    s16 i;
    s16 j;
    s16 pointCount;
    MinecartTrackPoint tmp;
    MinecartCart *cart;

    scaleFactor = gCurrentActorPointer->sub4->scaleY * 0.16666666675;
    cart = gCurrentActorPointer->customState;
    prevJumpHeight = cart->jumpHeight;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        actorSetUniformScale(gPlayerPointer, 0.12f);
        gCurrentActorPointer->accelY = D_global_asm_807502F8;
        gCurrentActorPointer->terminalSpeedY = D_global_asm_807502D0;
        cart->tiltAccel = 0.1f;
        cart->tiltRateMax = 5.0f;
    }
    cart->jumpHeight += gCurrentActorPointer->speedY * scaleFactor;
    actorApplyGravity();
    if (cart->jumpHeight < 0) {
        cart->jumpHeight = 0;
        if (prevJumpHeight != 0) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x8B, 0xFF, 0x7F, 0x1E);
        }
    }
    if (gPlayerPointer->contactFlags & 0x100) {
        gPlayerPointer->contactFlags &= ~0x100;
        gCurrentActorPointer->yawSpeed = 2;
    }
    func_minecart_8002430C(1, D_minecart_80028C48, 0x7FFF, 0x23);
    func_minecart_80024768();
    if (*cart->routeCursor >= 7 && camIsCutsceneActive() != 0 && gCurrentActorPointer->state != MINECART_RIDE_RETURN_LEG) {
        gCurrentActorPointer->speedXZ = 300.0f;
    }
    if (gCurrentActorPointer->state == MINECART_RIDE_ROUTE_END) {
        for (i = 0; i < D_global_asm_807F5FD0; i++) {
            pointCount = D_global_asm_807F5FD4[i + 1] - D_global_asm_807F5FD4[i];
            for (j = 0; j < pointCount / 2; j++) {
                tmp = D_global_asm_807F5FD4[i][j];
                D_global_asm_807F5FD4[i][j] = D_global_asm_807F5FD4[i][pointCount - j - 1];
                D_global_asm_807F5FD4[i][pointCount - j - 1] = tmp;
            }
        }
        cart->routeCursor = D_minecart_80028C50;
        cart->pointIndex = 2;
        gCurrentActorPointer->state = MINECART_RIDE_RETURN_LEG;
        cart->prevPoint = NULL;
    }
    if (gCurrentActorPointer->state != MINECART_RIDE_WAIT_RIDER) {
        getBonePosition(gCurrentActorPointer, 9, &cart->rider->x, &cart->rider->y, &cart->rider->z);
    }
}
void minecartApplyJunction(MinecartCart *cart, MinecartElem **junctionTable, u8 minTrack, u8 maxTrack);
void minecartPlayerCartJunctionBehaviour(void);
void func_minecart_8002538C(MinecartCart *cart);
void func_minecart_800253C0(MinecartCart *cart, s16 yawDeltaOverride, u8 maxTiltLimit);

#endif
