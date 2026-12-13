#include "common.h"

/* structs */
typedef struct {
    u8 unk0[0x10 - 0x0];
    u16 unk10;
    char unk12[0x1E];
    u8 *unk30;
    u8 *unk34;
    u8 unk38[2];
    u8 unk3A;
    u8 unk3B;
    s16 unk3C;
    char unk3E[4];
    u8 unk42;
} AAD_minecart_80027DA0;

typedef struct MinecartStruct0 {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    char unk10[0x1C];
    s16 unk2C;
} MinecartStruct0;

typedef struct MinecartStruct1 {
    u8 pad0[0x3A];
    u8 unk3A;
    u8 unk3B;
    s16 unk3C;
} MinecartStruct1;

typedef struct {
    u8 unk0[0x10 - 0x0];
    s16 unk10; // Used
    s16 unk12;
    u8 unk14[0x34 - 0x14];
    u8 *unk34; // Used
} AAD_80027778;

typedef struct {
    u8 unk0[0x10 - 0x0];
    s16 unk10;
    u8 unk12[0x34 - 0x12];
    s32 unk34;
} A178_minecart_800280BC;

typedef struct {
    u8 unk0[0x88 - 0x0];
    Actor *unk88;
} AAD_800286EC;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s16 unk10; // Used
    s16 unk12;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    void *unk34; // Used
} A178_800286EC;

/* variables */
extern u8 D_global_asm_807FBB85;
extern u8 D_global_asm_807FBD70;
extern u8 D_global_asm_807FBDC4;

// .data
static s32 D_minecart_80028B90[] = {
    0xFF000000,
    0xFF000000,
    0x0B010904,
    0x22011906,
};

static s32 D_minecart_80028BA0[] = {
    0x08000C05,
    0x18002307,
    0x10020D0A,
    0x20020108,
};

static s32 D_minecart_80028BB0[] = {
    0x0C01110B,
    0x18012109,
    0x0603050C,
    0x12030E0E,
};

static s32 D_minecart_80028BC0[] = {
    0x0402070D,
    0x0D02130F,
    0xFF000000,
    0xFF000000,
};

static void *D_minecart_80028BD0[] = {
    D_minecart_80028B90,
    D_minecart_80028BA0,
    D_minecart_80028BB0,
    D_minecart_80028BC0,
};

static s32 D_minecart_80028BE0[] = {
    0x0C110917,
    0x23111915,
    0xFF000000,
    0xFF000000,
};

static s32 D_minecart_80028BF0[] = {
    0x10120D1B,
    0x20120119,
    0x08100D16,
    0x18102414,
};

static s32 D_minecart_80028C00[] = {
    0x0613061F,
    0x12130F1D,
    0x0C11111A,
    0x18110118,
};

static s32 D_minecart_80028C10[] = {
    0xFF000000,
    0xFF000000,
    0x0512071E,
    0x0E12131C,
};

void *D_minecart_80028C20[] = {
    D_minecart_80028BE0,
    D_minecart_80028BF0,
    D_minecart_80028C00,
    D_minecart_80028C10,
};

void *D_minecart_80028C30 = NULL;

s32 D_minecart_80028C34[] = {
    0x00010304,
    0x060709FF,
};

s32 D_minecart_80028C3C[] = {
    0x00FF0000,
};

s32 D_minecart_80028C40[] = {
    0x00010304,
    0x07FF0000,
};

s32 D_minecart_80028C48[] = {
    0x00814387,
    0xFF000000,
};

s32 D_minecart_80028C50[] = {
    0x87438100,
    0xFF000000,
    0x00000000, // PAD?
    0x00000000, // PAD?
};

/* function signatures */
void func_minecart_80024E78(AAD_minecart_80027DA0*, void*, s32, s32);
void func_minecart_800253C0(AAD_minecart_80027DA0*, s16, u8);
void func_minecart_80027EE8(AAD_minecart_80027DA0* arg0);

