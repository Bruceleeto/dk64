#include "common.h"
#ifdef TARGET_PC
void func_arcade_80024000(void);
void func_jetpac_80024000(void);
#include "port/port.h"
extern int pcBootMap; // linux/main.c
void func_global_asm_8060AA58(u8);
#endif

extern s32 D_dk64_boot_8000DDE4;

extern u8 D_global_asm_8074447C;
extern u8 D_global_asm_80744480;
extern u8 D_global_asm_80744484;
extern u8 D_global_asm_80744488;
extern f32 D_global_asm_807444B8;
extern f32 D_global_asm_807444BC;
extern f32 D_global_asm_807444C4;
extern f32 D_global_asm_807444C8;
extern u8 D_global_asm_807444F8;
extern u8 D_global_asm_80744500;
extern u8 D_global_asm_8074450C;

extern s32 *D_global_asm_8076A080;
extern s32 D_global_asm_8076A084;
extern u8 D_global_asm_807467CC;
extern u8 D_global_asm_8076A0B2;
extern Mtx D_global_asm_80769018;
extern u16 D_global_asm_8076A09C;
extern u8 D_global_asm_8076A0B1; // map_state
extern u8 D_global_asm_8076A0B3; // cutscene_bar_state



extern Mtx D_global_asm_80767E68;
extern Mtx D_global_asm_80767CE8;
extern Mtx D_global_asm_80768E98;

extern s32 D_global_asm_8076A068;
extern u8 D_global_asm_8076A0A4;
extern s16 D_global_asm_8076A0AA;


extern s32 D_global_asm_807FF100;
extern s32 next_exit;
extern f32 D_global_asm_807FD888; // loading_zone_fadeout_progress

extern OSIoMesg D_global_asm_807ECE00;
extern UnkMQStruct D_global_asm_807655F0;
extern OSMesg D_global_asm_80765608;

extern UnkMQStruct D_global_asm_807656D0;
extern OSMesg D_global_asm_807656E8;

extern OSMesgQueue D_global_asm_807659E8;
extern OSMesg D_global_asm_80765A00;

extern OSMesg D_global_asm_8076A108;
extern OSMesg D_global_asm_8076A128;
extern OSTimer D_global_asm_8076A130;

void func_global_asm_80605510(void);

void func_global_asm_80650E20(s32* arg0);

void func_global_asm_806886E0(s32* arg0, s32 arg1, s32 arg2);

void func_global_asm_80626264(void*);
void func_global_asm_806C7D40(s32 arg0);

void func_global_asm_805FB944(u8);

void func_global_asm_805FB750(s32 offset, s32 arg1, void* arg2) {
    s32 sp2C;

    sp2C = gOverlayTable[11].rom_code_start;
    osWritebackDCache(arg2, arg1);
    osPiStartDma(&D_global_asm_807ECE00, 0, 0, sp2C + offset, arg2, arg1, &D_global_asm_807655F0.mq);
    osRecvMesg(&D_global_asm_807655F0.mq, 0, 1);
    osInvalDCache(arg2, arg1);
}

void func_dk64_boot_800024E0(u8 **, u32 *, s32);
void osWritebackDCacheAll(void);
extern u16 *D_global_asm_80744470[2];

void func_global_asm_805FB7E4(void) {
    s32 empty;
    s32 sp58;
    s32 *temp_s0;
    u16 *var_v1; // 50
    u16 *sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    u32 sp38;
    u16 *end;
    s32 y, x;

    var_v1 = D_global_asm_80744470[0];
    end = &var_v1[0x12C00];
    while (var_v1 < end) {
#ifdef TARGET_PC
        *var_v1++ = BE16(1); // framebuffers are big-endian for the renderer
#else
        *var_v1++ = 1;
#endif
    }
    osWritebackDCacheAll();
    temp_s0 = &D_global_asm_80744470[1][0x6400];
#ifdef TARGET_PC
    // the image is file 94 of table 14 (looked up by hand below): the asset pack has it unpacked
    if (pc_pack_file(14, 94, D_global_asm_80744470[1], 0x6400 * 2, NULL) >= 0) {
        sp4C = D_global_asm_80744470[1];
    } else
#endif
    {
    func_global_asm_805FB750(0x38, 0x10, temp_s0);
    func_global_asm_805FB750(BE32(temp_s0[0]) + 0x178, 0x10, temp_s0);
    func_global_asm_805FB750(BE32(temp_s0[0]), BE32(temp_s0[1]) - BE32(temp_s0[0]), temp_s0);
    sp3C = temp_s0;
    sp38 = D_global_asm_80744470[1];
    sp4C = D_global_asm_80744470[1];
    func_dk64_boot_800024E0(&sp3C, &sp38, &D_global_asm_80744470[1][0xAF00]);
    }
    var_v1 = &D_global_asm_80744470[0][0x7840];
    for (y = 0; y < 0x30; y++) {
        for (x = 0; x < 0xC0; x++) {
            *var_v1++ = *sp4C++;
        }
        var_v1 += 0x80;
    }
    var_v1 = D_global_asm_80744470[1];
    end = &var_v1[0x12C00];
    while (var_v1 < end) {
#ifdef TARGET_PC
        *var_v1++ = BE16(1); // framebuffers are big-endian for the renderer
#else
        *var_v1++ = 1;
#endif
    }
    osWritebackDCacheAll();
#ifdef TARGET_PC
    portGfxCpuWrote(D_global_asm_80744470[0], 0x12C00 * 2);
    portGfxCpuWrote(D_global_asm_80744470[1], 0x12C00 * 2);
#endif
}

