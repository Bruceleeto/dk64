#include "common.h"

typedef struct {
    void *unk0; // Used
    u8 unk4; // Used
    s8 unk5;
    s8 unk6;
    s8 unk7;
} Struct807F0A58;

extern s32 D_global_asm_80746A30;
extern u8 D_global_asm_80746A37;
extern Struct807F0A58 D_global_asm_807F0A58[];
extern s32 D_global_asm_807F5A58;
extern s32 D_global_asm_807F5A5C;
extern HeapHeader *D_global_asm_807F5A64;
extern s32 D_global_asm_807F5A68;
extern s32 D_global_asm_807F5A70[]; // TODO: Datatype is sus
extern HeapHeader *D_global_asm_807F0990;

void *func_global_asm_806111F8(s32 arg0, u32 arg1);

#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/heap/func_global_asm_80610350.s")

void func_global_asm_806109EC(void) {
    s32 i = 1;
    s32 k;
    s32 swapped;
    s32 *arr;
    s32 cur;
    s32 prev;

    if (D_global_asm_807F5A68 >= 2) {
        do {
            arr = D_global_asm_807F5A70;
            swapped = 0;
            k = D_global_asm_807F5A68 - 1;
            prev = 0;
            while (((prev, k)) >= i) {
                cur = arr[k];
                prev = arr[k - 1];
                if ((*((u32 *) cur)) < (*((u32 *) arr[k - 1]))) {
                    arr[k] = prev;
                    prev += 0;
                    arr[k - 1] = cur;
                    swapped++;
                }
                k--;
            }

            if (swapped == 0) {
                break;
            }
            i++;
        } while (i < D_global_asm_807F5A68);
    }
}

// word-wise memmove
void func_global_asm_80610A88(s32 *src, s32 *dest, u32 count) {
    s32 *curr = src;
    s32 *curr_dst = dest;
    u32 curr_count = count >> 2;

    if (dest < src) {
        while (curr_count != 0) {
            *(curr_dst++) = *(curr++);
            curr_count--;
        }
    } else {
        curr_dst += curr_count;
        curr += curr_count;
        while (curr_count != 0) {
            *(--curr_dst) = *(--curr);
            curr_count--;
        }
    }
}

// TODO: Datatypes are sus
void func_global_asm_80610B84(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_v0;
    s32 i;

    for (i = 0; i < D_global_asm_807F5A68; i++) {
        temp_v0 = D_global_asm_807F5A70[i] - arg0;
        if ((temp_v0 >= 0) && (temp_v0 < arg2)) {
            D_global_asm_807F5A70[i] = temp_v0 + arg1;
        }
    }
}

typedef struct HeapArenaMeta {
    void *  index;
    void *  start;
    void *  tail;
    s32     bin_size;
    u16     chunk_size;
    u8      pad12[2];
} HeapArenaMeta;

typedef struct Struct80610BD8_arg1 {
    void *unk0;
    u32 unk4;
    union {
        struct {
            u8 unk8;
            u8 unk9;
            u8 unkA;
            u8 unkB;
        };
        s32 unk8_s32;
        void *unk8_ptr;
    };
    void *unkC;
} Struct80610BD8_arg1;

extern HeapArenaMeta D_global_asm_807F0988[];
extern s32 D_global_asm_807F0A28;

s32 func_global_asm_80610BD8(void *arg0, Struct80610BD8_arg1 *arg1, s32 arg2, HeapArenaMeta *arena) {
    u8 *end;

    arena = &D_global_asm_807F0988[D_global_asm_807F0A28];
    arena->index = arg0;
    arena->start = arg1;
    arena->tail = arg1;
    arena->bin_size = arg2;
    arena->chunk_size = 0;
    ((u64 *)arg1)[0] = 0;
    ((u64 *)arg1)[1] = 0;
    arg1->unk4 = arg2 - 0x20;
    end = (u8 *)arg1 + arg2;
    end -= 0x10;
    ((u64 *)end)[0] = 0;
    ((u64 *)end)[1] = 0;
    ((Struct80610BD8_arg1 *)end)->unk0 = (s32)arg1;
    ((Struct80610BD8_arg1 *)end)->unkB = 2;
    return D_global_asm_807F0A28++;
}
extern u32 D_global_asm_807F0A50;
extern void func_global_asm_80610DCC(void);

