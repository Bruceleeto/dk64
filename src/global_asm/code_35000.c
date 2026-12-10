#include "common.h"

extern Chunk14 *D_global_asm_807F5FF0;
extern Chunk14 *D_global_asm_807F5FF4;
extern Chunk14 *D_global_asm_807F5FF8;
extern Chunk14 *D_global_asm_807F5FFC;

void func_global_asm_80630300(void) {
    D_global_asm_807F5FF0 = NULL;
    D_global_asm_807F5FF4 = NULL;
    D_global_asm_807F5FF8 = NULL;
    D_global_asm_807F5FFC = NULL;
}

s32 func_global_asm_80630324(u8 arg0, Struct80652374_arg0_unk0 *arg1) {
    if (arg0 == 2) {
        arg0 = arg1->unk4E;
        if (arg0 & 2) {
            return FALSE;
        }
        if (arg0 & 1) {
            return TRUE;
        }
        return FALSE;
    }
    switch (arg0) {
        case 0:
        case 1:
            return FALSE;
        case 5:
            return TRUE;
        default:
            return FALSE;
    }
}

void func_global_asm_8063039C(void) {
    func_global_asm_806306D0(D_global_asm_807F5FF4);
    D_global_asm_807F5FF4 = NULL;
}

Chunk14 *func_global_asm_806303C4(Chunk14 *arg0, u8 arg1, PropModel *arg2, f32 arg3, f32 arg4, f32 arg5, s16 arg6, s16 arg7, u8 arg8, s16 arg9, u8 argA) {
    Chunk14 *temp_v0;
    Chunk14 *phi_v1;
    s32 phi_v0;
    Chunk14 *phi_a1;

    phi_v0 = FALSE;
    phi_v1 = NULL;
    if (argA == 1) {
        arg0 = D_global_asm_807F5FF0;
    }
    if (argA == 2) {
        arg0 = D_global_asm_807F5FF4;
    }
    if (argA == 3) {
        arg0 = D_global_asm_807F5FF8;
    }
    if (argA == 4) {
        arg0 = D_global_asm_807F5FFC;
    }
    phi_a1 = arg0;
    while (arg0 && !phi_v0) {
        if (arg2 == arg0->unk0) {
            phi_v0 = TRUE;
        } else {
            phi_v1 = arg0;
            arg0 = arg0->next;
        }
    }
    if (phi_v0) {
        arg0->unk4 = arg3;
        arg0->unk8 = arg4;
        arg0->unkC = arg5;
        arg0->unk1C = arg6;
        if (arg9 != -1) {
            arg0->unk20 = arg9;
        }
        arg0->unk23 = 1;
    } else {
        temp_v0 = malloc(sizeof(Chunk14));
        temp_v0->unk24 = arg1;
        temp_v0->unk0 = arg2;
        temp_v0->unk4 = arg3;
        temp_v0->unk8 = arg4;
        temp_v0->unkC = arg5;
        temp_v0->unk1C = arg6;
        temp_v0->unk1E = arg7;
        temp_v0->unk22 = arg8;
        temp_v0->unk23 = 1;
        temp_v0->unk10 = 0.0f;
        temp_v0->unk20 = 0;
        temp_v0->next = NULL;
        if (phi_v1) {
            phi_v1->next = temp_v0;
            temp_v0->next2 = phi_v1;
        } else {
            phi_a1 = temp_v0;
            temp_v0->next2 = NULL;
        }
    }
    if (argA == 1) {
        D_global_asm_807F5FF0 = phi_a1;
    }
    if (argA == 2) {
        D_global_asm_807F5FF4 = phi_a1;
    }
    if (argA == 3) {
        D_global_asm_807F5FF8 = phi_a1;
    }
    if (argA == 4) {
        D_global_asm_807F5FFC = phi_a1;
    }
    return phi_a1;
}

