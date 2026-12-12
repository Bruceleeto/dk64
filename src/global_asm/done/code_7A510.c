#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 (*unk4)(Actor *, Actor *, void *);
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
} Struct80675810;

typedef struct {
    s16 unk0;
    s16 unk2;
    Struct80675810 *unk4;
} GlobalASMStruct57;

void *actorCollisionFindTableEntry(GlobalASMStruct57 *arg0, s16 arg1, s16 arg2);

typedef struct {
    GlobalASMStruct57 *unk0;
    s32 unk4;
} Struct8074C604;

extern Struct8074C604 D_global_asm_8074C604[];

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    GlobalASMStruct57 *unk4;
} GlobalASMStruct56;

extern GlobalASMStruct56 D_global_asm_8074C608[];


typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Struct80675810_arg1_unk10;

typedef struct {
    s32 unk0;
    s32 unk4;
    Actor *unk8;
    s32 unkC;
    Struct80675810_arg1_unk10 *unk10;
    s32 unk14;
    s32 unk18;
} Struct80675810_arg1;

typedef struct {
    s16 unk0;
    s16 unk2;
    s8 unk4;
    s8 unk5;
    u8 unk6;
    u8 unk7;
    void (*unk8)(Actor*, Actor*, u8, u8);
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
} Struct8074ABCC;

extern Struct8074ABCC D_global_asm_8074ABCC[];

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 unk8;
    s8 unk9;
    u8 unkA;
    s8 unkB;
} Struct80748FE8;

extern Struct80748FE8 D_global_asm_80748FE8[];

typedef struct {
    u16 unk0; // Actor behaviour
    u8 unk2;
    u8 unk3;
    u16 unk4;
} Struct80748F58;

extern s8 D_global_asm_80748E50[];
extern Struct80748F58 D_global_asm_80748F58[];

typedef struct {
    s16 unk0;
    s16 unk2;
} GlobalASMStruct55;

extern GlobalASMStruct55 D_global_asm_8074D0C4[];

void actorCollisionProcessHit(Actor *arg0, Struct80675810_arg1 *arg1) {
    Actor *temp_s2;
    Struct80675810 *var_s1;
    s32 var_s4;
    u8 var_v1;
    s32 i;
    s32 temp;
    void *temp_2; // TODO: Possibly actor
    s32 temp_3;
    s32 temp_4;
    PlayerAdditionalActorData* paad;

    temp_s2 = arg1->unk8;
    i = 0;
    var_s4 = FALSE;
    if ((actorTableContains(temp_s2) != 0) && (temp_s2->unk54 == arg1->unk10->unk18)) {
        temp_2 = D_global_asm_8074C604[arg0->unk58].unk0;
        if (temp_2 == NULL) {
            if (temp_s2->object_properties_bitfield & 0x20000) {
                actorCollisionRecordDefaultHit(temp_s2);
            }
        } else {
            var_s1 = actorCollisionFindTableEntry(temp_2, temp_s2->unk58, temp_s2->interactable);
            if ((!(temp_s2->object_properties_bitfield & 0x80000) && !(arg0->object_properties_bitfield & 0x80000)) || ((arg0 != temp_s2->unk11C) && (temp_s2 != arg0->unk11C))) {
                if (var_s1 == NULL) {
                    if (temp_s2->object_properties_bitfield & 0x20000) {
                        actorCollisionRecordDefaultHit(temp_s2);
                    }
                } else {
                    while (!var_s4) {
                        if ((var_s1[i].unk0 & arg0->unk132) && (var_s1[i].unk2 & temp_s2->unk132)) {
                            if (var_s1[i].unk4 != NULL) {
                                var_v1 = var_s1[i].unk4(arg0, temp_s2, arg1);
                            } else {
                                var_v1 = 1;
                            }
                            if (var_v1 != 0) {
                                temp = var_s1[i].unk8;
                                temp_4 = D_global_asm_807FBB70.unk200;
                                temp_3 = D_global_asm_807FBB70.unk201;
                                if (temp_4 < temp) {
                                    D_global_asm_807FBB70.unk1FC = temp_s2;
                                    D_global_asm_807FBB70.unk200 = var_s1[i].unk8;
                                }
                                if (temp_3 < 0xF) {
                                    D_global_asm_807FBB70.unk204[D_global_asm_807FBB70.unk201] = temp_s2;
                                    D_global_asm_807FBB70.unk244[D_global_asm_807FBB70.unk201] = var_s1[i].unk9;
                                    D_global_asm_807FBB70.unk201++;
                                    if (temp_s2->interactable & 1) {
                                        paad = temp_s2->PaaD;
                                        if (paad->unkD4 != 0) {
                                            if ((D_global_asm_8074C608[arg0->unk58].unk0 != 0) && (((D_global_asm_807FBB70.unk243[D_global_asm_807FBB70.unk201] == 5)) || (D_global_asm_807FBB70.unk243[D_global_asm_807FBB70.unk201] == 0xF))) {
                                                D_global_asm_807FBB70.unk201--;
                                            }
                                        }
                                        if ((arg0->interactable & 2) && (actorTypeStopsPlayerOnContact(arg0->unk58) != 0)) {
                                            temp_s2->unk64 |= 0x1000;
                                        }
                                    }
                                }
                                switch (var_s1[i].unkA) {
                                    case 0:
                                    case 2:
                                        var_s4 = TRUE;
                                        break;
                                }
                            }
                        }
                        if (var_s1[i].unkA == 0) {
                            var_s4 = TRUE;
                        }
                        i++;
                    }
                    if (arg0->object_properties_bitfield & 0x20000000) {
                        D_global_asm_807FBB70.unk200 = 1;
                    }
                    if ((D_global_asm_807FBB70.unk200 == 6) || (D_global_asm_807FBB70.unk200 == 7)) {
                        actorApplyDamage(arg0, temp_s2);
                    }
                    actorCollisionRunInteractionTable(arg0, temp_s2);
                }
            }
        }
    }
}

