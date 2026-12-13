#include "common.h"
s32 mapGridQuadContainsPoint(void *quad);
s32 matrix4Invert(f32 (*out)[4], f32 (*mtx)[4]);

extern s32 D_global_asm_8076A0B4;
extern s32 D_global_asm_8076A0B8;
extern s32 D_global_asm_8076A0BC;
extern s32 D_global_asm_8076A0C0;
extern s32 D_global_asm_8076A0C4;
extern s32 D_global_asm_8076A0C8;

extern s16 D_global_asm_807F6BF0[];
extern u8 D_global_asm_807F6C08;
extern s32 D_global_asm_807F6C28; // Number of chunks?
extern s16 D_global_asm_807F6C58[];
extern s32 D_global_asm_807F6C80;

extern u8 D_global_asm_807F7078[];
extern u8 D_global_asm_807F70AA;
extern u8 D_global_asm_807F70AB;
extern u8 D_global_asm_807F7140;

extern s16 D_global_asm_807F7358;
extern s16 D_global_asm_807F735A;
extern s16 D_global_asm_807F735C;
extern s16 D_global_asm_807F735E;
extern s32 D_global_asm_807F5E20; // TODO: Datatype
extern f32 D_global_asm_807F5E68[2][4][4]; // TODO: How many? At least 2
extern f32 D_global_asm_807F5FB0;
extern f32 D_global_asm_807F5FB4;
extern s16 D_global_asm_807F7138;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 unk18;
    u8 unk19; // Used
    u8 unk1A;
    u8 unk1B;
} Struct807F70B0;
extern Struct807F70B0 *D_global_asm_807F70B0;

extern s32 D_global_asm_807F6C20;
extern s32 D_global_asm_807F6C28;
extern u8 *D_global_asm_807F6C2C;

extern s32 D_global_asm_807F70AC;

extern s32 D_global_asm_807F70AC;
extern s32 D_global_asm_807482F4;
extern f32 D_global_asm_807F5FB4;
extern s32 D_global_asm_807F7148;
extern f32 D_global_asm_807F5FAC;
extern s32 D_global_asm_807F70AC;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Struct80654E84;

extern s32 D_global_asm_807F6C28;
extern u8 D_global_asm_807F713A;

typedef struct {
    f32 unk0[4];
    f32 unk10[4];
    f32 unk20[4];
} Struct807F6C14;

extern Struct807F6C14 *D_global_asm_807F6C14;

typedef struct {
    f32 unk0[4];
    f32 unk10[4];
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} Struct80657974_arg4;

typedef struct {
    s64 unk0;
    s64 unk8;
    s64 unk10;
    s64 unk18;
    f32 unk20;
    f32 unk24;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    f32 unk2C;
} Struct807F6C24;

extern Struct807F6C24 *D_global_asm_807F6C24;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} Struct807F6D78;

extern Struct807F6D78 D_global_asm_807F6D78[];

extern s32 D_global_asm_807F6C20;

typedef struct {
    s32 unk0; // Used
    s16 unk4; // Used
    s16 unk6; // Used
    s16 unk8;
    s16 unkA;
    s32 unkC;
    u8 unk10; // Used
    u8 unk11; // Used
    u8 unk12;
    u8 unk13;
} Struct807F72B8;

extern Struct807F72B8 D_global_asm_807F7290[];

Chunk14* renderEntryListSortByDistance(Chunk14*, f32, f32, f32, void*);
void modelPendingQueueInsert(Chunk14*, u8);
s32 mapScreenRectBuildFrustum(s32, s32, s32, s32, f32, f32, f32, s32, f32 (*)[4], u8 *, void *);
void mapChunkTraversePortals(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, f32 arg7, f32 arg8);
void mapGridPointBuildVectors(s32 arg0, f32 arg1, f32 arg2, f32 arg3, Struct80657974_arg4 *arg4);

typedef struct global_asm_struct_18 {
    s32 unk0;
    u8 pad4[0x64 - 0x4];
    s32 *unk64;
} GlobalASMStruct18;

void mapChunkAllocLists(MapGeometryHeader *arg0) {
    s32 size;
    u8 phi_v1;

    D_global_asm_807F6C28 = *(u32*)(arg0->unk64 + (s32)&arg0->unk0);
    if (D_global_asm_807F6C28 >= 2) {
        phi_v1 = D_global_asm_807F6C28;
    } else {
        phi_v1 = 1;
    }
    size = phi_v1 * 4;
    D_global_asm_8076A0B4 = (s32)(malloc(size));
    D_global_asm_8076A0B8 = (s32)(malloc(size));
    D_global_asm_8076A0BC = (s32)(malloc(size));
    D_global_asm_8076A0C0 = (s32)(malloc(size));
    D_global_asm_8076A0C4 = (s32)(malloc(size));
    D_global_asm_8076A0C8 = (s32)(malloc(size));
}

// rodata
#if !defined(NONMATCHING) || defined(NMOFF_mapChunksInitFromMapData)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapChunksInitFromMapData.s")
#else
// C: imported/global_asm/mapChunksInitFromMapData.c (tools/import_fn.py)
#endif


typedef struct Struct807F70B8_sub8 {
    s16 unk0[3];
    s16 unk6[3];
    s16 unkC[3];
} Struct807F70B8_sub8;

typedef struct Struct807F70B8 {
    tuple_s *unk0;
    s16 unk4;
    s16 unk6;
    Struct807F70B8_sub8 *unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14[0x10];
    u8 unk34;
    u8 unk35;
    s16 unk36[0x10];
    u8 unk56;
    u8 unk57;
    u8 unk58[0x10];
    u8 unk68;
} Struct807F70B8;
extern Struct807F70B8 *D_global_asm_807F70B8[];

void mapFaceBuildTriangleFan(s32 arg0) {
    Struct807F70B8 *chunk;
    s32 count;
    s32 i;
    s32 j;

    chunk = D_global_asm_807F70B8[arg0];
    if (chunk->unk8 != NULL) {
        free(chunk->unk8);
    }
    count = chunk->unk4 - 2;
    if (count < 0) {
        count = 0;
    }
    if (count != 0) {
        chunk->unk8 = malloc(count * sizeof(Struct807F70B8_sub8));
        chunk->unkC = count;
        j = 1;
        for (i = 2; i < chunk->unk4; i++) {
            chunk->unk8[i - 2].unk0[0] = chunk->unk0[0].x;
            chunk->unk8[i - 2].unk6[0] = chunk->unk0[0].y;
            chunk->unk8[i - 2].unkC[0] = chunk->unk0[0].z;
            chunk->unk8[i - 2].unk0[1] = chunk->unk0[j].x;
            chunk->unk8[i - 2].unk6[1] = chunk->unk0[j].y;
            chunk->unk8[i - 2].unkC[1] = chunk->unk0[j].z;
            chunk->unk8[i - 2].unk0[2] = chunk->unk0[i].x;
            chunk->unk8[i - 2].unk6[2] = chunk->unk0[i].y;
            chunk->unk8[i - 2].unkC[2] = chunk->unk0[i].z;
            j = i;
        }
    }
    chunk->unk10 = 0x7FFF, chunk->unk12 = -0x8000;
    for (i = 0; i < chunk->unk4; i++) {
        if (chunk->unk12 < chunk->unk0[i].y) {
            chunk->unk12 = chunk->unk0[i].y;
        }
        if (chunk->unk0[i].y < chunk->unk10) {
            chunk->unk10 = chunk->unk0[i].y;
        }
    }
}


#if !defined(NONMATCHING) || defined(NMOFF_mapChunkBuildCellTable)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapChunkBuildCellTable.s")
#else
// C: imported/global_asm/mapChunkBuildCellTable.c (tools/import_fn.py)
#endif

// TODO: Any more cleanup possible?
u8 mapChunkIsInUse(s16 arg0) {
    s32 phi_v1;
    s32 phi_v0;

    phi_v1 = (arg0 + 1) != 0;
    if (phi_v1) {
        phi_v0 = chunk_array_pointer[arg0].unk3 ? TRUE : FALSE;
        phi_v1 = phi_v0 != 0;
    }
    return phi_v1;
}

void mapChunkSetEnabled(s16 arg0, u8 arg1) {
    D_global_asm_807F7078[arg0] = arg1;
}

// Note: Needs to be aligned in memory by maximum 0x2: {s32 unk0; s32 unk4; u8 unk8; u8 unk9;} doesn't match
typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 unk8;
    u8 unk9;
} Struct807F6C1C;

extern Struct807F6C1C *D_global_asm_807F6C1C;

void mapPortalSlotSetEnabled(s16 arg0, u8 arg1, u8 arg2) {
    D_global_asm_807F6C1C[arg0 * 2 + arg1].unk9 = arg2;
}

// 64 bit stuff
#if !defined(NONMATCHING) || defined(NMOFF_mapGridTriangleBuildPlane)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapGridTriangleBuildPlane.s")
#else
// C: imported/global_asm/mapGridTriangleBuildPlane.c (tools/import_fn.py)
#endif

void mapChunkResetFlags(void) {
    s32 i;
    s32 j;

    for (i = 0; i < D_global_asm_807F6C28; i++) {
        chunk_array_pointer[i].unk1 = 0;
        chunk_array_pointer[i].unk2 = 1;
        chunk_array_pointer[i].unk4 = 0;
    }
    for (j = 0; j < D_global_asm_807F70AC; j++) {
        D_global_asm_807F70B0[j].unk19 = 0;
    }
}

void mapChunkClearBounds(void) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C28; i++) {
        chunk_array_pointer[i].loaded = 0;
        chunk_array_pointer[i].deload1 = 0;
        chunk_array_pointer[i].deload2 = 0;
        chunk_array_pointer[i].deload3 = 0;
        chunk_array_pointer[i].deload4 = 0;
    }
    for (i = 0; i < D_global_asm_807F6C20; i++) {
        D_global_asm_807F6C1C[i].unk8 = 0;
        D_global_asm_807F6C2C[i] = 0;
    }
}

