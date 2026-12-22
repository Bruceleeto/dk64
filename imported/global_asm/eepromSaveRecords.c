// eepromSaveRecords: C from the decomp_dk64 repo (its src/global/104F0_eeprom.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_eepromSaveRecords
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "proto/boot/3630_string.h"
#include "proto/boot/3D20_sprintf.h"
#include "proto/global/104F0_eeprom.h"
#include "proto/global/10D2D0_health_hud.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"
extern s16 D_global_asm_807ECEA0;
extern u8 D_global_asm_807ECEA8[0x800];
extern u8 D_global_asm_807ED6A8[0x800];
extern u8 D_global_asm_807EDEA8[4];
extern s32 D_global_asm_807EDEAC;
#define EEPROM_SLOT_BITS ((((D_global_asm_807ECEA0 + 0x6B7) & ~0x3F) + 0x27) & ~7)
#define EEPROM_GLOBAL_BIT_OFFSET (((EEPROM_SLOT_BITS * 4) + 0x3F) & ~0x3F)
extern const u8 D_80757020[4];
extern const u8 D_80757024[30];
extern const MenuHighScoreEntry sRambiDefaultHighScores[5];
extern const MenuHighScoreEntry sEnguardeDefaultHighScores[5];
extern u32 sCrc32Table[256];
extern const u8 *D_global_asm_807467C0;
extern s8 D_global_asm_807467C4;
extern u8 gEepromCurrentSlot;
extern s8 gEepromLoaded;
extern void (*sEepromCommandHandlers[4])(void);
extern s8 gEepromInitDone;
extern s8 D_global_asm_807467E4;
extern f32 D_global_asm_807467E8;
extern s32 gEepromDefaultScores[5];
extern u8 *gInitialsCharset;
void eepromInitModelCount(void);


extern s8 D_global_asm_80746834;

extern OSMesgQueue gSleepTimerQueue;
void sleepMilliseconds(f32 ms);


extern s8 _binary_bin_global_asm_f3dex2_bin_end;

extern OSMesgQueue gEepromCmdQueue;
void eepromDispatchCommand(s32 cmd);
u32 eepromCalculateCrc32(u8 *data, u16 length);
u8 eepromGetSectorForSlot(s32 slot);
void eepromCopySlot(void);
void eepromWriteBitfield(u32 arg0, u16 arg1, u8 arg2);
s32 eepromReadBitfield(u16 arg0, u8 arg1);
void eepromGetKongFieldOffset(s32 field, u8 index, u8 subIndex, u16 *offset, u8 *width);
void eepromGetSaveDataSectionOffset(s32 field, u8 index, u16 *offset, u8 *width);
void eepromGetGlobalFieldOffset(s32 field, u8 index, u16 *offset, u8 *width);
void eepromCalculateTotalModelCount(s32 field, s32 index, u8 count, u16 *offset, u8 *width);
void eepromGetSectorOffset(u16 *offset, u8 *width, s32 field, u8 index, u8 subIndex, u8 sector);
s32 eepromScaleFieldValue(s32 field, u32 value, s32 encode);
void eepromSetField(s32 field, u8 index, u8 subIndex, u8 slot, s32 value);
s32 eepromGetField(s32 field, u8 index, u8 subIndex, u8 slot);
s32 eepromGetNextSaveCount(u8 slot);
void eepromClearSlotData(u8 fileIndex, s32 arg1);
void eepromSetCurrentSlot(u8 slotId, s32 save);


extern MenuHighScoreEntry D_global_asm_80744548[];

extern MenuHighScoreEntry D_global_asm_80744568[];
void eepromInitConfigs(u8 mask);
void eepromResetGlobalData(void);
void eepromRequestValidateSlots(void);


extern u8 D_global_asm_807550C8;

extern u8 D_global_asm_80744530;
void eepromValidateSaveSlots(void);
void eepromResetAllSlots(void);


extern OSMesgQueue D_global_asm_807ECCF0;
void eepromReadAllSectors(void);



