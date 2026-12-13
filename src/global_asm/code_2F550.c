#include "common.h"
void actorTargetTableLoad(void *header);
void collisionInitStaticCache(void *header);
void effectWaterInitNodes(MapGeometryHeader *arg0);
void lightApplyToActors(void);
void mapChunkUpdateAssetStreaming(void);
void mapChunksInitFromMapData(void *data);
void mapOffsetSlotsUpdate(void);
void modelPendingEntriesProcess(void);
void modelSlotsStepSegmentCommands(void);

extern u8 D_global_asm_807444F0;
extern f32 D_global_asm_80747CD0;

extern void *D_global_asm_807F5DE4; // TODO: Actually a pointer to a struct (map model?)
extern void *D_global_asm_807F5E60;
extern u8 D_global_asm_807F5FEC;
extern s32 D_global_asm_807F6C28;

// getFieldOfView()
f32 cameraStepAspectScale(void) {
    Maps *new_var3;
    s32 phi_v1;
    f32 phi_f0;
    f32 new_var;
    f32 new_var4;
    f32 phi_f2;
    f32 new_var2;
    f32 phi_f12;

    phi_f0 = 1.0f;
    if (D_global_asm_807444F0 != 1 && is_cutscene_active == 1) {
        phi_f2 = 999.0f;
    } else {
        phi_f2 = 0.02f;
    }

    new_var3 = &current_map;
    phi_v1 = is_cutscene_active == 1 && *new_var3 != MAP_MAIN_MENU;
    if (widescreen_enabled && (!phi_v1)) {
        phi_f0 *= 1.2;
    }

    phi_f12 = D_global_asm_80747CD0;
    if (phi_f12 < phi_f0) {
        phi_f12 += phi_f2;
        if (phi_f0 < phi_f12) {
            phi_f12 = phi_f0;
        }
    } else {
        phi_f12 -= phi_f2;
        if (phi_f12 < phi_f0) {
            phi_f12 = phi_f0;
        }
    }

    new_var = phi_f12;

    if (!phi_f2) {
    }

    new_var4 = phi_f12;
    phi_f12 = *new_var3;
    new_var2 = (new_var = new_var);

    if (!new_var4) {
    }

    D_global_asm_80747CD0 = new_var2;
    return new_var2;
}

// Close
#if !defined(NONMATCHING) || defined(NMOFF_frustumCalculateCornerRays)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/frustumCalculateCornerRays.s")
#else
// C: imported/global_asm/frustumCalculateCornerRays.c (tools/import_fn.py)
#endif

extern f32 D_global_asm_807F5DF0[][3];

/*
void frustumCalculateCornerRays(f32 arg0, f32 arg1, f32 arg2) {
    s32 i;
    Mtx spB0;
    Mtx sp70;
    f32 z, y, x;
    // 60
    // 5c
    f32 temp_f0; // 58
    f32 *temp0;

    temp_f0 = arg0 * 0.5;
    guRotateF(&spB0, temp_f0, 1.0f, 0.0f, 0.0f);
    guMtxXFMF(&spB0, 0.0f, 0.0f, -arg2, &x, &y, &z);
    guRotateF(&sp70, temp_f0 * arg1, 0.0f, 1.0f, 0.0f);
    guMtxXFMF(&sp70, x, y, z, &D_global_asm_807F5DF0[0][0], &D_global_asm_807F5DF0[0][1], &D_global_asm_807F5DF0[0][2]);
    guRotateF(&sp70, -(temp_f0 * arg1), 0.0f, 1.0f, 0.0f);
    guMtxXFMF(&sp70, x, y, z, &D_global_asm_807F5DF0[1][0], &D_global_asm_807F5DF0[1][1], &D_global_asm_807F5DF0[1][2]);
    guRotateF(&spB0, -temp_f0, 1.0f, 0.0f, 0.0f);
    guMtxXFMF(&spB0, 0.0f, 0.0f, -arg2, &x, &y, &z);
    guRotateF(&sp70, temp_f0 * arg1, 0.0f, 1.0f, 0.0f);
    guMtxXFMF(&sp70, x, y, z, &D_global_asm_807F5DF0[2][0], &D_global_asm_807F5DF0[2][1], &D_global_asm_807F5DF0[2][2]);
    guRotateF(&sp70, -(temp_f0 * arg1), 0.0f, 1.0f, 0.0f);
    guMtxXFMF(&sp70, x, y, z, &D_global_asm_807F5DF0[3][0], &D_global_asm_807F5DF0[3][1], &D_global_asm_807F5DF0[3][2]);
    for (i = 0; i < 4; i++) {
        temp_f0 = -arg2 / D_global_asm_807F5DF0[i][2];
        D_global_asm_807F5DF0[i][0] *= temp_f0;
        D_global_asm_807F5DF0[i][1] *= temp_f0;
        D_global_asm_807F5DF0[i][2] = -arg2;
    }
}
*/

void matrix4Invert(f32 (*)[4], f32 (*)[4]);
extern f32 D_global_asm_807F5E20[][3];

void frustumCornersTransformByInverse(void *arg0) {
    f32 sp98[4][4];
    f32 sp58[4][4];
    s32 i;

    guMtxL2F(sp98, arg0);
    matrix4Invert(sp58, sp98);
    for (i = 0; i < 4; i++) {
        guMtxXFMF(sp58, D_global_asm_807F5DF0[i][0], D_global_asm_807F5DF0[i][1], D_global_asm_807F5DF0[i][2], &D_global_asm_807F5E20[i][0], &D_global_asm_807F5E20[i][1], &D_global_asm_807F5E20[i][2]);
    }
}

void planePolyCalcEquation(GlobalASMStruct64 *);

void frustumOrientPolyNormals(f32 arg0, f32 arg1, f32 arg2, GlobalASMStruct64 *arg3, f32 *arg4) {
    s32 i;
    f32 sp78[5];
    f32 sp64[5];
    f32 sp50[5];
    f64 temp_fv0;
    GlobalASMStruct64 *var_s0;

    for (i = 0, var_s0 = arg3; i < 4; var_s0++, i++) {
        var_s0->unk0 = arg0;
        var_s0->unk2 = arg1;
        var_s0->unk4 = arg2;
        var_s0->unk18 = 3;
    }

    arg3[0].unk6 = arg4[0];
    arg3[0].unk8 = arg4[1];
    arg3[0].unkA = arg4[2];
    arg3[0].unkC = arg4[3];
    arg3[0].unkE = arg4[4];
    arg3[0].unk10 = arg4[5];
    sp78[0] = arg4[6];
    sp64[0] = arg4[7];
    sp50[0] = arg4[8];

    arg3[1].unk6 = arg4[6];
    arg3[1].unk8 = arg4[7];
    arg3[1].unkA = arg4[8];
    arg3[1].unkC = arg4[0];
    arg3[1].unkE = arg4[1];
    arg3[1].unk10 = arg4[2];
    sp78[1] = arg4[9];
    sp64[1] = arg4[10];
    sp50[1] = arg4[11];

    arg3[2].unk6 = arg4[9];
    arg3[2].unk8 = arg4[10];
    arg3[2].unkA = arg4[11];
    arg3[2].unkC = arg4[6];
    arg3[2].unkE = arg4[7];
    arg3[2].unk10 = arg4[8];
    sp78[2] = arg4[0];
    sp64[2] = arg4[1];
    sp50[2] = arg4[2];

    arg3[3].unk6 = arg4[3];
    arg3[3].unk8 = arg4[4];
    arg3[3].unkA = arg4[5];
    arg3[3].unkC = arg4[9];
    arg3[3].unkE = arg4[10];
    arg3[3].unk10 = arg4[11];
    sp78[3] = arg4[0];
    sp64[3] = arg4[1];
    sp50[3] = arg4[2];

    arg3[4].unk18 = 4;
    arg3[4].unk0 = arg4[6];
    arg3[4].unk2 = arg4[7];
    arg3[4].unk4 = arg4[8];
    arg3[4].unk6 = arg4[9];
    arg3[4].unk8 = arg4[10];
    arg3[4].unkA = arg4[11];
    arg3[4].unkC = arg4[0];
    arg3[4].unkE = arg4[1];

    arg3[4].unk10 = arg4[2];
    arg3[4].unk12 = arg4[3];
    arg3[4].unk14 = arg4[4];
    arg3[4].unk16 = arg4[5];
    sp50[4] = arg2;
    sp64[4] = arg1;
    sp78[4] = arg0;

    for (i = 0, var_s0 = arg3; i < 5; var_s0++, i++) {
        planePolyCalcEquation(var_s0);
        temp_fv0 = (((var_s0->unk20 * sp78[i]) + (var_s0->unk28 * sp64[i])) + (var_s0->unk30 * sp50[i])) + (0,var_s0)->unk38;
        if (temp_fv0 < 0.0) {
            polyFlipWinding(var_s0);
            planePolyCalcEquation(var_s0);
        }
    }
}

void polyFlipWinding(GlobalASMStruct64 *arg0) {
    s16 temp1;
    s16 temp2;
    s16 temp3;

    switch ((u8)arg0->unk18) {
        case 3:
            temp1 = arg0->unk0;
            temp2 = arg0->unk2;
            temp3 = arg0->unk4;
            arg0->unk0 = arg0->unk6;
            arg0->unk2 = arg0->unk8;
            arg0->unk4 = arg0->unkA;
            arg0->unk6 = temp1;
            arg0->unk8 = temp2;
            arg0->unkA = temp3;
            return;
        case 4:
            temp1 = arg0->unk0;
            temp2 = arg0->unk2;
            temp3 = arg0->unk4;
            arg0->unk0 = arg0->unkC;
            arg0->unk2 = arg0->unkE;
            arg0->unk4 = arg0->unk10;
            arg0->unkC = temp1;
            arg0->unkE = temp2;
            arg0->unk10 = temp3;
            return;
    }
}

