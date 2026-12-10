#include "common.h"

extern u8 D_global_asm_807444F0;
extern f32 D_global_asm_80747CD0;

extern void *D_global_asm_807F5DE4; // TODO: Actually a pointer to a struct (map model?)
extern void *D_global_asm_807F5E60;
extern u8 D_global_asm_807F5FEC;
extern s32 D_global_asm_807F6C28;

// getFieldOfView()
f32 func_global_asm_8062A850(void) {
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
#if 1 // NMDRAFT func_global_asm_8062A944
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/func_global_asm_8062A944.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern f32 D_global_asm_807F5DF4;
extern f32 D_global_asm_807F5DF8;
extern f32 D_global_asm_807F5DFC;
extern f32 D_global_asm_807F5E00;
extern f32 D_global_asm_807F5E04;
extern f32 D_global_asm_807F5E08;
extern f32 D_global_asm_807F5E0C;
extern f32 D_global_asm_807F5E10;
extern f32 D_global_asm_807F5E14;
extern f32 D_global_asm_807F5E18;
extern f32 D_global_asm_807F5E1C;

void func_global_asm_8062A944(f32 arg0, f32 arg1, f32 arg2) {
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp58;
    f32 sp54;
    f32 sp4C;
    f32 temp_f0_150;
    f32 temp_f0_167;
    f32 temp_f0_179;
    f32 temp_f0_192;
    f32 temp_f0_19;
    f32 temp_f0_43;
    f32 temp_f0_67;
    f32 temp_f10_171;
    f32 temp_f10_183;
    f32 temp_f18_158;
    f32 temp_f20_29;
    f32 temp_f6_196;

    temp_f0_19 = (f32) ((f64) arg0 * 0.5);
    sp58 = temp_f0_19;
    guRotateF((f32 (*)[4]) &spB0[0], temp_f0_19, 1.0f, 0.0f, 0.0f);
    temp_f20_29 = -arg2;
    guMtxXFMF((f32 (*)[4]) &spB0[0], 0.0f, 0.0f, temp_f20_29, &sp64, &sp68, &sp6C);
    temp_f0_43 = sp58 * arg1;
    sp54 = temp_f0_43;
    guRotateF((f32 (*)[4]) &sp70[0], temp_f0_43, 0.0f, 1.0f, 0.0f);
    guMtxXFMF((f32 (*)[4]) &sp70[0], sp64, sp68, sp6C, *D_global_asm_807F5DF0, &D_global_asm_807F5DF4, &D_global_asm_807F5DF8);
    temp_f0_67 = -sp54;
    sp4C = temp_f0_67;
    guRotateF((f32 (*)[4]) &sp70[0], temp_f0_67, 0.0f, 1.0f, 0.0f);
    guMtxXFMF((f32 (*)[4]) &sp70[0], sp64, sp68, sp6C, &D_global_asm_807F5DFC, &D_global_asm_807F5E00, &D_global_asm_807F5E04);
    guRotateF((f32 (*)[4]) &spB0[0], -sp58, 1.0f, 0.0f, 0.0f);
    guMtxXFMF((f32 (*)[4]) &spB0[0], 0.0f, 0.0f, temp_f20_29, &sp64, &sp68, &sp6C);
    guRotateF((f32 (*)[4]) &sp70[0], sp54, 0.0f, 1.0f, 0.0f);
    guMtxXFMF((f32 (*)[4]) &sp70[0], sp64, sp68, sp6C, &D_global_asm_807F5E08, &D_global_asm_807F5E0C, &D_global_asm_807F5E10);
    guRotateF((f32 (*)[4]) &sp70[0], sp4C, 0.0f, 1.0f, 0.0f);
    guMtxXFMF((f32 (*)[4]) &sp70[0], sp64, sp68, sp6C, &D_global_asm_807F5E14, &D_global_asm_807F5E18, &D_global_asm_807F5E1C);
    temp_f0_150 = temp_f20_29 / D_global_asm_807F5DF8;
    temp_f18_158 = D_global_asm_807F5DF0[0][0] * temp_f0_150;
    D_global_asm_807F5DF0[0][0] *= temp_f0_150;
    D_global_asm_807F5DF0[0][0] = temp_f18_158;
    D_global_asm_807F5DF8 = temp_f20_29;
    temp_f0_167 = temp_f20_29 / D_global_asm_807F5E04;
    D_global_asm_807F5DFC *= temp_f0_167;
    temp_f10_171 = D_global_asm_807F5E00;
    D_global_asm_807F5E00 = temp_f20_29;
    D_global_asm_807F5E00 = temp_f10_171 * temp_f0_167;
    temp_f0_179 = temp_f20_29 / D_global_asm_807F5E10;
    temp_f10_183 = D_global_asm_807F5E08 * temp_f0_179;
    D_global_asm_807F5E08 *= temp_f0_179;
    D_global_asm_807F5E08 = temp_f10_183;
    D_global_asm_807F5E10 = temp_f20_29;
    temp_f0_192 = temp_f20_29 / D_global_asm_807F5E1C;
    D_global_asm_807F5E14 *= temp_f0_192;
    temp_f6_196 = D_global_asm_807F5E18;
    D_global_asm_807F5E18 = temp_f20_29;
    D_global_asm_807F5E18 = temp_f6_196 * temp_f0_192;
}
#endif

extern f32 D_global_asm_807F5DF0[][3];

/*
void func_global_asm_8062A944(f32 arg0, f32 arg1, f32 arg2) {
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

void func_global_asm_8062FF10(f32 (*)[4], f32 (*)[4]);
extern f32 D_global_asm_807F5E20[][3];

void func_global_asm_8062AC68(void *arg0) {
    f32 sp98[4][4];
    f32 sp58[4][4];
    s32 i;

    guMtxL2F(sp98, arg0);
    func_global_asm_8062FF10(sp58, sp98);
    for (i = 0; i < 4; i++) {
        guMtxXFMF(sp58, D_global_asm_807F5DF0[i][0], D_global_asm_807F5DF0[i][1], D_global_asm_807F5DF0[i][2], &D_global_asm_807F5E20[i][0], &D_global_asm_807F5E20[i][1], &D_global_asm_807F5E20[i][2]);
    }
}

void func_global_asm_8062B220(GlobalASMStruct64 *);

void func_global_asm_8062AD28(f32 arg0, f32 arg1, f32 arg2, GlobalASMStruct64 *arg3, f32 *arg4) {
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
        func_global_asm_8062B220(var_s0);
        temp_fv0 = (((var_s0->unk20 * sp78[i]) + (var_s0->unk28 * sp64[i])) + (var_s0->unk30 * sp50[i])) + (0,var_s0)->unk38;
        if (temp_fv0 < 0.0) {
            func_global_asm_8062B194(var_s0);
            func_global_asm_8062B220(var_s0);
        }
    }
}

void func_global_asm_8062B194(GlobalASMStruct64 *arg0) {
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

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8062B220)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/func_global_asm_8062B220.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8062B220(GlobalASMStruct64 *arg0) {
    f64 temp_f0_21;
    f64 temp_f12_17;
    f64 temp_f14_43;
    f64 temp_f16_51;
    f64 temp_f18_49;
    f64 temp_f20_63;
    f64 temp_f22_71;
    f64 temp_f24_69;
    f64 temp_f2_29;
    s16 temp_a1_8;
    s16 temp_a2_10;
    s16 temp_a3_7;
    s16 temp_t0_6;
    s16 temp_t1_24;
    s16 temp_t2_23;
    s16 temp_t3_22;
    s16 temp_v0_11;
    s16 temp_v1_9;

    temp_t0_6 = arg0->unk8;
    temp_a3_7 = arg0->unk10;
    temp_a1_8 = arg0->unkE;
    temp_v1_9 = arg0->unkA;
    temp_a2_10 = arg0->unk2;
    temp_v0_11 = arg0->unk4;
    temp_f12_17 = (f64) temp_t0_6;
    temp_f0_21 = (f64) temp_a1_8;
    temp_t3_22 = arg0->unkC;
    temp_t2_23 = arg0->unk6;
    temp_t1_24 = arg0->unk0;
    temp_f2_29 = (f64) temp_a2_10;
    temp_f14_43 = (f64) temp_a3_7;
    arg0->unk20 = ((f64) (temp_v0_11 - temp_v1_9) * temp_f0_21) + ((temp_f2_29 * (f64) (temp_v1_9 - temp_a3_7)) + (temp_f12_17 * (f64) (temp_a3_7 - temp_v0_11)));
    temp_f18_49 = (f64) temp_v1_9;
    temp_f16_51 = (f64) temp_v0_11;
    temp_f20_63 = (f64) temp_t3_22;
    arg0->unk28 = ((f64) (temp_t1_24 - temp_t2_23) * temp_f14_43) + ((temp_f16_51 * (f64) (temp_t2_23 - temp_t3_22)) + (temp_f18_49 * (f64) (temp_t3_22 - temp_t1_24)));
    temp_f24_69 = (f64) temp_t2_23;
    temp_f22_71 = (f64) temp_t1_24;
    arg0->unk30 = ((f64) (temp_a2_10 - temp_t0_6) * temp_f20_63) + ((temp_f22_71 * (f64) (temp_t0_6 - temp_a1_8)) + (temp_f24_69 * (f64) (temp_a1_8 - temp_a2_10)));
    arg0->unk38 = -((((temp_f2_29 * temp_f18_49) - (temp_f16_51 * temp_f12_17)) * temp_f20_63) + ((temp_f22_71 * ((temp_f12_17 * temp_f14_43) - (temp_f0_21 * temp_f18_49))) + (temp_f24_69 * ((temp_f0_21 * temp_f16_51) - (temp_f2_29 * temp_f14_43)))));
}
#endif

/*
// D'oh, temp variables I guess?
void func_global_asm_8062B220(GlobalASMStruct64 *arg0) {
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

void func_global_asm_8062B3C4(Struct8062F420 *arg0, s32 *arg1) {
    s32 i;
    do {
        if (!arg0) {
            break;
        }
        for (i = 0; i < arg0->unkC5; i++) {
            func_global_asm_8063C3C0(arg0->unk70[i]);
            if (*arg1 < arg0->unkAC[i] + 1) {
                *arg1 = arg0->unkAC[i] + 1;
            }
        }
        func_global_asm_8062B3C4(arg0->unk0, arg1);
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

void func_global_asm_8062B478(s32 arg0) {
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

void func_global_asm_8062B630(s16 arg0, u8 arg1) {
    D_global_asm_807F5FB8[arg0].unk8C = arg1;
}

// Matrix stuff
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8062B660)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/func_global_asm_8062B660.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8062B660(void) {
    f32 temp_f0_76;
    f32 var_f0_41;
    f32 var_f2_53;
    f32 var_f2_86;
    s32 var_s0_34;
    s32 var_s1_22;
    void *var_v0_40;
    void *var_v0_85;

    D_global_asm_807F5FC0 = 0;
    var_s1_22 = 0;
    if (D_global_asm_807F5FBC > 0) {
        var_s0_34 = 0;
        do {
            var_v0_40 = D_global_asm_807F5FB8 + var_s0_34;
            var_f0_41 = M2C_FIELD(var_v0_40, f32 *, 0x80);
            if ((f64) var_f0_41 != 0.0) {
                if (D_global_asm_807F6C28 != 0) {
                    var_f2_53 = var_f0_41 * 3.0f;
                } else {
                    var_f2_53 = var_f0_41;
                }
                guTranslate(&D_global_asm_807F5FB8[var_s1_22].unk0[D_global_asm_807444FC], 0.0f, var_f2_53, 0.0f);
                var_v0_40 = D_global_asm_807F5FB8 + var_s0_34;
                var_f0_41 = M2C_FIELD(var_v0_40, f32 *, 0x80);
            }
            if (var_f0_41 != M2C_FIELD(var_v0_40, f32 *, 0x84)) {
                D_global_asm_807F5FC0 = 1;
                temp_f0_76 = M2C_FIELD(var_v0_40, f32 *, 0x80);
                if (temp_f0_76 < M2C_FIELD(var_v0_40, f32 *, 0x84)) {
                    M2C_FIELD(var_v0_40, f32 *, 0x80) = (f32) (temp_f0_76 + M2C_FIELD(var_v0_40, f32 *, 0x88));
                    var_v0_85 = D_global_asm_807F5FB8 + var_s0_34;
                    var_f2_86 = M2C_FIELD(var_v0_85, f32 *, 0x84);
                    if (var_f2_86 < M2C_FIELD(var_v0_85, f32 *, 0x80)) {
                        goto block_12;
                    }
                } else {
                    M2C_FIELD(var_v0_40, f32 *, 0x80) = (f32) (temp_f0_76 - M2C_FIELD(var_v0_40, f32 *, 0x88));
                    var_v0_85 = D_global_asm_807F5FB8 + var_s0_34;
                    var_f2_86 = M2C_FIELD(var_v0_85, f32 *, 0x84);
                    if (M2C_FIELD(var_v0_85, f32 *, 0x80) < var_f2_86) {
block_12:
                        M2C_FIELD(var_v0_85, f32 *, 0x80) = var_f2_86;
                    }
                }
            }
            var_s1_22 += 1;
            var_s0_34 += 0x90;
        } while (var_s1_22 < D_global_asm_807F5FBC);
    }
}
#endif

f32 func_global_asm_8062B840(s8 arg0) {
    return D_global_asm_807F5FB8[arg0].unk80;
}

void func_global_asm_8062B86C(s32 arg0, f32 arg1, f32 arg2) {
    D_global_asm_807F5FB8[arg0].unk84 = arg1;
    D_global_asm_807F5FB8[arg0].unk88 = arg2;
}

void func_global_asm_8062B8A4(s32 arg0, f32 arg1, f32 arg2) {
    D_global_asm_807F5FB8[arg0].unk84 += arg1;
    D_global_asm_807F5FB8[arg0].unk88 = arg2;
}

void func_global_asm_8062B8E4(f32 *arg0) {
    s32 temp_t0;
    s32 i;

    temp_t0 = D_global_asm_807F5FBC;
    for (i = 0; i < temp_t0; i++) {
        arg0[i] = D_global_asm_807F5FB8[i].unk84;
    }
}

void func_global_asm_8062BA0C(f32 *arg0) {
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

void *func_global_asm_8062BA74(Struct8062BA74_1 *arg0) {
    Struct8062BA74_2 *temp_v0;

    if (arg0 == NULL) {
        return NULL;
    }
    temp_v0 = malloc(sizeof(Struct8062BA74_2));
    temp_v0->unk4 = 0;
    temp_v0->unk8 = 0;
    temp_v0->unk1 = 3;
    temp_v0->unkC = func_global_asm_8062BA74(arg0->unk0);
    temp_v0->unk10 = func_global_asm_8062BA74(arg0->unk4);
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

void func_global_asm_8062BB2C(Struct8062BB2C_arg0 *arg0, Struct8062BB2C_arg1 *arg1, u8 arg2);

void func_global_asm_8062BAE4(void) {
    func_global_asm_8063B4A4();
    func_global_asm_8062BB2C(D_global_asm_807F5DE4, D_global_asm_807F5E60, 1);
    func_global_asm_8063B758();
    func_global_asm_80641A78();
}

void func_global_asm_8063B4C0(Chunk14*, u8);

void func_global_asm_8062BB2C(Struct8062BB2C_arg0 *arg0, Struct8062BB2C_arg1 *arg1, u8 arg2) {
    Struct8062BB2C_arg1_unk4 *next;
    Struct8062BB2C_arg1_unk4 *current;

    if (arg0 != NULL) {
        switch (arg1->unk1) {
            case 3:
                // fake match
                func_global_asm_8062BB2C(arg0->unk0, arg1->unkC, arg2 * 0);
                func_global_asm_8062BB2C(arg0->unk4, arg1->unk10, 0);
                break;
            default:
                switch (arg0->unkB8) {
                    case 2:
                        func_global_asm_80652B04();
                        break;
                    case 1:
                        current = arg1->unk4;
                        while (current != NULL) {
                            next = current->unk14;
                            func_global_asm_8063B4C0(current, arg2);
                            current = next;
                        }
                        break;
                    case 0:
                        switch (arg1->unk1) {
                            case 1:
                            case 2:
                                if (arg1->unk0 != 0) {
                                    func_global_asm_8062BB2C(arg0->unk4, arg1->unk10, arg2);
                                    func_global_asm_8062BB2C(arg0->unk0, arg1->unkC, 0);
                                } else {
                                    func_global_asm_8062BB2C(arg0->unk0, arg1->unkC, arg2);
                                    func_global_asm_8062BB2C(arg0->unk4, arg1->unk10, 0);
                                }
                                break;
                            case 0:
                                if (arg1->unk0 != 0) {
                                    func_global_asm_8062BB2C(arg0->unk0, arg1->unkC, arg2);
                                    func_global_asm_8062BB2C(arg0->unk4, arg1->unk10, arg2);
                                } else {
                                    func_global_asm_8062BB2C(arg0->unk4, arg1->unk10, arg2);
                                    func_global_asm_8062BB2C(arg0->unk0, arg1->unkC, arg2);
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

u8 func_global_asm_8062BDB0(s32 arg0, Struct8062BDB0_arg1 *arg1, Struct8062BDB0_arg2 *arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);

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

u8 func_global_asm_8062BCC8(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    u8 var_s1;
    Struct807F5FF4 *var_s0;

    var_s1 = func_global_asm_8062BDB0(arg0, D_global_asm_807F5DE4, D_global_asm_807F5E60, arg1, arg2, arg3, arg4);
    var_s0 = D_global_asm_807F5FF4;
    while (var_s0 != NULL) {
        if (var_s0->unk24 == 1) {
            var_s1 |= func_global_asm_80668E9C(arg0, var_s0->unk1E, arg1, arg2, arg3, arg4);
        }
        var_s0 = var_s0->unk14;
    }
    return var_s1;
}

u8 func_global_asm_8062BDB0(s32 arg0, Struct8062BDB0_arg1 *arg1, Struct8062BDB0_arg2 *arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6) {
    u8 var_s1;
    u8 new_var;
    Struct8062BDB0_arg2_unk4 *var_s0;

    var_s1 = 0;
    switch (arg1->unkB8) {
        case 2:
            return func_global_asm_80652BC8(arg0, arg3, arg4, arg5, arg6);
        case 1:
            var_s0 = arg2->unk4;
            if (var_s0 != NULL) {
                do {
                    if (var_s0->unk24 == 1) {
                        var_s1 |= func_global_asm_80668E9C(arg0, var_s0->unk1E, arg3, arg4, arg5, arg6);
                    }
                    var_s0 = var_s0->unk14;
                } while (var_s0 != NULL);
            }
            return var_s1;
        case 0:
            var_s1 |= func_global_asm_8062BDB0(arg0, arg1->unk0, arg2->unkC, arg3, arg4, arg5, arg6);
            new_var = func_global_asm_8062BDB0(arg0, arg1->unk4, arg2->unk10, arg3, arg4, arg5, arg6);
            return var_s1 | new_var;
    }
    return 0;
}

Gfx *func_global_asm_8062C29C(Gfx *dl, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9);
extern u8 D_global_asm_80750AB4;
extern u8 D_global_asm_807F5FED;

Gfx *func_global_asm_8062BF24(Gfx *dl, s32 arg1) {
    Struct80750948* temp_v0_2;
    u8 temp_s4;
    s32 i;

    func_global_asm_8062C1C0(arg1);
    gDPPipeSync(dl++);
    if (D_global_asm_807F5FED != 0) {
        gDPPipelineMode(dl++, G_PM_1PRIMITIVE);
    } else {
        gDPPipelineMode(dl++, G_PM_NPRIMITIVE);
    }
    for (i = 0; i < D_global_asm_80750AB4; i++) {
        if (character_change_array[i].does_player_exist) {
            cc_player_index = i;
            dl = func_global_asm_8062C29C(dl,
                character_change_array[i].unk21C,
                character_change_array[i].unk220,
                character_change_array[i].unk224,
                character_change_array[i].unk234,
                character_change_array[i].unk238,
                character_change_array[i].unk23C,
                character_change_array[i].unk28C,
                character_change_array[i].unk280 * func_global_asm_8062A850(),
                character_change_array[i].far
            );
            D_global_asm_807F5FEC = 0;
        }
        if ((character_change_array[i].does_player_exist == 0) || (character_change_array[i].unk2EA != 0)) {
            temp_s4 = character_change_array[i].playerPointer->shadow_opacity;
            temp_v0_2 = func_global_asm_806C7C94(i);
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
    func_global_asm_8062C22C();
    gDPPipeSync(dl++);
    return dl;
}

void func_global_asm_8062C1C0(s32 arg0) {
    func_global_asm_8065EFF0();
    func_global_asm_8062D3E4(D_global_asm_807F5FF4);
    func_global_asm_8063039C();
    if (D_global_asm_807F6C28 == 0) {
        func_global_asm_8062EE48(0xFF);
    }
    func_global_asm_8065214C();
    func_global_asm_8065A884();
    func_global_asm_8065F614();
    D_global_asm_807F5FEC = 1;
}

void func_global_asm_8062C22C(void) {
    if (D_global_asm_807F6C28 != 0) {
        func_global_asm_80655BF0();
        func_global_asm_8062EFA0();
        func_global_asm_80655AD0();
        func_global_asm_80653FA4();
        func_global_asm_80653B70(0);
    }
    func_global_asm_8063C450();
    func_global_asm_8062B660();
    func_global_asm_80636C00();
    func_global_asm_806364C4();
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

void func_global_asm_8062C99C(CharacterChange250 *, s32, s32, s32, s32);
Gfx *func_global_asm_8062CA70(Gfx *, Struct8062CA70_arg1 *, Struct8062CA70_arg2 *, f32, f32, f32, s32);
void func_global_asm_8062D620(s32, s32, s32, f32, f32, f32, s32, s32, s32);
s32 *func_global_asm_8070835C(Gfx *, u8);
s32 *func_global_asm_80722294(void *, Actor *, s16);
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

void func_global_asm_8062F420(Struct8062F420 *arg0, s32 arg1, s32 arg2);

Gfx *func_global_asm_8062C29C(Gfx *dl, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    s32 pad[25];
    Gfx *temp_s3;

    temp_s3 = &character_change_array[cc_player_index].unk1F0[D_global_asm_807444FC];
    D_global_asm_807F5E64 = 0;
    D_global_asm_807F5FB4 = arg7;
    D_global_asm_807F5FB0 = arg8;
    D_global_asm_807F5FAC = arg9;
    D_global_asm_807F5FA8 = D_global_asm_807F5FAC;
    D_global_asm_807F5FE0 = func_global_asm_80612D10(arg7 * 0.017453292f);
    D_global_asm_807F5FE0 = (((D_global_asm_807F5FE0 - D_global_asm_807F5FDC) * 3.0) + D_global_asm_807F5FDC);
    func_global_asm_8062DB70(arg1, arg2, arg3, arg4, arg5, arg6);
    func_global_asm_8062A944(D_global_asm_807F5FB4, D_global_asm_807F5FB0, D_global_asm_807F5FA8);
    func_global_asm_8062AC68(&character_change_array[cc_player_index].unk8[D_global_asm_807444FC]);
    func_global_asm_8062AD28(arg1, arg2, arg3, &D_global_asm_807F5E68, &D_global_asm_807F5E20);
    func_global_asm_8062D620(D_global_asm_807F5DE4, D_global_asm_807F5E60, D_global_asm_807F5FF0, arg1, arg2, arg3, 0, !D_global_asm_807F5FEC, (D_global_asm_80750AB4 >= 2));
    gSPSegment(dl++, 0x06, osVirtualToPhysical(D_global_asm_807F5DE8));
    gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
    dl = func_global_asm_80722294(dl, character_change_array[cc_player_index].playerPointer, cc_player_index);
    gSPSegment(dl++, 0x05, osVirtualToPhysical(temp_s3));
    gDPSetHilite1Tile(temp_s3++, G_TX_RENDERTILE, &character_change_array[cc_player_index].unk1D0[D_global_asm_807444FC], 32, 32);
    gSPEndDisplayList(temp_s3++);
    func_global_asm_8062C99C(&character_change_array[cc_player_index].unk250[D_global_asm_807444FC], character_change_array[cc_player_index].unk270[0], character_change_array[cc_player_index].unk270[1], character_change_array[cc_player_index].unk270[2], character_change_array[cc_player_index].unk270[3]);
    gSPPerspNormalize(dl++, character_change_array[cc_player_index].unk188);
    gSPViewport(dl++, osVirtualToPhysical(&character_change_array[cc_player_index].unk250[D_global_asm_807444FC]));
    gDPSetScissorFrac(dl++, G_SC_NON_INTERLACE, character_change_array[cc_player_index].unk270[0] * 4.0f, character_change_array[cc_player_index].unk270[1] * 4.0f, character_change_array[cc_player_index].unk270[2] * 4.0f, character_change_array[cc_player_index].unk270[3] * 4.0f);
    gSPLookAt(dl++, osVirtualToPhysical(&character_change_array[cc_player_index].unk190[D_global_asm_807444FC]));
    func_global_asm_80658E58(character_change_array[cc_player_index].unk270[0], character_change_array[cc_player_index].unk270[1], character_change_array[cc_player_index].unk270[2], character_change_array[cc_player_index].unk270[3]);
    dl = func_global_asm_8065919C(dl);
    dl = func_global_asm_8070835C(dl, cc_player_index);
    gSPMatrix(dl++, osVirtualToPhysical(&character_change_array[cc_player_index].unk88[D_global_asm_807444FC]), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(dl++, osVirtualToPhysical(&character_change_array[cc_player_index].unk8[D_global_asm_807444FC]), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    dl = func_global_asm_8062CA70(dl, D_global_asm_807F5DE4, D_global_asm_807F5E60, arg1, arg2, arg3, global_properties_bitfield);
    gDPPipeSync(dl++);
    return dl;
}

void func_global_asm_8062C99C(CharacterChange250 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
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
Gfx *func_global_asm_8062CA0C(Gfx *dl, f32 arg1, f32 arg2, f32 arg3) {
    D_global_asm_807F6009 = 0xFF;
    return func_global_asm_80630B70(dl, D_global_asm_807F5FF8, arg1, arg2, arg3, 0x30030, -1, 0);
}

// Displaylist stuff, close
#if 1 // NMDRAFT func_global_asm_8062CA70
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/func_global_asm_8062CA70.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
Gfx *func_global_asm_8062CA70(Gfx *arg0, Struct8062CA70_arg1 *arg1, Struct8062CA70_arg2 *arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6) {
    Gfx *sp80;
    Gfx *sp7C;
    Gfx *sp78;
    Gfx *sp74;
    Gfx *sp70;
    Gfx *sp6C;
    Gfx *sp68;
    Gfx *sp60;
    s32 sp54;
    Gfx *temp_s2_189;
    Gfx *temp_s2_66;
    Gfx *temp_v0_164;
    Gfx *temp_v0_177;
    Gfx *temp_v0_204;
    Gfx *temp_v0_87;
    Gfx *temp_v1_104;
    Gfx *temp_v1_117;
    Gfx *temp_v1_130;
    Gfx *temp_v1_143;
    Gfx *var_s2_15;
    Gfx *var_s2_180;
    Gfx *var_s2_91;
    Struct8062CA70_arg1 *var_s1_14;
    Struct8062CA70_arg2 *var_s0_13;
    s32 temp_t9_53;
    u8 temp_v0_32;
    u8 temp_v1_26;

    var_s0_13 = arg2;
    var_s1_14 = arg1;
    var_s2_15 = arg0;
loop_1:
loop_2:
    if (var_s1_14 == NULL) {

    } else {
        temp_v1_26 = var_s0_13->unk1;
        if (temp_v1_26 == 3) {

        } else {
            temp_v0_32 = var_s1_14->unkB8;
            if (temp_v0_32 != 0) {
                if (temp_v0_32 != 1) {
                    if (temp_v0_32 == 2) {
                        var_s2_15 = func_global_asm_80655DD0(var_s2_15, var_s1_14, arg3, arg4, arg5, arg6);
                    }
                } else {
                    temp_t9_53 = arg6 & 0x10;
                    sp54 = temp_t9_53;
                    D_global_asm_807F5E64 += var_s1_14->unk6E;
                    if (temp_t9_53 != 0) {
                        var_s2_15->words.w0 = 0xDB060018;
                        sp80 = var_s2_15;
                        temp_s2_66 = var_s2_15 + 8;
                        var_s2_15->words.w1 = osVirtualToPhysical(D_global_asm_807F5DE8);
                        M2C_FIELD(var_s2_15, s32 *, 8) = 0xDB06001C;
                        sp7C = temp_s2_66;
                        temp_s2_66->words.w1 = osVirtualToPhysical(D_global_asm_807F5DEC);
                        temp_v0_87 = func_global_asm_8062EDA8(func_global_asm_806592B4(func_global_asm_8062CEA8(temp_s2_66 + 8, var_s1_14, 1U)), 0xFFU);
                        var_s2_91 = temp_v0_87;
                        if (var_s1_14->unk8 != -1) {
                            temp_v0_87->words.w0 = 0xDE000000;
                            sp78 = temp_v0_87;
                            var_s2_91 = temp_v0_87 + 8;
                            sp78->words.w1 = osVirtualToPhysical((void *) var_s1_14->unk8);
                        }
                        temp_v1_104 = var_s2_91;
                        if (var_s1_14->unkC != -1) {
                            temp_v1_104->words.w0 = 0xDE000000;
                            sp74 = temp_v1_104;
                            var_s2_91 += 8;
                            temp_v1_104->words.w1 = osVirtualToPhysical((void *) var_s1_14->unkC);
                        }
                        temp_v1_117 = var_s2_91;
                        if (var_s1_14->unk14 != -1) {
                            temp_v1_117->words.w0 = 0xDE000000;
                            sp70 = temp_v1_117;
                            var_s2_91 += 8;
                            temp_v1_117->words.w1 = osVirtualToPhysical((void *) var_s1_14->unk14);
                        }
                        temp_v1_130 = var_s2_91;
                        if (var_s1_14->unk10 != -1) {
                            temp_v1_130->words.w0 = 0xDE000000;
                            sp6C = temp_v1_130;
                            var_s2_91 += 8;
                            temp_v1_130->words.w1 = osVirtualToPhysical((void *) var_s1_14->unk10);
                        }
                        temp_v1_143 = var_s2_91;
                        if (var_s1_14->unk18 != -1) {
                            temp_v1_143->words.w0 = 0xDE000000;
                            sp68 = temp_v1_143;
                            var_s2_91 += 8;
                            temp_v1_143->words.w1 = osVirtualToPhysical((void *) var_s1_14->unk18);
                        }
                        var_s2_15 = func_global_asm_8062CEA8(var_s2_91, var_s1_14, 2U);
                    }
                    temp_v0_164 = func_global_asm_8065D994(func_global_asm_8063A968(var_s2_15, var_s0_13->unk8), -1);
                    D_global_asm_807F6009 = 0xFF;
                    temp_v0_177 = func_global_asm_80630B70(temp_v0_164, (Struct80630B70 *) var_s0_13->unk4, arg3, arg4, arg5, arg6, -1, 0U);
                    var_s2_180 = temp_v0_177;
                    if (sp54 != 0) {
                        temp_v0_177->words.w0 = 0xDB060018;
                        temp_s2_189 = temp_v0_177 + 8;
                        temp_v0_177->words.w1 = osVirtualToPhysical(D_global_asm_807F5DE8);
                        M2C_FIELD(temp_v0_177, s32 *, 8) = 0xDB06001C;
                        sp60 = temp_s2_189;
                        temp_s2_189->words.w1 = osVirtualToPhysical(D_global_asm_807F5DEC);
                        temp_v0_204 = func_global_asm_8062CEA8(temp_s2_189 + 8, var_s1_14, 3U);
                        temp_v0_204->words.w0 = 0xE7000000;
                        var_s2_180 = temp_v0_204 + 8;
                        temp_v0_204->words.w1 = 0;
                    }
                    var_s2_15 = func_global_asm_80630B70(var_s2_180, (Struct80630B70 *) D_global_asm_807F5FFC, arg3, arg4, arg5, arg6, -1, 0U);
                }
            } else if (temp_v1_26 != 0) {
                if ((temp_v1_26 == 1) || (temp_v1_26 == 2)) {
                    if (var_s0_13->unk0 != 0) {
                        var_s1_14 = var_s1_14->unk4;
                        var_s0_13 = var_s0_13->unk10;
                    } else {
                        var_s1_14 = var_s1_14->unk0;
                        var_s0_13 = var_s0_13->unkC;
                    }
                    goto loop_2;
                }
            } else {
                if (var_s0_13->unk0 != 0) {
                    var_s2_15 = func_global_asm_8062CA70(var_s2_15, var_s1_14->unk0, var_s0_13->unkC, arg3, arg4, arg5, arg6);
                    var_s1_14 = var_s1_14->unk4;
                    var_s0_13 = var_s0_13->unk10;
                } else {
                    var_s2_15 = func_global_asm_8062CA70(var_s2_15, var_s1_14->unk4, var_s0_13->unk10, arg3, arg4, arg5, arg6);
                    var_s1_14 = var_s1_14->unk0;
                    var_s0_13 = var_s0_13->unkC;
                }
                goto loop_1;
            }
        }
    }
    return var_s2_15;
}
#endif

Gfx *func_global_asm_8062CEA8(Gfx *, Struct8062CA70_arg1 *, u8);
Gfx *func_global_asm_8063A968(Gfx *, s32);
Gfx *func_global_asm_80655DD0(Gfx *, void *, f32, f32, f32, s32);
Gfx *func_global_asm_8065D994(Gfx *, s32);
extern s32 D_global_asm_807F5FFC;

/*
Gfx *func_global_asm_8062CA70(Gfx *dl, Struct8062CA70_arg1 *arg1, Struct8062CA70_arg2 *arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6) {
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
            dl = func_global_asm_80655DD0(dl, arg1, arg3, arg4, arg5, arg6);
            break;
        case 1:
            D_807F5E64 += arg1->unk6E;
            if (arg6 & 0x10) {
                gSPSegment(dl++, 0x06, osVirtualToPhysical(D_807F5DE8));
                gSPSegment(dl++, 0x07, osVirtualToPhysical(D_807F5DEC));
                dl = func_global_asm_8062CEA8(dl, arg1, 1);
                dl = func_global_asm_806592B4(dl);
                dl = func_global_asm_8062EDA8(dl, 0xFFU);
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
                dl = func_global_asm_8062CEA8(dl, arg1, 2);
            }
            dl = func_global_asm_8063A968(dl, arg2->unk8);
            dl = func_global_asm_8065D994(dl, -1);
            D_global_asm_807F6009 = 0xFF;
            dl = func_global_asm_80630B70(dl, arg2->unk4, arg3, arg4, arg5, arg6, -1, 0);
            if (arg6 & 0x10) {
                gSPSegment(dl++, 0x06, osVirtualToPhysical(D_807F5DE8));
                gSPSegment(dl++, 0x07, osVirtualToPhysical(D_807F5DEC));
                dl = func_global_asm_8062CEA8(dl, arg1, 3);
                gDPPipeSync(dl++);
            }
            dl = func_global_asm_80630B70(dl, D_global_asm_807F5FFC, arg3, arg4, arg5, arg6, -1, 0);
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
                        dl = func_global_asm_8062CA70(dl, arg1->unk0, arg2->unkC, arg3, arg4, arg5, arg6);
                        arg1 = arg1->unk4;
                        arg2 = arg2->unk10;
                    } else {
                        dl = func_global_asm_8062CA70(dl, arg1->unk4, arg2->unk10, arg3, arg4, arg5, arg6);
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

Gfx *func_global_asm_8062CEA8(Gfx *dl, Struct8062CA70_arg1 *arg1, u8 arg2) {
    s32 i;
    u8 temp_v1;

    for (i = 0; i < arg1->unkC5; i++) {
        if ((arg1->unkB9[i] == arg2) && (((arg1->unk88[i] == -1)) || (func_global_asm_80652EBC(arg1->unk88[i])))) {
            dl = func_global_asm_8063C418(dl, arg1->unk70[i]);
            gSPClearGeometryMode(dl++, G_CULL_BACK);
            temp_v1 = arg1->unkAC[i];
            if ((D_global_asm_807F5FB8[temp_v1].unk80 != 0.0) && (D_global_asm_807F5FB8[temp_v1].unk8C)) {
                gSPMatrix(dl++, osVirtualToPhysical(&D_global_asm_807F5FB8[temp_v1].unk0[D_global_asm_807444FC]), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
                gSPDisplayList(dl++, osVirtualToPhysical(arg1->unk1C[i]));
                gSPPopMatrix(dl++, G_MTX_MODELVIEW);
            } else {
                gSPDisplayList(dl++, osVirtualToPhysical(arg1->unk1C[i]));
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

u8 func_global_asm_8062D0CC(Struct8062D0CC_arg0 *arg0, Struct8062D0CC_arg1 *arg1, PropModel *arg2, u8 arg3);

void func_global_asm_8062D094(PropModel *arg0, u8 arg1) {
    func_global_asm_8062D0CC(D_global_asm_807F5DE4, D_global_asm_807F5E60, arg0, arg1);
}

u8 func_global_asm_8062D0CC(Struct8062D0CC_arg0 *arg0, Struct8062D0CC_arg1 *arg1, PropModel *arg2, u8 arg3) {
    u8 temp;
    s8 sp26;

    sp26 = 0;
    if (arg0 == NULL) {
        return 0;
    }
    switch (arg0->unkB8) {
        case 2:
            func_global_asm_806524A0(arg2, arg3);
            return 1;
        case 1:
            func_global_asm_806307CC(arg1->unk4, arg2, 0, arg3, &sp26);
            return sp26;
        case 0:
            if (func_global_asm_8062D0CC(arg0->unk0, arg1->unkC, arg2, arg3) != 0) {
                return 1;
            }
            return func_global_asm_8062D0CC(arg0->unk4, arg1->unk10, arg2, arg3);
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

void func_global_asm_8062D1E0(Struct8062D1E0_arg0 *arg0, Struct8062D1E0_arg1 *arg1);

void func_global_asm_8062D1A8(void) {
    if (!gameIsInDKTVMode()) {
        func_global_asm_8062D1E0(D_global_asm_807F5DE4, D_global_asm_807F5E60);
    }
}

void func_global_asm_8062D1E0(Struct8062D1E0_arg0 *arg0, Struct8062D1E0_arg1 *arg1) {
    do {
        if (!arg0) {
            break;
        }
        switch (arg0->unkB8) {
            default:
                return;
            case 2:
                func_global_asm_8065297C();
                return;
            case 1:
                func_global_asm_806323C0(arg1->unk4);
                return;
            case 0:
                func_global_asm_8062D1E0(arg0->unk0, arg1->unkC);
                arg0 = arg0->next;
                arg1 = arg1->unk10;
                break;
        }
    } while (TRUE);
}

// TODO: Any cleanup possible for this?
void func_global_asm_8062D26C(Actor *arg0) {
    s32 sp1C;

    func_global_asm_80630588(0, arg0, 1, ((u8*)&sp1C+3));
    func_global_asm_8062D2AC(arg0, &sp1C, 1);
}

u8 func_global_asm_8062D2F0(Struct8062D0CC_arg0 *arg0, Struct8062D0CC_arg1 *arg1, PropModel *arg2, s32 arg3, u8 arg4);

u8 func_global_asm_8062D2AC(void *arg0, void *arg1, u8 arg2) {
    return func_global_asm_8062D2F0(D_global_asm_807F5DE4, D_global_asm_807F5E60, arg0, arg1, arg2);
}

u8 func_global_asm_8062D2F0(Struct8062D0CC_arg0 *arg0, Struct8062D0CC_arg1 *arg1, PropModel *arg2, s32 arg3, u8 arg4) {
    u8 sp27;

    if (arg0 == NULL) {
        return FALSE;
    }
    switch (arg0->unkB8) {
        case 2:
            return func_global_asm_80652594(arg2, arg3, arg4);
        case 1:
            arg1->unk4 = func_global_asm_80630588(arg1->unk4, arg2, 0, &sp27);
            return sp27;
        case 0:
            if (func_global_asm_8062D2F0(arg0->unk0, arg1->unkC, arg2, arg3, arg4)) {
                if (arg4 == 0) {
                    return TRUE;
                }
            }
            return func_global_asm_8062D2F0(arg0->unk4, arg1->unk10, arg2, arg3, arg4);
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

void func_global_asm_8062D414(Struct8062D414_arg0 *arg0, Struct8062D414_arg1 *arg1, Chunk14 *arg2);

void func_global_asm_8062D3E4(void *arg0) {
    func_global_asm_8062D414(D_global_asm_807F5DE4, D_global_asm_807F5E60, arg0);
}

s32 func_global_asm_8062E898(void *, void *, f32, f32, f32);
void func_global_asm_80652374(Chunk14 *);

// Arg0 might be map model
void func_global_asm_8062D414(Struct8062D414_arg0 *arg0, Struct8062D414_arg1 *arg1, Chunk14 *arg2) {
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
                    func_global_asm_80652374(arg2);
                    arg2 = arg2->next;
                }
                break;
            case 1:
                while (arg2 != NULL) {
                    arg1->unk4 = func_global_asm_806303C4(arg1->unk4, arg2->unk24, arg2->unk0, arg2->unk4, arg2->unk8, arg2->unkC, arg2->unk1C, arg2->unk1E, arg2->unk22, arg2->unk20, 0);
                    arg2 = arg2->next;
                }
                break;
            case 0:
                while (arg2 != NULL) {
                    if (func_global_asm_8062E898(arg0, &sp5A, arg2->unk4, arg2->unk8, arg2->unkC) != 0) {
                        var_s2 = func_global_asm_806303C4(var_s2, arg2->unk24, arg2->unk0, arg2->unk4, arg2->unk8, arg2->unkC, arg2->unk1C, arg2->unk1E, arg2->unk22, arg2->unk20, 0);
                    } else {
                        var_s1 = func_global_asm_806303C4(var_s1, arg2->unk24, arg2->unk0, arg2->unk4, arg2->unk8, arg2->unkC, arg2->unk1C, arg2->unk1E, arg2->unk22, arg2->unk20, 0);
                    }
                    arg2 = arg2->next;
                }
                func_global_asm_8062D414(arg0->unk0, arg1->unkC, var_s1);
                func_global_asm_8062D414(arg0->unk4, arg1->unk10, var_s2);
                func_global_asm_806306D0(var_s1);
                func_global_asm_806306D0(var_s2);
                break;
        }
    }
}

#if 1 // NMDRAFT func_global_asm_8062D620
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/func_global_asm_8062D620.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80630890(s32, f32, f32, f32, M2C_UNK *); /* extern */

void func_global_asm_8062D620(s32 arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    M2C_UNK sp58;
    M2C_UNK sp56;
    Chunk14 *temp_v0_112;
    Chunk14 *temp_v0_120;
    Chunk14 *var_s2_13;
    Chunk14 *var_s3_15;
    s32 var_s0_8;
    u8 temp_v0_240;
    u8 temp_v0_28;

    var_s0_8 = arg2;
    var_s2_13 = NULL;
    var_s3_15 = NULL;
    if (arg0 != 0) {
        if ((u8) arg6 == 0) {
            func_global_asm_8062DAF4((Struct8062DAF4 *) arg0, arg3, arg4, arg5);
            if (M2C_ERROR(/* Read from unset register $v0 */) == 0) {
                M2C_FIELD(arg1, u8 *, 1) = 3U;
                return;
            }
        }
        temp_v0_28 = M2C_FIELD(arg0, u8 *, 0xB8);
        if (temp_v0_28 != 0) {
            if (temp_v0_28 != 1) {
                if (temp_v0_28 == 2) {
                    M2C_FIELD(arg1, u8 *, 1) = 0U;
                    func_global_asm_80653B80(arg3, arg4, arg5);
                    if ((u8) arg7 == 0) {
                        func_global_asm_806526E0((u8) arg8);
                        if (var_s0_8 != 0) {
                            do {
                                func_global_asm_80652374((Chunk14 *) var_s0_8);
                                var_s0_8 = M2C_FIELD(var_s0_8, s32 *, 0x14);
                            } while (var_s0_8 != 0);
                        }
                        func_global_asm_80652790((u8) arg8);
                        func_global_asm_80652858(arg3, arg4, arg5, (u8) arg8);
                        func_global_asm_80652A08(arg3, arg4, arg5, (u8) arg8);
                        D_global_asm_807F5FFC = func_global_asm_80630890(D_global_asm_807F5FFC, arg3, arg4, arg5, &sp58);
                    }
                }
            } else {
                M2C_FIELD(arg1, u8 *, 1) = 0U;
                if ((u8) arg7 == 0) {
                    func_global_asm_806307AC(M2C_FIELD(arg1, Chunk14 **, 4));
                    if (var_s0_8 != 0) {
                        do {
                            M2C_FIELD(arg1, Chunk14 **, 4) = func_global_asm_806303C4(M2C_FIELD(arg1, Chunk14 **, 4), M2C_FIELD(var_s0_8, u8 *, 0x24), M2C_FIELD(var_s0_8, PropModel **, 0), M2C_FIELD(var_s0_8, f32 *, 4), M2C_FIELD(var_s0_8, f32 *, 8), M2C_FIELD(var_s0_8, f32 *, 0xC), (s16) (s32) M2C_FIELD(var_s0_8, s16 *, 0x1C), (s16) (s32) M2C_FIELD(var_s0_8, s16 *, 0x1E), (u8) (s32) M2C_FIELD(var_s0_8, u8 *, 0x22), (s16) (s32) M2C_FIELD(var_s0_8, s16 *, 0x20), 0U);
                            var_s0_8 = M2C_FIELD(var_s0_8, s32 *, 0x14);
                        } while (var_s0_8 != 0);
                    }
                    temp_v0_112 = func_global_asm_8063070C(M2C_FIELD(arg1, Chunk14 **, 4));
                    M2C_FIELD(arg1, Chunk14 **, 4) = temp_v0_112;
                    temp_v0_120 = func_global_asm_80630890((s32) temp_v0_112, arg3, arg4, arg5, &sp58);
                    M2C_FIELD(arg1, Chunk14 **, 4) = temp_v0_120;
                    M2C_FIELD(arg1, s32 *, 8) = func_global_asm_8063A38C(temp_v0_120, NULL, arg3, arg4, arg5);
                    D_global_asm_807F5FFC = func_global_asm_80630890(D_global_asm_807F5FFC, arg3, arg4, arg5, &sp58);
                }
            }
        } else {
            if (var_s0_8 != 0) {
                do {
                    if (func_global_asm_8062E898((void *) arg0, &sp56, M2C_FIELD(var_s0_8, f32 *, 4), M2C_FIELD(var_s0_8, f32 *, 8), M2C_FIELD(var_s0_8, f32 *, 0xC)) != 0) {
                        var_s3_15 = func_global_asm_806303C4(var_s3_15, M2C_FIELD(var_s0_8, u8 *, 0x24), M2C_FIELD(var_s0_8, PropModel **, 0), M2C_FIELD(var_s0_8, f32 *, 4), M2C_FIELD(var_s0_8, f32 *, 8), M2C_FIELD(var_s0_8, f32 *, 0xC), (s16) (s32) M2C_FIELD(var_s0_8, s16 *, 0x1C), (s16) (s32) M2C_FIELD(var_s0_8, s16 *, 0x1E), (u8) (s32) M2C_FIELD(var_s0_8, u8 *, 0x22), (s16) (s32) M2C_FIELD(var_s0_8, s16 *, 0x20), 0U);
                    } else {
                        var_s2_13 = func_global_asm_806303C4(var_s2_13, M2C_FIELD(var_s0_8, u8 *, 0x24), M2C_FIELD(var_s0_8, PropModel **, 0), M2C_FIELD(var_s0_8, f32 *, 4), M2C_FIELD(var_s0_8, f32 *, 8), M2C_FIELD(var_s0_8, f32 *, 0xC), (s16) (s32) M2C_FIELD(var_s0_8, s16 *, 0x1C), (s16) (s32) M2C_FIELD(var_s0_8, s16 *, 0x1E), (u8) (s32) M2C_FIELD(var_s0_8, u8 *, 0x22), (s16) (s32) M2C_FIELD(var_s0_8, s16 *, 0x20), 0U);
                    }
                    var_s0_8 = M2C_FIELD(var_s0_8, s32 *, 0x14);
                } while (var_s0_8 != 0);
            }
            M2C_FIELD(arg1, u8 *, 0) = func_global_asm_8062E898((void *) arg0, arg1 + 1, arg3, arg4, arg5);
            if ((u8) arg6 != 0) {
                func_global_asm_8062D620(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg1, s32 *, 0xC), (s32) var_s2_13, arg3, arg4, arg5, (s32) (u8) arg6, (s32) (u8) arg7, (s32) (u8) arg8);
                func_global_asm_8062D620(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg1, s32 *, 0x10), (s32) var_s3_15, arg3, arg4, arg5, (s32) (u8) arg6, (s32) (u8) arg7, (s32) (u8) arg8);
            } else {
                temp_v0_240 = M2C_FIELD(arg1, u8 *, 1);
                if (temp_v0_240 != 0) {
                    if ((temp_v0_240 == 1) || (temp_v0_240 == 2)) {
                        if (M2C_FIELD(arg1, u8 *, 0) != 0) {
                            func_global_asm_8062D620(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg1, s32 *, 0x10), (s32) var_s3_15, arg3, arg4, arg5, (s32) (u8) arg6, (s32) (u8) arg7, (s32) (u8) arg8);
                        } else {
                            func_global_asm_8062D620(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg1, s32 *, 0xC), (s32) var_s2_13, arg3, arg4, arg5, (s32) (u8) arg6, (s32) (u8) arg7, (s32) (u8) arg8);
                        }
                    }
                } else {
                    func_global_asm_8062D620(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg1, s32 *, 0xC), (s32) var_s2_13, arg3, arg4, arg5, (s32) (u8) arg6, (s32) (u8) arg7, (s32) (u8) arg8);
                    func_global_asm_8062D620(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg1, s32 *, 0x10), (s32) var_s3_15, arg3, arg4, arg5, (s32) (u8) arg6, (s32) (u8) arg7, (s32) (u8) arg8);
                }
            }
            func_global_asm_806306D0(var_s2_13);
            func_global_asm_806306D0(var_s3_15);
        }
    }
}
#endif

