#include "common.h"
#include "piint.h"

void func_dk64_boot_80000AA0(void);
void func_dk64_boot_80000E48(void *arg0, s32 arg1, s32 arg2, const u8 *arg3);
void func_dk64_boot_80000EEC(s16* arg0, s32 arg1, s32 arg2, u8 arg3);

extern u8 D_dk64_boot_8000ED24[]; // "          NOT INSTALLED"
extern u8 D_dk64_boot_8000ED40[]; // "          NOT INSTALLED"
extern u8 D_dk64_boot_8000ED58[]; // "THE Nhf EXPANSION PAK ACCESSORY"
extern u8 D_dk64_boot_8000ED78[]; // "MUST BE INSTALLED IN THE Nhf~ FOR"
extern u8 D_dk64_boot_8000ED9C[]; // "THIS GAME[ SEE THE Nhf EXPANSION"
extern u8 D_dk64_boot_8000EDC0[]; // "   PAK INSTRUCTION BOOKLET["

extern OSThread D_dk64_boot_800138C0;
extern u8* D_dk64_boot_80013A70; // pointer to the stack for D_dk64_boot_800138C0

extern u16 D_dk64_boot_80100000[0];

typedef struct{
    s32 unk0;
    s32 unk4;
} dk64_boot_struct_1_s;

// TODO: This feels like it shouldn't be hardcoded
void func_dk64_boot_80000A30(void) {
    D_dk64_boot_80013A70 = (u8 *)0x80130000;
    osCreateThread(&D_dk64_boot_800138C0, 2, func_dk64_boot_80000AA0, NULL, D_dk64_boot_80013A70 + 0x3E80, 0xA);
    osStartThread(&D_dk64_boot_800138C0);
    while (TRUE) {};
}

#if 1 // NMDRAFT func_dk64_boot_80000AA0
#pragma GLOBAL_ASM("asm/nonmatchings/dk64_boot/dk64_boot_1630/func_dk64_boot_80000AA0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_dk64_boot_800024E0(M2C_UNK **, s32 *, M2C_UNK); /* extern */
extern s16 D_80100000;
extern s16 D_80200000;
extern M2C_UNK D_80280000;
extern M2C_UNK D_dk64_boot_8000DE88;
extern M2C_UNK D_dk64_boot_8000ED0C;
extern s32 D_dk64_boot_8000ED14;
extern M2C_UNK D_dk64_boot_8000ED18;
extern OSMesgQueue D_dk64_boot_80013A78;
extern void *D_dk64_boot_80013A90;

void func_dk64_boot_80000AA0(void) {
    s32 sp58;
    M2C_UNK *sp50;
    s32 sp4C;
    M2C_UNK sp40;
    s16 *var_s1_109;
    s16 *var_v0_43;
    s16 *var_v1_42;
    s16 temp_t2_69;
    s32 var_a1_58;
    s32 var_s0_108;
    s32 var_v0_65;
    s8 var_s2_33;
    void *var_a2_57;
    void *var_v1_66;

    arg0 = M2C_ERROR(/* Read from unset register $a0 */);
    M2C_FIELD(&sp5C[0], void **, 0) = M2C_FIELD(&D_dk64_boot_8000ED0C, void **, 0);
    M2C_FIELD(&sp5C[0], s32 *, 4) = (s32) M2C_FIELD(&D_dk64_boot_8000ED0C, s32 *, 4);
    sp50 = &D_dk64_boot_8000DE88;
    sp4C = 0x80280000;
    sp58 = D_dk64_boot_8000ED14;
    M2C_FIELD(&sp40, s32 *, 0) = (s32) M2C_FIELD(&D_dk64_boot_8000ED18, s32 *, 0);
    var_s2_33 = 1;
    M2C_FIELD(&sp40, s32 *, 4) = (s32) M2C_FIELD(&D_dk64_boot_8000ED18, s32 *, 4);
    M2C_FIELD(&sp40, s32 *, 8) = (s32) M2C_FIELD(&D_dk64_boot_8000ED18, s32 *, 8);
    func_dk64_boot_800024E0(&sp50, &sp4C, 0x80180000);
    var_v1_42 = &D_80200000;
    var_v0_43 = &D_80100000;
    do {
        *var_v1_42 = 0;
        M2C_FIELD(var_v0_43, s16 *, 0) = 0;
        *var_v1_42 = 0;
        M2C_FIELD(var_v0_43, s16 *, 0) = 0;
        *var_v1_42 = 0;
        M2C_FIELD(var_v0_43, s16 *, 0) = 0;
        *var_v1_42 = 0;
        M2C_FIELD(var_v0_43, s16 *, -2) = 0;
    } while (var_v0_43 != (s16 *)0x80125800);
    var_a2_57 = (void *)0x80109600;
    var_a1_58 = 0;
    do {
        var_v0_65 = 0;
        var_v1_66 = var_a2_57;
loop_4:
        temp_t2_69 = *(((0x3F - var_a1_58) << 7) + &D_80280000 + var_v0_65);
        var_v0_65 += 2;
        var_v1_66 += 2;
        M2C_FIELD(var_v1_66, s16 *, 0xFE) = temp_t2_69;
        if (var_v0_65 < 0x80) {
            goto loop_4;
        }
        var_a1_58 += 1;
        var_a2_57 += 0x280;
    } while (var_a1_58 < 0x40);
    osWritebackDCache((void *)0x80100000, 0x25800);
    osCreateMesgQueue(&D_dk64_boot_80013A78, &D_dk64_boot_80013A90, 5);
    osViSetEvent(&D_dk64_boot_80013A78, NULL, 1U);
    if (osTvType == 0) {
loop_7:
        goto loop_7;
    }
    func_dk64_boot_80000CD4();
    func_dk64_boot_80000D8C((void *)0x80200000);
    var_s0_108 = 0;
    var_s1_109 = (1 * 2) + &sp58;
loop_9:
    osRecvMesg(&D_dk64_boot_80013A78, NULL, 1);
    var_s0_108 += 1;
    if (var_s0_108 < *var_s1_109) {
        goto loop_9;
    }
    osViSwapBuffer((&sp5C[0])[var_s2_33]);
    osViBlack(0U);
    var_s2_33 = 1 - var_s2_33;
    var_s1_109 = (var_s2_33 * 2) + &sp58;
    var_s0_108 = 0;
    goto loop_9;
}
#endif

