#include "common.h"
void eepromSaveRecords(s32 recordsOnly);
s32 func_dk64_boot_80002B0C(const u8 *str1, const u8 *str2);

s32 eepromReadBitfield(u16, u8);
void eepromClearSlotData(u8, s32);

extern s8 D_global_asm_80744460;

extern s32 D_global_asm_807463C0[];
extern Struct80757044 D_global_asm_80744548[];
extern Struct80757044 D_global_asm_80744568[];
extern u8 *D_global_asm_807467C0;
extern s8 D_global_asm_807467C4;
extern s8 D_global_asm_807467CC;
extern s8 D_global_asm_80746834;
extern void (*D_global_asm_807467D0[])();
extern u8 D_global_asm_807467E0;
extern s32 D_global_asm_807467EC[];
extern u16 D_global_asm_807FC930[];

// .rodata
const char D_global_asm_80757020[] = "7.2";

const char D_global_asm_80757024[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ.- ";

const Struct80757044 D_global_asm_80757044[] = {
    {100, "AAA"},
    { 90, "AAA"},
    { 80, "AAA"},
    { 70, "AAA"},
    { 60, "AAA"},
};

const Struct80757044 D_global_asm_80757064[] = {
    {100, "AAA"},
    { 90, "AAA"},
    { 80, "AAA"},
    { 70, "AAA"},
    { 60, "AAA"},
};

extern OSMesgQueue D_global_asm_807ECCF0;
extern s16 D_global_asm_807ECEA0;
extern u8 D_global_asm_807ECEA8[];
extern u8 D_global_asm_807EDEA8[4]; // EEPROM file mapping
extern s32 D_global_asm_807EDEAC;
extern u8 D_global_asm_807EDEB0[];
extern OSMesg D_global_asm_807EE0B0;
extern OSMesgQueue D_global_asm_807EE0D0;
extern s32 D_global_asm_807EE0E8;

extern s32 D_global_asm_807F0298;
extern OSMesgQueue D_global_asm_807F02B8;
extern u8 D_global_asm_807FC952;

typedef union Union807ED6A8 {
    u8 u8v[0x800];
    s32 s32v[0x200];
} Union807ED6A8;

extern Union807ED6A8 D_global_asm_807ED6A8;

#define	FILE_SIZE (((D_global_asm_807ECEA0 + 0x6B7 & -64) + 0x27) & -8)
#define FOUR_FILE_SIZE (((FILE_SIZE * 4) + 0x3F) & ~0x3F)
#define	FILE_SIZE_BYTES (FILE_SIZE / 8)
#define FOUR_FILE_SIZE_BYTES (FOUR_FILE_SIZE / 8)
#define SAVE_DATA_SIZE ((FOUR_FILE_SIZE + 0x207) & ~7)
#define SAVE_DATA_SIZE_BYTES (SAVE_DATA_SIZE / 8)

void eepromInitModelCount(void) {
    s32 i;

    D_global_asm_807ECEA0 = 0;
    for (i = 0; i < 8; i++) {
        D_global_asm_807ECEA0 += modelTypeCountGet(i);
    }
}

void sleepMilliseconds(f32 arg0) {
    OSTimer sp48;
    OSTime temp_ret_3;
    OSMesg sp3C;
    OSMesg sp38;

    temp_ret_3 = (OSTime)(arg0 * 1000.0f) * 3000 / 64;
    osSetTimer(&sp48, temp_ret_3, 0, &D_global_asm_807EE0D0, sp3C);
    D_global_asm_80746834 = 1;
    osRecvMesg(&D_global_asm_807EE0D0, &sp38, 1);
    D_global_asm_80746834 = 0;
}

void eepromDispatchCommand(s32 arg0) {
    if (osGetThreadId(0) == 9) {
        D_global_asm_807467D0[arg0]();
        return;
    }
    if (D_global_asm_80744460 == 0) {
        osSendMesg(&D_global_asm_807F02B8, (OSMesg)arg0, 0);
    }
}

s32 eepromCalculateCrc32(u8 *arg0, u16 arg1) {
    u32 var_v1 = -1;
    u32 temp = arg1--;

    while (temp != 0) {
        var_v1 = D_global_asm_807463C0[(u8)(*arg0 ^ var_v1)] ^ (var_v1 >> 8);temp = arg1--;
        arg0++;
    }
    return var_v1 ^ -1;
}

u8 getEEPROMSaveSlot(s32 fileIndex) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if (fileIndex == D_global_asm_807EDEA8[i]) {
            return i;
        }
    }
    return 0;
}