void func_global_asm_80610350(u8, u8, s32);

extern OSViMode osViModeTable[];
extern s16 D_global_asm_80744494;
extern s16 D_global_asm_80744498;
extern s16 D_global_asm_8074449C;
extern s16 D_global_asm_807444A0;
extern s16 D_global_asm_807444A4;
extern s16 D_global_asm_807444A8;
extern s16 D_global_asm_807444AC;
extern s16 D_global_asm_807444B0;
extern s16 D_global_asm_807444B4;
extern u8 D_global_asm_8074450C;
extern u8 D_global_asm_80744510;
extern s32 D_global_asm_80744588[];
extern s8 D_global_asm_807445A0;
extern s8 D_global_asm_807445A4;
extern s16 D_global_asm_80744490;

void func_global_asm_805FB944(u8 arg0) {
    u8 var_a1 = 1;
    s32 var_a2;
    u32 temp;

    var_a2 = 0;
    func_global_asm_806003EC(D_global_asm_8076A0AA);
    temp = 0;
    if (current_map == MAP_NINTENDO_LOGO) {
        D_global_asm_8074450C = 2;
    } else {
        D_global_asm_8074450C = 1;
    }
    switch (is_cutscene_active) {
        case 3:
            var_a1 = 9;
        case 4:
            if (var_a1 == 1) {
                var_a1 = 0xA;
            }
            D_global_asm_80744498 = 0;
            D_global_asm_8074449C = 0;
            D_global_asm_807444A0 = (D_global_asm_8074450C * 0x140) - 1;
            D_global_asm_807444A4 = (D_global_asm_8074450C * 0xF0) - 1;
            break;
        default:
            var_a2 = func_global_asm_8060042C(current_map);
            var_a1 = 1;
            if (D_global_asm_807FBB64 & 1) {
                var_a1 = 7;
            } else if (D_global_asm_807FBB64 & 0x1000) {
                var_a1 = 6;
            } else if (D_global_asm_807FBB64 & 0x104000) {
                var_a1 = 8;
            } else if (D_global_asm_807FBB64 & 0x80000) {
                var_a1 = 4;
            } else if (D_global_asm_807FBB64 & 0x2000) {
                var_a1 = 5;
            } else if (D_global_asm_807FBB64 & 0x04000000) {
                var_a1 = 3;
            } else if (D_global_asm_807FBB64 & 0x40000000) {
                var_a1 = 2;
            }
            D_global_asm_80744498 = D_global_asm_8074450C * 0xA;
            D_global_asm_8074449C = D_global_asm_8074450C * 0xA;
            D_global_asm_807444A0 = (D_global_asm_8074450C * 0x136) - 1;
            D_global_asm_807444A4 = (D_global_asm_8074450C * 0xE6) - 1;
            break;
    }
    func_global_asm_80610350(arg0, var_a1, var_a2);
    if (D_global_asm_807445A4 == 0) {
        osViSetMode(&osViModeTable[D_global_asm_80744588[osTvType + osTvType + D_global_asm_8074450C - 1]]);
        if (D_global_asm_807445A0 == 0) {
            osViBlack(1U);
        }
        D_global_asm_80744510 = 0;
        D_global_asm_807445A0 = 0;
    } else {
        D_global_asm_80744510 = 1;
        D_global_asm_807445A0 = 1;
        D_global_asm_807445A4 = temp;
        func_global_asm_805FB7E4();
    }
    osViSetSpecialFeatures(VI_CTRL_TYPE_16 | VI_CTRL_SERRATE_ON);
    D_global_asm_80744490 = D_global_asm_8074450C * 0x140;
    D_global_asm_80744494 = D_global_asm_8074450C * 0xF0;
    D_global_asm_807444AC = D_global_asm_8074449C + (D_global_asm_8074450C * 0x1E);
    D_global_asm_807444B0 = D_global_asm_807444A4 - (D_global_asm_8074450C * 0x1E);
    D_global_asm_807444A8 = D_global_asm_8074449C;
    D_global_asm_807444B4 = D_global_asm_807444A4;
}