Chunk14 *func_global_asm_80630588(Chunk14 *arg0, PropModel *arg1, u8 arg2, u8 *arg3) {
    u8 phi_v0;
    Chunk14 *phi_t0;
    Chunk14 *phi_a2;

    phi_v0 = FALSE;
    phi_t0 = NULL;
    if (arg2 == 1) {
        arg0 = D_global_asm_807F5FF0;
    }
    if (arg2 == 2) {
        arg0 = D_global_asm_807F5FF4;
    }
    if (arg2 == 3) {
        arg0 = D_global_asm_807F5FF8;
    }
    if (arg2 == 4) {
        arg0 = D_global_asm_807F5FFC;
    }
    phi_a2 = arg0;
    while (arg0 && !phi_v0) {
        if (arg1 == arg0->unk0) {
            phi_v0 = TRUE;
        } else {
            phi_t0 = arg0;
            arg0 = arg0->next;
        }
    }
    if (phi_v0) {
        if (phi_t0) {
            phi_t0->next = arg0->next;
        } else {
            phi_a2 = arg0->next;
        }
        if (arg0->next) {
            arg0->next->next2 = phi_t0;
        }
        free(arg0);
    }
    *arg3 = phi_v0;
    if (arg2 == 1) {
        D_global_asm_807F5FF0 = phi_a2;
    }
    if (arg2 == 2) {
        D_global_asm_807F5FF4 = phi_a2;
    }
    if (arg2 == 3) {
        D_global_asm_807F5FF8 = phi_a2;
    }
    if (arg2 == 4) {
        D_global_asm_807F5FFC = phi_a2;
    }
    return phi_a2;
}

void func_global_asm_806306D0(Chunk14 *current) {
    Chunk14 *old;
    while (current) {
        old = current;
        current = current->next;
        free(old);
    }
}

Chunk14 *func_global_asm_8063070C(Chunk14 *arg0) {
    Chunk14 *temp_v1;
    Chunk14 *var_s2;

    var_s2 = arg0;
    if (arg0 != NULL) {
        do {
            if ((arg0->unk22 == 1) && (arg0->unk23 == 0)) {
                temp_v1 = arg0->next2;
                if (temp_v1 != NULL) {
                    temp_v1->next = arg0->next;
                } else {
                    var_s2 = arg0->next;
                }
                if (arg0->next != NULL) {
                    arg0->next->next2 = arg0->next2;
                }
                free(arg0);
            }
            arg0 = arg0->next;
        } while (arg0 != NULL);
    }
    return var_s2;
}

void func_global_asm_806307AC(Chunk14 *current) {
    while (current) {
        current->unk23 = 0;
        current = current->next;
    }
}

void func_global_asm_806307CC(Chunk14 *arg0, PropModel *arg1, u8 arg2, u8 arg3, s8 *arg4) {
    s8 found = FALSE;

    if (arg2 == 1) {
        arg0 = D_global_asm_807F5FF0;
    }
    if (arg2 == 2) {
        arg0 = D_global_asm_807F5FF4;
    }
    if (arg2 == 3) {
        arg0 = D_global_asm_807F5FF8;
    }
    if (arg2 == 4) {
        arg0 = D_global_asm_807F5FFC;
    }
    while (arg0 && !found) {
        if (arg1 == arg0->unk0) {
            found = TRUE;
        } else {
            arg0 = arg0->next;
        }
    }
    if (found) {
        if (arg3) {
            arg0->unk10 = -1.0f;
        } else {
            arg0->unk1C = -2;
        }
    }
    *arg4 = found;
}

