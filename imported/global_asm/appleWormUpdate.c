// appleWormUpdate: C from the decomp_dk64 repo (its src/global/C2A90.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_appleWormUpdate
#include "common.h"
#include "actor.h"
#include "proto/boot/3D20_sprintf.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/12E800_behaviour.h"
#include "proto/global/1332B0_volume_trigger.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/166A0_random.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/AA960_pickup_drops.h"
#include "proto/global/ACDC0_pause_menu.h"
#include "proto/global/C2A90.h"
#include "proto/global/FCCD0_slot_queue.h"

enum TargetCourseHostState {
    TARGET_COURSE_JUMP = 19,
    TARGET_COURSE_APPEAR = 30,
    TARGET_COURSE_COUNTDOWN = 31,
    TARGET_COURSE_PATH_END = 38,
    TARGET_COURSE_FAILED = 39,
    TARGET_COURSE_COMPLETED = 40
};


enum TargetCourseCountdownStep {
    TARGET_COURSE_COUNTDOWN_ARM = 0,
    TARGET_COURSE_COUNTDOWN_DRAW = 1,
    TARGET_COURSE_COUNTDOWN_GO = 2
};


enum TargetCourseCompleteStep {
    TARGET_COURSE_COMPLETE_CUTSCENE = 0,
    TARGET_COURSE_COMPLETE_REWARD = 1
};


enum BananaPartnerStep {
    BANANA_PARTNER_HOP = 0,
    BANANA_PARTNER_AFTER_CUE = 2,
    BANANA_PARTNER_FINISH = 3
};


enum BananaFeedStep {
    BANANA_FEED_TRANSFER = 0,
    BANANA_FEED_PAUSE = 1
};


enum BananaDeliveryState {
    BANANA_DELIVERY_IDLE = 0,
    BANANA_DELIVERY_HANDOVER = 18,
    BANANA_DELIVERY_RING = 39,
    BANANA_DELIVERY_COOLDOWN = 40
};


enum AppleWormState {
    APPLE_WORM_AWAIT_PICKUP = 0,
    APPLE_WORM_CARRIED = 1,
    APPLE_WORM_DROPPED = 2,
    APPLE_WORM_RESET = 3,
    APPLE_WORM_HOME = 4
};


enum AppleWormResetStep {
    APPLE_WORM_RESET_FADE = 0,
    APPLE_WORM_RESET_RESPAWN = 1
};


enum AppleWormGreetStep {
    APPLE_WORM_GREET_INTRO = 0,
    APPLE_WORM_GREET_AWAIT_UNLOCK = 1
};


enum AppleWormDropStep {
    APPLE_WORM_DROP_CHECK_HOME = 0,
    APPLE_WORM_DROP_AT_HOME = 1
};


extern Actor *gCurrentActorPointer;

extern Actor *gPlayerPointer;

extern PlayerState *extra_player_info_pointer;
extern u8 gTargetCourseTargetIds[16];
u8 bananaDeliveryNpcBeginFrame(void);
void bananaDeliveryPartnerUpdate(void);



extern u8 D_global_asm_8076A0AB;

extern u16 gWorldBananaDeliveryGoals[];

extern u16 gLevelCollectibleCounts[];
void bananaDeliveryNpcUpdate(void);
void targetCourseSetTargetsSpawned(u8 spawn);


extern Gfx D_1000118;
Gfx *targetCourseDrawCountdown(Gfx *gdl, Actor *actor);
void actorTargetCourseHostUpdate(void);


// the parent actor's spawn data (Actor.spawnData)
typedef struct FlagGatedSpawnData {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ s32 shownWhenFlagSet; // 1: shown only while flag 0xFD is set, 0: only while it is clear
} FlagGatedSpawnData;


// the parent actor's customState: where it is respawned (actorListSpawnNodeEntry)
typedef struct RespawnPos {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 scale;
} RespawnPos;
void *memcpy(void *, const void *, u32);


