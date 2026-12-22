#include "common.h"
void behaviourPickRandomTargetY(void);
void enemyAggroStateUpdate(s32 aggroDist, s32 returnScriptId, s32 chaseScriptId);

extern s16 D_global_asm_80750340;

extern u8 D_global_asm_807FBD70;

void actorSetPitchVelocity(s16 arg0, f32 arg1, f32 arg2, f32 arg3, u16 arg4);

void behaviourSwimLungeUpdate(void) {
    u8 var_a2;
    f32 var_f0;

    initializeCharacterSpawnerActor();
    if (((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0)) && (gCurrentActorPointer->control_state != 0x37)) {
        behaviourCalculateDamageForce(D_global_asm_807FBB70.unk1FC, 0x2E1);
        D_global_asm_807FDC98->properties_bitfield |= 8;
    }
    effectSpawnSparks(0x1F, 0);
    switch (gCurrentActorPointer->control_state) {
        case 0x27:
            var_a2 = FALSE;
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    playActorAnimation(gCurrentActorPointer, 0x2E0);
                    var_a2 = FALSE;
                    gCurrentActorPointer->control_state_progress = 1;
                    break;
                case 2:
                    var_a2 = TRUE;
                    gCurrentActorPointer->unkB8 = 150.0f;
                    gCurrentActorPointer->unk132 = 2;
                    break;
                case 3:
                    gCurrentActorPointer->unk132 = 1;
                    var_a2 = TRUE;
                    break;
                case 4:
                    actorSetDefaultState(0x2DE);
                    var_a2 = FALSE;
                    break;
            }
            if (var_a2) {
                actorSetPitchVelocity(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 100.0f, 0x2240);
            }
            break;
        case 0x1:
            gCurrentActorPointer->x_rotation += (800.0f * mathSinF(D_global_asm_807FDC90->unk18 * 0xA));
            if (RandChance(0.02)) {
                behaviourPickRandomTargetY();
            }
            actorPitchEaseTowardPoint(gCurrentActorPointer->control_state, 0, D_global_asm_807FDC94->x_position, D_global_asm_807FDC90->unkC, D_global_asm_807FDC94->z_position, 0x1E, 3.3f, 100.0f, 0x2040);
            break;
        case 0x10:
        case 0x23:
            gCurrentActorPointer->x_rotation += (800.0f * mathSinF(D_global_asm_807FDC90->unk18 * 0xF));
            var_f0 = MIN(gCurrentActorPointer->unkAC - gCurrentActorPointer->unk15E, D_global_asm_807FDC94->y_position);
            actorPitchEaseTowardPoint(gCurrentActorPointer->control_state, 0, D_global_asm_807FDC94->x_position, var_f0, D_global_asm_807FDC94->z_position, 0x1E, 3.3f, 100.0f, 0x2040);
            if (D_global_asm_807FBD70 == 2) {
                gCurrentActorPointer->control_state = 0x27;
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        case 0x2:
        case 0x3:
        case 0x7:
        case 0x35:
            var_f0 = MIN(D_global_asm_807FDC90->unkC, gCurrentActorPointer->unkAC - gCurrentActorPointer->unk15E);
            actorPitchEaseTowardPoint(gCurrentActorPointer->control_state, 0, D_global_asm_807FDC90->unkA, var_f0, D_global_asm_807FDC90->unkE, 0x1E, 3.3f, 100.0f, 0x2040);
            break;
        case 0x37:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    gCurrentActorPointer->x_rotation = mathAngleEaseToward(gCurrentActorPointer->x_rotation, 0, 7.0f);
                    break;
                case 1:
                    behaviourFadeOutWithinZone(0x14);
                    break;
                case 2:
                    gCurrentActorPointer->control_state = 0x40;
                    break;
            }
            break;
        default:
            behaviourUpdateContactAndState(0x2DE);
            break;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x31:
        case 0x37:
        case 0x40:
            break;
        case 0x2:
        case 0x3:
            patrolPathStep(gCurrentActorPointer->control_state, 1);
            // fallthrough
        default:
            enemyAggroStateUpdate(0x6400, 0x2DE, 0x2DE);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void actorEmptyStub(void) {

}

void behaviourSwimShooterUpdate(void) {
    f32 var_f2;

    initializeCharacterSpawnerActor();
    effectSpawnSparks(0x1F, 2);
    if (((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0)) && (gCurrentActorPointer->control_state != 0x37)) {
        D_global_asm_807FDC98->properties_bitfield |= 8;
        behaviourCalculateDamageForce(D_global_asm_807FBB70.unk1FC, 0x2E7);
    } else if (D_global_asm_807FBB70.unk200 == 4) {
        behaviourSpawnExplosionAndSound(0x2E5, 0x31, D_global_asm_807FBB70.unk1FC);
        gCurrentActorPointer->unkB8 = 0.0f;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x31:
            effectSpawnSparks(0x1F, 2);
            if ((gCurrentActorPointer->control_state_progress != 0) || (gCurrentActorPointer->animation_state->unk0->unk24 == 0.0f)) {
                D_global_asm_807FBB70.unk1FC += 0;  // Fix regalloc. This statement has no effect.
                actorSetDefaultState(0x2E2);
            }
            break;
        case 0x27:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    playActorAnimation(gCurrentActorPointer, 0x2E6);
                    gCurrentActorPointer->control_state_progress = 1;
                    break;
                case 2:
                    gCurrentActorPointer->unk132 = 2;
                    break;
                case 3:
                    gCurrentActorPointer->unk132 = 1;
                    break;
                case 4:
                    actorSetDefaultState(0x2E2);
                    break;
            }
            break;
        case 0x25:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    playActorAnimation(gCurrentActorPointer, 0x2E4);
                    gCurrentActorPointer->control_state_progress = 1;
                    break;
                case 2:
                    projectileGetTargetCoords(gCurrentActorPointer, 1);
                    projectileSpawnNodeEntry(0x112, 0, 0.3f, gCurrentActorPointer->y_rotation, 300.0f, mathSinF(gCurrentActorPointer->z_rotation) * 300.0f, gCurrentActorPointer);
                    effectSpawnSparks(1, 1);
                    break;
                case 3:
                    actorSetDefaultState(0x2E2);
                    break;
            }
            break;
        case 0x1:
            actorEmptyStub();
            gCurrentActorPointer->x_rotation += (800.0f * mathSinF(D_global_asm_807FDC90->unk18 * 0xA));
            if (RandChance(0.02)) {
                behaviourPickRandomTargetY();
            }
            actorPitchEaseTowardPoint(gCurrentActorPointer->control_state, 0, D_global_asm_807FDC94->x_position, D_global_asm_807FDC90->unkC, D_global_asm_807FDC94->z_position, 0x1E, 3.3f, 100.0f, 0x2040);
            break;
        case 0x10:
        case 0x23:
            actorEmptyStub();
            var_f2 = MIN(gCurrentActorPointer->unkAC - gCurrentActorPointer->unk15E, D_global_asm_807FDC94->y_position);
            actorPitchEaseTowardPoint(gCurrentActorPointer->control_state, 0, D_global_asm_807FDC94->x_position, var_f2, D_global_asm_807FDC94->z_position, 0x1E, 3.3f, 100.0f, 0x2040);
            if (D_global_asm_807FBD70 == 2) {
                gCurrentActorPointer->control_state = 0x27;
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        case 0x2:
        case 0x3:
            gCurrentActorPointer->unk132 = 2;
            // fallthrough
        case 0x7:
        case 0x35:
            actorEmptyStub();
            var_f2 = MIN(D_global_asm_807FDC90->unkC, gCurrentActorPointer->unkAC - gCurrentActorPointer->unk15E);
            actorPitchEaseTowardPoint(gCurrentActorPointer->control_state, 0, D_global_asm_807FDC90->unkA, var_f2, D_global_asm_807FDC90->unkE, 0x1E, 3.3f, 100.0f, 0x2040);
            break;
        case 0x37:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    gCurrentActorPointer->x_rotation = mathAngleEaseToward(gCurrentActorPointer->x_rotation, 0, 7.0f);
                    break;
                case 1:
                    behaviourFadeOutWithinZone(0x14);
                    break;
                case 2:
                    gCurrentActorPointer->control_state = 0x40;
                    break;
            }
            break;
        default:
            behaviourUpdateContactAndState(0x2E2);
            break;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x31:
        case 0x37:
        case 0x40:
            break;
        case 0x2:
        case 0x3:
            patrolPathStep(gCurrentActorPointer->control_state, 1);
            break;
        default:
            enemyAggroStateUpdate(0x6400, 0x2E2, 0x2E2);
            break;
    }
    currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->unk28);
    renderActor(gCurrentActorPointer, 0);
}