void actorCollisionRunInteractionTable(Actor *arg0, Actor *arg1) {
    s32 found2;
    s32 found;
    s32 i, j;

    found = FALSE;
    i = 0;
    while (!found) {
        if (actorCollisionPatternMatches(arg0->unk58, arg0->interactable, D_global_asm_8074ABCC[i].unk0)) {
            if (actorCollisionPatternMatches(arg1->unk58, arg1->interactable, D_global_asm_8074ABCC[i].unk2)) {
                if (D_global_asm_8074ABCC[i].unk4 == -1 || D_global_asm_8074ABCC[i].unk4 == D_global_asm_807FBB70.unk200) {
                    if (D_global_asm_8074ABCC[i].unk5 != -1) {
                        found2 = FALSE;
                        j = 0;
                        while (!found2 && j < D_global_asm_807FBB70.unk201) {
                            if (arg1 == D_global_asm_807FBB70.unk204[j] && D_global_asm_807FBB70.unk244[j] == D_global_asm_8074ABCC[i].unk5) {
                                found2 = TRUE;
                            } else {
                                j++;
                            }
                        }
                    } else {
                        found2 = TRUE;
                    }
                    if (found2) {
                        D_global_asm_8074ABCC[i].unk8(arg0, arg1, D_global_asm_8074ABCC[i].unk4, D_global_asm_8074ABCC[i].unk5);
                        switch (D_global_asm_8074ABCC[i].unkC) {
                            case 0:
                            case 2:
                                found = TRUE;
                                break;
                        }
                    }
                }
            }
        }
        if (D_global_asm_8074ABCC[i].unkC == 0) {
            found = TRUE;
        }
        i++;
    }
}

s32 actorCollisionPatternMatches(s16 arg0, s16 arg1, s16 arg2) {
    if (arg2 == arg0) {
        return TRUE;
    }
    switch (arg2) {
        case -1:
            if (arg1 == 1) {
                return TRUE;
            }
            break;
        case -2:
            if (arg1 == 2) {
                return TRUE;
            }
            break;
        case -8:
            if (arg1 == 0x80) {
                return TRUE;
            }
            break;
        case -3:
            if (arg1 == 4) {
                return TRUE;
            }
            break;
        case -4:
            if (arg1 == 8) {
                return TRUE;
            }
            break;
        case -5:
            if (arg1 == 0x10) {
                return TRUE;
            }
            break;
        case -6:
            if (arg1 == 0x20) {
                return TRUE;
            }
            break;
        case -7:
            if (arg1 == 0x40) {
                return TRUE;
            }
            break;
    }
    return FALSE;
}

void actorCollisionRecordDefaultHit(Actor *arg0) {
    if (D_global_asm_807FBB70.unk200 < 2) {
        D_global_asm_807FBB70.unk1FC = arg0;
        D_global_asm_807FBB70.unk200 = 1;
    }
    if (D_global_asm_807FBB70.unk201 < 0xF) {
        D_global_asm_807FBB70.unk204[D_global_asm_807FBB70.unk201] = arg0;
        D_global_asm_807FBB70.unk244[D_global_asm_807FBB70.unk201] = 2;
        D_global_asm_807FBB70.unk201++;
    }
}

void actorApplyDamage(Actor *arg0, Actor *arg1) {
    arg0->health -= arg1->unk136;
    if (arg0->health <= 0) {
        D_global_asm_807FBB70.unk200 = 9;
        return;
    }
    if (D_global_asm_807FBB70.unk200 == 6) {
        D_global_asm_807FBB70.unk200 = 4;
    }
    if (D_global_asm_807FBB70.unk200 == 7) {
        D_global_asm_807FBB70.unk200 = 5;
    }
}

