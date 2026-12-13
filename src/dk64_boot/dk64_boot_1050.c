#include "common.h"
void func_dk64_boot_80000A30(void);
void func_dk64_boot_800024E0(u8 **arg0, s32 *arg1, void *arg2);
s32 osPiRawStartDma(s32 direction, u32 devAddr, void *dramAddr, u32 size);

// Entry point of global_asm. A NON_MATCHING build can move it, so jump to the symbol.
#ifdef NONMATCHING
#define GLOBAL_ASM_ENTRY ((void (*)(OSMesgQueue *, s32))globalInit)
#else
#define GLOBAL_ASM_ENTRY ((void (*)(OSMesgQueue *, s32))0x805FB300)
#endif

extern u8 D_1050;
extern u8 D_11320;
extern u8 D_113F0;
extern u8 D_CBE70;
extern u8 D_D4B00;
extern u8 D_D6B00;
extern u8 D_D9A40;
extern u8 D_DF600;
extern u8 D_E6780;
extern u8 D_EA0B0;
extern u8 D_F41A0;
extern u8 D_FD2F0;
extern u8 D_101A40;
extern u8 romAssetBin;
extern u8 D_188AF20;
extern u8 D_1897860;
extern u8 D_1A97280;
extern u8 D_1ABCBF0;
extern u8 D_1FED020;

extern s8 D_dk64_boot_8000DCB0;
extern s32 D_dk64_boot_8000DCB4;
extern OverlayInfoStruct gOverlayTable[];
extern OSViMode osViModeTable[];
extern s32 D_dk64_boot_8000DE74[3];

extern OSMesg D_dk64_boot_80011520;
extern OSMesgQueue D_dk64_boot_80011548;
extern OSThread D_dk64_boot_80011560;
extern OSThread D_dk64_boot_80012710;
extern u32 D_dk64_boot_800138C0;

void func_dk64_boot_80000450(s32 devAddr, s32 arg1, void *dramAddr) {
    u32 size = arg1 - devAddr;
    osInvalDCache(dramAddr, size);
    osPiRawStartDma(OS_READ, devAddr, dramAddr, size);
    do { } while(osPiGetStatus() & PI_STATUS_DMA_BUSY);
}

void func_dk64_boot_800004B4(s32 *arg0, s32 *arg1) {
    func_dk64_boot_800024E0((u8 **)arg0, arg1, (void*)0x804FAE00);
    func_dk64_boot_800024E0((u8 **)arg0, arg1, (void*)0x804FAE00);
}

void func_dk64_boot_800004F4(s32 arg0) {
    OSMesg sp24;
    void (*gaFunc)(OSMesgQueue *, s32);
    osRecvMesg(&D_dk64_boot_80011548, &sp24, OS_MESG_BLOCK);
    switch ((u32)sp24) {
        case 0x29d:
            if (D_dk64_boot_8000DCB0) {
                gaFunc = GLOBAL_ASM_ENTRY;
                gaFunc(&D_dk64_boot_80011548, 2);
                break;
            }
            osViBlack(1);
            while(1);
        case 0x309:
            osSetThreadPri(NULL, 0x12);
            gaFunc = GLOBAL_ASM_ENTRY;
            gaFunc(&D_dk64_boot_80011548, 1);
            while(1);
    }
}

#ifndef NONMATCHING
void func_dk64_boot_800005A8(void *arg0);
#pragma GLOBAL_ASM("asm/nonmatchings/dk64_boot/dk64_boot_1050/func_dk64_boot_800005A8.s")
#else
// ROM [start, end) of dk64_boot (0), each compressed overlay (1-10, indexed like
// gOverlayTable) and rspText (11). tools/build_rom.py fills this in after
// packing the overlays, so they can move and grow; DEAD marks unpatched entries.
s32 gOverlayRomTable[12][2] = {
    { 0xDEAD0000, 0 }, { 0xDEAD0001, 0 }, { 0xDEAD0002, 0 }, { 0xDEAD0003, 0 },
    { 0xDEAD0004, 0 }, { 0xDEAD0005, 0 }, { 0xDEAD0006, 0 }, { 0xDEAD0007, 0 },
    { 0xDEAD0008, 0 }, { 0xDEAD0009, 0 }, { 0xDEAD000A, 0 }, { 0xDEAD000B, 0 },
};

