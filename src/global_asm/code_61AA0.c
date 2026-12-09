#include "common.h"

typedef struct Struct8065E81C Struct8065E81C;
struct Struct8065E81C {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u32 unkC;
    s32 unk10;
    Struct8065E81C *unk14;
    Struct8065E81C *unk18;
    Struct8065E81C *unk1C;
    Struct8065E81C *unk20;
    s16 unk24;
    s16 unk26;
    u8 unk28;
    u8 unk29;
    u8 pad2A[0x30 - 0x2A];
};

extern f32 D_global_asm_807F5FDC;
extern f32 D_global_asm_807F5FE0;

extern f32 D_global_asm_807F6940;

extern u8 D_global_asm_807F7F00;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
} Struct807F8E90;

extern u8 D_global_asm_807F8E88;
extern u16 D_global_asm_807F8E8A;
extern Struct807F8E90 D_global_asm_807F8E90[4];
extern Struct8065E81C *D_global_asm_807F8EC0[]; // size 100
extern Struct8065E81C *D_global_asm_807F9050;
extern Struct8065E81C *D_global_asm_807F9054;
extern u16 D_global_asm_807F9058;
extern u16 D_global_asm_807F905A;
extern s32 D_global_asm_807F905C;
extern u16 D_global_asm_807F9060;
extern u32 D_global_asm_807F9064;
extern s32 D_global_asm_807F9068;

void func_global_asm_8065CDA0(u8 arg0) {
    D_global_asm_807F7F00 = arg0;
}

typedef struct {
    Gfx dl;
    s32 unk8;
    s32 unkC;
} Struct80748310;

extern Struct80748310 D_global_asm_80748310[];

void func_global_asm_8065CDB0(Gfx *dl, Gfx *endDL) {
    s32 found;
    s32 i;

    while (dl != endDL) {
        found = FALSE;
        i = 0;
        while (i < 6 && !found) {
            if ((dl->words.w0 == D_global_asm_80748310[i].dl.words.w0) && (dl->words.w1 == D_global_asm_80748310[i].dl.words.w1)) {
                found = TRUE;
            } else {
                i++;
            }
        }
        if (found) {
            gSPDisplayList(dl++, 0x06000000 + (i * 0x10));
        } else {
            dl++;
        }
    }
}

// Some kind of draw distance related calculation? It's related to FOV and distance. The result is [0,255]
void func_global_asm_8065CE4C(f32 arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4, s16 *arg5) {
    f32 dy;
    f32 distance; // phi_f14
    f32 new_var2;
    f32 dx;
    f32 dz;

    distance = sqrtf(
        SQ(arg0 - character_change_array[cc_player_index].unk21C) + 
        SQ(arg1 - character_change_array[cc_player_index].unk220) +
        SQ(arg2 - character_change_array[cc_player_index].unk224));
    if (current_map == MAP_AZTEC) {
        arg3 = func_global_asm_8065CFB8(arg4, arg3);
        if (arg3 < distance) {
            *arg5 = 0;
            return;
        }
    }
    dy = func_global_asm_8065D0FC(arg3);
    dx = (dy * 3.0f) / 4;
    if (distance < dx) {
        *arg5 = 0xFF;
        return;
    }

    *arg5 = ((distance - dx) / (dy - dx)) * 255.0f;
    if (*arg5 >= 0x100) {
        *arg5 = 0xFF;
    }
    *arg5 = 0xFF - *arg5;
}

f32 func_global_asm_8065CFB8(s16 arg0, f32 arg1) {
    if (arg0 == 0xB2 || arg0 == 0x253) {
        arg1 += (600.0 - arg1) * D_global_asm_807F6940;
    }
    return arg1;
}

extern s32 D_global_asm_80748370; // TODO: Datatype
extern s32 D_global_asm_807483D0; // TODO: Datatype
extern u8 D_global_asm_807F7F00;

Gfx *func_global_asm_8065D008(Gfx *dl, s16 arg1, u8 arg2) {
    if (arg1 == 0xFF) {
        if ((D_global_asm_807F7F00 != 0) || (arg2)) {
            gSPSegment(dl++, 0x06, osVirtualToPhysical(&D_global_asm_80748310))
        } else {
            gSPSegment(dl++, 0x06, osVirtualToPhysical(&D_global_asm_80748370))
        }
    } else {
        gDPSetFogColor(dl++, 0x00, 0x00, 0x00, arg1);
        gSPSegment(dl++, 0x06, osVirtualToPhysical(&D_global_asm_807483D0))
    }
    return dl;
}

f32 func_global_asm_8065D0FC(f32 arg0) {
    if (45.0 == character_change_array[cc_player_index].fov_y) {
        return arg0;
    }
    return (arg0 / D_global_asm_807F5FDC) * D_global_asm_807F5FE0;
}

void func_global_asm_8065D170(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        D_global_asm_807F8E90[i].unk0 = -1;
    }
    D_global_asm_807F8E8A = 0;
}

void func_global_asm_8065D1AC(void) {
    s32 i;

    D_global_asm_807F8E88 = 0;
    for (i = 0; i < 4; i++) {
        if ((D_global_asm_807F8E90[i].unk0 != -1) && ((object_timer - D_global_asm_807F8E90[i].unk0) >= 0x15U)) {
            func_global_asm_8066B434(D_global_asm_807F8E90[i].unk8, 0x65, 0x4D);
            D_global_asm_807F8E90[i].unk0 = -1;
        }
    }
}