#if !defined(NONMATCHING) || defined(NMOFF_planePolyCalcEquation)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/planePolyCalcEquation.s")
#else
// C: imported/global_asm/planePolyCalcEquation.c (tools/import_fn.py)
#endif

/*
// D'oh, temp variables I guess?
void planePolyCalcEquation(GlobalASMStruct64 *arg0) {
    arg0->unk20 = ((arg0->unk4 - arg0->unkA) * arg0->unkE) + ((arg0->unk2 * (arg0->unkA - arg0->unk10)) + (arg0->unk8 * (arg0->unk10 - arg0->unk4)));
    arg0->unk28 = ((arg0->unk0 - arg0->unk6) * arg0->unk10) + ((arg0->unk4 * (arg0->unk6 - arg0->unkC)) + (arg0->unkA * (arg0->unkC - arg0->unk0)));
    arg0->unk30 = ((arg0->unk2 - arg0->unk8) * arg0->unkC) + ((arg0->unk0 * (arg0->unk8 - arg0->unkE)) + (arg0->unk6 * (arg0->unkE - arg0->unk2)));
    arg0->unk38 = -((((arg0->unk2 * arg0->unkA) - (arg0->unk4 * arg0->unk8)) * arg0->unkC) + ((arg0->unk0 * ((arg0->unk8 * arg0->unk10) - (arg0->unkE * arg0->unkA))) + (arg0->unk6 * ((arg0->unkE * arg0->unk4) - (arg0->unk2 * arg0->unk10)))));
}
*/

typedef struct Struct8062F420 Struct8062F420;

struct Struct8062F420 {
    s32 unk0;
    Struct8062F420 *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C[1]; // TODO: How many?
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s16 unk70[1]; // TODO: How many?
    s16 unk72;
    s32 unk74;
    s32 unk78;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
    s32 unk88;
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    s32 unkA0;
    s32 unkA4;
    s32 unkA8;
    u8 unkAC[4]; // TODO: How many?
    s32 unkB0;
    s32 unkB4;
    u8 unkB8;
    u8 unkB9;
    u8 unkBA;
    u8 unkBB;
    s32 unkBC;
    s32 unkC0;
    u8 unkC4;
    u8 unkC5;
};

void mapNodeTreeInitSurfaceEffects(Struct8062F420 *arg0, s32 *arg1) {
    s32 i;
    do {
        if (!arg0) {
            break;
        }
        for (i = 0; i < arg0->unkC5; i++) {
            mapSurfaceEffectInit(arg0->unk70[i]);
            if (*arg1 < arg0->unkAC[i] + 1) {
                *arg1 = arg0->unkAC[i] + 1;
            }
        }
        mapNodeTreeInitSurfaceEffects((Struct8062F420 *)arg0->unk0, arg1);
        arg0 = arg0->unk4;
    } while (TRUE);
}

typedef struct {
    Mtx unk0[2];
    f32 unk80; // Used
    f32 unk84; // Used
    f32 unk88; // Used
    u8 unk8C; // Used
    s8 unk8D;
    s16 unk8E;
} GlobalASMStruct73;

extern GlobalASMStruct73 *D_global_asm_807F5FB8;
extern s32 D_global_asm_807F5FBC;
extern s8 D_global_asm_807F5FC0;

void mapOffsetSlotsInit(s32 arg0) {
    s32 i;

    if (arg0 == 0) {
        D_global_asm_807F5FB8 = NULL;
        D_global_asm_807F5FBC = 0;
        return;
    }
    D_global_asm_807F5FB8 = malloc(arg0 * sizeof(GlobalASMStruct73));
    D_global_asm_807F5FBC = arg0;
    for (i = 0; i < arg0; i++) {
        D_global_asm_807F5FB8[i].unk80 = 0.0f;
        D_global_asm_807F5FB8[i].unk84 = 0.0f;
        D_global_asm_807F5FB8[i].unk88 = 0.0f;
        D_global_asm_807F5FB8[i].unk8C = 1;
    }
    D_global_asm_807F5FC0 = 0;
}

void mapOffsetSlotSetEnabled(s16 arg0, u8 arg1) {
    D_global_asm_807F5FB8[arg0].unk8C = arg1;
}

// Matrix stuff
#if !defined(NONMATCHING) || defined(NMOFF_mapOffsetSlotsUpdate)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/mapOffsetSlotsUpdate.s")
#else
// C: imported/global_asm/mapOffsetSlotsUpdate.c (tools/import_fn.py)
#endif

f32 mapOffsetSlotGetValue(s8 arg0) {
    return D_global_asm_807F5FB8[arg0].unk80;
}

void mapOffsetSlotSetTarget(s32 arg0, f32 arg1, f32 arg2) {
    D_global_asm_807F5FB8[arg0].unk84 = arg1;
    D_global_asm_807F5FB8[arg0].unk88 = arg2;
}

void mapOffsetSlotAddTarget(s32 arg0, f32 arg1, f32 arg2) {
    D_global_asm_807F5FB8[arg0].unk84 += arg1;
    D_global_asm_807F5FB8[arg0].unk88 = arg2;
}

void mapOffsetSlotsGetTargets(f32 *arg0) {
    s32 temp_t0;
    s32 i;

    temp_t0 = D_global_asm_807F5FBC;
    for (i = 0; i < temp_t0; i++) {
        arg0[i] = D_global_asm_807F5FB8[i].unk84;
    }
}

void mapOffsetSlotsSetValues(f32 *arg0) {
    s32 i;

    for (i = 0; i < D_global_asm_807F5FBC; i++) {
        D_global_asm_807F5FB8[i].unk84 = arg0[i];
        D_global_asm_807F5FB8[i].unk80 = arg0[i];
    }
}

typedef struct {
    void* unk0;
    void* unk4;
} Struct8062BA74_1;

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct8062BA74_2;

void *mapTreeCloneShape(Struct8062BA74_1 *arg0) {
    Struct8062BA74_2 *temp_v0;

    if (arg0 == NULL) {
        return NULL;
    }
    temp_v0 = malloc(sizeof(Struct8062BA74_2));
    temp_v0->unk4 = 0;
    temp_v0->unk8 = 0;
    temp_v0->unk1 = 3;
    temp_v0->unkC = (s32)(mapTreeCloneShape(arg0->unk0));
    temp_v0->unk10 = (s32)(mapTreeCloneShape(arg0->unk4));
    return temp_v0;
}

typedef struct Struct8062BB2C_arg0 Struct8062BB2C_arg0;

struct Struct8062BB2C_arg0 {
    Struct8062BB2C_arg0 *unk0;
    Struct8062BB2C_arg0* unk4;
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
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
    s32 unk88;
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    s32 unkA0;
    s32 unkA4;
    s32 unkA8;
    s32 unkAC;
    s32 unkB0;
    s32 unkB4;
    u8 unkB8;
    u8 unkB9;
    u8 unkBA;
    u8 unkBB;
    s32 unkBC;
};

typedef struct Struct8062BB2C_arg1 Struct8062BB2C_arg1;

typedef struct Struct8062BB2C_arg1_unk4 Struct8062BB2C_arg1_unk4;

struct Struct8062BB2C_arg1_unk4 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    Struct8062BB2C_arg1_unk4 *unk14;
};

struct Struct8062BB2C_arg1 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    Struct8062BB2C_arg1_unk4 *unk4;
    s32 unk8;
    Struct8062BB2C_arg1 *unkC;
    Struct8062BB2C_arg1 *unk10;
};

void mapTreeUpdateModelNodes(Struct8062BB2C_arg0 *arg0, Struct8062BB2C_arg1 *arg1, u8 arg2);

void mapUpdateModelNodes(void) {
    modelPendingCountsReset();
    mapTreeUpdateModelNodes(D_global_asm_807F5DE4, D_global_asm_807F5E60, 1);
    modelPendingEntriesProcess();
    csFreeTrackedModels();
}

void modelPendingQueueInsert(Chunk14*, u8);

void mapTreeUpdateModelNodes(Struct8062BB2C_arg0 *arg0, Struct8062BB2C_arg1 *arg1, u8 arg2) {
    Struct8062BB2C_arg1_unk4 *next;
    Struct8062BB2C_arg1_unk4 *current;

    if (arg0 != NULL) {
        switch (arg1->unk1) {
            case 3:
                // fake match
                mapTreeUpdateModelNodes(arg0->unk0, arg1->unkC, arg2 * 0);
                mapTreeUpdateModelNodes(arg0->unk4, arg1->unk10, 0);
                break;
            default:
                switch (arg0->unkB8) {
                    case 2:
                        mapChunkUpdateModelNodes();
                        break;
                    case 1:
                        current = arg1->unk4;
                        while (current != NULL) {
                            next = current->unk14;
                            modelPendingQueueInsert((Chunk14 *)current, arg2);
                            current = next;
                        }
                        break;
                    case 0:
                        switch (arg1->unk1) {
                            case 1:
                            case 2:
                                if (arg1->unk0 != 0) {
                                    mapTreeUpdateModelNodes(arg0->unk4, arg1->unk10, arg2);
                                    mapTreeUpdateModelNodes(arg0->unk0, arg1->unkC, 0);
                                } else {
                                    mapTreeUpdateModelNodes(arg0->unk0, arg1->unkC, arg2);
                                    mapTreeUpdateModelNodes(arg0->unk4, arg1->unk10, 0);
                                }
                                break;
                            case 0:
                                if (arg1->unk0 != 0) {
                                    mapTreeUpdateModelNodes(arg0->unk0, arg1->unkC, arg2);
                                    mapTreeUpdateModelNodes(arg0->unk4, arg1->unk10, arg2);
                                } else {
                                    mapTreeUpdateModelNodes(arg0->unk4, arg1->unk10, arg2);
                                    mapTreeUpdateModelNodes(arg0->unk0, arg1->unkC, arg2);
                                }
                                break;
                        }
                        break;
                }
                break;
        }
    }
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s16 unk1C;
    s16 unk1E;
    s32 unk20;
    u8 unk24;
} Struct8062BDB0_arg2_unk4;

