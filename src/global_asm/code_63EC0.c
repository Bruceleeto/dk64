#include "common.h"
void effectWaterSetMeshHeightsAlpha(Vtx *vtx, void *water);
void effectWaterSetMeshPositionsUV(Vtx *vtx, void *water);

extern u8 D_global_asm_807F93C4;
extern f32 D_global_asm_807F93C8[2]; // x, y (TODO: probably z too)
extern f32 D_global_asm_807F93D0; // z
extern f32 D_global_asm_807F93D4;
extern f32 D_global_asm_807F93D8;
extern f32 D_global_asm_807F93DC;
extern f32 D_global_asm_807F93E0;
extern f32 D_global_asm_807F93E4;
extern f32 D_global_asm_807F93E8;

typedef struct global_asm_struct_18 {
    void (*unk0)(u8);
    Gfx *(*unk4)(Gfx *, GlobalASMStruct58 *, u8);
    void (*unk8)(GlobalASMStruct58 *);
    void* unkC[2];
    u8 unk14[4];
} GlobalASMStruct18;

// TODO: Could this just be an array of void*?
// The offsets overlap in weird ways
extern GlobalASMStruct18 D_global_asm_80748A90[];

typedef struct UnkMapGeom {
    s32 unk0;
    GlobalASMStruct58_unk0 unk4;
} UnkMapGeom;

void effectWaterInitNodes(MapGeometryHeader* arg0) {
    GlobalASMStruct58** var_fp;
    GlobalASMStruct58* temp_v0_2;
    GlobalASMStruct58_unk0* var_v1;
    s32 pad[2];
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_s4;
    u8 temp_v0;
    u8 temp_a0;
    s32 i;

    for (i = 0; i < 9; i++) {
        D_global_asm_80748A90[i].unk14[0] = 0;
    }

    D_global_asm_807F93C0 = 0;
    var_fp = &D_global_asm_807F93C0;
    temp_v0 = ((UnkMapGeom*)(arg0->unk4C + ((u8*)arg0)))->unk0;
    D_global_asm_807F93C4 = 0;
    if (temp_v0) {
        if (1) {}
        var_v1 = &((UnkMapGeom*)((arg0->unk4C + (u8*)arg0)))->unk4;
        for (i = 0; i < temp_v0; i++) {
            temp_v0_2 = malloc(sizeof(GlobalASMStruct58));
            *var_fp = temp_v0_2;
            temp_v0_2->unk0 = &var_v1[i];
            temp_v0_2->unk2C = var_v1[i].unk44;
            temp_v0_2->unk4 = 0.0f;
            temp_v0_2->unkC = 0.0f;
            temp_v0_2->unk8 = 0.0f;
            temp_v0_2->unk30 = 0;
            temp_v0_2->unk34 = 0.0f;
            temp_v0_2->unk38 = 0.0f;
            temp_v0_2->unk3C = 0.0f;
            temp_v0_2->unk4A = 0;
            temp_v0_2->unk4B = 0;
            temp_v0_2->unk10 = var_v1[i].unkC;
            temp_v0_2->unk14 = var_v1[i].unk10;
            temp_v0_2->unk18 = 0.0f;
            temp_v0_2->unk4D = 0;
            var_fp = &temp_v0_2->next;
            if (((current_map == MAP_FUNGI_DOGADON) || (current_map == MAP_AZTEC_DOGADON)) && (i == 0)) {
                temp_v0_2->unk4D = 1;
            }
            temp_s3 = ((var_v1[i].unk4A - var_v1[i].unk46) / var_v1[i].unk44) + 1;
            temp_s4 = ((var_v1[i].unk4C - var_v1[i].unk48) / var_v1[i].unk44) + 1;
            temp_v0_2->unk48 = (temp_s3 + 1) * (temp_s4 + 1);
            temp_v0_2->unk1C[0] = (s32)(malloc(temp_v0_2->unk48 * 0x10));
            effectWaterSetMeshPositionsUV((Vtx *)temp_v0_2->unk1C[0], temp_v0_2);
            effectWaterSetMeshHeightsAlpha((Vtx *)temp_v0_2->unk1C[0], temp_v0_2);
            temp_v0_2->unk1C[1] = (s32)(malloc(temp_v0_2->unk48 * 0x10));
            effectWaterSetMeshPositionsUV((Vtx *)temp_v0_2->unk1C[1], temp_v0_2);
            effectWaterSetMeshHeightsAlpha((Vtx *)temp_v0_2->unk1C[1], temp_v0_2);
            temp_s1 = ((temp_s3 * temp_s4) + ((((temp_s3 / 16) + 1) * temp_s4) * 2)) + 0xC8;
            temp_v0_2->unk24[0] = malloc(temp_s1 * sizeof(Gfx));
            temp_v0_2->unk24[1] = malloc(temp_s1 * sizeof(Gfx));
            temp_a0 = var_v1[i].unk66;
            if (D_global_asm_80748A90[temp_a0].unk14[0] == 0) {
                D_global_asm_80748A90[temp_a0].unk0(temp_a0);
                D_global_asm_80748A90[temp_a0].unk14[0] = 1;
            }
            temp_v0_2->next = 0;
        }
    }
}

