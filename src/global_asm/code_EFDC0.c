#include "common.h"
void camStartBlendRamp(void *aaD, s16 arg1);

void func_race_80026004(Actor178*, s32, f32);

void playerApproachVelocity(s16, f32, f32);

extern s16 D_global_asm_807530B0[];
extern f32 D_global_asm_807531C4[];
extern f32 D_global_asm_807531FC[];
extern f32 D_global_asm_80753250[];
extern f32 D_global_asm_807534E4[];
extern f32 D_global_asm_80753500[];
extern s16 D_global_asm_8075351C[];
extern f32 D_global_asm_807535CC[];
extern s16 D_global_asm_807537FC[];
extern s16 D_global_asm_8075380C[];
extern s16 D_global_asm_8075383C[];
extern s16 D_global_asm_8075384C[];
extern f32 D_global_asm_80753908[];
extern f32 D_global_asm_80753924[];
extern f32 D_global_asm_80753940[];
extern s16 D_global_asm_807539DC[];
extern s16 D_global_asm_807539EC[];
extern f32 D_global_asm_80753D70[];
extern f32 D_global_asm_80753D8C[];

extern u32 D_global_asm_80767CC0;

extern u32 D_global_asm_807FBB68;
extern s32 D_global_asm_807FD6F0[];
extern s16 D_global_asm_807FD6F2;

extern void (*action_initiation_function_list[])(void);

u8 setAction(s16 actionIndex, Actor *actor, u8 playerIndex) {
    if (character_change_array[playerIndex].action_initiated < actionIndex) {
        character_change_array[playerIndex].action_initiated = actionIndex;
        character_change_array[playerIndex].unk2A0 = actor;
        character_change_array[playerIndex].unk2A8 = D_global_asm_807FD6F0[0];
        character_change_array[playerIndex].unk2AC = D_global_asm_807FD6F0[1];
        character_change_array[playerIndex].unk2B0 = D_global_asm_807FD6F0[2];
        if (actor) {
            character_change_array[playerIndex].unk2A4 = actor->unk54;
        }
        return TRUE;
    }
    return FALSE;
}

void playerStateSetCallbackParameters(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_global_asm_807FD6F0[0] = arg1;
    D_global_asm_807FD6F0[1] = arg2;
    D_global_asm_807FD6F0[2] = arg3;
}

void playerStateDispatchQueuedCallback(void) {
    if (character_change_array[cc_player_index].action_initiated >= 0) {
        if (character_change_array[cc_player_index].unk2A0
            && (!actorTableContains(character_change_array[cc_player_index].unk2A0) || character_change_array[cc_player_index].unk2A0->unk54 != character_change_array[cc_player_index].unk2A4)) {
            character_change_array[cc_player_index].unk2A0 = NULL;
        }
        action_initiation_function_list[character_change_array[cc_player_index].action_initiated]();
    }
    character_change_array[cc_player_index].action_initiated = -1;
}

void playerStateInitApproachVelocity(void) {
    playerSetTerminalVelocity5B0();
    gCurrentActorPointer->control_state = 0x22;
    gCurrentActorPointer->control_state_progress = 0;
    gCurrentActorPointer->y_velocity = 100.0f;
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk2C = 100.0f;
    if (extra_player_info_pointer->unk3C == 0) {
        playerApproachVelocity(extra_player_info_pointer->unkA, extra_player_info_pointer->unk4, extra_player_info_pointer->unk38);
    }
    extra_player_info_pointer->unk2C = 10.0f;
    playActorAnimation(gCurrentActorPointer, 0x17B);
}

void playerStateEnterCrouchExit(void) {
    if (current_character_index[cc_player_index] == 6) {
        playerResumeLocomotion(gCurrentPlayer);
        return;
    }
    gCurrentActorPointer->control_state = 0x3D;
    gCurrentActorPointer->control_state_progress = 0;
    if (extra_player_info_pointer->unk4E == 0x22) {
        playActorAnimation(gCurrentActorPointer, 0x131);
        return;
    }
    playAnimation(gCurrentActorPointer, 0xD);
}

s32 playerCanTakeHit(Actor *arg0) {
    s32 phi_v1;
    PlayerAdditionalActorData *PaaD = arg0->PaaD;

    phi_v1 = (PaaD->unkD4 == 0) || (character_change_array[cc_player_index].action_initiated == 0x3F);
    if ((current_character_index[cc_player_index] == 7) || (PaaD->unk1F0 & 0x8000)) {
        return 0;
    }
    switch (arg0->control_state) {
        case 0x34:
        case 0x36:
            phi_v1 = 0;
            break;

        default:
            phi_v1 &= 1;
            break;
    }

    return phi_v1;
}

void playerStateInitState23(void) {
    gCurrentActorPointer->control_state = 0x23;
    gCurrentActorPointer->control_state_progress = 0;
    playActorAnimation(gCurrentPlayer, 0x3BC);
}

void playerStateInitState5F(void) {
    gCurrentActorPointer->control_state = 0x5F;
    gCurrentActorPointer->control_state_progress = 0;
    extra_player_info_pointer->unk1A3 = 0;
    playAnimation(gCurrentActorPointer, 0x4A);
}

void playerStateInitState60(void) {
    s32 phi_a3;

    phi_a3 = 2;
    if (slotQueueGetValue(3, extra_player_info_pointer->unk1A4)) {
        phi_a3 = 3;
    }
    slotQueueUpdate(phi_a3, 0, 0);
    gCurrentActorPointer->control_state = 0x60;
    gCurrentActorPointer->control_state_progress = 0;
    extra_player_info_pointer->unk1A3 = 0;
    playAnimation(gCurrentActorPointer, 0x4B);
}

void playerStateInitLaunchParams(void) {
    switch (current_character_index[cc_player_index]) {
        case 0:
        case 1:
        case 2:
            gCurrentActorPointer->y_velocity = 50.0f;
            gCurrentActorPointer->y_acceleration = -2.5f;
            break;
        case 3:
            gCurrentActorPointer->y_velocity = 140.0f;
            gCurrentActorPointer->y_acceleration = -20.0f;
            break;
        case 4:
        case 5:
            gCurrentActorPointer->y_velocity = 40.0f;
            gCurrentActorPointer->y_acceleration = -7.0f;
            break;
    }
    gCurrentActorPointer->control_state = 0x2A;
    gCurrentActorPointer->control_state_progress = 0;
    playAnimation(gCurrentActorPointer, 0x43);
    extra_player_info_pointer->unk64 = 0;
    extra_player_info_pointer->unkC8 = 0x32;
}

void playerStateInitTumble(void) {
    extra_player_info_pointer->unk4C = -1;
    extra_player_info_pointer->unk38 = 170.0f;
    gCurrentActorPointer->control_state = 0x3F;
    gCurrentActorPointer->control_state_progress = 0;
    extra_player_info_pointer->unk4E = 0;
    playActorAnimation(gCurrentActorPointer, 0x14F);
}

void playerEnterViewModeCommon(void) {
    s32 temp_t6; // TODO: Is this needed still? Padding
    s16 phi_v1;
    PlayerAdditionalActorData *PaaD;

    PaaD = extra_player_info_pointer->unk104->PaaD;
    phi_v1 = PaaD->unkB8;
    if (PaaD->unkEF != 0) {
        PaaD->unkF0_u8[0] = PaaD->unkEF;
        phi_v1 = 0x80;
    }
    camSaveYaw(extra_player_info_pointer->unk104);
    camSetZoomLevel(extra_player_info_pointer->unk104, 0);
    PaaD->unkF0_u8[3] = character_change_array[cc_player_index].unk2A8;
    if (PaaD->unkF0_u8[3] == 3) {
        sfxStopSlotSound(gCurrentPlayer, 0);
        playSound(0x26, 0x7FFF, 63.0f, 1.0f, 0, 0);
        if (character_change_array[cc_player_index].unk2AC != 0) {
            playerKongDrawGun(gCurrentPlayer);
        }
    }
    PaaD->unkBC = 0x80;
    extra_player_info_pointer->unk104->distance_from_floor = phi_v1;
    PaaD->unkB8 = phi_v1;
    PaaD->unkB2 = gCurrentPlayer->y_rotation + 0x800;
    gCurrentPlayer->unkB8 = 0.0f;
    gCurrentPlayer->unk6A |= 0x2000;
}

void playerStateEnterFirstPerson(void) {
    playerEnterViewModeCommon();
    gCurrentPlayer->control_state = 2;
    gCurrentPlayer->control_state_progress = 0;
    gCurrentPlayer->control_state_progress = 0xA;
    if (extra_player_info_pointer->unk8C != 0) {
        playActorAnimation(gCurrentPlayer, 0x23);
    } else {
        playActorAnimation(gCurrentPlayer, 0x13);
    }
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk38 = 0.0f;
}

