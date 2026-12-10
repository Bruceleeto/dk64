#include "common.h"

typedef struct PropFileStruct {
    u8 pad0[0x20];
    s32 unk20;
    u8 pad24[0x40 - 0x24];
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
} PropFileStruct;

void func_global_asm_8066C2D0(s32, PropFileStruct *, f32, f32, f32, f32, f32, f32, f32);
u8 func_global_asm_8066F4AC(Actor *, s16 *, s16 *);
s32 func_global_asm_80672328(Actor*, f32, f32);
void func_global_asm_80672E90(s32, s32, s32);
u8 func_global_asm_806730A4(s32, s32, s32, s32);
u8 func_global_asm_806734E4(s32, s32, s32, s32, s16 *, s16 *);

extern s32 D_global_asm_807FB53C;
extern Actor *D_global_asm_807FB540;
extern s16 D_global_asm_807FB544;
extern u8 D_global_asm_807FB546;
extern u8 D_global_asm_807FB547;
extern u8 D_global_asm_807FB548;
extern s16 D_global_asm_807FB5EC;
extern s16 D_global_asm_807FB5EE;
extern s16 D_global_asm_807FB5F0;
extern s16 D_global_asm_807FB5F2;
extern s16 D_global_asm_807FB5F8;
extern s16 D_global_asm_807FB5FA;
extern u8 D_global_asm_807FB602;
extern u8 D_global_asm_807FB604;
extern u8 D_global_asm_807FB605;
extern u8 D_global_asm_807FB606;
extern u8 D_global_asm_807FB61C;

typedef struct Struct8066C2D0_1 {
    u8 pad0[0x12];
    u8 unk12;
    u8 pad13[0x24 - 0x13];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s16 unk48;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
    u8 unk4D;
    s8 unk4E;
    u8 unk4F;
    u8 unk50;
    u8 unk51;
    u8 pad52[0x58 - 0x52];
} Struct8066C2D0_1;

typedef struct Struct8066C2D0_0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 unk14;
    u8 unk15;
    u8 pad16[2];
    Struct8066C2D0_1* unk18;
    s32 unk1C;
} Struct8066C2D0_0;

typedef struct Prop_Wall {
    tuple_s vert[3];
    u8 unk12;
    u8 unk13;
    s8 unk14;
    u8 unk15;
} Prop_Wall;

typedef struct Prop_WallData {
    s32 count;
    Prop_Wall walls[];
} Prop_WallData;

typedef struct Prop_UnkWallData {
    s32 unk0[8];
} Prop_UnkWallData;

void func_global_asm_8066C7F4(Prop_UnkWallData *, s32, f32 (*)[4]);
s32 func_global_asm_8066CEE4(Prop_Wall *, Struct8066C2D0_1 *, f32 (*)[4]);

void func_global_asm_8066C2D0(s32 arg0, PropFileStruct *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8) {
    s32 *temp_a2;
    s32 count;
    s32 i;
    Prop_Wall *var_s0;
    s8 var_s6;
    f32 sp124[4][4];
    f32 spE4[4][4];
    f32 spA4[4][4];
    f32 sp64[4][4];
    Struct8066C2D0_1 *var_s1; // 60
    Struct8066C2D0_0 *var_t0; // 5c
    s32 sp58;
    Prop_UnkWallData *sp54;

    var_s6 = -1;
    var_t0 = &D_global_asm_807F6000[arg0].unk28;
    temp_a2 = D_global_asm_807F6000[arg0].unk78;
    if (temp_a2 != NULL) {
        sp58 = temp_a2[D_global_asm_807444FC];
    } else {
        sp58 = 0;
    }
    sp54 = arg1->unk60 + (s32)arg1;
    var_t0->unkC = arg1->unk20 * arg8 * 8.0f * 1.5;
    var_t0->unk0 = arg2 * 8.0f;
    var_t0->unk4 = arg3 * 8.0f;
    var_t0->unk8 = arg4 * 8.0f;
    count = ((Prop_WallData*)(arg1->unk4C + (s32)arg1))->count;
    if (count) {
        var_t0->unk15 |= 2;
        if ((var_t0->unk15 & 1) == 0) {
            var_t0->unk18 = malloc(count * sizeof(Struct8066C2D0_1));
        }
        var_s0 = &((Prop_WallData*)(arg1->unk4C + (s32)arg1))->walls;
        var_s1 = var_t0->unk18;
        guScaleF(sp124, arg8, arg8, arg8);
        guRotateF(spE4, arg5, 1.0f, 0.0f, 0.0f);
        guMtxCatF(sp124, spE4, sp124);
        guRotateF(spE4, arg6, 0.0f, 1.0f, 0.0f);
        guMtxCatF(sp124, spE4, sp124);
        guRotateF(spE4, arg7, 0.0f, 0.0f, 1.0f);
        guMtxCatF(sp124, spE4, sp124);
        guTranslateF(spE4, arg2, arg3, arg4);
        guMtxCatF(sp124, spE4, sp124);
        for (i = 0; i < count; i++) {
            if (var_s0->unk14 == -1) {
                if (func_global_asm_8066CEE4(var_s0, var_s1, &sp124)) {
                    var_s1++;
                }
            } else {
                if (var_s6 != var_s0->unk14) {
                    func_global_asm_8066C7F4(&sp54[var_s0->unk14], sp58, &spA4);
                    guMtxCatF(spA4, sp124, sp64);
                    var_s6 = var_s0->unk14;
                }
                if (func_global_asm_8066CEE4(var_s0, var_s1, &sp64)) {
                    var_s1++;
                }
            }
            var_s0++;
        }
        var_t0->unk1C = var_s1;
    } else {
        var_t0->unk18 = 0;
        var_t0->unk1C = 0;
    }
    var_t0->unk15 |= 1;
    var_t0->unk10 = object_timer;
}

void func_global_asm_8066C610(s16 arg0, s8 arg1, f32 (*arg2)[4]) {
    f32 spEC;
    f32 spE8;
    f32 spE4;
    f32 spE0;
    f32 spDC;
    f32 spD8;
    f32 spD4;
    f32 spD0;
    s32 *temp_v0;
    f32 sp8C[4][4];
    f32 sp4C[4][4];
    s32 sp48;
    Prop_UnkWallData *sp44;
    Struct8066C2D0_0 *var_t0;

    temp_v0 = D_global_asm_807F6000[arg0].unk78;
    if (temp_v0 != NULL) {
        sp48 = temp_v0[D_global_asm_807444FC];
    } else {
        sp48 = 0;
    }
    sp44 = (s32)D_global_asm_807F6000[arg0].unk24 + D_global_asm_807F6000[arg0].unk24->unk60;
    func_global_asm_806357F8(arg0, &spEC, &spE8, &spE4, &spE0, &spDC, &spD8, &spD4, &spD0, 0);
    guScaleF(sp8C, spD4, spD4, spD4);
    guRotateF(sp4C, spE0, 1.0f, 0.0f, 0.0f);
    guMtxCatF(sp8C, sp4C, sp8C);
    guRotateF(sp4C, spDC, 0.0f, 1.0f, 0.0f);
    guMtxCatF(sp8C, sp4C, sp8C);
    guRotateF(sp4C, spD8, 0.0f, 0, 1.0f);
    guMtxCatF(sp8C, sp4C, sp8C);
    guTranslateF(sp4C, spEC, spE8, spE4);
    if (arg1 != -1) {
        guMtxCatF(sp8C, sp4C, sp8C);
        func_global_asm_8066C7F4(&sp44[arg1], sp48, arg2);
        guMtxCatF(arg2, sp8C, arg2);
        return;
    }
    guMtxCatF(sp8C, sp4C, arg2);
}

void func_global_asm_8066C7F4(Prop_UnkWallData *arg0, s32 arg1, f32 (*arg2)[4]) {
    s32 i;
    Mtx sp38;

    i = 1;
    memcpy(&sp38, arg0->unk0[0] + arg1, 0x40U);
    while (arg0->unk0[i] != -1) {
        guMtxCatL(&sp38, arg0->unk0[i] + arg1, &sp38);
        i++;
    }
    guMtxL2F(arg2, &sp38);
}

