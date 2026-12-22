// playerViewUpdateDepthProbes: C from the decomp_dk64 repo (its src/global/103AB0_view_effects.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_playerViewUpdateDepthProbes
#include "common.h"
#include "actor.h"
#include "render.h"
#include "sched.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/10E1D0_screen_transition.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/17540_vec3f.h"
#include "proto/global/17800_matrix_rotation.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/936B0_projectile.h"
#include "proto/global/9DD70.h"
#include "proto/global/FCCD0_slot_queue.h"

extern Actor *gCurrentActorPointer;

extern PlayerStruct *character_change_array;

extern u8 cc_number_of_players;

extern u8 cc_player_index;

extern s32 current_map;

extern u8 D_global_asm_8076A0AB;

extern u8 D_global_asm_8076A0B1;

extern s16 D_global_asm_80744490;

extern s16 D_global_asm_80744494;

extern u8 D_global_asm_807444FC;

extern s16 gGfxScreenLeft;

extern s16 gGfxScreenTop;

extern s16 gGfxScreenRight;

extern s16 gGfxScreenBottom;


extern Gfx D_1000118;

extern Mtx D_2000080;


typedef struct {
    f32 scale;
    f32 axisPos;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s8 texOffset;
    u8 pad[3];
} LensFlareSprite;


typedef struct {
    s32 shift;
    s32 offset;
} ZbufferDecodeEntry;
extern LensFlareSprite gLensFlareSprites[13];
extern u8 D_global_asm_80754BC0;
Gfx *playerViewGfxSetup(Gfx *dl, u8 playerIndex);
Gfx *playerViewDrawCenterMask(Gfx *dl, Actor *player);
Gfx *playerViewDrawCrosshair(Gfx *gfx, Actor *actor);
Gfx *playerViewDrawCornerMasks(Gfx *dl);
Gfx *playerViewCornerMasksCallback(Gfx *dl, Actor *actor);
Gfx *playerViewDrawCameraViewfinder(Gfx *dl, Actor *actor);
Gfx *playerViewDrawPhotoResult(Gfx *dl, Actor *actor);
Gfx *playerViewDrawScopeCrosshair(Gfx *dl, Actor *actor);
Gfx *playerViewDrawCameraShutter(Gfx *gfx, Actor *actor);
u16 color5551ToSepia(u16 color);
u16 *sepiaCopyFramebufferTile(u16 *dst, u16 *src);
u16 *playerViewLoadPresetPhoto(void);


extern u16 *D_global_asm_80744470[];
u16 *playerViewCaptureSepiaPhoto(void);
u16 color5551LerpToWhite(f32 t, u16 color);
void color5551CopyLerpToWhite(u16 *src, s16 **outBuf, f32 t);


typedef struct {
    f32 x;
    f32 y;
    f32 depth;
} ScreenPoint;


extern ScreenPoint D_global_asm_807FD840[2][3];


extern LensFlarePoint D_global_asm_807FD808[2];
void lensFlareAddSource(f32 x, f32 y, f32 z, f32 dirX, f32 dirY, f32 dirZ, f32 minDot, u8 r, u8 g, u8 b);


extern Mtx D_2000100;
Gfx *playerViewSetPrimaryViewport(Gfx *dl);


extern u8 D_global_asm_807FD838[2][3];

extern Mtx D_2000180;
Gfx *lensFlareBuildDisplayList(Gfx *dl);


extern s16 *gZbufferDistanceTable;
s16 zbufferDepthToDistance(s16 depth);


extern u16 *gGfxDepthBuffer;
u16 zbufferReadDepth(s16 x, s16 y);


extern s16 D_global_asm_807FD800;

extern s16 D_global_asm_807FD802;

extern s16 D_global_asm_807FD804;

extern s16 D_global_asm_807FD806;




