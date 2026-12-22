// globalInit: C from the decomp_dk64 repo (its src/global/0_init.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_globalInit
#include "common.h"
#include "PR/os_internal_rsp.h"
#include "sched.h"
#include "segment.h"
#include "proto/global/0_init.h"
#include "proto/global/131B0_rumble.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/6710_audio_thread.h"

typedef struct {
    s32 palViMode;
    s32 ntscViMode;
    s32 mpalViMode;
} ViModeByTvType;


extern u8 dk64_boot_VRAM[];

extern u8 dk64_boot_VRAM_END[];

extern u8 dk64_boot_BSS_START[];

extern u8 dk64_boot_BSS_END[];


extern u8 global_asm_VRAM[];

extern u8 global_asm_VRAM_END[];

extern u8 global_asm_BSS_START[];

extern u8 global_asm_BSS_END[];


extern u8 multiplayer_BSS_END[];

extern u8 multiplayer_BSS_START[];

extern u8 multiplayer_VRAM_END[];

extern u8 multiplayer_VRAM[];


extern u8 minecart_VRAM_END[];

extern u8 minecart_VRAM[];

extern u8 minecart_BSS_END[];

extern u8 minecart_BSS_START[];


extern u8 bonus_BSS_START[];

extern u8 bonus_BSS_END[];

extern u8 bonus_VRAM_END[];

extern u8 bonus_VRAM[];


extern u8 race_BSS_START[];

extern u8 race_BSS_END[];

extern u8 race_VRAM[];

extern u8 race_VRAM_END[];


extern u8 critter_BSS_START[];

extern u8 critter_BSS_END[];

extern u8 critter_VRAM[];

extern u8 critter_VRAM_END[];


extern u8 boss_BSS_END[];

extern u8 boss_BSS_START[];

extern u8 boss_VRAM_END[];

extern u8 boss_VRAM[];


extern u8 arcade_VRAM_END[];

extern u8 arcade_VRAM[];

extern u8 arcade_BSS_END[];

extern u8 arcade_BSS_START[];


extern u8 jetpac_BSS_START[];

extern u8 jetpac_BSS_END[];

extern u8 jetpac_VRAM_END[];

extern u8 jetpac_VRAM[];


extern u8 menu_BSS_START[];

extern u8 menu_BSS_END[];

extern u8 menu_VRAM[];

extern u8 menu_VRAM_END[];
extern s8 _binary_bin_global_asm_f3dex2_bin_end;
extern ViModeByTvType gLowResViModeByTvType;
extern OSMesgQueue D_global_asm_80761050;
extern OSMesg D_global_asm_80761068[0xF2];
extern OSThread D_global_asm_80761430;
extern u8 D_807615E0[160];
extern u64 gStackCanary;
extern u8 gMainThreadStack[16216];
extern OSMesgQueue *D_global_asm_807655E0;
extern u32 D_807655E4;


// LAYOUT: as1 schedules by source line: each segment entry stays on one line (one statement per line reorders the target's stores)
void globalInit(OSMesgQueue *queue, s32 haltReason) {
    if (haltReason != 0) {
        mainThreadHalt(queue, haltReason);
    }
    D_global_asm_807655E0 = queue;
    gOverlayTable[0].vramStart = (u32)dk64_boot_VRAM; gOverlayTable[0].vramEnd = (u32)dk64_boot_VRAM_END; gOverlayTable[0].bssStart = (u32)dk64_boot_BSS_START; gOverlayTable[0].bssEnd = (u32)dk64_boot_BSS_END;
    gOverlayTable[1].vramStart = (u32)global_asm_VRAM; gOverlayTable[1].vramEnd = (u32)global_asm_VRAM_END; gOverlayTable[1].bssStart = (u32)global_asm_BSS_START; gOverlayTable[1].bssEnd = (u32)global_asm_BSS_END;
    gOverlayTable[2].vramStart = (u32)multiplayer_VRAM; gOverlayTable[2].vramEnd = (u32)multiplayer_VRAM_END; gOverlayTable[2].bssStart = (u32)multiplayer_BSS_START; gOverlayTable[2].bssEnd = (u32)multiplayer_BSS_END;
    gOverlayTable[3].vramStart = (u32)minecart_VRAM; gOverlayTable[3].vramEnd = (u32)minecart_VRAM_END; gOverlayTable[3].bssStart = (u32)minecart_BSS_START; gOverlayTable[3].bssEnd = (u32)minecart_BSS_END;
    gOverlayTable[4].vramStart = (u32)bonus_VRAM; gOverlayTable[4].vramEnd = (u32)bonus_VRAM_END; gOverlayTable[4].bssStart = (u32)bonus_BSS_START; gOverlayTable[4].bssEnd = (u32)bonus_BSS_END;
    gOverlayTable[5].vramStart = (u32)race_VRAM; gOverlayTable[5].vramEnd = (u32)race_VRAM_END; gOverlayTable[5].bssStart = (u32)race_BSS_START; gOverlayTable[5].bssEnd = (u32)race_BSS_END;
    gOverlayTable[6].vramStart = (u32)critter_VRAM; gOverlayTable[6].vramEnd = (u32)critter_VRAM_END; gOverlayTable[6].bssStart = (u32)critter_BSS_START; gOverlayTable[6].bssEnd = (u32)critter_BSS_END;
    gOverlayTable[7].vramStart = (u32)boss_VRAM; gOverlayTable[7].vramEnd = (u32)boss_VRAM_END; gOverlayTable[7].bssStart = (u32)boss_BSS_START; gOverlayTable[7].bssEnd = (u32)boss_BSS_END;
    gOverlayTable[8].vramStart = (u32)arcade_VRAM; gOverlayTable[8].vramEnd = (u32)arcade_VRAM_END; gOverlayTable[8].bssStart = (u32)arcade_BSS_START; gOverlayTable[8].bssEnd = (u32)arcade_BSS_END;
    gOverlayTable[9].vramStart = (u32)jetpac_VRAM; gOverlayTable[9].vramEnd = (u32)jetpac_VRAM_END; gOverlayTable[9].bssStart = (u32)jetpac_BSS_START; gOverlayTable[9].bssEnd = (u32)jetpac_BSS_END;
    gOverlayTable[10].vramStart = (u32)menu_VRAM; gOverlayTable[10].vramEnd = (u32)menu_VRAM_END; gOverlayTable[10].bssStart = (u32)menu_BSS_START; gOverlayTable[10].bssEnd = (u32)menu_BSS_END;
    osDpSetStatus(4);
    osCreatePiManager(OS_PRIORITY_PIMGR, &D_global_asm_80761050, D_global_asm_80761068, 0xF2);
    gStackCanary = 0x12345678;
    osCreateThread(&D_global_asm_80761430, 3, mainThreadLoop, NULL, gMainThreadStack + sizeof(gMainThreadStack), 0xA);
    osStartThread(&D_global_asm_80761430);
}
void mainThreadHalt(OSMesgQueue *queue, s32 haltReason);

#endif