// close
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80630890)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_35000/func_global_asm_80630890.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void *func_global_asm_80630890(void *arg0, f32 arg1, f32 arg2, f32 arg3, void **arg4) {
    void *sp3C;
    void *sp2C;
    f32 sp18;
    f32 temp_f0_104;
    f32 temp_f0_155;
    f32 temp_f0_41;
    f32 temp_f14_46;
    f32 temp_f2_39;
    f32 var_f14_145;
    f32 var_f18_25;
    f32 var_f2_164;
    s16 temp_v0_74;
    s32 var_a2_106;
    void *temp_a0_176;
    void *temp_v0_183;
    void *temp_v0_188;
    void *temp_v0_208;
    void *var_a1_97;
    void *var_t0_27;
    void *var_v0_26;
    void *var_v1_150;

    var_f18_25 = 0.0f;
    var_v0_26 = arg0;
    var_t0_27 = arg0;
    *arg4 = NULL;
    if (arg0 != NULL) {
        do {
            temp_f2_39 = M2C_FIELD(var_v0_26, f32 *, 8) - arg2;
            temp_f0_41 = M2C_FIELD(var_v0_26, f32 *, 4) - arg1;
            temp_f14_46 = M2C_FIELD(var_v0_26, f32 *, 0xC) - arg3;
            if (m2c_glue_f64(0xBFF00000U, 0U) != (f64) M2C_FIELD(var_v0_26, f32 *, 0x10)) {
                sp3C = var_v0_26;
                sp2C = var_t0_27;
                sp18 = var_f18_25;
                M2C_FIELD(var_v0_26, f32 *, 0x10) = sqrtf((temp_f0_41 * temp_f0_41) + (temp_f2_39 * temp_f2_39) + (temp_f14_46 * temp_f14_46));
            }
            var_v0_26 = M2C_FIELD(var_v0_26, void **, 0x14);
        } while (var_v0_26 != NULL);
    }
    if (arg0 != NULL) {
        temp_v0_74 = M2C_FIELD(arg0, s16 *, 0x1C);
        if ((M2C_FIELD(arg0, f32 *, 0x10) < (f32) temp_v0_74) || (temp_v0_74 == -2)) {
            *arg4 = arg0;
            if (M2C_FIELD(arg0, s16 *, 0x1C) == -2) {
                var_f18_25 = 9999.0f;
            } else {
                var_f18_25 = M2C_FIELD(arg0, f32 *, 0x10);
            }
        }
        var_a1_97 = M2C_FIELD(arg0, void **, 0x14);
        if (var_a1_97 != NULL) {
            do {
                temp_f0_104 = M2C_FIELD(var_a1_97, f32 *, 0x10);
                var_a2_106 = 0;
                if (((var_f18_25 < temp_f0_104) && (temp_f0_104 < (f32) M2C_FIELD(var_a1_97, s16 *, 0x1C))) || (M2C_FIELD(var_a1_97, s16 *, 0x1C) == -2)) {
                    *arg4 = var_a1_97;
                    if (M2C_FIELD(var_a1_97, s16 *, 0x1C) == -2) {
                        var_f18_25 = 9999.0f;
                    } else {
                        var_f18_25 = M2C_FIELD(var_a1_97, f32 *, 0x10);
                    }
                }
                if ((f32) M2C_FIELD(var_a1_97, s16 *, 0x1C) < M2C_FIELD(var_a1_97, f32 *, 0x10)) {
                    var_f14_145 = (f32) 9999.0;
                } else {
                    var_f14_145 = (f32) (f64) M2C_FIELD(var_a1_97, f32 *, 0x10);
                }
                var_v1_150 = M2C_FIELD(var_a1_97, void **, 0x18);
                if (var_v1_150 != NULL) {
loop_23:
                    temp_f0_155 = M2C_FIELD(var_v1_150, f32 *, 0x10);
                    if ((f32) M2C_FIELD(var_v1_150, s16 *, 0x1C) < temp_f0_155) {
                        var_f2_164 = (f32) 9999.0;
                    } else {
                        var_f2_164 = (f32) (f64) temp_f0_155;
                    }
                    if ((var_f14_145 <= var_f2_164) || (M2C_FIELD(var_a1_97, s16 *, 0x1C) == -2)) {
                        temp_a0_176 = M2C_FIELD(var_a1_97, void **, 0x18);
                        var_a2_106 = 1;
                        if (var_v1_150 != temp_a0_176) {
                            M2C_FIELD(temp_a0_176, void **, 0x14) = (void *) M2C_FIELD(var_a1_97, void **, 0x14);
                            temp_v0_183 = M2C_FIELD(var_a1_97, void **, 0x14);
                            if (temp_v0_183 != NULL) {
                                M2C_FIELD(temp_v0_183, void **, 0x18) = (void *) M2C_FIELD(var_a1_97, void **, 0x18);
                            }
                            temp_v0_188 = M2C_FIELD(var_v1_150, void **, 0x14);
                            M2C_FIELD(var_v1_150, void **, 0x14) = var_a1_97;
                            M2C_FIELD(var_a1_97, void **, 0x14) = temp_v0_188;
                            if (temp_v0_188 != NULL) {
                                M2C_FIELD(temp_v0_188, void **, 0x18) = var_a1_97;
                            }
                            M2C_FIELD(var_a1_97, void **, 0x18) = var_v1_150;
                        }
                    }
                    var_v1_150 = M2C_FIELD(var_v1_150, void **, 0x18);
                    if ((var_v1_150 != NULL) && (var_a2_106 == 0)) {
                        goto loop_23;
                    }
                }
                if (var_a2_106 == 0) {
                    M2C_FIELD(M2C_FIELD(var_a1_97, void **, 0x18), void **, 0x14) = (void *) M2C_FIELD(var_a1_97, void **, 0x14);
                    temp_v0_208 = M2C_FIELD(var_a1_97, void **, 0x14);
                    if (temp_v0_208 != NULL) {
                        M2C_FIELD(temp_v0_208, void **, 0x18) = (void *) M2C_FIELD(var_a1_97, void **, 0x18);
                    }
                    M2C_FIELD(var_a1_97, void **, 0x18) = NULL;
                    M2C_FIELD(var_a1_97, void **, 0x14) = var_t0_27;
                    M2C_FIELD(var_t0_27, void **, 0x18) = var_a1_97;
                    var_t0_27 = var_a1_97;
                }
                var_a1_97 = M2C_FIELD(var_a1_97, void **, 0x14);
            } while (var_a1_97 != NULL);
        }
    }
    return var_t0_27;
}
#endif

