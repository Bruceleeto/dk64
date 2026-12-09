#include "common.h"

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

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80610350)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/heap/func_global_asm_80610350.s")
#else
// From Donkey-Kong-64-Recompiled, with its static heap buffer put back to malloc.
typedef struct HeapStruct {
    void *prev_obj;
    u32 size;
    struct HeapStruct *prev;
    struct HeapStruct *next;
} HeapStruct;

// Typed view of the arena table (HeapArenaMeta, defined below, uses void *).
typedef struct HeapArena {
    void *index;
    HeapStruct *start;
    HeapStruct *tail;
    s32 bin_size;
    u16 chunk_size;
    u8 pad12[2];
} HeapArena;

#define GET_OBJ_HEADER(a) ((&((HeapStruct *)(a))[-1]))
extern s32 D_global_asm_807F0A28;
extern u16 D_global_asm_807F0A30[];
extern u16 D_global_asm_807F0A40[];
extern u32 D_global_asm_807F0A50;
extern HeapArenaMeta D_global_asm_807F0988[];
#define gHeapArenas ((HeapArena *)D_global_asm_807F0988)
// Object pointer slots; this file declares the array as plain s32.
#define gHeapObjectSlots ((s32 ***)D_global_asm_807F5A70)
void func_global_asm_806109EC(void);
void func_global_asm_80610A88(s32 *src, s32 *dest, u32 count);
s32 func_global_asm_80610BD8(void *arg0, Struct80610BD8_arg1 *arg1, s32 arg2, HeapArenaMeta *arena);
s32 func_global_asm_80610C74(void *arg0, void *arg1, u32 arg2, u16 arg3);

extern u16 *D_global_asm_80744470[];
extern u32 D_global_asm_80744474;
extern u8 D_global_asm_8074450C;
extern s32 D_global_asm_8076A060;
extern void *D_global_asm_807F05A4;
extern s32 D_global_asm_807F0974;
extern s32 D_global_asm_807F0978;
extern s32 D_global_asm_807F097C;
extern s32 D_global_asm_807F0980;
extern s32 D_global_asm_807F0984;
extern s32 D_global_asm_807F5A60;

