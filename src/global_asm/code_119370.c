#include "common.h"

extern u8 D_global_asm_8074450C;

extern u8 D_global_asm_80750AB4;

extern Struct807FDB00 *D_global_asm_807FDB00;
extern Struct807FDB04 *D_global_asm_807FDB04;
extern Struct80717D84 *D_global_asm_807FDB08;
extern u8 D_global_asm_807FDB0C; // red
extern u8 D_global_asm_807FDB0D; // green
extern u8 D_global_asm_807FDB0E; // blue
extern u8 D_global_asm_807FDB0F; // alpha
extern s32 D_global_asm_807FDB10;
extern void *D_global_asm_807FDB14; // TODO: Function pointer
extern u8 D_global_asm_807FDB18;
extern s16 D_global_asm_807FDB1A;
extern u8 D_global_asm_807FDB1C;
extern u8 D_global_asm_807FDB1D;
extern f32 D_global_asm_807FDB20;
extern f32 D_global_asm_807FDB24;
extern u8 D_global_asm_807FDB28;
extern s32 D_global_asm_807FDB2C;
extern s32 D_global_asm_807FDB30;
extern s16 D_global_asm_807FDB34;
extern u16 D_global_asm_807FDB36;
extern s16 D_global_asm_807FDB38;
extern s16 D_global_asm_807FDB3A;
extern s16 D_global_asm_807FDB3C;
extern s16 D_global_asm_807FDB3E;
extern s16 D_global_asm_807FDB40;
extern s16 D_global_asm_807FDB42;

void func_global_asm_80714778(SpriteData *);
void func_global_asm_80714A9C(void);

void func_global_asm_80714670(void) {
    D_global_asm_807FDB00 = NULL;
    D_global_asm_807FDB04 = NULL;
    D_global_asm_807FDB08 = 0;
    func_global_asm_80714A9C();
}

s32 func_global_asm_807146A4(s32 arg0) {
    Struct807FDB00 *var_v1;

    var_v1 = D_global_asm_807FDB00;
    while (var_v1 != NULL) {
        if (arg0 == var_v1->unk4) {
            return var_v1->unk0;
        }
        var_v1 = var_v1->next;
    }
    return D_global_asm_807FDB00->unk0;
}

// TODO: Struct?
void func_global_asm_807146E0(u8 *arg0, u8 *arg1, u8 *arg2) {
    *arg1 = arg0[4];
    *arg2 = arg0[5];
}

// TODO: Struct?
void func_global_asm_807146F4(s16 *arg0, s16 *arg1, s16 *arg2) {
    *arg1 = arg0[7];
    *arg2 = arg0[8];
}

// TODO: Struct?
void func_global_asm_80714708(u8 *arg0, s16 *arg1, s16 *arg2) {
    u8 pad1F;
    u8 pad1E;
    u8 pad1D;
    u8 pad1C;
    u8 sp1B;
    u8 sp1A;

    func_global_asm_807146E0(arg0, &sp1B, &sp1A);
    func_global_asm_807146F4(arg0, arg1, arg2);
    *arg1 *= sp1B;
    *arg2 *= sp1A;
}

void func_global_asm_80714778(SpriteData *arg0) {
    Struct807FDB00 *tail;
    Struct807FDB00 *cur;
    Struct807FDB00 *new_var;
    s32 count;
    s32 i;

    tail = NULL;
    cur = D_global_asm_807FDB00;
    while (cur != NULL) {
        tail = cur;
        if (arg0 == cur->unk0) {
            return;
        }
        cur = cur->next;
    }

    new_var = malloc(sizeof(*new_var));
    new_var->next = NULL;
    cur = new_var;
    cur->unk0 = arg0;
    new_var->unk4 = arg0->id;
    func_global_asm_807146E0((u8 *) arg0, &new_var->unk8, &new_var->unk9);
    cur->unkA = arg0->unk6;
    cur->unkB = arg0->codec;
    cur->unk10 = arg0->unk8;
    cur->unk11 = arg0->unk9;
    cur->unk12 = arg0->unkA;
    cur->unk13 = arg0->unkB;
    cur->unk14 = arg0->unkC;
    cur->unk15 = arg0->table;
    func_global_asm_807146F4((s16 *) arg0, (s16 *) &cur->unkC, (s16 *) &cur->unkE);
    cur->unk16 = arg0->image_count;
    cur->unk18 = -1;
    if (D_global_asm_807FDB00 != NULL) {
        tail->next = cur;
    } else {
        D_global_asm_807FDB00 = cur;
    }
    count = (cur->unk8 * cur->unk9) * cur->unk16;
    cur->unk1C = malloc(count * 8);
    for (i = 0; i < count; i++) {
        cur->unk1C[i].unk4 = -1;
    }

    cur->unk20 = &arg0->images[0];
}

void func_global_asm_80714944(s32 arg0) {
    D_global_asm_807FDB30 = arg0;
}

void func_global_asm_80714950(s32 arg0) {
    D_global_asm_807FDB2C = arg0;
}

void func_global_asm_8071495C(void) {
    D_global_asm_807FDB1D = 1;
}

void func_global_asm_8071496C(s16 arg0) {
    D_global_asm_807FDB1A = arg0;
}

void func_global_asm_8071497C(u16 arg0) {
    D_global_asm_807FDB34 = arg0;
}

void func_global_asm_8071498C(void *arg0) {
    D_global_asm_807FDB14 = arg0;
}

void func_global_asm_80714998(u8 arg0) {
    D_global_asm_807FDB1C = arg0;
}

void func_global_asm_807149A8(s16 arg0) {
    D_global_asm_807FDB3A = arg0;
}

void func_global_asm_807149B8(u8 arg0) {
    D_global_asm_807FDB18 = arg0;
}

void changeActorColor(u8 red, u8 green, u8 blue, u8 alpha) {
    D_global_asm_807FDB0C = red;
    D_global_asm_807FDB0D = green;
    D_global_asm_807FDB0E = blue;
    D_global_asm_807FDB0F = alpha;
}

