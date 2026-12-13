#include "common.h"

typedef struct {
    u8 unk0[0x2C - 0x0];
    s16 unk2C;
} AAD_global_asm_806B76B0;

typedef struct {
    f32 unk0;
    f32 unk4;
} A178_806B76B0;

typedef struct GlobalASMStruct90 {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} GlobalASMStruct90;

extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;

void actorUpdateBurstProjectileEmitter(void);

// A draw callback: its caller uses the Gfx* it returns (MIPS left it in v0).
#ifdef TARGET_PC
Gfx *actorCursorDrawSprite(Gfx *dl, Actor *arg1) {
#else
void actorCursorDrawSprite(Gfx *dl, Actor *arg1) {
#endif
    A178_806B76B0 *a178;
    AAD_global_asm_806B76B0 *aaD;

    aaD = arg1->additional_actor_data;
    a178 = arg1->unk178;
    gDPPipeSync(dl++);
    if (arg1->control_state == 0x11) {
        gDPSetPrimColor(dl++, 0, 0, 0xC8, 0x00, 0x00, 0xFF);
    } else if (aaD->unk2C != 0) {
        gDPSetPrimColor(dl++, 0, 0, 0x00, 0xC8, 0x00, 0xFF);
    } else {
        gDPSetPrimColor(dl++, 0, 0, 0xDC, 0xB4, 0x00, 0xFF);
    }
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gSPDisplayList(dl++, &D_1000118);
    gSPMatrix(dl++, &D_2000080, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);

#ifdef TARGET_PC
    return
#endif
    displayImage(dl, 0x38, 3, 1, 0x40, 0x40, a178->unk0, a178->unk4, 0.5f, 0.5f, 0x2D, 0.0f);
}

// Displaylist stuff
Gfx *actorCursorDrawBurst(Gfx *dl, Actor *arg1) {
    f32 temp_f0;
    f32 temp_f24;
    f32 var_f12;
    s16 temp_s3;
    s16 var_s1;
    f32 temp_fa1;
    A178_806B76B0 *temp_s2;
    AAD_global_asm_806B76B0 *aaD;
    
    aaD = arg1->additional_actor_data;
    var_f12 = (aaD->unk2C) / 20.0f;
    temp_s2 = arg1->unk178;
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0, 200, 0, 255);
    temp_f0 = ((var_f12 * 7.5) + 0.5);
    dl = displayImage(dl, 0x38, 3, 1, 0x40, 0x40, temp_s2->unk0, temp_s2->unk4, temp_f0, temp_f0, ((90.0f * var_f12) + 45.0f), 0.0f);
    temp_s3 = 2048.0f * var_f12;
    for (var_s1 = 0; var_s1 < 5; var_s1++) {
        temp_fa1 = temp_s2->unk0 + ((0.0f - temp_s2->unk0) * var_f12);
        temp_f24 = temp_s2->unk4 + ((240.0f - temp_s2->unk4) * var_f12);
        gDPSetPrimColor(dl++, 0, 0, 0, 200, 0, ((u32) (((-255.0f) * var_f12) + 255.0f)));
        dl = displayImage(dl, 0x42, 3, 1, 0x40, 0x40, temp_fa1, 0x78, 0.5f, 4.0f, 0, 0.0f);
        dl = displayImage(dl, 0x42, 3, 1, 0x40, 0x40, 0xA0, temp_f24, 0.5f, 5.0f, 0x5A, 0.0f);
        var_f12 += 0.1 * mathSinF(temp_s3);
        var_f12 = MIN(1.0, var_f12);
    }

    return dl;
}

void actorCursorFireProjectile(s32 arg0) {
    s32 phi_v1;

    if ((current_map != MAP_CAVES_SHACK_CHUNKY) && (current_map != MAP_CAVES_IGLOO_DIDDY)) {
        phi_v1 = 30;
    } else {
        phi_v1 = 99;
    }
    projectileSetTargetCoords(D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->y_position + 100.0f, D_global_asm_807FDC94->z_position);
    projectileAimAndSpawn(phi_v1, 1, 0.5f, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->y_position, D_global_asm_807FDC94->z_position, 285.0f, gCurrentActorPointer);
}

