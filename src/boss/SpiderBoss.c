#include "common.h"

extern u8 D_global_asm_807FBB85;
extern u8 D_global_asm_807FBD70;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} A178_8002C964;

void func_boss_8002C520(s16 arg0, s16 arg1, s16 arg2) {
    spawnNodeSpawnById(
        arg0,
        gCurrentActorPointer->x_position + (mathSinF(arg2) * arg1),
        D_global_asm_807FDC9C->unk6,
        gCurrentActorPointer->z_position + (mathCosF(arg2) * arg1),
        0,
        0,
        0
    );
    gLastSpawnedActor->terminal_velocity *= 2;
    gLastSpawnedActor->draw_distance = 2000;
}

void func_boss_8002C5F4(void) {
    func_boss_8002C520(2, RandClamp(100) + 300, (rand() >> 0xF) % 4096);
    func_boss_8002C520(3, RandClamp(100) + 300, (rand() >> 0xF) % 4096);
    func_boss_8002C520(4, RandClamp(100) + 300, (rand() >> 0xF) % 4096);
    if (!(D_global_asm_807FDC90->unk1A & 0x8000)) {
        D_global_asm_807FDC90->unk1A |= 0x8000;
        playCutscene(gLastSpawnedActor, 2, 1);
    }
}

void func_boss_8002C748(u8 arg0) {
    D_global_asm_807FDC90->unk28 = 2;
    animSetLoopLimit(gCurrentActorPointer, arg0, 1);
    animSetFinished(gCurrentActorPointer, arg0, 1);
    animSetFrameAndSubframe(gCurrentActorPointer, arg0, D_global_asm_807FDC90->unk28 & 0xF, 0);
}

void func_boss_8002C7CC(void) {
    u16 sp26;
    u8 sp25;
    u8 sp20;

    sp25 = D_global_asm_807FDC90->unk28 & 0x80;
    sp20 = D_global_asm_807FDC90->unk28 & 0xF;
    sp26 = 0;
    if (sp25) {
        sp20++;
        if (sp20 >= 2) {
            sp25 = 0;
        } else {
            sp26 = 0x8000;
        }
    } else {
        sp20--;
        if (sp20 <= 0) {
            sp25 = 0x80;
        } else {
            sp26 = 0x8000;
        }
    }
    animSetFrameAndSubframe(gCurrentActorPointer, 0, sp20, 0);
    animSetFrameAndSubframe(gCurrentActorPointer, 1, sp20, 0);
    D_global_asm_807FDC90->unk28 = sp26 | sp20 | sp25;
}

void func_boss_8002C8B4(void) {
    projectileGetTargetCoords(gCurrentActorPointer, 1);
    projectileAimAndSpawn(
        0x116, 
        (RandClamp(3) + 1), 
        1.0f, 
        D_global_asm_807FDC94->x_position, 
        D_global_asm_807FDC94->y_position + D_global_asm_807FDC94->unk15E, 
        D_global_asm_807FDC94->z_position, 
        300.0f, 
        gCurrentActorPointer
    );
}

