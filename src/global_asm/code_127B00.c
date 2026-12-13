#include "common.h"

typedef struct PathPoint {
    s16 unk0;
    s16 x;
    s16 y;
    s16 z;
    u8 speed;
    u8 pad9;
} PathPoint;

typedef struct PathItemSub {
    s16 count;
    s16 unk2;
    s16 data;
} PathItemSub;

typedef struct PathItem {
    s16 id;
    PathItemSub sub;
} PathItem;

typedef struct PathUnk {
    PathPoint *unk0;
    s16 unk4;
} PathUnk;

typedef struct PathFile {
    s16 count;
    s16 data[];
} PathFile;

typedef struct {
    Actor *unk0;
    PathUnk unk4;
    f32 unkC;
    s32 unk10;
    s8 unk14;
    s8 unk15;
    u8 unk16;
    s8 unk17;
    s32 unk18;
    s32 unk1C;
    s8  unk20;
    s8  unk21;
} GlobalASMStruct00;

void pathTableLoad(PathFile *);

void pathFreeAsset(Maps map) {
    void *paths;

    paths = getPointerTableFile(TABLE_15_PATHS, map, 1, 1);
    pathTableLoad(paths);
    assetFreeBuffer(paths, 0x47, 0x27);
}

extern PathUnk *D_global_asm_807FDB90[];
extern GlobalASMStruct00* D_global_asm_807FDBF8[];

void pathTableLoad(PathFile *arg0) {
    s16 *var_s2;
    s16 k;
    s16 i, j;
    s16 count;
    s16 *var_s1;
    PathPoint *arg0_dupe;

    for (i = 0; i < 0x1A; i++) {
        D_global_asm_807FDB90[i] = 0;
    }
    count = arg0->count;
    var_s2 = (s16 *)&arg0->data;
    for (i = 0; i < count; i++) {
        k = *var_s2++;
        D_global_asm_807FDB90[k] = malloc(sizeof(PathUnk));
        D_global_asm_807FDB90[k]->unk4 = *var_s2++;
        var_s2++;
        D_global_asm_807FDB90[k]->unk0 = malloc((D_global_asm_807FDB90[k]->unk4 + 1) * sizeof(PathPoint));
        arg0_dupe = (PathPoint *)var_s2;
        for (j = 0; j < D_global_asm_807FDB90[k]->unk4; j++) {
            D_global_asm_807FDB90[k]->unk0[j] = *(PathPoint *)arg0_dupe++;
        }
        var_s2 = (s16 *)arg0_dupe;
    }
    for (i = 0; i < 0x20; i++) {
        D_global_asm_807FDBF8[i] = 0;
    }
}

// Used in pathExists as well as pathEntryCount.

s32 pathExists(u8 arg0) {
    if (D_global_asm_807FDB90[arg0]) {
        return TRUE;
    }
    return FALSE;
}

#if !defined(NONMATCHING) || defined(NMOFF_pathPlaybackStart)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_127B00/pathPlaybackStart.s")
#else
// C: imported/global_asm/pathPlaybackStart.c (tools/import_fn.py)
#endif

void pathPlaybackSetSpeed(s32 arg0, u8 arg1) {
    if (arg0 != -1 && D_global_asm_807FDBF8[arg0]) {
        D_global_asm_807FDBF8[arg0]->unk20 = arg1;
    }
}

void pathPlaybackSetLooping(s32 arg0, u8 arg1) {
    if (arg0 != -1 && D_global_asm_807FDBF8[arg0]) {
        D_global_asm_807FDBF8[arg0]->unk16 = arg1;
    }
}

void pathPlaybackSetLoopMode(s32 arg0, u8 arg1) {
    if (arg0 != -1 && D_global_asm_807FDBF8[arg0]) {
        D_global_asm_807FDBF8[arg0]->unk15 = arg1;
    }
}

void pathPlaybackSetLoopLimit(s32 arg0, s32 arg1) {
    if (arg0 != -1 && D_global_asm_807FDBF8[arg0]) {
        D_global_asm_807FDBF8[arg0]->unk18 = arg1;
    }
}

void pathPlaybackSetActive(s32 arg0, u8 arg1) {
    if (arg0 != -1 && D_global_asm_807FDBF8[arg0]) {
        D_global_asm_807FDBF8[arg0]->unk21 = arg1;
    }
}

