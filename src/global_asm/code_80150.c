#include "common.h"
void carryObjectUpdate(void);
void hudSpawnCountdownTimer(s16 arg0, s16 arg1, u8 arg2);
void launchBarrelUpdate(void);
void slotQueuePopActiveMask(void);
void tagBarrelActorUpdate(void);
void tagBarrelAnimSetSpeed(s32 spawnType);
void tagBarrelStartSelection(void *data);
void tagBarrelUpdateSelection(void *data);
void throwableBarrelUpdate(void);
void transformBarrelUpdate(void);

typedef struct {
    u16 unk0;
    u8 unk2; // Actor Spawner ID
    u8 unk3;
    s16 unk4; // Permanent Flag Index
} GlobalASMStruct47;

extern GlobalASMStruct47 D_global_asm_8074E7A0[];

s32 tagBarrelIsSpecial(Actor *actor) {
    s32 new_var = 4;
    s16 spawner_id;
    s32 i;

    spawner_id = actorListFindIdByActor(actor);
    for (i = 0; i < new_var; i++) {
        if ((current_map == D_global_asm_8074E7A0[i].unk0) && (spawner_id == D_global_asm_8074E7A0[i].unk2)) {
            return isFlagSet(D_global_asm_8074E7A0[i].unk4, FLAG_TYPE_PERMANENT);
        }
    }

    return FALSE;
}

// Jumptable, close, regalloc
// https://decomp.me/scratch/2C6WT
#if !defined(NONMATCHING) || defined(NMOFF_launchBarrelUpdate)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/launchBarrelUpdate.s")
#else
// C: imported/global_asm/launchBarrelUpdate.c (tools/import_fn.py)
#endif

void controllerAnimSetState(Actor*, s32, f32, f32);
extern u8 D_global_asm_807FBDC4;

typedef struct {
    Actor *unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    u8 unk14;
    u8 unk15;
} AAD_8067B4C8;

typedef struct {
    u8 unk0[0xB0 - 0x0];
    f32 unkB0;
    f32 unkB4;
    f32 unkB8;
} AAD_8067B4C8_2;

/*
void launchBarrelUpdate(void) {
    s32 i;
    AAD_8067B4C8 *aaD;
    AAD_8067B4C8_2 *aaD2;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->animation_state->unk1C = malloc(2 * sizeof(AnimationStateUnk1C));

        // 1
        gCurrentActorPointer->animation_state->unk1C[0].unk0 = 0x7F;
        gCurrentActorPointer->animation_state->unk1C[0].unk1 = 2;
        gCurrentActorPointer->animation_state->unk1C[0].unk2 = (u32)((gCurrentActorPointer->unk124->unk0 * 65536.0f) / 360.0f);
        gCurrentActorPointer->animation_state->unk1C[0].unk4 = 0;
        gCurrentActorPointer->animation_state->unk1C[0].unk6 = 0;

        // 2
        gCurrentActorPointer->animation_state->unk1C[1].unk0 = 0;

        aaD->unk4 = gCurrentActorPointer->unk124->unk4;
        aaD->unk8 = gCurrentActorPointer->unk124->unk8;
        aaD->unkC = gCurrentActorPointer->unk124->unkC;
        aaD->unk10 = gCurrentActorPointer->unk124->unk10;
        aaD->unk15 = gCurrentActorPointer->unk124->unk14_s32;
        if ((gCurrentActorPointer->unk124->unk18 == 1) && (tagBarrelIsSpecial(gCurrentActorPointer) == 0)) {
            gCurrentActorPointer->control_state = 0x14;
            gCurrentActorPointer->noclip_byte = 1;
            gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
            gCurrentActorPointer->shadow_opacity = 0;
        }
        if (current_map == MAP_DK_ISLES_OVERWORLD) {
            gCurrentActorPointer->object_properties_bitfield |= 0x400;
        }
        if (current_map == MAP_CASTLE_KING_KUT_OUT) {
            gCurrentActorPointer->draw_distance = 0x226;
        }
    }
    if (D_global_asm_807FBB70.unk200 == 4) {
        aaD->unk0 = D_global_asm_807FBB70.unk1FC;
        gCurrentActorPointer->control_state = 1;
        aaD->unk14 = 0xA;
        gCurrentActorPointer->noclip_byte = 1;
        aaD->unk0->y_rotation = gCurrentActorPointer->y_rotation;
        playCutscene(NULL, aaD->unk15, 1);
    }
    switch (gCurrentActorPointer->control_state) {
        case 1:
            aaD->unk14--;
            if (aaD->unk14 == 6) {
                scriptSetActorRampTarget(gCurrentActorPointer, 1.0f, 0.0f);
                controllerAnimSetState(gCurrentActorPointer, 0x346, 0, 0);
            }
            if (aaD->unk14 == 0) {
                gCurrentActorPointer->control_state = 2;
            }
            break;
        case 2:
            actorAppendCallback(aaD->unk0, gCurrentActorPointer, 0x40, 1, 0, NULL);
            aaD2 = aaD->unk0->additional_actor_data;
            aaD2->unkB0 = aaD->unk8;
            aaD2->unkB4 = aaD->unkC;
            aaD2->unkB8 = aaD->unk10;
            actorAppendPlayerLaunch(gCurrentActorPointer, aaD->unk0, gCurrentActorPointer->y_rotation, 0.0f, aaD->unk4);
            actorQueueDelayedCallback(gCurrentActorPointer, gCurrentActorPointer, 0x800, 2, 0, 0, 0xA);
            effectSetFrameDelay(2);
            effectSetDepth(1);
            effectCreateAtActorBone(&D_global_asm_8071FBC8, 2.0f, gCurrentActorPointer, 1, 2);
            playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x17, 0xFF, 0x7F, 0x19, 0x1E, 0.3f, 0);
            gCurrentActorPointer->control_state++;
            aaD->unk14 = 4;
            break;
        case 3:
            aaD->unk14--;
            if (aaD->unk14 == 0) {
                gCurrentActorPointer->control_state = 0;
            }
            break;
        case 20:
            for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
                if (D_global_asm_807FBB70.unk258[i] == 1) {
                    gCurrentActorPointer->unk0 = 2;
                    gCurrentActorPointer->control_state = 0x15;
                }
            }
            if (tagBarrelIsSpecial(gCurrentActorPointer) != 0) {
                gCurrentActorPointer->shadow_opacity = 0xFF;
                gCurrentActorPointer->object_properties_bitfield |= 0x8000;
                gCurrentActorPointer->control_state = 0;
            }
            break;
        case 21:
            // TODO: Hmm
            gCurrentActorPointer->unk0 = gCurrentActorPointer->unk0 + 0xA;
            if (gCurrentActorPointer->shadow_opacity >= 0xF1) {
                gCurrentActorPointer->object_properties_bitfield |= 0x8000;
                gCurrentActorPointer->control_state = 0;
            }
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}
*/

void tagBarrelPeerUpdate(void) {
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->draw_distance = 2000;
    }
    launchBarrelUpdate();
}

// Jumptable, close
// https://decomp.me/scratch/xIcYq
#if !defined(NONMATCHING) || defined(NMOFF_tagBarrelAnimSetSpeed)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/tagBarrelAnimSetSpeed.s")
#else
// C: imported/global_asm/tagBarrelAnimSetSpeed.c (tools/import_fn.py)
#endif

extern u8 D_global_asm_807FBBA8;

