#include "common.h"

Mtx *func_global_asm_8063367C(s32, u8, s32);
s32 func_global_asm_80671D64(Actor*, s32);
void func_global_asm_8072F230(Actor*, u8, u8);
f32 func_global_asm_80627A00(f64, f32, f32, f32, f32);

void func_global_asm_8072ED90(void) {
    D_global_asm_807FDCC0 = NULL;
}

void func_global_asm_8072ED9C(Actor *arg0, u8 arg1, u8 arg2) {
    s32 found;
    Struct807FDCC0 *current;

    current = D_global_asm_807FDCC0;
    found = FALSE;
    while (current != NULL && !found) {
        if (arg0 == current->unk0 && current->unk5 == arg1) {
            found = TRUE;
        } else {
            current = current->next;
        }
    }
    if (found) {
        current->unk31 = arg2;
    }
}

void func_global_asm_8072EE0C(Actor *arg0, u8 arg1, u8 arg2) {
    s32 found;
    Struct807FDCC0 *current;

    current = D_global_asm_807FDCC0;
    found = FALSE;
    while (current != NULL && !found) {
        if (arg0 == current->unk0 && current->unk5 == arg1) {
            found = TRUE;
        } else {
            current = current->next;
        }
    }
    if (found) {
        current->unk18 = arg2;
    }
}

void func_global_asm_8072EE7C(Actor *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 argA, u8 argB, f32 argC, f32 argD, u8 argE) {
    Struct807FDCC0 **var_t0;
    Struct807FDCC0 *current;
    Struct807FDCC0 *sp18;

    var_t0 = &D_global_asm_807FDCC0;
    current = D_global_asm_807FDCC0;
    while (current != NULL) {
        var_t0 = &current->next;
        current = current->next;
    }
    current = malloc(sizeof(Struct807FDCC0));
    *var_t0 = current;
    current->unk0 = arg0;
    current->unk4 = arg1;
    current->unk5 = arg2;
    current->unk6 = arg3;
    current->unk7 = arg4;
    current->unk8 = arg5;
    current->unkC = arg6;
    current->unk14 = arg7;
    current->unk1C = arg8;
    current->unk20 = arg9;
    current->unk24 = argA;
    current->unk18 = argB;
    current->unk28 = argC;
    current->unk2C = argD;
    current->unk30 = argE;
    current->unk31 = 1;
    current->next = NULL;
    current->unk34 = malloc(arg4 * sizeof(Struct807FDCC0_unk34));
}

void func_global_asm_8072EF7C(Actor *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, f32 arg5, f32 arg6, f32 arg7, u8 arg8, s16 arg9, s16 argA, s16 argB, s16 argC) {
    Struct807FDCC0 *current;
    s32 found;

    current = D_global_asm_807FDCC0;
    found = FALSE;
    while (current != NULL && !found) {
        if (arg0 == current->unk0 && current->unk5 == arg1) {
            found = TRUE;
        } else {
            current = current->next;
        }
    }
    if (found) {
        current->unk34[arg2].unk0 = arg3;
        current->unk34[arg2].unk1 = arg4;
        current->unk34[arg2].unk4 = arg5;
        current->unk34[arg2].unk8 = arg6;
        current->unk34[arg2].unkC = arg7;
        current->unk34[arg2].unk18 = arg8;
        current->unk34[arg2].unk10 = arg9;
        current->unk34[arg2].unk14 = argA;
        current->unk34[arg2].unk12 = argB;
        current->unk34[arg2].unk16 = argC;
    }
}

void func_global_asm_8072F09C(Actor *arg0) {
    Struct807FDCC0 **var_s2;
    Struct807FDCC0 *next;
    Struct807FDCC0 *current;

    var_s2 = &D_global_asm_807FDCC0;
    current = D_global_asm_807FDCC0;
    while (current != NULL) {
        if (arg0 == current->unk0) {
            *var_s2 = current->next;
            next = current->next;
            free(current);
            current = next;
        } else {
            var_s2 = &current->next;
            current = current->next;
        }
    }
}

