#include "common.h"

void func_global_asm_8072C918(s32, s16, s32);
extern s16 D_global_asm_80770710[];
extern s16 D_global_asm_80770628[];
extern u8 D_global_asm_807FBB85;
extern u8 D_global_asm_807FBD70;

u8 func_global_asm_806B5A90(s32 arg0, s32 arg1) {
    u8 sp4F;
    s16 sp4C;
    s32 sp48;
    s32 sp44;
    s32 anim;
    s32 sp40;
    f32 radius;
    u8 var_v1_2;
    u8 temp_t3;
    s32 mul;
    
    sp4F = FALSE;
    if (gCurrentActorPointer->unkEE < gCurrentActorPointer->y_rotation) {
        sp4C = gCurrentActorPointer->y_rotation - gCurrentActorPointer->unkEE;
    } else {
        sp4C = gCurrentActorPointer->unkEE - gCurrentActorPointer->y_rotation;
    }
    if ((D_global_asm_807FBD70 == 9) || (D_global_asm_807FBB85 != 0)) {
        switch (gCurrentActorPointer->control_state) {
            default:
                switch (gCurrentActorPointer->unk58) {
                    case ACTOR_KABOOM:
                        if (is_cutscene_active == 1) {
                            if (gCurrentActorPointer->object_properties_bitfield & 4) {
                                gCurrentActorPointer->control_state = 0x38;
                                gCurrentActorPointer->control_state_progress = 0;
                            } else {
                                func_global_asm_8072D99C();
                            }
                        } else {
                            gCurrentActorPointer->control_state = 0x37;
                            gCurrentActorPointer->control_state_progress = 0;
                        }
                        break;

                    case ACTOR_KLOBBER:
                        func_global_asm_806A5C60(gCurrentActorPointer);
                        func_global_asm_8067DCC0();
                        func_global_asm_8072D99C();
                        break;
                }

                break;

            case 0x37:

            case 0x38:
                break;
        }
    }
    if ((sp4C >= 0x1F5) && (sp4C < 0xE0C)) {
        func_global_asm_80685210(0.5f, 0x32, (object_timer & 1) + 2);
        gCurrentActorPointer->unkB8 /= 2;
        if (gCurrentActorPointer->unk6E[0] == (-1)) {
            func_global_asm_80604CBC(gCurrentActorPointer, 0x122, 0U, 0U, 0U, 0xFFU, 1.0f, 0);
        }
    } else if (
        (gCurrentActorPointer->unk6E[0] != (-1)) && (D_global_asm_80770710[D_global_asm_80770628[gCurrentActorPointer->unk6E[0]]] == 0x122)
    ) {
        func_global_asm_80605314(gCurrentActorPointer, 0U);
    }
    switch (gCurrentActorPointer->control_state) {
        case 0x33:
            if (D_global_asm_807FBD70 == 2) {
                gCurrentActorPointer->y_velocity = 150.0f;
                gCurrentActorPointer->unkEE = D_global_asm_807FBD6C->unkEE;
            }
            if (gCurrentActorPointer->control_state_progress) {
                anim = 0;
            } else {
                anim = 2;
            }
            func_global_asm_8072AB74(0x33U, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, anim, 6.0f);
            if (gCurrentActorPointer->unk58 == ACTOR_KLOBBER) {
                func_global_asm_8072C918(arg0, 0x24E, 0x24D);
            }
            break;

        case 0:

        case 4:
            func_global_asm_80605314(gCurrentActorPointer, 0U);
            if (gCurrentActorPointer->control_state_progress == 0) {
                func_global_asm_80665564(gCurrentActorPointer, 6.0f);
                gCurrentActorPointer->control_state_progress = 1;
            }
            if (is_cutscene_active != 1) {
                if (gCurrentActorPointer->unk58 == ACTOR_KLOBBER) {
                    anim = 0x24D;
                } else {
                    anim = 0x24C;
                }
                func_global_asm_8072C918(arg0, 0x24E, anim);
            }
            if (gCurrentActorPointer->control_state == 0x33) {
                sp4F = TRUE;
                gCurrentActorPointer->unkB8 = D_global_asm_807FDC9C->unkD;
                gCurrentActorPointer->unkEE =
                    (gCurrentActorPointer->y_rotation = func_global_asm_80665DE0(
                         D_global_asm_807FDC94->x_position,
                         D_global_asm_807FDC94->z_position,
                         gCurrentActorPointer->x_position,
                         gCurrentActorPointer->z_position
                     ));
            }
            break;

        case 0x38:
            switch (gCurrentActorPointer->control_state_progress) {
                case 1:
                    break;

                case 0:
                    playActorAnimation(gCurrentActorPointer, 0x24B);
                    gCurrentActorPointer->control_state_progress++;
                    break;

                case 2:
                    func_global_asm_8067E278(0U, 1U);
                    func_global_asm_8072D99C();
                    break;
            }

            break;

        case 0x37:
            if (gCurrentActorPointer->control_state_progress >= 2) {
                anim = MAX(0, gCurrentActorPointer->control_state_progress - 0x82);
                var_v1_2 = MIN(0x22, gCurrentActorPointer->control_state_progress * 6);
                temp_t3 = (1.0 - (anim * 0.03125)) * 230.0;
                if (temp_t3) {
                    func_global_asm_8065D254(
                        gCurrentActorPointer,
                        0x3C3,
                        0x40,
                        0x40,
                        (s16)var_v1_2,
                        (s16)var_v1_2,
                        1,
                        0x96,
                        temp_t3,
                        0,
                        1.0f
                    );
                } else {
                    func_global_asm_8072D99C();
                }
                anim = MIN(0x16, gCurrentActorPointer->control_state_progress);
                radius = ((22.0 - anim) / 20.0) * 200.0;
                if (radius > 130.0) {
                    radius = 200.0f;
                }
                createLight(
                    gCurrentActorPointer->x_position,
                    gCurrentActorPointer->y_position,
                    gCurrentActorPointer->z_position,
                    0.0f,
                    0.0f,
                    0.0f,
                    radius,
                    0U,
                    0xFFU,
                    0xFFU,
                    0xFFU
                );
            }
            if (gCurrentActorPointer->control_state_progress < 4) {
                func_global_asm_8072AB74(0x33U, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x20U, 6.0f);
            }
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    playActorAnimation(gCurrentActorPointer, 0x24B);
                    gCurrentActorPointer->control_state_progress++;
                    break;

                case 2:
                    func_global_asm_806A5C60(gCurrentActorPointer);
                    func_global_asm_8067E278(1U, 1U);
                    func_global_asm_8066EA64(gCurrentActorPointer, 3);
                    func_global_asm_8061EF4C(
                        D_global_asm_807F5D10,
                        5U,
                        0x14U,
                        gCurrentActorPointer->x_position,
                        gCurrentActorPointer->y_position,
                        gCurrentActorPointer->z_position,
                        200.0f,
                        400.0f
                    );
                    gCurrentActorPointer->control_state_progress++;
                    break;

                case 4:
                    func_global_asm_80605314(gCurrentActorPointer, 0U);
                    gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
                    func_global_asm_80604CBC(gCurrentActorPointer, 0x136, 0U, 0U, 0U, 0xFFU, 1.0f, 0);
                    func_global_asm_807149FC(5);
                    func_global_asm_807149B8(1U);
                    changeActorColor(0xFFU, 0xFFU, 0xFFU, 1U);
                    func_global_asm_80714998(1U);
                    func_global_asm_80714A08(-0.4f, 0.4f);
                    func_global_asm_8071498C(func_global_asm_8071B8EC);
                    drawSpriteAtPosition(
                        &D_global_asm_80720630,
                        0.3f,
                        gCurrentActorPointer->x_position,
                        gCurrentActorPointer->floor + 7.0f,
                        gCurrentActorPointer->z_position
                    );
                    gCurrentActorPointer->object_properties_bitfield &= ~4;
                    gCurrentActorPointer->control_state_progress++;
                    break;
                case 5:
                    gCurrentActorPointer->unk138 = 0;
                    func_global_asm_8066EA90(gCurrentActorPointer, 3);
                default:
                    gCurrentActorPointer->control_state_progress++;
                    break;
                case 1:
                case 3:
                    break;

            }
            break;
        default:
            func_global_asm_8072B7CC(0x24E);
            break;

    }
    renderActor(gCurrentActorPointer, 0U);
    return sp4F;
}