// 2015 MMM Implications...
void eepromCopySlot(void) {
    u8 currentFileSaveSlot = getEEPROMSaveSlot(current_file);
    u8 temporaryFileSaveSlot = getEEPROMSaveSlot(3);

    if ((gameIsInAdventureMode() || gameIsInQuitGameMode()) && (currentFileSaveSlot != temporaryFileSaveSlot)) {
        void *src = &D_global_asm_807ECEA8[FILE_SIZE_BYTES * currentFileSaveSlot];
        void *dest = &D_global_asm_807ECEA8[FILE_SIZE_BYTES * temporaryFileSaveSlot];
        memcpy(dest, src, FILE_SIZE_BYTES);

        // Switch the two file indexes in the file mapping array using the XOR trick
        // It avoids using a temporary variable
        D_global_asm_807EDEA8[temporaryFileSaveSlot] = D_global_asm_807EDEA8[currentFileSaveSlot] ^ D_global_asm_807EDEA8[temporaryFileSaveSlot];
        D_global_asm_807EDEA8[currentFileSaveSlot] ^= D_global_asm_807EDEA8[temporaryFileSaveSlot];
        D_global_asm_807EDEA8[temporaryFileSaveSlot] = D_global_asm_807EDEA8[currentFileSaveSlot] ^ D_global_asm_807EDEA8[temporaryFileSaveSlot];
    }
}

void eepromWriteBitfield(u32 arg0, u16 arg1, u8 arg2) {
    s32 *var_t1;
    u8 bit_index;
    s32 var_v0;
    s32 var_v1;
    s32 bit;

    var_v0 = -1;
    var_v1 = 0;
    bit_index = arg1 & 0x1F;
    var_t1 = (s32 *)&D_global_asm_807ECEA8[(arg1 >> 5) << 2];
    while (arg2) {
        var_v0 ^= 1 << bit_index;
        var_v1 |= (arg0 & 1) << bit_index;
        arg0 >>= 1;
        bit_index++;
        arg2--;
        if (bit_index > 0x1F || arg2 == 0) {
            *var_t1 = (*var_t1 & var_v0) | var_v1;
            var_t1++;
            bit_index = 0;
            var_v1 = 0;
            var_v0 = -1;
        }
    }
}

s32 eepromReadBitfield(u16 arg0, u8 arg1) {
    s32 *var_t4;
    u8 var_a1;
    u8 var_t0;
    u8 var_t1;
    s32 var_t2;
    u8 var_v0;
    s32 var_v1;

    var_v1 = 0;
    var_v0 = arg0 & 0x1F;
    var_t0 = 0;
    var_t1 = arg0 & 0x1F;
    var_t2 = 0;
    var_a1 = arg1;
    var_t4 = (s32 *)&D_global_asm_807ECEA8[(arg0 >> 5) << 2];
    while (arg1) {
        var_t2 |= 1 << var_t1;
        var_t1++;
        arg1--;
        if ((var_t1 > 0x1F) || (arg1 == 0)) {
            var_t1 = 0;
            var_v1 |= ((u32) (*var_t4++ & var_t2) >> var_v0) << var_t0;
            var_t2 = 0;
            var_v0 = 0;
            var_t0 = -(arg1 - var_a1);
        }
    }
    return var_v1;
}

void eepromGetKongFieldOffset(s32 arg0, u8 arg1, u8 arg2, u16 *arg3, u8 *arg4) {
    *arg3 = *arg3 + D_global_asm_807ECEA0 + ((arg1) * 0xA1) + 0x320;
    *arg4 = 0;
    switch (arg0) {
        case 11:
            if (*arg4 == 0) {
                *arg4 = 1;
            }
            *arg3 += 3;
            // fallthrough
        case 10:
            if (*arg4 == 0) {
                *arg4 = 3;
            }
            *arg3 += 8;
            // fallthrough
        case 9:
            if (*arg4 == 0) {
                *arg4 = 8;
            }
            *arg3 += 4;
            // fallthrough
        case 8:
            if (*arg4 == 0) {
                *arg4 = 4;
            }
            *arg3 += 2;
            // fallthrough
        case 7:
            if (*arg4 == 0) {
                *arg4 = 2;
            }
            *arg3 += 3;
            // fallthrough
        case 6:
            if (*arg4 == 0) {
                *arg4 = 3;
            }
            *arg3 += 2;
            // fallthrough
        case 5:
            if (*arg4 == 0) {
                *arg4 = 2;
            }
            *arg3 += 2;
            // fallthrough
        case 4:
            if (*arg4 == 0) {
                *arg4 = 2;
            }
            *arg3 += 0x18;
            // fallthrough
        case 3:
            if (*arg4 == 0) {
                *arg4 = 3;
                *arg3 += arg2 * 3;
            }
            *arg3 += 0x38;
            // fallthrough
        case 2:
            if (*arg4 == 0) {
                *arg4 = 7;
                *arg3 += arg2 * 7;
            }
            *arg3 += 0x38;
        case 1:
            // fallthrough
            if (*arg4 == 0) {
                *arg4 = 7;
                *arg3 += arg2 * 7;
            }
            break;
    }
}