typedef struct {
    s32 unk0;
    Struct8062BDB0_arg2_unk4 *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct8062BDB0_arg2;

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
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
    s32 unk88;
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    s32 unkA0;
    s32 unkA4;
    s32 unkA8;
    s32 unkAC;
    s32 unkB0;
    s32 unkB4;
    u8 unkB8;
} Struct8062BDB0_arg1;

u8 mapTreeTestModelFloor(s32 arg0, Struct8062BDB0_arg1 *arg1, Struct8062BDB0_arg2 *arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);

extern void *D_global_asm_807F5DE4;

typedef struct Struct807F5FF4 Struct807F5FF4;

struct Struct807F5FF4 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    Struct807F5FF4 *unk14;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s32 unk20;
    u8 unk24;
};

extern Struct807F5FF4 *D_global_asm_807F5FF4;

u8 mapTestModelFloor(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    u8 var_s1;
    Struct807F5FF4 *var_s0;

    var_s1 = mapTreeTestModelFloor(arg0, D_global_asm_807F5DE4, D_global_asm_807F5E60, arg1, arg2, arg3, arg4);
    var_s0 = D_global_asm_807F5FF4;
    while (var_s0 != NULL) {
        if (var_s0->unk24 == 1) {
            var_s1 |= collisionTestDynamicActorFloor((void *)arg0, var_s0->unk1E, arg1, arg2, arg3, (f32 *)arg4);
        }
        var_s0 = var_s0->unk14;
    }
    return var_s1;
}

u8 mapTreeTestModelFloor(s32 arg0, Struct8062BDB0_arg1 *arg1, Struct8062BDB0_arg2 *arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6) {
    u8 var_s1;
    u8 new_var;
    Struct8062BDB0_arg2_unk4 *var_s0;

    var_s1 = 0;
    switch (arg1->unkB8) {
        case 2:
            return mapChunkCheckActorCollision(arg0, arg3, arg4, arg5, arg6);
        case 1:
            var_s0 = arg2->unk4;
            if (var_s0 != NULL) {
                do {
                    if (var_s0->unk24 == 1) {
                        var_s1 |= collisionTestDynamicActorFloor((void *)arg0, var_s0->unk1E, arg3, arg4, arg5, (f32 *)arg6);
                    }
                    var_s0 = (Struct8062BDB0_arg2_unk4 *)var_s0->unk14;
                } while (var_s0 != NULL);
            }
            return var_s1;
        case 0:
            var_s1 |= mapTreeTestModelFloor(arg0, (Struct8062BDB0_arg1 *)arg1->unk0, (Struct8062BDB0_arg2 *)arg2->unkC, arg3, arg4, arg5, arg6);
            new_var = mapTreeTestModelFloor(arg0, (Struct8062BDB0_arg1 *)arg1->unk4, (Struct8062BDB0_arg2 *)arg2->unk10, arg3, arg4, arg5, arg6);
            return var_s1 | new_var;
    }
    return 0;
}

Gfx *mapRenderPlayerView(Gfx *dl, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9);
extern u8 D_global_asm_80750AB4;
extern u8 D_global_asm_807F5FED;

Gfx *playerViewsRender(Gfx *dl, s32 arg1) {
    Struct80750948* temp_v0_2;
    u8 temp_s4;
    s32 i;

    mapFrameBegin(arg1);
    gDPPipeSync(dl++);
    if (D_global_asm_807F5FED != 0) {
        gDPPipelineMode(dl++, G_PM_1PRIMITIVE);
    } else {
        gDPPipelineMode(dl++, G_PM_NPRIMITIVE);
    }
    for (i = 0; i < D_global_asm_80750AB4; i++) {
        if (character_change_array[i].does_player_exist) {
            cc_player_index = i;
            dl = mapRenderPlayerView(dl,
                character_change_array[i].unk21C,
                character_change_array[i].unk220,
                character_change_array[i].unk224,
                character_change_array[i].unk234,
                character_change_array[i].unk238,
                character_change_array[i].unk23C,
                character_change_array[i].unk28C,
                character_change_array[i].unk280 * cameraStepAspectScale(),
                character_change_array[i].far
            );
            D_global_asm_807F5FEC = 0;
        }
        if ((character_change_array[i].does_player_exist == 0) || (character_change_array[i].unk2EA != 0)) {
            temp_s4 = character_change_array[i].playerPointer->shadow_opacity;
            temp_v0_2 = cameraFindViewportEntry(i);
            gSPDisplayList(dl++, &D_1000118);
            gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_OFF);
            gDPPipeSync(dl++);
            gDPSetPrimColor(dl++, 0, 0, 0x00, 0x00, 0x00, 0xFF - temp_s4);
            gDPSetCombineMode(dl++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
            gDPFillRectangle(dl++,
                temp_v0_2->unk4,
                temp_v0_2->unk6,
                temp_v0_2->unk8,
                temp_v0_2->unkA
            );
            gDPPipeSync(dl++);
        }
    }
    mapFrameEnd();
    gDPPipeSync(dl++);
    return dl;
}

void mapFrameBegin(s32 arg0) {
    lightFlushQueued();
    mapDistributeEntries(D_global_asm_807F5FF4);
    renderEntryListFreeTranslucent();
    if (D_global_asm_807F6C28 == 0) {
        mapChunkAnimateTextures(0xFF);
    }
    mapChunkResetFlags();
    lightApplyToActors();
    effectUpdateNodes();
    D_global_asm_807F5FEC = 1;
}

void mapFrameEnd(void) {
    if (D_global_asm_807F6C28 != 0) {
        mapChunkReleaseAndAdvance();
        mapChunkFreeHiddenBuffers();
        mapChunkFreeIdleBuffers();
        mapChunkUpdateAssetStreaming();
        mapChunkSetIndexOverride(0);
    }
    mapSurfaceEffectsUpdate();
    mapOffsetSlotsUpdate();
    modelSlotsStepSegmentCommands();
    displayListFreeQueueProcess();
}

typedef struct Struct8062CA70_arg1 Struct8062CA70_arg1;

struct Struct8062CA70_arg1 {
    Struct8062CA70_arg1 *unk0;
    Struct8062CA70_arg1 *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C[1]; // Unknown count, same as unk70
    u8 pad20[0x6E - 0x20];
    s16 unk6E;
    s16 unk70[1]; // Unknown count
    u8 pad72[0x88 - 0x72];
    s16 unk88[1]; // Unknown count, same as unk70
    u8 pad8A[0xAC - 0x8A];
    u8 unkAC[1]; // Unknown count, same as unk70
    u8 padAD[0xB8 - 0xAD];
    u8 unkB8;
    u8 unkB9[1]; // Unknown count, same as unk70
    u8 padBA[0xC5 - 0xBA];
    u8 unkC5;
};

typedef struct Struct8062CA70_arg2 Struct8062CA70_arg2;

struct Struct8062CA70_arg2 {
    u8 unk0;
    u8 unk1;
    u8 pad2[2];
    s32 unk4;
    s32 unk8;
    Struct8062CA70_arg2 *unkC;
    Struct8062CA70_arg2 *unk10;
};

void viewportSetFromRect(CharacterChange250 *, s32, s32, s32, s32);
Gfx *mapTreeRender(Gfx *, Struct8062CA70_arg1 *, Struct8062CA70_arg2 *, f32, f32, f32, s32);
void mapTreeFrameUpdate(s32, s32, s32, f32, f32, f32, s32, s32, s32);
s32 *gfxDrawPlayerViewBackground(Gfx *, u8);
s32 *actorBuildLightDisplayList(void *, Actor *, s16);
extern void *D_global_asm_807F5DE8;
extern void *D_global_asm_807F5DEC;
extern s32 D_807F5E64;
extern u8 D_global_asm_80750AB4;
extern f32 D_global_asm_807F5E68;
extern f32 D_global_asm_807F5FA8;
extern f32 D_global_asm_807F5FAC;
extern f32 D_global_asm_807F5FB0;
extern f32 D_global_asm_807F5FB4;
extern f32 D_global_asm_807F5FDC;
extern f32 D_global_asm_807F5FE0;
extern s32 D_global_asm_807F5FF0;

extern s32 D_global_asm_807F5E64;

void mapTreeRelocate(Struct8062F420 *arg0, s32 arg1, s32 arg2);

