#include "common.h"

extern f32 D_global_asm_8075B1A8;

void behaviourTumbleDebrisUpdate(void) {
    f32 sp88[4][4];
    f32 sp48[4][4];

    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unkB8 = RandClamp(50) + 0x46;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unkB8 * 2;
        gCurrentActorPointer->y_acceleration = -30.0f;
        gCurrentActorPointer->terminal_velocity = -220.0f;
        gCurrentActorPointer->unk168 = RandClamp(400) + 0xC8;
    }
    gCurrentActorPointer->y_rotation += gCurrentActorPointer->unk168;
    if (gCurrentActorPointer->unk168 > 0) {
        gCurrentActorPointer->unk168 = gCurrentActorPointer->unk168 - 0xA;
    }
    collisionSetQueryMode(1);
    actorApplyGravity();
    actorUpdatePrevContactFlags(gCurrentActorPointer);
    actorApplyVelocity(gCurrentActorPointer);
    actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0.0f);
    billboardSubmit(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0xA, 0xA, 1, 0xC8, 0x80, 0, 1.0f);
    if (gCurrentActorPointer->unk15F != 0) {
        renderActor(gCurrentActorPointer, 0);
    } else {
        guTranslateF(sp88, 0.0f, -30.0f, 0.0f);
        matrixMakeRotationX(sp48, 180.0f);
        guMtxCatF(sp88, sp48, sp88);
        guTranslateF(sp48, 0.0f, 30.0f, 0.0f);
        guMtxCatF(sp88, sp48, (float (*)[4])&gCurrentActorPointer->unkC);
        renderActor(gCurrentActorPointer, 1);
    }
    if (((gCurrentActorPointer->unk6A & 1) != 0) && !(gCurrentActorPointer->unk6C & 1)) {
        playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x56, 0xB4, 0x96, 1, 0x4B, 0.3f, 0);
        gCurrentActorPointer->unkB8 *= 0.6;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unkB8 * 3.0f;
        return;
    }
    if (((gCurrentActorPointer->unk6A & 1) != 0) && (gCurrentActorPointer->unk6C & 1)) {
        drawSpriteAtPosition(&D_global_asm_8071FBC8, 1.0f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
        deleteActor(gCurrentActorPointer);
    }
}

void actorSpawnChildAtNode(s32 modelIndex, s16 arg1, s16 boneIndex, s16 arg3) {
    f32 x, y, z;

    if (spawnActor(ACTOR_KROSSBONES_HEAD, modelIndex)) {
        getBonePosition(gCurrentActorPointer, boneIndex, &x, &y, &z);
        gLastSpawnedActor->floor = gCurrentActorPointer->floor;
        gLastSpawnedActor->y_rotation = gCurrentActorPointer->y_rotation + arg1;
        gLastSpawnedActor->unkEE = gLastSpawnedActor->y_rotation;
        gLastSpawnedActor->unk168 = arg3;
        gLastSpawnedActor->x_position = x;
        gLastSpawnedActor->y_position = y;
        gLastSpawnedActor->z_position = z;
        actorSetUniformScale(gLastSpawnedActor, gCurrentActorPointer->animation_state->scale_y);
    }
}

