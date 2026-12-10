#include "common.h"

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

Chunk14* func_global_asm_80630890(Chunk14*, f32, f32, f32, void*);
void func_global_asm_8063B4C0(Chunk14*, u8);
s32 func_global_asm_806545D4(s32, s32, s32, s32, f32, f32, f32, s32, f32 (*)[4], u8 *, void *);
void func_global_asm_80656F14(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, f32 arg7, f32 arg8);
void func_global_asm_80657974(s32 arg0, f32 arg1, f32 arg2, f32 arg3, Struct80657974_arg4 *arg4);

typedef struct global_asm_struct_18 {
    s32 unk0;
    u8 pad4[0x64 - 0x4];
    s32 *unk64;
} GlobalASMStruct18;

void func_global_asm_80650E20(MapGeometryHeader *arg0) {
    s32 size;
    u8 phi_v1;

    D_global_asm_807F6C28 = *(u32*)(arg0->unk64 + (s32)&arg0->unk0);
    if (D_global_asm_807F6C28 >= 2) {
        phi_v1 = D_global_asm_807F6C28;
    } else {
        phi_v1 = 1;
    }
    size = phi_v1 * 4;
    D_global_asm_8076A0B4 = malloc(size);
    D_global_asm_8076A0B8 = malloc(size);
    D_global_asm_8076A0BC = malloc(size);
    D_global_asm_8076A0C0 = malloc(size);
    D_global_asm_8076A0C4 = malloc(size);
    D_global_asm_8076A0C8 = malloc(size);
}

// rodata
#if 1 // NMDRAFT func_global_asm_80650ECC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_80650ECC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_80651904(s32, s32, M2C_UNK *, s32 *, s32, s32); /* extern */
M2C_UNK func_global_asm_80651C2C(s32, void *);      /* extern */
extern s8 D_global_asm_807F7079;
extern M2C_UNK D_global_asm_807F707A;

void func_global_asm_80650ECC(void *arg0) {
    s32 spECC;
    M2C_UNK sp78;
    s32 sp74;
    s32 sp5C;
    void *sp58;
    void *sp54;
    M2C_UNK *var_v0_539;
    Mtx *temp_v0_41;
    f64 var_f10_215;
    f64 var_f18_202;
    f64 var_f6_191;
    s16 var_s6_146;
    s32 *temp_v0_55;
    s32 *temp_v0_77;
    s32 *temp_v1_90;
    s32 temp_a1_307;
    s32 temp_a1_338;
    s32 temp_s1_73;
    s32 temp_s4_274;
    s32 temp_s4_72;
    s32 var_a0_98;
    s32 var_s0_400;
    s32 var_s0_506;
    s32 var_s0_99;
    s32 var_s1_144;
    s32 var_s1_507;
    s32 var_v0_459;
    u8 temp_t0_188;
    u8 temp_t1_211;
    u8 temp_t9_198;
    void *temp_s0_272;
    void *temp_s0_305;
    void *temp_s0_336;
    void *temp_s0_366;
    void *temp_s0_376;
    void *temp_s0_380;
    void *temp_s2_240;
    void *temp_s2_263;
    void *temp_s2_295;
    void *temp_s2_326;
    void *temp_s2_357;
    void *temp_t0_320;
    void *temp_t4_257;
    void *temp_t7_289;
    void *temp_t9_351;
    void *temp_v0_147;
    void *temp_v0_410;
    void *temp_v1_110;
    void *temp_v1_117;
    void *var_s0_384;
    void *var_s2_143;
    void *var_v0_109;
    void *var_v0_253;
    void *var_v0_284;
    void *var_v0_315;
    void *var_v0_346;

    D_global_asm_807F70AC = 0;
    D_global_asm_807F713A = 0;
    D_global_asm_807F70AB = 0;
    if (D_global_asm_807F6C28 != 0) {
        D_global_asm_807F7138 = M2C_FIELD(arg0, s16 *, 0xC);
        temp_v0_41 = malloc(0x40U);
        D_global_asm_807F7074 = temp_v0_41;
        guScale(temp_v0_41, 0.33333334f, 0.33333334f, 0.33333334f);
        temp_v0_55 = arg0 + M2C_FIELD(arg0, s32 *, 0x58);
        D_global_asm_807F70AC = *temp_v0_55;
        D_global_asm_807F70B0 = temp_v0_55 + 4;
        D_global_asm_807F70B4 = arg0 + M2C_FIELD(arg0, s32 *, 0x5C) + 4;
        D_global_asm_807F6C14 = arg0 + M2C_FIELD(arg0, s32 *, 0x60);
        temp_s4_72 = M2C_FIELD(arg0, s32 *, 0x64);
        temp_s1_73 = M2C_FIELD(arg0, s32 *, 0x68);
        spECC = M2C_FIELD(arg0, s32 *, 0x34);
        temp_v0_77 = arg0 + M2C_FIELD(arg0, s32 *, 0x6C);
        D_global_asm_807F6C20 = *temp_v0_77;
        D_global_asm_807F6C1C = temp_v0_77 + 4;
        D_global_asm_807F6C2C = malloc((u32) D_global_asm_807F6C20);
        temp_v1_90 = arg0 + M2C_FIELD(arg0, s32 *, 0x70);
        D_global_asm_807F6C10 = *temp_v1_90;
        D_global_asm_807F6C0C = temp_v1_90 + 4;
        var_a0_98 = 0;
        var_s0_99 = 0;
        if (D_global_asm_807F6C10 > 0) {
            do {
                var_v0_109 = D_global_asm_807F6C0C + var_a0_98;
                temp_v1_110 = M2C_FIELD(var_v0_109, void **, 8);
                if (temp_v1_110 != (void *)-1) {
                    M2C_FIELD(var_v0_109, void **, 8) = (void *) (temp_v1_110 + (arg0 + spECC));
                    var_v0_109 = D_global_asm_807F6C0C + var_a0_98;
                }
                temp_v1_117 = M2C_FIELD(var_v0_109, void **, 0xC);
                if (temp_v1_117 != (void *)-1) {
                    M2C_FIELD(var_v0_109, void **, 0xC) = (void *) (temp_v1_117 + (arg0 + spECC));
                }
                var_s0_99 += 1;
                var_a0_98 += 0x10;
            } while (var_s0_99 < D_global_asm_807F6C10);
        }
        chunk_array_pointer = malloc(D_global_asm_807F6C28 * 0x1C8);
        var_s2_143 = arg0 + temp_s1_73;
        var_s1_144 = 0;
        var_s6_146 = 0;
        if (D_global_asm_807F6C28 > 0) {
            temp_v0_147 = arg0 + temp_s4_72;
            sp54 = temp_v0_147 + 4;
            sp58 = temp_v0_147;
            sp5C = 0;
            do {
                sp74 = 0;
                *(chunk_array_pointer + var_s1_144) = 0;
                M2C_FIELD((chunk_array_pointer + var_s1_144), s8 *, 1) = 0;
                M2C_FIELD((chunk_array_pointer + var_s1_144), s32 *, 0x14) = 0;
                M2C_FIELD((chunk_array_pointer + var_s1_144), s32 *, 0x1C) = 0;
                M2C_FIELD((chunk_array_pointer + var_s1_144), s32 *, 0x24) = 0;
                M2C_FIELD((chunk_array_pointer + var_s1_144), s8 *, 7) = 4;
                chunk_array_pointer->pad54[var_s1_144] = (void *) (M2C_FIELD(var_s2_143, s32 *, 0x2C) + D_global_asm_807F5DE8);
                M2C_FIELD((chunk_array_pointer + var_s1_144), s32 *, 0x58) = (s32) chunk_array_pointer->pad54[var_s1_144];
                temp_t0_188 = M2C_FIELD(var_s2_143, u8 *, 0);
                var_f6_191 = (f64) temp_t0_188;
                if ((s32) temp_t0_188 < 0) {
                    var_f6_191 += 4294967296.0;
                }
                temp_t9_198 = M2C_FIELD(var_s2_143, u8 *, 1);
                var_f18_202 = (f64) temp_t9_198;
                if ((s32) temp_t9_198 < 0) {
                    var_f18_202 += 4294967296.0;
                }
                temp_t1_211 = M2C_FIELD(var_s2_143, u8 *, 2);
                var_f10_215 = (f64) temp_t1_211;
                if ((s32) temp_t1_211 < 0) {
                    var_f10_215 += 4294967296.0;
                }
                func_global_asm_80659DB0((f32) (var_f6_191 / 255.0), (f32) (var_f18_202 / 255.0), (f32) (var_f10_215 / 255.0), var_s6_146);
                func_global_asm_8065996C(var_s6_146);
                temp_s2_240 = var_s2_143 + 0xC;
                M2C_FIELD((chunk_array_pointer + var_s1_144), u8 *, 6) = (u8) M2C_FIELD(var_s2_143, u8 *, 3);
                M2C_FIELD((chunk_array_pointer + var_s1_144), u8 *, 5) = (u8) M2C_FIELD(temp_s2_240, u8 *, -8);
                M2C_FIELD((chunk_array_pointer + var_s1_144), s8 *, 3) = (s8) M2C_FIELD(temp_s2_240, s32 *, -4);
                var_v0_253 = M2C_FIELD(var_s2_143, void **, 0xC);
                if (var_v0_253 != (void *)-1) {
                    temp_t4_257 = var_v0_253 + (arg0 + spECC);
                    M2C_FIELD(var_s2_143, void **, 0xC) = temp_t4_257;
                    var_v0_253 = temp_t4_257;
                }
                temp_s2_263 = temp_s2_240 + 8;
                M2C_FIELD((chunk_array_pointer + var_s1_144), void **, 0x2C) = var_v0_253;
                chunk_array_pointer->pad3C[var_s1_144] = (s32) M2C_FIELD(temp_s2_263, s32 *, -4);
                temp_s0_272 = chunk_array_pointer + var_s1_144;
                temp_s4_274 = chunk_array_pointer->pad3C[var_s1_144];
                if (M2C_FIELD(temp_s0_272, u8 *, 5) == 2) {
                    D_global_asm_807F713A = 1;
                    func_global_asm_80651904(M2C_FIELD(temp_s0_272, s32 *, 0x2C), chunk_array_pointer->pad3C[var_s1_144], &sp78, &sp74, 0, (s32) var_s6_146);
                }
                var_v0_284 = M2C_FIELD(temp_s2_240, void **, 8);
                if (var_v0_284 != (void *)-1) {
                    temp_t7_289 = var_v0_284 + (arg0 + spECC);
                    M2C_FIELD(temp_s2_240, void **, 8) = temp_t7_289;
                    var_v0_284 = temp_t7_289;
                }
                temp_s2_295 = temp_s2_263 + 8;
                M2C_FIELD((chunk_array_pointer + var_s1_144), void **, 0x30) = var_v0_284;
                M2C_FIELD((chunk_array_pointer + var_s1_144), s32 *, 0x40) = (s32) M2C_FIELD(temp_s2_295, s32 *, -4);
                temp_s0_305 = chunk_array_pointer + var_s1_144;
                temp_a1_307 = M2C_FIELD(temp_s0_305, s32 *, 0x40);
                if (M2C_FIELD(temp_s0_305, u8 *, 5) == 2) {
                    func_global_asm_80651904(M2C_FIELD(temp_s0_305, s32 *, 0x30), temp_a1_307, &sp78, &sp74, 1, (s32) var_s6_146);
                }
                var_v0_315 = M2C_FIELD(temp_s2_263, void **, 8);
                if (var_v0_315 != (void *)-1) {
                    temp_t0_320 = var_v0_315 + (arg0 + spECC);
                    M2C_FIELD(temp_s2_263, void **, 8) = temp_t0_320;
                    var_v0_315 = temp_t0_320;
                }
                temp_s2_326 = temp_s2_295 + 8;
                M2C_FIELD((chunk_array_pointer + var_s1_144), void **, 0x34) = var_v0_315;
                M2C_FIELD((chunk_array_pointer + var_s1_144), s32 *, 0x44) = (s32) M2C_FIELD(temp_s2_326, s32 *, -4);
                temp_s0_336 = chunk_array_pointer + var_s1_144;
                temp_a1_338 = M2C_FIELD(temp_s0_336, s32 *, 0x44);
                if (M2C_FIELD(temp_s0_336, u8 *, 5) == 2) {
                    func_global_asm_80651904(M2C_FIELD(temp_s0_336, s32 *, 0x34), temp_a1_338, &sp78, &sp74, 2, (s32) var_s6_146);
                }
                var_v0_346 = M2C_FIELD(temp_s2_295, void **, 8);
                if (var_v0_346 != (void *)-1) {
                    temp_t9_351 = var_v0_346 + (arg0 + spECC);
                    M2C_FIELD(temp_s2_295, void **, 8) = temp_t9_351;
                    var_v0_346 = temp_t9_351;
                }
                temp_s2_357 = temp_s2_326 + 8;
                M2C_FIELD((chunk_array_pointer + var_s1_144), void **, 0x38) = var_v0_346;
                M2C_FIELD((chunk_array_pointer + var_s1_144), s32 *, 0x48) = (s32) M2C_FIELD(temp_s2_357, s32 *, -4);
                temp_s0_366 = chunk_array_pointer + var_s1_144;
                M2C_FIELD(temp_s0_366, s32 *, 8) = (s32) (M2C_FIELD(temp_s0_366, s32 *, 0x2C) + (((u32) (temp_s4_274 + temp_a1_307 + temp_a1_338 + M2C_FIELD(temp_s0_366, s32 *, 0x48)) >> 3) * 8));
                temp_s0_376 = chunk_array_pointer + var_s1_144;
                M2C_FIELD(temp_s0_376, s32 *, 0xC) = (s32) M2C_FIELD(temp_s0_376, s32 *, 0x2C);
                temp_s0_380 = chunk_array_pointer + var_s1_144;
                M2C_FIELD(temp_s0_380, s32 *, 0x10) = (s32) M2C_FIELD(temp_s0_380, s32 *, 8);
                var_s0_384 = chunk_array_pointer + var_s1_144;
                if (M2C_FIELD(var_s0_384, u8 *, 5) == 2) {
                    func_global_asm_80651904(M2C_FIELD(var_s0_384, s32 *, 0x38), M2C_FIELD(var_s0_384, s32 *, 0x48), &sp78, &sp74, 3, (s32) var_s6_146);
                    var_s0_384 = chunk_array_pointer + var_s1_144;
                }
                var_s2_143 = temp_s2_357 + 8;
                M2C_FIELD(var_s0_384, s32 *, 0x5C) = (s32) M2C_FIELD(temp_s2_357, s32 *, 4);
                var_s0_400 = 0;
                M2C_FIELD((chunk_array_pointer + var_s1_144), s32 *, 0x60) = 0;
                M2C_FIELD((chunk_array_pointer + var_s1_144), s32 *, 0x64) = 0;
                temp_v0_410 = sp54 + sp5C;
                M2C_FIELD((chunk_array_pointer + var_s1_144), void **, 0x78) = (void *) (M2C_FIELD(temp_v0_410, s32 *, 0) + sp58);
                M2C_FIELD((chunk_array_pointer + var_s1_144), void **, 0x7C) = (void *) (M2C_FIELD(temp_v0_410, s32 *, 0xC) + sp58);
                M2C_FIELD((chunk_array_pointer + var_s1_144), s16 *, 0x80) = (s16) M2C_FIELD(temp_v0_410, s16 *, 4);
                M2C_FIELD((chunk_array_pointer + var_s1_144), s16 *, 0x82) = (s16) M2C_FIELD(temp_v0_410, s16 *, 6);
                M2C_FIELD((chunk_array_pointer + var_s1_144), s16 *, 0x84) = (s16) M2C_FIELD(temp_v0_410, s16 *, 8);
                M2C_FIELD((chunk_array_pointer + var_s1_144), s16 *, 0x86) = (s16) M2C_FIELD(temp_v0_410, s16 *, 0xA);
                chunk_array_pointer->pad28[var_s1_144] = -1;
                if (sp74 != 0) {
                    M2C_FIELD((chunk_array_pointer + var_s1_144), void **, 0x4C) = malloc(sp74 * 0x24);
                    memcpy(M2C_FIELD((chunk_array_pointer + var_s1_144), void **, 0x4C), &sp78, sp74 * 0x24);
                    var_v0_459 = 0;
                    if (sp74 > 0) {
                        do {
                            var_s0_400 += 1;
                            M2C_FIELD((M2C_FIELD((chunk_array_pointer + var_s1_144), s32 *, 0x4C) + var_v0_459), s8 *, 2) = 0xFF;
                            var_v0_459 += 0x24;
                        } while (var_s0_400 < sp74);
                    }
                }
                M2C_FIELD((chunk_array_pointer + var_s1_144), s32 *, 0x50) = sp74;
                var_s6_146 += 1;
                sp5C += 0xC;
                var_s1_144 += 0x1C8;
            } while (var_s6_146 < D_global_asm_807F6C28);
        }
        D_global_asm_807F6C24 = malloc(((s32) D_global_asm_807F6C20 / 2) * 0x30);
        var_s0_506 = 0;
        var_s1_507 = 0;
        if (((s32) D_global_asm_807F6C20 / 2) > 0) {
            do {
                func_global_asm_80651C2C(var_s0_506, var_s1_507 + D_global_asm_807F6C24);
                var_s0_506 += 1;
                var_s1_507 += 0x30;
            } while (var_s0_506 < ((s32) D_global_asm_807F6C20 / 2));
        }
        var_v0_539 = &D_global_asm_807F707A;
        D_global_asm_807F7079 = 1;
        D_global_asm_807F7079 = 1;
        do {
            var_v0_539 += 4;
            M2C_FIELD(var_v0_539, s8 *, -4) = 1;
            M2C_FIELD(var_v0_539, s8 *, -3) = 1;
            M2C_FIELD(var_v0_539, s8 *, -2) = 1;
            M2C_FIELD(var_v0_539, s8 *, -1) = 1;
        } while (var_v0_539 != &D_global_asm_807F70AA);
        D_global_asm_807F70AA = 0;
        return;
    }
    chunk_array_pointer = NULL;
}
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

