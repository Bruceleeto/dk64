// Dreamcast stand-ins for the Linux port's SDL/GL pieces (linux/gfx, linux/audio/output.c,
// linux/input.c): the game builds and runs on the shared code with no picture, sound or input.
// The renderer will come from DKR's Dreamcast port; the audio output will be the AICA.
// No N64 or KOS headers: these only have to match linux/pc.h and port/port.h.

typedef struct OSTask OSTask;

// ---- renderer (linux/gfx)
void portGfxInit(void) {
}
void portGfxRunTask(OSTask *task) {
    (void)task;
}
int portGfxSetInterp(int level) {
    (void)level;
    return 0;
}
void portGfxRunDeferred(void) {
}
void portGfxPresent(void *fb, int black) {
    (void)fb;
    (void)black;
}
void portGfxPumpEvents(void) {
}
void portGfxCpuWrote(const void *p, unsigned int len) {
    (void)p;
    (void)len;
}
void portGfxSyncRdram(const void *p, unsigned int len) {
    (void)p;
    (void)len;
}

// ---- audio output (linux/audio/output.c); the HLE mixer (naudio.c) still runs
int pc_audio_open(unsigned int freq) {
    (void)freq;
    return 0;
}
void pc_audio_push(const void *buf, unsigned int size) {
    (void)buf;
    (void)size;
}
unsigned int pc_audio_queued(void) {
    return 0;
}
unsigned int pc_audio_cushion(void) {
    return 0;
}

// ---- input (linux/input.c)
void pc_input_poll(void) {
}
void pc_input_host(unsigned short *button, signed char *stickX, signed char *stickY) {
    *button = 0;
    *stickX = 0;
    *stickY = 0;
}
