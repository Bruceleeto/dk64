// func_bonus_8002881C: C from the decomp_dk64 repo (its src/bonus/2690_minigames.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_bonus_8002881C
#include "common.h"
#include "actor.h"
#include "proto/bonus/12A0_reel_game.h"
#include "proto/bonus/2690_minigames.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/1025E0_gfx_resource.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/131B0_rumble.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/A7710_countdown_timer.h"
#include "proto/global/C4620_npc_kongs.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/F56F0_player_weapon.h"

enum BonusFireStatus {
    BONUS_FIRE_NONE = 0,
    BONUS_FIRE_PRESSED = 1,
    BONUS_FIRE_OUT_OF_AMMO = 2
};


enum SearchlightSeekTargetState {
    SEEK_TARGET_ROAM = 0,
    SEEK_TARGET_SHOT = 1
};


enum BugBashFlyState {
    BUG_FLY_FLYING = 0,
    BUG_FLY_SWATTED = 1
};


enum BonusTargetTurtleState {
    TARGET_TURTLE_PLAYING = 0,
    TARGET_TURTLE_ENDED = 1,
    TARGET_TURTLE_TURTLE_FELL = 2,
    TARGET_TURTLE_TIME_WARNING = 254,
    TARGET_TURTLE_TIME_UP = 255
};


enum BonusShootTargetState {
    SHOOT_TARGET_UP = 0,
    SHOOT_TARGET_HIT = 1
};


enum BonusLightFlashTargetState {
    FLASH_TARGET_SHOWN = 0,
    FLASH_TARGET_SHRINK = 1
};


enum BonusFlashPanicState {
    FLASH_PANIC_PLAYING = 0,
    FLASH_PANIC_TIME_UP = 1,
    FLASH_PANIC_CLEARED = 2,
    FLASH_PANIC_ENDED = 3
};


enum BonusBugSearchState {
    BUG_SEARCH_PLAYING = 0,
    BUG_SEARCH_SWING = 1,
    BUG_SEARCH_SWING_STRIKE = 2,
    BUG_SEARCH_SPAWN_TIMER = 3,
    BUG_SEARCH_START_TIMER = 4,
    BUG_SEARCH_CLEARED = 5,
    BUG_SEARCH_TIME_UP = 6,
    BUG_SEARCH_ENDED = 7
};


enum AimFireReloadStep {
    AIM_RELOAD_PROMPT = 0,
    AIM_RELOAD_PROMPTED = 1
};


typedef struct BonusShooterState {
    s16 phase;
    char pad2[2];
    struct EffectNode *ammoIcons[5];
    u8 ammoIconSlide[5];
    char pad1D;
    s16 crosshairX;
    s16 crosshairY;
    u8 aimSlot;
    u8 ammoCount;
    u8 bannerTextAlpha; // 0xFF on state 0xFE, then fades: text 0x1A entry 8 (target game) / 7 (Turtle Trouble)
    u8 reloadTextAlpha; // 0xFF when fire is pressed with no ammo, then fades: text 0x1A entry 6
    u8 showCrosshair;
} BonusShooterState;

// Actor storage beyond the 0x178-byte Actor view (bonus actors keep a second payload pointer here).
typedef struct BonusActorExt {
    Actor actor;
    void *gameState;
    s16 *controllerState;
} BonusActorExt;


extern Actor *gCurrentActorPointer;
extern struct BonusTargetGameState;

typedef struct BonusTargetState {
    struct BonusTargetGameState *game;
    u32 lastFrame;
    u8 targetType;
    u8 slot;
    char padA[7];
    u8 unk11;
    char pad12[0xA];
    u8 unk1C;
} BonusTargetState;



typedef struct BonusTargetGameState {
    Actor *targets[8]; // one per spawn point (D_global_asm_807F5FD4[1..8]); bonusTargetGameUpdate rolls idx = random % 0xFF % 8
    s16 shownCount;
    s16 targetsLeft;
    u8 rollTimer;
    u8 counterTextId;
    char pad26;
    u8 spawnThreshold;
    u8 typeThreshold;
    u8 timeLimit;
    char pad2A[2];
    f32 targetAnimSpeed;
} BonusTargetGameState;

typedef struct {
    Actor *game;
    u8 slot;
} LightFlashTargetState;


extern u8 D_1000118[];

extern u8 D_2000180[];

extern u8 D_20000C0[];

extern u8 cc_player_index;

extern s16 D_global_asm_80744490;

extern s16 D_global_asm_80744494;

extern EffectGridAsset gEffectSpriteMelonWobble;


extern Actor *gLastSpawnedActor;
Gfx *bonusRenderCrosshair(Gfx *gdl, Actor *actor);
Gfx *bonusRenderTargetGameHud(Gfx *gdl, Actor *actor);


// customState of a Turtle Trouble turtle (actor 0x12D), riding node 1 of its snake.
typedef struct TurtleTroubleTurtle {
    Actor *snake;
    u8 fallen;
    u8 warned;
    u8 slot;
    char pad7;
    s16 labelText;
    char padA[2];
    f32 fallSpeed;
} TurtleTroubleTurtle;

