#include "common.h"

// doable, close
// https://decomp.me/scratch/KfxB4
#if 1 // NMDRAFT initializeCharacterSpawnerActor
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_12E800/initializeCharacterSpawnerActor.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void initializeCharacterSpawnerActor(void) {
    Actor *temp_a2_29;
    EnemySpawner *temp_t9_15;
    f32 var_f10_172;
    u16 var_v0_96;
    u32 temp_a0_30;
    u8 temp_t3_166;
    u8 temp_v0_34;
    u8 temp_v0_77;
    void *temp_t7_7;
    void *temp_v1_194;

    temp_t7_7 = gCurrentActorPointer->AAD_as_array[0];
    D_global_asm_807FDC90 = (Struct807FDC90 *) temp_t7_7;
    D_global_asm_807FDC94 = M2C_FIELD(temp_t7_7, Actor **, 4);
    temp_t9_15 = M2C_FIELD(temp_t7_7, EnemySpawner **, 0);
    D_global_asm_807FDC98 = temp_t9_15;
    D_global_asm_807FDC9C = (CharacterSpawner *) temp_t9_15;
    D_global_asm_807FDCA0 = (Struct807FDCA0 *) temp_t9_15->movement_box_pointer;
    M2C_FIELD(temp_t7_7, u16 *, 0x18) = (u16) (M2C_FIELD(temp_t7_7, u16 *, 0x18) + 1);
    temp_a2_29 = gCurrentActorPointer;
    temp_a0_30 = temp_a2_29->object_properties_bitfield;
    if (temp_a0_30 & 0x20000000) {
        temp_v0_34 = temp_a2_29->control_state;
        if ((temp_v0_34 != 0x37) && (temp_v0_34 != 0x36) && (D_global_asm_807FDC90->unk16 != D_global_asm_807FDC94->animation_state->unk0->unk10)) {
            temp_a2_29->object_properties_bitfield = temp_a0_30 & 0xDFFFFFFF;
        }
    }
    if (temp_a2_29->interactable & 2) {
        if (((is_cutscene_active == 1) && (D_global_asm_807FDC98->properties_bitfield & 8)) || ((D_global_asm_807FDC94 != NULL) && (D_global_asm_807FDC94->control_state == 0x42))) {
            temp_v0_77 = temp_a2_29->control_state;
            if (((s32) temp_v0_77 >= 0x23) && ((s32) temp_v0_77 < 0x36)) {
                temp_a2_29->noclip_byte = 1;
                gCurrentActorPointer->control_state = 0x3A;
                gCurrentActorPointer->control_state_progress = 0;
            }
        }
        var_v0_96 = D_global_asm_807FDC98->properties_bitfield;
        if ((D_global_asm_807FBB70.unk1B != 0) && (temp_a2_29->control_state != 0x39)) {
            if (var_v0_96 & 0x800) {
                D_global_asm_807FBB70.unk15 = 1;
                var_v0_96 = D_global_asm_807FDC98->properties_bitfield;
            } else {
                func_global_asm_8067AC38();
                gCurrentActorPointer->unk138 = 0;
                gCurrentActorPointer->object_properties_bitfield &= 0xFFFD7FFF;
                gCurrentActorPointer->noclip_byte = 1;
                gCurrentActorPointer->control_state = 0x39;
                gCurrentActorPointer->control_state_progress = 0;
                playActorAnimation(gCurrentActorPointer, (s32) D_global_asm_807FDC98->unk2A);
                playSoundAtActorPosition(gCurrentActorPointer, 0x16, 0xFFU, 0x7F, 0x14U);
                gCurrentActorPointer->y_velocity = -220.0f;
                var_v0_96 = D_global_asm_807FDC98->properties_bitfield;
            }
        }
        if ((var_v0_96 & 0x4000) && (temp_a2_29->unk6A & 4)) {
            temp_t3_166 = temp_a2_29->unk15E;
            var_f10_172 = (f32) temp_t3_166;
            if ((s32) temp_t3_166 < 0) {
                var_f10_172 += 4294967296.0f;
            }
            if ((temp_a2_29->position.f[1] + var_f10_172) < temp_a2_29->unkAC) {
                D_global_asm_807FBB70.unk15 = 1;
            }
        }
        if ((current_map == MAP_FUNGI) && (D_global_asm_807FDC94->interactable & 1)) {
            temp_v1_194 = D_global_asm_807FDC94->AAD_as_array[0];
            if ((M2C_FIELD(temp_v1_194, s32 *, 0x1F0) ^ M2C_FIELD(temp_v1_194, s32 *, 0x1F8)) & 0x100000) {
                func_global_asm_80605314(temp_a2_29, 0U);
                gCurrentActorPointer->control_state = 0;
                gCurrentActorPointer->control_state_progress = 0;
                D_global_asm_807FBB85 = 1;
            }
        }
    }
    if ((temp_a2_29->unk58 != ACTOR_KABOOM) && (temp_a2_29->control_state == 0x37) && (temp_a2_29->unk138 != 0)) {
        temp_a2_29->unk138 = 0;
    }
    func_global_asm_806663F8();
}
#endif

extern s8 D_global_asm_807FBB85;

/*
void initializeCharacterSpawnerActor(void) {
    D_global_asm_807FDC90 = gCurrentActorPointer->additional_actor_data;
    D_global_asm_807FDC94 = D_global_asm_807FDC90->unk4;
    D_global_asm_807FDC98 = D_global_asm_807FDC90->unk0;
    D_global_asm_807FDC9C = D_global_asm_807FDC98;
    D_global_asm_807FDCA0 = D_global_asm_807FDC90->unk1C_s32;
    D_global_asm_807FDC90->unk18 = D_global_asm_807FDC90->unk18 + 1;
    if (gCurrentActorPointer->object_properties_bitfield & 0x20000000) {
        if ((gCurrentActorPointer->control_state != 0x37) && (gCurrentActorPointer->control_state != 0x36)) {
            if (D_global_asm_807FDC90->unk16 != D_global_asm_807FDC94->animation_state->unk0->unk10) {
                gCurrentActorPointer->object_properties_bitfield &= ~0x20000000;
            }
        }
    }
    if (gCurrentActorPointer->interactable & 2) {
        if (((is_cutscene_active == 1) && (D_global_asm_807FDC98->properties_bitfield & 8)) || ((D_global_asm_807FDC94 != NULL) && (D_global_asm_807FDC94->control_state == 0x42))) {
            if ((gCurrentActorPointer->control_state >= 0x23) && (gCurrentActorPointer->control_state < 0x36)) {
                gCurrentActorPointer->noclip_byte = 1;
                gCurrentActorPointer->control_state = 0x3A;
                gCurrentActorPointer->control_state_progress = 0;
            }
        }
        if ((D_global_asm_807FBB70.unk1B != 0) && (gCurrentActorPointer->control_state != 0x39)) {
            if (D_global_asm_807FDC98->properties_bitfield & 0x800) {
                D_global_asm_807FBB70.unk15 = 1;
            } else {
                func_global_asm_8067AC38();
                gCurrentActorPointer->unk138 = 0;
                gCurrentActorPointer->object_properties_bitfield &= 0xFFFD7FFF;
                gCurrentActorPointer->noclip_byte = 1;
                gCurrentActorPointer->control_state = 0x39;
                gCurrentActorPointer->control_state_progress = 0;
                playActorAnimation(gCurrentActorPointer, D_global_asm_807FDC98->unk2A);
                playSoundAtActorPosition(gCurrentActorPointer, 0x16, 0xFF, 0x7F, 0x14);
                gCurrentActorPointer->y_velocity = -220.0f;
            }
        }
        if ((D_global_asm_807FDC98->properties_bitfield & 0x4000)) {
            if ((gCurrentActorPointer->unk6A & 4)) {
                if ((gCurrentActorPointer->y_position + gCurrentActorPointer->unk15E) < gCurrentActorPointer->unkAC) {
                    D_global_asm_807FBB70.unk15 = 1;
                }
            }
        }
        if ((current_map == MAP_FUNGI) && (D_global_asm_807FDC94->interactable & 1)) {
            if ((D_global_asm_807FDC94->PaaD->unk1F0 ^ D_global_asm_807FDC94->PaaD->unk1F8) & 0x100000) {
                func_global_asm_80605314(gCurrentActorPointer, 0);
                gCurrentActorPointer->control_state = 0;
                gCurrentActorPointer->control_state_progress = 0;
                D_global_asm_807FBB85 = 1;
            }
        }
    }
    if ((gCurrentActorPointer->unk58 != ACTOR_KABOOM)) {
        if ((gCurrentActorPointer->control_state == 0x37) && (gCurrentActorPointer->unk138 != 0)) {
            gCurrentActorPointer->unk138 = 0;
        }
    }
    func_global_asm_806663F8();
}
*/

void func_global_asm_80729E6C(void) {
    gCurrentActorPointer->y_velocity += gCurrentActorPointer->y_acceleration;
    if (gCurrentActorPointer->y_velocity < gCurrentActorPointer->terminal_velocity) {
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->terminal_velocity;
    }
}

typedef struct Scale80729EB0 {
    u8 pad[0x2C];
    f32 scale;
} Scale80729EB0;

