#include "common.h"

// TODO: What are the actual datatypes?
s32 func_global_asm_8068A3A0(s32, u32 *);
s32 func_global_asm_80612E90(Actor*, s16, s32);

void func_global_asm_8068A350(Actor *arg0, s32 arg1, s32 arg2) {
    func_global_asm_8068842C(arg0, arg1, -1);
    func_global_asm_80688460(arg0, arg1, 1);
    func_global_asm_806883F4(arg0, arg1, arg2, 0.0f);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4; // Used
    u8 unk8; // Used
    u8 unk9;
    u8 unkA;
    u8 unkB;
    s32 unkC[2];
} GlobalASMStruct76;

extern GlobalASMStruct76 D_global_asm_80750100[];

s32 func_global_asm_8068A3A0(s32 arg0, u32 *arg1) {
    u8 found = FALSE;
    u32 i;
    u32 j;

    if (arg0);
    *arg1 = 0;
    for (i = 0; !found;) {
        j = i + 1;
        if (D_global_asm_80750100[i].unk0 == arg0) {
            found = TRUE;
            j = i;
        } else {
            *arg1 = j;
            i = j;
        }
        if (j > 6) break;
    };
    return found;
}

void func_global_asm_8068A404(Actor *arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;
    s32 i;

    if (arg0->unk4C == 0) {
        arg0->unk4C = func_global_asm_80612E90(arg0, D_global_asm_80750100[arg1].unk2, 0);
    }
    for (i = 0; i < 2; i++) {
        temp_a1 = D_global_asm_80750100[arg1].unkC[i];
        if (temp_a1 != -1) {
            func_global_asm_8068A350(arg0, temp_a1, arg2);
        }
    }
}

void func_global_asm_8068A4C8(Actor *arg0, s32 arg1, s32 arg2) {
    s32 sp1C;

    if (func_global_asm_8068A3A0(arg1, &sp1C)) {
        func_global_asm_8068A404(arg0, sp1C, arg2);
    }
}

void func_global_asm_8068A508(void) {
    PlayerAdditionalActorData *PaaD;
    s32 sp80;
    f32 dz;
    f32 temp_f0_2;
    f32 dy;
    f32 temp_f20;
    f32 dx;
    s32 temp_a2;
    s32 i;
    Actor *temp_s0;

    for (i = 0; i < D_global_asm_807FBB34; i++) {
        temp_s0 = D_global_asm_807FB930[i].unk0;
        if (!(temp_s0->object_properties_bitfield & 0x2000)) {
            if ((temp_s0->object_properties_bitfield & 0x100)) {
                temp_f20 = SQ(temp_s0->z_position - character_change_array->look_at_eye_z) + (
                    SQ(temp_s0->x_position - character_change_array->look_at_eye_x) + 
                    SQ(temp_s0->y_position - character_change_array->look_at_eye_y));
                if (func_global_asm_8068A3A0(temp_s0->unk58, &sp80)) {
                    temp_f0_2 = func_global_asm_8065D0FC(D_global_asm_80750100[sp80].unk4);
                    switch (D_global_asm_80750100[sp80].unk8) {
                        case 0:
                            if (cc_number_of_players >= 2) {
                                PaaD = temp_s0->PaaD;
                                if (D_global_asm_807552E4.unk10[PaaD->unk1A4] >= 0) {
                                    func_global_asm_8068A404(temp_s0, sp80, D_global_asm_807552E4.unk10[PaaD->unk1A4]);
                                }
                            }
                            break;
                        case 1:
                            if (SQ(temp_f0_2) < temp_f20) {
                                if (temp_s0->unk4C == 0) {
                                    temp_s0->unk4C = func_global_asm_80612E90(temp_s0, D_global_asm_80750100[sp80].unk2, 0);
                                }
                            } else if (temp_s0->unk4C) {
                                func_global_asm_80613794(temp_s0, 1);
                            }
                            break;
                        case 2:
                            if (temp_f20 < SQ(temp_f0_2)) {
                                if (temp_s0->unk4C == 0) {
                                    temp_s0->unk4C = func_global_asm_80612E90(temp_s0, D_global_asm_80750100[sp80].unk2, 0);
                                }
                            } else if (temp_s0->unk4C) {
                                func_global_asm_80613794(temp_s0, 1);
                            }
                            break;
                        }
                }
            }
        }
    }
}

void func_global_asm_8068A764(Actor *arg0, u8 arg1) {
    arg0->unk146_s16 |= 1 << arg1;
}

void func_global_asm_8068A784(Actor *arg0, u8 arg1) {
    arg0->unk146_s16 &= ~(1 << arg1);
}
