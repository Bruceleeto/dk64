#include "common.h"

extern u8 D_global_asm_80750270;
extern s16 D_global_asm_807502D0;
extern f32 D_global_asm_807502E4;
extern f32 D_global_asm_80750300;
extern s16 D_global_asm_80750344;
extern u8 D_global_asm_80750AD0;

extern u32 D_global_asm_8076A068;

extern s16 D_global_asm_80770628[];
extern f32 D_global_asm_80770B68[];
extern f32 D_global_asm_80770BC0[];

extern f32 D_global_asm_807FC7B0;
extern f32 D_global_asm_807FC7B4;
extern f32 D_global_asm_807FC7B8;

extern u8 D_global_asm_807FBB85;

void func_global_asm_8068E9B0(Actor **arg0) {
    f32 sp2C;
    PlayerAdditionalActorData *PaaD = (*arg0)->PaaD;

    getBonePosition(PaaD->vehicle_actor_pointer, 9, &(*arg0)->x_position, &sp2C, &(*arg0)->z_position);
    if ((*arg0)->y_position < sp2C) {
        (*arg0)->y_position = sp2C;
    }
    (*arg0)->y_rotation = PaaD->vehicle_actor_pointer->y_rotation;
    renderActor(*arg0, 0);
}

void func_global_asm_8068EA38(Actor **arg0) {
    PlayerAdditionalActorData *PaaD;
    RaceAdditionalActorData *RaaD;
    Actor *vehicle;

    PaaD = (*arg0)->PaaD;
    vehicle = PaaD->vehicle_actor_pointer;
    if (vehicle) {
        RaaD = vehicle->RaaD;
        if (RaaD->unk34 < 5) {
            (*arg0)->x_position = PaaD->vehicle_actor_pointer->x_position;
            (*arg0)->y_position = PaaD->vehicle_actor_pointer->y_position;
            (*arg0)->z_position = PaaD->vehicle_actor_pointer->z_position;
            (*arg0)->y_rotation = PaaD->vehicle_actor_pointer->y_rotation;
            (*arg0)->z_rotation = PaaD->vehicle_actor_pointer->z_rotation;
            (*arg0)->x_rotation = PaaD->vehicle_actor_pointer->x_rotation;
            (*arg0)->unkAC = PaaD->vehicle_actor_pointer->unkAC;
            if (PaaD->vehicle_actor_pointer->unk58 == ACTOR_CAR_FACTORY_PLAYER) {
                (*arg0)->unkB8 = PaaD->vehicle_actor_pointer->unkB8 * 10.0f;
            } else {
                (*arg0)->unkB8 = PaaD->vehicle_actor_pointer->unkB8;
            }
        } else {
            (*arg0)->unkB8 = 0.0f;
        }
    }
    renderActor(*arg0, 0);
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} Struct8068EB3C_arg4;

s32 func_global_asm_8068EB3C(f32 arg0, f32 arg1, f32 arg2, Struct8068EB3C_arg4 *arg3, Struct8068EB3C_arg4 *arg4, Struct8068EB3C_arg4 *arg5, Struct8068EB3C_arg4 *arg6, f32 *arg7, f32 *arg8, f32 *arg9) {
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;

    func_global_asm_8061F2B8(arg0, arg1, arg2, arg3->unk0, arg3->unk4, arg3->unk8, arg4->unk0, arg4->unk4, arg4->unk8, &sp48, &sp4C, &sp50);
    func_global_asm_8061F2B8(arg0, arg1, arg2, arg5->unk0, arg5->unk4, arg5->unk8, arg6->unk0, arg6->unk4, arg6->unk8, &sp54, &sp58, &sp5C);
    if ((((arg0 - sp48) * (arg0 - sp48)) + ((arg1 - sp4C) * (arg1 - sp4C)) + ((arg2 - sp50) * (arg2 - sp50))) < (((arg2 - sp5C) * (arg2 - sp5C)) + (((arg0 - sp54) * (arg0 - sp54)) + ((arg1 - sp58) * (arg1 - sp58))))) {
        *arg7 = sp48;
        *arg8 = sp4C;
        *arg9 = sp50;
        return FALSE;
    } else {
        *arg7 = sp54;
        *arg8 = sp58;
        *arg9 = sp5C;
        return TRUE;
    }
}

void func_global_asm_8068ECF4(s32 arg0, u8 arg1) {
    ActorAnimationState *temp_v0;
    f32 temp_f2;
    f32 var_f2;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 var_f6;
    s16 var_v0;
    u8 temp_t4;
    f32 z;
    f32 var_f0;
    f32 x;

    getBonePosition(gCurrentActorPointer, arg0, &sp48, &sp44, &sp40);
    x = sp48 - character_change_array->look_at_eye_x;
    z = character_change_array->look_at_eye_z - sp40;
    temp_f2 = ((651.8986206f * func_global_asm_80611BB4(z, x)));
    temp_f2 = (s16)(temp_f2 + 1024.0f) & 0xFFF;
    if (gCurrentActorPointer->y_rotation < temp_f2) {
        var_v0 = temp_f2 - gCurrentActorPointer->y_rotation;
    } else {
        var_v0 = gCurrentActorPointer->y_rotation - temp_f2;
    }
    if (var_v0 >= 0x801) {
        var_v0 = 0x1000 - var_v0;
    }
    if (var_v0 < 0x384) {
        var_f0 = (1024.0f - var_v0) * 0.001428571413f;
        if (var_f0 < 1.0f) {
            var_f2 = var_f0;
        } else {
            var_f2 = 1.0f;
        }
        var_f6 = arg1;
        temp_t4 = (var_f2 * var_f6);
        if (temp_t4 != 0) {
            temp_v0 = gCurrentActorPointer->animation_state;
            var_f0 = 3.3f;
            if (temp_v0 != NULL) {
                var_f0 *= temp_v0->scale_y;
            }
            changeActorColor(0xFF, 0xFF, 0xFF, temp_t4);
            func_global_asm_80714C08(&D_global_asm_80720054, var_f0, gCurrentActorPointer, arg0, 2);
        }
    }
}

typedef struct {
    Actor *unk0;
    Actor *unk4;
    u32 unk8;
} RocketbarrelAAD;

void func_global_asm_8068EF54(void) {
    // Rocketbarrel code
    f32 x, y, z; // 11c, 118, 114
    f32 spD4[4][4];
    f32 sp94[4][4];
    f32 sp90;
    s32 temp;
    f32 temp_f0;
    AnimationStateUnk0 *anim0;
    AnimationStateUnk1C *anim1C;
    RocketbarrelAAD *aaD; // 7c
    PlayerAdditionalActorData *PaaD; // 78
    Actor *kong; // 74
    f32 var_f2;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    AnimationStateUnk0 **new_var;
    s32 temp1;

    aaD = gCurrentActorPointer->AAD_as_array[0];
    kong = aaD->unk0;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->animation_state->unk1C = malloc(0x10);
        anim1C = gCurrentActorPointer->animation_state->unk1C;
        anim1C[0].unk0 = -0x80;
        anim1C[0].unk1 = 1;
        anim1C[0].unk2 = 0;
        anim1C[0].unk4 = 0;
        anim1C[0].unk6 = 0;
        anim1C[1].unk0 = 0;
        gCurrentActorPointer->y_rotation = 0;
        if (kong->unk58 == ACTOR_CUTSCENE_DIDDY) {
            gCurrentActorPointer->unk16A = 0xFF;
            gCurrentActorPointer->unk16B = 0xFF;
            gCurrentActorPointer->unk16C = 0xFF;
            gCurrentActorPointer->object_properties_bitfield |= 0x800000;
        }
        aaD->unk8 = 0;
    }

    anim1C = gCurrentActorPointer->animation_state->unk1C;
    switch (kong->interactable) {
    case 1:
        PaaD = kong->PaaD;
        anim1C->unk2 = PaaD->unk1A0;
        if (
            (kong->unk6A & 5) || 
            (PaaD->unk240 == 1) || 
            (((kong->control_state == 0x42)) && (PaaD->unkBC != 0x31)) || 
            (kong->control_state == 0x87)) {
            func_global_asm_80679200(aaD->unk4, gCurrentActorPointer, 0x02000000, 0, 0, NULL);
            PaaD->unk1A3 = 0;
            deleteActor(gCurrentActorPointer);
            func_global_asm_80602B60(0x48, 0);
            func_global_asm_80605314(gCurrentPlayer, 0);
            func_global_asm_806F8D58(5, 0);
            PaaD->unk240 = 0;
            if (!(PaaD->unk1F4 & 4)) {
                func_global_asm_806F0C18(kong);
            }
        }
        if ((PaaD->unk1A2) || ((func_global_asm_8061CB50()) && (!(object_timer % 5)))) {
            temp_f0 = (f32)((MAX(kong->y_velocity, 0.0) / 150.0) * 0.12) + 0.3;
            if (object_timer & 1) {
                func_global_asm_80684550(kong, 1, temp_f0);
            } else {
                func_global_asm_80684550(kong, 2, temp_f0);
            }
            PaaD->unk1A2 = 0;
            aaD->unk8 = object_timer;
        }
        if (current_map == MAP_CAVES_SHACK_DIDDY_MIDDLE_PART) {
            if (object_timer) {}
            temp_f0 = (((30.0 - (s32)(object_timer - aaD->unk8)) / 30.0) * 100.0);
            if (temp_f0 > 0.0) {
                createLight(
                    gCurrentActorPointer->x_position,
                    gCurrentActorPointer->y_position, 
                    gCurrentActorPointer->z_position,
                    0.0f, 0.0f, 0.0f,
                    temp_f0, 0,
                    0xFF, 0xC8, 0xC8);
            }
        }
        break;
    case 0x40:
          anim0 = kong->animation_state->unk0;
        switch (anim0->unk10) {
        case 0x113:
            if (anim0->unk4 < 70.0f) {
                var_f2 = MAX((anim0->unk4 - 39.0f) / 30.0, 0.1) < 0.49 ? MAX((anim0->unk4 - 39.0f) / 30.0, 0.1) : 0.49;
            } else {
                var_f2 = 0.5f;
            }
            break;
        case 0x12C:
            var_f2 = MAX(0.01, 0.5 - (anim0->unk4 / 50.0f));
            break;
        case 0x12F:
        case 0x130:
            var_f2 = 0.25f;
            break;
        case 0x12D:
        case 0x12E:
            var_f2 = 0.0f;
            break;
        default:
            var_f2 = 0.5f;
            break;
        }
        anim1C->unk2 = 0;
        if (!(kong->object_properties_bitfield & 4) || (kong->control_state == 0x3C)) {
            deleteActor(gCurrentActorPointer);
        } else if (var_f2 > 0.05) {
            if (object_timer & 1) {
                func_global_asm_80684550(kong, 1, var_f2);
            } else {
                func_global_asm_80684550(kong, 2, var_f2);
            }
        }
        break;
    }
    getBonePosition(kong, 1, &gCurrentActorPointer->x_position, &gCurrentActorPointer->y_position, &gCurrentActorPointer->z_position);
    getBonePosition(kong, 0xB, &x, &y, &z);
    func_global_asm_80611A70(gCurrentActorPointer->x_position, gCurrentActorPointer->z_position, &x, &z);
    sp90 = func_global_asm_80611BB4(x - gCurrentActorPointer->x_position, z - gCurrentActorPointer->z_position);
    if (kong->interactable == 0x40) {
        getBonePosition(kong, 0xC, &sp6C, &sp68, &sp64);
        kong->unkEE = func_global_asm_80665DE0(sp6C, sp64, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position);
        func_global_asm_80612C30(spD4, ((kong->unkEE * 0x168) / 4096));
    } else {
        func_global_asm_80612C30(spD4, ((kong->y_rotation * 0x168) / 4096));
    }
    func_global_asm_80612BC0(sp94, -90.0f);
    guMtxCatF(spD4, sp94, spD4);
    guAlignF(sp94, 
        (sp90 * 57.295776f) + 180.0f,
        x - gCurrentActorPointer->x_position,
        y - gCurrentActorPointer->y_position,
        z - gCurrentActorPointer->z_position);
    guMtxCatF(spD4, sp94, &gCurrentActorPointer->unkC);
    renderActor(gCurrentActorPointer, 1);
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8068F72C)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_936B0/func_global_asm_8068F72C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s16 D_global_asm_8075033C;

