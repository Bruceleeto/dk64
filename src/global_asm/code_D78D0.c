#include "common.h"
void kongChainInit(s32 mode, void *chains, u32 kind);
void playerStartPickupApproach(Actor *arg0);
void sfxPlayScriptActorSoundForPlayer(Actor *actor, s16 sound, u8 slot);

typedef struct BoulderAAD {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    Actor *unkC;
    Actor *unk10;
    u16 unk14;
    u16 unk16;
    u32 unk18;
    u16 unk1C;
    s8 unk1E;
} BoulderAAD;

extern u8 D_global_asm_80750AB8;
extern f32 D_global_asm_80750FC0;
extern s32 D_global_asm_80750FC4; // TODO: Datatype
extern s32 D_global_asm_80750FC8;
extern s32 D_global_asm_80750FCC;
extern s32 D_global_asm_80750FD0;
extern u8 D_global_asm_80750FD4;
extern f32 D_global_asm_80750FD8;
extern s32 D_global_asm_80750FDC;
extern s32 D_global_asm_80750FE0[];

// .data
extern f32 D_global_asm_80753024[];
extern f32 D_global_asm_8075305C[];
extern f32 D_global_asm_80753094[];
extern f32 D_global_asm_807530F0[];
extern f32 D_global_asm_80753144[];
extern f32 D_global_asm_807531E0[];
extern f32 D_global_asm_807531FC[]; // Kong Walking Maximum Velocity
extern f32 D_global_asm_80753234[];
extern f32 D_global_asm_80753250[];
extern s16 D_global_asm_8075326C[];
extern f32 D_global_asm_8075327C[];
extern s16 D_global_asm_80753298[];
extern f32 D_global_asm_8075339C[];
extern f32 D_global_asm_807533B8[];
extern f32 D_global_asm_80753380[];
extern f32 D_global_asm_80753364[];
extern f32 D_global_asm_807533D4[];
extern f32 D_global_asm_807533F0[];
extern f32 D_global_asm_80753454[];
extern f32 D_global_asm_80753470[];
extern f32 D_global_asm_8075348C[];
extern s16 D_global_asm_807534A8[];
extern f32 D_global_asm_8075352C[];
extern s16 D_global_asm_80753548[];
extern s16 D_global_asm_80753558[];
extern s16 D_global_asm_80753568[];
extern f32 D_global_asm_80753604[];
extern f32 D_global_asm_80753620[];
extern f32 D_global_asm_8075363C[];
extern f32 D_global_asm_80753674[];
extern f32 D_global_asm_80753690[];
extern f32 D_global_asm_807536C8[];
extern f32 D_global_asm_807536E4[];
extern f32 D_global_asm_80753738[];
extern f32 D_global_asm_80753770[];
extern f32 D_global_asm_807537A8[];
extern f32 D_global_asm_807537C4[];
extern s16 D_global_asm_8075387C[];
extern s16 D_global_asm_8075388C[];
extern s16 D_global_asm_807538B8[];
extern s16 D_global_asm_807538C8[];
extern s16 D_global_asm_807539DC[];
extern s16 D_global_asm_807539EC[];
extern f32 D_global_asm_80753A5C[];
extern f32 D_global_asm_80753AFC[];
extern f32 D_global_asm_80753C30[];
extern f32 D_global_asm_80753C4C[];
extern f32 D_global_asm_80753C68[];
extern s16 D_global_asm_80753C84[];
extern s16 D_global_asm_80753CA4[];
extern f32 D_global_asm_80753CB4[];

extern u32 D_global_asm_80767CC0;

extern s32 D_global_asm_807FBB68;
extern f32 D_global_asm_807FBC58;

s32 handleInputsForControlState(s32 arg0);
void playerApproachVelocity(s16, f32, f32); // TODO: Is this signature correct?
extern void proxPathFollowerStep(); // TODO: Proper signature

void playerStateFirstPerson(void) {
    playerRegisterWeaponHudRenderCallback(0xC);
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
    if (camIsCutsceneActive()) {
        if (gCurrentActorPointer->unk6E[0] != -1) {
            sfxStopSlotSound(gCurrentActorPointer, 0);
        }
    }
    if (is_autowalking == 3) {
        playerCheckAndResetCarriedActor(gCurrentActorPointer);
    }
}

void playerStateFairyCamera(void) {
    playerRegisterInstrumentHudRenderCallback(0x10);
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
    if (is_autowalking == 3) {
        playerCheckAndResetCarriedActor(gCurrentActorPointer);
    }
}

