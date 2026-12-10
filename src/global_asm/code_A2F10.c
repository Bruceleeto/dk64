#include "common.h"

extern f32 D_global_asm_80750394;
extern f32 D_global_asm_80750398;
extern u8 D_global_asm_807503D4[];
extern u8 D_global_asm_807503E0[];

extern u8 D_global_asm_80750AB8;
extern u8 D_global_asm_80750AD4;

// rodata
const char D_global_asm_8075A410[] = "DONKEY";
const char D_global_asm_8075A418[] = "DIDDY";
const char D_global_asm_8075A420[] = "LANKY";
const char D_global_asm_8075A428[] = "TINY";
const char D_global_asm_8075A430[] = "CHUNKY";
const char D_global_asm_8075A438[] = "KING";
const char D_global_asm_8075A440[] = "K.";
const char D_global_asm_8075A444[] = "ROOL";
const char D_global_asm_8075A44C[] = "KONG";
// const char D_global_asm_8075A454[] = "ROUND";
// const char D_global_asm_8075A45C[] = "%d";
// const char D_global_asm_8075A460[] = "%d";
// const char D_global_asm_8075A464[] = "%d";
// const f64 D_global_asm_8075A498 = 1.04;
// const f64 D_global_asm_8075A4A0 = 0.01;
// const f64 D_global_asm_8075A4A8 = 6.66666666999999968;
// const f64 D_global_asm_8075A4B0 = 6.66666666999999968;
// const f64 D_global_asm_8075A4B8 = 6.66666666999999968;
// const f64 D_global_asm_8075A4C0 = 6.66666666999999968;
// const f64 D_global_asm_8075A4C8 = 0.02;
// const f64 D_global_asm_8075A4D0 = 0.01;
// const f64 D_global_asm_8075A4D8 = 0.3;
// const f32 D_global_asm_8075A504 = 99999.0f;
// const f32 D_global_asm_8075A508 = 99999.0f;
// const f64 D_global_asm_8075A510 = 0.1;
// const f64 D_global_asm_8075A518 = 0.15;
// const f64 D_global_asm_8075A520 = 0.8;
// const f64 D_global_asm_8075A528 = 0.3;
// const f64 D_global_asm_8075A530 = 1.2;
// const f64 D_global_asm_8075A538 = 0.3;
// const f64 D_global_asm_8075A540 = 0.15;

extern s32 D_global_asm_807FBB68;
extern u8 D_global_asm_807FBD70;

extern char *D_global_asm_80750338[];

