#include "common.h"

typedef struct PathPoint {
    s16 unk0;
    s16 x;
    s16 y;
    s16 z;
    u8 speed;
    u8 pad9;
} PathPoint;

typedef struct PathItemSub {
    s16 count;
    s16 unk2;
    s16 data;
} PathItemSub;

typedef struct PathItem {
    s16 id;
    PathItemSub sub;
} PathItem;

typedef struct PathUnk {
    PathPoint *unk0;
    s16 unk4;
} PathUnk;

typedef struct PathFile {
    s16 count;
    s16 data[];
} PathFile;

typedef struct {
    Actor *unk0;
    PathUnk unk4;
    f32 unkC;
    s32 unk10;
    s8 unk14;
    s8 unk15;
    u8 unk16;
    s8 unk17;
    s32 unk18;
    s32 unk1C;
    s8  unk20;
    s8  unk21;
} GlobalASMStruct00;

void func_global_asm_80722E48(PathFile *);

void func_global_asm_80722E00(Maps map) {
    void *paths;

    paths = getPointerTableFile(TABLE_15_PATHS, map, 1, 1);
    func_global_asm_80722E48(paths);
    func_global_asm_8066B434(paths, 0x47, 0x27);
}

extern PathUnk *D_global_asm_807FDB90[];
extern GlobalASMStruct00* D_global_asm_807FDBF8[];

void func_global_asm_80722E48(PathFile *arg0) {
    s16 *var_s2;
    s16 k;
    s16 i, j;
    s16 count;
    s16 *var_s1;
    PathPoint *arg0_dupe;

    for (i = 0; i < 0x1A; i++) {
        D_global_asm_807FDB90[i] = 0;
    }
    count = arg0->count;
    var_s2 = &arg0->data;
    for (i = 0; i < count; i++) {
        k = *var_s2++;
        D_global_asm_807FDB90[k] = malloc(sizeof(PathUnk));
        D_global_asm_807FDB90[k]->unk4 = *var_s2++;
        var_s2++;
        D_global_asm_807FDB90[k]->unk0 = malloc((D_global_asm_807FDB90[k]->unk4 + 1) * sizeof(PathPoint));
        arg0_dupe = var_s2;
        for (j = 0; j < D_global_asm_807FDB90[k]->unk4; j++) {
            D_global_asm_807FDB90[k]->unk0[j] = *(PathPoint *)arg0_dupe++;
        }
        var_s2 = arg0_dupe;
    }
    for (i = 0; i < 0x20; i++) {
        D_global_asm_807FDBF8[i] = 0;
    }
}

// Used in func_global_asm_80722FEC as well as func_global_asm_807245D8.