void func_minecart_800265F0(void) {
    u8 sp47;

    sp47 = 0x96;
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        playActorAnimation(gCurrentActorPointer, 0x310);
        spawnActor(ACTOR_UNKNOWN_284, 0x4C);
        moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentActorPointer, gCurrentActorPointer->animation_state->scale[1] * 1.5);
        gLastSpawnedActor->unk11C = gCurrentActorPointer;
        gLastSpawnedActor->unk168 = -1;
        gLastSpawnedActor->animation_state->scale[0] *= -1.0f;
        gLastSpawnedActor->unkEC = 0x2BC;
        controllerAnimLoadStateAsset1(gLastSpawnedActor, controllerLookupModelAssetId(gLastSpawnedActor));
        spawnActor(ACTOR_UNKNOWN_284, 0x4C);
        moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentActorPointer, gCurrentActorPointer->animation_state->scale[1] * 1.5);
        gLastSpawnedActor->unk11C = gCurrentActorPointer;
        gLastSpawnedActor->unk168 = 1;
        gLastSpawnedActor->unkEC = 0x2BC;
        playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x301, 0xFF, 0x7F, 0, 0, 0.0f, 0);
        gCurrentActorPointer->control_state = 1;
        gCurrentActorPointer->z_rotation = 0x12C;
        gCurrentActorPointer->object_properties_bitfield &= ~0x00008000;
        gCurrentActorPointer->shadow_opacity = 0x96;
    }
    if (volumeTriggerApplyActorState()) {
        if (extra_player_info_pointer->vehicle_actor_pointer->control_state == 5) {
            if (gCurrentActorPointer->control_state == 6) {
                gCurrentActorPointer->control_state = 5;
            } else if (gCurrentActorPointer->control_state == 5) {
                gCurrentActorPointer->control_state = 6;
            }
        }
    }
    switch (gCurrentActorPointer->control_state) {
        case 0:
            gCurrentActorPointer->y_position += 5.0f;
            if (gCurrentActorPointer->control_state_progress++ >= 0x10) {
                gCurrentActorPointer->control_state = 0x3B;
            }
            break;
        case 6:
            sp47 = 0xFA;
            if (((u32)object_timer % D_global_asm_807FDC9C->unkA_u8[0]) == 0) {
                playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x182, 0xFF, 0x7F, 0, 0, 0.3f, 0);
                spawnActor(ACTOR_UNKNOWN_287, 0x50);
                gLastSpawnedActor->unk11C = gCurrentActorPointer;
                moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentActorPointer, 0.06f);
                gCurrentActorPointer->unk15F++;
            }
        case 2:
        case 3:
        case 4:
        case 5:
            if (gCurrentActorPointer->control_state_progress == 0xFF) {
                playActorAnimation(gCurrentActorPointer, 0x311);
                gCurrentActorPointer->control_state = 1;
            }
        case 1:
            gCurrentActorPointer->y_rotation = mathAngleEaseToward(gCurrentActorPointer->y_rotation, (gPlayerPointer->y_rotation + 0x800) & 0xFFF, 8.0f);
            gCurrentActorPointer->x_position = ((((mathSinF(gPlayerPointer->y_rotation) * sp47) + gPlayerPointer->x_position) - gCurrentActorPointer->x_position) * 0.3) + gCurrentActorPointer->x_position;
            gCurrentActorPointer->z_position = ((((mathCosF(gPlayerPointer->y_rotation) * sp47) + gPlayerPointer->z_position) - gCurrentActorPointer->z_position) * 0.3) + gCurrentActorPointer->z_position;
            gCurrentActorPointer->x_position += 4.0f * mathSinF(object_timer * 0x35);
            gCurrentActorPointer->z_position += 4.0f * mathCosF(object_timer * 0x3E);
            gCurrentActorPointer->y_position = (mathSinF(object_timer * 0x32) * 10.0f) + (extra_player_info_pointer->vehicle_actor_pointer->floor + 30.0f);
            break;
    }
    renderActor(gCurrentActorPointer, 0);
}

void func_minecart_80026B6C(MinecartStruct0 *arg0, f32 arg1) {
    arg0->unkA = mathSinF(gPlayerPointer->y_rotation) * (extra_player_info_pointer->vehicle_actor_pointer->unkB8 * arg1) + gPlayerPointer->x_position;
    arg0->unkC = extra_player_info_pointer->vehicle_actor_pointer->floor;
    arg0->unkE = mathCosF(gPlayerPointer->y_rotation) * (extra_player_info_pointer->vehicle_actor_pointer->unkB8 * arg1) + gPlayerPointer->z_position;
}

void func_minecart_80026C54(void) {
    effectSetSpeed(RandClamp(100) + 300);
    effectSetCallback(effectSinkBySpeedUpdate);
    effectSetDepth(1);
    effectSetFlags(4);
    drawSpriteAtPosition(
        D_global_asm_8074E880[RandClamp(1000) % 3],
        0.5f,
        RandClamp(20) + (gCurrentActorPointer->x_position - 10.0f),
        gCurrentActorPointer->y_position,
        RandClamp(20) + (gCurrentActorPointer->z_position - 10.0f)
    );
}