void actorCursorSteer(GlobalASMStruct90 *arg0, f32 arg1, f32 arg2) {
    f32 var_f2;

    if (arg1 < arg0->unk0) {
        arg0->unk8 -= 0.6;
        if (arg0->unk8 < -5.0f) {
            arg0->unk8 = -5.0f;
        }
    } else if (arg0->unk0 < arg1) {
        arg0->unk8 += 0.6;
        if (arg0->unk8 > 5.0f) {
            arg0->unk8 = 5.0f;
        }
    }
    if (arg2 < arg0->unk4) {
        arg0->unkC -= 0.6;
        if (arg0->unkC < -5.0f) {
            arg0->unkC = -5.0f;
        }
    } else if (arg0->unk4 < arg2) {
        arg0->unkC += 0.6;
        if (arg0->unkC > 5.0f) {
            arg0->unkC = 5.0f;
        }
    }
    var_f2 = MAX(arg0->unk0 + arg0->unk8, 0.0f);
    if (var_f2 < D_global_asm_80744490) {
        var_f2 = MAX(arg0->unk0 + arg0->unk8, 0.0f);
        arg0->unk0 = var_f2;
    } else {
        arg0->unk0 = D_global_asm_80744490;
    }
    var_f2 = MAX(arg0->unk4 + arg0->unkC, 0.0f);
    if (var_f2 < D_global_asm_80744494) {
        var_f2 = MAX(arg0->unk4 + arg0->unkC, 0.0f);
        arg0->unk4 = var_f2;
    } else {
        arg0->unk4 = D_global_asm_80744494;
    }
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    f32 unk18;
} Actor178_806B7EA0;
extern s32 D_global_asm_807FBB68;
void hudSpawnCountdownTimer(s16 arg0, s16 arg1, u8 arg2);
void actorCursorSteer(GlobalASMStruct90 *arg0, f32 arg1, f32 arg2);

