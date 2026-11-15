#include "common.h"

/*
// .rodata
const char D_global_asm_8075E490[] = "%s";
const char D_global_asm_8075E494[] = "%d";
const char D_global_asm_8075E498[] = "%c";
const f64 D_global_asm_8075E4A0 = 124.800003051757812;
const f64 D_global_asm_8075E4A8 = 124.800003051757812;
*/

typedef struct {
    u8 unk0; // Used
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct8070D568;

typedef struct {
    u8 unk0; // Used
    u8 unk1;
    u8 unk2;
    u8 unk3;
    Struct8070D568 *unk4;
} Struct8070D654;

typedef struct Temp8070D6D8 {
    u8 unk0; // Used
    u8 unk1;
    u8 unk2;
    u8 unk3;
    Struct8070D654 *unk4;
    u16 unk8; // Size
    u16 unkA;
    void *unkC; // Next?
} Temp8070D6D8;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} Struct8070D3CC_arg0;

typedef struct {
    s32 unk0;
} Struct8070D3CC_arg1;

// TODO: What the
void func_global_asm_8070D380(u32 size, Temp8070D6D8 *arg1, u8 **arg2) {
    memcpy(arg1, *arg2, size);
    *arg2 += size;
}

void func_global_asm_8070D3CC(Struct8070D3CC_arg0 *arg0, Struct8070D3CC_arg1 *arg1) {
    s32 i;
    Struct8070D3CC_arg0 *var_s0;

    func_global_asm_8070D380(1, arg0, arg1);
    arg0->unk4 = malloc(arg0->unk0 * sizeof(Struct8070D3CC_arg0));
    var_s0 = arg0->unk4;
    for (i = 0; i < arg0->unk0; i++) {
        func_global_asm_8070D380(sizeof(Struct8070D3CC_arg0), var_s0, arg1);
        var_s0++;
    }
}

void func_global_asm_8070D464(Struct8070D568 *arg0, Struct8070D3CC_arg1 *arg1) {
    Struct8070D3CC_arg0 *temp_v0_3;
    Struct8070D3CC_arg0 *var_s0;
    s32 *temp_v0_4;
    s32 *var_s0_2;
    s32 i;
    s32 j;

    if (arg0->unk0 & 1) {
        var_s0 = malloc(sizeof(Struct8070D3CC_arg0));
        arg0->unk8 = var_s0;
        for (i = 0; i != 1; i++) {
            func_global_asm_8070D3CC(var_s0, arg1);
            var_s0++;
        }
    } else if (arg0->unk0 & 2) {
        temp_v0_3 = malloc(sizeof(Struct8070D3CC_arg0));
        arg0->unk8 = temp_v0_3;
        func_global_asm_8070D380(1, temp_v0_3, arg1);
        temp_v0_4 = malloc(temp_v0_3->unk0 * sizeof(s32));
        temp_v0_3->unk4 = temp_v0_4;
        var_s0_2 = temp_v0_4;
        for (j = 0; j < temp_v0_3->unk0; j++, var_s0_2++) {
            func_global_asm_8070D380(4, var_s0_2, arg1);
        }
    }
}

void func_global_asm_8070D568(Struct8070D654 *arg0, void *arg1) {
    s32 i;
    Struct8070D568 *temp_v0;
    void *temp_v0_2;
    Struct8070D568 *var_s0;

    func_global_asm_8070D380(1, arg0, arg1);
    temp_v0 = malloc(arg0->unk0 * sizeof(Struct8070D568));
    arg0->unk4 = temp_v0;
    var_s0 = temp_v0;
    for (i = 0; i < arg0->unk0; i++) {
        func_global_asm_8070D380(1, var_s0, arg1);
        if (var_s0->unk0 & 4) {
            temp_v0_2 = malloc(4);
            var_s0->unk4 = temp_v0_2;
            func_global_asm_8070D380(4, temp_v0_2, arg1);
        } else {
            var_s0->unk4 = NULL;
        }
        func_global_asm_8070D464(var_s0, arg1);
        func_global_asm_8070D380(4, &var_s0->unkC, arg1);
        var_s0++;
    }
}