void func_global_asm_80610350(u8 arg0, u8 arg1, s32 arg2) {
    s32 spFC;
    s32 spF4[2];
    s32 spF0;
    s32 spEC;
    void *spE8;
    void *spE4;
    s32 spE0;
    s32 pad1[5];
    void *addr[5];
    OverlayInfoStruct *overlay;
    HeapStruct *hdr;
    s32 padAC[1];
    s32 size[5];
    s32 var_v0_2;
    s32 *current_object;
    HeapStruct *sp8C;
    HeapStruct *sp88;
    s32 sp84;
    void *sp80;
    s32 temp_lo;
    s32 var_t1;
    s32 var_t2;
    HeapStruct *last_header; // sp70
    s32 fb_end;
    s32 var_v1;
    s32 i;
    s32 temp_s2;
    s32 var_s3;
    u32 *var_v0;
    u32 var_a1_2;
    u32 temp_v1_6;

    temp_lo = D_global_asm_8074450C * 0x25800 * D_global_asm_8074450C;
    D_global_asm_807F0A28 = 0;
    D_global_asm_807F0A50 = 0;
    D_global_asm_807F0A30[0] = 0;
    D_global_asm_807F0A40[0] = 0;
    D_global_asm_807F5A60 = 0;
    D_global_asm_807F5A58 = 0;
    D_global_asm_807F5A5C = 2;
    spF0 = 0;
    spEC = 0;
    spE8 = 0;
    spE4 = 0;
    spE0 = 0;
    var_t1 = -1;
    switch (arg1) { /* switch 1 */
        default:
            var_t2 = temp_lo;
            break;
        case 0: /* switch 1 */
            var_t2 = 0;
            break;
        case 9: /* switch 1 */
            var_t1 = 8;
            var_t2 = 0;
            break;
        case 10: /* switch 1 */
            var_t1 = 9;
            var_t2 = 0;
            break;
        case 7: /* switch 1 */
            var_t1 = 7;
            var_t2 = temp_lo;
            break;
        case 6: /* switch 1 */
            var_t1 = 6;
            var_t2 = temp_lo;
            break;
        case 5: /* switch 1 */
            var_t1 = 5;
            var_t2 = temp_lo;
            break;
        case 8: /* switch 1 */
            var_t1 = 4;
            var_t2 = temp_lo;
            break;
        case 4: /* switch 1 */
            var_t1 = 3;
            var_t2 = temp_lo;
            break;
        case 3: /* switch 1 */
            var_t1 = 2;
            var_t2 = temp_lo;
            break;
        case 2: /* switch 1 */
            var_t1 = 0xA;
            var_t2 = temp_lo;
            break;
    }
    if (var_t1 != -1) {
        overlay = &gOverlayTable[var_t1];
        spE4 = overlay->rdram_code_end;
        spE8 = overlay->rdram_start;
        spEC = overlay->rom_code_start;
        spE0 = (s32) overlay->rdram_data_end - (s32) overlay->rdram_code_end;
        spF0 = (s32)spE4 - (s32)spE8;
    }

    fb_end = (spF0 + spE0 + 0x8002403F);
    D_global_asm_80744470[0] = (u16*)(fb_end & ~0x3F); // 8002403F start of framebuffers, aligned to 64
    fb_end = temp_lo + (fb_end & ~0x3F);
    D_global_asm_80744474 = fb_end;
    var_v1 = 0x805FAE00 - var_t2;   // 0x805FAE00 is end of depth buffer
    D_global_asm_8076A060 = var_v1; // depth buffer pointer
    for (i = 4; i >= 0; i--) {
        switch (i) { /* switch 2 */
            case 0:  /* switch 2 */
                temp_lo = fb_end + temp_lo;
                spFC = var_v1 - (temp_lo);
                break;
            case 1: /* switch 2 */
                spFC = 0x3810;
                break;
            case 2: /* switch 2 */
                spFC = 0xC010;
                break;
            case 3: /* switch 2 */
                spFC = 0x2810;
                break;
            case 4: /* switch 2 */
                spFC = 0x61620;
                break;
        }
        var_v1 -= spFC;
        addr[i] = (void*)var_v1;
        size[i] = spFC;
    }
    if (arg0 != 0 && (D_global_asm_807F5A68 != 0)) {
        func_global_asm_806109EC();
        for (i = 1; i < D_global_asm_807F5A68; i++) {
            current_object = *gHeapObjectSlots[i - 1];
            hdr = GET_OBJ_HEADER(current_object);
            temp_s2 = hdr->size + (s32) current_object;
            current_object = *gHeapObjectSlots[i];
            *gHeapObjectSlots[i] = (s32 *) (temp_s2 + sizeof(HeapStruct));
            hdr = GET_OBJ_HEADER(current_object);
            var_s3 = hdr->size + sizeof(HeapStruct);
            func_global_asm_80610A88(hdr, (s32*)temp_s2, var_s3);
            func_global_asm_80610B84(hdr, (s32*)temp_s2, var_s3);
        }
        last_header = GET_OBJ_HEADER(*gHeapObjectSlots[0]);
        temp_s2 = (s32)addr[0];
        var_s3 = 0;
        for (i = 0; i < D_global_asm_807F5A68; i++) {
            current_object = *gHeapObjectSlots[i];
            hdr = GET_OBJ_HEADER(current_object);
            var_s3 += hdr->size + sizeof(HeapStruct);
            *gHeapObjectSlots[i] = (s32 *) (((s32) current_object + temp_s2) - (s32) last_header);
        }
        func_global_asm_80610A88(last_header, (s32*)temp_s2, var_s3);
        func_global_asm_80610B84(last_header, (s32*)temp_s2, var_s3);
        hdr = GET_OBJ_HEADER(*gHeapObjectSlots[0]);
        sp84 = hdr->size;
        sp80 = hdr->prev_obj;
        sp8C = hdr->next;
        sp88 = hdr->prev;
    } else {
        D_global_asm_807F5A68 = 0;
        gHeapObjectSlots[0] = NULL;
    }
    // The original leaves a3 unset; 80610BD8 overwrites its arena argument anyway.
    func_global_asm_80610BD8(0, addr[0], size[0], NULL);
    D_global_asm_807F0974 = func_global_asm_80610C74(&D_global_asm_807F0974, addr[1], size[1], 0x10);
    D_global_asm_807F0978 = func_global_asm_80610C74(&D_global_asm_807F0978, addr[2], size[2], 0x20);
    D_global_asm_807F097C = func_global_asm_80610C74(&D_global_asm_807F097C, addr[3], size[3], 0x30);
    D_global_asm_807F0980 = func_global_asm_80610C74(&D_global_asm_807F0980, addr[4], size[4], 0x1000);
    last_header = NULL;
    if (D_global_asm_807F5A68 != 0) {
        for (i = 0; i < D_global_asm_807F5A68; i++) {
            hdr = GET_OBJ_HEADER(*gHeapObjectSlots[i]);
            hdr->prev_obj = last_header;
            last_header = hdr;
        }
        gHeapArenas[0].start->prev_obj = sp80;
        gHeapArenas[0].start->size = sp84;
        gHeapArenas[0].start->next = sp8C;
        gHeapArenas[0].start->prev_obj = 0;
        gHeapArenas[0].start->prev = sp88;
        gHeapArenas[0].tail = (HeapStruct *) ((s32) last_header + last_header->size + sizeof(HeapStruct));
        gHeapArenas[0].tail->prev_obj = last_header;

        // Problems here, cba to fix IDO optimizations for memory offset calcs
        var_v0_2 = gHeapArenas[0].bin_size;
        var_v0_2 -= 0x20;
        var_v0_2 = ((var_v0_2) - (s32) gHeapArenas[0].tail) + (s32) gHeapArenas[0].start;
        gHeapArenas[0].tail->size = var_v0_2;
        gHeapArenas[0].tail->prev = 0;
        gHeapArenas[0].tail->next = 0;
        hdr = GET_OBJ_HEADER(gHeapArenas[0].bin_size + (s32) gHeapArenas[0].start);
        hdr->prev_obj = gHeapArenas[0].tail;
    }
    D_global_asm_807F5A64 = malloc(0x10);
    func_global_asm_8061159C(D_global_asm_807F5A64);
    if (arg2 == 0) {
        D_global_asm_807F0984 = 0x28000;
    } else {
        D_global_asm_807F0984 = arg2;
    }
    D_global_asm_807F05A4 = malloc(D_global_asm_807F0984 + 0x80);
    func_global_asm_8061159C(D_global_asm_807F05A4);
    if (spF0 != 0) {
        if (spE4 != 0) {
            bzero(spE4, spE0);
        }
        func_global_asm_8060B140(spEC, spE8, &spF0, 1, 1, 1, 0);
        osWritebackDCache(spE8, spF0);
        osInvalICache(spE8, spF0);
    }
    for (var_a1_2 = 0; var_a1_2 < 2; var_a1_2++) {
        var_v0 = (u32*)D_global_asm_80744470[var_a1_2];
        temp_v1_6 = (((s32) (D_global_asm_8074450C * 0x12C00 * D_global_asm_8074450C) / 2) * 4) + (s32) var_v0;
        for (; (u32) var_v0 < temp_v1_6; var_v0++) {
            *var_v0 = 0x00010001;
        }
    }
}
#endif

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

