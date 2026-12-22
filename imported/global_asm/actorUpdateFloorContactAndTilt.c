// actorUpdateFloorContactAndTilt: C from the decomp_dk64 repo (its src/global/69E60_actor_physics.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorUpdateFloorContactAndTilt
#include "common.h"
#include "actor.h"
#include "proto/global/166A0_random.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/CEAE0_player_update.h"
extern ActorTiltTableEntry D_global_asm_80748D40[19];
extern u8 D_global_asm_80748E00;
extern u8 D_global_asm_80748E04;
void actorStepPhysics(Actor *actor, s16 targetYaw, s16 facingYaw);


extern u32 D_global_asm_80744478;
void actorApplyVelocity(Actor *actor);
void actorApplyVelocityCustom(Actor *actor, f32 speedXZ, f32 speedY);
void actorSkipFloorSnap(void);
u8 actorGetFloorSnapped(void);



extern PlayerState *extra_player_info_pointer;

extern Actor *gCurrentActorPointer;

extern s32 current_map;






void actorUpdateFloorContactAndTilt(Actor *actor, f32 floorYOffset) {
    f32 floorY;
    u8 hasFloor;
    f32 waterY;
    u8 hasWater;
    f32 heightAboveFloor;
    f32 scale;
    s32 yawDelta;
    s16 effectiveTilt;
    s16 targetTiltYaw;
    s16 targetPitchLimit;
    s16 diff;
    ActorTiltTableEntry *tiltEntry;
    f32 easeRate;

    collisionQueryActorFloor(actor, &hasFloor, &floorY, &hasWater, &waterY, 0);
    if (actor->collisionFlags & 1) {
        playerOverrideUnderwaterSlopeType(actor);
    }
    heightAboveFloor = actor->y - actor->floorY;
    actor->contactFlags &= ~1;
    actor->distToFloor = heightAboveFloor - floorYOffset;
    if ((heightAboveFloor <= floorYOffset) || ((actor->prevContactFlags & 1) && (actor->speedY < 0.0f))) {
        if ((gCurrentActorPointer->contactFlags & 0x200) || (current_map == MAP_GLOOMY_GALLEON_RACE) || (current_map == MAP_GLOOMY_GALLEON_BOSS) || (current_map == MAP_CREEPY_CASTLE_RACE)) {
            if (actor->distToFloor < 0.5) {
                if (actor->sub4 != NULL) {
                    scale = actor->sub4->scaleY;
                } else {
                    scale = 0.15f;
                }
                actor->y = actor->floorY + floorYOffset;
                actor->distToFloor = 0.0f;
                actor->contactFlags |= 1;
                actor->speedY = (actor->floorY + floorYOffset - actor->prevY) * (f32)(40.0 / (scale * 6.66666667));
            }
        } else if (actor->distToFloor < 5.0f) {
            actor->distToFloor = 0.0f;
            actor->y = actor->floorY + floorYOffset;
            actor->contactFlags |= 1;
            if (actor->speedY < -10.0f) {
                actor->speedY = -10.0f;
            }
        }
    }
    D_global_asm_80748E04 = 0;
    if (hasFloor && !(actor->contactFlags & 1) && (D_global_asm_80748E00 == 0)) {
        if (actor->speedY > 0.0f) {
            actor->speedY = 0.0f;
        }
        actor->y = floorY + actor->speedY * 0.025;
        D_global_asm_80748E04 = 1;
    }
    D_global_asm_80748E00 = 0;
    easeRate = (actor->flags & 0x40000) ? 0.2 : 1.0;
    effectiveTilt = (actor->contactFlags & 1) ? actor->floorTiltPitch : 0x400;
    targetTiltYaw = actor->floorTiltYaw;
    tiltEntry = &D_global_asm_80748D40[actor->floorSlopeType];
    switch (current_map) {
    case MAP_CRYSTAL_CAVES_RACE:
        extra_player_info_pointer->traction = 0x14;
        /* fallthrough */
    case MAP_ANGRY_AZTEC_RACE:
        if (actor->contactFlags & 0x200) {
            tiltEntry = &D_global_asm_80748D40[10];
        }
        break;
    }
    if (actor->floorSlopePitch >= 0x3F4) {
        actor->floorSlopeYaw = targetTiltYaw;
    }
    if (effectiveTilt >= 0x3F4) {
        targetTiltYaw = actor->floorSlopeYaw;
    }
    targetPitchLimit = (tiltEntry->minPitchDeg << 12) / 360;
    if (targetPitchLimit < effectiveTilt) {
        targetPitchLimit = effectiveTilt;
    }
    diff = yawDelta = mathAngleSignedDistance(actor->floorSlopeYaw, targetTiltYaw);
    if (((yawDelta > 0) ? yawDelta : -yawDelta) >= 0x6AB) {
        if (actor->floorSlopePitch >= 0x3C8) {
            actor->floorSlopePitch = 0x400;
            actor->floorSlopeYaw = targetTiltYaw;
        } else {
            diff = mathAngleSignedDistance(actor->floorSlopePitch, 0x400);
            diff *= easeRate;
            actor->floorSlopePitch += diff;
            actor->floorSlopePitch &= 0xFFF;
        }
    } else {
        diff *= easeRate;
        actor->floorSlopeYaw += diff;
        actor->floorSlopeYaw &= 0xFFF;
        diff = mathAngleSignedDistance(actor->floorSlopePitch, targetPitchLimit);
        diff *= easeRate;
        actor->floorSlopePitch += diff;
        actor->floorSlopePitch &= 0xFFF;
    }
    if (!(actor->contactFlags & 0x20)) {
        targetPitchLimit = tiltEntry->maxPitchDeg;
    } else {
        targetPitchLimit = tiltEntry->maxPitchDegAlt;
    }
    targetPitchLimit = (targetPitchLimit << 12) / 360;
    if (targetPitchLimit < effectiveTilt) {
        actor->floorSlopeFactor = 0.0f;
    } else {
        actor->floorSlopeFactor = (0x400 - effectiveTilt) / tiltEntry->slopeDivisor;
    }
}
u8 actorFloorIsReflective(Actor *actor);
void actorEnableShadowTiltAndPushOut(Actor *actor);
f32 mathAngleBetweenPointsDeg(s32 x1, s32 y1, s32 x2, s32 y2);
s16 mathAngleDiscrete(f32 x1, f32 y1, f32 x2, f32 y2, f32 dist);
s16 mathAngleBetweenPoints2D(f32 x1, f32 y1, f32 x2, f32 y2);
f32 mathAngleBetweenPointsRad(f32 x1, f32 y1, f32 x2, f32 y2);
f32 mathCalculatePitchAngle(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, s16 minDist);


typedef struct ActorSubNodeData {
    f32 radius;
    f32 height;
    u8 nodes[1];
} ActorSubNodeData;


typedef struct ActorSubNodeWrapper {
    char pad[0xC];
    ActorSubNodeData *collision;
} ActorSubNodeWrapper;
ActorSub140 *actorSub140CreateFromModel(Actor *actor);
void actorUpdatePositionAndSub140(Actor *actor);

#endif
