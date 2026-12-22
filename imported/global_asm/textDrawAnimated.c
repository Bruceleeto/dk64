// textDrawAnimated: C from the decomp_dk64 repo (its src/global/1025E0_gfx_resource.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_textDrawAnimated
#include "common.h"
#include "actor.h"
#include "text.h"
#include "proto/boot/3630_string.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/1025E0_gfx_resource.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/CEAE0_player_update.h"

extern Actor *gCurrentActorPointer;

extern Actor *gLastSpawnedActor;

extern Actor *gCurrentPlayer;

extern Actor *gPlayerPointer;

extern u8 cc_number_of_players;

extern u8 cc_player_index;

extern s32 current_map;

extern u8 D_global_asm_8076A0AB;

extern u8 D_global_asm_8076A0B1;

extern s16 D_global_asm_80744490;

extern s16 D_global_asm_80744494;

extern u8 D_global_asm_807444FC;
extern TextObject *gGfxResourceList;
extern s16 gGfxResourceNextId;
extern f32 D_80754AD8[2];
extern s32 D_80754AE0[4];
void textDrawStringCentered(Gfx *glist, s16 font, u8 *str, s16 y, u8 flags);
void textDrawStringLeftAligned(Gfx *glist, s16 font, u8 *str, s16 y);
void gfxResourceListReset(void);
TextObject *gfxResourceFindById(s16 resourceId);
TextObjectElem *gfxResourceCopyEntry(TextObjectElem *dst, s16 resourceId, s16 entryIndex);
f32 gfxResourceGetTimer(s16 resourceId);
void gfxResourceSetTimer(s16 resourceId, f32 timer);
void gfxResourceFree(s16 resourceId);


extern u8 gHiResScale;
s16 gfxResourceCreate(s16 font, void *str, u8 mode, f32 posX, f32 posY, f32 posZ);
void gfxResourceSetString(s16 resourceId, void *str);
void mathRadianEaseToward(f32 *pAngle, f32 *pTarget);


extern TextFontInfo D_global_asm_80754A34[];