void func_global_asm_8072F120(void) {
    u8 i;
    s32 var_v1;

    for (i = 0; i < cc_number_of_players; i++) {
        if (character_change_array[i].does_player_exist) {
            var_v1 = isFlagSet(PERMFLAG_ITEM_MOVE_VINES, FLAG_TYPE_PERMANENT)
                || (D_global_asm_807FBB64 & 0x10000000)
                || (cc_number_of_players > 1)
                || gameIsInDKTVMode();
            func_global_asm_8072F230(character_change_array[i].playerPointer, i, var_v1);
        }
    }
}

void func_global_asm_8072FCC4(Struct807FDCC0 *arg0, u8 arg1, f32 arg2, f32 *arg3);
u8 func_global_asm_8072F59C(Actor *arg0, Struct807FDCC0 *arg1, f32 *arg2, s8 *arg3);

void func_global_asm_8072F230(Actor *arg0, u8 arg1, u8 arg2) {
    s32 pad;
    f32 sp90; // sp90
    f32 sp8C; // sp8C
    f32 sp88; // sp88
    f32 dx;
    f32 dy;
    f32 sp7C; // sp7C
    f32 dz;
    f32 least;
    u8 sp73;
    u8 sp72;
    f32 sp6C; // sp6C
    Struct807FDCC0 *current;
    PlayerAdditionalActorData *PaaD; // sp64
    Struct807FDCC0 *found;
    u8 temp_s1;
    u8 var_s4;

    PaaD = arg0->additional_actor_data;
    current = D_global_asm_807FDCC0;
    least = 9999.0f;
    found = NULL;
    var_s4 = arg0->unk58 == ACTOR_CHUNKY && character_change_array[PaaD->unk1A4].unk2C0 == 2;
    while (current) {
        temp_s1 = func_global_asm_8072F4A8(current->unk0, current->unk4, &sp90, &sp8C, &sp88);
        dx = (arg0->x_position - sp90);
        dy = (arg0->y_position - sp8C);
        dz = (arg0->z_position - sp88);
        if (sqrtf(SQ(dx) + SQ(dy) + SQ(dz)) < current->unk1C) {
            if (current->unk31 && ((current->unk6 == 1) || (arg2 && current->unk0->object_properties_bitfield & 0x04000000))) {
                if (!temp_s1 || !var_s4) {
                    if (func_global_asm_8072F59C(arg0, current, &sp7C, &sp72)) {
                        if (sp7C < least) {
                            least = sp7C;
                            found = current;
                            sp73 = sp72;
                        }
                    }
                }
            }
        }
        current = current->next;
    }
    if (found != NULL) {
        func_global_asm_8072FCC4(found, sp73, func_global_asm_8072FA14(arg0, PaaD, found, sp73), &sp6C);
        PaaD->unk138 = sp6C;
        PaaD->unk130 = found->unk0;
        PaaD->unk134 = found->unk5;
        PaaD->unk19C = 0;
        PaaD->unk19E = 0xFFF;
        arg0->unkB8 = 0.0f;
        switch (found->unk6) {
            case 0:
                setAction(0xC, NULL, arg1);
                break;
            case 1:
                setAction(0xB, NULL, arg1);
                break;
        }
    }
}

u8 func_global_asm_8072F4A8(Actor *arg0, u8 arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    s16 propIndex;
    u8 phi_t0;

    phi_t0 = FALSE;
    switch (arg1) {
        case 0:
            *arg2 = arg0->x_position;
            *arg3 = arg0->y_position;
            *arg4 = arg0->z_position;
            break;
        case 1:
        case 2:
            propIndex = func_global_asm_80659470(arg0);
            *arg2 = D_global_asm_807F6000[propIndex].x_position;
            *arg3 = D_global_asm_807F6000[propIndex].y_position;
            *arg4 = D_global_asm_807F6000[propIndex].z_position;
            if (D_global_asm_807F6000[propIndex].unk24->unk0 & 1) {
                phi_t0 = TRUE;
            }
            break;
    }
    return phi_t0;
}

extern s16 D_global_asm_80753B74[];

