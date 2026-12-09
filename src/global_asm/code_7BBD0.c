#include "common.h"

u16 func_global_asm_80673708(s32, s32, s32, s32, s32, s32, s16 *, s16 *);
s32 func_global_asm_80674ADC(s32, s32, s32, s32, s32, s32, s32, s32);
u16 func_global_asm_80677148(Actor *, Actor *);

extern s8 D_global_asm_807FB5FD;
extern u8 D_807FB5FF;
extern s8 D_807FB600;
extern u8 D_global_asm_807FB5FF;
extern u8 D_global_asm_807FB600;

u8 func_global_asm_80676ED0(Actor *arg0, s16 *arg1, s16 *arg2) {
    LedgeInfo *sp7C;
    LedgeInfo *temp_s2;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 i;
    LedgeInfo8C *var_s0;
    Actor *temp_s7;
    u8 var_s3;
    u8 sp5A;
    u16 temp;

    sp5A = 0;
    var_s3 = 0;
    if (!(arg0->object_properties_bitfield & 0x10)) {
        return 0;
    }
    sp7C = arg0->ledge_info_pointer;
    sp74 = sp7C->unk0;
    sp70 = sp7C->unk4;
    sp6C = sp7C->unk8;
    sp68 = sp7C->unkC;
    D_global_asm_807FB600 = 0;
    for (i = 0; i < D_global_asm_807FBB34; i++) {
        temp_s7 = D_global_asm_807FB930[i].unk0;
        temp_s2 = temp_s7->ledge_info_pointer;
        if (!(temp_s7->object_properties_bitfield & 0x2000) && (sp7C != temp_s2) && (temp_s7->noclip_byte != 1) && (temp_s7->object_properties_bitfield & 0x10) && (func_global_asm_80674ADC(sp74, sp70, sp6C, sp68, temp_s2->unk0, temp_s2->unk4, temp_s2->unk8, temp_s2->unkC) != 0)) {
            var_s0 = sp7C->unk8C;
            D_global_asm_807FB5FF = 0;
            if (temp_s7->unk64 & 0x20) {
                D_global_asm_807FB5FD = 0;
            } else {
                D_global_asm_807FB5FD = 1;
            }
            while ((var_s0 != NULL) && (D_global_asm_807FB5FF == 0)) {
                if ((var_s0->unk26 != 0) && !(var_s0->unk27 & 2)) {
                    temp = func_global_asm_80673708(var_s0->unk10, var_s0->unk14, var_s0->unk18, var_s0->unk1C, temp_s2->unkA4, temp_s2->unkA8, arg1, arg2);
                    var_s3 |= temp;
                }
                var_s0 = var_s0->next;
            }
            if (temp_s7->unk64 & 0x20) {
                arg0->unkFC |= var_s3;
            }
            if (D_global_asm_807FB5FF != 0) {
                temp = func_global_asm_80677148(arg0, temp_s7);
                sp5A |= temp;
            }
        }
    }
    return sp5A;
}

// Actor* arg0
#if 1 // NMDRAFT func_global_asm_80677148
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_7BBD0/func_global_asm_80677148.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_8062FF10(f32 (*)[4], f32 (*)[4]); /* extern */
M2C_UNK func_global_asm_8066FC0C(Actor *, Struct807FB5D8 *, LedgeInfo *); /* extern */
s32 func_global_asm_806744A8(Struct807FB5D8 *, s32, s32, s32, s32); /* extern */
extern s32 D_global_asm_807FB5C8;