void playerStateEnterFairyCamera(void) {
    playSound(0x1B9, 0x7FFF, 63.0f, 1.0f, 0xA, 0);
    playerEnterViewModeCommon();
    gCurrentPlayer->control_state = 4;
    gCurrentPlayer->control_state_progress = 0;
    gCurrentPlayer->control_state_progress = 0xA;
    playActorAnimation(gCurrentPlayer, 0x13);
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk38 = 0.0f;
    slotQueueUpdate(6, 1, 0);
}

void playerStateEnterFirstPersonSwim(void) {
    playerEnterViewModeCommon();
    gCurrentPlayer->control_state = 3;
    gCurrentPlayer->control_state_progress = 0;
    gCurrentPlayer->control_state_progress = 0xA;
    playActorAnimation(gCurrentPlayer, 0);
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk38 = 0.0f;
}

void playerStateEnterFairyCameraSwim(void) {
    playerEnterViewModeCommon();
    gCurrentPlayer->control_state = 5;
    gCurrentPlayer->control_state_progress = 0;
    gCurrentPlayer->control_state_progress = 0xA;
    playActorAnimation(gCurrentPlayer, 0);
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk38 = 0.0f;
    slotQueueUpdate(6, 1, 0);
}

void playerStateEnterState4F(void) {
    gCurrentActorPointer->control_state = 0x4F;
    gCurrentActorPointer->control_state_progress = 2;
    playAnimation(gCurrentActorPointer, 0x34);
    extra_player_info_pointer->unk50 = 0;
}

void playerStateEnterStunState1(void) {
    global_properties_bitfield |= 0x4000;
    gCurrentPlayer->control_state = 1;
    gCurrentPlayer->control_state_progress = 0;
    playActorAnimation(gCurrentPlayer, 0);
    scriptSetRampValue(gCurrentPlayer, 0.0f, 0.0f);
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk4C = -1;
}

void playerStateEnterKnockbackState6(void) {
    gCurrentPlayer->control_state = 6;
    gCurrentPlayer->control_state_progress = 0;
    playActorAnimation(gCurrentPlayer, 0);
    scriptSetRampValue(gCurrentPlayer, 0.0f, 0.0f);
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk4C = -1;
    gCurrentPlayer->object_properties_bitfield &= -5;
}

void playerStateEnterElectrocute(void) {
    gCurrentPlayer->control_state = 0x6B;
    gCurrentPlayer->control_state_progress = 0;
    playActorAnimation(gCurrentPlayer, 0);
    scriptSetRampValue(gCurrentPlayer, 0.0f, 0.0f);
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk4C = -1;
    gCurrentPlayer->object_properties_bitfield &= -5;
}

void playerStateEnterSquish(void) {
    gCurrentPlayer->control_state = 7;
    gCurrentPlayer->control_state_progress = 0;
    playAnimation(gCurrentPlayer, 0x7A);
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk4C = -1;
    extra_player_info_pointer->vehicle_actor_pointer = character_change_array[cc_player_index].unk2A0;
    gCurrentPlayer->object_properties_bitfield &= ~0x40000;
    gCurrentPlayer->unkB8 = 0.0f;
}

void playerStateSetFlag8(void) {
    extra_player_info_pointer->unk1F0 |= 8;
}

void playerStateInitKongAction69(void) {
    gCurrentPlayer->control_state = 0x69;
    gCurrentPlayer->control_state_progress = 0;
    playActorAnimation(gCurrentPlayer, 0);
    scriptSetRampValue(gCurrentPlayer, 0, 0);
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk4C = -1;
    gCurrentPlayer->object_properties_bitfield &= ~0x1000000;
    extra_player_info_pointer->vehicle_actor_pointer = character_change_array[cc_player_index].unk2A0;
}

void playerStateBoostRiddenRacer(void) {
    Actor *vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    Actor178 *temp = vehicle->unk178;

    if (vehicle->control_state < 3) {
        func_race_80026004(temp, 0x1E, 1.0f);
    }
}

void playerStateAdjustUpwardVelocity200(void) {
    extra_player_info_pointer->vehicle_actor_pointer->y_velocity += 200.0f;
    if (extra_player_info_pointer->vehicle_actor_pointer->y_velocity > 200.0f) {
        extra_player_info_pointer->vehicle_actor_pointer->y_velocity = 200.0f;
    }
    behaviourAddSlotQueueValueB(3);
}

void playerStateAdjustUpwardVelocity300(void) {
    Actor *vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    vehicle->y_velocity += 300.0f;
    behaviourAddSlotQueueValueB(3);
}

void playerStateInitAnimalTransformation(void) {
    playerTransformAnimalStartSfx(gCurrentPlayer);
    extra_player_info_pointer->unk1FE = character_change_array[cc_player_index].unk2A8;
}

void playerStateInitKongAction78(void) {
    playActorAnimation(gCurrentPlayer, 0x1A);
    gCurrentPlayer->control_state = 0x78;
    gCurrentPlayer->control_state_progress = 0;
}

void playerStateDropAndResume(void) {
    playerDropHeldActor(gCurrentActorPointer);
    playerResumeLocomotion(gCurrentActorPointer);
}

void playerStateEnterFlattened(void) {
    f32 sp24;

    sp24 = 1.0f;
    playerKongHolsterGun(gCurrentActorPointer);
    gCurrentPlayer->control_state = 0x6C;
    gCurrentPlayer->control_state_progress = 0;
    playActorAnimation(gCurrentPlayer, 0x3B);
    if (current_character_index[0] == 0) {
        sp24 = 0.5f;
    }
    scriptSetActorRampTarget(gCurrentPlayer, sp24, 0.0f);
    actorClearMovementFlags(gCurrentPlayer);
    // Optimization: Weird that they didn't reuse the result of the hashTableLookup call
    gCurrentPlayer->x_position = D_global_asm_807F6000[hashTableLookup(gCurrentPlayer->unk10C)].x_position;
    gCurrentPlayer->y_position = D_global_asm_807F6000[hashTableLookup(gCurrentPlayer->unk10C)].y_position + 5.0f;
    gCurrentPlayer->z_position = D_global_asm_807F6000[hashTableLookup(gCurrentPlayer->unk10C)].z_position;
    gCurrentPlayer->x_rotation = 0;
    gCurrentPlayer->z_rotation = 0;
    playCutscene(gCurrentPlayer, 0, 1);
    slotQueueUpdate(0, 1, 0);
}

void playerStateEnterSlideSlope(void) {
    PlayerAdditionalActorData *temp_v0; // TODO: Probably not a PaaD
    s16 phi_v0;

    temp_v0 = extra_player_info_pointer->unk104->additional_actor_data;
    temp_v0->unkAC |= 4;
    gCurrentPlayer->control_state = 0x6D;
    gCurrentPlayer->control_state_progress = 0;
    playActorAnimation(gCurrentPlayer, 0);
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk4C = -1;
    gCurrentPlayer->object_properties_bitfield &= -2;
    if (current_map == MAP_GALLEON_SEAL_RACE) {
        gCurrentPlayer->noclip_byte = 1;
    }
    extra_player_info_pointer->vehicle_actor_pointer = character_change_array[cc_player_index].unk2A0;
    controllerAnimSetStateIfChanged(gCurrentPlayer, gCurrentPlayer->unk58 == ACTOR_DK ? 0x53 : 0x1C7, 0, 0);
}

void playerStateEnterFrozen(void) {
    Actor *vehicle;

    gCurrentPlayer->control_state = 0x75;
    gCurrentPlayer->control_state_progress = 0;
    playActorAnimation(gCurrentPlayer, 0);
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk4C = -1;
    gCurrentPlayer->object_properties_bitfield &= -2;
    extra_player_info_pointer->vehicle_actor_pointer = character_change_array[cc_player_index].unk2A0;
    vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    moveAndScaleActorToAnother(gCurrentPlayer, vehicle, vehicle->animation_state->scale_x);
    gCurrentPlayer->noclip_byte = 1;
    controllerAnimSetStateIfChanged(gCurrentPlayer, 0x22A, 0, 0);
}

void playerStateEnterState3C(void) {
    extra_player_info_pointer->unk12 = D_global_asm_807539EC[D_global_asm_807FD584];
    extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
    extra_player_info_pointer->unk10 = D_global_asm_807539DC[D_global_asm_807FD584];
    gCurrentActorPointer->control_state = 0x4F;
    gCurrentActorPointer->control_state_progress = 1;
    if (gCurrentActorPointer->y_velocity > 0.0f) {
        gCurrentActorPointer->y_velocity = 0.0f;
    }
    playAnimation(gCurrentActorPointer, 0x36);
    controllerAnimSetStateRemap(gCurrentActorPointer, 0x31, 0, 8.0f);
    scriptSetActorRampTarget(gCurrentActorPointer, 0.5f, 0);
}

