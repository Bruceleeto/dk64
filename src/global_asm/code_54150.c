#include "common.h"


#if !defined(NONMATCHING) || defined(NMOFF_modelSlotAllocAnimBuffers)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_54150/modelSlotAllocAnimBuffers.s")
#else
// C: imported/global_asm/modelSlotAllocAnimBuffers.c (tools/import_fn.py)
#endif

s32 modelSlotDataSize(s16 arg0) {
    Prop_unk24 *temp_v1;

    temp_v1 = D_global_asm_807F6000[arg0].unk24;
    return *(s32 *) (temp_v1->unk68 + (s32) temp_v1);
}

s32 modelSlotTransformBoundsAndNodes(s16, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);

typedef struct {
    void *unk0;
    void *unk4;
} Prop_unk78_8064F6F8;

void modelSlotCopyData(void *arg0, s16 arg1) {
    Prop_unk24 *pad;
    Prop_unk78_8064F6F8 *sp68;
    u32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;

    pad = D_global_asm_807F6000[arg1].unk24;
    sp68 = (Prop_unk78_8064F6F8 *)D_global_asm_807F6000[arg1].unk78;
    sp64 = *(s32 *) (pad->unk68 + (s32) pad);
    memcpy(sp68->unk0, arg0, sp64);
    memcpy(sp68->unk4, arg0, sp64);
    modelSlotGetTransformVectors(arg1, &sp60, &sp5C, &sp58, &sp54, &sp50, &sp4C, &sp48, &sp44, 0);
    modelSlotTransformBoundsAndNodes(arg1, sp60, sp5C, sp58, sp54, sp50, sp4C, sp48, sp44, 0, 0, 0, 0, 1);
}

void modelSlotFree(Prop_unk78 *arg0) {
    if (arg0) {
        // TODO: Hmm...
        heapFreeDeferred((void *)(*((s32*)&arg0->unk0)));
        heapFreeDeferred((void *)(*((s32*)&arg0->unk4)));
        mtxCopyQueueCancelGroup(arg0);
        free(arg0);
    }
}

extern s32 D_global_asm_807F6BE0;
extern s32 D_global_asm_807F6BE4;
extern Prop_unk78 *D_global_asm_807F6BE8;
extern u8 D_global_asm_807F6BEC;

typedef struct Struct8064F84C {
    s32 unk0[2];
    s32 unk8;
    u8 padC[0x14 - 0xC];
    s16 unk14;
    u8 unk16;
} Struct8064F84C;

u8 modelSlotStepAnimations(s16 arg0) {
    Struct8064F84C *temp_s6;
    Struct8064F84C *var_s0;
    s32 var_s1;

    temp_s6 = (Struct8064F84C *)D_global_asm_807F6000[hashTableLookup((s32) arg0)].unk78;
    D_global_asm_807F6BEC = 0;
    if (temp_s6 != NULL) {
        var_s1 = 0;
        D_global_asm_807F6BE0 = temp_s6->unk0[D_global_asm_807444FC];
        var_s0 = temp_s6;
        D_global_asm_807F6BE4 = temp_s6->unk0[D_global_asm_807444FC ^ 1];
        D_global_asm_807F6BE8 = (Prop_unk78 *)temp_s6;
        do {
            if (var_s0->unk16 == 1) {
                modelAnimEntryStep((s32) &var_s0->unk8);
                D_global_asm_807F6BEC = 1;
            }
            var_s1 += 0x14;
            var_s0 = (Struct8064F84C *)&var_s0->unk14;
        } while (var_s1 != 0xC8);
        mtxCopyQueueFlush((Prop_unk78 *)temp_s6);
    }
    return D_global_asm_807F6BEC;
}

void modelAnimEntryBuildNodeMatrices(Struct807FDB00 *arg0);

void modelAnimEntryStep(s32 arg0) {
#ifdef TARGET_PC
    void modelAnimEntryAdvance(s32);
    // The N64 left arg0 in a0 for this call; the SH4 doesn't keep it in r4 (house in Training Grounds never rose).
    modelAnimEntryAdvance(arg0);
#else
    modelAnimEntryAdvance();
#endif
    modelAnimEntryBuildNodeMatrices((Struct807FDB00 *) arg0);
}

void modelAnimEntryBuildKeyMatrix(u8 arg0, s32 arg1, s32 *arg2, void *arg3, s32 arg4);

typedef struct {
    u8 unk0[0x24]; // unknown fields (if any) until modelAnimEntryBuildKeyMatrix is decompiled
} Struct8064F97C_unk8;

typedef struct {
    u8* unk0; // used
    s32 unk4;
    Struct8064F97C_unk8 unk8[]; // TODO: How many elements?
} Struct8064F97C;

