#include "common.h"

extern s32 D_global_asm_807501E8; // TODO: Type
extern f32 D_global_asm_80750228;
extern f32 D_global_asm_8075022C;

Gfx *func_global_asm_8068C3A0(Gfx *dl, s32 arg1, s16 x, s16 y, s16 arg4) {
    f32 spA0[4][4];
    f32 sp60[4][4];
    Mtx *sp5C;
    s32 pad;

    sp5C = malloc(sizeof(Mtx));
    func_global_asm_8061134C(sp5C);
    gDPPipeSync(dl++);
    gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, arg1 + 0x80000000);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
    gDPLoadSync(dl++);\
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1023, 256);\
    gDPPipeSync(dl++);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);\
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x007C, 0x007C);
    func_global_asm_80612CA0(spA0, arg4);
    guTranslateF(sp60, x, y, 0.0f);
    guMtxCatF(spA0, sp60, spA0);
    guMtxF2L(spA0, sp5C);
    gSPMatrix(dl++, sp5C, G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    gSPVertex(dl++, osVirtualToPhysical(&D_global_asm_807501E8), 4, 0);
    gSP2Triangles(dl++, 0, 1, 2, 0, 0, 2, 3, 0);
    gSPPopMatrix(dl++, G_MTX_MODELVIEW);
    gDPPipeSync(dl++);
    return dl;
}

// Displaylist stuff
#if !defined(NONMATCHING) || defined(NMOFF_displayImage)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_910A0/displayImage.s")
#else
// C: imported/global_asm/displayImage.c (tools/import_fn.py)
#endif

// Displaylist stuff, doable
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8068D264)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_910A0/func_global_asm_8068D264.s")
#else
extern Vtx D_global_asm_80750230[4];

// Scrolling fog/sand overlay drawn as a textured quad.
// Written from the original asm: Donkey-Kong-64-Recompiled draws a texture
// rectangle instead (widescreen change).
Gfx* func_global_asm_8068D264(Gfx* dl, f32* cooldown_timer) {
    void* texture;
    f32 cooldown;
    f32 half_lag;

    cooldown = *cooldown_timer;
    half_lag = D_global_asm_80744478 * 0.5;
    texture = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0x173C, 1U, 0U);
    func_global_asm_8066B434(texture, 0x1B2, 0x46);
    gDPPipeSync(dl++);
    gDPSetScissor(dl++, G_SC_NON_INTERLACE,
        character_change_array->unk270[0],
        character_change_array->unk270[1],
        character_change_array->unk270[2],
        character_change_array->unk270[3]);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPLoadGeometryMode(dl++, 0);
    gSPSetGeometryMode(dl++, G_SHADE | G_SHADING_SMOOTH);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    if (current_map == MAP_AZTEC) {
        gDPSetPrimColor(dl++, 0, 0, 0x8A, 0x52, 0x16, 200.0f * cooldown);
    } else {
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 35.0f * cooldown);
    }
    gDPLoadTextureBlock(dl++, OS_PHYSICAL_TO_K0(texture), G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, 0,
        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
    // Both tile sizes target tile 0, as in the original.
    gDPSetTileSize(dl++, G_TX_RENDERTILE, (s32)D_global_asm_8075022C, (s32)D_global_asm_80750228, 0xFC, 0xFC);
    gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 0, 1, 0,
        G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD);
    gSPMatrix(dl++, &D_2000080, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPVertex(dl++, osVirtualToPhysical(D_global_asm_80750230), 4, 0);
    gSP2Triangles(dl++, 0, 1, 2, 0, 0, 2, 3, 0);
    gDPPipeSync(dl++);

    if (current_map == MAP_AZTEC) {
        D_global_asm_80750228 -= (2.0 * half_lag);
        D_global_asm_8075022C -= (14.0 * half_lag);
    } else {
        D_global_asm_80750228 -= (f64)half_lag;
        D_global_asm_8075022C -= (0.5 * half_lag);
    }
    if (D_global_asm_80750228 < 0.0) {
        D_global_asm_80750228 = 255.0f;
    }
    if (D_global_asm_8075022C < 0.0) {
        D_global_asm_8075022C = 255.0f;
    }
    return dl;
}
#endif