void func_global_asm_8070D654(Temp8070D6D8 *arg0, void *arg1) {
    s32 i;
    Struct8070D654 *var_s0;

    arg0->unk4 = malloc(arg0->unk0 * sizeof(Struct8070D654));
    var_s0 = arg0->unk4;
    for (i = 0; i < arg0->unk0; i++) {
        func_global_asm_8070D568(var_s0, arg1);
        var_s0++;
    }
}

Temp8070D6D8 *func_global_asm_8070D6D8(void *arg0) {
    Temp8070D6D8 *temp_s0;
    s32 size;

    temp_s0 = malloc(sizeof(Temp8070D6D8));
    func_global_asm_8070D380(1, temp_s0, &arg0);
    func_global_asm_8070D654(temp_s0, &arg0);
    func_global_asm_8070D380(2, &temp_s0->unk8, &arg0);
    size = temp_s0->unk8;
    temp_s0->unkC = malloc(size);
    memcpy(temp_s0->unkC, arg0, size);
    return temp_s0;
}

typedef struct Struct8070D754_temp_v0 Struct8070D754_temp_v0;
typedef struct Struct8070D754_unk8 Struct8070D754_unk8;

struct Struct8070D754_unk8 {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    struct Struct8070D754_unk8 *unk4;
};

struct Struct8070D754_temp_v0 {
    Actor *unk0; // Wrinkly
    Actor *unk4; // Textbox
    Struct8070D754_unk8 *unk8;
    Struct8070D754_temp_v0 *next;
};

extern Struct8070D754_temp_v0 *D_global_asm_807550C4;

typedef struct {
    s32 unk0;
    Struct8070D754_temp_v0 *unk4;
} TextBubbleAAD;

// TODO: Any cleanup possible?
Struct8070D754_temp_v0 *func_global_asm_8070D754(Actor *arg0) {
    Struct8070D754_temp_v0 **nextPointer;

    nextPointer = &D_global_asm_807550C4;
    while ((*nextPointer != NULL) && (arg0 != (*nextPointer)->unk0)) {
        nextPointer = &(*nextPointer)->next;
    }

    if (*nextPointer == NULL) {
        TextBubbleAAD *textAAD;
        *nextPointer = malloc(sizeof(Struct8070D754_temp_v0));
        func_global_asm_80611690(*nextPointer);
        (*nextPointer)->unk0 = arg0;
        spawnActor(ACTOR_TEXT_BUBBLE, 0);
        gLastSpawnedActor->control_state = 0;
        (*nextPointer)->unk4 = gLastSpawnedActor;
        textAAD = gLastSpawnedActor->additional_actor_data;
        textAAD->unk4 = arg0;
    }
    return *nextPointer;
}

typedef struct Struct8070D82C_v0 Struct8070D82C_v0;

typedef struct {
    Struct8070D82C_v0 *unk0;
} Struct8070D82C_v1;

struct Struct8070D82C_v0 {
    s16 unk0;
    s8 unk2;
    s8 unk3;
    Struct8070D82C_v1 unk4;
};

typedef struct {
    s32 unk0;
    Actor* unk4;
    Struct8070D82C_v1 unk8;
} Struct8070D8C0;

void func_global_asm_8070D82C(Struct8070D8C0 *arg0, u16 arg1, u8 arg2) {
    Struct8070D82C_v1 *var_v1;
    Struct8070D82C_v0 *var_v0;

    var_v1 = &arg0->unk8;
    if (arg0->unk8.unk0) {
        do {
            var_v0 = var_v1->unk0;
            var_v1 = &var_v0->unk4;
            var_v0 = var_v1->unk0;
            var_v0 = var_v1->unk0;
        } while (var_v0);
    }
    var_v1->unk0 = malloc(8);
    var_v1->unk0->unk0 = arg1;
    var_v1->unk0->unk2 = arg2;
    var_v1->unk0->unk4.unk0 = 0;
    if (arg0->unk4->control_state == 4) {
        arg0->unk4->control_state = 0;
    }
}