void func_global_asm_8065D244(u16 arg0) {
    D_global_asm_807F8E8A = arg0;
}

typedef struct {
    s16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 pad0C[4];
} GlobalASMStruct66;

typedef struct {
    Mtx mtx[2];
    GlobalASMStruct66 unk80[2][4];
    u16 unk100;
    s8 unk102;
    s8 unk103;
    s8 unk104;
    u8 unk105;
    u8 unk106;
    s8 unk107;
} Struct807F7F10;

extern Struct807F7F10 D_global_asm_807F7F10[16];

void func_global_asm_8065D964(GlobalASMStruct66 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);

void func_global_asm_8065D254(Actor *actor, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, u8 arg6, s16 arg7, u8 arg8, s16 arg9, f32 arg10) {
    s32 found;
    s32 i;
    f32 scale;
    f32 sp8C[4][4];
    f32 sp4C[4][4];
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;

    found = FALSE;
    i = 0;
    if (D_global_asm_807F8E88 == 0xF) {
        D_global_asm_807F8E8A = 0;
        return;
    }

    if (actor->floor > 32767.0f || actor->floor < -32768.0f) {
        D_global_asm_807F8E8A = 0;
        return;
    }

    for (; (i < 4) && !found;) {
        if ((D_global_asm_807F8E90[i].unk0 != -1) && (arg1 == D_global_asm_807F8E90[i].unk4)) {
            found = TRUE;
        } else {
            i++;
        }
    }

    if (!found) {
        i = 0;
        found = FALSE;

        for (; (i < 4) && !found;) {
            if (D_global_asm_807F8E90[i].unk0 == -1) {
                found = TRUE;
            } else {
                i++;
            }
        }

        if (!found) {
            return;
        }
        D_global_asm_807F8E90[i].unk8 = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, arg1, 0, 0);
        D_global_asm_807F8E90[i].unk4 = arg1;
    }

    D_global_asm_807F8E90[i].unk0 = object_timer;
    D_global_asm_807F7F10[D_global_asm_807F8E88].unk102 = i;
    D_global_asm_807F7F10[D_global_asm_807F8E88].unk106 = arg8;
    if (actor->unk64 & 0x40) {
        D_global_asm_807F8E8A |= 1;
    }
    D_global_asm_807F7F10[D_global_asm_807F8E88].unk100 = D_global_asm_807F8E8A;
    D_global_asm_807F7F10[D_global_asm_807F8E88].unk107 = actor->unk12C;

    func_global_asm_8065D964(&D_global_asm_807F7F10[D_global_asm_807F8E88].unk80[D_global_asm_807444FC][0], -(arg4 * arg10), -arg5, 0, 0);
    func_global_asm_8065D964(&D_global_asm_807F7F10[D_global_asm_807F8E88].unk80[D_global_asm_807444FC][1], arg4, -arg5, arg2 - 1, 0);
    func_global_asm_8065D964(&D_global_asm_807F7F10[D_global_asm_807F8E88].unk80[D_global_asm_807444FC][2], -(arg4 * arg10), arg5, 0, arg3 - 1);
    func_global_asm_8065D964(&D_global_asm_807F7F10[D_global_asm_807F8E88].unk80[D_global_asm_807444FC][3], arg4, arg5, arg2 - 1, arg3 - 1);

    sp48 = actor->floor;
    if ((D_global_asm_807F8E8A & 2) && (actor->unk6A & 2)) {
        if (actor->unkAC <= actor->position.f[1]) {
            if (((actor->unkAC < actor->position.f[1]) ? (actor->position.f[1] - actor->unkAC) : -(actor->position.f[1] - actor->unkAC)) <
                ((actor->floor < actor->position.f[1]) ? (actor->position.f[1] - actor->floor) : -(actor->position.f[1] - actor->floor))) {
                sp48 = actor->unkAC;
            }
        }
    }

    scale = (1.0 - ((actor->position.f[1] - sp48) / arg7));
    if (scale < 0.0) {
        scale = 0.0f;
    }

    guScaleF(sp8C, scale, scale, scale);
    guRotateF(sp4C, ((arg9 * 0x168) / 4095), 0.0f, 1.0f, 0.0f);
    guMtxCatF(sp8C, sp4C, sp8C);
    if (actor->object_properties_bitfield & 2) {
        if (actor->unkDA < 0x3E8) {
            guRotateF(sp4C, -((actor->unkD8 / 4095.0) * 360.0), 0.0f, 1.0f, 0.0f);
            guMtxCatF(sp8C, sp4C, sp8C);
        }
        guRotateF(sp4C, 90.0 - (actor->unkDA / 4095.0) * 360.0, 1.0f, 0.0f, 0.0f);
        guMtxCatF(sp8C, sp4C, sp8C);
        if (actor->unkDA < 0x3E8) {
            guRotateF(sp4C, ((actor->unkD8 / 4095.0) * 360.0), 0.0f, 1.0f, 0.0f);
            guMtxCatF(sp8C, sp4C, sp8C);
        }
    }

    if (actor->unkCC) {
        getBonePosition(actor, actor->unkCC, &sp44, &sp40, &sp3C);
        guTranslateF(sp4C, sp44, actor->floor, sp3C);
    } else {
        guTranslateF(sp4C, actor->position.f[0], sp48, actor->position.f[2]);
    }
    guMtxCatF(sp8C, sp4C, sp8C);
    guMtxF2L(sp8C, &D_global_asm_807F7F10[D_global_asm_807F8E88].mtx[D_global_asm_807444FC]);

    D_global_asm_807F7F10[D_global_asm_807F8E88].unk103 = arg2;
    D_global_asm_807F7F10[D_global_asm_807F8E88].unk104 = arg3;
    D_global_asm_807F7F10[D_global_asm_807F8E88].unk105 = arg6;
    D_global_asm_807F8E88++;
    D_global_asm_807F8E8A = 0;
}

