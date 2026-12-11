#include "common.h"

// .rodata
static const s32 D_boss_80036C10[] = {
    0x4F230825,
    0x06325000
};
static const s32 D_boss_80036C18[] = {
    0x4F230A25,
    0x052D5000
};
static const s32 D_boss_80036C20[] = {
    0x4F230B25,
    0x04285000
};
static const s32 D_boss_80036C28[] = {
    0x4F230C28,
    0x04055000
};
static const s32 D_boss_80036C30[] = {
    0x5F0A5429,
    0xFB544F23,
    0x0E280401,
    0x50000000
};

const f32 D_boss_80036C40[] = {
    0.8f,
    0.9f,
    1.0f,
    1.1f,
    1.2f,
    0.0f // TODO: Is this just padding?
};

// .data
typedef struct {
    u8 unk0[4];
} Struct80035B80;

static Struct80035B80 D_boss_80035B80 = {{0x05, 0x06, 0x09, 0x0A}};

void *D_boss_80035B84[5] = {
    D_boss_80036C10,
    D_boss_80036C18,
    D_boss_80036C20,
    D_boss_80036C28,
    D_boss_80036C30,
};

u16 D_boss_80035B98[32] = {
    0x000F,
    0x00F0,
    0x0F00,
    0xF000,
    0x1111,
    0x2222,
    0x4444,
    0x8888,
    0x0001,
    0x0012,
    0x0124,
    0x1248,
    0x2480,
    0x4800,
    0x8000,
    0x0000,
    0x0001,
    0x0002,
    0x0004,
    0x0008,
    0x0080,
    0x0040,
    0x0020,
    0x0010,
    0x0100,
    0x0200,
    0x0400,
    0x0800,
    0x8000,
    0x4000,
    0x2000,
    0x1000,
};

u8 D_boss_80035BD8[4] = {0x09, 0x0A, 0x0E, 0x00};

static u8 D_boss_80035BDC[8] = {0x10, 0x12, 0x15, 0x17, 0x18, 0x1A, 0x1D, 0x1F};

static u8 D_boss_80035BE4[8] = {0x11, 0x13, 0x14, 0x16, 0x19, 0x1B, 0x1C, 0x1E};

u8 D_boss_80035BEC[4 * 4] = {
    0, 1, 0, 1,
    1, 0, 1, 0,
    0, 1, 0, 1,
    1, 0, 1, 0,
};

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    u8 unkA[0x14 - 0xA];
    u8 phase;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    u8 actions_remaining;
    u8 action_type;
} MadJackFightData;

typedef struct {
    u8 current;
    u8 next;
} MadJackPosData_0;

typedef struct {
    MadJackPosData_0 jack;
    MadJackPosData_0 kong;
    u8 white_switch_position;
    u8 blue_switch_position;
    u8 unk6;
} MadJackPosData;

u8 func_boss_800330D0(MadJackFightData *arg0, MadJackPosData *arg1) {
    s32 closest;
    s32 distances[0x10];
    s8 temp_a2;
    s8 temp_a3;
    u8 squareIndex;
    u8 var_t2;
    u8 var_t4;
    Struct80035B80 tmp;

    var_t2 = arg1->jack.current;
    closest = 9999999;
    var_t4 = var_t2;
    for (squareIndex = 0; squareIndex < 0x10; squareIndex++) {
        distances[squareIndex] = SQ(D_global_asm_807FDCA0->unk14[squareIndex].unk0 - gPlayerPointer->x_position) + SQ(D_global_asm_807FDCA0->unk14[squareIndex].unk4 - gPlayerPointer->z_position);
        if (distances[squareIndex] < closest) {
            closest = distances[squareIndex];
            arg1->kong.next = squareIndex;
        }
    }
    if (gPlayerPointer->y_position < (gCurrentActorPointer->y_position - 10.0f)) {
        tmp = D_boss_80035B80;
        return tmp.unk0[(rand() >> 0xF) % 4];
    }
    temp_a2 = (arg1->jack.current / 4) - (arg1->kong.next / 4);
    temp_a3 = (arg1->jack.current % 4) - (arg1->kong.next % 4);
    if (temp_a2 > 0) {
        var_t2 -= 4;
    } else if (temp_a2 < 0) {
        var_t2 += 4;
    } else if (temp_a3 > 0) {
        var_t2 -= 1;
    } else if (temp_a3 < 0) {
        var_t2++;
    }
    if (arg0->phase >= 3) {
        return var_t2;
    }
    if ((var_t2 == arg1->kong.current) || ((var_t2 == var_t4))) {
        if (temp_a2 || (var_t2 == var_t4)) {
            if ((distances[(var_t4 - 1) & 0xF] < distances[(var_t4 + 1) & 0xF]) && (var_t4 & 3)) {
                var_t4--;
            } else if ((distances[(var_t4 + 1) & 0xF] < distances[(var_t4 - 1) & 0xF]) && ((var_t4 & 3) != 3)) {
                var_t4++;
            }
        }
        if ((!temp_a2 && temp_a3) || (var_t2 == var_t4)) {
            if ((distances[(var_t4 - 4) & 0xF] < distances[(var_t4 + 4) & 0xF]) && (var_t4 >= 4)) {
                var_t4 -= 4;
            } else if ((distances[(var_t4 + 4) & 0xF] < distances[(var_t4 - 4) & 0xF]) && (var_t4 < 0xC)) {
                var_t4 += 4;
            }
        }
        return var_t4;
    }
    return var_t2;
}