/*
Chunk14 *func_global_asm_80630890(Chunk14 *arg0, f32 arg1, f32 arg2, f32 arg3, Chunk14 **arg4) {
    Chunk14 *phi_a1;
    Chunk14 *phi_v1;
    Chunk14 *current; // 3C
    Chunk14 *temp_v0_4;
    f32 dz;
    f64 phi_f16;
    f64 temp_f12;
    f32 phi_f14;
    f32 phi_f18;
    f32 phi_f2;
    f32 dx;
    s32 found;
    f32 dy;
    Chunk14 *phi_t0_2;

    current = arg0;
    phi_f18 = 0;
    phi_f16 = 0;
    *arg4 = NULL;
    while (current) {
        dx = current->unk4 - arg1;
        dy = current->unk8 - arg2;
        dz = current->unkC - arg3;
        if (phi_f16 != current->unk10) {
            current->unk10 = sqrtf(SQ(dx) + SQ(dy) + SQ(dz));
        }
        current = current->next;
    }
    phi_t0_2 = arg0;
    phi_a1 = arg0;
    if (arg0) {
        if ((arg0->unk10 < arg0->unk1C) || (arg0->unk1C == -2)) {
            *arg4 = arg0;
            if (arg0->unk1C == -2) {
                phi_f18 = 9999.0f;
            } else {
                phi_f18 = arg0->unk10;
            }
        }
        phi_a1 = arg0->next;
        temp_f12 = 9999.0f;
        while (phi_a1) {
            found = FALSE;
            phi_a1 = phi_t0_2;
            if (((phi_f18 < phi_a1->unk10) && (phi_a1->unk10 < phi_a1->unk1C)) || (phi_a1->unk1C == -2)) {
                *arg4 = phi_a1;
                if (phi_a1->unk1C == -2) {
                    phi_f18 = 9999.0;
                } else {
                    phi_f18 = phi_a1->unk10;
                }
            }
            if (phi_a1->unk1C < phi_a1->unk10) {
                phi_f14 = temp_f12;
            } else {
                phi_f14 = phi_a1->unk10;
            }
            phi_v1 = phi_a1->next2;
            while (phi_v1 && !found) {
                if (phi_v1->unk1C < phi_v1->unk10) {
                    phi_f2 = temp_f12;
                } else {
                    phi_f2 = phi_v1->unk10;
                }
                if ((phi_f14 <= phi_f2) || (phi_a1->unk1C == -2)) {
                    found = TRUE;
                    if (phi_v1 != phi_a1->next2) {
                        phi_a1->next2->next = phi_a1->next;
                        if (phi_a1->next) {
                            phi_a1->next->next2 = phi_a1->next2;
                        }
                        temp_v0_4 = phi_v1->next;
                        phi_v1->next = phi_a1;
                        phi_a1->next = temp_v0_4;
                        if (temp_v0_4) {
                            temp_v0_4->next2 = phi_a1;
                        }
                        phi_a1->next2 = phi_v1;
                    }
                }
                phi_v1 = phi_v1->next2;
            }
            if (!found) {
                phi_a1->next2->next = phi_a1->next;
                if (phi_a1->next) {
                    phi_a1->next->next2 = phi_a1->next2;
                }
                phi_a1->next2 = NULL;
                phi_a1->next = phi_t0_2;
                phi_t0_2->next2 = phi_a1;
            }
            phi_a1 = phi_a1->next;
            phi_t0_2 = phi_a1;
        }
    }
    return phi_a1;
}
*/

