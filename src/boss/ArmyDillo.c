#include "common.h"

// rodata
const s32 D_boss_80035C00[] = {
    0x54410057,
    0x27434F46,
    0x031448DC,
    0x444B0003,
    0x11500000,
};

const s32 D_boss_80035C14[] = {
    0x44238C4C,
    0x0003114F,
    0x46041448,
    0xB4444B00,
    0x03115000,
};

const s32 D_boss_80035C28[] = {
    0x4423AA4C,
    0x0003114F,
    0x46051448,
    0x8C444B00,
    0x03115000,
};

const s32 D_boss_80035C3C[] = {
    0x5F05285F,
    0x071E0000,
};

const s32 D_boss_80035C44[] = {
    0x1F544100,
    0x57483C54,
    0x434F4603,
    0x1448DC44,
    0x4B000311,
    0x50000000,
};

const s32 D_boss_80035C5C[] = {
    0x44238C4C,
    0x00032A5F,
    0x022B2913,
    0x2C2D4F4B,
    0x00031146,
    0x041448B4,
    0x44500000,
};

const s32 D_boss_80035C78[] = {
    0x4423AA4C,
    0x00032A2B,
    0x291B132C,
    0x2D4F4B00,
    0x03114605,
    0x14488C44,
    0x50000000,
};

const s32 D_boss_80035C94[] = {
    0x5F052844,
    0x23AA4C00,
    0x032A291A,
    0x13134B00,
    0x032A575F,
    0x072E542F,
    0x4F300647,
    0x48B42F26,
    0x2F500000,
};

const s32 D_boss_80035CB8[] = {
    0x05080B09,
    0x0A0C0000,
};

const s32 D_boss_80035CC0[] = {
    0x04000102,
    0x03000000,
};

// .data
void *D_boss_800358B0[] = {
    D_boss_80035C00,
    D_boss_80035C14,
    D_boss_80035C28,
    D_boss_80035C3C,
    NULL,
    D_boss_80035C44,
    D_boss_80035C5C,
    D_boss_80035C78,
    D_boss_80035C94,
    NULL,
};

u8 D_boss_800358D8[] = {
    0x2E,
    0x2F,
    0x31,
    0x32,
    0x30,
    0x00, // PADDING
    0x00, // PADDING
    0x00, // PADDING
};

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} Struct800358E0;

Struct800358E0 D_boss_800358E0[2][5] = {
    {
        { 0x9C, 0x00, 0x00, 0x00, 0.25f, 0.25f, 0.25f },
        { 0x64, 0x00, 0x00, 0x00, 0.25f, 0.25f, 0.25f },
        { 0x9C, 0x00, 0x00, 0x00, 0.25f, 0.25f, 0.25f },
        { 0x64, 0x00, 0x00, 0x00, 0.25f, 0.25f, 0.25f },
        { 0x00, 0x80, 0x00, 0x00, 0.15f, 0.15f, 0.15f },
    },
    {
        { 0x00, 0x00, 0x00, 0x00, 1.0f, 1.0f, 1.0f },
        { 0x00, 0x00, 0x00, 0x00, 1.0f, 1.0f, 1.0f },
        { 0x9C, 0x00, 0x00, 0x00, 0.25f, 0.25f, 0.25f },
        { 0x64, 0x00, 0x00, 0x00, 0.25f, 0.25f, 0.25f },
        { 0x00, 0x80, 0x00, 0x00, 0.15f, 0.15f, 0.15f },
    },
};

u8 D_boss_80035980[] = {
    0x00, 0x01, 0xFF, 0x00,
};

u8 D_boss_80035984[] = {
    0x02, 0x03, 0xFF, 0x00,
};

u8 D_boss_80035988[] = {
    0x04, 0xFF, 0x00, 0x00,
};

typedef struct {
    u8 unk0[6];
} Struct80024000;

Struct80024000 D_boss_8003598C = {
    { 0x09, 0x0A, 0x0E, 0x12, 0x15, 0x16 }
};

u8 D_boss_80035994[] = {
    0x29,
    0x26,
    0x27,
    0x28,
    0x2A,
    0x2B,
    0x2C,
    0x2D,
    0x00, // PADDING
    0x00, // PADDING
    0x00, // PADDING
    0x00, // PADDING
};