void func_global_asm_8068F72C(Struct8002F490 *arg0, void *arg1, u8 arg2, u8 arg3) {
    enum actors_e sp58;
    f32 sp54;
    f32 sp50;
    s16 sp4A;
    s16 sp48;
    u8 sp47;
    u8 sp46;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    s16 sp34;
    f32 sp28;
    f32 temp_f0_136;
    f32 temp_f0_452;
    f32 temp_f0_512;
    f32 temp_f10_271;
    f32 temp_f12_307;
    f32 temp_f12_433;
    f32 temp_f16_161;
    f32 temp_f2_130;
    f32 temp_f2_222;
    f32 temp_f2_270;
    f32 temp_f2_434;
    f32 temp_f2_535;
    f32 var_f0_392;
    f32 var_f12_146;
    f32 var_f12_458;
    f32 var_f14_139;
    f32 var_f16_165;
    f32 var_f2_381;
    s16 temp_v0_256;
    s16 var_a0_339;
    s32 var_v0_401;
    u32 temp_v1_74;
    u8 var_t1_63;

    sp4A = 0;
    sp48 = 0;
    sp58 = character_change_array[arg0->unk28].playerPointer->unk58;
    var_t1_63 = 0;
    if (gCurrentActorPointer->position.f[1] <= (gCurrentActorPointer->unkAC + 1.0f)) {
        var_t1_63 = 1;
    }
    sp47 = var_t1_63;
    sp46 = gCurrentActorPointer->unk6A & 1;
    temp_v1_74 = gCurrentActorPointer->object_properties_bitfield;
    if (!(temp_v1_74 & 0x10)) {
        gCurrentActorPointer->object_properties_bitfield = temp_v1_74 | 0x10400;
        gCurrentActorPointer->control_state = 0;
        gCurrentActorPointer->control_state_progress = 0;
        gCurrentActorPointer->unkB8 = 0.0f;
        arg0->pad34[0] = 0;
        arg0->pad34[1] = 0;
        if (arg0->unk27 == 0) {
            gCurrentActorPointer->noclip_byte = 0x3C;
            gCurrentActorPointer->y_acceleration = -20.0f;
        } else {
            gCurrentActorPointer->noclip_byte |= 0x18;
            gCurrentActorPointer->y_acceleration = -30.0f;
        }
        gCurrentActorPointer->terminal_velocity = -900.0f;
        gCurrentActorPointer->unkF8 = 0x12C;
    }
    sp40 = func_global_asm_80612794(gCurrentActorPointer->unkEE) * gCurrentActorPointer->unkB8;
    temp_f2_130 = gCurrentActorPointer->unkB8;
    sp3C = func_global_asm_80612790(gCurrentActorPointer->unkEE) * temp_f2_130;
    if (sp47 != 0) {
        temp_f0_136 = M2C_FIELD(arg0, f32 *, 4);
        var_f14_139 = temp_f0_136 * 50.0f;
        if (sp58 == ACTOR_DK) {
            var_f12_146 = 5000.0f;
        } else {
            var_f12_146 = 10000.0f;
        }
        temp_f16_161 = ((1.0f / var_f12_146) * (temp_f2_130 * temp_f2_130)) + M2C_FIELD(arg0, f32 *, 8);
        if (temp_f0_136 != 0.0f) {
            var_f16_165 = temp_f16_161 + 30.0f;
        } else {
            var_f16_165 = temp_f16_161 + 3.0f;
        }
        sp54 = var_f16_165;
    } else if (sp46 != 0) {
        var_f14_139 = M2C_FIELD(arg0, f32 *, 4) * 4.0f;
        sp54 = M2C_FIELD(arg0, f32 *, 8) + (temp_f2_130 * temp_f2_130 * 0.00002f) + 2.0f;
    } else {
        var_f14_139 = M2C_FIELD(arg0, f32 *, 4) * 2.0f;
        sp54 = M2C_FIELD(arg0, f32 *, 8) + (temp_f2_130 * temp_f2_130 * 0.00002f) + 2.0f;
    }
    sp38 = var_f14_139;
    sp40 += func_global_asm_80612794(M2C_FIELD(arg0, s16 *, 0)) * var_f14_139;
    temp_f2_222 = sp3C + (func_global_asm_80612790(M2C_FIELD(arg0, s16 *, 0)) * var_f14_139);
    sp3C = temp_f2_222;
    gCurrentActorPointer->unkB8 = sqrtf((sp40 * sp40) + (temp_f2_222 * temp_f2_222));
    gCurrentActorPointer->unkEE = (s16) (s32) (((f64) func_global_asm_80611BB4(sp40, sp3C) * 4096.0) / 6.2831854820251465);
    if (sp46 != 0) {
        sp34 = 0x400 - gCurrentActorPointer->unkDE;
        temp_v0_256 = func_global_asm_806CC10C(gCurrentActorPointer->unkDC, M2C_FIELD(arg0, s16 *, 0));
        temp_f2_270 = (f32) sp34;
        temp_f10_271 = func_global_asm_80612790(temp_v0_256) * temp_f2_270;
        sp28 = temp_f2_270;
        sp4A = (s16) (s32) temp_f10_271;
        sp48 = (s16) (s32) (func_global_asm_80612794(temp_v0_256) * temp_f2_270);
    } else if (arg3 == 0) {
        gCurrentActorPointer->z_rotation = func_global_asm_806CC190(gCurrentActorPointer->z_rotation, 0, 4.0f);
        gCurrentActorPointer->x_rotation = func_global_asm_806CC190(gCurrentActorPointer->x_rotation, 0, 5.0f);
    }
    temp_f12_307 = M2C_FIELD(arg0, f32 *, 0x10) * M2C_FIELD(arg0, f32 *, 0xC);
    if (arg3 != 0) {
        if ((sp47 != 0) || (sp46 != 0)) {
            var_a0_339 = gCurrentActorPointer->z_rotation;
            sp4A = (s32) ((f64) sp4A + ((f64) (M2C_FIELD(arg0, f32 *, 4) * -50.0f) + ((f64) gCurrentActorPointer->unkB8 * -0.5))) & 0xFFF;
        } else {
            var_a0_339 = gCurrentActorPointer->z_rotation;
            sp4A = var_a0_339;
        }
        sp48 = (s32) ((f32) sp48 + (temp_f12_307 * 200.0f)) & 0xFFF;
        sp50 = temp_f12_307;
        gCurrentActorPointer->z_rotation = func_global_asm_806CC190(var_a0_339, sp4A, 4.0f);
        gCurrentActorPointer->x_rotation = func_global_asm_806CC190(gCurrentActorPointer->x_rotation, sp48, 5.0f);
    }
    gCurrentActorPointer->unkB8 -= sp54;
    var_f2_381 = gCurrentActorPointer->unkB8;
    if (var_f2_381 < 0.0f) {
        gCurrentActorPointer->unkB8 = 0.0f;
        var_f2_381 = gCurrentActorPointer->unkB8;
    }
    var_f0_392 = var_f2_381 - gCurrentActorPointer->unkBC;
    if (var_f0_392 < 0.0f) {
        var_f0_392 = 0.0f;
    }
    var_v0_401 = -0x28;
    if (sp58 == ACTOR_DK) {
        var_v0_401 = -0x1E;
    }
    M2C_FIELD(arg0, s16 *, 0) = (s16) (s32) ((f64) M2C_FIELD(arg0, s16 *, 0) + ((f64) (temp_f12_307 * (f32) var_v0_401) * (1.0 + ((f64) var_f0_392 * 0.05))));
    M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) & 0xFFF);
    if (arg2 != 0) {
        temp_f12_433 = gCurrentActorPointer->position.f[1];
        temp_f2_434 = gCurrentActorPointer->unkAC;
        if (temp_f12_433 < temp_f2_434) {
            gCurrentActorPointer->y_velocity += ((temp_f2_434 - temp_f12_433) * 3.0f) + 15.0f;
            temp_f0_452 = gCurrentActorPointer->y_velocity;
            if (temp_f0_452 > 0.0f) {
                var_f12_458 = temp_f0_452;
            } else {
                var_f12_458 = -temp_f0_452;
            }
            if (var_f12_458 > 20.0f) {
                gCurrentActorPointer->y_velocity = temp_f0_452 - (temp_f0_452 / 12.0f);
            }
        }
    }
    gCurrentActorPointer->y_velocity += gCurrentActorPointer->y_acceleration;
    if (M2C_FIELD(arg1, u8 *, 4) != 0) {
        M2C_FIELD(arg1, u8 *, 4) = 0U;
        if (sp47 != 0) {
            if (sp58 == ACTOR_DK) {
                gCurrentActorPointer->y_velocity = 200.0f;
            } else {
                gCurrentActorPointer->y_velocity = (f32) D_global_asm_8075033C;
            }
        } else if (sp46 != 0) {
            gCurrentActorPointer->y_velocity += 200.0f;
        }
    }
    temp_f0_512 = gCurrentActorPointer->terminal_velocity;
    if (gCurrentActorPointer->y_velocity < temp_f0_512) {
        gCurrentActorPointer->y_velocity = temp_f0_512;
    }
    func_global_asm_80665160(gCurrentActorPointer, gCurrentActorPointer->y_rotation, M2C_FIELD(arg0, s16 *, 0));
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    if (arg2 == 0) {
        temp_f2_535 = gCurrentActorPointer->unkAC;
        if (gCurrentActorPointer->position.f[1] < temp_f2_535) {
            gCurrentActorPointer->position.f[1] = temp_f2_535;
            gCurrentActorPointer->y_velocity = gCurrentActorPointer->y_acceleration;
        }
    }
    if (D_global_asm_807FBB64 & 0x2000) {
        func_race_8002F490(arg0);
    }
    if ((sp46 != 0) && !(gCurrentActorPointer->unk6C & 1)) {
        gCurrentActorPointer->y_velocity = -10.0f;
    }
    gCurrentActorPointer->y_rotation = (M2C_FIELD(arg0, s16 *, 0) + M2C_FIELD(arg0, s16 *, 2)) & 0xFFF;
}
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 unkC;
} Struct8068FF40_arg1;

typedef struct {
    u16 unk0;
    u16 unk2;
} Struct8068FF40_arg2;

void func_global_asm_8068FF40(u8 arg0, Struct8068FF40_arg1 *arg1, Struct8068FF40_arg2 *arg2) {
    f32 var_f0;
    f32 var_f2;
    AnimationStateUnk1C *temp_v1;

    temp_v1 = gCurrentActorPointer->animation_state->unk1C;
    if (arg0) {
        var_f0 = 500.0f;
        var_f2 = 0.0f;
    } else {
        var_f0 = 0.0f;
        var_f2 = arg1->unkC * (400.0 - (0.7 * gCurrentActorPointer->unkB8));
    }
    arg2->unk2 = func_global_asm_806CC190(arg2->unk2, var_f0, 5.0f);
    arg2->unk0 = func_global_asm_806CC190(arg2->unk0, (s32)var_f2 & 0xFFF, 3.0f);
    temp_v1->unk0 = -0x80;
    temp_v1->unk1 = 1;
    temp_v1->unk2 = arg2->unk2 * 0x10;
    temp_v1->unk4 = arg2->unk0 * 0x10;
    temp_v1->unk6 = 0;
    temp_v1[1].unk0 = 0;
}

void func_global_asm_80690058(Actor *arg0, s32 arg1) {
    arg0->animation_state->unk1C = malloc(arg1 * sizeof(AnimationStateUnk1C));
    func_global_asm_80611690(arg0->animation_state->unk1C);
}

void func_global_asm_80690094(Actor *arg0, Actor *player) {
    u8 sp37 = 0;
    PlayerAdditionalActorData *PaaD = player->PaaD;

    setAction(0x4C, arg0, PaaD->unk1A4);
    if (current_map == MAP_GALLEON_PUFFTOSS) {
        sp37 = 0x3C;
    }
    func_global_asm_80604CBC(arg0, 0x115, sp37, 1, 0, 0xFF, 1.0f, 0);
    func_global_asm_80604CBC(arg0, 0x116, sp37, 1, 1, 0xFF, 1.0f, 0);
    func_global_asm_80688370(arg0, 0, 1.0f);
    func_global_asm_8068842C(arg0, 0, -1);
    func_global_asm_80690058(arg0, 2);
    moveAndScaleActorToAnother(arg0, player, 0.15f);
}

typedef struct {
    f32 unk0;
    f32 unk4; // Used
} Struct80690190;

void func_global_asm_80690190(Struct80690190 *arg0, s32 arg1) {
    s16 temp_a1;

    temp_a1 = D_global_asm_80770628[gCurrentActorPointer->unk6E[0]];
    if (gCurrentActorPointer->y_position < (gCurrentActorPointer->unkAC + 4.0f)) {
        D_global_asm_80770B68[temp_a1] = (gCurrentActorPointer->unkB8 / 300.0) + 1.0;
        D_global_asm_80770BC0[temp_a1] = 1.0f;
    } else {
        D_global_asm_80770B68[temp_a1] = arg0->unk4 + 1.2;
        D_global_asm_80770BC0[temp_a1] = 5.0f;
    }
    temp_a1 = D_global_asm_80770628[gCurrentActorPointer->unk70];
    if (gCurrentActorPointer->y_position < (gCurrentActorPointer->unkAC + 4.0f)) {
        if (D_global_asm_80770BC0[temp_a1] == 0.0f) {
            D_global_asm_80770B68[temp_a1] = ((((u32)func_global_asm_806119A0() / 4294967295.0) * 0.05) + 0.975) * (0.2 + (gCurrentActorPointer->unkB8 / 300.0));
            D_global_asm_80770BC0[temp_a1] = 1.0f;
        }
    } else {
        D_global_asm_80770B68[temp_a1] = (arg0->unk4 * 1.5) + 0.2;
        D_global_asm_80770BC0[temp_a1] = 8.0f;
    }
}

void func_global_asm_806903BC(Actor *actor, RaceAdditionalActorData *arg1) {
    ExitData *exit;
    s16 angle;

    exit = getExitData(arg1->unk36);
    actor->x_position = exit->pos.x;
    actor->y_position = exit->pos.y;
    actor->z_position = exit->pos.z;
    angle = exit->angle * 16.06274605f;
    actor->y_rotation = angle;
    actor->unkEE = angle;
    arg1->unk0 = angle;
}

void func_global_asm_80690470(Actor *arg0) {
    PlayerAdditionalActorData *PaaD;
    RaceAdditionalActorData *RaaD;
    s32 pad;
    Actor *propeller;

    PaaD = arg0->PaaD;
    spawnActor(ACTOR_PROPELLER, 0xDA);
    propeller = gLastSpawnedActor;
    RaaD = propeller->RaaD;
    RaaD->unk28 = PaaD->unk1A4;
    func_global_asm_80690094(propeller, arg0);
    RaaD->unk35 = 0;
    RaaD->unk27 = 0;
    RaaD->unk0 = arg0->y_rotation;
    PaaD->vehicle_actor_pointer = propeller;
    propeller->object_properties_bitfield &= 0xFFFDFFFF;
}

typedef struct {
    u8 unk0[0x28 - 0x0];
    u8 unk28;
    u8 unk29[0x34 - 0x29];
    u8 unk34;
} AAD_global_asm_80690500;

typedef struct {
    u8 unk0[0xF3 - 0x0];
    u8 unkF3;
} AAD_global_asm_80690500_unk104;

typedef struct {
    s32 unk0;
} A178_80690500;

void func_global_asm_80690500(void) {
    AAD_global_asm_80690500 *aaD;
    Actor *player;
    PlayerAdditionalActorData *PaaD;
    A178_80690500 *a178;
    AAD_global_asm_80690500_unk104 *aaD_104;
    u8 sp4B;
    f32 x, y, z;

    aaD = gCurrentActorPointer->additional_actor_data;
    a178 = gCurrentActorPointer->unk178;
    player = character_change_array[aaD->unk28].playerPointer;
    PaaD = player->PaaD;
    aaD_104 = PaaD->unk104->additional_actor_data;
    sp4B = gCurrentActorPointer->unk6A & 1;
    aaD->unk34 = 2;
    func_global_asm_80690190(aaD, a178);
    if (is_cutscene_active == 0) {
        if (aaD_104->unkF3 != 4) {
            func_global_asm_8061C6A8(PaaD->unk104, gCurrentActorPointer, 4, 0x800, 0xA0, 0, 6, 0x12C, 0x8F, 0, 0.2f);
        }
    }
    func_global_asm_8068F72C(aaD, a178, 1, 1);
    func_global_asm_8068FF40(sp4B, aaD, a178);
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->y_acceleration = D_global_asm_80750300;
        gCurrentActorPointer->noclip_byte = 0x3C;
        setAction(0x4C, gCurrentActorPointer, PaaD->unk1A4);
    }
    if (func_global_asm_8061CB50() == 0 || (func_global_asm_8061CB50() != 0 && gPlayerPointer->unk6A & 0x100)) {
        getBonePosition(gCurrentActorPointer, 1, &x, &y, &z);
        createLight(x, y, z, 0.0f, 0.0f, 0.0f, 300.0f, 0, 0xFF, 0xFF, 0xFF);
        if (!isFlagSet(TEMPFLAG_GALLEON_PUFFTOSS_INTRO, FLAG_TYPE_TEMPORARY)) {
            if (func_global_asm_8061CB50() != 0) {
                if (gPlayerPointer->unk6A & 0x100) {
                    getBonePosition(gCurrentActorPointer, 2, &x, &y, &z);
                    func_global_asm_8070033C(x, y, z, 0.0f, 0.0f, 0.0f, 0.0f, 0xFF, 0xFF, 0xFF);
                }
            }
            if (func_global_asm_8061CB50() == 0) {
                gPlayerPointer->unk6A &= 0xFEFF;
            }
        }
    }
    renderActor(gCurrentActorPointer, 0);
}

void func_global_asm_806907B8(void) {
    renderActor(gCurrentActorPointer, 0);
}

void func_global_asm_806907E0(void) {
    D_global_asm_80750270 = 1;
}

void func_global_asm_806907F0(f32 x, f32 y, f32 z) {
    D_global_asm_807FC7B0 = x;
    D_global_asm_807FC7B4 = y;
    D_global_asm_807FC7B8 = z;
}

void func_global_asm_80690814(Actor *arg0, s32 arg1) {
    getBonePosition(arg0, arg1, &D_global_asm_807FC7B0, &D_global_asm_807FC7B4, &D_global_asm_807FC7B8);
}

void func_global_asm_8069084C(s16 arg0, s16 arg1, f32 arg2, s16 arg3, f32 arg4, f32 arg5, Actor *arg6) {
    s32 temp;
    s32 temp2;
    f32 sp28[6];

    sp28[0] = (arg3 / 4095.0) * TWO_PI;
    sp28[1] = arg4;
    sp28[2] = arg5;
    sp28[3] = arg2;
    sp28[4] = arg1;
    sp28[5] = D_global_asm_80750270;
    func_global_asm_806891D8(arg0, D_global_asm_807FC7B0, D_global_asm_807FC7B4, D_global_asm_807FC7B8, 0, arg2, arg6, &sp28);
    D_global_asm_80750270 = 0;
}