u8 func_global_asm_8072F59C(Actor *arg0, Struct807FDCC0 *arg1, f32 *arg2, s8 *arg3) {
    f32 least;
    f32 z2, y2, x2;
    f32 z1, y1, x1;
    f32 rangeSq;
    u8 found;
    s32 i;
    u8 boneIndex1;
    u8 boneIndex2;
    f32 cx, cy, cz;

    found = FALSE;
    least = 999999.0f;
    if ((arg0->control_state == 0x5A) || (arg0->control_state == 0x58)) {
        rangeSq = arg1->unk24 * arg1->unk24;
    } else {
        rangeSq = arg1->unk20 * arg1->unk20;
    }
    if (arg1->unk6 == 1) {
        rangeSq += D_global_asm_80753B74[D_global_asm_807FD584];
    }
    for (i = 0; i < arg1->unk7; i++) {
        if ((u8) arg1->unk34[i].unk18 == 0) {
            boneIndex1 = arg1->unk34[i].unk0;
            boneIndex2 = arg1->unk34[i].unk1;
            switch (arg1->unk4) {
                case 0:
                    getBonePosition(arg1->unk0, boneIndex1, &x1, &y1, &z1);
                    getBonePosition(arg1->unk0, boneIndex2, &x2, &y2, &z2);
                    break;
                case 1:
                case 2:
                    func_global_asm_806335B0(arg1->unk0, 1, boneIndex1, &x1, &y1, &z1);
                    func_global_asm_806335B0(arg1->unk0, 1, boneIndex2, &x2, &y2, &z2);
                    break;
            }
            func_global_asm_8061F2B8(arg0->x_position, arg0->y_position, arg0->z_position, x1, y1, z1, x2, y2, z2, &cx, &cy, &cz);
            *arg2 = SQ(arg0->x_position - cx) + SQ(arg0->y_position - cy) + SQ(arg0->z_position - cz);
            if ((*arg2 < rangeSq) && (*arg2 < least)) {
                if (func_global_asm_806CC14C((func_global_asm_80611BB4(cx - arg0->x_position, cz - arg0->z_position) * 4096.0) / TWO_PI, arg0->y_rotation) < 0x2BC) {
                    if (func_global_asm_8072F8D4(arg1, i, arg0->y_rotation)) {
                        least = *arg2;
                        found = TRUE;
                        *arg3 = i;
                    }
                }
            }
        }
    }
    *arg2 = sqrtf(least);
    return found;
}

s32 func_global_asm_8072F8D4(Struct807FDCC0 *arg0, s32 arg1, s16 arg2) {
    s16 propIndex;
    s32 angle;

    if (!arg0->unk4) {
        return TRUE;
    }
    propIndex = func_global_asm_80659470(arg0->unk0);
    switch (D_global_asm_807F6000[propIndex].object_type) {
        case 0xC9: // Ladder
        case 0xCA: // Ladder
        case 0x1CB: // Ladder (Fungi)
        case 0x1F7: // Ladder (Fungi)
        case 0x1F8: // Ladder (Fungi)
            break;
        default:
            return TRUE;
    }
    angle = D_global_asm_807F6000[propIndex].y_rotation * 4096.0f / 360.0f;
    if (func_global_asm_806725E4((arg0->unk34[arg1].unk10 + angle) & 0xFFF, (arg0->unk34[arg1].unk14 + angle) & 0xFFF, arg2, 0)) {
        return TRUE;
    }
    return FALSE;
}