typedef struct {
    u8 unk0;
    u8 unk1[5];
    u8 unk6[5];
    u8 unkB;
    s16 unkC[5];
    u8 unk16[2];
    f32 unk18[5];
    f32 unk2C[5];
} Struct8002450C;

s32 func_boss_80024568(Struct8002450C*, u8, f32, f32, f32);

void func_boss_80024000(void) {
    Struct80024000 sp48;
    s16 i;

    for (i = 0; i < 6; i++) {
        sp48 = D_boss_8003598C;
        func_global_asm_8067E2E4(gCurrentActorPointer, sp48.unk0[i], 3.0f);
    }
    for (i = 0; i < 0xC; i++) {
        func_global_asm_8071498C(func_global_asm_8071E864);
        func_global_asm_80714950(i);
        func_global_asm_807149B8(1);
        changeActorColor(0x8C, 0x8C, 0x8C, 0xFF);
        func_global_asm_80714998(3);
        drawSpriteAtPosition(&D_global_asm_8071FFA0, 2.5f, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position + 40.0f, gCurrentActorPointer->z_position);
    }
}

void func_boss_8002413C(void) {
    AnimationStateUnk1C *var_a1;
    AnimationStateUnk20 *var_a0;
    AnimationStateUnk24 *var_v0;
    Struct800358E0 *temp_a2;
    u8 var_a3;
    s16 i;

    if (current_map == MAP_JAPES_ARMY_DILLO) {
        var_a3 = 0;
    } else {
        var_a3 = 1;
    }
    if (!var_a3) {
        if (isFlagSet(TEMPFLAG_JAPES_DILLO_INTRO, FLAG_TYPE_TEMPORARY)) {
            var_a3 = 1;
            gCurrentActorPointer->unk146 = 3;
        }
    }
    func_global_asm_80724D28(1, 0xD);
    func_global_asm_80724DB0(1, 5);
    func_global_asm_80724CA4(1, 5);
    var_v0 = gCurrentActorPointer->animation_state->unk24;
    var_a0 = gCurrentActorPointer->animation_state->unk20;
    var_a1 = gCurrentActorPointer->animation_state->unk1C;
    temp_a2 = D_boss_800358E0[var_a3];
    for (i = 0; i < 5; i++) {
        var_v0->unk0 = D_boss_800358D8[i];
        var_v0->unk1 = 0xFF;
        var_v0->unk4 = temp_a2[i].unk0;
        var_v0->unk8 = temp_a2[i].unk1;
        var_v0->unkC = temp_a2[i].unk2;
        var_a0->unk0 = D_boss_800358D8[i];
        var_a0->unk1 = 0xFF;
        var_a0->unk4 = temp_a2[i].unk4;
        var_a0->unk8 = temp_a2[i].unk8;
        var_a0->unkC = temp_a2[i].unkC;
        var_a1->unk0 = -0x80;
        var_a1->unk1 = D_boss_800358D8[i];
        var_a1->unk2 = 0;
        var_a1->unk4 = 0;
        var_a1->unk6 = 0;
        var_v0++;
        var_a0++;
        var_a1++;
    }

    for (i = 0; i < 8; i++) {
        var_v0->unk0 = D_boss_80035994[i];
        var_v0->unk1 = 0xFF;
        var_v0->unk4 = 0.0f;
        var_v0->unk8 = 0.0f;
        var_v0->unkC = 0.0f;
        var_v0++;
    }
}