void func_global_asm_80729EB0(u8 arg0, f32 x, f32 z, u16 flags) {
    s16 *rotation[1];
    s16 *movement_rotation;
    s16 *target_rotation;
    f32 turn_speed;
    s16 pad;
    s16 delta;
    Actor *actor;
    s32 timer_expired;
    u8 spread;
    f32 animation_speed;

    actor = gCurrentActorPointer;
    rotation[0] = &actor->y_rotation;
    movement_rotation = &actor->unkEE;
    target_rotation = &D_global_asm_807FDC90->unk8;

    switch (arg0) {
    case 0x01:
        timer_expired = D_global_asm_807FDC90->unk22-- == 0;
        if (timer_expired) {
            spread = D_global_asm_807FDC90->unk21;
            *target_rotation = *rotation[0] +
                (((RandClamp((spread * 2)) - spread) * 32768) / 360);
            D_global_asm_807FDC90->unk22 = D_global_asm_807FDC90->unk23;
            D_global_asm_807FDC98->properties_bitfield &= ~0x2000;
            if (gCurrentActorPointer->y_rotation & 1) {
                D_global_asm_807FDC90->unk24 = RandClamp(180);
            }
        }
        break;

    case 0x24:
        *target_rotation = func_global_asm_80665DE0(
            actor->x_position,
            actor->z_position,
            x, z);
        break;

    case 0x02:
    case 0x03:
    case 0x04:
    case 0x15:
    case 0x23:
    case 0x26:
    case 0x33:
    case 0x34:
    case 0x42:
    case 0x45:
    case 0x5B:
        *target_rotation = func_global_asm_80665DE0(
            x, z,
            actor->x_position,
            actor->z_position);
        break;

    case 0x10:
        *target_rotation = func_global_asm_80665DE0(
            actor->x_position,
            actor->z_position,
            x, z);
        break;

    case 0x35:
        if (RandClamp(30) == 0) {
            D_global_asm_807FDC90->unk24 = RandClamp(180);
        }
    case 0x07:
        actor = gCurrentActorPointer;
        *target_rotation = func_global_asm_80665DE0(
            D_global_asm_807FDC90->unkA,
            D_global_asm_807FDC90->unkE,
            actor->x_position,
            actor->z_position);
        break;

    case 0x00:
        *target_rotation = *rotation[0];
        break;
    }

    delta = func_global_asm_806CC10C(*target_rotation, *rotation[0]);
    if (!(flags & 0x100) && arg0 != 0x37) {
        if (flags & 4) {
            turn_speed = D_global_asm_807FDC90->unk1E;
        } else {
            turn_speed = (D_global_asm_807FDC90->unk1A & 0x80)
                ? D_global_asm_807FDC90->unk1E / 2
                : D_global_asm_807FDC90->unk1E /
                    MIN(MAX(gCurrentActorPointer->unkB8 / 30.0,
                            0.1), 2.0);
        }
        *rotation[0] = func_global_asm_806CC190(
            *rotation[0], *target_rotation, turn_speed);
        actor = gCurrentActorPointer;
        if ((actor->unk6A & 1) || (flags & 0x80) ||
            (actor->interactable & 0x40)) {
            *movement_rotation = func_global_asm_806CC190(
                *movement_rotation, *rotation[0],
                D_global_asm_807FDC90->unk1F);
        }
    }
    if (flags & 0x40) {
        actor = gCurrentActorPointer;
        actor->x_rotation =
            ((MIN(MAX(delta, -800), 800) - actor->x_rotation) *
             0.1) + actor->x_rotation;
    }
    if (flags & 4) {
        if (delta != 0) {
            actor = gCurrentActorPointer;
            animation_speed = ABS(delta * ((Scale80729EB0 *)D_global_asm_807FDC98)->scale);
            func_global_asm_80614D00(
                actor, MIN(1.0, animation_speed), 0);
        }
    }
}

void func_global_asm_8072A450(void);

void func_global_asm_8072A450(void) {
    ActorAnimationState *animation_state;
    Struct8075EB80 *temp_v1;
    u8 new_var2;
    u8 new_var;
    u8 new_var3;

    if (gCurrentActorPointer->object_properties_bitfield & 0x1000000) return;
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x4)) return;
    if (D_global_asm_807FDC98->properties_bitfield & 0x100) return;
    new_var = gCurrentActorPointer->shadow_opacity * 0.7;
    animation_state = gCurrentActorPointer->animation_state;
    temp_v1 = &D_global_asm_8075EB80[D_global_asm_807FDC98->alternative_enemy_spawn];
    new_var3 = (animation_state->scale[0] * temp_v1->unk14) * D_global_asm_807FDC98->unk30;
    new_var2 = (animation_state->scale[2] * temp_v1->unk15) * D_global_asm_807FDC98->unk30;
    func_global_asm_8065D254(
        gCurrentActorPointer,
        0x3C8,
        0x40,
        0x40,
        new_var3,
        new_var2,
        1,
        0x12C,
        new_var,
        gCurrentActorPointer->y_rotation,
        1.0f
    );
}

// killEnemy
void func_global_asm_8072A714(void) {
    if ((gCurrentActorPointer->interactable & 2) && (func_global_asm_80666A94() || func_global_asm_80666AA0())) {
        if (func_global_asm_80666AA0()) {
            drawSpriteAtPosition(
                &D_global_asm_80720120,
                gCurrentActorPointer->animation_state->scale_y * 6.66666666999999968368229019688,
                gCurrentActorPointer->x_position,
                gCurrentActorPointer->y_position,
                gCurrentActorPointer->z_position
            );
        }
        gCurrentActorPointer->control_state = 0x40;
        enemies_killed++;
    }
}

void func_global_asm_8072A7DC(void) {
    if ((D_global_asm_807FDC90->unk1A & 0x40) == 0) {
        if ((gCurrentActorPointer->x_position == gCurrentActorPointer->unk88) && (gCurrentActorPointer->z_position == gCurrentActorPointer->unk90)) {
            D_global_asm_807FDC90->unk38++;
            if (D_global_asm_807FDC90->unk38 >= 0x1F) {
                D_global_asm_807FDC90->unk1A |= 0x40;
            }
        } else {
            D_global_asm_807FDC90->unk38 = 0;
        }
    }
}

void func_global_asm_8072A86C(s16 arg0, f32 arg1, f32 arg2, f32 arg3, u16 arg4) {
    s16 new_var;
    new_var = arg0;
    gCurrentActorPointer->y_velocity = func_global_asm_80612794(gCurrentActorPointer->unkF0) * (-arg3);
    func_global_asm_8072AB74(new_var, arg1, arg2, (arg4 & 0xFFFFu) | 0x1080, gCurrentActorPointer->unk15E * 0.5);
}

void func_global_asm_8072A920(s16 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4, u8 arg5, f32 arg6, f32 arg7, u16 arg8) {
    gCurrentActorPointer->z_rotation = func_global_asm_806CC190(gCurrentActorPointer->z_rotation, (func_global_asm_80665E94(arg2, arg3, arg4, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, arg5) * 2048.0) / MATH_PI_D, arg6);
    gCurrentActorPointer->unkF0 = func_global_asm_806CC190(gCurrentActorPointer->unkF0, (func_global_asm_80665E94(arg2, arg1 + arg3, arg4, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, arg5) * 2048.0) / MATH_PI_D, arg6);
    func_global_asm_8072A86C(arg0, arg2, arg4, arg7, arg8);
}

void func_global_asm_8072AA80(void) {
    s16 phi_a0;
    s32 new_var;
    s32 new_var2;

    if (D_global_asm_807FDC9C->unkA_s16) {
        phi_a0 = (D_global_asm_807FDC9C->unk6 + gCurrentActorPointer->unk15E) + D_global_asm_807FDC9C->unkA_s16;
    } else {
        phi_a0 = ((s16) gCurrentActorPointer->unkAC) - gCurrentActorPointer->unk15E;
    }
    new_var = RandClamp(32767);
    new_var2 = D_global_asm_807FDC9C->unk6 + gCurrentActorPointer->unk15E;
    D_global_asm_807FDC90->unkC = (new_var % ((phi_a0 - new_var2) + 1)) + new_var2;
}

void func_global_asm_80729EB0(u8, f32, f32, u16);
s32 func_global_asm_80725BA4(s16, s16, Struct807FDCA0*);

s32 func_global_asm_807264B0(Actor *arg0, f32 arg1, f32 arg2, void *arg3, s16 *arg4);