typedef struct Struct8062DBDC {
    f64 unk0[8];
} Struct8062DBDC;

s32 func_global_asm_8062DBDC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, Struct8062DBDC *arg10);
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


void func_global_asm_8062DAF4(Struct8062DAF4 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    func_global_asm_8062DBDC(arg0->unkA0, arg0->unkA2, arg0->unkA4, arg0->unkA6, arg0->unkA8, arg0->unkAA, arg1, arg2, arg3, D_global_asm_807F5FA8, &D_global_asm_807F5E68);
}

extern f32 D_global_asm_807F5E50[4];

void func_global_asm_8062DB70(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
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
 
f32 func_global_asm_8062E040(s16, s16, s16, s16, s16, s16, f32, f32, f32); /* extern */
s32 func_global_asm_8062E1F8(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, Struct8062E1F8 *arg7);
extern f32 D_global_asm_807F5E50[];

#define macro_8062DBDC_IF(a0, a1, a2) ((a0 * D_global_asm_807F5E50[0]) + (a1 * D_global_asm_807F5E50[1]) + (a2 * D_global_asm_807F5E50[2])) + D_global_asm_807F5E50[3]

s32 func_global_asm_8062DBDC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, Struct8062DBDC *arg10) {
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

    if (var_a2 == FALSE && func_global_asm_8062E040(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8) < arg9) {
        return TRUE;
    }

    for (i = 0; i < 5; i++) {
        if (func_global_asm_8062E1F8(i, arg0, arg1, arg2, arg3, arg4, arg5, arg10)) {
            return TRUE;
        }
    }
    return FALSE;
}

