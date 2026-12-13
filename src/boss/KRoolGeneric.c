#include "common.h"
void hudSpawnCountdownTimer(s16 arg0, s16 arg1, u8 arg2);

extern void effectWispHomeUpdate(void* arg0, s32 arg1);

typedef struct BossStruct2 {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} BossStruct2;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s8 unk14;
    u8 unk15;
} Struct80027A30_arg0;

typedef struct BossStruct1 {
    u8 unk0; // Map
    u8 unk1;
    s16 unk2; // Flag
    u8 unk4;
    u8 unk5;
} BossStruct1;

typedef struct {
    u8 unk0[0x12 - 0x0];
    u16 unk12;
    u8 unk14;
    u8 unk15;
} A178_80028878;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 unkC;
    u8 unkD;
    s16 unkE;
    s16 unk10;
} A17C_80028878;

// .data
static u16 D_boss_800359A0[] = {
    0x0004,
    0x0003,
    0x0006,
    0x0014,
    0x0004,
    0x0000,
};

static u16 D_boss_800359AC[] = {
    0x002D,
    0x002D,
    0x002D,
    0x002D,
    0x002D,
    0x0000,
};

static u16 D_boss_800359B8[] = {
    0x0004,
    0x0003,
    0x0006,
    0x0003,
    0x0004,
    0x0000,
};

static u16 D_boss_800359C4[] = {
    0x000B,
    0x000B,
    0x000B,
    0x000B,
    0x000B,
    0x0000,
};

static BossStruct1 D_boss_800359D0[8] = {
    // map                        flag
    { MAP_JAPES_ARMY_DILLO,    0, TEMPFLAG_JAPES_DILLO_INTRO,      0x00, 0x14 },
    { MAP_FUNGI_DOGADON,       0, TEMPFLAG_FUNGI_DOGADON_INTRO,    0x00, 0x14 },
    { MAP_GALLEON_PUFFTOSS,    0, TEMPFLAG_GALLEON_PUFFTOSS_INTRO, 0x00, 0x14 },
    { MAP_FACTORY_MAD_JACK,    0, TEMPFLAG_FACTORY_JACK_INTRO,     0x00, 0x14 },
    { MAP_CAVES_ARMY_DILLO,    0, TEMPFLAG_CAVES_DILLO_INTRO,      0x0B, 0x00 },
    { MAP_AZTEC_DOGADON,       0, TEMPFLAG_AZTEC_DOGADON_INTRO,    0x0B, 0x14 },
    { MAP_CASTLE_KING_KUT_OUT, 0, TEMPFLAG_CASTLE_KUTOUT_INTRO,    0x03, 0x01 },
    { MAP_TEST_MAP,            0, 0,                               0x00, 0x00 }, // TODO: Padding?
};

extern u8 D_global_asm_80750AD4;
extern u32 D_global_asm_80767CC0;
extern s32 D_global_asm_8076D1F8;

void func_boss_80027840(u8 *arg0) {
    s16 i;
    Struct80027840 *var_v1;

    if (D_global_asm_807FDC98->unk20 != NULL) {
        free(D_global_asm_807FDC98->unk20);
    }
    D_global_asm_807FDC9C->unk11 = *arg0;
    D_global_asm_807FDC98->unk20 = malloc(*arg0 * sizeof(Struct80027840));
    var_v1 = (Struct80027840 *)D_global_asm_807FDC98->unk20;
    for (i = 0; i < *arg0; i++, var_v1++) {
        var_v1->unk0 = arg0[i + 1];
        var_v1->unk1 = 0;
    }
}

void func_boss_800278F4(BossStruct2 *arg0, f32 arg1, s16 arg2, s16 arg3) {
    arg0->unkC += ((arg2 - arg0->unkC) * arg1);
    arg0->unk8 += ((arg3 - arg0->unk8) * arg1);
}

