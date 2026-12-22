
#include "common.h"
void func_global_asm_80737924(s32);

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    f32 unk2C;
    s32 unk30;
    u8 *unk34;
    s32 unk38;
    s16 unk3C;
    u8 unk3E;
    u8 unk3F;
    u8 unk40;
} AAD_global_asm_806E7C70;

extern s16 D_global_asm_80750338;
extern u8 D_global_asm_80750AB8;
extern f32 D_global_asm_80750FF8;
extern f32 D_global_asm_80750FFC;
extern f32 D_global_asm_80751000;

// .data
extern f32 D_global_asm_807535CC[];
extern f32 D_global_asm_807537E0[];
extern s16 D_global_asm_8075386C[];
extern s16 D_global_asm_8075388C[];
extern f32 D_global_asm_8075389C[];
extern s16 D_global_asm_807538C8[];
extern s16 D_global_asm_807539DC[];
extern s16 D_global_asm_807539EC[];
extern s16 D_global_asm_80753A98[];
extern f32 D_global_asm_80753AA8[];
extern f32 D_global_asm_80753AC4[];
extern f32 D_global_asm_80753B18[];

extern u32 D_global_asm_80767CC0;

extern s32 D_global_asm_807FBB68;
extern f32 D_global_asm_807FD888;

void playerInputTryEnterFairyCamera(s16 arg0);

void playerInputCheckAButtonScriptTrigger(void) {
    if (!(D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG) && D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        playAnimation(gCurrentActorPointer, 0x37);
        gCurrentActorPointer->control_state_progress = 4;
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
}

void playerInputHandleBButtonDiveAttack(void) {
    if (!(D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG)) {
        playAnimation(gCurrentActorPointer, 0x37);
        gCurrentActorPointer->control_state_progress = 4;
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
}

void playerInputHandleBButtonRollingAttack(void) {
    extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    scriptSetActorRampTarget(gCurrentActorPointer, 2.0f, 0);
    playAnimation(gCurrentActorPointer, 0x38);
    gCurrentActorPointer->control_state_progress = 7;
}

void playerInputHandleBButtonSlideAttack(void) {
    playAnimation(gCurrentActorPointer, 0x39);
    gCurrentActorPointer->control_state_progress = 7;
}

void playerInputSetSubstate6(void) {
    gCurrentActorPointer->control_state_progress = 6;
}

void playerInputHandleBButtonComboPunch(void) {
    if (!(D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG)) {
        if (D_global_asm_807FD610[cc_player_index].unk2C & B_BUTTON) {
            extra_player_info_pointer->unk12 = gCurrentActorPointer->z_rotation;
            extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
            if (extra_player_info_pointer->unk10 == 0) {
                extra_player_info_pointer->unk38 = D_global_asm_80753AC4[D_global_asm_807FD584];
                playAnimation(gCurrentActorPointer, 0x36);
            } else {
                extra_player_info_pointer->unk38 = D_global_asm_80753AA8[D_global_asm_807FD584];
            }
            extra_player_info_pointer->unk10 = D_global_asm_80753A98[D_global_asm_807FD584];
            extra_player_info_pointer->unk5C = D_global_asm_80767CC0;
        } else if (!(D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON)) {
            extra_player_info_pointer->unk12 = gCurrentActorPointer->z_rotation;
            extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
            if (extra_player_info_pointer->unk10 == 0) {
                extra_player_info_pointer->unk10 = 1;
                extra_player_info_pointer->unk38 = D_global_asm_80753AA8[D_global_asm_807FD584];
            }
        }
    }
}

void playerInputHandleBButtonAttack(void) {
    if (!(D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG)) {
        extra_player_info_pointer->unk12 = gCurrentActorPointer->z_rotation;
        extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
        if (extra_player_info_pointer->unk10 == 0) {
            extra_player_info_pointer->unk38 = D_global_asm_80753AC4[D_global_asm_807FD584];
            playAnimation(gCurrentActorPointer, 0x36);
        } else {
            extra_player_info_pointer->unk38 = D_global_asm_80753AA8[D_global_asm_807FD584];
        }
        extra_player_info_pointer->unk10 = D_global_asm_80753A98[D_global_asm_807FD584];
        extra_player_info_pointer->unk5C = D_global_asm_80767CC0;
    }
}

void playerInputHandleAButtonSuperJump(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        gCurrentActorPointer->control_state_progress = 3;
        extra_player_info_pointer->unk12 = gCurrentActorPointer->z_rotation;
        extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
        if (extra_player_info_pointer->unk10 == 0) {
            extra_player_info_pointer->unk38 = 300.0f;
            playActorAnimation(gCurrentActorPointer, 0x318);
        } else {
            extra_player_info_pointer->unk38 = 250.0f;
        }
        extra_player_info_pointer->unk10 = 0xF;
        extra_player_info_pointer->unk5C = D_global_asm_80767CC0;
    } else if (!(D_global_asm_807FD610[cc_player_index].unk2C & B_BUTTON)) {
        extra_player_info_pointer->unk12 = gCurrentActorPointer->z_rotation;
        extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
        if (extra_player_info_pointer->unk10 == 0) {
            extra_player_info_pointer->unk10 = 1;
            extra_player_info_pointer->unk38 = 250.0f;
        }
    }
}

void playerInputHandleAButtonSuperJump2(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        gCurrentActorPointer->control_state_progress = 3;
        extra_player_info_pointer->unk12 = gCurrentActorPointer->z_rotation;
        extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
        if (extra_player_info_pointer->unk10 == 0) {
            extra_player_info_pointer->unk38 = 300.0f;
            playActorAnimation(gCurrentActorPointer, 0x318);
        } else {
            extra_player_info_pointer->unk38 = 250.0f;
        }
        extra_player_info_pointer->unk10 = 0xF;
        extra_player_info_pointer->unk5C = D_global_asm_80767CC0;
    }
}

void playerInputHandleBButtonDashAttack(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & B_BUTTON) {
        extra_player_info_pointer->unk12 = gCurrentActorPointer->z_rotation;
        extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
        extra_player_info_pointer->unk38 = D_global_asm_80753AC4[D_global_asm_807FD584];
        playAnimation(gCurrentActorPointer, 0x36);
        gCurrentActorPointer->control_state_progress = 3;
        extra_player_info_pointer->unk10 = D_global_asm_80753A98[D_global_asm_807FD584];
        extra_player_info_pointer->unk5C = D_global_asm_80767CC0;
    }
}

void playerInputHandleCDownFairyCheck(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & D_CBUTTONS) && !(D_global_asm_807FBB64 & 2)) {
        playerInputTryEnterFairyCamera(8);
    } else {
        extra_player_info_pointer->unk12 = gCurrentActorPointer->z_rotation;
        extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
        extra_player_info_pointer->unk10 = 0;
        extra_player_info_pointer->unk30 = 8.0f;
    }
}