void func_global_asm_807149FC(s32 arg0) {
    D_global_asm_807FDB10 = arg0;
}

void func_global_asm_80714A08(f32 arg0, f32 arg1) {
    D_global_asm_807FDB20 = arg0;
    D_global_asm_807FDB24 = arg1;
    D_global_asm_807FDB28 = 1;
}

void func_global_asm_80714A28(u16 arg0) {
    D_global_asm_807FDB36 = arg0;
}

void func_global_asm_80714A38(u8 arg0) {
   D_global_asm_807FDB36 |= arg0;
}

void func_global_asm_80714A58(s16 arg0) {
    D_global_asm_807FDB38 = arg0;
}

void func_global_asm_80714A68(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_global_asm_807FDB3C = arg0;
    D_global_asm_807FDB3E = arg1;
    D_global_asm_807FDB40 = arg2;
    D_global_asm_807FDB42 = arg3;
}

void func_global_asm_80714A9C(void) {
    D_global_asm_807FDB0F = 0;
    D_global_asm_807FDB10 = 1;
    D_global_asm_807FDB14 = 0;
    D_global_asm_807FDB18 = 0;
    D_global_asm_807FDB1C = 1;
    D_global_asm_807FDB1A = 0;
    D_global_asm_807FDB1D = 0;
    D_global_asm_807FDB28 = 0;
    D_global_asm_807FDB2C = 0;
    D_global_asm_807FDB30 = 0;
    D_global_asm_807FDB36 = 0;
    D_global_asm_807FDB38 = -1;
    D_global_asm_807FDB3C = D_global_asm_8074450C * 0xA;
    D_global_asm_807FDB3E = D_global_asm_8074450C * 0xA;
    D_global_asm_807FDB40 = D_global_asm_8074450C * 0x135;
    D_global_asm_807FDB42 = D_global_asm_8074450C * 0xE5;
    D_global_asm_807FDB3A = 0x258;
}

Struct80717D84 *func_global_asm_80714B84(void *sprite, f32 scale, s32 arg2, s32 boneIndex, u8 arg4) {
    f32 x, y, z;

    func_global_asm_806335B0(arg2, 1, boneIndex, &x, &y, &z);
    return func_global_asm_80714D08(sprite, scale, x, y, z, NULL, arg2, boneIndex, arg4);
}

Struct80717D84 *func_global_asm_80714C08(void *sprite, f32 scale, Actor *actor, s32 boneIndex, u8 arg4) {
    f32 x, y, z;

    getBonePosition(actor, boneIndex, &x, &y, &z);
    if (!(actor->object_properties_bitfield & 0x200) && (actor->animation_state != NULL) && (D_global_asm_807FDB36 & 0x80)) {
        func_global_asm_80714A38(0x40);
    }
    return func_global_asm_80714D08(sprite, scale, x, y, z, actor, 0, boneIndex, arg4);
}

Struct80717D84 *drawSpriteAtPosition(void* sprite, f32 scale, f32 x, f32 y, f32 z) {
    return func_global_asm_80714D08(sprite, scale, x, y, z, NULL, 0, 0, 0);
}

void func_global_asm_8071509C(Struct80717D84 *arg0);

Struct80717D84 *func_global_asm_80714D08(void *sprite, f32 scale, f32 x, f32 y, f32 z, Actor *actor, s32 arg6, s32 boneIndex, u8 arg8) {
    Struct80717D84 *sp2C;
    s32 i;
    s32 var_v0;
    Struct807FDB00 *var_s0;

    func_global_asm_80714778(sprite);
    var_s0 = D_global_asm_807FDB00;
    var_v0 = 0;
    while (!var_v0 && var_s0 != NULL) {
        if (sprite == var_s0->unk0) {
            var_v0 = 1;
        } else {
            var_s0 = var_s0->next;
        }
    }
    if (var_v0 == 0) {
        func_global_asm_80714A9C();
        return NULL;
    }
    sp2C = malloc(sizeof(Struct80717D84));
    if (D_global_asm_807FDB04 != NULL) {
        D_global_asm_807FDB08->unk39C = sp2C;
        sp2C->unk398 = D_global_asm_807FDB08;
    } else {
        D_global_asm_807FDB04 = sp2C;
        sp2C->unk398 = NULL;
    }
    D_global_asm_807FDB08 = sp2C;
    if (D_global_asm_807FDB1D != 0) {
        x *= 4.0f;
        y *= 4.0f;
        z *= 4.0f;
        scale *= 4.0f;
        D_global_asm_807FDB20 *= 4.0f;
        D_global_asm_807FDB24 *= 4.0f;
    }
    sp2C->unk340 = x;
    sp2C->unk344 = y;
    sp2C->unk348 = z;
    if (D_global_asm_807FDB28 != 0) {
        sp2C->unk360 = D_global_asm_807FDB20;
        sp2C->unk364 = D_global_asm_807FDB24;
    } else {
        sp2C->unk360 = scale;
        sp2C->unk364 = scale;
    }
    if (D_global_asm_807FDB0F != 0) {
        sp2C->unk36A = D_global_asm_807FDB0C; // red
        sp2C->unk36B = D_global_asm_807FDB0D; // green
        sp2C->unk36C = D_global_asm_807FDB0E; // blue
        sp2C->unk36D = D_global_asm_807FDB0F; // alpha
    } else {
        sp2C->unk36A = var_s0->unk10; // red
        sp2C->unk36B = var_s0->unk11; // green
        sp2C->unk36C = var_s0->unk12; // blue
        sp2C->unk36D = var_s0->unk13; // alpha
    }
    sp2C->unk36E = D_global_asm_807FDB18;
    sp2C->unk36F = D_global_asm_807FDB1D;
    sp2C->unk368 = D_global_asm_807FDB1A;
    sp2C->unk380 = var_s0->unk8 * var_s0->unk9;
    sp2C->unk334 = arg8;
    sp2C->unk338 = actor;
    sp2C->unk33C = arg6;
    sp2C->unk33E = boneIndex;
    sp2C->unk34E = D_global_asm_807FDB30;
    sp2C->unk350 = D_global_asm_807FDB1C;
    sp2C->unk351 = 0;
    sp2C->unk354 = D_global_asm_807FDB10;
    sp2C->unk358 = 0;
    sp2C->unk35C = D_global_asm_807FDB2C;
    if (D_global_asm_807FBB64 & 0x100) {
        sp2C->unk34C = 0x7D0;
    } else {
        sp2C->unk34C = D_global_asm_807FDB3A;
    }
    sp2C->unk330 = var_s0;
    sp2C->unk39C = 0;
    sp2C->unk328 = D_global_asm_807FDB14;
    sp2C->unk384 = 0;
    sp2C->unk388 = D_global_asm_807FDB38;
    sp2C->unk38A = -1;
    sp2C->unk38C = D_global_asm_807FDB36;
    sp2C->unk38E = D_global_asm_807FDB3C;
    sp2C->unk390 = D_global_asm_807FDB3E;
    sp2C->unk392 = D_global_asm_807FDB40;
    sp2C->unk394 = D_global_asm_807FDB42;
    for (i = 0; i < D_global_asm_80750AB4; i++) {
        sp2C->unk0[i].unk0[0] = malloc(0x200);
        sp2C->unk0[i].unk0[1] = malloc(0x200);
    }
    sp2C->unk20 = D_global_asm_80750AB4;
    func_global_asm_8071509C(sp2C);
    func_global_asm_80714A9C();
    return sp2C;
}

