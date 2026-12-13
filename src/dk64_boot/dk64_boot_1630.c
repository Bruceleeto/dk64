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
    osCreateThread(&D_dk64_boot_800138C0, 2, (void (*)(void *))func_dk64_boot_80000AA0, NULL, D_dk64_boot_80013A70 + 0x3E80, 0xA);
    osStartThread(&D_dk64_boot_800138C0);
    while (TRUE) {};
}

// handwritten asm, to rewrite in C
#ifndef __GNUC__
#pragma GLOBAL_ASM("hasm/dk64_boot/func_dk64_boot_80000AA0.s")
#else
extern u16 *D_dk64_boot_8000ED0C[2]; // framebuffers
extern s16 D_dk64_boot_8000ED14[2];  // VI retraces to show each one
extern u8 D_dk64_boot_8000DE88[];    // gzipped 64x64 image
extern OSMesgQueue D_dk64_boot_80013A78;
extern OSMesg D_dk64_boot_80013A90[];
void func_dk64_boot_800024E0(u8 **arg0, s32 *arg1, void *arg2);
void func_dk64_boot_80000D8C(void *);

// Boot display thread: unpack the image, clear both framebuffers, draw the
// image (rows flipped), then alternate framebuffers forever.
void func_dk64_boot_80000AA0(void) {
    u16 *fb[2];
    s16 wait[2];
    u8 *src;
    u8 *dst;
    s32 i, j, k, cur;

    fb[0] = D_dk64_boot_8000ED0C[0];
    fb[1] = D_dk64_boot_8000ED0C[1];
    wait[0] = D_dk64_boot_8000ED14[0];
    wait[1] = D_dk64_boot_8000ED14[1];
    src = D_dk64_boot_8000DE88;
    dst = (u8 *)0x80280000;
    func_dk64_boot_800024E0(&src, (s32 *)&dst, (void *)0x80180000);
    for (i = 0; i < 0x25800; i += 2) {
        *(u16 *)(0x80200000 + i) = 0;
        *(u16 *)(0x80100000 + i) = 0;
    }
    for (i = 0; i < 0x40; i++) {
        for (j = 0; j < 0x80; j += 2) {
            *(s16 *)(0x80109700 + i * 0x280 + j) = *(s16 *)(0x80280000 + (0x3F - i) * 0x80 + j);
        }
    }
    osWritebackDCache((void *)0x80100000, 0x25800);
    osCreateMesgQueue(&D_dk64_boot_80013A78, D_dk64_boot_80013A90, 5);
    osViSetEvent(&D_dk64_boot_80013A78, NULL, 1);
    if (osTvType == OS_TV_PAL) {
        for (;;) {}
    }
    func_dk64_boot_80000CD4();
    func_dk64_boot_80000D8C((void *)0x80200000);
    cur = 1;
    for (;;) {
        k = 0;
        do {
            osRecvMesg(&D_dk64_boot_80013A78, NULL, OS_MESG_BLOCK);
            k++;
        } while (k < wait[cur]);
        osViSwapBuffer(fb[cur]);
        osViBlack(0);
        cur = (s8)(1 - cur);
    }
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
        func_dk64_boot_800024E0((u8 **)&sp38, &sp34, (void *)(0x803C0000));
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
