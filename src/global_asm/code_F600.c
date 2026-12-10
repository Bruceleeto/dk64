#include "common.h"

extern s8 D_global_asm_80746834;

extern OSContStatus D_global_asm_807ECCD0;
extern void *D_global_asm_807ECCE0;
extern OSMesgQueue D_global_asm_807ECCF0;
extern u8 D_global_asm_807ECD08;
extern u8 D_global_asm_807ECD09;
extern OSContPad D_global_asm_807ECD10[];
extern OSContPad D_global_asm_807ECD28;
extern OSContPad *D_global_asm_807ECDE8;
extern OSContPad *D_global_asm_807ECDF4;

void func_global_asm_8060AA58(u8);

u8 func_global_asm_8060A900(void) {
    osCreateMesgQueue(&D_global_asm_807ECCF0, &D_global_asm_807ECCE0, 4);
    osSetEventMesg(5, &D_global_asm_807ECCF0, NULL);
    osContInit(&D_global_asm_807ECCF0, &D_global_asm_807ECD09, &D_global_asm_807ECCD0);
    osContSetCh(4);
    if (!(D_global_asm_807ECD09 & 1)) {
        D_global_asm_807ECD09 = 0;
    }
    D_global_asm_807ECD08 = 0;
    D_global_asm_807ECDE8 = &D_global_asm_807ECD10[0];
    D_global_asm_807ECDF4 = &D_global_asm_807ECD28;
    func_global_asm_8060AA58(0xFF);
    func_global_asm_8060E958();
    return D_global_asm_807ECD09;
}

extern volatile u8 D_global_asm_807467C4; // should_poll_input

void func_global_asm_8060A9BC(void) {
    func_global_asm_8060AA04();
    if (D_global_asm_807467C4 == 0) {
        D_global_asm_807ECD08 = 1;
        osContStartReadData(&D_global_asm_807ECCF0);
    }
}

void func_global_asm_8060AA04(void) {
    if (D_global_asm_807ECD08 != 0) {
        D_global_asm_80746834 = 2;
        osRecvMesg(&D_global_asm_807ECCF0, NULL, 1);
        D_global_asm_80746834 = 0;
        D_global_asm_807ECD08 = 0;
    }
}

typedef struct UnkInputStruct {
    s16 unk0[0x10];
} UnkInputStruct;

extern s16 D_global_asm_807ECD40[4];
extern s16 D_global_asm_807ECD50[4];
extern UnkInputStruct D_global_asm_807ECD68[4];
extern u8 D_global_asm_807ECD09;
extern u8 D_global_asm_807ECDF8;
extern u8 D_global_asm_807ECDFC[4];

void func_global_asm_8060AA58(u8 arg0) {
    s32 i;
    u8 new_var;
    s32 j;
    u8 var;

    if (&arg0) {}

    var = 0;
    D_global_asm_807ECDF8 = D_global_asm_807ECD09 & arg0;
    for (i = 0; i < 4; i++) {
        newly_pressed_input[i] = 0;
        D_global_asm_807ECD40[i] = 0;
        D_global_asm_807ECD50[i] = 0;
        D_global_asm_807ECDFC[i] = 0;
        for (j = 0; j < 0x10; j++) {
            D_global_asm_807ECD68[i].unk0[j] = 0;
        }

        new_var = D_global_asm_807ECDF8;
        if (new_var & (1 << i)) {
            D_global_asm_807ECDFC[var] = i;
            var++;
        }
    }
}

u8 func_global_asm_8060AB38(s32 arg0) {
    return D_global_asm_807ECDFC[arg0];
}

void func_global_asm_8060AB48(OSContPad *arg0) {
    s32 i, j;

    j = 0;
    for (i = 0; i < 4; i++) {
        if (D_global_asm_807ECDF8 & (1 << i)) {
            if (j != i) {
                arg0[j] = arg0[i];
            }
            j += 1;
        }
    }
}

u8 func_global_asm_8060AC28(void) {
    return D_global_asm_807ECDF8;
}

void func_global_asm_8060AC34(OSContPad *arg0) {
    if (D_global_asm_807467C4 == 0) {
        if (D_global_asm_807ECD08 != 0) {
            osContGetReadData(arg0);
        }
    }
    D_global_asm_807ECD08 = 0;
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8060AC7C)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_F600/func_global_asm_8060AC7C.s")
#else
// C: imported/global_asm/func_global_asm_8060AC7C.c (tools/import_fn.py)
#endif

