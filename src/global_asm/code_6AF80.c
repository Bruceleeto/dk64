#include "common.h"
#ifdef TARGET_PC
#include "port/port.h"
void assetRefBstSortFlatItems(void *arr, s32 low, s32 high);
void func_dk64_boot_800024E0(u8 **arg0, s32 *arg1, void *arg2);
#endif

extern void *D_global_asm_80748E14; // TODO: Datatype
extern u8 D_global_asm_80748E18[];

extern f64 D_global_asm_80758F08;

extern u8 D_global_asm_807F951D;
extern f32 D_global_asm_807F9468;
extern u8 D_global_asm_807F946C;
extern u8 D_global_asm_807F946E;
extern f32 D_global_asm_807F9488;
extern f32 D_global_asm_807F948C;
extern s16 D_global_asm_807F9490[];
extern s16 D_global_asm_807F9498[];
extern s16 D_global_asm_807F94A2;
extern s16 D_global_asm_807F94A4;
extern u8 D_global_asm_807F94AA;
extern u8 D_global_asm_807F94AE;
extern u8 D_global_asm_807F94AF;
extern u8 D_global_asm_807F94B0;
extern u8 D_global_asm_807F94B1;
extern u8 D_global_asm_807F94B3;
extern u8 D_global_asm_807F94B4;
extern u8 D_global_asm_807F94B5;
extern u8 D_global_asm_807F94B7;
extern u8 D_global_asm_807F94BC;
extern u8 D_global_asm_807F9484;
extern u8 D_global_asm_807F9510;
extern s32 *D_global_asm_807F95A8[];
extern s32 D_global_asm_807F9678;
extern u8 D_global_asm_807F967C;
extern u8 D_global_asm_807F967D;

extern s32 *D_global_asm_807FB1A0[];

void collisionSetQueryMode(u8 arg0) {
    D_global_asm_807F94B4 = arg0;
}

void collisionQueryActorFloor(Actor *actor, void *arg1, void *arg2, void *arg3, void *arg4, u8 arg5) {
    f32 x, y, z;

    D_global_asm_807F94BC = 0;
    D_global_asm_807F94B3 = 0;
    if (actor->unkCC && !actor->locked_to_pad && actor->object_properties_bitfield & 0x10) {
        getBonePosition(actor, actor->unkCC, &x, &y, &z);
    } else {
        x = actor->x_position;
        y = actor->unk8C;
        z = actor->z_position;
    }
    collisionFindFloorAtPoint(actor, x, y, z, arg1, arg2, arg3, arg4, arg5);
}

u8 collisionCheckActorFloor(Actor *arg0, f32 x, f32 y, f32 z, f32 *arg4) {
    u8 sp3F;
    u8 sp3E;
    s32 sp38;
    s32 sp34;
    u8 tmp;

    if (arg0->unk58 == ACTOR_CAMERA) {
        D_global_asm_807F94B3 = 1;
    } else {
        D_global_asm_807F94B3 = 0;
    }
    D_global_asm_807F94BC = 1;
    tmp = collisionFindFloorAtPoint(NULL, x, y, z, &sp3F, &sp38, &sp3E, &sp34, 0);
    *arg4 = D_global_asm_807F948C;
    return tmp;
}

void collisionClearFlags(void) {
    D_global_asm_807F94AE = 0;
    D_global_asm_807F94AF = 0;
    D_global_asm_807F94B0 = 0;
    D_global_asm_807F94B7 = 0;
}

u8 collisionGetFloorSource(void) {
    return D_global_asm_807F951D;
}

// Jumptable
#if !defined(NONMATCHING) || defined(NMOFF_collisionFindFloorAtPoint)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/collisionFindFloorAtPoint.s")
#else
// C: imported/global_asm/collisionFindFloorAtPoint.c (tools/import_fn.py)
#endif

u8 collisionGetHitStatus(void) {
    return D_global_asm_807F946E;
}

u8 collisionGetHazardFloorContact(void) {
    return D_global_asm_807F94AE;
}

u8 collisionGetHazardFloorKind(void) {
    return D_global_asm_807F94AF;
}

u8 collisionIsBelowHazardSurface(void) {
    return D_global_asm_807F94B0;
}

u8 collisionGetVoidFloorContact(void) {
    return D_global_asm_807F94B7;
}

void collisionGetFloorTilt(s16 *arg0, s16 *arg1) {
    *arg0 = D_global_asm_807F94A2;
    *arg1 = D_global_asm_807F94A4;
}

u8 collisionGetFloorTriSurface(void) {
    return D_global_asm_807F94B1;
}

u8 collisionIsFloorGrabbable(void) {
    return D_global_asm_807F94AA;
}

extern f64 D_global_asm_80758EE8;
extern f32 D_global_asm_80758EF0;
extern f64 D_global_asm_80758EF8;
extern f32 D_global_asm_80758F00;
extern s16 D_global_asm_807F9498[];
extern u8 D_global_asm_807F949E[];
extern s16 D_global_asm_807F94A6;
extern s16 D_global_asm_807F94A8;

void collisionStoreSurfaceNormalAngles(s32 arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4, u8 arg5, u8 arg6) {
    s16 var_v0;
    u8 *new_var;
    f32 temp_f0_2;
    f32 var_f14;

    if (arg4 == 0xFF) {
        arg4 = 0;
    }
    if (arg4 == 0xFE) {
        arg4 = 0;
    }
    new_var = &arg5;
    D_global_asm_807F949E[arg6] = arg4;
    if (arg3 > 0.0f) {
        var_f14 = arg3;
    } else {
        var_f14 = -arg3;
    }
    if (var_f14 < D_global_asm_80758EE8) {
        var_v0 = 0x400;
    } else {
        var_v0 = (mathAtan2(ABS(arg1), var_f14) / D_global_asm_80758EF0) * 2048.0f;
    }
    if ((arg1 >= 0.0) && (arg3 >= 0.0)) {
        var_v0 -= 0x800;
    } else if ((arg1 >= 0.0) && (arg3 < 0.0)) {
        var_v0 = -var_v0;
    } else if ((arg1 < 0.0) && (arg3 >= 0.0)) {
        var_v0 = 0x800 - var_v0;
    }
    if (*new_var != 0) {
        D_global_asm_807F9490[arg6] = var_v0 & 0xFFF;
    }
    D_global_asm_807F94A6 = var_v0 & 0xFFF;
    temp_f0_2 = sqrtf((arg1 * arg1) + (arg3 * arg3));
    if (temp_f0_2 < D_global_asm_80758EF8) {
        var_v0 = 0x400;
    } else {
        var_v0 = (mathAtan2(ABS(arg2), temp_f0_2) / D_global_asm_80758F00) * 2048.0f;
    }
    if (*new_var != 0) {
        D_global_asm_807F9498[arg6] = var_v0;
    }
    D_global_asm_807F94A8 = var_v0;
}

extern f32 D_global_asm_80752F7C[];
extern f32 D_global_asm_80752F98[];
extern f32 D_global_asm_80752FB4[];
extern f32 D_global_asm_80752FD0[];
extern f32 D_global_asm_80752FEC[];
extern f32 D_global_asm_80753008[];
extern f32 D_global_asm_807F9460;
extern s8 D_global_asm_807F9464;

void collisionCheckSlopeAngle(f32 arg0, f32 arg1, u8 arg2, Actor *arg3, u8 arg4) {
    f32 *var_v0;
    f32 *var_v1;
    f32 var_f0;
    f32 var_f12;
    f32 var_f16;
    f32 var_f2;
    s32 temp2;

    if (arg0 < arg1) {
        if (arg3 != NULL && arg3->interactable & 1) {
            switch (character_change_array[cc_player_index].unk2C0) {
                default:
                    // TODO: Any way to match this without having the statements on the same line?
                    var_v0 = (f32 *)&D_global_asm_80752F98;var_v1 = (f32 *)&D_global_asm_80752F7C;
                    break;
                case 2:
                    var_v0 = (f32 *)&D_global_asm_80753008;
                    var_v1 = (f32 *)&D_global_asm_80752FEC;
                    break;
                case 0:
                    var_v0 = (f32 *)&D_global_asm_80752FD0;
                    var_v1 = (f32 *)&D_global_asm_80752FB4;
                    break;
            }
            var_f0 = var_v0[D_global_asm_807FD584];
            var_f2 = var_v1[D_global_asm_807FD584];
        } else {
            var_f0 = 10.0f;
            var_f2 = 20.0f;
        }
        if (arg4 != 0) {
            var_f0 /= 2;
        }
        if (arg2 == 1) {
            var_f16 = var_f0 * 6.0f;
        } else {
            var_f16 = var_f0;
        }
        if (var_f16 < arg1 - arg0) {
            s32 temp = 1;
            var_f12 = arg2 == 1 ? var_f2 * 6.0f : var_f2;
            if (arg1 - arg0 < var_f12) {
                D_global_asm_807F9464 = temp;
                D_global_asm_807F9460 = arg1 - var_f12;
                if (arg2) {
                    D_global_asm_807F9460 /= 6.0f;
                }
            }
        }
    }
}