typedef struct {
    u8 unk0[0x54 - 0x0];
    u8 unk54;
} AAD_global_asm_8070D8C0;

extern u8 D_global_asm_807550CC;

void loadText(Actor *arg0, u16 fileIndex, u8 textIndex) {
    Struct8070D8C0 *temp_a0;
    AAD_global_asm_8070D8C0 *aaD;

    temp_a0 = func_global_asm_8070D754(arg0);
    aaD = ((AAD_global_asm_8070D8C0*)temp_a0->unk4->additional_actor_data);
    aaD->unk54 = D_global_asm_807550CC;
    D_global_asm_807550CC = 0;
    func_global_asm_8070D82C(temp_a0, fileIndex, textIndex);
    arg0->object_properties_bitfield |= 0x02000000;
}

typedef struct Struct807550C0 Struct807550C0;

struct Struct807550C0 {
    u16 unk0; // Used
    u8 unk2; // Used
    u8 unk3;
    s32 unk4;
    u8 unk8; // Used
    u8 unk9;
    u8 unkA;
    u8 unkB;
    Struct807550C0 *unkC; // Used
};

extern Struct807550C0 *D_global_asm_807550C0;

Struct807550C0 *func_global_asm_8070D928(u16 arg0) {
    Struct807550C0 *var_v1;

    var_v1 = D_global_asm_807550C0;
    while ((var_v1 != NULL) && (var_v1->unk0 != arg0)) {
        var_v1 = var_v1->unkC;
    }
    return var_v1;
}

void func_global_asm_8070D970(u16 arg0) {
    Struct807550C0 *temp_v0;

    temp_v0 = func_global_asm_8070D928(arg0);
    if (temp_v0 != 0) {
        temp_v0->unk2--;
    }
}

void func_global_asm_8070D9AC(Struct806A57C0_2 *arg0) {
    void *temp_a0;
    s32 temp_s2;
    Struct806A57C0_3 *temp_s0;
    Struct806A57C0_3 *var_s1;

    var_s1 = arg0->unkC;
    temp_s2 = arg0->unk0 & 2;
    while (var_s1 != NULL) {
        temp_s0 = var_s1;
        var_s1 = var_s1->unkA0;
        if (temp_s2 != 0) {
            temp_a0 = temp_s0->unk10.unk4;
            if (temp_a0 != 0) {
                func_global_asm_80715908(temp_a0);
            }
        }
        func_global_asm_8061134C(temp_s0);
    }
    func_global_asm_8061134C(arg0);
}

void func_global_asm_8070DA28(AAD_global_asm_806A4DDC *arg0) {
    Struct806A57C0_2 *temp_a0;
    Struct806A57C0_2 *var_s0;

    var_s0 = arg0->unkC;
    while (var_s0 != NULL) {
        temp_a0 = var_s0;
        var_s0 = var_s0->next;
        func_global_asm_8070D9AC(temp_a0);
    }
    arg0->unkC = NULL;
    arg0->unk10 = 0;
}

void func_global_asm_8070DA74(Actor *arg0) {
    Actor *sp2C;
    AAD_global_asm_806A4DDC *sp28;
    Struct8070D754_temp_v0 *temp_v0;
    Struct8070D754_temp_v0 *var_s2;
    Struct8070D754_temp_v0 **var_v1;
    Struct8070D754_unk8 *temp_a0_2;
    Struct8070D754_unk8 *var_s0;

    var_v1 = &D_global_asm_807550C4;
    var_s2 = NULL;
    while ((*var_v1 != NULL) && (arg0 != (*var_v1)->unk0)) {
        var_v1 = &(*var_v1)->next;
    }
    temp_v0 = *var_v1;
    if (temp_v0 != NULL) {
        var_s2 = temp_v0;
        *var_v1 = temp_v0->next;
    }
    if (var_s2 != NULL) {
        sp2C = var_s2->unk4;
        sp28 = (AAD_global_asm_806A4DDC *) sp2C->AAD_as_array[0];
        func_global_asm_8070DA28(sp28);
        func_global_asm_8070D970(sp28->unk8);
        var_s0 = var_s2->unk8;
        if (var_s0 != NULL) {
            do {
                temp_a0_2 = var_s0;
                var_s0 = var_s0->unk4;
                func_global_asm_8061134C(temp_a0_2);
            } while (var_s0 != NULL);
        }
        func_global_asm_8061134C(var_s2);
        func_global_asm_8061134C(sp28->unk34);
        deleteActor(sp2C);
        arg0->object_properties_bitfield &= 0xFDFFFFFF;
    }
}