void behaviourSearchlightScan(f32 arg0, f32 arg1) {
    f32 x1, y1, z1;
    f32 x2, y2, z2;
    s16 sp4E;

    getBonePosition(gCurrentActorPointer, 1, &x1, &y1, &z1);
    getBonePosition(gCurrentActorPointer, 2, &x2, &y2, &z2);
    sp4E = mathAngleBetweenPoints2D(x2, z2, x1, z1);
    lensFlareAddSource(x1, y1, z1, x2, y2, z2, 0.6f, 0xFF, 0xFF, 0xFF);
    x1 = (mathSinF(sp4E) * arg0) + gCurrentActorPointer->x_position;
    z1 = (mathCosF(sp4E) * arg0) + gCurrentActorPointer->z_position;
    createLight(x1, gCurrentActorPointer->y_position, z1, 0.0f, 0.0f, 0.0f, arg1, 0, 0xFF, 0xFF, 0xFF);
    if (gCurrentActorPointer->control_state != 0) {
        if ((((D_global_asm_807FDC94->x_position - x1) * (D_global_asm_807FDC94->x_position - x1)) + ((D_global_asm_807FDC94->y_position - gCurrentActorPointer->y_position) * (D_global_asm_807FDC94->y_position - gCurrentActorPointer->y_position)) + ((D_global_asm_807FDC94->z_position - z1) * (D_global_asm_807FDC94->z_position - z1))) < (arg1 * arg1)) {
            gCurrentActorPointer->y_rotation = mathAngleBetweenPoints2D(D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position);
            setAction(0x43, gCurrentActorPointer, 0);
            gCurrentActorPointer->control_state = 0;
            gCurrentActorPointer->control_state_progress = 0;
        }
    }
}

// Jumptable, very close
// https://decomp.me/scratch/zfcEP
#if !defined(NONMATCHING) || defined(NMOFF_behaviourMeleePatrolEnemyUpdate)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_B2CE0/behaviourMeleePatrolEnemyUpdate.s")
#else
// C: imported/global_asm/behaviourMeleePatrolEnemyUpdate.c (tools/import_fn.py)
#endif

void enemyAggroStateUpdate(s16, s16, s16);

void behaviourUpdateShadowAlpha(void);

