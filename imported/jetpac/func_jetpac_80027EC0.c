// func_jetpac_80027EC0: C from the decomp_dk64 repo (its src/jetpac/3480_rocket_items.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_jetpac_80027EC0
#include "common.h"
#include "jetpac.h"
#include "proto/global/135D30_flags.h"
#include "proto/jetpac/0_game.h"
#include "proto/jetpac/1460_sprite_grid.h"
#include "proto/jetpac/3060_collision_utils.h"
#include "proto/jetpac/3480_rocket_items.h"

typedef struct {
    u8 rgba[4];
} JetpacColor;
extern Gfx D_8002C570[1];
extern u8 D_8002C578[0x308];
extern u8 D_8002C880[0x308];
extern u8 D_8002CB88[0x308];
extern u8 D_8002CE90[0x300];
extern void *jetpacRocketPixels[4];
extern TextureDescriptor jetpacRocketSprites[6];
extern Gfx D_8002D230[1];
extern u8 D_8002D238[0x108];
extern u8 D_8002D340[0x108];
extern u8 D_8002D448[0x108];
extern u8 D_8002D550[0x108];
extern u8 D_8002D658[0x108];
extern u8 D_8002D760[0x108];
extern u8 D_8002D868[0x100];
extern TextureDescriptor jetpacItemSprites[8];
extern Gfx D_8002DA28[1];
extern u8 D_8002DA30[0x108];
extern u8 D_8002DB38[0x100];
extern TextureDescriptor jetpacRocketFlameSprites[2];
extern s32 jetpacItemSpawnXTable[13];
extern JetpacItem jetpacRocketPartTemplate;
extern JetpacColor jetpacRocketPartColor;
extern JetpacItem jetpacBonusItemTemplate;
extern JetpacItem jetpacFuelPodTemplate;
extern s32 D_8002DD84;
extern JetpacColor jetpacRocketFlameColor;
extern Gfx D_8002DD90[1];
extern u8 D_8002DD98[0x48];
extern u8 D_8002DDE0[0x48];
extern u8 D_8002DE28[0x40];
extern TextureDescriptor jetpacLedgeLeftSprite;
extern TextureDescriptor jetpacLedgeMidSprite;
extern TextureDescriptor jetpacLedgeRightSprite;
s32 jetpacRandBonusDelay(void);
s32 jetpacRandItemX(void);
s32 jetpacItemOverlapsBox(JetpacItem *item, f32 x1, f32 y1, f32 x2, f32 y2, s32 isOffset);
void jetpacInitRocketParts(JetpacPlayer *player);
void jetpacRocketItemUpdate(JetpacItem *item);
void jetpacDrawItem(JetpacItem *item, s32 mode);
void func_jetpac_80027D64(JetpacPlayer *player);


void func_jetpac_80027EC0(JetpacItem *item) {
    JetpacPlayer *player = &D_jetpac_8002EC30.players[D_jetpac_8002EC30.activePlayer];
    s32 flashTime;
    s32 colorTime;
    s32 blinkTime;
    JetpacPlayerActor *jetman;

    if (player->rocketProgress == 0) {
        return;
    }
    if (item->timer < player->bonusDelay) {
        item->timer++;
        return;
    }
    if (item->spawnState == 1) {
        item->spawnState = 2;
    }
    jetman = &D_jetpac_8002EC30.player;
    if (item->carryState == 0) {
        if (item->vy > 0.0f) {
            s32 hit = func_jetpac_80028CF8(item->boxX1 + item->x + item->vx, item->boxY1 + item->y + item->vy,
                                                item->boxX2 + item->x + item->vx, item->boxY2 + item->y + item->vy, 0);
            if (hit >= 0) {
                item->y = D_jetpac_8002EC30.ledges[hit].y - 16.0f;
                item->vy = 0.0f;
            } else {
                item->y += item->vy;
            }
        }
        if (D_jetpac_8002EC30.gameState == JETPAC_STATE_GAMEPLAY && jetman->head.state == JETPAC_ENTITY_ACTIVE) {
            if (func_jetpac_80027250(item->x + item->boxX1, item->y + item->boxY1, item->x + item->boxX2, item->y + item->boxY2,
                              jetman->head.x + jetman->head.boxX1, jetman->head.y + jetman->head.boxY1, jetman->head.x + jetman->head.boxX2,
                              jetman->head.y + jetman->head.boxY2)) {
                if (item->kind == JETPAC_BONUS_COIN) {
                    setFlag(0x62, 1, 2);
                }
                player->score += item->points;
                func_jetpac_80024E70(3);
                func_jetpac_80027D64(player);
                return;
            }
        }
    }

    switch (item->kind) {
    case JETPAC_BONUS_COIN:
        item->timer++;
        flashTime = item->timer - player->bonusDelay;
        if (flashTime >= 151) {
            func_jetpac_80027D64(player);
            return;
        }
        flashTime = flashTime % 24;
        if (flashTime < 12) {
            item->color[2] = 0xFF;
            item->color[0] = 0;
            item->color[1] = 0;
        } else if (flashTime < 24) {
            item->color[0] = 0xFF;
            item->color[1] = 0xFF;
            item->color[2] = 0;
        }
        break;
    case 1:
        item->timer++;
        colorTime = item->timer - player->bonusDelay;
        if (colorTime >= 28) {
            colorTime -= 28;
            item->timer = player->bonusDelay;
        }
        if (colorTime < 28) {
            colorTime = colorTime / 4 + 1;
            if (colorTime & 1) {
                item->color[2] = 0xFF;
            } else {
                item->color[2] = 0;
            }
            if (colorTime & 2) {
                item->color[0] = 0xFF;
            } else {
                item->color[0] = 0;
            }
            if (colorTime & 4) {
                item->color[1] = 0xFF;
            } else {
                item->color[1] = 0;
            }
        }
        break;
    case 2:
        item->color[0] = 0xFF;
        item->color[1] = 0xFF;
        item->color[2] = 0;
        break;
    case 5:
        item->color[1] = 0xFF;
        item->color[0] = 0;
        item->color[2] = 0;
        break;
    case 3:
    case 4:
        item->timer++;
        blinkTime = item->timer - player->bonusDelay;
        if (blinkTime >= 24) {
            blinkTime -= 24;
            item->timer = player->bonusDelay;
        }
        if (blinkTime < 12) {
            item->color[0] = 0;
            item->color[1] = 0;
            item->color[2] = 0;
        } else if (blinkTime < 24) {
            item->color[0] = 0;
            item->color[1] = 0xFF;
            item->color[2] = 0xFF;
        }
        break;
    }
}
void jetpacSpawnFuelPod(JetpacPlayer *player);
s32 jetpacBoxOverlapsItems(f32 x1, f32 y1, f32 x2, f32 y2);
void jetpacDrawItems(void);
void jetpacDrawBonusItem(void);
void jetpacPlaceRocketOnPad(void);


extern struct GfSndState *D_global_asm_80770DF8[];
void jetpacUpdateRocketFlight(void);
void jetpacPlaceRocketAboveScreen(void);
void jetpacDrawRocket(void);
void jetpacSetRocketSpriteFrames(JetpacPlayer *player);
void jetpacInitLedge(JetpacLedge *ledge, s32 x1, s32 y1, s32 length, u8 r, u8 g, u8 b);
void jetpacInitLedges(void);
s32 func_jetpac_80028CF8(f32 x1, f32 y1, f32 x2, f32 y2, s32 isItem);
s32 jetpacCheckLedgeEdge(s32 ledgeIndex, s32 x1, s32 x2);
void jetpacDrawLedges(void);

#endif