// Jumptable, close, doable
// https://decomp.me/scratch/yqWRH
#if 1 // NMDRAFT func_global_asm_8069E210
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_A2F10/func_global_asm_8069E210.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8069E210(void) {
    s16 temp_v0_76;
    s16 var_s1_50;
    u32 temp_v0_28;

    temp_v0_28 = gCurrentActorPointer->object_properties_bitfield;
    if (!(temp_v0_28 & 0x10)) {
        gCurrentActorPointer->object_properties_bitfield = temp_v0_28 & ~4;
        func_global_asm_80613C48(gCurrentActorPointer, 0x407, 0.0f, 0.0f);
        func_global_asm_80614D00(gCurrentActorPointer, 0.0f, 0.0f);
    }
    var_s1_50 = 0;
    if ((s32) D_global_asm_807FBB70.unk254 > 0) {
        do {
            if (D_global_asm_807FBB70.unk278[var_s1_50]->unk0 == 0) {
                gCurrentActorPointer->object_properties_bitfield |= 4;
                func_global_asm_80613CA8(gCurrentActorPointer, 0x407, 0.0f, 0.0f);
                func_global_asm_80614D00(gCurrentActorPointer, 1.0f, 0.0f);
                temp_v0_76 = func_global_asm_80688E68(gCurrentActorPointer);
                switch (temp_v0_76) {
                case 5:
                    playSound(0x1D7, 0x7FFF, 63.0f, 1.0f, 0x1EU, 0U);
                    break;
                case 6:
                    playSound(0x1D8, 0x7FFF, 63.0f, 1.0f, 0x1EU, 0U);
                    break;
                case 7:
                    playSound(0x1D9, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
                    break;
                case 8:
                    playSound(0x1DA, 0x7FFF, 63.0f, 1.0f, 2U, 0U);
                    break;
                case 9:
                    playSound(0x1DB, 0x7FFF, 63.0f, 1.0f, 0x1EU, 0U);
                    break;
                case 10:
                    playSound(0x1DC, 0x7FFF, 63.0f, 1.0f, 0x1EU, 0U);
                    break;
                }
            }
            var_s1_50 += 1;
        } while (var_s1_50 < (s32) D_global_asm_807FBB70.unk254);
    }
    if (M2C_FIELD(*gCurrentActorPointer->animation_state, f32 *, 0x24) == 0.0f) {
        gCurrentActorPointer->object_properties_bitfield &= ~4;
    }
    renderActor(gCurrentActorPointer, 0U);
}
#endif

s32 func_global_asm_80613CA8(Actor *, s32, f32, f32);

/*
void func_global_asm_8069E210(void) {
    s16 i;
    Struct807FBB70_unk278 *temp;
    s32 ya;

    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->object_properties_bitfield &= ~4;
        func_global_asm_80613C48(gCurrentActorPointer, 0x407, 0.0f, 0.0f);
        func_global_asm_80614D00(gCurrentActorPointer, 0.0f, 0.0f);
    }

    for (i = 0; i < D_global_asm_807FBB70.unk254; i++) {
        temp = D_global_asm_807FBB70.unk278[i];
        if (temp->unk0 == 0) {
            ya = gCurrentActorPointer->object_properties_bitfield;
            gCurrentActorPointer->object_properties_bitfield = ya | 4;
            func_global_asm_80613CA8(gCurrentActorPointer, 0x407, 0.0f, 0.0f);
            func_global_asm_80614D00(gCurrentActorPointer, 1.0f, 0.0f);
            switch (func_global_asm_80688E68(gCurrentActorPointer)) {
                case 5:
                    playSound(0x1D7, 0x7FFF, 63.0f, 1.0f, 0x1E, 0);
                    break;
                case 6:
                    playSound(0x1D8, 0x7FFF, 63.0f, 1.0f, 0x1E, 0);
                    break;
                case 7:
                    playSound(0x1D9, 0x7FFF, 63.0f, 1.0f, 0, 0);
                    break;
                case 8:
                    playSound(0x1DA, 0x7FFF, 63.0f, 1.0f, 2, 0);
                    break;
                case 9:
                    playSound(0x1DB, 0x7FFF, 63.0f, 1.0f, 0x1E, 0);
                    break;
                case 10:
                    playSound(0x1DC, 0x7FFF, 63.0f, 1.0f, 0x1E, 0);
                    break;
            }
        }
    }
    if (gCurrentActorPointer->animation_state->unk0->unk24 == 0.0f) {
        gCurrentActorPointer->object_properties_bitfield &= ~4;
    }
    renderActor(gCurrentActorPointer, 0);
}
*/

void func_global_asm_8069E490(u16 arg0, s16 arg1) {
    func_global_asm_806A5DF0(arg0, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0, 0, arg1, gCurrentActorPointer);
}

void func_global_asm_8069E4E0(s16 arg0) {
    Actor *temp_a1;
    s16 i;

    for (i = 0; i < D_global_asm_807FBB34; i++) {
        temp_a1 = D_global_asm_807FB930[i].unk0;
        if (gCurrentActorPointer == temp_a1->unk11C) {
            func_global_asm_8067A70C(gCurrentActorPointer, temp_a1, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + arg0, gCurrentActorPointer->z_position, 2, 1);
        }
    }
}

void func_global_asm_8069E5B8(void) {
    Actor *temp_a0;
    s16 phi_s0;

    for (phi_s0 = 0; phi_s0 < D_global_asm_807FBB34; phi_s0++) {
        temp_a0 = D_global_asm_807FB930[phi_s0].unk0;
        if (gCurrentActorPointer == temp_a0->unk11C) {
            func_global_asm_80679200(temp_a0, gCurrentActorPointer, 0x02000000, 1, 0, 0);
        }
    }
}

// TODO: Yikes, needs a dx dz macro or something...
int func_global_asm_8069E660(Actor *arg0, f32 arg1, f32 arg2) {
    return (arg0->y_position - 8.0f) <= gCurrentActorPointer->y_position
        && gCurrentActorPointer->y_position < (arg0->y_position + arg1)
        && ((((arg0->x_position - gCurrentActorPointer->x_position) * (arg0->x_position - gCurrentActorPointer->x_position)) + ((arg0->z_position - gCurrentActorPointer->z_position) * (arg0->z_position - gCurrentActorPointer->z_position))) < arg2)
        && (arg0->noclip_byte != 1);
}

s32 func_global_asm_8069E724(Actors actorBehaviourIndex) {
    switch (actorBehaviourIndex) {
        case ACTOR_DK:
            return 0xB;
        case ACTOR_DIDDY:
            return 0xE;
        case ACTOR_TINY:
        case ACTOR_CHUNKY:
        case ACTOR_KRUSHA:
            return 0xA;
        case ACTOR_LANKY:
            return 0xD;
        default:
            return 0;
    }
}

// Doable, close
// https://decomp.me/scratch/yDXeC
#if 1 // NMDRAFT func_global_asm_8069E774
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_A2F10/func_global_asm_8069E774.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80613448(Actor *);              /* extern */

void func_global_asm_8069E774(void) {
    s32 unksp62; /* m2c: undeclared stack slot */
    u16 sp8E;
    f32 sp88;
    u8 sp87;
    void *sp80;
    u8 sp7F;
    Actor *sp78;
    s32 *sp74;
    void *sp70;
    s32 sp60;
    s32 sp50;
    f32 sp48;
    Actor *temp_a0_441;
    Actor *temp_s1_419;
    Actor *temp_v0_43;
    ActorAnimationState *temp_s0_255;
    ActorAnimationState *temp_s0_263;
    ActorAnimationState *temp_s0_268;
    ActorAnimationState *temp_s0_284;
    f32 temp_f0_375;
    f32 var_f18_342;
    f32 var_f6_455;
    s16 temp_v0_305;
    s32 temp_v0_164;
    s32 var_s0_424;
    s32 var_v1_426;
    u16 temp_t7_337;
    u8 temp_t8_450;
    u8 temp_v1_306;
    void *temp_t0_45;
    void *var_t0_282;

    sp8E = 0x12C;
    sp87 = 0;
    sp7F = 0;
    temp_v0_43 = gCurrentActorPointer->unk11C;
    temp_t0_45 = gCurrentActorPointer->AAD_as_array[0];
    if ((temp_v0_43 != NULL) && (temp_v0_43->interactable & 1)) {
        sp78 = temp_v0_43;
        sp7F = 1;
    } else {
        sp78 = gPlayerPointer;
    }
    sp80 = sp78->AAD_as_array[0];
    if (((s32) cc_number_of_players >= 2) && (D_global_asm_80750AB8 == 1)) {
        sp74 = gPlayerPointer->AAD_as_array[0] + 0x1F0;
    } else {
        sp74 = sp80 + 0x1F0;
    }
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        M2C_FIELD(temp_t0_45, s16 *, 0xC) = (s16) (u32) sp78->ledge_info_pointer->unk14;
        gCurrentActorPointer->draw_distance = 0x3E8;
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        sp70 = temp_t0_45;
        func_global_asm_8068842C(gCurrentActorPointer, 0, 1);
        func_global_asm_80688370(gCurrentActorPointer, 0, 1.0f);
        func_global_asm_80688460(gCurrentActorPointer, 0, 1U);
        *sp74 |= 0x02000000;
        gCurrentActorPointer->object_properties_bitfield |= 0x800000;
        gCurrentActorPointer->unk16A = 0xFF;
        gCurrentActorPointer->unk16B = 0xFF;
        gCurrentActorPointer->unk16C = 0xFF;
        temp_v0_164 = func_global_asm_80613448(gCurrentActorPointer);
        switch (temp_v0_164) {                      /* irregular */
        case 0xAD:
            M2C_FIELD(temp_t0_45, s8 *, 0x10) = 0xFF;
            M2C_FIELD(temp_t0_45, s8 *, 0x11) = 0xFF;
block_20:
            M2C_FIELD(temp_t0_45, s8 *, 0x12) = 0x32;
            break;
        case 0xAE:
            M2C_FIELD(temp_t0_45, s8 *, 0x10) = 0xFF;
            M2C_FIELD(temp_t0_45, s8 *, 0x11) = 0x32;
            goto block_20;
        case 0xD1:
            M2C_FIELD(temp_t0_45, s8 *, 0x10) = 0xCA;
            M2C_FIELD(temp_t0_45, s8 *, 0x11) = 0x5B;
            M2C_FIELD(temp_t0_45, s8 *, 0x12) = 0xFF;
            break;
        case 0xD0:
            M2C_FIELD(temp_t0_45, s8 *, 0x10) = 0;
            M2C_FIELD(temp_t0_45, s8 *, 0x11) = 0x96;
            M2C_FIELD(temp_t0_45, s8 *, 0x12) = 0xFF;
            break;
        case 0xCF:
            M2C_FIELD(temp_t0_45, s8 *, 0x10) = 0x32;
            M2C_FIELD(temp_t0_45, s8 *, 0x11) = 0xFF;
            goto block_20;
        }
        if (sp7F != 0) {
            M2C_FIELD(temp_t0_45, f32 *, 0) = 2.0f;
        } else {
            M2C_FIELD(temp_t0_45, f32 *, 0) = 1.5f;
        }
        if (gCurrentActorPointer->unk15F != 0) {
            sp70 = temp_t0_45;
            func_global_asm_8066E8E4(gCurrentActorPointer, 0.0f, 0.0f, 0.0f, 1.0f, 0);
        }
    }
    sp70 = temp_t0_45;
    if (func_global_asm_8061CB50() != 0) {
        sp70 = temp_t0_45;
        func_global_asm_8061F0B0(M2C_FIELD(sp80, Actor **, 0x104), 0xAU, 0xAU);
    }
    temp_s0_255 = gCurrentActorPointer->animation_state;
    temp_s0_255->scale[0] = (f32) ((f64) temp_s0_255->scale[0] * gCurrentActorPointer->unk160);
    temp_s0_263 = gCurrentActorPointer->animation_state;
    temp_s0_263->scale[2] = temp_s0_263->scale[0];
    temp_s0_268 = gCurrentActorPointer->animation_state;
    temp_s0_268->scale[1] = (f32) ((f64) temp_s0_268->scale[1] * 1.04);
    sp70 = temp_t0_45;
    var_t0_282 = temp_t0_45;
    temp_s0_284 = gCurrentActorPointer->animation_state;
    temp_s0_284->scale[1] = (f32) ((f64) temp_s0_284->scale[1] + (0.01 * (f64) func_global_asm_80612794(gCurrentActorPointer->unkEE)));
    gCurrentActorPointer->unkEE += 0x1F4;
    gCurrentActorPointer->y_rotation += 0x32;
    gCurrentActorPointer->control_state += 1;
    temp_v0_305 = gCurrentActorPointer->unk168;
    temp_v1_306 = gCurrentActorPointer->control_state;
    if (temp_v0_305 == temp_v1_306) {
        sp70 = var_t0_282;
        func_global_asm_80688460(gCurrentActorPointer, 0, 0U);
        goto block_35;
    }
    if (temp_v0_305 < (s32) temp_v1_306) {
        sp8E = 0x12C - ((temp_v1_306 - temp_v0_305) * 0x28);
        sp70 = var_t0_282;
        if (func_global_asm_80688540(gCurrentActorPointer, 0) == 0) {
            sp87 = 1;
            *sp74 &= 0xFDFFFFFF;
            temp_t7_337 = M2C_FIELD(var_t0_282, u16 *, 0xC);
            var_f18_342 = (f32) temp_t7_337;
            if ((s32) temp_t7_337 < 0) {
                var_f18_342 += 4294967296.0f;
            }
            sp70 = var_t0_282;
            func_global_asm_8066EB40(sp78, var_f18_342);
            func_global_asm_8066E9EC(sp78, func_global_asm_8069E724(sp78->unk58), 0.0f);
            deleteActor(gCurrentActorPointer);
block_35:
            var_t0_282 = sp70;
        }
    }
    sp70 = var_t0_282;
    func_global_asm_806595F0(1U);
    temp_f0_375 = (f32) sp8E;
    sp48 = temp_f0_375;
    createLight(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0.0f, 0.0f, 0.0f, gCurrentActorPointer->animation_state->scale[0] * temp_f0_375 * M2C_FIELD(var_t0_282, f32 *, 0), 0U, (u8) (s32) M2C_FIELD(var_t0_282, u8 *, 0x10), (u8) (s32) M2C_FIELD(var_t0_282, u8 *, 0x11), (u8) (s32) M2C_FIELD(var_t0_282, u8 *, 0x12));
    if (current_map != MAP_DK_RAP) {
        if ((sp7F == 0) || (gCurrentActorPointer->unk15F != 0)) {
            sp60 = 0x2E;
            if (func_global_asm_80714608(0) != 0) {
                sp60 = 0xE;
            }
            temp_s1_419 = gCurrentActorPointer;
            var_s0_424 = 0;
            var_v1_426 = 0;
            sp88 = temp_s1_419->animation_state->scale[0] * sp48;
            sp88 *= sp88;
            if ((s32) cc_number_of_players > 0) {
                do {
                    temp_a0_441 = M2C_FIELD((character_change_array + var_v1_426), Actor **, 4);
                    if ((sp7F == 0) || ((var_s0_424 != M2C_FIELD(sp80, u8 *, 0x1A4)) && (temp_a0_441->control_state != 0x84))) {
                        temp_t8_450 = temp_a0_441->unk15E;
                        var_f6_455 = (f32) temp_t8_450;
                        if ((s32) temp_t8_450 < 0) {
                            var_f6_455 += 4294967296.0f;
                        }
                        sp50 = var_v1_426;
                        if (func_global_asm_8069E660(temp_a0_441, var_f6_455, sp88) != 0) {
                            sp50 = var_v1_426;
                            setAction(unksp62, gCurrentActorPointer, var_s0_424 & 0xFF);
                        }
                    }
                    var_s0_424 += 1;
                    var_v1_426 += 0x2F0;
                } while (var_s0_424 < (s32) cc_number_of_players);
            }
            if (temp_s1_419->unk15F != 0) {
                func_global_asm_8066EB40(temp_s1_419, (f32) (2.0 * ((f64) (temp_s1_419->animation_state->scale[0] * sp48) * 6.66666667)));
                func_global_asm_8066E9EC(gCurrentActorPointer, 1, (f32) ((f64) (gCurrentActorPointer->animation_state->scale[0] * sp48) * 6.66666667));
            }
        } else if (sp87 == 0) {
            func_global_asm_8066EB40(gCurrentActorPointer->unk11C, (f32) (2.0 * ((f64) (gCurrentActorPointer->animation_state->scale[0] * sp48) * 6.66666667)));
            func_global_asm_8066E9EC(gCurrentActorPointer->unk11C, func_global_asm_8069E724(sp78->unk58), (f32) ((f64) (gCurrentActorPointer->animation_state->scale[0] * sp48) * 6.66666667));
            func_global_asm_8066E5F8(sp78, func_global_asm_8069E724(sp78->unk58), 3U);
        }
    }
    renderActor(gCurrentActorPointer, 0U);
}
#endif