// Doable, close, regalloc
#if 1 // NMDRAFT func_global_asm_8071509C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_119370/func_global_asm_8071509C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8071509C(Struct80717D84 *arg0) {
    Struct80717D84_unk330 *temp_v0_2;
    s32 var_a3_43;
    s32 var_t2_28;
    s32 var_t4_42;
    s32 var_t5_46;
    s32 var_v1_4;
    void *temp_a2_68;
    void *temp_a2_84;
    void *var_a2_49;

    temp_v0_2 = arg0->unk330;
    var_v1_4 = 0;
    if (arg0->unk36F == 0) {
        var_t2_28 = (s32) -(temp_v0_2->unk9 * temp_v0_2->unkE) / 2;
    } else {
        var_t2_28 = (s32) (temp_v0_2->unk9 * temp_v0_2->unkE) / 2;
    }
    var_t4_42 = 0;
    if ((s32) temp_v0_2->unk9 > 0) {
        do {
            var_a3_43 = (s32) -(temp_v0_2->unk8 * temp_v0_2->unkC) / 2;
            var_t5_46 = 0;
            if ((s32) temp_v0_2->unk8 > 0) {
                var_a2_49 = arg0 + (var_v1_4 * 0x10) + 0x28;
                do {
                    M2C_FIELD(var_a2_49, s16 *, 0) = (s16) var_a3_43;
                    M2C_FIELD(var_a2_49, s16 *, 2) = (s16) var_t2_28;
                    M2C_FIELD(var_a2_49, s16 *, 4) = 0;
                    M2C_FIELD(var_a2_49, s16 *, 8) = 0;
                    M2C_FIELD(var_a2_49, s16 *, 0xA) = 0;
                    M2C_FIELD(var_a2_49, s16 *, 0x12) = (s16) var_t2_28;
                    M2C_FIELD(var_a2_49, s16 *, 0x14) = 0;
                    M2C_FIELD(var_a2_49, s16 *, 0x10) = (s16) (temp_v0_2->unkC + var_a3_43);
                    M2C_FIELD(var_a2_49, s16 *, 0x1A) = 0;
                    M2C_FIELD(var_a2_49, s16 *, 0x20) = (s16) var_a3_43;
                    M2C_FIELD(var_a2_49, s16 *, 0x18) = (s16) (temp_v0_2->unkC << 5);
                    temp_a2_68 = var_a2_49 + 0x20;
                    if (arg0->unk36F == 0) {
                        M2C_FIELD(temp_a2_68, s16 *, 2) = (s16) (temp_v0_2->unkE + var_t2_28);
                    } else {
                        M2C_FIELD(temp_a2_68, s16 *, 2) = (s16) (var_t2_28 - temp_v0_2->unkE);
                    }
                    M2C_FIELD(temp_a2_68, s16 *, 4) = 0;
                    M2C_FIELD(temp_a2_68, s16 *, 8) = 0;
                    temp_a2_84 = temp_a2_68 + 0x10;
                    M2C_FIELD(temp_a2_84, s16 *, -6) = (s16) (temp_v0_2->unkE << 5);
                    M2C_FIELD(temp_a2_68, s16 *, 0x10) = (s16) (temp_v0_2->unkC + var_a3_43);
                    if (arg0->unk36F == 0) {
                        M2C_FIELD(temp_a2_84, s16 *, 2) = (s16) (temp_v0_2->unkE + var_t2_28);
                    } else {
                        M2C_FIELD(temp_a2_84, s16 *, 2) = (s16) (var_t2_28 - temp_v0_2->unkE);
                    }
                    M2C_FIELD(temp_a2_84, s16 *, 4) = 0;
                    var_t5_46 += 1;
                    var_v1_4 = var_v1_4 + 2 + 1 + 1;
                    M2C_FIELD(temp_a2_84, s16 *, 8) = (s16) (temp_v0_2->unkC << 5);
                    var_a2_49 = temp_a2_84 + 0x10;
                    M2C_FIELD(var_a2_49, s16 *, -6) = (s16) (temp_v0_2->unkE << 5);
                    var_a3_43 += temp_v0_2->unkC;
                } while (var_t5_46 < (s32) temp_v0_2->unk8);
            }
            var_t4_42 += 1;
            if (arg0->unk36F == 0) {
                var_t2_28 += temp_v0_2->unkE;
            } else {
                var_t2_28 -= temp_v0_2->unkE;
            }
        } while (var_t4_42 < (s32) temp_v0_2->unk9);
    }
}
#endif

