// The PC side of the Dreamcast port's PC build (Makefile.pvr): the window, its events and controller 1 from the
// keyboard or an SDL3 gamepad. The picture is gpu_pvr's: what the Dreamcast's PVR would show, made from the same
// headers and vertices. No N64 headers here: libultra's clash with SDL's.
#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <dc/pvr.h>
#include "pvr_host.h"

void vid_set_mode(int dm, int pm) {
    (void)dm;
    (void)pm;
}

void bfont_draw_str_ex(void *b, uint32_t width, uint32_t fg, uint32_t bg, uint8_t bpp, bool opaque, const char *str) {
    (void)b, (void)width, (void)fg, (void)bg, (void)bpp, (void)opaque, (void)str;
}

// KOS's pvr_txr_load_ex for 16-bit texels: into the PVR's twiddled order (x and y bits interleaved, y lowest),
// square blocks of the smaller side one after another.
static uint32_t twid(uint32_t v) {
    uint32_t r = 0, b;
    for (b = 0; b < 16; b++) {
        r |= ((v >> b) & 1) << (b * 2);
    }
    return r;
}

void pvr_txr_load_ex(const void *src, pvr_ptr_t dst, uint32_t w, uint32_t h, uint32_t flags) {
    const uint16_t *in = src;
    uint16_t *out = (uint16_t *)dst;
    uint32_t min = w < h ? w : h, mask = min - 1, x, y;

    (void)flags;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            out[(twid(y & mask) | (twid(x & mask) << 1)) + (x / min + y / min) * min * min] = in[y * w + x];
        }
    }
}

// The window is ours, not gpu_pvr's: the game finishes its PVR scenes on its scheduler thread, and SDL draws only
// from the thread that made the window. Each VI the main thread shows the last frame the PVR finished.
static SDL_Window *sWindow;
static SDL_Renderer *sRenderer;
static SDL_Texture *sTexture;
static uint8_t sRgb[640 * 480 * 3];

/** Opens the window, before gfx_window_init. DK64_SCALE=n makes it n times 640x480. */
void pc_host_window(void) {
    const char *scale = getenv("DK64_SCALE");
    int n = scale ? atoi(scale) : 1;

    setenv("BT3_PVR_RENDER", "soft", 0); // libpvr's GL path wants the GL context on the drawing thread
    if (n < 1) {
        n = 1;
    }
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO) ||
        (sWindow = SDL_CreateWindow("dk64 (gpu_pvr)", 640 * n, 480 * n, SDL_WINDOW_RESIZABLE)) == NULL ||
        (sRenderer = SDL_CreateRenderer(sWindow, NULL)) == NULL ||
        (sTexture = SDL_CreateTexture(sRenderer, SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_STREAMING, 640, 480)) == NULL) {
        fprintf(stderr, "host: no window: %s\n", SDL_GetError());
        exit(1);
    }
    SDL_SetRenderLogicalPresentation(sRenderer, 640, 480, SDL_LOGICAL_PRESENTATION_LETTERBOX);
}

/**
 * Main thread, each VI (the game's threads are stopped): the PVR's front buffer to the window.
 * DK64_SHOT=path DK64_SHOT_AT=n also writes the n-th shown frame to path (PPM).
 */
static void show_frame(void) {
    static int sFrames;
    const char *path = getenv("DK64_SHOT"), *at = getenv("DK64_SHOT_AT");
    FILE *f;

    if (sWindow == NULL || !pvr_host_read_front(sRgb, 640 * 3)) {
        return;
    }
    SDL_UpdateTexture(sTexture, NULL, sRgb, 640 * 3);
    SDL_RenderClear(sRenderer);
    SDL_RenderTexture(sRenderer, sTexture, NULL, NULL);
    SDL_RenderPresent(sRenderer);
    if (path != NULL && ++sFrames == (at ? atoi(at) : 600) && (f = fopen(path, "wb")) != NULL) {
        fprintf(f, "P6\n640 480\n255\n");
        fwrite(sRgb, 1, sizeof(sRgb), f);
        fclose(f);
        printf("host: frame %d written to %s\n", sFrames, path);
    }
}

// CONT_* button bits from PR/os_cont.h.
#define BTN_A 0x8000
#define BTN_B 0x4000
#define BTN_Z 0x2000
#define BTN_START 0x1000
#define BTN_UP 0x0800
#define BTN_DOWN 0x0400
#define BTN_LEFT 0x0200
#define BTN_RIGHT 0x0100
#define BTN_L 0x0020
#define BTN_R 0x0010
#define BTN_CUP 0x0008
#define BTN_CDOWN 0x0004
#define BTN_CLEFT 0x0002
#define BTN_CRIGHT 0x0001

#define STICK_MAX 80
#define STICK_DIAG 57
#define PAD_THRESHOLD 16000
#define PAD_DEADZONE 7000
#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

