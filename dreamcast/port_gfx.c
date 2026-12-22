// The port's renderer hooks (linux/pc.h, port/port.h) on DKR's Dreamcast renderer (dreamcast/gfx.c): a frame's
// draws go into its lists as the game makes them, and the frame goes out when the game hands its graphics task over.
#include <kos.h>
#include "gfx.h"

// The PVR flips at the end of its scene; portGfxPresent (below) only drives the profiler.
#ifndef _arch_dreamcast
void pc_host_window(void); // dreamcast/host/host.c: the window gpu_pvr draws in
#endif

void portGfxInit(void) {
#ifndef _arch_dreamcast
    pc_host_window();
#endif
    gfx_window_init(320, 240, 1);
}

int portGfxSetInterp(int level) {
    (void)level;
    return 0;
}

void portGfxRunDeferred(void) {
}


void portGfxPumpEvents(void) {
}

// Framebuffers the CPU drew since the last display list. One the game then shows is put on screen as it is (the boot
// screen's red Nintendo logo). A display list clears them: what it draws is what the PVR shows. The CPU framebuffer
// effects (photo, wipes, blur) aren't drawn yet.
static const void *sCpuFb[2];

void portGfxCpuWrote(const void *p, unsigned int len) {
    int i;

    if (len < 320 * 240 * 2) {
        return;
    }
    for (i = 0; i < 2; i++) {
        if (sCpuFb[i] == p) {
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        if (sCpuFb[i] == NULL) {
            sCpuFb[i] = p;
            return;
        }
    }
    sCpuFb[0] = p;
}

void portGfxDisplayListRan(void) {
    if (sCpuFb[0] != NULL || sCpuFb[1] != NULL) {
        sCpuFb[0] = sCpuFb[1] = NULL;
        gfx_release_framebuffer();
    }
}

// Asset files the game loads and frees: the native meshes (dreamcast/native.c) will key on them.
void portNatFileLoaded(int table, int index, void *buf, unsigned int size) {
    (void)table;
    (void)index;
    (void)buf;
    (void)size;
}

void portNatForget(void *p) {
    (void)p;
}

// The frame's points gfx.c calls (DKR's dreamcast/main.c has its own): a frame starts, a list opens, the last closes.
void pc_frame_begin(void) {
}

void pc_frame_list_begin(pvr_list_t list) {
    (void)list;
}

void pc_frame_lists_done(void) {
}

// DC_PROF=1: where the time goes. Timer 1 samples the interrupted PC a few thousand times a second from 20 s to
// 50 s after start; the counts (one per 32 bytes of code) go to /pc/prof_samples.bin, which tools/dc_prof.py reads.
#if DC_PROF
#define PROF_BASE 0x8c010000u
#define PROF_BUCKETS (2048u * 1024u / 32u)
static unsigned short sSamples[PROF_BUCKETS];
static unsigned int sSampleInfo[4]; // samples, outside the range, bucket bytes, base
static uint64_t sProfStart;
static int sProfState;

static void profIrq(irq_t code, irq_context_t *context, void *data) {
    unsigned int bucket = (context->pc - PROF_BASE) / 32u;

    (void)code;
    (void)data;
    timer_clear(TMU1);
    sSampleInfo[0]++;
    if (bucket >= PROF_BUCKETS) {
        sSampleInfo[1]++;
    } else if (sSamples[bucket] != 0xFFFF) {
        sSamples[bucket]++;
    }
}

static void profTick(void) {
    uint64_t now = timer_ms_gettime64();

    if (sProfState == 0) {
        sProfStart = now;
        sProfState = 1;
    } else if (sProfState == 1 && now - sProfStart >= 20000) {
        sSampleInfo[2] = 32;
        sSampleInfo[3] = PROF_BASE;
        irq_set_handler(EXC_TMU1_TUNI1, profIrq, NULL);
        timer_prime(TMU1, 3989, 1);
        timer_start(TMU1);
        sProfState = 2;
        printf("prof: sampling\n");
    } else if (sProfState == 2 && now - sProfStart >= 50000) {
        file_t f;

        timer_stop(TMU1);
        f = fs_open("/pc/prof_samples.bin", O_WRONLY | O_CREAT | O_TRUNC);
        if (f != FILEHND_INVALID) {
            fs_write(f, sSampleInfo, sizeof(sSampleInfo));
            fs_write(f, sSamples, sizeof(sSamples));
            fs_close(f);
        }
        sProfState = 3;
        printf("prof: %u samples written to /pc/prof_samples.bin\n", sSampleInfo[0]);
    }
}
#else
#define profTick() ((void)0)
#endif

void portGfxPresent(void *fb, int black) {
    (void)black;
    if (fb != NULL && (fb == sCpuFb[0] || fb == sCpuFb[1])) {
        gfx_present_framebuffer((const unsigned short *)fb);
    }
    profTick();
}