void func_global_asm_80651708(s32 arg0) {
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


#if 1 // NMDRAFT func_global_asm_80651904
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_80651904.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80651904(void *arg0, s32 arg1, s32 arg2, s32 *arg3, u8 arg4, s32 arg5) {
    Struct807F70B0 *var_s2_57;
    s16 *var_s2_40;
    s32 temp_s1_28;
    s32 temp_s5_36;
    s32 temp_s6_38;
    s32 temp_t4_32;
    s32 var_a1_0;
    s32 var_s0_23;
    s32 var_s3_34;
    s32 var_s4_35;
    s32 var_t5_22;
    void *temp_t4_136;
    void *var_a0_0;

    var_a0_0 = arg0;
    var_a1_0 = arg1;
    if (var_a1_0 != 0) {
        do {
            var_t5_22 = 0;
            var_s0_23 = 0;
            var_a1_0 -= 8;
            if (((u32) M2C_FIELD(var_a0_0, u32 *, 0) >> 0x18) == 0) {
                temp_s1_28 = *arg3;
                temp_t4_32 = M2C_FIELD(var_a0_0, s32 *, 4);
                var_s3_34 = 0;
                var_s4_35 = 0;
                temp_s5_36 = arg4 * 4;
                temp_s6_38 = arg4 * 2;
                if (temp_s1_28 > 0) {
                    var_s2_40 = arg2 + (0 << 5);
loop_5:
                    if (temp_t4_32 == *var_s2_40) {
                        var_s0_23 = 1;
                    } else {
                        var_t5_22 += 1;
                        var_s2_40 += 0x24;
                    }
                    if ((var_t5_22 < temp_s1_28) && (var_s0_23 == 0)) {
                        goto loop_5;
                    }
                }
                var_s2_57 = D_global_asm_807F70B0;
                do {
                    if (temp_t4_32 == var_s2_57->unk2) {
                        var_s4_35 = 1;
                    } else {
                        var_s3_34 += 1;
                        var_s2_57 += 0x1C;
                    }
                } while (var_s4_35 == 0);
                if (var_s0_23 == 0) {
                    *(arg2 + (temp_s1_28 * 0x24)) = (s16) temp_t4_32;
                    M2C_FIELD((arg2 + (*arg3 * 0x24)), s32 *, 4) = -1;
                    M2C_FIELD((arg2 + (*arg3 * 0x24)), s32 *, 8) = -1;
                    M2C_FIELD((arg2 + (*arg3 * 0x24)), s32 *, 0xC) = -1;
                    M2C_FIELD((arg2 + (*arg3 * 0x24)), s32 *, 0x10) = -1;
                    M2C_FIELD((arg2 + (*arg3 * 0x24) + temp_s5_36), void **, 4) = (void *) (var_a0_0 + 8);
                    M2C_FIELD((arg2 + (*arg3 * 0x24) + temp_s5_36), s32 *, 0x14) = (s32) ((M2C_FIELD((&D_global_asm_807F70B0[var_s3_34] + temp_s6_38), s16 *, 8) * 0x10) + chunk_array_pointer[arg5].unk58);
                    *arg3 += 1;
                } else {
                    temp_t4_136 = arg2 + (var_t5_22 * 0x24) + temp_s5_36;
                    M2C_FIELD(temp_t4_136, void **, 4) = (void *) (var_a0_0 + 8);
                    M2C_FIELD(temp_t4_136, s32 *, 0x14) = (s32) ((M2C_FIELD((&D_global_asm_807F70B0[var_s3_34] + temp_s6_38), s16 *, 8) * 0x10) + chunk_array_pointer[arg5].unk58);
                }
            }
            var_a0_0 += 8;
        } while (var_a1_0 != 0);
    }
}
#endif

// TODO: Any more cleanup possible?
u8 func_global_asm_80651B64(s16 arg0) {
    s32 phi_v1;
    s32 phi_v0;

    phi_v1 = (arg0 + 1) != 0;
    if (phi_v1) {
        phi_v0 = chunk_array_pointer[arg0].unk3 ? TRUE : FALSE;
        phi_v1 = phi_v0 != 0;
    }
    return phi_v1;
}

void func_global_asm_80651BC0(s16 arg0, u8 arg1) {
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

void func_global_asm_80651BE0(s16 arg0, u8 arg1, u8 arg2) {
    D_global_asm_807F6C1C[arg0 * 2 + arg1].unk9 = arg2;
}

// 64 bit stuff
#if 1 // NMDRAFT func_global_asm_80651C2C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_80651C2C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80651C2C(s32 arg0, void *arg1) {
    u32 sp9C;
    s32 sp98;
    u32 sp94;
    s32 sp90;
    u32 sp8C;
    s32 sp88;
    u32 sp84;
    s32 sp80;
    u32 sp7C;
    s32 sp78;
    u32 sp74;
    s32 sp70;
    u32 sp6C;
    s32 sp68;
    u32 sp64;
    s32 sp60;
    u32 sp5C;
    s32 sp58;
    u32 sp54;
    s32 sp50;
    f32 sp48;
    f32 sp44;
    u32 sp3C;
    s32 sp38;
    u32 sp34;
    s32 sp30;
    s32 sp2C;
    u32 sp24;
    s32 sp20;
    Struct807F6C14 *temp_a2_10;
    f32 temp_f0_194;
    s32 temp_a2_156;
    s32 temp_a2_168;
    s32 temp_a2_177;
    s32 temp_t0_199;
    s32 temp_t0_224;
    s32 temp_t0_248;
    s32 temp_v0_65;
    s64 temp_ret_154;
    s64 temp_ret_15;
    s64 temp_ret_25;
    s64 temp_ret_35;
    s64 temp_ret_45;
    s64 temp_ret_55;
    s64 temp_ret_65;
    u32 temp_a1_189;
    u32 temp_a3_157;
    u32 temp_a3_167;
    u32 temp_a3_176;
    u32 temp_t3_200;
    u32 temp_t3_225;
    u32 temp_t3_249;
    u32 temp_t7_186;
    u32 temp_v1_119;
    u32 temp_v1_65;
    u32 temp_v1_79;
    u32 temp_v1_99;
    u64 temp_ret_112;
    u64 temp_ret_119;
    u64 temp_ret_163;
    u64 temp_ret_172;
    u64 temp_ret_181;
    u64 temp_ret_72;
    u64 temp_ret_79;
    u64 temp_ret_92;
    u64 temp_ret_99;
    void *temp_a2_145;
    void *temp_a2_22;
    void *temp_a2_32;
    void *temp_a2_42;
    void *temp_a2_52;
    void *temp_a2_62;

    temp_a2_10 = &D_global_asm_807F6C14[arg0];
    sp2C = arg0 * 0x30;
    temp_ret_15 = __f_to_ll(temp_a2_10->unk0[0] - temp_a2_10->unk0[1]);
    sp88 = temp_ret_15;
    sp8C = (u32) (u64) temp_ret_15;
    temp_a2_22 = D_global_asm_807F6C14 + sp2C;
    temp_ret_25 = __f_to_ll(M2C_FIELD(temp_a2_22, f32 *, 0x10) - M2C_FIELD(temp_a2_22, f32 *, 0x14));
    sp90 = temp_ret_25;
    sp94 = (u32) (u64) temp_ret_25;
    temp_a2_32 = D_global_asm_807F6C14 + sp2C;
    temp_ret_35 = __f_to_ll(M2C_FIELD(temp_a2_32, f32 *, 0x20) - M2C_FIELD(temp_a2_32, f32 *, 0x24));
    sp98 = temp_ret_35;
    sp9C = (u32) (u64) temp_ret_35;
    temp_a2_42 = D_global_asm_807F6C14 + sp2C;
    temp_ret_45 = __f_to_ll(M2C_FIELD(temp_a2_42, f32 *, 0) - M2C_FIELD(temp_a2_42, f32 *, 8));
    sp70 = temp_ret_45;
    sp74 = (u32) (u64) temp_ret_45;
    temp_a2_52 = D_global_asm_807F6C14 + sp2C;
    temp_ret_55 = __f_to_ll(M2C_FIELD(temp_a2_52, f32 *, 0x10) - M2C_FIELD(temp_a2_52, f32 *, 0x18));
    sp78 = temp_ret_55;
    sp7C = (u32) (u64) temp_ret_55;
    temp_a2_62 = D_global_asm_807F6C14 + sp2C;
    temp_ret_65 = __f_to_ll(M2C_FIELD(temp_a2_62, f32 *, 0x20) - M2C_FIELD(temp_a2_62, f32 *, 0x28));
    temp_v0_65 = temp_ret_65;
    temp_v1_65 = (u32) (u64) temp_ret_65;
    sp80 = temp_v0_65;
    sp84 = temp_v1_65;
    temp_ret_72 = __ll_mul(/* u64+0x0 */ sp90, /* u64+0x4 */ sp94, /* u64+0x0 */ temp_v0_65, /* u64+0x4 */ temp_v1_65);
    sp50 = temp_ret_72;
    sp54 = (u32) temp_ret_72;
    temp_ret_79 = __ll_mul(/* u64+0x0 */ sp98, /* u64+0x4 */ sp9C, /* u64+0x0 */ sp78, /* u64+0x4 */ sp7C);
    temp_v1_79 = (u32) temp_ret_79;
    M2C_FIELD(arg1, u32 *, 4) = (u32) (sp54 - temp_v1_79);
    M2C_FIELD(arg1, s32 *, 0) = (s32) ((sp50 - temp_ret_79) - (sp54 < temp_v1_79));
    temp_ret_92 = __ll_mul(/* u64+0x0 */ sp98, /* u64+0x4 */ sp9C, /* u64+0x0 */ sp70, /* u64+0x4 */ sp74);
    sp50 = temp_ret_92;
    sp54 = (u32) temp_ret_92;
    temp_ret_99 = __ll_mul(/* u64+0x0 */ sp88, /* u64+0x4 */ sp8C, /* u64+0x0 */ sp80, /* u64+0x4 */ sp84);
    temp_v1_99 = (u32) temp_ret_99;
    M2C_FIELD(arg1, u32 *, 0xC) = (u32) (sp54 - temp_v1_99);
    M2C_FIELD(arg1, s32 *, 8) = (s32) ((sp50 - temp_ret_99) - (sp54 < temp_v1_99));
    temp_ret_112 = __ll_mul(/* u64+0x0 */ sp88, /* u64+0x4 */ sp8C, /* u64+0x0 */ sp78, /* u64+0x4 */ sp7C);
    sp50 = temp_ret_112;
    sp54 = (u32) temp_ret_112;
    temp_ret_119 = __ll_mul(/* u64+0x0 */ sp90, /* u64+0x4 */ sp94, /* u64+0x0 */ sp70, /* u64+0x4 */ sp74);
    temp_v1_119 = (u32) temp_ret_119;
    M2C_FIELD(arg1, u32 *, 0x14) = (u32) (sp54 - temp_v1_119);
    M2C_FIELD(arg1, s32 *, 0x10) = (s32) ((sp50 - temp_ret_119) - (sp54 < temp_v1_119));
    sp44 = __ll_to_f(/* s64+0x0 */ M2C_FIELD(arg1, s32 *, 8), /* s64+0x4 */ M2C_FIELD(arg1, u32 *, 0xC));
    sp48 = __ll_to_f(/* s64+0x0 */ M2C_FIELD(arg1, s32 *, 0), /* s64+0x4 */ M2C_FIELD(arg1, u32 *, 4));
    temp_a2_145 = D_global_asm_807F6C14 + sp2C;
    temp_ret_154 = __f_to_ll(-((M2C_FIELD(temp_a2_145, f32 *, 0x24) * __ll_to_f(/* s64+0x0 */ M2C_FIELD(arg1, s32 *, 0x10), /* s64+0x4 */ M2C_FIELD(arg1, u32 *, 0x14))) + ((sp48 * M2C_FIELD(temp_a2_145, f32 *, 4)) + (sp44 * M2C_FIELD(temp_a2_145, f32 *, 0x14)))));
    temp_a2_156 = M2C_FIELD(arg1, s32 *, 8);
    temp_a3_157 = M2C_FIELD(arg1, u32 *, 0xC);
    M2C_FIELD(arg1, s32 *, 0x18) = temp_ret_154;
    M2C_FIELD(arg1, u32 *, 0x1C) = (u32) (u64) temp_ret_154;
    sp20 = temp_a2_156;
    sp24 = temp_a3_157;
    temp_ret_163 = __ll_mul(/* u64+0x0 */ temp_a2_156, /* u64+0x4 */ temp_a3_157, /* u64+0x0 */ temp_a2_156, /* u64+0x4 */ temp_a3_157);
    sp30 = temp_ret_163;
    sp34 = (u32) temp_ret_163;
    temp_a3_167 = M2C_FIELD(arg1, u32 *, 4);
    temp_a2_168 = M2C_FIELD(arg1, s32 *, 0);
    sp24 = temp_a3_167;
    sp20 = temp_a2_168;
    temp_ret_172 = __ll_mul(/* u64+0x0 */ temp_a2_168, /* u64+0x4 */ temp_a3_167, /* u64+0x0 */ temp_a2_168, /* u64+0x4 */ temp_a3_167);
    sp38 = temp_ret_172;
    sp3C = (u32) temp_ret_172;
    temp_a3_176 = M2C_FIELD(arg1, u32 *, 0x14);
    temp_a2_177 = M2C_FIELD(arg1, s32 *, 0x10);
    sp24 = temp_a3_176;
    sp20 = temp_a2_177;
    temp_ret_181 = __ll_mul(/* u64+0x0 */ temp_a2_177, /* u64+0x4 */ temp_a3_176, /* u64+0x0 */ temp_a2_177, /* u64+0x4 */ temp_a3_176);
    temp_t7_186 = (u32) temp_ret_181 + sp3C;
    temp_a1_189 = temp_t7_186 + sp34;
    temp_f0_194 = __ll_to_f(/* s64+0x0 */ ((temp_a1_189 < sp34) + ((temp_t7_186 < sp3C) + temp_ret_181 + sp38) + sp30), /* s64+0x4 */ temp_a1_189);
    M2C_FIELD(arg1, f32 *, 0x24) = temp_f0_194;
    temp_t0_199 = M2C_FIELD(arg1, s32 *, 0);
    temp_t3_200 = M2C_FIELD(arg1, u32 *, 4);
    M2C_FIELD(arg1, f32 *, 0x20) = sqrtf(temp_f0_194);
    sp20 = temp_t0_199;
    sp24 = temp_t3_200;
    if (temp_t0_199 >= 0) {
        if (temp_t0_199 <= 0) {

        }
        sp68 = temp_t0_199;
        sp6C = temp_t3_200;
    } else {
        sp6C = 0 - sp24;
        sp68 = (0 - sp20) - (sp24 > 0U);
    }
    temp_t0_224 = M2C_FIELD(arg1, s32 *, 8);
    temp_t3_225 = M2C_FIELD(arg1, u32 *, 0xC);
    sp20 = temp_t0_224;
    sp24 = temp_t3_225;
    if (temp_t0_224 >= 0) {
        if (temp_t0_224 <= 0) {

        }
        sp60 = temp_t0_224;
        sp64 = temp_t3_225;
    } else {
        sp64 = 0 - sp24;
        sp60 = (0 - sp20) - (sp24 > 0U);
    }
    temp_t0_248 = M2C_FIELD(arg1, s32 *, 0x10);
    temp_t3_249 = M2C_FIELD(arg1, u32 *, 0x14);
    sp20 = temp_t0_248;
    sp24 = temp_t3_249;
    if (temp_t0_248 >= 0) {
        if (temp_t0_248 <= 0) {

        }
        sp58 = temp_t0_248;
        sp5C = temp_t3_249;
    } else {
        sp5C = 0 - sp24;
        sp58 = (0 - sp20) - (sp24 > 0U);
    }
    if ((sp58 >= sp68) && ((sp68 < sp58) || (sp5C >= sp6C)) && (sp58 >= sp60) && ((sp60 < sp58) || (sp5C >= sp64))) {
        M2C_FIELD(arg1, s8 *, 0x28) = 0;
    }
    if ((sp60 >= sp68) && ((sp68 < sp60) || (sp64 >= sp6C)) && (sp60 >= sp58) && ((sp58 < sp60) || (sp64 >= sp5C))) {
        M2C_FIELD(arg1, s8 *, 0x28) = 1;
    }
    if ((sp68 >= sp60) && ((sp60 < sp68) || (sp6C >= sp64)) && (sp68 >= sp58) && ((sp58 < sp68) || (sp6C >= sp5C))) {
        M2C_FIELD(arg1, s8 *, 0x28) = 2;
    }
}
#endif

void func_global_asm_8065214C(void) {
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

void func_global_asm_806521F8(void) {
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

s32 func_global_asm_806522CC(s16 arg0, s16 arg1, s16 arg2) {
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

void func_global_asm_80652374(Struct80652374_arg0 *arg0) {
    u8 temp_v1;
    Chunk14 **sp40;

    arg0->unk20 = func_global_asm_806531B8(arg0->unk4, arg0->unk8, arg0->unkC, arg0->unk20);
    temp_v1 = func_global_asm_80630324(arg0->unk24, arg0->unk0);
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
    *sp40 = func_global_asm_806303C4(*sp40, arg0->unk24, arg0->unk0, arg0->unk4, arg0->unk8, arg0->unkC, arg0->unk1C, arg0->unk1E, arg0->unk22, arg0->unk20, 0);
}

void func_global_asm_806524A0(PropModel *arg0, u8 arg1) {
    u8 sp4F;
    s32 i;

    sp4F = 0;
    // TODO: While loop better for this? Multi condition in for loop is odd
    for (i = 0; i < D_global_asm_807F6C28 && !sp4F; i++) {
        func_global_asm_806307CC(chunk_array_pointer[i].unk14, arg0, 0, arg1, &sp4F);
        if (sp4F == 0) {
            func_global_asm_806307CC(chunk_array_pointer[i].unk1C, arg0, 0, arg1, &sp4F);
        }
    }
}

u8 func_global_asm_80652594(PropModel *arg0, s16 *arg1, u8 arg2) {
    u8 sp4F;
    s32 i;

    sp4F = 0;
    i = 0;
    while (i < D_global_asm_807F6C28 && (!sp4F || arg2)) {
        chunk_array_pointer[i].unk14 = func_global_asm_80630588(chunk_array_pointer[i].unk14, arg0, 0, &sp4F);
        if (sp4F) {
            *arg1 = i;
        }
        if (!sp4F || arg2) {
            chunk_array_pointer[i].unk1C = func_global_asm_80630588(chunk_array_pointer[i].unk1C, arg0, 0, &sp4F);
            if (sp4F) {
                *arg1 = i;
            }
        }
        i++;
    }
    return sp4F;
}

void func_global_asm_806526E0(u8 arg0) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if ((chunk_array_pointer[i].loaded == 1) || (arg0 != 0)) {
            func_global_asm_806307AC(chunk_array_pointer[i].unk14);
            func_global_asm_806307AC(chunk_array_pointer[i].unk1C);
        }
    }
}

void func_global_asm_80652790(u8 arg0) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if (chunk_array_pointer[i].loaded == 1 || (arg0 != 0)) {
            chunk_array_pointer[i].unk14 = func_global_asm_8063070C(chunk_array_pointer[i].unk14);
            chunk_array_pointer[i].unk1C = func_global_asm_8063070C(chunk_array_pointer[i].unk1C);
        }
    }
}

