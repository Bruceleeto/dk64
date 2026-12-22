// actorNodeRingUpdate: C from the decomp_dk64 repo (its src/global/C1E70_rings.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
// N64 NON_MATCHING link (tools/nm_link.py): .data at D_global_asm_807506A4
#ifndef NMOFF_actorNodeRingUpdate
#include "common.h"
#include "actor.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/166A0_random.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2C910.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/C1E70_rings.h"

enum RingNodeState {
    RING_NODE_IDLE = 0,
    RING_NODE_INTRO = 1,
    RING_NODE_INTRO_WAIT = 2,
    RING_NODE_QUAKE = 3
};


enum RingCutsceneStep {
    RING_CUTSCENE_SPARKLE = 0,
    RING_CUTSCENE_CUE = 1,
    RING_CUTSCENE_FADE = 2
};


enum RingActorState {
    RING_ACTOR_IDLE = 0,
    RING_ACTOR_ACTIVATE = 1,
    RING_ACTOR_AWAIT_PLAYER = 2,
    RING_ACTOR_CUTSCENE = 3,
    RING_ACTOR_FINISH = 4,
    RING_ACTOR_AWAIT_TURN = 5
};


extern Actor *gCurrentActorPointer;

extern Actor *gPlayerPointer;


extern Actor *gLastSpawnedActor;

extern s16 D_global_asm_80744710[];
extern s8 D_global_asm_80750660;
extern s16 sRingExits[16];
extern s16 sRingNodeScripts[16];
extern s8 sRingNextReady;

// index of the ring whose cutscene actorNodeRingSpawnRings started (csCmdSetFlag1C1Or1C2 in 478F0 tests it)
extern s8 gActiveRingIdx;


// customState of the ring actors (type 0xCD) spawned by actorNodeRingSpawnRings
typedef struct RingState {
    /* 0x00 */ s16 timer;
    /* 0x02 */ s8 ringIdx;
    /* 0x04 */ Actor *node;
} RingState;


// second component of the ring node actor: the model actor spawned in actorNodeRingUpdate
typedef struct RingNodeModel {
    /* 0x00 */ Actor *modelActor;
} RingNodeModel;


typedef struct RingNodeActor {
    /* 0x000 */ Actor base;
    /* 0x178 */ RingNodeModel *model;
} RingNodeActor;
void actorNodeRingSpawnRings(void);


// buttons newly pressed this frame, latched by event 0x1C of actorCutsceneDispatchEvents (8F4B0.c copies newly_pressed_input[0])
// and cleared by actorNodeRingUpdate every frame
extern u16 D_global_asm_8076A0A6;

// squared xz distance from the ring node to the player; actorRingUpdate starts a waiting ring under 400 units
extern f32 D_807FC8D4;


void actorNodeRingUpdate(void) {
    // bit indices of the N64 button mask: C-up, D-down, C-left, D-right, C-down, D-up, C-right, D-left;
    // entering the whole sequence sets flags 0x28 and 0x26
    static s8 sButtonSequence[] = { 3, 10, 1, 8, 2, 11, 0, 9, -1, 0, 0, 0 };
    static s8 sButtonSequencePos = 0;
    RingNodeModel *nodeModel = ((RingNodeActor *)gCurrentActorPointer)->model;
    f32 dx;
    f32 dz;
    u8 shakeMagnitude;
    u16 shakeDuration;
    s16 buttons = D_global_asm_8076A0A6;
    s16 button;

    if (!(gCurrentActorPointer->flags & 0x10)) {
        if (areAllKeysTurnedIn() != 0) {
            gCurrentActorPointer->state = 0x40;
            return;
        }
        gCurrentActorPointer->drawDistance = 0x7D0;
        gCurrentActorPointer->flags |= 0x400;
        buttons = 0;
        sButtonSequencePos = 0;
        spawnActor(0x73, 0xC4);
        moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentActorPointer, gCurrentActorPointer->sub4->scaleY);
        gLastSpawnedActor->renderFlags |= 0x20;
        gLastSpawnedActor->flags |= 0x400;
        gLastSpawnedActor->drawDistance = 0x7D0;
        nodeModel->modelActor = gLastSpawnedActor;
        D_807FC8D4 = 1000.0f;
        actorNodeRingSpawnRings();
        gCurrentActorPointer->state = RING_NODE_IDLE;
        if (D_global_asm_80750660 != 0) {
            D_global_asm_80750660 = 0;
        }
        if (isFlagSet(0x1BB, 0) == 0) {
            gCurrentActorPointer->state = RING_NODE_INTRO;
        }
    }
    // index of the lowest pressed button, -1 when none
    button = -1;
    if (buttons != 0) {
        button = 0;
        while (!(buttons & 1)) {
            buttons >>= 1;
            button++;
        }
    }
    dx = gCurrentActorPointer->x - gPlayerPointer->x;
    dz = gCurrentActorPointer->z - gPlayerPointer->z;
    shakeDuration = 0;
    D_807FC8D4 = dx * dx + dz * dz;
    switch (gCurrentActorPointer->state) {
        case RING_NODE_INTRO:
            playActorAnimation(gCurrentActorPointer, 0x2EF);
            gCurrentActorPointer->state = RING_NODE_INTRO_WAIT;
            playCutscene(gPlayerPointer, 2, 1);
            break;
        case RING_NODE_INTRO_WAIT:
            if (currentActorTestClearFlag() != 0) {
                playSong(0x7D, 1.0f);
                playActorAnimation(gCurrentActorPointer, 0x2F1);
                gCurrentActorPointer->state = RING_NODE_QUAKE;
                gCurrentActorPointer->subState = 0;
            }
            break;
        case RING_NODE_QUAKE:
            if (gCurrentActorPointer->subState & 1) {
                gCurrentActorPointer->subState++;
                shakeMagnitude = 0xF; shakeDuration = 0x28; // LAYOUT: one line keeps the sh of shakeDuration to sp+0x28 at 0x510 (split lines move it one slot later)
            }
            break;
    }
    if (camIsCutsceneActive() == 0) {
        if (gCurrentActorPointer->sub4->animId != 0x2F0) {
            playActorAnimation(gCurrentActorPointer, 0x2F0);
        }
    }
    if (shakeDuration) {
        camStartShake(D_global_asm_807F5D10, shakeMagnitude, shakeDuration);
    }
    if (button >= 0) {
        if (button == sButtonSequence[sButtonSequencePos]) {
            sButtonSequencePos++;
            if (sButtonSequence[sButtonSequencePos] == -1) {
                playSound(0x1DA, 0x7FFF, 63.0f, 1.0f, 5, 0);
                setFlag(0x28, 1, 1);
                setFlag(0x26, 1, 1);
                sButtonSequencePos = -1;
            }
        } else {
            sButtonSequencePos = 0;
        }
    }
    D_global_asm_8076A0A6 = 0;
    renderActor(gCurrentActorPointer, 0);
}


// per-ring cutscene model ids, copied whole to the stack before indexing
typedef struct RingModelIds {
    /* 0x00 */ s8 b[8];
} RingModelIds;
extern RingModelIds sRingCutsceneModelIds;

extern EffectGridAsset D_global_asm_80720A7C;
void actorRingUpdate(void);
s32 areAllKeysTurnedIn(void);

#endif
