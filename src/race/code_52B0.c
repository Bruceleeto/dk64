#include "common.h"

typedef struct {
    u8 unk0[0x36 - 0];
    u8 unk36;
} Struct8002E8EC_arg0;

typedef struct {
    u8 unk0[0x45 - 0];
    u8 unk45;
} Struct8002E8EC_arg1;

typedef struct {
    u8 unk0[0x27 - 0x0];
    u8 unk27;
    u8 unk28;
    u8 unk29[0x30 - 0x29];
    Actor *unk30;
    u8 unk34[0x36 - 0x34];
    u8 unk36;
} AAD_Car_Castle_Player;

typedef struct {
    u8 unk0[0x25 - 0x0];
    u8 unk25;
    u8 unk26;
} AAD_initializeCastleCarRace_arg0;

typedef struct {
    s32 unk0;
    s32 unk4;
} A17C_initializeCastleCarRace;

void func_race_8002BC2C(Actor *arg0, s32 arg1, Actor *arg2, void *arg3);
void func_race_8002BCB0(Actor *arg0, s32 arg1, s32 *arg2, s32 *arg3);
f32 func_race_8002D2C0(void *arg0);
s32 func_race_8002E8EC(void *arg0, void *arg1, s32 arg2);

void func_global_asm_80690190(void *arg0, void *arg1);
void func_global_asm_8068F72C(void*, void*, s32, s32);
void func_global_asm_8068FF40(s32, void*, void*);

// .data
typedef struct {
    f32 unk0;
    f32 unk4;
} Struct8002FC20;

static Struct8002FC20 D_race_8002FC20[] = {
    { -1000.0f, 0.8f },
};

static Struct8002FC20 D_race_8002FC28[] = {
    { -150.0f, 1.0f },
};

static Struct8002FC20 D_race_8002FC30[] = {
    { -70.0f, 1.0f },
    { 90.0f, 1.0f },
    { 100.0f, 1.0f },
    { 200.0f, 2.5f },
};

static f32 D_race_8002FC50[] = {
    0.8f,
    1.0f,
};

static f32 D_race_8002FC58 = 2.5f;

static s32 D_race_8002FC5C[] = {
    0x00000003,
    0x00000000,
    0x00000001,
    0x00000002,
    0x00000000, // PADDING
};

Gfx *func_race_800292B0(Gfx *dl, Actor *arg1) {
    return func_race_8002CAC8(dl, arg1, arg1->additional_actor_data);
}

void func_race_800292D0(Actor *arg0) {
    AAD_initializeCastleCarRace_arg0 *aaD;
    AAD_Car_Castle_Player *sp58;
    Actor *sp54;
    A17C_initializeCastleCarRace *temp_a2;
    s32 var_s1;
    s32 playerIndex;
    s32 numRacers;

    numRacers = cc_number_of_players;
    var_s1 = 0;
    aaD = arg0->additional_actor_data;
    if (numRacers == 1) {
        numRacers++;
    }
    func_race_8002BBD0(arg0, numRacers);
    for (playerIndex = 0; playerIndex < cc_number_of_players; playerIndex++) {
        spawnActor(ACTOR_UNKNOWN_307, 0x9F);
        sp54 = gLastSpawnedActor;
        sp58 = sp54->additional_actor_data;
        sp58->unk27 = 0;
        func_race_8002BC2C(arg0, var_s1, sp54, sp58);
        sp58->unk28 = playerIndex;
        var_s1++;
    }
    if (cc_number_of_players == 1) {
        sp54 = func_global_asm_807271F4(1, 0, 0, 0, 0, 0, 0);
        sp58 = sp54->unk178;
        sp58->unk27 = 1;
        func_race_8002BC2C(arg0, var_s1, sp54, sp58);
        temp_a2 = sp54->unk180;
        func_race_8002BCB0(arg0, 0, temp_a2, &temp_a2->unk4);
        aaD->unk25 = 1;
    } else {
        aaD->unk25 = 0;
    }
    for (playerIndex = 0; playerIndex < numRacers; playerIndex++) {
        func_race_8002BCB0(arg0, playerIndex, &sp54, &sp58);
        sp58->unk36 = playerIndex;
        sp58->unk30 = arg0;
        if (sp58->unk27 == 0) {
        func_global_asm_806903BC(sp54, sp58);
        }
    }
    aaD->unk26 = 0;
}

void sealRaceSetup(void) {
    initializeSealRace();
}

