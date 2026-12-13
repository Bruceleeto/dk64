// textMapCharToGlyph: C from the decomp_dk64 repo (its src/global/100180_text_font.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_textMapCharToGlyph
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


s32 textMapCharToGlyph(s16 font, u8 *ch) {
    s8 yoff;
    FcDStr39 charsetA;
    FcDStr30 charsetB;
    FcDStr3A charsetC;

    yoff = 0;
    switch (font) {
    case 0:
        switch (*ch) {
        case '.':
        case 'g':
        case 'p':
        case 'q':
        case 0x80:
            yoff = 2;
            break;
        case 'a':
        case 'y':
            yoff = 1;
            break;
        }
        *ch -= 0x21;
        break;
    case TEXT_FONT_LABEL:
        charsetA = D_global_asm_80754A64;
        *ch = _strchr(charsetA.b, *ch) - charsetA.b;
        break;
    case TEXT_FONT_DIALOGUE:
        charsetB = D_global_asm_80754AA0;
        *ch = _strchr(charsetB.b, *ch) - charsetB.b;
        break;
    case TEXT_FONT_ARCADE:
        charsetC = D_global_asm_8075DC20;
        *ch = _strchr(charsetC.b, *ch) - charsetC.b;
        break;
    case TEXT_FONT_DIGITS:
    case 7: {
        u8 digits[] = "0123456789%/";

        *ch = _strchr(digits, *ch) - digits;
        break;
    }
    case TEXT_FONT_JETPAC:
        if (*ch == '@') {
            *ch = 0x60;
        } else {
            *ch -= 0x21;
        }
        break;
    case 5:
        *ch -= 0x21;
        break;
    }
    return yoff;
}


extern u8 *gTextFontSheetAges;
void textFontInitTables(void);
void *textFontLoadSheet(s16 sheet);
void textFontAgeSheets(void);
s32 getCenterOfString(s16 font, const u8 *str);
s16 textCountNonSpace(const u8 *str);
Gfx *textLoadFontSheetGfx(Gfx *dl, u8 font, s16 line);


extern Mtx D_20000C0;

extern Mtx D_2000180;
Gfx *printStyledText(Gfx *dl, s16 font, s16 x, s16 y, const u8 *str, u8 flags);


extern Mtx D_2000000;

extern Mtx D_2000080;


extern Mtx D_2000200[];
Gfx *textObjectDrawFlat(Gfx *dl, TextObject *textObj);
Gfx *textObjectDrawRotated(Gfx *dl, TextObject *textObj);
Gfx *textDrawString(Gfx *dl, u8 font, s16 x, s16 y, const u8 *str);
s16 textGetCharAdvance(s16 font, u8 ch);
u8 textGetFontHeight(s16 font);

#endif
