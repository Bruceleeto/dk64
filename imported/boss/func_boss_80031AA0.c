// func_boss_80031AA0: C from the decomp_dk64 repo (its src/boss/DAA0_spawner_follower.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
// N64 NON_MATCHING link (tools/nm_link.py): .data at D_boss_80035ACF+0x49
#ifndef NMOFF_func_boss_80031AA0
#include "common.h"
#include "proto/boss/3840_script.h"
#include "proto/boss/DAA0_spawner_follower.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/8F050_actor_config.h"
#include "proto/global/8F4B0.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/F56F0_player_weapon.h"

enum BossSpawnerPlayerStage {
    BOSS_SPAWNER_PLAYER_HELD = 0,
    BOSS_SPAWNER_PLAYER_LAUNCHED = 1,
    BOSS_SPAWNER_PLAYER_INTRO = 2,
    BOSS_SPAWNER_PLAYER_ALL_FREED = 3
};
extern s16 D_boss_80035B00[4];
extern s16 D_boss_80035B08[4];
extern s16 D_boss_80035B10[4];
extern s16 D_boss_80035B18[4];
extern s16 D_boss_80035B20[4];
extern s8 D_boss_80035B28;
extern s16 D_boss_80035B2C;
extern s8 D_boss_80035B30[4];
extern s8 D_boss_80035B34;
extern u8 D_boss_80035B38;
extern f32 D_boss_80035B3C;
extern s8 D_boss_80035B40;
extern s8 D_boss_80035B44[5];
extern s16 D_boss_80035B4C[5];
extern u8 D_boss_80035B58[5];
extern s16 D_boss_80035B60[4];


extern Actor *gCurrentActorPointer;

extern Actor *gPlayerPointer;


// customState of each follower actor 0xA6 spawned by func_boss_80031AA0 (8 of them: 4 sides x 2).
typedef struct BossFollowerLink {
    /* 0x00 */ Actor *parent; // the spawner; its customState is the BossSpawnerState
    /* 0x04 */ s8 slot; // side index 0-3
    /* 0x05 */ s8 mirrored; // 1 for the second follower of a pair (opposite side, dark tint)
} BossFollowerLink;


enum BossSpawnerFightStep {
    BOSS_SPAWNER_FIGHT_LOWER = 0,
    BOSS_SPAWNER_FIGHT_RAISE = 1,
    BOSS_SPAWNER_FIGHT_VOLLEY_LOWER = 2,
    BOSS_SPAWNER_FIGHT_VOLLEY_FIRE = 3,
    BOSS_SPAWNER_FIGHT_SPIN = 4,
    BOSS_SPAWNER_FIGHT_NEXT_ROUND = 5,
    BOSS_SPAWNER_FIGHT_SHUFFLE = 6,
    BOSS_SPAWNER_FIGHT_VANISH = 7,
    BOSS_SPAWNER_FIGHT_WAIT_TRIGGER = 8,
    BOSS_SPAWNER_FIGHT_DONE = 9
};


// customState of the spawner actor (func_boss_80031AA0); func_boss_80032B08 reads it through link->parent.
typedef struct BossSpawnerState {
    /* 0x00 */ f32 baseY; // hover centre (y = baseY + 5 sin(yaw))
    /* 0x04 */ f32 lift; // 0..1, stepped by liftSpeed; drives the followers roll
    /* 0x08 */ f32 liftSpeed;
    /* 0x0C */ s16 aggroTimer; // light flash + weatherTriggerLightningFlash when it runs out
    /* 0x0E */ s16 introTimer;
    /* 0x10 */ s16 stepTimer; // frames/bounces in the current subState (reset on change)
    /* 0x12 */ s8 phase; // 0-3, advanced after each 3-hit round
    /* 0x13 */ s8 subState;
    /* 0x14 */ s8 side; // active side 0-3 (D_boss_80035B00/D_boss_80035B08/D_boss_80035B10 tables)
    /* 0x15 */ s8 repeatCount;
    /* 0x16 */ s8 hitCount;
    /* 0x17 */ s8 fireFlag; // set for one frame per bounce in subState 3: side-0 follower fires
} BossSpawnerState;