void func_race_800294A8(void) {
    s32 pad;
    Actor178 *a178;
    s32 pad2;
    s32 pad3;
    s32 pad4;
    s32 pad7;
    s32 pad5;
    u8 pad6;
    u8 sp52;
    s32 pad8;
    s32 pad9;
    Actor *Player;
    s32 i;
    s32 var_s1;
    RaceAdditionalActorData *temp_s0;
    PlayerAdditionalActorData *PaaD;
    RaceAdditionalActorData *aaD;

    aaD = gCurrentActorPointer->additional_actor_data;
    a178 = gCurrentActorPointer->unk178;
    Player = character_change_array[aaD->unk28].playerPointer;
    PaaD = Player->additional_actor_data;
    sp52 = gCurrentActorPointer->unk6A & 1;
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        func_global_asm_80690094(gCurrentActorPointer, Player);
        gCurrentActorPointer->noclip_byte |= 0x10;
        gCurrentActorPointer->object_properties_bitfield &= 0xFFFDFFFF;
        aaD->unk44 = 5;
        func_global_asm_8066E5F8(gCurrentActorPointer, 2, 0xC);
    }
    func_global_asm_80690190(aaD, a178);
    if (aaD->unk34 < 5) {
        if (aaD->unk34 == 1) {
            Actor *temp = aaD->unk30;
            temp_s0 = temp->additional_actor_data;
            if (aaD->unk35 == 0) {
                func_global_asm_806F8BC4(0xB, 1, 0);
                aaD->unk35++;
            }
            if (temp_s0->unk1C == 0x3C) {
                func_global_asm_8061C6A8(PaaD->unk104, gCurrentActorPointer, 4, 0x800, 0x32, 0, 0x28, 0x1E, 0x14, 0, 0.4f);
            }
        }
        if (aaD->unk34 == 2) {
            if (aaD->unk26 != 0) {
                aaD->unk4 = func_race_8002D2C0(aaD) * 2;
                if (aaD->unk4 > 1.0) {
                    aaD->unk25 = 0x14;
                }
                aaD->unk26 = 0;
            }
            if (aaD->unk25 != 0) {
                aaD->unk25--;
            }
        }
        func_global_asm_8068F72C(aaD, a178, 1, 1);
        if (!gameIsInDKTVMode()) {
            addActorToTextOverlayRenderArray(func_race_800292B0, gCurrentActorPointer, 3);
        }
    } else if (aaD->unk34 == 5) {
        if (aaD->unk35 == 0) {
            gCurrentActorPointer->object_properties_bitfield &= ~4;
            gCurrentActorPointer->unkB8 = 0.0f;
            func_global_asm_806F8D58(0xB, 0);
            aaD->unk35++;
            for (i = 0; i < 2; i++) {
                if (gCurrentActorPointer->unk6E[i] != -1) {
                    func_global_asm_80605314(gCurrentActorPointer, i);
                }
            }
        }
    }
    func_global_asm_8068FF40(sp52, aaD, a178);
    renderActor(gCurrentActorPointer, 0);
}

// Jumptable
#if !defined(NONMATCHING) || defined(NMOFF_func_race_8002978C)
#pragma GLOBAL_ASM("asm/nonmatchings/race/code_52B0/func_race_8002978C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_race_8002DE78(void *, M2C_UNK, Struct8002FC20 *, f32 *); /* extern */
f32 func_race_8002DF38(void *, f32, Struct8002FC20 *, f32 *); /* extern */
f32 func_race_8002F784(u16 *, void *, s32);         /* extern */
f32 func_race_8002F90C(u16 *, void *, void *);      /* extern */

