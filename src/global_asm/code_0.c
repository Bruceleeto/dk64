#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct80744464;
s8 D_global_asm_80744460 = FALSE;
static Struct80744464 D_global_asm_80744464 = {
    0xF, 0x2, 0x1E
};

#if 1 // NMDRAFT func_global_asm_805FB300
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_0/func_global_asm_805FB300.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_80000450;
extern M2C_UNK D_80010720;
extern M2C_UNK D_80016630;
extern M2C_UNK D_80028E10;
extern M2C_UNK D_80030160;
extern M2C_UNK D_80030170;
extern M2C_UNK D_80033F10;
extern M2C_UNK D_80036DC0;
extern M2C_UNK D_80045C00;
extern M2C_UNK D_8004C750;
extern M2C_UNK D_arcade_8004AC00;
extern OSMesgQueue D_global_asm_80761050;
extern void *D_global_asm_80761068;
extern M2C_UNK D_global_asm_807FF100;
extern M2C_UNK D_jetpac_8002F3D0;
extern M2C_UNK func_menu_800270E0;
extern M2C_UNK func_race_80028E20;
extern M2C_UNK func_race_8002A0AC;

void func_global_asm_805FB300(OSMesgQueue *arg0, s32 arg1) {
    if (arg1 != 0) {
        func_global_asm_805FB5C4(arg0, arg1);
    }
    D_global_asm_807655E0 = arg0;
    gOverlayTable->rdram_start = &D_80000450;
    gOverlayTable->overlay_end = &D_80016630;
    gOverlayTable->rdram_code_end = &D_80010720;
    gOverlayTable->rdram_data_end = &D_80016630;
    M2C_FIELD(gOverlayTable, void (**)(OSMesgQueue *, s32), 0x20) = func_global_asm_805FB300;
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0x24) = &D_global_asm_807FF100;
    M2C_FIELD(gOverlayTable, OSMesgQueue **, 0x28) = &D_global_asm_80761050;
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0x2C) = &D_global_asm_807FF100;
    M2C_FIELD(gOverlayTable, void **, 0x44) = (void *) (&func_menu_800270E0 + 0x30);
    M2C_FIELD(gOverlayTable, void **, 0x40) = (void *) (&func_menu_800270E0 + 0x20);
    M2C_FIELD(gOverlayTable, void **, 0x3C) = (void *) (&func_menu_800270E0 + 0x30);
    M2C_FIELD(gOverlayTable, void (**)(MenuStruct80024000 *), 0x38) = func_menu_80024000;
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0x54) = &func_race_80028E20;
    M2C_FIELD(gOverlayTable, void (**)(MenuStruct80024000 *), 0x50) = func_menu_80024000;
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0x5C) = &func_race_80028E20;
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0x58) = &D_80028E10;
    M2C_FIELD(gOverlayTable, void **, 0x70) = (void *) (func_menu_8002DEE8 + 8);
    M2C_FIELD(gOverlayTable, void **, 0x74) = (void *) (func_menu_8002DEE8 + 0x28);
    M2C_FIELD(gOverlayTable, void **, 0x6C) = (void *) (func_menu_8002DEE8 + 0x28);
    M2C_FIELD(gOverlayTable, void (**)(MenuStruct80024000 *), 0x68) = func_menu_80024000;
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0x88) = &D_80030160;
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0x8C) = &D_80030170;
    M2C_FIELD(gOverlayTable, void (**)(MenuStruct80024000 *), 0x80) = func_menu_80024000;
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0x84) = &D_80030170;
    M2C_FIELD(gOverlayTable, void **, 0xA0) = (void *) (&func_race_8002A0AC + 0x104);
    M2C_FIELD(gOverlayTable, void **, 0xA4) = (void *) (&func_race_8002A0AC + 0x134);
    M2C_FIELD(gOverlayTable, void (**)(MenuStruct80024000 *), 0x98) = func_menu_80024000;
    M2C_FIELD(gOverlayTable, void **, 0x9C) = (void *) (&func_race_8002A0AC + 0x134);
    M2C_FIELD(gOverlayTable, void **, 0xBC) = (void *) (&D_jetpac_8002F3D0 + 0x7A20);
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0xB8) = &D_80036DC0;
    M2C_FIELD(gOverlayTable, void **, 0xB4) = (void *) (&D_jetpac_8002F3D0 + 0x7A20);
    M2C_FIELD(gOverlayTable, void (**)(MenuStruct80024000 *), 0xB0) = func_menu_80024000;
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0xCC) = &D_8004C750;
    M2C_FIELD(gOverlayTable, void (**)(MenuStruct80024000 *), 0xC8) = func_menu_80024000;
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0xD4) = &D_8004C750;
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0xD0) = &D_arcade_8004AC00;
    M2C_FIELD(gOverlayTable, void **, 0xE8) = (void *) (setupRaceOnMapLoad + 0x28);
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0xEC) = &D_80045C00;
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0xE4) = &D_80045C00;
    M2C_FIELD(gOverlayTable, void (**)(MenuStruct80024000 *), 0xE0) = func_menu_80024000;
    M2C_FIELD(gOverlayTable, M2C_UNK **, 0x100) = &D_80033F10;
    M2C_FIELD(gOverlayTable, void **, 0x104) = (void *) (&D_jetpac_8002F3D0 + 0x4C00);
    M2C_FIELD(gOverlayTable, void (**)(MenuStruct80024000 *), 0xF8) = func_menu_80024000;
    M2C_FIELD(gOverlayTable, void **, 0xFC) = (void *) (&D_jetpac_8002F3D0 + 0x4C00);
    osDpSetStatus(4U);
    osCreatePiManager(0x96, &D_global_asm_80761050, &D_global_asm_80761068, 0xF2);
    gStackCanary = 0;
    gStackCanary = 0x12345678;
    osCreateThread(&D_global_asm_80761430, 3, func_global_asm_805FBFF4, NULL, &D_global_asm_807655E0, 0xA);
    osStartThread(&D_global_asm_80761430);
}
#endif