/*
void func_global_asm_8071509C(Struct80717D84 *arg0) {
    s32 vxa;
    s32 vya;
    s32 i;
    s32 j;
    Struct80717D84_unk330 *temp_v0;
    Vtx *v;
    s32 v_ctr;

    temp_v0 = arg0->unk330;
    vxa = -(temp_v0->unk8 * temp_v0->unkC) / 2;
    if (arg0->unk36F == 0) {
        vya = -(temp_v0->unk9 * temp_v0->unkE) / 2;
    } else {
        vya = (temp_v0->unk9 * temp_v0->unkE) / 2;
    }
    v_ctr = 0;
    v = &arg0->unk28;
    for (i = 0; i < temp_v0->unk9; i++) {
        for (j = 0; j < temp_v0->unk8; j++) {
            v[v_ctr].v.ob[0] = vxa;
            v[v_ctr].v.ob[1] = vya;
            v[v_ctr].v.ob[2] = 0;
            v[v_ctr].v.tc[0] = 0;
            v[v_ctr].v.tc[1] = 0;

            v[v_ctr + 1].v.ob[0] = temp_v0->unkC + vxa;
            v[v_ctr + 1].v.ob[1] = vya;
            v[v_ctr + 1].v.ob[2] = 0;
            v[v_ctr + 1].v.tc[0] = temp_v0->unkC * 32;
            v[v_ctr + 1].v.tc[1] = 0;

            v_ctr += 2;

            v[v_ctr].v.ob[0] = vxa;
            if (arg0->unk36F == 0) {
                v[v_ctr].v.ob[1] = temp_v0->unkE + vya;
            } else {
                v[v_ctr].v.ob[1] = vya - temp_v0->unkE;
            }
            v[v_ctr].v.ob[2] = 0;
            v[v_ctr].v.tc[0] = 0;
            v[v_ctr].v.tc[1] = temp_v0->unkE * 32;

            v_ctr++;

            v[v_ctr].v.ob[0] = temp_v0->unkC + vxa;
            if (arg0->unk36F == 0) {
                v[v_ctr].v.ob[1] = temp_v0->unkE + vya;
            } else {
                v[v_ctr].v.ob[1] = vya - temp_v0->unkE;
            }
            v[v_ctr].v.ob[2] = 0;
            v[v_ctr].v.tc[0] = temp_v0->unkC * 32;
            v[v_ctr].v.tc[1] = temp_v0->unkE * 32;

            v_ctr++;

            vxa += temp_v0->unkC;
        }
        if (arg0->unk36F == 0) {
            vya += temp_v0->unkE;
        } else {
            vya -= temp_v0->unkE;
        }
    }
}
*/


