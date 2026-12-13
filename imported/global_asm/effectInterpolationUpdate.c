// effectInterpolationUpdate: C from the decomp_dk64 repo (its src/global/11BC10_effect_update.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_effectInterpolationUpdate
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "render.h"
#include "sched.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17800_matrix_rotation.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"

enum TimedLightPulseMode {
    TIMED_PULSE_SPARK = 0,
    TIMED_PULSE_FADE = 1
};


enum LightPulseMode {
    LIGHT_PULSE_WHITE = 0,
    LIGHT_PULSE_ORANGE = 1,
    LIGHT_PULSE_ORANGE_WIDE = 2,
    LIGHT_PULSE_WHITE_WIDE = 3
};



extern u8 D_global_asm_807444FC;

extern s32 current_map;

extern Actor *gPlayerPointer;
void effectZRotationMatrixUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    f32 angle;
    f32 angleStep;
} RotationState;


typedef struct {
    f32 speed;
    f32 heading;
} DriftHeadingState;
void effectZSpinMatrixUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    s16 angle;
    s16 radius;
    s16 angleStep;
    s16 centerX;
    s16 centerZ;
} OrbitMotionState10;
void effectOrbitXZUpdate(EffectNode *effect, u8 *isDone);



typedef struct {
    s16 angle;
    s16 radiusStep;
    s16 radius;
    s16 fallVelocity;
} PuffRiseMotionState;
void effectPuffRiseUpdate(EffectNode *effect, u8 *isDone);



typedef struct {
    f32 angle;
    f32 radiusStep;
    f32 velocityY;
} ConfettiMotionState;
void effectConfettiPhysicsUpdate(EffectNode *effect, u8 *isDone);



extern void *D_global_asm_8074E880[];
void effectTimerCountdownAlphaUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    s16 angle;
    s16 speedStep;
} RandomDriftState;
void effectRandomDriftVelocityUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    s16 angle;
    s16 centerX;
    s16 centerZ;
    s16 angleStep;
    s16 riseSpeed;
} OrbitMotionState;
void effectOrbitRiseUpdate(EffectNode *effect, u8 *isDone);



extern EffectGridAsset sEffectImpactPuffConfig;


typedef struct {
    s16 step;
    s16 stepCount;
    s16 baseAlpha;
} PlayerDistanceFadeState;


extern PlayerStruct *character_change_array;
void effectPlayerDistanceFadeUpdate(EffectNode *effect, u8 *isDone);
void effectFadeInSinkUpdate(EffectNode *effect, u8 *isDone);
void effectSinkBySpeedUpdate(EffectNode *effect, u8 *isDone);
void effectLinearFadeAlphaUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    f32 centerX;
    f32 centerZ;
    s16 phaseX;
    s16 phaseZ;
    s16 phaseStepX;
    s16 phaseStepZ;
} DriftMotionState;
void effectDriftXZUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    f32 velocityX;
    f32 velocityZ;
    f32 baseScale;
    f32 scaleFactor;
} VelocityMotionState;
void effectShrinkOffsetUpdate(EffectNode *effect, u8 *isDone);
void effectShrinkAndVelocityUpdate(EffectNode *effect, u8 *isDone);
void effectSinkZSpinUpdate(EffectNode *effect, u8 *isDone);
void effectSpawnImpactPuff(f32 scale, f32 x, f32 y, f32 z);


extern s16 D_global_asm_807502D0;
void effectFallUpdate(EffectNode *effect, u8 *isDone);


typedef f32 EffectMatrix[4][4];
void effectFadeOutMatrixUpdate(EffectNode *effect, u8 *isDone);
void effectRandomYRotDecalUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    f32 angle;
    f32 angleStep;
} GroundSpinState;
void effectGroundDecalSpinUpdate(EffectNode *effect, u8 *isDone);




// customState of the interpolation effect (EffectNode.interp, 0x384), malloc'd on the first frame.
typedef struct EffectInterpolationState {
    f32 progress;
    f32 startX;
    f32 startY;
    f32 startZ;
    f32 endX;
    f32 endY;
    f32 endZ;
    f32 increment;
    f32 angle;
    f32 angleIncrement;
} EffectInterpolationState;

