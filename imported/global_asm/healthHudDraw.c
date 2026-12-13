// healthHudDraw: C from the decomp_dk64 repo (its src/global/10D2D0_health_hud.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_healthHudDraw
#include "common.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/10D2D0_health_hud.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/CC800_player_setup.h"

enum HealthHudMode {
    HEALTH_HUD_HIDDEN = 0,
    HEALTH_HUD_OPENING = 1,
    HEALTH_HUD_SHOWN = 2,
    HEALTH_HUD_CLOSING = 3
};


extern PlayerStruct *character_change_array;

extern u8 cc_number_of_players;


extern Gfx D_1000118;

extern Mtx D_20000C0;


Gfx *healthHudDraw(Gfx *glist, PlayerInventory *inv, KongInventory *kong, PlayerStruct *player) {
    s16 i;
    s8 pips;
    u32 centerOffset;
    s16 baseY;
    s32 angle;
    f32 fade;
    f32 scaleX;
    f32 scaleY;
    f32 bobX;
    f32 waveY;
    s16 x;
    s16 y;

    pips = inv->health;
    fade = player->healthHudReveal / 65535.0;
    centerOffset = ((inv->melons * 70) - 70) & 0xFF;
    if ((global_properties_bitfield & 3) || (menuIsTransitionTypeAOrE() != 0)) {
        return glist;
    }
    gSPDisplayList(glist++, &D_1000118);
    gDPSetCombineMode(glist++, G_CC_MODULATERGBA_PRIM, G_CC_MODULATERGBA_PRIM);
    gDPSetRenderMode(glist++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gSPMatrix(glist++, &D_20000C0, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    baseY = fade * 200.0;
    for (i = 0; i < inv->melons; i++) {
        angle = (i << 10) + (object_timer * 200);
        scaleX = mathSinF(angle) * 0.3 + 3.0;
        scaleY = mathSinF(angle + 0x800) * 0.3 + 3.0;
        bobX = mathSinF((angle >> 1) + 0x200) * 10.0;
        waveY = (mathSinF(angle) * 0.5 + 0.5) * 30.0;
        gDPPipeSync(glist++);
        gDPSetPrimColor(glist++, 0, 0, 255, 255, 255, (fade * 511.0f > 80.0f) ? 80.0f : fade * 511.0f);
        x = (i * 140) + 640 + bobX - centerOffset;
        y = baseY + waveY;
        glist = displayImage(glist, 0x5D, 0, 2, 0x30, 0x2A, x, y, scaleX, -scaleY, 0, 0.0f);
        gDPPipeSync(glist++);
        gDPSetPrimColor(glist++, 0, 0, 255, 255, 255, (fade * 511.0f > 255.0f) ? 255.0f : fade * 511.0f);
        if (pips > 0) {
            glist = displayImage(glist, (pips - 1 < 3 ? pips - 1 : 3) + 0x5A, 0, 2, 0x30, 0x2A, x, y, scaleX, -scaleY, 0, 0.0f);
        }
        if (pips - 4 < 0) {
            pips = 0;
        } else {
            pips = pips - 4;
        }
    }
    gDPPipeSync(glist++);
    return glist;
}
void healthHudReset(HealthHudInit *hudInit);
void func_80026B0C(s32);
void healthApplyPendingDelta(s32 playerIndex, PlayerStruct *player, PlayerInventory *inv, KongInventory *kong);
Gfx *healthHudUpdateDraw(Gfx *glist, s16 playerIndex, PlayerStruct *player);



extern s8 D_global_asm_80744504;
Gfx *healthHudDrawAll(Gfx *glist);
s32 healthGetPerMelon(void);
void healthRefill(u8 playerIndex);

#endif