/*
void behaviourMeleePatrolEnemyUpdate(void) {
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        behaviourSetAnimIds(0x1FD, 0x1FB, 0x1FC);
        actorAllocBoneRotations(3, 1);
        actorClearNodeFlag(gCurrentActorPointer, 3);
        if (current_map == MAP_KROOL_BARREL_DIDDY_KREMLING_GAME) {
            gCurrentActorPointer->unk132 = 1;
        }
    }
    currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->unk28);
    if (gCurrentActorPointer->control_state != 0x32 || D_global_asm_807FBB70.unk15 != 0) {
        if (D_global_asm_807FBB70.unk200 != 9) {
            if (D_global_asm_807FBB70.unk15 == 0) {
                if (gCurrentActorPointer->control_state != 0x37) {
                    if (gCurrentActorPointer->health < -1) {
                        behaviourCalculateDamageForce(D_global_asm_807FBB70.unk1FC, 0x202);
                        gCurrentActorPointer->y_velocity = 250.0f;
                    } else {
                        behaviourCalculateDamageForce(D_global_asm_807FBB70.unk1FC, 0x201);
                        gCurrentActorPointer->y_velocity = 200.0f;
                    }
                    D_global_asm_807FDC90->unk35 = 2;
                    gCurrentActorPointer->unk138 &= 0xFFFF7FFF;
                } else if (D_global_asm_807FBB70.unk200 == 4) {
                    behaviourSpawnExplosionAndSound(0x1FF, 0x31, D_global_asm_807FBB70.unk1FC);
                } else if (D_global_asm_807FBB70.unk200 == 5) {
                    behaviourSpawnExplosionAndSound(0x200, 0x32, D_global_asm_807FBB70.unk1FC);
                    gCurrentActorPointer->y_velocity = 220.0f;
                }
            }
        }
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x31:
            if (gCurrentActorPointer->control_state_progress != 0 || gCurrentActorPointer->animation_state->unk0->unk24 == 0.0f) {
                actorSetDefaultState(0x1FB);
            }
            actorMoveWithinZone(0, 0.0f, 0.0f, 0x4300, 0.0f);
            break;
        case 0x32:
            gCurrentActorPointer->y_rotation = mathAngleEaseToward(gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 7.0f);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorMoveWithinZone(0, 0.0f, 0.0f, 0x4300, 0.0f);
                    break;
                case 1:
                    gCurrentActorPointer->y_velocity = 200.0f;
                    gCurrentActorPointer->unkB8 = 120.0f;
                    gCurrentActorPointer->control_state_progress++;
                    // fallthrough
                case 2:
                    actorMoveWithinZone(0, 0.0f, 0.0f, 0x200, 0.0f);
                    break;
                case 3:
                    actorSetDefaultState(0x1FB);
                    break;
            }
            break;
        case 0x11:
            actorTrackBoneTowardTarget(5);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    playActorAnimation(gCurrentActorPointer, 0x1FD);
                    gCurrentActorPointer->control_state_progress++;
                    // fallthrough
                case 1:
                    actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x200, 0.0f);
                    if (gCurrentActorPointer->unkB8 < 1.0f) {
                        gCurrentActorPointer->control_state_progress++;
                    }
                    break;
                case 2:
                    behaviourUpdateShadowAlpha();
                    if (RandChance(0.005)) {
                        actorSetDefaultState(0x1FB);
                    }
                    break;
            }
            break;
        case 0x27:
            actorMoveWithinZone(0x23, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x200, 0.0f);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    playActorAnimation(gCurrentActorPointer, 0x1FE);
                    gCurrentActorPointer->control_state_progress = 1;
                    break;
                case 2:
                    gCurrentActorPointer->unk132 = 2;
                    break;
                case 3:
                    gCurrentActorPointer->unk132 = 1;
                    break;
                case 4:
                    actorSetDefaultState(0x1FB);
                    break;
            }
            break;
        case 0x1:
            if (behaviourCheckRandomAnimTrigger()) {
                gCurrentActorPointer->control_state = 0x11;
                gCurrentActorPointer->control_state_progress = 0;
            }
            // fallthrough
        case 0x23:
            if (D_global_asm_807FBB70.unk200 == 2) {
                if (behaviourIsTargetWithinAngle(10000)) {
                    gCurrentActorPointer->control_state = 0x27;
                    gCurrentActorPointer->control_state_progress = 0;
                }
            }
            // fallthrough
        case 0x10:
            actorTrackBoneTowardTarget(gCurrentActorPointer->control_state == 1 ? 2 : 0);
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0, 0.0f);
            break;
        case 0x2:
        case 0x3:
        case 0x7:
        case 0x35:
            actorTrackBoneTowardTarget(gCurrentActorPointer->control_state == 0x35 ? 2 : 3);
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC90->unkA, D_global_asm_807FDC90->unkE, 0, 0.0f);
            break;
        case 0x37:
            gCurrentActorPointer->y_rotation = mathAngleEaseToward(gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 7.0f);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorMoveWithinZone(0x37, 0, 0, 0x200, 0);
                    break;
                case 1:
                    if (current_map == MAP_KROOL_BARREL_DIDDY_KREMLING_GAME) {
                        if (gCurrentActorPointer->unk15F != 0) {
                            csModelStateSetFirstByte(0, 0xA);
                        }
                    }
                    sfxSpawnTableNodes(gCurrentActorPointer);
                    gCurrentActorPointer->control_state_progress++;
                    // fallthrough
                case 2:
                    actorMoveWithinZone(0x37, 0, 0, 0x200, 0);
                    behaviourFadeOutWithinZone(8);
                    break;
                case 3:
                    gCurrentActorPointer->control_state = 0x40;
                    break;
            }
            break;
        default:
            behaviourUpdateContactAndState(0x1FB);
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
            enemyAggroStateUpdate(0x6400, 0x1FB, 0x1FC);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}
*/

void behaviourTryStartShot(void) {
    if ((RandChance(0.02))
        && behaviourIsTargetWithinAngle(4000)
        && !(D_global_asm_807FDC90->unk1A & 0x80)) {
        gCurrentActorPointer->control_state = 0x25;
        gCurrentActorPointer->control_state_progress = 0;
    }
}

