// Shared by linux/*.c.
#ifndef PC_H
#define PC_H

#include <ultra64.h>

typedef struct {
    OSViMode *mode;
    OSMesgQueue *mq;
    OSMesg msg;
    u32 retraceCount;
    u32 count;
    void *cur, *next;
    u8 black;
    u8 swapped; // osViSwapBuffer since the last VI
} PcVi;

typedef struct {
    OSTask *pending;
} PcSp;

extern PcVi gPcVi;
extern PcSp gPcSp;
extern u8 *gPcRom;
extern u32 gPcRomSize;

void pc_fatal(const char *fmt, ...) __attribute__((noreturn));
void pc_thread_adopt(OSThread *t);
s32 pc_compare_due(void);
void pc_rom_read(void *dst, u32 devAddr, u32 size);
void pc_input_read(OSContPad *pad);
// The renderer (linux/gfx, from webby-kong).
extern u32 gPortViWidth;
void portGfxInit(void);
void portGfxRunTask(OSTask *task);
void portGfxPresent(void *fb, int black);
void portGfxPumpEvents(void); // exits when the window closes

#endif