void eepromGetSaveDataSectionOffset(s32 arg0, u8 arg1, u16 *arg2, u8 *arg3) {
    *arg2 = *arg2 + D_global_asm_807ECEA0 + 0x645;
    *arg3 = 0;
    switch (arg0) {
        case 15:
            if (*arg3 == 0) {
                *arg3 = 2;
            }
            *arg2 += 0x18;
            // fallthrough
        case 16:
            if (*arg3 == 0) {
                *arg3 = 0x18;
            }
            *arg2 += 0x16;
            // fallthrough
        case 14:
            if (*arg3 == 0) {
                *arg3 = 0x16;
            }
            *arg2 += 1;
            // fallthrough
        case 13:
            if (*arg3 == 0) {
                *arg3 = 1;
            }
            *arg2 += 2;
            // fallthrough
        case 12:
            if (*arg3 == 0) {
                *arg3 = 2;
            }
            break;
    }
}

void eepromGetGlobalFieldOffset(s32 arg0, u8 arg1, u16 *arg2, u8 *arg3) {
    *arg2 = (((((((D_global_asm_807ECEA0 + 0x6B7) & 0xFFC0) + 0x27) & 0xFFF8) * 4) + 0x3F) & 0xFFC0) + 0x40;
    *arg3 = 0;
    switch (arg0) {
        case 32:
            if (*arg3 == 0) {
                *arg3 = 1;
            }
            *arg2 += 3;
            // fallthrough
        case 31:
            if (*arg3 == 0) {
                *arg3 = 3;
            }
            *arg2 += 2;
            // fallthrough
        case 30:
            if (*arg3 == 0) {
                *arg3 = 2;
            }
            *arg2 += 0x2D;
            // fallthrough
        case 29:
            if (*arg3 == 0) {
                *arg3 = 9;
                *arg2 += arg1 * 9;
            }
            *arg2 += 0x19;
            // fallthrough
        case 28:
            if (*arg3 == 0) {
                *arg3 = 5;
                *arg2 += arg1 * 5;
            }
            *arg2 += 0x19;
            // fallthrough
        case 27:
            if (*arg3 == 0) {
                *arg3 = 5;
                *arg2 += arg1 * 5;
            }
            *arg2 += 0x19;
            // fallthrough
        case 26:
            if (*arg3 == 0) {
                *arg3 = 5;
                *arg2 += arg1 * 5;
            }
            *arg2 += 0x2D;
            // fallthrough
        case 25:
            if (*arg3 == 0) {
                *arg3 = 9;
                *arg2 += arg1 * 9;
            }
            *arg2 += 0x19;
            // fallthrough
        case 24:
            if (*arg3 == 0) {
                *arg3 = 5;
                *arg2 += arg1 * 5;
            }
            *arg2 += 0x19;
            // fallthrough
        case 23:
            if (*arg3 == 0) {
                *arg3 = 5;
                *arg2 += arg1 * 5;
            }
            *arg2 += 0x19;
            // fallthrough
        case 22:
            if (*arg3 == 0) {
                *arg3 = 5;
                *arg2 += arg1 * 5;
            }
            *arg2 += 0x4B;
            // fallthrough
        case 21:
            if (*arg3 == 0) {
                *arg3 = 0xF;
                *arg2 += arg1 * 0xF;
            }
            *arg2 += 0x19;
            // fallthrough
        case 20:
            if (*arg3 == 0) {
                *arg3 = 5;
                *arg2 += arg1 * 5;
            }
            *arg2 += 0x19;
            // fallthrough
        case 19:
            if (*arg3 == 0) {
                *arg3 = 5;
                *arg2 += arg1 * 5;
            }
            *arg2 += 0x19;
            // fallthrough
        case 18:
            if (*arg3 == 0) {
                *arg3 = 5;
                *arg2 += arg1 * 5;
            }
            *arg2 += 0x11;
        case 17:
            // fallthrough
            if (*arg3 == 0) {
                *arg3 = 0x12;
            }
    }
}

void eepromCalculateTotalModelCount(s32 arg0, s32 arg1, u8 arg2, u16 *arg3, s8 *arg4) {
    s32 i;
    *arg3 += 800;
    for (i = 0; i < arg2; i++) {
        *arg3 += modelTypeCountGet(i);
    }
    *arg4 = 1;
}

void eepromGetSectorOffset(u16 *arg0, u8 *arg1, s32 arg2, u8 arg3, u8 arg4, u8 arg5) {
    *arg0 = arg5 * FILE_SIZE;
    if (arg2 >= 0x11) {
        eepromGetGlobalFieldOffset(arg2, arg4, arg0, arg1);
    } else if (arg2 >= 0xC) {
        eepromGetSaveDataSectionOffset(arg2, arg4, arg0, arg1);
    } else if (arg2 > 0) {
        eepromGetKongFieldOffset(arg2, arg3, arg4, arg0, arg1);
    } else {
        eepromCalculateTotalModelCount(arg2, arg3, arg4, arg0, arg1);
    }
}

extern u8 *D_global_asm_80746800;

