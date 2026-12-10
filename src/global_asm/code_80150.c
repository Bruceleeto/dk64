#include "common.h"

typedef struct {
    u16 unk0;
    u8 unk2; // Actor Spawner ID
    u8 unk3;
    s16 unk4; // Permanent Flag Index
} GlobalASMStruct47;

extern GlobalASMStruct47 D_global_asm_8074E7A0[];

s32 func_global_asm_8067B450(Actor *actor) {
    s32 new_var = 4;
    s16 spawner_id;
    s32 i;

    spawner_id = func_global_asm_80688E68(actor);
    for (i = 0; i < new_var; i++) {
        if ((current_map == D_global_asm_8074E7A0[i].unk0) && (spawner_id == D_global_asm_8074E7A0[i].unk2)) {
            return isFlagSet(D_global_asm_8074E7A0[i].unk4, FLAG_TYPE_PERMANENT);
        }
    }

    return FALSE;
}

// Jumptable, close, regalloc
// https://decomp.me/scratch/2C6WT
#if 1 // NMDRAFT func_global_asm_8067B4C8
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/func_global_asm_8067B4C8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8067B4C8(void) {
    Actor *temp_s0_218;
    GlobalASMStruct35 *var_v1_343;
    s32 var_v0_345;
    u8 temp_t2_219;
    u8 temp_t4_231;
    u8 temp_v0_329;
    u8 var_a0_341;
    u8 var_v0_232;
    void *temp_s2_45;
    void *temp_v0_265;

    temp_s2_45 = gCurrentActorPointer->AAD_as_array[0];
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        gCurrentActorPointer->animation_state->unk1C = malloc(0x10U);
        gCurrentActorPointer->animation_state->unk1C->unk0 = 0x7F;
        gCurrentActorPointer->animation_state->unk1C->unk1 = 2;
        gCurrentActorPointer->animation_state->unk1C->unk2 = (s16) (u32) ((gCurrentActorPointer->unk124->unk0 * 65536.0f) / 360.0f);
        gCurrentActorPointer->animation_state->unk1C->unk4 = 0;
        gCurrentActorPointer->animation_state->unk1C->unk6 = 0;
        M2C_FIELD(gCurrentActorPointer->animation_state->unk1C, s8 *, 8) = 0;
        M2C_FIELD(temp_s2_45, f32 *, 4) = (f32) gCurrentActorPointer->unk124->unk4;
        M2C_FIELD(temp_s2_45, f32 *, 8) = (f32) gCurrentActorPointer->unk124->unk8;
        M2C_FIELD(temp_s2_45, f32 *, 0xC) = (f32) gCurrentActorPointer->unk124->unkC;
        M2C_FIELD(temp_s2_45, f32 *, 0x10) = (f32) gCurrentActorPointer->unk124->unk10;
        M2C_FIELD(temp_s2_45, u8 *, 0x15) = M2C_BITWISE(u8, gCurrentActorPointer->unk124->unk14);
        if ((gCurrentActorPointer->unk124->unk18 == 1) && (func_global_asm_8067B450(gCurrentActorPointer) == 0)) {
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
        M2C_FIELD(temp_s2_45, Actor **, 0) = (Actor *) D_global_asm_807FBB70.unk1FC;
        gCurrentActorPointer->control_state = 1;
        M2C_FIELD(temp_s2_45, u8 *, 0x14) = 0xAU;
        gCurrentActorPointer->noclip_byte = 1;
        M2C_FIELD(temp_s2_45, Actor **, 0)->y_rotation = gCurrentActorPointer->y_rotation;
        playCutscene(NULL, (s16) M2C_FIELD(temp_s2_45, u8 *, 0x15), 1U);
    }
    temp_s0_218 = gCurrentActorPointer;
    temp_t2_219 = temp_s0_218->control_state;
    switch (temp_t2_219) {
    case 1:
        temp_t4_231 = M2C_FIELD(temp_s2_45, u8 *, 0x14) - 1;
        var_v0_232 = temp_t4_231 & 0xFF;
        M2C_FIELD(temp_s2_45, u8 *, 0x14) = temp_t4_231;
        if (var_v0_232 == 6) {
            func_global_asm_80614D00(gCurrentActorPointer, 1.0f, 0.0f);
            func_global_asm_80613CA8(gCurrentActorPointer, 0x346, 0.0f, 0.0f);
            var_v0_232 = M2C_FIELD(temp_s2_45, u8 *, 0x14);
        }
        if (var_v0_232 == 0) {
            gCurrentActorPointer->control_state = 2;
        }
        break;
    case 2:
        func_global_asm_80679200(M2C_FIELD(temp_s2_45, Actor **, 0), temp_s0_218, 0x40, 1U, 0, NULL);
        temp_v0_265 = M2C_FIELD(temp_s2_45, Actor **, 0)->AAD_as_array[0];
        M2C_FIELD(temp_v0_265, f32 *, 0xB0) = (f32) M2C_FIELD(temp_s2_45, f32 *, 8);
        M2C_FIELD(temp_v0_265, f32 *, 0xB4) = (f32) M2C_FIELD(temp_s2_45, f32 *, 0xC);
        M2C_FIELD(temp_v0_265, f32 *, 0xB8) = (f32) M2C_FIELD(temp_s2_45, f32 *, 0x10);
        func_global_asm_8067AAB8(gCurrentActorPointer, M2C_FIELD(temp_s2_45, Actor **, 0), gCurrentActorPointer->y_rotation, 0.0f, (s16) (s32) M2C_FIELD(temp_s2_45, f32 *, 4));
        func_global_asm_80679290(gCurrentActorPointer, (s32) gCurrentActorPointer, 0x800, 2U, 0, 0, 0xA);
        func_global_asm_80714998(2U);
        func_global_asm_807149B8(1U);
        func_global_asm_80714C08(&D_global_asm_8071FBC8, 2.0f, gCurrentActorPointer, 1, 2U);
        playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x17, 0xFFU, 0x7F, 0x19U, 0x1EU, 0.3f, 0U);
        gCurrentActorPointer->control_state += 1;
        M2C_FIELD(temp_s2_45, u8 *, 0x14) = 4U;
        break;
    case 3:
        temp_v0_329 = M2C_FIELD(temp_s2_45, u8 *, 0x14);
        M2C_FIELD(temp_s2_45, u8 *, 0x14) = (u8) (temp_v0_329 - 1);
        if (temp_v0_329 == 0) {
            gCurrentActorPointer->control_state = 0;
        }
        break;
    case 20:
        var_a0_341 = D_global_asm_807FBB70.unk254;
        var_v1_343 = &D_global_asm_807FBB70;
        var_v0_345 = 0;
        if ((s32) var_a0_341 > 0) {
            do {
                var_v0_345 += 1;
                if (var_v1_343->unk258[0] == 1) {
                    temp_s0_218->noclip_byte = 2;
                    gCurrentActorPointer->control_state = 0x15;
                    var_a0_341 = D_global_asm_807FBDC4;
                }
                var_v1_343 += 4;
            } while (var_v0_345 < (s32) var_a0_341);
        }
        if (func_global_asm_8067B450(temp_s0_218) != 0) {
            gCurrentActorPointer->shadow_opacity = 0xFF;
            gCurrentActorPointer->object_properties_bitfield |= 0x8000;
            gCurrentActorPointer->control_state = 0;
        }
        break;
    case 21:
        temp_s0_218->shadow_opacity += 0xA;
        if (gCurrentActorPointer->shadow_opacity >= 0xF1) {
            gCurrentActorPointer->object_properties_bitfield |= 0x8000;
            gCurrentActorPointer->control_state = 0;
        }
        break;
    }
    renderActor(temp_s0_218, 0U);
}
#endif

void func_global_asm_80613CA8(Actor*, s32, f32, f32);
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
void func_global_asm_8067B4C8(void) {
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
        if ((gCurrentActorPointer->unk124->unk18 == 1) && (func_global_asm_8067B450(gCurrentActorPointer) == 0)) {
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
                func_global_asm_80614D00(gCurrentActorPointer, 1.0f, 0.0f);
                func_global_asm_80613CA8(gCurrentActorPointer, 0x346, 0, 0);
            }
            if (aaD->unk14 == 0) {
                gCurrentActorPointer->control_state = 2;
            }
            break;
        case 2:
            func_global_asm_80679200(aaD->unk0, gCurrentActorPointer, 0x40, 1, 0, NULL);
            aaD2 = aaD->unk0->additional_actor_data;
            aaD2->unkB0 = aaD->unk8;
            aaD2->unkB4 = aaD->unkC;
            aaD2->unkB8 = aaD->unk10;
            func_global_asm_8067AAB8(gCurrentActorPointer, aaD->unk0, gCurrentActorPointer->y_rotation, 0.0f, aaD->unk4);
            func_global_asm_80679290(gCurrentActorPointer, gCurrentActorPointer, 0x800, 2, 0, 0, 0xA);
            func_global_asm_80714998(2);
            func_global_asm_807149B8(1);
            func_global_asm_80714C08(&D_global_asm_8071FBC8, 2.0f, gCurrentActorPointer, 1, 2);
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
            if (func_global_asm_8067B450(gCurrentActorPointer) != 0) {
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

void func_global_asm_8067BA3C(void) {
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->draw_distance = 2000;
    }
    func_global_asm_8067B4C8();
}

// Jumptable, close
// https://decomp.me/scratch/xIcYq
#if 1 // NMDRAFT func_global_asm_8067BA7C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/func_global_asm_8067BA7C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8067BA7C(s16 arg0) {
    Actor *temp_s0_42;
    s16 temp_v0_147;
    u8 temp_t9_69;

    temp_s0_42 = gCurrentActorPointer;
    if (!(temp_s0_42->object_properties_bitfield & 0x10) && (arg0 == 0x13)) {
        func_global_asm_80688370(temp_s0_42, 0, 0.5f);
        func_global_asm_806883C8(gCurrentActorPointer, 0, 0U);
        func_global_asm_8068839C(gCurrentActorPointer, 0, 0U);
        func_global_asm_8068842C(gCurrentActorPointer, 0, -1);
    }
    temp_t9_69 = temp_s0_42->control_state;
    switch (temp_t9_69) {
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
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        break;
    case 10:
        playSoundAtActorPosition(temp_s0_42, 0x31, 0xFFU, 0x7F, 1U);
        func_global_asm_807149B8(0U);
        func_global_asm_807149FC(1);
        drawSpriteAtPosition(&D_global_asm_8071FE08, 0.5f, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1] + 7.0f, gCurrentActorPointer->position.f[2]);
        func_global_asm_80689114(arg0, gCurrentActorPointer->position.f[0], (f32) ((f64) gCurrentActorPointer->position.f[1] + 8.3), gCurrentActorPointer->position.f[2], 0, 1.0f, gCurrentActorPointer);
        gCurrentActorPointer->control_state += 1;
        break;
    case 11:
        if (D_global_asm_807FBBA8 != 0) {
            temp_s0_42->control_state = 0x14;
        }
        break;
    case 20:
        if ((s32) arg0 == 0x95) {
            temp_s0_42->unk168 = 0x1E;
            gCurrentActorPointer->control_state = 0x15;
        }
        break;
    case 21:
        temp_v0_147 = temp_s0_42->unk168;
        if (temp_v0_147 != 0) {
            temp_s0_42->unk168 = temp_v0_147 - 1;
        } else {
            temp_s0_42->control_state = 0xA;
        }
        break;
    }
    if ((s32) arg0 == 0x13) {
        renderActor(gCurrentActorPointer, 0U);
    }
}
#endif

extern u8 D_global_asm_807FBBA8;

/*
void func_global_asm_8067BA7C(s32 arg0) {
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10) && (arg0 == 0x13)) {
        func_global_asm_80688370(gCurrentActorPointer, 0, 0.5f);
        func_global_asm_806883C8(gCurrentActorPointer, 0, 0);
        func_global_asm_8068839C(gCurrentActorPointer, 0, 0);
        func_global_asm_8068842C(gCurrentActorPointer, 0, -1);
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
            func_global_asm_807149B8(0);
            func_global_asm_807149FC(1);
            drawSpriteAtPosition(&D_global_asm_8071FE08, 0.5f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 7.0f, gCurrentActorPointer->z_position);
            func_global_asm_80689114(arg0, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 8.3, gCurrentActorPointer->z_position, 0, 1.0f, gCurrentActorPointer);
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

void func_global_asm_8067BC68(void) {
    func_global_asm_8067BA7C(0x13);
}

void func_global_asm_8067BC88(void) {
    func_global_asm_8067BA7C(0x13);
}

void func_global_asm_8067BCA8(void) {
    func_global_asm_8067BA7C(0x13);
}

void func_global_asm_8067BCC8(void) {
    func_global_asm_8067BA7C(0x13);
}

void func_global_asm_8067BCE8(void) {
    func_global_asm_8067BA7C(0x13);
}

void func_global_asm_8067BD08(void) {
    func_global_asm_8067BA7C(0x13);
}

extern u8 D_global_asm_807FBBA8;

void func_global_asm_8067BD28(void) {
    s32 phi_v1;
    PlayerAdditionalActorData *PaaD = gPlayerPointer->PaaD;

    phi_v1 = FALSE;
    if (D_global_asm_807FBBA8 && (PaaD->unk1F0 & 0x200000)) {
        phi_v1 = TRUE;
    }
    if (((gCurrentActorPointer->object_properties_bitfield & 0x10) == 0) || (phi_v1 != 0)) {
        func_global_asm_80689114(0x55, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0, 1.0f, gCurrentActorPointer);
    }
}

void func_global_asm_8067BDB8(void) {
    func_global_asm_8067BA7C(0x95);
    func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    gCurrentActorPointer->y_position = gCurrentActorPointer->floor;
}

typedef struct {
    u8 unk0;
    u8 unk1;
} AAD_8067BDF8;

void func_global_asm_8067BDF8(void) {
    s8 sp1F = 0;
    AAD_8067BDF8 *temp_a1 = gCurrentActorPointer->additional_actor_data;
    func_global_asm_8067BF84(0x13, temp_a1, &temp_a1->unk1, &sp1F);
}

typedef struct {
    s16 unk0;
    s8 unk2;
    s8 unk3;
    s8 unk4;
} AAD_global_asm_8067BE30;

void func_global_asm_8067BE30(void) {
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
        if (func_global_asm_8067BF84(aaD->unk0, &aaD->unk2, &aaD->unk3, &aaD->unk4)) {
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

void func_global_asm_8067BF4C(void) {
    AAD_8067BF4C *temp_v0 = gCurrentActorPointer->additional_actor_data;
    func_global_asm_8067BF84(0x1A, &temp_v0->unk2, &temp_v0->unk3, &temp_v0->unk4);
}

u8 func_global_asm_8067BF84(s16 arg0, u8 *arg1, u8 *arg2, u8 *arg3) {
    u8 sp47;
    f32 d;
    f32 minDistance;
    u8 playerIndex;
    f32 dz;
    f32 dx;

    sp47 = 0;
    minDistance = 99999.0f;
    if (gCurrentActorPointer->object_properties_bitfield & 0x10) {
        func_global_asm_80688370(gCurrentActorPointer, 0, 0.5f);
        func_global_asm_806883C8(gCurrentActorPointer, 0, 0);
        func_global_asm_8068839C(gCurrentActorPointer, 0, 0);
        func_global_asm_8068842C(gCurrentActorPointer, 0, -1);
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
        func_global_asm_806651FC(gCurrentActorPointer);
        func_global_asm_80665564(gCurrentActorPointer, 0);
        if (func_global_asm_80672BD4(gCurrentActorPointer) != 0) {
            *arg2 = 1;
        } else {
            *arg2 = 0;
        }
    }
    if (sp47) {
        func_global_asm_80689114(arg0, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 8.3, gCurrentActorPointer->z_position, 0, 1.0f, gCurrentActorPointer);
        if (gCurrentActorPointer->object_properties_bitfield & 0x10) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x31, 0xFF, 0x7F, 1);
            func_global_asm_807149B8(0);
            func_global_asm_807149FC(1);
            drawSpriteAtPosition(&D_global_asm_8071FE08, 0.5f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 7.0f, gCurrentActorPointer->z_position);
        }
    }
    if (*arg2 != 0) {
        gCurrentActorPointer->y_velocity = -10.0f;
        func_global_asm_806651FC(gCurrentActorPointer);
        func_global_asm_80665564(gCurrentActorPointer, 0);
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

void func_global_asm_8067C2B8(void) {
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
            func_global_asm_80604CBC(gCurrentActorPointer, 0x10C, 0, 1, 0, 0xFF, 1.0f, 0);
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
        func_global_asm_80665160(gCurrentActorPointer, gCurrentActorPointer->unkEE, gCurrentActorPointer->unkEE);
        func_global_asm_806651FC(gCurrentActorPointer);
        func_global_asm_80665564(gCurrentActorPointer, 0.0f);
        gCurrentActorPointer->y_position = gCurrentActorPointer->floor;
        if (temp_v0->unk8 == 0) {
            gCurrentActorPointer->noclip_byte = 0x3C;
        }
    } else {
        if ((temp_v0->unk0 != 0) && (gCurrentActorPointer->unkB8 == 0.0)) {
            temp_v0->unk0 = 0;
            func_global_asm_80605314(gCurrentActorPointer, 0);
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
        func_global_asm_80665160(gCurrentActorPointer, gCurrentActorPointer->unkEE, gCurrentActorPointer->unkEE);
        func_global_asm_806651FC(gCurrentActorPointer);
        func_global_asm_80665564(gCurrentActorPointer, 0.0f);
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

void func_global_asm_8067C67C(void) {
    func_global_asm_8067C71C();
}

void func_global_asm_8067C69C(void) {
    func_global_asm_8067C71C();
}

void func_global_asm_8067C6BC(void) {
    func_global_asm_8067C71C();
}

void func_global_asm_8067C6DC(void) {
    func_global_asm_8069B908();
}

void func_global_asm_8067C6FC(void) {
    func_global_asm_8067C71C();
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_8067C71C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/func_global_asm_8067C71C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s16 D_global_asm_807502D0;
extern f32 D_global_asm_807502E4;
extern M2C_UNK D_global_asm_80753444;
extern u8 D_global_asm_807FBBA9;
extern f32 D_global_asm_807FBC60;
extern f32 D_global_asm_807FBC64;

void func_global_asm_8067C71C(void) {
    Actor *temp_s0_1137;
    Actor *temp_s0_127;
    Actor *temp_s0_1369;
    Actor *temp_s0_1469;
    Actor *temp_s0_239;
    Actor *temp_s0_329;
    Actor118 *temp_v0_726;
    ActorAnimationState *temp_v0_1393;
    GlobalASMStruct35 *var_v0_202;
    enum actors_e temp_v0_1219;
    enum actors_e temp_v0_958;
    f32 temp_f0_488;
    f32 temp_f14_605;
    f32 temp_f18_610;
    f32 var_f0_1071;
    f32 var_f2_632;
    f64 temp_f0_379;
    s16 temp_a0_750;
    s16 var_v0_1474;
    s32 temp_t3_418;
    u16 temp_t4_1215;
    u32 temp_t2_926;
    u32 temp_t4_844;
    u32 temp_t5_650;
    u32 var_v1_653;
    u8 temp_v0_1037;
    u8 temp_v0_1287;
    u8 temp_v0_1346;
    u8 temp_v0_794;
    u8 var_v1_1140;
    u8 var_v1_330;
    void *temp_s1_120;

    temp_s1_120 = gCurrentActorPointer->AAD_as_array[0];
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        gCurrentActorPointer->unkFA = 0x270F;
        M2C_FIELD(temp_s1_120, u8 *, 0x38) = 0U;
        M2C_FIELD(temp_s1_120, u8 *, 0x39) = 0U;
        temp_s0_127 = gCurrentActorPointer;
        if (temp_s0_127->unk58 == ACTOR_TNT_BARREL) {
            temp_s0_127->object_properties_bitfield |= 0x1000;
            func_global_asm_807149B8(1U);
            func_global_asm_807149FC(-1);
            func_global_asm_807149A8((s16) (s32) ((f64) gCurrentActorPointer->draw_distance * 0.75));
            func_global_asm_80714C08(&D_global_asm_8072030C, 0.14f, gCurrentActorPointer, 1, 2U);
            func_global_asm_8066EA90(gCurrentActorPointer, 3);
        }
        temp_s0_127->floor = 99999.0f;
        func_global_asm_80665564(gCurrentActorPointer, 0.0f);
        if (func_global_asm_80672BD4(gCurrentActorPointer) != 0) {
            gCurrentActorPointer->control_state = 2;
            gCurrentActorPointer->unk68 |= 1;
            M2C_FIELD(temp_s1_120, s32 *, 0xC) = 0x1E;
            gCurrentActorPointer->noclip_byte = 2;
            M2C_FIELD(temp_s1_120, f32 *, 8) = 360.0f;
            M2C_FIELD(temp_s1_120, f32 *, 0x14) = 0.0f;
        }
        gCurrentActorPointer->unk68 |= 0x40;
    }
    var_v0_202 = &D_global_asm_807FBB70;
    if (D_global_asm_807FBB70.unk24 != 0) {
        if (M2C_FIELD(temp_s1_120, u8 *, 0x39) == 0) {
            M2C_FIELD(temp_s1_120, Actor **, 0) = (Actor *) M2C_FIELD(&D_global_asm_807FBB70, Actor **, 0x28);
            gCurrentActorPointer->control_state = 1;
            M2C_FIELD(temp_s1_120, f32 *, 8) = 360.0f;
            func_global_asm_806791EC(gCurrentActorPointer, 0x8000);
            func_global_asm_8067A170(M2C_FIELD(temp_s1_120, Actor **, 0), 1U);
            gCurrentActorPointer->noclip_byte = 0x2C;
            func_global_asm_80724874(gCurrentActorPointer);
        } else {
            func_global_asm_806CF4B8(gCurrentActorPointer);
        }
        var_v0_202 = &D_global_asm_807FBB70;
    }
    temp_s0_239 = gCurrentActorPointer;
    if (var_v0_202->unk25 != 0) {
        temp_s0_239->control_state = 2;
        M2C_FIELD(temp_s1_120, s32 *, 0xC) = 0x1E;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_806791DC(gCurrentActorPointer, 0x8000);
        var_v0_202 = &D_global_asm_807FBB70;
    }
    if (((var_v0_202->unk15 != 0) || (var_v0_202->unk200 == 9)) && (M2C_FIELD(temp_s1_120, u8 *, 0x39) == 0)) {
        temp_s0_239->control_state = 4;
        func_global_asm_806CF4B8(gCurrentActorPointer);
        var_v0_202 = &D_global_asm_807FBB70;
    }
    if ((M2C_FIELD(temp_s1_120, u8 *, 0x39) != 0) && ((var_v0_202->unk15 != 0) || (var_v0_202->unk200 == 9))) {
        temp_s0_239->noclip_byte = 1;
    }
    if (var_v0_202->unk2C != 0) {
        temp_s0_239->control_state = 3;
        gCurrentActorPointer->noclip_byte = 0x3C;
        func_global_asm_806791DC(gCurrentActorPointer, 0x8000);
        gCurrentActorPointer->y_rotation = D_global_asm_807FBB70.unk36;
        gCurrentActorPointer->unkEE = D_global_asm_807FBB70.unk36;
        gCurrentActorPointer->y_velocity = D_global_asm_807FBB70.unk30;
        M2C_FIELD(temp_s1_120, u8 *, 0x18) = 0U;
        M2C_FIELD(temp_s1_120, u16 *, 0x1A) = 0U;
        M2C_FIELD(temp_s1_120, u32 *, 4) = (u32) object_timer;
        gCurrentActorPointer->unkB8 = (f32) D_global_asm_807FBB70.unk34;
        func_global_asm_8067A170(M2C_FIELD(temp_s1_120, Actor **, 0), 1U);
    }
    func_global_asm_8067ACB4(temp_s0_239);
    temp_s0_329 = gCurrentActorPointer;
    var_v1_330 = temp_s0_329->control_state;
    switch (var_v1_330) {                           /* switch 1 */
    case 0:                                         /* switch 1 */
        temp_s0_329->noclip_byte = 2;
        M2C_FIELD(temp_s1_120, f32 *, 8) = 360.0f;
        M2C_FIELD(temp_s1_120, f32 *, 0x14) = 0.0f;
        func_global_asm_8066E6C8(gCurrentActorPointer, 0, 1U);
        func_global_asm_8066E6C8(gCurrentActorPointer, 1, 0U);
        gCurrentActorPointer->unk68 |= 1;
