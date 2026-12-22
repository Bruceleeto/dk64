// gfxGetBackgroundTint: C from the decomp_dk64 repo (its src/global/109660_background.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_gfxGetBackgroundTint
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/109660_background.h"
#include "proto/global/17800_matrix_rotation.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/8F4B0.h"
#include "proto/global/90D80_render_callbacks.h"

enum BgColorMode {
    BG_COLOR_WHITE = 0,
    BG_COLOR_LIT = 1
};


extern Actor *gPlayerPointer;

extern PlayerStruct *character_change_array;

extern u8 cc_number_of_players;

extern s32 current_map;

extern s16 D_global_asm_80744490;

extern s16 D_global_asm_80744494;

extern u8 D_global_asm_807444FC;


// Height-keyed tint for map 0xE's rotated background (gfxGetBackgroundTint), highest pos first.
typedef struct {
    s16 pos;
    u8 r;
    u8 g;
    u8 b;
    u8 pad;
} TintKeyframe;
extern s16 gBgScrollShakeY;
extern f32 gBgRotatedScale;
extern f32 gBackgroundBlend;
extern s16 gBgScrollTileAssets[];
extern Gfx D_80754D00[];
extern Vtx D_80754D58[];
extern Vtx D_80754DD8[];
extern Vtx D_80754E58[];
extern Vtx *gSkyQuadVtx[];
extern u8 gSkyQuadColors[][12];
extern TintKeyframe D_global_asm_80754F58[];


extern FillRectEntry gSplitScreenDividerRects[];

extern u8 D_global_asm_80750AB8;

extern u8 D_global_asm_80750ABC;

extern u8 gHiResScale;
Gfx *gfxDrawSplitScreenDividers(Gfx *dl);


extern f32 gLightOverrideR;

extern f32 gLightOverrideG;

extern f32 gLightOverrideB;
void lightSetOverrideColor(f32 r, f32 g, f32 b);



extern Mtx D_2000080;

extern Mtx D_2000180;
#define BG_BLEND(off, mul) \
    ((u32)((mul) * ((f32)gSkyQuadColors[skyTypeA][off] + (alpha * (f32)(gSkyQuadColors[skyTypeB][off] - gSkyQuadColors[skyTypeA][off])))))
Gfx *gfxDrawBackgroundQuad(Gfx *gdl, f32 rotX, f32 angle, Mtx *mtx, u8 skyTypeA, u8 skyTypeB, u8 colorMode, s8 lightIndex, f32 alpha);


typedef struct ColorBytesView {
    u8 pad0[0xC];
    s8 r;
    s8 g;
    s8 b;
} ColorBytesView;
void gfxDrawSkybox(ColorBytesView *colorView, s8 r, s8 g, s8 b);


extern void *gBgRotatedTexture;

extern Mtx gBgOrthoMtx;

extern void *gBgScrollTileTextures[8];
void gfxBackgroundReset(void);
void lensFlareAddFromAngle(s16 azimuthAngle, s16 elevationAngle, u8 colorMode);


extern Mtx D_2000100;
Gfx *gfxDrawSkySprite(Gfx *dl, s16 azimuthAngle, s16 elevationAngle, u8 mode);


typedef struct RectSpan {
    f32 v[3][2];
} RectSpan;
void gfxWrapRectSpan(RectSpan *spans, u8 *pCount, u8 axis, f32 maxCoord);


void gfxGetBackgroundTint(s16 yPos, u8 *outR, u8 *outG, u8 *outB) {
    u8 idx;
    TintKeyframe *key;
    f32 t;

    switch (current_map) {
        case MAP_ANGRY_AZTEC_RACE:
            idx = 0;
            while (yPos < D_global_asm_80754F58[idx + 1].pos) {
                idx++;
            }
            key = &D_global_asm_80754F58[idx];
            t = (f32)(yPos - D_global_asm_80754F58[idx + 1].pos) / (f32)(key->pos - D_global_asm_80754F58[idx + 1].pos);
            *outR = D_global_asm_80754F58[idx + 1].r + (f32)(key->r - D_global_asm_80754F58[idx + 1].r) * t;
            *outG = D_global_asm_80754F58[idx + 1].g + (f32)(key->g - D_global_asm_80754F58[idx + 1].g) * t;
            *outB = D_global_asm_80754F58[idx + 1].b + (f32)(key->b - D_global_asm_80754F58[idx + 1].b) * t;
            return;
        case MAP_STEALTHY_SNOOP_4:
        case MAP_MAD_MAZE_MAUL_1:
        case MAP_STASH_SNATCH_1:
        case MAP_MAD_MAZE_MAUL_2:
        case MAP_MAD_MAZE_MAUL_3:
        case MAP_STASH_SNATCH_2:
        case MAP_STASH_SNATCH_3:
        case MAP_MAD_MAZE_MAUL_4:
        case MAP_STASH_SNATCH_4:
        case MAP_STEALTHY_SNOOP_1:
        case MAP_STEALTHY_SNOOP_2:
        case MAP_STEALTHY_SNOOP_3:
            *outR = 0x3F;
            *outG = 0x3F;
            *outB = 0x3F;
            return;
        default:
            *outR = 0xFF;
            *outG = 0xFF;
            *outB = 0xFF;
            return;
    }
}


extern Mtx gBgRotatedMtx[];
Gfx *gfxDrawRotatedTiledBackground(Gfx *glist, f32 rotX, f32 rotY, s32 assetId, f32 width, f32 height);
Gfx *gfxBuildScrollingBackground(Gfx *dl);


extern s16 gGfxScreenLeft;

extern s16 gGfxScreenTop;

extern s16 gGfxScreenRight;

extern s16 gGfxScreenBottom;
Gfx *gfxClearScreenSetViewportScissor(Gfx *glist);


extern f32 loading_zone_transition_speed;

extern u8 loading_zone_transition_type;

extern s16 D_global_asm_807FD800;
Gfx *gfxDrawMapBackground(Gfx *dl, f32 rotX, f32 rotY, Mtx *mtx, s16 player);
Gfx *gfxDrawPlayerViewBackground(Gfx *glist, s16 player);
void gfxSetBackgroundBlend(f32 blend);

#endif
