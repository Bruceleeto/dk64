// schedDlDebugDump: C from the decomp_dk64 repo (its src/global/13980_scheduler.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
// N64 NON_MATCHING link (tools/nm_link.py): .bss at D_global_asm_807F0568
// N64 NON_MATCHING link (tools/nm_link.py): .data at D_global_asm_8074685C
#ifndef NMOFF_schedDlDebugDump
#define _OS_EXCEPTION_H_
#include <PR/ultratypes.h>
typedef u32 OSIntMask;

typedef u32 OSHWIntr;
#include "sched.h"
#include "proto/global/13980_scheduler.h"
#include "proto/global/136820_fault.h"
#include "proto/global/F600_controller_input.h"

extern s32 osGetIntMask(s32 arg0);
extern s32 gSchedSwapRetrace;
extern s32 gSchedPrevSwapRetrace;
extern u8 gSchedGfxStartTimeArmed;
extern s16 gMainLoopWatchdog;
extern s8 gWatchdogPaused;
extern s8 D_global_asm_80746834;
extern SchedConfig D_80746838;
extern s8 gDlDebugDumpResetPending;


extern u8 is_cutscene_active;

extern u8 D_global_asm_8076A0B1;
extern u64 gSchedYieldStartTime;
extern u64 gSchedYieldTimePeak;
extern u64 gSchedYieldTime;
extern u32 D_807F04D8;
extern u32 D_807F04DC;
extern TaskNode *gSchedPendingSwapTask;
extern u32 gSchedRdpTime;
extern u32 gSchedRspGfxTime;
extern u32 D_807F04EC;
extern u32 gSchedGfxStartDelay;
extern u32 D_807F04F4;
extern u64 gSchedRetraceTime;
extern u64 gSchedAudioLastStartTime;
extern u64 gSchedAudioStartTime;
extern u64 gSchedAudioLastEndTime;
extern u16 gWatchdogFaultFrames[20];
extern OSTimer gSchedAudioTimer;
void schedCreate(SchedStruct *sc, void *stack, s32 priority, u8 viMode, u8 retraceCount);
void schedAddClient(SchedStruct *sc, SchedClient *client, OSMesgQueue *msgQ, s32 id, s32 kind);
void schedRemoveClient(SchedStruct *sc, SchedClient *client);
OSMesgQueue *schedGetCmdQueue(SchedStruct *sc);


extern u8 gFaultScreenEnabled;

extern OSThread D_global_asm_80761430;

extern u16 *D_global_asm_80744470[];
void schedMain(void *arg);
extern u32 sViModeIndexByTvType[3];
void schedHandleNewTask(SchedStruct *sc, TaskNode *task);
void schedStartAudioOrYield(SchedStruct *sc);


extern s8 gBootScreenState;
void schedHandleRetrace(SchedStruct *sc);
void schedHandleRSP(SchedStruct *sc);
void schedHandleRDP(SchedStruct *sc);
s32 schedTaskDone(SchedStruct *sc, TaskNode *task);
void schedAppendTask(SchedStruct *sc, TaskNode *task);
void schedStartTask(SchedStruct *sc, s32 isGfx);
void schedYield(SchedStruct *sc);
void schedSendMesgTimed(OSMesgQueue *mq, OSMesg msg, s32 flags);
extern const char D_80757184[4];
extern const char D_80757188[12];


typedef struct {
    u8 op;
    char name[13];
    u8 size;
    u8 warn;
} DlOpInfo;
extern DlOpInfo D_global_asm_8074685C[27];
extern const char *D_global_asm_80746A0C[2];