void effectNodeSetTargetPosition(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        phi_v0->unk10 = arg1;
        phi_v0->unk14 = arg2;
        phi_v0->unk18 = arg3;
    }
}

void effectNodeApproachTargetPos(GlobalASMStruct58 *arg0) {
    if (arg0->unk0->unkC < arg0->unk10) {
        arg0->unk0->unkC += arg0->unk18;
        if (arg0->unk10 < arg0->unk0->unkC) {
            arg0->unk0->unkC = arg0->unk10;
        }
    } else {
        arg0->unk0->unkC -= arg0->unk18;
        if (arg0->unk0->unkC < arg0->unk10) {
            arg0->unk0->unkC = arg0->unk10;
        }
    }
    if (arg0->unk0->unk10 < arg0->unk14) {
        arg0->unk0->unk10 += arg0->unk18;
        if (arg0->unk14 < arg0->unk0->unk10) {
            arg0->unk0->unk10 = arg0->unk14;
        }
    } else {
        arg0->unk0->unk10 -= arg0->unk18;
        if (arg0->unk0->unk10 < arg0->unk14) {
            arg0->unk0->unk10 = arg0->unk14;
        }
    }
}

u8 effectGetTableFlag(GlobalASMStruct58 *arg0) {
    return D_global_asm_80748A90[arg0->unk0->unk66].unk14[1];
}

void effectUpdateNodes(void) {
    GlobalASMStruct58 *phi_s0 = D_global_asm_807F93C0;

    while (phi_s0) {
        phi_s0->unk4C = 0;
        effectNodeApproachTargetPos(phi_s0);
        phi_s0 = phi_s0->next;
    }
    if (!(global_properties_bitfield & 2)) {
        waterRippleStep();
    }
}

#if !defined(NONMATCHING) || defined(NMOFF_effectWaterUpdateMeshes)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/effectWaterUpdateMeshes.s")
#else
// C: imported/global_asm/effectWaterUpdateMeshes.c (tools/import_fn.py)
#endif


void mapScreenRectBuildFrustum(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5, f32 arg6, u8 arg7, f32 (*arg8)[4], s32 arg9, f32 *argA);