#if 1 // NMDRAFT func_global_asm_80610E84
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/heap/func_global_asm_80610E84.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80610E84(s32 arg0) {
    HeapArenaMeta *temp_a1_13;
    HeapArenaMeta *temp_v0_76;
    s32 var_a2_10;
    u16 temp_t0_20;
    void *temp_a3_15;
    void *var_v0_24;
    void *var_v1_23;

    var_a2_10 = 1;
    temp_a1_13 = &D_global_asm_807F0988[arg0];
    temp_a3_15 = temp_a1_13->start;
    if ((arg0 != 0) && (D_global_asm_807F0A28 >= 2)) {
        temp_t0_20 = temp_a1_13->chunk_size;
        if (temp_t0_20 != 0) {
            var_v1_23 = temp_a1_13->tail;
            var_v0_24 = M2C_FIELD(var_v1_23, void **, 8);
            if (var_v0_24 != NULL) {
loop_4:
                var_v1_23 = var_v0_24;
                if (M2C_FIELD(var_v0_24, s32 *, 0) != M2C_FIELD(var_v0_24, s32 *, 0xC)) {
                    var_a2_10 = 0;
                } else {
                    var_v0_24 = M2C_FIELD(var_v1_23, void **, 8);
                    if (var_v0_24 != NULL) {
                        goto loop_4;
                    }
                }
            }
            if ((temp_t0_20 + var_v1_23 + 0x20) != (temp_a1_13->bin_size + temp_a3_15)) {
                goto block_9;
            }
        } else {
block_9:
            var_a2_10 = 0;
        }
        if ((var_a2_10 != 0) && (temp_a3_15 == temp_a1_13->tail)) {
            D_global_asm_807F0A28 -= 1;
            if (temp_t0_20 != 0) {
                D_global_asm_807F0A50 -= 1;
            }
            *D_global_asm_807F0988[D_global_asm_807F0A28].index = (s32) *temp_a1_13->index;
            temp_v0_76 = &D_global_asm_807F0988[D_global_asm_807F0A28];
            temp_a1_13->index = temp_v0_76->index;
            temp_a1_13->start = temp_v0_76->start;
            temp_a1_13->tail = temp_v0_76->tail;
            temp_a1_13->bin_size = temp_v0_76->bin_size;
            temp_a1_13->chunk_size = temp_v0_76->chunk_size;
            func_global_asm_80610DCC();
            goto block_16;
        }
        return arg0;
    }
block_16:
    return 0;
}
#endif