// doable, stack
#if !defined(NONMATCHING) || defined(NMOFF_playerStateEnterWaterFromAir)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_EFDC0/playerStateEnterWaterFromAir.s")
#else
// C: imported/global_asm/playerStateEnterWaterFromAir.c (tools/import_fn.py)
#endif

extern s16 D_global_asm_807538D8[];
extern s16 D_global_asm_807538E8[];
extern s16 D_global_asm_807538F8[];
extern s16 D_global_asm_807539FC[];
extern f32 D_global_asm_80753A5C[];
extern f32 D_global_asm_80753988[];
extern s16 D_global_asm_8075388C[];

/*
// TODO: Doable, progress made, stack is still too big and there's a bunch of issues in the bottom half of the function
void playerStateEnterWaterFromAir(void) {
    f32 temp_f12;
    f32 var_f14;
    f32 var_f20;
    f32 var_f2;

    playerThrowHeldActor(gCurrentPlayer);
    var_f20 = ABS(D_global_asm_80753A5C[D_global_asm_807FD584]);
    var_f2 = gCurrentPlayer->unkA0 - gCurrentPlayer->unkAC;
    if (D_global_asm_807538D8[D_global_asm_807FD584] < var_f2) {
        var_f2 = D_global_asm_807538D8[D_global_asm_807FD584];
    }
    temp_f12 = D_global_asm_807538F8[D_global_asm_807FD584] - D_global_asm_807538E8[D_global_asm_807FD584];
    temp_f12 *= (var_f2 / D_global_asm_807538D8[D_global_asm_807FD584]);
    temp_f12 += D_global_asm_807538E8[D_global_asm_807FD584];
    temp_f12 -= ((gCurrentPlayer->unkAC - D_global_asm_8075388C[D_global_asm_807FD584]) - gCurrentPlayer->y_position);
    temp_f12 *= 40.0f;
    if (temp_f12 > 0.0f) {
        var_f14 = gCurrentPlayer->y_velocity * (0.5 + ((40.0f * var_f2) / (2.0f * (D_global_asm_807538D8[D_global_asm_807FD584] * 40.0f))));
        var_f20 = MAX((var_f14 * var_f14) / (2.0f * temp_f12), var_f20);
    } else {
        var_f14 = 0.0f;
    }
    gCurrentPlayer->y_velocity = var_f14;
    extra_player_info_pointer->unk1C = var_f20;
    extra_player_info_pointer->unk10 = 0;
    extra_player_info_pointer->unk30 = D_global_asm_80753250[D_global_asm_807FD584];
    gCurrentActorPointer->unkB8 = MIN(gCurrentActorPointer->unkB8, D_global_asm_80753988[D_global_asm_807FD584]);
    gCurrentPlayer->control_state = 0x4E;
    gCurrentPlayer->control_state_progress = 0;
    playAnimation(gCurrentActorPointer, 0x35);
    extra_player_info_pointer->unk48 = D_global_asm_807539FC[D_global_asm_807FD584];
}
*/

void playerStateEnterWaterJump(void) {
    gCurrentPlayer->control_state = 0x51;
    gCurrentPlayer->control_state_progress = 0;
    extra_player_info_pointer->unk54 = D_global_asm_80753908[D_global_asm_807FD584];
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk38 = D_global_asm_807531FC[D_global_asm_807FD584];
    extra_player_info_pointer->unk2C = D_global_asm_80753924[D_global_asm_807FD584];
    extra_player_info_pointer->unk30 = D_global_asm_80753940[D_global_asm_807FD584];
    playAnimation(gCurrentPlayer, 0x3E);
    scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 0);
    extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
}

void playerStateEnterSwimExit(void) {
    gCurrentPlayer->control_state = 0x50;
    gCurrentPlayer->control_state_progress = 0;
    gCurrentActorPointer->y_velocity = -10.0f;
    extra_player_info_pointer->unk50 = 0;
    if (gCurrentActorPointer->unkB8 < D_global_asm_807531C4[D_global_asm_807FD584]) {
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unkB8;
    } else {
        gCurrentActorPointer->unkB8 = D_global_asm_807531C4[D_global_asm_807FD584];
    }
    extra_player_info_pointer->unk38 = D_global_asm_807531FC[D_global_asm_807FD584];
    playAnimation(gCurrentPlayer, 0x3C);
}

extern Actor *D_global_asm_807FBB90;

void playerStateEnterHoldPickup(void) {
    extra_player_info_pointer->unk1B0 = D_global_asm_807FBB90;
    extra_player_info_pointer->unk1B4 = extra_player_info_pointer->unk1B0->unk54;
    switch ((u32)extra_player_info_pointer->unk1B0->unk58) {
        case 0x3D:
        case 0x3F:
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x55:
        case 0x82:
            playActorAnimation(gCurrentPlayer, 0x1C8);
            break;
        default:
            playAnimation(gCurrentPlayer, 0x2B);
            break;
    }
    gCurrentPlayer->control_state = 0x47;
    gCurrentPlayer->control_state_progress = 0;
}

void playerStateEnterGroundImpact(void) {
    playAnimation(gCurrentPlayer, 8);
    scriptSetActorRampTarget(gCurrentPlayer, 1.0f, 0);
    controllerAnimSetStateRemap(gCurrentPlayer, 0x2E, 0, 6.0f);
    gCurrentPlayer->control_state = 0x46;
    gCurrentPlayer->control_state_progress = 0;
    extra_player_info_pointer->unk38 = D_global_asm_807534E4[D_global_asm_807FD584];
    extra_player_info_pointer->unk2C = D_global_asm_80753500[D_global_asm_807FD584];
    extra_player_info_pointer->unk48 = D_global_asm_8075351C[D_global_asm_807FD584];
    extra_player_info_pointer->unk4C = -1;
}

void playerStateEnterAction24(void) {
    gCurrentActorPointer->control_state = 0x24;
    gCurrentActorPointer->control_state_progress = 0;
    playActorAnimation(gCurrentActorPointer, 0x1B2);
    extra_player_info_pointer->unkC8 = 0x32;
}

void playerStateEnterLedgeHang(void) {
    f32 phi_f0;

    if (character_change_array[cc_player_index].unk2C0 == 1) {
        phi_f0 = D_global_asm_80753D70[D_global_asm_807FD584];
    } else {
        phi_f0 = D_global_asm_80753D8C[D_global_asm_807FD584];
    }
    gCurrentPlayer->control_state = 0x5B;
    gCurrentPlayer->control_state_progress = 0;
    extra_player_info_pointer->unk10C = phi_f0;
    gCurrentPlayer->y_position = extra_player_info_pointer->unkF0_f32 - extra_player_info_pointer->unk10C;
    gCurrentPlayer->unkEE = gCurrentPlayer->unkF4 + 0x14;
    gCurrentPlayer->y_velocity = 0.0f;
    playAnimation(gCurrentPlayer, 0x75);
    actorScriptExecute(gCurrentPlayer);
}

void playerStateEnterSwingHang(void) {
    gCurrentPlayer->unk6A |= 0x40;
    gCurrentPlayer->unk64 &= -0x2001;
    gCurrentPlayer->control_state = 0x57;
    gCurrentPlayer->control_state_progress = 0;
    playAnimation(gCurrentPlayer, 0x69);
    actorScriptExecute(gCurrentPlayer);
}

void playerStateEnterMapPathHang(void) {
    void *sp1C = extra_player_info_pointer->unk104->additional_actor_data;
    gCurrentPlayer->unk6A |= 0x40;
    gCurrentPlayer->unk64 &= -0x2001;
    gCurrentPlayer->control_state = 0x59;
    gCurrentPlayer->control_state_progress = 0;
    playAnimation(gCurrentPlayer, 0x70);
    actorScriptExecute(gCurrentPlayer);
    camStartBlendRamp(sp1C, 0x14);
}

void playerStateEnterState17(void) {
    void *temp_a2;

    temp_a2 = extra_player_info_pointer->unk104->additional_actor_data;
    gCurrentActorPointer->control_state = 0x17;
    gCurrentActorPointer->control_state_progress = 0;
    if ((D_global_asm_807FBB68 & 2) != 0) {
        extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584] * 1.3;
    } else {
        extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584];
    }
    gCurrentPlayer->unkB8 = extra_player_info_pointer->unk124;
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk3C = 0xA;
    playAnimation(gCurrentActorPointer, 0x10);
    camStartBlendRamp(temp_a2, 0x14);
}

void playerStateTakeHitAndDamage(void) {
    if (playerCanTakeHit(gCurrentPlayer)) {
        playerTakeDamage(D_global_asm_807FBB68 & 2 ? 0 : 1);
    }
}