// Jumptable
#if !defined(NONMATCHING) || defined(NMOFF_behaviourProjectileEnemyUpdate)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_B2CE0/behaviourProjectileEnemyUpdate.s")
#else
// C: imported/global_asm/behaviourProjectileEnemyUpdate.c (tools/import_fn.py)
#endif

// Kop
void behaviourSearchlightGuardUpdate(void) {
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        behaviourSetAnimIds(0x2C0, 0x2C1, 0x2C1);
        actorAllocBoneRotations(0xE, 1);
        D_global_asm_807FDC90->unk1A |= 0x800;
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
    }
    behaviourSearchlightScan(40.0f, 70.0f);
    if ((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0)) {
        gCurrentActorPointer->control_state = 0x3A;
        gCurrentActorPointer->control_state_progress = 0;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x11:
            actorTrackBoneTowardTarget(2);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    playActorAnimation(gCurrentActorPointer, 0x2C0);
                    gCurrentActorPointer->control_state_progress++;
                    // fallthrough
                case 1:
                    actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x200, 0.0f);
                    if (gCurrentActorPointer->unkB8 < 1.0f) {
                        gCurrentActorPointer->control_state_progress++;
                    }
                    break;
                case 2:
                    behaviourUpdateShadowAlpha();
                    if (RandChance(0.005)) {
                        actorSetDefaultState(0x1FB);
                    }
                    break;
            }
            break;
        case 0x1:
            if (behaviourCheckRandomAnimTrigger() != 0) {
                gCurrentActorPointer->control_state = 0x11;
                gCurrentActorPointer->control_state_progress = 0;
            }
            actorTrackBoneTowardTarget(gCurrentActorPointer->control_state == 1 ? 2 : 0);
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0, 0.0f);
            break;
        case 0x2:
        case 0x3:
        case 0x7:
        case 0x35:
            actorTrackBoneTowardTarget(gCurrentActorPointer->control_state == 0x35 ? 2 : 3);
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC90->unkA, D_global_asm_807FDC90->unkE, 0, 0.0f);
            break;
        case 0x37:
            gCurrentActorPointer->control_state = 0x40;
            break;
        default:
            behaviourUpdateContactAndState(0x2C0);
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
    }
    renderActor(gCurrentActorPointer, 0);
}

int effectTumbleBounceUpdate(); // TODO: Signature

void effectSpawnActorParticleBurst(u8 arg0) {
    f32 temp_f22;
    f64 temp_f20;
    s16 i;

    for (i = 0; i < 7; i++) {
        temp_f22 = gCurrentActorPointer->animation_state->scale_y / 0.15;
        effectSetDepth(1);
        effectSetDuration(0xA);
        effectSetCallback(effectTumbleBounceUpdate);
        effectSetFrameDelay(2);
        effectSetSpeed(0);
        effectCreateAtActorBone(&D_global_asm_8072073C, temp_f22 * 0.15, gCurrentActorPointer, arg0, 0);
    }
}

// Jumptable, close, regalloc
// https://decomp.me/scratch/Z6JAV
#if !defined(NONMATCHING) || defined(NMOFF_behaviourArmoredEnemyUpdate)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_B2CE0/behaviourArmoredEnemyUpdate.s")
#else
// C: imported/global_asm/behaviourArmoredEnemyUpdate.c (tools/import_fn.py)
#endif