void func_global_asm_80652858(f32 arg0, f32 arg1, f32 arg2, u8 arg3) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if (chunk_array_pointer[i].loaded == 1 || (arg3 != 0)) {
            chunk_array_pointer[i].unk14 = func_global_asm_80630890(chunk_array_pointer[i].unk14, arg0, arg1, arg2, &chunk_array_pointer[i].unk18);
            chunk_array_pointer[i].unk1C = func_global_asm_80630890(chunk_array_pointer[i].unk1C, arg0, arg1, arg2, &chunk_array_pointer[i].unk20);
        }
    }
}

void func_global_asm_8065297C(void) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C28; i++) {
        func_global_asm_806323C0(chunk_array_pointer[i].unk14);
        func_global_asm_806323C0(chunk_array_pointer[i].unk1C);
    }
}

void func_global_asm_80652A08(f32 arg0, f32 arg1, f32 arg2, u8 arg3) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if (chunk_array_pointer[i].loaded == 1 || (arg3 != 0)) {
            if (chunk_array_pointer[i].unk6 != 0) {
                chunk_array_pointer[i].unk24 = 0;
            } else {
                chunk_array_pointer[i].unk24 = func_global_asm_8063A38C(chunk_array_pointer[i].unk14, chunk_array_pointer[i].unk1C, arg0, arg1, arg2);
            }
        }
    }
}

void func_global_asm_80652B04(void) {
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
            func_global_asm_8063B4C0(current, phi_s2);
            current = next;
        }
    }
}

u8 func_global_asm_80652BC8(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    Chunk14 *phi_s0;
    s16 temp_f8;
    s16 temp_f16;
    u8 phi_s1;
    u8 sp6E;
    s32 i;

    phi_s1 = 0;
    sp6E = func_global_asm_80630324(1, NULL);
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
                        phi_s1 |= func_global_asm_80668E9C(arg0, phi_s0->unk1E, arg1, arg2, arg3, arg4);
                    }
                    phi_s0 = phi_s0->next;
                }
            }
        }
    }
    return phi_s1;
}

