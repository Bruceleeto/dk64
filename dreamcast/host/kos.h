/* The KOS a PC build of the Dreamcast port needs (Makefile.pvr): the PVR from gpu_pvr (third_party/gpu_pvr, a
 * software PVR in an SDL3 window), the rest from dreamcast/host/host.c. */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <dc/pvr.h>
#include <dc/sq.h>
#include <dc/video.h>
#include <arch/cache.h>
#include <arch/timer.h>

static inline uint64_t timer_ns_gettime64(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000u + ts.tv_nsec;
}
static inline uint64_t timer_us_gettime64(void) {
    return timer_ns_gettime64() / 1000u;
}
#ifndef SQ_MASK_DEST
#define SQ_MASK_DEST(a) ((uint32_t)(a))
#endif

/* video modes: gpu_pvr has one, 640x480 */
#ifndef DM_640x480
#define DM_640x480 1
#endif
#ifndef PM_RGB888P
#define PM_RGB888P 3
#endif
void vid_set_mode(int dm, int pm);

/* the BIOS font: blank on the PC */
void bfont_draw_str_ex(void *b, uint32_t width, uint32_t fg, uint32_t bg, uint8_t bpp, bool opaque, const char *str);