u8 playerCanDive(void) {
    return isFlagSet(PERMFLAG_ITEM_MOVE_DIVING, FLAG_TYPE_PERMANENT)
        || (D_global_asm_807FBB64 & 0x10000000)
        || (cc_number_of_players > 1)
        || gameIsInMysteryMenuMinigameMode();
}

void playerInputHandleCDownCameraSnap(void) {
    f32 phi_f0;

    if ((D_global_asm_807FD610[cc_player_index].unk2C & D_CBUTTONS) && !(D_global_asm_807FBB64 & 2)) {
        playerInputTryEnterFairyCamera(8);
        return;
    }
    if (character_change_array[cc_player_index].unk2C0 == 1) {
        phi_f0 = D_global_asm_8075386C[D_global_asm_807FD584];
    } else {
        phi_f0 = D_global_asm_8075389C[D_global_asm_807FD584];
    }
    if ((D_global_asm_807FD610[cc_player_index].unk2C & Z_TRIG) && (phi_f0 < gCurrentActorPointer->distance_from_floor) && playerCanDive()) {
        setAction(0x3E, NULL, cc_player_index);
        playSoundAtActorPosition(gCurrentActorPointer, 0x10, 0xFF, 0x7F, 1);
    }
}

void playerInputSetCharacterDecelRate(void) {
    extra_player_info_pointer->unk30 = D_global_asm_80753B18[D_global_asm_807FD584];
}

void playerInputResetDecelRate(void) {
    extra_player_info_pointer->unk30 = 1.0f;
}

void playerInputSurfaceSwimBButtonNoop(void) {

}

void playerInputHandleLadderClimb(void) {
    // TODO: There might be a special aaD type for minecart
    // Could also be a RaaD, not sure yet
    PlayerAdditionalActorData *PaaD = extra_player_info_pointer->vehicle_actor_pointer->additional_actor_data;
    if (gCurrentActorPointer->control_state == 7) {
        if (!(D_global_asm_807FD610[cc_player_index].unk2A & R_TRIG)) {
            if ((D_global_asm_807FD610[cc_player_index].unk2E < -0x1E) && (gCurrentActorPointer->animation_state->unk0->unk10 != 0xFB)) {
                playAnimation(gCurrentActorPointer, 0x81);
                gCurrentActorPointer->control_state = 0xA; // Minecart (Left)
                gCurrentActorPointer->control_state_progress = 0;
                PaaD->unk42 = 1;
            } else if ((D_global_asm_807FD610[cc_player_index].unk2E >= 0x1F) && (gCurrentActorPointer->animation_state->unk0->unk10 != 0xFF)) {
                playAnimation(gCurrentActorPointer, 0x7D);
                gCurrentActorPointer->control_state = 0xB; // Minecart (Right)
                gCurrentActorPointer->control_state_progress = 0;
                PaaD->unk42 = 2;
            }
        }
    }
    if (((D_global_asm_807FD610[cc_player_index].unk2E < 0x1E) && (gCurrentActorPointer->control_state != 0xA)) || ((D_global_asm_807FD610[cc_player_index].unk2E >= -0x1D) && (gCurrentActorPointer->control_state != 0xB))) {
        PaaD->unk42 = 0;
        switch (gCurrentActorPointer->control_state) {
            case 0xB:
                if (gCurrentActorPointer->control_state_progress == 1) {
                    playAnimation(gCurrentActorPointer, 0x7E);
                } else {
                    playAnimation(gCurrentActorPointer, 0x80);
                }
                gCurrentActorPointer->control_state = 7; // Minecart (Idle)
                gCurrentActorPointer->control_state_progress = 0;
                break;
            case 0xA:
                if (gCurrentActorPointer->control_state_progress == 1) {
                    playAnimation(gCurrentActorPointer, 0x82);
                } else {
                    playAnimation(gCurrentActorPointer, 0x80);
                }
                gCurrentActorPointer->control_state = 7; // Minecart (Idle)
                gCurrentActorPointer->control_state_progress = 0;
                break;
        }
    }
}

void playerInputUpdateLadderState(void) {
    RaceAdditionalActorData *RaaD = extra_player_info_pointer->vehicle_actor_pointer->RaaD;
    if (extra_player_info_pointer->unk1F0 & 8) {
        RaaD->unk3E = 4;
    } else {
        RaaD->unk3E = (D_global_asm_807FD610[cc_player_index].unk2F * 0.5) + 60.0;
    }
    playerInputHandleLadderClimb();
}

void playerInputStepLadderClimb(void) {
    AAD_global_asm_806E7C70 *temp_v0;

    temp_v0 = extra_player_info_pointer->vehicle_actor_pointer->additional_actor_data;
    if (temp_v0->unk0 != 0) {
        D_global_asm_807FD610[cc_player_index].unk2E = 0;
    }
    playerInputHandleLadderClimb();
    if (extra_player_info_pointer->unk1F0 & 8) {
        temp_v0->unk3E = 3;
    } else {
        temp_v0->unk3E = (D_global_asm_807FD610[cc_player_index].unk2F / 1.5) + 80.0;
    }
    temp_v0->unk2 = D_global_asm_807FD610[cc_player_index].unk2E;
}

void playerInputCheckLadderTopOrBottom(void) {
    AAD_global_asm_806E7C70 *var_a2;

    var_a2 = extra_player_info_pointer->vehicle_actor_pointer->additional_actor_data;
    if (var_a2->unk0 != 0) {
        D_global_asm_807FD610[cc_player_index].unk2E = 0;
    } else {
        u8 var_a3 = extra_player_info_pointer->vehicle_actor_pointer->control_state == 5 ? 1 : 0;
        s32 var_a1 = (var_a2->unk34[0] & 0x80) ? 1 : 3;
        if (var_a3 != 0) {
            D_global_asm_807FD610[cc_player_index].unk2E *= -1;
        }
        if ((extra_player_info_pointer->unk1F0 & 0x10000002) != 0) {
            D_global_asm_807FD610[cc_player_index].unk2E *= -1;
        }
        if ((extra_player_info_pointer->unk1F0 & 0x10000002) != 0) {
            D_global_asm_807FD610[cc_player_index].unk2F *= -1;
        }
        if (var_a2->unk34[0] & 0xC0) {
            if ((D_global_asm_807FD610[cc_player_index].unk2E >= 0x1F && var_a2->unk3F > 0) || (D_global_asm_807FD610[cc_player_index].unk2E < -0x1E && var_a2->unk3F < var_a1)) {
                extra_player_info_pointer->unk58 = D_global_asm_80767A40.unk280;
                extra_player_info_pointer->vehicle_actor_pointer->y_velocity = D_global_asm_80750338;
                extra_player_info_pointer->unk58 = D_global_asm_80767A40.unk280 - 0x1E;
                var_a2->unk2C = 1.0f;
                var_a2->unk40 = var_a2->unk3F;
                if (D_global_asm_807FD610[cc_player_index].unk2E >= 0x1F) {
                    var_a2->unk3F--;
                    if (var_a2->unk3F == 1) {
                        var_a2->unk3F = 0;
                    }
                    playAnimation(gCurrentActorPointer, var_a3 ? 0x81 : 0x7D);
                    playActorAnimation(extra_player_info_pointer->vehicle_actor_pointer, var_a3 ? 0x295 : 0x296);
                } else {
                    var_a2->unk3F++;
                    if (var_a2->unk3F == 1) {
                        if (var_a2->unk34[0] & 0x40) {
                            var_a2->unk3F = 2;
                        }
                    }
                    playAnimation(gCurrentActorPointer, var_a3 ? 0x7D : 0x81);
                    playActorAnimation(extra_player_info_pointer->vehicle_actor_pointer, var_a3 ? 0x296 : 0x295);
                }
            }
        }
    }
    if (extra_player_info_pointer->unk1F0 & 8) {
        var_a2->unk3E = 3;
        extra_player_info_pointer->vehicle_actor_pointer->unkB8 = 3.0f;
        return;
    }
    var_a2->unk3E = (D_global_asm_807FD610[cc_player_index].unk2F / 1.5) + 80.0;
}

