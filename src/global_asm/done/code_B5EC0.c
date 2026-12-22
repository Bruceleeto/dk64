#include "common.h"
void behaviourUpdateShadowAlpha(void);

extern u8 D_global_asm_807FBD70;
extern s32 D_global_asm_80750600[];

void actorSpawnGroundEffectAtNode(u8 boneIndex) {
    f32 x, y, z;

    getBonePosition(gCurrentActorPointer, boneIndex, &x, &y, &z);
    effectSpawnScatterRandom(&D_global_asm_8071FFA0, 0, 1.0f, 3, 5, 0x28, x, gCurrentActorPointer->floor, z);
    // spawnShockwave
    actorSpawnEffectChild(x, gCurrentActorPointer->floor, z, 0.05f, 0.04, gCurrentActorPointer, 0);
}

void kongItemEnemyTryGroundSlam(void) {
    if (D_global_asm_807FDC90->unk18 >= 0x65
        && ((D_global_asm_807FDC90->unk1A & 0x80) && RandChance(0.02)
            || RandChance(0.01)
            && gCurrentActorPointer->object_properties_bitfield & 0x100)) {
        gCurrentActorPointer->control_state = 0x28;
        gCurrentActorPointer->control_state_progress = 0;
    }
}

void kongItemEnemyTryAttack(void) {
    if ((D_global_asm_807FDC90->unk18 >= 0x65) && (D_global_asm_807FBD70 == 2) && (behaviourIsTargetWithinAngle(0x2710) != 0)) {
        gCurrentActorPointer->control_state = 0x27;
        gCurrentActorPointer->control_state_progress = 0;
    }
}

void enemyAggroStateUpdate(s16, s16, s16);
u8 patrolPathStep(u8, s32);