void modelAnimEntryBuildNodeMatrices(Struct807FDB00 *arg0) {
    s16 temp_s4;
    s32 new_var3;
    Prop_unk78 *new_var2;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_v0;
    s32 i;
    Struct8064F97C *var_s0;
    GlobalASMStruct35 *temp_s3;
    u8 *new_var;
  
    temp_s3 = (GlobalASMStruct35 *) arg0->unk0;
    temp_s4 = (temp_s3->unk0 * (sizeof(Struct8064F97C_unk8))) + (sizeof(Struct8064F97C));
    temp_s5 = D_global_asm_807F6BE0;
    temp_s6 = D_global_asm_807F6BE4;
    for (i = 0, var_s0 = (Struct8064F97C *)&temp_s3->unk3C; i < temp_s3->unk39; i++, var_s0 = (Struct8064F97C *)(((s8 *) var_s0) + temp_s4)) {
#ifdef TARGET_PC
        // unk4 holds float bits and the callee takes a float (t): separate registers on SH4.
        ((void (*)(u8, f32, s32 *, void *, s32))modelAnimEntryBuildKeyMatrix)(arg0->unk11, *(f32 *)&arg0->unk4, (s32 *)&var_s0->unk0, &var_s0->unk8, arg0->unk13);
#else
        modelAnimEntryBuildKeyMatrix(arg0->unk11, arg0->unk4, &var_s0->unk0, &var_s0->unk8, arg0->unk13);
#endif
        new_var3 = (s32)&var_s0->unk0[temp_s6];
        if (arg0->unkE == 0) {
            new_var = &var_s0->unk0[temp_s5];
            mtxCopyQueuePush(D_global_asm_807F6BE8, new_var, (void *)new_var3);
        } else {
            mtxCopyQueueCancelDest((Prop_unk78 *)new_var3);
        }
    }
}

void modelAnimEntryQueueMatrixCopies(void *arg0, void *arg1) {
    s16 temp_s4;
    s32 temp_s5;
    s32 temp_s6;
    s32 i;
    u8 flag;
    u8 *arg2;
    Struct8064F97C *var_s0;
    GlobalASMStruct35 *temp_s3;

    temp_s3 = *(GlobalASMStruct35 **) arg1;
    temp_s4 = (temp_s3->unk0 * 36) + 8;
    flag = D_global_asm_807444FC;
    temp_s5 = D_global_asm_807F6BE0 = ((s32 *) arg0)[flag ^ 1];
    temp_s6 = D_global_asm_807F6BE4 = ((s32 *) arg0)[(s32)flag];
    var_s0 = (Struct8064F97C *)&temp_s3->unk3C;
    for (i = 0; i < temp_s3->unk39; i++) {
        arg2 = &var_s0->unk0[temp_s6];
        mtxCopyQueuePush(arg0, &var_s0->unk0[temp_s5], arg2);
        var_s0 = (Struct8064F97C *)(((s8 *) var_s0) + temp_s4);
    }
}

// Jumptable, matrix stuff, doable
#if !defined(NONMATCHING) || defined(NMOFF_modelAnimEntryBuildKeyMatrix)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_54150/modelAnimEntryBuildKeyMatrix.s")
#else
// C: imported/global_asm/modelAnimEntryBuildKeyMatrix.c (tools/import_fn.py)
#endif

#if !defined(NONMATCHING) || defined(NMOFF_modelAnimEntryAdvance)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_54150/modelAnimEntryAdvance.s")
#else
// C: imported/global_asm/modelAnimEntryAdvance.c (tools/import_fn.py)
#endif

typedef struct {
    Prop_unk78* unk0; // Used
    void *unk4; // TODO: Which struct?
    void *unk8; // TODO: Which struct?
    u8 unkC; // Used
    s8 unkD;
    s8 unkE;
    s8 unkF;
} GlobalASMStruct10;

extern GlobalASMStruct10 D_global_asm_807F6960[];

void mtxCopyQueueReset(void) {
    s32 i;
    for (i = 0; i < 0x28; i++) {
        D_global_asm_807F6960[i].unk0 = NULL;
    }
}

void mtxCopyQueuePush(Prop_unk78 *arg0, void *arg1, void *arg2) {
    s32 found = FALSE;
    s32 i = 0;

    while (!found && i < 0x28) {
        if (!D_global_asm_807F6960[i].unk0) {
            found = TRUE;
        } else {
            i++;
        }
    }
    if (found) {
        D_global_asm_807F6960[i].unk0 = arg0;
        D_global_asm_807F6960[i].unk4 = arg1;
        D_global_asm_807F6960[i].unk8 = arg2;
        D_global_asm_807F6960[i].unkC = D_global_asm_807444FC ^ 1;
    } else {
        raiseException(0xB, 0, 0, 0);
    }
}

void mtxCopyQueueCancelDest(Prop_unk78 *arg0) {
    s32 i;
    for (i = 0; i < 0x28; i++) {
        if (D_global_asm_807F6960[i].unk0 && arg0 == D_global_asm_807F6960[i].unk8) {
            D_global_asm_807F6960[i].unk0 = NULL;
        }
    }
}

