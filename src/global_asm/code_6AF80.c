#include "common.h"

extern void *D_global_asm_80748E14; // TODO: Datatype
extern u8 D_global_asm_80748E18[];

extern f64 D_global_asm_80758F08;

extern u8 D_global_asm_807F951D;
extern f32 D_global_asm_807F9468;
extern u8 D_global_asm_807F946C;
extern u8 D_global_asm_807F946E;
extern f32 D_global_asm_807F9488;
extern f32 D_global_asm_807F948C;
extern s16 D_global_asm_807F9490[];
extern s16 D_global_asm_807F9498[];
extern s16 D_global_asm_807F94A2;
extern s16 D_global_asm_807F94A4;
extern u8 D_global_asm_807F94AA;
extern u8 D_global_asm_807F94AE;
extern u8 D_global_asm_807F94AF;
extern u8 D_global_asm_807F94B0;
extern u8 D_global_asm_807F94B1;
extern u8 D_global_asm_807F94B3;
extern u8 D_global_asm_807F94B4;
extern u8 D_global_asm_807F94B5;
extern u8 D_global_asm_807F94B7;
extern u8 D_global_asm_807F94BC;
extern u8 D_global_asm_807F9484;
extern u8 D_global_asm_807F9510;
extern s32 *D_global_asm_807F95A8[];
extern s32 D_global_asm_807F9678;
extern u8 D_global_asm_807F967C;
extern u8 D_global_asm_807F967D;

extern s32 *D_global_asm_807FB1A0[];

void func_global_asm_80666280(u8 arg0) {
    D_global_asm_807F94B4 = arg0;
}

void func_global_asm_80666290(Actor *actor, void *arg1, void *arg2, void *arg3, void *arg4, u8 arg5) {
    f32 x, y, z;

    D_global_asm_807F94BC = 0;
    D_global_asm_807F94B3 = 0;
    if (actor->unkCC && !actor->locked_to_pad && actor->object_properties_bitfield & 0x10) {
        getBonePosition(actor, actor->unkCC, &x, &y, &z);
    } else {
        x = actor->x_position;
        y = actor->unk8C;
        z = actor->z_position;
    }
    func_global_asm_80666428(actor, x, y, z, arg1, arg2, arg3, arg4, arg5);
}

u8 func_global_asm_8066635C(Actor *arg0, f32 x, f32 y, f32 z, f32 *arg4) {
    u8 sp3F;
    u8 sp3E;
    s32 sp38;
    s32 sp34;
    u8 tmp;

    if (arg0->unk58 == ACTOR_CAMERA) {
        D_global_asm_807F94B3 = 1;
    } else {
        D_global_asm_807F94B3 = 0;
    }
    D_global_asm_807F94BC = 1;
    tmp = func_global_asm_80666428(NULL, x, y, z, &sp3F, &sp38, &sp3E, &sp34, 0);
    *arg4 = D_global_asm_807F948C;
    return tmp;
}

void func_global_asm_806663F8(void) {
    D_global_asm_807F94AE = 0;
    D_global_asm_807F94AF = 0;
    D_global_asm_807F94B0 = 0;
    D_global_asm_807F94B7 = 0;
}

u8 func_global_asm_8066641C(void) {
    return D_global_asm_807F951D;
}

// Jumptable
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/func_global_asm_80666428.s")

u8 func_global_asm_80666A88(void) {
    return D_global_asm_807F946E;
}

u8 func_global_asm_80666A94(void) {
    return D_global_asm_807F94AE;
}

u8 func_global_asm_80666AA0(void) {
    return D_global_asm_807F94AF;
}

u8 func_global_asm_80666AAC(void) {
    return D_global_asm_807F94B0;
}

u8 func_global_asm_80666AB8(void) {
    return D_global_asm_807F94B7;
}

void func_global_asm_80666AC4(s16 *arg0, s16 *arg1) {
    *arg0 = D_global_asm_807F94A2;
    *arg1 = D_global_asm_807F94A4;
}

u8 func_global_asm_80666AE0(void) {
    return D_global_asm_807F94B1;
}

u8 func_global_asm_80666AEC(void) {
    return D_global_asm_807F94AA;
}

extern f64 D_global_asm_80758EE8;
extern f32 D_global_asm_80758EF0;
extern f64 D_global_asm_80758EF8;
extern f32 D_global_asm_80758F00;
extern s16 D_global_asm_807F9498[];
extern u8 D_global_asm_807F949E[];
extern s16 D_global_asm_807F94A6;
extern s16 D_global_asm_807F94A8;

void func_global_asm_80666AF8(s32 arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4, u8 arg5, u8 arg6) {
    s16 var_v0;
    u8 *new_var;
    f32 temp_f0_2;
    f32 var_f14;

    if (arg4 == 0xFF) {
        arg4 = 0;
    }
    if (arg4 == 0xFE) {
        arg4 = 0;
    }
    new_var = &arg5;
    D_global_asm_807F949E[arg6] = arg4;
    if (arg3 > 0.0f) {
        var_f14 = arg3;
    } else {
        var_f14 = -arg3;
    }
    if (var_f14 < D_global_asm_80758EE8) {
        var_v0 = 0x400;
    } else {
        var_v0 = (func_global_asm_80611BB4(ABS(arg1), var_f14) / D_global_asm_80758EF0) * 2048.0f;
    }
    if ((arg1 >= 0.0) && (arg3 >= 0.0)) {
        var_v0 -= 0x800;
    } else if ((arg1 >= 0.0) && (arg3 < 0.0)) {
        var_v0 = -var_v0;
    } else if ((arg1 < 0.0) && (arg3 >= 0.0)) {
        var_v0 = 0x800 - var_v0;
    }
    if (*new_var != 0) {
        D_global_asm_807F9490[arg6] = var_v0 & 0xFFF;
    }
    D_global_asm_807F94A6 = var_v0 & 0xFFF;
    temp_f0_2 = sqrtf((arg1 * arg1) + (arg3 * arg3));
    if (temp_f0_2 < D_global_asm_80758EF8) {
        var_v0 = 0x400;
    } else {
        var_v0 = (func_global_asm_80611BB4(ABS(arg2), temp_f0_2) / D_global_asm_80758F00) * 2048.0f;
    }
    if (*new_var != 0) {
        D_global_asm_807F9498[arg6] = var_v0;
    }
    D_global_asm_807F94A8 = var_v0;
}

extern f32 D_global_asm_80752F7C[];
extern f32 D_global_asm_80752F98[];
extern f32 D_global_asm_80752FB4[];
extern f32 D_global_asm_80752FD0[];
extern f32 D_global_asm_80752FEC[];
extern f32 D_global_asm_80753008[];
extern f32 D_global_asm_807F9460;
extern s8 D_global_asm_807F9464;

void func_global_asm_80666D88(f32 arg0, f32 arg1, u8 arg2, Actor *arg3, u8 arg4) {
    f32 *var_v0;
    f32 *var_v1;
    f32 var_f0;
    f32 var_f12;
    f32 var_f16;
    f32 var_f2;
    s32 temp2;

    if (arg0 < arg1) {
        if (arg3 != NULL && arg3->interactable & 1) {
            switch (character_change_array[cc_player_index].unk2C0) {
                default:
                    // TODO: Any way to match this without having the statements on the same line?
                    var_v0 = &D_global_asm_80752F98;var_v1 = &D_global_asm_80752F7C;
                    break;
                case 2:
                    var_v0 = &D_global_asm_80753008;
                    var_v1 = &D_global_asm_80752FEC;
                    break;
                case 0:
                    var_v0 = &D_global_asm_80752FD0;
                    var_v1 = &D_global_asm_80752FB4;
                    break;
            }
            var_f0 = var_v0[D_global_asm_807FD584];
            var_f2 = var_v1[D_global_asm_807FD584];
        } else {
            var_f0 = 10.0f;
            var_f2 = 20.0f;
        }
        if (arg4 != 0) {
            var_f0 /= 2;
        }
        if (arg2 == 1) {
            var_f16 = var_f0 * 6.0f;
        } else {
            var_f16 = var_f0;
        }
        if (var_f16 < arg1 - arg0) {
            s32 temp = 1;
            var_f12 = arg2 == 1 ? var_f2 * 6.0f : var_f2;
            if (arg1 - arg0 < var_f12) {
                D_global_asm_807F9464 = temp;
                D_global_asm_807F9460 = arg1 - var_f12;
                if (arg2) {
                    D_global_asm_807F9460 /= 6.0f;
                }
            }
        }
    }
}

s32 func_global_asm_80666F04(f32 arg0, f32 arg1, u8 arg2, u8 arg3) {
    f32 phi_f0;
    s32 phi_v1;

    phi_v1 = 0;
    if (arg3 == 0xFF && arg0 < arg1) {
        phi_f0 = arg2 == 1 ? D_global_asm_80758F08 : 25;
        if ((arg1 - arg0) < phi_f0) {
            D_global_asm_807F946C = 1;
            D_global_asm_807F9468 = arg1 - phi_f0;
            phi_v1 = 1;
            if (arg2) {
                D_global_asm_807F9468 /= 6.0f;
            }
            D_global_asm_807F9468 += 6.0;
        }
    }
    return phi_v1;
}

s32 func_global_asm_80666FC8(f32 arg0, f32 arg1, f32 arg2, u8 arg3) {
    f32 phi_f0;
    s32 phi_v0;
    s32 phi_v1;
    f32 phi_f2;

    phi_f0 = arg3 == 1 ? 60.0 : 10.0;

    if (arg0 <= arg2)
        phi_v0 = TRUE;
    else if ((arg0 - arg2) < phi_f0)
        phi_v0 = TRUE;
    else
        phi_v0 = FALSE;

    if (arg1 <= arg2)
        phi_v1 = TRUE;
    else if ((arg1 - arg2) < phi_f0)
        phi_v1 = TRUE;
    else
        phi_v1 = FALSE;

    if (!(phi_v0 || phi_v1)) {
        return FALSE;
    }
    if (!phi_v1) {
        return FALSE;
    }
    if (!phi_v0) {
        return TRUE;
    }

    if (arg2 < arg0) {
        phi_f0 = arg0 - arg2;
    } else {
        phi_f0 = arg2 - arg0;
    }
    if (arg2 < arg1) {
        phi_f2 = arg1 - arg2;
    } else {
        phi_f2 = arg2 - arg1;
    }

    if (phi_f0 < phi_f2) {
        return FALSE;
    }
    return TRUE;
}

// TODO: What does this return? Fake match?
s32 func_global_asm_80667110(f32 arg0, f32 arg1, f32 *arg2) {
    D_global_asm_807F9484 = 0;
    D_global_asm_807F9510 = 0;
    func_global_asm_80667180(arg0, arg1, arg2, 0);
    D_global_asm_807F94A4 = D_global_asm_807F9498[0];
    D_global_asm_807F94A2 = D_global_asm_807F9490[0];
}

u8 func_global_asm_8066715C(f32 *arg0) {
    *arg0 = D_global_asm_807F9488;
    return D_global_asm_807F9484;
}

u8 func_global_asm_80667174(void) {
    return D_global_asm_807F94B5;
}

extern s8 D_global_asm_807F94B6;