s32 mapChunkContainsPoint(s16 arg0, s16 arg1, s16 arg2) {
    if (chunk_array_pointer[arg2].unk1 == 0) {
        return FALSE;
    }
    if ((arg0 >= chunk_array_pointer[arg2].deload1)
        && (arg1 >= chunk_array_pointer[arg2].deload2)
        && (chunk_array_pointer[arg2].deload3 >= arg0)
        && (chunk_array_pointer[arg2].deload4 >= arg1)) {
        return TRUE;
    }
    return FALSE;
}

void mapChunkUpdateEntryNode(Struct80652374_arg0 *arg0) {
    u8 temp_v1;
    Chunk14 **sp40;

    arg0->unk20 = mapChunkFindByPosition(arg0->unk4, arg0->unk8, arg0->unkC, arg0->unk20);
    temp_v1 = renderEntryIsTranslucent(arg0->unk24, arg0->unk0);
    if (arg0->unk24 == 0) {
        arg0->unk0->unk12C = arg0->unk20;
    }
    switch (temp_v1) {
        case 0:
            sp40 = &chunk_array_pointer[arg0->unk20].unk14;
            break;
        case 1:
            sp40 = &chunk_array_pointer[arg0->unk20].unk1C;
            break;
    }
    *sp40 = renderEntryAddOrUpdate(*sp40, arg0->unk24, (PropModel *)arg0->unk0, arg0->unk4, arg0->unk8, arg0->unkC, arg0->unk1C, arg0->unk1E, arg0->unk22, arg0->unk20, 0);
}

void mapChunkMarkRenderEntry(PropModel *arg0, u8 arg1) {
    u8 sp4F;
    s32 i;

    sp4F = 0;
    // TODO: While loop better for this? Multi condition in for loop is odd
    for (i = 0; i < D_global_asm_807F6C28 && !sp4F; i++) {
        renderEntrySetDistanceOverride(chunk_array_pointer[i].unk14, arg0, 0, arg1, &sp4F);
        if (sp4F == 0) {
            renderEntrySetDistanceOverride(chunk_array_pointer[i].unk1C, arg0, 0, arg1, &sp4F);
        }
    }
}

u8 mapChunkPurgeNodeList(PropModel *arg0, s16 *arg1, u8 arg2) {
    u8 sp4F;
    s32 i;

    sp4F = 0;
    i = 0;
    while (i < D_global_asm_807F6C28 && (!sp4F || arg2)) {
        chunk_array_pointer[i].unk14 = renderEntryRemove(chunk_array_pointer[i].unk14, arg0, 0, &sp4F);
        if (sp4F) {
            *arg1 = i;
        }
        if (!sp4F || arg2) {
            chunk_array_pointer[i].unk1C = renderEntryRemove(chunk_array_pointer[i].unk1C, arg0, 0, &sp4F);
            if (sp4F) {
                *arg1 = i;
            }
        }
        i++;
    }
    return sp4F;
}

void mapChunkClearNodeFlags(u8 arg0) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if ((chunk_array_pointer[i].loaded == 1) || (arg0 != 0)) {
            renderEntryListClearTouched(chunk_array_pointer[i].unk14);
            renderEntryListClearTouched(chunk_array_pointer[i].unk1C);
        }
    }
}

void mapChunkFreeNodeLists(u8 arg0) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if (chunk_array_pointer[i].loaded == 1 || (arg0 != 0)) {
            chunk_array_pointer[i].unk14 = renderEntryListPurgeUntouched(chunk_array_pointer[i].unk14);
            chunk_array_pointer[i].unk1C = renderEntryListPurgeUntouched(chunk_array_pointer[i].unk1C);
        }
    }
}

void mapChunkRebuildNodeLists(f32 arg0, f32 arg1, f32 arg2, u8 arg3) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if (chunk_array_pointer[i].loaded == 1 || (arg3 != 0)) {
            chunk_array_pointer[i].unk14 = renderEntryListSortByDistance(chunk_array_pointer[i].unk14, arg0, arg1, arg2, &chunk_array_pointer[i].unk18);
            chunk_array_pointer[i].unk1C = renderEntryListSortByDistance(chunk_array_pointer[i].unk1C, arg0, arg1, arg2, &chunk_array_pointer[i].unk20);
        }
    }
}

void mapChunkResolveNodeAssets(void) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C28; i++) {
        modelNodeListSyncFlags(chunk_array_pointer[i].unk14);
        modelNodeListSyncFlags(chunk_array_pointer[i].unk1C);
    }
}

void mapChunkBuildSpriteChains(f32 arg0, f32 arg1, f32 arg2, u8 arg3) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if (chunk_array_pointer[i].loaded == 1 || (arg3 != 0)) {
            if (chunk_array_pointer[i].unk6 != 0) {
                chunk_array_pointer[i].unk24 = 0;
            } else {
                chunk_array_pointer[i].unk24 = spriteListBuildDisplayChain(chunk_array_pointer[i].unk14, chunk_array_pointer[i].unk1C, arg0, arg1, arg2);
            }
        }
    }
}

void mapChunkUpdateModelNodes(void) {
    s32 i;
    u8 phi_s2;
    Chunk14 *current;
    Chunk14 *next;

    D_global_asm_807F7140 = 0;
    for (i = 0; i < D_global_asm_807F6C28; i++) {
        phi_s2 = chunk_array_pointer[i].unk1 != 0 ? TRUE : FALSE;
        current = chunk_array_pointer[i].unk14;
        while (current) {
            next = current->next;
            modelPendingQueueInsert(current, phi_s2);
            current = next;
        }
    }
}

u8 mapChunkCheckActorCollision(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    Chunk14 *phi_s0;
    s16 temp_f8;
    s16 temp_f16;
    u8 phi_s1;
    u8 sp6E;
    s32 i;

    phi_s1 = 0;
    sp6E = renderEntryIsTranslucent(1, NULL);
    temp_f8 = arg1 * 6.0f;
    temp_f16 = arg2 * 6.0f;
    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if (temp_f8 >= (chunk_array_pointer[i].unk80 - 50)) {
            if ((temp_f16 >= (chunk_array_pointer[i].unk82 - 50)) && ((chunk_array_pointer[i].unk84 + 50) >= temp_f8) && ((chunk_array_pointer[i].unk86 + 50) >= temp_f16)) {
                switch (sp6E) {
                    case 0:
                        phi_s0 = chunk_array_pointer[i].unk14;
                        break;
                    case 1:
                        phi_s0 = chunk_array_pointer[i].unk1C;
                        break;
                }
                while (phi_s0) {
                    if (phi_s0->unk24 == 1) {
                        phi_s1 |= collisionTestDynamicActorFloor((void *)arg0, phi_s0->unk1E, arg1, arg2, arg3, (f32 *)arg4);
                    }
                    phi_s0 = phi_s0->next;
                }
            }
        }
    }
    return phi_s1;
}

s32 mapPointIsInRenderedChunk(f32 arg0, f32 arg1, f32 arg2) {
    s16 temp_v0;
    s32 i;
    s16 new_var;
    f32 new_var2;
    s16 *ptr;

    i = 0;
    if (D_global_asm_807F6C28 == 0) {
        return 0xFF;
    }
    new_var2 = arg1;
    temp_v0 = mapChunkFindByPosition(arg0, new_var2, arg2, 0);
    while (i < D_global_asm_807F6C80) {
        ptr = &D_global_asm_807F6C58[i];
        new_var = temp_v0;
        if (D_global_asm_807F6C58[i] == new_var) {
            return 1;
        }
        i++;

        // fake match
        if (0) {
        }
    }

    return 0;
}

u8 mapChunkIsVisible(s16 arg0) {
    if (D_global_asm_807F6C28 == 0) {
        return 0xFF;
    }
    return chunk_array_pointer[arg0].unk1 ? TRUE : FALSE;
}

u8 mapChunkIsActive(s16 arg0) {
    if (D_global_asm_807F6C28 == 0) {
        return 0xFF;
    }
    return chunk_array_pointer[arg0].loaded == 1 ? TRUE : FALSE;
}

u8 mapChunkIsVisibleForPlayer(s16 arg0, s16 arg1) {
    if (D_global_asm_807F6C28 == 0) {
        return TRUE;
    }
    return (chunk_array_pointer[arg1].unk1 & (1 << arg0)) ? TRUE : FALSE;
}

s16 mapChunkFindAtPoint(f32 arg0, f32 arg1, f32 arg2, s16 arg3) {
    s16 sp26;
    mapCellFindAtPoint(arg0, arg1, arg2, arg3, -1, &sp26);
    return sp26;
}

// fiddly
#if !defined(NONMATCHING) || defined(NMOFF_mapCellFindAtPoint)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapCellFindAtPoint.s")
#else
// C: imported/global_asm/mapCellFindAtPoint.c (tools/import_fn.py)
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct807F70B4;

extern s32 D_global_asm_807F70AC;
extern Struct807F70B4 *D_global_asm_807F70B4;

/*
void mapCellFindAtPoint(f32 arg0, f32 arg1, f32 arg2, s16 arg3, s16 arg4, s16 *arg5) {
    s32 i;
    Struct807F70B4 *temp_v0_2;
    s16 temp_v1;

    for (i = 0; i < D_global_asm_807F70AC; i++) {
        if ((arg3 == D_global_asm_807F70B0[i].unk0) && (arg4 == D_global_asm_807F70B0[i].unk4)) {
            temp_v1 = D_global_asm_807F70B0[i].unk2;
            temp_v0_2 = &D_807F70B4[temp_v1];
            if ((temp_v0_2->unk0 <= arg0) && (arg0 <= temp_v0_2->unk6) && (temp_v0_2->unk2 <= arg1) && (arg1 <= temp_v0_2->unk8) && (temp_v0_2->unk4 <= arg2) && (arg2 <= temp_v0_2->unkA)) {
                *arg5 = temp_v1;
                mapCellFindAtPoint(arg0, arg1, arg2, arg3, temp_v1, arg5);
            }
        }
    }
}
*/