u32 eepromScaleFieldValue(s32 arg0, u32 arg1, s32 arg2) {
    f32 var_f0;

    switch (arg0) {
    case 17:
        var_f0 = 5.0f;
        if (arg2 != 0) {
            var_f0 = 1.0f / var_f0;
        }
        arg1 *= var_f0;
        break;
    case 21:
        var_f0 = 50.0f;
        if (arg2 != 0) {
            var_f0 = 1.0f / var_f0;
        }
        arg1 *= var_f0;
        break;
    case 18:
    case 19:
    case 20:
    case 22:
    case 23:
    case 24:
    case 26:
    case 27:
    case 28:
        if (arg2 != 0) {
            arg1 = _strchr(D_global_asm_80746800, (s32) arg1) - D_global_asm_80746800;
        } else {
            arg1 = D_global_asm_80746800[arg1];
        }
        break;
    }
    return arg1;
}

// TODO: Is arg4 u8?
void eepromSetField(s32 arg0, u8 arg1, u8 arg2, u8 fileIndex, u32 arg4) {
    u16 sp26;
    u8 sp25;

    eepromGetSectorOffset(&sp26, &sp25, arg0, arg1, arg2, getEEPROMSaveSlot(fileIndex));
    eepromWriteBitfield(eepromScaleFieldValue(arg0, arg4, 1), sp26, sp25);
}

s32 eepromGetField(s32 arg0, u8 arg1, u8 arg2, u8 fileIndex) {
    s32 temp;
    u16 sp22;
    u8 sp21;
    u8 slot;

    slot = getEEPROMSaveSlot(fileIndex);
    eepromGetSectorOffset(&sp22, &sp21, arg0, arg1, arg2, slot);
    temp = eepromReadBitfield(sp22, sp21);
    return eepromScaleFieldValue(arg0, temp, 0);
}

s32 eepromGetNextSaveCount(u8 fileIndex) {
    return eepromGetField(0x10, 0, 0, fileIndex) + 1;
}

void eepromClearSlotData(u8 fileIndex, s32 arg1) {
    u8 slot;
    u8 *addr;

    slot = getEEPROMSaveSlot(fileIndex);
    addr = &D_global_asm_807ECEA8[slot * FILE_SIZE_BYTES];
    current_file = fileIndex;
    bzero(addr, FILE_SIZE_BYTES);
    eepromSetField(0xC, 0, 0, fileIndex, 1);
    eepromSetField(0xF, 0, 0, fileIndex, fileIndex);
    if (arg1) {
        eepromDispatchCommand(1);
    }
}

void eepromSetCurrentSlot(u8 fileIndex, s32 arg1) {
    current_file = fileIndex;
    eepromClearSlotData(fileIndex, FALSE);
    if (eepromGetField(0xF, 0, 0, 3) == fileIndex) {
        eepromClearSlotData(3, FALSE);
    }
    if (arg1) {
        eepromDispatchCommand(1);
    }
}

void eepromInitConfigs(u8 arg0) {
    s32 i;

    if (arg0 & 1) {
        eepromSetField(0x11, 0, 0, 0, 0);
    }
    if (arg0 & 2) {
        for (i = 0; i < 5; i++) {
            eepromSetField(0x15, 0, i, 0, D_global_asm_807467EC[i]);
            eepromSetField(0x12, 0, i, 0, ' ');
            eepromSetField(0x13, 0, i, 0, ' ');
            eepromSetField(0x14, 0, i, 0, ' ');
        }
    }
    if (arg0 & 4) {
        for (i = 0; i < 5; i++) {
            eepromSetField(0x19, 0, i, 0, D_global_asm_80757044[i].score);
            eepromSetField(0x16, 0, i, 0, D_global_asm_80757044[i].initials[0]);
            eepromSetField(0x17, 0, i, 0, D_global_asm_80757044[i].initials[1]);
            eepromSetField(0x18, 0, i, 0, D_global_asm_80757044[i].initials[2]);
            D_global_asm_80744548[i] = D_global_asm_80757044[i];
        }
    }
    if (arg0 & 8) {
        for (i = 0; i < 5; i++) {
            eepromSetField(0x1D, 0, i, 0, D_global_asm_80757064[i].score);
            eepromSetField(0x1A, 0, i, 0, D_global_asm_80757064[i].initials[0]);
            eepromSetField(0x1B, 0, i, 0, D_global_asm_80757064[i].initials[1]);
            eepromSetField(0x1C, 0, i, 0, D_global_asm_80757064[i].initials[2]);
            D_global_asm_80744568[i] = D_global_asm_80757064[i];
        }
    }
    if (arg0 & 0x10) {
        eepromSetField(0x1E, 0, 0, 0, 0);
    }
    if (arg0 & 0x20) {
        eepromSetField(0x1F, 0, 0, 0, 0);
    }
}

void eepromResetGlobalData(void) {
    clearGlobalFlags();
    eepromInitConfigs(0xFF);
}

void eepromRequestValidateSlots(void) {
    eepromDispatchCommand(3);
}