s32 func_global_asm_80610C74(void *arg0, void *arg1, u32 arg2, u16 arg3) {
    HeapArenaMeta *temp_v1;
    u16 temp_t8;
    u32 temp_s0;
    Struct80610BD8_arg1 *temp_a1;
    Struct80610BD8_arg1 *temp_a2;
    u32 temp_hi;
    u32 temp_t0;
    u32 var_t1;
    Struct80610BD8_arg1 *temp_v1_2;
    Struct80610BD8_arg1 *var_a0;
    Struct80610BD8_arg1 *var_v0;
    s32 i;

    arg3 = ALIGN16(arg3);
    temp_t0 = arg3 + 0x10;
    var_t1 = arg2 % temp_t0;
    if (var_t1 == 0) {
        var_t1 = temp_t0;
    }

    arg2 = (arg2 - var_t1) + 0x10;
    D_global_asm_807F0988[D_global_asm_807F0A28].index = arg0;
    D_global_asm_807F0988[D_global_asm_807F0A28].start = arg1;
    D_global_asm_807F0988[D_global_asm_807F0A28].tail = arg1;
    D_global_asm_807F0988[D_global_asm_807F0A28].bin_size = arg2;
    D_global_asm_807F0988[D_global_asm_807F0A28].chunk_size = arg3;
    var_v0 = arg1;
    temp_a2 = (u8*)var_v0 + arg2 - 0x10;
    var_a0 = NULL;
    do {
        temp_v1_2 = (Struct80610BD8_arg1 *) ((u8 *) var_v0 + (temp_t0));
        var_v0->unk0 = var_a0;
        var_v0->unk4 = arg3;
        var_v0->unk8_ptr = temp_v1_2;
        var_v0->unkC = var_a0;
        var_a0 = var_v0;
        var_v0 = temp_v1_2;
    } while (var_v0 < temp_a2);
    var_a0->unk8_ptr = NULL;
    ((u64*)temp_a2)[0] = 0;
    ((u64*)temp_a2)[1] = 0;

    temp_a2->unk4 = var_t1 - 0x10;
    temp_a2->unkB = 2;
    temp_a2->unk0 = var_a0;
    D_global_asm_807F0A28 += 1;
    D_global_asm_807F0A50 += 1;
    func_global_asm_80610DCC();
    return D_global_asm_807F0A28 - 1;
}

extern u16 D_global_asm_807F0A30[];
extern u16 D_global_asm_807F0A40[];