void func_dk64_boot_800005A8(void *arg0) {
    u32 sp34;
    u32 sp30;
    s32 i;
#ifdef __GNUC__ // IDO copies an array initialiser; gcc needs it spelled out
    s32 sp20[3]; __builtin_memcpy(sp20, D_dk64_boot_8000DE74, sizeof(sp20));
#else
    s32 sp20[3] = D_dk64_boot_8000DE74;
#endif

    osCreateMesgQueue(&D_dk64_boot_80011548, &D_dk64_boot_80011520, OS_MESG_TYPE_LOOPBACK);
    osSetEventMesg(OS_EVENT_PRENMI, &D_dk64_boot_80011548, (OSMesg)0x29D);
    osCreateThread(&D_dk64_boot_80011560, 0xB, (void (*)(void *))func_dk64_boot_800004F4, NULL, &D_dk64_boot_80012710, 0x64);
    osStartThread(&D_dk64_boot_80011560);
    osCreateViManager(OS_PRIORITY_VIMGR);
    osViSetMode(osViModeTable + sp20[osTvType]);
    osViBlack(1);
    if (osMemSize < 0x800000 || osTvType == OS_TV_PAL) {
        gOverlayTable[11].rom_code_start = (s32)&romAssetBin;
        gOverlayTable[11].rom_data_end = (s32)&D_188AF20;
        func_dk64_boot_80000A30();
    } else {
        func_dk64_boot_80000450(gOverlayRomTable[11][0], gOverlayRomTable[11][1], rspText_VRAM);
        D_dk64_boot_8000DCB4 = osAiSetFrequency(22050); // osAiSetFrequency
        bzero((void *)(0x805FB300), 0x204D00); //clear beginning of overlay until end of RAM
        sp34 = 0x80020000;
        sp30 = 0x805FB300;
        func_dk64_boot_80000450(gOverlayRomTable[1][0], gOverlayRomTable[1][1], (void *)(0x80020000));
        func_dk64_boot_800004B4(&sp34, &sp30);
        osInvalICache((void *)(0x805FB300), sp30 + 0x7FA04D00);
        osWritebackDCacheAll();
        for (i = 0; i <= 10; i++) {
            gOverlayTable[i].rom_code_start = gOverlayRomTable[i][0];
            gOverlayTable[i].rom_data_end = gOverlayRomTable[i][1];
        }
        //
        gOverlayTable[11].rom_code_start = (s32)&romAssetBin;
        gOverlayTable[11].rom_data_end = (s32)&D_188AF20;
        gOverlayTable[12].rom_code_start = (s32)&D_101A40;
        gOverlayTable[12].rom_data_end = (s32)&romAssetBin;
        gOverlayTable[13].rom_code_start = (s32)&romAssetBin;
        gOverlayTable[13].rom_data_end = (s32)&romAssetBin;
        gOverlayTable[14].rom_code_start = (s32)&D_1897860;
        gOverlayTable[14].rom_data_end = (s32)&D_1A97280;
        gOverlayTable[15].rom_data_end = (s32)&D_1897860;
        gOverlayTable[15].rom_code_start = (s32)&D_188AF20;
        gOverlayTable[16].rom_data_end = (s32)&D_1ABCBF0;
        gOverlayTable[16].rom_code_start = (s32)&D_1A97280;
        gOverlayTable[17].rom_data_end = (s32)&D_1FED020;
        gOverlayTable[17].rom_code_start = (s32)&D_1ABCBF0;
        osSetThreadPri(NULL, OS_PRIORITY_IDLE);
        D_dk64_boot_8000DCB0 = 1;
        GLOBAL_ASM_ENTRY(&D_dk64_boot_80011548, 0);
    }
    while(1);
}
#endif

#ifdef TARGET_PC
// The boot thread above on PC: everything is linked in and the host main() is
// the idle thread, so there is nothing to load or clear.
void pc_fix_sprites(void);
void pc_boot(void) {
    s32 modes[3];
    s32 i;

    __builtin_memcpy(modes, &D_dk64_boot_8000DE74, sizeof(modes));
    osCreateMesgQueue(&D_dk64_boot_80011548, &D_dk64_boot_80011520, OS_MESG_TYPE_LOOPBACK);
    osSetEventMesg(OS_EVENT_PRENMI, &D_dk64_boot_80011548, (OSMesg)0x29D);
    osCreateViManager(OS_PRIORITY_VIMGR);
    osViSetMode(osViModeTable + modes[osTvType]);
    osViBlack(1);
    D_dk64_boot_8000DCB4 = osAiSetFrequency(22050);
    for (i = 0; i <= 10; i++) {
        gOverlayTable[i].rom_code_start = gOverlayRomTable[i][0];
        gOverlayTable[i].rom_data_end = gOverlayRomTable[i][1];
    }
    gOverlayTable[11].rom_code_start = (s32)&romAssetBin;
    gOverlayTable[11].rom_data_end = (s32)&D_188AF20;
    gOverlayTable[12].rom_code_start = (s32)&D_101A40;
    gOverlayTable[12].rom_data_end = (s32)&romAssetBin;
    gOverlayTable[13].rom_code_start = (s32)&romAssetBin;
    gOverlayTable[13].rom_data_end = (s32)&romAssetBin;
    gOverlayTable[14].rom_code_start = (s32)&D_1897860;
    gOverlayTable[14].rom_data_end = (s32)&D_1A97280;
    gOverlayTable[15].rom_data_end = (s32)&D_1897860;
    gOverlayTable[15].rom_code_start = (s32)&D_188AF20;
    gOverlayTable[16].rom_data_end = (s32)&D_1ABCBF0;
    gOverlayTable[16].rom_code_start = (s32)&D_1A97280;
    gOverlayTable[17].rom_data_end = (s32)&D_1FED020;
    gOverlayTable[17].rom_code_start = (s32)&D_1ABCBF0;
    D_dk64_boot_8000DCB0 = 1;
    pc_fix_sprites();
    GLOBAL_ASM_ENTRY(&D_dk64_boot_80011548, 0);
}
#endif

void func_dk64_boot_80000980(void) {
    osCreateThread(&D_dk64_boot_80012710, 1, func_dk64_boot_800005A8, NULL, &D_dk64_boot_800138C0, 0);
    osStartThread(&D_dk64_boot_80012710);
}

void func_dk64_boot_800009D0(void) {
    u32 *tmp_a0;
    osInitialize();
    tmp_a0 = (void*)0xA02FE1C0;
    while(0xAD170014 != *tmp_a0);
    *tmp_a0 = 0xF0F0F0F0;
    func_dk64_boot_80000980();
}