void func_minecart_80026DA8(void) {
    char pad[4];
    MinecartStruct0* sp68;
    s16 sp66;
    char pad1[4];
    char pad2[4];
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    char pad3[4];
    Actor* a11C;
    f32 temp_f12;
    f32 temp_f16;
    f32 var_f2;

    s16* temp_s0_2; //unknown type

    a11C = gCurrentActorPointer->unk11C;
    sp68 = a11C->additional_actor_data;
    sp66 = gCurrentActorPointer->unk168 * gCurrentActorPointer->unkEC;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        controllerAnimSetStateIfChanged(gCurrentActorPointer, 0x59C, 0.0f, 0.0f);
        gCurrentActorPointer->object_properties_bitfield |= 0x800000;
        gCurrentActorPointer->unk16A = 0xFF;
        gCurrentActorPointer->unk16B = 0xFF;
        gCurrentActorPointer->unk16C = 0xFF;
        gCurrentActorPointer->object_properties_bitfield &= ~0x00008000;
        gCurrentActorPointer->shadow_opacity = 0x96;
    }
    gCurrentActorPointer->y_rotation = a11C->y_rotation;
    gCurrentActorPointer->x_position = ((mathSinF(a11C->y_rotation + sp66) * 47.0f + a11C->x_position) - gCurrentActorPointer->x_position) * 0.3 + gCurrentActorPointer->x_position;
    gCurrentActorPointer->z_position =  ((mathCosF(a11C->y_rotation + sp66) * 47.0f + a11C->z_position) - gCurrentActorPointer->z_position) * 0.3 + gCurrentActorPointer->z_position;
    gCurrentActorPointer->y_position =  gCurrentActorPointer->y_position + (a11C->y_position - 10.0f - gCurrentActorPointer->y_position) * 0.3;
    switch (a11C->control_state) {
        case 0x2:
        case 0x3:
            if (((gCurrentActorPointer->unk168 == 1) && (a11C->control_state == 2)) || ((gCurrentActorPointer->unk168 == -1) && (a11C->control_state == 3))) {
                temp_s0_2 = extra_player_info_pointer->vehicle_actor_pointer->additional_actor_data;
                func_minecart_80026C54();
                switch (a11C->control_state_progress) {
                    case 0:
                        if (*temp_s0_2 == NULL) {
                            gCurrentActorPointer->control_state_progress = 0;
                            playActorAnimation(gCurrentActorPointer, 0x312);
                            a11C->control_state_progress = 1;
                            func_minecart_80026B6C(sp68, 2.2f);
                        }
                        break;
                    case 1:     
                        var_f2 = (gCurrentActorPointer->animation_state->unk0->unk4 / 17.0 > 1.0) ? 1.0 : gCurrentActorPointer->animation_state->unk0->unk4 / 17.0;
                        temp_f16 = mathCosF(var_f2 * 2048.0f + 2048.0f) * 0.5 + 0.5;
                        gCurrentActorPointer->x_position = ((sp68->unkA - gCurrentActorPointer->x_position) * temp_f16) + gCurrentActorPointer->x_position;
                        gCurrentActorPointer->y_position = 10.0f + gCurrentActorPointer->y_position + ((extra_player_info_pointer->vehicle_actor_pointer->floor - (10.0f + gCurrentActorPointer->y_position)) * temp_f16);
                        gCurrentActorPointer->z_position = ((sp68->unkE - gCurrentActorPointer->z_position) * temp_f16) + gCurrentActorPointer->z_position;
                        if ((gPlayerPointer->animation_state->unk64 == 0x294) || (( (gCurrentActorPointer->animation_state->unk0->unk4 > 16.0f)) && (gCurrentActorPointer->animation_state->unk0->unk4 < 18.0f))) {
                            gCurrentActorPointer->unk132 = 1;
                        } else {
                            gCurrentActorPointer->unk132 = 0;
                        }
                        if (gCurrentActorPointer->control_state_progress != 0) {
                            a11C->control_state_progress = 0xFF;
                        }
                        break;
                }
            }
            break;
        case 0x4:
        case 0x5:
            if (((gCurrentActorPointer->unk168 == 1) && (a11C->control_state == 4)) || ((gCurrentActorPointer->unk168 == -1) && (a11C->control_state == 5))) {
                func_minecart_80026C54();
                switch (a11C->control_state_progress) {
                    case 0:
                        sp68->unk2C = 0x46;
                        a11C->control_state_progress = 1;
                        gCurrentActorPointer->unk132 = 1;
                        playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x301, 0xFFU, 0x7F, 0U, 0U, 0.0f, 0U);
                        // fallthrough
                    case 1:
                        func_minecart_80026B6C(sp68, 0.3f);
                        if (sp68->unk2C--) {
                            sp58 = mathCosF(sp68->unk2C / 70.0 * 2048.0 + 2048.0) * 0.5 + 0.5;
                            sp54 = mathSinF((2048.0f * sp58));
                            sp50 = mathSinF(sp58 * 1536.0f + 1024.0f) * (gCurrentActorPointer->unk168 * -0x6E);
                            sp4C = (mathCosF(sp58 * 4096.0f) * 0.5 + 0.5) * 50.0 + -30.0;
                            gCurrentActorPointer->x_position = ((((mathSinF((gPlayerPointer->y_rotation - 0x400)) * sp50) + sp68->unkA) - gCurrentActorPointer->x_position) * sp54) + gCurrentActorPointer->x_position;
                            gCurrentActorPointer->y_position = gCurrentActorPointer->y_position + (((extra_player_info_pointer->vehicle_actor_pointer->floor + sp4C) - gCurrentActorPointer->y_position) * sp54);
                            gCurrentActorPointer->z_position = ((((mathCosF((s16) (gPlayerPointer->y_rotation - 0x400)) * sp50) + sp68->unkE) - gCurrentActorPointer->z_position) * sp54) + gCurrentActorPointer->z_position;
                            if (sp68->unk2C < 0x10) {
                                gCurrentActorPointer->unk132 = 0;
                            }
                        } else {
                            a11C->control_state_progress = 0xFF;
                        }
                        break;
                }
                if (gCurrentActorPointer->unk168 == 1) {
                    gCurrentActorPointer->x_rotation = mathAngleEaseToward(gCurrentActorPointer->x_rotation, 0xC00, 7.0f);
                } else {
                    gCurrentActorPointer->x_rotation = mathAngleEaseToward(gCurrentActorPointer->x_rotation, 0x400, 7.0f);
                }
            }
            break;
        case 0x6:
            if (a11C->control_state_progress == 0) {
                sp68->unk2C = D_global_asm_807FDC9C->unkA_u8[1];
                a11C->control_state_progress = 1;
            }
            if (gCurrentActorPointer->unk168 == 1) {
                gCurrentActorPointer->x_rotation = mathAngleEaseToward(gCurrentActorPointer->x_rotation, 0xC00, 16.0f);
            } else {
                gCurrentActorPointer->x_rotation = mathAngleEaseToward(gCurrentActorPointer->x_rotation, 0x400, 16.0f);
            }
            if (sp68->unk2C != 0) {
                sp68->unk2C--;
            } else {
                a11C->control_state_progress = 0xFF;
            }
            if ((gCurrentActorPointer->control_state_progress == 0) && (a11C->unk15F == 4)) {
                extra_player_info_pointer->unk1F0 |= 0x10000000;
                gCurrentActorPointer->unk15F = 0xB4;
                gCurrentActorPointer->control_state_progress++;
            }
            gCurrentActorPointer->unkEC = mathAngleEaseToward(gCurrentActorPointer->unkEC, 0x64, 10.0f);
            break;
        case 0x3B:
            deleteActor(gCurrentActorPointer);
            break;
        case 1:
            break;
    }
    if (a11C->control_state == 6) {
        if (gCurrentActorPointer->unk15F != 0) {
            gCurrentActorPointer->unk15F = gCurrentActorPointer->unk15F - 0xC;
            camSetTarget(extra_player_info_pointer->unk104, extra_player_info_pointer->vehicle_actor_pointer, 4, ((gCurrentActorPointer->unk15F << 0xC) / 360), 0x64, 0, 5, 0x23, 0x14, 0, 0.2f);
        }
    }
    if (a11C->control_state != 6) {
        if (gCurrentActorPointer->x_rotation != 0) {
            gCurrentActorPointer->x_rotation = mathAngleEaseToward(gCurrentActorPointer->x_rotation, 0, 8.0f);
            gCurrentActorPointer->unkEC = mathAngleEaseToward(gCurrentActorPointer->unkEC, 0x2BC, 10.0f);
        }
    }
    renderActor(gCurrentActorPointer, 0);
}