static const struct {
    SDL_Scancode key;
    unsigned short button;
} sKeys[] = {
    { SDL_SCANCODE_X, BTN_A },      { SDL_SCANCODE_SPACE, BTN_A },  { SDL_SCANCODE_C, BTN_B },
    { SDL_SCANCODE_Z, BTN_Z },      { SDL_SCANCODE_LSHIFT, BTN_Z }, { SDL_SCANCODE_E, BTN_R },
    { SDL_SCANCODE_Q, BTN_L },      { SDL_SCANCODE_RETURN, BTN_START }, { SDL_SCANCODE_I, BTN_CUP },
    { SDL_SCANCODE_K, BTN_CDOWN },  { SDL_SCANCODE_J, BTN_CLEFT },   { SDL_SCANCODE_L, BTN_CRIGHT },
    { SDL_SCANCODE_T, BTN_UP },     { SDL_SCANCODE_G, BTN_DOWN },    { SDL_SCANCODE_F, BTN_LEFT },
    { SDL_SCANCODE_H, BTN_RIGHT },
};

static const struct {
    SDL_GamepadButton pad;
    unsigned short button;
} sPadButtons[] = {
    { SDL_GAMEPAD_BUTTON_SOUTH, BTN_A },          { SDL_GAMEPAD_BUTTON_WEST, BTN_B },
    { SDL_GAMEPAD_BUTTON_EAST, BTN_CDOWN },        { SDL_GAMEPAD_BUTTON_NORTH, BTN_CLEFT },
    { SDL_GAMEPAD_BUTTON_START, BTN_START },       { SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, BTN_L },
    { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, BTN_R },  { SDL_GAMEPAD_BUTTON_DPAD_UP, BTN_UP },
    { SDL_GAMEPAD_BUTTON_DPAD_DOWN, BTN_DOWN },    { SDL_GAMEPAD_BUTTON_DPAD_LEFT, BTN_LEFT },
    { SDL_GAMEPAD_BUTTON_DPAD_RIGHT, BTN_RIGHT },
};

static SDL_Gamepad *sPad;
static unsigned short sButton;
static signed char sStickX, sStickY;

static int pad_axis(int v) {
    if (v > -PAD_DEADZONE && v < PAD_DEADZONE) {
        return 0;
    }
    v = v * STICK_MAX / 32767;
    return v > STICK_MAX ? STICK_MAX : v < -STICK_MAX ? -STICK_MAX : v;
}

/** Main thread, each VI: the window's events, then the controls. */
void pc_input_poll(void) {
    const bool *keys;
    unsigned short buttons = 0;
    SDL_Event ev;
    int x, y, i;

    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_EVENT_QUIT || (ev.type == SDL_EVENT_KEY_DOWN && ev.key.scancode == SDL_SCANCODE_ESCAPE)) {
            exit(0);
        }
    }
    if (!SDL_WasInit(SDL_INIT_GAMEPAD)) {
        SDL_InitSubSystem(SDL_INIT_GAMEPAD);
    }
    keys = SDL_GetKeyboardState(NULL);
    for (i = 0; i < COUNT(sKeys); i++) {
        if (keys[sKeys[i].key]) {
            buttons |= sKeys[i].button;
        }
    }
    x = (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D]) - (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A]);
    y = (keys[SDL_SCANCODE_UP] || keys[SDL_SCANCODE_W]) - (keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_S]);
    i = (x != 0 && y != 0) ? STICK_DIAG : STICK_MAX;
    x *= i;
    y *= i;

    if (sPad == NULL || !SDL_GamepadConnected(sPad)) {
        int n = 0;
        SDL_JoystickID *ids = SDL_GetGamepads(&n);

        if (sPad != NULL) {
            SDL_CloseGamepad(sPad);
        }
        sPad = (ids != NULL && n > 0) ? SDL_OpenGamepad(ids[0]) : NULL;
        SDL_free(ids);
    }
    if (sPad != NULL) {
        int px, py, rx, ry;

        for (i = 0; i < COUNT(sPadButtons); i++) {
            if (SDL_GetGamepadButton(sPad, sPadButtons[i].pad)) {
                buttons |= sPadButtons[i].button;
            }
        }
        if (SDL_GetGamepadAxis(sPad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > PAD_THRESHOLD) buttons |= BTN_Z;
        if (SDL_GetGamepadAxis(sPad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > PAD_THRESHOLD) buttons |= BTN_R;
        rx = SDL_GetGamepadAxis(sPad, SDL_GAMEPAD_AXIS_RIGHTX);
        ry = SDL_GetGamepadAxis(sPad, SDL_GAMEPAD_AXIS_RIGHTY);
        if (rx < -PAD_THRESHOLD) buttons |= BTN_CLEFT;
        if (rx > PAD_THRESHOLD) buttons |= BTN_CRIGHT;
        if (ry < -PAD_THRESHOLD) buttons |= BTN_CUP;
        if (ry > PAD_THRESHOLD) buttons |= BTN_CDOWN;
        px = pad_axis(SDL_GetGamepadAxis(sPad, SDL_GAMEPAD_AXIS_LEFTX));
        py = -pad_axis(SDL_GetGamepadAxis(sPad, SDL_GAMEPAD_AXIS_LEFTY));
        if (px != 0 || py != 0) {
            x = px;
            y = py;
        }
    }
    show_frame();
    sButton = buttons;
    sStickX = (signed char)x;
    sStickY = (signed char)y;
}

void pc_input_host(unsigned short *button, signed char *stickX, signed char *stickY) {
    *button = sButton;
    *stickX = sStickX;
    *stickY = sStickY;
}
