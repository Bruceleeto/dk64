// healthHudUpdateDraw: C from the decomp_dk64 repo (its src/global/10D2D0_health_hud.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_healthHudUpdateDraw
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
Gfx *healthHudDraw(Gfx *glist, PlayerInventory *inv, KongInventory *kong, PlayerStruct *player);
void healthHudReset(HealthHudInit *hudInit);
void func_80026B0C(s32);
void healthApplyPendingDelta(s32 playerIndex, PlayerStruct *player, PlayerInventory *inv, KongInventory *kong);



Gfx *healthHudUpdateDraw(Gfx *glist, s16 playerIndex, PlayerStruct *player) {
    s32 kongId;
    f32 angle;
    PlayerInventory *inv;
    KongInventory *kong;
    u8 mode;
    u8 flags;
    s32 singlePlayer;

    inv = &D_global_asm_807FC950[playerIndex];
    kongId = playerGetResolvedKongId(playerIndex);
    kong = &inv->kong[kongId];
    mode = player->healthHudMode;
    flags = player->healthHudFlags;
    singlePlayer = cc_number_of_players == 1;
    if (!singlePlayer) {
        mode = HEALTH_HUD_HIDDEN;
    }
    if (!singlePlayer) {
        healthApplyPendingDelta(playerIndex, player, inv, kong);
        player->healthHudFlags &= 0xFFEA;
        flags = player->healthHudFlags;
    }
    if (flags & 0x10) {
        switch (mode) {
        case HEALTH_HUD_SHOWN:
            player->healthHudTimer = 50;
            break;
        case HEALTH_HUD_CLOSING:
            player->healthHudTimer = 18.0 - player->healthHudTimer;
            player->healthHudMode = HEALTH_HUD_OPENING;
            break;
        }
    }
    if (flags & 1) {
        player->healthHudFlags ^= 1;
        switch (mode) {
        case HEALTH_HUD_HIDDEN:
            player->healthHudTimer = 18;
            player->healthHudMode = HEALTH_HUD_OPENING;
            break;
        case HEALTH_HUD_OPENING:
            break;
        case HEALTH_HUD_CLOSING:
            player->healthHudTimer = 18.0 - player->healthHudTimer;
            player->healthHudMode = HEALTH_HUD_OPENING;
            break;
        }
    } else if (flags & 4) {
        player->healthHudTimer = 1;
        player->healthHudFlags ^= 4;
        player->healthHudMode = HEALTH_HUD_SHOWN;
        player->healthHudFlags &= 8;
    } else {
        switch (mode) {
        case HEALTH_HUD_OPENING:
            angle = player->healthHudTimer / 18.0 * 1.5707963705062866 + 1.5707963705062866;
            player->healthHudReveal = sinApprox(angle) * 65535.0;
            if (player->healthHudTimer-- == 0) {
                player->healthHudMode = HEALTH_HUD_SHOWN;
                player->healthHudTimer = 50;
            }
            break;
        case HEALTH_HUD_SHOWN:
            healthApplyPendingDelta(playerIndex, player, inv, kong);
            break;
        case HEALTH_HUD_CLOSING:
            angle = 1.5707963705062866 - player->healthHudTimer / 18.0 * 1.5707963705062866 + 1.5707963705062866;
            player->healthHudReveal = sinApprox(angle) * 65535.0;
            if (player->healthHudTimer-- == 0) {
                player->healthHudMode = HEALTH_HUD_HIDDEN;
            }
            break;
        }
    }
    if (hudCanRender() != 0 || (flags & 0x80)) {
        if (player->healthHudMode != HEALTH_HUD_HIDDEN || player->healthHudFlags != 0) {
            glist = healthHudDraw(glist, inv, kong, player);
        }
    }
    return glist;
}



extern s8 D_global_asm_80744504;
Gfx *healthHudDrawAll(Gfx *glist);
s32 healthGetPerMelon(void);
void healthRefill(u8 playerIndex);

#endif