void eepromSaveRecords(s32 recordsOnly) {
    s32 j;
    u16 sector;
    s32 offset;
    u16 len;
    u16 idx;
    u16 a;
    u16 b;
    u8 i;
    u8 workingData[0x800];
    u8 savedData[0x800];
    volatile u8 *contReadPending; // controller-read-pending flag; this runs on eepromThreadMain while the main thread (controllerUpdate) clears it
    s32 pad;
    contReadPending = &D_global_asm_807ECD08;
    if (D_global_asm_807EDEAC == 2) {
        _sprintf((((EEPROM_GLOBAL_BIT_OFFSET + 0x207) & ~7) / 8) + D_global_asm_807ECEA8, D_global_asm_807467C0);
        memcpy(workingData, D_global_asm_807ECEA8, 0x800);
        memcpy(savedData, D_global_asm_807ED6A8, 0x800);
        if (recordsOnly == 0) {
            eepromCopySlot();
            for (i = 0; i < 4; i++) {
                a = i * (EEPROM_SLOT_BITS / 8);
                b = (((i + 1) * (EEPROM_SLOT_BITS / 8)) / 4) - 1;
                len = (EEPROM_SLOT_BITS / 8) - 4;
                ((u32 *)workingData)[b] = eepromCalculateCrc32(a + workingData, len);
            }
            sector = 0;
            offset = D_global_asm_807ECEA0;
            offset += 0x6B7;
            offset = (offset & ~0x3FU) + 0x27;
            offset = ((offset & ~7U) * 4) + 0x3F;
            offset &= ~0x3FU;
            offset /= 8;
        } else {
            offset = EEPROM_GLOBAL_BIT_OFFSET;
            offset /= 8;
            sector = offset / 8;
        }
        a = offset;
        b = ((offset + 0x40) / 4) - 1;
        offset = sector << 3;
        ((u32 *)workingData)[b] = eepromCalculateCrc32(a + workingData, 0x3C);
        bzero(strlen(D_global_asm_807467C0) - (0x800 - (EEPROM_GLOBAL_BIT_OFFSET / 8)) + workingData + 0x840, (0x800 - (EEPROM_GLOBAL_BIT_OFFSET / 8)) - strlen(D_global_asm_807467C0) - 0x40);
        osWritebackDCacheAll();
        memcpy(&((u64 *)D_global_asm_807ED6A8)[sector], &((u64 *)workingData)[sector], 0x800 - offset);
        while (*contReadPending != 0) {
            sleepMilliseconds(1.0f);
        }
        if (D_global_asm_807ECEA0 & ~0x3FU) {}  // FAKE: one dead read of D_global_asm_807ECEA0 through the unsigned 64-byte mask past memcpy: a use of &D_global_asm_807ECEA0 after memcpy so -8 wins the exact adjsave tie (s4 = -8, s7 = &D_global_asm_807ECEA0 at 0x1b28/0x1b38, s7 reused for &D_global_asm_807467C4 at 0x1e0c, Q0900) and an unsigned -64 use after the calls that keeps the arm-0 masks uncoloured (li at,-64 at 0x1c64/0x1c88, Q0555)
        if (_binary_bin_global_asm_f3dex2_bin_end != 0) {
            D_global_asm_807467C4 = 0;
        } else {
            D_global_asm_807467C4 = 1;
            for (idx = sector; idx < 0x100; idx += 2) {
                D_global_asm_807467E4 = 0x1E;
                D_global_asm_807467E8 = (f32)(u32)idx * 0.00390625f;
                if (((u64 *)savedData)[idx] != ((u64 *)workingData)[idx] ||
                    ((u64 *)savedData)[idx + 1] != ((u64 *)workingData)[idx + 1]) {
                    for (j = 0; j < 2; j++) {
                        if (_binary_bin_global_asm_f3dex2_bin_end != 0) {
                            D_global_asm_807467C4 = 0;
                            return;
                        }
                        osEepromWrite(&D_global_asm_807ECCF0, idx + j, workingData + idx * 8 + j * 8);
                        sleepMilliseconds(15.0f);
                    }
                }
            }
            D_global_asm_807467C4 = 0;
        }
    }
}
void eepromSaveRecordsAll(void);
void eepromSaveRecordsOffset(void);


extern u8 D_807FC952;
void eepromRefillHalfConsumables(void);


extern u8 D_global_asm_80750AC0;

extern s32 gPlayTimeBaseSeconds;

extern u16 gLevelCollectibleCounts[];

extern u8 cc_number_of_players;
void eepromLoadPlayerData(u8 slot, s32 fromCopy);
void eepromRequestSaveRecords(void);
void eepromSavePlayerData(void);
void eepromThreadMain(void *arg);


extern OSMesg gSleepTimerMesgs[];

extern OSThread gEepromThread;

extern OSMesg gEepromCmdMesgs[];
void eepromInit(void);


extern u8 sEepromScratchSlotBuffer[];
u8 *eepromGetSectionBuffer(u8 section);
u8 eepromReadChecksumBit(u16 bit, u8 index);
void eepromWriteChecksumBit(u16 bit, u8 value, u8 index);

#endif