void playerStateEnterState10(void) {
    if ((cc_number_of_players >= 2) || (gCurrentPlayer->unk58 != ACTOR_CHUNKY) || (character_change_array[cc_player_index].unk2C0 == 1)) {
        gCurrentPlayer->y_velocity = 260.0f;
        setYAccelerationFrom80753578();
        extra_player_info_pointer->unk50 = 0;
        extra_player_info_pointer->unk48 = 0x64;
        playAnimation(gCurrentPlayer, 0x1F);
        scriptSetActorRampTarget(gCurrentPlayer, 1.0f, 0);
        gCurrentPlayer->control_state = 0x30;
        gCurrentPlayer->control_state_progress = 0;
        playerDropHeldActor(gCurrentPlayer);
    }
}

void playerStateEnterState11(void) {
    gCurrentPlayer->y_velocity = 260.0f;
    setYAccelerationFrom80753578();
    extra_player_info_pointer->unk50 = 0;
    playAnimation(gCurrentPlayer, 0x20);
    scriptSetActorRampTarget(gCurrentPlayer, 1.0f, 0);
    gCurrentPlayer->control_state = 0x30;
    gCurrentPlayer->control_state_progress = 0;
    playerDropHeldActor(gCurrentPlayer);
}

void playerStateEnterState12(void) {
    f32 temp_f0;

    extra_player_info_pointer->unk50 = D_global_asm_807537FC[D_global_asm_807FD584];
    extra_player_info_pointer->unk68 += D_global_asm_8075383C[D_global_asm_807FD584];
    temp_f0 = D_global_asm_8075384C[D_global_asm_807FD584];
    if (temp_f0 < extra_player_info_pointer->unk68) {
        extra_player_info_pointer->unk68 = temp_f0;
    }
    gCurrentPlayer->y_velocity = 0.0f;
    extra_player_info_pointer->unk50 = 0;
}

void playerStateEnterState29(void) {
    if ((gCurrentActorPointer->control_state != 2) && (current_character_index[cc_player_index] == 6)) {
        gCurrentActorPointer->control_state = 0x29;
        gCurrentActorPointer->control_state_progress = 0;
        playAnimation(gCurrentActorPointer, 0x3F);
        extra_player_info_pointer->unk64 = 0;
        extra_player_info_pointer->unk68 = D_global_asm_8075380C[D_global_asm_807FD584];
    }
}

void playerStateEnterLaunchWait(void) {
    Actor *temp_v0;

    playerClearCarriedItemState();
    playerThrowHeldActor(gCurrentPlayer);
    extra_player_info_pointer->unk8C = 0;
    playerKongHolsterGun(gCurrentActorPointer);
    sfxStopSlotSound(gCurrentActorPointer, 0);
    sfxStopSlotSound(gCurrentActorPointer, 1);
    playAnimation(gCurrentPlayer, 0x21);
    temp_v0 = character_change_array[cc_player_index].unk2A0;
    if (temp_v0) {
        extra_player_info_pointer->unkBC = temp_v0->unk58;
        extra_player_info_pointer->unkBE = actorListFindIdByActor(character_change_array[cc_player_index].unk2A0);
    } else {
        extra_player_info_pointer->unkBC = 0;
        extra_player_info_pointer->unkBE = -1;
    }
    if (gCurrentActorPointer->unk6A & 4) {
        gCurrentPlayer->control_state = 0x43;
        gCurrentPlayer->control_state_progress = 0;
    } else {
        gCurrentPlayer->control_state = 0x42;
        gCurrentPlayer->control_state_progress = 0;
    }
}

// TODO: Could use some cleanup, can we use ABS? Can we use a temp var for vehicle?
void playerStateDamageTargetCheck(void) {
    f32 phi_f2;
    f32 phi_f2_2;
    f32 phi_f2_3;
    f32 phi_f8;
    f32 phi_f2_4;
    f32 phi_f2_5;

    if (extra_player_info_pointer->vehicle_actor_pointer->unkB8 >= 0.0f) {
        behaviourAddSlotQueueValueB(3);
    }
    if (character_change_array[cc_player_index].unk2A0) {
        if (character_change_array[cc_player_index].unk2A0->unkB8 != 0.0f) {
            if (character_change_array[cc_player_index].unk2A0->unkB8 > 0.0f) {
                phi_f2_4 = character_change_array[cc_player_index].unk2A0->unkB8;
            } else {
                phi_f2_4 = -character_change_array[cc_player_index].unk2A0->unkB8;
            }
            extra_player_info_pointer->vehicle_actor_pointer->unkB8 = 2.0 * phi_f2_4;
        } else {
            if (extra_player_info_pointer->vehicle_actor_pointer->unkB8 > 0.0f) {
                phi_f2 = extra_player_info_pointer->vehicle_actor_pointer->unkB8;
            } else {
                phi_f2 = -extra_player_info_pointer->vehicle_actor_pointer->unkB8;
            }
            if (phi_f2 < 50.0f) {
                extra_player_info_pointer->vehicle_actor_pointer->unkB8 = -50.0f;
            } else {
                if (extra_player_info_pointer->vehicle_actor_pointer->unkB8 > 0.0f) {
                    phi_f2_2 = extra_player_info_pointer->vehicle_actor_pointer->unkB8;
                } else {
                    phi_f2_2 = -extra_player_info_pointer->vehicle_actor_pointer->unkB8;
                }
                extra_player_info_pointer->vehicle_actor_pointer->unkB8 = -phi_f2_2;
            }
        }
    } else {
        if (extra_player_info_pointer->vehicle_actor_pointer->unkB8 > 0.0f) {
            phi_f2_3 = extra_player_info_pointer->vehicle_actor_pointer->unkB8;
        } else {
            phi_f2_3 = -extra_player_info_pointer->vehicle_actor_pointer->unkB8;
        }
        if (phi_f2_3 < 50.0f) {
            extra_player_info_pointer->vehicle_actor_pointer->unkB8 = -50.0f;
        } else {
            if (extra_player_info_pointer->vehicle_actor_pointer->unkB8 > 0.0f) {
                phi_f2_5 = extra_player_info_pointer->vehicle_actor_pointer->unkB8;
            } else {
                phi_f2_5 = -extra_player_info_pointer->vehicle_actor_pointer->unkB8;
            }
            extra_player_info_pointer->vehicle_actor_pointer->unkB8 = -phi_f2_5;
        }
    }
    playActorAnimation(extra_player_info_pointer->vehicle_actor_pointer, 0x292);
    if (gCurrentPlayer->control_state != 9) {
        playAnimation(gCurrentPlayer, 0x83);
    }
}

void playerStateDamageCheck4(void) {
    if (extra_player_info_pointer->unkD4 == 0) {
        playerClearCarriedItemState();
        behaviourAddSlotQueueValueB(3);
        switch (current_character_index[cc_player_index]) {
            case 3:
                playSoundAtActorPosition(gCurrentPlayer, 0xB9, 0xFF, 0x7F, 0x14);
                break;
            case 2:
                playSoundAtActorPosition(gCurrentPlayer, 0xD2, 0xFF, 0x7F, 0x14);
                break;
        }
        extra_player_info_pointer->unkD4 = D_global_asm_807530B0[D_global_asm_807FD584];
        gCurrentPlayer->unkB8 /= 2;
    }
}

void playerStatePlayFirstAnimalCutscene(u16 actorBehaviourIndex) {
    u16 flagIndex;
    s16 sp24;

    switch (actorBehaviourIndex) {
        case ACTOR_RAMBI_CRATE:
            // Rambi First Time Text (FTT)
            flagIndex = PERMFLAG_CUTSCENE_RAMBI_FTCS;
            sp24 = 0x23;
            break;
        case 0x81: // TODO: ACTOR_ENGUARDE_CRATE
            // Enguarde First Time Text (FTT)
            flagIndex = PERMFLAG_CUTSCENE_ENGUARDE_FTCS;
            sp24 = 0x24;
            break;
    }
    if (!isFlagSet(flagIndex, FLAG_TYPE_PERMANENT)) {
        if (actorBehaviourIndex == 0x81) { // TODO: ACTOR_ENGUARDE_CRATE
            gCurrentPlayer->unkB8 = 0.0f;
        }
        playCutscene(NULL, sp24, 5);
        setFlag(flagIndex, TRUE, FLAG_TYPE_PERMANENT);
    }
}