/*
void tagBarrelAnimSetSpeed(s32 arg0) {
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10) && (arg0 == 0x13)) {
        animSetSpeed(gCurrentActorPointer, 0, 0.5f);
        animSetLoopMode(gCurrentActorPointer, 0, 0);
        animSetDirection(gCurrentActorPointer, 0, 0);
        animSetLoopLimit(gCurrentActorPointer, 0, -1);
    }
    switch (gCurrentActorPointer->control_state) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
        case 10:
            playSoundAtActorPosition(gCurrentActorPointer, 0x31, 0xFF, 0x7F, 1);
            effectSetDepth(0);
            effectSetDuration(1);
            drawSpriteAtPosition(&D_global_asm_8071FE08, 0.5f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 7.0f, gCurrentActorPointer->z_position);
            actorListSpawnNodeEntryDefault(arg0, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 8.3, gCurrentActorPointer->z_position, 0, 1.0f, gCurrentActorPointer);
            gCurrentActorPointer->control_state++;
            break;
        case 11:
            if (D_global_asm_807FBBA8 != 0) {
                gCurrentActorPointer->control_state = 0x14;
            }
            break;
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
            break;
        case 20:
            if (arg0 == 0x95) {
                gCurrentActorPointer->unk168 = 0x1E;
                gCurrentActorPointer->control_state = 0x15;
            }
            break;
        case 21:
            if (gCurrentActorPointer->unk168 != 0) {
                gCurrentActorPointer->unk168--;
            } else {
                gCurrentActorPointer->control_state = 0xA;
            }
            break;
    }
    if (arg0 == 0x13) {
        renderActor(gCurrentActorPointer, 0);
    }
}
*/

void tagBarrelSpawnType13A(void) {
    tagBarrelAnimSetSpeed(0x13);
}

void tagBarrelSpawnType13B(void) {
    tagBarrelAnimSetSpeed(0x13);
}

void tagBarrelSpawnType13C(void) {
    tagBarrelAnimSetSpeed(0x13);
}

void tagBarrelSpawnType13D(void) {
    tagBarrelAnimSetSpeed(0x13);
}

void tagBarrelSpawnType13E(void) {
    tagBarrelAnimSetSpeed(0x13);
}

void tagBarrelSpawnType13F(void) {
    tagBarrelAnimSetSpeed(0x13);
}

extern u8 D_global_asm_807FBBA8;

void tagBarrelCheckPlayerState(void) {
    s32 phi_v1;
    PlayerAdditionalActorData *PaaD = gPlayerPointer->PaaD;

    phi_v1 = FALSE;
    if (D_global_asm_807FBBA8 && (PaaD->unk1F0 & 0x200000)) {
        phi_v1 = TRUE;
    }
    if (((gCurrentActorPointer->object_properties_bitfield & 0x10) == 0) || (phi_v1 != 0)) {
        actorListSpawnNodeEntryDefault(0x55, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0, 1.0f, gCurrentActorPointer);
    }
}

void tagBarrelSpawnType95(void) {
    tagBarrelAnimSetSpeed(0x95);
    actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0.0f);
    gCurrentActorPointer->y_position = gCurrentActorPointer->floor;
}

typedef struct {
    u8 unk0;
    u8 unk1;
} AAD_8067BDF8;

void tagBarrelCheckProximity(void) {
    s8 sp1F = 0;
    AAD_8067BDF8 *temp_a1 = gCurrentActorPointer->additional_actor_data;
    tagBarrelCheckProximityAndFall(0x13, (u8 *)temp_a1, &temp_a1->unk1, &sp1F);
}

typedef struct {
    s16 unk0;
    s8 unk2;
    s8 unk3;
    s8 unk4;
} AAD_global_asm_8067BE30;

void tagBarrelInitDrawDistanceAndState(void) {
    AAD_global_asm_8067BE30 *aaD;
    u32 new_var;
    s16 i;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->draw_distance = 2000;
        aaD->unk0 = 0x1A;
    }
    for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
        new_var = D_global_asm_807FBB70.unk258[i];
        switch (new_var) {
            case 1:
                aaD->unk0 = 0x60;
                break;
            case 2:
                aaD->unk0 = 0;
                break;
            case 3:
                aaD->unk0 = 0x1A;
                break;
        }
    }

    if (aaD->unk0) {
        if (tagBarrelCheckProximityAndFall(aaD->unk0, &aaD->unk2, &aaD->unk3, &aaD->unk4)) {
            aaD->unk0 = 0x1A;
        }
    } else {
        if (D_global_asm_807FBB70.unk38) {
            aaD->unk4 = 1;
        }
        renderActor(gCurrentActorPointer, 0);
    }
}

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
} AAD_8067BF4C;

void tagBarrelCheckProximity1A(void) {
    AAD_8067BF4C *temp_v0 = gCurrentActorPointer->additional_actor_data;
    tagBarrelCheckProximityAndFall(0x1A, &temp_v0->unk2, &temp_v0->unk3, &temp_v0->unk4);
}

u8 tagBarrelCheckProximityAndFall(s16 arg0, u8 *arg1, u8 *arg2, u8 *arg3) {
    u8 sp47;
    f32 d;
    f32 minDistance;
    u8 playerIndex;
    f32 dz;
    f32 dx;

    sp47 = 0;
    minDistance = 99999.0f;
    if (gCurrentActorPointer->object_properties_bitfield & 0x10) {
        animSetSpeed(gCurrentActorPointer, 0, 0.5f);
        animSetLoopMode(gCurrentActorPointer, 0, 0);
        animSetDirection(gCurrentActorPointer, 0, 0);
        animSetLoopLimit(gCurrentActorPointer, 0, -1);
        if ((D_global_asm_807FBBA8 != 0) || (*arg1 != 0) || (*arg3 != 0)) {
            *arg3 = 0;
            sp47 = 1;
        }
        if (sp47 != 0) {
            for (playerIndex = 0; playerIndex < cc_number_of_players; playerIndex++) {
                if (character_change_array[playerIndex].does_player_exist != 0) {
                    dz = character_change_array[playerIndex].playerPointer->z_position - gCurrentActorPointer->z_position;
                    dx = character_change_array[playerIndex].playerPointer->x_position - gCurrentActorPointer->x_position;

                    d = sqrtf(SQ(dz) + SQ(dx));
                    if (d < minDistance) {
                        minDistance = d;
                    }
                }
            }
            if (minDistance > 12.0) {
                *arg1 = 0;
            } else {
                *arg1 = 1;
                sp47 = 0;
            }
        }
    } else {
        sp47 = 1;
        *arg1 = 0;
        gCurrentActorPointer->y_velocity = -10.0f;
        actorApplyVelocity(gCurrentActorPointer);
        actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0);
        if (actorHasActiveMovementFlags(gCurrentActorPointer) != 0) {
            *arg2 = 1;
        } else {
            *arg2 = 0;
        }
    }
    if (sp47) {
        actorListSpawnNodeEntryDefault(arg0, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 8.3, gCurrentActorPointer->z_position, 0, 1.0f, gCurrentActorPointer);
        if (gCurrentActorPointer->object_properties_bitfield & 0x10) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x31, 0xFF, 0x7F, 1);
            effectSetDepth(0);
            effectSetDuration(1);
            drawSpriteAtPosition(&D_global_asm_8071FE08, 0.5f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 7.0f, gCurrentActorPointer->z_position);
        }
    }
    if (*arg2 != 0) {
        gCurrentActorPointer->y_velocity = -10.0f;
        actorApplyVelocity(gCurrentActorPointer);
        actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0);
    }
    renderActor(gCurrentActorPointer, 0);
    return sp47;
}

typedef struct {
    u8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    f32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
} AAD_global_asm_8067C2B8;

