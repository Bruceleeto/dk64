#include "common.h"

const u16 D_global_asm_8075A740[] = {
    0, 0, 0, 0
};

extern u8 D_global_asm_807503F0;

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 unk4;
    u8 unk5;
} Struct80750400;

extern Struct80750400 D_global_asm_80750400[];

void func_global_asm_806A4DDC(Actor *arg0);

void func_global_asm_806A3700(s32 arg0, s32 arg1) {

}

// Displaylist stuff (matrix), doable
#if 1 // NMDRAFT func_global_asm_806A370C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_A8400/func_global_asm_806A370C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_806A370C(Gfx **arg0, void *arg1, void *arg2, void *arg3) {
    u16 spE8;                                       /* compiler-managed */
    f32 sp60;
    f32 sp5C;
    f32 sp4C;
    f32 sp38;
    Gfx *temp_s3_40;
    f32 temp_f0_101;
    f32 temp_f0_128;
    f32 temp_f12_66;
    f32 temp_f14_72;
    f32 var_f2_146;
    void *temp_s1_45;
    void *temp_t0_289;
    void *temp_v1_281;

    temp_s3_40 = *arg0;
    spE8 = *D_global_asm_8075A740;
    guMtxIdentF((f32 (*)[4]) &spA8[0]);
    temp_s1_45 = arg3 + 0x10;
    if ((M2C_FIELD(arg3, u16 *, 0x10) != 0) && (M2C_FIELD(arg3, u8 *, 2) != 0)) {
        temp_f12_66 = (f32) M2C_FIELD(arg3, s16 *, 0) * 0.5f * 4.0f;
        sp60 = temp_f12_66;
        temp_f14_72 = M2C_FIELD(arg2, f32 *, 0x18) * 0.5f * 4.0f;
        sp5C = temp_f14_72;
        guTranslateF((f32 (*)[4]) &sp68[0], -temp_f12_66, -temp_f14_72, 0.0f);
        guMtxCatF((f32 (*)[4]) &spA8[0], (f32 (*)[4]) &sp68[0], (f32 (*)[4]) &spA8[0]);
        M2C_FIELD(temp_s1_45, f32 *, 0x88) = (f32) ((f64) M2C_FIELD(temp_s1_45, f32 *, 0x88) + 0.41887903213500977);
        if (M2C_FIELD(arg3, u16 *, 0x10) & 8) {
            temp_f0_101 = (f32) ((f64) M2C_FIELD(temp_s1_45, f32 *, 0x88) * 0.5);
            if (temp_f0_101 <= 6.2831855f) {
                guRotateF((f32 (*)[4]) &sp68[0], temp_f0_101 * 57.295776f, 0.0f, 0.0f, 1.0f);
                guMtxCatF((f32 (*)[4]) &spA8[0], (f32 (*)[4]) &sp68[0], (f32 (*)[4]) &spA8[0]);
            }
        }
        if (M2C_FIELD(arg3, u16 *, 0x10) & 4) {
            temp_f0_128 = M2C_FIELD(temp_s1_45, f32 *, 0x88);
            if (temp_f0_128 <= 6.2831855f) {
                var_f2_146 = (0.25f * (func_global_asm_80612D1C(temp_f0_128 - 1.5707964f) + 1.0f)) + 1.0f;
            } else {
                var_f2_146 = 1.0f;
            }
            guScaleF((f32 (*)[4]) &sp68[0], var_f2_146, var_f2_146, 1.0f);
            guMtxCatF((f32 (*)[4]) &spA8[0], (f32 (*)[4]) &sp68[0], (f32 (*)[4]) &spA8[0]);
        }
        if (M2C_FIELD(arg3, u16 *, 0x10) & 2) {
            sp38 = func_global_asm_80612D1C(M2C_FIELD(temp_s1_45, f32 *, 0x88));
            sp4C = ((20.0f - (f32) ((s32) (rand() >> 0xF) % 40)) / 20.0f) * (4.0f * sp38);
            sp38 = func_global_asm_80612D1C(M2C_FIELD(temp_s1_45, f32 *, 0x88));
            guTranslateF((f32 (*)[4]) &sp68[0], sp4C, ((20.0f - (f32) ((s32) (rand() >> 0xF) % 40)) / 20.0f) * (4.0f * sp38), 0.0f);
            guMtxCatF((f32 (*)[4]) &spA8[0], (f32 (*)[4]) &sp68[0], (f32 (*)[4]) &spA8[0]);
        }
        guTranslateF((f32 (*)[4]) &sp68[0], sp60, sp5C, 0.0f);
        guMtxCatF((f32 (*)[4]) &spA8[0], (f32 (*)[4]) &sp68[0], (f32 (*)[4]) &spA8[0]);
    }
    guScaleF((f32 (*)[4]) &sp68[0], 1.0f, 1.0f, 1.0f);
    guMtxCatF((f32 (*)[4]) &spA8[0], (f32 (*)[4]) &sp68[0], (f32 (*)[4]) &spA8[0]);
    guTranslateF((f32 (*)[4]) &sp68[0], (f32) (((f64) M2C_FIELD(arg1, f32 *, 0x44) + (f64) M2C_FIELD(arg3, f32 *, 4)) * 4.0), (f32) (((f64) M2C_FIELD(arg1, f32 *, 0x48) + (f64) M2C_FIELD(arg3, f32 *, 8)) * 4.0), 0.0f);
    guMtxCatF((f32 (*)[4]) &spA8[0], (f32 (*)[4]) &sp68[0], (f32 (*)[4]) &spA8[0]);
    guMtxF2L((f32 (*)[4]) &spA8[0], temp_s1_45 + (D_global_asm_807444FC << 6) + 8);
    temp_s3_40->words.w0 = 0xDA380003;
    temp_v1_281 = temp_s3_40 + 8;
    temp_s3_40->words.w1 = temp_s1_45 + (D_global_asm_807444FC << 6) + 8;
    M2C_FIELD(temp_v1_281, s32 *, 4) = 0;
    M2C_FIELD(temp_s3_40, s32 *, 8) = 0xE7000000;
    temp_t0_289 = temp_v1_281 + 8;
    M2C_FIELD(temp_v1_281, s32 *, 8) = 0xFA000000;
    M2C_FIELD(temp_t0_289, s32 *, 4) = (s32) (M2C_FIELD(arg3, u8 *, 3) | 0x2828FF00);
    spE8 = M2C_FIELD(temp_s1_45, u8 *, 2);
    *arg0 = printStyledText(temp_t0_289 + 8, 6, 0, 0, (u8 *) &spE8, 0U);
}
#endif