/*
void behaviourArmoredEnemyUpdate(void) {
    s32 cs;

    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk146_s16 = -1;
        behaviourSetAnimIds(0x2D9, 0x2D7, 0x2D8);
        actorAllocBoneRotations(2, 1);
        gCurrentActorPointer->unkEC = 0x1770;
    }
    if (((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0)) && (gCurrentActorPointer->control_state != 0x37)) {
        behaviourCalculateDamageForce(D_global_asm_807FBB70.unk1FC, 0x2DD);
        D_global_asm_807FDC90->unk35 = 2;
        gCurrentActorPointer->unk138 &= ~0x8000;
    } else if ((D_global_asm_807FBB70.unk200 == 4) || (D_global_asm_807FBB70.unk200 == 5)) {
        if (gCurrentActorPointer->unk146_s16 & 1) {
            D_global_asm_807FDC90->unk1E = 0xF;
            D_global_asm_807FDC90->unk1F = 0xF;
            gCurrentActorPointer->unkEC = -1;
            actorSpawnChildAtNode(0xC2, 0x800, 1, 0x190);
            gLastSpawnedActor->unk15F = 1;
            effectSpawnActorParticleBurst(1);
        } else if (gCurrentActorPointer->unk146_s16 & 2) {
            effectSpawnActorParticleBurst(2);
        }
        gCurrentActorPointer->unk146_s16 *= 2;
        behaviourSpawnExplosionAndSound(0x2DC, 0x31, D_global_asm_807FBB70.unk1FC);
        D_global_asm_807FDC90->unk26 = 0;
        gCurrentActorPointer->unkB8 = 0.0f;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x31:
            if ((gCurrentActorPointer->control_state_progress != 0) || (gCurrentActorPointer->animation_state->unk0->unk24 == 0.0f)) {
                actorSetDefaultState(0x2D7);
            }
            actorMoveWithinZone(0, 0.0f, 0.0f, 0x4200, 0.0f);
            cs = gCurrentActorPointer->control_state;
            break;
        case 0x11:
            actorTrackBoneTowardTarget(5);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    playActorAnimation(gCurrentActorPointer, 0x2D9);
                    gCurrentActorPointer->control_state_progress++;
                    // fallthrough
                case 1:
                    actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x200, 0.0f);
                    if (gCurrentActorPointer->unkB8 < 1.0f) {
                        gCurrentActorPointer->control_state_progress++;
                    }
                    break;
                case 2:
                    behaviourUpdateShadowAlpha();
                    if (RandChance(0.005)) {
                        actorSetDefaultState(0x2D7);
                    }
                    break;
            }
            cs = gCurrentActorPointer->control_state;
            break;
        case 0x27:
            if (gCurrentActorPointer->unkEC < 0xFFFF) {
                actorTurnTowardActorYaw(0xA, D_global_asm_807FDC94);
            }
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x200, 0.0f);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    if ((gCurrentActorPointer->animation_state->scale[1] > 0.18) && (RandChance(0.5))) {
                        playActorAnimation(gCurrentActorPointer, 0x2DB);
                    } else {
                        playActorAnimation(gCurrentActorPointer, 0x2DA);
                    }
                    gCurrentActorPointer->control_state_progress = 1;
                    break;
                case 2:
                    gCurrentActorPointer->unk132 = 2;
                    break;
                case 3:
                    gCurrentActorPointer->unk132 = 1;
                    break;
                case 4:
                    actorSetDefaultState(0x2D7);
                    break;
            }
            cs = gCurrentActorPointer->control_state;
            break;
        case 0x1:
            if (behaviourCheckRandomAnimTrigger() != 0) {
                gCurrentActorPointer->control_state = 0x11;
                gCurrentActorPointer->control_state_progress = 0;
            }
            // fallthrough
        case 0x23:
            if ((D_global_asm_807FBB70.unk200 == 2) && (behaviourIsTargetWithinAngle(gCurrentActorPointer->unkEC) != 0)) {
                gCurrentActorPointer->control_state = 0x27;
                gCurrentActorPointer->control_state_progress = 0;
            }
            // fallthrough
        case 0x10:
            actorTrackBoneTowardTarget(gCurrentActorPointer->control_state == 1 ? 2 : 0);
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0, 0.0f);
            cs = gCurrentActorPointer->control_state;
            break;
        case 0x2:
        case 0x3:
        case 0x7:
        case 0x35:
            actorTrackBoneTowardTarget(gCurrentActorPointer->control_state == 0x35 ? 2 : 3);
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC90->unkA, D_global_asm_807FDC90->unkE, 0, 0.0f);
            cs = gCurrentActorPointer->control_state;
            break;
        case 0x37:
            gCurrentActorPointer->y_rotation = mathAngleEaseToward(gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 7.0f);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorMoveWithinZone(0x37, 0.0f, 0.0f, 0x202, 0.0f);
                    break;
                case 1:
                    sfxSpawnTableNodes(gCurrentActorPointer);
                    gCurrentActorPointer->control_state_progress++;
                    // fallthrough
                case 2:
                    behaviourFadeOutWithinZone(8);
                    break;
                case 3:
                    gCurrentActorPointer->control_state = 0x40;
                    break;
            }
            cs = gCurrentActorPointer->control_state;
            break;
        default:
            behaviourUpdateContactAndState(0x2D7);
            cs = gCurrentActorPointer->control_state;
            break;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x31:
        case 0x37:
        case 0x40:
            break;
        case 0x2:
        case 0x3:
            patrolPathStep(1, cs);
            // fallthrough
        default:
            enemyAggroStateUpdate(0x6400, 0x2D7, 0x2D8);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}
*/