#if 1 // NMDRAFT func_global_asm_80715270
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_119370/func_global_asm_80715270.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80715270(s32 arg0) {
    u8 sp7B;
    Actor *temp_a0_57;
    M2C_UNK (*temp_v0_87)(Struct807FDB04 *, u8 *);
    Struct807FDB00 *var_s1_346;
    Struct807FDB04 *var_s2_5;
    s16 temp_v0_24;
    s32 temp_s7_7;
    s32 temp_t2_181;
    s32 temp_t3_144;
    s32 temp_v0_142;
    s32 temp_v0_352;
    s32 var_s0_101;
    s32 var_s0_166;
    s32 var_s0_201;
    s32 var_s0_250;
    s32 var_s0_364;
    s32 var_s1_102;
    s32 var_s1_167;
    s32 var_s1_202;
    s32 var_s2_366;
    s32 var_v1_371;
    u16 temp_v0_249;
    u8 temp_t6_316;
    u8 temp_v0_37;
    u8 temp_v1_165;
    void *temp_v0_113;
    void *temp_v0_205;
    void *temp_v0_296;
    void *temp_v0_376;
    s32 phi_v1_30;
    s32 phi_v1_36;

    var_s2_5 = D_global_asm_807FDB04;
    temp_s7_7 = arg0 & 0xFF;
    if (var_s2_5 != NULL) {
        do {
            temp_v0_24 = M2C_FIELD(var_s2_5, s16 *, 0x368);
            if (temp_v0_24 == 0) {
                var_s2_5->unk0[0x32C] = 0;
                var_s2_5->unk0[0x32D] = 0;
                var_s2_5->unk0[0x21] = 0;
                M2C_FIELD(M2C_FIELD(var_s2_5, void **, 0x330), u32 *, 0x18) = (u32) object_timer;
                temp_v0_37 = var_s2_5->unk0[0x334];
                M2C_FIELD(var_s2_5, u16 *, 0x38C) = (u16) (M2C_FIELD(var_s2_5, u16 *, 0x38C) & 0xFFEF);
                switch (temp_v0_37) {               /* irregular */
                case 1:
                    func_global_asm_806335B0((s32) M2C_FIELD(var_s2_5, s16 *, 0x33C), 1U, (s32) var_s2_5->unk33C[2], (f32 *) &var_s2_5->unk33C[4], (f32 *) &var_s2_5->unk33C[8], (f32 *) &var_s2_5->unk33C[0xC]);
                    break;
                case 2:
                    temp_a0_57 = var_s2_5->unk338;
                    if ((temp_a0_57->object_properties_bitfield & 0x200) || (temp_a0_57->animation_state == NULL)) {
                        getBonePosition(temp_a0_57, (s32) var_s2_5->unk33C[2], (f32 *) &var_s2_5->unk33C[4], (f32 *) &var_s2_5->unk33C[8], (f32 *) &var_s2_5->unk33C[0xC]);
                    } else {
                        M2C_FIELD(var_s2_5, u16 *, 0x38C) = (u16) (M2C_FIELD(var_s2_5, u16 *, 0x38C) | 0x10);
                    }
                    break;
                }
                sp7B = 0;
                if ((temp_s7_7 == 0) || (M2C_FIELD(var_s2_5, u16 *, 0x38C) & 1)) {
                    temp_v0_87 = M2C_FIELD(var_s2_5, M2C_UNK (**)(Struct807FDB04 *, u8 *), 0x328);
                    if (temp_v0_87 != NULL) {
                        temp_v0_87(var_s2_5, &sp7B);
                    }
                } else if (M2C_FIELD(var_s2_5, M2C_UNK (**)(Struct807FDB04 *, u8 *), 0x328) != NULL) {
                    var_s0_101 = 0;
                    var_s1_102 = 0;
                    if ((s32) D_global_asm_80750AB4 > 0) {
                        do {
                            if (*(character_change_array + var_s1_102) != 0) {
                                temp_v0_113 = var_s2_5 + (var_s0_101 << 7);
                                memcpy(temp_v0_113 + (D_global_asm_807444FC << 6) + 0x128, temp_v0_113 + ((D_global_asm_807444FC ^ 1) << 6) + 0x128, 0x40U);
                            }
                            var_s0_101 += 1;
                            var_s1_102 += 0x2F0;
                        } while (var_s0_101 < (s32) D_global_asm_80750AB4);
                    }
                    var_s2_5->unk0[0x32C] = 3;
                }
                if (M2C_FIELD(M2C_FIELD(var_s2_5, void **, 0x330), s16 *, 0x16) == M2C_FIELD(var_s2_5, s16 *, 0x34E)) {
                    temp_v0_142 = M2C_FIELD(var_s2_5, s32 *, 0x354);
                    M2C_FIELD(var_s2_5, s16 *, 0x34E) = 0;
                    temp_t3_144 = M2C_FIELD(var_s2_5, s32 *, 0x358) + 1;
                    M2C_FIELD(var_s2_5, s32 *, 0x358) = temp_t3_144;
                    if ((temp_v0_142 == temp_t3_144) && (temp_v0_142 != -1)) {
                        var_s2_5->unk0[0x32D] = 1;
                    }
                }
                if (sp7B != 0) {
                    var_s2_5->unk0[0x32D] = 1;
                }
                if (var_s2_5->unk0[0x32D] != 0) {
                    func_global_asm_80715908((Struct80717D84 *) var_s2_5);
                } else {
                    temp_v1_165 = D_global_asm_80750AB4;
                    var_s0_166 = 1;
                    var_s1_167 = 0x2F0;
                    phi_v1_30 = (s32) temp_v1_165;
                    phi_v1_36 = (s32) temp_v1_165;
                    if ((s32) temp_v1_165 >= 2) {
                        do {
                            if (*(character_change_array + var_s1_167) != 0) {
                                temp_t2_181 = D_global_asm_807444FC << 6;
                                memcpy(var_s2_5 + (var_s0_166 << 7) + temp_t2_181 + 0x128, var_s2_5 + temp_t2_181 + 0x128, 0x40U);
                                phi_v1_30 = (s32) D_global_asm_80750AB4;
                            }
                            var_s0_166 += 1;
                            var_s1_167 += 0x2F0;
                        } while (var_s0_166 < phi_v1_30);
                    }
                    if (var_s2_5->unk0[0x32C] != 3) {
                        var_s0_201 = 0;
                        if ((s32) temp_v1_165 > 0) {
                            var_s1_202 = 0;
                            do {
                                temp_v0_205 = character_change_array + var_s1_202;
                                if (M2C_FIELD(temp_v0_205, u8 *, 0) != 0) {
                                    func_global_asm_80715B30(var_s2_5 + (var_s0_201 << 7) + (D_global_asm_807444FC << 6) + 0x128, var_s2_5->unk0[0x32C], M2C_FIELD(var_s2_5, f32 *, 0x360), M2C_FIELD(var_s2_5, f32 *, 0x364), M2C_FIELD(temp_v0_205, f32 *, 0x21C), M2C_FIELD(temp_v0_205, f32 *, 0x220), M2C_FIELD(temp_v0_205, f32 *, 0x224), M2C_FIELD(var_s2_5, f32 *, 0x340), M2C_FIELD(var_s2_5, f32 *, 0x344), M2C_FIELD(var_s2_5, f32 *, 0x348), (u8) (s32) var_s2_5->unk33C[0x33]);
                                    phi_v1_36 = (s32) D_global_asm_80750AB4;
                                }
                                var_s0_201 += 1;
                                var_s1_202 += 0x2F0;
                            } while (var_s0_201 < phi_v1_36);
                        }
                        var_s2_5->unk0[0x32C] = 3;
                    }
                    if (var_s2_5->unk33C[0x33] == 0) {
                        temp_v0_249 = M2C_FIELD(var_s2_5, u16 *, 0x38C);
                        var_s0_250 = 1;
                        if (temp_v0_249 & 4) {
                            var_s0_250 = 4;
                            if (!(temp_v0_249 & 8)) {
                                var_s2_5->unk33C[0x4E] = func_global_asm_806531B8(M2C_FIELD(var_s2_5, f32 *, 0x340), M2C_FIELD(var_s2_5, f32 *, 0x344), M2C_FIELD(var_s2_5, f32 *, 0x348), 0);
                            }
                        }
                        func_global_asm_806303C4(NULL, 5U, (PropModel *) var_s2_5, M2C_FIELD(var_s2_5, f32 *, 0x340), M2C_FIELD(var_s2_5, f32 *, 0x344), M2C_FIELD(var_s2_5, f32 *, 0x348), (s16) (s32) M2C_FIELD(var_s2_5, s16 *, 0x34C), 0, 1U, -1, (u8) var_s0_250);
                    } else {
                        func_global_asm_806303C4(NULL, 5U, (PropModel *) var_s2_5, M2C_FIELD(var_s2_5, f32 *, 0x340), M2C_FIELD(var_s2_5, f32 *, 0x344), M2C_FIELD(var_s2_5, f32 *, 0x348), 0, 0, 1U, -1, 3U);
                    }
                    temp_v0_296 = M2C_FIELD(var_s2_5, void **, 0x330);
                    func_global_asm_80715A3C(M2C_FIELD(temp_v0_296, s16 **, 0x20), M2C_FIELD(temp_v0_296, u8 *, 0x15), M2C_FIELD(temp_v0_296, Struct80715A3C_arg2 **, 0x1C), M2C_FIELD(var_s2_5, s32 *, 0x380), (s32) M2C_FIELD(var_s2_5, s16 *, 0x34E), (void **) &var_s2_5->unk33C[0x34]);
                    if ((temp_s7_7 == 0) || (M2C_FIELD(var_s2_5, u16 *, 0x38C) & 1)) {
                        temp_t6_316 = var_s2_5->unk33C[0x15] + 1;
                        var_s2_5->unk33C[0x15] = temp_t6_316;
                        if (var_s2_5->unk33C[0x14] == (temp_t6_316 & 0xFF)) {
                            var_s2_5->unk33C[0x15] = 0;
                            M2C_FIELD(var_s2_5, s16 *, 0x34E) = (s16) (M2C_FIELD(var_s2_5, s16 *, 0x34E) + 1);
                        }
                    }
                }
                M2C_FIELD(var_s2_5, u16 *, 0x38C) = (u16) (M2C_FIELD(var_s2_5, u16 *, 0x38C) | 8);
            } else if ((temp_s7_7 == 0) || (M2C_FIELD(var_s2_5, u16 *, 0x38C) & 1)) {
                M2C_FIELD(var_s2_5, s16 *, 0x368) = (s16) (temp_v0_24 - 1);
            }
            var_s2_5 = var_s2_5->next;
        } while (var_s2_5 != NULL);
    }
    var_s1_346 = D_global_asm_807FDB00;
    if (var_s1_346 != NULL) {
        do {
            temp_v0_352 = var_s1_346->unk18;
            if (((u32) (object_timer - temp_v0_352) < 0xBU) && (temp_v0_352 != -1)) {
                var_s0_364 = 0;
                var_s2_366 = 0;
                var_v1_371 = var_s1_346->unk16 * var_s1_346->unk8 * var_s1_346->unk9;
                if (var_v1_371 > 0) {
                    do {
                        temp_v0_376 = var_s1_346->unk1C + var_s2_366;
                        if ((M2C_FIELD(temp_v0_376, s32 *, 4) != -1) && ((object_timer - var_s1_346->unk18) == 0xA)) {
                            func_global_asm_8066B434(M2C_FIELD(temp_v0_376, void **, 0), 0x319, 0x1F);
                            M2C_FIELD((var_s1_346->unk1C + var_s2_366), s32 *, 4) = -1;
                            var_v1_371 = var_s1_346->unk16 * var_s1_346->unk8 * var_s1_346->unk9;
                        }
                        var_s0_364 += 1;
                        var_s2_366 += 8;
                    } while (var_s0_364 < var_v1_371);
                }
            }
            var_s1_346 = var_s1_346->next;
        } while (var_s1_346 != NULL);
    }
}
#endif

