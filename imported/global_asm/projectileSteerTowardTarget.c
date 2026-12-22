// projectileSteerTowardTarget: C from the decomp_dk64 repo (its src/global/936B0_projectile.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_projectileSteerTowardTarget
#include "common.h"
#include "actor.h"
#include "race.h"
#include "sched.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17800_matrix_rotation.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/63EC0_effect_water.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/80150_barrels.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/8CA50_anim_list.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/FCCD0_slot_queue.h"

enum ProjectileChaseState {
    PROJECTILE_CHASE_HOMING = 0,
    PROJECTILE_CHASE_BRAKE = 1,
    PROJECTILE_CHASE_RECOVER = 2
};


enum ProjectileBlastState {
    PROJECTILE_BLAST_ARMED = 0,
    PROJECTILE_BLAST_EXPLODING = 1
};


enum FeatherShotState {
    FEATHER_SHOT_FLYING = 0,
    FEATHER_SHOT_STUCK = 1,
    FEATHER_SHOT_FALLING = 2
};


enum FallBounceState {
    FALL_BOUNCE_RELEASED = 1
};
extern u8 sProjectileShortLivedFlag;
extern f32 sProjectileGravity;


// Second component (0x178) of the ridden vehicle actors (race/52B0 passes it as `motion`): the model
// lean angles actorInterpolateAngles eases and the hop vehicleUpdateMotion consumes.
typedef struct VehicleMotion {
    s16 boneYaw;
    s16 bonePitch;
    u8 jumpQueued;
} VehicleMotion;
void actorSnapToBone(Actor **actorRef);
void actorSyncTransformFromParent(Actor **actorRef);
s32 mathPickCloserTargetPoint3D(f32 x, f32 y, f32 z, TargetVec3f *segAStart, TargetVec3f *segAEnd, TargetVec3f *segBStart, TargetVec3f *segBEnd, f32 *outX, f32 *outY, f32 *outZ);


extern PlayerStruct *character_change_array;

extern Actor *gCurrentActorPointer;

extern EffectGridAsset D_global_asm_80720054;
void actorSpawnNodeEffectFacingCamera(s32 node, u8 alphaMax);


extern Actor *gCurrentActorPointer;



typedef struct OwnerLinkState {
    Actor *owner;
    Actor *notifyActor;
    s32 glowStartFrame;
} OwnerLinkState;


extern s32 current_map;

extern Actor *gCurrentPlayer;
#define PICK_MAX(a, b) ((a) < (b) ? (b) : (a))
#define PICK_MIN(a, b) ((a) < (b) ? (a) : (b))
void mountedBarrelUpdate(void);




extern s16 D_global_asm_8075033C;
void func_race_8002F490(void *);
void vehicleUpdateMotion(RaceParticipant *vehicle, VehicleMotion *motion, u8 applyBuoyancy, u8 tilt);
void actorInterpolateAngles(u8 resetting, RaceParticipant *vehicle, VehicleMotion *motion);
void actorAllocSubBuffer(Actor *actor, s32 count);
void actorInitAnimations(Actor *actor, Actor *owner);


extern s16 D_global_asm_80770628[];

extern f32 D_global_asm_80770B68[];

extern f32 D_global_asm_80770BC0[];
void vehicleUpdateEngineSound(void *arg0, s32 arg1);
void actorInitFromSpawnPoint(Actor *actor, RaceParticipant *vehicle);


extern Actor *gLastSpawnedActor;
void actorSpawnChildActor(Actor *parent);
#define VEHICLE_ACTOR ((VehicleActor *)gCurrentActorPointer)

extern u8 is_cutscene_active;

extern f32 gVehicleGravity;

extern Actor *gPlayerPointer;
void actorUpdatePlayerInteraction(void);
void actorClearSubState(void);
void projectileSetSpawnFlag(void);


extern f32 gProjectileSpawnX;

extern f32 gProjectileSpawnY;

extern f32 gProjectileSpawnZ;
void projectileSetTargetCoords(f32 x, f32 y, f32 z);



// Actor.spawnData of the projectile actors (projectileSpawnNodeEntry fills it; actorListSpawnNodeEntry copies it).
typedef struct ProjectileSpawnParams {
    f32 angle;
    f32 speedXZ;
    f32 speedY;
    f32 scale;
    f32 param;
    f32 shortLived;
    f32 pad18[2];
} ProjectileSpawnParams;


// customState of actor 0x107, filled by projectileSpawnSpriteRing from its parameters.
typedef struct ProjectileTrackerState {
    s16 value;
    char pad2[6];
    f32 rate;
    f32 limit;
    u8 pad10;
    u8 mode;
} ProjectileTrackerState;