typedef struct Struct8070DB9C Struct8070DB9C;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct8070DB9C_unk4;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct8070DB9C_unk4_10;

struct Struct8070DB9C {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    union {
        Struct8070DB9C_unk4 *unk4;
        Struct8070DB9C_unk4_10 *unk4_10;
    };
    Struct8070DB9C *unk8;
    s32 unkC;
};

void func_global_asm_8070DB7C(Struct8070DB9C *arg0) {
    func_global_asm_8061134C(arg0->unk4);
}

void func_global_asm_8070DB9C(Struct8070DB9C *arg0) {
    s32 var_s0;
    void *temp_a1;

    temp_a1 = arg0->unk4;
    if (temp_a1 != NULL) {
        func_global_asm_8061134C(temp_a1);
    }
    if (arg0->unk0 & 1) {
        for (var_s0 = 0; var_s0 < 1; var_s0++) {
            func_global_asm_8070DB7C((Struct8070DB9C_unk4*)arg0->unk8 + var_s0);
        }
        func_global_asm_8061134C(arg0->unk8);
        return;
    }
    if (arg0->unk0 & 2) {
        func_global_asm_8061134C(arg0->unk8->unk4);
        func_global_asm_8061134C(arg0->unk8);
    }
}

void func_global_asm_8070DC40(Struct8070DB9C *arg0) {
    s32 i;

    for (i = 0; i < arg0->unk0; i++) {
        func_global_asm_8070DB9C(&arg0->unk4_10[i]);
    }
    func_global_asm_8061134C(arg0->unk4);
}

void func_global_asm_8070DCA4(Struct8070DB9C *arg0) {
    s32 i;

    for (i = 0; i < arg0->unk0; i++) {
        func_global_asm_8070DC40(&arg0->unk4[i]);
    }
    func_global_asm_8061134C(arg0->unk4);
    func_global_asm_8061134C(arg0->unkC);
    func_global_asm_8061134C(arg0);
}

void func_global_asm_8070DD18(Struct807550C0 *arg0) {
    func_global_asm_8070DCA4(arg0->unk4);
    func_global_asm_8061134C(arg0);
}

// Some kind of linked list node removal function?
void func_global_asm_8070DD44(void) {
    Struct807550C0 **p_node;
    Struct807550C0 *node;

    p_node = &D_global_asm_807550C0;

    while (*p_node != NULL) {
        if ((*p_node)->unk8 == 1) {
            if ((*p_node)->unk2 != 0) {
                --(*p_node)->unk2;
            }
        }

        if ((*p_node)->unk2 == 0) {
            node = *p_node;
            *p_node = node->unkC;

            // Free the node
            func_global_asm_8070DD18(node);
        } else {
            p_node = &(*p_node)->unkC;
        }
    }
}

extern SpriteData *D_global_asm_80755390[];
s32 func_global_asm_8070DDDC(u16 arg0, s32 arg1) {
    Struct8070DDDC *phi_v0_2;
    s32 sp20;
    void *temp_a0;
    Struct807550C0 **phi_v1;
    Struct8070DDDC *phi_a0;

    phi_a0 = phi_v0_2 = func_global_asm_8070D928(arg0);
    if (phi_v0_2 == NULL) {
        // TEXT!!!
        temp_a0 = getPointerTableFile(TABLE_12_TEXT, arg0, 1, 1);
        phi_v1 = &D_global_asm_807550C0;
        while (*phi_v1 != NULL) {
            phi_v1 = &(*phi_v1)->unkC;
        }
        sp20 = func_global_asm_8070D6D8(temp_a0);
        func_global_asm_8066B434(temp_a0, 0x1F1, 0x50);
        phi_v0_2 = malloc(sizeof(Struct8070DDDC));
        *phi_v1 = phi_v0_2;
        phi_v0_2->unk4 = sp20;
        phi_v0_2->unk0 = arg0;
        phi_v0_2->unk8 = arg1;
        phi_v0_2->unk2 = 0;
        phi_v0_2->unkC = 0;
        phi_a0 = phi_v0_2;
    }
    if (phi_v0_2->unk8 != 0) {
        if (phi_v0_2->unk8 == 1) {
            phi_v0_2->unk2 = 2;
        }
    } else {
        phi_v0_2->unk2++;
    }
    return phi_a0->unk4;
}