// customState of a Turtle Trouble snake (actor 0x12C).
typedef struct TurtleTroubleSnake {
    Actor *game;
    Actor *turtle;
    f32 spinTarget;
    f32 spinSpeed;
    s8 slowDelay;
    u8 slowDelayStart;
    char pad12[2];
    f32 fallBlend;  // 0 -> 1 in 0.1 steps once the turtle has fallen; bones 4-6 weight
    f32 tiredBlend; // eases toward the slowdown factor (unk155 == 0) or 0; bones 0xC/0xE weight
    u8 hitTimer;
} TurtleTroubleSnake;

// Turtle Trouble game state (the game actor's second component at 0x178).
typedef struct TurtleTroubleGameState {
    Actor *snakes[6];
    char pad18[2];
    u8 timeLimit;
    u8 slowDelayMin;
    u8 slowDelayMax;
    char pad1D[3];
    f32 spinDecay;
} TurtleTroubleGameState;
Gfx *func_bonus_80026CF0(Gfx *gdl, Actor *actor);
void bonusSpawnTarget(s16 x, s16 y, s16 z, u8 slotIndex, BonusTargetGameState *gameCtx);
void bonusDespawnTarget(BonusTargetState *targetExt, BonusTargetGameState *gameCtx);
void func_bonus_8002733C(BonusShooterState *ammo);
void bonusFireProjectile(f32 targetX, f32 targetY, f32 targetZ);
u8 func_bonus_80027548(f32 aimX, f32 aimY, f32 aimZ);


extern s32 current_map;

extern PlayerState *extra_player_info_pointer;


extern u8 is_cutscene_active;
void bonusTargetGameUpdate(void);
void func_bonus_80027F14(void);
void bonusTargetUpdate(void);
void func_bonus_80028648(TurtleTroubleGameState *game);



void func_bonus_8002881C(void) {
    TurtleTroubleSnake *snake = gCurrentActorPointer->customState;
    BonusShooterState *shooter = snake->game->customState;
    TurtleTroubleGameState *game = ((BonusActorExt *)snake->game)->gameState;
    TurtleTroubleTurtle *turtle;
    s32 pad;
    s32 n;
    BoneRotation *rot;
    f32 invScale;
    s32 pad2;
    f32 fx;
    f32 fy;
    f32 zOffset;
    s32 i;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        gCurrentActorPointer->collisionMode = 0x24;
        snake->spinSpeed = 275.0f;
        snake->spinTarget = 275.0f;
        snake->slowDelay = snake->slowDelayStart;
        gCurrentActorPointer->sub4->boneRotations = malloc(0x38);
        heapClearBlock(gCurrentActorPointer->sub4->boneRotations);
    }
    turtle = snake->turtle->customState;
    if (D_global_asm_807FBB70.bossFightPhase == 4 && turtle->fallen == 0 && snake->slowDelay == -1) {
        snake->spinTarget = 275.0f;
        snake->slowDelay = snake->slowDelayStart;
        turtle->warned = 0;
    }
    if (shooter->phase > 0 && snake->game->state == TARGET_TURTLE_PLAYING) {
        if (turtle->fallen == 0) {
            if (snake->slowDelay >= 0) {
                snake->slowDelay--;
            }
            if (snake->slowDelay < 0) {
                snake->spinTarget -= game->spinDecay;
            }
        } else {
            snake->spinTarget += 40.0f;
            snake->game->state = TARGET_TURTLE_TURTLE_FELL;
        }
    }
    snake->spinSpeed = snake->spinSpeed + (snake->spinTarget - snake->spinSpeed) * 0.3;
    if (turtle->fallen != 0) {
        if (snake->fallBlend < 1.0f) {
            snake->fallBlend += 0.1f;
        } else if (snake->fallBlend > 1.0f) {
            snake->fallBlend = 1.0f;
        }
    } else if (snake->hitTimer != 0) {
        snake->hitTimer--;
        if (snake->hitTimer == 0) {
            playActorAnimation(gCurrentActorPointer, 0x1F6);
        }
    }
    if (gCurrentActorPointer->sub4->boneRotations != NULL) {
        n = 0;
        rot = gCurrentActorPointer->sub4->boneRotations;
        invScale = 1.0f - ((snake->spinSpeed - 40.0f) / 235.0f);
        fx = mathSinF(snake->turtle->yaw) * (5000.0f * invScale + 150.0f);
        fy = mathCosF(snake->turtle->yaw) * (5000.0f * invScale + 150.0f);
        zOffset = snake->fallBlend * 128.0f + -128.0f;
        if (fx < 0.0f) {
            fx = 65535.0f + fx;
        }
        if (fy < 0.0f) {
            fy = 65535.0f + fy;
        }
        for (i = 4; i < 7; i++, n++) {
            rot[n].bone = i;
            rot[n].weight = zOffset;
            rot[n].rotX = fx;
            rot[n].rotY = 0;
            rot[n].rotZ = fy;
            if (fx > 32767.0f) {
                fx = fx + (65535.0f - fx) * 0.5;
            } else {
                fx = fx * 0.5;
            }
            if (fy > 32767.0f) {
                fy = fy + (65535.0f - fy) * 0.5;
            } else {
                fy = fy * 0.5;
            }
        }
        switch (gCurrentActorPointer->subState) {
        case 0:
            snake->tiredBlend = snake->tiredBlend + (invScale - snake->tiredBlend) * 0.1;
            break;
        case 1:
        case 2:
            snake->tiredBlend = snake->tiredBlend + (0.0 - snake->tiredBlend) * 0.1;
            break;
        }
        rot[n].weight = snake->tiredBlend * -128.0f;
        rot[n].bone = 0xE;
        rot[n].rotX = 0x61A8;
        rot[n].rotY = 0;
        rot[n].rotZ = 0;
        n++;
        for (i = 0xC; i < 0xD; i++, n += 2) {
            rot[n].weight = snake->tiredBlend * -128.0f;
            rot[n].bone = i;
            rot[n].rotX = 0xD8F0;
            rot[n].rotY = 0;
            rot[n].rotZ = 0;
        }
        rot[n].weight = 0;
    }
    renderActor(gCurrentActorPointer, 0);
}
extern s16 D_bonus_8002D8C0[];
void func_bonus_80028E3C(void);