void func_minecart_80027778(void) {
    f32 temp;
    f32 dx;
    AAD_80027778 *aaD;
    f32 dy;
    s16 sp5E;
    s16 sp5C;

    aaD = extra_player_info_pointer->vehicle_actor_pointer->additional_actor_data;
    sp5E = D_global_asm_807F5FD4->unk0[gCurrentActorPointer->unk15F][gCurrentActorPointer->unk168].unk0;
    sp5C = D_global_asm_807F5FD4->unk0[gCurrentActorPointer->unk15F][gCurrentActorPointer->unk168].unk8;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        controllerAnimSetStateIfChanged(gCurrentActorPointer, 0x5FF, 0.0f, 0.0f);
        animSetSpeed(gCurrentActorPointer, 0, 1.0f);
        animSetLoopMode(gCurrentActorPointer, 0, 0);
        animSetLoopLimit(gCurrentActorPointer, 0, -1);
        gCurrentActorPointer->noclip_byte = 0x24;
        if (gCurrentActorPointer->unk11C->unk15F == 1) {
            gCurrentActorPointer->unk15F = *aaD->unk34 & 0xFF3F;
        } else {
            switch (*aaD->unk34 & ~0xC0) {
                case 1:
                case 2:
                    gCurrentActorPointer->unk15F = (gCurrentActorPointer->unk11C->unk15F ^ 1) + 1;
                    break;
                case 3:
                case 4:
                case 5:
                case 6:
                    gCurrentActorPointer->unk15F = (gCurrentActorPointer->unk11C->unk15F % 4) + 3;
                    break;
                case 7:
                case 8:
                    gCurrentActorPointer->unk15F = (gCurrentActorPointer->unk11C->unk15F ^ 1) + 7;
                    break;
            }
        }
        gCurrentActorPointer->unk168 = MAX(0, aaD->unk10 - 2);
        gCurrentActorPointer->unkB8 = 1100.0f;
        gCurrentActorPointer->y_velocity = 400.0f;
        gCurrentActorPointer->object_properties_bitfield |= 0x800000;
        gCurrentActorPointer->unk16A = 0xFF;
        gCurrentActorPointer->unk16B = 0xFF;
        gCurrentActorPointer->unk16C = 0xFF;
        gCurrentActorPointer->y_acceleration = -10.0f;
        gCurrentActorPointer->terminal_velocity = -200.0f;
        gCurrentActorPointer->unkF0 = 0xB4;
        gCurrentActorPointer->unkEC = 0;
    }
    if (((u32)object_timer % 3U) == 0) {
        effectSetDepth(1);
        drawSpriteAtPosition(&D_global_asm_80720120, 1.0f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 10.0f, gCurrentActorPointer->z_position);
    }
    dx = sp5E;
    dy = sp5C;
    gCurrentActorPointer->y_rotation = mathAngleEaseToward(gCurrentActorPointer->y_rotation, mathAngleBetweenPoints2D(dx, dy, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position), 6.0f);
    gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
    actorApplyGravity();
    actorApplyVelocity(gCurrentActorPointer);
    actorUpdateFloorContactAndTilt(gCurrentActorPointer, (2.0 * mathSinF(object_timer * 0x64)) + 10.0);
    //dy and dx loads are flipped
    dy = sp5E - gCurrentActorPointer->x_position;
    dx = sp5C - gCurrentActorPointer->z_position;
    if ((SQ(dy) + SQ(dx)) < SQ(40.0f)) {
        gCurrentActorPointer->unk168++;
    }
    if ((D_global_asm_807FBB85 != 0) || (gCurrentActorPointer->unkF0 -= 1, (gCurrentActorPointer->unkF0 == 0))) {
        if (gCurrentActorPointer->unk11C != NULL) {
            gCurrentActorPointer->unk11C->unk15F -= 1;
        }
        if ((gCurrentActorPointer->unk11C == NULL) || (gCurrentActorPointer->unk11C->unk15F == 0)) {
            if (extra_player_info_pointer->unk1F0 & 0x10000000) {
                extra_player_info_pointer->unk1F0 &= ~0x10000000;
                camSetTargetScaled(extra_player_info_pointer->unk104, extra_player_info_pointer->vehicle_actor_pointer, 4, 0x800, 0x28, 0, 5, 0x19, 0x14, 0, 0.15f);
            }
        }
        tagBarrelSpawnActorSmokePuffs(0, 1);
        deleteActor(gCurrentActorPointer);
    }
    
    dx = (gCurrentActorPointer->x_position - character_change_array->look_at_eye_x);
    dx = SQ(dx);
    dy = (gCurrentActorPointer->y_position - character_change_array->look_at_eye_y);
    dx = SQ(dy) + dx;
    dy = (gCurrentActorPointer->z_position - character_change_array->look_at_eye_z);
    dx = SQ(dy) + dx;
    switch (gCurrentActorPointer->unkEC) {
        case 0:
        case 2:
            if (dx < SQ(80.0f)) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x128, 0xFF, 0x7F, 0);
                gCurrentActorPointer->unkEC++;
            }
            break;
        case 1:
            if (dx > SQ(100.0f)) {
                gCurrentActorPointer->unkEC++;
            }
    }
    renderActor(gCurrentActorPointer, 0);
}