void func_global_asm_8066C8B0(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8) {
    func_global_asm_8066C2D0(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
}

void func_global_asm_8066C904(Prop_unk28 *arg0) {
    void *temp = arg0->unk18;
    if (temp != NULL) {
        if (arg0->unk15 & 1) {
            free(temp);
        }
    }
    arg0->unk15 &= 0xFFFE;
}

// Loads walls for the current map from pointer table 2
#if 1 // NMDRAFT func_global_asm_8066C958
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_70FD0/func_global_asm_8066C958.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s32 D_global_asm_807FB530;

void func_global_asm_8066C958(void *arg0) {
    s32 *sp60;
    s32 *sp5C;
    s32 *sp58;
    s32 sp38;
    void *sp30;
    s32 *temp_a0_80;
    s32 *temp_v0_13;
    s32 *var_a2_69;
    s32 *var_s0_20;
    s32 *var_v1_72;
    s32 temp_lo_67;
    s32 var_a3_71;
    s32 var_v0_70;
    void *temp_v0_28;

    temp_v0_13 = getPointerTableFile(TABLE_02_MAP_WALLS, current_map, 1U, 0U);
    D_global_asm_807FB549 = 0;
    var_s0_20 = temp_v0_13;
    if (M2C_FIELD(arg0, u8 *, 9) & 1) {
        sp60 = temp_v0_13;
        var_s0_20 = malloc(M2C_FIELD(arg0, u32 *, 0));
        temp_v0_28 = malloc(0x2400U);
        sp30 = temp_v0_28;
        sp5C = var_s0_20;
        sp58 = sp60;
        func_dk64_boot_800024E0(&sp58, &sp5C, temp_v0_28);
        free(sp30);
        func_global_asm_8066B424();
        func_global_asm_8066B434(sp60, 0x14C, 0xA);
        D_global_asm_807FB549 = 1;
    }
    sp38 = func_global_asm_8066B020(2, current_map);
    D_global_asm_807FB530 = *var_s0_20;
    D_global_asm_807FB534 = malloc(0x1518U);
    temp_lo_67 = M2C_FIELD(arg0, s16 *, 0x10) * M2C_FIELD(arg0, s16 *, 0x12);
    var_a2_69 = var_s0_20 + 4;
    var_v0_70 = 0;
    var_a3_71 = 0;
    var_v1_72 = var_s0_20 + 4;
    D_global_asm_807FB538 = temp_lo_67;
    if (temp_lo_67 > 0) {
        do {
            temp_a0_80 = var_v1_72 + 4;
            if (D_global_asm_807FB549 != 0) {
                M2C_FIELD((D_global_asm_807FB534 + var_v0_70), s32 **, 4) = temp_a0_80;
            } else {
                M2C_FIELD((D_global_asm_807FB534 + var_v0_70), s32 *, 4) = 0;
            }
            *(D_global_asm_807FB534 + var_v0_70) = 0;
            var_v1_72 = var_s0_20 + *var_a2_69;
            M2C_FIELD((D_global_asm_807FB534 + var_v0_70), s32 *, 0xC) = (s32) (sp38 + (temp_a0_80 - var_s0_20));
            var_a3_71 += 1;
            M2C_FIELD((D_global_asm_807FB534 + var_v0_70), s32 *, 0x10) = (s32) (var_v1_72 - temp_a0_80);
            var_a2_69 = var_v1_72;
            M2C_FIELD((D_global_asm_807FB534 + var_v0_70), s32 *, 8) = 0;
            M2C_FIELD((D_global_asm_807FB534 + var_v0_70), s32 *, 0x14) = (s32) ((s32) (var_v1_72 - temp_a0_80) / 24);
            var_v0_70 += 0x18;
        } while (var_a3_71 < D_global_asm_807FB538);
    }
    if (D_global_asm_807FB549 == 0) {
        func_global_asm_8066B424();
        func_global_asm_8066B434(var_s0_20, 0x17C, 0xA);
    }
}
#endif

void func_dk64_boot_800024E0(s32 **, s32 **, void *);
extern s32 D_807FB530;

typedef struct {
    s16 unk0[9];
    s16 unk12;
    u8 unk14;
    u8 unk15;
    u8 unk16;
} Struct8066DB40_arg0;

typedef struct {
    s64 unk0;
    s64 unk8;
    s64 unk10;
    s64 unk18;
    f32 unk20;
    s16 unk24;
    s16 unk26;
} Struct8066DB40_arg1;

s32 func_global_asm_8066DB40(Struct8066DB40_arg0 *arg0, Struct8066DB40_arg1 *arg1);

void func_global_asm_8066CB88(s32 arg0) {
    s32 sp54;
    Struct8066DB40_arg0 *var_s1;
    s32 new_var;
    Struct8066DB40_arg1 *var_s2;
    s32 temp_t9;

    if ((D_global_asm_807FB534[arg0].unk0 == 0) && (arg0 < D_global_asm_807FB538)) {
        s32 var_s0;
        temp_t9 = (sp54 = D_global_asm_807FB534[arg0].unk10);
        sp54 = temp_t9;
        if (sp54 != 0) {
            if (D_global_asm_807FB549 == 0) {
                D_global_asm_807FB534[arg0].unk4 = malloc(sp54);
                func_global_asm_8060B140((u32) D_global_asm_807FB534[arg0].unkC, D_global_asm_807FB534[arg0].unk4->pad0, &sp54, 0U, 0U, 0U, sp54 * 0);
            }
            var_s0 = D_global_asm_807FB534[arg0].unk14 * 0x28;

            // fake match
            if (D_global_asm_807FB534[arg0].unk14) {
            }

            D_global_asm_807FB534[arg0].unk0 = malloc(var_s0);
            var_s1 = (Struct8066DB40_arg0 *) D_global_asm_807FB534[arg0].unk4;
            var_s2 = (Struct8066DB40_arg1 *) D_global_asm_807FB534[arg0].unk0;
            if (var_s0 != 0) {
                do {
                    new_var = func_global_asm_8066DB40(var_s1, var_s2) != 0;
                    var_s0 -= 0x28;
                    if (new_var) {
                        var_s2++;
                    }
                    var_s1++;
                } while (var_s0 != 0);
            }
        }
    }
    D_global_asm_807FB534[arg0].unk8 = (s32) object_timer;
}

extern s32 D_global_asm_80747D70;
extern s16 D_global_asm_80748E40;

void func_global_asm_8066CCD8(void) {
    Prop *var_v1;
    Prop_seg28 *new_var;
    Prop_seg28 *temp_a0;
    Prop_sub48 *temp_a0_2;

    if (D_global_asm_80747D70 != 0) {
        D_global_asm_80748E40 += 1;
        if (D_global_asm_80748E40 >= D_global_asm_80747D70) {
            D_global_asm_80748E40 = 0;
        }
        var_v1 = &D_global_asm_807F6000[D_global_asm_80748E40];
        temp_a0 = &var_v1->unk28;
        new_var = temp_a0;
        if (1) {
            if ((new_var->unk15 & 1) && (((u32) (object_timer - temp_a0->unk10)) >= 0x1FU)) {
                func_global_asm_8066C904((Prop_unk28 *) new_var);
                var_v1 = &D_global_asm_807F6000[D_global_asm_80748E40];
            }
            var_v1 = &D_global_asm_807F6000[D_global_asm_80748E40];
            temp_a0_2 = &var_v1->unk48;
        }
        if ((temp_a0_2->unk24 & 1) && (((u32) (object_timer - temp_a0_2->unk8)) >= 0x1FU)) {
            func_global_asm_806348B4(temp_a0_2);
        }
    }
}

void func_global_asm_8066CDD0(void) {
    func_global_asm_8066CDF8();
    func_global_asm_806687E0();
}

void func_global_asm_8066CDF8(void) {
    s32 i;

    for (i = 0; i < D_global_asm_807FB538; i++) {
        if ((D_global_asm_807FB534[i].unk0 != NULL) && ((object_timer - D_global_asm_807FB534[i].unk8) >= 0x15U)) {
            if (D_global_asm_807FB549 == 0) {
                free(D_global_asm_807FB534[i].unk4);
                D_global_asm_807FB534[i].unk4 = NULL;
            }
            free(D_global_asm_807FB534[i].unk0);
            D_global_asm_807FB534[i].unk0 = NULL;
        }
    }
}

typedef struct {
    tuple_s vert[3];
    s16 unk12;
    u8 unk14;
} Struct8066D250;

s32 func_global_asm_8066D250(Struct8066D250 *);
s8 func_global_asm_8066D2F4(Struct8066D250 *arg0);
s16 func_global_asm_8066D4DC(s16 *, u8 *);
s32 func_global_asm_8066DD34(void *);

s32 func_global_asm_8066CEE4(Prop_Wall *arg0, Struct8066C2D0_1 *arg1, f32 (*arg2)[4]) {
    Struct8066D250 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;

    guMtxXFMF(arg2, arg0->vert[0].x, arg0->vert[0].y, arg0->vert[0].z, &sp54, &sp50, &sp4C);
    sp58.vert[0].x = sp54;
    sp58.vert[0].y = sp50;
    sp58.vert[0].z = sp4C;
    guMtxXFMF(arg2, arg0->vert[1].x, arg0->vert[1].y, arg0->vert[1].z, &sp48, &sp44, &sp40);
    sp58.vert[1].x = sp48;
    sp58.vert[1].y = sp44;
    sp58.vert[1].z = sp40;
    guMtxXFMF(arg2, arg0->vert[2].x, arg0->vert[2].y, arg0->vert[2].z, &sp3C, &sp38, &sp34);
    sp58.vert[2].x = sp3C;
    sp58.vert[2].y = sp38;
    sp58.vert[2].z = sp34;
    if (func_global_asm_8066D250(&sp58) != 0) {
        return 0;
    }
    if (arg0->unk12 & 1) {
        arg1->unk4D = 1;
    } else {
        arg1->unk4D = 0;
    }
    if (arg0->unk12 & 2) {
        arg1->unk4F = arg0->unk13;
    } else {
        arg1->unk4F = 0U;
    }
    if (arg0->unk12 & 4) {
        arg1->unk51 = 1;
    } else {
        arg1->unk51 = 0;
    }
    if (arg0->unk12 & 8) {
        arg1->unk50 = 5;
    } else {
        arg1->unk50 = 0xFF;
    }
    arg1->unk4E = arg0->unk14;
    arg1->unk24 = sp54 * 8.0f;
    arg1->unk28 = sp50 * 8.0f;
    arg1->unk2C = sp4C * 8.0f;
    arg1->unk30 = sp48 * 8.0f;
    arg1->unk34 = sp44 * 8.0f;
    arg1->unk38 = sp40 * 8.0f;
    arg1->unk3C = sp3C * 8.0f;
    arg1->unk40 = sp38 * 8.0f;
    arg1->unk44 = sp34 * 8.0f;
    sp58.unk12 = func_global_asm_8066D4DC(&sp58, &sp58.unk14);
    arg1->unk4B = func_global_asm_8066D2F4(&sp58);
    arg1->unk48 = sp58.unk12;
    arg1->unk4C = sp58.unk14;
    return func_global_asm_8066DD34(arg1);
}

s32 func_global_asm_8066D250(Struct8066D250 *arg0) {
    s16 temp_a1;
    s16 temp_v0;
    s16 temp_v1;

    temp_v0 = arg0->vert[1].x;
    temp_v1 = arg0->vert[0].x;
    if ((temp_v0 == temp_v1) && (arg0->vert[1].y == arg0->vert[0].y) && (arg0->vert[1].z == arg0->vert[0].z)) {
        return TRUE;
    }
    temp_a1 = arg0->vert[2].x;
    if ((temp_v0 == temp_a1) && (arg0->vert[1].y == arg0->vert[2].y) && (arg0->vert[1].z == arg0->vert[2].z)) {
        return TRUE;
    }
    if ((temp_a1 == temp_v1) && (arg0->vert[2].y == arg0->vert[0].y) && (arg0->vert[2].z == arg0->vert[0].z)) {
        return TRUE;
    }
    return FALSE;
}

s8 func_global_asm_8066D2F4(Struct8066D250 *arg0) {
    f32 e2[3];
    f32 e1[3];
    f32 normal[3];
    f32 dxy;
    f32 var_f2;
    f32 var_f12;
    f32 temp_f0_2;

    e2[0] = arg0->vert[2].x - arg0->vert[0].x;
    e2[1] = arg0->vert[2].y - arg0->vert[0].y;
    e2[2] = arg0->vert[2].z - arg0->vert[0].z;
    e1[0] = arg0->vert[1].x - arg0->vert[0].x;
    e1[1] = arg0->vert[1].y - arg0->vert[0].y;
    e1[2] = arg0->vert[1].z - arg0->vert[0].z;

    normal[0] = (e2[1] * e1[2]) - (e2[2] * e1[1]);
    normal[1] = (e2[2] * e1[0]) - (e2[0] * e1[2]);
    normal[2] = (e2[0] * e1[1]) - (e2[1] * e1[0]);
    dxy = sqrtf(SQ(normal[0]) + SQ(normal[2]));
    if ((dxy < 0.01) && (dxy > -0.01)) {
        var_f2 = 1.57f;
    } else {
        var_f12 = ABS(normal[1]);
        var_f2 = func_global_asm_80611BB4(var_f12, dxy);
    }
    temp_f0_2 = var_f2 * 57.29577791868205;
    if (temp_f0_2 < 10.0) {
        return 1;
    }
    if (temp_f0_2 < 45.0) {
        return 2;
    } else {
        return 0;
    }
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8066D4DC)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_70FD0/func_global_asm_8066D4DC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s16 func_global_asm_8066D4DC(s16 *arg0, u8 *arg1) {
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp54;
    s16 sp42;
    f32 sp38;
    f32 sp34;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 temp_f0_134;
    f32 temp_f10_104;
    f32 temp_f10_113;
    f32 temp_f10_318;
    f32 temp_f10_338;
    f32 temp_f10_369;
    f32 temp_f10_399;
    f32 temp_f10_425;
    f32 temp_f10_72;
    f32 temp_f18_392;
    f32 temp_f2_151;
    f32 temp_f2_438;
    f32 temp_f4_112;
    f32 temp_f4_345;
    f32 temp_f4_377;
    f32 temp_f4_386;
    f32 temp_f4_393;
    f32 temp_f4_86;
    f32 temp_f6_115;
    f32 temp_f6_127;
    f32 temp_f6_314;
    f32 temp_f6_326;
    f32 temp_f6_353;
    f32 temp_f6_65;
    f32 temp_f6_94;
    f32 temp_f8_102;
    f32 temp_f8_121;
    f32 temp_f8_316;
    f32 temp_f8_332;
    f32 temp_f8_361;
    f32 temp_f8_79;
    f32 var_f12_168;
    f32 var_f12_200;
    f32 var_f14_181;
    f32 var_f2_141;
    f64 temp_f0_188;
    f64 temp_f2_211;
    s16 temp_t2_464;
    s16 temp_v1_461;
    s16 var_v1_242;

    temp_f6_65 = (f32) (M2C_FIELD(arg0, s16 *, 0xC) - M2C_FIELD(arg0, s16 *, 0));
    sp9C = temp_f6_65;
    temp_f10_72 = (f32) (M2C_FIELD(arg0, s16 *, 0xE) - M2C_FIELD(arg0, s16 *, 2));
    spA0 = temp_f10_72;
    temp_f8_79 = (f32) (M2C_FIELD(arg0, s16 *, 0x10) - M2C_FIELD(arg0, s16 *, 4));
    spA4 = temp_f8_79;
    temp_f4_86 = (f32) (M2C_FIELD(arg0, s16 *, 6) - M2C_FIELD(arg0, s16 *, 0));
    sp90 = temp_f4_86;
    sp18 = temp_f6_65;
    temp_f6_94 = (f32) (M2C_FIELD(arg0, s16 *, 8) - M2C_FIELD(arg0, s16 *, 2));
    sp94 = temp_f6_94;
    sp1C = temp_f10_72;
    sp20 = temp_f8_79;
    temp_f8_102 = sp1C;
    sp1C = temp_f4_86;
    temp_f10_104 = (f32) (M2C_FIELD(arg0, s16 *, 0xA) - M2C_FIELD(arg0, s16 *, 4));
    sp24 = temp_f8_102;
    sp98 = temp_f10_104;
    sp20 = temp_f10_104;
    temp_f4_112 = (temp_f8_102 * temp_f10_104) - (temp_f6_94 * temp_f8_79);
    temp_f10_113 = sp1C;
    sp1C = temp_f6_94;
    temp_f6_115 = sp20;
    sp84 = temp_f4_112;
    sp20 = temp_f4_112;
    temp_f8_121 = (temp_f8_79 * temp_f10_113) - (temp_f6_115 * sp18);
    sp88 = temp_f8_121;
    temp_f6_127 = (sp18 * temp_f6_94) - (temp_f10_113 * sp24);
    sp8C = temp_f6_127;
    temp_f0_134 = sqrtf((temp_f6_127 * temp_f6_127) + ((temp_f4_112 * temp_f4_112) + (temp_f8_121 * temp_f8_121)));
    var_f2_141 = temp_f0_134;
    if ((f64) temp_f0_134 < 0.01) {
        var_f2_141 = 0.01f;
    }
    temp_f2_151 = 1.0f / var_f2_141;
    sp78 = sp84 * temp_f2_151;
    sp7C = sp88 * temp_f2_151;
    sp80 = sp8C * temp_f2_151;
    if (sp84 >= 0.0f) {
        var_f12_168 = sp84;
    } else {
        var_f12_168 = (f32) (0.0 - (f64) sp84);
    }
    if (sp8C >= 0.0f) {
        var_f14_181 = sp8C;
    } else {
        var_f14_181 = (f32) (m2c_glue_f64(0U, 0U) - (f64) sp8C);
    }
    temp_f0_188 = (f64) var_f14_181;
    if ((temp_f0_188 < 0.01) && (temp_f0_188 > -0.01)) {
        var_f12_200 = 1.57f;
    } else {
        var_f12_200 = func_global_asm_80611BB4(var_f12_168, var_f14_181);
    }
    temp_f2_211 = (f64) sp84;
    if ((m2c_glue_f64(0U, 0U) <= temp_f2_211) && (m2c_glue_f64(0U, 0U) <= (f64) sp8C)) {
        sp42 = (s16) (s32) ((f64) (f32) ((f64) var_f12_200 * 57.29577791868205) * 11.375);
    }
    var_v1_242 = sp42;
    if ((m2c_glue_f64(0U, 0U) <= temp_f2_211) && ((f64) sp8C < m2c_glue_f64(0U, 0U))) {
        var_v1_242 = (s16) (s32) ((180.0 - (f64) (f32) ((f64) var_f12_200 * 57.29577791868205)) * 11.375);
    }
    if ((temp_f2_211 < m2c_glue_f64(0U, 0U)) && ((f64) sp8C < m2c_glue_f64(0U, 0U))) {
        var_v1_242 = (s16) (s32) (((f64) (f32) ((f64) var_f12_200 * 57.29577791868205) + 180.0) * 11.375);
    }
    if ((temp_f2_211 < m2c_glue_f64(0U, 0U)) && (m2c_glue_f64(0U, 0U) <= (f64) sp8C)) {
        var_v1_242 = (s16) (s32) ((360.0 - (f64) (f32) ((f64) var_f12_200 * 57.29577791868205)) * 11.375);
    }
    temp_f6_314 = sp78 * 20.0f;
    temp_f8_316 = sp7C * 20.0f;
    temp_f10_318 = sp80 * 20.0f;
    sp78 = temp_f6_314;
    sp7C = temp_f8_316;
    sp80 = temp_f10_318;
    temp_f6_326 = temp_f6_314 + (f32) M2C_FIELD(arg0, s16 *, 0);
    sp68 = temp_f6_326;
    temp_f8_332 = temp_f8_316 + (f32) M2C_FIELD(arg0, s16 *, 2);
    sp6C = temp_f8_332;
    temp_f10_338 = temp_f10_318 + (f32) M2C_FIELD(arg0, s16 *, 4);
    sp70 = temp_f10_338;
    temp_f4_345 = (f32) (M2C_FIELD(arg0, s16 *, 0) - M2C_FIELD(arg0, s16 *, 6));
    sp9C = temp_f4_345;
    sp24 = temp_f6_326;
    temp_f6_353 = (f32) (M2C_FIELD(arg0, s16 *, 2) - M2C_FIELD(arg0, s16 *, 8));
    spA0 = temp_f6_353;
    sp20 = temp_f8_332;
    temp_f8_361 = (f32) (M2C_FIELD(arg0, s16 *, 4) - M2C_FIELD(arg0, s16 *, 0xA));
    spA4 = temp_f8_361;
    sp1C = temp_f10_338;
    temp_f10_369 = (f32) (M2C_FIELD(arg0, s16 *, 0) - M2C_FIELD(arg0, s16 *, 0xC));
    sp90 = temp_f10_369;
    sp18 = temp_f4_345;
    temp_f4_377 = (f32) (M2C_FIELD(arg0, s16 *, 2) - M2C_FIELD(arg0, s16 *, 0xE));
    sp94 = temp_f4_377;
    sp28 = temp_f10_369;
    temp_f4_386 = (f32) (M2C_FIELD(arg0, s16 *, 4) - M2C_FIELD(arg0, s16 *, 0x10));
    sp98 = temp_f4_386;
    temp_f18_392 = (temp_f6_353 * temp_f4_386) - (sp94 * temp_f8_361);
    temp_f4_393 = sp28;
    sp28 = temp_f6_353;
    temp_f10_399 = (temp_f8_361 * temp_f4_393) - (sp98 * sp18);
    sp38 = temp_f10_399;
    sp34 = (sp18 * temp_f4_377) - (temp_f4_393 * temp_f6_353);
    temp_f10_425 = -(((f32) M2C_FIELD(arg0, s16 *, 6) * temp_f18_392) + (sp38 * (f32) M2C_FIELD(arg0, s16 *, 8)) + (sp34 * (f32) M2C_FIELD(arg0, s16 *, 0xA)));
    sp54 = temp_f10_425;
    temp_f2_438 = (sp1C * sp34) + ((temp_f18_392 * sp24) + (temp_f10_399 * sp20)) + sp54;
    if ((!(m2c_glue_f64(0U, 0U) < (f64) temp_f2_438) || !(m2c_glue_f64(0U, 0U) < (f64) temp_f10_425)) && (!((f64) temp_f2_438 < m2c_glue_f64(0U, 0U)) || !((f64) sp54 < m2c_glue_f64(0U, 0U)))) {
        temp_v1_461 = var_v1_242 - 0x800;
        temp_t2_464 = temp_v1_461;
        var_v1_242 = temp_t2_464;
        if (temp_t2_464 < 0) {
            var_v1_242 = temp_t2_464 + 0xFFF;
        }
        *arg1 = 1;
    } else {
        *arg1 = 0;
    }
    return var_v1_242;
}
#endif

typedef struct {
    s32 sp4C[9];
    s16 sp70;
    s8 sp72;
    s8 sp73;
    u8 sp74;
    s8 sp75;
    s8 sp76;
    s8 sp77;
    u8 sp78;
    s8 sp79;
} Struct8066DB40_stack4C;

s32 func_global_asm_8066DB40(Struct8066DB40_arg0 *arg0, Struct8066DB40_arg1 *arg1) {
    s16 temp_a0;
    s16 temp_v1;
    Struct8066DB40_stack4C sp4C;
    f32 sp48;
    s64 sp40;
    s64 sp38;
    s64 sp30;
    s64 sp28;
    s16 temp_v0;

    sp4C.sp4C[0] = arg0->unk0[0];
    sp4C.sp4C[1] = arg0->unk0[1];
    sp4C.sp4C[2] = arg0->unk0[2];
    sp4C.sp4C[3] = arg0->unk0[3];
    sp4C.sp4C[4] = arg0->unk0[4];
    sp4C.sp4C[5] = arg0->unk0[5];
    sp4C.sp4C[6] = arg0->unk0[6];
    sp4C.sp4C[7] = arg0->unk0[7];
    sp4C.sp4C[8] = arg0->unk0[8];

    sp4C.sp4C[0] *= 8; \
    sp4C.sp4C[1] *= 8; \
    sp4C.sp4C[2] *= 8;
    sp4C.sp4C[3] *= 8;
    sp4C.sp4C[4] *= 8;
    sp4C.sp4C[5] *= 8;
    sp4C.sp4C[6] *= 8; \
    sp4C.sp4C[7] *= 8; \
    sp4C.sp4C[8] *= 8;

    sp4C.sp70 = arg0->unk12;
    sp4C.sp74 = arg0->unk14;
    sp4C.sp75 = 0;
    sp4C.sp77 = 0;
    if (arg0->unk16 & 4) {
        sp4C.sp79 = 1;
    } else {
        sp4C.sp79 = 0;
    }
    sp4C.sp78 = arg0->unk15;
    sp4C.sp73 = 1;
    func_global_asm_8066DD34(&sp28);
    arg1->unk0 = sp28;
    arg1->unk8 = sp30;
    arg1->unk10 = sp38;
    arg1->unk18 = sp40;
    arg1->unk20 = sp48;

    temp_a0 = arg0->unk0[4]; // a0
    temp_v1 = arg0->unk0[1]; // v1

    // fake match
    if ((temp_v0 && temp_v0) && temp_v0) {
    }

    arg1->unk24 = MIN(temp_v1, temp_a0);
    temp_v1 = arg1->unk24;
    temp_v0 = arg0->unk0[7];
    arg1->unk24 = MIN(temp_v1, temp_v0);
    temp_a0 = arg0->unk0[4];
    temp_v1 = arg0->unk0[1];
    arg1->unk26 = MAX(temp_v1, temp_a0);
    arg1->unk26 = MAX(arg1->unk26, arg0->unk0[7]);
    return 1;
}

// 64 bit stuff
#if 1 // NMDRAFT func_global_asm_8066DD34
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_70FD0/func_global_asm_8066DD34.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_8066DD34(void *arg0) {
    s32 sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    u32 sp5C;
    s32 sp58;
    u32 sp54;
    s32 sp50;
    u32 sp4C;
    s32 sp48;
    u32 sp44;
    s32 sp40;
    u32 sp3C;
    s32 sp38;
    u32 sp2C;
    s32 sp28;
    u32 sp24;
    s32 sp20;
    f32 temp_f0_174;
    s32 temp_a1_14;
    s32 temp_a2_130;
    s32 temp_a2_146;
    s32 temp_a2_155;
    s32 temp_a2_40;
    s32 temp_a3_106;
    s32 temp_a3_113;
    s32 temp_a3_39;
    s32 temp_a3_93;
    s32 temp_t1_32;
    s32 temp_t3_26;
    s32 temp_t4_15;
    s32 temp_t6_186;
    s32 temp_t6_211;
    s32 temp_t6_235;
    s32 temp_t8_20;
    s32 temp_t8_8;
    u32 temp_a1_167;
    u32 temp_a3_131;
    u32 temp_a3_145;
    u32 temp_a3_154;
    u32 temp_t1_164;
    u32 temp_t3_125;
    u32 temp_t5_188;
    u32 temp_t5_212;
    u32 temp_t5_236;
    u32 temp_t9_121;
    u32 temp_v1_49;
    u32 temp_v1_69;
    u32 temp_v1_89;
    u64 temp_ret_102;
    u64 temp_ret_109;
    u64 temp_ret_116;
    u64 temp_ret_141;
    u64 temp_ret_150;
    u64 temp_ret_159;
    u64 temp_ret_42;
    u64 temp_ret_49;
    u64 temp_ret_62;
    u64 temp_ret_69;
    u64 temp_ret_82;
    u64 temp_ret_89;

    temp_t8_8 = M2C_FIELD(arg0, s32 *, 0x24) - M2C_FIELD(arg0, s32 *, 0x30);
    sp78 = temp_t8_8 >> 0x1F;
    sp7C = temp_t8_8;
    temp_a1_14 = M2C_FIELD(arg0, s32 *, 0x28) - M2C_FIELD(arg0, s32 *, 0x34);
    temp_t4_15 = temp_a1_14 >> 0x1F;
    sp80 = temp_t4_15;
    sp84 = temp_a1_14;
    temp_t8_20 = M2C_FIELD(arg0, s32 *, 0x2C) - M2C_FIELD(arg0, s32 *, 0x38);
    sp88 = temp_t8_20 >> 0x1F;
    sp8C = temp_t8_20;
    temp_t3_26 = M2C_FIELD(arg0, s32 *, 0x24) - M2C_FIELD(arg0, s32 *, 0x3C);
    sp60 = temp_t3_26 >> 0x1F;
    sp64 = temp_t3_26;
    temp_t1_32 = M2C_FIELD(arg0, s32 *, 0x28) - M2C_FIELD(arg0, s32 *, 0x40);
    sp68 = temp_t1_32 >> 0x1F;
    sp6C = temp_t1_32;
    temp_a3_39 = M2C_FIELD(arg0, s32 *, 0x2C) - M2C_FIELD(arg0, s32 *, 0x44);
    temp_a2_40 = temp_a3_39 >> 0x1F;
    sp70 = temp_a2_40;
    sp74 = temp_a3_39;
    temp_ret_42 = __ll_mul(/* u64+0x0 */ temp_t4_15, /* u64+0x4 */ temp_a1_14, /* u64+0x0 */ temp_a2_40, /* u64+0x4 */ temp_a3_39);
    sp40 = temp_ret_42;
    sp44 = (u32) temp_ret_42;
    temp_ret_49 = __ll_mul(/* u64+0x0 */ sp88, /* u64+0x4 */ sp8C, /* u64+0x0 */ sp68, /* u64+0x4 */ sp6C);
    temp_v1_49 = (u32) temp_ret_49;
    M2C_FIELD(arg0, u32 *, 4) = (u32) (sp44 - temp_v1_49);
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((sp40 - temp_ret_49) - (sp44 < temp_v1_49));
    temp_ret_62 = __ll_mul(/* u64+0x0 */ sp88, /* u64+0x4 */ sp8C, /* u64+0x0 */ sp60, /* u64+0x4 */ sp64);
    sp40 = temp_ret_62;
    sp44 = (u32) temp_ret_62;
    temp_ret_69 = __ll_mul(/* u64+0x0 */ sp78, /* u64+0x4 */ sp7C, /* u64+0x0 */ temp_a2_40, /* u64+0x4 */ temp_a3_39);
    temp_v1_69 = (u32) temp_ret_69;
    M2C_FIELD(arg0, u32 *, 0xC) = (u32) (sp44 - temp_v1_69);
    M2C_FIELD(arg0, s32 *, 8) = (s32) ((sp40 - temp_ret_69) - (sp44 < temp_v1_69));
    temp_ret_82 = __ll_mul(/* u64+0x0 */ sp78, /* u64+0x4 */ sp7C, /* u64+0x0 */ sp68, /* u64+0x4 */ sp6C);
    sp40 = temp_ret_82;
    sp44 = (u32) temp_ret_82;
    temp_ret_89 = __ll_mul(/* u64+0x0 */ sp80, /* u64+0x4 */ temp_a1_14, /* u64+0x0 */ sp60, /* u64+0x4 */ sp64);
    temp_v1_89 = (u32) temp_ret_89;
    temp_a3_93 = M2C_FIELD(arg0, s32 *, 0x34);
    M2C_FIELD(arg0, u32 *, 0x14) = (u32) (sp44 - temp_v1_89);
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) ((sp40 - temp_ret_89) - (sp44 < temp_v1_89));
    temp_ret_102 = __ll_mul(/* u64+0x0 */ M2C_FIELD(arg0, s32 *, 8), /* u64+0x4 */ M2C_FIELD(arg0, u32 *, 0xC), /* u64+0x0 */ (temp_a3_93 >> 0x1F), /* u64+0x4 */ temp_a3_93);
    sp38 = temp_ret_102;
    sp3C = (u32) temp_ret_102;
    temp_a3_106 = M2C_FIELD(arg0, s32 *, 0x30);
    temp_ret_109 = __ll_mul(/* u64+0x0 */ M2C_FIELD(arg0, s32 *, 0), /* u64+0x4 */ M2C_FIELD(arg0, u32 *, 4), /* u64+0x0 */ (temp_a3_106 >> 0x1F), /* u64+0x4 */ temp_a3_106);
    sp40 = temp_ret_109;
    sp44 = (u32) temp_ret_109;
    temp_a3_113 = M2C_FIELD(arg0, s32 *, 0x38);
    temp_ret_116 = __ll_mul(/* u64+0x0 */ M2C_FIELD(arg0, s32 *, 0x10), /* u64+0x4 */ M2C_FIELD(arg0, u32 *, 0x14), /* u64+0x0 */ (temp_a3_113 >> 0x1F), /* u64+0x4 */ temp_a3_113);
    temp_t9_121 = (u32) temp_ret_116 + sp44;
    temp_t3_125 = temp_t9_121 + sp3C;
    temp_a2_130 = M2C_FIELD(arg0, s32 *, 8);
    temp_a3_131 = M2C_FIELD(arg0, u32 *, 0xC);
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) -(s32) temp_t3_125;
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) (~((temp_t3_125 < sp3C) + ((temp_t9_121 < sp44) + temp_ret_116 + sp40) + sp38) + (temp_t3_125 == 0));
    sp20 = temp_a2_130;
    sp24 = temp_a3_131;
    temp_ret_141 = __ll_mul(/* u64+0x0 */ temp_a2_130, /* u64+0x4 */ temp_a3_131, /* u64+0x0 */ temp_a2_130, /* u64+0x4 */ temp_a3_131);
    sp28 = temp_ret_141;
    sp2C = (u32) temp_ret_141;
    temp_a3_145 = M2C_FIELD(arg0, u32 *, 4);
    temp_a2_146 = M2C_FIELD(arg0, s32 *, 0);
    sp24 = temp_a3_145;
    sp20 = temp_a2_146;
    temp_ret_150 = __ll_mul(/* u64+0x0 */ temp_a2_146, /* u64+0x4 */ temp_a3_145, /* u64+0x0 */ temp_a2_146, /* u64+0x4 */ temp_a3_145);
    sp38 = temp_ret_150;
    sp3C = (u32) temp_ret_150;
    temp_a3_154 = M2C_FIELD(arg0, u32 *, 0x14);
    temp_a2_155 = M2C_FIELD(arg0, s32 *, 0x10);
    sp24 = temp_a3_154;
    sp20 = temp_a2_155;
    temp_ret_159 = __ll_mul(/* u64+0x0 */ temp_a2_155, /* u64+0x4 */ temp_a3_154, /* u64+0x0 */ temp_a2_155, /* u64+0x4 */ temp_a3_154);
    temp_t1_164 = (u32) temp_ret_159 + sp3C;
    temp_a1_167 = temp_t1_164 + sp2C;
    temp_f0_174 = sqrtf(__ll_to_f(/* s64+0x0 */ ((temp_a1_167 < sp2C) + ((temp_t1_164 < sp3C) + temp_ret_159 + sp38) + sp28), /* s64+0x4 */ temp_a1_167));
    M2C_FIELD(arg0, f32 *, 0x20) = temp_f0_174;
    if ((f64) temp_f0_174 == 0.0) {
        return 0;
    }
    temp_t6_186 = M2C_FIELD(arg0, s32 *, 0);
    temp_t5_188 = M2C_FIELD(arg0, u32 *, 4);
    sp20 = temp_t6_186;
    sp24 = temp_t5_188;
    if (temp_t6_186 >= 0) {
        if (temp_t6_186 <= 0) {

        }
        sp58 = temp_t6_186;
        sp5C = temp_t5_188;
    } else {
        sp5C = 0 - sp24;
        sp58 = (0 - sp20) - (sp24 > 0U);
    }
    temp_t6_211 = M2C_FIELD(arg0, s32 *, 8);
    temp_t5_212 = M2C_FIELD(arg0, u32 *, 0xC);
    sp20 = temp_t6_211;
    sp24 = temp_t5_212;
    if (temp_t6_211 >= 0) {
        if (temp_t6_211 <= 0) {

        }
        sp50 = temp_t6_211;
        sp54 = temp_t5_212;
    } else {
        sp54 = 0 - sp24;
        sp50 = (0 - sp20) - (sp24 > 0U);
    }
    temp_t6_235 = M2C_FIELD(arg0, s32 *, 0x10);
    temp_t5_236 = M2C_FIELD(arg0, u32 *, 0x14);
    sp20 = temp_t6_235;
    sp24 = temp_t5_236;
    if (temp_t6_235 >= 0) {
        if (temp_t6_235 <= 0) {

        }
        sp48 = temp_t6_235;
        sp4C = temp_t5_236;
    } else {
        sp4C = 0 - sp24;
        sp48 = (0 - sp20) - (sp24 > 0U);
    }
    if ((sp48 >= sp58) && ((sp58 < sp48) || (sp4C >= sp5C)) && (sp48 >= sp50) && ((sp50 < sp48) || (sp4C >= sp54))) {
        M2C_FIELD(arg0, s8 *, 0x4A) = 0;
    }
    if ((sp50 >= sp58) && ((sp58 < sp50) || (sp54 >= sp5C)) && (sp50 >= sp48) && ((sp48 < sp50) || (sp54 >= sp4C))) {
        M2C_FIELD(arg0, s8 *, 0x4A) = 1;
    }
    if ((sp58 >= sp50) && ((sp50 < sp58) || (sp5C >= sp54)) && (sp58 >= sp48) && ((sp48 < sp58) || (sp5C >= sp4C))) {
        M2C_FIELD(arg0, s8 *, 0x4A) = 2;
    }
    return 1;
}
#endif