extern f32 D_global_asm_807FDB50;

extern f32 D_global_asm_807FDB54;

extern f32 D_global_asm_807FDB58;


void effectInterpolationUpdate(EffectNode *effect, u8 *isDone) {
    EffectMatrix mtx;
    EffectMatrix rotMtx;
    f32 start[3];
    f32 end[3];
    f32 result[3];
    s32 i;

    if (effect->interp == NULL) {
        effect->interp = malloc(sizeof(EffectInterpolationState));
        effect->interp->progress = 0.0f;
        effect->interp->startX = D_global_asm_807FDB50;
        effect->interp->startY = D_global_asm_807FDB54;
        effect->interp->startZ = D_global_asm_807FDB58;
        effect->interp->endX = effect->x;
        effect->interp->endY = effect->y;
        effect->interp->endZ = effect->z;
        effect->interp->increment = 0.01f;
        effect->interp->angle = (randomLcgNext() % 36000) / 100;
        effect->interp->angleIncrement = (randomLcgNext() % 400) / 100;
    }
    start[0] = effect->interp->startX;
    start[1] = effect->interp->startY;
    start[2] = effect->interp->startZ;
    end[0] = effect->interp->endX;
    end[1] = effect->interp->endY;
    end[2] = effect->interp->endZ;
    for (i = 0; i < 3; i++) {
        result[i] = end[i] + (start[i] - end[i]) * (*effect->interp).progress; // FAKE: (*p).progress keeps the cfe operand order mul.s $f16,$f14,$f12 (progress first); effect->interp->progress swaps it (15 rows, Q0376)
    }
    effect->x = result[0];
    effect->y = result[1];
    effect->z = result[2];
    effect->interp->progress += effect->interp->increment;
    effect->interp->increment += 0.001;
    effect->scaleX *= 0.975;
    effect->scaleY *= 0.975;
    effect->interp->angle += effect->interp->angleIncrement;
    guScaleF(mtx, effect->scaleX, effect->scaleY, 0.0f);
    guRotateF(rotMtx, effect->interp->angle, 0.0f, 0.0f, 1.0f);
    guMtxCatF(mtx, rotMtx, mtx);
    guMtxF2L(mtx, &effect->matrices[0][D_global_asm_807444FC]);
    effect->state = 2;
}



typedef struct {
    s16 speed;
    s16 yaw;
    s16 riseSpeed;
    s16 floorY;
} ProjectileMotionState;
void effectProjectileDriftUpdate(EffectNode *effect, u8 *isDone);



typedef struct WobbleRiseState {
    s32 frame;
    f32 riseSpeed;
    f32 centerX;
    f32 centerZ;
    f32 swayRateX;
    f32 swayRateZ;
    f32 floorY;
    f32 spawnFrame;
} WobbleRiseState;
void effectWobbleRiseUpdate(EffectNode *effect, u8 *isDone);



typedef struct {
    f32 velocityY;
    f32 velocityX;
    f32 velocityZ;
    f32 rotation;
    f32 groundY;
    s32 bounceCount;
} TumbleBounceState;


extern EffectGridAsset gEffectSpriteShardGold;

extern EffectGridAsset D_global_asm_807212B0;

extern EffectGridAsset D_global_asm_807212C8;
void effectTumbleBounceUpdate(EffectNode *effect, u8 *isDone);



typedef struct {
    f32 angle;
    f32 rotation;
} SpiralDriftState;
void effectSpiralDriftMatrixUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    s32 frame;
    f32 baseScaleX;
    f32 baseScaleY;
} WobbleScaleState;
void effectWobbleScaleUpdate(EffectNode *effect, u8 *isDone);
void effectDecelerateDriftUpdate(EffectNode *effect, u8 *isDone);
void timedEffectCountdownTick(EffectNode *effect, u8 *isDone);




typedef struct {
    f32 centerX;
    f32 centerZ;
    f32 radius;
    f32 angle;
    f32 angleStep;
    f32 alphaLevel;
} SpiralRiseState;
void effectSpiralRiseUpdate(EffectNode *effect, u8 *isDone);
void effectSpriteMotionUpdate(EffectNode *effect, u8 *isDone);
void effectSpriteMatrixUpdate(EffectNode *effect, u8 *isDone);



