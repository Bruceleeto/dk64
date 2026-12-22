#include "common.h"
void portNatForget(void *p);

void controllerAnimSetStateRemapDirect(Actor*, s16, f32, f32);
void controllerAnimSetState(Actor*, s16, f32, f32);
void controllerAnimSetFromTable(Actor*, s32, f32, u8);

extern u8 D_global_asm_80746D5C;

extern u8 *D_global_asm_807F5AF0;
extern s32 D_global_asm_807F5AF4;
extern u16 *D_global_asm_807FBB54;

void *controllerAnimStateLoadAsset(Actor *, s32, u8);

void gfxSwapGeometryModeCullBits(Gfx *, Gfx *);
void controllerBuildSubcommandList(Gfx *, Gfx *, Struct80614C38 **); /* extern */
void controllerCommandRelocateAssets(Gfx *, Gfx *);           /* extern */
void animListInit(s32, void *);            /* extern */
extern Struct807FB630 D_global_asm_807FB630[];
extern void *D_global_asm_807FB634;
extern u16 D_global_asm_807FBB30;
extern u16 D_global_asm_807FBB32;
extern s32 D_global_asm_80746B64;

void *controllerAnimStateLoadAsset(Actor *arg0, s32 arg1, u8 arg2) {
    s32 delta;
    s32 i;
    ActorModelHeader *temp_v0;

    for (i = 0; i < D_global_asm_807FBB30; i++) {
        if (((s32)arg1 == (s32)D_global_asm_807FB630[i].unk0) && (arg2 == D_global_asm_807FB630[i].unk8)) {
            D_global_asm_807FB630[i].unk2++;
            animListInit((s32)arg0, D_global_asm_807FB630[i].unk4);
            return D_global_asm_807FB630[i].unk4;
        }
    }
    if ((s32) D_global_asm_807FBB32 >= 0x20) {
        return D_global_asm_807FB634;
    }
    temp_v0 = getPointerTableFile(5, arg1 - 1, 1U, 1U);
    D_global_asm_807FB630[i].unk0 = arg1;
    D_global_asm_807FBB30++;
    D_global_asm_807FB630[i].unk8 = arg2;
    D_global_asm_807FB630[i].unk2 = 1;
    D_global_asm_807FB630[i].unk4 = (s32 *)temp_v0;
    delta = ((s32)temp_v0 - (s32)temp_v0->unk0) + sizeof(ActorModelHeader);
    temp_v0->unk0 += delta;
    temp_v0->unk4_raw += delta;
    for (i = 0; i < temp_v0->unk21; i++) {
        temp_v0->unk4[i] += delta;
    }
    if (temp_v0->unk8 != NULL) {
        temp_v0->unk8 += delta;
    } else {
        temp_v0->unk8 = (s32)&D_global_asm_80746B64;
        temp_v0->bone_count = 1;
    }
    temp_v0->unkC += delta;
    temp_v0->unk10 += delta;
    controllerBuildSubcommandList((Gfx *)(*temp_v0->unk4), (Gfx *)temp_v0->unk4, &temp_v0->unk14);
    renderReplaceSegment6Commands((Gfx *)(*temp_v0->unk4), (Gfx *)temp_v0->unk4);
    controllerCommandRelocateAssets((Gfx *)(*temp_v0->unk4), (Gfx *)temp_v0->unk4);
    animListInit((s32)arg0, temp_v0);
    if (arg2 & 1) {
        gfxSwapGeometryModeCullBits((Gfx *)(*temp_v0->unk4), (Gfx *)temp_v0->unk4);
#ifdef TARGET_PC
        portNatForget((void *)(*temp_v0->unk4)); // mirrored: its list is no longer the converted one
#endif
    }
    return temp_v0;
}



