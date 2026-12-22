#include "common.h"

/*
// See currentActorAnimTryIdleVariant() for details
void animClearStartFrame(Actor *, s32);
*/

typedef struct Struct80687D50 {
    u8 pad0[0x10];
    s16 *unk10;
} Struct80687D50;

void animListInit(Actor *arg0, Struct80687D50 *arg1) {
    s16 *var_s3;
    s16 temp_s4;
    s16 i;
    s32 j;
    s32 *var_s0;
    s32 *var_s1;
    GlobalASMStruct60 **var_s7;
    GlobalASMStruct60 *temp_v0;

    if (arg0->unk158 != 0) {
        if ((current_map == MAP_MAIN_MENU) || (cc_number_of_players >= 2)) {
            animListFree(&arg0->unk158);
        } else {
            return;
        }
    }
    var_s3 = arg1->unk10;
    var_s7 = &arg0->unk158;
    for (i = *var_s3++; i; i--) {
        *var_s7 = temp_v0 = malloc(sizeof(GlobalASMStruct60));
        temp_s4 = *var_s3++;
        temp_v0->unk1C = 0;
        temp_v0->unkC = 0;
        temp_v0->unk10 = 0.0f;
        temp_v0->unk14 = 0.0f;
        temp_v0->unk18 = 0;
        temp_v0->unk1A = 0;
        temp_v0->unk22 = 1;
        temp_v0->unk20 = 0;
        temp_v0->unk21 = 0;
        temp_v0->unkA = temp_s4;
        temp_v0->unk1E = temp_s4;
        temp_v0->unk8 = *var_s3++;
        var_s7 = &temp_v0->next;
        temp_v0->unk23 = *var_s3++;
        temp_v0->unk0 = malloc(temp_s4 * 4);
        temp_v0->unk4 = malloc(temp_s4 * 4);
        var_s0 = temp_v0->unk0;
        var_s1 = (s32 *)temp_v0->unk4;
        for (j = 0; j < temp_s4; j++) {
            *var_s1 = *var_s0 = (s32)(getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, *var_s3, 1U, 0U));
            var_s0++;
            var_s1++;
            var_s3++;
        }
    }
    *var_s7 = NULL;
}

Gfx *animSetSegments(Gfx *dl, Actor *arg1) {
    GlobalASMStruct60 *current;

    current = arg1->unk158;
    while (current != NULL) {
        if (current->unk23 != 0) {
            void* temp2 = (void *)current->unk0[current->unkC];
            gSPSegment(dl++, current->unk8, osVirtualToPhysical(temp2));
        }
        current = current->next;
    }
    return dl;
}

void animListUpdate(Actor *arg0) {
    GlobalASMStruct60 *phi_s0;

    phi_s0 = arg0->unk158;
    while (phi_s0) {
        if (phi_s0->unk22 == 0) {
            animNodeAdvanceTime(phi_s0);
        }
        phi_s0 = phi_s0->next;
    }
}

void animNodeAdvanceTime(GlobalASMStruct60 *arg0) {
    s32 temp_f10;
    s32 temp_lo;
    s32 var_a3;
    s32 temp_v0_5;
    s32 temp;

    switch (arg0->unk20) {
        case 0:
            arg0->unk14 += arg0->unk10;
            temp_f10 = arg0->unk14;
            arg0->unkC += temp_f10;
            arg0->unk14 -= temp_f10;
            if (arg0->unkC >= arg0->unk1E) {
                temp_lo = arg0->unkC / arg0->unk1E;
                arg0->unk1A += temp_lo;
                if ((arg0->unk1A >= arg0->unk18) && (arg0->unk18 != -1)) {
                    arg0->unkC = arg0->unk1E - 1;
                    arg0->unk22 = 1;
                    arg0->unk14 = 1.0f;
                    if (arg0->unk21 == 1) {
                        arg0->unk20 = 1;
                    }
                } else {
                    switch (arg0->unk21) {
                        case 0:
                            arg0->unkC %= arg0->unk1E;
                            if (arg0->unkC < arg0->unk1C) {
                                arg0->unkC = arg0->unk1C;
                            }
                            break;
                        case 1:
                            if (temp_lo != 0) {
                                arg0->unk20 = 1;
                                arg0->unkC = arg0->unk1E - 1;
                                arg0->unk14 = 1.0f;
                            }
                            break;
                    }
                }
            }
            break;
        case 1:
            arg0->unk14 -= arg0->unk10;
            if (arg0->unk14 < 0.0) {
                temp_v0_5 = (s32)arg0->unk14 - 1;
                arg0->unkC += temp_v0_5;
                arg0->unk14 -= temp_v0_5;
            }
            if (arg0->unkC < 0) {
                arg0->unk1A += ((-arg0->unkC / arg0->unk1E) + 1);
                if ((arg0->unk1A >= arg0->unk18) && (arg0->unk18 != -1)) {
                    arg0->unkC = 0;
                    arg0->unk22 = 1;
                    arg0->unk14 = 0.0f;
                    if (arg0->unk21 == 1) {
                        arg0->unk20 = 0;
                    }
                } else {
                    switch (arg0->unk21) {
                        case 0:
                            arg0->unkC = -arg0->unkC % (arg0->unk1E - 1);
                            if (arg0->unkC != 0) {
                                arg0->unkC = (arg0->unk1E - arg0->unkC) - 1;
                            }
                            break;
                        case 1:
                            temp = (-arg0->unkC / arg0->unk1E) + 1;
                            if (temp) {
                                arg0->unkC = 0;
                                arg0->unk20 = 0;
                                if (arg0->unkC < arg0->unk1C) {
                                    arg0->unkC = arg0->unk1C;
                                }
                                arg0->unk14 = 0.0f;
                            }
                            break;
                    }
                }
            }
            break;
    }
}

