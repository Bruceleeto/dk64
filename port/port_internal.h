// Shared by the PC ports (Linux, Dreamcast). port/endian/ comes from webby-kong (CC0).
#ifndef PORT_INTERNAL_H
#define PORT_INTERNAL_H

#include <ultra64.h>
#include "port.h"

#define memcpy __builtin_memcpy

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
void portSwap16(void *p, u32 count);
void portSwap32(void *p, u32 count);

#endif