typedef struct Struct806531B8 {
    s16 chunk;
    u8 pad[2];
    f32 y;
} Struct806531B8;

s16 mapChunkFindByPosition(f32 x, f32 y, f32 z, s16 chunk) {
    s32 var_s3;
    f32 var_f20;
    u8 sp207;
    u8 var_s0;
    f32 sp200;
    Struct806531B8 sp70[50];
    s32 pad[2];
    s32 i;
    s32 j = 0;

    if (D_global_asm_807F6C28 == 0) {
        return -1;
    }
    x *= 6;
    y *= 6;
    z *= 6;
    if (mapChunkFindNodeAtPoint(x, y, z, chunk, &sp207, &sp200)) {
        if (!sp207) {
            return chunk;
        }
        sp70[0].chunk = chunk;
        sp70[0].y = sp200;
        j = 1;
    }
    var_s0 = FALSE;
    i = 0;
    while (i < D_global_asm_807F6C28) {
        if (chunk != i) {
            if (mapChunkFindNodeAtPoint(x, y, z, i, &sp207, &sp200)) {
                if (!sp207) {
                    var_s0 = TRUE;
                } else {
                    sp70[j].chunk = i;
                    sp70[j].y = sp200;
                    j++;
                    i++;
                }
            } else {
                i++;
            }
        } else {
            i++;
        }
        if (var_s0) {
            break;
        }
    }
    if (var_s0) {
        return i;
    }
    if (j == 0) {
        return chunk;
    }
    var_f20 = sp70[0].y;
    var_s3 = sp70[0].chunk;
    for (i = 0; i < j; i++) {
        if (mapFloorHeightIsBetter(var_f20, sp70[i].y, y)) {
            var_f20 = sp70[i].y;
            var_s3 = sp70[i].chunk;
        }
    }
    return var_s3;
}

s32 mapFloorHeightIsBetter(f32 arg0, f32 arg1, f32 arg2) {
    s32 phi_v0;
    s32 phi_v1;
    f32 phi_f0;
    f32 phi_f2;

    if (arg0 <= arg2) {
        phi_v0 = TRUE;
    } else {
        phi_v0 = (arg0 - arg2) < 60.0f ? TRUE : FALSE;
    }
    if (arg1 <= arg2) {
        phi_v1 = TRUE;
    } else {
        phi_v1 = (arg1 - arg2) < 60.0f ? TRUE : FALSE;
    }
    if (!phi_v0 && !phi_v1) {
        return FALSE;
    }
    if (!phi_v1) {
        return FALSE;
    }
    if (!phi_v0) {
        return TRUE;
    }
    phi_f0 = (arg2 < arg0) ? arg0 - arg2 : arg2 - arg0;
    phi_f2 = (arg2 < arg1) ? arg1 - arg2 : arg2 - arg1;
    if (phi_f0 < phi_f2) {
        return FALSE;
    } else {
        return TRUE;
    }
}

s32 mapChunkFindNodeAtPoint(f32 arg0, f32 arg1, f32 arg2, s16 chunkIndex, s8 *arg4, f32 *arg5) {
    Chunk78_7C *phi_s0;
    Chunk78_7C *temp;

    if (arg0 < chunk_array_pointer[chunkIndex].unk80) {
        return FALSE;
    }
    if (arg2 < chunk_array_pointer[chunkIndex].unk82) {
        return FALSE;
    }
    if (chunk_array_pointer[chunkIndex].unk84 < arg0) {
        return FALSE;
    }
    if (chunk_array_pointer[chunkIndex].unk86 < arg2) {
        return FALSE;
    }
    phi_s0 = chunk_array_pointer[chunkIndex].unk78;
    temp = chunk_array_pointer[chunkIndex].unk7C;
    while (phi_s0 != temp) {
        if (mapNodeBoxContainsPoint(phi_s0, arg0, arg2) && mapNodeTriangleContainsPoint(phi_s0, arg0, arg2)) {
            if (phi_s0->unk12 & 1) {
                *arg4 = 0;
            } else {
                *arg4 = 1;
                *arg5 = phi_s0->unk6;
            }
            return TRUE;
        }
        phi_s0++;
    }
    return FALSE;
}

// TODO: Can this be cleaned up any more?
s32 mapNodeBoxContainsPoint(Chunk78_7C *arg0, f32 arg1, f32 arg2) {
    f32 phi_f0;

    phi_f0 = MIN(arg0->unk0, arg0->unk2);
    if (!(phi_f0 < arg0->unk4)) {
        phi_f0 = arg0->unk4;
    }
    if (arg1 < phi_f0) {
        return FALSE;
    }
    phi_f0 = MIN(arg0->unkC, arg0->unkE);
    if (!(phi_f0 < arg0->unk10)) {
        phi_f0 = arg0->unk10;
    }
    if (arg2 < phi_f0) {
        return FALSE;
    }
    phi_f0 = MAX(arg0->unk0, arg0->unk2);
    if (!(arg0->unk4 < phi_f0)) {
        phi_f0 = arg0->unk4;
    }
    if (phi_f0 < arg1) {
        return FALSE;
    }
    phi_f0 = MAX(arg0->unkC, arg0->unkE);
    if (!(arg0->unk10 < phi_f0)) {
        phi_f0 = arg0->unk10;
    }
    if (phi_f0 < arg2) {
        return FALSE;
    }
    return TRUE;
}

#if !defined(NONMATCHING) || defined(NMOFF_mapNodeTriangleContainsPoint)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapNodeTriangleContainsPoint.s")
#else
// C: imported/global_asm/mapNodeTriangleContainsPoint.c (tools/import_fn.py)
#endif

/*
// TODO: WIP, needs a lot of TLC
u8 mapNodeTriangleContainsPoint(Chunk78_7C *arg0, f32 arg1, f32 arg2) {
    f64 temp_f12;
    f64 temp_f14;
    f64 temp_f22;
    f64 temp_f24;
    s32 i;
    f64 phi_f2;
    f64 phi_f0;
    f64 phi_f20;
    s32 phi_a0;
    s32 phi_t3;
    f64 phi_f18;
    u8 phi_v1;
    f64 var_0;
    f64 var_2;
    f64 var_c;
    f64 a1;
    f64 a2;
    f64 temp_0;

    temp_f22 = (arg0->unk0 + ((arg0->unk4 + arg0->unk2) * 0.5)) * 0.5;
    var_c = arg0->unkC;
    temp_f24 = (var_c + ((arg0->unk10 + arg0->unkE) * 0.5)) * 0.5;
    a1 = arg1;
    a2 = arg2;
    var_2 = arg0->unk2;
    phi_v1 = FALSE;
    for (i = 0; i != 3; i++) {
        switch (i) {
            default:
                // 3
                phi_f2 = (a2 - phi_f18) * temp_f12;
                phi_f0 = (a1 - var_2) * temp_f14;
                phi_f20 = ((temp_f22 - var_2) * temp_f14) - ((temp_f24 - phi_f18) * temp_f12);
                break;
            case 0:
                temp_f14 = arg0->unkE - arg0->unkC;
                temp_f12 = arg0->unk2 - arg0->unk0;
                phi_f2 = (a2 - var_c) * temp_f12;
                phi_f0 = (a1 - arg0->unk0) * temp_f14;
                phi_f20 = ((temp_f22 - arg0->unk0) * temp_f14) - ((temp_f24 - arg0->unkC) * temp_f12);
                break;
            case 1:
                temp_f14 = arg0->unk10 - arg0->unkC;
                temp_f12 = arg0->unk4 - arg0->unk0;
                phi_f2 = (a2 - arg0->unkC) * temp_f12;
                phi_f0 = (a1 - arg0->unk0) * temp_f14;
                phi_f20 = ((temp_f22 - arg0->unk0) * temp_f14) - ((temp_f24 - arg0->unkC) * temp_f12);
                break;
            case 2:
                temp_f12 = arg0->unk4 - arg0->unk2;
                temp_f14 = arg0->unk10 - arg0->unkE;
                phi_f2 = (a2 - arg0->unkE) * temp_f12;
                phi_f0 = (a1 - arg0->unk2) * temp_f14;
                phi_f20 = ((temp_f22 - arg0->unk2) * temp_f14) - ((temp_f24 - arg0->unkE) * temp_f12);
                phi_f18 = arg0->unkE;
                break;
        }
        phi_t3 = phi_f2 <= phi_f0 ? 1 : -1;
        phi_a0 = phi_f20 >= 0.0 ? 1 : -1;
        if (phi_a0 != phi_t3) {
            phi_v1 = TRUE;
        }
    }
    return !phi_v1;
}
*/

void mapChunkActivate(s16 chunkIndex) {
    chunk_array_pointer[chunkIndex].loaded = 1;
    chunk_array_pointer[chunkIndex].unk1 |= 1 << cc_player_index;
    chunk_array_pointer[chunkIndex].deload1 = character_change_array[cc_player_index].unk270[0];
    chunk_array_pointer[chunkIndex].deload2 = character_change_array[cc_player_index].unk270[1];
    chunk_array_pointer[chunkIndex].deload3 = character_change_array[cc_player_index].unk270[2];
    chunk_array_pointer[chunkIndex].deload4 = character_change_array[cc_player_index].unk270[3];
}

void mapChunkSetIndexOverride(u8 arg0) {
    D_global_asm_807F70AB = arg0;
}

