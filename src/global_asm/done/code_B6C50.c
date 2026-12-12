#include "common.h"

void hudSpawnCountdownTimer(s16 arg0, s16 arg1, u8 arg2);

void timedSmokeTargetHostUpdate(void) {
    u8 brightness;

    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        D_global_asm_807FDC98->properties_bitfield |= 0xA0;
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        gCurrentActorPointer->control_state = 0;
        gCurrentActorPointer->control_state_progress = 0;
        spawnActor(ACTOR_KLUMSY_CAGE, 0x7D);
        D_global_asm_807FDC90->unk4 = gLastSpawnedActor;
        moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentActorPointer, 0.3f);
        gLastSpawnedActor->x_position = (mathSinF(gCurrentActorPointer->y_rotation) * 14.0f) + gCurrentActorPointer->x_position;
        gLastSpawnedActor->z_position = (mathCosF(gCurrentActorPointer->y_rotation) * 14.0f) + gCurrentActorPointer->z_position;
        actorClearNodeFlag(gLastSpawnedActor, 3);
        actorClearNodeFlag(gLastSpawnedActor, 1);
        actorUpdateFloorContactAndTilt(gLastSpawnedActor, 14.0f);
        gCurrentActorPointer->unk68 &= 0xFFBF;
        gLastSpawnedActor->object_properties_bitfield |= 0x1000;
        effectSetDepth(1);
        effectSetDuration(-1);
        effectSetMaxDistance(gLastSpawnedActor->draw_distance * 0.75);
        effectCreateAtActorBone(&D_global_asm_8072030C, 0.28f, gLastSpawnedActor, 1, 2);
        playActorAnimation(gCurrentActorPointer, 0x300);
        sfxPlayActorSound(gCurrentActorPointer, 0x135, 0x64, 0, 0, 0x78, 1.0f, 0);
    }
    if ((D_global_asm_807FBB70.unk15 != 0) || (D_global_asm_807FBB70.unk200 == 9)) {
        gCurrentActorPointer->unk11C->control_state = 0;
        playCutscene(gCurrentActorPointer, 6, 5);
        gCurrentActorPointer->noclip_byte = 1;
        gCurrentActorPointer->control_state = 0x37;
        gCurrentActorPointer->control_state_progress = 0;
    } else if (D_global_asm_807FBB70.unk200 == 4) {
        gCurrentActorPointer->control_state_progress++;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x27:
            break;
        case 0x0:
            if (currentActorTestClearFlag()) {
                hudSpawnCountdownTimer(0xDC, 0x2A, 0x1E);
                hudCountdownTimerStart(gCurrentActorPointer->unk11C);
                gCurrentActorPointer->control_state = 7;
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        case 0x37:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0x3C:
                    gCurrentActorPointer->object_properties_bitfield &= ~4;
                    gCurrentActorPointer->unk68 &= 0xFFBF;
                    playSoundAtActorPosition(gCurrentActorPointer, 0xED, 0xFF, 0x7F, 0x14);
                    tagBarrelSpawnSmokeAndPuffs(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, (gCurrentActorPointer->animation_state->scale_y * 2) / 0.15, 0, 1);
                    deleteActor(D_global_asm_807FDC94);
                    gCurrentActorPointer->control_state_progress++;
                    break;
                case 0x64:
                    deleteActor(gCurrentActorPointer->unk11C);
                    gCurrentActorPointer->control_state = 0x40;
                    playSong(MUSIC_42_FAILURE, 1.0f);
                    // Fallthrough
                default:
                    gCurrentActorPointer->control_state_progress++;
                    break;
                }
            break;
        default:
            if (gCurrentActorPointer->unk11C != NULL) {
                if (gCurrentActorPointer->unk11C->control_state == 5) {
                    gCurrentActorPointer->unk138 &= 0xFFFF7FFF;
                    sfxStopSlotSound(gCurrentActorPointer, 0);
                    spawnNodesSetRespawnHold(0);
                    effectFreeByOwner(D_global_asm_807FDC94);
                    deleteActor(gCurrentActorPointer->unk11C);
                    gCurrentActorPointer->control_state = 0x27;
                    gCurrentActorPointer->control_state_progress = 0;
                    playCutscene(gCurrentActorPointer, 3, 1);
                    playActorAnimation(gCurrentActorPointer, 0x307);
                    gCurrentActorPointer->y_rotation += 0x800;
                    gCurrentActorPointer->z_position += 5.0f;
                }
            }
            if ((gCurrentActorPointer->control_state_progress != 0) && (actorTableContains(D_global_asm_807FDC94) != 0) && ((object_timer % 7U) == 0)) {
                brightness = 180 + (30 * -gCurrentActorPointer->control_state_progress);
                effectSetFrameDelay(3);
                changeActorColor(brightness, brightness, brightness, gCurrentActorPointer->shadow_opacity);
                effectSpawnBoneDefault(D_global_asm_807FDC94, 1, 1.0f, 0.0f, 0.0f, 0.0f, -0x96);
            }
    }
    renderActor(gCurrentActorPointer, 0);
}

void smokeTargetChaserUpdate(void) {
    Actor *rabbit;
    f32 dx;
    f32 dz;

    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        rabbit = actorFindByType(ACTOR_RABBIT_CAVES);
        if (rabbit != NULL) {
            D_global_asm_807FDC90->unk4 = rabbit;
        }
        D_global_asm_807FDC9C->unk10 = 0x23;
        controllerAnimSetStateIfChanged(gCurrentActorPointer, 0x599, 0, 0);
        gCurrentActorPointer->unk68 &= 0xFFBF;
        sfxPlayActorSound(gCurrentActorPointer, 0x139, 0x78, 0, 1, 0x3C, 0.56f, 0);
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
    }
    if ((object_timer % 10U) == 0) {
        effectSetDepth(1);
        effectCreateAtActorBone(&D_global_asm_80720340, gCurrentActorPointer->animation_state->scale_y * 6.66666666999999968 * 0.9, gCurrentActorPointer, 1, 2);
    }
    if (actorTableContains(D_global_asm_807FDC94) == 0) {
        D_global_asm_807FDC90->unk4 = gPlayerPointer;
        D_global_asm_807FDC94 = D_global_asm_807FDC90->unk4;
    }
    if ((D_global_asm_807FBB70.unk15 != 0) || (D_global_asm_807FBB70.unk200 == 9)) {
        gCurrentActorPointer->noclip_byte = 1;
        gCurrentActorPointer->control_state = 0x40;
        tagBarrelSpawnSmokeAndPuffs(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, gCurrentActorPointer->animation_state->scale_y / 0.15, 0, 1);
    }
    if (gCurrentActorPointer->control_state == 0x23) {
        if (gCurrentActorPointer->unkF0 == 0) {
            dx = gCurrentActorPointer->x_position - D_global_asm_807FDC94->x_position;
            dz = gCurrentActorPointer->z_position - D_global_asm_807FDC94->z_position;
            if (sqrtf(SQ(dx) + SQ(dz)) < 30.0f) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x2CA, 0xFF, 0x7F, 0x14);
                gCurrentActorPointer->unkF0 = 1;
            }
        }
        actorMoveWithinZone(0x23, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0, 0);
    } else {
        behaviourUpdateContactAndState(0x1F8);
    }
    renderActor(gCurrentActorPointer, 0);
}
