#include "common.h"


typedef struct {
    s32 unk0[4];
    s32 unk10[4];
    s32 unk20[4];
    s32 unk30;
    s32 unk34;
    s16 unk38; // Used
    s16 unk3A;
    s16 unk3C;
    u8 unk3E;
    u8 unk3F;
} GlobalASMStruct89;

extern GlobalASMStruct89 *D_global_asm_807F93F0;
extern s32 D_global_asm_807F93F8;

// Load map texture, malloc, loop
#if !defined(NONMATCHING) || defined(NMOFF_actorTargetTableLoad)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_67890/actorTargetTableLoad.s")
#else
// C: imported/global_asm/actorTargetTableLoad.c (tools/import_fn.py)
#endif

s32 actorTargetTableHasPortalSlot(s32 arg0) {
    s32 i;
    for (i = 0; i < D_global_asm_807F93F8; i++) {
        if (arg0 == D_global_asm_807F93F0[i].unk38) {
            return TRUE;
        }
    }
    return FALSE;
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
} Struct807F93F4;

extern Struct807F93F4 *D_global_asm_807F93F4;

extern u8 *D_global_asm_807F6C2C;

// Doable, mid sized struct loop
#if !defined(NONMATCHING) || defined(NMOFF_actorCalculateTargetDistancesAndAngles)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_67890/actorCalculateTargetDistancesAndAngles.s")
#else
// From Donkey-Kong-64-Recompiled patches_main.c, with the D_global_asm_807F6C2C
// check it had commented out restored.
void actorCalculateTargetDistancesAndAngles(f32 arg0, f32 arg1, f32 arg2) {
    Struct807F93F4 *cur;
    GlobalASMStruct89 *def;
    f32 t;
    s32 i;

    for (i = 0; i < D_global_asm_807F93F8; i++) {
        D_global_asm_807F93F4[i].unk11 = 0;
        if (D_global_asm_807F6C2C[D_global_asm_807F93F0[i].unk38] == 0) {
            D_global_asm_807F93F4[i].unk11 = 0;
            continue;
        }
        cur = &D_global_asm_807F93F4[i];
        cur->unk0 = sqrtf(SQ(arg0 - cur->unk4) + SQ(arg1 - cur->unk8) + SQ(arg2 - cur->unkC));
        def = &D_global_asm_807F93F0[i];
        t = (cur->unk0 - def->unk3A) / (f32)(def->unk3C - def->unk3A);
        if (t > 1.0) {
            cur->unk10 = def->unk3F;
        } else if (t < 0.0) {
            cur->unk10 = def->unk3E;
        } else {
            cur->unk10 = (def->unk3F - def->unk3E) * t + def->unk3E;
        }
        cur->unk12 = (s32)(mathAngleBetweenPoints2D(arg0, arg2, cur->unk4, cur->unkC) * 0.5) % 255;
        cur->unk13 = (s32)((s16)((mathAtan2(cur->unk8 - arg1,
                        sqrtf(SQ(arg2 - cur->unkC) + SQ(arg0 - cur->unk4))) * 2048.0) / 3.1415927410125732) * 0.5) % 255;
        D_global_asm_807F93F4[i].unk11 = 1;
    }
}
#endif


Gfx *renderDepthSortedTargets(Gfx *dl) {
    s32 i;
    s32 var_s1;
    s32 found;
    f32 lowest;
    f32 var_f2;

    lowest = 100000000.0f;
    do {
        found = FALSE;
        var_f2 = 0.0f;
        for (i = 0; i < D_global_asm_807F93F8; i++) {
            if (D_global_asm_807F93F4[i].unk11 != 0) {
                if (D_global_asm_807F93F4[i].unk0 < lowest) {
                    if (var_f2 < D_global_asm_807F93F4[i].unk0) {
                        var_s1 = i;
                        var_f2 = D_global_asm_807F93F4[i].unk0;
                        found = TRUE;
                    }
                }
            }
        }
        lowest = var_f2;
        if (found) {
            dl = renderTargetQuad(dl, var_s1);
        }
    } while (found);
    return dl;
}

extern Vtx *D_global_asm_807F93FC;
extern void *D_global_asm_807F9400; // Texture pointer

Gfx *renderTargetQuad(Gfx *dl, s32 arg1) {
    gDPPipeSync(dl++);
    gDPSetRenderMode(dl++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
    gDPSetCombineLERP(dl++, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetPrimColor(dl++, 0, 0, 0x64, 0x64, 0x64, D_global_asm_807F93F4[arg1].unk10);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPLoadTextureBlock(dl++, D_global_asm_807F9400, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetTileSize(dl++, G_TX_RENDERTILE, D_global_asm_807F93F4[arg1].unk12, D_global_asm_807F93F4[arg1].unk13, 0x00FC, 0x00FC);
    gSPVertex(dl++, osVirtualToPhysical(&D_global_asm_807F93FC[arg1 * 4]), 4, 0);
    gSP2Triangles(dl++, 0, 1, 2, 0, 0, 2, 3, 0);
    gDPPipeSync(dl++);
    return dl;
}

#ifdef NMPAD
/* Debug: unused padding to test whether code/data moving breaks the build. */
void nmpad_dummy(volatile s32 *p) {
    p[0] = 1;
    p[1] = 2;
    p[2] = 3;
    p[3] = 4;
    p[4] = 5;
    p[5] = 6;
    p[6] = 7;
    p[7] = 8;
    p[8] = 9;
    p[9] = 10;
    p[10] = 11;
    p[11] = 12;
    p[12] = 13;
    p[13] = 14;
    p[14] = 15;
    p[15] = 16;
    p[16] = 17;
    p[17] = 18;
    p[18] = 19;
    p[19] = 20;
    p[20] = 21;
    p[21] = 22;
    p[22] = 23;
    p[23] = 24;
}
#endif
#ifdef NMPAD_DATA
s32 nmpad_data[0x30] = { 1 };
#endif
#ifdef NMPAD_BSS
static s32 nmpad_bss[0x30];
s32 *nmpad_bss_ref(void) { return nmpad_bss; }
#endif
