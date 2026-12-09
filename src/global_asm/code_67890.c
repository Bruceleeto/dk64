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
#if 1 // NMDRAFT func_global_asm_80662B90
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_67890/func_global_asm_80662B90.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80662B90(void *arg0) {
    s32 sp18;
    f32 temp_f6_219;
    s32 temp_f8_279;
    s32 temp_t8_218;
    s32 temp_t8_9;
    s32 temp_v0_140;
    s32 temp_v0_186;
    s32 temp_v0_94;
    s32 var_a0_39;
    s32 var_a3_50;
    s32 var_t0_51;
    s32 var_v0_48;
    void *temp_a2_239;
    void *temp_a2_255;
    void *temp_a2_271;
    void *temp_t9_283;

    sp18 = 0;
    temp_t8_9 = *(M2C_FIELD(arg0, s32 *, 0x50) + arg0);
    D_global_asm_807F93F8 = temp_t8_9;
    if (temp_t8_9 != 0) {
        D_global_asm_807F93F0 = M2C_FIELD(arg0, s32 *, 0x50) + arg0 + 4;
        D_global_asm_807F93F4 = malloc(temp_t8_9 * 0x14);
        D_global_asm_807F93FC = malloc(D_global_asm_807F93F8 << 6);
        var_a0_39 = 0;
        if (D_global_asm_807F93F8 > 0) {
            var_v0_48 = sp18 * 0x10;
            var_a3_50 = 0;
            var_t0_51 = 0;
            do {
                *(D_global_asm_807F93FC + var_v0_48) = M2C_FIELD(&D_global_asm_807F93F0[var_a0_39], s16 *, 0x20);
                M2C_FIELD((D_global_asm_807F93FC + var_v0_48), s16 *, 2) = (s16) M2C_FIELD(&D_global_asm_807F93F0[var_a0_39], s16 *, 0x28);
                M2C_FIELD((D_global_asm_807F93FC + var_v0_48), s16 *, 4) = (s16) M2C_FIELD(&D_global_asm_807F93F0[var_a0_39], s16 *, 0x30);
                M2C_FIELD((D_global_asm_807F93FC + var_v0_48), s16 *, 8) = (s16) ((s32) (M2C_BITWISE(f32, D_global_asm_807F93F0[var_a0_39].unk0[0]) * 50.0f) << 5);
                temp_v0_94 = var_v0_48 + 0x10;
                M2C_FIELD((D_global_asm_807F93FC + var_v0_48), s16 *, 0xA) = (s16) ((s32) (M2C_BITWISE(f32, D_global_asm_807F93F0[var_a0_39].unk0[1]) * 50.0f) << 5);
                *(D_global_asm_807F93FC + temp_v0_94) = M2C_FIELD(&D_global_asm_807F93F0[var_a0_39], s16 *, 0x22);
                M2C_FIELD((D_global_asm_807F93FC + temp_v0_94), s16 *, 2) = (s16) M2C_FIELD(&D_global_asm_807F93F0[var_a0_39], s16 *, 0x2A);
                M2C_FIELD((D_global_asm_807F93FC + temp_v0_94), s16 *, 4) = (s16) M2C_FIELD(&D_global_asm_807F93F0[var_a0_39], s16 *, 0x32);
                M2C_FIELD((D_global_asm_807F93FC + temp_v0_94), s16 *, 8) = (s16) ((s32) (M2C_BITWISE(f32, D_global_asm_807F93F0[var_a0_39].unk0[2]) * 50.0f) << 5);
                temp_v0_140 = temp_v0_94 + 0x10;
                M2C_FIELD((D_global_asm_807F93FC + temp_v0_94), s16 *, 0xA) = (s16) ((s32) (M2C_BITWISE(f32, D_global_asm_807F93F0[var_a0_39].unk0[3]) * 50.0f) << 5);
                *(D_global_asm_807F93FC + temp_v0_140) = M2C_FIELD(&D_global_asm_807F93F0[var_a0_39], s16 *, 0x24);
                M2C_FIELD((D_global_asm_807F93FC + temp_v0_140), s16 *, 2) = (s16) M2C_FIELD(&D_global_asm_807F93F0[var_a0_39], s16 *, 0x2C);
                M2C_FIELD((D_global_asm_807F93FC + temp_v0_140), s16 *, 4) = (s16) M2C_FIELD(&D_global_asm_807F93F0[var_a0_39], s16 *, 0x34);
                M2C_FIELD((D_global_asm_807F93FC + temp_v0_140), s16 *, 8) = (s16) ((s32) (M2C_BITWISE(f32, D_global_asm_807F93F0[var_a0_39].unk10[0]) * 50.0f) << 5);
                temp_v0_186 = temp_v0_140 + 0x10;
                M2C_FIELD((D_global_asm_807F93FC + temp_v0_140), s16 *, 0xA) = (s16) ((s32) (M2C_BITWISE(f32, D_global_asm_807F93F0[var_a0_39].unk10[1]) * 50.0f) << 5);
                *(D_global_asm_807F93FC + temp_v0_186) = M2C_FIELD(&D_global_asm_807F93F0[var_a0_39], s16 *, 0x26);
                M2C_FIELD((D_global_asm_807F93FC + temp_v0_186), s16 *, 2) = (s16) M2C_FIELD(&D_global_asm_807F93F0[var_a0_39], s16 *, 0x2E);
                M2C_FIELD((D_global_asm_807F93FC + temp_v0_186), s16 *, 4) = (s16) M2C_FIELD(&D_global_asm_807F93F0[var_a0_39], s16 *, 0x36);
                temp_t8_218 = var_a0_39 << 6;
                temp_f6_219 = M2C_BITWISE(f32, D_global_asm_807F93F0[var_a0_39].unk10[2]) * 50.0f;
                var_a0_39 += 1;
                M2C_FIELD((D_global_asm_807F93FC + temp_v0_186), s16 *, 8) = (s16) ((s32) temp_f6_219 << 5);
                var_v0_48 = temp_v0_186 + 0x10;
                M2C_FIELD((D_global_asm_807F93FC + temp_v0_186), s16 *, 0xA) = (s16) ((s32) (M2C_FIELD((D_global_asm_807F93F0 + temp_t8_218), f32 *, 0x1C) * 50.0f) << 5);
                temp_a2_239 = D_global_asm_807F93F0 + var_t0_51;
                M2C_FIELD((D_global_asm_807F93F4 + var_a3_50), f32 *, 4) = (f32) ((f64) (M2C_FIELD(temp_a2_239, s16 *, 0x26) + M2C_FIELD(temp_a2_239, s16 *, 0x20) + M2C_FIELD(temp_a2_239, s16 *, 0x22) + M2C_FIELD(temp_a2_239, s16 *, 0x24)) * 0.25);
                temp_a2_255 = D_global_asm_807F93F0 + var_t0_51;
                M2C_FIELD((D_global_asm_807F93F4 + var_a3_50), f32 *, 8) = (f32) ((f64) (M2C_FIELD(temp_a2_255, s16 *, 0x2E) + M2C_FIELD(temp_a2_255, s16 *, 0x28) + M2C_FIELD(temp_a2_255, s16 *, 0x2A) + M2C_FIELD(temp_a2_255, s16 *, 0x2C)) * 0.25);
                temp_a2_271 = D_global_asm_807F93F0 + var_t0_51;
                temp_f8_279 = M2C_FIELD(temp_a2_271, s16 *, 0x36) + M2C_FIELD(temp_a2_271, s16 *, 0x30) + M2C_FIELD(temp_a2_271, s16 *, 0x32) + M2C_FIELD(temp_a2_271, s16 *, 0x34);
                var_t0_51 += 0x40;
                temp_t9_283 = D_global_asm_807F93F4 + var_a3_50;
                var_a3_50 += 0x14;
                M2C_FIELD(temp_t9_283, f32 *, 0xC) = (f32) ((f64) temp_f8_279 * 0.25);
            } while (var_a0_39 < D_global_asm_807F93F8);
        }
        D_global_asm_807F9400 = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3C7, 1U, 0U);
    }
}
#endif

s32 func_global_asm_80663040(s32 arg0) {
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
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8066308C)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_67890/func_global_asm_8066308C.s")
#else
// From Donkey-Kong-64-Recompiled patches_main.c, with the D_global_asm_807F6C2C
// check it had commented out restored.
void func_global_asm_8066308C(f32 arg0, f32 arg1, f32 arg2) {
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
        cur->unk12 = (s32)(func_global_asm_80665DE0(arg0, arg2, cur->unk4, cur->unkC) * 0.5) % 255;
        cur->unk13 = (s32)((s16)((func_global_asm_80611BB4(cur->unk8 - arg1,
                        sqrtf(SQ(arg2 - cur->unkC) + SQ(arg0 - cur->unk4))) * 2048.0) / 3.1415927410125732) * 0.5) % 255;
        D_global_asm_807F93F4[i].unk11 = 1;
    }
}
#endif


Gfx *func_global_asm_806634A4(Gfx *dl) {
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
            dl = func_global_asm_80663594(dl, var_s1);
        }
    } while (found);
    return dl;
}

extern Vtx *D_global_asm_807F93FC;
extern void *D_global_asm_807F9400; // Texture pointer

Gfx *func_global_asm_80663594(Gfx *dl, s32 arg1) {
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