s32 func_global_asm_80652DB4(f32 arg0, f32 arg1, f32 arg2) {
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
    temp_v0 = func_global_asm_806531B8(arg0, new_var2, arg2, 0);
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

u8 func_global_asm_80652E58(s16 arg0) {
    if (D_global_asm_807F6C28 == 0) {
        return 0xFF;
    }
    return chunk_array_pointer[arg0].unk1 ? TRUE : FALSE;
}

u8 func_global_asm_80652EBC(s16 arg0) {
    if (D_global_asm_807F6C28 == 0) {
        return 0xFF;
    }
    return chunk_array_pointer[arg0].loaded == 1 ? TRUE : FALSE;
}

u8 func_global_asm_80652F24(s16 arg0, s16 arg1) {
    if (D_global_asm_807F6C28 == 0) {
        return TRUE;
    }
    return (chunk_array_pointer[arg1].unk1 & (1 << arg0)) ? TRUE : FALSE;
}

s16 func_global_asm_80652F9C(f32 arg0, f32 arg1, f32 arg2, s16 arg3) {
    s16 sp26;
    func_global_asm_80652FDC(arg0, arg1, arg2, arg3, -1, &sp26);
    return sp26;
}

// fiddly
#if 1 // NMDRAFT func_global_asm_80652FDC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_80652FDC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80652FDC(f32 arg0, f32 arg1, f32 arg2, s16 arg3, s16 arg4, s16 *arg5) {
    Struct807F70B4 *temp_v0_45;
    s16 temp_v1_40;
    s32 var_s0_27;
    s32 var_s1_24;
    void *temp_v0_33;

    var_s1_24 = 0;
    if (D_global_asm_807F70AC > 0) {
        var_s0_27 = 0;
        do {
            temp_v0_33 = D_global_asm_807F70B0 + var_s0_27;
            if ((arg3 == M2C_FIELD(temp_v0_33, s16 *, 0)) && (arg4 == M2C_FIELD(temp_v0_33, s16 *, 4))) {
                temp_v1_40 = M2C_FIELD(temp_v0_33, s16 *, 2);
                temp_v0_45 = &D_global_asm_807F70B4[temp_v1_40];
                if (((f32) temp_v0_45->unk0 <= arg0) && (arg0 <= (f32) temp_v0_45->unk6) && ((f32) temp_v0_45->unk2 <= arg1) && (arg1 <= (f32) temp_v0_45->unk8) && ((f32) temp_v0_45->unk4 <= arg2) && (arg2 <= (f32) temp_v0_45->unkA)) {
                    *arg5 = temp_v1_40;
                    func_global_asm_80652FDC(arg0, arg1, arg2, arg3, (s16) (s32) temp_v1_40, arg5);
                }
            }
            var_s1_24 += 1;
            var_s0_27 += 0x1C;
        } while (var_s1_24 < D_global_asm_807F70AC);
    }
}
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
void func_global_asm_80652FDC(f32 arg0, f32 arg1, f32 arg2, s16 arg3, s16 arg4, s16 *arg5) {
    s32 i;
    Struct807F70B4 *temp_v0_2;
    s16 temp_v1;

    for (i = 0; i < D_global_asm_807F70AC; i++) {
        if ((arg3 == D_global_asm_807F70B0[i].unk0) && (arg4 == D_global_asm_807F70B0[i].unk4)) {
            temp_v1 = D_global_asm_807F70B0[i].unk2;
            temp_v0_2 = &D_807F70B4[temp_v1];
            if ((temp_v0_2->unk0 <= arg0) && (arg0 <= temp_v0_2->unk6) && (temp_v0_2->unk2 <= arg1) && (arg1 <= temp_v0_2->unk8) && (temp_v0_2->unk4 <= arg2) && (arg2 <= temp_v0_2->unkA)) {
                *arg5 = temp_v1;
                func_global_asm_80652FDC(arg0, arg1, arg2, arg3, temp_v1, arg5);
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

s16 func_global_asm_806531B8(f32 x, f32 y, f32 z, s16 chunk) {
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
    if (func_global_asm_806534E0(x, y, z, chunk, &sp207, &sp200)) {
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
            if (func_global_asm_806534E0(x, y, z, i, &sp207, &sp200)) {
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
        if (func_global_asm_806533C4(var_f20, sp70[i].y, y)) {
            var_f20 = sp70[i].y;
            var_s3 = sp70[i].chunk;
        }
    }
    return var_s3;
}

s32 func_global_asm_806533C4(f32 arg0, f32 arg1, f32 arg2) {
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

s32 func_global_asm_806534E0(f32 arg0, f32 arg1, f32 arg2, s16 chunkIndex, s8 *arg4, f32 *arg5) {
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
        if (func_global_asm_80653684(phi_s0, arg0, arg2) && func_global_asm_80653804(phi_s0, arg0, arg2)) {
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
s32 func_global_asm_80653684(Chunk78_7C *arg0, f32 arg1, f32 arg2) {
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

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80653804)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_80653804.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
u8 func_global_asm_80653804(Chunk78_7C *arg0, f32 arg1, f32 arg2) {
    f64 spA0;
    f64 sp98;
    f64 sp90;
    f64 sp88;
    f64 sp38;
    f64 temp_f12_40;
    f64 temp_f22_44;
    f64 temp_f24_47;
    f64 temp_f26_29;
    f64 temp_f28_46;
    f64 temp_f30_37;
    f64 var_f0_58;
    f64 var_f12_45;
    f64 var_f14_33;
    f64 var_f16_48;
    f64 var_f18_35;
    f64 var_f20_66;
    f64 var_f2_60;
    s16 temp_a1_11;
    s16 temp_a2_14;
    s16 temp_a3_17;
    s16 temp_t0_24;
    s16 temp_t1_27;
    s16 temp_v0_12;
    s32 var_a0_137;
    s32 var_t2_36;
    s32 var_t3_132;
    s32 var_v1_32;

    temp_a1_11 = arg0->unk2;
    temp_v0_12 = arg0->unk4;
    temp_a2_14 = arg0->unk10;
    temp_a3_17 = arg0->unkE;
    temp_t0_24 = arg0->unk0;
    temp_t1_27 = arg0->unkC;
    temp_f26_29 = (f64) arg1;
    var_v1_32 = 0;
    var_f14_33 = sp98;
    var_f18_35 = sp88;
    var_t2_36 = 0;
    temp_f30_37 = (f64) temp_t0_24;
    temp_f12_40 = (f64) temp_t1_27;
    sp38 = temp_f12_40;
    temp_f22_44 = (temp_f30_37 + ((f64) (temp_v0_12 + temp_a1_11) * 0.5)) * 0.5;
    var_f12_45 = spA0;
    temp_f28_46 = (f64) arg2;
    temp_f24_47 = (temp_f12_40 + ((f64) (temp_a2_14 + temp_a3_17) * 0.5)) * 0.5;
    var_f16_48 = sp90;
    do {
        switch (var_t2_36) {                        /* irregular */
        default:
            var_f0_58 = (temp_f26_29 - var_f16_48) * var_f14_33;
            var_f2_60 = (temp_f28_46 - var_f18_35) * var_f12_45;
            var_f20_66 = ((temp_f22_44 - var_f16_48) * var_f14_33) - ((temp_f24_47 - var_f18_35) * var_f12_45);
            break;
        case 0:
            var_f18_35 = sp38;
            var_f16_48 = temp_f30_37;
            var_f14_33 = (f64) (temp_a3_17 - temp_t1_27);
            var_f12_45 = (f64) (temp_a1_11 - temp_t0_24);
            var_f0_58 = (temp_f26_29 - temp_f30_37) * var_f14_33;
            var_f2_60 = (temp_f28_46 - var_f18_35) * var_f12_45;
            var_f20_66 = ((temp_f22_44 - temp_f30_37) * var_f14_33) - ((temp_f24_47 - var_f18_35) * var_f12_45);
            break;
        case 1:
            var_f18_35 = sp38;
            var_f16_48 = temp_f30_37;
            var_f14_33 = (f64) (temp_a2_14 - temp_t1_27);
            var_f12_45 = (f64) (temp_v0_12 - temp_t0_24);
            var_f0_58 = (temp_f26_29 - temp_f30_37) * var_f14_33;
            var_f2_60 = (temp_f28_46 - var_f18_35) * var_f12_45;
            var_f20_66 = ((temp_f22_44 - temp_f30_37) * var_f14_33) - ((temp_f24_47 - var_f18_35) * var_f12_45);
            break;
        case 2:
            var_f16_48 = (f64) temp_a1_11;
            var_f18_35 = (f64) temp_a3_17;
            var_f12_45 = (f64) (temp_v0_12 - temp_a1_11);
            var_f14_33 = (f64) (temp_a2_14 - temp_a3_17);
            var_f0_58 = (temp_f26_29 - var_f16_48) * var_f14_33;
            var_f2_60 = (temp_f28_46 - var_f18_35) * var_f12_45;
            var_f20_66 = ((temp_f22_44 - var_f16_48) * var_f14_33) - ((temp_f24_47 - var_f18_35) * var_f12_45);
            break;
        }
        var_t2_36 += 1;
        var_t3_132 = -1;
        if (var_f2_60 <= var_f0_58) {
            var_t3_132 = 1;
        }
        var_a0_137 = -1;
        if (var_f20_66 >= 0.0) {
            var_a0_137 = 1;
        }
        if (var_a0_137 != var_t3_132) {
            var_v1_32 = 1;
        }
    } while (var_t2_36 != 3);
    sp88 = var_f18_35;
    sp90 = var_f16_48;
    sp98 = var_f14_33;
    spA0 = var_f12_45;
    return (var_v1_32 == 0) & 0xFF;
}
#endif

/*
// TODO: WIP, needs a lot of TLC
u8 func_global_asm_80653804(Chunk78_7C *arg0, f32 arg1, f32 arg2) {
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

void func_global_asm_80653A70(s16 chunkIndex) {
    chunk_array_pointer[chunkIndex].loaded = 1;
    chunk_array_pointer[chunkIndex].unk1 |= 1 << cc_player_index;
    chunk_array_pointer[chunkIndex].deload1 = character_change_array[cc_player_index].unk270[0];
    chunk_array_pointer[chunkIndex].deload2 = character_change_array[cc_player_index].unk270[1];
    chunk_array_pointer[chunkIndex].deload3 = character_change_array[cc_player_index].unk270[2];
    chunk_array_pointer[chunkIndex].deload4 = character_change_array[cc_player_index].unk270[3];
}

void func_global_asm_80653B70(u8 arg0) {
    D_global_asm_807F70AB = arg0;
}

void func_global_asm_80653B80(f32 arg0, f32 arg1, f32 arg2) {
    character_change_array[cc_player_index].chunk = func_global_asm_806531B8(arg0, arg1, arg2, character_change_array[cc_player_index].chunk);
    if (D_global_asm_807F70AB != 0) {
        character_change_array[cc_player_index].chunk = character_change_array[cc_player_index].playerPointer->unk12C;
    }
    func_global_asm_80663C60(&character_change_array[cc_player_index].far, character_change_array[cc_player_index].chunk);
    D_global_asm_807F7138 = character_change_array[cc_player_index].far;
    func_global_asm_8062A944(D_global_asm_807F5FB4, D_global_asm_807F5FB0, D_global_asm_807F7138);
    func_global_asm_8062AC68(&character_change_array[cc_player_index].unk8[D_global_asm_807444FC]);
    func_global_asm_8062AD28(arg0, arg1, arg2, &D_global_asm_807F5E68, &D_global_asm_807F5E20);
    func_global_asm_806521F8();
    func_global_asm_80653A70(character_change_array[cc_player_index].chunk);
    func_global_asm_806547A8(arg0, arg1, arg2);
    D_global_asm_807F6C80 = 0;
    D_global_asm_807F6C08 = 0;
    func_global_asm_80656F14(
        character_change_array[cc_player_index].chunk,
        0,
        character_change_array[cc_player_index].unk270[0],
        character_change_array[cc_player_index].unk270[1],
        character_change_array[cc_player_index].unk270[2],
        character_change_array[cc_player_index].unk270[3],
        arg0,
        arg1,
        arg2);
    func_global_asm_80654380(arg0, arg1, arg2);
    func_global_asm_8065F678(arg0, arg1, arg2, cc_player_index);
    func_global_asm_8066308C(arg0, arg1, arg2);
    func_global_asm_80655410(arg0, arg1, arg2);
}

// Loops over a DL and replaces texture indices with RDRAM pointers for G_SETTIMG commands
Gfx *func_global_asm_80653DF0(Gfx *dl, Gfx *arg1, s16 arg2) {
    s32 cmd;
    s32 i = 0;

    // fake match
    if (0) {
    }

    while ((dl != arg1) && (i < arg2)) {
        cmd = dl->words.w0 >> 0x18;
        if (cmd == G_SETTIMG) {
            if (((dl->setimg.dram * 0x10) >> 0x1C) == 0) {
                dl->setimg.dram = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, dl->setimg.dram, 0U, 0U);
                i++;
            }
        }
        dl++;
    }
    return dl;
}

void func_global_asm_80653EA8(Gfx *arg0, Gfx *arg1) {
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
                if ((temp_a0 >= 0x80000000) && (temp_a0 < 0xA0000000)) {
                    func_global_asm_8066B7AC(temp_a0, &sp44, &sp40);
                    func_global_asm_8066B434(arg0->words.w1, 0x542, 0x22);
                    arg0->words.w1 = sp40;
                }
            } while (0);
        }
        arg0++;
    }
}

void func_global_asm_80653F68(s16 index) {
    chunk_array_pointer[index].unk7 |= 8;
}

#if 1 // NMDRAFT func_global_asm_80653FA4
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_80653FA4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s32 D_global_asm_807FBB68;

void func_global_asm_80653FA4(void) {
    s32 unkspA7; /* m2c: undeclared stack slot */
    s32 spA4;
    u8 sp90;
    u8 sp5C;
    s32 sp4C;
    Chunk *temp_a0_166;
    Chunk *temp_s0_114;
    Chunk *temp_s0_123;
    Chunk *temp_s0_134;
    Chunk *temp_s0_96;
    s16 temp_v0_77;
    s32 temp_t2_251;
    s32 temp_t8_150;
    s32 temp_v0_18;
    s32 var_v1_161;
    s32 var_v1_31;
    s8 temp_v0_85;
    u8 *temp_s3_87;
    u8 *temp_s6_84;
    u8 *temp_v1_22;
    u8 *var_s1_160;
    u8 *var_s1_19;
    u8 *var_s2_83;
    u8 temp_t9_243;
    u8 temp_v0_169;
    void *temp_s0_168;
    void *temp_s0_185;
    void *temp_s0_194;
    void *temp_s0_205;
    void *temp_s0_226;
    void *temp_s0_230;
    void *temp_s0_235;
    void *temp_s0_241;
    void *temp_s0_50;
    void *temp_s0_64;
    void *temp_s0_69;

    if (!(D_global_asm_807FBB68 & 0x100)) {
        temp_v0_18 = D_global_asm_807F6C28;
        var_s1_19 = &sp5C;
        spA4 = 0;
        temp_v1_22 = &var_s1_19[temp_v0_18];
        if (temp_v0_18 > 0) {
            do {
                var_s1_19 += 1;
                M2C_FIELD(var_s1_19, s8 *, -1) = 0;
            } while ((u32) var_s1_19 < (u32) temp_v1_22);
            spA4 = 0;
        }
        var_v1_31 = 0;
        if (temp_v0_18 > 0) {
            do {
                if (M2C_FIELD((chunk_array_pointer + var_v1_31), u8 *, 1) != 0) {
                    (&sp5C)[spA4] = 1;
                    chunk_array_pointer->pad28[var_v1_31] = (u32) object_timer;
                    temp_s0_50 = chunk_array_pointer + var_v1_31;
                    if (!(M2C_FIELD(temp_s0_50, u8 *, 7) & 4)) {
                        sp4C = var_v1_31;
                        M2C_FIELD((chunk_array_pointer + var_v1_31), Gfx **, 8) = func_global_asm_80653DF0(M2C_FIELD(temp_s0_50, Gfx **, 8), M2C_FIELD(temp_s0_50, Gfx **, 0x10), 0x270F);
                        temp_s0_64 = chunk_array_pointer + var_v1_31;
                        M2C_FIELD(temp_s0_64, u8 *, 7) = (u8) (M2C_FIELD(temp_s0_64, u8 *, 7) | 4);
                        temp_s0_69 = chunk_array_pointer + var_v1_31;
                        M2C_FIELD(temp_s0_69, u8 *, 7) = (u8) (M2C_FIELD(temp_s0_69, u8 *, 7) & 0xFFFC);
                    }
                    sp4C = var_v1_31;
                    temp_v0_77 = func_global_asm_80658B08(unkspA7, &sp90, 0x10);
                    var_v1_31 = sp4C;
                    if (temp_v0_77 > 0) {
                        var_s2_83 = &sp90;
                        temp_s6_84 = &var_s2_83[temp_v0_77];
                        do {
                            temp_v0_85 = (s8) *var_s2_83;
                            temp_s3_87 = &(&sp5C)[temp_v0_85];
                            if (*temp_s3_87 == 0) {
                                temp_s0_96 = &chunk_array_pointer[temp_v0_85];
                                if (temp_s0_96->unk1 == 0) {
                                    if (!(temp_s0_96->unk7 & 4)) {
                                        sp4C = var_v1_31;
                                        chunk_array_pointer[temp_v0_85].unk8 = func_global_asm_80653DF0((Gfx *) temp_s0_96->unk8, (Gfx *) temp_s0_96->unk10, 5);
                                        temp_s0_114 = &chunk_array_pointer[temp_v0_85];
                                        if (temp_s0_114->unk8 == temp_s0_114->unk10) {
                                            temp_s0_114->unk7 &= 0xFFFD;
                                            temp_s0_123 = &chunk_array_pointer[temp_v0_85];
                                            temp_s0_123->unk7 |= 4;
                                        } else {
                                            temp_s0_114->unk7 |= 2;
                                        }
                                        temp_s0_134 = &chunk_array_pointer[temp_v0_85];
                                        temp_s0_134->unk7 &= 0xFFFE;
                                    }
                                    *temp_s3_87 = 1;
                                }
                            }
                            var_s2_83 += 1;
                        } while ((u32) var_s2_83 < (u32) temp_s6_84);
                    }
                }
                temp_t8_150 = spA4 + 1;
                spA4 = temp_t8_150;
                var_v1_31 += 0x1C8;
            } while (temp_t8_150 < D_global_asm_807F6C28);
            spA4 = 0;
        }
        if (temp_v0_18 > 0) {
            var_s1_160 = &sp5C;
            var_v1_161 = 0;
            do {
                temp_a0_166 = chunk_array_pointer;
                temp_s0_168 = temp_a0_166 + var_v1_161;
                if (*var_s1_160 == 0) {
                    temp_v0_169 = M2C_FIELD(temp_s0_168, u8 *, 7);
                    if (temp_v0_169 & 8) {
                        if (!(temp_v0_169 & 4)) {
                            sp4C = var_v1_161;
                            M2C_FIELD((chunk_array_pointer + var_v1_161), Gfx **, 8) = func_global_asm_80653DF0(M2C_FIELD(temp_s0_168, Gfx **, 8), M2C_FIELD(temp_s0_168, Gfx **, 0x10), 5);
                            temp_s0_185 = chunk_array_pointer + var_v1_161;
                            if (M2C_FIELD(temp_s0_185, s32 *, 8) == M2C_FIELD(temp_s0_185, s32 *, 0x10)) {
                                M2C_FIELD(temp_s0_185, u8 *, 7) = (u8) (M2C_FIELD(temp_s0_185, u8 *, 7) & 0xFFFD);
                                temp_s0_194 = chunk_array_pointer + var_v1_161;
                                M2C_FIELD(temp_s0_194, u8 *, 7) = (u8) (M2C_FIELD(temp_s0_194, u8 *, 7) | 4);
                            } else {
                                M2C_FIELD(temp_s0_185, u8 *, 7) = (u8) (M2C_FIELD(temp_s0_185, u8 *, 7) | 2);
                            }
                            temp_s0_205 = chunk_array_pointer + var_v1_161;
                            M2C_FIELD(temp_s0_205, u8 *, 7) = (u8) (M2C_FIELD(temp_s0_205, u8 *, 7) & 0xFFFE);
                        }
                    } else if (!(temp_v0_169 & 1) && ((u32) (object_timer - temp_a0_166->pad28[var_v1_161]) >= 3U)) {
                        sp4C = var_v1_161;
                        func_global_asm_80653EA8(M2C_FIELD(temp_s0_168, Gfx **, 0xC), M2C_FIELD(temp_s0_168, Gfx **, 8));
                        temp_s0_226 = chunk_array_pointer + var_v1_161;
                        M2C_FIELD(temp_s0_226, s32 *, 8) = (s32) M2C_FIELD(temp_s0_226, s32 *, 0xC);
                        temp_s0_230 = chunk_array_pointer + var_v1_161;
                        M2C_FIELD(temp_s0_230, u8 *, 7) = (u8) (M2C_FIELD(temp_s0_230, u8 *, 7) | 1);
                        temp_s0_235 = chunk_array_pointer + var_v1_161;
                        M2C_FIELD(temp_s0_235, u8 *, 7) = (u8) (M2C_FIELD(temp_s0_235, u8 *, 7) & ~6);
                    }
                }
                temp_s0_241 = temp_a0_166 + var_v1_161;
                temp_t9_243 = M2C_FIELD(temp_s0_241, u8 *, 7);
                var_v1_161 += 0x1C8;
                M2C_FIELD(temp_s0_241, s8 *, 7) = (s8) (temp_t9_243 & ~8);
                var_s1_160 += 1;
                temp_t2_251 = spA4 + 1;
                spA4 = temp_t2_251;
            } while (temp_t2_251 < D_global_asm_807F6C28);
        }
    }
}
#endif

void func_global_asm_80654380(f32 arg0, f32 arg1, f32 arg2) {
    s32 i;

    func_global_asm_80654418(arg0, arg1, arg2);
    for (i = 0; i < D_global_asm_807F70AC; i++) {
        D_global_asm_807F70B0[i].unk18 = 0;
    }
    func_global_asm_80655258(arg0, arg1, arg2, -1);
    func_global_asm_80654A2C(arg0, arg1, arg2);
}

void func_global_asm_80654418(f32 arg0, f32 arg1, f32 arg2) {
    f32 spF8[4][4];
    f32 spB8[4][4];
    s32 i;
    s32 sp84[12];

    func_global_asm_8062A944(D_global_asm_807F5FB4, D_global_asm_807F5FB0, D_global_asm_807F5FAC);
    guMtxL2F(&spF8[0], &character_change_array[cc_player_index].unk8[D_global_asm_807444FC]);
    func_global_asm_8062FF10(&spB8[0], &spF8[0]);
    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if (chunk_array_pointer[i].loaded == 1) {
            func_global_asm_806545D4(chunk_array_pointer[i].deload1, chunk_array_pointer[i].deload2, chunk_array_pointer[i].deload3, chunk_array_pointer[i].deload4, arg0, arg1, arg2, cc_player_index, &spB8[0], &chunk_array_pointer[i].pad2, &sp84);
            if (i == D_global_asm_807482F4) {
                memcpy(&D_global_asm_807F7148, &chunk_array_pointer[i].pad2, 0x140);
            }
        }
    }
}

// cc, matrix, loop
#if 1 // NMDRAFT func_global_asm_806545D4
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_806545D4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_807F5DF0;

void func_global_asm_806545D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5, f32 arg6, s32 arg7, f32 (*arg8)[4], u8 *arg9, void *arg10) {
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp50;
    f32 sp40;
    CharacterChange *temp_v0_18;
    f32 *var_s0_33;
    f32 *var_s2_37;
    f32 *var_s3_38;
    f32 temp_f10_48;
    f32 temp_f14_31;
    f32 temp_f16_36;
    f32 temp_f18_56;
    f32 temp_f4_77;
    f32 temp_f6_45;
    f32 temp_f8_72;
    s16 temp_t0_19;
    s16 temp_t1_51;
    void *var_s1_32;

    temp_v0_18 = &character_change_array[(u8) arg7];
    temp_t0_19 = temp_v0_18->unk270[0];
    temp_f14_31 = (f32) temp_v0_18->unk278_arr[0];
    var_s1_32 = arg10;
    var_s0_33 = &sp60;
    temp_f16_36 = M2C_FIELD(&D_global_asm_807F5DF0, f32 *, 0xC) - M2C_FIELD(&D_global_asm_807F5DF0, f32 *, 0);
    var_s2_37 = var_s1_32 + 4;
    var_s3_38 = var_s1_32 + 8;
    temp_f6_45 = (temp_f16_36 * ((f32) (arg0 - temp_t0_19) / temp_f14_31)) + M2C_FIELD(&D_global_asm_807F5DF0, f32 *, 0);
    sp9C = temp_f6_45;
    temp_f10_48 = (temp_f16_36 * ((f32) (arg2 - temp_t0_19) / temp_f14_31)) + M2C_FIELD(&D_global_asm_807F5DF0, f32 *, 0);
    sp98 = temp_f10_48;
    temp_t1_51 = temp_v0_18->unk270[1];
    sp40 = temp_f6_45;
    temp_f18_56 = (f32) temp_v0_18->unk278_arr[1];
    sp60 = temp_f10_48;
    sp78 = temp_f10_48;
    sp8C = M2C_FIELD(&D_global_asm_807F5DF0, f32 *, 0x2C);
    sp50 = M2C_FIELD(&D_global_asm_807F5DF0, f32 *, 0x1C) - M2C_FIELD(&D_global_asm_807F5DF0, f32 *, 4);
    temp_f8_72 = (sp50 * ((f32) (arg1 - temp_t1_51) / temp_f18_56)) + M2C_FIELD(&D_global_asm_807F5DF0, f32 *, 4);
    sp94 = temp_f8_72;
    sp7C = temp_f8_72;
    sp88 = temp_f8_72;
    temp_f4_77 = (sp50 * ((f32) (arg3 - temp_t1_51) / temp_f18_56)) + M2C_FIELD(&D_global_asm_807F5DF0, f32 *, 4);
    sp90 = temp_f4_77;
    sp64 = temp_f4_77;
    sp70 = temp_f4_77;
    sp68 = M2C_FIELD(&D_global_asm_807F5DF0, f32 *, 8);
    sp74 = M2C_FIELD(&D_global_asm_807F5DF0, f32 *, 0x14);
    sp6C = temp_f6_45;
    sp84 = temp_f6_45;
    sp80 = M2C_FIELD(&D_global_asm_807F5DF0, f32 *, 0x20);
    do {
        guMtxXFMF(arg8, M2C_FIELD(var_s0_33, f32 *, 0), M2C_FIELD(var_s0_33, f32 *, 4), M2C_FIELD(var_s0_33, f32 *, 8), (f32 *) var_s1_32, var_s2_37, var_s3_38);
        var_s0_33 += 0xC;
        var_s1_32 += 0xC;
        var_s2_37 += 0xC;
        var_s3_38 += 0xC;
    } while (var_s0_33 != &sp90);
    func_global_asm_8062AD28(arg4, arg5, arg6, (GlobalASMStruct64 *) arg9, (f32 *) arg10);
}
#endif

#if 1 // NMDRAFT func_global_asm_806547A8
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_806547A8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
f32 func_global_asm_80654CCC(Struct80654E84 *, f32, f32); /* extern */
s32 func_global_asm_80654FEC(Struct80654E84 *, f32, f32); /* extern */

void func_global_asm_806547A8(f32 arg0, f32 arg1, f32 arg2) {
    Struct807F70B8 **sp5C;
    Struct807F70B8 *temp_v0_36;
    Struct807F70B8_sub8 *var_s4_59;
    f32 temp_f0_78;
    s32 var_a0_106;
    s32 var_a3_94;
    s32 var_s5_60;
    s32 var_v1_107;
    u8 *var_v0_113;
    u8 var_s7_33;

    D_global_asm_807F7058 = 0;
    D_global_asm_807F7070 = 0;
    sp5C = D_global_asm_807F70B8;
    var_s7_33 = 0;
    do {
        temp_v0_36 = *sp5C;
        if ((temp_v0_36 != NULL) && ((f32) temp_v0_36->unk10 <= arg1) && (arg1 <= (f32) (temp_v0_36->unk12 + temp_v0_36->unkE))) {
            var_s4_59 = temp_v0_36->unk8;
            var_s5_60 = 0;
            if (temp_v0_36->unkC > 0) {
                do {
                    if ((func_global_asm_80654E84((Struct80654E84 *) var_s4_59, arg0, arg2) != 0) && (func_global_asm_80654FEC((Struct80654E84 *) var_s4_59, arg0, arg2) != 0)) {
                        temp_f0_78 = func_global_asm_80654CCC((Struct80654E84 *) var_s4_59, arg0, arg2);
                        if ((temp_f0_78 <= arg1) && (arg1 <= ((f32) temp_v0_36->unkE + temp_f0_78))) {
                            var_a3_94 = 0;
                            if (D_global_asm_807F7058 != 0x10) {
                                D_global_asm_807F7048[D_global_asm_807F7058] = var_s7_33;
                                D_global_asm_807F7058 += 1;
                            }
                            if ((s32) temp_v0_36->unk68 > 0) {
                                do {
                                    var_a0_106 = 0;
                                    var_v1_107 = 0;
                                    if ((s32) D_global_asm_807F7070 > 0) {
                                        var_v0_113 = D_global_asm_807F7060;
loop_14:
                                        if (*var_v0_113 == M2C_FIELD((temp_v0_36 + (var_a3_94 * 2)), s16 *, 0x58)) {
                                            var_a0_106 = 1;
                                        } else {
                                            var_v1_107 += 1;
                                            var_v0_113 += 1;
                                        }
                                        if ((var_a0_106 == 0) && (var_v1_107 < (s32) D_global_asm_807F7070)) {
                                            goto loop_14;
                                        }
                                    }
                                    if ((var_a0_106 == 0) && (var_v1_107 != 0x10)) {
                                        D_global_asm_807F7060[D_global_asm_807F7070] = (u8) M2C_FIELD((temp_v0_36 + (var_a3_94 * 2)), s16 *, 0x58);
                                        D_global_asm_807F7070 += 1;
                                    }
                                    var_a3_94 += 1;
                                } while (var_a3_94 < (s32) temp_v0_36->unk68);
                            }
                        }
                    }
                    var_s5_60 += 1;
                    var_s4_59 += 0x12;
                } while (var_s5_60 < temp_v0_36->unkC);
            }
        }
        var_s7_33 += 1;
        sp5C += 4;
    } while (var_s7_33 != 0x20);
}
#endif

extern u8 D_global_asm_807F7048[];
extern u8 D_global_asm_807F7058;

void func_global_asm_80654A2C(f32 arg0, f32 arg1, f32 arg2) {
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
                        func_global_asm_80654BC0(ids[j], 1);
                    }
                } else {
                    ids = entry->unk14;
                    for (j = 0; j < entry->unk34; j++) {
                        func_global_asm_80654BC0(ids[j], 0);
                    }
                }
            }
        }
    }
}