void effectNodeComputeBounds(GlobalASMStruct58 *arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4, f32 arg5[4][4], s32 arg6) {
    s32 i;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 spB4;
    s32 spB0;
    s32 spAC;
    s32 spA8;
    s32 var_s5;
    s16 idx;
    f32 sp70[3][4];
    GlobalASMStruct58_unk0 *temp;

    temp = arg0->unk0;
    var_s2 = 0;
    var_s3 = 0;
    var_s4 = 0;
    var_s5 = 0;
    for (i = 0; i < temp->unk67; i++) {
        idx = temp->unk50[i];
        if (chunk_array_pointer[idx].loaded == TRUE) {
            mapRectIntersect(var_s2, var_s3, var_s4, var_s5, chunk_array_pointer[idx].deload1, chunk_array_pointer[idx].deload2, chunk_array_pointer[idx].deload3, chunk_array_pointer[idx].deload4, &spB4, &spB0, &spAC, &spA8);
            var_s2 = spB4;
            var_s3 = spB0;
            var_s4 = spAC;
            var_s5 = spA8;
        }
    }
    mapScreenRectBuildFrustum(var_s2, var_s3, var_s4, var_s5, arg1, arg2, arg3, arg4, arg5, arg6, (f32 *)sp70);
    arg0->unk40 = var_s2;
    arg0->unk42 = var_s3;
    arg0->unk44 = var_s4;
    arg0->unk46 = var_s5;
}

typedef struct {
    s32 unk0[4];
    s32 unk10[4];
    s32 unk20[4];
    s32 unk30[4];
    s32 unk40[4];
    s16 unk50[8]; // Used, not sure if count is correct
    s32 unk60;
    s16 unk64;
    s8 unk66;
    u8 unk67; // Used
} GlobalASMStruct81;

s32 effectCheckTargetActive(GlobalASMStruct81 *arg0) {
    s32 i;

    for (i = 0; i < arg0->unk67; i++) {
        if (chunk_array_pointer[arg0->unk50[i]].loaded == 1) {
            return TRUE;
        }
    }
    return FALSE;
}

void lightApplyToVertices(s32 arg0, s32 arg1, s32 arg2, void *arg3, s32 arg26, s32 arg27);
extern f32 *D_global_asm_8076A0B4;
extern s32 D_global_asm_807F78C0;
extern f32 D_807F7EEC[];

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct8065FB64;

extern f32 *D_global_asm_8076A0B8;
extern f32 *D_global_asm_8076A0BC;
extern f32 D_global_asm_807F7EEC;
extern f32 D_global_asm_807F7EF0;
extern f32 D_global_asm_807F7EF4;

void effectWaterApplyLights(f32 arg0, f32 arg1, f32 arg2) {
    GlobalASMStruct58 *current;
    f32 temp_f0;
    u8 sp8F;
    f32 temp_f2;
    s16 temp_s1;
    Struct8065FB64 *temp_a0;
    s32 temp_v0_3;

    for (current = D_global_asm_807F93C0; current != NULL; current = current->next) {
        if ((current->unk4C & 1) && (!(current->unk4C & 2))) {
            temp_s1 = current->unk0->unk50[0];
            if (current->unk0->unk68 != 0) {
                temp_f0 = current->unk0->unk4E + current->unk4;
                temp_f2 = current->unk0->unk10 + current->unk0->unkC;
                temp_v0_3 = lightCollectVolumesInBounds(arg0, arg1, arg2, current->unk0->unk46, temp_f0 - temp_f2,
                                                     current->unk0->unk48, current->unk0->unk4A, temp_f0 + temp_f2,
                                                     current->unk0->unk4C, temp_s1, &sp8F);
                D_global_asm_807F7EEC = D_global_asm_8076A0B4[temp_s1];
                D_global_asm_807F7EF0 = D_global_asm_8076A0B8[temp_s1];
                D_global_asm_807F7EF4 = D_global_asm_8076A0BC[temp_s1];
                if (global_properties_bitfield & 0x10) {
                    temp_a0 = (Struct8065FB64 *)current->unk1C[D_global_asm_807444FC];
                    lightApplyToVertices((s32)temp_a0, (s32)&temp_a0[current->unk48], 1, &D_global_asm_807F78C0, temp_v0_3, chunk_array_pointer[temp_s1].unk3 == 1);
                }
                current->unk4C |= 2;
            }
        }
    }
}

Gfx *effectWaterSetScissor(Gfx *, GlobalASMStruct58*); /* extern */
void effectWaterBuildMeshGdl(Gfx *, s32, GlobalASMStruct58*); /* extern */