// Displaylist stuff, searching a DL for 0xD9 (G_GEOMETRYMODE) commands
void gfxSwapGeometryModeCullBits(Gfx *dl, Gfx *end) {
    s32 clear;
    s32 inv;
    u32 temp;
    u32 w0;
    u32 orig;
    u32 x;
    u32 bits;
    s32 back = G_CULL_BACK;

    while (dl != end) {
        temp = dl->words.w0 >> 24;
        w0 = dl->words.w0;
        bits = x = dl->words.w1;
        if (temp == G_GEOMETRYMODE) {
            orig = w0;
            if (bits == 0) {
                inv = ~orig;
                inv = inv & 0xFFFFFF;
                clear = inv;
                bits = clear & G_CULL_BOTH;
                if (bits == G_CULL_FRONT) {
                    clear = clear | G_CULL_BACK;
                    clear &= ~G_CULL_FRONT;
                    dl->words.w0 = ~clear | (G_GEOMETRYMODE << 24);
                } else if (bits == back) {
                    clear = clear | G_CULL_FRONT;
                    clear &= ~G_CULL_BACK;
                    dl->words.w0 = ~clear | (G_GEOMETRYMODE << 24);
                }
            } else {
                temp = bits & G_CULL_BOTH;
                if (temp == G_CULL_FRONT) {
                    dl->words.w1 |= G_CULL_BACK;
                    dl->words.w1 &= ~G_CULL_FRONT;
                } else if (temp == back) {
                    dl->words.w1 |= G_CULL_FRONT;
                    dl->words.w1 &= ~G_CULL_BACK;
                }
            }
        }
        dl++;
    }
}

void controllerAnimLoadStateAsset(Actor *actor, s16 arg1) {
    if (actor->unk50 == 0) {
        actor->unk50 = (u32)(controllerAnimStateLoadAsset(actor, arg1, 0));
    }
}

void controllerAnimLoadStateAsset1(Actor *actor, s16 arg1) {
    if (actor->unk50 == 0) {
        actor->unk50 = (u32)(controllerAnimStateLoadAsset(actor, arg1, 1));
    }
}

void controllerAnimFreeStateAsset(Actor *actor) {
    if (actor->unk50 != 0) {
        controllerAnimFreeModel(actor, 2);
        actor->unk50 = 0;
    }
}

// Displaylist stuff, looks for 0xDE (G_DL) commands in a loop
void controllerBuildSubcommandList(Gfx *arg0, Gfx *arg1, Struct80614C38 **arg2) {
    Gfx *dl;
    Gfx *cmd;
    Struct80614C38 *node;
    u32 segment;
    u8 found;
    u32 var_v0;
    u32 w0;
    s32 var_a0;

    for (dl = arg0; dl != arg1; dl++) {
        w0 = dl->words.w0 >> 0x18;
        var_v0 = w0;
        var_a0 = (dl->words.w0 >> 0x10) & 0xFF;
        if (var_v0 == G_DL && var_a0 == G_DL_NOPUSH) {
            segment = (dl->words.w1 << 4) >> 0x1C;
            cmd = arg0;
            found = FALSE;
            while (!found && cmd != arg1) {
                w0 = cmd->words.w0;
                if ((w0 >> 0x18) == 0 && cmd->words.w1 == segment) {
                    found = TRUE;
                } else {
                    cmd++;
                }
            }
            node = malloc(0x10);
            *arg2 = node;
            arg2 = &node->unkC;
            node->unk8 = segment;
            node->unk0 = dl + 1;
            node->unk4 = cmd;
        }
    }
    *arg2 = NULL;
}

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct80613358;

void controllerSetCommand(Actor *arg0, s32 arg1, Struct80613358 *arg2) {
    Struct80613358 *dst;
    Struct80613358 *base;

    if (arg0->object_properties_bitfield & 0x10) {
        return;
    }
    base = ((Struct80613358 **) arg0->unk0->unk4)[0];
    dst = &base[arg1];
    if ((arg2->unk0 == dst->unk0) && (arg2->unk4 == dst->unk4)) {
        return;
    }
#ifdef TARGET_PC
    portNatForget(base); // the list changes: the converted one no longer matches
#endif
    memcpy(dst, arg2, 8);
}

// Displaylist stuff, looks for 0xFD (G_SETTIMG) commands in a loop
// Possibly the code responsible for loading textures dynamically
void controllerCommandRelocateAssets(Gfx *arg0, Gfx *arg1) {
    u32 var_v0;

    while (arg0 != arg1) {
        var_v0 = arg0->words.w0 >> 0x18;
        if (var_v0 == G_SETTIMG && ((arg0->words.w1 << 4) >> 0x1C) == 0) {
            arg0->words.w1 = (unsigned int)(getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, arg0->words.w1, 0, 0));
        }
        arg0++;
    }
}

extern u16 D_global_asm_807FBB30;