void func_global_asm_80654BC0(s32 arg0, u8 arg1) {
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
            func_global_asm_80654BC0(D_global_asm_807F70B0[i].unk2, arg1);
        }
    }
}

// rodata
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80654CCC)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_80654CCC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
f32 func_global_asm_80654CCC(void *arg0, f32 arg1, f32 arg2) {
    f64 sp20;
    f32 var_f12_131;
    f64 temp_f0_73;
    f64 temp_f12_119;
    f64 temp_f12_42;
    f64 temp_f14_62;
    f64 temp_f16_61;
    f64 temp_f18_64;
    f64 temp_f22_56;
    f64 temp_f22_77;
    f64 temp_f24_52;
    f64 temp_f2_48;
    f64 var_f2_121;
    s16 temp_a1_34;
    s16 temp_a2_33;
    s16 temp_a3_39;
    s16 temp_t0_44;
    s16 temp_v0_36;
    s16 temp_v1_35;

    temp_a2_33 = M2C_FIELD(arg0, s16 *, 8);
    temp_a1_34 = M2C_FIELD(arg0, s16 *, 6);
    temp_v1_35 = M2C_FIELD(arg0, s16 *, 2);
    temp_v0_36 = M2C_FIELD(arg0, s16 *, 0);
    temp_a3_39 = M2C_FIELD(arg0, s16 *, 0xC);
    temp_f12_42 = (f64) (temp_a1_34 - temp_a2_33);
    temp_t0_44 = M2C_FIELD(arg0, s16 *, 0xE);
    temp_f2_48 = (f64) (temp_v0_36 - temp_v1_35);
    temp_f24_52 = (f64) (temp_a3_39 - M2C_FIELD(arg0, s16 *, 0x10));
    temp_f22_56 = (f64) (temp_a3_39 - temp_t0_44);
    temp_f16_61 = (f64) (temp_a1_34 - M2C_FIELD(arg0, s16 *, 0xA));
    temp_f14_62 = (f64) (temp_v0_36 - M2C_FIELD(arg0, s16 *, 4));
    temp_f18_64 = (temp_f12_42 * temp_f24_52) - (temp_f22_56 * temp_f16_61);
    temp_f0_73 = (temp_f22_56 * temp_f14_62) - (temp_f2_48 * temp_f24_52);
    temp_f22_77 = (temp_f2_48 * temp_f16_61) - (temp_f12_42 * temp_f14_62);
    sp20 = -(((f64) temp_t0_44 * temp_f22_77) + ((temp_f18_64 * (f64) temp_v1_35) + (temp_f0_73 * (f64) temp_a2_33)));
    if (((temp_f0_73 * 2000.0) > 0.01) || ((temp_f0_73 * 2000.0) < -0.01)) {
        temp_f12_119 = (((f64) arg1 * temp_f18_64) + (temp_f0_73 * -1000.0) + (temp_f22_77 * (f64) arg2) + sp20) / (temp_f0_73 * 2000.0);
        var_f2_121 = temp_f12_119;
        if (temp_f12_119 < 0.0) {
            var_f2_121 = 0.0 - temp_f12_119;
        }
        var_f12_131 = (f32) ((2000.0 * var_f2_121) - 1000.0);
    } else {
        var_f12_131 = -32768.0f;
    }
    return var_f12_131;
}
#endif