s32 func_global_asm_80722FEC(u8 arg0) {
    if (D_global_asm_807FDB90[arg0]) {
        return TRUE;
    }
    return FALSE;
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80723020)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_127B00/func_global_asm_80723020.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80723020(Actor *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6) {
    u8 sp5C;
    s16 sp5A;
    s16 sp58;
    s16 sp56;
    M2C_UNK sp54;
    s32 sp50;
    GlobalASMStruct00 **temp_s3_65;
    GlobalASMStruct00 **var_s3_31;
    GlobalASMStruct00 *temp_v0_66;
    PathUnk **temp_s7_8;
    PathUnk *temp_s4_9;
    PathUnk *temp_s5_70;
    s32 temp_s0_12;
    s32 var_s0_110;
    s32 var_s1_109;
    s32 var_s2_112;
    s32 var_s6_21;
    s32 var_v0_22;
    s32 var_v1_79;

    temp_s7_8 = &D_global_asm_807FDB90[arg1];
    temp_s4_9 = *temp_s7_8;
    temp_s0_12 = arg2 & 0xFF;
    var_s6_21 = 0;
    var_v0_22 = 0;
    if (temp_s4_9 == NULL) {
        return -1;
    }
    var_s3_31 = &D_global_asm_807FDBF8[0];
loop_3:
    if (*var_s3_31 == NULL) {
        var_v0_22 = 1;
    } else {
        var_s6_21 += 1;
        var_s3_31 += 4;
    }
    if ((var_s6_21 < 0x20) && (var_v0_22 == 0)) {
        goto loop_3;
    }
    if (var_v0_22 == 0) {
        return -1;
    }
    if ((temp_s4_9->unk4 == 1) && (temp_s0_12 == 0)) {
        return -1;
    }
    temp_s3_65 = &D_global_asm_807FDBF8[var_s6_21];
    sp50 = 0;
    temp_v0_66 = malloc(0x2CU);
    *temp_s3_65 = temp_v0_66;
    temp_s5_70 = &temp_v0_66->unk4;
    temp_v0_66->unk4.unk4 = (*temp_s7_8)->unk4;
    var_v1_79 = 0;
    temp_s5_70->unk0 = malloc((temp_v0_66->unk4.unk4 * 0xA) + 0xA);
    if (temp_s0_12 != 0) {
        temp_s5_70->unk4 += 1;
        sp5C = arg6;
        sp56 = (s16) (s32) arg3;
        sp58 = (s16) (s32) arg4;
        sp5A = (s16) (s32) arg5;
        memcpy(temp_s5_70->unk0, &sp54, 0xAU);
        var_v1_79 = 1;
    }
    var_s1_109 = var_v1_79 * 0xA;
    var_s0_110 = 0;
    var_s2_112 = 0;
    if ((*temp_s7_8)->unk4 > 0) {
        do {
            memcpy(temp_s5_70->unk0 + var_s1_109, (*temp_s7_8)->unk0 + var_s2_112, 0xAU);
            var_s0_110 += 1;
            var_s2_112 += 0xA;
            var_s1_109 += 0xA;
        } while (var_s0_110 < (*temp_s7_8)->unk4);
    }
    (*temp_s3_65)->unk0 = arg0;
    (*temp_s3_65)->unkC = 0.0f;
    (*temp_s3_65)->unk1C = 0;
    (*temp_s3_65)->unk10 = 0;
    (*temp_s3_65)->unk16 = 0;
    (*temp_s3_65)->unk15 = 0;
    (*temp_s3_65)->unk14 = 0;
    (*temp_s3_65)->unk18 = 1;
    (*temp_s3_65)->unk21 = 0;
    (*temp_s3_65)->unk20 = 1;
    return var_s6_21;
}
#endif

void func_global_asm_80723284(s32 arg0, u8 arg1) {
    if (arg0 != -1 && D_global_asm_807FDBF8[arg0]) {
        D_global_asm_807FDBF8[arg0]->unk20 = arg1;
    }
}

void func_global_asm_807232B8(s32 arg0, u8 arg1) {
    if (arg0 != -1 && D_global_asm_807FDBF8[arg0]) {
        D_global_asm_807FDBF8[arg0]->unk16 = arg1;
    }
}

void func_global_asm_807232EC(s32 arg0, u8 arg1) {
    if (arg0 != -1 && D_global_asm_807FDBF8[arg0]) {
        D_global_asm_807FDBF8[arg0]->unk15 = arg1;
    }
}

void func_global_asm_80723320(s32 arg0, s32 arg1) {
    if (arg0 != -1 && D_global_asm_807FDBF8[arg0]) {
        D_global_asm_807FDBF8[arg0]->unk18 = arg1;
    }
}

void func_global_asm_8072334C(s32 arg0, u8 arg1) {
    if (arg0 != -1 && D_global_asm_807FDBF8[arg0]) {
        D_global_asm_807FDBF8[arg0]->unk21 = arg1;
    }
}

void func_global_asm_80723380(s32 arg0, u8 arg1) {
    if (arg0 != -1 && D_global_asm_807FDBF8[arg0]) {
        D_global_asm_807FDBF8[arg0]->unk14 = arg1;
    }
}