extern s32 D_global_asm_8076A07C;
extern OSMesgQueue D_global_asm_8076A110;

extern s32 D_global_asm_80767CD8;
extern u64 D_global_asm_80765A40[];

void func_global_asm_8060EC80(OSMesgQueue *arg0, void *arg1, s32 arg2, u8 arg3, u8 arg4);

void func_global_asm_805FBC5C(void) {
    D_global_asm_8076A084 = gOverlayTable[12].rom_data_end - gOverlayTable[12].rom_code_start;
    osCreateMesgQueue(&D_global_asm_807655F0.mq, &D_global_asm_80765608, 0x32);
    osCreateMesgQueue(&D_global_asm_807656D0.mq, &D_global_asm_807656E8, 0xC0);
    func_global_asm_8060EC80(&D_global_asm_80767A40.queue, &D_global_asm_80765A40[0x2000 / sizeof(u64)], 0x19, D_global_asm_80744588[osTvType + osTvType], 1);
    osCreateMesgQueue(&D_global_asm_807659E8, &D_global_asm_80765A00, 0x10);
    func_global_asm_8060ED6C((Struct131B0_2 *)&D_global_asm_80767A40, (Struct131B0_1 *)&D_global_asm_80767CD8, (s32)&D_global_asm_807659E8, 1, 1);
    current_map = next_map;
    func_global_asm_805FB944(0);
    D_global_asm_8076A07C = 5;
    func_global_asm_8060FFF0();
    func_global_asm_8060A900();
    func_global_asm_80600D50();
    setIntroStoryPlaying(0);
    func_global_asm_8073239C();
    osWritebackDCacheAll();
    osCreateMesgQueue(&D_global_asm_8076A110, &D_global_asm_8076A108, 2);
    osSetTimer(&D_global_asm_8076A130, 0xD693A4, 0, &D_global_asm_8076A110, D_global_asm_8076A128);
    playSound(0x23C, 0x7FFF, 63.0f, 1.0f, 0, 0);
}

void func_global_asm_805FBE04(void) {
    s32 stackpad1;
    f32 FOV;

    osWritebackDCacheAll();
    osInvalDCache((void*)0x80000000, 0x800000);
    D_global_asm_8076A080 = &D_global_asm_807FF100;
    func_global_asm_8060B140(D_dk64_boot_8000DDE4, D_global_asm_8076A080, &D_global_asm_8076A084, 0, 0, 0, 0);
#ifdef TARGET_PC
    // Segment 1: two Vp (s16) at 0x00-0x1F, then display lists.
    portSwap16(D_global_asm_8076A080, 0x20 / 2);
    portSwap32((u8 *)D_global_asm_8076A080 + 0x20, (D_global_asm_8076A084 - 0x20) / 4);
#endif
    D_global_asm_8076A0A4 = 0;
    func_global_asm_8060AA04();
    object_timer = 0;
    D_global_asm_8076A068 = 0;
    D_global_asm_807467CC = 0;
    current_exit = 4;
    global_properties_bitfield = 0x30030;
    D_global_asm_8076A0B1 |= 1;
    D_global_asm_8076A0B2 = 0;
    D_global_asm_807FD888 = 31.0f; // loading_zone_fadeout_progress
    D_global_asm_8076A0B1 |= 4;
    func_global_asm_80631B80();
    func_global_asm_806C9AE0();
    func_global_asm_80731030(); // clearTemporaryFlags()
    func_global_asm_805FF118();
    func_global_asm_8063DB0C();
    FOV = func_global_asm_8062A850(); // getFieldOfView()
    guTranslate(&D_global_asm_80767E68, 0.0f, 0.0f, 0.0f);
    guTranslate(&D_global_asm_80769018, 0.0f, 0.0f, 0.0f);
    guPerspective(&D_global_asm_80767CE8, &D_global_asm_8076A09C, D_global_asm_807444B8, D_global_asm_807444BC * FOV, D_global_asm_807444C8, D_global_asm_807444C4, 1.0f);
    guPerspective(&D_global_asm_80768E98, &D_global_asm_8076A09C, D_global_asm_807444B8, D_global_asm_807444BC * FOV, D_global_asm_807444C8, D_global_asm_807444C4, 1.0f);
}