void func_boss_80027950(Struct80027A30_arg0 *arg0, u8 *arg1) {
    u8 temp_s3;
    u8 temp_v1;

    temp_s3 = D_global_asm_807FDC90->unk25;
    do {
        D_global_asm_807FDC90->unk25 = arg1[arg0->unk15] + (RandClamp(65536) % (((arg1[arg0->unk15 + 1] - arg1[arg0->unk15]) + 1)));
    } while (D_global_asm_807FDC90->unk25 == temp_s3);
    arg0->unk15 += 2;
}

void func_boss_80027A30(Struct80027A30_arg0 *arg0, u8 *arg1) {
    f32 dz, dy, dx;
    s32 d;
    s32 highest;
    u8 temp_a0;
    s16 i;

    highest = 0;
    for (i = arg1[arg0->unk15]; i <= arg1[arg0->unk15 + 1]; i++) {
        temp_a0 = D_global_asm_807FDC98->unk20[i].unk0;
        dz = gCurrentActorPointer->z_position - D_global_asm_807FDCA0->unk14[temp_a0].unk4;
        dx = gCurrentActorPointer->x_position - D_global_asm_807FDCA0->unk14[temp_a0].unk0;
        dy = gCurrentActorPointer->y_position - D_global_asm_807FDCA0->unk14[temp_a0].unk2;
        d = sqrtf(SQ(dz) + (SQ(dx) + SQ(dy)));
        if (highest < d) {
            highest = d;
            D_global_asm_807FDC90->unk25 = i;
        }
    }
    arg0->unk15 += 2;
}

extern u8 D_global_asm_8076A0B1;
extern s8 D_global_asm_8076A0B3;

typedef struct BossUnkPaaD178 {
    u8 pad0[0x4];
    s16 unk4;
    u8 pad6[0x8 - 0x6];
    s16 unk8[6]; // Unsure of array size
    u8 pad14;
    u8 unk15;
    u8 unk16;
    u8 pad17;
    u8 unk18[];
} BossUnkPaaD178;

typedef struct BossUnkPaaD17C {
    u8 unk0;
} BossUnkPaaD17C;

