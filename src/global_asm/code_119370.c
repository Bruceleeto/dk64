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

void effectGridRegister(SpriteData *);
void effectResetState(void);

void effectResetLists(void) {
    D_global_asm_807FDB00 = NULL;
    D_global_asm_807FDB04 = NULL;
    D_global_asm_807FDB08 = 0;
    effectResetState();
}

s32 effectGridFindByTargetId(s32 arg0) {
    Struct807FDB00 *var_v1;

    var_v1 = D_global_asm_807FDB00;
    while (var_v1 != NULL) {
        if (arg0 == var_v1->unk4) {
            return (s32)var_v1->unk0;
        }
        var_v1 = var_v1->next;
    }
    return (s32)D_global_asm_807FDB00->unk0;
}

// TODO: Struct?
void effectGridGetByteDimensions(u8 *arg0, u8 *arg1, u8 *arg2) {
    *arg1 = arg0[4];
    *arg2 = arg0[5];
}

// TODO: Struct?
void effectGridGetCellDimensions(s16 *arg0, s16 *arg1, s16 *arg2) {
    *arg1 = arg0[7];
    *arg2 = arg0[8];
}

// TODO: Struct?
void effectGridGetScaledDimensions(u8 *arg0, s16 *arg1, s16 *arg2) {
    u8 pad1F;
    u8 pad1E;
    u8 pad1D;
    u8 pad1C;
    u8 sp1B;
    u8 sp1A;

    effectGridGetByteDimensions(arg0, &sp1B, &sp1A);
    effectGridGetCellDimensions((s16 *)arg0, arg1, arg2);
    *arg1 *= sp1B;
    *arg2 *= sp1A;
}

