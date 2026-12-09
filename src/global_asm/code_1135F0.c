#include "common.h"

extern uSprite *D_global_asm_807550D0;

extern s16 D_global_asm_807FD9D0; //sx
extern s16 D_global_asm_807FD9D2; //sy
extern u8 D_global_asm_807FD9D4;  //fx
extern u8 D_global_asm_807FD9D5;  //fy

// Displaylist stuff
#if 1 // NMDRAFT func_global_asm_8070E8F0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_1135F0/func_global_asm_8070E8F0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8070E8F0(s32 **arg0, uSprite *arg1) {
    void *sp94;
    s32 *sp90;
    void *sp74;
    void *sp60;
    void *sp5C;
    void *sp58;
    void *sp40;
    void *sp3C;
    void *sp24;
    s32 *sp20;
    void *sp8;
    s32 *sp4;
    s16 temp_a3_22;
    s32 *temp_v0_117;
    s32 *temp_v0_527;
    s32 *temp_v0_631;
    s32 *temp_v0_6;
    s32 *var_t9_141;
    s32 *var_v0_152;
    s32 temp_a1_378;
    s32 temp_a1_588;
    s32 temp_t1_172;
    s32 temp_t4_24;
    s32 temp_t6_617;
    s32 temp_t7_203;
    s32 temp_t7_407;
    s32 temp_v1_199;
    s32 temp_v1_403;
    s32 temp_v1_613;
    s32 var_t8_151;
    u32 temp_a2_286;
    u32 temp_t2_287;
    u32 temp_t2_68;
    u32 temp_t2_84;
    u32 temp_t9_494;
    u32 temp_v1_262;
    u32 temp_v1_469;
    u32 var_a0_291;
    u32 var_a0_498;
    u32 var_a0_88;
    u32 var_a1_282;
    u32 var_a1_489;
    u32 var_a1_80;
    u32 var_v1_298;
    u32 var_v1_505;
    u32 var_v1_95;
    u8 temp_v1_19;
    void *temp_v0_113;
    void *temp_v0_176;
    void *temp_v0_179;
    void *temp_v0_190;
    void *temp_v0_205;
    void *temp_v0_213;
    void *temp_v0_216;
    void *temp_v0_252;
    void *temp_v0_258;
    void *temp_v0_272;
    void *temp_v0_280;
    void *temp_v0_313;
    void *temp_v0_320;
    void *temp_v0_381;
    void *temp_v0_391;
    void *temp_v0_394;
    void *temp_v0_409;
    void *temp_v0_417;
    void *temp_v0_421;
    void *temp_v0_459;
    void *temp_v0_465;
    void *temp_v0_479;
    void *temp_v0_487;
    void *temp_v0_50;
    void *temp_v0_523;
    void *temp_v0_54;
    void *temp_v0_591;
    void *temp_v0_601;
    void *temp_v0_604;
    void *temp_v0_619;
    void *temp_v0_627;
    void *temp_v0_70;
    void *temp_v0_78;

    temp_v0_6 = *arg0;
    D_global_asm_807550D0 = arg1;
    D_global_asm_807FD9D0 = 0x400;
    D_global_asm_807FD9D2 = 0x400;
    D_global_asm_807FD9D4 = 0;
    D_global_asm_807FD9D5 = 0;
    temp_v1_19 = (u8) D_global_asm_807550D0->s.SourceImageBitSize;
    temp_a3_22 = D_global_asm_807550D0->s.Stride;
    temp_t4_24 = D_global_asm_807550D0->s.SubImageHeight + D_global_asm_807550D0->s.SourceImageOffsetT;
    switch (temp_v1_19) {                           /* irregular */
    case 1:
        if (!(temp_a3_22 & 7)) {
            M2C_FIELD(temp_v0_6, s32 *, 0) = (((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xFD000000 | 0x100000;
            temp_v0_50 = temp_v0_6 + 8;
            M2C_FIELD(temp_v0_6, void **, 4) = (void *) D_global_asm_807550D0->s.SourceImagePointer;
            temp_v0_54 = temp_v0_50 + 8;
            M2C_FIELD(temp_v0_6, s32 *, 8) = (s32) ((((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xF5000000 | 0x100000);
            M2C_FIELD(temp_v0_50, s32 *, 4) = 0x07080200;
            temp_t2_68 = ((u32) ((temp_a3_22 * temp_t4_24) + 1) >> 1) - 1;
            temp_v0_70 = temp_v0_54 + 8;
            M2C_FIELD(temp_v0_50, s32 *, 8) = 0xE6000000;
            M2C_FIELD(temp_v0_54, s32 *, 4) = 0;
            M2C_FIELD(temp_v0_54, s32 *, 8) = 0xF3000000;
            temp_v0_78 = temp_v0_70 + 8;
            if (temp_t2_68 < 0x7FFU) {
                var_a1_80 = temp_t2_68;
            } else {
                var_a1_80 = 0x7FF;
            }
            temp_t2_84 = (u32) temp_a3_22 >> 3;
            if (temp_t2_84 == 0) {
                var_a0_88 = 1;
            } else {
                var_a0_88 = temp_t2_84;
            }
            if (temp_t2_84 == 0) {
                var_v1_95 = 1;
            } else {
                var_v1_95 = temp_t2_84;
            }
            M2C_FIELD(temp_v0_70, s32 *, 4) = (s32) ((((u32) (var_a0_88 + 0x7FF) / var_v1_95) & 0xFFF) | 0x07000000 | ((var_a1_80 & 0xFFF) << 0xC));
            M2C_FIELD(temp_v0_70, s32 *, 8) = 0xE7000000;
            M2C_FIELD(temp_v0_78, s32 *, 4) = 0;
            temp_v0_113 = temp_v0_78 + 8;
            sp94 = temp_v0_113;
            temp_v0_117 = temp_v0_113 + 8;
            M2C_FIELD(sp94, s32 *, 0) = (s32) ((((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xF5000000 | 0x80000 | ((((u32) (temp_a3_22 + 7) >> 3) & 0x1FF) << 9));
            M2C_FIELD(sp94, s32 *, 4) = (s32) ((((s32) D_global_asm_807550D0->s.TlutPointer & 0xF) << 0x14) | 0x80000 | 0x200);
            sp90 = temp_v0_117;
            var_t9_141 = sp90;
            *var_t9_141 = 0xF2000000;
            var_t8_151 = ((((temp_a3_22 - 1) * 4) & 0xFFF) << 0xC) | (((temp_t4_24 - 1) * 4) & 0xFFF);
            var_v0_152 = temp_v0_117 + 8;
block_40:
            M2C_FIELD(var_t9_141, s32 *, 4) = var_t8_151;
        } else {
            M2C_FIELD(temp_v0_6, s32 *, 0) = (((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xFD000000 | 0x80000 | ((temp_a3_22 - 1) & 0xFFF);
            temp_t1_172 = (((u32) (temp_a3_22 + 8) >> 3) & 0x1FF) << 9;
            M2C_FIELD(temp_v0_6, void **, 4) = (void *) D_global_asm_807550D0->s.SourceImagePointer;
            temp_v0_176 = temp_v0_6 + 8;
            temp_v0_179 = temp_v0_176 + 8;
            M2C_FIELD(temp_v0_6, s32 *, 8) = (s32) ((((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xF5000000 | 0x80000 | temp_t1_172);
            M2C_FIELD(temp_v0_176, s32 *, 4) = 0x07080200;
            temp_v0_190 = temp_v0_179 + 8;
            M2C_FIELD(temp_v0_176, s32 *, 8) = 0xE6000000;
            M2C_FIELD(temp_v0_179, s32 *, 4) = 0;
            M2C_FIELD(temp_v0_179, s32 *, 8) = 0xF4000000;
            temp_v1_199 = ((temp_a3_22 * 4) & 0xFFF) << 0xC;
            temp_t7_203 = (temp_t4_24 * 4) & 0xFFF;
            temp_v0_205 = temp_v0_190 + 8;
            M2C_FIELD(temp_v0_190, s32 *, 4) = (s32) (temp_v1_199 | 0x07000000 | temp_t7_203);
            M2C_FIELD(temp_v0_190, s32 *, 8) = 0xE7000000;
            M2C_FIELD(temp_v0_205, s32 *, 4) = 0;
            temp_v0_213 = temp_v0_205 + 8;
            temp_v0_216 = temp_v0_213 + 8;
            M2C_FIELD(temp_v0_205, s32 *, 8) = (s32) ((((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xF5000000 | 0x80000 | temp_t1_172);
            M2C_FIELD(temp_v0_213, s32 *, 4) = (s32) ((((s32) D_global_asm_807550D0->s.TlutPointer & 0xF) << 0x14) | 0x80000 | 0x200);
            sp74 = temp_v0_216;
            var_v0_152 = temp_v0_216 + 8;
            M2C_FIELD(sp74, s32 *, 0) = 0xF2000000;
            M2C_FIELD(sp74, s32 *, 4) = (s32) (temp_v1_199 | temp_t7_203);
        }
block_41:
        *arg0 = var_v0_152;
        return;
    case 2:
        if (!(temp_a3_22 & 3)) {
            M2C_FIELD(temp_v0_6, s32 *, 0) = (((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xFD000000 | 0x100000;
            temp_v0_252 = temp_v0_6 + 8;
            M2C_FIELD(temp_v0_6, void **, 4) = (void *) D_global_asm_807550D0->s.SourceImagePointer;
            temp_v0_258 = temp_v0_252 + 8;
            temp_v1_262 = (temp_a3_22 * temp_t4_24) - 1;
            M2C_FIELD(temp_v0_6, s32 *, 8) = (s32) ((((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xF5000000 | 0x100000);
            M2C_FIELD(temp_v0_252, s32 *, 4) = 0x07080200;
            temp_v0_272 = temp_v0_258 + 8;
            M2C_FIELD(temp_v0_252, s32 *, 8) = 0xE6000000;
            M2C_FIELD(temp_v0_258, s32 *, 4) = 0;
            M2C_FIELD(temp_v0_258, s32 *, 8) = 0xF3000000;
            temp_v0_280 = temp_v0_272 + 8;
            if (temp_v1_262 < 0x7FFU) {
                var_a1_282 = temp_v1_262;
            } else {
                var_a1_282 = 0x7FF;
            }
            temp_a2_286 = temp_a3_22 * 2;
            temp_t2_287 = temp_a2_286 >> 3;
            if (temp_t2_287 == 0) {
                var_a0_291 = 1;
            } else {
                var_a0_291 = temp_t2_287;
            }
            if (temp_t2_287 == 0) {
                var_v1_298 = 1;
            } else {
                var_v1_298 = temp_t2_287;
            }
            M2C_FIELD(temp_v0_272, s32 *, 4) = (s32) ((((u32) (var_a0_291 + 0x7FF) / var_v1_298) & 0xFFF) | 0x07000000 | ((var_a1_282 & 0xFFF) << 0xC));
            sp60 = temp_v0_280;
            temp_v0_313 = temp_v0_280 + 8;
            M2C_FIELD(sp60, s32 *, 0) = 0xE7000000;
            M2C_FIELD(sp60, s32 *, 4) = 0;
            sp5C = temp_v0_313;
            temp_v0_320 = temp_v0_313 + 8;
            M2C_FIELD(sp5C, s32 *, 0) = (s32) ((((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xF5000000 | 0x100000 | ((((u32) (temp_a2_286 + 7) >> 3) & 0x1FF) << 9));
            M2C_FIELD(sp5C, s32 *, 4) = (s32) ((((s32) D_global_asm_807550D0->s.TlutPointer & 0xF) << 0x14) | 0x80000 | 0x200);
            sp58 = temp_v0_320;
            M2C_FIELD(sp58, s32 *, 0) = 0xF2000000;
            var_v0_152 = temp_v0_320 + 8;
            M2C_FIELD(sp58, s32 *, 4) = (s32) (((((temp_a3_22 - 1) * 4) & 0xFFF) << 0xC) | (((temp_t4_24 - 1) * 4) & 0xFFF));
        } else {
            M2C_FIELD(temp_v0_6, s32 *, 0) = (((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xFD000000 | 0x100000 | ((temp_a3_22 - 1) & 0xFFF);
            M2C_FIELD(temp_v0_6, void **, 4) = (void *) D_global_asm_807550D0->s.SourceImagePointer;
            temp_a1_378 = (((u32) ((temp_a3_22 * 2) + 9) >> 3) & 0x1FF) << 9;
            temp_v0_381 = temp_v0_6 + 8;
            M2C_FIELD(temp_v0_6, s32 *, 8) = (s32) ((((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xF5000000 | 0x100000 | temp_a1_378);
            temp_v0_391 = temp_v0_381 + 8;
            M2C_FIELD(temp_v0_381, s32 *, 4) = 0x07080200;
            temp_v0_394 = temp_v0_391 + 8;
            M2C_FIELD(temp_v0_381, s32 *, 8) = 0xE6000000;
            M2C_FIELD(temp_v0_391, s32 *, 4) = 0;
            M2C_FIELD(temp_v0_391, s32 *, 8) = 0xF4000000;
            temp_v1_403 = ((temp_a3_22 * 4) & 0xFFF) << 0xC;
            temp_t7_407 = (temp_t4_24 * 4) & 0xFFF;
            temp_v0_409 = temp_v0_394 + 8;
            M2C_FIELD(temp_v0_394, s32 *, 4) = (s32) (temp_v1_403 | 0x07000000 | temp_t7_407);
            M2C_FIELD(temp_v0_394, s32 *, 8) = 0xE7000000;
            M2C_FIELD(temp_v0_409, s32 *, 4) = 0;
            temp_v0_417 = temp_v0_409 + 8;
            sp40 = temp_v0_417;
            temp_v0_421 = temp_v0_417 + 8;
            M2C_FIELD(sp40, s32 *, 0) = (s32) ((((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xF5000000 | 0x100000 | temp_a1_378);
            M2C_FIELD(sp40, s32 *, 4) = (s32) ((((s32) D_global_asm_807550D0->s.TlutPointer & 0xF) << 0x14) | 0x80000 | 0x200);
            sp3C = temp_v0_421;
            M2C_FIELD(sp3C, s32 *, 0) = 0xF2000000;
            var_v0_152 = temp_v0_421 + 8;
            M2C_FIELD(sp3C, s32 *, 4) = (s32) (temp_v1_403 | temp_t7_407);
        }
        goto block_41;
    case 3:
        if (!(temp_a3_22 & 1)) {
            M2C_FIELD(temp_v0_6, s32 *, 0) = (((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xFD000000 | 0x180000;
            temp_v0_459 = temp_v0_6 + 8;
            M2C_FIELD(temp_v0_6, void **, 4) = (void *) D_global_asm_807550D0->s.SourceImagePointer;
            temp_v0_465 = temp_v0_459 + 8;
            temp_v1_469 = (temp_a3_22 * temp_t4_24) - 1;
            M2C_FIELD(temp_v0_6, s32 *, 8) = (s32) ((((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xF5000000 | 0x180000);
            M2C_FIELD(temp_v0_459, s32 *, 4) = 0x07080200;
            temp_v0_479 = temp_v0_465 + 8;
            M2C_FIELD(temp_v0_459, s32 *, 8) = 0xE6000000;
            M2C_FIELD(temp_v0_465, s32 *, 4) = 0;
            M2C_FIELD(temp_v0_465, s32 *, 8) = 0xF3000000;
            temp_v0_487 = temp_v0_479 + 8;
            if (temp_v1_469 < 0x7FFU) {
                var_a1_489 = temp_v1_469;
            } else {
                var_a1_489 = 0x7FF;
            }
            temp_t9_494 = (u32) (temp_a3_22 * 4) >> 3;
            if (temp_t9_494 == 0) {
                var_a0_498 = 1;
            } else {
                var_a0_498 = temp_t9_494;
            }
            if (temp_t9_494 == 0) {
                var_v1_505 = 1;
            } else {
                var_v1_505 = temp_t9_494;
            }
            M2C_FIELD(temp_v0_479, s32 *, 4) = (s32) ((((u32) (var_a0_498 + 0x7FF) / var_v1_505) & 0xFFF) | 0x07000000 | ((var_a1_489 & 0xFFF) << 0xC));
            M2C_FIELD(temp_v0_479, s32 *, 8) = 0xE7000000;
            M2C_FIELD(temp_v0_487, s32 *, 4) = 0;
            temp_v0_523 = temp_v0_487 + 8;
            sp24 = temp_v0_523;
            temp_v0_527 = temp_v0_523 + 8;
            M2C_FIELD(sp24, s32 *, 0) = (s32) ((((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xF5000000 | 0x180000 | ((((u32) ((temp_a3_22 * 2) + 7) >> 3) & 0x1FF) << 9));
            M2C_FIELD(sp24, s32 *, 4) = (s32) ((((s32) D_global_asm_807550D0->s.TlutPointer & 0xF) << 0x14) | 0x80000 | 0x200);
            sp20 = temp_v0_527;
            *sp20 = 0xF2000000;
            var_t9_141 = sp20;
            var_t8_151 = ((((temp_a3_22 - 1) * 4) & 0xFFF) << 0xC) | (((temp_t4_24 - 1) * 4) & 0xFFF);
            var_v0_152 = temp_v0_527 + 8;
        } else {
            M2C_FIELD(temp_v0_6, s32 *, 0) = (((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xFD000000 | 0x180000 | ((temp_a3_22 - 1) & 0xFFF);
            M2C_FIELD(temp_v0_6, void **, 4) = (void *) D_global_asm_807550D0->s.SourceImagePointer;
            temp_a1_588 = (((u32) ((temp_a3_22 * 2) + 9) >> 3) & 0x1FF) << 9;
            temp_v0_591 = temp_v0_6 + 8;
            M2C_FIELD(temp_v0_6, s32 *, 8) = (s32) ((((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xF5000000 | 0x180000 | temp_a1_588);
            temp_v0_601 = temp_v0_591 + 8;
            M2C_FIELD(temp_v0_591, s32 *, 4) = 0x07080200;
            temp_v0_604 = temp_v0_601 + 8;
            M2C_FIELD(temp_v0_591, s32 *, 8) = 0xE6000000;
            M2C_FIELD(temp_v0_601, s32 *, 4) = 0;
            M2C_FIELD(temp_v0_601, s32 *, 8) = 0xF4000000;
            temp_v1_613 = ((temp_a3_22 * 4) & 0xFFF) << 0xC;
            temp_t6_617 = (temp_t4_24 * 4) & 0xFFF;
            temp_v0_619 = temp_v0_604 + 8;
            M2C_FIELD(temp_v0_604, s32 *, 4) = (s32) (temp_v1_613 | 0x07000000 | temp_t6_617);
            M2C_FIELD(temp_v0_604, s32 *, 8) = 0xE7000000;
            M2C_FIELD(temp_v0_619, s32 *, 4) = 0;
            temp_v0_627 = temp_v0_619 + 8;
            sp8 = temp_v0_627;
            temp_v0_631 = temp_v0_627 + 8;
            M2C_FIELD(sp8, s32 *, 0) = (s32) ((((u8) D_global_asm_807550D0->s.SourceImageType & 7) << 0x15) | 0xF5000000 | 0x180000 | temp_a1_588);
            M2C_FIELD(sp8, s32 *, 4) = (s32) ((((s32) D_global_asm_807550D0->s.TlutPointer & 0xF) << 0x14) | 0x80000 | 0x200);
            sp4 = temp_v0_631;
            var_t8_151 = temp_v1_613 | temp_t6_617;
            *sp4 = 0xF2000000;
            var_t9_141 = sp4;
            var_v0_152 = temp_v0_631 + 8;
        }
        goto block_40;
    }
}
#endif

/*
void func_global_asm_8070E8F0(Gfx **arg0, uSprite *arg1) {
    Gfx *dl;
    s16 w, h;
    s16 off_s;
    s16 stride;
    s16 temp;

    dl = *arg0;
    D_global_asm_807550D0 = arg1;
    D_global_asm_807FD9D0 = 0x400;
    D_global_asm_807FD9D2 = 0x400;
    D_global_asm_807FD9D4 = 0;
    D_global_asm_807FD9D5 = 0;
    h = D_global_asm_807550D0->s.SubImageHeight;
    off_s = D_global_asm_807550D0->s.SourceImageOffsetS;
    stride = D_global_asm_807550D0->s.Stride;
    temp = h + off_s;
    switch ((u8)D_global_asm_807550D0->s.SourceImageBitSize) {
        case G_IM_SIZ_8b: //L8070E96C
            if ((stride & 7) == 0) {
                gDPLoadTextureBlock(dl++, 
                    D_global_asm_807550D0->s.SourceImagePointer, (u8)D_global_asm_807550D0->s.SourceImageType, G_IM_SIZ_8b, 
                    D_global_asm_807550D0->s.SubImageWidth, h, 
                    D_global_asm_807550D0->s.TlutPointer, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD
                );
            } else {//L8070EB34
                gDPLoadTextureBlock(dl++, 
                    D_global_asm_807550D0->s.SourceImagePointer, (u8)D_global_asm_807550D0->s.SourceImageType, G_IM_SIZ_8b, 
                    D_global_asm_807550D0->s.SubImageWidth, h, 
                    D_global_asm_807550D0->s.TlutPointer, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD
                );
            }
            break;
        case G_IM_SIZ_16b: //L8070EC7C
            if ((stride & 3) == 0) {
                gDPLoadTextureBlock(dl++, 
                    D_global_asm_807550D0->s.SourceImagePointer, (u8)D_global_asm_807550D0->s.SourceImageType, G_IM_SIZ_16b, 
                    D_global_asm_807550D0->s.SubImageWidth, h, 
                    D_global_asm_807550D0->s.TlutPointer, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD
                );
            } else {//L8070EB34
                gDPLoadTextureBlock(dl++, 
                    D_global_asm_807550D0->s.SourceImagePointer, (u8)D_global_asm_807550D0->s.SourceImageType, G_IM_SIZ_8b, 
                    D_global_asm_807550D0->s.SubImageWidth, h, 
                    D_global_asm_807550D0->s.TlutPointer, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD
                );
            }
            break;
        case G_IM_SIZ_32b: //L8070EF94
            if ((stride & 3) == 0) {
                gDPLoadTextureBlock(dl++, 
                    D_global_asm_807550D0->s.SourceImagePointer, (u8)D_global_asm_807550D0->s.SourceImageType, G_IM_SIZ_32b, 
                    D_global_asm_807550D0->s.SubImageWidth, h, 
                    D_global_asm_807550D0->s.TlutPointer, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD
                );
            } else {
                gDPLoadTextureBlock(dl++, 
                    D_global_asm_807550D0->s.SourceImagePointer, (u8)D_global_asm_807550D0->s.SourceImageType, G_IM_SIZ_8b, 
                    D_global_asm_807550D0->s.SubImageWidth, h, 
                    D_global_asm_807550D0->s.TlutPointer, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD
                );
            }
            break;
    }
}
*/

// TODO: This signature is sus
void func_global_asm_8070F2C8(s16 arg0, s16 arg1, u8 arg2, u8 arg3) {
    D_global_asm_807FD9D0 = arg0;
    D_global_asm_807FD9D2 = arg1;
    D_global_asm_807FD9D4 = arg2;
    D_global_asm_807FD9D5 = arg3;
}

// Displaylist stuff
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_8070F2FC)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_1135F0/func_global_asm_8070F2FC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8070F2FC(Gfx **arg0, s16 arg1, s16 arg2) {
    Gfx *sp20;
    s32 sp4;
    Gfx *temp_t5_115;
    Gfx *temp_v0_147;
    Gfx *temp_v0_9;
    f32 temp_f0_22;
    f32 temp_f12_34;
    f32 temp_f14_58;
    f32 temp_f2_46;
    s16 temp_t5_25;
    s16 temp_t6_39;
    s16 var_t2_105;
    s16 var_t3_123;
    s32 temp_f10_29;
    s32 temp_f10_53;
    s32 var_a0_67;
    s32 var_v1_47;

    temp_v0_9 = *arg0;
    if (D_global_asm_807550D0 != NULL) {
        temp_f0_22 = (f32) arg1 * 0.25f;
        temp_t5_25 = D_global_asm_807550D0->s.SubImageWidth;
        temp_f10_29 = (s32) temp_f0_22;
        temp_f12_34 = (f32) temp_f10_29;
        temp_t6_39 = D_global_asm_807550D0->s.SubImageHeight;
        sp4 = (s32) temp_t6_39;
        temp_f2_46 = (f32) arg2 * 0.25f;
        var_v1_47 = (s32) (((f32) D_global_asm_807550D0->s.SourceImageOffsetS - (temp_f0_22 - temp_f12_34)) * 32.0f);
        temp_f10_53 = (s32) temp_f2_46;
        temp_f14_58 = (f32) temp_f10_53;
        var_a0_67 = (s32) (((f32) D_global_asm_807550D0->s.SourceImageOffsetT - (temp_f2_46 - temp_f14_58)) * 32.0f);
        if (D_global_asm_807FD9D4 != 0) {
            var_v1_47 = (var_v1_47 + (temp_t5_25 << 5)) - 0x20;
            var_t2_105 = D_global_asm_807FD9D0 * -1;
        } else {
            var_t2_105 = D_global_asm_807FD9D0;
        }
        temp_t5_115 = temp_v0_9 + 8;
        if (D_global_asm_807FD9D5 != 0) {
            var_a0_67 = (var_a0_67 + (sp4 << 5)) - 0x20;
            var_t3_123 = D_global_asm_807FD9D2 * -1;
        } else {
            var_t3_123 = D_global_asm_807FD9D2;
        }
        temp_v0_9->words.w0 = (((s16) (s32) ((temp_f12_34 + ((f32) temp_t5_25 * (1024.0f / (f32) D_global_asm_807FD9D0))) * 4.0f) & 0xFFF) << 0xC) | 0xE4000000 | ((s16) (s32) ((temp_f14_58 + ((f32) temp_t6_39 * (1024.0f / (f32) D_global_asm_807FD9D2))) * 4.0f) & 0xFFF);
        temp_v0_9->words.w1 = (((temp_f10_29 * 4) & 0xFFF) << 0xC) | ((temp_f10_53 * 4) & 0xFFF);
        M2C_FIELD(temp_v0_9, s32 *, 8) = 0xE1000000;
        temp_t5_115->words.w1 = (var_v1_47 << 0x10) | (var_a0_67 & 0xFFFF);
        temp_v0_147 = temp_t5_115 + 8;
        sp20 = temp_v0_147;
        sp20->words.w0 = 0xF1000000;
        sp20->words.w1 = (var_t2_105 << 0x10) | (var_t3_123 & 0xFFFF);
        *arg0 = temp_v0_147 + 8;
    }
}
#endif

/*
void func_global_asm_8070F2FC(Gfx **arg0, s16 arg1, s16 arg2) {
    Gfx *dl;
    s16 temp_t5;
    s16 temp_t6;
    s16 var_t2;
    s16 var_t3;
    s32 temp_f10;
    s32 temp_f10_2;
    s32 var_a0;
    s32 var_v1;

    dl = *arg0;
    if (D_global_asm_807550D0 == NULL) {
        return;
    }
    temp_t5 = D_global_asm_807550D0->s.SubImageWidth;
    temp_t6 = D_global_asm_807550D0->s.SubImageHeight;
    temp_f10 = arg1 * 0.25f;
    temp_f10_2 = arg2 * 0.25f;
    var_v1 = ((D_global_asm_807550D0->s.SourceImageOffsetS - ((arg1 * 0.25f) - temp_f10)) * 32.0f);
    var_a0 = ((D_global_asm_807550D0->s.SourceImageOffsetT - ((arg2 * 0.25f) - temp_f10_2)) * 32.0f);
    if (D_global_asm_807FD9D4) {
        var_v1 += (temp_t5 << 5) - 0x20;
        var_t2 = D_global_asm_807FD9D0 * -1;
    } else {
        var_t2 = D_global_asm_807FD9D0;
    }
    if (D_global_asm_807FD9D5 != 0) {
        var_a0 += (temp_t6 << 5) - 0x20;
        var_t3 = D_global_asm_807FD9D2 * -1;
    } else {
        var_t3 = D_global_asm_807FD9D2;
    }
    gSPTextureRectangle(dl++, temp_f10 * 4, temp_f10_2 * 4, 
        (temp_f10 + (temp_t5 * (1024.0f / D_global_asm_807FD9D0))) * 4.0f,
        (temp_f10_2 + (temp_t6 * (1024.0f / D_global_asm_807FD9D2))) * 4.0f,
        0, var_v1, var_a0, var_t2, var_t3);
}
*/