void tagBarrelRotateUpdate(void) {
    AAD_global_asm_8067C2B8 *temp_v0;

    temp_v0 = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk68 |= 4;
        gCurrentActorPointer->object_properties_bitfield |= 0x80;
        temp_v0->unk0 = 0;
        temp_v0->unk8 = 0;
        temp_v0->unk4 = 0.0f;
    }
    if (!(gCurrentActorPointer->unk68 & 4)) {
        gCurrentActorPointer->unkB8 = 0.0f;
    }
    if (D_global_asm_807FBB70.unk90 != 0) {
        temp_v0->unk8 = 1;
    }
    if (D_global_asm_807FBB70.unk91 != 0) {
        if (temp_v0->unk0 == 0) {
            sfxPlayActorSound(gCurrentActorPointer, 0x10C, 0, 1, 0, 0xFF, 1.0f, 0);
            temp_v0->unk0 = 1;
        }
        temp_v0->unk4 = D_global_asm_807FBB70.unk94 / 1.1;
        gCurrentActorPointer->unkEE = D_global_asm_807FBB70.unk92;
        if (gCurrentActorPointer->unkB8 < temp_v0->unk4) {
            gCurrentActorPointer->unkB8 += 0.8;
            if (temp_v0->unk4 < gCurrentActorPointer->unkB8) {
                gCurrentActorPointer->unkB8 = temp_v0->unk4;
            }
        } else {
            gCurrentActorPointer->unkB8 -= 1.5;
            if (gCurrentActorPointer->unkB8 < 0.0f) {
                gCurrentActorPointer->unkB8 = 0.0f;
            }
        }
        gCurrentActorPointer->unkFA = 0x64;
        actorStepPhysics(gCurrentActorPointer, gCurrentActorPointer->unkEE, gCurrentActorPointer->unkEE);
        actorApplyVelocity(gCurrentActorPointer);
        actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0.0f);
        gCurrentActorPointer->y_position = gCurrentActorPointer->floor;
        if (temp_v0->unk8 == 0) {
            gCurrentActorPointer->noclip_byte = 0x3C;
        }
    } else {
        if ((temp_v0->unk0 != 0) && (gCurrentActorPointer->unkB8 == 0.0)) {
            temp_v0->unk0 = 0;
            sfxStopSlotSound(gCurrentActorPointer, 0);
        }
        temp_v0->unk4 = 0.0f;
        if (gCurrentActorPointer->unkB8 < 0.0f) {
            gCurrentActorPointer->unkB8 += 0.8;
            if (temp_v0->unk4 < gCurrentActorPointer->unkB8) {
                gCurrentActorPointer->unkB8 = temp_v0->unk4;
            }
        } else {
            gCurrentActorPointer->unkB8 -= 1.5;
            if (gCurrentActorPointer->unkB8 < 0.0f) {
                gCurrentActorPointer->unkB8 = 0.0f;
            }
        }
        gCurrentActorPointer->unkFA = 0x64;
        actorStepPhysics(gCurrentActorPointer, gCurrentActorPointer->unkEE, gCurrentActorPointer->unkEE);
        actorApplyVelocity(gCurrentActorPointer);
        actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0.0f);
        if (temp_v0->unk8 == 0) {
            if ((gCurrentActorPointer->unkB8 == 0.0) || !(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
                gCurrentActorPointer->noclip_byte = 2;
            } else {
                gCurrentActorPointer->noclip_byte = 0x3C;
            }
        }
        gCurrentActorPointer->y_position = gCurrentActorPointer->floor;
    }
    renderActor(gCurrentActorPointer, 0);
}

void actorTransformCameraUpdateA(void) {
    throwableBarrelUpdate();
}

void actorTransformCameraUpdateB(void) {
    throwableBarrelUpdate();
}

void actorTransformCameraUpdateC(void) {
    throwableBarrelUpdate();
}

void textMarkerUpdateMatrixWrapper(void) {
    carryObjectUpdate();
}

void actorTransformCameraUpdateD(void) {
    throwableBarrelUpdate();
}

// Jumptable
#if !defined(NONMATCHING) || defined(NMOFF_throwableBarrelUpdate)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/throwableBarrelUpdate.s")
#else
// C: imported/global_asm/throwableBarrelUpdate.c (tools/import_fn.py)
#endif

int effectTumbleBounceUpdate(); // TODO: Signature

void tagBarrelDespawnEffects(void) {
    f32 scale;
    s32 temp_s0;
    s32 i;
    s32 pad;

    scale = gCurrentActorPointer->animation_state->scale_y / 0.15;
    rumbleRequest(0, 0xB4, 0xA);
    effectSetDepth(0);
    effectSetDuration(1);
    drawSpriteAtPosition(&D_global_asm_8071FE08, scale * 0.75, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
    playSoundAtActorPosition(gCurrentActorPointer, 0x23, 0xFF, 0x7F, 1);
    for (i = 0; i < 7; i++) {
        temp_s0 = (s32)(randomLcgNext() / 10000U) % 3;
        effectSetDepth(1);
        effectSetDuration(0xA);
        effectSetCallback(effectTumbleBounceUpdate);
        effectSetFrameDelay(2);
        effectSetSpeed(2);
        switch (temp_s0) {
            case 0:
                drawSpriteAtPosition(&D_global_asm_8071FE64, scale * 0.25, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
                break;
            case 1:
                drawSpriteAtPosition(&D_global_asm_8071FE88, scale * 0.25, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
                break;
            case 2:
                drawSpriteAtPosition(&D_global_asm_8071FEAC, scale * 0.25, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
                break;
        }
    }
}

void tagBarrelSpawnSmokeAndPuffs(f32 x, f32 y, f32 z, f32 arg3, u8 arg4, u8 arg5) {
    f64 sp80;
    f32 sp7C;
    f32 randomZOffset;
    f32 randomXOffset;
    f32 randomYOffset;
    s32 i;

    if (arg5 != 0) {
        playSoundAtPosition(x, y, z, 0xF6, 0xFF, 0x7F, 0x19, 0x1E, 0.3f, 0);
    }
    effectSetDepth(1);
    effectSetCallback(effectPuffExpandFadeUpdate);
    drawSpriteAtPosition(&D_global_asm_80720120, 0.0f, x, y + 5.0f, z);
    sp80 = arg3;
    sp7C = arg3 * 1.5;
    for (i = 0; i < 5; i++) {
        randomXOffset = (RandClamp(20) - 0xA) * arg3;
        randomYOffset = (RandClamp(20) - 0xA) * arg3;
        randomZOffset = (RandClamp(20) - 0xA) * arg3;
        effectSetStartDelay(4);
        effectSetDepth(1);
        effectSetDuration(1);
        effectSetCallback(effectSpinBillboardingUpdate);
        drawSpriteAtPosition(&D_global_asm_80720340, sp7C, x + randomXOffset, y + randomYOffset, z + randomZOffset);
    }
    effectSetStartDelay(4);
    effectSetDepth(1);
    effectSetDuration(1);
    effectSetCallback(effectSpinBillboardingUpdate);
    drawSpriteAtPosition(&D_global_asm_80720340, sp7C, x, y, z);
    if (arg4 != 0) {
        for (i = 0; i < 0xC; i++) {
            effectSetDepth(1);
            effectSetDuration(2);
            effectSetSpeed(i + 0x0B020000);
            effectSetCallback(effectRadialSprayUpdate);
            effectSetFrameDelay(1);
            drawSpriteAtPosition(&D_global_asm_8072038C, sp80 * 0.5, x, y, z);
        }
    }
}

void tagBarrelSpawnActorSmokePuffs(u8 arg0, u8 arg1) {
    tagBarrelSpawnSmokeAndPuffs(
        gCurrentActorPointer->x_position,
        gCurrentActorPointer->y_position,
        gCurrentActorPointer->z_position,
        gCurrentActorPointer->animation_state->scale_y / 0.15,
        arg0,
        arg1
    );
}

void tagBarrelSpawnNodeSmokePuffs(Actor *actor, u8 boneIndex, f32 arg2) {
    f32 x, y, z;

    getBonePosition(gCurrentActorPointer, boneIndex, &x, &y, &z);
    tagBarrelSpawnSmokeAndPuffs(x, y, z, arg2, 0, 1);
}

void tagBarrelResetMovement(void) {
    OtherAdditionalActorData *temp_v0;

    temp_v0 = gCurrentActorPointer->OaaD;
    gCurrentActorPointer->animation_state->scale_x = temp_v0->unkC;
    gCurrentActorPointer->animation_state->scale_y = temp_v0->unkC;
    gCurrentActorPointer->animation_state->scale_z = temp_v0->unkC;
    gCurrentActorPointer->y_position = temp_v0->unk14;
    temp_v0->unk8 = 0;
    temp_v0->unk18 = 0;
    temp_v0->unk10 = temp_v0->unkC;
    gCurrentActorPointer->control_state = 0;
    gCurrentActorPointer->noclip_byte = 2;
    gCurrentActorPointer->object_properties_bitfield &= ~0x200000;
}

void tagBarrelTriggerRecoil(void) {
    tagBarrelResetMovement();
    gCurrentActorPointer->control_state = 0x14;
    gCurrentActorPointer->noclip_byte = 1;
    gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
    gCurrentActorPointer->shadow_opacity = 0;
    slotQueueCancel(5, 0);
}

void tagBarrelCheckRecoil(void) {
    s16 i;

    for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
        if ((D_global_asm_807FBB70.unk258[i] == 1) && (D_global_asm_807FBB70.unk278[i]->unk0) == 0xFF) {
            tagBarrelTriggerRecoil();
        }
    }
}

void tagBarrelUpdateRecoilState0(void) {
    transformBarrelUpdate();
    if (gCurrentActorPointer->control_state == 0) {
        tagBarrelCheckRecoil();
    }
}

void transformBarrelInitScale(void) {
    s16 i;

    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->animation_state->scale_x *= 1.5;
        gCurrentActorPointer->animation_state->scale_y *= 1.5;
        gCurrentActorPointer->animation_state->scale_z *= 1.5;
        gCurrentActorPointer->draw_distance = 2000;
    }
    if (gCurrentActorPointer->control_state == 0) {
        for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
            if (D_global_asm_807FBB70.unk258[i] == 1) {
                effectSetDepth(0);
                effectSetDuration(1);
                drawSpriteAtPosition(&D_global_asm_8071FE08, 0.5f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 7.0f, gCurrentActorPointer->z_position);
                deleteActor(gCurrentActorPointer);
            }
        }
    }
    transformBarrelUpdate();
}

void tagBarrelUpdateAndCheckRecoil(void) {
    transformBarrelUpdate();
    tagBarrelCheckRecoil();
}

void transformBarrelWrapperUpdateA(void) {
    transformBarrelUpdate();
}

void transformBarrelWrapperUpdateB(void) {
    transformBarrelUpdate();
}

void transformBarrelWrapperUpdateC(void) {
    transformBarrelUpdate();
}

void transformBarrelUpdateNear(void) {
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->draw_distance = 800;
    }
    transformBarrelUpdate();
}

