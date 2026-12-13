// eepromValidateSaveSlots: C from the decomp_dk64 repo (its src/global/104F0_eeprom.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_eepromValidateSaveSlots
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



void eepromValidateSaveSlots(void) {
    u32 globalOk;
    u8 found;
    u16 off;
    s32 i;
    u32 crc;
    u16 len;
    u32 hit;
    u8 valid[4];
    u8 sectorOrder[4];
    s32 j;
    u16 idx;
    u32 ok;
    u32 stored;
    u8 *data;
    u8 failed;
    u8 version;

    failed = 0;
    memcpy(D_global_asm_807ECEA8, D_global_asm_807ED6A8, 0x800);
    for (i = 0; i < 4; i++) {
        D_global_asm_807EDEA8[i] = i;
        sectorOrder[i] = 0xFF;
    }
    for (i = 0; i < 4; i++) {
        ok = 1;
        off = (EEPROM_SLOT_BITS / 8) * i;
        data = off + D_global_asm_807ED6A8;
        idx = (((i + 1) * (EEPROM_SLOT_BITS / 8)) / 4) - 1;
        stored = ((u32 *)D_global_asm_807ED6A8)[idx];
        len = (EEPROM_SLOT_BITS / 8) - 4;
        crc = eepromCalculateCrc32(data, len);
        if (stored != crc) {
            ok = 0;
            eepromClearSlotData((u8)i & 0xFF, 0);  // ORIG: andi s3,s4,0xff at 0x14ec ((u8)i) then andi a0,s3,0xff at 0x14f4 (& 0xFF) for this unprototyped K&R call
            eepromSetField(EEPROM_FIELD_FILE_INDEX, 0, 0, i, 0xFF);
        }
        failed |= (ok == 0);
        valid[i] = ok;
    }
    for (i = 0; i < 4; i++) {
        if (valid[i] != 0) {
            if (eepromGetField(EEPROM_FIELD_FILE_USED, 0, 0, i) != 0) {
                found = version = eepromGetField(EEPROM_FIELD_FILE_INDEX, 0, 0, i);
                for (j = 0; j < 4 && found == version; j++) {
                    if (j != i && valid[j] != 0) {
                        if (eepromGetField(EEPROM_FIELD_FILE_USED, 0, 0, j) != 0 && eepromGetField(EEPROM_FIELD_FILE_INDEX, 0, 0, j) == version) {
                            if ((u32)eepromGetField(EEPROM_FIELD_SAVE_COUNT, 0, 0, i) > (u32)eepromGetField(EEPROM_FIELD_SAVE_COUNT, 0, 0, j)) {
                                continue;
                            }
                            found = 0xFF;
                            eepromClearSlotData((u8)i & 0xFF, 0);  // ORIG: andi a0,s3,0xff at 0x1630 re-masks the (u8)i value (andi s3,s4,0xff at 0x156c) for this unprototyped K&R call
                            eepromSetField(EEPROM_FIELD_FILE_INDEX, 0, 0, i, 0xFF);
                            failed |= 1;
                        }
                    }
                }
                sectorOrder[i] = found;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        hit = 0;
        for (j = 0; j < 4 && hit == 0; j++) {
            if (sectorOrder[j] == i) {
                hit = 1;
            }
        }
        if (hit == 0) {
            for (j = 0; j < 4 && hit == 0; j++) {
                if (sectorOrder[j] == 0xFF) {
                    sectorOrder[j] = i;
                    hit = 1;
                    eepromSetField(EEPROM_FIELD_FILE_INDEX, 0, 0, j, i);
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        D_global_asm_807EDEA8[i] = sectorOrder[i];
    }
    globalOk = 1;
    off = EEPROM_GLOBAL_BIT_OFFSET / 8;
    idx = ((EEPROM_GLOBAL_BIT_OFFSET / 8) + 0x40) / 4 - 1;
    stored = ((u32 *)D_global_asm_807ED6A8)[idx];
    crc = eepromCalculateCrc32(D_global_asm_807ED6A8 + off, 0x3C);
    if (stored != crc) {
        globalOk = 0;
        eepromResetGlobalData();
    }
    failed |= (globalOk == 0);
    D_global_asm_807550C8 = eepromGetField(EEPROM_FIELD_LANGUAGE, 0, 0, 0);
    D_global_asm_80744530 = eepromGetField(EEPROM_FIELD_CAM_AUTO_ROTATE, 0, 0, 0);
    if (D_global_asm_807550C8 > 0) {
        D_global_asm_807550C8 = 0;
        eepromSetField(EEPROM_FIELD_LANGUAGE, 0, 0, 0, D_global_asm_807550C8);
    }
    if (failed != 0) {
        eepromDispatchCommand(1);
    }
}
void eepromResetAllSlots(void);


extern OSMesgQueue D_global_asm_807ECCF0;
void eepromReadAllSectors(void);
void eepromSaveRecords(s32 recordsOnly);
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