typedef struct {
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
} ParticleArcMotionState;
void effectParticleArcUpdate(EffectNode *effect, u8 *isDone);


extern PlayerState *extra_player_info_pointer;

extern EffectNode *gMinecartWheelEffect;
void effectTimedLightIntensityFade(EffectNode *effect, u8 *isDone);


extern EffectNode *D_race_8002FBB0[4];
void timedLightOrbitUpdate(EffectNode *effect, u8 *isDone);
void effectLightPulseOscillate(EffectNode *effect, u8 *isDone);
void effectLightFlickerDecay(EffectNode *effect, u8 *isDone);


typedef struct RadialSprayMotion {
    f32 velocityY;
    f32 velocityX;
    f32 velocityZ;
    f32 groundY;
} RadialSprayMotion;
void effectRadialSprayUpdate(EffectNode *effect, u8 *isDone);
void effectFollowParentUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    f32 heading;
    f32 speed;
} MotionState;


typedef struct {
    f32 speed;
} SineDriftState;
void effectDownwardDriftUpdate(EffectNode *effect, u8 *isDone);
void effectUpwardDriftUpdate(EffectNode *effect, u8 *isDone);
void effectSineHorizontalDriftUpdate(EffectNode *effect, u8 *isDone);
void effectSineDriftUpdate(EffectNode *effect, u8 *isDone);
void effectGroundBounceUpdate(EffectNode *effect, u8 *isDone);
void effectFadeRatioStepUpdate(EffectNode *effect, u8 *isDone);
void effectPuffExpandFadeUpdate(EffectNode *effect, u8 *isDone);


extern EffectGridAsset D_global_asm_8071FFA0;
void effectSparkSpawnUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    f32 angle;
    f32 speed;
} RandomRotationState;
void effectSpinBillboardingUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
} VelocityState;


typedef struct {
    f32 size;
    f32 shrinking;
    f32 chunk;
} LightGrowShrinkState;
void effectRandomPitchDriftUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    u8 maxAlpha;
    u8 pad1;
    s16 pulsePhase;
    u8 pulse;
} WaveMotionData;


typedef struct {
    u8 pad0[4];
    f32 offsetX;
    f32 offsetY;
    u8 padC[4];
    s16 phase;
    u8 pad12[2];
    WaveMotionData *data;
} WaveMotionState;
void effectWaveMotionUpdate(EffectNode *effect, u8 *isDone);


extern EffectGridAsset gEffectSpriteFlame;
void timedLightPulse(EffectNode *effect, u8 *isDone);


extern EffectGridAsset D_global_asm_8071FB54;
void effectFallingSparkUpdate(EffectNode *effect, u8 *isDone);
void effectLightPulseTealUpdate(EffectNode *effect, u8 *isDone);
void effectRandomDirectionDriftUpdate(EffectNode *effect, u8 *isDone);
void effectShrinkFadeMatrixUpdate(EffectNode *effect, u8 *isDone);
void effectGrowExpandMatrixUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    s16 angle;
    s16 y;
    s16 speed;
    s16 homeX;
    s16 homeY;
    s16 homeZ;
    s16 rotation;
} WispWanderState;
extern s16 sWispWanderHomes[18];

extern EffectGridAsset D_global_asm_8071FB08;
void effectWispWanderUpdate(EffectNode *effect, u8 *isDone);



typedef struct {
    s16 angle;
    s16 y;
    s16 speed;
    s16 rotation;
} WispHomeMotionState;
void effectWispHomeUpdate(EffectNode *effect, u8 *isDone);



typedef struct {
    f32 framesLeft;
    f32 nodeX;
    f32 nodeY;
    f32 nodeZ;
} LightApproachMotionState;


extern u8 D_global_asm_8076A0AB;

extern u16 gLevelCollectibleCounts[];
void effectConvergeOnNodeUpdate(EffectNode *effect, u8 *isDone);
void effectLifetimeCountdownUpdate(EffectNode *effect, u8 *isDone);