void mapChunkFrameUpdate(f32 arg0, f32 arg1, f32 arg2) {
    character_change_array[cc_player_index].chunk = mapChunkFindByPosition(arg0, arg1, arg2, character_change_array[cc_player_index].chunk);
    if (D_global_asm_807F70AB != 0) {
        character_change_array[cc_player_index].chunk = character_change_array[cc_player_index].playerPointer->unk12C;
    }
    mapUpdateFogDistance(&character_change_array[cc_player_index].far, character_change_array[cc_player_index].chunk);
    D_global_asm_807F7138 = character_change_array[cc_player_index].far;
    frustumCalculateCornerRays(D_global_asm_807F5FB4, D_global_asm_807F5FB0, D_global_asm_807F7138);
    frustumCornersTransformByInverse(&character_change_array[cc_player_index].unk8[D_global_asm_807444FC]);
    frustumOrientPolyNormals(arg0, arg1, arg2, (GlobalASMStruct64 *)&D_global_asm_807F5E68, (f32 *)&D_global_asm_807F5E20);
    mapChunkClearBounds();
    mapChunkActivate(character_change_array[cc_player_index].chunk);
    mapTriggerCollectZonesAtPoint(arg0, arg1, arg2);
    D_global_asm_807F6C80 = 0;
    D_global_asm_807F6C08 = 0;
    mapChunkTraversePortals(
        character_change_array[cc_player_index].chunk,
        0,
        character_change_array[cc_player_index].unk270[0],
        character_change_array[cc_player_index].unk270[1],
        character_change_array[cc_player_index].unk270[2],
        character_change_array[cc_player_index].unk270[3],
        arg0,
        arg1,
        arg2);
    mapChunkRenderNodes(arg0, arg1, arg2);
    effectWaterUpdateMeshes(arg0, arg1, arg2, cc_player_index);
    actorCalculateTargetDistancesAndAngles(arg0, arg1, arg2);
    mapChunksApplyLights(arg0, arg1, arg2);
}

// Loops over a DL and replaces texture indices with RDRAM pointers for G_SETTIMG commands
Gfx *mapChunkLoadAssetRefs(Gfx *dl, Gfx *arg1, s16 arg2) {
    s32 cmd;
    s32 i = 0;

    // fake match
    if (0) {
    }

    while ((dl != arg1) && (i < arg2)) {
        cmd = dl->words.w0 >> 0x18;
        if (cmd == G_SETTIMG) {
            if (((dl->setimg.dram * 0x10) >> 0x1C) == 0) {
                dl->setimg.dram = (unsigned int)(getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, dl->setimg.dram, 0U, 0U));
                i++;
            }
        }
        dl++;
    }
    return dl;
}

void mapChunkReleaseAssets(Gfx *arg0, Gfx *arg1) {
    s32 temp[2];
    s32 sp44;
    u32 sp40;
    u32 new_var;
    u32 temp_a0;
    while (arg0 != arg1) {
        new_var = arg0->words.w0 >> 0x18;
        if (new_var == G_SETTIMG)
        {
            temp_a0 = arg0->words.w1;
            do {
                if (IS_RAM_PTR(temp_a0)) {
                    assetRefBstLookupByHash(temp_a0, (s32)&sp44, (s32)&sp40);
                    assetFreeBuffer((void *)arg0->words.w1, 0x542, 0x22);
                    arg0->words.w1 = sp40;
                }
            } while (0);
        }
        arg0++;
    }
}

void mapChunkRequestStreaming(s16 index) {
    chunk_array_pointer[index].unk7 |= 8;
}

#if !defined(NONMATCHING) || defined(NMOFF_mapChunkUpdateAssetStreaming)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapChunkUpdateAssetStreaming.s")
#else
// C: imported/global_asm/mapChunkUpdateAssetStreaming.c (tools/import_fn.py)
#endif

void mapChunkRenderNodes(f32 arg0, f32 arg1, f32 arg2) {
    s32 i;

    mapChunkBuildClipFrusta(arg0, arg1, arg2);
    for (i = 0; i < D_global_asm_807F70AC; i++) {
        D_global_asm_807F70B0[i].unk18 = 0;
    }
    mapCellUpdateVisibility(arg0, arg1, arg2, -1);
    mapTriggerApplyZones(arg0, arg1, arg2);
}

void mapChunkBuildClipFrusta(f32 arg0, f32 arg1, f32 arg2) {
    f32 spF8[4][4];
    f32 spB8[4][4];
    s32 i;
    s32 sp84[12];

    frustumCalculateCornerRays(D_global_asm_807F5FB4, D_global_asm_807F5FB0, D_global_asm_807F5FAC);
    guMtxL2F(&spF8[0], &character_change_array[cc_player_index].unk8[D_global_asm_807444FC]);
    matrix4Invert(&spB8[0], &spF8[0]);
    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if (chunk_array_pointer[i].loaded == 1) {
            mapScreenRectBuildFrustum(chunk_array_pointer[i].deload1, chunk_array_pointer[i].deload2, chunk_array_pointer[i].deload3, chunk_array_pointer[i].deload4, arg0, arg1, arg2, cc_player_index, &spB8[0], (u8 *)&chunk_array_pointer[i].pad2, &sp84);
            if (i == D_global_asm_807482F4) {
                memcpy(&D_global_asm_807F7148, &chunk_array_pointer[i].pad2, 0x140);
            }
        }
    }
}

// cc, matrix, loop
#if !defined(NONMATCHING) || defined(NMOFF_mapScreenRectBuildFrustum)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapScreenRectBuildFrustum.s")
#else
// C: imported/global_asm/mapScreenRectBuildFrustum.c (tools/import_fn.py)
#endif

#if !defined(NONMATCHING) || defined(NMOFF_mapTriggerCollectZonesAtPoint)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapTriggerCollectZonesAtPoint.s")
#else
// C: imported/global_asm/mapTriggerCollectZonesAtPoint.c (tools/import_fn.py)
#endif

extern u8 D_global_asm_807F7048[];
extern u8 D_global_asm_807F7058;

void mapTriggerApplyZones(f32 arg0, f32 arg1, f32 arg2) {
    s32 i;
    s32 j;
    u8 done;
    Struct807F70B8 *entry;
    s16 *ids;
    u8 idx;

    done = FALSE;
    for (i = 0; i < D_global_asm_807F7058; i++) {
        idx = D_global_asm_807F7048[i];
        if (D_global_asm_807F70B8[idx] != NULL) {
            entry = D_global_asm_807F70B8[idx];
            if (!done) {
                if (entry->unk56 != 0) {
                    done = TRUE;
                    for (j = 0; j < D_global_asm_807F70AC; j++) {
                        D_global_asm_807F70B0[j].unk18 = 0;
                    }
                    ids = entry->unk36;
                    for (j = 0; j < entry->unk56; j++) {
                        mapCellSetFlag(ids[j], 1);
                    }
                } else {
                    ids = entry->unk14;
                    for (j = 0; j < entry->unk34; j++) {
                        mapCellSetFlag(ids[j], 0);
                    }
                }
            }
        }
    }
}

void mapCellSetFlag(s32 arg0, u8 arg1) {
    s32 found;
    s32 i;
    s32 max;

    for (i = 0, found = 0; !found && i < D_global_asm_807F70AC; i++) {
        if (arg0 == D_global_asm_807F70B0[i].unk2) {
            D_global_asm_807F70B0[i].unk18 = arg1;
            if (arg1) {
                D_global_asm_807F70B0[i].unk19 = 1;
            }
            found = TRUE;
        }
    }
    for (i = 0; i < D_global_asm_807F70AC; i++) {
        if (arg0 == D_global_asm_807F70B0[i].unk4) {
            mapCellSetFlag(D_global_asm_807F70B0[i].unk2, arg1);
        }
    }
}

// rodata
#if !defined(NONMATCHING) || defined(NMOFF_mapTriangleHeightAtPoint)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapTriangleHeightAtPoint.s")
#else
// C: imported/global_asm/mapTriangleHeightAtPoint.c (tools/import_fn.py)
#endif

s32 mapTriangleBoundsContainPoint(Struct80654E84 *arg0, f32 arg1, f32 arg2) {
    f32 var_f0;
    f32 var_f12;
    f32 var_f16;
    f32 var_f2;

    var_f0 = MIN(arg0->unk0, arg0->unk2);
    if (!(var_f0 < arg0->unk4)) {
        var_f0 = arg0->unk4;
    }
    var_f12 = MIN(arg0->unkC, arg0->unkE);
    if (!(var_f12 < arg0->unk10)) {
        var_f12 = arg0->unk10;
    }
    var_f16 = MAX(arg0->unk0, arg0->unk2);
    if (!(arg0->unk4 < var_f16)) {
        var_f16 = arg0->unk4;
    }
    var_f2 = MAX(arg0->unkC, arg0->unkE);
    if (!(arg0->unk10 < var_f2)) {
        var_f2 = arg0->unk10;
    }
    if (!(!(arg1 < var_f0) && !(var_f16 < arg1) && !(arg2 < var_f12) && !(var_f2 < arg2))) {
        return FALSE;
    } else {
        return TRUE;
    }
}

#if !defined(NONMATCHING) || defined(NMOFF_mapTriangleContainsPoint)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapTriangleContainsPoint.s")
#else
// C: imported/global_asm/mapTriangleContainsPoint.c (tools/import_fn.py)
#endif


s32 mapBspBoxInFrustum(s16, s16, s16, s16, s32, s32, f32, f32, f32, f32, u8 *);