void transformBarrelWrapperUpdateD(void) {
    transformBarrelUpdate();
}

// Jumptable
#if !defined(NONMATCHING) || defined(NMOFF_transformBarrelUpdate)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/transformBarrelUpdate.s")
#else
// C: imported/global_asm/transformBarrelUpdate.c (tools/import_fn.py)
#endif

void tagBarrelDespawnOnKongDeselect(void) {
    s16 i;

    for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
        if ((D_global_asm_807FBB70.unk258[i] == 1) && (D_global_asm_807FBB70.unk278[i]->unk0 == 1)) {
            tagBarrelDespawnEffects();
            deleteActor(gCurrentActorPointer);
        }
    }
}

// Jumptable
#if !defined(NONMATCHING) || defined(NMOFF_movingLaunchBarrelUpdate)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/movingLaunchBarrelUpdate.s")
#else
// C: imported/global_asm/movingLaunchBarrelUpdate.c (tools/import_fn.py)
#endif

void tagBarrelUpdateInteractable(void) {
    if ((character_change_array->unk2C0 != 1) || (((extra_player_info_pointer->unk1F4 & 0x40))) || (((current_character_index[0] >= 5)))) {
        gCurrentActorPointer->unk132 = 4;
        gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
        gCurrentActorPointer->shadow_opacity = 0x7F;
    } else if ((character_change_array->unk2C0 == 1) && (!(extra_player_info_pointer->unk1F0 & 0x40)) && (current_character_index[0] < 5)) {
        gCurrentActorPointer->object_properties_bitfield |= 0x8000;
        gCurrentActorPointer->unk132 = 1;
    }
    if (extra_player_info_pointer->unkCA != 0) {
        gCurrentActorPointer->unk132 = 4;
    }
}

void tagBarrelCheckPlayerCollision(void) {
    if (current_character_index[0] >= 5) {
        gCurrentActorPointer->unk132 = 4;
        gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
        gCurrentActorPointer->shadow_opacity = 0x7F;
    } else {
        gCurrentActorPointer->object_properties_bitfield |= 0x8000;
        gCurrentActorPointer->unk132 = 1;
    }
    if (extra_player_info_pointer->unkCA != 0) {
        gCurrentActorPointer->unk132 = 4;
    }
}

u8 tagBarrelGetKongType(void) {
    u8 phi_v1 = 0x64;
    switch (current_map) {
        case MAP_FACTORY:
            if (actorListFindIdByActor(gCurrentActorPointer) == 0xD
            || actorListFindIdByActor(gCurrentActorPointer) == 0xF) {
                phi_v1 = 2;
            }
            break;
        case MAP_FUNGI_DK_BARN:
            if (actorListFindIdByActor(gCurrentActorPointer) == 3) {
                phi_v1 = 2;
            }
            break;
        case MAP_FUNGI:
            if (actorListFindIdByActor(gCurrentActorPointer) == 0x12) {
                phi_v1 = 2;
            }
            break;
        case MAP_AZTEC_LOBBY:
        case MAP_DK_ISLES_SNIDES_ROOM:
            phi_v1 = 2;
            break;
    }
    return phi_v1;
}

// Jumptable
#if !defined(NONMATCHING) || defined(NMOFF_tagBarrelActorUpdate)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/tagBarrelActorUpdate.s")
#else
// C: imported/global_asm/tagBarrelActorUpdate.c (tools/import_fn.py)
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD;
} AAD_global_asm_80681B14;

extern s16 D_global_asm_8074E7E0[];

void tagBarrelCheckDespawn(void) {
    AAD_global_asm_80681B14 *aaD;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        if (isFlagSet(0x302, FLAG_TYPE_PERMANENT)) {
            deleteActor(gCurrentActorPointer);
            return;
        }
    }
    tagBarrelActorUpdate();
    if ((gCurrentActorPointer->control_state == 0xC) && (aaD->unkD < 3)) {
        setFlag(D_global_asm_8074E7E0[aaD->unkA], TRUE, FLAG_TYPE_TEMPORARY);
        tagBarrelDespawnEffects();
        deleteActor(gCurrentActorPointer);
    }
}

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD;
} AAD_global_asm_80681BD8;