/*
void func_global_asm_806A370C(Gfx **arg0, AAD_global_asm_806A4DDC *arg1, Struct806A57C0_2 *arg2, Struct806A57C0_3 *arg3) {
    Gfx *dl;
    u16 spE8; // compiler-managed
    f32 spA8[4][4];
    f32 sp68[4][4];
    f32 temp_f12;
    f32 temp_f14;
    f32 sp4C;
    f32 sp38;
    f32 temp_f0;
    f32 var_f2;
    struct806A57C0_3_sub10 *temp_s1;

    dl = *arg0;
    spE8 = D_global_asm_8075A740;
    guMtxIdentF(spA8);
    temp_s1 = &arg3->unk10;
    if ((temp_s1->unk0 != 0) && (arg3->unk2 != 0)) {
        temp_f12 = arg3->unk0 * 0.5f * 4.0f;
        temp_f14 = arg2->unk18 * 0.5f * 4.0f;
        guTranslateF(sp68, -temp_f12, -temp_f14, 0.0f);
        guMtxCatF(spA8, sp68, spA8);
        temp_s1->unk88 += 0.41887903213500977;
        if (temp_s1->unk0 & 8) {
            temp_f0 = temp_s1->unk88 * 0.5;
            if (temp_f0 <= MATH_2PI_F) {
                guRotateF(sp68, temp_f0 * 57.295776f, 0.0f, 0.0f, 1.0f);
                guMtxCatF(spA8, sp68, spA8);
            }
        }
        if (temp_s1->unk0 & 4) {
            if (temp_s1->unk88 <= MATH_2PI_F) {
                var_f2 = (0.25f * (func_global_asm_80612D1C(temp_s1->unk88 - MATH_HALFPI_F) + 1.0f)) + 1.0f;
            } else {
                var_f2 = 1.0f;
            }
            guScaleF(sp68, var_f2, var_f2, 1.0f);
            guMtxCatF(spA8, sp68, spA8);
        }
        if (temp_s1->unk0 & 2) {
            sp38 = func_global_asm_80612D1C(temp_s1->unk88);
            sp4C = ((20.0f - RandClamp(40)) / 20.0f) * (4.0f * sp38);
            sp38 = func_global_asm_80612D1C(temp_s1->unk88);
            guTranslateF(sp68, sp4C, ((20.0f - RandClamp(40)) / 20.0f) * (4.0f * sp38), 0.0f);
            guMtxCatF(spA8, sp68, spA8);
        }
        guTranslateF(sp68, temp_f12, temp_f14, 0.0f);
        guMtxCatF(spA8, sp68, spA8);
    }
    guScaleF(sp68, 1.0f, 1.0f, 1.0f);
    guMtxCatF(spA8, sp68, spA8);
    guTranslateF(sp68, (arg1->unk44 + arg3->unk4) * 4.0, (arg1->unk48 + arg3->unk8) * 4.0, 0.0f);
    guMtxCatF(spA8, sp68, spA8);
    guMtxF2L(spA8, &temp_s1->unk8[D_global_asm_807444FC]);
    gSPMatrix(dl++, &temp_s1->unk8[D_global_asm_807444FC], G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0x28, 0x28, 0xFF, arg3->unk3);
    spE8 = temp_s1->unk2;
    *arg0 = printStyledText(dl, 6, 0, 0, &spE8, 0);
}
*/

void func_global_asm_806A3B78(s32 *arg0, AAD_global_asm_806A4DDC *arg1, Struct806A57C0_2 *arg2, u8 arg3, u8 *arg4) {
    s32 sp44;
    s32 i;
    Struct806A57C0_3 *var_s0;

    sp44 = *arg0;
    var_s0 = arg2->unkC;
    i = 0;
    while ((var_s0 != NULL) && (*arg4 == 0)) {
        if (arg3 && (i == arg1->unk11)) {
            *arg4 = 1;
        }
        if (arg2->unk0 & 1) {
            func_global_asm_806A370C(&sp44, arg1, arg2, var_s0);
        }
        var_s0 = var_s0->unkA0;
        i++;
    }
    *arg0 = sp44;
}

Gfx *func_global_asm_806A3C6C(Gfx *dl, s32 arg1, u8 arg2, s32 arg3) {
    void *texture;

    texture = func_global_asm_8068C12C(0x52 + arg3);
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, arg2);
    gSPMatrix(dl++, arg1, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    func_global_asm_80702464(&dl, texture, 3, 0x60, 0x40, 0x20, 0x20, 0.0f, 0.0f, 96.0f, 64.0f, 0.0f, 0.0f, 1, 8);
    gSPPopMatrix(dl++, G_MTX_MODELVIEW);
    gDPPipeSync(dl++);
    return dl;
}

void func_global_asm_806A3DA0(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3, AAD_global_asm_806A4DDC *arg4);

void func_global_asm_806A3DA0(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3, AAD_global_asm_806A4DDC *arg4) {
    *arg0 += arg2 * arg3 * 24.0f * func_global_asm_80612794((s16)(arg4->unk38 + (arg2 * 3000.0f)) & 0xFFF);
    *arg1 += arg2 * arg3 * 16.0f * func_global_asm_80612790((s16)(arg4->unk3A + (arg2 * 3000.0f)) & 0xFFF);
}

Gfx *func_global_asm_806A3E9C(Gfx *arg0, AAD_global_asm_806A4DDC *arg1, s32 arg2) {
    f32 spE8[4][4];
    f32 spA8[4][4];
    f32 spA4;
    f32 spA0;
    s32 var_a2;
    u8 i;
    u8 temp_v0;

    temp_v0 = MIN(arg1->unk20, 0.32) * 12.5;
    for (i = 1; i <= temp_v0; i++) {
        spA4 = ((arg1->unk2C - arg1->unk24) * (i * 0.08)) + arg1->unk24;
        spA0 = ((arg1->unk30 - arg1->unk28) * (i * 0.08)) + arg1->unk28;
        guTranslateF(spE8, -48.0f, -32.0f, 0.0);
        guScaleF(spA8, (i * 0.08) * 1.89999997615814208984375 * 4.0 * 0.5, (i * 0.08) * 1.89999997615814208984375 * 4.0 * 0.5, 1.0f);
        guMtxCatF(spE8, spA8, spE8);
        func_global_asm_806A3DA0(&spA4, &spA0, i * 0.08, 1.0f, arg1);
        guTranslateF(spA8, spA4 * 4.0f, spA0 * 4.0f, 0.0f);
        guMtxCatF(spE8, spA8, spE8);
        guMtxF2L(spE8, &arg1->unk34[i * 2 + D_global_asm_807444FC]);

        var_a2 = (u32)MIN(150.0, (i * 0x12C) * 0.08);
        arg0 = func_global_asm_806A3C6C(arg0, (s32) &arg1->unk34[i * 2 + D_global_asm_807444FC], var_a2, arg2);
    }
    return arg0;
}