void func_global_asm_80690930(s16 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, Actor *arg8) {
    f32 sp2C;
    f32 sp28;
    f32 temp_f0_2;
    f32 temp_f14_2;
    f32 temp_f2_2;

    temp_f0_2 = sqrtf(((arg4 - D_global_asm_807FC7B0) * (arg4 - D_global_asm_807FC7B0)) + ((arg5 - D_global_asm_807FC7B4) * (arg5 - D_global_asm_807FC7B4)) + ((arg6 - D_global_asm_807FC7B8) * (arg6 - D_global_asm_807FC7B8)));
    temp_f2_2 = (arg4 - D_global_asm_807FC7B0);
    sp28 = arg5 - D_global_asm_807FC7B4;
    sp2C = temp_f0_2;
    func_global_asm_8069084C(arg1, arg2, arg3, arg0, sqrtf(((arg4 - D_global_asm_807FC7B0) * (arg4 - D_global_asm_807FC7B0)) + ((arg6 - D_global_asm_807FC7B8) * (arg6 - D_global_asm_807FC7B8))) / (sp2C / arg7), sp28 / (sp2C / arg7), arg8);
}

void func_global_asm_80690A28(s16 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, Actor *arg7) {
    func_global_asm_80690930(func_global_asm_80665DE0(arg3, arg5, D_global_asm_807FC7B0, D_global_asm_807FC7B8), arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}

void func_global_asm_80690AB0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, Actor *arg9) {
    s16 temp_t0;
    s16 temp_t6;
    s16 var_s0;

    var_s0 = func_global_asm_80665DE0(arg5, arg7, D_global_asm_807FC7B0, D_global_asm_807FC7B8);
    if (arg1 < func_global_asm_806CC14C(arg0, var_s0)) {
        temp_t0 = (arg0 - arg1) & 0xFFF;
        temp_t6 = (arg0 + arg1) & 0xFFF;
        if (func_global_asm_806CC14C(var_s0, temp_t0) < func_global_asm_806CC14C(var_s0, temp_t6)) {
            var_s0 = temp_t0;
        } else {
            var_s0 = temp_t6;
        }
    }
    func_global_asm_80690930(var_s0, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
}

void func_global_asm_80690BE8(s16 arg0, s16 arg1, f32 arg2, Actor *arg3, s32 boneIndex, f32 arg5, Actor *arg6) {
    f32 x, y, z;

    getBonePosition(arg3, boneIndex, &x, &y, &z);
    func_global_asm_80690A28(arg0, arg1, arg2, x, y, z, arg5, arg6);
}

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    u8 unk10;
    s8 unk11;
    s8 unk12;
    u8 unk13;
    f32 unk14;
    s32 unk18;
    s32 unk1C;
} GunProjectileAAD;

#if 1 // NMDRAFT func_global_asm_80690C60
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_936B0/func_global_asm_80690C60.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80690C60(u16 arg0, Actor *arg1, SpriteData *arg2, u8 arg3) {
    s32 sp78;
    s16 sp76;
    s16 sp70;
    s16 sp6E;
    s16 sp6C;
    f32 sp60;
    void *sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 temp_f0_121;
    f32 temp_f0_126;
    f32 temp_f2_122;
    f32 var_f0_172;
    f64 var_f8_161;
    s16 temp_t0_92;
    s16 temp_v0_78;
    s16 temp_v1_88;
    s32 temp_lo_87;
    u8 temp_t4_156;

    sp50 = arg1->AAD_as_array[0];
    if (!((f64) arg1->unkB8 < 0.1)) {
        if ((arg2 != NULL) && (M2C_FIELD(M2C_FIELD(M2C_FIELD(arg1->unk11C->AAD_as_array[0], void **, 0x104), void **, 0x174), u8 *, 0xF3) == 3)) {
            func_global_asm_8071498C(func_global_asm_8071D260);
            func_global_asm_80714950(0x32);
            drawSpriteAtPosition(arg2, M2C_FIELD(sp50, f32 *, 0x14), gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2]);
        }
        if (func_global_asm_80690F30(arg0, &sp78, (Actor **) arg1, 0, (s32) arg3, arg3 == 0, &sp4C, &sp48, &sp44) != 0) {
            temp_v0_78 = func_global_asm_80665DE0(sp4C, sp44, arg1->position.f[0], arg1->position.f[2]);
            sp76 = temp_v0_78;
            temp_lo_87 = func_global_asm_806CC14C(temp_v0_78, arg1->unkEE) / 10;
            temp_v1_88 = arg1->unkEE;
            temp_t0_92 = (temp_v1_88 + temp_lo_87) & 0xFFF;
            sp6E = (temp_v1_88 - temp_lo_87) & 0xFFF;
            sp70 = temp_t0_92;
            sp6C = func_global_asm_806CC14C(temp_t0_92, sp76);
            if (sp6C < func_global_asm_806CC14C(sp6E, sp76)) {
                arg1->unkEE = sp70;
            } else {
                arg1->unkEE = sp6E;
            }
            if (arg3 == 0) {
                temp_f0_121 = sp4C - arg1->position.f[0];
                temp_f2_122 = sp44 - arg1->position.f[2];
                temp_f0_126 = sqrtf((temp_f0_121 * temp_f0_121) + (temp_f2_122 * temp_f2_122));
                if (temp_f0_126 < 100.0f) {
                    M2C_FIELD(sp50, s32 *, 0x1C) = sp78;
                    if ((sp78 != 0) && (D_global_asm_807FBB64 & 0x04000000)) {
                        sp60 = temp_f0_126;
                        func_multiplayer_800268C0(0x80U);
                    }
                }
                if (sp78 != 0) {
                    temp_t4_156 = M2C_FIELD(sp78, u8 *, 0x15E);
                    var_f8_161 = (f64) temp_t4_156;
                    if ((s32) temp_t4_156 < 0) {
                        var_f8_161 += 4294967296.0;
                    }
                    var_f0_172 = (f32) (var_f8_161 * 0.5);
                } else {
                    var_f0_172 = 0.0f;
                }
                arg1->y_velocity = (((sp48 + var_f0_172) - arg1->position.f[1]) / (temp_f0_126 / (arg1->unkB8 * 0.025f))) / 0.025f;
            }
        } else if (M2C_FIELD(sp50, s32 *, 0x1C) != 0) {
            if (D_global_asm_807FBB64 & 0x04000000) {
                func_multiplayer_800268C0(4U);
            }
            M2C_FIELD(sp50, s32 *, 0x1C) = 0;
        }
    }
}
#endif

s32 func_global_asm_80690F30(u16, s32 *, Actor **, s32, s32, s32, f32 *, f32 *, f32 *);

/*
void func_global_asm_80690C60(u16 arg0, Actor *arg1, SpriteData *arg2, u8 arg3) {
    s32 sp7C;
    Actor *sp78;
    s16 temp_v0; // 76
    s16 sp74;
    s16 sp72;
    s16 temp_t0; // 70
    s16 sp6E;
    s16 sp6C;
    PlayerAdditionalActorData *PaaD;
    s32 sp64;
    f32 temp_f0_2; // 60
    CameraPaad *CaaD;
    f32 temp0;
    f32 var_f0;
    GunProjectileAAD *sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    s32 temp_lo;

    sp50 = arg1->AAD_as_array[0];
    if ((arg1->unkB8 < 0.1)) {
        return;
    }
    if (arg2) {
        PaaD = arg1->unk11C->PaaD;
        CaaD = PaaD->unk104->CaaD;
        if (CaaD->unkF3 == 3) {
            func_global_asm_8071498C(func_global_asm_8071D260);
            func_global_asm_80714950(0x32);
            drawSpriteAtPosition(arg2, sp50->unk14, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
        }
    }
    if (func_global_asm_80690F30(arg0, &sp78, arg1, 0, arg3, !arg3, &sp4C, &sp48, &sp44)) {
        temp_v0 = func_global_asm_80665DE0(sp4C, sp44, arg1->x_position, arg1->z_position);
        temp_lo = func_global_asm_806CC14C(temp_v0, arg1->unkEE) / 10;
        temp_t0 = (arg1->unkEE + temp_lo) & 0xFFF;
        sp6E = (arg1->unkEE - temp_lo) & 0xFFF;
        sp6C = func_global_asm_806CC14C(temp_t0, temp_v0);
        if (sp6C < func_global_asm_806CC14C(sp6E, temp_v0)) {
            arg1->unkEE = temp_t0;
        } else {
            arg1->unkEE = sp6E;
        }
        if (!arg3) {
            temp_f0_2 = sqrtf(SQ(sp4C - arg1->x_position) + SQ(sp44 - arg1->z_position));
            sp64 = sp78;
            if (temp_f0_2 < 100.0f) {
                sp50->unk1C = sp64;
                if (sp50->unk1C) {
                    if (D_global_asm_807FBB64 & 0x04000000) {
                        func_multiplayer_800268C0(0x80U);
                    }
                }
            }
            temp0 = temp_f0_2 / (arg1->unkB8 * 0.025f);
            if (sp78) {
                var_f0 = sp78->unk15E * 0.5;
            } else {
                var_f0 = 0.0f;
            }
            arg1->y_velocity = ((((sp48 + var_f0) - arg1->y_position) / temp0) / 0.025f);
        }
    } else if (sp50->unk1C != NULL) {
        if (D_global_asm_807FBB64 & 0x04000000) {
            func_multiplayer_800268C0(4U);
        }
        sp50->unk1C = NULL;
    }
}
*/

// Jumptable
#if 1 // NMDRAFT func_global_asm_80690F30
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_936B0/func_global_asm_80690F30.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s32 D_global_asm_80747D70;

s32 func_global_asm_80690F30(u16 arg0, s32 *arg1, Actor **arg2, s32 arg3, s32 arg4, s32 arg5, f32 *arg6, f32 *arg7, f32 *arg8) {
    f32 spBC;
    f32 spB8;
    f32 spB4;
    f32 spB0;
    f32 spAC;
    f32 spA8;
    f32 spA0;
    f32 sp9C;
    f32 sp98;
    f32 sp90;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp74;
    Actor *temp_s0_169;
    CharacterChange *temp_v0_82;
    GlobalASMStruct53 *var_s1_142;
    f32 temp_f0_122;
    f32 temp_f0_131;
    f32 temp_f0_186;
    f32 temp_f0_251;
    f32 temp_f0_263;
    f32 temp_f0_297;
    f32 temp_f0_362;
    f32 temp_f0_379;
    f32 temp_f0_391;
    f32 temp_f12_109;
    f32 temp_f12_268;
    f32 temp_f12_396;
    f32 temp_f14_272;
    f32 temp_f14_400;
    f32 temp_f18_121;
    f32 temp_f22_238;
    f32 temp_f22_366;
    f32 temp_f22_98;
    f32 temp_f24_367;
    f32 temp_f26_370;
    f32 temp_f28_358;
    f32 temp_f2_108;
    f32 temp_f2_125;
    f32 temp_f2_298;
    f32 temp_f30_363;
    f32 temp_f4_106;
    f32 var_f14_85;
    f32 var_f16_86;
    f32 var_f20_280;
    f32 var_f20_408;
    f32 var_f20_84;
    f32 var_f2_138;
    f32 var_f2_192;
    f32 var_f2_256;
    f32 var_f2_384;
    f64 var_f4_224;
    s16 temp_t5_342;
    s32 temp_t6_46;
    s32 temp_v1_334;
    s32 var_fp_64;
    s32 var_s0_338;
    s32 var_s2_150;
    s32 var_v0_446;
    u16 temp_v0_172;
    u8 temp_t1_218;
    u8 var_v1_203;
    void *temp_v0_341;

    temp_t6_46 = arg3 & 0xFF;
    var_fp_64 = 0;
    sp90 = 0.7f;
    if (temp_t6_46 != 0) {
        sp90 = 0.92f;
    }
    *arg1 = 0;
    if (temp_t6_46 != 0) {
        temp_v0_82 = &character_change_array[M2C_FIELD(M2C_FIELD(arg2, void **, 0x174), u8 *, 0x1A4)];
        var_f20_84 = temp_v0_82->look_at_at_x;
        var_f14_85 = temp_v0_82->look_at_at_y;
        var_f16_86 = temp_v0_82->look_at_at_z;
        sp88 = temp_v0_82->look_at_eye[0];
        sp84 = temp_v0_82->look_at_eye[1];
        sp80 = temp_v0_82->look_at_eye[2];
    } else {
        temp_f22_98 = M2C_FIELD(arg2, f32 *, 0xB8) * 0.025f;
        var_f20_84 = (func_global_asm_80612794(M2C_FIELD(arg2, s16 *, 0xEE)) * temp_f22_98) + M2C_FIELD(arg2, f32 *, 0x7C);
        temp_f4_106 = func_global_asm_80612790(M2C_FIELD(arg2, s16 *, 0xEE)) * temp_f22_98;
        temp_f2_108 = M2C_FIELD(arg2, f32 *, 0x84);
        temp_f12_109 = M2C_FIELD(arg2, f32 *, 0x80);
        sp80 = temp_f2_108;
        sp84 = temp_f12_109;
        sp88 = M2C_FIELD(arg2, f32 *, 0x7C);
        var_f16_86 = temp_f4_106 + temp_f2_108;
        var_f14_85 = temp_f12_109 + (M2C_FIELD(arg2, f32 *, 0xC0) * 0.025f);
    }
    temp_f18_121 = var_f20_84 - sp88;
    temp_f0_122 = var_f14_85 - sp84;
    spB4 = temp_f18_121;
    temp_f2_125 = var_f16_86 - sp80;
    spB8 = temp_f0_122;
    spBC = temp_f2_125;
    temp_f0_131 = sqrtf((temp_f2_125 * temp_f2_125) + ((temp_f18_121 * temp_f18_121) + (temp_f0_122 * temp_f0_122)));
    var_f2_138 = temp_f0_131;
    var_s1_142 = D_global_asm_807FB930;
    if ((f64) temp_f0_131 == 0.0) {
        var_f2_138 = 0.1f;
    }
    var_s2_150 = 0;
    spA0 = temp_f18_121 / var_f2_138;
    sp9C = spB8 / var_f2_138;
    sp98 = spBC / var_f2_138;
    if ((s32) D_global_asm_807FBB34 > 0) {
        do {
            temp_s0_169 = var_s1_142->unk0;
            if ((arg2 != temp_s0_169) && ((temp_v0_172 = temp_s0_169->interactable, ((temp_v0_172 & 2) == 0)) || (temp_s0_169->control_state != 0x37)) && (temp_v0_172 & arg0)) {
                if ((u8) arg4 != 0) {
                    temp_f0_186 = temp_s0_169->position.f[1];
                    if (sp84 < temp_f0_186) {
                        var_f2_192 = temp_f0_186 - sp84;
                    } else {
                        var_f2_192 = -(temp_f0_186 - sp84);
                    }
                    if (var_f2_192 < 30.0f) {
                        goto block_18;
                    }
                } else {
block_18:
                    var_v1_203 = 1;
                    if (temp_v0_172 & 1) {
                        var_v1_203 = character_change_array[M2C_FIELD(temp_s0_169->AAD_as_array[0], u8 *, 0x1A4)].does_player_exist;
                    }
                    if (var_v1_203 != 0) {
                        temp_t1_218 = temp_s0_169->unk15E;
                        var_f4_224 = (f64) temp_t1_218;
                        if ((s32) temp_t1_218 < 0) {
                            var_f4_224 += 4294967296.0;
                        }
                        temp_f22_238 = (f32) ((f64) temp_s0_169->position.f[1] + (var_f4_224 * 0.5)) - sp84;
                        spB4 = temp_s0_169->position.f[0] - sp88;
                        spB8 = temp_f22_238;
                        spBC = temp_s0_169->position.f[2] - sp80;
                        temp_f0_251 = sqrtf((spBC * spBC) + ((spB4 * spB4) + (spB8 * spB8)));
                        var_f2_256 = temp_f0_251;
                        if ((f64) temp_f0_251 == 0.0) {
                            var_f2_256 = 0.1f;
                        }
                        temp_f0_263 = spB4 / var_f2_256;
                        temp_f12_268 = spB8 / var_f2_256;
                        spA8 = temp_f0_263;
                        temp_f14_272 = spBC / var_f2_256;
                        spAC = temp_f12_268;
                        spB0 = temp_f14_272;
                        var_f20_280 = (temp_f14_272 * sp98) + ((temp_f0_263 * spA0) + (temp_f12_268 * sp9C));
                        if ((f64) var_f20_280 < 0.0) {
                            var_f20_280 = 0.0f;
                        }
                        if (sp90 < var_f20_280) {
                            temp_f0_297 = temp_s0_169->position.f[0] - sp88;
                            temp_f2_298 = temp_s0_169->position.f[2] - sp80;
                            if (sqrtf((temp_f0_297 * temp_f0_297) + (temp_f22_238 * temp_f22_238) + (temp_f2_298 * temp_f2_298)) < 1000.0f) {
                                sp90 = var_f20_280;
                                *arg1 = (s32) temp_s0_169;
                                var_fp_64 = 1;
                                *arg6 = temp_s0_169->position.f[0];
                                *arg7 = temp_s0_169->position.f[1];
                                *arg8 = temp_s0_169->position.f[2];
                            }
                        }
                    }
                }
            }
            var_s2_150 += 1;
            var_s1_142 += 8;
        } while (var_s2_150 < (s32) D_global_asm_807FBB34);
    }
    if ((u8) arg5 != 0) {
        temp_v1_334 = D_global_asm_80747D70;
        var_s0_338 = 0;
        if (temp_v1_334 > 0) {
            do {
                temp_v0_341 = D_global_asm_807F6000 + var_s0_338;
                temp_t5_342 = M2C_FIELD(temp_v0_341, s16 *, 0x84);
                switch (temp_t5_342) {
                case 0x125:
                case 0x126:
                case 0x127:
                case 0x128:
                case 0x129:
                    temp_f28_358 = M2C_FIELD(temp_v0_341, f32 *, 0);
                    temp_f0_362 = M2C_FIELD(temp_v0_341, f32 *, 8);
                    temp_f30_363 = (f32) ((f64) M2C_FIELD(temp_v0_341, f32 *, 4) + 10.0);
                    sp74 = temp_f0_362;
                    temp_f22_366 = temp_f28_358 - sp88;
                    temp_f24_367 = temp_f30_363 - sp84;
                    spB4 = temp_f22_366;
                    temp_f26_370 = temp_f0_362 - sp80;
                    spB8 = temp_f24_367;
                    spBC = temp_f26_370;
                    temp_f0_379 = sqrtf((spBC * spBC) + ((spB4 * spB4) + (spB8 * spB8)));
                    var_f2_384 = temp_f0_379;
                    if ((f64) temp_f0_379 == 0.0) {
                        var_f2_384 = 0.1f;
                    }
                    temp_f0_391 = spB4 / var_f2_384;
                    temp_f12_396 = spB8 / var_f2_384;
                    spA8 = temp_f0_391;
                    temp_f14_400 = spBC / var_f2_384;
                    spAC = temp_f12_396;
                    spB0 = temp_f14_400;
                    var_f20_408 = (temp_f14_400 * sp98) + ((temp_f0_391 * spA0) + (temp_f12_396 * sp9C));
                    if ((f64) var_f20_408 < 0.0) {
                        var_f20_408 = 0.0f;
                    }
                    if ((sp90 < var_f20_408) && (sqrtf((temp_f22_366 * temp_f22_366) + (temp_f24_367 * temp_f24_367) + (temp_f26_370 * temp_f26_370)) < 800.0f)) {
                        sp90 = var_f20_408;
                        *arg1 = 0;
                        *arg6 = temp_f28_358;
                        *arg7 = temp_f30_363;
                        var_fp_64 = 1;
                        *arg8 = sp74;
                    }
                    var_v0_446 = D_global_asm_80747D70 * 9;
                    break;
                default:
                    var_v0_446 = temp_v1_334 * 9;
                    break;
                }
                var_s0_338 += 0x90;
            } while (var_s0_338 < (var_v0_446 * 0x10));
        }
    }
    return var_fp_64;
}
#endif