s32 collisionGetFloorTriangleNormal(f32 arg0, f32 arg1, u8 arg2, u8 arg3) {
    f32 phi_f0;
    s32 phi_v1;

    phi_v1 = 0;
    if (arg3 == 0xFF && arg0 < arg1) {
        phi_f0 = arg2 == 1 ? D_global_asm_80758F08 : 25;
        if ((arg1 - arg0) < phi_f0) {
            D_global_asm_807F946C = 1;
            D_global_asm_807F9468 = arg1 - phi_f0;
            phi_v1 = 1;
            if (arg2) {
                D_global_asm_807F9468 /= 6.0f;
            }
            D_global_asm_807F9468 += 6.0;
        }
    }
    return phi_v1;
}

s32 collisionPickCloserFloor(f32 arg0, f32 arg1, f32 arg2, u8 arg3) {
    f32 phi_f0;
    s32 phi_v0;
    s32 phi_v1;
    f32 phi_f2;

    phi_f0 = arg3 == 1 ? 60.0 : 10.0;

    if (arg0 <= arg2)
        phi_v0 = TRUE;
    else if ((arg0 - arg2) < phi_f0)
        phi_v0 = TRUE;
    else
        phi_v0 = FALSE;

    if (arg1 <= arg2)
        phi_v1 = TRUE;
    else if ((arg1 - arg2) < phi_f0)
        phi_v1 = TRUE;
    else
        phi_v1 = FALSE;

    if (!(phi_v0 || phi_v1)) {
        return FALSE;
    }
    if (!phi_v1) {
        return FALSE;
    }
    if (!phi_v0) {
        return TRUE;
    }

    if (arg2 < arg0) {
        phi_f0 = arg0 - arg2;
    } else {
        phi_f0 = arg2 - arg0;
    }
    if (arg2 < arg1) {
        phi_f2 = arg1 - arg2;
    } else {
        phi_f2 = arg2 - arg1;
    }

    if (phi_f0 < phi_f2) {
        return FALSE;
    }
    return TRUE;
}

// TODO: What does this return? Fake match?
s32 collisionCheckGroundAtPoint(f32 arg0, f32 arg1, f32 *arg2) {
    D_global_asm_807F9484 = 0;
    D_global_asm_807F9510 = 0;
    collisionTestSubmeshBoundary(arg0, arg1, arg2, 0);
    D_global_asm_807F94A4 = D_global_asm_807F9498[0];
    D_global_asm_807F94A2 = D_global_asm_807F9490[0];
}

u8 collisionGetWaterSurface(f32 *arg0) {
    *arg0 = D_global_asm_807F9488;
    return D_global_asm_807F9484;
}

u8 collisionGetFloorLightLevel(void) {
    return D_global_asm_807F94B5;
}

extern s8 D_global_asm_807F94B6;

u8 collisionTestSubmeshBoundary(f32 arg0, f32 arg1, f32 *arg2, s32 arg3) {
    u8 sp3F;
    f32 sp38;
    f32 sp34;
    s32 var_v1;
    u8 pad;
    u8 temp_v1;
    f32 temp;

    sp38 = *arg2;
    // TODO: These typecasts fix a regalloc, is there a better method?
#ifdef TARGET_PC
    sp3F = collisionTestStaticMeshFloor(arg0, arg1, &sp38, arg3); // 4th arg: a3 on MIPS
#else
    sp3F = (s8)(u8)(s8)collisionTestStaticMeshFloor(arg0, arg1, &sp38);
#endif
    sp34 = *arg2;
    temp_v1 = (collisionTestGridMeshHeight(arg0, arg1, &sp34, arg3) * 2) + sp3F;
    pad = 1;
    switch (temp_v1) {
        case 0:
            break;
        case 1:
            *arg2 = sp38;
            break;
        case 2:
            *arg2 = sp34;
            D_global_asm_807F94B6 = pad;
            break;
        case 3:
            temp = *arg2 + 4.0;
            if (collisionPickCloserFloor(sp38, sp34, temp, 0)) {
                *arg2 = sp34;
                D_global_asm_807F94B6 = pad;
            } else {
                *arg2 = sp38;
            }
            break;
    }
    if (temp_v1 != 0) {
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

#if !defined(NONMATCHING) || defined(NMOFF_collisionTestGridMeshHeight)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/collisionTestGridMeshHeight.s")
#else
// C: imported/global_asm/collisionTestGridMeshHeight.c (tools/import_fn.py)
#endif

// rodata
#if !defined(NONMATCHING) || defined(NMOFF_collisionTriangleHeightAtXZ)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/collisionTriangleHeightAtXZ.s")
#else
// C: imported/global_asm/collisionTriangleHeightAtXZ.c (tools/import_fn.py)
#endif

/*
extern f64 D_global_asm_80758F18;
extern f64 D_global_asm_80758F20;
extern f64 D_global_asm_80758F28;
extern f64 D_global_asm_80758F30;

f32 collisionTriangleHeightAtXZ(void *arg0, f32 arg1, f32 arg2) {
    f64 temp_f0;
    f64 temp_f12;
    f64 temp_f16;
    f64 temp_f18;
    f64 temp_f20;
    f64 temp_f22;
    f64 temp_f24;
    f64 temp_f2;
    f64 temp_f2_2;
    s16 temp_a1;
    s16 temp_a2;
    s16 temp_a3;
    s16 temp_t0;
    s16 temp_v0;
    s16 temp_v1;

    temp_a2 = arg0->unk8;
    temp_a1 = arg0->unk6;
    temp_v1 = arg0->unk2;
    temp_v0 = arg0->unk0;
    temp_a3 = arg0->unkC;
    temp_f18 = temp_a1 - temp_a2;
    temp_t0 = arg0->unkE;
    temp_f16 = temp_v0 - temp_v1;
    temp_f2_2 = temp_a3 - arg0->unk10;
    temp_f0 = temp_a3 - temp_t0;
    temp_f22 = temp_a1 - arg0->unkA;
    temp_f20 = temp_v0 - arg0->unk4;
    temp_f24 = (temp_f18 * temp_f2_2) - (temp_f0 * temp_f22);
    temp_f12 = (temp_f0 * temp_f20) - (temp_f16 * temp_f2_2);
    temp_f2 = (temp_f16 * temp_f22) - (temp_f18 * temp_f20);
    return (D_global_asm_80758F28 * (0.0 - (((arg1 * temp_f24) + (temp_f12 * D_global_asm_80758F18) + (temp_f2 * arg2) + -((temp_t0 * temp_f2) + ((temp_f24 * temp_v1) + (temp_f12 * temp_a2)))) / (temp_f12 * *0x80758F20)))) - D_global_asm_80758F30;
}
*/

#if !defined(NONMATCHING) || defined(NMOFF_collisionTestStaticMeshFloor)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/collisionTestStaticMeshFloor.s")
#else
// C: imported/global_asm/collisionTestStaticMeshFloor.c (tools/import_fn.py)
#endif

extern f64 D_global_asm_80758F68;

s32 collisionTestHardcodedFloorPlane(f32 *arg0, f32 arg1, f32 arg2, f32 *arg3) {
    f32 var_f12;
    f64 temp_f0;

    // TODO: Can we use any macros here? ABS? MIN? MAX?
    temp_f0 = arg2 * 6.0f;
    if (D_global_asm_80758F68 < temp_f0) {
        var_f12 = temp_f0 - D_global_asm_80758F68;
    } else {
        var_f12 = -(temp_f0 - D_global_asm_80758F68);
    }
    if (var_f12 < 40.0f) {
        D_global_asm_807F94AE = 1;
    }
    if (collisionPickCloserFloor(*arg0, 684.0f, arg1, 1) != 0) {
        *arg3 = 114.0f;
        return TRUE;
    }
    return FALSE;
}

typedef struct {
    f32 unk0;
    s16 unk4;
    u8 unk6;
    s8 unk7;
} Struct807F94C0;

extern s16 D_global_asm_807F94A8;
extern Struct807F94C0 D_global_asm_807F94C0[];

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s16 unk10;
    s16 unk12;
} Struct806685E0_arg0;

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
    s16 unk12;
    u8 unk14;
} Struct8066893C;

s32 collisionCheckTriangleWindingS16(Struct8066893C*);
void collisionStoreTriangleNormalAnglesS16(s32, Struct8066893C*, s32);

void collisionRecordTriangleS(Struct806685E0_arg0 *arg0, f32 arg1) {
    Struct807F94C0 *var_v0;

    if (D_global_asm_807F9510 != 0xA) {
        D_global_asm_807F94C0[D_global_asm_807F9510].unk0 = arg1 / 6.0f;
        if (collisionCheckTriangleWindingS16((Struct8066893C *)arg0) != 0) {
            var_v0 = &D_global_asm_807F94C0[D_global_asm_807F9510];
            var_v0->unk6 = 1;
        } else {
            var_v0 = &D_global_asm_807F94C0[D_global_asm_807F9510];
            var_v0->unk6 = 2;
        }
        if (arg0->unk12 & 1) {
            var_v0->unk6 = var_v0->unk6 | 4;
        }
        if (arg0->unk12 & 0x400) {
            var_v0->unk6 = var_v0->unk6 | 8;
        }
        collisionStoreTriangleNormalAnglesS16(0, (Struct8066893C *)arg0, 0);
        D_global_asm_807F94C0[D_global_asm_807F9510].unk4 = D_global_asm_807F94A8;
        D_global_asm_807F9510++;
    }
}