// TODO: Add to aaD union
typedef struct {
    f32 unk0; // Used
    f32 unk4;
    f32 unk8;
    u16 unkC; // Used
    u16 unkE;
    u8 unk10; // Used
    u8 unk11; // Used
    u8 unk12; // Used
} AAD_global_asm_8069E774;

/*
void func_global_asm_8069E774(void) {
    u16 sp8E;
    f32 sp88;
    u8 sp87;
    PlayerAdditionalActorData *PaaD;
    u8 sp7F;
    Actor *sp78;
    s32 *sp74;
    AAD_global_asm_8069E774 *var_t0;
    s32 playerIndex;
    Actor *player;
    s32 sp60;
    PlayerAdditionalActorData *pad;

    sp8E = 300;
    sp87 = 0;
    sp7F = 0;
    var_t0 = gCurrentActorPointer->additional_actor_data;
    if ((gCurrentActorPointer->unk11C != NULL) && (gCurrentActorPointer->unk11C->interactable & 1)) {
        sp78 = gCurrentActorPointer->unk11C;
        sp7F = 1;
    } else {
        sp78 = gPlayerPointer;
    }
    PaaD = sp78->additional_actor_data;
    if ((cc_number_of_players >= 2) && (D_global_asm_80750AB8 == 1)) {
        pad = gPlayerPointer->PaaD;
        sp74 = &pad->unk1F0;
    } else {
        sp74 = &PaaD->unk1F0;
    }
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        var_t0->unkC = sp78->ledge_info_pointer->unk14;
        gCurrentActorPointer->draw_distance = 1000;
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        func_global_asm_8068842C(gCurrentActorPointer, 0, 1);
        func_global_asm_80688370(gCurrentActorPointer, 0, 1.0f);
        func_global_asm_80688460(gCurrentActorPointer, 0, 1);
        *sp74 |= 0x02000000;
        gCurrentActorPointer->object_properties_bitfield |= 0x800000;
        gCurrentActorPointer->unk16A = 0xFF;
        gCurrentActorPointer->unk16B = 0xFF;
        gCurrentActorPointer->unk16C = 0xFF;
        switch (func_global_asm_80613448(gCurrentActorPointer)) {
            case 0xAD:
                var_t0->unk10 = 0xFF;
                var_t0->unk11 = 0xFF;
                var_t0->unk12 = 0x32;
                break;
            case 0xAE:
                var_t0->unk10 = 0xFF;
                var_t0->unk11 = 0x32;
                var_t0->unk12 = 0x32;
                break;
            case 0xD1:
                var_t0->unk10 = 0xCA;
                var_t0->unk11 = 0x5B;
                var_t0->unk12 = 0xFF;
                break;
            case 0xD0:
                var_t0->unk10 = 0;
                var_t0->unk11 = 0x96;
                var_t0->unk12 = 0xFF;
                break;
            case 0xCF:
                var_t0->unk10 = 0x32;
                var_t0->unk11 = 0xFF;
                var_t0->unk12 = 0x32;
                break;
        }
        if (sp7F != 0) {
            var_t0->unk0 = 2.0f;
        } else {
            var_t0->unk0 = 1.5f;
        }
        if (gCurrentActorPointer->unk15F != 0) {
            func_global_asm_8066E8E4(gCurrentActorPointer, 0, 0, 0, 1.0f, 0);
        }
    }
    if (func_global_asm_8061CB50() != 0) {
        func_global_asm_8061F0B0(PaaD->unk104, 0xA, 0xA);
    }
    gCurrentActorPointer->animation_state->scale_x *= gCurrentActorPointer->unk160;
    gCurrentActorPointer->animation_state->scale_z = gCurrentActorPointer->animation_state->scale_x;
    gCurrentActorPointer->animation_state->scale_y *= 1.04;
    gCurrentActorPointer->animation_state->scale_y += (0.01 * func_global_asm_80612794(gCurrentActorPointer->unkEE));
    gCurrentActorPointer->unkEE += 0x1F4;
    gCurrentActorPointer->y_rotation += 0x32;
    gCurrentActorPointer->control_state++;
    if (gCurrentActorPointer->control_state == gCurrentActorPointer->unk168) {
        func_global_asm_80688460(gCurrentActorPointer, 0, 0);
    } else if (gCurrentActorPointer->unk168 < gCurrentActorPointer->control_state) {
        sp8E = 300 - ((gCurrentActorPointer->control_state - gCurrentActorPointer->unk168) * 40);
        if (func_global_asm_80688540(gCurrentActorPointer, 0) == 0) {
            sp87 = 1;
            *sp74 &= 0xFDFFFFFF;
            func_global_asm_8066EB40(sp78, var_t0->unkC);
            func_global_asm_8066E9EC(sp78, func_global_asm_8069E724(sp78->unk58), 0.0f);
            deleteActor(gCurrentActorPointer);
        }
    }
    func_global_asm_806595F0(1);
    createLight(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0, 0, 0, gCurrentActorPointer->animation_state->scale_x * sp8E * var_t0->unk0, 0, var_t0->unk10, var_t0->unk11, var_t0->unk12);
    if (current_map != MAP_DK_RAP) {
        if ((!sp7F) || (gCurrentActorPointer->unk15F != 0)) {
            s32 max;
            sp60 = 0x2E;
            if (func_global_asm_80714608(0)) {
                sp60 = 0xE;
            }
            sp88 = gCurrentActorPointer->animation_state->scale_x * sp8E;
            sp88 *= sp88;
            max = cc_number_of_players;
            for (playerIndex = 0; playerIndex < cc_number_of_players; playerIndex++) {
                player = character_change_array[playerIndex].playerPointer;
                if ((!sp7F) || ((playerIndex != PaaD->unk1A4) && (player->control_state != 0x84))) {
                    if (func_global_asm_8069E660(player, player->unk15E, sp88)) {
                        setAction(sp60, gCurrentActorPointer, playerIndex);
                    }
                }
            }
            if (gCurrentActorPointer->unk15F != 0) {
                func_global_asm_8066EB40(gCurrentActorPointer, 2.0 * ((gCurrentActorPointer->animation_state->scale_x * sp8E) * 6.66666666999999968));
                func_global_asm_8066E9EC(gCurrentActorPointer, 1, (gCurrentActorPointer->animation_state->scale_x * sp8E) * 6.66666666999999968);
            }
        } else if (!sp87) {
            func_global_asm_8066EB40(gCurrentActorPointer->unk11C, 2.0 * ((gCurrentActorPointer->animation_state->scale_x * sp8E) * 6.66666666999999968));
            func_global_asm_8066E9EC(gCurrentActorPointer->unk11C, func_global_asm_8069E724(sp78->unk58), (gCurrentActorPointer->animation_state->scale_x * sp8E) * 6.66666666999999968);
            func_global_asm_8066E5F8(sp78, func_global_asm_8069E724(sp78->unk58), 3);
        }
    }
    renderActor(gCurrentActorPointer, 0);
}
*/