void func_global_asm_80715908(Struct80717D84 *arg0);

void func_global_asm_8071586C(Actor *arg0) {
    Struct807FDB04 *var_s0;

    var_s0 = D_global_asm_807FDB04;
    while (var_s0 != NULL) {
        if (arg0 == var_s0->unk338) {
            func_global_asm_80715908(var_s0);
        }
        var_s0 = var_s0->next;
    }
}

void func_global_asm_807158C0(void) {
    Struct807FDB04 *temp_s1;
    Struct807FDB04 *var_s0;

    var_s0 = D_global_asm_807FDB04;
    while (var_s0 != NULL) {
        temp_s1 = var_s0->next;
        func_global_asm_80715908(var_s0);
        var_s0 = temp_s1;
    }
}

extern s32 D_80000310;

void func_global_asm_80715908(Struct80717D84 *arg0) {
    Struct80717D84 *temp_s1;
    Struct80717D84 *new_var;
    u8 sp3F;
    Struct80717D84 *temp_s0;
    s32 temp_v0;
    s32 var_s1;
    Struct80717D84_unk0 *var_s0;

    if (arg0->unk36F == 0) {
        if (arg0->unk38C & 4) {
            func_global_asm_80630588(0, (PropModel *) arg0, 4U, &sp3F);
        } else {
            func_global_asm_8062D26C((Actor *) arg0);
        }
    } else {
        func_global_asm_80630588(0, (PropModel *) arg0, 3U, &sp3F);
    }
    if (arg0->unk384 != NULL) {
        func_global_asm_8061134C(arg0->unk384);
    }
    var_s1 = 0;
    var_s0 = arg0->unk0;
    if (arg0->unk20 > 0) {
        do {
            func_global_asm_8061134C(var_s0->unk0[0]);
            func_global_asm_8061134C(var_s0->unk0[1]);
            var_s1 += 1;
            var_s0 += 1;
        } while (var_s1 < ((s32) arg0->unk20));
    }
    if (D_80000310 != 0x17D9) {
        temp_v0 = func_global_asm_806119A0();
        osSetTime(temp_v0);
    }
    temp_s0 = arg0->unk398;
    temp_s1 = arg0->unk39C;
    func_global_asm_8061134C(arg0);
    if (temp_s0 != NULL) {
        temp_s0->unk39C = temp_s1;
    } else {
        D_global_asm_807FDB04 = temp_s1;
    }
    if (temp_s1 != NULL) {
        new_var = temp_s1;
        new_var->unk398 = temp_s0;
        return;
    }
    D_global_asm_807FDB08 = temp_s0;
}

