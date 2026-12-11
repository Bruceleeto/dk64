// libultra / N64 hardware layer for the Linux and Dreamcast ports (DKR's linux/reimpl.c, plus
// real threads). libultra's own thread/message C runs unchanged; underneath it, each OSThread gets a
// host pthread, and a baton passed between them lets only one run at a time, the one libultra
// schedules. The host main() is the idle thread (priority 0): it runs only when every game thread is
// blocked, and then plays the part of the interrupts (linux/main.c).
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "pc.h"

// ---------------------------------------------------------------- threads

#define HOST_STACK_SIZE (1024 * 1024)

typedef struct {
    OSThread *t;
    pthread_cond_t go;
    s32 baton; // set when it may run
} HostThread;

static HostThread sHost[32];
static s32 sHostCount;
static pthread_mutex_t sBatonLock = PTHREAD_MUTEX_INITIALIZER;

extern OSThread *__osRunQueue;
extern OSThread *__osRunningThread;
extern struct __osThreadTail { OSThread *next; OSPri priority; } __osThreadTail;
void osDestroyThread(OSThread *t);

static void baton_give(HostThread *h) {
    pthread_mutex_lock(&sBatonLock);
    h->baton = 1;
    pthread_cond_signal(&h->go);
    pthread_mutex_unlock(&sBatonLock);
}

static void baton_wait(HostThread *h) {
    pthread_mutex_lock(&sBatonLock);
    while (!h->baton) {
        pthread_cond_wait(&h->go, &sBatonLock);
    }
    h->baton = 0;
    pthread_mutex_unlock(&sBatonLock);
}

static void *thread_entry(void *arg) {
    HostThread *h = arg;
    OSThread *t;

    baton_wait(h);
    t = __osRunningThread;
    ((void (*)(void *))(uintptr_t)t->context.pc)((void *)(uintptr_t)t->context.a0);
    osDestroyThread(NULL); // what __osCleanupThread does on the N64
    return NULL;
}

static HostThread *host_slot(OSThread *t) {
    s32 i;

    for (i = 0; i < sHostCount; i++) {
        if (sHost[i].t == t) {
            return &sHost[i];
        }
    }
    for (i = 0; i < sHostCount; i++) {
        if (sHost[i].t == NULL) { // a destroyed thread's
            break;
        }
    }
    if (i == sHostCount) {
        if (sHostCount == 32) {
            pc_fatal("too many threads");
        }
        sHostCount++;
        pthread_cond_init(&sHost[i].go, NULL);
    }
    sHost[i].t = t;
    sHost[i].baton = 0;
    return &sHost[i];
}

static HostThread *host_of(OSThread *t) {
    HostThread *h;
    pthread_t thread;
    pthread_attr_t attr;
    s32 i;

    for (i = 0; i < sHostCount; i++) {
        if (sHost[i].t == t) {
            return &sHost[i];
        }
    }
    h = host_slot(t);
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, HOST_STACK_SIZE);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&thread, &attr, thread_entry, h) != 0) {
        pc_fatal("can't create a thread");
    }
    pthread_attr_destroy(&attr);
    return h;
}

// The host main() becomes the idle thread.
void pc_thread_adopt(OSThread *t) {
    host_slot(t);
    t->state = OS_STATE_RUNNING;
    __osRunningThread = t;
}

void __osEnqueueThread(OSThread **queue, OSThread *t) {
    OSThread *pred = (OSThread *)queue;
    OSThread *succ = pred->next;

    while (succ->priority >= t->priority) {
        pred = succ;
        succ = succ->next;
    }
    t->next = succ;
    pred->next = t;
    t->queue = queue;
}

OSThread *__osPopThread(OSThread **queue) {
    OSThread *t = *queue;

    *queue = t->next;
    return t;
}

// Hands the baton to the next runnable thread. `from` waits for it to come back, or, when its
// thread has been destroyed (NULL), gives up its slot and ends.
static void switch_to(HostThread *from) {
    OSThread *next = __osPopThread(&__osRunQueue);
    HostThread *h = host_of(next);

    __osRunningThread = next;
    next->state = OS_STATE_RUNNING;
    if (h == from) {
        return;
    }
    baton_give(h);
    if (from != NULL) {
        baton_wait(from);
    } else {
        pthread_exit(NULL);
    }
}