void playerStatePlayFirstUseCutscene(Actor *arg0) {
    u16 flagIndex;
    u16 actorBehaviourIndex;
    s32 spawnerID;

    actorBehaviourIndex = arg0->unk58;
    spawnerID = actorListFindIdByActor(arg0); // getSpawnerID(actor)

    switch (current_map) {
        case MAP_FACTORY:
            if (spawnerID == 0x11) {
                return;
            }
            break;
        case MAP_FUNGI:
            if (spawnerID == 0x17) {
                return;
            }
    }

    switch (actorBehaviourIndex) {
        case ACTOR_HUNKY_CHUNKY_BARREL:
            flagIndex = PERMFLAG_CUTSCENE_HUNKY_CHUNKY_FTCS; // Hunky Chunky First Time Text
            break;
        case ACTOR_MINI_MONKEY_BARREL:
            flagIndex = PERMFLAG_CUTSCENE_MINI_MONKEY_FTCS; // Mini Monkey First Time Text
            break;
        case ACTOR_STRONG_KONG_BARREL:
            flagIndex = PERMFLAG_CUTSCENE_STRONG_KONG_FTCS; // Strong Kong First Time Text
            break;
        case ACTOR_ORANGSTAND_SPRINT_BARREL:
            flagIndex = PERMFLAG_CUTSCENE_ORANGSTAND_SPRINT_FTCS; // Orangstand Sprint First Time Text
            break;
        default:
            return;
    }

    if (!isFlagSet(flagIndex, FLAG_TYPE_PERMANENT)) {
        playCutscene(NULL, 0x16, 5);
        setFlag(flagIndex, TRUE, FLAG_TYPE_PERMANENT);
    }
}

void playerSetKongByActorType(s16 arg0);
void playerSetSizeMode(Actor *, u8);


void playerStateSetLaunchVelocity(void) {
    u8 sp27;
    Actor* var_a0;
    CharacterChange* var_t7;
    enum actors_e temp_a1;
    s32 temp_v0;
    s32 var_v0;

    sp27 = FALSE;
    gCurrentPlayer->unkB8 = extra_player_info_pointer->unk6C;
    gCurrentPlayer->unkEE = extra_player_info_pointer->unk70;
    gCurrentPlayer->y_rotation = extra_player_info_pointer->unk70;
    gCurrentPlayer->y_velocity = extra_player_info_pointer->unk74;
    scriptSetActorRampTarget(gCurrentPlayer, 1.0f, 0.0f);
    if (character_change_array[cc_player_index].unk2A0 == NULL) {
        gCurrentPlayer->control_state = 0x44;
        gCurrentPlayer->control_state_progress = 0;
        playAnimation(gCurrentPlayer, 0x22);
        extra_player_info_pointer->unk50 = 0x14;
        setYAccelerationFrom80753578();
    } else {
        switch ((u32) character_change_array[cc_player_index].unk2A0->unk58) {
        case 0x17:
        case 0xA7:
            gCurrentPlayer->control_state = 0x45;
            gCurrentPlayer->control_state_progress = 0;
            playAnimation(gCurrentPlayer, 0x22);
            extra_player_info_pointer->unk50 = 0x14;
            setYAccelerationFrom80753578();
            break;
        case 0x11:
            gCurrentPlayer->control_state = 0x44;
            gCurrentPlayer->control_state_progress = 0;
            playAnimation(gCurrentPlayer, 0x22);
            extra_player_info_pointer->unk50 = 0x14;
            setYAccelerationFrom80753578();
            break;
        case 0x1C:
        case 0x6B:
        case 0x86:
            if (actorFindByType(0x25U) != NULL) {
                gCurrentPlayer->control_state = 0x63;
                gCurrentPlayer->control_state_progress = 0;
                playActorAnimation(gCurrentPlayer, 0x7D);
                gCurrentPlayer->unkB8 = 0.0f;
                extra_player_info_pointer->unk38 = 300.0f;
                sp27 = TRUE;
                slotQueueUpdate(5, 1U, 0);
                break;
            }
        case 0x62:
        case 0x88:
        case 0x89:
            actorSetInteractionTimer(gCurrentPlayer);
            playerEnterFall(gCurrentActorPointer);
            setYAccelerationFrom80753578();
            break;
        case 0x19:
        case 0x28:
        case 0x60:
            if (character_change_array[cc_player_index].unk2A0->unk58 == ACTOR_MINI_MONKEY_BARREL) {
                var_v0 = 0;
            } else {
                var_v0 = 2;
            }
            playerSetSizeMode(gCurrentPlayer, var_v0);
            if (gCurrentPlayer->unk58 == ACTOR_CHUNKY) {
                gCurrentPlayer->object_properties_bitfield &= 0xFFFF7FFF;
            } else {
                gCurrentPlayer->object_properties_bitfield |= 0x8000;
            }
            playerResumeLocomotion(gCurrentPlayer);
            break;
        case 0x39:
            extra_player_info_pointer->unk1F0 |= 0x10;
            gCurrentPlayer->object_properties_bitfield &= 0xFFFF7FFF;
            gCurrentPlayer->shadow_opacity = 0x7F;
            effectSpawnActorOrbitParticles(gCurrentPlayer);
            playerEnterFall(gCurrentActorPointer);
            setYAccelerationFrom80753578();
            break;
        case 0x38:
            extra_player_info_pointer->unk1F0 |= 0x20;
            gCurrentPlayer->control_state = 0x41;
            gCurrentPlayer->control_state_progress = 0;
            playActorAnimation(gCurrentPlayer, 0x156);
            gCurrentPlayer->unkB8 = 0.0f;
            extra_player_info_pointer->unk50 = 4;
            playerSetTerminalVelocity5B0();
            break;
        case 0x31:
            gCurrentPlayer->control_state = 0x63;
            gCurrentPlayer->control_state_progress = 0;
            playActorAnimation(gCurrentPlayer, 0x7D);
            gCurrentPlayer->unkB8 = 0.0f;
            extra_player_info_pointer->unk38 = 300.0f;
            break;
        case 0x12:
        case 0x81:
            extra_player_info_pointer->unk1EE = (s16) gCurrentPlayer->unk58;
            if (character_change_array[cc_player_index].unk2A0->unk58 == ACTOR_RAMBI_CRATE) {
                playerSetKongByActorType(8);
                gCurrentPlayer->control_state = 0xC;
                gCurrentPlayer->control_state_progress = 0;
                playAnimation(gCurrentPlayer, 9);
                gCurrentPlayer->unkB8 = 0.0f;
            } else {
                playerSetKongByActorType(9);
                if (gCurrentPlayer->unkAC < gCurrentPlayer->position.f[1]) {
                    gCurrentPlayer->control_state = 0x82;
                    gCurrentPlayer->control_state_progress = 0;
                } else {
                    gCurrentPlayer->control_state = 0x7F;
                    gCurrentPlayer->control_state_progress = 0;
                }
                playActorAnimation(gCurrentPlayer, 0x317);
                gCurrentPlayer->unkB8 = 100.0f;
            }
            extra_player_info_pointer->unk50 = 4;
            playerSetTerminalVelocity5B0();
            playerStatePlayFirstAnimalCutscene(character_change_array[cc_player_index].unk2A0->unk58);
            break;
        case 0x84:
            temp_v0 = playerGetResolvedKongId(cc_player_index);
            if (temp_v0 != current_character_index[cc_player_index]) {
                playerSetKongByActorType(temp_v0 + 2);
            }
            actorSpawnChildActor(gCurrentPlayer);
            break;
        }
    }
    if (((character_change_array[cc_player_index].unk2A0) && (character_change_array[cc_player_index].unk2A0->unk58 == ACTOR_ROCKETBARREL)) || (sp27)) {
        if (D_global_asm_807FD568->weapon & 1) {
            if (extra_player_info_pointer->unk8C != 0) {
                extra_player_info_pointer->unk1F4 |= 4;
            } else {
                extra_player_info_pointer->unk1F4 &= ~4;
            }
            extra_player_info_pointer->unk8C = 1;
            playerKongDrawGun(gCurrentPlayer);
        }
    } else {
        playerKongHolsterGun(gCurrentActorPointer);
    }
    if (character_change_array[cc_player_index].unk2A0) {
        playerStatePlayFirstUseCutscene(character_change_array[cc_player_index].unk2A0);
    }
    if ((gCurrentPlayer->unk6A & 4) && (character_change_array[cc_player_index].unk2A0->unk58 != ACTOR_CRATE_ENGUARDE)) {
        extra_player_info_pointer->unk12 = D_global_asm_807539EC[D_global_asm_807FD584];
        extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
        extra_player_info_pointer->unk10 = D_global_asm_807539DC[D_global_asm_807FD584] * 0.5;
        gCurrentActorPointer->control_state = 0x4F;
        gCurrentActorPointer->control_state_progress = 1;
        if (gCurrentActorPointer->y_velocity > 0.0f) {
            gCurrentActorPointer->y_velocity = 0.0f;
        }
        playAnimation(gCurrentActorPointer, 0x36);
        controllerAnimSetStateRemap(gCurrentActorPointer, 0x31, 0.0f, 8.0f);
        scriptSetActorRampTarget(gCurrentActorPointer, 0.5f, 0.0f);
    }
}

void playerRevertToSavedKong(void) {
    playerSetKongByActorType(extra_player_info_pointer->unk1EE);
    playerResumeLocomotion(gCurrentPlayer);
}