u8 func_global_asm_8072AB74(u8 arg0, f32 x, f32 z, u16 arg3, f32 arg4) {
    f32 dx;
    s16 sp52;
    s16 *sp4C;
    f32 temp_f12;
    f32 dz;
    u8 ret;

    temp_f12 = gCurrentActorPointer->animation_state->scale_y / 0.15;
    ret = FALSE;
    sp4C = &D_global_asm_807FDC90->unk8;
    D_global_asm_807FDC90->unk1C = D_global_asm_807FDC90->unk1A;
    D_global_asm_807FDC90->unk1A &= 0xBD7F;
    dx = gCurrentActorPointer->x_position - x;
    dz = gCurrentActorPointer->z_position - z;
    if ((SQ(dx) + SQ(dz)) < (SQ(40.0f) * temp_f12)) {
        D_global_asm_807FDC90->unk1A |= 0x80;
        if (func_global_asm_806CC14C(*sp4C, gCurrentActorPointer->y_rotation) >= 0x191) {
            gCurrentActorPointer->unkB8 *= D_global_asm_807FDC98->animation_speed;
        }
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    if ((gCurrentActorPointer->unkB8 != 0.0f) || (arg3 & 4)) {
        func_global_asm_80729EB0(arg0, x, z, arg3);
    }
    if (!(arg3 & 0x1001)) {
        func_global_asm_80729E6C();
    }
    if (!(D_global_asm_807FDC98->properties_bitfield & 0x200)) {
        func_global_asm_80666280(2);
    }
    if ((D_global_asm_807FDCA0->unk19 == 1) && ((arg0 != 0x37) || (!(D_global_asm_807FDC98->properties_bitfield & 0x10)))) {
        func_global_asm_80666280(1);
    }

    if (arg3 & 0x4000) {
        gCurrentActorPointer->unkFC = 0;
    }
    if ((arg0 != 0x37) && (!(D_global_asm_807FDC90->unk1A & 2))) {
        func_global_asm_80665160(gCurrentActorPointer, gCurrentActorPointer->unkEE, gCurrentActorPointer->y_rotation);
    }
    if (arg3 & 2) {
        if (!(arg3 & 1)) {
            func_global_asm_806653C0(gCurrentActorPointer, 0.0f, gCurrentActorPointer->y_velocity);
        }
        func_global_asm_80665564(gCurrentActorPointer, arg4);
        if (!(arg3 & 0x2000)) {
            func_global_asm_8072A714();
        }
        if (!(arg3 & 0x10)) {
            func_global_asm_8072A450();
        }
        return FALSE;
    }
    if (!(arg3 & 0x20)) {
        func_global_asm_8072B438(arg3);
    }
    if (arg3 & 0x800) {
        func_global_asm_806653C0(gCurrentActorPointer, 0.0f, gCurrentActorPointer->y_velocity);
    } else if (arg3 & 1) {
        func_global_asm_806653C0(gCurrentActorPointer, gCurrentActorPointer->unkB8, 0.0f);
    } else {
        func_global_asm_806651FC(gCurrentActorPointer);
    }
    if (!(arg3 & 8)) {
        func_global_asm_80665564(gCurrentActorPointer, arg4);
    } else if ((D_global_asm_807FDCA0->unk19 != 1) && (arg3 & 0x10)) {
        func_global_asm_8066635C(gCurrentActorPointer, gCurrentActorPointer->x_position, gCurrentActorPointer->unk8C, gCurrentActorPointer->z_position, &gCurrentActorPointer->floor);
    }
    if (!(arg3 & 0x2000)) {
        func_global_asm_8072A714();
    }
    if (!(arg3 & 0x10)) {
        func_global_asm_8072A450();
    }
    gCurrentActorPointer->unkFC = 0;
    gCurrentActorPointer->unkFD = 0;
    if ((D_global_asm_807FDC98->properties_bitfield & 0x20) || (gCurrentActorPointer->interactable & 0x40)) {
        return FALSE;
    }
    if ((arg0 == 0x37) && (D_global_asm_807FDC98->properties_bitfield & 0x10)) {
        if (func_global_asm_80725BA4(gCurrentActorPointer->x_position, gCurrentActorPointer->z_position, D_global_asm_807FDCA0) == 0) {
            gCurrentActorPointer->unkB8 = ((gCurrentActorPointer->unkB8 >= 0.0f) ? (1) : (-1)) * 0x1E;
        } else {
            D_global_asm_807FDC90->unk1A |= 0x4000;
        }
        return FALSE;
    }
    if (func_global_asm_80725BA4(gCurrentActorPointer->x_position, gCurrentActorPointer->z_position, D_global_asm_807FDCA0) != 0) {
        D_global_asm_807FDC90->unk1A |= 0x4000;
        if (func_global_asm_807264B0(gCurrentActorPointer, gCurrentActorPointer->unk88, gCurrentActorPointer->unk90, D_global_asm_807FDCA0, &sp52) == 0) {

            if (func_global_asm_80725BA4(((func_global_asm_80612794(gCurrentActorPointer->unkEE)) * gCurrentActorPointer->unkB8) + gCurrentActorPointer->x_position, (func_global_asm_80612790(gCurrentActorPointer->unkEE) * gCurrentActorPointer->unkB8) + gCurrentActorPointer->z_position, D_global_asm_807FDCA0) == 0) {
                if ((D_global_asm_807FDC90->unk22--) == 0) {
                    *sp4C += 0x800;
                    *sp4C &= 0xFFF;
                    D_global_asm_807FDC90->unk22 = D_global_asm_807FDC90->unk23 * 4;
                }
            }
        } else if ((arg0 == 0x37) || (arg0 == 0)) {
            gCurrentActorPointer->unkB8 = 0.0f;
            gCurrentActorPointer->x_position = D_global_asm_807FDC90->unk10;
            gCurrentActorPointer->z_position = D_global_asm_807FDC90->unk14;
            return FALSE;
        }
        D_global_asm_807FDC90->unk10 = gCurrentActorPointer->x_position;
        D_global_asm_807FDC90->unk14 = gCurrentActorPointer->z_position;
    } else {
        ret = TRUE;
        D_global_asm_807FDC90->unk1A |= 0x200;
        gCurrentActorPointer->x_position = D_global_asm_807FDC90->unk10;
        gCurrentActorPointer->z_position = D_global_asm_807FDC90->unk14;
        if ((D_global_asm_807FDC90->unk22--) == 0) {
            *sp4C += 0x800;
            *sp4C &= 0xFFF;
            D_global_asm_807FDC90->unk22 = D_global_asm_807FDC90->unk23 * 6;
        }
    }
    return ret;
}

void func_global_asm_8072B324(Actor *arg0, s32 arg1) {
    PlayerAdditionalActorData *PaaD = arg0->PaaD;
    PaaD->unk26 = arg1;
}

void func_global_asm_8072B330(u16 arg0) {
    f32 phi_f2 = MIN(3.0, gCurrentActorPointer->unkB8 * D_global_asm_807FDC98->unk38);

    if (gCurrentActorPointer->unk6A & 4) {
        phi_f2 *= 0.5;
    }
    if (!(D_global_asm_807FDC98->unk3C < phi_f2)) {
        phi_f2 = D_global_asm_807FDC98->unk3C;
    }
    if ((!(arg0 & 0x400) || !(phi_f2 < 1.0)) && !(arg0 & 0x200) && (phi_f2 != gCurrentActorPointer->animation_state->unk48)) {
        func_global_asm_80614D00(gCurrentActorPointer, phi_f2, 0);
    }
}

void func_global_asm_8072B438(u16 arg0) {
    s32 temp_v1;
    f32 var_f12;

    temp_v1 = D_global_asm_807FDC90->unk26;
    if ((gCurrentActorPointer->unkB8 < -60.0f) && (gCurrentActorPointer->unk6A & 1) && ((object_timer % 5U) == 0)) {
        func_global_asm_8072DAA4();
    }
    if (gCurrentActorPointer->unkB8 != temp_v1) {
        if (gCurrentActorPointer->unkB8 < temp_v1) {
            gCurrentActorPointer->unkB8 = MIN(temp_v1, (gCurrentActorPointer->unkB8 + D_global_asm_807FDC90->unk35));
        } else if (temp_v1 < gCurrentActorPointer->unkB8) {
            gCurrentActorPointer->unkB8 = MAX(temp_v1, (gCurrentActorPointer->unkB8 - D_global_asm_807FDC90->unk35));
        }
    }
    func_global_asm_8072B330(arg0);
}

void func_global_asm_8072B59C(u8 arg0, s16 arg1, s32 arg2) {
    gCurrentActorPointer->control_state = arg0;
    gCurrentActorPointer->control_state_progress = 0;
    if (arg2 != gCurrentActorPointer->animation_state->unk64) {
        playActorAnimation(gCurrentActorPointer, arg2);
    }
    func_global_asm_8072B324(gCurrentActorPointer, arg1);
}

void func_global_asm_8072B608(void) {
    f32 var_f2;

    func_global_asm_80612794(((object_timer % 4095U) * 4) % 4095);
    func_global_asm_80612790(((object_timer % 4095U) * 4) % 4095);
    if (((object_timer * 4) % 150U) >= 76) {
        var_f2 = ((object_timer * 4) % 150U) - 75 + 100.0f;
    } else {
        f32 temp = 100.0f;
        var_f2 = (50.0 + temp) - ((object_timer * 4) % 150U);
    }
    createLight(
        gCurrentActorPointer->x_position,
        gCurrentActorPointer->y_position + 10.0f,
        gCurrentActorPointer->z_position,
        0.0f,
        0.0f,
        0.0f,
        var_f2,
        0,
        0xFF,
        0xFF,
        0xFF
    );
}

void func_global_asm_8072B79C(s16 arg0, s16 arg1, s16 arg2) {
    D_global_asm_807FDC98->unk26 = arg0;
    D_global_asm_807FDC98->unk28 = arg1;
    D_global_asm_807FDC98->unk2A = arg2;
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_8072B7CC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_12E800/func_global_asm_8072B7CC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
typedef struct Struct807FDC90 {
    /* 0x00 */ Struct807FDC90 *unk0;
    /* 0x04 */ Actor *unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ s32 unk1C_s32;
    /* 0x1C */ u16 unk1C;                           /* overlap */
    /* 0x1E */ u8 unk1E;                            /* overlap */
    /* 0x1F */ u8 unk1F;                            /* overlap */
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ u8 unk22;
    /* 0x23 */ u8 unk23;
    /* 0x24 */ u8 unk24;
    /* 0x25 */ u8 unk25;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ u8 unk34;
    /* 0x35 */ u8 unk35;
    /* 0x36 */ u8 unk36;
    /* 0x37 */ u8 unk37;
    /* 0x38 */ u8 unk38;
    /* 0x39 */ u8 unk39;                            /* inferred */
    /* 0x3A */ char pad3A[2];                       /* maybe part of unk39[3]? */
} Struct807FDC90;                                   /* size = 0x3C */

s16 func_global_asm_80604D70(Actor *, M2C_UNK, M2C_UNK, M2C_UNK, s32, f32, s32); /* extern */
M2C_UNK func_global_asm_807238D4(u8, f32 *, f32 *, f32 *); /* extern */
s32 func_global_asm_80725ED4(M2C_UNK, Actor *, Struct807FDCA0 *, s16 *, s16 *, s16 *); /* extern */

void func_global_asm_8072B7CC(s32 arg0) {
    f32 sp3C;
    Actor *temp_s0_83;
    Actor *temp_s0_947;
    ActorAnimationState *temp_v1_449;
    ActorAnimationState *temp_v1_460;
    ActorAnimationState *temp_v1_467;
    f32 temp_f0_257;
    f32 temp_f0_371;
    f32 temp_f0_932;
    f32 temp_f12_376;
    f32 temp_f14_262;
    f32 temp_f2_260;
    f32 temp_f2_373;
    f32 var_f6_923;
    f64 var_f10_168;
    s16 temp_v0_584;
    s16 temp_v0_933;
    s32 temp_s0_854;
    s32 var_v0_648;
    u8 temp_a0_910;
    u8 temp_t6_917;
    u8 temp_t9_164;
    u8 temp_v0_139;
    u8 temp_v0_287;
    u8 temp_v0_430;
    u8 temp_v0_560;
    u8 temp_v0_737;
    u8 temp_v0_775;
    u8 temp_v0_85;
    u8 var_v0_671;

    func_global_asm_8067ACB4(gCurrentActorPointer);
    temp_s0_83 = gCurrentActorPointer;
    temp_v0_85 = temp_s0_83->control_state;
    switch ((s32) temp_v0_85) {                     /* switch 1; irregular */
    case 0x9:                                       /* switch 1 */
        D_global_asm_807FDC98->properties_bitfield |= 0x2040;
        D_global_asm_807FDC98->properties_bitfield &= 0xFFF7;
        D_global_asm_807FDC90->unk22 = 0x64;
        gCurrentActorPointer->control_state = 1;
        gCurrentActorPointer->control_state_progress = 0;
        gCurrentActorPointer->unkB8 = (f32) (((s32) (rand() >> 0xF) % 50) + 0x3C);
        return;
    case 0x8:                                       /* switch 1 */
        temp_v0_139 = temp_s0_83->control_state_progress;
        switch (temp_v0_139) {                      /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            gCurrentActorPointer->unk15F = func_global_asm_80723020(temp_s0_83, (s32) D_global_asm_807FDC9C->unk2, 0, 0.0f, 0.0f, 0.0f, 0U);
            temp_t9_164 = D_global_asm_807FDC9C->unkC;
            var_f10_168 = (f64) temp_t9_164;
            if ((s32) temp_t9_164 < 0) {
                var_f10_168 += 4294967296.0;
            }
            func_global_asm_80723284((s32) gCurrentActorPointer->unk15F, (u32) (var_f10_168 * 0.1) & 0xFF);
            func_global_asm_807232B8((s32) gCurrentActorPointer->unk15F, 1U);
            func_global_asm_80723320((s32) gCurrentActorPointer->unk15F, -1);
            func_global_asm_8072334C((s32) gCurrentActorPointer->unk15F, 1U);
            gCurrentActorPointer->control_state_progress += 1;
            /* fallthrough */
        case 1:                                     /* switch 2 */
            func_global_asm_80723484((s32) temp_s0_83->unk15F, M2C_ERROR(/* Read from unset register $a1 */));
            func_global_asm_807238D4(gCurrentActorPointer->unk15F, gCurrentActorPointer->position.f, &gCurrentActorPointer->position.f[1], &gCurrentActorPointer->position.f[2]);
            if (D_global_asm_807FDC98->unk38 != 0.0f) {
                temp_f0_257 = gCurrentActorPointer->position.f[0] - gCurrentActorPointer->unk88;
                temp_f2_260 = gCurrentActorPointer->position.f[1] - gCurrentActorPointer->unk8C;
                temp_f14_262 = gCurrentActorPointer->position.f[2] - gCurrentActorPointer->unk90;
                gCurrentActorPointer->unkB8 = sqrtf((temp_f0_257 * temp_f0_257) + (temp_f2_260 * temp_f2_260) + (temp_f14_262 * temp_f14_262)) * 40.0f;
                func_global_asm_8072B330(0U);
                func_global_asm_8072E320(6.0f);
                return;
            }
            func_global_asm_8072E320(0.0f);
            return;
        }
        break;
    case 0x1C:                                      /* switch 1 */
        temp_v0_287 = temp_s0_83->control_state_progress;
        switch (temp_v0_287) {                      /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            if (func_global_asm_80725ED4(2, temp_s0_83, D_global_asm_807FDCA0, &D_global_asm_807FDC90->unkA, &D_global_asm_807FDC90->unkC, &D_global_asm_807FDC90->unkE) == 0) {
                gCurrentActorPointer->control_state = D_global_asm_807FDC9C->unk10;
                gCurrentActorPointer->control_state_progress = 0;
                return;
            }
            gCurrentActorPointer->control_state_progress = 1;
        case 1:                                     /* switch 3 */
            func_global_asm_8072A920(2, 0, (f32) D_global_asm_807FDC90->unkA, (f32) D_global_asm_807FDC90->unkC, (f32) D_global_asm_807FDC90->unkE, 0x1EU, 3.3f, 100.0f, 0x2240U);
            temp_f0_371 = gCurrentActorPointer->position.f[2] - (f32) D_global_asm_807FDC90->unkE;
            temp_f2_373 = gCurrentActorPointer->position.f[0] - (f32) D_global_asm_807FDC90->unkA;
            temp_f12_376 = gCurrentActorPointer->position.f[1] - (f32) D_global_asm_807FDC90->unkC;
            if (((temp_f0_371 * temp_f0_371) + ((temp_f2_373 * temp_f2_373) + (temp_f12_376 * temp_f12_376))) < 225.0f) {
                playActorAnimation(gCurrentActorPointer, (s32) (s16) D_global_asm_807FDC98->unk26);
                gCurrentActorPointer->control_state_progress = 2;
                return;
            }
            return;
        case 2:                                     /* switch 3 */
            if (((s32) (rand() >> 0xF) % 1000) >= 0x3E4) {
                playActorAnimation(gCurrentActorPointer, (s32) D_global_asm_807FDC98->unk2A);
                gCurrentActorPointer->control_state_progress = 3;
                return;
            }
            break;
        case 4:                                     /* switch 3 */
            func_global_asm_8072DE44((s32) (s16) D_global_asm_807FDC98->unk28);
            return;
        }
        break;
    case 0x39:                                      /* switch 1 */
        func_global_asm_80614D00(temp_s0_83, 0.0f, 0.0f);
        temp_v0_430 = gCurrentActorPointer->control_state_progress;
        switch (temp_v0_430) {                      /* switch 4; irregular */
        case 0:                                     /* switch 4 */
            func_global_asm_8072AB74(0U, 0.0f, 0.0f, 0x202U, 0.0f);
            temp_v1_449 = gCurrentActorPointer->animation_state;
            temp_v1_449->scale[1] = (f32) ((f64) temp_v1_449->scale[1] * 0.7);
            temp_v1_460 = gCurrentActorPointer->animation_state;
            temp_v1_460->scale[0] = (f32) ((f64) temp_v1_460->scale[0] * 1.07);
            temp_v1_467 = gCurrentActorPointer->animation_state;
            temp_v1_467->scale[2] = (f32) ((f64) temp_v1_467->scale[2] * 1.07);
            if ((f64) gCurrentActorPointer->animation_state->scale[1] < 0.01) {
                gCurrentActorPointer->control_state_progress = 1;
                return;
            }
            break;
        case 1:                                     /* switch 4 */
            func_global_asm_8072DC7C(0xAU);
            return;
        case 2:                                     /* switch 4 */
            gCurrentActorPointer->control_state = 0x40;
            enemies_killed += 1;
            return;
        }
        break;
    case 0x0:                                       /* switch 1 */
        func_global_asm_8072AB74(0U, 0.0f, 0.0f, 0x202U, 0.0f);
        if (gCurrentActorPointer->control_state_progress == 0) {
            func_global_asm_8072B324(gCurrentActorPointer, 0);
            playActorAnimation(gCurrentActorPointer, (s32) (s16) D_global_asm_807FDC98->unk26);
            gCurrentActorPointer->control_state_progress = 1;
        }
        func_global_asm_80724E48(0U);
        return;
    case 0x19:                                      /* switch 1 */
        func_global_asm_8072AB74(0U, 0.0f, 0.0f, 0x202U, 0.0f);
        if (((s16) D_global_asm_807FDC90->unk2C % 15) == 0) {
            D_global_asm_807FDC90->unk24 = (u8) ((s32) (rand() >> 0xF) % 180);
        }
        func_global_asm_80724E48(2U);
        temp_v0_560 = gCurrentActorPointer->control_state_progress;
        switch (temp_v0_560) {                      /* switch 5; irregular */
        case 0:                                     /* switch 5 */
            func_global_asm_8072B324(gCurrentActorPointer, 0);
            playActorAnimation(gCurrentActorPointer, (s32) (s16) D_global_asm_807FDC98->unk26);
            gCurrentActorPointer->control_state_progress = 1;
            return;
        case 1:                                     /* switch 5 */
            temp_v0_584 = D_global_asm_807FDC90->unk2C;
            if (temp_v0_584 != 0) {
                D_global_asm_807FDC90->unk2C = temp_v0_584 - 1;
                return;
            }
            func_global_asm_8072DE44((s32) (s16) D_global_asm_807FDC98->unk28);
            return;
        }
        break;
    case 0x17:                                      /* switch 1 */
        if ((temp_s0_83->unk6A & 1) || (temp_s0_83->unkFC != 0)) {
            func_global_asm_8072B324(temp_s0_83, (s32) D_global_asm_807FDC9C->unkD);
            gCurrentActorPointer->unkB8 = (f32) D_global_asm_807FDC90->unk26;
            D_global_asm_807FDC90->unk1A &= 0xFFFD;
            gCurrentActorPointer->control_state = 0x23;
            gCurrentActorPointer->control_state_progress = 0;
            playActorAnimation(gCurrentActorPointer, (s32) D_global_asm_807FDC98->unk2A);
            return;
        }
        var_v0_648 = 0x20;
        temp_s0_83->y_rotation = (s16) (s32) ((f32) temp_s0_83->y_rotation + (temp_s0_83->unkB8 * 2.0f));
        if (D_global_asm_807FDC90->unk1A & 2) {
            var_v0_648 = 0x1020;
        }
        func_global_asm_8072AB74(0x17U, 0.0f, 0.0f, var_v0_648 & 0xFFFF, 0.0f);
        return;
    case 0x3A:                                      /* switch 1 */
        var_v0_671 = temp_s0_83->control_state_progress;
        if (var_v0_671 == 0) {
            if ((u8) D_global_asm_807FBB85 == 0) {
                func_global_asm_80614D00(temp_s0_83, 0.0f, 8.0f);
                func_global_asm_8072B324(gCurrentActorPointer, 0);
                var_v0_671 = gCurrentActorPointer->control_state_progress;
            }
            temp_s0_83->control_state_progress = var_v0_671 + 1;
            return;
        }
        if ((is_cutscene_active == 0) && (D_global_asm_807FDC94->control_state != 0x42)) {
            temp_s0_83->unk132 = 1;
            gCurrentActorPointer->noclip_byte = 0x24;
            gCurrentActorPointer->control_state = D_global_asm_807FDC9C->unk10;
            gCurrentActorPointer->control_state_progress = 0;
            playActorAnimation(gCurrentActorPointer, (s32) (s16) D_global_asm_807FDC98->unk28);
            func_global_asm_80614D00(gCurrentActorPointer, 1.0f, 0.0f);
            func_global_asm_8072B324(gCurrentActorPointer, (s32) D_global_asm_807FDC9C->unkC);
            return;
        }
        break;
    case 0x16:                                      /* switch 1 */
        temp_v0_737 = temp_s0_83->control_state_progress;
        if (temp_v0_737 == 0) {
            temp_s0_83->control_state_progress = temp_v0_737 + 1;
            return;
        }
        temp_s0_83->y_rotation += 0x64;
        if (object_timer & 1) {
            gCurrentActorPointer->position.f[1] += 1.0f;
        }
        if (gPlayerPointer->control_state != 0x67) {
            func_global_asm_80679290(gCurrentActorPointer, 0, 8, 0U, 0, 0, 1);
            return;
        }
        break;
    case 0x36:                                      /* switch 1 */
        temp_v0_775 = temp_s0_83->control_state_progress;
        switch (temp_v0_775) {                      /* switch 6; irregular */
        case 0:                                     /* switch 6 */
            temp_s0_83->object_properties_bitfield &= 0xFFFD7FFF;
            gCurrentActorPointer->unk138 &= 0xFFFF7FFF;
            gCurrentActorPointer->shadow_opacity = 0;
            D_global_asm_807FDC90->unk39 = 0x5A;
            D_global_asm_807FDC90->unk2E = (s16) (s32) (gCurrentActorPointer->animation_state->scale[1] * (f32) gCurrentActorPointer->ledge_info_pointer->unkC);
            gCurrentActorPointer->position.f[1] -= (f32) D_global_asm_807FDC90->unk2E;
            gCurrentActorPointer->unk72 = 0;
            gCurrentActorPointer->control_state_progress += 1;
            return;
        case 1:                                     /* switch 6 */
            func_global_asm_8071498C(func_global_asm_80717D4C);
            func_global_asm_807149B8(1U);
            func_global_asm_80714950(-0x28 - ((s32) ((s32) (rand() >> 0xF) % 10000) % 120));
            temp_s0_854 = rand();
            drawSpriteAtPosition(&D_global_asm_8071FC58, 0.5f, (f32) ((((s32) (temp_s0_854 >> 0xF) % 20) + D_global_asm_807FDC9C->unk4) - 0xA), (f32) D_global_asm_807FDC9C->unk6, (f32) ((((s32) (rand() >> 0xF) % 20) + D_global_asm_807FDC9C->unk8) - 0xA));
            temp_a0_910 = D_global_asm_807FDC90->unk39;
            if (temp_a0_910 != 0) {
                D_global_asm_807FDC90->unk39 = temp_a0_910 - 1;
                temp_t6_917 = D_global_asm_807FDC90->unk39;
                var_f6_923 = (f32) temp_t6_917;
                if ((s32) temp_t6_917 < 0) {
                    var_f6_923 += 4294967296.0f;
                }
                temp_f0_932 = var_f6_923 / 90.0f;
                temp_v0_933 = D_global_asm_807FDC9C->unk6;
                gCurrentActorPointer->position.f[1] = (f32) temp_v0_933 + ((f32) ((temp_v0_933 - D_global_asm_807FDC90->unk2E) - temp_v0_933) * temp_f0_932);
                temp_s0_947 = gCurrentActorPointer;
                if (temp_s0_947->unk6E[0] == -1) {
                    sp3C = temp_f0_932;
                    gCurrentActorPointer->unk6E[0] = func_global_asm_80604D70(temp_s0_947, 0x131, 0, 0, 0xFF, 1.0f, 0);
                }
                temp_s0_947->unk74 = (f32) D_global_asm_807FDC9C->unk6 - temp_s0_947->position.f[1];
                gCurrentActorPointer->unk72 = (s16) gCurrentActorPointer->unk72 + 1;
                gCurrentActorPointer->y_rotation = (s16) (s32) ((f32) gCurrentActorPointer->y_rotation + (((f32) D_global_asm_807FDC9C->unk6 - gCurrentActorPointer->position.f[1]) * 60.0f));
                gCurrentActorPointer->shadow_opacity = (s16) (s32) ((-255.0f * temp_f0_932) + 255.0f);
                return;
            }
            func_global_asm_80605314(gCurrentActorPointer, 0U);
            gCurrentActorPointer->control_state = D_global_asm_807FDC9C->unk10;
            gCurrentActorPointer->control_state_progress = 0;
            gCurrentActorPointer->object_properties_bitfield |= 0x28000;
            gCurrentActorPointer->unk138 |= 0x8000;
            gCurrentActorPointer->shadow_opacity = 0xFF;
            gCurrentActorPointer->position.f[1] = (f32) D_global_asm_807FDC9C->unk6;
            return;
        }
        break;
    case 0x3D:                                      /* switch 1 */
        func_global_asm_8072B59C(0x3FU, 0, arg0);
        return;
    case 0x3E:                                      /* switch 1 */
        func_global_asm_8072B59C(1U, (s16) D_global_asm_807FDC9C->unkC, arg0);
        return;
    case 0x3F:                                      /* switch 1 */
        func_global_asm_80724E48(0U);
        break;
    }
}
#endif

u8 func_global_asm_8072C670(u8 arg0, s8 *arg1) {
    u8 temp_v0;
    u8 temp_v1;
    u8 var_v1;
    PlayerAdditionalActorData *PaaD;

    PaaD = D_global_asm_807FDC94->additional_actor_data;
    *arg1 = 1;
    if (gCurrentActorPointer->interactable & 2) {
        if (gCurrentActorPointer->control_state != 0x15) {
            if (D_global_asm_807FDC94->unk58 == ACTOR_CHUNKY) {
                if (character_change_array->unk2C0 == 2) {
                    if (cc_number_of_players == 1U) goto step0;
                }
            }
            if (D_global_asm_807FDC94->interactable & 1) {
                if (PaaD->unk1F0 & 0x10) {
step0:
                    var_v1 = 7;
                    goto end;
                }
            }
        }
        if (D_global_asm_807FDC90->unk37 == 7) {
            if (arg0) {
                if (!(D_global_asm_807FDC90->unk1A & 0x200)) {
                    if (D_global_asm_807FDC90->unk20 == 0) {
                        D_global_asm_807FDC90->unk20 = 0x10;
                        if (func_global_asm_80725ED4(0x81, gCurrentActorPointer, D_global_asm_807FDCA0, &D_global_asm_807FDC90->unkA, &D_global_asm_807FDC90->unkC, &D_global_asm_807FDC90->unkE) == 0) {
                            var_v1 = 0x10;
                        } else {
                            var_v1 = 7;
                        }
                        goto end;
                    }
                }
            }
        }
        if (D_global_asm_807FDC90->unk20 != 0) {
            D_global_asm_807FDC90->unk20--;
        }
        if (D_global_asm_807FDC94->interactable & 1) {
            if (PaaD->unkD4 != 0) {
                var_v1 = 1;
                if (!(D_global_asm_807FBB64 & 0x100000)) {
                    *arg1 = 0;
                    goto end;
                }
            }
        }
        if (D_global_asm_807FDC90->unk1A & 0x400) {
            var_v1 = D_global_asm_807FDC90->unk37;
        } else {
            if (D_global_asm_807FDC9C->unk10 == 7) {
                var_v1 = 1;
            } else {
                var_v1 = D_global_asm_807FDC9C->unk10;
            }
        }
    } else {
        var_v1 = D_global_asm_807FDC9C->unk10;
    }
    end:
    if (var_v1 == 9) {
        var_v1 = 1;
    }
    return var_v1;
}

void func_global_asm_8072C870(u8 arg0, u8 arg1, s32 arg2) {
    if (arg0 == 7) {
        if (func_global_asm_80725ED4(1, gCurrentActorPointer, D_global_asm_807FDCA0, &D_global_asm_807FDC90->unkA, &D_global_asm_807FDC90->unkC, &D_global_asm_807FDC90->unkE) == 0) {
            arg0 = 0x10;
            func_global_asm_8072B324(gCurrentActorPointer, D_global_asm_807FDC9C->unkD);
        }
    }
    D_global_asm_807FDC90->unk36 = arg0;
    func_global_asm_8072B59C(arg0, arg1, arg2);
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_8072C918
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_12E800/func_global_asm_8072C918.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8072C918(s32 arg0, s32 arg1, s32 arg2) {
    void *sp54;
    s32 sp50;
    u8 sp4E;
    s8 sp4D;
    s16 sp4A;
    s32 sp40;
    Actor *sp3C;
    f32 temp_f0_424;
    f32 temp_f0_82;
    f32 temp_f12_88;
    f32 temp_f14_78;
    f32 temp_f16_80;
    f32 temp_f18_83;
    f32 temp_f2_427;
    f32 temp_f2_85;
    f64 var_f6_324;
    s16 temp_v0_111;
    s16 temp_v1_110;
    s16 var_t2_120;
    s32 temp_f4_96;
    s32 var_t4_100;
    s32 var_t4_189;
    u16 temp_v0_244;
    u8 temp_a1_218;
    u8 temp_t6_321;
    u8 temp_t7_183;
    u8 temp_v0_177;
    u8 temp_v0_372;
    u8 temp_v0_517;
    u8 var_a3_191;
    void *temp_t3_76;

    temp_t3_76 = D_global_asm_807FDC94->AAD_as_array[0];
    sp3C = gCurrentActorPointer;
    temp_f14_78 = D_global_asm_807FDC94->position.f[0];
    temp_f16_80 = D_global_asm_807FDC94->position.f[1];
    temp_f0_82 = gCurrentActorPointer->position.f[0] - temp_f14_78;
    temp_f18_83 = D_global_asm_807FDC94->position.f[2];
    temp_f2_85 = gCurrentActorPointer->position.f[1] - temp_f16_80;
    temp_f12_88 = gCurrentActorPointer->position.f[2] - temp_f18_83;
    temp_f4_96 = (s32) ((temp_f0_82 * temp_f0_82) + (temp_f2_85 * temp_f2_85) + (temp_f12_88 * temp_f12_88));
    var_t4_100 = temp_f4_96 < arg0;
    if (var_t4_100 == 0) {
        var_t4_100 = (D_global_asm_807FDC98->properties_bitfield & 4) != 0;
    }
    temp_v1_110 = sp3C->unkEE;
    temp_v0_111 = D_global_asm_807FDC90->unk8;
    if (temp_v0_111 < temp_v1_110) {
        var_t2_120 = temp_v1_110 - temp_v0_111;
    } else {
        var_t2_120 = temp_v0_111 - temp_v1_110;
    }
    sp50 = temp_f4_96;
    sp4A = var_t2_120;
    sp54 = temp_t3_76;
    sp40 = var_t4_100;
    if ((func_global_asm_80726164(sp3C, (s16) (s32) temp_f14_78, (s16) (s32) temp_f16_80, (s16) (s32) temp_f18_83, (FenceStruct *) D_global_asm_807FDCA0) != 0) && !(D_global_asm_807FDC98->properties_bitfield & 0x2000) && !(M2C_FIELD(temp_t3_76, s32 *, 0x1F0) & 0x8000)) {
        D_global_asm_807FDC90->unk1A |= 0x400;
    } else {
        D_global_asm_807FDC90->unk1A &= 0xFBFF;
    }
    sp50 = temp_f4_96;
    sp4A = var_t2_120;
    sp40 = var_t4_100;
    temp_v0_177 = func_global_asm_8072C670((temp_f4_96 < 0x1388) & 0xFF, &sp4D);
    temp_t7_183 = gCurrentActorPointer->control_state;
    var_t4_189 = sp40;
    var_a3_191 = temp_v0_177 & 0xFF;
    switch (temp_t7_183) {
    case 0x1:
    case 0x2:
    case 0x3:
        if ((s16) D_global_asm_807FDC98->unk26 == gCurrentActorPointer->animation_state->unk64) {
            sp4E = var_a3_191;
            playActorAnimation(gCurrentActorPointer, (s32) (s16) D_global_asm_807FDC98->unk28);
        }
        temp_a1_218 = D_global_asm_807FDC9C->unkC;
        if (temp_a1_218 != D_global_asm_807FDC90->unk26) {
            sp4E = var_a3_191;
            sp40 = var_t4_189;
            func_global_asm_8072B324(gCurrentActorPointer, (s32) temp_a1_218);
        }
        /* fallthrough */
    case 0x4:
    case 0x11:
    case 0x19:
        if ((var_t4_189 & 0xFF) && (gCurrentActorPointer->object_properties_bitfield & 0x100) && ((u8) sp4D != 0) && (temp_v0_244 = D_global_asm_807FDC90->unk1A, ((temp_v0_244 & 0x400) != 0))) {
            if (temp_v0_244 & 0x800) {
                sp4E = var_a3_191;
                if (func_global_asm_8072DE10(0x2710U) != 0) {
                    func_global_asm_8072B59C(var_a3_191 & 0xFF, (s16) D_global_asm_807FDC9C->unkD, arg2);
                    return;
                }
            }
            if (!(D_global_asm_807FDC90->unk1A & 0x800)) {
                func_global_asm_8072B59C(var_a3_191 & 0xFF, (s16) D_global_asm_807FDC9C->unkD, arg2);
                return;
            }
        } else {
        default:
            return;
        }
        break;
    case 0x34:
        if (sp50 < *gCurrentActorPointer->AAD_as_array[1]) {
            func_global_asm_8072B59C(0x24U, 0, arg1);
            return;
        }
    case 0x23:
        if ((D_global_asm_807FDC90->unk36 != temp_v0_177) && (((u8) sp4D == 0) || ((s32) temp_v0_177 >= 7))) {
            func_global_asm_8072C870(var_a3_191 & 0xFF, D_global_asm_807FDC9C->unkD, arg2);
            return;
        }
        if (var_t4_189 & 0xFF) {
            if (!(D_global_asm_807FDC90->unk1A & 0x400)) {
                temp_t6_321 = D_global_asm_807FDC9C->unkC;
                var_f6_324 = (f64) temp_t6_321;
                if ((s32) temp_t6_321 < 0) {
                    var_f6_324 += 4294967296.0;
                }
                func_global_asm_8072B59C(0x35U, (s16) (s32) (var_f6_324 * 0.667), arg1);
                D_global_asm_807FDC90->unk20 = 0x3C;
                D_global_asm_807FDC90->unkA = (s16) (s32) D_global_asm_807FDC94->unk88;
                D_global_asm_807FDC90->unkC = (s16) (s32) D_global_asm_807FDC94->unk8C;
                D_global_asm_807FDC90->unkE = (s16) (s32) D_global_asm_807FDC94->unk90;
                return;
            }
            temp_v0_372 = D_global_asm_807FDC9C->unkD;
            if (D_global_asm_807FDC90->unk26 < (s32) temp_v0_372) {
                func_global_asm_8072B59C(var_a3_191 & 0xFF, (s16) temp_v0_372, arg2);
                return;
            }
        } else {
            func_global_asm_8072B59C(D_global_asm_807FDC9C->unk10, (s16) D_global_asm_807FDC9C->unkC, arg1);
            return;
        }
        break;
    case 0x33:
        if ((!(var_t4_189 & 0xFF) || !(D_global_asm_807FDC90->unk1A & 0x400)) && (gCurrentActorPointer->unk6A & 1)) {
            func_global_asm_8072B59C(D_global_asm_807FDC9C->unk10, (s16) D_global_asm_807FDC9C->unkC, arg1);
            return;
        }
        break;
    case 0x7:
        temp_f0_424 = gCurrentActorPointer->position.f[2] - (f32) D_global_asm_807FDC90->unkE;
        temp_f2_427 = gCurrentActorPointer->position.f[0] - (f32) D_global_asm_807FDC90->unkA;
        if (((temp_f0_424 * temp_f0_424) + (temp_f2_427 * temp_f2_427)) < 400.0f) {
            if (!(D_global_asm_807FDC90->unk1A & 0x80)) {
                sp40 = var_t4_189;
                sp4E = var_a3_191;
                func_global_asm_8072DE44((s32) (s16) D_global_asm_807FDC98->unk28);
            } else {
                sp40 = var_t4_189;
                sp4E = var_a3_191;
                func_global_asm_8072C870(7U, D_global_asm_807FDC9C->unkD, arg2);
            }
            var_t4_189 = sp40;
        }
        /* fallthrough */
    case 0x10:
        if (D_global_asm_807FDC90->unk36 != var_a3_191) {
            sp40 = var_t4_189;
            func_global_asm_8072C870(var_a3_191 & 0xFF, D_global_asm_807FDC9C->unkD, arg2);
        }
        if (var_t4_189 & 0xFF) {
            if (!(D_global_asm_807FDC90->unk1A & 0x400)) {
                func_global_asm_8072B59C(D_global_asm_807FDC9C->unk10, (s16) D_global_asm_807FDC9C->unkC, arg1);
                return;
            }
        } else {
            func_global_asm_8072B59C(D_global_asm_807FDC9C->unk10, (s16) D_global_asm_807FDC9C->unkC, arg1);
            return;
        }
        break;
    case 0x35:
        if (D_global_asm_807FDC90->unk1A & 0x400) {
            func_global_asm_8072B59C(var_a3_191 & 0xFF, (s16) D_global_asm_807FDC9C->unkD, arg2);
            return;
        }
        temp_v0_517 = D_global_asm_807FDC90->unk20;
        D_global_asm_807FDC90->unk20 = temp_v0_517 - 1;
        if (temp_v0_517 == 0) {
            func_global_asm_8072B59C(D_global_asm_807FDC9C->unk10, (s16) D_global_asm_807FDC9C->unkC, arg1);
        }
        break;
    }
}
#endif

void func_global_asm_8072CFE8(s16 *arg0, s16 *arg1, s16 *arg2) {
    u8 temp_v1;
    u8 temp = D_global_asm_807FDC90->unk25 & 0x7F;
    temp_v1 = D_global_asm_807FDC98->unk20[((temp) + 1) < D_global_asm_807FDC9C->unk11 ? (u8)((temp) + 1) : 0].unk0;
    *arg0 = D_global_asm_807FDCA0->unk14[temp_v1].unk0;
    *arg1 = D_global_asm_807FDCA0->unk14[temp_v1].unk2;
    *arg2 = D_global_asm_807FDCA0->unk14[temp_v1].unk4;
}

void func_global_asm_8072D08C(void) {
    u8 sp1F;
    u8 sp1E;
    s16 sp1C;
    s16 sp1A;
    s16 sp18;

    sp1F = D_global_asm_807FDC90->unk25 & 0x7F;
    sp1E = D_global_asm_807FDC98->unk20[sp1F].unk0;
    func_global_asm_8072CFE8(&sp1C, &sp1A, &sp18);
    func_global_asm_80665DE0(sp1C, sp18, D_global_asm_807FDCA0->unk14[sp1E].unk0, D_global_asm_807FDCA0->unk14[sp1E].unk4);
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_8072D13C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_12E800/func_global_asm_8072D13C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
u8 func_global_asm_8072D13C(u8 arg0, s32 arg1) {
    u8 sp34;
    s16 sp32;
    s16 sp30;
    s16 sp2E;
    u8 sp2D;
    u8 sp2A;
    s32 sp18;
    SpawnerData_unk20 *temp_t0_36;
    Struct807FDCA0_unk14 *temp_v0_162;
    Struct807FDCA0_unk14 *temp_v0_50;
    f32 temp_f0_70;
    f32 temp_f12_63;
    f32 temp_f14_66;
    f32 temp_f16_62;
    f32 temp_f18_67;
    f32 temp_f2_71;
    s16 temp_v0_168;
    s32 temp_t8_34;
    s32 temp_v0_140;
    s32 temp_v0_207;
    s32 var_a0_141;
    s32 var_ra_33;
    s32 var_t3_240;
    u8 temp_t1_65;
    u8 temp_t2_37;
    u8 temp_t3_25;
    u8 temp_v0_103;
    u8 var_t7_69;

    temp_t3_25 = D_global_asm_807FDC90->unk25;
    var_ra_33 = temp_t3_25 & 0x80;
    temp_t8_34 = temp_t3_25 & 0x7F;
    temp_t0_36 = &D_global_asm_807FDC98->unk20[temp_t8_34];
    temp_t2_37 = temp_t0_36->unk0;
    sp18 = temp_t2_37 * 0xA;
    sp34 = temp_t0_36->unk1;
    temp_v0_50 = &D_global_asm_807FDCA0->unk14[temp_t2_37];
    sp32 = temp_v0_50->unk0;
    sp30 = temp_v0_50->unk2;
    sp2E = temp_v0_50->unk4;
    temp_f16_62 = (f32) sp32;
    temp_f12_63 = gCurrentActorPointer->position.f[0];
    temp_t1_65 = temp_v0_50->unk7;
    temp_f14_66 = gCurrentActorPointer->position.f[2];
    temp_f18_67 = (f32) sp2E;
    var_t7_69 = 0;
    temp_f0_70 = temp_f12_63 - temp_f16_62;
    temp_f2_71 = temp_f14_66 - temp_f18_67;
    if (((temp_f0_70 * temp_f0_70) + (temp_f2_71 * temp_f2_71)) < (f32) (temp_t1_65 * temp_t1_65)) {
        var_t7_69 = 1;
    }
    sp2D = var_t7_69;
    if ((arg1 & 0xFF & 1) && (gCurrentActorPointer->unk88 == temp_f12_63) && (gCurrentActorPointer->unk90 == temp_f14_66)) {
        D_global_asm_807FDC90->unk20 += 1;
        temp_v0_103 = D_global_asm_807FDC90->unk20;
        D_global_asm_807FDC90->unk20 = temp_v0_103 + 1;
        if ((s32) temp_v0_103 >= 0x11) {
            sp2D = 1;
            D_global_asm_807FDC90->unk20 = 0;
        }
    } else {
        D_global_asm_807FDC90->unk20 = 0;
    }
    switch (arg0) {                                 /* switch 1; irregular */
    case 0x49:                                      /* switch 1 */
        temp_v0_140 = temp_t8_34 + 1;
        var_a0_141 = 0;
        if (temp_v0_140 < (s32) D_global_asm_807FDC9C->unk11) {
            var_a0_141 = temp_v0_140 & 0xFF;
        }
        temp_v0_162 = &D_global_asm_807FDCA0->unk14[D_global_asm_807FDC98->unk20[var_a0_141].unk0];
        temp_v0_168 = func_global_asm_80665DE0((f32) temp_v0_162->unk0, (f32) temp_v0_162->unk4, temp_f16_62, temp_f18_67);
        gCurrentActorPointer->unkEE = temp_v0_168;
        gCurrentActorPointer->y_rotation = temp_v0_168;
        /* fallthrough */
    case 0x42:                                      /* switch 1 */
    case 0x5B:                                      /* switch 1 */
        D_global_asm_807FDC90->unkA = sp32;
        D_global_asm_807FDC90->unkC = sp30;
        D_global_asm_807FDC90->unkE = sp2E;
        break;
    case 0x2:                                       /* switch 1 */
    case 0x26:                                      /* switch 1 */
    case 0x60:                                      /* switch 1 */
        if (sp2D != 0) {
            if (sp34 == 6) {
                D_global_asm_807FDC90->unk25 = M2C_FIELD((D_global_asm_807FDCA0->unk14 + sp18), u8 *, 8);
            } else {
                temp_v0_207 = temp_t8_34 + 1;
                if (temp_v0_207 < (s32) D_global_asm_807FDC9C->unk11) {
                    D_global_asm_807FDC90->unk25 = (u8) temp_v0_207;
                } else {
                    D_global_asm_807FDC90->unk25 = 0;
                }
            }
        } else {
            D_global_asm_807FDC90->unkA = sp32;
            D_global_asm_807FDC90->unkC = sp30;
block_37:
            D_global_asm_807FDC90->unkE = sp2E;
        }
        break;
    case 0x3:                                       /* switch 1 */
        if (sp2D != 0) {
            if (var_ra_33 != 0) {
                if (temp_t8_34 > 0) {
                    var_t3_240 = (temp_t8_34 - 1) & 0xFF;
                } else {
                    var_t3_240 = (temp_t8_34 + 1) & 0xFF;
                    var_ra_33 = 0;
                }
            } else if (temp_t8_34 < (D_global_asm_807FDC9C->unk11 - 1)) {
                var_t3_240 = (temp_t8_34 + 1) & 0xFF;
            } else {
                var_t3_240 = (temp_t8_34 - 1) & 0xFF;
                var_ra_33 = 0x80;
            }
            D_global_asm_807FDC90->unk25 = var_ra_33 | var_t3_240;
        } else {
            D_global_asm_807FDC90->unkA = sp32;
            D_global_asm_807FDC90->unkC = sp30;
            goto block_37;
        }
        break;
    }
    if (sp2D != 0) {
        D_global_asm_807FDC90->unk1A |= 4;
        switch (sp34) {                             /* switch 2 */
        case 1:                                     /* switch 2 */
            sp2A = D_global_asm_807FDC98->unk20[D_global_asm_807FDC90->unk25 & 0x7F].unk0;
            func_global_asm_8072D08C();
            gCurrentActorPointer->unkEE = M2C_ERROR(/* Read from unset register $v0 */);
            gCurrentActorPointer->y_rotation = M2C_ERROR(/* Read from unset register $v0 */);
            gCurrentActorPointer->position.f[0] = (f32) D_global_asm_807FDCA0->unk14[sp2A].unk0;
            gCurrentActorPointer->position.f[1] = (f32) D_global_asm_807FDCA0->unk14[sp2A].unk2;
            gCurrentActorPointer->position.f[2] = (f32) D_global_asm_807FDCA0->unk14[sp2A].unk4;
            break;
        case 2:                                     /* switch 2 */
            gCurrentActorPointer->control_state = 0x26;
            gCurrentActorPointer->control_state_progress = 0;
            break;
        case 4:                                     /* switch 2 */
            gCurrentActorPointer->control_state = 0x19;
            gCurrentActorPointer->control_state_progress = 0;
            D_global_asm_807FDC90->unk2C = (s16) M2C_FIELD((D_global_asm_807FDCA0->unk14 + sp18), u8 *, 8);
            break;
        case 5:                                     /* switch 2 */
            func_global_asm_8072B324(gCurrentActorPointer, (s32) M2C_FIELD((D_global_asm_807FDCA0->unk14 + sp18), u8 *, 8));
            break;
        case 7:                                     /* switch 2 */
            gCurrentActorPointer->control_state = 0x3B;
            sp2D = 0;
            break;
        case 8:                                     /* switch 2 */
            gCurrentActorPointer->control_state = 0x13;
            gCurrentActorPointer->control_state_progress = 0;
            break;
        case 3:                                     /* switch 2 */
            if (gCurrentActorPointer->unk58 == ACTOR_KABOOM) {
                gCurrentActorPointer->control_state = 0x37;
                gCurrentActorPointer->control_state_progress = 0;
            }
            enemies_killed += 1;
            gCurrentActorPointer->control_state = 0x40;
            break;
        }
    } else {
        D_global_asm_807FDC90->unk1A &= 0xFFFB;
    }
    return sp2D;
}
#endif

// Matches, needs rodata
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8072D714)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_12E800/func_global_asm_8072D714.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8072D714(Actor *arg0, s32 arg1) {
    f64 sp18;
    ActorAnimationState *temp_v1_118;
    f32 temp_f0_82;
    f32 temp_f12_88;
    f32 var_f2_106;
    f32 var_f2_94;
    f64 temp_f0_32;
    f64 var_f2_38;

    if (arg0 != NULL) {
        temp_f0_32 = (f64) (gCurrentActorPointer->health - 1) * -0.6;
        if (temp_f0_32 > 2.0) {
            var_f2_38 = 2.0;
        } else {
            var_f2_38 = temp_f0_32;
        }
        gCurrentActorPointer->unkEE = (arg0->unkEE + 0x800) & 0xFFF;
        if (arg0 == D_global_asm_807FDC94) {
            sp18 = var_f2_38;
            if (func_global_asm_806CC14C(arg0->unkEE, arg0->y_rotation) >= 0x401) {
                gCurrentActorPointer->unkEE += 0x800;
            }
        }
        sp18 = var_f2_38;
        func_global_asm_8072B59C(0x37U, 0, arg1);
        temp_f0_82 = arg0->unkB8;
        temp_f12_88 = 66.0f * (f32) (var_f2_38 + 0.5);
        if (temp_f12_88 < temp_f0_82) {
            var_f2_94 = temp_f0_82;
        } else {
            var_f2_94 = temp_f12_88;
        }
        if (var_f2_94 < 150.0f) {
            if (temp_f12_88 < temp_f0_82) {
                var_f2_106 = temp_f0_82;
            } else {
                var_f2_106 = temp_f12_88;
            }
            gCurrentActorPointer->unkB8 = -var_f2_106;
        } else {
            gCurrentActorPointer->unkB8 = -150.0f;
        }
        temp_v1_118 = arg0->animation_state;
        if (temp_v1_118 != NULL) {
            gCurrentActorPointer->unkB8 = (f32) ((f64) gCurrentActorPointer->unkB8 * ((f64) temp_v1_118->scale[1] / 0.15));
        }
    } else {
        func_global_asm_8072B59C(0x37U, 0, arg1);
        gCurrentActorPointer->unkB8 = -60.0f;
    }
    gCurrentActorPointer->unk138 &= 0xFFFF7FFF;
    gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
    if ((arg0 == NULL) || (arg0 == D_global_asm_807FDC94) || (arg0->unk58 == ACTOR_PROJECTILE_FEATHER)) {
        func_global_asm_8072D9D4();
    }
    enemies_killed += 1;
    if (current_map == MAP_RAMBI_ARENA) {
        func_bonus_8002D7E8(M2C_FIELD(gCurrentActorPointer, s16 *, 0x5A));
    }
}
#endif

/*
void func_global_asm_8072D714(Actor *arg0, s32 arg1) {
    f32 temp_f0_2;
    f32 temp_f12;
    f64 var_f2;
    ActorAnimationState *temp_v1;
    s32 new_var = ~0x8000;

    if (arg0) {
        var_f2 = MIN(2.0, (gCurrentActorPointer->health - 1) * D_global_asm_8075FF10);
        gCurrentActorPointer->unkEE = (arg0->unkEE + 0x800) & 0xFFF;
        if (arg0 == D_global_asm_807FDC94) {
            if (func_global_asm_806CC14C(arg0->unkEE, arg0->y_rotation) >= 0x401) {
                gCurrentActorPointer->unkEE += 0x800;
            }
        }
        func_global_asm_8072B59C(0x37, 0, arg1);
        temp_f0_2 = arg0->unkB8;
        temp_f12 = var_f2 + 0.5;
        gCurrentActorPointer->unkB8 = -MIN(MAX(temp_f0_2, 66.0f * temp_f12), 150.0f);
        if (arg0->animation_state) {
            gCurrentActorPointer->unkB8 *= (arg0->animation_state->scale_y / D_global_asm_8075FF18);
        }
    } else {
        func_global_asm_8072B59C(0x37, 0, arg1);
        gCurrentActorPointer->unkB8 = -60.0f;
    }
    gCurrentActorPointer->unk138 &= new_var;
    gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
    if (((arg0 == NULL) || (arg0 == D_global_asm_807FDC94)) || (arg0->unk58 == ACTOR_PROJECTILE_FEATHER)) {
        func_global_asm_8072D9D4();
    }
    enemies_killed += 1;
    if (current_map == MAP_RAMBI_ARENA) {
        func_bonus_8002D7E8(gCurrentActorPointer->unk58);
    }
}
*/

void func_global_asm_8072D99C(void) {
    gCurrentActorPointer->noclip_byte = 1;
    gCurrentActorPointer->control_state = 0x40;
    enemies_killed++;
}

void func_global_asm_8072D9D4(void) {
    drawSpriteAtPosition(&D_global_asm_8071FB34, 0.55f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + (gCurrentActorPointer->unk15E * 0.5), gCurrentActorPointer->z_position);
}

void func_global_asm_8072DA60(void) {
    drawSpriteAtPosition(&D_global_asm_8071FB34,
                  0.55f,
                  D_global_asm_807FBD6C->x_position,
                  D_global_asm_807FBD6C->y_position,
                  D_global_asm_807FBD6C->z_position);
}

void func_global_asm_8072DAA4(void) {
    func_global_asm_80714998(2);
    func_global_asm_807149B8(1);
    func_global_asm_8071498C(func_global_asm_80717D4C);
    func_global_asm_80714950(-0x28 - RandClamp(15));
    drawSpriteAtPosition(&D_global_asm_8071FF18,
                  (RandClamp(1000) / 2000.0) + 0.5,
                  gCurrentActorPointer->x_position,
                  gCurrentActorPointer->y_position,
                  gCurrentActorPointer->z_position);
}

void func_global_asm_8072DB68(s32 arg0) {
    u8 amount;
    s16 i;

    if (func_global_asm_806F8AD4(0xB, cc_player_index) >= 4) {
        amount = 3;
    } else {
        amount = func_global_asm_806F8AD4(0xB, cc_player_index);
    }
    changeCollectableCount(0xB, cc_player_index, -amount);
    func_global_asm_806F8BC4(0xB, 0, 0);
    playSong(MUSIC_65_DROP_COINS_MINECART, 1.0f);
    for (i = 0; i < amount; i++) {
        func_global_asm_806A5DF0(0x36, gPlayerPointer->x_position, gPlayerPointer->y_position, gPlayerPointer->z_position, (gPlayerPointer->y_rotation + (i * 200)) - 200, 1, -1, 0);
    }
}

void func_global_asm_8072DC7C(u8 arg0) {
    func_global_asm_8072AB74(0x37, 0, 0, 0x32, 0);
    gCurrentActorPointer->shadow_opacity -= arg0;
    if (gCurrentActorPointer->shadow_opacity < 0) {
        gCurrentActorPointer->control_state_progress++;
        gCurrentActorPointer->shadow_opacity = 0;
    }
}

s32 func_global_asm_8072DCF4(Actor *arg0, Actor *arg1, u16 arg2) {
    s16 temp_f6;
    s16 temp_f8;
    s32 phi_a0;
    f32 temp;

    temp = 360.0 - func_global_asm_80665AE4(arg1->x_position, arg1->z_position, arg0->x_position, arg0->z_position);
    temp_f8 = (temp / 360.0) * 65536.0;
    temp_f6 = (arg0->y_rotation / 4095.0) * 65536.0;
    phi_a0 = (temp_f6 < temp_f8) ? (temp_f8 - temp_f6) : (temp_f6 - temp_f8);
    if ((phi_a0 < arg2) && (!func_global_asm_8061CB50())) {
        return TRUE;
    }
    return FALSE;
}

s32 func_global_asm_8072DE10(u16 arg0) {
    return func_global_asm_8072DCF4(gCurrentActorPointer, D_global_asm_807FDC94, arg0);
}

void func_global_asm_8072DE44(s32 arg0) {
    gCurrentActorPointer->control_state = D_global_asm_807FDC9C->unk10;
    gCurrentActorPointer->control_state_progress = 0;
    playActorAnimation(gCurrentActorPointer, arg0);
    func_global_asm_8072B324(gCurrentActorPointer, D_global_asm_807FDC9C->unkC);
}

void func_global_asm_8072DEA8(s32 arg0, u8 arg1, Actor *arg2) {
    Actor *temp_v0;
    f32 temp_f0;
    f32 var_f2;
    f32 var_f2_2;

    func_global_asm_8072D9D4();
    playSoundAtActorPosition(gCurrentActorPointer, 0x1CA, 0xFF, 0x7F, 0x14);
    if (arg2 != NULL) {
        if (arg2->interactable & 4) {
            gCurrentActorPointer->unkEE = (arg2->unkEE + 0x800) & 0xFFF;
        } else {
            gCurrentActorPointer->unkEE = (arg2->y_rotation + 0x800) & 0xFFF;
        }
        func_global_asm_8072B59C(arg1, 0, arg0);
        temp_f0 = arg2->unkB8;
        if (temp_f0 > 60.0f) {
            var_f2 = temp_f0;
        } else {
            var_f2 = 60.0f;
        }
        if (var_f2 < 150.0f) {
            if (temp_f0 > 60.0f) {
                var_f2_2 = temp_f0;
            } else {
                var_f2_2 = 60.0f;
            }
            gCurrentActorPointer->unkB8 = -var_f2_2;
        } else {
            gCurrentActorPointer->unkB8 = -150.0f;
        }
    } else {
        func_global_asm_8072B59C(arg1, 0, arg0);
    }
    if (arg2 == D_global_asm_807FDC94) {
        D_global_asm_807FDC90->unk16 = D_global_asm_807FDC94->animation_state->unk0->unk10;
        temp_v0 = gCurrentActorPointer;
        temp_v0->object_properties_bitfield |= 0x20000000;
    }
}

void func_global_asm_8072E02C(void) {
    gCurrentActorPointer->z_rotation = func_global_asm_806CC190(gCurrentActorPointer->z_rotation, 0, 5.0f);
    gCurrentActorPointer->x_rotation += (-gCurrentActorPointer->x_rotation * 0.1);
}

u8 func_global_asm_8072E0A8(s32 arg0, s16 arg1) {
    u8 sp1F;
    f32 dx, dz;
    s32 temp_v0_2;
    s16 phi_v1;

    sp1F = (SQ(D_global_asm_807FDC94->x_position - gCurrentActorPointer->x_position) + SQ((D_global_asm_807FDC94->z_position - gCurrentActorPointer->z_position))) < SQ(arg0);
    temp_v0_2 = func_global_asm_80665DE0(D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position);
    if (temp_v0_2 < gCurrentActorPointer->y_rotation) {
        phi_v1 = gCurrentActorPointer->y_rotation - temp_v0_2;
    } else {
        phi_v1 = temp_v0_2 - gCurrentActorPointer->y_rotation;
    }
    if (phi_v1 > 0x800) {
        phi_v1 = 0x1000 - phi_v1;
    }
    return phi_v1 < arg1
        && sp1F
        && D_global_asm_807FDC94->control_state != 0x42;
}

void func_global_asm_8072E1A4(u8 arg0, Actor *arg1) {
    gCurrentActorPointer->y_rotation = func_global_asm_806CC190(gCurrentActorPointer->y_rotation, func_global_asm_80665DE0(arg1->x_position, arg1->z_position, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position), arg0);
}

u8 func_global_asm_8072E22C(u16 arg0) {
    f32 dx = gCurrentActorPointer->x_position - D_global_asm_807FDC94->x_position;
    f32 dy = gCurrentActorPointer->y_position - D_global_asm_807FDC94->y_position;
    f32 dz = gCurrentActorPointer->z_position - D_global_asm_807FDC94->z_position;
    return (SQ(dx) + SQ(dy) + SQ(dz)) < SQ(arg0);
}

void func_global_asm_8072E2B0(Actor *arg0, f32 *x, f32 *y, f32 *z) {
    if (arg0->unkCC) {
        getBonePosition(arg0, arg0->unkCC, x, y, z);
    } else {
        *x = arg0->x_position;
        *y = arg0->y_position;
        *z = arg0->z_position;
    }
}

void func_global_asm_8072E320(f32 arg0) {
    f32 var_f2;

    gCurrentActorPointer->unkEE = gCurrentActorPointer->y_rotation;
    gCurrentActorPointer->y_rotation = func_global_asm_806CC190(gCurrentActorPointer->y_rotation, func_global_asm_80665DE0(gCurrentActorPointer->x_position, gCurrentActorPointer->z_position, gCurrentActorPointer->unk88, gCurrentActorPointer->unk90), 3.3f);
    var_f2 = MIN(MAX(arg0 * func_global_asm_806CC10C(gCurrentActorPointer->y_rotation, gCurrentActorPointer->unkEE), -900.0f), 900.0f);
    gCurrentActorPointer->x_rotation = ((var_f2 - gCurrentActorPointer->x_rotation) * 0.1) + gCurrentActorPointer->x_rotation;
    gCurrentActorPointer->z_rotation = func_global_asm_806CC190(gCurrentActorPointer->z_rotation, (func_global_asm_80665E94(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, gCurrentActorPointer->unk88, gCurrentActorPointer->unk8C, gCurrentActorPointer->unk90, 0x1E) * 2048.0) / MATH_PI_D, 3.3f);
}

u8 func_global_asm_8072E54C(void) {
    s32 var_v1;

    var_v1 = (D_global_asm_807FDC98->properties_bitfield & 0x2000) == 0;
    if (var_v1 != 0) {
        var_v1 = (RandClamp(1000) < 0x3E4) ^ 1;
    }
    return var_v1;
}