// Get pointer table file
void func_global_asm_80715A3C(s16 *arg0, u8 arg1, Struct80715A3C_arg2 *arg2, s32 arg3, s32 arg4, void **arg5) {
    s32 i;
    s32 new_var;
    u8 var_v0;
    void *temp_v0;

    new_var = arg3 * arg4;
    for (i = 0; i < arg3; i++) {
        if (arg2[new_var + i].unk4 == (-1)) {
            if (arg1) {
                var_v0 = 25; // Table 25
            } else {
                var_v0 = 7; // Table 7
            }
            temp_v0 = getPointerTableFile(var_v0, arg0[(arg3 * arg4) + i], 0U, 0U);
            arg5[i] = temp_v0;
            arg2[(arg3 * arg4) + i].unk0 = temp_v0;
        } else {
            arg5[i] = arg2[new_var + i].unk0;
        }
        arg2[(arg3 * arg4) + i].unk4 = arg4;
    }
}

void func_global_asm_80715B30(Mtx* arg0, u8 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, u8 arg10) {
    f32 var_f2;
    f32 var_f2_2;
    u8 pad3[0x108 - 0xFC];
    s32 var_t0; // f8
    f32 temp_f0;
    f32 spB4[4][4];
    f32 sp74[4][4];
    f32 temp;
    f32 sp30[4][4];

    if (arg10 == 0) {
        var_f2 = func_global_asm_80715E38(arg4, arg5, arg6, arg7, arg8, arg9);
        if (var_f2 < 0.1) {
            var_f2 = 1.0f;
        }
        temp_f0 = (arg5 - arg8) / var_f2;
        var_f2_2 = ABS(temp_f0);
        var_t0 = func_global_asm_80611E60(var_f2_2 * 65536.0) >> 4;
        if (temp_f0 >= 0.0f) {
            var_t0 = 0xFFF - var_t0;
        }
        if (arg1 != 2) {
            guScaleF(spB4, arg2, arg3, 0.0f);
        } else {
            guScaleF(spB4, 1.0f, 1.0f, 1.0f);
        }
        guRotateF(sp74, (var_t0 / 4095.0) * 360.0, 1.0f, 0.0f, 0.0f);
        guMtxCatF(spB4, sp74, spB4);
        temp = func_global_asm_80665E48(arg4, arg6, arg7, arg9) * 57.295776f;
        guRotateF(sp74, temp, 0.0f, 1.0f, 0.0f);
        guMtxCatF(spB4, sp74, spB4);
        guTranslateF(sp74, arg7, arg8, arg9);
        guMtxCatF(spB4, sp74, spB4);
    } else {
        if (arg1 != 2) {
            guScaleF(spB4, arg2, arg3, 0.0f);
        } else {
            guScaleF(spB4, 1.0f, 1.0f, 1.0f);
        }
        func_global_asm_80612CA0(sp74, D_global_asm_807FDB34);
        guMtxCatF(spB4, sp74, spB4);
        guTranslateF(sp74, arg7, arg8, arg9);
        guMtxCatF(spB4, sp74, spB4);
    }
    if ((arg1 == 1) || (arg1 == 2)) {
        guMtxF2L(spB4, sp30);
        guMtxCatL(arg0, sp30, arg0);
        return;
    }
    guMtxF2L(spB4, arg0);
}

f32 func_global_asm_80715E38(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 temp_f0;
    f32 temp_f16;
    f32 temp_f2;

    temp_f0 = arg0 - arg3;
    temp_f2 = arg1 - arg4;
    temp_f16 = arg2 - arg5;
    return sqrtf((temp_f0 * temp_f0) + (temp_f2 * temp_f2) + (temp_f16 * temp_f16));
}

// Displaylist stuff, rodata
extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;
extern u8 D_global_asm_807F6009;
extern u32 D_global_asm_807F600C;