Gfx *func_global_asm_80630DCC(s32, Actor *, Gfx *, u8);
Gfx *func_global_asm_80636FFC(Actor *, Gfx *, s32, s32, f32, u32, s32, s32);
Gfx *func_global_asm_80637B6C(Actor *, Gfx *, f32, f32, f32, u32, s32, s32);
Gfx *func_global_asm_80715E94(Actor *, Gfx *, s16);
extern s32 D_global_asm_8076A048;
extern u8 D_global_asm_807F6009;

Gfx* func_global_asm_80630B70(Gfx* dl, Struct80630B70* arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, s16 arg6, u8 arg7) {
    Actor* temp_s3;
    s8 var_s4;
    u8 temp_v1;

    var_s4 = 1;
    gDPPipeSync(dl++);
    for (arg1; arg1 != NULL; arg1 = arg1->unk14) {
        temp_v1 = arg1->unk24;
        temp_s3 = arg1->unk0;
        if (((arg5 & 0x20) == 0) && (temp_v1 != 0) && (temp_v1 != 5)) {
            var_s4 = 0;
        }
        if (((arg5 & 0x20000) == 0) && (temp_v1 == 5)) {
            var_s4 = 0;
        }
        if (((arg5 & 0x10000) == 0) && (temp_v1 == 0) && (!(temp_s3->object_properties_bitfield & 0x40000000) || (global_properties_bitfield & 2))) {
            var_s4 = 0;
        }
        if (var_s4 != 0) {
            switch (temp_v1) {
            case 0:
                dl = func_global_asm_80630DCC(D_global_asm_8076A048, temp_s3, dl, arg7);
                gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                D_global_asm_807F6009 = 0;
                break;
            case 1:
                dl = func_global_asm_80636FFC(temp_s3, dl, arg1->unk4, arg1->unk8, arg1->unkC, 1, arg6, (s32) arg7);
                D_global_asm_807F6009 = 1;
                break;
            case 2:
                dl = func_global_asm_80637B6C(temp_s3, dl, arg2, arg3, arg4, 1, arg6, arg7);
                break;
            case 5:
                dl = func_global_asm_80715E94(temp_s3, dl, arg6);
                break;
            }
        } else {
            var_s4 = 1;
        }        
    }
    gDPPipeSync(dl++);
    return dl;
}


