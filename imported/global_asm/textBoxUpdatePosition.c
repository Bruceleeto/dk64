// textBoxUpdatePosition: C from the decomp_dk64 repo (its src/global/A8400_text_box.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_textBoxUpdatePosition
#include "common.h"
#include "actor.h"
#include "resqueue.h"
#include "sched.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/A8400_text_box.h"
extern u8 sTextBoxStartAlpha;
void textBoxRowStartHook(Actor *key, void *data);


extern u8 D_global_asm_807444FC;
void textBoxRenderNode(Gfx **gdl, ResQueueActorState *state, ResRow *row, ResGlyph *glyph);
void renderAppendNodeChain(Gfx **gdl, ResQueueActorState *state, ResRow *row, u8 isLast, u8 *stop);
Gfx *renderTextureSprite(Gfx *dl, Mtx *mtx, u8 alpha, s32 frame);
void mathAddWaveOffset(f32 *x, f32 *y, f32 t, f32 amp, ResQueueActorState *state);
Gfx *textBoxRenderTail(Gfx *dl, ResQueueActorState *state, s32 frame);


extern PlayerStruct *character_change_array;

extern u8 cc_player_index;

extern Gfx D_1000118;

extern Mtx D_20000C0;
Gfx *textBoxRender(Gfx *gdl, Actor *actor);


extern EffectGridAsset *D_global_asm_80755390[];
void textBoxRowUpdateIcon(ResGlyph *glyph, ResRow *row, ResQueueActorState *state);
void textBoxRowUpdateGlyphs(f32 y, Actor *actor, ResQueueActorState *state, ResRow *row, u8 isLast, u8 *stop);
void textBoxUpdateRows(Actor *actor);


extern s16 D_global_asm_80744490;
#define CLAMP_TO_BOUNDS(x, l, h) ((x) < (l) ? (l) : ((h) < (x) ? (h) : (x)))

void textBoxUpdatePosition(Actor *actor, ResQueueActorState *state, f32 step) {
    f32 screenX, screenY;
    s32 nodeIndex;
    ScriptedActorState *script;
    s32 pad;
    f32 posX, posY, posZ;

    nodeIndex = 0;
    switch (state->key->actorType) {
    case ACTOR_BONUS_TARGET_GAME:
    case ACTOR_SNAKE_BONUS_BARREL_GUN:
    case ACTOR_BONUS_PERIL_PATH_PANIC_GAME:
    case ACTOR_BONUS_LIGHT_FLASH_GAME:
    case ACTOR_FLY_SWATTER:
    case ACTOR_BONUS_SPOT_LIGHT:
    case ACTOR_BONUS_REEL_GAME:
    case ACTOR_BONUS_CONTROLLER:
        state->anchorFixed = 1;
        state->anchorX = character_change_array[cc_player_index].rect[2];
        state->anchorY = character_change_array[cc_player_index].rect[3];
        break;
    case ACTOR_SCRIPTED:
        script = ((ScriptedActor *)state->key)->scriptState;
        nodeIndex = script->anchorNode;
        break;
    default:
        if (state->key->animState != NULL) {
            switch (controllerLookupModelAssetId(state->key)) {
            case MODEL_ASSET_CRANKY:
            case MODEL_ASSET_FUNKY:
            case 0x1D:
            case 0x1F:
            case 0x2E:
            case MODEL_ASSET_BANANA_FAIRY:
            case 0x45:
            case MODEL_ASSET_SPOTLIGHT_FOLLOWER:
            case 0x62:
                nodeIndex = 1;
                break;
            case MODEL_ASSET_CANDY:
            case 0x17:
            case 0x3E:
            case 0x56:
            case MODEL_ASSET_BANANA_SIGN:
                nodeIndex = 2;
                break;
            case 0x35:
                nodeIndex = 3;
                break;
            case MODEL_ASSET_DIDDY:
            case 0x2:
            case 0x3:
            case MODEL_ASSET_DONKEY:
            case 0x5:
            case MODEL_ASSET_LANKY:
            case 0x7:
            case 0x8:
            case 0xA:
            case 0xB:
            case MODEL_ASSET_CHUNKY:
            case 0xD:
            case 0xE:
            case 0xF:
            case 0x10:
                nodeIndex = 6;
                break;
            case MODEL_ASSET_ENGUARDE:
                nodeIndex = 9;
                break;
            }
        }
        break;
    }
    if ((state->key->animState == NULL) && (state->anchorFixed == 0)) {
        state->anchorFixed = 1;
        state->anchorX = character_change_array[cc_player_index].rect[0];
        state->anchorY = character_change_array[cc_player_index].rect[1];
    }
    if (state->anchorFixed == 0) {
        if (nodeIndex == 0) {
            posX = state->key->x;
            posY = state->key->y + 1.5 * state->key->eyeHeight;
            posZ = state->key->z;
        } else {
            getBonePosition(state->key, nodeIndex, &posX, &posY, &posZ);
        }
        if (camProjectToScreen(posX, posY, posZ, &screenX, &screenY, 0, 1.0f, cc_player_index) != 0) {
            screenX = state->anchorX;
            screenY = state->anchorY;
        }
        screenX = CLAMP_TO_BOUNDS(screenX, character_change_array[cc_player_index].rect[0] - 0x64, character_change_array[cc_player_index].rect[2] + 0x64);
        screenY = CLAMP_TO_BOUNDS(screenY, character_change_array[cc_player_index].rect[1] - 0x64, character_change_array[cc_player_index].rect[3] + 0x64);
        state->anchorX = screenX;
        state->anchorY = screenY;
    }
    screenX = state->anchorX;
    screenY = state->anchorY;
    if ((D_global_asm_80744490 * 0.5f) < screenX) {
        screenX -= 131.1999969482421875;
    } else {
        screenX += 131.1999969482421875;
    }
    if (screenY > 60.7999992370605469) {
        screenY -= 60.7999992370605469;
    }
    screenX = CLAMP_TO_BOUNDS(screenX, character_change_array[cc_player_index].rect[0] + 91.1999969482421875 + 5.0,
                              character_change_array[cc_player_index].rect[2] - 96.1999969482421875);
    screenY = CLAMP_TO_BOUNDS(screenY, character_change_array[cc_player_index].rect[1] + 60.7999992370605469 + 5.0,
                              character_change_array[cc_player_index].rect[3] - 65.7999992370605469);
    state->targetX = ((screenX - state->targetX) * step) + state->targetX;
    state->targetY = ((screenY - state->targetY) * step) + state->targetY;
    actor->x = (((state->targetX - state->anchorX) * state->openProgress) + state->anchorX);
    actor->y = (((state->targetY - state->anchorY) * state->openProgress) + state->anchorY);
}
void renderCalcChainCenterOffset(ResQueueActorState *state);


extern Actor *gCurrentActorPointer;

extern u16 newly_pressed_input_copy;
void textBoxUpdate(void);

#endif
