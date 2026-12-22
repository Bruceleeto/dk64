// libultra / N64 hardware layer for the Linux and Dreamcast ports (DKR's linux/reimpl.c, plus
// real threads). libultra's own thread/message C runs unchanged; underneath it, each OSThread gets a
// host pthread, and a baton passed between them lets only one run at a time, the one libultra
// schedules. The host main() is the idle thread (priority 0): it runs only when every game thread is
// blocked, and then plays the part of the interrupts (linux/main.c).
#include <string.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "pc.h"
#include "profile.h"

// ---------------------------------------------------------------- threads

// Game threads use under 9 KB (measured on the Dreamcast); the renderer and the interrupts run on main()'s stack.
#ifdef __DREAMCAST__
#define HOST_STACK_SIZE (64 * 1024)
#else
#define HOST_STACK_SIZE (1024 * 1024)
#endif

typedef struct {
    OSThread *t;
    pthread_cond_t go;
    s32 baton; // set when it may run
    unsigned zone; // the profiler zone current when it last gave up the baton (0: its thread zone)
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
    sHost[i].zone = 0;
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

#ifdef __DREAMCAST__
// The profiler's time follows the baton: what no zone claims goes to the thread running, by its OS id.
static unsigned thread_zone(HostThread *h) {
    static const char *const names[] = { "T0 pi/vi mgr", "T1 idle+main", "T2 boot", "T3 game", "T4", "T5 sched",
                                         "T6 audio?", "T7", "T8 fault", "T9 eeprom", "T10", "T11 boot" };
    if (h->zone == 0) {
        OSId id = h->t != NULL ? h->t->id : 0;
        h->zone = profZone(id >= 0 && id < (OSId)(sizeof names / sizeof names[0]) ? names[id] : "T other");
    }
    return h->zone;
}
#endif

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
#ifdef __DREAMCAST__
    {
        unsigned was = profEnter(thread_zone(h));
        if (from != NULL) {
            from->zone = was;
        }
    }
#endif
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

// Assets come from the pack tools/pc_pack.py makes from the ROM at build time (build/assets.bin), as DKR's
// port reads its assets.bin: every pointer-table file already unpacked (pc_pack_file, used by
// getPointerTableFile, and already byte-swapped by tools/pc_packswap.c), and the ROM ranges the game still reads raw (audio, the table directories, the
// uncompressed tables' files). Without a pack the ROM itself is read. Either way the file stays on disk
// and each "DMA" reads the piece it asks for (the Dreamcast's RAM can't hold either). Only one game thread
// runs at a time, so the file position needs no lock.
static FILE *sRomFile;
static u32 sRomSize;
static int sPack;          // sRomFile is the pack
static u32 *sPackRaw;      // (rom start, rom end, pack offset) x sPackRawCount, sorted
static u32 sPackRawCount;
static u32 *sPackFiles;    // (pack offset, size) per file, for every table in turn
static u32 sPackTable[32][2]; // per table: file count, first entry in sPackFiles
OSPiHandle *__osCurrentHandle[2];

static void fileRead(void *dst, u32 off, u32 size) {
    u32 done = 0;

    if (fseek(sRomFile, off, SEEK_SET) != 0) {
        pc_fatal("seek to 0x%X failed", off);
    }
    // Bounded reads, as KallistiOS's /pc (dcload) wants them.
    while (done < size) {
        u32 count = size - done > 0x8000 ? 0x8000 : size - done;

        if (fread((u8 *)dst + done, 1, count, sRomFile) != count) {
            pc_fatal("read at 0x%X failed", off + done);
        }
        done += count;
    }
}

static int packOpen(const char *path) {
    u32 head[4], fileIdx[64], n, i, first, total;

    sRomFile = fopen(path, "rb");
    if (sRomFile == NULL) {
        return 0;
    }
    if (fread(head, 4, 4, sRomFile) != 4 || memcmp(head, "DKPK", 4) != 0 || head[1] != 2) {
        pc_fatal("%s isn't a version 2 asset pack: rebuild it (make -f Makefile.pc build/assets.bin)", path);
    }
    fileRead(fileIdx, head[2], sizeof fileIdx);
    first = fileIdx[1];
    total = 0;
    for (i = 0; i < 32; i++) {
        sPackTable[i][0] = fileIdx[i * 2];
        sPackTable[i][1] = total;
        total += fileIdx[i * 2];
    }
    sPackFiles = malloc(total * 8);
    fileRead(sPackFiles, first, total * 8);
    fileRead(&n, head[3], 4);
    sPackRawCount = n;
    sPackRaw = malloc(n * 12);
    fileRead(sPackRaw, head[3] + 4, n * 12);
    sPack = 1;
    return 1;
}

// Opens the asset pack, or the ROM when there is none.
void pc_rom_open(const char *pack, const char *rom) {
    long size;

    if (pack != NULL && packOpen(pack)) {
        return;
    }
    sRomFile = fopen(rom, "rb");
    if (sRomFile == NULL) {
        pc_fatal("can't open %s or %s", pack != NULL ? pack : "(no pack)", rom);
    }
    if (fseek(sRomFile, 0, SEEK_END) != 0 || (size = ftell(sRomFile)) <= 0) {
        pc_fatal("can't read %s", rom);
    }
    sRomSize = (u32)size;
}

// Copies pointer-table file `index` of `table`, unpacked, to dst (at most cap bytes). Returns its size,
// or -1 when there's no pack (the game then reads and inflates it from the ROM). *ready (if given) says
// whether tools/pc_packswap.c already byte-swapped it; if not, the game's loader swaps it.
s32 pc_pack_file(s32 table, s32 index, void *dst, u32 cap, s32 *ready) {
    const u32 *e;
    u32 size;

    if (!sPack) {
        return -1;
    }
    if (table < 0 || table >= 32 || index < 0 || (u32)index >= sPackTable[table][0]) {
        pc_fatal("asset %d/%d isn't in the pack", (int)table, (int)index);
    }
    e = &sPackFiles[(sPackTable[table][1] + index) * 2];
    size = e[1] & 0x7FFFFFFF;
    if (ready != NULL) {
        *ready = (e[1] >> 31) != 0;
    }
    fileRead(dst, e[0], size < cap ? size : cap);
    return (s32)size;
}

void pc_rom_read(void *dst, u32 devAddr, u32 size) {
    u32 off = devAddr & 0x0FFFFFFF;

    if (!sPack) {
        if (off + size > sRomSize) {
            pc_fatal("ROM read 0x%X+0x%X past the end", off, size);
        }
        fileRead(dst, off, size);
        return;
    }
    // ROM ranges in the pack: the last one starting at or before off, then the ones after it
    while (size != 0) {
        u32 lo = 0, hi = sPackRawCount, n;
        const u32 *r;

        while (hi - lo > 1) {
            u32 mid = (lo + hi) / 2;
            if (sPackRaw[mid * 3] <= off) {
                lo = mid;
            } else {
                hi = mid;
            }
        }
        r = &sPackRaw[lo * 3];
        if (sPackRawCount == 0 || off < r[0] || off >= r[1]) {
            pc_fatal("ROM read at 0x%X isn't in the asset pack", off);
        }
        n = r[1] - off < size ? r[1] - off : size;
        fileRead(dst, r[2] + (off - r[0]), n);
        dst = (u8 *)dst + n;
        off += n;
        size -= n;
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
    memset(status, 0, sizeof(OSContStatus) * 4);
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

    memset(pads, 0, sizeof(OSContPad) * 4);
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
    memcpy(buffer, sEeprom + address * 8, 8);
    return 0;
}
s32 osEepromWrite(OSMesgQueue *mq, u8 address, u8 *buffer) {
    memcpy(sEeprom + address * 8, buffer, 8);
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