void func_global_asm_806915B0(void) {
    f32 randomZ, randomY, randomX;
    s32 i;
    s32 max;

    if (D_global_asm_80750AD0 != 0) {
        max = 3;
    } else {
        max = 6;
    }
    for (i = 0; i < max; i++) {
        randomX = ((((func_global_asm_806119A0()) / 10000U) % 200) / 5.0) - 20.0;
        randomY = ((((func_global_asm_806119A0()) / 10000U) % 200) / 5.0) - 20.0;
        randomZ = ((((func_global_asm_806119A0()) / 10000U) % 200) / 5.0) - 20.0;
        func_global_asm_807149B8(1);
        changeActorColor(0x8C, 0x8C, 0x8C, 0x64);
        func_global_asm_80714950(i * -0x14);
        func_global_asm_80714998(3);
        func_global_asm_8071498C(func_global_asm_80717D4C);
        drawSpriteAtPosition(
            &D_global_asm_8071FFA0,
            2.0f,
            gCurrentActorPointer->x_position +         randomX,
            gCurrentActorPointer->y_position + 42.0f + randomY,
            gCurrentActorPointer->z_position +         randomZ
        );
    }
}

void func_global_asm_80691830(s16 modelIndex, f32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    spawnActor(ACTOR_BOSS_SHOCKWAVE, modelIndex);
    moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentActorPointer, arg1);
    gLastSpawnedActor->unkF0 = modelIndex;
    gLastSpawnedActor->unk16A = arg2;
    gLastSpawnedActor->unk16B = arg3;
    gLastSpawnedActor->unk16C = arg4;
    gLastSpawnedActor->unk15F = arg5;
    gLastSpawnedActor->unk168 = 1;
    gLastSpawnedActor->unk160 = arg6;
    if (arg7 != 0.0f) {
        func_global_asm_80661520(gCurrentActorPointer->x_position, gCurrentActorPointer->z_position, arg7, 2.0f, arg8, arg9);
    }
    func_global_asm_8061F0B0(D_global_asm_807F5D10, 0x50, 0x14);
}

// TODO: Add to AAD union
typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s8 unk10;
    s8 unk11;
} TempAAD2;

void func_global_asm_80691930(u8 arg0, u8 arg1, f32 arg2, f32 arg3, u8 arg4, u8 arg5) {
    TempAAD2 *temp_v0;

    spawnActor(ACTOR_BOSS_DOGADON_SHOCKWAVE, 0);
    moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentActorPointer, 0.15f);
    temp_v0 = gLastSpawnedActor->additional_actor_data;
    temp_v0->unk11 = arg0;
    temp_v0->unk8 = arg2;
    temp_v0->unkC = arg3;
    temp_v0->unk0 = arg1;
    gLastSpawnedActor->y_position = gCurrentActorPointer->unkA8;
    gLastSpawnedActor->unk15F = arg4;
    gLastSpawnedActor->unk168 = arg5;
}

#if 1 // NMDRAFT func_global_asm_806919E0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_936B0/func_global_asm_806919E0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_806919E0(void *arg0) {
    f32 sp64;
    f32 sp48;                                       /* compiler-managed */
    Actor *temp_s0_28;
    Actor *temp_s0_393;
    Actor *temp_s0_448;
    Actor *temp_v0_77;
    f32 temp_f0_138;
    f32 temp_f0_405;
    f32 temp_f0_41;
    f32 temp_f2_408;
    f32 temp_f2_414;
    f64 var_f0_244;
    s32 var_s1_484;
    u32 temp_t5_98;
    u32 var_v0_132;
    u8 temp_v0_257;
    u8 temp_v0_294;
    u8 temp_v0_297;
    void *temp_s3_33;

    temp_s0_28 = gCurrentActorPointer;
    temp_s3_33 = temp_s0_28->AAD_as_array[0];
    sp64 = temp_s0_28->unk124->unkC;
    if (!(temp_s0_28->object_properties_bitfield & 0x10)) {
        temp_f0_41 = temp_s0_28->position.f[1];
        temp_s0_28->unk9C = temp_f0_41;
        gCurrentActorPointer->unkA0 = temp_f0_41;
        gCurrentActorPointer->unk6E[0] = -2;
        gCurrentActorPointer->unk6A &= ~1;
        gCurrentActorPointer->unkEE = (s16) (s32) ((gCurrentActorPointer->unk124->unk0 / 6.2831855f) * 4095.0f);
        gCurrentActorPointer->y_rotation = gCurrentActorPointer->unkEE;
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unk124->unk4;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        temp_v0_77 = gCurrentActorPointer->unk11C;
        if ((temp_v0_77 != NULL) && (temp_v0_77->unk58 == ACTOR_CONTROLLER_GETOUT)) {
            gCurrentActorPointer->noclip_byte = 0x24;
        } else {
            gCurrentActorPointer->noclip_byte = 0x3C;
        }
        temp_t5_98 = (u32) gCurrentActorPointer->unk124->unk10;
        M2C_FIELD(temp_s3_33, u8 *, 0x13) = (u8) temp_t5_98;
        if (temp_t5_98 & 0xFF) {
            var_v0_132 = 0xC8;
        } else {
            var_v0_132 = 0x3C;
        }
        temp_f0_138 = (f32) var_v0_132;
        sp48 = temp_f0_138;
        func_global_asm_8066EB40(gCurrentActorPointer, temp_f0_138);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 35.0f, -1);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, sp48, -1);
        func_global_asm_8066E854(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(1U);
        func_global_asm_807149A8(0x3E8);
        func_global_asm_80714A28(4U);
        func_global_asm_80714C08(arg0, sp64, gCurrentActorPointer, 1, 2U);
        if ((s32) M2C_FIELD(temp_s3_33, u8 *, 0x13) >= 0xB) {
            gCurrentActorPointer->unk132 = 2;
        }
        M2C_FIELD(temp_s3_33, u32 *, 0) = (u32) D_global_asm_8076A068;
        if (M2C_FIELD(temp_s3_33, u8 *, 0x13) == 5) {
            M2C_FIELD(temp_s3_33, u32 *, 0) = (u32) ((D_global_asm_8076A068 - D_global_asm_80750344) + 0x1E);
        }
        M2C_FIELD(temp_s3_33, u8 *, 0x12) = 0U;
        gCurrentActorPointer->object_properties_bitfield |= 0x80000;
        gCurrentActorPointer->unkEC = 0;
    }
    func_global_asm_8067ACB4(temp_s0_28);
    func_global_asm_806651FC(gCurrentActorPointer);
    if (gCurrentActorPointer->noclip_byte & 8) {
        if (M2C_FIELD(temp_s3_33, u8 *, 0x13) != 0) {
            var_f0_244 = (f64) sp64 * 6.0 * 4.0;
        } else {
            var_f0_244 = 0.0;
        }
        func_global_asm_80665564(gCurrentActorPointer, (f32) var_f0_244);
    }
    temp_v0_257 = M2C_FIELD(temp_s3_33, u8 *, 0x13);
    if ((s32) temp_v0_257 >= 0xA) {
        if (temp_v0_257 == 0x1E) {
            func_global_asm_8065D244(3U);
        }
        func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0x1E, 0x1E, 1U, 0x320, 0x78U, 0, 1.0f);
        if (gCurrentActorPointer->unk6A & 1) {
            temp_v0_294 = M2C_FIELD(temp_s3_33, u8 *, 0x12);
            if (temp_v0_294 == 0) {
                temp_v0_297 = M2C_FIELD(temp_s3_33, u8 *, 0x13);
                switch (temp_v0_297) {              /* irregular */
                case 11:
                    func_global_asm_80691930(0U, 0U, 5.0f, 2.0f, 1U, 0U);
                    break;
                case 20:
                    func_global_asm_80691930(1U, 7U, 5.0f, 3.0f, 0xC8U, 0x20U);
                    break;
                }
                func_global_asm_8061F0B0(D_global_asm_807F5D10, 0xAU, 0x14U);
                M2C_FIELD(temp_s3_33, u8 *, 0x12) = 2U;
            } else {
                M2C_FIELD(temp_s3_33, u8 *, 0x12) = (u8) (temp_v0_294 - 1);
            }
        }
    } else {
        func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0xE, 0xE, 1U, 0x78, 0x78U, 0, 1.0f);
        if ((gCurrentActorPointer->unk6A & 1) && (M2C_FIELD(temp_s3_33, u8 *, 0x12) == 0) && (gCurrentActorPointer->noclip_byte & 8)) {
            M2C_FIELD(temp_s3_33, u8 *, 0x12) = 0xAU;
        }
        if (M2C_FIELD(temp_s3_33, u8 *, 0x12) != 0) {
            func_global_asm_807149B8(1U);
            func_global_asm_807149FC(1);
            func_global_asm_8071498C(func_global_asm_8071BB14);
            drawSpriteAtPosition(&D_global_asm_80720340, gCurrentActorPointer->unk124->unkC, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2]);
            M2C_FIELD(temp_s3_33, u8 *, 0x12) = (u8) (M2C_FIELD(temp_s3_33, u8 *, 0x12) - 1);
        }
    }
    temp_s0_393 = gCurrentActorPointer;
    if (temp_s0_393->unkEC == 0) {
        temp_f0_405 = temp_s0_393->position.f[0] - character_change_array->look_at_eye[0];
        temp_f2_408 = temp_s0_393->position.f[1] - character_change_array->look_at_eye[1];
        temp_f2_414 = temp_s0_393->position.f[2] - character_change_array->look_at_eye[2];
        if (((temp_f2_414 * temp_f2_414) + ((temp_f2_408 * temp_f2_408) + (temp_f0_405 * temp_f0_405))) < 20000.0f) {
            playSoundAtActorPosition(temp_s0_393, 0x128, 0xFFU, 0x7F, 0U);
            gCurrentActorPointer->unkEC += 1;
        }
    }
    if ((temp_s0_393->unkFC != 0) || (M2C_FIELD(temp_s3_33, u8 *, 0x12) == 1) || (D_global_asm_807FBB85 != 0)) {
        func_global_asm_807149B8(1U);
        func_global_asm_807149FC(1);
        temp_s0_448 = gCurrentActorPointer;
        if ((temp_s0_448->unk58 != ACTOR_BOSS_PROJECTILE_FIREBALL_2) && (M2C_FIELD(temp_s3_33, u8 *, 0x13) != 0x63)) {
            func_global_asm_80714950(0x100FA);
            func_global_asm_8071498C(func_global_asm_8071A8B0);
        }
        drawSpriteAtPosition(&D_global_asm_80720340, (f32) (2.0 * (f64) temp_s0_448->unk124->unkC), temp_s0_448->position.f[0], temp_s0_448->position.f[1], temp_s0_448->position.f[2]);
        var_s1_484 = -0x12C;
        if ((s32) M2C_FIELD(temp_s3_33, u8 *, 0x13) < 0xA) {
            sp48 = func_global_asm_8071BC80;
            do {
                func_global_asm_807149B8(1U);
                func_global_asm_807149FC(2);
                func_global_asm_80714950((s32) (gCurrentActorPointer->unkEE + var_s1_484) % 4095);
                func_global_asm_8071498C(sp48);
                drawSpriteAtPosition(&D_global_asm_8072038C, (f32) ((f64) gCurrentActorPointer->unk124->unkC * 0.5), gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2]);
                var_s1_484 += 0x32;
            } while (var_s1_484 != 0x12C);
        }
        playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0xF6, 0xFFU, 0x7F, 0x1EU, 0x1EU, 0.7f, 0U);
        deleteActor(gCurrentActorPointer);
    }
    if ((u32) (M2C_FIELD(temp_s3_33, u32 *, 0) + D_global_asm_80750344) < (u32) D_global_asm_8076A068) {
        deleteActor(gCurrentActorPointer);
    }
}
#endif

typedef struct {
    s32 unk0;
    u8 unk4[0x12 - 0x4];
    u8 unk12;
    u8 unk13;
} AAD_global_asm_806921DC;