// Displaylist stuff
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80630DCC)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_35000/func_global_asm_80630DCC.s")
#else
// From Donkey-Kong-64-Recompiled, minus its draw-distance filter.
Gfx* func_global_asm_80630DCC(s32 arg0, Actor* arg1, Gfx* dl, u8 arg3) {
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f12_2;
    f32 temp_f2_3;
    f32 var_f16;
    u8 spCB;
    u8 spCA;
    u8 spC9;
    f32 var_f4;
    f32 var_f8;
    f32 var_f18;
    f32 spB8;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f64 temp_f2_4;
    f64 var_f0;
    f64 var_f0_3;
    f32 var_f0_2;
    f32 sp64;
    s32 var_v1;
    s32 dst;

    spB8 = 1.0f;
    if ((arg1->object_properties_bitfield & 4) == 0) {
        var_v1 = FALSE;
        if ((cc_number_of_players >= 2) && (arg1->interactable & 1) && (arg1->PaaD->unk1A4 != cc_player_index)) {
            var_v1 = TRUE;
        }
        if (!var_v1) {
            return dl;
        }
    }
    switch (arg1->unk58) {
        case ACTOR_CASTLE_BRIDGE:
        case ACTOR_LARGE_BRIDGE:
        case ACTOR_UNKNOWN_174:
            break;
        default:
            if ((arg1->object_properties_bitfield & 0x400) == 0) {
                sp64 = sqrtf(
                    SQ(character_change_array[cc_player_index].unk21C - arg1->x_position) +
                    SQ(character_change_array[cc_player_index].unk220 - arg1->y_position) +
                    SQ(character_change_array[cc_player_index].unk224 - arg1->z_position)
                );
                if (func_global_asm_8065D0FC(arg1->draw_distance) < sp64) {
                    return dl;
                }
                if (func_global_asm_80658E8C(arg1->x_position, arg1->y_position, arg1->z_position, arg1->unk130, arg1->unk131)) {
                    return dl;
                }
            }
            break;
    }
    arg1->object_properties_bitfield |= 0x100;
    if ((arg1->object_properties_bitfield & 0x200) == 0) {
        func_global_asm_80614A64(arg1);
    }
    gDPPipeSync(dl++);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADING_SMOOTH);
    gSPClearGeometryMode(dl++, G_CULL_BOTH | G_FOG);
    if (arg1->unk58 == ACTOR_INSTRUMENT_LOGO) {
        gSPClearGeometryMode(dl++, G_ZBUFFER);
    }
    gSPSegment(dl++, 0x0F, osVirtualToPhysical(((void **)&arg1->unk148)[D_global_asm_807444FC]));
    if (arg1->object_properties_bitfield & 0x1000) {
        dl = func_global_asm_80722294(dl, arg1, cc_player_index);
        gSPSetGeometryMode(dl++, G_LIGHTING);
        gDPSetPrimColor(dl++, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
    } else {
        gSPClearGeometryMode(dl++, G_LIGHTING);
        if (arg1->object_properties_bitfield & 0x800000) {
            spCB = arg1->unk16A;
            spCA = arg1->unk16B;
            spC9 = arg1->unk16C;
        } else {
            if (arg1->unkCD) {
                getBonePosition(arg1, arg1->unkCD, &sp88, &sp84, &sp80);
            } else {
                sp88 = arg1->position.f[0];
                sp84 = arg1->position.f[1];
                sp80 = arg1->position.f[2];
            }
            func_global_asm_8065C334(sp88, sp84, sp80, arg1->unkCE, &spCB, &spCA, &spC9, arg1->unk12C);
            if ((arg1->unk64 & 1) == 0) {
                var_f8 = arg1->unk16D;
                temp_f0_2 = var_f8 / 15.0f;
                spCB *= temp_f0_2;
                spCA *= temp_f0_2;
                spC9 *= temp_f0_2;
            }
        }
        gDPSetPrimColor(dl++, 0, 0xFF, spCB, spCA, spC9, 0xFF);
    }
    if (arg1->object_properties_bitfield & 0x8000) {
        func_global_asm_8065CE4C(arg1->position.f[0], arg1->position.f[1], arg1->position.f[2], arg1->draw_distance, -1, &arg1->shadow_opacity);
    }
    if ((arg1->interactable != 0x80) && (arg1->interactable != 0x40) && (arg1->interactable != 8)) {
        if ((arg1->position.f[1] - 5.0f) < character_change_array[cc_player_index].unk220) {
            if ((character_change_array[cc_player_index].unk220 < (arg1->position.f[1] + (2.0 * arg1->unk15E)))) {
                goto block_47;
            } else {
                goto block_46;
            }
        }
block_46:
        if (arg1->unk6A & 0x2000) {
block_47:
            temp_f2_3 = arg1->position.f[2] - character_change_array[cc_player_index].unk224;
            temp_f12_2 = arg1->position.f[0] - character_change_array[cc_player_index].unk21C;
            dst = SQ(temp_f2_3) + SQ(temp_f12_2);
            var_f0_2 = arg1->animation_state->scale[1];
            if (var_f0_2 < 0.01) {
                var_f0_2 = 0.01f;
            }
            temp_f2_4 = (dst / (var_f0_2 / 0.15)) / 400.0;
            var_f0_3 = MAX(temp_f2_4 - 0.3, 0.0);
            if (var_f0_3 < 1.0) {
                spB8 = MAX(temp_f2_4 - 0.3, 0.0);
            } else {
                spB8 = 1.0;
            }
        }
    }
    temp_f0_3 = arg1->shadow_opacity * spB8;
    if (temp_f0_3 != 0.0f) {
        dl = func_global_asm_8065D008(dl, temp_f0_3, 1U);
        dl = func_global_asm_80614B34(dl, arg1);
    }
    gDPPipeSync(dl++);
    gDPSetTextureLUT(dl++, G_TT_NONE);
    gDPPipeSync(dl++);
    return dl;
}
#endif