void tagBarrelUpdateStateCheck(void) {
    AAD_global_asm_80681BD8 *aaD;
    s32 sp28;
    s32 i;
    s32 var_s1;

    aaD = gCurrentActorPointer->additional_actor_data;
    tagBarrelActorUpdate();
    if (!isFlagSet(PERMFLAG_PROGRESS_TRAINING_SPAWNED, FLAG_TYPE_PERMANENT)) {
        gCurrentActorPointer->control_state = 0x14;
        gCurrentActorPointer->noclip_byte = 1;
        gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
        gCurrentActorPointer->shadow_opacity = 0;
    } else {
        if (!isFlagSet(PERMFLAG_PROGRESS_ALL_TRAINING_COMPLETE, FLAG_TYPE_PERMANENT)) {
            if (gCurrentActorPointer->control_state == 0xB) {
                var_s1 = 0;
                i = 0;
                do {
                    var_s1 += isFlagSet(i + PERMFLAG_ITEM_MOVE_DIVING, FLAG_TYPE_PERMANENT) != FALSE;
                    i++;
                } while (i < 4);
                if (var_s1 == 4) {
                    playCutscene(gPlayerPointer, 3, 1);
                    setFlag(PERMFLAG_PROGRESS_ALL_TRAINING_COMPLETE, TRUE, FLAG_TYPE_PERMANENT);
                }
            }
        }
        switch (aaD->unk6) {
            case 0xB1:
                sp28 = PERMFLAG_ITEM_MOVE_DIVING;
                break;
            case 0xB6:
                sp28 = PERMFLAG_ITEM_MOVE_VINES;
                break;
            case 0xB4:
                sp28 = PERMFLAG_ITEM_MOVE_ORANGETHROWING;
                break;
            case 0xB5:
                sp28 = PERMFLAG_ITEM_MOVE_BARRELTHROWING;
                break;
        }
        if (isFlagSet(sp28, FLAG_TYPE_PERMANENT) != FALSE) {
            aaD->unkC = 1;
            aaD->unkA = 0;
            if (gCurrentActorPointer->control_state == 0) {
                gCurrentActorPointer->control_state = 0x14;
                gCurrentActorPointer->noclip_byte = 1;
                gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
                gCurrentActorPointer->shadow_opacity = 0;
            }
        } else {
            if (gCurrentActorPointer->control_state == 0x14) {
                gCurrentActorPointer->noclip_byte = 2;
                gCurrentActorPointer->control_state = 0x15;
            }
        }
    }
    if ((gCurrentActorPointer->control_state == 0xC) && (aaD->unkD < 3)) {
        tagBarrelDespawnEffects();
        deleteActor(gCurrentActorPointer);
    }
}

s32 tagBarrelIsSpecial(Actor *);
extern s16 D_global_asm_80750390;

typedef struct {
    s16 unk0;
    Actor *unk4;
} AAD_80681E18;

extern s32 D_global_asm_807FBB68;

void rocketbarrelUpdate(void) {
    AAD_80681E18 *aaD;
    s16 i;
    Actor *temp_a1;
    s32 pad3;
    s32 moves;
    s32 pad2;
    s32 pad;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->floor = 99999.0f;
        collisionCheckGroundAtPoint(gCurrentActorPointer->x_position, gCurrentActorPointer->z_position, &gCurrentActorPointer->floor);
        if (gCurrentActorPointer->unk124->unk0_s32 == 1) {
            if (tagBarrelIsSpecial(gCurrentActorPointer) == 0) {
                gCurrentActorPointer->control_state = 0x14;
                gCurrentActorPointer->noclip_byte = 1;
                gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
                gCurrentActorPointer->shadow_opacity = 0;
            }
        }
    }
    if ((gCurrentActorPointer->control_state == 0) && (D_global_asm_807FBB70.unk200 == 4)) {
        aaD->unk0 = 0xA;
        gCurrentActorPointer->control_state = 1;
        gCurrentActorPointer->noclip_byte = 1;
        aaD->unk4 = D_global_asm_807FBB70.unk1FC;
        gCurrentActorPointer->object_properties_bitfield |= 0x200000;
        switch (current_map) {
            case MAP_HELM:
            case MAP_KROOL_BARREL_DIDDY_ROCKETBARREL_GAME:
            case MAP_KROOL_FIGHT_DIDDY_PHASE:
                break;
            default:
                playSong(MUSIC_72_ROCKETBARREL_BOOST, 1.0f);
                break;
        }
    }
    switch (gCurrentActorPointer->control_state) {
        case 0:
            if (current_character_index[0] < 5) {
                moves = D_global_asm_807FC950->character_progress[current_character_index[0]].moves;
            }
            if ((gPlayerPointer->unk58 == ACTOR_DIDDY) && (moves >= 2)) {
                gCurrentActorPointer->object_properties_bitfield |= 0x8000;
                gCurrentActorPointer->unk132 = 1;
            } else {
                gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
                gCurrentActorPointer->shadow_opacity = 0x78;
                gCurrentActorPointer->unk132 = 2;
            }
            billboardSubmit(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0xC, 0xC, 1, 0x64, 0x78, 0, 1.0f);
            break;
        case 1:
            aaD->unk0--;
            if (aaD->unk0 == 0) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x1C6, 0xFF, 0x7F, 0);
                gCurrentActorPointer->control_state = 2;
                slotQueueUpdate(5, D_global_asm_807FBB68 & 2 ? 0 : 1, 0);
            }
            break;
        case 2:
            tagBarrelDespawnEffects();
            gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
            gCurrentActorPointer->shadow_opacity = 0;
            actorAppendCallback(aaD->unk4, gCurrentActorPointer, 0x40, 1, 0, NULL);
            temp_a1 = aaD->unk4;
            actorAppendPlayerLaunch(gCurrentActorPointer, temp_a1, temp_a1->y_rotation, D_global_asm_80750390, 0);
            playerMountBarrel(aaD->unk4, gCurrentActorPointer);
            extra_player_info_pointer->unk1A3 = 1;
            gCurrentActorPointer->control_state = 3;
            break;
        case 3:
            if (D_global_asm_807FBB70.unk0 != 0) {
                gCurrentActorPointer->object_properties_bitfield |= 0x8000;
                gCurrentActorPointer->noclip_byte = 2;
                gCurrentActorPointer->object_properties_bitfield &= 0xFFDFFFFF;
                gCurrentActorPointer->control_state = 0;
            }
            break;
        case 20:
            for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
                if (D_global_asm_807FBB70.unk258[i] == 1) {
                    gCurrentActorPointer->noclip_byte = 2;
                    gCurrentActorPointer->control_state = 0x15;
                }
            }
            break;
        case 21:
            gCurrentActorPointer->shadow_opacity += 0xA;
            if (gCurrentActorPointer->shadow_opacity >= 0xF1) {
                gCurrentActorPointer->object_properties_bitfield |= 0x8000;
                gCurrentActorPointer->control_state = 0;
            }
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

#if !defined(NONMATCHING) || defined(NMOFF_cannonUpdate)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/cannonUpdate.s")
#else
extern f32 D_global_asm_8074E7F8;
extern f32 D_global_asm_8074E7FC;
extern f32 D_global_asm_8074E804;
extern u8 D_global_asm_8074E810;

extern f32 D_global_asm_8074E7F4;
extern f32 D_global_asm_8074E800;
extern f32 D_global_asm_8074E808;
typedef struct CannonGameAAD {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    Actor *unk4;
    s16 unk8;
} CannonGameAAD;