typedef struct {
    f32 radius;
    f32 targetRadius;
    f32 bobAngle;
    f32 bobSpeed;
    f32 orbitAngle;
    f32 orbitSpeed;
    f32 age;
    f32 direction;
} OrbitSourceState;


typedef struct {
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
} BallisticVelocityState;


typedef struct {
    f32 velX;
    f32 velZ;
    f32 velY;
    f32 floorY;
} FallInitState;
void effectOrbitSourceUpdate(EffectNode *effect, u8 *isDone);
void effectShockwaveRingUpdate(EffectNode *effect, u8 *isDone);
extern f32 gEffectBallisticGravity;
extern f32 gEffectBallisticLaunchSpeed;
void effectBallisticUpdate(EffectNode *effect, u8 *isDone);
void effectFallStateInit(Actor *source, EffectNode *effect, u8 *isDone);
void effectFloorFallUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    f32 growth;
    f32 yawAngle;
    f32 yawSpeed;
    f32 bobAngle;
    f32 bobSpeed;
    f32 bobHeight;
} ActorOrbitState;
void effectActorOrbitFollowUpdate(EffectNode *effect, u8 *isDone);
void effectBeamRotateUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    f32 reverse;
    f32 height;
    f32 radius;
    f32 step;
    f32 progress;
    f32 angle;
} ArcMotionState;


// effectSwayRiseUpdate allocates only 8 bytes for these 0x10 (riseRate/risePhase overrun the block).
typedef struct {
    f32 riseRate;
    f32 risePhase;
    f32 swayAmplitude;
    f32 swayPhase;
} SwayRiseState;


typedef struct {
    f32 centerX;
    f32 centerZ;
    f32 spinDirection;
} CircleRiseState;


typedef struct {
    f32 speed;
    f32 velocityY;
} ScatterFallState;


typedef struct {
    f32 scale;
    f32 targetScale;
    f32 rotation;
} ScaleSpinState;


typedef struct {
    f32 heading;
    f32 velocityY;
    f32 speed;
} BurstParticleState;
void effectArcMotionInit(EffectNode *effect, u8 reverse, u16 startAngle, f32 radius, f32 height, s32 steps);
void effectArcAroundActorUpdate(EffectNode *effect, u8 *isDone);
void effectLightGrowShrinkUpdate(EffectNode *effect, u8 *isDone);


typedef struct {
    f32 speed;
    f32 heading;
} DecelDriftState;
void effectDecelDriftFadeUpdate(EffectNode *effect, u8 *isDone);
void effectBurstParticleUpdate(EffectNode *effect, u8 *isDone);
void effectProximityFadeUpdate(EffectNode *effect, u8 *isDone);
void effectEaseToTargetNodeUpdate(EffectNode *effect, u8 *isDone);
void effectScaleYFromSpeedUpdate(EffectNode *effect, u8 *isDone);
void effectScaleSpinUpdate(EffectNode *effect, u8 *isDone);
void effectGrowFadeUpdate(EffectNode *effect, u8 *isDone);
void effectFollowPlayerUpdate(EffectNode *effect, u8 *isDone);
void effectScatterFallUpdate(EffectNode *effect, u8 *isDone);
void effectCircleRiseFadeUpdate(EffectNode *effect, u8 *isDone);




typedef struct {
    f32 velocityY;
    f32 gravity;
} FallingMotionState;


typedef struct {
    f32 scale;
} ScaleFollowState;
void effectRiseWithGravityUpdate(EffectNode *effect, u8 *isDone);
void effectScaleWithOwnerUpdate(EffectNode *effect, u8 *isDone);
void effectSwayRiseUpdate(EffectNode *effect, u8 *isDone);
void effectSinePulseSpinUpdate(EffectNode *effect, u8 *isDone);
void effectPulseSpinUpdate(EffectNode *effect, u8 *isDone);



typedef struct {
    f32 spinSpeed;
    f32 rotation;
    f32 startX;
    f32 startY;
    f32 startZ;
    f32 deltaX;
    f32 deltaY;
    f32 deltaZ;
    f32 progress;
    f32 progressStep;
} LerpPathMotionState;
void effectLerpPathUpdate(EffectNode *effect, u8 *isDone);

#endif