// Giant Clam
void behaviourTimedScriptCycleUpdate(void) {
    f32 dx, dy, dz;
    s32 temp;

    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk64 |= 0x24;
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        D_global_asm_807FDC90->unk2C = 0x5A;
        gCurrentActorPointer->control_state = 0;
        gCurrentActorPointer->control_state_progress = 0;
        actorUpdatePrevContactFlags(gCurrentActorPointer);
        actorClearNodeFlag(gCurrentActorPointer, 1);
    }
    dx = gCurrentActorPointer->x_position - D_global_asm_807FDC94->x_position;
    dy = gCurrentActorPointer->y_position - D_global_asm_807FDC94->y_position;
    dz = gCurrentActorPointer->z_position - D_global_asm_807FDC94->z_position;
    if (SQ(300.0f) < (SQ(dx) + SQ(dy) + SQ(dz))) {
        gCurrentActorPointer->object_properties_bitfield |= 0x80000000;
    } else {
        gCurrentActorPointer->object_properties_bitfield &= ~0x80000000;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0:
            if (D_global_asm_807FDC90->unk2C) {
                D_global_asm_807FDC90->unk2C--;
            } else {
                playActorAnimation(gCurrentActorPointer, 0x35D);
                scriptSetActorRampTarget(gCurrentActorPointer, 0.5f, 0.0f);
                gCurrentActorPointer->control_state = 1;
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        case 1:
            if (gCurrentActorPointer->control_state_progress) {
                gCurrentActorPointer->control_state = 2;
                gCurrentActorPointer->control_state_progress = 0;
                D_global_asm_807FDC90->unk2C = 0x5A;
            }
            break;
        case 2:
            temp = 2;
            if (D_global_asm_807FDC90->unk2C) {
                D_global_asm_807FDC90->unk2C--;
            } else {
                gCurrentActorPointer->unk132 = temp;
                scriptSetActorRampTarget(gCurrentActorPointer, 0.5f, 0.0f);
                gCurrentActorPointer->control_state = 3;
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        case 3:
            temp = 1;
            if (gCurrentActorPointer->control_state_progress) {
                gCurrentActorPointer->unk132 = temp;
                gCurrentActorPointer->control_state = 0;
                gCurrentActorPointer->control_state_progress = 0;
                D_global_asm_807FDC90->unk2C = 0x5A;
            }
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

extern s32 D_global_asm_8071ABDC;

void actorSwellBurstUpdate(void) {
    f32 var_f12;
    f32 scale;
    f32 sp54;
    f32 dy;
    s16 i;

    scale = gCurrentActorPointer->animation_state->scale_y * 800.0f;
    sp54 = 1.1f;
    if (current_map == MAP_CASTLE_KING_KUT_OUT) {
        if (!(gPlayerPointer->unk6A & 4)) {
            scale = 0.0f;
            sp54 = 0.4f;
        } else {
            scale = scale * 0.75;
            sp54 = 0.7f;
        }
    }
    scale *= scale;
    initializeCharacterSpawnerActor();
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        gCurrentActorPointer->unk64 |= 4;
        actorUpdatePrevContactFlags(gCurrentActorPointer);
    }
    if (((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0)) && (gCurrentActorPointer->control_state != 0x27)) {
        gCurrentActorPointer->control_state = 0x27;
        gCurrentActorPointer->control_state_progress = 0;
    } else if (gCurrentActorPointer->control_state != 0x27) {
        if ((SQ(D_global_asm_807FDC94->x_position - gCurrentActorPointer->x_position) + SQ(D_global_asm_807FDC94->y_position - gCurrentActorPointer->y_position) + SQ(D_global_asm_807FDC94->z_position - gCurrentActorPointer->z_position)) < scale) {
            gCurrentActorPointer->control_state = 0x27;
            gCurrentActorPointer->control_state_progress = 0;
        }
    }
    effectSpawnSparks(0x1F, 0);
    switch (gCurrentActorPointer->control_state) {
        case 4:
            actorMoveWithinZone(0, 0.0f, 0.0f, 2, 0.0f);
            if (gCurrentActorPointer->y_position < gCurrentActorPointer->unkAC) {
                gCurrentActorPointer->y_position = gCurrentActorPointer->unkAC;
                gCurrentActorPointer->y_velocity = gCurrentActorPointer->y_acceleration;
            }
            // fallthrough
        case 0:
            actorTurnTowardActorYaw(0xA, D_global_asm_807FDC94);
            break;
        case 0x27:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    playSoundAtActorPosition(gCurrentActorPointer, 0x1C2, 0xFF, 0x7F, 0);
                    D_global_asm_807FDC90->unk30 = 2.0 * gCurrentActorPointer->animation_state->scale_y;
                    gCurrentActorPointer->control_state_progress++;
                case 1:
                    if (gCurrentActorPointer->animation_state->scale_y < D_global_asm_807FDC90->unk30) {
                        actorSetUniformScale(gCurrentActorPointer, gCurrentActorPointer->animation_state->scale_y * 1.01);
                    } else {
                        for (i = 0; i < 0xC; i++) {
                            effectSetDepth(1);
                            effectSetDuration(2);
                            effectSetSpeed(i + 0x0B020000);
                            effectSetCallback(effectRadialSprayUpdate);
                            effectSetFrameDelay(1);
                            drawSpriteAtPosition(&D_global_asm_8072073C, 2.0 * gCurrentActorPointer->animation_state->scale_y, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
                        }
                        playSoundAtActorPosition(gCurrentActorPointer, 0x3D, 0xFF, 0x7F, 0);
                        playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x35C, 0xFF, 0x7F, 0, 0x32, 0.3f, 0);
                        tagBarrelSpawnActorSmokePuffs(0, 1);
                        actorGetOrSetNodeScale(gCurrentActorPointer, 1, gCurrentActorPointer->ledge_info_pointer->unkC * sp54);
                        actorSetCollisionRadius(gCurrentActorPointer, gCurrentActorPointer->ledge_info_pointer->unkC * sp54);
                        gCurrentActorPointer->object_properties_bitfield &= ~4;
                        gCurrentActorPointer->control_state_progress++;
                    }
                    break;
                case 5:
                    gCurrentActorPointer->control_state = 0x40;
                    break;
                default:
                    gCurrentActorPointer->control_state_progress++;
                    // No break??
            }
            break;
        case 2:
        case 3:
            var_f12 = MIN(D_global_asm_807FDC90->unkC, gCurrentActorPointer->unkAC - gCurrentActorPointer->unk15E);
            actorPitchEaseTowardPoint(gCurrentActorPointer->control_state, 0, D_global_asm_807FDC90->unkA, var_f12, D_global_asm_807FDC90->unkE, 0x1E, 3.3f, 100.0f, 0x2040);
            break;
        default:
            behaviourUpdateContactAndState(0x32E);
            break;
    }
    switch (gCurrentActorPointer->control_state) {
        case 2:
        case 3:
            patrolPathStep(gCurrentActorPointer->control_state, 1);
    }
    renderActor(gCurrentActorPointer, 0);
}

void projectileSpawnFromActorNode(u8 arg0) {
    projectileGetTargetCoords(gCurrentActorPointer, arg0);
    projectileSpawnNodeEntry(0x32, 1, 0.3f, gCurrentActorPointer->unkEE, 80.0f, 0.0f, gCurrentActorPointer);
}

void projectileAimAtTargetFromActor(void) {
    projectileSetTargetCoords(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position - 5.0f, gCurrentActorPointer->z_position);
    projectileAimAndSpawn(0x51, 1, 0.3f, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->y_position, D_global_asm_807FDC94->z_position, 80.0f, gCurrentActorPointer);
}

void projectileSpawnScriptedInRange(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            if (behaviourIsTargetWithinRadiusAndAngle(0x96, 0x96)) {
                playActorAnimation(gCurrentActorPointer, 0x253);
                gCurrentActorPointer->control_state_progress = 1;
            }
            break;
        case 2:
            projectileSpawnFromActorNode(2);
            gCurrentActorPointer->control_state_progress = 3;
            break;
    }
}

