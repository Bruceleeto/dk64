// textBoxRowUpdateGlyphs: C from the decomp_dk64 repo (its src/global/A8400_text_box.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_textBoxRowUpdateGlyphs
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


void textBoxRowUpdateGlyphs(f32 y, Actor *actor, ResQueueActorState *state, ResRow *row, u8 isLast, u8 *stop) {
    f32 x;
    s32 step;
    s32 i;
    u8 alpha;
    u8 fade;
    ResGlyph *glyph;

    glyph = row->glyphs;
    i = 0;
    x = ((f64) 136.8f - row->width) / 2.0;
    while (glyph != NULL && *stop == 0) {
        if (isLast && i == state->glyphCursor) {
            if (!(state->inputFlags & 4)) {
                *stop = 1;
            }
            if (actor->state == TEXT_BOX_PRINT) {
                if (i == 0 && glyph->fade == 0) {
                    textBoxRowStartHook(state->key, row->data);
                }
                fade = glyph->fade;
                if (fade != 0xFF) {
                    step = 0x96;
                    if (state->inputFlags & 2) {
                        step *= 0.5;
                    }
                    if (!(state->inputFlags & 4) && (step < (0xFF - glyph->fade))) { // FAKE: re-reads glyph->fade (here and in the += below) while fade holds it: one lbu at 0x157c kept in v1; reading fade here, or no fade local, changes regalloc (fdiff 1)
                        glyph->fade += step;
                    } else {
                        glyph->fade = 0xFF;
                        if (glyph->next != NULL) {
                            state->glyphCursor++;
                        } else {
                            state->glyphCursor = 0;
                            state->rowState++;
                            *stop = 1;
                            if (row->timer != 0) {
                                actor->state = TEXT_BOX_ROW_HOLD;
                                state->holdTimer = row->timer;
                            }
                        }
                    }
                }
            }
        }
        if (state->textAlpha < glyph->fade) {
            alpha = state->textAlpha;
        } else {
            alpha = glyph->fade;
        }
        glyph->x = x;
        glyph->y = y;
        glyph->alpha = alpha;
        if (row->kind & 2) {
            textBoxRowUpdateIcon(glyph, row, state);
        }
        x += glyph->width;
        glyph = glyph->next;
        i++;
    }
}
void textBoxUpdateRows(Actor *actor);


extern s16 D_global_asm_80744490;
#define CLAMP_TO_BOUNDS(x, l, h) ((x) < (l) ? (l) : ((h) < (x) ? (h) : (x)))
void textBoxUpdatePosition(Actor *actor, ResQueueActorState *state, f32 step);
void renderCalcChainCenterOffset(ResQueueActorState *state);


extern Actor *gCurrentActorPointer;

extern u16 newly_pressed_input_copy;
void textBoxUpdate(void);

#endif