Gfx * func_global_asm_80715E94(Struct80717D84* sprite, Gfx *dl, s16 arg2) {
    s32 i;
    u8 sp15B;
    u8 sp15A;
    u8 sp159;
    f32 sp154;
    f32 sp150;
    f32 sp14C;
    Gfx* temp_s0;
    
    sp154 = 1.0f;
    sp150 = 1.0f;
    sp14C = 1.0f;
    if (sprite->unk38C & 0x50) {
        return dl;
    }
    if ((((gPlayerPointer->control_state == 0x83) || (gPlayerPointer->control_state == 0x67)) && !(sprite->unk38C & 0x20)) || (((global_properties_bitfield & 0x100002) == 0x100002) && !(sprite->unk38C & 0x100))) {
        return dl;
    }
    if (arg2 == -1) {
        arg2 = sprite->unk38A;
    }
    if (sprite->unk388 != -1) {
        if (sprite->unk36F != 0) {
            if (!func_global_asm_806522CC(sprite->unk340 * 0.25, sprite->unk344 * 0.25, sprite->unk388)) {
                return dl;
            }
        } else {
            if (arg2 != sprite->unk388) {
                return dl;
            }
        }
    }
    temp_s0 = sprite->unk0[sprite->unk21++].unk0[D_global_asm_807444FC];
    gSPDisplayList(dl++, osVirtualToPhysical(temp_s0));
    gDPPipeSync(temp_s0++);
    gDPSetCycleType(temp_s0++, G_CYC_1CYCLE);
    gSPLoadGeometryMode(temp_s0++, 0);
    gDPSetColorDither(temp_s0++, G_CD_DISABLE);
    if (sprite->unk36E != 0) {
        gSPSetGeometryMode(temp_s0++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
        gDPSetRenderMode(temp_s0++, G_RM_ZB_CLD_SURF, G_RM_ZB_CLD_SURF2);
    } else {
        gSPSetGeometryMode(temp_s0++, G_SHADE | G_SHADING_SMOOTH);
        gDPSetRenderMode(temp_s0++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    }
    gSPTexture(temp_s0++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetCombineMode(temp_s0++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    if ((sprite->unk330->unk14 == 0) && (func_global_asm_80651B64(arg2) != 0)) {
        func_global_asm_8065C334(sprite->unk340, sprite->unk344, sprite->unk348, 0, &sp15B, &sp15A, &sp159, arg2);
        sp154 = (sp15B / 255.0);
        sp150 = (sp15A / 255.0);
        sp14C = (sp159 / 255.0);
    }
    gDPSetPrimColor(temp_s0++, 0, 0, sprite->unk36A * sp154, sprite->unk36B * sp150, sprite->unk36C * sp14C, sprite->unk36D);
    if (sprite->unk36F != 0) {
        gSPMatrix(temp_s0++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
        gSPMatrix(temp_s0++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        temp_s0 = func_global_asm_805FD030(temp_s0);
        if (sprite->unk388 == -1) {
            gDPSetScissor(temp_s0++, G_SC_NON_INTERLACE,
                sprite->unk38E,
                sprite->unk390,
                sprite->unk392,
                sprite->unk394
            );
        }
    }
    gSPMatrix(temp_s0++, osVirtualToPhysical(sprite->unk128[cc_player_index][D_global_asm_807444FC]), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    for (i = 0; i < sprite->unk380; i++) {
        if ((D_global_asm_807F6009 != 5) || (D_global_asm_807F600C != sprite->unk370[i])) {
            gDPPipeSync(temp_s0++);
            switch (sprite->unk330->unkB) {
                case 0:
                    gDPLoadTextureBlock_4b(temp_s0++, sprite->unk370[i],
                        sprite->unk330->unkA,
                        sprite->unk330->unkC, sprite->unk330->unkE,
    		            0,
                        G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                        G_TX_NOMASK, G_TX_NOMASK,
                        G_TX_NOLOD, G_TX_NOLOD    
                    );
                    break;
                case 1:
                    gDPLoadTextureBlock(temp_s0++, sprite->unk370[i],
                        sprite->unk330->unkA, G_IM_SIZ_8b,
                        sprite->unk330->unkC, sprite->unk330->unkE,
    		            0,
                        G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                        G_TX_NOMASK, G_TX_NOMASK,
                        G_TX_NOLOD, G_TX_NOLOD
                    );
                    break;
                case 2:
                    gDPLoadTextureBlock(temp_s0++, sprite->unk370[i],
                        sprite->unk330->unkA, G_IM_SIZ_16b,
                        sprite->unk330->unkC, sprite->unk330->unkE,
    		            0,
                        G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                        G_TX_NOMASK, G_TX_NOMASK,
                        G_TX_NOLOD, G_TX_NOLOD
                    );
                    break;
                case 3:
                    gDPLoadTextureBlock(temp_s0++, sprite->unk370[i],
                        sprite->unk330->unkA, G_IM_SIZ_32b,
                        sprite->unk330->unkC, sprite->unk330->unkE,
    		            0,
                        G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                        G_TX_NOMASK, G_TX_NOMASK,
                        G_TX_NOLOD, G_TX_NOLOD
                    );
                    break;
            }
            D_global_asm_807F600C = sprite->unk370[i];
        }
        gSPVertex(temp_s0++, osVirtualToPhysical(sprite->unk28 + (i << 2)), 4, 0);
        gSP2Triangles(temp_s0++, 0, 1, 3, 0, 0, 2, 3, 0);
    }
    gSPPopMatrix(temp_s0++, G_MTX_MODELVIEW);
    gDPPipeSync(temp_s0++);
    gDPSetColorDither(temp_s0++, G_CD_MAGICSQ);
    if (sprite->unk36F != 0) {
        gSPMatrix(temp_s0++, &D_2000000, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
        gSPMatrix(temp_s0++, &D_2000200, G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
        if (sprite->unk388 == -1) {
            gDPSetScissor(temp_s0++, G_SC_NON_INTERLACE,
                0,
                0,
                D_global_asm_80744490,
                D_global_asm_80744494
            );
        }
    }
    gDPPipeSync(temp_s0++);
    gSPEndDisplayList(temp_s0++);
    D_global_asm_807F6009 = 5;
    return dl;
}

void func_global_asm_80716F10(Struct80717D84 *arg0, s32 arg1) {
    f32 sp68[4][4];
    f32 sp28[4][4];
    guScaleF(sp68, arg0->unk360, arg0->unk364, 0.0f);
    guRotateF(sp28, arg0->unk35C, 0.0f, 0.0f, 1.0f);
    guMtxCatF(sp68, sp28, sp68);
    guMtxF2L(sp68, &arg0->unk128[0][D_global_asm_807444FC]);
    arg0->unk32C = 2;
}

typedef struct {
    f32 unk0;
    f32 unk4;
} Struct80717D84_unk384_80716FB4;

void func_global_asm_80716FB4(Struct80717D84 *arg0, s32 arg1) {
    f32 sp70[4][4];
    f32 sp30[4][4];
    Struct80717D84_unk384_80716FB4 *var_v1;

    if (arg0->unk384 == NULL) {
        arg0->unk384 = malloc(sizeof(Struct80717D84_unk384_80716FB4));
        arg0->unk384->unk0 = (func_global_asm_806119A0() % 36000U) / 100;
        arg0->unk384->unk4 = (func_global_asm_806119A0() % 400U) / 100;
    }
    var_v1 = arg0->unk384;
    var_v1->unk0 += var_v1->unk4;
    guScaleF(sp70, arg0->unk360, arg0->unk364, 0.0f);
    guRotateF(sp30, arg0->unk384->unk0, 0.0f, 0.0f, 1.0f);
    guMtxCatF(sp70, sp30, sp70);
    guMtxF2L(sp70, &arg0->unk128[0][D_global_asm_807444FC]);
    arg0->unk32C = 2;
}