void func_global_asm_807233B4(Actor *arg0) {
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if (D_global_asm_807FDBF8[i] != NULL) {
            if (arg0 == D_global_asm_807FDBF8[i]->unk0) {
                func_global_asm_80723428(i);
            }
        }
    }
}

void func_global_asm_80723428(s32 arg0) {
    if (arg0 == -1 || D_global_asm_807FDBF8[arg0]) {
        free(D_global_asm_807FDBF8[arg0]);
        D_global_asm_807FDBF8[arg0] = NULL;
    }
}

// rodata
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80723484)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_127B00/func_global_asm_80723484.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80723484(s32 arg0, Actor *arg1) {
    GlobalASMStruct00 *temp_a1_16;
    PathPoint *temp_t1_58;
    f32 temp_f12_96;
    f32 temp_f2_107;
    f32 temp_f2_225;
    f32 temp_f2_59;
    f32 var_f18_86;
    f32 var_f6_66;
    s16 temp_a1_246;
    s16 temp_t1_34;
    s16 var_a0_120;
    s32 temp_a0_128;
    s32 temp_a0_235;
    s32 temp_a0_245;
    s32 temp_a3_125;
    s32 temp_a3_242;
    s32 temp_f10_108;
    s32 temp_hi_289;
    s32 temp_lo_129;
    s32 temp_lo_249;
    s32 temp_t0_142;
    s32 temp_t0_248;
    s32 temp_t0_35;
    s32 temp_t4_263;
    s32 temp_t7_144;
    s32 var_a2_31;
    u8 temp_a1_24;
    u8 temp_t0_164;
    u8 temp_t0_279;
    u8 temp_t0_95;
    u8 temp_t2_63;
    u8 temp_t9_73;

    if ((arg0 != -1) && (temp_a1_16 = D_global_asm_807FDBF8[arg0], (temp_a1_16 != NULL)) && ((u8) temp_a1_16->unk21 != 0)) {
        temp_a1_24 = temp_a1_16->unk16;
        if (temp_a1_24 == 0) {
            var_a2_31 = temp_a1_16->unk10 + 1;
        } else {
            temp_t1_34 = temp_a1_16->unk4.unk4;
            temp_t0_35 = temp_a1_16->unk10 + 1;
            if (temp_t0_35 >= temp_t1_34) {
                var_a2_31 = temp_t0_35 % (s32) (temp_t1_34 - 1);
            } else {
                var_a2_31 = temp_t0_35;
            }
        }
        temp_t1_58 = temp_a1_16->unk4.unk0;
        temp_f2_59 = temp_a1_16->unkC;
        temp_t2_63 = M2C_FIELD((temp_t1_58 + (temp_a1_16->unk10 * 0xA)), u8 *, 8);
        var_f6_66 = (f32) temp_t2_63;
        if ((s32) temp_t2_63 < 0) {
            var_f6_66 += 4294967296.0f;
        }
        temp_t9_73 = (u8) temp_a1_16->unk20;
        var_f18_86 = (f32) temp_t9_73;
        if ((s32) temp_t9_73 < 0) {
            var_f18_86 += 4294967296.0f;
        }
        temp_t0_95 = (u8) temp_a1_16->unk14;
        temp_f12_96 = var_f18_86 * (f32) ((f64) (var_f6_66 + ((f32) (M2C_FIELD((temp_t1_58 + (var_a2_31 * 0xA)), u8 *, 8) - temp_t2_63) * temp_f2_59)) / 300.0);
        switch (temp_t0_95) {                       /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            temp_a1_16->unkC = temp_f2_59 + temp_f12_96;
            temp_f2_107 = temp_a1_16->unkC;
            temp_f10_108 = (s32) temp_f2_107;
            temp_a1_16->unk10 += temp_f10_108;
            temp_a1_16->unkC = temp_f2_107 - (f32) temp_f10_108;
            if (temp_a1_24 == 0) {
                var_a0_120 = temp_a1_16->unk4.unk4 - 1;
            } else {
                var_a0_120 = temp_a1_16->unk4.unk4;
            }
            temp_a3_125 = temp_a1_16->unk10;
            temp_a0_128 = temp_a1_16->unk4.unk4 - 1;
            if (temp_a3_125 >= var_a0_120) {
                temp_lo_129 = temp_a3_125 / temp_a0_128;
                temp_t0_142 = temp_a1_16->unk18;
                temp_t7_144 = temp_a1_16->unk1C + temp_lo_129;
                temp_a1_16->unk1C = temp_t7_144;
                if ((temp_t7_144 >= temp_t0_142) && (temp_t0_142 != -1)) {
                    temp_a1_16->unk10 = temp_a1_16->unk4.unk4 - 2;
                    temp_a1_16->unk21 = 0;
                    temp_a1_16->unkC = 1.0f;
                    if ((u8) temp_a1_16->unk15 == 1) {
                        temp_a1_16->unk14 = 1;
                        return;
                    }
                } else {
                    temp_t0_164 = (u8) temp_a1_16->unk15;
                    switch (temp_t0_164) {          /* switch 2; irregular */
                    case 0:                         /* switch 2 */
                        if (temp_a1_16->unk16 == 0) {
                            temp_a1_16->unk10 = temp_a3_125 % temp_a0_128;
                            return;
                        }
                        temp_a1_16->unk10 = temp_a3_125 % temp_a1_16->unk4.unk4;
                        return;
                    case 1:                         /* switch 2 */
                        if (temp_lo_129 != 0) {
                            temp_a1_16->unk14 = 1;
                            temp_a1_16->unk10 = temp_a1_16->unk4.unk4 - 2;
                            temp_a1_16->unkC = 1.0f;
                            return;
                        }
                        break;
                    }
                }
            }
            break;
        case 1:                                     /* switch 1 */
            temp_a1_16->unkC = temp_f2_59 - temp_f12_96;
            temp_f2_225 = temp_a1_16->unkC;
            if ((f64) temp_f2_225 < 0.0) {
                temp_a0_235 = (s32) temp_f2_225 - 1;
                temp_a1_16->unk10 += temp_a0_235;
                temp_a1_16->unkC = temp_f2_225 - (f32) temp_a0_235;
            }
            temp_a3_242 = temp_a1_16->unk10;
            temp_a0_245 = -temp_a3_242;
            if (temp_a3_242 < 0) {
                temp_a1_246 = temp_a1_16->unk4.unk4;
                temp_t0_248 = temp_a1_16->unk18;
                temp_lo_249 = temp_a0_245 / temp_a1_246;
                temp_t4_263 = temp_a1_16->unk1C + temp_lo_249 + 1;
                temp_a1_16->unk1C = temp_t4_263;
                if ((temp_t4_263 >= temp_t0_248) && (temp_t0_248 != -1)) {
                    temp_a1_16->unk10 = 0;
                    temp_a1_16->unk21 = 0;
                    temp_a1_16->unkC = 0.0f;
                    if ((u8) temp_a1_16->unk15 == 1) {
                        temp_a1_16->unk14 = 0;
                        return;
                    }
                } else {
                    temp_t0_279 = (u8) temp_a1_16->unk15;
                    switch (temp_t0_279) {          /* switch 3; irregular */
                    case 0:                         /* switch 3 */
                        temp_hi_289 = temp_a0_245 % (s32) (temp_a1_246 - 1);
                        temp_a1_16->unk10 = temp_hi_289;
                        if (temp_hi_289 != 0) {
                            temp_a1_16->unk10 = (temp_a1_246 - temp_hi_289) - 1;
                            return;
                        }
                        break;
                    case 1:                         /* switch 3 */
                        if ((temp_lo_249 + 1) != 0) {
                            temp_a1_16->unk14 = 0;
                            temp_a1_16->unk10 = 0;
                            temp_a1_16->unkC = 0.0f;
                        }
                        break;
                    }
                }
            }
            break;
        }
    }
}
#endif