s32 func_global_asm_8069EF50(s16 arg0, s16 arg1, s16 arg2, s16 arg3, f32 distance) {
    f32 dx = gPlayerPointer->x_position - arg0;
    f32 dz = gPlayerPointer->z_position - arg2;

    if ((SQ(dx) + SQ(dz)) < SQ(distance)) {
        if ((arg1 <= gPlayerPointer->y_position) && (gPlayerPointer->y_position < (arg1 + arg3))) {
            return TRUE;
        }
    }
    return FALSE;
}

// doable
#if 1 // NMDRAFT func_global_asm_8069F020
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_A2F10/func_global_asm_8069F020.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8069F020(void) {
    u8 sp67;
    u16 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    s32 sp40;
    Actor *temp_s0_16;
    Actor *temp_s0_367;
    ActorAnimationState *temp_v0_253;
    ActorAnimationState *temp_v0_261;
    ActorAnimationState *temp_v0_289;
    ActorAnimationState *temp_v0_297;
    ActorAnimationState *var_v0_370;
    AnimationStateUnk0 *temp_v0_309;
    AnimationStateUnk0 *var_v0_331;
    f32 var_f0_517;
    f32 var_f0_79;
    f32 var_f10_561;
    f32 var_f4_208;
    s16 temp_v0_19;
    s16 temp_v0_77;
    u32 temp_v0_483;
    u8 temp_t6_203;
    u8 temp_v0_269;

    temp_s0_16 = gCurrentActorPointer;
    temp_v0_19 = temp_s0_16->unkF0;
    if (temp_v0_19 == 0xBB) {
        sp67 = 0x28;
    } else {
        sp67 = 0x23;
    }
    if (temp_v0_19 == 0x6A) {
        sp64 = 0x78;
    } else {
        sp64 = 0x190;
    }
    if (is_cutscene_active == 1) {
        deleteActor(temp_s0_16);
    }
    if (!(temp_s0_16->object_properties_bitfield & 0x10)) {
        temp_s0_16->draw_distance = 0x3E8;
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        func_global_asm_8068842C(gCurrentActorPointer, 0, 1);
        func_global_asm_80688370(gCurrentActorPointer, 0, 0.5f);
        func_global_asm_80688460(gCurrentActorPointer, 0, 1U);
        gCurrentActorPointer->unkEE = 0x3C;
    }
    if (temp_s0_16->unk168 != 0) {
        temp_v0_77 = temp_s0_16->unkEE;
        var_f0_79 = 1.0f;
        if (temp_v0_77 < 0x1E) {
            var_f0_79 = (f32) ((f64) temp_v0_77 / 30.0);
        }
        sp60 = var_f0_79;
        func_global_asm_806595F0(1U);
        if ((s32) gCurrentActorPointer->unk16A < 0) {

        }
        if ((s32) gCurrentActorPointer->unk16B < 0) {

        }
        temp_t6_203 = gCurrentActorPointer->unk16C;
        var_f4_208 = (f32) temp_t6_203;
        if ((s32) temp_t6_203 < 0) {
            var_f4_208 += 4294967296.0f;
        }
        createLight(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0.0f, M2C_ERROR(/* Unable to find stack arg 0x10 in block */), M2C_ERROR(/* Unable to find stack arg 0x14 in block */), M2C_ERROR(/* Unable to find stack arg 0x18 in block */), M2C_ERROR(/* Unable to find stack arg 0x1c in block */), M2C_ERROR(/* Unable to find stack arg 0x20 in block */), M2C_ERROR(/* Unable to find stack arg 0x24 in block */), (u8) (u32) (var_f4_208 * var_f0_79));
        temp_v0_253 = gCurrentActorPointer->animation_state;
        temp_v0_253->scale[0] = (f32) ((f64) temp_v0_253->scale[0] * gCurrentActorPointer->unk160);
        temp_v0_261 = gCurrentActorPointer->animation_state;
        temp_v0_261->scale[2] = (f32) ((f64) temp_v0_261->scale[2] * gCurrentActorPointer->unk160);
    }
    temp_v0_269 = temp_s0_16->control_state;
    switch (temp_v0_269) {                          /* irregular */
    case 0:
        if (temp_s0_16->unk168 == 0) {
            temp_v0_289 = temp_s0_16->animation_state;
            temp_v0_289->scale[0] = (f32) ((f64) temp_v0_289->scale[0] * temp_s0_16->unk160);
            temp_v0_297 = gCurrentActorPointer->animation_state;
            temp_v0_297->scale[2] = (f32) ((f64) temp_v0_297->scale[2] * gCurrentActorPointer->unk160);
        }
        temp_v0_309 = temp_s0_16->animation_state->unk0;
        if ((temp_v0_309->unk24 == 0.0f) || (temp_v0_309->unk4 > 5.0f)) {
            temp_s0_16->control_state = 1;
            func_global_asm_80688460(gCurrentActorPointer, 0, 0U);
        }
        break;
    case 1:
        var_v0_331 = temp_s0_16->animation_state->unk0;
        if (var_v0_331->unk24 == 0.0f) {
            if (func_global_asm_80688584(temp_s0_16, 0)->unkC < 0xE) {
                var_v0_331 = gCurrentActorPointer->animation_state->unk0;
                goto block_33;
            }
            goto block_34;
        }
block_33:
        if (var_v0_331->unk4 > 9.0f) {
block_34:
            gCurrentActorPointer->control_state = 2;
            if ((gCurrentActorPointer->unk15F != 0) && (spawnActor(ACTOR_BOSS_SHOCKWAVE, (s32) gCurrentActorPointer->unkF0) != 0)) {
                temp_s0_367 = gCurrentActorPointer;
                var_v0_370 = temp_s0_367->animation_state;
                if (var_v0_370->unk0->unk4 > 9.0f) {
                    func_global_asm_80613C48(gLastSpawnedActor, 0x4F9, 0.0f, 0.0f);
                    func_global_asm_80614D00(gLastSpawnedActor, gCurrentActorPointer->animation_state->unk48, 0.0f);
                    var_v0_370 = gCurrentActorPointer->animation_state;
                }
                moveAndScaleActorToAnother(gLastSpawnedActor, temp_s0_367, var_v0_370->scale[1]);
                gLastSpawnedActor->unkF0 = gCurrentActorPointer->unkF0;
                gLastSpawnedActor->animation_state->scale[0] = (f32) ((f64) gCurrentActorPointer->animation_state->scale[0] + 0.02);
                gLastSpawnedActor->animation_state->scale[2] = (f32) ((f64) gCurrentActorPointer->animation_state->scale[2] + 0.02);
                gLastSpawnedActor->unk15F = gCurrentActorPointer->unk15F - 1;
                gLastSpawnedActor->unk160 = gCurrentActorPointer->unk160;
            }
        }
        break;
    case 2:
        if (func_global_asm_80688540(temp_s0_16, 0) == 0) {
            gCurrentActorPointer->control_state = 3;
            if (gCurrentActorPointer->unk168 != 0) {
                gCurrentActorPointer->object_properties_bitfield &= ~4;
            } else {
                deleteActor(gCurrentActorPointer);
            }
        }
        break;
    case 3:
        temp_s0_16->unkEE -= 1;
        if (gCurrentActorPointer->unkEE == 0) {
            deleteActor(gCurrentActorPointer);
        }
        break;
    }
    if ((temp_s0_16->unkF0 != 0x6A) && !(D_global_asm_807FBB68 & 2)) {
        temp_v0_483 = temp_s0_16->object_properties_bitfield;
        if ((temp_v0_483 & 4) && (temp_v0_483 & 0x10)) {
            sp50 = temp_s0_16->position.f[1];
            getBonePosition(temp_s0_16, 1, &sp5C, &sp58, &sp54);
            sp58 += 50.0f;
            if (func_global_asm_80667110(sp5C, sp54, &sp58) != 0) {
                if (sp58 < sp50) {
                    var_f0_517 = sp50 - sp58;
                } else {
                    var_f0_517 = sp58 - sp50;
                }
                if ((var_f0_517 < 40.0f) || !(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
                    gCurrentActorPointer->position.f[1] = sp58;
                }
            }
        }
    }
    if ((gCurrentActorPointer->unk168 == 0) || (gCurrentActorPointer->control_state != 3)) {
        var_f10_561 = (f32) sp64;
        if ((s32) sp64 < 0) {
            var_f10_561 += 4294967296.0f;
        }
        sp40 = (s32) sp67;
        if ((func_global_asm_8069EF50((s16) (s32) gCurrentActorPointer->position.f[0], (s16) (s32) (gCurrentActorPointer->position.f[1] - 20.0f), (s16) (s32) gCurrentActorPointer->position.f[2], (s16) sp67, gCurrentActorPointer->animation_state->scale[0] * var_f10_561) != 0) && (func_global_asm_8069EF50((s16) (s32) gCurrentActorPointer->position.f[0], (s16) (s32) (gCurrentActorPointer->position.f[1] - 20.0f), (s16) (s32) gCurrentActorPointer->position.f[2], (s16) sp67, gCurrentActorPointer->animation_state->scale[0] * (f32) (sp64 - 0x14)) == 0)) {
            setAction(0x2E, gCurrentActorPointer, 0U);
        }
    }
    renderActor(gCurrentActorPointer, 0U);
}
#endif

/*
// TODO: Doable, good progress made
// Something sus going on with the big function call
// Something sus going on with gotos
// Something sus going on with missing logic in some if statements
void func_global_asm_8069F020(void) {
    u8 sp67;
    u16 sp64;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 var_f0;
    f32 var_f0_2;

    sp67 = gCurrentActorPointer->unkF0 == 0xBB ? 0x28 : 0x23;
    sp64 = gCurrentActorPointer->unkF0 == 0x6A ? 0x78 : 0x190;
    if (is_cutscene_active == 1) {
        deleteActor(gCurrentActorPointer);
    }
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->draw_distance = 1000;
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        func_global_asm_8068842C(gCurrentActorPointer, 0, 1);
        func_global_asm_80688370(gCurrentActorPointer, 0, 0.5f);
        func_global_asm_80688460(gCurrentActorPointer, 0, 1);
        gCurrentActorPointer->unkEE = 0x3C;
    }
    if (gCurrentActorPointer->unk168 != 0) {
        var_f0 = 1.0f;
        if (gCurrentActorPointer->unkEE < 0x1E) {
            var_f0 = gCurrentActorPointer->unkEE / 30.0;
        }
        func_global_asm_806595F0(1);
        if (gCurrentActorPointer->unk16A < 0) {
            // TODO: Hmm
        }
        if (gCurrentActorPointer->unk16B < 0) {
            // TODO: Hmm
        }
        // TODO: Missing args here
        createLight(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0, 0, 0, 300.0f, 0, 0, 0, gCurrentActorPointer->unk16C * var_f0);
        gCurrentActorPointer->animation_state->scale_x *= gCurrentActorPointer->unk160;
        gCurrentActorPointer->animation_state->scale_z *= gCurrentActorPointer->unk160;
    }
    switch (gCurrentActorPointer->control_state) {
        case 0:
            if (gCurrentActorPointer->unk168 == 0) {
                gCurrentActorPointer->animation_state->scale_x *= gCurrentActorPointer->unk160;
                gCurrentActorPointer->animation_state->scale_z *= gCurrentActorPointer->unk160;
            }
            if ((gCurrentActorPointer->animation_state->unk0->unk24 == 0.0f) || (gCurrentActorPointer->animation_state->unk0->unk4 > 5.0f)) {
                gCurrentActorPointer->control_state = 1;
                func_global_asm_80688460(gCurrentActorPointer, 0, 0);
            }
            break;
        case 1:
            if (gCurrentActorPointer->animation_state->unk0->unk24 == 0.0f) {
                if (func_global_asm_80688584(gCurrentActorPointer, 0)->unkC < 0xE) {
                    goto block_33;
                }
                goto block_34;
            }
    block_33:
            if (gCurrentActorPointer->animation_state->unk0->unk4 > 9.0f) {
    block_34:
                gCurrentActorPointer->control_state = 2;
                if ((gCurrentActorPointer->unk15F != 0) && (spawnActor(ACTOR_BOSS_SHOCKWAVE, gCurrentActorPointer->unkF0))) {
                    if (gCurrentActorPointer->animation_state->unk0->unk4 > 9.0f) {
                        func_global_asm_80613C48(gLastSpawnedActor, 0x4F9, 0.0f, 0.0f);
                        func_global_asm_80614D00(gLastSpawnedActor, gCurrentActorPointer->animation_state->unk48, 0);
                    }
                    moveAndScaleActorToAnother(gLastSpawnedActor, gCurrentActorPointer, gCurrentActorPointer->animation_state->scale_y);
                    gLastSpawnedActor->unkF0 = gCurrentActorPointer->unkF0;
                    gLastSpawnedActor->animation_state->scale_x = gCurrentActorPointer->animation_state->scale_x + D_global_asm_8075A4C8;
                    gLastSpawnedActor->animation_state->scale_z = gCurrentActorPointer->animation_state->scale_z + D_global_asm_8075A4C8;
                    gLastSpawnedActor->unk15F = gCurrentActorPointer->unk15F - 1;
                    gLastSpawnedActor->unk160 = gCurrentActorPointer->unk160;
                }
            }
            break;
        case 2:
            if (func_global_asm_80688540(gCurrentActorPointer, 0) == 0) {
                gCurrentActorPointer->control_state = 3;
                if (gCurrentActorPointer->unk168 != 0) {
                    gCurrentActorPointer->object_properties_bitfield &= ~4;
                } else {
                    deleteActor(gCurrentActorPointer);
                }
            }
            break;
        case 3:
            gCurrentActorPointer->unkEE -= 1;
            if (gCurrentActorPointer->unkEE == 0) {
                deleteActor(gCurrentActorPointer);
            }
            break;
    }
    if ((gCurrentActorPointer->unkF0 != 0x6A) && !(D_global_asm_807FBB68 & 2)) {
        if ((gCurrentActorPointer->object_properties_bitfield & 4) && (gCurrentActorPointer->object_properties_bitfield & 0x10)) {
            sp50 = gCurrentActorPointer->y_position;
            getBonePosition(gCurrentActorPointer, 1, &sp5C, &sp58, &sp54);
            sp58 += 50.0f;
            if (func_global_asm_80667110(sp5C, sp54, &sp58) != 0) {
                if (sp58 < sp50) {
                    var_f0_2 = sp50 - sp58;
                } else {
                    var_f0_2 = sp58 - sp50;
                }
                if ((var_f0_2 < 40.0f) || !(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
                    gCurrentActorPointer->y_position = sp58;
                }
            }
        }
    }
    if ((gCurrentActorPointer->unk168 == 0) || (gCurrentActorPointer->control_state != 3)) {
        if ((func_global_asm_8069EF50(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position - 20.0f, gCurrentActorPointer->z_position, sp67, gCurrentActorPointer->animation_state->scale_x * sp64) != 0)
         && (func_global_asm_8069EF50(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position - 20.0f, gCurrentActorPointer->z_position, sp67, gCurrentActorPointer->animation_state->scale_x * (sp64 - 0x14)) == 0)) {
            setAction(0x2E, gCurrentActorPointer, 0);
        }
    }
    renderActor(gCurrentActorPointer, 0);
}
*/

void func_global_asm_8069F904(Gfx *dl, Actor *arg1) {
    f32 temp_f0;

    temp_f0 = arg1->unkE0;
    gSPDisplayList(dl++, &D_1000118);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetRenderMode(dl++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    gSPMatrix(dl++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, arg1->y_rotation);
    displayImage(dl, (arg1->unk15F + 0x61), 0, 2, 0x28, 0x33, arg1->x_position, arg1->y_position, temp_f0, temp_f0, 0, 0.0f);
}

Gfx *func_global_asm_8069FA40(Gfx *dl, Actor *arg1) {
    f32 spFC;
    f32 spBC[4][4];
    f32 sp7C[4][4];
    Mtx *sp78;
    char sp68[0x10];
    s16 center;
    u8 style;
    u8 sp64;

    spFC = 0.3 * MAX(0.01, arg1->unkE0 - 2.0);
    sp64 = FALSE;
    gSPDisplayList(dl++, &D_1000118);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, arg1->y_rotation);
    dl = func_global_asm_8070068C(dl);
    sp78 = malloc(sizeof(Mtx));
    func_global_asm_8061134C(sp78);
    style = 1;
    switch (arg1->unk15F) {
        case 0:
            _sprintf(sp68, "ROUND");
            break;
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
            sp64 = TRUE;
            // TODO: WTF
            _sprintf(sp68, D_global_asm_80750338[arg1->unk15F << 0]);
            break;
        default:
            if (arg1->unk15F & 0x80) {
                spFC = 4.0 - spFC;
                style = 3;
                _sprintf(sp68, "%d", 0xA - (arg1->unk15F & 0x3F));
            } else if (arg1->unk15F & 0x40) {
                spFC = 4.0 - spFC;
                style = 3;
                _sprintf(sp68, "%d", 8 - (arg1->unk15F & 0x3F));
            } else {
                _sprintf(sp68, "%d", arg1->unk15F);
            }
            break;
    }
    center = getCenterOfString(style, sp68);
    if (sp64) {
        arg1->x_position = (320 - center) << 1;
    }
    guScaleF(spBC, spFC, spFC, 1);
    guTranslateF(sp7C, arg1->x_position + (2.0 * center), arg1->y_position * 4.0f, 0);
    guMtxCatF(spBC, sp7C, spBC);
    guMtxF2L(spBC, sp78);
    gSPMatrix(dl++, sp78, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    return printStyledText(dl, style, center * -2, 0, sp68, 0);
}

void func_global_asm_8069FDA0(void) {
    f32 temp_f12;
    s16 sp22;
    f64 temp_f2;
    s32 temp_v1;

    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unkEE = gCurrentActorPointer->unk160;
    }
    temp_f2 = (u32) D_global_asm_80744478 * 0.5;
    if (temp_f2 < gCurrentActorPointer->unk160) {
        gCurrentActorPointer->unk160 = gCurrentActorPointer->unk160 - temp_f2;
        temp_f12 = gCurrentActorPointer->unk160 / (f32) gCurrentActorPointer->unkEE;
        gCurrentActorPointer->unkE0 = (temp_f12 * -8.0) + 12.0;
        gCurrentActorPointer->y_rotation = 255.0f * temp_f12;
        if ((gCurrentActorPointer->unk15F >= 0x14) && (gCurrentActorPointer->unk15F < 0x1E)) {
            addActorToTextOverlayRenderArray(func_global_asm_8069F904, gCurrentActorPointer, 3);
        } else {
            addActorToTextOverlayRenderArray(func_global_asm_8069FA40, gCurrentActorPointer, 3);
        }
        if ((gCurrentActorPointer->unk15F == 0) && ((s16) gCurrentActorPointer->unk160 == 3)) {
            spawnActor(ACTOR_BOSS_KROOL_OVERLAY, 0);
            gLastSpawnedActor->unk160 = gCurrentActorPointer->unkEE;
            gLastSpawnedActor->unk15F = D_global_asm_80750AD4;
            gLastSpawnedActor->y_position = 80.0f;
            gLastSpawnedActor->x_position = 640.0f;
            playSound(D_global_asm_80750AD4 + 0x3F3, 0x7FFF, 63.0f, 1.0f, 0, 0);
            return;
        }
        if ((gCurrentActorPointer->unk15F >= 0x1E) && (gCurrentActorPointer->unk15F < 0x25) && ((s16) gCurrentActorPointer->unk160 == 5)) {
            spawnActor(ACTOR_BOSS_KROOL_OVERLAY, 0);
            gLastSpawnedActor->unk160 = gCurrentActorPointer->unkEE;
            if (gCurrentActorPointer->unk15F == 0x23) {
                gLastSpawnedActor->unk15F = 0x24;
            } else if (gCurrentActorPointer->unk15F == 0x24) {
                gLastSpawnedActor->unk15F = 0x25;
            } else {
                gLastSpawnedActor->unk15F = 0x26;
            }
            gLastSpawnedActor->y_position = 80.0f;
            gLastSpawnedActor->x_position = 500.0f;
        }
    } else {
        temp_v1 = gCurrentActorPointer->unk15F & 0x3F;
        if ((gCurrentActorPointer->unk15F & 0xC0) && (temp_v1 != 0)) {
            sp22 = 0x3FC - temp_v1;
            temp_v1 = 0x3F;
            spawnActor(ACTOR_BOSS_KROOL_OVERLAY, 0);
            gLastSpawnedActor->unk160 = gCurrentActorPointer->unkEE;
            gLastSpawnedActor->unk15F = ((gCurrentActorPointer->unk15F & 0xC0) + (gCurrentActorPointer->unk15F & temp_v1)) - 1;
            if (gCurrentActorPointer->unk15F & 0x80) {
                sp22 += 2;
            }
            playSound(sp22, 0x7FFF, 63.0f, 1.0f, 0, 0);
            gLastSpawnedActor->y_position = 80.0f;
            gLastSpawnedActor->x_position = 600.0f;
        }
        deleteActor(gCurrentActorPointer);
    }
}

// TODO: Add to aaD union
typedef struct {
    s32 unk0;
    s32 unk4;
} AAD_global_asm_806A018C;

void func_global_asm_806A018C(void) {
    AAD_global_asm_806A018C *temp_s1;

    temp_s1 = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unkB8 = gCurrentActorPointer->unk124->unk0;
        gCurrentActorPointer->unkEE = gCurrentActorPointer->unk124->unk4;
        gCurrentActorPointer->y_velocity = gCurrentActorPointer->unk124->unk8;
        gCurrentActorPointer->noclip_byte = 1;
        temp_s1->unk0 = (rand() >> 0xF) % 70;
        temp_s1->unk4 = (rand() >> 0xF) % 200;
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 0);
    gCurrentActorPointer->y_velocity += D_global_asm_80750394;
    gCurrentActorPointer->z_rotation += temp_s1->unk4;
    gCurrentActorPointer->x_rotation += temp_s1->unk0;
    if ((gCurrentActorPointer->unkFC != 0) || ((gCurrentActorPointer->unk6A & 1) && !(gCurrentActorPointer->unk6C & 1))) {
        deleteActor(gCurrentActorPointer);
    }
    renderActor(gCurrentActorPointer, 0);
}