void projectileSpawnWithTimer(void) {
    if (D_global_asm_807FDC90->unk2C) {
        D_global_asm_807FDC90->unk2C--;
        return;
    }
    if (behaviourIsTargetWithinRadiusAndAngle(0x96, 0x96)) {
        projectileSpawnFromActorNode(1);
        D_global_asm_807FDC90->unk2C = D_global_asm_80750340;
    }
}

void projectileAimAndSpawnWithTimer(void) {
    if (D_global_asm_807FDC90->unk2C) {
        D_global_asm_807FDC90->unk2C--;
        if (object_timer & 1) {
            projectileAimAtTargetFromActor();
        }
    } else if (behaviourIsTargetWithinRadiusAndAngle(0x96, 0x96)) {
        D_global_asm_807FDC90->unk2C = 0x14;
    }
}

void behaviourCheckZoneReachAndSpawn(void) {
    if (D_global_asm_807FDC90->unk2C != 0) {
        D_global_asm_807FDC90->unk2C--;
        return;
    }
    if (zoneCanReachPoint(gCurrentActorPointer, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->y_position, D_global_asm_807FDC94->z_position, (FenceStruct *)D_global_asm_807FDCA0) && behaviourIsTargetWithinRadiusAndAngle(0x96, 0x96)) {
        gCurrentActorPointer->control_state = 0x26;
        gCurrentActorPointer->control_state_progress = 0;
    }
}