void func_boss_8003340C(MadJackPosData *arg0) {
    if ((gCurrentActorPointer->animation_state->unk64 != 0x223) && (arg0->jack.next == arg0->kong.next)) {
        playActorAnimation(gCurrentActorPointer, 0x223);
        func_global_asm_80614D90(gCurrentActorPointer);
        return;
    }
    if ((gCurrentActorPointer->animation_state->unk64 != 0x224) && (arg0->jack.next != arg0->kong.next)) {
        playActorAnimation(gCurrentActorPointer, 0x224);
        func_global_asm_80614D90(gCurrentActorPointer);
    }
}

void func_boss_800334A4(MadJackPosData *arg0, f32 arg1) {
    f32 temp_f2;

    temp_f2 = func_global_asm_80612794(((f32)(1.0 - MIN(1.0, gCurrentActorPointer->animation_state->unk0->unk4 * arg1)) * 1024.0f) + 3072.0f) + 1.0;
    gCurrentActorPointer->x_position = D_global_asm_807FDCA0->unk14[arg0->jack.next].unk0 + ((D_global_asm_807FDCA0->unk14[arg0->jack.current].unk0 - D_global_asm_807FDCA0->unk14[arg0->jack.next].unk0) * temp_f2);
    gCurrentActorPointer->z_position = D_global_asm_807FDCA0->unk14[arg0->jack.next].unk4 + ((D_global_asm_807FDCA0->unk14[arg0->jack.current].unk4 - D_global_asm_807FDCA0->unk14[arg0->jack.next].unk4) * temp_f2);
    gCurrentActorPointer->y_rotation = func_global_asm_806CC190(gCurrentActorPointer->y_rotation, func_global_asm_80665DE0(D_global_asm_807FDCA0->unk14[arg0->jack.next].unk0, D_global_asm_807FDCA0->unk14[arg0->jack.next].unk4, D_global_asm_807FDCA0->unk14[arg0->jack.current].unk0, D_global_asm_807FDCA0->unk14[arg0->jack.current].unk4), 10.0f);
}

void func_boss_800336C0(void) {
    f32 scale;

    scale = gCurrentActorPointer->animation_state->scale_y / 0.15;
    func_global_asm_80714998(2);
    func_global_asm_8071498C(func_global_asm_8071720C);
    func_global_asm_807149B8(1);
    func_global_asm_80714950(1);
    drawSpriteAtPosition(
        D_global_asm_8074E880[RandClamp(1000) % 3],
        (f64)scale,
        gCurrentActorPointer->x_position,
        gCurrentActorPointer->y_position,
        gCurrentActorPointer->z_position
    );
}

// TODO: Any cleanup possible?
void func_boss_80033784(MadJackPosData *arg0, u8 arg1) {
    s32 random;
    u8 random_copy;
    s16 temp_a1;
    u8 temp_v0;
    s32 kong_next;

    if (arg1) {
        do {
            do {
                random = rand();
                random = (random >> 0xF) % 8;
                random_copy = random;
                temp_v0 = D_boss_80035BDC[random & 0xFF];
                if (random_copy); // Shifts andi to be earlier
            } while (temp_v0 == (arg0->jack.current + 0x10));
            temp_a1 = D_boss_80035BDC[random_copy];
            if (temp_a1);
            kong_next = arg0->kong.next;
        } while (
            ((kong_next + 0x10) == temp_a1) ||
            ((kong_next + 0x0F) == temp_a1) ||
            ((kong_next + 0x11) == temp_a1) ||
            ((kong_next + 0x0C) == temp_a1) ||
            ((kong_next + 0x14) == temp_a1)
        );
        arg0->white_switch_position = temp_v0;
        do {
            do {
                random = rand();
                random = (random >> 0xF) % 8;
                random_copy = random;
                temp_v0 = D_boss_80035BE4[random & 0xFF];
                if (random_copy);
            } while (temp_v0 == (arg0->jack.current + 0x10));
            temp_a1 = D_boss_80035BE4[random_copy];
            if (temp_a1);
            kong_next = arg0->kong.next;
        } while (
            ((kong_next + 0x10) == temp_a1) ||
            ((kong_next + 0x0F) == temp_a1) ||
            ((kong_next + 0x11) == temp_a1) ||
            ((kong_next + 0x0C) == temp_a1) ||
            ((kong_next + 0x14) == temp_a1)
        );
        arg0->blue_switch_position = temp_v0;
    }
    if (arg0->white_switch_position != 0) {
        func_global_asm_8063DA40(arg0->white_switch_position, arg1);
    }
    if (arg0->blue_switch_position != 0) {
        func_global_asm_8063DA40(arg0->blue_switch_position, arg1);
    }
    if (!arg1) {
        arg0->white_switch_position = 0U;
        arg0->blue_switch_position = 0U;
    }
}