void behaviourSimplePatrolEnemyUpdate(void) {
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        behaviourSetAnimIds(0, 0x31E, 0x31F);
    }
    actorPatrolFollowerUpdate(800, 0, 0);
    renderActor(gCurrentActorPointer, 0);
}

void behaviourAmbushEnemyUpdate(void) {
    initializeCharacterSpawnerActor();
    if (((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0)) && (gCurrentActorPointer->control_state != 0x37)) {
        behaviourCalculateDamageForce(D_global_asm_807FBB70.unk1FC, 0x37A);
        gCurrentActorPointer->unk138 &= 0xFFFF7FFF;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x4:
            if (gCurrentActorPointer->animation_state->unk64 == 0x378) {
                gCurrentActorPointer->control_state = 0x23;
                gCurrentActorPointer->control_state_progress = 0;
            } else if ((actorIsTargetWithinDistance(0x64) != 0) && (zoneCanReachPoint(gCurrentActorPointer, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->y_position, D_global_asm_807FDC94->z_position, (FenceStruct *)D_global_asm_807FDCA0) != 0)) {
                playActorAnimation(gCurrentActorPointer, 0x37B);
                gCurrentActorPointer->control_state = 0x23;
                gCurrentActorPointer->control_state_progress = 0;
                effectSpawnOctagonRing(0.7f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 10.0f, gCurrentActorPointer->z_position);
            }
            break;
        case 0x23:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorSetTargetSpeed(gCurrentActorPointer, D_global_asm_807FDC9C->unkD);
                    gCurrentActorPointer->control_state_progress++;
                    // Fallthrough
                case 1:
                    if (RandChance(0.005)) {
                        gCurrentActorPointer->control_state_progress++;
                        playActorAnimation(gCurrentActorPointer, 0x379);
                        actorSetTargetSpeed(gCurrentActorPointer, 0);
                    } else {
                        if (gCurrentActorPointer->animation_state->unk64 == 0x378) {
                            actorMoveWithinZone(0x23, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0, 0.0f);
                        } else {
                            actorTurnTowardActorYaw(0xA, D_global_asm_807FDC94);
                        }
                        if ((actorIsTargetWithinDistance(0xC8) == 0) || (zoneCanReachPoint(gCurrentActorPointer, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->y_position, D_global_asm_807FDC94->z_position, (FenceStruct *)D_global_asm_807FDCA0) == 0)) {
                            playActorAnimation(gCurrentActorPointer, 0x37C);
                            gCurrentActorPointer->control_state = 4;
                            gCurrentActorPointer->control_state_progress = 0;
                            actorSetTargetSpeed(gCurrentActorPointer, 0);
                        }
                    }
                    break;
                case 2:
                    actorMoveWithinZone(0, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x200, 0.0f);
                    break;
            }
            break;
        case 0x37:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorMoveWithinZone(0, 0.0f, 0.0f, 0x200, 0.0f);
                    break;
                case 1:
                    sfxSpawnTableNodes(gCurrentActorPointer);
                    gCurrentActorPointer->control_state_progress++;
                    // fallthrough
                case 2:
                    behaviourFadeOutWithinZone(0xA);
                    break;
                case 3:
                    gCurrentActorPointer->control_state = 0x40;
                    break;
            }
            break;
        default:
            behaviourUpdateContactAndState(0x378);
            break;
    }
    currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->unk28);
    renderActor(gCurrentActorPointer, 0);
}