void behaviourRandomZoneWander(void) {
    if (RandChance(0.005)) {
        gCurrentActorPointer->control_state = 0x1C;
        gCurrentActorPointer->control_state_progress = 0;
    }
}

typedef struct GlobalASMStruct91 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA; // Used, X?
    s16 unkC; // Used, Y?
    s16 unkE; // Used, Z?
} GlobalASMStruct91;

s32 actorFlyTowardPosition(GlobalASMStruct91 *arg0, u8 arg1);

s32 actorFlyTowardPosition(GlobalASMStruct91 *arg0, u8 arg1) {
    f32 dz;
    f32 dx;
    f32 var_f16;
    f32 var_f18;
    f32 temp_f16;

    dz = arg0->unkE - gCurrentActorPointer->z_position;
    dx = arg0->unkA - gCurrentActorPointer->x_position;
    temp_f16 = sqrtf(SQ(dz) + SQ(dx));
    var_f18 = MAX(0.0001, (temp_f16 / MAX(0.0001, gCurrentActorPointer->unkB8)));
    gCurrentActorPointer->y_velocity = 0.0f;
    var_f16 = (gCurrentActorPointer->y_position < arg0->unkC) ? 0.0f : gCurrentActorPointer->y_position - arg0->unkC;
    gCurrentActorPointer->y_acceleration = -(var_f16 / var_f18);
    gCurrentActorPointer->z_rotation = mathAngleEaseToward(gCurrentActorPointer->z_rotation, (mathCalculatePitchAngle(arg0->unkA, arg0->unkC, arg0->unkE, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x46) * 2048.0) / M_PIF, 3.3f);
    return actorMoveWithinZone(arg1, arg0->unkA, arg0->unkE, 0x2E0, 0.0f);
}

void actorSpawnPeriodicBoneEffect(void) {
    u8 temp;
    u8 shade;
    f32 scale;
    u32 phi_v0;

    switch (gCurrentActorPointer->health) {
        case 2:
            shade = 200;
            scale = 0.5f;
            phi_v0 = 32;
            break;
        case 1:
            shade = 100;
            scale = 1.0f;
            phi_v0 = 24;
            break;
        case 0:
            shade = 50;
            scale = 1.5f;
            phi_v0 = 8;
            break;
        default:
            phi_v0 = 0;
    }
    if (phi_v0 && ((object_timer % phi_v0) == 0)) {
        effectSetFrameDelay(3);
        changeActorColor(shade, shade, shade, gCurrentActorPointer->shadow_opacity);
        effectSpawnBoneDefault(gCurrentActorPointer, 1, scale, 0.0f, 0.0f, 0.0f, -0x50);
    }
}