void playerInputRegisterAnimatedEffect(void) {
    RaceAdditionalActorData *RaaD;
    s8 temp_t4;

    RaaD = extra_player_info_pointer->vehicle_actor_pointer->additional_actor_data;
    if (hudCanRender()) {
        addActorToTextOverlayRenderArray(actorDrawAnimatedEffect, extra_player_info_pointer->vehicle_actor_pointer, 5);
    }
    if ((gCurrentActorPointer->y_rotation < 0x200) || (gCurrentActorPointer->y_rotation >= 0xE01)) {
        RaaD->unk2 = D_global_asm_807FD610[cc_player_index].unk2E;
    } else if ((gCurrentActorPointer->y_rotation >= 0x201) && (gCurrentActorPointer->y_rotation < 0x600)) {
        RaaD->unk2 = D_global_asm_807FD610[cc_player_index].unk2F;
        temp_t4 = D_global_asm_807FD610[cc_player_index].unk2E;
        D_global_asm_807FD610[cc_player_index].unk2E = D_global_asm_807FD610[cc_player_index].unk2F;
        D_global_asm_807FD610[cc_player_index].unk2F = temp_t4;
    } else if ((gCurrentActorPointer->y_rotation >= 0x601) && (gCurrentActorPointer->y_rotation < 0xA00)) {
        RaaD->unk2 = -D_global_asm_807FD610[cc_player_index].unk2E;
        D_global_asm_807FD610[cc_player_index].unk2E = -D_global_asm_807FD610[cc_player_index].unk2E;
        D_global_asm_807FD610[cc_player_index].unk2F = -D_global_asm_807FD610[cc_player_index].unk2F;
    } else {
        RaaD->unk2 = -D_global_asm_807FD610[cc_player_index].unk2F;
        temp_t4 = D_global_asm_807FD610[cc_player_index].unk2E;
        D_global_asm_807FD610[cc_player_index].unk2E = -D_global_asm_807FD610[cc_player_index].unk2F;
        D_global_asm_807FD610[cc_player_index].unk2F = -temp_t4;
    }
    if (D_global_asm_807FD610[cc_player_index].unk2E < -0x1E) {
        extra_player_info_pointer->unk23C = 0x28;
        RaaD->unk42 = 1;
    } else if (D_global_asm_807FD610[cc_player_index].unk2E >= 0x1F) {
        extra_player_info_pointer->unk23C = 0x28;
        RaaD->unk42 = 2;
    } else if (extra_player_info_pointer->unk23C != 0) {
        extra_player_info_pointer->unk23C--;
    } else {
        RaaD->unk42 = 0;
    }
}

void playerInputSetClimbTimer20(void) {
    RaceAdditionalActorData *RaaD = extra_player_info_pointer->vehicle_actor_pointer->RaaD;
    RaaD->unk3E = 0x14;
}

void playerInputSetClimbTimer100(void) {
    RaceAdditionalActorData *RaaD = extra_player_info_pointer->vehicle_actor_pointer->RaaD;
    RaaD->unk3E = 0x64;
    if (extra_player_info_pointer->unk23C) {
        extra_player_info_pointer->unk23C--;
    }
}

void playerInputSetClimbTimer50(void) {
    if (!(D_global_asm_807FD610[cc_player_index].unk2A & (A_BUTTON | B_BUTTON | Z_TRIG))) {
        RaceAdditionalActorData *RaaD = extra_player_info_pointer->vehicle_actor_pointer->RaaD;
        RaaD->unk3E = 0x32;
    }
}

typedef struct {
    u8 unk0[0xC - 0x0];
    f32 unkC;
    f32 unk10;
} Struct806E854C_arg0;

void playerInputUpdateSteerAnim(Struct806E854C_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 var_v0_2;
    f32 temp_f2;
    f32 var_f2;

    if (arg2 != gCurrentPlayer->animation_state->unk0->unk10) {
        if (arg1 == gCurrentPlayer->animation_state->unk0->unk10) {
            controllerAnimSetStateIfChanged(gCurrentPlayer, arg2, 0, 5.0f);
        } else {    
            if ((gCurrentActorPointer->animation_state->unk0->unk24 >= 0) && (gCurrentPlayer->animation_state->unk0->unk4 > 0)) {
                scriptSetRampValue(gCurrentPlayer, -1.0f, 0);
            }
            if (gCurrentActorPointer->animation_state->unk0->unk4 == 0) {
                controllerAnimSetStateIfChanged(gCurrentPlayer, arg2, 0, 5.0f);
            }
        }
    } else {
        var_f2 = ABS(arg0->unkC) - 0.2f;
        temp_f2 = (arg0->unk10 > 1.0 ? 8 : 5) * var_f2 * 1.25f;
        if (((temp_f2 - 1) <= gCurrentPlayer->animation_state->unk0->unk4) && (gCurrentPlayer->animation_state->unk0->unk4 <= (temp_f2 + 1))) {
            var_v0_2 = 0;
        } else {
            if (temp_f2 <= gCurrentPlayer->animation_state->unk0->unk4) {
                var_v0_2 = -1;
            } else {
                var_v0_2 = 1;
            }
        }
        scriptSetRampValue(gCurrentPlayer, var_v0_2, 5.0f);
    }
}

void playerInputReadLaneSteer(Actor *arg0, RaceAdditionalActorData *arg1) {
    f32 temp_f0;
    s32 temp_t1;
    s32 phi_a0;

    if ((arg1->unk45 == 0) && (arg1->unk34 == 2)) {
        temp_t1 = D_global_asm_807FD610[cc_player_index].unk2F < -0x14;
        phi_a0 = D_global_asm_807FD610[cc_player_index].unk2E >= 0 ? 1 : -1;
        arg1->unkC = 0.0125f * (MIN(80.0f, D_global_asm_807FD610[cc_player_index].unk30) * phi_a0);
        arg1->unkC *= D_global_asm_80750FFC;
        if (arg1->unk20 == 0) {
            arg1->unk20 = (RaaD_unk20 *)((arg0->unkB8 < D_global_asm_80750FF8) & temp_t1);
            return;
        } else {
            arg1->unk20 = (RaaD_unk20 *)temp_t1;
            return;
        }
    }
    arg1->unk20 = 0;
    arg1->unkC = 0.0f;
}