Gfx* effectWaterRenderSurfaces(Gfx* dl, u8 arg1, u8 arg2) {
    GlobalASMStruct58* var_s0;
    void* temp_v0;

    var_s0 = D_global_asm_807F93C0;
    while (var_s0) {
        if ((var_s0->unk4C & 1) && (arg2 == D_global_asm_80748A90[var_s0->unk0->unk66].unk14[2])) {
            dl = effectWaterSetScissor(dl, var_s0);
            gSPDisplayList(dl++, osVirtualToPhysical(var_s0->unk24[D_global_asm_807444FC]));
            if (!(var_s0->unk4C & 4)) {
                effectWaterBuildMeshGdl(var_s0->unk24[D_global_asm_807444FC], var_s0->unk1C[D_global_asm_807444FC], var_s0);
                var_s0->unk4C |= 4;
            }
        }
        var_s0 = var_s0->next;
    }
    return dl;
}

typedef struct {
    u8 unk0[0x50 - 0x0];
    s16 unk50; // Used
    s16 unk52;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    u8 unk64;
    u8 unk65;
    u8 unk66;
    u8 unk67; // Used
} Struct8065FEB8_arg1_unk0;

typedef struct {
    Struct8065FEB8_arg1_unk0 *unk0; // Used
    u8 unk4[0x40 - 0x4];
    s16 unk40; // Used
    s16 unk42; // Used
    s16 unk44; // Used
    s16 unk46; // Used
} Struct8065FEB8_arg1;

Gfx *effectWaterSetScissor(Gfx *dl, GlobalASMStruct58 *arg1) {
    s16 chunkIndex;
    Struct8065FEB8_arg1_unk0 *temp_v1;

    gDPPipeSync(dl++);
    temp_v1 = (Struct8065FEB8_arg1_unk0 *)arg1->unk0;
    if (temp_v1->unk67 == 1) {
        chunkIndex = temp_v1->unk50;
        gDPSetScissor(
            dl++,
            G_SC_NON_INTERLACE,
            chunk_array_pointer[chunkIndex].deload1,
            chunk_array_pointer[chunkIndex].deload2,
            chunk_array_pointer[chunkIndex].deload3,
            chunk_array_pointer[chunkIndex].deload4
        );
    } else {
        gDPSetScissor(
            dl++,
            G_SC_NON_INTERLACE,
            arg1->unk40,
            arg1->unk42,
            arg1->unk44,
            arg1->unk46
        );
    }
    return dl;
}

// Displaylist stuff
#if !defined(NONMATCHING) || defined(NMOFF_effectWaterBuildMeshGdl)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/effectWaterBuildMeshGdl.s")
#else
// C: imported/global_asm/effectWaterBuildMeshGdl.c (tools/import_fn.py)
#endif

#if !defined(NONMATCHING) || defined(NMOFF_effectWaterSetMeshHeightsAlpha)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/effectWaterSetMeshHeightsAlpha.s")
#else
// C: imported/global_asm/effectWaterSetMeshHeightsAlpha.c (tools/import_fn.py)
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s8 unkC;
    s8 unkD;
    s8 unkE;
    s8 unkF;
} Struct80660830_arg0;

void effectWaterSetMeshColors(Struct80660830_arg0 *arg0, GlobalASMStruct58 *arg1) {
    u32 count;
    u32 temp1;
    u32 temp2;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 step;
    s32 temp61;
    s32 temp62;
    s32 temp63;

    temp61 = arg1->unk0->unk61;
    temp62 = arg1->unk0->unk62;
    temp63 = arg1->unk0->unk63;
    x0 = arg1->unk0->unk46;
    y0 = arg1->unk0->unk48;
    x1 = arg1->unk0->unk4A;
    y1 = arg1->unk0->unk4C;
    step = arg1->unk2C;
    temp1 = ((x1 - x0) / step) + 2;
    temp2 = ((y1 - y0) / step) + 2;
    count = temp1 * temp2;
    while (count--) {
        arg0->unkC = temp61;
        arg0->unkD = temp62;
        arg0->unkE = temp63;
        arg0++;
    }
}