block_105:
        var_v1_330 = gCurrentActorPointer->control_state;
        break;
    case 1:                                         /* switch 1 */
        func_global_asm_8066E6C8(temp_s0_329, 0, 0U);
        func_global_asm_8066E6C8(gCurrentActorPointer, 1, 0U);
        M2C_FIELD(temp_s1_120, f32 *, 8) = (f32) M2C_FIELD(M2C_FIELD(temp_s1_120, Actor **, 0)->AAD_as_array[0], f32 *, 0x1BC);
        temp_f0_379 = (f64) M2C_FIELD(temp_s1_120, f32 *, 8);
        if (temp_f0_379 < 0.0) {
            M2C_FIELD(temp_s1_120, f32 *, 8) = (f32) (temp_f0_379 + 360.0);
        }
        M2C_FIELD(temp_s1_120, f32 *, 0x10) = (f32) (((f64) M2C_FIELD(temp_s1_120, Actor **, 0)->y_rotation / 4095.0) * 360.0);
        gCurrentActorPointer->unk68 &= 0xFFFE;
        goto block_105;
    case 2:                                         /* switch 1 */
        func_global_asm_8066E6C8(temp_s0_329, 0, 1U);
        func_global_asm_8066E6C8(gCurrentActorPointer, 1, 0U);
        temp_t3_418 = M2C_FIELD(temp_s1_120, s32 *, 0xC) - 1;
        M2C_FIELD(temp_s1_120, s32 *, 0xC) = temp_t3_418;
        if (temp_t3_418 == 0) {
            gCurrentActorPointer->control_state = 0;
        } else if (func_global_asm_80672BD4(gCurrentActorPointer) != 0) {
            M2C_FIELD(temp_s1_120, s32 *, 0xC) = 0x1E;
        }
        M2C_FIELD(temp_s1_120, f32 *, 8) = (f32) ((f64) M2C_FIELD(temp_s1_120, f32 *, 8) + 16.0);
        if ((f64) M2C_FIELD(temp_s1_120, f32 *, 8) > 360.0) {
            M2C_FIELD(temp_s1_120, f32 *, 8) = 360.0f;
        }
        gCurrentActorPointer->y_velocity = -200.0f;
        gCurrentActorPointer->unkB8 = 0.0f;
        gCurrentActorPointer->unk68 |= 1;
        goto block_105;
    case 3:                                         /* switch 1 */
        func_global_asm_8066E6C8(temp_s0_329, 0, 1U);
        func_global_asm_8066E6C8(gCurrentActorPointer, 1, 1U);
        gCurrentActorPointer->y_velocity += D_global_asm_807502E4;
        temp_f0_488 = (f32) D_global_asm_807502D0;
        if (gCurrentActorPointer->y_velocity < temp_f0_488) {
            gCurrentActorPointer->y_velocity = temp_f0_488;
        }
        M2C_FIELD(temp_s1_120, f32 *, 0x14) = (f32) (M2C_FIELD(temp_s1_120, f32 *, 0x14) - 10.0f);
        if ((gCurrentActorPointer->unkFC != 0) && (func_global_asm_806725A0(gCurrentActorPointer, gCurrentActorPointer->y_rotation) == 0)) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x23, 0xFFU, 0x7F, 1U);
            playSoundAtActorPosition(gCurrentActorPointer, 0x17, 0xFFU, 0x7F, 1U);
            gCurrentActorPointer->control_state = 8;
        }
        gCurrentActorPointer->unk68 &= 0xFFFE;
        goto block_105;
    case 4:                                         /* switch 1 */
        M2C_FIELD(temp_s1_120, u8 *, 0x39) = 1U;
        gCurrentActorPointer->control_state = 8;
        goto block_105;
    case 5:                                         /* switch 1 */
        func_global_asm_8066E6C8(temp_s0_329, 0, 1U);
        func_global_asm_8066E6C8(gCurrentActorPointer, 1, 1U);
        M2C_FIELD(temp_s1_120, f32 *, 0x28) = (f32) ((f64) M2C_FIELD(temp_s1_120, f32 *, 0x28) - 3.0);
        if ((f64) M2C_FIELD(temp_s1_120, f32 *, 0x28) < 270.0) {
            M2C_FIELD(temp_s1_120, f32 *, 0x28) = 270.0f;
        }
        gCurrentActorPointer->position.f[1] = M2C_FIELD(temp_s1_120, f32 *, 0x1C) + (f32) ((f64) func_global_asm_80612D1C((f32) ((f64) (f32) M2C_FIELD(temp_s1_120, s32 *, 0x20) / 12.6)) * 1.5);
        temp_f14_605 = M2C_FIELD(temp_s1_120, f32 *, 0x24);
        temp_f18_610 = func_global_asm_80612D1C((f32) ((f64) (f32) M2C_FIELD(temp_s1_120, s32 *, 0x20) / 9.34)) * 7.0f;
        M2C_FIELD(temp_s1_120, s32 *, 0x20) = (s32) (M2C_FIELD(temp_s1_120, s32 *, 0x20) + 1);
        M2C_FIELD(temp_s1_120, f32 *, 8) = (f32) (M2C_FIELD(temp_s1_120, f32 *, 0x28) + temp_f18_610);
        var_f2_632 = (f32) ((f64) (f32) ((f64) (f32) (-5.0 - (f64) temp_f14_605) / -5.0) * -0.5);
        if (D_global_asm_807FBBA9 == 0) {
            var_f2_632 = (f32) (0.0 - (f64) (f32) (-0.5 - (f64) var_f2_632));
        }
        M2C_FIELD(temp_s1_120, f32 *, 0x24) = (f32) (temp_f14_605 + var_f2_632);
        gCurrentActorPointer->position.f[1] += M2C_FIELD(temp_s1_120, f32 *, 0x24);
        temp_t5_650 = M2C_FIELD(temp_s1_120, u32 *, 0x2C) - 1;
        M2C_FIELD(temp_s1_120, u32 *, 0x2C) = temp_t5_650;
        var_v1_653 = temp_t5_650;
        if ((temp_t5_650 == 0) || (temp_t5_650 == 5) || (temp_t5_650 == 0xA) || (temp_t5_650 == 0xF) || (temp_t5_650 == 0x14) || (temp_t5_650 == 0x1A)) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x55, 0xFFU, (s16) (0xA7 - (var_v1_653 * 2)), 0U);
            var_v1_653 = M2C_FIELD(temp_s1_120, u32 *, 0x2C);
        }
        if ((var_v1_653 == 0) || (gCurrentActorPointer->unkAC < gCurrentActorPointer->floor)) {
            gCurrentActorPointer->control_state = 6;
            if ((f64) func_global_asm_80612D1C((f32) ((f64) (f32) M2C_FIELD(temp_s1_120, s32 *, 0x20) / 9.34)) > 0.0) {
                M2C_FIELD(temp_s1_120, u8 *, 0x30) = 1U;
            } else {
                M2C_FIELD(temp_s1_120, u8 *, 0x30) = 0U;
            }
            M2C_FIELD(temp_s1_120, f32 *, 0x34) = 0.1f;
        }
        gCurrentActorPointer->y_velocity = 0.0f;
        gCurrentActorPointer->unkB8 = 35.0f;
        gCurrentActorPointer->unk68 |= 1;
        func_global_asm_807245F0(gCurrentActorPointer, 0U);
        temp_v0_726 = gCurrentActorPointer->unk118;
        if (temp_v0_726->unkC == 0) {
            gCurrentActorPointer->unkEE = temp_v0_726->unkE;
            gCurrentActorPointer->unkB8 = (f32) gCurrentActorPointer->unk118->unk10;
        } else {
            gCurrentActorPointer->unkB8 = 0.0f;
        }
        if (gCurrentActorPointer->unkFC != 0) {
            temp_a0_750 = gCurrentActorPointer->unkEE;
            func_global_asm_80672680(temp_a0_750, temp_a0_750, gCurrentActorPointer->unkF4, gCurrentActorPointer->unkF6, &gCurrentActorPointer->unkF2);
            gCurrentActorPointer->unkEE = gCurrentActorPointer->unkF2;
        }
        goto block_105;
    case 6:                                         /* switch 1 */
        if (((u32) (func_global_asm_806119A0() / 100000U) % 3U) == 0) {
            func_global_asm_807149B8(1U);
            func_global_asm_807149FC(-1);
            func_global_asm_8071498C(func_global_asm_80718BF4);
            drawSpriteAtPosition(&D_global_asm_8071FC40, 0.0f, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2]);
        }
        temp_v0_794 = M2C_FIELD(temp_s1_120, u8 *, 0x30);
        if (temp_v0_794 != 0) {
            if (temp_v0_794 == 1) {
                M2C_FIELD(temp_s1_120, f32 *, 8) = (f32) ((f64) M2C_FIELD(temp_s1_120, f32 *, 8) + 1.5);
                if ((f64) M2C_FIELD(temp_s1_120, f32 *, 8) > 360.0) {
                    M2C_FIELD(temp_s1_120, f32 *, 8) = 360.0f;
                }
            }
        } else {
            M2C_FIELD(temp_s1_120, f32 *, 8) = (f32) ((f64) M2C_FIELD(temp_s1_120, f32 *, 8) - 1.5);
            if ((f64) M2C_FIELD(temp_s1_120, f32 *, 8) < 0.0) {
                M2C_FIELD(temp_s1_120, f32 *, 8) = 0.0f;
            }
        }
        temp_t4_844 = M2C_FIELD(temp_s1_120, u32 *, 0x2C) + 1;
        M2C_FIELD(temp_s1_120, u32 *, 0x2C) = temp_t4_844;
        if (!(temp_t4_844 & 3) && (temp_t4_844 < 0x1DU)) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x55, (0xC0 - (temp_t4_844 * 6)) & 0xFF, (s16) ((temp_t4_844 * 2) + 0x50), 0U);
        }
        M2C_FIELD(temp_s1_120, f32 *, 0x34) = (f32) ((f64) M2C_FIELD(temp_s1_120, f32 *, 0x34) + 2.0);
        if ((f64) M2C_FIELD(temp_s1_120, f32 *, 0x34) > 40.0) {
            M2C_FIELD(temp_s1_120, f32 *, 0x34) = 40.0f;
        }
        gCurrentActorPointer->y_velocity = -M2C_FIELD(temp_s1_120, f32 *, 0x34);
        gCurrentActorPointer->unkB8 = 0.0f;
        if ((f64) gCurrentActorPointer->distance_from_floor < 0.5) {
            gCurrentActorPointer->control_state = 7;
            M2C_FIELD(temp_s1_120, u32 *, 0x2C) = 0x78U;
        }
        gCurrentActorPointer->unk68 &= 0xFFFE;
        goto block_105;
    case 7:                                         /* switch 1 */
        temp_s0_329->position.f[1] = (f32) ((f64) temp_s0_329->position.f[1] - 0.15);
        temp_t2_926 = M2C_FIELD(temp_s1_120, u32 *, 0x2C) - 1;
        M2C_FIELD(temp_s1_120, u32 *, 0x2C) = temp_t2_926;
        if (temp_t2_926 == 0) {
            gCurrentActorPointer->control_state = 4;
        }
        gCurrentActorPointer->unk68 &= 0xFFFE;
        goto block_105;
    case 8:                                         /* switch 1 */
        if ((D_global_asm_807FBB64 & 1) && (func_global_asm_8061CB50() != 0)) {
            deleteActor(gCurrentActorPointer);
        } else {
            temp_v0_958 = gCurrentActorPointer->unk58;
            switch (temp_v0_958) {                  /* switch 2; irregular */
            case ACTOR_TNT_BARREL:                  /* switch 2 */
                func_global_asm_8067E278(1U, 1U);
                gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
                gCurrentActorPointer->shadow_opacity = 0;
                gCurrentActorPointer->control_state = 9;
                M2C_FIELD(temp_s1_120, u8 *, 0x3A) = 0x14U;
                if (!(D_global_asm_807FBB64 & 1)) {
                    func_global_asm_8066EA64(gCurrentActorPointer, 3);
                }
                func_global_asm_8066EA90(gCurrentActorPointer, 1);
                func_global_asm_8066EA90(gCurrentActorPointer, 2);
                break;
            case ACTOR_BARREL_BANANA:               /* switch 2 */
                spawnActor(ACTOR_BOSS_KROOL_PEEL, 0xE5);
                moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentActorPointer, 0.15f);
                gLastSpawnedActor->unk11C = gCurrentActorPointer->unk11C;
                gCurrentActorPointer->unk11C = NULL;
                gLastSpawnedActor->position.f[1] = gCurrentActorPointer->floor;
            default:                                /* switch 2 */
block_97:
                func_global_asm_8067DCC0();
                deleteActor(gCurrentActorPointer);
                break;
            case ACTOR_BARREL:                      /* switch 2 */
                M2C_FIELD(func_menu_80029EF8, s8 *, 0xA8) = (s8) (M2C_FIELD(func_menu_80029EF8, s8 *, 0xA8) - 1);
                goto block_97;
            }
        }
        goto block_105;
    case 9:                                         /* switch 1 */
        temp_v0_1037 = M2C_FIELD(temp_s1_120, u8 *, 0x3A);
        if (temp_v0_1037 == 0) {
            deleteActor(temp_s0_329);
        } else {
            M2C_FIELD(temp_s1_120, u8 *, 0x3A) = (u8) (temp_v0_1037 - 1);
        }
        var_f0_1071 = (f32) ((f64) ((f32) M2C_FIELD(temp_s1_120, u8 *, 0x3A) / 20.0f) * 200.0);
        if ((f64) var_f0_1071 > 130.0) {
            var_f0_1071 = 200.0f;
        }
        createLight(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0.0f, 0.0f, 0.0f, var_f0_1071, 0U, 0xFFU, 0xFFU, 0xFFU);
        func_global_asm_8061EF4C(M2C_FIELD(gPlayerPointer->AAD_as_array[0], Actor **, 0x104), 5U, 0xAU, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 200.0f, 400.0f);
        goto block_105;
    }
    if ((var_v1_330 == 2) || (var_v1_330 == 3) || (var_v1_330 == 5) || (var_v1_330 == 6)) {
        if (var_v1_330 != 5) {
            temp_s0_329->unkEE = temp_s0_329->y_rotation;
        }
        func_global_asm_806651FC(temp_s0_329);
        func_global_asm_80665564(gCurrentActorPointer, 7.0f);
        temp_s0_1137 = gCurrentActorPointer;
        var_v1_1140 = temp_s0_1137->control_state;
        if ((var_v1_1140 == 2) && (M2C_FIELD(temp_s1_120, f32 *, 8) == 360.0f) && ((temp_s0_1137->position.f[1] - temp_s0_1137->unk8C) < -2.0f) && (D_global_asm_807FBB64 & 1)) {
            func_global_asm_806CF4B8(temp_s0_1137);
            gCurrentActorPointer->control_state = 4;
            M2C_FIELD(temp_s1_120, u8 *, 0x39) = 1U;
            var_v1_1140 = gCurrentActorPointer->control_state;
        }
        if ((var_v1_1140 == 3) && (temp_s0_1137->unk58 == ACTOR_TNT_BARREL) && ((u32) *(&D_global_asm_80753444 + (D_global_asm_807FD584 * 2)) < (u32) (object_timer - M2C_FIELD(temp_s1_120, u32 *, 4)))) {
            temp_s0_1137->control_state = 4;
            var_v1_1140 = gCurrentActorPointer->control_state;
        }
        if ((var_v1_1140 == 3) && (temp_s0_1137->unk6A & 1) && !(temp_s0_1137->unk6C & 1)) {
            temp_s0_1137->y_velocity = 140.0f;
            temp_t4_1215 = M2C_FIELD(temp_s1_120, u16 *, 0x1A) + 1;
            M2C_FIELD(temp_s1_120, u16 *, 0x1A) = temp_t4_1215;
            temp_v0_1219 = gCurrentActorPointer->unk58;
            if (((temp_v0_1219 == ACTOR_TNT_BARREL) && ((temp_t4_1215 & 0xFFFF) == 4)) || ((temp_v0_1219 == ACTOR_BARREL_BANANA) && (M2C_FIELD(temp_s1_120, u16 *, 0x1A) == 2))) {
                gCurrentActorPointer->control_state = 4;
            }
            playSoundAtActorPosition(gCurrentActorPointer, 0x32, 0xFFU, 0x7F, 1U);
            var_v1_1140 = gCurrentActorPointer->control_state;
        }
        if ((var_v1_1140 == 2) && (temp_s0_1137->unk6A & 4)) {
            temp_s0_1137->control_state = 5;
            gCurrentActorPointer->position.f[1] = gCurrentActorPointer->unkAC;
            M2C_FIELD(temp_s1_120, u32 *, 0x2C) = 0x3E8U;
            M2C_FIELD(temp_s1_120, s32 *, 0x20) = 0;
            M2C_FIELD(temp_s1_120, f32 *, 0x28) = (f32) M2C_FIELD(temp_s1_120, f32 *, 8);
            M2C_FIELD(temp_s1_120, f32 *, 0x1C) = (f32) ((f64) gCurrentActorPointer->position.f[1] - 1.5);
            var_v1_1140 = gCurrentActorPointer->control_state;
        }
        if (var_v1_1140 == 5) {
            M2C_FIELD(temp_s1_120, f32 *, 0x1C) = (f32) temp_s0_1137->unkAC;
            var_v1_1140 = gCurrentActorPointer->control_state;
        }
        if ((var_v1_1140 == 3) && (temp_s0_1137->unk6A & 4) && (M2C_FIELD(temp_s1_120, u8 *, 0x19) == 0)) {
            temp_v0_1287 = M2C_FIELD(temp_s1_120, u8 *, 0x18);
            switch (temp_v0_1287) {                 /* switch 3; irregular */
            default:                                /* switch 3 */
                temp_s0_1137->control_state = 5;
                gCurrentActorPointer->position.f[1] = gCurrentActorPointer->unkAC;
                M2C_FIELD(temp_s1_120, u32 *, 0x2C) = 0x3E8U;
                M2C_FIELD(temp_s1_120, s32 *, 0x20) = 0;
                M2C_FIELD(temp_s1_120, f32 *, 0x28) = (f32) M2C_FIELD(temp_s1_120, f32 *, 8);
                M2C_FIELD(temp_s1_120, f32 *, 0x1C) = (f32) ((f64) gCurrentActorPointer->position.f[1] - 1.5);
                break;
            case 0:                                 /* switch 3 */
                temp_s0_1137->y_velocity = 180.0f;
                break;
            case 1:                                 /* switch 3 */
                temp_s0_1137->y_velocity = 140.0f;
                break;
            case 2:                                 /* switch 3 */
                temp_s0_1137->y_velocity = 100.0f;
                break;
            }
            M2C_FIELD(temp_s1_120, u8 *, 0x19) = 3U;
            M2C_FIELD(temp_s1_120, u8 *, 0x18) = (u8) (M2C_FIELD(temp_s1_120, u8 *, 0x18) + 1);
            gCurrentActorPointer->unkB8 = (f32) ((f64) gCurrentActorPointer->unkB8 - 20.0);
        } else {
            temp_v0_1346 = M2C_FIELD(temp_s1_120, u8 *, 0x19);
            if (temp_v0_1346 != 0) {
                M2C_FIELD(temp_s1_120, u8 *, 0x19) = (u8) (temp_v0_1346 - 1);
            }
        }
        temp_s0_1137->unkDC = 0x3FF;
        gCurrentActorPointer->unkDE = 0x3FF;
    } else {
        temp_s0_329->locked_to_pad = 0;
        gCurrentActorPointer->unk6A &= 0xFBF7;
    }
    M2C_FIELD(temp_s1_120, u8 *, 0x38) = (u8) gCurrentActorPointer->control_state;
    temp_s0_1369 = gCurrentActorPointer;
    if (temp_s0_1369->control_state != 9) {
        func_global_asm_8065D254(temp_s0_1369, 0x3C8, 0x40, 0x40, 0xC, 0xC, 1U, 0x64, 0x78U, 0, 1.0f);
    }
    temp_v0_1393 = temp_s0_1369->animation_state;
    guScaleF((f32 (*)[4]) &spB4[0], temp_v0_1393->scale[0], temp_v0_1393->scale[1], temp_v0_1393->scale[2]);
    guRotateF((f32 (*)[4]) &sp74[0], M2C_FIELD(temp_s1_120, f32 *, 0x14), 0.0f, 1.0f, 0.0f);
    guMtxCatF((f32 (*)[4]) &spB4[0], (f32 (*)[4]) &sp74[0], (f32 (*)[4]) &spB4[0]);
    guRotateF((f32 (*)[4]) &sp74[0], (f32) (((f64) gCurrentActorPointer->y_rotation / 4095.0) * 360.0), 0.0f, 1.0f, 0.0f);
    guMtxCatF((f32 (*)[4]) &spB4[0], (f32 (*)[4]) &sp74[0], (f32 (*)[4]) &spB4[0]);
    guRotateF((f32 (*)[4]) &sp74[0], M2C_FIELD(temp_s1_120, f32 *, 8) - D_global_asm_807FBC60, 1.0f, 0.0f, 0.0f);
    guMtxCatF((f32 (*)[4]) &spB4[0], (f32 (*)[4]) &sp74[0], (f32 (*)[4]) &spB4[0]);
    guRotateF((f32 (*)[4]) &sp74[0], (M2C_FIELD(temp_s1_120, f32 *, 0x10) + 90.0f) - D_global_asm_807FBC64, 0.0f, 1.0f, 0.0f);
    guMtxCatF((f32 (*)[4]) &spB4[0], (f32 (*)[4]) &sp74[0], (f32 (*)[4]) &spB4[0]);
    temp_s0_1469 = gCurrentActorPointer;
    if (temp_s0_1469->control_state == 3) {
        var_v0_1474 = temp_s0_1469->unkDE;
        if (var_v0_1474 < 0x3E8) {
            guRotateF((f32 (*)[4]) &sp74[0], (f32) -(((f64) temp_s0_1469->unkDC / 4095.0) * 360.0), 0.0f, 1.0f, 0.0f);
            guMtxCatF((f32 (*)[4]) &spB4[0], (f32 (*)[4]) &sp74[0], (f32 (*)[4]) &spB4[0]);
            var_v0_1474 = gCurrentActorPointer->unkDE;
        }
        guRotateF((f32 (*)[4]) &sp74[0], (f32) (90.0 - (((f64) var_v0_1474 / 4095.0) * 360.0)), 1.0f, 0.0f, 0.0f);
        guMtxCatF((f32 (*)[4]) &spB4[0], (f32 (*)[4]) &sp74[0], (f32 (*)[4]) &spB4[0]);
        if (gCurrentActorPointer->unkDE < 0x3E8) {
            guRotateF((f32 (*)[4]) &sp74[0], (f32) (((f64) gCurrentActorPointer->unkDC / 4095.0) * 360.0), 0.0f, 1.0f, 0.0f);
            guMtxCatF((f32 (*)[4]) &spB4[0], (f32 (*)[4]) &sp74[0], (f32 (*)[4]) &spB4[0]);
        }
    }
    guTranslateF((f32 (*)[4]) &sp74[0], temp_s0_1469->position.f[0], temp_s0_1469->position.f[1], temp_s0_1469->position.f[2]);
    guMtxCatF((f32 (*)[4]) &spB4[0], (f32 (*)[4]) &sp74[0], (f32 (*)[4]) &gCurrentActorPointer->unkC);
}
#endif