void func_global_asm_806921DC(u8 arg0) {
    AAD_global_asm_806921DC *sp2C;

    sp2C = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk6E[0] = -2;
        gCurrentActorPointer->unk6A &= ~1;
        gCurrentActorPointer->unkEE = (gCurrentActorPointer->unk124->unk0 / MATH_2PI_F) * 4095.0f;
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unk124->unk4;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_8066EB40(gCurrentActorPointer, 40.0f);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 30.0f, -1);
        func_global_asm_8066E854(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
        func_global_asm_807149FC(1);
        func_global_asm_80714998(2);
        func_global_asm_807149B8(1);
        func_global_asm_8071498C(func_global_asm_8071C914);
        func_global_asm_80714950(RandClamp(360));
        func_global_asm_807149A8(2000);
        switch (arg0) {
            case 0:
                changeActorColor(0xFF, 0xD7, 0x58, 0xFF);
                func_global_asm_80714C08(&D_global_asm_80720120, gCurrentActorPointer->unk124->unkC, gCurrentActorPointer, 1, 2);
                break;
            case 1:
                changeActorColor(0xC8, 0xC8, 0xFA, 0x9B);
                func_global_asm_80714C08(&D_global_asm_80720BE8, gCurrentActorPointer->unk124->unkC, gCurrentActorPointer, 1, 2);
                break;
        }
        sp2C->unk13 = gCurrentActorPointer->unk124->unk10;
        sp2C->unk0 = D_global_asm_8076A068;
        sp2C->unk12 = 0;
        gCurrentActorPointer->object_properties_bitfield |= 0x80000;
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 4.0f);
    if ((gCurrentActorPointer->unk6A & 1)
        || (gCurrentActorPointer->unkFC != 0)
        || (D_global_asm_807FBB85 != 0)
        || (sp2C->unk0 + 0x18) < D_global_asm_8076A068) {
        deleteActor(gCurrentActorPointer);
    }
}

void func_global_asm_80692500(void) {
    func_global_asm_806921DC(0);
}

void func_global_asm_80692520(void) {
    func_global_asm_806921DC(1);
}

void func_global_asm_80692540(void) {
    func_global_asm_806919E0(&D_global_asm_807201D4);
}

void func_global_asm_80692564(void) {
    func_global_asm_806919E0(&D_global_asm_807201D4);
}

void func_global_asm_80692588(void) {
    func_global_asm_806919E0(&D_global_asm_807201D4);
}

void func_global_asm_806925AC(void) {
    AnotherAdditionalActorData *sp1C;

    sp1C = gCurrentActorPointer->AaaD;
    func_global_asm_806919E0(&D_global_asm_807201D4);
    if (sp1C->unk13 == 1) {
        gCurrentActorPointer->y_velocity += D_global_asm_807502E4;
        if (gCurrentActorPointer->y_velocity < D_global_asm_807502D0) {
            gCurrentActorPointer->y_velocity = D_global_asm_807502D0;
        }
    }
}

typedef struct {
    s32 unk0;
} AAD_global_asm_80692640;

void func_global_asm_80692640(void) {
    AAD_global_asm_80692640 *aaD;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk6A &= 0xFFFE;
        gCurrentActorPointer->unkEE = (gCurrentActorPointer->unk124->unk0 / MATH_2PI_F) * 4095.0f;
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unk124->unk4;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_8066EB40(gCurrentActorPointer, 50.0f);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 40.0f, -1);
        func_global_asm_8066E854(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(1);
        func_global_asm_80714C08(&D_global_asm_80720020, gCurrentActorPointer->unk124->unkC, gCurrentActorPointer, 1, 2);
        aaD->unk0 = D_global_asm_8076A068;
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0xA, 0xA, 1, 0x96, 0x78, 0, 1.0f);
    if (gCurrentActorPointer->unkFC != 0
        || (gCurrentActorPointer->unk6A & 1)
        || D_global_asm_807FBB70.unk15 != 0
        || D_global_asm_807FBB70.unk200 == 9) {
        if (gCurrentActorPointer->unk11C == NULL
        || (gCurrentActorPointer->unk11C->unk58 != ACTOR_TTT_GUN)
        || (gCurrentActorPointer->unk11C->unk58 == ACTOR_TTT_GUN && (gCurrentActorPointer->unkFC != 0 || (gCurrentActorPointer->unk6A & 1)))) {
            func_global_asm_807149B8(0);
            func_global_asm_807149FC(1);
            func_global_asm_8071498C(func_global_asm_8071D260);
            func_global_asm_80714950(0xC);
            drawSpriteAtPosition(&D_global_asm_807202D0, 0.75f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
        }
        playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x61, 0xFF, 0x7F, 0x1E, 0, 0.0f, 0);
        deleteActor(gCurrentActorPointer);
    }
    if ((aaD->unk0 + D_global_asm_80750344) < D_global_asm_8076A068) {
        deleteActor(gCurrentActorPointer);
    }
}

void func_global_asm_80690C60(u16 arg0, Actor *arg1, SpriteData *arg2, u8 arg3);

extern s16 D_global_asm_8075035C;
extern s16 D_global_asm_80750370;
extern u8 D_global_asm_80750AD0;
extern u32 D_global_asm_8076A068;
extern u8 D_global_asm_807FBB85;
extern s16 D_global_asm_80750358;
extern s16 D_global_asm_8075036C;

extern s16 D_global_asm_80750350;
extern s16 D_global_asm_80750364;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    f32 unk14;
    s32 unk18;
    s32 unk1C;
} AAD_80692940;

void func_global_asm_80692940(void) {
    AAD_80692940 *aaD;
    s32 i;
    s32 sp3C;
    u16 var_a0;
    u8 var_v0_2;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk6A &= 0xFFFE;
        gCurrentActorPointer->unkEE = (gCurrentActorPointer->unk124->unk0 / MATH_2PI_F) * 4095.0f;
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unk124->unk4;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_8066EB40(gCurrentActorPointer, 50.0f);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 40.0f, -1);
        func_global_asm_8066E854(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(1);
        func_global_asm_80714A28(4);
        func_global_asm_80714C08(&D_global_asm_807200A0, gCurrentActorPointer->unk124->unkC, gCurrentActorPointer, 1, 2);
        aaD->unk14 = gCurrentActorPointer->unk124->unkC;
        aaD->unk0 = D_global_asm_8076A068;
        gCurrentActorPointer->object_properties_bitfield |= 0x01080000;
        gCurrentActorPointer->unk16E = 0x3C;
        gCurrentActorPointer->unk16F = 0x3C;
        aaD->unk13 = gCurrentActorPointer->unk124->unk10;
        aaD->unk1C = 0;
    }
    sp3C = D_global_asm_80750350;
    if (aaD->unk13 & 2) {
        var_a0 = 2;
        if (cc_number_of_players >= 2) {
            var_a0 = 3;
        }
        func_global_asm_80690C60(var_a0, gCurrentActorPointer, &D_global_asm_807200A0, 0);
    }
    if (aaD->unk13 & 4) {
        sp3C = D_global_asm_80750364;
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    if (current_map == MAP_KROOL_FIGHT_DIDDY_PHASE) {
        gCurrentActorPointer->unkFA = 0x2328;
        var_v0_2 = gCurrentActorPointer->unkFC != 0 && func_global_asm_806725A0(gCurrentActorPointer, gCurrentActorPointer->unkEE) == 0;
    } else {
        var_v0_2 = gCurrentActorPointer->unkFD;
    }
    if ((var_v0_2 != 0) || (func_global_asm_80665558() != 0) || ((gCurrentActorPointer->unk6A & 1) && (func_global_asm_8066641C() == 1)) || (D_global_asm_807FBB85 != 0) || ((gCurrentActorPointer->unk124->unk14 != 0.0f) && ((aaD->unk0 + 1) < D_global_asm_8076A068))) {
        func_global_asm_807149B8(1);
        func_global_asm_80714950(0x1006E);
        func_global_asm_8071498C(func_global_asm_8071A8B0);
        drawSpriteAtPosition(&D_global_asm_8071FB34, 0.45f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
        playSoundAtActorPosition(gCurrentActorPointer, 0x8D, 0xFF, 0x7F, 0x1E);
        deleteActor(gCurrentActorPointer);
        if (D_global_asm_80750AD0 == 0) {
            for (i = 0; i != 0xC; i += 2) {
                func_global_asm_807149B8(1);
                func_global_asm_80714950(i + 0x0B000000);
                func_global_asm_8071498C(func_global_asm_8071ABDC);
                drawSpriteAtPosition(&D_global_asm_807200EC, 0.35f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
            }
        }
    }
    if (cc_number_of_players >= 2) {
        sp3C = sp3C * 1.4f;
    }
    if (current_map == MAP_AZTEC_TINY_TEMPLE) {
        sp3C *= 1.2;
    }
    if ((aaD->unk0 + sp3C) < D_global_asm_8076A068) {
        deleteActor(gCurrentActorPointer);
    }
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    f32 unk14;
    s32 unk18;
    s32 unk1C;
} AAD_80692E50;

void func_global_asm_80692E50(void) {
    AAD_80692E50 *aaD;
    u16 var_a0;
    s32 sp3C;
    s32 i;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk6A &= 0xFFFE;
        gCurrentActorPointer->unkEE = (gCurrentActorPointer->unk124->unk0 / MATH_2PI_F) * 4095.0f;
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unk124->unk4;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_8066EB40(gCurrentActorPointer, 60.0f);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 50.0f, -1);
        func_global_asm_8066E854(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(1);
        func_global_asm_80714A28(4);
        func_global_asm_80714C08(&D_global_asm_8072029C, gCurrentActorPointer->unk124->unkC, gCurrentActorPointer, 1, 2);
        aaD->unk14 = gCurrentActorPointer->unk124->unkC;
        aaD->unk0 = D_global_asm_8076A068;
        gCurrentActorPointer->object_properties_bitfield |= 0x01080000;
        gCurrentActorPointer->unk16E = 0x3C;
        gCurrentActorPointer->unk16F = 0x3C;
        aaD->unk13 = gCurrentActorPointer->unk124->unk10;
        aaD->unk1C = 0;
    }
    sp3C = D_global_asm_8075035C;
    if (aaD->unk13 & 2) {
        var_a0 = 2;
        if (cc_number_of_players >= 2) {
            var_a0 = 3;
        }
        func_global_asm_80690C60(var_a0, gCurrentActorPointer, &D_global_asm_8072029C, 0);
    }
    if (aaD->unk13 & 4) {
        sp3C = D_global_asm_80750370;
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    if ((gCurrentActorPointer->unkFD != 0) || (func_global_asm_80665558() != 0) || ((gCurrentActorPointer->unk6A & 1) && (func_global_asm_8066641C() == 1)) || (D_global_asm_807FBB85 != 0) || ((gCurrentActorPointer->unk124->unk14 != 0.0f) && ((aaD->unk0 + 1) < D_global_asm_8076A068))) {
        if (D_global_asm_80750AD0 == 0) {
            for (i = 0; i != 0xC; i += 2) {
                func_global_asm_807149B8(1);
                func_global_asm_80714950(i + 0x05000000);
                func_global_asm_80714998(1);
                func_global_asm_8071498C(func_global_asm_8071ABDC);
                drawSpriteAtPosition(&D_global_asm_80720BA0, 0.35f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
            }
        }
        playSoundAtActorPosition(gCurrentActorPointer, 0x91, 0xFF, 0x7F, 0x1E);
        deleteActor(gCurrentActorPointer);
    }
    if (cc_number_of_players >= 2) {
        sp3C *= 1.4f;
    }
    if ((aaD->unk0 + sp3C) < D_global_asm_8076A068) {
        deleteActor(gCurrentActorPointer);
    }
}

void func_global_asm_8069329C(void) {
    s32 i;

    func_global_asm_807149B8(1);
    func_global_asm_80714950(0x1006E);
    func_global_asm_8071498C(func_global_asm_8071A8B0);
    drawSpriteAtPosition(&D_global_asm_80720120, 2.0f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 22.0f, gCurrentActorPointer->z_position);
    for (i = 0; i < cc_number_of_players; i++) {
        func_global_asm_8061EF4C(character_change_array[i].playerPointer->PaaD->unk104, 7, 0x16, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 200.0f, 400.0f);
    }
    func_global_asm_806915B0();
    if (D_global_asm_80750AD0 == 0) {
        for (i = 0; i < 0xC; i++) {
            func_global_asm_807149B8(1);
            func_global_asm_80714950(i + 0x0B010000);
            func_global_asm_8071498C(func_global_asm_8071ABDC);
            drawSpriteAtPosition(&D_global_asm_807200EC, 0.35f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
        }
    }
    playSoundAtActorPosition(gCurrentActorPointer, 0xF6, 0xFF, 0x7F, 0x1E);
}

#if 1 // NMDRAFT func_global_asm_8069346C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_936B0/func_global_asm_8069346C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s16 D_global_asm_80750348;
extern s16 D_global_asm_8075034C;

void func_global_asm_8069346C(void) {
    void *sp64;
    f32 sp5C;
    void (*sp48)(Struct80717D84 *, s8 *);
    f64 sp40;
    f32 sp3C;
    Actor *temp_s1_24;
    Actor *temp_s1_362;
    f32 temp_f0_365;
    f32 temp_f0_409;
    f32 temp_f0_433;
    f64 temp_f0_50;
    s16 temp_v0_317;
    s16 var_a1_327;
    s32 temp_t2_374;
    s32 var_s0_32;
    s32 var_s0_592;
    s32 var_s0_619;
    s32 var_v1_376;
    u16 var_a0_291;
    u32 temp_v1_235;
    u8 temp_v0_382;
    u8 temp_v1_670;
    u8 var_v0_167;
    void (*var_v0_620)(Struct80717D84 *, s8 *);

    temp_s1_24 = gCurrentActorPointer;
    sp64 = temp_s1_24->AAD_as_array[0];
    var_s0_32 = 0;
    sp5C = temp_s1_24->unk124->unkC * 2.5f;
    if (!(temp_s1_24->object_properties_bitfield & 0x10)) {
        playSoundAtActorPosition(temp_s1_24, 0xF4, 0xFFU, 0x7F, 5U);
        temp_f0_50 = (f64) sp5C;
        gCurrentActorPointer->unk6A &= 0xFFFE;
        gCurrentActorPointer->unkEE = (s16) (s32) ((gCurrentActorPointer->unk124->unk0 / 6.2831855f) * 4095.0f);
        gCurrentActorPointer->unkB8 = (f32) ((f64) (gCurrentActorPointer->unk124->unk4 / 4.0f) * 2.6);
        gCurrentActorPointer->unkB8 *= sp5C;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        gCurrentActorPointer->noclip_byte = 0x3C;
        sp40 = temp_f0_50;
        func_global_asm_8066EB40(gCurrentActorPointer, (f32) (temp_f0_50 * 60.0));
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, (f32) (temp_f0_50 * 50.0), -1);
        func_global_asm_8066E854(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
        M2C_FIELD(sp64, u8 *, 0x13) = (u8) (u32) gCurrentActorPointer->unk124->unk10;
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(1U);
        var_v0_167 = M2C_FIELD(sp64, u8 *, 0x13);
        M2C_FIELD(sp64, u32 *, 0) = (u32) D_global_asm_8076A068;
        if ((s32) var_v0_167 >= 0xCA) {
            func_global_asm_80714950(0xA);
            func_global_asm_8071498C(func_global_asm_8071A8B0);
            var_v0_167 = M2C_FIELD(sp64, u8 *, 0x13);
        }
        if ((s32) var_v0_167 >= 0xCB) {
            gCurrentActorPointer->y_velocity = 250.0f * sp5C;
            M2C_FIELD(sp64, u32 *, 0) = (u32) (M2C_FIELD(sp64, u32 *, 0) - (D_global_asm_80750348 - D_global_asm_8075034C));
        } else {
            gCurrentActorPointer->y_velocity = 200.0f * sp5C;
        }
        func_global_asm_80714C08(&D_global_asm_80720268, gCurrentActorPointer->unk124->unkC, gCurrentActorPointer, 1, 2U);
        M2C_FIELD(sp64, u8 *, 4) = 0U;
        gCurrentActorPointer->object_properties_bitfield |= 0x01080000;
        gCurrentActorPointer->unkFA = 0x2328;
        temp_v1_235 = (u32) (60.0f * sp5C);
        gCurrentActorPointer->unk16E = (u8) temp_v1_235;
        gCurrentActorPointer->unk16F = (u8) temp_v1_235;
        M2C_FIELD(sp64, s32 *, 0x1C) = 0;
        M2C_FIELD(sp64, u8 *, 0x20) = 0U;
    }
    if ((u32) (M2C_FIELD(sp64, u32 *, 0) + 5) < (u32) D_global_asm_8076A068) {
        temp_s1_24->object_properties_bitfield &= 0xFFF7FFFF;
    }
    var_a0_291 = 2;
    if ((s32) cc_number_of_players >= 2) {
        var_a0_291 = 3;
    }
    func_global_asm_80690C60(var_a0_291, temp_s1_24, NULL, 1U);
    func_global_asm_8067ACB4(gCurrentActorPointer);
    if ((gCurrentActorPointer->unkFC != 0) && (func_global_asm_806725A0(gCurrentActorPointer, gCurrentActorPointer->unkEE) == 0)) {
        playSoundAtActorPosition(gCurrentActorPointer, 0xF5, 0xFFU, 0x7F, 0x1EU);
        temp_v0_317 = func_global_asm_80672A70(gCurrentActorPointer->unkF4, gCurrentActorPointer->unkF6);
        gCurrentActorPointer->unkEE = temp_v0_317 + (temp_v0_317 - ((gCurrentActorPointer->unkEE + 0x800) & 0xFFF));
        var_a1_327 = gCurrentActorPointer->unkEE;
        if (var_a1_327 < 0) {
            gCurrentActorPointer->unkEE = var_a1_327 + 0xFFF;
            var_a1_327 = gCurrentActorPointer->unkEE;
        }
        if (var_a1_327 >= 0x1000) {
            gCurrentActorPointer->unkEE = var_a1_327 - 0xFFF;
            var_a1_327 = gCurrentActorPointer->unkEE;
        }
        if (func_global_asm_806725A0(gCurrentActorPointer, var_a1_327) == 0) {
            var_s0_32 = 1;
        }
    }
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    gCurrentActorPointer->y_velocity += D_global_asm_807502E4 * sp5C;
    temp_s1_362 = gCurrentActorPointer;
    temp_f0_365 = (f32) D_global_asm_807502D0;
    if (temp_s1_362->y_velocity < temp_f0_365) {
        temp_s1_362->y_velocity = temp_f0_365;
    }
    temp_t2_374 = temp_s1_362->unk6A & 1;
    var_v1_376 = temp_t2_374;
    if ((temp_t2_374 != 0) && !(temp_s1_362->unk6C & 1)) {
        temp_v0_382 = M2C_FIELD(sp64, u8 *, 4);
        switch (temp_v0_382) {                      /* irregular */
        case 0:
            temp_s1_362->y_velocity = 200.0f * sp5C;
            break;
        case 1:
            temp_f0_409 = 100.0f * sp5C;
            temp_s1_362->y_velocity = 150.0f * sp5C;
            sp3C = temp_f0_409;
            func_global_asm_8066EB40(gCurrentActorPointer, temp_f0_409);
            func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, temp_f0_409, -1);
            break;
        case 2:
            temp_f0_433 = 150.0f * sp5C;
            temp_s1_362->y_velocity = 100.0f * sp5C;
            sp3C = temp_f0_433;
            func_global_asm_8066EB40(gCurrentActorPointer, temp_f0_433);
            func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, temp_f0_433, -1);
            break;
        case 3:
            temp_s1_362->y_velocity = 80.0f * sp5C;
            break;
        }
        playSoundAtActorPosition(temp_s1_362, 0xF5, 0xFFU, 0x7F, 0x1EU);
        M2C_FIELD(sp64, u8 *, 4) = (u8) (M2C_FIELD(sp64, u8 *, 4) + 1);
        gCurrentActorPointer->unkB8 = (f32) (((f64) gCurrentActorPointer->unkB8 / 3.0) * 2.5);
        var_v1_376 = gCurrentActorPointer->unk6A & 1;
    }
    if ((var_v1_376 != 0) && (temp_s1_362->unk6C & 1)) {
        M2C_FIELD(sp64, u8 *, 0x20) = (u8) (M2C_FIELD(sp64, u8 *, 0x20) + 1);
    } else {
        M2C_FIELD(sp64, u8 *, 0x20) = 0U;
    }
    if (M2C_FIELD(sp64, u8 *, 0x20) == 4) {
        D_global_asm_807FBB70.unk15 = 1;
    }
    if ((gCurrentActorPointer->unk124->unk14 != 0.0f) && ((u32) (M2C_FIELD(sp64, u32 *, 0) + 1) < (u32) D_global_asm_8076A068)) {
        D_global_asm_807FBB70.unk15 = 1;
    }
    if ((gCurrentActorPointer->unk64 & 0x100) || (var_s0_32 != 0)) {
        D_global_asm_807FBB70.unk15 = 1;
    }
    if ((((gCurrentActorPointer->unk6A & 1) && (M2C_FIELD(sp64, u8 *, 4) == 4)) || (D_global_asm_807FBB70.unk15 != 0)) && (gCurrentActorPointer->control_state == 0)) {
        sp3C = 250.0f * sp5C;
        if (M2C_FIELD(sp64, u8 *, 0x13) != 0xCA) {
            func_global_asm_807149B8(1U);
            func_global_asm_80714950(0x100D2);
            func_global_asm_8071498C(func_global_asm_8071A8B0);
            drawSpriteAtPosition(&D_global_asm_80720120, 2.0f, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1] + 22.0f, gCurrentActorPointer->position.f[2]);
            func_global_asm_806915B0();
            var_s0_592 = 0;
            if (D_global_asm_80750AD0 == 0) {
                sp48 = func_global_asm_8071ABDC;
                do {
                    func_global_asm_807149B8(1U);
                    func_global_asm_80714950(var_s0_592 + 0x0B010000);
                    func_global_asm_8071498C(sp48);
                    drawSpriteAtPosition(&D_global_asm_807200EC, 0.35f, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2]);
                    var_s0_592 += 1;
                } while (var_s0_592 != 0xC);
            }
        }
        var_s0_619 = 0;
        var_v0_620 = NULL;
        if ((s32) cc_number_of_players > 0) {
            do {
                sp48 = var_v0_620;
                func_global_asm_8061EF4C(M2C_FIELD(M2C_FIELD(M2C_FIELD((character_change_array + var_v0_620), void **, 4), void **, 0x174), Actor **, 0x104), 7U, 0x16U, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 200.0f, 400.0f);
                var_s0_619 += 1;
                var_v0_620 += 0x2F0;
            } while (var_s0_619 < (s32) cc_number_of_players);
        }
        func_global_asm_8066EB40(gCurrentActorPointer, sp3C);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, sp3C, -1);
        gCurrentActorPointer->control_state = 1;
    } else {
        temp_v1_670 = gCurrentActorPointer->control_state;
        if (temp_v1_670 != 0) {
            gCurrentActorPointer->control_state = temp_v1_670 + 1;
            if ((temp_v1_670 ^ 2) == 0) {
                if (M2C_FIELD(sp64, u8 *, 0x13) != 0xCA) {
                    playSoundAtActorPosition(gCurrentActorPointer, 0xF6, 0xFFU, 0x7F, 0x1EU);
                }
                deleteActor(gCurrentActorPointer);
                M2C_FIELD(func_menu_80029EF8, s8 *, 0xA8) = (s8) (M2C_FIELD(func_menu_80029EF8, s8 *, 0xA8) - 1);
            }
        }
    }
    if ((u32) (M2C_FIELD(sp64, u32 *, 0) + D_global_asm_80750348) < (u32) D_global_asm_8076A068) {
        deleteActor(gCurrentActorPointer);
        M2C_FIELD(func_menu_80029EF8, s8 *, 0xA8) = (s8) (M2C_FIELD(func_menu_80029EF8, s8 *, 0xA8) - 1);
    }
}
#endif