#if !defined(NONMATCHING) || defined(NMOFF_effectWaterGetHeightAt)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/effectWaterGetHeightAt.s")
#else
// C: imported/global_asm/effectWaterGetHeightAt.c (tools/import_fn.py)
#endif

#if !defined(NONMATCHING) || defined(NMOFF_effectWaterSetMeshPositionsUV)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/effectWaterSetMeshPositionsUV.s")
#else
// C: imported/global_asm/effectWaterSetMeshPositionsUV.c (tools/import_fn.py)
#endif

s32 mathBitwiseNot(s32 arg0) {
    return ~arg0;
}

#if !defined(NONMATCHING) || defined(NMOFF_effectUpdateAndDispatch)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/effectUpdateAndDispatch.s")
#else
// C: imported/global_asm/effectUpdateAndDispatch.c (tools/import_fn.py)
#endif

void effectNodeSetSubVal(s32 arg0, u8 arg1) {
    GlobalASMStruct58 *current;
    current = D_global_asm_807F93C0;
    while (current != NULL && arg0 != 0) {
        current = current->next;
        arg0 -= 1;
    }
    if (current != NULL) {
        current->unk0->unk64 = arg1;
    }
}

void effectNodeSetUnk4A(s32 arg0, u8 arg1) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        phi_v0->unk4A = arg1;
    }
}

u8 effectNodeGetUnk4B(s32 arg0) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        return phi_v0->unk4B;
    }
    return 0;
}

void effectNodeSetUnk4B(s32 arg0, u8 arg1) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        phi_v0->unk4B = arg1;
    }
}

void effectNodeSetTargetAndStep(s32 arg0, f32 arg1, f32 arg2) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        phi_v0->unk8 = arg1;
        phi_v0->unkC = arg2;
    }
}

void effectNodeAddTargetAndStep(s32 arg0, f32 arg1, f32 arg2) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        phi_v0->unk8 += arg1;
        phi_v0->unkC = arg2;
    }
}

void effectNodeCopyValues(f32 *arg0) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;
    s32 phi_a1 = 0;

    while (phi_v0 && phi_a1 < 32) {
        arg0[phi_a1++] = phi_v0->unk8;
        phi_v0 = phi_v0->next;
    }
}

void effectNodeSetValues(f32 *arg0) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;
    s32 phi_a1 = 0;

    while (phi_v0 && phi_a1 < 32) {
        phi_v0->unk8 = arg0[phi_a1++];
        phi_v0->unk4 = phi_v0->unk8;
        phi_v0 = phi_v0->next;
    }
}

f32 effectNodeGetValue(s32 arg0) {
    GlobalASMStruct58 *phi_v0 = D_global_asm_807F93C0;

    while (phi_v0 && arg0) {
        phi_v0 = phi_v0->next;
        arg0--;
    }
    if (phi_v0) {
        return phi_v0->unk4;
    }
    return 0.0f;
}

void waterRippleStart(f32 x, f32 y, f32 z, f32 arg3, f32 arg4, f32 arg5) {
    if (D_global_asm_807F93C4 == 0) {
        D_global_asm_807F93C8[0] = x;
        D_global_asm_807F93C8[1] = y;
        D_global_asm_807F93D4 = 0.0f;
        D_global_asm_807F93D0 = z;
        D_global_asm_807F93D8 = arg3;
        D_global_asm_807F93DC = 0.0f;
        D_global_asm_807F93E0 = arg4;
        D_global_asm_807F93E4 = arg5;
        D_global_asm_807F93E8 = (arg5 * 2) / 3.0f;
        D_global_asm_807F93C4 = 1;
    }
}

void waterRippleStep(void) {
    if (D_global_asm_807F93C4 != 0) {
        D_global_asm_807F93D4 += D_global_asm_807F93D8;
        if (D_global_asm_807F93D0 < D_global_asm_807F93D4) {
            D_global_asm_807F93D4 = D_global_asm_807F93D0;
        }
        D_global_asm_807F93DC += D_global_asm_807F93E0;
        if (D_global_asm_807F93E4 < D_global_asm_807F93DC) {
            D_global_asm_807F93C4 = 0;
        }
    }
}