void func_global_asm_8066E21C(LedgeInfo *ledgeInfo) {
    LedgeInfo8C *current;
    LedgeInfo8C *next;
    LedgeInfo90 *current2;
    LedgeInfo90 *next2;

    if (ledgeInfo) {
        current = ledgeInfo->unk8C;
        while (current) {
            next = current->next;
            free(current);
            current = next;
        }
        current2 = ledgeInfo->unk90;
        while (current2) {
            next2 = current2->next;
            free(current2);
            current2 = next2;
        }
        if (ledgeInfo->unkA0) {
            free(ledgeInfo->unkA0);
        }
        if (ledgeInfo->unk98) {
            free(ledgeInfo->unk98);
        }
        free(ledgeInfo);
    }
}

#if 1 // NMDRAFT func_global_asm_8066E2C0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_70FD0/func_global_asm_8066E2C0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void *func_global_asm_8066E2C0(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6, void *arg7, s32 arg8, s32 *arg9) {
    void *sp54;
    void *sp4C;
    f32 temp_f16_116;
    f32 temp_f6_167;
    s32 *var_s0_28;
    s32 *var_s0_59;
    s32 *var_s0_82;
    s32 *var_v0_110;
    s32 temp_f4_66;
    s32 temp_f8_37;
    s32 temp_s2_139;
    s32 temp_s2_81;
    s32 temp_s3_27;
    s32 temp_s3_57;
    s32 temp_t5_191;
    s32 temp_t8_130;
    s32 var_a0_108;
    s32 var_a0_159;
    s32 var_s1_31;
    s32 var_v1_107;
    s32 var_v1_158;
    void **var_s2_29;
    void **var_s2_61;
    void *temp_s5_24;
    void *temp_v0_148;
    void *temp_v0_34;
    void *temp_v0_63;
    void *temp_v0_89;
    void *temp_v0_97;
    void *var_a1_109;
    void *var_a1_160;
    void *var_a3_103;
    void *var_a3_155;
    void *var_s0_141;
    void *var_v0_161;

    func_global_asm_8066E72C(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    temp_s5_24 = M2C_ERROR(/* Read from unset register $v0 */);
    if (arg9 != NULL) {
        temp_s3_27 = *arg9;
        var_s0_28 = arg9 + 4;
        var_s2_29 = M2C_ERROR(/* Read from unset register $v0 */) + 0x8C;
        var_s1_31 = 0;
        if (temp_s3_27 > 0) {
            do {
                temp_v0_34 = malloc(0x2CU);
                M2C_FIELD(temp_v0_34, s32 *, 0x28) = 0;
                temp_f8_37 = *var_s0_28;
                var_s1_31 += 1;
                var_s0_28 += 0x14;
                M2C_FIELD(temp_v0_34, s32 *, 0) = temp_f8_37;
                M2C_FIELD(temp_v0_34, f32 *, 4) = (f32) M2C_FIELD(var_s0_28, f32 *, -0x10);
                M2C_FIELD(temp_v0_34, f32 *, 8) = (f32) M2C_FIELD(var_s0_28, f32 *, -0xC);
                M2C_FIELD(temp_v0_34, f32 *, 0xC) = (f32) M2C_FIELD(var_s0_28, f32 *, -8);
                M2C_FIELD(temp_v0_34, s8 *, 0x26) = 1;
                M2C_FIELD(temp_v0_34, s16 *, 0x24) = 0;
                M2C_FIELD(temp_v0_34, s8 *, 0x27) = 0;
                M2C_FIELD(temp_v0_34, s32 *, 0x20) = (s32) M2C_FIELD(var_s0_28, s32 *, -4);
                *var_s2_29 = temp_v0_34;
                var_s2_29 = temp_v0_34 + 0x28;
            } while (var_s1_31 != temp_s3_27);
            var_s1_31 = 0;
        }
        temp_s3_57 = *var_s0_28;
        var_s0_59 = var_s0_28 + 4;
        var_s2_61 = temp_s5_24 + 0x90;
        if (temp_s3_57 > 0) {
            do {
                temp_v0_63 = malloc(0x20U);
                M2C_FIELD(temp_v0_63, s32 *, 0x1C) = 0;
                temp_f4_66 = *var_s0_59;
                var_s1_31 += 1;
                var_s0_59 += 0x10;
                M2C_FIELD(temp_v0_63, s32 *, 0) = temp_f4_66;
                M2C_FIELD(temp_v0_63, f32 *, 4) = (f32) M2C_FIELD(var_s0_59, f32 *, -0xC);
                M2C_FIELD(temp_v0_63, f32 *, 8) = (f32) M2C_FIELD(var_s0_59, f32 *, -8);
                M2C_FIELD(temp_v0_63, s32 *, 0x18) = (s32) M2C_FIELD(var_s0_59, s32 *, -4);
                *var_s2_61 = temp_v0_63;
                var_s2_61 = temp_v0_63 + 0x1C;
            } while (var_s1_31 != temp_s3_57);
            var_s1_31 = 0;
        }
        temp_s2_81 = *var_s0_59;
        var_s0_82 = var_s0_59 + 4;
        M2C_FIELD(temp_s5_24, s32 *, 0x9C) = temp_s2_81;
        if (temp_s2_81 != 0) {
            temp_v0_89 = malloc(temp_s2_81 * 0x2C);
            M2C_FIELD(temp_s5_24, void **, 0xA0) = temp_v0_89;
            sp4C = temp_v0_89;
            temp_v0_97 = malloc(temp_s2_81 * 0x58);
            M2C_FIELD(temp_s5_24, void **, 0xA4) = temp_v0_97;
            M2C_FIELD(temp_s5_24, void **, 0xA8) = temp_v0_97;
        }
        var_a3_103 = sp4C;
        if (temp_s2_81 > 0) {
            do {
                var_v1_107 = 0;
                var_a0_108 = 0;
                var_a1_109 = var_a3_103;
                var_v0_110 = var_s0_82;
loop_13:
                var_a0_108 += 1;
                var_a1_109 += 4;
                M2C_FIELD(var_a1_109, f32 *, -4) = (f32) M2C_FIELD(var_v0_110, s32 *, 0);
                temp_f16_116 = M2C_FIELD(var_v0_110, f32 *, 4);
                var_v1_107 += 3;
                var_v0_110 += 0xC;
                M2C_FIELD(var_a1_109, f32 *, 8) = temp_f16_116;
                M2C_FIELD(var_a1_109, f32 *, 0x14) = (f32) M2C_FIELD(var_v0_110, f32 *, -4);
                if (var_a0_108 != 3) {
                    goto loop_13;
                }
                M2C_FIELD(var_a3_103, s16 *, 0x28) = (s16) *((var_v1_107 * 4) + var_s0_82);
                temp_t8_130 = *(((var_v1_107 + 1) * 4) + var_s0_82);
                var_s1_31 += 1;
                M2C_FIELD(var_a3_103, s8 *, 0x2A) = 1;
                var_s0_82 += 0x2C;
                var_a3_103 += 0x2C;
                M2C_FIELD(var_a3_103, s32 *, -8) = temp_t8_130;
            } while (var_s1_31 != temp_s2_81);
            var_s1_31 = 0;
        }
        temp_s2_139 = *var_s0_82;
        var_s0_141 = var_s0_82 + 4;
        M2C_FIELD(temp_s5_24, s32 *, 0x94) = temp_s2_139;
        if (temp_s2_139 != 0) {
            temp_v0_148 = malloc(temp_s2_139 * 0x58);
            M2C_FIELD(temp_s5_24, void **, 0x98) = temp_v0_148;
            sp54 = temp_v0_148;
        }
        var_a3_155 = sp54;
        if (temp_s2_139 > 0) {
            do {
                var_v1_158 = 0;
                var_a0_159 = 0;
                var_a1_160 = var_a3_155;
                var_v0_161 = var_s0_141;
loop_20:
                var_a0_159 += 1;
                var_a1_160 += 4;
                M2C_FIELD(var_a1_160, f32 *, -4) = (f32) M2C_FIELD(var_v0_161, f32 *, 0);
                temp_f6_167 = M2C_FIELD(var_v0_161, f32 *, 4);
                var_v1_158 += 3;
                var_v0_161 += 0xC;
                M2C_FIELD(var_a1_160, f32 *, 8) = temp_f6_167;
                M2C_FIELD(var_a1_160, f32 *, 0x14) = (f32) M2C_FIELD(var_v0_161, f32 *, -4);
                if (var_a0_159 != 3) {
                    goto loop_20;
                }
                M2C_FIELD(var_a3_155, s16 *, 0x54) = (s16) *((var_v1_158 * 4) + var_s0_141);
                M2C_FIELD(var_a3_155, s32 *, 0x48) = (s32) *(((var_v1_158 + 1) * 4) + var_s0_141);
                M2C_FIELD(var_a3_155, s32 *, 0x4C) = (s32) *(((var_v1_158 + 2) * 4) + var_s0_141);
                temp_t5_191 = *(((var_v1_158 + 3) * 4) + var_s0_141);
                var_s1_31 += 1;
                M2C_FIELD(var_a3_155, s8 *, 0x56) = 1;
                var_s0_141 += 0x34;
                var_a3_155 += 0x58;
                M2C_FIELD(var_a3_155, s32 *, -8) = temp_t5_191;
            } while (var_s1_31 != temp_s2_139);
        }
    }
    return temp_s5_24;
}
#endif

void func_global_asm_8066E5CC(Actor *arg0, s32 arg1, u16 arg2) {
    LedgeInfo8C *temp_v0 = func_global_asm_8066EAEC(arg0, arg1);
    if (temp_v0) {
        temp_v0->unk24 = arg2;
    }
}

void func_global_asm_8066E5F8(Actor *arg0, s32 arg1, u8 arg2) {
    LedgeInfo8C *temp_v0 = func_global_asm_8066EAEC(arg0, arg1);
    if (temp_v0) {
        temp_v0->unk27 |= arg2;
    }
}

void func_global_asm_8066E62C(Actor *arg0, s32 arg1, u8 arg2) {
    LedgeInfo8C *temp_v0 = func_global_asm_8066EAEC(arg0, arg1);
    if (temp_v0) {
        temp_v0->unk27 &= ~arg2;
    }
}

void func_global_asm_8066E664(Actor *arg0, s32 arg1, u8 arg2) {
    LedgeInfo *ledgeInfo;
    LedgeInfoA0 *phi_a2;
    s32 i;

    ledgeInfo = arg0->ledge_info_pointer;
    if (arg0->ledge_info_pointer) {
        phi_a2 = ledgeInfo->unkA0;
        for (i = 0; i < ledgeInfo->unk9C; i++) {
            if (arg1 == phi_a2[i].unk28) {
                phi_a2[i].unk2A = arg2;
            }
        }
    }
}

