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
void pc_rsp_run(OSTask *task);

#endif