f32 func_global_asm_8072FA14(Actor *arg0, PlayerAdditionalActorData *arg1, Struct807FDCC0 *arg2, u8 arg3) {
    u8 boneIndex1;
    u8 boneIndex2;
    f32 z2, y2, x2;
    f32 z1, y1, x1;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 var_f2;
    f32 x3, y3, z3;

    boneIndex1 = arg2->unk34[arg3].unk0;
    boneIndex2 = arg2->unk34[arg3].unk1;
    switch (arg2->unk4) {
        case 0:
            getBonePosition(arg2->unk0, boneIndex1, &x1, &y1, &z1);
            getBonePosition(arg2->unk0, boneIndex2, &x2, &y2, &z2);
            break;
        case 1:
        case 2:
            func_global_asm_806335B0(arg2->unk0, 1, boneIndex1, &x1, &y1, &z1);
            func_global_asm_806335B0(arg2->unk0, 1, boneIndex2, &x2, &y2, &z2);
            break;
    }
    getBonePosition(arg0, 1, &x3, &y3, &z3);
    func_global_asm_8061F2B8(x3, y3, z3, x1, y1, z1, x2, y2, z2, &sp68, &sp64, &sp60);
    var_f2 = (sp64 - y1) / (y2 - y1);
    if (arg2->unk18 == 2 || arg2->unk18 == 3) {
        if (arg3 == 0) {
            if (var_f2 < 0.05) {
                var_f2 = 0.05f;
            }
        }
    }
    if (arg2->unk18 == 1 || arg2->unk18 == 3) {
        if ((arg3 + 1) == arg2->unk7) {
            if (0.95 < var_f2) {
                var_f2 = 0.95f;
            }
        }
    }
    arg1->unk13C = arg0->x_position;
    arg1->unk140 = arg0->y_position;
    arg1->unk144 = arg0->z_position;
    arg1->unk148 = 0.0f;
    memcpy(&arg1->unk15C, &arg0->unkC, 0x40);
    arg0->y_rotation = ((func_global_asm_80665E48(sp68, sp60, arg0->x_position, arg0->z_position) * 57.29577637f) / 360.0) * 4095.0;
    return var_f2;
}

void func_global_asm_8072FCC4(Struct807FDCC0 *arg0, u8 arg1, f32 arg2, f32 *arg3) {
    s32 i;

    *arg3 = 0.0f;
    for (i = 0; i < arg1; i++) {
        *arg3 = *arg3 + arg0->unk34[i].unk4;
    }
    *arg3 = *arg3 + (arg0->unk34[arg1].unk4 * arg2);
}

// TODO: Any cleanup possible? This is an odd one...
void func_global_asm_8072FDD4(Struct807FDCC0 *arg0, f32 arg1, s8 *arg2, f32 *arg3) {
    f32 var_f0;
    u8 i;

    var_f0 = arg1;
    i = 0;
    while (TRUE) {
        arg1 = var_f0;
        var_f0 -= arg0->unk34[i].unk4;
        i++;
        if (!(var_f0 > 0.0) || i >= arg0->unk7) {
            i--;
            break;
        }
    }
    *arg2 = i;
    *arg3 = arg1 / arg0->unk34[i].unk4;
}

void func_global_asm_8072FE60(f32 arg0) {
    s32 found;
    Struct807FDCC0 *current;
    f32 frames;

    current = D_global_asm_807FDCC0;
    found = FALSE;
    while ((current != NULL) && !found) {
        if ((current->unk0 == extra_player_info_pointer->unk130) && (current->unk5 == extra_player_info_pointer->unk134)) {
            found = TRUE;
        } else {
            current = current->next;
        }
    }
    if (!found || !current->unk31) {
        gCurrentPlayer->unk6A &= ~0x40;
        return;
    }
    extra_player_info_pointer->unk124 = current->unk28;
    extra_player_info_pointer->unk128 = current->unk2C;
    extra_player_info_pointer->unk12C = current->unk30;
    frames = D_global_asm_80744478 * 0.5;
    extra_player_info_pointer->unk138 = extra_player_info_pointer->unk138 + (current->unk14 * frames * arg0);
    gCurrentPlayer->unk6A &= ~0x80;
    if (current->unkC < extra_player_info_pointer->unk138) {
        if ((current->unk18 == 1) || (current->unk18 == 3)) {
            gCurrentPlayer->unkEE = gCurrentPlayer->y_rotation;
            setAction(0xD, NULL, extra_player_info_pointer->unk1A4);
        }
        extra_player_info_pointer->unk138 = current->unkC;
    }
    if (extra_player_info_pointer->unk138 < current->unk8) {
        if ((current->unk18 == 2) || (current->unk18 == 3)) {
            gCurrentPlayer->unkEE = gCurrentPlayer->y_rotation;
            func_global_asm_806CFF9C(gCurrentPlayer);
        }
        extra_player_info_pointer->unk138 = current->unk8;
    }
    if ((current->unkC <= extra_player_info_pointer->unk138) || (extra_player_info_pointer->unk138 <= current->unk8)) {
        gCurrentPlayer->unk6A |= 0x80;
    }
}