void playerViewUpdateDepthProbes(void) {
    u8 i;
    PlayerState *state;
    s16 x;
    s16 y;
    u16 halfWidth;
    PadInputState *pad;

    if (D_global_asm_80754BC0 != 0) {
        do {
            D_global_asm_80754BC0--;
            if (character_change_array->rect[0] < D_global_asm_807FD840[D_global_asm_807444FC][D_global_asm_80754BC0].x &&
                D_global_asm_807FD840[D_global_asm_807444FC][D_global_asm_80754BC0].x < character_change_array->rect[2] &&
                character_change_array->rect[1] < D_global_asm_807FD840[D_global_asm_807444FC][D_global_asm_80754BC0].y &&
                D_global_asm_807FD840[D_global_asm_807444FC][D_global_asm_80754BC0].y < character_change_array->rect[3] &&
                !(global_properties_bitfield & 2)) {
                if (D_global_asm_807FD840[D_global_asm_807444FC][D_global_asm_80754BC0].depth <
                    zbufferDepthToDistance(zbufferReadDepth(D_global_asm_807FD840[D_global_asm_807444FC][D_global_asm_80754BC0].x,
                                                            D_global_asm_807FD840[D_global_asm_807444FC][D_global_asm_80754BC0].y))) {
                    D_global_asm_807FD838[D_global_asm_807444FC][D_global_asm_80754BC0] = 5;
                }
            }
        } while (D_global_asm_80754BC0 != 0);
    }
    D_global_asm_807FD800 = zbufferReadDepth(0xA0, 0xDC) == 0x7FFF || zbufferReadDepth(0xC, 0x78) == 0x7FFF || zbufferReadDepth(0x134, 0x78) == 0x7FFF;
    D_global_asm_807FD802 = zbufferDepthToDistance(zbufferReadDepth(D_global_asm_807FD804, D_global_asm_807FD806));
    for (i = 0; i < cc_number_of_players; i++) {
        if (character_change_array[i].active != 0) {
            state = character_change_array[i].actor->customState;
            pad = &D_global_asm_807FD610[i];
            x = state->headScreenX;
            y = state->headScreenY - 0x14;
            x += pad->stickX;
            halfWidth = 40;
            halfWidth += pad->stickAbsX / 1.5;
            state->depthCenter = zbufferDepthToDistance(zbufferReadDepth(x, y));
            state->depthFeet = zbufferDepthToDistance(zbufferReadDepth(x, state->feetScreenY));
            state->depthLeft = zbufferDepthToDistance(zbufferReadDepth(x - halfWidth, y));
            state->depthRight = zbufferDepthToDistance(zbufferReadDepth(x + halfWidth, y));
        }
    }
}
Gfx *lensFlareDrawSource(Gfx *dl, LensFlarePoint pt, u8 fade);


extern u8 gUnderwaterTintSnap;
void underwaterTintReset(void);


extern Mtx D_2000000;

extern Mtx D_2000200;
Gfx *underwaterTintBuildDisplayList(Gfx *dl);
void gfxDrawTexturedTileGridDefault(Gfx **gfx, void *texture, s32 fmt, s32 texWidth, s32 texHeight, s32 tileW, s32 tileH, f32 x0, f32 y0, f32 x1, f32 y1, f32 s0, f32 t0);
void gfxDrawTexturedTileGridSimple(Gfx **gfx, void *texture, s32 fmt, u32 texWidth, u32 texHeight, s32 tileW, s32 tileH, f32 x0, f32 y0, f32 x1, f32 y1, f32 s0, f32 t0, u8 texScale, u8 bitSize);
void gfxDrawTexturedTileGrid(Gfx **gfx, void *texture, s32 fmt, u32 texWidth, s32 texHeight, u32 tileW, u32 tileH, f32 x0, f32 y0, f32 x1, f32 y1, f32 s0, f32 t0, u8 texScale, u8 bitSize, u8 edgeFade, void (*vtxCallback)(s32 left, s32 top, Vtx *vtx));
Gfx *gfxFillScreenColor(Gfx *dl, u8 r, u8 g, u8 b, u8 a);
Gfx *gfxBuildScanlineNoise(Gfx *dl, s32 unused);


extern s16 gLetterboxTopBarBottom;

extern s16 gLetterboxBottomBarTop;
void viewportShrinkToCenter(u8 amount);
extern Vtx gScreenFadeSpinQuadVtx[4];
extern Vtx gScreenFadeGradientVtx[2][4];
Gfx *screenFadeDrawGradient(Gfx *dl, u8 alpha);



extern u8 gHiResScale;
Gfx *screenFadeDrawSpinTexture(Gfx *dl, u8 alpha);



extern s16 D_global_asm_807FD892;
void vtxGradientSetPosition(s16 pos);


extern u8 D_global_asm_807FD894;

extern u8 D_global_asm_807FD895;

extern u8 D_global_asm_807FD896;
void vtxGradientSetColorA(u8 r, u8 g, u8 b);


extern u8 D_global_asm_807FD897;

extern u8 D_global_asm_807FD898;

extern u8 D_global_asm_807FD899;
void vtxGradientSetColorB(u8 r, u8 g, u8 b);
void vtxSetColor(Vtx *vtx, u8 r, u8 g, u8 b, u8 a, u8 flags);
void vtxSetQuadGradientColors(Vtx *vtx, u8 row, u8 flags);
void vtxSetPosTex(Vtx *vtx, s16 x, s16 y, s16 s, s16 t, u8 shift);



extern f32 D_global_asm_807FD888;

extern f32 loading_zone_transition_speed;

extern s16 D_global_asm_8076A0AA;

extern u8 D_global_asm_80750AC0;
Gfx *screenFadeUpdate(Gfx *dl, u8 mode);

#endif