u8 func_global_asm_80667180(f32 arg0, f32 arg1, f32 *arg2, s32 arg3) {
    u8 sp3F;
    f32 sp38;
    f32 sp34;
    s32 var_v1;
    u8 pad;
    u8 temp_v1;
    f32 temp;

    sp38 = *arg2;
    // TODO: These typecasts fix a regalloc, is there a better method?
    sp3F = (s8)(u8)(s8)func_global_asm_806679BC(arg0, arg1, &sp38);
    sp34 = *arg2;
    temp_v1 = (func_global_asm_806672B8(arg0, arg1, &sp34, arg3) * 2) + sp3F;
    pad = 1;
    switch (temp_v1) {
        case 0:
            break;
        case 1:
            *arg2 = sp38;
            break;
        case 2:
            *arg2 = sp34;
            D_global_asm_807F94B6 = pad;
            break;
        case 3:
            temp = *arg2 + 4.0;
            if (func_global_asm_80666FC8(sp38, sp34, temp, 0)) {
                *arg2 = sp34;
                D_global_asm_807F94B6 = pad;
            } else {
                *arg2 = sp38;
            }
            break;
    }
    if (temp_v1 != 0) {
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

#if 1 // NMDRAFT func_global_asm_806672B8
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/func_global_asm_806672B8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
f32 func_global_asm_806608FC(GlobalASMStruct58 *, s32, s32, s32, s32, s32); /* extern */
s32 func_global_asm_80668C30(f32, f32, s16 *, f32, f32); /* extern */
extern f32 D_global_asm_80758F10;

s32 func_global_asm_806672B8(f32 arg0, f32 arg1, f32 *arg2, s32 arg3) {
    f32 spE4;
    f32 spE0;
    f32 spDC;
    f32 spD8;
    f32 spD4;
    f32 spD0;
    f32 spCC;
    f32 spC8;
    f32 spC4;
    f32 spC0;
    f32 spBC;
    f32 spB8;
    s16 spB0;
    s16 spAE;
    s16 spAC;
    s16 spAA;
    s16 spA8;
    s16 spA6;
    s16 spA4;
    s16 spA2;
    s16 spA0;
    u8 sp9F;
    f32 sp8C;
    GlobalASMStruct58 *var_s3_30;
    GlobalASMStruct58_unk0 *temp_v1_43;
    GlobalASMStruct58_unk0 *temp_v1_82;
    f32 temp_f0_181;
    f32 temp_f0_284;
    f32 temp_f0_89;
    f32 temp_f10_120;
    f32 temp_f20_77;
    f32 temp_f22_79;
    f32 temp_f6_107;
    f32 temp_f8_142;
    f32 temp_f8_164;
    f32 var_f12_290;
    f32 var_f2_239;
    f32 var_f30_23;
    s16 temp_t0_85;
    s16 temp_t1_83;
    s32 temp_a3_92;
    s32 temp_f18_106;
    s32 temp_f4_99;
    s32 temp_s0_84;
    u8 temp_v0_80;
    u8 temp_v1_267;

    sp9F = 0;
    var_f30_23 = D_global_asm_80758F10;
    var_s3_30 = D_global_asm_807F93C0;
    sp8C = (f32) ((f64) *arg2 + 4.0);
    if (var_s3_30 != NULL) {
        do {
            temp_v1_43 = var_s3_30->unk0;
            if (((f32) temp_v1_43->unk46 <= arg0) && ((f32) temp_v1_43->unk48 <= arg1) && (arg0 <= (f32) temp_v1_43->unk4A) && (arg1 <= (f32) temp_v1_43->unk4C)) {
                temp_f20_77 = arg0 * 6.0f;
                temp_f22_79 = arg1 * 6.0f;
                temp_v0_80 = func_global_asm_8065F5F0(var_s3_30);
                temp_v1_82 = var_s3_30->unk0;
                temp_t1_83 = var_s3_30->unk2C;
                temp_s0_84 = temp_v0_80 & 0xFF;
                temp_t0_85 = temp_v1_82->unk46;
                temp_f0_89 = (f32) temp_t1_83;
                temp_a3_92 = temp_v0_80 & 0xFF;
                temp_f4_99 = (s32) ((arg0 - (f32) temp_t0_85) / temp_f0_89);
                temp_f18_106 = (s32) ((arg1 - (f32) temp_v1_82->unk48) / temp_f0_89);
                temp_f6_107 = (f32) ((temp_t1_83 * temp_f4_99) + temp_t0_85);
                spD8 = temp_f6_107;
                temp_f10_120 = (f32) ((var_s3_30->unk2C * temp_f18_106) + var_s3_30->unk0->unk48);
                spB8 = temp_f10_120;
                spC8 = func_global_asm_806608FC(var_s3_30, (s32) temp_f6_107, (s32) temp_f10_120, temp_a3_92);
                spBC = spB8;
                temp_f8_142 = (f32) (((temp_f4_99 + 1) * var_s3_30->unk2C) + var_s3_30->unk0->unk46);
                spDC = temp_f8_142;
                spCC = func_global_asm_806608FC(var_s3_30, (s32) temp_f8_142, (s32) spB8, temp_s0_84 & 0xFF);
                spE0 = spD8;
                temp_f8_164 = (f32) (((temp_f18_106 + 1) * var_s3_30->unk2C) + var_s3_30->unk0->unk48);
                spC0 = temp_f8_164;
                spD0 = func_global_asm_806608FC(var_s3_30, (s32) spD8, (s32) temp_f8_164, temp_s0_84 & 0xFF);
                spE4 = spDC;
                spC4 = spC0;
                temp_f0_181 = func_global_asm_806608FC(M2C_BITWISE(GlobalASMStruct58 *, spDC), M2C_BITWISE(s32, spC0), (s32) var_s3_30, (s32) spDC, (s32) spC0, temp_s0_84 & 0xFF);
                spD4 = temp_f0_181;
                spA0 = (s16) (s32) (spD8 * 6.0f);
                spA6 = (s16) (s32) (spC8 * 6.0f);
                spAC = (s16) (s32) (spB8 * 6.0f);
                spA2 = (s16) (s32) (spDC * 6.0f);
                spA8 = (s16) (s32) (spCC * 6.0f);
                spAE = (s16) (s32) (spB8 * 6.0f);
                spA4 = (s16) (s32) (spDC * 6.0f);
                spAA = (s16) (s32) (temp_f0_181 * 6.0f);
                spB0 = (s16) (s32) (spC0 * 6.0f);
                if (func_global_asm_80668C30(spDC, spC0, &spA0, temp_f20_77, temp_f22_79) != 0) {
                    var_f2_239 = func_global_asm_8066785C(&spA0, temp_f20_77, temp_f22_79) / 6.0f;
                } else {
                    spA2 = (s16) (s32) (spE0 * 6.0f);
                    spA8 = (s16) (s32) (spD0 * 6.0f);
                    spAE = (s16) (s32) (spC0 * 6.0f);
                    var_f2_239 = func_global_asm_8066785C(&spA0, temp_f20_77, temp_f22_79) / 6.0f;
                }
                temp_v1_267 = var_s3_30->unk0->unk60;
                if (temp_v1_267 != 0) {
                    if (temp_v1_267 != 1) {
                        if ((temp_v1_267 == 2) || (temp_v1_267 == 3)) {
                            goto block_13;
                        }
                    } else {
                        if (arg3 != 0) {
                            if (M2C_FIELD(arg3, f32 *, 0x80) < var_f2_239) {
                                M2C_FIELD(arg3, s8 *, 0xB0) = -1;
                                M2C_FIELD(arg3, u16 *, 0x6A) = (u16) (M2C_FIELD(arg3, u16 *, 0x6A) | 4);
                                if ((u8) var_s3_30->unk4A & 1) {
                                    D_global_asm_807F94B0 = 1;
                                }
                            }
                            M2C_FIELD(arg3, f32 *, 0xAC) = var_f2_239;
                            M2C_FIELD(arg3, u16 *, 0x6A) = (u16) (M2C_FIELD(arg3, u16 *, 0x6A) | 2);
                        }
                        D_global_asm_807F9484 = 1;
                        D_global_asm_807F9488 = var_f2_239;
                    }
                } else {
block_13:
                    sp9F = 1;
                    if ((temp_v1_267 == 2) || (temp_v1_267 == 3)) {
                        temp_f0_284 = *arg2;
                        if (var_f2_239 < temp_f0_284) {
                            var_f12_290 = temp_f0_284 - var_f2_239;
                        } else {
                            var_f12_290 = -(temp_f0_284 - var_f2_239);
                        }
                        if (var_f12_290 < 6.0f) {
                            switch (temp_v1_267) {  /* irregular */
                            case 2:
                                D_global_asm_807F94AF = 2;
                                break;
                            case 3:
                                D_global_asm_807F94AF = 1;
                                break;
                            }
                        }
                    }
                    if (func_global_asm_80666FC8(var_f30_23, var_f2_239, sp8C, 0U) != 0) {
                        var_f30_23 = var_f2_239;
                    }
                }
            }
            var_s3_30 = var_s3_30->next;
        } while (var_s3_30 != NULL);
    }
    if (sp9F != 0) {
        *arg2 = var_f30_23;
    }
    return (s32) sp9F;
}
#endif

// rodata
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8066785C)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/func_global_asm_8066785C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern f64 D_global_asm_80758F18;
extern f64 D_global_asm_80758F20;
extern f64 D_global_asm_80758F28;
extern f64 D_global_asm_80758F30;

f32 func_global_asm_8066785C(void *arg0, f32 arg1, f32 arg2) {
    f64 temp_f0_31;
    f64 temp_f12_47;
    f64 temp_f16_23;
    f64 temp_f18_17;
    f64 temp_f20_36;
    f64 temp_f22_35;
    f64 temp_f24_38;
    f64 temp_f2_27;
    f64 temp_f2_51;
    s16 temp_a1_9;
    s16 temp_a2_8;
    s16 temp_a3_14;
    s16 temp_t0_19;
    s16 temp_v0_11;
    s16 temp_v1_10;

    temp_a2_8 = M2C_FIELD(arg0, s16 *, 8);
    temp_a1_9 = M2C_FIELD(arg0, s16 *, 6);
    temp_v1_10 = M2C_FIELD(arg0, s16 *, 2);
    temp_v0_11 = M2C_FIELD(arg0, s16 *, 0);
    temp_a3_14 = M2C_FIELD(arg0, s16 *, 0xC);
    temp_f18_17 = (f64) (temp_a1_9 - temp_a2_8);
    temp_t0_19 = M2C_FIELD(arg0, s16 *, 0xE);
    temp_f16_23 = (f64) (temp_v0_11 - temp_v1_10);
    temp_f2_27 = (f64) (temp_a3_14 - M2C_FIELD(arg0, s16 *, 0x10));
    temp_f0_31 = (f64) (temp_a3_14 - temp_t0_19);
    temp_f22_35 = (f64) (temp_a1_9 - M2C_FIELD(arg0, s16 *, 0xA));
    temp_f20_36 = (f64) (temp_v0_11 - M2C_FIELD(arg0, s16 *, 4));
    temp_f24_38 = (temp_f18_17 * temp_f2_27) - (temp_f0_31 * temp_f22_35);
    temp_f12_47 = (temp_f0_31 * temp_f20_36) - (temp_f16_23 * temp_f2_27);
    temp_f2_51 = (temp_f16_23 * temp_f22_35) - (temp_f18_17 * temp_f20_36);
    return (f32) ((D_global_asm_80758F28 * (0.0 - ((((f64) arg1 * temp_f24_38) + (temp_f12_47 * D_global_asm_80758F18) + (temp_f2_51 * (f64) arg2) + -(((f64) temp_t0_19 * temp_f2_51) + ((temp_f24_38 * (f64) temp_v1_10) + (temp_f12_47 * (f64) temp_a2_8)))) / (temp_f12_47 * D_global_asm_80758F20)))) - D_global_asm_80758F30);
}
#endif

/*
extern f64 D_global_asm_80758F18;
extern f64 D_global_asm_80758F20;
extern f64 D_global_asm_80758F28;
extern f64 D_global_asm_80758F30;

f32 func_global_asm_8066785C(void *arg0, f32 arg1, f32 arg2) {
    f64 temp_f0;
    f64 temp_f12;
    f64 temp_f16;
    f64 temp_f18;
    f64 temp_f20;
    f64 temp_f22;
    f64 temp_f24;
    f64 temp_f2;
    f64 temp_f2_2;
    s16 temp_a1;
    s16 temp_a2;
    s16 temp_a3;
    s16 temp_t0;
    s16 temp_v0;
    s16 temp_v1;

    temp_a2 = arg0->unk8;
    temp_a1 = arg0->unk6;
    temp_v1 = arg0->unk2;
    temp_v0 = arg0->unk0;
    temp_a3 = arg0->unkC;
    temp_f18 = temp_a1 - temp_a2;
    temp_t0 = arg0->unkE;
    temp_f16 = temp_v0 - temp_v1;
    temp_f2_2 = temp_a3 - arg0->unk10;
    temp_f0 = temp_a3 - temp_t0;
    temp_f22 = temp_a1 - arg0->unkA;
    temp_f20 = temp_v0 - arg0->unk4;
    temp_f24 = (temp_f18 * temp_f2_2) - (temp_f0 * temp_f22);
    temp_f12 = (temp_f0 * temp_f20) - (temp_f16 * temp_f2_2);
    temp_f2 = (temp_f16 * temp_f22) - (temp_f18 * temp_f20);
    return (D_global_asm_80758F28 * (0.0 - (((arg1 * temp_f24) + (temp_f12 * D_global_asm_80758F18) + (temp_f2 * arg2) + -((temp_t0 * temp_f2) + ((temp_f24 * temp_v1) + (temp_f12 * temp_a2)))) / (temp_f12 * *0x80758F20)))) - D_global_asm_80758F30;
}
*/

#if 1 // NMDRAFT func_global_asm_806679BC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/func_global_asm_806679BC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;                            /* inferred */
} Struct8066893C;                                   /* size = 0x16 */

s32 func_global_asm_80668C30(Struct8066893C *, f32, f32); /* extern */
extern f32 D_global_asm_80758F38;
extern f64 D_global_asm_80758F40;
extern f64 D_global_asm_80758F48;
extern f64 D_global_asm_80758F50;
extern f64 D_global_asm_80758F58;
extern f64 D_global_asm_80758F60;
extern u8 D_global_asm_807F5FC0;
extern u16 D_global_asm_807F9450;
extern u16 D_global_asm_807F9452;
extern u16 D_global_asm_807F9454;
extern u16 D_global_asm_807F9456;
extern s8 D_global_asm_807F94AB;
extern void *D_global_asm_807F94B8;