// osDestroyThread on the running thread (osStartThread's other call needs no running thread, which
// never happens: the idle thread always runs). Its slot is freed for a thread created later in the
// same OSThread, and its host thread ends.
void __osDispatchThread(void) {
    s32 i;

    for (i = 0; i < sHostCount; i++) {
        if (sHost[i].t == __osRunningThread) {
            sHost[i].t = NULL;
        }
    }
    switch_to(NULL);
}

// Inside an "interrupt" (main.c's frame()) nothing switches threads: as on the N64, threads woken
// by a handler only run once it returns (pc_interrupt_end). Switching mid-handler let a woken thread
// free a stack OSTimer that __osTimerInterrupt was still reading.
static s32 sInInterrupt;
static s32 sReschedule;
void __osEnqueueAndYield(OSThread **queue);

void pc_interrupt_begin(void) {
    sInInterrupt = 1;
}
void pc_interrupt_end(void) {
    sInInterrupt = 0;
    if (sReschedule) {
        sReschedule = 0;
        __osRunningThread->state = OS_STATE_RUNNABLE;
        __osEnqueueAndYield(&__osRunQueue);
    }
}

void __osEnqueueAndYield(OSThread **queue) {
    OSThread *cur = __osRunningThread;

    if (sInInterrupt) {
        // Only osStartThread's preemption gets here (handlers never block): defer it.
        cur->state = OS_STATE_RUNNING;
        sReschedule = 1;
        return;
    }

    if (queue != NULL) {
        __osEnqueueThread(queue, cur);
    }
    switch_to(host_of(cur));
}

void __osCleanupThread(void) {
    osDestroyThread(NULL);
}

s32 __osDisableInt(void) {
    return 0;
}
void __osRestoreInt(s32 mask) {
}
u32 __OSGlobalIntMask = 0x003FFF01;
u32 osSetIntMask(u32 mask) {
    return 0;
}

// ---------------------------------------------------------------- CPU

static u32 sCompare;
static s32 sCompareSet;

// The CPU counter (46.875 MHz) runs on VI time: one VI's worth per VI (pc_vi_tick), plus wall-clock
// progress within the current VI, capped at half a VI. Timers only fire at a VI, so a slow VI (or
// main.c catching up) must not push the scheduler's ~6 ms audio timer past the next one: re-arming
// it pending corrupts the timer list, and firing it a VI late desyncs the audio thread's handshake
// with the scheduler (no audio task is queued when its tick arrives, and it waits forever).
#define COUNT_PER_VI (46875000u / 60)
static u32 sViCount;
static struct timespec sViWall;

void pc_vi_tick(void) {
    sViCount += COUNT_PER_VI;
    clock_gettime(CLOCK_MONOTONIC, &sViWall);
}
u32 osGetCount(void) {
    struct timespec ts;
    u64 ns;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    ns = (u64)(ts.tv_sec - sViWall.tv_sec) * 1000000000ull + (u64)(ts.tv_nsec - sViWall.tv_nsec);
    ns = ns * 46875ull / 1000000ull;
    return sViCount + (ns < COUNT_PER_VI / 2 ? (u32)ns : COUNT_PER_VI / 2);
}
void __osSetCompare(u32 v) {
    sCompare = v;
    sCompareSet = v != 0;
}
s32 pc_compare_due(void) {
    if (sCompareSet && (s32)(osGetCount() - sCompare) >= 0) {
        sCompareSet = 0;
        return 1;
    }
    return 0;
}
static u32 sFpcCsr = 0x01000800;
u32 __osGetFpcCsr(void) {
    return sFpcCsr;
}
u32 __osSetFpcCsr(u32 v) {
    u32 old = sFpcCsr;

    sFpcCsr = v;
    return old;
}
u32 __osProbeTLB(void *vaddr) {
    return (u32)(uintptr_t)vaddr;
}
void osInvalDCache(void *vaddr, s32 size) {
}
void osInvalICache(void *vaddr, s32 size) {
}
void osWritebackDCache(void *vaddr, s32 size) {
}
void osWritebackDCacheAll(void) {
}

// ---------------------------------------------------------------- PI (ROM)

// The ROM stays in its file and each "DMA" reads the piece it asks for, as DKR's Dreamcast port does
// (the 32 MB ROM doesn't fit in a Dreamcast's RAM). Linux reads it the same way. Only one game thread
// runs at a time, so the file position needs no lock.
static FILE *sRomFile;
static u32 sRomSize;
OSPiHandle *__osCurrentHandle[2];