u8 func_boss_80027BA8(u8 *arg0, u16 arg1, f32 arg2) {
    PlayerAdditionalActorData *PaaD;
    BossUnkPaaD17C *a17C;
    u8 sp2F;
    u8 sp2E;
    BossUnkPaaD178 *a178;

    PaaD = gPlayerPointer->PaaD;
    a178 = gCurrentActorPointer->unk178;
    sp2E = FALSE;
    sp2F = TRUE;
    switch (gCurrentActorPointer->control_state) {
        case 0x54:
            sp2F = FALSE;
            if (gCurrentActorPointer->control_state_progress != 0) {
                if (currentActorTestClearFlag()) {
                    sp2F = TRUE;
                }
            } else {
                currentActorClearFlag();
                gCurrentActorPointer->control_state_progress = 1;
            }
            break;
        case 0x5F:
            playCutscene(gCurrentActorPointer, arg0[a178->unk15++], 1);
            break;
        case 0x5E:
            if (is_cutscene_active == 1) {
                camEndPath(PaaD->unk104);
            }
            D_global_asm_8076A0B3 = 0;
            gCurrentActorPointer->object_properties_bitfield &= ~4;
            D_global_asm_8076A0B1 |= 0x10;
            a178->unk4 = arg0[a178->unk15++] * 0x1E;
            break;
        case 0x5D:
            actorSetTargetSpeed(gCurrentActorPointer, arg0[a178->unk15++]);
            break;
        case 0x5C:
            a17C = gCurrentActorPointer->AAD_as_array[2];
            a17C->unk0 = arg0[a178->unk15++];
            break;
        case 0x5A:
            loadText(gCurrentActorPointer, arg0[a178->unk15], arg0[a178->unk15 + 1]);
            a178->unk15 += 2;
            break;
        case 0x42:
state_42:
            actorMoveWithinZone(0x42, D_global_asm_807FDC90->unkA, D_global_asm_807FDC90->unkE, arg1, arg2);
            if (patrolPathStep(gCurrentActorPointer->control_state, 0) == 0) {
                sp2F = FALSE;
            }
            break;
        case 0x69:
            D_global_asm_807FDC90->unk1A |= 0x20;
            break;
        case 0x6D:
            break;
        case 0x58:
            gCurrentActorPointer->object_properties_bitfield |= 4;
            break;
        case 0x59:
            gCurrentActorPointer->object_properties_bitfield &= ~4;
            break;
        case 0x51:
            playActorAnimation(gCurrentActorPointer, (arg0[a178->unk15] << 8) + arg0[a178->unk15 + 1]);
            a178->unk15 += 2;
            break;
        case 0x55:
            sp2F = FALSE;
            if (gCurrentActorPointer->control_state_progress == 0) {
                a178->unk8[0] = (arg0[a178->unk15] << 8) + arg0[a178->unk15 + 1];
                a178->unk15 += 2;
                gCurrentActorPointer->control_state_progress = 1;
            } else {
                a178->unk8[0]--;
                if (a178->unk8[0] == 0) {
                    sp2F = TRUE;
                }
            }
            break;
        case 0x23:
            sp2F = FALSE;
            if (gCurrentActorPointer->control_state_progress == 0) {
                a178->unk8[0] = arg0[a178->unk15++];
                gCurrentActorPointer->control_state_progress = 1;
                actorSetTargetSpeed(gCurrentActorPointer, D_global_asm_807FDC9C->unkD);
            } else {
                actorMoveWithinZone(0x23, D_global_asm_807FDC90->unk4->x_position, D_global_asm_807FDC90->unk4->z_position, arg1, arg2);
                a178->unk8[0]--;
                if ((a178->unk8[0] == 0) || (PaaD->unk1F0 & 0x80000)) {
                    PaaD->unk1F0 &= ~0x80000;
                    sp2F = TRUE;
                    actorSetTargetSpeed(gCurrentActorPointer, D_global_asm_807FDC9C->unkC);
                }
            }
            break;
        case 0x52:
            if (!(gCurrentActorPointer->unk6A & 1)) {
                sp2F = FALSE;
            }
            break;
        case 0x53:
            if (gCurrentActorPointer->control_state_progress == 0) {
                sp2F = FALSE;
            }
            break;
        case 0x4F:
            a178->unk16 = a178->unk15;
            break;
        case 0x50:
            a178->unk15 = a178->unk16;
            break;
        case 0x66:
            if (D_global_asm_807FDC90->unk1A & 8) {
                a178->unk15 = a178->unk16;
            }
            break;
        case 0x63:
            if (a178->unk8[arg0[a178->unk15]] != 0) {
                a178->unk8[arg0[a178->unk15]]--;
                sp2F = FALSE;
            } else {
                a178->unk15++;
            }
            break;
        case 0x62:
            a178->unk8[arg0[a178->unk15]] = arg0[a178->unk15 + 1];
            a178->unk15 += 2;
            sp2E = TRUE;
            break;
        case 0x64:
            a178->unk18[arg0[a178->unk15]] = arg0[a178->unk15 + 1];
            a178->unk15 += 2;
            sp2E = TRUE;
            break;
        case 0x68:
            D_global_asm_807FDC90->unk1A &= ~0x10;
            sp2E = TRUE;
            break;
        case 0x65:
            D_global_asm_807FDC90->unk2C = arg0[a178->unk15++];
            sp2E = TRUE;
            break;
        case 0x67:
            func_boss_80027950((Struct80027A30_arg0 *)a178, arg0);
            sp2F = FALSE;
            gCurrentActorPointer->control_state = 0x42;
            gCurrentActorPointer->control_state_progress = 0;
            goto state_42;
        case 0x4C:
            func_boss_80027A30((Struct80027A30_arg0 *)a178, arg0);
            sp2F = FALSE;
            gCurrentActorPointer->control_state = 0x42;
            gCurrentActorPointer->control_state_progress = 0;
            goto state_42;
        case 0x4B:
            D_global_asm_807FDC90->unk25++;
            if (arg0[a178->unk15 + 1] < D_global_asm_807FDC90->unk25) {
                D_global_asm_807FDC90->unk25 = arg0[a178->unk15];
            }
            a178->unk15 += 2;
            sp2F = FALSE;
            gCurrentActorPointer->control_state = 0x42;
            gCurrentActorPointer->control_state_progress = 0;
            goto state_42;
        case 0x41:
            sp2F = FALSE;
            D_global_asm_807FDC90->unk25 = arg0[a178->unk15++];
            gCurrentActorPointer->control_state = 0x42;
            gCurrentActorPointer->control_state_progress = 0;
            goto state_42;
        case 0x49:
        case 0x4A:
            sp2F = FALSE;
            switch (gCurrentActorPointer->control_state_progress) {
                case 0:
                    gCurrentActorPointer->shadow_opacity -= 0xA;
                    if (gCurrentActorPointer->shadow_opacity < 0) {
                        gCurrentActorPointer->shadow_opacity = 0;
                        gCurrentActorPointer->control_state_progress++;
                    }
                    break;
                case 1:
                    if (gCurrentActorPointer->control_state == 0x49) {
                        D_global_asm_807FDC90->unk25 = arg0[a178->unk15++];
                    } else {
                        func_boss_80027950((Struct80027A30_arg0 *)a178, arg0);
                    }
                    patrolPathStep(0x49, 0);
                    gCurrentActorPointer->x_position = D_global_asm_807FDC90->unkA;
                    gCurrentActorPointer->z_position = D_global_asm_807FDC90->unkE;
                    gCurrentActorPointer->control_state_progress++;
                    break;
                case 2:
                    gCurrentActorPointer->shadow_opacity += 0xA;
                    if (gCurrentActorPointer->shadow_opacity >= 0x100) {
                        gCurrentActorPointer->shadow_opacity = 0xFF;
                        sp2F = TRUE;
                    }
                    break;
            }
            break;
        default:
            sp2F = FALSE;
            break;
    }
    if (sp2F) {
        gCurrentActorPointer->control_state = arg0[a178->unk15++];
        gCurrentActorPointer->control_state_progress = 0;
    }
    return sp2E;
}

