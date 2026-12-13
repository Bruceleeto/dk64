// The port's renderer hooks (linux/pc.h, port/port.h) on DKR's Dreamcast renderer (dreamcast/gfx.c): a frame's
// draws go into its lists as the game makes them, and the frame goes out when the game hands its graphics task over.
#include <kos.h>
#include "gfx.h"

typedef struct OSTask OSTask;

void portGfxInit(void) {
    gfx_window_init(320, 240, 1);
}

// The game's task is complete: its draws are in the frame's lists, and the scene goes out.
void portGfxRunTask(OSTask *task) {
    (void)task;
    gfx_frame_queue();
    gfx_frame_submitted();
}

int portGfxSetInterp(int level) {
    (void)level;
    return 0;
}

void portGfxRunDeferred(void) {
}

// The PVR flips at the end of its scene.
void portGfxPresent(void *fb, int black) {
    (void)fb;
    (void)black;
}

void portGfxPumpEvents(void) {
}

// CPU framebuffer effects (photo, wipes, blur): not drawn yet.
void portGfxCpuWrote(const void *p, unsigned int len) {
    (void)p;
    (void)len;
}

void portGfxSyncRdram(const void *p, unsigned int len) {
    (void)p;
    (void)len;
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