void func_global_asm_8068D8C8(Gfx *dl, s32 arg1) {
    gSPDisplayList(dl++, &D_1000118);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xA0);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gSPMatrix(dl++, &D_2000080, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    // TODO: What does the object_timer expression do? Any better way to represent it?
    displayImage(dl, ((((u32)object_timer >> 1) & 0xF) + 0x8F), 0, 2, 0x20, 0x20, 0x118, 0xD2, 1.0f, 1.0f, 0, 0.0f);
}

// Displaylist stuff, regalloc, close
// https://decomp.me/scratch/FUjaF
#if 1 // NMDRAFT func_global_asm_8068D9DC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_910A0/func_global_asm_8068D9DC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8068D9DC(void *arg0, void *arg1) {
    s8 sp3C;
    s8 sp38;
    Gfx *temp_s0_76;
    void *temp_s0_29;
    void *temp_s0_40;

    temp_s0_29 = arg0 + 8;
    M2C_FIELD(arg0, s32 *, 0) = 0xDE000000;
    M2C_FIELD(arg0, Gfx ****, 4) = &D_1000118;
    temp_s0_40 = temp_s0_29 + 8;
    M2C_FIELD(arg0, s32 *, 8) = 0xFC119623;
    M2C_FIELD(temp_s0_29, s32 *, 4) = 0xFF2FFFFF;
    M2C_FIELD(temp_s0_40, s32 *, 4) = -0x6A;
    M2C_FIELD(temp_s0_29, s32 *, 8) = 0xFA000000;
    _sprintf(&sp3C, "%d", M2C_FIELD(arg1, s32 *, 0x14), temp_s0_40);
    temp_s0_76 = printStyledText(printStyledText(temp_s0_40 + 8, 3, 0x424, 0x50, (u8 *) &sp3C, 1U), 1, 0x50, 0x50, "HIT", 1U);
    _sprintf(&sp38, "%d", M2C_FIELD(arg1, s32 *, 0x1C));
    printStyledText(temp_s0_76, 3, 0x50, 0xB0, (u8 *) &sp38, 1U);
}
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 *unk14;
    s32 unk18;
    u8 *unk1C;
} Struct8068D9DC_arg1;

// Gfx *func_global_asm_8068D9DC(Gfx *dl, Struct8068D9DC_arg1 *arg1) {
//     int new_var;
//     s32 var0;
//     char sp3C[4];
//     char sp38[4];
    
    

//     gSPDisplayList(dl++, &D_1000118);
//     gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
//     gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0x96);
//     _sprintf(sp3C, "%d", arg1->unk14);
//     //
//     dl = printStyledText(dl, 3, 0x424, 0x50, sp3C, 1);
//     new_var = (!arg1->unk14) && (!arg1->unk14);
//     dl = printStyledText(dl, 1, 0x50, 0x50, "HIT", 1);
//     new_var = (!arg1->unk14) && (!arg1->unk14);
//     _sprintf(sp38, "%d", arg1->unk1C);
//     return printStyledText(dl, 3, 0x50, 0xB0, sp38, 1);
// }

Gfx *func_global_asm_8068DAF4(Gfx *dl, u8 *arg1) {
    char sp38[8];

    gSPDisplayList(dl++, &D_1000118);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0x96);

    _sprintf(sp38, "%d", *arg1);
    return printStyledText(dl, 3, 260, 80, sp38, 1);
}

typedef struct {
    OSTime start_time;
    s64 duration;
    u64 time_remaining;
    u64 unk18;
} Struct8068DBA4_arg1;

Gfx *func_global_asm_8068DBA4(Gfx *dl, Struct8068DBA4_arg1 *arg1) {
    char sp34[12];

    gSPDisplayList(dl++, &D_1000118);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0x96);

    _sprintf(sp34, "%d", (s32)arg1->time_remaining);
    return printStyledText(dl, 3, 0x370, 0x50, sp34, 1);
}

