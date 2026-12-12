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
void pcGfxTaskStarted(OSTask *task); // main.c: renders a graphics task as soon as it starts

void pc_fatal(const char *fmt, ...) __attribute__((noreturn));
void pc_thread_adopt(OSThread *t);
s32 pc_compare_due(void);
void pc_rom_open(const char *pack, const char *rom); // reimpl.c: the asset pack, or the ROM without one
s32 pc_pack_file(s32 table, s32 index, void *dst, u32 cap, s32 *ready);
void pc_rom_read(void *dst, u32 devAddr, u32 size);
// linux/input.c: controller 1 from the keyboard and a game controller.
// linux/audio: the RSP audio HLE and SDL output.
void portAudioRunTask(OSTask *task);
int pc_audio_open(unsigned int freq);
void pc_audio_push(const void *buf, unsigned int size);
unsigned int pc_audio_queued(void);
unsigned int pc_audio_cushion(void);
extern int gPcHeadless;
extern int gPcAudioOff; // linux/reimpl.c: no output, so audio tasks are skipped
void pc_vi_tick(void); // advances the CPU counter one VI
void pc_interrupt_begin(void);
void pc_interrupt_end(void);
extern u32 D_A4500004; // AI_LEN_REG (reimpl.c)
void pc_input_host(unsigned short *button, signed char *stickX, signed char *stickY);
void pc_input_poll(void); // main thread, each VI: reads SDL into what pc_input_host returns
// The renderer (linux/gfx, from webby-kong).
extern u32 gPortViWidth;
void portGfxInit(void);
void portGfxRunTask(OSTask *task);
int portGfxSetInterp(int level); // gfx.c: frame interpolation level (0 = off)
void portGfxRunDeferred(void); // gfx.c: draws the in-between images of the last task
void portGfxPresent(void *fb, int black);
void portGfxPumpEvents(void); // exits when the window closes

#endif