Gfx *textDrawAnimated(Gfx *glist, s16 resourceId, s32 animMode, f32 baseX, f32 baseY, f32 baseZ, f32 scale) {
    TextObject *node;
    f32 phase;
    f32 curX;
    f32 centeredX;
    f32 waveRadius;
    s16 charIndex;
    s16 strPos;
    s32 interpolatePos;
    f32 phaseStep;
    s32 interpolateScale;
    u8 ch;

    strPos = 0;
    curX = baseX;
    node = gfxResourceFindById(resourceId);
    charIndex = 0;
    centeredX = (D_global_asm_80744490 - getCenterOfString(node->font, node->text) * scale) / 2 + -3;
    waveRadius = D_global_asm_80744490 >> 3;
    phase = node->phase;
    phaseStep = 6.2831855f / node->count;
    interpolatePos = 1;
    interpolateScale = 1;
    while ((ch = node->text[strPos++])) {
        if (ch != ' ') {
            u8 glyphAdv;
            u8 halfAdv;

            glyphAdv = textGetCharAdvance(node->font, ch) * scale;
            halfAdv = glyphAdv / 2;
            switch (animMode) {
                case TEXT_ANIM_HUD_LABEL:
                    node->elems[charIndex].targetX = (halfAdv + curX) * 4.0f;
                    node->elems[charIndex].targetY = baseY * 4.0f;
                    curX += glyphAdv;
                    node->elems[charIndex].targetScale = sinApprox(node->timer) * 0.5 + scale;
                    if (node->timer > 0.0f) {
                        node->timer -= 0.1;
                    } else {
                        node->timer = 0.0f;
                    }
                    break;
                case TEXT_ANIM_SWING:
                    interpolatePos = 0;
                    interpolateScale = 0;
                    node->elems[charIndex].x = (curX + 20.0f) * 4.0f;
                    node->elems[charIndex].y = baseY * 4.0f;
                    curX += 28.0f;
                    node->elems[charIndex].rotZ = sinApprox(node->timer) * 0.35;
                    node->elems[charIndex].scale = 1.5f;
                    break;
                case TEXT_ANIM_SHIMMER:
                    interpolatePos = 0;
                    interpolateScale = 0;
                    node->elems[charIndex].x = (halfAdv + centeredX) * 4.0f;
                    node->elems[charIndex].y = baseY * 4.0f;
                    centeredX += glyphAdv;
                    node->elems[charIndex].rotZ = 0.0f;
                    node->elems[charIndex].scale = sinApprox(phase) * 0.05 + 1.0;
                    phase += phaseStep;
                    node->phase += 0.1;
                    break;
                case TEXT_ANIM_CENTERED:
                    node->elems[charIndex].targetX = (halfAdv + centeredX) * 4.0f;
                    node->elems[charIndex].targetY = baseY * 4.0f;
                    centeredX += glyphAdv;
                    node->elems[charIndex].targetScale = 1.0f;
                    break;
                case TEXT_ANIM_SCATTER_PULSE:
                    node->elems[charIndex].targetX = (halfAdv + centeredX) * 4.0f;
                    node->elems[charIndex].targetY = baseY * 4.0f;
                    centeredX += glyphAdv;
                    node->elems[charIndex].targetRotZ = 0.0f;
                    node->elems[charIndex].targetScale = sinApprox(phase) * 0.3 + 1.2;
                    phase += phaseStep;
                    node->phase += 0.04;
                    break;
                case TEXT_ANIM_ARC:
                    phase -= halfAdv * 0.013f;
                    node->elems[charIndex].targetX = (sinApprox(phase) * waveRadius + curX) * 4.0f;
                    node->elems[charIndex].targetY = (cosApprox(phase) * waveRadius + baseY) * 4.0f;
                    node->elems[charIndex].targetRotZ = 3.1415927f - phase;
                    phase -= glyphAdv * 0.013f;
                    break;
                case TEXT_ANIM_WAVE:
                    node->elems[charIndex].targetX = (halfAdv + centeredX) * 4.0f;
                    node->elems[charIndex].targetY = (sinApprox(phase * 2) * 5.0 + baseY) * 4.0;
                    centeredX += glyphAdv;
                    phase += phaseStep;
                    node->elems[charIndex].rotZ = sinApprox(phase * 2) * 0.5;
                    node->phase -= 0.01;
                    node->elems[charIndex].targetScale = scale;
                    break;
                case TEXT_ANIM_WORLD:
                    node->elems[charIndex].targetX = curX - halfAdv * 4;
                    node->elems[charIndex].targetY = baseY;
                    node->elems[charIndex].targetZ = baseZ;
                    curX -= glyphAdv * 4;
                    phase += phaseStep;
                    node->elems[charIndex].targetScale = sinApprox(phase) * (0.2 * scale) + scale;
                    node->elems[charIndex].targetRotZ = 3.1415927f;
                    node->phase -= 0.08;
                    break;
                case TEXT_ANIM_WORLD_DEPTH:
                    node->elems[charIndex].targetX = curX;
                    node->elems[charIndex].targetY = baseY;
                    node->elems[charIndex].targetZ = glyphAdv + baseZ;
                    baseZ += glyphAdv * 4;
                    phase += phaseStep;
                    node->elems[charIndex].targetScale = sinApprox(phase) * (0.2 * scale) + scale;
                    node->elems[charIndex].targetRotX = 1.5707964f;
                    node->elems[charIndex].targetRotY = -1.5707964f;
                    node->elems[charIndex].targetRotZ = 0.0f;
                    node->phase -= 0.08;
                    break;
            }
            if (interpolatePos != 0) {
                node->elems[charIndex].x = node->elems[charIndex].x + (node->elems[charIndex].targetX - node->elems[charIndex].x) * node->easeRate;
                node->elems[charIndex].y = node->elems[charIndex].y + (node->elems[charIndex].targetY - node->elems[charIndex].y) * node->easeRate;
                node->elems[charIndex].z = node->elems[charIndex].z + (node->elems[charIndex].targetZ - node->elems[charIndex].z) * node->easeRate;
                mathRadianEaseToward(&node->elems[charIndex].rotX, &node->elems[charIndex].targetRotX);
                mathRadianEaseToward(&node->elems[charIndex].rotY, &node->elems[charIndex].targetRotY);
                mathRadianEaseToward(&node->elems[charIndex].rotZ, &node->elems[charIndex].targetRotZ);
            }
            if (interpolateScale != 0) {
                node->elems[charIndex].scale = node->elems[charIndex].scale + (node->elems[charIndex].targetScale - node->elems[charIndex].scale) * node->easeRate;
            }
            charIndex += 1;
        } else {
            switch (animMode) {
                case TEXT_ANIM_ARC:
                    phase -= D_global_asm_80754A34[node->font].spaceWidth * 0.013f;
                    break;
                case TEXT_ANIM_WAVE:
                case TEXT_ANIM_SCATTER_PULSE:
                case TEXT_ANIM_CENTERED:
                case TEXT_ANIM_SHIMMER:
                case TEXT_ANIM_HUD_LABEL:
                    centeredX += D_global_asm_80754A34[node->font].spaceWidth;
                    break;
                case TEXT_ANIM_SWING:
                    curX += 32.0f;
                    break;
                case TEXT_ANIM_WORLD_DEPTH:
                    baseZ += D_global_asm_80754A34[node->font].spaceWidth;
                    break;
                default:
                    curX += D_global_asm_80754A34[node->font].spaceWidth;
                    break;
            }
            phase -= D_global_asm_80754A34[node->font].spaceWidth * 0.019;
        }
        if (phase < 0.0f) {
            phase += 6.2831855f;
        }
    }
    gDPPipeSync(glist++);
    gDPSetRenderMode(glist++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    switch (animMode) {
        case TEXT_ANIM_WORLD:
        case TEXT_ANIM_WORLD_DEPTH:
            return textObjectDrawRotated(glist, node);
        case 0xFF:
            node->phase += 0.04;
            return textObjectDrawRotated(glist, node);
        case TEXT_ANIM_HUD_LABEL:
            if (hudCanRender() == 0) {
                return glist;
            }
            break;
        case TEXT_ANIM_ARC:
            node->phase += 0.02;
            break;
    }
    node->phase += 0.04;
    return textObjectDrawFlat(glist, node);
}

#endif