void func_global_asm_805FB5C4(OSMesgQueue *, s32);
void func_global_asm_805FBFF4(void *);
extern void func_dk64_boot_80000450(s32 devAddr, s32 arg1, void *dramAddr);
extern OverlayInfoStruct gOverlayTable[];
extern void func_arcade_80024000(void);
extern void func_boss_80024000(void);
extern void func_menu_80024000(MenuStruct80024000 *);
extern void func_jetpac_80024000(void);
extern Gfx *func_bonus_80024000(Gfx *, Actor *);
extern void func_race_80024000(void);
extern void func_critter_80024000(Critter *, u8 *, f32);
extern void func_minecart_80024000(u8, u8);
extern OSMesgQueue D_80761050;
extern void *D_80761068;
extern OSThread D_global_asm_80761430;
extern u64 gStackCanary;

/* .bss */
OSMesgQueue *D_global_asm_807655E0;

// Solely for pointers
// extern s32 D_80010720;
// extern s32 D_80016630;
// extern s32 D_global_asm_807FF100;
// extern s32 D_80027110;
// extern s32 D_80027100;
// extern s32 D_80028E20;
// extern s32 D_80028E10;
// extern s32 D_8002DF10;
// extern s8 D_bonus_8002DEF0[];
// extern s32 D_80030170;
// extern s32 D_80030160;
// extern s32 D_8002A1E0;
// extern s32 D_critter_8002A1B0;
// extern s32 D_80036DF0;
// extern s32 D_80036DC0;
// extern s32 D_80045C00;
// extern s32 D_jetpac_8002EC30;
// extern s32 D_80033FD0;
// extern s32 D_80033F10;
// extern s32 D_8004C750;
// extern s32 D_arcade_8004AC00;

#define setOverlay(i, start, ovl_end, code_end) \
    gOverlayTable[i].rdram_start = start; \
    gOverlayTable[i].overlay_end = ovl_end; \
    gOverlayTable[i].rdram_code_end = code_end; \
    gOverlayTable[i].rdram_data_end = ovl_end;

/*
void func_global_asm_805FB300(OSMesgQueue* arg0, s32 arg1) {
    if (arg1 != 0) {
        func_global_asm_805FB5C4();
    }
    D_global_asm_807655E0 = arg0;
    SetOverlay(0, dk64_boot_VRAM, dk64_boot_bss_VRAM, dk64_boot_VRAM_END);
    SetOverlay(1, global_asm_VRAM, global_asm_bss_VRAM, global_asm_VRAM_END);
    SetOverlay(2, multiplayer_VRAM, multiplayer_bss_VRAM, multiplayer_VRAM_END);
    SetOverlay(3, minecart_VRAM, minecart_bss_VRAM, minecart_VRAM_END);
    SetOverlay(4, bonus_VRAM, bonus_bss_VRAM, bonus_VRAM_END);
    SetOverlay(5, race_VRAM, race_bss_VRAM, race_VRAM_END);
    SetOverlay(6, critter_VRAM, critter_bss_VRAM, critter_VRAM_END);
    SetOverlay(7, boss_VRAM, boss_bss_VRAM, boss_VRAM_END);
    SetOverlay(8, jetpac_VRAM, jetpac_bss_VRAM, jetpac_VRAM_END);
    SetOverlay(8, jetpac_VRAM, jetpac_bss_VRAM, jetpac_VRAM_END);
    SetOverlay(9, menu_VRAM, menu_bss_VRAM, menu_VRAM_END);
    SetOverlay(10, arcade_VRAM, arcade_bss_VRAM, arcade_VRAM_END);
    osDpSetStatus(4U);
    osCreatePiManager(0x96, &D_global_asm_80761050, &D_global_asm_80761068, 0xF2);
    gStackCanary = 0x12345678;
    osCreateThread(&D_global_asm_80761430, 3, func_global_asm_805FBFF4, NULL, &D_global_asm_807655E0, 0xA);
    osStartThread(&D_global_asm_80761430);
}
*/


void __osSpSetStatus(u32);
extern OSThread D_global_asm_80761430;
#define BUFFER_TIME OS_NSEC_TO_CYCLES(48484843)


void func_global_asm_805FB5C4(OSMesgQueue *arg0, s32 arg1) {
    OSTime target_time;
    Struct80744464 sp34;
    OSTime buffer_time;
    u8 buffer[1];
    void *sp20;
    u8 buffer2[5];
    static OSTime D_global_asm_807655E8;

    sp34 = D_global_asm_80744464;
    if (arg1 == 2) {
        osViBlack(1U);
        func_global_asm_80601CF0(1);
        D_global_asm_80744460 = TRUE;
        while (TRUE) {}
    }
    osRecvMesg(arg0, &sp20, 1);
    D_global_asm_80744460 = TRUE;
    func_global_asm_80601CF0(1);
    osStopThread(&D_global_asm_80761430);
    osSetThreadPri(NULL, 0xB);
    D_global_asm_807655E8 = osGetTime();
    while (osGetTime() < D_global_asm_807655E8 + BUFFER_TIME);
    osViBlack(1);
    __osSpSetStatus(0xAAAA82);
    osDpSetStatus(0x1D6);
    func_global_asm_8060E930();
    while (TRUE) {}
}
