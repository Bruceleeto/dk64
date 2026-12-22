#include "common.h"

// .data
extern s32 D_global_asm_80747D70;

typedef struct {
    u16 unk0; // Prop Type
    s16 unk2; // X Position
    s16 unk4; // Y Position
    s16 unk6; // Z Position
    s16 unk8; // Scale
    s16 unkA;
} Struct807F9430;

extern Struct807F9430 *D_global_asm_807F9430;
extern s16 D_global_asm_807F9434;

void modelEmittersInit(void) {
    s32 i, count;

    count = 0;
    for (i = 0; i < D_global_asm_80747D70; i++) {
        if (modelTypeIsEmitter(D_global_asm_807F6000[i].object_type) != 0) {
            count++;
        }
    }
    D_global_asm_807F9434 = count;
    if (count != 0) {
        D_global_asm_807F9430 = malloc(count * sizeof(Struct807F9430));
        count = 0;
        for (i = 0; i < D_global_asm_80747D70; i++) {
            if (modelTypeIsEmitter(D_global_asm_807F6000[i].object_type) != 0) {
                D_global_asm_807F9430[count].unk0 = D_global_asm_807F6000[i].object_type;
                D_global_asm_807F9430[count].unk2 = D_global_asm_807F6000[i].x_position;
                D_global_asm_807F9430[count].unk4 = D_global_asm_807F6000[i].y_position;
                D_global_asm_807F9430[count].unk6 = D_global_asm_807F6000[i].z_position;
                modelEmitterApplyOffset(count, D_global_asm_807F6000[i].object_type, D_global_asm_807F6000[i].y_rotation);
                D_global_asm_807F9430[count].unk8 = D_global_asm_807F6000[i].hitbox_scale * 100.0;
                D_global_asm_807F9430[count].unkA = D_global_asm_807F6000[i].unk88;
                count++;
            }
        }
    }
}

void modelEmitterApplyOffset(s32 arg0, s32 arg1, f32 angle) {
    f32 temp[2];
    f32 x, y, z;
    f32 sp2C[4][4];

    if (arg1 == 0x138) {
        guRotateF(sp2C, angle, 0.0f, 1.0f, 0.0f);
        guMtxXFMF(sp2C, 0.0f, 0.0f, -10.0f, &x, &y, &z);
        D_global_asm_807F9430[arg0].unk2 += x;
        D_global_asm_807F9430[arg0].unk6 += z;
    }
}

void modelEmitterSetPosition(s16 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    s32 i;

    for (i = 0; i < D_global_asm_807F9434; i++) {
        if (arg0 == D_global_asm_807F9430[i].unkA) {
            D_global_asm_807F9430[i].unk2 = arg1;
            D_global_asm_807F9430[i].unk4 = arg2;
            D_global_asm_807F9430[i].unk6 = arg3;
            modelEmitterApplyOffset(i, D_global_asm_807F9430[i].unk0, arg5);
            D_global_asm_807F9430[i].unk8 = arg4 * 100.0;
            return;
        }
    }
}

void modelEmitterDisable(s16 arg0) {
    s32 i;

    for (i = 0; i < D_global_asm_807F9434; i++) {
        if (arg0 == D_global_asm_807F9430[i].unkA) {
            D_global_asm_807F9430[i].unkA = -1;
        }
    }
}

s32 modelTypeIsEmitter(s16 arg0) {
    switch (arg0) {
        case 1: // Thin Flame? (2D)
        case 0x10: // Flame (2D)
        case 0x74: // Golden Banana
        case 0xF3: // Torch
        case 0x138: // Torch
        case 0x288: // Rareware GB
            return TRUE;
        default:
            return FALSE;
    }
}

void modelEmittersUpdate(void) {
    s32 i;
    f32 d;

    if (cc_number_of_players < 2) {
        for (i = 0; i < D_global_asm_807F9434; i++) {
            d = ((character_change_array->unk21C - D_global_asm_807F9430[i].unk2) * (character_change_array->unk21C - D_global_asm_807F9430[i].unk2)) + ((character_change_array->unk220 - D_global_asm_807F9430[i].unk4) * (character_change_array->unk220 - D_global_asm_807F9430[i].unk4)) + ((character_change_array->unk224 - D_global_asm_807F9430[i].unk6) * (character_change_array->unk224 - D_global_asm_807F9430[i].unk6));
            if (d < 90000.0) {
                if (D_global_asm_807F9430[i].unkA != -1) {
                    if (modelSlotIsAlphaVisible(D_global_asm_807F9430[i].unkA) != 0) {
                        switch (D_global_asm_807F9430[i].unk0) {
                            case 0x1:
                            case 0x10:
                            case 0xF3:
                            case 0x138:
                                modelEmitterSpawnJitterParticle(i);
                                break;
                            case 0x74:
                            case 0x288:
                                modelEmitterSpawnScaledParticle(i);
                                break;
                        }
                    }
                }
            }
        }
    }
}

void modelEmitterSpawnJitterParticle(s16 arg0) {
    if (((rand() % 10000) % 12) == 0) {
        effectSetDepth(1);
        effectSetFrameDelay(7);
        effectSetSpeed(((rand() % 10000) % 50) - 0x78);
        effectSetCallback(effectDriftXZUpdate);
        changeActorColor(0xFF, 0xC8, 0xC8, 0xC8);
        effectSetScale(0.2f, 0.1f);
        effectSetFlags(4);
        drawSpriteAtPosition(
            &D_global_asm_807213D0,
            0.0f,
            (D_global_asm_807F9430[arg0].unk2 + (((rand() % 10000) % 100) / 20.0)) - 2.5,
            D_global_asm_807F9430[arg0].unk4 + 4.0,
            (D_global_asm_807F9430[arg0].unk6 + (((rand() % 10000) % 100) / 20.0)) - 2.5
        );
    }
}

void modelEmitterSpawnScaledParticle(s16 arg0) {
    f32 sp34;

    if (((rand() % 10000) % 10) == 0) {
        sp34 = D_global_asm_807F9430[arg0].unk8 / 25.0;
        effectSetDepth(1);
        effectSetFrameDelay(2);
        effectSetFlags(4);
        drawSpriteAtPosition(
            &D_global_asm_80720A7C,
            0.4f,
            D_global_asm_807F9430[arg0].unk2 + (((((rand() % 10000) % 300) / 20.0) - 7.5) * sp34),
            D_global_asm_807F9430[arg0].unk4 + ((((rand() % 10000) % 600) / 20.0) * sp34),
            D_global_asm_807F9430[arg0].unk6 + (((((rand() % 10000) % 300) / 20.0) - 7.5) * sp34)
        );
    }
}