void func_global_asm_806A02F0(void) {
    func_global_asm_806A018C();
}

void func_global_asm_806A0310(void) {
    func_global_asm_806A018C();
}

// Stalactite
void func_global_asm_806A0330(void) {
    s32 pad[8];
    s32 i;
    f32 x, y, z;

    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->noclip_byte = 0x1C;
        gCurrentActorPointer->y_velocity = 0.0f;
        gCurrentActorPointer->draw_distance = 2000;
        gCurrentActorPointer->floor = 99999.0f;
        func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    }
    if (func_global_asm_8061CB50() != 0) {
        gCurrentActorPointer->unk132 = 2;
    } else {
        gCurrentActorPointer->unk132 = 1;
    }
    func_global_asm_8067ACB4(gCurrentActorPointer);
    func_global_asm_806651FC(gCurrentActorPointer);
    func_global_asm_80665564(gCurrentActorPointer, 0.0f);
    gCurrentActorPointer->y_velocity += D_global_asm_80750398;
    if (99999.0f != gCurrentActorPointer->floor) {
        func_global_asm_8065D244(1);
        func_global_asm_8065D254(gCurrentActorPointer, 0x3C8, 0x40, 0x40, 0x18, 0x18, 1, 0x96, 0xB4, 0, 1.0f);
    } else {
        deleteActor(gCurrentActorPointer);
    }
    if ((D_global_asm_807FBD70 == 4) || (gCurrentActorPointer->unkFC != 0) || ((gCurrentActorPointer->unk6A & 1) && !(gCurrentActorPointer->unk6C & 1))) {
        func_global_asm_8061F0B0(D_global_asm_807F5D10, 0xF, 0xF);
        playSoundAtActorPosition(gCurrentActorPointer, 0x162, 0xE1, 0x3C, 1);
        for (i = 1; i < 7; i++) {
            getBonePosition(gCurrentActorPointer, i, &x, &y, &z);
            func_global_asm_8071496C(i);
            func_global_asm_807149B8(1);
            func_global_asm_8071498C(func_global_asm_8071BB14);
            changeActorColor(0xFF, 0xFF, 0xFF, 0x96);
            drawSpriteAtPosition(&D_global_asm_80720BE8, 1.5f, x, y, z);
        }
        deleteActor(gCurrentActorPointer);
    }
    renderActor(gCurrentActorPointer, 0);
}