void func_global_asm_8066E6C8(Actor *arg0, s32 arg1, u8 arg2) {
    LedgeInfo *ledgeInfo;
    LedgeInfo98 *phi_a2;
    s32 i;

    ledgeInfo = arg0->ledge_info_pointer;
    if (arg0->ledge_info_pointer) {
        phi_a2 = ledgeInfo->unk98;
        for (i = 0; i < ledgeInfo->unk94; i++) {
            if (arg1 == phi_a2[i].unk54) {
                phi_a2[i].unk56 = arg2;
            }
        }
    }
}

void func_global_asm_8066E72C(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6, void *arg7, s32 arg8) {
    LedgeInfo *ledgeInfo = malloc(0xC4); // TODO: sizeof(LedgeInfo) + something?

    ledgeInfo->unk0 = arg0 * 8.0f;
    ledgeInfo->unk4 = arg1 * 8.0f;
    ledgeInfo->unk8 = arg2 * 8.0f;
    ledgeInfo->unkC = arg4 * arg3 * 8.0f;
    ledgeInfo->unk10 = arg5 * arg3 * 8.0f;
    ledgeInfo->unk14 = arg4;
    ledgeInfo->unk18 = arg5;
    ledgeInfo->unk70 = arg6;
    ledgeInfo->unk74[0] = arg7;
    ledgeInfo->unk74[1] = arg8;
    ledgeInfo->unk7C = -1;
    ledgeInfo->unk80 = -2;
    ledgeInfo->unk84 = -1;
    ledgeInfo->unk88 = -1;
    ledgeInfo->unk60 = 0;
    ledgeInfo->unk6C = 0;
    ledgeInfo->unk24 = 0;
    ledgeInfo->unk8C = NULL;
    ledgeInfo->unk90 = NULL;
    ledgeInfo->unk94 = 0;
    ledgeInfo->unk98 = NULL;
    ledgeInfo->unk9C = 0;
    ledgeInfo->unkA0 = NULL;
    ledgeInfo->unkA4 = 0;
    ledgeInfo->unkA8 = 0;
    ledgeInfo->unkAC = 0;
}

void func_global_asm_8066E854(Actor *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    s32 pad[3];
    LedgeInfo *temp_a1;
    LedgeInfo90 *temp_v0;
    LedgeInfo90 *temp_v1;
    LedgeInfo90 **phi_a0;

    temp_a1 = arg0->ledge_info_pointer;
    temp_v0 = malloc(sizeof(LedgeInfo90));
    temp_v0->next = NULL;
    temp_v0->unk0 = arg1;
    temp_v0->unk4 = arg2;
    temp_v0->unk8 = arg3;
    temp_v0->unk18 = arg4;
    temp_v0->unkC = 0;
    temp_v0->unk10 = 0;
    temp_v0->unk14 = 0;
    temp_v1 = temp_a1->unk90;
    phi_a0 = &temp_a1->unk90;
    while (temp_v1) {
        phi_a0 = &temp_v1->next;
        temp_v1 = temp_v1->next;
    }
    *phi_a0 = temp_v0;
}

void func_global_asm_8066E8E4(Actor *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    LedgeInfo8C **var_a0;
    LedgeInfo8C *var_v1;
    LedgeInfo8C *temp_v0;
    LedgeInfo *temp_a1;

    temp_a1 = arg0->ledge_info_pointer;
    temp_v0 = malloc(sizeof(LedgeInfo8C));
    temp_v0->next = NULL;
    var_a0 = &temp_a1->unk8C;
    temp_v0->unk0 = arg1;
    temp_v0->unk4 = arg2;
    temp_v0->unk8 = arg3;
    temp_v0->unkC = arg4;
    temp_v0->unk20 = arg5;
    temp_v0->unk10 = 0;
    temp_v0->unk14 = 0;
    temp_v0->unk18 = 0;
    temp_v0->unk1C = 0;
    temp_v0->unk26 = 1;
    temp_v0->unk24 = 0;
    temp_v0->unk27 = 0;
    var_v1 = temp_a1->unk8C;
    while (var_v1 != NULL) {
        var_a0 = &var_v1->next;
        var_v1 = var_v1->next;
    }
    *var_a0 = temp_v0;
}

void func_global_asm_8066E990(Actor *arg0) {
    LedgeInfo *ledgeInfo;
    LedgeInfo8C *current;
    LedgeInfo8C *next;

    ledgeInfo = arg0->ledge_info_pointer;
    if (ledgeInfo) {
        current = ledgeInfo->unk8C;
        while (current) {
            next = current->next;
            free(current);
            current = next;
        }
        ledgeInfo->unk8C = NULL;
    }
}

f32 func_global_asm_8066E9EC(Actor *arg0, s32 arg1, f32 arg2) {
    LedgeInfo *ledgeInfo;
    LedgeInfo8C *current;

    arg1--;
    ledgeInfo = arg0->ledge_info_pointer;
    current = ledgeInfo->unk8C;
    while (arg1-- && current) {
        current = current->next;
    }

    if (current) {
        if (arg2 != -1.0f) {
            current->unkC = arg2;
        }
        return current->unkC;
    }
    return -1.0f;
}

void func_global_asm_8066EA64(Actor *arg0, s32 arg1) {
    LedgeInfo8C *temp_v0 = func_global_asm_8066EAEC(arg0, arg1);
    if (temp_v0) {
        temp_v0->unk26 = 1;
    }
}

void func_global_asm_8066EA90(Actor *arg0, s32 arg1) {
    LedgeInfo8C *temp_v0 = func_global_asm_8066EAEC(arg0, arg1);
    if (temp_v0) {
        temp_v0->unk26 = 0;
    }
}

void func_global_asm_8066EABC(Actor *arg0) {
    LedgeInfo *ledgeInfo;
    LedgeInfo8C *current;

    ledgeInfo = arg0->ledge_info_pointer;
    if (ledgeInfo != NULL) {
        current = ledgeInfo->unk8C;
        while (current != NULL) {
            current->unk26 = 0;
            current = current->next;
        }
    }
}

LedgeInfo8C *func_global_asm_8066EAEC(Actor *arg0, s32 arg1) {
    LedgeInfo *ledgeInfo;
    LedgeInfo8C *current;

    ledgeInfo = arg0->ledge_info_pointer;
    arg1--;
    if (ledgeInfo != NULL) {
        current = ledgeInfo->unk8C;
        while (arg1 != 0 && current != NULL) {
            arg1--;
            current = current->next;
        }
        if (current != NULL) {
            return current;
        }
        return NULL;
    }
    return NULL;
}

void func_global_asm_8066EB40(Actor *arg0, f32 arg1) {
    LedgeInfo *ledgeInfo = arg0->ledge_info_pointer;
    ledgeInfo->unk14 = arg1;
}

void func_global_asm_8066EB50(Actor *actor, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    LedgeInfo *ledgeInfo = actor->ledge_info_pointer;
    if (actor->unk64 & 0x800) {
        arg4 = actor->unk120;
    }
    ledgeInfo->unk0 = arg1 * 8.0f;
    ledgeInfo->unk4 = arg2 * 8.0f;
    ledgeInfo->unk8 = arg3 * 8.0f;
    ledgeInfo->unkC = ledgeInfo->unk14 * arg4 * 8.0f;
    ledgeInfo->unk10 = ledgeInfo->unk18 * arg4 * 8.0f;
}

void func_global_asm_8066EBF4(Actor *arg0) {
    if (arg0->ledge_info_pointer) {
        if (!(arg0->object_properties_bitfield & 0x80000000) || ((arg0->object_properties_bitfield & 0x10) == 0)) {
            func_global_asm_8066EC6C(arg0->ledge_info_pointer);
        }
        if (!(arg0->unk64 & 8) || !(arg0->object_properties_bitfield & 0x10)) {
            func_global_asm_8066F06C(arg0->ledge_info_pointer);
        }
    }
}

// Loop, memcpy, matrix
#if 1 // NMDRAFT func_global_asm_8066EC6C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_70FD0/func_global_asm_8066EC6C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8066EC6C(LedgeInfo *arg0) {
    s32 sp118;
    s32 sp8C;
    Struct8066EE50_1 sp68;
    LedgeInfoA0 *temp_v0_14;
    LedgeInfoA0 *var_s0_43;
    LedgeInfoA0 *var_s5_40;
    Mtx *temp_s7_36;
    Struct8066EE50_1 *var_s2_45;
    f32 *var_s1_47;
    f32 *var_s3_46;
    s32 temp_t7_112;
    s32 temp_v0_49;
    s32 temp_v0_93;
    u8 var_v1_27;

    temp_v0_14 = arg0->unkA0;
    if (temp_v0_14 != NULL) {
        if (object_timer == arg0->unk88) {
            var_v1_27 = D_global_asm_807444FC;
        } else {
            var_v1_27 = (D_global_asm_807444FC ^ 1) & 0xFF;
        }
        temp_s7_36 = arg0->unk74[var_v1_27];
        sp118 = 0;
        sp8C = arg0->unkA4;
        var_s5_40 = temp_v0_14;
        if (arg0->unk9C > 0) {
            do {
                var_s0_43 = var_s5_40;
                var_s2_45 = &sp68;
                var_s3_46 = &sp68.unkC;
                var_s1_47 = &sp68.unk18;
loop_6:
                temp_v0_49 = var_s5_40->unk24;
                if (temp_v0_49 == -1) {
                    memcpy(&spCC[0], arg0->unk70, 0x40U);
                    guMtxXFMF((f32 (*)[4]) &spCC[0], m2c_bits_to_f32(var_s0_43->unk0), m2c_bits_to_f32(var_s0_43->unkC), m2c_bits_to_f32(var_s0_43->unk18), &var_s2_45->unk0, var_s3_46, var_s1_47);
                } else {
                    guMtxXFML(&temp_s7_36[(u32) temp_v0_49 >> 6], m2c_bits_to_f32(var_s0_43->unk0), m2c_bits_to_f32(var_s0_43->unkC), m2c_bits_to_f32(var_s0_43->unk18), &var_s2_45->unk0, var_s3_46, var_s1_47);
                }
                var_s1_47 += 4;
                var_s0_43 += 4;
                var_s2_45 += 4;
                var_s3_46 += 4;
                if (var_s1_47 != &sp8C) {
                    goto loop_6;
                }
                if (func_global_asm_8066EE50(&sp68, (Struct8066EE50_2 *) sp8C) != 0) {
                    if ((u8) var_s5_40->unk2A == 0) {
                        M2C_FIELD(sp8C, s8 *, 0x4B) = 0;
                    }
                    temp_v0_93 = var_s5_40->unk24;
                    if (temp_v0_93 == -1) {
                        M2C_FIELD(sp8C, s8 *, 0x4E) = -1;
                    } else {
                        M2C_FIELD(sp8C, s8 *, 0x4E) = (s8) ((u32) temp_v0_93 >> 6);
                    }
                    sp8C += 0x58;
                }
                var_s5_40 += 0x2C;
                temp_t7_112 = sp118 + 1;
                sp118 = temp_t7_112;
            } while (temp_t7_112 < arg0->unk9C);
        }
        arg0->unkA8 = sp8C;
    }
}
#endif

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} Struct8066EE50_1;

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
    s16 unk48;
    u8 unk4A;
    u8 next_state;
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    u8 unk4F;
    u8 unk50;
    u8 unk51;
} Struct8066EE50_2;

s32 func_global_asm_8066EE50(Struct8066EE50_1 *arg0, Struct8066EE50_2 *arg1) {
    Struct8066D250 sp20;

    sp20.vert[0].x = arg0->unk0;
    sp20.vert[0].y = arg0->unkC;
    sp20.vert[0].z = arg0->unk18;
    sp20.vert[1].x = arg0->unk4;
    sp20.vert[1].y = arg0->unk10;
    sp20.vert[1].z = arg0->unk1C;
    sp20.vert[2].x = arg0->unk8;
    sp20.vert[2].y = arg0->unk14;
    sp20.vert[2].z = arg0->unk20;
    if (func_global_asm_8066D250(&sp20) != 0) {
        return FALSE;
    }
    arg1->unk24 = arg0->unk0 * 8.0f;
    arg1->unk28 = arg0->unkC * 8.0f;
    arg1->unk2C = arg0->unk18 * 8.0f;
    arg1->unk30 = arg0->unk4 * 8.0f;
    arg1->unk34 = arg0->unk10 * 8.0f;
    arg1->unk38 = arg0->unk1C * 8.0f;
    arg1->unk3C = arg0->unk8 * 8.0f;
    arg1->unk40 = arg0->unk14 * 8.0f;
    arg1->unk44 = arg0->unk20 * 8.0f;
    sp20.unk12 = func_global_asm_8066D4DC(&sp20, &sp20.unk14);
    arg1->next_state = func_global_asm_8066D2F4(&sp20);
    arg1->unk4D = 0;
    arg1->unk4F = 0;
    arg1->unk51 = 0;
    arg1->unk50 = 0xFF;
    arg1->unk48 = sp20.unk12;
    arg1->unk4C = sp20.unk14;
    func_global_asm_8066DD34(arg1);
    return TRUE;
}

void func_global_asm_8066F06C(LedgeInfo *arg0) {
    LedgeInfo98 **new_var;
    s32 i;
    s32 j;
    LedgeInfo98 *base;
    LedgeInfo98 *spB0;
    f32 sp6C[4][4];
    Mtx *temp_s6;
    s32 *var_s1;
    s32 *var_s2;
    s32 *var_s3;
    u8 var_v1;

    new_var = &base;
    if (arg0->unk98 != NULL) {
        if (object_timer == arg0->unk88) {
            var_v1 = D_global_asm_807444FC;
        } else {
            var_v1 = D_global_asm_807444FC ^ 1;
        }
        temp_s6 = arg0->unk74[var_v1];
        base = arg0->unk98;
        for (i = 0; i < arg0->unk94; i++) {
            spB0 = *new_var;
            var_s1 = &spB0->unk24;
            var_s2 = &spB0->unk30;
            var_s3 = &spB0->unk3C;
            for (j = 0; j != 0xC; j += 4) {
                if (spB0->unk48 == -1) {
                    memcpy(&sp6C, arg0->unk70, 0x40);
                    guMtxXFMF(&sp6C, spB0->unk0, spB0->unkC, spB0->unk18, var_s1, var_s2, var_s3);
                } else {
                    guMtxXFML((Mtx *) (((((u32) spB0->unk48) >> 6) << 6) + ((s32) temp_s6)), spB0->unk0, spB0->unkC, spB0->unk18, var_s1, var_s2, var_s3);
                }
                spB0 = (LedgeInfo98 *) (((s32) spB0) + 4);
                var_s1++;
                var_s2++;
                var_s3++;
            }

            base++;
        }
    }
}

u8 func_global_asm_8066F1F8(Actor *arg0, s16 arg1) {
    s16 sp1E;
    s16 sp1C;
    s8 sp1B;

    D_global_asm_807FB544 = arg1;
    D_global_asm_807FB540 = arg0;
    D_global_asm_807FB546 = 1;
    D_global_asm_807FB604 = 1;
    func_global_asm_8066F274(arg0, &sp1E, &sp1C, &sp1B);
    return D_global_asm_807FB546;
}

u8 func_global_asm_8066F250(Actor *arg0, s16 *arg1, s16 *arg2, s8 *arg3) {
    D_global_asm_807FB604 = 0;
    return func_global_asm_8066F274(arg0, arg1, arg2, arg3);
}

u8 func_global_asm_8066F274(Actor *arg0, s16 *arg1, s16 *arg2, s8 *arg3) {
    LedgeInfo *temp_v0;
    u8 sp23;
    u8 sp22;

    sp23 = 0;
    sp22 = 0;
    temp_v0 = arg0->ledge_info_pointer;
    if (arg0->object_properties_bitfield & 0x10000) {
        *arg1 = 0;
        *arg2 = 0xFFF;
    }
    if ((temp_v0 == NULL) || !(arg0->object_properties_bitfield & 0x10)) {
        *arg3 = 0;
        return 0;
    }
    func_global_asm_80672E90(temp_v0->unk0, temp_v0->unk4, temp_v0->unk8);
    func_global_asm_80672C70(arg0->unk58);
    D_global_asm_807FB602 = 0;
    D_global_asm_807FB547 = 0;
    D_global_asm_807FB605 = 0;
    D_global_asm_807FB606 = 0;
    if (arg0->noclip_byte & 0x20) {
        func_global_asm_80674E14(arg0);
    }
    if (arg0->noclip_byte & 8) {
        sp23 = func_global_asm_80670FA4(arg0, arg1, arg2);
        sp22 = func_global_asm_8066F4AC(arg0, arg1, arg2);
        *arg3 = func_global_asm_80676ED0(arg0, arg1, arg2);
    } else {
        *arg3 = 0;
    }
    func_global_asm_8066F400(arg0);
    arg0->unkFD = D_global_asm_807FB547;
    if (D_global_asm_807FB606 != 0) {
        arg0->unk64 |= 0x100;
    } else {
        arg0->unk64 &= ~0x100;
    }
    return sp23 != 0 || sp22 != 0;
}

void func_global_asm_8066F400(Actor *arg0) {
    if (D_global_asm_807FB602) {
        if (arg0->interactable & 1) {
            PlayerAdditionalActorData *PaaD = arg0->PaaD;
            if (PaaD->unkD4 == 0) {
                if (D_global_asm_807FB602 & 1) {
                    func_global_asm_80679290(arg0, 0, 8, 0, 0, 0, 1);
                }
                if (D_global_asm_807FB602 & 2) {
                    func_global_asm_80679290(arg0, 0, 8, 0, 0, 0, 1);
                }
            }
        }
    }
}

#if 1 // NMDRAFT func_global_asm_8066F4AC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_70FD0/func_global_asm_8066F4AC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_8066F84C(s32, Actor *, s32); /* extern */
M2C_UNK func_global_asm_80671880(Actor *, M2C_UNK); /* extern */
extern u8 D_global_asm_807FB5FF;
extern s8 D_global_asm_807FB600;
extern u8 D_global_asm_807FB601;

