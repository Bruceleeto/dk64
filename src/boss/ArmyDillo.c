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
#if 1 // NMDRAFT func_boss_800254D0
#pragma GLOBAL_ASM("asm/nonmatchings/boss/ArmyDillo/func_boss_800254D0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_boss_80027BA8(s32, M2C_UNK, M2C_UNK);  /* extern */
M2C_UNK func_global_asm_80613CA8(Actor *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_global_asm_8072A450();                 /* extern */
extern s16 D_807502D8;
extern s8 D_global_asm_80750190;
extern f32 D_global_asm_807502F4;
extern M2C_UNK D_global_asm_80770628;
extern M2C_UNK D_global_asm_80770710;
extern s32 func_global_asm_80627F04;
extern s32 func_global_asm_80661054;

void func_boss_800254D0(void) {
    s32 unksp42; /* m2c: undeclared stack slot */
    void *sp78;
    s32 sp74;
    u8 sp6F;
    u8 sp6E;
    s32 sp48;
    s32 sp40;
    Actor *temp_s0_459;
    Actor *temp_s0_611;
    Struct807FDC90 *temp_v1_1365;
    Struct807FDC90 *temp_v1_1857;
    Struct807FDCA0_unk14 *temp_v0_513;
    Struct807FDCA0_unk14 *temp_v0_728;
    f32 temp_f0_694;
    f32 var_f0_1179;
    s16 temp_a0_1770;
    s16 temp_a0_2133;
    s16 temp_a0_599;
    s16 temp_a2_1077;
    s16 temp_a2_1125;
    s16 temp_a2_1417;
    s16 temp_v0_1418;
    s16 temp_v0_2582;
    s16 temp_v0_671;
    s16 var_a0_1368;
    s16 var_a0_1860;
    s16 var_v0_1154;
    s16 var_v0_2544;
    s32 *var_v0_344;
    s32 temp_t9_356;
    s32 temp_v0_1931;
    s32 var_a1_2348;
    s32 var_a3_1142;
    s32 var_a3_1564;
    s32 var_a3_1985;
    s32 var_a3_250;
    s32 var_a3_442;
    u16 var_a3_1580;
    u8 *var_a3_1499;
    u8 temp_a3_1451;
    u8 temp_a3_1520;
    u8 temp_a3_2093;
    u8 temp_a3_2156;
    u8 temp_a3_2264;
    u8 temp_a3_2337;
    u8 temp_a3_938;
    u8 temp_t1_1930;
    u8 temp_t2_1550;
    u8 temp_t3_1682;
    u8 temp_t3_2406;
    u8 temp_t4_1889;
    u8 temp_t6_1667;
    u8 temp_t6_525;
    u8 temp_t7_1066;
    u8 temp_t7_1913;
    u8 temp_t7_782;
    u8 temp_v0_1677;
    u8 temp_v0_1739;
    u8 temp_v0_1925;
    u8 temp_v0_2070;
    u8 temp_v0_880;
    u8 var_v0_461;
    void *temp_s1_246;

    temp_s1_246 = gCurrentActorPointer->AAD_as_array[1];
    sp78 = gCurrentActorPointer->AAD_as_array[2];
    if (current_map == MAP_JAPES_ARMY_DILLO) {
        var_a3_250 = 0;
    } else {
        var_a3_250 = 1;
    }
    sp74 = *(D_boss_800358B0 + ((var_a3_250 * 0x14) + (M2C_FIELD(temp_s1_246, u8 *, 0x14) * 4)));
    if (M2C_FIELD(temp_s1_246, u16 *, 0x12) & 1) {
        sp6F = 1;
    } else {
        sp6F = 2;
    }
    sp6E = 0;
    initializeCharacterSpawnerActor();
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        D_global_asm_807FDC98->unk38 = 0.002f;
        func_global_asm_80626110(D_global_asm_807F5D10, 0, 0);
        func_boss_80027840((u8 *) D_boss_80035CC0);
        gCurrentActorPointer->y_acceleration = D_global_asm_807502F4;
        gCurrentActorPointer->terminal_velocity = (f32) D_807502D8;
        func_boss_8002531C();
        D_global_asm_807FDC98->unk2C = 0.01f;
        D_global_asm_807FDC98->unk30 = 3.0f;
        gCurrentActorPointer->draw_distance = 0x3E8;
        func_global_asm_80688370(gCurrentActorPointer, 1, 0.2f);
        func_global_asm_806883C8(gCurrentActorPointer, 1, 1U);
        gCurrentActorPointer->unk146 = 0;
        func_boss_8002413C();
        gCurrentActorPointer->unkB8 = 0.0f;
        func_global_asm_80614D00(gCurrentActorPointer, 0.0f, 0.0f);
        var_v0_344 = &func_global_asm_80661054;
        gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
        M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
        gCurrentActorPointer->control_state_progress = 0;
        if ((u32) &func_global_asm_80661054 < (u32) func_global_asm_80661264) {
            do {
                temp_t9_356 = *var_v0_344;
                var_v0_344 += 4;
            } while ((u32) var_v0_344 < (u32) func_global_asm_80661264);
        }
        M2C_ERROR(/* unknown instruction: beq_tamper $v1, $at, .Lboss_800256DC */);
        func_global_asm_80627F04 = 0x27BDFF38;
    }
    func_global_asm_8072881C(0U, (u32 *) &D_global_asm_807FDC90->unk28);
    if ((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk15 != 0)) {
        func_global_asm_8067E2E4(gCurrentActorPointer, 0xCU, 2.0f);
        gCurrentActorPointer->unk138 = 0;
        gCurrentActorPointer->noclip_byte = 1;
        func_global_asm_80629174();
        playActorAnimation(gCurrentActorPointer, 0x262);
        playCutscene(gCurrentActorPointer, 9, 1U);
        gCurrentActorPointer->control_state = 0x37;
        gCurrentActorPointer->control_state_progress = 0;
    } else if (D_global_asm_807FBB70.unk200 == 4) {
        func_boss_8002531C();
        gCurrentActorPointer->control_state = 0x4D;
        gCurrentActorPointer->control_state_progress = 0;
        gCurrentActorPointer->unk138 = 0;
        D_global_asm_80750190 = 1;
        func_global_asm_8067E2E4(gCurrentActorPointer, 0xCU, 2.0f);
        playActorAnimation(gCurrentActorPointer, 0x262);
        M2C_FIELD(temp_s1_246, u8 *, 0x15) = 0U;
        M2C_FIELD(temp_s1_246, u8 *, 0x14) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x14) + 1);
        if (current_map == MAP_JAPES_ARMY_DILLO) {
            var_a3_442 = 0;
        } else {
            var_a3_442 = 1;
        }
        sp74 = *(D_boss_800358B0 + ((var_a3_442 * 0x14) + (M2C_FIELD(temp_s1_246, u8 *, 0x14) * 4)));
        playCutscene(gCurrentActorPointer, 4, 1U);
    }
    temp_s0_459 = gCurrentActorPointer;
    var_v0_461 = temp_s0_459->control_state;
    switch (var_v0_461) {                           /* switch 1 */
    case 0x1F:                                      /* switch 1 */
        func_global_asm_80613C48(temp_s0_459, 0x39A, 0.0f, 0.0f);
        func_global_asm_80614D00(gCurrentActorPointer, 0.0f, 0.0f);
        gCurrentActorPointer->unk146 = 3;
        gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
        M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
        gCurrentActorPointer->control_state_progress = 0;
        break;
    case 0x1E:                                      /* switch 1 */
        if (func_global_asm_80629148() != 0) {
            gCurrentActorPointer->control_state = 0x40;
            temp_v0_513 = D_global_asm_807FDCA0->unk14;
            func_boss_80028478(0x1AU, M2C_FIELD(temp_v0_513, s16 *, 0x28), M2C_FIELD(temp_v0_513, s16 *, 0x2A), M2C_FIELD(temp_v0_513, s16 *, 0x2C), 0x800, 6U);
        }
        break;
    case 0x37:                                      /* switch 1 */
        temp_t6_525 = temp_s0_459->control_state_progress;
        switch (temp_t6_525) {                      /* switch 2 */
        case 1:                                     /* switch 2 */
            func_global_asm_8068780C(0xDU, 0x11U, 0x12U, 0x16U);
            break;
        case 2:                                     /* switch 2 */
            if (!(object_timer & 3)) {
                func_global_asm_8067E2E4(gCurrentActorPointer, (((s32) ((s32) (rand() >> 0xF) % 32767) % 10) + 0xD) & 0xFF, 1.0f);
            }
            if (func_global_asm_80629148() != 0) {
                func_boss_80024000();
                playActorAnimation(gCurrentActorPointer, 0x263);
                D_global_asm_807FDC90->unk2C = 0x14;
                gCurrentActorPointer->control_state_progress = 3;
                gCurrentActorPointer->object_properties_bitfield |= 0x800000;
                gCurrentActorPointer->unk16A = 0x1E;
                gCurrentActorPointer->unk16B = 0x1E;
                gCurrentActorPointer->unk16C = 0x1E;
            }
            break;
        case 3:                                     /* switch 2 */
            temp_a0_599 = D_global_asm_807FDC90->unk2C;
            if (temp_a0_599 != 0) {
                D_global_asm_807FDC90->unk2C = temp_a0_599 - 1;
                func_boss_80024300();
            } else if (func_global_asm_80629148() != 0) {
                temp_s0_611 = gCurrentActorPointer;
                if (temp_s0_611->unk70 == -1) {
                    func_global_asm_80604CBC(temp_s0_611, 0x131, 0x3CU, 1U, 1U, 0xFFU, 1.0f, 0);
                }
                temp_s0_611->unk72 = 0;
                gCurrentActorPointer->control_state_progress = 4;
                func_global_asm_80613CA8(gCurrentActorPointer, 0x39A, 0, 0x41F00000);
                gCurrentActorPointer->unkEE = 0;
            }
            func_boss_80027770();
            break;
        case 4:                                     /* switch 2 */
            temp_s0_459->unk72 = (s16) temp_s0_459->unk72 + 1;
            func_global_asm_80684A00((s16) (((s32) ((s32) (rand() >> 0xF) % 32767) % 7) + 0x1D), 1);
            gCurrentActorPointer->y_rotation += gCurrentActorPointer->unkEE;
            temp_v0_671 = gCurrentActorPointer->unkEE + 0xA;
            if (temp_v0_671 >= 0x1F5) {
                gCurrentActorPointer->unkEE = 0x1F4;
            } else {
                gCurrentActorPointer->unkEE = temp_v0_671;
            }
            func_global_asm_807248B0(gCurrentActorPointer, (f32) ((f64) gCurrentActorPointer->animation_state->scale[0] * 0.99));
            temp_f0_694 = gCurrentActorPointer->position.f[1];
            gCurrentActorPointer->position.f[1] = (f32) ((f64) temp_f0_694 + ((f64) (356.0f - temp_f0_694) * 0.03));
            if ((f64) gCurrentActorPointer->animation_state->scale[1] < 0.04) {
                gCurrentActorPointer->control_state_progress = 5;
            }
            break;
        case 5:                                     /* switch 2 */
            func_global_asm_80605314(temp_s0_459, 1U);
            gCurrentActorPointer->control_state = 0x40;
            temp_v0_728 = D_global_asm_807FDCA0->unk14;
            func_boss_80028478(0x124U, (s16) (s32) gCurrentActorPointer->position.f[0], (s16) (s32) gCurrentActorPointer->position.f[1], (s16) (s32) gCurrentActorPointer->position.f[2], (s16) func_global_asm_80665DE0((f32) M2C_FIELD(temp_v0_728, s16 *, 0x82), (f32) M2C_FIELD(temp_v0_728, s16 *, 0x86), gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[2]), 5U);
            break;
        }
        break;
    case 0x27:                                      /* switch 1 */
        if (isFlagSet(0x68, 2U) != 0) {
            gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
            M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
            gCurrentActorPointer->control_state_progress = 0;
        } else {
        case 0x29:                                  /* switch 1 */
        case 0x2D:                                  /* switch 1 */
        case 0x2E:                                  /* switch 1 */
            temp_t7_782 = temp_s0_459->control_state_progress;
            switch (temp_t7_782) {                  /* switch 3 */
            case 0:                                 /* switch 3 */
                if (is_cutscene_active == 1) {
                    if (func_global_asm_80629148() != 0) {
                        goto block_53;
                    }
                } else {
block_53:
                    func_global_asm_8068842C(temp_s0_459, 1, 1);
                    M2C_FIELD(sp78, u8 *, 0) = 0U;
                    gCurrentActorPointer->control_state_progress = 1;
                    playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x3A, 0xFFU, 0x7F, 1U, 0x1EU, 0.3f, 0U);
                }
                break;
            case 1:                                 /* switch 3 */
                if ((func_global_asm_80688540(temp_s0_459, 1) == 0) && (M2C_FIELD(sp78, u8 *, 0) == 0)) {
                    playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x174, 0xC8U, 0x7F, 1U, 0x1EU, 0.3f, 0U);
                    M2C_FIELD(sp78, u8 *, 0) = 1U;
                }
                if ((is_cutscene_active != 1) || (func_global_asm_80629148() != 0)) {
                    gCurrentActorPointer->control_state_progress = 2;
                }
                break;
            case 2:                                 /* switch 3 */
            case 3:                                 /* switch 3 */
                temp_v0_880 = temp_s0_459->control_state;
                if (temp_v0_880 == 0x29) {
                    func_boss_80024FA8((s32) temp_s1_246, (Struct8002450C *) sp78, sp74, D_boss_80035984);
                } else if (temp_v0_880 == 0x2E) {
                    func_boss_80024FA8((s32) temp_s1_246, (Struct8002450C *) sp78, sp74, D_boss_80035988);
                } else {
                    func_boss_80024FA8((s32) temp_s1_246, (Struct8002450C *) sp78, sp74, D_boss_80035980);
                }
                break;
            case 4:                                 /* switch 3 */
                if (is_cutscene_active == 1) {
                    if (func_global_asm_80629148() != 0) {
                        goto block_71;
                    }
                } else {
block_71:
                    temp_s0_459->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
                    M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
                    gCurrentActorPointer->control_state_progress = 0;
                }
                break;
            }
        }
        break;
    case 0x28:                                      /* switch 1 */
        temp_a3_938 = temp_s0_459->control_state_progress;
        switch (temp_a3_938) {                      /* switch 4; irregular */
        case 0:                                     /* switch 4 */
            func_global_asm_80629174();
            func_global_asm_80613C48(gCurrentActorPointer, 0x3AF, 0.0f, 4.0f);
            gCurrentActorPointer->control_state_progress = 1;
            /* fallthrough */
        case 1:                                     /* switch 4 */
            if (!(object_timer & 7)) {
                func_global_asm_8068780C(0xDU, 0x16U, 0x17U, 0x1CU);
            }
            if (func_global_asm_80629148() != 0) {
                func_global_asm_8067E2E4(gCurrentActorPointer, 6U, 1.0f);
                func_global_asm_8067E2E4(gCurrentActorPointer, 7U, 1.0f);
                playActorAnimation(gCurrentActorPointer, 0x26C);
                func_boss_8002450C((Struct8002450C *) sp78, 0U, 5U);
                func_boss_8002450C((Struct8002450C *) sp78, 1U, 5U);
                playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x22, 0xFFU, 0x7F, 1U, 0x1EU, 0.3f, 0U);
                playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x3C, 0xFFU, 0x7F, 1U, 0x1EU, 0.3f, 0U);
                gCurrentActorPointer->control_state_progress = 2;
            }
            break;
        case 2:                                     /* switch 4 */
            func_boss_80024568((Struct8002450C *) sp78, 0U, 50.0f, 70.0f, 90.0f);
            if (func_boss_80024568((Struct8002450C *) sp78, 1U, 50.0f, 70.0f, 90.0f) != 0) {
                gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
                M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        }
        break;
    case 0x13:                                      /* switch 1 */
    case 0x1A:                                      /* switch 1 */
    case 0x1B:                                      /* switch 1 */
    case 0x2F:                                      /* switch 1 */
        temp_t7_1066 = temp_s0_459->control_state_progress;
        switch (temp_t7_1066) {                     /* switch 5 */
        case 0:                                     /* switch 5 */
            temp_a2_1077 = M2C_FIELD(sp78, s16 *, 0x10);
            if (temp_a2_1077 >= -0x3FFF) {
                M2C_FIELD(sp78, s16 *, 0x10) = (s16) (temp_a2_1077 - 0x190);
                if (gCurrentActorPointer->unk70 == -1) {
                    func_global_asm_80604CBC(gCurrentActorPointer, 0x1F0, 1U, 1U, 1U, 0xFFU, 1.0f, 0);
                }
            } else {
                if (var_v0_461 == 0x2F) {
                    playActorAnimation(temp_s0_459, 0x268);
                }
                func_global_asm_80605314(temp_s0_459, 1U);
                gCurrentActorPointer->control_state_progress = 1;
                D_global_asm_807FDC90->unk2E = 0;
                gCurrentActorPointer->unkB8 = 0.0f;
            }
            temp_a2_1125 = M2C_FIELD(sp78, s16 *, 0x10);
            M2C_FIELD(sp78, s16 *, 0x12) = temp_a2_1125;
            func_boss_80024524(2U, temp_a2_1125);
            func_boss_80024524(3U, M2C_FIELD(sp78, s16 *, 0x12));
            break;
        case 1:                                     /* switch 5 */
            if (var_v0_461 == 0x2F) {
                var_a3_1142 = 0xA;
            } else {
                var_a3_1142 = 4;
            }
            D_global_asm_807FDC90->unk2E += var_a3_1142;
            var_v0_1154 = D_global_asm_807FDC90->unk2E;
            if (var_v0_1154 >= 0x12D) {
                D_global_asm_807FDC90->unk2E = 0x12C;
                var_v0_1154 = D_global_asm_807FDC90->unk2E;
            }
            gCurrentActorPointer->y_velocity = (f32) var_v0_1154;
            func_boss_800253AC();
            sp6E = 1;
            func_global_asm_8072AB74(0x45U, 510.0f, 480.0f, 0x292U, 0.0f);
            var_f0_1179 = gCurrentActorPointer->distance_from_floor;
            if (var_f0_1179 > 30.0f) {
                gCurrentActorPointer->unkB8 = 100.0f;
                var_f0_1179 = gCurrentActorPointer->distance_from_floor;
            }
            if (var_f0_1179 > 150.0f) {
                gCurrentActorPointer->control_state_progress = 2;
            }
            break;
        case 2:                                     /* switch 5 */
            func_global_asm_8072AB74(0x45U, 510.0f, 480.0f, 0x292U, 0.0f);
            if (object_timer & 8) {
                func_boss_800253AC();
                sp6E = 1;
                gCurrentActorPointer->y_velocity = 100.0f;
            }
            if ((is_cutscene_active != 1) || (func_global_asm_80629148() != 0)) {
                if (gCurrentActorPointer->control_state == 0x2F) {
                    gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
                    M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
                    gCurrentActorPointer->control_state_progress = 0;
                } else {
                    gCurrentActorPointer->control_state_progress = 3;
                }
            }
            break;
        case 3:                                     /* switch 5 */
            func_global_asm_8072AB74(0x45U, 510.0f, 480.0f, 0x292U, 0.0f);
            if (gCurrentActorPointer->unk6A & 1) {
                func_global_asm_80691830(0xB8, 0.14f, 0x64U, 0xFFU, 0x96U, 7U, 1.04f, 40.0f, 8.0f, 600.0f);
                playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x221, 0xC8U, 0x7F, 1U, 0U, 0.3f, 0U);
                func_global_asm_80613C48(gLastSpawnedActor, 0x4F9, 0.0f, 0.0f);
                func_global_asm_80614D00(gLastSpawnedActor, 0.5f, 0.0f);
                playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x24A, 0xFFU, 0x7F, 1U, 0x1EU, 0.3f, 0U);
                playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x36, 0xFFU, 0x7F, 1U, 0x1EU, 0.3f, 0U);
                gCurrentActorPointer->control_state_progress = 4;
                D_global_asm_807FDC90->unk2C = 0x3C;
            }
            break;
        case 4:                                     /* switch 5 */
            temp_v1_1365 = D_global_asm_807FDC90;
            var_a0_1368 = temp_v1_1365->unk2C;
            if ((var_a0_1368 == 0x28) || (var_a0_1368 == 0x32)) {
                playSoundAtPosition(temp_s0_459->position.f[0], temp_s0_459->position.f[1], temp_s0_459->position.f[2], 0x1C1, 0xB4U, 0x7F, 1U, 0x1EU, 0.3f, 0U);
                var_a0_1368 = D_global_asm_807FDC90->unk2C;
            }
            if (var_a0_1368 != 0) {
                temp_v1_1365->unk2C = var_a0_1368 - 1;
            } else {
                gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
                M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        }
        break;
    case 0x2C:                                      /* switch 1 */
        temp_a2_1417 = M2C_FIELD(sp78, s16 *, 0x10);
        temp_v0_1418 = M2C_FIELD(sp78, s16 *, 0x12);
        M2C_FIELD(sp78, s16 *, 0x10) = (s16) (s32) (((f64) -temp_a2_1417 * 0.1) + (f64) temp_a2_1417);
        M2C_FIELD(sp78, s16 *, 0x12) = (s16) (s32) (((f64) -temp_v0_1418 * 0.1) + (f64) temp_v0_1418);
        func_boss_80024524(3U, M2C_FIELD(sp78, s16 *, 0x12));
        func_boss_80024524(2U, M2C_FIELD(sp78, s16 *, 0x10));
        /* fallthrough */
    case 0x2B:                                      /* switch 1 */
        temp_a3_1451 = temp_s0_459->control_state_progress;
        switch (temp_a3_1451) {                     /* switch 6; irregular */
        case 0:                                     /* switch 6 */
            func_global_asm_8068842C(temp_s0_459, 1, 1);
            gCurrentActorPointer->control_state_progress = 2;
            playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x3A, 0xFFU, 0x7F, 1U, 0x1EU, 0.3f, 0U);
            break;
        case 2:                                     /* switch 6 */
        case 3:                                     /* switch 6 */
            if (temp_s0_459->control_state == 0x2B) {
                var_a3_1499 = D_boss_80035980;
            } else {
                var_a3_1499 = D_boss_80035984;
            }
            func_boss_800251A0((s32) temp_s1_246, (Struct8002450C *) sp78, sp74, var_a3_1499);
            break;
        case 4:                                     /* switch 6 */
            temp_s0_459->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
            M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
            gCurrentActorPointer->control_state_progress = 0;
            break;
        }
        break;
    case 0x2A:                                      /* switch 1 */
        temp_a3_1520 = temp_s0_459->control_state_progress;
        switch (temp_a3_1520) {                     /* switch 7; irregular */
        case 0:                                     /* switch 7 */
            playActorAnimation(temp_s0_459, 0x257);
            gCurrentActorPointer->control_state_progress = 1;
            break;
        case 2:                                     /* switch 7 */
            temp_s0_459->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
            M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
            gCurrentActorPointer->control_state_progress = 0;
            break;
        }
        break;
    case 0x11:                                      /* switch 1 */
    case 0x57:                                      /* switch 1 */
        temp_t2_1550 = temp_s0_459->control_state_progress;
        switch (temp_t2_1550) {                     /* switch 8 */
        case 0:                                     /* switch 8 */
            if (var_v0_461 == 0x57) {
                var_a3_1564 = 0x258;
            } else {
                var_a3_1564 = 0x259;
            }
            playActorAnimation(temp_s0_459, var_a3_1564);
            gCurrentActorPointer->control_state_progress = 1;
            var_v0_461 = gCurrentActorPointer->control_state;
            /* fallthrough */
        case 1:                                     /* switch 8 */
            if (var_v0_461 == 0x57) {
                var_a3_1580 = 0x210;
            } else {
                var_a3_1580 = 0x212;
            }
            func_global_asm_8072AB74(0x45U, D_global_asm_807FDC94->position.f[0], D_global_asm_807FDC94->position.f[2], var_a3_1580, 0.0f);
            break;
        case 2:                                     /* switch 8 */
            func_global_asm_8072AB74(0x45U, D_global_asm_807FDC94->position.f[0], D_global_asm_807FDC94->position.f[2], 0x212U, 0.0f);
            break;
        case 3:                                     /* switch 8 */
            if (var_v0_461 == 0x11) {
                func_global_asm_80661520(temp_s0_459->position.f[0], temp_s0_459->position.f[2], 20.0f, 2.0f, 8.0f, 400.0f);
            }
            func_global_asm_8061F0B0(D_global_asm_807F5D10, 5U, 0x14U);
            break;
        case 5:                                     /* switch 8 */
            temp_s0_459->unkB8 = 0.0f;
            gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
            M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
            gCurrentActorPointer->control_state_progress = 0;
            break;
        }
        break;
    case 0x30:                                      /* switch 1 */
        func_global_asm_8072AB74(0x45U, 510.0f, 480.0f, 0x292U, 0.0f);
        if (object_timer & 8) {
            func_boss_800253AC();
            sp6E = 1;
            gCurrentActorPointer->y_velocity = 100.0f;
        }
        temp_t6_1667 = gCurrentActorPointer->control_state_progress;
        switch (temp_t6_1667) {                     /* switch 9 */
        case 0:                                     /* switch 9 */
            temp_v0_1677 = M2C_FIELD(temp_s1_246, u8 *, 0x15);
            temp_t3_1682 = *(temp_v0_1677 + sp74);
            M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (temp_v0_1677 + 1);
            M2C_FIELD(temp_s1_246, u8 *, 0x18) = temp_t3_1682;
            M2C_FIELD(temp_s1_246, u8 *, 0x19) = temp_t3_1682;
            gCurrentActorPointer->control_state_progress = 1;
            playActorAnimation(gCurrentActorPointer, 0x269);
            break;
        case 2:                                     /* switch 9 */
            func_global_asm_80690814(gCurrentActorPointer, 5);
            func_global_asm_8069084C(0x1E, 5, 1.2f, gCurrentActorPointer->y_rotation, 600.0f, 300.0f, gCurrentActorPointer);
            playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0xF6, 0xFFU, 0x7F, 1U, 0x1EU, 0.3f, 0U);
            func_global_asm_8068581C(gCurrentActorPointer, 5, 2.0f, 0.0f, 0.0f, 0.0f, -0x50);
            temp_v0_1739 = M2C_FIELD(temp_s1_246, u8 *, 0x19);
            if (temp_v0_1739 != 0) {
                M2C_FIELD(temp_s1_246, u8 *, 0x19) = (u8) (temp_v0_1739 - 1);
                gCurrentActorPointer->control_state_progress = 1;
            } else {
                playActorAnimation(gCurrentActorPointer, 0);
                func_global_asm_80613C48(gCurrentActorPointer, 0x3A8, 0.0f, 10.0f);
                gCurrentActorPointer->control_state_progress = 3;
                D_global_asm_807FDC90->unk2C = 0x1E;
            }
            break;
        case 3:                                     /* switch 9 */
            temp_a0_1770 = D_global_asm_807FDC90->unk2C;
            if (temp_a0_1770 != 0) {
                D_global_asm_807FDC90->unk2C = temp_a0_1770 - 1;
            } else {
                gCurrentActorPointer->control_state_progress = 4;
            }
            break;
        case 4:                                     /* switch 9 */
            sp48 = rand();
            func_global_asm_806907F0((f32) ((s32) (sp48 >> 0xF) % 20) + D_global_asm_807FDC94->position.f[0], D_global_asm_807FDC94->position.f[1] + 400.0f, (f32) ((s32) (rand() >> 0xF) % 20) + D_global_asm_807FDC94->position.f[2]);
            func_global_asm_80690A28(0x1E, 0xA, 1.2f, D_global_asm_807FDC94->position.f[0], D_global_asm_807FDC94->position.f[1], D_global_asm_807FDC94->position.f[2], 600.0f, gCurrentActorPointer);
            D_global_asm_807FDC90->unk2C = 0x14;
            gCurrentActorPointer->control_state_progress = 5;
            /* fallthrough */
        case 5:                                     /* switch 9 */
            temp_v1_1857 = D_global_asm_807FDC90;
            var_a0_1860 = temp_v1_1857->unk2C;
            if (var_a0_1860 == 0xF) {
                playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0xF4, 0xFFU, 0x7F, 1U, 0x1EU, 0.3f, 0U);
                var_a0_1860 = D_global_asm_807FDC90->unk2C;
            }
            if (var_a0_1860 != 0) {
                temp_v1_1857->unk2C = var_a0_1860 - 1;
            } else {
                temp_t4_1889 = M2C_FIELD(temp_s1_246, u8 *, 0x18) - 1;
                M2C_FIELD(temp_s1_246, u8 *, 0x18) = temp_t4_1889;
                if (temp_t4_1889 & 0xFF) {
                    gCurrentActorPointer->control_state_progress = 4;
                } else {
                    gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
                    M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
                    gCurrentActorPointer->control_state_progress = 0;
                }
            }
            break;
        }
        break;
    case 0x46:                                      /* switch 1 */
        temp_t7_1913 = temp_s0_459->control_state_progress;
        switch (temp_t7_1913) {                     /* switch 10 */
        case 0:                                     /* switch 10 */
            temp_v0_1925 = M2C_FIELD(temp_s1_246, u8 *, 0x15);
            M2C_FIELD(temp_s1_246, u16 *, 0x12) = (u16) (M2C_FIELD(temp_s1_246, u16 *, 0x12) | 1);
            temp_t1_1930 = temp_v0_1925 + 1;
            temp_v0_1931 = temp_t1_1930 & 0xFF;
            M2C_FIELD(temp_s1_246, u8 *, 0x15) = temp_t1_1930;
            M2C_FIELD(temp_s1_246, u8 *, 0x18) = (u8) *(temp_v0_1925 + sp74);
            M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (temp_v0_1931 + 1);
            M2C_FIELD(temp_s1_246, u8 *, 0x19) = (u8) *(temp_v0_1931 + sp74);
            gCurrentActorPointer->control_state_progress = 1;
            /* fallthrough */
        case 1:                                     /* switch 10 */
            D_global_asm_807FDC90->unk2C = (s16) M2C_FIELD(temp_s1_246, u8 *, 0x19);
            if (!(M2C_FIELD(temp_s1_246, u16 *, 0x12) & 1) && (M2C_FIELD(temp_s1_246, u8 *, 0x14) != 0)) {
                D_global_asm_807FDC90->unk2C = 0;
                M2C_FIELD(temp_s1_246, u8 *, 0x18) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x18) + 1);
            }
            gCurrentActorPointer->control_state_progress = 2;
            /* fallthrough */
        case 2:                                     /* switch 10 */
            if (D_global_asm_807FDC90->unk2C != 0) {
                func_boss_80024EAC();
                D_global_asm_807FDC90->unk2C -= 1;
            } else {
                if (sp6F == 1) {
                    var_a3_1985 = 0x25D;
                } else {
                    var_a3_1985 = 0x25E;
                }
                playActorAnimation(gCurrentActorPointer, var_a3_1985);
                gCurrentActorPointer->control_state_progress = 3;
            }
            break;
        case 4:                                     /* switch 10 */
            sp40 = (s32) sp6F;
            func_global_asm_80690814(temp_s0_459, (s32) sp6F);
            func_global_asm_80690AB0(gCurrentActorPointer->y_rotation, 0x320, 0x1E, 1, 0.7f, D_global_asm_807FDC94->position.f[0], D_global_asm_807FDC94->position.f[1] + 5.0f, D_global_asm_807FDC94->position.f[2], (f32) ((M2C_FIELD(temp_s1_246, u8 *, 0x14) * 0x50) + 0x1F4), gCurrentActorPointer);
            playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x18, 0xFFU, 0x7F, 1U, 0x1EU, 0.3f, 0U);
            func_global_asm_8068581C(gCurrentActorPointer, unksp42, 2.0f, 0.0f, 0.0f, 0.0f, -0x50);
            M2C_FIELD(temp_s1_246, u16 *, 0x12) = (u16) (M2C_FIELD(temp_s1_246, u16 *, 0x12) ^ 1);
            gCurrentActorPointer->control_state_progress = 5;
            break;
        case 6:                                     /* switch 10 */
            temp_v0_2070 = M2C_FIELD(temp_s1_246, u8 *, 0x18);
            if (temp_v0_2070 != 0) {
                M2C_FIELD(temp_s1_246, u8 *, 0x18) = (u8) (temp_v0_2070 - 1);
                gCurrentActorPointer->control_state_progress = 1;
            } else {
                temp_s0_459->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
                M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        }
        break;
    case 0x48:                                      /* switch 1 */
        temp_a3_2093 = temp_s0_459->control_state_progress;
        switch (temp_a3_2093) {                     /* switch 11; irregular */
        case 0:                                     /* switch 11 */
            temp_s0_459->unk138 = -1U;
            func_boss_80025364();
            D_global_asm_807FDC90->unk2C = (s16) *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
            M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
            if (func_global_asm_8061CB50() != 0) {
                playActorAnimation(gCurrentActorPointer, 0x267);
            } else {
                playActorAnimation(gCurrentActorPointer, 0x261);
            }
            gCurrentActorPointer->control_state_progress = 1;
            /* fallthrough */
        case 1:                                     /* switch 11 */
            temp_a0_2133 = D_global_asm_807FDC90->unk2C;
            if (temp_a0_2133 != 0) {
                D_global_asm_807FDC90->unk2C = temp_a0_2133 - 1;
            } else {
                func_boss_8002531C();
                gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
                M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        }
        break;
    case 0x4D:                                      /* switch 1 */
        temp_a3_2156 = temp_s0_459->control_state_progress;
        switch (temp_a3_2156) {                     /* switch 12; irregular */
        case 0:                                     /* switch 12 */
            func_global_asm_80629174();
            func_global_asm_8072AB74(0x4DU, 0.0f, 0.0f, 0x12U, 0.0f);
            break;
        case 1:                                     /* switch 12 */
            func_global_asm_8072AB74(0x4DU, 0.0f, 0.0f, 0x12U, 0.0f);
            func_global_asm_8068780C(0xDU, 0x16U, 0x17U, 0x1CU);
            break;
        case 2:                                     /* switch 12 */
            if (func_global_asm_80629148() != 0) {
                playActorAnimation(gCurrentActorPointer, 0x263);
                gCurrentActorPointer->control_state_progress = 3;
            }
            func_global_asm_8068780C(0xDU, 0x16U, 0x17U, 0x1CU);
            func_global_asm_8068780C(9U, 0xBU, 0xCU, 0xCU);
            break;
        case 3:                                     /* switch 12 */
            func_global_asm_8068581C(gCurrentActorPointer, (s16) (((s32) ((s32) (rand() >> 0xF) % 32767) % 20) + 9), 2.0f, 0.0f, 0.0f, 0.0f, -0x50);
            if (func_global_asm_80629148() != 0) {
                gCurrentActorPointer->unk138 = -1U;
                gCurrentActorPointer->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
                M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
                gCurrentActorPointer->control_state_progress = 0;
                D_global_asm_80750190 = 0;
            }
            break;
        }
        break;
    case 0x26:                                      /* switch 1 */
        temp_a3_2264 = temp_s0_459->control_state_progress;
        switch (temp_a3_2264) {                     /* switch 13; irregular */
        case 0:                                     /* switch 13 */
            func_boss_80027840((u8 *) D_boss_80035CB8);
            gCurrentActorPointer->control_state_progress = 1;
            /* fallthrough */
        case 1:                                     /* switch 13 */
            func_global_asm_8072AB74(0x42U, (f32) D_global_asm_807FDC90->unkA, (f32) D_global_asm_807FDC90->unkE, 0x290U, 0.0f);
            if (object_timer & 8) {
                func_boss_800253AC();
                sp6E = 1;
                gCurrentActorPointer->y_velocity = 100.0f;
            }
            if (func_global_asm_8072D13C(gCurrentActorPointer->control_state, 0) != 0) {
                gCurrentActorPointer->control_state_progress = 2;
            }
            break;
        case 2:                                     /* switch 13 */
            temp_s0_459->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
            M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
            gCurrentActorPointer->control_state_progress = 0;
            break;
        }
        break;
    case 0x43:                                      /* switch 1 */
    case 0x44:                                      /* switch 1 */
        temp_a3_2337 = temp_s0_459->control_state_progress;
        switch (temp_a3_2337) {                     /* switch 14; irregular */
        case 0:                                     /* switch 14 */
            var_a1_2348 = 0x25B;
            if (var_v0_461 == 0x44) {
                var_a1_2348 = 0x25C;
            }
            playActorAnimation(temp_s0_459, var_a1_2348);
            gCurrentActorPointer->control_state_progress = 1;
            break;
        case 2:                                     /* switch 14 */
            if (var_v0_461 == 0x44) {
                func_global_asm_80661520(temp_s0_459->position.f[0], temp_s0_459->position.f[2], 20.0f, 2.0f, 8.0f, 400.0f);
                playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x36, 0xFFU, 0x7F, 1U, 0x1EU, 0.3f, 0U);
            }
            temp_s0_459->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
            M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
            gCurrentActorPointer->control_state_progress = 0;
            break;
        }
        break;
    case 0x47:                                      /* switch 1 */
        temp_t3_2406 = temp_s0_459->control_state_progress;
        switch (temp_t3_2406) {                     /* switch 15 */
        case 2:                                     /* switch 15 */
        case 4:                                     /* switch 15 */
            break;
        case 0:                                     /* switch 15 */
            playActorAnimation(temp_s0_459, 0x26A);
            gCurrentActorPointer->control_state_progress = 1;
            /* fallthrough */
        case 1:                                     /* switch 15 */
            func_global_asm_8072AB74(0x45U, D_global_asm_807FDC94->position.f[0], D_global_asm_807FDC94->position.f[2], 0x292U, 0.0f);
            if (gCurrentActorPointer->unk6A & 1) {
                playActorAnimation(gCurrentActorPointer, 0x26B);
                gCurrentActorPointer->control_state_progress = 2;
            }
            break;
        case 3:                                     /* switch 15 */
            func_global_asm_80690814(temp_s0_459, 5);
            func_global_asm_80690A28(0x59, 1, 1.5f, gPlayerPointer->position.f[0], gPlayerPointer->position.f[1] + 2.0f, gPlayerPointer->position.f[2], 300.0f, gCurrentActorPointer);
            playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x128, 0xFFU, 0x7F, 1U, 0x1EU, 0.3f, 0U);
            playSoundAtPosition(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[1], gCurrentActorPointer->position.f[2], 0x188, 0xFFU, 0x7F, 1U, 0x1EU, 0.3f, 0U);
            gCurrentActorPointer->control_state_progress = 4;
            break;
        default:                                    /* switch 15 */
            temp_s0_459->control_state = *(M2C_FIELD(temp_s1_246, u8 *, 0x15) + sp74);
            M2C_FIELD(temp_s1_246, u8 *, 0x15) = (u8) (M2C_FIELD(temp_s1_246, u8 *, 0x15) + 1);
            gCurrentActorPointer->control_state_progress = 0;
            break;
        }
        break;
    case 0x23:                                      /* switch 1 */
    case 0x42:                                      /* switch 1 */
        if (temp_s0_459->animation_state->unk0->unk10 != 0x39A) {
            playActorAnimation(temp_s0_459, 0x256);
        }
        /* fallthrough */
    default:                                        /* switch 1 */
        func_boss_80027BA8(sp74, 0x10, 0);
        break;
    }
    if (sp6E != 0) {
        var_v0_2544 = temp_s0_459->unk70;
        if ((var_v0_2544 != -1) && (*(&D_global_asm_80770710 + (*(&D_global_asm_80770628 + (var_v0_2544 * 2)) * 2)) != 0x114)) {
            func_global_asm_80605314(temp_s0_459, 1U);
            var_v0_2544 = gCurrentActorPointer->unk70;
        }
        if (var_v0_2544 == -1) {
            func_global_asm_80604CBC(temp_s0_459, 0x114, 1U, 1U, 1U, 0xFFU, 0.5f, 0);
        }
    } else {
        temp_v0_2582 = temp_s0_459->unk70;
        if ((temp_v0_2582 != -1) && (*(&D_global_asm_80770710 + (*(&D_global_asm_80770628 + (temp_v0_2582 * 2)) * 2)) == 0x114)) {
            func_global_asm_80605314(temp_s0_459, 1U);
        }
    }
    func_global_asm_8072A450();
    renderActor(gCurrentActorPointer, 0U);
}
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
