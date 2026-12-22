#include "common.h"

// Not 100% on these signatures
void enemyAggroStateUpdate(s16, s16, s16);

void actorPatrolFollowerUpdate(s16 arg0, u8 arg1, s32 arg2) {
    if (arg0 != 0) {
        if (D_global_asm_807FBB70.unk200 == 9 || D_global_asm_807FBB70.unk15 != 0) {
            if (gCurrentActorPointer->control_state != 0x37) {
                gCurrentActorPointer->y_velocity = 200.0f;
                behaviourCalculateDamageForce(D_global_asm_807FBB70.unk1FC, arg0);
            }
        }
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x1:
        case 0x10:
        case 0x15:
        case 0x23:
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, (gCurrentActorPointer->unk6A & 1) ? (u16)arg2 : (u16)arg2 | 2, 0);
            break;
        case 0x2:
        case 0x3:
        case 0x7:
        case 0x35:
            actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC90->unkA, D_global_asm_807FDC90->unkE, arg2, 0);
            break;
        case 0x37:
            // TODO: Is there a better way to express case 2 in this switch?
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorMoveWithinZone(0x37, 0, 0, ((u16)arg2 | 0x4200), 0);
                    break;
                case 1:
                    sfxSpawnTableNodes(gCurrentActorPointer);
                    if (arg1 != 0) {
                        gCurrentActorPointer->control_state_progress = 2;
                        break;
                    } else {
                        gCurrentActorPointer->y_velocity = 100.0f;
                        gCurrentActorPointer->control_state_progress++;
                case 2:
                        actorMoveWithinZone(0x37, 0, 0, ((u16)arg2 | 0x4200), 0);
                    }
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
            behaviourUpdateContactAndState((s16)D_global_asm_807FDC98->unk28);
            break;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x37:
        case 0x40:
            break;
        case 0x2:
        case 0x3:
            patrolPathStep(gCurrentActorPointer->control_state, 1);
            // fallthrough
        default:
            enemyAggroStateUpdate(19600, (s16)D_global_asm_807FDC98->unk28, (s16)D_global_asm_807FDC98->unk2A);
            break;
    }
}

void behaviourTrackingPatrolEnemyEvadeUpdate(void) {
    f32 dx, dz;
    Actor *klaptrap;
    s32 angleSign;

    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        actorAllocBoneRotations(2, 1);
        behaviourSetAnimIds(0x1F8, 0x1F8, 0x1F9);
        if (current_map == MAP_BEAVER_BOTHER_EASY || current_map == MAP_BEAVER_BOTHER_NORMAL || current_map == MAP_BEAVER_BOTHER_HARD) {
            gCurrentActorPointer->unk132 = 2;
        }
    }
    if ((gCurrentActorPointer->unk132 == 2) && (gCurrentActorPointer->control_state != 0x36)) {
        klaptrap = actorFindByType(0x11A);
        if (klaptrap) {
            if (klaptrap->control_state != 0) {
                if (!(D_global_asm_807FDC90->unk1A & 0x8000)) {
                    dx = klaptrap->x_position - gCurrentActorPointer->x_position;
                    dz = klaptrap->z_position - gCurrentActorPointer->z_position;
                    if ((SQ(dx) + SQ(dz)) < SQ(40.0f)) {
                        angleSign = ((klaptrap->y_rotation - gCurrentActorPointer->y_rotation) & 0xFFF) >= 0x801 ? 1 : -1;
                        gCurrentActorPointer->unkB8 = D_global_asm_807FDC9C->unkD * 1.8;
                        gCurrentActorPointer->y_rotation += angleSign * 400;
                        gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                        D_global_asm_807FDC90->unk1A |= 0x8000;
                        gCurrentActorPointer->control_state = 0x10;
                        gCurrentActorPointer->control_state_progress = 0;
                    }
                }
            } else {
                // Not Snapping
                D_global_asm_807FDC90->unk1A &= ~0x8000;
            }
        }
    }
    actorPatrolFollowerUpdate(0x1FA, 0, 0);
    actorTrackBoneTowardTarget(gCurrentActorPointer->control_state == 0x23 ? 0 : 2);
    renderActor(gCurrentActorPointer, 0);
}

void behaviourTrackingPatrolEnemyUpdate(void) {
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        actorAllocBoneRotations(2, 1);
        behaviourSetAnimIds(0x1F8, 0x1F8, 0x1F9);
    }
    actorPatrolFollowerUpdate(0x1FA, 0, 0);
    actorTrackBoneTowardTarget(gCurrentActorPointer->control_state == 0x23 ? 0 : 2);
    renderActor(gCurrentActorPointer, 0);
}

void actorFollowLinkedNodeFadeUpdate(void) {
    f32 temp_f0;

    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        temp_f0 = 0.05f;
        gCurrentActorPointer->animation_state->scale_x = temp_f0;
        gCurrentActorPointer->animation_state->scale_z = temp_f0;
        gCurrentActorPointer->animation_state->scale_y = 2.0f;
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0:
            if ((gCurrentActorPointer->unk11C == 0) || ((gCurrentActorPointer->unk11C->unk6A & 1))) {
                gCurrentActorPointer->control_state = 1;
                gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
            } else {
                getBonePosition(gCurrentActorPointer->unk11C, 2, &gCurrentActorPointer->x_position, &gCurrentActorPointer->y_position, &gCurrentActorPointer->z_position);
                gCurrentActorPointer->z_rotation = gCurrentActorPointer->unk11C->z_rotation;
            }
            break;
        case 1:
            if (gCurrentActorPointer->shadow_opacity >= 0xB) {
                gCurrentActorPointer->shadow_opacity -= 0xA;
            } else {
                deleteActor(gCurrentActorPointer);
            }
            break;
    }
    gCurrentActorPointer->y_rotation = character_change_array[0].unk2C8 & 0xFFF;
    renderActor(gCurrentActorPointer, 0);
}