typedef struct {
    s16 unk0;
} A178_806B42A8;

void behaviourFlyPatrolWithCallback(int (*arg0)(), u16 arg1, u16 arg2, s16 arg3) {
    A178_806B42A8 *a178;
    s16 var_t0;
    s16 var_t1;

    a178 = gCurrentActorPointer->unk178;
    if ((arg3 != 0) && (gCurrentActorPointer->control_state != 0x37) && (gCurrentActorPointer->unk6E[0] == -1)) {
        sfxPlayActorSound(gCurrentActorPointer, arg3, 0, 0, 0, 0xFF, 1.0f, 0);
    }
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        a178->unk0 = D_global_asm_807FDC9C->unkA_u8[0];
        if (D_global_asm_807FDC9C->unkA_u8[1] == 0) {
            D_global_asm_807FDC9C->unkA_u8[1] = 0x28;
        }
    }
    if (((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0)) && (gCurrentActorPointer->control_state != 0x37)) {
        behaviourCalculateDamageForce(D_global_asm_807FBB70.unk1FC, arg1);
        gCurrentActorPointer->y_velocity = 300.0f;
        a178->unk0 = 0;
        D_global_asm_807FDC90->unk2C = 0x2BC;
    }
    var_t0 = D_global_asm_807FDC90->unkA;
    var_t1 = D_global_asm_807FDC90->unkE;
    switch (gCurrentActorPointer->control_state) {
        case 0x1:
        case 0x10:
        case 0x23:
            var_t0 = D_global_asm_807FDC94->x_position;
            var_t1 = D_global_asm_807FDC94->z_position;
            // fallthrough
        case 0x2:
        case 0x3:
        case 0x7:
        case 0x35:
            if (gCurrentActorPointer->y_position < (D_global_asm_807FDC9C->unk6 + a178->unk0)) {
                gCurrentActorPointer->y_position += (D_global_asm_807FDC9C->unkA_u8[1] * 0.03125);
            } else {
                if ((camIsCutsceneActive() == 0) && (arg0 != NULL)) {
                    arg0();
                }
            }
            actorMoveWithinZone(gCurrentActorPointer->control_state, var_t0, var_t1, 0x2C1, 0.0f);
            gCurrentActorPointer->z_rotation = mathAngleEaseToward(gCurrentActorPointer->z_rotation, 0, 5.0f);
            break;
        case 0x26:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    D_global_asm_807FDC90->unkA = D_global_asm_807FDC94->x_position;
                    D_global_asm_807FDC90->unkC = D_global_asm_807FDC94->y_position;
                    D_global_asm_807FDC90->unkE = D_global_asm_807FDC94->z_position;
                    gCurrentActorPointer->control_state_progress++;
                    D_global_asm_807FDC90->unk2C = 0x64;
                    // fallthrough
                case 1:
                    if ((actorFlyTowardPosition((GlobalASMStruct91 *)D_global_asm_807FDC90, 0x23) & 1) || ((gCurrentActorPointer->y_position < (D_global_asm_807FDC90->unkC + 0xF)))) {
                        gCurrentActorPointer->control_state = D_global_asm_807FDC9C->unk10;
                        gCurrentActorPointer->control_state_progress = 0;
                    }
                    break;
            }
            break;
        case 0x37:
            gCurrentActorPointer->y_rotation += D_global_asm_807FDC90->unk2C;
            D_global_asm_807FDC90->unk2C = MAX(0, D_global_asm_807FDC90->unk2C - 0x11);
            if (D_global_asm_807FDC90->unk2C == 0) {
                sfxStopSlotSound(gCurrentActorPointer, 0);
            }
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorMoveWithinZone(0x37, 0.0f, 0.0f, 0x200, 0.0f);
                    break;
                case 1:
                    sfxSpawnTableNodes(gCurrentActorPointer);
                    if (gCurrentActorPointer->unk58 == ACTOR_BAT) {
                        gCurrentActorPointer->control_state_progress = 3;
                        break;
                    } else {
                        gCurrentActorPointer->y_velocity = 50.0f;
                        gCurrentActorPointer->control_state_progress++;
                    }
                case 2:
                    actorMoveWithinZone(0x37, 0.0f, 0.0f, 0x222, 0.0f);
                    break;
                case 3:
                    behaviourFadeOutWithinZone(0xA);
                    break;
                case 4:
                    gCurrentActorPointer->control_state = 0x40;
                    break;
            }
            break;
        default:
            behaviourUpdateContactAndState(arg2);
            break;
        case 0x40:
            break;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x37:
        case 0x40:
            break;
        case 0x2:
        case 0x3:
            patrolPathStep(gCurrentActorPointer->control_state, 1);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void behaviourFlyPatrolState(void) {
    initializeCharacterSpawnerActor();
    behaviourFlyPatrolWithCallback((int (*)())behaviourCheckZoneReachAndSpawn, 0x251, 0x250, 0x10E);
    currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->unk28);
}

