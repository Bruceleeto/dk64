// textBoxRowUpdateIcon: C from the decomp_dk64 repo (its src/global/A8400_text_box.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_textBoxRowUpdateIcon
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


void textBoxRowUpdateIcon(ResGlyph *glyph, ResRow *row, ResQueueActorState *state) {
    ResGlyphCell *cell = &glyph->cell;
    f32 halfW = glyph->width * 0.5f;
    f32 x = glyph->x;
    f32 y = glyph->y;

    if (cell->effect == NULL) {
        effectSetDuration(-1);
        effectSetDepth(0);
        effectSetScreenSpace();
        effectSetFrameDelay(2);
        effectSetBounds(state->box[0], state->box[1], state->box[2], state->box[3]);
        cell->effect = drawSpriteAtPosition(D_global_asm_80755390[cell->effectId], 1.0f, state->box[0], state->box[1], 1);
        if (cell->flip != 0) {
            cell->effect->scaleX *= -1.0f;
        }
    }
    x += halfW;
    cell->effect->x = ((f64) state->box[0] + x) * 4.0;
    cell->effect->y = ((f64) state->box[1] + (y + row->height * 0.5f)) * 4.0;
    cell->effect->alpha = glyph->alpha;
    cell->effect->minX = state->box[0];
    cell->effect->minY = state->box[1];
    cell->effect->maxX = state->box[2];
    cell->effect->maxY = state->box[3];
}
void textBoxRowUpdateGlyphs(f32 y, Actor *actor, ResQueueActorState *state, ResRow *row, u8 isLast, u8 *stop);
void textBoxUpdateRows(Actor *actor);


extern s16 D_global_asm_80744490;
#define CLAMP_TO_BOUNDS(x, l, h) ((x) < (l) ? (l) : ((h) < (x) ? (h) : (x)))
void textBoxUpdatePosition(Actor *actor, ResQueueActorState *state, f32 step);
void renderCalcChainCenterOffset(ResQueueActorState *state);


extern Actor *gCurrentActorPointer;

extern u16 newly_pressed_input_copy;
void textBoxUpdate(void);

#endif