void mapCellUpdateVisibility(f32 arg0, f32 arg1, f32 arg2, s32 arg3) {
    s32 i;
    s16 idx;

    for (i = 0; i < D_global_asm_807F70AC; i++) {
        if (arg3 == D_global_asm_807F70B0[i].unk4) {
            if (chunk_array_pointer[D_global_asm_807F70B0[i].unk0].loaded == 1) {
                idx = D_global_asm_807F70B0[i].unk2;
                if (mapBspBoxInFrustum(
                    D_global_asm_807F70B4[idx].unk0,
                    D_global_asm_807F70B4[idx].unk2,
                    D_global_asm_807F70B4[idx].unk4,
                    D_global_asm_807F70B4[idx].unk6,
                    D_global_asm_807F70B4[idx].unk8,
                    D_global_asm_807F70B4[idx].unkA,
                    arg0,
                    arg1,
                    arg2,
                    D_global_asm_807F5FAC,
                    &chunk_array_pointer[D_global_asm_807F70B0[i].unk0].pad2[0]) != 0) {
                    D_global_asm_807F70B0[i].unk18 = 1;
                    D_global_asm_807F70B0[i].unk19 = 1;
                }
                if (D_global_asm_807F70B0[i].unk18 != 0) {
                    mapCellUpdateVisibility(arg0, arg1, arg2, D_global_asm_807F70B0[i].unk2);
                }
            }
        }
    }
}

#if !defined(NONMATCHING) || defined(NMOFF_mapChunksApplyLights)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapChunksApplyLights.s")
#else
// C: imported/global_asm/mapChunksApplyLights.c (tools/import_fn.py)
#endif

void mapChunkFreeIdleBuffers(void) {
    s32 i;

    if (D_global_asm_807F713A) {
        matrixCacheEvict(0, 0x190);
    }
    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if (chunk_array_pointer[i].unk3 && chunk_array_pointer[i].visible != 2 && !chunk_array_pointer[i].unk4) {
            void *temp = (void *)chunk_array_pointer[i].unk60[D_global_asm_807444FC];
            if (temp != NULL) {
                free(temp);
                chunk_array_pointer[i].unk60[D_global_asm_807444FC] = (s32)NULL;
            }
        }
    }
}

void mapChunkReleaseAndAdvance(void) {
    Chunk14 *current;

    if (mapChunkIsVisible(D_global_asm_807F70AA) == 0) {
        current = chunk_array_pointer[D_global_asm_807F70AA].unk14;
        while (current) {
            modelSlotFreeTexAnimBuffers(current->unk0, current->unk24);
            modelSlotFreeAssetTextures(current->unk0, current->unk24);
            current = current->next;
        }
        current = chunk_array_pointer[D_global_asm_807F70AA].unk1C;
        while (current) {
            modelSlotFreeTexAnimBuffers(current->unk0, current->unk24);
            modelSlotFreeAssetTextures(current->unk0, current->unk24);
            current = current->next;
        }
    }
    D_global_asm_807F70AA++;
    if (D_global_asm_807F6C28 == D_global_asm_807F70AA) {
        D_global_asm_807F70AA = 0;
    }
}

extern s16 D_global_asm_807F6C30[];

s32 mapPortalChunkStackContains(s16 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < arg1; i++) {
        if (arg0 == D_global_asm_807F6C30[i]) {
            return TRUE;
        }

        // fake match
        if (0) {
        }
    }

    return FALSE;
}

Gfx* mapViewDrawPass(Gfx*, void*, u8);      /* extern */
Gfx* spriteListRender(Gfx*, s32);           /* extern */
void* mapChunkEmitLayerDisplayLists(Gfx*, s32, s32);       /* extern */
Gfx* billboardRenderQueued(Gfx*, s16);           /* extern */
void* effectWaterRenderSurfaces(Gfx*, s32, s32);       /* extern */

typedef struct Struct807F6C0C {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x8 - 0x6];
    s32 unk8;
    s32 unkC;
} Struct807F6C0C;

extern void* D_global_asm_807F5DE8;
extern void* D_global_asm_807F5DEC;
extern u8 D_global_asm_807F5FEC;
extern Struct80630B70* D_global_asm_807F5FFC;
extern u8 D_global_asm_807F6009;
extern s32 D_global_asm_807F600C;
extern s16 D_global_asm_807F6BF0[];
extern u8 D_global_asm_807F6C08;
extern Struct807F6C0C* D_global_asm_807F6C0C;
extern s16 D_global_asm_807F6C58[];
extern s32 D_global_asm_807F6C80;
extern void* D_global_asm_807F7074;

typedef struct Struct80655DD0_arg1 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct80655DD0_arg1;

Gfx *mapChunksRender(Gfx * dl, Struct80655DD0_arg1 * arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    s32 i;
    s32 var_s6;
    s32 var_a1;
    s32 sp60;

    var_s6 = 0;
    sp60 = D_global_asm_807F5FEC && character_change_array[cc_player_index].fov_y == 45.0;
    gDPPipeSync(dl++);
    if (arg5 & 0x10) {
        gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPSegment(dl++, 0x06, osVirtualToPhysical(D_global_asm_807F5DE8));
        gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
        dl = mapViewDrawPass(dl, arg1, 1);
        if (arg1->unk8 != -1) {
            gDPPipeSync(dl++);
            gSPDisplayList(dl++, osVirtualToPhysical((void *)arg1->unk8));
        }
        dl = effectWaterRenderSurfaces(dl, 0, 0);
        for (i = 0; i < D_global_asm_807F6C08; i++) {
            if (D_global_asm_807F6C0C[D_global_asm_807F6BF0[i]].unk8 != -1) {
                gDPPipeSync(dl++);
                gSPDisplayList(dl++, osVirtualToPhysical((void *)D_global_asm_807F6C0C[D_global_asm_807F6BF0[i]].unk8));
            }
            if (D_global_asm_807F6C0C[D_global_asm_807F6BF0[i]].unkC != -1) {
                gDPPipeSync(dl++);
                gSPDisplayList(dl++, osVirtualToPhysical((void *)D_global_asm_807F6C0C[D_global_asm_807F6BF0[i]].unkC));
            }
        }
        gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    }
    for (i = D_global_asm_807F6C80 - 1; i >= 0; i--) {
        var_s6 = D_global_asm_807F6C58[i];
        if (chunk_array_pointer[var_s6].loaded == 1) {
            if (chunk_array_pointer[var_s6].unk2 != 0) {
                mapChunkAnimateTextures(var_s6);
                chunk_array_pointer[var_s6].unk2 = 0;
            }
            gDPPipeSync(dl++);
            gDPSetScissorFrac(dl++, G_SC_NON_INTERLACE,
                chunk_array_pointer[var_s6].deload1 * 4.0f,
                chunk_array_pointer[var_s6].deload2 * 4.0f,
                chunk_array_pointer[var_s6].deload3 * 4.0f,
                chunk_array_pointer[var_s6].deload4 * 4.0f);
            mapSetClipBounds(
                chunk_array_pointer[var_s6].deload1,
                chunk_array_pointer[var_s6].deload2,
                chunk_array_pointer[var_s6].deload3,
                chunk_array_pointer[var_s6].deload4);
            dl = fogRender(dl);
            if (arg5 & 0x10) {
                dl = mapChunkEmitSegmentCommands(dl, var_s6);
                if (chunk_array_pointer[var_s6].unk2C != -1) {
                    gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    gSPSegment(dl++, 0x06, osVirtualToPhysical((void *)chunk_array_pointer[var_s6].unk58));
                    gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
                    dl = mapChunkEmitLayerDisplayLists(dl, var_s6, 0);
                    gDPPipeSync(dl++);
                    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                }
                if (chunk_array_pointer[var_s6].unk34 != -1) {
                    gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    gSPSegment(dl++, 0x06, osVirtualToPhysical((void *)chunk_array_pointer[var_s6].unk58));
                    gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
                    dl = mapChunkEmitLayerDisplayLists(dl, var_s6, 2);
                    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                }
            }
            gDPPipeSync(dl++);
            if (!(D_global_asm_807FBB64 & 0x01000000)) {
                dl = billboardRenderQueued(dl, var_s6);
            }
            dl = spriteListRender(dl, chunk_array_pointer[var_s6].unk24);
            D_global_asm_807F6009 = 0xFF;
            var_a1 = (s32)(((u8)sp60) ? chunk_array_pointer[var_s6].unk18 : (s32)chunk_array_pointer[var_s6].unk14);
            dl = renderEntryListBuildDisplayList(dl, (Struct80630B70 *)var_a1, arg2, arg3, arg4, arg5, var_s6, sp60);
            if (arg5 & 0x10) {
                gSPLoadGeometryMode(dl++, 0);
                gSPSetGeometryMode(dl++, G_SHADE | G_SHADING_SMOOTH);
                dl = fogRender(dl);
                dl = mapChunkEmitSegmentCommands(dl, var_s6);
                if (chunk_array_pointer[var_s6].unk30 != -1) {
                    gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    gSPSegment(dl++, 0x06, osVirtualToPhysical((void *)chunk_array_pointer[var_s6].unk58));
                    gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
                    dl = mapChunkEmitLayerDisplayLists(dl, var_s6, 1);
                    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    gDPPipeSync(dl++);
                }
                if (chunk_array_pointer[var_s6].unk38 != -1) {
                    gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    gSPSegment(dl++, 0x06, osVirtualToPhysical((void *)chunk_array_pointer[var_s6].unk58));
                    gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
                    dl = mapChunkEmitLayerDisplayLists(dl, var_s6, 3);
                    gDPPipeSync(dl++);
                    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                }
            }
        }
    }
    if (arg5 & 0x10) {
        gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPSegment(dl++, 0x06, osVirtualToPhysical(D_global_asm_807F5DE8));
        gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
        dl = mapViewDrawPass(dl, arg1, 2);
        if (D_global_asm_807FBB64 & 0x1000) {
            gDPPipeSync(dl++);
            dl = func_critter_80027034(dl);
            gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        }
        dl = effectWaterRenderSurfaces(dl, var_s6, 1);
        gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gDPPipeSync(dl++);
        dl = renderDepthSortedTargets(dl);
    }
    for (i = D_global_asm_807F6C80 - 1; i >= 0; i--) {
        var_s6 = D_global_asm_807F6C58[i];
        if (chunk_array_pointer[var_s6].loaded == 1) {
            gDPPipeSync(dl++);
            gDPSetScissorFrac(dl++, G_SC_NON_INTERLACE,
                chunk_array_pointer[var_s6].deload1 * 4.0f,
                chunk_array_pointer[var_s6].deload2 * 4.0f,
                chunk_array_pointer[var_s6].deload3 * 4.0f,
                chunk_array_pointer[var_s6].deload4 * 4.0f);
            mapSetClipBounds(
                chunk_array_pointer[var_s6].deload1,
                chunk_array_pointer[var_s6].deload2,
                chunk_array_pointer[var_s6].deload3,
                chunk_array_pointer[var_s6].deload4);
            D_global_asm_807F6009 = 0xFF;
            var_a1 = (s32)(((u8)sp60) ? chunk_array_pointer[var_s6].unk20 : (s32)chunk_array_pointer[var_s6].unk1C);
            dl = renderEntryListBuildDisplayList(dl, (Struct80630B70 *)var_a1, arg2, arg3, arg4, arg5, var_s6, sp60);
            if (D_global_asm_807FBB64 & 0x01000000) {
                dl = billboardRenderQueued(dl, var_s6);
            }
        }
    }
    if (arg5 & 0x10) {
        gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPSegment(dl++, 0x06, osVirtualToPhysical(D_global_asm_807F5DE8));
        gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
        dl = mapViewDrawPass(dl, arg1, 3);
        gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gDPPipeSync(dl++);
    }
    gDPPipeSync(dl++);
    gDPSetScissorFrac(dl++, G_SC_NON_INTERLACE,
        character_change_array[cc_player_index].unk270[0] * 4.0f,
        character_change_array[cc_player_index].unk270[1] * 4.0f,
        character_change_array[cc_player_index].unk270[2] * 4.0f,
        character_change_array[cc_player_index].unk270[3] * 4.0f);
    mapSetClipBounds(
        character_change_array[cc_player_index].unk270[0],
        character_change_array[cc_player_index].unk270[1],
        character_change_array[cc_player_index].unk270[2],
        character_change_array[cc_player_index].unk270[3]);
    D_global_asm_807F600C = 0;
    dl = renderEntryListBuildDisplayList(dl, D_global_asm_807F5FFC, arg2, arg3, arg4, arg5, -1, 0U);
    dl = billboardRenderQueued(dl, -1);
    return dl;
}