s32 behaviourDetectNearbyExplosive(void) {
    f32 dx, dy, dz;
    Actor *temp_a0;
    s16 i;
    s32 found;
    
    found = FALSE;

    for (i = 0; !found && i < D_global_asm_807FBB34; i++) {
        temp_a0 = D_global_asm_807FB930[i].unk0;
        if (temp_a0->unk58 == ACTOR_PROJECTILE_ORANGE) {
            dx = temp_a0->x_position - gCurrentActorPointer->x_position;
            dy = temp_a0->y_position - gCurrentActorPointer->y_position;
            dz = temp_a0->z_position - gCurrentActorPointer->z_position;
            if ((SQ(dx) + SQ(dy) + SQ(dz)) < SQ(100.0f)) {
                gCurrentActorPointer->control_state = 0x28;
                gCurrentActorPointer->control_state_progress = 0;
                found = TRUE;
            }
        }
    }  
    return found;
}

// Jumptable, very close, needs actor->unk0 shape
#if !defined(NONMATCHING) || defined(NMOFF_behaviourExplosiveAwareEnemyUpdate)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_B2CE0/behaviourExplosiveAwareEnemyUpdate.s")
#else
// C: imported/global_asm/behaviourExplosiveAwareEnemyUpdate.c (tools/import_fn.py)
#endif

