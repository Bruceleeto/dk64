// printStyledText: C from the decomp_dk64 repo (its src/global/100180_text_font.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_printStyledText
#include "common.h"
#include "actor.h"
#include "text.h"
#include "proto/boot/3630_string.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/15050_heap.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/6AD90_collision.h"

typedef struct TextGlyph {
    s16 texX;
    u8 width;
    u8 pad3;
} TextGlyph;


typedef struct { u8 b[0x39]; } FcDStr39;

typedef struct { u8 b[0x30]; } FcDStr30;

typedef struct { u8 b[0x3A]; } FcDStr3A;
extern u8 D_80754290[4];
extern u8 D_80754294[16];
extern u8 D_807542A4[4];
extern u8 D_807542A8[12];
extern u8 D_807542B4[4];
extern u8 D_807542B8[4];
extern u8 D_807542BC[4];
extern TextGlyph D_807542C0[94];
extern TextGlyph D_80754438[97];
extern TextGlyph D_807545BC[12];
extern TextGlyph D_807545EC[57];
extern TextGlyph D_807546D0[96];
extern TextGlyph D_80754850[48];
extern TextGlyph D_80754910[59];
extern u8 *D_global_asm_807549FC[7];
extern TextGlyph *D_global_asm_80754A18[7];
extern TextFontInfo D_global_asm_80754A34[8];
extern FcDStr39 D_global_asm_80754A64;
extern FcDStr30 D_global_asm_80754AA0;
void func_806FB480(void);
void textBlitNoop100180(void);
u8 *textBlitGlyph(u8 width, u8 *dst, void *sheet, s16 texX, u8 row, u8 *phase, u8 pitch);


extern u8 **D_global_asm_807FD7F0;
void textBlitString(u8 *dst, u8 pitch, u8 *str);
void textBlitDash(u8 *dst);
extern const FcDStr3A D_global_asm_8075DC20;
s32 textMapCharToGlyph(s16 font, u8 *ch);


extern u8 *gTextFontSheetAges;
void textFontInitTables(void);
void *textFontLoadSheet(s16 sheet);
void textFontAgeSheets(void);
s32 getCenterOfString(s16 font, const u8 *str);
s16 textCountNonSpace(const u8 *str);
Gfx *textLoadFontSheetGfx(Gfx *dl, u8 font, s16 line);


extern Mtx D_20000C0;

extern Mtx D_2000180;