f32 func_race_8002978C(void) {
    void *sp74;
    void *sp6C;
    u16 *sp68;
    f32 sp5C;
    f32 sp58;
    f32 sp4C;
    u8 sp47;
    u8 sp46;
    u8 sp45;
    s16 sp36;
    s32 sp2C;
    Struct807FDCA0_unk14 *temp_v0_78;
    Struct807FDCA0_unk14 *var_v0_101;
    f32 temp_f0_299;
    f32 temp_f0_557;
    f32 temp_f0_92;
    f32 temp_f14_88;
    f32 temp_f16_251;
    f32 temp_f2_87;
    f32 var_f0_259;
    f64 var_f10_241;
    s16 temp_v0_227;
    s16 var_a0_235;
    s32 temp_t0_77;
    u16 *temp_v0_44;
    u8 temp_t6_146;
    u8 temp_t7_351;
    u8 temp_v0_302;
    u8 temp_v0_454;
    u8 temp_v1_159;
    u8 temp_v1_237;
    u8 temp_v1_341;
    u8 temp_v1_71;
    u8 var_v1_148;
    void *temp_a1_42;
    void *temp_s0_39;
    void *temp_v0_472;

    temp_s0_39 = gCurrentActorPointer->AAD_as_array[1];
    sp74 = gCurrentActorPointer->AAD_as_array[3];
    temp_a1_42 = M2C_FIELD(M2C_FIELD(temp_s0_39, void **, 0x30), void **, 0x174);
    sp6C = temp_a1_42;
    temp_v0_44 = func_race_8002E960(M2C_FIELD(temp_a1_42, u8 *, 0x26));
    sp68 = temp_v0_44;
    sp5C = func_race_8002F784(temp_v0_44, temp_s0_39, M2C_FIELD(sp74, s32 *, 4));
    sp58 = 0.0f;
    sp47 = gCurrentActorPointer->unk6A & 1;
    sp45 = M2C_FIELD(temp_s0_39, u8 *, 0x35);
    temp_v1_71 = D_global_asm_807FDC98->unk20[D_global_asm_807FDC90->unk25].unk0;
    temp_t0_77 = temp_v1_71 * 0xA;
    temp_v0_78 = &D_global_asm_807FDCA0->unk14[temp_v1_71];
    sp2C = temp_t0_77;
    temp_f2_87 = (f32) temp_v0_78->unk0 - gCurrentActorPointer->position.f[0];
    temp_f14_88 = (f32) temp_v0_78->unk4 - gCurrentActorPointer->position.f[2];
    temp_f0_92 = sqrtf((temp_f2_87 * temp_f2_87) + (temp_f14_88 * temp_f14_88));
    sp4C = temp_f0_92;
    var_v0_101 = &D_global_asm_807FDCA0->unk14[temp_v1_71];
    if (temp_f0_92 < (f32) var_v0_101->unk7) {
        D_global_asm_807FDC90->unk25 += 1;
        D_global_asm_807FDC90->unk25 = (u8) ((s32) D_global_asm_807FDC90->unk25 % (s32) D_global_asm_807FDC9C->unk11);
        temp_t6_146 = D_global_asm_807FDCA0->unk14[temp_v1_71].unk8 == 0;
        var_v1_148 = temp_t6_146;
        if (temp_t6_146 != 0) {
            var_v1_148 = M2C_FIELD(sp74, u8 *, 0xF) != 0;
        }
        M2C_FIELD(sp74, u8 *, 0x10) = var_v1_148;
        var_v0_101 = &D_global_asm_807FDCA0->unk14[temp_v1_71];
        temp_v1_159 = var_v0_101->unk8;
        switch (temp_v1_159) {                      /* switch 1; irregular */
        case 2:                                     /* switch 1 */
            if (sp5C < 0.0f) {
                sp2C = temp_t0_77;
                playActorAnimation(gCurrentActorPointer, 0x29E);
                if ((s32) M2C_FIELD(sp74, u8 *, 0xF) >= 2) {
                    sp2C = temp_t0_77;
                    func_race_8002DE78(sp74, 1, D_race_8002FC20, D_race_8002FC50);
                }
                M2C_FIELD(temp_s0_39, u8 *, 0x35) = 1U;
                var_v0_101 = &D_global_asm_807FDCA0->unk14[temp_v1_71];
            }
            break;
        case 3:                                     /* switch 1 */
            sp2C = temp_t0_77;
            playActorAnimation(gCurrentActorPointer, 0x2A1);
            var_v0_101 = &D_global_asm_807FDCA0->unk14[temp_v1_71];
            break;
        }
    }
    sp2C = temp_t0_77;
    temp_v0_227 = func_global_asm_806CC10C(func_global_asm_80665C18((f32) var_v0_101->unk0, (f32) var_v0_101->unk4, gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[2], sp4C), M2C_FIELD(temp_s0_39, s16 *, 0));
    var_a0_235 = temp_v0_227;
    temp_v1_237 = D_global_asm_807FDCA0->unk14[temp_v1_71].unk7;
    var_f10_241 = (f64) temp_v1_237;
    if ((s32) temp_v1_237 < 0) {
        var_f10_241 += 4294967296.0;
    }
    temp_f16_251 = (f32) (var_f10_241 * 1.2);
    if (sp4C < temp_f16_251) {
        var_f0_259 = (f32) temp_v1_237;
        if ((s32) temp_v1_237 < 0) {
            var_f0_259 += 4294967296.0f;
        }
        var_a0_235 = (s16) (s32) ((f64) temp_v0_227 * (1.0 + ((f64) (1.0f - ((sp4C - var_f0_259) / (temp_f16_251 - var_f0_259))) * 1.5 * (f64) (2.0f * M2C_FIELD(temp_s0_39, f32 *, 4)))));
    }
    temp_f0_299 = M2C_FIELD(temp_s0_39, f32 *, 0xC);
    temp_v0_302 = M2C_FIELD(temp_s0_39, u8 *, 0x34);
    M2C_FIELD(temp_s0_39, f32 *, 0xC) = (f32) (temp_f0_299 + ((((f32) var_a0_235 * 0.0033333334f) - temp_f0_299) * 0.5f));
    if (((s32) temp_v0_302 < 2) || ((s32) temp_v0_302 >= 5)) {

    } else {
        if ((M2C_FIELD(sp74, u8 *, 0xF) != 0) && ((f64) func_race_8002F90C(sp68, temp_s0_39, sp6C) > 0.75)) {
            func_race_8002DE78(sp74, 0, D_race_8002FC20, D_race_8002FC50);
        }
        temp_v1_341 = M2C_FIELD(sp74, u8 *, 0xF);
        switch (temp_v1_341) {                      /* switch 2; irregular */
        case 0:                                     /* switch 2 */
        case 1:                                     /* switch 2 */
            temp_t7_351 = M2C_FIELD(temp_s0_39, u8 *, 0x35);
            switch (temp_t7_351) {                  /* switch 3 */
            case 0:                                 /* switch 3 */
                if ((gCurrentActorPointer->animation_state->unk64 == 0x29E) && (M2C_FIELD(sp74, u8 *, 0x10) != 0) && (D_race_8002FC28->unk0 < sp5C) && (sp5C < D_race_8002FC30->unk0) && ((u32) (func_global_asm_806119A0() & 0xFF) < 0xFU)) {
                    playActorAnimation(gCurrentActorPointer, 0x29F);
                }
                break;
            case 1:                                 /* switch 3 */
                sp58 = D_race_8002FC58;
                gCurrentActorPointer->y_acceleration = -50.0f;
                break;
            case 2:                                 /* switch 3 */
                gCurrentActorPointer->y_velocity = 500.0f;
                M2C_FIELD(temp_s0_39, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s0_39, u8 *, 0x35) + 1);
                break;
            case 4:                                 /* switch 3 */
                if (sp47 != 0) {
                    playActorAnimation(gCurrentActorPointer, 0x2A2);
                    M2C_FIELD(temp_s0_39, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s0_39, u8 *, 0x35) + 1);
                    gCurrentActorPointer->y_acceleration = -30.0f;
                }
                break;
            case 5:                                 /* switch 3 */
                if (gCurrentActorPointer->position.f[1] <= gCurrentActorPointer->unkAC) {
                    playActorAnimation(gCurrentActorPointer, 0x29D);
                    M2C_FIELD(temp_s0_39, u8 *, 0x35) = 0U;
                    M2C_FIELD(sp74, u8 *, 0x10) = (u8) (M2C_FIELD(sp74, u8 *, 0xF) != 0);
                }
                break;
            }
            break;
        case 4:                                     /* switch 2 */
            sp36 = 0;
            temp_v0_454 = M2C_FIELD(temp_s0_39, u8 *, 0x35);
            switch (temp_v0_454) {                  /* switch 4; irregular */
            case 1:                                 /* switch 4 */
                M2C_FIELD(temp_s0_39, u8 *, 0x35) = (u8) (temp_v0_454 + 1);
                break;
            case 2:                                 /* switch 4 */
                temp_v0_472 = M2C_FIELD(sp74, void **, 0);
                sp36 = (func_global_asm_80665DE0(gCurrentActorPointer->position.f[0], gCurrentActorPointer->position.f[2], M2C_FIELD(temp_v0_472, f32 *, 0x7C), M2C_FIELD(temp_v0_472, f32 *, 0x84)) - M2C_FIELD(temp_s0_39, s16 *, 0)) & 0xFFF;
                break;
            case 4:                                 /* switch 4 */
                func_race_8002DE78(sp74, 5, D_race_8002FC20, D_race_8002FC50);
                M2C_FIELD(temp_s0_39, s16 *, 2) = 0;
                break;
            }
            M2C_FIELD(temp_s0_39, s16 *, 2) = func_global_asm_806CC190(M2C_FIELD(temp_s0_39, s16 *, 2), sp36, 5.0f);
            break;
        }
        if (sp58 == 0.0f) {
            sp46 = M2C_FIELD(sp74, u8 *, 0xF);
            sp58 = func_race_8002DF38(sp74, sp5C, D_race_8002FC20, D_race_8002FC50);
            if ((sp46 == 2) && (M2C_FIELD(sp74, u8 *, 0xF) == 3)) {
                sp2C = (s32) sp46;
                playActorAnimation(gCurrentActorPointer, 0x2A0);
            }
            if ((sp46 == 3) && (M2C_FIELD(sp74, u8 *, 0xF) == 4)) {
                M2C_FIELD(temp_s0_39, u8 *, 0x35) = sp45;
            }
        }
        if (sp47 != 0) {
            sp58 = (f32) ((f64) sp58 * 0.9);
            M2C_FIELD(temp_s0_39, f32 *, 8) = 0.1f;
            temp_f0_557 = gCurrentActorPointer->unkB8;
            if (temp_f0_557 < 350.0f) {
                gCurrentActorPointer->unkB8 = temp_f0_557;
            } else {
                gCurrentActorPointer->unkB8 = 350.0f;
            }
        } else {
            M2C_FIELD(temp_s0_39, f32 *, 8) = 0.0f;
        }
        M2C_FIELD(temp_s0_39, f32 *, 4) = sp58;
    }
    return sp5C;
}
#endif