u16 func_global_asm_80677148(Actor *arg0, Actor *arg1) {
    u8 sp15F;
    f32 spCC;
    f32 spC8;
    f32 spC4;
    f32 spC0;
    f32 spBC;
    f32 spB8;
    f32 spB4;
    f32 spB0;
    f32 spAC;
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    LedgeInfo *temp_s0_16;
    LedgeInfo *temp_s6_14;
    f32 *var_s0_141;
    f32 *var_s1_130;
    f32 *var_s2_133;
    f32 *var_s3_134;
    f32 *var_s4_137;
    f32 *var_s5_138;
    f32 var_f12_84;
    f32 var_f14_86;
    f32 var_f2_83;
    s16 temp_v0_225;
    s32 var_s1_234;

    sp15F = 0;
    temp_s6_14 = arg0->ledge_info_pointer;
    temp_s0_16 = arg1->ledge_info_pointer;
    if (func_global_asm_806744A8(D_global_asm_807FB5D8, temp_s6_14->unk0, temp_s6_14->unk4, temp_s6_14->unk8, temp_s6_14->unkC) == 0) {
        return 0U;
    }
    if ((arg0->unk68 & 2) && (arg1->unk68 & 4)) {
        sp15F = 1;
    }
    if (func_global_asm_80677D58(arg0) == 0) {
        sp15F = 0;
    }
    if (arg1->unk68 & 8) {
        sp15F = 2;
    }
    M2C_FIELD(temp_s6_14, s16 *, 0x58) = (s16) ((s32) (D_global_asm_807FB5D8 - temp_s0_16->unkA4) / 88);
    func_global_asm_8067760C(temp_s0_16, (f32 (*)[4]) &sp11C[0], (s8) D_global_asm_807FB5D8->unk4E);
    func_global_asm_8062FF10((f32 (*)[4]) &spDC[0], (f32 (*)[4]) &sp11C[0]);
    if (arg1->unk64 & 0x10) {
        var_f2_83 = arg0->position.f[0];
        var_f12_84 = arg0->position.f[1];
        var_f14_86 = arg0->position.f[2];
    } else {
        var_f2_83 = (f32) D_global_asm_807FB5C4 / 8.0f;
        var_f12_84 = (f32) D_global_asm_807FB5C8 / 8.0f;
        var_f14_86 = (f32) D_global_asm_807FB5CC / 8.0f;
    }
    if (!(arg0->object_properties_bitfield & 0x800)) {
        guMtxXFMF((f32 (*)[4]) &spDC[0], var_f2_83, var_f12_84, var_f14_86, &spC4, &spC8, &spCC);
    } else {
        spC4 = M2C_FIELD(temp_s6_14, f32 *, 0xB8);
        spC8 = M2C_FIELD(temp_s6_14, f32 *, 0xBC);
        spCC = M2C_FIELD(temp_s6_14, f32 *, 0xC0);
    }
    var_s1_130 = &spB8;
    M2C_FIELD(temp_s6_14, f32 *, 0xB8) = spC4;
    var_s2_133 = &spAC;
    var_s3_134 = &spA0;
    M2C_FIELD(temp_s6_14, f32 *, 0xBC) = spC8;
    var_s4_137 = &sp7C;
    var_s5_138 = &sp80;
    M2C_FIELD(temp_s6_14, f32 *, 0xC0) = spCC;
    var_s0_141 = &sp84;
    spB8 = (f32) D_global_asm_807FB5D8->unk24 / 8.0f;
    spAC = (f32) D_global_asm_807FB5D8->unk28 / 8.0f;
    spA0 = (f32) D_global_asm_807FB5D8->unk2C / 8.0f;
    spBC = (f32) D_global_asm_807FB5D8->unk30 / 8.0f;
    spB0 = (f32) D_global_asm_807FB5D8->unk34 / 8.0f;
    spA4 = (f32) D_global_asm_807FB5D8->unk38 / 8.0f;
    spC0 = (f32) D_global_asm_807FB5D8->unk3C / 8.0f;
    spB4 = (f32) D_global_asm_807FB5D8->unk40 / 8.0f;
    spA8 = (f32) D_global_asm_807FB5D8->unk44 / 8.0f;
    do {
        guMtxXFMF((f32 (*)[4]) &spDC[0], *var_s1_130, *var_s2_133, *var_s3_134, var_s4_137, var_s5_138, var_s0_141);
        var_s0_141 += 0xC;
        var_s1_130 += 4;
        var_s2_133 += 4;
        var_s3_134 += 4;
        var_s4_137 += 0xC;
        var_s5_138 += 0xC;
    } while (var_s0_141 != &spA8);
    temp_s6_14->unk66 = (u16) D_global_asm_807FB5D8->unk48;
    if (D_global_asm_807FB5D8->unk4C != 0) {
        temp_s6_14->unk66 = (s16) temp_s6_14->unk66 - 0x800;
    }
    temp_v0_225 = (s16) temp_s6_14->unk66;
    if (temp_v0_225 < 0) {
        temp_s6_14->unk66 = temp_v0_225 + 0x1000;
    }
    if (sp15F != 0) {
        var_s1_234 = sp15F == 1;
        if (var_s1_234 == 0) {
            if (sp15F == 2) {
                if (arg0->interactable & 1) {
                    func_global_asm_8066FC0C(arg0, D_global_asm_807FB5D8, temp_s6_14);
                }
                goto block_26;
            }
        } else {
            func_global_asm_8067A864(arg0, arg1, arg0->y_rotation, (s16) (s32) arg0->unkB8, &spC4, &sp7C, (s32) (s8) D_global_asm_807FB5D8->unk4E, D_global_asm_807FB5D0, func_global_asm_8066FD6C(arg0));
            if ((func_global_asm_80677CAC(D_global_asm_807FD610->unk28, 0x190) != 0) && ((f64) D_global_asm_807FD610->unk4 > 30.0)) {
                arg0->y_rotation = (s16) temp_s6_14->unk66;
            }
        }
    } else {
block_26:
        var_s1_234 = sp15F == 1;
        func_global_asm_8067A908(arg0, arg1, &spC4, &sp7C, (s32) (s8) D_global_asm_807FB5D8->unk4E, D_global_asm_807FB5D0, func_global_asm_8066FD6C(arg0));
    }
    return var_s1_234 & 0xFF;
}
#endif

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
    s16 unk48; // Used
    s16 unk4A;
    u8 unk4C; // Used
    u8 unk4D;
    u8 unk4E; // Used, not sure on datatype yet though
} Struct807FB5D8;

