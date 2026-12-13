// Linux port entry. Headless for now: runs the game threads and prints a status
// line per second (as tools/boottest.py does in ares).
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "pc.h"
#include "profile.h"

// Where the asset pack is (tools/pc_pack.py), and the ROM without one.
#define PC_PACK_PATH "build/assets.bin"
#define PC_ROM_PATH "baserom.us.z64"

#ifdef DREAMCAST
// The Dreamcast reads its files from the disc (/cd) when the disc has the pack, else from dcload's host
// folder (/pc, pc/ beside dk64.elf). The audio's files are there too (dreamcast/audio_aicaflow.c).
const char *gPcMount = "/pc";
static char sPackPath[32], sRomPath[32];

static void pcFindMount(void) {
    FILE *f = fopen("/cd/assets.bin", "rb");
    if (f != NULL) {
        fclose(f);
        gPcMount = "/cd";
    }
    snprintf(sPackPath, sizeof(sPackPath), "%s/assets.bin", gPcMount);
    snprintf(sRomPath, sizeof(sRomPath), "%s/baserom.us.z64", gPcMount);
}
#endif

static int sHeadless;
int gPcHeadless;
u32 gPortViWidth = 320;

typedef struct {
    OSMesgQueue *messageQueue;
    OSMesg message;
} PcEventState;
extern PcEventState __osEventStateTab[];
extern OSThread *__osRunQueue;
void __osTimerInterrupt(void);
void pc_boot(void); // src/dk64_boot/dk64_boot_1050.c

extern u8 current_map[4];
extern u8 object_timer[4];

// N64 low memory (boot parameters), pinned to 0x800003xx there.
s32 osTvType = OS_TV_NTSC;
void *osRomBase = (void *)0xB0000000;
s32 osResetType = 0;
u32 osMemSize = 0x800000;
s32 osAppNMIBuffer[16];
// Left in low RDRAM by the IPL; anti-tamper checks read them.
s32 D_80000310 = 0x17D9; // code_119370.c
s32 D_A00002E8 = 0xC86E2000; // heap.c

void pc_fatal(const char *fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    fputs("dk64: ", stderr);
    vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
    va_end(ap);
    exit(1);
}

void pc_log(const char *fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
    va_end(ap);
}

static void post(s32 event) {
    if (__osEventStateTab[event].messageQueue != NULL) {
        osSendMesg(__osEventStateTab[event].messageQueue, __osEventStateTab[event].message, OS_MESG_NOBLOCK);
    }
}

static u32 be32(const u8 *p) { // game RAM is native-endian; this reads our ints
    return *(const u32 *)p;
}

// The RDP starts on a frame as soon as the game hands it over and is done long before the next VI. The game
// relies on that: the next frame's update frees things the last one drew (a deleted sprite's display lists),
// so drawing at the next VI read freed memory. Draw now; the done events still come at the VI.
// The in-between images (frame interpolation) replay the same display list, so draw them now too: by the
// refresh that shows them the game has moved on and changed or freed what they read (objects popped out).
void pcGfxTaskStarted(OSTask *task) {
    if (!sHeadless) {
        unsigned prof = PROF_ENTER(Gfx);
        portGfxRunTask(task);
        portGfxRunDeferred();
        PROF_LEAVE(prof);
    }
}

// One VI period: what the N64's interrupts would deliver.
static void frame(void) {
    OSTask *task = gPcSp.pending;

    if (!sHeadless) {
        portGfxPumpEvents();
        pc_input_poll();
    }

    if (task != NULL) {
        gPcSp.pending = NULL;
        post(OS_EVENT_SP);
        if (task->t.type == M_GFXTASK) {
            post(OS_EVENT_DP); // drawn already, in pcGfxTaskStarted
        } else if (task->t.type == M_AUDTASK && !gPcAudioOff) {
            // with nowhere to play it, the mix isn't made: the HLE mixer is most of the Dreamcast's CPU time
            unsigned prof = PROF_ENTER(Audio);
            portAudioRunTask(task);
            PROF_LEAVE(prof);
        }
    }
    D_A4500004 = osAiGetLength();
    gPcVi.count++;
    if (gPcVi.swapped && !sHeadless) {
        portGfxPresent(gPcVi.next, gPcVi.black);
    }
    gPcVi.swapped = 0;
    gPcVi.cur = gPcVi.next;
    if (gPcVi.mq != NULL && gPcVi.retraceCount != 0 && gPcVi.count % gPcVi.retraceCount == 0) {
        osSendMesg(gPcVi.mq, gPcVi.msg, OS_MESG_NOBLOCK);
    }
    if (pc_compare_due()) {
        __osTimerInterrupt();
    }
}

