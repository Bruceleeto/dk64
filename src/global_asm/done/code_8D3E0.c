#include "common.h"
s32 actorSpawnFromInfo(void *arg0);
void *controllerAnimStateLoadAsset(Actor *arg0, s32 arg1, u8 arg2);

extern Struct807500B4 D_global_asm_807500B4; // TODO: Array?
extern Struct807500B4 D_global_asm_807500D4; // TODO: D_global_asm_807500D4[1]?

void modelAssetGetSubtables(void*, void*, void**);

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} Struct80689250;

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s16 unk8;
    u8 padA[2];
    s32 unkC;
    s32 unk10;
    char unk14[0x1C];
} GlobalASMStruct_8074E8B0;

extern GlobalASMStruct_8074E8B0 D_global_asm_8074E8B0[];

extern u8 D_global_asm_807500B0;
extern u16 D_global_asm_807FC408[];
extern s16 D_global_asm_807FC5D0[];
extern s16 D_global_asm_807FC5F0[];
extern u8 D_global_asm_807FC610;
extern u8 D_global_asm_807FC611;

// TODO: Use proper actor spawner struct
typedef struct global_asm_struct_18 {
    u8 pad0[0x32 - 0x0];
    s16 unk32;
    s32 unk34;
} GlobalASMStruct18;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    Struct807500B4 unk10;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} ActorSpawnerFromFile;

typedef struct {
    s32 count;
    ActorSpawnerFromFile spawners[1];
} ActorSpawnerFromFileHeader;

void modelSlotsLoadMap(void*, s32, u8, u16, s32);
void actorListSpawnFromRecords(ActorSpawnerFromFileHeader *arg0);
void modelSlotsApplyRecords(void *, s32);
extern f64 D_global_asm_80759BB0;
extern Struct8076A160 D_global_asm_8076A160[];
extern s32 D_global_asm_807F6010;
extern s32 D_global_asm_807F6C28;

void actorMapModelsSetup(s32 arg0, u8 arg1, u8 arg2) {
    void *sp5C; // TODO: What type?
    void *sp58; // TODO: What type?
    s32 parent_idx;
    s32 i;
    u16 sp4E;
    s32 var_s1;
    u8 level;

    var_s1 = FALSE;
    actorListBuildLookupTable();
    parent_idx = mapFindSlotIndex(current_map);
    if (parent_idx == -1) {
        switch (arg1) {
            case 0:
                D_global_asm_807F6010 = arg0;
                sp4E = modelTypeCountBeforeMap(current_map);
                var_s1 = TRUE;
                break;
            case 1:
                arg0 = D_global_asm_807F6010;
                break;
        }
    } else {
        D_global_asm_807F6010 = arg0;
        arg0 = (s32)D_global_asm_8076A160[parent_idx].unk18;
    }
    modelAssetGetSubtables((void *)arg0, &sp5C, &sp58);
    arg0 = arg2 ? 0 : playerGetModelAssetId();
    level = getLevelIndex(current_map, TRUE);
    modelSlotsLoadMap(sp5C, arg0, var_s1, sp4E, level);
    csTimerQueueFire(current_map);
    actorListSpawnFromRecords(sp58);
    if (parent_idx == -1) {
        return;
    }
    if (D_global_asm_8076A160[parent_idx].unk20) {
        modelSlotsApplyRecords(D_global_asm_8076A160[parent_idx].unk20, D_global_asm_8076A160[parent_idx].unk1C);
    }
    for (i = 0; i < D_global_asm_807F6C28; i++) {
        lightSetColor(
            D_global_asm_8076A160[parent_idx].chunk_rgb[i].red / 255.0,
            D_global_asm_8076A160[parent_idx].chunk_rgb[i].green / 255.0,
            D_global_asm_8076A160[parent_idx].chunk_rgb[i].blue / 255.0, i);
    }
}