Gfx* func_global_asm_806A4284(Gfx* dl, Actor* arg1) {
    AAD_global_asm_806A4DDC* temp_s2;
    Struct806A57C0_2* var_s1;
    s32 i;
    u8 sp13B;
    s32 pad2;
    s16 sp132;
    s32 pad[2];
    s32 var_v1;
    f32 var_f2;
    f32 spE0[4][4];
    f32 spA0[4][4];
    f32 temp_f20;
    Gfx* dl_0; // 98
    Gfx* dl_0_start; // 94
    f32 temp_f0;

    temp_s2 = arg1->AAD_as_array[0];
    var_s1 = temp_s2->unkC;
    sp13B = 0;
    dl_0 = malloc(0x4000);
    func_global_asm_8061134C(dl_0);
    dl_0_start = dl_0;
    gSPDisplayList(dl_0++, &D_1000118);
    gSPMatrix(dl_0++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gDPPipeSync(dl_0++);
    gDPSetRenderMode(dl_0++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCycleType(dl_0++, G_CYC_1CYCLE);
    gDPSetCombineMode(dl_0++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gSPLoadGeometryMode(dl_0++, 0);
    gSPSetGeometryMode(dl_0++, G_SHADE | G_SHADING_SMOOTH);
    sp132 = temp_s2->unk1C / 2;
    temp_f20 = (f32) ((1.0 - ((f64) temp_s2->unk40 * 0.5)) * (f64) temp_s2->unk20 * 1.899999976158142 * 4.0);
    guTranslateF(spE0, -48.0f, -32.0f, 0.0f);
    guScaleF(spA0, temp_f20, temp_f20, 1.0f);
    guMtxCatF(spE0, spA0, spE0);
    guTranslateF(spA0, arg1->position.f[0] * 4.0f, arg1->position.f[1] * 4.0f, 0.0f);
    guMtxCatF(spE0, spA0, spE0);
    guMtxF2L(spE0, &temp_s2->unk34[D_global_asm_807444FC]);
    gDPPipeSync(dl_0++);
    
    gDPSetScissor(dl_0++, G_SC_NON_INTERLACE,
        character_change_array[0].unk270[0],
        character_change_array[0].unk270[1],
        character_change_array[0].unk270[2],
        character_change_array[0].unk270[3]);
    dl_0 = func_global_asm_806A3E9C(dl_0, temp_s2, sp132);
    temp_f0 = temp_s2->unk20 * 150.0f * 2;
    var_f2 = MIN(150.0f, temp_f0);
    dl_0 = func_global_asm_806A3C6C(dl_0, &temp_s2->unk34[D_global_asm_807444FC], var_f2, sp132);
    if (temp_s2->unk1D != 0) {
        gDPPipeSync(dl_0++);
        gDPSetScissor(dl_0++, G_SC_NON_INTERLACE,
            temp_s2->unk44[0],
            temp_s2->unk44[1],
            temp_s2->unk44[2],
            temp_s2->unk44[3]);
    }
    if (temp_s2->unk10);
    for (i = 0; (i <= temp_s2->unk10) && (var_s1) && (!sp13B); i++) {
        u8 temp_a3 = i == temp_s2->unk10;
        gDPPipeSync(dl_0++);
        func_global_asm_806A3B78(&dl_0, temp_s2, var_s1, temp_a3, &sp13B);
        if (!sp13B) {
            var_s1 = var_s1->next;
        }
    }
    gDPPipeSync(dl_0++);
    if (temp_s2->unk1D != 0) {
        gDPSetScissor(dl_0++, G_SC_NON_INTERLACE,
            character_change_array[cc_player_index].unk270[0],
            character_change_array[cc_player_index].unk270[1],
            character_change_array[cc_player_index].unk270[2],
            character_change_array[cc_player_index].unk270[3]);
    }
    temp_s2->unk1C++;
    temp_s2->unk1C %= 16;
    gSPEndDisplayList(dl_0++);
    gSPDisplayList(dl++, dl_0_start);
    return dl;
}

#if 1 // NMDRAFT func_global_asm_806A495C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_A8400/func_global_asm_806A495C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_80755390;

void func_global_asm_806A495C(void *arg0, void *arg1, void *arg2) {
    f32 sp38;
    f32 sp34;
    f32 sp30;
    void *sp2C;
    Struct80717D84 *temp_v0_65;
    f32 temp_f2_16;
    void *temp_v1_53;
    void *temp_v1_88;

    sp38 = (f32) M2C_FIELD(arg0, s16 *, 0) * 0.5f;
    temp_f2_16 = M2C_FIELD(arg0, f32 *, 4);
    sp34 = temp_f2_16;
    sp30 = M2C_FIELD(arg0, f32 *, 8);
    if (M2C_FIELD(arg0, s32 *, 0x14) == 0) {
        sp34 = temp_f2_16;
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(0U);
        func_global_asm_8071495C();
        func_global_asm_80714998(2U);
        func_global_asm_80714A68((s16) (s32) M2C_FIELD(arg2, f32 *, 0x44), (s16) (s32) M2C_FIELD(arg2, f32 *, 0x48), (s16) (s32) M2C_FIELD(arg2, f32 *, 0x4C), (s16) (s32) M2C_FIELD(arg2, f32 *, 0x50));
        temp_v1_53 = arg0 + 0x10;
        sp2C = temp_v1_53;
        temp_v0_65 = drawSpriteAtPosition(*(&D_global_asm_80755390 + (M2C_FIELD(arg0, u16 *, 0x10) * 4)), 1.0f, M2C_FIELD(arg2, f32 *, 0x44), M2C_FIELD(arg2, f32 *, 0x48), 1.0f);
        M2C_FIELD(temp_v1_53, Struct80717D84 **, 4) = temp_v0_65;
        if (M2C_FIELD(temp_v1_53, u8 *, 2) != 0) {
            temp_v0_65->unk360 *= -1.0f;
        }
    }
    temp_v1_88 = arg0 + 0x10;
    M2C_FIELD(M2C_FIELD(temp_v1_88, void **, 4), f32 *, 0x340) = (f32) (((f64) M2C_FIELD(arg2, f32 *, 0x44) + (f64) (sp34 + sp38)) * 4.0);
    M2C_FIELD(M2C_FIELD(temp_v1_88, void **, 4), f32 *, 0x344) = (f32) (((f64) M2C_FIELD(arg2, f32 *, 0x48) + (f64) (sp30 + (M2C_FIELD(arg1, f32 *, 0x18) * 0.5f))) * 4.0);
    M2C_FIELD(M2C_FIELD(temp_v1_88, void **, 4), u8 *, 0x36D) = (u8) M2C_FIELD(arg0, u8 *, 3);
    M2C_FIELD(M2C_FIELD(temp_v1_88, void **, 4), s16 *, 0x38E) = (s16) (s32) M2C_FIELD(arg2, f32 *, 0x44);
    M2C_FIELD(M2C_FIELD(temp_v1_88, void **, 4), s16 *, 0x390) = (s16) (s32) M2C_FIELD(arg2, f32 *, 0x48);
    M2C_FIELD(M2C_FIELD(temp_v1_88, void **, 4), s16 *, 0x392) = (s16) (s32) M2C_FIELD(arg2, f32 *, 0x4C);
    M2C_FIELD(M2C_FIELD(temp_v1_88, void **, 4), s16 *, 0x394) = (s16) (s32) M2C_FIELD(arg2, f32 *, 0x50);
}
#endif

/*
void func_global_asm_806A495C(void *arg0, void *arg1, void *arg2) {
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 temp_f2;
    s32 temp_v0;
    void *temp_v1;
    void *temp_v1_2;

    sp38 = arg0->unk0 * 0.5f;
    temp_f2 = arg0->unk4;
    sp34 = temp_f2;
    sp30 = arg0->unk8;
    if (arg0->unk14 == 0) {
        sp34 = temp_f2;
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(0);
        func_global_asm_8071495C();
        func_global_asm_80714998(2);
        func_global_asm_80714A68(arg2->unk44, arg2->unk48, arg2->unk4C, arg2->unk50);
        temp_v1 = &arg0->unk10;
        temp_v0 = drawSpriteAtPosition(D_global_asm_80755390[temp_v1->unk0], 1.0f, arg2->unk44, arg2->unk48, 1.0f);
        temp_v1->unk4 = temp_v0;
        if (temp_v1->unk2 != 0) {
            temp_v0->unk360 = temp_v0->unk360 * -1.0f;
        }
    }
    temp_v1_2 = &arg0->unk10;
    temp_v1_2->unk4->unk340 = (arg2->unk44 + (sp34 + sp38)) * 4.0;
    temp_v1_2->unk4->unk344 = (arg2->unk48 + (sp30 + (arg1->unk18 * 0.5f))) * 4.0;
    temp_v1_2->unk4->unk36D = arg0->unk3;
    temp_v1_2->unk4->unk38E = arg2->unk44;
    temp_v1_2->unk4->unk390 = arg2->unk48;
    temp_v1_2->unk4->unk392 = arg2->unk4C;
    temp_v1_2->unk4->unk394 = arg2->unk50;
}
*/

// fiddly
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_806A4B84)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_A8400/func_global_asm_806A4B84.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_806A495C(Struct806A57C0_3 *, Struct806A57C0_2 *, AAD_global_asm_806A4DDC *); /* extern */

void func_global_asm_806A4B84(f32 arg0, Actor *arg1, AAD_global_asm_806A4DDC *arg2, Struct806A57C0_2 *arg3, u8 arg4, u8 *arg5) {
    Struct806A57C0_3 *var_s0_33;
    f32 var_f20_42;
    s16 temp_t8_144;
    s32 var_a0_80;
    s32 var_s3_39;
    u8 temp_v0_124;
    u8 temp_v0_79;
    u8 temp_v1_126;
    u8 temp_v1_75;
    u8 var_a0_131;

    var_s0_33 = arg3->unkC;
    var_s3_39 = 0;
    var_f20_42 = (f32) ((136.8000030517578 - (f64) arg3->unk14) * 0.5);
    if ((var_s0_33 != NULL) && (*arg5 == 0)) {
loop_3:
        if ((arg4 != 0) && (var_s3_39 == arg2->unk11)) {
            if (!(arg2->unk55 & 4)) {
                *arg5 = 1;
            }
            if (arg1->control_state == 1) {
                if ((var_s3_39 == 0) && (var_s0_33->unk2 == 0)) {
                    func_global_asm_806A3700(arg2->unk4, arg3->unk8);
                }
                temp_v1_75 = var_s0_33->unk2;
                if (temp_v1_75 != 0xFF) {
                    temp_v0_79 = arg2->unk55;
                    var_a0_80 = 0x96;
                    if (temp_v0_79 & 2) {
                        var_a0_80 = (s32) ((f64) 0x96 * 0.5);
                    }
                    if (!(temp_v0_79 & 4) && (var_a0_80 < (0xFF - temp_v1_75))) {
                        var_s0_33->unk2 = temp_v1_75 + var_a0_80;
                    } else {
                        var_s0_33->unk2 = 0xFF;
                        if (var_s0_33->unkA0 != NULL) {
                            arg2->unk11 += 1;
                        } else {
                            arg2->unk11 = 0;
                            arg2->unk10 += 1;
                            *arg5 = 1;
                            if (arg3->unk10 != 0) {
                                arg1->control_state = 3;
                                arg2->unk12 = (u8) arg3->unk10;
                            }
                        }
                    }
                }
            }
        }
        temp_v0_124 = arg2->unk1D;
        temp_v1_126 = var_s0_33->unk2;
        var_a0_131 = temp_v1_126 & 0xFF;
        if ((s32) temp_v0_124 < (s32) temp_v1_126) {
            var_a0_131 = temp_v0_124 & 0xFF;
        }
        var_s0_33->unk4 = var_f20_42;
        var_s0_33->unk8 = arg0;
        var_s0_33->unk3 = var_a0_131;
        if (arg3->unk0 & 2) {
            func_global_asm_806A495C(var_s0_33, arg3, arg2);
        }
        temp_t8_144 = var_s0_33->unk0;
        var_s0_33 = var_s0_33->unkA0;
        var_s3_39 += 1;
        var_f20_42 += (f32) temp_t8_144;
        if ((var_s0_33 != NULL) && (*arg5 == 0)) {
            goto loop_3;
        }
    }
}
#endif

void func_global_asm_806A4B84(f32 arg0, Actor *arg1, AAD_global_asm_806A4DDC *arg2, Struct806A57C0_2 *arg3, u8 arg4, u8 *arg5);

/*
void func_global_asm_806A4B84(f32 arg0, Actor *arg1, AAD_global_asm_806A4DDC *arg2, Struct806A57C0_2 *arg3, u8 arg4, u8 *arg5) {
    f32 var_f20;
    s32 var_a0;
    s32 i;
    u8 var_a0_2;
    Struct806A57C0_3 *var_s0;

    i = 0;
    var_s0 = arg3->unkC;
    var_f20 = (136.800003051757812 - arg3->unk14) * 0.5;
    while ((var_s0 != NULL) && (*arg5 == 0)) {
        if ((arg4 != 0) && (i == arg2->unk11)) {
            if (!(arg2->unk55 & 4)) {
                *arg5 = 1;
            }
            if (arg1->control_state == 1) {
                if ((i == 0) && (var_s0->unk2 == 0)) {
                    func_global_asm_806A3700(arg2->unk4, arg3->unk8);
                }
                if (var_s0->unk2 != 0xFF) {
                    var_a0 = 0x96;
                    if (arg2->unk55 & 2) {
                        var_a0 = 0x96 * 0.5;
                    }
                    if (!(arg2->unk55 & 4) && (var_a0 < (0xFF - var_s0->unk2))) {
                        var_s0->unk2 += var_a0;
                    } else {
                        var_s0->unk2 = 0xFF;
                        if (var_s0->unkA0 != NULL) {
                            arg2->unk11++;
                        } else {
                            arg2->unk11 = 0;
                            arg2->unk10++;
                            *arg5 = 1;
                            if (arg3->unk10 != 0) {
                                arg1->control_state = 3;
                                arg2->unk12 = arg3->unk10;
                            }
                        }
                    }
                }
            }
        }
        var_a0_2 = MIN(arg2->unk1D, var_s0->unk2);
        var_s0->unk4 = var_f20;
        var_s0->unk8 = arg0;
        var_s0->unk3 = var_a0_2;
        if (arg3->unk0 & 2) {
            func_global_asm_806A495C(var_s0, arg3, arg2);
        }
        var_f20 += var_s0->unk0;
        var_s0 = var_s0->unkA0;
        i += 1;
    }
}
*/

// fiddly
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_806A4DDC)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_A8400/func_global_asm_806A4DDC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_806A4DDC(Actor *arg0) {
    u8 sp103;
    f32 sp50;
    Struct806A57C0_2 *temp_a0_197;
    Struct806A57C0_2 *var_s1_34;
    f32 temp_f0_112;
    f32 temp_f0_122;
    f32 temp_f0_136;
    f32 temp_f12_159;
    f32 temp_f14_98;
    f32 temp_f16_76;
    f32 temp_f20_36;
    f32 temp_f20_61;
    f32 temp_f2_108;
    f32 temp_f2_126;
    f32 temp_f2_140;
    f32 temp_f2_163;
    f32 var_f0_46;
    f32 var_f22_150;
    f64 temp_f0_166;
    f64 temp_f0_70;
    f64 temp_f2_80;
    s32 var_s0_151;
    u8 temp_v1_240;
    u8 var_v0_235;
    void *temp_s2_31;

    temp_s2_31 = arg0->AAD_as_array[0];
    var_s1_34 = M2C_FIELD(temp_s2_31, Struct806A57C0_2 **, 0xC);
    sp103 = 0;
    temp_f20_36 = M2C_FIELD(temp_s2_31, f32 *, 0x20);
    var_f0_46 = (f32) ((f64) (1.0f - temp_f20_36) * 1.4705882352941178);
    if (var_f0_46 > 1.0f) {
        var_f0_46 = 1.0f;
    }
    M2C_FIELD(temp_s2_31, f32 *, 0x40) = var_f0_46;
    func_global_asm_806A3DA0(arg0->position.f, &arg0->position.f[1], temp_f20_36, var_f0_46, (AAD_global_asm_806A4DDC *) temp_s2_31);
    temp_f20_61 = M2C_FIELD(temp_s2_31, f32 *, 0x20);
    temp_f0_70 = (f64) (temp_f20_61 * 136.8f) * 0.5;
    M2C_FIELD(temp_s2_31, f32 *, 0x44) = (f32) ((f64) arg0->position.f[0] - temp_f0_70);
    temp_f16_76 = M2C_FIELD(temp_s2_31, f32 *, 0x44);
    temp_f2_80 = (f64) (temp_f20_61 * 79.799995f) * 0.5;
    M2C_FIELD(temp_s2_31, f32 *, 0x48) = (f32) ((f64) arg0->position.f[1] - temp_f2_80);
    M2C_FIELD(temp_s2_31, f32 *, 0x4C) = (f32) ((f64) arg0->position.f[0] + temp_f0_70);
    M2C_FIELD(temp_s2_31, f32 *, 0x50) = (f32) ((f64) arg0->position.f[1] + temp_f2_80);
    temp_f14_98 = (f32) character_change_array->unk270[0];
    if (temp_f14_98 < temp_f16_76) {
        M2C_FIELD(temp_s2_31, f32 *, 0x44) = temp_f16_76;
    } else {
        M2C_FIELD(temp_s2_31, f32 *, 0x44) = temp_f14_98;
    }
    temp_f2_108 = M2C_FIELD(temp_s2_31, f32 *, 0x48);
    temp_f0_112 = (f32) character_change_array->unk270[1];
    if (temp_f0_112 < temp_f2_108) {
        M2C_FIELD(temp_s2_31, f32 *, 0x48) = temp_f2_108;
    } else {
        M2C_FIELD(temp_s2_31, f32 *, 0x48) = temp_f0_112;
    }
    temp_f0_122 = M2C_FIELD(temp_s2_31, f32 *, 0x4C);
    temp_f2_126 = (f32) character_change_array->unk270[2];
    if (temp_f0_122 < temp_f2_126) {
        M2C_FIELD(temp_s2_31, f32 *, 0x4C) = temp_f0_122;
    } else {
        M2C_FIELD(temp_s2_31, f32 *, 0x4C) = temp_f2_126;
    }
    temp_f0_136 = M2C_FIELD(temp_s2_31, f32 *, 0x50);
    temp_f2_140 = (f32) character_change_array->unk270[3];
    if (temp_f0_136 < temp_f2_140) {
        M2C_FIELD(temp_s2_31, f32 *, 0x50) = temp_f0_136;
    } else {
        M2C_FIELD(temp_s2_31, f32 *, 0x50) = temp_f2_140;
    }
    var_f22_150 = M2C_FIELD(temp_s2_31, f32 *, 0x14);
    var_s0_151 = 0;
    if (((s32) M2C_FIELD(temp_s2_31, u8 *, 0x10) >= 0) && (var_s1_34 != NULL) && (sp103 == 0)) {
loop_18:
        temp_f12_159 = var_s1_34->unk18;
        temp_f2_163 = var_f22_150 + temp_f12_159;
        temp_f0_166 = (f64) temp_f2_163;
        if ((temp_f0_166 > 73.79999542236328) && (arg0->control_state == 1)) {
            arg0->control_state = 2;
            M2C_FIELD(temp_s2_31, f32 *, 0x18) = (f32) (temp_f0_166 - 73.79999542236328);
            sp103 = 1;
        } else if ((temp_f2_163 < 0.0f) && (arg0->control_state == 2)) {
            temp_a0_197 = var_s1_34;
            var_s0_151 -= 1;
            var_f22_150 = temp_f2_163;
            M2C_FIELD(temp_s2_31, f32 *, 0x14) = (f32) (M2C_FIELD(temp_s2_31, f32 *, 0x14) + temp_f12_159);
            M2C_FIELD(temp_s2_31, u8 *, 0x10) = (u8) (M2C_FIELD(temp_s2_31, u8 *, 0x10) - 1);
            M2C_FIELD(temp_s2_31, Struct806A57C0_2 **, 0xC) = (Struct806A57C0_2 *) var_s1_34->next;
            var_s1_34 = var_s1_34->next;
            func_global_asm_8070D9AC(temp_a0_197);
        } else {
            sp50 = temp_f2_163;
            func_global_asm_806A4B84(var_f22_150, arg0, (AAD_global_asm_806A4DDC *) temp_s2_31, var_s1_34, (u8) ((var_s0_151 == M2C_FIELD(temp_s2_31, u8 *, 0x10)) & 0xFF), &sp103);
            if (sp103 == 0) {
                var_s1_34 = var_s1_34->next;
                var_f22_150 = sp50;
            }
        }
        var_s0_151 += 1;
        if (((s32) M2C_FIELD(temp_s2_31, u8 *, 0x10) >= var_s0_151) && (var_s1_34 != NULL) && (sp103 == 0)) {
            goto loop_18;
        }
    }
    var_v0_235 = arg0->control_state;
    if (var_v0_235 == 3) {
        temp_v1_240 = M2C_FIELD(temp_s2_31, u8 *, 0x12);
        var_v0_235 = 1 & 0xFF;
        if (temp_v1_240 != 0) {
            M2C_FIELD(temp_s2_31, u8 *, 0x12) = (u8) (temp_v1_240 - 1);
            var_v0_235 = arg0->control_state;
        } else {
            arg0->control_state = 1;
        }
    }
    if ((var_v0_235 == 1) && (var_s1_34 == NULL)) {
        func_global_asm_8070E808(arg0, M2C_FIELD(temp_s2_31, Actor **, 4));
    }
}
#endif

/*
void func_global_asm_806A4DDC(Actor *arg0) {
    u8 sp103;
    f32 sp50;
    f32 temp_f2_5;
    f32 var_f0;
    f32 var_f22;
    f64 temp_f0;
    f64 temp_f2;
    s32 var_s0;
    u8 var_v0;
    void *temp_a0;
    void *temp_a3;
    AAD_global_asm_806A4DDC *aaD;
    Struct806A57C0_2 *var_s1;

    aaD = arg0->additional_actor_data;
    var_s1 = aaD->unkC;
    sp103 = FALSE;
    var_f0 = (1.0f - aaD->unk20) * 1.47058823529411775;
    if (var_f0 > 1.0f) {
        var_f0 = 1.0f;
    }
    aaD->unk40 = var_f0;
    func_global_asm_806A3DA0(&arg0->x_position, &arg0->y_position, aaD->unk20, var_f0, aaD);
    temp_f0 = (aaD->unk20 * 136.8000031f) * 0.5;
    aaD->unk44 = arg0->x_position - temp_f0;
    temp_f2 = (aaD->unk20 * 79.79999542f) * 0.5;
    aaD->unk48 = arg0->y_position - temp_f2;
    aaD->unk4C = arg0->x_position + temp_f0;
    aaD->unk50 = arg0->y_position + temp_f2;

    aaD->unk44 = MAX(aaD->unk44, character_change_array->unk270[0]);
    aaD->unk48 = MAX(aaD->unk48, character_change_array->unk270[1]);
    aaD->unk4C = MAX(aaD->unk4C, character_change_array->unk270[2]);
    aaD->unk50 = MAX(aaD->unk50, character_change_array->unk270[3]);

    var_f22 = aaD->unk14;
    var_s0 = 0;
    while ((aaD->unk10 >= var_s0) && (var_s1 != NULL) && (sp103 == 0)) {
        temp_f2_5 = var_f22 + var_s1->unk18;
        if ((73.7999954223632812 < temp_f2_5) && (arg0->control_state == 1)) {
            arg0->control_state = 2;
            aaD->unk18 = temp_f2_5 - 73.7999954223632812;
            sp103 = TRUE;
        } else {
            temp_a3 = var_s1;
            if ((temp_f2_5 < 0.0f) && (arg0->control_state == 2)) {
                temp_a0 = var_s1;
                var_s0 -= 1;
                var_f22 = temp_f2_5;
                aaD->unk14 = aaD->unk14 + var_s1->unk18;
                aaD->unkC = var_s1->unk1C;
                aaD->unk10 = aaD->unk10 - 1;
                var_s1 = var_s1->unk1C;
                func_global_asm_8070D9AC(temp_a0);
            } else {
                sp50 = temp_f2_5;
                func_global_asm_806A4B84(var_f22, arg0, aaD, temp_a3, (var_s0 == aaD->unk10), &sp103);
                if (sp103 == 0) {
                    var_s1 = var_s1->unk1C;
                    var_f22 = sp50;
                }
            }
        }
        var_s0 += 1;
    }
    var_v0 = arg0->control_state;
    if (var_v0 == 3) {
        var_v0 = 1 & 0xFF;
        if (aaD->unk12 != 0) {
            aaD->unk12--;
            var_v0 = arg0->control_state;
        } else {
            arg0->control_state = 1;
        }
    }
    if ((var_v0 == 1) && (var_s1 == NULL)) {
        func_global_asm_8070E808(arg0, aaD->unk4);
    }
}
*/

// Jumptable
#if 1 // NMDRAFT func_global_asm_806A5174
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_A8400/func_global_asm_806A5174.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80613448(Actor *, Actor *);     /* extern */
extern s16 D_global_asm_80744490;

void func_global_asm_806A5174(Actor *arg0, void *arg1, f32 arg2) {
    f32 sp7C;
    f32 sp78;
    s32 sp74;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    Actor *temp_a0_289;
    Actor *temp_a0_294;
    Actor *temp_a2_142;
    Actor_unk0 *var_v1_199;
    CharacterChange *temp_v0_355;
    CharacterChange *temp_v0_474;
    f32 temp_f0_544;
    f32 temp_f12_539;
    f32 temp_f14_542;
    f32 temp_f2_374;
    f32 temp_f2_403;
    f32 temp_f2_562;
    f32 temp_f6_459;
    f32 var_f0_360;
    f32 var_f0_389;
    f32 var_f10_485;
    f32 var_f10_517;
    f64 temp_f0_471;
    f64 temp_f0_512;
    f64 temp_f0_527;
    f64 temp_f14_495;
    f64 temp_f2_480;
    f64 var_f10_300;
    f64 var_f12_453;
    f64 var_f2_501;
    f64 var_f2_533;
    s32 temp_v0_216;
    u32 temp_v0_144;
    u8 temp_t8_297;

    sp74 = 0;
    temp_a2_142 = M2C_FIELD(arg1, Actor **, 4);
    temp_v0_144 = temp_a2_142->unk58;
    if (temp_v0_144 >= 0x7FU) {
        switch (temp_v0_144) {                      /* switch 1; irregular */
        case 0xFE:                                  /* switch 1 */
            sp74 = (s32) M2C_FIELD(temp_a2_142->AAD_as_array[2], u8 *, 0x2C);
            var_v1_199 = temp_a2_142->unk0;
            break;
        }
    } else if ((temp_v0_144 == 0x22) || (temp_v0_144 == 0x2E) || (temp_v0_144 == 0x7C) || (temp_v0_144 == 0x7D) || (temp_v0_144 == 0x7E)) {
    case 0x7F:                                      /* switch 1 */
    case 0xDA:                                      /* switch 1 */
    case 0x100:                                     /* switch 1 */
        M2C_FIELD(arg1, u8 *, 0x3C) = 1U;
        M2C_FIELD(arg1, f32 *, 0x24) = (f32) character_change_array[cc_player_index].unk270[2];
        M2C_FIELD(arg1, f32 *, 0x28) = (f32) character_change_array[cc_player_index].unk270[3];
        var_v1_199 = M2C_FIELD(arg1, Actor **, 4)->unk0;
    } else {
        if (temp_a2_142->unk0 != NULL) {
            temp_v0_216 = func_global_asm_80613448(temp_a2_142, temp_a2_142);
            switch (temp_v0_216) {                  /* switch 2 */
            case 0x11:                              /* switch 2 */
            case 0x12:                              /* switch 2 */
            case 0x1D:                              /* switch 2 */
            case 0x1F:                              /* switch 2 */
            case 0x2E:                              /* switch 2 */
            case 0x3D:                              /* switch 2 */
            case 0x45:                              /* switch 2 */
            case 0x5E:                              /* switch 2 */
            case 0x62:                              /* switch 2 */
                sp74 = 1;
                break;
            case 0x13:                              /* switch 2 */
            case 0x17:                              /* switch 2 */
            case 0x3E:                              /* switch 2 */
            case 0x56:                              /* switch 2 */
            case 0x65:                              /* switch 2 */
                sp74 = 2;
                break;
            case 0x35:                              /* switch 2 */
                sp74 = 3;
                break;
            case 0x1:                               /* switch 2 */
            case 0x2:                               /* switch 2 */
            case 0x3:                               /* switch 2 */
            case 0x4:                               /* switch 2 */
            case 0x5:                               /* switch 2 */
            case 0x6:                               /* switch 2 */
            case 0x7:                               /* switch 2 */
            case 0x8:                               /* switch 2 */
            case 0xA:                               /* switch 2 */
            case 0xB:                               /* switch 2 */
            case 0xC:                               /* switch 2 */
            case 0xD:                               /* switch 2 */
            case 0xE:                               /* switch 2 */
            case 0xF:                               /* switch 2 */
            case 0x10:                              /* switch 2 */
                sp74 = 6;
                break;
            case 0x18:                              /* switch 2 */
                sp74 = 9;
                break;
            }
        }
        var_v1_199 = M2C_FIELD(arg1, Actor **, 4)->unk0;
    }
    if ((var_v1_199 == NULL) && (M2C_FIELD(arg1, u8 *, 0x3C) == 0)) {
        M2C_FIELD(arg1, u8 *, 0x3C) = 1U;
        M2C_FIELD(arg1, f32 *, 0x24) = (f32) character_change_array[cc_player_index].unk270[0];
        M2C_FIELD(arg1, f32 *, 0x28) = (f32) character_change_array[cc_player_index].unk270[1];
    }
    if (M2C_FIELD(arg1, u8 *, 0x3C) == 0) {
        temp_a0_289 = M2C_FIELD(arg1, Actor **, 4);
        if (sp74 == 0) {
            sp68 = temp_a0_289->position.f[0];
            temp_a0_294 = M2C_FIELD(arg1, Actor **, 4);
            temp_t8_297 = temp_a0_294->unk15E;
            var_f10_300 = (f64) temp_t8_297;
            if ((s32) temp_t8_297 < 0) {
                var_f10_300 += 4294967296.0;
            }
            sp64 = (f32) ((f64) temp_a0_294->position.f[1] + (1.5 * var_f10_300));
            sp60 = M2C_FIELD(arg1, Actor **, 4)->position.f[2];
        } else {
            getBonePosition(temp_a0_289, sp74, &sp68, &sp64, &sp60);
        }
        if (func_global_asm_80626F8C(sp68, sp64, sp60, &sp7C, &sp78, 0, 1.0f, (s32) cc_player_index) != 0) {
            sp7C = M2C_FIELD(arg1, f32 *, 0x24);
            sp78 = M2C_FIELD(arg1, f32 *, 0x28);
        }
        temp_v0_355 = &character_change_array[cc_player_index];
        var_f0_360 = (f32) (temp_v0_355->unk270[0] - 0x64);
        if (sp7C < var_f0_360) {

        } else {
            var_f0_360 = sp7C;
            temp_f2_374 = (f32) (temp_v0_355->unk270[2] + 0x64);
            if (temp_f2_374 < sp7C) {
                var_f0_360 = temp_f2_374;
            }
        }
        sp7C = var_f0_360;
        var_f0_389 = (f32) (temp_v0_355->unk270[1] - 0x64);
        if (sp78 < var_f0_389) {

        } else {
            var_f0_389 = sp78;
            temp_f2_403 = (f32) (temp_v0_355->unk270[3] + 0x64);
            if (temp_f2_403 < sp78) {
                var_f0_389 = temp_f2_403;
            }
        }
        sp78 = var_f0_389;
        M2C_FIELD(arg1, f32 *, 0x24) = sp7C;
        M2C_FIELD(arg1, f32 *, 0x28) = sp78;
    }
    sp7C = M2C_FIELD(arg1, f32 *, 0x24);
    sp78 = M2C_FIELD(arg1, f32 *, 0x28);
    if (((f32) D_global_asm_80744490 * 0.5f) < sp7C) {
        sp7C = (f32) ((f64) sp7C - 131.1999969482422);
    } else {
        sp7C = (f32) ((f64) sp7C + 131.1999969482422);
    }
    var_f12_453 = (f64) sp78;
    if (var_f12_453 > 60.79999923706055) {
        temp_f6_459 = (f32) (var_f12_453 - 60.79999923706055);
        sp78 = temp_f6_459;
        var_f12_453 = (f64) temp_f6_459;
    }
    temp_f0_471 = (f64) sp7C;
    temp_v0_474 = &character_change_array[cc_player_index];
    temp_f2_480 = (f64) temp_v0_474->unk270[0] + 91.19999694824219 + 5.0;
    if (temp_f0_471 < temp_f2_480) {
        var_f10_485 = (f32) temp_f2_480;
    } else {
        temp_f14_495 = (f64) temp_v0_474->unk270[2] - 96.19999694824219;
        if (temp_f14_495 < temp_f0_471) {
            var_f2_501 = temp_f14_495;
        } else {
            var_f2_501 = temp_f0_471;
        }
        var_f10_485 = (f32) var_f2_501;
    }
    sp7C = var_f10_485;
    temp_f0_512 = (f64) temp_v0_474->unk270[1] + 60.79999923706055 + 5.0;
    if (var_f12_453 < temp_f0_512) {
        var_f10_517 = (f32) temp_f0_512;
    } else {
        temp_f0_527 = (f64) temp_v0_474->unk270[3] - 65.79999923706055;
        if (temp_f0_527 < var_f12_453) {
            var_f2_533 = temp_f0_527;
        } else {
            var_f2_533 = var_f12_453;
        }
        var_f10_517 = (f32) var_f2_533;
    }
    sp78 = var_f10_517;
    temp_f12_539 = M2C_FIELD(arg1, f32 *, 0x2C);
    temp_f14_542 = M2C_FIELD(arg1, f32 *, 0x30);
    temp_f0_544 = M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg1, f32 *, 0x2C) = (f32) (((sp7C - temp_f12_539) * arg2) + temp_f12_539);
    M2C_FIELD(arg1, f32 *, 0x30) = (f32) (((sp78 - temp_f14_542) * arg2) + temp_f14_542);
    arg0->position.f[0] = ((M2C_FIELD(arg1, f32 *, 0x2C) - temp_f0_544) * M2C_FIELD(arg1, f32 *, 0x20)) + temp_f0_544;
    temp_f2_562 = M2C_FIELD(arg1, f32 *, 0x28);
    arg0->position.f[1] = ((M2C_FIELD(arg1, f32 *, 0x30) - temp_f2_562) * M2C_FIELD(arg1, f32 *, 0x20)) + temp_f2_562;
}
#endif