#if !defined(NONMATCHING) || defined(NMOFF_eepromValidateSaveSlots)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/saveFile/eepromValidateSaveSlots.s")
#else
// C: imported/global_asm/eepromValidateSaveSlots.c (tools/import_fn.py)
#endif

extern s8 D_global_asm_80744530;
extern u8 D_global_asm_807550C8;
extern s16 D_global_asm_807ECEA0;

/*
void eepromValidateSaveSlots(void) {
    u8 sp7C[4];
    u8 sp78[4];
    s32 csum1;
    s32 temp_s2;
    u32 temp_s2_2;
    u8 temp_s6;
    u16 temp_t3;
    u16 temp_t9;
    u8 temp_v0;
    u8 var_fp;
    u8 var_s0_4;
    s32 j;
    u8 var_s2;
    s32 i;
    u8 *var_s0_2;
    u8 var_s0;
    u8 var_s5;
    s32 csum2;
    u16 temp0;
    u16 temp1;

    var_fp = 0;
    memcpy(&D_global_asm_807ECEA8, &D_global_asm_807ED6A8, 0x800U);
    for (i = 0; i < 4; i++) {
        D_global_asm_807EDEA8[i] = i;
        sp78[i] = 0xFF;
    }
    i = 0;
    while (i < 4) {
        i++;
        var_s0 = TRUE;
        temp_t9 = FILE_SIZE_BYTES;
        temp0 = temp_t9 * i;
        temp1 = (temp0 / 4) - 1;
        csum1 = &D_global_asm_807ED6A8.s32v[temp1];
        csum2 = eepromCalculateCrc32(&D_global_asm_807ED6A8.u8v[temp0], temp_t9 - 4);
        if (csum1 != csum2) {
            var_s0 = FALSE;
            eepromClearSlotData(i, 0);
            eepromSetField(0xF, 0U, 0U, i, 0xFF);
        }
        sp7C[i] = var_s0;
        var_fp |= (!var_s0);

    }
    for (i = 0; i < 4; i++) {
        if (sp7C[i] != 0) {
            if (eepromGetField(0xD, 0U, 0U, i)) {
                temp_v0 = eepromGetField(0xF, 0U, 0U, i);
                var_s5 = temp_v0;
                for (j = 0; (j < 4) && (temp_v0 == var_s5); j++) {
                    if ((j != i) && sp7C[j]) {
                        if ((eepromGetField(0xD, 0U, 0U, j)) && (eepromGetField(0xF, 0U, 0U, j) == temp_v0)) {
                            temp_s2_2 = eepromGetField(0x10, 0U, 0U, i);
                            if (eepromGetField(0x10, 0U, 0U, j) >= temp_s2_2) {
                                var_s5 = 0xFF;
                                eepromClearSlotData(i, 0);
                                eepromSetField(0xF, 0U, 0U, i, 0xFF);
                                var_fp |= 1;
                            }
                        }
                    }
                }
                sp78[i] = var_s5;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        var_s2 = FALSE;
        for (j = 0; j < 4 && !var_s2; j++) {
            if (i = sp78[j]) {
                var_s2 = TRUE;
            }
        }
        if (!var_s2) {
            for (j = 0; (j < 4) && (!var_s2); j++) {
                if (sp78[j] == 0xFF) {
                    sp78[j] = i;
                    var_s2 = TRUE;
                    eepromSetField(0xF, 0U, 0U, j, i);
                }
            }
        }
    }
    D_global_asm_807EDEA8[0] = sp78[0];
    D_global_asm_807EDEA8[1] = sp78[1];
    D_global_asm_807EDEA8[2] = sp78[2];
    D_global_asm_807EDEA8[3] = sp78[3];
    var_s0_4 = TRUE;
    temp_t3 = FOUR_FILE_SIZE_BYTES;
    temp1 = ((temp_t3 + 0x40) / 4) - 1;
    csum1 = &D_global_asm_807ED6A8.s32v[temp1];
    csum2 = eepromCalculateCrc32(&D_global_asm_807ED6A8.u8v[temp_t3], 0x3CU);
    if (csum1 != csum2) {
        var_s0_4 = FALSE;
        eepromResetGlobalData();
    }
    D_global_asm_807550C8 = eepromGetField(0x1F, 0U, 0U, 0U);
    D_global_asm_80744530 = eepromGetField(0x20, 0U, 0U, 0U);
    if (D_global_asm_807550C8 > 0) {
        D_global_asm_807550C8 = 0;
        eepromSetField(0x1F, 0U, 0U, 0U, 0);
    }
    if (var_fp | (!var_s0_4)) {
        eepromDispatchCommand(1);
    }
}
*/