void waterRippleStop(void) {
    D_global_asm_807F93C4 = 0;
}

void effectInitTextureTableRGBA32(u8 arg0) {
    // Texture (Uncompressed)
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3C5, 1, 0);
}

// Displaylist stuff, similar to below
#if !defined(NONMATCHING) || defined(NMOFF_effectBuildGdlTexture32x32RGBA)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_63EC0/effectBuildGdlTexture32x32RGBA.s")
#else
// C: imported/global_asm/effectBuildGdlTexture32x32RGBA.c (tools/import_fn.py)
#endif

// TODO: Could this just be an array of void*?
// The offsets overlap in weird ways

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    u8 unk44[0x64 - 0x44];
    u8 unk64;
} Struct80661AB4_2;

typedef struct {
    Struct80661AB4_2 *unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
} Struct80661AB4_1;


Gfx *effectBuildGdlTexture32x32RGBAWithPrim(Gfx *dl, Struct80661AB4_1 *arg1, u8 arg2) {
    gDPPipeSync(dl++);
    gDPLoadTextureBlock(dl++, D_global_asm_80748A90[arg2].unkC[0], G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 5, 5, 14, 14);
    gDPSetCombineLERP(dl++, TEXEL1, 0, TEXEL0, 0, 0, 0, 0, TEXEL0, COMBINED, 0, SHADE, 0, COMBINED, 0, PRIMITIVE, 0);
    gDPSetPrimColor(dl++, 0, 0, 0, 0, 0, arg1->unk0->unk64);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_FOG | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_TILE);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 1, 1, G_ON);
    gDPSetRenderMode(dl++, G_RM_FOG_SHADE_A, G_RM_ZB_XLU_SURF2);
    gDPSetTileSize(dl++, 1, 0, (s32)arg1->unk0->unk3C, 0x007C, 0x007C);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0x0000, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, 14, G_TX_NOMIRROR | G_TX_WRAP, 5, 14);
    gDPSetTileSize(dl++, 2, (s32)arg1->unk0->unk40, (s32)(*arg1).unk0->unk40, 0x007C, 0x007C);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0x0000, 2, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, 13, G_TX_NOMIRROR | G_TX_WRAP, 5, 13);
    return dl;
}

void effectNodeStepUVAndPos(Struct80661AB4_1 *arg0) {
    arg0->unk0->unk3C -= arg0->unk0->unk34;
    if (arg0->unk0->unk3C < 0.0) {
        arg0->unk0->unk3C = 255.0f;
    }
    arg0->unk0->unk40 -= arg0->unk0->unk38;
    if (arg0->unk0->unk40 < 0.0) {
        arg0->unk0->unk40 = 255.0f;
    }
    arg0->unk30 += arg0->unk0->unk14;
    arg0->unk34 += arg0->unk0->unk18;
    arg0->unk38 += arg0->unk0->unk2C;
    arg0->unk3C += arg0->unk0->unk30;
}

void effectInitTextureTableCI4(u8 arg0) {
    // Textures
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0x2EE, 1, 0);
    D_global_asm_80748A90[arg0].unkC[1] = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0x2EF, 1, 0);
}

Gfx *effectBuildGdlTexture64x64CI4(Gfx *dl, Struct80661AB4_1 *arg1, u8 arg2) {
    GlobalASMStruct18 *temp_v0 = &D_global_asm_80748A90[arg2];

    gDPPipeSync(dl++);
    gDPLoadTextureBlock_4b(dl++, temp_v0->unkC[0], G_IM_FMT_CI, 64, 64, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, (s32)arg1->unk0->unk3C, 0x00FC, 0x00FC);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 8, 0x0000, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, 14, G_TX_NOMIRROR | G_TX_WRAP, 5, 14);
    gDPLoadTLUT_pal16(dl++, 0, temp_v0->unkC[1]);
    gDPSetTextureLUT(dl++, G_TT_RGBA16);
    return dl;
}