f32 func_global_asm_80627A00(f64, f32, f32, f32, f32);
void func_global_asm_807238D4(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    u8 temp[4];
    GlobalASMStruct00 *temp_a0;
    PathUnk *sub;

    if ((arg0 != -1) && (D_global_asm_807FDBF8[arg0] != NULL)) {
        func_global_asm_80627B58(0.5f);
        temp_a0 = D_global_asm_807FDBF8[arg0];
        sub = &temp_a0->unk4;
        if (temp_a0->unk16 == 0) {
            temp[0] = ((temp_a0->unk10 - 1) < 0) ? 0 : temp_a0->unk10 - 1;
            temp[2] = ((temp_a0->unk10 + 1) >= sub->unk4) ? sub->unk4 - 1 : temp_a0->unk10 + 1;
            temp[3] = ((temp_a0->unk10 + 2) >= sub->unk4) ? sub->unk4 - 1 : temp_a0->unk10 + 2;
        } else {
            temp[0] = ((temp_a0->unk10 - 1) < 0) ? sub->unk4 - 1 : temp_a0->unk10 - 1;
            temp[2] = ((temp_a0->unk10 + 1) >= sub->unk4) ? (temp_a0->unk10 + 1) % sub->unk4 : temp_a0->unk10 + 1;
            temp[3] = ((temp_a0->unk10 + 2) >= sub->unk4) ? (temp_a0->unk10 + 2) % sub->unk4 : temp_a0->unk10 + 2;
        }
        temp[1] = (u8) temp_a0->unk10;
        *arg1 = func_global_asm_80627A00((f64) temp_a0->unkC, sub->unk0[temp[0]].x, sub->unk0[temp[1]].x, sub->unk0[temp[2]].x, sub->unk0[temp[3]].x);
        *arg2 = func_global_asm_80627A00((f64) temp_a0->unkC, sub->unk0[temp[0]].y, sub->unk0[temp[1]].y, sub->unk0[temp[2]].y, sub->unk0[temp[3]].y);
        *arg3 = func_global_asm_80627A00((f64) temp_a0->unkC, sub->unk0[temp[0]].z, sub->unk0[temp[1]].z, sub->unk0[temp[2]].z, sub->unk0[temp[3]].z);
    }
}