void func_boss_8002C964(void) {
    A178_8002C964 *a178;
    f64 yScale;

    a178 = gCurrentActorPointer->unk178;
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        func_boss_8002C748(0);
        func_boss_8002C748(1);
        D_global_asm_807FDC98->unk30 = 2.5f;
        D_global_asm_807FDC98->properties_bitfield &= 0xFFF7;
        D_global_asm_807FDC98->properties_bitfield |= 0x200;
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        gCurrentActorPointer->unk132 = 4;
        gCurrentActorPointer->control_state = 0x1E;
        actorSetUniformScale(gCurrentActorPointer, 2.0 * gCurrentActorPointer->animation_state->scale[0]);
        actorSpawnLinkedFollower();
    }
    if (((D_global_asm_807FBD70 == 9) || (D_global_asm_807FBB85 != 0)) && (gCurrentActorPointer->control_state != 0x37)) {
        if (isFlagSet(PERMFLAG_ITEM_GB_FUNGI_SPIDER_BOSS, FLAG_TYPE_PERMANENT)) {
            tagBarrelSpawnActorSmokePuffs(0, 1);
            gCurrentActorPointer->control_state = 0x40;
        } else {
            playCutscene(gCurrentActorPointer, 6, 1);
            gCurrentActorPointer->y_velocity = 200.0f;
            behaviourCalculateDamageForce(D_global_asm_807FBD6C, 0x2F7);
        }
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x28:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    playCutscene(gCurrentActorPointer, 8, 1);
                    playActorAnimation(gCurrentActorPointer, 0);
                    controllerAnimSetStateIfChanged(gCurrentActorPointer, 0x589, 0.0f, 0.0f);
                    D_global_asm_807FDC90->unk2C = 0;
                    gCurrentActorPointer->control_state_progress = 1;
                    gCurrentActorPointer->noclip_byte = 1;
                    playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x2FC, 0xFF, 0x7F, 0, 0, 0.0f, 0);
                    // fallthrough
                case 1:
                    D_global_asm_807FDC90->unk2C += 8;
                    if (D_global_asm_807FDC90->unk2C >= 0x259) {
                        gCurrentActorPointer->control_state_progress = 2;
                    }
                    gCurrentActorPointer->y_position += 2.0f;
                    gCurrentActorPointer->y_rotation += D_global_asm_807FDC90->unk2C;
                    yScale = gCurrentActorPointer->animation_state->scale[1];
                    actorSetUniformScale(gCurrentActorPointer, ((0.3 - yScale) * 0.05) + yScale);
                    break;
                case 2:
                    D_global_asm_807FDC90->unk2C -= 0x14;
                    if (D_global_asm_807FDC90->unk2C < 0) {
                        D_global_asm_807FDC90->unk2C = 0;
                    }
                    gCurrentActorPointer->y_rotation += D_global_asm_807FDC90->unk2C;
                    if (currentActorTestClearFlag()) {
                        gCurrentActorPointer->control_state_progress = 3;
                        gCurrentActorPointer->object_properties_bitfield &= ~4;
                    }
                    break;
                case 3:
                    if (currentActorTestClearFlag()) {
                        gCurrentActorPointer->unk15E = 0xA;
                        D_global_asm_807FDC90->unk28 |= 0x8000;
                        gCurrentActorPointer->unk132 = 1;
                        gCurrentActorPointer->control_state = 0x23;
                        actorSetTargetSpeed(gCurrentActorPointer, D_global_asm_807FDC9C->unkD);
                        gCurrentActorPointer->noclip_byte = 0x24;
                        playActorAnimation(gCurrentActorPointer, 0x2F4);
                    }
                    break;
            }
            break;
        case 0x1E:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    if (currentActorTestClearFlag()) {
                        D_global_asm_807FDC90->unk28 |= 0x8000;
                        gCurrentActorPointer->control_state_progress = 1;
                    }
                    break;
                case 2:
                    if ((gCurrentActorPointer->y_position - gCurrentActorPointer->floor) > 300.0f) {
                        gCurrentActorPointer->y_position -= 10.0f;
                    } else {
                        D_global_asm_807FDC90->unk28 |= 0x8000;
                        gCurrentActorPointer->control_state_progress = 3;
                    }
                    break;
                case 3:
                    if (currentActorTestClearFlag()) {
                        gCurrentActorPointer->control_state = 0x27;
                        gCurrentActorPointer->control_state_progress = 0;
                        camSetSecondTarget(D_global_asm_807F5D10, 0, 0);
                    }
                    break;
            }
            break;
        case 0x27:
            gCurrentActorPointer->y_rotation = mathAngleEaseToward(gCurrentActorPointer->y_rotation, mathAngleBetweenPoints2D(D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position), 8.0f);
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    func_boss_8002C5F4();
                    gCurrentActorPointer->control_state_progress = 1;
                    break;
                case 1:
                    if ((spawnNodeHasActor(2) == 0) && (spawnNodeHasActor(3) == 0) && (spawnNodeHasActor(4) == 0)) {
                        gCurrentActorPointer->control_state_progress = 2;
                        D_global_asm_807FDC90->unk2C = 0x96;
                        D_global_asm_807FDC90->unk28 |= 0x8000;
                        gCurrentActorPointer->unk132 = 8;
                        playActorAnimation(gCurrentActorPointer, 0x2FA);
                    }
                    if ((camIsCutsceneActive() == 0) && (RandChance(0.005))) {
                        playActorAnimation(gCurrentActorPointer, 0x2FD);
                        gCurrentActorPointer->control_state_progress = 3;
                    }
                    break;
                case 2:
                    if ((D_global_asm_807FDC90->unk2C != 0) && (D_global_asm_807FBD70 != 4)) {
                        D_global_asm_807FDC90->unk2C--;
                    } else {
                        if (D_global_asm_807FBD70 == 4) {
                            playActorAnimation(gCurrentActorPointer, 0x2FC);
                            behaviourSpawnPuffParticle();
                            a178->unk2 = 0x96;
                            a178->unk4 = 0x800;
                            gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                            if (gCurrentActorPointer->health == 1) {
                                gCurrentActorPointer->control_state = 0x28;
                                gCurrentActorPointer->control_state_progress = 0;
                            }
                        }
                        gCurrentActorPointer->unk132 = 4;
                        D_global_asm_807FDC90->unk28 |= 0x8000;
                        gCurrentActorPointer->control_state_progress = 0;
                    }
                    break;
                case 4:
                    gCurrentActorPointer->control_state_progress = 1;
                    func_boss_8002C8B4();
                    break;
            }
            break;
        case 0x23:
            actorMoveWithinZone(0x23, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0, 0);
            break;
        case 0x37:
            actorPatrolFollowerUpdate(0x2F7, 1, 0);
            break;
    }
    if (a178->unk2 > 0) {
        a178->unk0 = a178->unk2 * mathSinF(a178->unk4);
        a178->unk4 += 0x32;
        a178->unk2--;
        gCurrentActorPointer->z_rotation = -a178->unk0;
        gCurrentActorPointer->x_position = (mathSinF(gCurrentActorPointer->unkEE) * a178->unk0) + D_global_asm_807FDC9C->unk4;
        gCurrentActorPointer->z_position = (mathCosF(gCurrentActorPointer->unkEE) * a178->unk0) + D_global_asm_807FDC9C->unk8;
        gCurrentActorPointer->y_position = D_global_asm_807FDC9C->unk6 - sqrtf(0x1C390 - SQ(a178->unk0));
    }
    if (D_global_asm_807FDC90->unk28 & 0x8000) {
        func_boss_8002C7CC();
    }
    renderActor(gCurrentActorPointer, 0);
}