void func_global_asm_8063162C(Actor *arg0, f32 arg1[4][4]) {
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp20;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f18;
    f32 temp_f2;

    sp4C = func_global_asm_80612790(arg0->x_rotation);
    sp48 = func_global_asm_80612794(arg0->x_rotation);
    sp44 = func_global_asm_80612790(arg0->z_rotation);
    sp40 = func_global_asm_80612794(arg0->z_rotation);
    sp3C = func_global_asm_80612790(arg0->y_rotation);
    temp_f0 = func_global_asm_80612794(arg0->y_rotation);
    temp_f2 = arg0->animation_state->scale[0];
    temp_f12 = temp_f2 * sp4C;
    // yuck
    temp_f2 = temp_f2 * sp48;
    temp_f18 = sp40 * temp_f0;
    sp20 = sp40 * sp3C;
    arg1 = &arg1[3][3];
    arg1[0 - 3][0 - 3] = ((temp_f12 * sp3C) + (temp_f2 * temp_f18));
    arg1[0 - 3][1 - 3] = (temp_f2 * sp44);
    arg1[0 - 3][2 - 3] = ((temp_f2 * sp20) - (temp_f12 * temp_f0));
    arg1[0 - 3][3 - 3] = 0.0f;
    temp_f2 = arg0->animation_state->scale[1];
    temp_f12 = temp_f2 * sp4C;
    temp_f2 = temp_f2 * sp48;
    arg1[1 - 3][0 - 3] = ((temp_f12 * temp_f18) - (temp_f2 * sp3C));
    arg1[1 - 3][1 - 3] = (temp_f12 * sp44);
    arg1[1 - 3][2 - 3] = ((temp_f2 * temp_f0) + (temp_f12 * sp20));
    arg1[1 - 3][3 - 3] = 0.0f;
    temp_f2 = arg0->animation_state->scale[2];
    temp_f12 = temp_f2 * sp44;
    arg1[2 - 3][0 - 3] = (temp_f12 * temp_f0);
    arg1[2 - 3][1 - 3] = (-temp_f2 * sp40);
    arg1[2 - 3][2 - 3] = (temp_f12 * sp3C);
    arg1[2 - 3][3 - 3] = 0.0f;
    arg1[3 - 3][0 - 3] = arg0->x_position;
    arg1[3 - 3][1 - 3] = arg0->y_position;
    arg1[3 - 3][2 - 3] = arg0->z_position;
    arg1[3 - 3][3 - 3] = 1.0f;
}