void appleWormUpdate(void) {
    RespawnPos *node;
    Actor *other;
    s32 kind;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 spawn[3];
    f32 ex;
    f32 ey;
    f32 ez;

    if (!(gCurrentActorPointer->flags & 0x10)) {
        gCurrentActorPointer->eyeHeight = 0x2D;
    }
    other = gCurrentActorPointer->parentActor;
    if (other == NULL) {
        deleteActor(gCurrentActorPointer);
    } else {
        kind = other->state;
        if (kind != CARRY_OBJECT_HIDDEN) {
            switch (gCurrentActorPointer->state) {
                case APPLE_WORM_AWAIT_PICKUP:
                    if (isFlagSet(0xFD, 0)) {
                        other = gCurrentActorPointer->parentActor;
                        if (((FlagGatedSpawnData *)other->spawnData)->shownWhenFlagSet == 0) {
                            actorHideAndDisable(other);
                        } else {
                            playActorAnimation(gCurrentActorPointer, 0x3A8);
                            playActorAnimation(gCurrentActorPointer->parentActor, 0x3AA);
                            gCurrentActorPointer->state = APPLE_WORM_HOME;
                            gCurrentActorPointer->subState = 0;
                        }
                    } else {
                        other = gCurrentActorPointer->parentActor;
                        if (((FlagGatedSpawnData *)other->spawnData)->shownWhenFlagSet == 1) {
                            actorHideAndDisable(other);
                        } else if (other->state == CARRY_OBJECT_HELD) {
                            playActorAnimation(gCurrentActorPointer, 0x3A9);
                            playActorAnimation(gCurrentActorPointer->parentActor, 0x3AB);
                            gCurrentActorPointer->state = APPLE_WORM_CARRIED;
                            gCurrentActorPointer->subState = 0;
                        } else if (!(gCurrentActorPointer->flags & 0x02000000)) {
                            dx = gCurrentActorPointer->x - gPlayerPointer->x;
                            dy = gCurrentActorPointer->y - gPlayerPointer->y;
                            dz = gCurrentActorPointer->z - gPlayerPointer->z;
                            if ((dx * dx + dy * dy + dz * dz) < 90000.0f) {
                                switch (gCurrentActorPointer->subState) {
                                    case APPLE_WORM_GREET_INTRO:
                                        playActorAnimation(gCurrentActorPointer, 0x3A8);
                                        playActorAnimation(gCurrentActorPointer->parentActor, 0x3AA);
                                        if (isFlagSet(0x29, 2) == 0) {
                                            resQueueSetValue(1);
                                            loadText(gCurrentActorPointer, 0x16, 0);
                                            playCutscene(gCurrentActorPointer, 0x19, 1);
                                            setFlag(0x29, 1, 2);
                                        }
                                        gCurrentActorPointer->subState++;
                                        break;
                                    case APPLE_WORM_GREET_AWAIT_UNLOCK:
                                        if (other->interactionType == 2) {
                                            if (isFlagSet(0x2A, 2) == 0) {
                                                resQueueSetValue(1);
                                                loadText(gCurrentActorPointer, 0x16, 1);
                                                playCutscene(gCurrentActorPointer, 0x19, 1);
                                                setFlag(0x2A, 1, 2);
                                            }
                                            gCurrentActorPointer->subState++;
                                        }
                                        break;
                                }
                            }
                        }
                        if (spawnNodeIsInCooldown(9) && spawnNodeIsInCooldown(0xA) && spawnNodeIsInCooldown(0xB) && spawnNodeIsInCooldown(0xC)) {
                            gCurrentActorPointer->parentActor->interactionType = 2;
                        } else {
                            gCurrentActorPointer->parentActor->interactionType = 4;
                        }
                    }
                    break;
                case APPLE_WORM_CARRIED:
                    if (!(gCurrentActorPointer->flags & 0x02000000)) {
                        if (gCurrentActorPointer->subState == 0) {
                            gCurrentActorPointer->subState++;
                            loadText(gCurrentActorPointer, 0x16, 2);
                            other = gCurrentActorPointer->parentActor;
                            kind = other->state;
                        }
                    }
                    if (kind == CARRY_OBJECT_DROPPED) {
                        gPlayerPointer->yaw += 0x800;
                        gCurrentActorPointer->state = APPLE_WORM_DROPPED;
                        gCurrentActorPointer->subState = 0;
                        playActorAnimation(gCurrentActorPointer, 0x3A7);
                        playActorAnimation(gCurrentActorPointer->parentActor, 0x3AA);
                    }
                    break;
                case APPLE_WORM_DROPPED:
                    switch (gCurrentActorPointer->subState) {
                        case APPLE_WORM_DROP_CHECK_HOME:
                            ez = gCurrentActorPointer->z - D_global_asm_80755690->zones->entries[4].z;
                            ex = gCurrentActorPointer->x - D_global_asm_80755690->zones->entries[4].x;
                            ey = gCurrentActorPointer->y - D_global_asm_80755690->zones->entries[4].y;
                            if ((ez * ez + (ex * ex + ey * ey)) < 22500.0f) {
                                playCutscene(gCurrentActorPointer, 0x17, 1);
                                loadText(gCurrentActorPointer, 0x16, 4);
                                setFlag(0xFC, 1, 0);
                                gCurrentActorPointer->subState++;
                                actorClearMovementFlags(gPlayerPointer);
                                zoneEntryGetPosition(1, 5, &gPlayerPointer->x, &gPlayerPointer->y, &gPlayerPointer->z);
                                gPlayerPointer->yaw = mathAngleBetweenPoints2D(gCurrentActorPointer->x, gCurrentActorPointer->z, gPlayerPointer->x, gPlayerPointer->z);
                            } else {
                                playCutscene(other, 0x12, 5);
                                loadText(gCurrentActorPointer, 0x16, 3);
                                gCurrentActorPointer->state = APPLE_WORM_RESET;
                                gCurrentActorPointer->subState = 0;
                                gCurrentActorPointer->flags &= ~0x8000;
                                other = gCurrentActorPointer->parentActor;
                                other->flags &= ~0x8000;
                            }
                            gCurrentActorPointer->parentActor->interactionType = 4;
                            break;
                        case APPLE_WORM_DROP_AT_HOME:
                            if (!(gCurrentActorPointer->flags & 0x02000000)) {
                                csModelStateSetFirstByte(0x3E, 0xA);
                                gCurrentActorPointer->state = APPLE_WORM_HOME;
                                gCurrentActorPointer->subState = 0;
                            }
                            break;
                    }
                    break;
                case APPLE_WORM_RESET:
                    if (!(gCurrentActorPointer->flags & 0x02000000)) {
                        node = other->customState;
                        switch (gCurrentActorPointer->subState) {
                            case APPLE_WORM_RESET_FADE:
                                gCurrentActorPointer->alpha -= 5;
                                if (gCurrentActorPointer->alpha < 0) {
                                    gCurrentActorPointer->subState++;
                                    gCurrentActorPointer->alpha = 0;
                                }
                                gCurrentActorPointer->parentActor->alpha = gCurrentActorPointer->alpha;
                                break;
                            case APPLE_WORM_RESET_RESPAWN:
                                camResumePath();
                                actorHideAndDisable(gCurrentActorPointer->parentActor);
                                spawn[0] = 1;
                                spawn[1] = 1;
                                spawn[2] = 0;
                                actorListSpawnNodeEntry(gCurrentActorPointer->parentActor->actorType, node->x, node->y, node->z, 0, node->scale, 0, spawn);
                                break;
                        }
                    }
                    break;
                case APPLE_WORM_HOME:
                    break;
            }
        } else {
            deleteActor(gCurrentActorPointer);
        }
    }
    other = gCurrentActorPointer->parentActor;
    if (other != NULL) {
        moveAndScaleActorToAnother(gCurrentActorPointer, other, other->sub4->scaleY);
        memcpy(gCurrentActorPointer->modelMtx, gCurrentActorPointer->parentActor->modelMtx, 0x40);
    }
}

#endif