void playerStateThrowHeldActorAndResume(void) {
    playerThrowHeldActor(gCurrentPlayer);
    gCurrentPlayer->control_state = 0x55;
    gCurrentPlayer->control_state_progress = 0;
}

void playerStateThrowHeldActorWithScript(void) {
    playerThrowHeldActor(gCurrentPlayer);
    gCurrentPlayer->control_state = 0x56;
    gCurrentPlayer->control_state_progress = 0;
    playAnimation(gCurrentPlayer, 0x87);
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk38 = 0.0f;
    extra_player_info_pointer->vehicle_actor_pointer = character_change_array[cc_player_index].unk2A0;
}

void playerStateEnterDamageTake(void) {
    if (playerCanTakeHit(gCurrentPlayer)) {
        playerClearCarriedItemState();
        if (playerAddHealthDelta(cc_player_index, -1)) {
            if (gCurrentPlayer->unk6A & 4) {
                playAnimation(gCurrentPlayer, 0x29);
            } else {
                playAnimation(gCurrentPlayer, 0x27);
            }
            gCurrentPlayer->control_state = 0x36;
            gCurrentPlayer->control_state_progress = 0;
        }
        extra_player_info_pointer->unkD4 = D_global_asm_807530B0[D_global_asm_807FD584];
    }
}

void playerStateEnterLongFall(void) {
    if (extra_player_info_pointer->unk1AC != 0) {
        actorAppendLaunch(gCurrentActorPointer,
                      extra_player_info_pointer->unk1AC,
                      gCurrentPlayer->y_rotation,
                      gCurrentActorPointer->y_velocity,
                      gCurrentActorPointer->unkB8);
        extra_player_info_pointer->unk1AC = 0;
        extra_player_info_pointer->unk1B0 = 0;
    }
    playerClearCarriedItemState();
    playAnimation(gCurrentActorPointer, 0x1C);
    gCurrentPlayer->control_state = 0x20;
    gCurrentPlayer->control_state_progress = 0;
}

void playerStateEnterFellOut(void) {
    playerClearCarriedItemState();
    playAnimation(gCurrentActorPointer, 0x1C);
    gCurrentPlayer->control_state = 0x21;
    gCurrentPlayer->control_state_progress = 0;
}

void playerStateDamageSelector(void) {
    s32 sp24;
    s8 phi_a1;

    sp24 = TRUE;
    if (playerCanTakeHit(gCurrentPlayer)) {
        phi_a1 = -1;
        playerClearCarriedItemState();
        if (character_change_array[cc_player_index].unk2A0 && character_change_array[cc_player_index].unk2A0->unk58 == ACTOR_KOSHA) {
            phi_a1 = -2;
        }
        if (playerAddHealthDelta(cc_player_index, phi_a1)) {
            sp24 = FALSE;
            if (gCurrentPlayer->unk6A & 4) {
                playAnimation(gCurrentPlayer, 0x29);
            } else {
                playAnimation(gCurrentPlayer, 0x27);
            }
            gCurrentPlayer->control_state = 0x36;
            gCurrentPlayer->control_state_progress = 0;
        } else {
            playSoundAtActorPosition(gCurrentActorPointer, 0x16, 0xFF, 0x7F, 0);
            playAnimation(gCurrentActorPointer, 0x1E);
            gCurrentActorPointer->control_state = 0x20;
            gCurrentActorPointer->control_state_progress = 1;
        }
    }
    if ((extra_player_info_pointer->unkD4 == 0) && (cc_number_of_players < 2)) {
        extra_player_info_pointer->unkD4 = D_global_asm_807530B0[D_global_asm_807FD584];
    }
    if (sp24) {
        camStartShake(extra_player_info_pointer->unk104, 0x14, 0x14);
    }
}

void playerTakeFallDamage(void) {
    s32 sp24;

    sp24 = TRUE;
    playerClearCarriedItemState();
    if (playerCanTakeHit(gCurrentPlayer) && playerAddHealthDelta(cc_player_index, -1)) {
        sp24 = FALSE;
        if ((gCurrentPlayer->unk6A & 4) != 0) {
            playAnimation(gCurrentPlayer, 0x29);
        } else {
            playAnimation(gCurrentPlayer, 0x27);
        }
        gCurrentPlayer->control_state = 0x36;
        gCurrentPlayer->control_state_progress = 0;
    } else {
        playSoundAtActorPosition(gCurrentActorPointer, 0x16, 0xFF, 0x7F, 0);
        playAnimation(gCurrentActorPointer, 0x1E);
        gCurrentActorPointer->control_state = 0x20;
        gCurrentActorPointer->control_state_progress = 1;
    }
    if ((extra_player_info_pointer->unkD4 == 0) && (cc_number_of_players < 2)) {
        extra_player_info_pointer->unkD4 = D_global_asm_807530B0[D_global_asm_807FD584];
    }
    if (sp24) {
        camStartShake(extra_player_info_pointer->unk104, 0x14, 0x14);
    }
}

void playerStateStopSfxAndClearCarried(void) {
    playerClearCarriedItemState();
    sfxStopChannel(0x6B, 0);
    gCurrentActorPointer->unk168 = character_change_array[cc_player_index].unk2A8;
    playAnimation(gCurrentActorPointer, 0x1D);
    gCurrentPlayer->control_state = 0x6F;
    gCurrentPlayer->control_state_progress = 0;
}

void playerStateEnterFallAndSetGravity(void) {
    setYAccelerationFrom80753578();
    playerEnterFall(gCurrentActorPointer);
}

void playerStateEnterWarpPad(void) {
    playerThrowHeldActor(gCurrentPlayer);
    playAnimation(gCurrentPlayer, 0x32);
    gCurrentPlayer->control_state = 0x52;
    gCurrentPlayer->control_state_progress = 0;
}

void playerStateEnterFadeWarp(void) {
    playerThrowHeldActor(gCurrentPlayer);
    playAnimation(gCurrentPlayer, 0x86);
    gCurrentPlayer->control_state = 0x53;
    gCurrentPlayer->control_state_progress = 0;
}

void playerStateEnterWarpShrink(void) {
    playerThrowHeldActor(gCurrentPlayer);
    playerResumeLocomotion(gCurrentPlayer);
    gCurrentPlayer->control_state = 0x54;
    gCurrentPlayer->control_state_progress = 0;
}

void playerStateDamageCheck(void) {
    if (playerCanTakeHit(gCurrentPlayer)) {
        if ((current_map != MAP_CAVES_BEETLE_RACE) && (current_map != MAP_AZTEC_BEETLE_RACE)) {
            playerTakeDamage(0x40);
        } else {
            PlayerAdditionalActorData *PaaD = extra_player_info_pointer->vehicle_actor_pointer->PaaD;
            PaaD->unk45 = 1;
        }
    }
}

void playerTakeQueuedDamage(void) {
    if (playerCanTakeHit(gCurrentPlayer)) {
        playerTakeDamage(D_global_asm_807FD6F2);
        setYAccelerationFrom80753578();
    }
}

void playerStateCutsceneDamageCheck(void) {
    if (D_global_asm_807FBB68 & 2) {
        playerKongClearFlagsByActorType(gCurrentPlayer);
        sfxStopChannel(0xC, 0);
    }
    if ((playerCanTakeHit(gCurrentPlayer)) && (((D_global_asm_807FBB68 & 2) == 0) || !camIsCutsceneActive())) {
        playerTakeDamage(1);
        setYAccelerationFrom80753578();
    }
}

void playerStateDamageCheck5(void) {
    if (playerCanTakeHit(gCurrentPlayer)) {
        extra_player_info_pointer->unkDC = character_change_array[cc_player_index].unk2A0;
        if (!character_change_array[cc_player_index].unk2A0) {
            actorSpawnAttachment(gCurrentPlayer, 3.2f);
        }
        playerTakeDamage(1);
        setYAccelerationFrom80753578();
        actorAppendActiveCallback8();
    }
}

void playerStateTakeDamageAndDrop(void) {
    if (playerCanTakeHit(gCurrentPlayer)) {
        extra_player_info_pointer->unkDC = character_change_array[cc_player_index].unk2A0;
        playerTakeDamage(1);
        setYAccelerationFrom80753578();
    }
}

void playerStateDamageCheck2(void) {
    if (playerCanTakeHit(gCurrentActorPointer)) {
        extra_player_info_pointer->unkDC = character_change_array[cc_player_index].unk2A0;
        gCurrentActorPointer->noclip_byte = 1;
        gCurrentActorPointer->control_state = 0x34;
        gCurrentActorPointer->control_state_progress = 0;
        playActorAnimation(gCurrentActorPointer, 0);
        playerAddHealthDelta(cc_player_index, -0x40);
        setYAccelerationFrom80753578();
        scriptSetActorRampTarget(gCurrentActorPointer, 0, 0);
    }
}

