#include "common.h"

extern f32 D_global_asm_807502E8;
extern s16 D_global_asm_807502E0;

extern u8 D_global_asm_807FBD70;

typedef struct {
    u8 unk0;
    u8 unk1;
} Actor178_806B6600;

void actorUpdatePulseIntensity(u8 arg0) {
    Actor178_806B6600 *a178;
    u16 temp_f0;
    AnimationStateUnk1C *temp_t0;
    f32 temp;
    f32 temp1;

    a178 = gCurrentActorPointer->unk178;
    temp_t0 = gCurrentActorPointer->animation_state->unk1C;
    if (!arg0) {
        a178->unk0 += (-a178->unk0 * 0.2);
        a178->unk1 = 0;
    } else {
        switch (a178->unk1) {
            case 0:
                a178->unk1 = 1;
                break;
            case 1:
                a178->unk0 += 0x32;
                if (a178->unk0 >= 0xCE) {
                    a178->unk0 = 0xFF;
                    a178->unk1 = 2;
                }
                break;
            case 2:
                a178->unk0 -= 0x50;
                if ((a178->unk0 >= 0x64) && (a178->unk0 < 0xB4)) {
                    playSoundAtActorPosition(gCurrentActorPointer, 0x16C, 0xFF, 0xA0, 6);
                }
                if (a178->unk0 < 0x50) {
                    a178->unk0 = 0;
                    a178->unk1 = 0;
                }
                break;
        }
    }
    temp1 = (a178->unk0 / 255.0);
    temp = 8000.0f * temp1;
    temp_t0[0].unk2_u16 = -temp;
    temp_t0[1].unk1 = 3;
    temp_t0++;
    temp_t0[0].unk0 = 0x7F;
    temp_t0[0].unk2_u16 = temp;
    temp_t0[0].unk4 = 0;
    temp_t0[0].unk6 = 0;
}

void behaviourPulseEnemyDeathChaserUpdate(void) {
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        D_global_asm_807FDC90->unk35 *= 2;
        D_global_asm_807FDC90->unk2C = 210;
        D_global_asm_807FDC90->unk1F *= 1.5;
        D_global_asm_807FDC90->unk1E *= 1.5;
    }
    if (D_global_asm_807FDC90->unk2C != 0) {
        D_global_asm_807FDC90->unk2C--;
    }
    if ((D_global_asm_807FDC90->unk2C % 30) == 0) {
        D_global_asm_807FDC90->unk1F--;
        D_global_asm_807FDC90->unk1E--;
    }
    if (D_global_asm_807FBB70.unk200 == 4) {
        actorKnockbackFromAttacker(-150);
    }
    if ((D_global_asm_807FDC90->unk2C == 0) || (D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0)) {
        playSoundAtActorPosition(gCurrentActorPointer, 0x3B2, 0xFF, 0x7F, 0x1E);
        playSoundAtActorPosition(gCurrentActorPointer, 0x3B7, 0xFF, 0x7F, 0x1E);
        effectSpawnRing();
        deleteActor(gCurrentActorPointer);
    }
    if (gCurrentActorPointer->control_state == 0x23) {
        actorMoveWithinZone(0x23, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x200, 0);
    } else {
        behaviourUpdateContactAndState(0x237);
    }
    renderActor(gCurrentActorPointer, 0);
}

void behaviourPulseEnemySpawnDeathChaser(s16 arg0, s16 arg1) {
    if (spawnActor(ACTOR_KLAPTRAP_SKELETON, 0x24)) {
        gLastSpawnedActor->control_state = 0x23;
        playActorAnimation(gLastSpawnedActor, 0x237);
        gLastSpawnedActor->y_rotation = arg1;
        gLastSpawnedActor->unkEE = gLastSpawnedActor->y_rotation;
        moveAndScaleActorToAnother(
            gLastSpawnedActor, 
            gCurrentActorPointer, 
            gCurrentActorPointer->animation_state->scale_y
        );
        gLastSpawnedActor->floor = gCurrentActorPointer->floor;
        gLastSpawnedActor->y_acceleration = D_global_asm_807502E8;
        gLastSpawnedActor->terminal_velocity = D_global_asm_807502E0;
        gLastSpawnedActor->unkB8 = 0.0f;
        actorSetTargetSpeed(gCurrentActorPointer, arg0 * 1.25);
        memcpy(gLastSpawnedActor->additional_actor_data,
               gCurrentActorPointer->additional_actor_data,
               0x3C);
    }
}

void enemyAggroStateUpdate(s32, s16, s16);

typedef struct KlaptrapAAD178 {
    u8 pad0[2];
    s16 unk2;
} KlaptrapAAD178;

