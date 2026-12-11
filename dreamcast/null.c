// Dreamcast stand-ins for the Linux port's SDL pieces (linux/audio/output.c, linux/input.c): no sound
// output or input yet. The audio output will be the AICA. The renderer is dreamcast/gfx_pvr.c.
// No N64 or KOS headers: these only have to match linux/pc.h and port/port.h.

typedef struct OSTask OSTask;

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