u8 func_global_asm_806679BC(f32 arg0, f32 arg1, f32 *arg2) {
    FloorTriangle *sp150;
    Struct8066893C *sp14C;
    f32 spCC;
    u8 spCB;
    f32 spC4;
    u8 spBF;
    f32 spAC;
    s32 sp9C;
    s32 sp98;
    Actor *temp_s1_43;
    Struct8066893C *temp_a0_184;
    Struct8066893C *var_s0_203;
    Struct807F9514 *temp_v0_213;
    f32 temp_f0_36;
    f32 temp_f10_180;
    f32 temp_f12_552;
    f32 temp_f20_493;
    f32 temp_f2_72;
    f32 temp_f8_178;
    f32 var_f10_81;
    f32 var_f2_450;
    f32 var_f2_535;
    f32 var_f4_139;
    f32 var_f4_568;
    f32 var_f4_91;
    f32 var_f6_128;
    f64 temp_f0_269;
    f64 temp_f0_288;
    f64 temp_f0_383;
    f64 temp_f0_414;
    f64 temp_f0_443;
    f64 temp_f0_527;
    f64 temp_f12_284;
    f64 temp_f14_261;
    f64 temp_f16_255;
    f64 temp_f18_274;
    f64 temp_f20_273;
    f64 temp_f20_335;
    f64 temp_f22_276;
    f64 temp_f28_229;
    f64 temp_f2_265;
    f64 var_f24_337;
    s16 temp_a0_252;
    s16 temp_a1_249;
    s16 temp_a2_247;
    s16 temp_a3_257;
    s16 temp_v0_248;
    s16 temp_v1_246;
    s32 temp_s3_42;

    spCB = 0;
    spCC = D_global_asm_80758F38;
    temp_f0_36 = *arg2;
    temp_s3_42 = (((s32) arg1 / (s32) D_global_asm_807F9452) * D_global_asm_807F9454) + ((s32) arg0 / (s32) D_global_asm_807F9450);
    temp_s1_43 = M2C_ERROR(/* Read from unset register $a3 */);
    temp_f2_72 = (f32) ((f64) temp_f0_36 + 4.0) * 6.0f;
    if (temp_s3_42 >= D_global_asm_807F9518) {
        return 0U;
    }
    var_f10_81 = (f32) D_global_asm_807F9450;
    if ((s32) D_global_asm_807F9450 < 0) {
        var_f10_81 += 4294967296.0f;
    }
    var_f4_91 = (f32) D_global_asm_807F9454;
    if ((s32) D_global_asm_807F9454 < 0) {
        var_f4_91 += 4294967296.0f;
    }
    if ((var_f4_91 <= (arg0 / var_f10_81)) || ((f64) arg0 < 0.0)) {
        if ((current_map == MAP_CASTLE) && (temp_s1_43 != NULL)) {
            return func_global_asm_80668520(&spCC, temp_f2_72, temp_f0_36, arg2);
        }
        return 0U;
    }
    var_f6_128 = (f32) D_global_asm_807F9452;
    if ((s32) D_global_asm_807F9452 < 0) {
        var_f6_128 += 4294967296.0f;
    }
    var_f4_139 = (f32) D_global_asm_807F9456;
    if ((s32) D_global_asm_807F9456 < 0) {
        var_f4_139 += 4294967296.0f;
    }
    if ((var_f4_139 <= (arg1 / var_f6_128)) || ((f64) arg1 < 0.0)) {
        if ((current_map == MAP_CASTLE) && (temp_s1_43 != NULL)) {
            return func_global_asm_80668520(&spCC, temp_f2_72, temp_f0_36, arg2);
        }
        return 0U;
    }
    spC4 = temp_f2_72;
    spAC = temp_f0_36;
    func_global_asm_806686F4(temp_s3_42);
    temp_f8_178 = arg0 * 6.0f;
    temp_f10_180 = arg1 * 6.0f;
    arg0 = temp_f8_178;
    arg1 = temp_f10_180;
    if ((temp_s1_43 != NULL) && (temp_a0_184 = temp_s1_43->unk150, (temp_a0_184 != NULL)) && (func_global_asm_80668B28(temp_a0_184, (s32) temp_f8_178, (s32) temp_f10_180) != 0) && (func_global_asm_80668C30(temp_s1_43->unk150, arg0, arg1) != 0) && (D_global_asm_807F5FC0 == 0)) {
        var_s0_203 = temp_s1_43->unk150;
        sp150 = var_s0_203 + 0x18;
    } else {
        temp_v0_213 = &D_global_asm_807F9514[temp_s3_42];
        var_s0_203 = (Struct8066893C *) temp_v0_213->unk0;
        sp150 = temp_v0_213->unk4;
    }
    if (var_s0_203 != sp150) {
        temp_f28_229 = D_global_asm_80758F40;
        sp9C = (s32) arg1;
        sp98 = (s32) arg0;
loop_31:
        if ((func_global_asm_80668B28(var_s0_203, sp98, sp9C) != 0) && (func_global_asm_80668C30(var_s0_203, arg0, arg1) != 0) && ((temp_v1_246 = var_s0_203->unk6, temp_a2_247 = var_s0_203->unk8, temp_v0_248 = var_s0_203->unk0, temp_a1_249 = var_s0_203->unk2, temp_a0_252 = var_s0_203->unkC, temp_f16_255 = (f64) (temp_v1_246 - temp_a2_247), temp_a3_257 = var_s0_203->unkE, temp_f14_261 = (f64) (temp_v0_248 - temp_a1_249), temp_f2_265 = (f64) (temp_a0_252 - var_s0_203->unk10), temp_f0_269 = (f64) (temp_a0_252 - temp_a3_257), temp_f20_273 = (f64) (temp_v1_246 - var_s0_203->unkA), temp_f18_274 = (f64) (temp_v0_248 - var_s0_203->unk4), temp_f22_276 = (temp_f16_255 * temp_f2_265) - (temp_f0_269 * temp_f20_273), temp_f12_284 = (temp_f0_269 * temp_f18_274) - (temp_f14_261 * temp_f2_265), temp_f0_288 = (temp_f14_261 * temp_f20_273) - (temp_f16_255 * temp_f18_274), (D_global_asm_80758F48 < (temp_f12_284 * temp_f28_229))) || ((temp_f12_284 * temp_f28_229) < D_global_asm_80758F50))) {
            temp_f20_335 = (temp_f28_229 * (0.0 - ((((f64) arg0 * temp_f22_276) + (temp_f12_284 * D_global_asm_80758F58) + (temp_f0_288 * (f64) arg1) + -(((f64) temp_a3_257 * temp_f0_288) + ((temp_f22_276 * (f64) temp_a1_249) + (temp_f12_284 * (f64) temp_a2_247)))) / (temp_f12_284 * temp_f28_229)))) - D_global_asm_80758F60;
            var_f24_337 = temp_f20_335;
            if (var_s0_203->unk12 & 4) {
                var_f24_337 = temp_f20_335 + (f64) (func_global_asm_8062B840(M2C_FIELD(var_s0_203, s8 *, 0x17)) * 6.0f);
            }
            if ((var_s0_203->unk12 & 0x4000) && (temp_s1_43 != NULL) && (temp_s1_43->interactable & 1)) {
                D_global_asm_807F94B7 = 1;
            }
            if ((var_s0_203->unk12 & 0x80) && ((f64) (*arg2 * 6.0f) < var_f24_337)) {
                D_global_asm_807F94B0 = 1;
            }
            if ((var_s0_203->unk12 & 0x100) && (temp_s1_43 != NULL) && (temp_s1_43->interactable & 1)) {
                temp_f0_383 = (f64) (*arg2 * 6.0f);
                if ((temp_f0_383 < var_f24_337) && ((f32) (var_f24_337 - temp_f0_383) < 600.0f)) {
                    M2C_FIELD(D_global_asm_807F94B8, s32 *, 0x1F0) = (s32) (M2C_FIELD(D_global_asm_807F94B8, s32 *, 0x1F0) | 0x2000);
                }
            }
            if ((var_s0_203->unk12 & 0xA00) && (temp_s1_43 != NULL) && (temp_s1_43->interactable & 1)) {
                temp_f0_414 = (f64) (*arg2 * 6.0f);
                if ((temp_f0_414 < var_f24_337) && ((f32) (var_f24_337 - temp_f0_414) < 800.0f)) {
                    M2C_FIELD(D_global_asm_807F94B8, s32 *, 0x1F0) = (s32) (M2C_FIELD(D_global_asm_807F94B8, s32 *, 0x1F0) | 0x4000);
                }
            }
            if (var_s0_203->unk12 & 0x4850) {
                if (temp_s1_43 != NULL) {
                    temp_f0_443 = (f64) (*arg2 * 6.0f);
                    if (var_f24_337 < temp_f0_443) {
                        var_f2_450 = (f32) (temp_f0_443 - var_f24_337);
                    } else {
                        var_f2_450 = (f32) -(temp_f0_443 - var_f24_337);
                    }
                    if ((var_s0_203->unk12 & 0x10) && (var_f2_450 < 40.0f)) {
                        D_global_asm_807F94AE = 1;
                    }
                    if ((var_s0_203->unk12 & 0x40) && (var_f2_450 < 40.0f)) {
                        D_global_asm_807F94AF = 1;
                    }
                }
                goto block_102;
            }
            if (D_global_asm_807F94BC != 0) {
                func_global_asm_806685E0((Struct806685E0_arg0 *) var_s0_203, (f32) var_f24_337);
            }
            if (!(var_s0_203->unk12 & 1)) {
                temp_f20_493 = (f32) var_f24_337;
                func_global_asm_80666D88(*arg2 * 6.0f, temp_f20_493, 1 & 0xFF, temp_s1_43, 0U);
                func_global_asm_80666F04(*arg2 * 6.0f, temp_f20_493, 1 & 0xFF, var_s0_203->unk14);
                spBF = func_global_asm_80666FC8(spCC, temp_f20_493, spC4, 1 & 0xFF);
                if ((func_global_asm_8066893C(var_s0_203) != 0) && (spBF != 0)) {
                    spCB = 1;
                    spCC = temp_f20_493;
                    sp14C = var_s0_203;
                    D_global_asm_807F94B5 = M2C_FIELD(var_s0_203, u8 *, 0x16) & 0xF;
                    temp_f0_527 = (f64) (*arg2 * 6.0f);
                    if (var_f24_337 < temp_f0_527) {
                        var_f2_535 = (f32) (temp_f0_527 - var_f24_337);
                    } else {
                        var_f2_535 = (f32) -(temp_f0_527 - var_f24_337);
                    }
                    if (var_f2_535 > 30.0f) {
                        temp_f12_552 = (var_f2_535 - 30.0f) / 120.0f;
                        if ((f64) temp_f12_552 > 1.0) {
                            D_global_asm_807F94B5 = 0xF;
                        } else {
                            var_f4_568 = (f32) D_global_asm_807F94B5;
                            if ((s32) D_global_asm_807F94B5 < 0) {
                                var_f4_568 += 4294967296.0f;
                            }
                            D_global_asm_807F94B5 = (u8) (u32) (var_f4_568 + ((f32) (0xF - D_global_asm_807F94B5) * temp_f12_552));
                        }
                    }
                    func_global_asm_806689F0((s32) temp_s1_43, var_s0_203, 1 & 0xFF);
                    if (temp_s1_43 != NULL) {
                        temp_s1_43->unk78 = var_s0_203->unk15;
                        temp_s1_43->unk16D = D_global_asm_807F94B5;
                    }
                    D_global_asm_807F94B1 = var_s0_203->unk15;
                    if (var_s0_203->unk12 & 2) {
                        *arg2 = spCC / 6.0f;
                        if (!(var_s0_203->unk12 & 8)) {
                            D_global_asm_807F94AB = 1;
                        }
                        if (var_s0_203->unk12 & 0x2000) {
                            D_global_asm_807F946E = 1;
                        }
                        if ((temp_s1_43 != NULL) && (var_s0_203->unk12 & 0x1000)) {
                            temp_s1_43->unk64 |= 0x40;
                        }
                        if (temp_s1_43 != NULL) {
                            temp_s1_43->unk150 = (FloorTriangle *) var_s0_203;
                        }
                        return 1U;
                    }
                    goto block_102;
                }
                goto block_102;
            }
            if (temp_s1_43 != NULL) {
                if ((f64) (temp_s1_43->position.f[1] * 6.0f) < var_f24_337) {
                    temp_s1_43->unk6A |= 4;
                    temp_s1_43->unkB0 = (s8) ((s32) M2C_FIELD(var_s0_203, u8 *, 0x16) >> 4);
                    if (temp_s1_43->unkB0 == 0xF) {
                        temp_s1_43->unkB0 = -1;
                    }
                }
                temp_s1_43->unk6A |= 2;
                temp_s1_43->unkAC = (f32) (var_f24_337 / 6.0);
            }
            if (var_s0_203->unk12 & 0x20) {
                func_global_asm_80666D88(*arg2 * 6.0f, (f32) var_f24_337, 1 & 0xFF, temp_s1_43, 1U);
            }
            D_global_asm_807F9484 = 1;
            D_global_asm_807F9488 = (f32) (var_f24_337 / 6.0);
            goto block_102;
        }
block_102:
        var_s0_203 += 0x18;
        if (var_s0_203 == sp150) {
            goto block_103;
        }
        goto loop_31;
    }
block_103:
    if (spCB != 0) {
        *arg2 = spCC / 6.0f;
        if (!(sp14C->unk12 & 8)) {
            D_global_asm_807F94AB = 1;
        }
        if (sp14C->unk12 & 0x2000) {
            D_global_asm_807F946E = 1;
        }
        if ((temp_s1_43 != NULL) && (sp14C->unk12 & 0x1000)) {
            temp_s1_43->unk64 |= 0x40;
        }
    }
    if ((current_map == MAP_CASTLE) && (temp_s1_43 != NULL)) {
        spCB |= func_global_asm_80668520(&spCC, spC4, spAC, arg2);
    }
    if (temp_s1_43 != NULL) {
        temp_s1_43->unk150 = NULL;
    }
    return spCB;
}
#endif

extern f64 D_global_asm_80758F68;

s32 func_global_asm_80668520(f32 *arg0, f32 arg1, f32 arg2, f32 *arg3) {
    f32 var_f12;
    f64 temp_f0;

    // TODO: Can we use any macros here? ABS? MIN? MAX?
    temp_f0 = arg2 * 6.0f;
    if (D_global_asm_80758F68 < temp_f0) {
        var_f12 = temp_f0 - D_global_asm_80758F68;
    } else {
        var_f12 = -(temp_f0 - D_global_asm_80758F68);
    }
    if (var_f12 < 40.0f) {
        D_global_asm_807F94AE = 1;
    }
    if (func_global_asm_80666FC8(*arg0, 684.0f, arg1, 1) != 0) {
        *arg3 = 114.0f;
        return TRUE;
    }
    return FALSE;
}

typedef struct {
    f32 unk0;
    s16 unk4;
    u8 unk6;
    s8 unk7;
} Struct807F94C0;

extern s16 D_global_asm_807F94A8;
extern Struct807F94C0 D_global_asm_807F94C0[];

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s16 unk10;
    s16 unk12;
} Struct806685E0_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    u8 unk14;
} Struct8066893C;

s32 func_global_asm_8066893C(Struct8066893C*);
void func_global_asm_806689F0(s32, Struct8066893C*, s32);

void func_global_asm_806685E0(Struct806685E0_arg0 *arg0, f32 arg1) {
    Struct807F94C0 *var_v0;

    if (D_global_asm_807F9510 != 0xA) {
        D_global_asm_807F94C0[D_global_asm_807F9510].unk0 = arg1 / 6.0f;
        if (func_global_asm_8066893C(arg0) != 0) {
            var_v0 = &D_global_asm_807F94C0[D_global_asm_807F9510];
            var_v0->unk6 = 1;
        } else {
            var_v0 = &D_global_asm_807F94C0[D_global_asm_807F9510];
            var_v0->unk6 = 2;
        }
        if (arg0->unk12 & 1) {
            var_v0->unk6 = var_v0->unk6 | 4;
        }
        if (arg0->unk12 & 0x400) {
            var_v0->unk6 = var_v0->unk6 | 8;
        }
        func_global_asm_806689F0(0, arg0, 0);
        D_global_asm_807F94C0[D_global_asm_807F9510].unk4 = D_global_asm_807F94A8;
        D_global_asm_807F9510++;
    }
}