extern Struct807FB5D8 *D_global_asm_807FB5D8;

extern f32 D_global_asm_807FB5C4;
extern f32 D_807FB5C8;
extern f32 D_global_asm_807FB5CC;
extern s32 D_global_asm_807FB5D0; // TODO: Proper datatype

/*
s32 func_global_asm_80677148(Actor *arg0, Actor *arg1) {
    u8 sp15F;
    ? sp11C;
    f32 spCC;
    f32 spC8;
    f32 spC4;
    f32 spC0;
    f32 spBC;
    f32 spB8;
    f32 spB4;
    f32 spB0;
    f32 spAC;
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    LedgeInfo *temp_s6;
    f32 *var_s0;
    f32 *var_s1_2;
    f32 *var_s2;
    f32 *var_s3;
    f32 *var_s4;
    f32 *var_s5;
    f32 var_f12;
    f32 var_f14;
    f32 var_f2;
    s16 temp_v0_2;
    s32 var_s1;
    LedgeInfo *temp_s0;
    Struct807FB5D8 *temp_v0;

    sp15F = 0;
    temp_s6 = arg0->ledge_info_pointer;
    temp_s0 = arg1->ledge_info_pointer;
    if (func_global_asm_806744A8(D_global_asm_807FB5D8, temp_s6->unk0, temp_s6->unk4, temp_s6->unk8, temp_s6->unkC) == 0) {
        return 0;
    }
    if ((arg0->unk68 & 2) && (arg1->unk68 & 4)) {
        sp15F = 1;
    }
    if (func_global_asm_80677D58(arg0) == 0) {
        sp15F = 0;
    }
    if (arg1->unk68 & 8) {
        sp15F = 2;
    }
    temp_s6->unk58 = (D_global_asm_807FB5D8 - temp_s0->unkA4) / 88;
    func_global_asm_8067760C(temp_s0, &sp11C, D_global_asm_807FB5D8->unk4E);
    func_global_asm_8062FF10(&spDC[0], &sp11C);
    if (arg1->unk64 & 0x10) {
        var_f2 = arg0->x_position;
        var_f12 = arg0->y_position;
        var_f14 = arg0->z_position;
    } else {
        var_f2 = D_global_asm_807FB5C4 / 8.0f;
        var_f12 = D_807FB5C8 / 8.0f;
        var_f14 = D_global_asm_807FB5CC / 8.0f;
    }
    if (!(arg0->object_properties_bitfield & 0x800)) {
        guMtxXFMF(&spDC[0], var_f2, var_f12, var_f14, &spC4, &spC8, &spCC);
    } else {
        spC4 = temp_s6->unkB8;
        spC8 = temp_s6->unkBC;
        spCC = temp_s6->unkC0;
    }
    var_s1_2 = &spB8;
    temp_s6->unkB8 = spC4;
    var_s2 = &spAC;
    var_s3 = &spA0;
    temp_s6->unkBC = spC8;
    var_s4 = &sp7C;
    var_s5 = &sp80;
    temp_s6->unkC0 = spCC;
    temp_v0 = D_global_asm_807FB5D8;
    var_s0 = &sp84;
    spB8 = temp_v0->unk24 / 8.0f;
    spAC = temp_v0->unk28 / 8.0f;
    spA0 = temp_v0->unk2C / 8.0f;
    spBC = temp_v0->unk30 / 8.0f;
    spB0 = temp_v0->unk34 / 8.0f;
    spA4 = temp_v0->unk38 / 8.0f;
    spC0 = temp_v0->unk3C / 8.0f;
    spB4 = temp_v0->unk40 / 8.0f;
    spA8 = temp_v0->unk44 / 8.0f;
    do {
        guMtxXFMF(&spDC[0], *var_s1_2, *var_s2, *var_s3, var_s4, var_s5, var_s0);
        var_s0 += 0xC;
        var_s1_2 += 4;
        var_s2 += 4;
        var_s3 += 4;
        var_s4 += 0xC;
        var_s5 += 0xC;
    } while (var_s0 != &spA8);
    temp_s6->unk66 = D_global_asm_807FB5D8->unk48;
    if (D_global_asm_807FB5D8->unk4C != 0) {
        temp_s6->unk66 = temp_s6->unk66 - 0x800;
    }
    temp_v0_2 = temp_s6->unk66;
    if (temp_v0_2 < 0) {
        temp_s6->unk66 = temp_v0_2 + 0x1000;
    }
    if (sp15F != 0) {
        var_s1 = sp15F == 1;
        if (var_s1 == 0) {
            if (sp15F == 2) {
                if (arg0->interactable & 1) {
                    func_global_asm_8066FC0C(arg0, D_global_asm_807FB5D8, temp_s6);
                }
                goto block_26;
            }
        } else {
            func_global_asm_8067A864(arg0, arg1, arg0->y_rotation, arg0->unkB8, &spC4, &sp7C, D_global_asm_807FB5D8->unk4E, D_global_asm_807FB5D0, func_global_asm_8066FD6C(arg0));
            if ((func_global_asm_80677CAC(D_global_asm_807FD610->unk28, 0x190) != 0) && (D_global_asm_807FD610->unk4 > 30.0)) {
                arg0->y_rotation = temp_s6->unk66;
            }
        }
    } else {
block_26:
        var_s1 = sp15F == 1;
        func_global_asm_8067A908(arg0, arg1, &spC4, &sp7C, D_global_asm_807FB5D8->unk4E, D_global_asm_807FB5D0, func_global_asm_8066FD6C(arg0));
    }
    return var_s1 & 0xFF;
}
*/