Gfx *printStyledText(Gfx *dl, s16 font, s16 x, s16 y, const u8 *str, u8 flags) {
    u8 line;
    u8 idx;
    u8 ch;
    s16 startX;
    const u8 *strStart;
    s32 i;
    Vtx *vp;
    s32 len;
    Vtx *batch;
    s8 leftPad;
    u8 center;
    u8 started;
    s32 count;

    idx = 0;
    startX = x;
    count = 0;
    center = 0;
    strStart = str;
    len = textCountNonSpace(str);
    if (len == 0) {
        return dl;
    }
    vp = malloc(len << 6);
    heapFreeDeferred(vp);
    batch = vp;
    if (flags & 0x80) {
        flags &= ~0x80;
        x = x - getCenterOfString(font, str) * 2;
        startX = x;
    }
    if (font & 0x80) {
        font ^= 0x80;
        center = 1;
    }
    gDPSetTextureFilter(dl++, G_TF_BILERP);
    if (!(flags & 4)) {
        gSPMatrix(dl++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    }
    if (flags & 0x12) {
        gDPPipeSync(dl++);
        gDPSetCombineMode(dl++, G_CC_MODULATERGBA, G_CC_MODULATERGBA);
    }
    if (flags & 0x20) {
        gDPPipeSync(dl++);
        gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA_PRIM2);
    }
    if (flags & 1) {
        gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    }
    dl = gfxInit2DDisplayList(dl);
    for (line = 1; line < D_global_asm_80754A34[font].lineCount + 1; line++) {
        gDPPipeSync(dl++);
        started = 0;
        ch = *str++;
        if (ch) {
            do {
                if (ch != ' ') {
                    s8 yoff;
                    s16 w4;
                    s16 h4;
                    s16 gx;
                    s16 w;
                    s16 h;

                    yoff = textMapCharToGlyph(font, &ch) * 4;
                    w4 = D_global_asm_80754A18[font][ch].width * 4;
                    h4 = D_global_asm_80754A34[font].height * 4;
                    gx = D_global_asm_80754A18[font][ch].texX;
                    w = D_global_asm_80754A18[font][ch].width;
                    h = D_global_asm_80754A34[font].height;
                    if (center) {
                        leftPad = ((D_global_asm_80754A34[font].fixedWidth * 4 - w4) / 2 < 0) ? 0 : (D_global_asm_80754A34[font].fixedWidth * 4 - w4) / 2;
                        x += leftPad;
                    }
                    if (ch >= D_global_asm_807549FC[font][line - 1] && ch < D_global_asm_807549FC[font][line]) {
                        if (started == 0) {
                            dl = textLoadFontSheetGfx(dl, font, line);
                            started = 1;
                        }
                        vp->v.ob[0] = x;
                        vp->v.ob[1] = yoff + y + h4 - 1;
                        vp->v.ob[2] = -5;
                        vp->v.tc[0] = gx << 6; vp->v.tc[1] = h << 6; // LAYOUT: one line lets as1 store tc[1] before tc[0]
                        vp++;
                        vp->v.ob[0] = x + w4 - 1;
                        vp->v.ob[1] = yoff + y + h4 - 1;
                        vp->v.ob[2] = -5;
                        vp->v.tc[0] = (gx + w) << 6;
                        vp->v.tc[1] = h << 6;
                        vp++;
                        vp->v.ob[0] = x + w4 - 1;
                        vp->v.ob[1] = yoff + y;
                        vp->v.ob[2] = -5;
                        vp->v.tc[0] = (gx + w) << 6;
                        vp->v.tc[1] = 0;
                        vp++;
                        vp->v.ob[1] = yoff + y;
                        vp->v.ob[0] = x;
                        vp->v.ob[2] = -5;
                        vp->v.tc[0] = gx << 6;
                        vp->v.tc[1] = 0;
                        vp++;
                        if (flags & 0x32) {
                            vtxSetQuadGradientColors(vp - 4, idx, flags);
                        }
                        count += 4;
                        if (count >= 0x20) {
                            gSPVertex(dl++, osVirtualToPhysical(batch), 0x20, 0);
                            i = count /= 4; // FAKE: dead store to count (reset to 0 below) keeps the quad counter's divide in the target registers
                            while (i-- > 0) {
                                gSP1Quadrangle(dl++, i * 4, i * 4 + 1, i * 4 + 2, i * 4 + 3, 0);
                            }
                            count = 0;
                            batch = vp;
                        }
                    }
                    if (center) {
                        x += (w4 < D_global_asm_80754A34[font].fixedWidth * 4) ? w4 : D_global_asm_80754A34[font].fixedWidth * 4;
                        if (w4 < D_global_asm_80754A34[font].fixedWidth * 4) {
                            x += D_global_asm_80754A34[font].fixedWidth * 4 - leftPad - w4;
                        }
                    } else {
                        x += (D_global_asm_80754A18[font][ch].width + D_global_asm_80754A34[font].spacing) * 4;
                    }
                } else if (center) {
                    x += D_global_asm_80754A34[font].fixedWidth * 4;
                } else {
                    x += D_global_asm_80754A34[font].spaceWidth * 4;
                }
                idx++;
                ch = *str++;
            } while (ch);
            idx = 0;
        }
        x = startX;
        if (count != 0) {
            gSPVertex(dl++, osVirtualToPhysical(batch), count, 0);
            batch = vp;
            i = count /= 4; // FAKE: dead store to count (reset to 0 below) keeps the quad counter's divide in the target registers
            while (i-- > 0) {
                gSP1Quadrangle(dl++, i * 4, i * 4 + 1, i * 4 + 2, i * 4 + 3, 0);
            }
            count = 0;
        }
        str = strStart;
    }
    gDPPipeSync(dl++);
    return dl;
}


extern Mtx D_2000000;

extern Mtx D_2000080;


extern Mtx D_2000200[];
Gfx *textObjectDrawFlat(Gfx *dl, TextObject *textObj);
Gfx *textObjectDrawRotated(Gfx *dl, TextObject *textObj);
Gfx *textDrawString(Gfx *dl, u8 font, s16 x, s16 y, const u8 *str);
s16 textGetCharAdvance(s16 font, u8 ch);
u8 textGetFontHeight(s16 font);

#endif