void effectNodeUpdateAlphaOffset(Struct80661AB4_1 *arg0) {
    arg0->unk0->unk3C -= arg0->unk0->unk34;
    if (arg0->unk0->unk3C < 0.0) {
        arg0->unk0->unk3C = 255.0f;
    }
    arg0->unk30 += arg0->unk0->unk14;
    arg0->unk34 += arg0->unk0->unk18;
    arg0->unk38 += arg0->unk0->unk2C;
    arg0->unk3C += arg0->unk0->unk30;
}

void effectInitTextureTable0(u8 arg0) {
    // Texture
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0xF0, 1, 0);
}

Gfx *effectBuildMipmapGdl(Gfx *dl, s32 arg1, u8 arg2) {
    gDPPipeSync(dl++);
    gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_global_asm_80748A90[arg2].unkC[0]);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
    gDPLoadSync(dl++);
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1359, 0);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0x0002, 0x0002, 0x007E, 0x007E);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 0x0100, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 4, 1, G_TX_NOMIRROR | G_TX_WRAP, 4, 1);
    gDPSetTileSize(dl++, 1, 0x0002, 0x0002, 0x003E, 0x003E);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 2, 0x0140, 2, 0, G_TX_NOMIRROR | G_TX_WRAP, 3, 2, G_TX_NOMIRROR | G_TX_WRAP, 3, 2);
    gDPSetTileSize(dl++, 2, 0x0002, 0x0002, 0x001E, 0x001E);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, 0x0150, 3, 0, G_TX_NOMIRROR | G_TX_WRAP, 2, 3, G_TX_NOMIRROR | G_TX_WRAP, 2, 3);
    gDPSetTileSize(dl++, 3, 0x0002, 0x0002, 0x000E, 0x000E);
    gDPSetCombineMode(dl++, G_CC_TRILERP, G_CC_MODULATEIA2);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 3, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_PASS, G_RM_ZB_OPA_SURF2);
    return dl;
}

void effectNoopCallback1(s32 arg0) {

}

void effectInitTextureTable1(u8 arg0) {
    // Texture
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0xAF4, 1, 0);
}

void effectBuildMipmapGdlWrapper(Gfx *dl, s32 arg1, u8 arg2) {
    effectBuildMipmapGdl(dl, arg1, arg2);
}

void effectNoopCallback2(s32 arg0) {

}

void effectInitTextureTable2(u8 arg0) {
    // Texture
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0x75C, 1, 0);
}

Gfx *effectBuildMipmapGdlDup(Gfx *dl, s32 arg1, u8 arg2) {
    gDPPipeSync(dl++);
    gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_global_asm_80748A90[arg2].unkC[0]);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
    gDPLoadSync(dl++);
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1359, 0);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0x0002, 0x0002, 0x007E, 0x007E);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, 0x0100, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 4, 1, G_TX_NOMIRROR | G_TX_WRAP, 4, 1);
    gDPSetTileSize(dl++, 1, 0x0002, 0x0002, 0x003E, 0x003E);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 2, 0x0140, 2, 0, G_TX_NOMIRROR | G_TX_WRAP, 3, 2, G_TX_NOMIRROR | G_TX_WRAP, 3, 2);
    gDPSetTileSize(dl++, 2, 0x0002, 0x0002, 0x001E, 0x001E);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, 0x0150, 3, 0, G_TX_NOMIRROR | G_TX_WRAP, 2, 3, G_TX_NOMIRROR | G_TX_WRAP, 2, 3);
    gDPSetTileSize(dl++, 3, 0x0002, 0x0002, 0x000E, 0x000E);
    gDPSetCombineMode(dl++, G_CC_TRILERP, G_CC_MODULATEIA2);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 3, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_PASS, G_RM_ZB_OPA_SURF2);
    return dl;
}