void behaviourFlyPatrolState2(void) {
    initializeCharacterSpawnerActor();
    behaviourFlyPatrolWithCallback((int (*)())projectileSpawnWithTimer, 0x251, 0x250, 0x10E);
    currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->unk28);
}

void behaviourFlyPatrolState3(void) {
    initializeCharacterSpawnerActor();
    behaviourFlyPatrolWithCallback((int (*)())projectileSpawnScriptedInRange, 0x254, 0x252, 0x108);
    actorSpawnPeriodicBoneEffect();
    currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->unk28);
}

void behaviourFlyPatrolState4(void) {
    initializeCharacterSpawnerActor();
    behaviourFlyPatrolWithCallback((int (*)())behaviourCheckZoneReachAndSpawn, 0x251, 0x250, 0x10E);
    if (gCurrentActorPointer->control_state != 0x37) {
        projectileAimAndSpawnWithTimer();
    }
}

extern f32 D_global_asm_807502EC;

void actorAirPatrolStep(u8 arg0, s16 arg1, s16 arg2) {
    Actor178 *a178;
    s32 pad2;
    s32 pad;
    s16 sp32;

    a178 = gCurrentActorPointer->unk178;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        actorAllocBoneRotations(1, 1);
        D_global_asm_807FDC90->unk30 = gCurrentActorPointer->animation_state->scale_y;
        gCurrentActorPointer->unkB8 = D_global_asm_807FDC9C->unkC;
        a178->unk0 = D_global_asm_807FDC9C[0].unkA_u8[0];
        gCurrentActorPointer->y_acceleration = D_global_asm_807502EC;
    }
    sp32 = D_global_asm_807FDC9C->unk6 + a178->unk0;
    if (((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0)) && (arg0 != 0x37)) {
        gCurrentActorPointer->control_state = 0x37;
        gCurrentActorPointer->control_state_progress = 0;
    }
    switch (arg0) {
        case 0x2:
        case 0x3:
            if (gCurrentActorPointer->control_state_progress == 0) {
                playActorAnimation(gCurrentActorPointer, arg1);
                gCurrentActorPointer->control_state_progress++;
            }
            actorMoveWithinZone(arg0, D_global_asm_807FDC90->unkA, D_global_asm_807FDC90->unkE, 0xE1, 0);
            if (gCurrentActorPointer->y_position < sp32) {
                if (gCurrentActorPointer->control_state_progress == 2) {
                    gCurrentActorPointer->y_position += ((f32)D_global_asm_807FDC9C[0].unkA_u8[1] * 0.03125);
                } else {
                    gCurrentActorPointer->y_position += ((f32)D_global_asm_807FDC9C[0].unkA_u8[1] * 0.015625);
                }
            }
            gCurrentActorPointer->z_rotation = mathAngleEaseToward(gCurrentActorPointer->z_rotation, 0, 5.0f);
            break;
        case 0x26:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                case 1:
                case 2:
                    playActorAnimation(gCurrentActorPointer, arg2);
                    gCurrentActorPointer->control_state_progress = 3;
                    // Fallthrough
                case 3:
                    actorFlyTowardPosition((GlobalASMStruct91 *)D_global_asm_807FDC90, 0x26);
                    break;
            }
            break;
        case 0x37:
            actorMoveWithinZone(0x37, 0, 0, 0x22, 0);
            if (gCurrentActorPointer->unk6A & 1) {
                gCurrentActorPointer->control_state = 0x40;
            }
        case 0x40:
            break;
        default:
            behaviourUpdateContactAndState(arg1);
            break;
    }
    switch (arg0) {
        case 2:
        case 3:
            patrolPathStep(arg0, 1);
            return;
        case 38:
            if (patrolPathStep(arg0, 1) != 0) {
                gCurrentActorPointer->control_state = D_global_asm_807FDC9C->unk10;
                gCurrentActorPointer->control_state_progress = 0;
            }
            return;
    }
}