void kongItemEnemyStateUpdate(u8 arg0) {
    initializeCharacterSpawnerActor();
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        if (current_map == MAP_STASH_SNATCH_NORMAL) {
            D_global_asm_807FDC9C->unkD = 0x82;
            D_global_asm_807FDC98->properties_bitfield |= 0x40;
        }
        behaviourSetAnimIds(0x205, 0x203, 0x204);
        actorAllocBoneRotations(2, 1);
    }
    if (gCurrentActorPointer->control_state == 0x27) {
        gCurrentActorPointer->unk132 = 2;
    } else if (gCurrentActorPointer->control_state != 0x32) {
        gCurrentActorPointer->unk132 = 1;
    }
    if (gCurrentActorPointer->control_state != 0x32 || D_global_asm_807FBB70.unk15 != 0) {
        if ((D_global_asm_807FBB70.unk200 == 9 || D_global_asm_807FBB70.unk15 != 0) && gCurrentActorPointer->control_state != 0x37) {
            if (gCurrentActorPointer->health < -1) {
                behaviourCalculateDamageForce(D_global_asm_807FBB70.unk1FC, 0x20C);
                gCurrentActorPointer->y_velocity = 250.0f;
            } else {
                behaviourCalculateDamageForce(D_global_asm_807FBB70.unk1FC, 0x20B);
                gCurrentActorPointer->y_velocity = 200.0f;
            }
            D_global_asm_807FDC90->unk35 = 2;
            gCurrentActorPointer->unk138 &= 0xFFFF7FFF;
        } else if (D_global_asm_807FBB70.unk200 == 4) {
            behaviourSpawnExplosionAndSound(0x209, 0x31, D_global_asm_807FBB70.unk1FC);
        } else if (D_global_asm_807FBB70.unk200 == 5) {
            behaviourSpawnExplosionAndSound(0x20A, 0x32, D_global_asm_807FBB70.unk1FC);
            gCurrentActorPointer->y_velocity = 220.0f;
            gCurrentActorPointer->unk132 = 8;
        }
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x31:
            if (gCurrentActorPointer->control_state_progress != 0 || gCurrentActorPointer->animation_state->unk0->unk24 == 0.0f) {
                actorSetDefaultState(0x203);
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
                    gCurrentActorPointer->unk132 = 1;
                    actorSetDefaultState(0x203);
                    break;
            }
            break;
        case 0x28:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    playActorAnimation(gCurrentActorPointer, 0x20D);
                    gCurrentActorPointer->control_state_progress = 1;
                    break;
                case 2:
                    actorSpawnGroundEffectAtNode(1);
                    actorSpawnGroundEffectAtNode(2);
                    playSoundAtActorPosition(gCurrentActorPointer, 0x1D5, 0xFF, 0x7F, 1);
                    playSoundAtActorPosition(gCurrentActorPointer, 0x25A, 0xFF, 0x7F, 1);
                    gCurrentActorPointer->control_state_progress = 3;
                    break;
                case 4:
                    actorSetDefaultState(0x203);
                    break;
            }
            break;
        case 0x11:
            actorTrackBoneTowardTarget(5);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    playActorAnimation(gCurrentActorPointer, 0x205);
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
                    if (((rand() >> 0xF) % 1000) >= 0x3E4) {
                        actorSetDefaultState(0x203);
                    }
                    break;
            }
            break;
        case 0x27:
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x200, 0.0f);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    if (((rand() >> 0xF) % 1000) >= 0x259) {
                        playActorAnimation(gCurrentActorPointer, 0x208);
                        gCurrentActorPointer->control_state_progress = 5;
                    } else {
                        playActorAnimation(gCurrentActorPointer, 0x206);
                        gCurrentActorPointer->control_state_progress = 1;
                    }
                default:
                    break;
                case 1:
                    if (D_global_asm_807FDC90->unk1A & 0x100) {
                        actorClearNodeFlag(gCurrentActorPointer, 2);
                        actorClearNodeFlag(gCurrentActorPointer, 3);
                    }
                    break;
                case 2:
                    if (D_global_asm_807FDC90->unk1A & 0x100) {
                        D_global_asm_807FDC90->unk1A &= 0xFEFF;
                        playActorAnimation(gCurrentActorPointer, 0x207);
                        gCurrentActorPointer->control_state_progress = 3;
                    } else {
                        actorSetDefaultState(0x203);
                    }
                    break;
                case 3:
                    if (D_global_asm_807FDC90->unk1A & 0x100) {
                        D_global_asm_807FDC90->unk1A &= 0xFEFF;
                        playActorAnimation(gCurrentActorPointer, 0x208);
                        gCurrentActorPointer->control_state_progress = 5;
                    }
                    break;
                case 4:
                    actorSetDefaultState(0x203);
                    break;
                case 5:
                    gCurrentActorPointer->unk132 = 4;
                    break;
            }
            break;
        case 0x1:
            if (behaviourCheckRandomAnimTrigger()) {
                gCurrentActorPointer->control_state = 0x11;
                gCurrentActorPointer->control_state_progress = 0;
            }
            // fallthrough
        case 0x10:
        case 0x23:
            if (camIsCutsceneActive() == 0) {
                kongItemEnemyTryGroundSlam();
                kongItemEnemyTryAttack();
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
            gCurrentActorPointer->y_rotation = mathAngleEaseToward(gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 7.0f);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorMoveWithinZone(0x37, 0.0f, 0.0f, 0x200, 0.0f);
                    break;
                case 1:
                    if (arg0 != 0) {
                        sfxSpawnTableNodes(gCurrentActorPointer);
                    }
                    gCurrentActorPointer->control_state_progress++;
                    // fallthrough
                case 2:
                    actorMoveWithinZone(0x37, 0.0f, 0.0f, 0x200, 0.0f);
                    behaviourFadeOutWithinZone(8);
                    break;
                case 3:
                    gCurrentActorPointer->control_state = 0x40;
                    break;
            }
            break;
        default:
            behaviourUpdateContactAndState(0x203);
            break;
        case 0x40:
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
            enemyAggroStateUpdate(0x6400, 0x203, 0x204);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void actorSetAnimStartFrame(u8 arg0) {
    animSetLoopLimit(gCurrentActorPointer, 0, 1);
    animSetFinished(gCurrentActorPointer, 0, 1);
    animSetFrameAndSubframe(gCurrentActorPointer, 0, arg0, 0);
}

void kongItemEnemyUpdate(u8 arg0) {
    u8 phi_v1;
    s32 levelIndex;

    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        phi_v1 = 0;
        levelIndex = mapGetWorldIndex(current_map);
        if ((levelIndex != 9) && (levelIndex != 0xA)) {
            levelIndex = getLevelIndex(current_map, TRUE);
            phi_v1 = !flagGridSumRows(0x1D5, levelIndex, levelIndex, D_global_asm_80750600[arg0]);
        }
        actorSetAnimStartFrame(phi_v1 != 0 ? arg0 : 5);
        gCurrentActorPointer->unk15F = phi_v1;
    }
    kongItemEnemyStateUpdate(gCurrentActorPointer->unk15F);
}

void b5ec0SetMode4(void) {
    kongItemEnemyUpdate(4);
}

void b5ec0SetMode2(void) {
    kongItemEnemyUpdate(2);
}

void b5ec0SetMode3(void) {
    kongItemEnemyUpdate(3);
}

void b5ec0SetMode0(void) {
    kongItemEnemyUpdate(0);
}

void b5ec0SetMode1(void) {
    kongItemEnemyUpdate(1);
}
