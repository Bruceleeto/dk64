// func_minecart_800253C0: C from the decomp_dk64 repo (its src/minecart/0_player_cart.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_minecart_800253C0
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
void func_minecart_80024B00(void);
void minecartApplyJunction(MinecartCart *cart, MinecartElem **junctionTable, u8 minTrack, u8 maxTrack);
void minecartPlayerCartJunctionBehaviour(void);
void func_minecart_8002538C(MinecartCart *cart);


void func_minecart_800253C0(MinecartCart *cart, s16 yawDeltaOverride, u8 maxTiltLimit) {
    u8 i;
    u8 busySlots;
    s8 prevTiltSign;
    MinecartTrackPoint *targetPt;
    MinecartTrackPoint *prevPrevPt;
    f32 rearTargetPt[3];
    f32 frontTargetPt[3];
    f32 rearNodePos[3];
    f32 frontNodePos[3];
    s32 limit;
    f32 rollDelta;
    s16 waypointAngle;
    s16 pointCount;
    f32 horizDist;
    f32 predX, predY, predZ;
    f32 stepDist;
    f32 tiltLimit;
    f64 slopeFactor;
    f32 mtxTilt[4][4];
    u8 j;
    u8 busySlots2;
    s16 oldYaw;
    s8 lateralShift;
    u8 trackIndex;
    s16 yawDelta;
    f32 junctionX, junctionY, junctionZ;
    MinecartTrackPoint *junctionPt;
    f32 absTilt;

    prevPrevPt = cart->prevPoint;
    oldYaw = gCurrentActorPointer->yaw;
    lateralShift = 0;
    trackIndex = (*cart->routeCursor + cart->laneOffset) & ~0xC0;
    actorUpdatePrevContactFlags(gCurrentActorPointer);
    if (cart->routeCursor != NULL && prevPrevPt == NULL) {
        gCurrentActorPointer->collisionMode = 0x24;
        targetPt = &D_global_asm_807F5FD4[trackIndex][cart->pointIndex++];
        gCurrentActorPointer->x = targetPt->x;
        gCurrentActorPointer->y = targetPt->y;
        gCurrentActorPointer->z = targetPt->z;
        gCurrentActorPointer->floorY = targetPt->y;
        targetPt++;
        gCurrentActorPointer->yaw = mathAngleBetweenPoints2D(targetPt->x, targetPt->z, gCurrentActorPointer->x, gCurrentActorPointer->z);
        gCurrentActorPointer->roll = mathAtan2(gCurrentActorPointer->y - targetPt->y,
                                        sqrtf((gCurrentActorPointer->x - targetPt->x) * (gCurrentActorPointer->x - targetPt->x) +
                                              (gCurrentActorPointer->z - targetPt->z) * (gCurrentActorPointer->z - targetPt->z))) *
                              2048.0 / 3.1415927410125732;
        cart->prevPoint = targetPt - 2;
        sfxPlayActorSound(gCurrentActorPointer, 0x113, 0, 1, 0, 0xFF, 1.0f, 0);
        cart->junctionPoint = 1;
    }
    targetPt = &D_global_asm_807F5FD4[trackIndex][cart->pointIndex];
    if (cart->pointIndex >= 2) {
        prevPrevPt = targetPt - 2;
    }
    if (gCurrentActorPointer->speedXZ < 0.0f && gCurrentActorPointer->x == targetPt[-1].x && gCurrentActorPointer->z == targetPt[-1].z && cart->pointIndex >= 2) {
        cart->pointIndex--;
        targetPt--;
    }
    getBonePosition(gCurrentActorPointer, 3, &frontNodePos[0], &frontNodePos[1], &frontNodePos[2]);
    getBonePosition(gCurrentActorPointer, 4, &rearNodePos[0], &rearNodePos[1], &rearNodePos[2]);
    stepDist = gCurrentActorPointer->sub4->scaleY * gCurrentActorPointer->speedXZ * 0.16666666675;
    if (current_map == MAP_MINECART_MAYHEM_1 || current_map == MAP_MINECART_MAYHEM_2 || current_map == MAP_MINECART_MAYHEM_3) {
        stepDist *= 1.8;
    } else {
        if (2.0 * mathSinF(gCurrentActorPointer->roll) + 1.0 < 0.6) {
            slopeFactor = 0.6;
        } else {
            slopeFactor = 2.0 * mathSinF(gCurrentActorPointer->roll) + 1.0;
        }
        stepDist *= 2.5 * slopeFactor;
    }
    waypointAngle = mathAngleBetweenPoints2D(targetPt->x, targetPt->z, targetPt[-1].x, targetPt[-1].z);
    if (cart->jumpHeight == 0) {
        D_global_asm_80770B68[D_global_asm_80770628[gCurrentActorPointer->soundSlots[0]]] = stepDist / 15.0 + 0.7;
    } else {
        D_global_asm_80770B68[D_global_asm_80770628[gCurrentActorPointer->soundSlots[0]]] = 0.0f;
    }
    if (gCurrentActorPointer->movePitch != 0) {
        gCurrentActorPointer->movePitch--;
        mathPickCloserTargetPoint3D(frontNodePos[0], frontNodePos[1], frontNodePos[2], targetPt, targetPt + 1, targetPt + 1, targetPt + 2, &frontTargetPt[0], &frontTargetPt[1], &frontTargetPt[2]);
        mathPickCloserTargetPoint3D(rearNodePos[0], rearNodePos[1], rearNodePos[2], targetPt - 1, targetPt, targetPt, targetPt + 1, &rearTargetPt[0], &rearTargetPt[1], &rearTargetPt[2]);
    } else {
        mathPickCloserTargetPoint3D(frontNodePos[0], frontNodePos[1], frontNodePos[2], targetPt - 1, targetPt, targetPt, targetPt + 1, &frontTargetPt[0], &frontTargetPt[1], &frontTargetPt[2]);
        mathPickCloserTargetPoint3D(rearNodePos[0], rearNodePos[1], rearNodePos[2], prevPrevPt, prevPrevPt + 1, targetPt - 1, targetPt, &rearTargetPt[0], &rearTargetPt[1], &rearTargetPt[2]);
    }
    gCurrentActorPointer->yaw = mathAngleEaseToward(gCurrentActorPointer->yaw, (f32)mathAngleBetweenPoints2D(frontTargetPt[0], frontTargetPt[2], rearTargetPt[0], rearTargetPt[2]), 1.7f);
    horizDist = sqrtf((frontTargetPt[0] - rearTargetPt[0]) * (frontTargetPt[0] - rearTargetPt[0]) + (frontTargetPt[2] - rearTargetPt[2]) * (frontTargetPt[2] - rearTargetPt[2]));
    rollDelta = gCurrentActorPointer->roll;
    gCurrentActorPointer->roll = mathAtan2(rearTargetPt[1] - frontTargetPt[1], horizDist) * 2048.0 / 3.1415927410125732;
    rollDelta -= gCurrentActorPointer->roll;
    if (rollDelta > 2048.0f) {
        rollDelta -= 4096.0f;
    }
    if (rollDelta <= -2048.0f) {
        rollDelta += 4096.0f;
    }
    if (rollDelta > 25.0f) {
        busySlots = 0;
        for (i = 0; i < 0x14; i++) {
            if (D_global_asm_807457E4[i] != 0) {
                busySlots++;
            }
        }
        if (busySlots < 5) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x20, 0xFF, 0x7F, 0x14);
        }
    }
    predX = mathSinF(waypointAngle) * stepDist + gCurrentActorPointer->x;
    predZ = mathCosF(waypointAngle) * stepDist + gCurrentActorPointer->z;
    predY = gCurrentActorPointer->floorY;
    if (mathPickCloserTargetPoint3D(predX, predY, predZ, targetPt - 1, targetPt, targetPt, targetPt + 1, &gCurrentActorPointer->x, &gCurrentActorPointer->y, &gCurrentActorPointer->z) != 0) {
        cart->pointIndex++;
    }
    gCurrentActorPointer->y += cart->jumpHeight;
    pointCount = D_global_asm_807F5FD4[trackIndex + 1] - D_global_asm_807F5FD4[trackIndex];
    if (D_global_asm_807F5FD0 == trackIndex + 1) {
        limit = pointCount - 1;
    } else {
        limit = pointCount;
    }
    if (cart->pointIndex >= limit) {
        cart->routeCursor++;
        if (*cart->routeCursor == 0xFF) {
            gCurrentActorPointer->state++;
        }
        if (extra_player_info_pointer->cartDamage != 0 && cart->rider == gPlayerPointer) {
            cart->laneOffset = extra_player_info_pointer->cartDamage;
            extra_player_info_pointer->cartDamage = 0;
        } else if (current_map == MAP_CREEPY_CASTLE_MINECART) {
            gCurrentActorPointer->movePitch = 0x1E;
            cart->junctionBlend = 0.0f;
            if (*cart->routeCursor & 0x80) {
                cart->laneOffset >>= 1;
            } else if (!(*cart->routeCursor & 0x40)) {
                cart->laneOffset = 0;
            } else {
                cart->laneOffset <<= 1;
            }
            if (cart->laneOffset & 0x80) {
                cart->laneOffset = 0;
            }
        } else {
            cart->laneOffset = 0;
        }
        cart->pointIndex = cart->junctionPoint;
        cart->prevPoint = targetPt - 1;
        cart->junctionPoint = 1;
    }
    if (cart->junctionBlend != 0.0f) {
        i = (*cart->routeCursor + cart->junctionOffset) & 0x3F; // FAKE: sfx slot counter i reused as the junction track index (a dedicated local moves junctionPt from v1 to v0)
        junctionPt = &D_global_asm_807F5FD4[i][cart->pointIndex];
        mathPickCloserTargetPoint3D(predX, predY, predZ, junctionPt - 1, junctionPt, junctionPt, junctionPt + 1, &junctionX, &junctionY, &junctionZ);
        gCurrentActorPointer->x += (junctionX - gCurrentActorPointer->x) * cart->junctionBlend;
        gCurrentActorPointer->z += (junctionZ - gCurrentActorPointer->z) * cart->junctionBlend;
        cart->junctionBlend -= 0.06;
        if (cart->junctionBlend < 0.0f) {
            cart->junctionBlend = 0.0f;
        }
    }
    prevTiltSign = (cart->tilt > 0.0f) ? 1 : ((cart->tilt < 0.0f) ? -1 : 0);
    if (yawDeltaOverride == 0x7FFF) {
        yawDelta = gCurrentActorPointer->yaw - oldYaw;
        if (yawDelta >= 0x801) {
            yawDelta -= 0x1000;
        }
    } else {
        yawDelta = yawDeltaOverride;
    }
    tiltLimit = MIN(maxTiltLimit, (yawDelta > 0 ? yawDelta : -yawDelta) * stepDist * 0.25);
    cart->tiltTarget += (tiltLimit - cart->tiltTarget) * 0.2;
    if (yawDelta >= 0x1F && yawDelta < 0x5A) {
        if (cart->tilt < tiltLimit) {
            func_minecart_8002538C(cart);
            cart->tilt += cart->tiltRate;
            if (tiltLimit < cart->tilt) {
                cart->tilt = tiltLimit;
            }
        }
    } else if (yawDelta < -0x1E && yawDelta >= -0x59) {
        if (-tiltLimit < cart->tilt) {
            func_minecart_8002538C(cart);
            cart->tilt -= cart->tiltRate;
            if (cart->tilt < -tiltLimit) {
                cart->tilt = -tiltLimit;
            }
        }
    }
    if (cart->tilt > 1.0f) {
        lateralShift = 0x20;
        func_minecart_800241A0(cart, 1, 0xE6);
    } else if (cart->tilt < -1.0f) {
        lateralShift = -0x20;
        func_minecart_800241A0(cart, 0, 0xE6);
    } else {
        func_minecart_800241A0(cart, object_timer & 1, 0xFA);
        renderActor(gCurrentActorPointer, 0);
    }
    if (lateralShift != 0) {
        if (cart->tiltTarget < 10.0f) {
            cart->tiltRate = 0.0f;
            if (cart->tilt > 0.0f) {
                cart->tilt -= cart->tiltReturnRate;
                if (cart->tilt < 0.0f) {
                    cart->tilt = 0.0f;
                }
            } else if (cart->tilt < 0.0f) {
                cart->tilt += cart->tiltReturnRate;
                if (cart->tilt > 0.0f) {
                    cart->tilt = 0.0f;
                }
            }
            cart->tiltReturnRate = MIN(cart->tiltReturnRate + 0.5, 10.0);
        } else {
            cart->tiltReturnRate = 0.0f;
            busySlots2 = 0;
            for (j = 0; j < 0x14; j++) {
                if (D_global_asm_807457E4[j] != 0) {
                    busySlots2++;
                }
            }
            if (busySlots2 < 5) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x21, 0xFF, 0x7F, 0x14);
            }
        }
        guTranslateF(gCurrentActorPointer->modelMtx, lateralShift, 0.0f, 0.0f);
        matrixMakeRotationZ(mtxTilt, cart->tilt);
        guMtxCatF(gCurrentActorPointer->modelMtx, mtxTilt, gCurrentActorPointer->modelMtx);
        guTranslateF(mtxTilt, -lateralShift, 0.0f, 0.0f);
        guMtxCatF(gCurrentActorPointer->modelMtx, mtxTilt, gCurrentActorPointer->modelMtx);
        renderActor(gCurrentActorPointer, 1);
        absTilt = (cart->tilt > 0.0f) ? cart->tilt : -cart->tilt;
        if (cart->peakTilt < absTilt) {
            if (cart->tilt > 0.0f) {
                cart->peakTilt = cart->tilt;
            } else {
                cart->peakTilt = -cart->tilt;
            }
        }
    }
    if (((cart->tilt > 0.0f) ? 1 : ((cart->tilt < 0.0f) ? -1 : 0)) != prevTiltSign) {
        if (cart->peakTilt != 0 && cart->jumpHeight == 0) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x8B, (cart->peakTilt / maxTiltLimit) * 0x7F + 0x80, 0x7F, 0x1E);
            cart->peakTilt = 0;
        }
    }
    actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0);
}

#endif