void func_global_asm_8065D964(GlobalASMStruct66 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    arg0->unk0 = arg1;
    arg0->unk2 = 0;
    arg0->unk4 = arg2;
    arg0->unk8 = arg3 << 5;
    arg0->unkA = arg4 << 5;
}

// Displaylist stuff
#if 1 // NMDRAFT func_global_asm_8065D994
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_61AA0/func_global_asm_8065D994.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void *func_global_asm_8065D994(void *arg0, s16 arg1) {
    s32 sp40;
    Struct807F7F10 *temp_s5_122;
    Struct807F7F10 *var_s1_106;
    s32 *temp_v0_128;
    s32 *temp_v0_143;
    s32 *var_s0_118;
    s32 temp_a1_161;
    s32 temp_a1_318;
    s32 temp_a3_203;
    s32 temp_v1_210;
    s32 temp_v1_325;
    s32 var_a2_218;
    s32 var_a2_333;
    s32 var_s4_100;
    s32 var_s6_23;
    s32 var_t0_198;
    s32 var_t0_313;
    s32 var_t2_22;
    s32 var_v0_225;
    s32 var_v0_25;
    s32 var_v0_340;
    s8 temp_t3_36;
    u8 temp_a2_196;
    u8 temp_a2_311;
    u8 temp_v0_164;
    void *temp_s0_176;
    void *temp_s0_180;
    void *temp_s0_188;
    void *temp_s0_197;
    void *temp_s0_252;
    void *temp_s0_263;
    void *temp_s0_286;
    void *temp_s0_294;
    void *temp_s0_303;
    void *temp_s0_312;
    void *temp_s0_367;
    void *temp_s0_377;
    void *temp_s0_403;
    void *temp_s0_414;
    void *temp_s0_424;
    void *temp_s0_55;
    void *temp_s0_65;
    void *temp_s0_67;
    void *temp_s0_72;
    void *temp_s0_80;
    void *temp_s0_88;
    void *var_s0_101;
    void *var_s0_154;
    void *var_s1_35;

    var_t2_22 = 0;
    var_s6_23 = 1;
    var_v0_25 = 0;
    if ((s32) D_global_asm_807F8E88 > 0) {
        var_s1_35 = (0 * 0x20 * 8) + D_global_asm_807F7F10;
loop_2:
        temp_t3_36 = M2C_FIELD(var_s1_35, s8 *, 0x107);
        var_s1_35 += 0x108;
        if (arg1 == temp_t3_36) {
            var_v0_25 = 1;
        }
        if (((u32) var_s1_35 < (u32) &D_global_asm_807F7F10[D_global_asm_807F8E88]) && (var_v0_25 == 0)) {
            goto loop_2;
        }
    }
    if (var_v0_25 == 0) {
        return arg0;
    }
    temp_s0_55 = arg0 + 8;
    M2C_FIELD(arg0, s32 *, 0) = 0xE7000000;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0xE200001C;
    M2C_FIELD(temp_s0_55, s32 *, 4) = 0x504DD8;
    temp_s0_65 = temp_s0_55 + 8;
    temp_s0_67 = temp_s0_65 + 8;
    M2C_FIELD(temp_s0_55, s32 *, 8) = 0xD9000000;
    M2C_FIELD(temp_s0_65, s32 *, 4) = 0;
    temp_s0_72 = temp_s0_67 + 8;
    M2C_FIELD(temp_s0_65, s32 *, 8) = 0xD9FFFFFF;
    M2C_FIELD(temp_s0_67, s32 *, 4) = 0x200405;
    temp_s0_80 = temp_s0_72 + 8;
    M2C_FIELD(temp_s0_67, s32 *, 8) = 0xE3000A01;
    M2C_FIELD(temp_s0_72, s32 *, 4) = 0;
    temp_s0_88 = temp_s0_80 + 8;
    M2C_FIELD(temp_s0_80, s32 *, 4) = -1;
    M2C_FIELD(temp_s0_72, s32 *, 8) = 0xD7000002;
    M2C_FIELD(temp_s0_88, s32 *, 4) = 0xFF2FFFFF;
    M2C_FIELD(temp_s0_80, s32 *, 8) = 0xFC119623;
    var_s4_100 = 0;
    var_s0_101 = temp_s0_88 + 8;
    if ((s32) D_global_asm_807F8E88 > 0) {
        var_s1_106 = D_global_asm_807F7F10;
        arg1 = arg1;
        do {
            if (arg1 == var_s1_106->unk107) {
                var_s0_118 = var_s0_101 + 8;
                M2C_FIELD(var_s0_101, s32 *, 0) = 0xE7000000;
                M2C_FIELD(var_s0_101, s32 *, 4) = 0;
                temp_s5_122 = &D_global_asm_807F7F10[var_s4_100];
                if (var_s6_23 != 0) {
                    temp_v0_128 = var_s0_118;
                    if (var_s1_106->unk100 & 1) {
                        M2C_FIELD(temp_v0_128, s32 *, 4) = 0x504240;
                        var_s0_118 += 8;
                        M2C_FIELD(temp_v0_128, s32 *, 0) = 0xE200001C;
                        var_s6_23 = 0;
                    }
                }
                if (var_s6_23 == 0) {
                    temp_v0_143 = var_s0_118;
                    if (!(var_s1_106->unk100 & 1)) {
                        M2C_FIELD(temp_v0_143, s32 *, 4) = 0x504DD8;
                        var_s0_118 += 8;
                        M2C_FIELD(temp_v0_143, s32 *, 0) = 0xE200001C;
                        var_s6_23 = 1;
                    }
                }
                M2C_FIELD(var_s0_118, s32 *, 0) = 0xFA000000;
                var_s0_154 = var_s0_118 + 8;
                M2C_FIELD(var_s0_118, s32 *, 4) = (s32) var_s1_106->unk106;
                temp_a1_161 = D_global_asm_807F8E90[(u8) var_s1_106->unk102].unk8;
                if (temp_a1_161 != var_t2_22) {
                    temp_v0_164 = var_s1_106->unk105;
                    var_t2_22 = temp_a1_161;
                    switch (temp_v0_164) {          /* irregular */
                    case 0:
                        temp_s0_176 = var_s0_154 + 8;
                        M2C_FIELD(var_s0_154, s32 *, 4) = (s32) (temp_a1_161 + 0x80000000);
                        temp_s0_180 = temp_s0_176 + 8;
                        M2C_FIELD(var_s0_118, s32 *, 8) = 0xFD700000;
                        M2C_FIELD(var_s0_154, s32 *, 8) = 0xF5700000;
                        M2C_FIELD(temp_s0_176, s32 *, 4) = 0x07080200;
                        temp_s0_188 = temp_s0_180 + 8;
                        M2C_FIELD(temp_s0_176, s32 *, 8) = 0xE6000000;
                        M2C_FIELD(temp_s0_180, s32 *, 4) = 0;
                        M2C_FIELD(temp_s0_180, s32 *, 8) = 0xF3000000;
                        temp_a2_196 = (u8) var_s1_106->unk103;
                        temp_s0_197 = temp_s0_188 + 8;
                        var_t0_198 = 0x7FF;
                        temp_a3_203 = ((s32) (((u8) var_s1_106->unk104 * temp_a2_196) + 3) >> 2) - 1;
                        if (temp_a3_203 < 0x7FF) {
                            var_t0_198 = temp_a3_203;
                        }
                        temp_v1_210 = (s32) temp_a2_196 / 16;
                        if (temp_v1_210 <= 0) {
                            var_a2_218 = 1;
                        } else {
                            var_a2_218 = temp_v1_210;
                        }
                        if (temp_v1_210 <= 0) {
                            var_v0_225 = 1;
                        } else {
                            var_v0_225 = temp_v1_210;
                        }
                        M2C_FIELD(temp_s0_188, s32 *, 4) = (s32) ((((s32) (var_a2_218 + 0x7FF) / var_v0_225) & 0xFFF) | 0x07000000 | ((var_t0_198 & 0xFFF) << 0xC));
                        M2C_FIELD(temp_s0_188, s32 *, 8) = 0xE7000000;
                        M2C_FIELD(temp_s0_197, s32 *, 4) = 0;
                        temp_s0_252 = temp_s0_197 + 8;
                        temp_s0_263 = temp_s0_252 + 8;
                        M2C_FIELD(temp_s0_252, s32 *, 4) = 0x80200;
                        M2C_FIELD(temp_s0_197, s32 *, 8) = (s32) (((((s32) (((s32) (u8) var_s1_106->unk103 >> 1) + 7) >> 3) & 0x1FF) << 9) | 0xF5600000);
                        M2C_FIELD(temp_s0_252, s32 *, 8) = 0xF2000000;
                        var_s0_154 = temp_s0_263 + 8;
                        M2C_FIELD(temp_s0_263, s32 *, 4) = (s32) (((((u8) var_s1_106->unk104 - 1) * 4) & 0xFFF) | (((((u8) var_s1_106->unk103 - 1) * 4) & 0xFFF) << 0xC));
                        break;
                    case 1:
                        M2C_FIELD(var_s0_118, s32 *, 8) = 0xFD700000;
                        temp_s0_286 = var_s0_154 + 8;
                        temp_s0_294 = temp_s0_286 + 8;
                        M2C_FIELD(var_s0_154, s32 *, 4) = (s32) (D_global_asm_807F8E90[(u8) var_s1_106->unk102].unk8 + 0x80000000);
                        M2C_FIELD(var_s0_154, s32 *, 8) = 0xF5700000;
                        M2C_FIELD(temp_s0_286, s32 *, 4) = 0x07080200;
                        temp_s0_303 = temp_s0_294 + 8;
                        M2C_FIELD(temp_s0_286, s32 *, 8) = 0xE6000000;
                        M2C_FIELD(temp_s0_294, s32 *, 4) = 0;
                        M2C_FIELD(temp_s0_294, s32 *, 8) = 0xF3000000;
                        temp_a2_311 = (u8) var_s1_106->unk103;
                        temp_s0_312 = temp_s0_303 + 8;
                        var_t0_313 = 0x7FF;
                        temp_a1_318 = ((s32) (((u8) var_s1_106->unk104 * temp_a2_311) + 1) >> 1) - 1;
                        if (temp_a1_318 < 0x7FF) {
                            var_t0_313 = temp_a1_318;
                        }
                        temp_v1_325 = (s32) temp_a2_311 / 8;
                        if (temp_v1_325 <= 0) {
                            var_a2_333 = 1;
                        } else {
                            var_a2_333 = temp_v1_325;
                        }
                        if (temp_v1_325 <= 0) {
                            var_v0_340 = 1;
                        } else {
                            var_v0_340 = temp_v1_325;
                        }
                        M2C_FIELD(temp_s0_303, s32 *, 4) = (s32) ((((s32) (var_a2_333 + 0x7FF) / var_v0_340) & 0xFFF) | 0x07000000 | ((var_t0_313 & 0xFFF) << 0xC));
                        M2C_FIELD(temp_s0_303, s32 *, 8) = 0xE7000000;
                        M2C_FIELD(temp_s0_312, s32 *, 4) = 0;
                        temp_s0_367 = temp_s0_312 + 8;
                        temp_s0_377 = temp_s0_367 + 8;
                        M2C_FIELD(temp_s0_367, s32 *, 4) = 0x80200;
                        M2C_FIELD(temp_s0_312, s32 *, 8) = (s32) (((((s32) ((u8) var_s1_106->unk103 + 7) >> 3) & 0x1FF) << 9) | 0xF5680000);
                        M2C_FIELD(temp_s0_367, s32 *, 8) = 0xF2000000;
                        var_s0_154 = temp_s0_377 + 8;
                        M2C_FIELD(temp_s0_377, s32 *, 4) = (s32) (((((u8) var_s1_106->unk104 - 1) * 4) & 0xFFF) | (((((u8) var_s1_106->unk103 - 1) * 4) & 0xFFF) << 0xC));
                        break;
                    }
                }
                M2C_FIELD(var_s0_154, s32 *, 0) = 0xDA380000;
                sp40 = var_t2_22;
                temp_s0_403 = var_s0_154 + 8;
                M2C_FIELD(var_s0_154, u32 *, 4) = osVirtualToPhysical(&temp_s5_122->mtx[D_global_asm_807444FC]);
                M2C_FIELD(var_s0_154, s32 *, 8) = 0x01004008;
                temp_s0_414 = temp_s0_403 + 8;
                M2C_FIELD(temp_s0_403, u32 *, 4) = osVirtualToPhysical(&temp_s5_122->mtx[D_global_asm_807444FC] + 0x80);
                temp_s0_424 = temp_s0_414 + 8;
                M2C_FIELD(temp_s0_414, s32 *, 4) = 0x406;
                M2C_FIELD(temp_s0_403, s32 *, 8) = 0x06000602;
                M2C_FIELD(temp_s0_424, s32 *, 4) = 0x40;
                M2C_FIELD(temp_s0_414, s32 *, 8) = 0xD8380002;
                var_s0_101 = temp_s0_424 + 8;
            }
            var_s4_100 += 1;
            var_s1_106 += 0x108;
        } while (var_s4_100 < (s32) D_global_asm_807F8E88);
    }
    M2C_FIELD(var_s0_101, s32 *, 0) = 0xE7000000;
    M2C_FIELD(var_s0_101, s32 *, 4) = 0;
    return var_s0_101 + 8;
}
#endif