void actorUpdateLockOnCursor(void) {
    Actor178_806B7EA0 *a178;
    f32 sp40;
    f32 sp3C;

    a178 = gCurrentActorPointer->unk178;
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        D_global_asm_807FDC98->properties_bitfield |= 0x60;
        D_global_asm_807FBB64 |= 2;
        hudSpawnCountdownTimer(0xDC, 0x2A, SPAWNER_UNKA_S16(D_global_asm_807FDC9C) != 0 ? SPAWNER_UNKA_S16(D_global_asm_807FDC9C) : 0xA);
        D_global_asm_807FDC90->unk2E = SPAWNER_UNKA_S16(D_global_asm_807FDC9C) != 0 ? 0xF : 0x78;
        a178->unk18 = SPAWNER_UNKA_S16(D_global_asm_807FDC9C) != 0 ? SPAWNER_UNKA_S16(D_global_asm_807FDC9C) : 10.0f;
    }

    if (D_global_asm_807FDC90->unk2E != 0) {
        if (!camIsCutsceneActive()) {
            D_global_asm_807FDC90->unk2E--;
        }
        if (D_global_asm_807FDC90->unk2E != 0) {
            return;
        }
        gCurrentActorPointer->control_state = 0x23;
        gCurrentActorPointer->control_state_progress = 0;
        playSound(0x1A2, 0x7FFF, 63.0f, 1.0f, 0, 0);
        hudCountdownTimerStart(gCurrentActorPointer->unk11C);
        D_global_asm_807FBB68 |= 1;
        D_global_asm_807FBB64 |= 2;
    }
    if ((gCurrentActorPointer->unk11C->control_state == 5) && (gCurrentActorPointer->control_state != 0x11)) {
        if (D_global_asm_807FDC94->unkFC != 0) {
            D_global_asm_807FDC94->y_rotation = mathAngleArcMidpoint(D_global_asm_807FDC94->unkF4, D_global_asm_807FDC94->unkF6);
        }
        playCutscene(NULL, 6, 5);
        gCurrentActorPointer->control_state = 0x11;
        gCurrentActorPointer->control_state_progress = 0;
        a178->unk10 = D_global_asm_807FDC94->x_position;
        a178->unk12 = D_global_asm_807FDC94->y_position + D_global_asm_807FDC94->unk15E;
        a178->unk14 = D_global_asm_807FDC94->z_position;
        D_global_asm_807FDC90->unk2C = 0x14;
    }
    gCurrentActorPointer->unk6E[0]++;
    if (a178->unk18 < gCurrentActorPointer->unk6E[0]) {
        playSound(0x15B, 0x7FFF, 63.0f, 1.0f, 0, 0x80);
        gCurrentActorPointer->unk6E[0] = 0;
        if (a178->unk18 > 2.0f) {
            a178->unk18 -= 0.18;
        }
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x23:
            if (!camIsFollowingActive()) {
                camProjectToScreen(D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->y_position + D_global_asm_807FDC94->unk15E, D_global_asm_807FDC94->z_position, &sp40, &sp3C, 0, 1.0f, 0);
                actorCursorSteer((GlobalASMStruct90 *)a178, sp40, sp3C);
            }
            break;
        case 0x11:
            if (!camIsFollowingActive()) {
                addActorToTextOverlayRenderArray(actorCursorDrawBurst, gCurrentActorPointer, 3);
            }
            if (D_global_asm_807FDC90->unk2C != 0) {
                D_global_asm_807FDC90->unk2C--;
                if (D_global_asm_807FDC90->unk2C == 5) {
                    playSound(0x175, 0x7FFF, 63.0f, 1.0f, 0, 0);
                }
            } else {
                actorCursorFireProjectile((s32)a178);
                D_global_asm_807FDC90->unk2E = 0x64;
                a178->unk18 = SPAWNER_UNKA_S16(D_global_asm_807FDC9C) != 0 ? SPAWNER_UNKA_S16(D_global_asm_807FDC9C) : 10.0f;
            }
            camProjectToScreen(a178->unk10, a178->unk12, a178->unk14, (f32 *)a178, (f32 *)&a178->unk4, 0, 1.0f, 0);
            break;
    }
    if (!camIsFollowingActive()) {
        addActorToTextOverlayRenderArray(actorCursorDrawSprite, gCurrentActorPointer, 3);
    }
}

void actorUpdatePeriodicParticleEmitter(void) {
    u8 temp;
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        D_global_asm_807FDC90->unk30 = D_global_asm_807FDC9C->unkA_u8[1];
        actorSetCollisionRadius(gCurrentActorPointer, 300.0f);
        actorAppendModelNode(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 280.0f, -1);
        actorAppendModelSubNode(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
    }
    if (D_global_asm_807FDC90->unk30 <= 0.001) {
        D_global_asm_807FDC90->unk2C = D_global_asm_807FDC9C->unkA_u8[0];
        D_global_asm_807FDC90->unk30 = D_global_asm_807FDC9C->unkA_u8[1];
        actorSetNodeFlag(gCurrentActorPointer, 1);
        playSoundAtActorPosition(gCurrentActorPointer, 0x182, 0xFF, 0x7F, 0x1E);
    }
    D_global_asm_807FDC90->unk30 -= 1.0;
    if ((D_global_asm_807FDC90->unk2C != 0) && ((object_timer % 5U) == 0)) {
        effectSetDuration(3);
        effectSetDepth(1);
        effectSetSpeed(-0x1C2);
        effectSetCallback(effectSinkBySpeedUpdate);
        drawSpriteAtPosition(&D_global_asm_807201D4, 1.2f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 7.0, gCurrentActorPointer->z_position);
    }
    if (D_global_asm_807FDC90->unk2C != 0) {
        createLight(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 7.0, gCurrentActorPointer->z_position, 0.0f, 0.0f, 0.0f, 200.0f, 0, 0xFF, 0xC8, 0);
        D_global_asm_807FDC90->unk2C -= 1;
        if (D_global_asm_807FDC90->unk2C == 0) {
            actorClearNodeFlag(gCurrentActorPointer, 1);
        }
    }
}