void func_boss_80028458(void) {
    mapTransitionToMenuOrPrevious();
}

void func_boss_80028478(u16 flagIndex, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u8 arg5) {
    s16 i;
    
    playSong(MUSIC_54_BOSS_DEFEAT, 1.0f);
    if (isFlagSet(flagIndex, FLAG_TYPE_PERMANENT)) {
        func_boss_80028458();
        return;
    }
    for (i = 0; i < 6; i++) {
        effectSetCallback(effectWispHomeUpdate);
        effectSetDuration(-1);
        effectSetDepth(1);
        effectSetSpeed((s32)D_global_asm_807FDC94);
        drawSpriteAtPosition(D_global_asm_8074E880[RandClamp(1000) % 3], 1.8f, D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->y_position + D_global_asm_807FDC94->unk15E, D_global_asm_807FDC94->z_position);
    }
    actorSpawnNodeEntryScaled(0x48, arg1, arg2, arg3, arg4, arg5, flagIndex, 0);
}

void func_boss_80028680(void) {
    hudSpawnCountdownTimer(-0x7F83, 0xD2, 0xB4);
    hudCountdownTimerStart(gCurrentActorPointer->unk11C);
}

Gfx *func_boss_800286B8(Gfx *dl, Actor *arg1) {
    f32 sp90[4][4];
    f32 sp50[4][4];
    Mtx *sp4C;
    char sp3C[13];

    sp4C = malloc(sizeof(Mtx));
    heapFreeDeferred(sp4C);
    guScaleF(sp90, 0.6f, 0.6f, 1.0f);
    guTranslateF(sp50, 100.0f, (character_change_array->unk270[3] * 4) - 0x3C, 0);
    guMtxCatF(sp90, sp50, sp90);
    guMtxF2L(sp90, sp4C);
    gSPMatrix(dl++, sp4C, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    _sprintf(sp3C, "ROUND %d", D_global_asm_80750AD4);
    gSPDisplayList(dl++, &D_1000118);
    gDPPipeSync(dl++);
    gDPSetCombineMode(dl++ , G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    dl = playerViewSetPrimaryViewport(dl++);
    return printStyledText(dl, 1, 0, 0, sp3C, 0);
}

void func_boss_80028818(void) {

}

void func_boss_80028820(void) {
    // K. Rool Tiny Phase Toes Complete
    setFlag(TEMPFLAG_K_ROOL_TOE_1_DAMAGED, FALSE, FLAG_TYPE_TEMPORARY);
    setFlag(TEMPFLAG_K_ROOL_TOE_2_DAMAGED, FALSE, FLAG_TYPE_TEMPORARY);
    setFlag(TEMPFLAG_K_ROOL_TOE_3_DAMAGED, FALSE, FLAG_TYPE_TEMPORARY);
    setFlag(TEMPFLAG_K_ROOL_TOE_4_DAMAGED, FALSE, FLAG_TYPE_TEMPORARY);
}

void func_boss_80028878(u8 *arg0) {
    A178_80028878 *a178;
    u8 sp43;
    s16 flagIndex;
    s16 var_a0_2;
    u8 var_a0;
    A17C_80028878 *a17C;

    a178 = gCurrentActorPointer->unk178;
    sp43 = current_map - MAP_KROOL_FIGHT_DK_PHASE;
    a17C = (A17C_80028878 *)gCurrentActorPointer->unk17C;
    if (gPlayerPointer->y_position < 30.0f) {
        gPlayerPointer->x_position = 780.0f;
        gPlayerPointer->y_position = 50.0f;
        gPlayerPointer->z_position = 750.0f;
        drawSpriteAtPosition(&D_global_asm_8071FE08, 1.0f, gPlayerPointer->x_position, gPlayerPointer->y_position, gPlayerPointer->z_position);
    }
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        slotQueueSetDisplayMode(5, 0, 1);
        slotQueueSetDisplayMode(2, 0, 1);
        gCurrentActorPointer->object_properties_bitfield &= 0xFFFDFFFF;
        if ((a178->unk14 == 0) || (gCurrentActorPointer->unk58 != ACTOR_BOSS_KROOL_TINY)) {
            if (!isFlagSet(TEMPFLAG_K_ROOL_TIMEOUT, FLAG_TYPE_TEMPORARY)) {
                healthRefill(0);
            }
            D_global_asm_80750AD4++;
            if (D_global_asm_80750AD4 >= 0xD) {
                sfxStopChannel(0x2B, 0);
                healthRefill(0);
                setFlag(TEMPFLAG_UNK_55, FALSE, FLAG_TYPE_TEMPORARY);
                menuTransitionToMap(MAP_KROOLS_ARENA, 0);
                D_global_asm_80750AD4 = 0;
                gCurrentActorPointer->control_state = 0x6A;
                gCurrentActorPointer->control_state_progress = 0;
            }
        }
        func_global_asm_80737638((ALBank *)D_global_asm_8076D1F8, 0x1E6, 0, 0x40, 1.0f, 0x80, (struct sndstate **)&a17C->unk4);
        func_global_asm_80737638((ALBank *)D_global_asm_8076D1F8, 0x119, 0, 0x40, 1.0f, 0x80, (struct sndstate **)&a17C->unk8);
    }

    if (volumeTriggerApplyActorState()) {
        // Hmm, some debug code commented out?
    }

    switch (gCurrentActorPointer->control_state) {
        case 0x37:
            if (gCurrentActorPointer->control_state_progress == 0) {
                hudCountdownTimerHold(gCurrentActorPointer->unk11C);
            }
            break;
        case 0x6A:
            if (gCurrentActorPointer->control_state_progress == 0) {
                playActorAnimation(gCurrentActorPointer, 0);
                gCurrentActorPointer->control_state_progress++;
            }
            break;
        case 0x6C:
            a178->unk12 |= 1;
            func_boss_80028680();
            if ((a178->unk14 != 0) && (gCurrentActorPointer->unk58 == ACTOR_BOSS_KROOL_TINY)) {
                hudCountdownTimerResume(gCurrentActorPointer->unk11C);
            }
            gCurrentActorPointer->control_state = arg0[a178->unk15];
            a178->unk15++;
            gCurrentActorPointer->control_state_progress = 0;
            break;
        default:
            if ((gCurrentActorPointer->unk11C != NULL) && (gCurrentActorPointer->unk11C->control_state == 5)) {
                func_boss_80028820();
                gCurrentActorPointer->control_state = 0x6A;
                gCurrentActorPointer->control_state_progress = 0;
                playCutscene(gCurrentActorPointer, D_boss_800359C4[sp43], 1);
                setFlag(TEMPFLAG_K_ROOL_TIMEOUT, TRUE, FLAG_TYPE_TEMPORARY);
            }
            break;
    }
    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        if (gameIsInMysteryMenuMinigameMode()) {
            setFlag(TEMPFLAG_UNK_55, FALSE, FLAG_TYPE_TEMPORARY);
        }
        var_a0 = 0x5C;
        if (!isFlagSet(TEMPFLAG_K_ROOL_DK_INTRO, FLAG_TYPE_TEMPORARY) || (var_a0 = sp43, (isFlagSet(TEMPFLAG_RESET_TINY_PHASE, FLAG_TYPE_TEMPORARY)))) {
            func_boss_80028820();
            D_global_asm_80750AD4 = 1;
            if (!isFlagSet(TEMPFLAG_K_ROOL_DK_INTRO, FLAG_TYPE_TEMPORARY)) {
                playCutscene(gCurrentActorPointer, 0x19, 1);
                setFlag(TEMPFLAG_K_ROOL_DK_INTRO, TRUE, FLAG_TYPE_TEMPORARY);
            } else {
                playCutscene(gCurrentActorPointer, D_boss_800359A0[0], 1);
            }
            setFlag(TEMPFLAG_RESET_TINY_PHASE, FALSE, FLAG_TYPE_TEMPORARY);
            setFlag(TEMPFLAG_UNK_55, TRUE, FLAG_TYPE_TEMPORARY);
        } else {
            flagIndex = var_a0 + TEMPFLAG_UNK_55;
            if (!isFlagSet(flagIndex, FLAG_TYPE_TEMPORARY)) {
                playCutscene(gCurrentActorPointer, D_boss_800359A0[sp43], 1);
                setFlag(flagIndex, TRUE, FLAG_TYPE_TEMPORARY);
            } else if (isFlagSet(TEMPFLAG_K_ROOL_TIMEOUT, FLAG_TYPE_TEMPORARY)) {
                if (isFlagSet(TEMPFLAG_K_ROOL_CRANKY_CS_PLAYED, FLAG_TYPE_TEMPORARY)) {
                    playCutscene(gCurrentActorPointer, D_boss_800359AC[sp43], 1);
                    setFlag(TEMPFLAG_K_ROOL_TIMEOUT, FALSE, FLAG_TYPE_TEMPORARY);
                } else {
                    sfxStopChannel(0x2B, 0);
                    gCurrentActorPointer->control_state = 0x6A;
                    gCurrentActorPointer->control_state_progress = 0;
                    setFlag(TEMPFLAG_K_ROOL_CRANKY_CS_PLAYED, TRUE, FLAG_TYPE_TEMPORARY);
                    menuTransitionToMap(MAP_KROOLS_ARENA, 1);
                    D_global_asm_80750AD4 -= 1;
                }
            } else {
                playCutscene(gCurrentActorPointer, D_boss_800359B8[sp43], 1);
            }
        }
    }
    if ((gCurrentPlayer->control_state == 0x67) || (sfxGetChannelVolume(0xF) > 0.1)) {
        a17C->unkE = 7500;
        a17C->unk10 = MAX(7500, a17C->unk10 - 1000);
    } else {
        a17C->unkE = MAX(8000, a17C->unkE - 100);
        a17C->unk10 = MIN(a17C->unkE, a17C->unk10 + 1000);
    }
    n_alSndpPostEvent(a17C->unk4, 8, a17C->unk10);
    n_alSndpPostEvent(a17C->unk8, 8, a17C->unk10);
    if (a17C->unkD & 0x17) {
        if ((D_global_asm_80767CC0 - a17C->unk0) >= 6U) {
            var_a0_2 = 0x1E8;
            a17C->unk0 = D_global_asm_80767CC0;
            a17C->unkC = 0;
            if (a17C->unkD & 0x10) {
                var_a0_2 = 0x42B;
            } else if (a17C->unkD & 4) {
                var_a0_2 = 0x1EA;
            } else if (a17C->unkD & 2) {
                var_a0_2 = 0x1E7;
            }
            playSound(var_a0_2, 0x58EF, 64.0f, 1.0f, 0x14, 0x80);
        }
        a17C->unkE = MIN(0x7FFF, a17C->unkE + 18000);
        a17C->unkD &= 0xFFE0;
    }
    if (a17C->unkD & 8) {
        if ((D_global_asm_80767CC0 - a17C->unk0) >= 6U) {
            if (a17C->unkC == 0) {
                a17C->unk0 = D_global_asm_80767CC0;
            }
            a17C->unkC++;
            switch (a17C->unkC) {
                case 0x3E:
                    a17C->unkC = 0;
                    a17C->unkD &= 0xFFF7;
                    // fallthrough
                case 0x1:
                case 0x10:
                case 0x1D:
                case 0x29:
                case 0x34:
                    playSound(0x1E9, 0x58EF, 64.0f, 1.0f, 0, 0x80);
                    break;
            }
        }
        a17C->unkE = MIN(0x7FFF, a17C->unkE + 18000);
    }
    if ((a178->unk12 & 1) && (hudCanRender())) {
        addActorToTextOverlayRenderArray(func_boss_800286B8, gCurrentActorPointer, 3);
    }
}

