// textBoxRenderNode: C from the decomp_dk64 repo (its src/global/A8400_text_box.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_textBoxRenderNode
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



void textBoxRenderNode(Gfx **gdl, ResQueueActorState *state, ResRow *row, ResGlyph *glyph) {
    Gfx *dl = *gdl;
    u8 str[2] = "";
    f32 mtx[4][4];
    f32 tmp[4][4];
    f32 angle;
    f32 halfW;
    f32 halfH;
    ResGlyphText *text;
    f32 scale;
    s32 pad;

    text = &glyph->text;
    guMtxIdentF(mtx);
    if ((text->attr != 0) && (glyph->fade != 0)) {
        halfW = glyph->width * 0.5f * 4.0f;
        halfH = row->height * 0.5f * 4.0f;
        guTranslateF(tmp, -halfW, -halfH, 0.0f);
        guMtxCatF(mtx, tmp, mtx);
        text->animPhase += 0.418879032135009766;
        if ((text->attr & 8) != 0) {
            angle = text->animPhase * 0.5;
            if (angle <= 6.2831855f) {
                guRotateF(tmp, angle * 57.295776f, 0.0f, 0.0f, 1.0f);
                guMtxCatF(mtx, tmp, mtx);
            }
        }
        if ((text->attr & 4) != 0) {
            angle = text->animPhase;
            if (angle <= 6.2831855f) {
                scale = sinApprox(angle - 1.5707964f) + 1.0f;
                scale = 0.25f * scale + 1.0f;
            } else {
                scale = 1.0f;
            }
            guScaleF(tmp, scale, scale, 1.0f);
            guMtxCatF(mtx, tmp, mtx);
        }
        if ((text->attr & 2) != 0) {
            f32 jitterX;
            f32 jitterY;
            jitterX = (4.0f * sinApprox(text->animPhase)) * ((20.0f - ((rand() >> 15) % 40)) / 20.0f);
            jitterY = (4.0f * sinApprox(text->animPhase)) * ((20.0f - ((rand() >> 15) % 40)) / 20.0f);
            guTranslateF(tmp, jitterX, jitterY, 0.0f);
            guMtxCatF(mtx, tmp, mtx);
        }
        guTranslateF(tmp, halfW, halfH, 0.0f);
        guMtxCatF(mtx, tmp, mtx);
    }
    guScaleF(tmp, 1.0, 1.0, 1.0);
    guMtxCatF(mtx, tmp, mtx);
    guTranslateF(tmp, ((f64) state->box[0] + glyph->x) * 4.0, ((f64) state->box[1] + glyph->y) * 4.0, 0.0f);
    guMtxCatF(mtx, tmp, mtx);
    guMtxF2L(mtx, (Mtx *) text->mtx[D_global_asm_807444FC]);
    gSPMatrix(dl++, text->mtx[D_global_asm_807444FC], G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0x28, 0x28, 0xFF, glyph->alpha);
    str[0] = text->code;
    *gdl = printStyledText(dl, TEXT_FONT_DIALOGUE, 0, 0, str, 0);
}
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
void textBoxUpdatePosition(Actor *actor, ResQueueActorState *state, f32 step);
void renderCalcChainCenterOffset(ResQueueActorState *state);


extern Actor *gCurrentActorPointer;

extern u16 newly_pressed_input_copy;
void textBoxUpdate(void);

#endif