void actorUpdateAimedProjectileEmitter(void) {
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        D_global_asm_807FDC90->unk2E = D_global_asm_807FDC98->init.unkB;
    }
    if (D_global_asm_807FDC90->unk2E == 0) {
        D_global_asm_807FDC90->unk2C = D_global_asm_807FDC98->init.cs_model;
        D_global_asm_807FDC90->unk2E = D_global_asm_807FDC98->init.unkB;
        playSoundAtActorPosition(gCurrentActorPointer, 0x182, 0xFF, 0x7F, 0x1E);
    }
    D_global_asm_807FDC90->unk2E--;
    if ((D_global_asm_807FDC90->unk2C != 0) && ((object_timer % 5U) == 0)) {
        projectileSetTargetCoords(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
        projectileAimAndSpawn(0x51, 1, 0.3f, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->y_position, D_global_asm_807FDC94->z_position, 80.0f, gCurrentActorPointer);
    }
    if (D_global_asm_807FDC90->unk2C != 0) {
        createLight(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0.0f, 0.0f, 0.0f, 200.0f, 0, 0xFF, 0xC8, 0);
        D_global_asm_807FDC90->unk2C -= 1;
    }
}

void actorUpdateCannonballBurstEmitter(void) {
    actorUpdateBurstProjectileEmitter();
}

void actorUpdateFlameBurstEmitter(void) {
    actorUpdateBurstProjectileEmitter();
}

void actorUpdateBurstProjectileEmitter(void) {
    Actor178 *temp_v1;
    Actor178 *sp3C;
    s16 sp36;
    Actor17C *temp_s0;

    temp_v1 = gCurrentActorPointer->unk178;
    temp_s0 = gCurrentActorPointer->unk17C;
    sp3C = temp_v1;
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        D_global_asm_807FDC90->unk30 = D_global_asm_807FDC9C->unkA_u8[1];
        temp_v1->unk0 = D_global_asm_807FDC9C->unkD;
    }
    if (temp_v1->unk0 != 0) {
        temp_v1->unk0--;
        return;
    }
    if (D_global_asm_807FDC90->unk30 <= 0.001) {
        D_global_asm_807FDC90->unk2C = D_global_asm_807FDC9C->unkA_u8[0];
        D_global_asm_807FDC90->unk30 = D_global_asm_807FDC9C->unkA_u8[1];
        temp_s0->unk0_s16[0] = 0;
        playSoundAtActorPosition(gCurrentActorPointer, 0x17, 0xFF, 0x7F, 0x19);
    }
    D_global_asm_807FDC90->unk30 -= 1.0;
    if ((D_global_asm_807FDC90->unk2C != 0) && (temp_s0->unk0_s16[0] == 0)) {
        projectileSetTargetCoords(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
        switch (gCurrentActorPointer->unk58) {
            case ACTOR_CANNON_SEASICK_0:
                sp36 = 0x37;
                break;
            case ACTOR_FIREBALL_SPAWNER:
                sp36 = 0x1E;
                break;
        }
        projectileSpawnNodeEntry(sp36, 0, 0.6f, gCurrentActorPointer->y_rotation, D_global_asm_807FDC9C->unkC * 0xA, 0.0f, 0);
        D_global_asm_807FDC90->unk2C -= 1;
        temp_s0->unk0_s16[0] = D_global_asm_807FDC9C->unkF;
    }
    if (temp_s0->unk0_s16[0] != 0) {
        temp_s0->unk0_s16[0]--;
    }
}