void func_global_asm_80730E18(Mtx *, Mtx *, f32, Mtx *);
extern void func_global_asm_80730408(Actor *, PlayerAdditionalActorData *, Struct807FDCC0 *, u8, f32);

typedef struct {
    Actor *unk0;
} Struct807300BC;

void func_global_asm_807300BC(Struct807300BC *arg0) {
    Actor *actor;
    PlayerAdditionalActorData *PaaD;
    u8 seg;
    f32 frac;
    Struct807FDCC0 *current;
    Mtx *mtx1;
    Mtx *mtx2;
    s32 found;
    Mtx blend;
    f32 spA0[4][4];
    f32 sp60[4][4];
    f32 dx;
    f32 dz;
    s16 angle;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    s32 boneIndex;
    f32 dy;
    u8 bone1;
    u8 bone2;

    actor = arg0->unk0;
    PaaD = actor->additional_actor_data;
    current = D_global_asm_807FDCC0;
    found = FALSE;
    while ((current != NULL) && !found) {
        if ((current->unk0 == PaaD->unk130) && (current->unk5 == PaaD->unk134)) {
            found = TRUE;
        } else {
            current = current->next;
        }
    }
    if (!found || (actor->unk64 & 0x2000)) {
        actor->unk6A &= ~0x40;
        return;
    }
    func_global_asm_8072FDD4(current, PaaD->unk138, &seg, &frac);
    bone1 = current->unk34[seg].unk0;
    bone2 = current->unk34[seg].unk1;
    switch (current->unk6) {
        case 0:
            func_global_asm_80730D60(current->unk0, current->unk4, bone1, bone2, &mtx1, &mtx2);
            func_global_asm_80730E18(mtx1, mtx2, 1.0 - frac, &blend);
            angle = (actor->y_rotation - PaaD->unk130->y_rotation) & 0xFFF;
            guRotateF(sp60, (angle / 4095.0) * 360.0, 0.0f, 1.0f, 0.0f);
            guTranslateF(spA0, 0.0f, PaaD->unk138 + -80.0, 0.0f);
            guMtxCatF(sp60, spA0, spA0);
            guMtxL2F(&actor->unkC, &blend);
            guMtxCatF(spA0, &actor->unkC, &actor->unkC);
            getBonePosition(actor, 8, &actor->x_position, &actor->y_position, &actor->z_position);
            PaaD->unk19C = 0;
            PaaD->unk19E = 0xFFF;
            if (gCurrentActorPointer->unk6A & 0x40) {
                switch (actor->unk58) {
                    case ACTOR_DK:
                    case ACTOR_TINY:
                        boneIndex = 0xF;
                        break;
                    default:
                        boneIndex = 0xD;
                        break;
                }
                getBonePosition(actor, boneIndex, &sp50, &sp4C, &sp48);
                dy = sp4C - actor->y_position;
                dx = sp50 - actor->x_position;
                dz = sp48 - actor->z_position;
                actor->z_rotation = 0.0 - ((func_global_asm_80611BB4(sqrtf(SQ(dx) + SQ(dz)), dy) * 2048.0) / M_PIF);
            } else {
                actor->z_rotation = 0;
            }
            break;
        case 1:
            func_global_asm_80730408(actor, PaaD, current, seg, frac);
            getBonePosition(actor, 1, &actor->x_position, &actor->y_position, &actor->z_position);
            break;
    }
}