// From Donkey-Kong-64-Recompiled, minus its stick-inversion hook.
void cannonUpdate(void) {
    CannonGameAAD *temp_s1;
    Actor* sp58;
    f32 sp54;
    s32 i;
    f32 temp_f18;
    u8 sp4B;
    u8 sp4A;
    s32 pad[3];
    s32 stick_x, stick_y;

    temp_s1 = gCurrentActorPointer->AAD_as_array[0];
    sp4B = 0;
    sp4A = 0;
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        gCurrentActorPointer->unk132 = 1;
        temp_s1->unk2 = 0U;
        temp_s1->unk8 = 0;
        temp_s1->unk1 = 0U;
        temp_s1->unk3 = 0U;
    }
    if ((gCurrentActorPointer->control_state == 2) || (gCurrentActorPointer->control_state == 3)) {
        stick_x = D_global_asm_807FD610[0].unk2E;
        stick_y = D_global_asm_807FD610[0].unk2F;
        sp58 = temp_s1->unk4->PaaD->unk104;
        temp_s1->unk8 -= ((stick_x * 0.08 * D_global_asm_8074E7F8 * 4096.0) / 360.0);
        temp_s1->unk8 &= 0xFFF;
        sp54 = mathSinF(temp_s1->unk8) * D_global_asm_8074E7F4;
        temp_f18 = mathCosF(temp_s1->unk8) * D_global_asm_8074E7F4;
        D_global_asm_8074E804 -= (stick_y * 0.04 * D_global_asm_8074E800);
        if (D_global_asm_8074E804 > 50.0) {
            D_global_asm_8074E804 = 50.0f;
        }
        if (D_global_asm_8074E804 < -50.0) {
            D_global_asm_8074E804 = -50.0f;
        }
        camSetFixedView(sp58,
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->y_position + D_global_asm_8074E7FC,
            gCurrentActorPointer->z_position,
            gCurrentActorPointer->x_position + sp54,
            gCurrentActorPointer->y_position + D_global_asm_8074E7FC + D_global_asm_8074E804,
            gCurrentActorPointer->z_position + temp_f18,
            0U
        );
        if (camIsCutsceneActive() == 0) {
            addActorToTextOverlayRenderArray(playerViewDrawCrosshair, gPlayerPointer, 3U);
            addActorToTextOverlayRenderArray(playerViewDrawCenterMask, gPlayerPointer, 3U);
        }
        actorSetTriangleEnableById(gCurrentActorPointer, 0, 0U);
    } else {
        actorSetTriangleEnableById(gCurrentActorPointer, 0, 1U);
    }
    if (temp_s1->unk2) {
        addActorToTextOverlayRenderArray(renderRemainingShotsHUD, (Actor *)temp_s1, 3U);
    }
    if ((gCurrentActorPointer->unk11C) && (temp_s1->unk2) && (gCurrentActorPointer->unk11C->control_state == 5) && (temp_s1->unk1 == 0)) {
        temp_s1->unk1 = 0x1EU;
    }
    if (temp_s1->unk1) {
        temp_s1->unk1--;
        if (temp_s1->unk1 == 0) {
            sp4B = 1;
        }
    }
    for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
        if (D_global_asm_807FBB70.unk258[i] == 1) {
            temp_s1->unk3 = 1U;
            sp4A = temp_s1->unk3;
        }
    }
    if ((sp4B) || (sp4A)) {
        temp_s1->unk2 = 0U;
        if ((gCurrentActorPointer->control_state == 2) || (gCurrentActorPointer->control_state == 3)) {
            gCurrentActorPointer->control_state = 3;
        } else {
            gCurrentActorPointer->control_state = 0;
            gCurrentActorPointer->noclip_byte = 2;
        }
        if (gCurrentActorPointer->unk11C) {
            deleteActor(gCurrentActorPointer->unk11C);
            gCurrentActorPointer->unk11C = NULL;
        }
        if (sp4B) {
            csModelStateSetFirstByte(0x30, 0);
            csModelStateSetFirstByte(0x2F, 0);
            csModelStateSetFirstByte(0x31, 0);
        }
    }
    switch (gCurrentActorPointer->control_state) {
        case 0:
            gCurrentActorPointer->unk132 = 1;
            if ((D_global_asm_807FBB70.unk200 == 5) && (temp_s1->unk3 == 0)) {
                gCurrentActorPointer->control_state = 1;
                gCurrentActorPointer->unk132 = 2;
            }
            break;
        case 1:
            if (D_global_asm_807FBB70.unk200 == 4) {
                gCurrentActorPointer->control_state = 2;
                temp_s1->unk0 = 6U;
                temp_s1->unk4 = (Actor* ) D_global_asm_807FBB70.unk1FC;
                if (temp_s1->unk2 == 0) {
                    csModelStateSetFirstByte(0x30, 0xA);
                    temp_s1->unk2 = 1U;
                    hudSpawnCountdownTimer(0xC8, 0x20, D_global_asm_8074E810);
                    hudCountdownTimerStart(gLastSpawnedActor);
                    gCurrentActorPointer->object_properties_bitfield |= 0x200000;
                }
                gCurrentActorPointer->object_properties_bitfield &= ~4;
                gCurrentActorPointer->noclip_byte = 1;
            }
            break;
        case 2:
            if ((D_global_asm_807FD610[0].unk2C & 0x2000) && (!actorCountOwnedByClass(gCurrentActorPointer, 4U, NULL)) && (temp_s1->unk0)) {
                f32 temp_f0_3;
                f32 sp34;
                
                projectileSetTargetCoords(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1] + D_global_asm_8074E7FC, gCurrentActorPointer->position.f[2]);
                temp_f0_3 = mathAtan2(
                    character_change_array->look_at_at_y - character_change_array->look_at_eye[1],
                    sqrtf(
                        SQ(character_change_array->look_at_at_x - character_change_array->look_at_eye[0]) +
                        SQ(character_change_array->look_at_at_z - character_change_array->look_at_eye[2]) 
                    )
                );
                sp34 = sinApprox(temp_f0_3) * D_global_asm_8074E808;
                projectileSpawnNodeEntry(0x4A, 0, 0.6f, temp_s1->unk8, cosApprox(temp_f0_3) * D_global_asm_8074E808, sp34, gCurrentActorPointer);
                playSoundAtActorPosition(gCurrentActorPointer, 0x17, 0xFFU, 0x7F, 0x19U);
                temp_s1->unk0--;
                if (temp_s1->unk0 == 0) {
                    gCurrentActorPointer->control_state = 3;
                }
            }
            break;
        case 3:
            if (!actorCountOwnedByClass(gCurrentActorPointer, 4U, NULL)) {
                actorAppendCallback(temp_s1->unk4, gCurrentActorPointer, 0x40, 1U, 0, NULL);
                actorAppendMoveTarget3D(gCurrentActorPointer, temp_s1->unk4, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2] - 42.0f, 2U, 1U);
                temp_s1->unk4->object_properties_bitfield &= ~8;
                playerResumeLocomotion(temp_s1->unk4);
                gCurrentActorPointer->object_properties_bitfield |= 4;
                gCurrentActorPointer->control_state = 0;
                gCurrentActorPointer->noclip_byte = 2;
            }
            break;
    }
    renderActor(gCurrentActorPointer, 0U);
}
#endif

#if !defined(NONMATCHING) || defined(NMOFF_tagBarrelOrbitKongs)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/tagBarrelOrbitKongs.s")
#else
// C: imported/global_asm/tagBarrelOrbitKongs.c (tools/import_fn.py)
#endif

typedef struct {
    u16 unk0;
} AAD_global_asm_80682E38;

extern u16 *D_global_asm_807FBB54;

void actorScriptStartByKongIndex(Actor *arg0, AAD_global_asm_80682E38 *arg1, s32 arg2) {
    arg2 = arg2 * 7 + arg1->unk0 - 2;
    playActorAnimation(arg0, D_global_asm_807FBB54[arg2]);
}

void tagBarrelOrbitKongs(void *);

typedef struct {
    s32 unk0;
    s16 unk4;
    s8 unk6;
    u8 unk7;
    Actor *unk8[5];
    Actor *unk1C;
} Struct80682E38_arg0;