void pc_rom_open(const char *path) {
    long size;

    sRomFile = fopen(path, "rb");
    if (sRomFile == NULL) {
        pc_fatal("can't open %s", path);
    }
    if (fseek(sRomFile, 0, SEEK_END) != 0 || (size = ftell(sRomFile)) <= 0) {
        pc_fatal("can't read %s", path);
    }
    sRomSize = (u32)size;
}

void pc_rom_read(void *dst, u32 devAddr, u32 size) {
    u32 off = devAddr & 0x0FFFFFFF;
    u32 done = 0;

    if (off + size > sRomSize) {
        pc_fatal("ROM read 0x%X+0x%X past the end", off, size);
    }
    if (fseek(sRomFile, off, SEEK_SET) != 0) {
        pc_fatal("ROM seek to 0x%X failed", off);
    }
    // Bounded reads, as KallistiOS's /pc (dcload) wants them.
    while (done < size) {
        u32 count = size - done > 0x8000 ? 0x8000 : size - done;

        if (fread((u8 *)dst + done, 1, count, sRomFile) != count) {
            pc_fatal("ROM read at 0x%X failed", off + done);
        }
        done += count;
    }
}
s32 osPiRawStartDma(s32 direction, u32 devAddr, void *dramAddr, u32 size) {
    pc_rom_read(dramAddr, devAddr, size);
    return 0;
}
s32 osPiStartDma(OSIoMesg *mb, s32 priority, s32 direction, u32 devAddr, void *vAddr, u32 nbytes,
                 OSMesgQueue *mq) {
    pc_rom_read(vAddr, devAddr, nbytes);
    osSendMesg(mq, mb, OS_MESG_NOBLOCK);
    return 0;
}
s32 osPiReadIo(u32 devAddr, u32 *data) {
    u8 b[4];

    pc_rom_read(b, devAddr, 4);
    *data = (b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3];
    return 0;
}
u32 osPiGetStatus(void) {
    return 0;
}
void osCreatePiManager(OSPri pri, OSMesgQueue *cmdQ, OSMesg *cmdBuf, s32 cmdMsgCnt) {
    osCreateMesgQueue(cmdQ, cmdBuf, cmdMsgCnt);
}

// ---------------------------------------------------------------- VI

PcVi gPcVi;

void osCreateViManager(OSPri pri) {
}
void osViSetMode(OSViMode *mode) {
    gPcVi.mode = mode;
}
u32 osViGetCurrentMode(void) {
    return gPcVi.mode != NULL ? gPcVi.mode->type : 2;
}
void osViBlack(u8 black) {
    gPcVi.black = black;
}
void osViSetSpecialFeatures(u32 f) {
}
void osViSetEvent(OSMesgQueue *mq, OSMesg msg, u32 retraceCount) {
    gPcVi.mq = mq;
    gPcVi.msg = msg;
    gPcVi.retraceCount = retraceCount;
}
void osViSwapBuffer(void *fb) {
    gPcVi.next = fb;
    gPcVi.swapped = 1;
}
void *osViGetCurrentFramebuffer(void) {
    return gPcVi.cur;
}
void *osViGetNextFramebuffer(void) {
    return gPcVi.next;
}

// ---------------------------------------------------------------- RSP/RDP

PcSp gPcSp;

void osSpTaskLoad(OSTask *task) {
}
void osSpTaskStartGo(OSTask *task) {
    gPcSp.pending = task;
    if (task->t.type == M_GFXTASK) {
        pcGfxTaskStarted(task);
    }
}
void osSpTaskYield(void) {
}
u32 osSpTaskYielded(OSTask *task) {
    return 0;
}
void __osSpSetStatus(u32 v) {
}
u32 osDpGetStatus(void) {
    return 0;
}
void osDpSetStatus(u32 v) {
}

// ---------------------------------------------------------------- AI

// Buffers go to SDL (linux/audio/output.c). The AI plays one buffer while the next waits; its
// length register counts what is left of the playing one, which the game uses to size the next.
static u32 sAiLastSize;
int gPcAudioOff; // the output didn't open (no sound device; the Dreamcast's output isn't written yet)