void func_global_asm_80610DCC(void) {
    u32 i;
    u32 j;
    u32 prev;

    for (i = 1; i <= D_global_asm_807F0A50; i++) {
        prev = D_global_asm_807F0A30[i - 1];
        D_global_asm_807F0A30[i] = 0xFFFF;
        for (j = 0; j < D_global_asm_807F0A28; j++) {
            if ((prev < D_global_asm_807F0988[j].chunk_size) && (D_global_asm_807F0988[j].chunk_size < D_global_asm_807F0A30[i])) {
                D_global_asm_807F0A30[i] = D_global_asm_807F0988[j].chunk_size;
                D_global_asm_807F0A40[i] = j;
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/heap/func_global_asm_80610E84.s")

#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/heap/malloc.s")

u8 func_global_asm_80611154(void) {
    return D_global_asm_80746A37;
}

void func_global_asm_80611160(void) {
    D_global_asm_80746A30 = 0;
}

s32 func_global_asm_8061116C(void) {
    return func_global_asm_8065EA44();
}

s32 func_global_asm_8061118C(void) {
    s32 size;
    HeapHeader *var_v0;

    var_v0 = D_global_asm_807F0990;
    size = 0;
    while (var_v0 != NULL) {
        size += var_v0->size + sizeof(HeapHeader);
        // TODO: WTF, union in the HeapHeader struct maybe?
        var_v0 = *((u32*)&var_v0->unk8);
    }
    return size;
}

s32 func_global_asm_806111BC(s32 arg0, s32 arg1) {
    s32 temp_v0 = func_global_asm_806111F8(arg0, (arg1 + 0xF) & ~0xF);
    if (temp_v0) {
        temp_v0 += 0x10;
        return temp_v0;
    }
    return 0;
}

typedef struct Struct807F0988_unk8 Struct807F0988_unk8;

// empty block heap header??
struct Struct807F0988_unk8 {
    Struct807F0988_unk8 *unk0; // pointer to previous block??
    u32 unk4; // size of free block?
    Struct807F0988_unk8 *unk8; // next?
    Struct807F0988_unk8 *unkC; // prev?
};

// TODO: This needs cleanup badly.
// arg0 is index into D_global_asm_807F0988, so the index of the arena?
// arg1 is number of bytes to allocate?
void *func_global_asm_806111F8(s32 arg0, u32 arg1) {
    u32 temp_a0;
    u32 var_v0;
    Struct807F0988_unk8 *temp_a0_2;
    Struct807F0988_unk8 *temp_v0;
    Struct807F0988_unk8 *temp_v0_2;
    Struct807F0988_unk8 *temp_v0_3;
    Struct807F0988_unk8 *var_a0;
    Struct807F0988_unk8 *var_v1;

    if (arg1 == 0) {
        return &D_global_asm_807F5A64[-1];
    }
    var_v1 = NULL;
    var_v0 = -1;
    var_a0 = D_global_asm_807F0988[arg0].tail;
    if (var_a0 == NULL) {
        return NULL;
    }

    // Find the best fit block?
    do {
        if (var_a0->unk4 >= arg1) {
            if (var_a0->unk4 < var_v0) {
                var_v1 = var_a0;
                var_v0 = var_a0->unk4;
            }
        }
        var_a0 = var_a0->unk8;
    } while (var_a0 != NULL);

    if (var_v1 != NULL) {
        temp_a0 = var_v1->unk4 - arg1;
        temp_v0 = (u8*)var_v1 + temp_a0;
        if (temp_a0 >= 0x10) {
            // Split the block?
            ((u64*)temp_v0)[0] = 0;
            ((u64*)temp_v0)[1] = 0;
            temp_v0->unk4 = arg1;
            temp_v0->unk0 = var_v1;
            var_v1->unk4 = temp_a0 - 0x10;
            temp_v0_3 = (u8*)temp_v0 + arg1;
            temp_v0_3[1].unk0 = temp_v0;
            return (void*)temp_v0;
        }

        // Remove the block from the linked list?
        temp_v0_2 = var_v1->unkC;
        temp_a0_2 = var_v1->unk8;
        ((u64*)var_v1)[1] = 0;

        if (temp_v0_2 != NULL) {
            temp_v0_2->unk8 = temp_a0_2;
        } else {
            D_global_asm_807F0988[arg0].tail = temp_a0_2;
        }
        if (temp_a0_2 != NULL) {
            temp_a0_2->unkC = temp_v0_2;
        }
        return var_v1;
    }
    return NULL;
}

void free(void *arg0) {
    if (((HeapHeader*)arg0 != D_global_asm_807F5A64)) {
        arg0 = (HeapHeader*)arg0 - 1;
        if (((HeapHeader*)arg0)->unkB == 0) {
            func_global_asm_80611408(arg0);
        }
    }
}

void func_global_asm_8061134C(void *arg0) {
    if (((HeapHeader*)arg0 != D_global_asm_807F5A64)) {
        arg0 = (HeapHeader*)arg0 - 1;
        if (((HeapHeader*)arg0)->unkB == 0) {
            func_global_asm_8061138C(arg0);
        }
    }
}
void func_global_asm_80611730(void);

void func_global_asm_8061138C(void *arg0) {
    while (D_global_asm_807F5A58 >= 0xA00) {
        func_global_asm_80611730();
    }
    D_global_asm_807F0A58[D_global_asm_807F5A58].unk0 = arg0;
    D_global_asm_807F0A58[D_global_asm_807F5A58].unk4 = D_global_asm_807F5A5C;
    D_global_asm_807F5A58++;
}

#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/heap/func_global_asm_80611408.s")

void func_global_asm_80611534(Struct807F0988_unk8 *arg0)
{
    Struct807F0988_unk8 *temp_v1;

    if (arg0 == NULL) {
      return;
    }

    if (arg0->unkC == NULL) {
        return;
    }

    if (arg0->unkC == arg0->unk0) {
        temp_v1 = ((u8*)(arg0 + 1)) + arg0->unk4;
        temp_v1->unk0 = arg0->unkC;

        temp_v1 = arg0->unkC;
        temp_v1->unk4 = (temp_v1->unk4 + arg0->unk4) + 0x10; // 0x10 is probably sizeof(Struct807F0988_unk8)
        temp_v1->unk8 = arg0->unk8;
        if (temp_v1->unk8 != NULL) {
            temp_v1->unk8->unkC = temp_v1;
        }
    }
}

void func_global_asm_80611594(HeapHeader *arg0) {
    arg0[-1].unkB = 0;
}

void func_global_asm_8061159C(HeapHeader *arg0) {
    arg0[-1].unkB = 1;
}

void func_global_asm_806115A8(HeapHeader **arg) {
    HeapHeader *v1 = *arg - 1;

    // This fixes regalloc and inserts an extra move. It's a fake match.
    // This _might_ be a stubbed assert. The comparison operator and struct member being accessed
    // are guesses, because they can be changed with no effect.
    // An alternate fake match is `if ((!v1) && (!v1));`
    (v1->prev != NULL || v1->size != 0) ? (void)0 : (void)0;

    v1->unkB = 2;

    D_global_asm_807F5A70[D_global_asm_807F5A68++] = arg;

    if (D_global_asm_807F5A68 == 0x20) {
        raiseException(0xD, 0, 0, 0);
    }
}

// Removes a heap block from D_global_asm_807F5A70 and marks it as free?
void func_global_asm_80611614(HeapHeader **arg0) {
    s32 i;
    HeapHeader *temp;

    temp = (*arg0) - 1;
    temp->unkB = 0; // mark as free

    for (i = 0; i < D_global_asm_807F5A68; i++) {
        if (arg0 == ((HeapHeader**)D_global_asm_807F5A70[i])) {
            break;
        }
    }

    D_global_asm_807F5A68 -= 1;
    D_global_asm_807F5A70[i] = D_global_asm_807F5A70[D_global_asm_807F5A68];
    D_global_asm_807F5A70[D_global_asm_807F5A68] = 0;
}

s32 func_global_asm_80611688(HeapHeader *arg0) {
    return arg0[-1].size;
}

// Appears to be an 8 byte aligned memset implementation
void func_global_asm_80611690(void *arg0) {
    u64 *var_v0;
    u16 var_v1;

    var_v0 = arg0;
    var_v1 = ((HeapHeader*)arg0)[-1].size / 8U;
    while (var_v1--) {
        *var_v0++ = 0;
    }
}

// Appears to be a 4 byte aligned memset implementation
void func_global_asm_806116E0(HeapHeader *arg0, s32 arg1) {
    s32 *var_v0;
    u16 var_v1;

    var_v0 = arg0;
    var_v1 = arg0[-1].size / 4U;
    while (var_v1--) {
        *var_v0++ = arg1;
    }
}

void func_global_asm_80611724(s32 arg0, s32 arg1) {

}

void func_global_asm_80611730(void) {
    s32 var_s2;
    s32 var_s3;
    s32 temp_s0;
    s32 temp_s1;

    temp_s0 = 0x3791DFFF;
    temp_s1 = 0x4BFFD668;
    var_s2 = 0;
    var_s3 = FALSE;
    func_global_asm_80611724(temp_s0, temp_s1);
    if (~temp_s0 != *(s32*)(temp_s1 + 0x54002C80)) { // Anti tamper check
        var_s3 = TRUE;
    }
    while (var_s2 < D_global_asm_807F5A58) {
        D_global_asm_807F0A58[var_s2].unk4--;
        if ((D_global_asm_807F0A58[var_s2].unk4 == 0) && (var_s3 == 0)) {
            func_global_asm_80611408(D_global_asm_807F0A58[var_s2].unk0);
            D_global_asm_807F5A58--;
            D_global_asm_807F0A58[var_s2].unk0 = D_global_asm_807F0A58[D_global_asm_807F5A58].unk0;
            D_global_asm_807F0A58[var_s2].unk4 = D_global_asm_807F0A58[D_global_asm_807F5A58].unk4;
        } else {
            var_s2++;
        }
    }
}

void func_global_asm_80611844(void) {

}