u8 func_global_asm_8066F4AC(Actor *arg0, s16 *arg1, s16 *arg2) {
    u8 sp77;
    s32 sp64;
    LedgeInfo *sp60;
    u8 sp5F;
    LedgeInfo *var_v0_14;
    LedgeInfo8C *var_s0_105;
    s32 temp_a3_146;
    s32 var_s1_138;
    s32 var_s6_29;
    s32 var_v1_24;
    u8 var_s1_101;
    void *temp_s2_34;
    void *temp_s2_36;
    void *temp_v0_111;
    void *temp_v0_64;
    void *temp_v1_112;
    void *temp_v1_184;
    void *temp_v1_205;

    sp77 = 0;
    var_v0_14 = arg0->ledge_info_pointer;
    var_v0_14->unk6C = 0;
    D_global_asm_807FB548 = 0;
    var_v1_24 = 0;
    if (D_global_asm_80747D70 > 0) {
        var_s6_29 = 0;
        do {
            sp60 = var_v0_14;
            sp64 = var_v1_24;
            temp_s2_34 = var_s6_29 + D_global_asm_807F6000;
            temp_s2_36 = temp_s2_34 + 0x28;
            if (M2C_FIELD(temp_s2_34, u8 *, 0x3D) & 2) {
                sp64 = var_v1_24;
                sp60 = var_v0_14;
                if (func_global_asm_80674ADC(var_v0_14->unk0, var_v0_14->unk4, var_v0_14->unk8, var_v0_14->unkC, M2C_FIELD(temp_s2_34, s32 *, 0x28), M2C_FIELD(temp_s2_36, s32 *, 4), M2C_FIELD(temp_s2_36, s32 *, 8), M2C_FIELD(temp_s2_36, s32 *, 0xC)) != 0) {
                    if (!(M2C_FIELD(temp_s2_36, u8 *, 0x15) & 1)) {
                        temp_v0_64 = D_global_asm_807F6000 + var_s6_29;
                        func_global_asm_8066C8B0(sp64, M2C_FIELD(temp_v0_64, s32 *, 0x24), M2C_FIELD(temp_v0_64, f32 *, 0), M2C_FIELD(temp_v0_64, f32 *, 4), M2C_FIELD(temp_v0_64, f32 *, 8), M2C_FIELD(temp_v0_64, f32 *, 0x10), M2C_FIELD(temp_v0_64, f32 *, 0x14), M2C_FIELD(temp_v0_64, f32 *, 0x18), M2C_FIELD(temp_v0_64, f32 *, 0xC));
                    } else {
                        M2C_FIELD(temp_s2_36, u32 *, 0x10) = (u32) object_timer;
                    }
                    if (!(arg0->interactable & 1) || (func_global_asm_806D0964(*M2C_FIELD((D_global_asm_807F6000 + var_s6_29), s32 **, 0x24), M2C_FIELD(arg0->AAD_as_array[0], u8 *, 0x1A4)) == 0)) {
                        var_s1_101 = 1;
                        func_global_asm_80671880(arg0, 0);
                        var_s0_105 = sp60->unk8C;
                        D_global_asm_807FB5FD = 0;
                        sp5F = D_global_asm_807FB602;
                        temp_v0_111 = D_global_asm_807F6000 + var_s6_29;
                        temp_v1_112 = M2C_FIELD(temp_v0_111, void **, 0x7C);
                        if (temp_v1_112 != NULL) {
                            if (M2C_FIELD(temp_v1_112, u8 *, 0x6F) != 0) {
                                D_global_asm_807FB5FD = 1;
                                D_global_asm_807FB600 = 0;
                            }
                            var_s1_101 = M2C_FIELD(M2C_FIELD(temp_v0_111, void **, 0x7C), u8 *, 0x70);
                        }
                        if ((((u8) D_global_asm_807FB5FD == 0) || (arg0->noclip_byte & 0x10)) && (var_s1_101 != 0)) {
                            D_global_asm_807FB5FF = 0;
                            var_s1_138 = 0;
                            if ((var_s0_105 != NULL) && !(0 & 0xFF)) {
loop_18:
                                if (var_s0_105->unk26 != 0) {
                                    temp_a3_146 = var_s0_105->unk1C;
                                    if ((temp_a3_146 != 0) && !(var_s0_105->unk27 & 6)) {
                                        var_s1_138 = (var_s1_138 | func_global_asm_80673708(var_s0_105->unk10, var_s0_105->unk14, var_s0_105->unk18, temp_a3_146, M2C_FIELD(temp_s2_36, s32 *, 0x18), M2C_FIELD(temp_s2_36, s32 *, 0x1C), (s32) arg1, (s32) arg2)) & 0xFF;
                                    }
                                }
                                var_s0_105 = var_s0_105->next;
                                if ((var_s0_105 != NULL) && (D_global_asm_807FB5FF == 0)) {
                                    goto loop_18;
                                }
                            }
                            sp77 |= var_s1_138;
                            if (D_global_asm_807FB601 != 0) {
                                temp_v1_184 = M2C_FIELD((D_global_asm_807F6000 + var_s6_29), void **, 0x7C);
                                if (temp_v1_184 != NULL) {
                                    M2C_FIELD(temp_v1_184, u8 *, 0x5C) = (u8) D_global_asm_807FB601;
                                    M2C_FIELD(M2C_FIELD((D_global_asm_807F6000 + var_s6_29), void **, 0x7C), s16 *, 0x5E) = (s16) arg0->unk58;
                                }
                            }
                            if (D_global_asm_807FB5FF != 0) {
                                func_global_asm_8066F84C(sp64, arg0, M2C_FIELD(temp_s2_36, s32 *, 0x18));
                            }
                            temp_v1_205 = M2C_FIELD((D_global_asm_807F6000 + var_s6_29), void **, 0x7C);
                            if ((temp_v1_205 != NULL) && (M2C_FIELD(temp_v1_205, u8 *, 0x6E) == 0)) {
                                D_global_asm_807FB602 = sp5F;
                            }
                            if ((var_s1_138 != 0) && ((u8) D_global_asm_807FB5FD == 0) && (D_global_asm_807FB61C != 0)) {
                                func_global_asm_806713E4(arg0, 0U);
                            }
                        }
                    }
                }
            }
            var_v1_24 = sp64 + 1;
            var_s6_29 += 0x90;
            var_v0_14 = sp60;
        } while (var_v1_24 < D_global_asm_80747D70);
    }
    return sp77;
}
#endif

#if 1 // NMDRAFT func_global_asm_8066F84C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_70FD0/func_global_asm_8066F84C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
typedef struct {
    /* 0x00 */ s64 unk0;
    /* 0x08 */ s64 unk8;
    /* 0x10 */ s64 unk10;
    /* 0x18 */ s64 unk18;
    /* 0x20 */ u8 unk20[0x28];
    /* 0x48 */ s16 unk48;
    /* 0x4A */ char pad4A[2];
    /* 0x4C */ u8 unk4C;                            /* inferred */
    /* 0x4D */ char pad4D[1];
    /* 0x4E */ s8 unk4E;                            /* inferred */
    /* 0x4F */ char pad4F[1];
} Struct8066FC0C;                                   /* size = 0x50 */

M2C_UNK func_global_asm_8062FF10(f32 (*)[4], f32 (*)[4]); /* extern */
M2C_UNK func_global_asm_8066FE08(s16);              /* extern */
s32 func_global_asm_806744A8(Struct8066FC0C *, s32, s32, s32, s32); /* extern */
extern s32 D_global_asm_807FB5C8;
extern Struct8066FC0C *D_global_asm_807FB5D8;

void func_global_asm_8066F84C(s16 arg0, Actor *arg1, s32 arg2) {
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    s32 sp74;
    LedgeInfo *temp_s7_14;
    Prop_ScriptData *temp_v1_60;
    f32 *var_s0_119;
    f32 *var_s1_116;
    f32 *var_s2_117;
    f32 *var_s3_120;
    f32 *var_s4_122;
    f32 *var_s5_123;
    f32 var_f12_76;
    f32 var_f14_78;
    f32 var_f2_75;
    s16 temp_v0_223;
    s32 temp_s1_26;
    s32 var_s0_22;

    temp_s7_14 = arg1->ledge_info_pointer;
    var_s0_22 = 0;
    temp_s1_26 = func_global_asm_806744A8(D_global_asm_807FB5D8, temp_s7_14->unk0, temp_s7_14->unk4, temp_s7_14->unk8, temp_s7_14->unkC) & 0xFF;
    func_global_asm_8066FE08(arg0);
    if (temp_s1_26 != 0) {
        M2C_FIELD(temp_s7_14, s8 *, 0x5A) = (s8) D_global_asm_807FB5D8->unk4E;
        M2C_FIELD(temp_s7_14, s16 *, 0x58) = (s16) ((s32) (D_global_asm_807FB5D8 - arg2) / 88);
        func_global_asm_8066C610(arg0, D_global_asm_807FB5D8->unk4E, (f32 (*)[4]) &sp138[0]);
        func_global_asm_8062FF10((f32 (*)[4]) &spB8[0], (f32 (*)[4]) &sp138[0]);
        sp74 = arg0 * 0x90;
        temp_v1_60 = D_global_asm_807F6000[arg0].unk7C;
        if ((temp_v1_60 != NULL) && ((u8) temp_v1_60->unk9B & 0x24)) {
            var_s0_22 = 1;
        }
        if (var_s0_22 != 0) {
            var_f2_75 = arg1->position.f[0];
            var_f12_76 = arg1->position.f[1];
            var_f14_78 = arg1->position.f[2];
        } else {
            var_f2_75 = (f32) D_global_asm_807FB5C4 / 8.0f;
            var_f12_76 = (f32) D_global_asm_807FB5C8 / 8.0f;
            var_f14_78 = (f32) D_global_asm_807FB5CC / 8.0f;
        }
        if (!(arg1->object_properties_bitfield & 0x800)) {
            guMtxXFMF((f32 (*)[4]) &spB8[0], var_f2_75, var_f12_76, var_f14_78, temp_s7_14 + 0x4C, temp_s7_14 + 0x50, temp_s7_14 + 0x54);
        }
        var_s1_116 = &spA0;
        var_s2_117 = &sp94;
        var_s0_119 = &sp88;
        var_s3_120 = temp_s7_14 + 0x28;
        var_s4_122 = temp_s7_14 + 0x34;
        var_s5_123 = temp_s7_14 + 0x40;
        spA0 = (f32) M2C_FIELD(D_global_asm_807FB5D8, s32 *, 0x24) / 8.0f;
        sp94 = (f32) M2C_FIELD(D_global_asm_807FB5D8, s32 *, 0x28) / 8.0f;
        sp88 = (f32) M2C_FIELD(D_global_asm_807FB5D8, s32 *, 0x2C) / 8.0f;
        spA4 = (f32) M2C_FIELD(D_global_asm_807FB5D8, s32 *, 0x30) / 8.0f;
        sp98 = (f32) M2C_FIELD(D_global_asm_807FB5D8, s32 *, 0x34) / 8.0f;
        sp8C = (f32) M2C_FIELD(D_global_asm_807FB5D8, s32 *, 0x38) / 8.0f;
        spA8 = (f32) M2C_FIELD(D_global_asm_807FB5D8, s32 *, 0x3C) / 8.0f;
        sp9C = (f32) M2C_FIELD(D_global_asm_807FB5D8, s32 *, 0x40) / 8.0f;
        sp90 = (f32) M2C_FIELD(D_global_asm_807FB5D8, s32 *, 0x44) / 8.0f;
        do {
            guMtxXFMF((f32 (*)[4]) &spB8[0], *var_s1_116, *var_s2_117, *var_s0_119, var_s3_120, var_s4_122, var_s5_123);
            var_s0_119 += 4;
            var_s1_116 += 4;
            var_s2_117 += 4;
            var_s3_120 += 4;
            var_s4_122 += 4;
            var_s5_123 += 4;
        } while (var_s0_119 != &sp94);
        M2C_FIELD(temp_s7_14, s16 *, 0x26) = (s16) M2C_FIELD((D_global_asm_807F6000 + sp74), s16 *, 0x88);
        temp_s7_14->unk5C = D_global_asm_807FB5D0;
        if (D_global_asm_807FB5D0 < 0x14) {
            temp_s7_14->unk5C = 0x14;
        }
        temp_s7_14->unk64 = func_global_asm_8066FD6C(arg1);
        temp_s7_14->unk66 = D_global_asm_807FB5D8->unk48;
        if (D_global_asm_807FB5D8->unk4C != 0) {
            temp_s7_14->unk66 -= 0x800;
        }
        temp_v0_223 = temp_s7_14->unk66;
        if (temp_v0_223 < 0) {
            temp_s7_14->unk66 = temp_v0_223 + 0x1000;
        }
        temp_s7_14->unk6C = 1;
        if (arg1->interactable & 1) {
            func_global_asm_8066FC0C(arg1, D_global_asm_807FB5D8, temp_s7_14);
        }
    }
}
#endif

// 64 bit stuff
typedef struct {
    s64 unk0;
    s64 unk8;
    s64 unk10;
    s64 unk18;
    u8 unk20[0x48 - 0x20];
    s16 unk48;
} Struct8066FC0C;

void func_global_asm_8066FC0C(Actor *arg0, Struct8066FC0C *arg1, LedgeInfo *arg2) {
    PlayerAdditionalActorData *PaaD = arg0->PaaD;
    s64 sum;

    PaaD->unkEA = arg1->unk48;
    sum = (arg1->unk0 * arg2->unk0) + (arg1->unk8 * arg2->unk4) + (arg1->unk10 * arg2->unk8) + arg1->unk18;
    if (arg1->unk18 > 0) {
        if (sum <= 0) {
            PaaD->unkEA += 0x800;
        }
    } else {
        if (sum >= 0) {
            PaaD->unkEA += 0x800;
        }
    }
    PaaD->unkEA &= 0xFFF;
}

s32 func_global_asm_8066FD6C(Actor *arg0) {
    PlayerAdditionalActorData *PaaD;
    switch (arg0->unk58) {
        case 5:
            PaaD = arg0->PaaD;
            if (character_change_array[PaaD->unk1A4].unk2C0 == 1) {
                return 0x32;
            }
            return 0x14;
        case 3:
            return 0x32;
        case 2:
            return 0x32;
        case 4:
            return 0x32;
        case 21:
            return 0x12C;
        default:
            return 0x32;
    }
}

// Scales and rotates a matrix on the stack
#if 1 // NMDRAFT func_global_asm_8066FE08
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_70FD0/func_global_asm_8066FE08.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80626BC8(s32, s32, s32, s32, s32, s32); /* extern */
M2C_UNK func_global_asm_8062FF10(f32 (*)[4], f32 (*)[4]); /* extern */
extern s32 D_global_asm_807FB5C8;
extern void *D_global_asm_807FB5D8;

void func_global_asm_8066FE08(s32 arg0) {
    Prop_ScriptData *sp168;
    f32 sp160;
    f32 sp15C;
    f32 sp158;
    f32 sp154;
    f32 sp150;
    f32 sp14C;
    f32 sp148;
    f32 sp144;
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
    f32 sp44;
    Prop_ScriptData *temp_v1_24;
    f32 temp_f12_117;
    s16 temp_a0_149;
    s16 temp_a0_66;
    s16 temp_a1_148;
    s16 temp_a1_65;
    s16 temp_a2_164;
    s16 temp_a2_81;
    s16 temp_v0_166;
    s16 temp_v0_83;
    s16 var_a0_153;
    s16 var_a0_70;
    s16 var_v1_134;
    s16 var_v1_51;
    s32 var_a3_26;
    u8 temp_v0_34;

    temp_v1_24 = D_global_asm_807F6000[arg0].unk7C;
    var_a3_26 = 0;
    if ((temp_v1_24 != NULL) && (M2C_FIELD(D_global_asm_807FB5D8, u8 *, 0x4D) != 0) && (temp_v0_34 = temp_v1_24->unk50, (temp_v0_34 != 0))) {
        switch (temp_v0_34) {                       /* irregular */
        case 1:
            temp_v1_24->unk51 = 1;
            var_v1_51 = M2C_FIELD(D_global_asm_807FB5D8, s16 *, 0x48);
            if (M2C_FIELD(D_global_asm_807FB5D8, u8 *, 0x4C) != 0) {
                var_v1_51 -= 0x800;
            }
            if (var_v1_51 < 0) {
                var_v1_51 += 0x1000;
            }
            temp_a1_65 = gCurrentActorPointer->y_rotation;
            temp_a0_66 = var_v1_51 - temp_a1_65;
            var_a0_70 = temp_a0_66;
            if (temp_a0_66 < 0) {
                var_a0_70 = temp_a0_66 * -1;
            }
            if (var_a0_70 >= 0x801) {
                var_a0_70 = 0xFFF - var_a0_70;
            }
            temp_a2_81 = (s16) temp_v1_24->unk8A;
            temp_v0_83 = temp_v1_24->unk88;
            if (temp_a2_81 >= temp_v0_83) {
                if ((temp_a1_65 >= temp_v0_83) && (temp_a2_81 >= temp_a1_65)) {
                    goto block_20;
                }
            } else if ((temp_a1_65 >= temp_v0_83) || (temp_a2_81 >= temp_a1_65)) {
block_20:
                var_a3_26 = 1;
            }
            if ((var_a0_70 < 0x258) && (var_a3_26 != 0)) {
                sp168 = temp_v1_24;
                temp_f12_117 = (f32) (((f64) var_v1_51 / 4095.0) * 6.2831854820251465);
                sp44 = temp_f12_117;
                sp168->unk8C = func_global_asm_80612D1C(temp_f12_117);
                sp168->unk90 = func_global_asm_80612D10(temp_f12_117);
                sp168->unk52 = 1;
                return;
            }
            break;
        case 2:
            temp_v1_24->unk51 = 1;
            var_v1_134 = M2C_FIELD(D_global_asm_807FB5D8, s16 *, 0x48);
            if (M2C_FIELD(D_global_asm_807FB5D8, u8 *, 0x4C) != 0) {
                var_v1_134 -= 0x800;
            }
            if (var_v1_134 < 0) {
                var_v1_134 += 0x1000;
            }
            temp_a1_148 = gCurrentActorPointer->y_rotation;
            temp_a0_149 = var_v1_134 - temp_a1_148;
            var_a0_153 = temp_a0_149;
            if (temp_a0_149 < 0) {
                var_a0_153 = temp_a0_149 * -1;
            }
            if (var_a0_153 >= 0x801) {
                var_a0_153 = 0xFFF - var_a0_153;
            }
            temp_a2_164 = (s16) temp_v1_24->unk8A;
            temp_v0_166 = temp_v1_24->unk88;
            if (temp_a2_164 >= temp_v0_166) {
                if ((temp_a1_148 >= temp_v0_166) && (temp_a2_164 >= temp_a1_148)) {
                    goto block_38;
                }
            } else if ((temp_a1_148 >= temp_v0_166) || (temp_a2_164 >= temp_a1_148)) {
block_38:
                var_a3_26 = 1;
            }
            if ((var_a0_153 < 0x258) && (var_a3_26 != 0)) {
                sp168 = temp_v1_24;
                func_global_asm_806357F8(arg0, &sp160, &sp15C, &sp158, &sp154, &sp150, &sp14C, &sp148, &sp144, 0U);
                guScaleF((f32 (*)[4]) &sp104[0], sp148, sp148, sp148);
                guRotateF((f32 (*)[4]) &spC4[0], sp154, 1.0f, 0.0f, 0.0f);
                guMtxCatF((f32 (*)[4]) &sp104[0], (f32 (*)[4]) &spC4[0], (f32 (*)[4]) &sp104[0]);
                guRotateF((f32 (*)[4]) &spC4[0], sp150, 0.0f, 1.0f, 0.0f);
                guMtxCatF((f32 (*)[4]) &sp104[0], (f32 (*)[4]) &spC4[0], (f32 (*)[4]) &sp104[0]);
                guRotateF((f32 (*)[4]) &spC4[0], sp14C, 0.0f, 0.0f, 1.0f);
                guMtxCatF((f32 (*)[4]) &sp104[0], (f32 (*)[4]) &spC4[0], (f32 (*)[4]) &sp104[0]);
                guTranslateF((f32 (*)[4]) &spC4[0], sp160, sp15C, sp158);
                guMtxCatF((f32 (*)[4]) &sp104[0], (f32 (*)[4]) &spC4[0], (f32 (*)[4]) &sp104[0]);
                func_global_asm_8062FF10((f32 (*)[4]) &sp84[0], (f32 (*)[4]) &sp104[0]);
                guMtxXFMF((f32 (*)[4]) &sp84[0], (f32) D_global_asm_807FB5C4 / 8.0f, (f32) D_global_asm_807FB5C8 / 8.0f, (f32) D_global_asm_807FB5CC / 8.0f, &sp74, &sp70, &sp6C);
                guScaleF((f32 (*)[4]) &sp104[0], sp148, sp148, sp148);
                guRotateF((f32 (*)[4]) &spC4[0], sp154, 1.0f, 0.0f, 0.0f);
                guMtxCatF((f32 (*)[4]) &sp104[0], (f32 (*)[4]) &spC4[0], (f32 (*)[4]) &sp104[0]);
                guRotateF((f32 (*)[4]) &spC4[0], (f32) ((f64) sp150 + 1.0), 0.0f, 1.0f, 0.0f);
                guMtxCatF((f32 (*)[4]) &sp104[0], (f32 (*)[4]) &spC4[0], (f32 (*)[4]) &sp104[0]);
                guRotateF((f32 (*)[4]) &spC4[0], sp14C, 0.0f, 0.0f, 1.0f);
                guMtxCatF((f32 (*)[4]) &sp104[0], (f32 (*)[4]) &spC4[0], (f32 (*)[4]) &sp104[0]);
                guTranslateF((f32 (*)[4]) &spC4[0], sp160, sp15C, sp158);
                guMtxCatF((f32 (*)[4]) &sp104[0], (f32 (*)[4]) &spC4[0], (f32 (*)[4]) &sp104[0]);
                guMtxXFMF((f32 (*)[4]) &sp104[0], sp74, sp70, sp6C, &sp5C, &sp58, &sp54);
                guScaleF((f32 (*)[4]) &sp104[0], sp148, sp148, sp148);
                guRotateF((f32 (*)[4]) &spC4[0], sp154, 1.0f, 0.0f, 0.0f);
                guMtxCatF((f32 (*)[4]) &sp104[0], (f32 (*)[4]) &spC4[0], (f32 (*)[4]) &sp104[0]);
                guRotateF((f32 (*)[4]) &spC4[0], (f32) ((f64) sp150 - 1.0), 0.0f, 1.0f, 0.0f);
                guMtxCatF((f32 (*)[4]) &sp104[0], (f32 (*)[4]) &spC4[0], (f32 (*)[4]) &sp104[0]);
                guRotateF((f32 (*)[4]) &spC4[0], sp14C, 0.0f, 0.0f, 1.0f);
                guMtxCatF((f32 (*)[4]) &sp104[0], (f32 (*)[4]) &spC4[0], (f32 (*)[4]) &sp104[0]);
                guTranslateF((f32 (*)[4]) &spC4[0], sp160, sp15C, sp158);
                guMtxCatF((f32 (*)[4]) &sp104[0], (f32 (*)[4]) &spC4[0], (f32 (*)[4]) &sp104[0]);
                guMtxXFMF((f32 (*)[4]) &sp104[0], sp74, sp70, sp6C, &sp68, &sp64, &sp60);
                sp50 = (f32) func_global_asm_80626BC8((s32) gCurrentActorPointer->position.f[0], (s32) gCurrentActorPointer->position.f[1], (s32) gCurrentActorPointer->position.f[2], (s32) sp68, (s32) sp64, (s32) sp60);
                if (sp50 < (f32) func_global_asm_80626BC8((s32) gCurrentActorPointer->position.f[0], (s32) gCurrentActorPointer->position.f[1], (s32) gCurrentActorPointer->position.f[2], (s32) sp5C, (s32) sp58, (s32) sp54)) {
                    sp168->unk52 = 1;
                    return;
                }
                sp168->unk52 = 2;
            }
            break;
        }
    }
}
#endif