Gfx *mapRenderPlayerView(Gfx *dl, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    s32 pad[25];
    Gfx *temp_s3;

    temp_s3 = (Gfx *)&character_change_array[cc_player_index].unk1F0[D_global_asm_807444FC];
    D_global_asm_807F5E64 = 0;
    D_global_asm_807F5FB4 = arg7;
    D_global_asm_807F5FB0 = arg8;
    D_global_asm_807F5FAC = arg9;
    D_global_asm_807F5FA8 = D_global_asm_807F5FAC;
    D_global_asm_807F5FE0 = cosApprox(arg7 * 0.017453292f);
    D_global_asm_807F5FE0 = (((D_global_asm_807F5FE0 - D_global_asm_807F5FDC) * 3.0) + D_global_asm_807F5FDC);
    planeFromTwoPoints(arg1, arg2, arg3, arg4, arg5, arg6);
    frustumCalculateCornerRays(D_global_asm_807F5FB4, D_global_asm_807F5FB0, D_global_asm_807F5FA8);
    frustumCornersTransformByInverse(&character_change_array[cc_player_index].unk8[D_global_asm_807444FC]);
    frustumOrientPolyNormals(arg1, arg2, arg3, (GlobalASMStruct64 *)&D_global_asm_807F5E68, (f32 *)&D_global_asm_807F5E20);
    mapTreeFrameUpdate((s32)D_global_asm_807F5DE4, (s32)D_global_asm_807F5E60, D_global_asm_807F5FF0, arg1, arg2, arg3, 0, !D_global_asm_807F5FEC, (D_global_asm_80750AB4 >= 2));
    gSPSegment(dl++, 0x06, osVirtualToPhysical(D_global_asm_807F5DE8));
    gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
    dl = (Gfx *)(actorBuildLightDisplayList(dl, character_change_array[cc_player_index].playerPointer, cc_player_index));
    gSPSegment(dl++, 0x05, osVirtualToPhysical(temp_s3));
    gDPSetHilite1Tile(temp_s3++, G_TX_RENDERTILE, &character_change_array[cc_player_index].unk1D0[D_global_asm_807444FC], 32, 32);
    gSPEndDisplayList(temp_s3++);
    viewportSetFromRect(&character_change_array[cc_player_index].unk250[D_global_asm_807444FC], character_change_array[cc_player_index].unk270[0], character_change_array[cc_player_index].unk270[1], character_change_array[cc_player_index].unk270[2], character_change_array[cc_player_index].unk270[3]);
    gSPPerspNormalize(dl++, character_change_array[cc_player_index].unk188);
    gSPViewport(dl++, osVirtualToPhysical(&character_change_array[cc_player_index].unk250[D_global_asm_807444FC]));
    gDPSetScissorFrac(dl++, G_SC_NON_INTERLACE, character_change_array[cc_player_index].unk270[0] * 4.0f, character_change_array[cc_player_index].unk270[1] * 4.0f, character_change_array[cc_player_index].unk270[2] * 4.0f, character_change_array[cc_player_index].unk270[3] * 4.0f);
    gSPLookAt(dl++, osVirtualToPhysical(&character_change_array[cc_player_index].unk190[D_global_asm_807444FC]));
    mapSetClipBounds(character_change_array[cc_player_index].unk270[0], character_change_array[cc_player_index].unk270[1], character_change_array[cc_player_index].unk270[2], character_change_array[cc_player_index].unk270[3]);
    dl = fogApply(dl);
    dl = (Gfx *)(gfxDrawPlayerViewBackground(dl, cc_player_index));
    gSPMatrix(dl++, osVirtualToPhysical(&character_change_array[cc_player_index].unk88[D_global_asm_807444FC]), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(dl++, osVirtualToPhysical(&character_change_array[cc_player_index].unk8[D_global_asm_807444FC]), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    dl = mapTreeRender(dl, D_global_asm_807F5DE4, D_global_asm_807F5E60, arg1, arg2, arg3, global_properties_bitfield);
    gDPPipeSync(dl++);
    return dl;
}

void viewportSetFromRect(CharacterChange250 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    arg0->unk0 = (arg3 - arg1) * 2;
    arg0->unk2 = (arg4 - arg2) * 2;
    arg0->unk4 = 0x1FF;
    arg0->unk6 = 0;
    arg0->unk8 = ((arg1 + arg3) / 2) * 4;
    arg0->unkA = ((arg2 + arg4) / 2) * 4;
    arg0->unkC = 0x1FF;
    arg0->unkE = 0;
}

extern s32 D_global_asm_807F5FF8;
extern u8 D_global_asm_807F6009;

// TODO: Might be a fake match?
Gfx *renderScreenSpaceEffects(Gfx *dl, f32 arg1, f32 arg2, f32 arg3) {
    D_global_asm_807F6009 = 0xFF;
    return renderEntryListBuildDisplayList(dl, (Struct80630B70 *)D_global_asm_807F5FF8, arg1, arg2, arg3, 0x30030, -1, 0);
}

// Displaylist stuff, close
#if !defined(NONMATCHING) || defined(NMOFF_mapTreeRender)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/mapTreeRender.s")
#else
// C: imported/global_asm/mapTreeRender.c (tools/import_fn.py)
#endif

Gfx *mapViewDrawPass(Gfx *, Struct8062CA70_arg1 *, u8);
Gfx *spriteListRender(Gfx *, s32);
Gfx *mapChunksRender(Gfx *, void *, f32, f32, f32, s32);
Gfx *billboardRenderQueued(Gfx *, s32);
extern s32 D_global_asm_807F5FFC;

/*
Gfx *mapTreeRender(Gfx *dl, Struct8062CA70_arg1 *arg1, Struct8062CA70_arg2 *arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6) {
    u8 temp;

    loop_1:
    if (arg1 == NULL) {
        return dl;
    }
    if (arg2->unk1 == 3) {
        return dl;
    }
    switch (arg1->unkB8) {
        case 2:
            dl = mapChunksRender(dl, arg1, arg3, arg4, arg5, arg6);
            break;
        case 1:
            D_807F5E64 += arg1->unk6E;
            if (arg6 & 0x10) {
                gSPSegment(dl++, 0x06, osVirtualToPhysical(D_807F5DE8));
                gSPSegment(dl++, 0x07, osVirtualToPhysical(D_807F5DEC));
                dl = mapViewDrawPass(dl, arg1, 1);
                dl = fogRender(dl);
                dl = mapChunkEmitSegmentCommands(dl, 0xFFU);
                if (arg1->unk8 != -1) {
                    gSPDisplayList(dl++, osVirtualToPhysical(arg1->unk8));
                }
                if (arg1->unkC != -1) {
                    gSPDisplayList(dl++, osVirtualToPhysical(arg1->unkC));
                }
                if (arg1->unk14 != -1) {
                    gSPDisplayList(dl++, osVirtualToPhysical(arg1->unk14));
                }
                if (arg1->unk10 != -1) {
                    gSPDisplayList(dl++, osVirtualToPhysical(arg1->unk10));
                }
                if (arg1->unk18 != -1) {
                    gSPDisplayList(dl++, osVirtualToPhysical(arg1->unk18));
                }
                dl = mapViewDrawPass(dl, arg1, 2);
            }
            dl = spriteListRender(dl, arg2->unk8);
            dl = billboardRenderQueued(dl, -1);
            D_global_asm_807F6009 = 0xFF;
            dl = renderEntryListBuildDisplayList(dl, arg2->unk4, arg3, arg4, arg5, arg6, -1, 0);
            if (arg6 & 0x10) {
                gSPSegment(dl++, 0x06, osVirtualToPhysical(D_807F5DE8));
                gSPSegment(dl++, 0x07, osVirtualToPhysical(D_807F5DEC));
                dl = mapViewDrawPass(dl, arg1, 3);
                gDPPipeSync(dl++);
            }
            dl = renderEntryListBuildDisplayList(dl, D_global_asm_807F5FFC, arg3, arg4, arg5, arg6, -1, 0);
            break;
        case 0:
            switch (arg2->unk1) {
                case 1:
                case 2:
                    if (arg2->unk0 != 0) {
                        arg1 = arg1->unk4;
                        arg2 = arg2->unk10;
                    } else {
                        arg1 = arg1->unk0;
                        arg2 = arg2->unkC;
                    }
                    goto loop_1;
                case 0:
                    if (arg2->unk0 != 0) {
                        dl = mapTreeRender(dl, arg1->unk0, arg2->unkC, arg3, arg4, arg5, arg6);
                        arg1 = arg1->unk4;
                        arg2 = arg2->unk10;
                    } else {
                        dl = mapTreeRender(dl, arg1->unk4, arg2->unk10, arg3, arg4, arg5, arg6);
                        arg1 = arg1->unk0;
                        arg2 = arg2->unkC;
                    }
                    goto loop_1;
            }
            break;
    }
    return dl;
}
*/

Gfx *mapViewDrawPass(Gfx *dl, Struct8062CA70_arg1 *arg1, u8 arg2) {
    s32 i;
    u8 temp_v1;

    for (i = 0; i < arg1->unkC5; i++) {
        if ((arg1->unkB9[i] == arg2) && (((arg1->unk88[i] == -1)) || (mapChunkIsActive(arg1->unk88[i])))) {
            dl = mapSurfaceEffectDraw(dl, arg1->unk70[i]);
            gSPClearGeometryMode(dl++, G_CULL_BACK);
            temp_v1 = arg1->unkAC[i];
            if ((D_global_asm_807F5FB8[temp_v1].unk80 != 0.0) && (D_global_asm_807F5FB8[temp_v1].unk8C)) {
                gSPMatrix(dl++, osVirtualToPhysical(&D_global_asm_807F5FB8[temp_v1].unk0[D_global_asm_807444FC]), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
                gSPDisplayList(dl++, osVirtualToPhysical((void *)arg1->unk1C[i]));
                gSPPopMatrix(dl++, G_MTX_MODELVIEW);
            } else {
                gSPDisplayList(dl++, osVirtualToPhysical((void *)arg1->unk1C[i]));
            }
            gDPPipeSync(dl++);
        }
    }
    return dl;
}

typedef struct Struct8062D0CC_arg0 Struct8062D0CC_arg0;
typedef struct Struct8062D0CC_arg1 Struct8062D0CC_arg1;

struct Struct8062D0CC_arg0 {
    Struct8062D0CC_arg0 *unk0;
    Struct8062D0CC_arg0 *unk4;
    u8 unk8[0xB8 - 0x8];
    u8 unkB8;
};

struct Struct8062D0CC_arg1 {
    s32 unk0;
    Chunk14 *unk4;
    s32 unk8;
    Struct8062D0CC_arg1 *unkC;
    Struct8062D0CC_arg1 *unk10;
};

u8 mapTreeSetDistanceOverride(Struct8062D0CC_arg0 *arg0, Struct8062D0CC_arg1 *arg1, PropModel *arg2, u8 arg3);

void mapSetDistanceOverride(PropModel *arg0, u8 arg1) {
    mapTreeSetDistanceOverride(D_global_asm_807F5DE4, D_global_asm_807F5E60, arg0, arg1);
}

u8 mapTreeSetDistanceOverride(Struct8062D0CC_arg0 *arg0, Struct8062D0CC_arg1 *arg1, PropModel *arg2, u8 arg3) {
    u8 temp;
    s8 sp26;

    sp26 = 0;
    if (arg0 == NULL) {
        return 0;
    }
    switch (arg0->unkB8) {
        case 2:
            mapChunkMarkRenderEntry(arg2, arg3);
            return 1;
        case 1:
            renderEntrySetDistanceOverride(arg1->unk4, arg2, 0, arg3, &sp26);
            return sp26;
        case 0:
            if (mapTreeSetDistanceOverride(arg0->unk0, arg1->unkC, arg2, arg3) != 0) {
                return 1;
            }
            return mapTreeSetDistanceOverride(arg0->unk4, arg1->unk10, arg2, arg3);
    }
}

typedef struct Struct8062D1E0_arg0 Struct8062D1E0_arg0;
typedef struct Struct8062D1E0_arg1 Struct8062D1E0_arg1;

struct Struct8062D1E0_arg0 {
    Struct8062D1E0_arg0 *unk0;
    Struct8062D1E0_arg0 *next;
    u8 unk8[0xB8 - 0x8];
    u8 unkB8;
};

struct Struct8062D1E0_arg1 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    Struct8062D1E0_arg1 *unkC;
    s32 unk10;
};

void mapTreeResolveNodeAssets(Struct8062D1E0_arg0 *arg0, Struct8062D1E0_arg1 *arg1);

void mapResolveNodeAssets(void) {
    if (!gameIsInDKTVMode()) {
        mapTreeResolveNodeAssets(D_global_asm_807F5DE4, D_global_asm_807F5E60);
    }
}

void mapTreeResolveNodeAssets(Struct8062D1E0_arg0 *arg0, Struct8062D1E0_arg1 *arg1) {
    do {
        if (!arg0) {
            break;
        }
        switch (arg0->unkB8) {
            default:
                return;
            case 2:
                mapChunkResolveNodeAssets();
                return;
            case 1:
                modelNodeListSyncFlags((Chunk14 *)arg1->unk4);
                return;
            case 0:
                mapTreeResolveNodeAssets(arg0->unk0, arg1->unkC);
                arg0 = arg0->next;
                arg1 = (Struct8062D1E0_arg1 *)arg1->unk10;
                break;
        }
    } while (TRUE);
}

// TODO: Any cleanup possible for this?
void renderEntryPurgeObject(Actor *arg0) {
    s32 sp1C;

    renderEntryRemove(0, (PropModel *)arg0, 1, ((u8*)&sp1C+3));
    mapPurgeNodeList(arg0, &sp1C, 1);
}

u8 mapTreePurgeNodeList(Struct8062D0CC_arg0 *arg0, Struct8062D0CC_arg1 *arg1, PropModel *arg2, s32 arg3, u8 arg4);

u8 mapPurgeNodeList(void *arg0, void *arg1, u8 arg2) {
    return mapTreePurgeNodeList(D_global_asm_807F5DE4, D_global_asm_807F5E60, arg0, (s32)arg1, arg2);
}

u8 mapTreePurgeNodeList(Struct8062D0CC_arg0 *arg0, Struct8062D0CC_arg1 *arg1, PropModel *arg2, s32 arg3, u8 arg4) {
    u8 sp27;

    if (arg0 == NULL) {
        return FALSE;
    }
    switch (arg0->unkB8) {
        case 2:
            return mapChunkPurgeNodeList(arg2, (s16 *)arg3, arg4);
        case 1:
            arg1->unk4 = renderEntryRemove(arg1->unk4, arg2, 0, &sp27);
            return sp27;
        case 0:
            if (mapTreePurgeNodeList(arg0->unk0, arg1->unkC, arg2, arg3, arg4)) {
                if (arg4 == 0) {
                    return TRUE;
                }
            }
            return mapTreePurgeNodeList(arg0->unk4, arg1->unk10, arg2, arg3, arg4);
    }
    return FALSE;
}

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8[0xB8 - 0x8];
    u8 unkB8;
} Struct8062D414_arg0;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct8062D414_arg1;

void mapTreeDistributeEntries(Struct8062D414_arg0 *arg0, Struct8062D414_arg1 *arg1, Chunk14 *arg2);

void mapDistributeEntries(void *arg0) {
    mapTreeDistributeEntries(D_global_asm_807F5DE4, D_global_asm_807F5E60, arg0);
}

#ifdef TARGET_PC
// real return type: x86 sets only the low bytes, so the wider type read junk
u8 mapBspPlaneSideTest(void *, void *, f32, f32, f32);
#else
s32 mapBspPlaneSideTest(void *, void *, f32, f32, f32);
#endif
void mapChunkUpdateEntryNode(Chunk14 *);

// Arg0 might be map model
void mapTreeDistributeEntries(Struct8062D414_arg0 *arg0, Struct8062D414_arg1 *arg1, Chunk14 *arg2) {
    s32 temp;
    Chunk14 *var_s1;
    Chunk14 *var_s2;
    s16 sp5A;

    var_s1 = NULL;
    var_s2 = NULL;
    if (arg0 != NULL) {
        switch (arg0->unkB8) {
            case 2:
                while (arg2 != NULL) {
                    mapChunkUpdateEntryNode(arg2);
                    arg2 = arg2->next;
                }
                break;
            case 1:
                while (arg2 != NULL) {
                    arg1->unk4 = (s32)(renderEntryAddOrUpdate((Chunk14 *)arg1->unk4, arg2->unk24, arg2->unk0, arg2->unk4, arg2->unk8, arg2->unkC, arg2->unk1C, arg2->unk1E, arg2->unk22, arg2->unk20, 0));
                    arg2 = arg2->next;
                }
                break;
            case 0:
                while (arg2 != NULL) {
                    if (mapBspPlaneSideTest(arg0, &sp5A, arg2->unk4, arg2->unk8, arg2->unkC) != 0) {
                        var_s2 = renderEntryAddOrUpdate(var_s2, arg2->unk24, arg2->unk0, arg2->unk4, arg2->unk8, arg2->unkC, arg2->unk1C, arg2->unk1E, arg2->unk22, arg2->unk20, 0);
                    } else {
                        var_s1 = renderEntryAddOrUpdate(var_s1, arg2->unk24, arg2->unk0, arg2->unk4, arg2->unk8, arg2->unkC, arg2->unk1C, arg2->unk1E, arg2->unk22, arg2->unk20, 0);
                    }
                    arg2 = arg2->next;
                }
                mapTreeDistributeEntries((Struct8062D414_arg0 *)arg0->unk0, (Struct8062D414_arg1 *)arg1->unkC, var_s1);
                mapTreeDistributeEntries((Struct8062D414_arg0 *)arg0->unk4, (Struct8062D414_arg1 *)arg1->unk10, var_s2);
                renderEntryListFree(var_s1);
                renderEntryListFree(var_s2);
                break;
        }
    }
}

#if !defined(NONMATCHING) || defined(NMOFF_mapTreeFrameUpdate)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/mapTreeFrameUpdate.s")
#else
// C: imported/global_asm/mapTreeFrameUpdate.c (tools/import_fn.py)
#endif

typedef struct Struct8062DBDC {
    f64 unk0[8];
} Struct8062DBDC;

s32 mapBspBoxInFrustum(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, Struct8062DBDC *arg10);
extern f32 D_global_asm_807F5FA8;

typedef struct {
    u8 unk0[0xA0 - 0x0];
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    s16 unkAA;
} Struct8062DAF4;


// The node's box against the view (mapNodeBoxInFrustum). It was void, and its callers read the answer
// the call left in the return register: x86 gcc kept it there, SH4 gcc didn't (the Rareware logo never spawned).
s32 mapNodeBoxInFrustum(Struct8062DAF4 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    return mapBspBoxInFrustum(arg0->unkA0, arg0->unkA2, arg0->unkA4, arg0->unkA6, arg0->unkA8, arg0->unkAA, arg1, arg2, arg3, D_global_asm_807F5FA8, (Struct8062DBDC *)&D_global_asm_807F5E68);
}

extern f32 D_global_asm_807F5E50[4];

void planeFromTwoPoints(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    D_global_asm_807F5E50[0] = arg3 - arg0;
    D_global_asm_807F5E50[1] = arg4 - arg1;
    D_global_asm_807F5E50[2] = arg5 - arg2;
    D_global_asm_807F5E50[3] = -((D_global_asm_807F5E50[0] * arg0) + (D_global_asm_807F5E50[1] * arg1) + (D_global_asm_807F5E50[2] * arg2));
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34[3];
} Struct8062E1F8;
 
f32 boxMinCornerDistance(s16, s16, s16, s16, s16, s16, f32, f32, f32); /* extern */
s32 clipPolyToBox(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, Struct8062E1F8 *arg7);
extern f32 D_global_asm_807F5E50[];

#define macro_8062DBDC_IF(a0, a1, a2) ((a0 * D_global_asm_807F5E50[0]) + (a1 * D_global_asm_807F5E50[1]) + (a2 * D_global_asm_807F5E50[2])) + D_global_asm_807F5E50[3]

s32 mapBspBoxInFrustum(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, Struct8062DBDC *arg10) {
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 i;
    f64 temp_f0;
    s32 pad;
 
    if (macro_8062DBDC_IF(arg0, arg1, arg2) < 0.0) {
        if (macro_8062DBDC_IF(arg0, arg1, arg5) < 0.0) {
            if (macro_8062DBDC_IF(arg0, arg4, arg2) < 0.0) {
                if (macro_8062DBDC_IF(arg0, arg4, arg5) < 0.0) {
                    if (macro_8062DBDC_IF(arg3, arg1, arg2) < 0.0) {
                        if (macro_8062DBDC_IF(arg3, arg1, arg5) < 0.0) {
                            if (macro_8062DBDC_IF(arg3, arg4, arg2) < 0.0) {
                                if (macro_8062DBDC_IF(arg3, arg4, arg5) < 0.0) {
                                    return FALSE;
                                 }
                            }
                        }
                    }
                }
            }
        }
    }
    if (arg0 <= arg6 && arg6 <= arg3 && arg1 <= arg7 && arg7 <= arg4 && arg2 <= arg8 && arg8 <= arg5) {
        return TRUE;
    }

    var_a0 = FALSE;
    var_a1 = FALSE;
    var_a2 = FALSE;
    for (i = 0; i < 5 && var_a2 == FALSE; i++) {
        temp_f0 = (arg10[i].unk0[4] * arg0) + (arg10[i].unk0[5] * arg1) + (arg10[i].unk0[6] * arg2) + arg10[i].unk0[7];
        if (temp_f0 < 0) {
            var_a0 = TRUE;
        }
        temp_f0 = (arg10[i].unk0[4] * arg0) + (arg10[i].unk0[5] * arg4) + (arg10[i].unk0[6] * arg2) + arg10[i].unk0[7];
        if (temp_f0 < 0) {
            var_a1 = TRUE;
        }
        if (var_a0 && var_a1) {
            var_a2 = TRUE;
        }
    }

    if (var_a2 == FALSE && boxMinCornerDistance(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8) < arg9) {
        return TRUE;
    }

    for (i = 0; i < 5; i++) {
        if (clipPolyToBox(i, arg0, arg1, arg2, arg3, arg4, arg5, (Struct8062E1F8 *)arg10)) {
            return TRUE;
        }
    }
    return FALSE;
}

f32 boxMinCornerDistance(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, f32 arg6, f32 arg7, f32 arg8) {
    f32 sp3C;
    f32 sp30;
    f32 sp38;
    f32 var_f20;
    f32 new_var;
    f32 temp_f24;
    f32 temp_f16_2;
    f32 temp_f22;

    sp3C = (arg0 - arg6) * (arg0 - arg6);
    sp38 = (arg1 - arg7) * (arg1 - arg7);
    temp_f22 = (arg2 - arg8) * (arg2 - arg8);
    temp_f16_2 = arg5 - arg8;
    new_var = ((arg3 - arg6) * (arg3 - arg6)) + sp38;
    temp_f24 = temp_f16_2 * temp_f16_2;
    var_f20 = (sp3C + sp38) + temp_f22;
    sp30 = (sp3C + sp38) + temp_f24;
    if (sp30 < var_f20) {
        var_f20 = sp30;
    }
    temp_f16_2 = (arg4 - arg7) * (arg4 - arg7);
    if (((sp3C + temp_f16_2) + temp_f22) < var_f20) {
        var_f20 = (sp3C + temp_f16_2) + temp_f22;
    }
    if (((sp3C + temp_f16_2) + temp_f24) < var_f20) {
        var_f20 = (sp3C + temp_f16_2) + temp_f24;
    }
    if ((new_var + temp_f22) < var_f20) {
        var_f20 = (((arg3 - arg6) * (arg3 - arg6)) + sp38) + temp_f22;
    }
    if (((((arg3 - arg6) * (arg3 - arg6)) + sp38) + temp_f24) < var_f20) {
        var_f20 = (((arg3 - arg6) * (arg3 - arg6)) + sp38) + temp_f24;
    }
    if (((((arg3 - arg6) * (arg3 - arg6)) + temp_f16_2) + temp_f22) < var_f20) {
        var_f20 = (((arg3 - arg6) * (arg3 - arg6)) + temp_f16_2) + temp_f22;
    }
    if (((((arg3 - arg6) * (arg3 - arg6)) + temp_f16_2) + temp_f24) < var_f20) {
        var_f20 = (((arg3 - arg6) * (arg3 - arg6)) + temp_f16_2) + temp_f24;
    }
    return sqrtf(var_f20);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct8062E67C;

void clipPolyAgainstAxis(Struct8062E67C *arg0, f32 *arg1, s32 arg2, s32 *arg3, u8 arg4, f64 arg6, u8 arg8);

s32 clipPolyToBox(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, Struct8062E1F8 *arg7) {
    Struct8062E1F8 *temp_a0;
    s32 pad[1];
    f32 sp88[4][4];
    s32 pad3[2];
    f32 sp40[4][4];
    s32 sp3C;
    s32 pad2;
    // The line below is the same as temp_a0 = &arg7[arg0]; but written explicitly which fixes regalloc.
    temp_a0 = (Struct8062E1F8 *)((u8 *)arg7 + (arg0 * sizeof(Struct8062E1F8)));
    clipPolyAgainstAxis((Struct8062E67C *)temp_a0, (f32 *)&sp88, temp_a0->unk18, &sp3C, 0, arg1, 0);
    if (sp3C == 0) {
        return FALSE;
    }
    clipPolyAgainstAxis((Struct8062E67C *)&sp88, (f32 *)&sp40, sp3C, &sp3C, 0, arg4, 1);
    if (sp3C == 0) {
        return FALSE;
    }
    clipPolyAgainstAxis((Struct8062E67C *)&sp40, (f32 *)&sp88, sp3C, &sp3C, 1, arg2, 0);
    if (sp3C == 0) {
        return FALSE;
    }
    clipPolyAgainstAxis((Struct8062E67C *)&sp88, (f32 *)&sp40, sp3C, &sp3C, 1, arg5, 1);
    if (sp3C == 0) {
        return FALSE;
    }
    clipPolyAgainstAxis((Struct8062E67C *)&sp40, (f32 *)&sp88, sp3C, &sp3C, 2, arg3, 0);
    if (sp3C == 0) {
        return FALSE;
    }
    clipPolyAgainstAxis((Struct8062E67C *)&sp88, (f32 *)&sp40, sp3C, &sp3C, 2, arg6, 1);
    if (sp3C != 0) {
        return TRUE;
    }
    return FALSE;
}


void clipEdgeIntersectAxis(Struct8062E67C *arg0, Struct8062E67C *arg1, u8 arg2, f64 arg4, Struct8062E67C *arg6);

void clipPolyAgainstAxis(Struct8062E67C *arg0, f32 *arg1, s32 arg2, s32 *arg3, u8 arg4, f64 arg6, u8 arg8) {
    s32 i;
    Struct8062E67C *prev;
    Struct8062E67C sp60;
    Struct8062E67C *cur;

    *arg3 = 0;
    prev = &arg0[arg2 - 1];
    for (i = 0; i < arg2; i++) {
        cur = &arg0[i];
        if (clipVertexTestAxis((s16 *)cur, arg4, arg6, arg8)) {
            if (clipVertexTestAxis((s16 *)prev, arg4, arg6, arg8)) {
                clipVertexAppend(cur, arg3, (s32)arg1);
            } else {
                clipEdgeIntersectAxis(prev, cur, arg4, arg6, &sp60);
                clipVertexAppend(&sp60, arg3, (s32)arg1);
                clipVertexAppend(cur, arg3, (s32)arg1);
            }
        } else if (clipVertexTestAxis((s16 *)prev, arg4, arg6, arg8)) {
            clipEdgeIntersectAxis(prev, cur, arg4, arg6, &sp60);
            clipVertexAppend(&sp60, arg3, (s32)arg1);
        }
        prev = cur;
    }
}

s32 clipVertexTestAxis(s16 *arg0, u8 arg1, f64 arg3, u8 arg4) {
    f64 phi_f0;

    switch (arg1) {
        case 0:
            phi_f0 = arg0[0];
            break;
        case 1:
            phi_f0 = arg0[1];
            break;
        case 2:
            phi_f0 = arg0[2];
            break;
    }
    switch (arg4) {
        case 0:
            if (arg3 <= phi_f0) {
                return TRUE;
            }
            break;
        case 1:
            if (phi_f0 <= arg3) {
                return TRUE;
            }
            break;
    }
    return FALSE;
}

void clipVertexAppend(void *arg0, s32 *arg1, s32 arg2) {
    // TODO: sizeof()?
    memcpy((void *)((*arg1 * 6) + arg2), arg0, 6);
    *arg1 += 1;
    if (*arg1 >= 0xD) {
        raiseException(1, 0, 0, 0);
    }
}

void clipEdgeIntersectAxis(Struct8062E67C *arg0, Struct8062E67C *arg1, u8 arg2, f64 arg4, Struct8062E67C *arg6) {
    f32 temp_f0;

    switch (arg2) {
        case 0:
            temp_f0 = (arg4 - arg0->unk0) / (arg1->unk0 - arg0->unk0);
            arg6->unk2 = arg0->unk2 + ((arg1->unk2 - arg0->unk2) * temp_f0);
            arg6->unk4 = arg0->unk4 + ((arg1->unk4 - arg0->unk4) * temp_f0);
            arg6->unk0 = arg4;
            return;
        case 1:
            temp_f0 = (arg4 - arg0->unk2) / (arg1->unk2 - arg0->unk2);
            arg6->unk0 = arg0->unk0 + ((arg1->unk0 - arg0->unk0) * temp_f0);
            arg6->unk4 = arg0->unk4 + ((arg1->unk4 - arg0->unk4) * temp_f0);
            arg6->unk2 = arg4;
            return;
        case 2:
            temp_f0 = (arg4 - arg0->unk4) / (arg1->unk4 - arg0->unk4);
            arg6->unk0 = arg0->unk0 + ((arg1->unk0 - arg0->unk0) * temp_f0);
            arg6->unk2 = arg0->unk2 + ((arg1->unk2 - arg0->unk2) * temp_f0);
            arg6->unk4 = arg4;
            return;
    }
}

#if !defined(NONMATCHING) || defined(NMOFF_mapBspPlaneSideTest)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/mapBspPlaneSideTest.s")
#else
// C: imported/global_asm/mapBspPlaneSideTest.c (tools/import_fn.py)
#endif

#if !defined(NONMATCHING) || defined(NMOFF_mapBspPlaneDistanceCheck)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/mapBspPlaneDistanceCheck.s")
#else
// C: imported/global_asm/mapBspPlaneDistanceCheck.c (tools/import_fn.py)
#endif

typedef struct {
    u8 unk0[0x4C - 0x00];
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
} Struct8062EBB8_arg0;

/*
s32 mapBspPlaneDistanceCheck(Struct8062EBB8_arg0 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    s32 i;
    f64 temp_f0_2;
    f64 temp_f2_3;
    f32 temp_f30;
    f64 var_f12;
    f32 temp00;
    f32 temp01;
    f32 temp02;
    f64 temp;
    f64 temp2;
    f64 temp3;

    i = 0;

    temp_f30 = arg0->unk58;
    temp_f30 += arg0->unk4C * arg1;
    temp_f30 += arg0->unk50 * arg2;
    temp_f30 += arg0->unk54 * arg3;

    // temp_f30 = temp_f30 + temp00 + temp01 + temp02;
    var_f12 = (f64)temp_f30 / sqrtf((arg0->unk4C * arg0->unk4C) + (arg0->unk50 * arg0->unk50) + (arg0->unk54 * arg0->unk54));
    if (var_f12 < 0.0) {
        var_f12 = 0.0 - var_f12;
    }
    if (var_f12 > 300.0) {
        return 2;
    }
    while (i < 4) {
        temp = arg0->unk4C;
        temp2 = arg0->unk50;
        temp3 = arg0->unk54;

        temp *= (D_global_asm_807F5E20[i][0] - arg1);
        temp2 *= (D_global_asm_807F5E20[i][1] - arg2);
        temp3 *= (D_global_asm_807F5E20[i][2] - arg3);

        temp_f0_2 =
            temp +
            temp2 +
            temp3;

        if ((temp_f0_2 > 0.01) || (temp_f0_2 < -0.01)) {
            temp_f2_3 = temp_f30 / temp_f0_2;
            if ((temp_f2_3 <= 0.0) && ((0.0 - temp_f2_3) <= 1.0)) {
                return 0;
            }
        }
        i++;
    }
    return 1;
}
*/

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    void *unk8;
    s32 unkC[1]; // TODO: How many?
    u8 unk10[0x7C - 0x10];
} Struct807F5FC4;

extern u8 D_global_asm_807F5FC1;
extern Struct807F5FC4 *D_global_asm_807F5FC4;

Gfx *mapChunkEmitSegmentCommands(Gfx *dl, u8 arg1) {
    s32 i;
    for (i = 0; i < D_global_asm_807F5FC1; i++) {
        if (arg1 == D_global_asm_807F5FC4[i].unk1) {
            gSPSegment(dl++, D_global_asm_807F5FC4[i].unk0, D_global_asm_807F5FC4[i].unk8);
        }
    }
    return dl;
}

void mapChunkAnimateTextures(u8 arg0) {
    s32 i;
    s32 var_v1;
    void *temp_a0;

    for (i = 0; i < D_global_asm_807F5FC1; i++) {
        if (arg0 == D_global_asm_807F5FC4[i].unk1) {
            var_v1 = FALSE;
            D_global_asm_807F5FC4[i].unk4++;
            if (D_global_asm_807F5FC4[i].unk4 == D_global_asm_807F5FC4[i].unk2) {
                var_v1 = TRUE;
                D_global_asm_807F5FC4[i].unk4 = 0;
                D_global_asm_807F5FC4[i].unk5++;
                if (D_global_asm_807F5FC4[i].unk5 == D_global_asm_807F5FC4[i].unk3) {
                    D_global_asm_807F5FC4[i].unk5 = 0;
                }
                var_v1 = TRUE;
            }
            if (D_global_asm_807F5FC4[i].unk8 == NULL) {
                var_v1 = TRUE;
            }
            if (var_v1) {
                if (D_global_asm_807F5FC4[i].unk8 != NULL) {
                    assetFreeBuffer(D_global_asm_807F5FC4[i].unk8, 0x7E3, 5);
                }
                D_global_asm_807F5FC4[i].unk8 = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, D_global_asm_807F5FC4[i].unkC[D_global_asm_807F5FC4[i].unk5], 0, 0);
            }
        }
    }
}

