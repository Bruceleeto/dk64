#include "common.h"

extern s16 D_global_asm_807F6248;
extern s16 D_global_asm_807F624C;

void effectWispWanderUpdate(Struct80717D84 *, s8 *);

void effectSpawnRandomParticleAtPoint(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    effectSetCallback(effectWispWanderUpdate);
    effectSetDuration(-1);
    effectSetDepth(1);
    effectSetStartDelay(arg3);
    drawSpriteAtPosition(D_global_asm_8074E880[RandClamp(1000) % 3], 1.8f, arg0, arg1, arg2);
}

void effectSpawnSinkingSpark(s16 arg0, s16 arg1, s16 arg2) {
    effectSetFrameDelay(2);
    effectSetCallback(effectSinkBySpeedUpdate);
    effectSetSpeed(-0x28);
    effectSetDepth(1);
    changeActorColor(0xFF, 0xFF, 0xFF, 0xC8);
    drawSpriteAtPosition(&D_global_asm_8071FFA0, 2.0f, arg0, arg1, arg2);
}

void bananaDeliveryDoorUnlockSequence(void) {
    switch (gCurrentActorPointer->control_state) {
        case 1:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    gCurrentActorPointer->y_velocity = 0.0f;
                    playActorAnimation(gCurrentActorPointer, 0x290);
                    gCurrentActorPointer->control_state_progress++;
                    break;
                case 2:
                    if (gCurrentActorPointer->y_position > -20.0f) {
                        gCurrentActorPointer->y_position -= gCurrentActorPointer->y_velocity;
                    }
                    gCurrentActorPointer->y_velocity = MIN(gCurrentActorPointer->y_velocity + 0.5, 8.0f);
                    break;
            }
            break;
        case 2:
            effectSpawnRandomParticleAtPoint(0x258, 0x64, 0x1E5, 0x64);
            effectSpawnRandomParticleAtPoint(0x258, 0x96, 0x1E5, 0x64);
            effectSpawnRandomParticleAtPoint(0x258, 0xC8, 0x1E5, 0x67);
            effectSpawnRandomParticleAtPoint(0x258, 0xFA, 0x1E5, 0x68);
            effectSpawnRandomParticleAtPoint(0x258, 0x12C, 0x1E5, 0x6C);
            effectSpawnRandomParticleAtPoint(0x258, 0x15E, 0x1E5, 0x6E);
            effectSpawnRandomParticleAtPoint(0x258, 0x190, 0x1E5, 0x73);
            effectSpawnRandomParticleAtPoint(0x258, 0x1C2, 0x1E5, 0x74);
            gCurrentActorPointer->control_state++;
            D_global_asm_807FDC90->unk2C = 0x46;
            break;
        case 3:
            if (D_global_asm_807FDC90->unk2C != 0) {
                D_global_asm_807FDC90->unk2C--;
            } else {
                gCurrentActorPointer->control_state = 0x40;
            }
            if (D_global_asm_807FDC90->unk2C < 0x28) {
                modelSlotOrFlags(4, 0x10);
                modelSlotOrFlags(6, 0x10);
                modelSlotClearFlags(5, 0x10);
                modelSlotClearFlags(7, 0x10);
                if (((D_global_asm_807FDC90->unk2C < 0x15) && (RandClamp(1000) < 0x12C)) || (gCurrentActorPointer->control_state == 0x40)) {
                    if (gCurrentActorPointer->control_state == 0x40) {
                        modelSlotOrFlags(5, 0x10);
                        modelSlotOrFlags(7, 0x10);
                        playSound(0x1D0, 0x58EF, 63.0f, 1.0f, 0, 0);
                        playSong(MUSIC_58_AWAITING_ENTERING_THE_BOSS, 1.0f);
                        effectSpawnSinkingSpark(0xBD, 0xAA, 0x2FB);
                        effectSpawnSinkingSpark(0x19A, 0xA6, 0x2F8);
                    }
                    actorSetTargetSlotByte(D_global_asm_807F6248, 0);
                    actorSetTargetSlotByte(D_global_asm_807F624C, 0);
                    lightSetColor(0.15f, 0.15f, 0.15f, 0);
                    return;
                }
                if (D_global_asm_807FDC90->unk2C >= 0x15) {
                    actorSetTargetSlotByte(D_global_asm_807F6248, 9);
                    actorSetTargetSlotByte(D_global_asm_807F624C, 9);
                    lightSetColor(0.20f, 0.20f, 0.20f, 0);
                    return;
                }
                actorSetTargetSlotByte(D_global_asm_807F6248, 8);
                actorSetTargetSlotByte(D_global_asm_807F624C, 8);
                lightSetColor(0.30f, 0.30f, 0.30f, 0);
            }
    }
}

void bananaDeliveryDoorLockUpdate(void) {
    f32 scale;
    s16 i;

    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        scale = (D_global_asm_807FDC9C->unkF / 255.0) * 0.75;
        gCurrentActorPointer->animation_state->scale_x = scale;
        gCurrentActorPointer->animation_state->scale_y = scale;
        gCurrentActorPointer->animation_state->scale_z = scale;
        if (mapHasCollectedSufficientItems()) {
            gCurrentActorPointer->control_state = 0x40;
        } else {
            gCurrentActorPointer->draw_distance = 1000;
            gCurrentActorPointer->unk130 = 0x3C;
            gCurrentActorPointer->unk131 = 0x3C;
            controllerAnimSetStateIfChanged(gCurrentActorPointer, 0x482, 0, 0);
        }
        modelSlotOrFlags(5, 0x10);
        modelSlotOrFlags(7, 0x10);
    }
    for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
        if (D_global_asm_807FBB70.unk258[i] == 3) {
            gCurrentActorPointer->control_state = D_global_asm_807FBB70.unk278[i]->unk2;
            gCurrentActorPointer->control_state_progress = 0;
        }
    }
    bananaDeliveryDoorUnlockSequence();
    renderActor(gCurrentActorPointer, 0);
}