void func_boss_8003392C(MadJackPosData *arg0) {
    func_global_asm_80690814(gCurrentActorPointer, 1);
    func_global_asm_80690A28(0x2C, 2, gCurrentActorPointer->animation_state->scale_y, D_global_asm_807FDCA0->unk14[arg0->kong.next].unk0, D_global_asm_807FDCA0->unk14[arg0->kong.next].unk2, D_global_asm_807FDCA0->unk14[arg0->kong.next].unk4, 1200.0f, gCurrentActorPointer);
}

u8 func_boss_800339D8(MadJackFightData *arg0, u8 *arg1) {
    if ((gPlayerPointer->y_position < gCurrentActorPointer->y_position - 10.0f)) {
        if (arg0->phase < 5) {
            arg0->unk15 = arg0->unk16;
            gCurrentActorPointer->control_state = arg1[arg0->unk15++];
            gCurrentActorPointer->control_state_progress = 0;
            playActorAnimation(gCurrentActorPointer, 0);
            return TRUE;
        }
    }
    return FALSE;
}

void func_boss_80033A80(s8 arg0) {
    gCurrentActorPointer->shadow_opacity += arg0;
    if (gCurrentActorPointer->shadow_opacity < 0) {
        gCurrentActorPointer->shadow_opacity = 0;
        gCurrentActorPointer->control_state_progress++;
        return;
    }
    if (gCurrentActorPointer->shadow_opacity >= 0x100) {
        gCurrentActorPointer->shadow_opacity = 0xFF;
        gCurrentActorPointer->control_state_progress++;
    }
}

// Jumptable, 7276 bytes of code
// Mad Jack
#if !defined(NONMATCHING) || defined(NMOFF_func_boss_80033AF0)
#pragma GLOBAL_ASM("asm/nonmatchings/boss/MadJack/func_boss_80033AF0.s")
#else
// C: imported/boss/func_boss_80033AF0.c (tools/import_fn.py)
#endif

u8 func_boss_80027BA8(u8 *, s32, s32, Actor**);
u8 func_boss_800330D0(MadJackFightData *, MadJackPosData *);
void func_global_asm_8072A450(void);
extern u8 D_80036DD0[];
extern s16 D_807502DC;
extern f32 D_807502F0;
extern u8 D_global_asm_807FBB85;
extern u8 D_global_asm_807FBDC4;