void actorSpawnLinkedFollower(void) {
    spawnActor(ACTOR_SILK, 0xC0);
    gLastSpawnedActor->unk11C = gCurrentActorPointer;
    gLastSpawnedActor->draw_distance = 2000;
}

void behaviourDropInEnemyUpdate(void) {
    s32 tmp_t0;
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        D_global_asm_807FDC98->properties_bitfield |= 0x200;
        behaviourSetAnimIds(0x2F4, 0x2F4, 0x2F4);
        if (gCurrentActorPointer->y_position != gCurrentActorPointer->floor) {
            gCurrentActorPointer->control_state = 0x1E;
            playActorAnimation(gCurrentActorPointer, 0x2F8);
            actorSpawnLinkedFollower();
        }
    }
    if (((D_global_asm_807FBB70.unk200 == 9) || D_global_asm_807FBB70.unk15) && (gCurrentActorPointer->control_state != 0x37)) {
        behaviourCalculateDamageForce(D_global_asm_807FBB70.unk1FC, 0x2F7);
        actorSetTargetSpeed(gCurrentActorPointer, 0);
        gCurrentActorPointer->unkB8 = -200.0f;
    } else if (D_global_asm_807FBB70.unk200 == 4) {
        gCurrentActorPointer->unk132 = 2;
        behaviourSpawnExplosionAndSound(0x2F6, 0x27, D_global_asm_807FBB70.unk1FC);
        gCurrentActorPointer->unkB8 *= 2;
        D_global_asm_807FDC90->unk2C = 0x1F4;
    }
    switch (gCurrentActorPointer->control_state) {
        case 30:
            actorMoveWithinZone(0, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x4202, 0.0f);
            if (gCurrentActorPointer->control_state_progress != 0) {
                actorSetDefaultState(0x2F4);
            }
            break;
        case 39:
            tmp_t0 = 1;
            actorMoveWithinZone(0, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x4300, 0.0f);
            gCurrentActorPointer->y_rotation += D_global_asm_807FDC90->unk2C;
            if (D_global_asm_807FDC90->unk2C >= 0x15) {
                D_global_asm_807FDC90->unk2C -= 0x14;
            } else {
                D_global_asm_807FDC90->unk2C = 0;
                gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
            }
            if ((gCurrentActorPointer->control_state_progress) && (D_global_asm_807FDC90->unk2C == 0)) {
                gCurrentActorPointer->unk132 = tmp_t0;
                actorSetDefaultState(0x2F4);
            }
            break;
        case 40:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    actorSetTargetSpeed(gCurrentActorPointer, 0);
                    playActorAnimation(gCurrentActorPointer, 0x2F5);
                    gCurrentActorPointer->control_state_progress++;
                case 1:
                    actorMoveWithinZone(0, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x4200, 0.0f);
                    if (gCurrentActorPointer->unkB8 < 1.0f) {
                        gCurrentActorPointer->control_state_progress++;
                    }
                    break;
                case 3:
                    actorSetDefaultState(0x2F4);
                    break;
            }
            break;
        case 1:
            if (RandChance(0.005)) {
                if ((gCurrentActorPointer->unk6A & 1)) {
                    gCurrentActorPointer->control_state = 0x28;
                    gCurrentActorPointer->control_state_progress = 0;
                }
            }
        default:
            actorPatrolFollowerUpdate(0, 1, 0);
            break;
    }
    currentActorAnimTryIdleVariant(0, &D_global_asm_807FDC90->unk28);
    renderActor(gCurrentActorPointer, 0);
}

void behaviourProximityChaseEnemyUpdate(void) {
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        D_global_asm_807FDC98->properties_bitfield |= 0x40;
        D_global_asm_807FDC98->unk28 = 0x31AU;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0:
        case 1:
            if (actorIsTargetWithinDistance(300)) {
                playActorAnimation(gCurrentActorPointer, 0x31AU);
                gCurrentActorPointer->control_state = 0x23;
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        case 4:
            if (gCurrentActorPointer->animation_state->unk64 != 0x319) {
                gCurrentActorPointer->control_state = 0x23;
                gCurrentActorPointer->control_state_progress = 0;
            } else if (actorIsTargetWithinDistance(100)) {
                playActorAnimation(gCurrentActorPointer, 0x31B);
                gCurrentActorPointer->control_state = 0x1E;
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        case 30:
            if (gCurrentActorPointer->animation_state->unk64 == 0x31AU) {
                gCurrentActorPointer->control_state = 0x23;
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        case 35:
            if ((gCurrentActorPointer->animation_state->unk64 == 0x31AU) && (gCurrentActorPointer->animation_state->unk0->unk4 > 4.0f)) {
                actorMoveWithinZone(gCurrentActorPointer->control_state, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0, 0.0f);
            }
            if (!actorIsTargetWithinDistance(300)) {
                playActorAnimation(gCurrentActorPointer, 0x31C);
                gCurrentActorPointer->control_state = 0;
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        default:
            behaviourUpdateContactAndState(0x31AU);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}