void eepromResetAllSlots(void) {
    s32 fileIndex;
    s32 currentFileBackup;

    currentFileBackup = current_file;
    // Setup EEPROM file mapping in normal order: 0, 1, 2, 3
    for (fileIndex = 0; fileIndex < 4; fileIndex++) {
        D_global_asm_807EDEA8[fileIndex] = fileIndex;
    }
    bzero(&D_global_asm_807ECEA8, 0x800); // Clear the EEPROM copy
    eepromResetGlobalData();
    for (fileIndex = 0; fileIndex < 4; fileIndex++) {
        eepromClearSlotData(fileIndex, fileIndex == 3);
    }
    current_file = currentFileBackup;
}

void eepromReadAllSectors(void) {
    s32 i;
    s32 var_s2;
    u8 *var_s1;
    s32 size;

    var_s2 = 0;
    var_s1 = (u8 *)&D_global_asm_807ED6A8;
    if (D_global_asm_807EDEAC != 2) {
        eepromResetAllSlots();
        D_global_asm_807467CC = 1;
        return;
    }
    D_global_asm_807467C4 = 1;
    for (i = 0; i < 0x100 && (var_s2 == 0); i++) {
        var_s2 |= osEepromRead(&D_global_asm_807ECCF0, i, var_s1);
        sleepMilliseconds(15.0f);
        if (D_global_asm_80744460 != 0) {
            D_global_asm_807467C4 = 0;
            return;
        }
        var_s1 += 8;
    }
    D_global_asm_807467C4 = 0;
    D_global_asm_807467CC = 1;
    if (var_s2 == 0) {
        var_s2 = func_dk64_boot_80002B0C(&D_global_asm_807ED6A8.u8v[SAVE_DATA_SIZE_BYTES], D_global_asm_807467C0);
    }
    if (var_s2 != 0) {
        eepromResetAllSlots();
    }
    eepromRequestValidateSlots();
}

#if !defined(NONMATCHING) || defined(NMOFF_eepromSaveRecords)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/saveFile/eepromSaveRecords.s")
#else
// C: imported/global_asm/eepromSaveRecords.c (tools/import_fn.py)
#endif

void osWritebackDCacheAll(void);
extern s8 D_global_asm_807467E4;
extern f32 D_global_asm_807467E8;
extern u8 D_global_asm_807ECD08;

/*
void eepromSaveRecords(s32 arg0) {
    Union807ED6A8 sp860;
    Union807ED6A8 sp60;
    u8 *sp5C;
    u16 temp_s2;
    u16 temp_t3;
    s32 temp_v1;
    u8 var_s0;
    s32 var_s0_2;
    u16 var_s1_2;
    s32 *temp_t8;
    s32 *temp_t9;
    u16 temp;

    sp5C = &D_global_asm_807ECD08;
    if (D_global_asm_807EDEAC != 2) {
        return;
    }
    _sprintf(&D_global_asm_807ECEA8[SAVE_DATA_SIZE_BYTES], D_global_asm_807467C0);
    memcpy(&sp860, &D_global_asm_807ECEA8, 0x800U);
    memcpy(&sp60, &D_global_asm_807ED6A8, 0x800U);
    if (arg0 == 0) {
        eepromCopySlot();
        for (var_s0 = 0; var_s0 < 4; var_s0++) {
            temp_t3 = FILE_SIZE_BYTES;
            temp_s2 = (((var_s0 + 1) * temp_t3) / 4) - 1;
            sp860.s32v[temp_s2] = eepromCalculateCrc32(&sp860.u8v[var_s0 * temp_t3], temp_t3 - 4);
        }
        var_s1_2 = 0;
    } else {
        var_s1_2 = FOUR_FILE_SIZE_BYTES / 8;
    }
    temp = ((FOUR_FILE_SIZE_BYTES + 0x40) / 4) - 1;
    sp860.s32v[temp] = eepromCalculateCrc32(&sp860.u8v[FOUR_FILE_SIZE_BYTES], 0x3CU);
    temp_v1 = 0x800 - FOUR_FILE_SIZE_BYTES;
    bzero((strlen(D_global_asm_807467C0) - temp_v1) + &sp860.u8v[0x840], (temp_v1 - strlen(D_global_asm_807467C0)) - 0x40);
    osWritebackDCacheAll();
    memcpy(&D_global_asm_807ED6A8.s32v[var_s1_2 * 2], &sp860.s32v[var_s1_2 * 2], 0x800 - (var_s1_2 * 8));
    while (*sp5C) {
        sleepMilliseconds(1.0f);
    }
    if (D_global_asm_80744460) {

    } else {
        D_global_asm_807467C4 = 1;
        while (var_s1_2 < 0x100) {
            D_global_asm_807467E4 = 0x1E;
            temp_t8 = &sp60.s32v[var_s1_2 * 2];
            temp_t9 = &sp860.s32v[var_s1_2 * 2];
            var_s0_2 = 0;
            D_global_asm_807467E8 = (f32) var_s1_2 * 0.00390625f;
            if ((temp_t8[0] != temp_t9[0]) || ((temp_t8[1] != temp_t9[1])) || (temp_t8[2] != temp_t9[2]) || (temp_t8[3] != temp_t9[3])) {
                while (TRUE) {
                    if (D_global_asm_80744460 != 0) {
                        break;
                    }
                    osEepromWrite(&D_global_asm_807ECCF0, var_s1_2 + var_s0_2, &sp860.s32v[(var_s1_2 * 2) + (var_s0_2 * 2)]);
                    sleepMilliseconds(15.0f);
                    var_s0_2++;
                    if (var_s0_2 == 2) {
                        goto block_20;
                    }
                }
                break;
            } else {
block_20:
                var_s1_2 += 2;
            }
        }
    }
    D_global_asm_807467C4 = 0;
}
*/