void func_minecart_80027CF4(void) {
    if (gCurrentActorPointer->control_state_progress == 0) {
        if (behaviourIsTargetWithinAngle(10000) != 0 || (((D_global_asm_807FDC94->x_position - gCurrentActorPointer->x_position) * (D_global_asm_807FDC94->x_position - gCurrentActorPointer->x_position))
                + ((D_global_asm_807FDC94->y_position - gCurrentActorPointer->y_position) * (D_global_asm_807FDC94->y_position - gCurrentActorPointer->y_position))
                + ((D_global_asm_807FDC94->z_position - gCurrentActorPointer->z_position) * (D_global_asm_807FDC94->z_position - gCurrentActorPointer->z_position))) < 2500.0f) {
            playActorAnimation(gCurrentActorPointer, 0x280);
        }
    }
}

// TODO: Any cleanup possible?
void func_minecart_80027DA0(AAD_minecart_80027DA0 *arg0) {
    u8 temp_a2;
    AAD_minecart_80027DA0 *temp;
    PlayerAdditionalActorData *PaaD;

    PaaD = D_global_asm_807FDC94->PaaD;
    temp = PaaD->vehicle_actor_pointer->additional_actor_data;
    temp_a2 = temp->unk34[0] - 0x10;
    if (temp_a2 < arg0->unk34[0]) {
        arg0->unk42 = 1;
    } else {
        if (arg0->unk34[0] < temp_a2) {
            arg0->unk42 = 2;
        } else {
            arg0->unk42 = 0;
        }
    }
}