s32 osAiSetFrequency(u32 freq) {
    if (!gPcHeadless) {
        gPcAudioOff = !pc_audio_open(freq);
    }
    return freq;
}
s32 osAiSetNextBuffer(void *buf, u32 size) {
    pc_audio_push(buf, size);
    sAiLastSize = size;
    return 0;
}
u32 osAiGetLength(void) {
    // The game sizes each audio frame to keep 92-277 samples left in the AI. Counted against the
    // whole SDL queue, that is less than SDL takes at once: the queue ran dry several times a
    // second, SDL played silence, and the music fell ~3% behind the game (the DK Rap words).
    // So the queue's cushion of device buffers isn't counted.
    u32 queued = pc_audio_queued();
    u32 cushion = pc_audio_cushion();
    queued = queued > cushion ? queued - cushion : 0;
    return queued < sAiLastSize ? queued : sAiLastSize;
}
// AI_LEN_REG: the audio thread reads it directly (code_6710.c); main.c refreshes it every VI.
u32 D_A4500004;

// ---------------------------------------------------------------- SI

s32 osContInit(OSMesgQueue *mq, u8 *bitpattern, OSContStatus *status) {
    *bitpattern = 1;
    __builtin_memset(status, 0, sizeof(OSContStatus) * 4);
    status[0].type = CONT_TYPE_NORMAL;
    status[1].errno = status[2].errno = status[3].errno = CONT_NO_RESPONSE_ERROR;
    return 0;
}
s32 osContSetCh(u8 ch) {
    return 0;
}
s32 osContStartReadData(OSMesgQueue *mq) {
    osSendMesg(mq, NULL, OS_MESG_NOBLOCK);
    return 0;
}
void osContGetReadData(OSContPad *pads) {
    s32 i;

    __builtin_memset(pads, 0, sizeof(OSContPad) * 4);
    pc_input_host(&pads[0].button, &pads[0].stick_x, &pads[0].stick_y);
    for (i = 1; i < 4; i++) {
        pads[i].errno = CONT_NO_RESPONSE_ERROR;
    }
}

static u8 sEeprom[2048];
s32 osEepromProbe(OSMesgQueue *mq) {
    return EEPROM_TYPE_16K;
}
s32 osEepromRead(OSMesgQueue *mq, u8 address, u8 *buffer) {
    __builtin_memcpy(buffer, sEeprom + address * 8, 8);
    return 0;
}
s32 osEepromWrite(OSMesgQueue *mq, u8 address, u8 *buffer) {
    __builtin_memcpy(sEeprom + address * 8, buffer, 8);
    return 0;
}
s32 osMotorInit(OSMesgQueue *mq, OSPfs *pfs, int channel) {
    return PFS_ERR_NOPACK;
}
s32 __osMotorAccess(OSPfs *pfs, s32 flag) {
    return PFS_ERR_NOPACK;
}

void __osTimerServicesInit(void);
void osInitialize(void) {
    __osTimerServicesInit();
}

// ---------------------------------------------------------------- linker symbols

// Overlay bounds: everything is linked at once and overlay loading is a no-op,
// so each range is empty.
// (ASM_NAME: C names get a leading underscore on some targets, such as the Dreamcast's sh-elf.)
#define ASM_STR2(x) #x
#define ASM_STR(x) ASM_STR2(x)
#define ASM_NAME(name) ASM_STR(__USER_LABEL_PREFIX__) #name
#define SEGMENT(name)                                                                                    \
    __asm__(".globl " ASM_NAME(name##_VRAM) ", " ASM_NAME(name##_VRAM_END) ", " ASM_NAME(name##_BSS_START) \
            ", " ASM_NAME(name##_BSS_END) "\n.data\n" ASM_NAME(name##_VRAM) ":\n" ASM_NAME(name##_VRAM_END) \
            ":\n" ASM_NAME(name##_BSS_START) ":\n" ASM_NAME(name##_BSS_END) ":\n.long 0\n.text");
SEGMENT(dk64_boot)
SEGMENT(global_asm)
SEGMENT(multiplayer)
SEGMENT(minecart)
SEGMENT(bonus)
SEGMENT(race)
SEGMENT(critter)
SEGMENT(boss)
SEGMENT(jetpac)
SEGMENT(menu)
SEGMENT(arcade)
__asm__(".globl " ASM_NAME(rspText_VRAM) ", " ASM_NAME(rspText_VRAM_END) "\n.data\n" ASM_NAME(rspText_VRAM) ":\n"
        ASM_NAME(rspText_VRAM_END) ":\n.long 0\n.text");

// RSP microcode: never run (rendering and audio are HLE).
u8 _binary_bin_global_asm_n_aspMainText_bin_start[8], _binary_bin_global_asm_n_aspMainText_bin_end[1];
u8 _binary_bin_global_asm_f3dex2_bin_start[8], _binary_bin_global_asm_f3dex2_bin_end[1];