void actorListInitOffsets(void) {
    s32 actorIndex;
    s32 numActors;
    Maps mapIndex;
    s32 sp60;
    s32 *sp5C;
    void *setup;
    u16 phi_s3;
    GlobalASMStruct18 *phi_s1;

    phi_s3 = 0;
    if (!D_global_asm_807500B0) {
        D_global_asm_807500B0 = 1;
        for (mapIndex = 0; mapIndex < 0xDD; mapIndex++) {
            D_global_asm_807FC408[mapIndex] = phi_s3;
            setup = getPointerTableFile(9, mapIndex, 1, 1);
            if (setup) {
                modelAssetGetSubtables(setup, &sp60, (void **)&sp5C);
                numActors = *sp5C;
                phi_s1 = (GlobalASMStruct18 *)&sp5C[1];
                for (actorIndex = 0; actorIndex < numActors; actorIndex++) {
                    phi_s3 += actorListGetTypeIdCount(phi_s1[actorIndex].unk32 + 0x10);
                }
                assetSetImmediateFree();
                assetFreeBuffer(setup, 0x168, 0x34);
            }
        }
    }
}

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
} GlobalASMStruct79;

extern GlobalASMStruct79 *D_global_asm_807FC5C4;
extern u8 D_global_asm_807FC5C8;

// TODO: What struct is this?
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Struct80688A6C;

void actorListBuildLookupTable(void) {
    Struct80688A6C *var_s0;
    Struct80688A6C *var_s5;
    s32 temp_v0_2;
    s32 i;
    s32 var_s2;
    s32 sp50;
    void *temp_v0;
    s32 sp48;
    s32 *sp44;
    s32 var_s6;

    temp_v0 = getPointerTableFile(9, current_map, 1, 1);
    D_global_asm_807FC5C8 = 0;
    if (temp_v0 != NULL) {
        modelAssetGetSubtables(temp_v0, &sp48, (void **)&sp44);
        var_s6 = *sp44;
        var_s5 = (Struct80688A6C *)(sp44 + 1);
    } else {
        var_s6 = 0;
        var_s5 = (Struct80688A6C *)sp50;
    }
    for (i = 0; i < var_s6; i++) {
        if (actorListGetTypeIdCount((var_s5[i].unk32 + 0x10)) != 0) {
            D_global_asm_807FC5C8++;
        }
    }
    if (D_global_asm_807FC5C8) {
        D_global_asm_807FC5C4 = malloc(D_global_asm_807FC5C8 * 4);
    } else {
        D_global_asm_807FC5C4 = NULL;
        return;
    }
    D_global_asm_807FC5C8 = 0;
    var_s2 = 0;
    for (i = 0; i < var_s6; i++) {
        temp_v0_2 = actorListGetTypeIdCount((var_s5[i].unk32 + 0x10));
        if (temp_v0_2) {
            D_global_asm_807FC5C4[D_global_asm_807FC5C8].unk0 = var_s5[i].unk34;
            D_global_asm_807FC5C4[D_global_asm_807FC5C8].unk2 = D_global_asm_807FC408[current_map] + var_s2 + 0x26B;
            var_s2 += temp_v0_2;
            D_global_asm_807FC5C8++;
        }
    }
    assetSetImmediateFree();
    assetFreeBuffer(temp_v0, 0x1AA, 0x34);
}

s16 actorListLookupEntry(u16 arg0) {
    s32 i;

    for (i = 0; i < D_global_asm_807FC5C8; i++) {
        if (arg0 == D_global_asm_807FC5C4[i].unk0) {
            return D_global_asm_807FC5C4[i].unk2;
        }
    }
    return -1;
}

u16 actorListGetTypeIdCount(u16 arg0) {
    switch (arg0) {
        case 0x5B:
        case 0x6F:
        case 0x70:
        case 0x71:
        case 0x72:
        case 0x8B:
            return TRUE;
        default:
            return FALSE;
    }
}

typedef struct {
    f32 unk0[8];
} A124_80688CC4;

void actorSetCustomFloat(Actor *arg0, s16 arg1, f32 arg2) {
    if (arg1 < 8) {
        ((A124_80688CC4*)arg0->unk124)->unk0[arg1] = arg2;
    }
}

typedef struct {
    s32 unk0[8];
} A124_80688CF4;