// Displaylist stuff, chunks
#if !defined(NONMATCHING) || defined(NMOFF_mapChunkEmitLayerDisplayLists)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapChunkEmitLayerDisplayLists.s")
#else
// C: imported/global_asm/mapChunkEmitLayerDisplayLists.c (tools/import_fn.py)
#endif

void mapChunkEffectSetFlag(s16 arg0, s16 arg1, u8 arg2, u8 arg3) {
    s32 i;

    for (i = 0; i < chunk_array_pointer[arg0].unk50; i++) {
        if (arg1 == chunk_array_pointer[arg0].unk4C[i].unk0) {
            if (arg3) {
                chunk_array_pointer[arg0].unk4C[i].unk2 |= (1 << arg2);
                return;
            }
            chunk_array_pointer[arg0].unk4C[i].unk2 &= ~(1 << arg2);
            return;
        }
    }
}

s32 mapPortalIsUnblocked(s32);                  /* extern */
s32 mapGridQuadClipToFrustum(s32, f32, f32, f32);   /* extern */

extern Struct807F6C0C *D_global_asm_807F6C0C;
extern s32 D_global_asm_807F6C10;
extern Struct807F6C1C *D_global_asm_807F6C1C;
extern s32 D_global_asm_807F6C20;
extern u8 *D_global_asm_807F6C2C;
extern s16 D_global_asm_807F6C30[];
extern u8 D_global_asm_807F7078[];

void mapChunkTraversePortals(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, f32 arg7, f32 arg8) {
    s32 temp_s1;
    s32 temp_v0;
    s32 var_s0;
    s32 spC8;
    s32 spC4;
    s32 spC0;
    s32 spBC;
    s32 spB8;
    s32 spB4;
    s32 spB0;
    s32 spAC;
    s32 spA8;
    s32 spA4;
    s32 spA0;
    s32 sp9C;
    u8 cond2;
    u8 cond3;
    s32 cond1;
    s32 var_s2;
    s32 var_v1;

    mapVisibleChunkAdd(arg0);
    for (var_s2 = 0; var_s2 < D_global_asm_807F6C20; var_s2++) {
        if ((arg0 == D_global_asm_807F6C1C[var_s2].unk2) && (!mapPortalChunkStackContains(D_global_asm_807F6C1C[var_s2].unk4, arg1))) {
            if (D_global_asm_807F6C1C[var_s2].unk9) {
                D_global_asm_807F6C1C[var_s2].unk8 = 1;
                temp_s1 = var_s2 / 2;
                if (mapPortalIsUnblocked(temp_s1)) {
                    cond3 = mapGridPointEmit(temp_s1, arg6, arg7, arg8);
                    if (cond3) {
                        spB0 = arg4;
                        spB8 = arg2;
                        spB4 = arg3;
                        spAC = arg5;
                    } else if (mapGridPointPlaneDistanceWithin(temp_s1, arg6, arg7, arg8, D_global_asm_807F6C1C[var_s2].unk6)) {
                        cond1 = mapGridQuadClipToFrustum(temp_s1, arg6, arg7, arg8);
                        if (cond1) {
                            mapPolyProjectToScreenRect(cond1, &spC8, &spC4, &spC0, &spBC);
                            cond2 = mapRectOverlapTest(spC8, spC4, spC0, spBC, arg2, arg3, arg4, arg5, &spB8, &spB4, &spB0, &spAC);
                        }
                    } else {
                        cond1 = 0;
                        var_v1 = FALSE;
                        var_s0 = 0;
                        while (!var_v1 && (var_s0 < D_global_asm_807F6C10)) {
                            if ((var_s2 == D_global_asm_807F6C0C[var_s0].unk2) && (D_global_asm_807F6C0C[var_s0].unk0 == D_global_asm_807F6C1C[var_s2].unk4)) {
                                var_v1 = TRUE;
                            } else {
                                var_s0++;
                            }
                        }
                        if ((var_v1 != 0) && (mapGridPointPlaneDistanceWithin(temp_s1, arg6, arg7, arg8, D_global_asm_807F6C0C[var_s0].unk4))) {
                            temp_v0 = mapGridQuadClipToFrustum(temp_s1, arg6, arg7, arg8);
                            if (temp_v0) {
                                mapPolyProjectToScreenRect(temp_v0, &spC8, &spC4, &spC0, &spBC);
                                if (mapRectOverlapTest(spC8, spC4, spC0, spBC, arg2, arg3, arg4, arg5, &spB8, &spB4, &spB0, &spAC) != 0) {
                                    mapVisiblePortalAdd(var_s0);
                                }
                            }
                        }
                        if (actorTargetTableHasPortalSlot(var_s2)) {
                            temp_v0 = mapGridQuadClipToFrustum(temp_s1, arg6, arg7, arg8);
                            if (temp_v0) {
                                mapPolyProjectToScreenRect(temp_v0, &spC8, &spC4, &spC0, &spBC);
                                if (mapRectOverlapTest(spC8, spC4, spC0, spBC, arg2, arg3, arg4, arg5, &spB8, &spB4, &spB0, &spAC)) {
                                    D_global_asm_807F6C2C[var_s2] = 1;
                                }
                            }
                        }
                    }
                    if (((cond1) && (cond2)) || (cond3)) {
                        D_global_asm_807F6C2C[var_s2] = 1;
                        temp_s1 = D_global_asm_807F6C1C[var_s2].unk4;
                        if (D_global_asm_807F7078[temp_s1]) {
                            chunk_array_pointer[temp_s1].loaded = 1;
                            chunk_array_pointer[temp_s1].unk1 |= 1 << cc_player_index;
                            mapRectIntersect(spB8, spB4, spB0, spAC,
                                chunk_array_pointer[temp_s1].deload1,
                                chunk_array_pointer[temp_s1].deload2,
                                chunk_array_pointer[temp_s1].deload3,
                                chunk_array_pointer[temp_s1].deload4,
                                &spA8, &spA4, &spA0, &sp9C);
                            chunk_array_pointer[temp_s1].deload1 = spA8;
                            chunk_array_pointer[temp_s1].deload2 = spA4;
                            chunk_array_pointer[temp_s1].deload3 = spA0;
                            chunk_array_pointer[temp_s1].deload4 = sp9C;
                            D_global_asm_807F6C30[arg1] = arg0;
                            mapChunkTraversePortals(temp_s1, arg1 + 1, spB8, spB4, spB0, spAC, arg6, arg7, arg8);
                        }
                    }
                }
            }
        }
    }
}

extern u8 D_global_asm_807F7060[];
extern u8 D_global_asm_807F7070;

s32 mapPortalIsUnblocked(s32 arg0) {
    u8 *ptr;
    ptr = D_global_asm_807F7060;
    if (D_global_asm_807F7070 > 0) {
        do {
            do {
                if (arg0 == (*ptr)) {
                    return 0;
                }
                ptr++; \
                if (ptr) { }
            } while (ptr < (&D_global_asm_807F7060[D_global_asm_807F7070]));
        } while (0);
    }
    return 1;
}

void mapVisiblePortalAdd(s32 arg0) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C08; i++) {
        if (D_global_asm_807F6BF0[i] == arg0) {
            return;
        }
    }
    if (i != 0xC) {
        D_global_asm_807F6BF0[D_global_asm_807F6C08] = arg0;
        D_global_asm_807F6C08++;
    }
}