f32 func_global_asm_8062E040(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, f32 arg6, f32 arg7, f32 arg8) {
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

void func_global_asm_8062E3B4(Struct8062E67C *arg0, f32 *arg1, s32 arg2, s32 *arg3, u8 arg4, f64 arg6, u8 arg8);

s32 func_global_asm_8062E1F8(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, Struct8062E1F8 *arg7) {
    Struct8062E1F8 *temp_a0;
    s32 pad[1];
    f32 sp88[4][4];
    s32 pad3[2];
    f32 sp40[4][4];
    s32 sp3C;
    s32 pad2;
    // The line below is the same as temp_a0 = &arg7[arg0]; but written explicitly which fixes regalloc.
    temp_a0 = (Struct8062E1F8 *)((u8 *)arg7 + (arg0 * sizeof(Struct8062E1F8)));
    func_global_asm_8062E3B4(temp_a0, &sp88, temp_a0->unk18, &sp3C, 0, arg1, 0);
    if (sp3C == 0) {
        return FALSE;
    }
    func_global_asm_8062E3B4(&sp88, &sp40, sp3C, &sp3C, 0, arg4, 1);
    if (sp3C == 0) {
        return FALSE;
    }
    func_global_asm_8062E3B4(&sp40, &sp88, sp3C, &sp3C, 1, arg2, 0);
    if (sp3C == 0) {
        return FALSE;
    }
    func_global_asm_8062E3B4(&sp88, &sp40, sp3C, &sp3C, 1, arg5, 1);
    if (sp3C == 0) {
        return FALSE;
    }
    func_global_asm_8062E3B4(&sp40, &sp88, sp3C, &sp3C, 2, arg3, 0);
    if (sp3C == 0) {
        return FALSE;
    }
    func_global_asm_8062E3B4(&sp88, &sp40, sp3C, &sp3C, 2, arg6, 1);
    if (sp3C != 0) {
        return TRUE;
    }
    return FALSE;
}


void func_global_asm_8062E67C(Struct8062E67C *arg0, Struct8062E67C *arg1, u8 arg2, f64 arg4, Struct8062E67C *arg6);

void func_global_asm_8062E3B4(Struct8062E67C *arg0, f32 *arg1, s32 arg2, s32 *arg3, u8 arg4, f64 arg6, u8 arg8) {
    s32 i;
    Struct8062E67C *prev;
    Struct8062E67C sp60;
    Struct8062E67C *cur;

    *arg3 = 0;
    prev = &arg0[arg2 - 1];
    for (i = 0; i < arg2; i++) {
        cur = &arg0[i];
        if (func_global_asm_8062E548((s16 *)cur, arg4, arg6, arg8)) {
            if (func_global_asm_8062E548((s16 *)prev, arg4, arg6, arg8)) {
                func_global_asm_8062E608(cur, arg3, (s32)arg1);
            } else {
                func_global_asm_8062E67C(prev, cur, arg4, arg6, &sp60);
                func_global_asm_8062E608(&sp60, arg3, (s32)arg1);
                func_global_asm_8062E608(cur, arg3, (s32)arg1);
            }
        } else if (func_global_asm_8062E548((s16 *)prev, arg4, arg6, arg8)) {
            func_global_asm_8062E67C(prev, cur, arg4, arg6, &sp60);
            func_global_asm_8062E608(&sp60, arg3, (s32)arg1);
        }
        prev = cur;
    }
}

s32 func_global_asm_8062E548(s16 *arg0, u8 arg1, f64 arg3, u8 arg4) {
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

void func_global_asm_8062E608(void *arg0, s32 *arg1, s32 arg2) {
    // TODO: sizeof()?
    memcpy((*arg1 * 6) + arg2, arg0, 6);
    *arg1 += 1;
    if (*arg1 >= 0xD) {
        raiseException(1, 0, 0, 0);
    }
}

void func_global_asm_8062E67C(Struct8062E67C *arg0, Struct8062E67C *arg1, u8 arg2, f64 arg4, Struct8062E67C *arg6) {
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

#if 1 // NMDRAFT func_global_asm_8062E898
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/func_global_asm_8062E898.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s8 func_global_asm_8062EBB8(f32, f32, f32);         /* extern */

s32 func_global_asm_8062E898(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 temp_f0_98;
    f32 temp_f10_112;
    f32 temp_f10_120;
    f32 temp_f10_46;
    f32 temp_f10_74;
    f32 temp_f14_18;
    f32 temp_f16_17;
    f32 temp_f18_16;
    f32 temp_f4_114;
    f32 temp_f4_125;
    f32 temp_f4_25;
    f32 temp_f4_54;
    f32 temp_f4_77;
    f32 temp_f6_39;
    f32 temp_f6_62;
    f32 temp_f6_83;
    f32 temp_f8_103;
    f32 temp_f8_117;
    f32 temp_f8_15;
    f32 temp_f8_32;
    f32 temp_f8_64;
    f32 temp_f8_75;
    f64 temp_f2_157;
    s32 var_v0_183;

    *arg1 = func_global_asm_8062EBB8(arg2, arg3, arg4);
    temp_f8_15 = M2C_FIELD(arg0, f32 *, 0x58);
    temp_f18_16 = M2C_FIELD(arg0, f32 *, 0x54);
    temp_f16_17 = M2C_FIELD(arg0, f32 *, 0x50);
    temp_f14_18 = M2C_FIELD(arg0, f32 *, 0x4C);
    sp28 = temp_f8_15;
    temp_f4_25 = (f32) (M2C_FIELD(arg0, s16 *, 0x60) - M2C_FIELD(arg0, s16 *, 0x5C));
    sp74 = temp_f4_25;
    temp_f8_32 = (f32) (M2C_FIELD(arg0, s16 *, 0x66) - M2C_FIELD(arg0, s16 *, 0x62));
    sp78 = temp_f8_32;
    temp_f6_39 = (f32) (M2C_FIELD(arg0, s16 *, 0x6C) - M2C_FIELD(arg0, s16 *, 0x68));
    sp7C = temp_f6_39;
    temp_f10_46 = (f32) (M2C_FIELD(arg0, s16 *, 0x5E) - M2C_FIELD(arg0, s16 *, 0x5C));
    sp68 = temp_f10_46;
    sp18 = temp_f4_25;
    temp_f4_54 = (f32) (M2C_FIELD(arg0, s16 *, 0x64) - M2C_FIELD(arg0, s16 *, 0x62));
    sp6C = temp_f4_54;
    sp1C = temp_f8_32;
    sp20 = temp_f6_39;
    temp_f6_62 = sp1C;
    sp1C = temp_f10_46;
    temp_f8_64 = (f32) (M2C_FIELD(arg0, s16 *, 0x6A) - M2C_FIELD(arg0, s16 *, 0x68));
    sp24 = temp_f6_62;
    sp2C = temp_f18_16;
    sp30 = temp_f16_17;
    sp34 = temp_f14_18;
    sp70 = temp_f8_64;
    sp20 = temp_f8_64;
    temp_f10_74 = (temp_f6_62 * temp_f8_64) - (temp_f4_54 * temp_f6_39);
    temp_f8_75 = sp1C;
    sp1C = temp_f4_54;
    temp_f4_77 = sp20;
    sp5C = temp_f10_74;
    sp20 = temp_f10_74;
    temp_f6_83 = (temp_f6_39 * temp_f8_75) - (temp_f4_77 * sp18);
    sp60 = temp_f6_83;
    sp64 = (sp18 * temp_f4_54) - (temp_f8_75 * sp24);
    temp_f0_98 = sqrtf((sp64 * sp64) + ((temp_f10_74 * temp_f10_74) + (temp_f6_83 * temp_f6_83)));
    temp_f8_103 = sp5C / temp_f0_98;
    temp_f10_112 = sp60 / temp_f0_98;
    sp50 = temp_f8_103;
    temp_f4_114 = sp64 / temp_f0_98;
    sp54 = temp_f10_112;
    temp_f8_117 = temp_f8_103 * 20.0f;
    temp_f10_120 = temp_f10_112 * 20.0f;
    sp50 = temp_f8_117;
    sp54 = temp_f10_120;
    sp58 = temp_f4_114;
    temp_f4_125 = temp_f4_114 * 20.0f;
    sp58 = temp_f4_125;
    sp40 = temp_f8_117 + (f32) M2C_FIELD(arg0, s16 *, 0x5C);
    sp44 = temp_f10_120 + (f32) M2C_FIELD(arg0, s16 *, 0x62);
    sp48 = temp_f4_125 + (f32) M2C_FIELD(arg0, s16 *, 0x68);
    temp_f2_157 = (f64) ((temp_f14_18 * arg2) + (temp_f16_17 * arg3) + (temp_f18_16 * arg4) + temp_f8_15);
    if ((temp_f2_157 > 0.0) && ((f64) ((sp48 * temp_f18_16) + ((temp_f14_18 * sp40) + (temp_f16_17 * sp44)) + sp28) > 0.0)) {
        return 0;
    }
    var_v0_183 = 1;
    if ((temp_f2_157 < 0.0) && ((f64) ((sp48 * temp_f18_16) + ((temp_f14_18 * sp40) + (temp_f16_17 * sp44)) + sp28) < 0.0)) {
        var_v0_183 = 0;
    }
    return var_v0_183;
}
#endif

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8062EBB8)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/func_global_asm_8062EBB8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_8062EBB8(void *arg0, f32 arg1, f32 arg2, f32 arg3) {
    s32 sp4C;
    f32 *var_v0_66;
    f32 temp_f0_31;
    f32 temp_f14_36;
    f32 temp_f2_33;
    f64 temp_f0_112;
    f64 temp_f2_121;
    f64 temp_f2_54;
    f64 temp_f30_47;
    f64 var_f12_69;

    sp4C = 0;
    temp_f0_31 = M2C_FIELD(arg0, f32 *, 0x4C);
    temp_f2_33 = M2C_FIELD(arg0, f32 *, 0x50);
    temp_f14_36 = M2C_FIELD(arg0, f32 *, 0x54);
    temp_f30_47 = (f64) ((temp_f0_31 * arg1) + (temp_f2_33 * arg2) + (temp_f14_36 * arg3) + M2C_FIELD(arg0, f32 *, 0x58));
    temp_f2_54 = temp_f30_47 / (f64) sqrtf((temp_f0_31 * temp_f0_31) + (temp_f2_33 * temp_f2_33) + (temp_f14_36 * temp_f14_36));
    var_v0_66 = D_global_asm_807F5E20[sp4C];
    var_f12_69 = temp_f2_54;
    if (temp_f2_54 < 0.0) {
        var_f12_69 = 0.0 - temp_f2_54;
    }
    if (var_f12_69 > 300.0) {
        return 2;
    }
loop_5:
    temp_f0_112 = ((f64) M2C_FIELD(arg0, f32 *, 0x4C) * (f64) (M2C_FIELD(var_v0_66, f32 *, 0) - arg1)) + ((f64) M2C_FIELD(arg0, f32 *, 0x50) * (f64) (var_v0_66[1] - arg2)) + ((f64) M2C_FIELD(arg0, f32 *, 0x54) * (f64) (var_v0_66[2] - arg3));
    if ((temp_f0_112 > 0.01) || (temp_f0_112 < -0.01)) {
        temp_f2_121 = temp_f30_47 / temp_f0_112;
        if ((temp_f2_121 <= 0.0) && ((0.0 - temp_f2_121) <= 1.0)) {
            return 0;
        }
    }
    var_v0_66 += 0xC;
    if ((u32) var_v0_66 >= (u32) D_global_asm_807F5E50) {
        return 1;
    }
    goto loop_5;
}
#endif

typedef struct {
    u8 unk0[0x4C - 0x00];
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
} Struct8062EBB8_arg0;

/*
s32 func_global_asm_8062EBB8(Struct8062EBB8_arg0 *arg0, f32 arg1, f32 arg2, f32 arg3) {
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

Gfx *func_global_asm_8062EDA8(Gfx *dl, u8 arg1) {
    s32 i;
    for (i = 0; i < D_global_asm_807F5FC1; i++) {
        if (arg1 == D_global_asm_807F5FC4[i].unk1) {
            gSPSegment(dl++, D_global_asm_807F5FC4[i].unk0, D_global_asm_807F5FC4[i].unk8);
        }
    }
    return dl;
}

void func_global_asm_8062EE48(u8 arg0) {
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
                    func_global_asm_8066B434(D_global_asm_807F5FC4[i].unk8, 0x7E3, 5);
                }
                D_global_asm_807F5FC4[i].unk8 = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, D_global_asm_807F5FC4[i].unkC[D_global_asm_807F5FC4[i].unk5], 0, 0);
            }
        }
    }
}

void func_global_asm_8062EFA0(void) {
    s32 i;
    void *temp_a0;

    for (i = 0; i < D_global_asm_807F5FC1; i++) {
        if (func_global_asm_80652E58(D_global_asm_807F5FC4[i].unk1) == 0) {
            temp_a0 = D_global_asm_807F5FC4[i].unk8;
            if (temp_a0 != NULL) {
                func_global_asm_8066B434(temp_a0, 0x7FB, 5);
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

void func_global_asm_8062F3A0(Gfx *arg0, void *arg1);

void func_global_asm_8062F050(MapGeometryHeader *arg0) {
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
    D_global_asm_807F5FDC = func_global_asm_80612D10(0.7853981853);
    func_global_asm_80659110(arg0->unk8 & 1);
    func_global_asm_8065CDA0((arg0->unk8 >> 1) & 1);
    D_global_asm_807444C4 = arg0->unkA;
    D_global_asm_807FB5E0 = arg0->unk14 * 8;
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
    temp_v1 = FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp44);
    temp_a0 = FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp40);
    temp_a1 = FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp3C);
    D_global_asm_807F5FD0 = *temp_v1 + 1;
    D_global_asm_807F5FD4 = temp_v1 + 1;
    D_global_asm_807F5FC8 = *temp_a0;
    D_global_asm_807F5FCC = temp_a0 + 1;
    D_global_asm_807F5FC1 = *temp_a1;
    D_global_asm_807F5FC4 = temp_a1 + 1;
    D_global_asm_807F5DE4 = FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp54);
    D_global_asm_807F5DE8 = FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp4C);
    D_global_asm_807F5DEC = FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp50);
    func_global_asm_80659DB0(1.0f, 1.0f, 1.0f, -1);
    func_global_asm_8065996C(-1);
    func_global_asm_8065E040(arg0->unkE << 0xA);
    func_global_asm_8062F420(FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp54), FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp54), FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp50));
    func_global_asm_8062F3A0(FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp50), FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp4C));
    func_global_asm_8062F328(FILEOFFSET(&D_global_asm_807F5DE0->unk0, sp44));
    func_global_asm_8063C390();
    func_global_asm_8062B3C4(D_global_asm_807F5DE4, &sp28);
    func_global_asm_8062B478(sp28);
    D_global_asm_807F5E60 = func_global_asm_8062BA74(D_global_asm_807F5DE4);
    func_global_asm_80650ECC(arg0);
    func_global_asm_8066C958(arg0);
    func_global_asm_80666090(arg0);
    func_global_asm_8065F1C0(arg0);
    func_global_asm_80662B90(arg0);
    func_global_asm_806637C0(arg0);
    func_global_asm_8062F318();
}

void func_global_asm_8062F318(void) {
    D_global_asm_807F5FED = 1;
}

void func_global_asm_8062F328(s32 arg0) {
    s32 i;
    s32 temp;

    if (D_global_asm_807F5FD0 != 0) {
        for (i = 0; i <= D_global_asm_807F5FD0; i++) {
            temp = D_global_asm_807F5FD4->unk0[i];
            D_global_asm_807F5FD4->unk0[i] = temp + arg0;
        }
    }
}

s32 func_global_asm_8062F388(s32 *arg0) {
    *arg0 = D_global_asm_807F5FCC;
    return D_global_asm_807F5FC8;
}

void func_global_asm_8062F3A0(Gfx *arg0, void *arg1) {
    unsigned int new_var; // type is unsigned int instead of u32 because arg0->words.w0 type is unsigned int

    while (arg0 != arg1) {
        new_var = arg0->words.w0 >> 0x18;
        if (new_var == G_SETTIMG) {
            if (((arg0->words.w1 << 4) >> 28) == 0) { // TODO: Bitfield?

                // Required for regalloc
                if (arg0) {}

                arg0->words.w1 = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, arg0->words.w1, 1, 0);
            }
        }
        arg0++;
    }
}

void func_global_asm_8062F420(Struct8062F420 *arg0, s32 arg1, s32 arg2) {
    s32 i;

loop:
    if (arg0 == NULL) {
        return;
    }

    switch (arg0->unkB8) {
        case 0:
            arg0->unk0 = (void *)(((s32)arg0->unk0) + arg1);
            arg0->unk4 = (Struct8062F420 *)(((s32)arg0->unk4) + arg1);
            func_global_asm_8062F420(arg0->unk0, arg1, arg2);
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

void func_global_asm_8062F538(f32 arg0[3][3], s32 arg1, s32 arg2, s32 arg3) {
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

s32 func_global_asm_8062F640(f32 arg0[3][3], f32 arg1[3][3], s32 arg2) {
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

    func_global_asm_8062F538(arg1, arg2, pivot1, pivot2);
    return TRUE;
}

s32 func_global_asm_8062F998(f32 in[3][3], f32 out[3][3]) {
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
    if (func_global_asm_8062F640(in, out, pivot) == 0) {
        return FALSE;
    }

    return TRUE;
}

#if 1 // NMDRAFT func_global_asm_8062FBC8
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/func_global_asm_8062FBC8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_8062FBC8(void *arg0, void *arg1, f32 *arg2, s32 *arg3) {
    f32 temp_f0_119;
    f32 temp_f0_126;
    f32 temp_f0_136;
    f32 temp_f0_146;
    f32 temp_f0_15;
    f32 temp_f10_203;
    f32 temp_f12_214;
    f32 temp_f2_31;
    f32 temp_f2_52;
    f32 temp_f2_73;
    f32 temp_f2_93;
    f32 temp_f8_204;
    f32 var_f0_32;
    f32 var_f14_198;
    f32 var_f16_197;
    f32 var_f18_194;
    f32 var_f2_22;
    s32 temp_v0_110;
    s32 var_v1_196;
    void *temp_a2_226;
    void *var_a2_191;

    *arg3 = -1;
    temp_f0_15 = M2C_FIELD(arg0, f32 *, 0x3C);
    if (temp_f0_15 > 0.0f) {
        var_f2_22 = temp_f0_15;
    } else {
        var_f2_22 = -temp_f0_15;
    }
    if ((f64) var_f2_22 < 1e-08) {
        temp_f2_31 = M2C_FIELD(arg0, f32 *, 0xC);
        var_f0_32 = 0.0f;
        if (temp_f2_31 > 0.0f) {
            *arg3 = 0;
            var_f0_32 = M2C_FIELD(arg0, f32 *, 0xC);
        } else if (temp_f2_31 < -0.0f) {
            *arg3 = 0;
            var_f0_32 = -M2C_FIELD(arg0, f32 *, 0xC);
        }
        temp_f2_52 = M2C_FIELD(arg0, f32 *, 0x1C);
        if (var_f0_32 < temp_f2_52) {
            *arg3 = 1;
            var_f0_32 = M2C_FIELD(arg0, f32 *, 0x1C);
        } else if (temp_f2_52 < -var_f0_32) {
            *arg3 = 1;
            var_f0_32 = -M2C_FIELD(arg0, f32 *, 0x1C);
        }
        temp_f2_73 = M2C_FIELD(arg0, f32 *, 0x2C);
        if (var_f0_32 < temp_f2_73) {
            *arg3 = 2;
            var_f0_32 = M2C_FIELD(arg0, f32 *, 0x2C);
        } else if (temp_f2_73 < -var_f0_32) {
            *arg3 = 2;
            var_f0_32 = -M2C_FIELD(arg0, f32 *, 0x2C);
        }
        temp_f2_93 = M2C_FIELD(arg0, f32 *, 0x3C);
        if (var_f0_32 < temp_f2_93) {
            *arg3 = 3;
        } else if (temp_f2_93 < -var_f0_32) {
            *arg3 = 3;
        }
        temp_v0_110 = *arg3;
        if (temp_v0_110 < 0) {
            return 0;
        }
        temp_f0_119 = M2C_FIELD(arg0, f32 *, 0x30);
        M2C_FIELD(arg0, f32 *, 0x30) = (f32) *(arg0 + (temp_v0_110 * 0x10));
        *(arg0 + (*arg3 * 0x10)) = temp_f0_119;
        temp_f0_126 = M2C_FIELD(arg0, f32 *, 0x34);
        M2C_FIELD(arg0, f32 *, 0x34) = (f32) M2C_FIELD((arg0 + (*arg3 * 0x10)), f32 *, 4);
        M2C_FIELD((arg0 + (*arg3 * 0x10)), f32 *, 4) = temp_f0_126;
        temp_f0_136 = M2C_FIELD(arg0, f32 *, 0x38);
        M2C_FIELD(arg0, f32 *, 0x38) = (f32) M2C_FIELD((arg0 + (*arg3 * 0x10)), f32 *, 8);
        M2C_FIELD((arg0 + (*arg3 * 0x10)), f32 *, 8) = temp_f0_136;
        temp_f0_146 = M2C_FIELD(arg0, f32 *, 0x3C);
        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) M2C_FIELD((arg0 + (*arg3 * 0x10)), f32 *, 0xC);
        M2C_FIELD((arg0 + (*arg3 * 0x10)), f32 *, 0xC) = temp_f0_146;
        goto block_23;
    }
block_23:
    M2C_FIELD(arg1, f32 *, 0) = (f32) -M2C_FIELD(arg0, f32 *, 0xC);
    M2C_FIELD(arg1, f32 *, 4) = (f32) -M2C_FIELD(arg0, f32 *, 0x1C);
    M2C_FIELD(arg1, f32 *, 8) = (f32) -M2C_FIELD(arg0, f32 *, 0x2C);
    *arg2 = (f32) (1.0 / (f64) M2C_FIELD(arg0, f32 *, 0x3C));
    M2C_FIELD(arg0, f32 *, 0xC) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x1C) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x2C) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x3C) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) (M2C_FIELD(arg0, f32 *, 0x30) * *arg2);
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) (M2C_FIELD(arg0, f32 *, 0x34) * *arg2);
    var_a2_191 = arg0;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) * *arg2);
    var_f18_194 = M2C_FIELD(var_a2_191, f32 *, 0x30);
    var_v1_196 = 4;
    var_f16_197 = M2C_FIELD(var_a2_191, f32 *, 0);
    var_f14_198 = M2C_FIELD(arg1, f32 *, 0) * var_f18_194;
    if (4 != 0xC) {
        do {
            temp_f10_203 = M2C_FIELD(var_a2_191, f32 *, 0x10);
            temp_f8_204 = M2C_FIELD(var_a2_191, f32 *, 0x20);
            var_a2_191 += 4;
            M2C_FIELD(var_a2_191, f32 *, -4) = (f32) (var_f16_197 + var_f14_198);
            var_f16_197 = M2C_FIELD(var_a2_191, f32 *, 0);
            var_v1_196 += 4;
            M2C_FIELD(var_a2_191, f32 *, 0xC) = (f32) (temp_f10_203 + (M2C_FIELD(arg1, f32 *, 4) * var_f18_194));
            temp_f12_214 = M2C_FIELD(arg1, f32 *, 8) * var_f18_194;
            var_f18_194 = M2C_FIELD(var_a2_191, f32 *, 0x30);
            M2C_FIELD(var_a2_191, f32 *, 0x1C) = (f32) (temp_f8_204 + temp_f12_214);
            var_f14_198 = M2C_FIELD(arg1, f32 *, 0) * var_f18_194;
        } while (var_v1_196 != 0xC);
    }
    temp_a2_226 = var_a2_191 + 4;
    M2C_FIELD(temp_a2_226, f32 *, -4) = (f32) (var_f16_197 + var_f14_198);
    M2C_FIELD(temp_a2_226, f32 *, 0xC) = (f32) (M2C_FIELD(var_a2_191, f32 *, 0x10) + (M2C_FIELD(arg1, f32 *, 4) * var_f18_194));
    M2C_FIELD(temp_a2_226, f32 *, 0x1C) = (f32) (M2C_FIELD(var_a2_191, f32 *, 0x20) + (M2C_FIELD(arg1, f32 *, 8) * var_f18_194));
    return 1;
}
#endif

#if 1 // NMDRAFT func_global_asm_8062FF10
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_2F550/func_global_asm_8062FF10.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_8062FBC8(f32 *, f32 *, f32 *, s32 *); /* extern */

void func_global_asm_8062FF10(f32 (*arg0)[4], f32 (*arg1)[4]) {
    f32 spB8;
    M2C_UNK spAC;
    f32 sp60;
    f32 sp4C;
    M2C_UNK sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    s32 sp38;
    s32 sp34;
    f32 (*temp_a2_39)[4];
    f32 (*temp_v1_38)[4];
    f32 (*var_a1_166)[4];
    f32 (*var_a2_5)[4];
    f32 (*var_a3_147)[4];
    f32 (*var_v0_200)[4];
    f32 (*var_v1_10)[4];
    f32 (*var_v1_152)[4];
    f32 *var_a0_125;
    f32 *var_a0_153;
    f32 *var_a0_170;
    f32 *var_a1_116;
    f32 *var_a1_148;
    f32 *var_a3_115;
    f32 *var_v0_11;
    f32 *var_v1_124;
    f32 *var_v1_174;
    f32 temp_f0_229;
    f32 temp_f0_238;
    f32 temp_f0_247;
    f32 temp_f0_256;
    f32 temp_f10_210;
    f32 temp_f16_155;
    f32 temp_f16_23;
    f32 temp_f18_127;
    f32 temp_f18_209;
    f32 temp_f6_206;
    f32 var_f18_14;
    f32 var_f18_176;
    s32 var_a3_165;
    s32 var_t0_199;
    s32 var_t1_58;
    s32 var_v0_123;
    s32 var_v0_151;

    var_a2_5 = arg0;
    var_v1_10 = arg1;
    var_v0_11 = &spB8 + 0x10;
    var_f18_14 = var_v1_10[0][0];
    if ((u32) var_v0_11 < (u32) &arg0) {
        do {
            M2C_FIELD(var_v0_11, f32 *, -0x10) = var_f18_14;
            var_a2_5[0][0] = 0.0f;
            var_v0_11 += 0x10;
            M2C_FIELD(var_v0_11, f32 *, -0x1C) = (f32) var_v1_10[0][1];
            var_a2_5[0][1] = 0.0f;
            temp_f16_23 = var_v1_10[0][2];
            var_v1_10 += 0x10;
            var_a2_5 += 0x10;
            M2C_FIELD(var_v0_11, f32 *, -0x18) = temp_f16_23;
            M2C_FIELD(var_a2_5, f32 *, -8) = 0.0f;
            M2C_FIELD(var_v0_11, f32 *, -0x14) = (f32) M2C_FIELD(var_v1_10, f32 *, -4);
            M2C_FIELD(var_a2_5, f32 *, -4) = 0.0f;
            var_f18_14 = var_v1_10[0][0];
        } while ((u32) var_v0_11 < (u32) &arg0);
    }
    M2C_FIELD(var_v0_11, f32 *, -0x10) = var_f18_14;
    var_a2_5[0][0] = 0.0f;
    temp_v1_38 = var_v1_10 + 0x10;
    temp_a2_39 = var_a2_5 + 0x10;
    M2C_FIELD(var_v0_11, f32 *, -0xC) = (f32) var_v1_10[0][1];
    M2C_FIELD(temp_a2_39, f32 *, -0xC) = 0.0f;
    M2C_FIELD(var_v0_11, f32 *, -8) = (f32) M2C_FIELD(temp_v1_38, f32 *, -8);
    M2C_FIELD(temp_a2_39, f32 *, -8) = 0.0f;
    M2C_FIELD(var_v0_11, f32 *, -4) = (f32) M2C_FIELD(temp_v1_38, f32 *, -4);
    M2C_FIELD(temp_a2_39, f32 *, -4) = 0.0f;
    arg0[0][0] = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x14) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x28) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x3C) = 1.0f;
    var_t1_58 = 0;
    if ((f64) spC4 == 0.0) {
        var_t1_58 = 1;
    }
    if (var_t1_58 != 0) {
        var_t1_58 = 0;
        if ((f64) spD4 == 0.0) {
            var_t1_58 = 1;
        }
        if (var_t1_58 != 0) {
            var_t1_58 = 0;
            if ((f64) spE4 == 0.0) {
                var_t1_58 = 1;
            }
            if (var_t1_58 != 0) {
                var_t1_58 = 0;
                if ((f64) spF4 == 1.0) {
                    var_t1_58 = 1;
                }
            }
        }
    }
    if (var_t1_58 == 0) {
        sp34 = var_t1_58;
        var_t1_58 = sp34;
        if (func_global_asm_8062FBC8(&spB8, &sp4C, &sp60, &sp38) == 0) {
            return;
        }
    }
    var_a3_115 = &spB8;
    var_a1_116 = &sp88[0];
    sp3C = spE8;
    sp40 = spEC;
    sp44 = spF0;
    do {
        var_v0_123 = 0;
        var_v1_124 = var_a3_115;
        var_a0_125 = var_a1_116;
loop_18:
        temp_f18_127 = *var_v1_124;
        var_v0_123 += 1;
        var_v1_124 += 4;
        var_a0_125 += 4;
        M2C_FIELD(var_a0_125, f32 *, -4) = temp_f18_127;
        if (var_v0_123 != 3) {
            goto loop_18;
        }
        var_a1_116 += 0xC;
        var_a3_115 += 0x10;
    } while ((u32) var_a1_116 < (u32) &spAC);
    sp34 = var_t1_58;
    if (func_global_asm_8062F998((f32 (*)[3]) &sp88[0], (f32 (*)[3]) &sp64[0]) == 0) {
        return;
    }
    var_a3_147 = arg0;
    var_a1_148 = &sp64[0];
    do {
        var_v0_151 = 0;
        var_v1_152 = var_a3_147;
        var_a0_153 = var_a1_148;
loop_24:
        temp_f16_155 = *var_a0_153;
        var_v0_151 += 1;
        var_v1_152 += 4;
        var_a0_153 += 4;
        M2C_FIELD(var_v1_152, f32 *, -4) = temp_f16_155;
        if (var_v0_151 != 3) {
            goto loop_24;
        }
        var_a1_148 += 0xC;
        var_a3_147 += 0x10;
    } while ((u32) var_a1_148 < (u32) &sp88[0]);
    var_a3_165 = 0;
    var_a1_166 = arg0;
    do {
        var_a0_170 = var_a3_165 + &sp64[0];
        var_v1_174 = &sp3C + 4;
        var_f18_176 = sp3C * *var_a0_170;
        if (var_v1_174 != &sp48) {
            do {
                var_v1_174 += 4;
                var_a0_170 += 0xC;
                M2C_FIELD(var_a1_166, f32 *, 0x30) = (f32) (M2C_FIELD(var_a1_166, f32 *, 0x30) - var_f18_176);
                var_f18_176 = M2C_FIELD(var_v1_174, f32 *, -4) * *var_a0_170;
            } while (var_v1_174 != &sp48);
        }
        M2C_FIELD(var_a1_166, f32 *, 0x30) = (f32) (M2C_FIELD(var_a1_166, f32 *, 0x30) - var_f18_176);
        var_a3_165 += 4;
        var_a1_166 += 4;
    } while (var_a3_165 < 0xC);
    var_t0_199 = 0;
    if (sp34 == 0) {
        var_v0_200 = arg0;
        do {
            temp_f6_206 = sp4C * var_v0_200[0][0];
            var_t0_199 += 1;
            temp_f18_209 = sp50 * var_v0_200[0][1];
            temp_f10_210 = var_v0_200[0][2];
            var_v0_200 += 0x10;
            M2C_FIELD(var_v0_200, f32 *, -4) = (f32) (M2C_FIELD(var_v0_200, f32 *, -4) + (temp_f6_206 + temp_f18_209 + (sp54 * temp_f10_210)));
            M2C_FIELD(var_v0_200, f32 *, -4) = (f32) (M2C_FIELD(var_v0_200, f32 *, -4) * sp60);
        } while (var_t0_199 < 4);
        if (sp38 >= 0) {
            temp_f0_229 = arg0[0][3];
            arg0[0][3] = M2C_FIELD(arg0, f32 *, 0)[sp38];
            M2C_FIELD(&M2C_FIELD(arg0, f32 *, 0)[sp38], f32 *, 0) = temp_f0_229;
            temp_f0_238 = M2C_FIELD(arg0, f32 *, 0x1C);
            M2C_FIELD(arg0, f32 *, 0x1C) = (f32) M2C_FIELD(&M2C_FIELD(arg0, f32 *, 0)[sp38], f32 *, 0x10);
            M2C_FIELD(&M2C_FIELD(arg0, f32 *, 0)[sp38], f32 *, 0x10) = temp_f0_238;
            temp_f0_247 = M2C_FIELD(arg0, f32 *, 0x2C);
            M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(&M2C_FIELD(arg0, f32 *, 0)[sp38], f32 *, 0x20);
            M2C_FIELD(&M2C_FIELD(arg0, f32 *, 0)[sp38], f32 *, 0x20) = temp_f0_247;
            temp_f0_256 = M2C_FIELD(arg0, f32 *, 0x3C);
            M2C_FIELD(arg0, f32 *, 0x3C) = (f32) M2C_FIELD(&M2C_FIELD(arg0, f32 *, 0)[sp38], f32 *, 0x30);
            M2C_FIELD(&M2C_FIELD(arg0, f32 *, 0)[sp38], f32 *, 0x30) = temp_f0_256;
        }
    }
}
#endif