void actorSetCustomInt(Actor *arg0, s16 arg1, s32 arg2) {
    if (arg1 < 8) {
        ((A124_80688CF4*)arg0->unk124)->unk0[arg1] = arg2;
    }
}

typedef struct {
    u8 pad0[0x10];
    f32 unk10[9];
    s16 unk34;
    s16 unk36;
} Struct80688D20;

void actorListSetCustomFloat(s16 arg0, s16 arg1, s16 arg2, f32 arg3) {
    s32 parent_idx;
    s32 count;
    s32 sp34;
    s32 *sp30;
    s32 pad1;
    s32 pad2;
    u8 found;
    Struct80688D20 *entry;

    found = FALSE;
    parent_idx = mapFindSlotIndex(arg0);
    if (parent_idx != -1) {
        modelAssetGetSubtables(D_global_asm_8076A160[parent_idx].unk18, &sp34, (void **)&sp30);
        count = *sp30;
        sp30++;
        entry = (Struct80688D20 *) sp30;
        if (count != 0) {
            do {
                if (entry->unk34 == arg1) {
                    entry->unk10[arg2] = arg3;
                    found = TRUE;
                }
                count--;
                entry++;
            } while ((count != 0) && !found);
        }
    }
}

// TODO: Any way to clean this up?
s32 actorListAllocId(void) {
    s32 found;
    s16 search = 0;
    ActorSpawner *spawner;

    do {
        found = FALSE;
        spawner = actor_spawner_pointer;
        while (spawner && !found) {
            if (search == spawner->id) {
                found = TRUE;
            }
            spawner = spawner->next_spawner;
        }
        if (found) {
            search++;
        }
    } while (found);

    return search;
}

// getSpawnerID(Actor*)
s16 actorListFindIdByActor(Actor *arg0) {
    ActorSpawner *spawner = actor_spawner_pointer;
    while (spawner) {
        if (arg0 == spawner->tied_actor) {
            return spawner->id;
        }
        spawner = spawner->next_spawner;
    }
    return 0;
}

// getActor(spawnerID)
Actor *actorListFindActorById(s16 id) {
    ActorSpawner *spawner = actor_spawner_pointer;
    while (spawner) {
        if (id == spawner->id) {
            return spawner->tied_actor;
        }
        spawner = spawner->next_spawner;
    }
}

void actorListSetPosById(s16 id, f32 x, f32 y, f32 z) {
    ActorSpawner *spawner = actor_spawner_pointer;
    while (spawner) {
        if (id == spawner->id) {
            spawner->x_position = x;
            spawner->y_position = y;
            spawner->z_position = z;
            spawner->unk10 = x;
            spawner->unk14 = y;
            spawner->unk18 = z;
            spawner->unk4A = mapChunkFindByPosition(x, y, z, 0);
            return;
        }
        spawner = spawner->next_spawner;
    }
}

void actorListSetPosByActor(Actor *arg0, f32 x, f32 y, f32 z) {
    ActorSpawner *spawner = actor_spawner_pointer;
    while (spawner) {
        if (arg0 == spawner->tied_actor) {
            spawner->x_position = x;
            spawner->y_position = y;
            spawner->z_position = z;
            return;
        }
        spawner = spawner->next_spawner;
    }
}

void actorListSpawnFromRecords(ActorSpawnerFromFileHeader *arg0) {
    s32 i;
    s32 count;
    ActorSpawnerFromFile *spawners;

    actor_spawner_pointer = NULL;
    if (arg0 != NULL) {
        count = arg0->count;
        spawners = arg0->spawners;
        for (i = 0; i < count; i++) {
            actorListSpawnNodeInternal(spawners[i].unk32, spawners[i].unk0, spawners[i].unk4, spawners[i].unk8,
                                     spawners[i].unk30, spawners[i].unkC, &spawners[i].unk10, 0, 0, spawners[i].unk34);
        }
        actorListClearForcedIds();
    }
}

void actorListSpawnNodePersistent(s16 arg0, f32 x, f32 y, f32 z, s16 arg4, f32 arg5) {
    Struct807500B4 sp38 = D_global_asm_807500B4;
    actorListSpawnNodeInternal(arg0, x, y, z, arg4, arg5, &sp38, 0, NULL, actorListAllocId());
}