void playerInputUpdateHeldActorVineClimb(void) {
    Actor *vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (vehicle) {
        playerInputReadLaneSteer(vehicle, vehicle->additional_actor_data);
    }
}

void playerInputSetHeldActorVineSpeed(void) {
    Actor *vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (vehicle) {
        PaaD0 *paad = vehicle->PaaD0;
        paad->unk8 = D_global_asm_80751000;
    }
}

void playerInputClearHeldActorVineSpeed(void) {
    Actor *vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (vehicle) {
        PaaD0 *paad = vehicle->PaaD0;
        paad->unk8 = 0.0f;
    }
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 unkC;
} AAD_806E88D8;

void playerInputPlayHeldActorClimbSfx(void) {
    Actor *vehicle;
    AAD_806E88D8 *aaD;
    s32 sp24;
    s32 var_a2;
    s32 sp1C;
    ActorAnimationState *playerAnimationState;

    vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (vehicle != NULL) {
        if (gCurrentActorPointer->unk58 == ACTOR_LANKY) {
            sp24 = 0x1C7;
            var_a2 = 0x1C5;
            sp1C = 0x1C6;
        } else {
            sp24 = 0x53;
            var_a2 = 0x54;  
            sp1C = 0x55;
        }
        aaD = vehicle->additional_actor_data;
        playerInputReadLaneSteer(vehicle, (RaceAdditionalActorData *)aaD);
        if ((camIsCutsceneActive() == 0) && (playerAnimationState = gCurrentPlayer->animation_state, (playerAnimationState->unk64 != 0x3B5))) {
            if ((aaD->unkC < 0.2f) && (aaD->unkC > -0.2f) && ((sp24 != playerAnimationState->unk0->unk10))) {
                if ((playerAnimationState->unk0->unk24 >= 0.0f) && (playerAnimationState->unk0->unk4 > 0.0f)) {
                    scriptSetRampValue(gCurrentPlayer, -1.0f, 5.0f);
                    return;
                }
                if (gCurrentActorPointer->animation_state->unk0->unk4 == 0.0f) {
                    controllerAnimSetStateIfChanged(gCurrentPlayer, sp24, 0.0f, 5.0f);
                }
            } else {
                if (aaD->unkC < -0.2f) {
                    playerInputUpdateSteerAnim((Struct806E854C_arg0 *)aaD, sp24, var_a2);
                    return;
                }
                if (aaD->unkC > 0.2f) {
                    playerInputUpdateSteerAnim((Struct806E854C_arg0 *)aaD, sp24, sp1C);
                }
            }
        }
    }
}

void playerInputScaleHeldActorVineClimb(void) {
    Actor *vehicle;
    RaceAdditionalActorData *RaaD;

    vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (vehicle) {
        RaaD = vehicle->RaaD;
        if ((RaaD->unk45 == 0) && (RaaD->unk34 == 2)) {
            if (!RaaD->unk25) {
                RaaD->unk4 = 1.1f;
            }
        } else {
            RaaD->unk4 = 0;
        }
    }
}

void playerInputHandleZButtonReleaseVehicleThrottle(void) {
    Actor *vehicle;
    RaceAdditionalActorData *RaaD;

    vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (vehicle) {
        RaaD = vehicle->RaaD;
        if (RaaD->unk25 == 0) {
            RaaD->unk4 = 0.0f;
        }
    }
}

void playerInputHandleAButtonVehicleJump(void) {
    Actor *vehicle;
    RaceAdditionalActorData *RaaD;

    vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (vehicle) {
        RaaD = vehicle->RaaD;
        if ((RaaD->unk45 == 0) && (RaaD->unk34 == 2)) {
            Actor178 *r178 = vehicle->unk178;
            if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
                r178->unk4 = 1;
            }
        }
    }
}

void playerInputHandleRButtonVehicleSharpTurn(void) {
    Actor *vehicle;
    RaceAdditionalActorData *RaaD;

    vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (vehicle) {
        RaaD = vehicle->RaaD;
        if ((RaaD->unk45 == 0) && (RaaD->unk34 == 2)) {
            RaaD->unk10 = 2.0f;
        } else {
            RaaD->unk10 = 1.0f;
        }
    }
}

void playerInputHandleRButtonReleaseVehicleSharpTurn(void) {
    Actor *vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (vehicle) {
        RaceAdditionalActorData* RaaD = vehicle->RaaD;
        RaaD->unk10 = 1.0f;
    }
}

typedef struct Vehicle806E8C2C_AAD {
    u8 pad0[0x30];
    Actor *unk30;
    u8 pad34[0x45 - 0x34];
    u8 unk45;
} Vehicle806E8C2C_AAD;

typedef struct Vehicle806E8C2C_AAD2 {
    u8 unk0;
    u8 unk1;
    u8 pad2[2];
    u8 unk4;
    u8 pad5[3];
    f32 unk8;
} Vehicle806E8C2C_AAD2;

void playerInputStepLane(void) {
    Actor *vehicle;
    s8 temp_a1;
    Vehicle806E8C2C_AAD *temp_v0;
    Vehicle806E8C2C_AAD2 *aad2;

    vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (vehicle == NULL) {
        return;
    }
    if (gCurrentPlayer->animation_state->unk0->unk10 != 0x22A) {
        controllerAnimSetStateIfChanged(gCurrentPlayer, 0x22A, 0.0f, 0.0f);
    }
    temp_v0 = vehicle->additional_actor_data;
    if ((temp_v0->unk45 != 0) || (temp_v0->unk30->control_state != 2)) {
        return;
    }
    aad2 = vehicle->unk178;
    temp_a1 = D_global_asm_807FD610[cc_player_index].unk2E;
    if ((aad2->unk0 != aad2->unk1) || (aad2->unk4)) {
        return;
    }
    if ((temp_a1 >= 0x1F) && (aad2->unk0 < 2)) {
        aad2->unk1 = aad2->unk0 + 1;
    } else if (temp_a1 < -0x1E) {
        if (aad2->unk0 > 0) {
            aad2->unk1 = aad2->unk0 - 1;
        }
    }
    if (aad2->unk0 != aad2->unk1) {
        aad2->unk4 = 2U;
        aad2->unk8 = 0.0f;
    }
}

void playerInputHandleZButtonLaneRaceThrottle(void) {
    Actor *vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (vehicle) {
        if (vehicle->RaaD->unk34 && (vehicle->RaaD->unk34 < 3) && !vehicle->RaaD->unk45) {
            RaceActor178 *r178 = vehicle->race178;
            vehicle->RaaD->unk4 = r178->unk14 + 1.1;
        }
    }
}

void playerInputHandleZButtonReleaseLaneRaceThrottle(void) {
    Actor *vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (vehicle) {
        if ((vehicle->RaaD->unk34) && (vehicle->RaaD->unk34 < 3) && !vehicle->RaaD->unk45) {
            RaceActor178 *r178 = vehicle->race178;
            vehicle->RaaD->unk4 = r178->unk14;
        }
    }
}