void func_boss_80024300(void) {
    AnimationStateUnk24 *var_a0;
    s16 var_a3;
    s16 i;
    s32 var_v1;

    var_a0 = gCurrentActorPointer->animation_state->unk24;
    var_a3 = 0;
    var_v1 = 0xFF;
    switch (D_global_asm_807FDC90->unk2C) {
        case 19:
            var_a3 = 0x22;
            break;
        case 17:
            var_a3 = 0xF6;
            break;
        case 15:
            var_a3 = 0x17;
            break;
        case 13:
            var_a3 = 0xED;
            break;
        case 11:
            var_a3 = 0x18;
            break;
        case 9:
            var_a3 = 0x22;
            var_v1 = 0xC8;
            break;
        case 7:
            var_a3 = 0xED;
            var_v1 = 0x82;
            break;
        case 5:
            var_a3 = 0x18;
            var_v1 = 0x46;
            break;
        case 3:
            var_a3 = 0x3C;
            break;
    }
    if (var_a3 != 0) {
        playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, var_a3, var_v1, 0x7F, 1, 0x1E, 0.3f, 0);
    }
    gCurrentActorPointer->animation_state->unk24[5].unk4 = 99999.0f;
    for (i = 0; i < 0xD; i++) {
        if (var_a0->unk8 >= 1800.0f) {
            var_a0->unk4 = 99999.0f;
            var_a0->unk8 = 99999.0f;
            var_a0->unkC = 99999.0f;
            var_a0++;
        } else {
            var_a0->unk4 += 200.0f * func_global_asm_80612794(i * 0x190);
            var_a0->unkC += 200.0f * func_global_asm_80612790(i * 0x190);
            var_a0->unk8 += 100.0f;
            var_a0++;
        }
    }
}

void func_boss_8002450C(Struct8002450C *arg0, u8 arg1, u8 arg2) {
    arg0->unk6[arg1] = arg2;
}

void func_boss_80024524(u8 arg0, s16 arg1) {
    AnimationStateUnk1C *temp_v0;

    temp_v0 = &gCurrentActorPointer->animation_state->unk1C[arg0];
    if (arg0 == 3) {
        temp_v0->unk1 = 0x2F;
    }
    temp_v0->unk2 = arg1;
}