void mapChunkFreeHiddenBuffers(void) {
    s32 i;
    void *temp_a0;

    for (i = 0; i < D_global_asm_807F5FC1; i++) {
        if (mapChunkIsVisible(D_global_asm_807F5FC4[i].unk1) == 0) {
            temp_a0 = D_global_asm_807F5FC4[i].unk8;
            if (temp_a0 != NULL) {
                assetFreeBuffer(temp_a0, 0x7FB, 5);
                D_global_asm_807F5FC4[i].unk8 = NULL;
            }
        }
    }
}

extern MapGeometryHeader *D_global_asm_807FB5E0;
extern s32 D_global_asm_807F5FC8;
extern void *D_global_asm_807F5FCC;
extern s32 D_global_asm_807F5FD0;
extern f32 D_global_asm_807F5FDC;
extern s32 D_global_asm_807FB5E4;
extern s16 D_global_asm_807F5FE6;
extern s16 D_global_asm_807FB5E8;
extern s16 D_global_asm_807FB5EA;
extern s16 D_global_asm_807F9450;
extern s16 D_global_asm_807F9452;
extern s16 D_global_asm_807F9454;
extern s16 D_global_asm_807F9456;
extern MapGeometryHeader *D_global_asm_807F5DE0;
extern s16 D_global_asm_807F5FE4;
extern s16 D_global_asm_807F5FE8;
extern s16 D_global_asm_807F5FEA;
extern u8 D_global_asm_807F5FED;

