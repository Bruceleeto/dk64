#include "common.h"

extern u8 D_global_asm_8074450C;

typedef struct {
    s8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct80750840;

extern Struct80750840 D_global_asm_80750840[];
extern u8 D_global_asm_80750AB8;
extern u8 D_global_asm_80750ABC;
extern f32 D_global_asm_807FD968;
extern f32 D_global_asm_807FD96C;
extern f32 D_global_asm_807FD970;
extern void *D_global_asm_807FD978[8];
extern u16 *D_global_asm_807FD8A0;
extern Mtx D_global_asm_807FD928;
extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;
extern s16 D_global_asm_80744498; // upper left x rect
extern s16 D_global_asm_8074449C; // upper left y rect
extern s16 D_global_asm_807444A0; // lower right x rect
extern s16 D_global_asm_807444A4; // lower right y rect

// .data
s16 D_global_asm_80754CE0 = 0;
f32 D_global_asm_80754CE4 = 1.0f;
f32 D_global_asm_80754CE8 = 0.0f;
s16 D_global_asm_80754CEC[] = {
    0x04C3, 0x04C4,
    0x04C0, 0x04BF,
    0x04C6, 0x04C5,
    0x04C1, 0x04C2,
};
Gfx D_global_asm_80754D00[] = {
    gsSPLoadGeometryMode(0),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsDPSetCombineMode(G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

Vtx D_global_asm_80754D58[] = {
    {{{ -320, 0,   -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 320,  0,   -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ -320, 480, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 320,  480, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 320,  500, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ -320, 500, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 320,  800, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ -320, 800, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
};

Vtx D_global_asm_80754DD8[] = {
    {{{ -320, 0,   -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 320,  0,   -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ -320, 400, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 320,  400, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 320,  440, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ -320, 440, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 320,  800, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ -320, 800, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
};

Vtx D_global_asm_80754E58[] = {
    {{{ -320, 0,   -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 320,  0,   -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ -320, 492, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 320,  492, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 320,  552, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ -320, 552, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ 320,  960, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
    {{{ -320, 960, -10 }, 0, { 0, 0 }, { 0x00, 0x00, 0x00, 0x00 }}},
};

Vtx *D_global_asm_80754ED8[] = {
    D_global_asm_80754E58,
    D_global_asm_80754E58,
    D_global_asm_80754E58,
    D_global_asm_80754E58,
    D_global_asm_80754DD8,
    D_global_asm_80754D58,
    D_global_asm_80754E58,
    D_global_asm_80754D58,
};

rgb D_global_asm_80754EF8[8][4] = {
    {
        { 0x00, 0x40, 0xFF, },
        { 0xFF, 0x8F, 0x11, },
        { 0xFF, 0x8F, 0x11, },
        { 0x00, 0x2C, 0x00, },
    },
    {
        { 0x46, 0x82, 0xFA, },
        { 0xFF, 0xFF, 0xFF, },
        { 0xFF, 0xFF, 0xFF, },
        { 0x00, 0x2C, 0x00, },
    },
    {
        { 0x46, 0x82, 0xFA, },
        { 0x96, 0x96, 0xFA, },
        { 0x96, 0x96, 0xFA, },
        { 0x00, 0x2C, 0x00, },
    },
    {
        { 0x46, 0x82, 0xFA, },
        { 0xFF, 0xFA, 0xFA, },
        { 0x00, 0x00, 0x00, },
        { 0x00, 0x00, 0x00, },
    },
    {
        { 0x00, 0x01, 0x75, },
        { 0xFF, 0xFF, 0xFF, },
        { 0x1E, 0x7D, 0x19, },
        { 0x00, 0x2D, 0x00, },
    },
    {
        { 0x46, 0x82, 0xFA, },
        { 0x9D, 0xC4, 0xFF, },
        { 0x00, 0x19, 0xFF, },
        { 0x00, 0x19, 0x23, },
    },
    {
        { 0x00, 0x00, 0xA5, },
        { 0x00, 0x00, 0x00, },
        { 0x28, 0x0A, 0x14, },
        { 0x00, 0x00, 0x00, },
    },
    {
        { 0xFF, 0x00, 0x00, },
        { 0xFF, 0xBE, 0x00, },
        { 0xFF, 0xFF, 0x00, },
        { 0x00, 0x00, 0xFF, },
    },
};

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct80754F58;

Struct80754F58 D_global_asm_80754F58[] = {
    { 0x14B4, 0xFF00, 0x0000, },
    { 0x0E10, 0x00FF, 0x0000, },
    { 0x076C, 0x0000, 0xFF00, }, 
    { 0x0000, 0xFF00, 0x0000, },
};

Gfx *func_global_asm_80704960(Gfx *dl) {
    s32 i = 0;

    gDPPipeSync(dl++);
    gDPSetRenderMode(dl++, G_RM_NOOP, G_RM_NOOP2);
    gDPSetCycleType(dl++, G_CYC_FILL);
    gDPSetFillColor(dl++, 0x00010001);

    for (; D_global_asm_80750840[i].unk0 != -1; i++) {
        if ((
                (D_global_asm_80750840[i].unk0 == 2)
                && (cc_number_of_players > 1)
                && (D_global_asm_80750840[i].unk2 & D_global_asm_80750ABC)
            ) || (
                (cc_number_of_players == D_global_asm_80750840[i].unk0)
                && (D_global_asm_80750AB8 == D_global_asm_80750840[i].unk1)
                && (D_global_asm_80750840[i].unk2 & D_global_asm_80750ABC)
            )) {
            gDPFillRectangle(
                dl++,
                D_global_asm_80750840[i].unk4 * D_global_asm_8074450C,
                D_global_asm_80750840[i].unk6 * D_global_asm_8074450C,
                ((D_global_asm_80750840[i].unk8 + 1) * D_global_asm_8074450C) - 1,
                ((D_global_asm_80750840[i].unkA + 1) * D_global_asm_8074450C) - 1
            );
        }
    }

    gDPPipeSync(dl++);

    return dl;
}

void func_global_asm_80704AFC(f32 arg0, f32 arg1, f32 arg2) {
    D_global_asm_807FD968 = arg0;
    D_global_asm_807FD96C = arg1;
    D_global_asm_807FD970 = arg2;
}

extern f32 D_global_asm_807FD968;
extern f32 D_global_asm_807FD96C;
extern f32 D_global_asm_807FD970;

#define GPACK_RGBA32(r, g, b, a) (((u8)(r) << 0x18) | ((u8)(g) << 0x10) | ((u8)(b) << 0x8) | (u8)(a))

Gfx* func_global_asm_80704B20(Gfx* dl, f32 arg1, f32 arg2, Mtx* arg3, u8 arg4, u8 arg5, u8 arg6, s8 arg7, f32 arg8) {
    f32 temp_f2;
    s32 sp140;
    s32 sp13C;
    s32 sp138;
    s32 sp134;
    f32 sp130;
    f32 sp12C;
    f32 sp128;
    void** temp_t3;
    f32 spE4[4][4];
    f32 spA4[4][4];
    s32 temp_t2;
    CameraPaad* var_v1;

    temp_f2 = -(256.0f - (func_global_asm_80612D10(arg2) * 300.0f)) - 80.0f;
    var_v1 = D_global_asm_807F5D10->CaaD;
    if (arg4 == 5) {
        temp_f2 += ((0.08 * character_change_array->unk2CA) - 75.0);
    }
    switch (arg6) {
        case 0:
            sp128 = 1.0f;
            sp12C = 1.0f;
            sp130 = 1.0f;
            break;
        case 1:
            if (D_global_asm_807FD968 >= 0.0f) {
                sp130 = D_global_asm_807FD968;
                sp12C = D_global_asm_807FD96C;
                sp128 = D_global_asm_807FD970;
            } else {
                if (arg7 == -1) {
                    arg7 = gPlayerPointer->unk12C;
                }
                func_global_asm_80659620(&sp130, &sp12C, &sp128, arg7);
            }
            break;
    }
    if ((var_v1->unkFA != 0) && (character_change_array->unk220 < (var_v1->unk90 + 3.0f))) {
        sp130 *= 0.1;
        sp12C *= 0.1;
        sp128 *= 0.3;
    }
    sp140 = GPACK_RGBA32(
        sp130 * (D_global_asm_80754EF8[arg4][0].red + (arg8 * (D_global_asm_80754EF8[arg5][0].red - D_global_asm_80754EF8[arg4][0].red))),
        sp12C * (D_global_asm_80754EF8[arg4][0].green + (arg8 * (D_global_asm_80754EF8[arg5][0].green - D_global_asm_80754EF8[arg4][0].green))),
        sp128 * (D_global_asm_80754EF8[arg4][0].blue + (arg8 * (D_global_asm_80754EF8[arg5][0].blue - D_global_asm_80754EF8[arg4][0].blue))),
        0xFF);
    sp13C = GPACK_RGBA32(
        sp130 * (D_global_asm_80754EF8[arg4][1].red + (arg8 * (D_global_asm_80754EF8[arg5][1].red - D_global_asm_80754EF8[arg4][1].red))),
        sp12C * (D_global_asm_80754EF8[arg4][1].green + (arg8 * (D_global_asm_80754EF8[arg5][1].green - D_global_asm_80754EF8[arg4][1].green))),
        sp128 * (D_global_asm_80754EF8[arg4][1].blue + (arg8 * (D_global_asm_80754EF8[arg5][1].blue - D_global_asm_80754EF8[arg4][1].blue))),
        0xFF);
    sp138 = GPACK_RGBA32(
        sp130 * (D_global_asm_80754EF8[arg4][2].red + (arg8 * (D_global_asm_80754EF8[arg5][2].red - D_global_asm_80754EF8[arg4][2].red))),
        sp12C * (D_global_asm_80754EF8[arg4][2].green + (arg8 * (D_global_asm_80754EF8[arg5][2].green - D_global_asm_80754EF8[arg4][2].green))),
        sp128 * (D_global_asm_80754EF8[arg4][2].blue + (arg8 * (D_global_asm_80754EF8[arg5][2].blue - D_global_asm_80754EF8[arg4][2].blue))),
        0xFF);
    sp134 = GPACK_RGBA32(
        sp130 * (D_global_asm_80754EF8[arg4][3].red + (arg8 * (D_global_asm_80754EF8[arg5][3].red - D_global_asm_80754EF8[arg4][3].red))),
        sp12C * (D_global_asm_80754EF8[arg4][3].green + (arg8 * (D_global_asm_80754EF8[arg5][3].green - D_global_asm_80754EF8[arg4][3].green))),
        sp128 * (D_global_asm_80754EF8[arg4][3].blue + (arg8 * (D_global_asm_80754EF8[arg5][3].blue - D_global_asm_80754EF8[arg4][3].blue))),
        0xFF);
    gDPPipeSync(dl++);
    gDPSetRenderMode(dl++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
    gDPSetCombineMode(dl++, G_CC_SHADE, G_CC_SHADE);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gSPLoadGeometryMode(dl++, 0);
    gSPSetGeometryMode(dl++, G_SHADE | G_SHADING_SMOOTH);
    gSPMatrix(dl++, &D_2000080, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPViewport(dl++, osVirtualToPhysical(&character_change_array->unk250[D_global_asm_807444FC]));
    gDPSetScissor(dl++, G_SC_NON_INTERLACE,
        character_change_array->unk270[0],
        character_change_array->unk270[1],
        character_change_array->unk270[2],
        character_change_array->unk270[3]
    );
    temp_t2 = D_global_asm_80754ED8[arg4][2].v.ob[1];
    guTranslateF(spE4, 0.0f, -temp_t2, 0.0f);
    func_global_asm_80612CA0(spA4, ((s32) (((0x1000 - character_change_array->unk2CC) & 0xFFF) * 0x168) / 4096));
    guMtxCatF(spE4, spA4, spE4);
    guTranslateF(spA4, 160.0f, temp_t2 + temp_f2, 0.0f);
    guMtxCatF(spE4, spA4, spE4);
    guMtxF2L(spE4, arg3);
    gSPMatrix(dl++, arg3, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPVertex(dl++, osVirtualToPhysical(D_global_asm_80754ED8[arg4]), 8, 0);
    gSPModifyVertex(dl++, 0, G_MWO_POINT_RGBA, sp140);
    gSPModifyVertex(dl++, 1, G_MWO_POINT_RGBA, sp140);
    gSPModifyVertex(dl++, 2, G_MWO_POINT_RGBA, sp13C);
    gSPModifyVertex(dl++, 3, G_MWO_POINT_RGBA, sp13C);
    gSPModifyVertex(dl++, 4, G_MWO_POINT_RGBA, sp138);
    gSPModifyVertex(dl++, 5, G_MWO_POINT_RGBA, sp138);
    gSPModifyVertex(dl++, 6, G_MWO_POINT_RGBA, sp134);
    gSPModifyVertex(dl++, 7, G_MWO_POINT_RGBA, sp134);
    gSP2Triangles(dl++, 0, 1, 3, 0, 0, 3, 2, 0);
    gSP2Triangles(dl++, 2, 3, 4, 0, 2, 4, 5, 0);
    gSP2Triangles(dl++, 5, 4, 6, 0, 5, 6, 7, 0);
    gDPPipeSync(dl++);
    return dl;
}

typedef struct Struct80705B14 {
    u8 unk0[0x0C];
    u8 unkC;
    u8 unkD;
    u8 unkE;
} Struct80705B14;

void func_global_asm_80705B14(Struct80705B14 *arg0, u8 arg1, u8 arg2, u8 arg3) {
    arg0->unkC = arg1;
    arg0->unkD = arg2;
    arg0->unkE = arg3;
}

void func_global_asm_80705B30(void) {
    D_global_asm_807FD8A0 = 0;
    guOrtho(&D_global_asm_807FD928,
        0.0f,
        (D_global_asm_80744490 * 16.0f) - 1.0,
        (D_global_asm_80744494 * 16.0f) - 1.0,
        0.0f,
        -20000.0f,
        20000.0f,
        1.0f
    );
    D_global_asm_807FD968 = -1.0f;
    D_global_asm_807FD978[0] = 0;
}

void func_global_asm_80705C00(s16 arg0, s16 arg1, u8 arg2) {
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    s16 sp42;
    s16 temp_f4; // sp40
    s16 temp_v1; // sp3E

    sp42 = func_global_asm_80612794(arg0) * 32767.0;
    temp_v1 = func_global_asm_80612790(arg0) * 32767.0;
    temp_f4 = arg1 - (8.0 * character_change_array->unk2CA);
    switch (arg2) {
        case 1:
            func_global_asm_80659620(&sp4C, &sp48, &sp44, gPlayerPointer->unk12C);
            if (sp4C > 0.5) {
                func_global_asm_8070033C(sp42, temp_f4, temp_v1, 0.0f, 0.0f, 0.0f, 0.0f, sp4C * 255.0f, sp48 * 255.0f, sp44 * 255.0f);
            }
            break;
        case 0:
            func_global_asm_8070033C(sp42, temp_f4, temp_v1, 0.0f, 0.0f, 0.0f, 0.0f, 0xFF, 0xFF, 0xFF);
            break;
    }
}

Gfx *func_global_asm_80705F5C(Gfx *dl, s16 arg1, s16 arg2, u8 arg3) {
    s16 sp76;
    s16 sp74;
    s16 sp72;
    f32 x;
    f32 y;
    u8 alpha;
    f32 sp58[3];
    

    alpha = 0xFF;
    if (arg3 == 1) {
        func_global_asm_80659620(&sp58[2], &sp58[1], &sp58[0], gPlayerPointer->unk12C);
        sp58[2] = MIN(1.0, (1.0 - sp58[1]) / 0.7);
        alpha = sp58[2] * 255.0;
    } else if (arg3 == 2) {
        sp58[2] = D_global_asm_80754CE8 - 0.5;
        if (sp58[2] < 0.0) {
            sp58[2] = 0.0f;
        }
        sp58[2] *= 512.0;
        if (255.0 < sp58[2]) {
            sp58[2] = 255.0f;
        }
        alpha = sp58[2];
    }
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, alpha);
    sp76 = func_global_asm_80612794(arg1) * 32767.0;
    sp72 = func_global_asm_80612790(arg1) * 32767.0;
    sp74 = arg2 - (8.0 * character_change_array->unk2CA);
    func_global_asm_80626F8C(sp76, sp74, sp72, &x, &y, 0, 4.0f, 0);
    if ((x > -320.0f) && (x < 1600.0f) && (y > -240.0f) && (y < 1200.0f)) {
        dl = func_global_asm_806FEDB0(dl, 0);
        gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gSPMatrix(dl++, &D_2000100, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
        dl = displayImage(dl, 0x35, 3, 1, 0x40, 0x40, x, y, 4.0f, 4.0f, 0, 0.0f);
    }
    return dl;
}

#if 1 // NMDRAFT func_global_asm_807063B8
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_109660/func_global_asm_807063B8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_807063B8(Struct807069A4_12C *arg0, u8 *arg1, s32 arg2, f32 arg3) {
    Struct807069A4_12C *temp_t0_53;
    Struct807069A4_12C *temp_t0_94;
    Struct807069A4_12C *temp_t7_124;
    Struct807069A4_12C *var_a2_16;
    f32 *temp_t4_68;
    f32 *var_a0_15;
    f32 *var_a0_40;
    f32 *var_a3_43;
    f32 temp_f0_48;
    f32 temp_t7_22;
    f32 var_f2_101;
    f32 var_f2_70;
    s32 temp_a2_41;
    s32 temp_s1_11;
    s32 temp_t2_64;
    s32 temp_t7_81;
    s32 temp_t9_65;
    s32 var_v1_14;
    u8 var_v0_12;
    void *temp_t1_54;
    void *temp_t1_96;
    void *temp_t3_108;
    void *temp_t3_76;
    void *temp_t9_129;

    temp_s1_11 = arg2 & 0xFF;
    var_v0_12 = 0;
    var_v1_14 = 0;
    if ((s32) *arg1 > 0) {
        var_a0_15 = &sp48[0];
        var_a2_16 = arg0;
        do {
            var_v1_14 += 1;
            var_a0_15 += 0x18;
            M2C_FIELD(var_a0_15, f32 *, -0x18) = (f32) var_a2_16->unk0;
            temp_t7_22 = var_a2_16->unk4;
            var_a2_16 += 0x18;
            M2C_FIELD(var_a0_15, f32 *, -0x14) = temp_t7_22;
            M2C_FIELD(var_a0_15, s32 *, -0x10) = (s32) M2C_FIELD(var_a2_16, s32 *, -0x10);
            M2C_FIELD(var_a0_15, s32 *, -0xC) = (s32) M2C_FIELD(var_a2_16, s32 *, -0xC);
            M2C_FIELD(var_a0_15, s32 *, -8) = (s32) M2C_FIELD(var_a2_16, s32 *, -8);
            M2C_FIELD(var_a0_15, s32 *, -4) = (s32) M2C_FIELD(var_a2_16, s32 *, -4);
        } while (var_v1_14 < (s32) *arg1);
        var_v1_14 = 0;
    }
    var_a0_40 = &sp48[0];
    if ((s32) *arg1 > 0) {
        temp_a2_41 = temp_s1_11 * 4;
        var_a3_43 = &var_a0_40[temp_s1_11];
        do {
            temp_f0_48 = M2C_FIELD(var_a3_43, f32 *, 0);
            temp_t0_53 = &arg0[var_v0_12];
            temp_t1_54 = temp_t0_53 + temp_a2_41;
            if ((temp_f0_48 < 0.0f) || (arg3 < M2C_FIELD(var_a3_43, f32 *, 8))) {
                temp_t2_64 = temp_s1_11 ^ 1;
                temp_t9_65 = temp_t2_64 * 4;
                temp_t4_68 = &var_a0_40[temp_t2_64];
                if (temp_f0_48 < 0.0f) {
                    var_f2_70 = temp_f0_48 + arg3;
                } else {
                    var_f2_70 = temp_f0_48;
                }
                M2C_FIELD(temp_t1_54, f32 *, 0) = var_f2_70;
                temp_t3_76 = temp_t0_53 + temp_t9_65;
                M2C_FIELD(temp_t3_76, f32 *, 0) = (f32) M2C_FIELD(temp_t4_68, f32 *, 0);
                M2C_FIELD(temp_t1_54, f32 *, 8) = arg3;
                temp_t7_81 = (var_v0_12 + 1) & 0xFF;
                M2C_FIELD(temp_t3_76, f32 *, 8) = (f32) M2C_FIELD(temp_t4_68, f32 *, 8);
                M2C_FIELD(temp_t1_54, f32 *, 0x10) = (f32) M2C_FIELD(var_a3_43, f32 *, 0x10);
                M2C_FIELD(temp_t3_76, f32 *, 0x10) = (f32) M2C_FIELD(temp_t4_68, f32 *, 0x10);
                temp_t0_94 = &arg0[temp_t7_81];
                temp_t1_96 = temp_t0_94 + temp_a2_41;
                if (M2C_FIELD(var_a3_43, f32 *, 0) < 0.0f) {
                    var_f2_101 = M2C_FIELD(var_a3_43, f32 *, 8);
                } else {
                    var_f2_101 = M2C_FIELD(var_a3_43, f32 *, 8) - arg3;
                }
                M2C_FIELD(temp_t1_96, f32 *, 0) = 0.0f;
                temp_t3_108 = temp_t0_94 + temp_t9_65;
                M2C_FIELD(temp_t3_108, f32 *, 0) = (f32) M2C_FIELD(temp_t4_68, f32 *, 0);
                M2C_FIELD(temp_t1_96, f32 *, 8) = var_f2_101;
                var_v0_12 = (temp_t7_81 + 1) & 0xFF;
                M2C_FIELD(temp_t3_108, f32 *, 8) = (f32) M2C_FIELD(temp_t4_68, f32 *, 8);
                M2C_FIELD(temp_t1_96, f32 *, 0x10) = (f32) (M2C_FIELD(temp_t1_54, f32 *, 0x10) + (arg3 - var_f2_70));
                M2C_FIELD(temp_t3_108, f32 *, 0x10) = (f32) M2C_FIELD(temp_t4_68, f32 *, 0x10);
            } else {
                temp_t7_124 = &arg0[var_v0_12];
                var_v0_12 = (var_v0_12 + 1) & 0xFF;
                temp_t9_129 = &sp48[0] + (var_v1_14 * 0x18);
                temp_t7_124->unk0 = M2C_FIELD(temp_t9_129, f32 *, 0);
                temp_t7_124->unk4 = M2C_FIELD(temp_t9_129, f32 *, 4);
                temp_t7_124->unk8 = M2C_FIELD(temp_t9_129, f32 *, 8);
                temp_t7_124->unkC = M2C_FIELD(temp_t9_129, f32 *, 0xC);
                temp_t7_124->unk10 = M2C_FIELD(temp_t9_129, f32 *, 0x10);
                temp_t7_124->unk14 = M2C_FIELD(temp_t9_129, f32 *, 0x14);
            }
            var_v1_14 += 1;
            var_a0_40 += 0x18;
            var_a3_43 += 0x18;
        } while (var_v1_14 < (s32) *arg1);
    }
    *arg1 = var_v0_12;
}
#endif

// Jumptable, doable
#if 1 // NMDRAFT func_global_asm_807065F8
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_109660/func_global_asm_807065F8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_807065F8(s16 arg0, u8 *arg1, u8 *arg2, u8 *arg3) {
    Struct80754F58 *temp_a2_88;
    Struct80754F58 *temp_v1_93;
    f32 temp_f0_107;
    f32 var_f16_162;
    f32 var_f6_108;
    f32 var_f8_216;
    s16 temp_a1_94;
    s32 temp_lo_74;
    s32 temp_t5_73;
    s32 var_v0_66;
    u8 temp_a3_95;
    u8 temp_t0_154;
    u8 temp_t1_208;

    if (current_map >= 0x4C) {
        switch (current_map);                       /* switch 1; jump table: jtbl_global_asm_8075DFF0 */
    } else if (current_map >= 0xF) {
        switch (current_map) {                      /* switch 2 */
        case MAP_STEALTHY_SNOOP_NORMAL:             /* switch 2 */
        case MAP_MAD_MAZE_MAUL_HARD:                /* switch 2 */
        case MAP_STASH_SNATCH_NORMAL:               /* switch 2 */
        case MAP_MAD_MAZE_MAUL_EASY:                /* switch 2 */
        case MAP_MAD_MAZE_MAUL_NORMAL:              /* switch 2 */
        case MAP_STASH_SNATCH_EASY:                 /* switch 2 */
        case MAP_STASH_SNATCH_HARD:                 /* switch 2 */
        case MAP_MAD_MAZE_MAUL_INSANE:              /* switch 1 */
        case MAP_STASH_SNATCH_INSANE:               /* switch 1 */
        case MAP_STEALTHY_SNOOP_VERY_EASY:          /* switch 1 */
        case MAP_STEALTHY_SNOOP_EASY:               /* switch 1 */
        case MAP_STEALTHY_SNOOP_HARD:               /* switch 1 */
            *arg1 = 0x3F;
            *arg2 = 0x3F;
            *arg3 = 0x3F;
            return;
        }
    } else {
        if (current_map == MAP_AZTEC_BEETLE_RACE) {
            var_v0_66 = 0;
            if (arg0 < M2C_FIELD(D_global_asm_80754F58, s16 *, 6)) {
                do {
                    temp_t5_73 = (var_v0_66 + 1) & 0xFF;
                    temp_lo_74 = temp_t5_73 * 6;
                    var_v0_66 = temp_t5_73;
                } while (arg0 < M2C_FIELD((D_global_asm_80754F58 + temp_lo_74), s16 *, 6));
            }
            temp_a2_88 = &D_global_asm_80754F58[var_v0_66];
            temp_v1_93 = &D_global_asm_80754F58[var_v0_66];
            temp_a1_94 = M2C_FIELD(temp_v1_93, s16 *, 6);
            temp_a3_95 = M2C_FIELD(temp_v1_93, u8 *, 8);
            temp_f0_107 = (f32) (arg0 - temp_a1_94) / (f32) (temp_a2_88->unk0 - temp_a1_94);
            var_f6_108 = (f32) temp_a3_95;
            if ((s32) temp_a3_95 < 0) {
                var_f6_108 += 4294967296.0f;
            }
            *arg1 = (u8) (u32) (((f32) (M2C_FIELD(temp_a2_88, u8 *, 2) - temp_a3_95) * temp_f0_107) + var_f6_108);
            temp_t0_154 = M2C_FIELD(temp_v1_93, u8 *, 9);
            var_f16_162 = (f32) temp_t0_154;
            if ((s32) temp_t0_154 < 0) {
                var_f16_162 += 4294967296.0f;
            }
            *arg2 = (u8) (u32) (((f32) (M2C_FIELD(temp_a2_88, u8 *, 3) - temp_t0_154) * temp_f0_107) + var_f16_162);
            temp_t1_208 = M2C_FIELD(temp_v1_93, u8 *, 0xA);
            var_f8_216 = (f32) temp_t1_208;
            if ((s32) temp_t1_208 < 0) {
                var_f8_216 += 4294967296.0f;
            }
            *arg3 = (u8) (u32) (((f32) (M2C_FIELD(temp_a2_88, u8 *, 4) - temp_t1_208) * temp_f0_107) + var_f8_216);
            return;
        }
    default:                                        /* switch 2 */
    default:                                        /* switch 1 */
        *arg1 = 0xFF;
        *arg2 = 0xFF;
        *arg3 = 0xFF;
    }
}
#endif

extern Struct80754F58 D_global_asm_80754F58[];

/*
void func_global_asm_807065F8(s16 arg0, u8 *arg1, u8 *arg2, u8 *arg3) {
    f32 temp_f0;
    f32 var_f16;
    f32 var_f6;
    f32 var_f8;
    s16 temp_a1;
    u8 i;
    u8 temp_a3;
    u8 temp_t0;
    u8 temp_t1;
    Struct80754F58 *temp_a2;
    Struct80754F58 *temp_v1;

    switch (current_map) {
        case MAP_AZTEC_BEETLE_RACE:
            for (i = 0; arg0 < D_global_asm_80754F58[i].unk0;) {
                i++;
            }
            temp_a2 = &D_global_asm_80754F58[i];
            temp_v1 = &D_global_asm_80754F58[i];
            temp_a1 = temp_v1[1].unk0;
            temp_a3 = temp_v1[1].unk2;
            temp_f0 = (arg0 - temp_a1) / (temp_a2->unk0 - temp_a1);
            var_f6 = temp_a3;
            *arg1 = ((temp_a2->unk2 - temp_a3) * temp_f0) + var_f6;
            temp_t0 = temp_v1[1].unk2;
            var_f16 = temp_t0;
            *arg2 = ((temp_a2->unk2 - temp_t0) * temp_f0) + var_f16;
            temp_t1 = temp_v1[2].unk0;
            var_f8 = temp_t1;
            *arg3 = ((temp_a2->unk4 - temp_t1) * temp_f0) + var_f8;
            break;
        case MAP_STEALTHY_SNOOP_NORMAL:
        case MAP_MAD_MAZE_MAUL_HARD:
        case MAP_STASH_SNATCH_NORMAL:
        case MAP_MAD_MAZE_MAUL_EASY:
        case MAP_MAD_MAZE_MAUL_NORMAL:
        case MAP_STASH_SNATCH_EASY:
        case MAP_STASH_SNATCH_HARD:
        case MAP_MAD_MAZE_MAUL_INSANE:
        case MAP_STASH_SNATCH_INSANE:
        case MAP_STEALTHY_SNOOP_VERY_EASY:
        case MAP_STEALTHY_SNOOP_EASY:
        case MAP_STEALTHY_SNOOP_HARD:
            *arg1 = 0x3F;
            *arg2 = 0x3F;
            *arg3 = 0x3F;
            break;
        default:
            *arg1 = 0xFF;
            *arg2 = 0xFF;
            *arg3 = 0xFF;
            break;
    }
}
*/

typedef struct Struct807069A4_12C {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
} Struct807069A4_12C;

void func_global_asm_807063B8(Struct807069A4_12C*, u8*, s32, f32);
void func_global_asm_807065F8(s16, u8*, u8*, u8*);
extern f32 D_global_asm_80754CE4;
extern Mtx D_global_asm_807FD8A8[];
extern Mtx D_global_asm_807FD928;
    
Gfx* func_global_asm_807069A4(Gfx* dl, f32 arg1, f32 arg2, s32 arg3, f32 arg4, f32 arg5) {
    PlayerAdditionalActorData* PaaD;
    s32 i;
    f32 var_f2;
    Struct807069A4_12C sp12C[5];
    u8 sp12B;
    f32 var_f12;
    Actor* temp_s3;
    f32 temp_fv0;
    f32 spDC[4][4];
    f32 sp9C[4][4];
    u8 sp9B;
    u8 sp9A;
    u8 sp99;
    f32 temp_f0; // 94
    f32 temp_fa1;

    temp_f0 = 5.6f / D_global_asm_80754CE4;
    temp_s3 = character_change_array->playerPointer;
    PaaD = temp_s3->PaaD;
    guScaleF(spDC, temp_f0, temp_f0, temp_f0);
    guTranslateF(sp9C, -2560.0f, -1920.0f, 0.0f);
    guMtxCatF(spDC, sp9C, spDC);
    temp_fv0 = (f32) ((0x1000 - PaaD->unk104->x_rotation) & 0xFFF);
    temp_fv0 *= 0.087890625f;
    guRotateF(sp9C, temp_fv0, 0, 0, 1);
    guMtxCatF(spDC, sp9C, spDC);
    guTranslateF(sp9C, 2560.0f, 1920.0f, 0.0f);
    guMtxCatF(spDC, sp9C, spDC);
    guMtxF2L(spDC, &D_global_asm_807FD8A8[D_global_asm_807444FC]);
    arg1 = 6.2831855f - arg1;
    arg2 = (arg4 / arg5) * (6.2831855f - arg2);
    if (D_global_asm_807FD8A0 == NULL) {
        D_global_asm_807FD8A0 = getPointerTableFile(TABLE_14_TEXTURES_HUD, arg3, 0U, 0U);
    }
    gSPMatrix(dl++, &D_global_asm_807FD8A8[D_global_asm_807444FC], G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPMatrix(dl++, &D_global_asm_807FD928, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gDPPipeSync(dl++);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineMode(dl++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    func_global_asm_807065F8(temp_s3->y_position, &sp9B, &sp9A, &sp99);
    gDPSetPrimColor(dl++, 0, 0, sp9B, sp9A, sp99, 0xFF);
    gSPLoadGeometryMode(dl++, 0);
    gSPSetGeometryMode(dl++, G_SHADE | G_SHADING_SMOOTH);
    var_f2 = arg1 * 0.15915494f * D_global_asm_80754CE4;
    var_f12 = arg2 * 0.15915494f * D_global_asm_80754CE4;
    temp_fa1 = 1.0f / temp_f0;
    while (var_f2 > 1.0f) {
        var_f2 -= 1.0f;
    }
    while (var_f12 > 1.0f) {
        var_f12 -= 1.0f;
    }
    var_f2 *= arg4;
    var_f12 *= arg5;
    sp12C[0].unk0 = var_f2 - (460.0f * temp_fa1 * 0.5f);
    sp12C[0].unk4 = var_f12 - (380.0f * temp_fa1 * 0.5f);
    sp12C[0].unk8 = (460.0f * temp_fa1 * 0.5f) + var_f2;
    sp12C[0].unkC = (380.0f * temp_fa1 * 0.5f) + var_f12;
    sp12C[0].unk10 = -70.0f * temp_fa1;
    sp12C[0].unk14 = -70.0f * temp_fa1;
    sp12B = 1;
    func_global_asm_807063B8(sp12C, &sp12B, 0, arg4);
    func_global_asm_807063B8(sp12C, &sp12B, 1, arg5);
    for (i = 0; i < sp12B; i++) {
        func_global_asm_80702464(&dl, D_global_asm_807FD8A0, 0,
            (u32) arg4,
            (u32) arg5,
            0x20, 0x20,
            sp12C[i].unk0, sp12C[i].unk4, sp12C[i].unk8,
            sp12C[i].unkC, sp12C[i].unk10, sp12C[i].unk14,
            0x10U, 0x10U);
    }
    return dl;
}

extern s16 D_global_asm_80754CEC[];
extern s16 D_global_asm_80754CE0;

Gfx* func_global_asm_80706F90(Gfx* dl) {
    // have to be function static
    static s16 D_global_asm_80754F70 = 0;
    static s16 D_global_asm_80754F74 = 0;

    s32 i;
    s32 spF8;
    s32 spF4;
    s32 var_t4;
    s32 temp_fp;
    s32 var_t5;
    u16 spE6;
    s16 var_s4;
    void *a2;

    gSPLoadGeometryMode(dl++, 0);
    gSPSetGeometryMode(dl++, G_SHADE | G_SHADING_SMOOTH);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineMode(dl++, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
    gDPSetTexturePersp(dl++, G_TP_NONE);
    gDPSetTextureFilter(dl++, G_TF_POINT);
    gSPTexture(dl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPPipeSync(dl++);
    var_s4 = D_global_asm_80754F74 + D_global_asm_80754CE0;
    if (var_s4 < 0) {
        var_s4 += 0x200;
    }
    if (var_s4 >= 0x200) {
        var_s4 -= 0x200;
    }
    if (D_global_asm_807FD978[0] == NULL) {
        for (i = 0; i < 8; i++) {
            D_global_asm_807FD978[i] = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, D_global_asm_80754CEC[i], 0U, 0U);
        }
    }
    spE6 = 0;
    for (spF4 = 0x40; spF4 >= 0; spF4 -= 0x40) {
        spF8 = 0;
        while (spF8 < 0x80) {
            gDPPipeSync(dl++);
            a2 = D_global_asm_807FD978[spE6];
            gDPLoadTextureBlock(dl++,
                OS_PHYSICAL_TO_K0(a2),
                G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 64, 0,
                G_TX_NOMIRROR | G_TX_CLAMP,
                G_TX_NOMIRROR | G_TX_CLAMP,
                G_TX_NOMASK, G_TX_NOMASK,
                G_TX_NOLOD, G_TX_NOLOD);
            var_t4 = (spF8 << 2) - D_global_asm_80754F70;
            for (var_t5 = 0; var_t5 < 4; var_t5++) {
                temp_fp = (spF4 << 2) - var_s4;
                gSPScisTextureRectangle(
                    dl++,
                    var_t4,
                    temp_fp,
                    var_t4 + 0x80,
                    temp_fp + 0x100,
                    0,
                    0,
                    0x7FF,
                    1024,
                    -1024
                );
                temp_fp += 0x200;
                gSPScisTextureRectangle(
                    dl++,
                    var_t4,
                    temp_fp,
                    var_t4 + 0x80,
                    temp_fp + 0x100,
                    0,
                    0,
                    0x7FF,
                    1024,
                    -1024
                );
                temp_fp += 0x200;
                gSPScisTextureRectangle(
                    dl++,
                    var_t4,
                    temp_fp,
                    var_t4 + 0x80,
                    temp_fp + 0x100,
                    0,
                    0,
                    0x7FF,
                    1024,
                    -1024
                );
                var_t4 += 0x200;
            }

            spF8 += 0x20, spE6++;
        }
    }

    D_global_asm_80754F70 += 4;
    D_global_asm_80754F74 += 4;
    if (D_global_asm_80754F70 >= 0x200) {
        D_global_asm_80754F70 = 0;
    }
    if (D_global_asm_80754F74 >= 0x200) {
        D_global_asm_80754F74 = 0;
    }
    gDPPipeSync(dl++);
    gDPSetTexturePersp(dl++, G_TP_PERSP);
    gDPSetTextureFilter(dl++, G_TF_BILERP);
    return dl;
}

Gfx *func_global_asm_8070770C(Gfx *dl) {
    gDPPipeSync(dl++);
    gDPSetRenderMode(dl++, G_RM_NOOP, G_RM_NOOP2);
    gDPSetFillColor(dl++, 0x00010001);
    gDPSetCycleType(dl++, G_CYC_FILL);
    gDPSetScissor(
        dl++,
        G_SC_NON_INTERLACE,
        D_global_asm_80744498,
        D_global_asm_8074449C,
        D_global_asm_807444A0,
        D_global_asm_807444A4
    );
    gDPFillRectangle(
        dl++,
        D_global_asm_80744498,
        D_global_asm_8074449C,
        D_global_asm_807444A0 - 1,
        D_global_asm_807444A4 - 1
    );
    gDPPipeSync(dl++);
    gDPSetScissor(
        dl++,
        G_SC_NON_INTERLACE,
        character_change_array[0].unk270[0],
        character_change_array[0].unk270[1],
        character_change_array[0].unk270[2],
        character_change_array[0].unk270[3]
    );
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    return dl;
}

Gfx* func_global_asm_80705F5C(Gfx*, s16, s16, u8);       /* extern */
Gfx* func_global_asm_807069A4(Gfx*, f32, f32, s32, f32, f32); /* extern */
extern f32 D_global_asm_80754CE8;
extern s16 D_global_asm_807FD800;
extern f32 loading_zone_transition_speed;
extern u8 loading_zone_transition_type;

Gfx* func_global_asm_80707980(Gfx* dl, f32 arg1, f32 arg2, s32 arg3, s16 arg4) {
    f32 temp_f0;
    f32 var_f2;
    f32 temp_f2;
    f32 var_f14;
    f32 var_f16;
    f64 temp_f12;
    s16 temp_v0;
    s32 var_v0;

    gDPPipeSync(dl++);
    if ((loading_zone_transition_speed != 0.0f) && (loading_zone_transition_type == 3)) {
        dl = func_global_asm_8070770C(dl);
    }
    switch (current_map) {
        case MAP_FUNGI_DOGADON:
        case MAP_FACTORY_MAD_JACK:
        case MAP_AZTEC_DOGADON:
        case MAP_TRAINING_GROUNDS_END_SEQUENCE:
            return dl;
        case MAP_AZTEC_BEETLE_RACE:
            dl = func_global_asm_807069A4(dl, arg1, arg2, 0x2D, 320.0f, 240.0f);
            break;
        case MAP_KROOL_BARREL_LANKY_MAZE:
        case MAP_STEALTHY_SNOOP_NORMAL_NO_LOGO:
        case MAP_STEALTHY_SNOOP_NORMAL:
        case MAP_MAD_MAZE_MAUL_HARD:
        case MAP_STASH_SNATCH_NORMAL:
        case MAP_MAD_MAZE_MAUL_EASY:
        case MAP_MAD_MAZE_MAUL_NORMAL:
        case MAP_STASH_SNATCH_EASY:
        case MAP_STASH_SNATCH_HARD:
        case MAP_MAD_MAZE_MAUL_INSANE:
        case MAP_STASH_SNATCH_INSANE:
        case MAP_STEALTHY_SNOOP_VERY_EASY:
        case MAP_STEALTHY_SNOOP_EASY:
        case MAP_STEALTHY_SNOOP_HARD:
            dl = func_global_asm_807069A4(dl, arg1, arg2, 0x2E, 320.0f, 240.0f);
            break;
        case MAP_AZTEC:
            switch (character_change_array->chunk) {
                case 0:
                case 1:
                case 3:
                case 6:
                case 8:
                case 10:
                    dl = func_global_asm_8070770C(dl);
                    break;
                default:
                    func_global_asm_80705C00(0x3E8, 0x4E20, 0U);
                    dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 0, 0, 0, -1, 0.0f);
                    break;
            }
            break;
        case MAP_GALLEON:
            temp_v0 = character_change_array->chunk;
            if (((temp_v0 != 7) && (temp_v0 != 6) && (temp_v0 != 8) && (temp_v0 != 0)) || (D_global_asm_807FD800 != 0)) {
                if ((gPlayerPointer->unk12C == 9) || (gPlayerPointer->unk12C == 0xB) || (gPlayerPointer->unk12C == 3)) {
                    var_v0 = 1;
                } else {
                    var_v0 = 0;
                }
                dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 0, 0, var_v0, 9, 0.0f);
            }
            break;
        case MAP_GALLEON_SEAL_RACE:
            func_global_asm_80705C00(0xBB8, 0x2328, 0U);
            dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 0, 0, 0, -1, 0.0f);
            break;
        case MAP_JAPES_MOUNTAIN:
            dl = func_global_asm_8070770C(dl);
            break;
        case MAP_TRAINING_GROUNDS:
            dl = func_global_asm_8070770C(dl);
            break;
        case MAP_JAPES:
            switch (character_change_array->chunk) {                        /* switch 3 */
            case 8:                                     /* switch 3 */
            case 9:                                     /* switch 3 */
            case 12:                                    /* switch 3 */
            case 16:                                    /* switch 3 */
                dl = func_global_asm_8070770C(dl);
                break;
            case 11:                                    /* switch 3 */
            case 14:                                    /* switch 3 */
                func_global_asm_80705C00(0, 0x7530, 1U);
                dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 4, 4, 1, -1, 0.0f);
                break;
            default:                                    /* switch 3 */
                func_global_asm_80705C00(0, 0x7530, 0U);
                dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 4, 4, 0, -1, 0.0f);
                break;
            }
            break;
        case MAP_JAPES_ARMY_DILLO:
            dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 3, 3, 1, -1, 0.0f);
            dl = func_global_asm_80705F5C(dl, 0, 0x7D00, 0);
            break;
        case MAP_FUNGI:
            if ((character_change_array->chunk >= 0xC) && (character_change_array->chunk < 0x12)) {
                dl = func_global_asm_8070770C(dl);
            } else {
                func_global_asm_80705C00(0, 0x5DC0, 1U);
                dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 2, 2, 1, -1, 0.0f);
                dl = func_global_asm_80705F5C(dl, 0, 0x5DC0, 1);
            }
            break;
        case MAP_FUNGI_MINECART:
            dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 1, 1, 1, -1, 0.0f);
            break;
        case MAP_DK_ISLES_OVERWORLD:
            if (func_global_asm_8061CB50() != 0) {
                var_f14 = character_change_array->look_at_eye[0];
                var_f16 = character_change_array->look_at_eye[2];
            } else {
                var_f14 = gPlayerPointer->position.f[0];
                var_f16 = gPlayerPointer->position.f[2];
            }
            temp_f0 = var_f14 - 3000.0f;
            temp_f2 = var_f16 - 5000.0f;
            temp_f0 = sqrtf(SQ(temp_f0) + SQ(temp_f2));
            if (temp_f0 < 2500.0f) {
                temp_f12 = (f64) ((2500.0f - temp_f0) / 1000.0f);
                var_f2 = MIN(1.0, temp_f12);
                func_global_asm_8068B830((s16) (s32) (2.0f + var_f2), (s16) (s32) (var_f2 * 400.0f), (s16) (s32) (var_f2 * 30.0f));
                func_global_asm_8068B8A4((f32) (((f64) var_f2 * -0.6) + 1.0));
            } else {
                func_global_asm_8068B8FC();
                func_global_asm_8068B8A4(1.0f);
            }
            func_global_asm_80705C00(0xBB8, 0x4E20, 0U);
            dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 5, 6, 1, -1, 0.0f);
            break;
        case MAP_DK_ISLES_DK_THEATRE:
        case MAP_ROCK_INTRO_STORY:
            func_global_asm_80705C00(0xBB8, 0x4E20, 0U);
            dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 5, 5, 1, -1, 0.0f);
            break;
        case MAP_GALLEON_PUFFTOSS:
            dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 6, 6, 1, -1, 0.0f);
            dl = func_global_asm_80705F5C(dl, 0xC8, 0x4268, 0);
            break;
        case MAP_CASTLE:
            dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 6, 6, 1, -1, 0.0f);
            dl = func_global_asm_80705F5C(dl, 0x3E8, 0x2EE0, 0);
            break;
        case MAP_KLUMSY_ENDING:
            func_global_asm_80705C00(0x8FC, 0x1388, 0U);
            dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 7, 7, 0, -1, 0.0f);
            break;
        case MAP_BLOOPERS_ENDING:
            gDPSetFillColor(dl++, 0xFFFFFFFF);
            goto block_55;
        case MAP_GALLEON_BARREL_BLAST:
            gDPSetFillColor(dl++, 0xFFC1FFC1);
            goto block_55;
        case MAP_MAIN_MENU:
            func_global_asm_80705C00(0x8FC, 0x1388, 1U);
            dl = func_global_asm_80704B20(dl, arg1, arg2, arg3, 7, 6, 0, -1, D_global_asm_80754CE8);
            dl = func_global_asm_80705F5C(dl, 0xC8, 0x2EE0, 2);
            break;
            
        default:
            gDPSetFillColor(dl++, 0x00010001);
    block_55:
            gDPSetRenderMode(dl++, G_RM_NOOP, G_RM_NOOP2);
            gDPSetCycleType(dl++, G_CYC_FILL);
            gDPFillRectangle(dl++,
                character_change_array[arg4].unk270[0],
                character_change_array[arg4].unk270[1],
                character_change_array[arg4].unk270[2] - 1,
                character_change_array[arg4].unk270[3] - 1
            );
            gDPPipeSync(dl++);
            gDPSetCycleType(dl++, G_CYC_1CYCLE);
            break;
    }
    D_global_asm_80754CE8 = 0.0f;
    gDPPipeSync(dl++);
    return dl;
}

Gfx* func_global_asm_80706F90(Gfx*);

Gfx *func_global_asm_8070835C(Gfx *dl, s16 arg1) {
    s32 var_a1;
    s32 var_v0;
    s32 new_var;

    if ((cc_number_of_players > 1) || (global_properties_bitfield & 0x10) == 0) {
        if (current_map == MAP_MAIN_MENU) {
            dl = func_global_asm_80706F90(dl);
        } else {
            new_var = (global_properties_bitfield & 2) == 0;
            var_a1 = new_var;
            if (cc_number_of_players > 1) {
                // fake match
                if (1) { 
                }

                var_v0 = current_map == MAP_KONG_BATTLE_ARENA_2 ? FALSE : TRUE;
                var_v0 |= (D_global_asm_807552E4.unk8 > 1);
                var_a1 |= var_v0;
            }
            if (!var_a1) {
                return dl;
            }
            gDPPipeSync(dl++);
            gDPSetRenderMode(dl++, G_RM_NOOP, G_RM_NOOP2);
            gDPSetFillColor(dl++, 0x00010001);
            gDPSetCycleType(dl++, G_CYC_FILL);
            gDPFillRectangle(dl++,
                             character_change_array[arg1].unk270[0],
                             character_change_array[arg1].unk270[1],
                             character_change_array[arg1].unk270[2] - 1,
                             character_change_array[arg1].unk270[3] - 1);
            gDPPipeSync(dl++);
            gDPSetCycleType(dl++, G_CYC_1CYCLE);
        }
    } else {
        dl = func_global_asm_80707980(dl,
                                      character_change_array[arg1].unk2D4,
                                      character_change_array[arg1].unk2D8,
                                      &character_change_array[arg1].unk108[D_global_asm_807444FC],
                                      arg1);
    }
    return dl;
}

void func_global_asm_80708574(f32 arg0) {
    // TODO: Clamp macro?
    if (arg0 < 0.0) {
        arg0 = 0.0f;
    }
    if (arg0 > 1.0) {
        arg0 = 1.0f;
    }
    D_global_asm_80754CE8 = arg0;
}