/*
void behaviourExplosiveAwareEnemyUpdate(void) {
    s32 var_a1;
    Actor *var_s0;
    f64 temp_f0;
    u8 temp_a0;
    u8 temp_a1;
    u8 temp_a1_2;
    u8 temp_a1_3;
    u8 temp_v1;

    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk130 = MIN(255, (gCurrentActorPointer->animation_state->scale_y / 0.15) * 100.0);
        gCurrentActorPointer->unk131 = MIN(255, (gCurrentActorPointer->animation_state->scale_y / 0.15) * 100.0);
        behaviourSetAnimIds(0x35E, 0x35F, 0x360);
    }
    if (D_global_asm_807FBB70.unk200 != 9) {
        if (D_global_asm_807FBB70.unk15 != 0) {
            goto block_10;
        }
        goto block_12;
    }
block_10:
    if (gCurrentActorPointer->control_state != 0x37) {
        behaviourCalculateDamageForce(D_global_asm_807FBB70.unk1FC, 0x367);
        gCurrentActorPointer->unk138 &= 0xFFFF7FFF;
    } else {
block_12:
        if (D_global_asm_807FBB70.unk200 == 4) {
            behaviourSpawnExplosionAndSound(0x365, 0x31, D_global_asm_807FBB70.unk1FC);
        } else if (D_global_asm_807FBB70.unk200 == 5) {
            behaviourSpawnExplosionAndSound(0x366, 0x31, D_global_asm_807FBB70.unk1FC);
        }
    }
    if (gCurrentActorPointer->control_state == 4) {
        gCurrentActorPointer->control_state = 1;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x37:
            gCurrentActorPointer->y_rotation = mathAngleEaseToward(gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 7.0f);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorMoveWithinZone(0x37, 0.0f, 0.0f, 0x202, 0.0f);
                    break;
                case 1:
                    sfxSpawnTableNodes(gCurrentActorPointer);
                    gCurrentActorPointer->control_state_progress++;
                    // fallthrough
                case 2:
                    behaviourFadeOutWithinZone(8);
                    break;
                case 3:
                    gCurrentActorPointer->control_state = 0x40;
                    break;
            }
            break;
        case 0x31:
            if (gCurrentActorPointer->unk0 == 0) {
                // if (gCurrentActorPointer->unk0->unk24 == 0.0f) {
                    // goto block_31;
                // }
            } else {
block_31:
                actorSetDefaultState(0x35F);
            }
            actorMoveWithinZone(0, 0.0f, 0.0f, 0x4200, 0.0f);
            break;
        case 0x27:
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x200, 0.0f);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    playActorAnimation(gCurrentActorPointer, (object_timer & 1) ? 0x362 : 0x361);
                    gCurrentActorPointer->control_state_progress = 1;
                    break;
                case 2:
                    if (gCurrentActorPointer->animation_state->unk64 != 0x362) {
                        gCurrentActorPointer->unk132 = 2;
                    } else {
                        gCurrentActorPointer->unk132 = 4;
                    }
                    break;
                case 3:
                    if (gCurrentActorPointer->animation_state->unk64 != 0x362) {
                        gCurrentActorPointer->unk132 = 1;
                    } else {
                        gCurrentActorPointer->unk132 = 8;
                    }
                    break;
                case 4:
                    gCurrentActorPointer->unk132 = 1;
                    actorSetDefaultState(0x35F);
                    break;
            }
            break;
        case 0x28:
            actorTurnTowardActorYaw(0xA, D_global_asm_807FDC94);
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x200, 0.0f);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    playActorAnimation(gCurrentActorPointer, 0x363);
                    gCurrentActorPointer->control_state_progress = 1;
                    break;
                case 2:
                    gCurrentActorPointer->control_state_progress++;
                    break;
                case 4:
                    D_global_asm_807FDC90->unk4 = gPlayerPointer;
                    actorSetDefaultState(0x35F);
                    break;
            }
            break;
        case 0x11:
            if (behaviourDetectNearbyExplosive() == 0) {
                switch (gCurrentActorPointer->control_state_progress) {
                    case 0:
                        actorSetTargetSpeed(gCurrentActorPointer, 0);
                        playActorAnimation(gCurrentActorPointer, 0x35E);
                        gCurrentActorPointer->control_state_progress++;
                        // fallthrough
                    case 1:
                        actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x200, 0.0f);
                        if (gCurrentActorPointer->unkB8 < 1.0f) {
                            gCurrentActorPointer->control_state_progress++;
                        }
                        break;
                    case 2:
                        behaviourUpdateShadowAlpha();
                        if (RandChance(0.005)) {
                            actorSetDefaultState(0x35F);
                        }
                        break;
                }
            }
            break;
        case 0x1:
            if (behaviourCheckRandomAnimTrigger() != 0) {
                gCurrentActorPointer->control_state = 0x11;
                gCurrentActorPointer->control_state_progress = 0;
            }
            // fallthrough
        case 0x23:
            if (actorIsTargetWithinDistance(0x50) != 0) {
                if (behaviourIsTargetWithinAngle(0x1770) != 0) {
                    gCurrentActorPointer->control_state = 0x27;
                    gCurrentActorPointer->control_state_progress = 0;
                }
            }
            // fallthrough
        case 0x10:
            behaviourDetectNearbyExplosive();
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0, 0.0f);
            break;
        case 0x2:
        case 0x3:
        case 0x7:
        case 0x35:
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC90->unkA, D_global_asm_807FDC90->unkE, 0, 0.0f);
            break;
        default:
            behaviourUpdateContactAndState(0x2D7);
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
            enemyAggroStateUpdate(0x6400, 0x35F, 0x360);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}
*/