// Jumptable
#if 1 // NMDRAFT func_global_asm_80670548
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_70FD0/func_global_asm_80670548.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_80670C5C(Actor *, s16, LedgeInfo *); /* extern */
s32 func_global_asm_806738D0(s32, s32, s32, s32, s32, s32); /* extern */
extern s8 D_global_asm_807FB600;
extern u8 D_global_asm_807FB601;
extern u8 D_global_asm_807FB603;
extern M2C_UNK D_global_asm_807FD614;

s32 func_global_asm_80670548(Actor *arg0) {
    s16 sp170;
    f32 sp160;
    f32 sp154;
    f32 sp148;
    f32 sp144;
    f32 sp140;
    f32 sp13C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    LedgeInfo8C *sp5C;
    Prop_ScriptData *sp54;
    u8 sp53;
    s32 sp4C;
    LedgeInfo *sp48;
    f32 *sp44;
    f32 *sp40;
    f32 *sp3C;
    LedgeInfo *temp_s1_22;
    LedgeInfo *var_v0_290;
    LedgeInfo8C *var_v1_458;
    Prop *temp_s0_37;
    Prop_ScriptData *temp_v1_70;
    Prop_ScriptData *var_v1_113;
    Prop_seg28 *temp_s0_39;
    f32 *var_t0_297;
    f32 *var_t1_298;
    f32 *var_v1_299;
    f32 temp_f0_327;
    f32 temp_f0_425;
    f32 temp_f10_346;
    f32 temp_f10_352;
    f32 temp_f10_431;
    f32 temp_f14_332;
    f32 temp_f16_335;
    f32 temp_f18_339;
    f32 temp_f2_329;
    f32 temp_f2_373;
    f32 temp_f4_341;
    f32 temp_f6_427;
    s16 temp_v0_25;
    s32 temp_t9_386;
    s32 var_s3_24;
    s32 var_v0_111;
    u32 temp_v1_384;
    u32 var_v1_395;
    u8 temp_v0_73;
    void *temp_v0_223;

    sp53 = 0;
    temp_s1_22 = arg0->ledge_info_pointer;
    var_s3_24 = 0;
    temp_v0_25 = func_global_asm_80659470((s32) M2C_FIELD(temp_s1_22, s16 *, 0x26));
    sp170 = temp_v0_25;
    if (temp_v0_25 != -1) {
        temp_s0_37 = &D_global_asm_807F6000[temp_v0_25];
        temp_s0_39 = &temp_s0_37->unk28;
        if (!(temp_s0_37->unk28.unk15 & 1)) {
            return 0;
        }
        D_global_asm_807FB603 = temp_s0_39->unk14;
        D_global_asm_807FB5FD = 1;
        D_global_asm_807FB600 = 1;
        D_global_asm_807FB602 = 0;
        func_global_asm_80672E90(temp_s1_22->unk0, temp_s1_22->unk4, temp_s1_22->unk8);
        func_global_asm_80672C70(arg0->unk58);
        sp4C = sp170 * 0x90;
        temp_v1_70 = D_global_asm_807F6000[sp170].unk7C;
        if (temp_v1_70 != NULL) {
            temp_v0_73 = (u8) temp_v1_70->unk9B;
            if (temp_v0_73 & 4) {
                sp53 = 1;
            }
            if (temp_v0_73 & 8) {
                sp53 = 2;
            }
            if (temp_v0_73 & 0x10) {
                sp53 = 3;
            }
            if (temp_v0_73 & 0x20) {
                sp53 = 4;
            }
        }
        if ((temp_v1_70 != NULL) && ((u8) temp_v1_70->unk53 != 0)) {
            sp54 = temp_v1_70;
            var_v0_111 = func_global_asm_80673708(temp_s1_22->unk0, temp_s1_22->unk4, temp_s1_22->unk8, temp_s1_22->unk5C, temp_s0_39->unk18, temp_s0_39->unk1C, (s32) (arg0 + 0xF4), (s32) (arg0 + 0xF6));
            var_v1_113 = temp_v1_70;
            goto block_20;
        }
        sp54 = temp_v1_70;
        func_global_asm_80670F04(temp_s0_39->unk18 + (M2C_FIELD(temp_s1_22, s16 *, 0x58) * 0x58));
        var_v1_113 = temp_v1_70;
        switch (sp53) {
        case 0:
            sp54 = var_v1_113;
            var_s3_24 = func_global_asm_806738D0(temp_s1_22->unk0, temp_s1_22->unk4, temp_s1_22->unk8, temp_s1_22->unk5C, temp_s0_39->unk18, temp_s0_39->unk1C) & 0xFF;
            func_global_asm_80673708(temp_s1_22->unk0, temp_s1_22->unk4, temp_s1_22->unk8, temp_s1_22->unk5C, temp_s0_39->unk18, temp_s0_39->unk1C, (s32) (arg0 + 0xF4), (s32) (arg0 + 0xF6));
            break;
        case 1:
        case 2:
            sp54 = var_v1_113;
            var_v0_111 = func_global_asm_80673708(temp_s1_22->unk0, temp_s1_22->unk4, temp_s1_22->unk8, temp_s1_22->unk5C, temp_s0_39->unk18, temp_s0_39->unk1C, (s32) (arg0 + 0xF4), (s32) (arg0 + 0xF6));
block_20:
            var_s3_24 = var_v0_111 & 0xFF;
            break;
        case 3:
        case 4:
            sp54 = var_v1_113;
            var_v0_111 = func_global_asm_80673708(temp_s1_22->unk0, temp_s1_22->unk4, temp_s1_22->unk8, 0x64, temp_s0_39->unk18, temp_s0_39->unk1C, (s32) (arg0 + 0xF4), (s32) (arg0 + 0xF6));
            goto block_20;
        }
        if ((D_global_asm_807FB601 != 0) && (var_v1_113 != NULL)) {
            M2C_FIELD(M2C_FIELD((D_global_asm_807F6000 + sp4C), void **, 0x7C), u8 *, 0x5C) = (u8) D_global_asm_807FB601;
            M2C_FIELD(M2C_FIELD((D_global_asm_807F6000 + sp4C), void **, 0x7C), s16 *, 0x5E) = (s16) arg0->unk58;
        }
        temp_v0_223 = M2C_FIELD((D_global_asm_807F6000 + sp4C), void **, 0x7C);
        if ((temp_v0_223 != NULL) && (M2C_FIELD(temp_v0_223, u8 *, 0x6E) != 0)) {
            sp54 = var_v1_113;
            func_global_asm_8066F400(arg0);
        }
        if ((var_v1_113 != NULL) && ((u8) var_v1_113->unk53 != 0) && ((f64) *(&D_global_asm_807FD614 + (func_global_asm_8067B1E0(arg0) * 0x34)) > 30.0)) {
            var_s3_24 = 1;
        }
        if (arg0->interactable & 1) {
            func_global_asm_80670C5C(arg0, sp170, temp_s1_22);
        }
        if (var_s3_24 != 0) {
            func_global_asm_8066C610(sp170, M2C_FIELD(temp_s1_22, s8 *, 0x5A), (f32 (*)[4]) &spDC[0]);
            guMtxXFMF((f32 (*)[4]) &spDC[0], m2c_bits_to_f32(temp_s1_22->unk4C), m2c_bits_to_f32(temp_s1_22->unk50), m2c_bits_to_f32(temp_s1_22->unk54), &sp144, &sp140, &sp13C);
            if ((sp53 == 1) || (var_v0_290 = temp_s1_22, (sp53 == 4))) {
                arg0->position.f[0] = sp144;
                arg0->position.f[2] = sp13C;
            } else {
                var_t0_297 = &sp160;
                var_t1_298 = &sp154;
                var_v1_299 = &sp148;
                do {
                    sp40 = var_t1_298;
                    sp44 = var_t0_297;
                    sp3C = var_v1_299;
                    sp48 = var_v0_290;
                    guMtxXFMF((f32 (*)[4]) &spDC[0], m2c_bits_to_f32(var_v0_290->unk28), m2c_bits_to_f32(var_v0_290->unk34), m2c_bits_to_f32(var_v0_290->unk40), var_t0_297, var_t1_298, var_v1_299);
                    var_v1_299 = sp3C + 4;
                    var_v0_290 = (LedgeInfo *) &sp48->unk4;
                    var_t0_297 = sp44 + 4;
                    var_t1_298 = sp40 + 4;
                } while (var_v1_299 != &sp154);
                temp_f0_327 = sp168 - sp160;
                temp_f2_329 = sp15C - sp154;
                sp90 = temp_f0_327;
                temp_f14_332 = sp150 - sp148;
                sp94 = temp_f2_329;
                temp_f16_335 = sp164 - sp160;
                sp98 = temp_f14_332;
                temp_f18_339 = sp158 - sp154;
                sp84 = temp_f16_335;
                temp_f4_341 = sp14C - sp148;
                sp88 = temp_f18_339;
                sp8C = temp_f4_341;
                temp_f10_346 = (temp_f2_329 * temp_f4_341) - (temp_f18_339 * temp_f14_332);
                sp78 = temp_f10_346;
                temp_f10_352 = (temp_f14_332 * temp_f16_335) - (temp_f4_341 * temp_f0_327);
                sp7C = temp_f10_352;
                sp80 = (temp_f0_327 * temp_f18_339) - (temp_f16_335 * temp_f2_329);
                temp_f2_373 = 1.0f / sqrtf((sp80 * sp80) + ((temp_f10_346 * sp78) + (sp7C * temp_f10_352)));
                sp6C = sp78 * temp_f2_373;
                sp70 = sp7C * temp_f2_373;
                sp74 = sp80 * temp_f2_373;
                temp_v1_384 = temp_s1_22->unk60;
                temp_t9_386 = temp_v1_384 + 5;
                if (temp_v1_384 != 0) {
                    D_global_asm_807FB5D0 = temp_t9_386;
                    if ((s16) temp_s1_22->unk64 < temp_t9_386) {
                        goto block_45;
                    }
                } else {
                    var_v1_395 = temp_s1_22->unk5C;
                    D_global_asm_807FB5D0 = (s32) var_v1_395;
                    if ((s32) var_v1_395 < 0xF) {
                        var_v1_395 = 0xF;
                        D_global_asm_807FB5D0 = 0xF;
                    }
                    if ((s16) temp_s1_22->unk64 < (s32) var_v1_395) {
block_45:
                        D_global_asm_807FB5D0 = (s32) (s16) temp_s1_22->unk64;
                    }
                }
                if (sp53 == 3) {
                    D_global_asm_807FB5D0 = 0x46;
                }
                temp_s1_22->unk60 = (u32) D_global_asm_807FB5D0;
                temp_f0_425 = (f32) D_global_asm_807FB5D0 / 8.0f;
                temp_f6_427 = sp6C * temp_f0_425;
                temp_f10_431 = sp74 * temp_f0_425;
                sp6C = temp_f6_427;
                sp70 *= temp_f0_425;
                sp74 = temp_f10_431;
                if ((sp53 == 3) || (func_global_asm_80672328(arg0, sp144 - temp_f6_427, sp13C - temp_f10_431) != 0)) {
                    arg0->position.f[0] = sp144 - sp6C;
                    arg0->position.f[2] = sp13C - sp74;
                }
            }
        } else {
            var_v1_458 = temp_s1_22->unk8C;
            if (var_v1_458 != NULL) {
                do {
                    if (var_v1_458->unk26 != 0) {
                        sp5C = var_v1_458;
                        var_s3_24 = (var_s3_24 | func_global_asm_80673708(var_v1_458->unk10, var_v1_458->unk14, var_v1_458->unk18, var_v1_458->unk1C, temp_s0_39->unk18, temp_s0_39->unk1C, (s32) &arg0->unkF4, (s32) &arg0->unkF6)) & 0xFF;
                    }
                    var_v1_458 = var_v1_458->next;
                } while (var_v1_458 != NULL);
            }
        }
        goto block_55;
    }
block_55:
    return var_s3_24;
}
#endif

// Another matrix on the stack
#if 1 // NMDRAFT func_global_asm_80670C5C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_70FD0/func_global_asm_80670C5C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80670C5C(void *arg0, s16 arg1, void *arg2) {
    f32 spCC;
    f32 spC8;
    f32 spC4;
    f32 spB4;
    f32 spA8;
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp5C;
    void *sp58;
    f32 sp54;
    f32 *var_s1_75;
    f32 *var_s2_73;
    f32 *var_s3_74;
    f32 temp_f0_94;
    f32 temp_f10_148;
    f32 temp_f12_152;
    f32 temp_f14_99;
    f32 temp_f16_102;
    f32 temp_f18_106;
    f32 temp_f2_140;
    f32 temp_f2_96;
    f32 temp_f4_108;
    f32 temp_f4_144;
    f32 temp_f8_113;
    f32 temp_f8_119;
    f32 temp_f8_154;
    void *var_s0_71;

    sp58 = M2C_FIELD(arg0, void **, 0x174);
    if (character_change_array[cc_player_index].unk2C0 == 1) {
        sp54 = (f32) D_global_asm_80753D50[D_global_asm_807FD584];
    } else {
        sp54 = (f32) D_global_asm_80753D60[D_global_asm_807FD584];
    }
    func_global_asm_8066C610(arg1, M2C_FIELD(arg2, s8 *, 0x5A), (f32 (*)[4]) &spD0[0]);
    guMtxXFMF((f32 (*)[4]) &spD0[0], M2C_FIELD(arg2, f32 *, 0x4C), M2C_FIELD(arg2, f32 *, 0x50), M2C_FIELD(arg2, f32 *, 0x54), &spCC, &spC8, &spC4);
    var_s0_71 = arg2;
    var_s2_73 = &spB4;
    var_s3_74 = &spA8;
    var_s1_75 = &sp9C;
    do {
        guMtxXFMF((f32 (*)[4]) &spD0[0], M2C_FIELD(var_s0_71, f32 *, 0x28), M2C_FIELD(var_s0_71, f32 *, 0x34), M2C_FIELD(var_s0_71, f32 *, 0x40), var_s2_73, var_s3_74, var_s1_75);
        var_s1_75 += 4;
        var_s0_71 += 4;
        var_s2_73 += 4;
        var_s3_74 += 4;
    } while (var_s1_75 != &spA8);
    temp_f0_94 = spBC - spB4;
    temp_f2_96 = spB0 - spA8;
    sp84 = temp_f0_94;
    temp_f14_99 = spA4 - sp9C;
    sp88 = temp_f2_96;
    temp_f16_102 = spB8 - spB4;
    sp8C = temp_f14_99;
    temp_f18_106 = spAC - spA8;
    sp78 = temp_f16_102;
    temp_f4_108 = spA0 - sp9C;
    sp7C = temp_f18_106;
    sp80 = temp_f4_108;
    temp_f8_113 = (temp_f2_96 * temp_f4_108) - (temp_f18_106 * temp_f14_99);
    sp90 = temp_f8_113;
    temp_f8_119 = (temp_f14_99 * temp_f16_102) - (temp_f4_108 * temp_f0_94);
    sp94 = temp_f8_119;
    sp98 = (temp_f0_94 * temp_f18_106) - (temp_f16_102 * temp_f2_96);
    temp_f2_140 = 1.0f / sqrtf((sp98 * sp98) + ((temp_f8_113 * sp90) + (sp94 * temp_f8_119)));
    temp_f4_144 = sp90 * temp_f2_140;
    sp68 = temp_f4_144;
    temp_f10_148 = sp98 * temp_f2_140;
    sp6C = sp94 * temp_f2_140;
    temp_f12_152 = sp54 / 8.0f;
    sp70 = temp_f10_148;
    temp_f8_154 = temp_f4_144 * temp_f12_152;
    sp5C = temp_f8_154;
    sp64 = temp_f10_148 * temp_f12_152;
    M2C_FIELD(sp58, f32 *, 0xE0) = (f32) (spCC - temp_f8_154);
    M2C_FIELD(sp58, s8 *, 0xE8) = 1;
    M2C_FIELD(sp58, f32 *, 0xE4) = (f32) (spC4 - sp64);
}
#endif