s32 func_boss_80024568(Struct8002450C *arg0, u8 arg1, f32 arg2, f32 arg3, f32 arg4) {
    u8 sp5F;
    AnimationStateUnk24 *unk24;
    AnimationStateUnk20 *unk20;
    Struct800358E0 *temp;
    f32 temp_f0;
    f32 var_f2;

    sp5F = FALSE;
    unk24 = &gCurrentActorPointer->animation_state->unk24[arg1];
    unk20 = &gCurrentActorPointer->animation_state->unk20[arg1];
    switch (arg0->unk6[arg1]) {
        case 5:
            arg0->unk18[arg1] = 30.0f;
            arg0->unkC[arg1] = (arg1 << 0xB) + 0x400;
            arg0->unk2C[arg1] = 100.0f;
            arg0->unk6[arg1] = 6;
            // fallthrough
        case 6:
            unk24->unk4 += arg0->unk18[arg1] * func_global_asm_80612794(arg0->unkC[arg1]);
            unk24->unkC += arg0->unk18[arg1] * func_global_asm_80612790(arg0->unkC[arg1]);
            unk24->unk8 += arg0->unk2C[arg1];
            arg0->unk2C[arg1] -= 10.0f;
            if (arg0->unk2C[arg1] < -200.0f) {
                arg0->unk2C[arg1] = -200.0f;
            }
            if (unk24->unk8 < -300.0f) {
                unk24->unk8 = -300.0f;
                if (arg0->unk2C[arg1] > -50.0f) {
                    func_global_asm_8067E2E4(gCurrentActorPointer, arg1 + 1, 1.5f);
                    func_global_asm_8068A784(gCurrentActorPointer, arg1);
                    arg0->unk6[arg1] = 0;
                    sp5F = TRUE;
                } else {
                    if (!arg1) {
                        playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x36, MIN(255.0f, 120.0f - arg0->unk2C[arg1]), 0x7F, 0x28, 0, 0.3f, 0);
                    }
                    arg0->unk2C[arg1] *= -0.5;
                }
            }
            break;
        case 1:
            switch (arg1) {
                case 0:
                    func_global_asm_80604CBC(gCurrentActorPointer, 0x127, 0, 1, 1, 0xFF, 1.0f, 0);
                    break;
                case 2:
                    func_global_asm_80604CBC(gCurrentActorPointer, 0x127, 0, 1, 1, 0xFF, 1.1f, 0);
                    break;
                case 4:
                    func_global_asm_80604CBC(gCurrentActorPointer, 0x127, 0, 1, 1, 0xFF, 1.3f, 0);
                    break;
            }
            func_global_asm_8068A764(gCurrentActorPointer, arg1);
            arg0->unk6[arg1] = 2;
            arg0->unk1[arg1] = 0;
            // fallthrough
        case 2:
            arg0->unk1[arg1]++;
            if (arg0->unk1[arg1] < arg2) {
                temp_f0 = arg0->unk1[arg1] / arg2;
                temp = &D_boss_800358E0[0][arg1];
                unk24->unk4 = (-temp->unk0 * temp_f0) + temp->unk0;
                unk24->unk8 = (-temp->unk1 * temp_f0) + temp->unk1;
                unk24->unkC = (-temp->unk2 * temp_f0) + temp->unk2;
            } else if (arg2 == arg0->unk1[arg1]) {
                if ((arg1 == 0) || (arg1 == 2) || (arg1 == 4)) {
                    func_global_asm_80605314(gCurrentActorPointer, 1);
                }
            } else if (arg3 == arg0->unk1[arg1]) {
                switch (gCurrentActorPointer->control_state) {
                    case 0x27:
                        playActorAnimation(gCurrentActorPointer, 0x264);
                        break;
                    case 0x2E:
                        playActorAnimation(gCurrentActorPointer, 0x265);
                        break;
                    default:
                        playActorAnimation(gCurrentActorPointer, 0x266);
                        break;
                }
            } else if ((arg3 + 1.0f) == arg0->unk1[arg1]) {
                unk20->unk4 = 1.0f;
                unk20->unk8 = 1.0f;
                unk20->unkC = 1.0f;
            } else if (arg4 < arg0->unk1[arg1]) {
                sp5F = TRUE;
                arg0->unk6[arg1] = 0;
            }
            break;
        case 3:
            switch (arg1) {
                case 0:
                    func_global_asm_80604CBC(gCurrentActorPointer, 0x127, 0, 1, 1, 0xFF, 1.0f, 0);
                    break;
                case 2:
                    func_global_asm_80604CBC(gCurrentActorPointer, 0x127, 0, 1, 1, 0xFF, 1.1f, 0);
                    break;
            }
            arg0->unk6[arg1] = 4;
            arg0->unk1[arg1] = arg4;
            // fallthrough
        case 4:
            arg0->unk1[arg1]--;
            if (arg2 < arg0->unk1[arg1]) {
                temp = &D_boss_800358E0[0][arg1];
                unk20->unk4 = ((temp->unk4 - unk20->unk4) * 0.08) + unk20->unk4;
                unk20->unk8 = ((temp->unk8 - unk20->unk8) * 0.08) + unk20->unk8;
                unk20->unkC = ((temp->unkC - unk20->unkC) * 0.09) + unk20->unkC;
            } else if (arg0->unk1[arg1] > 0) {
                temp_f0 = arg0->unk1[arg1] / arg2;
                temp = &D_boss_800358E0[0][arg1];
                unk24->unk4 = (-temp->unk0 * temp_f0) + temp->unk0;
                unk24->unk8 = (-temp->unk1 * temp_f0) + temp->unk1;
                unk24->unkC = (-temp->unk2 * temp_f0) + temp->unk2;
            } else {
                func_global_asm_8068A784(gCurrentActorPointer, arg1);
                arg0->unk6[arg1] = 0;
                if ((arg1 == 0) || (arg1 == 2)) {
                    func_global_asm_80605314(gCurrentActorPointer, 1);
                }
                sp5F = TRUE;
            }
            break;
    }
    return sp5F;
}


void func_boss_80024EAC(void) {
    s32 temp_v0;
    u16 sp2A;

    sp2A = gCurrentActorPointer->animation_state->unk64;
    func_global_asm_806CC10C(D_global_asm_807FDC90->unk8, gCurrentActorPointer->y_rotation);
    func_global_asm_8072AB74(0x45, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, 0x16, 0);
    temp_v0 = func_global_asm_806CC10C(D_global_asm_807FDC90->unk8, gCurrentActorPointer->y_rotation);
    if (temp_v0 > 0) {
        if (sp2A != 0x260) {
            playActorAnimation(gCurrentActorPointer, 0x260);
        }
    } else if (temp_v0 < 0) {
        if (sp2A != 0x25F) {
            playActorAnimation(gCurrentActorPointer, 0x25F);
        }
    } else if (sp2A != 0x25A) {
        playActorAnimation(gCurrentActorPointer, 0x25A);
        func_global_asm_80614D00(gCurrentActorPointer, 1.0f, 0.0f);
    }
}