// Issues starting at the first switch case (0x1E) statement. V good progress otherwise
/*
void func_boss_80033AF0(void) {
    MadJackPosData *pos_data;
    u8 *phase_sequence;
    u8 has_fallen;
    u8 pad[3];
    u8 sp7F;
    f32 x;
    f32 y;
    f32 z;
    f32 red_mult;
    f32 green_mult;
    f32 blue_mult;
    s16 i;
    u8 temp_s0;
    s32 j;
    s32 unk_0;
    u8 csp;
    u8 fight_16;
    u8 phase_seq_val;
    u8 square;
    u8 white_square;
    u8 blue_square;
    u8 red;
    u8 green;
    u8 blue;
    MadJackFightData *fight_data;
    Struct807FDCA0_unk14 *current_pillar;

    fight_data = gCurrentActorPointer->unk178;
    pos_data = (MadJackPosData *)gCurrentActorPointer->unk17C;
    phase_sequence = D_boss_80035B84[fight_data->phase];
    has_fallen = gPlayerPointer->y_position < (gCurrentActorPointer->y_position - 10.0f) ? 1 : 0;
    sp7F = 0;
    initializeCharacterSpawnerActor();
    func_global_asm_8067ACB4(gCurrentActorPointer);
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        gCurrentActorPointer->unkCC = 1;
        gCurrentActorPointer->noclip_byte = 0x24;
        if (isFlagSet(TEMPFLAG_FACTORY_JACK_INTRO, 2U) != 0) {
            playActorAnimation(gCurrentActorPointer, 0x226);
            playCutscene(gCurrentActorPointer, 0x14, 1);
            pos_data->jack.current = 9U;
            pos_data->kong.current = 5U;
            gCurrentActorPointer->control_state = 0x20;
            gCurrentActorPointer->control_state_progress = 0;
            gCurrentActorPointer->control_state_progress = 0xB;
            gCurrentActorPointer->locked_to_pad = 0;
        } else {
            gCurrentActorPointer->unk146 = 0;
            D_global_asm_807FDC90->unk30 = gCurrentActorPointer->animation_state->scale[1];
            func_global_asm_807248B0(gCurrentActorPointer, D_global_asm_807FDC90->unk30 * 0.333);
            gCurrentActorPointer->control_state = 0x1E;
            gCurrentActorPointer->control_state_progress = 0;
            gCurrentActorPointer->y_position += 650.0f;
            gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
            pos_data->jack.current = 0xFU;
        }
        gCurrentActorPointer->unk6A &= 0xFFFE;
        gCurrentActorPointer->y_acceleration = D_807502F0;
        gCurrentActorPointer->terminal_velocity = D_807502DC;
    }
    if (fight_data->phase < 2) {
        if (pos_data->white_switch_position != 0) {
            white_square = pos_data->white_switch_position - 0x10;
            blue_square = pos_data->blue_switch_position - 0x10;
            red = D_boss_80035BEC[white_square] ? 0x46 : 0xFF;
            green = D_boss_80035BEC[white_square] ? 0xA0 : 0xFF;
            if (white_square != pos_data->kong.next) {
                func_global_asm_80659610(0x1388);
                createLight(
                    D_global_asm_807FDCA0->unk14[white_square].unk0, 
                    D_global_asm_807FDCA0->unk14[white_square].unk2 - 0x32,
                    D_global_asm_807FDCA0->unk14[white_square].unk4,
                    0.0f, 0.0f, 0.0f, 240.0f, 0U,
                    red, green, 0xFFU);
            }
            if (blue_square != pos_data->kong.next) {
                func_global_asm_80659610(0x1388);
                createLight(
                    D_global_asm_807FDCA0->unk14[blue_square].unk0,
                    D_global_asm_807FDCA0->unk14[blue_square].unk2 - 0x32,
                    D_global_asm_807FDCA0->unk14[blue_square].unk4,
                    0.0f, 0.0f, 0.0f, 240.0f, 0U,
                    red, green, 0xFFU);
            }
        }
    }
    if (((gCurrentActorPointer->control_state == 0x27) && (fight_data->phase == 4)) || ((D_global_asm_807FBB85 != 0) && (gCurrentActorPointer->control_state != 0x37))) {
        if (gPlayerPointer->control_state == 0x36) {
            gCurrentActorPointer->control_state = 0x2B;
            gCurrentActorPointer->control_state_progress = 0;
        } else {
            playActorAnimation(gCurrentActorPointer, 0x226);
            gCurrentActorPointer->control_state = 0x37;
            gCurrentActorPointer->control_state_progress = 0;
            
        }
    }
    if ((gCurrentActorPointer->control_state == 0x23) && (gCurrentActorPointer->control_state_progress == 1) && (has_fallen == 0) && (pos_data->unk6 != 0)) {
        gCurrentActorPointer->control_state = 0x2B;
        gCurrentActorPointer->control_state_progress = 0;
    }
    switch (gCurrentActorPointer->control_state) {
    case 0x1E:
        for (i = 0; i < 0x10; i++) {
            if (D_boss_80035B98[D_global_asm_807FDC90->unk2C & 0x1F] & (1 << i)) {
                D_80036DD0[i] = 0xFA;
            }
            if (D_80036DD0[i] != 0) {
                red_mult = D_boss_80035BEC[i] ? 0.27 : 1.0;
                green_mult = D_boss_80035BEC[i] ? 0.62 : 1.0;
                func_global_asm_80659610(5000);
                current_pillar = &D_global_asm_807FDCA0->unk14[i];
                z = current_pillar->unk4;
                y = current_pillar->unk2 - 650;
                x = current_pillar->unk0;
                blue_mult = D_80036DD0[i];
                red = blue_mult * red_mult;
                green = blue_mult * green_mult;
                createLight(
                    x, y, z,
                    0.0f, 0.0f, 0.0f,
                    240.0f,
                    0.0f,
                    red, green, D_80036DD0[i]);
                D_80036DD0[i] -= 25;
            }
        }
        if (!(object_timer & 7))  D_global_asm_807FDC90->unk2C++;
        gCurrentActorPointer = gCurrentActorPointer;
        if (D_global_asm_807FBDC4 != 0) {
            gCurrentActorPointer->control_state = 0x1F;
            gCurrentActorPointer->control_state_progress = 0;
            gCurrentActorPointer = gCurrentActorPointer;
        }
        break;
    case 0x1F:
        temp_s0 = (u32) ((func_global_asm_80612794(object_timer * 0x7D) * 100.0f) + 155.0f);
        func_global_asm_80659610(0x1388);
        createLight(
            D_global_asm_807FDCA0->unk14[5].unk0, 
            D_global_asm_807FDCA0->unk14[5].unk2 - 0x28A,
            D_global_asm_807FDCA0->unk14[5].unk4,
            0.0f, 0.0f, 0.0f, 240.0f, 0U,
            temp_s0, temp_s0, temp_s0);
        if (func_global_asm_80629148() != 0) {
            playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x19C, 0x64U, 0x7F, 0U, 0U, 0.0f, 0U);
            gCurrentActorPointer->control_state = 0x20;
            gCurrentActorPointer->control_state_progress = 0;
        }
        break;
    case 0x20:
        func_global_asm_8072A450();
        gCurrentActorPointer = gCurrentActorPointer;
        csp = gCurrentActorPointer->control_state_progress;
        switch (csp) {
        case 0:
            func_global_asm_80684A00(4, 1);
            sp7F = 1;
            func_global_asm_80729E6C();
            func_global_asm_806653C0(gCurrentActorPointer, 0.0f, gCurrentActorPointer->y_velocity);
            func_global_asm_80665564(gCurrentActorPointer, 0.0f);
            gCurrentActorPointer = gCurrentActorPointer;
            if (gCurrentActorPointer->locked_to_pad == 1) {
                gCurrentActorPointer->control_state_progress++;
                break;
            }
            break;
        case 1:
            if (func_global_asm_80629148() != 0) {
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 2:
            playActorAnimation(gCurrentActorPointer, 0x225);
            func_global_asm_80614D90(gCurrentActorPointer);
            fight_data->actions_remaining = 2U;
            pos_data->kong.current = 0xFFU;
            pos_data->jack.next = D_boss_80035BD8[2 & 0xFF];
            gCurrentActorPointer->control_state_progress++;
            gCurrentActorPointer->unk6A |= 1;

        case 3:
            func_global_asm_80614D00(gCurrentActorPointer, 1.0f, 0.0f);
            gCurrentActorPointer->control_state_progress++;

        case 4:
            func_global_asm_8067ACB4(gCurrentActorPointer);
            func_global_asm_80665564(gCurrentActorPointer, 0.0f);
            func_boss_800334A4(pos_data, 0.025f);
            if (gCurrentActorPointer->animation_state->unk0->unk4 >= 40.0f) {
                gCurrentActorPointer->unk6A |= 1;
            } else {
                gCurrentActorPointer->unk6A = 0;
                func_global_asm_80684A00(4, 1);
                sp7F = 1;
            }
            break;
        case 5:
            pos_data->jack.current = pos_data->jack.next;
            if (fight_data->actions_remaining != 0) {
                pos_data->jack.next = D_boss_80035BD8[--fight_data->actions_remaining];
                gCurrentActorPointer->control_state_progress = 3;
            } else {
                playActorAnimation(gCurrentActorPointer, 0x224);
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 6:
            func_global_asm_8072E1A4(0xAU, gPlayerPointer);
            break;
        case 7:
            playActorAnimation(gCurrentActorPointer, 0x222);
            gCurrentActorPointer->control_state_progress++;

        case 8:
            if (func_global_asm_80629148() != 0) {
                gCurrentActorPointer->control_state_progress++;
                playSoundAtActorPosition(gCurrentActorPointer, 0x128, 0xFFU, 0x19, 0U);
            }
            break;
        case 9:
            if (gCurrentActorPointer->unk0->unk38 < D_global_asm_807FDC90->unk30) {
                func_global_asm_807248B0(gCurrentActorPointer, gCurrentActorPointer->unk0->unk38 * 1.01);
                func_boss_800336C0();
                sp7F = 1;
            } else {
                playActorAnimation(gCurrentActorPointer, 0x227);
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 11:
            gCurrentActorPointer->unk6A &= 0xFFFE;
            if (func_global_asm_80629148() != 0) {
                playActorAnimation(gCurrentActorPointer, 0x22C);
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 13:
            func_global_asm_80626110(D_global_asm_807F5D10, D_global_asm_807FDCA0->unk14[0x11].unk0, D_global_asm_807FDCA0->unk14[0x11].unk4);
            fight_data->phase = 0U;
            fight_data->unk15 = 0U;
            gCurrentActorPointer->control_state = phase_sequence[0];
            fight_data->unk15++;
            gCurrentActorPointer->control_state_progress = 0;
            pos_data->kong.current = 5U;
            gCurrentActorPointer = gCurrentActorPointer;
            break;
        }
        break;
    case 0x23:
        func_global_asm_8072A450();
        gCurrentActorPointer = gCurrentActorPointer;
        csp = gCurrentActorPointer->control_state_progress;
        switch (csp) {
        case 0:
            phase_seq_val = phase_sequence[fight_data->unk15++];
            fight_data->actions_remaining = phase_seq_val;
            fight_data->action_type = phase_seq_val;
            func_boss_8003340C(pos_data);
            pos_data->jack.next = func_boss_800330D0(fight_data, pos_data);
            gCurrentActorPointer->control_state_progress = 1;
            gCurrentActorPointer->unk6A |= 1;

        case 1:
            gCurrentActorPointer->control_state_progress = 2;
            func_global_asm_80614D00(gCurrentActorPointer, D_boss_80036C40[fight_data->phase], 0.0f);
            pos_data->unk6 = has_fallen;

        case 2:
            func_global_asm_8067ACB4(gCurrentActorPointer);
            func_global_asm_80665564(gCurrentActorPointer, 0.0f);
            func_boss_800334A4(pos_data, gCurrentActorPointer->animation_state->unk64 == 0x223 ? 0.02173913f : 0.041666664f);
            unk_0 = gCurrentActorPointer->animation_state->unk64 == 0x223 ? 0x35 : 0x17;
            if (unk_0 <= gCurrentActorPointer->animation_state->unk0->unk4) {
                gCurrentActorPointer->unk6A |= 1;
            } else {
                gCurrentActorPointer->unk6A = 0;
                func_global_asm_80684A00(4, 1);
                sp7F = 1;
            }
            break;
        case 3:
            pos_data->kong.current = pos_data->jack.current;
            pos_data->jack.current = pos_data->jack.next;
            if (has_fallen != 0) {
                fight_data->actions_remaining = fight_data->action_type;
            }
            if (fight_data->actions_remaining != 0) {
                pos_data->jack.next = func_boss_800330D0(fight_data, pos_data);
                fight_data->actions_remaining--;
                func_boss_8003340C(pos_data);
                gCurrentActorPointer->control_state_progress = 1;
            } else {
                gCurrentActorPointer->control_state = phase_sequence[fight_data->unk15++];
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        }
        break;
    case 0x25:
    case 0x28:
        func_global_asm_8072E1A4(0xAU, gPlayerPointer);
        if (func_boss_800339D8(fight_data, phase_sequence) != 0) {
            func_boss_80033784(pos_data, 0);
        } else if (func_global_asm_80724A20() == 0) {
            gCurrentActorPointer = gCurrentActorPointer;
            csp = gCurrentActorPointer->control_state_progress;
            switch (csp) {
            case 0:
                func_boss_80033784(pos_data, 0xA);
                fight_data->actions_remaining = phase_sequence[fight_data->unk15++] - 1;
                fight_data->action_type = phase_sequence[fight_data->unk15++];
                playActorAnimation(gCurrentActorPointer, 0x229);
                gCurrentActorPointer->control_state_progress = 1;
                break;
            case 2:
                if (gCurrentActorPointer->control_state == 0x25) {
                    playActorAnimation(gCurrentActorPointer, 0x228);
                    goto block_134;
                }
                if (!(D_global_asm_807FDC90->unk1A & 0x8000)) {
                    if (gPlayerPointer->locked_to_pad == 1) {
                        playCutscene(gCurrentActorPointer, 0xF, 1);
                        D_global_asm_807FDC90->unk1A |= 0x8000;
                        goto block_133;
                    }
                } else {
block_133:
                    playActorAnimation(gCurrentActorPointer, 0x22F);
block_134:
                    gCurrentActorPointer->control_state_progress = 3;
                }
                break;
            case 3:
                if (gCurrentActorPointer->control_state == 0x25) {
                    func_global_asm_80684A00(3, 1);
                    sp7F = 1;
                } else {
                    getBonePosition(gCurrentActorPointer, 1, &x, &y, &z);
                    x += (RandClamp(100) - 0x32);
                    y += (RandClamp(100) + 0x32);
                    z += (RandClamp(100) - 0x32);
                    func_global_asm_807149B8(1U);
                    func_global_asm_8071498C(func_global_asm_8071EDEC);
                    func_global_asm_80714950(gCurrentActorPointer);
                    drawSpriteAtPosition(&D_global_asm_8071FC58, 1.5f, x, y, z);
                    func_global_asm_80714C08(&D_global_asm_80720054, 3.0f, gCurrentActorPointer, 1, 2U);
                }
                break;
            case 4:
                if (gCurrentActorPointer->control_state == 0x25) {
                    func_global_asm_80690814(gCurrentActorPointer, 3);
                    func_global_asm_80690A28(0x3B, 1, 1.2f, gPlayerPointer->x_position, gPlayerPointer->y_position + 5.0f, gPlayerPointer->z_position, 900.0f, gCurrentActorPointer);
                } else {
                    pos_data->jack.next = func_boss_800330D0(fight_data, pos_data);
                    func_boss_8003392C(pos_data);
                }
                gCurrentActorPointer->control_state_progress = 5;
                break;
            case 6:
                if (fight_data->actions_remaining) {
                    fight_data->actions_remaining--;
                    D_global_asm_807FDC90->unk2C = (s16) fight_data->action_type;
                    gCurrentActorPointer->control_state_progress = 7;
                } else {
                    playActorAnimation(gCurrentActorPointer, 0x22D);
                    gCurrentActorPointer->control_state_progress = 8;
                }
                break;
            case 7:
                if (D_global_asm_807FDC90->unk2C) {
                    if (gPlayerPointer->control_state == 0x33) {
                        D_global_asm_807FDC90->unk2C = fight_data->action_type;
                    } else {
                        D_global_asm_807FDC90->unk2C--;
                    }
                } else {
                    gCurrentActorPointer->control_state_progress = 2;
                }
                break;
            case 9:
                func_boss_80033784(pos_data, 0);
                playActorAnimation(gCurrentActorPointer, 0x22C);
                gCurrentActorPointer->control_state_progress = 0xA;
                break;
            case 11:
                gCurrentActorPointer->control_state = phase_sequence[fight_data->unk15];
                fight_data->unk15 = (u8) (fight_data->unk15 + 1);
                gCurrentActorPointer->control_state_progress = 0;
                break;
            }
        }
        break;
    case 0x27:
        switch ((u8)gCurrentActorPointer->unk0) {
        case 0:
        case 1:
        case 2:
            func_global_asm_80697184();
            func_boss_80033784(pos_data, 0);
            playActorAnimation(gCurrentActorPointer, 0x22E);
            playCutscene(gCurrentActorPointer, 2, 1);
            func_global_asm_80687474(gCurrentActorPointer, 1.2f);
            playSoundAtPosition(gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 0x305, 0xFFU, 0x7F, 0U, 0U, 0.0f, 0U);
            gCurrentActorPointer->control_state_progress = 3;
            gCurrentActorPointer = gCurrentActorPointer;
            break;
        case 4:
            func_global_asm_8068780C(7U, 0xBU, 0x11U, 0x20U);
            func_global_asm_8068780C(0xCU, 0x10U, 0x11U, 0x20U);
            break;
        case 5:
            func_global_asm_806845B8(7U, 0x20U);
            if ((func_global_asm_80629148() != 0) || (func_global_asm_8061CB50() == 0)) {
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 6:
            if (fight_data->phase < 3) {
                playActorAnimation(gCurrentActorPointer, 0x22C);
            } else {
                gCurrentActorPointer->unk0++;
            }
            gCurrentActorPointer->control_state_progress++;
            gCurrentActorPointer = gCurrentActorPointer;
            break;
        case 8:
            func_global_asm_80629174();
            fight_data->unk15 = 0U;
            fight_data->phase++;
            gCurrentActorPointer->control_state = *D_boss_80035B84[fight_data->phase & 0xFF];
            fight_data->unk15++;
            gCurrentActorPointer->control_state_progress = 0;
            gCurrentActorPointer = gCurrentActorPointer;
            break;
        }
        break;
    case 0x29:
        csp = gCurrentActorPointer->control_state_progress;
        switch (csp) {
        case 0:
            gCurrentActorPointer->object_properties_bitfield &= 0xFFFF7FFF;
            playActorAnimation(gCurrentActorPointer, 0x231);
            fight_data->unk8 = (s16) (s8) phase_sequence[fight_data->unk15++];
            gCurrentActorPointer->control_state_progress++;
            gCurrentActorPointer = gCurrentActorPointer;
            break;
        case 2:
            func_global_asm_80684A00(2, 1);
            func_global_asm_80684A00(3, 1);
            sp7F = 1;
            break;
        case 3:
            func_global_asm_80684BB0(2, ((RandClamp(32767) % 6) + 5), 0x28);
            func_global_asm_80684BB0(3, ((RandClamp(32767) % 6) + 5), 0x28);
            sp7F = 1;
            break;
        case 4:
            func_boss_80033A80(fight_data->unk8);
            break;
        case 5:
            gCurrentActorPointer->unk0 = phase_sequence[fight_data->unk15++];
            gCurrentActorPointer->control_state_progress = 0;
            gCurrentActorPointer = gCurrentActorPointer;
            break;
        }
        break;
    case 0x2B:
        switch ((u8)gCurrentActorPointer->unk0) {
        case 0:
            playActorAnimation(gCurrentActorPointer, 0x222);
            D_global_asm_807FDC90->unk2C = 0x5A;
            gCurrentActorPointer->control_state_progress++;
            gCurrentActorPointer = gCurrentActorPointer;
            break;
        case 1:
            if (D_global_asm_807FDC90->unk2C != 0) {
                D_global_asm_807FDC90->unk2C--;
            } else {
                fight_16 = fight_data->unk16;
                fight_data->unk15 = fight_16;
                gCurrentActorPointer->control_state = phase_sequence[fight_16 & 0xFF];
                fight_data->unk15 = (u8) (fight_data->unk15 + 1);
                gCurrentActorPointer->control_state_progress = 0;
            }
            break;
        }
        break;
    case 0x37:
        switch ((u8)gCurrentActorPointer->unk0) {
        case 0:
            playCutscene(gCurrentActorPointer, 6, 0x81);
            gCurrentActorPointer->control_state_progress++;
            gCurrentActorPointer = gCurrentActorPointer;
            break;
        case 1:
            if (func_global_asm_80629148() != 0) {
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 2:
            func_boss_80033A80(5);
            break;
        case 3:
            if (func_global_asm_80629148() != 0) {
                func_global_asm_8063DA40((s16) pos_data->jack.current, 0x1E);
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 4:
            if (func_global_asm_80629148() != 0) {
                func_global_asm_80685B44(&D_global_asm_80720BE8, 0U, 6.0f, 6U, 0x50U, 0x64, (s16) (s32) gCurrentActorPointer->x_position, (s16) (s32) (gPlayerPointer->y_position + 100.0f), (s16) (s32) gCurrentActorPointer->z_position);
                func_global_asm_80685B44(&D_global_asm_80720BE8, 0x14U, 6.0f, 8U, 0x96U, 0x46, (s16) (s32) gCurrentActorPointer->x_position, (s16) (s32) (gPlayerPointer->y_position + 100.0f), (s16) (s32) gCurrentActorPointer->z_position);
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 5:
            if (func_global_asm_8061CB50() == 0) {
                func_boss_80033784(pos_data, 0);
                square = pos_data->jack.current;
                for (i = 0; i < 0x10; i++) {
                    if (i != square) {
                        func_global_asm_8063DA40(i, 0x28);
                        square = pos_data->jack.current;
                    }
                }
                func_boss_80028478(0x8AU, D_global_asm_807FDCA0->unk14[square].unk0, D_global_asm_807FDCA0->unk14[square].unk2, D_global_asm_807FDCA0->unk14[square].unk4, 0x5DC, 1U);
                gCurrentActorPointer->control_state = 0x40;
                for (j = 0; j < 7; j++) {
                    func_global_asm_8072EC94(j, 0U);
                }
            }
            break;
        }
        break;
        case 0x0:
            csp = gCurrentActorPointer->control_state_progress;
            switch (csp) {
            case 0:
            case 1:
            case 2:
                func_boss_80033784(pos_data, 0);
                playActorAnimation(gCurrentActorPointer, 0x226);
                gCurrentActorPointer->control_state_progress = 3;
                gCurrentActorPointer = gCurrentActorPointer;
                break;
            case 3:
                if (gPlayerPointer->control_state != 0x33) {
                    fight_data->unk15 = fight_data->unk16;
                    gCurrentActorPointer->control_state = phase_sequence[fight_data->unk15++];
                    gCurrentActorPointer->control_state_progress = 0;
                    gCurrentActorPointer = gCurrentActorPointer;
                }
                break;
            }
            break;
        default:
#ifdef TARGET_PC
            // The real call is (seq, 0, 0.0f): the declaration's extra args put 0.0f in the wrong register on SH4.
            ((u8 (*)(u8 *, u16, f32))func_boss_80027BA8)(phase_sequence, 0, 0.0f);
#else
            func_boss_80027BA8(phase_sequence, 0, 0, &gPlayerPointer);
#endif
            break;
    }
    if (sp7F != 0) {
        if (gCurrentActorPointer->unk6E[0] == -1) {
            func_global_asm_80604CBC(gCurrentActorPointer, 0x135, 0x4BU, 1U, 0U, 0xB4U, 1.0f, 0);
        }
    } else {
        func_global_asm_80605314(gCurrentActorPointer, 0U);
    }
    renderActor(gCurrentActorPointer, 0U);
}
*/

void func_boss_8003575C(void) {
    f32 dx, dz;

    switch (gCurrentActorPointer->control_state_progress) {
        case 1:
            if (gCurrentActorPointer->control_state == 0) {
                dx = gPlayerPointer->x_position - gCurrentActorPointer->x_position;
                dz = gPlayerPointer->z_position - gCurrentActorPointer->z_position;
                // 65 units away from the player
                if ((SQ(dx) + SQ(dz)) < SQ(65.0f)) {
                    if (gPlayerPointer->control_state != 0x31) {
                        setAction(0x2E, gCurrentActorPointer, 0);
                    }
                    gCurrentActorPointer->control_state++;
                }
            }
            break;
        case 3:
            deleteActor(gCurrentActorPointer);
            break;
    }
    func_global_asm_8061EF4C(D_global_asm_807F5D10, 5, 0x14, gCurrentActorPointer->x_position, gCurrentActorPointer->y_position, gCurrentActorPointer->z_position, 200.0f, 400.0f);
    renderActor(gCurrentActorPointer, 0);
}