void func_race_80029F88(Actor *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    s32 temp_f2;
    f32 var_f12;
    f64 var_f2;
    AnimationStateUnk0 *temp_v0;
    f32 temp;

    temp_v0 = arg0->animation_state->unk0;
    temp_f2 = arg3 / arg2;
    temp = temp_v0->unk4;
    if (arg2 != 0.0f) {
        if (!(temp_f2 <= 0.0f)) {
            var_f12 = (arg4 - temp) / temp_f2;
            if (var_f12 < 0) {
                var_f12 = 0.01f;
            }
            var_f12 /= MAX(0.01, temp_v0->unk24);
            if (var_f12 > 2) {
                var_f12 = 2;
            }
            func_global_asm_80614D00(arg0, var_f12, 0);
        }
    }
}

s32 func_race_8002A080(Struct8002E8EC_arg0 *arg0, Struct8002E8EC_arg1 *arg1) {
    return D_race_8002FC5C[func_race_8002E8EC(arg0, arg1, 0xA)];
}

// Jumptable, doable, close, stack
#if 1 // NMDRAFT func_race_8002A0AC
#pragma GLOBAL_ASM("asm/nonmatchings/race/code_52B0/func_race_8002A0AC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_race_8002DE78(void *, M2C_UNK, Struct8002FC20 *, f32 *); /* extern */
M2C_UNK func_race_8002E644(void *);                 /* extern */