void func_global_asm_806317D4(Actor *arg0, f32 arg1[4][4], f32 arg2, f32 arg3, f32 arg4) {
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp20;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f18;
    f32 temp_f2;

    sp4C = func_global_asm_80612790(arg2);
    sp48 = func_global_asm_80612794(arg2);
    sp44 = func_global_asm_80612790(arg3);
    sp40 = func_global_asm_80612794(arg3);
    sp3C = func_global_asm_80612790(arg4);
    temp_f0 = func_global_asm_80612794(arg4);
    temp_f2 = arg0->animation_state->scale[0];
    temp_f12 = temp_f2 * sp4C;
    temp_f2 = temp_f2 * sp48;
    temp_f18 = sp40 * temp_f0;
    sp20 = sp40 * sp3C;
    // yuck
    arg1 = &arg1[3][3];
    arg1[0 - 3][0 - 3] = ((temp_f12 * sp3C) + (temp_f2 * temp_f18));
    arg1[0 - 3][1 - 3] = (temp_f2 * sp44);
    arg1[0 - 3][2 - 3] = ((temp_f2 * sp20) - (temp_f12 * temp_f0));
    arg1[0 - 3][3 - 3] = 0.0f;
    temp_f2 = arg0->animation_state->scale[1];
    temp_f12 = temp_f2 * sp4C;
    temp_f2 = temp_f2 * sp48;
    arg1[1 - 3][0 - 3] = ((temp_f12 * temp_f18) - (temp_f2 * sp3C));
    arg1[1 - 3][1 - 3] = (temp_f12 * sp44);
    arg1[1 - 3][2 - 3] = ((temp_f2 * temp_f0) + (temp_f12 * sp20));
    arg1[1 - 3][3 - 3] = 0.0f;
    temp_f2 = arg0->animation_state->scale[2];
    temp_f12 = temp_f2 * sp44;
    arg1[2 - 3][0 - 3] = (temp_f12 * temp_f0);
    arg1[2 - 3][1 - 3] = (-temp_f2 * sp40);
    arg1[2 - 3][2 - 3] = (temp_f12 * sp3C);
    arg1[2 - 3][3 - 3] = 0.0f;

    arg1[3 - 3][0 - 3] = arg0->x_position;
    arg1[3 - 3][1 - 3] = arg0->y_position;
    arg1[3 - 3][2 - 3] = arg0->z_position;
    arg1[3 - 3][3 - 3] = 1.0f;
}



void renderActor(Actor *arg0, u8 arg1) {
    f32 sp78[4][4];
    f32 sppad[4][4];
    s16 phi_a0;
    s16 temp_f2;
    s16 temp;
    s16 temp_t7;
    s16 temp_yrot;

    if ((arg0->object_properties_bitfield & 1)) {
        phi_a0 = (arg0->y_rotation - arg0->unkDC) & 0xFFF;
        if (phi_a0 >= 0x801) {
            phi_a0 = phi_a0 - 0x1000;
        }
        temp_f2 = (0x400 - arg0->unkDE) & 0xFFF;
        temp = func_global_asm_80612790(phi_a0) * temp_f2;
        temp = (temp + arg0->z_rotation) & 0xFFF;
        temp_t7 = ((s16)(func_global_asm_80612794(phi_a0) * temp_f2) + arg0->x_rotation) & 0xFFF;
        temp_yrot = arg0->y_rotation;
        if (arg1 != 0) {
            func_global_asm_806317D4(arg0, &sp78, temp_t7, temp, temp_yrot);
            guMtxCatF(&arg0->unkC, sp78, &arg0->unkC);
        } else {
            func_global_asm_806317D4(arg0, &arg0->unkC, temp_t7, temp, temp_yrot);
        }
    } else {
        if (arg1 != 0) {
            func_global_asm_8063162C(arg0, &sp78);
            guMtxCatF(&arg0->unkC, sp78, &arg0->unkC);
        } else {
            func_global_asm_8063162C(arg0, &arg0->unkC);
        }
    }
}