void eepromSaveRecordsAll(void) {
    eepromSaveRecords(0);
}

void eepromSaveRecordsOffset(void) {
    eepromSaveRecords(1);
}

void eepromRefillHalfConsumables(void) {
    s32 kongIndex;

    if (anyKongUsesAbilityEnergy()) {
        D_global_asm_807FC950[0].crystals = 0.5 * slotQueueGetMaxValue(5, 0);
    }
    if (isFlagSet(PERMFLAG_ITEM_MOVE_ORANGETHROWING, FLAG_TYPE_PERMANENT)) {
        D_global_asm_807FC950[0].oranges = 0.5 * slotQueueGetMaxValue(4, 0);
    }
    // Camera/Shockwave Unlocked
    if (isFlagSet(PERMFLAG_ITEM_MOVE_SHOCKWAVE_CAMERA, FLAG_TYPE_PERMANENT)) {
        D_global_asm_807FC950[0].film = 0.5 * slotQueueGetMaxValue(6, 0);
    }
    if (D_global_asm_807FC952 != 0) {
        D_global_asm_807FC950[0].standardAmmo = 0.5 * slotQueueGetMaxValue(2, 0);
    }
    for (kongIndex = 0; kongIndex < 5; kongIndex++) {
        current_character_index[0] = kongIndex;
        if (D_global_asm_807FC950[0].character_progress[kongIndex].instrument != 0) {
            D_global_asm_807FC950[0].character_progress[kongIndex].instrument_ammo = 0.5 * slotQueueGetMaxValue(7, 0);
        }
    }
    current_character_index[0] = 0; // DK
}

extern s8 D_global_asm_80750AC0;
extern s32 D_global_asm_80750AB0;

// loadTheGame()
void eepromLoadPlayerData(u8 fileIndex, s32 arg1) {
    CharacterProgress *phi_fp;
    s32 kongIndex;
    s32 levelIndex;
    s32 byteIndex;
    
    phi_fp = D_global_asm_807FC950[0].character_progress;
    D_global_asm_80750AC0 = 1;
    playerResetSpawnGlobals();
    memcpy(&D_global_asm_807ECEA8, &D_global_asm_807ED6A8, 0x800);
    current_file = fileIndex;
    current_character_index[0] = 0; // DK
    if (eepromGetField(0xD, 0, 0, fileIndex) == 0) {
        eepromClearSlotData(fileIndex, FALSE);
    }
    if (arg1 != 0) {
        eepromCopySlot();
    }
    cc_number_of_players = 0;
    D_global_asm_807FC950->melons = eepromGetField(0xC, 0, 0, fileIndex);
    healthRefill(0);
    collectibleCountsClear();
    D_global_asm_80750AB0 = eepromGetField(0xE, 0, 0, fileIndex);
    for (kongIndex = 0; kongIndex < 5; kongIndex++) {
        for (byteIndex = 0; byteIndex < 5; byteIndex++) {
            ((u8*)phi_fp)[byteIndex] = eepromGetField(byteIndex + 4, kongIndex, 0, fileIndex);
        }
        phi_fp->coins = eepromGetField(9, kongIndex, 0, fileIndex);
        phi_fp->unk5 = eepromGetField(0xA, kongIndex, 0, fileIndex);
        if (eepromGetField(0xB, kongIndex, 0, fileIndex)) {
            phi_fp->unk5 |= 0x80;
        }
        
        for (levelIndex = 0; levelIndex < 8; levelIndex++) {
            phi_fp->coloured_bananas[levelIndex] = eepromGetField(1, kongIndex, levelIndex, fileIndex);
            phi_fp->coloured_bananas_fed_to_tns[levelIndex] = eepromGetField(2, kongIndex, levelIndex, fileIndex);
            D_global_asm_807FC930[levelIndex] = phi_fp->coloured_bananas_fed_to_tns[levelIndex] + D_global_asm_807FC930[levelIndex];
            phi_fp->golden_bananas[levelIndex] = eepromGetField(3, kongIndex, levelIndex, fileIndex);

        }
        phi_fp++;
    }
    if (arg1 != 0) {
        eepromRefillHalfConsumables();
    }
    current_character_index[0] = 0;
}

void eepromRequestSaveRecords(void) {
    eepromDispatchCommand(2);
}