s16 func_global_asm_806FD7A8(s32, u8);
extern char* D_global_asm_8074E780[];
extern u16 D_global_asm_80750AC8;

void func_global_asm_8070DED4(AAD_global_asm_806A4DDC* arg0, u8 *arg1, u16 arg2) {
    s32 pad2;
    Struct806A57C0_3** var_fp;
    Struct806A57C0_3** var_s1;
    Struct806A57C0_3* sp88;
    u16 var_s5;
    u16 var_s2;
    s32 var_s6;
    Struct806A57C0_2** var_s3;
    s16 pad;
    u8 sp79;
    u8 sp6C[12];
    u8* var_s0;
    f32 var_f6; // 64
    Struct806A57C0_3* var_a0;

    var_s3 = &arg0->unkC;
    sp88 = NULL;
    var_s1 = &sp88;
    var_s5 = 0;
    var_s2 = 0;
    sp79 = TRUE;
    var_f6 = func_global_asm_806FD894(6);
    while (*var_s3) {
        var_s3 = &(*var_s3)->next;
    }
    *var_s3 = malloc(sizeof(Struct806A57C0_2));
    func_global_asm_80611690(*var_s3);
    (*var_s3)->unk0 = 1;
    (*var_s3)->unk18 = var_f6;
    var_fp = &(*var_s3)->unkC;
    for (var_s6 = 0; var_s6 <= arg2; var_s6++) {
        if ((var_s6 == arg2) || ((arg1[var_s6] == ' ') && (!sp79))) {
            if (((*var_s3)->unk14 == 0.0f) || ((*var_s3)->unk14 + var_s2) < 124.80000305175781) {
                sp79 = TRUE;
                (*var_s3)->unk14 = (f32) ((*var_s3)->unk14 + var_s2);
                var_s2 = 0;
            } else {
                sp79 = TRUE;
                var_s2 = 0;
                while ((sp88 != NULL) && (sp88->unk10.unk2 == ' ')) {
                    var_a0 = sp88;
                    sp88 = sp88->unkA0;
                    func_global_asm_8061134C(var_a0);
                }
                if (sp88 != NULL) {
                    var_s3 = &(*var_s3)->next;
                    *var_s3 = malloc(sizeof(Struct806A57C0_2));
                    func_global_asm_80611690(*var_s3);
                    (*var_s3)->unk0 = 1;
                    (*var_s3)->unk18 = var_f6;
                    var_fp = &(*var_s3)->unkC;
                    (*var_s3)->unk14 = 0.0f;
                    var_a0 = sp88;
                    while (var_a0 != NULL) {
                        (*var_s3)->unk14 += (f32) var_a0->unk0;
                        var_a0 = var_a0->unkA0;
                    }
                }
            }
            if (sp88 != NULL) {
                *var_fp = sp88;
                var_fp = var_s1;
            }
            sp88 = NULL;
            var_s1 = &sp88;
            if (var_s6 != arg2) {
                var_s6--;
            }
        } else if ((arg1[var_s6] > 0) && (arg1[var_s6] < 0x10)) { // control character
            var_s5 ^= (1 << arg1[var_s6]);
        } else {
            sp79 = FALSE;
            switch (arg1[var_s6]) {
                case '~':
                    _sprintf(sp6C, "%s", D_global_asm_8074E780[gCurrentPlayer->unk58 - 2]);
                    break;
                case '@':
                    _sprintf(sp6C, "%d", D_global_asm_80750AC8);
                    break;
                default:
                    _sprintf(sp6C, "%c", arg1[var_s6]);
                    break;
            }
            var_s0 = &sp6C;
            while (*var_s0) {
                *var_s1 = malloc(sizeof(Struct806A57C0_3));
                func_global_asm_80611690(*var_s1);
                (*var_s1)->unk0 = func_global_asm_806FD7A8(6, *var_s0);
                (*var_s1)->unk10.unk0 = var_s5;
                (*var_s1)->unk10.unk2 = *var_s0++;
                var_s2 += (*var_s1)->unk0;
                var_s1 = &(*var_s1)->unkA0;
            }
        }
    }
}