void func_global_asm_806A05D4(void) {
    renderActor(gCurrentActorPointer, 0);
}

typedef struct {
    s8 unk0[0x200 - 0x0];
    s16 unk200;
} AAD_global_asm_806A05FC;

// Trap Bubble
void func_global_asm_806A05FC(void) {
    ActorAnimationState *temp_v0;
    f64 temp_f0;
    s32 var_v0_2;
    s32 var_v0_3;
    AAD_global_asm_806A05FC *temp_a3;

    temp_a3 = gCurrentActorPointer->unk11C->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
        gCurrentActorPointer->shadow_opacity = 0xFF;
        gCurrentActorPointer->object_properties_bitfield |= 0x800000;
        gCurrentActorPointer->unk16A = 0xFF;
        gCurrentActorPointer->unk16B = 0xFF;
        gCurrentActorPointer->unk16C = 0xFF;
        gCurrentActorPointer->unk160 = gCurrentActorPointer->unk11C->unk15E * 0.1 * 0.15;
    }
    gCurrentActorPointer->x_position = gCurrentActorPointer->unk11C->x_position;
    gCurrentActorPointer->y_position = gCurrentActorPointer->unk11C->y_position;
    gCurrentActorPointer->z_position = gCurrentActorPointer->unk11C->z_position;
    if (gCurrentActorPointer->shadow_opacity & 8) {
        temp_v0 = gCurrentActorPointer->animation_state;
        temp_v0->scale_x = (((gCurrentActorPointer->unk160 * 0.8) - temp_v0->scale_x) * 0.3) + temp_v0->scale_x;
    } else {
        temp_v0 = gCurrentActorPointer->animation_state;
        temp_v0->scale_x = (((gCurrentActorPointer->unk160 * 1.2) - temp_v0->scale_x) * 0.3) + temp_v0->scale_x;
    }
    gCurrentActorPointer->animation_state->scale_z = gCurrentActorPointer->animation_state->scale_x;
    if (temp_a3->unk200 > 0) {
        var_v0_2 = temp_a3->unk200;
    } else {
        var_v0_2 = 0;
    }
    if (var_v0_2 < 0xFF) {
        if (temp_a3->unk200 > 0) {
            var_v0_3 = temp_a3->unk200;
        } else {
            var_v0_3 = 0;
        }
        gCurrentActorPointer->shadow_opacity = var_v0_3;
    } else {
        gCurrentActorPointer->shadow_opacity = 0xFF;
    }
    if ((gCurrentActorPointer->shadow_opacity == 0) || (gCurrentActorPointer->unk11C->control_state != 0x7C)) {
        deleteActor(gCurrentActorPointer);
        return;
    }
    renderActor(gCurrentActorPointer, 0);
}