void func_race_8002A0AC(void) {
    void *sp50;
    void *sp4C;
    f32 sp48;
    void *sp3C;
    Struct8002E8EC_arg1 *sp34;
    s32 sp2C;
    Actor **var_t0_39;
    Actor *var_a0_321;
    ActorAnimationState *temp_v1_324;
    f32 var_f2_348;
    f64 temp_f0_342;
    s16 var_v0_334;
    u16 temp_a0_75;
    u16 temp_v0_139;
    u16 temp_v0_325;
    u8 temp_a1_99;
    u8 temp_t6_197;
    u8 temp_v0_144;
    u8 temp_v0_151;
    void *temp_s0_31;

    temp_s0_31 = gCurrentActorPointer->AAD_as_array[1];
    sp50 = gCurrentActorPointer->AAD_as_array[2];
    sp48 = 0.0f;
    sp4C = gCurrentActorPointer->AAD_as_array[3];
    initializeCharacterSpawnerActor();
    var_t0_39 = &gCurrentActorPointer;
    if (!(gCurrentActorPointer->object_properties_bitfield & 0x10)) {
        sp3C = M2C_FIELD(M2C_FIELD(temp_s0_31, void **, 0x30), void **, 0x174);
        M2C_FIELD(temp_s0_31, f32 *, 0x10) = 1.0f;
        gCurrentActorPointer->object_properties_bitfield &= 0xFFFDFFFE;
        gCurrentActorPointer->draw_distance = 0x5DC;
        func_race_8002DE78(sp4C, 5, D_race_8002FC20, D_race_8002FC50);
        M2C_FIELD(temp_s0_31, u8 *, 0x34) = 0U;
        func_global_asm_8061CC30();
        temp_a0_75 = playCutscene(gCurrentActorPointer, 1, 1U) - 0x3C;
        M2C_FIELD(sp3C, u16 *, 0x1C) = temp_a0_75;
        M2C_FIELD(sp4C, u16 *, 0xA) = temp_a0_75;
        M2C_FIELD(temp_s0_31, f32 *, 4) = 1.0f;
        D_global_asm_807FDC90->unk25 = D_global_asm_807FDC9C->unk11 - 5;
        temp_a1_99 = D_global_asm_807FDC98->unk20[D_global_asm_807FDC90->unk25].unk0;
        var_t0_39 = &gCurrentActorPointer;
        gCurrentActorPointer->position.f[0] = (f32) D_global_asm_807FDCA0->unk14[temp_a1_99].unk0;
        gCurrentActorPointer->position.f[1] = (f32) D_global_asm_807FDCA0->unk14[temp_a1_99].unk2;
        gCurrentActorPointer->position.f[2] = (f32) D_global_asm_807FDCA0->unk14[temp_a1_99].unk4;
        D_global_asm_80750AC8 = 0xA;
    }
    temp_v0_139 = M2C_FIELD(sp4C, u16 *, 0xA);
    if (temp_v0_139 != 0) {
        M2C_FIELD(sp4C, u16 *, 0xA) = (u16) (temp_v0_139 - 1);
    }
    temp_v0_144 = M2C_FIELD(temp_s0_31, u8 *, 0x34);
    if ((s32) temp_v0_144 < 5) {
        sp48 = func_race_8002978C();
        temp_v0_151 = M2C_FIELD(temp_s0_31, u8 *, 0x34);
        if (temp_v0_151 == 2) {
            func_race_8002E644(sp4C);
        } else if ((temp_v0_151 == 4) && (M2C_FIELD(sp4C, u8 *, 8) == 0)) {
            M2C_FIELD(sp4C, u8 *, 8) = 1U;
            if (isFlagSet(0xA5, 0U) == 0) {
                playCutscene(M2C_FIELD(sp4C, Actor **, 0), 0, 1U);
                func_global_asm_80629174();
            } else {
                func_global_asm_805FF544();
            }
        }
        func_global_asm_8068F72C(temp_s0_31, sp50, 0, 0);
        goto block_33;
    }
    if (temp_v0_144 == 5) {
        temp_t6_197 = M2C_FIELD(temp_s0_31, u8 *, 0x35);
        switch (temp_t6_197) {                      /* switch 1 */
        case 0:                                     /* switch 1 */
            if (isFlagSet(0xA5, 0U) == 0) {
                setAction(0x55, NULL, 0U);
                gCurrentActorPointer->x_rotation = 0;
                gCurrentActorPointer->z_rotation = 0;
                playActorAnimation(gCurrentActorPointer, 0x29A);
            }
            var_t0_39 = &gCurrentActorPointer;
            M2C_FIELD(temp_s0_31, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s0_31, u8 *, 0x35) + 1);
            break;
        case 1:                                     /* switch 1 */
            if (func_global_asm_80629148() != 0) {
                sp34 = M2C_FIELD(sp4C, Struct8002E8EC_arg1 **, 4);
                func_global_asm_80629174();
                loadText(gCurrentActorPointer, 0x12U, func_race_8002A080((Struct8002E8EC_arg0 *) temp_s0_31, sp34) & 0xFF);
                M2C_FIELD(temp_s0_31, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s0_31, u8 *, 0x35) + 1);
            }
block_33:
            var_t0_39 = &gCurrentActorPointer;
            break;
        case 2:                                     /* switch 1 */
            if (!(gCurrentActorPointer->object_properties_bitfield & 0x02000000)) {
                func_global_asm_8061CB08();
                var_t0_39 = &gCurrentActorPointer;
                M2C_FIELD(temp_s0_31, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s0_31, u8 *, 0x35) + 1);
            }
            break;
        case 3:                                     /* switch 1 */
            if (func_global_asm_80629148() != 0) {
                sp2C = func_race_8002A080((Struct8002E8EC_arg0 *) temp_s0_31, M2C_FIELD(sp4C, Struct8002E8EC_arg1 **, 4));
                func_global_asm_80629174();
                if (sp2C == 0) {
                    func_global_asm_8063DA40(0x3B, 0xA);
                    setFlag(0xA5, 1U, 0U);
                } else {
                    func_global_asm_806ACC00(1U);
                    M2C_FIELD(temp_s0_31, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s0_31, u8 *, 0x35) + 1);
                }
                M2C_FIELD(temp_s0_31, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s0_31, u8 *, 0x35) + 1);
            }
            goto block_33;
        case 4:                                     /* switch 1 */
            if (func_global_asm_80629148() != 0) {
                func_global_asm_80629174();
                func_global_asm_805FF544();
                M2C_FIELD(temp_s0_31, u8 *, 0x35) = (u8) (M2C_FIELD(temp_s0_31, u8 *, 0x35) + 1);
            }
            goto block_33;
        }
    }
    var_a0_321 = *var_t0_39;
    temp_v1_324 = var_a0_321->animation_state;
    temp_v0_325 = temp_v1_324->unk64;
    switch (temp_v0_325) {                          /* switch 2; irregular */
    default:                                        /* switch 2 */
        var_v0_334 = temp_v1_324->unk0->unk10;
block_44:
        if (var_v0_334 != 0x49B) {
            func_global_asm_80614D00(var_a0_321, 1.0f, 10.0f);
block_46:
            var_a0_321 = gCurrentActorPointer;
        }
        break;
    case 0x29E:                                     /* switch 2 */
    case 0x2A2:                                     /* switch 2 */
        temp_f0_342 = (f64) (var_a0_321->unkB8 * 0.0025f);
        if (temp_f0_342 < 0.1) {
            var_f2_348 = (f32) 0.1;
        } else {
            var_f2_348 = (f32) temp_f0_342;
        }
        func_global_asm_80614D00(var_a0_321, var_f2_348, 10.0f);
        goto block_46;
    case 0x2A0:                                     /* switch 2 */
        var_v0_334 = temp_v1_324->unk0->unk10;
        if (var_v0_334 == 0x4A7) {
            func_race_80029F88(var_a0_321, M2C_BITWISE(f32, temp_s0_31), var_a0_321->unkB8 - M2C_FIELD(sp4C, Actor **, 0)->unkB8, (sp48 - D_race_8002FC30->unk0) * 40.0f, 23.0f);
            goto block_46;
        }
        goto block_44;
    }
    renderActor(var_a0_321, 0U);
    func_global_asm_8072881C(0U, (u32 *) &D_global_asm_807FDC90->unk28);
}
#endif