int func_global_asm_8071910C(); // TODO: Signature

void func_global_asm_8067DCC0(void) {
    f32 scale;
    s32 temp_s0;
    s32 i;
    s32 pad;

    scale = gCurrentActorPointer->animation_state->scale_y / 0.15;
    func_global_asm_8060E7EC(0, 0xB4, 0xA);
    func_global_asm_807149B8(0);
    func_global_asm_807149FC(1);
    drawSpriteAtPosition(&D_global_asm_8071FE08, scale * 0.75, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position);
    playSoundAtActorPosition(gCurrentActorPointer, 0x23, 0xFF, 0x7F, 1);
    for (i = 0; i < 7; i++) {
        temp_s0 = (s32)(func_global_asm_806119A0() / 10000U) % 3;
        func_global_asm_807149B8(1);
        func_global_asm_807149FC(0xA);
        func_global_asm_8071498C(func_global_asm_8071910C);
        func_global_asm_80714998(2);
        func_global_asm_80714950(2);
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

void func_global_asm_8067DF44(f32 x, f32 y, f32 z, f32 arg3, u8 arg4, u8 arg5) {
    f64 sp80;
    f32 sp7C;
    f32 randomZOffset;
    f32 randomXOffset;
    f32 randomYOffset;
    s32 i;

    if (arg5 != 0) {
        playSoundAtPosition(x, y, z, 0xF6, 0xFF, 0x7F, 0x19, 0x1E, 0.3f, 0);
    }
    func_global_asm_807149B8(1);
    func_global_asm_8071498C(func_global_asm_8071B89C);
    drawSpriteAtPosition(&D_global_asm_80720120, 0.0f, x, y + 5.0f, z);
    sp80 = arg3;
    sp7C = arg3 * 1.5;
    for (i = 0; i < 5; i++) {
        randomXOffset = (RandClamp(20) - 0xA) * arg3;
        randomYOffset = (RandClamp(20) - 0xA) * arg3;
        randomZOffset = (RandClamp(20) - 0xA) * arg3;
        func_global_asm_8071496C(4);
        func_global_asm_807149B8(1);
        func_global_asm_807149FC(1);
        func_global_asm_8071498C(func_global_asm_8071BB14);
        drawSpriteAtPosition(&D_global_asm_80720340, sp7C, x + randomXOffset, y + randomYOffset, z + randomZOffset);
    }
    func_global_asm_8071496C(4);
    func_global_asm_807149B8(1);
    func_global_asm_807149FC(1);
    func_global_asm_8071498C(func_global_asm_8071BB14);
    drawSpriteAtPosition(&D_global_asm_80720340, sp7C, x, y, z);
    if (arg4 != 0) {
        for (i = 0; i < 0xC; i++) {
            func_global_asm_807149B8(1);
            func_global_asm_807149FC(2);
            func_global_asm_80714950(i + 0x0B020000);
            func_global_asm_8071498C(func_global_asm_8071ABDC);
            func_global_asm_80714998(1);
            drawSpriteAtPosition(&D_global_asm_8072038C, sp80 * 0.5, x, y, z);
        }
    }
}

void func_global_asm_8067E278(u8 arg0, u8 arg1) {
    func_global_asm_8067DF44(
        gCurrentActorPointer->x_position,
        gCurrentActorPointer->y_position,
        gCurrentActorPointer->z_position,
        gCurrentActorPointer->animation_state->scale_y / 0.15,
        arg0,
        arg1
    );
}

void func_global_asm_8067E2E4(Actor *actor, u8 boneIndex, f32 arg2) {
    f32 x, y, z;

    getBonePosition(gCurrentActorPointer, boneIndex, &x, &y, &z);
    func_global_asm_8067DF44(x, y, z, arg2, 0, 1);
}

void func_global_asm_8067E348(void) {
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

void func_global_asm_8067E3D0(void) {
    func_global_asm_8067E348();
    gCurrentActorPointer->control_state = 0x14;
    gCurrentActorPointer->noclip_byte = 1;
    gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
    gCurrentActorPointer->shadow_opacity = 0;
    func_global_asm_806F8D58(5, 0);
}

void func_global_asm_8067E43C(void) {
    s16 i;

    for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
        if ((D_global_asm_807FBB70.unk258[i] == 1) && (D_global_asm_807FBB70.unk278[i]->unk0) == 0xFF) {
            func_global_asm_8067E3D0();
        }
    }
}

void func_global_asm_8067E4D4(void) {
    func_global_asm_8067E784();
    if (gCurrentActorPointer->control_state == 0) {
        func_global_asm_8067E43C();
    }
}

void func_global_asm_8067E510(void) {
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
                func_global_asm_807149B8(0);
                func_global_asm_807149FC(1);
                drawSpriteAtPosition(&D_global_asm_8071FE08, 0.5f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 7.0f, gCurrentActorPointer->z_position);
                deleteActor(gCurrentActorPointer);
            }
        }
    }
    func_global_asm_8067E784();
}

void func_global_asm_8067E69C(void) {
    func_global_asm_8067E784();
    func_global_asm_8067E43C();
}

void func_global_asm_8067E6C4(void) {
    func_global_asm_8067E784();
}

void func_global_asm_8067E6E4(void) {
    func_global_asm_8067E784();
}

void func_global_asm_8067E704(void) {
    func_global_asm_8067E784();
}

void func_global_asm_8067E724(void) {
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->draw_distance = 800;
    }
    func_global_asm_8067E784();
}