typedef struct {
    s32 unk0; // Used
    u8 unk4; // Used
    u8 unk5[0x13 - 0x5];
    u8 unk13; // Used
    u8 unk14[0x1C - 0x14];
    s32 unk1C; // Used
} AAD_80693EC0;

void func_global_asm_80693EC0(void) {
    AAD_80693EC0 *aaD;
    char pad[2];
    u8 sp47;
    s16 temp_v0;
    s16 var_a1;
    s16 temp_v0_2;

    aaD = gCurrentActorPointer->additional_actor_data;
    sp47 = 0;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        playSoundAtActorPosition(gCurrentActorPointer, 0xF4, 0xFF, 0x7F, 5);
        gCurrentActorPointer->unk6A &= 0xFFFE;
        gCurrentActorPointer->unkEE = (gCurrentActorPointer->unk124->unk0 / MATH_2PI_F) * 4095.0f;
        gCurrentActorPointer->unkB8 = (gCurrentActorPointer->unk124->unk4 / 4) * 2.6;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_8066EB40(gCurrentActorPointer, 60.0f);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 50.0f, -1);
        func_global_asm_8066E854(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(1);
        changeActorColor(0, 0xFF, 0, 0xFF);
        func_global_asm_80714C08(&D_global_asm_80720268, gCurrentActorPointer->unk124->unkC, gCurrentActorPointer, 1, 2);
        aaD->unk0 = D_global_asm_8076A068;
        aaD->unk4 = 0;
        gCurrentActorPointer->object_properties_bitfield |= 0x80000;
        gCurrentActorPointer->unkFA = 0x2328;
        aaD->unk13 = gCurrentActorPointer->unk124->unk10;
        if (aaD->unk13 == 0x63) {
            aaD->unk4 = 2;
        }
        aaD->unk1C = 0;
    }
    if ((aaD->unk0 + 0xA) < D_global_asm_8076A068) {
        gCurrentActorPointer->object_properties_bitfield &= 0xFFF7FFFF;
    }
    func_global_asm_80690C60(1, gCurrentActorPointer, NULL, 1);
    func_global_asm_8067ACB4(gCurrentActorPointer);
    if ((gCurrentActorPointer->unkFC != 0) && (func_global_asm_806725A0(gCurrentActorPointer, gCurrentActorPointer->unkEE) == 0)) {
        playSoundAtActorPosition(gCurrentActorPointer, 0xF5, 0xFF, 0x7F, 0x1E);
        temp_v0 = func_global_asm_80672A70(gCurrentActorPointer->unkF4, gCurrentActorPointer->unkF6);
        var_a1 = ((gCurrentActorPointer->unkEE + 0x800) & 0xFFF);
        temp_v0_2 = (temp_v0 - var_a1);
        gCurrentActorPointer->unkEE = (temp_v0 + temp_v0_2);
        if (gCurrentActorPointer->unkEE < 0) {
            gCurrentActorPointer->unkEE += 0xFFF;
        }
        if (gCurrentActorPointer->unkEE >= 0x1000) {
            gCurrentActorPointer->unkEE -= 0xFFF;
        }
        if (func_global_asm_806725A0(gCurrentActorPointer, gCurrentActorPointer->unkEE) == 0) {
            sp47 = 1;
        }
    }
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0xA, 0xA, 1, 0x4B, 0x78, 0, 1.0f);
    gCurrentActorPointer->y_velocity += D_global_asm_807502E4;
    if (gCurrentActorPointer->y_velocity < D_global_asm_807502D0) {
        gCurrentActorPointer->y_velocity = D_global_asm_807502D0;
    }
    if ((gCurrentActorPointer->unk6A & 1) && !(gCurrentActorPointer->unk6C & 1)) {
        switch (aaD->unk4) {
            case 0:
                gCurrentActorPointer->y_velocity = 200.0f;
                break;
            case 1:
                gCurrentActorPointer->y_velocity = 150.0f;
                break;
            case 2:
                gCurrentActorPointer->y_velocity = 100.0f;
                func_global_asm_8066EB40(gCurrentActorPointer, 200.0f);
                func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 180.0f, -1);
                break;
            case 3:
                gCurrentActorPointer->y_velocity = 80.0f;
                break;
        }
        playSoundAtActorPosition(gCurrentActorPointer, 0xF5, 0xFF, 0x7F, 0x1E);
        aaD->unk4 = aaD->unk4 + 1;
        gCurrentActorPointer->unkB8 = (gCurrentActorPointer->unkB8 / 3.0) * 2.5;
    }
    if ((gCurrentActorPointer->unk64 & 0x100) || (sp47 != 0)) {
        D_global_asm_807FBB85 = 1;
    }
    if (((gCurrentActorPointer->unk6A & 1) && (aaD->unk4 == 4)) || (D_global_asm_807FBB85 != 0)) {
        func_global_asm_8069329C();
        deleteActor(gCurrentActorPointer);
    }
    if ((aaD->unk0 + D_global_asm_80750344) < D_global_asm_8076A068) {
        deleteActor(gCurrentActorPointer);
    }
}