void mapVisibleChunkAdd(s16 arg0) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C80; i++) {
        if (D_global_asm_807F6C58[i] == arg0) {
            return;
        }
    }
    D_global_asm_807F6C58[D_global_asm_807F6C80++] = arg0;
}

u8 mapGridPointEmit(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 var_f2;
    s32 temp;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    u8 sp4C[40];
    f32 sp48;
    f32 sp44;
    f32 sp40;

    sp40 = __ll_to_f(D_global_asm_807F6C24[arg0].unk10);
    sp44 = __ll_to_f(D_global_asm_807F6C24[arg0].unk8);
    sp48 = __ll_to_f(D_global_asm_807F6C24[arg0].unk0);
    var_f2 = (__ll_to_f(D_global_asm_807F6C24[arg0].unk18) + ((sp48 * arg1) + (sp44 * arg2) + (sp40 * arg3))) / D_global_asm_807F6C24[arg0].unk20;
    if (var_f2 < 0.0) {
        var_f2 = 0.0 - var_f2;
    }
    if (var_f2 > 80.0) {
        return FALSE;
    } else {
        mapGridPlaneProjectPoint(arg0, arg1, arg2, arg3, &sp7C, &sp78, &sp74);
        mapGridPointBuildVectors(arg0, sp7C, sp78, sp74, (Struct80657974_arg4 *)&sp4C);
        if (mapGridQuadContainsPoint(&sp4C) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

#if !defined(NONMATCHING) || defined(NMOFF_mapGridQuadContainsPoint)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapGridQuadContainsPoint.s")
#else
// C: imported/global_asm/mapGridQuadContainsPoint.c (tools/import_fn.py)
#endif

void mapGridPointBuildVectors(s32 arg0, f32 arg1, f32 arg2, f32 arg3, Struct80657974_arg4* arg4) {
    s32 i;

    switch (D_global_asm_807F6C24[arg0].unk28) {
        case 0:
            arg4->unk20 = arg1;
            arg4->unk24 = arg2;
            for (i = 0; i < 4; i++) {
                arg4->unk0[i] = D_global_asm_807F6C14[arg0].unk0[i];
                arg4->unk10[i] = D_global_asm_807F6C14[arg0].unk10[i];
            }
            break;
        case 1:
            arg4->unk20 = arg1;
            arg4->unk24 = arg3;
            for (i = 0; i < 4; i++) {
                arg4->unk0[i] = D_global_asm_807F6C14[arg0].unk0[i];
                arg4->unk10[i] = D_global_asm_807F6C14[arg0].unk20[i];
            }
            break;
        case 2:
            arg4->unk20 = arg2;
            arg4->unk24 = arg3;
            for (i = 0; i < 4; i++) {
                arg4->unk0[i] = D_global_asm_807F6C14[arg0].unk10[i];
                arg4->unk10[i] = D_global_asm_807F6C14[arg0].unk20[i];
            }
            break;
    }
}


void mapGridPlaneProjectPoint(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 *arg4, f32 *arg5, f32 *arg6) {
    s32 temp;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;

    sp24 = __ll_to_f(-D_global_asm_807F6C24[arg0].unk18);
    sp28 = __ll_to_f(D_global_asm_807F6C24[arg0].unk8);
    sp2C = __ll_to_f(D_global_asm_807F6C24[arg0].unk0);
    sp30 = (sp24 - ((__ll_to_f(D_global_asm_807F6C24[arg0].unk10) * arg3) + ((sp2C * arg1) + (sp28 * arg2)))) / D_global_asm_807F6C24[arg0].unk24;
    *arg4 = (__ll_to_f(D_global_asm_807F6C24[arg0].unk0) * sp30) + arg1;
    *arg5 = (__ll_to_f(D_global_asm_807F6C24[arg0].unk8) * sp30) + arg2;
    *arg6 = (__ll_to_f(D_global_asm_807F6C24[arg0].unk10) * sp30) + arg3;
}

void mapRectIntersect(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8, s32 *arg9, s32 *argA, s32 *argB) {
    if (arg0 == arg2 || arg1 == arg3) {
        *arg8 = arg4;
        *arg9 = arg5;
        *argA = arg6;
        *argB = arg7;
    } else if (arg4 == arg6 || arg5 == arg7) {
        *arg8 = arg0;
        *arg9 = arg1;
        *argA = arg2;
        *argB = arg3;
    } else {
        *arg8 = MIN(arg0, arg4);
        *arg9 = MIN(arg1, arg5);
        *argA = MAX(arg2, arg6);
        *argB = MAX(arg3, arg7);
    }
}

s32 mapRectOverlapTest(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8, s32 *arg9, s32 *argA, s32 *argB) {
    if (arg0 == -1) {
        return FALSE;
    }
    if (arg4 == -1) {
        return FALSE;
    }
    *arg8 = MAX(arg0, arg4);
    *arg9 = MAX(arg1, arg5);
    *argA = MIN(arg2, arg6);
    *argB = MIN(arg3, arg7);
    if (*arg8 >= *argA) {
        return FALSE;
    }
    if (*arg9 >= *argB) {
        return FALSE;
    }
    return TRUE;
}

u8 mapGridPointPlaneDistanceWithin(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4) {
    f32 temp[2];
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 var_f12;

    sp24 = __ll_to_f(D_global_asm_807F6C24[arg0].unk10);
    sp28 = __ll_to_f(D_global_asm_807F6C24[arg0].unk8);
    sp2C = __ll_to_f(D_global_asm_807F6C24[arg0].unk0);
    var_f12 = (__ll_to_f(D_global_asm_807F6C24[arg0].unk18) + ((sp2C * arg1) + (sp28 * arg2) + (sp24 * arg3))) / D_global_asm_807F6C24[arg0].unk20;
    if (var_f12 < 0.0) {
        var_f12 = 0.0 - var_f12;
    }
    return var_f12 <= arg4;
}

#if !defined(NONMATCHING) || defined(NMOFF_mapGridQuadClipToFrustum)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapGridQuadClipToFrustum.s")
#else
extern Struct807F6D78 D_global_asm_807F6C88[4];
extern Struct807F6D78 D_global_asm_807F6E68[];
extern Struct807F6D78 D_global_asm_807F6F58[];
void mapPolyClipToFrustumPlane(Struct807F6D78 *in, Struct807F6D78 *out, s32 count, s32 *outCount, s32 plane);

// Clips quad arg0 against five planes (0-4), ping-ponging between two vertex
// buffers; returns the vertex count left in D_global_asm_807F6D78, 0 if < 3.
// Written from the original asm: Donkey-Kong-64-Recompiled's version drops
// plane 1 and 3 (its widescreen change) and copies between passes.
s32 mapGridQuadClipToFrustum(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    s32 countA;
    s32 countB;
    Struct807F6C14 *quad;
    s32 i;

    countB = 0;
    countA = 0;
    quad = &D_global_asm_807F6C14[arg0];
    for (i = 0; i < 4; i++) {
        D_global_asm_807F6C88[i].unk0 = quad->unk0[i];
        D_global_asm_807F6C88[i].unk4 = quad->unk10[i];
        D_global_asm_807F6C88[i].unk8 = quad->unk20[i];
    }
    mapPolyClipToFrustumPlane(D_global_asm_807F6C88, D_global_asm_807F6E68, 4, &countA, 0);
    if (countA == 0) {
        return 0;
    }
    mapPolyClipToFrustumPlane(D_global_asm_807F6E68, D_global_asm_807F6F58, countA, &countB, 1);
    if (countB == 0) {
        return 0;
    }
    mapPolyClipToFrustumPlane(D_global_asm_807F6F58, D_global_asm_807F6E68, countB, &countA, 2);
    if (countA == 0) {
        return 0;
    }
    mapPolyClipToFrustumPlane(D_global_asm_807F6E68, D_global_asm_807F6F58, countA, &countB, 3);
    if (countB == 0) {
        return 0;
    }
    mapPolyClipToFrustumPlane(D_global_asm_807F6F58, D_global_asm_807F6D78, countB, &countA, 4);
    if (countA < 3) {
        countA = 0;
    }
    return countA;
}
#endif

#if !defined(NONMATCHING) || defined(NMOFF_mapPolyClipToFrustumPlane)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapPolyClipToFrustumPlane.s")
#else
// C: imported/global_asm/mapPolyClipToFrustumPlane.c (tools/import_fn.py)
#endif

#if !defined(NONMATCHING) || defined(NMOFF_mapFrustumPlaneIntersectEdge)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/mapFrustumPlaneIntersectEdge.s")
#else
// C: imported/global_asm/mapFrustumPlaneIntersectEdge.c (tools/import_fn.py)
#endif

/*
// TODO: oof
void mapFrustumPlaneIntersectEdge(f32 arg0[4][4], f32 arg1[4][4], s32 arg2, f32 arg3[4][4]) {
    f32 (*temp_v0)[4];
    f64 temp_f24;

    temp_v0 = &D_global_asm_807F5E68[arg2][0][0];
    temp_f24 = (temp_v0[3][2] + ((temp_v0[2][0] * arg0[0][0]) + (temp_v0[2][2] * arg0[0][1]) + (temp_v0[3][0] * arg0[0][2]))) / (((arg0[0][2] - arg1[0][2]) * temp_v0[3][0]) + ((temp_v0[2][0] * (arg0[0][0] - arg1[0][0])) + (temp_v0[2][2] * (arg0[0][1] - arg1[0][1]))));
    arg3[0][0] = ((arg1[0][0] - arg0[0][0]) * temp_f24) + arg0[0][0];
    arg3[0][1] = ((arg1[0][1] - arg0[0][1]) * temp_f24) + arg0[0][1];
    arg3[0][2] = ((arg1[0][2] - arg0[0][2]) * temp_f24) + arg0[0][2];
}
*/

void mapPolyProjectToScreenRect(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    f32 sp7C;
    f32 sp78;
    s16 var_a1;
    s16 var_a2;
    s32 i;
    u8 var_s3;

    *arg1 = character_change_array[cc_player_index].unk270[2];
    *arg2 = character_change_array[cc_player_index].unk270[3];
    *arg3 = character_change_array[cc_player_index].unk270[0];
    *arg4 = character_change_array[cc_player_index].unk270[1];
    var_s3 = 0;
    for (i = 0; i < arg0; i++) {
        var_s3 |= camProjectToScreen(D_global_asm_807F6D78[i].unk0, D_global_asm_807F6D78[i].unk4, D_global_asm_807F6D78[i].unk8, &sp7C, &sp78, 0, 1.0f, cc_player_index);
        var_a1 = sp7C;\
        var_a2 = sp78;
        if (var_a1 < character_change_array[cc_player_index].unk270[0]) {
            var_a1 = character_change_array[cc_player_index].unk270[0];
        }
        if (var_a2 < character_change_array[cc_player_index].unk270[1]) {
            var_a2 = character_change_array[cc_player_index].unk270[1];
        }
        if (character_change_array[cc_player_index].unk270[2] < var_a1) {
            var_a1 = character_change_array[cc_player_index].unk270[2];
        }
        if (character_change_array[cc_player_index].unk270[3] < var_a2) {
            var_a2 = character_change_array[cc_player_index].unk270[3];
        }
        if (var_a1 < *arg1) {
            *arg1 = var_a1;
        }
        if (var_a2 < *arg2) {
            *arg2 = var_a2;
        }
        if (*arg3 < var_a1) {
            *arg3 = var_a1;
        }
        if (*arg4 < var_a2) {
            *arg4 = var_a2;
        }
    }
    if ((*arg1 == *arg3) || (*arg2 == *arg4) || (var_s3)) {
        *arg1 = -1;
        *arg2 = -1;
        *arg3 = -1;
        *arg4 = -1;
    }
}

typedef struct Pointer20Struct_sub0 {
    u8 pad0[0x20];
} Pointer20Struct_sub0;

typedef struct Pointer20Struct_sub1 {
    u8 pad0[0x10];
} Pointer20Struct_sub1;

typedef struct Pointer20Struct_sub {
    Pointer20Struct_sub0 unk0;
    s16 unk20;
} Pointer20Struct_sub;

typedef struct Pointer20Struct {
    void *unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    u8 padC[0xE - 0xC];
    s16 unkE;
    s16 unk10;
    s16 unk12;
    Pointer20Struct_sub0 unk14;
    s8 unk34;
    u8 pad35;
    Pointer20Struct_sub0 unk36;
    s8 unk56;
    u8 pad57;
    Pointer20Struct_sub1 unk58;
    s8 unk68;
    u8 pad69[0x6C - 0x69];
} Pointer20Struct;

typedef struct Pointer20Struct_sub2 {
    s16 unk0;
    s16 unk2;
} Pointer20Struct_sub2;

typedef struct Pointer20File {
    s16 count;
    s16 data[];
} Pointer20File;

void mapNodeAssetParse(Pointer20File *);

void mapLoadNodeAsset(s32 fileIndex) {
    void *file = getPointerTableFile(TABLE_20_UNKNOWN, fileIndex, 1, 1);
    mapNodeAssetParse(file);
    if (file) {
        assetFreeBuffer(file, 0xBED, 0x22);
    }
}


void mapFaceBuildTriangleFan(s32);
// extern Pointer20Struct *D_807F70B8[];

void mapNodeAssetParse(Pointer20File *arg0) {
    s32 i;
    s16 *data;
    s16 count;
    s16 id;

    for (i = 0; i < 0x20; i++) {
        D_global_asm_807F70B8[i] = NULL;
    }
    if (arg0 == NULL) {
        return;
    }
    count = arg0->count;
    data = arg0->data;
    for (i = 0; i < count; i++) {
        id = *data++;
        D_global_asm_807F70B8[id] = malloc(sizeof(Struct807F70B8));
        D_global_asm_807F70B8[id]->unk10 = 0x7FFF;
        D_global_asm_807F70B8[id]->unk12 = -0x8000;
        D_global_asm_807F70B8[id]->unk8 = NULL;
        D_global_asm_807F70B8[id]->unk4 = *data++;
        D_global_asm_807F70B8[id]->unk0 = malloc(D_global_asm_807F70B8[id]->unk4 * sizeof(tuple_s));
        memcpy(D_global_asm_807F70B8[id]->unk0, data, D_global_asm_807F70B8[id]->unk4 * sizeof(tuple_s));
        data += (u32)(D_global_asm_807F70B8[id]->unk4 * sizeof(tuple_s)) >> 1;
        D_global_asm_807F70B8[id]->unkE = *data++;
        D_global_asm_807F70B8[id]->unk34 = *data++;
        memcpy(D_global_asm_807F70B8[id]->unk14, data, sizeof(D_global_asm_807F70B8[id]->unk14));
        data += 0x10;
        D_global_asm_807F70B8[id]->unk56 = *data++;
        memcpy(D_global_asm_807F70B8[id]->unk36, data, sizeof(D_global_asm_807F70B8[id]->unk36));
        data += 0x10;
        D_global_asm_807F70B8[id]->unk68 = *data++;
        memcpy(D_global_asm_807F70B8[id]->unk58, data, sizeof(D_global_asm_807F70B8[id]->unk58));
        data += 8;
        mapFaceBuildTriangleFan(id);
    }
}


s16 mapPortalCollectTargets(s8 arg0, u8 *arg1, s16 arg2) {
    s16 i;
    s16 count;
    Struct807F6C1C *temp;

    count = 0;
    if (arg0 == -1) {
        return 0;
    }
    for (i = 0; i < D_global_asm_807F6C20 && count < arg2;) {
        if (arg0 == D_global_asm_807F6C1C[i].unk2) {
            arg1[count] = D_global_asm_807F6C1C[i].unk4;
            count++;
        }
        i++;
    }
    return count;
}

void mapSearchTableReset(void) {
    s32 i;
    for (i = 0; i < 10; i++) {
        D_global_asm_807F7290[i].unk10 = 0;
    }
}

void mapSearchTableAddProbe(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s32 found;
    s32 i;

    found = FALSE;
    i = 0;
    while (i < 10 && !found) {
        if (D_global_asm_807F7290[i].unk10 != 0) {
            i++;
        } else {
            found = TRUE;
        }
    }
    if (found) {
        D_global_asm_807F7290[i].unk10 = 1;
        D_global_asm_807F7290[i].unkC = object_timer;
        D_global_asm_807F7290[i].unk0 = arg0;
        D_global_asm_807F7290[i].unk4 = arg1;
        D_global_asm_807F7290[i].unk6 = arg2;
        D_global_asm_807F7290[i].unk8 = arg3;
    }
}

void mapSearchTableUpdateVisibility(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if ((D_global_asm_807F7290[i].unk10 != 0) && (object_timer == D_global_asm_807F7290[i].unkC)) {
            if (zbufferDepthToDistance(zbufferReadDepth(D_global_asm_807F7290[i].unk4, D_global_asm_807F7290[i].unk6)) <= (f32)D_global_asm_807F7290[i].unk8) {
                D_global_asm_807F7290[i].unk11 = 1;
            } else {
                D_global_asm_807F7290[i].unk11 = 0;
            }
        }
        if ((object_timer - D_global_asm_807F7290[i].unkC) >= 3U) {
            D_global_asm_807F7290[i].unk10 = 0;
        }
    }
}

u8 mapSearchTableGetValue(s32 arg0) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (arg0 == D_global_asm_807F7290[i].unk0) {
            return D_global_asm_807F7290[i].unk11;
        }
    }
    return 0;
}