//Matches outside of bss nonsense
/*
void func_global_asm_806F3E0C(OSContPad *, OSContPad *);
OSContPad D_global_asm_807ECD60;
extern UnkInputStruct D_global_asm_807ECD68[4];
extern s8 D_global_asm_80746834;
extern u8 D_global_asm_8076A0B1;
extern OSMesgQueue D_global_asm_807ECCF0;
extern u8 D_global_asm_807ECD09;
extern u16 D_global_asm_807ECDF0;
extern u8 D_global_asm_807ECDF8;
void func_global_asm_80611730(void);
void func_global_asm_80611844(void);

void func_global_asm_8060AC7C(void) {
    s16 temp_a1_3;
    u16 var_t2;
    s32 *var_v0_2;
    s32* var_a0;
    s32 in_adventure;
    s32 k;
    s32 j;
    u8 i;
    s32 var_v1;
    u8 var_v1_2;
    u16 temp_a2;
    u16 temp_t6;

    in_adventure = gameIsInAdventureMode();
    D_global_asm_807ECD60.button = D_global_asm_807ECD58.button;
    D_global_asm_807ECD60.stick_x = D_global_asm_807ECD58.stick_x;
    D_global_asm_807ECD60.stick_y = D_global_asm_807ECD58.stick_y;
    D_global_asm_807ECD58.button = 0;
    D_global_asm_807ECD58.stick_x = 0;
    D_global_asm_807ECD58.stick_y = 0;
    if ((D_global_asm_807ECD08) || (D_global_asm_807467C4)) {
        if ((!D_global_asm_807467C4) && (D_global_asm_807ECD08)) {
            D_global_asm_80746834 = 3;
            osRecvMesg(&D_global_asm_807ECCF0, NULL, 1);
            D_global_asm_80746834 = 0;
            func_global_asm_8060EA28();
        }
        switch (is_autowalking) {
        case 0:
            func_global_asm_80712944(D_global_asm_807ECDE8);
            func_global_asm_8060B110(D_global_asm_807ECDE8);
            break;
        case 2:
            func_global_asm_80712944(D_global_asm_807ECDF4);
            func_global_asm_8060B110(D_global_asm_807ECDF4);
            func_global_asm_8060B4D4(D_global_asm_807ECDE8);
            for (i = 0; i < 4; i++) {
                if (D_global_asm_807ECD09 & (1 << i)) {
                    D_global_asm_807ECDE8[i].button |= D_global_asm_807ECDF4[i].button & 0x1000;
                }
            }
            break;
        case 3:
            func_global_asm_80712944(D_global_asm_807ECDF4);
            func_global_asm_8060B110(D_global_asm_807ECDF4);
            func_global_asm_806F3E0C(D_global_asm_807ECDE8, D_global_asm_807ECDF4);
        }
    }
    if (in_adventure) {
        func_global_asm_8060AB48(D_global_asm_807ECDE8);
    }
    // Anti-tamper
    newly_pressed_input_copy = (D_global_asm_807ECD58.button ^ D_global_asm_807ECD60.button) & D_global_asm_807ECD58.button;
    var_v1 = 0;
    var_v0_2 = (s32 *)func_global_asm_80611730;
    var_a0 = func_global_asm_80611844;
    while (var_v0_2 < var_a0) {
        var_v1 += *var_v0_2++;
    }
    if (var_v1 != 0x624C9A6C) {
        object_timer = 0;
    }
    //
    j = 0;
    for (i = 0; i < 4; i++) {
        if (in_adventure) {
            var_v1_2 = D_global_asm_807ECDF8 & (1 << i);
        } else {
            var_v1_2 = D_global_asm_807ECD09 & (1 << i);
            j = i;
        }
        if ((i == 0) && (is_autowalking == 2)) {
            var_v1_2 |= 1;
        }
        if (var_v1_2) {
            temp_a2 = D_global_asm_807ECD10[j].button;
            var_t2 = (D_global_asm_807ECD40[j] ^ temp_a2) & temp_a2;
            D_global_asm_807ECD40[j] = temp_a2;
            if (is_autowalking == 0) {
                if (D_global_asm_8076A0B1 & 0x11) {
                    D_global_asm_807ECD10[j].button &= 0x1000;
                    D_global_asm_807ECD10[j].stick_x = 0;
                    D_global_asm_807ECD10[j].stick_y = 0;
                    var_t2 = 0;
                }
            }
            newly_pressed_input[j] = var_t2;
            for (k = 0; k < 0x10; k++) {
                if (D_global_asm_807ECD10[j].button & (1 << k)) {
                    D_global_asm_807ECD68[j].unk0[k]--;
                    if (D_global_asm_807ECD68[j].unk0[k] <= 0) {
                        D_global_asm_807ECD68[j].unk0[k] = 2;
                        D_global_asm_807ECD50[j] |= (1 << k);
                    } else if (D_global_asm_807ECD68[j].unk0[k] == 0xB) {
                        D_global_asm_807ECD50[j] |= (1 << k);
                    } else {
                        D_global_asm_807ECD50[j] &= ~(1 << k);
                    }
                } else {
                    D_global_asm_807ECD68[j].unk0[k] = 0xC;
                    D_global_asm_807ECD50[j] &= ~(1 << k);
                }
            }
            if (in_adventure) {
                j++;
            }
        }
    }
    D_global_asm_807ECDEC = &D_global_asm_807ECD10;
    D_global_asm_807ECDF0 = newly_pressed_input[0];
}
*/

void func_global_asm_8060B110(OSContPad *arg0) {
    D_global_asm_807ECD58.button = arg0->button;
    D_global_asm_807ECD58.stick_x = arg0->stick_x;
    D_global_asm_807ECD58.stick_y = arg0->stick_y;
}