void func_global_asm_806944BC(void) {
    GunProjectileAAD *aaD;
    u16 var_a0;
    s32 sp3C;
    s32 var_s1;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk6A &= 0xFFFE;
        gCurrentActorPointer->unkEE = (gCurrentActorPointer->unk124->unk0 / MATH_2PI_F) * 4095.0f;
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unk124->unk4;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_8066EB40(gCurrentActorPointer, 60.0f);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 50.0f, -1);
        func_global_asm_8066E854(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(1);
        func_global_asm_80714A28(4);
        func_global_asm_80714C08(&D_global_asm_807201A0, gCurrentActorPointer->unk124->unkC, gCurrentActorPointer, 1, 2);
        aaD->unk14 = gCurrentActorPointer->unk124->unkC;
        aaD->unk0 = D_global_asm_8076A068;
        gCurrentActorPointer->object_properties_bitfield |= 0x01080000;
        gCurrentActorPointer->unk16E = 0x3C;
        gCurrentActorPointer->unk16F = 0x3C;
        aaD->unk13 = gCurrentActorPointer->unk124->unk10;
        aaD->unk1C = 0;
    }
    sp3C = D_global_asm_80750358;
    if (aaD->unk13 & 2) {
        var_a0 = 2;
        if (cc_number_of_players >= 2) {
            var_a0 = 3;
        }
        func_global_asm_80690C60(var_a0, gCurrentActorPointer, &D_global_asm_807201A0, 0);
    }
    if (aaD->unk13 & 4) {
        sp3C = D_global_asm_8075036C;
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    if ((func_global_asm_80665558() != 0) || (gCurrentActorPointer->unkFD != 0) || ((gCurrentActorPointer->unk6A & 1) && (func_global_asm_8066641C() == 1)) || (D_global_asm_807FBB85 != 0) || ((gCurrentActorPointer->unk124->unk14 != 0.0f) && ((aaD->unk0 + 1) < D_global_asm_8076A068))) {
        func_global_asm_807149B8(1);
        func_global_asm_80714950(0x1006E);
        func_global_asm_8071498C(func_global_asm_8071A8B0);
        drawSpriteAtPosition(&D_global_asm_8071FB34, 0.45f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
        playSoundAtActorPosition(gCurrentActorPointer, 0x1E5, 0xFF, 0x7F, 0x1E);
        deleteActor(gCurrentActorPointer);
        if (D_global_asm_80750AD0 == 0) {
            for (var_s1 = 0; var_s1 != 0xC; var_s1 += 2) {
                func_global_asm_807149B8(1);
                func_global_asm_80714950(var_s1 + 0x0B000000);
                func_global_asm_8071498C(func_global_asm_8071ABDC);
                drawSpriteAtPosition(&D_global_asm_807200EC, 0.35f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
            }
        }
    }
    if (cc_number_of_players >= 2) {
        sp3C = sp3C * 1.4f;
    }
    if ((aaD->unk0 + sp3C) < D_global_asm_8076A068) {
        deleteActor(gCurrentActorPointer);
    }
}

void func_global_asm_80694948(void) {
    // Orange Gun Projectile Code
    GunProjectileAAD *aaD; // 34
    u16 var_a0;
    s32 life; // 2c
    u8 sp2B;
    u8 temp_v1;
    s32 temp;

    aaD = gCurrentActorPointer->AAD_as_array[0];
    sp2B = FALSE;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk6A &= 0xFFFE;
        gCurrentActorPointer->unkEE = ((gCurrentActorPointer->unk124->unk0 / 6.2831855f) * 4095.0f);
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unk124->unk4;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_8066EB40(gCurrentActorPointer, 60.0f);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 50.0f, -1);
        func_global_asm_8066E854(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(1U);
        func_global_asm_80714A28(4U);
        func_global_asm_80714C08(&D_global_asm_80720268, gCurrentActorPointer->unk124->unkC, gCurrentActorPointer, 1, 2U);
        aaD->unk14 = gCurrentActorPointer->unk124->unkC;
        aaD->unk0 = D_global_asm_8076A068;
        gCurrentActorPointer->object_properties_bitfield |= 0x01080000;
        gCurrentActorPointer->unk16E = 0x3C;
        gCurrentActorPointer->unk16F = 0x3C;
        aaD->unk13 = gCurrentActorPointer->unk124->unk10;
        aaD->unk1C = 0;
    }
    life = D_global_asm_80750358;
    if (aaD->unk13 & 2) {
        var_a0 = 2;
        if (cc_number_of_players >= 2) {
            var_a0 = 3;
        }
        func_global_asm_80690C60(var_a0, gCurrentActorPointer, &D_global_asm_80720268, 0);
    }
    if (aaD->unk13 & 4) {
        life = D_global_asm_8075036C;
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    if ((!gCurrentActorPointer->control_state) && ((gCurrentActorPointer->unkFD) || (gCurrentActorPointer->unk6A & 1) || (D_global_asm_807FBB85))) {
        sp2B = TRUE;
    } else if (gCurrentActorPointer->control_state) {
        temp = gCurrentActorPointer->control_state++ ^ 2;
        if (!temp) {
            deleteActor(gCurrentActorPointer);
        }
    }
    if (cc_number_of_players >= 2) {
        life *= 1.4f;
    }
    if ((aaD->unk0 + life) < D_global_asm_8076A068) {
        deleteActor(gCurrentActorPointer);
    }
    if (sp2B) {
        func_global_asm_8069329C();
        func_global_asm_8066EB40(gCurrentActorPointer, 250.0f);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 250.0f, -1);
        gCurrentActorPointer->control_state = 1;
    }
}

extern s16 D_global_asm_80750360;
extern s16 D_global_asm_80750374;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s8 unk10;
    s8 unk11;
    s8 unk12;
    u8 unk13;
    f32 unk14;
    s32 unk18;
    s32 unk1C;
} AAD_80694D20;

void func_global_asm_80694D20(void) {
    AAD_80694D20 *aaD;
    s32 i;
    s32 sp3C;
    u16 var_a0;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk6A &= 0xFFFE;
        gCurrentActorPointer->unkEE = (gCurrentActorPointer->unk124->unk0 / MATH_2PI_F) * 4095.0f;
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unk124->unk4;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_8066EB40(gCurrentActorPointer, 50.0f);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 40.0f, -1);
        func_global_asm_8066E854(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(1);
        func_global_asm_80714A28(4);
        func_global_asm_80714C08(&D_global_asm_807206A8, gCurrentActorPointer->unk124->unkC, gCurrentActorPointer, 1, 2);
        aaD->unk14 = gCurrentActorPointer->unk124->unkC;
        aaD->unk0 = D_global_asm_8076A068;
        gCurrentActorPointer->object_properties_bitfield |= 0x01080000;
        gCurrentActorPointer->unk16E = 0x3C;
        gCurrentActorPointer->unk16F = 0x3C;
        aaD->unk13 = gCurrentActorPointer->unk124->unk10;
        aaD->unk1C = 0;
    }
    sp3C = D_global_asm_80750360;
    if (aaD->unk13 & 2) {
        var_a0 = 2;
        if (cc_number_of_players >= 2) {
            var_a0 = 3;
        }
        func_global_asm_80690C60(var_a0, gCurrentActorPointer, &D_global_asm_807206A8, 0);
    }
    if (aaD->unk13 & 4) {
        sp3C = D_global_asm_80750374;
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    if ((gCurrentActorPointer->unkFD != 0) || (func_global_asm_80665558() != 0) || ((gCurrentActorPointer->unk6A & 1) && (func_global_asm_8066641C() == 1)) || (D_global_asm_807FBB85 != 0) || ((gCurrentActorPointer->unk124->unk14 != 0.0f) && ((aaD->unk0 + 1) < D_global_asm_8076A068))) {
        func_global_asm_807149B8(1);
        func_global_asm_80714950(0x1006E);
        func_global_asm_8071498C(func_global_asm_8071A8B0);
        drawSpriteAtPosition(&D_global_asm_8071FB34, 0.45f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
        playSoundAtActorPosition(gCurrentActorPointer, 0xFF, 0xFF, 0x7F, 5);
        deleteActor(gCurrentActorPointer);
        if (D_global_asm_80750AD0 == 0) {
            for (i = 0; i != 0xC; i += 2) {
                func_global_asm_807149B8(1);
                func_global_asm_80714950(i + 0x0B000000);
                func_global_asm_8071498C(func_global_asm_8071ABDC);
                drawSpriteAtPosition(&D_global_asm_807206DC, 0.35f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
            }
        }
    }
    if (cc_number_of_players >= 2) {
        sp3C = sp3C * 1.4f;
    }
    if ((aaD->unk0 + sp3C) < D_global_asm_8076A068) {
        deleteActor(gCurrentActorPointer);
    }
}

s32 func_global_asm_806951B0(Actor *arg0) {
    if (arg0->unk58 != ACTOR_PROJECTILE_FEATHER) {
        return TRUE;
    }
    if (arg0->control_state == 0) {
        return TRUE;
    }
    return FALSE;
}

extern s16 D_global_asm_80750354;
extern s16 D_global_asm_80750368;

void func_global_asm_806951E8(void) {
    // Feather code
    GunProjectileAAD *aaD;
    f32 temp_f0;
    s32 life; // 84
    f32 sp44[4][4];
    u16 var_a0;

    aaD = gCurrentActorPointer->AAD_as_array[0];
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unk6A &= 0xFFFE;
        gCurrentActorPointer->unkEE = ((gCurrentActorPointer->unk124->unk0 / 6.2831855f) * 4095.0f);
        gCurrentActorPointer->y_rotation = gCurrentActorPointer->unkEE;
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unk124->unk4;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        gCurrentActorPointer->noclip_byte = 0x3C;
        aaD->unk0 = D_global_asm_8076A068;
        gCurrentActorPointer->object_properties_bitfield |= 0x01080000;
        gCurrentActorPointer->unk16E = 0x3C;
        gCurrentActorPointer->unk16F = 0x3C;
        func_global_asm_80613C48(gCurrentActorPointer, 0x404, 0.0f, 1.0f);
        temp_f0 = func_global_asm_80611BB4(gCurrentActorPointer->y_velocity, gCurrentActorPointer->unkB8);
        aaD->unk8 = -(temp_f0 * 57.295776f);
        aaD->unk10 = 0U;
        aaD->unkC = (func_global_asm_806119A0() % 3600U) / 10U;
        aaD->unk13 = gCurrentActorPointer->unk124->unk10;
        aaD->unk1C = 0;
    }
    life = D_global_asm_80750354;
    if (aaD->unk13 & 2) {
        var_a0 = 2;
        if (cc_number_of_players >= 2) {
            var_a0 = 3;
        }
        func_global_asm_80690C60(var_a0, gCurrentActorPointer, 0, 0);
    }
    if (aaD->unk13 & 4) {
        life = D_global_asm_80750368;
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    switch (gCurrentActorPointer->control_state) {                              /* irregular */
    case 0:
        if ((gCurrentActorPointer->unkFD != 0) || ((gCurrentActorPointer->unk124->unk14 != 0.0f) && ((u32) (aaD->unk0 + 1) < (u32) D_global_asm_8076A068))) {
            func_global_asm_80614D00(gCurrentActorPointer, 0.5f, 0.0f);
            func_global_asm_80613C48(gCurrentActorPointer, 0x406, 0.0f, 0.0f);
            gCurrentActorPointer->unkB8 = 0.0f;
            gCurrentActorPointer->y_velocity = 0.0f;
            gCurrentActorPointer->control_state = 1;
            aaD->unk10 = 0x3CU;
            playSoundAtActorPosition(gCurrentActorPointer, 0x308, 0xFFU, 0x7F, 5U);
            if (D_global_asm_80750AD0 != 0) {
                deleteActor(gCurrentActorPointer);
                return;
            }
        }
        break;
    case 1:
        gCurrentActorPointer->unk138 = 0;
        gCurrentActorPointer->noclip_byte = 1;
        aaD->unk0 = D_global_asm_8076A068;
        aaD->unk10--;
        if (!aaD->unk10) {
            func_global_asm_80614D00(gCurrentActorPointer, 0.5f, 0.0f);
            func_global_asm_80613C48(gCurrentActorPointer, 0x405, 0.0f, 10.0f);
            gCurrentActorPointer->control_state++;
        }
        break;
    case 2:
        gCurrentActorPointer->y_velocity -= 20.0f;
        if (gCurrentActorPointer->y_velocity < -150.0f) {
            gCurrentActorPointer->y_velocity = -150.0f;
        }
        break;
    }
    if (((gCurrentActorPointer->unk6A & 1) && (func_global_asm_8066641C() == 1)) || (D_global_asm_807FBB85)) {
        deleteActor(gCurrentActorPointer);
    }
    if (cc_number_of_players >= 2) {
        life *= 1.4f;
    }
    if ((aaD->unk0 + life) < D_global_asm_8076A068) {
        deleteActor(gCurrentActorPointer);
    }
    guRotateF(&gCurrentActorPointer->unkC, aaD->unkC, 0.0f, 0.0f, 1.0f);
    guRotateF(&sp44[0], aaD->unk8, 1.0f, 0.0f, 0.0f);
    guMtxCatF(&gCurrentActorPointer->unkC, &sp44[0], &gCurrentActorPointer->unkC);
    renderActor(gCurrentActorPointer, 1U);
    return;
}

extern s16 D_global_asm_80750344;
extern u32 D_global_asm_8076A068;
extern u8 D_global_asm_807FBB85;

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    s32 unkC;
    s8 unk10;
    s8 unk11;
    u8 unk12;
} AAD_80695724;

void func_global_asm_80695724(f32 arg0, u8 arg1) {
    s32 pad2;
    s32 pad3;
    u8 red;
    u8 green;
    u8 blue;
    ActorAnimationState *temp_v0;
    s32 pad[14];
    AAD_80695724 *aaD;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        if (arg1 == 1) {
            playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x306, 0xFF, 0x7F, 0, 0, 0.3f, 0);
        }
        gCurrentActorPointer->unk6A &= 0xFFFE;
        gCurrentActorPointer->unkEE = (gCurrentActorPointer->unk124->unk0 / MATH_2PI_F) * 4095.0f;
        gCurrentActorPointer->y_rotation = gCurrentActorPointer->unkEE;
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unk124->unk4;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        gCurrentActorPointer->unk132 = (u8)gCurrentActorPointer->unk124->unk10;
        temp_v0 = gCurrentActorPointer->animation_state;
        temp_v0->scale[0] = 2.0 * temp_v0->scale[0];
        temp_v0 = gCurrentActorPointer->animation_state;
        temp_v0->scale[1] = 2.0 * temp_v0->scale[1];
        temp_v0 = gCurrentActorPointer->animation_state;
        temp_v0->scale[2] = 2.0 * temp_v0->scale[2];
        aaD->unk8 = -(func_global_asm_80611BB4(gCurrentActorPointer->y_velocity, gCurrentActorPointer->unkB8) * 57.295776f);
        gCurrentActorPointer->noclip_byte = 0x3C;
        aaD->unk0 = D_global_asm_8076A068;
        aaD->unk12 = 0;
        gCurrentActorPointer->object_properties_bitfield |= 0x80000;
        aaD->unk10 = 0;
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, arg0);
    switch (arg1) {
        case 1:
            red = 0xFF;
            green = 0;
            blue = 0;
            break;
        case 0:
            red = 0xFF;
            green = 0xFF;
            blue = 0xFF;
            break;
    }
    func_global_asm_806595F0(1);
    createLight(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0.0f, 0.0f, 0.0f, 80.0f, 0, red, green, blue);
    if (arg1 == 1) {
        if ((aaD->unk12 == 0) && ((gCurrentActorPointer->unk6A & 1) || (gCurrentActorPointer->unkFD != 0) || (D_global_asm_807FBB85 != 0))) {
            func_global_asm_80714950(0x1006E);
            func_global_asm_8071498C(func_global_asm_8071A8B0);
            drawSpriteAtPosition(&D_global_asm_8072006C, 1.2f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
            func_global_asm_8068581C(NULL, 0, 0.8f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, -0x50);
            playSoundAtActorPosition(gCurrentActorPointer, 0xF6, 0xFF, 0x3F, 0x14);
            aaD->unk12 = 2;
        } else {
            if (aaD->unk12) {
                aaD->unk12--;
                if (!(aaD->unk12)) {
                    deleteActor(gCurrentActorPointer);
                }
            }
        }
        if ((aaD->unk0 + D_global_asm_80750344) < D_global_asm_8076A068) {
            deleteActor(gCurrentActorPointer);
        }
    }
}

void func_global_asm_80695B50(void) {
    AnotherAdditionalActorData *sp1C = gCurrentActorPointer->AaaD;
    func_global_asm_80695724(0, 1);
    func_global_asm_80612BC0(&gCurrentActorPointer->unkC, sp1C->unk8);
    renderActor(gCurrentActorPointer, 1);
}

extern s16 D_global_asm_80750344;
extern u32 D_global_asm_8076A068;
extern u8 D_global_asm_807FBB85;
extern f32 D_global_asm_80750274;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
} AAD_80695BAC;