void effectNoopCallback3(s32 arg0) {

}

void effectInitTextureTable3(u8 arg0) {
    // Texture (Uncompressed)
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3B9, 1, 0);
}

typedef struct {
    u8 unk0[0x3C - 0];
    f32 unk3C;
} Struct8066241C_arg1_unk0;

typedef struct {
    Struct8066241C_arg1_unk0 *unk0;
} Struct8066241C_arg1;

Gfx *effectBuildSingleTextureGdl(Gfx *dl, Struct8066241C_arg1 *arg1, u8 arg2) {
    gDPPipeSync(dl++);
    gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_global_asm_80748A90[arg2].unkC[0]);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
    gDPLoadSync(dl++);\
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1023, 256);\
    gDPPipeSync(dl++);\
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);\
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x007C, 0x007C);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, (s32)(arg1->unk0->unk3C), 0x007C, 0x007C);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, 14, G_TX_NOMIRROR | G_TX_WRAP, 5, 14);
    return dl;
}

void effectInitTextureTable4(u8 arg0) {
    // Texture (Uncompressed)
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3D2, 1, 0);
}

Gfx *effectBuildSingleTextureGdlDup(Gfx *dl, Struct80661AB4_1 *arg1, u8 arg2) {
    gDPPipeSync(dl++);
    gDPLoadTextureBlock(dl++, D_global_asm_80748A90[arg2].unkC[0], G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, (s32)arg1->unk0->unk3C, 0x007C, 0x007C);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, 14, G_TX_NOMIRROR | G_TX_WRAP, 5, 14);
    return dl;
}

void effectInitTextureTableDual(u8 arg0) {
    // Texture (Uncompressed)
    D_global_asm_80748A90[arg0].unkC[0] = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3BA, 1, 0);
    D_global_asm_80748A90[arg0].unkC[1] = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3DB, 1, 0);
}

typedef struct Struct80662838 {
    u8 pad0[0x4B];
    u8 unk4B;
} Struct80662838;
extern s32 D_global_asm_80748B68;

Gfx* effectBuildMultiBlockTextureGdl(Gfx* dl, Struct80662838* arg1, u8 arg2) {
    gDPPipeSync(dl++);
    gDPLoadTextureBlock(dl++,
        D_global_asm_80748A90[arg2].unkC[0],
        G_IM_FMT_RGBA, G_IM_SIZ_16b,
        32, 32, 0,
        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP,
        5, 5, 14, 14);
    gDPLoadMultiBlock(dl++,
        D_global_asm_80748A90[arg2].unkC[1],
        0x0100,
        1,
        G_IM_FMT_RGBA, G_IM_SIZ_16b,
        32, 32, 0,
        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP,
        5, 5, D_global_asm_80748B68, D_global_asm_80748B68);
    gDPSetPrimColor(dl++, 0, arg1->unk4B, 0xFF, 0xFF, 0xFF, 0x64);
    gDPSetCombineLERP(dl++, TEXEL1, TEXEL0, PRIM_LOD_FRAC, TEXEL0, TEXEL1, TEXEL0, PRIM_LOD_FRAC, TEXEL0, COMBINED, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);
    gSPLoadGeometryMode(dl++, 0);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_TILE);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 1, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_PASS, G_RM_ZB_XLU_SURF2);

    return dl;
}

void effectNodeUpdateDualAlphaOffset(Struct80661AB4_1 *arg0) {
    arg0->unk0->unk3C -= arg0->unk0->unk34;
    if (arg0->unk0->unk3C < 0.0) {
        arg0->unk0->unk3C = 255.0f;
    }
    arg0->unk0->unk40 -= arg0->unk0->unk38;
    if (arg0->unk0->unk40 < 0.0) {
        arg0->unk0->unk40 = 255.0f;
    }
    arg0->unk30 += arg0->unk0->unk14;
    arg0->unk34 += arg0->unk0->unk18;
    arg0->unk38 += arg0->unk0->unk2C;
    arg0->unk3C += arg0->unk0->unk30;
}