void playerStateDamageCheck3(void) {
    s32 phi_v0;

    if (playerCanTakeHit(gCurrentPlayer)) {
        extra_player_info_pointer->unkDC = character_change_array[cc_player_index].unk2A0;
        phi_v0 = 1;
        if (extra_player_info_pointer->unkDC && (extra_player_info_pointer->unkDC->unk58 == ACTOR_KOSHA)) {
            phi_v0 = 2;
        }
        playerTakeDamage(phi_v0);
    }
}

// Jumptable
// https://decomp.me/scratch/EzL1F
#if !defined(NONMATCHING) || defined(NMOFF_playerTakeDamage)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_EFDC0/playerTakeDamage.s")
#else
// C: imported/global_asm/playerTakeDamage.c (tools/import_fn.py)
#endif

void playerStateEnterDamageReaction(void) {
    PlayerAdditionalActorData *temp_v0_4;

    switch (gCurrentPlayer->control_state) {
        case 0x36:
        case 0x39:
        case 0x3A:
        case 0x71:
        case 0x73:
        case 0x74:
            break;
        default:
            playerClearCarriedItemState();
            gCurrentPlayer->object_properties_bitfield &= ~0x8000;
            playAnimation(gCurrentPlayer, 0x27);
            gCurrentPlayer->control_state = 0x39;
            gCurrentPlayer->control_state_progress = 0;
            extra_player_info_pointer->unk11C = 0x19;
            camSnapToTargetHeight(extra_player_info_pointer->unk104);
            if ((current_map != MAP_CAVES_BEETLE_RACE) && (current_map != MAP_AZTEC_BEETLE_RACE)) {
                playerAddHealthDelta(cc_player_index, -0x40);
                return;
            }
            // TODO: Which aaD type are they actually expecting here? VaaD, RaaD?
            temp_v0_4 = extra_player_info_pointer->vehicle_actor_pointer->PaaD;
            temp_v0_4->unk45 = 1;
            break;
    }
}

void playerStateEnterDamageReaction2(void) {
    if ((playerCanTakeHit(gCurrentPlayer) != 0) && (gCurrentPlayer->control_state != 0x3B) && !camIsCutsceneActive()) {
        playerClearCarriedItemState();
        playerDropHeldActor(gCurrentPlayer);
        gCurrentPlayer->noclip_byte = 1;
        playAnimation(gCurrentPlayer, 0x2A);
        gCurrentPlayer->control_state = 0x3B;
        gCurrentPlayer->control_state_progress = 0;
        playerAddHealthDelta(cc_player_index, -0x40);
        playCutscene(gCurrentPlayer, 0xB, 0x85);
        gCurrentPlayer->unkB8 = 0.0f;
    }
}

void playerStateSetCartDamage(void) {
    extra_player_info_pointer->unk1FC = 1;
}

void playerStateEnterBarrelBlast(void) {
    gCurrentActorPointer->control_state = 0x6A; // learning_gun
    gCurrentActorPointer->control_state_progress = 0;
}

typedef struct {
    u16 unk0[5];
} Struct8075D380;

const Struct8075D380 D_global_asm_8075D380 = {
    {
        0x000A,
        0x000B,
        0x000C,
        0x000D,
        0x000E,
    }
};

void playerStateSpawnParticles(void) {
    Struct8075D380 sp24;
    s32 temp; // TODO: wtf
    f32 scale;

    sp24 = D_global_asm_8075D380;
    scale = gCurrentPlayer->animation_state->scale_x;
    spawnActor(ACTOR_POTION, 0xB9);
    if (gCurrentPlayer->unk58 == ACTOR_DK) {
        scale *= 1.25;
    }
    moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentPlayer, scale);
    playActorAnimation(gLastSpawnedActor, sp24.unk0[current_character_index[extra_player_info_pointer->unk1A4]]);
    gLastSpawnedActor->object_properties_bitfield |= 0x40000000;
    playAnimation(gCurrentPlayer, 0x88);
    gCurrentActorPointer->control_state = 0x79;
    gCurrentActorPointer->control_state_progress = 0;
}

void playerStateStopChannelAndClearCarried(void) {
    sfxStopChannel(0x6B, 0);
    playerClearCarriedItemState();
    playerCheckAndResetCarriedActor(gCurrentPlayer);
    playerDropHeldActor(gCurrentPlayer);
    playAnimation(gCurrentPlayer, 0x5B);
    gCurrentPlayer->control_state = 0x70;
    gCurrentPlayer->control_state_progress = 0;
    if (gCurrentPlayer->unkFC) {
        gCurrentPlayer->y_rotation = mathAngleArcMidpoint(gCurrentPlayer->unkF4, gCurrentPlayer->unkF6);
    } else {
        gCurrentPlayer->y_rotation = mathAngleBetweenPoints2D(
            character_change_array[cc_player_index].look_at_eye_x,
            character_change_array[cc_player_index].look_at_eye_z,
            gCurrentPlayer->x_position,
            gCurrentPlayer->z_position
        );
    }
    camStartPathNearWall(gCurrentPlayer, 0x15, 0x1F, 5);
}

void playerStateDropHeldActor(void) {
    playerClearCarriedItemState();
    playerDropHeldActor(gCurrentPlayer);
    playerCheckAndResetCarriedActor(gCurrentPlayer);
    if (gCurrentPlayer->control_state != 0x6D) {
        playAnimation(gCurrentPlayer, 0x5B);
        gCurrentPlayer->control_state = 0x71;
        gCurrentPlayer->control_state_progress = 0;
    }
    gCurrentPlayer->y_rotation = mathAngleBetweenPoints2D(
        character_change_array[cc_player_index].look_at_eye_x,
        character_change_array[cc_player_index].look_at_eye_z,
        gCurrentPlayer->x_position,
        gCurrentPlayer->z_position
    );
    if (current_map == MAP_JAPES_ARMY_DILLO) {
        playCutscene(gCurrentPlayer, 2, 1);
        gCurrentPlayer->control_state_progress = 0xFF;
        extra_player_info_pointer->unk23C = 0xFFFF;
    } else {
        playCutscene(gCurrentPlayer, 5, 5);
        extra_player_info_pointer->unk23C = 0x64;
    }
}

void playerStateDropHeldActorAndScript(void) {
    playerClearCarriedItemState();
    playerDropHeldActor(gCurrentPlayer);
    playAnimation(gCurrentPlayer, 0x5B);
    gCurrentPlayer->control_state = 0x72;
    gCurrentPlayer->control_state_progress = 0;
    gCurrentPlayer->y_rotation = mathAngleBetweenPoints2D(
        character_change_array[cc_player_index].look_at_eye_x,
        character_change_array[cc_player_index].look_at_eye_z,
        gCurrentPlayer->x_position,
        gCurrentPlayer->z_position
    );
    playCutscene(gCurrentPlayer, 0x15, 5);
}

void playerStateDropHeldActorSetKong(void) {
    Actor *vehicle;

    playerSetKongByActorType(extra_player_info_pointer->unk1EE);
    playerDropHeldActor(gCurrentPlayer);
    playerClearCarriedItemState();
    gCurrentPlayer->noclip_byte = 1;
    if (gCurrentPlayer->control_state != 0x7D) {
        if (gCurrentPlayer->unk6A & 4) {
            playAnimation(gCurrentPlayer, 0x34);
        } else if (!(gCurrentPlayer->unk6A & 2)) {
            playAnimation(gCurrentPlayer, 0x5D);
        }
    }
    gCurrentPlayer->control_state = 0x73;
    gCurrentPlayer->control_state_progress = 0;
    vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (!vehicle || vehicle->unk58 != ACTOR_MINECART_BONUS) {
        gCurrentPlayer->y_rotation = mathAngleBetweenPoints2D(
            character_change_array[cc_player_index].look_at_eye_x,
            character_change_array[cc_player_index].look_at_eye_z,
            gCurrentPlayer->x_position,
            gCurrentPlayer->z_position
        );
    }
    gCurrentPlayer->y_velocity = 0.0f;
    extra_player_info_pointer->unk23C = 0x5A;
    setYAccelerationFrom80753578();
}

