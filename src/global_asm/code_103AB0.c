#include "common.h"

extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;
extern s16 D_global_asm_80744498; // upper left x rect
extern s16 D_global_asm_8074449C; // upper left y rect
extern s16 D_global_asm_807444A0; // lower right x rect
extern s16 D_global_asm_807444A4; // lower right y rect
extern s16 D_global_asm_807444A8;
extern s16 D_global_asm_807444AC;
extern s16 D_global_asm_807444B0;

extern f32 D_global_asm_80754CE8;

extern u8 D_global_asm_807FD890;
extern u16 D_global_asm_807FD892;
extern u8 D_global_asm_807FD894;
extern u8 D_global_asm_807FD895;
extern u8 D_global_asm_807FD896;
extern u8 D_global_asm_807FD897;
extern u8 D_global_asm_807FD898;
extern u8 D_global_asm_807FD899;

// .data
typedef struct Struct80754AF0 {
    f32 unk0;
    f32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    s8 unkC;
    // u8 padD[0x10 - 0xD];
} Struct80754AF0;
Struct80754AF0 D_global_asm_80754AF0[] = {
    { 1.0f,  1.0f,  0xFF, 0xFF, 0xFF, 0xFF, 3 },
    { 0.08f, 1.2f,  0xFA, 0xDC, 0xDC, 0xC8, 2 },
    { 0.8f,  1.0f,  0xFF, 0xFF, 0xFF, 0x32, 1 },
    { 0.5f,  0.8f,  0x64, 0xFF, 0xFF, 0x96, 0 },
    { 0.2f,  0.7f,  0xFF, 0xAF, 0xAF, 0x96, 2 },
    { 0.6f,  0.5f,  0xFF, 0xFA, 0xFA, 0xAF, 0 },
    { 0.1f,  0.45f, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { 0.1f,  0.42f, 0x96, 0xFF, 0xFF, 0xFF, 2 },
    { 0.1f,  0.38f, 0xFF, 0xC8, 0xC8, 0xFF, 2 },
    { 0.4f,  0.3f,  0x37, 0xF0, 0x28, 0x96, 2 },
    { 0.3f,  0.1f,  0xFF, 0x80, 0x80, 0x96, 2 },
    { 3.0f,  0.0f,  0x64, 0xFF, 0xFF, 0x4B, 1 },
    { 1.0f,  1.0f,  0xFF, 0x32, 0x00, 0xFF, 4 },
};
u8 D_global_asm_80754BC0 = 0;
typedef struct {
    s32 unk0;
    s32 unk4;
} Struct80754BC4_unk0;

typedef struct {
    Struct80754BC4_unk0 unk0[8];
} Struct80754BC4;

Struct80754BC4 D_global_asm_80754BC4 = {{
    { 6, 0x00000 },
    { 5, 0x20000 },
    { 4, 0x30000 },
    { 3, 0x38000 },
    { 2, 0x3C000 },
    { 1, 0x3E000 },
    { 0, 0x3F000 },
    { 0, 0x3F800 },
}};
Vtx D_global_asm_80754C08[] = {
    {{{ -128, -128, -10 }, 0x0000, { 0xC000, 0x4800 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 128,  -128, -10 }, 0x0000, { 0x4800, 0x4800 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 128,  128,  -10 }, 0x0000, { 0x4800, 0xC000 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ -128, 128,  -10 }, 0x0000, { 0xC000, 0xC000 }, { 0x00, 0x00, 0x00, 0x00 }}},
};
Vtx D_global_asm_80754C48[2][4] = {
    {
        {{{ 0,   0,   -10 }, 0, { 0, 0}, { 0x00, 0x00, 0x00, 0x00 }}},
        {{{ 320, 0,   -10 }, 0, { 0, 0}, { 0x00, 0x00, 0x00, 0x00 }}},
        {{{ 320, 240, -10 }, 0, { 0, 0}, { 0x00, 0x00, 0x00, 0x00 }}},
        {{{ 0,   240, -10 }, 0, { 0, 0}, { 0x00, 0x00, 0x00, 0x00 }}},
    },
    {
        {{{ 0,   0,   -10 }, 0, { 0, 0}, { 0x00, 0x00, 0x00, 0x00 }}},
        {{{ 320, 0,   -10 }, 0, { 0, 0}, { 0x00, 0x00, 0x00, 0x00 }}},
        {{{ 320, 240, -10 }, 0, { 0, 0}, { 0x00, 0x00, 0x00, 0x00 }}},
        {{{ 0,   240, -10 }, 0, { 0, 0}, { 0x00, 0x00, 0x00, 0x00 }}},
    }
};


s32 func_global_asm_80690F30(u16, s32 *, Actor*, s32, s32, s32, s32 *, s32 *, s32 *);

Gfx *func_global_asm_806FEDB0(Gfx *dl, u8 arg1) {
    gDPPipeSync(dl++);
    gSPViewport(dl++, osVirtualToPhysical(&character_change_array[arg1].unk250[D_global_asm_807444FC]));
    gDPSetScissor(
        dl++,
        G_SC_NON_INTERLACE,
        character_change_array[arg1].unk270[0],
        character_change_array[arg1].unk270[1],
        character_change_array[arg1].unk270[2],
        character_change_array[arg1].unk270[3]
    );
    gSPDisplayList(dl++, &D_1000118);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetRenderMode(dl++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    gSPMatrix(dl++, &D_2000080, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    return dl;
}

Gfx *func_global_asm_806FEF7C(Gfx *dl, Actor *arg1) {
    dl = func_global_asm_806FEDB0(dl, arg1->PaaD->unk1A4);
    gDPSetRenderMode(dl++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    gDPSetPrimColor(dl++, 0, 0, 0x00, 0x00, 0x00, 0xFF);

    return displayImage(dl, 0x3C, 3, 1, 0x40, 0x40, 0xA0, 0x78, 5.0f, 5.0f, 0, 0.001f);
}

Gfx *func_global_asm_806FF01C(Gfx *dl, Actor *arg1) {
    u8 playerIndex;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;

    playerIndex = arg1->PaaD->unk1A4;
    dl = func_global_asm_806FEDB0(dl, playerIndex);
    if (D_global_asm_807FD568->weapon & 2 && func_global_asm_806F8AD4(3, playerIndex) != 0 && func_global_asm_80690F30(2, &sp58, arg1, 1, 0, 0, &sp54, &sp50, &sp4C) != 0) {
        gDPSetPrimColor(dl++, 0, 0, 0x00, 0xC8, 0x00, 0xFF);
    } else {
        gDPSetPrimColor(dl++, 0, 0, 0xC8, 0x00, 0x00, 0xFF);
    }
    return displayImage(dl, 0x38, 3, 1, 0x40, 0x40, 0xA0, 0x78, 0.5f, 0.5f, 0x2D, 0.0f);
}

Gfx *func_global_asm_806FF144(Gfx *dl) {
    gDPSetPrimColor(dl++, 0, 0, 0x00, 0x00, 0x00, 0xFF);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetRenderMode(dl++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    gSPMatrix(dl++, &D_2000080, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    dl = displayImage(dl, 0x3A, 3, 1, 0x40, 0x40, 0x3E, 0x3E, 2.0f, 2.0f, 0, 0.0f);
    dl = displayImage(dl, 0x3A, 3, 1, 0x40, 0x40, D_global_asm_80744490 - 0x3E, 0x3E, 2.0f, 2.0f, 0x5A, 0.0f);
    dl = displayImage(dl, 0x3A, 3, 1, 0x40, 0x40, D_global_asm_80744490 - 0x3E, D_global_asm_80744494 - 0x3E, 2.0f, 2.0f, 0xB4, 0.0f);
    return displayImage(dl, 0x3A, 3, 1, 0x40, 0x40, 0x3E, D_global_asm_80744494 - 0x3E, 2.0f, 2.0f, 0x10E, 0.0f);
}

Gfx *func_global_asm_806FF32C(Gfx *dl, Actor *arg1) {
    return func_global_asm_806FF144(func_global_asm_806FEDB0(dl, arg1->PaaD->unk1A4));
}

Gfx *func_global_asm_806FF358(Gfx *dl, Actor *arg1) {
    PlayerAdditionalActorData *PaaD;

    PaaD = character_change_array->playerPointer->additional_actor_data;
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xC8);
    dl = displayImage(dl, 0x39U, 3, 1, 0x40, 0x40, 0x50, 0x50, 0.5f, 0.5f, 0, 0.0f);
    dl = displayImage(dl, 0x39U, 3, 1, 0x40, 0x40, 0xF0, 0x50, 0.5f, 0.5f, 0x5A, 0.0f);
    dl = displayImage(dl, 0x39U, 3, 1, 0x40, 0x40, 0xF0, 0xA0, 0.5f, 0.5f, 0xB4, 0.0f);
    dl = displayImage(dl, 0x39U, 3, 1, 0x40, 0x40, 0x50, 0xA0, 0.5f, 0.5f, 0x10E, 0.0f);
    dl = displayImage(dl, 0x3BU, 3, 1, 0x30, 0x30, 0xA0, 0x78, 1.0f, 1.0f, 0, 0.0f);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    if (!(PaaD->unk1F0 & 0x8000)) {
        if (PaaD->unk1EC == 2) {
            gDPSetPrimColor(dl++, 0, 0, 0xFF, 0x00, 0x00, 0xFF);
            dl = displayImage(dl, 0x43U, 3, 1, 0x40, 0x40, 0x118, 0x28, 0.5f, 0.5f, 0, 0.0f);
        } else if (PaaD->unk1EC == 1) {
            gDPSetPrimColor(dl++, 0, 0, 0x00, 0xFF, 0x00, 0xFF);
            dl = displayImage(dl, 0x2FU, 3, 1, 0x40, 0x40, 0x118, 0x28, 0.5f, 0.5f, 0, 0.0f);
        }
    }
    return dl;
}

Gfx *func_global_asm_806FF628(Gfx *dl, Actor *arg1) {
    PlayerAdditionalActorData *PaaD;

    PaaD = character_change_array->playerPointer->additional_actor_data;
    dl = func_global_asm_806FEDB0(dl, PaaD->unk1A4);
    if (PaaD->unk1EC == 2) {
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0x00, 0x00, 0x64);
        dl = displayImage(dl, 0x45, 3, 1, 0x40, 0x40, 0xA0, 0x78, 2.0f, 2.0f, 0, 0.0f);
    } else if (PaaD->unk1EC == 1) {
        gDPSetPrimColor(dl++, 0, 0, 0x00, 0xFF, 0x00, 0x64);
        dl = displayImage(dl, 0x44, 3, 1, 0x40, 0x40, 0xA0, 0x78, 2.0f, 2.0f, 0, 0.0f);
    }
    return dl;
}

Gfx *func_global_asm_806FF75C(Gfx* dl, Actor *arg1) {
    u8 temp_a2;
    s32 sp70;
    s32 var_v0;
    s32 sp68;
    s32 sp64;
    s32 sp60;

    var_v0 = 2;

    temp_a2 = arg1->PaaD->unk1A4;
    if (cc_number_of_players >= 2) {
        var_v0 = 3;
    }
    dl = func_global_asm_806FEDB0(dl, temp_a2);
    gDPSetPrimColor(dl++, 0, 0, 0x00, 0x00, 0x00, 0xFF);
    dl = displayImage(dl, 0x3AU, 3, 1, 0x40, 0x40, 0x100, 0x40, 3.0f, 2.0f, 0, 0.0f);
    dl = displayImage(dl, 0x3AU, 3, 1, 0x40, 0x40, 0x40, 0x40, 2.0f, 3.0f, 0x5A, 0.0f);
    dl = displayImage(dl, 0x3AU, 3, 1, 0x40, 0x40, 0x100, 0xB0, 2.0f, 3.0f, 0x10E, 0.0f);
    dl = displayImage(dl, 0x3AU, 3, 1, 0x40, 0x40, 0x40, 0xB0, 3.0f, 2.0f, 0xB4, 0.0f);
    dl = displayImage(dl, 0x3AU, 3, 1, 0x40, 0x40, 0x60, 0x60, 3.0f, 3.0f, 0, 0.0f);
    dl = displayImage(dl, 0x3AU, 3, 1, 0x40, 0x40, 0xE0, 0x60, 3.0f, 3.0f, 0x5A, 0.0f);
    dl = displayImage(dl, 0x3AU, 3, 1, 0x40, 0x40, 0xE0, 0x90, 3.0f, 3.0f, 0xB4, 0.0f);
    dl = displayImage(dl, 0x3AU, 3, 1, 0x40, 0x40, 0x60, 0x90, 3.0f, 3.0f, 0x10E, 0.0f);
    if ((func_global_asm_806F8AD4(3U, temp_a2)) && (func_global_asm_80690F30(var_v0, &sp70, arg1, 1, 0, 0, &sp68, &sp64, &sp60))) {
        gDPSetPrimColor(dl++, 0, 0, 0x00, 0xC8, 0x00, 0xFF);
    } else {
        gDPSetPrimColor(dl++, 0, 0, 0xC8, 0x00, 0x00, 0xFF);
    }
    gDPSetRenderMode(dl++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    return displayImage(dl, 0x38U, 3, 1, 0x40, 0x40, 0xA0, 0x78, 0.5f, 0.5f, 0x2D, 0.0f);
}

Gfx *func_global_asm_806FFB2C(Gfx *dl, Actor *arg1) {
    f32 sp3C;
    sp3C = arg1->control_state_progress * 1.4;
    dl = func_global_asm_806FEDB0(dl, arg1->PaaD->unk1A4);
    gDPSetRenderMode(dl++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    gDPSetPrimColor(dl++, 0, 0, 0x00, 0x00, 0x00, 0xFF);
    return displayImage(dl, 0x3C, 3, 1, 0x40, 0x40, 0xA0, 0x78, 5.0f, 5.0f, 0, sp3C);
}

// Hmm, weird m2c errors
#if 1 // NMDRAFT func_global_asm_806FFC04
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_806FFC04.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s16 func_global_asm_806FFC04(u16 arg0) {
    f32 temp_f0_109;
    f64 temp_f18_43;
    f64 var_f8_94;
    s32 temp_f4_47;
    s32 temp_t7_27;
    s32 temp_v1_15;
    s32 var_a0_71;

    temp_v1_15 = arg0 & 0xFFFF;
    temp_t7_27 = ((((s32) (temp_v1_15 & 0xF800) >> 0xB) & 0xFF) + (((s32) (temp_v1_15 & 0x7C0) >> 6) & 0xFF) + (((s32) (temp_v1_15 & 0x3E) >> 1) & 0xFF)) & 0xFFFF;
    if (temp_t7_27 >= 0x30) {
        temp_f18_43 = ((f64) (temp_t7_27 - 0x30) / 45.0) * 18.0;
        temp_f4_47 = (s32) temp_f18_43;
        if (M2C_ERROR(/* cfc1 */) & 0x78) {
            if (!(M2C_ERROR(/* cfc1 */) & 0x78)) {
                var_a0_71 = ((s32) (temp_f18_43 - 2147483648.0) | 0x80000000) & 0xFF;
            } else {
                goto block_4;
            }
        } else if (temp_f4_47 >= 0) {
            var_a0_71 = temp_f4_47 & 0xFF;
        } else {
block_4:
            var_a0_71 = -1 & 0xFF;
        }
    } else {
        var_a0_71 = 0;
    }
    var_f8_94 = (f64) temp_t7_27;
    if (temp_t7_27 < 0) {
        var_f8_94 += 4294967296.0;
    }
    temp_f0_109 = (f32) (var_f8_94 / 93.0);
    return ((((u32) ((28.0f * temp_f0_109) + 3.0f) & 0xFF) << 0xB) + (((u32) ((19.0f * temp_f0_109) + 3.0f) & 0xFF) << 6) + (var_a0_71 * 2) + (temp_v1_15 & 1)) & 0xFFFF;
}
#endif

s16 func_global_asm_806FFC04(u16);

s16 *func_global_asm_806FFEAC(s16 *arg0, s16 *arg1) {
    s16 i, j;

    for (i = 0; i < 0x40; i++) {
        for (j = 0; j < 0x20; j++) {
            *arg0 = func_global_asm_806FFC04(arg1[j + (i * D_global_asm_80744490)]);
            arg0++;
        }
    }
    return arg0;
}

void func_global_asm_806FFF5C(void) {
    // Texture, maybe pulling it into cache?
    getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0x138B, 1, 1);
}

extern s32 D_global_asm_80744470[];

u16 *func_global_asm_806FFF88(void) {
    u16 *sp34;
    s16 var_s3;
    u16 *temp_v0;
    u16 *var_s1;
    s32 var_s2;
    s16 var_s0;

    var_s3 = 7;
    if (gCurrentActorPointer->unk58 == ACTOR_UNKNOWN_217) {
        func_global_asm_806FFF5C();
        return;
    }
    temp_v0 = malloc(0xA000);
    sp34 = temp_v0;
    var_s1 = temp_v0;
    var_s2 = (D_global_asm_80744470[D_global_asm_807444FC] + (var_s3 * (16 * D_global_asm_80744490))) + 0xA0;
    var_s3 = 0;
    do {
        var_s0 = 0;
        do {
            var_s1 = func_global_asm_806FFEAC(var_s1, ((var_s0 << 1) << 5) + var_s2);
            var_s0 += 1;
        } while (var_s0 < 5);
        var_s2 += (D_global_asm_80744490 << 3) << 4;
        var_s3 += 1;
    } while (var_s3 < 2);

    return sp34;
}

// Haha what, some crazy one liner
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80700088)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_80700088.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80700088(f32 arg0, s32 arg1) {
    s32 temp_v1_2;

    temp_v1_2 = arg1 & 0xFFFF;
    return ((((u32) (((f32) (((s32) (temp_v1_2 & 0xF800) >> 0xB) - 0x1F) * arg0) + 31.0f) & 0xFF) << 0xB) + (((u32) (((f32) (((s32) (temp_v1_2 & 0x7C0) >> 6) - 0x1F) * arg0) + 31.0f) & 0xFF) << 6) + (((u32) (((f32) (((s32) (temp_v1_2 & 0x3E) >> 1) - 0x1F) * arg0) + 31.0f) & 0xFF) * 2) + (temp_v1_2 & 1)) & 0xFFFF;
}
#endif

s32 func_global_asm_80700088(f32 arg0, s32 arg1);

void func_global_asm_807002AC(u16 *arg0, s16 **arg1, f32 arg2) {
    s16 *temp_v0;
    s16 *var_s0;
    s16 i;

    temp_v0 = malloc(0xA000);
    *arg1 = temp_v0;
    func_global_asm_8061134C(temp_v0);
    var_s0 = *arg1;
    for (i = 0; i < 0x5000; i++) {
        *var_s0 = func_global_asm_80700088(arg2, *arg0++);
        var_s0++;
    }
}

#if 1 // NMDRAFT func_global_asm_8070033C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_8070033C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_80612970(f32 *, s32, s32, s32); /* extern */
extern M2C_UNK D_global_asm_807FD840;
extern M2C_UNK D_global_asm_807FD848;

void func_global_asm_8070033C(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, u32 arg7, u32 arg8, u32 arg9) {
    f32 sp84;
    f32 sp80;
    u8 sp7F;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp64;
    f32 sp58;
    Struct807FD808 *temp_v0_194;
    f32 temp_f0_110;
    f32 temp_f0_145;
    f32 temp_f14_108;
    f32 temp_f14_143;
    f32 temp_f2_107;
    f32 temp_f2_142;
    f32 var_f2_86;
    u8 var_v1_26;
    void *temp_a0_209;

    if ((s32) D_global_asm_80754BC0 < 2) {
        var_v1_26 = 1;
        if (arg6 != 0.0f) {
            sp70 = arg3 - arg0;
            sp74 = arg4 - arg1;
            sp78 = arg5 - arg2;
            sp7F = 1;
            func_global_asm_80612970(&sp58, subroutine_arg1, M2C_FIELD(&sp70, s32 *, 4), M2C_FIELD(&sp70, s32 *, 8));
            sp70 = character_change_array->look_at_eye[0] - arg0;
            sp74 = character_change_array->look_at_eye[1] - arg1;
            sp78 = character_change_array->look_at_eye[2] - arg2;
            func_global_asm_80612970(&sp64, subroutine_arg1, M2C_FIELD(&sp70, s32 *, 4), M2C_FIELD(&sp70, s32 *, 8));
            var_v1_26 = sp7F;
            var_f2_86 = (sp64 * sp58) + (sp68 * sp5C) + (sp6C * sp60);
            if ((f64) var_f2_86 < 0.0) {
                var_f2_86 = 0.0f;
            }
            if (var_f2_86 < arg6) {
                var_v1_26 = 0;
            }
        }
        if (var_v1_26 != 0) {
            temp_f2_107 = character_change_array->unk21C - arg0;
            temp_f14_108 = character_change_array->unk220 - arg1;
            temp_f0_110 = character_change_array->unk224 - arg2;
            if (sqrtf((temp_f0_110 * temp_f0_110) + ((temp_f2_107 * temp_f2_107) + (temp_f14_108 * temp_f14_108))) > 995.0f) {
                *(&D_global_asm_807FD848 + ((D_global_asm_807444FC * 0x24) + (D_global_asm_80754BC0 * 0xC))) = 995.0f;
            } else {
                temp_f2_142 = character_change_array->unk21C - arg0;
                temp_f14_143 = character_change_array->unk220 - arg1;
                temp_f0_145 = character_change_array->unk224 - arg2;
                *(&D_global_asm_807FD848 + ((D_global_asm_807444FC * 0x24) + (D_global_asm_80754BC0 * 0xC))) = sqrtf((temp_f0_145 * temp_f0_145) + ((temp_f2_142 * temp_f2_142) + (temp_f14_143 * temp_f14_143)));
            }
            func_global_asm_80626F8C(arg0, arg1, arg2, &sp84, &sp80, 0, 4.0f, 0);
            temp_v0_194 = &D_global_asm_807FD808[D_global_asm_80754BC0];
            temp_a0_209 = (D_global_asm_807444FC * 0x24) + (D_global_asm_80754BC0 * 0xC) + &D_global_asm_807FD840;
            M2C_FIELD(temp_a0_209, f32 *, 0) = (f32) ((f64) sp84 * 0.25);
            M2C_FIELD(temp_a0_209, f32 *, 4) = (f32) ((f64) sp80 * 0.25);
            temp_v0_194->position.f[0] = arg0;
            temp_v0_194->position.f[1] = arg1;
            temp_v0_194->position.f[2] = arg2;
            temp_v0_194->unkC.red = (u8) arg7;
            temp_v0_194->unkC.as_array[1] = (u8) arg8;
            temp_v0_194->unkC.as_array[2] = (u8) arg9;
            D_global_asm_80754BC0 += 1;
        }
    }
}
#endif

Gfx *func_global_asm_8070068C(Gfx *dl) {
    gSPMatrix(dl++, &D_2000100, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPViewport(dl++, osVirtualToPhysical(&character_change_array->unk250[D_global_asm_807444FC]));
    gDPSetScissor(
        dl++,
        G_SC_NON_INTERLACE,
        character_change_array[0].unk270[0],
        character_change_array[0].unk270[1],
        character_change_array[0].unk270[2],
        character_change_array[0].unk270[3]
    );
    return dl;
}

typedef struct Struct807FD808 {
    tuple_f position;
    rgba unkC;
} Struct807FD808;
Gfx* func_global_asm_80701098(Gfx*, Struct807FD808, u8);
extern u8 D_global_asm_80754BC0;

extern Struct807FD808 D_global_asm_807FD808[] ;
extern u8 D_global_asm_807FD838[][3];

Gfx* func_global_asm_807007B8(Gfx* dl) {
    s16 i;
    u8* temp_v1;
    u8 temp_v0;
    Struct807FD808 *temp_t2;

    if (D_global_asm_80754BC0 != 0) {
        gDPPipeSync(dl++);
        dl = func_global_asm_8070068C(dl);
        gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gDPPipeSync(dl++);
        gSPLoadGeometryMode(dl++, 0);
        gSPSetGeometryMode(dl++, G_SHADE | G_SHADING_SMOOTH);
        gDPSetCycleType(dl++, G_CYC_1CYCLE);
        gDPSetTexturePersp(dl++, G_TP_PERSP);
        gDPSetTextureFilter(dl++, G_TF_BILERP);
        gSPTexture(dl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        gDPSetRenderMode(dl++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
        gDPSetColorDither(dl++, G_CD_DISABLE);
        gDPSetAlphaDither(dl++, G_AD_DISABLE);
        for (i = 0; i < D_global_asm_80754BC0; i++) {
            if (D_global_asm_807FD838[D_global_asm_807444FC ^ 1][i]) {
                dl = func_global_asm_80701098(dl, D_global_asm_807FD808[i], D_global_asm_807FD838[D_global_asm_807444FC ^ 1][i]--);
            }
            
        }
        gDPSetColorDither(dl++, G_CD_MAGICSQ);
        gDPSetAlphaDither(dl++, G_AD_PATTERN);
    }
    return dl;
}


extern s16 *D_global_asm_8076A0A0;

s16 func_global_asm_807009F4(s16 arg0) {
    s16 temp_t8;
    s16 var_a1;
    s16 var_v0;

    var_v0 = 0;
    temp_t8 = 0x1FE;
    var_a1 = temp_t8;
    if (arg0 == -1) {
        return 0;
    }
    while (TRUE) {
        temp_t8 = (var_v0 + var_a1) / 2;
        if (arg0 < D_global_asm_8076A0A0[temp_t8]) {
            var_a1 = temp_t8 - 1;
        } else {
            var_v0 = temp_t8 + 1;
        }
        if ((arg0 >= D_global_asm_8076A0A0[temp_t8]) && (arg0 < D_global_asm_8076A0A0[temp_t8 + 1])) {
            return temp_t8 + 8;
        }
        if (var_a1 < var_v0) {
            return MAX(0, arg0 - 0x7C1B);
        }
    }
}


extern u16 *D_global_asm_8076A060;

u16 func_global_asm_80700AE4(s16 arg0, s16 arg1) {
    Struct80754BC4 sp18;
    u16 *new_var;
    u16 new_var3;
    u16 new_var2;
    u16 temp_a2;
    Struct80754BC4_unk0 *temp_t1;
    u32 new_var4;

    sp18 = D_global_asm_80754BC4;
    new_var3 = 7;
    new_var = D_global_asm_8076A060;
    if ((((arg0 < character_change_array->unk270[0]) || (character_change_array->unk270[2] < arg0)) || (arg1 < character_change_array->unk270[1])) || (character_change_array->unk270[3] < arg1)) {
        return 0xFFFF;
    }
    new_var += (D_global_asm_80744490 * arg1) + arg0;
    temp_a2 = new_var[0];
    new_var2 = (temp_a2 >> 0xD) & new_var3;
    temp_t1 = &sp18.unk0[new_var2];
    new_var4 = temp_t1->unk4 + ((((u16) (temp_a2 >> 2)) & 0x7FF) << temp_t1->unk0);
    return new_var4 >> 3;
}

#if 1 // NMDRAFT func_global_asm_80700BF4
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_80700BF4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s16 D_global_asm_807FD800;
extern s16 D_global_asm_807FD802;
extern s16 D_global_asm_807FD804;
extern s16 D_global_asm_807FD806;
extern M2C_UNK D_global_asm_807FD840;

void func_global_asm_80700BF4(void) {
    CharacterChange *temp_v1_169;
    Struct807FD610 *temp_v0_183;
    f32 temp_f0_63;
    f32 temp_f2_49;
    f64 var_f18_194;
    s16 temp_s1_187;
    s16 temp_s3_186;
    s16 var_a2_126;
    s32 temp_t4_245;
    s32 temp_t8_292;
    s32 var_s4_156;
    u8 temp_t2_185;
    u8 temp_t9_36;
    u8 var_v1_6;
    void *temp_a0_48;
    void *temp_s0_177;
    void *var_a1_33;

    var_v1_6 = D_global_asm_80754BC0;
    if (var_v1_6 != 0) {
        var_a1_33 = (D_global_asm_807444FC * 0x24) + &D_global_asm_807FD840;
        do {
            temp_t9_36 = var_v1_6 - 1;
            D_global_asm_80754BC0 = temp_t9_36;
            var_v1_6 = temp_t9_36 & 0xFF;
            temp_a0_48 = var_a1_33 + (var_v1_6 * 0xC);
            temp_f2_49 = M2C_FIELD(temp_a0_48, f32 *, 0);
            if (((f32) character_change_array->unk270[0] < temp_f2_49) && (temp_f2_49 < (f32) character_change_array->unk270[2])) {
                temp_f0_63 = M2C_FIELD(temp_a0_48, f32 *, 4);
                if (((f32) character_change_array->unk270[1] < temp_f0_63) && (temp_f0_63 < (f32) character_change_array->unk270[3]) && !(global_properties_bitfield & 2)) {
                    var_v1_6 = D_global_asm_80754BC0;
                    var_a1_33 = &D_global_asm_807FD840 + (D_global_asm_807444FC * 0x24);
                    if (M2C_FIELD((var_a1_33 + (var_v1_6 * 0xC)), f32 *, 8) < (f32) func_global_asm_807009F4(func_global_asm_80700AE4((s16) (s32) temp_f2_49, (s16) (s32) temp_f0_63))) {
                        D_global_asm_807FD838[D_global_asm_807444FC][var_v1_6] = 5;
                    }
                }
            }
        } while (var_v1_6 != 0);
    }
    var_a2_126 = func_global_asm_80700AE4(0xA0, 0xDC) == 0x7FFF;
    if (var_a2_126 == 0) {
        var_a2_126 = func_global_asm_80700AE4(0xC, 0x78) == 0x7FFF;
        if (var_a2_126 == 0) {
            var_a2_126 = func_global_asm_80700AE4(0x134, 0x78) == 0x7FFF;
        }
    }
    D_global_asm_807FD800 = var_a2_126;
    D_global_asm_807FD802 = func_global_asm_807009F4(func_global_asm_80700AE4(D_global_asm_807FD804, D_global_asm_807FD806));
    var_s4_156 = 0;
    if ((s32) cc_number_of_players > 0) {
        do {
            temp_v1_169 = &character_change_array[var_s4_156];
            if (temp_v1_169->does_player_exist != 0) {
                temp_s0_177 = temp_v1_169->playerPointer->AAD_as_array[0];
                temp_v0_183 = &D_global_asm_807FD610[var_s4_156];
                temp_t2_185 = temp_v0_183->unk30;
                temp_s3_186 = M2C_FIELD(temp_s0_177, s16 *, 0x110) - 0x14;
                temp_s1_187 = M2C_FIELD(temp_s0_177, s16 *, 0x10E) + temp_v0_183->unk2E;
                var_f18_194 = (f64) temp_t2_185;
                if ((s32) temp_t2_185 < 0) {
                    var_f18_194 += 4294967296.0;
                }
                temp_t4_245 = (u32) ((f64) 0x28 + (var_f18_194 / 1.5)) & 0xFFFF;
                M2C_FIELD(temp_s0_177, s16 *, 0x114) = func_global_asm_807009F4(func_global_asm_80700AE4(temp_s1_187, temp_s3_186));
                M2C_FIELD(temp_s0_177, s16 *, 0x116) = func_global_asm_807009F4(func_global_asm_80700AE4(temp_s1_187, M2C_FIELD(temp_s0_177, s16 *, 0x112)));
                M2C_FIELD(temp_s0_177, s16 *, 0x118) = func_global_asm_807009F4(func_global_asm_80700AE4((s16) (temp_s1_187 - temp_t4_245), temp_s3_186));
                M2C_FIELD(temp_s0_177, s16 *, 0x11A) = func_global_asm_807009F4(func_global_asm_80700AE4((s16) (temp_s1_187 + temp_t4_245), temp_s3_186));
            }
            temp_t8_292 = (var_s4_156 + 1) & 0xFF;
            var_s4_156 = temp_t8_292;
        } while (temp_t8_292 < (s32) cc_number_of_players);
    }
}
#endif

// Displaylist stuff
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80701098)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_80701098.s")
#else
Gfx* func_global_asm_80701098(Gfx* dl, Struct807FD808 arg1, u8 arg5) {
    tuple_f sp1B4;
    tuple_f sp1A8;
    tuple_f sp19C;
    tuple_f sp190;
    tuple_f sp184;
    tuple_f sp178;
    tuple_f sp16C;
    tuple_f sp160;
    f64 var_f0;
    f32 var_f20;
    s16 i;
    s32 pad2[17];
    f32 sp108;
    s32 pad3[4];
    f32 spF4;
    f32 spF0;
    f32 var_f24;
    f32 var_f26;
    s32 pad4[2];
    tuple_f spD0;
    tuple_f spC4;

    spF0 = arg5 / 5.0;
    func_global_asm_80612AD8(&sp160, arg1.position.x, arg1.position.y, arg1.position.z);
    func_global_asm_80612AD8(&sp178, character_change_array->unk21C, character_change_array->unk220, character_change_array->unk224);
    func_global_asm_80612AD8(&sp16C, character_change_array->unk234, character_change_array->unk238, character_change_array->unk23C);
    func_global_asm_80612840(&spD0, sp16C, sp178);
    func_global_asm_80612970(&sp19C, spD0);
    func_global_asm_80612910(&spD0, sp19C, 5000.0f);
    func_global_asm_806128A8(&sp1B4, sp178, spD0);
    func_global_asm_80612840(&spD0, sp160, sp178);
    func_global_asm_80612970(&sp190, spD0);
    var_f20 = MAX(0.00001, func_global_asm_80612A14(sp190, sp19C));
    func_global_asm_80612910(&spC4, sp190, 5000.0f);
    func_global_asm_80612910(&spD0, spC4, 1.0f / var_f20);
    func_global_asm_806128A8(&sp160, sp178, spD0);
    func_global_asm_80612840(&sp1A8, sp160, sp1B4);
    if (var_f20 < 0.0f) {
        return dl;
    } else {
        for (i = 0; i < 12; i++) {
            var_f0 = MAX(0.0, var_f20 - 0.75);
            var_f26 = var_f0 * 4.0;
            var_f24 = MAX(0.85, var_f26);
            switch (i) {
                case 11:
                    sp108 = 640.0f;
                    spF4 = 480.0f;
                    var_f0 = MAX(0.0, var_f20 - 0.9);
                    var_f26 = var_f0 * 10.0;
                    var_f24 = MAX(0.85, var_f26);
                    break;
                case 0:
                case 12:
                    var_f0 = MAX(0.0, var_f20 - 0.25);
                    var_f26 = var_f0 * 1.333;
                    var_f24 = MAX(0.85, var_f26);
                    func_global_asm_80626F8C(sp160.x, sp160.y, sp160.z, &sp108, &spF4, 0, 4.0f, 0);
                    break;
                default:
                    func_global_asm_80612910(&spD0, sp1A8, D_global_asm_80754AF0[i].unk4);
                    func_global_asm_806128A8(&sp184, sp1B4, spD0);
                    func_global_asm_80626F8C(sp184.x, sp184.y, sp184.z, &sp108, &spF4, 0, 4.0f, 0);
                    break;
            }
            gDPPipeSync(dl++);
            gDPSetPrimColor(dl++, 0, 0,
                (arg1.unkC.red / 255.0) * D_global_asm_80754AF0[i].unk8 * var_f24,
                (arg1.unkC.green / 255.0) * D_global_asm_80754AF0[i].unk9 * var_f24,
                (arg1.unkC.blue / 255.0) * D_global_asm_80754AF0[i].unkA * var_f24,
                D_global_asm_80754AF0[i].unkB * var_f26 * spF0);
            dl = displayImage(dl,
                D_global_asm_80754AF0[i].unkC + 0x4D,
                G_IM_FMT_IA, G_IM_SIZ_8b,
                0x40, 0x40,
                sp108, spF4,
                D_global_asm_80754AF0[i].unk0 * 4 * spF0, D_global_asm_80754AF0[i].unk0 * 4 * spF0,
                0, 0);
        }
        gDPPipeSync(dl++);
        if (var_f20 > 0.97) {
            dl = func_global_asm_80703374(dl, arg1.unkC.red, arg1.unkC.green, arg1.unkC.blue, (var_f20 - 0.97) * 33.0 * 128.0);
            gSPTexture(dl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
            gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);

        }
    }
    return dl;
}
#endif

void func_global_asm_80701C90(void) {
    D_global_asm_807FD890 = 1;
}

// Jumptable, displaylist stuff, doable
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80701CA0)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_80701CA0.s")
#else
Gfx *func_global_asm_80701CA0(Gfx *dl) {
    Vtx *quad;
    CameraPaad* camera_paad;
    PlayerAdditionalActorData* player_aad;
    f32 var_f2;
    u8 spC3;
    u8 var_fp;
    s8 spBA;
    u8 i;
    Mtx* sp6C;
    Mtx* sp68;

    spC3 = FALSE;
    var_fp = 0x64;
    spBA = FALSE;
    switch (current_map) {
        case MAP_GALLEON_MERMAID:
            spBA = TRUE;
            goto block_12;
        case MAP_GALLEON_SUBMARINE:
        case MAP_GALLEON_SHIPWRECK_DIDDY_LANKY_CHUNKY:
        case MAP_GALLEON_SHIPWRECK_DK_TINY:
        case MAP_GALLEON_SHIPWRECK_LANKY_TINY:
            return dl;
        case MAP_GALLEON:
            if (((character_change_array->chunk == 9) || (character_change_array->chunk == 0xA)) && (isFlagSet(0x9C, 0U))) {
                return dl;
            }
        default:
    block_12:
            for (i = 0; i < cc_number_of_players; i++) {
                if (character_change_array[i].does_player_exist) {
                    player_aad = character_change_array[i].playerPointer->PaaD;
                    camera_paad = player_aad->unk104->CaaD;
                    if (spBA || (
                        character_change_array[i].unk2E8 && 
                        (character_change_array[i].unk220 < (character_change_array[i].unk24C + 3.0f))
                    )) {
                        spC3 = TRUE;
                        // Water tint quad (the recomp replaced it with a fill rectangle).
                        quad = malloc(sizeof(Vtx) * 4);
                        func_global_asm_8061134C(quad);
                        quad[0].v.ob[0] = character_change_array[i].unk270[0];
                        quad[0].v.ob[1] = character_change_array[i].unk270[1];
                        quad[0].v.ob[2] = -10;
                        quad[1].v.ob[0] = character_change_array[i].unk270[2];
                        quad[1].v.ob[1] = character_change_array[i].unk270[1];
                        quad[1].v.ob[2] = -10;
                        quad[2].v.ob[0] = character_change_array[i].unk270[2];
                        quad[2].v.ob[1] = character_change_array[i].unk270[3];
                        quad[2].v.ob[2] = -10;
                        quad[3].v.ob[0] = character_change_array[i].unk270[0];
                        quad[3].v.ob[1] = character_change_array[i].unk270[3];
                        quad[3].v.ob[2] = -10;
                        gDPPipeSync(dl++);
                        dl = func_global_asm_805FCFD8(dl);
                        gDPSetScissor(dl++, G_SC_NON_INTERLACE,
                            D_global_asm_80744498,
                            D_global_asm_8074449C,
                            D_global_asm_807444A0,
                            D_global_asm_807444A4);
                        gDPSetRenderMode(dl++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
                        gDPSetCombineMode(dl++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
                        var_f2 = character_change_array[i].unk24C - character_change_array[i].unk220;
                        switch (current_map) {
                            case MAP_GALLEON:
                                var_f2 *= 0.07;
                                break;
                            case MAP_GALLEON_TREASURE_CHEST:
                                var_fp = 50;
                                var_f2 *= 0.07;
                                break;
                            case MAP_GALLEON_PUFFTOSS:
                                var_fp = 50;
                            default:
                                var_f2 *= 0.4;
                                break;
                        }
                        if (var_f2 > 80.0f) {
                            var_f2 = 80.0f;
                        }
                        if (D_global_asm_807FD890) {
                            player_aad->unk1E8 = var_f2;
                        } else {
                            player_aad->unk1E8 += ((var_f2 - player_aad->unk1E8) * 0.05);
                            var_f2 = (u8) player_aad->unk1E8;
                        }
                        gDPSetPrimColor(dl++, 0, 0, 0x00, 0x00, 0x3C, (u8)(var_fp + var_f2));
                        gDPSetCycleType(dl++, G_CYC_1CYCLE);
                        gSPMatrix(dl++, &D_2000080, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
                        gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                        gSPVertex(dl++, osVirtualToPhysical(quad), 4, 0);
                        gSP2Triangles(dl++, 0, 1, 2, 0, 0, 2, 3, 0);
                        gDPPipeSync(dl++);
                    }
                    character_change_array[i].unk2E8 = camera_paad->unkFA;
                    character_change_array[i].unk24C = camera_paad->unk90;
                }
            }
            if (spC3) {
                gSPMatrix(dl++, &D_2000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
                gSPMatrix(dl++, &D_2000200, G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
                gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                D_global_asm_807FD890 = 0;
            } else {
                D_global_asm_807FD890 = 1;
            }
            break;
    }
    return dl;
}
#endif

// TODO: Is this signature correct?
void func_global_asm_807024E0(Gfx**, void*, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);

void func_global_asm_807023E8(Gfx **dl, void *texture, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 argA, f32 argB, f32 argC) {
    func_global_asm_807024E0(dl, texture, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, argA, argB, argC, 1, 0x10, 0, 0);
}

void func_global_asm_80702464(Gfx **dl, void *texture, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 argA, f32 argB, f32 argC, u8 argD, u8 argE) {
    func_global_asm_807024E0(dl, texture, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, argA, argB, argC, argD, argE, 0, 0);
}

// Displaylist stuff
#if 1 // NMDRAFT func_global_asm_807024E0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_807024E0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_807024E0(Gfx **arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, f32 arg11, f32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16) {
    s32 unksp1CA; /* m2c: undeclared stack slot */
    s32 unksp6A; /* m2c: undeclared stack slot */
    s32 unksp7E; /* m2c: undeclared stack slot */
    s32 unksp82; /* m2c: undeclared stack slot */
    s32 unksp8A; /* m2c: undeclared stack slot */
    s32 sp1D0;
    s32 sp1C8;
    s32 sp1C4;
    u32 sp18C;
    u32 sp184;
    u8 sp183;
    s32 spDC;
    s32 spD8;
    s32 spD4;
    u32 spD0;
    u32 spCC;
    u32 spC8;
    u32 spC4;
    u32 spC0;
    s32 spBC;
    u32 spB4;
    s32 spB0;
    u32 spAC;
    s32 spA8;
    u32 sp90;
    u32 sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp68;
    s32 sp64;
    Gfx *temp_s0_30;
    Gfx *temp_s0_409;
    Gfx *temp_s0_415;
    Gfx *temp_s0_431;
    Gfx *temp_s0_441;
    Gfx *temp_s0_446;
    Gfx *temp_s0_492;
    Gfx *temp_s0_498;
    Gfx *temp_s0_514;
    Gfx *temp_s0_524;
    Gfx *temp_s0_529;
    Gfx *temp_s0_575;
    Gfx *temp_s0_581;
    Gfx *temp_s0_597;
    Gfx *temp_s0_607;
    Gfx *temp_s0_612;
    Gfx *temp_s0_655;
    Gfx *temp_s0_667;
    Gfx *temp_s0_680;
    Gfx *temp_s0_693;
    Gfx *temp_s0_698;
    Gfx *temp_s0_932;
    Gfx *temp_s0_939;
    Gfx *var_s0_110;
    Gfx *var_s0_235;
    Gfx *var_s0_451;
    Struct80704130 *temp_s2_758;
    Struct80704130 *temp_s2_837;
    Struct80704130 *temp_s2_881;
    Struct80704130 *temp_v0_224;
    Struct80704130 *var_s2_226;
    f32 temp_f0_237;
    f32 temp_f20_765;
    f32 temp_f6_8;
    f64 temp_f0_297;
    s16 temp_s6_819;
    s16 temp_v1_313;
    s32 temp_a1_434;
    s32 temp_a1_517;
    s32 temp_a1_600;
    s32 temp_a2_657;
    s32 temp_a3_659;
    s32 temp_f6_818;
    s32 temp_f8_766;
    s32 temp_t2_414;
    s32 temp_t2_497;
    s32 temp_t2_580;
    s32 temp_t6_509;
    s32 temp_t7_521;
    s32 temp_t7_685;
    s32 temp_t8_438;
    s32 temp_t8_604;
    s32 temp_t8_672;
    s32 temp_t9_426;
    s32 temp_t9_592;
    s32 temp_v0_286;
    s32 temp_v0_348;
    s32 temp_v0_391;
    s32 temp_v0_473;
    s32 temp_v0_556;
    s32 temp_v0_639;
    s32 temp_v1_350;
    s32 temp_v1_423;
    s32 temp_v1_506;
    s32 temp_v1_589;
    s32 var_a1_248;
    s32 var_s5_48;
    s32 var_t1_354;
    s32 var_t5_372;
    u32 temp_s1_171;
    u32 temp_s3_69;
    u32 temp_t7_166;
    u32 temp_t8_164;
    u32 temp_v1_359;
    u32 var_ra_380;
    u32 var_s4_129;
    u32 var_s5_272;
    u32 var_t0_365;
    u32 var_v0_236;
    u8 var_s6_32;

    temp_f6_8 = arg9 * 32.0f;
    temp_s0_30 = *arg0;
    var_s6_32 = 1;
    if (M2C_ERROR(/* cfc1 */) & 0x78) {
        if (!(M2C_ERROR(/* cfc1 */) & 0x78)) {
            var_s5_48 = (s32) (temp_f6_8 - 2.1474836e9f) | 0x80000000;
        } else {
            goto block_3;
        }
    } else {
        var_s5_48 = (s32) temp_f6_8;
        if (var_s5_48 < 0) {
block_3:
            var_s5_48 = -1;
        }
    }
    sp18C = (u32) var_s5_48;
    temp_s3_69 = (u32) (arg10 * 32.0f);
    sp184 = temp_s3_69;
    if ((u32) arg3 >= 0x201U) {
        temp_s0_30->words.w1 = -1U;
        temp_s0_30->words.w0 = 0xD7000002;
        var_s0_110 = temp_s0_30 + 8;
        var_s6_32 = 0;
    } else {
        temp_s0_30->words.w0 = 0xD7000002;
        temp_s0_30->words.w1 = 0x80008000;
        var_s0_110 = temp_s0_30 + 8;
    }
    var_s4_129 = (u32) (arg7 * 32.0f);
    temp_t8_164 = arg5 << 5;
    spC0 = temp_t8_164;
    temp_t7_166 = arg6 << 5;
    temp_s1_171 = (u32) (arg8 * 32.0f);
    spC4 = temp_t7_166;
    temp_v0_224 = malloc(((((u32) (var_s5_48 - var_s4_129) / temp_t8_164) + 1) * (((u32) (temp_s3_69 - temp_s1_171) / temp_t7_166) + 1)) << 6);
    var_s2_226 = temp_v0_224;
    func_global_asm_8061134C(temp_v0_224);
    var_s0_110->words.w0 = 0xE7000000;
    var_s0_110->words.w1 = 0;
    var_s0_235 = var_s0_110 + 8;
    var_v0_236 = temp_s1_171;
    temp_f0_237 = (f32) (u8) arg13;
    var_a1_248 = (s32) (temp_f0_237 * arg12);
    if (temp_s1_171 < temp_s3_69) {
        spDC = (s32) (u8) arg13;
        spC8 = temp_s3_69;
        spCC = (u32) var_s5_48;
        sp183 = var_s6_32;
        spD4 = (u8) arg13 * arg6;
        spBC = (s32) (temp_f0_237 * arg11);
        do {
            var_s5_272 = var_s4_129;
            sp1C8 = spBC;
            if (var_s4_129 < spCC) {
                sp1C4 = var_a1_248;
                sp1D0 = (s32) var_v0_236;
                temp_v0_286 = (s32) var_v0_236 >> 5;
                spB0 = temp_v0_286 - 1;
                spD8 = spDC * arg5;
                spAC = temp_v0_286 + arg6;
                temp_f0_297 = (f64) (f32) var_v0_236 - 16.0;
                spD0 = var_s4_129;
                spA8 = (s32) (u8) arg14;
                sp90 = (spCC >> 5) - 1;
                temp_v1_313 = var_a1_248 + spD4;
                sp8C = (spC8 >> 5) - 1;
                sp80 = (s32) temp_v1_313;
                sp84 = (s32) temp_v1_313;
                sp78 = (s32) (s16) (s32) ((f32) temp_f0_297 + (f32) spC4);
                sp68 = (s32) (s16) var_a1_248;
                sp64 = (s32) (s16) (s32) (f32) temp_f0_297;
                do {
                    temp_v0_348 = (s32) var_s5_272 >> 5;
                    temp_v1_350 = temp_v0_348 - 1;
                    if (temp_v1_350 > 0) {
                        var_t1_354 = temp_v1_350;
                    } else {
                        var_t1_354 = 0;
                    }
                    temp_v1_359 = temp_v0_348 + arg5;
                    if (temp_v1_359 < sp90) {
                        var_t0_365 = temp_v1_359;
                    } else {
                        var_t0_365 = sp90;
                    }
                    if (spB0 > 0) {
                        var_t5_372 = spB0;
                    } else {
                        var_t5_372 = 0;
                    }
                    if (spAC < sp8C) {
                        var_ra_380 = spAC;
                    } else {
                        var_ra_380 = sp8C;
                    }
                    if (spA8 == 8) {
                        temp_v0_391 = (arg2 & 7) << 0x15;
                        var_s0_235->words.w0 = temp_v0_391 | 0xFD000000 | 0x80000 | ((arg3 - 1) & 0xFFF);
                        var_s0_235->words.w1 = (u32) arg1;
                        temp_s0_409 = var_s0_235 + 8;
                        temp_t2_414 = temp_v0_391 | 0xF5000000 | 0x80000 | ((((s32) ((var_t0_365 - var_t1_354) + 8) >> 3) & 0x1FF) << 9);
                        temp_s0_415 = temp_s0_409 + 8;
                        temp_s0_409->words.w1 = 0x07080200;
                        M2C_FIELD(var_s0_235, s32 *, 8) = temp_t2_414;
                        M2C_FIELD(temp_s0_409, s32 *, 8) = 0xE6000000;
                        temp_v1_423 = ((var_t1_354 * 4) & 0xFFF) << 0xC;
                        temp_t9_426 = (var_t5_372 * 4) & 0xFFF;
                        temp_s0_415->words.w1 = 0;
                        temp_s0_431 = temp_s0_415 + 8;
                        temp_a1_434 = ((var_t0_365 * 4) & 0xFFF) << 0xC;
                        M2C_FIELD(temp_s0_415, s32 *, 8) = (s32) (temp_v1_423 | 0xF4000000 | temp_t9_426);
                        temp_t8_438 = (var_ra_380 * 4) & 0xFFF;
                        temp_s0_441 = temp_s0_431 + 8;
                        temp_s0_431->words.w1 = temp_a1_434 | 0x07000000 | temp_t8_438;
                        temp_s0_446 = temp_s0_441 + 8;
                        M2C_FIELD(temp_s0_431, s32 *, 8) = 0xE7000000;
                        var_s0_451 = temp_s0_446 + 8;
                        temp_s0_441->words.w1 = 0;
                        temp_s0_446->words.w1 = 0x80200;
                        M2C_FIELD(temp_s0_441, s32 *, 8) = temp_t2_414;
                        var_s0_451->words.w1 = temp_a1_434 | temp_t8_438;
                        M2C_FIELD(temp_s0_446, s32 *, 8) = (s32) (temp_v1_423 | 0xF2000000 | temp_t9_426);
                        goto block_32;
                    }
                    if (spA8 == 0x10) {
                        temp_v0_473 = (arg2 & 7) << 0x15;
                        var_s0_235->words.w0 = temp_v0_473 | 0xFD000000 | 0x100000 | ((arg3 - 1) & 0xFFF);
                        var_s0_235->words.w1 = (u32) arg1;
                        temp_s0_492 = var_s0_235 + 8;
                        temp_t2_497 = temp_v0_473 | 0xF5000000 | 0x100000 | ((((s32) (((var_t0_365 - var_t1_354) * 2) + 9) >> 3) & 0x1FF) << 9);
                        temp_s0_498 = temp_s0_492 + 8;
                        temp_s0_492->words.w1 = 0x07080200;
                        M2C_FIELD(var_s0_235, s32 *, 8) = temp_t2_497;
                        M2C_FIELD(temp_s0_492, s32 *, 8) = 0xE6000000;
                        temp_v1_506 = ((var_t1_354 * 4) & 0xFFF) << 0xC;
                        temp_t6_509 = (var_t5_372 * 4) & 0xFFF;
                        temp_s0_498->words.w1 = 0;
                        temp_s0_514 = temp_s0_498 + 8;
                        temp_a1_517 = ((var_t0_365 * 4) & 0xFFF) << 0xC;
                        M2C_FIELD(temp_s0_498, s32 *, 8) = (s32) (temp_v1_506 | 0xF4000000 | temp_t6_509);
                        temp_t7_521 = (var_ra_380 * 4) & 0xFFF;
                        temp_s0_524 = temp_s0_514 + 8;
                        temp_s0_514->words.w1 = temp_a1_517 | 0x07000000 | temp_t7_521;
                        temp_s0_529 = temp_s0_524 + 8;
                        M2C_FIELD(temp_s0_514, s32 *, 8) = 0xE7000000;
                        var_s0_451 = temp_s0_529 + 8;
                        temp_s0_524->words.w1 = 0;
                        temp_s0_529->words.w1 = 0x80200;
                        M2C_FIELD(temp_s0_524, s32 *, 8) = temp_t2_497;
                        var_s0_451->words.w1 = temp_a1_517 | temp_t7_521;
                        M2C_FIELD(temp_s0_529, s32 *, 8) = (s32) (temp_v1_506 | 0xF2000000 | temp_t6_509);
                        goto block_32;
                    }
                    if (spA8 == 0x20) {
                        temp_v0_556 = (arg2 & 7) << 0x15;
                        var_s0_235->words.w0 = temp_v0_556 | 0xFD000000 | 0x180000 | ((arg3 - 1) & 0xFFF);
                        var_s0_235->words.w1 = (u32) arg1;
                        temp_s0_575 = var_s0_235 + 8;
                        temp_t2_580 = temp_v0_556 | 0xF5000000 | 0x180000 | ((((s32) (((var_t0_365 - var_t1_354) * 2) + 9) >> 3) & 0x1FF) << 9);
                        temp_s0_581 = temp_s0_575 + 8;
                        temp_s0_575->words.w1 = 0x07080200;
                        M2C_FIELD(var_s0_235, s32 *, 8) = temp_t2_580;
                        M2C_FIELD(temp_s0_575, s32 *, 8) = 0xE6000000;
                        temp_v1_589 = ((var_t1_354 * 4) & 0xFFF) << 0xC;
                        temp_t9_592 = (var_t5_372 * 4) & 0xFFF;
                        temp_s0_581->words.w1 = 0;
                        temp_s0_597 = temp_s0_581 + 8;
                        temp_a1_600 = ((var_t0_365 * 4) & 0xFFF) << 0xC;
                        M2C_FIELD(temp_s0_581, s32 *, 8) = (s32) (temp_v1_589 | 0xF4000000 | temp_t9_592);
                        temp_t8_604 = (var_ra_380 * 4) & 0xFFF;
                        temp_s0_607 = temp_s0_597 + 8;
                        temp_s0_597->words.w1 = temp_a1_600 | 0x07000000 | temp_t8_604;
                        temp_s0_612 = temp_s0_607 + 8;
                        M2C_FIELD(temp_s0_597, s32 *, 8) = 0xE7000000;
                        var_s0_451 = temp_s0_612 + 8;
                        temp_s0_607->words.w1 = 0;
                        temp_s0_612->words.w1 = 0x80200;
                        M2C_FIELD(temp_s0_607, s32 *, 8) = temp_t2_580;
                        var_s0_451->words.w1 = temp_a1_600 | temp_t8_604;
                        M2C_FIELD(temp_s0_612, s32 *, 8) = (s32) (temp_v1_589 | 0xF2000000 | temp_t9_592);
                        goto block_32;
                    }
                    if (spA8 == 4) {
                        temp_v0_639 = (arg2 & 7) << 0x15;
                        var_s0_235->words.w0 = temp_v0_639 | 0xFD000000 | 0x80000 | ((((u32) arg3 >> 1) - 1) & 0xFFF);
                        temp_s0_655 = var_s0_235 + 8;
                        temp_a2_657 = temp_v0_639 | 0xF5000000;
                        temp_a3_659 = (((s32) (((s32) ((var_t0_365 - var_t1_354) + 1) >> 1) + 7) >> 3) & 0x1FF) << 9;
                        var_s0_235->words.w1 = (u32) arg1;
                        temp_s0_655->words.w1 = 0x07080200;
                        M2C_FIELD(var_s0_235, s32 *, 8) = (s32) (temp_a2_657 | 0x80000 | temp_a3_659);
                        temp_s0_667 = temp_s0_655 + 8;
                        temp_t8_672 = (var_t5_372 * 4) & 0xFFF;
                        M2C_FIELD(temp_s0_655, s32 *, 8) = 0xE6000000;
                        temp_s0_680 = temp_s0_667 + 8;
                        temp_s0_667->words.w1 = 0;
                        temp_t7_685 = (var_ra_380 * 4) & 0xFFF;
                        M2C_FIELD(temp_s0_667, s32 *, 8) = (s32) ((((var_t1_354 * 2) & 0xFFF) << 0xC) | 0xF4000000 | temp_t8_672);
                        temp_s0_693 = temp_s0_680 + 8;
                        temp_s0_680->words.w1 = (((var_t0_365 * 2) & 0xFFF) << 0xC) | 0x07000000 | temp_t7_685;
                        M2C_FIELD(temp_s0_680, s32 *, 8) = 0xE7000000;
                        temp_s0_698 = temp_s0_693 + 8;
                        temp_s0_693->words.w1 = 0;
                        M2C_FIELD(temp_s0_693, s32 *, 8) = (s32) (temp_a2_657 | temp_a3_659);
                        temp_s0_698->words.w1 = 0x80200;
                        var_s0_451 = temp_s0_698 + 8;
                        M2C_FIELD(temp_s0_698, s32 *, 8) = (s32) ((((var_t1_354 * 4) & 0xFFF) << 0xC) | 0xF2000000 | temp_t8_672);
                        var_s0_451->words.w1 = (((var_t0_365 * 4) & 0xFFF) << 0xC) | temp_t7_685;
block_32:
                        var_s0_235 = var_s0_451 + 8;
                    }
                    if ((u8) arg15 != 0) {
                        if ((var_s5_272 == spD0) && ((u8) arg15 == 1)) {
                            func_global_asm_80704130(var_s2_226, 0xFFU, 0xFFU, 0xFFU, 0U, 0U);
                        } else {
                            func_global_asm_80704130(var_s2_226, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0U);
                        }
                    }
                    if (arg16 != 0) {
                        ((M2C_UNK (*)(s32, s32, Struct80704130 *)) arg16)(sp1C8, sp1C4, var_s2_226);
                    }
                    temp_s2_758 = var_s2_226 + 0x10;
                    sp88 = (s32) unksp1CA;
                    temp_f20_765 = (f32) ((f64) (f32) var_s5_272 - 16.0);
                    temp_f8_766 = (s32) temp_f20_765;
                    sp7C = (s32) (s16) temp_f8_766;
                    func_global_asm_80704444((GlobalASMStruct3 *) var_s2_226, unksp1CA, unksp6A, (s16) temp_f8_766, (s16) sp64, (u8) (s32) sp183);
                    if ((u8) arg15 != 0) {
                        if (((u32) (var_s5_272 + spC0) >= spCC) && ((u8) arg15 == 2)) {
                            func_global_asm_80704130(temp_s2_758, 0xFFU, 0xFFU, 0xFFU, 0U, 0U);
                        } else {
                            func_global_asm_80704130(temp_s2_758, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0U);
                        }
                    }
                    spB4 = var_s5_272 + spC0;
                    if (arg16 != 0) {
                        ((M2C_UNK (*)(s16, s32, Struct80704130 *)) arg16)((s16) (sp1C8 + spD8), sp1C4, temp_s2_758);
                    }
                    temp_f6_818 = (s32) (temp_f20_765 + (f32) spC0);
                    temp_s6_819 = sp1C8 + spD8;
                    temp_s2_837 = temp_s2_758 + 0x10;
                    func_global_asm_80704444((GlobalASMStruct3 *) temp_s2_758, temp_s6_819, unksp6A, (s16) temp_f6_818, (s16) sp64, (u8) (s32) sp183);
                    if ((u8) arg15 != 0) {
                        if ((spB4 >= spCC) && ((u8) arg15 == 2)) {
                            func_global_asm_80704130(temp_s2_837, 0xFFU, 0xFFU, 0xFFU, 0U, 0U);
                        } else {
                            func_global_asm_80704130(temp_s2_837, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0U);
                        }
                    }
                    if (arg16 != 0) {
                        ((M2C_UNK (*)(s16, s32, Struct80704130 *)) arg16)(temp_s6_819, sp84, temp_s2_837);
                    }
                    temp_s2_881 = temp_s2_837 + 0x10;
                    func_global_asm_80704444((GlobalASMStruct3 *) temp_s2_837, temp_s6_819, unksp82, (s16) temp_f6_818, (s16) sp78, (u8) (s32) sp183);
                    if ((u8) arg15 != 0) {
                        if ((var_s5_272 == spD0) && ((u8) arg15 == 1)) {
                            func_global_asm_80704130(temp_s2_881, 0xFFU, 0xFFU, 0xFFU, 0U, 0U);
                        } else {
                            func_global_asm_80704130(temp_s2_881, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0U);
                        }
                    }
                    if (arg16 != 0) {
                        ((M2C_UNK (*)(s32, s32, Struct80704130 *)) arg16)(sp1C8, sp84, temp_s2_881);
                    }
                    var_s2_226 = temp_s2_881 + 0x10;
                    func_global_asm_80704444((GlobalASMStruct3 *) temp_s2_881, unksp8A, unksp82, unksp7E, (s16) sp78, (u8) (s32) sp183);
                    var_s0_235->words.w0 = 0x01004008;
                    temp_s0_932 = var_s0_235 + 8;
                    var_s0_235->words.w1 = osVirtualToPhysical(var_s2_226 - 0x40);
                    temp_s0_939 = temp_s0_932 + 8;
                    temp_s0_932->words.w1 = 0x406;
                    M2C_FIELD(var_s0_235, s32 *, 8) = 0x06000204;
                    M2C_FIELD(temp_s0_932, s32 *, 8) = 0xE7000000;
                    temp_s0_939->words.w1 = 0;
                    var_s5_272 = spB4;
                    sp1C8 = (s32) temp_s6_819;
                    var_s0_235 = temp_s0_939 + 8;
                } while (var_s5_272 < sp18C);
                var_s4_129 = spD0;
                var_a1_248 = sp1C4;
                var_v0_236 = (u32) sp1D0;
            }
            var_v0_236 += spC4;
            var_a1_248 += spD4;
        } while (var_v0_236 < sp184);
    }
    *arg0 = var_s0_235;
}
#endif

Gfx *func_global_asm_80703374(Gfx *dl, u8 r, u8 g, u8 b, u8 a) {
    if (a != 0) {
        gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
        gSPSetGeometryMode(dl++, G_SHADE | G_SHADING_SMOOTH);
        gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_OFF);
        gDPPipeSync(dl++);
        gDPSetRenderMode(dl++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
        gDPSetPrimColor(dl++, 0, 0, r, g, b, a);
        gDPSetCycleType(dl++, G_CYC_1CYCLE);
        gDPSetCombineMode(dl++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        gDPSetScissor(dl++, G_SC_NON_INTERLACE, D_global_asm_80744498, D_global_asm_8074449C, D_global_asm_807444A0, D_global_asm_807444A4);
        gDPFillRectangle(dl++, D_global_asm_80744498, D_global_asm_8074449C, D_global_asm_807444A0, D_global_asm_807444A4);
    }
    gDPPipeSync(dl++);
    return dl;
}

Gfx *func_global_asm_807035C4(Gfx *dl, Actor *arg1) {
    s16 var_s1;
    s16 temp_s2;
    s16 temp_t2;

    gDPPipeSync(dl++);
    gDPSetRenderMode(dl++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_OFF);
    gDPSetPrimColor(dl++, 0, 0, 0xC8, 0xC8, 0xC8, 0x80);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gDPSetCombineLERP(dl++, NOISE, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, NOISE, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE);
    gDPSetScissor(dl++, G_SC_NON_INTERLACE, 10, 10, 309, 229);
    gDPFillRectangle(dl++, 10, character_change_array->unk270[1], 309, character_change_array->unk270[3]);
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0x00, 0x00, 0x00, 0xFF);
    gDPSetCombineMode(dl++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    for (var_s1 = 0; var_s1 < 10; var_s1++) {
        temp_s2 = (rand() >> 0xF) % (character_change_array->unk270[3] - character_change_array->unk270[1]) + character_change_array->unk270[1];
        temp_t2 = ((rand() >> 0xF) % 10) + 2;
        gDPFillRectangle(dl++, 10, temp_s2, 309, temp_s2 + temp_t2);
    }
    gDPPipeSync(dl++);
    return dl;
}

void func_global_asm_80703850(u8 arg0) {
    f32 temp_f0;
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_a1;

    temp_f0 = (f32)arg0 / 255.0;
    if (func_global_asm_805FCA64()) {
        character_change_array->unk270[1] = D_global_asm_8074449C + ((((D_global_asm_80744494 >> 1) - D_global_asm_8074449C) - 1) * temp_f0);
        character_change_array->unk270[3] = D_global_asm_807444A4 + (((D_global_asm_80744494 >> 1) - D_global_asm_807444A4) * temp_f0);
    } else {
        character_change_array->unk270[1] = D_global_asm_807444AC + ((((D_global_asm_80744494 >> 1) - D_global_asm_807444AC) - 1) * temp_f0);
        character_change_array->unk270[3] = D_global_asm_807444B0 + (((D_global_asm_80744494 >> 1) - D_global_asm_807444B0) * temp_f0);
    }
    character_change_array->unk270[0] = D_global_asm_80744498 + ((((D_global_asm_80744490 >> 1) - D_global_asm_80744498) - 1) * temp_f0);
    character_change_array->unk270[2] = D_global_asm_807444A0 + (((D_global_asm_80744490 >> 1) - D_global_asm_807444A0) * temp_f0);
    character_change_array->unk27A = character_change_array->unk270[3] - character_change_array->unk270[1];
    character_change_array->unk278 = character_change_array->unk270[2] - character_change_array->unk270[0];
    character_change_array->unk280 = (f32)character_change_array->unk278 / character_change_array->unk27A;
}

extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;
extern Vtx D_global_asm_80754C48[2][4];

Gfx *func_global_asm_80703AB0(Gfx *dl, u8 arg1) {
    gSPDisplayList(dl++, &D_1000118);
    gSPMatrix(dl++, &D_2000080, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPLoadGeometryMode(dl++, 0);
    gSPSetGeometryMode(dl++, G_SHADE | G_SHADING_SMOOTH);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_OFF);
    gDPPipeSync(dl++);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gDPSetTexturePersp(dl++, G_TP_NONE);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineMode(dl++, G_CC_SHADE, G_CC_SHADE);

    D_global_asm_80754C48[D_global_asm_807444FC][0].v.cn[3] = MIN(0xFF, arg1 * 2);
    D_global_asm_80754C48[D_global_asm_807444FC][1].v.cn[3] = arg1;
    D_global_asm_80754C48[D_global_asm_807444FC][2].v.cn[3] = MIN(0xFF, arg1 * 2);
    D_global_asm_80754C48[D_global_asm_807444FC][3].v.cn[3] = arg1;
    D_global_asm_80754C48[D_global_asm_807444FC][1].v.ob[0] = (s16) D_global_asm_80744490;
    D_global_asm_80754C48[D_global_asm_807444FC][2].v.ob[0] = (s16) D_global_asm_80744490;
    D_global_asm_80754C48[D_global_asm_807444FC][2].v.ob[1] = (s16) D_global_asm_80744494;
    D_global_asm_80754C48[D_global_asm_807444FC][3].v.ob[1] = (s16) D_global_asm_80744494;
    gSPVertex(dl++, osVirtualToPhysical(&D_global_asm_80754C48[D_global_asm_807444FC][0]), 4, 0);
    gSP2Triangles(dl++, 0, 1, 2, 0, 0, 2, 3, 0);
    gDPPipeSync(dl++);
    return dl;
}

extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;
extern u8 D_global_asm_8074450C;

Gfx* func_global_asm_80703CF8(Gfx* dl, u8 arg1) {
    Mtx* spFC;
    f32 spBC[4][4];
    f32 sp7C[4][4];
    f32 temp_f18;
    void* tex;

    if (arg1) {
        tex = getPointerTableFile(TABLE_14_TEXTURES_HUD, 0x5F, 0U, 0U);
        func_global_asm_8066B434(tex, 0x540, 0x2F);
        spFC = malloc(0x40);
        func_global_asm_8061134C(spFC);
        gSPDisplayList(dl++, &D_1000118);
        gDPSetRenderMode(dl++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
        gDPSetCombineLERP(dl++,
            TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0,
            TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetPrimColor(dl++, 0, 0, 0x00, 0x00, 0x00, 0xFF);
        gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
        gDPSetTextureFilter(dl++, G_TF_BILERP);
        gDPLoadTextureBlock_4b(dl++,
            OS_PHYSICAL_TO_K0(tex), G_IM_FMT_I, \
            64, 64, 0, \
		    G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
            G_TX_NOMASK, G_TX_NOMASK,
            G_TX_NOLOD, G_TX_NOLOD);
        gSPMatrix(dl++, &D_2000080, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
        temp_f18 = ((f32) (func_global_asm_80612D1C((((arg1 / 255.0) * 1.5707963705062866) + 3.1415927410125732)) + 1.0) * 40.0f) + 1.4;
        temp_f18 *= D_global_asm_8074450C;
        guScaleF(&spBC[0], temp_f18, temp_f18, temp_f18);
        func_global_asm_80612CA0(&sp7C[0], ((arg1 / 255.0) * 360.0 * 1.5));
        guMtxCatF(&spBC[0], &sp7C[0], &spBC[0]);
        guTranslateF(&sp7C[0], D_global_asm_80744490 >> 1, D_global_asm_80744494 >> 1, 0.0f);
        guMtxCatF(&spBC[0], &sp7C[0], &spBC[0]);
        guMtxF2L((f32 (*)[4]) &spBC[0], spFC);
        gSPMatrix(dl++, spFC, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPVertex(dl++, osVirtualToPhysical(&D_global_asm_80754C08), 4, 0);
        gSP2Triangles(dl++, 0, 1, 2, 0, 0, 2, 3, 0);
        gDPPipeSync(dl++);
    }
    return dl;
}

void func_global_asm_807040D0(u16 arg0) {
    D_global_asm_807FD892 = arg0;
}

void func_global_asm_807040E0(u8 arg0, u8 arg1, u8 arg2) {
    D_global_asm_807FD894 = arg0;
    D_global_asm_807FD895 = arg1;
    D_global_asm_807FD896 = arg2;
}

void func_global_asm_80704108(u8 arg0, u8 arg1, u8 arg2) {
    D_global_asm_807FD897 = arg0;
    D_global_asm_807FD898 = arg1;
    D_global_asm_807FD899 = arg2;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
} Struct80704130;

void func_global_asm_80704130(Struct80704130 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    arg0->unkC = arg1;
    arg0->unkD = arg2;
    arg0->unkE = arg3;
    arg0->unkF = arg4;
    if (arg5 & 0x10) {
        if (arg5 & 0x40) {
            arg0->unk2 += (64.0f * func_global_asm_80612794((arg4 * 12.05) + 1024.0));
        } else {
            arg0->unk2 -= (64.0f * func_global_asm_80612794((arg4 * 12.05) + 1024.0));
        }
    }
}

// close, regalloc
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80704298)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_80704298.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80704298(Struct80704130 *arg0, s32 arg1, u8 arg2) {
    s16 sp3C;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    Struct80704130 *temp_s0_63;
    Struct80704130 *temp_s0_79;
    s16 temp_v0_18;
    s16 temp_v0_30;
    s16 var_t0_23;
    s16 var_t1_25;
    s32 temp_t6_7;
    s32 temp_v0_57;
    s32 temp_v0_73;
    s32 temp_v1_86;

    temp_t6_7 = arg1 & 0xFF;
    if ((s16) D_global_asm_807FD892 >= 0x4000) {
        temp_v0_18 = (s16) D_global_asm_807FD892 - 0x4200 + (temp_t6_7 * 0x14);
        var_t0_23 = temp_v0_18;
        var_t1_25 = temp_v0_18 + 0xA;
    } else {
        temp_v0_30 = (s16) D_global_asm_807FD892 - (temp_t6_7 * 0x14);
        var_t0_23 = temp_v0_30;
        var_t1_25 = temp_v0_30 - 0xA;
    }
    if (var_t0_23 < 0) {
        var_t0_23 = 0;
    }
    if (var_t0_23 >= 0x100) {
        var_t0_23 = 0xFF;
    }
    if (var_t1_25 < 0) {
        var_t1_25 = 0;
    }
    if (var_t1_25 >= 0x100) {
        var_t1_25 = 0xFF;
    }
    temp_v0_57 = var_t0_23 & 0xFF;
    sp34 = temp_v0_57;
    temp_s0_63 = arg0 + 0x10;
    sp3C = var_t1_25;
    func_global_asm_80704130(arg0, D_global_asm_807FD894, D_global_asm_807FD895, D_global_asm_807FD896, (u8) temp_v0_57, (u8) (s32) arg2);
    temp_v0_73 = var_t1_25 & 0xFF;
    sp30 = temp_v0_73;
    temp_s0_79 = temp_s0_63 + 0x10;
    func_global_asm_80704130(temp_s0_63, D_global_asm_807FD894, D_global_asm_807FD895, D_global_asm_807FD896, (u8) temp_v0_73, (u8) (s32) arg2);
    temp_v1_86 = (arg2 | 0x40) & 0xFF;
    sp2C = temp_v1_86;
    func_global_asm_80704130(temp_s0_79, D_global_asm_807FD897, D_global_asm_807FD898, D_global_asm_807FD899, (u8) temp_v0_73, (u8) temp_v1_86);
    func_global_asm_80704130(temp_s0_79 + 0x10, D_global_asm_807FD897, D_global_asm_807FD898, D_global_asm_807FD899, (u8) sp34, (u8) temp_v1_86);
}
#endif

extern u8 D_global_asm_807FD896;
extern u8 D_global_asm_807FD897;
extern u8 D_global_asm_807FD898;
extern u8 D_global_asm_807FD899;

/*
void func_global_asm_80704298(Struct80704130 *arg0, u8 arg1, u8 arg2) {
    s16 var_t0;
    s16 var_t1;
    s32 temp = (s16)D_global_asm_807FD892;

    if (temp >= 0x4000) {
        temp -= 0x4200;
        var_t0 = temp + (arg1 * 0x14);
        var_t1 = var_t0 + 0xA;
    } else {
        var_t0 = temp - (arg1 * 0x14);
        var_t1 = var_t0 - 0xA;
    }
    if (var_t0 < 0) {
        var_t0 = 0;
    }
    if (var_t0 >= 0x100) {
        var_t0 = 0xFF;
    }
    if (var_t1 < 0) {
        var_t1 = 0;
    }
    if (var_t1 >= 0x100) {
        var_t1 = 0xFF;
    }
    func_global_asm_80704130(arg0, D_global_asm_807FD894, D_global_asm_807FD895, D_global_asm_807FD896, var_t0, arg2);
    arg0++;
    func_global_asm_80704130(arg0, D_global_asm_807FD894, D_global_asm_807FD895, D_global_asm_807FD896, var_t1, arg2);
    arg0++;
    func_global_asm_80704130(arg0, D_global_asm_807FD897, D_global_asm_807FD898, D_global_asm_807FD899, var_t1, (arg2 | 0x40));
    func_global_asm_80704130(arg0, D_global_asm_807FD897, D_global_asm_807FD898, D_global_asm_807FD899, var_t0, (arg2 | 0x40));
}
*/

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} GlobalASMStruct3;

void func_global_asm_80704444(GlobalASMStruct3 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u8 arg5) {
    arg0->unk0 = arg1;
    arg0->unk2 = arg2;
    arg0->unk4 = 1000;
    arg0->unk8 = (arg3 << arg5) & 0xFFFF;
    arg0->unkA = (arg4 << arg5) & 0xFFFF;
}

Gfx* func_global_asm_80703AB0(Gfx*, u8);
Gfx* func_global_asm_80703CF8(Gfx*, u8);
void func_global_asm_8070B324(f32, s32, s32 *);             /* extern */

extern u8 D_global_asm_80750AC0;
extern s16 D_global_asm_8076A0AA;
extern u8 D_global_asm_8076A0B1;
extern f32 D_global_asm_807FD888;
extern f32 loading_zone_transition_speed;

Gfx* func_global_asm_80704484(Gfx *dl, u8 arg1) {
    f32 temp_f0;
    u8 sp5B;
    u16 var_v1;
    f32 sp54;
    s32 var_v0;

    if (loading_zone_transition_speed != 0.0f) {
        if (arg1 == 2) {
            var_v0 = 2;
        } else {
            var_v0 = 1;
        }
        D_global_asm_807FD888 += loading_zone_transition_speed * var_v0;
        if (D_global_asm_807FD888 < 0.0f) {
            func_global_asm_805FF000(current_map);
            if (((D_global_asm_8076A0B1 & 0x20) == 0) && (func_global_asm_80600454(D_global_asm_8076A0AA, &sp5B))) {
                func_global_asm_8069D2AC(1, 0, 0x64, getTextString(0x23, sp5B, 1), 0, 0x28, 6, 8);
                D_global_asm_8076A0B1 |= 0x20;
            }
            func_global_asm_80602B60(0x2B, 0);
            if (isIntroStoryPlaying() == 2) {
                setIntroStoryPlaying(0);
            }
            loading_zone_transition_speed = 0.0f;
            D_global_asm_807FD888 = 0.0f;
            D_global_asm_8076A0B1 &= ~0x40;
        } else if (D_global_asm_807FD888 > 31.0f) {
            if (D_global_asm_8076A0B1 & 1) {
                func_global_asm_80602B60(0x2C, 0);
            }
            loading_zone_transition_speed = 0.0f;
            D_global_asm_807FD888 = 31.0f;
            osViBlack(1);
            D_global_asm_8076A0B1 |= 0xC;
        } else {
            sp54 = D_global_asm_807FD888 * 0.032258064f;

            temp_f0 = (D_global_asm_807FD888 * 255.0f) / 28.0f;
            var_v1 = (temp_f0 < 0.0f) ? 0.0f : MIN(255.0f, (temp_f0));
            
            if ((D_global_asm_807FD888 < ((loading_zone_transition_speed * 2) + 31.0f)) && (D_global_asm_8076A0B1 & 4)) {
                D_global_asm_8076A0B1 ^= 6;
            }
            if ((D_global_asm_807FD888 > 28.0f) && (arg1 != 3)) {
                dl = func_global_asm_80703374(dl, 0, 0, 0, 0xFF);
            } else {
                switch (arg1) {
                    case 3:
                        if (D_global_asm_80750AC0 == 1) {
                            func_global_asm_80703850(var_v1);
                            break;
                        }
                    case 2:
                        dl = func_global_asm_80703AB0(dl, var_v1);
                        break;
                    case 1:
                        dl = func_global_asm_80703CF8(dl, var_v1);
                        break;
                    default:
                        dl = func_global_asm_80703374(dl, 0, 0, 0, var_v1);
                        break;
                }
            }
            if ((D_global_asm_8076A0B1 & 0x41) || !(D_global_asm_8076A0B1 & 0x20)) {
                s32 sp44[3] = { 1, 3, 0 };
                s32 pad;
                func_global_asm_8070B324(1.0f - sp54, loading_zone_transition_speed >= 0.0f, sp44);
            }
        }
    }
    return dl;
}