s32 func_global_asm_80654E84(Struct80654E84 *arg0, f32 arg1, f32 arg2) {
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

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80654FEC)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_80654FEC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80654FEC(void *arg0, f32 arg1, f32 arg2) {
    f64 spA0;
    f64 sp98;
    f64 sp90;
    f64 sp88;
    f64 sp38;
    f64 temp_f12_40;
    f64 temp_f22_44;
    f64 temp_f24_47;
    f64 temp_f26_29;
    f64 temp_f28_46;
    f64 temp_f30_37;
    f64 var_f0_58;
    f64 var_f12_45;
    f64 var_f14_33;
    f64 var_f16_48;
    f64 var_f18_35;
    f64 var_f20_66;
    f64 var_f2_60;
    s16 temp_a1_11;
    s16 temp_a2_14;
    s16 temp_a3_17;
    s16 temp_t0_24;
    s16 temp_t1_27;
    s16 temp_v0_12;
    s32 var_a0_137;
    s32 var_t2_36;
    s32 var_t3_132;
    s32 var_v1_32;

    temp_a1_11 = M2C_FIELD(arg0, s16 *, 2);
    temp_v0_12 = M2C_FIELD(arg0, s16 *, 4);
    temp_a2_14 = M2C_FIELD(arg0, s16 *, 0x10);
    temp_a3_17 = M2C_FIELD(arg0, s16 *, 0xE);
    temp_t0_24 = M2C_FIELD(arg0, s16 *, 0);
    temp_t1_27 = M2C_FIELD(arg0, s16 *, 0xC);
    temp_f26_29 = (f64) arg1;
    var_v1_32 = 0;
    var_f14_33 = sp98;
    var_f18_35 = sp88;
    var_t2_36 = 0;
    temp_f30_37 = (f64) temp_t0_24;
    temp_f12_40 = (f64) temp_t1_27;
    sp38 = temp_f12_40;
    temp_f22_44 = (temp_f30_37 + ((f64) (temp_v0_12 + temp_a1_11) * 0.5)) * 0.5;
    var_f12_45 = spA0;
    temp_f28_46 = (f64) arg2;
    temp_f24_47 = (temp_f12_40 + ((f64) (temp_a2_14 + temp_a3_17) * 0.5)) * 0.5;
    var_f16_48 = sp90;
    do {
        switch (var_t2_36) {                        /* irregular */
        default:
            var_f0_58 = (temp_f26_29 - var_f16_48) * var_f14_33;
            var_f2_60 = (temp_f28_46 - var_f18_35) * var_f12_45;
            var_f20_66 = ((temp_f22_44 - var_f16_48) * var_f14_33) - ((temp_f24_47 - var_f18_35) * var_f12_45);
            break;
        case 0:
            var_f18_35 = sp38;
            var_f16_48 = temp_f30_37;
            var_f14_33 = (f64) (temp_a3_17 - temp_t1_27);
            var_f12_45 = (f64) (temp_a1_11 - temp_t0_24);
            var_f0_58 = (temp_f26_29 - temp_f30_37) * var_f14_33;
            var_f2_60 = (temp_f28_46 - var_f18_35) * var_f12_45;
            var_f20_66 = ((temp_f22_44 - temp_f30_37) * var_f14_33) - ((temp_f24_47 - var_f18_35) * var_f12_45);
            break;
        case 1:
            var_f18_35 = sp38;
            var_f16_48 = temp_f30_37;
            var_f14_33 = (f64) (temp_a2_14 - temp_t1_27);
            var_f12_45 = (f64) (temp_v0_12 - temp_t0_24);
            var_f0_58 = (temp_f26_29 - temp_f30_37) * var_f14_33;
            var_f2_60 = (temp_f28_46 - var_f18_35) * var_f12_45;
            var_f20_66 = ((temp_f22_44 - temp_f30_37) * var_f14_33) - ((temp_f24_47 - var_f18_35) * var_f12_45);
            break;
        case 2:
            var_f16_48 = (f64) temp_a1_11;
            var_f18_35 = (f64) temp_a3_17;
            var_f12_45 = (f64) (temp_v0_12 - temp_a1_11);
            var_f14_33 = (f64) (temp_a2_14 - temp_a3_17);
            var_f0_58 = (temp_f26_29 - var_f16_48) * var_f14_33;
            var_f2_60 = (temp_f28_46 - var_f18_35) * var_f12_45;
            var_f20_66 = ((temp_f22_44 - var_f16_48) * var_f14_33) - ((temp_f24_47 - var_f18_35) * var_f12_45);
            break;
        }
        var_t2_36 += 1;
        var_t3_132 = -1;
        if (var_f2_60 <= var_f0_58) {
            var_t3_132 = 1;
        }
        var_a0_137 = -1;
        if (var_f20_66 >= 0.0) {
            var_a0_137 = 1;
        }
        if (var_a0_137 != var_t3_132) {
            var_v1_32 = 1;
        }
    } while (var_t2_36 != 3);
    sp88 = var_f18_35;
    sp90 = var_f16_48;
    sp98 = var_f14_33;
    spA0 = var_f12_45;
    return (var_v1_32 == 0) & 0xFF;
}
#endif


s32 func_global_asm_8062DBDC(s16, s16, s16, s16, s32, s32, f32, f32, f32, f32, u8 *);