void func_global_asm_806A57C0(AAD_global_asm_806A4DDC *arg0) {
    s32 var_v0;
    Struct806A57C0_2 *var_v1;

    var_v0 = 0;
    var_v1 = arg0->unkC;
    if ((var_v1 != NULL) && (var_v1->unkC->unk2 == 0)) {
        while (var_v1 != NULL) {
            var_v0 += var_v1->unk18;
            var_v1 = var_v1->next;
        }
        if (var_v0 < 79.7999954223632812) {
            arg0->unk14 = (79.7999954223632812 - var_v0) * 0.5;
        } else {
            arg0->unk14 = 6.0f;
        }
    }
}

void func_global_asm_806A5868(void) {
    AAD_global_asm_806A4DDC *aaD;
    f32 sp18;
    f32 var_f0;
    s32 var_v0_2;
    f32 temp;

    aaD = gCurrentActorPointer->additional_actor_data;
    sp18 = 0.05f;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        sp18 = 1.0f;
        aaD->unk34 = malloc(0x280);
        aaD->unk55 = 0;
    } else {
        if (!(aaD->unk55 & 1)) {
            if ((gCurrentActorPointer->control_state != 4) && (gCurrentActorPointer->control_state != 5)) {
                if (aaD->unk0 > 15.0) {
                    if (newly_pressed_input_copy & B_BUTTON) {
                        aaD->unk55 |= 1;
                    }
                    if (D_global_asm_807ECD58.button & Z_TRIG) {
                        aaD->unk55 |=  2;
                    } else {
                        aaD->unk55 &= 0xFFFD;
                    }
                    if (!(aaD->unk55 & 2) && (D_global_asm_807ECD58.button == A_BUTTON)) {
                        aaD->unk55 |= 4;
                    } else {
                        aaD->unk55 &= 0xFFFB;
                    }
                    if (aaD->unk55 & 1) {
                        func_global_asm_8061CB08();
                        gCurrentActorPointer->control_state = 5;
                    }
                }
            }
        }
    }
    aaD->unk38 += 0x14;
    aaD->unk3A += 0x32;
    switch (gCurrentActorPointer->control_state) {
        case 0:
            if (aaD->unk0 < 0x1E) {
                aaD->unk0++;
            } else {
                gCurrentActorPointer->control_state = 1;
                aaD->unk1D = D_global_asm_807503F0;
                func_global_asm_8070E808(gCurrentActorPointer, aaD->unk4);
                func_global_asm_806A57C0(aaD);
            }
            break;
        case 2:
            var_f0 = 2.0f;
            if (aaD->unk55 & 4) {
                temp = 3.0f;
                var_f0 = 2.0f * temp;
            } else if (aaD->unk55 & 2) {
                temp = 0.5f;
                var_f0 = 2.0f * temp;
            }
            if (!(var_f0 < aaD->unk18)) {
                var_f0 = aaD->unk18;
            }
            aaD->unk14 -= var_f0;
            aaD->unk18 -= var_f0;
            if (aaD->unk18 < 0.0001) {
                gCurrentActorPointer->control_state = 1;
            }
            break;
        case 4:
            if (aaD->unk1D) {
                aaD->unk1D -= MIN(0x33, aaD->unk1D);
            } else {
                if (aaD->unk0 != 0) {
                    if (aaD->unkC != 0) {
                        func_global_asm_8070DA28(aaD);
                    }
                    aaD->unk0--;
                } else {
                    gCurrentActorPointer->control_state = 5;
                }
            }
            break;
        case 5:
            func_global_asm_8070DA74(aaD->unk4);
            break;
    }
    if (gCurrentActorPointer->control_state != 5) {
        aaD->unk20 = aaD->unk0 * 0.03333333507f;
        func_global_asm_806A5174(gCurrentActorPointer, aaD, sp18);
        if (aaD->unk0 != 0) {
            func_global_asm_806A4DDC(gCurrentActorPointer);
            addActorToTextOverlayRenderArray(func_global_asm_806A4284, gCurrentActorPointer, 3);
        }
    }
}

void func_global_asm_806A5C60(Actor *arg0) {
    s32 var_a1;
    s32 j;
    s16 var_s3;
    s16 step;
    s32 i;

    i = 0;
    var_a1 = FALSE;
    var_s3 = 0;
    if ((cc_number_of_players < 2) && !(D_global_asm_807FBB64 & 0x4000)) {
        while (var_a1 == 0 && D_global_asm_80750400[i].unk0 != 0) {
            if (arg0->unk58 == D_global_asm_80750400[i].unk0) {
                var_a1 = TRUE;
            } else {
                i++;
            }
        }
        if (var_a1 != FALSE) {
            if (D_global_asm_80750400[i].unk4 != 0) {
                playSong(D_global_asm_80750400[i].unk4, 1.0f);
            }
            step = 0xFFF / D_global_asm_80750400[i].unk5;
            for (j = 0; j < D_global_asm_80750400[i].unk5; j++) {
                func_global_asm_806A5DF0(D_global_asm_80750400[i].unk2, arg0->x_position, arg0->y_position, arg0->z_position, var_s3, 1, -1, 0);
                var_s3 += step;
            }
        }
    }
}