void *actorCollisionFindTableEntry(GlobalASMStruct57 *arg0, s16 arg1, s16 arg2) {
    s16 temp_s1;
    void *temp_s2;
    s32 temp;

    do {
        temp_s1 = arg0->unk0;
        temp_s2 = arg0->unk4;
        temp = actorCollisionPatternMatches(arg1, arg2, temp_s1);
        arg0++;
    } while (!temp && temp_s1);

    return temp_s2;
}

void actorCollisionCheckBoundingBoxes(Actor *arg0) {
    AnimationStateUnk0 *temp_v0;
    s32 i;
    s16 temp_f6;
    s32 var_a1;
    s32 var_a3;
    PlayerAdditionalActorData *PaaD;
    u8 unk0;
    u8 var_t3;
    s32 temp;

    temp_v0 = arg0->animation_state->unk0;
    var_a1 = FALSE;
    i = 0;
    PaaD = arg0->additional_actor_data;
    temp_f6 = temp_v0->unk4;
    var_a3 = FALSE;
    var_t3 = TRUE;

    temp = temp_v0->unk10;
    if (temp == -1) {
        arg0->unk132 = 0;
        return;
    }

    if (PaaD->unk11E != -1) {
        i = PaaD->unk11E;
        var_a3 = TRUE;
    }

    do {
        if (D_global_asm_80748FE8[i].unk0 == -1) {
            var_a1 = TRUE;
        } else if (temp_v0->unk10 == D_global_asm_80748FE8[i].unk0) {
            if ((temp_f6 >= D_global_asm_80748FE8[i].unk2) && (D_global_asm_80748FE8[i].unk4 >= temp_f6)) {
                arg0->unk132 = D_global_asm_80748FE8[i].unk6;
                arg0->unk136 = D_global_asm_80748FE8[i].unk8;
                if (D_global_asm_80748FE8[i].unkA & 1) {
                    arg0->unk64 |= 0x80;
                } else {
                    arg0->unk64 &= ~0x80;
                }
                actorCollisionUpdateNodeFlags(arg0, D_global_asm_80748FE8[i].unk9);
                if (var_t3) {
                    PaaD->unk11E = i;
                } else {
                    PaaD->unk11E = -1;
                }
                return;
            }
            var_t3 = FALSE;
        }
        if (var_a3) {
            i = 0;
            var_a3 = FALSE;
            var_a1 = FALSE;
        } else {
            i++;
        }
    } while (!var_a1);

    arg0->unk132 = 0;
    arg0->unk136 = 0;
}

void actorCollisionUpdateNodeFlags(Actor *arg0, u8 arg1) {
    s16 i;
    s32 found;
    s8 *var_s3;

    actorCollisionOverrideNodeFlagSet(arg0, &arg1);
    actorClearAllNodeFlags(arg0);
    var_s3 = &D_global_asm_80748E50[arg1 * 9];
    while (var_s3[0] != -1) {
        actorSetNodeFlag(arg0, var_s3[0]);
        found = FALSE;
        i = 0;
        while (i < 0x18 && !found) {
            if ((arg0->unk58 == D_global_asm_80748F58[i].unk0) && ((var_s3[0] == D_global_asm_80748F58[i].unk2))) {
                actorSetNodeValue(arg0, var_s3[0], D_global_asm_80748F58[i].unk4);
                found = TRUE;
            } else {
                actorSetNodeValue(arg0, var_s3[0], 0);
                i++;
            }
        }
        var_s3++;
    }
}

void actorCollisionOverrideNodeFlagSet(Actor *arg0, u8 *arg1) {
    if ((current_map == MAP_FUNGI_DOGADON) && (arg0->unk58 == ACTOR_CHUNKY) && (arg0->control_state == 0x1E)) {
        *arg1 = 0x15;
    }
}

void actorInitHealth(Actor *arg0) {
    arg0->health = D_global_asm_8074D0C4[arg0->unk58].unk0;
}

void actorInitDamage(Actor *arg0) {
    arg0->unk136 = D_global_asm_8074D0C4[arg0->unk58].unk2;
}

u8 actorGetInvulnBlocksDamage(Actor *arg0) {
    return D_global_asm_8074C608[arg0->unk58].unk0;
}

s32 actorTypeStopsPlayerOnContact(s16 arg0) {
    // Actor behaviour: Klump, Robo-Kremling, Kosha
    if ((arg0 == ACTOR_KLUMP) || (arg0 == ACTOR_ROBO_KREMLING) || (arg0 == ACTOR_KOSHA)) {
        return FALSE;
    }
    return TRUE;
}
