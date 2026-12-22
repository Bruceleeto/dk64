// func_bonus_80027F14: C from the decomp_dk64 repo (its src/bonus/2690_minigames.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_bonus_80027F14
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




void func_bonus_80027F14(void) {
    BonusShooterState *bonusExt = gCurrentActorPointer->customState;
    TurtleTroubleGameState *game = ((BonusActorExt *)gCurrentActorPointer)->gameState;
    TargetVec3f *p;
    f32 y;
    f32 z;

    if (!(gCurrentActorPointer->flags & 0x10)) {
        bonusExt->ammoCount = 5;
        bonusExt->phase = -2;
        setAction(0x48, 0, 0);
        camSetTarget(extra_player_info_pointer->camActor, gCurrentActorPointer, CAM_MODE_TARGET, 0x800, 0x1A, 0, 0x1F, 0x15, 0x10, 0, 0.05f);
        playCutscene(0, 0, 1);
        gCurrentActorPointer->roll = 0x9A;
        switch (current_map) {
        case MAP_TEETERING_TURTLE_TROUBLE_1:
            game->spinDecay = 0.5f;
            game->timeLimit = 0x2D;
            game->slowDelayMin = 0x1E;
            game->slowDelayMax = 0x46;
            break;
        case MAP_TEETERING_TURTLE_TROUBLE_2:
            game->spinDecay = 0.8f;
            game->timeLimit = 0x2D;
            game->slowDelayMin = 0x14;
            game->slowDelayMax = 0x46;
            break;
        case MAP_TEETERING_TURTLE_TROUBLE_3:
            game->spinDecay = 1.0f;
            game->timeLimit = 0x3C;
            game->slowDelayMin = 0x14;
            game->slowDelayMax = 0x46;
            break;
        case MAP_TEETERING_TURTLE_TROUBLE_4:
            game->spinDecay = 1.5f;
            game->timeLimit = 0x3C;
            game->slowDelayMin = 0x14;
            game->slowDelayMax = 0x46;
            break;
        }
        func_bonus_80028648(game);
    }
    if (gCurrentActorPointer->state == TARGET_TURTLE_PLAYING) {
        gCurrentActorPointer->isPlaying = 1;
    } else {
        gCurrentActorPointer->isPlaying = 0;
    }
    if (bonusExt->phase > 0) {
        bonusExt->aimSlot = 0;
        if (gCurrentActorPointer->state == TARGET_TURTLE_PLAYING && (D_global_asm_807FD610[0].stickAbsX >= 0x1F || D_global_asm_807FD610[0].stickAbsY >= 0x1F)) {
            if (D_global_asm_807FD610[0].stickY > 0) {
                if (D_global_asm_807FD610[0].stickX < -0x28) {
                    bonusExt->aimSlot = 1;
                } else if (D_global_asm_807FD610[0].stickX >= 0x29) {
                    bonusExt->aimSlot = 3;
                } else {
                    bonusExt->aimSlot = 2;
                }
            } else if (D_global_asm_807FD610[0].stickX < -0x28) {
                bonusExt->aimSlot = 4;
            } else if (D_global_asm_807FD610[0].stickX >= 0x29) {
                bonusExt->aimSlot = 5;
            } else {
                bonusExt->aimSlot = 6;
            }
        }
        p = *D_global_asm_807F5FD4 + bonusExt->aimSlot;
        y = p->y;
        z = p->z;
        if (bonusExt->aimSlot != 0) {
            y += 27.0f;
            z -= 8.0f;
        }
        switch (func_bonus_80027548(p->x, y, z)) {
        case BONUS_FIRE_PRESSED:
            if (bonusExt->aimSlot) {
                Actor *snakeActor = game->snakes[bonusExt->aimSlot - 1];
                TurtleTroubleSnake *snake = snakeActor->customState;
                if (snake->hitTimer == 0) {
                    snake->hitTimer = 6;
                }
            }
            break;
        case BONUS_FIRE_OUT_OF_AMMO:
            bonusExt->reloadTextAlpha = 0xFF;
            playSound(0x3BC, 0x7FFF, 63.0f, 1.0f, 0, 0);
            break;
        }
        switch (gCurrentActorPointer->state) {
        case TARGET_TURTLE_PLAYING:
            if (gCurrentActorPointer->parentActor->state == COUNTDOWN_EXPIRED) {
                gCurrentActorPointer->state = TARGET_TURTLE_TIME_UP;
            }
            if (gCurrentActorPointer->parentActor->state == COUNTDOWN_TEN_SECONDS_LEFT && gCurrentActorPointer->parentActor->subState != COUNTDOWN_RUN_WARNED) {
                gCurrentActorPointer->state = TARGET_TURTLE_TIME_WARNING;
            }
            break;
        case TARGET_TURTLE_TURTLE_FELL:
            func_bonus_800265C0(0, 1);
            playCutscene(0, 1, 0x11);
            gCurrentActorPointer->state = TARGET_TURTLE_ENDED;
            gCurrentActorPointer->subState = 0;
            break;
        case TARGET_TURTLE_TIME_WARNING:
            bonusExt->bannerTextAlpha = 0xFF;
            gCurrentActorPointer->state = TARGET_TURTLE_PLAYING;
            break;
        case TARGET_TURTLE_TIME_UP:
            func_bonus_800264E0(0, 0);
            playCutscene(0, 1, 0x11);
            gCurrentActorPointer->state = TARGET_TURTLE_ENDED;
            gCurrentActorPointer->subState = 1;
            break;
        }
    } else {
        switch (bonusExt->phase) {
        case -2:
            if (is_cutscene_active != GAME_MODE_CAM_PATH) {
                bonusExt->phase++;
                hudSpawnCountdownTimer(0xDC, 0x2A, game->timeLimit);
                loadText(gCurrentActorPointer, 0, 2);
            }
            break;
        case -1:
            if (!(gCurrentActorPointer->flags & 0x2000000)) {
                bonusExt->phase = 1;
                hudCountdownTimerStart(gCurrentActorPointer->parentActor);
                func_bonus_8002733C(bonusExt);
                playSong(8, 1.0f);
            }
            break;
        }
    }
    if (bonusExt->phase >= -1) {
        addActorToTextOverlayRenderArray(func_bonus_80026CF0, gCurrentActorPointer, 3);
    }
    renderActor(gCurrentActorPointer, 0);
}
void bonusTargetUpdate(void);
void func_bonus_80028648(TurtleTroubleGameState *game);
void func_bonus_8002881C(void);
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