extern f32 D_global_asm_807444C4;

extern s16 D_global_asm_807FD576;
extern s16 D_global_asm_807FD578;
extern void *D_global_asm_807F5DE8;
extern void *D_global_asm_807F5DEC;

void displayListResolveTextureImages(Gfx *arg0, void *arg1);

void mapHeaderLoad(MapGeometryHeader *arg0) {
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 *temp_a0;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 *temp_a1;
    s32 *temp_v1;
    s32 pad[2];
    s32 sp28;
    
    sp28 = 0;
    D_global_asm_807F5DE0 = arg0;
    D_global_asm_807F5FDC = cosApprox(0.7853981853);
    fogSetParams(arg0->unk8 & 1);
    renderSetSegment6Override((arg0->unk8 >> 1) & 1);
    D_global_asm_807444C4 = arg0->unkA;
    D_global_asm_807FB5E0 = (MapGeometryHeader *)(arg0->unk14 * 8);
    D_global_asm_807FB5E4 = arg0->unk16 * 8;
    D_global_asm_807FB5E8 = arg0->unk10;
    D_global_asm_807FB5EA = arg0->unk12;
    D_global_asm_807F9450 = arg0->unk1C;
    D_global_asm_807F9452 = arg0->unk1E;
    D_global_asm_807F9454 = arg0->unk18;
    D_global_asm_807F9456 = arg0->unk1A;
    D_global_asm_807FD574.pos.x = arg0->unk20.x;
    D_global_asm_807FD576 = arg0->unk20.y; // Kinda yuck
    D_global_asm_807FD578 = arg0->unk20.z;
    D_global_asm_807F5FE4 = arg0->unk26;
    D_global_asm_807F5FE6 = arg0->unk28;
    D_global_asm_807F5FE8 = arg0->unk2A;
    D_global_asm_807F5FEA = arg0->unk2C;
    sp44 = arg0->unk40;
    sp54 = arg0->unk30;
    sp50 = arg0->unk34;
    sp4C = arg0->unk38;
    sp40 = arg0->unk44;
    sp3C = arg0->unk48;
    temp_v1 = (s32 *)(FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp44));
    temp_a0 = (s32 *)(FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp40));
    temp_a1 = (s32 *)(FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp3C));
    D_global_asm_807F5FD0 = *temp_v1 + 1;
    D_global_asm_807F5FD4 = (Struct807F5FD4 *)(temp_v1 + 1);
    D_global_asm_807F5FC8 = *temp_a0;
    D_global_asm_807F5FCC = temp_a0 + 1;
    D_global_asm_807F5FC1 = *temp_a1;
    D_global_asm_807F5FC4 = (Struct807F5FC4 *)(temp_a1 + 1);
    D_global_asm_807F5DE4 = (void *)(FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp54));
    D_global_asm_807F5DE8 = (void *)(FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp4C));
    D_global_asm_807F5DEC = (void *)(FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp50));
    lightSetTargetColor(1.0f, 1.0f, 1.0f, -1);
    lightCopyTargetColors(-1);
    matrixCacheInit(arg0->unkE << 0xA);
    mapTreeRelocate((Struct8062F420 *)FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp54), FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp54), FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp50));
    displayListResolveTextureImages((Gfx *)FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp50), (Gfx *)FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp4C));
    mapRelocateOffsetTable(FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp44));
    mapSurfaceEffectsReset();
    mapNodeTreeInitSurfaceEffects(D_global_asm_807F5DE4, &sp28);
    mapOffsetSlotsInit(sp28);
    D_global_asm_807F5E60 = mapTreeCloneShape(D_global_asm_807F5DE4);
    mapChunksInitFromMapData(arg0);
    collisionInitStaticCache(arg0);
    collisionBuildCellTable(arg0);
    effectWaterInitNodes(arg0);
    actorTargetTableLoad(arg0);
    triggerZoneInit(arg0);
    renderEnableOnePrimitiveMode();
}