void func_boss_800290D4(u8 arg0) {
    if (arg0) {
        actorSetNodeFlag(gCurrentActorPointer, 2);
        actorSetNodeFlag(gCurrentActorPointer, 3);
    } else {
        actorClearNodeFlag(gCurrentActorPointer, 2);
        actorClearNodeFlag(gCurrentActorPointer, 3);
    }
}

void func_boss_80029140(s16* arg0) {
    s16 i = 0;
    while (D_boss_800359D0[i].unk0 != 0 && D_boss_800359D0[i].unk0 != current_map) {
        i++;
    }
    if (D_boss_800359D0[i].unk0 != 0 && D_boss_800359D0[i].unk4 == *arg0) {
        if (isFlagSet(D_boss_800359D0[i].unk2, FLAG_TYPE_TEMPORARY)) {
            *arg0 = D_boss_800359D0[i].unk5;
        }
    }
}

void func_boss_8002920C(void) {
    s16 i = 0;
    while (D_boss_800359D0[i].unk0 != 0 && D_boss_800359D0[i].unk0 != current_map) {
        i++;
    }
    if (D_boss_800359D0[i].unk0 != 0) {
        setFlag(D_boss_800359D0[i].unk2, TRUE, FLAG_TYPE_TEMPORARY);
    }
}