int pcBootMap = -1; // --map (code_450.c)

int main(int argc, char **argv) {
    static OSThread idle;
    struct timespec next;
    const char *pack = PC_PACK_PATH;
    const char *rom = PC_ROM_PATH;
    s32 seconds = 0;
    s32 fast = 0;
    s32 i;

#ifdef DREAMCAST
    pcFindMount();
    pack = sPackPath;
    rom = sRomPath;
#endif
    for (i = 1; i < argc; i++) {
        if (!__builtin_strcmp(argv[i], "--seconds") && i + 1 < argc) {
            seconds = atoi(argv[++i]);
        } else if (!__builtin_strcmp(argv[i], "--map") && i + 1 < argc) {
            pcBootMap = strtol(argv[++i], NULL, 0); // e.g. 0x07: start save slot 0 straight in that map
        } else if (!__builtin_strcmp(argv[i], "--interp") && i + 1 < argc) {
            portGfxSetInterp(strtol(argv[++i], NULL, 0)); // 0 = 30 fps as on the N64; 1-3 = 60/120/240 by interpolation
        } else if (!__builtin_strcmp(argv[i], "--fast")) {
            fast = 1; // no 60 Hz pacing: run VIs back to back (testing)
        } else if (!__builtin_strcmp(argv[i], "--headless")) {
            sHeadless = 1;
            gPcHeadless = 1;
        } else {
            rom = argv[i];
            pack = NULL; // a ROM named on the command line: no pack
        }
    }
    pc_rom_open(pack, rom);
    if (!sHeadless) {
        portGfxInit();
    }
    __builtin_memset(&idle, 0, sizeof(idle));
    idle.priority = OS_PRIORITY_IDLE;
    pc_thread_adopt(&idle);
    osInitialize();
    pc_boot();
    clock_gettime(CLOCK_MONOTONIC, &next);
    for (i = 0; seconds == 0 || i < seconds * 60; i++) {
        struct timespec now;

        // A VI every 1/60 s against an absolute deadline, so frame time doesn't slow the game (and
        // starve the audio it generates for real time). More than 100 ms behind: catch up, don't race.
        next.tv_nsec += 1000000000 / 60;
        if (next.tv_nsec >= 1000000000) {
            next.tv_nsec -= 1000000000;
            next.tv_sec++;
        }
        clock_gettime(CLOCK_MONOTONIC, &now);
        if ((now.tv_sec - next.tv_sec) * 1000000000LL + (now.tv_nsec - next.tv_nsec) > 100000000LL) {
            next = now;
        }
        if (!fast) {
            // Sleep until the deadline (nanosleep, not clock_nanosleep: KallistiOS has only that one).
            long long wait = (next.tv_sec - now.tv_sec) * 1000000000LL + (next.tv_nsec - now.tv_nsec);

            if (wait > 0) {
                struct timespec ts;

                ts.tv_sec = wait / 1000000000LL;
                ts.tv_nsec = wait % 1000000000LL;
                {
                    unsigned prof = PROF_ENTER(Idle);
                    nanosleep(&ts, NULL);
                    PROF_LEAVE(prof);
                }
            }
        }
        pc_vi_tick();
        pc_interrupt_begin();
        frame();
        pc_interrupt_end();
        if (i % 60 == 59) {
            printf("t=%d vi=%u map=%X object_timer=%u\n", (i + 1) / 60, gPcVi.count, be32(current_map),
                   be32(object_timer));
            fflush(stdout);
        }
    }
    return 0;
}
