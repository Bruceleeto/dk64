#include "common.h"


#if 1 // NMDRAFT func_global_asm_80674B90
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_79890/func_global_asm_80674B90.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern u8 D_global_asm_807FB606;

u8 func_global_asm_80674B90(Actor *arg0, Actor *arg1, f32 *arg2, f32 *arg3) {
    ActorCollision *spC4;
    LedgeInfo *spA0;
    u8 sp8F;
    u8 sp8E;
    s16 *sp74;
    ActorCollision *temp_t8_143;
    LedgeInfo8C *var_s0_80;
    f32 temp_f22_38;
    f32 temp_f24_39;
    f32 temp_f26_41;
    s32 temp_a0_82;
    s32 temp_f18_68;
    s32 temp_f6_70;
    s32 temp_v1_84;
    s32 var_s2_58;
    s32 var_v0_78;
    void *var_s1_55;

    sp8E = 0;
    sp8F = 0;
    D_global_asm_807FB606 = 0;
    spC4 = arg0->collision_queue_pointer;
    spA0 = arg0->ledge_info_pointer;
    func_global_asm_80671880(arg0, 1);
    if (func_global_asm_8067AF44(arg1) == 0) {
        return 0U;
    }
    temp_f22_38 = arg1->position.f[0];
    temp_f24_39 = arg1->position.f[1];
    temp_f26_41 = arg1->position.f[2];
    if (spC4 != NULL) {
loop_4:
        if ((spC4->unk0 == 0x8000) && (arg1 == spC4->collisionSource)) {
            var_s1_55 = spC4->unk10;
            sp8F = 1;
            var_s2_58 = 0;
            if ((s32) spC4->unkC > 0) {
                sp74 = &arg1->unkF6;
                temp_f18_68 = (s32) (temp_f26_41 * 8.0f);
                temp_f6_70 = (s32) (temp_f22_38 * 8.0f);
                do {
                    var_v0_78 = M2C_FIELD(var_s1_55, s32 *, 0x14) - 1;
                    var_s0_80 = spA0->unk8C;
                    if (var_v0_78 != 0) {
                        temp_a0_82 = -(var_v0_78 & 3);
                        temp_v1_84 = temp_a0_82 + var_v0_78;
                        if (temp_a0_82 != 0) {
                            do {
                                var_v0_78 -= 1;
                                var_s0_80 = var_s0_80->next;
                            } while (temp_v1_84 != var_v0_78);
                            if (var_v0_78 != 0) {
                                goto loop_12;
                            }
                        } else {
                            do {
loop_12:
                                var_v0_78 -= 4;
                                var_s0_80 = var_s0_80->next->next->next->next;
                            } while (var_v0_78 != 0);
                        }
                    }
                    if (func_global_asm_80674ADC(temp_f6_70, (s32) (temp_f24_39 * 8.0f), temp_f18_68, (s32) (M2C_FIELD(var_s1_55, f32 *, 0) * 8.0f), var_s0_80->unk10, var_s0_80->unk14, var_s0_80->unk18, var_s0_80->unk1C) != 0) {
                        sp8E = 1;
                        func_global_asm_80675478((Struct80675478_arg0 *) arg0, (Struct80675478_arg1 *) var_s1_55, arg2, arg3);
                    }
                    func_global_asm_806755A8(temp_f6_70, temp_f18_68, var_s0_80->unk10, var_s0_80->unk18, (s32) &arg1->unkF4, (s32) sp74);
                    arg1->unkFC = 1;
                    arg1->unkFD = 1;
                    var_s2_58 += 1;
                    var_s1_55 += 0x1C;
                } while (var_s2_58 < (s32) spC4->unkC);
            }
        }
        temp_t8_143 = spC4->next;
        spC4 = temp_t8_143;
        if ((temp_t8_143 != NULL) && (sp8F == 0)) {
            goto loop_4;
        }
    }
    if (D_global_asm_807FB606 != 0) {
        arg1->unk64 |= 0x100;
    }
    return sp8E;
}
#endif

typedef struct Struct80675478_node {
    u8 unk0[0x20 - 0x0];
    u32 unk20;
    u8 unk24[0x28 - 0x24];
    struct Struct80675478_node *unk28;
} Struct80675478_node;

typedef struct {
    u8 unk0[0x70 - 0x0];
    Mtx *unk70;
    Mtx *unk74[2];
    u8 unk7C[0x8C - 0x7C];
    Struct80675478_node *unk8C;
} Struct80675180_arg0;

typedef struct {
    u8 unk0[0x140 - 0x0];
    Struct80675180_arg0 *unk140;
} Struct80675478_arg0;

typedef struct {
    u8 unk0[0x4 - 0x0];
    f32 unk4;
    f32 unk8;
    f32 unkC;
    u8 unk10[0x14 - 0x10];
    s32 unk14;
} Struct80675478_arg1;

typedef struct Struct_806752D4 Struct806752D4;

struct Struct_806752D4 {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    Struct806752D4 *next;
};