void func_global_asm_806B63E0(void) {
    initializeCharacterSpawnerActor();
    func_global_asm_806B5A90(10000, 0);
}

void func_global_asm_806B640C(void) {
    Actor178 *temp_s6;
    s16 i;

    temp_s6 = gCurrentActorPointer->unk178;
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        func_global_asm_8066EA90(gCurrentActorPointer, 3);
        temp_s6->unk0 = -SPAWNER_UNKA_S16(D_global_asm_807FDC9C);
    }
    if (is_cutscene_active == 1) {
        for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
            if (D_global_asm_807FBB70.unk258[i] == 3) {
                gCurrentActorPointer->noclip_byte = 0x24;
                playActorAnimation(gCurrentActorPointer, 0x24F);
            }
        }
        func_global_asm_8068A858(&gCurrentActorPointer->unk16A, &gCurrentActorPointer->unk16B, &gCurrentActorPointer->unk16C);
    }
    if ((gCurrentActorPointer->control_state != 0x37) && (gCurrentActorPointer->control_state != 0x38)) {
        if (temp_s6->unk0 > 0) {
            temp_s6->unk0--;
            if (temp_s6->unk0 == 0xA) {
                playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x150, 0xFF, 0x7F, 0x1E, 0x32, 0.3f, 0);
            }
            if (temp_s6->unk0 == 0) {
                D_global_asm_807FBB70.unk200 = 9;
            }
        }
    }
    if (func_global_asm_806B5A90(current_map == MAP_JAPES_MINECART ? 40000 : 10000, temp_s6->unk0) != 0) {
        temp_s6->unk0 = -temp_s6->unk0;
    }
}