void func_global_asm_8067E764(void) {
    func_global_asm_8067E784();
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_8067E784
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/func_global_asm_8067E784.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_8074E7BC;

void func_global_asm_8067E784(void) {
    void *spA4;
    f32 spA0;
    f32 sp9C;
    f32 sp98;
    void *sp94;
    s16 sp8C;
    s16 sp8A;
    u8 sp89;
    s16 sp62;
    Actor **var_t1_337;
    Actor *temp_a0_501;
    Actor *temp_a1_495;
    Actor *temp_s0_1085;
    Actor *temp_s0_213;
    Actor *var_s0_1394;
    Actor *var_s0_338;
    Actor *var_s0_651;
    ActorAnimationState *temp_v0_1465;
    enum actors_e temp_v0_1193;
    enum actors_e temp_v0_427;
    enum actors_e temp_v0_542;
    enum actors_e temp_v0_958;
    enum actors_e temp_v1_1088;
    enum actors_e temp_v1_1293;
    enum actors_e temp_v1_322;
    enum actors_e temp_v1_384;
    enum actors_e temp_v1_556;
    enum actors_e temp_v1_663;
    enum actors_e temp_v1_701;
    enum actors_e temp_v1_870;
    enum actors_e temp_v1_920;
    enum actors_e var_v1_1166;
    enum actors_e var_v1_1396;
    f32 temp_f2_745;
    f32 temp_f2_774;
    f64 var_f0_724;
    s16 temp_v0_225;
    s16 var_a1_228;
    s16 var_a2_1144;
    s16 var_v0_383;
    s16 var_v1_1420;
    s32 temp_lo_458;
    s32 var_a0_1295;
    s32 var_a1_526;
    s32 var_v1_1195;
    u16 temp_s0_449;
    u32 var_t8_1021;
    u8 temp_t8_653;
    u8 var_a0_525;
    u8 var_a2_229;
    u8 var_v0_340;
    void *temp_a3_1198;
    void *temp_a3_352;
    void *temp_s0_500;
    void *temp_v0_1427;
    void *temp_v1_243;
    void *var_a3_363;
    void *var_t0_217;
    void *var_t0_339;

    temp_s0_213 = gCurrentActorPointer;
    var_t0_217 = temp_s0_213->AAD_as_array[0];
    if (!(temp_s0_213->object_properties_bitfield & 0x10)) {
        sp8C = 0;
        sp89 = 0;
        sp8A = 8;
        spA4 = var_t0_217;
        temp_v0_225 = func_global_asm_80688E68(temp_s0_213);
        var_a1_228 = sp8C;
        var_a2_229 = sp89;
        M2C_FIELD(var_t0_217, u8 *, 0x1C) = 0U;
loop_2:
        temp_v1_243 = &D_global_asm_8074E7BC + (var_a1_228 * 3);
        if ((current_map == M2C_FIELD(temp_v1_243, u8 *, 0)) && (temp_v0_225 == M2C_FIELD(temp_v1_243, u8 *, 1))) {
            var_a2_229 = 1;
            M2C_FIELD(var_t0_217, u8 *, 0x1C) = (u8) M2C_FIELD(temp_v1_243, u8 *, 2);
        } else {
            var_a1_228 += 1;
        }
        if ((var_a2_229 == 0) && (var_a1_228 < 8)) {
            goto loop_2;
        }
        if (M2C_BITWISE(s32, gCurrentActorPointer->unk124->unk0) == 1) {
            spA4 = var_t0_217;
            if (func_global_asm_8067B450(gCurrentActorPointer) == 0) {
                gCurrentActorPointer->control_state = 0x14;
                gCurrentActorPointer->noclip_byte = 1;
                gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
                gCurrentActorPointer->shadow_opacity = 0;
            }
        }
        gCurrentActorPointer->floor = gCurrentActorPointer->position.f[1];
        spA4 = var_t0_217;
        func_global_asm_80665564(gCurrentActorPointer, 0.0f);
        gCurrentActorPointer->object_properties_bitfield |= 2;
        M2C_FIELD(var_t0_217, f32 *, 0x10) = (f32) gCurrentActorPointer->animation_state->scale[1];
        M2C_FIELD(var_t0_217, s16 *, 8) = 0;
        M2C_FIELD(var_t0_217, s16 *, 0x18) = 0;
        M2C_FIELD(var_t0_217, f32 *, 0xC) = (f32) gCurrentActorPointer->animation_state->scale[1];
        M2C_FIELD(var_t0_217, f32 *, 0x14) = (f32) gCurrentActorPointer->position.f[1];
        temp_v1_322 = gCurrentActorPointer->unk58;
        if ((temp_v1_322 == ACTOR_RAMBI_CRATE) || (temp_v1_322 == ACTOR_CRATE_ENGUARDE)) {
            M2C_FIELD(var_t0_217, s16 *, 0x1A) = M2C_BITWISE(s16, gCurrentActorPointer->unk124->unk4);
        }
    }
    spA4 = var_t0_217;
    func_global_asm_8067ACB4(temp_s0_213);
    var_t1_337 = &gCurrentActorPointer;
    var_s0_338 = gCurrentActorPointer;
    var_t0_339 = var_t0_217;
    var_v0_340 = var_s0_338->control_state;
    if ((var_v0_340 == 0) && (D_global_asm_807FBB70.unk200 == 4)) {
        temp_a3_352 = gPlayerPointer->AAD_as_array[0];
        spA4 = var_t0_339;
        sp94 = temp_a3_352;
        func_global_asm_80602B60(0x6B, 1U);
        var_t1_337 = &gCurrentActorPointer;
        var_a3_363 = temp_a3_352;
        if (gCurrentActorPointer->unk58 != ACTOR_HUNKY_CHUNKY_BARREL_DOGADON) {
            sp94 = var_a3_363;
            spA4 = var_t0_339;
            playSong(MUSIC_15_TRANSFORMATION, 1.0f);
            var_t1_337 = &gCurrentActorPointer;
        }
        if (M2C_FIELD(var_t0_339, s16 *, 0x1A) != 0) {
            var_v0_383 = -1;
            temp_v1_384 = gCurrentActorPointer->unk58;
            if (temp_v1_384 == ACTOR_RAMBI_CRATE) {
                var_v0_383 = 0xF;
            } else if (temp_v1_384 == ACTOR_CRATE_ENGUARDE) {
                var_v0_383 = 0x10;
            }
            if (var_v0_383 >= 0) {
                sp94 = var_a3_363;
                spA4 = var_t0_339;
                setFlag(var_v0_383, 1U, 1U);
                var_t1_337 = &gCurrentActorPointer;
            }
            M2C_FIELD(var_a3_363, s8 *, 0x1FD) = 1;
        }
        if (D_global_asm_807FBB68 & 2) {
            M2C_FIELD(var_t0_339, s16 *, 0) = 0x1E;
        } else {
            temp_v0_427 = gCurrentActorPointer->unk58;
            if (temp_v0_427 != ACTOR_ORANGSTAND_SPRINT_BARREL) {
                if (temp_v0_427 != ACTOR_HUNKY_CHUNKY_BARREL_DOGADON) {
                    M2C_FIELD(var_t0_339, s16 *, 0) = 0x64;
                } else {
                    M2C_FIELD(var_t0_339, s16 *, 0) = 0x32;
                }
            } else {
                M2C_FIELD(var_t0_339, s16 *, 0) = 0x1E;
            }
        }
        if (M2C_FIELD(var_t0_339, u8 *, 0x1C) != 0) {
            spA4 = var_t0_339;
            sp94 = var_a3_363;
            temp_s0_449 = func_global_asm_806F8AD4(5U, M2C_FIELD(var_a3_363, u8 *, 0x1A4));
            var_t1_337 = &gCurrentActorPointer;
            temp_lo_458 = func_global_asm_806FA7A4(5) * M2C_FIELD(var_t0_339, u8 *, 0x1C);
            if ((s32) temp_s0_449 < temp_lo_458) {
                spA4 = var_t0_339;
                changeCollectableCount(5, M2C_FIELD(var_a3_363, u8 *, 0x1A4), (s16) (temp_lo_458 - temp_s0_449));
                var_t1_337 = &gCurrentActorPointer;
            }
        }
        gCurrentActorPointer->control_state = 1;
        gCurrentActorPointer->noclip_byte = 1;
        M2C_FIELD(var_t0_339, void **, 4) = (void *) D_global_asm_807FBB70.unk1FC;
        gCurrentActorPointer->object_properties_bitfield |= 0x200000;
        if (!(D_global_asm_807FBB64 & 0x2000)) {
            temp_a1_495 = M2C_FIELD(var_t0_339, Actor **, 4);
            if (temp_a1_495->interactable & 1) {
                temp_s0_500 = temp_a1_495->AAD_as_array[0];
                temp_a0_501 = M2C_FIELD(temp_s0_500, Actor **, 0x88);
                if (temp_a0_501 != NULL) {
                    spA4 = var_t0_339;
                    deleteActor(temp_a0_501);
                    M2C_FIELD(temp_s0_500, Actor **, 0x88) = NULL;
                    func_global_asm_806225C0(M2C_FIELD(temp_s0_500, Actor **, 0x104));
                    var_t1_337 = &gCurrentActorPointer;
                }
            }
        }
        M2C_FIELD(M2C_FIELD(var_t0_339, void **, 4), s8 *, 0x144) = 1;
        var_s0_338 = gCurrentActorPointer;
        var_v0_340 = var_s0_338->control_state;
    }
    if ((s32) var_v0_340 < 0x14) {
        var_a0_525 = 0;
        var_a1_526 = 0;
        if ((s32) *current_character_index < 5) {
            var_a0_525 = D_global_asm_807FC950->character_progress[*current_character_index].moves;
        }
        temp_v0_542 = gPlayerPointer->unk58;
        if ((temp_v0_542 == ACTOR_TINY) && (var_s0_338->unk58 == ACTOR_MINI_MONKEY_BARREL) && ((s32) var_a0_525 > 0)) {
            var_a1_526 = 1;
        }
        temp_v1_556 = var_s0_338->unk58;
        if ((temp_v0_542 == ACTOR_CHUNKY) && (temp_v1_556 == ACTOR_HUNKY_CHUNKY_BARREL) && ((s32) var_a0_525 > 0)) {
            var_a1_526 = 1;
        }
        if ((temp_v0_542 == ACTOR_CHUNKY) && (temp_v1_556 == ACTOR_HUNKY_CHUNKY_BARREL_DOGADON) && ((s32) var_a0_525 > 0)) {
            var_a1_526 = 1;
        }
        if ((temp_v0_542 == ACTOR_LANKY) && (temp_v1_556 == ACTOR_ORANGSTAND_SPRINT_BARREL) && ((s32) var_a0_525 >= 3)) {
            var_a1_526 = 1;
        }
        if ((temp_v0_542 == ACTOR_DK) && (temp_v1_556 == ACTOR_STRONG_KONG_BARREL) && ((s32) var_a0_525 >= 2)) {
            var_a1_526 = 1;
        }
        if ((temp_v0_542 == ACTOR_LANKY) && (temp_v1_556 == ACTOR_CRATE_ENGUARDE)) {
            var_a1_526 = 1;
        }
        if (temp_v1_556 == ACTOR_RAMBI_CRATE) {
            var_a1_526 = 1;
        }
        if ((temp_v1_556 == ACTOR_CRATE_ENGUARDE_0) && (temp_v0_542 == ACTOR_ENGUARDE) && (M2C_FIELD(gPlayerPointer->AAD_as_array[0], s32 *, 0x88) == 0)) {
            var_a1_526 = 1;
        }
        if (var_a1_526 != 0) {
            var_s0_338->object_properties_bitfield |= 0x8000;
            gCurrentActorPointer->unk132 = 1;
        } else {
            var_s0_338->object_properties_bitfield &= 0xFFFF7FFF;
            gCurrentActorPointer->shadow_opacity = 0x78;
            gCurrentActorPointer->unk132 = 2;
        }
    } else {
        var_s0_338->unk132 = 1;
    }
    if (extra_player_info_pointer->unkCA != 0) {
        gCurrentActorPointer->unk132 = 2;
    }
    var_s0_651 = gCurrentActorPointer;
    temp_t8_653 = var_s0_651->control_state;
    switch (temp_t8_653) {                          /* switch 1 */
    case 0:                                         /* switch 1 */
        temp_v1_663 = var_s0_651->unk58;
        if ((temp_v1_663 != ACTOR_RAMBI_CRATE) && (temp_v1_663 != ACTOR_CRATE_ENGUARDE) && (temp_v1_663 != ACTOR_CRATE_ENGUARDE_0)) {
            func_global_asm_80688370(var_s0_651, 0, 0.5f);
            func_global_asm_806883C8(gCurrentActorPointer, 0, 0U);
            func_global_asm_806884B8(gCurrentActorPointer, 0, 9);
            func_global_asm_8068842C(gCurrentActorPointer, 0, 0x32);
            var_t1_337 = &gCurrentActorPointer;
block_206:
            var_s0_651 = *var_t1_337;
        }
        break;
    case 1:                                         /* switch 1 */
        if (M2C_FIELD(var_t0_339, s16 *, 0) < 0x1E) {
            temp_v1_701 = var_s0_651->unk58;
            switch (temp_v1_701) {                  /* switch 2; irregular */
            case ACTOR_HUNKY_CHUNKY_BARREL:         /* switch 2 */
            case ACTOR_HUNKY_CHUNKY_BARREL_DOGADON: /* switch 2 */
                if (temp_v1_701 == ACTOR_HUNKY_CHUNKY_BARREL) {
                    var_f0_724 = 0.004;
                } else {
                    var_f0_724 = 0.008;
                }
                M2C_FIELD(var_t0_339, f32 *, 0x10) = (f32) ((f64) M2C_FIELD(var_t0_339, f32 *, 0x10) + var_f0_724);
                gCurrentActorPointer->position.f[1] = (f32) ((f64) gCurrentActorPointer->position.f[1] + 0.6);
                temp_f2_745 = M2C_FIELD(var_t0_339, f32 *, 0x14);
                if ((gCurrentActorPointer->position.f[1] - temp_f2_745) > 25.0f) {
                    gCurrentActorPointer->position.f[1] = temp_f2_745 + 25.0f;
                }
                break;
            case ACTOR_MINI_MONKEY_BARREL:          /* switch 2 */
                M2C_FIELD(var_t0_339, f32 *, 0x10) = (f32) ((f64) M2C_FIELD(var_t0_339, f32 *, 0x10) - 0.001);
                gCurrentActorPointer->position.f[1] = (f32) ((f64) gCurrentActorPointer->position.f[1] + 0.6);
                temp_f2_774 = M2C_FIELD(var_t0_339, f32 *, 0x14);
                if ((gCurrentActorPointer->position.f[1] - temp_f2_774) > 25.0f) {
                    gCurrentActorPointer->position.f[1] = temp_f2_774 + 25.0f;
                }
                break;
            case ACTOR_RAMBI_CRATE:                 /* switch 2 */
            case ACTOR_CRATE_ENGUARDE:              /* switch 2 */
            case ACTOR_CRATE_ENGUARDE_0:            /* switch 2 */
                M2C_FIELD(var_t0_339, f32 *, 0x10) = (f32) ((f64) M2C_FIELD(var_t0_339, f32 *, 0x10) + 0.006);
                break;
            }
        }
        spA4 = var_t0_339;
        gCurrentActorPointer->animation_state->scale[0] = (f32) (((f64) func_global_asm_80612D1C((f32) ((f64) M2C_FIELD(var_t0_339, s16 *, 8) * 0.11)) * 0.1) + (f64) M2C_FIELD(var_t0_339, f32 *, 0x10));
        gCurrentActorPointer->animation_state->scale[1] = (f32) (((f64) func_global_asm_80612D1C((f32) ((f64) M2C_FIELD(var_t0_339, s16 *, 8) * 0.2352)) * 0.1) + (f64) M2C_FIELD(var_t0_339, f32 *, 0x10));
        gCurrentActorPointer->animation_state->scale[2] = (f32) (((f64) func_global_asm_80612D1C((f32) ((f64) M2C_FIELD(var_t0_339, s16 *, 8) * 0.176)) * 0.1) + (f64) M2C_FIELD(var_t0_339, f32 *, 0x10));
        M2C_FIELD(var_t0_339, s16 *, 8) = (s16) (M2C_FIELD(var_t0_339, s16 *, 8) + 1);
        temp_v1_870 = gCurrentActorPointer->unk58;
        if ((temp_v1_870 != ACTOR_RAMBI_CRATE) && (temp_v1_870 != ACTOR_CRATE_ENGUARDE) && (temp_v1_870 != ACTOR_CRATE_ENGUARDE_0)) {
            gCurrentActorPointer->y_rotation += M2C_FIELD(var_t0_339, s16 *, 0x18);
            M2C_FIELD(var_t0_339, s16 *, 0x18) = (s16) (M2C_FIELD(var_t0_339, s16 *, 0x18) + 0xA);
            if (M2C_FIELD(var_t0_339, s16 *, 0x18) >= 0x65) {
                M2C_FIELD(var_t0_339, s16 *, 0x18) = 0x64;
            }
        }
        spA4 = var_t0_339;
        func_global_asm_8067A70C(gCurrentActorPointer, M2C_FIELD(var_t0_339, Actor **, 4), gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 2U, 1U);
        var_t1_337 = &gCurrentActorPointer;
        M2C_FIELD(var_t0_339, s16 *, 0) = (s16) (M2C_FIELD(var_t0_339, s16 *, 0) - 1);
        if (M2C_FIELD(var_t0_339, s16 *, 0) == 0) {
            M2C_FIELD(var_t0_339, s16 *, 0) = 0xC;
            gCurrentActorPointer->control_state = 2;
            temp_v1_920 = gCurrentActorPointer->unk58;
            if ((temp_v1_920 != ACTOR_RAMBI_CRATE) && (temp_v1_920 != ACTOR_CRATE_ENGUARDE) && (current_map != MAP_CAVES_BEETLE_RACE) && !(D_global_asm_807FBB64 & 1)) {
                func_global_asm_806F8BC4(5, 1U, 0);
                var_t1_337 = &gCurrentActorPointer;
            }
        }
        goto block_206;
    case 2:                                         /* switch 1 */
        M2C_FIELD(var_t0_339, s16 *, 0) = (s16) (M2C_FIELD(var_t0_339, s16 *, 0) - 1);
        if (M2C_FIELD(var_t0_339, s16 *, 0) == 0) {
            gCurrentActorPointer->control_state = 3;
        }
        goto block_206;
    case 3:                                         /* switch 1 */
        sp62 = 0;
        temp_v0_958 = var_s0_651->unk58;
        switch ((u32) temp_v0_958) {                /* switch 3; irregular */
        case 0x28:                                  /* switch 3 */
            sp62 = 0x10;
            spA4 = var_t0_339;
            playSound(0x1A5, 0x58EF, 63.0f, 1.0f, 0U, 0U);
            break;
        case 0x19:                                  /* switch 3 */
            sp62 = 0x11;
            spA4 = var_t0_339;
            playSound(0xC7, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
            break;
        case 0x12:                                  /* switch 3 */
            sp62 = 0x24;
            spA4 = var_t0_339;
            playSound(0x2EC, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
            var_t8_1021 = global_properties_bitfield | 0x400;
block_127:
            global_properties_bitfield = var_t8_1021;
            break;
        case 0x39:                                  /* switch 3 */
            sp62 = 0x47;
            break;
        case 0x38:                                  /* switch 3 */
            sp62 = 0x49;
            break;
        case 0x81:                                  /* switch 3 */
            sp62 = 0x7C;
            var_t8_1021 = global_properties_bitfield | 0x400;
            goto block_127;
        }
        if ((sp62 != 0) && !(D_global_asm_807FBB68 & 2) && (current_map != MAP_KROOL_BARREL_LANKY_MAZE) && (current_map != MAP_HELM) && (current_map != MAP_CAVES_BEETLE_RACE) && (current_map != MAP_KROOL_BARREL_CHUNKY_HIDDEN_KREMLING_GAME)) {
            spA4 = var_t0_339;
            playSong((enum music_e) sp62, 1.0f);
        }
        spA4 = var_t0_339;
        playSoundAtActorPosition(gCurrentActorPointer, 0x9C, 0xFFU, 0x7F, 0U);
        playSoundAtActorPosition(gCurrentActorPointer, 0x9D, 0xFFU, 0x7F, 0U);
        temp_s0_1085 = gCurrentActorPointer;
        temp_v1_1088 = temp_s0_1085->unk58;
        if ((temp_v1_1088 != ACTOR_RAMBI_CRATE) && (temp_v1_1088 != ACTOR_CRATE_ENGUARDE) && (temp_v1_1088 != ACTOR_CRATE_ENGUARDE_0)) {
            spA4 = var_t0_339;
            func_global_asm_806884E4(temp_s0_1085, 0);
            func_global_asm_806883F4(gCurrentActorPointer, 0, 0xA, 0.0f);
        }
        spA4 = var_t0_339;
        getBonePosition(temp_s0_1085, 1, &spA0, &sp9C, &sp98);
        func_global_asm_80679200(M2C_FIELD(spA4, Actor **, 4), gCurrentActorPointer, 0x40, 1U, 0, NULL);
        if (gCurrentActorPointer->unk58 == ACTOR_RAMBI_CRATE) {
            var_a2_1144 = character_change_array->unk2C8 & 0xFFF;
        } else {
            var_a2_1144 = M2C_FIELD(spA4, Actor **, 4)->y_rotation;
        }
        func_global_asm_8067AAB8(gCurrentActorPointer, M2C_FIELD(spA4, Actor **, 4), var_a2_1144, -40.0f, 0);
        func_global_asm_806C8D20(M2C_FIELD(spA4, Actor **, 4));
        func_global_asm_8067DCC0();
        gCurrentActorPointer->control_state = 4;
        var_s0_651 = gCurrentActorPointer;
        var_v1_1166 = var_s0_651->unk58;
        if (var_v1_1166 == ACTOR_STRONG_KONG_BARREL) {
            playSound(0x231, 0x58EF, 63.0f, 1.0f, 0U, 0U);
            var_s0_651 = gCurrentActorPointer;
            var_v1_1166 = var_s0_651->unk58;
        }
        if (var_v1_1166 == ACTOR_ORANGSTAND_SPRINT_BARREL) {
            playSound(0xD4, 0x58EF, 63.0f, 1.0f, 0U, 0U);
            var_t1_337 = &gCurrentActorPointer;
            goto block_206;
        }
        break;
    case 4:                                         /* switch 1 */
        temp_v0_1193 = var_s0_651->unk58;
        var_v1_1195 = 0;
        temp_a3_1198 = M2C_FIELD(var_t0_339, Actor **, 4)->AAD_as_array[0];
        switch ((u32) temp_v0_1193) {               /* switch 4; irregular */
        case 0x19:                                  /* switch 4 */
        case 0x28:                                  /* switch 4 */
        case 0x60:                                  /* switch 4 */
            if (character_change_array[M2C_FIELD(temp_a3_1198, u8 *, 0x1A4)].unk2C0 != 1) {
block_166:
                var_v1_1195 = 1;
            }
            break;
        case 0x39:                                  /* switch 4 */
            if (M2C_FIELD(temp_a3_1198, s32 *, 0x1F0) & 0x10) {
                goto block_166;
            }
            break;
        case 0x38:                                  /* switch 4 */
            if (M2C_FIELD(temp_a3_1198, s32 *, 0x1F0) & 0x20) {
                goto block_166;
            }
            break;
        case 0x12:                                  /* switch 4 */
            if (gPlayerPointer->unk58 == ACTOR_RAMBI) {
                goto block_166;
            }
            break;
        case 0x81:                                  /* switch 4 */
            if (gPlayerPointer->unk58 == ACTOR_ENGUARDE) {
                goto block_166;
            }
            break;
        case 0x84:                                  /* switch 4 */
            if (M2C_FIELD(temp_a3_1198, s32 *, 0x88) != 0) {
                goto block_166;
            }
            break;
        }
        if (var_v1_1195 != 0) {
            var_s0_651->object_properties_bitfield &= 0xFFFF7FFF;
            gCurrentActorPointer->shadow_opacity = 0;
        } else {
            global_properties_bitfield &= ~0x400;
            temp_v1_1293 = var_s0_651->unk58;
            var_a0_1295 = 0;
            switch (temp_v1_1293) {                 /* switch 5; irregular */
            case ACTOR_ORANGSTAND_SPRINT_BARREL:    /* switch 5 */
                var_a0_1295 = 0x49;
            default:                                /* switch 5 */
block_181:
                spA4 = var_t0_339;
                func_global_asm_80602B60(var_a0_1295, 0U);
                playSong(MUSIC_15_TRANSFORMATION, 1.0f);
                var_t1_337 = &gCurrentActorPointer;
                var_s0_651 = gCurrentActorPointer;
                break;
            case ACTOR_CRATE_ENGUARDE:              /* switch 5 */
                var_a0_1295 = 0x7C;
                goto block_181;
            case ACTOR_STRONG_KONG_BARREL:          /* switch 5 */
                var_a0_1295 = 0x47;
                goto block_181;
            case ACTOR_RAMBI_CRATE:                 /* switch 5 */
                var_a0_1295 = 0x24;
                goto block_181;
            case ACTOR_HUNKY_CHUNKY_BARREL:         /* switch 5 */
                var_a0_1295 = 0x11;
                goto block_181;
            case ACTOR_MINI_MONKEY_BARREL:          /* switch 5 */
                var_a0_1295 = 0x10;
                goto block_181;
            }
            var_s0_651->control_state = 5;
            if ((D_global_asm_807FBB68 & 2) && (gCurrentActorPointer->unk58 == ACTOR_HUNKY_CHUNKY_BARREL)) {
                *var_t0_339 = 1;
            } else {
                *var_t0_339 = 0x5A;
            }
        }
        goto block_206;
    case 5:                                         /* switch 1 */
        var_s0_651->object_properties_bitfield &= 0xFFFF7FFF;
        gCurrentActorPointer->shadow_opacity = 0;
        M2C_FIELD(var_t0_339, s16 *, 0) = (s16) (M2C_FIELD(var_t0_339, s16 *, 0) - 1);
        if (M2C_FIELD(var_t0_339, s16 *, 0) == 0) {
            if (current_map == MAP_KROOL_FIGHT_TINY_PHASE) {
                func_global_asm_8067E3D0();
            } else {
                func_global_asm_8067E348();
            }
            var_t1_337 = &gCurrentActorPointer;
            var_s0_1394 = gCurrentActorPointer;
            var_v1_1396 = var_s0_1394->unk58;
            if ((var_v1_1396 != ACTOR_RAMBI_CRATE) && (var_v1_1396 != ACTOR_CRATE_ENGUARDE)) {
                func_global_asm_806F8D58(5, 0);
                var_t1_337 = &gCurrentActorPointer;
                var_s0_1394 = gCurrentActorPointer;
                var_v1_1396 = var_s0_1394->unk58;
            }
            if (var_v1_1396 == ACTOR_HUNKY_CHUNKY_BARREL_DOGADON) {
                deleteActor(var_s0_1394);
                var_t1_337 = &gCurrentActorPointer;
            }
        }
        goto block_206;
    case 20:                                        /* switch 1 */
        var_v1_1420 = 0;
        if ((s32) D_global_asm_807FBB70.unk254 > 0) {
            do {
                temp_v0_1427 = &D_global_asm_807FBB70 + (var_v1_1420 * 4);
                var_v1_1420 += 1;
                if ((D_global_asm_807FBB70.unk258[var_v1_1420] == 1) && (*M2C_FIELD(temp_v0_1427, s16 **, 0x278) != 0xFF)) {
                    var_s0_651->noclip_byte = 2;
                    gCurrentActorPointer->control_state = 0x15;
                    var_s0_651 = gCurrentActorPointer;
                }
            } while (var_v1_1420 < (s32) D_global_asm_807FBB70.unk254);
        }
        break;
    case 21:                                        /* switch 1 */
        var_s0_651->shadow_opacity += 0xA;
        var_s0_651 = gCurrentActorPointer;
        if (var_s0_651->shadow_opacity >= 0xF1) {
            var_s0_651->object_properties_bitfield |= 0x8000;
            gCurrentActorPointer->control_state = 0;
            goto block_206;
        }
        break;
    }
    temp_v0_1465 = var_s0_651->animation_state;
    func_global_asm_8065D254(var_s0_651, 0x3C8, 0x40, 0x40, (s16) (s32) (temp_v0_1465->scale[0] * 100.0f), (s16) (s32) (temp_v0_1465->scale[2] * 100.0f), 1U, 0x64, (u8) (u32) ((f64) var_s0_651->shadow_opacity * 0.5), 0, 1.0f);
    renderActor(gCurrentActorPointer, 0U);
}
#endif

void func_global_asm_8067FAC8(void) {
    s16 i;

    for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
        if ((D_global_asm_807FBB70.unk258[i] == 1) && (D_global_asm_807FBB70.unk278[i]->unk0 == 1)) {
            func_global_asm_8067DCC0();
            deleteActor(gCurrentActorPointer);
        }
    }
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_8067FB6C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/func_global_asm_8067FB6C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern u16 D_global_asm_807FD63C;

void func_global_asm_8067FB6C(void) {
    f32 sp5C;
    f32 sp58;
    Actor *sp54;
    s16 sp4E;
    Actor *temp_s0_267;
    f32 temp_f0_668;
    f32 temp_f2_312;
    f32 temp_f2_628;
    f32 temp_f2_670;
    f32 var_f10_303;
    f32 var_f14_613;
    f32 var_f4_640;
    f32 var_f6_389;
    f32 var_f6_420;
    f32 var_f6_619;
    f32 var_f8_325;
    f64 temp_f0_102;
    f64 temp_f0_721;
    s16 var_v1_817;
    s32 var_v0_516;
    s32 var_v0_552;
    s32 var_v0_661;
    u32 temp_t4_299;
    u32 temp_t6_320;
    u32 temp_t7_385;
    u32 temp_t7_614;
    u32 temp_t8_635;
    u32 temp_t9_416;
    u8 temp_t9_269;
    u8 temp_v0_287;
    u8 temp_v0_476;
    u8 temp_v0_606;
    void *temp_s0_502;
    void *temp_s1_67;
    void *temp_v0_822;

    temp_s1_67 = gCurrentActorPointer->AAD_as_array[0];
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        gCurrentActorPointer->draw_distance = 0x320;
        gCurrentActorPointer->unk130 = 0x14;
        gCurrentActorPointer->unk131 = 0x14;
        M2C_FIELD(temp_s1_67, f32 *, 0xC) = 90.0f;
        M2C_FIELD(temp_s1_67, f32 *, 8) = (f32) gCurrentActorPointer->position.f[1];
        M2C_FIELD(temp_s1_67, f32 *, 0x14) = (f32) ((f64) gCurrentActorPointer->unk124->unk0 / 200.0);
        temp_f0_102 = (f64) M2C_FIELD(temp_s1_67, f32 *, 0x14);
        M2C_FIELD(temp_s1_67, f32 *, 0x10) = (f32) gCurrentActorPointer->unk124->unk4;
        if (temp_f0_102 != 0.0) {
            M2C_FIELD(temp_s1_67, u32 *, 4) = (u32) (4.71238899230957 / temp_f0_102);
        } else {
            M2C_FIELD(temp_s1_67, u32 *, 4) = (u32) 0.0;
        }
        M2C_FIELD(temp_s1_67, u8 *, 0x1C) = M2C_BITWISE(u8, gCurrentActorPointer->unk124->unk8);
        M2C_FIELD(temp_s1_67, s16 *, 0x18) = (s16) gCurrentActorPointer->y_rotation;
        gCurrentActorPointer->floor = 99999.0f;
        func_global_asm_80667110(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[2], &gCurrentActorPointer->floor);
        if (M2C_FIELD(temp_s1_67, u8 *, 0x1C) == 3) {
            gCurrentActorPointer->unk132 = 2;
        } else {
            gCurrentActorPointer->unk132 = 1;
        }
        if (M2C_BITWISE(s32, gCurrentActorPointer->unk124->unkC) == 1) {
            gCurrentActorPointer->control_state = 0x14;
            gCurrentActorPointer->noclip_byte = 1;
            gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
            gCurrentActorPointer->shadow_opacity = 0;
        }
    }
    if (D_global_asm_807FBB70.unk200 == 4) {
        M2C_FIELD(temp_s1_67, Actor **, 0) = (Actor *) D_global_asm_807FBB70.unk1FC;
        gCurrentActorPointer->control_state = 1;
        gCurrentActorPointer->noclip_byte = 1;
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        M2C_FIELD(temp_s1_67, u8 *, 0x1B) = 2U;
        if (M2C_FIELD(temp_s1_67, u8 *, 0x1C) == 3) {
            M2C_FIELD(temp_s1_67, u8 *, 0x1A) = 1U;
        } else {
            M2C_FIELD(temp_s1_67, u8 *, 0x1A) = 2U;
        }
    }
    temp_s0_267 = gCurrentActorPointer;
    temp_t9_269 = temp_s0_267->control_state;
    switch (temp_t9_269) {                          /* switch 1 */
    case 0:                                         /* switch 1 */
        func_global_asm_8067FAC8();
        break;
    case 1:                                         /* switch 1 */
        temp_s0_267->object_properties_bitfield |= 0x8000;
        temp_v0_287 = M2C_FIELD(temp_s1_67, u8 *, 0x1C);
        switch (temp_v0_287) {                      /* switch 2 */
        case 0:                                     /* switch 2 */
        case 4:                                     /* switch 2 */
            if (temp_v0_287 == 0) {
                temp_t4_299 = M2C_FIELD(temp_s1_67, u32 *, 4);
                var_f10_303 = (f32) temp_t4_299;
                if ((s32) temp_t4_299 < 0) {
                    var_f10_303 += 4294967296.0f;
                }
                temp_f2_312 = M2C_FIELD(temp_s1_67, f32 *, 0x10);
                gCurrentActorPointer->position.f[1] = (func_global_asm_80612D1C(var_f10_303 * M2C_FIELD(temp_s1_67, f32 *, 0x14)) * temp_f2_312) + (M2C_FIELD(temp_s1_67, f32 *, 8) + temp_f2_312);
            } else {
                temp_t6_320 = M2C_FIELD(temp_s1_67, u32 *, 4);
                var_f8_325 = (f32) temp_t6_320;
                if ((s32) temp_t6_320 < 0) {
                    var_f8_325 += 4294967296.0f;
                }
                gCurrentActorPointer->position.f[1] = (func_global_asm_80612D1C(var_f8_325 * M2C_FIELD(temp_s1_67, f32 *, 0x14)) * M2C_FIELD(temp_s1_67, f32 *, 0x10)) + M2C_FIELD(temp_s1_67, f32 *, 8);
            }
            func_global_asm_8067A70C(gCurrentActorPointer, M2C_FIELD(temp_s1_67, Actor **, 0), gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 2U, 1U);
            sp4E = gCurrentActorPointer->y_rotation;
            M2C_FIELD(temp_s1_67, u32 *, 4) = (u32) (M2C_FIELD(temp_s1_67, u32 *, 4) + 1);
            break;
        case 2:                                     /* switch 2 */
            gCurrentActorPointer->y_rotation = (gCurrentActorPointer->y_rotation + (s32) (M2C_FIELD(temp_s1_67, f32 *, 0x14) * 200.0f)) & 0xFFF;
            sp4E = (gCurrentActorPointer->y_rotation + (s32) (M2C_FIELD(temp_s1_67, f32 *, 0x14) * 200.0f)) & 0xFFF;
            break;
        case 1:                                     /* switch 2 */
            temp_t7_385 = M2C_FIELD(temp_s1_67, u32 *, 4);
            var_f6_389 = (f32) temp_t7_385;
            if ((s32) temp_t7_385 < 0) {
                var_f6_389 += 4294967296.0f;
            }
            gCurrentActorPointer->y_rotation = ((s32) (func_global_asm_80612D1C(var_f6_389 * M2C_FIELD(temp_s1_67, f32 *, 0x14)) * ((M2C_FIELD(temp_s1_67, f32 *, 0x10) * 4096.0f) / 360.0f)) + M2C_FIELD(temp_s1_67, s16 *, 0x18)) & 0xFFF;
            temp_t9_416 = M2C_FIELD(temp_s1_67, u32 *, 4) + 1;
            M2C_FIELD(temp_s1_67, u32 *, 4) = temp_t9_416;
            var_f6_420 = (f32) temp_t9_416;
            if ((s32) temp_t9_416 < 0) {
                var_f6_420 += 4294967296.0f;
            }
            sp4E = ((s32) (func_global_asm_80612D1C(var_f6_420 * M2C_FIELD(temp_s1_67, f32 *, 0x14)) * ((M2C_FIELD(temp_s1_67, f32 *, 0x10) * 4096.0f) / 360.0f)) + M2C_FIELD(temp_s1_67, s16 *, 0x18)) & 0xFFF;
            break;
        case 3:                                     /* switch 2 */
            sp4E = gCurrentActorPointer->y_rotation;
            break;
        }
        sp5C = func_global_asm_80612794(sp4E) * 50.0f;
        sp58 = func_global_asm_80612790(sp4E) * 50.0f;
        if (M2C_FIELD(temp_s1_67, u8 *, 0x1B) == 1) {
            func_global_asm_80613194(gCurrentActorPointer, 0x75);
        }
        if (M2C_FIELD(temp_s1_67, u8 *, 0x1B) != 0) {
            M2C_FIELD(temp_s1_67, u8 *, 0x1B) = (u8) (M2C_FIELD(temp_s1_67, u8 *, 0x1B) - 1);
        }
        temp_v0_476 = M2C_FIELD(temp_s1_67, u8 *, 0x1A);
        if (temp_v0_476 != 0) {
            M2C_FIELD(temp_s1_67, u8 *, 0x1A) = (u8) (temp_v0_476 - 1);
        }
        if (((D_global_asm_807FD63C & 0xE000) || (M2C_FIELD(temp_s1_67, u8 *, 0x1C) == 3)) && (M2C_FIELD(temp_s1_67, u8 *, 0x1A) == 0)) {
            playSoundAtActorPosition(gCurrentActorPointer, 0x18, 0xFFU, 0x7F, 1U);
            temp_s0_502 = M2C_FIELD(temp_s1_67, Actor **, 0)->AAD_as_array[0];
            func_global_asm_80613214(gCurrentActorPointer);
            if (!(D_global_asm_807FBB68 & 2)) {
                if (M2C_FIELD(temp_s1_67, u8 *, 0x1C) == 3) {
                    var_v0_516 = 0x64;
                } else {
                    var_v0_516 = 0x32;
                }
                func_global_asm_8061C6A8(M2C_FIELD(temp_s0_502, Actor **, 0x104), M2C_FIELD(temp_s1_67, Actor **, 0), 4U, 0x800, (s16) var_v0_516, 0, 0, 0x1E, 0x14, 0x50, 0.3f);
            }
            gCurrentPlayer->y_rotation = gCurrentActorPointer->y_rotation;
            gCurrentPlayer->unkEE = gCurrentActorPointer->y_rotation;
            func_global_asm_80679200(M2C_FIELD(temp_s1_67, Actor **, 0), gCurrentActorPointer, 0x40, 1U, 0, NULL);
            var_v0_552 = 0x2BC;
            if (D_global_asm_807FBB68 & 2) {
                var_v0_552 = 0x1F4;
            }
            func_global_asm_8067AAB8(gCurrentActorPointer, M2C_FIELD(temp_s1_67, Actor **, 0), gCurrentActorPointer->y_rotation, 0.0f, (s16) var_v0_552);
            func_global_asm_80679290(gCurrentActorPointer, (s32) gCurrentActorPointer, 0x800, 2U, 0, 0, 0xA);
            func_global_asm_80714998(2U);
            func_global_asm_80714C08(&D_global_asm_8071FBC8, 1.6f, gCurrentActorPointer, 1, 2U);
            gCurrentActorPointer->object_properties_bitfield &= ~0x400;
            gCurrentActorPointer->control_state = 2;
            gCurrentActorPointer->control_state_progress = 0x1E;
        } else {
            sp54 = M2C_FIELD(M2C_FIELD(temp_s1_67, Actor **, 0)->AAD_as_array[0], Actor **, 0x104);
            temp_v0_606 = M2C_FIELD(temp_s1_67, u8 *, 0x1C);
            if (temp_v0_606 != 0) {
                if (temp_v0_606 != 4) {
                    var_f14_613 = gCurrentActorPointer->position.f[1];
                } else {
                    temp_t8_635 = M2C_FIELD(temp_s1_67, u32 *, 4);
                    var_f4_640 = (f32) temp_t8_635;
                    if ((s32) temp_t8_635 < 0) {
                        var_f4_640 += 4294967296.0f;
                    }
                    var_f14_613 = (func_global_asm_80612D1C(var_f4_640 * M2C_FIELD(temp_s1_67, f32 *, 0x14)) * M2C_FIELD(temp_s1_67, f32 *, 0x10)) + M2C_FIELD(temp_s1_67, f32 *, 8);
                }
            } else {
                temp_t7_614 = M2C_FIELD(temp_s1_67, u32 *, 4);
                var_f6_619 = (f32) temp_t7_614;
                if ((s32) temp_t7_614 < 0) {
                    var_f6_619 += 4294967296.0f;
                }
                temp_f2_628 = M2C_FIELD(temp_s1_67, f32 *, 0x10);
                var_f14_613 = (func_global_asm_80612D1C(var_f6_619 * M2C_FIELD(temp_s1_67, f32 *, 0x14)) * temp_f2_628) + (M2C_FIELD(temp_s1_67, f32 *, 8) + temp_f2_628);
            }
            var_v0_661 = 1;
            if (D_global_asm_807FBB68 & 2) {
                var_v0_661 = 0;
            }
            temp_f0_668 = gCurrentActorPointer->position.f[0];
            temp_f2_670 = gCurrentActorPointer->position.f[2];
            func_global_asm_8061C2F0(sp54, (f32) ((f64) temp_f0_668 - ((f64) sp5C / 5.0)), var_f14_613, (f32) ((f64) temp_f2_670 - ((f64) sp58 / 5.0)), temp_f0_668 + sp5C, var_f14_613, temp_f2_670 + sp58, (u8) var_v0_661);
            if (func_global_asm_8061CB50() == 0) {
                addActorToTextOverlayRenderArray(func_global_asm_806FF01C, gPlayerPointer, 3U);
            }
        }
        break;
    case 2:                                         /* switch 1 */
        func_global_asm_8067FAC8();
        gCurrentActorPointer->control_state_progress -= 1;
        if (gCurrentActorPointer->control_state_progress == 0) {
            gCurrentActorPointer->position.f[1] = M2C_FIELD(temp_s1_67, f32 *, 8);
            temp_f0_721 = (f64) M2C_FIELD(temp_s1_67, f32 *, 0x14);
            if (temp_f0_721 != 0.0) {
                M2C_FIELD(temp_s1_67, u32 *, 4) = (u32) (4.71238899230957 / temp_f0_721);
            } else {
                M2C_FIELD(temp_s1_67, u32 *, 4) = (u32) 0.0;
            }
            gCurrentActorPointer->y_rotation = M2C_FIELD(temp_s1_67, s16 *, 0x18);
            gCurrentActorPointer->control_state = 0;
        }
        break;
    case 20:                                        /* switch 1 */
        var_v1_817 = 0;
        if ((s32) D_global_asm_807FBB70.unk254 > 0) {
            do {
                temp_v0_822 = &D_global_asm_807FBB70 + (var_v1_817 * 4);
                var_v1_817 += 1;
                if ((D_global_asm_807FBB70.unk258[var_v1_817] == 1) && (*M2C_FIELD(temp_v0_822, s16 **, 0x278) == 0)) {
                    temp_s0_267->noclip_byte = 2;
                    gCurrentActorPointer->control_state = 0x15;
                }
            } while (var_v1_817 < (s32) D_global_asm_807FBB70.unk254);
        }
        break;
    case 21:                                        /* switch 1 */
        temp_s0_267->shadow_opacity += 0xA;
        if (gCurrentActorPointer->shadow_opacity >= 0xF1) {
            gCurrentActorPointer->object_properties_bitfield |= 0x8000;
            gCurrentActorPointer->control_state = 0;
        }
        break;
    }
    if (current_map == MAP_KROOL_FIGHT_DK_PHASE) {
        temp_s0_267->object_properties_bitfield |= 0x400;
    }
    guRotateF((f32 (*)[4]) &temp_s0_267->unkC, M2C_FIELD(temp_s1_67, f32 *, 0xC), 1.0f, 0.0f, 0.0f);
    renderActor(gCurrentActorPointer, 1U);
}
#endif

void func_global_asm_80680774(void) {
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

void func_global_asm_8068086C(void) {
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

u8 func_global_asm_80680908(void) {
    u8 phi_v1 = 0x64;
    switch (current_map) {
        case MAP_FACTORY:
            if (func_global_asm_80688E68(gCurrentActorPointer) == 0xD
            || func_global_asm_80688E68(gCurrentActorPointer) == 0xF) {
                phi_v1 = 2;
            }
            break;
        case MAP_FUNGI_DK_BARN:
            if (func_global_asm_80688E68(gCurrentActorPointer) == 3) {
                phi_v1 = 2;
            }
            break;
        case MAP_FUNGI:
            if (func_global_asm_80688E68(gCurrentActorPointer) == 0x12) {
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
#if 1 // NMDRAFT func_global_asm_806809F0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/func_global_asm_806809F0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_805FF9AC(s16, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK D_global_asm_8074E7D4;
extern u8 D_global_asm_8076A0B1;
extern u8 D_global_asm_807FBD70;
extern M2C_UNK func_global_asm_80717100;

void func_global_asm_806809F0(void) {
    f32 spA8;
    f32 spA4;
    f32 spA0;
    s32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    s16 sp8A;
    u8 sp83;
    f32 sp78;
    f32 sp70;
    f64 sp50;
    GlobalASMStruct35 *sp48;
    Actor *temp_s0_345;
    Actor *temp_s0_586;
    Actor *temp_s0_886;
    Actor124 *temp_v0_166;
    ActorAnimationState *temp_v0_696;
    ActorAnimationState *temp_v0_705;
    ActorAnimationState *temp_v0_712;
    ActorAnimationState *temp_v0_783;
    ActorAnimationState *temp_v0_794;
    ActorAnimationState *temp_v0_801;
    GlobalASMStruct35 *var_v0_1128;
    GlobalASMStruct35 *var_v0_300;
    GlobalASMStruct35 *var_v0_639;
    f32 temp_f0_428;
    f32 temp_f12_430;
    f32 temp_f2_115;
    f32 temp_f2_425;
    f32 temp_f2_446;
    f32 var_f0_1096;
    f32 var_f2_241;
    f64 temp_f0_171;
    f64 temp_f0_459;
    f64 var_f0_812;
    f64 var_f16_1005;
    f64 var_f4_975;
    f64 var_f6_1035;
    s16 temp_a0_1058;
    s16 temp_t1_1076;
    s16 temp_t7_306;
    s16 var_t0_1059;
    s16 var_v0_862;
    s32 temp_f8_461;
    s32 temp_t7_452;
    s32 var_v1_1130;
    s32 var_v1_641;
    s32 var_v1_956;
    u32 temp_hi_1000;
    u32 temp_hi_1030;
    u32 temp_hi_970;
    u32 temp_v0_260;
    u8 temp_a1_348;
    u8 temp_a1_363;
    u8 temp_a1_406;
    u8 temp_t6_764;
    u8 temp_t8_955;
    u8 temp_t9_1182;
    u8 temp_v0_325;
    u8 var_a1_588;
    u8 var_v1_760;
    void *temp_s0_902;
    void *temp_s2_94;
    void *var_v1_310;

    temp_s2_94 = gCurrentActorPointer->AAD_as_array[0];
    M2C_FIELD(&sp90, f32 *, 0) = M2C_FIELD(&D_global_asm_8074E7D4, f32 *, 0);
    M2C_FIELD(&sp90, s32 *, 8) = (s32) M2C_FIELD(&D_global_asm_8074E7D4, s32 *, 8);
    M2C_FIELD(&sp90, s32 *, 4) = (s32) M2C_FIELD(&D_global_asm_8074E7D4, s32 *, 4);
    sp83 = 0;
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        gCurrentActorPointer->floor = gCurrentActorPointer->position.f[1];
        temp_f2_115 = (f32) ((f64) gCurrentActorPointer->animation_state->scale[0] / 0.15);
        sp78 = temp_f2_115;
        func_global_asm_80665564(gCurrentActorPointer, 0.0f);
        gCurrentActorPointer->locked_to_pad = 0;
        gCurrentActorPointer->object_properties_bitfield |= 2;
        M2C_FIELD(temp_s2_94, s16 *, 4) = 0;
        M2C_FIELD(temp_s2_94, f32 *, 0) = (f32) gCurrentActorPointer->position.f[1];
        M2C_FIELD(temp_s2_94, s16 *, 6) = M2C_BITWISE(s16, gCurrentActorPointer->unk124->unk0);
        M2C_FIELD(temp_s2_94, u8 *, 0xE) = 0U;
        M2C_FIELD(temp_s2_94, s16 *, 0xA) = M2C_BITWISE(s16, gCurrentActorPointer->unk124->unk8);
        if (gCurrentActorPointer->unk58 == ACTOR_BONUS_BARREL) {
            sp78 = temp_f2_115;
            if (isFlagSet(func_global_asm_8073195C(M2C_FIELD(temp_s2_94, s16 *, 0xA)), 0U) != 0) {
                sp78 = temp_f2_115;
                deleteActor(gCurrentActorPointer);
            }
        }
        gCurrentActorPointer->unk132 = 1;
        temp_v0_166 = gCurrentActorPointer->unk124;
        temp_f0_171 = (f64) temp_v0_166->unk1C;
        if ((temp_f0_171 == 1.0) || (temp_f0_171 == 2.0)) {
            gCurrentActorPointer->control_state = 0xA;
            M2C_FIELD(temp_s2_94, u8 *, 0xD) = 0x14U;
            gCurrentActorPointer->animation_state->scale[0] = 0.02f;
            gCurrentActorPointer->animation_state->scale[1] = 0.02f;
            gCurrentActorPointer->animation_state->scale[2] = 0.02f;
            if ((f64) gCurrentActorPointer->unk124->unk1C == 2.0) {
                M2C_FIELD(temp_s2_94, u8 *, 0xC) = 1U;
            } else {
                M2C_FIELD(temp_s2_94, u8 *, 0xC) = 0U;
            }
        } else if (M2C_BITWISE(s32, temp_v0_166->unk4) == 1) {
            gCurrentActorPointer->control_state = 0x14;
            gCurrentActorPointer->noclip_byte = 1;
            gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
            gCurrentActorPointer->shadow_opacity = 0;
        } else {
            gCurrentActorPointer->control_state = 0;
        }
        var_f2_241 = (f32) ((f64) temp_f2_115 - 1.0);
        if ((f64) var_f2_241 < 0.0) {
            var_f2_241 = 0.0f;
        }
        temp_v0_260 = (u32) ((80.0f * var_f2_241) + 20.0f);
        gCurrentActorPointer->unk130 = (u8) temp_v0_260;
        gCurrentActorPointer->unk131 = (u8) temp_v0_260;
    }
    if ((s32) D_global_asm_807FBDC4 > 0) {
        var_v0_300 = &D_global_asm_807FBB70;
        do {
            temp_t7_306 = var_v0_300->unk278[0]->unk0;
            var_v0_300 += 4;
            var_v1_310 = (D_global_asm_807FBDC4 * 4) + &D_global_asm_807FBB70;
            if (temp_t7_306 == 2) {
                M2C_FIELD(temp_s2_94, u8 *, 0xE) = 0x8CU;
                var_v1_310 = (D_global_asm_807FBDC4 * 4) + &D_global_asm_807FBB70;
            }
        } while ((u32) var_v0_300 < (u32) var_v1_310);
    }
    temp_v0_325 = M2C_FIELD(temp_s2_94, u8 *, 0xE);
    if (temp_v0_325 != 0) {
        M2C_FIELD(temp_s2_94, u8 *, 0xE) = (u8) (temp_v0_325 - 1);
        M2C_FIELD(temp_s2_94, f32 *, 0) = (f32) ((f64) M2C_FIELD(temp_s2_94, f32 *, 0) + 1.0);
        func_global_asm_80688F74(gCurrentActorPointer, gCurrentActorPointer->position.f[0], M2C_FIELD(temp_s2_94, f32 *, 0), gCurrentActorPointer->position.f[2]);
    }
    temp_s0_345 = gCurrentActorPointer;
    temp_a1_348 = temp_s0_345->control_state;
    if ((temp_a1_348 != 0x14) && (temp_a1_348 != 0x15)) {
        func_global_asm_8068086C();
    }
    if (current_map == MAP_HELM_LOBBY) {
        temp_a1_363 = temp_s0_345->control_state;
        if ((temp_a1_363 != 0xA) && (temp_a1_363 != 0xB) && (temp_a1_363 != 0xC) && (temp_a1_363 != 0x1E)) {
            if (extra_player_info_pointer->unk1F0 & 0x40) {
                temp_s0_345->noclip_byte = 2;
                gCurrentActorPointer->object_properties_bitfield |= 0x8000;
            } else {
                sp83 = 1;
                temp_s0_345->noclip_byte = 1;
                gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
                gCurrentActorPointer->shadow_opacity = 0;
            }
        }
    }
    if ((temp_s0_345->object_properties_bitfield & 0x100) && ((temp_a1_406 = temp_s0_345->control_state, (temp_a1_406 == 0)) || (temp_a1_406 == 1) || (((s32) temp_a1_406 >= 0xA) && ((s32) temp_a1_406 < 0xD))) && (sp83 == 0)) {
        temp_f2_425 = character_change_array->look_at_eye[0] - temp_s0_345->position.f[0];
        temp_f0_428 = character_change_array->look_at_eye[2] - temp_s0_345->position.f[2];
        temp_f12_430 = character_change_array->look_at_eye[1] - temp_s0_345->position.f[1];
        if (((temp_f0_428 * temp_f0_428) + ((temp_f2_425 * temp_f2_425) + (temp_f12_430 * temp_f12_430))) < 40000.0f) {
            temp_f2_446 = (f32) ((f64) temp_s0_345->animation_state->scale[0] / 0.15);
            sp70 = temp_f2_446;
            temp_t7_452 = rand() >> 0xF;
            temp_f0_459 = 15.0 * (f64) temp_f2_446;
            temp_f8_461 = (s32) (30.0f * temp_f2_446);
            sp50 = temp_f0_459;
            spA8 = (f32) (((f64) (temp_t7_452 % temp_f8_461) - temp_f0_459) + (f64) gCurrentActorPointer->position.f[0]);
            spA4 = (f32) (((f64) ((s32) (rand() >> 0xF) % temp_f8_461) - temp_f0_459) + (f64) gCurrentActorPointer->position.f[1]);
            spA0 = (f32) (((f64) ((s32) (rand() >> 0xF) % temp_f8_461) - temp_f0_459) + (f64) gCurrentActorPointer->position.f[2]);
            func_global_asm_807149B8(1U);
            func_global_asm_80714A28(4U);
            if (gCurrentActorPointer->control_state == 0) {
                func_global_asm_8071498C(func_global_asm_80716FB4);
                drawSpriteAtPosition(&D_global_asm_8071FC58, 0.5f, spA8, spA4, spA0);
            } else {
                func_global_asm_80714950((s32) (gCurrentActorPointer->animation_state->scale[0] * 100.0f) + (M2C_FIELD(temp_s2_94, s16 *, 8) << 0x10));
                func_global_asm_8071498C(&func_global_asm_80717100);
                drawSpriteAtPosition(&D_global_asm_8071FC58, 0.5f, gCurrentActorPointer->position.f[0], spA4, gCurrentActorPointer->position.f[2]);
            }
        }
    }
    func_global_asm_8067ACB4(temp_s0_345);
    temp_s0_586 = gCurrentActorPointer;
    var_a1_588 = temp_s0_586->control_state;
    switch (var_a1_588) {
    case 0:
        if (D_global_asm_807FBD70 == 4) {
            temp_s0_586->control_state = 1;
            gCurrentActorPointer->noclip_byte = 1;
            M2C_FIELD(temp_s2_94, s16 *, 8) = 0;
            playSoundAtActorPosition(gCurrentActorPointer, 0x261, 0xFFU, 0x64, 1U);
            playCutscene(NULL, 0x1F, 5U);
            if (func_global_asm_8067ADB4(0x25U) != NULL) {
                func_global_asm_80688CC4(gCurrentActorPointer, 6, 1.0f);
            } else {
                func_global_asm_80688CC4(gCurrentActorPointer, 6, 0.0f);
            }
            goto block_118;
        }
        var_v0_639 = &D_global_asm_807FBB70;
        var_v1_641 = 0;
        if ((s32) D_global_asm_807FBDC4 > 0) {
            do {
                var_v1_641 += 1;
                if ((var_v0_639->unk258[0] == 1) && (var_v0_639->unk278[0]->unk0 == 1)) {
                    temp_s0_586->control_state = 0x14;
                    gCurrentActorPointer->noclip_byte = 1;
                    gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
                    gCurrentActorPointer->shadow_opacity = 0;
                }
                var_v0_639 += 4;
            } while (var_v1_641 < (s32) D_global_asm_807FBDC4);
block_118:
            var_a1_588 = temp_s0_586->control_state;
        }
        break;
    case 1:
        M2C_FIELD(temp_s2_94, s16 *, 8) = (s16) (M2C_FIELD(temp_s2_94, s16 *, 8) + 0x1E);
        if (M2C_FIELD(temp_s2_94, s16 *, 8) >= 0x191) {
            M2C_FIELD(temp_s2_94, s16 *, 8) = 0x190;
        }
        gCurrentActorPointer->y_rotation += M2C_FIELD(temp_s2_94, s16 *, 8);
        if (M2C_FIELD(temp_s2_94, s16 *, 8) >= 0xC9) {
            temp_v0_696 = gCurrentActorPointer->animation_state;
            temp_v0_696->scale[0] = (f32) ((f64) temp_v0_696->scale[0] - 0.005);
            temp_v0_705 = gCurrentActorPointer->animation_state;
            temp_v0_705->scale[1] = (f32) ((f64) temp_v0_705->scale[1] - 0.005);
            temp_v0_712 = gCurrentActorPointer->animation_state;
            temp_v0_712->scale[2] = (f32) ((f64) temp_v0_712->scale[2] - 0.005);
            if ((f64) gCurrentActorPointer->animation_state->scale[0] < 0.02) {
                gCurrentActorPointer->control_state = 2;
            }
        }
        goto block_118;
    case 2:
        func_global_asm_80688CC4(temp_s0_586, 7, 1.0f);
        if (!(D_global_asm_8076A0B1 & 1) || (gCurrentActorPointer->unk58 != ACTOR_BONUS_BARREL_HELM)) {
            func_global_asm_805FF9AC(M2C_FIELD(temp_s2_94, s16 *, 6), 0, 0, 3);
        }
        deleteActor(gCurrentActorPointer);
        goto block_118;
    case 10:
        var_v1_760 = M2C_FIELD(temp_s2_94, u8 *, 0xD);
        temp_t6_764 = var_v1_760 - 1;
        if (var_v1_760 != 0) {
            M2C_FIELD(temp_s2_94, u8 *, 0xD) = temp_t6_764;
            var_v1_760 = temp_t6_764 & 0xFF;
        }
        if (var_v1_760 == 5) {
            temp_s0_586->noclip_byte = 1;
            playSoundAtActorPosition(gCurrentActorPointer, 0x262, 0xFFU, 0x64, 1U);
            var_v1_760 = M2C_FIELD(temp_s2_94, u8 *, 0xD);
        }
        if (var_v1_760 == 0) {
            temp_v0_783 = temp_s0_586->animation_state;
            temp_v0_783->scale[0] = (f32) ((f64) temp_v0_783->scale[0] + 0.005);
            temp_v0_794 = gCurrentActorPointer->animation_state;
            temp_v0_794->scale[1] = (f32) ((f64) temp_v0_794->scale[1] + 0.005);
            temp_v0_801 = gCurrentActorPointer->animation_state;
            temp_v0_801->scale[2] = (f32) ((f64) temp_v0_801->scale[2] + 0.005);
            var_f0_812 = (f64) gCurrentActorPointer->animation_state->scale[0];
            if (var_f0_812 >= 0.15) {
                gCurrentActorPointer->control_state = 0xB;
                var_f0_812 = (f64) gCurrentActorPointer->animation_state->scale[0];
            }
            M2C_FIELD(temp_s2_94, s16 *, 8) = (s16) (s32) ((f32) ((0.15 - var_f0_812) / 0.13) * 400.0f);
            gCurrentActorPointer->y_rotation += M2C_FIELD(temp_s2_94, s16 *, 8);
        }
        goto block_118;
    case 11:
        M2C_FIELD(temp_s2_94, u8 *, 0xD) = 0x32U;
        M2C_FIELD(temp_s2_94, s16 *, 8) = 0;
        func_global_asm_80679200(gPlayerPointer, gCurrentActorPointer, 0x40, 1U, 0, NULL);
        var_v0_862 = 0xB4;
        if ((f64) gCurrentActorPointer->unk124->unk18 == 1.0) {
            var_v0_862 = D_global_asm_80750390;
        }
        func_global_asm_8067AAB8(gCurrentActorPointer, gPlayerPointer, (s16) ((gCurrentActorPointer->y_rotation + 0x800) & 0xFFF), (f32) var_v0_862, 0);
        temp_s0_886 = gCurrentActorPointer;
        if ((f64) temp_s0_886->unk124->unk18 == 1.0) {
            temp_s0_902 = gPlayerPointer->AAD_as_array[0];
            func_global_asm_806C7BAC(gPlayerPointer, NULL);
            M2C_FIELD(temp_s0_902, s8 *, 0x1A3) = 1;
            M2C_FIELD(temp_s0_902, s16 *, 0xBC) = 0x31;
            M2C_FIELD(temp_s0_902, s16 *, 0xBE) = -1;
            playSong(MUSIC_72_ROCKETBARREL_BOOST, 1.0f);
        }
        func_global_asm_80688CC4(temp_s0_886, 1, 0.0f);
        func_global_asm_80688CF4(gCurrentActorPointer, 7, 0);
        if (M2C_FIELD(temp_s2_94, u8 *, 0xC) != 0) {
            gCurrentActorPointer->control_state = 0xC;
            if (func_global_asm_80680908() == 2) {
                playCutscene(gPlayerPointer, 0x26, 5U);
            }
        } else {
            gCurrentActorPointer->unk132 = 1;
            gCurrentActorPointer->control_state = 0x1E;
        }
        goto block_118;
    case 12:
        temp_t8_955 = M2C_FIELD(temp_s2_94, u8 *, 0xD) - 1;
        var_v1_956 = temp_t8_955 & 0xFF;
        M2C_FIELD(temp_s2_94, u8 *, 0xD) = temp_t8_955;
        if (var_v1_956 < 0x28) {
            temp_hi_970 = (u32) (func_global_asm_806119A0() / 1000U) % 50U;
            var_f4_975 = (f64) temp_hi_970;
            if ((s32) temp_hi_970 < 0) {
                var_f4_975 += 4294967296.0;
            }
            sp90 = (f32) ((var_f4_975 - 25.0) / 5.0);
            temp_hi_1000 = (u32) (func_global_asm_806119A0() / 1000U) % 50U;
            var_f16_1005 = (f64) temp_hi_1000;
            if ((s32) temp_hi_1000 < 0) {
                var_f16_1005 += 4294967296.0;
            }
            sp94 = (f32) ((var_f16_1005 - 25.0) / 5.0);
            temp_hi_1030 = (u32) (func_global_asm_806119A0() / 1000U) % 50U;
            var_f6_1035 = (f64) temp_hi_1030;
            if ((s32) temp_hi_1030 < 0) {
                var_f6_1035 += 4294967296.0;
            }
            sp98 = (f32) ((var_f6_1035 - 25.0) / 5.0);
            var_v1_956 = (s32) M2C_FIELD(temp_s2_94, u8 *, 0xD);
        }
        if (var_v1_956 == 0) {
            func_global_asm_8067DCC0();
            temp_a0_1058 = M2C_FIELD(temp_s2_94, s16 *, 0xA);
            var_t0_1059 = -1;
            if (temp_a0_1058 != 0) {
                var_t0_1059 = func_global_asm_8073195C(temp_a0_1058);
            }
            sp8A = var_t0_1059;
            temp_t1_1076 = func_global_asm_80680908();
            if (current_map != MAP_CAVES_BARREL_BLAST) {
                if (current_map == MAP_FUNGI_BARREL_BLAST) {
                    setFlag(0x28, 1U, 2U);
                } else {
                    var_f0_1096 = -8.0f;
                    if (current_map == MAP_AZTEC_LOBBY) {
                        var_f0_1096 = -10.0f;
                    }
                    func_global_asm_806A5DF0(0x2D, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1] + var_f0_1096, gCurrentActorPointer->position.f[2], 0, (u8) (s32) temp_t1_1076, (s16) (s32) var_t0_1059, 0);
                    playSong(MUSIC_20_OH_BANANA, 1.0f);
                    deleteActor(gCurrentActorPointer);
                }
            } else {
                setFlag(0x32, 1U, 2U);
            }
        }
        goto block_118;
    case 20:
        var_v0_1128 = &D_global_asm_807FBB70;
        var_v1_1130 = 0;
        if ((s32) D_global_asm_807FBDC4 > 0) {
            do {
                if ((var_v0_1128->unk258[0] == 1) && (var_v0_1128->unk278[0]->unk0 == 0)) {
                    temp_s0_586->noclip_byte = 2;
                    gCurrentActorPointer->control_state = 0x15;
                    sp9C = var_v1_1130;
                    sp48 = var_v0_1128;
                    playSong(MUSIC_40_SUCCESS, 1.0f);
                }
                var_v1_1130 += 1;
                var_v0_1128 += 4;
            } while (var_v1_1130 < (s32) D_global_asm_807FBDC4);
            goto block_118;
        }
        break;
    case 21:
        temp_s0_586->shadow_opacity += 0xA;
        if (gCurrentActorPointer->shadow_opacity >= 0xF1) {
            gCurrentActorPointer->object_properties_bitfield |= 0x8000;
            gCurrentActorPointer->control_state = 0;
        }
        goto block_118;
    case 30:
        temp_t9_1182 = M2C_FIELD(temp_s2_94, u8 *, 0xD) - 1;
        M2C_FIELD(temp_s2_94, u8 *, 0xD) = temp_t9_1182;
        if (!(temp_t9_1182 & 0xFF)) {
            gCurrentActorPointer->noclip_byte = 2;
            gCurrentActorPointer->control_state = 0;
        }
        goto block_118;
    }
    if (var_a1_588 != 0x14) {
        func_global_asm_8065D254(temp_s0_586, 0x3C8, 0x40, 0x40, 0xC, 0xC, 1U, 0x64, 0x78U, 0, 1.0f);
    }
    temp_s0_586->y_rotation += 0x50;
    gCurrentActorPointer->position.f[1] = (f32) (((f64) func_global_asm_80612794(M2C_FIELD(temp_s2_94, s16 *, 4)) * 5.0) + (f64) M2C_FIELD(temp_s2_94, f32 *, 0));
    M2C_FIELD(temp_s2_94, s16 *, 4) = (s16) (M2C_FIELD(temp_s2_94, s16 *, 4) + 0x3C);
    guTranslateF((f32 (*)[4]) &gCurrentActorPointer->unkC, sp90, sp94, sp98);
    renderActor(gCurrentActorPointer, 1U);
}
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

void func_global_asm_80681B14(void) {
    AAD_global_asm_80681B14 *aaD;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        if (isFlagSet(0x302, FLAG_TYPE_PERMANENT)) {
            deleteActor(gCurrentActorPointer);
            return;
        }
    }
    func_global_asm_806809F0();
    if ((gCurrentActorPointer->control_state == 0xC) && (aaD->unkD < 3)) {
        setFlag(D_global_asm_8074E7E0[aaD->unkA], TRUE, FLAG_TYPE_TEMPORARY);
        func_global_asm_8067DCC0();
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

void func_global_asm_80681BD8(void) {
    AAD_global_asm_80681BD8 *aaD;
    s32 sp28;
    s32 i;
    s32 var_s1;

    aaD = gCurrentActorPointer->additional_actor_data;
    func_global_asm_806809F0();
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
        func_global_asm_8067DCC0();
        deleteActor(gCurrentActorPointer);
    }
}

s32 func_global_asm_8067B450(Actor *);
extern s16 D_global_asm_80750390;

typedef struct {
    s16 unk0;
    Actor *unk4;
} AAD_80681E18;

extern s32 D_global_asm_807FBB68;

void func_global_asm_80681E18(void) {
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
        func_global_asm_80667110(gCurrentActorPointer->x_position, gCurrentActorPointer->z_position, &gCurrentActorPointer->floor);
        if (gCurrentActorPointer->unk124->unk0_s32 == 1) {
            if (func_global_asm_8067B450(gCurrentActorPointer) == 0) {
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
            func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0xC, 0xC, 1, 0x64, 0x78, 0, 1.0f);
            break;
        case 1:
            aaD->unk0--;
            if (aaD->unk0 == 0) {
                playSoundAtActorPosition(gCurrentActorPointer, 0x1C6, 0xFF, 0x7F, 0);
                gCurrentActorPointer->control_state = 2;
                func_global_asm_806F8BC4(5, D_global_asm_807FBB68 & 2 ? 0 : 1, 0);
            }
            break;
        case 2:
            func_global_asm_8067DCC0();
            gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
            gCurrentActorPointer->shadow_opacity = 0;
            func_global_asm_80679200(aaD->unk4, gCurrentActorPointer, 0x40, 1, 0, NULL);
            temp_a1 = aaD->unk4;
            func_global_asm_8067AAB8(gCurrentActorPointer, temp_a1, temp_a1->y_rotation, D_global_asm_80750390, 0);
            func_global_asm_806C7BAC(aaD->unk4, gCurrentActorPointer);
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

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_806822FC)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/func_global_asm_806822FC.s")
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
void func_global_asm_806822FC(void) {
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
        sp54 = func_global_asm_80612794(temp_s1->unk8) * D_global_asm_8074E7F4;
        temp_f18 = func_global_asm_80612790(temp_s1->unk8) * D_global_asm_8074E7F4;
        D_global_asm_8074E804 -= (stick_y * 0.04 * D_global_asm_8074E800);
        if (D_global_asm_8074E804 > 50.0) {
            D_global_asm_8074E804 = 50.0f;
        }
        if (D_global_asm_8074E804 < -50.0) {
            D_global_asm_8074E804 = -50.0f;
        }
        func_global_asm_8061C2F0(sp58,
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->y_position + D_global_asm_8074E7FC,
            gCurrentActorPointer->z_position,
            gCurrentActorPointer->x_position + sp54,
            gCurrentActorPointer->y_position + D_global_asm_8074E7FC + D_global_asm_8074E804,
            gCurrentActorPointer->z_position + temp_f18,
            0U
        );
        if (func_global_asm_8061CB50() == 0) {
            addActorToTextOverlayRenderArray(func_global_asm_806FF01C, gPlayerPointer, 3U);
            addActorToTextOverlayRenderArray(func_global_asm_806FEF7C, gPlayerPointer, 3U);
        }
        func_global_asm_8066E6C8(gCurrentActorPointer, 0, 0U);
    } else {
        func_global_asm_8066E6C8(gCurrentActorPointer, 0, 1U);
    }
    if (temp_s1->unk2) {
        addActorToTextOverlayRenderArray(func_global_asm_8068DAF4, temp_s1, 3U);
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
            func_global_asm_8063DA40(0x30, 0);
            func_global_asm_8063DA40(0x2F, 0);
            func_global_asm_8063DA40(0x31, 0);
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
                    func_global_asm_8063DA40(0x30, 0xA);
                    temp_s1->unk2 = 1U;
                    func_global_asm_806A2A10(0xC8, 0x20, D_global_asm_8074E810);
                    func_global_asm_806A2B08(gLastSpawnedActor);
                    gCurrentActorPointer->object_properties_bitfield |= 0x200000;
                }
                gCurrentActorPointer->object_properties_bitfield &= ~4;
                gCurrentActorPointer->noclip_byte = 1;
            }
            break;
        case 2:
            if ((D_global_asm_807FD610[0].unk2C & 0x2000) && (!func_global_asm_8067ACDC(gCurrentActorPointer, 4U, NULL)) && (temp_s1->unk0)) {
                f32 temp_f0_3;
                f32 sp34;
                
                func_global_asm_806907F0(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1] + D_global_asm_8074E7FC, gCurrentActorPointer->position.f[2]);
                temp_f0_3 = func_global_asm_80611BB4(
                    character_change_array->look_at_at_y - character_change_array->look_at_eye[1],
                    sqrtf(
                        SQ(character_change_array->look_at_at_x - character_change_array->look_at_eye[0]) +
                        SQ(character_change_array->look_at_at_z - character_change_array->look_at_eye[2]) 
                    )
                );
                sp34 = func_global_asm_80612D1C(temp_f0_3) * D_global_asm_8074E808;
                func_global_asm_8069084C(0x4A, 0, 0.6f, temp_s1->unk8, func_global_asm_80612D10(temp_f0_3) * D_global_asm_8074E808, sp34, gCurrentActorPointer);
                playSoundAtActorPosition(gCurrentActorPointer, 0x17, 0xFFU, 0x7F, 0x19U);
                temp_s1->unk0--;
                if (temp_s1->unk0 == 0) {
                    gCurrentActorPointer->control_state = 3;
                }
            }
            break;
        case 3:
            if (!func_global_asm_8067ACDC(gCurrentActorPointer, 4U, NULL)) {
                func_global_asm_80679200(temp_s1->unk4, gCurrentActorPointer, 0x40, 1U, 0, NULL);
                func_global_asm_8067A70C(gCurrentActorPointer, temp_s1->unk4, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2] - 42.0f, 2U, 1U);
                temp_s1->unk4->object_properties_bitfield &= ~8;
                func_global_asm_806CFF9C(temp_s1->unk4);
                gCurrentActorPointer->object_properties_bitfield |= 4;
                gCurrentActorPointer->control_state = 0;
                gCurrentActorPointer->noclip_byte = 2;
            }
            break;
    }
    renderActor(gCurrentActorPointer, 0U);
}
#endif

#if 1 // NMDRAFT func_global_asm_80682AB4
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/func_global_asm_80682AB4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80682AB4(void *arg0) {
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 temp_f0_157;
    f32 temp_f22_57;
    f32 var_f0_134;
    f32 var_f0_162;
    f32 var_f2_171;
    f32 var_f4_48;
    s16 temp_s5_97;
    s16 temp_t0_108;
    s32 var_s1_72;
    u16 temp_t6_45;
    void *temp_s2_100;
    void *var_s3_73;

    sp70 = gCurrentActorPointer->position.f[0];
    sp6C = gCurrentActorPointer->position.f[1] - 10.0f;
    sp68 = gCurrentActorPointer->position.f[2];
    temp_t6_45 = M2C_FIELD(arg0, u16 *, 4);
    var_f4_48 = (f32) temp_t6_45;
    if ((s32) temp_t6_45 < 0) {
        var_f4_48 += 4294967296.0f;
    }
    temp_f22_57 = var_f4_48 / 20.0f;
    var_s1_72 = 0;
    var_s3_73 = arg0;
    temp_s5_97 = (s32) ((f64) (s16) ((s32) ((f64) gCurrentActorPointer->y_rotation + (819.2 * (f64) M2C_FIELD(arg0, s8 *, 6))) & 0xFFF) - (819.2 * (f64) temp_f22_57 * (f64) M2C_FIELD(arg0, s8 *, 0x20))) & 0xFFF;
    do {
        temp_s2_100 = M2C_FIELD(var_s3_73, void **, 8);
        temp_t0_108 = ((s32) (4096.0 - ((f64) var_s1_72 * 819.2)) + temp_s5_97) & 0xFFF;
        M2C_FIELD(temp_s2_100, f32 *, 0x7C) = (f32) ((func_global_asm_80612794(temp_t0_108) * 45.0f) + sp70);
        var_s3_73 += 4;
        M2C_FIELD(temp_s2_100, f32 *, 0x84) = (f32) ((func_global_asm_80612790(temp_t0_108) * 45.0f) + sp68);
        M2C_FIELD(temp_s2_100, f32 *, 0x80) = sp6C;
        if (var_s1_72 == M2C_FIELD(arg0, s8 *, 6)) {
            var_f0_134 = 1.0f - temp_f22_57;
        } else if (var_s1_72 == M2C_FIELD(arg0, s8 *, 7)) {
            var_f0_134 = temp_f22_57;
        } else {
            var_f0_134 = 0.0f;
        }
        var_s1_72 += 1;
        temp_f0_157 = (f32) ((f64) (f32) ((f64) var_f0_134 - 0.6) * 2.5);
        if (temp_f0_157 < 0.0f) {
            var_f0_162 = 0.0f;
        } else {
            if (temp_f0_157 > 1.0f) {
                var_f2_171 = 1.0f;
            } else {
                var_f2_171 = temp_f0_157;
            }
            var_f0_162 = var_f2_171;
        }
        M2C_FIELD(temp_s2_100, s8 *, 0x15F) = (s8) (u32) ((12.0f * var_f0_162) + 3.0f);
    } while (var_s1_72 != 5);
}
#endif

typedef struct {
    u16 unk0;
} AAD_global_asm_80682E38;

extern u16 *D_global_asm_807FBB54;

void func_global_asm_80682DF4(Actor *arg0, AAD_global_asm_80682E38 *arg1, s32 arg2) {
    arg2 = arg2 * 7 + arg1->unk0 - 2;
    playActorAnimation(arg0, D_global_asm_807FBB54[arg2]);
}

void func_global_asm_80682AB4(void *);

typedef struct {
    s32 unk0;
    s16 unk4;
    s8 unk6;
    u8 unk7;
    Actor *unk8[5];
    Actor *unk1C;
} Struct80682E38_arg0;

void func_global_asm_80682E38(Struct80682E38_arg0 *arg0) {
    s32 var_a2;
    s16 modelIndex;
    Actors actorIndex;
    s32 i;
    AAD_global_asm_80682E38 *aaD;

    spawnActor(ACTOR_SPOTLIGHT, 0xA8);
    arg0->unk1C = gLastSpawnedActor;
    gLastSpawnedActor->x_position = (func_global_asm_80612794(gCurrentActorPointer->y_rotation) * 35.0f) + gCurrentActorPointer->x_position;
    gLastSpawnedActor->y_position = (gCurrentActorPointer->y_position - 10.0f) - 2.0f;
    gLastSpawnedActor->z_position = (func_global_asm_80612790(gCurrentActorPointer->y_rotation) * 35.0f) + gCurrentActorPointer->z_position;
    for (i = 0; i < 5; i++) {
        if (isFlagSet(func_global_asm_805FF018(gCurrentActorPointer->unk58, i), FLAG_TYPE_PERMANENT) != FALSE) {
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
            func_global_asm_806F09F0(gLastSpawnedActor, aaD->unk0);
            if (i == arg0->unk6) {
                var_a2 = 0x8B;
            } else {
                var_a2 = 0x8A;
            }
            func_global_asm_80682DF4(gLastSpawnedActor, aaD, var_a2);
        } else {
            RaceAdditionalActorData2 *RaaD2 = gLastSpawnedActor->RaaD2;
            RaaD2->unk0 = i;
        }
    }
    func_global_asm_80682AB4(arg0);
}

typedef struct {
    s32 unk0[5];
} Struct8074E834;

extern Struct8074E834 D_global_asm_8074E834;

typedef struct {
    u8 unk0;
} AAD_global_asm_8068304C;

void func_global_asm_8068304C(void) {
    Struct8074E834 sp2C;
    AAD_global_asm_8068304C *sp28;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        sp2C = D_global_asm_8074E834;
        sp28 = gCurrentActorPointer->additional_actor_data;
        gCurrentActorPointer->object_properties_bitfield |= 0x1000;
        func_global_asm_8068842C(gCurrentActorPointer, 0, 1);
        func_global_asm_80688460(gCurrentActorPointer, 0, 1);
        func_global_asm_806883F4(gCurrentActorPointer, 0, sp2C.unk0[sp28->unk0], 0);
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

void func_global_asm_806F22A8(void);
void func_global_asm_806F1EB0(void);

void func_global_asm_806C8220(s32, s32, s32);

void func_global_asm_80683158(void) {
    s32 sp3C;
    AAD_80683158 *aaD;
    s32 (*temp_v0_3)(Actor *, AnimationStateUnk1C *, s32 *);

    sp3C = 0;
    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->object_properties_bitfield |= 0x1000;
        gCurrentActorPointer->animation_state->unk1C = malloc(32 * sizeof(AnimationStateUnk1C));
        func_global_asm_80611690(gCurrentActorPointer->animation_state->unk1C);
        func_global_asm_806C8220(0, gCurrentActorPointer->unk178, aaD->unk0);
        switch (aaD->unk0) {
            case 2:
                aaD->unk4 = func_global_asm_806F1C04;
                break;
            case 3:
                aaD->unk4 = func_global_asm_806F22A8;
                break;
            case 5:
                aaD->unk4 = func_global_asm_806F1EB0;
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
    gCurrentActorPointer->y_rotation = func_global_asm_80665DE0(character_change_array->look_at_eye_x, character_change_array->look_at_eye_z, gCurrentActorPointer->x_position, gCurrentActorPointer->z_position);
    if ((func_global_asm_8072881C(0, &aaD->unk8) != 0) && (((aaD->unk0 == 3)) || (aaD->unk0 == 5))) {
        func_global_asm_8072881C(0x81, &aaD->unk8);
    }
    renderActor(gCurrentActorPointer, 0);
}

int func_global_asm_806832F4(Actors arg0, s32 arg1) {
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
            sp28 = func_global_asm_805FEF10(&flagIndex);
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

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_806833DC)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/func_global_asm_806833DC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_8074E848;

void func_global_asm_806833DC(Struct80682E38_arg0 *arg0) {
    Actor *sp34;
    PlayerAdditionalActorData *sp30;
    s32 sp28;
    s32 sp20;
    Actor *temp_a0_59;
    PlayerAdditionalActorData *temp_a1_63;
    PlayerAdditionalActorData *temp_v0_43;
    s16 temp_v0_106;
    s16 var_v0_61;
    u16 temp_v0_53;
    u8 temp_v0_8;

    temp_v0_8 = gCurrentActorPointer->control_state_progress;
    if (temp_v0_8 != 0) {
        if (temp_v0_8 != 1) {
            if (temp_v0_8 != 0xA) {
                if ((temp_v0_8 == 0xB) && (func_global_asm_8061CB50() == 0)) {
                    gCurrentActorPointer->noclip_byte = 2;
                    gCurrentActorPointer->control_state_progress = 0;
                }
            } else {
                goto block_6;
            }
        } else {
            temp_v0_53 = arg0->unk4;
            if (temp_v0_53 != 0) {
                arg0->unk4 = temp_v0_53 - 1;
                return;
            }
            temp_a0_59 = arg0->unk0;
            var_v0_61 = temp_a0_59->unk12C;
            temp_a1_63 = temp_a0_59->AAD_as_array[0];
            if (var_v0_61 == -1) {
                var_v0_61 = 0;
            }
            sp28 = (s32) var_v0_61;
            sp34 = temp_a0_59;
            sp30 = temp_a1_63;
            func_global_asm_806C93E4(temp_a0_59, temp_a1_63);
            func_global_asm_806C9304(arg0->unk0, temp_a1_63);
            sp20 = (s32) var_v0_61;
            func_global_asm_80659620(arg0 + 0x2C, arg0 + 0x30, arg0 + 0x34, var_v0_61);
            func_global_asm_80659670(1.0f, 1.0f, 1.0f, (s16) sp20);
            gCurrentActorPointer->y_rotation = M2C_FIELD(arg0, s16 *, 0x22);
            gCurrentActorPointer->noclip_byte = 1;
            temp_v0_106 = M2C_FIELD(sp34, s16 *, 0x5A);
            global_properties_bitfield &= 0xFFFCFFCF;
            arg0->unk6 = 0;
            if (temp_v0_106 != D_global_asm_8074E814[arg0->unk6].unk2) {
                do {
                    arg0->unk6 += 1;
                } while (temp_v0_106 != D_global_asm_8074E814[arg0->unk6].unk2);
            }
            arg0->unk7 = arg0->unk6;
            if (current_map != MAP_HELM) {
                playSong(MUSIC_101_TAG_BARREL_ALL_OF_THEM, 1.0f);
                func_global_asm_80602CE0(0x65, 0x7E - *(&D_global_asm_8074E848 + (arg0->unk6 * 4)), 1U);
            }
            setFlag(func_global_asm_805FF018(gCurrentActorPointer->unk58, (s32) arg0->unk6), 1U, 0U);
            func_global_asm_80682E38(arg0);
            func_global_asm_80627878(sp30->unk104);
            M2C_FIELD(arg0, s16 *, 0x38) = (s16) sp34->y_rotation;
            sp34->y_rotation = gCurrentActorPointer->y_rotation;
            func_global_asm_8060DEC8();
            playCutscene(gCurrentActorPointer, 0xE, 0xCU);
            func_global_asm_8061B650(sp30->unk104);
            func_global_asm_806FB218();
            gCurrentActorPointer->control_state = 1;
            gCurrentActorPointer->control_state_progress = 0;
        }
    } else {
block_6:
        if (D_global_asm_807FBB70.unk200 == 4) {
            arg0->unk0 = (s32) D_global_asm_807FBB70.unk1FC;
            D_global_asm_807FBB70.unk1FC->noclip_byte = 1;
            temp_v0_43 = M2C_FIELD(arg0->unk0, PlayerAdditionalActorData **, 0x174);
            temp_v0_43->unk1F0 |= 0x20000000;
            gCurrentActorPointer->control_state_progress = 1;
            arg0->unk4 = 2;
            M2C_FIELD(arg0, s32 *, 0x3C) = 0;
        }
    }
}
#endif

/*
// Needs some PaaD untangling I think
// Switch case for control_state_progress?
void func_global_asm_806833DC(YetAnotherAdditionalActorData *arg0) {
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
                if ((temp_v0 == 0xB) && (func_global_asm_8061CB50(&gCurrentActorPointer) == 0)) {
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
            func_global_asm_806C93E4(temp_a0, temp_a1, &gCurrentActorPointer);
            func_global_asm_806C9304(arg0->unk0, temp_a1);
            sp20 = phi_v0;
            func_global_asm_80659620(&arg0->unk2C, &arg0->unk30, &arg0->unk34, phi_v0);
            func_global_asm_80659670(1.0f, 1.0f, 1.0f, sp20);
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
                func_global_asm_80602CE0(0x65, 0x7E - *(&D_global_asm_8074E848 + (arg0->unk6 * 4)), 1);
                phi_a1 = arg0->unk6;
            }
            setFlag(func_global_asm_805FF018(gCurrentActorPointer->unk58, phi_a1), TRUE, FLAG_TYPE_PERMANENT);
            func_global_asm_80682E38(arg0);
            func_global_asm_80627878(sp30->unk104);
            arg0->unk38 = sp34->unkE6;
            sp34->unkE6 = gCurrentActorPointer->y_rotation;
            func_global_asm_8060DEC8(); // saveTheGame()
            playCutscene(gCurrentActorPointer, 0xE, 0xC);
            func_global_asm_8061B650(sp30->unk104);
            func_global_asm_806FB218();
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
#if 1 // NMDRAFT func_global_asm_806836D0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/func_global_asm_806836D0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_806C8E58(s16);              /* extern */
extern M2C_UNK D_global_asm_8074E816;
extern M2C_UNK D_global_asm_8074E848;

void func_global_asm_806836D0(void *arg0) {
    u16 sp4A;
    Actor *sp34;
    void *sp30;
    s32 sp28;
    Actor *temp_a0_46;
    Actor *temp_a0_92;
    Actor *temp_v1_139;
    s16 temp_s0_214;
    s16 var_v0_143;
    s32 temp_a3_26;
    s32 temp_s0_36;
    s32 temp_t3_33;
    s32 var_v1_181;
    s8 temp_v0_77;
    u16 var_s0_6;
    void *temp_a1_27;
    void *var_s0_182;

    var_s0_6 = M2C_FIELD(arg0, u16 *, 4);
    sp4A = var_s0_6;
    if (var_s0_6 != 0) {
        M2C_FIELD(arg0, u16 *, 4) = (u16) (var_s0_6 - 1);
        func_global_asm_80682AB4(arg0);
        var_s0_6 = M2C_FIELD(arg0, u16 *, 4);
    }
    M2C_FIELD(arg0, u32 *, 0x3C) = (u32) (M2C_FIELD(arg0, u32 *, 0x3C) + 1);
    if ((var_s0_6 == 0) && (func_global_asm_805FCA64() != 0)) {
        temp_a3_26 = M2C_FIELD(arg0, s8 *, 6) * 4;
        temp_a1_27 = arg0 + temp_a3_26;
        temp_t3_33 = (u32) M2C_FIELD(arg0, u32 *, 0x3C) >= 0x2329U;
        temp_s0_36 = M2C_FIELD(temp_a1_27, Actor **, 8)->unk58 == ACTOR_TAGBARREL_KONG;
        if ((((s32) D_global_asm_807FD610->unk30 >= 0x29) && (temp_t3_33 == 0)) || (temp_s0_36 == 0)) {
            M2C_FIELD(arg0, u16 *, 4) = 0x14U;
            temp_a0_46 = M2C_FIELD(temp_a1_27, Actor **, 8);
            if (temp_a0_46->unk58 == ACTOR_TAGBARREL_KONG) {
                func_global_asm_80682DF4(temp_a0_46, temp_a0_46->AAD_as_array[0], 0x8C);
            }
            M2C_FIELD(arg0, s8 *, 7) = M2C_FIELD(arg0, s8 *, 6);
            if (temp_s0_36 != 0) {
                if (D_global_asm_807FD610->unk2E >= 0) {
                    M2C_FIELD(arg0, s8 *, 0x20) = 1;
                } else {
                    M2C_FIELD(arg0, s8 *, 0x20) = -1;
                }
            }
            M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + M2C_FIELD(arg0, s8 *, 0x20));
            temp_v0_77 = M2C_FIELD(arg0, s8 *, 6);
            if (temp_v0_77 < 0) {
                M2C_FIELD(arg0, s8 *, 6) = 4;
            } else if (temp_v0_77 >= 5) {
                M2C_FIELD(arg0, s8 *, 6) = 0;
            }
            temp_a0_92 = M2C_FIELD((arg0 + (M2C_FIELD(arg0, s8 *, 6) * 4)), Actor **, 8);
            if (temp_a0_92->unk58 == ACTOR_TAGBARREL_KONG) {
                func_global_asm_80682DF4(temp_a0_92, temp_a0_92->AAD_as_array[0], 0x8B);
            }
        } else {
            if ((temp_t3_33 == 0) && (sp4A != 0)) {
                func_global_asm_80602CE0(0x65, 0x7E - *(&D_global_asm_8074E848 + temp_a3_26), 3U);
                func_global_asm_80602CE0(0x65, *(&D_global_asm_8074E848 + (M2C_FIELD(arg0, s8 *, 6) * 4)), 2U);
                return;
            }
            if ((((temp_t3_33 != 0) && (temp_s0_36 != 0)) || (D_global_asm_807FD610->unk2C & 0xE000)) && (func_global_asm_8062919C() == 0)) {
                if (temp_s0_36 != 0) {
                    temp_v1_139 = M2C_FIELD(arg0, Actor **, 0);
                    sp30 = temp_v1_139->AAD_as_array[0];
                    var_v0_143 = temp_v1_139->unk12C;
                    if (var_v0_143 == -1) {
                        var_v0_143 = 0;
                    }
                    sp34 = temp_v1_139;
                    func_global_asm_80659670(M2C_FIELD(arg0, f32 *, 0x2C), M2C_FIELD(arg0, f32 *, 0x30), M2C_FIELD(arg0, f32 *, 0x34), var_v0_143);
                    global_properties_bitfield |= 0x30030;
                    func_global_asm_80602B60(0x48, 0U);
                    func_global_asm_80602B60(0x6B, 0U);
                    func_global_asm_80602B60(0x49, 0U);
                    func_global_asm_80602B60(0x47, 0U);
                    func_global_asm_80602B60(0x65, 0U);
                    deleteActor(M2C_FIELD(arg0, Actor **, 0x1C));
                    M2C_FIELD(arg0, Actor **, 0x1C) = NULL;
                    var_v1_181 = 0;
                    var_s0_182 = arg0;
                    do {
                        sp28 = var_v1_181;
                        deleteActor(M2C_FIELD(var_s0_182, Actor **, 8));
                        var_s0_182 += 4;
                        var_v1_181 += 1;
                        M2C_FIELD(var_s0_182, s32 *, 4) = 0;
                    } while (var_v1_181 != 5);
                    gCurrentActorPointer->control_state = 2;
                    gCurrentActorPointer->control_state_progress = 0;
                    M2C_FIELD(arg0, u16 *, 4) = 0x1EU;
                    M2C_FIELD(sp30, s32 *, 0x1F0) = (s32) (M2C_FIELD(sp30, s32 *, 0x1F0) & 0xDFFFFFFF);
                    temp_s0_214 = *(&D_global_asm_8074E816 + (M2C_FIELD(arg0, s8 *, 6) * 6));
                    func_global_asm_806C8E58(temp_s0_214);
                    func_global_asm_806F09F0(sp34, temp_s0_214 & 0xFFFF);
                    M2C_FIELD(sp30, s8 *, 0x8C) = 0;
                    sp34->y_rotation = M2C_FIELD(arg0, s16 *, 0x38);
                    func_global_asm_80627888(M2C_FIELD(sp30, Actor **, 0x104));
                    func_global_asm_8061EB04(sp34, 0U);
                    func_global_asm_806291B4(3U);
                    func_global_asm_80709464(0U);
                    character_change_array->unk2DC.unk6 |= 0x11;
                    return;
                }
                playSound(0x98, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
            }
        }
    }
}
#endif

// TODO: This is probably wrong
typedef struct {
    Actor *unk8;
} Struct80683A80_arg0;

extern s32 D_global_asm_8074E85C[];

s32 func_global_asm_80683A80(Struct80683A80_arg0 *arg0, s32 arg1) {
    s32 new_var;
    s32 var_a2;

    new_var = arg0[arg1 + 2].unk8->unk58;
    var_a2 = 0;
    if ((new_var ^ 0x13C) == 0) {
        var_a2 = getTextString(2, D_global_asm_8074E85C[arg1], 1);
    }
    return var_a2;
}

// Displaylist stuff
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80683AD8)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_80150/func_global_asm_80683AD8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;

Gfx *func_global_asm_80683AD8(Gfx *dl, Actor *arg1) {
    f32 spF8;
    f32 spF0;
    s32 sp6C;
    s32 sp44;
    Gfx *temp_s0_139;
    Gfx *temp_t0_50;
    Gfx *temp_t1_59;
    Gfx *temp_v1_35;
    Gfx *var_s0_176;
    f32 temp_f0_188;
    f32 temp_f0_214;
    f32 temp_f0_301;
    f32 temp_f0_314;
    f32 temp_f12_38;
    f32 temp_f14_330;
    f32 temp_f2_191;
    f32 temp_f2_198;
    f32 var_f0_210;
    f32 var_f0_326;
    f32 var_f12_193;
    f32 var_f12_309;
    f32 var_f2_220;
    f32 var_f2_336;
    f32 var_f6_143;
    s32 temp_f10_73;
    s32 temp_v0_289;
    u16 temp_t9_138;
    void *temp_s1_33;

    temp_s1_33 = arg1->AAD_as_array[0];
    temp_v1_35 = dl + 8;
    temp_f12_38 = (f32) ((f64) (D_global_asm_80744494 - 0x1E) * 4.0);
    if (arg1->control_state != 1) {
        return dl;
    }
    dl->words.w0 = 0xDE000000;
    dl->words.w1 = (u32) &D_1000118;
    temp_t0_50 = temp_v1_35 + 8;
    M2C_FIELD(dl, s32 *, 8) = 0xFCFFFFFF;
    temp_v1_35->words.w1 = 0xFFFCF279;
    M2C_FIELD(temp_v1_35, s32 *, 8) = 0xDA380007;
    temp_t0_50->words.w1 = (u32) &D_20000C0;
    temp_t1_59 = temp_t0_50 + 8;
    temp_t1_59->words.w1 = (u32) &D_2000180;
    M2C_FIELD(temp_t0_50, s32 *, 8) = 0xDA380003;
    temp_f10_73 = (s32) temp_f12_38;
    sp44 = (s32) (s16) temp_f10_73;
    spF0 = temp_f12_38;
    temp_t9_138 = M2C_FIELD(temp_s1_33, u16 *, 4);
    temp_s0_139 = displayImage(displayImage(temp_t1_59 + 8, (((u32) ((u32) object_timer >> 1) % 12U) + 0x83) & 0xFFFF, 0, 2, 0x20, 0x10, 0xA0, (s16) (s32) (s16) temp_f10_73, 5.0f, 5.0f, 0, 0.0f), (((u32) ((u32) object_timer >> 1) % 12U) + 0x83) & 0xFFFF, 0, 2, 0x20, 0x10, (s16) (s32) ((f64) (D_global_asm_80744490 - 0x28) * 4.0), (s16) sp44, 5.0f, 5.0f, 0xB4, 0.0f);
    var_f6_143 = (f32) temp_t9_138;
    if ((s32) temp_t9_138 < 0) {
        var_f6_143 += 4294967296.0f;
    }
    spF8 = var_f6_143 * 0.05f;
    sp6C = func_global_asm_80683A80((Struct80683A80_arg0 *) temp_s1_33, (s32) M2C_FIELD(temp_s1_33, s8 *, 6));
    var_s0_176 = temp_s0_139 + 8;
    spF0 -= (f32) func_global_asm_806FD894(1) * 1.2f;
    temp_s0_139->words.w1 = 0xFF2CFE7F;
    temp_s0_139->words.w0 = 0xFCFF97FF;
    if (sp6C != 0) {
        temp_f0_188 = 1.0f - spF8;
        temp_f2_191 = temp_f0_188 * 0.5f;
        var_f12_193 = temp_f2_191;
        if (M2C_FIELD(temp_s1_33, s8 *, 0x20) < 0) {
            var_f12_193 = 1.0f - temp_f2_191;
        }
        temp_f2_198 = 2.0f * temp_f0_188;
        if (temp_f2_198 < 1.0f) {
            var_f0_210 = 0.0f;
        } else {
            temp_f0_214 = temp_f2_198 - 1.0f;
            if (temp_f0_214 > 1.0f) {
                var_f2_220 = 1.0f;
            } else {
                var_f2_220 = temp_f0_214;
            }
            var_f0_210 = var_f2_220;
        }
        M2C_FIELD(temp_s0_139, s32 *, 8) = 0xFA000000;
        var_s0_176->words.w1 = ((u32) (var_f0_210 * 255.0f) & 0xFF) | ~0xFF;
        var_s0_176 = printText(var_s0_176 + 8, (s16) (s32) (var_f12_193 * ((f32) D_global_asm_80744490 * 4.0f)), (s16) (s32) spF0, 0.6f, (s8 *) sp6C);
    }
    if (M2C_FIELD(temp_s1_33, u16 *, 4) != 0) {
        temp_v0_289 = func_global_asm_80683A80((Struct80683A80_arg0 *) temp_s1_33, (s32) M2C_FIELD(temp_s1_33, s8 *, 7));
        if (temp_v0_289 != 0) {
            temp_f0_301 = 0.5f * spF8;
            var_f12_309 = temp_f0_301;
            if (M2C_FIELD(temp_s1_33, s8 *, 0x20) > 0) {
                var_f12_309 = 1.0f - temp_f0_301;
            }
            temp_f0_314 = 2.0f * spF8;
            if (temp_f0_314 < 1.0f) {
                var_f0_326 = 0.0f;
            } else {
                temp_f14_330 = temp_f0_314 - 1.0f;
                if (temp_f14_330 > 1.0f) {
                    var_f2_336 = 1.0f;
                } else {
                    var_f2_336 = temp_f14_330;
                }
                var_f0_326 = var_f2_336;
            }
            var_s0_176->words.w0 = 0xFA000000;
            var_s0_176->words.w1 = ((u32) (var_f0_326 * 255.0f) & 0xFF) | ~0xFF;
            var_s0_176 = printText(var_s0_176 + 8, (s16) (s32) (var_f12_309 * ((f32) D_global_asm_80744490 * 4.0f)), (s16) (s32) spF0, 0.6f, (s8 *) temp_v0_289);
        }
    }
    return var_s0_176;
}
#endif

void func_global_asm_8068408C(Actor *arg0) {
    s32 kongIndex;

    for (kongIndex = 0; kongIndex < 5; kongIndex++) {
        if (isFlagSet(func_global_asm_805FF018(arg0->unk58, kongIndex), FLAG_TYPE_PERMANENT)) {
            func_global_asm_8068A764(arg0, D_global_asm_8074E814[kongIndex].unk4);
        }
    }
}

// Tag barrel
void func_global_asm_8068412C(void) {
    YetAnotherAdditionalActorData *YaaD;

    YaaD = gCurrentActorPointer->YaaD;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        YaaD->unk22 = gCurrentActorPointer->y_rotation;
        YaaD->unk24 = gCurrentActorPointer->y_position;
        gCurrentActorPointer->unk146 = 0;
        gCurrentActorPointer->unk15E = 0;
        func_global_asm_80714998(2);
        func_global_asm_807149FC(-1);
        func_global_asm_807149B8(1);
        func_global_asm_807149A8(1000);
        func_global_asm_80714A28(4);
        drawSpriteAtPosition(
            &D_global_asm_8071FC8C,
            1.3f,
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->y_position + 13.0,
            gCurrentActorPointer->z_position
        );
        if (func_global_asm_80689F2C()) {
            gCurrentActorPointer->draw_distance = 2000;
        } else {
            gCurrentActorPointer->draw_distance = 350;
        }
        gCurrentActorPointer->floor = gCurrentActorPointer->y_position;
        func_global_asm_80665564(gCurrentActorPointer, 0.0f);
        gCurrentActorPointer->locked_to_pad = 0;
        gCurrentActorPointer->object_properties_bitfield |= 2;
    }
    func_global_asm_8068408C(gCurrentActorPointer);
    func_global_asm_80680774();
    func_global_asm_8067ACB4(gCurrentActorPointer);

    switch (gCurrentActorPointer->control_state) {
        case 0:
            if (YaaD->unk4) {
                YaaD->unk4--;
                if (!YaaD->unk4) {
                    gCurrentActorPointer->noclip_byte = 2;
                }
            } else {
                func_global_asm_806833DC(YaaD);
            }
            if (gCurrentActorPointer->control_state_progress == 0xA) {
                if ((gPlayerPointer->unk6A & 4) || func_global_asm_806C9D7C()) {
                    gCurrentActorPointer->control_state_progress = 0;
                } else {
                    if ((gPlayerPointer->locked_to_pad != 1) && (gPlayerPointer->unk6A & gPlayerPointer->unk6C & 1)) {
                        func_global_asm_806832F4(gPlayerPointer->unk58, 1);
                    }
                }
            }
            break;
        case 1:
            func_global_asm_806836D0(YaaD);
            addActorToTextOverlayRenderArray(func_global_asm_80683AD8, gCurrentActorPointer, 3);
            break;
        case 2:
            if (YaaD->unk4) {
                YaaD->unk4--;
            } else {
                func_global_asm_8067AAB8(gCurrentActorPointer, YaaD->unk0, YaaD->unk38, 180.0f, 0x46);
                func_global_asm_80679200(YaaD->unk0, gCurrentActorPointer, 0x40, 1, 0, 0);
                func_global_asm_806FB2B8();
                gCurrentActorPointer->control_state = 0;
                gCurrentActorPointer->control_state_progress = 0;
                if (func_global_asm_806832F4(gPlayerPointer->unk58, 0)) {
                    gCurrentActorPointer->control_state_progress = 0xA;
                }
                YaaD->unk4 = 0x1E;
            }
            break;
    }
    func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0x1E, 0x1E, 1, 0x64, 0x78, 0, 1.0f);
    if (gCurrentActorPointer->control_state != 1) {
        gCurrentActorPointer->y_rotation += 0x32;
        gCurrentActorPointer->y_rotation &= 0xFFF;
        gCurrentActorPointer->y_position = func_global_asm_80612794(YaaD->unk28) * 5.0f + YaaD->unk24;
        YaaD->unk28 += 0x32;
        YaaD->unk28 &= 0xFFF;
    }
    renderActor(gCurrentActorPointer, 0);
}

void func_global_asm_806844EC(void) {
    func_global_asm_8068412C();
}

void func_global_asm_8068450C(void) {
    func_global_asm_8068412C();
}

void func_global_asm_8068452C(void) {
    func_global_asm_8068412C();
}