void playerStateFirstPersonSwim(void) {
    extra_player_info_pointer->unk2C = D_global_asm_80753AFC[D_global_asm_807FD584];
    playerRegisterWeaponHudRenderCallback(0xD);
    playerApplyDecelVelocityVector(D_global_asm_80753A5C[D_global_asm_807FD584]);
    if (playerSwimSurfaceCheck()) {
        playerLeaveViewMode(gCurrentActorPointer, 1);
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateFairyCameraSwim(void) {
    extra_player_info_pointer->unk2C = D_global_asm_80753AFC[D_global_asm_807FD584];
    playerRegisterInstrumentHudRenderCallback(0x11);
    playerApplyDecelVelocityVector(D_global_asm_80753A5C[D_global_asm_807FD584]);
    if (playerSwimSurfaceCheck()) {
        playerLeaveViewMode(gCurrentActorPointer, 1);
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateIdle(void) {
    s32 newControlState;
    s32 phi_a1;

    gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
    gCurrentActorPointer->unk64 |= 0x200;
    phi_a1 = 0x13;
    if (gCurrentActorPointer->control_state_progress != 0) {
        gCurrentActorPointer->control_state_progress--;
        phi_a1 = 0x14;
    }
    if (object_timer > 1U && !handleInputsForControlState(phi_a1)) {
        newControlState = playerSelectWalkRunState(gCurrentActorPointer, gCurrentActorPointer->unkB8, extra_player_info_pointer->unk4, 1);
        if (newControlState != 0xC) {
            gCurrentActorPointer->control_state = (u8)newControlState & 0xFF;
            gCurrentActorPointer->control_state_progress = 0;
        }
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateThrustFlight(void) {
    f32 var_f2;
    s32 var_a1;
    s32 var_v0;
    f32 temp;
    f64 temp2;

    if (D_global_asm_807FBB68 & 2) {
        temp2 = (gCurrentActorPointer->y_position - 120.0f) * 0.5;
        var_f2 = MAX((temp2), 0.0);
        temp = 590.0f - var_f2;
        if (gCurrentActorPointer->x_position < temp) {
            gCurrentActorPointer->x_position = temp;
        }
        temp = 987.0f + var_f2;
        if (temp < gCurrentActorPointer->x_position) {
            gCurrentActorPointer->x_position = temp;
        }
        temp = 571.0f - var_f2;
        if (gCurrentActorPointer->z_position < temp) {
            gCurrentActorPointer->z_position = temp;
        }
        temp = 965.0f + var_f2;
        if (temp < gCurrentActorPointer->z_position) {
            gCurrentActorPointer->z_position = temp;
        }
        gCurrentActorPointer->noclip_byte &= 0xFFF7;
    }
    handleInputsForControlState(0x1B);

    if (mapGetVoidHeightForCharacter(gPlayerPointer->unk12C) < gCurrentActorPointer->y_position) {
        gCurrentActorPointer->y_acceleration = D_global_asm_807536E4[D_global_asm_807FD584];
        if (gCurrentActorPointer->y_velocity > 0.0f) {
            gCurrentActorPointer->y_velocity *= 0.7;
        }
    }
    if (extra_player_info_pointer->unk1A2 != 0) {
        var_v0 = extra_player_info_pointer->unk1A0;
        if (var_v0 >= 0x8000) {
            var_v0 += 0xFFFF0000;
        }
        var_v0 += 0x9E8;
        if (var_v0 >= 0x7D1) {
            var_a1 = 0x7D;
        } else if (var_v0 < -0x7D0) {
            var_a1 = 0x80;
        } else {
            var_a1 = 0x7F;
        }
    } else {
        var_a1 = 0x7E;
    }
    if ((var_a1 != gCurrentActorPointer->animation_state->unk64) && (gCurrentActorPointer->animation_state->unk64 != 0x81)) {
        playActorAnimation(gCurrentActorPointer, var_a1);
    }
    if ((extra_player_info_pointer->unk1F0 & 0x40000000) && (extra_player_info_pointer->unk240 == 0)) {
        effectScreenCenterFlash();
        extra_player_info_pointer->unk240 = 0x1E;
    }
    if (extra_player_info_pointer->unk240 != 0) {
        extra_player_info_pointer->unk240--;
    }
    if ((gCurrentActorPointer->unk6A & 1) || (extra_player_info_pointer->unk240 == 1)) {
        if (D_global_asm_807FBB68 & 2) {
            gCurrentActorPointer->noclip_byte |= 8;
        }
        playerResumeLocomotion(gCurrentActorPointer);
        playSoundAtActorPosition(gCurrentActorPointer, 1, 0xFF, 0x7F, 0x1E);
    }
    if (camIsCutsceneActive() == 0) {
        playerApplyGravityAndMotion();
        if ((slotQueueGetValue(5, cc_player_index) != 0) && !(extra_player_info_pointer->unk1F0 & 0x10000)) {
            changeCollectableCount(5, cc_player_index, -1);
        }
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateGunIdle(void) {
    u32 newControlState;

    gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
    if (handleInputsForControlState(0x1D) == 0) {
        newControlState = playerSelectCarryState(gCurrentActorPointer, gCurrentActorPointer->unkB8, extra_player_info_pointer->unk4, 1);
        if (newControlState != 0x5D) {
            gCurrentActorPointer->control_state = (u8)newControlState & 0xFF;
            gCurrentActorPointer->control_state_progress = 0;
        }
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateGunCrouch(void) {
    if ((current_map == MAP_BUSY_BARREL_BARRAGE_EASY)
        || (current_map == MAP_BUSY_BARREL_BARRAGE_NORMAL)
        || (current_map == MAP_BUSY_BARREL_BARRAGE_HARD)) {
        handleInputsForControlState(0x1F);
    } else {
        handleInputsForControlState(0x1E);
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateMove(void) {
    u32 newControlState;

    if (gCurrentActorPointer->control_state_progress == 0) {
        gCurrentActorPointer->control_state_progress++;
        extra_player_info_pointer->unkC = -1;
        extra_player_info_pointer->unkE = -1;
    }
    if (handleInputsForControlState(0x13) == 0) {
        newControlState = playerSelectWalkRunState(gCurrentActorPointer, gCurrentActorPointer->unkB8, extra_player_info_pointer->unk4, 1);
        if (newControlState != 0xD) {
            gCurrentActorPointer->control_state = (u8)newControlState & 0xFF;
            gCurrentActorPointer->control_state_progress = 0;
        }
    }
    if ((!camIsCutsceneActive())
        && (D_global_asm_807531E0[D_global_asm_807FD584] < gCurrentActorPointer->unkB8)
        && (D_global_asm_807531E0[D_global_asm_807FD584] < extra_player_info_pointer->unk4)
        && (extra_player_info_pointer->unkC >= 0)
        && (mathAngleDistance(extra_player_info_pointer->unkC, extra_player_info_pointer->unkA) >= 0x401)
        && (mathAngleDistance(gCurrentActorPointer->unkEE, extra_player_info_pointer->unkA) >= 0x539)) {
        gCurrentActorPointer->control_state = 0xE;
        gCurrentActorPointer->control_state_progress = 0;
        playerApplyGravityAndMotion();
    } else {
        playerApplyFullPhysics();
    }
    extra_player_info_pointer->unkC = extra_player_info_pointer->unkE;
    extra_player_info_pointer->unkE = extra_player_info_pointer->unkA;
    renderActor(gCurrentActorPointer, 0);
}

void playerStateGunMove(void) {
    u32 newControlState;
    if (handleInputsForControlState(0x1C) == 0) {
        newControlState = playerSelectCarryState(gCurrentActorPointer, gCurrentActorPointer->unkB8, extra_player_info_pointer->unk4, 1);
        if (newControlState != 0x5E) {
            gCurrentActorPointer->control_state = (u8)newControlState & 0xFF;
            gCurrentActorPointer->control_state_progress = 0;
        }
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerUpdateFallTimer(void) {
    if (((gCurrentActorPointer->unk9C - gCurrentActorPointer->y_position) > 50.0f) && (gCurrentActorPointer->distance_from_floor > 250.0f)) {
        extra_player_info_pointer->unk42++;
    } else {
        extra_player_info_pointer->unk42 = 0;
    }
    if ((extra_player_info_pointer->unk42++ >= 0xB) || (gCurrentActorPointer->y_position < -10.0f)) {
        setAction(0x2D, NULL, cc_player_index);
    }
}

void playerUpdateFallAndStepSounds(void) {
    f32 temp_f0 = gCurrentActorPointer->animation_state->scale_y / 0.15;
    if ((D_global_asm_807FBB64 << 0xD) >= 0) {
        if (!camIsCutsceneActive()) {
            if (current_map == MAP_AZTEC_BEETLE_RACE) {
                playerUpdateFallTimer();
                return;
            }
            if ((290.0f * temp_f0) < (gCurrentActorPointer->unk9C - gCurrentActorPointer->y_position)) {
                setAction(0x2C, NULL, cc_player_index);
            }
        }
    }
}

void playerStateFall(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(0x20);
            playerUpdateFallAndStepSounds();
            break;
        case 1:
            handleInputsForControlState(0x31);
            setYAccelerationFrom80753578();
            break;
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateGunFall(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(0x20);
            playerUpdateFallAndStepSounds();
            break;
        case 1:
            handleInputsForControlState(0x32);
            setYAccelerationFrom80753578();
            break;
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateLongFall(void) {
    if (gCurrentActorPointer->control_state_progress == 0) {
        handleInputsForControlState(0x20);
        playerApplyFullPhysics();
        if (gCurrentActorPointer->unk6A & 1) {
            if (gCurrentActorPointer->unkE0 != 0.0f) {
                playerResumeLocomotion(gCurrentActorPointer);
            } else {
                setYAccelerationFrom80753578();
                setAction(0x35, NULL, cc_player_index);
            }
        }
    } else {
        handleInputsForControlState(0x20);
        extra_player_info_pointer->unk4 = 0.0f;
        gCurrentActorPointer->unkB8 = 0.0f;
        playerApplyFullPhysics();
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerApplyImpactRumble(s32 arg0) {
    effectSpawnSpeedDustAtBone(0.5f, 0x64, 5);
    gCurrentActorPointer->unkF8 = 0x12C;
    if ((gCurrentActorPointer->y_position - gCurrentActorPointer->floor) > 5.0f) {
        if (gCurrentActorPointer->y_acceleration == -260.0f) {
            setYAccelerationFrom80753578();
        } else if (gCurrentActorPointer->y_acceleration != -30.0f) {
            gCurrentActorPointer->unk6A |= 0x1000;
        } else {
            if (gCurrentActorPointer->y_velocity > 0.0f) {
                gCurrentActorPointer->y_velocity = 0.0f;
            } else {
                gCurrentActorPointer->y_velocity = gCurrentActorPointer->y_velocity;
            }
        }
        gCurrentActorPointer->control_state = 0x14;
        gCurrentActorPointer->control_state_progress = 0;
        extra_player_info_pointer->unk54 = gCurrentActorPointer->y_velocity;
        extra_player_info_pointer->unk50 = 0;
        playAnimation(gCurrentActorPointer, 0x67);
    }
    handleInputsForControlState(arg0);
    playerApplyFullPhysics();
    if ((gCurrentActorPointer->unk6A & 0x200) == 0) {
        playerResumeLocomotion(gCurrentActorPointer);
        sfxStopSlotSound(gCurrentActorPointer, 0);
        camReturnToFollow(extra_player_info_pointer->unk104, gCurrentActorPointer);
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSlideCameraInit(void) {
    if (gCurrentActorPointer->control_state_progress == 0) {
        camSetTarget(extra_player_info_pointer->unk104, gCurrentActorPointer, 4, 0x800, 0x32, 0, 5, 0x32, 0x14, 0, 0.2f);
        gCurrentActorPointer->control_state_progress++;
    }
    playerApplyImpactRumble(0x3D);
}

void playerStateSlide(void) {
    playerApplyImpactRumble(0x3D);
}

void playerStateSlideSteep(void) {
    playerApplyImpactRumble(0x3D);
}

void playerStateSlideMedium(void) {
    playerApplyImpactRumble(0x3D);
}

void playerStateSlideGentle(void) {
    playerApplyImpactRumble(0x3D);
}

void playerStateFellOut(void) {
    extra_player_info_pointer->unk4 = 0.0f;
    playerApplyFullPhysics();
    gCurrentActorPointer->control_state_progress++;
    if (gCurrentActorPointer->control_state_progress == 0x32) {
        RaceAdditionalActorData *RaaD = extra_player_info_pointer->vehicle_actor_pointer->RaaD;
        RaaD->unk45 = 1;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSlideFall(void) {
    handleInputsForControlState(0x3E);
    playerApplyFullPhysics();
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->y_velocity = extra_player_info_pointer->unk54;
            gCurrentActorPointer->control_state_progress++;
            break;
        case 1:
            if (current_map == MAP_AZTEC_BEETLE_RACE) {
                playerUpdateFallTimer();
            }
            break;
        case 2:
            if (gCurrentActorPointer->unk6A & 1) {
                gCurrentActorPointer->unk6A &= ~0x1000;
                setYAccelerationFrom80753578();
                gCurrentActorPointer->control_state = 0xF;
                gCurrentActorPointer->control_state_progress = 0;
                playAnimation(gCurrentActorPointer, 0x5E);
            } else {
                playerUpdateFallTimer();
            }
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSlideBrake(void) {
    effectSpawnSpeedDustAtBone(0.5f, 0x64, 5);
    handleInputsForControlState(0x3C);
    playerApplyFullPhysics();
    if (gCurrentActorPointer->unkB8 == 0.0f) {
        if (gCurrentActorPointer->unkE0 == 0.0f) {
            playerResumeLocomotion(gCurrentActorPointer);
        }
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSlideReverse(void) {
    effectSpawnSpeedDustAtBone(0.5f, 0x64, 5);
    handleInputsForControlState(0x3B);
    playerApplyFullPhysics();
    if (gCurrentActorPointer->unkB8 == 0.0f) {
        if (gCurrentActorPointer->unkE0 == 0.0f) {
            playerResumeLocomotion(gCurrentActorPointer);
        }
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSkidTurn(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(0x41);
            playAnimation(gCurrentActorPointer, 5);
            extra_player_info_pointer->unk30 = D_global_asm_8075327C[D_global_asm_807FD584];
            playerApplyDeceleration();
            playerApplyGravityAndMotion();
            gCurrentActorPointer->control_state_progress++;
            break;
        case 1:
            handleInputsForControlState(0x41);
            playerApplyDeceleration();
            playerApplyGravityAndMotion();
            break;
        case 2:
            handleInputsForControlState(0x41);
            playerApplyDeceleration();
            mathAngleStepTowardThreshold(&gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkA, D_global_asm_80753298[D_global_asm_807FD584], 0xC00);
            playerApplyGravityAndMotion();
            break;
        case 3:
            handleInputsForControlState(0x41);
            mathAngleStepTowardThreshold(&gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkA, D_global_asm_80753298[D_global_asm_807FD584], 0xC00);
            if (extra_player_info_pointer->unk4 == 0.0f) {
                playerResumeLocomotion(gCurrentActorPointer);
            }
            playerApplyFullPhysics();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerUpdateTargetYawFromStick(void) {
    if (D_global_asm_807FD610[cc_player_index].unk8 != 0.0f) {
        gCurrentActorPointer->unkEA = extra_player_info_pointer->unkA;
    } else {
        gCurrentActorPointer->unkEA = gCurrentActorPointer->y_rotation;
    }
}

void playerStateBoostedJump(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(0x2C);
            playerApplyFullPhysics();
            break;
        case 1:
            gCurrentActorPointer->y_velocity = extra_player_info_pointer->unk54;
            playerSetTerminalVelocity5B0();
            playerUpdateTargetYawFromStick();
            gCurrentActorPointer->control_state_progress++;
            handleInputsForControlState(0x21);
            playerSetBaseGravityIfFalling();
            playerApplyFullPhysics();
            break;
        case 2:
            playerApplyFullPhysics();
            if (gCurrentActorPointer->unk58 == ACTOR_TINY) {
                handleInputsForControlState(0x22);
            } else {
                handleInputsForControlState(0x21);
            }
            playerSetBaseGravityIfFalling();
            break;
        case 3:
            if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
                extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
            }
            if (((D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xAU) && (current_character_index[cc_player_index] == 1)) {
                if (gCurrentActorPointer->unkE0 == 0.0f) {
                    gCurrentActorPointer->control_state = 0x1A;
                    gCurrentActorPointer->control_state_progress = 0;
                    extra_player_info_pointer->unk54 = D_global_asm_80753604[D_global_asm_807FD584];
                    extra_player_info_pointer->unk50 = 0;
                    playAnimation(gCurrentActorPointer, 0x13);
                }
            }
            handleInputsForControlState(0x30);
            playerApplyFullPhysics();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerInputUpdate5(void) {
    gCurrentActorPointer->y_velocity = extra_player_info_pointer->unk54;
    handleInputsForControlState(5);
    playerApplyMotionWithHorizontalVelocity();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateJump(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(0x2C);
            if (extra_player_info_pointer->unk3C != 0) {
                playerApplyGravityAndMotion();
                extra_player_info_pointer->unk3C--;
            } else {
                playerApplyFullPhysics();
            }
            break;
        case 1:
            if (extra_player_info_pointer->unk3C != 0) {
                extra_player_info_pointer->unk2C = 0.0f;
                playerApplyFullPhysics();
                extra_player_info_pointer->unk3C--;
                gCurrentActorPointer->unkEA = gCurrentActorPointer->y_rotation;
            } else {
                playerUpdateTargetYawFromStick();
                playerApplyFullPhysics();
            }
            gCurrentActorPointer->y_velocity = extra_player_info_pointer->unk54;
            playerSetTerminalVelocity5B0();
            gCurrentActorPointer->control_state_progress++;
            handleInputsForControlState(0x21);
            playerSetBaseGravityIfFalling();
            break;
        case 2:
            if (extra_player_info_pointer->unk3C != 0) {
                extra_player_info_pointer->unk2C = 0.0f;
                playerApplyFullPhysics();
                extra_player_info_pointer->unk3C--;
            } else {
                extra_player_info_pointer->unk2C = D_global_asm_80753234[D_global_asm_807FD584];
                playerApplyFullPhysics();
            }
            if (gCurrentActorPointer->unk58 == ACTOR_TINY) {
                handleInputsForControlState(0x22);
            } else {
                handleInputsForControlState(0x21);
            }
            playerUpdateFallAndStepSounds();
            playerSetBaseGravityIfFalling();
            break;
        case 3:
            extra_player_info_pointer->unk3C = 0;
            if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
                extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
            }
            if (((D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xAU) && (current_character_index[cc_player_index] == 1)) {
                if (gCurrentActorPointer->unkE0 == 0.0f) {
                    gCurrentActorPointer->control_state = 0x1A;
                    gCurrentActorPointer->control_state_progress = 0;
                    extra_player_info_pointer->unk54 = D_global_asm_80753604[D_global_asm_807FD584];
                    extra_player_info_pointer->unk50 = 0;
                    playAnimation(gCurrentActorPointer, 0x13);
                }
            }
            handleInputsForControlState(0x30);
            playerApplyFullPhysics();
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSprintJump(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(0x2C);
            playerApplyFullPhysics();
            break;
        case 1:
            gCurrentActorPointer->y_velocity = extra_player_info_pointer->unk54;
            playerSetTerminalVelocity5B0();
            playerUpdateTargetYawFromStick();
            gCurrentActorPointer->control_state_progress++;
            handleInputsForControlState(0x21);
            playerSetBaseGravityIfFalling();
            playerApplyFullPhysics();
            break;
        case 2:
            playerApplyFullPhysics();
            if (gCurrentActorPointer->unk58 == ACTOR_TINY) {
                handleInputsForControlState(0x22);
            } else {
                handleInputsForControlState(0x21);
            }
            playerUpdateFallAndStepSounds();
            playerSetBaseGravityIfFalling();
            break;
        case 3:
            extra_player_info_pointer->unk4C = -1;
            gCurrentActorPointer->control_state = playerSelectSurfaceState(gCurrentActorPointer, gCurrentActorPointer->unkB8, extra_player_info_pointer->unk4, 1);
            gCurrentActorPointer->control_state_progress = 0;
            if (gCurrentActorPointer->control_state == 0x3F) {
                gCurrentActorPointer->control_state_progress = 1;
            }
            handleInputsForControlState(0x46);
            playerApplyFullPhysics();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateAirAttack(void) {
    if (gCurrentActorPointer->control_state_progress) {
        // Probably some ifdef'd out code
    }
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            if (extra_player_info_pointer->unk3E != 0) {
                if (mathAngleDistance(gCurrentActorPointer->unkEE, extra_player_info_pointer->unk40)) {
                    // Probably some ifdef'd out code
                }
                playerApproachVelocity(extra_player_info_pointer->unk40, 50.0f, extra_player_info_pointer->unk38);
                extra_player_info_pointer->unk3E--;
            }
            handleInputsForControlState(0x23);
            if (current_character_index[cc_player_index] == 2) {
                extra_player_info_pointer->unk4 *= 0.63;
            }
            playerApplyFullPhysics();
            break;
        case 1:
            handleInputsForControlState(0x23);
            if (current_character_index[cc_player_index] == 0 || current_character_index[cc_player_index] == 2) {
                extra_player_info_pointer->unk4 *= 0.63;
            }
            setYAccelerationFrom80753578();
            playerUpdateFallAndStepSounds();
            playerApplyFullPhysics();
            break;
        case 2:
            playerApplyFullPhysics();
            if (!handleInputsForControlState(0x31)) {
                if (gCurrentActorPointer->unkB8 < extra_player_info_pointer->unk4) {
                    playerResumeLocomotion(gCurrentActorPointer);
                }
            }
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateGunJump(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(0x26);
            playerApplyFullPhysics();
            break;
        case 1:
            gCurrentActorPointer->y_velocity = extra_player_info_pointer->unk54;
            playerSetTerminalVelocity5B0();
            playerUpdateTargetYawFromStick();
            gCurrentActorPointer->control_state_progress++;
            handleInputsForControlState(0x25);
            playerSetBaseGravityIfFalling();
            playerApplyFullPhysics();
            break;
        case 2:
            playerApplyFullPhysics();
            handleInputsForControlState(0x25);
            playerSetBaseGravityIfFalling();
            playerUpdateFallAndStepSounds();
            break;
        case 3:
            if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
                extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
            }
            handleInputsForControlState(0x34);
            playerApplyFullPhysics();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateBackflip(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            if (extra_player_info_pointer->unk3E) {
                if (mathAngleDistance(gCurrentActorPointer->unkEE, extra_player_info_pointer->unk40)) {
                    // Probably some ifdef'd out code
                }
                playerApproachVelocity(extra_player_info_pointer->unk40, 50.0f, extra_player_info_pointer->unk38);
                extra_player_info_pointer->unk3E--;
            }
            playerApplyFullPhysics();
            if (gCurrentActorPointer->y_velocity <= -15.0f) {
                gCurrentActorPointer->y_velocity = -15.0f;
                gCurrentActorPointer->control_state_progress++;
            }
            handleInputsForControlState(0x24);
            if (gCurrentActorPointer->unk6A & 1) {
                playerResumeLocomotionDecel(gCurrentActorPointer);
            }
            break;
        case 1:
            handleInputsForControlState(0x24);
            if (extra_player_info_pointer->unk3E) {
                if (mathAngleDistance(gCurrentActorPointer->unkEE, extra_player_info_pointer->unk40)) {
                    // Probably some ifdef'd out code
                }
                playerApproachVelocity(extra_player_info_pointer->unk40, 30.0f, extra_player_info_pointer->unk38);
                extra_player_info_pointer->unk3E--;
            }
            playerApplyMotionWithHorizontalVelocity();
            if (gCurrentActorPointer->unk6A & 1) {
                playerResumeLocomotionDecel(gCurrentActorPointer);
                playSoundAtActorPosition(gCurrentActorPointer, 1, 0xFF, 0x7F, 0x1E);
            }
            break;
        case 2:
            gCurrentActorPointer->y_acceleration = -4.0f;
            handleInputsForControlState(0x24);
            playerApplyFullPhysics();
            if ((gCurrentActorPointer->unk6A & 1) != 0) {
                playerResumeLocomotionDecel(gCurrentActorPointer);
            }
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateFlapGlide(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 0.0f);
            handleInputsForControlState(0x2C);
            playerApplyFullPhysics();
            break;
        case 1:
            gCurrentActorPointer->y_velocity = extra_player_info_pointer->unk54;
            gCurrentActorPointer->y_acceleration = D_global_asm_8075363C[D_global_asm_807FD584];
            gCurrentActorPointer->control_state_progress++;
            playerUpdateTargetYawFromStick();
            handleInputsForControlState(0x2B);
            extra_player_info_pointer->unk38 = D_global_asm_80753620[D_global_asm_807FD584];
            playerApplyFullPhysics();
            break;
        case 2:
            playerApplyFullPhysics();
            handleInputsForControlState(0x2B);
            playerSetTerminalVelocity658();
            playerUpdateFallAndStepSounds();
            break;
        case 3:
            handleInputsForControlState(0x2B);
            setYAccelerationFrom80753578();
            playerApplyFullPhysics();
            break;
        case 4:
            handleInputsForControlState(0x30);
            setYAccelerationFrom80753578();
            playerApplyFullPhysics();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateHover(void) {
    playerSpawnJumpTrailEffects();
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 0.0f);
            handleInputsForControlState(0x2C);
            playerApplyFullPhysics();
            break;
        case 1:
            gCurrentActorPointer->y_velocity = D_global_asm_80753674[D_global_asm_807FD584];
            gCurrentActorPointer->y_acceleration = D_global_asm_80753690[D_global_asm_807FD584];
            playerUpdateTargetYawFromStick();
            gCurrentActorPointer->control_state_progress++;
            handleInputsForControlState(0x2B);
            playerApplyFullPhysics();
            break;
        case 2:
            playerApplyFullPhysics();
            handleInputsForControlState(0x2D);
            playerUpdateFallAndStepSounds();
            break;
        case 3:
            handleInputsForControlState(0x36);
            playerApplyFullPhysics();
            break;
        case 4:
            handleInputsForControlState(0x36);
            playerApplyFullPhysics();
            break;
        case 5:
            gCurrentActorPointer->y_velocity = extra_player_info_pointer->unk54;
            gCurrentActorPointer->y_acceleration = D_global_asm_807536E4[D_global_asm_807FD584];
            gCurrentActorPointer->control_state_progress++;
            handleInputsForControlState(0x2B);
            extra_player_info_pointer->unk38 = D_global_asm_807536C8[D_global_asm_807FD584];
            playerApplyFullPhysics();
            break;
        case 6:
            playerApplyFullPhysics();
            handleInputsForControlState(0x2C);
            playerSetTerminalVelocity700();
            playerUpdateFallAndStepSounds();
            break;
        case 7:
            handleInputsForControlState(0x30);
            setYAccelerationFrom80753578();
            playerApplyFullPhysics();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateGroundPound(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->unkB8 = 0.0f;
            gCurrentActorPointer->y_velocity = 0.0f;
            handleInputsForControlState(0x2E);
            playerApplyMotion();
            break;
        case 1:
            handleInputsForControlState(0x2E);
            gCurrentActorPointer->y_acceleration = -30.0f;
            gCurrentActorPointer->unkB8 = 0.0f;
            gCurrentActorPointer->y_velocity = -100.0f;
            gCurrentActorPointer->control_state_progress++;
            playerApplyGravityAndMotion();
            break;
        case 2:
            handleInputsForControlState(0x2E);
            playerUpdateFallAndStepSounds();
            playerApplyGravityAndMotion();
            break;
        case 3:
            handleInputsForControlState(0x2E);
            if (!(gCurrentActorPointer->unk6A & 4)) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x96, 0xFF, 0x7F, 0x19);
                effectSpawnMultiTierRingWithActor(gCurrentActorPointer, D_global_asm_807FD568->simian_slam);
                camStartShake(extra_player_info_pointer->unk104, 0x14, (D_global_asm_807FD568->simian_slam * 5));
            }
            scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 0.0f);
            gCurrentActorPointer->control_state_progress++;
            playerApplyGravityAndMotion();
            break;
        case 4:
            handleInputsForControlState(0x2E);
            playerApplyGravityAndMotion();
            break;
        case 5:
            handleInputsForControlState(0x2F);
            gCurrentActorPointer->control_state_progress++;
            playerApplyFullPhysics();
            break;
        case 6:
            handleInputsForControlState(0x2F);
            playerApplyFullPhysics();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateTurnDecel(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            extra_player_info_pointer->unk30 = extra_player_info_pointer->unk30 / 1.8;
            gCurrentActorPointer->control_state_progress++;
        case 1:
            handleInputsForControlState(5);
            playerApplyFullPhysics();
            mathAngleStepToward(&gCurrentActorPointer->unkEE, gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk48 * 1.25);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSlopeSlide(void) {
    s32 pad;
    f32 x, y, z;
    f32 scale;
    f32 randomZOffset;
    f32 randomXOffset;
    f32 randomYOffset;
    s32 phi_s1;

    if ((gCurrentActorPointer->control_state_progress < 2) || (D_global_asm_80750FD8 < gCurrentActorPointer->unkB8)) {
        scale = gCurrentActorPointer->animation_state->scale_y / 0.15;
        getBonePosition(gCurrentActorPointer, 7, &x, &y, &z);
        for (phi_s1 = 0; phi_s1 < D_global_asm_80750FD4; phi_s1++) {
            randomXOffset = (RandClamp(10000) % D_global_asm_80750FC8) - (D_global_asm_80750FC8 / 2);
            randomYOffset = (RandClamp(10000) % D_global_asm_80750FCC) - (D_global_asm_80750FCC / 2);
            randomZOffset = (RandClamp(10000) % D_global_asm_80750FD0) - (D_global_asm_80750FD0 / 2);
            effectSetSpeed(D_global_asm_80750FC4);
            effectSetCallback(effectSinkBySpeedUpdate);
            effectSetDepth(1);
            drawSpriteAtPosition(D_global_asm_8074E880[((rand() % 10000) % 3)],
                D_global_asm_80750FC0 * scale,
                (randomXOffset * scale) + x,
                (randomYOffset * scale) + y,
                (randomZOffset * scale) + z
            );
        }
    }
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(5);
            extra_player_info_pointer->unk4 = 0.0f;
            break;
        case 1:
            handleInputsForControlState(5);
            gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
            if ((extra_player_info_pointer->unk1F4 & 8) == 0) {
                gCurrentActorPointer->unkB8 = 140.0f;
            }
            extra_player_info_pointer->unk30 = 6.0f;
            gCurrentActorPointer->control_state_progress++;
            break;
        case 2:
            if (gCurrentActorPointer->unkFC != 0) {
                if ((D_global_asm_8075352C[D_global_asm_807FD584] < gCurrentActorPointer->unkB8) && ((extra_player_info_pointer->unk1F4 & 8) == 0)) {
                    gCurrentActorPointer->unkB8 = D_global_asm_8075352C[D_global_asm_807FD584];
                    extra_player_info_pointer->unk68 = D_global_asm_8075352C[D_global_asm_807FD584];
                }
            }
            handleInputsForControlState(5);
            break;
        case 3:
            gCurrentActorPointer->unkB8 = 0.0f;
            handleInputsForControlState(5);
            playerResumeLocomotionDecel(gCurrentActorPointer);
            break;
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerInputUpdate1WithZeroUnk4(void) {
    handleInputsForControlState(1);
    extra_player_info_pointer->unk4 = 0.0f;
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateAttack(void) {
    if (gCurrentActorPointer); // TODO: Yikes, fakematch? fake match?

    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            extra_player_info_pointer->unk30 /= 1.8;
            gCurrentActorPointer->control_state_progress++;
            extra_player_info_pointer->unk5C = D_global_asm_80767CC0 - 0x64;
            extra_player_info_pointer->unk48 = 0x50;
            // Fallthrough
        case 1:
            handleInputsForControlState(9);
            extra_player_info_pointer->unk30 = 10.0f;
            playerApplyDeceleration();
            mathAngleStepToward(&gCurrentActorPointer->unkEE, gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk48 * 1.25);
            break;
        case 2:
            if ((D_global_asm_80767CC0 - extra_player_info_pointer->unk5C) < 0x32U) {
                if (current_character_index[cc_player_index] == 2) {
                    gCurrentActorPointer->control_state = 0x27;
                    gCurrentActorPointer->control_state_progress = 0;
                    playAnimation(gCurrentActorPointer, 0x40);
                } else {
                    gCurrentActorPointer->control_state = 0x28;
                    gCurrentActorPointer->control_state_progress = 0;
                    playAnimation(gCurrentActorPointer, 0x41);
                }
            }
            break;
    }
    playerApplyGravityAndMotion();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateWalkDecel(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            extra_player_info_pointer->unk30 /= 1.8;
            gCurrentActorPointer->control_state_progress++;
            extra_player_info_pointer->unk5C = D_global_asm_80767CC0 - 0x64;
            // Fallthrough
        case 1:
            handleInputsForControlState(9);
            extra_player_info_pointer->unk30 = 10.0f;
            playerApplyDeceleration();
            mathAngleStepToward(&gCurrentActorPointer->unkEE, gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk48 * 1.25);
            break;
        case 2:
            if ((D_global_asm_80767CC0 - extra_player_info_pointer->unk5C) < 0x32U) {
                gCurrentActorPointer->control_state = 0x28;
                gCurrentActorPointer->control_state_progress = 0;
                playAnimation(gCurrentActorPointer, 0x41);
            }
            break;
    }
    playerApplyGravityAndMotion();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateBrake(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            extra_player_info_pointer->unk30 /= 1.8;
            if (current_character_index[cc_player_index] == 3) {
                gCurrentActorPointer->unkB8 = 50.0f;
            }
            gCurrentActorPointer->control_state_progress++;
        case 1:
            handleInputsForControlState(0xA);
            mathAngleStepToward(&gCurrentActorPointer->unkEE, gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk48 * 1.25);
            break;
        case 2:
            handleInputsForControlState(0xA);
            extra_player_info_pointer->unk30 = 50.0f;
            playerApplyDeceleration();
            mathAngleStepToward(&gCurrentActorPointer->unkEE, gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk48 * 1.25);
            break;
    }
    playerApplyGravityAndMotion();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateRunAttack(void) {
    mathAngleStepToward(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, extra_player_info_pointer->unk48);
    playerUpdateFallAndStepSounds();
    switch (current_character_index[cc_player_index]) {
        case 1:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    playerSetTerminalVelocity5B0();
                    handleInputsForControlState(0x17);
                    playerApplyGravityAndMotion();
                    break;
                case 1:
                    playerSetTerminalVelocity5B0();
                    handleInputsForControlState(0x16);
                    playerApplyGravityAndMotion();
                    break;
            }
            break;
        case 0:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    extra_player_info_pointer->unk30 = 7.0f;
                    extra_player_info_pointer->unk2C = 8.0f;
                    extra_player_info_pointer->unk48 = 0x12C;
                    handleInputsForControlState(0x15);
                    extra_player_info_pointer->unk4 = 0.0f;
                    playerApplyFullPhysics();
                    break;
                case 1:
                    gCurrentActorPointer->unkB8 = D_global_asm_807531FC[D_global_asm_807FD584];
                    extra_player_info_pointer->unk2C = 20.0f;
                    extra_player_info_pointer->unk38 = D_global_asm_807531FC[D_global_asm_807FD584];
                    handleInputsForControlState(0x15);
                    playerApplyGravityAndMotion();
                    break;
                case 2:
                    gCurrentActorPointer->y_velocity = 150.0f;
                    extra_player_info_pointer->unk2C = 20.0f;
                    extra_player_info_pointer->unk38 = 200.0f;
                    handleInputsForControlState(0x15);
                    extra_player_info_pointer->unk4 = 200.0f;
                    playerApplyFullPhysics();
                    gCurrentActorPointer->control_state_progress++;
                    break;
                case 3:
                    gCurrentActorPointer->unkB8 = 200.0f;
                    extra_player_info_pointer->unk38 = 200.0f;
                    handleInputsForControlState(0x15);
                    playerApplyGravityAndMotion();
                    break;
            }
            break;
        default:
        case 3:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    extra_player_info_pointer->unk28 = 0;
                    extra_player_info_pointer->unk30 = 0.2f;
                    extra_player_info_pointer->unk2C = 8.0f;
                    extra_player_info_pointer->unk48 = 0x12C;
                    handleInputsForControlState(0x15);
                    playerApplyGravityAndMotion();
                    break;
                case 1:
                    extra_player_info_pointer->unk30 = 20.0f;
                    extra_player_info_pointer->unk2C = 20.0f;
                    extra_player_info_pointer->unk38 = D_global_asm_807531FC[D_global_asm_807FD584];
                    handleInputsForControlState(0x15);
                    playerApplyGravityAndMotion();
                    break;
                case 2:
                    extra_player_info_pointer->unk28 = 1;
                    if ((D_global_asm_80767CC0 - extra_player_info_pointer->unk5C) < 0x14U) {
                        gCurrentActorPointer->control_state = 0x26;
                        gCurrentActorPointer->control_state_progress = 0;
                        playAnimation(gCurrentActorPointer, 0x3F);
                    }
                    handleInputsForControlState(0x15);
                    playerApplyFullPhysics();
                    break;
            }
            break;
        case 6:
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    extra_player_info_pointer->unk28 = 0;
                    extra_player_info_pointer->unk2C = 20.0f;
                    extra_player_info_pointer->unk48 = 0x12C;
                    handleInputsForControlState(0x15);
                    extra_player_info_pointer->unk30 = 10.0f;
                    playerApplyDeceleration();
                    playerApplyGravityAndMotion();
                    break;
                case 1:
                    extra_player_info_pointer->unk2C = 30.0f;
                    extra_player_info_pointer->unk68 = D_global_asm_807531FC[D_global_asm_807FD584];
                    playerApproachVelocity(gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk68, extra_player_info_pointer->unk68);
                    handleInputsForControlState(0x15);
                    playerApplyGravityAndMotion();
                    break;
                case 2:
                    extra_player_info_pointer->unk28 = 1;
                    handleInputsForControlState(0x15);
                    playerApplyFullPhysics();
                    break;
                }
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSteepSlide(void) {
    mathAngleStepToward(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, extra_player_info_pointer->unk48);
    playerUpdateFallAndStepSounds();
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            extra_player_info_pointer->unk30 = 0.2f;
            extra_player_info_pointer->unk2C = 10.0f;
            extra_player_info_pointer->unk48 = 0x32;
            extra_player_info_pointer->unk68 = D_global_asm_80753568[D_global_asm_807FD584];
            handleInputsForControlState(0x18);
            if (gCurrentActorPointer->unkE0 != 0.0f) {
                extra_player_info_pointer->unk30 = 20.0f;
                playerApplyDeceleration();
            } else {
                playerApproachVelocity(gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk68, extra_player_info_pointer->unk68);
            }
            playerCheckLandingSfx();
            playerApplyGravityAndMotion();
            mathAngleStepToward(&gCurrentActorPointer->unkEE, gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk48);
            if (gCurrentActorPointer->unkFC != 0) {
                gCurrentActorPointer->unkB8 = gCurrentActorPointer->unkB8 * 0.9;
            }
            break;
        case 1:
            handleInputsForControlState(0x18);
            playerApplyGravityAndMotion();
            gCurrentActorPointer->y_velocity = 150.0f;
            gCurrentActorPointer->control_state_progress++;
            break;
        case 2:
            handleInputsForControlState(0x18);
            playerApproachVelocity(gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk68, extra_player_info_pointer->unk68);
            playerApplyGravityAndMotion();
            mathAngleStepToward(&gCurrentActorPointer->unkEE, gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk48);
            break;
        case 3:
            extra_player_info_pointer->unk30 = D_global_asm_80753558[D_global_asm_807FD584];
            if (current_character_index[cc_player_index] == 0) {
                handleInputsForControlState(0x19);
            } else {
                handleInputsForControlState(0x19);
            }
            playerApplyFullPhysics();
            break;
        case 4:
            extra_player_info_pointer->unk30 = D_global_asm_80753558[D_global_asm_807FD584];
            if (current_character_index[cc_player_index] == 0) {
                handleInputsForControlState(0x19);
            } else {
                handleInputsForControlState(0x19);
            }
            playerApplyFullPhysics();
            if (extra_player_info_pointer->unk4 != 0.0f) {
                playerResumeLocomotion(gCurrentActorPointer);
            }
            break;
        case 5:
            handleInputsForControlState(5);
            gCurrentActorPointer->unkEE = (gCurrentActorPointer->y_rotation + 0x800) % 4096;
            playerSetUnk586Flag();
            playerCheckLandingSfx();
            playerApplyGravityAndMotion();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateDecelMotion(void) {
    playerUpdateFallAndStepSounds();
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            extra_player_info_pointer->unk30 = 20.0f;
            playerApplyDeceleration();
            playerApplyMotion();
            break;
        case 1:
            handleInputsForControlState(0x1A);
            if (extra_player_info_pointer->unk68 < gCurrentActorPointer->unkB8) {
                extra_player_info_pointer->unk68 = gCurrentActorPointer->unkB8;
            }
            if (gCurrentActorPointer->unkFC != 0) {
                if (D_global_asm_8075352C[D_global_asm_807FD584] < gCurrentActorPointer->unkB8) {
                    gCurrentActorPointer->unkB8 = D_global_asm_8075352C[D_global_asm_807FD584];
                    extra_player_info_pointer->unk68 = D_global_asm_8075352C[D_global_asm_807FD584];
                }
            }
            if ((gCurrentActorPointer->unkFC != 0) && (actorAngleInArc(gCurrentActorPointer, gCurrentActorPointer->y_rotation) == 0)) {
                playAnimation(gCurrentActorPointer, 0x49);
                gCurrentActorPointer->unkEE = (gCurrentActorPointer->y_rotation + 0x800) % 4096;
                gCurrentActorPointer->control_state_progress = 3;
                gCurrentActorPointer->unkB8 = D_global_asm_8075352C[D_global_asm_807FD584];
                extra_player_info_pointer->unk68 = D_global_asm_8075352C[D_global_asm_807FD584];
            } else {
                playerCheckLandingSfx();
                if (gCurrentActorPointer->unkE0 != 0.0f) {
                    extra_player_info_pointer->unk30 = 20.0f;
                    playerApplyDeceleration();
                } else {
                    playerApproachVelocity(gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk68, extra_player_info_pointer->unk38);
                }
                playerApplyGravityAndMotion();
                break;
            }
            break;
        case 2:
            handleInputsForControlState(0x1A);
            if ((gCurrentActorPointer->unkFC != 0) && (actorAngleInArc(gCurrentActorPointer, gCurrentActorPointer->y_rotation) == 0)) {
                playAnimation(gCurrentActorPointer, 0x49);
                gCurrentActorPointer->unkEE = (gCurrentActorPointer->y_rotation + 0x800) % 4096;
                gCurrentActorPointer->control_state_progress++;
                gCurrentActorPointer->unkB8 = D_global_asm_8075352C[D_global_asm_807FD584];
                extra_player_info_pointer->unk68 = D_global_asm_8075352C[D_global_asm_807FD584];
            } else {
                mathAngleStepToward(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, extra_player_info_pointer->unk48);
                playerCheckLandingSfx();
                playerApplyDeceleration();
                playerApplyGravityAndMotion();
                extra_player_info_pointer->unk30 = D_global_asm_80753548[D_global_asm_807FD584];
                break;
            }
            break;
        case 3:
            handleInputsForControlState(5);
            gCurrentActorPointer->unkEE = (gCurrentActorPointer->y_rotation + 0x800) % 4096;
            playerSetUnk586Flag();
            playerCheckLandingSfx();
            playerApplyGravityAndMotion();
            break;
        case 4:
            handleInputsForControlState(5);
            gCurrentActorPointer->unkEE = (gCurrentActorPointer->y_rotation + 0x800) % 4096;
            extra_player_info_pointer->unk30 = 5.0f;
            playerApplyDeceleration();
            playerSetUnk586Flag();
            playerCheckLandingSfx();
            playerApplyGravityAndMotion();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

s32 playerCheckSlopeLaunchArc(void) {
    if (gCurrentActorPointer->unkFC != 0) {
        if (mathAngleDistance(gCurrentActorPointer->y_rotation, ((((gCurrentActorPointer->unkF6 - gCurrentActorPointer->unkF4) & 0xFFF) / 2) + gCurrentActorPointer->unkF4 + 0x800) & 0xFFF) < 0x2BC) {
            if (gCurrentActorPointer->unkB8 > 150.0f) {
                playAnimation(gCurrentActorPointer, 0x49);
                gCurrentActorPointer->unkEE = (gCurrentActorPointer->y_rotation + 0x800) % 4096;
                gCurrentActorPointer->control_state_progress = 2;
                gCurrentActorPointer->unkB8 = D_global_asm_8075352C[D_global_asm_807FD584];
                extra_player_info_pointer->unk68 = D_global_asm_8075352C[D_global_asm_807FD584];
            } else {
                playerResumeLocomotion(gCurrentActorPointer);
            }
            return TRUE;
        }
        mathAngleStepToward(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, extra_player_info_pointer->unk48);
    }
    return FALSE;
}

void playerStateSlopeSlideArc(void) {
    playerUpdateFallAndStepSounds();
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            extra_player_info_pointer->unk28 = 0;
            handleInputsForControlState(0x1A);
            if (extra_player_info_pointer->unk68 < gCurrentActorPointer->unkB8) {
                extra_player_info_pointer->unk68 = gCurrentActorPointer->unkB8;
            }
            if (playerCheckSlopeLaunchArc()) {
                break;
            } else {
                playerCheckLandingSfx();
                if (gCurrentActorPointer->unkE0 != 0.0f) {
                    extra_player_info_pointer->unk30 = 20.0f;
                    playerApplyDeceleration();
                } else {
                    playerApproachVelocity(gCurrentActorPointer->y_rotation,
                                extra_player_info_pointer->unk68,
                                extra_player_info_pointer->unk38);
                }
                playerApplyGravityAndMotion();
                break;
            }
        case 1:
            handleInputsForControlState(0x1A);
            if (playerCheckSlopeLaunchArc()) {
                break;
            } else {
                mathAngleStepToward(&gCurrentActorPointer->y_rotation,
                              gCurrentActorPointer->unkEE,
                              extra_player_info_pointer->unk48);
                playerCheckLandingSfx();
                playerApplyDeceleration();
                playerApplyGravityAndMotion();
                extra_player_info_pointer->unk30 = D_global_asm_80753548[D_global_asm_807FD584];
                if (gCurrentActorPointer->unkB8 > 20.0f) {
                    if ((randomLcgNext() % 3U) == 0) { // RNG
                        effectSetCallback(effectSineHorizontalDriftUpdate);
                        effectSetFrameDelay(2);
                        effectSetDepth(1);
                        effectCreateAtActorBone(&D_global_asm_8071FF18, 0.2f, gCurrentActorPointer, 2, 0);
                    }
                    if ((randomLcgNext() % 3U) == 0) { // RNG
                        effectSetCallback(effectSineHorizontalDriftUpdate);
                        effectSetFrameDelay(2);
                        effectSetDepth(1);
                        effectCreateAtActorBone(&D_global_asm_8071FF18, 0.2f, gCurrentActorPointer, 3, 0);
                    }
                    if ((randomLcgNext() % 3U) == 0) { // RNG
                        effectSetCallback(effectSineHorizontalDriftUpdate);
                        effectSetFrameDelay(2);
                        effectSetDepth(1);
                        effectCreateAtActorBone(&D_global_asm_8071FF18, 0.2f, gCurrentActorPointer, 9, 0);
                    }
                    if ((randomLcgNext() % 3U) == 0) { // RNG
                        effectSetCallback(effectSineHorizontalDriftUpdate);
                        effectSetFrameDelay(2);
                        effectSetDepth(1);
                        effectCreateAtActorBone(&D_global_asm_8071FF18, 0.2f, gCurrentActorPointer, 0xA, 0);
                    }
                }
                break;
            }
        case 2:
            handleInputsForControlState(5);
            gCurrentActorPointer->unkEE = (gCurrentActorPointer->y_rotation + 0x800) % 4096;
            playerSetUnk586Flag();
            playerCheckLandingSfx();
            playerApplyGravityAndMotion();
            break;
        case 3:
            handleInputsForControlState(5);
            gCurrentActorPointer->unkEE = (gCurrentActorPointer->y_rotation + 0x800) % 4096;
            extra_player_info_pointer->unk30 = 5.0f;
            playerApplyDeceleration();
            playerSetUnk586Flag();
            playerCheckLandingSfx();
            playerApplyGravityAndMotion();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerInputUpdate8(void) {
    mathAngleStepToward(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, extra_player_info_pointer->unk48);
    handleInputsForControlState(8);
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSwimTurn(void) {
    setAction(0x3C, NULL, cc_player_index);
    gCurrentActorPointer->unk64 |= 0x200;
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(3);
            extra_player_info_pointer->unk4 = D_global_asm_8075305C[D_global_asm_807FD584];
            extra_player_info_pointer->unkA = gCurrentActorPointer->unkEE;
            mathAngleStepToward(&gCurrentActorPointer->y_rotation, ((gCurrentActorPointer->unkEE + 0x800) & 0xFFF), extra_player_info_pointer->unk48 << 1);
            break;
        case 1:
            handleInputsForControlState(3);
            extra_player_info_pointer->unk4 = 0.0f;
            gCurrentActorPointer->unkB8 = 0.0f;
            break;
        case 2:
            playerResumeLocomotion(gCurrentActorPointer);
            break;
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSwimTread(void) {
    handleInputsForControlState(3);
    gCurrentActorPointer->unk64 |= 0x200;
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->y_rotation = mathAngleEaseToward(gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkDC->y_rotation + 0x800, 8.0f);
            extra_player_info_pointer->unk4 = 0.0f;
            gCurrentActorPointer->unkB8 = 0.0f;
            playerApplyFullPhysics();
            break;
        case 1:
            playerResumeLocomotion(gCurrentActorPointer);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSwimIdle(void) {
    setAction(0x3C, NULL, cc_player_index);
    handleInputsForControlState(3);
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            extra_player_info_pointer->unk4 = 0.0f;
            gCurrentActorPointer->unkB8 = 0.0f;
            playerApplyFullPhysics();
            break;
        case 1:
            effectSpawnJointBeam(1, 4, 5, 8);
            break;
        case 2:
            effectSpawnRandomBoneDebris(1, 8);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSwimDrown(void) {
    setAction(0x5C, NULL, cc_player_index);
    handleInputsForControlState(3);
    gCurrentActorPointer->noclip_byte = 1;
    extra_player_info_pointer->unk4 = 0.0f;
    gCurrentActorPointer->unkB8 = 0.0f;
    playerApplyFullPhysics();
    if (extra_player_info_pointer->unk21E == 0) {
        playerRefillHealth(gCurrentActorPointer, cc_player_index);
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSwimPaddle(void) {
    f32 temp_f0;

    setAction(0x3C, NULL, cc_player_index);
    gCurrentActorPointer->unk64 |= 0x200;
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(3);
            extra_player_info_pointer->unk4 = D_global_asm_807530F0[D_global_asm_807FD584];
            extra_player_info_pointer->unkA = gCurrentActorPointer->unkEE;
            gCurrentActorPointer->y_rotation = mathAngleEaseToward(gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkDC->y_rotation + 0x800, 8.0f);
            playerApplyFullPhysics();
            break;
        case 1:
            handleInputsForControlState(3);
            extra_player_info_pointer->unk4 = 0.0f;
            if (current_character_index[cc_player_index] == 4) {
                temp_f0 = gCurrentActorPointer->animation_state->unk0->unk4;
                if ((temp_f0 >= 29.0f) && (temp_f0 < 33.0f)) {
                    gCurrentActorPointer->unkEE = (gCurrentActorPointer->y_rotation + 0x800) & 0xFFF;
                    gCurrentActorPointer->unkB8 = 150.0f;
                    playerApplyGravityAndMotion();
                    break;
                } else if (temp_f0 >= 48.0f) {
                    gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                    gCurrentActorPointer->unkB8 = 60.0f;
                    playerApplyGravityAndMotion();
                    break;
                }
            }
            gCurrentActorPointer->unkB8 = 0.0f;
            playerApplyFullPhysics();
            break;
        case 2:
            gCurrentActorPointer->unkB8 = 0.0f;
            playerResumeLocomotion(gCurrentActorPointer);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateHurtSwim(void) {
    gCurrentActorPointer->unk64 |= 0x200;
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            setAction(0x3C, NULL, cc_player_index);
            handleInputsForControlState(4);
            mathAngleStepToward(&gCurrentActorPointer->y_rotation, (gCurrentActorPointer->unkEE + 0x800) & 0xFFF, (extra_player_info_pointer->unk48) << 0x1);
            if (gCurrentActorPointer->unkFC != 0) {
                gCurrentActorPointer->unkB8 = gCurrentActorPointer->unkB8 * 0.5;
            }
            break;
        case 1:
            setAction(0x3C, NULL, cc_player_index);
            extra_player_info_pointer->unk4 = 0.0f;
            if (gCurrentActorPointer->unkFC != 0) {
                gCurrentActorPointer->unkB8 = gCurrentActorPointer->unkB8 * 0.5;
            }
            break;
        case 2:
            gCurrentActorPointer->unkB8 = 0.0f;
            setAction(0x18, NULL, cc_player_index);
            break;
    }
    if (gCurrentActorPointer->unkAC < ( D_global_asm_807538C8[D_global_asm_807FD584] + gCurrentActorPointer->y_position)) {
        gCurrentActorPointer->y_position = gCurrentActorPointer->unkAC -  D_global_asm_807538C8[D_global_asm_807FD584];
    }
    extra_player_info_pointer->unk4 = 0.0f;
    extra_player_info_pointer->unk30 = 2.0f;
    playerApplyMotionWithHorizontalVelocity();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSurfaceSwimSprint(void) {
    setAction(0x3C, NULL, cc_player_index);
    gCurrentActorPointer->unk64 |= 0x200;
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->unkB8 = D_global_asm_80753144[D_global_asm_807FD584];
            handleInputsForControlState(5);
            extra_player_info_pointer->unk4 = D_global_asm_80753144[D_global_asm_807FD584];
            if (extra_player_info_pointer->unk1A3 != 0) {
                sfxStopSlotSound(gCurrentActorPointer, 0);
                extra_player_info_pointer->unk1A3 = 0;
            }
            extra_player_info_pointer->unkA = gCurrentActorPointer->unkEE;
            mathAngleStepToward(
                &gCurrentActorPointer->y_rotation,
                (gCurrentActorPointer->unkEE + 0x800) & 0xFFF,
                extra_player_info_pointer->unk48 << 0x1
            );
            break;
        case 1:
            handleInputsForControlState(3);
            gCurrentActorPointer->unkB8 = 0.0f;
            break;
        case 2:
            handleInputsForControlState(3);
            playerResumeLocomotion(gCurrentActorPointer);
            break;
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSwimSink(void) {
    f64 temp_f0 = gCurrentActorPointer->animation_state->scale_y;
    actorSetUniformScale(gCurrentActorPointer, ((0.001 - temp_f0) * 0.01) + temp_f0);
    gCurrentActorPointer->shadow_opacity -= 0x14;
    if (gCurrentActorPointer->shadow_opacity < 0) {
        gCurrentActorPointer->shadow_opacity = 0;
    }
    setAction(0x3C, NULL, cc_player_index);
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            playerApplyFullPhysics();
            break;
        case 1:
            playerApplyFullPhysics();
            if (extra_player_info_pointer->unk11C-- == 0) {
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 2:
            if ((current_map != MAP_CAVES_BEETLE_RACE) && (current_map != MAP_AZTEC_BEETLE_RACE)) {
                playerRefillHealth(gCurrentActorPointer, cc_player_index);
            }
            gCurrentActorPointer->control_state_progress++;
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSwimDrift(void) {
    setAction(0x3C, NULL, cc_player_index);
    playerApplyGravityAndMotion();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateDeath(void) {
    u8 temp_v0;

    setAction(0x3C, NULL, cc_player_index);
    handleInputsForControlState(1);
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->y_acceleration = D_global_asm_80753024[D_global_asm_807FD584];
            if (D_global_asm_807FBB68 & 2) {
                playSound(0x424, 0x7FFF, 63.0f, 1.0f, 0, 0);
            }
            if (cc_number_of_players == 1) {
                camStartPathNearWall(gPlayerPointer, 0xC, 0x25, 0x85);
            }
            gCurrentActorPointer->control_state_progress++;
        case 1:
            extra_player_info_pointer->unk4 = D_global_asm_80753094[D_global_asm_807FD584];
            extra_player_info_pointer->unkA = gCurrentActorPointer->unkEE;
            mathAngleStepToward(&gCurrentActorPointer->y_rotation, (gCurrentActorPointer->unkEE + 0x800) & 0xFFF, (extra_player_info_pointer->unk48 << 0x1));
            playerApplyFullPhysics();
            extra_player_info_pointer->unk11C = 0xF;
            extra_player_info_pointer->unk11D = 0;
            break;
        case 2:
            gCurrentActorPointer->control_state_progress++;
            gCurrentActorPointer->unkB8 = 0.0f;
            playerApplyMotion();
            break;
        case 3:
            temp_v0 = mpIsMatchType(0);
            if ((extra_player_info_pointer->unk11C == 0) && (extra_player_info_pointer->unk11D == 0)) {
                if ((temp_v0) == 0) {
                    playerSpawnSpiralDriftEffects();
                }
                extra_player_info_pointer->unk11D = 1;
            } else {
                extra_player_info_pointer->unk11C--;
            }
            if (extra_player_info_pointer->unk11D != 0) {
                if (extra_player_info_pointer->unk11C >= 0xBF) {
                    if ((temp_v0 == 0) && ((extra_player_info_pointer->unk11C % 3) == 0)) {
                        playSoundAtActorPosition(gCurrentActorPointer, ((extra_player_info_pointer->unk11C & 2) / 2) + 0x57, 0xFF, 0x7F, 0x1E);
                    }
                } else if (temp_v0 != 0) {
                    playerRefillHealth(gCurrentActorPointer, cc_player_index);
                }
            }
            if (((extra_player_info_pointer->unk1F0 & 0x1000) != 0) && ((object_timer & 3) == 0)) {
                changeActorColor(0x64, 0x64, 0x64, 0xC8);
                effectSetFrameDelay(2);
                effectSpawnBoneDefault(gCurrentActorPointer, (RandClamp(32767) % 8) + 1, 0.4f, 0.0f, 0.0f, 0.0f, -0x50);
            }
            gCurrentActorPointer->unkB8 = 0.0f;
            playerApplyMotion();
            break;
        default:
            if (cc_number_of_players >= 2) {
                playerRefillHealth(gCurrentActorPointer, cc_player_index);
            }
            extra_player_info_pointer->unk1F0 &= -0x1001;
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateUnderwaterPaddle(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(0x45);
            extra_player_info_pointer->unk4 = 0.0f;
            break;
        case 1:
            handleInputsForControlState(0x44);
            extra_player_info_pointer->unk4 = 0.0f;
            break;
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSprintIdle(void) {
    s16 temp_v0;

    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(0x46);
            extra_player_info_pointer->unk4 = 0.0f;
            break;
        case 1:
            if (handleInputsForControlState(0x46) == 0) {
                temp_v0 = playerSelectSurfaceState(gCurrentActorPointer, gCurrentActorPointer->unkB8, extra_player_info_pointer->unk4, 1);
                if (temp_v0 != 0x3F) {
                    gCurrentActorPointer->control_state = temp_v0;
                    gCurrentActorPointer->control_state_progress = 0;
                }
            }
            break;
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSprintMove(void) {
    s16 temp_v0;

    playerCheckLandingSfx();
    if (!handleInputsForControlState(0x46)) {
        temp_v0 = playerSelectSurfaceState(
            gCurrentActorPointer,
            gCurrentActorPointer->unkB8,
            extra_player_info_pointer->unk4,
            1
        );

        if (temp_v0 != 0x40) {
            gCurrentActorPointer->control_state = temp_v0;
            gCurrentActorPointer->control_state_progress = 0;
            if (temp_v0 == 0x3F) {
                gCurrentActorPointer->control_state_progress = 1;
            }
        }
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateScriptTransition(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(1);
            break;
        case 1:
            gCurrentActorPointer->control_state = 0x3C;
            gCurrentActorPointer->control_state_progress = 1;
            playAnimation(gCurrentActorPointer, 0xB);
            break;
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateCrouchExit(void) {
    handleInputsForControlState(1);
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateCrouchHighJump(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 0.0f);
            handleInputsForControlState(0x47);
            playerApplyGravityAndMotion();
            playerApplyDeceleration();
            extra_player_info_pointer->unk2C = D_global_asm_80753470[D_global_asm_807FD584];
            extra_player_info_pointer->unk30 = D_global_asm_8075348C[D_global_asm_807FD584];
            extra_player_info_pointer->unk38 = D_global_asm_80753454[D_global_asm_807FD584];
            extra_player_info_pointer->unk48 = D_global_asm_807534A8[D_global_asm_807FD584];
            break;
        case 1:
            gCurrentActorPointer->y_velocity = extra_player_info_pointer->unk54;
            gCurrentActorPointer->y_acceleration = D_global_asm_80753738[D_global_asm_807FD584];
            gCurrentActorPointer->unkB8 = 0.0f;
            gCurrentActorPointer->control_state_progress++;
            handleInputsForControlState(0x47);
            playerSetTerminalVelocity754();
            playerApplyGravityAndMotion();
            break;
        case 2:
            mathAngleStepToward(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 0x32);
            playerSetTerminalVelocity754();
            playerUpdateFallAndStepSounds();
            playerApplyFullPhysics();
            mathAngleStepToward(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 0x32);
            handleInputsForControlState(0x47);
            break;
        case 3:
            handleInputsForControlState(0x35);
            if (D_global_asm_807FD610[cc_player_index].unk8 != 0.0f) {
                scriptSetActorRampTarget(gCurrentActorPointer, 3.0f, 0.0f);
            }
            extra_player_info_pointer->unk4 = 0.0f;
            setYAccelerationFrom80753578();
            playerApplyFullPhysics();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateCrouchLeap(void) {
    Actor *var_a3;
    PlayerAdditionalActorData *temp_v0;

    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->unkEA = gCurrentActorPointer->unkEE;
            scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 0.0f);
            handleInputsForControlState(0x48);
            playerApplyGravityAndMotion();
            break;
        case 1:
            gCurrentActorPointer->y_velocity = extra_player_info_pointer->unk54;
            gCurrentActorPointer->y_acceleration = D_global_asm_807537A8[D_global_asm_807FD584];
            gCurrentActorPointer->unkB8 = D_global_asm_80753770[D_global_asm_807FD584];
            gCurrentActorPointer->unkEA = gCurrentActorPointer->unkEE;
            gCurrentActorPointer->control_state_progress++;
            handleInputsForControlState(0x48);
            playerSetTerminalVelocity754();
            playerApplyGravityAndMotion();
            break;
        case 2:
            playerSetTerminalVelocity754();
            playerUpdateFallAndStepSounds();
            playerApplyGravityAndMotion();
            handleInputsForControlState(0x48);
            break;
        case 3:
            extra_player_info_pointer->unk30 = D_global_asm_807537C4[D_global_asm_807FD584];
            handleInputsForControlState(0x33);
            setYAccelerationFrom80753578();
            playerApplyFullPhysics();
            break;
        case 4:
            if (extra_player_info_pointer->unk4 > 10.0f) {
                playerResumeLocomotion(gCurrentActorPointer);
            }
            extra_player_info_pointer->unk30 = D_global_asm_807537C4[D_global_asm_807FD584];
            handleInputsForControlState(0x33);
            setYAccelerationFrom80753578();
            playerApplyFullPhysics();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

int playerSwimSurfaceCheck(void) {
    f32 sp2C;
    f32 phi_f2;

    if (character_change_array[cc_player_index].unk2C0 == 1) {
        sp2C = D_global_asm_8075388C[D_global_asm_807FD584];
    } else {
        sp2C = D_global_asm_807538C8[D_global_asm_807FD584];
    }
    if ((gCurrentActorPointer->control_state == 0x4E) && playerCanDive()) {
        if ((gCurrentActorPointer->control_state_progress != 0) && ((gCurrentActorPointer->y_position + sp2C) < (gCurrentActorPointer->unkAC - 10.0f))) {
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
            playSoundAtActorPosition(gCurrentActorPointer, 0x10, 0xFF, 0x7F, 1);
        }
    }
    if (gCurrentActorPointer->unkAC < (gCurrentActorPointer->y_position + sp2C)) {
        gCurrentActorPointer->y_position = gCurrentActorPointer->unkAC - sp2C;
    }
    phi_f2 = character_change_array[cc_player_index].unk2C0 == 1 ? D_global_asm_8075387C[D_global_asm_807FD584] : D_global_asm_807538B8[D_global_asm_807FD584];
    if ((gCurrentActorPointer->unkAC - gCurrentActorPointer->floor) < phi_f2) {
        setAction(2, NULL, cc_player_index);
        return TRUE;
    }
    return FALSE;
}

extern f32 D_global_asm_807539A4[];
extern f32 D_global_asm_80753988[];
extern s16 D_global_asm_80753B34[];

void playerStateSurfaceSwim(void) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp;
    f32 phi_f2;

    phi_f2 = D_global_asm_807539A4[D_global_asm_807FD584];
    temp = D_global_asm_80753988[D_global_asm_807FD584];
    if (gCurrentActorPointer->y_velocity < 0.0f) {
        temp_f0 = -gCurrentActorPointer->y_velocity / 3.0f;
        if (!(temp_f0 < phi_f2)) {
            phi_f2 = temp_f0;
        }
    }
    if ((gCurrentActorPointer->distance_from_floor == 0.0f) && (gCurrentActorPointer->y_velocity < -0.1)) {
        gCurrentActorPointer->y_velocity = -0.1f;
    }
    gCurrentActorPointer->y_velocity = mathApproachF32(gCurrentActorPointer->y_velocity, temp, phi_f2);
    extra_player_info_pointer->unk24 = 0;
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(0x4E);
            playerApplyMotionWithHorizontalVelocity();
            break;
        case 1:
            handleInputsForControlState(0x4D);
            playerApplyMotionWithHorizontalVelocity();
            if (gCurrentActorPointer->unkB8 != 0.0f) {
                playAnimation(gCurrentActorPointer, 0x3A);
                gCurrentActorPointer->control_state_progress = 2;
            }
            break;
        default:
            handleInputsForControlState(0x4D);
            playerApplyMotionWithHorizontalVelocity();
            if (gCurrentActorPointer->unkB8 == 0.0f) {
                playAnimation(gCurrentActorPointer, 0x33);
                gCurrentActorPointer->control_state_progress = 1;
            } else {
                temp_f0_2 = (extra_player_info_pointer->unk4 * 1.5) / 40.0;
                if (gCurrentActorPointer->animation_state->unk48 < temp_f0_2) {
                    scriptSetActorRampTarget(gCurrentActorPointer, temp_f0_2, 0.0f);
                } else {
                    scriptSetActorRampTarget(gCurrentActorPointer, temp_f0_2, 5.0f);
                }
            }
            break;
    }
    playerSwimSurfaceCheck();
    gCurrentActorPointer->object_properties_bitfield &= -2;
    renderActor(gCurrentActorPointer, 0);
}

void playerStateSwimExit(void) {
    extra_player_info_pointer->unk24 = 0;
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 0.0f);
            handleInputsForControlState(0x4B);
            playerApplyFullPhysics();
            break;
        case 1:
            gCurrentActorPointer->z_rotation = 0;
            gCurrentActorPointer->x_rotation = 0;
            playerResumeLocomotion(gCurrentActorPointer);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

// Jumptable, very close
// https://decomp.me/scratch/6V0uT
#if !defined(NONMATCHING) || defined(NMOFF_playerStateSurfaceTreadWater)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_D78D0/playerStateSurfaceTreadWater.s")
#else
// C: imported/global_asm/playerStateSurfaceTreadWater.c (tools/import_fn.py)
#endif

extern s16 D_global_asm_80753A78[];
extern s16 D_global_asm_80753A88[];
extern f32 D_global_asm_80753AE0[];

/*
void playerStateSurfaceTreadWater(void) {
    f32 temp_f14;
    f32 temp_f0;

    extra_player_info_pointer->unk24++;
    extra_player_info_pointer->unk2C = D_global_asm_80753AFC[D_global_asm_807FD584];
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(0x4C);
            temp_f14 = D_global_asm_80753A5C[D_global_asm_807FD584];
            gCurrentActorPointer->y_velocity = mathApproachF32(gCurrentActorPointer->y_velocity, temp_f14, extra_player_info_pointer->unk1C);
            if (temp_f14 <= gCurrentActorPointer->y_velocity) {
                if ((gCurrentActorPointer->unkB8 != 0) || (extra_player_info_pointer->unk10 != 0)) {
                    gCurrentActorPointer->control_state_progress = 3;
                } else {
                    gCurrentActorPointer->control_state_progress = 2;
                }
                gCurrentActorPointer->animation_state->unk78 &= ~0x4000;
            }
            playerDecelerateAndApplyMotion();
            effectSpawnAuraBurst(1);
            break;
        case 1:
            handleInputsForControlState(0x4F);
            playerApplyDecelVelocityVector(0);
            if (extra_player_info_pointer->unk10 == 0) {
                gCurrentActorPointer->control_state_progress = 3;
            }
            temp_f14 = (extra_player_info_pointer->unk10 / 7.5) + 1;
            if (gCurrentActorPointer->animation_state->unk48 < temp_f14) {
                scriptSetActorRampTarget(gCurrentActorPointer, temp_f14, 0);
            } else {
                scriptSetActorRampTarget(gCurrentActorPointer, temp_f14, 15.0f);
            }
            effectSpawnAuraBurst(2);
            if (gCurrentActorPointer->unkAC < (D_global_asm_807538C8[D_global_asm_807FD584] + gCurrentActorPointer->y_position)) {
                gCurrentActorPointer->y_position = gCurrentActorPointer->unkAC - D_global_asm_807538C8[D_global_asm_807FD584];
            }
            break;
        default:
            handleInputsForControlState(0x54);
            playerApplyDecelVelocityVector(D_global_asm_80753A5C[D_global_asm_807FD584]);
            if (gCurrentActorPointer->unkB8 != 0) {
                extra_player_info_pointer->unk18 = 0;
                gCurrentActorPointer->control_state_progress = 3;
            } else {
                if (extra_player_info_pointer->unk50 != 0) {
                    extra_player_info_pointer->unk50--;
                    if (extra_player_info_pointer->unk50 == 0) {
                        playAnimation(gCurrentActorPointer, 0x34);
                    }
                }
            }
            playerClampWaterSurfaceHeight(gCurrentActorPointer);
            break;
        case 3:
            handleInputsForControlState(0x50);
            playerApplyDecelVelocityVector(0);
            break;
        case 4:
            handleInputsForControlState(0x51);
            extra_player_info_pointer->unk12 = gCurrentActorPointer->z_rotation;
            extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
            extra_player_info_pointer->unk38 = D_global_asm_80753AE0[D_global_asm_807FD584];
            extra_player_info_pointer->unk10 = D_global_asm_80753A88[D_global_asm_807FD584];
            playerApplyDecelVelocityVector(0);
            gCurrentActorPointer->control_state_progress++;
            break;
        case 5:
            handleInputsForControlState(0x51);
            playerApplyDecelVelocityVector(0);
            break;
        case 6:
            handleInputsForControlState(0x52);
            playerApplyDecelVelocityVector(0);
            break;
        case 7:
            handleInputsForControlState(0x51);
            playerApplyDecelVelocityVector(0);
            break;
        case 8:
            handleInputsForControlState(0x53);
            playerApplyDecelVelocityVector(0);
            break;
    }
    if ((gCurrentActorPointer->unkB8 == 0) || (extra_player_info_pointer->unk18 != 0)) {
        extra_player_info_pointer->unk50 = D_global_asm_80753A78[D_global_asm_807FD584];
        scriptSetActorRampTarget(gCurrentActorPointer, 0.5f, extra_player_info_pointer->unk50);
        gCurrentActorPointer->control_state_progress = 2;
    }
    playerClampWaterSurfaceHeight(gCurrentActorPointer);
    renderActor(gCurrentActorPointer, 0);
}
*/

void playerStateWaterJump(void) {
    extra_player_info_pointer->unk24 = 0;
    gCurrentActorPointer->x_rotation = 0;
    gCurrentActorPointer->z_rotation = 0;
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            playerUpdateTargetYawFromStick();
            handleInputsForControlState(0x21);
            playerApplyMotionWithHorizontalVelocity();
            break;
        case 1:
            playerApplyFullPhysics();
            gCurrentActorPointer->y_velocity = extra_player_info_pointer->unk54;
            playerSetTerminalVelocity5B0();
            gCurrentActorPointer->control_state_progress++;
            handleInputsForControlState(0x21);
            playerSetBaseGravityIfFalling();
            break;
        case 2:
            playerApplyFullPhysics();
            handleInputsForControlState(0x21);
            if (gCurrentActorPointer->unk58 == ACTOR_TINY) {
                handleInputsForControlState(0x22);
            } else {
                handleInputsForControlState(0x21);
            }
            playerSetBaseGravityIfFalling();
            break;
        case 3:
            playerApplyFullPhysics();
            handleInputsForControlState(0x30);
            setYAccelerationFrom80753578();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateLaunchWait(void) {
    handleInputsForControlState(1);
    gCurrentActorPointer->unkB8 = 0.0f;
    gCurrentActorPointer->y_velocity = 0.0f;
    playerApplyMotion();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateLaunchWaitSwim(void) {
    playerStateLaunchWait();
}

void playerStateLaunched(void) {
    s32 phi_a2;

    if (gCurrentActorPointer->unkFC) {
        gCurrentActorPointer->unkB8 = 0.0f;
        playerEnterFall(gCurrentActorPointer);
    }
    if ((gCurrentActorPointer->unkFC != 0) || (gCurrentActorPointer->unk6A & 1 && (gCurrentActorPointer->unk6C & 1) == 0)) {
        camReturnToFollow(extra_player_info_pointer->unk104, gCurrentActorPointer);
    }
    if (!(gCurrentActorPointer->unk6A & 1)) {
        effectSetDepth(1);
        effectSetDuration(1);
        effectCreateAtActorBone(&D_global_asm_8072014C, 0.8f, gCurrentActorPointer, 1, 0);
    }
    if (gCurrentActorPointer->unk6A & gCurrentActorPointer->unk6C & 1) {
        phi_a2 = 2;
    } else {
        phi_a2 = 1;
    }
    if ((!gCurrentActorPointer->unk6C & gCurrentActorPointer->unk6A & 1)) {
        gCurrentActorPointer->unkB8 *= 0.25;
    }
    if (gCurrentActorPointer->unkB8 < phi_a2) {
        gCurrentActorPointer->unkB8 = 0.0f;
    } else {
        gCurrentActorPointer->unkB8 -= phi_a2;
    }
    handleInputsForControlState(1);
    playerApplyGravityAndMotion();
    renderActor(gCurrentActorPointer, 0);
}

// Jumptable, close, float
// https://decomp.me/scratch/WkVsv
#if !defined(NONMATCHING) || defined(NMOFF_playerStateDamageFallTumble)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_D78D0/playerStateDamageFallTumble.s")
#else
// C: imported/global_asm/playerStateDamageFallTumble.c (tools/import_fn.py)
#endif

extern f32 D_global_asm_80753CD0[];

/*
void playerStateDamageFallTumble(void) {
    f32 temp_f0;
    f32 dz;
    f32 dy;
    f32 d;
    f32 temp_f2;
    f32 dx;
    f32 var_f0;
    f32 var_f12;
    s32 var_a1;

    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->object_properties_bitfield &= 0xFFBFFFFF;
            if ((gCurrentActorPointer->unkFC != 0) || (((gCurrentActorPointer->unk6A & 1)) && !(gCurrentActorPointer->unk6C & 1))) {
                camReturnToFollow(extra_player_info_pointer->unk104, gCurrentActorPointer);
            }
            if (!(gCurrentActorPointer->unk6A & 1)) {
                effectSetDepth(1);
                effectSetDuration(1);
                effectCreateAtActorBone(&D_global_asm_8072014C, 0.8f, gCurrentActorPointer, 1, 0);
            }
            if (gCurrentActorPointer->unk6A & gCurrentActorPointer->unk6C & 1) {
                var_a1 = 2;
            } else {
                var_a1 = 1;
            }
            if ((!gCurrentActorPointer->unk6C) & gCurrentActorPointer->unk6A & 1) {
                gCurrentActorPointer->unkB8 *= 0.25;
            }
            if (gCurrentActorPointer->unkB8 < var_a1) {
                gCurrentActorPointer->unkB8 = 0.0f;
            } else {
                gCurrentActorPointer->unkB8 -= var_a1;
            }
            gCurrentActorPointer->z_rotation = (mathAtan2(gCurrentActorPointer->unkB8, gCurrentActorPointer->y_velocity) * 4096.0f) / MATH_2PI_F;
            gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation = (mathAngleBetweenPoints2D(gCurrentActorPointer->x_position, gCurrentActorPointer->z_position, extra_player_info_pointer->unkB0_f32, extra_player_info_pointer->unkB8) + 0x800) % 4095;
            dz = extra_player_info_pointer->unkB8 - gPlayerPointer->z_position;
            dy = (extra_player_info_pointer->unkB4 - gPlayerPointer->y_position) / (gPlayerPointer->animation_state->scale[1] * 0.16666666675);
            dx = extra_player_info_pointer->unkB0_f32 - gPlayerPointer->x_position;
            var_f12 = gPlayerPointer->unkB8;
            d = sqrtf(SQ(dz) + SQ(dx)) / (gPlayerPointer->animation_state->scale[1] * 0.16666666675);
            if (var_f12 == 0.0) {
                var_f12 = 1.0f;
            }
            var_f0 = (d / var_f12) - 1.0f;
            if (var_f0 < 1.0f) {
                var_f0 = 1.0f;
            }
            gPlayerPointer->y_velocity = ((0.0 - D_global_asm_80753CD0[D_global_asm_807FD584] * 0.5 * (var_f0 * var_f0)) - dy) / var_f0;
            gPlayerPointer->y_acceleration = -0.001f;
            if ((var_f0 < 2.0f) || (var_f12 < 2.0)) {
                setYAccelerationFrom80753578();
                gCurrentActorPointer->control_state_progress++;
            }
            if (gCurrentActorPointer->unkFC != 0) {
                gCurrentActorPointer->unkB8 = 0.0f;
                setYAccelerationFrom80753578();
                gCurrentActorPointer->control_state_progress++;
            }
            handleInputsForControlState(1);
            break;
        case 1:
            handleInputsForControlState(0x20);
            playAnimation(gCurrentActorPointer, 0x23);
            gCurrentActorPointer->z_rotation = 0;
            setYAccelerationFrom80753578();
            gCurrentActorPointer->control_state_progress++;
            break;
        case 2:
            handleInputsForControlState(0x20);
            break;
        case 3:
            sfxPlayScriptActorSoundForPlayer(gCurrentActorPointer, 0x10, 0);
            extra_player_info_pointer->unk30 = D_global_asm_80753250[D_global_asm_807FD584];
            gCurrentActorPointer->control_state_progress++;
            // fallthrough
        case 4:
            playerApplyDeceleration();
            handleInputsForControlState(0x30);
            break;
    }
    playerApplyGravityAndMotion();
    renderActor(gCurrentActorPointer, 0);
}
*/

void playerApproachAirVelocity(void) {
    handleInputsForControlState(5);
    if (gCurrentActorPointer->y_velocity < 0.0f) {
        extra_player_info_pointer->unk6C = 0.0f;
    }
    playerApproachVelocity(extra_player_info_pointer->unk70,
                  extra_player_info_pointer->unk6C,
                  extra_player_info_pointer->unk38);
    playerApplyGravityAndMotion();
    renderActor(gCurrentActorPointer, 0);
}

void playerUpdateAirTumble(void) {
    f32 temp_f0;
    f32 temp_f4;

    handleInputsForControlState(0x4A);
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            if (extra_player_info_pointer->unk38 < gCurrentActorPointer->unkB8) {
                playerApplyDeceleration();
                playerApplyGravityAndMotion();
            } else {
                playerApplyFullPhysics();
            }
            temp_f4 = gCurrentActorPointer->unkB8 * 0.025;
            temp_f0 = MAX((f64)(temp_f4), (s32)1.875);
            scriptSetActorRampTarget(gCurrentActorPointer, temp_f0, 0.0f);
            break;
        case 1:
            playerApplyFullPhysics();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerClearPitchRollFlags(Actor *actor) {
    actor->z_rotation = 0;
    actor->x_rotation = 0;
    actor->object_properties_bitfield &= ~1;
}

void playerStateCutsceneIdle(void) {
    s32 song;
    f32 phi_f0;

    handleInputsForControlState(1);
    if ((gCurrentActorPointer->control_state_progress < 3)
        || (camIsPathFlag4Active()
        && (camIsPlayingPath(7)
            || camIsPlayingPath(0)
            || camIsPlayingPath(4)
            || camIsPlayingPath(9)
            || camIsPlayingPath(8)))) {
        mapChunkSetIndexOverride(1);
    }
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            if ((D_global_asm_807FBB68 & 2) == 0) {
                gCurrentActorPointer->noclip_byte = 1;
            }
            break;
        case 1:
            song = MUSIC_10_GUITAR_GAZUMP;
            phi_f0 = 1.0f;
            switch (gCurrentActorPointer->unk58) {
                case ACTOR_DK:
                    song = MUSIC_11_BONGO_BLAST;
                    break;
                case ACTOR_TINY:
                    song = MUSIC_13_SAXOPHONE_SLAM;
                    break;
                case ACTOR_LANKY:
                    song = MUSIC_12_TROMBONE_TREMOR;
                    if (!(D_global_asm_807FBB68 & 2)) {
                        phi_f0 = 0.82f;
                    }
                    break;
                case ACTOR_CHUNKY:
                    song = MUSIC_9_TRIANGLE_TRAMPLE;
                    break;
            }
            playSong(song, phi_f0);
            gCurrentActorPointer->control_state_progress++;
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

// close, doable, regalloc, this function matches if playSoundAtActorPosition is changed to return u8, but that probably isn't correct.
// https://decomp.me/scratch/YQGZn
#if !defined(NONMATCHING) || defined(NMOFF_playerStateTransformSparkles)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_D78D0/playerStateTransformSparkles.s")
#else
// C: imported/global_asm/playerStateTransformSparkles.c (tools/import_fn.py)
#endif

int effectOrbitXZUpdate();

void mapSaveSlotAndTransition(Maps arg0, s32 arg1, s32 arg2, s16 arg3);

/*
void playerStateTransformSparkles(void) {
    s32 pad;
    f32 sp28;

    handleInputsForControlState(1);
    if ((gCurrentActorPointer->control_state_progress == 1) || (gCurrentActorPointer->control_state_progress == 2)) {
        rand();
        sp28 = gCurrentActorPointer->y_position + RandClamp(30);
        rand();
        effectSetDepth(1);
        effectSetSpeed((extra_player_info_pointer->unk23C << 0x10) + (s32)(15.0 * (gCurrentActorPointer->shadow_opacity / 255.0)));
        effectSetCallback(effectOrbitXZUpdate);
        drawSpriteAtPosition(&D_global_asm_8071FC8C, 0.5f, gCurrentActorPointer->x_position, sp28, gCurrentActorPointer->z_position);
    }
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            extra_player_info_pointer->unk23C = 0;
            gCurrentActorPointer->control_state_progress++;
            gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
            gCurrentActorPointer->shadow_opacity = 0xFF;
            break;
        case 1:
            extra_player_info_pointer->unk23C += 0x1E;
            if (extra_player_info_pointer->unk23C > 0x190) {
                extra_player_info_pointer->unk23C = 0x190;
            }
            if (extra_player_info_pointer->unk23C == 0xD2) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x264, 0xFF, 0x64, 0x19);
            }
            if (extra_player_info_pointer->unk23C > 0x12C) {
                extra_player_info_pointer->unk1F0 &= ~0x40;
                gCurrentActorPointer->shadow_opacity -= 5;
                if (gCurrentActorPointer->shadow_opacity < 0xA) {
                    gCurrentActorPointer->control_state_progress++;
                }
            }
            break;
        case 2:
            mapSaveSlotAndTransition(extra_player_info_pointer->unk242, 0, 0, 3);
            gCurrentActorPointer->control_state_progress++;
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}
*/

void playerStatePonytailFloat(void) {
    f32 phi_f0;
    f64 temp;

    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->y_velocity = 0.0f;
            gCurrentActorPointer->unkB8 = 0.0f;
            extra_player_info_pointer->unk30 = 1.0f;
            extra_player_info_pointer->unk2C = 3.0f;
            gCurrentActorPointer->y_acceleration = 2.0f;
            extra_player_info_pointer->unk23C = 0;
            extra_player_info_pointer->unk238 = gCurrentActorPointer->y_position;
            gCurrentActorPointer->control_state_progress++;
            break;
        case 1:
            handleInputsForControlState(0x43);
            mathAngleStepToward(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 0x32);
            gCurrentActorPointer->y_position = extra_player_info_pointer->unk238;
            playerApplyFullPhysics();
            if ((extra_player_info_pointer->unk238 - gCurrentActorPointer->unk168) > 50.0f) {
                gCurrentActorPointer->y_position -= 1.0;
            }
            extra_player_info_pointer->unk238 = gCurrentActorPointer->y_position;
            gCurrentActorPointer->y_position = (mathSinF(extra_player_info_pointer->unk23C) * 10.0) + extra_player_info_pointer->unk238;
            extra_player_info_pointer->unk23C += 0x64;
            phi_f0 = ABS(gCurrentActorPointer->y_position - gCurrentActorPointer->unk168);
            if (phi_f0 < 150.0) {
                gCurrentActorPointer->y_acceleration = ((gCurrentActorPointer->unk168 - gCurrentActorPointer->y_position) / 150.0) * 2.0;
            }
            if (gCurrentActorPointer->unk168 <= gCurrentActorPointer->y_position) {
                gCurrentActorPointer->y_velocity = 0.0f;
                gCurrentActorPointer->y_acceleration = -0.01f;
            }
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStatePonytailTwirl(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->y_velocity = 0.0f;
            gCurrentActorPointer->unkB8 = 0.0f;
            extra_player_info_pointer->unk30 = 2.0f;
            extra_player_info_pointer->unk2C = 5.0f;
            break;
        case 1:
            mathAngleStepToward(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 0x32);
            handleInputsForControlState(0x43);
            gCurrentActorPointer->y_acceleration -= 0.036;
            playerApplyFullPhysics();
            sfxSetChannelTempo(0x6B, 0.995f);
            if ((gCurrentActorPointer->y_velocity <= 0.0f) && (gCurrentActorPointer->y_acceleration < 0.0f)) {
                gCurrentActorPointer->y_velocity = 0.0f;
                gCurrentActorPointer->y_acceleration = -0.01f;
                gCurrentActorPointer->unk168 = 0;
                gCurrentActorPointer->control_state_progress++;
            }
            if (D_global_asm_807FD610[cc_player_index].unk2C & 0x2000) {
                gCurrentActorPointer->control_state_progress = 3;
                gCurrentActorPointer->y_acceleration = -1.0f;
            }
            break;
        case 2:
            mathAngleStepToward(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 0x32);
            handleInputsForControlState(0x43);
            mathAngleStepToward(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 0x32);
            gCurrentActorPointer->unk168++;
            gCurrentActorPointer->y_position += (mathSinF(gCurrentActorPointer->unk168 << 5) * 0.25);
            playerApplyMotionWithHorizontalVelocity();
            sfxSetChannelTempo(0x6B, 0.995f);
            extra_player_info_pointer->unkC0 -= 1;
            if ((extra_player_info_pointer->unkC0 < 0) || (D_global_asm_807FD610[cc_player_index].unk2C & 0x2000)) {
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 3:
            playActorAnimation(gCurrentActorPointer, 0x16A);
            handleInputsForControlState(0x43);
            playerApplyFullPhysics();
            gCurrentActorPointer->control_state_progress++;
            break;
        case 4:
            gCurrentActorPointer->y_acceleration -= 1.0f;
            handleInputsForControlState(0x43);
            playerApplyFullPhysics();
            break;
        case 5:
            sfxStopChannel(0x6B, 0);
            handleInputsForControlState(0x43);
            playerApplyFullPhysics();
            break;
        case 6:
            sfxStopChannel(0x6B, 0);
            handleInputsForControlState(0x43);
            playerApplyFullPhysics();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateHoldMoveRamp(void) {
    f32 phi_f2;

    if (D_global_asm_807FBC58 != 0.0) {
        phi_f2 = D_global_asm_807FBC58;
    } else {
        phi_f2 = gCurrentActorPointer->unkB8;
    }
    scriptSetActorRampTarget(gCurrentActorPointer, (phi_f2 / 25.0f) + 0.25, 2.0f);
    handleInputsForControlState(0x49);
    if ((gCurrentActorPointer->unk6A & 0x10) == 0) {
        playerResumeLocomotion(gCurrentActorPointer);
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateThrowCarried(void) {
    playerClearCarriedItemState();
    handleInputsForControlState(5);
    gCurrentActorPointer->unkB8 = 0.0f;
    gCurrentActorPointer->x_position = ((extra_player_info_pointer->unk22C - gCurrentActorPointer->x_position) * 0.2) + gCurrentActorPointer->x_position;
    gCurrentActorPointer->z_position = ((extra_player_info_pointer->unk234 - gCurrentActorPointer->z_position) * 0.2) + gCurrentActorPointer->z_position;
    mathAngleStepToward(&gCurrentActorPointer->y_rotation, mathAngleBetweenPoints2D(extra_player_info_pointer->unk220, extra_player_info_pointer->unk228, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position), 0x32);
    playerApplyMotion();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateHoldPickup(void) {
    if ((actorTableContains(extra_player_info_pointer->unk1B0) == 0) || ((extra_player_info_pointer->unk1B0->unk54 != extra_player_info_pointer->unk1B4))) {
        extra_player_info_pointer->unk1AC = NULL;
        extra_player_info_pointer->unk1B0 = NULL;
        playerResumeLocomotion(gCurrentActorPointer);
        playerApplyFullPhysics();
        renderActor(gCurrentActorPointer, 0);
        return;
    }
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->unkB8 = 0.0f;
            extra_player_info_pointer->unk4 = 0.0f;
            playerStartPickupApproach(extra_player_info_pointer->unk1B0);
            gCurrentActorPointer->x_position += extra_player_info_pointer->unk78;
            gCurrentActorPointer->z_position += extra_player_info_pointer->unk7C;
            gCurrentActorPointer->y_rotation = extra_player_info_pointer->unk80;
            gCurrentActorPointer->control_state_progress++;
            break;
        case 1:
            gCurrentActorPointer->x_position += extra_player_info_pointer->unk78;
            gCurrentActorPointer->z_position += extra_player_info_pointer->unk7C;
            gCurrentActorPointer->y_rotation = extra_player_info_pointer->unk80;
            break;
        case 2:
            extra_player_info_pointer->unk1AC = extra_player_info_pointer->unk1B0;
            extra_player_info_pointer->unk1B8 = extra_player_info_pointer->unk1AC->unk58;
            actorAppendCallback(extra_player_info_pointer->unk1AC, gCurrentActorPointer, 0x2000, 1, 0, NULL);
            playerRegisterHeldActorFollow(0.4f);
            playerComputePickupHoldPitch();
            gCurrentActorPointer->control_state_progress++;
            break;
        case 3:
            handleInputsForControlState(5);
            playerRegisterHeldActorFollow(0.4f);
            playerComputePickupHoldPitch();
            break;
        case 4:
            handleInputsForControlState(5);
            actorAppendLaunch(gCurrentActorPointer, extra_player_info_pointer->unk1AC, gCurrentPlayer->y_rotation, ((D_global_asm_807533B8[D_global_asm_807FD584] * 3.0) * gCurrentActorPointer->animation_state->scale[0]) / 0.15, 0);
            gCurrentActorPointer->control_state_progress++;
            break;
        case 5:
            handleInputsForControlState(5);
            break;
        case 6:
            extra_player_info_pointer->unk1AC = extra_player_info_pointer->unk1B0;
            extra_player_info_pointer->unk1B8 = extra_player_info_pointer->unk1AC->unk58;
            actorAppendCallback(extra_player_info_pointer->unk1AC, gCurrentActorPointer, 0x2000, 1, 0, NULL);
            playerRegisterHeldActorFollow(0.4f);
            playerComputePickupHoldPitch();
            gCurrentActorPointer->control_state_progress = 3;
            break;
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateCrouch(void) {
    handleInputsForControlState(6);
    if (D_global_asm_807FD610[cc_player_index].unk8 != 0.0f) {
        scriptSetActorRampTarget(gCurrentActorPointer, 3.0f, 0);
    }
    mathAngleStepToward(&gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkA, extra_player_info_pointer->unk48);
    extra_player_info_pointer->unk4 = 0.0f;
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateCrawl(void) {
    handleInputsForControlState(7);
    if (D_global_asm_807FD610[cc_player_index].unk8 != 0.0f) {
        scriptSetActorRampTarget(gCurrentActorPointer, 2.0f, 0);
    }
    mathAngleStepToward(&gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkA, extra_player_info_pointer->unk48);
    extra_player_info_pointer->unk4 = 0.0f;
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateHoldWalk(void) {
    extra_player_info_pointer->unk1F0 &= ~0x1000000;
    playerRegisterHeldActorFollow(1.0f);
    playerRegisterHeldActorAlign();
    playerComputePickupHoldPitch();
    gCurrentActorPointer->control_state = playerSelectCarryMoveState(
        gCurrentActorPointer,
        gCurrentActorPointer->unkB8,
        extra_player_info_pointer->unk4,
        1
    );
    gCurrentActorPointer->control_state_progress = 0;
    handleInputsForControlState(0x37);
    if (!(gCurrentActorPointer->unk6A & 1)) {
        playerUpdateFallAndStepSounds();
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateHoldRun(void) {
    extra_player_info_pointer->unk1F0 &= ~0x1000000;
    playerRegisterHeldActorFollow(1.0f);
    playerRegisterHeldActorAlign();
    playerComputePickupHoldPitch();
    gCurrentActorPointer->control_state = playerSelectCarryMoveState(
        gCurrentActorPointer,
        gCurrentActorPointer->unkB8,
        extra_player_info_pointer->unk4,
        1
    );
    gCurrentActorPointer->control_state_progress = 0;
    handleInputsForControlState(0x37);
    if ((gCurrentActorPointer->unk6A & 1) == 0) {
        playerUpdateFallAndStepSounds();
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateHoldIdle(void) {
    extra_player_info_pointer->unk1F0 &= ~0x1000000;
    handleInputsForControlState(0x3A);
    playerComputePickupHoldPitch();
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            playerRegisterHeldActorFollow(0.5f);
            break;
        case 1:
            playerRegisterHeldActorFollow(0.5f);
            if (extra_player_info_pointer->unk1AC != 0) {
                actorAppendCallback(extra_player_info_pointer->unk1AC, gCurrentActorPointer, 0x2000, 0, 0, 0);
            }
            extra_player_info_pointer->unk1AC = NULL;
            extra_player_info_pointer->unk1B0 = 0;
            gCurrentActorPointer->control_state_progress++;
            break;
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateHoldPutDown(void) {
    extra_player_info_pointer->unk1F0 &= ~0x1000000;
    handleInputsForControlState(1);
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            playerRegisterHeldActorFollow(1.0f);
            gCurrentActorPointer->unkB8 = 0.0f;
            break;
        case 1:
            actorAppendLaunch(gCurrentActorPointer, extra_player_info_pointer->unk1AC, gCurrentPlayer->y_rotation, D_global_asm_807533B8[D_global_asm_807FD584], D_global_asm_8075339C[D_global_asm_807FD584]);
            extra_player_info_pointer->unk1AC = NULL;
            extra_player_info_pointer->unk1B0 = 0;
            gCurrentActorPointer->control_state_progress++;
            gCurrentActorPointer->unkB8 = D_global_asm_80753364[D_global_asm_807FD584];
            gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
            break;
        default:
            if (gCurrentActorPointer->unkB8 != 0.0f) {
                gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                gCurrentActorPointer->unkB8 -= D_global_asm_80753380[D_global_asm_807FD584];
                if (gCurrentActorPointer->unkB8 < 0.0f) {
                    gCurrentActorPointer->unkB8 = 0.0f;
                }
            }
            break;
    }
    playerApplyGravityAndMotion();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateHoldThrow(void) {
    extra_player_info_pointer->unk1F0 &= ~0x1000000;
    handleInputsForControlState(1);
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            playerRegisterHeldActorFollow(1.0f);
            gCurrentActorPointer->unkB8 = 0.0f;
            break;
        case 1:
            actorAppendLaunch(gCurrentActorPointer, extra_player_info_pointer->unk1AC, gCurrentPlayer->y_rotation, D_global_asm_807533F0[D_global_asm_807FD584], D_global_asm_807533D4[D_global_asm_807FD584]);
            extra_player_info_pointer->unk1AC = NULL;
            extra_player_info_pointer->unk1B0 = 0;
            gCurrentActorPointer->control_state_progress++;
            gCurrentActorPointer->unkB8 = D_global_asm_80753364[D_global_asm_807FD584];
            gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
            break;
        default:
            if (gCurrentActorPointer->unkB8 != 0.0f) {
                gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                gCurrentActorPointer->unkB8 -= D_global_asm_80753380[D_global_asm_807FD584];
                if (gCurrentActorPointer->unkB8 < 0.0f) {
                    gCurrentActorPointer->unkB8 = 0.0f;
                }
            }
            break;
    }
    playerApplyGravityAndMotion();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateHoldJump(void) {
    extra_player_info_pointer->unk1F0 &= ~0x1000000;
    playerRegisterHeldActorFollow(1.0f);
    playerComputePickupHoldPitch();
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 0);
            handleInputsForControlState(0x21);
            break;
        case 1:
            gCurrentActorPointer->y_velocity = extra_player_info_pointer->unk54;
            playerSetTerminalVelocity5B0();
            playerUpdateTargetYawFromStick();
            gCurrentActorPointer->control_state_progress++;
            handleInputsForControlState(0x21);
            playerSetBaseGravityIfFalling();
            break;
        case 2:
            playerUpdateFallAndStepSounds();
            handleInputsForControlState(0x39);
            playerSetBaseGravityIfFalling();
            break;
        case 3:
            handleInputsForControlState(0x38);
            setYAccelerationFrom80753578();
            break;
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerInputUpdate12(void) {
    handleInputsForControlState(0x12);
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateWalkToDestPoint(void) {
    f32 dx;
    f32 dz;
    
    if (D_global_asm_807FBB70.unkE4) {    
        extra_player_info_pointer->unkDC = (Actor *)D_global_asm_807FBB70.unkEC;
        extra_player_info_pointer->unk9C = gCurrentActorPointer->x_position;
        extra_player_info_pointer->unkA0 = gCurrentActorPointer->z_position;
        extra_player_info_pointer->unkA4 = D_global_asm_807FBB70.unkD8;
        extra_player_info_pointer->unkA8 = D_global_asm_807FBB70.unkE0;
        extra_player_info_pointer->unkAC_f32 = 0.0f;
        dx = extra_player_info_pointer->unkA4 - extra_player_info_pointer->unk9C;
        dz = extra_player_info_pointer->unkA8 - extra_player_info_pointer->unkA0;
        extra_player_info_pointer->unk94 = sqrtf(SQ(dx) + SQ(dz)) * 0.8;
        extra_player_info_pointer->unk98 = ((mathAtan2(dx, dz) * 4096.0f) / 6.283185482f);
        if (dx) {}
        extra_player_info_pointer->unk4C = -1;
    }
    extra_player_info_pointer->unkAC_f32 += 0.02;
    if (extra_player_info_pointer->unkAC_f32 > 1.0) {
        if (extra_player_info_pointer->unkDC) {
            extra_player_info_pointer->unk98 = (mathAtan2(extra_player_info_pointer->unkDC->x_position - extra_player_info_pointer->unk9C, extra_player_info_pointer->unkDC->z_position - extra_player_info_pointer->unkA0) * 4096.0f) / 6.283185482f;
            if ((s16)extra_player_info_pointer->unk98 == gCurrentActorPointer->y_rotation) {
                playerResumeLocomotion(gCurrentActorPointer);
            }
        }
        extra_player_info_pointer->unkAC_f32 = 1.0f;
    }
    gCurrentActorPointer->x_position = extra_player_info_pointer->unk9C + ((extra_player_info_pointer->unkA4 - extra_player_info_pointer->unk9C) * extra_player_info_pointer->unkAC_f32);
    gCurrentActorPointer->z_position = extra_player_info_pointer->unkA0 + ((extra_player_info_pointer->unkA8 - extra_player_info_pointer->unkA0) * extra_player_info_pointer->unkAC_f32);
    playerApplyMotion();
    playerSelectWalkRunState(gCurrentActorPointer, extra_player_info_pointer->unk94, extra_player_info_pointer->unk94, 0);
    mathAngleStepToward(&gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk98, D_global_asm_8075326C[D_global_asm_807FD584] / 2);
    gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
    renderActor(gCurrentActorPointer, 0);
}

void playerStateWarpFade(void) {
    gCurrentActorPointer->unkB8 = 0.0f;
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->noclip_byte = 1;
            gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
            gCurrentActorPointer->shadow_opacity = 0xFF;
            playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0xE6, 0xFF, 0x7F, 0, 0, 0.3f, 0);
            gCurrentActorPointer->control_state_progress++;
            break;
        case 1:
            gCurrentActorPointer->shadow_opacity -= 0xF;
            if (gCurrentActorPointer->shadow_opacity < 0x10) {
                matrixCacheSetDefaultLimit();
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 2:
            actorClearMovementFlags(gCurrentActorPointer);
            gCurrentActorPointer->x_position = extra_player_info_pointer->unk204;
            gCurrentActorPointer->y_position = extra_player_info_pointer->unk208 + 10.0;
            gCurrentActorPointer->unk8C = gCurrentActorPointer->y_position;
            gCurrentActorPointer->z_position = extra_player_info_pointer->unk20C;
            kongChainInit(0, gCurrentActorPointer->unk178, gCurrentActorPointer->unk58);
            camResetPlayer(gCurrentActorPointer, extra_player_info_pointer->unk1A4);
            screenWipeStart(6);
            extra_player_info_pointer->unk23C = 0x14;
            playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0xE6, 0xFF, 0x7F, 0, 0, 0.3f, 0);
            gCurrentActorPointer->control_state_progress++;
            break;
        case 3:
            extra_player_info_pointer->unk23C -= 1;
            if (extra_player_info_pointer->unk23C == 0) {
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 4:
            gCurrentActorPointer->shadow_opacity += 0xF;
            if (gCurrentActorPointer->shadow_opacity >= 0xF1) {
                gCurrentActorPointer->object_properties_bitfield |= 0x8000;
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 5:
            actorSetInteractionTimer(gCurrentActorPointer);
            matrixCacheRestoreLimit();
            playerResumeLocomotion(gCurrentActorPointer);
            handleInputsForControlState(0x30);
            break;
    }
    playerApplyMotion();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateWarpPad(void) {
    gCurrentActorPointer->unkB8 = 0;
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->noclip_byte = 1;
            if (spawnActor(ACTOR_BANAPORTER, 0x98)) {
                moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentActorPointer, 0.15f);
            }
            gCurrentActorPointer->control_state_progress++;
            break;
        case 1:
            gCurrentActorPointer->control_state_progress++;
            extra_player_info_pointer->unk23C = 4;
            break;
        case 2:
            gCurrentActorPointer->x_position = ((extra_player_info_pointer->unk210 - gCurrentActorPointer->x_position) * 0.5) + gCurrentActorPointer->x_position;
            gCurrentActorPointer->y_position = ((extra_player_info_pointer->unk214 - gCurrentActorPointer->y_position) * 0.5) + gCurrentActorPointer->y_position;
            gCurrentActorPointer->z_position = ((extra_player_info_pointer->unk218 - gCurrentActorPointer->z_position) * 0.5) + gCurrentActorPointer->z_position;
            if (extra_player_info_pointer->unk23C != 0) {
                extra_player_info_pointer->unk23C--;
                if (extra_player_info_pointer->unk23C == 0) {
                    gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
                    gCurrentActorPointer->shadow_opacity = 0;
                }
            }
            break;
        case 3:
            gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
            gCurrentActorPointer->shadow_opacity = 0;
            gCurrentActorPointer->control_state_progress++;
            break;
        case 5:
            extra_player_info_pointer->unk23C = 0x14;
            break;
        case 6:
            extra_player_info_pointer->unk23C -= 1;
            if (extra_player_info_pointer->unk23C == 0) {
                matrixCacheSetDefaultLimit();
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 7:
            global_properties_bitfield &= 0xFFFCFFDF;
            actorClearMovementFlags(gCurrentActorPointer);
            gCurrentActorPointer->x_position = extra_player_info_pointer->unk204;
            gCurrentActorPointer->y_position = extra_player_info_pointer->unk208;
            gCurrentActorPointer->unk8C = gCurrentActorPointer->y_position;
            gCurrentActorPointer->z_position = extra_player_info_pointer->unk20C;
            kongChainInit(0, gCurrentActorPointer->unk178, gCurrentActorPointer->unk58);
            camResetPlayer(gCurrentActorPointer, extra_player_info_pointer->unk1A4);
            extra_player_info_pointer->unk23C = 0x14;
            screenWipeStart(2);
            gCurrentActorPointer->control_state_progress++;
            break;
        case 8:
            global_properties_bitfield |= 0x30020;
            extra_player_info_pointer->unk23C -= 1;
            if (extra_player_info_pointer->unk23C == 0) {
                sfxStartAreaAmbient();
                if (spawnActor(ACTOR_BANAPORTER, 0x98)) {
                    moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentActorPointer, 0.15f);
                }
                gCurrentActorPointer->control_state_progress++;
                extra_player_info_pointer->unk23C = 0xC;
            }
            break;
        case 10:
            if (extra_player_info_pointer->unk23C != 0) {
                extra_player_info_pointer->unk23C--;
                if (extra_player_info_pointer->unk23C == 0) {
                    gCurrentActorPointer->x_position = extra_player_info_pointer->unk210;
                    gCurrentActorPointer->y_position = extra_player_info_pointer->unk214;
                    gCurrentActorPointer->z_position = extra_player_info_pointer->unk218;
                    gCurrentActorPointer->object_properties_bitfield |= 0x8000;
                }
            }
            break;
        case 11:
            handleInputsForControlState(0x20);
            playAnimation(gCurrentActorPointer, 0x1B);
            setYAccelerationFrom80753578();
            gCurrentActorPointer->control_state_progress++;
            break;
        case 12:
        case 13:
            handleInputsForControlState(0x20);
            applyActorYAcceleration();
            break;
        case 14:
            sfxPlayScriptActorSoundForPlayer(gCurrentActorPointer, 0x2F, 0);
            gCurrentActorPointer->control_state_progress++;
            // fallthrough
        case 15:
            actorSetInteractionTimer(gCurrentActorPointer);
            matrixCacheRestoreLimit();
            handleInputsForControlState(0x30);
            break;
    }
    playerApplyMotion();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateKnockbackTumble(void) {
    f32 x2, y2, z2;
    u8 sp63;
    f32 x, y, z;

    handleInputsForControlState(1);
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            extra_player_info_pointer->unk108 = 50.0f;
            gCurrentActorPointer->control_state_progress++;
            break;
        case 1:
            if (extra_player_info_pointer->unk108 != 0.0f) {
                extra_player_info_pointer->unk108 -= 1.0f;
            } else {
                if ((gCurrentActorPointer->y_position - gCurrentActorPointer->floor) < 60.0f) {
                    gCurrentActorPointer->y_position += 1.0f;
                } else {
                    extra_player_info_pointer->unk108 = 150.0f;
                    gCurrentActorPointer->control_state_progress++;
                    camSetTargetScaled(extra_player_info_pointer->unk104, gCurrentActorPointer, 6, 0, 0x1E, 0, 5, 0x2D, 0x14, 0xC8, 0.15f);
                }
            }
            break;
        case 2:
            extra_player_info_pointer->unk108 -= 1.0f;
            if (extra_player_info_pointer->unk108 == 0.0f) {
                extra_player_info_pointer->unk108 = 150.0f;
                gCurrentActorPointer->control_state_progress++;
            }
            gCurrentActorPointer->y_rotation += (120.0 * (0.5 + ABS(mathSinF(extra_player_info_pointer->unkCC))));
            break;
        case 3:
            extra_player_info_pointer->unk108 -= 1.0f;
            if (extra_player_info_pointer->unk108 == 0.0f) {
                extra_player_info_pointer->unk108 = 500.0f;
                gCurrentActorPointer->control_state_progress++;
            }
            gCurrentActorPointer->y_rotation += (120.0 * (0.5 + ABS(mathSinF(extra_player_info_pointer->unkCC))));
            gCurrentActorPointer->x_rotation += (60.0f * mathSinF(extra_player_info_pointer->unkCC + 0x400));
            break;
        case 4:
            setAction(0x1B, NULL, 0);
            extra_player_info_pointer->unk1F0 |= 4;
            gCurrentActorPointer->x_rotation = 0;
            gCurrentActorPointer->y_rotation = 0;
            break;
    }
    extra_player_info_pointer->unkCC = extra_player_info_pointer->unkCC + 6;
    extra_player_info_pointer->unkCC = extra_player_info_pointer->unkCC & 0xFFF;
    if (!(object_timer & 1)) {
        sp63 = RandClamp(65535) % 3;
        getBonePosition(gCurrentActorPointer, 5, &x, &y, &z);
        x += (RandClamp(65535) % 16) - 8;
        y += (RandClamp(65535) % 16) - 8;
        z += (RandClamp(65535) % 16) - 8;
        effectSetFrameDelay(2);
        effectSetDepth(1);
        effectSetCallback(effectPuffRiseUpdate);
        effectSetSpeed(RandClamp(100) + 0x64);
        if (sp63 == 2) {
            drawSpriteAtPosition(&D_global_asm_8071FCC0, 0.5f, x, y, z);
        } else if (sp63 == 1) {
            drawSpriteAtPosition(&D_global_asm_8071FC8C, 0.5f, x, y, z);
        } else {
            drawSpriteAtPosition(&D_global_asm_8071FC58, 0.5f, x, y, z);
        }
    }
    gCurrentActorPointer->y_velocity = 0.0f;
    gCurrentActorPointer->unkB8 = 0.0f;
    playerApplyMotion();
    getBonePosition(gCurrentActorPointer, 0xC, &x2, &y2, &z2);
    createLight(x2, y2, z2, 0.0f, 0.0f, 0.0f, 80.0f, 0, 0xFF, 0xFF, 0);
    renderActor(gCurrentActorPointer, 0);
}

void playerStateWarpShrink(void) {
    f32 var_f4;
    s32 i;

    handleInputsForControlState(1);
    gCurrentActorPointer->unkB8 = 0.0f;
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            gCurrentActorPointer->noclip_byte = 1;
            extra_player_info_pointer->unk23C = 0xA;
            gCurrentActorPointer->control_state_progress++;
            playSoundAtActorPosition(gCurrentActorPointer, 0x2EB, 0xFF, 0x7F, 2);
            break;
        case 1:
            if (extra_player_info_pointer->unk23C >= 2) {
                extra_player_info_pointer->unk23C--;
            } else {
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 2:
            actorClearMovementFlags(gCurrentActorPointer);
            gCurrentActorPointer->x_position = extra_player_info_pointer->unk204;
            gCurrentActorPointer->y_position = extra_player_info_pointer->unk208;
            gCurrentActorPointer->unk8C = gCurrentActorPointer->y_position;
            gCurrentActorPointer->z_position = extra_player_info_pointer->unk20C;
            gCurrentActorPointer->y_rotation = \
            gCurrentActorPointer->unkEE = extra_player_info_pointer->unk21C;
            camResetPlayer(gCurrentActorPointer, extra_player_info_pointer->unk1A4);
            kongChainInit(0, gCurrentActorPointer->unk178, gCurrentActorPointer->unk58);
            gCurrentActorPointer->control_state_progress++;
            break;
        case 3:
            if (extra_player_info_pointer->unk23C < 0xA) {
                extra_player_info_pointer->unk23C++;
            } else {
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 4:
            extra_player_info_pointer->unk268 = 0x3C;
            playerResumeLocomotion(gCurrentActorPointer);
            break;
    }
    var_f4 = (f32)extra_player_info_pointer->unk23C * 0.015;
    for (i = 0; i != 3; i++) {
        gCurrentActorPointer->animation_state->scale[i] = var_f4;
    }
    playerApplyMotion();
    renderActor(gCurrentActorPointer, 0);
}

void playerStepForwardSpeedTowardTarget(f32 arg0) {
    f32 temp_f2;
    f32 phi_f0;

    phi_f0 = extra_player_info_pointer->unk94;
    temp_f2 = extra_player_info_pointer->unk4;
    if (phi_f0 < temp_f2) {
        phi_f0 = phi_f0 + arg0;
        phi_f0 = MIN(temp_f2, phi_f0);
    } else if (temp_f2 < phi_f0) {
        phi_f0 = phi_f0 - arg0;
        phi_f0 = MAX(temp_f2, phi_f0);
    }
    extra_player_info_pointer->unk94 = phi_f0;
}

typedef struct {
    void *unk0; // Used
    s8 unk4; // Used
    Actor *unk8; // Used
    s32 unkC;
    s32 unk10;
} Struct806DC410;

void playerStateSwingHang(void) {
    s32 pad[2];
    f32 sp1C;
    f32 var_f2;
    Struct806DC410 *temp_v0;

    if ((gCurrentActorPointer->control_state_progress != 0) && !(gCurrentActorPointer->unk6A & 0x40)) {
        playerEnterFall(gCurrentActorPointer);
        if (extra_player_info_pointer->unk8C != 0) {
            playerStateGunFall();
        } else {
            playerStateFall();
        }
        return;
    }
    extra_player_info_pointer->unk100 = D_global_asm_80753C84[D_global_asm_807FD584];
    temp_v0 = malloc(sizeof(Struct806DC410));
    temp_v0->unk0 = proxPathFollowerStep;
    temp_v0->unk8 = gCurrentPlayer;
    temp_v0->unk4 = 1;
    actorRegisterGlobalCallback(temp_v0);
    mathAngleStepToward(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 0xC8);
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(5);
            extra_player_info_pointer->unk94 = 0.0f;
            extra_player_info_pointer->unk158 = NULL;
            gCurrentActorPointer->unkEE = extra_player_info_pointer->unk130->y_rotation;
            if (mathAngleDistance(gCurrentActorPointer->y_rotation, extra_player_info_pointer->unk130->y_rotation) >= 0x400) {
                gCurrentActorPointer->unkEE = (gCurrentActorPointer->unkEE + 0x800) & 0xFFF;
            }
            break;
        case 1:
            if (handleInputsForControlState(0x58) == 0) {
                switch (extra_player_info_pointer->unk8) {
                    case 1:
                        sp1C = D_global_asm_80753C30[D_global_asm_807FD584];
                        gCurrentActorPointer->control_state_progress = 3;
                        playAnimation(gCurrentPlayer, 0x6A);
                        break;
                    case 0:
                        sp1C = D_global_asm_80753C68[D_global_asm_807FD584];
                        break;
                    case -1:
                        sp1C = D_global_asm_80753C4C[D_global_asm_807FD584];
                        gCurrentActorPointer->control_state_progress = 4;
                        playAnimation(gCurrentPlayer, 0x6B);
                        break;
                }
                playerStepForwardSpeedTowardTarget(sp1C);
                scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 0.0f);
            }
            break;
        case 2:
            if (handleInputsForControlState(0x58) == 0) {
                if ((extra_player_info_pointer->unk94 == 0.0f) && (extra_player_info_pointer->unk4 == 0.0f)) {
                    gCurrentActorPointer->control_state_progress = 1;
                    playAnimation(gCurrentPlayer, 0x6C);
                } else if ((extra_player_info_pointer->unk94 > 0.0f) && (extra_player_info_pointer->unk4 > 0.0f)) {
                    gCurrentActorPointer->control_state_progress = 3;
                    playAnimation(gCurrentPlayer, 0x6A);
                } else if ((extra_player_info_pointer->unk94 < 0.0f) && (extra_player_info_pointer->unk4 < 0.0f)) {
                    gCurrentActorPointer->control_state_progress = 4;
                    playAnimation(gCurrentPlayer, 0x6B);
                }
                playerStepForwardSpeedTowardTarget(D_global_asm_80753C68[D_global_asm_807FD584]);
                var_f2 = ABS(extra_player_info_pointer->unk94 * 0.025);
                scriptSetActorRampTarget(gCurrentActorPointer, var_f2, 0.0f);
            }
            break;
        case 3:
            if (handleInputsForControlState(0x58) == 0) {
                if (extra_player_info_pointer->unk94 <= 0.0f) {
                    gCurrentActorPointer->control_state_progress = 2;
                }
                switch (extra_player_info_pointer->unk8) {
                    case -1:
                        sp1C = D_global_asm_80753C4C[D_global_asm_807FD584] * 2;
                        break;
                    case 0:
                        sp1C = D_global_asm_80753C68[D_global_asm_807FD584];
                        break;
                    case 1:
                        sp1C = D_global_asm_80753C30[D_global_asm_807FD584];
                        break;
                }
                playerStepForwardSpeedTowardTarget(sp1C);
                var_f2 = ABS(extra_player_info_pointer->unk94 * 0.025);
                scriptSetActorRampTarget(gCurrentActorPointer, var_f2, 0.0f);
            }
            break;
        case 4:
            if (handleInputsForControlState(0x58) == 0) {
                if (extra_player_info_pointer->unk94 >= 0.0f) {
                    gCurrentActorPointer->control_state_progress = 2;
                }
                switch (extra_player_info_pointer->unk8) {
                    case -1:
                        sp1C = D_global_asm_80753C4C[D_global_asm_807FD584];
                        break;
                    case 0:
                        sp1C = D_global_asm_80753C68[D_global_asm_807FD584];
                        break;
                    case 1:
                        sp1C = D_global_asm_80753C30[D_global_asm_807FD584];
                        break;
                }
                playerStepForwardSpeedTowardTarget(sp1C);
                var_f2 = ABS(extra_player_info_pointer->unk94 * 0.025);
                scriptSetActorRampTarget(gCurrentActorPointer, var_f2, 0.0f);
            }
            break;
    }
    playerApplyMotion();
}

// doable, switch case woes, float
#if !defined(NONMATCHING) || defined(NMOFF_playerStateSwingLeap)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_D78D0/playerStateSwingLeap.s")
#else
// C: imported/global_asm/playerStateSwingLeap.c (tools/import_fn.py)
#endif

/*
void playerStateSwingLeap(Actor **arg0, s32 arg1) {
    f32 d;
    f32 dy;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dz;
    s32 var_v0;
    s32 var_v1;

    gCurrentActorPointer->object_properties_bitfield &= ~0x400000;
    gCurrentActorPointer->unk6A &= ~0x40;
    gCurrentActorPointer->z_rotation += (-gCurrentActorPointer->z_rotation * 0.1);
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            playerFindClosestTargetActor();
            gCurrentActorPointer->unkB8 = extra_player_info_pointer->unk14C / 2;
            gCurrentActorPointer->unkEE = extra_player_info_pointer->unk154;
            var_v0 = gCurrentActorPointer->unkEE - gCurrentActorPointer->y_rotation;
            if (var_v0 < -0x800) {
                var_v0 += 0x1000;
            }
            if (var_v0 >= 0x801) {
                var_v0 -= 0x1000;
            }
            if (var_v0 > 0) {
                var_v1 = var_v0;
            } else {
                var_v1 = -var_v0;
            }
            if (var_v1 < 0x400) {
                playAnimation(gCurrentActorPointer, 0x6D);
            } else {
                playAnimation(gCurrentActorPointer, 0x6E);
            }
            mathAngleStepTowardThreshold(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 0x78, 0x600);
            gCurrentActorPointer->y_velocity = extra_player_info_pointer->unk150;
            gCurrentActorPointer->control_state_progress++;
            handleInputsForControlState(0x27);
            extra_player_info_pointer->unk30 /= 2;
            playerApplyGravityAndMotion();
            break;
        case 2:
            if (extra_player_info_pointer->unk158 == 0) {
                playAnimation(gCurrentPlayer, 0x6F);
                gCurrentActorPointer->control_state_progress = 3;
            } else {
            case 1:
                playerFindClosestTargetActor();
                if (gCurrentActorPointer->unk58 == ACTOR_TINY) {
                    handleInputsForControlState(0x28);
                } else {
                    handleInputsForControlState(0x27);
                }
                gCurrentActorPointer->unkB8 = extra_player_info_pointer->unk14C;
                gCurrentActorPointer->unkEE = extra_player_info_pointer->unk154;
                mathAngleStepTowardThreshold(&gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE, 0x78, 0x600);
                extra_player_info_pointer->unkA = gCurrentActorPointer->unkEE;
                extra_player_info_pointer->unk4 = 150.0f;
                extra_player_info_pointer->unk38 = 150.0f;
                if (extra_player_info_pointer->unk158 != 0) {
                    getBonePosition(extra_player_info_pointer->unk158, 1, &x, &y, &z);
                    dx = x - gCurrentPlayer->x_position;
                    dz = z - gCurrentPlayer->z_position;
                    dy = (y - gCurrentPlayer->y_position) / (gCurrentPlayer->animation_state->scale_y * 0.166666666749999998);
                    d = ((sqrtf(SQ(dx) + SQ(dz)) / (gCurrentPlayer->animation_state->scale_y * 0.166666666749999998)) / gCurrentPlayer->unkB8) - 1.0f;
                    if (d < 1.0f) {
                        d = 1.0f;
                    }
                }
                if ((extra_player_info_pointer->unk158 != 0) && (d < 30.0f)) {
                    gCurrentPlayer->y_velocity = (((0.0 - (D_global_asm_80753CD0[D_global_asm_807FD584]) * 0.5 * (d * d)) - dy)) / d;
                    gCurrentPlayer->y_acceleration = -0.001f;
                } else {
                    extra_player_info_pointer->unk158 = 0;
                    setYAccelerationFrom80753578();
                }
                playerApplyGravityAndMotion();
                break;
            }
            break;
        case 3:
            handleInputsForControlState(0x30);
            setYAccelerationFrom80753578();
            playerApplyFullPhysics();
            extra_player_info_pointer->unk30 = 10.0f;
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}
*/

// TODO: Kinda close, good progress made
#if !defined(NONMATCHING) || defined(NMOFF_playerFindClosestTargetActor)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_D78D0/playerFindClosestTargetActor.s")
#else
// C: imported/global_asm/playerFindClosestTargetActor.c (tools/import_fn.py)
#endif

/*
void playerFindClosestTargetActor(void) {
    Actor *temp_s0;
    f32 dx;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f28;
    f32 dz;
    f32 var_f14;
    f32 var_f26;
    s16 temp_s1;
    s16 temp_f16;
    s32 temp_f16_2;
    Actor *temp_v0;
    s32 i;
    Actor *temp_v1;

    temp_v0 = extra_player_info_pointer->unk158;
    var_f26 = 100.0f;
    if ((temp_v0 != NULL) || (gCurrentActorPointer->control_state_progress == 1)) {
        if (temp_v0 == NULL) {
            for (i = 0; i < i < D_global_asm_807FBB34; i++) {
                temp_s0 = D_global_asm_807FB930[i].unk0;
                if (!(temp_s0->object_properties_bitfield & 0x2000) && (temp_s0->object_properties_bitfield & 0x04000000) && (temp_s0 != extra_player_info_pointer->unk130) && (temp_s0 != gCurrentPlayer)) {
                    temp_f16 = ((mathAngleBetweenPointsRad(temp_s0->x_position, temp_s0->z_position, gCurrentPlayer->x_position, gCurrentPlayer->z_position) * 57.29577637f) / 360.0) * 4095.0;
                    dx = temp_s0->x_position - gCurrentPlayer->x_position;
                    temp_s1 = mathAngleDistance(temp_f16, extra_player_info_pointer->unk154);
                    dz = temp_s0->z_position - gCurrentPlayer->z_position;
                    temp_f0_2 = sqrtf(SQ(dx) + SQ(dz));
                    if ((temp_s1 < 0x258) && (temp_f0_2 < var_f26)) {
                        if (gCurrentPlayer->y_position < temp_s0->y_position) {
                            var_f14 = temp_s0->y_position - gCurrentPlayer->y_position;
                        } else {
                            var_f14 = -(temp_s0->y_position - gCurrentPlayer->y_position);
                        }
                        if (var_f14 < 100.0) {
                            extra_player_info_pointer->unk154 = temp_f16;
                            extra_player_info_pointer->unk158 = temp_s0;
                        }
                    }
                }
            }
        } else {
            temp_f16_2 = ((mathAngleBetweenPointsRad(temp_v0->x_position, temp_v0->z_position, gCurrentPlayer->x_position, gCurrentPlayer->z_position) * 57.29577637f) / 360.0) * 4095.0;
            if (mathAngleDistance(temp_f16_2, extra_player_info_pointer->unk154) < 0x258) {
                extra_player_info_pointer->unk154 = temp_f16_2;
            }
        }
    }
}
*/

typedef struct {
    void *unk0; // Used
    s8 unk4; // Used
    Actor *unk8; // Used
    s32 unkC;
    s32 unk10;
} Struct806DD24C;

void playerStateMapPathHang(void) {
    s32 pad[2];
    f32 sp1C;
    f32 temp_f0;
    f32 var_f2;
    u16 temp_v0;
    Struct806DD24C *temp_v0_2;

    if ((gCurrentActorPointer->control_state_progress != 0) && (((!(gCurrentActorPointer->unk6A & 0x40))) || ((gCurrentActorPointer->unk6A & 4) && ((gCurrentActorPointer->unkAC - gCurrentActorPointer->y_position) > 3.0)))) {
        playerEnterFall(gCurrentActorPointer);
        if (extra_player_info_pointer->unk8C != 0) {
            playerStateGunFall();
        } else {
            playerStateFall();
        }
        return;
    }
    extra_player_info_pointer->unk100 = D_global_asm_80753CA4[D_global_asm_807FD584];
    temp_v0_2 = malloc(0x14);
    temp_v0_2->unk0 = proxPathFollowerStep;
    temp_v0_2->unk8 = gCurrentPlayer;
    temp_v0_2->unk4 = 1;
    actorRegisterGlobalCallback(temp_v0_2);
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(5);
            extra_player_info_pointer->unk94 = 0.0f;
            break;
        case 1:
            if (handleInputsForControlState(0x59) == 0) {
                switch (extra_player_info_pointer->unk8) {
                    case 1:
                        sp1C = D_global_asm_80753C30[D_global_asm_807FD584];
                        gCurrentActorPointer->control_state_progress = 3;
                        playAnimation(gCurrentPlayer, 0x71);
                        break;
                    case 0:
                        sp1C = D_global_asm_80753C68[D_global_asm_807FD584];
                        break;
                    case -1:
                        sp1C = D_global_asm_80753C4C[D_global_asm_807FD584];
                        gCurrentActorPointer->control_state_progress = 4;
                        playAnimation(gCurrentPlayer, 0x72);
                        break;
                }
                playerStepForwardSpeedTowardTarget(sp1C);
                scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 0.0f);
            }
            break;
        case 2:
            if (handleInputsForControlState(0x59) == 0) {
                if ((extra_player_info_pointer->unk94 == 0.0f) && (extra_player_info_pointer->unk4 == 0.0f)) {
                    gCurrentActorPointer->control_state_progress = 1;
                    playAnimation(gCurrentPlayer, 0x73);
                } else if ((extra_player_info_pointer->unk94 > 0.0f) && (extra_player_info_pointer->unk4 > 0.0f)) {
                    gCurrentActorPointer->control_state_progress = 3;
                    playAnimation(gCurrentPlayer, 0x71);
                } else if ((extra_player_info_pointer->unk94 < 0.0f) && (extra_player_info_pointer->unk4 < 0.0f)) {
                    gCurrentActorPointer->control_state_progress = 4;
                    playAnimation(gCurrentPlayer, 0x72);
                }
                playerStepForwardSpeedTowardTarget(D_global_asm_80753C68[D_global_asm_807FD584]);
                var_f2 = ABS(extra_player_info_pointer->unk94 * 0.025);
                scriptSetActorRampTarget(gCurrentActorPointer, var_f2, 0.0f);
            }
            break;
        case 3:
            if (handleInputsForControlState(0x59) == 0) {
                if (extra_player_info_pointer->unk94 <= 0.0f) {
                    gCurrentActorPointer->control_state_progress = 2;
                }
                switch (extra_player_info_pointer->unk8) {
                    case -1:
                        sp1C = D_global_asm_80753C4C[D_global_asm_807FD584] * 2;
                        break;
                    case 0:
                        sp1C = D_global_asm_80753C68[D_global_asm_807FD584];
                        break;
                    case 1:
                        sp1C = D_global_asm_80753C30[D_global_asm_807FD584];
                        break;
                }
                playerStepForwardSpeedTowardTarget(sp1C);
                var_f2 = ABS(extra_player_info_pointer->unk94 * 0.025);
                scriptSetActorRampTarget(gCurrentActorPointer, var_f2, 0.0f);
            }
            break;
        case 4:
            if (handleInputsForControlState(0x59) == 0) {
                if (extra_player_info_pointer->unk94 >= 0.0f) {
                    gCurrentActorPointer->control_state_progress = 2;
                }
                switch (extra_player_info_pointer->unk8) {
                    case -1:
                        sp1C = D_global_asm_80753C4C[D_global_asm_807FD584];
                        break;
                    case 0:
                        sp1C = D_global_asm_80753C68[D_global_asm_807FD584];
                        break;
                    case 1:
                        sp1C = D_global_asm_80753C30[D_global_asm_807FD584];
                        break;
                }
                playerStepForwardSpeedTowardTarget(sp1C);
                var_f2 = ABS(extra_player_info_pointer->unk94 * 0.025);
                scriptSetActorRampTarget(gCurrentActorPointer, var_f2, 0.0f);
            }
            break;
    }
    playerApplyMotion();
}

void playerStateMapPathJumpOff(void) {
    gCurrentActorPointer->unkFA = 0x12C;
    playerSetUnk586Flag();
    switch (gCurrentActorPointer->control_state_progress) {
        case 1:
            gCurrentActorPointer->unkEE = (gCurrentActorPointer->y_rotation + 0x800) & 0xFFF;
            gCurrentActorPointer->y_velocity = D_global_asm_80753CB4[D_global_asm_807FD584];
            gCurrentActorPointer->unkB8 = 100.0f;
            playerSetTerminalVelocity5B0();
            gCurrentActorPointer->control_state_progress++;
            extra_player_info_pointer->unk3C = 3;
            handleInputsForControlState(0x29);
            extra_player_info_pointer->unk2C = 30.0f;
            extra_player_info_pointer->unk48 = 0x64;
            playerSetBaseGravityIfFalling();
            extra_player_info_pointer->unk30 /= 2;
            playerApplyGravityAndMotion();
            break;
        case 2:
            if (gCurrentActorPointer->unk58 == ACTOR_TINY) {
                handleInputsForControlState(0x2A);
            } else {
                handleInputsForControlState(0x29);
            }
            extra_player_info_pointer->unk38 = 150.0f;
            playerUpdateFallAndStepSounds();
            playerSetBaseGravityIfFalling();
            if (D_global_asm_807FD610[cc_player_index].unk8 != 0.0f) {
                mathAngleStepToward(&gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkA, extra_player_info_pointer->unk48);
            }
            if (extra_player_info_pointer->unk3C != 0) {
                playerApplyGravityAndMotion();
                extra_player_info_pointer->unk3C += -1;
            } else {
                playerApplyFullPhysics();
            }
            break;
        case 3:
            handleInputsForControlState(0x30);
            setYAccelerationFrom80753578();
            playerApplyFullPhysics();
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

// doable
#if !defined(NONMATCHING) || defined(NMOFF_playerStateLedgeHang)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_D78D0/playerStateLedgeHang.s")
#else
// C: imported/global_asm/playerStateLedgeHang.c (tools/import_fn.py)
#endif

extern f32 D_global_asm_80753D70[];
extern f32 D_global_asm_80753D8C[];

extern s16 D_global_asm_80753DA8[];
extern s16 D_global_asm_80753DB8[];

/*
void playerStateLedgeHang(void) {
    f32 sp64;
    u8 sp62;
    s16 sp60;
    f32 sp50;
    u8 sp4F;
    s8 sp4C;
    s16 sp4A;
    u8 sp49;
    f32 var_f2;
    s32 var_t6;
    s32 var_v0;
    s32 var_v0_2;
    u8 var_a2_2;
    u8 var_v1_2;

    sp49 = 0;
    if (character_change_array[cc_player_index].unk2C0 == 1) {
        sp50 = D_global_asm_80753D70[D_global_asm_807FD584];
    } else {
        sp50 = D_global_asm_80753D8C[D_global_asm_807FD584];
    }
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            handleInputsForControlState(0x5A);
            extra_player_info_pointer->unkEC = gCurrentActorPointer->y_rotation;
            extra_player_info_pointer->unkF8 = 5;
            gCurrentActorPointer->control_state_progress = 2;
            break;
        case 1:
        case 2:
        case 3:
            if (extra_player_info_pointer->unkF8 != 0) {
                extra_player_info_pointer->unkF8--;
            }
            if (handleInputsForControlState(0x5A) == 0) {
                switch (extra_player_info_pointer->unk8) {
                    case -1:
                        if (gCurrentActorPointer->control_state_progress == 1) {
                            var_f2 = MAX(gCurrentActorPointer->unkB8 * 0.025, 0.1);
                            scriptSetActorRampTarget(gCurrentActorPointer, var_f2, 1.0f);
                            // scriptSetActorRampTarget(gCurrentActorPointer, 0.1, var_f2, 1.0f);
                        } else {
                            playAnimation(gCurrentPlayer, 0x77);
                            gCurrentActorPointer->control_state_progress = 1;
                        }
                        break;
                    case 0:
                        if (gCurrentActorPointer->control_state_progress != 2) {
                            playAnimation(gCurrentPlayer, 0x76);
                            gCurrentActorPointer->control_state_progress = 2;
                        }
                        break;
                    case 1:
                        if (gCurrentActorPointer->control_state_progress == 3) {
                            var_f2 = MAX(gCurrentActorPointer->unkB8 * 0.025, 0.1);
                            // scriptSetActorRampTarget(0.1, gCurrentActorPointer, var_f2_2, 0, gCurrentActorPointer);
                            scriptSetActorRampTarget(gCurrentActorPointer, var_f2, 0);
                        } else {
                            playAnimation(gCurrentPlayer, 0x78);
                            gCurrentActorPointer->control_state_progress = 3;
                        }
                        break;
                }
            }
            gCurrentActorPointer->y_velocity = 0.0f;
            gCurrentActorPointer->unkB8 = extra_player_info_pointer->unk4;
            if (playerProbeLedgeAhead(gCurrentActorPointer, &sp64, 1, 15.0f) != 0) {
                if ((gCurrentActorPointer->y_position <= sp64) && (((sp64 - sp50) - gCurrentActorPointer->y_position) < 10.0f) && (collisionIsFloorGrabbable() != 0)) {
                    gCurrentActorPointer->y_position = sp64 - sp50;
                    sp49 = 1;
                }
            }
            if (gCurrentActorPointer->unkB8 < 0) {
                gCurrentActorPointer->unkB8 = ABS(gCurrentActorPointer->unkB8);
                gCurrentActorPointer->unkEE = gCurrentActorPointer->unkF4 + 0xA;
                sp60 = (extra_player_info_pointer->unkEA + 0x400) & 0xFFF;
            } else if (gCurrentActorPointer->unkB8 > 0) {
                gCurrentActorPointer->unkEE = gCurrentActorPointer->unkF6 - 0xA;
                sp60 = (extra_player_info_pointer->unkEA - 0x400) & 0xFFF;
            }
            sp62 = actorSetTargetAngleAndCheck(gCurrentActorPointer, sp60);
            if (sp62 == 0) {
                gCurrentActorPointer->unkB8 = 0;
            }
            extra_player_info_pointer->unkEC = mathAngleArcMidpoint(gCurrentActorPointer->unkF4, gCurrentActorPointer->unkF6) + 0x800;
            extra_player_info_pointer->unkEC &= 0xFFF;
            gCurrentActorPointer->y_rotation = mathAngleEaseToward(gCurrentActorPointer->y_rotation, extra_player_info_pointer->unkEC, 3.0f);
            gCurrentActorPointer->x_position = extra_player_info_pointer->unkE0;
            gCurrentActorPointer->z_position = extra_player_info_pointer->unkE4;
            if ((sp62 == 0) || (gCurrentActorPointer->unkB8 == 0.0)) {
                gCurrentActorPointer->object_properties_bitfield |= 0x800;
            } else {
                gCurrentActorPointer->object_properties_bitfield &= ~0x800;
            }
            break;
    }
    var_v0 = D_global_asm_807FD610[cc_player_index].unk2F < -0x32 && (D_global_asm_807FD610[cc_player_index].unk2C & Z_TRIG) != 0;
    if (character_change_array[cc_player_index].unk2C0 == 1) {
        var_a2_2 = (var_v0 | ((gCurrentActorPointer->y_position - gCurrentActorPointer->floor) < D_global_asm_80753DA8[D_global_asm_807FD584]));
    } else {
        var_a2_2 = (var_v0 | ((gCurrentActorPointer->y_position - gCurrentActorPointer->floor) < D_global_asm_80753DB8[D_global_asm_807FD584]));
    }
    var_v1_2 = 0;
    if (extra_player_info_pointer->unkF8 == 0) {
        var_v0_2 = gCurrentActorPointer->unkFC == 0 || sp49 == 0;
        // var_v0_2 = gCurrentActorPointer->unkFC == 0;
        // if (var_v0_2 == 0) {
        //     var_v0_2 = sp49 == 0;
        // }
        sp4F = var_v0_2;
        collisionGetFloorTilt(&sp4C, &sp4A);
        var_v1_2 = sp4F;
        if (sp4A < 0x385) {
            sp4F = (var_v0_2 | 1);
        }
    }
    if ((var_a2_2 != 0) || (sp4F != 0)) {
        extra_player_info_pointer->unkFC_s32 = 0x14;
        playerResumeLocomotion(gCurrentActorPointer);
        gCurrentActorPointer->object_properties_bitfield &= ~0x800;
    }
    if ((D_global_asm_807FD610[cc_player_index].unk2F >= 0x33) && (extra_player_info_pointer->unkF8 == 0) && (var_v1_2 == 0)) {
        playAnimation(gCurrentPlayer, 0x79);
        gCurrentActorPointer->control_state = 0x5C;
        gCurrentActorPointer->control_state_progress = 0;
        extra_player_info_pointer->unkF0_f32 = gCurrentActorPointer->y_position + sp50;
        extra_player_info_pointer->unkF4_f32 = extra_player_info_pointer->unkF0_f32;
    }
    actorStepPhysics(gCurrentActorPointer, gCurrentActorPointer->unkEE, gCurrentActorPointer->unkEE);
    actorApplyVelocity(gCurrentActorPointer);
    actorSkipFloorSnap();
    actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0);
    renderActor(gCurrentActorPointer, 0);
}
*/

// Jumptable
#if !defined(NONMATCHING) || defined(NMOFF_playerStateLedgeClimb)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_D78D0/playerStateLedgeClimb.s")
#else
// C: imported/global_asm/playerStateLedgeClimb.c (tools/import_fn.py)
#endif

/*
void playerStateLedgeClimb(void) {
    f32 z;
    f32 y;
    f32 x;
    f32 var_f2;
    f32 sp3C;

    gCurrentActorPointer->y_velocity = 0.0f;
    gCurrentActorPointer->unkB8 = 0.0f;
    handleInputsForControlState(1);
    if (playerProbeLedgeAhead(gCurrentActorPointer, &sp3C, 1, 15.0f)) {
        extra_player_info_pointer->unkF0_f32 = sp3C;
    }
    if (ABS_DIFF(extra_player_info_pointer->unkF4_f32, extra_player_info_pointer->unkF0_f32) > 20.0) {
        playerEnterFall(gCurrentActorPointer);
        renderActor(gCurrentActorPointer, 0);
        return;
    }
    extra_player_info_pointer->unkF4_f32 = extra_player_info_pointer->unkF0_f32;
    gCurrentActorPointer->object_properties_bitfield |= 0x08000000;
    renderActor(gCurrentActorPointer, 0);
    actorCheckBoundsAndMotion(gCurrentActorPointer);
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            switch (gCurrentActorPointer->unk58) {
                case ACTOR_LANKY:
                    if (gCurrentActorPointer->animation_state->unk0->unk4 < 25.0f) {
                        getBonePosition(gCurrentActorPointer, 7, &x, &y, &z);
                        gCurrentActorPointer->y_position = extra_player_info_pointer->unkF0_f32 - (y - gCurrentActorPointer->y_position);
                    }
                    if (gCurrentActorPointer->animation_state->unk0->unk4 < 25.0f) {
                        gCurrentActorPointer->x_position = extra_player_info_pointer->unkE0;
                        gCurrentActorPointer->z_position = extra_player_info_pointer->unkE4;
                    } else if (gCurrentActorPointer->animation_state->unk0->unk4 < 31.0f) {
                        gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                        gCurrentActorPointer->unkB8 = 70.0f;
                        gCurrentActorPointer->y_position = extra_player_info_pointer->unkF0_f32;
                    } else {
                        gCurrentActorPointer->y_position = extra_player_info_pointer->unkF0_f32;
                    }
                    break;
                case ACTOR_TINY:
                    if (gCurrentActorPointer->animation_state->unk0->unk4 < 17.0f) {
                        getBonePosition(gCurrentActorPointer, 7, &x, &y, &z);
                        gCurrentActorPointer->y_position = extra_player_info_pointer->unkF0_f32 - (y - gCurrentActorPointer->y_position);
                    }
                    if (gCurrentActorPointer->animation_state->unk0->unk4 < 19.0f) {
                        gCurrentActorPointer->x_position = extra_player_info_pointer->unkE0;
                        gCurrentActorPointer->z_position = extra_player_info_pointer->unkE4;
                    } else if (gCurrentActorPointer->animation_state->unk0->unk4 < 29.0f) {
                        gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                        gCurrentActorPointer->unkB8 = 40.0f;
                        gCurrentActorPointer->y_position = extra_player_info_pointer->unkF0_f32;
                    } else {
                        gCurrentActorPointer->y_position = extra_player_info_pointer->unkF0_f32;
                    }
                    break;
                case ACTOR_DK:
                    getBonePosition(gCurrentActorPointer, 7, &x, &y, &z);
                    gCurrentActorPointer->y_position = extra_player_info_pointer->unkF0_f32 - (y - gCurrentActorPointer->y_position);
                    if (gCurrentActorPointer->animation_state->unk0->unk4 > 16.0f) {
                        gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                        gCurrentActorPointer->y_position = extra_player_info_pointer->unkF0_f32;
                        gCurrentActorPointer->unkB8 = 30.0f;
                    } else {
                        gCurrentActorPointer->x_position = extra_player_info_pointer->unkE0;
                        gCurrentActorPointer->z_position = extra_player_info_pointer->unkE4;
                    }
                    break;
                case ACTOR_CHUNKY:
                case ACTOR_KRUSHA:
                    if (gCurrentActorPointer->animation_state->unk0->unk4 < 18.0f) {
                        getBonePosition(gCurrentActorPointer, 7, &x, &y, &z);
                        gCurrentActorPointer->y_position = extra_player_info_pointer->unkF0_f32 - (y - gCurrentActorPointer->y_position);
                        gCurrentActorPointer->x_position = extra_player_info_pointer->unkE0;
                        gCurrentActorPointer->z_position = extra_player_info_pointer->unkE4;
                    } else if (gCurrentActorPointer->animation_state->unk0->unk4 < 26.0f) {
                        gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                        gCurrentActorPointer->unkB8 = 50.0f;
                        gCurrentActorPointer->y_position = extra_player_info_pointer->unkF0_f32;
                    } else {
                        if (ABS_DIFF(gCurrentActorPointer->floor, extra_player_info_pointer->unkF0_f32) >= 20.0) {
                            playerEnterFall(gCurrentActorPointer);
                        } else {
                            gCurrentActorPointer->y_position = gCurrentActorPointer->floor;
                        }
                    }
                    break;
                default:
                    getBonePosition(gCurrentActorPointer, 7, &x, &y, &z);
                    gCurrentActorPointer->y_position = extra_player_info_pointer->unkF0_f32 - (y - gCurrentActorPointer->y_position);
                    if (gCurrentActorPointer->animation_state->unk0->unk4 > 14.0f) {
                        gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                        gCurrentActorPointer->unkB8 = 10.0f;
                        gCurrentActorPointer->y_position = extra_player_info_pointer->unkF0_f32;
                    } else {
                        gCurrentActorPointer->x_position = extra_player_info_pointer->unkE0;
                        gCurrentActorPointer->z_position = extra_player_info_pointer->unkE4;
                    }
                    break;
            }
            playerApplyMotion();
            break;
        case 1:
            playerApplyMotion();
            if (ABS_DIFF(gCurrentActorPointer->floor, extra_player_info_pointer->unkF0_f32) < 20.0) {
                gCurrentActorPointer->y_position = gCurrentActorPointer->floor;
                gCurrentActorPointer->unk6A |= 1;
                gCurrentActorPointer->y_velocity = -50.0f;
                playerResumeLocomotion(gCurrentActorPointer);
            } else {
                playerEnterFall(gCurrentActorPointer);
            }
            break;
    }
    renderActor(gCurrentActorPointer, 0);
    actorCheckWorldBounds(gCurrentActorPointer);
}
*/

void playerStateCutsceneTransition(void) {
    extra_player_info_pointer->unk4 = 0.0f;
    if (!handleInputsForControlState(1)) {
        if (gCurrentActorPointer->unk6A & 1) {
            playerSelectWalkRunState(gCurrentActorPointer, gCurrentActorPointer->unkB8, 0.0f, 1);
        }
    }
    if (current_map == MAP_CAVES_BEETLE_RACE) {
        extra_player_info_pointer->unk30 = D_global_asm_80753250[D_global_asm_807FD584] * 5.0;
    }
    playerApplyFullPhysics();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateCutscenePause(void) {
    if (gCurrentActorPointer->control_state_progress == 0) {
        camSetTarget(extra_player_info_pointer->unk104, gCurrentActorPointer, 4, 0x800, 0x32, 0, 5, 0x32, 0x14, 0, 0.2f);
        gCurrentActorPointer->control_state_progress++;
    }
    playerApplyImpactRumble(1);
    extra_player_info_pointer->unk30 = D_global_asm_80750FDC;
}

void playerStateBarrelBlast(void) {
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            camSetTargetScaled(extra_player_info_pointer->unk104, gCurrentActorPointer, 4, 0, 0x19, 0, 5, -3, 0xA, 0, 0.15f);
            playAnimation(gCurrentActorPointer, 0x85);
            gCurrentActorPointer->control_state_progress++;
            // fallthrough
        case 2:
            camSetTargetScaled(extra_player_info_pointer->unk104, gCurrentActorPointer, 4, 0x396, 0x19, 0, 5, 0xB, 0xB, 0, 0.15f);
            gCurrentActorPointer->control_state_progress++;
            break;
        case 4:
            camSetTargetScaled(extra_player_info_pointer->unk104, gCurrentActorPointer, 4, 0xE74, 0x14, 0, 5, 0x13, 0xA, 0, 0.15f);
            gCurrentActorPointer->control_state_progress++;
            break;
        case 6:
            camSetTargetScaled(extra_player_info_pointer->unk104, gCurrentActorPointer, 4, 0x800, 0x11, 0, 5, 0x29, 0xA, 0, 0.15f);
            gCurrentActorPointer->control_state_progress++;
            break;
        case 8:
            camResetPlayer(gCurrentActorPointer, 0);
            extra_player_info_pointer->unk1F0 |= 4;
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateResumeFromCutscene(void) {
    if (gCurrentActorPointer->control_state_progress == 1) {
        camResumePath();
        gCurrentActorPointer->control_state_progress++;
        playerResumeLocomotion(gCurrentActorPointer);
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateDialogueWait(void) {
    BoulderAAD *aaD;
    s8 cutsceneIndex;
    s32 i;

    handleInputsForControlState(1);
    playerClearPitchRollFlags(gCurrentActorPointer);
    switch (gCurrentActorPointer->control_state_progress) {
        case 0:
            // Have all fairies been photographed?
            if (countBananaFairies() == 20) {
                cutsceneIndex = 0x1A;
            } else {
                cutsceneIndex = 0x11;
            }
            playCutscene(gCurrentActorPointer, cutsceneIndex, 5);
            gCurrentActorPointer->control_state_progress = 1;
            break;
        case 1:
            global_properties_bitfield &= 0xFFFEFFCF;
            spawnActor(ACTOR_FAIRY_REFILL, 0x3D);
            moveAndScaleActorToAnother(
                gLastSpawnedActor,
                gCurrentActorPointer,
                gCurrentActorPointer->animation_state->scale_y * 2
            );
            gLastSpawnedActor->object_properties_bitfield |= 0x40000000;
            gLastSpawnedActor->y_rotation += 0x800;
            gLastSpawnedActor->y_rotation &= 0xFFF;
            gLastSpawnedActor->unk11C = gCurrentActorPointer;
            playActorAnimation(gLastSpawnedActor, 0x2B7);
            aaD = gLastSpawnedActor->additional_data_pointer;
            aaD->unk10 = gCurrentActorPointer;
            aaD->unk18 = gCurrentActorPointer->unk12C;
            if (aaD->unk18 == -1) {
                aaD->unk18 = 0;
            }
            aaD->unk16 = gCurrentActorPointer->z_rotation;
            aaD->unk14 = gCurrentActorPointer->x_rotation;
            lightGetColor((f32 *)aaD, (f32 *)&aaD->unk4, (f32 *)&aaD->unk8, aaD->unk18);
            lightSetColor(1.0f, 1.0f, 1.0f, aaD->unk18);
            spawnActor(ACTOR_SPOTLIGHT, 0xA8);
            moveAndScaleActorToAnother(gLastSpawnedActor,
                          gCurrentActorPointer,
                          gCurrentActorPointer->animation_state->scale_x);
            gLastSpawnedActor->object_properties_bitfield |= 0x40000000;
            aaD->unkC = gLastSpawnedActor;
            aaD->unk1E = countBananaFairies() == 20; // Have all fairies been photographed?
            gCurrentActorPointer->control_state_progress = 2;
            break;
        case 2:
            if (currentActorTestClearFlag()) {
                currentActorClearFlag();
                effectSpawnKongRing();
                playSong(MUSIC_59_GENERIC_TWINKLY_SOUNDS, 1.0f);
                gCurrentActorPointer->control_state_progress = 3;
            }
            // fallthrough
        case 3:
            if (currentActorTestClearFlag()) {
                PlayerAdditionalActorData *PaaD = gCurrentActorPointer->PaaD;
                currentActorClearFlag();
                playerResumeLocomotion(gCurrentActorPointer);
                healthRefill(PaaD->unk1A4);

                for (i = 0; i < 4; i++) {
                    changeCollectableCount(D_global_asm_80750FE0[i], 0, 9999);
                    slotQueueUpdate(D_global_asm_80750FE0[i], 0, 0);
                }
            }
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void playerStateDialogueHold(void) {
    PlayerAdditionalActorData *PaaD = gCurrentActorPointer->PaaD;
    setAction(0x5C, NULL, cc_player_index);
    if (D_global_asm_80750AB8 == 0) {
        character_change_array[PaaD->unk1A4].unk2EA = 1;
    }
    character_change_array[PaaD->unk1A4].unk2EB = 1;
    gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
    gCurrentActorPointer->shadow_opacity -= gCurrentActorPointer->shadow_opacity < 4 ? gCurrentActorPointer->shadow_opacity : 4;
    if (gCurrentActorPointer->shadow_opacity == 0) {
        if (D_global_asm_80750AB8 == 0) {
            character_change_array[PaaD->unk1A4].does_player_exist = 0;
        }
        gCurrentActorPointer->object_properties_bitfield &= -5;
    }
    playerApplyGravityAndMotion();
    renderActor(gCurrentActorPointer, 0);
}

void playerStateShrinkToPoint(void) {
    PlayerAdditionalActorData *PaaD = gCurrentActorPointer->PaaD;
    gCurrentActorPointer->animation_state->scale_x = gCurrentActorPointer->animation_state->scale_x * 0.92;
    gCurrentActorPointer->animation_state->scale_y = gCurrentActorPointer->animation_state->scale_x;
    gCurrentActorPointer->animation_state->scale_z = gCurrentActorPointer->animation_state->scale_x;
    gCurrentActorPointer->x_position += (PaaD->unk22C - gCurrentActorPointer->x_position) * 0.125f;
    gCurrentActorPointer->y_position += (PaaD->unk230 - gCurrentActorPointer->y_position) * 0.125f;
    gCurrentActorPointer->z_position += (PaaD->unk234 - gCurrentActorPointer->z_position) * 0.125f;
    gCurrentActorPointer->x_rotation += 0xFF;
    renderActor(gCurrentActorPointer, 0);
}

void playerStateGrowFromPoint(void) {
    PlayerAdditionalActorData *PaaD = gCurrentActorPointer->PaaD;

    gCurrentActorPointer->animation_state->scale_x *= 1.08;
    if (0.15 < gCurrentActorPointer->animation_state->scale_x) {
        gCurrentActorPointer->animation_state->scale_x = 0.15f;
        gCurrentActorPointer->control_state = 0xC;
        gCurrentActorPointer->control_state_progress = 0;
        gCurrentActorPointer->x_rotation = -0xFF;
    }
    gCurrentActorPointer->animation_state->scale_y = gCurrentActorPointer->animation_state->scale_x;
    gCurrentActorPointer->animation_state->scale_z = gCurrentActorPointer->animation_state->scale_x;
    gCurrentActorPointer->x_position += PaaD->unk220;
    gCurrentActorPointer->z_position += PaaD->unk228;
    gCurrentActorPointer->x_rotation += 0xFF;
    gCurrentActorPointer->x_rotation &= 0xFFF;
    renderActor(gCurrentActorPointer, 0);
}