void behaviourEnemyBatUpdate(void) {
    s32 tmp;
    s32 tmp2;
    Actor178 *sp3C;

    sp3C = gCurrentActorPointer->unk178;
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        D_global_asm_807FDC98->properties_bitfield |= 0x40;
        gCurrentActorPointer->unk16A = 0xFA;
        gCurrentActorPointer->unk16B = 0xFA;
        gCurrentActorPointer->unk16C = 0xFA;
        actorSpawnNodeEntryAtActor(0x2D, 0x44);
        playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x2C1, 0xFF, 0x7F, 0, 0x14, 0.0f, 0);
    }
    sp3C->unk0 = MAX(0, D_global_asm_807FDC90->unkC - D_global_asm_807FDC9C->unk6);
    if (D_global_asm_807FBD70 == 9) {
        if (gCurrentActorPointer->control_state != 0x37) {
            gCurrentActorPointer->control_state = 0x37;
            gCurrentActorPointer->control_state_progress = 0;
            playActorAnimation(gCurrentActorPointer, 0x248);
            actorAttachChildCallbacks();
            playSong(MUSIC_20_OH_BANANA, 1.0f);
            csModelStateSetFirstByte(0x7F, 0xA);
        }
    }
    if ((gCurrentActorPointer->control_state != 0x37) && (gCurrentActorPointer->control_state != 0x40)) {
        actorPlaceAttachedChildren(-0x1E);
    }
    actorSetUniformScale(gCurrentActorPointer, ((D_global_asm_807FDC90->unk30 - gCurrentActorPointer->animation_state->scale_x) * 0.05) + gCurrentActorPointer->animation_state->scale_x);
    if (D_global_asm_807FDC90->unk2C != 0) {
        D_global_asm_807FDC90->unk2C--;
        if ((object_timer & 4) != 0) {
            gCurrentActorPointer->object_properties_bitfield |= 0x800000;
        } else {
            gCurrentActorPointer->object_properties_bitfield &= ~0x800000;
        }
    } else {
        gCurrentActorPointer->unk132 = 1;
        gCurrentActorPointer->object_properties_bitfield &= ~0x800000;
        if (D_global_asm_807FBD70 == 4) {
            gCurrentActorPointer->unk132 = 2;
            D_global_asm_807FDC90->unk2C = 0x1E;
            D_global_asm_807FDC90->unk30 *= 0.7;
            behaviourSpawnPuffParticle();
            playCutscene(gCurrentActorPointer, 3, 5);
            if ((gCurrentActorPointer->health & 1) != 0) {
                playActorAnimation(gCurrentActorPointer, 0x24A);
            } else {
                playActorAnimation(gCurrentActorPointer, 0x249);
            }
        }
    }
    actorAirPatrolStep(gCurrentActorPointer->control_state, 0x247, 0x246);
    currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->unk28);
    renderActor(gCurrentActorPointer, 0);
}

void behaviourEnemyFlyStep(void) {
    initializeCharacterSpawnerActor();
    actorAirPatrolStep(gCurrentActorPointer->control_state, 0x23D, 0x23E);
    renderActor(gCurrentActorPointer, 0);
}

void behaviourEnemyFlyIdle(void) {
    s32 temp_t3;
    void *phi_a0;

    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        behaviourSetAnimIds(0x30C, 0x30B, 0x30D);
        gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
    }
    if (current_map == MAP_CASTLE_CHUNKY_TOOLSHED) {
        temp_t3 = extra_player_info_pointer->unk1F0 & 0x40;
        if ((temp_t3 != 0) && (gCurrentActorPointer->shadow_opacity == 0)) {
            D_global_asm_807FDC90->unk2C = 0xA;
            gCurrentActorPointer->noclip_byte = 0x24;
        } else if ((temp_t3 == 0) && (gCurrentActorPointer->shadow_opacity == 0xFF)) {
            D_global_asm_807FDC90->unk2C = -0xA;
            gCurrentActorPointer->noclip_byte = 1;
        }
        if (D_global_asm_807FDC90->unk2C != 0) {
            gCurrentActorPointer->shadow_opacity += D_global_asm_807FDC90->unk2C;
            if (gCurrentActorPointer->shadow_opacity >= 0x100) {
                gCurrentActorPointer->shadow_opacity = 0xFF;
                D_global_asm_807FDC90->unk2C = 0;
            } else if (gCurrentActorPointer->shadow_opacity < 0) {
                gCurrentActorPointer->shadow_opacity = 0;
                D_global_asm_807FDC90->unk2C = 0;
            }
        }
    }
    if ((object_timer & 1)) {
        phi_a0 = behaviourCheckZoneReachAndSpawn;
    } else {
        phi_a0 = behaviourRandomZoneWander;
    }
    behaviourFlyPatrolWithCallback(phi_a0, 0x30E, 0x30B, 0);
}

void behaviourEnemyFlySwoop(void) {
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        D_global_asm_807FDC98->properties_bitfield |= 0x60;
        D_global_asm_807FDC98->properties_bitfield &= ~0x08;
        gCurrentActorPointer->unkB8 = RandClamp(100) + 0x12C;
        gCurrentActorPointer->y_position += (rand() >> 0xF) % 30;
        gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
        gCurrentActorPointer->shadow_opacity = 0;
        gCurrentActorPointer->unkEC = RandClamp(7) + 0xF;
    }
    actorUpdatePrevContactFlags(gCurrentActorPointer);
    actorApplyVelocityCustom(gCurrentActorPointer, gCurrentActorPointer->unkB8, 0);
    actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0);
    switch (gCurrentActorPointer->control_state) {
        case 0x6:
            gCurrentActorPointer->shadow_opacity += gCurrentActorPointer->unkEC;
            if (gCurrentActorPointer->shadow_opacity >= 0xFF) {
                gCurrentActorPointer->shadow_opacity = 0xFF;
                gCurrentActorPointer->control_state = 0x37;
            }
            break;
        case 0x37:
            gCurrentActorPointer->shadow_opacity -= gCurrentActorPointer->unkEC;
            if (gCurrentActorPointer->shadow_opacity < 0) {
                gCurrentActorPointer->control_state = 0x3C;
                gCurrentActorPointer->shadow_opacity = 0;
            }
            break;
        default:
            behaviourUpdateContactAndState(0x333);
            break;
    }
    currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->unk28);
    renderActor(gCurrentActorPointer, 0);
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s16 unk10;
    s16 unk12;
    s32 unk14;
} Actor178_806B54BC;

