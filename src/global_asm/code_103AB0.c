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
extern u16 *D_global_asm_807FD8A0;
extern Mtx D_global_asm_807FD928;
extern f32 D_global_asm_807FD968;
extern f32 D_global_asm_807FD96C;
extern f32 D_global_asm_807FD970;
extern s32 D_global_asm_807FD978;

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
    dl = displayImage(displayImage(displayImage(displayImage(displayImage(dl, 0x39U, 3, 1, 0x40, 0x40, 0x50, 0x50, 0.5f, 0.5f, 0, 0.0f), 0x39U, 3, 1, 0x40, 0x40, 0xF0, 0x50, 0.5f, 0.5f, 0x5A, 0.0f), 0x39U, 3, 1, 0x40, 0x40, 0xF0, 0xA0, 0.5f, 0.5f, 0xB4, 0.0f), 0x39U, 3, 1, 0x40, 0x40, 0x50, 0xA0, 0.5f, 0.5f, 0x10E, 0.0f), 0x3BU, 3, 1, 0x30, 0x30, 0xA0, 0x78, 1.0f, 1.0f, 0, 0.0f);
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
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_806FFC04.s")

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
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_80700088.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_8070033C.s")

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

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct80754BC4_unk0;

typedef struct {
    Struct80754BC4_unk0 unk0[8];
} Struct80754BC4;

extern Struct80754BC4 D_global_asm_80754BC4;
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

#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_80700BF4.s")

// Displaylist stuff
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_80701098.s")

void func_global_asm_80701C90(void) {
    D_global_asm_807FD890 = 1;
}

// Jumptable, displaylist stuff, doable
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_80701CA0.s")

// TODO: Is this signature correct?
void func_global_asm_807024E0(Gfx**, void*, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);

void func_global_asm_807023E8(Gfx **dl, void *texture, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 argA, f32 argB, f32 argC) {
    func_global_asm_807024E0(dl, texture, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, argA, argB, argC, 1, 0x10, 0, 0);
}

void func_global_asm_80702464(Gfx **dl, void *texture, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 argA, f32 argB, f32 argC, u8 argD, u8 argE) {
    func_global_asm_807024E0(dl, texture, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, argA, argB, argC, argD, argE, 0, 0);
}

// Displaylist stuff
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_807024E0.s")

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
extern Vtx D_global_asm_80754C08[];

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
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_80704298.s")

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

// Match, aside from some address issues
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_80704484.s")

Gfx* func_global_asm_80703AB0(Gfx*, u8);
Gfx* func_global_asm_80703CF8(Gfx*, u8);
void func_global_asm_8070B324(f32, s32, s32 *);             /* extern */

extern u8 D_global_asm_80750AC0;
extern s32 D_global_asm_80754CC8[];
extern s16 D_global_asm_8076A0AA;
extern u8 D_global_asm_8076A0B1;
extern f32 D_global_asm_807FD888;
extern f32 loading_zone_transition_speed;

/*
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
                s32 sp44[3] = { 0 };
                s32 pad;
                func_global_asm_8070B324(1.0f - sp54, loading_zone_transition_speed >= 0.0f, sp44);
            }
        }
    }
    return dl;
}
*/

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

typedef struct Struct80754ED8 {
    void *unk0;
    u8 pad4[0x22 - 0x4];
    s16 unk22;
} Struct80754ED8;

extern Struct80754ED8 *D_global_asm_80754ED8[];
extern rgb D_global_asm_80754EF8[8][4];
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
    temp_t2 = D_global_asm_80754ED8[arg4]->unk22;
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
    D_global_asm_807FD978 = 0;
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

// Displaylist stuff, close
// https://decomp.me/scratch/KwbFD
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_80705F5C.s")

/*
Gfx *func_global_asm_80705F5C(Gfx *dl, s16 arg1, s16 arg2, u8 arg3) {
    s16 sp76;
    f32 x;
    f32 y;
    f32 var_f2;
    f32 var_f0;
    u8 alpha;
    f32 sp58[3];

    alpha = 0xFF;
    if (arg3 == 1) {
        func_global_asm_80659620(&sp58[2], &sp58[1], &sp58[0], gPlayerPointer->unk12C);
        var_f2 = MIN(1.0, (1.0 - sp58[1]) / 0.7);
        alpha = (u8)(var_f2 * 255.0);
    } else if (arg3 == 2) {
        var_f0 = D_global_asm_80754CE8 - 0.5;
        if (var_f0 < 0.0) {
            var_f0 = 0.0f;
        }
        var_f2 = var_f0 * 512.0;
        if (255.0 < var_f2) {
            var_f2 = 255.0f;
        }
        alpha = (u8)var_f2;
    }
    sp58[2] = var_f2;
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, alpha);
    sp76 = func_global_asm_80612794(arg1) * 32767.0;
    func_global_asm_80626F8C(sp76, arg2 - (f32)(8.0 * character_change_array->unk2CA), func_global_asm_80612790(arg1) * 32767.0, &x, &y, 0, 4.0f, 0);
    if ((x > -320.0f) && (x < 1600.0f) && (y > -240.0f) && (y < 1200.0f)) {
        dl = func_global_asm_806FEDB0(dl, 0);
        gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gSPMatrix(dl++, &D_2000100, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
        dl = displayImage(dl, 0x35, 3, 1, 0x40, 0x40, x, y, 4.0f, 4.0f, 0, 0.0f);
    }
    return dl;
}
*/

#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_807063B8.s")

// Jumptable, doable
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_807065F8.s")

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct80754F58;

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

// Displaylist stuff - Matches outside of just address weirdness
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_103AB0/func_global_asm_80706F90.s")

extern s16 D_global_asm_80754CEC[];
extern s16 D_global_asm_80754CE0;

/*
Gfx* func_global_asm_80706F90(Gfx* dl) {
    // have to be function static
    static s16 D_global_asm_80754F70 = 0;
    static s16 D_global_asm_80754F74 = 0;

    // this is an optional function static, it would make sense to live in here tho
    static void *D_global_asm_807FD978[8];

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
*/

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

Gfx* func_global_asm_80705F5C(Gfx*, s16, s16, s16);       /* extern */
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

Gfx* func_global_asm_80706F90(Gfx*);               /* extern */
extern s32 D_global_asm_807552EC;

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
                var_v0 |= (D_global_asm_807552EC > 1);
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