void pathPlaybackSetDirection(s32 arg0, u8 arg1) {
    if (arg0 != -1 && D_global_asm_807FDBF8[arg0]) {
        D_global_asm_807FDBF8[arg0]->unk14 = arg1;
    }
}

void pathPlaybackStopForActor(Actor *arg0) {
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if (D_global_asm_807FDBF8[i] != NULL) {
            if (arg0 == D_global_asm_807FDBF8[i]->unk0) {
                pathPlaybackFree(i);
            }
        }
    }
}

void pathPlaybackFree(s32 arg0) {
    if (arg0 == -1 || D_global_asm_807FDBF8[arg0]) {
        free(D_global_asm_807FDBF8[arg0]);
        D_global_asm_807FDBF8[arg0] = NULL;
    }
}

// rodata
#if !defined(NONMATCHING) || defined(NMOFF_pathPlaybackAdvance)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_127B00/pathPlaybackAdvance.s")
#else
// C: imported/global_asm/pathPlaybackAdvance.c (tools/import_fn.py)
#endif

f32 splineEvalCubic(f64, f32, f32, f32, f32);
void pathPlaybackGetPosition(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    u8 temp[4];
    GlobalASMStruct00 *temp_a0;
    PathUnk *sub;

    if ((arg0 != -1) && (D_global_asm_807FDBF8[arg0] != NULL)) {
        splineSetBasisTension(0.5f);
        temp_a0 = D_global_asm_807FDBF8[arg0];
        sub = &temp_a0->unk4;
        if (temp_a0->unk16 == 0) {
            temp[0] = ((temp_a0->unk10 - 1) < 0) ? 0 : temp_a0->unk10 - 1;
            temp[2] = ((temp_a0->unk10 + 1) >= sub->unk4) ? sub->unk4 - 1 : temp_a0->unk10 + 1;
            temp[3] = ((temp_a0->unk10 + 2) >= sub->unk4) ? sub->unk4 - 1 : temp_a0->unk10 + 2;
        } else {
            temp[0] = ((temp_a0->unk10 - 1) < 0) ? sub->unk4 - 1 : temp_a0->unk10 - 1;
            temp[2] = ((temp_a0->unk10 + 1) >= sub->unk4) ? (temp_a0->unk10 + 1) % sub->unk4 : temp_a0->unk10 + 1;
            temp[3] = ((temp_a0->unk10 + 2) >= sub->unk4) ? (temp_a0->unk10 + 2) % sub->unk4 : temp_a0->unk10 + 2;
        }
        temp[1] = (u8) temp_a0->unk10;
        *arg1 = splineEvalCubic((f64) temp_a0->unkC, sub->unk0[temp[0]].x, sub->unk0[temp[1]].x, sub->unk0[temp[2]].x, sub->unk0[temp[3]].x);
        *arg2 = splineEvalCubic((f64) temp_a0->unkC, sub->unk0[temp[0]].y, sub->unk0[temp[1]].y, sub->unk0[temp[2]].y, sub->unk0[temp[3]].y);
        *arg3 = splineEvalCubic((f64) temp_a0->unkC, sub->unk0[temp[0]].z, sub->unk0[temp[1]].z, sub->unk0[temp[2]].z, sub->unk0[temp[3]].z);
    }
}

u8 pathPlaybackIsActive(s32 arg0) {
    if (arg0 == -1 || !D_global_asm_807FDBF8[arg0]) {
        return 0;
    }
    return D_global_asm_807FDBF8[arg0]->unk21;
}

void pathSplineSample(s32 arg0, s32 arg1, f32 arg2, f32 *arg3, f32 *arg4, f32 *arg5) {
    u8 temp[4];
    PathUnk *path;

    splineSetBasisTension(0.5f);
    path = D_global_asm_807FDB90[arg0];
    if (arg1 >= path->unk4) {
        arg1 = path->unk4 - 1;
    }
    temp[0] = ((arg1 - 1) < 0) ? 0 : arg1 - 1;
    temp[1] = arg1;
    temp[2] = ((arg1 + 1) >= path->unk4) ? path->unk4 - 1 : arg1 + 1;
    temp[3] = ((arg1 + 2) >= path->unk4) ? path->unk4 - 1 : arg1 + 2;
    *arg3 = splineEvalCubic(arg2, path->unk0[temp[0]].x, path->unk0[temp[1]].x, path->unk0[temp[2]].x, path->unk0[temp[3]].x);
    *arg4 = splineEvalCubic(arg2, path->unk0[temp[0]].y, path->unk0[temp[1]].y, path->unk0[temp[2]].y, path->unk0[temp[3]].y);
    *arg5 = splineEvalCubic(arg2, path->unk0[temp[0]].z, path->unk0[temp[1]].z, path->unk0[temp[2]].z, path->unk0[temp[3]].z);
}

