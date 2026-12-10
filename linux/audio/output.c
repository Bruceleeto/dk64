// Audio output: the game's AI buffers (s16 stereo, host byte order after the HLE) queued to SDL.
// No N64 headers here: libultra's os_libc.h clashes with SDL's libc ones.
#include <SDL2/SDL.h>
#include <stdio.h>

// More than this queued and new buffers are dropped (the game is running ahead).
#define MAX_QUEUED_BYTES (22050 * 4 / 4) // 250 ms at 22050 Hz stereo s16

static SDL_AudioDeviceID sDev;
static unsigned int sDeviceBytes;

int pc_audio_open(unsigned int freq) {
    SDL_AudioSpec want, got;

    if (sDev != 0) {
        return 1;
    }
    if (!SDL_WasInit(SDL_INIT_AUDIO) && SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
        fprintf(stderr, "audio: %s; running silent\n", SDL_GetError());
        return 0;
    }
    SDL_zero(want);
    want.freq = (int) freq;
    want.format = AUDIO_S16SYS;
    want.channels = 2;
    want.samples = 512;
    sDev = SDL_OpenAudioDevice(NULL, 0, &want, &got, 0);
    if (sDev == 0) {
        fprintf(stderr, "audio: %s; running silent\n", SDL_GetError());
        return 0;
    }
    sDeviceBytes = (unsigned int) got.samples * 4;
    SDL_PauseAudioDevice(sDev, 0);
    return 1;
}

void pc_audio_push(const void *buf, unsigned int size) {
    if (sDev != 0 && SDL_GetQueuedAudioSize(sDev) + size <= MAX_QUEUED_BYTES) {
        SDL_QueueAudio(sDev, buf, size);
    }
}

// SDL drains the queue a device buffer at a time; this much more stays queued so it never runs dry.
unsigned int pc_audio_cushion(void) {
    return sDeviceBytes * 2;
}

unsigned int pc_audio_queued(void) {
    return sDev != 0 ? SDL_GetQueuedAudioSize(sDev) : 0;
}