extern Actor *gLastSpawnedActor;

extern s8 D_80036DC0;

extern f32 D_boss_80036DC4;


void func_boss_80031AA0(void) {
    f32 r;
    f32 dx;
    s32 side;
    s32 i; // FAKE: the loop counter reused as the case 0/1 step threshold and the light level (refined in place to the intensity): one merged uopt range keeps the counter, the thresholds and the light magnitude in $t0 (a separate threshold or light-level local recolours the function)
    BossSpawnerState *state;
    s8 prevSubState;
    s8 hitPlayer;
    s8 bounceDir;
    s8 spawnParticle;
    s8 topReached;
    BossFollowerLink *link;
    s32 kong;
    f32 x;
    f32 z;
    s16 j; // FAKE: the case 7 loop counter reused as the case 0 repeat limit: the merged range colours the limit $a1 (0x650/0x668/0x6a0), a separate limit takes $v0
    static s8 sLightPulseTimer = 0;
    static s8 D_80035B6C = 0;
    static s16 sBounceLimit = 0;

    state = gCurrentActorPointer->customState;
    topReached = 0;
    spawnParticle = 0;
    hitPlayer = 0;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        D_boss_80035B28 = 0xF;
        D_boss_80035B34 = 0;
        D_boss_80035B3C = 0.0f;
        state->aggroTimer = 0x1E;
        state->introTimer = 1;
        state->baseY = gCurrentActorPointer->y;
        state->side = 0;
        D_80035B6C = 0;
        state->phase = 0;
        sBounceLimit = 5;
        for (i = 0; i != 8; i++) {
            if (spawnActor(0xA6, D_boss_80035B60[i >> 1]) != 0) {
                link = gLastSpawnedActor->customState;
                link->parent = gCurrentActorPointer;
                link->slot = i >> 1;
                link->mirrored = i & 1;
                gLastSpawnedActor->y = gCurrentActorPointer->y + 50.0f;
                gLastSpawnedActor->sub4->scaleX = 0.1;
                gLastSpawnedActor->sub4->scaleY = 0.1;
                gLastSpawnedActor->sub4->scaleZ = 0.1;
                gLastSpawnedActor->flags |= 0x400;
            }
        }
        D_boss_80036DC4 = 160000.0f;
        D_80036DC0 = 0;
        if (gPlayerPointer != NULL) {
            gPlayerPointer->state = 0x77;
            gPlayerPointer->subState = 0;
        }
        gCurrentActorPointer->drawDistance = 0x7D0;
        collisionCheckActorFloor(gCurrentActorPointer, gCurrentActorPointer->x, gCurrentActorPointer->y, gCurrentActorPointer->z, &gCurrentActorPointer->floorY);
        gCurrentActorPointer->state = BOSS_SPAWNER_PLAYER_INTRO;
        playCutscene(0, 3, 1);
    }
    switch (gCurrentActorPointer->state) {
    case BOSS_SPAWNER_PLAYER_HELD:
        gPlayerPointer->x = gCurrentActorPointer->x;
        gPlayerPointer->y = gCurrentActorPointer->y;
        gPlayerPointer->z = gCurrentActorPointer->z;
        if (D_boss_80035B38 == -1) {
            D_boss_80035B38 = gPlayerPointer->collisionMode;
        }
        gPlayerPointer->flags &= ~4;
        gPlayerPointer->collisionMode = 1;
        if (D_global_asm_807FBB70.volumeTriggerQueueCount != 0) {
            kong = D_boss_80035B44[D_80036DC0];
            gCurrentActorPointer->segmentFlags = 0;
            for (i = 4; D_80036DC0 < i; i--) {
                actorSetSegmentFlag(gCurrentActorPointer, D_boss_80035B58[D_boss_80035B44[i]]);
            }
            D_80036DC0++;
            kong = D_boss_80035B4C[kong];
            playerSetKongByActorType(kong);
            playerKongStopAudioChannels(gPlayerPointer, kong);
            gPlayerPointer->state = 0xC;
            gPlayerPointer->subState = 0;
            actorAppendPlayerLaunch(gCurrentActorPointer, gPlayerPointer, 0, 180.0f, 0x46);
            gCurrentActorPointer->state = BOSS_SPAWNER_PLAYER_LAUNCHED;
            gPlayerPointer->collisionMode = D_boss_80035B38;
        }
        break;
    case BOSS_SPAWNER_PLAYER_LAUNCHED:
        gPlayerPointer->flags |= 4;
        dx = gPlayerPointer->x - gCurrentActorPointer->x;
        z = gPlayerPointer->z - gCurrentActorPointer->z;
        if (dx > 700.0 || dx < -700.0 || z > 700.0 || z < -700.0) {
            if (D_80036DC0 < 5) {
                gCurrentActorPointer->state = BOSS_SPAWNER_PLAYER_HELD;
                playCutscene(0, 2, 1);
            } else {
                mapRequestTransition(MAP_TROFF_N_SCOFF, 2);
                gCurrentActorPointer->state = BOSS_SPAWNER_PLAYER_ALL_FREED;
            }
        }
        break;
    case BOSS_SPAWNER_PLAYER_INTRO:
        state->introTimer--;
        if (state->introTimer < 0) {
            gCurrentActorPointer->state = BOSS_SPAWNER_PLAYER_HELD;
            playerSetKongByActorType(4);
            playerKongStopAudioChannels(gPlayerPointer, 4);
            state->subState = BOSS_SPAWNER_FIGHT_RAISE;
        }
        break;
    case BOSS_SPAWNER_PLAYER_ALL_FREED:
        break;
    }
    gCurrentActorPointer->yaw += 0x32;
    gCurrentActorPointer->yaw &= 0xFFF;
    gCurrentActorPointer->y = mathSinF(gCurrentActorPointer->yaw) * 5.0 + state->baseY;
    if (gPlayerPointer->state == 0x45 && gPlayerPointer->subState >= 2 && D_boss_80036DC4 < 10000.0) {
        hitPlayer = 1;
    }
    bounceDir = 0;
    state->lift += state->liftSpeed;
    if (state->lift > 1.0f) {
        state->lift = 1.0f;
        bounceDir = 1;
    }
    if (state->lift < 0) {
        state->lift = 0;
        bounceDir = -1;
    }
    if (bounceDir != 0 && camIsCutsceneActive() == 0) {
        state->stepTimer++;
    }
    state->fireFlag = 0;
    prevSubState = state->subState;
    switch (state->subState) {
    case BOSS_SPAWNER_FIGHT_LOWER:
        if (state->phase == 2) {
            i = 5;
            j = 0xC;
            state->liftSpeed = -0.2f;
        } else {
            i = 0x3C;
            j = 4;
            state->liftSpeed = -0.1f;
        }
        if (i < state->stepTimer) {
            state->repeatCount++;
            if (state->repeatCount < j) {
                state->subState = BOSS_SPAWNER_FIGHT_RAISE;
                playSound(0x37D, 0x7D00, 63.0, 1.0, 0, 0);
                if (state->phase == 2) {
                    playSound(0x381, 0x7D00, 63.0, 1.0, 0, 0);
                } else {
                    playSound(0x37F, 0x7D00, 63.0, 1.0, 0, 0);
                }
            } else {
                state->subState = BOSS_SPAWNER_FIGHT_VOLLEY_LOWER;
                state->repeatCount = 0;
            }
        }
        if (bounceDir != 0 && D_boss_80035B40 == 0) {
            spawnParticle = 1;
            D_boss_80035B2C = 0;
        }
        break;
    case BOSS_SPAWNER_FIGHT_RAISE:
        switch (state->phase) { // NUMERIC: rounds won (BossSpawnerState.phase 0-3, ++ after each third hit) picking the raised hold time and lift speed
        case 2:
            i = 0xA;
            state->liftSpeed = 0.2f;
            break;
        case 3:
            i = 0x3C;
            state->liftSpeed = 0.1f;
            break;
        default:
            i = 0xB4;
            state->liftSpeed = 0.1f;
            break;
        }
        if (bounceDir == 1) {
            topReached = 1;
            if (i < state->stepTimer) {
                state->subState = BOSS_SPAWNER_FIGHT_LOWER;
                state->repeatCount++;
                playSound(0x17D, 0x3E80, 63.0, 1.0, 0, 0);
            }
            if (hitPlayer != 0) {
                playSound(0x97, 0x7D00, 63.0, 1.0, 0, 0);
                state->hitCount++;
                state->repeatCount = 0;
                state->subState = BOSS_SPAWNER_FIGHT_VOLLEY_LOWER;
                if (state->hitCount == 3) {
                    playSound(0x385, 0x7D00, 63.0, 1.0, 0, 0);
                    state->hitCount = 0;
                    camPausePath();
                    state->subState = BOSS_SPAWNER_FIGHT_SPIN;
                } else {
                    playSound(0x38E, 0x7D00, 63.0, 1.0, 0, 0);
                    playSound(0x383, 0x7D00, 63.0, 1.0, 0, 0);
                }
            }
        }
        break;
    case BOSS_SPAWNER_FIGHT_VOLLEY_LOWER:
        state->liftSpeed = -0.1f;
        if (state->stepTimer >= 0x5B) {
            state->repeatCount++;
            if (state->repeatCount < 3) {
                state->subState = BOSS_SPAWNER_FIGHT_VOLLEY_FIRE;
                playSound(0x37D, 0x7D00, 63.0, 1.0, 0, 0);
                playSound(0x380, 0x7D00, 63.0, 1.0, 0, 0);
            } else {
                state->subState = BOSS_SPAWNER_FIGHT_LOWER;
                state->repeatCount = 0;
            }
        }
        if (bounceDir != 0 && D_boss_80035B40 == 0) {
            spawnParticle = 1;
        }
        break;
    case BOSS_SPAWNER_FIGHT_VOLLEY_FIRE:
        state->liftSpeed = 0.1f;
        if (state->stepTimer >= 0x1F) {
            state->subState = BOSS_SPAWNER_FIGHT_VOLLEY_LOWER;
            playSound(0x17D, 0x3E80, 63.0, 1.0, 0, 0);
        }
        if (bounceDir != 0) {
            state->fireFlag = 1;
        }
        break;
    case BOSS_SPAWNER_FIGHT_SPIN:
        D_boss_80035B3C += 1.0;
        if (D_boss_80035B3C > 24.0) {
            D_boss_80035B3C = 24.0f;
            state->stepTimer++;
            D_boss_80035B2C = mathSinF(state->stepTimer << 5) * 200.0f;
            if (state->stepTimer == 0x3F) {
                D_boss_80035B3C = 0.0f;
                D_boss_80035B2C = 0;
                D_boss_80035B28 = D_boss_80035B30[D_boss_80035B34];
                D_boss_80035B34 += 1;
                state->subState = BOSS_SPAWNER_FIGHT_NEXT_ROUND;
            }
        }
        break;
    case BOSS_SPAWNER_FIGHT_NEXT_ROUND:
        state->stepTimer++;
        if (state->stepTimer >= 0x3D) {
            state->liftSpeed = -0.1f;
            camResumePath();
            state->subState = BOSS_SPAWNER_FIGHT_LOWER;
            state->phase++;
            if (state->phase == 1) {
                spawnNodesSendVolumeTrigger(1, 7, 0, 0, 0);
            }
            if (state->phase == 3) {
                state->subState = BOSS_SPAWNER_FIGHT_VANISH;
            }
        }
        break;
    case BOSS_SPAWNER_FIGHT_SHUFFLE:
        state->liftSpeed = -0.1f;
        if (bounceDir == -1) {
            topReached = 1;
            if (sBounceLimit < state->stepTimer) {
                playSound(0x17D, 0x3E80, 63.0, 1.0, 0, 0);
                sBounceLimit++;
                state->stepTimer = 0;
                if (sBounceLimit >= 0x10) {
                    sBounceLimit += 1;
                }
                if (sBounceLimit >= 0x1A) {
                    sBounceLimit = (randomLcgNext() & 3) + 4;
                    state->subState = BOSS_SPAWNER_FIGHT_RAISE;
                    state->repeatCount++;
                    playSound(0x37F, 0x7D00, 63.0, 1.0, 0, 0);
                    playSound(0x381, 0x7D00, 63.0, 1.0, 0, 0);
                }
                spawnParticle = 1;
            }
            sLightPulseTimer = 0x1E;
        }
        break;

    case BOSS_SPAWNER_FIGHT_VANISH:
        state->stepTimer++;
        state->liftSpeed = -0.1f;
        if (state->stepTimer >= 0x10) {
            for (j = 0; j < 4; j++) {
                deleteActor(actorListFindActorById(j));
            }
            gCurrentActorPointer->flags &= ~0x8000;
            gCurrentActorPointer->alpha = 0;
            playCutscene(0, 4, 1);
            state->subState = BOSS_SPAWNER_FIGHT_WAIT_TRIGGER;
        }
        break;
    case BOSS_SPAWNER_FIGHT_WAIT_TRIGGER:
        state->liftSpeed = -0.1f;
        if (D_global_asm_807FBB70.volumeTriggerQueueCount != 0) {
            playSong(0x35, 1.0);
            func_boss_80028478(0x13D, gCurrentActorPointer->x, gCurrentActorPointer->y + 200.0f, gCurrentActorPointer->z + 40.0f, 0x800, 1);
            state->subState = BOSS_SPAWNER_FIGHT_DONE;
        }
        break;
    case BOSS_SPAWNER_FIGHT_DONE:
        break;
    }
    if (state->phase == 3 && state->subState == BOSS_SPAWNER_FIGHT_LOWER) {
        if (state->repeatCount < 2) {
            state->subState = BOSS_SPAWNER_FIGHT_SHUFFLE;
        } else {
            state->repeatCount = 0x14;
        }
    }
    if (prevSubState != state->subState) {
        state->stepTimer = 0;
    }
    if (spawnParticle != 0) {
        if (state->phase == 2 || state->phase == 3) {
            state->side++;
        } else {
            r = randomFloat();
            state->side += (s32)(r * 2.99f) + 1;
        }
        side = state->side;
        if (side >= 4) {
            state->side = side - 4;
        }
    }
    sLightPulseTimer++;
    if (topReached != 0) {
        i = (sLightPulseTimer & 0x1F) - 0x10;
        side = state->side;
        if (i < 0) {
            i = -i;
        }
        if (i >= 0x10) {
            i = 0xF;
        }
        i <<= 4;
        if (gCurrentActorPointer) {} // FAKE: ends the block after i <<= 4 so the intensity spill takes the second temp slot 0x44 (sw/lw v0 at 0xeec/0xf3c; without it 0x48)
        x = D_boss_80035B00[side] * 0.33 + gCurrentActorPointer->x;
        z = D_boss_80035B08[side] * 0.33 + gCurrentActorPointer->z;
        createLight(x, 400.0f, z, x, 300.0f, z, 200.0f, LIGHT_POINT, i, i, i);
        if (state->phase == 1) {
            side = state->side + 2;
            if (side >= 4) {
                side -= 4;
            }
            x = D_boss_80035B00[side] * 0.33 + gCurrentActorPointer->x;
            z = D_boss_80035B08[side] * 0.33 + gCurrentActorPointer->z;
            createLight(x, 400.0f, z, x, 300.0f, z, 200.0f, LIGHT_POINT, i, i, i);
        }
    }
    state->aggroTimer--;
    if (state->aggroTimer < 0) {
        state->aggroTimer = (randomLcgNext() & 0x7F) + 0x5A;
        lightSetColor(0.5f, 0.5f, 0.5f, -1);
        weatherTriggerLightningFlash();
    }
    D_boss_80035B40 = bounceDir;
    renderActor(gCurrentActorPointer, 0);
}
void func_boss_80032B08(void);

#endif