void func_global_asm_8065E040(s32 arg0) {
    s32 i;
    for (i = 0; i < 100; i++) {
        D_global_asm_807F8EC0[i] = 0;
    }
    D_global_asm_807F9050 = 0;
    D_global_asm_807F9054 = 0;
    D_global_asm_807F905C = 0;
    D_global_asm_807F9060 = 0;
    if (func_global_asm_8065E0CC()) {
        D_global_asm_807F9064 = arg0 + 0x70000;
    } else {
        D_global_asm_807F9064 = arg0;
    }
}

s32 func_global_asm_8065E0CC(void) {
    switch (current_map) {
        case MAP_JAPES_MINECART:
        case MAP_JAPES_ARMY_DILLO:
        case MAP_FUNGI_MINECART:
        case MAP_FUNGI_DOGADON:
        case MAP_CASTLE_MINECART:
        case MAP_CAVES_ARMY_DILLO:
        case MAP_AZTEC_DOGADON:
            return FALSE;
    }
    return TRUE;
}

void func_global_asm_8065E124(void) {
    D_global_asm_807F9058 = 0;
    D_global_asm_807F905A = 0;
}

#if 1 // NMDRAFT func_global_asm_8065E138
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_61AA0/func_global_asm_8065E138.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void *func_global_asm_8065E138(s32 arg0, s32 arg1, s16 arg2, u8 arg3) {
    Struct8065E81C *temp_v0_333;
    Struct8065E81C *temp_v1_320;
    Struct8065E81C *var_t1_30;
    f32 temp_f0_113;
    f32 temp_f0_130;
    f32 temp_f0_147;
    f32 temp_f0_164;
    f32 temp_f0_181;
    f32 temp_f0_198;
    f32 temp_f0_241;
    f32 temp_f0_258;
    f32 temp_f0_275;
    f32 temp_f2_112;
    f32 temp_f2_129;
    f32 temp_f2_146;
    f32 temp_f2_163;
    f32 temp_f2_180;
    f32 temp_f2_197;
    f32 temp_f2_240;
    f32 temp_f2_257;
    f32 temp_f2_274;
    f32 var_f12_119;
    f32 var_f12_136;
    f32 var_f12_153;
    f32 var_f12_170;
    f32 var_f12_187;
    f32 var_f12_204;
    f32 var_f12_247;
    f32 var_f12_264;
    f32 var_f12_281;
    s16 temp_a2_94;
    s32 var_a0_86;
    s32 var_a1_82;
    s32 var_t0_74;
    void *temp_v1_88;
    void *temp_v1_93;
    void *var_v0_92;

    D_global_asm_807F9058 = (s16) D_global_asm_807F9058 + 1;
    var_t1_30 = D_global_asm_807F8EC0[func_global_asm_8065EA98(arg0, arg2, arg3)];
    if (var_t1_30 != NULL) {
loop_2:
        if ((arg0 == var_t1_30->unk29) && (arg2 == var_t1_30->unk24) && (arg3 == var_t1_30->unk28) && (var_t1_30->unk0 == D_global_asm_8076A0B4[arg1]) && (var_t1_30->unk4 == D_global_asm_8076A0B8[arg1])) {
            var_t0_74 = 0;
            if (var_t1_30->unk8 == D_global_asm_8076A0BC[arg1]) {
                var_a1_82 = 0;
                if (arg0 > 0) {
loop_9:
                    var_a1_82 = 1;
                    var_a0_86 = 0;
                    if (arg0 > 0) {
                        temp_v1_88 = var_t1_30 + (var_t0_74 << 6);
                        var_v0_92 = (0 << 6) + D_global_asm_807F78C0;
                        temp_v1_93 = temp_v1_88 + 0x30;
                        temp_a2_94 = M2C_FIELD(temp_v1_93, s16 *, 0x38);
loop_11:
                        var_a0_86 += 1;
                        if (M2C_FIELD(var_v0_92, u8 *, 0x3E) == 1) {
                            if ((M2C_FIELD(var_v0_92, s16 *, 0x38) == temp_a2_94) && (M2C_FIELD(var_v0_92, s16 *, 0x3A) == M2C_FIELD(temp_v1_93, s16 *, 0x3A)) && (M2C_FIELD(var_v0_92, s16 *, 0x3C) == M2C_FIELD(temp_v1_93, s16 *, 0x3C))) {
                                temp_f2_112 = M2C_FIELD(temp_v1_93, f32 *, 0xC);
                                temp_f0_113 = M2C_FIELD(var_v0_92, f32 *, 0xC);
                                if (temp_f2_112 < temp_f0_113) {
                                    var_f12_119 = temp_f0_113 - temp_f2_112;
                                } else {
                                    var_f12_119 = -(temp_f0_113 - temp_f2_112);
                                }
                                if ((f64) var_f12_119 < 0.05) {
                                    temp_f2_129 = M2C_FIELD(temp_v1_93, f32 *, 0x10);
                                    temp_f0_130 = M2C_FIELD(var_v0_92, f32 *, 0x10);
                                    if (temp_f2_129 < temp_f0_130) {
                                        var_f12_136 = temp_f0_130 - temp_f2_129;
                                    } else {
                                        var_f12_136 = -(temp_f0_130 - temp_f2_129);
                                    }
                                    if ((f64) var_f12_136 < 0.05) {
                                        temp_f2_146 = M2C_FIELD(temp_v1_93, f32 *, 0x14);
                                        temp_f0_147 = M2C_FIELD(var_v0_92, f32 *, 0x14);
                                        if (temp_f2_146 < temp_f0_147) {
                                            var_f12_153 = temp_f0_147 - temp_f2_146;
                                        } else {
                                            var_f12_153 = -(temp_f0_147 - temp_f2_146);
                                        }
                                        if ((f64) var_f12_153 < 0.05) {
                                            temp_f2_163 = M2C_FIELD(temp_v1_93, f32 *, 0x2C);
                                            temp_f0_164 = M2C_FIELD(var_v0_92, f32 *, 0x2C);
                                            if (temp_f2_163 < temp_f0_164) {
                                                var_f12_170 = temp_f0_164 - temp_f2_163;
                                            } else {
                                                var_f12_170 = -(temp_f0_164 - temp_f2_163);
                                            }
                                            if ((f64) var_f12_170 < 0.05) {
                                                temp_f2_180 = M2C_FIELD(temp_v1_93, f32 *, 0x30);
                                                temp_f0_181 = M2C_FIELD(var_v0_92, f32 *, 0x30);
                                                if (temp_f2_180 < temp_f0_181) {
                                                    var_f12_187 = temp_f0_181 - temp_f2_180;
                                                } else {
                                                    var_f12_187 = -(temp_f0_181 - temp_f2_180);
                                                }
                                                if ((f64) var_f12_187 < 0.05) {
                                                    temp_f2_197 = M2C_FIELD(temp_v1_93, f32 *, 0x34);
                                                    temp_f0_198 = M2C_FIELD(var_v0_92, f32 *, 0x34);
                                                    if (temp_f2_197 < temp_f0_198) {
                                                        var_f12_204 = temp_f0_198 - temp_f2_197;
                                                    } else {
                                                        var_f12_204 = -(temp_f0_198 - temp_f2_197);
                                                    }
                                                    if (((f64) var_f12_204 < 0.05) && (M2C_FIELD(var_v0_92, f32 *, 0) == M2C_FIELD(temp_v1_88, f32 *, 0x30)) && (M2C_FIELD(var_v0_92, f32 *, 4) == M2C_FIELD(temp_v1_93, f32 *, 4))) {
                                                        goto block_58;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else if ((M2C_FIELD(var_v0_92, s16 *, 0x38) == temp_a2_94) && (M2C_FIELD(var_v0_92, s16 *, 0x3A) == M2C_FIELD(temp_v1_93, s16 *, 0x3A)) && (M2C_FIELD(var_v0_92, s16 *, 0x3C) == M2C_FIELD(temp_v1_93, s16 *, 0x3C))) {
                            temp_f2_240 = M2C_FIELD(temp_v1_93, f32 *, 0x2C);
                            temp_f0_241 = M2C_FIELD(var_v0_92, f32 *, 0x2C);
                            if (temp_f2_240 < temp_f0_241) {
                                var_f12_247 = temp_f0_241 - temp_f2_240;
                            } else {
                                var_f12_247 = -(temp_f0_241 - temp_f2_240);
                            }
                            if ((f64) var_f12_247 < 0.05) {
                                temp_f2_257 = M2C_FIELD(temp_v1_93, f32 *, 0x30);
                                temp_f0_258 = M2C_FIELD(var_v0_92, f32 *, 0x30);
                                if (temp_f2_257 < temp_f0_258) {
                                    var_f12_264 = temp_f0_258 - temp_f2_257;
                                } else {
                                    var_f12_264 = -(temp_f0_258 - temp_f2_257);
                                }
                                if ((f64) var_f12_264 < 0.05) {
                                    temp_f2_274 = M2C_FIELD(temp_v1_93, f32 *, 0x34);
                                    temp_f0_275 = M2C_FIELD(var_v0_92, f32 *, 0x34);
                                    if (temp_f2_274 < temp_f0_275) {
                                        var_f12_281 = temp_f0_275 - temp_f2_274;
                                    } else {
                                        var_f12_281 = -(temp_f0_275 - temp_f2_274);
                                    }
                                    if (((f64) var_f12_281 < 0.05) && (M2C_FIELD(var_v0_92, f32 *, 0x1C) == M2C_FIELD(temp_v1_93, f32 *, 0x1C))) {
block_58:
                                        var_a1_82 = 0;
                                    }
                                }
                            }
                        }
                        var_v0_92 += 0x40;
                        if ((var_a1_82 != 0) && (var_a0_86 < arg0)) {
                            goto loop_11;
                        }
                    }
                    var_t0_74 += 1;
                    if ((var_a1_82 == 0) && (var_t0_74 < arg0)) {
                        goto loop_9;
                    }
                }
                if (var_a1_82 == 0) {
                    var_t1_30->unkC = object_timer;
                    D_global_asm_807F905A = (s16) D_global_asm_807F905A + 1;
                    temp_v1_320 = var_t1_30->unk20;
                    if (temp_v1_320 != NULL) {
                        if (var_t1_30->unk1C == NULL) {
                            D_global_asm_807F9054 = temp_v1_320;
                        }
                        var_t1_30->unk20->unk1C = var_t1_30->unk1C;
                        temp_v0_333 = var_t1_30->unk1C;
                        if (temp_v0_333 != NULL) {
                            temp_v0_333->unk20 = var_t1_30->unk20;
                        }
                        D_global_asm_807F9050->unk20 = var_t1_30;
                        var_t1_30->unk20 = NULL;
                        var_t1_30->unk1C = D_global_asm_807F9050;
                        D_global_asm_807F9050 = var_t1_30;
                    }
                    return (arg0 << 6) + (var_t1_30 + 0x30);
                }
                goto block_71;
            }
        }
block_71:
        var_t1_30 = var_t1_30->unk14;
        if (var_t1_30 == NULL) {
            goto block_72;
        }
        goto loop_2;
    }
block_72:
    return NULL;
}
#endif

extern f32 *D_global_asm_8076A0B4;
extern f32 *D_global_asm_8076A0B8;
extern f32 *D_global_asm_8076A0BC;
extern u8 D_global_asm_807F78C0[];

u8 *func_global_asm_8065E634(u32 arg0, s32 arg1, s16 arg2, u8 arg3, s32 arg4, u8 arg5) {
    Struct8065E81C *prev;
    u32 data_size;
    s32 total_size;
    Struct8065E81C *obj;
    Mtx *data; // Unsure on structure
    Struct8065E81C **slot;

    total_size = (arg0 << 6) + (arg4 * 0x10) + sizeof(Struct8065E81C); // TODO: What does arg4 * 0x10 represent?
    obj = malloc(total_size);
    slot = &D_global_asm_807F8EC0[func_global_asm_8065EA98(arg0, arg2, arg3)];
    prev = *slot;
    *slot = obj;
    obj->unk14 = prev;
    if (prev != NULL) {
        prev->unk18 = obj;
    }
    obj->unk18 = NULL;
    data = (u8 *) (obj + 1);
    obj->unk0 = D_global_asm_8076A0B4[arg1];
    obj->unk4 = D_global_asm_8076A0B8[arg1];
    obj->unk8 = D_global_asm_8076A0BC[arg1];
    obj->unk24 = arg2;
    obj->unk29 = arg0;
    obj->unk28 = arg3;
    memcpy(data, &D_global_asm_807F78C0, arg0 << 6);
    obj->unkC = object_timer;
    obj->unk26 = arg4;
    D_global_asm_807F905C += total_size;
    D_global_asm_807F9060++;
    obj->unk10 = total_size;
    if (arg5 == 0) {
        obj->unk1C = D_global_asm_807F9050;
        if (D_global_asm_807F9050) {
            D_global_asm_807F9050->unk20 = obj;
        }
        obj->unk20 = NULL;
        D_global_asm_807F9050 = obj;
        if (!D_global_asm_807F9054) {
            D_global_asm_807F9054 = obj;
        }
    } else {
        obj->unk20 = D_global_asm_807F9054;
        if (D_global_asm_807F9054) {
            D_global_asm_807F9054->unk1C = obj;
        }
        obj->unk1C = NULL;
        D_global_asm_807F9054 = obj;
        if (!D_global_asm_807F9050) {
            D_global_asm_807F9050 = obj;
        }
    }

    return &data[arg0];
}

extern u32 D_global_asm_807F9064;

u8 func_global_asm_8065E81C(u8 arg0, s16 arg1) {
    Struct8065E81C* var_s0;
    Struct8065E81C* var_s2;
    Struct8065E81C** temp_v1;
    s32 pad[2];
    u8 sp43;

    var_s0 = D_global_asm_807F9054;
    sp43 = FALSE;
    if (arg0) {
        arg1 = 1;
    }

    while (TRUE) {
        if ((arg0 && (D_global_asm_807F9064 >= D_global_asm_807F905C)) || (!var_s0)) {
            break;
        }
        var_s2 = var_s0->unk20;
        if (((!arg0) && (D_global_asm_807F9064 < D_global_asm_807F905C)) || (arg1 < (object_timer - var_s0->unkC))) {
            if (var_s0 == D_global_asm_807F9054) {
                D_global_asm_807F9054 = var_s0->unk20;
            }
            if (var_s0 == D_global_asm_807F9050) {
                D_global_asm_807F9050 = var_s0->unk1C;
            }
            if (var_s0->unk1C) {
                var_s0->unk1C->unk20 = var_s0->unk20;
            }
            if (var_s0->unk20) {
                var_s0->unk20->unk1C = var_s0->unk1C;
            }
            D_global_asm_807F905C -= var_s0->unk10;
            D_global_asm_807F9060--;
            temp_v1 = &D_global_asm_807F8EC0[func_global_asm_8065EA98(var_s0->unk29, var_s0->unk24, var_s0->unk28)];
            if (var_s0 == *temp_v1) {
                *temp_v1 = var_s0->unk14;
                if (var_s0->unk14) {
                    var_s0->unk14->unk18 = NULL;
                }
            } else {
                if (var_s0->unk14) {
                    var_s0->unk14->unk18 = var_s0->unk18;
                }
                if (var_s0->unk18) {
                    var_s0->unk18->unk14 = var_s0->unk14;
                }
            }
            if ((object_timer - var_s0->unkC) > 1) {
                free(var_s0);
                sp43 = TRUE;
            } else {
                func_global_asm_8061134C(var_s0);
            }
        }
        var_s0 = var_s2;
    }
    return sp43;
}

s32 func_global_asm_8065EA44(void) {
    D_global_asm_807F9064 = (D_global_asm_807F9064 * 3) >> 2;
    if (D_global_asm_807F9064 < 0x10000) {
        return 0;
    }
    return func_global_asm_8065E81C(1, 0);
}

s32 func_global_asm_8065EA98(s32 arg0, s16 arg1, u8 arg2) {
    return ((arg1 * 0x10) + (arg0 * 4) + arg2) % 100;
}

void func_global_asm_8065EACC(void) {
    if (D_global_asm_807F9064 != 40000) {
        D_global_asm_807F9068 = D_global_asm_807F9064;
    }
    D_global_asm_807F9064 = 40000;
}

void func_global_asm_8065EAF4(void) {
    D_global_asm_807F9064 = D_global_asm_807F9068;
}