void effectGridRegister(SpriteData *arg0) {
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
    effectGridGetByteDimensions((u8 *) arg0, &new_var->unk8, &new_var->unk9);
    cur->unkA = arg0->unk6;
    cur->unkB = arg0->codec;
    cur->unk10 = arg0->unk8;
    cur->unk11 = arg0->unk9;
    cur->unk12 = arg0->unkA;
    cur->unk13 = arg0->unkB;
    cur->unk14 = arg0->unkC;
    cur->unk15 = arg0->table;
    effectGridGetCellDimensions((s16 *) arg0, (s16 *) &cur->unkC, (s16 *) &cur->unkE);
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

void effectSetStartFrame(s32 arg0) {
    D_global_asm_807FDB30 = arg0;
}

void effectSetSpeed(s32 arg0) {
    D_global_asm_807FDB2C = arg0;
}

void effectSetScreenSpace(void) {
    D_global_asm_807FDB1D = 1;
}

void effectSetStartDelay(s16 arg0) {
    D_global_asm_807FDB1A = arg0;
}

void effectSetScreenRotation(u16 arg0) {
    D_global_asm_807FDB34 = arg0;
}

void effectSetCallback(void *arg0) {
    D_global_asm_807FDB14 = arg0;
}

void effectSetFrameDelay(u8 arg0) {
    D_global_asm_807FDB1C = arg0;
}

void effectSetMaxDistance(s16 arg0) {
    D_global_asm_807FDB3A = arg0;
}

void effectSetDepth(u8 arg0) {
    D_global_asm_807FDB18 = arg0;
}

void changeActorColor(u8 red, u8 green, u8 blue, u8 alpha) {
    D_global_asm_807FDB0C = red;
    D_global_asm_807FDB0D = green;
    D_global_asm_807FDB0E = blue;
    D_global_asm_807FDB0F = alpha;
}

void effectSetDuration(s32 arg0) {
    D_global_asm_807FDB10 = arg0;
}

void effectSetScale(f32 arg0, f32 arg1) {
    D_global_asm_807FDB20 = arg0;
    D_global_asm_807FDB24 = arg1;
    D_global_asm_807FDB28 = 1;
}

void effectSetFlags(u16 arg0) {
    D_global_asm_807FDB36 = arg0;
}

void effectFlagsOr(u8 arg0) {
   D_global_asm_807FDB36 |= arg0;
}

void effectSetChunkFilter(s16 arg0) {
    D_global_asm_807FDB38 = arg0;
}

void effectSetBounds(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_global_asm_807FDB3C = arg0;
    D_global_asm_807FDB3E = arg1;
    D_global_asm_807FDB40 = arg2;
    D_global_asm_807FDB42 = arg3;
}

void effectResetState(void) {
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

Struct80717D84 *effectCreateAtModelNode(void *sprite, f32 scale, s32 arg2, s32 boneIndex, u8 arg4) {
    f32 x, y, z;

    modelSlotGetNodePos(arg2, 1, boneIndex, &x, &y, &z);
    return effectCreate(sprite, scale, x, y, z, NULL, arg2, boneIndex, arg4);
}

Struct80717D84 *effectCreateAtActorBone(void *sprite, f32 scale, Actor *actor, s32 boneIndex, u8 arg4) {
    f32 x, y, z;

    getBonePosition(actor, boneIndex, &x, &y, &z);
    if (!(actor->object_properties_bitfield & 0x200) && (actor->animation_state != NULL) && (D_global_asm_807FDB36 & 0x80)) {
        effectFlagsOr(0x40);
    }
    return effectCreate(sprite, scale, x, y, z, actor, 0, boneIndex, arg4);
}

Struct80717D84 *drawSpriteAtPosition(void* sprite, f32 scale, f32 x, f32 y, f32 z) {
    return effectCreate(sprite, scale, x, y, z, NULL, 0, 0, 0);
}

void effectBuildGridVertices(Struct80717D84 *arg0);

Struct80717D84 *effectCreate(void *sprite, f32 scale, f32 x, f32 y, f32 z, Actor *actor, s32 arg6, s32 boneIndex, u8 arg8) {
    Struct80717D84 *sp2C;
    s32 i;
    s32 var_v0;
    Struct807FDB00 *var_s0;

    effectGridRegister(sprite);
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
        effectResetState();
        return NULL;
    }
    sp2C = malloc(sizeof(Struct80717D84));
    if (D_global_asm_807FDB04 != NULL) {
        D_global_asm_807FDB08->unk39C = sp2C;
        sp2C->unk398 = D_global_asm_807FDB08;
    } else {
        D_global_asm_807FDB04 = (Struct807FDB04 *)sp2C;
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
    sp2C->unk330 = (Struct80717D84_unk330 *)var_s0;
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
    effectBuildGridVertices(sp2C);
    effectResetState();
    return sp2C;
}

// Doable, close, regalloc
#if !defined(NONMATCHING) || defined(NMOFF_effectBuildGridVertices)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_119370/effectBuildGridVertices.s")
#else
// C: imported/global_asm/effectBuildGridVertices.c (tools/import_fn.py)
#endif

/*
void effectBuildGridVertices(Struct80717D84 *arg0) {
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


#if !defined(NONMATCHING) || defined(NMOFF_effectUpdateAll)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_119370/effectUpdateAll.s")
#else
// C: imported/global_asm/effectUpdateAll.c (tools/import_fn.py)
#endif

void effectFreeAndUnlink(Struct80717D84 *arg0);

void effectFreeByOwner(Actor *arg0) {
    Struct807FDB04 *var_s0;

    var_s0 = D_global_asm_807FDB04;
    while (var_s0 != NULL) {
        if (arg0 == var_s0->unk338) {
            effectFreeAndUnlink((Struct80717D84 *)var_s0);
        }
        var_s0 = var_s0->next;
    }
}

void effectFreeAll(void) {
    Struct807FDB04 *temp_s1;
    Struct807FDB04 *var_s0;

    var_s0 = D_global_asm_807FDB04;
    while (var_s0 != NULL) {
        temp_s1 = var_s0->next;
        effectFreeAndUnlink((Struct80717D84 *)var_s0);
        var_s0 = temp_s1;
    }
}

extern s32 D_80000310;

void effectFreeAndUnlink(Struct80717D84 *arg0) {
    Struct80717D84 *temp_s1;
    Struct80717D84 *new_var;
    u8 sp3F;
    Struct80717D84 *temp_s0;
    s32 temp_v0;
    s32 var_s1;
    Struct80717D84_unk0 *var_s0;

    if (arg0->unk36F == 0) {
        if (arg0->unk38C & 4) {
            renderEntryRemove(0, (PropModel *) arg0, 4U, &sp3F);
        } else {
            renderEntryPurgeObject((Actor *) arg0);
        }
    } else {
        renderEntryRemove(0, (PropModel *) arg0, 3U, &sp3F);
    }
    if (arg0->unk384 != NULL) {
        heapFreeDeferred(arg0->unk384);
    }
    var_s1 = 0;
    var_s0 = arg0->unk0;
    if (arg0->unk20 > 0) {
        do {
            heapFreeDeferred(var_s0->unk0[0]);
            heapFreeDeferred(var_s0->unk0[1]);
            var_s1 += 1;
            var_s0 += 1;
        } while (var_s1 < ((s32) arg0->unk20));
    }
    if (D_80000310 != 0x17D9) {
        temp_v0 = randomLcgNext();
        osSetTime(temp_v0);
    }
    temp_s0 = arg0->unk398;
    temp_s1 = arg0->unk39C;
    heapFreeDeferred(arg0);
    if (temp_s0 != NULL) {
        temp_s0->unk39C = temp_s1;
    } else {
        D_global_asm_807FDB04 = (Struct807FDB04 *)temp_s1;
    }
    if (temp_s1 != NULL) {
        new_var = temp_s1;
        new_var->unk398 = temp_s0;
        return;
    }
    D_global_asm_807FDB08 = temp_s0;
}

// Get pointer table file
void effectLoadFrameAssets(s16 *arg0, u8 arg1, Struct80715A3C_arg2 *arg2, s32 arg3, s32 arg4, void **arg5) {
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

void effectComputeTransformMatrix(Mtx* arg0, u8 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, u8 arg10) {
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
        var_f2 = distance3D(arg4, arg5, arg6, arg7, arg8, arg9);
        if (var_f2 < 0.1) {
            var_f2 = 1.0f;
        }
        temp_f0 = (arg5 - arg8) / var_f2;
        var_f2_2 = ABS(temp_f0);
        var_t0 = mathAsinFixed(var_f2_2 * 65536.0) >> 4;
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
        temp = mathAngleBetweenPointsRad(arg4, arg6, arg7, arg9) * 57.295776f;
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
        matrixMakeRotationZ(sp74, D_global_asm_807FDB34);
        guMtxCatF(spB4, sp74, spB4);
        guTranslateF(sp74, arg7, arg8, arg9);
        guMtxCatF(spB4, sp74, spB4);
    }
    if ((arg1 == 1) || (arg1 == 2)) {
        guMtxF2L(spB4, (Mtx *)sp30);
        guMtxCatL(arg0, (Mtx *)sp30, arg0);
        return;
    }
    guMtxF2L(spB4, arg0);
}

f32 distance3D(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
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

Gfx * effectGridBuildDisplayList(Struct80717D84* sprite, Gfx *dl, s16 arg2) {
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
            if (!mapChunkContainsPoint(sprite->unk340 * 0.25, sprite->unk344 * 0.25, sprite->unk388)) {
                return dl;
            }
        } else {
            if (arg2 != sprite->unk388) {
                return dl;
            }
        }
    }
    temp_s0 = (Gfx *)sprite->unk0[sprite->unk21++].unk0[D_global_asm_807444FC];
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
    if ((sprite->unk330->unk14 == 0) && (mapChunkIsInUse(arg2) != 0)) {
        lightSampleColorAtPosition(sprite->unk340, sprite->unk344, sprite->unk348, 0, &sp15B, &sp15A, &sp159, arg2);
        sp154 = (sp15B / 255.0);
        sp150 = (sp15A / 255.0);
        sp14C = (sp159 / 255.0);
    }
    gDPSetPrimColor(temp_s0++, 0, 0, sprite->unk36A * sp154, sprite->unk36B * sp150, sprite->unk36C * sp14C, sprite->unk36D);
    if (sprite->unk36F != 0) {
        gSPMatrix(temp_s0++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
        gSPMatrix(temp_s0++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        temp_s0 = gfxInit2DDisplayList(temp_s0);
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

void effectZRotationMatrixUpdate(Struct80717D84 *arg0, s32 arg1) {
    f32 sp68[4][4];
    f32 sp28[4][4];
    guScaleF(sp68, arg0->unk360, arg0->unk364, 0.0f);
    guRotateF(sp28, arg0->unk35C, 0.0f, 0.0f, 1.0f);
    guMtxCatF(sp68, sp28, sp68);
    guMtxF2L(sp68, (Mtx *)&arg0->unk128[0][D_global_asm_807444FC]);
    arg0->unk32C = 2;
}

typedef struct {
    f32 unk0;
    f32 unk4;
} Struct80717D84_unk384_80716FB4;

void effectZSpinMatrixUpdate(Struct80717D84 *arg0, s32 arg1) {
    f32 sp70[4][4];
    f32 sp30[4][4];
    Struct80717D84_unk384_80716FB4 *var_v1;

    if (arg0->unk384 == NULL) {
        arg0->unk384 = malloc(sizeof(Struct80717D84_unk384_80716FB4));
        arg0->unk384->unk0 = (randomLcgNext() % 36000U) / 100;
        arg0->unk384->unk4 = (randomLcgNext() % 400U) / 100;
    }
    var_v1 = (Struct80717D84_unk384_80716FB4 *)arg0->unk384;
    var_v1->unk0 += var_v1->unk4;
    guScaleF(sp70, arg0->unk360, arg0->unk364, 0.0f);
    guRotateF(sp30, arg0->unk384->unk0, 0.0f, 0.0f, 1.0f);
    guMtxCatF(sp70, sp30, sp70);
    guMtxF2L(sp70, (Mtx *)&arg0->unk128[0][D_global_asm_807444FC]);
    arg0->unk32C = 2;
}
