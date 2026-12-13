// func_boss_80032B08: C from the decomp_dk64 repo (its src/boss/DAA0_spawner_follower.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
// N64 NON_MATCHING link (tools/nm_link.py): .data at D_boss_80035ACF+0x71
#ifndef NMOFF_func_boss_80032B08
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
void func_boss_80031AA0(void);


void func_boss_80032B08(void) {
    BossFollowerLink *link = gCurrentActorPointer->customState;
    BossSpawnerState *parentState = link->parent->customState;
    AnimSlot *anim = gCurrentActorPointer->sub4->model;
    s32 id; // FAKE: one local for the anim id and the opposite side merges their uopt ranges (opposite side $v0 ahead of its *2 index $v1)
    static s16 sFireCooldown = 0x78; // function-local static (its only user) keeps uopt from pointerizing D_80035B74 (Q0498)

    if (link->mirrored == 0) {
        f32 dx = gPlayerPointer->x - gCurrentActorPointer->x;
        f32 dz = gPlayerPointer->z - gCurrentActorPointer->z;
        D_boss_80036DC4 = dx * dx + dz * dz;
    }
    if (!(gCurrentActorPointer->flags & 0x10)) {
        controllerAnimSetStateIfChanged(gCurrentActorPointer, link->slot + 0x668, 0.0f, 0.0f);
        gCurrentActorPointer->drawDistance = 0xFA0;
    }
    if (D_boss_80035B28 & (1 << link->slot)) {
        gCurrentActorPointer->roll = (s16)(parentState->lift * 1024.0) - 0x400;
        gCurrentActorPointer->pitch = D_boss_80035B2C;
        if (anim != NULL) {
            if (D_boss_80035B3C != anim->frame) {
                controllerApplyMotionWindow(gCurrentActorPointer, anim, D_boss_80035B3C);
            }
        }
    } else {
        gCurrentActorPointer->roll = 0;
        if (anim != NULL) {
            id = link->slot + 0x66B;
            if (id != anim->animId) {
                controllerAnimSetStateIfChanged(gCurrentActorPointer, id, 0.0f, 0.0f);
                playSound(0x38D, 0x7D00, 63.0, 1.0, 0, 0);
            } else {
                controllerApplyMotionWindow(gCurrentActorPointer, anim, anim->frame + 0.75f);
            }
            if (link->slot == 1) {
                if (anim->frame > 24.0f) {
                    anim->frame = 24.0f;
                }
                if (anim->frame > 15.0f) {
                    gCurrentActorPointer->y -= 10.0f;
                }
            } else {
                if (anim->frame > 37.0f) {
                    anim->frame = 37.0f;
                }
                if (anim->frame > 26.0f) {
                    gCurrentActorPointer->y -= 10.0f;
                }
            }
            if (gCurrentActorPointer->y < 0.0) {
                playSound(0x384, 0x7D00, 63.0, 1.0, 0, 0);
                deleteActor(gCurrentActorPointer);
            }
        }
    }
    if (link->mirrored == 0) {
        gCurrentActorPointer->collisionMode = 0xC;
        if (link->slot == 0) {
            if (parentState->fireFlag == 1) {
                if (link->parent->state == BOSS_SPAWNER_PLAYER_HELD) {
                    sFireCooldown = 0x28;
                }
                sFireCooldown--;
                if (sFireCooldown < 0) {
                    f32 zo = D_boss_80035B20[parentState->side];
                    f32 xo = D_boss_80035B18[parentState->side];
                    sFireCooldown = 0xA;
                    projectileSetTargetCoords(gCurrentActorPointer->x + xo, gCurrentActorPointer->y + 270.0f, gCurrentActorPointer->z + zo);
                    projectileAimAndSpawn(0x2C, 1, 0.25f, gPlayerPointer->x, gPlayerPointer->y, gPlayerPointer->z, 2400.0f, gCurrentActorPointer);
                }
            } else {
                sFireCooldown = 0;
            }
        }
        gCurrentActorPointer->x = D_boss_80035B00[parentState->side] + link->parent->x;
        gCurrentActorPointer->z = D_boss_80035B08[parentState->side] + link->parent->z;
        gCurrentActorPointer->yaw = D_boss_80035B10[parentState->side];
    } else {
        gCurrentActorPointer->collisionMode = 1;
        id = parentState->side + 2;
        if (id >= 4) {
            id -= 4;
        }
        gCurrentActorPointer->x = D_boss_80035B00[id] + link->parent->x;
        gCurrentActorPointer->z = D_boss_80035B08[id] + link->parent->z;
        gCurrentActorPointer->yaw = D_boss_80035B10[id];
        gCurrentActorPointer->flags |= 0x800000;
        gCurrentActorPointer->tintR = 0x23;
        gCurrentActorPointer->tintG = 0x23;
        gCurrentActorPointer->tintB = 0x46;
        if (parentState->phase != 1) {
            gCurrentActorPointer->flags &= ~4;
        } else {
            gCurrentActorPointer->flags |= 4;
        }
    }
    renderActor(gCurrentActorPointer, 0);
}

#endif