#if 1 // NMDRAFT func_global_asm_80730408
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_133A90/func_global_asm_80730408.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80730408(Actor *arg0, PlayerAdditionalActorData *arg1, Struct807FDCC0 *arg2, u8 arg3, f32 arg4) {
    f32 sp230;
    f32 sp22C;
    f32 sp228;
    f32 sp224;
    f32 sp220;
    f32 sp21C;
    f32 sp218;
    f32 sp214;
    f32 sp210;
    f32 sp138;
    f32 sp134;
    f32 sp130;
    f32 sp12C;
    Mtx spD8;
    f32 spD0;
    Mtx sp90;
    Mtx sp50;
    s32 sp48;
    f64 sp40;
    s16 *sp34;
    ActorAnimationState *temp_v0_198;
    Struct807FDCC0_unk34 *temp_v0_287;
    f32 temp_f0_146;
    f32 temp_f0_288;
    f32 temp_f16_161;
    f32 temp_f2_154;
    f32 var_f14_100;
    f32 var_f14_61;
    f64 temp_f0_55;
    f64 temp_f12_103;
    f64 temp_f12_65;
    s16 *temp_a2_331;
    s16 temp_a0_411;
    s16 temp_v0_433;
    s16 temp_v1_394;
    s16 var_t0_468;
    s8 var_v0_64;
    s8 var_v0_98;
    u8 temp_a1_425;
    u8 temp_v1_111;
    void *temp_v0_393;
    void *temp_v0_410;

    func_global_asm_80627B58(0.5f);
    temp_f0_55 = (f64) arg4;
    var_f14_61 = (f32) (temp_f0_55 - 0.1);
    var_v0_64 = (s8) arg3;
    temp_f12_65 = (f64) var_f14_61;
    if (temp_f12_65 < 0.0) {
        var_v0_64 = arg3 - 1;
        var_f14_61 = (f32) (temp_f12_65 + 1.0);
        if (var_v0_64 < 0) {
            var_f14_61 = 0.0f;
            var_v0_64 = 0;
        }
    }
    sp40 = temp_f0_55;
    func_global_asm_80730AEC(var_v0_64 & 0xFF, var_f14_61, arg2, &sp210, &sp214, &sp218);
    var_v0_98 = (s8) arg3;
    var_f14_100 = (f32) (sp40 + 0.1);
    temp_f12_103 = (f64) var_f14_100;
    if (temp_f12_103 > 1.0) {
        temp_v1_111 = arg2->unk7;
        var_v0_98 = arg3 + 1;
        var_f14_100 = (f32) (temp_f12_103 - 1.0);
        if (var_v0_98 == temp_v1_111) {
            var_f14_100 = 1.0f;
            var_v0_98 = temp_v1_111 - 1;
        }
    }
    func_global_asm_80730AEC(var_v0_98 & 0xFF, var_f14_100, arg2, &sp21C, &sp220, &sp224);
    func_global_asm_80730AEC(arg3, arg4, arg2, &sp228, &sp22C, &sp230);
    spD0 = arg1->unk148;
    arg1->unk148 = 1.0f;
    temp_f0_146 = arg1->unk13C;
    arg0->position.f[0] = ((sp228 - temp_f0_146) * 1.0f) + temp_f0_146;
    temp_f2_154 = arg1->unk140;
    arg0->position.f[1] = ((sp22C - temp_f2_154) * arg1->unk148) + temp_f2_154;
    temp_f16_161 = arg1->unk144;
    arg0->position.f[2] = ((sp230 - temp_f16_161) * arg1->unk148) + temp_f16_161;
    func_global_asm_80611A70(sp210, sp218, &sp21C, &sp224);
    sp12C = (func_global_asm_80611BB4(sp21C - sp210, sp224 - sp218) * 57.295776f) + 180.0f;
    guTranslateF((f32 (*)[4]) &sp1C0[0], 0.0f, arg1->unk148 * -80.0f, 0.0f);
    temp_v0_198 = arg0->animation_state;
    guScaleF((f32 (*)[4]) &sp180[0], temp_v0_198->scale[0], temp_v0_198->scale[1], temp_v0_198->scale[2]);
    guMtxCatF((f32 (*)[4]) &sp1C0[0], (f32 (*)[4]) &sp180[0], (f32 (*)[4]) &sp1C0[0]);
    guRotateF((f32 (*)[4]) &sp180[0], (f32) (((f64) arg0->y_rotation / 4095.0) * 360.0), 0.0f, 1.0f, 0.0f);
    guMtxCatF((f32 (*)[4]) &sp1C0[0], (f32 (*)[4]) &sp180[0], (f32 (*)[4]) &sp1C0[0]);
    guRotateF((f32 (*)[4]) &sp180[0], -90.0f, 1.0f, 0.0f, 0.0f);
    guMtxCatF((f32 (*)[4]) &sp1C0[0], (f32 (*)[4]) &sp180[0], (f32 (*)[4]) &sp1C0[0]);
    guAlignF((f32 (*)[4]) &sp180[0], sp12C, sp21C - sp210, sp220 - sp214, sp224 - sp218);
    guMtxCatF((f32 (*)[4]) &sp1C0[0], (f32 (*)[4]) &sp180[0], (f32 (*)[4]) &sp1C0[0]);
    guRotateF((f32 (*)[4]) &sp13C[0], (f32) (((f64) arg0->y_rotation / 4095.0) * 360.0), 0.0f, 1.0f, 0.0f);
    temp_v0_287 = &arg2->unk34[arg3];
    temp_f0_288 = temp_v0_287->unk8;
    sp48 = arg3 * 0x1C;
    guMtxXFMF((f32 (*)[4]) &sp13C[0], 0.0f, 0.0f, -(((temp_v0_287->unkC - temp_f0_288) * arg4) + temp_f0_288) * arg1->unk148, &sp138, &sp134, &sp130);
    guTranslateF((f32 (*)[4]) &sp180[0], sp138, sp134, sp130);
    guMtxCatF((f32 (*)[4]) &sp1C0[0], (f32 (*)[4]) &sp180[0], (f32 (*)[4]) &sp1C0[0]);
    guMtxCatF((f32 (*)[4]) &sp1C0[0], (f32 (*)[4]) &sp180[0], (f32 (*)[4]) &sp1C0[0]);
    guTranslateF((f32 (*)[4]) &sp180[0], arg0->position.f[0], arg0->position.f[1], arg0->position.f[2]);
    temp_a2_331 = &arg0->unkC;
    sp34 = temp_a2_331;
    guMtxCatF((f32 (*)[4]) &sp1C0[0], (f32 (*)[4]) &sp180[0], (f32 (*)[4]) temp_a2_331);
    arg1->unk148 = spD0;
    if ((f64) spD0 < 1.0) {
        guMtxF2L((f32 (*)[4]) &arg1->unk15C, &sp90);
        guMtxF2L((f32 (*)[4]) sp34, &sp50);
        func_global_asm_80730E18(&sp90, &sp50, (f32) (1.0 - (f64) arg1->unk148), &spD8);
        guMtxL2F((f32 (*)[4]) sp34, &spD8);
    }
    arg1->unk148 = (f32) ((f64) arg1->unk148 + 0.1);
    if ((f64) arg1->unk148 > 1.0) {
        arg1->unk148 = 1.0f;
    }
    temp_v0_393 = arg2->unk34 + sp48;
    temp_v1_394 = M2C_FIELD(temp_v0_393, s16 *, 0x10);
    arg1->unk19C = (s16) (s32) (((f32) (M2C_FIELD(temp_v0_393, s16 *, 0x12) - temp_v1_394) * arg4) + (f32) temp_v1_394);
    temp_v0_410 = arg2->unk34 + sp48;
    temp_a0_411 = M2C_FIELD(temp_v0_410, s16 *, 0x14);
    arg1->unk19E = (s16) (s32) (((f32) (M2C_FIELD(temp_v0_410, s16 *, 0x16) - temp_a0_411) * arg4) + (f32) temp_a0_411);
    temp_a1_425 = arg2->unk4;
    if (temp_a1_425 != 0) {
        if ((temp_a1_425 == 1) || (temp_a1_425 == 2)) {
            temp_v0_433 = func_global_asm_80659470((s32) arg2->unk0);
            arg1->unk19C = ((s32) ((D_global_asm_807F6000[temp_v0_433].y_rotation * 4096.0f) / 360.0f) + arg1->unk19C) & 0xFFF;
            var_t0_468 = ((s32) ((D_global_asm_807F6000[temp_v0_433].y_rotation * 4096.0f) / 360.0f) + arg1->unk19E) & 0xFFF;
            goto block_15;
        }
    } else {
        arg1->unk19C = (arg1->unk19C + arg2->unk0->y_rotation) & 0xFFF;
        var_t0_468 = (arg1->unk19E + arg2->unk0->y_rotation) & 0xFFF;
block_15:
        arg1->unk19E = var_t0_468;
    }
}
#endif