extern u8 D_global_asm_807550C8;

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
} Struct8070E2AC_arg1_unk8_unk4;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    Struct8070E2AC_arg1_unk8_unk4 *unk4;
} Struct8070E2AC_arg1_unk8;

typedef struct {
    s32 unk0;
    s32 unk4;
    Struct8070E2AC_arg1_unk8 *unk8;
} Struct8070E2AC_arg1;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct8070E2AC_arg2;

void func_global_asm_8070E2AC(s32 arg0, Struct8070E2AC_arg1 *arg1, Struct8070E2AC_arg2 *arg2) {
    s32 i;
    Struct8070E2AC_arg1_unk8 *temp_s2;
    s32 _arg1;
    s32 _arg2;

    temp_s2 = &arg1->unk8[D_global_asm_807550C8];
    for (i = 0; i < temp_s2->unk0; i++) {
        _arg1 = temp_s2->unk4[i].unk0 + arg2->unkC;
        _arg2 = temp_s2->unk4[i].unk4;
        func_global_asm_8070DED4(arg0, _arg1, _arg2);
    }
}

void func_global_asm_8070E34C(AAD_global_asm_8070E548 *arg0, Struct8070E548_unk4 *arg1, Struct8070DDDC *arg2) {
    Struct8070E548 *temp_v0_2;
    Struct8070E34C **var_s0;
    Struct8070E548_unk4_unk8 *temp_s4;
    Struct8070E548 **var_s1;
    Struct8070E548_unk4_unk8_unk4 *temp_s2;
    s32 i;
    s16 sp56;
    s16 sp54;

    var_s1 = &arg0->unkC;
    temp_s4 = arg1->unk8;
    while (*var_s1 != NULL) {
        var_s1 = &(*var_s1)->unk1C;
    }

    *var_s1 = malloc(sizeof(Struct8070E548));
    func_global_asm_80611690(*var_s1);
    (*var_s1)->unk0 = 2;
    var_s0 = &(*var_s1)->unkC;
    for (i = 0; i < ((s32) temp_s4->unk0); i++, var_s0 = &(*var_s0)->unkA0) {
        temp_s2 = &temp_s4->unk4[i];
        func_global_asm_80714708(D_global_asm_80755390[temp_s2->unk0], &sp56, &sp54);
        temp_v0_2 = *var_s1;
        if (((f64) (temp_v0_2->unk14 + ((f32) sp56))) >= 124.80000305175781) {
            var_s1 = &temp_v0_2->unk1C;
            temp_v0_2 = *var_s1;
            *var_s1 = malloc(sizeof(Struct8070E548));
            func_global_asm_80611690(*var_s1);
            (*var_s1)->unk0 = 2;
            var_s0 = &(*var_s1)->unkC;
        }
        *var_s0 = malloc(sizeof(Struct8070E34C));
        func_global_asm_80611690(*var_s0);
        (*var_s0)->unk0 = sp56;
        (*var_s0)->unk10 = temp_s2->unk0;
        (*var_s0)->unk12 = temp_s2->unk2;
        (*var_s1)->unk14 += (f32) (*var_s0)->unk0;
        if (((f32) sp54) < (*var_s1)->unk18) {
            (*var_s1)->unk18 = (*var_s1)->unk18;
        } else {
            (*var_s1)->unk18 = (f32) sp54;
        }
    }
}