void func_global_asm_806A081C(Actor *arg0) {
    spawnActor(ACTOR_KONG_REFLECTION, func_global_asm_80613448(arg0));
    gLastSpawnedActor->unk11C = arg0;
    arg0->unk6A |=  0x800;
}

typedef struct KongReflectionAAD {
    Actor* parent;
    s32 parent_spawn_index;
    enum actors_e parent_actor_type;
    s16 unkC;
    u8 unkE;
    u8 unkF;
} KongReflectionAAD;

// Kong reflection
void func_global_asm_806A0864(void) {
    Mtx sp108;
    f32 spC8[4][4];
    f32 sp88[4][4];
    f32 sp48[4][4];
    s32 i;
    Mtx *var_s1;
    KongReflectionAAD *aad;

    aad = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->object_properties_bitfield |= 0x08100000;
        gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
        func_global_asm_806131D4(gCurrentActorPointer,
            func_global_asm_80613448(gCurrentActorPointer)
        );
        aad->parent_spawn_index = gCurrentActorPointer->unk11C->unk54;
        aad->parent = gCurrentActorPointer->unk11C;
        aad->parent_actor_type = gCurrentActorPointer->unk11C->unk58;
    }
    if (
        (!func_global_asm_8067AF44(aad->parent)) ||
        (aad->parent_spawn_index != gCurrentActorPointer->unk11C->unk54)
    ) {
        deleteActor(gCurrentActorPointer);
        return;
    }
    if (
        (!func_global_asm_80665AAC(aad->parent)) ||
        (aad->parent_actor_type != gCurrentActorPointer->unk11C->unk58) ||
        (!func_global_asm_8067AE0C(aad->parent)) ||
        !(aad->parent->unk68 & 0x40)
    ) {
        deleteActor(gCurrentActorPointer);
        aad->parent->unk6A &= ~0x800;
        return;
    }
    gCurrentActorPointer->shadow_opacity = 0xFF;
    gCurrentActorPointer->unk146_s16 = aad->parent->unk146_s16;
    gCurrentActorPointer->x_position = aad->parent->x_position;
    gCurrentActorPointer->y_position = aad->parent->y_position;
    gCurrentActorPointer->unkA8 = aad->parent->unkA8;
    gCurrentActorPointer->z_position = aad->parent->z_position;
    gCurrentActorPointer->object_properties_bitfield |= 0x200;
    gCurrentActorPointer->unk8 = gCurrentActorPointer->animation_state->bone_arrays[D_global_asm_807444FC];
    memcpy(gCurrentActorPointer->unk8, gCurrentActorPointer->unk11C->unk8, gCurrentActorPointer->unk0->unk20 * sizeof(Mtx));
    guMtxIdentF(spC8);
    spC8[1][1] = -1.0f;
    guTranslateF(sp48, -gCurrentActorPointer->x_position, -gCurrentActorPointer->unkA8, -gCurrentActorPointer->z_position);
    guMtxCatF(sp48, spC8, spC8);
    guMtxF2L(spC8, &sp108);
    guTranslateF(sp48, gCurrentActorPointer->x_position, gCurrentActorPointer->unkA8, gCurrentActorPointer->z_position);
    var_s1 = gCurrentActorPointer->unk8;
    for (i = 0; i < gCurrentActorPointer->unk0->unk20; i++) {
        guMtxL2F(sp88, var_s1);
        guMtxCatF(sp88, spC8, sp88);
        guMtxCatF(sp88, sp48, sp88);
        guMtxF2L(sp88, var_s1);
        var_s1++;
    }
}