void func_global_asm_80670F04(LedgeInfo *arg0) {
    s16 temp_v0 = arg0->unk48;

    D_global_asm_807FB5EC = temp_v0 - 0x32;
    if (D_global_asm_807FB5EC < 0) {
        D_global_asm_807FB5EC = D_global_asm_807FB5EC + 0xFFF;
    }
    D_global_asm_807FB5EE = temp_v0 + 0x32;
    if (D_global_asm_807FB5EC >= 0x1000) {
        D_global_asm_807FB5EE += -0xFFF;
    }
    D_global_asm_807FB5F0 = D_global_asm_807FB5EC + 0x800;
    if (D_global_asm_807FB5F0 >= 0x1000) {
        D_global_asm_807FB5F0 = D_global_asm_807FB5F0 - 0xFFF;
    }
    D_global_asm_807FB5F2 = D_global_asm_807FB5EE + 0x800;
    if (D_global_asm_807FB5F2 >= 0x1000) {
        D_global_asm_807FB5F2 = D_global_asm_807FB5F2 - 0xFFF;
    }
}

u8 func_global_asm_80670FA4(Actor *arg0, s16 *arg1, s16 *arg2) {
    s32 pad[2]; // TODO: Yucky
    LedgeInfo *ledgeInfo;
    LedgeInfo8C *current;
    u8 var_s1;

    ledgeInfo = arg0->ledge_info_pointer;
    ledgeInfo->unk24 = 0;
    D_global_asm_807FB548 = 0;
    var_s1 = 0;
    if (func_global_asm_806730A4(ledgeInfo->unk0, ledgeInfo->unk4, ledgeInfo->unk8, ledgeInfo->unkC) != 0) {
        if (arg0->unk64 & 0x80) {
            D_global_asm_807FB605 = 1;
        }
        func_global_asm_80671880(arg0, 0);
        current = ledgeInfo->unk8C;
        while (current != NULL) {
            if (current->unk26 != 0) {
                if ((current->unk1C != 0) && !(current->unk27 & 1)) {
                    var_s1 |= func_global_asm_806734E4(current->unk10, current->unk14, current->unk18, current->unk1C, arg1, arg2);
                }
            }
            current = current->next;
        }
        if (((var_s1 != 0) || (D_global_asm_807FB605 != 0)) && (D_global_asm_807FB61C != 0)) {
            func_global_asm_80671260(arg0);
        }
        D_global_asm_807FB605 = 0;
    }
    return var_s1;
}

extern s16 D_global_asm_807FB544;
extern s32 D_global_asm_807FB5D0;

typedef struct {
    u8 unk0[0x48 - 0x0];
    s16 unk48;
} Struct806710E0_arg0;

// TODO: Any cleanup possible? spt seems like a regalloc fluke
void func_global_asm_806710E0(Struct806710E0_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 sp36;
    s32 sp30;
    s32 spt;
    s32 sp28;
    s32 temp_at;

    sp36 = func_global_asm_806CC14C(arg0->unk48, D_global_asm_807FB544);
    temp_at = func_global_asm_806CC14C((arg0->unk48 + 0x800) & 0xFFF, D_global_asm_807FB544);
    if ((sp36 < 0x321) || (temp_at < 0x321)) {
        func_global_asm_806CC14C(arg0->unk48, extra_player_info_pointer->unkEA);
        func_global_asm_806CC14C((arg0->unk48 + 0x800) & 0xFFF, extra_player_info_pointer->unkEA);
        func_global_asm_806744A8(
            arg0,
            D_global_asm_807FB540->ledge_info_pointer->unk0,
            D_global_asm_807FB540->ledge_info_pointer->unk4,
            D_global_asm_807FB540->ledge_info_pointer->unk8,
            D_global_asm_807FB540->ledge_info_pointer->unkC
        );
        sp28 = D_global_asm_807FB5D0;
        sp30 = func_global_asm_80612794(D_global_asm_807FB544) * 20.0f;
        spt = func_global_asm_80612790(D_global_asm_807FB544) * 20.0f;
        func_global_asm_806744A8(
            arg0,
            D_global_asm_807FB540->ledge_info_pointer->unk0 + sp30,
            D_global_asm_807FB540->ledge_info_pointer->unk4,
            D_global_asm_807FB540->ledge_info_pointer->unk8 + spt,
            D_global_asm_807FB540->ledge_info_pointer->unkC
        );
        spt = D_global_asm_807FB5D0;
        if ((sp28 - 2) < spt) {
            D_global_asm_807FB546 = 0;
        }
    }
}

void func_global_asm_806713E4(Actor *arg0, u8 arg1);
void func_global_asm_80671528(Actor *, f32 *, f32 *, f32 *, s32);
Struct8066FC0C *func_global_asm_806732A8(s32, s16);
extern s16 D_global_asm_80753D50[];
extern s16 D_global_asm_80753D60[];

extern s16 D_global_asm_807FD584;
extern s32 D_global_asm_807FB5C4;
extern s32 D_global_asm_807FB5CC;
extern s32 D_global_asm_807FB5D0;
extern s32 D_global_asm_807FB5DC;
extern s16 D_global_asm_807FB5F6;

typedef struct {
    s8 unk0[0xE0 - 0x0];
    f32 unkE0;
    f32 unkE4;
    s8 unkE8;
} AAD80671260;

void func_global_asm_80671260(Actor *arg0) {
    f32 t1;
    AAD80671260 *aaD;
    f32 var_f16;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 t2;
    f32 temp;
    if (character_change_array[cc_player_index].unk2C0 == 1) {
        var_f16 = D_global_asm_80753D50[D_global_asm_807FD584];
    } else {
        var_f16 = D_global_asm_80753D60[D_global_asm_807FD584];
    }
    if (arg0->interactable & 1) {
        aaD = arg0->additional_actor_data;
        func_global_asm_80671528(arg0, &sp38, &sp3C, &sp40, 1);
        temp = var_f16 / 8;
        t1 = ((f32) D_global_asm_807FB5C4) / 8;
        t2 = ((f32) D_global_asm_807FB5CC) / 8;
        sp38 *= temp;
        sp3C *= temp;
        sp40 *= temp;
        aaD->unkE0 = t1 - sp38;
        aaD->unkE4 = t2 - sp40;
        aaD->unkE8 = 1;
        func_global_asm_8066FC0C(arg0, func_global_asm_806732A8(D_global_asm_807FB5DC, D_global_asm_807FB5F6),
                                 arg0->ledge_info_pointer);
    }
    func_global_asm_806713E4(arg0, 1);
}

s32 func_global_asm_806717FC(Actor *arg0);

void func_global_asm_806713E4(Actor *arg0, u8 arg1) {
    LedgeInfo *ledgeInfo;
    f32 temp_f12;
    f32 temp_f0;
    f32 temp_f14;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 var_f10;

    if (D_global_asm_807FB5D0 < func_global_asm_806717FC(arg0)) {
        ledgeInfo = arg0->ledge_info_pointer;
        func_global_asm_80671528(arg0, &sp24, &sp28, &sp2C, arg1);
        temp_f12 = ((f32)D_global_asm_807FB5C4) / 8;
        temp_f14 = ((f32)D_global_asm_807FB5CC) / 8;
        if (D_global_asm_807FB548) {
            temp_f0 = ((f32)func_global_asm_806717FC(arg0)) / 8;
            var_f10 = sp2C * temp_f0;
            sp24 *= temp_f0;
            sp2C = var_f10;
        } else {
            temp_f0 = ((f32)(D_global_asm_807FB5D0 + 6)) / 8;
            var_f10 = sp2C * temp_f0;
            sp24 *= temp_f0;
            sp2C = var_f10;
        }
        ledgeInfo->unk1C = temp_f12 - sp24;
        ledgeInfo->unk20 = temp_f14 - sp2C;
        ledgeInfo->unk24 = 1;
    }
}

// Actor & Matrix
#if 1 // NMDRAFT func_global_asm_80671528
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_70FD0/func_global_asm_80671528.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_806744A8(Struct8066FC0C *, s32, s32, s32, s32); /* extern */
extern Struct8066FC0C *D_global_asm_807FB5D4;

void func_global_asm_80671528(Actor *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4) {
    Struct8066FC0C *sp84;
    LedgeInfo *sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    LedgeInfo *temp_v1_10;
    Struct8066FC0C *var_a0_19;
    f32 temp_f10_118;
    f32 temp_f10_36;
    f32 temp_f10_74;
    f32 temp_f16_30;
    f32 temp_f16_67;
    f32 temp_f16_90;
    f32 temp_f18_42;
    f32 temp_f18_87;
    f32 temp_f2_142;
    f32 temp_f4_48;
    f32 temp_f4_80;
    f32 temp_f6_54;
    f32 temp_f8_60;

    temp_v1_10 = arg0->ledge_info_pointer;
    if ((u8) arg4 != 0) {
        sp7C = temp_v1_10;
        var_a0_19 = func_global_asm_806732A8(D_global_asm_807FB5DC, D_global_asm_807FB5F6);
    } else {
        var_a0_19 = D_global_asm_807FB5D4;
    }
    temp_f16_30 = (f32) M2C_FIELD(var_a0_19, s32 *, 0x24) / 8.0f;
    sp48 = temp_f16_30;
    temp_f10_36 = (f32) M2C_FIELD(var_a0_19, s32 *, 0x28) / 8.0f;
    sp3C = temp_f10_36;
    temp_f18_42 = (f32) M2C_FIELD(var_a0_19, s32 *, 0x2C) / 8.0f;
    sp30 = temp_f18_42;
    temp_f4_48 = (f32) M2C_FIELD(var_a0_19, s32 *, 0x30) / 8.0f;
    sp4C = temp_f4_48;
    temp_f6_54 = (f32) M2C_FIELD(var_a0_19, s32 *, 0x34) / 8.0f;
    sp40 = temp_f6_54;
    temp_f8_60 = (f32) M2C_FIELD(var_a0_19, s32 *, 0x38) / 8.0f;
    sp34 = temp_f8_60;
    sp20 = temp_f16_30;
    temp_f16_67 = (f32) M2C_FIELD(var_a0_19, s32 *, 0x3C) / 8.0f;
    sp50 = temp_f16_67;
    sp24 = temp_f10_36;
    temp_f10_74 = (f32) M2C_FIELD(var_a0_19, s32 *, 0x40) / 8.0f;
    sp44 = temp_f10_74;
    sp28 = temp_f18_42;
    sp2C = temp_f4_48;
    temp_f4_80 = sp20;
    sp20 = temp_f6_54;
    sp84 = var_a0_19;
    sp7C = temp_v1_10;
    temp_f18_87 = (f32) M2C_FIELD(var_a0_19, s32 *, 0x44) / 8.0f;
    sp74 = temp_f10_74 - sp24;
    temp_f16_90 = temp_f16_67 - temp_f4_80;
    sp70 = temp_f16_90;
    sp38 = temp_f18_87;
    sp78 = temp_f18_87 - sp28;
    sp64 = sp2C - temp_f4_80;
    sp68 = sp20 - sp24;
    sp6C = temp_f8_60 - sp28;
    sp58 = (sp74 * sp6C) - (sp68 * sp78);
    temp_f10_118 = (sp78 * sp64) - (sp6C * temp_f16_90);
    sp5C = temp_f10_118;
    sp60 = (temp_f16_90 * sp68) - (sp64 * sp74);
    temp_f2_142 = 1.0f / sqrtf((sp60 * sp60) + ((sp58 * sp58) + (sp5C * temp_f10_118)));
    *arg1 = sp58 * temp_f2_142;
    *arg2 = sp5C * temp_f2_142;
    *arg3 = sp60 * temp_f2_142;
    func_global_asm_806744A8(var_a0_19, temp_v1_10->unk0, temp_v1_10->unk4, temp_v1_10->unk8, temp_v1_10->unkC);
    if ((u8) arg4 != 0) {
        if (arg0->object_properties_bitfield & 0x800) {
            D_global_asm_807FB5C4 = M2C_FIELD(temp_v1_10, s32 *, 0xB0);
            D_global_asm_807FB5CC = M2C_FIELD(temp_v1_10, s32 *, 0xB4);
        }
        M2C_FIELD(temp_v1_10, s32 *, 0xB0) = (s32) D_global_asm_807FB5C4;
        M2C_FIELD(temp_v1_10, s32 *, 0xB4) = (s32) D_global_asm_807FB5CC;
    }
}
#endif

s32 func_global_asm_806717FC(Actor *arg0) {
    PlayerAdditionalActorData *PaaD;
    switch (arg0->unk58) {
        case ACTOR_TINY:
            PaaD = arg0->PaaD;
            if (character_change_array[PaaD->unk1A4].unk2C0 != 1) {
                return 20;
            }
            return 50;
        case ACTOR_DIDDY:
            return 50;
        case ACTOR_DK:
            return 50;
        default:
            return 50;
    }
}

// Actor & Matrix
#if 1 // NMDRAFT func_global_asm_80671880
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_70FD0/func_global_asm_80671880.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80671880(void *arg0, s32 arg1) {
    f32 spB4;
    f32 spB0;
    f32 spAC;
    f32 var_f22_26;
    s32 temp_s6_66;
    u32 temp_v0_70;
    u8 var_v0_56;
    void *temp_s7_28;
    void *temp_v0_34;
    void *var_s0_62;

    var_f22_26 = 0.15f;
    temp_s7_28 = M2C_FIELD(arg0, void **, 0x140);
    if ((arg1 & 0xFF) || (M2C_FIELD(temp_s7_28, s32 *, 0x80) != M2C_FIELD(temp_s7_28, s32 *, 0x7C))) {
        temp_v0_34 = M2C_FIELD(arg0, void **, 4);
        if (temp_v0_34 != NULL) {
            var_f22_26 = M2C_FIELD(temp_v0_34, f32 *, 0x38);
        }
        if (M2C_FIELD(arg0, s32 *, 0x64) & 0x800) {
            var_f22_26 = M2C_FIELD(arg0, f32 *, 0x120);
        }
        if (object_timer == M2C_FIELD(temp_s7_28, s32 *, 0x88)) {
            var_v0_56 = D_global_asm_807444FC;
        } else {
            var_v0_56 = (D_global_asm_807444FC ^ 1) & 0xFF;
        }
        var_s0_62 = M2C_FIELD(temp_s7_28, void **, 0x8C);
        temp_s6_66 = M2C_FIELD((temp_s7_28 + (var_v0_56 * 4)), s32 *, 0x74);
        if (var_s0_62 != NULL) {
            do {
                temp_v0_70 = M2C_FIELD(var_s0_62, u32 *, 0x20);
                if (temp_v0_70 == -1U) {
                    memcpy(&sp6C[0], M2C_FIELD(temp_s7_28, void **, 0x70), 0x40U);
                    guMtxXFMF((f32 (*)[4]) &sp6C[0], M2C_FIELD(var_s0_62, f32 *, 0), M2C_FIELD(var_s0_62, f32 *, 4), M2C_FIELD(var_s0_62, f32 *, 8), &spB4, &spB0, &spAC);
                } else {
                    guMtxXFML(((temp_v0_70 >> 6) << 6) + temp_s6_66, M2C_FIELD(var_s0_62, f32 *, 0), M2C_FIELD(var_s0_62, f32 *, 4), M2C_FIELD(var_s0_62, f32 *, 8), &spB4, &spB0, &spAC);
                }
                M2C_FIELD(var_s0_62, s32 *, 0x10) = (s32) (spB4 * 8.0f);
                M2C_FIELD(var_s0_62, s32 *, 0x14) = (s32) (spB0 * 8.0f);
                M2C_FIELD(var_s0_62, s32 *, 0x18) = (s32) (spAC * 8.0f);
                M2C_FIELD(var_s0_62, s32 *, 0x1C) = (s32) (M2C_FIELD(var_s0_62, f32 *, 0xC) * var_f22_26 * 8.0f);
                var_s0_62 = M2C_FIELD(var_s0_62, void **, 0x28);
            } while (var_s0_62 != NULL);
        }
        M2C_FIELD(temp_s7_28, s32 *, 0x7C) = (s32) M2C_FIELD(temp_s7_28, s32 *, 0x80);
    }
}
#endif