extern s16 D_global_asm_80750AC8;

typedef struct {
    Actor *unk0;
    Struct8002E8EC_arg1 *unk4;
    u8 unk8;
    u8 unk9;
    u16 unkA;
} A180_8002A0AC;

typedef struct {
    s32 unk0; // Unused?
    f32 unk4;
    s32 unk8; // Unused?
    s32 unkC; // Unused?
    f32 unk10;
    u8 unk14[0x30 - 0x14];
    Actor *unk30;
    u8 unk34;
    u8 unk35;
} A178_8002A0AC;

typedef struct {
    u8 unk0[0x1C - 0x0];
    u16 unk1C;
} AAD_8002A0AC;

/*
void func_race_8002A0AC(void) {
    void *sp50;
    A180_8002A0AC *a180; // 4C
    f32 sp48;
    AAD_8002A0AC *aaD;
    A178_8002A0AC *a178;
    Struct8002E8EC_arg1 *sp34;
    ActorAnimationState *aaS;
    f32 var_f2;
    s32 pad;
    s32 sp2C;
    u16 temp_a0;
    u8 temp_a1;

    a178 = gCurrentActorPointer->a178;
    sp50 = gCurrentActorPointer->unk17C;
    a180 = gCurrentActorPointer->unk180;
    sp48 = 0.0f;
    initializeCharacterSpawnerActor();
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        aaD = a178->unk30->additional_actor_data;
        a178->unk10 = 1.0f;
        gCurrentActorPointer->object_properties_bitfield &= 0xFFFDFFFE;
        gCurrentActorPointer->draw_distance = 1500;
        func_race_8002DE78(a180, 5, &D_race_8002FC20, &D_race_8002FC50);
        a178->unk34 = 0;
        func_global_asm_8061CC30();
        temp_a0 = playCutscene(gCurrentActorPointer, 1, 1) - 0x3C;
        aaD->unk1C = temp_a0;
        a180->unkA = temp_a0;
        a178->unk4 = 1.0f;
        D_global_asm_807FDC90->unk25 = D_global_asm_807FDC9C->unk11 - 5;
        temp_a1 = D_global_asm_807FDC98->unk20[D_global_asm_807FDC90->unk25].unk0;
        gCurrentActorPointer->x_position = D_global_asm_807FDCA0->unk14[temp_a1].unk0;
        gCurrentActorPointer->y_position = D_global_asm_807FDCA0->unk14[temp_a1].unk2;
        gCurrentActorPointer->z_position = D_global_asm_807FDCA0->unk14[temp_a1].unk4;
        D_global_asm_80750AC8 = 0xA;
    }
    if (a180->unkA != 0) {
        a180->unkA--;
    }
    if (a178->unk34 < 5) {
        sp48 = func_race_8002978C();
        if (a178->unk34 == 2) {
            func_race_8002E644(a180);
        } else if (a178->unk34 == 4) {
            if (a180->unk8 == 0) {
                a180->unk8 = 1;
                if (!isFlagSet(PERMFLAG_ITEM_GB_GALLEON_SEALRACE, FLAG_TYPE_PERMANENT)) {
                    playCutscene(a180->unk0, 0, 1);
                    func_global_asm_80629174();
                } else {
                    func_global_asm_805FF544();
                }
            }
        }
        func_global_asm_8068F72C(a178, sp50, 0, 0);
    }
    if (a178->unk34 == 5) {
        switch (a178->unk35) {
            case 0:
                if (!isFlagSet(PERMFLAG_ITEM_GB_GALLEON_SEALRACE, FLAG_TYPE_PERMANENT)) {
                    setAction(0x55, NULL, 0);
                    gCurrentActorPointer->x_rotation = 0;
                    gCurrentActorPointer->z_rotation = 0;
                    playActorAnimation(gCurrentActorPointer, 0x29A);
                }
                a178->unk35++;
                break;
            case 1:
                if (func_global_asm_80629148()) {
                    sp34 = a180->unk4;
                    func_global_asm_80629174();
                    loadText(gCurrentActorPointer, 0x12, func_race_8002A080(a178, sp34));
                    a178->unk35++;
                }
                break;
            case 2:
                if (!(gCurrentActorPointer->object_properties_bitfield & 0x02000000)) {
                    func_global_asm_8061CB08();
                    a178->unk35++;
                }
                break;
            case 3:
                if (func_global_asm_80629148()) {
                    sp2C = func_race_8002A080(a178, a180->unk4);
                    func_global_asm_80629174();
                    if (!sp2C) {
                        func_global_asm_8063DA40(0x3B, 0xA);
                        setFlag(PERMFLAG_ITEM_GB_GALLEON_SEALRACE, TRUE, FLAG_TYPE_PERMANENT);
                    } else {
                        func_global_asm_806ACC00(1);
                        a178->unk35++;
                    }
                    a178->unk35++;
                }
                break;
            case 4:
                if (func_global_asm_80629148()) {
                    func_global_asm_80629174();
                    func_global_asm_805FF544();
                    a178->unk35++;
                }
                break;
        }
    } else {
        //
    }
    aaS = gCurrentActorPointer->animation_state;
    switch (aaS->unk64) {
        case 0x29E:
        case 0x2A2:
            var_f2 = MAX(0.1, gCurrentActorPointer->unkB8 * 0.0025f);
            func_global_asm_80614D00(gCurrentActorPointer, var_f2, 10.0f);
            break;
        case 0x2A0:
            if (aaS->unk0->unk10 == 0x4A7) {
                // TODO: a1 is wrong
                func_race_80029F88(gCurrentActorPointer, 0, gCurrentActorPointer->unkB8 - a180->unk0->unkB8, (sp48 - D_race_8002FC30[0].unk0) * 40.0f, 23.0f);
                break;
            }
        default:
            if (aaS->unk0->unk10 != 0x49B) {
                func_global_asm_80614D00(gCurrentActorPointer, 1.0f, 10.0f);
            }
            break;
    }
    renderActor(gCurrentActorPointer, 0);
    func_global_asm_8072881C(0, &D_global_asm_807FDC90->unk28);
}
*/