void func_dk64_boot_80000CD4(void) {
    s16 *tmp_v0 = (void*)0x80100000;
    int i;
    s32 pad0;
    void * sp38;
    s32 sp34;
    dk64_boot_struct_1_s *tmp_s0;
    s32 pad1;
    s32 pad2;

    if (osTvType == OS_TV_PAL) {
        i = 0;
        do {
            tmp_v0[i++] = 0;
        } while(i < 0x12C00);
    } else {
        tmp_s0 = (void*)0x80280000;
        func_dk64_boot_8000102C(0x38, 0x10, tmp_s0);
        func_dk64_boot_8000102C(tmp_s0->unk0 + 0x4C, 0x10, tmp_s0);
        func_dk64_boot_8000102C(tmp_s0->unk0, tmp_s0->unk4 - tmp_s0->unk0, tmp_s0);
        sp38 = tmp_s0;
        sp34 = 0x80380000;
        func_dk64_boot_800024E0(&sp38, &sp34, 0x803C0000);
        func_dk64_boot_80000D8C((void*)0x80100000);
    }
}

void func_dk64_boot_80000D8C(void *arg0) {
    if (osTvType != OS_TV_PAL) {
        func_dk64_boot_80000E48(arg0, 0x15, 0x8C, D_dk64_boot_8000ED24);
        func_dk64_boot_80000E48(arg0, 0x15, 0x96, D_dk64_boot_8000ED40);
        func_dk64_boot_80000E48(arg0, 0x15, 0xAA, D_dk64_boot_8000ED58);
        func_dk64_boot_80000E48(arg0, 0x15, 0xb4, D_dk64_boot_8000ED78);
        func_dk64_boot_80000E48(arg0, 0x15, 0xbe, D_dk64_boot_8000ED9C);
        func_dk64_boot_80000E48(arg0, 0x15, 0xc8, D_dk64_boot_8000EDC0);
    }
}

void func_dk64_boot_80000E48(void *arg0, s32 arg1, s32 arg2, const u8 *arg3) {
    s32 i;
    for (i = 0; arg3[i] != 0; arg1 += 9, i++) {
        if (0x20 != arg3[i]) {
            func_dk64_boot_80000EEC(arg0, arg1, arg2, arg3[i]);
        } else {
            arg1 -= 2;
        }
    }
    osWritebackDCache(arg0, 0x25800);
}

void func_dk64_boot_80000EEC(s16 *dst, s32 x, s32 y, u8 chr) {
    u8 *glyph;
    u8 mask;

    glyph = NULL;

    if (chr > 120) {
        chr += 2;
    }

    dst += (((y * 5) * 64) + x);
    glyph = (u8 *) (0x8037FEFC + (chr << 2));

    for (y = 0; y < 8; y++, glyph += 0x100, dst += 0x138) {
        mask = 0xF0;
        for (x = 0; x < 8; x++) {
            *dst++ = (glyph[x >> 1] & mask) ? 0xFFFF : 1;
            mask = (~mask);
        }
    }
}

void func_dk64_boot_8000102C(s32 offset, s32 size, void *dramAddr) {
    while(size & 0xf)
    {
        size++;
    }
    osWritebackDCache(dramAddr, size);
    osPiRawStartDma(OS_READ, gOverlayTable[11].rom_code_start + offset, dramAddr, size);
    do{}while(osPiGetStatus() & PI_STATUS_DMA_BUSY);
    osInvalDCache(dramAddr, size);
}
