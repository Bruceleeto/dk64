// controllerUpdate: C from the decomp_dk64 repo (its src/global/F600_controller_input.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_controllerUpdate
#include "common.h"
#include "proto/global/10130_demo_playback.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/131B0_rumble.h"
#include "proto/global/15050_heap.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F600_controller_input.h"

extern volatile u8 D_global_asm_807467C4;

extern s8 D_global_asm_80746834;
extern OSContStatus gControllerStatuses[4];
extern OSMesg gSiMesgBuffer[4];
extern OSMesgQueue D_global_asm_807ECCF0;
extern u8 D_global_asm_807ECD08;
extern u8 D_global_asm_807ECD09;
extern OSContPad D_global_asm_807ECD10[4];
extern OSContPad gPhysicalContPadBuffer[4];
extern u16 D_global_asm_807ECD40[4];
extern u16 newly_pressed_input[4];
extern u16 D_global_asm_807ECD50[4];
extern OSContPad D_global_asm_807ECD58;
extern u8 D_807ECD5E[2];
extern OSContPad D_global_asm_807ECD60;
extern u16 newly_pressed_input_copy;
extern s16 D_global_asm_807ECD68[4][16];
extern OSContPad *D_global_asm_807ECDE8;
extern OSContPad *D_global_asm_807ECDEC;
extern u16 D_global_asm_807ECDF0;
extern OSContPad *D_global_asm_807ECDF4;
extern u8 D_global_asm_807ECDF8;
extern u8 D_807ECDF9;
extern u8 D_807ECDFA;
extern u8 D_807ECDFB;
extern u8 gControllerActivePorts[4];
u8 controllerInit(void);
void controllerStartRead(void);
void controllerWaitRead(void);
void controllerSetActiveMask(u8 mask);
u8 controllerGetPort(s32 playerIndex);
void controllerCompactPads(OSContPad *pads);
u8 controllerGetActiveMask(void);
void controllerGetReadData(OSContPad *pad);


extern u8 is_autowalking;

extern u8 D_global_asm_8076A0B1;


void controllerUpdate(void) {
    OSContPad *pad;
    s32 sum;
    s32 buttons;
    u32 compact;
    u32 *p;
    u16 pressed;
    u16 *pressedOut;
    s32 padIdx;
    s32 k;
    u8 mask;
    u32 bit;
    u8 i;
    u32 *end;
    s32 curButtons;

    compact = gameIsInAdventureMode();
    D_global_asm_807ECD60.button = D_global_asm_807ECD58.button;
    D_global_asm_807ECD60.stick_x = D_global_asm_807ECD58.stick_x;
    D_global_asm_807ECD60.stick_y = D_global_asm_807ECD58.stick_y;
    D_global_asm_807ECD58.button = 0;
    D_global_asm_807ECD58.stick_x = 0;
    D_global_asm_807ECD58.stick_y = 0;
    if (D_global_asm_807ECD08 != 0 || D_global_asm_807467C4 != 0) {
        if (D_global_asm_807467C4 == 0 && D_global_asm_807ECD08 != 0) {
            D_global_asm_80746834 = 3;
            osRecvMesg(&D_global_asm_807ECCF0, NULL, OS_MESG_BLOCK);
            D_global_asm_80746834 = 0;
            rumbleUpdate();
        }
        switch (is_autowalking) {
        case INPUT_SOURCE_PAD:
            controllerFilterInput(D_global_asm_807ECDE8);
            controllerLatchPad(D_global_asm_807ECDE8);
            break;
        case INPUT_SOURCE_DEMO:
            controllerFilterInput(D_global_asm_807ECDF4);
            controllerLatchPad(D_global_asm_807ECDF4);
            demoPlaybackReadPad(D_global_asm_807ECDE8);
            for (i = 0; i < 4; i++) {
                if (D_global_asm_807ECD09 & (1 << i)) {
                    D_global_asm_807ECDE8[i].button |= D_global_asm_807ECDF4[i].button & 0x1000;
                }
            }
            break;
        case INPUT_SOURCE_WAYPOINT_PATH:
            controllerFilterInput(D_global_asm_807ECDF4);
            controllerLatchPad(D_global_asm_807ECDF4);
            playerStateWaypointAimUpdate(D_global_asm_807ECDE8, D_global_asm_807ECDF4);
            break;
        }
    }
    if (compact != 0) {
        controllerCompactPads(D_global_asm_807ECDE8);
    }
    sum = 0;
    newly_pressed_input_copy = BUTTONS_PRESSED(D_global_asm_807ECD58.button, D_global_asm_807ECD60.button);
    p = (u32 *)heapTickDeferredFrees;
    end = (u32 *)heapCodeEnd;
    while (p < end) {
        sum += *p;
        p++;
    }
    if (0 /* anti-tamper off: code moves */ && sum != 0x624C9A6C) {
        object_timer = 0;
    }
    padIdx = 0;
    for (i = 0; i < 4; i++) {
        if (compact != 0) {
            mask = D_global_asm_807ECDF8 & (1 << i);
        } else {
            mask = D_global_asm_807ECD09 & (1 << i);
            padIdx = i;
        }
        if (i == 0 && is_autowalking == INPUT_SOURCE_DEMO) {
            mask |= 1;
        }
        if (mask != 0) {
            pad = &D_global_asm_807ECD10[padIdx];
            pressedOut = &newly_pressed_input[padIdx];
            curButtons = pad->button;
            buttons = curButtons; pressed = BUTTONS_PRESSED(curButtons, D_global_asm_807ECD40[padIdx]); D_global_asm_807ECD40[padIdx] = pad->button; // LAYOUT: one line lets as1 put move a3,a2 after sh a2,0(t0) in the bnez delay slot
            if (is_autowalking == INPUT_SOURCE_PAD && (D_global_asm_8076A0B1 & 0x11)) {
                pad->button &= 0x1000;
                pad->stick_x = 0;
                pad->stick_y = 0;
                pressed = 0;
                buttons = pad->button;
            }
            *pressedOut = pressed;
            for (k = 0; k < 16; k++) {
                bit = 1 << k;
                if (buttons & bit) {
                    D_global_asm_807ECD68[padIdx][k]--;
                    if (D_global_asm_807ECD68[padIdx][k] <= 0) {
                        D_global_asm_807ECD50[padIdx] |= bit;
                        D_global_asm_807ECD68[padIdx][k] = 2;
                    } else if (D_global_asm_807ECD68[padIdx][k] == 11) {
                        D_global_asm_807ECD50[padIdx] |= bit;
                    } else {
                        D_global_asm_807ECD50[padIdx] &= ~bit;
                    }
                } else {
                    D_global_asm_807ECD50[padIdx] &= ~bit;
                    D_global_asm_807ECD68[padIdx][k] = 12;
                }
            }
            if (compact != 0) {
                padIdx++;
            }
        }
    }
    D_global_asm_807ECDEC = D_global_asm_807ECD10;
    D_global_asm_807ECDF0 = newly_pressed_input[0];
}
void controllerLatchPad(OSContPad *pad);

#endif