u8 func_global_asm_80723C98(s32 arg0) {
    if (arg0 == -1 || !D_global_asm_807FDBF8[arg0]) {
        return 0;
    }
    return D_global_asm_807FDBF8[arg0]->unk21;
}

void func_global_asm_80723CCC(s32 arg0, s32 arg1, f32 arg2, f32 *arg3, f32 *arg4, f32 *arg5) {
    u8 temp[4];
    PathUnk *path;

    func_global_asm_80627B58(0.5f);
    path = D_global_asm_807FDB90[arg0];
    if (arg1 >= path->unk4) {
        arg1 = path->unk4 - 1;
    }
    temp[0] = ((arg1 - 1) < 0) ? 0 : arg1 - 1;
    temp[1] = arg1;
    temp[2] = ((arg1 + 1) >= path->unk4) ? path->unk4 - 1 : arg1 + 1;
    temp[3] = ((arg1 + 2) >= path->unk4) ? path->unk4 - 1 : arg1 + 2;
    *arg3 = func_global_asm_80627A00(arg2, path->unk0[temp[0]].x, path->unk0[temp[1]].x, path->unk0[temp[2]].x, path->unk0[temp[3]].x);
    *arg4 = func_global_asm_80627A00(arg2, path->unk0[temp[0]].y, path->unk0[temp[1]].y, path->unk0[temp[2]].y, path->unk0[temp[3]].y);
    *arg5 = func_global_asm_80627A00(arg2, path->unk0[temp[0]].z, path->unk0[temp[1]].z, path->unk0[temp[2]].z, path->unk0[temp[3]].z);
}

f32 func_global_asm_80724308(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, f32 arg5);

