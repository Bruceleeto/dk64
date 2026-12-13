// dlAppendTextureLoad: C from the decomp_dk64 repo (its src/global/1135F0_dl_texture.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_dlAppendTextureLoad
#include "common.h"
#include "render.h"
#include "proto/global/1135F0_dl_texture.h"
extern TextureDescriptor *D_global_asm_807550D0;

extern s16 D_global_asm_807FD9D0;

extern s16 D_global_asm_807FD9D2;

extern u8 D_global_asm_807FD9D4;

extern u8 D_global_asm_807FD9D5;


void dlAppendTextureLoad(Gfx **glistp, TextureDescriptor *texture) {
    Gfx *gfx = *glistp;
    u32 width;
    u32 height;
    s32 uls;
    s32 ult;
    u32 lrs;
    u32 lrt;

    D_global_asm_807550D0 = texture;
    D_global_asm_807FD9D0 = 0x400;
    D_global_asm_807FD9D2 = 0x400;
    D_global_asm_807FD9D4 = 0;
    D_global_asm_807FD9D5 = 0;
    height = D_global_asm_807550D0->rectHeight + D_global_asm_807550D0->t;
    width = D_global_asm_807550D0->width;
    uls = ult = 0;  // FAKE: constant tile-origin locals (pre-existing): defined in block 0 and propagated only by uopt, their loads in each tile path (uls in the first SetTile, uls/ult in LoadTile) reach the 20-load cut (varreflimit, Q0556) so uopt splits the tile block inside LoadTile: its gfx temp spans both nodes (a1) and only the SetTileSize gfx temp spills (sp+0x74); literal 0s (or the same assignment inside the tile branch, folded locally) move the cut past LoadTile and spill the LoadSync and LoadTile temps instead (sp+0x84/0x80, score 547-680) (Q0145, Q0599, Q0764)
    lrs = width; lrt = height;  // FAKE: copy locals for the tile lower-right corner (gDPLoadTextureTile lrs/lrt): after copy propagation each case counts one more width use in its second tile node (LoadTile to SetTileSize), raising width from 23/12 to 26/12 over the D_global_asm_807550D0 address (25/12) so width keeps a3 and the address t0; without them the two swap (score 52) (replaces a dead width test, Q0938) (Q0406, Q0523)

    switch (D_global_asm_807550D0->type) {
    case G_IM_SIZ_8b:
        if (!(width & 7)) {
            gDPLoadTextureBlock(gfx++, D_global_asm_807550D0->image, D_global_asm_807550D0->format, G_IM_SIZ_8b, width, height, D_global_asm_807550D0->pal, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPLoadTextureTile(gfx++, D_global_asm_807550D0->image, D_global_asm_807550D0->format, G_IM_SIZ_8b, width, height, uls, ult, lrs, lrt, D_global_asm_807550D0->pal, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        }
        break;
    case G_IM_SIZ_16b:
        if (!(width & 3)) {
            gDPLoadTextureBlock(gfx++, D_global_asm_807550D0->image, D_global_asm_807550D0->format, G_IM_SIZ_16b, width, height, D_global_asm_807550D0->pal, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPLoadTextureTile(gfx++, D_global_asm_807550D0->image, D_global_asm_807550D0->format, G_IM_SIZ_16b, width, height, uls, ult, lrs, lrt, D_global_asm_807550D0->pal, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        }
        break;
    case G_IM_SIZ_32b:
        if (!(width & 1)) {
            gDPLoadTextureBlock(gfx++, D_global_asm_807550D0->image, D_global_asm_807550D0->format, G_IM_SIZ_32b, width, height, D_global_asm_807550D0->pal, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPLoadTextureTile(gfx++, D_global_asm_807550D0->image, D_global_asm_807550D0->format, G_IM_SIZ_32b, width, height, uls, ult, lrs, lrt, D_global_asm_807550D0->pal, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        }
        break;
    default:
        return;
    }
    *glistp = gfx;
}
void dlSetTextureScaleAndFlip(s16 scaleS, s16 scaleT, u8 flipS, u8 flipT);
void dlAppendTextureRectangle(Gfx **glistp, s16 screenX, s16 screenY);

#endif
