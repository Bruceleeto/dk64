// textBoxUpdateRows: C from the decomp_dk64 repo (its src/global/A8400_text_box.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_textBoxUpdateRows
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





void textBoxUpdateRows(Actor *actor) {
    ResQueueActorState *state;
    ResRow *row;
    ResRow *cur;
    u8 stop;
    u8 pad[0x90];
    f32 rowY;
    f32 rowHeight;
    f32 amp;
    s16 mode;
    u8 isLast;
    s32 i;

    state = actor->customState;
    row = state->rows;
    stop = 0;
    amp = (1.0f - state->openProgress) * 1.47058823529411775;
    if (amp > 1.0f) {
        amp = 1.0f;
    }
    state->waveAmp = amp;
    mathAddWaveOffset(&actor->x, &actor->y, state->openProgress, amp, state);
    state->box[0] = actor->x - (state->openProgress * 136.8f) * 0.5;
    state->box[1] = actor->y - (state->openProgress * 79.799995f) * 0.5;
    state->box[2] = actor->x + (state->openProgress * 136.8f) * 0.5;
    state->box[3] = actor->y + (state->openProgress * 79.799995f) * 0.5;
    state->box[0] = MAX(state->box[0], character_change_array->rect[0]);
    state->box[1] = MAX(state->box[1], character_change_array->rect[1]);
    state->box[2] = MIN(state->box[2], character_change_array->rect[2]);
    state->box[3] = MIN(state->box[3], character_change_array->rect[3]);
    rowY = state->scrollY;
    i = 0;
    while ((state->rowState >= i) && (row != NULL) && (stop == 0)) {
        isLast = (i == state->rowState);
        rowHeight = row->height;
        if ((rowY + rowHeight > 73.79999542236328) && (actor->state == TEXT_BOX_PRINT)) {
            actor->state = TEXT_BOX_SCROLL;
            state->scrollLeft = rowY + rowHeight - 73.79999542236328;
            stop = 1;
        } else if ((rowY + rowHeight < 0.0f) && (actor->state == TEXT_BOX_SCROLL)) {
            state->scrollY += rowHeight;
            state->rows = row->next;
            state->rowState--;
            i--;
            rowY += rowHeight;
            cur = row;
            row = row->next;
            resNodeFree(cur);
        } else {
            textBoxRowUpdateGlyphs(rowY, actor, state, row, isLast, &stop);
            if (stop == 0) {
                row = row->next;
                rowY += rowHeight;
            }
        }
        i++;
    }
    mode = actor->state;
    switch (mode) {
        case TEXT_BOX_ROW_HOLD:
            if (state->holdTimer != 0) {
                state->holdTimer--;
                mode = actor->state; // ORIG: the target reloads actor->state in this arm only (lbu v0,340(s3) at +0x350, after the holdTimer sb at +0x348); the else arm uses the stored 1 (andi at +0x33c)
            } else {
                mode = actor->state = TEXT_BOX_PRINT;
            }
            break;
    }
    if ((mode == TEXT_BOX_PRINT) && (row == NULL)) {
        resQueueProcessNext(actor, state->key);
    }
}


extern s16 D_global_asm_80744490;
#define CLAMP_TO_BOUNDS(x, l, h) ((x) < (l) ? (l) : ((h) < (x) ? (h) : (x)))
void textBoxUpdatePosition(Actor *actor, ResQueueActorState *state, f32 step);
void renderCalcChainCenterOffset(ResQueueActorState *state);


extern Actor *gCurrentActorPointer;

extern u16 newly_pressed_input_copy;
void textBoxUpdate(void);

#endif