void func_global_asm_80723F88(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 *arg4, f32 *arg5) {
    f64 new_var;
    PathUnk **temp_s1;
    s32 sp68;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f24;
    f32 var_f26;
    f64 temp_f20;
    s32 temp_s1_2;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s0_2;

    var_f26 = 999999.0f;
    var_f24 = 0.0f;
    func_global_asm_80627B58(0.5f);
    for (var_s0 = 0; var_s0 < D_global_asm_807FDB90[arg0]->unk4; var_s0++) {
        temp_f0 = func_global_asm_80724308(arg0, arg1, arg2, arg3, var_s0, 0.0f);
        if (temp_f0 < var_f26) {
            sp68 = var_s0;
            *arg4 = var_s0;
            *arg5 = 0.0f;
            var_f26 = temp_f0;
        }
    }

    var_s0_2 = MAX(0, sp68 - 1);
    while (var_s0_2 <= (sp68 + 1)) {
        temp_f0_2 = func_global_asm_80724308(arg0, arg1, arg2, arg3, var_s0_2, var_f24);
        if (temp_f0_2 < var_f26) {
            *arg4 = var_s0_2;
            *arg5 = var_f24;
            var_f26 = temp_f0_2;
        }
        var_f24 += 0.005;
        if (var_f24 >= 1.0) {
            var_s0_2++;
            var_f24 -= 1.0;
        }
    }
}

void func_global_asm_80724154(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 *arg4, f32 *arg5) {
    f32 test;
    f32 var_f22;
    f32 highest;
    s32 var_s0;
    s32 i;

    highest = 999999.0f;
    var_s0 = *arg4;
    var_f22 = *arg5 - 0.5;
    i = 0x14;
    if (var_f22 < 0.0) {
        if (var_s0 > 0) {
            var_s0--;
            var_f22 += 1.0f;
        } else {
            var_f22 = 0.0f;
        }
    }
    while (i--) {
        test = func_global_asm_80724308(arg0, arg1, arg2, arg3, var_s0, var_f22);
        if (test < highest) {
            *arg4 = var_s0;
            *arg5 = var_f22;
            highest = test;
        }
        var_f22 += 0.05;
        if (var_f22 >= 1.0f && var_s0 < D_global_asm_807FDB90[arg0]->unk4) {
            var_s0++;
            var_f22 -= 1.0f;
        } else if (var_f22 >= 1.0f) {
            var_f22 = 1.0f;
        }
    }
}

f32 func_global_asm_80724308(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, f32 arg5) {
    u8 temp[4];
    PathUnk *path;
    f32 x;
    f32 y;
    f32 z;

    path = D_global_asm_807FDB90[arg0];
    if (arg4 >= path->unk4) {
        arg4 = path->unk4 - 1;
    }
    temp[0] = MAX(0, arg4 - 1);
    temp[1] = arg4;
    temp[2] = ((arg4 + 1) >= path->unk4) ? (path->unk4 - 1) : (arg4 + 1);
    temp[3] = ((arg4 + 2) >= path->unk4) ? (path->unk4 - 1) : (arg4 + 2);
    x = func_global_asm_80627A00(arg5, path->unk0[temp[0]].x, path->unk0[temp[1]].x, path->unk0[temp[2]].x, path->unk0[temp[3]].x);
    y = func_global_asm_80627A00(arg5, path->unk0[temp[0]].unk0, path->unk0[temp[1]].unk0, path->unk0[temp[2]].unk0, path->unk0[temp[3]].unk0);
    z = func_global_asm_80627A00(arg5, path->unk0[temp[0]].z, path->unk0[temp[1]].z, path->unk0[temp[2]].z, path->unk0[temp[3]].z);
    return sqrtf((SQ(arg1 - x) + SQ(arg2 - y)) + SQ(arg3 - z));
}

s16 func_global_asm_807245D8(s32 arg0) {
    return D_global_asm_807FDB90[arg0]->unk4;
}