f32 pathSplineDistance(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, f32 arg5);

void pathFindClosestPoint(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 *arg4, f32 *arg5) {
    f64 new_var;
    PathUnk **temp_s1;
    s32 sp68;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f24;
    f32 var_f26;
    f64 temp_f20;
    s32 temp_s1_2;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s0_2;

    var_f26 = 999999.0f;
    var_f24 = 0.0f;
    splineSetBasisTension(0.5f);
    for (var_s0 = 0; var_s0 < D_global_asm_807FDB90[arg0]->unk4; var_s0++) {
        temp_f0 = pathSplineDistance(arg0, arg1, arg2, arg3, var_s0, 0.0f);
        if (temp_f0 < var_f26) {
            sp68 = var_s0;
            *arg4 = var_s0;
            *arg5 = 0.0f;
            var_f26 = temp_f0;
        }
    }

    var_s0_2 = MAX(0, sp68 - 1);
    while (var_s0_2 <= (sp68 + 1)) {
        temp_f0_2 = pathSplineDistance(arg0, arg1, arg2, arg3, var_s0_2, var_f24);
        if (temp_f0_2 < var_f26) {
            *arg4 = var_s0_2;
            *arg5 = var_f24;
            var_f26 = temp_f0_2;
        }
        var_f24 += 0.005;
        if (var_f24 >= 1.0) {
            var_s0_2++;
            var_f24 -= 1.0;
        }
    }
}

void pathRefineClosestPoint(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 *arg4, f32 *arg5) {
    f32 test;
    f32 var_f22;
    f32 highest;
    s32 var_s0;
    s32 i;

    highest = 999999.0f;
    var_s0 = *arg4;
    var_f22 = *arg5 - 0.5;
    i = 0x14;
    if (var_f22 < 0.0) {
        if (var_s0 > 0) {
            var_s0--;
            var_f22 += 1.0f;
        } else {
            var_f22 = 0.0f;
        }
    }
    while (i--) {
        test = pathSplineDistance(arg0, arg1, arg2, arg3, var_s0, var_f22);
        if (test < highest) {
            *arg4 = var_s0;
            *arg5 = var_f22;
            highest = test;
        }
        var_f22 += 0.05;
        if (var_f22 >= 1.0f && var_s0 < D_global_asm_807FDB90[arg0]->unk4) {
            var_s0++;
            var_f22 -= 1.0f;
        } else if (var_f22 >= 1.0f) {
            var_f22 = 1.0f;
        }
    }
}

f32 pathSplineDistance(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, f32 arg5) {
    u8 temp[4];
    PathUnk *path;
    f32 x;
    f32 y;
    f32 z;

    path = D_global_asm_807FDB90[arg0];
    if (arg4 >= path->unk4) {
        arg4 = path->unk4 - 1;
    }
    temp[0] = MAX(0, arg4 - 1);
    temp[1] = arg4;
    temp[2] = ((arg4 + 1) >= path->unk4) ? (path->unk4 - 1) : (arg4 + 1);
    temp[3] = ((arg4 + 2) >= path->unk4) ? (path->unk4 - 1) : (arg4 + 2);
    x = splineEvalCubic(arg5, path->unk0[temp[0]].x, path->unk0[temp[1]].x, path->unk0[temp[2]].x, path->unk0[temp[3]].x);
    y = splineEvalCubic(arg5, path->unk0[temp[0]].unk0, path->unk0[temp[1]].unk0, path->unk0[temp[2]].unk0, path->unk0[temp[3]].unk0);
    z = splineEvalCubic(arg5, path->unk0[temp[0]].z, path->unk0[temp[1]].z, path->unk0[temp[2]].z, path->unk0[temp[3]].z);
    return sqrtf((SQ(arg1 - x) + SQ(arg2 - y)) + SQ(arg3 - z));
}

s16 pathEntryCount(s32 arg0) {
    return D_global_asm_807FDB90[arg0]->unk4;
}