void func_global_asm_806A0B74(void) {
    Mtx sp128;
    f32 spE8[4][4];
    f32 spA8[4][4];
    f32 sp68[4][4];
    Actor *parent;
    s32 i;
    Mtx *var_s1;
    f32 x, y, z;
    KongReflectionAAD *aad;

    aad = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->object_properties_bitfield |= 0x08100000;
        gCurrentActorPointer->object_properties_bitfield &= ~0x8000;
        func_global_asm_806131D4(gCurrentActorPointer,
            func_global_asm_80613448(gCurrentActorPointer)
        );
        aad->parent_spawn_index = gCurrentActorPointer->unk11C->unk54;
        aad->parent = gCurrentActorPointer->unk11C;
        aad->parent_actor_type = gCurrentActorPointer->unk11C->unk58;
    }
    if ((func_global_asm_8067AF44(aad->parent) == 0) || (aad->parent_spawn_index != gCurrentActorPointer->unk11C->unk54)) {
        deleteActor(gCurrentActorPointer);
        func_global_asm_80663BE8(gCurrentActorPointer);
        return;
    }
    if ((aad->parent_actor_type != gCurrentActorPointer->unk11C->unk58) || (func_global_asm_8067AE0C(aad->parent) == 0) || !(aad->parent->unk68 & 0x80)) {
        deleteActor(gCurrentActorPointer);
        func_global_asm_80663BE8(gCurrentActorPointer);
        aad->parent->unk156--;
        return;
    }
    gCurrentActorPointer->shadow_opacity = aad->unkF;
    gCurrentActorPointer->unk146_s16 = gCurrentActorPointer->unk11C->unk146_s16;
    gCurrentActorPointer->x_position = gCurrentActorPointer->unk11C->x_position;
    gCurrentActorPointer->y_position = gCurrentActorPointer->unk11C->y_position;
    gCurrentActorPointer->unkA8 = gCurrentActorPointer->unk11C->unkA8;
    gCurrentActorPointer->z_position = gCurrentActorPointer->unk11C->z_position;
    gCurrentActorPointer->object_properties_bitfield |= 0x200;
    gCurrentActorPointer->unk8 = gCurrentActorPointer->animation_state->bone_arrays[D_global_asm_807444FC];
    memcpy(gCurrentActorPointer->unk8, gCurrentActorPointer->unk11C->unk8, gCurrentActorPointer->unk0->unk20 * sizeof(Mtx));
    guMtxIdentF(spE8);
    if (aad->unkE & 1) {
        spE8[0][0] = -1.0f;
        guTranslateF(sp68, -aad->unkC, 0.0f, 0.0f);
        guMtxCatF(sp68, spE8, spE8);
        guMtxF2L(spE8, &sp128);
        guTranslateF(sp68, aad->unkC, 0.0f, 0.0f);
    } else {
        spE8[2][2] = -1.0f;
        guTranslateF(sp68, 0.0f, 0.0f, (f32) -aad->unkC);
        guMtxCatF(sp68, spE8, spE8);
        guMtxF2L(spE8, &sp128);
        guTranslateF(sp68, 0.0f, 0.0f, (f32) aad->unkC);
    }
    i = 0;
    var_s1 = gCurrentActorPointer->unk8;
    for (i = 0; i < gCurrentActorPointer->unk0->unk20; i++) {
        guMtxL2F(spA8, var_s1);
        guMtxCatF(spA8, spE8, spA8);
        guMtxCatF(spA8, sp68, spA8);
        guMtxF2L(spA8, var_s1);
        var_s1++;
    }
    guMtxXFMF(spE8, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, &x, &y, &z);
    guMtxXFMF(sp68, x, y, z, &gCurrentActorPointer->x_position, &gCurrentActorPointer->y_position, &gCurrentActorPointer->z_position);
}

void func_global_asm_806A0F78(Actor *arg0, u8 arg1, u8 arg2) {
    func_global_asm_8068842C(arg0, 0, 1);
    func_global_asm_80688460(arg0, 0, 1);
    func_global_asm_806883F4(arg0, 0, arg1, 0.0f);
    func_global_asm_8068842C(arg0, 1, 1);
    func_global_asm_80688460(arg0, 1, 1);
    func_global_asm_806883F4(arg0, 1, arg2, 0.0f);
}

void func_global_asm_806A1008(u8 arg0, u8 arg1) {
    Actor *temp_a0;
    s16 i;

    for (i = 0; i < D_global_asm_807FBB34; i++) {
        temp_a0 = D_global_asm_807FB930[i].unk0;
        if (temp_a0->unk58 == ACTOR_ROPE && (temp_a0->unk15F / 3) == arg0) {
            temp_a0->control_state = arg1;
            temp_a0->control_state_progress = 0;
        }
    }
}

void func_global_asm_806A10BC(s32 *arg0) {
    AnimationStateUnk24 *dst = gCurrentActorPointer->animation_state->unk24;
    s16 i;

    for (i = 0; i < 7; i++) {
        (dst++)->unkC = (f32) ((f64) (((f32 *) (*arg0)) + (i * 0x34))[gCurrentActorPointer->unk168]);
    }
}

typedef struct {
    void* unk0;
} AAD_806A112C;

typedef struct {
    void* unk0;
} AAD_806A112C_2;

void func_global_asm_806A112C(void) {
    u8 pad[8];
    f32 temp_f20;
    f32 scale;
    s16 i;
    void *new_var;
    u8 j;
    AAD_806A112C *aaD;
    AAD_806A112C_2 *temp;

    aaD = gCurrentActorPointer->additional_actor_data;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->object_properties_bitfield |= 0x400;
        func_global_asm_80724D28(0, 7);
        for (i = 0; i < 7; i++) {
            gCurrentActorPointer->animation_state->unk24[i].unk0 = i;
            gCurrentActorPointer->animation_state->unk24[i].unk1 = 0xFF;
        }

        if (gCurrentActorPointer->unk15F == 0) {
            scale = gCurrentActorPointer->animation_state->scale_y / 0.15;
            aaD->unk0 = getPointerTableFile(TABLE_19_UNKNOWN, 6, 1, 1);
            j = 0;
            func_global_asm_806A0F78(gCurrentActorPointer, D_global_asm_807503D4[j++], D_global_asm_807503E0[j]);
            temp_f20 = 75.0f * scale;
            for (i = 1; i < 0xC; i++) {
                spawnActor(ACTOR_ROPE, 0xE1);
                temp = gLastSpawnedActor->additional_actor_data;
                temp->unk0 = aaD->unk0;
                gLastSpawnedActor->unk15F = i;
                gLastSpawnedActor->y_rotation = gCurrentActorPointer->y_rotation + (((i / 3) << 3) << 7);
                gLastSpawnedActor->x_position = gCurrentActorPointer->x_position - (func_global_asm_80612794(gLastSpawnedActor->y_rotation) * temp_f20);
                gLastSpawnedActor->y_position = gCurrentActorPointer->y_position + (((i % 3) & 0xFF) * 0x11);
                gLastSpawnedActor->z_position = gCurrentActorPointer->z_position - (func_global_asm_80612790(gLastSpawnedActor->y_rotation) * temp_f20);
                func_global_asm_807248B0(gLastSpawnedActor, gCurrentActorPointer->animation_state->scale_y);
                func_global_asm_806A0F78(gLastSpawnedActor, D_global_asm_807503D4[j++], D_global_asm_807503E0[j]);
            }

            gCurrentActorPointer->x_position -= temp_f20 * func_global_asm_80612794(gCurrentActorPointer->y_rotation);
            gCurrentActorPointer->z_position -= temp_f20 * func_global_asm_80612790(gCurrentActorPointer->y_rotation);
        }
    }
    switch (gCurrentActorPointer->control_state) {
        case 1:
            gCurrentActorPointer->unk168++;
            if (gCurrentActorPointer->unk168 == 7) {
                gCurrentActorPointer->control_state++;
                gCurrentActorPointer->unk168 = 0;
            }
            break;
        case 2:
            func_global_asm_806A10BC(aaD);
            gCurrentActorPointer->unk168++;
            if (gCurrentActorPointer->unk168 == 0xB) {
                gCurrentActorPointer->control_state++;
            }
            break;
        case 3:
            func_global_asm_806A10BC(aaD);
            gCurrentActorPointer->unk168++;
            if (gCurrentActorPointer->unk168 >= 0x34) {
                gCurrentActorPointer->unk168 = RandClamp(1000) % 3;
                gCurrentActorPointer->control_state = 0;
            }
            break;
        case 10:
            gCurrentActorPointer->unk168 = 0xB;
            func_global_asm_806A10BC(aaD);
            break;
    }

    renderActor(gCurrentActorPointer, 0);
}