extern s32 D_global_asm_8076A070;
extern s32 osTvType;
extern s8 D_global_asm_80744460;
extern u16 D_global_asm_8074682C;
extern u8 D_global_asm_80744504;
extern u8 D_global_asm_807F059C[];
extern u64 gStackCanary;
extern s32 D_global_asm_807655E0;
extern u8 D_global_asm_807444F0;
extern u32 D_global_asm_80767CC0;

void func_global_asm_805FBFF4(s32 arg0) {
    s32 phi_s4;
    OSMesg* sp38;

    phi_s4 = 1;
    if (osTvType == OS_TV_PAL) {
        D_global_asm_807444BC = 1.25f;
    }
    func_global_asm_805FBC5C();
    osViSetSpecialFeatures(VI_CTRL_TYPE_16 | VI_CTRL_SERRATE_ON);
    func_global_asm_805FBE04();
    D_global_asm_8076A070 = D_global_asm_80767CC0 - 2;
    osRecvMesg(&D_global_asm_8076A110, &sp38, 1);
    while (TRUE) {
        D_global_asm_8074682C = 0xC8;

        while (D_global_asm_80744460) {}

        if (D_global_asm_8076A0B1 & 1 && !D_global_asm_8076A0B2) {
            func_global_asm_805FE7FC();
            if (D_global_asm_807444F8 == 2) {
                global_properties_bitfield |= 0x200;
                D_global_asm_80744504 = 8;
            }
        }

#ifdef TARGET_PC
        // --map: once the save data is read and no transition is pending, start save slot 0
        // as the file menu does (807144B8), then send the warp to the requested map instead
        // (the title and menus run as cutscene 1; in a level, wait for a playing cutscene to end, or its
        // state carries into a map with no cutscene data: a NULL camera bank read after warping)
        if (pcBootMap >= 0 && D_global_asm_807467CC == 1
            && (is_cutscene_active == 0
                || (is_cutscene_active == 1
                    && (current_map == MAP_NINTENDO_LOGO || current_map == MAP_DK_RAP || current_map == MAP_MAIN_MENU
                        || current_map == MAP_TITLE_SCREEN_NOT_FOR_RESALE_VERSION)))
            && !(D_global_asm_8076A0B1 & 1) && !(global_properties_bitfield & 0x100)) {
            s32 map = pcBootMap;

            pcBootMap = -1;
            func_global_asm_807144B8(0);
            func_global_asm_8060AA58(1);
            func_global_asm_805FF4D8(map, 0);
        }
#endif
        switch (is_cutscene_active) {
            case 6:
                func_global_asm_8070A934(next_map, next_exit);
                break;
            case 3:
#ifdef TARGET_PC
                func_arcade_80024000(); // every overlay is linked in: name the one loaded at 0x80024000
#else
                func_80024000();
#endif
                break;
            case 4:
#ifdef TARGET_PC
                func_jetpac_80024000();
#else
                func_80024000();
#endif
                break;
            case 5:
                break;
            default:
                func_global_asm_805FC2B0();
                break;
        }

        func_global_asm_80600B10();
        func_global_asm_8066AF40();
        func_global_asm_80610268(0x4D2);
        if (D_global_asm_807F059C[0]) {
            func_global_asm_80610268(0x929);
        }
        func_global_asm_80600674(); // calculateLagBoost()
        if ((is_cutscene_active == 0) || (is_cutscene_active == 1) || (is_cutscene_active == 7)) {
            func_global_asm_80658CCC();
            func_global_asm_80700BF4();
        }
        func_global_asm_80611730();
        if (gStackCanary != 0x12345678) {
            raiseException(2, 0, 0, 0);
        }
        if (phi_s4) {
            osSendMesg(D_global_asm_807655E0, 0x309, OS_MESG_BLOCK);
            phi_s4 = 0;
        }
        if (D_global_asm_8076A0B1 & 1 && D_global_asm_807FD888 == 31.0f) {
            D_global_asm_8076A0B2--;
        }
        D_global_asm_807444F0 = is_cutscene_active;
    }
}