void mtxCopyQueueCancelGroup(Prop_unk78 *arg0) {
    s32 i;
    for (i = 0; i < 0x28; i++) {
        if (arg0 == D_global_asm_807F6960[i].unk0) {
            D_global_asm_807F6960[i].unk0 = NULL;
        }
    }
}

void mtxCopyQueueFlush(Prop_unk78 *arg0) {
    s32 i;
    for (i = 0; i < 0x28; i++) {
        if (arg0 == D_global_asm_807F6960[i].unk0 && D_global_asm_807F6960[i].unkC == D_global_asm_807444FC) {
            // TODO: Sizeof which struct?
            memcpy(D_global_asm_807F6960[i].unk8, D_global_asm_807F6960[i].unk4, 0x40);
            D_global_asm_807F6960[i].unk0 = NULL;
            D_global_asm_807F6BEC = 1;
        }
    }
}

void modelAnimEntrySetUnk13(s16 arg0, s16 arg1, u8 arg2, f32 arg3) {
    Prop_unk78 *temp_v1;
    u8 var_a0;

    temp_v1 = D_global_asm_807F6000[hashTableLookup(arg0)].unk78;
    if (temp_v1 != NULL) {
        var_a0 = 8.0f * arg3;
        if (var_a0 >= 0x10) {
            var_a0 = 0xF;
        }
        temp_v1[arg1 + 1].unk7 = (var_a0 * 0x10) + arg2;
    }
}

void modelAnimEntryStart(s16 arg0, s16 arg1, s16 arg2) {
    Prop_unk78 *temp_v0;
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[hashTableLookup(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1].unk12 = arg2;
        temp_v1[arg1 + 1].unk2 = 1;
        temp_v1[arg1].unk10 = 0;
    }
}

void modelAnimEntryStop(s16 arg0, s16 arg1) {
    Prop_unk78 *temp_a0;

    temp_a0 = D_global_asm_807F6000[hashTableLookup(arg0)].unk78;
    if (temp_a0 != 0) {
        // Same as temp_a0[arg1 + 1].unk2 = 0 but matches.
        ((temp_a0 + arg1) + 1)->unk2 = 0;
        modelAnimEntryQueueMatrixCopies(temp_a0, &temp_a0[arg1].unk8);
    }
}

void modelAnimEntryClearTime(s16 arg0, s16 arg1) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[hashTableLookup(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1 + 1].unk5 = 0;
        temp_v1[arg1].unkC = 0;
    }
}

void modelAnimEntrySetUnkC(s16 arg0, s16 arg1, s16 arg2) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[hashTableLookup(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1 + 1].unk0 = arg2;
    }
}

s16 modelAnimEntryGetUnkC(s16 arg0, s16 arg1) {
    s16 var_v0;
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[hashTableLookup(arg0)].unk78;
    var_v0 = 0;
    if (temp_v1 != NULL) {
        return temp_v1[arg1 + 1].unk0;
    }
    return var_v0;
}

void modelAnimEntrySetTime(s16 arg0, s16 arg1, s16 arg2, f32 arg3) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[hashTableLookup(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1].unkC = arg3;
        temp_v1[arg1 + 1].unk5 = arg2;
    }
}

void modelAnimEntrySetUnkF(s16 arg0, s16 arg1, s16 arg2) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[hashTableLookup(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1 + 1].unk3 = arg2;
    }
}

void modelAnimEntrySetUnk10(s16 arg0, s16 arg1, s16 arg2) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[hashTableLookup(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1 + 1].unk4 = arg2;
    }
}

void modelAnimEntryResetFrame(s16 arg0, s16 arg1, s16 arg2) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[hashTableLookup(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1].unk10 = 0;
        temp_v1[arg1].unk12 = arg2;
    }
}

void modelAnimEntrySetUnk12(s16 arg0, s16 arg1, s16 arg2) {
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[hashTableLookup(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v1[arg1 + 1].unk6 = arg2;
    }
}

u8 modelAnimEntryIsActive(s16 arg0, s16 arg1) {
    Prop_unk78 *temp_v1;
    s32 var_v0;

    temp_v1 = D_global_asm_807F6000[hashTableLookup(arg0)].unk78;
    if (temp_v1 != NULL) {
        return temp_v1[arg1 + 1].unk2 == 1 ? 1 : 0;
    }
    return 0;
}

void modelAnimEntryGetState(s16 arg0, s16 arg1, s16 *arg2, f32 *arg3, u8 *arg4) {
    Prop_unk78 *temp_v0;
    Prop_unk78 *temp_v1;

    temp_v1 = D_global_asm_807F6000[hashTableLookup(arg0)].unk78;
    if (temp_v1 != NULL) {
        temp_v0 = &temp_v1[arg1];
        *arg3 = temp_v1[arg1].unkC;
        *arg2 = temp_v1[arg1 + 1].unk5;
        *arg4 = temp_v1[arg1 + 1].unk3;
    }
}