void actorListSpawnNodeEntryDefault(s16 arg0, f32 x, f32 y, f32 z, s16 arg4, f32 arg5, Actor *arg6) {
    Struct807500B4 sp38 = D_global_asm_807500D4;
    actorListSpawnNodeInternal(arg0 - 0x10, x, y, z, arg4, arg5, &sp38, 1, arg6, actorListAllocId());
}

void actorListSpawnNodeEntry(s16 arg0, f32 x, f32 y, f32 z, s16 arg4, f32 arg5, Actor *arg6, Struct807500B4 *arg7) {
    actorListSpawnNodeInternal(arg0 - 0x10, x, y, z, arg4, arg5, arg7, 1, arg6, actorListAllocId());
}

ActorSpawner *actorListSpawnNodeInternal(s16 arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4, f32 arg5, Struct807500B4 *arg6, u8 arg7, Actor *arg8, s16 arg9) {
    ActorSpawner *sp2C;
    s32 var_a1;
    s16 temp_a2;
    s16 var_v1_2;
    s32 var_v0;

    var_v1_2 = 0x80;
    var_a1 = 0;
    var_v0 = 0;
    temp_a2 = arg0 + 0x10;
    while ((var_v0 == FALSE) && (var_a1 < var_v1_2)) {
        if (temp_a2 == D_global_asm_8074E8B0[var_a1].unk0) {
            var_v0 = TRUE;
        } else {
            var_a1++;
        }
    }

    sp2C = malloc(0x6C); // TODO: Why is this less than sizeof(ActorSpawner)?
    sp2C->actor_type = arg0;
    sp2C->id = arg9;
    sp2C->z_position = arg3;
    sp2C->unk18 = arg3;
    sp2C->x_position = arg1;
    sp2C->unk10 = arg1;
    sp2C->y_position = arg2;
    sp2C->unk14 = arg2;
    sp2C->y_rotation = arg4;
    sp2C->unk20 = arg5;
    sp2C->tied_actor = NULL;
    sp2C->previous_spawner = NULL;
    sp2C->unk48 = 0;
    sp2C->unk5C = (s32 (*)(s32))D_global_asm_8074E8B0[var_a1].unkC;
    sp2C->drawing_code = (s32 (*)(s32))D_global_asm_8074E8B0[var_a1].unk10;
    sp2C->unk58 = D_global_asm_8074E8B0[var_a1].unk2;
    sp2C->unk4A = mapChunkFindByPosition(arg1, arg2, arg3, 0);
    sp2C->unk4C = arg7;
    sp2C->unk50 = arg8;
    sp2C->unk54 = (f32) D_global_asm_8074E8B0[var_a1].unk8 * (f32) D_global_asm_8074E8B0[var_a1].unk8;
    for (var_a1 = 0; var_a1 != 8; var_a1 = var_a1 + 4) {
        sp2C->unk24[var_a1] = arg6->unk0[var_a1];
        sp2C->unk24[var_a1 + 1] = arg6->unk0[var_a1 + 1];
        sp2C->unk24[var_a1 + 2] = arg6->unk0[var_a1 + 2];
        sp2C->unk24[var_a1 + 3] = arg6->unk0[var_a1 + 3];
    }

    sp2C->next_spawner = actor_spawner_pointer;
    if (actor_spawner_pointer != NULL) {
        actor_spawner_pointer->previous_spawner = sp2C;
    }
    actor_spawner_pointer = sp2C;
    return sp2C;
}

typedef struct {
    s32 sp5C;
    s32 sp60;
    s32 sp64;
    f32 sp68;
    f32 sp6C;
    f32 sp70;
    s16 sp74;
    s16 sp76;
    u8* sp78;
} StackStructThing_80689418;