void func_minecart_80027E04(void) {
    u16 temp_v1;
    PlayerAdditionalActorData *PaaD = D_global_asm_807FDC94->PaaD;

    temp_v1 = gCurrentActorPointer->animation_state->unk1C->unk4;
    if (temp_v1 >= 0x47D1 && temp_v1 < 0xB830) {
        D_global_asm_807FDC90->unk26 = MAX(9, D_global_asm_807FDC90->unk26 - 5);
    } else if (!(temp_v1 >= 0x3830 && temp_v1 < 0xC7D1)) {
        D_global_asm_807FDC90->unk26 = MIN(D_global_asm_807FDC9C->unkD, D_global_asm_807FDC90->unk26 + 5);
    } else {
        D_global_asm_807FDC90->unk26 = PaaD->vehicle_actor_pointer->unkB8;
    }
}

void func_minecart_80027EE8(AAD_minecart_80027DA0 *arg0) {
    f32 dx, dy;
    
    dx = (gCurrentActorPointer->x_position - D_global_asm_807FDC94->x_position);
    dx = dx * dx;
    dy = (gCurrentActorPointer->y_position - D_global_asm_807FDC94->y_position);
    dx = dy * dy + dx;
    dy = (gCurrentActorPointer->z_position - D_global_asm_807FDC94->z_position);
    dx = dy * dy + dx;

    dx = sqrtf(dx);
    if (dx < 200.0f) {
        arg0->unk3A++;
        if (arg0->unk3A >= 9) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x1F, 0xFF, 127.0f - (dx - arg0->unk3C), 0);
            arg0->unk3A = ( (randomLcgNext() / 4294967295.0) * 3.0);
        }
    }
    arg0->unk3C = dx;
}

