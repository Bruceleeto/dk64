// Controller 1 from the first Dreamcast controller (maple), polled on the main thread once per VI
// (linux/main.c frame()). Replaces linux/input.c. No N64 headers here: only pc.h's prototypes must match.
//
// The pad has no C buttons, so the d-pad stands in for them (DK64 barely uses the N64 d-pad):
//   stick -> stick, A -> A (jump), X -> B (attack), B -> C-down, Y -> C-left,
//   L trigger -> Z, R trigger -> R, Start -> Start, d-pad -> C buttons.
// Controllers with more inputs (twin sticks, arcade sticks): Z -> L, C -> C-up, D -> C-right,
// second d-pad -> N64 d-pad, second stick -> C buttons.
#include <kos.h>
#include "profile.h"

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

// A real N64 stick reaches about 80.
#define STICK_MAX 80
// Dreamcast axes run -128..127; triggers 0..255.
#define STICK_DEADZONE 12
#define TRIGGER_THRESHOLD 64
#define STICK2_THRESHOLD 64

typedef struct {
    uint32_t dc;
    unsigned short button;
} PadBinding;

static const PadBinding sPadButtons[] = {
    { CONT_A, BTN_A },
    { CONT_X, BTN_B },
    { CONT_B, BTN_CDOWN },
    { CONT_Y, BTN_CLEFT },
    { CONT_START, BTN_START },
    { CONT_DPAD_UP, BTN_CUP },
    { CONT_DPAD_DOWN, BTN_CDOWN },
    { CONT_DPAD_LEFT, BTN_CLEFT },
    { CONT_DPAD_RIGHT, BTN_CRIGHT },
    { CONT_Z, BTN_L },
    { CONT_C, BTN_CUP },
    { CONT_D, BTN_CRIGHT },
    { CONT_DPAD2_UP, BTN_UP },
    { CONT_DPAD2_DOWN, BTN_DOWN },
    { CONT_DPAD2_LEFT, BTN_LEFT },
    { CONT_DPAD2_RIGHT, BTN_RIGHT },
};

#define COUNT(a) ((int) (sizeof(a) / sizeof((a)[0])))

// What the controls were at the last poll: game threads read it (pc_input_host), main() writes it.
static unsigned short sButton;
static signed char sStickX, sStickY;

// Dreamcast axis to an N64 stick value, with a deadzone.
static int stick_axis(int v) {
    if (v > -STICK_DEADZONE && v < STICK_DEADZONE) {
        return 0;
    }
    v = v * STICK_MAX / 127;
    return v > STICK_MAX ? STICK_MAX : v < -STICK_MAX ? -STICK_MAX : v;
}

void pc_input_poll(void) {
    maple_device_t *dev = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);
    cont_state_t *st;
    unsigned short buttons = 0;
    int i;

    sButton = 0;
    sStickX = 0;
    sStickY = 0;
    if (dev == NULL || (st = (cont_state_t *) maple_dev_status(dev)) == NULL) {
        return;
    }
    // both triggers and Y: the profiler's (the game doesn't see them)
    if (profOverlayPad(st->ltrig, st->rtrig, (st->buttons & CONT_Y) != 0)) {
        return;
    }
    for (i = 0; i < COUNT(sPadButtons); i++) {
        if (st->buttons & sPadButtons[i].dc) {
            buttons |= sPadButtons[i].button;
        }
    }
    if (st->ltrig > TRIGGER_THRESHOLD) {
        buttons |= BTN_Z;
    }
    if (st->rtrig > TRIGGER_THRESHOLD) {
        buttons |= BTN_R;
    }
    if (st->joy2x < -STICK2_THRESHOLD) {
        buttons |= BTN_CLEFT;
    }
    if (st->joy2x > STICK2_THRESHOLD) {
        buttons |= BTN_CRIGHT;
    }
    if (st->joy2y < -STICK2_THRESHOLD) {
        buttons |= BTN_CUP;
    }
    if (st->joy2y > STICK2_THRESHOLD) {
        buttons |= BTN_CDOWN;
    }
    sButton = buttons;
    sStickX = (signed char) stick_axis(st->joyx);
    sStickY = (signed char) -stick_axis(st->joyy); // Dreamcast y is down, N64 y is up
}

// The game's controller read (osContGetReadData), on a game thread.
void pc_input_host(unsigned short *button, signed char *stickX, signed char *stickY) {
    *button = sButton;
    *stickX = sStickX;
    *stickY = sStickY;
}