void mapSetClipBounds(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_global_asm_807F7358 = arg0;
    D_global_asm_807F735A = arg1;
    D_global_asm_807F735C = arg2;
    D_global_asm_807F735E = arg3;
}

s32 mapPointOutsideClipBounds(f32 arg0, f32 arg1, f32 arg2, u8 arg3, u8 arg4) {
    f32 sp44;
    f32 sp40;
    s16 sp3E;
    s16 sp3C;
    f32 d;
    f32 temp_f2_2;
    s16 var_a0;
    s16 var_a1;
    s16 var_a2;
    s16 var_v1;

    camProjectToScreen(arg0, arg1, arg2, &sp44, &sp40, 0, 1.0f, cc_player_index);
    sp3E = sp44;
    sp3C = sp40;
    d = sqrtf(
        SQ(arg0 - character_change_array[cc_player_index].unk21C) +
        SQ(arg1 - character_change_array[cc_player_index].unk220) +
        SQ(arg2 - character_change_array[cc_player_index].unk224)
    );
    if (d < 90.0f) {
        return 0;
    }
    if (d >= 180.0f) {
        var_v1 = 0x14;
        var_a0 = 0x14;
        var_a1 = 0;
        var_a2 = 0x32;
    } else {
        temp_f2_2 = (d - 60.0f) / 120.0f;
        if (temp_f2_2 > 0.0) {
            var_v1 = (-60.0f * temp_f2_2) + 80.0f;
            var_a0 = (-60.0f * temp_f2_2) + 80.0f;
            var_a1 = (-130.0f * temp_f2_2) + 130.0f;
            var_a2 = (-80.0f * temp_f2_2) + 130.0f;
        } else {
            var_v1 = 0x50;
            var_a0 = 0x50;
            var_a1 = 0x82;
            var_a2 = 0x82;
        }
    }
    if ((sp3E < ((D_global_asm_807F7358 - var_v1) - arg3)) || ((D_global_asm_807F735C + var_a0 + arg3) < sp3E) || (sp3C < ((D_global_asm_807F735A - var_a1) - arg4)) || ((((D_global_asm_807F735E + var_a2 + arg4) < sp3C)))) {
        return 1;
    } else {
        return 0;
    }
}