#if 1 // NMDRAFT malloc
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/heap/malloc.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s32 D_global_asm_80746A34;

void *malloc(u32 size) {
    HeapArenaMeta *temp_v0_53;
    s32 var_a1_32;
    u16 *var_v0_33;
    u16 var_v1_34;
    u32 var_a0_28;
    u32 var_s0_17;
    void *temp_t9_57;
    void *temp_v0_69;
    void *temp_v1_54;

    var_s0_17 = size;
loop_1:
    var_a0_28 = D_global_asm_807F0A50;
    var_s0_17 = (var_s0_17 + 0xF) & ~0xF;
    var_a1_32 = var_a0_28 * 2;
    if (var_a0_28 != 0) {
        var_v0_33 = &D_global_asm_807F0A30[var_a0_28];
        var_v1_34 = *var_v0_33;
        if (var_s0_17 < var_v1_34) {
            do {
                var_v1_34 = M2C_FIELD(var_v0_33, u16 *, -2);
                var_a0_28 -= 1;
                var_a1_32 -= 2;
                var_v0_33 -= 2;
            } while (var_s0_17 < var_v1_34);
        }
        if ((var_s0_17 == var_v1_34) && (var_a0_28 != 0)) {
            temp_v0_53 = &D_global_asm_807F0988[*(D_global_asm_807F0A40 + var_a1_32)];
            temp_v1_54 = temp_v0_53->tail;
            if (temp_v1_54 != NULL) {
                temp_t9_57 = M2C_FIELD(temp_v1_54, void **, 8);
                temp_v0_53->tail = temp_t9_57;
                if (temp_t9_57 != NULL) {
                    M2C_FIELD(temp_t9_57, s32 *, 0xC) = 0;
                }
                M2C_FIELD(temp_v1_54, s8 *, 0xB) = 0;
                D_global_asm_80746A30 = 1;
                return temp_v1_54 + 0x10;
            }
        }
        goto block_10;
    }
block_10:
    temp_v0_69 = func_global_asm_806111F8(0, var_s0_17);
    if (temp_v0_69 != NULL) {
        D_global_asm_80746A30 = 1;
        return temp_v0_69 + 0x10;
    }
    if ((D_global_asm_80746A30 != 0) && (func_global_asm_8061116C() != 0)) {
        D_global_asm_80746A34 = 1;
        goto loop_1;
    }
    D_global_asm_80746A30 = 1;
    return NULL;
}
#endif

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