extern u8 D_global_asm_80750AD0;
void projectileGetTargetCoords(Actor *actor, s32 node);
void projectileSpawnNodeEntry(s16 type, s16 param, f32 speed, s16 yaw, f32 horizSpeed, f32 vertSpeed, Actor *owner);
void projectileCalculateTrajectoryAndSpawn(s16 yaw, s16 type, s16 param, f32 speed, f32 targetX, f32 targetY, f32 targetZ, f32 flightTime, Actor *owner);
void projectileAimAndSpawn(s16 type, s16 param, f32 speed, f32 targetX, f32 targetY, f32 targetZ, f32 flightTime, Actor *owner);
void projectileClampAngleAndSpawn(s16 centerYaw, s16 maxSpread, s16 type, s16 param, f32 speed, f32 targetX, f32 targetY, f32 targetZ, f32 flightTime, Actor *owner);
void projectileAimFromActorAndSpawn(s16 type, s16 param, f32 speed, Actor *target, s32 node, f32 flightTime, Actor *owner);


// customState of the projectile actors. Each per-kind update below uses part of it.
typedef struct ProjectileState {
    /* 0x00 */ u32 spawnFrame; // D_global_asm_8076A068 at spawn: lifetime checks
    /* 0x04 */ u8 bounceCount;
    /* 0x05 */ u8 pad5[3];
    /* 0x08 */ f32 pitchDeg; // model pitch from the velocity (degrees)
    /* 0x0C */ f32 rollDeg; // random model roll (degrees)
    /* 0x10 */ u8 counter;
    /* 0x11 */ u8 tick;
    /* 0x12 */ u8 cooldown;
    /* 0x13 */ u8 param; // ProjectileSpawnParams.param
    /* 0x14 */ f32 scale; // ProjectileSpawnParams.scale
    /* 0x18 */ s16 baseSpeed;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ Actor *target; // homing target
    /* 0x20 */ u8 groundFrames; // consecutive frames on the floor
} ProjectileState;
void func_multiplayer_800268C0(s32);


void projectileSteerTowardTarget(u16 collisionMask, Actor *proj, void *trailEffect, u8 straight)
{
    PlayerState *ownerState; // named pointer-chain locals: colour the two chain loads into v0/v1
    Actor *target;
    s16 targetYaw;
    s16 yawStep;
    s16 pad74;
    s16 yawPlus;
    s16 yawMinus;
    s16 plusDist;
    f32 dx;
    f32 dz;
    f32 dist;
    f64 pad58;
    CamState *camState;
    ProjectileState *homing;
    f32 targetX;
    f32 targetY;
    f32 targetZ;
    f32 heightOffset;
    f32 steps;

    homing = proj->customState;
    if (!(proj->speedXZ < 0.1)) {
        if (trailEffect != 0) {
            ownerState = proj->parentActor->customState;
            camState = ownerState->camActor->customState;
            if (camState->mode == CAM_MODE_FIRST_PERSON) {
                effectSetCallback(effectLifetimeCountdownUpdate);
                effectSetSpeed(0x32);
                drawSpriteAtPosition(trailEffect, homing->scale, gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z);
            }
        }
        if (projectileFindHomingTarget(collisionMask, &target, proj, 0, straight, straight == 0, &targetX, &targetY, &targetZ) != 0) {
            targetYaw = mathAngleBetweenPoints2D(targetX, targetZ, proj->x, proj->z);
            yawStep = mathAngleDistance(targetYaw, proj->moveYaw) / 10;
            yawPlus = (proj->moveYaw + yawStep) & 0xFFF;
            yawMinus = (proj->moveYaw - yawStep) & 0xFFF;
            plusDist = mathAngleDistance(yawPlus, targetYaw);
            if (plusDist < mathAngleDistance(yawMinus, targetYaw)) {
                proj->moveYaw = yawPlus;
            } else {
                proj->moveYaw = yawMinus;
            }
            if (!straight) {
                dx = targetX - proj->x;
                dz = targetZ - proj->z;
                dist = sqrtf((dx * dx) + (dz * dz));
                if (dist < 100.0f) {
                    homing->target = target;
                    if ((target != NULL) && (D_global_asm_807FBB64 & 0x04000000)) {
                        func_multiplayer_800268C0(0x80);
                    }
                }
                steps = dist / (proj->speedXZ * 0.025f);
                if (target != NULL) {
                    heightOffset = target->eyeHeight * 0.5;
                } else {
                    heightOffset = 0.0f;
                }
                proj->speedY = (((targetY + heightOffset) - proj->y) / steps) / 0.025f;
            }
        } else if (homing->target != NULL) {
            if (D_global_asm_807FBB64 & 0x04000000) {
                func_multiplayer_800268C0(4);
            }
            homing->target = NULL;
        }
    }
}