void func_minecart_800280BC(void) {
    A178_minecart_800280BC *sp54;
    Struct807FBB70_unk278 *temp_v1;
    f32 z, y, x;
    u8 *temp_v0_2;

    sp54 = gCurrentActorPointer->unk178;
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        actorAllocBoneRotations(2, 1);
        D_global_asm_807FDC90->unk35 = 6;
    }
    if (D_global_asm_807FBB70.unk15 != 0) {
        playSoundAtActorPosition(gCurrentActorPointer, 0xF6, 0xFF, 0x7F, 0x1E);
        camStartShake(D_global_asm_807F5D10, 0xA, 0x14);
        gCurrentActorPointer->control_state = 0x40;
        tagBarrelSpawnActorSmokePuffs(0, 1);
    }
    switch (gCurrentActorPointer->control_state) {
        case 0:
            if (D_global_asm_807FBB70.unk254 != 0) {
                temp_v1 = D_global_asm_807FBB70.unk278[0];
                temp_v0_2 = malloc(2);
                temp_v0_2[0] = temp_v1->unk2;
                temp_v0_2[1] = 0xFF;
                sp54->unk34 = (s32)temp_v0_2;
                sp54->unk10 = temp_v1->unk4;
                D_global_asm_807FDC90->unk26 = 0x46;
                gCurrentActorPointer->unkB8 = 0.0f;
                gCurrentActorPointer->control_state++;
            } else {
                actorTrackBoneTowardTarget(1);
                func_minecart_80027CF4();
                renderActor(gCurrentActorPointer, 0);
                break;
            }
        case 1:
            actorTrackBoneTowardTarget(1);
            func_minecart_80027CF4();
            func_minecart_80027E04();
            actorSpawnNodeEffectFacingCamera(6, 0xFF);
            actorApproachTargetSpeed(0x200);
            func_minecart_800253C0((AAD_minecart_80027DA0 *)sp54, 0x7FFF, 0x23);
            getBonePosition(gCurrentActorPointer, 5, &x, &y, &z);
            addActorRecolor(gCurrentActorPointer, x, y, z, 0xFF, 0xFF, 0xFF, 0xFF, 0);
            func_minecart_80027EE8((AAD_minecart_80027DA0 *)sp54);
            break;
        case 2:
            gCurrentActorPointer->control_state = 0x40;
            renderActor(gCurrentActorPointer, 0);
            break;
        default:
            renderActor(gCurrentActorPointer, 0);
            break;
    }
}

void func_minecart_8002835C(void) {
    AAD_minecart_80027DA0* sp74;
    Struct807FBB70_unk278* temp_v1;
    f32 z2, y2, x2;
    f32 z1, y1, x1;
    u8* temp_v0_2;
    char pad[12];
    
    sp74 = gCurrentActorPointer->unk178;
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        if ((current_map == MAP_MINECART_MAYHEM_EASY) || (current_map == MAP_MINECART_MAYHEM_NORMAL) || (current_map == MAP_MINECART_MAYHEM_HARD)) {
            actorGetOrSetNodeScale(gCurrentActorPointer, 1, 50.0f);
        }
        effectSetDepth(1);
        effectSetDuration(-1);
        effectCreateAtActorBone(&D_global_asm_8072030C, 0.14f, gCurrentActorPointer, 0xB, 2);
        gCurrentActorPointer->control_state = 0;
    }
    if ((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0)) {
        tagBarrelSpawnActorSmokePuffs(0, 1);
        gCurrentActorPointer->control_state = 0x40;
        camStartShake(D_global_asm_807F5D10, 0xA, 0x14);
    }
    switch (gCurrentActorPointer->control_state) {
        case 0:
            if (D_global_asm_807FBB70.unk254 != 0) {
                temp_v1 = D_global_asm_807FBB70.unk278[0];
                temp_v0_2 = (u8*)malloc(4);
                temp_v0_2[0] = temp_v1->unk2;
                temp_v0_2[1] = 0xFF;
                sp74->unk30 = temp_v0_2;
                sp74->unk34 = temp_v0_2;
                sp74->unk10 = 1;
                D_global_asm_807FDC90->unk26 = temp_v1->unk4;
                gCurrentActorPointer->unkB8 = 0.0f;
                gCurrentActorPointer->control_state++;
                // fallthrough
            } else {
                renderActor(gCurrentActorPointer, 0);
                return;
            }
            case 1:
                if ((current_map == MAP_MINECART_MAYHEM_EASY) || (current_map == MAP_MINECART_MAYHEM_NORMAL) || (current_map == MAP_MINECART_MAYHEM_HARD)) {
                    func_minecart_80027DA0(sp74);
                    func_minecart_80024E78(sp74, &D_minecart_80028BD0, 0, 3);
                    getBonePosition(gCurrentActorPointer, 1, &x1, &y1, &z1);
                    getBonePosition(gCurrentActorPointer, 2, &x2, &y2, &z2);
                }
                actorApproachTargetSpeed(0x200);
                func_minecart_800253C0(sp74, 0x7FFF, 0x23);
                if ((gCurrentActorPointer->control_state == 2) && ((current_map == MAP_MINECART_MAYHEM_EASY) || (current_map == MAP_MINECART_MAYHEM_NORMAL) || (current_map == MAP_MINECART_MAYHEM_HARD))) {
                    gCurrentActorPointer->control_state = 1;
                    sp74->unk34--;
                }
                getBonePosition(gCurrentActorPointer, 5, &x1, &y1, &z1);
                addActorRecolor(gCurrentActorPointer, x1, y1, z1, 255, 255, 255, 255, 0);
                func_minecart_80027EE8(sp74);
                return;

        case 2:
            gCurrentActorPointer->control_state = 0x40;
            renderActor(gCurrentActorPointer, 0);
            return;
        default:
            renderActor(gCurrentActorPointer, 0);
            return;
    }
}