void behaviourPulseEnemyUpdate(s32 arg0) {
    KlaptrapAAD178 *aad178; // 34
    s16 var_a2; // 32
    u8 sp31; // 31
    s8 var_t1;
    Actor *temp; // 2C

    aad178 = gCurrentActorPointer->AAD_as_array[1];
    if (gCurrentActorPointer->unkEE < gCurrentActorPointer->y_rotation) {
        var_a2 = gCurrentActorPointer->y_rotation - gCurrentActorPointer->unkEE;
    } else {
        var_a2 = gCurrentActorPointer->unkEE - gCurrentActorPointer->y_rotation;
    }

    sp31 = SQ(gCurrentActorPointer->x_position - D_global_asm_807FDC94->x_position) + SQ(gCurrentActorPointer->z_position - D_global_asm_807FDC94->z_position) < 2500.0f;

    
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        D_global_asm_807FDC98->animation_speed = 1.0f;
        actorAllocBoneRotations(2, 2);
        gCurrentActorPointer->unkB8 = D_global_asm_807FDC9C->unkC;
    }
    if ((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0)) {
        if (gCurrentActorPointer->control_state != 0x37) {
            temp = D_global_asm_807FBB70.unk1FC;
            gCurrentActorPointer->y_velocity = 200.0f;
            behaviourCalculateDamageForce(temp, 0x236);
            if ((temp && (temp->unk58 == ACTOR_PROJECTILE_ORANGE)) || ((current_map == MAP_AZTEC_TINY_TEMPLE) && (D_global_asm_807FDC9C->unk13 < 0x11))) {
                D_global_asm_807FDC90->unk1A |= 1;
            }
        }
    }
    if ((gCurrentActorPointer->control_state == 0x23) && (gCurrentActorPointer->unkB8 > 90.0f) && (var_a2 > 0x1F4) && (var_a2 < 0xE0C)) {
        var_a2 = gCurrentActorPointer->unkEE - gCurrentActorPointer->y_rotation;
        if (((var_a2) < 0) || ((var_a2) > 0x800)) {
            aad178->unk2 = 0x8C;
        } else {
            aad178->unk2 = -0x8C;
        }
        actorSetBehaviourState(0x14U, 0xA, 0x235);
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x14:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    D_global_asm_807FDC90->unk2C = 0x1E;
                    gCurrentActorPointer->control_state_progress++;
                    break;
                case 1:
                    if (D_global_asm_807FDC90->unk2C != 0) {
                        gCurrentActorPointer->y_rotation += aad178->unk2;
                        aad178->unk2 += (-aad178->unk2 * 0.01);
                        D_global_asm_807FDC90->unk2C--;
                        if (!(object_timer & 3)) {
                            behaviourSpawnDropParticle();
                        }
                    } else {
                        gCurrentActorPointer->control_state_progress = 2;
                    }
                    break;
                case 2:
                    sfxStopSlotSound(gCurrentActorPointer, 0U);
                    actorSetBehaviourState(1U, D_global_asm_807FDC9C->unkC, 0x232);
                    gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                    break;
            }
            actorTrackBoneTowardTarget(5U);
            actorUpdatePulseIntensity(0U);
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x300U, 0.0f);
            break;
        case 0x1:
            if (RandChance(0.006)) {
                gCurrentActorPointer->control_state = 0x11;
                gCurrentActorPointer->control_state_progress = 0;
            }
        case 0x10:
        case 0x23:
            currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->unk28);
            actorTrackBoneTowardTarget(gCurrentActorPointer->control_state == 1 ? 2 : 0);
            actorUpdatePulseIntensity(sp31);
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x400U, 0.0f);
            break;
        case 0x2:
        case 0x3:
        case 0x7:
        case 0x35:
            currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->unk28);
            actorTrackBoneTowardTarget(gCurrentActorPointer->control_state == 0x35 ? 2 : 3);
            actorUpdatePulseIntensity(0U);
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC90->unkA, D_global_asm_807FDC90->unkE, 0x400U, 0.0f);
            break;
        case 0x11:
            currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->unk28);
            actorUpdatePulseIntensity(0U);
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 2U, 0.0f);
            switch (gCurrentActorPointer->control_state_progress) {
                case 1:
                    break;
                case 0:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    playActorAnimation(gCurrentActorPointer, 0x234);
                    gCurrentActorPointer->control_state_progress++;
                    break;
                case 2:
                    actorSetBehaviourState(1U, D_global_asm_807FDC9C->unkC, 0x232);
                    break;
            }
            break;
        case 0x37:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorMoveWithinZone(0x37U, 0.0f, 0.0f, 0x20U, 0.0f);
                    break;
                case 1:
                    sfxSpawnTableNodes(gCurrentActorPointer);
                    gCurrentActorPointer->y_velocity = 100.0f;
                    gCurrentActorPointer->control_state_progress++;
                case 2:
                    actorMoveWithinZone(0x37U, 0.0f, 0.0f, 0x20U, 0.0f);
                    break;
                case 3:
                    if (D_global_asm_807FDC90->unk1A & 1) {
                        gCurrentActorPointer->control_state_progress++;
                    } else {
                        behaviourPulseEnemySpawnDeathChaser(D_global_asm_807FDC9C->unkD, mathAngleBetweenPoints2D(D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position));
                        gCurrentActorPointer->control_state_progress = 5;
                    }
                    break;
                case 4:
                    behaviourFadeOutWithinZone(5U);
                    break;
                case 5:
                    gCurrentActorPointer->control_state = 0x40;
                    break;
            }
            break;
        case 0x16:
            D_global_asm_807FDC90->unk1A |= 1;
        default:
            behaviourUpdateContactAndState(0x232);
            break;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x37:
        case 0x40:
            break;
        case 0x2:
        case 0x3:
            patrolPathStep(gCurrentActorPointer->control_state, 1);
        default:
            enemyAggroStateUpdate(arg0, 0x232, 0x233);
            break;
    }
    renderActor(gCurrentActorPointer, 0U);
}

void behaviourPulseEnemyVulnerableUpdate(void) {
    initializeCharacterSpawnerActor();
    behaviourPulseEnemyUpdate(10000);
}

void behaviourPulseEnemyExplosiveOnlyUpdate(void) {
    initializeCharacterSpawnerActor();
    if (D_global_asm_807FBD70 == 4) {
        actorKnockbackFromAttacker(-100);
    }
    behaviourPulseEnemyUpdate(10000);
}

void behaviourPulseEnemyProjectileOnlyUpdate(void) {
    initializeCharacterSpawnerActor();
    if (D_global_asm_807FBD70 == 4) {
        actorKnockbackFromAttacker(-100);
    }
    behaviourPulseEnemyUpdate(10000);
}