extern ModelSlot *D_global_asm_807F6000;

extern s32 D_global_asm_80747D70;
s32 projectileFindHomingTarget(u16 collisionMask, Actor **outTarget, Actor *proj, u8 useAim, u8 levelOnly, u8 includeModels, f32 *outX, f32 *outY, f32 *outZ);


extern EffectGridAsset D_global_asm_8071FFA0;
void actorSpawnSparkleBurst(void);
void projectileSpawnWithShockwave(s16 pitch, f32 scale, u8 red, u8 green, u8 blue, u8 alpha, f32 growth, f32 rippleSize, f32 rippleSpeed, f32 rippleDecay);
void projectileSpawnSpriteRing(u8 mode, u8 value, f32 rate, f32 limit, u8 alpha, u8 spin);




extern EffectGridAsset D_global_asm_80720340;

extern EffectGridAsset D_global_asm_8072038C;

extern s16 D_global_asm_80750344;
void projectileBounceParticleUpdate(void *effectCfg);




extern EffectGridAsset D_global_asm_80720120;

extern EffectGridAsset D_global_asm_80720BE8;
void projectileSparkleUpdate(u8 silver);


extern EffectGridAsset gEffectSpriteFlame;
void projectileSparkleUpdateGold(void);
void projectileSparkleUpdateSilver(void);
void projectileSpawnParticleEffect(void);



extern EffectGridAsset D_global_asm_80720020;

extern EffectGridAsset gEffectSpriteMelonSplat;

extern s16 D_global_asm_807502D0;

extern f32 D_global_asm_807502E4;

extern EffectGridAsset D_global_asm_807200EC;

extern u8 cc_number_of_players;

extern EffectGridAsset gEffectSpriteGrape;

extern EffectGridAsset gEffectSpriteGrapeShard;

extern s16 gMultiplayerShotLifetime;

extern s16 gMultiplayerShotLongLifetime;
void projectileSpawnParticleEffect2(void);
void projectileSpawnParticleEffect3(void);
void projectileSpawnParticleEffectWithScale(void);
void projectileDespawnOrExplode(void);


extern EffectGridAsset gEffectSpritePeanut;

extern EffectGridAsset D_global_asm_8071FB34;

extern s16 gHomingShotLifetime;

extern s16 gHomingShotLongLifetime;
void projectileHomingUpdate(void);
void projectileMultiplayerUpdate(void);
void projectileSpawnExplosion(void);




extern EffectGridAsset D_global_asm_80720268;

extern s16 D_global_asm_80750348;

extern s16 D_global_asm_8075034C;

extern s8 D_critter_80029FA0;
void projectileBounceExplodeScaledUpdate(void);



extern s16 gShotLifetime;

extern s16 gShotLongLifetime;


extern EffectGridAsset gEffectSpritePineapple;
void projectileBounceExplodeGreenUpdate(void);
void projectileBeamUpdate(void);
void projectileImpactExplosionUpdate(void);


extern EffectGridAsset gEffectSpriteCoconut;

extern EffectGridAsset gEffectSpriteCoconutShard;

extern s16 gCoconutShotLifetime;

extern s16 gCoconutShotLongLifetime;

extern s16 gFeatherShotLifetime;

extern s16 gFeatherShotLongLifetime;
void projectileRotatingUpdate(void);
s32 actorIsActiveType2B(Actor *actor);
void projectileMatrixRotationUpdate(void);


extern EffectGridAsset D_global_asm_8072006C;
void projectileRotatingLightUpdate(f32 floorOffset, u8 variant);
void actorApplyTransformAndRender(void);


extern EffectGridAsset D_global_asm_8071FBC8;

extern EffectGridAsset D_global_asm_8071FC40;

extern EffectGridAsset gEffectSpriteCannonball;
void projectileParticleSpawnerTick(void);
void projectileHomingParticleUpdate(void);



extern f32 D_global_asm_807502F8;

extern PlayerState *extra_player_info_pointer;
void projectileFallBounceUpdate(void);
void projectileChaseTargetUpdate(void);
void projectileChaseReflectUpdate(void);
void actorAppendActiveCallback8(void);

#endif