typedef struct {
    FloorTriangle *unk0;
    FloorTriangle *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct807F9514;

extern Struct807F9514 *D_global_asm_807F9514;
extern s32 D_global_asm_807F9518;
extern u8 D_global_asm_807F951C;

void func_global_asm_806686F4(s32 arg0) {
    s32 sp34;

    if (D_global_asm_807F9514[arg0].unk0 == NULL) {
        sp34 = D_global_asm_807F9514[arg0].unk10;
        if (sp34 != 0) {
            D_global_asm_807F9514[arg0].unk0 = malloc(sp34);
            D_global_asm_807F9514[arg0].unk4 = &D_global_asm_807F9514[arg0].unk0[sp34 / 24U];
            func_global_asm_8060B140(D_global_asm_807F9514[arg0].unkC, D_global_asm_807F9514[arg0].unk0, &sp34, 0, 0, 0, 0);
        }
    }
    D_global_asm_807F9514[arg0].unk8 = object_timer;
}

void func_global_asm_806687E0(void) {
    s32 i;

    if (D_global_asm_807F951C == 0) {
        for (i = 0; i < D_global_asm_807F9518; i++) {
            if (D_global_asm_807F9514[i].unk0 != 0) {
                if ((object_timer - D_global_asm_807F9514[i].unk8) >= 0x15U) {
                    func_global_asm_806688B8(i);
                    free(D_global_asm_807F9514[i].unk0);
                    D_global_asm_807F9514[i].unk0 = NULL;
                    D_global_asm_807F9514[i].unk4 = NULL;
                }
            }
        }
    }
}

void func_global_asm_806688B8(s32 arg0) {
    s32 i;
    FloorTriangle *f1 = D_global_asm_807F9514[arg0].unk0;
    FloorTriangle *f2 = D_global_asm_807F9514[arg0].unk4;

    for (i = 0; i < D_global_asm_807FBB34; i++) {
        Actor *actor = D_global_asm_807FB930[i].unk0;
        FloorTriangle *actorFloor = actor->unk150;
        if (!(actor->object_properties_bitfield & 0x2000)) {
            if (actorFloor >= f1 && f2 >= actorFloor) {
                actor->unk150 = NULL;
            }
        }
    }
}

s32 func_global_asm_8066893C(Struct8066893C *arg0) {
    f32 sp4[7];

    sp4[4] = arg0->unk4 - arg0->unk0;
    sp4[6] = arg0->unk10 - arg0->unkC;
    sp4[1] = arg0->unk2 - arg0->unk0;
    sp4[3] = arg0->unkE - arg0->unkC;
    sp4[0] = (sp4[6] * sp4[1]) - (sp4[4] * sp4[3]);
    if (sp4[0] <= 0.0) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void func_global_asm_806689F0(s32 arg0, Struct8066893C *arg1, s32 arg2) {
    f32 sp30[3][4];
    s32 new_var = (u8) arg2;

    sp30[2][1] = arg1->unk4 - arg1->unk0;
    sp30[2][2] = arg1->unkA - arg1->unk6;
    sp30[2][3] = arg1->unk10 - arg1->unkC;
    sp30[1][2] = arg1->unk2 - arg1->unk0;
    sp30[1][3] = arg1->unk8 - arg1->unk6;
    sp30[2][0] = arg1->unkE - arg1->unkC;
    sp30[0][3] = (sp30[2][2] * sp30[2][0]) - (sp30[2][3] * sp30[1][3]);
    sp30[1][0] = (sp30[2][3] * sp30[1][2]) - (sp30[2][1] * sp30[2][0]);
    sp30[1][1] = (sp30[2][1] * sp30[1][3]) - (sp30[2][2] * sp30[1][2]);
    func_global_asm_80666AF8(arg0, sp30[0][3], sp30[1][0], sp30[1][1], arg1->unk14, new_var, 0);
}

// TODO: Any more cleanup possible?
s32 func_global_asm_80668B28(Struct8066893C *arg0, s32 arg1, s32 arg2) {
    s32 temp_a3;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a1;

    temp_v0 = arg0->unk0;
    temp_v1 = arg0->unk2;
    temp_a3 = arg0->unk4;
    var_a1 = MIN(temp_v0, temp_v1);
    if (var_a1 >= temp_a3) {
        var_a1 = temp_a3;
    }
    if (arg1 < var_a1) {
        return FALSE;
    }
    var_a1 = MAX(temp_v0, temp_v1);
    if (temp_a3 >= var_a1) {
        var_a1 = temp_a3;
    }
    if (var_a1 < arg1) {
        return FALSE;
    }
    temp_v0 = arg0->unkC;
    temp_v1 = arg0->unkE;
    temp_a3 = arg0->unk10;
    var_a1 = MIN(temp_v0, temp_v1);
    if (var_a1 >= temp_a3) {
        var_a1 = temp_a3;
    }
    if (arg2 < var_a1) {
        return FALSE;
    }
    var_a1 = MAX(temp_v0, temp_v1);
    if (temp_a3 >= var_a1) {
        var_a1 = temp_a3;
    }
    if (var_a1 < arg2) {
        return FALSE;
    }
    return TRUE;
}

// TODO: Progress made
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80668C30)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/func_global_asm_80668C30.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80668C30(void *arg0, f32 arg1, f32 arg2) {
    f64 spA0;
    f64 sp98;
    f64 sp90;
    f64 sp88;
    f64 sp38;
    f64 temp_f12_40;
    f64 temp_f22_44;
    f64 temp_f24_47;
    f64 temp_f26_29;
    f64 temp_f28_46;
    f64 temp_f30_37;
    f64 var_f0_58;
    f64 var_f12_45;
    f64 var_f14_33;
    f64 var_f16_48;
    f64 var_f18_35;
    f64 var_f20_66;
    f64 var_f2_60;
    s16 temp_a1_11;
    s16 temp_a2_14;
    s16 temp_a3_17;
    s16 temp_t0_24;
    s16 temp_t1_27;
    s16 temp_v0_12;
    s32 var_a0_137;
    s32 var_t2_36;
    s32 var_t3_132;
    s32 var_v1_32;

    temp_a1_11 = M2C_FIELD(arg0, s16 *, 2);
    temp_v0_12 = M2C_FIELD(arg0, s16 *, 4);
    temp_a2_14 = M2C_FIELD(arg0, s16 *, 0x10);
    temp_a3_17 = M2C_FIELD(arg0, s16 *, 0xE);
    temp_t0_24 = M2C_FIELD(arg0, s16 *, 0);
    temp_t1_27 = M2C_FIELD(arg0, s16 *, 0xC);
    temp_f26_29 = (f64) arg1;
    var_v1_32 = 0;
    var_f14_33 = sp98;
    var_f18_35 = sp88;
    var_t2_36 = 0;
    temp_f30_37 = (f64) temp_t0_24;
    temp_f12_40 = (f64) temp_t1_27;
    sp38 = temp_f12_40;
    temp_f22_44 = (temp_f30_37 + ((f64) (temp_v0_12 + temp_a1_11) * 0.5)) * 0.5;
    var_f12_45 = spA0;
    temp_f28_46 = (f64) arg2;
    temp_f24_47 = (temp_f12_40 + ((f64) (temp_a2_14 + temp_a3_17) * 0.5)) * 0.5;
    var_f16_48 = sp90;
    do {
        switch (var_t2_36) {                        /* irregular */
        default:
            var_f0_58 = (temp_f26_29 - var_f16_48) * var_f14_33;
            var_f2_60 = (temp_f28_46 - var_f18_35) * var_f12_45;
            var_f20_66 = ((temp_f22_44 - var_f16_48) * var_f14_33) - ((temp_f24_47 - var_f18_35) * var_f12_45);
            break;
        case 0:
            var_f18_35 = sp38;
            var_f16_48 = temp_f30_37;
            var_f14_33 = (f64) (temp_a3_17 - temp_t1_27);
            var_f12_45 = (f64) (temp_a1_11 - temp_t0_24);
            var_f0_58 = (temp_f26_29 - temp_f30_37) * var_f14_33;
            var_f2_60 = (temp_f28_46 - var_f18_35) * var_f12_45;
            var_f20_66 = ((temp_f22_44 - temp_f30_37) * var_f14_33) - ((temp_f24_47 - var_f18_35) * var_f12_45);
            break;
        case 1:
            var_f18_35 = sp38;
            var_f16_48 = temp_f30_37;
            var_f14_33 = (f64) (temp_a2_14 - temp_t1_27);
            var_f12_45 = (f64) (temp_v0_12 - temp_t0_24);
            var_f0_58 = (temp_f26_29 - temp_f30_37) * var_f14_33;
            var_f2_60 = (temp_f28_46 - var_f18_35) * var_f12_45;
            var_f20_66 = ((temp_f22_44 - temp_f30_37) * var_f14_33) - ((temp_f24_47 - var_f18_35) * var_f12_45);
            break;
        case 2:
            var_f16_48 = (f64) temp_a1_11;
            var_f18_35 = (f64) temp_a3_17;
            var_f12_45 = (f64) (temp_v0_12 - temp_a1_11);
            var_f14_33 = (f64) (temp_a2_14 - temp_a3_17);
            var_f0_58 = (temp_f26_29 - var_f16_48) * var_f14_33;
            var_f2_60 = (temp_f28_46 - var_f18_35) * var_f12_45;
            var_f20_66 = ((temp_f22_44 - var_f16_48) * var_f14_33) - ((temp_f24_47 - var_f18_35) * var_f12_45);
            break;
        }
        var_t2_36 += 1;
        var_t3_132 = -1;
        if (var_f2_60 <= var_f0_58) {
            var_t3_132 = 1;
        }
        var_a0_137 = -1;
        if (var_f20_66 >= 0.0) {
            var_a0_137 = 1;
        }
        if (var_a0_137 != var_t3_132) {
            var_v1_32 = 1;
        }
    } while (var_t2_36 != 3);
    sp88 = var_f18_35;
    sp90 = var_f16_48;
    sp98 = var_f14_33;
    spA0 = var_f12_45;
    return (var_v1_32 == 0) & 0xFF;
}
#endif

/*
u8 func_global_asm_80668C30(Struct8066893C *arg0, f32 arg1, f32 arg2) {
    f64 temp_f22;
    f64 temp_f24;
    f64 var_f0;
    f64 var_f12;
    f64 var_f14;
    f64 var_f16;
    f64 var_f18;
    f64 var_f20;
    f64 var_f2;
    s32 var_a0;
    s32 i;
    s32 var_t3;
    s32 var_v1;

    var_v1 = FALSE;
    temp_f22 = (arg0->unk0 + ((arg0->unk4 + arg0->unk2) * 0.5)) * 0.5;
    temp_f24 = (arg0->unkC + ((arg0->unk10 + arg0->unkE) * 0.5)) * 0.5;
    for (i = 0; i < 3; i++) {
        switch (i) {
            default:
                var_f0 = (arg1 - var_f16) * var_f14;
                var_f2 = (arg2 - var_f18) * var_f12;
                var_f20 = ((temp_f22 - var_f16) * var_f14) - ((temp_f24 - var_f18) * var_f12);
                break;
            case 0:
                var_f18 = arg0->unkC;
                var_f16 = arg0->unk0;
                var_f14 = arg0->unkE - arg0->unkC;
                var_f12 = arg0->unk2 - arg0->unk0;
                var_f0 = (arg1 - arg0->unk0) * var_f14;
                var_f2 = (arg2 - var_f18) * var_f12;
                var_f20 = ((temp_f22 - arg0->unk0) * var_f14) - ((temp_f24 - var_f18) * var_f12);
                break;
            case 1:
                var_f18 = arg0->unkC;
                var_f16 = arg0->unk0;
                var_f14 = arg0->unk10 - arg0->unkC;
                var_f12 = arg0->unk4 - arg0->unk0;
                var_f0 = (arg1 - arg0->unk0) * var_f14;
                var_f2 = (arg2 - var_f18) * var_f12;
                var_f20 = ((temp_f22 - arg0->unk0) * var_f14) - ((temp_f24 - var_f18) * var_f12);
                break;
            case 2:
                var_f16 = arg0->unk2;
                var_f18 = arg0->unkE;
                var_f12 = arg0->unk4 - arg0->unk2;
                var_f14 = arg0->unk10 - arg0->unkE;
                var_f0 = (arg1 - var_f16) * var_f14;
                var_f2 = (arg2 - var_f18) * var_f12;
                var_f20 = ((temp_f22 - var_f16) * var_f14) - ((temp_f24 - var_f18) * var_f12);
                break;
        }
        if (var_f2 <= var_f0) {
            var_t3 = 1;
        } else {
            var_t3 = -1;
        }
        if (var_f20 >= 0.0) {
            var_a0 = 1;
        } else {
            var_a0 = -1;
        }
        if (var_a0 != var_t3) {
            var_v1 = TRUE;
        }
    }
    return (var_v1 == 0);
}
*/

#if 1 // NMDRAFT func_global_asm_80668E9C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/func_global_asm_80668E9C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80669E04(GlobalASMStruct80 *, f32, f32); /* extern */
extern f32 D_global_asm_80758F70;
extern f64 D_global_asm_80758F80;
extern f64 D_global_asm_80758F88;
extern f64 D_global_asm_80758F90;
extern f64 D_global_asm_80758F98;
extern f64 D_global_asm_80758FA0;
extern f64 D_global_asm_80758FA8;
extern f64 D_global_asm_80758FB0;
extern f64 D_global_asm_80758FB8;
extern f64 D_global_asm_80758FC0;
extern f64 D_global_asm_80758FC8;
extern f64 D_global_asm_80758FD0;
extern f64 D_global_asm_80758FD8;
extern u8 D_global_asm_807F946D;
extern s8 D_global_asm_807F94AC;

u8 func_global_asm_80668E9C(void *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 *arg5) {
    s32 sp128;
    GlobalASMStruct80 *sp124;
    f64 sp100;
    f32 spA4;
    u8 spA3;
    s16 sp9A;
    Prop_sub48 *sp90;
    s32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f64 sp70;
    f32 sp68;
    Mtx *temp_f14_171;
    Prop_unk48 *var_s0_148;
    f32 temp_f18_176;
    f32 temp_f22_183;
    f32 temp_f22_268;
    f32 temp_f22_369;
    f64 temp_f0_188;
    f64 temp_f12_181;
    f64 temp_f16_185;
    f64 temp_f20_206;
    f64 temp_f24_191;
    f64 temp_f24_240;
    f64 temp_f26_194;
    f64 temp_f2_198;
    f64 temp_f30_202;
    f64 var_f0_210;
    f64 var_f2_225;
    s16 temp_v0_19;
    s32 temp_v0_149;
    u8 temp_v0_428;
    void *temp_v0_112;
    void *temp_v1_113;
    void *temp_v1_416;

    spA3 = 0;
    spA4 = D_global_asm_80758F70;
    temp_v0_19 = func_global_asm_80659470(arg1);
    sp9A = temp_v0_19;
    if (temp_v0_19 == -1) {
        return 0U;
    }
    sp90 = &D_global_asm_807F6000[temp_v0_19].unk48;
    if ((arg0 != NULL) && (D_global_asm_807F6000[temp_v0_19].unk70 != NULL) && (D_global_asm_807F946D != 0)) {
        func_global_asm_806696A0((Actor *) arg0, sp9A, (Struct806696A0 *) D_global_asm_807F6000[sp9A].unk70);
    }
    if (!(sp90->unk24 & 4)) {
        return 0U;
    }
    if (func_global_asm_80669BE8((GlobalASMStruct80 *) &sp90->unkC, arg2, arg3) == 0) {
        return 0U;
    }
    if ((D_global_asm_807F94B3 != 0) && !(sp90->unk24 & 2)) {
        return 0U;
    }
    sp8C = sp9A * 0x90;
    if ((arg0 != NULL) && (M2C_FIELD(arg0, u16 *, 0x5C) & 1) && (func_global_asm_806D0964(D_global_asm_807F6000[sp9A].unk24->unk0, M2C_FIELD(M2C_FIELD(arg0, void **, 0x174), u8 *, 0x1A4)) != 0)) {
        return 0U;
    }
    temp_v0_112 = D_global_asm_807F6000 + sp8C;
    temp_v1_113 = M2C_FIELD(temp_v0_112, void **, 0x7C);
    if ((temp_v1_113 != NULL) && (M2C_FIELD(temp_v1_113, u8 *, 0x71) == 0)) {
        return 0U;
    }
    if (!(sp90->unk24 & 1)) {
        func_global_asm_80634908((s32) sp9A, M2C_FIELD(temp_v0_112, void **, 0x24), M2C_FIELD(temp_v0_112, f32 *, 0), M2C_FIELD(temp_v0_112, f32 *, 4), M2C_FIELD(temp_v0_112, f32 *, 8), M2C_FIELD(temp_v0_112, f32 *, 0x10), M2C_FIELD(temp_v0_112, f32 *, 0x14), M2C_FIELD(temp_v0_112, f32 *, 0x18), M2C_FIELD(temp_v0_112, f32 *, 0xC));
    } else {
        sp90->unk8 = (s32) object_timer;
    }
    var_s0_148 = sp90->unk0;
    temp_v0_149 = sp90->unk4;
    if (var_s0_148 != temp_v0_149) {
        sp128 = temp_v0_149;
        do {
            if ((func_global_asm_80669CB4((GlobalASMStruct80 *) var_s0_148, arg2, arg3) != 0) && (func_global_asm_80669E04((GlobalASMStruct80 *) var_s0_148, arg2, arg3) != 0) && (func_global_asm_80669650(var_s0_148->unk27, sp90->unk25) != 0) && ((temp_f14_171 = var_s0_148->unk0, sp88 = var_s0_148->unk4, temp_f18_176 = var_s0_148->unkC, sp84 = var_s0_148->unk10, temp_f12_181 = (f64) (M2C_BITWISE(f32, temp_f14_171) - sp88), temp_f22_183 = var_s0_148->unk18, sp80 = var_s0_148->unk1C, temp_f16_185 = (f64) (temp_f18_176 - sp84), temp_f0_188 = (f64) (temp_f22_183 - sp80), temp_f24_191 = (f64) (M2C_BITWISE(f32, temp_f14_171) - var_s0_148->unk8), temp_f26_194 = (f64) (temp_f18_176 - var_s0_148->unk14), sp68 = sp88, temp_f2_198 = (f64) (temp_f22_183 - var_s0_148->unk20), temp_f30_202 = (temp_f16_185 * temp_f2_198) - (temp_f0_188 * temp_f26_194), temp_f20_206 = (temp_f0_188 * temp_f24_191) - (temp_f12_181 * temp_f2_198), var_f0_210 = (temp_f12_181 * temp_f26_194) - (temp_f16_185 * temp_f24_191), var_f2_225 = -(((f64) sp80 * var_f0_210) + ((temp_f30_202 * (f64) sp68) + (temp_f20_206 * (f64) sp84))), (D_global_asm_80758F80 < (temp_f20_206 * D_global_asm_80758F88))) || ((temp_f20_206 * D_global_asm_80758F90) < D_global_asm_80758F98))) {
                temp_f24_240 = D_global_asm_80758FA0;
                if (arg0 != NULL) {
                    sp70 = var_f0_210;
                    sp100 = var_f2_225;
                    temp_f22_268 = (f32) ((temp_f24_240 * (0.0 - ((((f64) arg2 * temp_f30_202) + (temp_f20_206 * D_global_asm_80758FA8) + (var_f0_210 * (f64) arg3) + var_f2_225) / (temp_f20_206 * temp_f24_240)))) - D_global_asm_80758FB0);
                    func_global_asm_80666D88(arg4, temp_f22_268, 0U, (Actor *) arg0, 0U);
                    if ((func_global_asm_80666F04(arg4, temp_f22_268, 0U, var_s0_148->unk24) != 0) && (D_global_asm_807F946D != 0)) {
                        sp70 = var_f0_210;
                        sp100 = var_f2_225;
                        func_global_asm_806699C4((Struct806699C4 *) arg0, sp9A, -1, 0U, arg2, temp_f22_268, arg3);
                        M2C_FIELD(arg0, u8 *, 0x110) = 2U;
                    }
                }
                if (D_global_asm_807F94BC != 0) {
                    sp70 = var_f0_210;
                    sp100 = var_f2_225;
                    func_global_asm_80669588((s32) var_s0_148, (f32) ((temp_f24_240 * (0.0 - ((((f64) arg2 * temp_f30_202) + (temp_f20_206 * D_global_asm_80758FB8) + (var_f0_210 * (f64) arg3) + var_f2_225) / (temp_f20_206 * temp_f24_240)))) - D_global_asm_80758FC0));
                }
                sp70 = var_f0_210;
                sp100 = var_f2_225;
                if (func_global_asm_80669930((f32 (*)[4]) var_s0_148) != 0) {
                    temp_f22_369 = (f32) ((D_global_asm_80758FC8 * (0.0 - ((((f64) arg2 * temp_f30_202) + (temp_f20_206 * D_global_asm_80758FD0) + (var_f0_210 * (f64) arg3) + var_f2_225) / (temp_f20_206 * D_global_asm_80758FC8)))) - D_global_asm_80758FD8);
                    if (func_global_asm_80666FC8(spA4, temp_f22_369, (f32) ((f64) arg4 + 4.0), 0U) != 0) {
                        sp124 = (GlobalASMStruct80 *) var_s0_148;
                        spA3 = 1;
                        spA4 = temp_f22_369;
                    }
                }
            }
            var_s0_148 += 0x28;
        } while (var_s0_148 != sp128);
    }
    if ((spA3 != 0) && (func_global_asm_80666FC8(*arg5, spA4, (f32) ((f64) arg4 + 4.0), 0U) != 0)) {
        *arg5 = spA4;
        func_global_asm_80669830((s32) arg0, (Struct80669830 *) sp124, 1U);
        temp_v1_416 = M2C_FIELD((D_global_asm_807F6000 + sp8C), void **, 0x7C);
        if ((temp_v1_416 != NULL) && (M2C_FIELD(temp_v1_416, u8 *, 0x4F) != 0)) {
            D_global_asm_807F94AC = 1;
        }
        if (arg0 != NULL) {
            temp_v0_428 = M2C_FIELD(arg0, u8 *, 0x110);
            if ((temp_v0_428 != 2) && (temp_v0_428 != 3)) {
                func_global_asm_806699C4((Struct806699C4 *) arg0, sp9A, M2C_FIELD(sp124, s8 *, 0x26), M2C_FIELD(sp124, u8 *, 0x27), arg2, spA4, arg3);
            }
            M2C_FIELD(arg0, u8 *, 0x78) = (u8) M2C_FIELD(sp124, u8 *, 0x25);
        }
        D_global_asm_807F94B1 = M2C_FIELD(sp124, u8 *, 0x25);
    }
    return spA3;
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
    u8 unk24;
} Struct80669830;

void func_global_asm_80669830(s32 arg0, Struct80669830 *arg1, u8 arg2);

void func_global_asm_80669588(s32 arg0, f32 arg1) {
    if (D_global_asm_807F9510 != 0xA) {
        D_global_asm_807F94C0[D_global_asm_807F9510].unk0 = arg1;
        if (func_global_asm_80669930(arg0) != 0) {
            D_global_asm_807F94C0[D_global_asm_807F9510].unk6 = 1;
        } else {
            D_global_asm_807F94C0[D_global_asm_807F9510].unk6 = 2;
        }
        func_global_asm_80669830(0, arg0, 0);
        D_global_asm_807F94C0[D_global_asm_807F9510].unk4 = D_global_asm_807F94A8;
        D_global_asm_807F9510++;
    }
}

s32 func_global_asm_80669650(u8 arg0, u8 *arg1) {
    u8 i;
    for (i = 0; i < 2; i++) {
        if (arg1[i] != 0xFF && arg0 == arg1[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

typedef struct {
    u8 unk0[0x100 - 0x0];
    f32 unk100;
    f32 unk104;
    f32 unk108;
    s16 unk10C;
    s8 unk10E;
    s8 unk10F;
} Struct806699C4;

void func_global_asm_806699C4(Struct806699C4 *arg0, s16 arg1, s8 arg2, u8 arg3, f32 arg4, f32 arg5, f32 arg6);

typedef struct {
    f32 unk0; // X Position
    f32 unk4; // Y Position
    f32 unk8; // Z Position
    void *next;
} Struct806696A0;

void func_global_asm_806696A0(Actor *arg0, s16 arg1, Struct806696A0 *arg2) {
    u8 var_s2;

    var_s2 = 0;
    while (arg2 != NULL) {
        f64 d;
        f32 dx = (arg2->unk0 - arg0->x_position);
        f32 dy;
        f32 dz = (arg2->unk8 - arg0->z_position);
        dx *= dx;
        dz *= dz;
        d = sqrtf(dx + dz);
        dy = (arg2->unk4 - arg0->y_position);
        if (d < 5.0) {
            if (dy > 0.0f && dy < 25.0) {
                func_global_asm_806699C4(arg0, arg1, -1, 0, arg2->unk0, arg2->unk4, arg2->unk8);
                arg0->locked_to_pad = 3;
                arg0->unk12F = var_s2;
                D_global_asm_807F946C = 1;
                D_global_asm_807F9468 = arg2->unk4 - 10.0f;
            }
        }
        arg2 = arg2->next;
        var_s2++;
    }
}

void func_global_asm_80669830(s32 arg0, Struct80669830 *arg1, u8 arg2) {
    f32 sp30[3][4];

    sp30[2][1] = arg1->unk8 - arg1->unk0;
    sp30[2][2] = arg1->unk14 - arg1->unkC;
    sp30[2][3] = arg1->unk20 - arg1->unk18;
    sp30[1][2] = arg1->unk4 - arg1->unk0;
    sp30[1][3] = arg1->unk10 - arg1->unkC;
    sp30[2][0] = arg1->unk1C - arg1->unk18;
    sp30[0][3] = (sp30[2][2] * sp30[2][0]) - (sp30[2][3] * sp30[1][3]);
    sp30[1][0] = (sp30[2][3] * sp30[1][2]) - (sp30[2][1] * sp30[2][0]);
    sp30[1][1] = (sp30[2][1] * sp30[1][3]) - (sp30[2][2] * sp30[1][2]);
    func_global_asm_80666AF8(arg0, sp30[0][3], sp30[1][0], sp30[1][1], arg1->unk24, arg2, 1);
}

s32 func_global_asm_80669930(f32 arg0[4][4]) {
    f32 sp4[7];

    sp4[4] = arg0[0][2] - arg0[0][0];
    sp4[6] = arg0[2][0] - arg0[1][2];
    sp4[1] = arg0[0][1] - arg0[0][0];
    sp4[3] = arg0[1][3] - arg0[1][2];
    sp4[0] = (sp4[6] * sp4[1]) - (sp4[4] * sp4[3]);
    if (sp4[0] <= 0.0) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void func_global_asm_8062FF10(f32 (*)[4], void *);
extern f32 D_global_asm_80758FE0;

void func_global_asm_806699C4(Struct806699C4 *arg0, s16 arg1, s8 arg2, u8 arg3, f32 x, f32 y, f32 z) {
    u8 pad[0x28];
    f32 spB0[4][4];
    f32 sp70[4][4];
    f32 sp30[4][4];

    arg0->unk10C = D_global_asm_807F6000[arg1].unk88;
    arg0->unk10E = arg3;
    arg0->unk10F = arg2;
    func_global_asm_8066C610(arg1, arg2, &spB0);
    func_global_asm_8062FF10(&sp30[0], &spB0);
    guMtxXFMF(sp30, x, y, z, &arg0->unk100, &arg0->unk104, &arg0->unk108);
}

void func_global_asm_80669A6C(Actor *arg0) {
    s32 pad;
    s32 pad2;
    s32 pad3;
    s32 pad4;
    s32 pad5;
    s32 pad6;
    s32 pad7;
    s32 pad8;
    s32 pad9;
    s32 padA;
    f32 sp90[4][4];
    f32 sp50[4][4];
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    s16 sp42;
    Prop_ScriptData *temp_v1;

    sp42 = func_global_asm_80659470(arg0->unk10C);
    if (sp42 != -1) {
        func_global_asm_8066C610(sp42, arg0->unk10F, sp90);
        temp_v1 = D_global_asm_807F6000[sp42].unk7C;
        if (temp_v1 != NULL) {
            if (arg0->unkFC == 0) {
                arg0->y_rotation += ((temp_v1->unk34 * D_global_asm_80758FE0) / 360.0f);
                if (arg0->y_rotation >= 0x1000) {
                    arg0->y_rotation -= 0x1000;
                }
                if (arg0->y_rotation < 0) {
                    arg0->y_rotation += 0xFFF;
                }
            }
            arg0->unk100 += D_global_asm_807F6000[sp42].unk7C->unk8;
            arg0->unk108 += D_global_asm_807F6000[sp42].unk7C->unkC;
        }
        guMtxXFMF(sp90, arg0->unk100, arg0->unk104, arg0->unk108, &sp4C, &sp48, &sp44);
        arg0->unk94 = sp4C;
        arg0->unk98 = sp44;
        if (arg0->unkFC == 0) {
            arg0->x_position = sp4C;
            arg0->z_position = sp44;
        }
    }
}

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
} GlobalASMStruct80;

int func_global_asm_80669BE8(GlobalASMStruct80 *arg0, f32 arg1, f32 arg2) {
    if (arg1 < arg0->unk0) {
        return FALSE;
    }
    if (arg2 < arg0->unk8) {
        return FALSE;
    }
    if (arg0->unkC < arg1) {
        return FALSE;
    }
    if (arg0->unk14 < arg2) {
        return FALSE;
    }
    return TRUE;
}

int func_global_asm_80669C6C(GlobalASMStruct80 *arg0, f32 arg1) {
    if (arg1 < arg0->unk4) {
        return FALSE;
    }
    if (arg0->unk10 < arg1) {
        return FALSE;
    }
    return TRUE;
}

s32 func_global_asm_80669CB4(GlobalASMStruct80 *arg0, f32 arg1, f32 arg2) {
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f2;
    f32 var_f14;

    temp_f0 = arg0->unk0;
    temp_f2 = arg0->unk4;
    temp_f12 = arg0->unk8;
    var_f14 = MIN(temp_f0, temp_f2);
    if (!(var_f14 < temp_f12)) {
        var_f14 = temp_f12;
    }
    if (arg1 < var_f14) {
        return FALSE;
    }
    var_f14 = MAX(temp_f0, temp_f2);
    if (!(temp_f12 < var_f14)) {
        var_f14 = temp_f12;
    }
    if (var_f14 < arg1) {
        return FALSE;
    }
    temp_f0 = arg0->unk18;
    temp_f2 = arg0->unk1C;
    temp_f12 = arg0->unk20;
    var_f14 = MIN(temp_f0, temp_f2);
    if (!(var_f14 < temp_f12)) {
        var_f14 = temp_f12;
    }
    if (arg2 < var_f14) {
        return FALSE;
    }
    var_f14 = MAX(temp_f0, temp_f2);
    if (!(temp_f12 < var_f14)) {
        var_f14 = temp_f12;
    }
    if (var_f14 < arg2) {
        return FALSE;
    }
    return TRUE;
}

// Close, fiddly
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80669E04)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/func_global_asm_80669E04.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80669E04(void *arg0, f32 arg1, f32 arg2) {
    f64 spA0;
    f64 sp98;
    f64 sp90;
    f64 sp88;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp44;
    f64 sp38;
    f32 temp_f16_12;
    f32 temp_f18_11;
    f32 temp_f20_14;
    f64 temp_f14_38;
    f64 temp_f22_39;
    f64 temp_f24_44;
    f64 temp_f26_54;
    f64 temp_f28_53;
    f64 temp_f30_32;
    f64 var_f0_64;
    f64 var_f12_45;
    f64 var_f14_43;
    f64 var_f16_46;
    f64 var_f18_47;
    f64 var_f20_72;
    f64 var_f2_66;
    s32 var_a0_145;
    s32 var_a1_140;
    s32 var_v0_49;
    s32 var_v1_25;

    temp_f18_11 = M2C_FIELD(arg0, f32 *, 4);
    temp_f16_12 = M2C_FIELD(arg0, f32 *, 8);
    temp_f20_14 = M2C_FIELD(arg0, f32 *, 0x20);
    sp58 = M2C_FIELD(arg0, f32 *, 0x1C);
    var_v1_25 = 0;
    sp54 = M2C_FIELD(arg0, f32 *, 0);
    sp60 = temp_f18_11;
    temp_f30_32 = (f64) sp54;
    sp44 = M2C_FIELD(arg0, f32 *, 0x18);
    sp64 = temp_f16_12;
    temp_f14_38 = (f64) sp44;
    temp_f22_39 = (temp_f30_32 + ((f64) (temp_f16_12 + temp_f18_11) * 0.5)) * 0.5;
    sp38 = temp_f14_38;
    var_f14_43 = sp98;
    temp_f24_44 = (temp_f14_38 + ((f64) (temp_f20_14 + sp58) * 0.5)) * 0.5;
    var_f12_45 = spA0;
    var_f16_46 = sp90;
    var_f18_47 = sp88;
    var_v0_49 = 0;
    sp5C = temp_f20_14;
    temp_f28_53 = (f64) arg2;
    temp_f26_54 = (f64) arg1;
    do {
        switch (var_v0_49) {                        /* irregular */
        default:
            var_f0_64 = (temp_f26_54 - var_f16_46) * var_f14_43;
            var_f2_66 = (temp_f28_53 - var_f18_47) * var_f12_45;
            var_f20_72 = ((temp_f22_39 - var_f16_46) * var_f14_43) - ((temp_f24_44 - var_f18_47) * var_f12_45);
            break;
        case 0:
            var_f18_47 = sp38;
            var_f16_46 = temp_f30_32;
            var_f12_45 = (f64) (sp60 - sp54);
            var_f14_43 = (f64) (sp58 - sp44);
            var_f0_64 = (temp_f26_54 - temp_f30_32) * var_f14_43;
            var_f2_66 = (temp_f28_53 - var_f18_47) * var_f12_45;
            var_f20_72 = ((temp_f22_39 - temp_f30_32) * var_f14_43) - ((temp_f24_44 - var_f18_47) * var_f12_45);
            break;
        case 1:
            var_f18_47 = sp38;
            var_f16_46 = temp_f30_32;
            var_f12_45 = (f64) (sp64 - sp54);
            var_f14_43 = (f64) (sp5C - sp44);
            var_f0_64 = (temp_f26_54 - temp_f30_32) * var_f14_43;
            var_f2_66 = (temp_f28_53 - var_f18_47) * var_f12_45;
            var_f20_72 = ((temp_f22_39 - temp_f30_32) * var_f14_43) - ((temp_f24_44 - var_f18_47) * var_f12_45);
            break;
        case 2:
            var_f16_46 = (f64) sp60;
            var_f12_45 = (f64) (sp64 - sp60);
            var_f14_43 = (f64) (sp5C - sp58);
            var_f18_47 = (f64) sp58;
            var_f0_64 = (temp_f26_54 - var_f16_46) * var_f14_43;
            var_f2_66 = (temp_f28_53 - var_f18_47) * var_f12_45;
            var_f20_72 = ((temp_f22_39 - var_f16_46) * var_f14_43) - ((temp_f24_44 - var_f18_47) * var_f12_45);
            break;
        }
        var_v0_49 += 1;
        var_a1_140 = -1;
        if (var_f2_66 <= var_f0_64) {
            var_a1_140 = 1;
        }
        var_a0_145 = -1;
        if (var_f20_72 >= 0.0) {
            var_a0_145 = 1;
        }
        if (var_a0_145 != var_a1_140) {
            var_v1_25 = 1;
        }
    } while (var_v0_49 != 3);
    sp88 = var_f18_47;
    sp90 = var_f16_46;
    sp98 = var_f14_43;
    spA0 = var_f12_45;
    return (var_v1_25 == 0) & 0xFF;
}
#endif

typedef struct Struct80669E04 {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} Struct80669E04;

/*
u8 func_global_asm_80669E04(Struct80669E04 *arg0, f32 arg1, f32 arg2) {
    f64 temp_f22;
    f64 temp_f24;
    f32 sp58;
    s32 sp54;
    f64 var_f0;
    f64 var_f12;
    f64 var_f14;
    f64 var_f16;
    f64 var_f18;
    f64 var_f20;
    f64 var_f2;
    s32 var_a0;
    s32 var_a1;
    s32 i;
    u8 var_v1;

    var_v1 = FALSE;
    sp58 = arg0->unk1C;
    temp_f22 = arg0->unk8 + arg0->unk4;
    temp_f24 = arg0->unk20 + sp58;
    temp_f22 *= 0.5;
    temp_f24 *= 0.5;
    temp_f22 += arg0->unk0;
    temp_f22 *= 0.5;
    temp_f24 += arg0->unk18;
    temp_f24 *= 0.5;
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            var_f18 = arg0->unk18;
            var_f16 = arg0->unk0;
            var_f12 = arg0->unk4 - arg0->unk0;
            var_f14 = arg0->unk1C - arg0->unk18;
            break;
        case 1:
            var_f18 = arg0->unk18;
            var_f16 = arg0->unk0;
            var_f12 = arg0->unk8 - arg0->unk0;
            var_f14 = arg0->unk20 - arg0->unk18;
            break;
        case 2:
            var_f16 = arg0->unk4;
            var_f12 = arg0->unk8 - arg0->unk4;
            var_f14 = arg0->unk20 - arg0->unk1C;
            var_f18 = arg0->unk1C;
            break;
        }
        var_f0 = (arg1 - var_f16) * var_f14;
        var_f2 = (arg2 - var_f18) * var_f12;
        var_f20 = ((temp_f22 - var_f16) * var_f14) - ((temp_f24 - var_f18) * var_f12);
        var_a1 = var_f2 <= var_f0 ? 1 : -1;
        var_a0 = var_f20 >= 0.0 ? 1 : -1;
        if (var_a0 != var_a1) {
            var_v1 = TRUE;
        }
    };
    return !var_v1;
}
*/

#if 1 // NMDRAFT func_global_asm_8066A08C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/func_global_asm_8066A08C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_8066A988(Struct8066AC10 *, f32, f32); /* extern */
extern f32 D_global_asm_80758FE4;
extern f64 D_global_asm_80758FF0;
extern f64 D_global_asm_80758FF8;
extern f64 D_global_asm_80759000;
extern f64 D_global_asm_80759008;
extern f64 D_global_asm_80759010;
extern f64 D_global_asm_80759018;
extern f64 D_global_asm_80759020;
extern f64 D_global_asm_80759028;
extern f64 D_global_asm_80759030;
extern f64 D_global_asm_80759038;
extern f64 D_global_asm_80759040;
extern s8 D_global_asm_807F94AD;

s32 func_global_asm_8066A08C(Actor *arg0, f32 arg1, f32 arg2, f32 arg3, f32 *arg4) {
    Struct8066AC10 *sp128;
    f64 sp108;
    f32 spAC;
    Actor *sp98;
    f32 sp8C;
    GlobalASMStruct53 *sp88;
    f32 sp84;
    f32 sp80;
    f32 sp78;
    Actor *temp_s2_40;
    Actor *var_s7_36;
    LedgeInfo *temp_v0_45;
    LedgeInfo98 *var_s0_53;
    Struct8066AC10 *var_s6_37;
    f32 temp_f24_236;
    f64 temp_f0_89;
    f64 temp_f12_82;
    f64 temp_f16_86;
    f64 temp_f20_107;
    f64 temp_f22_111;
    f64 temp_f24_92;
    f64 temp_f26_141;
    f64 temp_f26_95;
    f64 temp_f2_99;
    f64 temp_f30_103;
    f64 var_f0_126;
    s32 temp_f14_72;
    s32 temp_f18_77;
    s32 temp_f22_84;
    s32 var_fp_28;
    s32 var_s1_54;
    s32 var_s5_27;
    u32 temp_v1_41;

    var_s5_27 = 0;
    var_fp_28 = 0;
    spAC = D_global_asm_80758FE4;
    if ((s32) D_global_asm_807FBB34 > 0) {
        sp88 = D_global_asm_807FB930;
        var_s7_36 = sp98;
        var_s6_37 = sp128;
        do {
            temp_s2_40 = sp88->unk0;
            temp_v1_41 = temp_s2_40->object_properties_bitfield;
            if (!(temp_v1_41 & 0x2000)) {
                temp_v0_45 = temp_s2_40->ledge_info_pointer;
                if ((temp_v0_45 != NULL) && (arg0 != temp_s2_40) && (temp_v1_41 & 0x10)) {
                    var_s0_53 = temp_v0_45->unk98;
                    var_s1_54 = 0;
                    if (temp_v0_45->unk94 > 0) {
                        do {
                            if ((func_global_asm_8066A834((Struct8066AC10 *) var_s0_53, arg1, arg2) != 0) && (func_global_asm_8066A988((Struct8066AC10 *) var_s0_53, arg1, arg2) != 0) && ((u8) var_s0_53->unk56 != 0) && ((temp_f14_72 = var_s0_53->unk24, sp8C = M2C_BITWISE(f32, var_s0_53->unk28), temp_f18_77 = var_s0_53->unk30, sp84 = M2C_BITWISE(f32, var_s0_53->unk34), temp_f12_82 = (f64) (M2C_BITWISE(f32, temp_f14_72) - sp8C), temp_f22_84 = var_s0_53->unk3C, sp80 = M2C_BITWISE(f32, var_s0_53->unk40), temp_f16_86 = (f64) (M2C_BITWISE(f32, temp_f18_77) - sp84), temp_f0_89 = (f64) (M2C_BITWISE(f32, temp_f22_84) - sp80), temp_f24_92 = (f64) (M2C_BITWISE(f32, temp_f14_72) - M2C_BITWISE(f32, var_s0_53->unk2C)), temp_f26_95 = (f64) (M2C_BITWISE(f32, temp_f18_77) - M2C_BITWISE(f32, var_s0_53->unk38)), sp78 = sp8C, temp_f2_99 = (f64) (M2C_BITWISE(f32, temp_f22_84) - M2C_BITWISE(f32, var_s0_53->unk44)), temp_f30_103 = (temp_f16_86 * temp_f2_99) - (temp_f0_89 * temp_f26_95), temp_f20_107 = (temp_f0_89 * temp_f24_92) - (temp_f12_82 * temp_f2_99), temp_f22_111 = (temp_f12_82 * temp_f26_95) - (temp_f16_86 * temp_f24_92), var_f0_126 = -(((f64) sp80 * temp_f22_111) + ((temp_f30_103 * (f64) sp78) + (temp_f20_107 * (f64) sp84))), (D_global_asm_80758FF0 < (temp_f20_107 * D_global_asm_80758FF8))) || ((temp_f20_107 * D_global_asm_80759000) < D_global_asm_80759008))) {
                                temp_f26_141 = D_global_asm_80759010;
                                if (arg0 != NULL) {
                                    sp108 = var_f0_126;
                                    func_global_asm_80666D88(arg3, (f32) ((temp_f26_141 * (0.0 - ((((f64) arg1 * temp_f30_103) + (temp_f20_107 * D_global_asm_80759018) + (temp_f22_111 * (f64) arg2) + var_f0_126) / (temp_f20_107 * temp_f26_141)))) - D_global_asm_80759020), 0U, arg0, 0U);
                                }
                                if (D_global_asm_807F94BC != 0) {
                                    sp108 = var_f0_126;
                                    func_global_asm_8066A584((Struct8066AC10 *) var_s0_53, (f32) ((temp_f26_141 * (0.0 - ((((f64) arg1 * temp_f30_103) + (temp_f20_107 * D_global_asm_80759028) + (temp_f22_111 * (f64) arg2) + var_f0_126) / (temp_f20_107 * temp_f26_141)))) - D_global_asm_80759030));
                                }
                                sp108 = var_f0_126;
                                if (func_global_asm_8066AC10((Struct8066AC10 *) var_s0_53) != 0) {
                                    temp_f24_236 = (f32) ((temp_f26_141 * (0.0 - ((((f64) arg1 * temp_f30_103) + (temp_f20_107 * D_global_asm_80759038) + (temp_f22_111 * (f64) arg2) + var_f0_126) / (temp_f20_107 * temp_f26_141)))) - D_global_asm_80759040);
                                    if (func_global_asm_80666FC8(spAC, temp_f24_236, (f32) ((f64) arg3 + 4.0), 0U) != 0) {
                                        var_s6_37 = (Struct8066AC10 *) var_s0_53;
                                        var_s7_36 = temp_s2_40;
                                        var_s5_27 = 1;
                                        spAC = temp_f24_236;
                                    }
                                }
                            }
                            var_s1_54 += 1;
                            var_s0_53 += 0x58;
                        } while (var_s1_54 < temp_s2_40->ledge_info_pointer->unk94);
                    }
                }
            }
            var_fp_28 += 1;
            sp88 += 8;
        } while (var_fp_28 < (s32) D_global_asm_807FBB34);
        sp128 = var_s6_37;
        sp98 = var_s7_36;
    }
    if ((var_s5_27 != 0) && (func_global_asm_80666FC8(*arg4, spAC, (f32) ((f64) arg3 + 4.0), 0U) != 0)) {
        *arg4 = spAC;
        func_global_asm_8066ACA4((s32) arg0, sp128, 1);
        if (sp98->unk68 & 8) {
            D_global_asm_807F94AD = 1;
        }
        if (arg0 != NULL) {
            func_global_asm_8066A64C((s32) arg0, sp98, (LedgeInfo98 *) sp128, arg1, spAC, arg2);
        }
    }
    return var_s5_27;
}
#endif

s32 func_global_asm_8066AC10(Struct8066AC10 *);

void func_global_asm_8066A584(Struct8066AC10 *arg0, f32 arg1) {
    if (D_global_asm_807F9510 != 0xA) {
        D_global_asm_807F94C0[D_global_asm_807F9510].unk0 = arg1;
        if (func_global_asm_8066AC10(arg0)) {
            D_global_asm_807F94C0[D_global_asm_807F9510].unk6 = 1;
        } else {
            D_global_asm_807F94C0[D_global_asm_807F9510].unk6 = 2;
        }
        func_global_asm_8066ACA4(0, arg0, 0);
        D_global_asm_807F94C0[D_global_asm_807F9510].unk4 = D_global_asm_807F94A8;
        D_global_asm_807F9510++;
    }
}

extern Actor *D_global_asm_807F9470;
extern f32 D_global_asm_807F9474;
extern f32 D_global_asm_807F9478;
extern f32 D_global_asm_807F947C;
extern u32 D_global_asm_807F9480;
extern s8 D_global_asm_807F94B2;

void func_global_asm_8066A64C(s32 arg0, Actor *arg1, LedgeInfo98 *arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 sp78[4][4];
    f32 sp38[4][4];
    Mtx *temp;
    u8 var_v1;
    u32 temp_v0;
    LedgeInfo *temp_a3;

    D_global_asm_807F9470 = arg1;
    temp_a3 = arg1->ledge_info_pointer;
    if (object_timer == temp_a3->unk88) {
        var_v1 = D_global_asm_807444FC;
    } else {
        var_v1 = D_global_asm_807444FC;
        var_v1 ^= 1;
    }
    temp = temp_a3->unk74[var_v1];
    temp_v0 = arg2->unk48;
    if ((temp_v0 != arg2->unk4C) || (temp_v0 != arg2->unk50)) {
        D_global_asm_807F94B2 = 1;
    }

    temp_v0 = arg2->unk48;
    D_global_asm_807F9480 = temp_v0;
    temp_v0 = arg2->unk48;
    if (temp_v0 == (-1U)) {
        memcpy(sp78, temp_a3->unk70, sizeof(Mtx));
    } else {
        guMtxL2F(sp78, &temp[temp_v0 >> 6]);
    }
    func_global_asm_8062FF10(sp38, sp78);
    guMtxXFMF(sp38, arg3, arg4, arg5, &D_global_asm_807F9474, &D_global_asm_807F9478, &D_global_asm_807F947C);
}

void func_global_asm_8066A75C(Actor *arg0, u32 arg1, f32 *arg2, f32 arg3, f32 *arg4) {
    Mtx *temp;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    LedgeInfo *new_var;
    u8 var_v0;
    f32 sp28[4][4];

    sp78 = *arg2;
    sp74 = *arg4;
    new_var = arg0->ledge_info_pointer;
    if (object_timer == new_var->unk88) {
        var_v0 = D_global_asm_807444FC;
    } else {
        var_v0 = D_global_asm_807444FC;
        var_v0 = var_v0 ^ 1;
    }
    temp = new_var->unk74[var_v0];
    if (arg1 == -1U) {
        memcpy(sp28, new_var->unk70, sizeof(Mtx));
    } else {
        guMtxL2F(sp28, &temp[arg1 >> 6]);
    }
    guMtxXFMF(sp28, sp78, arg3, sp74, arg2, &sp70, arg4);
}

s32 func_global_asm_8066A834(Struct8066AC10 *arg0, f32 arg1, f32 arg2) {
    f32 var_f12;
    f32 sp20;
    f32 sp1C;
    f32 var_f0;

    var_f12 = MIN(arg0->unk24, arg0->unk28);
    var_f12 = MIN(var_f12, arg0->unk2C);

    sp20 = MIN(arg0->unk3C, arg0->unk40);
    sp20 = MIN(sp20, arg0->unk44);

    sp1C = MAX(arg0->unk24, arg0->unk28);
    sp1C = MAX(sp1C, arg0->unk2C);

    var_f0 = MAX(arg0->unk3C, arg0->unk40);
    var_f0 = MAX(var_f0, arg0->unk44);

    if (arg1 < var_f12 || arg1 > sp1C || arg2 < sp20 || arg2 > var_f0) {
        return 0;
    }

    return 1;
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8066A988)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/func_global_asm_8066A988.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_8066A988(void *arg0, f32 arg1, f32 arg2) {
    f64 spA0;
    f64 sp98;
    f64 sp90;
    f64 sp88;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp44;
    f64 sp38;
    f32 temp_f16_12;
    f32 temp_f18_11;
    f32 temp_f20_14;
    f64 temp_f14_38;
    f64 temp_f22_39;
    f64 temp_f24_44;
    f64 temp_f26_54;
    f64 temp_f28_53;
    f64 temp_f30_32;
    f64 var_f0_64;
    f64 var_f12_45;
    f64 var_f14_43;
    f64 var_f16_46;
    f64 var_f18_47;
    f64 var_f20_72;
    f64 var_f2_66;
    s32 var_a0_145;
    s32 var_a1_140;
    s32 var_v0_49;
    s32 var_v1_25;

    temp_f18_11 = M2C_FIELD(arg0, f32 *, 0x28);
    temp_f16_12 = M2C_FIELD(arg0, f32 *, 0x2C);
    temp_f20_14 = M2C_FIELD(arg0, f32 *, 0x44);
    sp58 = M2C_FIELD(arg0, f32 *, 0x40);
    var_v1_25 = 0;
    sp54 = M2C_FIELD(arg0, f32 *, 0x24);
    sp60 = temp_f18_11;
    temp_f30_32 = (f64) sp54;
    sp44 = M2C_FIELD(arg0, f32 *, 0x3C);
    sp64 = temp_f16_12;
    temp_f14_38 = (f64) sp44;
    temp_f22_39 = (temp_f30_32 + ((f64) (temp_f16_12 + temp_f18_11) * 0.5)) * 0.5;
    sp38 = temp_f14_38;
    var_f14_43 = sp98;
    temp_f24_44 = (temp_f14_38 + ((f64) (temp_f20_14 + sp58) * 0.5)) * 0.5;
    var_f12_45 = spA0;
    var_f16_46 = sp90;
    var_f18_47 = sp88;
    var_v0_49 = 0;
    sp5C = temp_f20_14;
    temp_f28_53 = (f64) arg2;
    temp_f26_54 = (f64) arg1;
    do {
        switch (var_v0_49) {                        /* irregular */
        default:
            var_f0_64 = (temp_f26_54 - var_f16_46) * var_f14_43;
            var_f2_66 = (temp_f28_53 - var_f18_47) * var_f12_45;
            var_f20_72 = ((temp_f22_39 - var_f16_46) * var_f14_43) - ((temp_f24_44 - var_f18_47) * var_f12_45);
            break;
        case 0:
            var_f18_47 = sp38;
            var_f16_46 = temp_f30_32;
            var_f12_45 = (f64) (sp60 - sp54);
            var_f14_43 = (f64) (sp58 - sp44);
            var_f0_64 = (temp_f26_54 - temp_f30_32) * var_f14_43;
            var_f2_66 = (temp_f28_53 - var_f18_47) * var_f12_45;
            var_f20_72 = ((temp_f22_39 - temp_f30_32) * var_f14_43) - ((temp_f24_44 - var_f18_47) * var_f12_45);
            break;
        case 1:
            var_f18_47 = sp38;
            var_f16_46 = temp_f30_32;
            var_f12_45 = (f64) (sp64 - sp54);
            var_f14_43 = (f64) (sp5C - sp44);
            var_f0_64 = (temp_f26_54 - temp_f30_32) * var_f14_43;
            var_f2_66 = (temp_f28_53 - var_f18_47) * var_f12_45;
            var_f20_72 = ((temp_f22_39 - temp_f30_32) * var_f14_43) - ((temp_f24_44 - var_f18_47) * var_f12_45);
            break;
        case 2:
            var_f16_46 = (f64) sp60;
            var_f12_45 = (f64) (sp64 - sp60);
            var_f14_43 = (f64) (sp5C - sp58);
            var_f18_47 = (f64) sp58;
            var_f0_64 = (temp_f26_54 - var_f16_46) * var_f14_43;
            var_f2_66 = (temp_f28_53 - var_f18_47) * var_f12_45;
            var_f20_72 = ((temp_f22_39 - var_f16_46) * var_f14_43) - ((temp_f24_44 - var_f18_47) * var_f12_45);
            break;
        }
        var_v0_49 += 1;
        var_a1_140 = -1;
        if (var_f2_66 <= var_f0_64) {
            var_a1_140 = 1;
        }
        var_a0_145 = -1;
        if (var_f20_72 >= 0.0) {
            var_a0_145 = 1;
        }
        if (var_a0_145 != var_a1_140) {
            var_v1_25 = 1;
        }
    } while (var_v0_49 != 3);
    sp88 = var_f18_47;
    sp90 = var_f16_46;
    sp98 = var_f14_43;
    spA0 = var_f12_45;
    return (var_v1_25 == 0) & 0xFF;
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
} Struct8066AC10_stack;

s32 func_global_asm_8066AC10(Struct8066AC10 *arg0) {
    f32 sp4[8];

    sp4[5] = arg0->unk2C - arg0->unk24;
    sp4[7] = arg0->unk44 - arg0->unk3C;
    sp4[2] = arg0->unk28 - arg0->unk24;
    sp4[4] = arg0->unk40 - arg0->unk3C;
    sp4[1] = (sp4[7] * sp4[2]) - (sp4[5] * sp4[4]);
    if (sp4[1] <= 0.0) {
        return 1;
    }
    return 0;
}

void func_global_asm_8066ACA4(s32 arg0, Struct8066AC10 *arg1, s32 arg2) {
    f32 sp3C[3][3];
    s32 new_var = (u8) arg2;

    sp3C[2][0] = arg1->unk2C - arg1->unk24;
    sp3C[2][1] = arg1->unk38 - arg1->unk30;
    sp3C[2][2] = arg1->unk44 - arg1->unk3C;
    sp3C[1][0] = arg1->unk28 - arg1->unk24;
    sp3C[1][1] = arg1->unk34 - arg1->unk30;
    sp3C[1][2] = arg1->unk40 - arg1->unk3C;
    sp3C[0][0] = (sp3C[2][1] * sp3C[1][2]) - (sp3C[2][2] * sp3C[1][1]);
    sp3C[0][1] = (sp3C[2][2] * sp3C[1][0]) - (sp3C[2][0] * sp3C[1][2]);
    sp3C[0][2] = (sp3C[2][0] * sp3C[1][1]) - (sp3C[2][1] * sp3C[1][0]);
    func_global_asm_80666AF8(arg0, sp3C[0][0], sp3C[0][1], sp3C[0][2], 1, new_var, 2);
}

extern s32 *D_global_asm_807F9520;
extern s32 *D_global_asm_807F9528[];
extern s32 D_global_asm_807F9628[];
extern s32 D_global_asm_807F9680;
extern u8 D_global_asm_807FB220;
extern u8 D_global_asm_807FB221;

void func_global_asm_8066ADA0(void) {
    s32 i;
    s32 sp40;

    sp40 = 0x80;
    D_global_asm_807F9520 = malloc(0x80);
    func_global_asm_8060B140(gOverlayTable[11].rom_code_start, D_global_asm_807F9520, &sp40, 0, 0, 0, 0);
    for (i = 0; i < 0x20; i++) {
        D_global_asm_807F9528[i] = NULL;
        D_global_asm_807F95A8[i] = 0;
    }
    for (i = 0; i < 0x14; i++) {
        D_global_asm_807F9628[i] = 0;
    }
    D_global_asm_807F9680 = 0;
    D_global_asm_807F967C = 0;
    D_global_asm_807F9678 = 0;
    D_global_asm_807F967D = 0;
    for (i = 0; i < 0x20; i++) {
        if (D_global_asm_80748E18[i] != 0) {
            D_global_asm_807FB1A0[i] = getPointerTableFile(TABLE_26_UNCOMPRESSED_SIZES, i, 1, 1); // Uncompressed file sizes
        } else {
            D_global_asm_807FB1A0[i] = NULL;
        }
    }
    D_global_asm_807FB220 = 0;
    D_global_asm_807FB221 = 0;
}

void func_global_asm_8066AEE4(void *arg0, s32 arg1) {
    void *sp24;
    s32 sp20;

    sp24 = arg0;
    sp20 = arg1;
    if (!D_global_asm_80748E14) {
        D_global_asm_80748E14 = malloc(0x2400);
    }
    func_dk64_boot_800024E0(&sp24, &sp20, D_global_asm_80748E14);
    free(arg0);
}

extern OSMesgQueue D_global_asm_807656D0;
extern s32 D_global_asm_807F9680;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Struct807F9688;

typedef struct {
    void *unk0; // Used
    s32 unk4;
    u8 unk8; // Used
    u8 unk9;
    u8 unkA;
    u8 unkB;
} Struct807FA8A0;

extern Struct807F9688 D_global_asm_807F9688[];
extern Struct807FA8A0 D_global_asm_807FA8A0[];

extern s8 D_global_asm_80746834;
extern void *D_global_asm_80748E14;
extern s32 D_global_asm_807F9680;

void func_global_asm_8066AF40(void) {
    s32 i;

    for (i = 0; i < D_global_asm_807F9680; i++) {
        D_global_asm_80746834 = 7;
        osRecvMesg(&D_global_asm_807656D0, NULL, 1);
        D_global_asm_80746834 = 0;
        if (D_global_asm_807FA8A0[i].unk8 != 0) {
            func_global_asm_8066AEE4(D_global_asm_807FA8A0[i].unk0, D_global_asm_807FA8A0[i].unk4);
        }
    }
    if (D_global_asm_80748E14 != NULL) {
        free(D_global_asm_80748E14);
        D_global_asm_80748E14 = NULL;
    }
    D_global_asm_807F9680 = 0;
}

s32 func_global_asm_8066B020(s32 pointerTableIndex, s32 fileIndex) {
    s32 sp1C;
    s32 sp18;

    func_global_asm_8066B5F4(pointerTableIndex);
    func_global_asm_8066B4D4(pointerTableIndex, fileIndex, &sp1C, &sp18);
    if (sp18 == 0) {
        return 0;
    }
    return sp1C;
}

// getUncompressedFileSize()?
s32 func_global_asm_8066B06C(s32 pointerTableIndex, s32 fileIndex) {
    s32 sp1C;
    s32 uncompressedSize;

    if (D_global_asm_80748E18[pointerTableIndex] != 0) {
        uncompressedSize = D_global_asm_807FB1A0[pointerTableIndex][fileIndex];
    } else {
        func_global_asm_8066B5F4(pointerTableIndex);
        func_global_asm_8066B4D4(pointerTableIndex, fileIndex, &sp1C, &uncompressedSize);
    }
    return uncompressedSize;
}

void func_global_asm_8066B0DC(void) {
    D_global_asm_807F967C = 1;
}

void func_global_asm_8066B0EC(s32 arg0) {
    D_global_asm_807F9678 = arg0;
}

void *getPointerTableFile(enum pointertable_e pointerTableIndex, s32 fileIndex, u8 arg2, u8 arg3) {
    s32 temp;
    u32 sp50;
    s32 sp4C;
    void *var_v0;
    s32 var_a1;
    void *sp40;

    func_global_asm_8066B5F4(pointerTableIndex);
    if (!arg3) {
        if ((fileIndex >= 0x80000000) && (fileIndex < 0xA0000000)) {
            func_global_asm_8066B8C8(fileIndex, pointerTableIndex, 0);
            D_global_asm_807F967C = 0;
            D_global_asm_807F9678 = 0;
            return fileIndex;
        }
        var_v0 = func_global_asm_8066B5C8(pointerTableIndex, fileIndex);
        if (var_v0 != NULL) {
            func_global_asm_8066B8C8(var_v0, pointerTableIndex, fileIndex);
            D_global_asm_807F967C = 0;
            D_global_asm_807F9678 = 0;
            return var_v0;
        }
    }
    func_global_asm_8066B4D4(pointerTableIndex, fileIndex, &sp50, &sp4C);
    if (sp4C == 0) {
        D_global_asm_807F967C = 0;
        D_global_asm_807F9678 = 0;
        return NULL;
    }
    if (D_global_asm_80748E18[pointerTableIndex] != 0) {
        var_a1 = D_global_asm_807FB1A0[pointerTableIndex][fileIndex];
    } else {
        var_a1 = sp4C;
    }
    if (D_global_asm_807F9678 == 0) {
        var_v0 = malloc(var_a1);
    } else {
        var_v0 = func_global_asm_806111BC(D_global_asm_807F9678, var_a1);
    }
    if (arg2 != 0) {
        if (D_global_asm_80748E18[pointerTableIndex] != 0) {
            sp40 = malloc(sp4C);
            func_global_asm_8060B140(sp50, sp40, &sp4C, 0, 0, 0, 0);
            func_global_asm_8066AEE4(sp40, var_v0);
        } else {
            func_global_asm_8060B140(sp50, var_v0, &sp4C, 0, 0, 0, 0);
        }
    } else {
        if (D_global_asm_807F9680 == 0xC0) {
            raiseException(6, 0, 0, 0);
        }
        D_global_asm_807FA8A0[D_global_asm_807F9680].unk8 = D_global_asm_80748E18[pointerTableIndex];
        if (D_global_asm_80748E18[pointerTableIndex] != 0) {
            D_global_asm_807FA8A0[D_global_asm_807F9680].unk0 = malloc(sp4C);
            D_global_asm_807FA8A0[D_global_asm_807F9680].unk4 = var_v0;
        } else {
            D_global_asm_807FA8A0[D_global_asm_807F9680].unk4 = var_v0;
            D_global_asm_807FA8A0[D_global_asm_807F9680].unk0 = var_v0;
        }
        osInvalDCache(D_global_asm_807FA8A0[D_global_asm_807F9680].unk0, sp4C);
        osPiStartDma(&D_global_asm_807F9688[D_global_asm_807F9680].unk0, 0, 0, sp50, D_global_asm_807FA8A0[D_global_asm_807F9680].unk0, sp4C, &D_global_asm_807656D0);
        D_global_asm_807F9680++;
    }
    func_global_asm_8066B4AC(pointerTableIndex, fileIndex, var_v0);
    func_global_asm_8066B8C8(var_v0, pointerTableIndex, fileIndex);
    D_global_asm_807F967C = 0;
    D_global_asm_807F9678 = 0;
    return var_v0;
}

void func_global_asm_8066B424(void) {
    D_global_asm_807F967D = 1;
}

// It's usually a file from a pointer table in arg0
void func_global_asm_8066B434(void *arg0, s32 arg1, s32 arg2) {
    s32 sp1C;
    s32 sp18;

    if (func_global_asm_8066B9F4(arg0) == 0) {
        func_global_asm_8066BC00(arg0, &sp1C, &sp18);
        func_global_asm_8066B4AC(sp1C, sp18, 0);
        if (D_global_asm_807F967D == 0) {
            func_global_asm_8061134C(arg0);
        } else {
            free(arg0);
        }
    }
    D_global_asm_807F967D = 0;
}

void func_global_asm_8066B4AC(s32 arg0, s32 arg1, s32 arg2) {
    s32 *temp_v0 = D_global_asm_807F95A8[arg0];
    if (temp_v0) {
        *(temp_v0 + arg1) = arg2;
    }
}

s32 func_global_asm_8066B4D4(s32 pointerTableIndex, s32 fileIndex, s32 *romAddress, s32 *size) {
    s32 *entry;
    s32 offset;
    s32 index;
    u64 header;
    s32 next;
    s16 redirect;
    s32 headerSize;

    index = fileIndex;
    entry = &D_global_asm_807F9528[pointerTableIndex][fileIndex];
    offset = entry[0];
    if (offset & 0x80000000) {
        headerSize = 8;
        offset &= 0x7FFFFFFF;
        func_global_asm_8060B140(gOverlayTable[11].rom_code_start + offset, &header, &headerSize, 0, 0, 0, 0);
        redirect = header >> 48;
        index = redirect;
        func_global_asm_8066B4D4(pointerTableIndex, index, romAddress, size);
    } else {
        next = entry[1] & 0x7FFFFFFF;
        *romAddress = gOverlayTable[11].rom_code_start + offset;
        *size = next - offset;
    }
    return index;
}

s32 func_global_asm_8066B5C8(s32 pointerTableIndex, s32 fileIndex) {
    s32 phi_v1;

    phi_v1 = 0;
    if (D_global_asm_807F95A8[pointerTableIndex]) {
        phi_v1 = D_global_asm_807F95A8[pointerTableIndex][fileIndex];
    }
    return phi_v1;
}

void func_global_asm_8066B5F4(s32 pointerTableIndex) {
    s32 tbl_off;
    u64 file_addr;
    u32 i;
    u32 file_size;
    u32 size;
    s32 pad;

    size = 8;
    if (D_global_asm_807F9528[pointerTableIndex]) {
        return;
    }
    tbl_off = D_global_asm_807F9520[pointerTableIndex];
    func_global_asm_8060B140(gOverlayTable[11].rom_code_start + tbl_off, (u8*)&file_addr, &size, 0, 0, 0, 0);
    file_size = (s32)(file_addr >> 32) - tbl_off;
    D_global_asm_807F9528[pointerTableIndex] = malloc(file_size);
    func_global_asm_8060B140(gOverlayTable[11].rom_code_start + tbl_off, (u8*)D_global_asm_807F9528[pointerTableIndex], &file_size, 0, 0, 0, 0);
    switch (pointerTableIndex) {
        case 4:
        case 7:
        case 0xE:
        case 0x19:
            D_global_asm_807F95A8[pointerTableIndex] = malloc(file_size);
            for (i = 0; i < file_size >> 2; i++) {
                D_global_asm_807F95A8[pointerTableIndex][i] = 0;
            }
            break;
        default:
            D_global_asm_807F95A8[pointerTableIndex] = 0;
            break;
    }
}

typedef struct global_asm_struct_40 GlobalASMStruct40;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10;
} Struct8066BFF0;

struct global_asm_struct_40 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
    GlobalASMStruct40 *unk14; // Doubly linked list?
    GlobalASMStruct40 *unk18; // Doubly linked list?
};

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
} GlobalASMStruct65;

GlobalASMStruct40 *func_global_asm_8066B924(GlobalASMStruct40 *arg0, u32 arg1, s32 pointerTableIndex, s32 arg3);
void func_global_asm_8066B7F4(GlobalASMStruct40 *arg0, u32 arg1, s32 *arg2, s32 *arg3);
void func_global_asm_8066BECC(GlobalASMStruct40 *arg0);
GlobalASMStruct40 *func_global_asm_8066BF0C(GlobalASMStruct65 *arg0, s32 arg1, s32 arg2);
void func_global_asm_8066BFF0(GlobalASMStruct40 *arg0, Struct8066BFF0 *arg1, s32 *arg2);

extern s32 D_global_asm_807F9628[];

s32 func_global_asm_8066B75C(GlobalASMStruct40 *arg0) {
    s32 sp1C;

    if (arg0 == NULL) {
        return 0;
    }
    sp1C = func_global_asm_8066B75C(arg0->unk14);
    return func_global_asm_8066B75C(arg0->unk18) + sp1C + 1;
}

void func_global_asm_8066B7AC(s32 arg0, s32 arg1, s32 arg2) {
    func_global_asm_8066B7F4(D_global_asm_807F9628[func_global_asm_8066C2B4(arg0)], arg0, arg1, arg2);
}

void func_global_asm_8066B7F4(GlobalASMStruct40 *arg0, u32 arg1, s32 *arg2, s32 *arg3) {
    u8 sp2F;
    u16 sp2C;
    s32 sp28;

    if (arg0 == NULL) {
        sp2F = 0;
        sp2C = 0;
        sp28 = 0;
        func_global_asm_8066BA2C(arg1, &sp2F, &sp2C, &sp28);
        raiseException(7, sp2F, sp2C, object_timer - sp28);
    }
    if (arg1 == arg0->unk0) {
        *arg2 = arg0->unk4;
        *arg3 = arg0->unk8;
        return;
    }
    if (arg0->unk0 < arg1) {
        func_global_asm_8066B7F4(arg0->unk18, arg1, arg2, arg3);
        return;
    }
    func_global_asm_8066B7F4(arg0->unk14, arg1, arg2, arg3);
}

void func_global_asm_8066B8C8(u32 arg0, s32 pointerTableIndex, s32 arg2) {
    u32 sp1C = func_global_asm_8066C2B4(arg0);
    D_global_asm_807F9628[sp1C] = func_global_asm_8066B924(D_global_asm_807F9628[sp1C], arg0, pointerTableIndex, arg2);
}

GlobalASMStruct40 *func_global_asm_8066B924(GlobalASMStruct40 *arg0, u32 arg1, s32 pointerTableIndex, s32 arg3) {
    if (arg0 == NULL) {
        arg0 = malloc(sizeof(GlobalASMStruct40));
        arg0->unkC = 1;
        arg0->unk0 = arg1;
        arg0->unk4 = pointerTableIndex;
        arg0->unk8 = arg3;
        arg0->unk10 = D_global_asm_807F967C;
        arg0->unk18 = NULL;
        arg0->unk14 = NULL;
    } else {
        if (arg1 == arg0->unk0) {
            arg0->unkC++;
            if (D_global_asm_807F967C != 0) {
                arg0->unk10 = 1;
            }
        } else if (arg0->unk0 < arg1) {
            arg0->unk18 = func_global_asm_8066B924(arg0->unk18, arg1, pointerTableIndex, arg3);
        } else {
            arg0->unk14 = func_global_asm_8066B924(arg0->unk14, arg1, pointerTableIndex, arg3);
        }
    }
    return arg0;
}

// TODO: Is this GlobalASMStruct40 again?
typedef struct {
    s32 unk0;
    s16 unk4;
    s8 unk6;
    u8 unk7;
    s16 unk8;
    u16 unkA;
    s32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    s32 unk14;
    s32 unk18;
} Struct8066BB44;

s32 func_global_asm_8066BB44(Struct8066BB44 *arg0, u32 arg1);

s32 func_global_asm_8066B9F4(void *arg0) {
    return func_global_asm_8066BB44(D_global_asm_807F9628[func_global_asm_8066C2B4(arg0)], arg0);
}

typedef struct {
    s32 unk0;
    s32 unk4;
    u16 unk8;
    u8 unkA;
} Struct807FB228;

extern Struct807FB228 D_global_asm_807FB228[];

void func_global_asm_8066BA2C(s32 arg0, u8 *arg1, u16 *arg2, s32 *arg3) {
    s32 var_v0;

    var_v0 = D_global_asm_807FB221 - 1;
    if (var_v0 < 0) {
        var_v0 = 0x3F;
    }
    while (var_v0 != D_global_asm_807FB220) {
        if (arg0 == D_global_asm_807FB228[var_v0].unk4) {
            *arg1 = D_global_asm_807FB228[var_v0].unkA;
            *arg2 = D_global_asm_807FB228[var_v0].unk8;
            *arg3 = D_global_asm_807FB228[var_v0].unk0;
            return;
        }
        var_v0 -= 1;
        if (var_v0 < 0) {
            var_v0 = 0x3F;
        }
    }
}

void func_global_asm_8066BAB8(s32 arg0, u8 arg1, u16 arg2) {
    D_global_asm_807FB228[D_global_asm_807FB221].unk0 = object_timer;
    D_global_asm_807FB228[D_global_asm_807FB221].unk4 = arg0;
    D_global_asm_807FB228[D_global_asm_807FB221].unkA = arg1;
    D_global_asm_807FB228[D_global_asm_807FB221].unk8 = arg2;
    D_global_asm_807FB221++;
    if (D_global_asm_807FB221 == 0x40) {
        D_global_asm_807FB221 = 0;
    }
    if (D_global_asm_807FB220 == D_global_asm_807FB221) {
        D_global_asm_807FB220++;
        if (D_global_asm_807FB220 == 0x40) {
            D_global_asm_807FB220 = 0;
        }
    }
}

GlobalASMStruct40 *func_global_asm_8066BD54(GlobalASMStruct40 *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4, s8 *arg5);
GlobalASMStruct40 *func_global_asm_8066BC5C(GlobalASMStruct40 *arg0, u32 arg1, s32 *arg2, s32 *arg3);

s32 func_global_asm_8066BB44(Struct8066BB44 *arg0, u32 arg1) {
    s8 sp2F;
    s16 sp2C;
    s32 sp28;

    if (arg0 == NULL) {
        sp2F = 0;
        sp2C = 0;
        sp28 = 0;
        func_global_asm_8066BA2C(arg1, &sp2F, &sp2C, &sp28);
        return 0;
    }
    if (arg1 == arg0->unk0) {
        if (arg0->unk10 == 0) {
            arg0->unkC = arg0->unkC - 1;
        }
        func_global_asm_8066BAB8(arg1, arg0->unk7, arg0->unkA);
        return arg0->unkC;
    }
    if (arg0->unk0 < arg1) {
        return func_global_asm_8066BB44(arg0->unk18, arg1);
    }
    return func_global_asm_8066BB44(arg0->unk14, arg1);
}

void func_global_asm_8066BC00(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp1C = func_global_asm_8066C2B4(arg0);
    D_global_asm_807F9628[sp1C] = func_global_asm_8066BC5C(D_global_asm_807F9628[sp1C], arg0, arg1, arg2);
}

GlobalASMStruct40 *func_global_asm_8066BC5C(GlobalASMStruct40 *arg0, u32 arg1, s32 *arg2, s32 *arg3) {
    GlobalASMStruct40 *phi_s0;

    if (arg0) {
        if (arg1 == arg0->unk0) {
            *arg2 = arg0->unk4;
            *arg3 = arg0->unk8;
            if (!arg0->unk14 && !arg0->unk18) {
                free(arg0);
                arg0 = NULL;
            } else {
                if (!arg0->unk14) {
                    phi_s0 = arg0;
                    arg0 = arg0->unk18;
                    free(phi_s0);
                } else if (!arg0->unk18) {
                    phi_s0 = arg0;
                    arg0 = arg0->unk14;
                    free(phi_s0);
                } else {
                    arg0->unk18 = func_global_asm_8066BD54(arg0->unk18, arg0, &arg0->unk4, &arg0->unk8, &arg0->unkC, &arg0->unk10);
                }
            }
        } else if (arg0->unk0 < arg1) {
            arg0->unk18 = func_global_asm_8066BC5C(arg0->unk18, arg1, arg2, arg3);
        } else {
            arg0->unk14 = func_global_asm_8066BC5C(arg0->unk14, arg1, arg2, arg3);
        }
    }
    return arg0;
}

GlobalASMStruct40 *func_global_asm_8066BD54(GlobalASMStruct40 *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4, s8 *arg5) {
    GlobalASMStruct40 *pad;

    if (!arg0->unk14) {
        *arg1 = arg0->unk0;
        *arg2 = arg0->unk4;
        *arg3 = arg0->unk8;
        *arg4 = arg0->unkC;
        *arg5 = arg0->unk10;
        pad = arg0;
        arg0 = arg0->unk18;
        free(pad);
    } else {
        arg0->unk14 = func_global_asm_8066BD54(arg0->unk14, arg1, arg2, arg3, arg4, arg5);
    }
    return arg0;
}

void func_global_asm_8066BDE0(void) {
    int i;
    for (i = 0; i < 0x14; i++) {
        func_global_asm_8066BE20(i);
    }
}

void func_global_asm_8066BE20(s32 arg0) {
    s32 temp_v0;
    s32 *sp30;
    s32 sp2C;
    s32 sp28;

    sp28 = 0;
    temp_v0 = func_global_asm_8066B75C(D_global_asm_807F9628[arg0]);
    if (temp_v0 != 0) {
        sp30 = malloc(temp_v0 * sizeof(GlobalASMStruct65));
        func_global_asm_8066BFF0(D_global_asm_807F9628[arg0], sp30, &sp28);
        func_global_asm_8066C0DC(sp30, 0, temp_v0 - 1);
        sp2C = func_global_asm_8066BF0C(sp30, 0, temp_v0 - 1);
        func_global_asm_8066BECC(D_global_asm_807F9628[arg0]);
        D_global_asm_807F9628[arg0] = sp2C;
        free(sp30);
    }
}

// Recursion :O
void func_global_asm_8066BECC(GlobalASMStruct40 *arg0) {
    if (arg0) {
        func_global_asm_8066BECC(arg0->unk14);
        func_global_asm_8066BECC(arg0->unk18);
        free(arg0);
    }
}

GlobalASMStruct40 *func_global_asm_8066BF0C(GlobalASMStruct65 *arg0, s32 arg1, s32 arg2) {
    GlobalASMStruct40 *temp_v0;
    s32 temp_t7;

    temp_v0 = malloc(sizeof(GlobalASMStruct40));
    temp_t7 = (arg1 + arg2) / 2;
    temp_v0->unk0 = arg0[temp_t7].unk0;
    temp_v0->unk4 = arg0[temp_t7].unk4;
    temp_v0->unk8 = arg0[temp_t7].unk8;
    temp_v0->unkC = arg0[temp_t7].unkC;
    temp_v0->unk10 = arg0[temp_t7].unk10;
    if (arg1 != temp_t7) {
        temp_v0->unk14 = func_global_asm_8066BF0C(arg0, arg1, temp_t7 - 1);
    } else {
        temp_v0->unk14 = NULL;
    }
    if (arg2 != temp_t7) {
        temp_v0->unk18 = func_global_asm_8066BF0C(arg0, temp_t7 + 1, arg2);
    } else {
        temp_v0->unk18 = NULL;
    }
    return temp_v0;
}

// close
void func_global_asm_8066BFF0(GlobalASMStruct40 *arg0, Struct8066BFF0 *arg1, s32 *arg2) {
    if (arg0 == NULL) {
        return;
    }
    arg1[*arg2].unk0 = arg0->unk0;
    arg1[*arg2].unk4 = arg0->unk4;
    arg1[*arg2].unk8 = arg0->unk8;
    arg1[*arg2].unkC = arg0->unkC;
    arg1[*arg2].unk10 = arg0->unk10;
    *arg2 += 1;
    func_global_asm_8066BFF0(arg0->unk14, arg1, arg2);
    func_global_asm_8066BFF0(arg0->unk18, arg1, arg2);
}

// Doable but kinda annoying
#if 1 // NMDRAFT func_global_asm_8066C0DC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/func_global_asm_8066C0DC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8066C0DC(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_t1_78;
    s32 temp_t1_98;
    s32 temp_t2_79;
    s32 temp_t2_99;
    s32 temp_t3_102;
    s32 temp_t3_82;
    s32 var_a1_25;
    s32 var_s0_18;
    s32 var_s2_8;
    u32 temp_a3_29;
    u32 var_a2_32;
    u32 var_v1_50;
    u8 temp_t4_103;
    u8 temp_t4_83;
    void *temp_t5_28;
    void *var_a0_30;
    void *var_v0_26;

    var_s2_8 = arg1;
    if (var_s2_8 < arg2) {
        do {
            var_s0_18 = var_s2_8 - 1;
            var_a1_25 = arg2;
            var_v0_26 = arg0 + (arg2 * 0x14);
            temp_t5_28 = arg0 + (arg2 * 0x14);
            temp_a3_29 = M2C_FIELD(temp_t5_28, u32 *, 0);
            var_a0_30 = arg0 + (var_s0_18 * 0x14);
loop_2:
            var_a2_32 = M2C_FIELD(var_a0_30, u32 *, 0x14);
            var_s0_18 += 1;
            var_a0_30 += 0x14;
            if ((var_a2_32 < temp_a3_29) && (var_s0_18 < arg2)) {
loop_4:
                var_a2_32 = M2C_FIELD(var_a0_30, u32 *, 0x14);
                var_s0_18 += 1;
                var_a0_30 += 0x14;
                if (var_a2_32 < temp_a3_29) {
                    if (var_s0_18 < arg2) {
                        goto loop_4;
                    }
                }
            }
            var_v1_50 = M2C_FIELD(var_v0_26, u32 *, -0x14);
            var_a1_25 -= 1;
            var_v0_26 -= 0x14;
            if ((temp_a3_29 < var_v1_50) && (var_s2_8 < var_a1_25)) {
loop_8:
                var_v1_50 = M2C_FIELD(var_v0_26, u32 *, -0x14);
                var_a1_25 -= 1;
                var_v0_26 -= 0x14;
                if (temp_a3_29 < var_v1_50) {
                    if (var_s2_8 < var_a1_25) {
                        goto loop_8;
                    }
                }
            }
            if (var_s0_18 < var_a1_25) {
                M2C_FIELD(var_a0_30, u32 *, 0) = var_v1_50;
                temp_t1_78 = M2C_FIELD(var_a0_30, s32 *, 4);
                temp_t2_79 = M2C_FIELD(var_a0_30, s32 *, 8);
                M2C_FIELD(var_a0_30, s32 *, 4) = (s32) M2C_FIELD(var_v0_26, s32 *, 4);
                temp_t3_82 = M2C_FIELD(var_a0_30, s32 *, 0xC);
                temp_t4_83 = M2C_FIELD(var_a0_30, u8 *, 0x10);
                M2C_FIELD(var_a0_30, s32 *, 8) = (s32) M2C_FIELD(var_v0_26, s32 *, 8);
                M2C_FIELD(var_a0_30, s32 *, 0xC) = (s32) M2C_FIELD(var_v0_26, s32 *, 0xC);
                M2C_FIELD(var_a0_30, u8 *, 0x10) = (u8) M2C_FIELD(var_v0_26, u8 *, 0x10);
                M2C_FIELD(var_v0_26, u32 *, 0) = var_a2_32;
                M2C_FIELD(var_v0_26, s32 *, 4) = temp_t1_78;
                M2C_FIELD(var_v0_26, s32 *, 8) = temp_t2_79;
                M2C_FIELD(var_v0_26, s32 *, 0xC) = temp_t3_82;
                M2C_FIELD(var_v0_26, u8 *, 0x10) = temp_t4_83;
                goto loop_2;
            }
            M2C_FIELD(var_a0_30, u32 *, 0) = (u32) M2C_FIELD(temp_t5_28, u32 *, 0);
            temp_t1_98 = M2C_FIELD(var_a0_30, s32 *, 4);
            temp_t2_99 = M2C_FIELD(var_a0_30, s32 *, 8);
            M2C_FIELD(var_a0_30, s32 *, 4) = (s32) M2C_FIELD(temp_t5_28, s32 *, 4);
            temp_t3_102 = M2C_FIELD(var_a0_30, s32 *, 0xC);
            temp_t4_103 = M2C_FIELD(var_a0_30, u8 *, 0x10);
            M2C_FIELD(var_a0_30, s32 *, 8) = (s32) M2C_FIELD(temp_t5_28, s32 *, 8);
            M2C_FIELD(var_a0_30, s32 *, 0xC) = (s32) M2C_FIELD(temp_t5_28, s32 *, 0xC);
            M2C_FIELD(var_a0_30, u8 *, 0x10) = (u8) M2C_FIELD(temp_t5_28, u8 *, 0x10);
            M2C_FIELD(temp_t5_28, u32 *, 0) = var_a2_32;
            M2C_FIELD(temp_t5_28, s32 *, 4) = temp_t1_98;
            M2C_FIELD(temp_t5_28, s32 *, 8) = temp_t2_99;
            M2C_FIELD(temp_t5_28, s32 *, 0xC) = temp_t3_102;
            M2C_FIELD(temp_t5_28, u8 *, 0x10) = temp_t4_103;
            func_global_asm_8066C0DC(arg0, var_s2_8, var_s0_18 - 1, temp_a3_29);
            var_s2_8 = var_s0_18 + 1;
        } while (var_s2_8 < arg2);
    }
}
#endif

u32 func_global_asm_8066C2B4(u32 arg0) {
    return (u32) (arg0 >> 0xC) % 0x14U;
}