#if 1 // NMDRAFT func_global_asm_80611408
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/heap/func_global_asm_80611408.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80611408(u32 arg0) {
    HeapArenaMeta *temp_a1_32;
    HeapArenaMeta *var_a1_10;
    s32 temp_v0_13;
    s32 var_v1_8;
    u32 var_v0_36;
    void *var_a0_33;

    var_v1_8 = 0;
    if (D_global_asm_807F0A28 > 0) {
        var_a1_10 = D_global_asm_807F0988;
loop_2:
        temp_v0_13 = arg0 - var_a1_10->start;
        if ((temp_v0_13 < 0) || ((u32) temp_v0_13 >= (u32) var_a1_10->bin_size)) {
            var_v1_8 += 1;
            var_a1_10 += 0x14;
            if (var_v1_8 < D_global_asm_807F0A28) {
                goto loop_2;
            }
        }
    }
    temp_a1_32 = &D_global_asm_807F0988[var_v1_8];
    var_a0_33 = temp_a1_32->tail;
    if (var_a0_33 != NULL) {
        var_v0_36 = M2C_FIELD(var_a0_33, u32 *, 8);
        if ((var_v0_36 != 0) && (var_v0_36 < arg0)) {
loop_8:
            var_a0_33 = (void *) var_v0_36;
            var_v0_36 = M2C_FIELD(var_v0_36, u32 *, 8);
            if (var_v0_36 != 0) {
                if (var_v0_36 < arg0) {
                    goto loop_8;
                }
            }
        }
    }
    if ((var_a0_33 != NULL) && ((u32) var_a0_33 < arg0)) {
        M2C_FIELD(arg0, void **, 0xC) = var_a0_33;
        M2C_FIELD(arg0, u32 *, 8) = (u32) M2C_FIELD(var_a0_33, u32 *, 8);
        M2C_FIELD(var_a0_33, u32 *, 8) = arg0;
        if (M2C_FIELD(arg0, u32 *, 8) != 0) {
            goto block_17;
        }
    } else {
        M2C_FIELD(arg0, void **, 0xC) = NULL;
        M2C_FIELD(arg0, u32 *, 8) = (u32) var_a0_33;
        if (var_a0_33 != NULL) {
            M2C_FIELD(var_a0_33, u32 *, 0xC) = arg0;
        }
        temp_a1_32->tail = (void *) arg0;
        if (M2C_FIELD(arg0, u32 *, 8) != 0) {
block_17:
            M2C_FIELD((void *) M2C_FIELD(arg0, u32 *, 8), u32 *, 0xC) = arg0;
        }
    }
    if (temp_a1_32->chunk_size == 0) {
        func_global_asm_80611534((Struct807F0988_unk8 *) M2C_FIELD(arg0, u32 *, 8));
        func_global_asm_80611534((Struct807F0988_unk8 *) arg0);
    }
}
#endif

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