void playerInputHandleAButtonLaneRaceFire(void) {
    Actor *vehicle;
    RaceAdditionalActorData *RaaD;

    vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (vehicle) {
        RaaD = vehicle->additional_actor_data;
        if (RaaD->unk45 == 0 && RaaD->unk34 == 2 && (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON)) {
            RaaD->unk29 = 1;
        }
    }
}

void playerInputHandleZButtonRideCrouch(void) {
    if (gCurrentActorPointer->control_state == 7 && !(D_global_asm_807FD610[cc_player_index].unk2A & R_TRIG)) {
        playAnimation(gCurrentActorPointer, 0x7F);
        gCurrentActorPointer->control_state = 8;
        gCurrentActorPointer->control_state_progress = 0;
    }
}

void playerInputHandleZButtonReleaseRideCrouch(void) {
    if (gCurrentActorPointer->control_state_progress == 1) {
        playAnimation(gCurrentActorPointer, 0x7B);
    } else {
        playAnimation(gCurrentActorPointer, 0x80);
    }
    gCurrentActorPointer->control_state = 7;
    gCurrentActorPointer->control_state_progress = 0;
}

void playerInputHandleAButtonJumpOff(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) && (!(D_global_asm_807FD610[cc_player_index].unk2A & R_TRIG))) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    if ((D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU) {
        gCurrentActorPointer->control_state = 9;
        gCurrentActorPointer->control_state_progress = 0;
        extra_player_info_pointer->unk54 = D_global_asm_807537E0[D_global_asm_807FD584];
        extra_player_info_pointer->unk50 = 0;
        playAnimation(gCurrentActorPointer, 0x7C);
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
    }
}

void playerInputHandleAButtonLadderJump(void) {
    RaceAdditionalActorData *RaaD;

    RaaD = extra_player_info_pointer->vehicle_actor_pointer->RaaD;
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767A40.unk280;
    }
    if ((D_global_asm_80767A40.unk280 - extra_player_info_pointer->unk58) > 0xEU) {
        return;
    }
    if (RaaD->unk0) {
        return;
    }
    extra_player_info_pointer->vehicle_actor_pointer->y_velocity = D_global_asm_80750338;
    extra_player_info_pointer->unk58 = D_global_asm_80767A40.unk280 - 0x1E;
    playAnimation(gCurrentActorPointer, 0x7C);
    if (gCurrentActorPointer->unk58 == ACTOR_DK) {
        playActorAnimation(extra_player_info_pointer->vehicle_actor_pointer, 0x294);
    } else {
        playActorAnimation(extra_player_info_pointer->vehicle_actor_pointer, 0x293);
    }
}

void playerInputHandleRButtonFixedLook(void) {
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;

    if (!(extra_player_info_pointer->unk1F0 & 0x10000000)) {
        if (D_global_asm_807FD610[cc_player_index].unk2A & 0x10) {
            if (gCurrentActorPointer->control_state == 7) {
                getBonePosition(extra_player_info_pointer->vehicle_actor_pointer, 3, &sp54, &sp50, &sp4C);
                getBonePosition(extra_player_info_pointer->vehicle_actor_pointer, 4, &sp48, &sp44, &sp40);
                camSetFixedView(extra_player_info_pointer->unk104, sp48, sp44 + 8.0f, sp40, (sp48 - sp54) + sp48, (sp44 - sp50) + sp44 + 5.0f, (sp40 - sp4C) + sp40, 1);
                extra_player_info_pointer->unk1F0 |= 2;
                gCurrentActorPointer->object_properties_bitfield |= 0x400;
                return;
            }
        }
        if (extra_player_info_pointer->unk1F0 & 2) {
            extra_player_info_pointer->unk1F0 &= ~2;
            camSetTargetScaled(extra_player_info_pointer->unk104, extra_player_info_pointer->vehicle_actor_pointer, 4, 0x800, 0x28, 0, 5, 0x19, 0x14, 0, 0.15f);
            if (gCurrentActorPointer->control_state == 7) {
                playAnimation(gCurrentActorPointer, 0x84);
            }
        }
        gCurrentActorPointer->object_properties_bitfield &= ~0x400;
    }
}

void playerInputHandleBButtonSurfaceCharge(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & B_BUTTON) {
        gCurrentActorPointer->control_state = 0x80; // Enguarde Attacking (surface)
        gCurrentActorPointer->control_state_progress = 0;
        playActorAnimation(gCurrentActorPointer, 0x316);
    }
}

void playerInputHandleBButtonUnderwaterCharge(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & B_BUTTON) {
        gCurrentActorPointer->control_state = 0x81; // Enguarde Attacking
        gCurrentActorPointer->control_state_progress = 0;
        playActorAnimation(gCurrentActorPointer, 0x316);
    }
}

void playerInputDiveFromSurface(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & (A_BUTTON | Z_TRIG)) {
        extra_player_info_pointer->unk12 = D_global_asm_807539EC[D_global_asm_807FD584];
        extra_player_info_pointer->unk14 = gCurrentActorPointer->y_rotation;
        extra_player_info_pointer->unk10 = D_global_asm_807539DC[D_global_asm_807FD584];
        gCurrentActorPointer->control_state = 0x7F;
        gCurrentActorPointer->control_state_progress = 0;
        gCurrentActorPointer->control_state_progress = 1;
        if (gCurrentActorPointer->y_velocity > 0.0f) {
            gCurrentActorPointer->y_velocity = 0.0f;
        }
        playActorAnimation(gCurrentActorPointer, 0x318);
        playSoundAtActorPosition(gCurrentActorPointer, 0x10, 0xFF, 0x7F, 1);
    }
}

u8 playerInputPostUpdate(void) {
    f32 temp_f2;
    f32 sp24; // TODO: Hmm, can we get rid of this?
    f32 var_f0;
    u8 sp1B;
    s32 var_v1;

    sp1B = 0;
    extra_player_info_pointer->unk24 = 0;
    var_v1 = 0x1E;
    if (gCurrentActorPointer->unk6A & 4) {
        if (gCurrentActorPointer->y_velocity <= 0.0f) {
            if (gCurrentActorPointer->y_velocity > -150.0f) {
                gCurrentActorPointer->y_velocity = gCurrentActorPointer->y_velocity;
            } else {
                gCurrentActorPointer->y_velocity = -150.0f;
            }
            temp_f2 = gCurrentActorPointer->unkAC - gCurrentActorPointer->y_position;
            if (character_change_array[cc_player_index].unk2C0 == 2) {
                var_v1 = 0x3C;
            }
            if ((var_v1 < temp_f2) && (sp24 = temp_f2, (playerCanDive() != 0))) {
                setAction(0x3E, NULL, cc_player_index);
                playerClearCarriedItemState();
            } else {
                if (gCurrentActorPointer->unk6A & 1) {
                    if (character_change_array[cc_player_index].unk2C0 == 1) {
                        var_f0 = D_global_asm_8075386C[D_global_asm_807FD584];
                    } else {
                        var_f0 = D_global_asm_8075389C[D_global_asm_807FD584];
                    }
                    if (var_f0 < temp_f2) {
                        setAction(0x3D, NULL, cc_player_index);
                        sp1B = 1;
                        playerClearCarriedItemState();
                    }
                } else {
                    if (character_change_array[cc_player_index].unk2C0 == 1) {
                        var_f0 = D_global_asm_8075388C[D_global_asm_807FD584];
                    } else {
                        var_f0 = D_global_asm_807538C8[D_global_asm_807FD584];
                    }
                    if (var_f0 < (gCurrentActorPointer->distance_from_floor + temp_f2)) {
                        setAction(0x3D, NULL, cc_player_index);
                        playActorAnimation(gCurrentActorPointer, 0);
                        if (extra_player_info_pointer->unkC4 != 0) {
                            func_global_asm_80737924(extra_player_info_pointer->unkC4);
                        }
                        sp1B = 1;
                        playerClearCarriedItemState();
                    }
                }
            }
        }
    }
    return sp1B;
}