// saveTheGame()
void eepromSavePlayerData(void) {
    s32 kongIndex;
    u32 temp_s1;
    u32 phi_s0;
    s32 byteIndex;
    CharacterProgress *phi_s7;
    s32 levelIndex;

    if ((cc_number_of_players == 1) && (gameIsInQuitGameMode() || gameIsInAdventureMode())) {
        phi_s7 = D_global_asm_807FC950[0].character_progress;
        phi_s0 = playTimeGetSeconds();
        temp_s1 = eepromGetNextSaveCount(current_file);
        if (phi_s0 >= 0x400000) {
            phi_s0 = -1;
        }
        eepromSetField(0xD, 0, 0, current_file, 1);
        eepromSetField(0xE, 0, 0, current_file, phi_s0);
        eepromSetField(0xC, 0, 0, current_file, D_global_asm_807FC950[0].melons);
        eepromSetField(0xF, 0, 0, current_file, current_file);
        eepromSetField(0x10, 0, 0, current_file, temp_s1);
        for (kongIndex = 0; kongIndex < 5; kongIndex++) {
            for (byteIndex = 0; byteIndex < 5; byteIndex++) {
                // TODO: Better way to match this?
                eepromSetField(byteIndex + 4, kongIndex, 0, current_file, ((u8*)phi_s7)[byteIndex]);
            }
            eepromSetField(9, kongIndex, 0, current_file, phi_s7->coins);
            eepromSetField(0xA, kongIndex, 0, current_file, phi_s7->unk5 & 0x7F);
            eepromSetField(0xB, kongIndex, 0, current_file, (phi_s7->unk5 >> 7) & 1);
            for (levelIndex = 0; levelIndex < 8; levelIndex++) {
                eepromSetField(1, kongIndex, levelIndex, current_file, phi_s7->coloured_bananas[levelIndex]);
                eepromSetField(2, kongIndex, levelIndex, current_file, phi_s7->coloured_bananas_fed_to_tns[levelIndex]);
                eepromSetField(3, kongIndex, levelIndex, current_file, phi_s7->golden_bananas[levelIndex]);
            }
            phi_s7++;
        }
        eepromDispatchCommand(1);
    }
}

void eepromThreadMain(s32 arg0) {
    s32 sp2C;

    while (TRUE) {
        osRecvMesg(&D_global_asm_807F02B8, (void **)&sp2C, 1);
        D_global_asm_807467D0[sp2C]();
    }
}

void eepromInit(void) {
    eepromInitModelCount();
    D_global_asm_807EDEAC = osEepromProbe(&D_global_asm_807ECCF0);
    osCreateMesgQueue(&D_global_asm_807EE0D0, &D_global_asm_807EE0B0, 8);
    osCreateMesgQueue(&D_global_asm_807F02B8, (void **)&D_global_asm_807F0298, 8);
    osCreateThread((OSThread *)&D_global_asm_807EE0E8, 9, (void (*)(void *))eepromThreadMain, 0, &D_global_asm_807F0298, 0xC);
    osStartThread((OSThread *)&D_global_asm_807EE0E8);
    D_global_asm_807467E0 = 1;
    eepromDispatchCommand(0);
}

u8 *getFlagBlockAddress(u8 flagType) {
    s32 temp_t6;
    u8 *phi_v1;
    phi_v1 = NULL;
    switch (flagType) {
        case FLAG_TYPE_PERMANENT:
            if ((gameIsInDKTVMode()) || (cc_number_of_players >= 2)) {
                flagsClearAllBank2(); // clearTemporaryFlags()
                bzero(&D_global_asm_807EDEB0, FILE_SIZE_BYTES);
                phi_v1 = (u8 *)&D_global_asm_807EDEB0;
            } else {
                phi_v1 = &D_global_asm_807ECEA8[getEEPROMSaveSlot(current_file) * FILE_SIZE_BYTES];
            }
            break;
        case FLAG_TYPE_GLOBAL:
            phi_v1 = &D_global_asm_807ECEA8[FOUR_FILE_SIZE_BYTES];
            break;
    }
    return phi_v1;
}

u8 eepromReadChecksumBit(u16 arg0, u8 arg1) {
    u8 phi_v1;
    u16 sp24;
    u8 sp23;

    phi_v1 = 0;
    if (gameIsInAdventureMode()) {
        eepromGetSectorOffset(&sp24, &sp23, 0, 0, arg1, getEEPROMSaveSlot(current_file));
        phi_v1 = eepromReadBitfield(sp24 + arg0, 1);
    }
    return phi_v1;
}

void eepromWriteChecksumBit(u16 arg0, u8 arg1, u8 arg2) {
    u16 sp26;
    u8 sp25;

    if (gameIsInAdventureMode()) {
        eepromGetSectorOffset(&sp26, &sp25, 0, 0, arg2, getEEPROMSaveSlot(current_file));
        eepromWriteBitfield(arg1, sp26 + arg0, 1);
    }
}