u16 controllerLookupModelAssetId(Actor *arg0) {
    Actor_unk0 *var_v0 = arg0->unk0;
    s32 searchIndex;

    searchIndex = D_global_asm_807FBB30;
    while (searchIndex >= 0) {
        if ((s32)var_v0 == (s32)D_global_asm_807FB630[searchIndex].unk4) {
            break;
        }
        searchIndex--;
    }
    if (searchIndex >= 0) {
        return D_global_asm_807FB630[searchIndex].unk0;
    }
    return 0;
}

s32 controllerAnimInit(Actor *arg0, u16 arg1) {
    s32 temp_a3;
    s32 i;
    f32 scale;
    ActorAnimationState *temp_v0_2;
    ActorAnimationState *temp_v1;
    ActorModelHeader *temp_v0;

    temp_v0 = controllerAnimStateLoadAsset(arg0, arg1, 0);
    if (temp_v0) {
        arg0->unk0 = (Actor_unk0 *)temp_v0;
        arg0->unk4C = 0;
        arg0->unk50 = 0;
        temp_v0_2 = malloc(0x170 + (temp_v0->bone_count * sizeof(ActorAnimationState_unk170)));
        arg0->animation_state = temp_v0_2;
        arg0->animation_state->unk0 = &temp_v0_2->unk90[0];
        arg0->animation_state->unk4 = &temp_v0_2->unk90[1];
        arg0->animation_state->unk8 = &temp_v0_2->unk90[2];
        arg0->animation_state->unkC = &temp_v0_2->unk90[3];
        arg0->animation_state->bone_arrays[0] = (Mtx *)&temp_v0_2->unk170;
        temp_v1 = arg0->animation_state;
        temp_v1->bone_arrays[1] = temp_v1->bone_arrays[0] + temp_v0->bone_count;
        for (i = 0; i < temp_v0->bone_count; i++) {
            guMtxIdent(arg0->animation_state->bone_arrays[0] + i);
            guMtxIdent(arg0->animation_state->bone_arrays[1] + i);
        }
        guMtxIdentF((float (*)[4])&arg0->unkC);
        temp_v1 = arg0->animation_state;
        scale = 0.15f;
        temp_v1->unk1C = 0;
        temp_v1->unk20 = 0;
        temp_v1->unk24 = 0;
        temp_v1->scale_x = scale;
        temp_v1->scale_y = scale;
        temp_v1->scale_z = scale;
        temp_v1->unk0->unk4 = 0.0f;
        temp_v1->unk0->unk8 = 0.0f;
        temp_v1->unk0->unk0 = 0;
        // 1
        temp_v1->unk0->unk10 = -1;
        temp_v1->unk0->unk1C = 0;
        temp_v1->unk0->unk14 = 0.0f;
        temp_v1->unk0->unk18 = 0.0f;
        temp_v1->unk0->unk24 = 1.0f;
        temp_v1->unk0->unk34 = 0.0f;

        temp_v1->unk4->unk0 = 0;
        temp_v1->unk4->unk34 = 0.0f;

        temp_v1->unk8->unk0 = 0;
        temp_v1->unk8->unk34 = 0.0f;

        temp_v1->unkC->unk0 = 0;
        temp_v1->unkC->unk34 = 0.0f;

        temp_v1->unk68 = 0;
        temp_v1->unk64 = 0;

        temp_v1->unk70 = 0;
        temp_v1->unk78 = 0;
        temp_v1->unk7C = 0;
        temp_v1->unk84 = 0;
        temp_v1->unk88 = 0;

        temp_v1->unk10 = 0.0f;
        temp_v1->unk44 = 0.0f;
        temp_v1->unk58 = 0.0f;
        temp_v1->unk48 = 1.0f;
        temp_v1->unk80 = 0;
        return 1;
    }
    return 0;
}

void controllerAnimCacheFree(Actor *, AnimationStateUnk0 *);

void controllerAnimFree(Actor *arg0) {
    controllerAnimFreeModel(arg0, 0);
    controllerAnimFreeModel(arg0, 1);
    controllerAnimFreeModel(arg0, 2);
    animListFree(&arg0->unk158);
    controllerAnimCacheFree(arg0, arg0->animation_state->unk0);
    controllerAnimCacheFree(arg0, arg0->animation_state->unk4);
    controllerAnimCacheFree(arg0, arg0->animation_state->unk8);
    controllerAnimCacheFree(arg0, arg0->animation_state->unkC);
    if (arg0->animation_state->unk1C != NULL) {
        heapFreeDeferred(arg0->animation_state->unk1C);
    }
    if (arg0->animation_state->unk20 != NULL) {
        heapFreeDeferred(arg0->animation_state->unk20);
    }
    if (arg0->animation_state->unk24 != NULL) {
        heapFreeDeferred(arg0->animation_state->unk24);
    }
    heapFreeDeferred(arg0->animation_state);
}

