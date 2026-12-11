// Controller 1 from the keyboard and the first SDL game controller, polled on the main thread.
// No N64 headers here: libultra's os_libc.h clashes with SDL's libc ones.
#include <SDL2/SDL.h>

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

// A real stick reaches about 80; it is round, so a diagonal gets about 57 per axis.
#define STICK_MAX 80
#define STICK_DIAG 57
// Analog triggers and the right stick count as pressed past this.
#define PAD_THRESHOLD 16000
#define PAD_DEADZONE 7000

typedef struct {
    int scancode;
    unsigned short button;
} KeyBinding;

static const KeyBinding sKeys[] = {
    { SDL_SCANCODE_X, BTN_A },           // jump
    { SDL_SCANCODE_SPACE, BTN_A },
    { SDL_SCANCODE_C, BTN_B },           // attack
    { SDL_SCANCODE_Z, BTN_Z },           // crouch
    { SDL_SCANCODE_LSHIFT, BTN_Z },
    { SDL_SCANCODE_E, BTN_R },
    { SDL_SCANCODE_Q, BTN_L },
    { SDL_SCANCODE_RETURN, BTN_START },
    { SDL_SCANCODE_I, BTN_CUP },
    { SDL_SCANCODE_K, BTN_CDOWN },
    { SDL_SCANCODE_J, BTN_CLEFT },
    { SDL_SCANCODE_L, BTN_CRIGHT },
    { SDL_SCANCODE_T, BTN_UP },          // d-pad
    { SDL_SCANCODE_G, BTN_DOWN },
    { SDL_SCANCODE_F, BTN_LEFT },
    { SDL_SCANCODE_H, BTN_RIGHT },
};

typedef struct {
    SDL_GameControllerButton sdl;
    unsigned short button;
} PadBinding;

static const PadBinding sPadButtons[] = {
    { SDL_CONTROLLER_BUTTON_A, BTN_A },
    { SDL_CONTROLLER_BUTTON_X, BTN_B },
    { SDL_CONTROLLER_BUTTON_B, BTN_CDOWN },
    { SDL_CONTROLLER_BUTTON_Y, BTN_CLEFT },
    { SDL_CONTROLLER_BUTTON_START, BTN_START },
    { SDL_CONTROLLER_BUTTON_LEFTSHOULDER, BTN_L },
    { SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, BTN_R },
    { SDL_CONTROLLER_BUTTON_DPAD_UP, BTN_UP },
    { SDL_CONTROLLER_BUTTON_DPAD_DOWN, BTN_DOWN },
    { SDL_CONTROLLER_BUTTON_DPAD_LEFT, BTN_LEFT },
    { SDL_CONTROLLER_BUTTON_DPAD_RIGHT, BTN_RIGHT },
};

#define COUNT(a) ((int) (sizeof(a) / sizeof((a)[0])))

static SDL_GameController *sPad;

static void open_pad(void) {
    int i;

    if (sPad != NULL && SDL_GameControllerGetAttached(sPad)) {
        return;
    }
    if (sPad != NULL) {
        SDL_GameControllerClose(sPad);
        sPad = NULL;
    }
    for (i = 0; i < SDL_NumJoysticks(); i++) {
        if (SDL_IsGameController(i) && (sPad = SDL_GameControllerOpen(i)) != NULL) {
            return;
        }
    }
}

static int key_axis(const Uint8 *keys, int negA, int negB, int posA, int posB) {
    return ((keys[posA] || keys[posB]) ? 1 : 0) - ((keys[negA] || keys[negB]) ? 1 : 0);
}

// SDL axis (-32768..32767, y down) to an N64 stick value, with a deadzone.
static int pad_axis(int v) {
    if (v > -PAD_DEADZONE && v < PAD_DEADZONE) {
        return 0;
    }
    v = v * STICK_MAX / 32767;
    return v > STICK_MAX ? STICK_MAX : v < -STICK_MAX ? -STICK_MAX : v;
}

int pc_warp_is_open(void); // linux/warp.c

// What the controls were at the last poll: game threads read it (pc_input_host), main() writes it.
static unsigned short sButton;
static signed char sStickX, sStickY;

// Main thread, once per VI after the event pump: SDL wants its controller calls there, and the game's
// threads are pthreads (linux/reimpl.c). They never run alongside main(), so no lock is needed.
void pc_input_poll(void) {
    unsigned short *button = &sButton;
    signed char *stickX = &sStickX, *stickY = &sStickY;

    if (pc_warp_is_open()) { // the menu has the keyboard; the game sees nothing held
        *button = 0;
        *stickX = 0;
        *stickY = 0;
        return;
    }
    const Uint8 *keys;
    unsigned short buttons = 0;
    int x, y, i;

    *button = 0;
    *stickX = 0;
    *stickY = 0;
    // Never headless: main() polls only with a window.
    if (!SDL_WasInit(SDL_INIT_GAMECONTROLLER)) {
        SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);
    }

    keys = SDL_GetKeyboardState(NULL);
    for (i = 0; i < COUNT(sKeys); i++) {
        if (keys[sKeys[i].scancode]) {
            buttons |= sKeys[i].button;
        }
    }
    x = key_axis(keys, SDL_SCANCODE_LEFT, SDL_SCANCODE_A, SDL_SCANCODE_RIGHT, SDL_SCANCODE_D);
    y = key_axis(keys, SDL_SCANCODE_DOWN, SDL_SCANCODE_S, SDL_SCANCODE_UP, SDL_SCANCODE_W);
    i = (x != 0 && y != 0) ? STICK_DIAG : STICK_MAX;
    x *= i;
    y *= i;

    open_pad();
    if (sPad != NULL) {
        int px, py, rx, ry;

        for (i = 0; i < COUNT(sPadButtons); i++) {
            if (SDL_GameControllerGetButton(sPad, sPadButtons[i].sdl)) {
                buttons |= sPadButtons[i].button;
            }
        }
        if (SDL_GameControllerGetAxis(sPad, SDL_CONTROLLER_AXIS_TRIGGERLEFT) > PAD_THRESHOLD) {
            buttons |= BTN_Z;
        }
        if (SDL_GameControllerGetAxis(sPad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > PAD_THRESHOLD) {
            buttons |= BTN_R;
        }
        // Right stick: the C buttons.
        rx = SDL_GameControllerGetAxis(sPad, SDL_CONTROLLER_AXIS_RIGHTX);
        ry = SDL_GameControllerGetAxis(sPad, SDL_CONTROLLER_AXIS_RIGHTY);
        if (rx < -PAD_THRESHOLD) {
            buttons |= BTN_CLEFT;
        }
        if (rx > PAD_THRESHOLD) {
            buttons |= BTN_CRIGHT;
        }
        if (ry < -PAD_THRESHOLD) {
            buttons |= BTN_CUP;
        }
        if (ry > PAD_THRESHOLD) {
            buttons |= BTN_CDOWN;
        }
        px = pad_axis(SDL_GameControllerGetAxis(sPad, SDL_CONTROLLER_AXIS_LEFTX));
        py = -pad_axis(SDL_GameControllerGetAxis(sPad, SDL_CONTROLLER_AXIS_LEFTY));
        if (px != 0 || py != 0) {
            x = px;
            y = py;
        }
    }

    *button = buttons;
    *stickX = (signed char) x;
    *stickY = (signed char) y;
}

// The game's controller read (osContGetReadData), on a game thread.
void pc_input_host(unsigned short *button, signed char *stickX, signed char *stickY) {
    *button = sButton;
    *stickX = sStickX;
    *stickY = sStickY;
}