#define MATH_HALF_PI_D 1.5707963705062866

Gfx* func_global_asm_8068DC54(Gfx* dl, s16 arg1, s16 arg2, s16* arg3, s16 arg4, u8* arg5) {
    f32 sp74;
    s16 temp_s0;
    u8 sp70[2];
    s16 temp_v1;
    u8 sp6C[2];
    s16 var_s0;
    u8 sp68[2];
    s16 temp_f6;
    u8 sp64[2];
    s8 sp60[4];
    s16 sp5E;
    s16 var_v1;
    s32 var_v1_2;
    s16 temp_f18;
    u8 temp;

    sp5E = arg4 < arg3[0] ? -1 : 1;
    if (arg4 != arg3[0]) {
        if (arg5[0] != 0) {
            arg5[0]--;
            if (!arg5[0]) {
                arg3[0] += sp5E;
                if (arg4 != arg3[0]) {
                    arg5[0] = 0xC;
                }
            }
        } else {
            arg5[0] = 0xC;
        }
    }
    dl = func_global_asm_805FD030(dl);
    gDPSetScissor(dl++, G_SC_NON_INTERLACE, arg1, arg2, arg1 + 0x34, arg2 + 0x1B);
    var_s0 = 0;
    for (var_v1 = arg3[0]; var_v1 >= 0x64; var_v1 -= 0x64, var_s0++) {
    }
    if (var_v1 == 0x63) {
        var_s0++;
    }
    sp70[0] = (var_v1 / 10) + 0x30;
    sp70[1] = 0;
    sp6C[0] = (var_v1 % 10) + 0x30;
    sp6C[1] = 0;
    sp68[0] = ((var_v1 + sp5E) / 10) + 0x30;
    sp68[1] = 0;
    sp64[0] = ((var_v1 + sp5E) % 10) + 0x30;
    sp64[1] = 0;
    sp74 = func_global_asm_80612D1C((((arg5[0] / 12.0) * MATH_HALF_PI_D) + MATH_HALF_PI_D)) * 96.0;
    if (arg4 == arg3[0]) {
        dl = printStyledText(dl, 3, arg1 * 4, arg2 * 4, &sp70, 1U);
        dl = printStyledText(dl, 3, (s16) ((arg1 * 4) + 0x50), (s16) arg2 * 4, &sp6C, 1U);
    } else if (sp70[0] != sp68[0]) {
        temp_f6 = ((arg2 * 4) - 0x60) + sp74;
        temp_f18 = ((arg2 * 4) + 4) + sp74;
        dl = printStyledText(dl, 3, arg1 * 4, temp_f6, &sp68, 1U);
        dl = printStyledText(dl, 3, arg1 * 4, temp_f18, &sp70, 1U);
        dl = printStyledText(dl, 3, (arg1 * 4) + 0x50, temp_f6, &sp64, 1U);
        dl = printStyledText(dl, 3, (arg1 * 4) + 0x50, temp_f18, &sp6C, 1U);
    } else {
        dl = printStyledText(dl, 3, arg1 * 4, arg2 * 4, &sp70, 1U);
        dl = printStyledText(dl, 3, (arg1 * 4) + 0x50, ((arg2 * 4) - 0x60) + sp74, &sp64, 1U);
        dl = printStyledText(dl, 3, (arg1 * 4) + 0x50, ((arg2 * 4) + 4) + sp74, &sp6C, 1U);
    }
    if ((arg3[0] + sp5E) >= 0x64) {
        var_v1_2 = arg1 - 0x14;
        if (var_v1_2 < 0) {
            var_v1_2 = 0;
        }
        gDPSetScissor(dl++, G_SC_NON_INTERLACE,
            var_v1_2,
            arg2,
            arg1 + 0x34,
            arg2 + 0x1B
        );
        _sprintf(&sp60, "%d", var_s0);
        if ((arg3[0] >= 0x64) && (arg3[0] != 0xC7)) {
            dl = printStyledText(dl, 3, ((arg1 * 4) - 0x50), (arg2 * 4), &sp60, 1U);
        } else if ((arg3[0] == 0x63) || (arg3[0] == 0xC7)) {
            temp_s0 = (arg1 * 4) - 0x50;
            dl = printStyledText(dl, 3, temp_s0, ((arg2 * 4) - 0x60) + sp74, &sp60, 1U);
            if (arg3[0] == 0xC7) {
                dl = printStyledText(dl, 3, temp_s0, ((arg2 * 4) + 4) + sp74, "1", 1U);
            }
        }
    }
    gDPPipeSync(dl++);
    gDPSetScissor(dl++, G_SC_NON_INTERLACE,
        character_change_array->unk270[0],
        character_change_array->unk270[1],
        character_change_array->unk270[2],
        character_change_array->unk270[3]
    );
    return dl;
}