// Displaylist stuff, looks for 0xFD (G_SETTIMG) commands in a loop
void controllerAnimFreeModel(Actor *arg0, u8 arg1) {
    ActorModelHeader *model;
    s32 i;
    Gfx *dl;
    Gfx *end;
    u32 cmd;

    switch (arg1) {
        case 0:
            model = (ActorModelHeader *)arg0->unk0;
            arg0->unk0 = NULL;
            break;
        case 1:
            model = (ActorModelHeader *)arg0->unk4C;
            arg0->unk4C = 0;
            break;
        case 2:
            model = (ActorModelHeader *)arg0->unk50;
            arg0->unk50 = 0;
            break;
    }
    if (model != NULL) {
        for (i = 0; i < 0x20; i++) {
            if ((s32 *)model == D_global_asm_807FB630[i].unk4) {
                break;
            }
        }
        if (i != 0x20) {
            if (--D_global_asm_807FB630[i].unk2 == 0) {
                end = (Gfx *)model->unk4;
                for (dl = *(Gfx **)end; dl != end; dl++) {
                    cmd = dl->words.w0 >> 24;
                    if (cmd == 0xFD) {
                        if (IS_RAM_PTR(dl->words.w1)) {
                            assetFreeBuffer((void *)dl->words.w1, 0x270, 0x15);
                        }
                    }
                }
                D_global_asm_807FBB30--;
                D_global_asm_807FB630[i].unk0 = D_global_asm_807FB630[D_global_asm_807FBB30].unk0;
                D_global_asm_807FB630[i].unk4 = D_global_asm_807FB630[D_global_asm_807FBB30].unk4;
                D_global_asm_807FB630[i].unk8 = D_global_asm_807FB630[D_global_asm_807FBB30].unk8;
                D_global_asm_807FB630[i].unk2 = D_global_asm_807FB630[D_global_asm_807FBB30].unk2;
                D_global_asm_807FB630[D_global_asm_807FBB30].unk0 = 0;
                D_global_asm_807FB630[D_global_asm_807FBB30].unk4 = NULL;
                D_global_asm_807FB630[D_global_asm_807FBB30].unk8 = 0;
                D_global_asm_807FB630[D_global_asm_807FBB30].unk2 = 0;
                assetFreeBuffer(model, 0x281, 0x15);
            }
        }
    }
}

extern Struct807FB7B0 D_global_asm_807FB7B0[];

void controllerAnimCacheFree(Actor *arg0, AnimationStateUnk0 *arg1) {
    s32 i;

    if (arg1->unk0 != NULL) {
        for (i = 0; i < D_global_asm_807FBB32; i++) {
            if (D_global_asm_807FB7B0[i].unk8 == arg1->unk0) {
                D_global_asm_807FB7B0[i].unk4--;
                if (D_global_asm_807FB7B0[i].unk4 == 0) {
                    assetFreeBuffer(D_global_asm_807FB7B0[i].unk8, 0x298, 0x15);
                    D_global_asm_807FBB32--;
                    D_global_asm_807FB7B0[i].unk0 = D_global_asm_807FB7B0[D_global_asm_807FBB32].unk0;
                    D_global_asm_807FB7B0[i].unk8 = D_global_asm_807FB7B0[D_global_asm_807FBB32].unk8;
                    D_global_asm_807FB7B0[i].unk4 = D_global_asm_807FB7B0[D_global_asm_807FBB32].unk4;
                    D_global_asm_807FB7B0[D_global_asm_807FBB32].unk0 = 0xFFFF;
                    D_global_asm_807FB7B0[D_global_asm_807FBB32].unk8 = NULL;
                    D_global_asm_807FB7B0[D_global_asm_807FBB32].unk4 = 0;
                }
                break;
            }
        }
        arg1->unk0 = NULL;
    }
    if (arg0->animation_state->unk4 == arg1) {
        arg0->animation_state->unk84 = 0;
    }
}