void playerInputTryEnterFairyCamera(s16 arg0) {
    // Do we have the camera and are we pressing C-Down
    if (isFlagSet(PERMFLAG_ITEM_MOVE_SHOCKWAVE_CAMERA, FLAG_TYPE_PERMANENT) && (D_global_asm_807FD610[cc_player_index].unk2C & D_CBUTTONS)) {
        playerTryEnterViewMode(arg0, 0xB, 0);
    }
}

void playerInputTryEnterFairyCameraOnLand(void) {
    if (!(D_global_asm_807FBB64 & 2) && current_character_index[cc_player_index] < 5) {
        playerInputTryEnterFairyCamera(6);
        character_change_array[cc_player_index].fov_y = 45.0f;
    }
}

void playerInputHandleCDownFairyCamera(void) {
    // Are we pressing Z and C-Down?
    if ((D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG) && (D_global_asm_807FD610[cc_player_index].unk2C & (U_CBUTTONS | D_CBUTTONS)) == D_CBUTTONS) {
        playerInputTryEnterFairyCameraOnLand();
    }
}

void playerLeaveFairyCamera(PlayerAdditionalActorData *arg0) {
    s32 phi_v0 = gCurrentActorPointer->control_state == 5 || gCurrentActorPointer->control_state == 0x65;
    if ((D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG) && (D_global_asm_807FD610[cc_player_index].unk2C & D_CBUTTONS)) {
        if (phi_v0) {
            playerTryEnterViewMode(7, 3, 0);
        } else {
            playerTryEnterViewMode(5, 3, 0);
        }
    } else {
        playerLeaveViewMode(gCurrentActorPointer, phi_v0);
    }
    slotQueueCancel(6, 1);
    slotQueueCancel(0xC, 1);
    arg0->unk1F0 &= ~0x8000;
}

void playerInputHandleCUpLeaveFairyCamera(void) {
    if (!(extra_player_info_pointer->unk1F0 & 0x8000) && (D_global_asm_807FD610[cc_player_index].unk2C & (U_CBUTTONS | D_CBUTTONS)) == U_CBUTTONS) {
        playerLeaveFairyCamera(extra_player_info_pointer);
    }
}

void playerInputHandleCDownLeaveFairyCamera(void) {
    if (!(extra_player_info_pointer->unk1F0 & 0x8000) && (D_global_asm_807FD610[cc_player_index].unk2C & (U_CBUTTONS | D_CBUTTONS)) == D_CBUTTONS) {
        playerLeaveFairyCamera(extra_player_info_pointer);
    }
}

void playerInputHandleZButtonLeaveFairyCamera(void) {
    if (!(extra_player_info_pointer->unk1F0 & 0x8000) && (D_global_asm_807FD610[cc_player_index].unk2C & D_CBUTTONS)) {
        playerLeaveFairyCamera(extra_player_info_pointer);
    }
}

void playerInputTakeFairyPhoto(s32 arg0) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & B_BUTTON) && !(extra_player_info_pointer->unk1F0 & 0x8000) && slotQueueGetValue(6, cc_player_index) > 0) {
        playSound(0x263, 0x7FFF, 63.0f, 1.0f, 0xA, 0);
        gCurrentActorPointer->control_state = arg0;
        gCurrentActorPointer->control_state_progress = 0;
        changeCollectableCount(6, cc_player_index, -1);
        createLight(
            character_change_array[cc_player_index].look_at_eye_x,
            character_change_array[cc_player_index].look_at_eye_y,
            character_change_array[cc_player_index].look_at_eye_z,
            character_change_array[cc_player_index].look_at_at_x,
            character_change_array[cc_player_index].look_at_at_y,
            character_change_array[cc_player_index].look_at_at_z,
            0.0f,
            1,
            0xFF,
            0xFF,
            0xFF
        );
    }
}

void playerInputHandleBButtonFairyPhoto(void) {
    playerInputTakeFairyPhoto(0x64);
}

void playerInputHandleBButtonFairyPhotoInWater(void) {
    playerInputTakeFairyPhoto(0x65);
}

s32 playerTryEnterViewMode(s16 arg0, u8 arg1, u8 arg2) {
    if (((cc_number_of_players < 2) || (D_global_asm_80750AB8 != 1)) && (D_global_asm_807FD888 == 0.0f) && (gCurrentActorPointer->unkE0 == 0.0f)) {
        playerStateSetCallbackParameters(cc_player_index, arg1, arg2, 0);
        setAction(arg0, NULL, cc_player_index);
        gCurrentActorPointer->unkB8 = 0.0f;
        return TRUE;
    }
    return FALSE;
}

void playerInputHandleCUpCameraZoomIn(void) {
    PlayerAdditionalActorData *sp1C; // TODO: This is probably not a PaaD

    if (D_global_asm_807FD610[cc_player_index].unk2C & U_CBUTTONS) {
        sp1C = extra_player_info_pointer->unk104->additional_actor_data;
        if ((mpIsMatchType(0) == 0) && !(sp1C->unkAC & 0x80000000) && (((((gCurrentActorPointer->control_state == 0x5D)) || (gCurrentActorPointer->control_state == 0x5E) || (gCurrentActorPointer->control_state == 0x62)) && !(D_global_asm_807FBB64 & 0x80000000)) || (gCurrentActorPointer->control_state == 0x4E) || (gCurrentActorPointer->control_state == 0x4F) || (gCurrentActorPointer->control_state == 0xD) || (gCurrentActorPointer->control_state == 0xC))) {
            playerTryEnterViewMode(5, 3, 0);
        }
    }
}

void playerInputHandleCLeftEnterFirstPerson(void) {
    PlayerAdditionalActorData *sp1C;

    if (D_global_asm_807FD610[cc_player_index].unk2C & 2) {
        if (gCurrentActorPointer->unk6A & 1) {
            sp1C = extra_player_info_pointer->unk104->additional_actor_data;
            if (mpIsMatchType(0) == 0) {
                if (!(sp1C->unkAC & 0x80000000)) {
                    if (!(D_global_asm_807FBB64 & 0x80000000)) {
                        playerTryEnterViewMode(5, 3, 1);
                    }
                }
            }
        }
    }
}