void func_global_asm_80695BAC(void) {
    AAD_80695BAC *aaD;
    s32 i;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unkFA = 0x270F;
        gCurrentActorPointer->unk6E[0] = -2;
        gCurrentActorPointer->unk6A &= ~1;
        gCurrentActorPointer->unkEE = (gCurrentActorPointer->unk124->unk0 / MATH_2PI_F) * 4095.0f;
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unk124->unk4;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        aaD->unk13 = gCurrentActorPointer->unk124->unk10;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_8066EB40(gCurrentActorPointer, 110.0f);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 100.0f, -1);
        func_global_asm_8066E854(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(1);
        func_global_asm_80714C08(&D_global_asm_80720804, gCurrentActorPointer->unk124->unkC, gCurrentActorPointer, 1, 2);
        aaD->unk0 = D_global_asm_8076A068;
        gCurrentActorPointer->object_properties_bitfield |= 0x80000;
        if (aaD->unk13 != 0xA) {
            func_global_asm_80714998(2);
            func_global_asm_807149B8(1);
            drawSpriteAtPosition(&D_global_asm_8071FBC8, 1.5f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
        }
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 4.0f);
    func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0xE, 0xE, 1, 0x96, 0x78, 0, 1.0f);
    if (gCurrentActorPointer->unk6A & 4) {
        func_global_asm_807149B8(1);
        func_global_asm_807149FC(-1);
        func_global_asm_8071498C(func_global_asm_807189BC);
        func_global_asm_80714950((s32)gCurrentActorPointer);
        drawSpriteAtPosition(&D_global_asm_8071FC40, 0.3f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
    }
    if (((gCurrentActorPointer->unkFC != 0) && ((D_global_asm_8076A068 - aaD->unk0) >= 6)) || (D_global_asm_807FBB85 != 0)) {
        if ((D_global_asm_807FBB85 != 0) && (aaD->unk13 != 0xA)) {
            func_global_asm_807149B8(1);
            func_global_asm_80714950(0x100D2);
            func_global_asm_8071498C(func_global_asm_8071A8B0);
            drawSpriteAtPosition(&D_global_asm_80720120, 2.0f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 10.0f, gCurrentActorPointer->z_position);
            func_global_asm_8061EF4C(gPlayerPointer->PaaD->unk104, 7, 0x16, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 200.0f, 400.0f);
            func_global_asm_806915B0();
            for (i = 0; i != 0xC; i += 2) {
                func_global_asm_807149B8(1);
                func_global_asm_80714950(i + 0x0B000000);
                func_global_asm_8071498C(func_global_asm_8071ABDC);
                drawSpriteAtPosition(&D_global_asm_807206DC, 0.35f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
            }
        }
        if (aaD->unk13 != 0xA) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x3C, 0xFF, 0x7F, 0x1E);
        }
        deleteActor(gCurrentActorPointer);
    }
    if ((aaD->unk0 + D_global_asm_80750344) < D_global_asm_8076A068) {
        deleteActor(gCurrentActorPointer);
    }
}

typedef struct {
    s32 unk0;
} AAD_806960A4;

void func_global_asm_806960A4(void) {
    AAD_806960A4 *sp74;
    f32 randomXOffset;
    f32 randomYOffset;
    f32 randomZOffset;
    s32 i;

    sp74 = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unkFA = 0x270F;
        gCurrentActorPointer->unk6E[0] = -2;
        gCurrentActorPointer->unk6A &= ~1;
        gCurrentActorPointer->unkEE = (gCurrentActorPointer->unk124->unk0 / MATH_2PI_F) * 4095.0f;
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unk124->unk4;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        gCurrentActorPointer->noclip_byte = 0x1C;
        func_global_asm_8066EB40(gCurrentActorPointer, 110.0f);
        func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 100.0f, -1);
        func_global_asm_8066E854(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, -1);
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(1);
        func_global_asm_80714C08(&D_global_asm_80720804, gCurrentActorPointer->unk124->unkC, gCurrentActorPointer, 1, 2);
        sp74->unk0 = D_global_asm_8076A068;
        gCurrentActorPointer->object_properties_bitfield |= 0x80000;
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 4.0f);
    gCurrentActorPointer->y_velocity += D_global_asm_80750274;
    if (gCurrentActorPointer->y_velocity < D_global_asm_807502D0) {
        gCurrentActorPointer->y_velocity = D_global_asm_807502D0;
    }
    func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0xE, 0xE, 1, 0x96, 0x78, 0, 1.0f);
    if ((gCurrentActorPointer->unk6A & 1) || ((gCurrentActorPointer->unkFC != 0) && ((D_global_asm_8076A068 - sp74->unk0) >= 6)) || (D_global_asm_807FBB85 != 0)) {
        for (i = 0; i != 0x10; i += 2) {
            randomXOffset = (RandClamp(8191) / 200.0) - 20.0;
            randomYOffset = (RandClamp(8191) / 200.0) - 20.0;
            randomZOffset = (RandClamp(8191) / 200.0) - 20.0;
            func_global_asm_8071496C(i);
            func_global_asm_807149B8(1);
            if (i == 0) {
                func_global_asm_80714950(0x1006E);
                func_global_asm_8071498C(func_global_asm_8071A8B0);
            } else {
                func_global_asm_8071498C(func_global_asm_80717D4C);
                func_global_asm_80714950(-0x96 - RandClamp(50));
            }
            drawSpriteAtPosition(&D_global_asm_80720340, 1.6f, gCurrentActorPointer->x_position + randomXOffset, gCurrentActorPointer->y_position + randomYOffset, gCurrentActorPointer->z_position + randomZOffset);
        }
        func_global_asm_8061F0B0(D_global_asm_807F5D10, 0x14, 0xF);
        playSoundAtActorPosition(gCurrentActorPointer, 0x3C, 0xFF, 0x7F, 0x1E);
        deleteActor(gCurrentActorPointer);
    }
    if ((sp74->unk0 + D_global_asm_80750344) < D_global_asm_8076A068) {
        deleteActor(gCurrentActorPointer);
    }
}

extern s16 D_global_asm_807502D0;
extern f32 D_global_asm_807502F8;

typedef struct {
    u8 unk0[0x88 - 0x0];
    Actor *unk88; // Used
    u8 unk8C[0x104 - 0x8C];
    s32 unk104; // Used
} AAD_807FBB70_1FC;

typedef struct {
    s32 unk0; // Used
} AAD_80696574;

void func_global_asm_80696574(void) {
    AAD_807FBB70_1FC *aaD1FC;
    s16 i;
    u8 sp6C[10]; // TODO: This is a fakematch
    s32 bitmask;
    AAD_80696574 *aaD;
    f32 temp;

    aaD = ((AAD_80696574*)gCurrentActorPointer->additional_actor_data);
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        bitmask = 0x80000;
        gCurrentActorPointer->unkA0 = \
        gCurrentActorPointer->unk9C = gCurrentActorPointer->y_position;
        if (D_global_asm_807FBB64 & bitmask) {
            gCurrentActorPointer->noclip_byte = 0x3C;
        } else {
            gCurrentActorPointer->noclip_byte = 0x1C;
        }
        aaD->unk0 = D_global_asm_8076A068;
        gCurrentActorPointer->object_properties_bitfield |= bitmask;
        func_global_asm_80666290(gCurrentActorPointer, &sp6C[9], &sp6C[0], &sp6C[8], &sp6C[-4], sp6C[7]); // TODO: This stack is a fake match, notice [-4]
        gCurrentActorPointer->y_acceleration = D_global_asm_807502F8 - (RandClamp(32767) % 10);
        gCurrentActorPointer->unk6A &= 0xFFFE;
    }
    if (D_global_asm_807FBB70.unk200 == 5) {
        aaD1FC = D_global_asm_807FBB70.unk1FC->additional_actor_data;
        if ((aaD1FC->unk88 != NULL) && (((aaD1FC->unk88->unk58 == 0x1D)) || (aaD1FC->unk88->unk58 == 0x50))) {
            func_global_asm_8061F0B0(aaD1FC->unk104, 0xA, 0x14);
            setAction(0x34, gCurrentActorPointer, 0);
            func_global_asm_80685B44(&D_global_asm_8071FFA0, 0, 1.0f, 4, 0x14, 0x96, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
            deleteActor(gCurrentActorPointer);
        }
    } else {
        for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
            if (D_global_asm_807FBB70.unk258[i] == 1) {
                gCurrentActorPointer->control_state = 1;
            }
        }
        if (gCurrentActorPointer->control_state == 1) {
            func_global_asm_80666280(1);
            func_global_asm_8067ACB4(gCurrentActorPointer);
            func_global_asm_806651FC(gCurrentActorPointer);
            func_global_asm_80665564(gCurrentActorPointer, ((func_global_asm_80612790(gCurrentActorPointer->z_rotation + 0x800) * 0.5) + 0.5) * 15.0);
            if ((gCurrentActorPointer->unk6A & 1) && !(gCurrentActorPointer->unk6C & 1)) {
                if (gCurrentActorPointer->control_state_progress < 2) {
                    gCurrentActorPointer->control_state_progress++;
                    gCurrentActorPointer->y_velocity = (gCurrentActorPointer->unkA0 - gCurrentActorPointer->y_position) * 1.5;
                    func_global_asm_8061F0B0(extra_player_info_pointer->unk104, 0xA, 0x14);
                    playSoundAtActorPosition(gCurrentActorPointer, 0x1C1, 0xFF, 0x7F, 0x1E);
                    func_global_asm_80685B44(&D_global_asm_8071FFA0, 0, 1.0f, 4, 0x14, 0x96, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
                }
            }
            if (!(gCurrentActorPointer->unk6A & 1)) {
                gCurrentActorPointer->z_rotation -= ABS(gCurrentActorPointer->y_velocity * 0.5);
            }
            gCurrentActorPointer->y_velocity += gCurrentActorPointer->y_acceleration;
            if (gCurrentActorPointer->y_velocity < D_global_asm_807502D0) {
                gCurrentActorPointer->y_velocity = D_global_asm_807502D0;
            }
        }
        temp = gCurrentActorPointer->animation_state->scale[1] * 300.0f;
        func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, (s16)temp, (s16)temp, 1, 0x96, 0x96, 0, 1.0f);
    }
    renderActor(gCurrentActorPointer, 0);
}

typedef struct {
    s32 unk0; // Used
    s32 unk4;
    f32 unk8; // Used
    s32 unkC;
    u8 unk10; // Used
    u8 unk11; // Used
    u8 unk12;
    u8 unk13;
    s32 unk14;
    s16 unk18; // Used
} AAD_80696A6C;

void func_global_asm_80696A6C(void) {
    AAD_80696A6C *sp44;
    s16 temp_v0;
    s16 var_a3;
    s32 temp2;

    sp44 = gCurrentActorPointer->additional_actor_data;
    func_global_asm_80695724(15.0f, 0);
    if (current_map == MAP_GALLEON_PUFFTOSS) {
        if (gCurrentActorPointer->y_position < gCurrentActorPointer->unkAC) {
            gCurrentActorPointer->y_position = gCurrentActorPointer->unkAC;
            gCurrentActorPointer->y_velocity = gCurrentActorPointer->y_acceleration;
        }
    }
    func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0x64, 0x64, 1, 0x4B, 0x78, 0, 1.0f);
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        sp44->unk18 = gCurrentActorPointer->unkB8;
        gCurrentActorPointer->draw_distance = 0x3E8;
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        sp44->unk0 += 0x78;
        if (gCurrentActorPointer->unk6E[0] == -1) {
            func_global_asm_80604CBC(gCurrentActorPointer, 0x114, 0x1E, 1, 0, 0xFF, 1.0f, 0);
            D_global_asm_80770B68[D_global_asm_80770628[gCurrentActorPointer->unk6E[0]]] = 0.75f;
            D_global_asm_80770BC0[D_global_asm_80770628[gCurrentActorPointer->unk6E[0]]] = 1.0f;
        }
        sp44->unk10 = 0xF;
        sp44->unk11 = 0;
        func_global_asm_807248B0(gCurrentActorPointer, gCurrentActorPointer->unk124->unkC * 0.15);
    }
    sp44->unk11++;
    if (sp44->unk10 < sp44->unk11) {
        playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x15B, 0xFF, 0x6E, 0, 0x1E, 0.3f, 0);
        sp44->unk11 = 0;
        if (sp44->unk10 >= 3) {
            sp44->unk10--;
        }
    }
    if ((sp44->unk0 - 0x64) < D_global_asm_8076A068) {
        gCurrentActorPointer->object_properties_bitfield &= 0xFFF7FFFF;
    }
    if (((sp44->unk0 + D_global_asm_80750344) < D_global_asm_8076A068) || ((gCurrentActorPointer->unkFD != 0) && (gCurrentActorPointer->unk58 != ACTOR_PUFFTUP)) || (D_global_asm_807FBB85 != 0)) {
        func_global_asm_8067E278(0, 1);
        func_global_asm_80605314(gCurrentActorPointer, 0);
        deleteActor(gCurrentActorPointer);
        if ((gCurrentActorPointer->unk11C != NULL) && (gCurrentActorPointer->unk11C->unk58 == ACTOR_BOSS_ARMY_DILLO) && (gCurrentActorPointer->unk11C->control_state != 0x37)) {
            gCurrentActorPointer->unk11C->control_state_progress++;
        }
    }
    temp_v0 = func_global_asm_80665DE0(gPlayerPointer->x_position, gPlayerPointer->z_position, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position);
    if (temp_v0 < gCurrentActorPointer->y_rotation) {
        var_a3 = gCurrentActorPointer->y_rotation - temp_v0;
    } else {
        var_a3 = temp_v0 - gCurrentActorPointer->y_rotation;
    }
    gCurrentActorPointer->y_rotation = func_global_asm_806CC190(gCurrentActorPointer->y_rotation, temp_v0, 10.0f);
    switch (gCurrentActorPointer->control_state) {
        case 0:
            if (var_a3 >= 0x3E9) {
                gCurrentActorPointer->control_state = 1;
                gCurrentActorPointer->control_state_progress = 0;
            }
            // fallthrough
        case 2:
            if ((gCurrentActorPointer->control_state == 2) && (gCurrentActorPointer->unkB8 > 100.0f)) {
                gCurrentActorPointer->control_state = 0;
            }
            gCurrentActorPointer->unkB8 = MIN(gCurrentActorPointer->unkB8 + 20.0f, sp44->unk18);
            gCurrentActorPointer->unkEE = func_global_asm_806CC190(gCurrentActorPointer->unkEE, gCurrentActorPointer->y_rotation, 1.0f);
            gCurrentActorPointer->unkF0 = func_global_asm_806CC190(gCurrentActorPointer->unkF0, (func_global_asm_80665E94(gPlayerPointer->x_position, gPlayerPointer->y_position + gPlayerPointer->unk15E, gPlayerPointer->z_position, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x14) * 2048.0) / M_PIF, 30.0f);
            gCurrentActorPointer->y_velocity = func_global_asm_80612794(gCurrentActorPointer->unkF0) * -gCurrentActorPointer->unkB8;
            sp44->unk8 = -(func_global_asm_80611BB4(gCurrentActorPointer->y_velocity, gCurrentActorPointer->unkB8) * 57.295776f);
            break;
        case 1:
            gCurrentActorPointer->unkB8 = MAX(gCurrentActorPointer->unkB8 - 10.0f, 5.0f);
            if (gCurrentActorPointer->unkB8 <= 5.0f) {
                gCurrentActorPointer->control_state = 2;
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
    }
    if (gCurrentActorPointer->unk58 == ACTOR_FIRE_UNUSED) {
        func_global_asm_807149B8(1);
        func_global_asm_8071498C(func_global_asm_8071AF30);
        func_global_asm_807149A8(0x3E8);
        func_global_asm_80714950((s32)gCurrentActorPointer);
        func_global_asm_80714C08(&D_global_asm_80720120, 1.0f, gCurrentActorPointer, 1, 0);
    }
    renderActor(gCurrentActorPointer, 0);
}

void func_global_asm_806970CC(void) {
    s16 temp_v0;
    s16 temp;
    s16 temp2;

    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unkFA = 9000;
    }
    func_global_asm_80696A6C();
    if ((gCurrentActorPointer->unkFC != 0) && (func_global_asm_806725A0(gCurrentActorPointer, gCurrentActorPointer->unkEE) == 0)) {
        playSoundAtActorPosition(gCurrentActorPointer, 0xF5, 0xFF, 0x7F, 0x1E);
        temp_v0 = func_global_asm_80672A70(gCurrentActorPointer->unkF4, gCurrentActorPointer->unkF6);
        temp = ((gCurrentActorPointer->unkEE) + 0x800) & 0xFFF;
        temp2 = (temp_v0 - temp);
        gCurrentActorPointer->unkEE = temp_v0 + temp2;
    }
}

void func_global_asm_80697184(void) {
    Actor *temp_a0;
    s16 i;

    for (i = 0; i < D_global_asm_807FBB34; i++) {
        temp_a0 = D_global_asm_807FB930[i].unk0;
        if (temp_a0->interactable & 4) {
            func_global_asm_80679200(temp_a0, gCurrentActorPointer, 8, 0, 0, 0);
        }
    }
}