typedef struct {
    FloorTriangle *unk0;
    FloorTriangle *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct807F9514;

extern Struct807F9514 *D_global_asm_807F9514;
extern s32 D_global_asm_807F9518;
extern u8 D_global_asm_807F951C;

void collisionCellEnsureLoaded(s32 arg0) {
    s32 sp34;

    if (D_global_asm_807F9514[arg0].unk0 == NULL) {
        sp34 = D_global_asm_807F9514[arg0].unk10;
        if (sp34 != 0) {
            D_global_asm_807F9514[arg0].unk0 = malloc(sp34);
            D_global_asm_807F9514[arg0].unk4 = &D_global_asm_807F9514[arg0].unk0[sp34 / 24U];
            dmaReadAssetDecompress(D_global_asm_807F9514[arg0].unkC, (u8 *)D_global_asm_807F9514[arg0].unk0, &sp34, 0, 0, 0, 0);
#ifdef TARGET_PC
            portSwapCollisionTris(D_global_asm_807F9514[arg0].unk0, D_global_asm_807F9514[arg0].unk10); // streamed straight from ROM
#endif
        }
    }
    D_global_asm_807F9514[arg0].unk8 = object_timer;
}

void collisionCellPurgeExpired(void) {
    s32 i;

    if (D_global_asm_807F951C == 0) {
        for (i = 0; i < D_global_asm_807F9518; i++) {
            if (D_global_asm_807F9514[i].unk0 != 0) {
                if ((object_timer - D_global_asm_807F9514[i].unk8) >= 0x15U) {
                    collisionCellClearActorRefs(i);
                    free(D_global_asm_807F9514[i].unk0);
                    D_global_asm_807F9514[i].unk0 = NULL;
                    D_global_asm_807F9514[i].unk4 = NULL;
                }
            }
        }
    }
}

void collisionCellClearActorRefs(s32 arg0) {
    s32 i;
    FloorTriangle *f1 = D_global_asm_807F9514[arg0].unk0;
    FloorTriangle *f2 = D_global_asm_807F9514[arg0].unk4;

    for (i = 0; i < D_global_asm_807FBB34; i++) {
        Actor *actor = D_global_asm_807FB930[i].unk0;
        FloorTriangle *actorFloor = actor->unk150;
        if (!(actor->object_properties_bitfield & 0x2000)) {
            if (actorFloor >= f1 && f2 >= actorFloor) {
                actor->unk150 = NULL;
            }
        }
    }
}

s32 collisionCheckTriangleWindingS16(Struct8066893C *arg0) {
    f32 sp4[7];

    sp4[4] = arg0->unk4 - arg0->unk0;
    sp4[6] = arg0->unk10 - arg0->unkC;
    sp4[1] = arg0->unk2 - arg0->unk0;
    sp4[3] = arg0->unkE - arg0->unkC;
    sp4[0] = (sp4[6] * sp4[1]) - (sp4[4] * sp4[3]);
    if (sp4[0] <= 0.0) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void collisionStoreTriangleNormalAnglesS16(s32 arg0, Struct8066893C *arg1, s32 arg2) {
    f32 sp30[3][4];
    s32 new_var = (u8) arg2;

    sp30[2][1] = arg1->unk4 - arg1->unk0;
    sp30[2][2] = arg1->unkA - arg1->unk6;
    sp30[2][3] = arg1->unk10 - arg1->unkC;
    sp30[1][2] = arg1->unk2 - arg1->unk0;
    sp30[1][3] = arg1->unk8 - arg1->unk6;
    sp30[2][0] = arg1->unkE - arg1->unkC;
    sp30[0][3] = (sp30[2][2] * sp30[2][0]) - (sp30[2][3] * sp30[1][3]);
    sp30[1][0] = (sp30[2][3] * sp30[1][2]) - (sp30[2][1] * sp30[2][0]);
    sp30[1][1] = (sp30[2][1] * sp30[1][3]) - (sp30[2][2] * sp30[1][2]);
    collisionStoreSurfaceNormalAngles(arg0, sp30[0][3], sp30[1][0], sp30[1][1], arg1->unk14, new_var, 0);
}

// TODO: Any more cleanup possible?
s32 collisionCheckTriangleXZBoundsS16(Struct8066893C *arg0, s32 arg1, s32 arg2) {
    s32 temp_a3;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a1;

    temp_v0 = arg0->unk0;
    temp_v1 = arg0->unk2;
    temp_a3 = arg0->unk4;
    var_a1 = MIN(temp_v0, temp_v1);
    if (var_a1 >= temp_a3) {
        var_a1 = temp_a3;
    }
    if (arg1 < var_a1) {
        return FALSE;
    }
    var_a1 = MAX(temp_v0, temp_v1);
    if (temp_a3 >= var_a1) {
        var_a1 = temp_a3;
    }
    if (var_a1 < arg1) {
        return FALSE;
    }
    temp_v0 = arg0->unkC;
    temp_v1 = arg0->unkE;
    temp_a3 = arg0->unk10;
    var_a1 = MIN(temp_v0, temp_v1);
    if (var_a1 >= temp_a3) {
        var_a1 = temp_a3;
    }
    if (arg2 < var_a1) {
        return FALSE;
    }
    var_a1 = MAX(temp_v0, temp_v1);
    if (temp_a3 >= var_a1) {
        var_a1 = temp_a3;
    }
    if (var_a1 < arg2) {
        return FALSE;
    }
    return TRUE;
}

// TODO: Progress made
#if !defined(NONMATCHING) || defined(NMOFF_collisionPointInTriangleXZS16)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/collisionPointInTriangleXZS16.s")
#else
// C: imported/global_asm/collisionPointInTriangleXZS16.c (tools/import_fn.py)
#endif

/*
u8 collisionPointInTriangleXZS16(Struct8066893C *arg0, f32 arg1, f32 arg2) {
    f64 temp_f22;
    f64 temp_f24;
    f64 var_f0;
    f64 var_f12;
    f64 var_f14;
    f64 var_f16;
    f64 var_f18;
    f64 var_f20;
    f64 var_f2;
    s32 var_a0;
    s32 i;
    s32 var_t3;
    s32 var_v1;

    var_v1 = FALSE;
    temp_f22 = (arg0->unk0 + ((arg0->unk4 + arg0->unk2) * 0.5)) * 0.5;
    temp_f24 = (arg0->unkC + ((arg0->unk10 + arg0->unkE) * 0.5)) * 0.5;
    for (i = 0; i < 3; i++) {
        switch (i) {
            default:
                var_f0 = (arg1 - var_f16) * var_f14;
                var_f2 = (arg2 - var_f18) * var_f12;
                var_f20 = ((temp_f22 - var_f16) * var_f14) - ((temp_f24 - var_f18) * var_f12);
                break;
            case 0:
                var_f18 = arg0->unkC;
                var_f16 = arg0->unk0;
                var_f14 = arg0->unkE - arg0->unkC;
                var_f12 = arg0->unk2 - arg0->unk0;
                var_f0 = (arg1 - arg0->unk0) * var_f14;
                var_f2 = (arg2 - var_f18) * var_f12;
                var_f20 = ((temp_f22 - arg0->unk0) * var_f14) - ((temp_f24 - var_f18) * var_f12);
                break;
            case 1:
                var_f18 = arg0->unkC;
                var_f16 = arg0->unk0;
                var_f14 = arg0->unk10 - arg0->unkC;
                var_f12 = arg0->unk4 - arg0->unk0;
                var_f0 = (arg1 - arg0->unk0) * var_f14;
                var_f2 = (arg2 - var_f18) * var_f12;
                var_f20 = ((temp_f22 - arg0->unk0) * var_f14) - ((temp_f24 - var_f18) * var_f12);
                break;
            case 2:
                var_f16 = arg0->unk2;
                var_f18 = arg0->unkE;
                var_f12 = arg0->unk4 - arg0->unk2;
                var_f14 = arg0->unk10 - arg0->unkE;
                var_f0 = (arg1 - var_f16) * var_f14;
                var_f2 = (arg2 - var_f18) * var_f12;
                var_f20 = ((temp_f22 - var_f16) * var_f14) - ((temp_f24 - var_f18) * var_f12);
                break;
        }
        if (var_f2 <= var_f0) {
            var_t3 = 1;
        } else {
            var_t3 = -1;
        }
        if (var_f20 >= 0.0) {
            var_a0 = 1;
        } else {
            var_a0 = -1;
        }
        if (var_a0 != var_t3) {
            var_v1 = TRUE;
        }
    }
    return (var_v1 == 0);
}
*/

#if !defined(NONMATCHING) || defined(NMOFF_collisionTestDynamicActorFloor)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/collisionTestDynamicActorFloor.s")
#else
// C: imported/global_asm/collisionTestDynamicActorFloor.c (tools/import_fn.py)
#endif

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 unk24;
} Struct80669830;

void collisionStoreTriangleNormalAnglesF32(s32 arg0, Struct80669830 *arg1, u8 arg2);

void collisionRecordTriangleF(s32 arg0, f32 arg1) {
    if (D_global_asm_807F9510 != 0xA) {
        D_global_asm_807F94C0[D_global_asm_807F9510].unk0 = arg1;
        if (collisionCheckTriangleWindingF32((f32 (*)[4])arg0) != 0) {
            D_global_asm_807F94C0[D_global_asm_807F9510].unk6 = 1;
        } else {
            D_global_asm_807F94C0[D_global_asm_807F9510].unk6 = 2;
        }
        collisionStoreTriangleNormalAnglesF32(0, (Struct80669830 *)arg0, 0);
        D_global_asm_807F94C0[D_global_asm_807F9510].unk4 = D_global_asm_807F94A8;
        D_global_asm_807F9510++;
    }
}

s32 collisionCheckSurfaceFilter(u8 arg0, u8 *arg1) {
    u8 i;
    for (i = 0; i < 2; i++) {
        if (arg1[i] != 0xFF && arg0 == arg1[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

typedef struct {
    u8 unk0[0x100 - 0x0];
    f32 unk100;
    f32 unk104;
    f32 unk108;
    s16 unk10C;
    s8 unk10E;
    s8 unk10F;
} Struct806699C4;

void collisionAttachActorToObjectNode(Struct806699C4 *arg0, s16 arg1, s8 arg2, u8 arg3, f32 arg4, f32 arg5, f32 arg6);

typedef struct {
    f32 unk0; // X Position
    f32 unk4; // Y Position
    f32 unk8; // Z Position
    void *next;
} Struct806696A0;

void actorCheckNearbyNodeInteractions(Actor *arg0, s16 arg1, Struct806696A0 *arg2) {
    u8 var_s2;

    var_s2 = 0;
    while (arg2 != NULL) {
        f64 d;
        f32 dx = (arg2->unk0 - arg0->x_position);
        f32 dy;
        f32 dz = (arg2->unk8 - arg0->z_position);
        dx *= dx;
        dz *= dz;
        d = sqrtf(dx + dz);
        dy = (arg2->unk4 - arg0->y_position);
        if (d < 5.0) {
            if (dy > 0.0f && dy < 25.0) {
                collisionAttachActorToObjectNode((Struct806699C4 *)arg0, arg1, -1, 0, arg2->unk0, arg2->unk4, arg2->unk8);
                arg0->locked_to_pad = 3;
                arg0->unk12F = var_s2;
                D_global_asm_807F946C = 1;
                D_global_asm_807F9468 = arg2->unk4 - 10.0f;
            }
        }
        arg2 = arg2->next;
        var_s2++;
    }
}

void collisionStoreTriangleNormalAnglesF32(s32 arg0, Struct80669830 *arg1, u8 arg2) {
    f32 sp30[3][4];

    sp30[2][1] = arg1->unk8 - arg1->unk0;
    sp30[2][2] = arg1->unk14 - arg1->unkC;
    sp30[2][3] = arg1->unk20 - arg1->unk18;
    sp30[1][2] = arg1->unk4 - arg1->unk0;
    sp30[1][3] = arg1->unk10 - arg1->unkC;
    sp30[2][0] = arg1->unk1C - arg1->unk18;
    sp30[0][3] = (sp30[2][2] * sp30[2][0]) - (sp30[2][3] * sp30[1][3]);
    sp30[1][0] = (sp30[2][3] * sp30[1][2]) - (sp30[2][1] * sp30[2][0]);
    sp30[1][1] = (sp30[2][1] * sp30[1][3]) - (sp30[2][2] * sp30[1][2]);
    collisionStoreSurfaceNormalAngles(arg0, sp30[0][3], sp30[1][0], sp30[1][1], arg1->unk24, arg2, 1);
}

s32 collisionCheckTriangleWindingF32(f32 arg0[4][4]) {
    f32 sp4[7];

    sp4[4] = arg0[0][2] - arg0[0][0];
    sp4[6] = arg0[2][0] - arg0[1][2];
    sp4[1] = arg0[0][1] - arg0[0][0];
    sp4[3] = arg0[1][3] - arg0[1][2];
    sp4[0] = (sp4[6] * sp4[1]) - (sp4[4] * sp4[3]);
    if (sp4[0] <= 0.0) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void matrix4Invert(f32 (*)[4], void *);
extern f32 D_global_asm_80758FE0;

void collisionAttachActorToObjectNode(Struct806699C4 *arg0, s16 arg1, s8 arg2, u8 arg3, f32 x, f32 y, f32 z) {
    u8 pad[0x28];
    f32 spB0[4][4];
    f32 sp70[4][4];
    f32 sp30[4][4];

    arg0->unk10C = D_global_asm_807F6000[arg1].unk88;
    arg0->unk10E = arg3;
    arg0->unk10F = arg2;
    modelSlotBuildTransformMatrix(arg1, arg2, (f32 (*)[4])&spB0);
    matrix4Invert(&sp30[0], &spB0);
    guMtxXFMF(sp30, x, y, z, &arg0->unk100, &arg0->unk104, &arg0->unk108);
}

void actorUpdateSubnodeRotationAndMtx(Actor *arg0) {
    s32 pad;
    s32 pad2;
    s32 pad3;
    s32 pad4;
    s32 pad5;
    s32 pad6;
    s32 pad7;
    s32 pad8;
    s32 pad9;
    s32 padA;
    f32 sp90[4][4];
    f32 sp50[4][4];
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    s16 sp42;
    Prop_ScriptData *temp_v1;

    sp42 = hashTableLookup(arg0->unk10C);
    if (sp42 != -1) {
        modelSlotBuildTransformMatrix(sp42, arg0->unk10F, sp90);
        temp_v1 = D_global_asm_807F6000[sp42].unk7C;
        if (temp_v1 != NULL) {
            if (arg0->unkFC == 0) {
                arg0->y_rotation += ((temp_v1->unk34 * D_global_asm_80758FE0) / 360.0f);
                if (arg0->y_rotation >= 0x1000) {
                    arg0->y_rotation -= 0x1000;
                }
                if (arg0->y_rotation < 0) {
                    arg0->y_rotation += 0xFFF;
                }
            }
            arg0->unk100 += D_global_asm_807F6000[sp42].unk7C->unk8;
            arg0->unk108 += D_global_asm_807F6000[sp42].unk7C->unkC;
        }
        guMtxXFMF(sp90, arg0->unk100, arg0->unk104, arg0->unk108, &sp4C, &sp48, &sp44);
        arg0->unk94 = sp4C;
        arg0->unk98 = sp44;
        if (arg0->unkFC == 0) {
            arg0->x_position = sp4C;
            arg0->z_position = sp44;
        }
    }
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} GlobalASMStruct80;

int collisionCheckBoundingBoxXZ(GlobalASMStruct80 *arg0, f32 arg1, f32 arg2) {
    if (arg1 < arg0->unk0) {
        return FALSE;
    }
    if (arg2 < arg0->unk8) {
        return FALSE;
    }
    if (arg0->unkC < arg1) {
        return FALSE;
    }
    if (arg0->unk14 < arg2) {
        return FALSE;
    }
    return TRUE;
}

int collisionCheckBoundingBoxY(GlobalASMStruct80 *arg0, f32 arg1) {
    if (arg1 < arg0->unk4) {
        return FALSE;
    }
    if (arg0->unk10 < arg1) {
        return FALSE;
    }
    return TRUE;
}

s32 collisionCheckTriangleBoundingBoxXZ(GlobalASMStruct80 *arg0, f32 arg1, f32 arg2) {
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f2;
    f32 var_f14;

    temp_f0 = arg0->unk0;
    temp_f2 = arg0->unk4;
    temp_f12 = arg0->unk8;
    var_f14 = MIN(temp_f0, temp_f2);
    if (!(var_f14 < temp_f12)) {
        var_f14 = temp_f12;
    }
    if (arg1 < var_f14) {
        return FALSE;
    }
    var_f14 = MAX(temp_f0, temp_f2);
    if (!(temp_f12 < var_f14)) {
        var_f14 = temp_f12;
    }
    if (var_f14 < arg1) {
        return FALSE;
    }
    temp_f0 = arg0->unk18;
    temp_f2 = arg0->unk1C;
    temp_f12 = arg0->unk20;
    var_f14 = MIN(temp_f0, temp_f2);
    if (!(var_f14 < temp_f12)) {
        var_f14 = temp_f12;
    }
    if (arg2 < var_f14) {
        return FALSE;
    }
    var_f14 = MAX(temp_f0, temp_f2);
    if (!(temp_f12 < var_f14)) {
        var_f14 = temp_f12;
    }
    if (var_f14 < arg2) {
        return FALSE;
    }
    return TRUE;
}

// Close, fiddly
#if !defined(NONMATCHING) || defined(NMOFF_collisionCheckTriangleContainsPointXZ)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/collisionCheckTriangleContainsPointXZ.s")
#else
// C: imported/global_asm/collisionCheckTriangleContainsPointXZ.c (tools/import_fn.py)
#endif

typedef struct Struct80669E04 {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} Struct80669E04;

/*
u8 collisionCheckTriangleContainsPointXZ(Struct80669E04 *arg0, f32 arg1, f32 arg2) {
    f64 temp_f22;
    f64 temp_f24;
    f32 sp58;
    s32 sp54;
    f64 var_f0;
    f64 var_f12;
    f64 var_f14;
    f64 var_f16;
    f64 var_f18;
    f64 var_f20;
    f64 var_f2;
    s32 var_a0;
    s32 var_a1;
    s32 i;
    u8 var_v1;

    var_v1 = FALSE;
    sp58 = arg0->unk1C;
    temp_f22 = arg0->unk8 + arg0->unk4;
    temp_f24 = arg0->unk20 + sp58;
    temp_f22 *= 0.5;
    temp_f24 *= 0.5;
    temp_f22 += arg0->unk0;
    temp_f22 *= 0.5;
    temp_f24 += arg0->unk18;
    temp_f24 *= 0.5;
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            var_f18 = arg0->unk18;
            var_f16 = arg0->unk0;
            var_f12 = arg0->unk4 - arg0->unk0;
            var_f14 = arg0->unk1C - arg0->unk18;
            break;
        case 1:
            var_f18 = arg0->unk18;
            var_f16 = arg0->unk0;
            var_f12 = arg0->unk8 - arg0->unk0;
            var_f14 = arg0->unk20 - arg0->unk18;
            break;
        case 2:
            var_f16 = arg0->unk4;
            var_f12 = arg0->unk8 - arg0->unk4;
            var_f14 = arg0->unk20 - arg0->unk1C;
            var_f18 = arg0->unk1C;
            break;
        }
        var_f0 = (arg1 - var_f16) * var_f14;
        var_f2 = (arg2 - var_f18) * var_f12;
        var_f20 = ((temp_f22 - var_f16) * var_f14) - ((temp_f24 - var_f18) * var_f12);
        var_a1 = var_f2 <= var_f0 ? 1 : -1;
        var_a0 = var_f20 >= 0.0 ? 1 : -1;
        if (var_a0 != var_a1) {
            var_v1 = TRUE;
        }
    };
    return !var_v1;
}
*/

#if !defined(NONMATCHING) || defined(NMOFF_collisionTestActorBoxFloor)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/collisionTestActorBoxFloor.s")
#else
// C: imported/global_asm/collisionTestActorBoxFloor.c (tools/import_fn.py)
#endif

s32 collisionCheckBoxTriangleWinding(Struct8066AC10 *);

void collisionRecordBoxTriangle(Struct8066AC10 *arg0, f32 arg1) {
    if (D_global_asm_807F9510 != 0xA) {
        D_global_asm_807F94C0[D_global_asm_807F9510].unk0 = arg1;
        if (collisionCheckBoxTriangleWinding(arg0)) {
            D_global_asm_807F94C0[D_global_asm_807F9510].unk6 = 1;
        } else {
            D_global_asm_807F94C0[D_global_asm_807F9510].unk6 = 2;
        }
        collisionStoreBoxTriangleNormalAngles(0, arg0, 0);
        D_global_asm_807F94C0[D_global_asm_807F9510].unk4 = D_global_asm_807F94A8;
        D_global_asm_807F9510++;
    }
}

extern Actor *D_global_asm_807F9470;
extern f32 D_global_asm_807F9474;
extern f32 D_global_asm_807F9478;
extern f32 D_global_asm_807F947C;
extern u32 D_global_asm_807F9480;
extern s8 D_global_asm_807F94B2;

void collisionTransformPointToActorLocal(s32 arg0, Actor *arg1, LedgeInfo98 *arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 sp78[4][4];
    f32 sp38[4][4];
    Mtx *temp;
    u8 var_v1;
    u32 temp_v0;
    LedgeInfo *temp_a3;

    D_global_asm_807F9470 = arg1;
    temp_a3 = arg1->ledge_info_pointer;
    if (object_timer == temp_a3->unk88) {
        var_v1 = D_global_asm_807444FC;
    } else {
        var_v1 = D_global_asm_807444FC;
        var_v1 ^= 1;
    }
    temp = temp_a3->unk74[var_v1];
    temp_v0 = arg2->unk48;
    if ((temp_v0 != arg2->unk4C) || (temp_v0 != arg2->unk50)) {
        D_global_asm_807F94B2 = 1;
    }

    temp_v0 = arg2->unk48;
    D_global_asm_807F9480 = temp_v0;
    temp_v0 = arg2->unk48;
    if (temp_v0 == (-1U)) {
        memcpy(sp78, temp_a3->unk70, sizeof(Mtx));
    } else {
        guMtxL2F(sp78, &temp[temp_v0 >> 6]);
    }
    matrix4Invert(sp38, sp78);
    guMtxXFMF(sp38, arg3, arg4, arg5, &D_global_asm_807F9474, &D_global_asm_807F9478, &D_global_asm_807F947C);
}

void collisionTransformPointByActorMtx(Actor *arg0, u32 arg1, f32 *arg2, f32 arg3, f32 *arg4) {
    Mtx *temp;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    LedgeInfo *new_var;
    u8 var_v0;
    f32 sp28[4][4];

    sp78 = *arg2;
    sp74 = *arg4;
    new_var = arg0->ledge_info_pointer;
    if (object_timer == new_var->unk88) {
        var_v0 = D_global_asm_807444FC;
    } else {
        var_v0 = D_global_asm_807444FC;
        var_v0 = var_v0 ^ 1;
    }
    temp = new_var->unk74[var_v0];
    if (arg1 == -1U) {
        memcpy(sp28, new_var->unk70, sizeof(Mtx));
    } else {
        guMtxL2F(sp28, &temp[arg1 >> 6]);
    }
    guMtxXFMF(sp28, sp78, arg3, sp74, arg2, &sp70, arg4);
}

s32 collisionCheckBoxTriangleBoundsXZ(Struct8066AC10 *arg0, f32 arg1, f32 arg2) {
    f32 var_f12;
    f32 sp20;
    f32 sp1C;
    f32 var_f0;

    var_f12 = MIN(arg0->unk24, arg0->unk28);
    var_f12 = MIN(var_f12, arg0->unk2C);

    sp20 = MIN(arg0->unk3C, arg0->unk40);
    sp20 = MIN(sp20, arg0->unk44);

    sp1C = MAX(arg0->unk24, arg0->unk28);
    sp1C = MAX(sp1C, arg0->unk2C);

    var_f0 = MAX(arg0->unk3C, arg0->unk40);
    var_f0 = MAX(var_f0, arg0->unk44);

    if (arg1 < var_f12 || arg1 > sp1C || arg2 < sp20 || arg2 > var_f0) {
        return 0;
    }

    return 1;
}

#if !defined(NONMATCHING) || defined(NMOFF_collisionCheckBoxTriangleContainsPointXZ)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/collisionCheckBoxTriangleContainsPointXZ.s")
#else
// C: imported/global_asm/collisionCheckBoxTriangleContainsPointXZ.c (tools/import_fn.py)
#endif

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} Struct8066AC10_stack;

s32 collisionCheckBoxTriangleWinding(Struct8066AC10 *arg0) {
    f32 sp4[8];

    sp4[5] = arg0->unk2C - arg0->unk24;
    sp4[7] = arg0->unk44 - arg0->unk3C;
    sp4[2] = arg0->unk28 - arg0->unk24;
    sp4[4] = arg0->unk40 - arg0->unk3C;
    sp4[1] = (sp4[7] * sp4[2]) - (sp4[5] * sp4[4]);
    if (sp4[1] <= 0.0) {
        return 1;
    }
    return 0;
}

void collisionStoreBoxTriangleNormalAngles(s32 arg0, Struct8066AC10 *arg1, s32 arg2) {
    f32 sp3C[3][3];
    s32 new_var = (u8) arg2;

    sp3C[2][0] = arg1->unk2C - arg1->unk24;
    sp3C[2][1] = arg1->unk38 - arg1->unk30;
    sp3C[2][2] = arg1->unk44 - arg1->unk3C;
    sp3C[1][0] = arg1->unk28 - arg1->unk24;
    sp3C[1][1] = arg1->unk34 - arg1->unk30;
    sp3C[1][2] = arg1->unk40 - arg1->unk3C;
    sp3C[0][0] = (sp3C[2][1] * sp3C[1][2]) - (sp3C[2][2] * sp3C[1][1]);
    sp3C[0][1] = (sp3C[2][2] * sp3C[1][0]) - (sp3C[2][0] * sp3C[1][2]);
    sp3C[0][2] = (sp3C[2][0] * sp3C[1][1]) - (sp3C[2][1] * sp3C[1][0]);
    collisionStoreSurfaceNormalAngles(arg0, sp3C[0][0], sp3C[0][1], sp3C[0][2], 1, new_var, 2);
}

extern s32 *D_global_asm_807F9520;
extern s32 *D_global_asm_807F9528[];
extern s32 D_global_asm_807F9628[];
extern s32 D_global_asm_807F9680;
extern u8 D_global_asm_807FB220;
extern u8 D_global_asm_807FB221;

void assetInitTables(void) {
    s32 i;
    s32 sp40;

    sp40 = 0x80;
    D_global_asm_807F9520 = malloc(0x80);
    dmaReadAssetDecompress(gOverlayTable[11].rom_code_start, (u8 *)D_global_asm_807F9520, &sp40, 0, 0, 0, 0);
    BE32_BUF(D_global_asm_807F9520, 0x80);
    for (i = 0; i < 0x20; i++) {
        D_global_asm_807F9528[i] = NULL;
        D_global_asm_807F95A8[i] = 0;
    }
    for (i = 0; i < 0x14; i++) {
        D_global_asm_807F9628[i] = 0;
    }
    D_global_asm_807F9680 = 0;
    D_global_asm_807F967C = 0;
    D_global_asm_807F9678 = 0;
    D_global_asm_807F967D = 0;
    for (i = 0; i < 0x20; i++) {
        if (D_global_asm_80748E18[i] != 0) {
            D_global_asm_807FB1A0[i] = getPointerTableFile(TABLE_26_UNCOMPRESSED_SIZES, i, 1, 1); // Uncompressed file sizes
        } else {
            D_global_asm_807FB1A0[i] = NULL;
        }
    }
    D_global_asm_807FB220 = 0;
    D_global_asm_807FB221 = 0;
}

void assetInflateAndFree(void *arg0, s32 arg1) {
    void *sp24;
    s32 sp20;

    sp24 = arg0;
    sp20 = arg1;
    if (!D_global_asm_80748E14) {
        D_global_asm_80748E14 = malloc(0x2400);
    }
    func_dk64_boot_800024E0((u8 **)&sp24, &sp20, D_global_asm_80748E14);
    free(arg0);
}

extern OSMesgQueue D_global_asm_807656D0;
extern s32 D_global_asm_807F9680;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Struct807F9688;

typedef struct {
    void *unk0; // Used
    s32 unk4;
    u8 unk8; // Used
    u8 unk9;
    u8 unkA;
    u8 unkB;
} Struct807FA8A0;

extern Struct807F9688 D_global_asm_807F9688[];
extern Struct807FA8A0 D_global_asm_807FA8A0[];

extern s8 D_global_asm_80746834;
extern void *D_global_asm_80748E14;
extern s32 D_global_asm_807F9680;

void dmaDrainQueueAndFreeBuffer(void) {
    s32 i;

    for (i = 0; i < D_global_asm_807F9680; i++) {
        D_global_asm_80746834 = 7;
        osRecvMesg(&D_global_asm_807656D0, NULL, 1);
        D_global_asm_80746834 = 0;
        if (D_global_asm_807FA8A0[i].unk8 != 0) {
            assetInflateAndFree(D_global_asm_807FA8A0[i].unk0, D_global_asm_807FA8A0[i].unk4);
        }
#ifdef TARGET_PC
        portAssetDrained(i);
#endif
    }
    if (D_global_asm_80748E14 != NULL) {
        free(D_global_asm_80748E14);
        D_global_asm_80748E14 = NULL;
    }
    D_global_asm_807F9680 = 0;
}

s32 assetGetRomAddress(s32 pointerTableIndex, s32 fileIndex) {
    s32 sp1C;
    s32 sp18;

    assetEnsureTableLoaded(pointerTableIndex);
    assetResolveRomRange(pointerTableIndex, fileIndex, &sp1C, &sp18);
    if (sp18 == 0) {
        return 0;
    }
    return sp1C;
}

// getUncompressedFileSize()?
s32 assetGetCachedSizeOrResolve(s32 pointerTableIndex, s32 fileIndex) {
    s32 sp1C;
    s32 uncompressedSize;

    if (D_global_asm_80748E18[pointerTableIndex] != 0) {
        uncompressedSize = D_global_asm_807FB1A0[pointerTableIndex][fileIndex];
    } else {
        assetEnsureTableLoaded(pointerTableIndex);
        assetResolveRomRange(pointerTableIndex, fileIndex, &sp1C, &uncompressedSize);
    }
    return uncompressedSize;
}

void assetSetLoadPersistent(void) {
    D_global_asm_807F967C = 1;
}

void assetSetLoadPool(s32 arg0) {
    D_global_asm_807F9678 = arg0;
}

void *getPointerTableFile(enum pointertable_e pointerTableIndex, s32 fileIndex, u8 arg2, u8 arg3) {
    s32 temp;
    u32 sp50;
    s32 sp4C;
    void *var_v0;
    s32 var_a1;
    void *sp40;

    assetEnsureTableLoaded(pointerTableIndex);
    if (!arg3) {
        if (IS_RAM_PTR(fileIndex)) {
            assetRefBstInsertByHash(fileIndex, pointerTableIndex, 0);
            D_global_asm_807F967C = 0;
            D_global_asm_807F9678 = 0;
            return (void *)fileIndex;
        }
        var_v0 = (void *)(assetGetTableEntry(pointerTableIndex, fileIndex));
        if (var_v0 != NULL) {
            assetRefBstInsertByHash((u32)var_v0, pointerTableIndex, fileIndex);
            D_global_asm_807F967C = 0;
            D_global_asm_807F9678 = 0;
            return var_v0;
        }
    }
    assetResolveRomRange(pointerTableIndex, fileIndex, &sp50, &sp4C);
    if (sp4C == 0) {
        D_global_asm_807F967C = 0;
        D_global_asm_807F9678 = 0;
        return NULL;
    }
    if (D_global_asm_80748E18[pointerTableIndex] != 0) {
        var_a1 = D_global_asm_807FB1A0[pointerTableIndex][fileIndex];
    } else {
        var_a1 = sp4C;
    }
#ifdef TARGET_PC
    // texture files get PC_TEXTURE_TAIL zeros after them: a load at an image's bottom edge reads one row past
    // it (the menu's option lights, text box tiles), and zeros there make those texels, and the Dreamcast's
    // texture keys, the same every time (tools/pc_texwalk.c pads its copies the same way)
    if (pointerTableIndex == 7 || pointerTableIndex == 14 || pointerTableIndex == 25) {
        s32 i;
        if (D_global_asm_807F9678 == 0) {
            var_v0 = malloc(var_a1 + PC_TEXTURE_TAIL);
        } else {
            var_v0 = (void *)(heapAllocFromPool(D_global_asm_807F9678, var_a1 + PC_TEXTURE_TAIL));
        }
        for (i = 0; var_v0 != NULL && i < PC_TEXTURE_TAIL; i++) {
            ((u8 *)var_v0)[var_a1 + i] = 0;
        }
    } else
#endif
    if (D_global_asm_807F9678 == 0) {
        var_v0 = malloc(var_a1);
    } else {
        var_v0 = (void *)(heapAllocFromPool(D_global_asm_807F9678, var_a1));
    }
#ifdef TARGET_PC
    // the asset pack has the file unpacked and (nearly always) swapped: no ROM read, no inflate, nothing to queue
    if (pc_pack_file(pointerTableIndex, fileIndex, var_v0, var_a1, &temp) >= 0) {
        if (!temp) {
            portAssetSwap(pointerTableIndex, fileIndex, var_v0, var_a1);
        }
        portNatFileLoaded(pointerTableIndex, fileIndex, var_v0, var_a1); // converted display lists
    } else
#endif
    if (arg2 != 0) {
        if (D_global_asm_80748E18[pointerTableIndex] != 0) {
            sp40 = malloc(sp4C);
            dmaReadAssetDecompress(sp50, sp40, &sp4C, 0, 0, 0, 0);
            assetInflateAndFree(sp40, (s32)var_v0);
        } else {
            dmaReadAssetDecompress(sp50, var_v0, &sp4C, 0, 0, 0, 0);
        }
#ifdef TARGET_PC
        portAssetSwap(pointerTableIndex, fileIndex, var_v0, var_a1);
#endif
    } else {
        if (D_global_asm_807F9680 == 0xC0) {
            raiseException(6, 0, 0, 0);
        }
        D_global_asm_807FA8A0[D_global_asm_807F9680].unk8 = D_global_asm_80748E18[pointerTableIndex];
        if (D_global_asm_80748E18[pointerTableIndex] != 0) {
            D_global_asm_807FA8A0[D_global_asm_807F9680].unk0 = malloc(sp4C);
            D_global_asm_807FA8A0[D_global_asm_807F9680].unk4 = (s32)var_v0;
        } else {
            D_global_asm_807FA8A0[D_global_asm_807F9680].unk4 = (s32)var_v0;
            D_global_asm_807FA8A0[D_global_asm_807F9680].unk0 = var_v0;
        }
        osInvalDCache(D_global_asm_807FA8A0[D_global_asm_807F9680].unk0, sp4C);
        osPiStartDma((OSIoMesg *)&D_global_asm_807F9688[D_global_asm_807F9680].unk0, 0, 0, sp50, D_global_asm_807FA8A0[D_global_asm_807F9680].unk0, sp4C, &D_global_asm_807656D0);
#ifdef TARGET_PC
        portAssetQueued(D_global_asm_807F9680, pointerTableIndex, fileIndex, var_v0, var_a1);
#endif
        D_global_asm_807F9680++;
    }
    assetSetTableEntry(pointerTableIndex, fileIndex, (s32)var_v0);
    assetRefBstInsertByHash((u32)var_v0, pointerTableIndex, fileIndex);
    D_global_asm_807F967C = 0;
    D_global_asm_807F9678 = 0;
    return var_v0;
}

void assetSetImmediateFree(void) {
    D_global_asm_807F967D = 1;
}

// It's usually a file from a pointer table in arg0
void assetFreeBuffer(void *arg0, s32 arg1, s32 arg2) {
    s32 sp1C;
    s32 sp18;

    if (assetRefBstLookupAndDecrementByHash(arg0) == 0) {
        assetRefBstDeleteByHash((s32)arg0, (s32)&sp1C, (s32)&sp18);
        assetSetTableEntry(sp1C, sp18, 0);
        if (D_global_asm_807F967D == 0) {
            heapFreeDeferred(arg0);
        } else {
            free(arg0);
        }
    }
    D_global_asm_807F967D = 0;
}

void assetSetTableEntry(s32 arg0, s32 arg1, s32 arg2) {
    s32 *temp_v0 = D_global_asm_807F95A8[arg0];
    if (temp_v0) {
        *(temp_v0 + arg1) = arg2;
    }
}

s32 assetResolveRomRange(s32 pointerTableIndex, s32 fileIndex, s32 *romAddress, s32 *size) {
    s32 *entry;
    s32 offset;
    s32 index;
    u64 header;
    s32 next;
    s16 redirect;
    s32 headerSize;

    index = fileIndex;
    entry = &D_global_asm_807F9528[pointerTableIndex][fileIndex];
    offset = entry[0];
    if (offset & 0x80000000) {
        headerSize = 8;
        offset &= 0x7FFFFFFF;
        dmaReadAssetDecompress(gOverlayTable[11].rom_code_start + offset, (u8 *)&header, &headerSize, 0, 0, 0, 0);
#ifdef TARGET_PC
        redirect = BE16(*(s16 *)&header); // first big-endian halfword
#else
        redirect = header >> 48;
#endif
        index = redirect;
        assetResolveRomRange(pointerTableIndex, index, romAddress, size);
    } else {
        next = entry[1] & 0x7FFFFFFF;
        *romAddress = gOverlayTable[11].rom_code_start + offset;
        *size = next - offset;
    }
    return index;
}

s32 assetGetTableEntry(s32 pointerTableIndex, s32 fileIndex) {
    s32 phi_v1;

    phi_v1 = 0;
    if (D_global_asm_807F95A8[pointerTableIndex]) {
        phi_v1 = D_global_asm_807F95A8[pointerTableIndex][fileIndex];
    }
    return phi_v1;
}

void assetEnsureTableLoaded(s32 pointerTableIndex) {
    s32 tbl_off;
#ifdef __GNUC__
    // DMA target: give it a cache line of its own.
    union { u64 v; u8 line[16]; } file_addr_buf ALIGNED(16);
#define file_addr file_addr_buf.v
#else
    u64 file_addr;
#endif
    u32 i;
    u32 file_size;
    u32 size;
    s32 pad;

    size = 8;
    if (D_global_asm_807F9528[pointerTableIndex]) {
        return;
    }
    tbl_off = D_global_asm_807F9520[pointerTableIndex];
    dmaReadAssetDecompress(gOverlayTable[11].rom_code_start + tbl_off, (u8*)&file_addr, &size, 0, 0, 0, 0);
#ifdef TARGET_PC
    file_size = BE32(*(u32 *)&file_addr) - tbl_off;
#else
    file_size = (s32)(file_addr >> 32) - tbl_off;
#endif
    D_global_asm_807F9528[pointerTableIndex] = malloc(file_size);
    dmaReadAssetDecompress(gOverlayTable[11].rom_code_start + tbl_off, (u8*)D_global_asm_807F9528[pointerTableIndex], &file_size, 0, 0, 0, 0);
    BE32_BUF(D_global_asm_807F9528[pointerTableIndex], file_size);
    switch (pointerTableIndex) {
        case 4:
        case 7:
        case 0xE:
        case 0x19:
            D_global_asm_807F95A8[pointerTableIndex] = malloc(file_size);
            for (i = 0; i < file_size >> 2; i++) {
                D_global_asm_807F95A8[pointerTableIndex][i] = 0;
            }
            break;
        default:
            D_global_asm_807F95A8[pointerTableIndex] = 0;
            break;
    }
}
#undef file_addr

typedef struct global_asm_struct_40 GlobalASMStruct40;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10;
} Struct8066BFF0;

struct global_asm_struct_40 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
    GlobalASMStruct40 *unk14; // Doubly linked list?
    GlobalASMStruct40 *unk18; // Doubly linked list?
};

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
} GlobalASMStruct65;

GlobalASMStruct40 *assetRefBstInsert(GlobalASMStruct40 *arg0, u32 arg1, s32 pointerTableIndex, s32 arg3);
void assetRefBstLookupOrAssert(GlobalASMStruct40 *arg0, u32 arg1, s32 *arg2, s32 *arg3);
void assetRefBstFreeTree(GlobalASMStruct40 *arg0);
GlobalASMStruct40 *assetRefBstBuildBalanced(GlobalASMStruct65 *arg0, s32 arg1, s32 arg2);
void assetRefBstFlatten(GlobalASMStruct40 *arg0, Struct8066BFF0 *arg1, s32 *arg2);

extern s32 D_global_asm_807F9628[];

s32 assetRefBstCountNodes(GlobalASMStruct40 *arg0) {
    s32 sp1C;

    if (arg0 == NULL) {
        return 0;
    }
    sp1C = assetRefBstCountNodes(arg0->unk14);
    return assetRefBstCountNodes(arg0->unk18) + sp1C + 1;
}

void assetRefBstLookupByHash(s32 arg0, s32 arg1, s32 arg2) {
    assetRefBstLookupOrAssert((GlobalASMStruct40 *)D_global_asm_807F9628[assetRefBucketIndex(arg0)], arg0, (s32 *)arg1, (s32 *)arg2);
}

void assetRefBstLookupOrAssert(GlobalASMStruct40 *arg0, u32 arg1, s32 *arg2, s32 *arg3) {
    u8 sp2F;
    u16 sp2C;
    s32 sp28;

    if (arg0 == NULL) {
        sp2F = 0;
        sp2C = 0;
        sp28 = 0;
        assetFreeHistorySearch(arg1, &sp2F, &sp2C, &sp28);
        raiseException(7, sp2F, sp2C, object_timer - sp28);
    }
    if (arg1 == arg0->unk0) {
        *arg2 = arg0->unk4;
        *arg3 = arg0->unk8;
        return;
    }
    if (arg0->unk0 < arg1) {
        assetRefBstLookupOrAssert(arg0->unk18, arg1, arg2, arg3);
        return;
    }
    assetRefBstLookupOrAssert(arg0->unk14, arg1, arg2, arg3);
}

void assetRefBstInsertByHash(u32 arg0, s32 pointerTableIndex, s32 arg2) {
    u32 sp1C = assetRefBucketIndex(arg0);
    D_global_asm_807F9628[sp1C] = (s32)(assetRefBstInsert((GlobalASMStruct40 *)D_global_asm_807F9628[sp1C], arg0, pointerTableIndex, arg2));
}

GlobalASMStruct40 *assetRefBstInsert(GlobalASMStruct40 *arg0, u32 arg1, s32 pointerTableIndex, s32 arg3) {
    if (arg0 == NULL) {
        arg0 = malloc(sizeof(GlobalASMStruct40));
        arg0->unkC = 1;
        arg0->unk0 = arg1;
        arg0->unk4 = pointerTableIndex;
        arg0->unk8 = arg3;
        arg0->unk10 = D_global_asm_807F967C;
        arg0->unk18 = NULL;
        arg0->unk14 = NULL;
    } else {
        if (arg1 == arg0->unk0) {
            arg0->unkC++;
            if (D_global_asm_807F967C != 0) {
                arg0->unk10 = 1;
            }
        } else if (arg0->unk0 < arg1) {
            arg0->unk18 = assetRefBstInsert(arg0->unk18, arg1, pointerTableIndex, arg3);
        } else {
            arg0->unk14 = assetRefBstInsert(arg0->unk14, arg1, pointerTableIndex, arg3);
        }
    }
    return arg0;
}

// TODO: Is this GlobalASMStruct40 again?
typedef struct {
    s32 unk0;
    s16 unk4;
    s8 unk6;
    u8 unk7;
    s16 unk8;
    u16 unkA;
    s32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    s32 unk14;
    s32 unk18;
} Struct8066BB44;

s32 assetRefBstLookupAndDecrement(Struct8066BB44 *arg0, u32 arg1);

s32 assetRefBstLookupAndDecrementByHash(void *arg0) {
    return assetRefBstLookupAndDecrement((Struct8066BB44 *)D_global_asm_807F9628[assetRefBucketIndex((u32)arg0)], (u32)arg0);
}

typedef struct {
    s32 unk0;
    s32 unk4;
    u16 unk8;
    u8 unkA;
} Struct807FB228;

extern Struct807FB228 D_global_asm_807FB228[];

void assetFreeHistorySearch(s32 arg0, u8 *arg1, u16 *arg2, s32 *arg3) {
    s32 var_v0;

    var_v0 = D_global_asm_807FB221 - 1;
    if (var_v0 < 0) {
        var_v0 = 0x3F;
    }
    while (var_v0 != D_global_asm_807FB220) {
        if (arg0 == D_global_asm_807FB228[var_v0].unk4) {
            *arg1 = D_global_asm_807FB228[var_v0].unkA;
            *arg2 = D_global_asm_807FB228[var_v0].unk8;
            *arg3 = D_global_asm_807FB228[var_v0].unk0;
            return;
        }
        var_v0 -= 1;
        if (var_v0 < 0) {
            var_v0 = 0x3F;
        }
    }
}

void assetFreeHistoryAppend(s32 arg0, u8 arg1, u16 arg2) {
    D_global_asm_807FB228[D_global_asm_807FB221].unk0 = object_timer;
    D_global_asm_807FB228[D_global_asm_807FB221].unk4 = arg0;
    D_global_asm_807FB228[D_global_asm_807FB221].unkA = arg1;
    D_global_asm_807FB228[D_global_asm_807FB221].unk8 = arg2;
    D_global_asm_807FB221++;
    if (D_global_asm_807FB221 == 0x40) {
        D_global_asm_807FB221 = 0;
    }
    if (D_global_asm_807FB220 == D_global_asm_807FB221) {
        D_global_asm_807FB220++;
        if (D_global_asm_807FB220 == 0x40) {
            D_global_asm_807FB220 = 0;
        }
    }
}

GlobalASMStruct40 *assetRefBstExtractMin(GlobalASMStruct40 *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4, s8 *arg5);
GlobalASMStruct40 *assetRefBstDelete(GlobalASMStruct40 *arg0, u32 arg1, s32 *arg2, s32 *arg3);

s32 assetRefBstLookupAndDecrement(Struct8066BB44 *arg0, u32 arg1) {
    s8 sp2F;
    s16 sp2C;
    s32 sp28;

    if (arg0 == NULL) {
        sp2F = 0;
        sp2C = 0;
        sp28 = 0;
        assetFreeHistorySearch(arg1, &sp2F, &sp2C, &sp28);
        return 0;
    }
    if (arg1 == arg0->unk0) {
        if (arg0->unk10 == 0) {
            arg0->unkC = arg0->unkC - 1;
        }
        assetFreeHistoryAppend(arg1, arg0->unk7, arg0->unkA);
        return arg0->unkC;
    }
    if (arg0->unk0 < arg1) {
        return assetRefBstLookupAndDecrement((Struct8066BB44 *)arg0->unk18, arg1);
    }
    return assetRefBstLookupAndDecrement((Struct8066BB44 *)arg0->unk14, arg1);
}

void assetRefBstDeleteByHash(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp1C = assetRefBucketIndex(arg0);
    D_global_asm_807F9628[sp1C] = (s32)(assetRefBstDelete((GlobalASMStruct40 *)D_global_asm_807F9628[sp1C], arg0, (s32 *)arg1, (s32 *)arg2));
}

GlobalASMStruct40 *assetRefBstDelete(GlobalASMStruct40 *arg0, u32 arg1, s32 *arg2, s32 *arg3) {
    GlobalASMStruct40 *phi_s0;

    if (arg0) {
        if (arg1 == arg0->unk0) {
            *arg2 = arg0->unk4;
            *arg3 = arg0->unk8;
            if (!arg0->unk14 && !arg0->unk18) {
                free(arg0);
                arg0 = NULL;
            } else {
                if (!arg0->unk14) {
                    phi_s0 = arg0;
                    arg0 = arg0->unk18;
                    free(phi_s0);
                } else if (!arg0->unk18) {
                    phi_s0 = arg0;
                    arg0 = arg0->unk14;
                    free(phi_s0);
                } else {
                    arg0->unk18 = assetRefBstExtractMin(arg0->unk18, (s32 *)arg0, &arg0->unk4, &arg0->unk8, &arg0->unkC, &arg0->unk10);
                }
            }
        } else if (arg0->unk0 < arg1) {
            arg0->unk18 = assetRefBstDelete(arg0->unk18, arg1, arg2, arg3);
        } else {
            arg0->unk14 = assetRefBstDelete(arg0->unk14, arg1, arg2, arg3);
        }
    }
    return arg0;
}

GlobalASMStruct40 *assetRefBstExtractMin(GlobalASMStruct40 *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4, s8 *arg5) {
    GlobalASMStruct40 *pad;

    if (!arg0->unk14) {
        *arg1 = arg0->unk0;
        *arg2 = arg0->unk4;
        *arg3 = arg0->unk8;
        *arg4 = arg0->unkC;
        *arg5 = arg0->unk10;
        pad = arg0;
        arg0 = arg0->unk18;
        free(pad);
    } else {
        arg0->unk14 = assetRefBstExtractMin(arg0->unk14, arg1, arg2, arg3, arg4, arg5);
    }
    return arg0;
}

void assetRefBstRebalanceAll(void) {
    int i;
    for (i = 0; i < 0x14; i++) {
        assetRefBstRebalanceBucket(i);
    }
}

void assetRefBstRebalanceBucket(s32 arg0) {
    s32 temp_v0;
    s32 *sp30;
    s32 sp2C;
    s32 sp28;

    sp28 = 0;
    temp_v0 = assetRefBstCountNodes((GlobalASMStruct40 *)D_global_asm_807F9628[arg0]);
    if (temp_v0 != 0) {
        sp30 = malloc(temp_v0 * sizeof(GlobalASMStruct65));
        assetRefBstFlatten((GlobalASMStruct40 *)D_global_asm_807F9628[arg0], (Struct8066BFF0 *)sp30, &sp28);
        assetRefBstSortFlatItems(sp30, 0, temp_v0 - 1);
        sp2C = (s32)(assetRefBstBuildBalanced((GlobalASMStruct65 *)sp30, 0, temp_v0 - 1));
        assetRefBstFreeTree((GlobalASMStruct40 *)D_global_asm_807F9628[arg0]);
        D_global_asm_807F9628[arg0] = sp2C;
        free(sp30);
    }
}

// Recursion :O
void assetRefBstFreeTree(GlobalASMStruct40 *arg0) {
    if (arg0) {
        assetRefBstFreeTree(arg0->unk14);
        assetRefBstFreeTree(arg0->unk18);
        free(arg0);
    }
}

GlobalASMStruct40 *assetRefBstBuildBalanced(GlobalASMStruct65 *arg0, s32 arg1, s32 arg2) {
    GlobalASMStruct40 *temp_v0;
    s32 temp_t7;

    temp_v0 = malloc(sizeof(GlobalASMStruct40));
    temp_t7 = (arg1 + arg2) / 2;
    temp_v0->unk0 = arg0[temp_t7].unk0;
    temp_v0->unk4 = arg0[temp_t7].unk4;
    temp_v0->unk8 = arg0[temp_t7].unk8;
    temp_v0->unkC = arg0[temp_t7].unkC;
    temp_v0->unk10 = arg0[temp_t7].unk10;
    if (arg1 != temp_t7) {
        temp_v0->unk14 = assetRefBstBuildBalanced(arg0, arg1, temp_t7 - 1);
    } else {
        temp_v0->unk14 = NULL;
    }
    if (arg2 != temp_t7) {
        temp_v0->unk18 = assetRefBstBuildBalanced(arg0, temp_t7 + 1, arg2);
    } else {
        temp_v0->unk18 = NULL;
    }
    return temp_v0;
}

// close
void assetRefBstFlatten(GlobalASMStruct40 *arg0, Struct8066BFF0 *arg1, s32 *arg2) {
    if (arg0 == NULL) {
        return;
    }
    arg1[*arg2].unk0 = arg0->unk0;
    arg1[*arg2].unk4 = arg0->unk4;
    arg1[*arg2].unk8 = arg0->unk8;
    arg1[*arg2].unkC = arg0->unkC;
    arg1[*arg2].unk10 = arg0->unk10;
    *arg2 += 1;
    assetRefBstFlatten(arg0->unk14, arg1, arg2);
    assetRefBstFlatten(arg0->unk18, arg1, arg2);
}

// Doable but kinda annoying
#if !defined(NONMATCHING) || defined(NMOFF_assetRefBstSortFlatItems)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6AF80/assetRefBstSortFlatItems.s")
#else
// C: imported/global_asm/assetRefBstSortFlatItems.c (tools/import_fn.py)
#endif

u32 assetRefBucketIndex(u32 arg0) {
    return (u32) (arg0 >> 0xC) % 0x14U;
}