void renderEnableOnePrimitiveMode(void) {
    D_global_asm_807F5FED = 1;
}

void mapRelocateOffsetTable(s32 arg0) {
    s32 i;
    s32 temp;

    if (D_global_asm_807F5FD0 != 0) {
        for (i = 0; i <= D_global_asm_807F5FD0; i++) {
            temp = (s32)D_global_asm_807F5FD4->unk0[i];
            D_global_asm_807F5FD4->unk0[i] = (Struct807F5FD4_unk0 *)(temp + arg0);
        }
    }
}

s32 mapGetSoundEmitters(s32 *arg0) {
    *arg0 = (s32)D_global_asm_807F5FCC;
    return D_global_asm_807F5FC8;
}

void displayListResolveTextureImages(Gfx *arg0, void *arg1) {
    unsigned int new_var; // type is unsigned int instead of u32 because arg0->words.w0 type is unsigned int

    while (arg0 != arg1) {
        new_var = arg0->words.w0 >> 0x18;
        if (new_var == G_SETTIMG) {
            if (((arg0->words.w1 << 4) >> 28) == 0) { // TODO: Bitfield?

                // Required for regalloc
                if (arg0) {}

                arg0->words.w1 = (unsigned int)(getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, arg0->words.w1, 1, 0));
            }
        }
        arg0++;
    }
}