void playerStateDropHeldActorSetKong2(void) {
    Actor *vehicle;

    playerSetKongByActorType(extra_player_info_pointer->unk1EE);
    playerDropHeldActor(gCurrentPlayer);
    playerClearCarriedItemState();
    gCurrentPlayer->noclip_byte = 1;
    if (gCurrentPlayer->control_state != 0x7D) {
        if (gCurrentPlayer->unk6A & 4) {
            playAnimation(gCurrentPlayer, 0x34);
        } else if (!(gCurrentPlayer->unk6A & 2)) {
            playAnimation(gCurrentPlayer, 0x5C);
        }
    }
    gCurrentPlayer->control_state = 0x74;
    gCurrentPlayer->control_state_progress = 0;
    vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (!vehicle || vehicle->unk58 != ACTOR_MINECART_BONUS) {
        gCurrentPlayer->y_rotation = mathAngleBetweenPoints2D(
            character_change_array[cc_player_index].look_at_eye_x,
            character_change_array[cc_player_index].look_at_eye_z,
            gCurrentPlayer->x_position,
            gCurrentPlayer->z_position
        );
    }
    gCurrentPlayer->y_velocity = 0.0f;
    extra_player_info_pointer->unk23C = 0x5A;
    setYAccelerationFrom80753578();
}

void playerStateNoop1(void) {

}

void playerStateNoop2(void) {

}

void playerStateEnterMpEliminated(void) {
    gCurrentActorPointer->control_state = 0x84;
    gCurrentActorPointer->control_state_progress = 0;
    playActorAnimation(gCurrentActorPointer, 0);
}

void playerStateClearCarriedSetFlags(void) {
    playerClearCarriedItemState();
    extra_player_info_pointer->unk1F0 &= ~0x20;
    gCurrentPlayer->unk132 = 2;
    extra_player_info_pointer->unk4C = -1;
    extra_player_info_pointer->unk30 = D_global_asm_80753250[D_global_asm_807FD584];
    gCurrentPlayer->control_state = 0x7A;
    gCurrentPlayer->control_state_progress = 0;
}

void playerStateLockMovementAndResume(void) {
    extra_player_info_pointer->unk1F4 |= 8;
    playerResumeLocomotion(gCurrentPlayer);
}

void playerStateEnterCutscenePause(void) {
    playerClearCarriedItemState();
    extra_player_info_pointer->unk1F0 &= ~0x20;
    gCurrentPlayer->control_state = 0x7B;
    gCurrentPlayer->control_state_progress = 0;
}

void playerStateClearCarriedAndCallF00BC(void) {
    playerClearCarriedItemState();
    playerStateClearCarriedSetFlags();
    extra_player_info_pointer->vehicle_actor_pointer = character_change_array[cc_player_index].unk2A0;
}

void playerStateEnterClimbTree(void) {
    playAnimation(gCurrentPlayer, 9);
    gCurrentPlayer->control_state = 0xC;
    gCurrentPlayer->control_state_progress = 0;
}

void playerStateEnterKnockbackState(void) {
    extra_player_info_pointer->unk4C = -1;
    extra_player_info_pointer->unk30 = D_global_asm_80753250[D_global_asm_807FD584];
    setYAccelerationFrom80753578();
    if (gCurrentPlayer->control_state != 0x7C) {
        playerClearCarriedItemState();
        gCurrentPlayer->control_state = 0x7C;
        gCurrentPlayer->control_state_progress = 0;
        playActorAnimation(gCurrentPlayer, 0x13);
        spawnActor(ACTOR_TRAP_BUBBLE, 0xC5);
        gLastSpawnedActor->unk11C = gCurrentPlayer;
        actorSetInteractionTimer(gCurrentPlayer);
    }
}

void playerStateEnterPulseForm(void) {
    setYAccelerationFrom80753578();
    gCurrentPlayer->control_state = 0x7D;
    gCurrentPlayer->control_state_progress = 0;
    gCurrentPlayer->object_properties_bitfield &= ~4;
    spawnActor(ACTOR_MINIGAME_BOTHER_KLAPTRAP, 0x21);
    playActorAnimation(gLastSpawnedActor, 0x232);
    gLastSpawnedActor->unk11C = gCurrentPlayer;
}

// Stupidly close
// https://decomp.me/scratch/EphMR
#if !defined(NONMATCHING) || defined(NMOFF_playerStateSetFlagsByActorType)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_EFDC0/playerStateSetFlagsByActorType.s")
#else
// C: imported/global_asm/playerStateSetFlagsByActorType.c (tools/import_fn.py --loose: their build verified, registers differ)
#endif

/*
void playerStateSetFlagsByActorType(void) {
    s32 sp1C;

    switch (gCurrentPlayer->unk58) {
        case ACTOR_DK:
            sp1C = 7;
            break;
        case ACTOR_DIDDY:
            sp1C = 0;
            break;
        case ACTOR_LANKY:
            extra_player_info_pointer->unk1F0 |= 0x100;
            sp1C = 4;
            break;
        case ACTOR_TINY:
            if (character_change_array[cc_player_index].unk2C0 == 1) {
                sp1C = 8;
            } else {
                sp1C = 0x1F;
            }
            break;
        case ACTOR_CHUNKY:
            sp1C = 9;
            break;
        default:
            break;
    }
    gCurrentPlayer->y_rotation = mathAngleBetweenPoints2D(
        character_change_array[cc_player_index].look_at_eye_x, 
        character_change_array[cc_player_index].look_at_eye_z,
        gCurrentPlayer->x_position,
        gCurrentPlayer->z_position
    );
    if (D_global_asm_807FBB68 & 2) {
        extra_player_info_pointer->unk1F0 &= ~0x100;
        playActorAnimation(gCurrentPlayer, 0x165);
    } else {
        if (gCurrentPlayer->control_state != 0x56) {
            playCutscene(gCurrentPlayer, sp1C, 5);
        }
        playAnimation(gCurrentPlayer, 0x5A);
    }
    gCurrentPlayer->control_state = 0x67;
    gCurrentPlayer->control_state_progress = 0;
}
*/

void playerStateEnterFairyReward(void) {
    extra_player_info_pointer->unk1F4 |= 0x10;
    playerLeaveFairyCamera(extra_player_info_pointer);
    gCurrentPlayer->control_state = 0x83;
    gCurrentPlayer->control_state_progress = 0;
    gCurrentPlayer->object_properties_bitfield |= 0x40000004;
    gCurrentPlayer->object_properties_bitfield &= ~1;
}

void playerStateEnterShrinkToSavedPoint(void) {
    gCurrentPlayer->control_state = 0x87;
    gCurrentPlayer->control_state_progress = 0;
    playActorAnimation(gCurrentPlayer, 0);
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk4C = -1;
}

void playerStateEnterGrowFromSavedPoint(void) {
    f32 temp_f0;

    gCurrentPlayer->control_state = 0x88;
    gCurrentPlayer->control_state_progress = 0;
    playActorAnimation(gCurrentPlayer, 0);
    temp_f0 = 0.01;
    gCurrentPlayer->x_position = extra_player_info_pointer->unk22C;
    gCurrentPlayer->y_position = extra_player_info_pointer->unk230;
    gCurrentPlayer->z_position = extra_player_info_pointer->unk234;
    gCurrentPlayer->x_rotation = -0x3E6;
    gCurrentPlayer->animation_state->scale_x = temp_f0;
    gCurrentPlayer->animation_state->scale_y = temp_f0;
    gCurrentPlayer->animation_state->scale_z = temp_f0;
    extra_player_info_pointer->unk50 = 0;
    extra_player_info_pointer->unk4C = -1;
}

void playerStateEnterBoostedJump(void) {
    playSoundAtActorPosition(gCurrentPlayer, 0xF3, 0xFF, 0x7F, 0x19);
    gCurrentPlayer->control_state = 0x19;
    gCurrentPlayer->control_state_progress = 0;
    extra_player_info_pointer->unk54 = D_global_asm_807535CC[D_global_asm_807FD584] * 2.6;
    extra_player_info_pointer->unk50 = 0xC;
    playAnimation(gCurrentPlayer, 0x10);
}

void playerStateEnterSlideBrake(void) {
    if (gCurrentPlayer->unk78 == 0xC) {
        playSoundAtActorPosition(gCurrentPlayer, 0x76, 0x64, 0x7F, 0);
    }
    extra_player_info_pointer->unk38 = D_global_asm_807531FC[D_global_asm_807FD584];
    playerThrowHeldActor(gCurrentPlayer);
    gCurrentPlayer->control_state = 0x15;
    gCurrentPlayer->control_state_progress = 0;
    playAnimation(gCurrentPlayer, 6);
    gCurrentPlayer->unk6A |= 0x20;
    actorScriptExecute(gCurrentPlayer);
}

void playerStateEnterSlideReverse(void) {
    if (gCurrentPlayer->unk78 == 0xC) {
        playSoundAtActorPosition(gCurrentPlayer, 0x76, 0xFF, 0x7F, 0);
    }
    extra_player_info_pointer->unk38 = D_global_asm_807531FC[D_global_asm_807FD584];
    playerThrowHeldActor(gCurrentPlayer);
    gCurrentPlayer->control_state = 0x16;
    gCurrentPlayer->control_state_progress = 0;
    playAnimation(gCurrentPlayer, 7);
    gCurrentPlayer->unk6A |= 0x20;
    actorScriptExecute(gCurrentPlayer);
}