typedef struct {
    s16 flashTimer;
    char pad2[2];
    f32 lightLevel;
    s8 slotOrder[6];
    s16 timeLimit;
    char pad10;
    u8 counterTextId;
    u8 rollTimer;
    char pad13;
    s16 shownCount;
    s16 targetsLeft;
} BonusLightFlashState;
extern s16 sLightFlashTargetModels[];
extern s16 sLightFlashTargetScripts[];
extern s16 sLightFlashTargetHitScripts[];
extern s16 sLightFlashDarkSfx[];
void bonusLightFlashGameUpdate(void);


typedef struct {
    s16 spawnTimer;
    char pad2;
    u8 counterTextId;
    s16 timeLimit;
    u8 rollTimer;
    char pad7;
    s16 shownCount;
    s16 fairiesLeft;
} PathPanicGameState;


typedef struct BugBashGameState {
    f32 centerX;
    f32 centerZ;
    f32 offsetX;
    f32 offsetZ;
    f32 velX;
    f32 velZ;
    s16 bobAngle;
    char pad1A[2];
    f32 lean;
    char pad20[2];
    s16 timeLimit;
    u8 unk24;
    u8 counterTextId;
    u8 rollTimer;
    char pad27;
    s16 shownCount;
    s16 fliesLeft;
    s8 spawnDelay;
    s8 respawnTimers[1];
} BugBashGameState;
Gfx *func_bonus_80029B9C(Gfx *gdl, Actor *actor);
void bonusLightFlashSpawnTargets(void *ownerActor);
void bonusLightFlashTargetUpdate(void);


// customState of the Peril Path Panic klaptraps (0x148) and fairies (0x149).
typedef struct {
    Actor *game;
    s8 caughtTimer; // fairy: 8 when a klaptrap snaps it, counts down (shrinks below 4, despawns at 0); klaptrap: spawn slot 1-6, never read
    char pad5;
    s16 snapTimer;
} PathPanicActorState;
extern s16 D_bonus_8002D900;
void func_bonus_8002A398(void);
extern s32 D_8002D908;
extern f32 sSearchlightTargetSpeed;
void bonusPerilPathPanicKlaptrapUpdate(void);
void bonusPerilPathPanicFairyUpdate(void);


extern Actor *gPlayerPointer;

extern PlayerStruct *character_change_array;

extern OSContPad *D_global_asm_807ECDEC;

typedef struct {
    Actor *game;
    f32 goalX;
    f32 goalZ;
    s16 fleeTimer;
    s16 retargetTimer;
} BugBashActorState;
void bonusBigBugBashGameUpdate(void);
void func_bonus_8002B920(void);
void bonusBigBugBashSwatterShadowUpdate(void);


typedef struct {
    f32 lightLevel;
    f32 centerX;
    f32 centerZ;
    f32 offsetX;
    f32 offsetZ;
    f32 velX;
    f32 velZ;
    s16 bobAngle;
    s16 fireCooldown;
    s16 timeLimit;
    u8 unk22;
    u8 counterTextId;
    u8 rollTimer;
    u8 pad25;
    s16 shownCount;
    s16 targetsLeft;
    s8 respawnTimers[1];
} SearchlightGameState;


typedef struct {
    Actor *game;
    s16 heading;
    char pad6[2];
    f32 radius;
    s16 retargetTimer;
} SearchlightTargetState;
void bonusSearchlightSeekGameUpdate(void);
void bonusSearchlightSeekTargetUpdate(void);
Gfx *bonusSearchlightSeekRenderHud(Gfx *gdl, Actor *actor);

#endif
