// Texture packs aren't ported: these say "no pack".
#ifndef GFX_TEXPACK_H
#define GFX_TEXPACK_H
#include "gfx_gl.h"

typedef struct {
    GLuint tex;
    u32 w, h;
    u32 sampling;
    u8 state, shiftHalf, mipmapped;
} GfxPackTex;

static inline s32 gfxTexpackLookup(const GfxState *st, int tile, const GfxTexImage *img) {
    (void)st, (void)tile, (void)img;
    return -1;
}
static inline GfxPackTex *gfxTexpackTexture(s32 entry) {
    (void)entry;
    return NULL;
}
static inline int gfxTexpackActive(void) {
    return 0;
}
static inline int gfxTexpackQsRanges(QsRange *out) {
    (void)out;
    return 0;
}
#endif