extern Struct806752D4 *D_global_asm_807FB620;
extern Struct806752D4 *D_global_asm_807FB624;
extern s32 D_global_asm_807FB628;

void func_global_asm_80671880(Actor *arg0, s32 arg1);
s32 func_global_asm_80674ADC(s32, s32, s32, s32, s32, s32, s32, s32);
void func_global_asm_80675180(LedgeInfo *arg0, f32 arg1, f32 arg2, f32 arg3, LedgeInfo8C *arg4, f32 *arg5, f32 *arg6, f32 *arg7);

void func_global_asm_80674E14(Actor *arg0) {
    s32 i;
    Actor *other;
    LedgeInfo *otherLedge;
    LedgeInfo8C *myNode;
    LedgeInfo8C *otherNode;
    s32 myZ;
    s32 myR;
    s32 myIdx;
    s32 otherIdx;
    u8 alreadyPaired;
    s32 myX;
    LedgeInfo *myLedge;
    s32 myY;
    f32 localX;
    f32 localY;
    f32 localZ;
    f32 dist;
    u16 myMask;
    u16 otherMask;

    myLedge = arg0->ledge_info_pointer;
    myX = myLedge->unk0, myY = myLedge->unk4, myZ = myLedge->unk8, myR = myLedge->unkC;
    for (i = 0; i < D_global_asm_807FBB34; ++i) {
        D_global_asm_807FB620 = NULL;
        D_global_asm_807FB624 = NULL;
        D_global_asm_807FB628 = 0;
        other = D_global_asm_807FB930[i].unk0;
        alreadyPaired = FALSE;
        otherLedge = other->ledge_info_pointer;
        if (other->unk114 && (other->object_properties_bitfield & 0x40)) {
            if (func_global_asm_80679010(other, arg0)) {
                alreadyPaired = TRUE;
            }
        }
        if (arg0->object_properties_bitfield & 0x80) {
            if (func_global_asm_80679010(arg0, other)) {
                alreadyPaired = TRUE;
            }
        }
        if (!(other->object_properties_bitfield & 0x2000)
            && (myLedge != otherLedge)
            && (other->noclip_byte != 1)
            && (other->object_properties_bitfield & 0x10)
            && !alreadyPaired
            && func_global_asm_80674ADC(myX, myY, myZ, myR, otherLedge->unk0, otherLedge->unk4, otherLedge->unk8, otherLedge->unkC)) {
            func_global_asm_80671880(arg0, 0);
            myIdx = 1;
            func_global_asm_80671880(other, 0);
            myNode = myLedge->unk8C;
            while (myNode) {
                if (myNode->unk26 && !(myNode->unk27 & 8)) {
                    otherNode = otherLedge->unk8C;
                    otherIdx = 1;
                    while (otherNode) {
                        if (otherNode->unk26 && !(otherNode->unk27 & 8)) {
                            if (func_global_asm_80674ADC(myNode->unk10, myNode->unk14, myNode->unk18, myNode->unk1C, otherNode->unk10, otherNode->unk14, otherNode->unk18, otherNode->unk1C)) {
                                myMask = ~myNode->unk24;
                                otherMask = ~otherNode->unk24;
                                if ((myMask & other->interactable) && (otherMask & arg0->interactable)) {
                                    dist = func_global_asm_80675234(myX, myY, myZ, otherNode->unk10, otherNode->unk14, otherNode->unk18, otherNode->unk1C);
                                    func_global_asm_80675180(otherLedge, arg0->x_position, arg0->y_position, arg0->z_position, otherNode, &localX, &localY, &localZ);
                                    func_global_asm_806752D4(arg0->unk54, dist, localX, localY, localZ, myIdx, otherIdx);
                                }
                            }
                        }
                        otherNode = otherNode->next;
                        otherIdx++;
                    }
                }
                myNode = myNode->next;
                myIdx++;
            }
        }
        if (D_global_asm_807FB620) {
            func_global_asm_80675380(arg0, other);
        }
    }
}

void func_global_asm_80675180(LedgeInfo *arg0, f32 arg1, f32 arg2, f32 arg3, LedgeInfo8C *arg4, f32 *arg5, f32 *arg6, f32 *arg7) {
    f32 sp70[4][4];
    f32 sp30[4][4];
    Mtx* temp = arg0->unk74[D_global_asm_807444FC];

    if (arg4->unk20 == -1) {
        memcpy(sp70, arg0->unk70, 0x40);
    } else {
        guMtxL2F(sp70, &temp[arg4->unk20 / sizeof(Mtx)]);
    }
    func_global_asm_8062FF10(sp30, sp70);
    guMtxXFMF(sp30, arg1, arg2, arg3, arg5, arg6, arg7);
}

f32 func_global_asm_80675234(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    f32 temp_f0;
    f32 temp_f14;
    f32 temp_f2;
    f32 var_f12;

    temp_f0 = arg0 - arg3;
    temp_f2 = arg1 - arg4;
    temp_f14 = arg2 - arg5;
    var_f12 = sqrtf(SQ(temp_f0) + SQ(temp_f2) + SQ(temp_f14)) - arg6;
    if (var_f12 < 0.0) {
        var_f12 = 0.0f;
    }
    return var_f12 / 8;
}