void playerInputHandleCUpMode7(void) {
    PlayerAdditionalActorData *sp1C;

    if (D_global_asm_807FD610[cc_player_index].unk2C & 8) {
        if (gCurrentActorPointer->unk6A & 1) {
            sp1C = extra_player_info_pointer->unk104->additional_actor_data;
            if (mpIsMatchType(0) == 0) {
                if (!(sp1C->unkAC & 0x80000000)) {
                    if (!(D_global_asm_807FBB64 & 0x80000000)) {
                        playerTryEnterViewMode(5, 3, 1);
                    }
                }
            }
        }
    }
}

void playerInputHandleCUpEnterFirstPersonInWater(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & U_CBUTTONS) {
        playerTryEnterViewMode(7, 3, 0);
    }
}

void playerInputCycleCameraZoom(void) {
    PlayerAdditionalActorData *PaaD; // TODO: Probably not actually PaaD
    u16 temp;
    u8 phi_a0;

    PaaD = extra_player_info_pointer->unk104->PaaD;
    if ((D_global_asm_807FBB64 & 1) && !(D_global_asm_807FBB68 & 2)) {
        phi_a0 = 2;
    } else {
        phi_a0 = 3;
    }
    if ((PaaD->unkEF) && ((D_global_asm_807FD610[cc_player_index].unk2C & (U_CBUTTONS | D_CBUTTONS)) == D_CBUTTONS) && ((PaaD->unkEE == phi_a0) || (PaaD->unkFC == 0))) {
        PaaD->unkF0_u8[0] = PaaD->unkEF;
        if (PaaD->unkEF < phi_a0) {
            PaaD->unkEF++;
        } else {
            PaaD->unkEF = 1;
        }
        camSetZoomLevel(extra_player_info_pointer->unk104, PaaD->unkEF);
        PaaD->unkEE = PaaD->unkEF;
        if (PaaD->unkEF != PaaD->unkF0) {
            temp = PaaD->unk8;
            if ((((temp == 0)) || (temp >= 0x96)) && (PaaD->unkF0_u8[3] != 2)) {
                playSound(0x27, 0x7FFF, 63.0f, 1.0f, 0, 0);
            }
        }
        PaaD->unkF0_u8[1] = 0xB;
        PaaD->unkF4_u8[2] = 0xF;
    }
}

void playerInputCamRotateLeft(void) {
    PlayerAdditionalActorData *PaaD = extra_player_info_pointer->unk104->PaaD;
    if ((D_global_asm_807FD610[cc_player_index].unk2C & L_CBUTTONS) && (PaaD->unkF0_u8[1] < 3)) {
        PaaD->unkB0 -= 0x2D;
        PaaD->unkF0_u8[1] = 0xB;
    }
}

void playerInputCamRotateRight(void) {
    PlayerAdditionalActorData *PaaD = extra_player_info_pointer->unk104->PaaD;
    if ((D_global_asm_807FD610[cc_player_index].unk2C & R_CBUTTONS) && (PaaD->unkF0_u8[1] < 3)) {
        PaaD->unkB0 += 0x2D;
        PaaD->unkF0_u8[1] = 0xB;
    }
}

f32 aimStickSpeedScale(void) {
    return D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG ? 0.2 : 1;
}

void cameraZoomIn(void) {
    f32 temp_f2;
    f32 phi_f0;

    if (!(D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG) && !(D_global_asm_807FD610[cc_player_index].unk2A & L_CBUTTONS) && gCurrentActorPointer->control_state == 2) {
        phi_f0 = current_map == MAP_DK_ISLES_OVERWORLD ? 15.0 : 13.0;
        temp_f2 = character_change_array[cc_player_index].fov_y - 1.5f;
        if (phi_f0 < temp_f2) {
            character_change_array[cc_player_index].fov_y = temp_f2;
            sfxPlayActorSound(gCurrentActorPointer, 0x1F0, 0, 0, 0, 0xFF, 1.0f, -1);
        } else {
            character_change_array[cc_player_index].fov_y = phi_f0;
            sfxStopSlotSound(gCurrentActorPointer, 0);
        }
    }
}

void cameraZoomOut(void) {
    f32 temp_f0;
    if (!(D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG) && !(D_global_asm_807FD610[cc_player_index].unk2A & R_CBUTTONS) && gCurrentActorPointer->control_state == 2) {
        temp_f0 = character_change_array[cc_player_index].fov_y + 1.5f;
        if (temp_f0 < 45.0) {
            character_change_array[cc_player_index].fov_y = temp_f0;
            sfxPlayActorSound(gCurrentActorPointer, 0x1F0, 0, 0, 0, 0xFF, 1.0f, -1);
        } else {
            character_change_array[cc_player_index].fov_y = 45.0f;
            sfxStopSlotSound(gCurrentActorPointer, 0);
        }
    }
}

void cameraZoomStopSound(void) {
    u16 temp = D_global_asm_807FD610[cc_player_index].unk2A & (L_CBUTTONS | R_CBUTTONS);
    if (temp != L_CBUTTONS && temp != R_CBUTTONS) {
        sfxStopSlotSound(gCurrentActorPointer, 0);
    }
}

void playerInputPostUpdateFirstPerson(void) {
    if (playerInputPostUpdate()) {
        playerLeaveViewMode(gCurrentActorPointer, 1);
    }
}

void playerInputUpdateStickFirstPersonAim(void) {
    cameraZoomStopSound();
    playerInputPostUpdateFirstPerson();
}

f32 aimStickSpeedScale(void);

void aimUpdateFromStick(void) {
    PlayerAdditionalActorData *temp_a0;
    s32 pad;
    f32 *temp_v0;
    s16 *temp_v1;

    if (!(extra_player_info_pointer->unk1F0 & 0x8000)) {
        temp_a0 = extra_player_info_pointer->unk104->additional_actor_data;
        temp_v1 = &temp_a0->unkB2;
        *temp_v1 -= (D_global_asm_807FD610[cc_player_index].unk2E * 0.08 * aimStickSpeedScale() * 4096.0) / 360.0;
        temp_v0 = &temp_a0->unkB8;
        *temp_v0 += D_global_asm_807FD610[cc_player_index].unk2F * 0.04 * aimStickSpeedScale();
        *temp_v1 &= 0xFFF;
        if (temp_a0->unkBC + 0x32 < *temp_v0) {
            *temp_v0 = temp_a0->unkBC + 0x32;
        } else if (*temp_v0 < temp_a0->unkBC - 0x50) {
            *temp_v0 = temp_a0->unkBC - 0x50;
        }
        extra_player_info_pointer->unk104->distance_from_floor = *temp_v0;
        gCurrentActorPointer->y_rotation = (temp_a0->unkB2 + 0x800) & 0xFFF;
    }
}