void func_minecart_800286EC(void) {
    A178_800286EC *a178;
    f32 dx;
    f32 z, y, x;
    AAD_800286EC *aaD;
    f32 dz;

    a178 = gCurrentActorPointer->unk178;
    initializeCharacterSpawnerActor();
    aaD = D_global_asm_807FDC94->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->noclip_byte = 0x3C;
        D_global_asm_807FDC90->unk35 = 2;
        effectSetDepth(1);
        effectSetDuration(-1);
        effectCreateAtActorBone(&D_global_asm_8072030C, 0.14f, gCurrentActorPointer, 0xB, 2);
    }
    if (D_global_asm_807FBD70 == 4) {
        playSoundAtActorPosition(gCurrentActorPointer, 0xF6, 0xFF, 0x7F, 0x1E);
        camStartShake(D_global_asm_807F5D10, 0xA, 0x14);
        gCurrentActorPointer->unkB8 = -ABS(gCurrentActorPointer->unkB8 * 1.2);
        setAction(0x34, gCurrentActorPointer, 0);
    }
    volumeTriggerApplyActorState();
    switch (gCurrentActorPointer->control_state) {
        case 0:
            if (D_global_asm_807FBDC4) {
                switch (current_map) {
                    case MAP_FUNGI_MINECART:
                        a178->unk34 = &D_minecart_80028C40;
                        break;
                    case MAP_CASTLE_MINECART:
                        a178->unk34 = &D_minecart_80028C48;
                        break;
                    default:
                        a178->unk34 = &D_minecart_80028C34;
                }
                a178->unk10 = 1;
                gCurrentActorPointer->unkB8 = 0.0f;
                gCurrentActorPointer->control_state++;
                // fallthrough
            } else {
                renderActor(gCurrentActorPointer, 0);
                return;
            }
        case 1:
            if (D_global_asm_807FBDC4) {}
            if ((mathAngleDistance(mathAngleBetweenPoints2D(gPlayerPointer->x_position, gPlayerPointer->z_position, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position), gCurrentActorPointer->y_rotation) >= 0x201) && (dx = gCurrentActorPointer->x_position - gPlayerPointer->x_position, dz = gCurrentActorPointer->z_position - gPlayerPointer->z_position, ((SQ(dx) + SQ(dz)) < SQ(150.0f)))) {
                D_global_asm_807FDC90->unk26 = 0;
            } else {
                D_global_asm_807FDC90->unk26 = MIN(MAX(aaD->unk88->unkB8 * 1.4, 45.0), 90.0);
            }
            actorApproachTargetSpeed(0x200);
            actorSpawnNodeEffectFacingCamera(6, 0xFF);
            func_minecart_800253C0((AAD_minecart_80027DA0 *)a178, 0x7FFF, 0x23);
            getBonePosition(gCurrentActorPointer, 5, &x, &y, &z);
            addActorRecolor(gCurrentActorPointer, x, y, z, 0xFF, 0xFF, 0xFF, 0xFF, 0);
            if ((gPlayerPointer->control_state == 0x70) || (a178->unk10 == 0x90)) {
                gCurrentActorPointer->control_state++;
            }
            return;
        case 2:
            tagBarrelSpawnActorSmokePuffs(0, 1);
            gCurrentActorPointer->control_state = 0x40;
            renderActor(gCurrentActorPointer, 0);
            return;
    }
    renderActor(gCurrentActorPointer, 0);
}