void behaviourEnemyFlyReturn(void) {
    Actor178_806B54BC *temp_s1;
    f32 x, y, z;
    f32 temp_f4;
    s16 temp_s0_3;
    s32 temp;

    temp_s1 = gCurrentActorPointer->unk178;
    initializeCharacterSpawnerActor();
    if ((gCurrentActorPointer->control_state != 0x40) && (gCurrentActorPointer->control_state != 0x37) && ((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0))) {
        sfxStopSlotSound(gCurrentActorPointer, 0);
        playActorAnimation(gCurrentActorPointer, 0x331);
        gCurrentActorPointer->control_state = 0x37;
        gCurrentActorPointer->control_state_progress = 0;
        playSoundAtActorPosition(gPlayerPointer, 0x16, 0xFF, 0x7F, 0x1E);
    }
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        D_global_asm_807FDC98->properties_bitfield |= 0x20;
        D_global_asm_807FDC98->properties_bitfield &= 0xFFF7;
        gCurrentActorPointer->unkB8 = 40.0f;
        gCurrentActorPointer->control_state = 0x23;
        gCurrentActorPointer->control_state_progress = 0;
        gCurrentActorPointer->unkEC = RandClamp(7) + 0xF;
        temp_s1->unk0 = gCurrentActorPointer->x_position;
        temp_s1->unk4 = gCurrentActorPointer->y_position;
        temp_s1->unk8 = gCurrentActorPointer->z_position;
        temp_s1->unk10 = 1;
        temp_s1->unkC = gCurrentActorPointer->y_position;
        temp_s1->unk12 = (randomLcgNext() & 0xFF) + 0x78;
    }
    if ((gCurrentActorPointer->control_state != 0x37) && (gCurrentActorPointer->unk6E[0] == -1)) {
        sfxPlayActorSound(gCurrentActorPointer, 0x10E, 0, 0, 0, 0xFF, 1.0f, 0);
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x26:
            temp_s1->unk0 = gPlayerPointer->x_position;
            temp_s1->unk4 = gPlayerPointer->y_position;
            temp_s1->unk8 = gPlayerPointer->z_position;
            temp_s1->unk12 = (randomLcgNext() & 0xFF) + 0x78;
            // fallthrough
        case 0x23:
            temp = mathAngleBetweenPoints2D(gCurrentActorPointer->x_position, gCurrentActorPointer->z_position, temp_s1->unk0, temp_s1->unk8) + 0x800;
            gCurrentActorPointer->y_rotation -= mathAngleSignedDistance(temp, gCurrentActorPointer->y_rotation) >> 4;
            temp_s1->unk10--;
            if (temp_s1->unk10 <= 0) {
                zoneEntryGetPosition(1, 0, &x, &y, &z);
                temp_s1->unk10 = (randomLcgNext() & 0x3F) + 0xF;
                temp_s0_3 = mathAngleBetweenPoints2D(x, z, temp_s1->unk0, temp_s1->unk8);
                temp_s0_3 += ((randomLcgNext() & 7) << 8) + 0x400;
                temp_f4 = randomFloat() * 180.0;
                temp_s1->unk0 = mathSinF(temp_s0_3) * temp_f4 + x;
                temp_s1->unk4 = temp_s1->unkC;
                temp_s1->unk8 = mathCosF(temp_s0_3) * temp_f4 + z;
                gCurrentActorPointer->control_state = 0x23;
            }
            if (gCurrentActorPointer->control_state == 0x23) {
                temp_s1->unk12--;
                if (temp_s1->unk12 <= 0) {
                    temp_s1->unk10 = 0x3C;
                    gCurrentActorPointer->control_state = 0x26;
                }
            }
            y = (temp_s1->unk4 - gCurrentActorPointer->y_position) * 0.0625;
            if (y > 8.0) {
                y = 8.0f;
            }
            if (y < -8.0) {
                y = -8.0f;
            }
            gCurrentActorPointer->x_position += mathSinF(gCurrentActorPointer->y_rotation) * 8.0;
            gCurrentActorPointer->y_position += y;
            gCurrentActorPointer->z_position += mathCosF(gCurrentActorPointer->y_rotation) * 8.0;
            break;
        case 0x37:
            gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
            gCurrentActorPointer->shadow_opacity -= 8;
            gCurrentActorPointer->y_position = gCurrentActorPointer->y_position - 10.0;
            if (gCurrentActorPointer->shadow_opacity < 0) {
                gCurrentActorPointer->shadow_opacity = 0;
                gCurrentActorPointer->control_state = 0x40;
                gCurrentActorPointer->control_state_progress = 0;
                gCurrentActorPointer->noclip_byte = 1;
                if (current_map == MAP_CASTLE_TRASH_CAN) {
                    enemies_killed++;
                    if ((enemies_killed == 5) && (isFlagSet(PERMFLAG_ITEM_GB_CASTLE_TRASH_CAN, FLAG_TYPE_PERMANENT) == FALSE)) {
                        csModelStateSetFirstByte(4, 0xA);
                    }
                }
            }
            break;
        default:
            behaviourUpdateContactAndState(0x32F);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}