void tagBarrelSpawnKongs(Struct80682E38_arg0 *arg0) {
    s32 var_a2;
    s16 modelIndex;
    Actors actorIndex;
    s32 i;
    AAD_global_asm_80682E38 *aaD;

    spawnActor(ACTOR_SPOTLIGHT, 0xA8);
    arg0->unk1C = gLastSpawnedActor;
    gLastSpawnedActor->x_position = (mathSinF(gCurrentActorPointer->y_rotation) * 35.0f) + gCurrentActorPointer->x_position;
    gLastSpawnedActor->y_position = (gCurrentActorPointer->y_position - 10.0f) - 2.0f;
    gLastSpawnedActor->z_position = (mathCosF(gCurrentActorPointer->y_rotation) * 35.0f) + gCurrentActorPointer->z_position;
    for (i = 0; i < 5; i++) {
        if (isFlagSet(mapGetConfigValue(gCurrentActorPointer->unk58, i), FLAG_TYPE_PERMANENT) != FALSE) {
            actorIndex = ACTOR_TAGBARREL_KONG;
            modelIndex = D_global_asm_8074E814[i].unk0;
        } else {
            actorIndex = ACTOR_TAGBARREL_LOCKED;
            modelIndex = 0xD2;
        }
        spawnActor(actorIndex, modelIndex);
        arg0->unk8[i] = gLastSpawnedActor;
        gLastSpawnedActor->y_rotation = gCurrentActorPointer->y_rotation;
        gLastSpawnedActor->object_properties_bitfield |= 0x40000000;
        if (actorIndex == ACTOR_TAGBARREL_KONG) {
            aaD = gLastSpawnedActor->additional_actor_data;
            aaD->unk0 = D_global_asm_8074E814[i].unk2;
            playerKongStopAudioChannels(gLastSpawnedActor, aaD->unk0);
            if (i == arg0->unk6) {
                var_a2 = 0x8B;
            } else {
                var_a2 = 0x8A;
            }
            actorScriptStartByKongIndex(gLastSpawnedActor, aaD, var_a2);
        } else {
            RaceAdditionalActorData2 *RaaD2 = gLastSpawnedActor->RaaD2;
            RaaD2->unk0 = i;
        }
    }
    tagBarrelOrbitKongs(arg0);
}

typedef struct {
    s32 unk0[5];
} Struct8074E834;

extern Struct8074E834 D_global_asm_8074E834;

typedef struct {
    u8 unk0;
} AAD_global_asm_8068304C;

void tagBarrelUpdateSelectedKong(void) {
    Struct8074E834 sp2C;
    AAD_global_asm_8068304C *sp28;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        sp2C = D_global_asm_8074E834;
        sp28 = gCurrentActorPointer->additional_actor_data;
        gCurrentActorPointer->object_properties_bitfield |= 0x1000;
        animSetLoopLimit(gCurrentActorPointer, 0, 1);
        animSetFinished(gCurrentActorPointer, 0, 1);
        animSetFrameAndSubframe(gCurrentActorPointer, 0, sp2C.unk0[sp28->unk0], 0);
        playActorAnimation(gCurrentActorPointer, 0x329);
    }
    gCurrentActorPointer->unk16D = gCurrentActorPointer->unk15F;
    gCurrentActorPointer->y_rotation += 0x32;
    gCurrentActorPointer->y_rotation &= 0xFFF;
    renderActor(gCurrentActorPointer, 0);
}

typedef struct {
    u16 unk0;
    u16 unk2;
    void *unk4; // TODO: Function pointer
    s32 unk8;
} AAD_80683158;

void kongChainUpdateDiddy(void);
void playerWeaponSpawnProjectile(void);

void kongChainInit(s32, s32, s32);

void tagBarrelInteractiveUpdate(void) {
    s32 sp3C;
    AAD_80683158 *aaD;
    s32 (*temp_v0_3)(Actor *, AnimationStateUnk1C *, s32 *);

    sp3C = 0;
    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->object_properties_bitfield |= 0x1000;
        gCurrentActorPointer->animation_state->unk1C = malloc(32 * sizeof(AnimationStateUnk1C));
        heapClearBlock(gCurrentActorPointer->animation_state->unk1C);
        kongChainInit(0, (s32)gCurrentActorPointer->unk178, aaD->unk0);
        switch (aaD->unk0) {
            case 2:
                aaD->unk4 = playerWeaponAimTarget;
                break;
            case 3:
                aaD->unk4 = kongChainUpdateDiddy;
                break;
            case 5:
                aaD->unk4 = playerWeaponSpawnProjectile;
                break;
        }
    } else {
        temp_v0_3 = aaD->unk4;
        if (temp_v0_3 != NULL) {
            temp_v0_3(gCurrentActorPointer, gCurrentActorPointer->animation_state->unk1C, &sp3C);
        }
    }
    gCurrentActorPointer->animation_state->unk1C[sp3C].unk0 = 0;
    gCurrentActorPointer->unk16D = gCurrentActorPointer->unk15F;
    gCurrentActorPointer->y_rotation = mathAngleBetweenPoints2D(character_change_array->look_at_eye_x, character_change_array->look_at_eye_z, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position);
    if ((currentActorAnimTryIdleVariant(0, &aaD->unk8) != 0) && (((aaD->unk0 == 3)) || (aaD->unk0 == 5))) {
        currentActorAnimTryIdleVariant(0x81, &aaD->unk8);
    }
    renderActor(gCurrentActorPointer, 0);
}

int tagBarrelCheckKongFlag(Actors arg0, s32 arg1) {
    s32 pad;
    s32 sp28;
    s32 flagIsSet;
    s32 flagIndex;

    flagIsSet = FALSE;
    switch (current_map) {
        default:
            return FALSE;
        case MAP_JAPES:
        case MAP_FACTORY:
        case MAP_GALLEON:
        case MAP_AZTEC:
        case MAP_TROFF_N_SCOFF:
        case MAP_FUNGI:
            sp28 = playerGetActorTypeFlag(&flagIndex);
            if (sp28 != 0) {
                flagIsSet = isFlagSet(flagIndex, FLAG_TYPE_PERMANENT);
                if ((arg1 != 0) && (!flagIsSet)) {
                    setFlag(flagIndex, TRUE, FLAG_TYPE_PERMANENT);
                    playCutscene(gPlayerPointer, 0x19, 4);
                    gCurrentActorPointer->noclip_byte = 1;
                    gCurrentActorPointer->control_state_progress = 0xB;
                }
            }
            return sp28 != 0 && !flagIsSet;
    }
}

#if !defined(NONMATCHING) || defined(NMOFF_tagBarrelStartSelection)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/tagBarrelStartSelection.s")
#else
// C: imported/global_asm/tagBarrelStartSelection.c (tools/import_fn.py)
#endif