// close, doable
#if 1 // NMDRAFT func_global_asm_80671A6C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_70FD0/func_global_asm_80671A6C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80671A6C(void *arg0, s32 arg1) {
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    s32 temp_s6_41;
    u32 temp_v0_47;
    u32 temp_v1_23;
    u8 var_v0_31;
    void *var_s0_37;

    if ((arg1 & 0xFF) || (object_timer != M2C_FIELD(arg0, u32 *, 0x84))) {
        temp_v1_23 = object_timer;
        if (temp_v1_23 == M2C_FIELD(arg0, s32 *, 0x88)) {
            var_v0_31 = D_global_asm_807444FC;
        } else {
            var_v0_31 = (D_global_asm_807444FC ^ 1) & 0xFF;
        }
        var_s0_37 = M2C_FIELD(arg0, void **, 0x90);
        temp_s6_41 = M2C_FIELD((arg0 + (var_v0_31 * 4)), s32 *, 0x74);
        if (var_s0_37 != NULL) {
            do {
                temp_v0_47 = M2C_FIELD(var_s0_37, u32 *, 0x18);
                if (temp_v0_47 == -1U) {
                    memcpy(&sp5C[0], M2C_FIELD(arg0, void **, 0x70), 0x40U);
                    guMtxXFMF((f32 (*)[4]) &sp5C[0], M2C_FIELD(var_s0_37, f32 *, 0), M2C_FIELD(var_s0_37, f32 *, 4), M2C_FIELD(var_s0_37, f32 *, 8), &spA4, &spA0, &sp9C);
                } else {
                    guMtxXFML(((temp_v0_47 >> 6) << 6) + temp_s6_41, M2C_FIELD(var_s0_37, f32 *, 0), M2C_FIELD(var_s0_37, f32 *, 4), M2C_FIELD(var_s0_37, f32 *, 8), &spA4, &spA0, &sp9C);
                }
                M2C_FIELD(var_s0_37, s32 *, 0xC) = (s32) (spA4 * 8.0f);
                M2C_FIELD(var_s0_37, s32 *, 0x10) = (s32) (spA0 * 8.0f);
                M2C_FIELD(var_s0_37, s32 *, 0x14) = (s32) (sp9C * 8.0f);
                var_s0_37 = M2C_FIELD(var_s0_37, void **, 0x1C);
            } while (var_s0_37 != NULL);
        }
        M2C_FIELD(arg0, u32 *, 0x84) = temp_v1_23;
    }
}
#endif

typedef struct  {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
} fmtx_temp;

typedef struct {
    u8 unk0[0x70 - 0x0];
    f32 *unk70;
    f32 *unk74[1]; // TODO: How many?
    u8 unk78[0x84 - 0x78];
    s32 unk84;
    s32 unk88;
    s32 unk8C;
    s32 unk90;
} Struct80671A6C;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    void *next;
} Struct80671A6C_unk90;

/*
void func_global_asm_80671A6C(Struct80671A6C *arg0, u8 arg1) {
    fmtx_temp *temp_s6;
    u8 var_v0;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    f32 sp5C[4][4];
    Struct80671A6C_unk90 *current;

    if ((arg1) || object_timer != arg0->unk84) {
        if (object_timer == arg0->unk88) {
            var_v0 = D_global_asm_807444FC;
        } else {
            var_v0 = D_global_asm_807444FC ^ 1;
        }
        current = arg0->unk90;
        temp_s6 = arg0->unk74[var_v0];
        while (current != NULL) {
            if (current->unk18 == -1) {
                memcpy(sp5C, arg0->unk70, 0x40);
                guMtxXFMF(sp5C, current->unk0, current->unk4, current->unk8, &spA4, &spA0, &sp9C);
            } else {
                guMtxXFML(&temp_s6[current->unk18], current->unk0, current->unk4, current->unk8, &spA4, &spA0, &sp9C);
            }
            current->unkC = spA4 * 8.0f;
            current->unk10 = spA0 * 8.0f;
            current->unk14 = sp9C * 8.0f;
            current = current->next;
        }
        arg0->unk84 = object_timer;
    }
}
*/

u8 getBonePosition(Actor *actor, s32 boneIndex, f32 *x, f32 *y, f32 *z) {
    s32 var_v0_2;
    LedgeInfo90 *current;
    u8 var_v0;
    LedgeInfo *temp_t7;
    f32 temp = 8.f;

    temp_t7 = actor->ledge_info_pointer;
    var_v0 = 0;
    if (temp_t7 != NULL) {
        func_global_asm_80671A6C(temp_t7, 1);
        current = actor->ledge_info_pointer->unk90;
        var_v0_2 = boneIndex - 1;
        while ((current != NULL) && (var_v0_2 != 0)) {
            current = current->next;
            var_v0_2 -= 1;
        }
        if (current == NULL) {
            *z = 0.0f;
            *y = 0.0f;
            *x = 0.0f;
            return 0;
        }
        var_v0 = 1;

        *x = current->unkC / temp;
        *y = current->unk10 / temp;
        *z = current->unk14 / temp;
        return var_v0;
    }
    return var_v0;
}

void func_global_asm_80671D10(Actor *arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    s32 phi_v0 = arg1 - 1;
    LedgeInfo90 *phi_v1 = arg0->ledge_info_pointer->unk90;

    while (phi_v1 && phi_v0) {
        phi_v1 = phi_v1->next;
        phi_v0--;
    }

    *arg2 = phi_v1->unk0;
    *arg3 = phi_v1->unk4;
    *arg4 = phi_v1->unk8;
}

s32 func_global_asm_80671D64(Actor *arg0, s32 arg1) {
    LedgeInfo *temp_v0;
    LedgeInfo90 *var_a1;
    s32 var_a2;
    u8 var_v1;
    s32 var_a0;

    temp_v0 = arg0->ledge_info_pointer;
    if (object_timer == temp_v0->unk88) {
        var_v1 = D_global_asm_807444FC;
    } else {

        var_v1 = D_global_asm_807444FC ^ 1;
    }
    var_a0 = (s32) temp_v0->unk74[var_v1];
    var_a1 = temp_v0->unk90;
    for (arg1--; arg1 != 0; arg1--) {
        var_a1 = var_a1->next;
    }

    return (((u32) var_a1->unk18 >> 6) << 6) + var_a0;
}

u8 func_global_asm_80671F54(f32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5);

u8 func_global_asm_80671E00(f32 arg0, f32 arg1, f32 arg2, f32 arg3, s16 *arg4, s16 *arg5, u8 arg6, u16 arg7) {
    u8 sp4F;

    arg0 *= 8.0f;
    arg1 *= 8.0f;
    arg2 *= 8.0f;
    arg3 *= 8.0f;
    *arg4 = 0;
    *arg5 = 0xFFF;
    D_global_asm_807FB606 = 0;
    func_global_asm_80672E90(arg0, arg1, arg2);
    func_global_asm_80672C70(arg7);
    if (arg6) {
        sp4F = func_global_asm_806734E4(arg0, arg1, arg2, arg3, arg4, arg5);
        sp4F |= func_global_asm_80671F54(arg0, arg1, arg2, arg3, arg4, arg5);
    } else {
        sp4F = func_global_asm_806730A4(arg0, arg1, arg2, arg3);
        if (!sp4F) {
            sp4F = func_global_asm_80671F54(arg0, arg1, arg2, arg3, arg4, arg5);
        }
    }
    return sp4F;
}

s32 func_global_asm_80673708(s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_global_asm_80674ADC(s32, s32, s32, s32, s32, s32, s32, s32);
extern s8 D_global_asm_807FB5FD;
extern s32 D_global_asm_80747D70;
extern s32 D_global_asm_807FB53C;

u8 func_global_asm_80671F54(f32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    u8 var_fp;
    s32 var_s1;
    s32 i;
    Prop *temp_s0;
    Prop_seg28 *temp_s0_2;
    Prop_ScriptData *temp_v0;

    var_fp = 0;
    D_global_asm_807FB5FD = 0;
    for (i = 0; i < D_global_asm_80747D70; i++) {
        temp_s0_2 = &D_global_asm_807F6000[i].unk28;
        temp_s0 = &D_global_asm_807F6000[i];
        if (temp_s0_2->unk18 != 0) {
            if ((D_global_asm_807FB53C != 0xBC) || (D_global_asm_807F6000[i].unk48.unk24 & 2)) {
                if (func_global_asm_80674ADC(arg0, arg1, arg2, arg3, temp_s0_2->unk0, temp_s0_2->unk4, temp_s0_2->unk8, temp_s0_2->unkC) != 0) {
                    if (temp_s0_2->unk15 & 1) {
                        temp_v0 = D_global_asm_807F6000[i].unk7C;
                        if ((temp_v0 == NULL) || (temp_v0->unk70 != 0)) {
                            var_fp |= func_global_asm_80673708(arg0, arg1, arg2, arg3, temp_s0_2->unk18, temp_s0_2->unk1C, arg4, arg5);
                        }
                    }
                }
            }
        }
    }
    return var_fp;
}

s16 func_global_asm_80672134(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s16 var_a3;
    s16 temp_v0_2;
    s16 var_a1;
    f32 var_f2;
    s16 var_v0;

    if (arg1 >= arg0) {
        if (arg2 >= arg0 && arg1 >= arg2) {
            return 9999;
        }
    } else {
        if (!(arg2 < arg0) || arg1 >= arg2) {
            return 9999;
        }
    }
    var_a3 = arg2 + 0x800;
    if (var_a3 >= 0x1000) {
        var_a3 = var_a3 - 0x1000;
    }
    temp_v0_2 = func_global_asm_80672A70(arg0, arg1);
    var_a1 = ABS(arg0 - temp_v0_2);
    if (var_a1 >= 0x800) {
        var_a1 = 0xFFF - var_a1;
    }
    var_v0 = ABS(var_a3 - temp_v0_2);
    if (var_v0 >= 0x800) {
        var_v0 = 0xFFF - var_v0;
    }
    if (var_a1 != 0) {
        var_f2 = (f32)var_v0 / var_a1;
    } else {
        var_f2 = 0.0f;
    }
    if (var_f2 > 1.0) {
        var_f2 = 1.0f;
    }
    if (var_f2 < 0.2) {
        var_f2 = 0.0f;
    }
    return arg3 * var_f2;
}

s32 func_global_asm_806725A0(Actor *arg0, s16 arg1);

s32 func_global_asm_80672328(Actor *arg0, f32 arg1, f32 arg2) {
    s32 temp_f6;
    s32 temp_f16;
    s32 temp_f8; // sp44
    s32 temp_f18; // sp40
    s32 dx;
    s32 dz;
    f32 temp_f0; // sp34
    s16 phi_a2;

    temp_f8 = arg0->unk88 * 8.0f;
    temp_f6 = arg1 * 8.0f;
    temp_f18 = arg0->unk90 * 8.0f;
    temp_f16 = arg2 * 8.0f;
    dx = temp_f6 - temp_f8;
    dz = temp_f16 - temp_f18;
    temp_f0 = sqrtf(SQ(dx) + SQ(dz));
    if (temp_f0 == 0.0) {
        return TRUE;
    }
    if ((dx >= 0) && (dz >= 0)) {
        phi_a2 = func_global_asm_80611E60((dx * 65535.9) / temp_f0) >> 4;
    }
    if ((dx >= 0) && (dz < 0)) {
        phi_a2 = (func_global_asm_80611E60(((temp_f18 - temp_f16) * 65535.9) / temp_f0) >> 4) + 0x400;
    }
    if ((dx < 0) && (dz < 0)) {
        phi_a2 = (func_global_asm_80611E60(((temp_f8 - temp_f6) * 65535.9) / temp_f0) >> 4) + 0x800;
    }
    if ((dx < 0) && (dz >= 0)) {
        phi_a2 = (func_global_asm_80611E60(((dz) * 65535.9) / temp_f0) >> 4) + 0xC00;
    }
    return func_global_asm_806725A0(arg0, phi_a2) ? TRUE : FALSE;
}

s32 func_global_asm_806725A0(Actor *arg0, s16 arg1) {
    s16 sp26, sp24;

    return func_global_asm_80672680(sp24, arg1, arg0->unkF4, arg0->unkF6, &sp26);
}

s32 func_global_asm_806725E4(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s16 sp26, sp24;

    return func_global_asm_806726DC(sp24, arg2, arg0, arg1, &sp26, arg3);
}

s32 func_global_asm_80672630(Actor *arg0, s16 arg1, s16 arg2) {
    s16 sp26, sp24;

    return func_global_asm_806726DC(sp24, arg1, arg0->unkF4, arg0->unkF6, &sp26, arg2);
}

s32 func_global_asm_80672680(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16* arg4) {
    return func_global_asm_806726DC(arg0, arg1, arg2, arg3, arg4, 0xA);
}

s32 func_global_asm_806726DC(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 *arg4, s16 arg5) {
    u8 phi_a0;
    s16 phi_t2 = arg2 + arg5;
    s16 phi_t3 = arg3 - arg5;

    if (arg3 >= arg2) {
        if ((phi_t2 < phi_t3) && (arg1 >= phi_t2) && (phi_t3 >= arg1)) {
            *arg4 = arg1;
            return TRUE;
        }
        *arg4 = func_global_asm_806728F0(arg2, arg3, arg1);
    } else {
        phi_a0 = 0;
        if (phi_t2 >= 0x1000) {
            phi_t2 -= 0x1000;
            phi_a0 = 1;
        }
        if (phi_t3 < 0) {
            phi_t3 += 0x1000;
            phi_a0 += 2;
        }
        switch (phi_a0) {
            case 0:
                if ((arg1 >= phi_t2) || (phi_t3 >= arg1)) {
                    *arg4 = arg1;
                    return TRUE;
                }
                *arg4 = func_global_asm_806728F0(arg2, arg3, arg1);
                break;
            case 1:
            case 2:
                if ((phi_t2 < phi_t3) && (arg1 >= phi_t2) && (phi_t3 >= arg1)) {
                    *arg4 = arg1;
                    return TRUE;
                }
                *arg4 = func_global_asm_806728F0(arg2, arg3, arg1);
                break;
            case 3:
                *arg4 = func_global_asm_806728F0(arg2, arg3, arg1);
                break;
        }
    }
    return FALSE;
}

s32 func_global_asm_806728F0(s16 arg0, s16 arg1, s16 arg2) {
    s16 phi_a3;
    s16 phi_t0;
    s16 phi_v0;
    s16 phi_a0;
    s16 phi_v1;

    phi_a3 = arg0 + 0xA;
    phi_t0 = arg1 - 0xA;
    phi_a0 = ABS(arg0 - arg2);
    if (phi_a0 >= 0x801) {
        phi_a0 = 0xFFF - phi_a0;
    }
    phi_v0 = ABS(arg1 - arg2);
    if (phi_v0 >= 0x801) {
        phi_v0 = 0xFFF - phi_v0;
    }
    if (phi_v0 >= phi_a0) {
        if (phi_a3 >= 0x1000) {
            phi_a3 -= 0xFFF;
        }
        phi_v1 = phi_a3;
    } else {
        if (phi_t0 < 0) {
            phi_t0 += 0xFFF;
        }
        phi_v1 = phi_t0;
    }
    if (arg1 >= arg0) {
        if ((phi_v1 < arg0) || (arg1 < phi_v1)) {
            phi_v1 = func_global_asm_80672A70(arg0, arg1);
        }
    } else if ((phi_v1 < arg0) && (arg1 < phi_v1)) {
        phi_v1 = func_global_asm_80672A70(arg0, arg1);
    }
    return phi_v1;
}

s16 func_global_asm_80672A70(s16 arg0, s16 arg1) {
    s16 temp_v0;

    if (arg1 >= arg0) {
        return (arg0 + arg1) >> 1;
    }
    temp_v0 = (((arg1 - arg0) + 0xFFF) / 2) + arg0;
    if (temp_v0 >= 0x1000) {
        temp_v0 -= 0xFFF;
    }
    return temp_v0;
}

void func_global_asm_80672AFC(Actor *actor) {
    LedgeInfo *ledgeInfo = actor->ledge_info_pointer;
    if (ledgeInfo) {
        ledgeInfo->unk88 = object_timer;
    }
}

void func_global_asm_80672B1C(Actor *actor) {
    if (actor->noclip_byte & 8) {
        if (actor->ledge_info_pointer->unk6C) {
            actor->unkFC |= func_global_asm_80670548();
        } else {
            actor->ledge_info_pointer->unk60 = 0;
        }
        if (actor->object_properties_bitfield & 0x20) {
            if (actor->ledge_info_pointer->unk24) {
                if (func_global_asm_80672328(actor, actor->ledge_info_pointer->unk1C, actor->ledge_info_pointer->unk20) != 0) {
                    actor->x_position = actor->ledge_info_pointer->unk1C;
                    actor->z_position = actor->ledge_info_pointer->unk20;
                }
            }
        }
    } else {
        if (actor->ledge_info_pointer) {
            actor->ledge_info_pointer->unk6C = 0;
        }
    }
}

u8 func_global_asm_80672BD4(Actor *arg0) {
    return arg0->locked_to_pad
        || arg0->ledge_info_pointer->unk6C
        || arg0->ledge_info_pointer->unk24
        || (arg0->unk6A & 8)
        || (arg0->unk6A & 0x400);
}

void func_global_asm_80672C30(Actor *arg0) {
    arg0->locked_to_pad = 0;
    if (arg0->ledge_info_pointer) {
        arg0->ledge_info_pointer->unk6C = 0;
        arg0->ledge_info_pointer->unk24 = 0;
    }
    arg0->unk6A &= ~0x8;
    arg0->unk6A &= ~0x400;
    arg0->unk64 |= 0x2000;
}

void func_global_asm_80672C70(s32 arg0) {
    D_global_asm_807FB53C = arg0;
    if ((arg0 != 0) && (arg0 != 0xBC)) {
        D_global_asm_807FB5F8 = 2;
        D_global_asm_807FB5FA = 0xA;
    } else {
        D_global_asm_807FB5F8 = 0x64;
        D_global_asm_807FB5FA = 0x64;
    }
}

extern s32 D_global_asm_807FB53C;

s32 func_global_asm_80672CBC(s8 arg0) {
    PlayerAdditionalActorData *PaaD;

    switch (arg0) {
        case 0:
            if (D_global_asm_807FB53C == 0xBC) {
                return TRUE;
            }
            break;
        case 1:
            if (D_global_asm_807FB53C != 0xBC) {
                return TRUE;
            }
            break;
        case 2:
            if ((D_global_asm_807FB53C != 5) || (character_change_array->unk2C0 == 1)) {
                return TRUE;
            }
            break;
        case 3:
            if ((D_global_asm_807FB53C == 5) && (character_change_array->unk2C0 != 1)) {
                return TRUE;
            }
            break;
        case 4:
            if (D_global_asm_807FB53C == 8) {
                return TRUE;
            }
            break;
        case 5:
            D_global_asm_807FB548 = 1;
            return TRUE;
        case 6:
            PaaD = gPlayerPointer->PaaD;
            if ((D_global_asm_807FB53C == 3) && (PaaD->unk1A3 != 0)) {
                return TRUE;
            }
            break;
        case 7:
            PaaD = gPlayerPointer->PaaD;
            if ((D_global_asm_807FB53C == 6) && ((character_change_array->unk2C0 != 1) || (PaaD->unk1CC != PaaD->unk1C0))) {
                return TRUE;
            }
            break;
        case 8:
            if (D_global_asm_807FB53C == 9) {
                return TRUE;
            }
            break;
    }
    return FALSE;
}

void func_global_asm_80672E64(void) {

}

void func_global_asm_80672E6C(void) {
    func_global_asm_806119A0();
}