void func_global_asm_8070E548(Actor *arg0, u16 arg1, u8 arg2) {
    Struct8070DDDC *temp_s2;
    s32 i;
    Struct8070E548 **nextPtr;
    AAD_global_asm_8070E548 *aaD;
    Struct8070E548_unk4 *var_s1;

    aaD = arg0->additional_actor_data;
    if (arg0->object_properties_bitfield & 0x10) {
        func_global_asm_8070D970(aaD->unk8);
    }
    temp_s2 = func_global_asm_8070DDDC(arg1, 0);
    aaD->unk8 = arg1;
    var_s1 = temp_s2->unk4[arg2].unk4;
    nextPtr = &aaD->unkC;
    for (i = 0; i < temp_s2->unk4[arg2].unk0; i++) {
        while ((*nextPtr) != NULL) {
            nextPtr = &(*nextPtr)->unk1C;
        }
        if (var_s1->unk0 & 1) {
            func_global_asm_8070E2AC(aaD, var_s1, temp_s2);
        } else if (var_s1->unk0 & 2) {
            func_global_asm_8070E34C(aaD, var_s1, temp_s2);
        }
        if ((*nextPtr) != NULL) {
            (*nextPtr)->unk8 = var_s1->unk4;
        }
        while ((*nextPtr) != NULL && (*nextPtr)->unk1C != NULL) {
            nextPtr = &(*nextPtr)->unk1C;
        }
        (*nextPtr)->unk10 = var_s1->unkC * 30.0f;
        var_s1++;
    }
}

typedef struct {
    s32 offset;
    u16 len;
} TextStringDesc;

u8 *getTextString(s32 fileIndex, s32 stringIndex, s32 arg2) {
    u32 new_var4;
    Struct8070E548_unk4_unk8 *new_var2;
    s32 pad;
    void *new_var5;
    u32 len;
    u8 *sp18;
    Struct8070E548_unk4 *new_var3;
    Struct8070DDDC *temp_v0;
    TextStringDesc *temp_v1;

    temp_v0 = func_global_asm_8070DDDC(fileIndex, 1);
    new_var3 = temp_v0->unk4[stringIndex].unk4;
    new_var2 = &new_var3->unk8[D_global_asm_807550C8];
    temp_v1 = (TextStringDesc *) new_var2->unk4;
    new_var5 = temp_v1->offset + temp_v0->unkC;
    len = temp_v1->len;
    sp18 = malloc(len + 1); // +1 for null-terminator
    if (arg2 & 1) {
        func_global_asm_8061134C(sp18);
    }
    new_var4 = len;
    memcpy(sp18, new_var5, new_var4);
    sp18[new_var4] = '\0';
    return sp18;
}

typedef struct {
    u8 unk0[0x54 - 0x0];
    u8 unk54;
} AAD_global_asm_8070E808;

typedef struct {
    s32 unk0;
    s32 unk4;
    Struct8070D754_unk8 *unk8;
} Struct8070D754;

void func_global_asm_8070E808(Actor *arg0, Actor *arg1) {
    AAD_global_asm_8070E808 *sp24;
    Struct8070D754 *temp_v0;
    Struct8070D754_unk8 *temp_a0;

    sp24 = arg0->additional_actor_data;
    temp_v0 = func_global_asm_8070D754(arg1);
    if (temp_v0->unk8 == NULL) {
        arg1->object_properties_bitfield &= 0xFDFFFFFF;
        if (sp24->unk54 & 1) {
            func_global_asm_8060098C(&func_global_asm_8061DA84, 0x1E, 0, 0, 0);
        }
        arg0->control_state = 4;
        return;
    }
    func_global_asm_8070E548(arg0, temp_v0->unk8->unk0, temp_v0->unk8->unk2);
    temp_a0 = temp_v0->unk8;
    temp_v0->unk8 = temp_a0->unk4;
    func_global_asm_8061134C(temp_a0);
}

extern u8 D_global_asm_807550CC;

void func_global_asm_8070E8C8(void) {
    D_global_asm_807550C0 = NULL;
    D_global_asm_807550C4 = NULL;
}

void func_global_asm_8070E8DC(u8 arg0) {
    D_global_asm_807550CC = arg0;
}