typedef struct {
    u8 unk0;
} AAD_8068E474_unk34;

typedef struct {
    u8 unk0[0x34 - 0x0];
    AAD_8068E474_unk34 *unk34;
} AAD_8068E474;

Gfx *func_global_asm_8068E474(Gfx *dl, Actor *arg1) {
    s16 rot;
    AAD_8068E474 *aaD;
    s16 temp;

    temp = arg1->unkEC + 0x5A;
    gSPDisplayList(dl++, &D_1000118);
    gDPSetCombineMode(dl++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gSPMatrix(dl++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    if (D_global_asm_807FBB64 & 0x80000) {
        aaD = arg1->additional_actor_data;
        rot = arg1->y_rotation;
        if (rot < 0x200 || rot >= 0xE01 || (rot >= 0x601 && rot < 0xA00)) {
            if ((aaD->unk34->unk0 != 0x10) && (aaD->unk34->unk0 != 0x13)) {
                dl = displayImage(dl, (((u32)object_timer >> 1) % 12U) + 0x83, 0, 2, 0x20, 0x10, 0x78, 0x1E0, 4.0f, 4.0f, 0, 0.0f);
                dl = displayImage(dl, (((u32)object_timer >> 1) % 12U) + 0x83, 0, 2, 0x20, 0x10, 0x488, 0x1E0, 4.0f, 4.0f, 0xB4, 0.0f);
            }
        } else {
            dl = displayImage(dl, (((u32)object_timer >> 1) % 12U) + 0x83, 0, 2, 0x20, 0x10, 0x280, 0x78, 4.0f, 4.0f, 0x5A, 0.0f);
            dl = displayImage(dl, (((u32)object_timer >> 1) % 12U) + 0x83, 0, 2, 0x20, 0x10, 0x280, 0x348, 4.0f, 4.0f, 0x10E, 0.0f);
        }
    } else {
        dl = displayImage(dl, (((u32)object_timer >> 1) % 12U) + 0x83, 0, 2, 0x20, 0x10, 0xB4, 0xC8, 8.0f, 8.0f, temp, 0.0f);
    }
    return dl;
}

Gfx *func_global_asm_8068E7B4(Gfx *dl, f32 arg1, f32 arg2, s32 seconds) {
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 pad48;
    s32 pad44;
    s32 minutes;
    char sp3C[4];
    s32 y;

    sp50 = arg2 - (func_global_asm_806FD894(0x86) * 0.5f);
    _sprintf(sp3C, ":");
    sp4C = getCenterOfString(6, sp3C) * 0.5f;
    sp54 = arg1 - sp4C;
    y = sp50 * 4.0f;
    minutes = seconds / 60;
    dl = printStyledText(dl, 6, sp54 * 4.0f, y, sp3C, 1);
    _sprintf(sp3C, "%2d", minutes);
    sp54 -= getCenterOfString(0x86, sp3C);
    dl = printStyledText(dl, 0x86, sp54 * 4.0f, y, sp3C, 1);
    _sprintf(sp3C, "%02d", seconds - (minutes * 60));
    return printStyledText(dl, 0x86, (arg1 + sp4C) * 4.0f, y, sp3C, 1);
}