void func_boss_80024FA8(s32 arg0, Struct8002450C *arg1, s32 arg2, u8 *arg3) {
    u8 i = 0;
    u8 phi_v0 = 0;

    switch (gCurrentActorPointer->control_state_progress) {
        case 2:
            while (arg3[i] != 0xFF) {
                func_boss_8002450C(arg1, arg3[i++], 1);
            }
            gCurrentActorPointer->control_state_progress = 3;
            return;
        case 3:
            while (arg3[i] != 0xFF) {
                if ((gCurrentActorPointer->control_state == 0x27) || (gCurrentActorPointer->control_state == 0x2E)) {
                    phi_v0 = func_boss_80024568(arg1, arg3[i++], 50.0f, 70.0f, 90.0f);
                } else {
                    phi_v0 = func_boss_80024568(arg1, arg3[i++], 10.0f, 15.0f, 50.0f);
                }
            }
            if (phi_v0 != 0) {
                gCurrentActorPointer->control_state_progress = 4;
                func_global_asm_8068842C(gCurrentActorPointer, 1, 1);
            }
            return;
    }
}

void func_boss_800251A0(s32 arg0, Struct8002450C *arg1, s32 arg2, u8 *arg3) {
    u8 i = 0;
    s32 phi_v1 = 0;

    switch (gCurrentActorPointer->control_state_progress) {
        case 2:
            while (arg3[i] != 0xFF) {
                func_boss_8002450C(arg1, arg3[i++], 3);
            }
            gCurrentActorPointer->control_state_progress = 3;
            break;
        case 3:
            while (arg3[i] != 0xFF) {
                phi_v1 = func_boss_80024568(arg1, arg3[i++], 10.0f, 20.0f, 30.0f) & 0xFF;
            }
            if (phi_v1 != 0) {
                gCurrentActorPointer->control_state_progress = 4;
                func_global_asm_8068842C(gCurrentActorPointer, 1, 1);
            }
            break;
    }
}

void func_boss_8002531C(void) {
    func_global_asm_8066EA90(gCurrentActorPointer, 3);
    func_global_asm_8066EA90(gCurrentActorPointer, 4);
    func_global_asm_8066EA90(gCurrentActorPointer, 5);
}

void func_boss_80025364(void) {
    func_global_asm_8066EA64(gCurrentActorPointer, 3);
    func_global_asm_8066EA64(gCurrentActorPointer, 4);
    func_global_asm_8066EA64(gCurrentActorPointer, 5);
}

void func_boss_800253AC(void) {
    f32 scale;

    scale = ((f32)((f32)(((MAX(gCurrentActorPointer->y_velocity, 0.0) / 150.0)) * 0.12) + 0.3) * 4.0f);
    func_global_asm_807149B8(1);
    func_global_asm_8071498C(func_global_asm_8071AF30);
    func_global_asm_807149A8(1000);
    func_global_asm_80714950((s32)gCurrentActorPointer);
    func_global_asm_80714C08(&D_global_asm_80720120, scale, gCurrentActorPointer, 3, 0);
    func_global_asm_807149B8(1);
    func_global_asm_8071498C(func_global_asm_8071AF30);
    func_global_asm_807149A8(1000);
    func_global_asm_80714950((s32)gCurrentActorPointer);
    func_global_asm_80714C08(&D_global_asm_80720120, scale, gCurrentActorPointer, 4, 0);
}

// Jumptable
#if !defined(NONMATCHING) || defined(NMOFF_func_boss_800254D0)
#pragma GLOBAL_ASM("asm/nonmatchings/boss/ArmyDillo/func_boss_800254D0.s")
#else
// C: imported/boss/func_boss_800254D0.c (tools/import_fn.py)
#endif

void func_boss_80027770(void) {
    u8 boneIndex;

    if (!(object_timer & 3)) {
        if (!(object_timer & 0xF)) {
            boneIndex = 0xC;
        } else {
            boneIndex = ((RandClamp(32767) % 7) + 0x1D);
        }
        func_global_asm_80714998(3);
        changeActorColor(0x50, 0x50, 0x50, 0xC8);
        func_global_asm_8068588C(gCurrentActorPointer, boneIndex, 2.0f, 0.0f, 0.0f, 0.0f, -0x78);
    }
}