void playerInputHandleAButtonAimRight(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & (A_BUTTON | B_BUTTON)) == A_BUTTON) {
        playerLeaveViewMode(gCurrentActorPointer, 0);
    }
}

void playerInputHandleBButtonAimLeft(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & (A_BUTTON | B_BUTTON)) == B_BUTTON) {
        playerLeaveViewMode(gCurrentActorPointer, 0);
    }
}

void playerInputHandleAButtonAimUp(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & (A_BUTTON | B_BUTTON)) == A_BUTTON) {
        playerLeaveViewMode(gCurrentActorPointer, 1);
    }
}

void playerInputHandleBButtonAimDown(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & (A_BUTTON | B_BUTTON)) == B_BUTTON) {
        playerLeaveViewMode(gCurrentActorPointer, 1);
    }
}

void playerInputHandleCUpLeaveFirstPerson(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & (U_CBUTTONS | D_CBUTTONS)) == U_CBUTTONS) {
        playerLeaveViewMode(gCurrentActorPointer, 0);
    }
}

void playerInputHandleCDownLeaveFirstPerson(void) {
    // TODO: Bitfield syntax?
    if ((D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG) && (D_global_asm_807FD610[cc_player_index].unk2C & D_CBUTTONS)) {
        playerInputTryEnterFairyCameraOnLand();
    } else if ((D_global_asm_807FD610[cc_player_index].unk2C & (U_CBUTTONS | D_CBUTTONS)) == D_CBUTTONS) {
        playerLeaveViewMode(gCurrentActorPointer, 0);
    }
}

void playerInputHandleCUpLeaveFirstPersonInWater(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2C & (U_CBUTTONS | D_CBUTTONS)) == U_CBUTTONS) {
        playerLeaveViewMode(gCurrentActorPointer, 1);
    }
}

void playerInputHandleCDownLeaveFirstPersonInWater(void) {
    if ((D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG) && (D_global_asm_807FD610[cc_player_index].unk2C & D_CBUTTONS) && !(D_global_asm_807FBB64 & 2)) {
        playerInputTryEnterFairyCamera(8);
        return;
    }
    if ((D_global_asm_807FD610[cc_player_index].unk2C & (U_CBUTTONS | D_CBUTTONS)) == D_CBUTTONS) {
        playerLeaveViewMode(gCurrentActorPointer, 1);
    }
}

void playerLeaveViewMode(Actor *arg0, u8 arg1) {
    PlayerAdditionalActorData *PaaD = arg0->PaaD;
    if ((PaaD->unk1F4 & 0x10) == 0) {
        playSound(0x27, 0x7FFF, 63.0f, 1.0f, 0, 0);
    }
    if (arg1 != 0) {
        if (current_character_index[cc_player_index] == 7) {
            if ((arg0->unkAC - arg0->y_position) < 20.0f) {
                arg0->control_state = 0x7E;
                arg0->control_state_progress = 0;
            } else {
                arg0->control_state = 0x7F;
                arg0->control_state_progress = 0;
            }
        } else {
            arg0->control_state = 0x4F;
            arg0->control_state_progress = 3;
        }
    } else {
        arg0->control_state = 1;
        arg0->control_state_progress = 0;
        playerResumeLocomotion(arg0);
        if (arg0->control_state == 0xC) {
            arg0->control_state_progress = 0xA;
        }
    }
    if (PaaD->unk8C != 0) {
        playerKongDrawGun(arg0);
    } else {
        playerKongHolsterGun(arg0);
    }
    arg0->unkB8 = 0.0f;
    arg0->y_rotation = camExitFirstPerson(PaaD->unk104);
}

void playerInputHandleAButtonShopConfirm(void) {
    Actor178 *temp_v0 = extra_player_info_pointer->vehicle_actor_pointer->unk178;
    if (temp_v0->unkE == 5) {
        temp_v0->unkE = 0xA;
    }
}

void playerInputHandleBButtonShopDecline(void) {
    Actor178 *temp_v0 = extra_player_info_pointer->vehicle_actor_pointer->unk178;
    if (temp_v0->unkE == 5) {
        temp_v0->unkE = 0xF;
    }
}

void playerInputHandleAButtonGroundJump(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0;
    }
    if ((gCurrentActorPointer->unk6A & 1) && ((D_global_asm_80767CC0 - extra_player_info_pointer->unk58) < 0xFU)) {
        playerSetTerminalVelocity5B0();
        gCurrentActorPointer->y_velocity = D_global_asm_807535CC[D_global_asm_807FD584];
        extra_player_info_pointer->unk50 = 0;
        extra_player_info_pointer->unk3C = 0;
        extra_player_info_pointer->unk58 = D_global_asm_80767CC0 - 0x1E;
        playSoundAtActorPosition(gCurrentActorPointer, 0x309, 0xFF, 0x7F, 0);
    }
}

void playerInputHandleBButtonPulse(void) {
    Actor *vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if ((vehicle->control_state == 0) && (D_global_asm_807FD610[cc_player_index].unk2C & B_BUTTON)) {
        vehicle->control_state = 1;
    }
}

void playerInputWiggleOffStatusEffect(void) {
    // Joystick range check
    if ((D_global_asm_807FD610[cc_player_index].unk2E >= 41) || (D_global_asm_807FD610[cc_player_index].unk2F >= 41)) {
        if (extra_player_info_pointer->unk108 != 0.0f) {
            extra_player_info_pointer->unk108 = 0.0f;
            extra_player_info_pointer->unk200 = MAX(1, extra_player_info_pointer->unk200 - 5);
            return;
        }
    }
    // Joystick range check
    if (((D_global_asm_807FD610[cc_player_index].unk2E < -40) || (D_global_asm_807FD610[cc_player_index].unk2F < -40)) && extra_player_info_pointer->unk108 == 0.0f) {
        extra_player_info_pointer->unk108 = 1.0f;
        extra_player_info_pointer->unk200 = MAX(1, extra_player_info_pointer->unk200 - 5);
    }
}

void playerInputHandleAButtonReelGame(void) {
    Actor *vehicle = extra_player_info_pointer->vehicle_actor_pointer;
    if (D_global_asm_807FD610[cc_player_index].unk2C & A_BUTTON) {
        switch (vehicle->control_state) {
            case 2:
                vehicle->control_state = 4;
                vehicle->control_state_progress = 0;
                break;
            case 5:
                vehicle->control_state_progress++;
                break;
            }
    }
}

void playerInputHandlerNoop3(void) {

}

void playerInputHandleCUpRotate120(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2A & Z_TRIG) {
        gCurrentActorPointer->y_velocity = 0.0f;
    } else {
        gCurrentActorPointer->y_velocity = 120.0f;
    }
}

void playerInputHandleCDownRotateMinus120(void) {
    if (D_global_asm_807FD610[cc_player_index].unk2A & (U_CBUTTONS | D_CBUTTONS)) {
        gCurrentActorPointer->y_velocity = 0.0f;
    } else {
        gCurrentActorPointer->y_velocity = -120.0f;
    }
}
