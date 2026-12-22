// Dreamcast stand-in for the Linux port's SDL audio output (linux/audio/output.c): no sound output yet.
// It will be the AICA. The renderer is dreamcast/gfx_pvr.c, input dreamcast/input.c.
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