void mapTreeRelocate(Struct8062F420 *arg0, s32 arg1, s32 arg2) {
    s32 i;

loop:
    if (arg0 == NULL) {
        return;
    }

    switch (arg0->unkB8) {
        case 0:
            arg0->unk0 = (s32)((void *)(((s32)arg0->unk0) + arg1));
            arg0->unk4 = (Struct8062F420 *)(((s32)arg0->unk4) + arg1);
            mapTreeRelocate((Struct8062F420 *)arg0->unk0, arg1, arg2);
            arg0 = arg0->unk4;
            goto loop;

        case 1:
        case 2:
            if (arg0->unk8 != -1) {
                arg0->unk8 += arg2;
            }
            if (arg0->unkC != -1) {
                arg0->unkC += arg2;
            }
            if (arg0->unk10 != -1) {
                arg0->unk10 += arg2;
            }
            if (arg0->unk14 != -1) {
                arg0->unk14 += arg2;
            }
            if (arg0->unk18 != -1) {

                // fake match
                if (1) {}
                if (1) {}
                if (1) {}

                arg0->unk18 += arg2;
            }
            for (i = 0; i < arg0->unkC5; i++) {
                arg0->unk1C[i] += arg2;
            }

            break;

        default:
            break;
    }
}

void matrix3SwapRows(f32 arg0[3][3], s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    f32 temp;

    if (arg1 != 0) {
        if (arg2 == 0) {
            for (i = 0; i < 3; i++) {
                temp = arg0[arg2][i];
                arg0[arg2][i] = arg0[arg1][i];
                arg0[arg1][i] = temp;
            }
            arg2 = arg1;
        } else {
            for (i = 0; i < 3; i++) {
                temp = arg0[arg3][i];
                arg0[arg3][i] = arg0[arg1][i];
                arg0[arg1][i] = temp;
            }
            arg3 = arg1;
        }
    }
    if (arg2 != 1) {
        for (i = 0; i < 3; i++) {
            temp = arg0[arg3][i];
            arg0[arg3][i] = arg0[arg2][i];
            arg0[arg2][i] = temp;
        }
    }
}

s32 matrix3InvertEliminateRest(f32 arg0[3][3], f32 arg1[3][3], s32 arg2) {
    s32 rowA;
    s32 rowB;
    s32 pivot2;
    s32 pivot1;
    s32 i;
    f32 absA;
    f32 absB;
    f32 inv;
    f32 factor;

    if (arg2 == 0) {
        rowA = 1;
        rowB = 2;
    } else {
        inv = 1.0 / arg0[pivot1][1];
        if (arg2 == 1) {
            rowA = 0;
            rowB = 2;
        } else {
            rowA = 0;
            rowB = 1;
        }
    }
    pivot1 = rowB;
    pivot2 = rowA;
    absA = arg0[rowA][1];
    if (absA < 0.0f) {
        absA = -absA;
    }
    absB = arg0[rowB][1];
    if (absB < 0.0f) {
        absB = -absB;
    }
    if (absB < absA) {
        pivot1 = rowA;
    } else {
        pivot1 = rowB;
    }
    if (pivot1 == rowA) {
        pivot2 = rowB;
    } else {
        pivot2 = rowA;
    }
    if ((arg0[pivot1][1] < 1.0E-8) && (-1.0E-8 < arg0[pivot1][1])) {
        return 0;
    }
    inv = 1.0 / arg0[pivot1][1];
    arg0[pivot1][1] = 1.0f;
    arg0[pivot1][2] *= inv;
    arg1[pivot1][pivot1] = inv;
    arg1[pivot1][arg2] *= inv;
    for (i = 0; i < 3; i++) {
        if (i != pivot1) {
            factor = -arg0[i][1];
            arg0[i][1] = 0.0f;
            arg0[i][2] += factor * arg0[pivot1][2];
            arg1[i][pivot1] = arg1[pivot1][pivot1] * factor;
            arg1[i][arg2] += factor * arg1[pivot1][arg2];
        }
    }

    if ((arg0[pivot2][2] < 1.0E-8) && (-1.0E-8 < arg0[pivot2][2])) {
        return FALSE;
    }

    inv = 1.0 / arg0[pivot2][2];
    arg0[pivot2][2] = 1.0f;
    arg1[pivot2][pivot2] = inv;
    arg1[pivot2][arg2] *= inv;
    arg1[pivot2][pivot1] *= inv;
    for (i = 0; i < 3; i++) {
        if (i != pivot2) {
            factor = -arg0[i][2];
            arg0[i][2] = 0.0f;
            arg1[i][arg2] += factor * arg1[pivot2][arg2];
            arg1[i][pivot1] += factor * arg1[pivot2][pivot1];
            arg1[i][pivot2] += factor * arg1[pivot2][pivot2];
        }
    }

    matrix3SwapRows(arg1, arg2, pivot1, pivot2);
    return TRUE;
}

s32 matrix3Invert(f32 in[3][3], f32 out[3][3]) {
    f32 absX;
    f32 absY;
    f32 absZ;
    f32 factor;
    f32 temp;
    s32 pivot;
    f32(*a0)[3];
    s32 i;

    out[2][1] = 0.0f;
    out[2][0] = 0.0f;
    out[1][2] = 0.0f;
    out[1][0] = 0.0f;
    out[0][2] = 0.0f;
    out[0][1] = 0.0f;
    out[2][2] = 1.0f;
    out[1][1] = 1.0f;
    out[0][0] = 1.0f;

    absX = in[0][0];
    if (absX < 0.0f) {
        absX = -absX;
    }
    absY = in[1][0];
    if (absY < 0.0f) {
        absY = -absY;
    }
    absZ = in[2][0];
    a0 = in;
    if (absZ < 0.0f) {
        absZ = -absZ;
    }
    if (absY < absX) {
        if (absZ < absX) {
            pivot = 0;
        } else {
            pivot = 2;
        }
    } else {
        pivot = 2;
        if (absZ < absY) {
            pivot = 1;
        } else {
            pivot = 2;
        }
    }

    if ((a0[pivot][0] < 1.0E-8) && (-1.0E-8 < a0[pivot][0])) {
        return 0;
    }

    factor = 1.0 / a0[pivot][0];
    in[pivot][0] = 1.0f;
    in[pivot][1] *= factor;
    in[pivot][2] *= factor;
    out[pivot][pivot] = factor;

    for (i = 0; i != 3; i++) {
        if (i != pivot) {
            temp = -in[i][0];
            in[i][0] = 0.0f;
            in[i][1] += temp * in[pivot][1];
            in[i][2] += temp * in[pivot][2];
            out[i][pivot] = out[pivot][pivot] * temp;
        }
    }

    // Finish the next 2 columns
    if (matrix3InvertEliminateRest(in, out, pivot) == 0) {
        return FALSE;
    }

    return TRUE;
}

#if !defined(NONMATCHING) || defined(NMOFF_matrix4NormalizeProjective)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/matrix4NormalizeProjective.s")
#else
// C: imported/global_asm/matrix4NormalizeProjective.c (tools/import_fn.py)
#endif

#if !defined(NONMATCHING) || defined(NMOFF_matrix4Invert)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/matrix4Invert.s")
#else
// C: imported/global_asm/matrix4Invert.c (tools/import_fn.py)
#endif
