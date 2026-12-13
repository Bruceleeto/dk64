// What port/endian and the audio HLE need from the port: logging, big-endian reads, game memory.
#ifndef GFX_PORT_INTERNAL_H
#define GFX_PORT_INTERNAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <PR/ultratypes.h>
#include <PR/gbi.h>
#include <PR/sptask.h>

void pc_fatal(const char *fmt, ...) __attribute__((noreturn));
void pc_log(const char *fmt, ...);
#define portAbort pc_fatal
#define portLog pc_log

static inline u16 portReadBE16(const void *p) {
    const u8 *b = p;
    return (u16)((b[0] << 8) | b[1]);
}
static inline u32 portReadBE32(const void *p) {
    const u8 *b = p;
    return ((u32)b[0] << 24) | ((u32)b[1] << 16) | ((u32)b[2] << 8) | b[3];
}

// Game memory is the binary itself (code, data, BSS with gPcRam).
extern char __executable_start[], _end[];
#define PORT_GAME_LIMIT ((u32)_end)
static inline u32 portHostAddr(u32 a) {
    return a;
}

typedef struct { void *p; u32 n; } QsRange;
#define QS_RANGE(v) ((QsRange){ (void *)&(v), (u32)sizeof(v) })

extern u32 gPortViWidth;
#define PORT_GFX_BLANK_SIDES 0x57494445u /* "WIDE": widescreen side blanking marker */
static inline int portPaceRefreshesPerVi(void) {
    return 1;
}

#endif