void actorListUpdateSpawns(void) {
    ActorSpawner *currentSpawner;
    StackStructThing_80689418 tempStruct;
    s32 max;
    f64 scaleFactor;
    s32 i;

    max = 0x80;
    currentSpawner = actor_spawner_pointer;
    scaleFactor = 0.15;
    while (currentSpawner != NULL) {
        if (currentSpawner->unk48 != 0) {
#ifdef TARGET_PC
            // Both checks return a u8 through an s32 function pointer. The N64 callees leave a clean 0/1 in v0; on
            // x86 only the low byte is set, so the rest of the register made the checks pass every frame and spawned
            // actors (the Castle lobby's ? barrel, its B. Locker) parked and came back on alternate frames.
            if ((u8)currentSpawner->drawing_code((s32)currentSpawner) != 0) {
#else
            if (currentSpawner->drawing_code(currentSpawner) != 0) {
#endif
                if (!(currentSpawner->tied_actor->object_properties_bitfield & 0x200000)) {
                    actorDeregisterActive(currentSpawner->tied_actor);
                    currentSpawner->unk48 = 0;
                    currentSpawner->unk10 = currentSpawner->tied_actor->x_position;
                    currentSpawner->unk14 = currentSpawner->tied_actor->y_position;
                    currentSpawner->unk18 = currentSpawner->tied_actor->z_position;
                    currentSpawner->unk4A = currentSpawner->tied_actor->unk12C;
                    controllerAnimFreeModel(currentSpawner->tied_actor, 0);
                    controllerAnimFreeModel(currentSpawner->tied_actor, 1);
                    controllerAnimFreeModel(currentSpawner->tied_actor, 2);
                }
            }
#ifdef TARGET_PC
        } else if ((u8)currentSpawner->unk5C((s32)currentSpawner) != 0) {
#else
        } else if (currentSpawner->unk5C(currentSpawner) != 0) {
#endif
            u8 var_a0;
            i = 0;
            var_a0 = FALSE;
            if (currentSpawner->tied_actor == NULL) {
                s16 temp_a1;
                temp_a1 = currentSpawner->actor_type + 0x10;
                while (!var_a0 && (i < max)) {
                    if (temp_a1 == D_global_asm_8074E8B0[i].unk0) {
                        var_a0 = TRUE;
                    } else {
                        i++;
                    }
                }
                tempStruct.sp5C = temp_a1;
                tempStruct.sp64 = D_global_asm_8074E8B0[i].unk4;
                tempStruct.sp60 = D_global_asm_8074E8B0[i].unk2;
                tempStruct.sp68 = currentSpawner->x_position;
                tempStruct.sp6C = currentSpawner->y_position;
                tempStruct.sp70 = currentSpawner->z_position;
                tempStruct.sp74 = currentSpawner->y_rotation;
                tempStruct.sp76 = 0;
                tempStruct.sp78 = (u8 *)&currentSpawner->unk24[0];
                if (actorSpawnFromInfo(&tempStruct) != 0) {
                    currentSpawner->tied_actor = gLastSpawnedActor;
                    currentSpawner->unk48 = 1;
                    gLastSpawnedActor->unk11C = currentSpawner->unk50;
                    if (gLastSpawnedActor->animation_state != NULL) {
                        gLastSpawnedActor->animation_state->scale_x = currentSpawner->unk20 * scaleFactor;
                        gLastSpawnedActor->animation_state->scale_y = currentSpawner->unk20 * scaleFactor;
                        gLastSpawnedActor->animation_state->scale_z = currentSpawner->unk20 * scaleFactor;
                    }
                }
            } else if (currentSpawner->unk48 == 0) {
                if (currentSpawner->unk58 != 0) {
                    currentSpawner->tied_actor->unk0 = controllerAnimStateLoadAsset(currentSpawner->tied_actor, currentSpawner->unk58, 0);
                }
                actorRegisterActive(currentSpawner->tied_actor);
                currentSpawner->unk48 = 1;
            }
        }
        currentSpawner = currentSpawner->next_spawner;
    }

    actorListClearForcedIds();
}

void actorListRemoveAndDespawn(ActorSpawner *arg0) {
    actorListRemoveNodeInternal(arg0, 1);
}

void actorListRemoveNode(ActorSpawner *arg0) {
    actorListRemoveNodeInternal(arg0, 0);
}

void actorListRemoveNodeInternal(ActorSpawner *arg0, u8 arg1) {
    ActorSpawner *phi_s0 = actor_spawner_pointer;
    s32 found = FALSE;
    ActorSpawner *phi_s1 = NULL;

    while (!found && phi_s0) {
        if (phi_s0 == arg0) {
            found = TRUE;
            if (arg1 != 0) {
                if (phi_s0->tied_actor) {
                    deleteActor(phi_s0->tied_actor);
                }
            }
            if (phi_s1) {
                phi_s1->next_spawner = phi_s0->next_spawner;
            } else {
                actor_spawner_pointer = phi_s0->next_spawner;
            }
            if (phi_s0->next_spawner) {
                phi_s0->next_spawner->previous_spawner = phi_s1;
            }
            free(phi_s0);
        } else {
            phi_s1 = phi_s0;
            phi_s0 = phi_s0->next_spawner;
        }
    }
}

void actorListRemoveByActor(Actor *arg0) {
    ActorSpawner *phi_s0 = actor_spawner_pointer;
    s32 found = FALSE;
    ActorSpawner *phi_s1 = NULL;

    while (!found && phi_s0) {
        if (arg0 == phi_s0->tied_actor) {
            found = TRUE;
            if (phi_s1) {
                phi_s1->next_spawner = phi_s0->next_spawner;
            } else {
                actor_spawner_pointer = phi_s0->next_spawner;
            }
            if (phi_s0->next_spawner) {
                phi_s0->next_spawner->previous_spawner = phi_s1;
            }
            free(phi_s0);
        } else {
            phi_s1 = phi_s0;
            phi_s0 = phi_s0->next_spawner;
        }
    }
}

void actorListFreeAll(void) {
    ActorSpawner *next;
    ActorSpawner *spawner = actor_spawner_pointer;

    while (spawner) {
        next = spawner->next_spawner;
        free(spawner);
        spawner = next;
    }
    actor_spawner_pointer = NULL;
}

s32 actorListGetSerializedSize(void) {
    ActorSpawner *spawner = actor_spawner_pointer;
    s32 count = 0;

    while (spawner) {
        if (spawner->unk4C == 0 || spawner->tied_actor != NULL && spawner->tied_actor->unk64 & 0x400) {
            count++;
        }
        spawner = spawner->next_spawner;
    }
    // TODO: What is this? Some sizeof()?
    return (count * 0x38) + 4;
}

typedef struct {
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    s32 sp40[8];
    s16 sp60;
    s16 sp62;
    s16 sp64;
} Struct80689958;

void actorListSerialize(s32 *arg0) {
    ActorSpawner *currentSpawner;
    s32 count;
    Struct80689958 sp30;
    s32 *var_s1;

    currentSpawner = actor_spawner_pointer;
    count = 0;
    while (currentSpawner != NULL) {
        if (currentSpawner->unk4C == 0 || currentSpawner->tied_actor != NULL && currentSpawner->tied_actor->unk64 & 0x400) {
            count++;
        }
        currentSpawner = currentSpawner->next_spawner;
    }
    *arg0 = count;
    currentSpawner = actor_spawner_pointer;
    var_s1 = arg0 + 1;
    while (currentSpawner != NULL) {
        if (currentSpawner->unk4C == 0 || currentSpawner->tied_actor != NULL && currentSpawner->tied_actor->unk64 & 0x400) {
            sp30.sp62 = currentSpawner->actor_type;
            sp30.sp3C = currentSpawner->unk20;
            sp30.sp60 = currentSpawner->y_rotation;
            sp30.sp30 = currentSpawner->x_position;
            sp30.sp34 = currentSpawner->y_position;
            sp30.sp38 = currentSpawner->z_position;
            sp30.sp64 = currentSpawner->id;
            memcpy(&sp30.sp40, &currentSpawner->unk24[0], 0x20);
            memcpy(var_s1, &sp30, 0x38);
            var_s1 += 14;
        }
        currentSpawner = currentSpawner->next_spawner;
    }
}

void actorListDispatchEvent(s16 arg0, void *arg1) {
    s32 found = FALSE;
    ActorSpawner *spawner = actor_spawner_pointer;

    while (spawner && !found) {
        if (arg0 == spawner->id) {
            found = TRUE;
        } else {
            spawner = spawner->next_spawner;
        }
    }
    if (found) {
        if (spawner->tied_actor) {
            actorAppendCallbackMemcpy8(gCurrentActorPointer, spawner->tied_actor, 0x01000000, 1, arg1, 0);
        }
    }
}

u8 actorListGetOrSetState(s16 arg0, u8 arg1, u8 arg2) {
    s32 found = FALSE;
    ActorSpawner *spawner = actor_spawner_pointer;

    while (spawner && !found) {
        if (arg0 == spawner->id) {
            found = TRUE;
        } else {
            spawner = spawner->next_spawner;
        }
    }
    if (!found) {
        return 0;
    }
    if (!spawner->tied_actor) {
        return 0;
    }
    if (arg2) {
        spawner->tied_actor->control_state = arg1;
    }
    return spawner->tied_actor->control_state;
}

s32 actorListIsIdActive(s16 arg0) {
    s32 found = FALSE;
    ActorSpawner *spawner = actor_spawner_pointer;

    while (spawner && !found) {
        if (arg0 == spawner->id) {
            found = TRUE;
        } else {
            spawner = spawner->next_spawner;
        }
    }
    if (!found) {
        return FALSE;
    }
    if (spawner->unk48) {
        return TRUE;
    }
    return FALSE;
}

s16 actorListFindClosestTargetIndex(ActorSpawnerFromFileHeader * arg0, s16 * arg1, u8 arg2, f32 arg3, f32 arg4, f32 arg5) {
    s32 i;
    f32 new_var;
    s32 j;
    s16 result;
    f32 closest;
    f32 dist;
    ActorSpawnerFromFile *e;
    s32 count;

    count = arg0->count;
    result = -1;
    closest = 9999999;
    e = &arg0->spawners[0];
    for (i = 0; i < count; i++) {
        for (j = 0; j < arg2; j++) {
            if (arg1[j] == e[i].unk32 + 0x10) {
                dist =
                    SQ(e[i].unk0 - arg3) +
                    SQ(e[i].unk4 - arg4) +
                    SQ(e[i].unk8 - arg5);
                if (dist < closest) {
                    closest = dist;
                    result = e[i].unk34;
                }
            }
        }
    }
    return result;
}

f32 playerGetMinSquaredDist3D(f32 x, f32 y, f32 z) {
    f32 dx, dy, dz;
    f32 closest;
    f32 d;
    s32 i;

    closest = 100000000.0f;
    for (i = 0; i < cc_number_of_players; i++) {
        if (character_change_array[i].does_player_exist) {
            d = (x - character_change_array[i].look_at_eye_x) * (x - character_change_array[i].look_at_eye_x)
              + (y - character_change_array[i].look_at_eye_y) * (y - character_change_array[i].look_at_eye_y)
              + (z - character_change_array[i].look_at_eye_z) * (z - character_change_array[i].look_at_eye_z);
            closest = MIN(d, closest);
        }
    }
    return closest;
}

s32 actorListSpawnAlways(s32 arg0) {
    return 1;
}

#ifdef TARGET_PC
// The spawner uses this as "should the parked actor come back": on the N64 the void version leaves the callee's
// u8 result in v0, which the caller reads. On the PC that value isn't there, so it always said yes, and in the lobbies
// a spawned actor (the Castle lobby's ? barrel) was parked and brought back on alternate frames (flickering).
u8 actorListSpawnIfNearOrChunkVisible(ActorSpawner *spawner) {
    if (mapUsesChunkCulling()) {
        return mapChunkIsVisible(spawner->unk4A);
    }
    return actorListSpawnIfNear(spawner);
}
#else
void actorListSpawnIfNearOrChunkVisible(ActorSpawner *spawner) {
    if (mapUsesChunkCulling()) {
        mapChunkIsVisible(spawner->unk4A);
        return;
    }
    actorListSpawnIfNear(spawner);
}
#endif

u8 actorListDespawnIfFarOrChunkHidden(ActorSpawner *spawner) {
    if (mapUsesChunkCulling()) {
        return !mapChunkIsVisible(spawner->tied_actor->unk12C);
    }
    return actorListDespawnIfFar(spawner);
}

s32 mapUsesChunkCulling(void) {
    switch (current_map) {
        case MAP_TROFF_N_SCOFF:
        case MAP_JAPES_LOBBY:
        case MAP_HELM_LOBBY:
        case MAP_AZTEC_LOBBY:
        case MAP_GALLEON_LOBBY:
        case MAP_FACTORY_LOBBY:
        case MAP_FUNGI_LOBBY:
        case MAP_CASTLE_LOBBY:
        case MAP_CAVES_LOBBY:
        case MAP_DK_ISLES_SNIDES_ROOM:
            return TRUE;
        default:
            return FALSE;
    }
}

u8 actorListSpawnIfNear(ActorSpawner *spawner) {
    return mapChunkIsVisible(spawner->unk4A)
        && playerGetMinSquaredDist3D(spawner->unk10, spawner->unk14, spawner->unk18) < spawner->unk54;
}

u8 actorListDespawnIfFar(ActorSpawner *spawner) {
    return (!mapChunkIsVisible(spawner->tied_actor->unk12C)
        || !(playerGetMinSquaredDist3D(spawner->unk10, spawner->unk14, spawner->unk18) < spawner->unk54))
    && spawner->tied_actor->unk114 == NULL;
}

u8 actorListDespawnIfFarAndIdle(ActorSpawner *spawner) {
    return (!mapChunkIsVisible(spawner->tied_actor->unk12C)
        || !(playerGetMinSquaredDist3D(spawner->unk10, spawner->unk14, spawner->unk18) < spawner->unk54))
        && (spawner->tied_actor->unk114 == NULL
        && spawner->tied_actor->control_state == 0);
}

s32 actorListDespawnNever(s32 arg0) {
    return 0;
}

u8 actorListIsPlayerInRadius(ActorSpawner *arg0) {
    // TODO: idk why this temporary variable is needed but... yeah
    u8 temp = playerGetMinSquaredDist3D(arg0->unk10, arg0->unk14, arg0->unk18) < arg0->unk54;
    return temp;
}

u8 actorListIsPlayerOutsideRadius(ActorSpawner *spawner) {
    return !(playerGetMinSquaredDist3D(spawner->tied_actor->x_position, spawner->tied_actor->y_position, spawner->tied_actor->z_position) < spawner->unk54);
}

void actorListClearForcedIds(void) {
    D_global_asm_807FC610 = 0;
    D_global_asm_807FC611 = 0;
}

void actorListForceSpawnId(s16 arg0) {
    if (D_global_asm_807FC610 != 0x10) {
        D_global_asm_807FC5D0[D_global_asm_807FC610] = arg0;
        D_global_asm_807FC610++;
    }
}

void actorListForceDespawnId(s16 arg0) {
    if (D_global_asm_807FC611 != 0x10) {
        D_global_asm_807FC5F0[D_global_asm_807FC611] = arg0;
        D_global_asm_807FC611++;
    }
}

s32 actorListSpawnIfForced(ActorSpawner *spawner) {
    s32 i;
    for (i = 0; i < D_global_asm_807FC610; i++) {
        if ((spawner->id == D_global_asm_807FC5D0[i]) && (spawner->unk48 == 0)) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 func_global_asm_8068A2AC(ActorSpawner *spawner) {
    s32 i;
    for (i = 0; i < D_global_asm_807FC611; i++) {
        if ((spawner->id == D_global_asm_807FC5F0[i]) && (spawner->unk48 != 0)) {
            return TRUE;
        }
    }
    return FALSE;
}

void actorHideAndDisable(Actor *actor) {
    actor->shadow_opacity = 0;
    actor->object_properties_bitfield &= ~0x8000;
    actor->noclip_byte = 1;
    actor->unk138 = 0;
    actor->control_state = 0x63;
    actorSetTriangleEnableById(actor, 0, 0);
}