void func_global_asm_80730AEC(u8 arg0, f32 arg1, Struct807FDCC0 *arg2, f32 *arg3, f32 *arg4, f32 *arg5) {
    u8 bones[4];
    f32 sp4C[4][3];

    bones[0] = arg2->unk34[MAX(arg0 - 1, 0)].unk0;
    bones[1] = arg2->unk34[arg0].unk0;
    bones[2] = arg2->unk34[arg0].unk1;
    bones[3] = arg2->unk34[MIN((arg0 + 1), (arg2->unk7 - 1))].unk1;
    switch (arg2->unk4) {
        case 1:
        case 2:
            func_global_asm_806335B0(arg2->unk0, 1, bones[0], &sp4C[0][0], &sp4C[0][1], &sp4C[0][2]);
            func_global_asm_806335B0(arg2->unk0, 1, bones[1], &sp4C[1][0], &sp4C[1][1], &sp4C[1][2]);
            func_global_asm_806335B0(arg2->unk0, 1, bones[2], &sp4C[2][0], &sp4C[2][1], &sp4C[2][2]);
            func_global_asm_806335B0(arg2->unk0, 1, bones[3], &sp4C[3][0], &sp4C[3][1], &sp4C[3][2]);
            break;
        case 0:
            getBonePosition(arg2->unk0, bones[0], &sp4C[0][0], &sp4C[0][1], &sp4C[0][2]);
            getBonePosition(arg2->unk0, bones[1], &sp4C[0][0], &sp4C[0][1], &sp4C[0][2]);
            getBonePosition(arg2->unk0, bones[1], &sp4C[0][0], &sp4C[0][1], &sp4C[0][2]);
            getBonePosition(arg2->unk0, bones[2], &sp4C[0][0], &sp4C[0][1], &sp4C[0][2]);
            break;
    }
    *arg3 = func_global_asm_80627A00(arg1, sp4C[0][0], sp4C[1][0], sp4C[2][0], sp4C[3][0]);
    *arg4 = func_global_asm_80627A00(arg1, sp4C[0][1], sp4C[1][1], sp4C[2][1], sp4C[3][1]);
    *arg5 = func_global_asm_80627A00(arg1, sp4C[0][2], sp4C[1][2], sp4C[2][2], sp4C[3][2]);
}

void func_global_asm_80730D60(Actor *arg0, u8 arg1, u8 arg2, u8 arg3, void **arg4, void **arg5) {
    switch (arg1) {
        case 0:
            *arg4 = func_global_asm_80671D64(arg0, arg2);
            *arg5 = func_global_asm_80671D64(arg0, arg3);
            break;
        case 1:
        case 2:
            *arg4 = func_global_asm_8063367C(arg0, 1, arg2);
            func_global_asm_8061134C(*arg4);
            *arg5 = func_global_asm_8063367C(arg0, 1, arg3);
            func_global_asm_8061134C(*arg5);
            break;
    }
}

// Matrix stuff
void func_global_asm_80730E18(Mtx *arg0, Mtx *arg1, f32 arg2, Mtx *arg3) {
    f32 sp70[4][4];
    f32 sp30[4][4];
    s32 i, j;

    guMtxL2F(sp70, arg0);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            sp70[i][j] *= arg2;
        }
    }
    guMtxL2F(sp30, arg1);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            sp30[i][j] *= 1.0 - arg2;
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            sp70[i][j] += sp30[i][j];
        }
    }
    guMtxF2L(sp70, arg3);
}