s32 animGetNodeItem(Actor *actor, s32 arg1, s16 arg2) {
    GlobalASMStruct60 *temp_v0 = animGetNodeByIndex(actor, arg1);

    if (!temp_v0) {
        return 0;
    }
    return temp_v0->unk0[arg2];
}

void animSetNodeItem(Actor *actor, s32 arg1, s16 arg2, void *arg3) {
    GlobalASMStruct60 *temp_v0 = animGetNodeByIndex(actor, arg1);

    if ((temp_v0) && (arg2 < temp_v0->unkA)) {
        temp_v0->unk0[arg2] = (s32)arg3;
    }
}

void animSetSpeed(Actor* actor, s32 arg1, f32 arg2) {
    GlobalASMStruct60 *temp_v0 = animGetNodeByIndex(actor, arg1);

    if (temp_v0) {
        temp_v0->unk10 = arg2;
    }
}

void animSetDirection(Actor *actor, s32 arg1, u8 arg2) {
    GlobalASMStruct60 *temp_v0 = animGetNodeByIndex(actor, arg1);

    if (temp_v0) {
        temp_v0->unk20 = arg2;
    }
}

void animSetLoopMode(Actor* actor, s32 arg1, u8 arg2) {
    GlobalASMStruct60 *temp_v0 = animGetNodeByIndex(actor, arg1);

    if (temp_v0) {
        temp_v0->unk21 = arg2;
    }
}

void animSetFrameAndSubframe(Actor* actor, s32 arg1, s16 arg2, f32 arg3) {
    GlobalASMStruct60 *temp_v0 = animGetNodeByIndex(actor, arg1);

    if (temp_v0) {
        temp_v0->unkC = arg2;
        temp_v0->unk14 = arg3;
    }
}

void animSetLoopLimit(Actor* actor, s32 arg1, s16 arg2) {
    GlobalASMStruct60 *temp_v0 = animGetNodeByIndex(actor, arg1);

    if (temp_v0) {
        temp_v0->unk18 = arg2;
        temp_v0->unk1A = 0;
        temp_v0->unk22 = 0;
    }
}

void animSetFinished(Actor* actor, s32 arg1, u8 arg2) {
    GlobalASMStruct60 *temp_v0 = animGetNodeByIndex(actor, arg1);

    if (temp_v0) {
        temp_v0->unk22 = arg2;
    }
}

void animSetStartFrame(Actor* actor, s32 arg1, s16 arg2) {
    GlobalASMStruct60 *temp_v0 = animGetNodeByIndex(actor, arg1);

    if (temp_v0) {
        temp_v0->unk1C = arg2;
    }
}

void animSetEndFrame(Actor* actor, s32 arg1, s16 arg2) {
    GlobalASMStruct60 *temp_v0 = animGetNodeByIndex(actor, arg1);

    if (temp_v0) {
        temp_v0->unk1E = arg2;
    }
}

void animResetEndFrame(Actor* actor, s32 arg1) {
    GlobalASMStruct60 *temp_v0 = animGetNodeByIndex(actor, arg1);

    if (temp_v0) {
        temp_v0->unk1E = temp_v0->unkA;
    }
}

void animClearStartFrame(Actor* actor, s32 arg1) {
    GlobalASMStruct60 *temp_v0 = animGetNodeByIndex(actor, arg1);

    if (temp_v0) {
        temp_v0->unk1C = 0;
    }
}

s32 animIsPlaying(Actor* actor, s32 arg1) {
    GlobalASMStruct60 *temp_v0 = animGetNodeByIndex(actor, arg1);

    if (!temp_v0) {
        return FALSE;
    }
    // Absolutely baffling why they wrote it like this
    return temp_v0->unk22 == 0 ? TRUE : FALSE;
}

GlobalASMStruct60 *animGetNodeByIndex(Actor *arg0, s32 arg1) {
    GlobalASMStruct60 *current = arg0->unk158;
    while (arg1) {
        if (current) {
            arg1--;
            current = current->next;
        } else {
            return NULL;
        }
    }
    return current;
}

void animListFree(GlobalASMStruct60 **arg0) {
    GlobalASMStruct60 *next;
    GlobalASMStruct60 *temp_s2;
    GlobalASMStruct60 *current;
    s32 i;

    current = *arg0;
    while (current) {
        temp_s2 = current->unk4;
        for (i = 0; i < current->unkA; i++) {
            // TODO: Kinda janky
            assetFreeBuffer((void *)(((s32*)&temp_s2->unk0)[i]), 0x1E6, 0x2C);
        }
        free(current->unk0);
        free(current->unk4);
        next = current->next;
        free(current);
        current = next;
    }
    *arg0 = NULL;
}