s32 schedDlDebugDump(s32 reset, s32 autoAdvance) {
    static OSContPad sContPad;
    static u32 *sDumpBase = NULL;
    static u32 *sNextPageAddr = NULL;
    static s16 sPrevButtons = 0;
    static u32 *sPageAddr = NULL;
    static s32 sPageMode = 0;
    static s32 sNextPageMode = 0;
    static s8 sAutoPageCount = 4;
    u32 p;
    s32 size;
    s32 pad;
    u16 colorIdx;
    u8 op;
    s16 buttons;
    s32 off;
    u32 n;
    s16 found;
    s32 line;
    u32 *cur;
    s32 mode;
    u32 done;
    char buf[36];
    s32 i;
    s32 pad2;
    s32 ret;

    done = 0;
    ret = 0;
    if (reset == 0) {
        osContGetReadData(&sContPad);
        buttons = sContPad.button;
        if (autoAdvance != 0 && sAutoPageCount != 0) {
            buttons |= D_JPAD;
        }
        if ((buttons & START_BUTTON) && !(sPrevButtons & START_BUTTON) && sAutoPageCount > 0) {
            sAutoPageCount--;
        }
        if ((buttons & D_JPAD) && !(sPrevButtons & D_JPAD) && sNextPageAddr != NULL) {
            sPageMode = sNextPageMode;
            sPageAddr = sNextPageAddr;
        }
        if ((buttons & U_JPAD) && !(sPrevButtons & U_JPAD)) {
            sPageAddr = (u32 *)D_global_asm_807F05A4;
            sPageMode = 0;
        }
        if ((buttons & R_TRIG) && !(sPrevButtons & R_TRIG)) {
            ret = 1;
        }
        sPrevButtons = buttons;
    } else {
        sPageMode = 0;
        sPageAddr = (u32 *)D_global_asm_807F05A4;
        sDumpBase = sPageAddr;
        sPrevButtons = 0;
        sNextPageAddr = NULL;
    }
    for (p = 0; p < 2; p++) {
        faultFontInit(D_global_asm_80744470[p], 0, 1);
        line = 0;
        mode = sPageMode;
        cur = sPageAddr;
        while (done == 0 && line < 15) {
            off = (u8 *)cur - D_global_asm_807F05A4;
            if (line < 14) {
                sNextPageMode = mode;
                sNextPageAddr = cur;
            }
            op = (*cur >> 24) & 0xFF;
            if (D_global_asm_807F05A4 + D_global_asm_807F0984 < (u8 *)cur) {
                done = 1;
            }
            if ((op & 0xF0) == 0xC0) {
                n = 0;
                size = 32;
                mode = 2;
                if (op & 4) {
                    buf[0] = 'S';
                    size = 96;
                    n = 1;
                }
                if (op & 2) {
                    buf[n] = 'T';
                    n++;
                    size += 64;
                }
                if (op & 1) {
                    buf[n] = 'Z';
                    size += 16;
                    n++;
                }
                buf[n] = '\0';
                size >>= 2;
                faultPrintf("  %05x.:Triangle:.(%s)....\n", off, buf);
                line++;
                if (line == 1) {
                    for (i = 0; i < size; i += 4) {
                        faultPrintf("  %08x.%08x.%08x.%08x\n", cur[i], cur[i + 1], cur[i + 2], cur[i + 3]);
                        line++;
                    }
                    sNextPageAddr = cur + size;
                } else {
                    sNextPageAddr = cur;
                }
                while (line < 15) {
                    faultPrintf("  ----------------------------------\n");
                    line++;
                }
                line = 30;
            } else {
                if (op == G_RDPPIPESYNC) {
                    mode = 0;
                }
                if (op == G_FILLRECT) {
                    mode = 0;
                }
                colorIdx = 0;
                if (mode != 0) {
                    faultFontSetColorMode(1);
                    colorIdx = 1;
                    mode = 0;
                }
                found = 0;
                for (i = 0; i < 27; i++) {
                    if (op == D_global_asm_8074685C[i].op) {
                        op = i;
                        found = 1;
                        i = 27;
                    }
                }
                if (D_global_asm_8074685C[op].warn != 0) {
                    mode = 1;
                }
                if (found) {
                    size = D_global_asm_8074685C[op].size >> 2;
                    faultPrintf("  %05x.:.%s...%s.\n", off, D_global_asm_8074685C[op].name, D_global_asm_80746A0C[colorIdx]);
                    line++;
                    if (size <= 2) {
                        faultPrintf("  %08x..%08x............\n", cur[0], cur[1]);
                        line++;
                    } else {
                        faultPrintf("  %08x.%08x.%08x.%08x...\n", cur[0], cur[1], cur[2], cur[3]);
                        line += 2;
                    }
                } else {
                    size = 2;
                    if (op == 0) {
                        faultPrintf(" %05x  NOOP..........\n", off);
                    } else {
                        faultPrintf("  %05x Undef.............\n", off);
                    }
                    line++;
                }
            }
            faultFontSetColorMode(0);
            cur += size;
        }
    }
    controllerStartRead();
    return ret;
}

#endif