void func_global_asm_80655258(f32 arg0, f32 arg1, f32 arg2, s32 arg3) {
    s32 i;
    s16 idx;

    for (i = 0; i < D_global_asm_807F70AC; i++) {
        if (arg3 == D_global_asm_807F70B0[i].unk4) {
            if (chunk_array_pointer[D_global_asm_807F70B0[i].unk0].loaded == 1) {
                idx = D_global_asm_807F70B0[i].unk2;
                if (func_global_asm_8062DBDC(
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
                    func_global_asm_80655258(arg0, arg1, arg2, D_global_asm_807F70B0[i].unk2);
                }
            }
        }
    }
}

#if 1 // NMDRAFT func_global_asm_80655410
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_80655410.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_8065C990(s32, s32, M2C_UNK, M2C_UNK *, s32, s32); /* extern */
s32 func_global_asm_8065E138(s32, s32, s16, s32);   /* extern */
s32 func_global_asm_8065E634(s32, s32, s16, s32, s32, s32); /* extern */
M2C_UNK func_global_asm_8065FB64(f32, f32, Struct807F70B0 **, f32); /* extern */
extern M2C_UNK D_global_asm_807F78C0;
extern f32 D_global_asm_807F7EEC;
extern f32 D_global_asm_807F7EF0;
extern f32 D_global_asm_807F7EF4;

void func_global_asm_80655410(f32 arg0, f32 arg1, f32 arg2) {
    s32 spCC;
    s32 spC8;
    s8 sp9F;
    u8 sp96;
    s32 sp88;
    Chunk *temp_v1_47;
    Struct807F70B0 *temp_v1_76;
    Struct807F70B4 *temp_v0_92;
    s16 *var_v1_123;
    s16 temp_s6_86;
    s32 temp_a0_239;
    s32 temp_s0_148;
    s32 temp_s2_144;
    s32 temp_s5_185;
    s32 temp_t1_424;
    s32 temp_t2_290;
    s32 temp_v0_394;
    s32 var_a3_332;
    s32 var_fp_29;
    s32 var_s0_107;
    s32 var_s1_106;
    s32 var_s3_72;
    s32 var_s4_71;
    s32 var_s7_58;
    void *temp_s2_228;
    void *temp_s2_33;
    void *temp_s2_392;
    void *temp_s2_414;
    void *temp_v0_66;
    void *temp_v1_207;
    void *var_s2_50;

    sp96 = 0;
    func_global_asm_8065E124();
    func_global_asm_8065A654();
    spCC = 0;
    if (D_global_asm_807F6C28 > 0) {
        var_fp_29 = 0;
        do {
            temp_s2_33 = chunk_array_pointer + var_fp_29;
            if ((M2C_FIELD(temp_s2_33, u8 *, 3) != 0) && (M2C_FIELD(temp_s2_33, u8 *, 0) == 1) && (M2C_FIELD(temp_s2_33, u8 *, 4) == 0)) {
                M2C_FIELD(temp_s2_33, u8 *, 4) = 1U;
                temp_v1_47 = chunk_array_pointer;
                var_s2_50 = temp_v1_47 + var_fp_29;
                if (M2C_FIELD(var_s2_50, u8 *, 5) == 2) {
                    sp96 = 0;
                    var_s7_58 = 0;
                    if (D_global_asm_807F70AC > 0) {
                        sp88 = 0;
                        do {
                            temp_v0_66 = D_global_asm_807F70B0 + sp88;
                            if (spCC == M2C_FIELD(temp_v0_66, s16 *, 0)) {
                                var_s4_71 = 0;
                                var_s3_72 = 0;
                                if (M2C_FIELD(temp_v0_66, u8 *, 0x19) != 0) {
                                    do {
                                        temp_v1_76 = D_global_asm_807F70B0;
                                        if (M2C_FIELD((temp_v1_76 + (var_s7_58 * 0x1C) + var_s3_72), s16 *, 0x10) != 0) {
                                            temp_s6_86 = M2C_FIELD((temp_v1_76 + sp88), s16 *, 2);
                                            temp_v0_92 = &D_global_asm_807F70B4[temp_s6_86];
                                            var_s1_106 = 0;
                                            var_s0_107 = 0;
                                            spC8 = func_global_asm_8065BAA0(arg0, arg1, arg2, temp_v0_92->unk0, (s16) (s32) temp_v0_92->unk2, (s16) (s32) temp_v0_92->unk4, (s16) (s32) temp_v0_92->unk6, (s16) (s32) temp_v0_92->unk8, (s16) (s32) temp_v0_92->unkA, spCC, &sp9F);
                                            var_v1_123 = M2C_FIELD((chunk_array_pointer + var_fp_29), s16 **, 0x4C);
                                            do {
                                                if (M2C_FIELD((D_global_asm_807F70B0 + sp88), s16 *, 2) == *var_v1_123) {
                                                    var_s0_107 = 1;
                                                } else {
                                                    var_s1_106 += 1;
                                                    var_v1_123 += 0x24;
                                                }
                                            } while (var_s0_107 == 0);
                                            if (global_properties_bitfield & 0x10) {
                                                temp_s2_144 = var_s4_71 & 0xFF;
                                                temp_s0_148 = var_s4_71 * 4;
                                                M2C_FIELD((M2C_FIELD((chunk_array_pointer + var_fp_29), s32 *, 0x4C) + (var_s1_106 * 0x24) + temp_s0_148), s32 *, 0x14) = func_global_asm_8065E138(spC8, spCC, temp_s6_86, temp_s2_144 & 0xFF);
                                                if (M2C_FIELD((M2C_FIELD((chunk_array_pointer + var_fp_29), s32 *, 0x4C) + (var_s1_106 * 0x24) + temp_s0_148), s32 *, 0x14) == 0) {
                                                    temp_s5_185 = spCC * 4;
                                                    M2C_FIELD((M2C_FIELD((chunk_array_pointer + var_fp_29), s32 *, 0x4C) + (var_s1_106 * 0x24) + temp_s0_148), s32 *, 0x14) = func_global_asm_8065E634(spC8, spCC, temp_s6_86, temp_s2_144 & 0xFF, (s32) M2C_FIELD((&D_global_asm_807F70B0[var_s7_58] + var_s3_72), s16 *, 0x10), (s32) (u8) sp9F);
                                                    temp_v1_207 = &D_global_asm_807F70B0[var_s7_58] + var_s3_72;
                                                    memcpy(M2C_FIELD((M2C_FIELD((chunk_array_pointer + var_fp_29), s32 *, 0x4C) + (var_s1_106 * 0x24) + temp_s0_148), void **, 0x14), (M2C_FIELD(temp_v1_207, s16 *, 8) * 0x10) + chunk_array_pointer->pad54[var_fp_29], M2C_FIELD(temp_v1_207, s16 *, 0x10) * 0x10);
                                                    temp_s2_228 = chunk_array_pointer + var_fp_29;
                                                    temp_a0_239 = M2C_FIELD((M2C_FIELD(temp_s2_228, s32 *, 0x4C) + (var_s1_106 * 0x24) + temp_s0_148), s32 *, 0x14);
                                                    D_global_asm_807F7EEC = *(D_global_asm_8076A0B4 + temp_s5_185);
                                                    D_global_asm_807F7EF0 = *(D_global_asm_8076A0B8 + temp_s5_185);
                                                    D_global_asm_807F7EF4 = *(D_global_asm_8076A0BC + temp_s5_185);
                                                    func_global_asm_8065C990(temp_a0_239, (M2C_FIELD((&D_global_asm_807F70B0[var_s7_58] + var_s3_72), s16 *, 0x10) * 0x10) + temp_a0_239, 1, &D_global_asm_807F78C0, spC8, M2C_FIELD(temp_s2_228, u8 *, 3) == 1);
                                                }
                                            }
                                        }
                                        var_s4_71 += 1;
                                        var_s3_72 += 2;
                                    } while (var_s4_71 != 2);
                                }
                            }
                            var_s7_58 += 1;
                            sp88 += 0x1C;
                        } while (var_s7_58 < D_global_asm_807F70AC);
                    }
                } else {
                    temp_t2_290 = spCC * 4;
                    if (sp96 == 0) {
                        sp96 = 1;
                        spC8 = func_global_asm_8065BAA0(arg0, arg1, arg2, -0x8000, -0x8000, -0x8000, -0x8000, -0x8000, -0x8000, -1, &sp9F);
                        var_s2_50 = chunk_array_pointer + var_fp_29;
                    }
                    var_a3_332 = D_global_asm_807444FC * 4;
                    if (temp_v1_47[spCC].unk60[D_global_asm_807444FC] == 0) {
                        chunk_array_pointer[spCC].unk60[D_global_asm_807444FC] = malloc(M2C_FIELD(var_s2_50, u32 *, 0x5C));
                        var_a3_332 = D_global_asm_807444FC * 4;
                        var_s2_50 = chunk_array_pointer + var_fp_29;
                    }
                    memcpy(M2C_FIELD((var_s2_50 + var_a3_332), void **, 0x60), M2C_FIELD(var_s2_50, void **, 0x54), M2C_FIELD(var_s2_50, u32 *, 0x5C));
                    D_global_asm_807F7EEC = *(D_global_asm_8076A0B4 + temp_t2_290);
                    D_global_asm_807F7EF0 = *(D_global_asm_8076A0B8 + temp_t2_290);
                    D_global_asm_807F7EF4 = *(D_global_asm_8076A0BC + temp_t2_290);
                    if (global_properties_bitfield & 0x10) {
                        temp_s2_392 = chunk_array_pointer + var_fp_29;
                        temp_v0_394 = M2C_FIELD((temp_s2_392 + (D_global_asm_807444FC * 4)), s32 *, 0x60);
                        func_global_asm_8065C990(temp_v0_394, chunk_array_pointer->pad5C[var_fp_29] + temp_v0_394, 1, &D_global_asm_807F78C0, spC8, M2C_FIELD(temp_s2_392, u8 *, 3) == 1);
                    }
                }
                temp_s2_414 = chunk_array_pointer + var_fp_29;
                M2C_FIELD(temp_s2_414, s32 *, 0x58) = (s32) M2C_FIELD((temp_s2_414 + (D_global_asm_807444FC * 4)), s32 *, 0x60);
            }
            var_fp_29 += 0x1C8;
            temp_t1_424 = spCC + 1;
            spCC = temp_t1_424;
        } while (temp_t1_424 < D_global_asm_807F6C28);
    }
    func_global_asm_8065FB64(arg0, arg1, &D_global_asm_807F70B0, arg2);
}
#endif

void func_global_asm_80655AD0(void) {
    s32 i;

    if (D_global_asm_807F713A) {
        func_global_asm_8065E81C(0, 0x190);
    }
    for (i = 0; i < D_global_asm_807F6C28; i++) {
        if (chunk_array_pointer[i].unk3 && chunk_array_pointer[i].visible != 2 && !chunk_array_pointer[i].unk4) {
            void *temp = chunk_array_pointer[i].unk60[D_global_asm_807444FC];
            if (temp != NULL) {
                free(temp);
                chunk_array_pointer[i].unk60[D_global_asm_807444FC] = NULL;
            }
        }
    }
}

void func_global_asm_80655BF0(void) {
    Chunk14 *current;

    if (func_global_asm_80652E58(D_global_asm_807F70AA) == 0) {
        current = chunk_array_pointer[D_global_asm_807F70AA].unk14;
        while (current) {
            func_global_asm_80636164(current->unk0, current->unk24);
            func_global_asm_80636210(current->unk0, current->unk24);
            current = current->next;
        }
        current = chunk_array_pointer[D_global_asm_807F70AA].unk1C;
        while (current) {
            func_global_asm_80636164(current->unk0, current->unk24);
            func_global_asm_80636210(current->unk0, current->unk24);
            current = current->next;
        }
    }
    D_global_asm_807F70AA++;
    if (D_global_asm_807F6C28 == D_global_asm_807F70AA) {
        D_global_asm_807F70AA = 0;
    }
}

extern s16 D_global_asm_807F6C30[];

s32 func_global_asm_80655CF8(s16 arg0, s32 arg1) {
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

Gfx* func_global_asm_8062CEA8(Gfx*, void*, u8);      /* extern */
Gfx* func_global_asm_8063A968(Gfx*, s32);           /* extern */
void* func_global_asm_80656B98(Gfx*, s32, s32);       /* extern */
Gfx* func_global_asm_8065D994(Gfx*, s16);           /* extern */
void* func_global_asm_8065FD88(Gfx*, s32, s32);       /* extern */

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

Gfx *func_global_asm_80655DD0(Gfx * dl, Struct80655DD0_arg1 * arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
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
        dl = func_global_asm_8062CEA8(dl, arg1, 1);
        if (arg1->unk8 != -1) {
            gDPPipeSync(dl++);
            gSPDisplayList(dl++, osVirtualToPhysical(arg1->unk8));
        }
        dl = func_global_asm_8065FD88(dl, 0, 0);
        for (i = 0; i < D_global_asm_807F6C08; i++) {
            if (D_global_asm_807F6C0C[D_global_asm_807F6BF0[i]].unk8 != -1) {
                gDPPipeSync(dl++);
                gSPDisplayList(dl++, osVirtualToPhysical(D_global_asm_807F6C0C[D_global_asm_807F6BF0[i]].unk8));
            }
            if (D_global_asm_807F6C0C[D_global_asm_807F6BF0[i]].unkC != -1) {
                gDPPipeSync(dl++);
                gSPDisplayList(dl++, osVirtualToPhysical(D_global_asm_807F6C0C[D_global_asm_807F6BF0[i]].unkC));
            }
        }
        gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    }
    for (i = D_global_asm_807F6C80 - 1; i >= 0; i--) {
        var_s6 = D_global_asm_807F6C58[i];
        if (chunk_array_pointer[var_s6].loaded == 1) {
            if (chunk_array_pointer[var_s6].unk2 != 0) {
                func_global_asm_8062EE48(var_s6);
                chunk_array_pointer[var_s6].unk2 = 0;
            }
            gDPPipeSync(dl++);
            gDPSetScissorFrac(dl++, G_SC_NON_INTERLACE,
                chunk_array_pointer[var_s6].deload1 * 4.0f,
                chunk_array_pointer[var_s6].deload2 * 4.0f,
                chunk_array_pointer[var_s6].deload3 * 4.0f,
                chunk_array_pointer[var_s6].deload4 * 4.0f);
            func_global_asm_80658E58(
                chunk_array_pointer[var_s6].deload1,
                chunk_array_pointer[var_s6].deload2,
                chunk_array_pointer[var_s6].deload3,
                chunk_array_pointer[var_s6].deload4);
            dl = func_global_asm_806592B4(dl);
            if (arg5 & 0x10) {
                dl = func_global_asm_8062EDA8(dl, var_s6);
                if (chunk_array_pointer[var_s6].unk2C != -1) {
                    gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    gSPSegment(dl++, 0x06, osVirtualToPhysical(chunk_array_pointer[var_s6].unk58));
                    gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
                    dl = func_global_asm_80656B98(dl, var_s6, 0);
                    gDPPipeSync(dl++);
                    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                }
                if (chunk_array_pointer[var_s6].unk34 != -1) {
                    gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    gSPSegment(dl++, 0x06, osVirtualToPhysical(chunk_array_pointer[var_s6].unk58));
                    gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
                    dl = func_global_asm_80656B98(dl, var_s6, 2);
                    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                }
            }
            gDPPipeSync(dl++);
            if (!(D_global_asm_807FBB64 & 0x01000000)) {
                dl = func_global_asm_8065D994(dl, var_s6);
            }
            dl = func_global_asm_8063A968(dl, chunk_array_pointer[var_s6].unk24);
            D_global_asm_807F6009 = 0xFF;
            var_a1 = ((u8)sp60) ? chunk_array_pointer[var_s6].unk18 : chunk_array_pointer[var_s6].unk14;
            dl = func_global_asm_80630B70(dl, var_a1, arg2, arg3, arg4, arg5, var_s6, sp60);
            if (arg5 & 0x10) {
                gSPLoadGeometryMode(dl++, 0);
                gSPSetGeometryMode(dl++, G_SHADE | G_SHADING_SMOOTH);
                dl = func_global_asm_806592B4(dl);
                dl = func_global_asm_8062EDA8(dl, var_s6);
                if (chunk_array_pointer[var_s6].unk30 != -1) {
                    gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    gSPSegment(dl++, 0x06, osVirtualToPhysical(chunk_array_pointer[var_s6].unk58));
                    gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
                    dl = func_global_asm_80656B98(dl, var_s6, 1);
                    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    gDPPipeSync(dl++);
                }
                if (chunk_array_pointer[var_s6].unk38 != -1) {
                    gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    gSPSegment(dl++, 0x06, osVirtualToPhysical(chunk_array_pointer[var_s6].unk58));
                    gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
                    dl = func_global_asm_80656B98(dl, var_s6, 3);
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
        dl = func_global_asm_8062CEA8(dl, arg1, 2);
        if (D_global_asm_807FBB64 & 0x1000) {
            gDPPipeSync(dl++);
            dl = func_critter_80027034(dl);
            gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        }
        dl = func_global_asm_8065FD88(dl, var_s6, 1);
        gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gDPPipeSync(dl++);
        dl = func_global_asm_806634A4(dl);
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
            func_global_asm_80658E58(
                chunk_array_pointer[var_s6].deload1,
                chunk_array_pointer[var_s6].deload2,
                chunk_array_pointer[var_s6].deload3,
                chunk_array_pointer[var_s6].deload4);
            D_global_asm_807F6009 = 0xFF;
            var_a1 = ((u8)sp60) ? chunk_array_pointer[var_s6].unk20 : chunk_array_pointer[var_s6].unk1C;
            dl = func_global_asm_80630B70(dl, var_a1, arg2, arg3, arg4, arg5, var_s6, sp60);
            if (D_global_asm_807FBB64 & 0x01000000) {
                dl = func_global_asm_8065D994(dl, var_s6);
            }
        }
    }
    if (arg5 & 0x10) {
        gSPMatrix(dl++, osVirtualToPhysical(D_global_asm_807F7074), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPSegment(dl++, 0x06, osVirtualToPhysical(D_global_asm_807F5DE8));
        gSPSegment(dl++, 0x07, osVirtualToPhysical(D_global_asm_807F5DEC));
        dl = func_global_asm_8062CEA8(dl, arg1, 3);
        gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gDPPipeSync(dl++);
    }
    gDPPipeSync(dl++);
    gDPSetScissorFrac(dl++, G_SC_NON_INTERLACE,
        character_change_array[cc_player_index].unk270[0] * 4.0f,
        character_change_array[cc_player_index].unk270[1] * 4.0f,
        character_change_array[cc_player_index].unk270[2] * 4.0f,
        character_change_array[cc_player_index].unk270[3] * 4.0f);
    func_global_asm_80658E58(
        character_change_array[cc_player_index].unk270[0],
        character_change_array[cc_player_index].unk270[1],
        character_change_array[cc_player_index].unk270[2],
        character_change_array[cc_player_index].unk270[3]);
    D_global_asm_807F600C = 0;
    dl = func_global_asm_80630B70(dl, D_global_asm_807F5FFC, arg2, arg3, arg4, arg5, -1, 0U);
    dl = func_global_asm_8065D994(dl, -1);
    return dl;
}

// Displaylist stuff, chunks
#if 1 // NMDRAFT func_global_asm_80656B98
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_80656B98.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void *func_global_asm_80656B98(Gfx *arg0, s32 arg1, s32 arg2) {
    Chunk *var_t0_25;
    Chunk4C *temp_a1_91;
    Chunk4C *temp_a3_105;
    Gfx *temp_s0_137;
    Gfx *temp_s0_144;
    Gfx *temp_s0_156;
    Gfx *temp_s1_32;
    Gfx *temp_s1_35;
    Gfx *temp_s1_37;
    Gfx *temp_s1_40;
    Gfx *var_s0_28;
    Struct807F70B0 *var_v0_107;
    s32 temp_t4_88;
    s32 var_s3_86;
    s32 var_t1_84;
    s32 var_v1_99;

    arg0->words.w0 = 0xE7000000;
    arg0->words.w1 = 0;
    var_t0_25 = &chunk_array_pointer[arg1];
    var_s0_28 = arg0 + 8;
    if (var_t0_25->visible != 2) {
        temp_s1_32 = var_s0_28;
        if ((u8) arg2 != 0) {
            temp_s1_35 = var_s0_28;
            if ((u8) arg2 != 1) {
                temp_s1_37 = var_s0_28;
                if ((u8) arg2 != 2) {
                    temp_s1_40 = var_s0_28;
                    if ((u8) arg2 != 3) {

                    } else {
                        M2C_FIELD(arg0, s32 *, 8) = 0xDE000000;
                        var_s0_28 += 8;
                        temp_s1_40->words.w1 = osVirtualToPhysical((void *) chunk_array_pointer[arg1].unk38);
                    }
                } else {
                    M2C_FIELD(arg0, s32 *, 8) = 0xDE000000;
                    var_s0_28 += 8;
                    temp_s1_37->words.w1 = osVirtualToPhysical((void *) chunk_array_pointer[arg1].unk34);
                }
            } else {
                M2C_FIELD(arg0, s32 *, 8) = 0xDE000000;
                var_s0_28 += 8;
                temp_s1_35->words.w1 = osVirtualToPhysical((void *) chunk_array_pointer[arg1].unk30);
            }
        } else {
            M2C_FIELD(arg0, s32 *, 8) = 0xDE000000;
            var_s0_28 += 8;
            temp_s1_32->words.w1 = osVirtualToPhysical((void *) chunk_array_pointer[arg1].unk2C);
        }
    } else {
        var_t1_84 = var_t0_25->unk50;
        var_s3_86 = 0;
        temp_t4_88 = (u8) arg2 * 4;
        if (var_t1_84 > 0) {
            do {
                temp_a1_91 = var_t0_25->unk4C;
                var_v1_99 = 0;
                if (M2C_FIELD((&temp_a1_91[var_s3_86] + temp_t4_88), s32 *, 4) != -1) {
                    temp_a3_105 = &temp_a1_91[var_s3_86];
                    var_v0_107 = D_global_asm_807F70B0;
                    do {
                        if (var_v0_107->unk2 == temp_a3_105->unk0) {
                            var_v1_99 = 1;
                        } else {
                            var_v0_107 += 0x1C;
                        }
                    } while (var_v1_99 == 0);
                    if ((var_v0_107->unk18 != 0) && (temp_a3_105->unk2 & (1 << (u8) arg2))) {
                        var_s0_28->words.w0 = 0xDB060018;
                        temp_s0_137 = var_s0_28 + 8;
                        var_s0_28->words.w1 = osVirtualToPhysical(M2C_FIELD((&chunk_array_pointer[arg1].unk4C[var_s3_86] + temp_t4_88), void **, 0x14));
                        temp_s0_144 = temp_s0_137 + 8;
                        temp_s0_137->words.w1 = 0;
                        M2C_FIELD(var_s0_28, s32 *, 8) = 0xE7000000;
                        M2C_FIELD(temp_s0_137, s32 *, 8) = 0xDE000000;
                        temp_s0_156 = temp_s0_144 + 8;
                        temp_s0_144->words.w1 = osVirtualToPhysical(M2C_FIELD((&chunk_array_pointer[arg1].unk4C[var_s3_86] + temp_t4_88), void **, 4));
                        M2C_FIELD(temp_s0_144, s32 *, 8) = 0xE7000000;
                        temp_s0_156->words.w1 = 0;
                        var_s0_28 = temp_s0_156 + 8;
                        var_t0_25 = &chunk_array_pointer[arg1];
                        var_t1_84 = var_t0_25->unk50;
                    }
                }
                var_s3_86 += 1;
            } while (var_s3_86 < var_t1_84);
        }
    }
    return var_s0_28;
}
#endif

void func_global_asm_80656E58(s16 arg0, s16 arg1, u8 arg2, u8 arg3) {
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

s32 func_global_asm_806574B8(s32);                  /* extern */
s32 func_global_asm_80658134(s32, f32, f32, f32);   /* extern */

extern Struct807F6C0C *D_global_asm_807F6C0C;
extern s32 D_global_asm_807F6C10;
extern Struct807F6C1C *D_global_asm_807F6C1C;
extern s32 D_global_asm_807F6C20;
extern u8 *D_global_asm_807F6C2C;
extern s16 D_global_asm_807F6C30[];
extern u8 D_global_asm_807F7078[];

void func_global_asm_80656F14(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, f32 arg7, f32 arg8) {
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

    func_global_asm_8065756C(arg0);
    for (var_s2 = 0; var_s2 < D_global_asm_807F6C20; var_s2++) {
        if ((arg0 == D_global_asm_807F6C1C[var_s2].unk2) && (!func_global_asm_80655CF8(D_global_asm_807F6C1C[var_s2].unk4, arg1))) {
            if (D_global_asm_807F6C1C[var_s2].unk9) {
                D_global_asm_807F6C1C[var_s2].unk8 = 1;
                temp_s1 = var_s2 / 2;
                if (func_global_asm_806574B8(temp_s1)) {
                    cond3 = func_global_asm_806575D0(temp_s1, arg6, arg7, arg8);
                    if (cond3) {
                        spB0 = arg4;
                        spB8 = arg2;
                        spB4 = arg3;
                        spAC = arg5;
                    } else if (func_global_asm_80658000(temp_s1, arg6, arg7, arg8, D_global_asm_807F6C1C[var_s2].unk6)) {
                        cond1 = func_global_asm_80658134(temp_s1, arg6, arg7, arg8);
                        if (cond1) {
                            func_global_asm_80658624(cond1, &spC8, &spC4, &spC0, &spBC);
                            cond2 = func_global_asm_80657F14(spC8, spC4, spC0, spBC, arg2, arg3, arg4, arg5, &spB8, &spB4, &spB0, &spAC);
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
                        if ((var_v1 != 0) && (func_global_asm_80658000(temp_s1, arg6, arg7, arg8, D_global_asm_807F6C0C[var_s0].unk4))) {
                            temp_v0 = func_global_asm_80658134(temp_s1, arg6, arg7, arg8);
                            if (temp_v0) {
                                func_global_asm_80658624(temp_v0, &spC8, &spC4, &spC0, &spBC);
                                if (func_global_asm_80657F14(spC8, spC4, spC0, spBC, arg2, arg3, arg4, arg5, &spB8, &spB4, &spB0, &spAC) != 0) {
                                    func_global_asm_80657508(var_s0);
                                }
                            }
                        }
                        if (func_global_asm_80663040(var_s2)) {
                            temp_v0 = func_global_asm_80658134(temp_s1, arg6, arg7, arg8);
                            if (temp_v0) {
                                func_global_asm_80658624(temp_v0, &spC8, &spC4, &spC0, &spBC);
                                if (func_global_asm_80657F14(spC8, spC4, spC0, spBC, arg2, arg3, arg4, arg5, &spB8, &spB4, &spB0, &spAC)) {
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
                            func_global_asm_80657E24(spB8, spB4, spB0, spAC,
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
                            func_global_asm_80656F14(temp_s1, arg1 + 1, spB8, spB4, spB0, spAC, arg6, arg7, arg8);
                        }
                    }
                }
            }
        }
    }
}

extern u8 D_global_asm_807F7060[];
extern u8 D_global_asm_807F7070;

s32 func_global_asm_806574B8(s32 arg0) {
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

void func_global_asm_80657508(s32 arg0) {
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

void func_global_asm_8065756C(s16 arg0) {
    s32 i;

    for (i = 0; i < D_global_asm_807F6C80; i++) {
        if (D_global_asm_807F6C58[i] == arg0) {
            return;
        }
    }
    D_global_asm_807F6C58[D_global_asm_807F6C80++] = arg0;
}

u8 func_global_asm_806575D0(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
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
        func_global_asm_80657CB0(arg0, arg1, arg2, arg3, &sp7C, &sp78, &sp74);
        func_global_asm_80657974(arg0, sp7C, sp78, sp74, &sp4C);
        if (func_global_asm_8065776C(&sp4C) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

#if 1 // NMDRAFT func_global_asm_8065776C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_8065776C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_8065776C(void *arg0) {
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 temp_f0_9;
    f32 temp_f12_30;
    f32 temp_f22_38;
    f32 temp_f24_37;
    f32 temp_f2_31;
    f32 temp_f30_10;
    f32 var_f12_51;
    f32 var_f14_53;
    f32 var_f16_22;
    f32 var_f18_21;
    f32 var_f26_18;
    f32 var_f28_20;
    f32 var_f8_67;
    f64 temp_f0_97;
    f64 temp_f2_110;
    s32 var_v0_23;

    temp_f0_9 = M2C_FIELD(arg0, f32 *, 0);
    temp_f30_10 = M2C_FIELD(arg0, f32 *, 8);
    var_f26_18 = sp6C;
    var_f28_20 = sp68;
    var_f18_21 = sp60;
    var_f16_22 = sp64;
    var_v0_23 = 0;
    sp74 = (f32) ((f64) (temp_f30_10 + temp_f0_9) * 0.5);
    temp_f12_30 = M2C_FIELD(arg0, f32 *, 0x10);
    temp_f2_31 = M2C_FIELD(arg0, f32 *, 0x18);
    sp70 = (f32) ((f64) (temp_f2_31 + temp_f12_30) * 0.5);
    temp_f24_37 = M2C_FIELD(arg0, f32 *, 0x24);
    temp_f22_38 = M2C_FIELD(arg0, f32 *, 0x20);
    sp40 = temp_f0_9;
    sp38 = temp_f12_30;
    sp3C = temp_f2_31;
loop_1:
    switch (var_v0_23) {                            /* irregular */
    default:
        var_f12_51 = temp_f22_38 - var_f16_22;
        var_f14_53 = temp_f24_37 - var_f18_21;
        break;
    case 0:
        var_f18_21 = sp38;
        var_f16_22 = sp40;
        var_f14_53 = temp_f24_37 - var_f18_21;
        var_f12_51 = temp_f22_38 - var_f16_22;
        var_f26_18 = M2C_FIELD(arg0, f32 *, 4) - var_f16_22;
        var_f28_20 = M2C_FIELD(arg0, f32 *, 0x14) - var_f18_21;
        break;
    case 1:
        var_f16_22 = M2C_FIELD(arg0, f32 *, 4);
        var_f18_21 = M2C_FIELD(arg0, f32 *, 0x14);
        var_f8_67 = sp3C;
        var_f26_18 = temp_f30_10 - var_f16_22;
        var_f12_51 = temp_f22_38 - var_f16_22;
        var_f14_53 = temp_f24_37 - var_f18_21;
block_10:
        var_f28_20 = var_f8_67 - var_f18_21;
        break;
    case 2:
        var_f18_21 = sp3C;
        var_f16_22 = temp_f30_10;
        var_f12_51 = temp_f22_38 - temp_f30_10;
        var_f14_53 = temp_f24_37 - var_f18_21;
        var_f26_18 = M2C_FIELD(arg0, f32 *, 0xC) - temp_f30_10;
        var_f28_20 = M2C_FIELD(arg0, f32 *, 0x1C) - var_f18_21;
        break;
    case 3:
        var_f16_22 = M2C_FIELD(arg0, f32 *, 0xC);
        var_f18_21 = M2C_FIELD(arg0, f32 *, 0x1C);
        var_f8_67 = sp38;
        var_f26_18 = sp40 - var_f16_22;
        var_f12_51 = temp_f22_38 - var_f16_22;
        var_f14_53 = temp_f24_37 - var_f18_21;
        goto block_10;
    }
    var_v0_23 += 1;
    temp_f0_97 = (f64) ((var_f12_51 * var_f28_20) - (var_f14_53 * var_f26_18));
    if (temp_f0_97 != 0.0) {
        temp_f2_110 = (f64) (((sp74 - var_f16_22) * var_f28_20) - ((sp70 - var_f18_21) * var_f26_18));
        if (temp_f0_97 > 0.0) {
            if (temp_f2_110 <= 0.0) {
                return 0;
            }
            goto block_17;
        }
        if (temp_f2_110 >= 0.0) {
            return 0;
        }
        goto block_17;
    }
block_17:
    if (var_v0_23 == 4) {
        sp68 = var_f28_20;
        sp6C = var_f26_18;
        sp60 = var_f18_21;
        sp64 = var_f16_22;
        return 1;
    }
    goto loop_1;
}
#endif

void func_global_asm_80657974(s32 arg0, f32 arg1, f32 arg2, f32 arg3, Struct80657974_arg4* arg4) {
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


void func_global_asm_80657CB0(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 *arg4, f32 *arg5, f32 *arg6) {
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

void func_global_asm_80657E24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8, s32 *arg9, s32 *argA, s32 *argB) {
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

s32 func_global_asm_80657F14(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8, s32 *arg9, s32 *argA, s32 *argB) {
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

u8 func_global_asm_80658000(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4) {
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

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80658134)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_80658134.s")
#else
extern Struct807F6D78 D_global_asm_807F6C88[4];
extern Struct807F6D78 D_global_asm_807F6E68[];
extern Struct807F6D78 D_global_asm_807F6F58[];
void func_global_asm_806582F8(Struct807F6D78 *in, Struct807F6D78 *out, s32 count, s32 *outCount, s32 plane);

// Clips quad arg0 against five planes (0-4), ping-ponging between two vertex
// buffers; returns the vertex count left in D_global_asm_807F6D78, 0 if < 3.
// Written from the original asm: Donkey-Kong-64-Recompiled's version drops
// plane 1 and 3 (its widescreen change) and copies between passes.
s32 func_global_asm_80658134(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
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
    func_global_asm_806582F8(D_global_asm_807F6C88, D_global_asm_807F6E68, 4, &countA, 0);
    if (countA == 0) {
        return 0;
    }
    func_global_asm_806582F8(D_global_asm_807F6E68, D_global_asm_807F6F58, countA, &countB, 1);
    if (countB == 0) {
        return 0;
    }
    func_global_asm_806582F8(D_global_asm_807F6F58, D_global_asm_807F6E68, countB, &countA, 2);
    if (countA == 0) {
        return 0;
    }
    func_global_asm_806582F8(D_global_asm_807F6E68, D_global_asm_807F6F58, countA, &countB, 3);
    if (countB == 0) {
        return 0;
    }
    func_global_asm_806582F8(D_global_asm_807F6F58, D_global_asm_807F6D78, countB, &countA, 4);
    if (countA < 3) {
        countA = 0;
    }
    return countA;
}
#endif

#if 1 // NMDRAFT func_global_asm_806582F8
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_806582F8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_806582F8(f32 (*arg0)[4], s32 arg1, s32 arg2, s32 *arg3, s32 arg4) {
    M2C_UNK sp7C;
    f32 (*temp_s4_31)[4];
    f32 (*temp_s7_46)[4];
    f32 (*var_s1_22)[4];
    f32 (*var_s2_32)[4];
    f64 temp_f0_43;
    f64 temp_f12_39;
    f64 temp_f14_42;
    f64 temp_f18_66;
    f64 temp_f2_36;
    s32 var_s3_21;
    s32 var_s6_24;
    void *temp_a0_112;
    void *temp_s0_72;

    var_s3_21 = 0;
    var_s1_22 = ((arg2 * 0xC) + arg0) - 0xC;
    var_s6_24 = 0;
    if (arg2 > 0) {
        temp_s4_31 = D_global_asm_807F5E68[arg4];
        var_s2_32 = arg0;
        do {
            temp_f2_36 = M2C_FIELD(temp_s4_31, f64 *, 0x20);
            temp_f12_39 = M2C_FIELD(temp_s4_31, f64 *, 0x28);
            temp_f14_42 = M2C_FIELD(temp_s4_31, f64 *, 0x30);
            temp_f0_43 = M2C_FIELD(temp_s4_31, f64 *, 0x38);
            temp_s7_46 = var_s2_32;
            temp_f18_66 = temp_f0_43 + ((temp_f2_36 * (f64) var_s1_22[0][0]) + (temp_f12_39 * (f64) var_s1_22[0][1]) + (temp_f14_42 * (f64) var_s1_22[0][2]));
            if ((temp_f0_43 + ((temp_f2_36 * (f64) var_s2_32[0][0]) + (temp_f12_39 * (f64) var_s2_32[0][1]) + (temp_f14_42 * (f64) var_s2_32[0][2]))) >= 0.0) {
                temp_s0_72 = (var_s3_21 * 0xC) + arg1;
                if (temp_f18_66 >= 0.0) {
                    memcpy(temp_s0_72, var_s2_32, 0xCU);
                    var_s3_21 += 1;
                } else {
                    func_global_asm_8065850C(var_s1_22, var_s2_32, arg4, (f32 (*)[4]) &sp7C);
                    memcpy(temp_s0_72, &sp7C, 0xCU);
                    var_s3_21 = var_s3_21 + 1 + 1;
                    memcpy(temp_s0_72 + 0xC, var_s2_32, 0xCU);
                }
            } else if (temp_f18_66 >= 0.0) {
                func_global_asm_8065850C(var_s1_22, var_s2_32, arg4, (f32 (*)[4]) &sp7C);
                temp_a0_112 = (var_s3_21 * 0xC) + arg1;
                var_s3_21 += 1;
                memcpy(temp_a0_112, &sp7C, 0xCU);
            }
            var_s6_24 += 1;
            var_s2_32 += 0xC;
            var_s1_22 = temp_s7_46;
        } while (var_s6_24 != arg2);
    }
    *arg3 = var_s3_21;
}
#endif

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8065850C)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_55B20/func_global_asm_8065850C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8065850C(f32 (*arg0)[4], f32 (*arg1)[4], s32 arg2, f32 (*arg3)[4]) {
    f32 sp24;
    f32 (*temp_v0_10)[4];
    f32 temp_f12_7;
    f32 temp_f18_12;
    f32 temp_f18_50;
    f32 temp_f22_17;
    f32 temp_f22_59;
    f64 temp_f14_13;
    f64 temp_f16_14;
    f64 temp_f20_18;
    f64 temp_f24_43;
    f64 temp_f2_11;

    temp_f12_7 = arg0[0][0];
    temp_v0_10 = D_global_asm_807F5E68[arg2];
    temp_f2_11 = M2C_FIELD(temp_v0_10, f64 *, 0x20);
    temp_f18_12 = arg0[0][1];
    temp_f14_13 = (f64) temp_f12_7;
    temp_f16_14 = M2C_FIELD(temp_v0_10, f64 *, 0x28);
    temp_f22_17 = arg0[0][2];
    temp_f20_18 = M2C_FIELD(temp_v0_10, f64 *, 0x30);
    sp24 = arg1[0][0];
    temp_f24_43 = (M2C_FIELD(temp_v0_10, f64 *, 0x38) + ((temp_f2_11 * temp_f14_13) + (temp_f16_14 * (f64) temp_f18_12) + (temp_f20_18 * (f64) temp_f22_17))) / (((f64) (temp_f22_17 - arg1[0][2]) * temp_f20_18) + ((temp_f2_11 * (f64) (temp_f12_7 - sp24)) + (temp_f16_14 * (f64) (temp_f18_12 - arg1[0][1]))));
    arg3[0][0] = (f32) (((f64) (sp24 - temp_f12_7) * temp_f24_43) + temp_f14_13);
    temp_f18_50 = arg0[0][1];
    arg3[0][1] = (f32) (((f64) (arg1[0][1] - temp_f18_50) * temp_f24_43) + (f64) temp_f18_50);
    temp_f22_59 = arg0[0][2];
    arg3[0][2] = (f32) (((f64) (arg1[0][2] - temp_f22_59) * temp_f24_43) + (f64) temp_f22_59);
}
#endif

/*
// TODO: oof
void func_global_asm_8065850C(f32 arg0[4][4], f32 arg1[4][4], s32 arg2, f32 arg3[4][4]) {
    f32 (*temp_v0)[4];
    f64 temp_f24;

    temp_v0 = &D_global_asm_807F5E68[arg2][0][0];
    temp_f24 = (temp_v0[3][2] + ((temp_v0[2][0] * arg0[0][0]) + (temp_v0[2][2] * arg0[0][1]) + (temp_v0[3][0] * arg0[0][2]))) / (((arg0[0][2] - arg1[0][2]) * temp_v0[3][0]) + ((temp_v0[2][0] * (arg0[0][0] - arg1[0][0])) + (temp_v0[2][2] * (arg0[0][1] - arg1[0][1]))));
    arg3[0][0] = ((arg1[0][0] - arg0[0][0]) * temp_f24) + arg0[0][0];
    arg3[0][1] = ((arg1[0][1] - arg0[0][1]) * temp_f24) + arg0[0][1];
    arg3[0][2] = ((arg1[0][2] - arg0[0][2]) * temp_f24) + arg0[0][2];
}
*/

void func_global_asm_80658624(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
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
        var_s3 |= func_global_asm_80626F8C(D_global_asm_807F6D78[i].unk0, D_global_asm_807F6D78[i].unk4, D_global_asm_807F6D78[i].unk8, &sp7C, &sp78, 0, 1.0f, cc_player_index);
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

void func_global_asm_80658930(Pointer20File *);

void func_global_asm_806588E0(s32 fileIndex) {
    void *file = getPointerTableFile(TABLE_20_UNKNOWN, fileIndex, 1, 1);
    func_global_asm_80658930(file);
    if (file) {
        func_global_asm_8066B434(file, 0xBED, 0x22);
    }
}


void func_global_asm_80651708(s32);
// extern Pointer20Struct *D_807F70B8[];

void func_global_asm_80658930(Pointer20File *arg0) {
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
        func_global_asm_80651708(id);
    }
}


s16 func_global_asm_80658B08(s8 arg0, u8 *arg1, s16 arg2) {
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

void func_global_asm_80658BD0(void) {
    s32 i;
    for (i = 0; i < 10; i++) {
        D_global_asm_807F7290[i].unk10 = 0;
    }
}

void func_global_asm_80658C10(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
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

void func_global_asm_80658CCC(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if ((D_global_asm_807F7290[i].unk10 != 0) && (object_timer == D_global_asm_807F7290[i].unkC)) {
            if (func_global_asm_807009F4(func_global_asm_80700AE4(D_global_asm_807F7290[i].unk4, D_global_asm_807F7290[i].unk6)) <= (f32)D_global_asm_807F7290[i].unk8) {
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

u8 func_global_asm_80658DAC(s32 arg0) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (arg0 == D_global_asm_807F7290[i].unk0) {
            return D_global_asm_807F7290[i].unk11;
        }
    }
    return 0;
}

void func_global_asm_80658E58(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_global_asm_807F7358 = arg0;
    D_global_asm_807F735A = arg1;
    D_global_asm_807F735C = arg2;
    D_global_asm_807F735E = arg3;
}

s32 func_global_asm_80658E8C(f32 arg0, f32 arg1, f32 arg2, u8 arg3, u8 arg4) {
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

    func_global_asm_80626F8C(arg0, arg1, arg2, &sp44, &sp40, 0, 1.0f, cc_player_index);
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