void func_global_asm_8067760C(LedgeInfo *arg0, f32 (*arg1)[4], s8 arg2) {
    u8 var_v0;
    Mtx *temp;

    if (object_timer == arg0->unk88) {
        var_v0 = D_global_asm_807444FC;
    } else {
        var_v0 = D_global_asm_807444FC ^ 1;
    }
    temp = arg0->unk74[var_v0];
    if (arg2 == -1) {
        memcpy(arg1, arg0->unk70, 0x40);
        return;
    }
    guMtxL2F(arg1, &temp[arg2]);
}

// Bleh matrix nonsense
#if 1 // NMDRAFT func_global_asm_806776A0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_7BBD0/func_global_asm_806776A0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_80672E90(s32, s32, s32);    /* extern */
u16 func_global_asm_806738D0(s32, s32, s32, s32, s32, s32); /* extern */
extern M2C_UNK D_global_asm_80753D50;
extern M2C_UNK D_global_asm_80753D60;
extern u8 D_global_asm_807FB547;
extern u8 D_global_asm_807FB603;
extern M2C_UNK D_global_asm_807FD614;

void func_global_asm_806776A0(Actor *arg0, Actor *arg1, void *arg2, void *arg3, s8 arg4, s32 arg5, s32 arg6, u8 arg7) {
    f32 spE8;
    f32 spE4;
    f32 spE0;
    f32 spD4;
    f32 spC8;
    f32 spBC;
    f32 spB8;
    f32 spB4;
    f32 spB0;
    f32 spAC;
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp68;
    f32 sp64;
    LedgeInfo *temp_s5_13;
    LedgeInfo *temp_s6_14;
    LedgeInfo8C *var_s0_337;
    LedgeInfo8C *var_s0_367;
    f32 *var_s1_139;
    f32 *var_s2_135;
    f32 *var_s3_136;
    f32 temp_f0_161;
    f32 temp_f0_201;
    f32 temp_f0_253;
    f32 temp_f0_309;
    f32 temp_f0_318;
    f32 temp_f10_175;
    f32 temp_f10_255;
    f32 temp_f12_312;
    f32 temp_f14_166;
    f32 temp_f14_316;
    f32 temp_f16_169;
    f32 temp_f18_173;
    f32 temp_f2_163;
    f32 temp_f2_321;
    f32 temp_f4_180;
    f32 temp_f4_186;
    f32 var_f0_132;
    f32 var_f2_141;
    f32 var_f2_238;
    s32 var_a2_271;
    s32 var_s0_90;
    u16 var_v0_46;
    u32 temp_v1_269;
    void *temp_v0_254;
    void *var_s0_133;

    temp_s5_13 = arg0->ledge_info_pointer;
    temp_s6_14 = arg1->ledge_info_pointer;
    D_global_asm_807FB603 = temp_s5_13->unkAC;
    D_global_asm_807FB5FD = 1;
    D_global_asm_807FB600 = 1;
    D_global_asm_807FB547 = 0;
    func_global_asm_80672E90(temp_s6_14->unk0, temp_s6_14->unk4, temp_s6_14->unk8);
    func_global_asm_80672C70(arg1->unk58);
    if (arg7 != 0) {
        var_v0_46 = func_global_asm_80673708(temp_s6_14->unk0, temp_s6_14->unk4, temp_s6_14->unk8, arg5, temp_s5_13->unkA4, temp_s5_13->unkA8, arg1 + 0xF4, arg1 + 0xF6);
    } else {
        func_global_asm_80670F04(temp_s5_13->unkA4 + (M2C_FIELD(temp_s6_14, s16 *, 0x58) * 0x58));
        if (!(arg0->unk64 & 0x10)) {
            var_v0_46 = func_global_asm_806738D0(temp_s6_14->unk0, temp_s6_14->unk4, temp_s6_14->unk8, arg5, temp_s5_13->unkA4, temp_s5_13->unkA8);
        } else {
            var_v0_46 = func_global_asm_80673708(temp_s6_14->unk0, temp_s6_14->unk4, temp_s6_14->unk8, arg5, temp_s5_13->unkA4, temp_s5_13->unkA8, arg1 + 0xF4, arg1 + 0xF6);
        }
    }
    var_s0_90 = var_v0_46 & 0xFF;
    if ((arg7 != 0) && ((f64) *(&D_global_asm_807FD614 + (func_global_asm_8067B1E0(arg1) * 0x34)) > 30.0)) {
        var_s0_90 = 1;
    }
    if (var_s0_90 != 0) {
        func_global_asm_8067760C(temp_s5_13, (f32 (*)[4]) &spEC[0], arg4);
        guMtxXFMF((f32 (*)[4]) &spEC[0], M2C_FIELD(arg2, f32 *, 0), M2C_FIELD(arg2, f32 *, 4), M2C_FIELD(arg2, f32 *, 8), &spE8, &spE4, &spE0);
        var_f0_132 = spE8;
        var_s0_133 = arg3;
        var_s2_135 = &spD4;
        var_s3_136 = &spC8;
        var_s1_139 = &spBC;
        if (arg0->unk64 & 0x10) {
            var_f2_141 = spE0;
        } else {
            do {
                guMtxXFMF((f32 (*)[4]) &spEC[0], M2C_FIELD(var_s0_133, f32 *, 0), M2C_FIELD(var_s0_133, f32 *, 4), M2C_FIELD(var_s0_133, f32 *, 8), var_s2_135, var_s3_136, var_s1_139);
                var_s1_139 += 4;
                var_s0_133 += 0xC;
                var_s2_135 += 4;
                var_s3_136 += 4;
            } while (var_s1_139 != &spC8);
            temp_f0_161 = spDC - spD4;
            temp_f2_163 = spD0 - spC8;
            spB0 = temp_f0_161;
            temp_f14_166 = spC4 - spBC;
            spB4 = temp_f2_163;
            temp_f16_169 = spD8 - spD4;
            spB8 = temp_f14_166;
            temp_f18_173 = spCC - spC8;
            spA4 = temp_f16_169;
            temp_f10_175 = spC0 - spBC;
            spA8 = temp_f18_173;
            spAC = temp_f10_175;
            temp_f4_180 = (temp_f2_163 * temp_f10_175) - (temp_f18_173 * temp_f14_166);
            sp98 = temp_f4_180;
            temp_f4_186 = (temp_f14_166 * temp_f16_169) - (temp_f10_175 * temp_f0_161);
            sp9C = temp_f4_186;
            spA0 = (temp_f0_161 * temp_f18_173) - (temp_f16_169 * temp_f2_163);
            temp_f0_201 = sqrtf((spA0 * spA0) + ((temp_f4_180 * sp98) + (sp9C * temp_f4_186)));
            sp8C = temp_f4_180 / temp_f0_201;
            sp90 = sp9C / temp_f0_201;
            sp94 = spA0 / temp_f0_201;
            if (arg1->interactable & 1) {
                if (character_change_array[cc_player_index].unk2C0 == 1) {
                    var_f2_238 = (f32) *(&D_global_asm_80753D50 + (D_global_asm_807FD584 * 2));
                } else {
                    var_f2_238 = (f32) *(&D_global_asm_80753D60 + (D_global_asm_807FD584 * 2));
                }
                temp_f0_253 = var_f2_238 / 8.0f;
                temp_v0_254 = arg1->AAD_as_array[0];
                temp_f10_255 = sp8C * temp_f0_253;
                sp70 = temp_f10_255;
                sp74 = sp90 * temp_f0_253;
                sp78 = sp94 * temp_f0_253;
                M2C_FIELD(temp_v0_254, f32 *, 0xE0) = (f32) (spE8 - temp_f10_255);
                M2C_FIELD(temp_v0_254, f32 *, 0xE4) = (f32) (spE0 - sp78);
            }
            temp_v1_269 = temp_s6_14->unk68;
            var_a2_271 = arg5;
            if (temp_v1_269 != 0) {
                var_a2_271 = temp_v1_269 + 5;
                D_global_asm_807FB5D0 = var_a2_271;
                if (arg6 < var_a2_271) {
                    D_global_asm_807FB5D0 = arg6;
                    goto block_24;
                }
            } else {
                D_global_asm_807FB5D0 = var_a2_271;
                if (var_a2_271 < 0xF) {
                    var_a2_271 = 0xF;
                    D_global_asm_807FB5D0 = 0xF;
                }
                if (arg6 < var_a2_271) {
                    D_global_asm_807FB5D0 = arg6;
block_24:
                    var_a2_271 = arg6;
                }
            }
            temp_f0_309 = (f32) var_a2_271 / 8.0f;
            temp_f12_312 = sp8C * temp_f0_309;
            temp_f14_316 = sp94 * temp_f0_309;
            sp8C = temp_f12_312;
            temp_f0_318 = spE8 - temp_f12_312;
            sp90 *= temp_f0_309;
            sp68 = temp_f0_318;
            temp_f2_321 = spE0 - temp_f14_316;
            sp94 = temp_f14_316;
            sp64 = temp_f2_321;
            func_global_asm_8067A99C(arg0, arg1, var_a2_271);
            var_f0_132 = temp_f0_318;
            var_f2_141 = temp_f2_321;
        }
        func_global_asm_8067A69C(arg0, arg1, var_f0_132, var_f2_141, 1U, 1U);
        var_s0_337 = temp_s6_14->unk8C;
        if (var_s0_337 != NULL) {
            do {
                if (var_s0_337->unk26 != 0) {
                    arg1->unkFC |= func_global_asm_80673708(var_s0_337->unk10, var_s0_337->unk14, var_s0_337->unk18, var_s0_337->unk1C, temp_s5_13->unkA4, temp_s5_13->unkA8, &arg1->unkF4, &arg1->unkF6);
                }
                var_s0_337 = var_s0_337->next;
            } while (var_s0_337 != NULL);
        }
    } else {
        var_s0_367 = temp_s6_14->unk8C;
        if (var_s0_367 != NULL) {
            do {
                if (var_s0_367->unk26 != 0) {
                    arg1->unkFC |= func_global_asm_80673708(var_s0_367->unk10, var_s0_367->unk14, var_s0_367->unk18, var_s0_367->unk1C, temp_s5_13->unkA4, temp_s5_13->unkA8, &arg1->unkF4, &arg1->unkF6);
                }
                var_s0_367 = var_s0_367->next;
            } while (var_s0_367 != NULL);
        }
    }
    arg1->unkFD = D_global_asm_807FB547;
}
#endif

s32 func_global_asm_80677CAC(s16 arg0, s16 arg1) {
    s16 phi_v0;
    s16 phi_v1;

    phi_v0 = D_global_asm_807FB5D8->unk48;
    if (D_global_asm_807FB5D8->unk4C != 0) {
        phi_v0 -= 0x800;
    }
    if (phi_v0 < 0) {
        phi_v0 += 0x1000;
    }
    phi_v1 = phi_v0 - arg0;
    if (phi_v1 < 0) {
        phi_v1 = -phi_v1;
    }
    if (phi_v1 >= 0x801) {
        phi_v1 = 0xFFF - phi_v1;
    }
    if (phi_v1 < arg1) {
        return TRUE;
    }
    return FALSE;
}

s32 func_global_asm_80677D58(Actor *arg0) {
    return func_global_asm_80677CAC(arg0->y_rotation, 0x190);
}