/*
// Needs some PaaD untangling I think
// Switch case for control_state_progress?
void tagBarrelStartSelection(YetAnotherAdditionalActorData *arg0) {
    void *sp34;
    void *sp30;
    s32 sp28;
    s32 sp20;
    s16 temp_v0_3;
    s16 temp_v0_4;
    u16 temp_v0_2;
    u8 temp_v0;
    Actor *temp_a0;
    void *temp_a1;
    Actor *temp_t1;
    void *temp_v0_5;
    s32 phi_v0;
    s32 phi_a1;

    temp_v0 = gCurrentActorPointer->control_state_progress;
    if (temp_v0 != 0) {
        if (temp_v0 != 1) {
            if (temp_v0 != 0xA) {
                if ((temp_v0 == 0xB) && (camIsCutsceneActive(&gCurrentActorPointer) == 0)) {
                    gCurrentActorPointer->noclip_byte = 2;
                    gCurrentActorPointer->control_state_progress = 0;
                }
            } else {
                goto block_6;
            }
        } else {
            temp_v0_2 = arg0->unk4;
            if (temp_v0_2 != 0) {
                arg0->unk4 = temp_v0_2 - 1;
                return;
            }
            temp_a0 = arg0->unk0;
            temp_v0_3 = temp_a0->unk12C;
            temp_a1 = temp_a0->unk174;
            phi_v0 = temp_v0_3;
            if (temp_v0_3 == -1) {
                phi_v0 = 0;
            }
            sp28 = phi_v0;
            sp34 = temp_a0;
            sp30 = temp_a1;
            playerRestoreKongState(temp_a0, temp_a1, &gCurrentActorPointer);
            playerRevertAnimalTransformation(arg0->unk0, temp_a1);
            sp20 = phi_v0;
            lightGetColor(&arg0->unk2C, &arg0->unk30, &arg0->unk34, phi_v0);
            lightSetColor(1.0f, 1.0f, 1.0f, sp20);
            gCurrentActorPointer->y_rotation = arg0->unk22;
            gCurrentActorPointer->noclip_byte = 1;
            temp_v0_4 = sp34->unk5A;
            global_properties_bitfield &= 0xFFFCFFCF;
            arg0->unk6 = 0;
            if (temp_v0_4 != D_global_asm_8074E814[arg0->unk6].unk2) {
                do {
                    arg0->unk6 = arg0->unk6 + 1;
                } while (temp_v0_4 != D_global_asm_8074E814[arg0->unk6].unk2);
            }
            arg0->unk7 = arg0->unk6;
            phi_a1 = arg0->unk6;
            if (current_map != MAP_HELM) {
                playSong(MUSIC_101_TAG_BARREL_ALL_OF_THEM, 1.0f);
                sfxSetChannelParam(0x65, 0x7E - *(&D_global_asm_8074E848 + (arg0->unk6 * 4)), 1);
                phi_a1 = arg0->unk6;
            }
            setFlag(mapGetConfigValue(gCurrentActorPointer->unk58, phi_a1), TRUE, FLAG_TYPE_PERMANENT);
            tagBarrelSpawnKongs(arg0);
            camSaveYaw(sp30->unk104);
            arg0->unk38 = sp34->unkE6;
            sp34->unkE6 = gCurrentActorPointer->y_rotation;
            eepromSavePlayerData(); // saveTheGame()
            playCutscene(gCurrentActorPointer, 0xE, 0xC);
            camSetHoldMode(sp30->unk104);
            slotQueueClearAllFlags();
            gCurrentActorPointer->control_state = 1;
            gCurrentActorPointer->control_state_progress = 0;
        }
    } else {
block_6:
        if (D_global_asm_807FBB70.unk200 == 4) {
            temp_t1 = D_global_asm_807FBB70.unk1FC;
            arg0->unk0 = temp_t1;
            temp_t1->unk144 = 1;
            temp_v0_5 = arg0->unk0->unk174;
            temp_v0_5->unk1F0 |= 0x20000000;
            gCurrentActorPointer->control_state_progress = 1;
            arg0->unk4 = 2;
            arg0->unk3C = 0;
        }
    }
}
*/

// Doable, might need some structs?
#if !defined(NONMATCHING) || defined(NMOFF_tagBarrelUpdateSelection)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/tagBarrelUpdateSelection.s")
#else
// C: imported/global_asm/tagBarrelUpdateSelection.c (tools/import_fn.py)
#endif

// TODO: This is probably wrong
typedef struct {
    Actor *unk8;
} Struct80683A80_arg0;

extern s32 D_global_asm_8074E85C[];

s32 tagBarrelGetKongName(Struct80683A80_arg0 *arg0, s32 arg1) {
    s32 new_var;
    s32 var_a2;

    new_var = arg0[arg1 + 2].unk8->unk58;
    var_a2 = 0;
    if ((new_var ^ 0x13C) == 0) {
        var_a2 = (s32)(getTextString(2, D_global_asm_8074E85C[arg1], 1));
    }
    return var_a2;
}

// Displaylist stuff
#if !defined(NONMATCHING) || defined(NMOFF_tagBarrelRenderSelectionHud)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/tagBarrelRenderSelectionHud.s")
#else
// C: imported/global_asm/tagBarrelRenderSelectionHud.c (tools/import_fn.py)
#endif

void tagBarrelInitUnlockedKongs(Actor *arg0) {
    s32 kongIndex;

    for (kongIndex = 0; kongIndex < 5; kongIndex++) {
        if (isFlagSet(mapGetConfigValue(arg0->unk58, kongIndex), FLAG_TYPE_PERMANENT)) {
            actorSetSegmentFlag(arg0, D_global_asm_8074E814[kongIndex].unk4);
        }
    }
}

// Tag barrel
void tagBarrelUpdate(void) {
    YetAnotherAdditionalActorData *YaaD;

    YaaD = gCurrentActorPointer->YaaD;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        YaaD->unk22 = gCurrentActorPointer->y_rotation;
        YaaD->unk24 = gCurrentActorPointer->y_position;
        gCurrentActorPointer->unk146 = 0;
        gCurrentActorPointer->unk15E = 0;
        effectSetFrameDelay(2);
        effectSetDuration(-1);
        effectSetDepth(1);
        effectSetMaxDistance(1000);
        effectSetFlags(4);
        drawSpriteAtPosition(
            &D_global_asm_8071FC8C,
            1.3f,
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->y_position + 13.0,
            gCurrentActorPointer->z_position
        );
        if (mapUsesChunkCulling()) {
            gCurrentActorPointer->draw_distance = 2000;
        } else {
            gCurrentActorPointer->draw_distance = 350;
        }
        gCurrentActorPointer->floor = gCurrentActorPointer->y_position;
        actorUpdateFloorContactAndTilt(gCurrentActorPointer, 0.0f);
        gCurrentActorPointer->locked_to_pad = 0;
        gCurrentActorPointer->object_properties_bitfield |= 2;
    }
    tagBarrelInitUnlockedKongs(gCurrentActorPointer);
    tagBarrelUpdateInteractable();
    actorUpdatePrevContactFlags(gCurrentActorPointer);

    switch (gCurrentActorPointer->control_state) {
        case 0:
            if (YaaD->unk4) {
                YaaD->unk4--;
                if (!YaaD->unk4) {
                    gCurrentActorPointer->noclip_byte = 2;
                }
            } else {
                tagBarrelStartSelection(YaaD);
            }
            if (gCurrentActorPointer->control_state_progress == 0xA) {
                if ((gPlayerPointer->unk6A & 4) || playerKongHasWorldGoldenBanana()) {
                    gCurrentActorPointer->control_state_progress = 0;
                } else {
                    if ((gPlayerPointer->locked_to_pad != 1) && (gPlayerPointer->unk6A & gPlayerPointer->unk6C & 1)) {
                        tagBarrelCheckKongFlag(gPlayerPointer->unk58, 1);
                    }
                }
            }
            break;
        case 1:
            tagBarrelUpdateSelection(YaaD);
            addActorToTextOverlayRenderArray(tagBarrelRenderSelectionHud, gCurrentActorPointer, 3);
            break;
        case 2:
            if (YaaD->unk4) {
                YaaD->unk4--;
            } else {
                actorAppendPlayerLaunch(gCurrentActorPointer, YaaD->unk0, YaaD->unk38, 180.0f, 0x46);
                actorAppendCallback(YaaD->unk0, gCurrentActorPointer, 0x40, 1, 0, 0);
                slotQueuePopActiveMask();
                gCurrentActorPointer->control_state = 0;
                gCurrentActorPointer->control_state_progress = 0;
                if (tagBarrelCheckKongFlag(gPlayerPointer->unk58, 0)) {
                    gCurrentActorPointer->control_state_progress = 0xA;
                }
                YaaD->unk4 = 0x1E;
            }
            break;
    }
    billboardSubmit(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0x1E, 0x1E, 1, 0x64, 0x78, 0, 1.0f);
    if (gCurrentActorPointer->control_state != 1) {
        gCurrentActorPointer->y_rotation += 0x32;
        gCurrentActorPointer->y_rotation &= 0xFFF;
        gCurrentActorPointer->y_position = mathSinF(YaaD->unk28) * 5.0f + YaaD->unk24;
        YaaD->unk28 += 0x32;
        YaaD->unk28 &= 0xFFF;
    }
    renderActor(gCurrentActorPointer, 0);
}

void tagBarrelWrapperUpdateA(void) {
    tagBarrelUpdate();
}

void tagBarrelWrapperUpdateB(void) {
    tagBarrelUpdate();
}

void tagBarrelWrapperUpdateC(void) {
    tagBarrelUpdate();
}