void func_global_asm_806752D4(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6) {
    Struct806752D4 *temp_v0;

    temp_v0 = malloc(sizeof(Struct806752D4));
    temp_v0->unk0 = arg1;
    temp_v0->unk4 = arg2;
    temp_v0->unk8 = arg3;
    temp_v0->unkC = arg4;
    temp_v0->unk10 = arg5;
    temp_v0->unk14 = arg6;
    temp_v0->unk18 = arg0;
    temp_v0->next = NULL;
    if (D_global_asm_807FB620 != NULL) {
        D_global_asm_807FB624->next = temp_v0;
    } else {
        D_global_asm_807FB620 = temp_v0;
    }
    D_global_asm_807FB624 = temp_v0;
    D_global_asm_807FB628++;
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Struct80675380;

void func_global_asm_80675380(Actor *arg0, Actor *arg1) {
    Struct80675380 *var_s1;
    Struct806752D4 *var_s0;
    Struct806752D4 *temp_s3;
    s32 i;

    var_s1 = malloc(D_global_asm_807FB628 * sizeof(Struct80675380));
    var_s0 = D_global_asm_807FB620;
    for (i = 0; i < D_global_asm_807FB628; i++) {
        var_s1[i].unk0 = var_s0->unk0;
        var_s1[i].unk4 = var_s0->unk4;
        var_s1[i].unk8 = var_s0->unk8;
        var_s1[i].unkC = var_s0->unkC;
        var_s1[i].unk10 = var_s0->unk10;
        var_s1[i].unk14 = var_s0->unk14;
        var_s1[i].unk18 = var_s0->unk18;
        temp_s3 = var_s0->next;
        free(var_s0);
        var_s0 = temp_s3;
    }
    func_global_asm_80679200(arg1, arg0, 0x8000, 0, D_global_asm_807FB628, var_s1);
}

void func_global_asm_80675478(Struct80675478_arg0 *arg0, Struct80675478_arg1 *arg1, f32 *arg2, f32 *arg3) {
    Struct80675180_arg0 *temp_t0;
    s32 var_v1;
    u32 temp_v1;
    f32 sp4C[4][4];
    Struct80675478_node *var_v0;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    Mtx *temp;

    temp_t0 = arg0->unk140;
    var_v1 = arg1->unk14 - 1;
    var_v0 = temp_t0->unk8C;
    while (var_v1 != 0) {
        var_v0 = var_v0->unk28;
        var_v1 -= 1;
    }

    temp = temp_t0->unk74[D_global_asm_807444FC ^ 1];
    temp_v1 = var_v0->unk20;
    if (temp_v1 == -1) {
        memcpy(sp4C, temp_t0->unk70, 0x40);
        guMtxXFMF(sp4C, arg1->unk4, arg1->unk8, arg1->unkC, &sp44, &sp40, &sp3C);
    } else {
        guMtxXFML(&temp[temp_v1 >> 6], arg1->unk4, arg1->unk8, arg1->unkC, &sp44, &sp40, &sp3C);
    }
    *arg2 = sp44;
    *arg3 = sp3C;
}

s32 func_global_asm_806742C0(s16, s16, s32, s32);

void func_global_asm_806755A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 var_v1;
    s32 pad;
    f32 temp_f0;
    s16 sp32;
    s32 var_t0;
    s32 var_v0;

    var_t0 = arg2 - arg0;
    var_v0 = ABS(arg2 - arg0);
    if (var_v0 < 0x2711) {
        var_v1 = arg3 - arg1;
        if ((ABS(var_v1)) < 0x2711) {
            temp_f0 = sqrtf((var_t0 * var_t0) + (var_v1 * var_v1));
            if (temp_f0 != 0.0) {
                if (var_t0 >= 0) {
                    if (var_v1 >= 0) {
                        sp32 = func_global_asm_80611E60((var_t0 * 65535.9) / temp_f0) >> 4;
                    }
                }
                if (var_t0 >= 0) {
                    if (var_v1 < 0) {
                        sp32 = (func_global_asm_80611E60(((arg1 - arg3) * 65535.9) / temp_f0) >> 4) + 0x400;
                    }
                }
                if (var_t0 < 0) {
                    if (var_v1 < 0) {
                        sp32 = (func_global_asm_80611E60(((arg0 - arg2) * 65535.9) / temp_f0) >> 4) + 0x800;
                    }
                }
                if (var_t0 < 0) {
                    if (var_v1 >= 0) {
                        sp32 = (func_global_asm_80611E60((var_v1 * 65535.9) / temp_f0) >> 4) + 0xC00;
                    }
                }
                func_global_asm_806742C0(sp32 + 0x400, sp32 - 0x400, arg4, arg5);
            }
        }
    }
}
