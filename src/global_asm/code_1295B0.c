#include "common.h"

typedef struct Struct80755690_unk4 Struct80755690_unk4;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    s8 unk7;
    s16 unk8;
} Struct80755690_unk4_unk14;

struct Struct80755690_unk4 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    s16 unk10;
    s16 unk12;
    Struct80755690_unk4_unk14 *unk14;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    Struct80755690_unk4 *unk1C;
    s8 unk20;
    s8 unk21;
    s8 unk22;
    s8 unk23;
};

typedef struct {
    s16 unk0;
    s16 unk2;
    Struct80755690_unk4 *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} Struct80755690;

typedef struct {
    s16 count;
    s16 unk2;
    EnemySpawner *firstSpawner;
} EnemySpawnerLocator;

typedef struct global_asm_struct_8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} GlobalASMStruct8;

// rodata
const Struct8075EB80 D_global_asm_8075EB80[] = {
    { 0xb2, 0x1a, 0x1f8, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x23, 0x19 },
    { 0x11e, 0x36, 0x0, 0x0, 0x0, 0xaa, 0x46, 0x0, 0x10, 0xc, 0xa, 0xa, 0xc, 0x5e, 0x5e, 0x23, 0x21 },
    { 0xb4, 0x26, 0x280, 0x0, 0x0, 0x0, 0x0, 0xf, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x28 },
    { 0xb5, 0x57, 0x333, 0x0, 0x1, 0xaa, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x2, 0xb4, 0xb4, 0x1, 0x0 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0xb7, 0x1c, 0x250, 0x0, 0x0, 0xaa, 0x46, 0x5, 0x8, 0x8, 0x2, 0xa, 0xa, 0x5e, 0x5e, 0x1, 0x0 },
    { 0xb6, 0x1e, 0x24e, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0x2, 0x8, 0x6, 0xff, 0x5e, 0x5e, 0x33, 0x32 },
    { 0xb8, 0x1f, 0x0, 0x0, 0x1001001, 0xaa, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x28 },
    { 0xb9, 0x38, 0x256, 0x0, 0x401, 0xaa, 0x46, 0x0, 0x14, 0x14, 0x3, 0x6, 0xc, 0xfa, 0xc8, 0x1, 0x7d },
    { 0xbb, 0x3a, 0x2ab, 0x0, 0x1, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x23, 0x43 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0xbd, 0x11, 0x0, 0x0, 0x1000401, 0xaa, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x19 },
    { 0xbe, 0x12, 0x0, 0x0, 0x1000401, 0xaa, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x19 },
    { 0xbf, 0x13, 0x272, 0x0, 0x1000401, 0xaa, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x2, 0x2d, 0x2d, 0x1, 0x19 },
    { 0xc0, 0x2e, 0x281, 0x0, 0x1, 0xaa, 0x46, 0x5a, 0x1e, 0x5, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x64 },
    { 0xc1, 0x5b, 0x3a3, 0x0, 0x400, 0xaa, 0x46, 0xa, 0x14, 0x14, 0x2, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x32 },
    { 0xaf, 0x20, 0x24e, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0x2, 0x8, 0x6, 0xff, 0x5e, 0x5e, 0x33, 0x32 },
    { 0xc2, 0x4e, 0x247, 0x0, 0x0, 0xaa, 0x46, 0xa, 0x8, 0xc, 0x4, 0xa, 0x2, 0x5e, 0x5e, 0x1, 0x0 },
    { 0xc3, 0x1d, 0x23d, 0x0, 0x0, 0xaa, 0x46, 0xa, 0x8, 0xc, 0x4, 0xa, 0x2, 0x5e, 0x5e, 0x1, 0x14 },
    { 0xc4, 0x4, 0x276, 0x0, 0x1001001, 0xaf, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x8, 0x5e, 0x5e, 0x1, 0x28 },
    { 0xc5, 0x1, 0x277, 0x0, 0x1001001, 0xaa, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x8, 0x5e, 0x5e, 0x1, 0x28 },
    { 0xc6, 0x6, 0x278, 0x0, 0x1001001, 0xaa, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x8, 0x5e, 0x5e, 0x1, 0x21 },
    { 0xc7, 0x9, 0x279, 0x0, 0x1001001, 0xaa, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x8, 0x5e, 0x5e, 0x1, 0x32 },
    { 0xc8, 0xc, 0x27a, 0x0, 0x1001001, 0xaa, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x8, 0x5e, 0x5e, 0x1, 0x21 },
    { 0xcb, 0xa0, 0x0, 0x0, 0x1, 0xaa, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x21 },
    { 0xc9, 0x3e, 0x2bc, 0x0, 0x1, 0xaa, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x8, 0x5e, 0x5e, 0x1, 0x21 },
    { 0xcc, 0x25, 0x221, 0x0, 0x400, 0xaa, 0x46, 0x0, 0x14, 0x14, 0x2, 0xa, 0x8, 0x87, 0x87, 0x1, 0x32 },
    { 0xcd, 0x21, 0x232, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x6, 0x6, 0x4, 0x50, 0x64, 0x23, 0x32 },
    { 0xce, 0x1c, 0x250, 0x0, 0x0, 0xaa, 0x46, 0x5, 0x8, 0x8, 0x2, 0xa, 0xa, 0x5e, 0x96, 0x1, 0x0 },
    { 0xcf, 0x4d, 0x23f, 0x0, 0x0, 0xaa, 0x46, 0x5, 0x8, 0xc, 0x4, 0xa, 0x2, 0x5e, 0x5e, 0x1, 0x0 },
    { 0xd0, 0x22, 0x232, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x6, 0x6, 0x4, 0x50, 0x64, 0x23, 0x32 },
    { 0xd1, 0x23, 0x232, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x6, 0x6, 0x4, 0x50, 0x64, 0x23, 0x32 },
    { 0xd2, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x1 },
    { 0xd4, 0x1b, 0x1f8, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x23, 0x19 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0xd5, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xa, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x1 },
    { 0xd6, 0x8e, 0x0, 0x0, 0x1000, 0xaa, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x28 },
    { 0xd7, 0x8e, 0x0, 0x0, 0x1000, 0xaa, 0x46, 0xa, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x28 },
    { 0xd8, 0x3b, 0x213, 0x0, 0x80000401, 0xaa, 0x46, 0x0, 0x14, 0xa, 0x2, 0xa, 0x8, 0xc8, 0xc8, 0x1, 0x32 },
    { 0xdc, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xa, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x1 },
    { 0xe3, 0x6c, 0x0, 0x0, 0x1400, 0x0, 0x32, 0x0, 0x14, 0xc, 0x1, 0xa, 0x4, 0x50, 0x50, 0x1, 0x32 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0xdf, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xa, 0xc, 0xe, 0x3, 0x6, 0x2, 0x0, 0x0, 0x1, 0x1 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0xe0, 0x5c, 0x377, 0x0, 0x1, 0xaa, 0x46, 0x5a, 0x1e, 0x5, 0x3, 0x6, 0x6, 0x5e, 0x5e, 0x23, 0x50 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0xe2, 0x27, 0x28c, 0x0, 0x401, 0xaa, 0xa0, 0xa, 0xa, 0x5, 0x5, 0xa, 0x2, 0x8c, 0x8c, 0x1, 0x14 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0xe4, 0x28, 0x0, 0x0, 0x400, 0xaa, 0x46, 0x5, 0x1e, 0xf, 0x3, 0x3, 0x2, 0x32, 0x32, 0x1, 0x28 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0xe6, 0x2b, 0x0, 0x0, 0x1, 0xaa, 0x46, 0x5, 0x1e, 0xe, 0x3, 0x3, 0x2, 0x32, 0x32, 0x23, 0x28 },
    { 0xe7, 0x9e, 0x0, 0x0, 0x1, 0xaa, 0x46, 0xa, 0x1e, 0xe, 0x3, 0x3, 0x2, 0x32, 0x32, 0x1, 0x28 },
    { 0xe9, 0x1d, 0x23d, 0x0, 0x0, 0xaa, 0x46, 0xa, 0x8, 0xc, 0x4, 0xa, 0x2, 0x5e, 0x5e, 0x1, 0x14 },
    { 0x134, 0x17, 0x29b, 0x0, 0x1, 0xaa, 0x46, 0x0, 0x1e, 0xe, 0x3, 0x3, 0x2, 0x32, 0x32, 0x1, 0x28 },
    { 0xea, 0x2d, 0x289, 0x0, 0x401, 0x80, 0xff, 0xa, 0xa, 0x5, 0x5, 0xa, 0x2, 0x8c, 0x8c, 0x1, 0x14 },
    { 0xeb, 0x2c, 0x321, 0x0, 0x1, 0xaa, 0x46, 0xa, 0xa, 0x5, 0x5, 0xa, 0xa, 0x32, 0x32, 0x23, 0x28 },
    { 0xec, 0x3c, 0x0, 0x0, 0x401, 0xaa, 0x46, 0x0, 0x14, 0xc, 0x1, 0xa, 0x8, 0xc8, 0xf0, 0x1, 0x32 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0xee, 0x31, 0x1fb, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x6, 0x5e, 0x5e, 0x23, 0x64 },
    { 0xf0, 0x59, 0x32d, 0x0, 0x0, 0xaa, 0x46, 0xa, 0x8, 0xc, 0x4, 0xa, 0x2, 0x5e, 0x5e, 0x1, 0x14 },
    { 0xf1, 0x37, 0x203, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x6, 0x5e, 0x5e, 0x23, 0x3c },
    { 0xf2, 0x37, 0x203, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x6, 0x5e, 0x5e, 0x23, 0x3c },
    { 0xf3, 0x37, 0x203, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x6, 0x5e, 0x5e, 0x23, 0x3c },
    { 0xf4, 0x37, 0x203, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x6, 0x5e, 0x5e, 0x23, 0x3c },
    { 0xf5, 0x37, 0x203, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x6, 0x5e, 0x5e, 0x23, 0x3c },
    { 0xf6, 0x34, 0x2ba, 0x0, 0x0, 0xaa, 0x46, 0x50, 0x8, 0x1e, 0xa, 0xa, 0x2, 0x5e, 0x5e, 0x1, 0x14 },
    { 0xf7, 0x17, 0x2a5, 0x0, 0x1, 0xaf, 0x46, 0x14, 0xc, 0x12, 0xa, 0x6, 0x8, 0x5e, 0x5e, 0x1, 0x32 },
    { 0xf8, 0x3d, 0x2b5, 0x0, 0x0, 0xaa, 0x46, 0x5, 0x8, 0x8, 0x2, 0xa, 0xa, 0x5e, 0x5e, 0x1, 0x0 },
    { 0xf9, 0x5e, 0x23d, 0x0, 0x0, 0xaa, 0x46, 0xa, 0x8, 0xc, 0x4, 0xa, 0x2, 0x5e, 0x5e, 0x1, 0x0 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0xfc, 0x47, 0x302, 0x0, 0x0, 0xaa, 0x46, 0x5, 0x8, 0x8, 0x2, 0xa, 0x2, 0x32, 0x32, 0x1, 0x32 },
    { 0xfa, 0x56, 0x356, 0x0, 0x0, 0xaa, 0x46, 0xa, 0x8, 0xc, 0x4, 0xa, 0x2, 0x5e, 0x5e, 0x1, 0x14 },
    { 0xfd, 0x30, 0x0, 0x0, 0x0, 0xaa, 0x46, 0x14, 0x8, 0xc, 0x4, 0xa, 0x2, 0x5e, 0x5e, 0x1, 0x14 },
    { 0x101, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xa, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x1 },
    { 0x100, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x1 },
    { 0x129, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x1, 0x1 },
    { 0x12f, 0x35, 0x0, 0x0, 0x1, 0xaa, 0x46, 0x0, 0x1e, 0xe, 0x3, 0x3, 0x2, 0x32, 0x32, 0x1, 0x28 },
    { 0x138, 0x8e, 0x0, 0x0, 0x1001, 0xaa, 0x46, 0x0, 0x1e, 0xe, 0x3, 0x3, 0x2, 0x32, 0x32, 0x1, 0x28 },
    { 0xfe, 0x21, 0x0, 0x0, 0x1000001, 0xaf, 0x46, 0x0, 0xc, 0xe, 0x3, 0x6, 0x8, 0x5e, 0x5e, 0x1, 0x28 },
    { 0x103, 0x3f, 0x2c1, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x6, 0x5e, 0x5e, 0x23, 0x1e },
    { 0x13a, 0xbd, 0x0, 0x0, 0x0, 0xaa, 0x46, 0x14, 0x8, 0xc, 0x4, 0xa, 0x2, 0x5e, 0x5e, 0x1, 0x14 },
    { 0x105, 0x40, 0x252, 0x0, 0x0, 0xaa, 0x46, 0x5, 0xc, 0xc, 0x5, 0x14, 0xa, 0x5e, 0x96, 0x1, 0x0 },
    { 0x106, 0x42, 0x2d7, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x6, 0x5e, 0x5e, 0x23, 0x21 },
    { 0x10b, 0x43, 0x2de, 0x0, 0x0, 0xaa, 0x46, 0x5, 0x10, 0xc, 0xa, 0xa, 0xc, 0x5e, 0x5e, 0x23, 0x21 },
    { 0x10c, 0x44, 0x2e2, 0x0, 0x0, 0xaa, 0x46, 0x5, 0x10, 0xc, 0xa, 0xa, 0xc, 0x5e, 0x5e, 0x23, 0x21 },
    { 0x10d, 0x39, 0x2e9, 0x0, 0x1, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x2, 0x32, 0x32, 0x23, 0x28 },
    { 0x10e, 0x29, 0x2ea, 0x0, 0x1, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x2, 0x32, 0x32, 0x23, 0x28 },
    { 0x10f, 0x2a, 0x2eb, 0x0, 0x1, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x2, 0x32, 0x32, 0x23, 0x28 },
    { 0x110, 0x47, 0x0, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x23, 0x19 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0x111, 0x4a, 0x0, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x2, 0x5e, 0x5e, 0x23, 0x32 },
    { 0x113, 0x45, 0x2f0, 0x0, 0x1000001, 0xaa, 0x46, 0x0, 0xc, 0xe, 0x3, 0x6, 0x2, 0xc8, 0xc8, 0x23, 0x19 },
    { 0xfb, 0x46, 0x2f9, 0x0, 0x0, 0xaa, 0x46, 0x0, 0xa, 0xc, 0xa, 0x6, 0xc, 0x5e, 0x5e, 0x1, 0x21 },
    { 0x114, 0x46, 0x2f4, 0x0, 0x0, 0xaa, 0x46, 0x5, 0xa, 0x7, 0x5, 0x6, 0xc, 0x5e, 0x5e, 0x23, 0x21 },
    { 0x115, 0x1d, 0x0, 0x0, 0x0, 0xaa, 0x46, 0x5, 0x8, 0xc, 0x4, 0xa, 0x2, 0x5e, 0x5e, 0x1, 0x14 },
    { 0x119, 0x68, 0x3e1, 0x0, 0x1401, 0x0, 0x32, 0x0, 0x14, 0xc, 0x1, 0xa, 0x4, 0x50, 0x50, 0x1, 0x32 },
    { 0x11b, 0x4b, 0x0, 0x0, 0x1000001, 0xaa, 0x46, 0x0, 0xc, 0xe, 0x3, 0x6, 0x2, 0x14, 0x14, 0x23, 0x19 },
    { 0x11d, 0x4f, 0x30b, 0x0, 0x0, 0xaa, 0x46, 0x5, 0x6, 0x6, 0x2, 0xc, 0x2, 0x5f, 0x5f, 0x1, 0x0 },
    { 0x120, 0x51, 0x319, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x6, 0x5e, 0x5e, 0x23, 0x46 },
    { 0x121, 0x52, 0x31e, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x6, 0x5e, 0x5e, 0x23, 0x1e },
    { 0x122, 0x5a, 0x32e, 0x0, 0x0, 0xaa, 0x46, 0x5, 0x10, 0xc, 0xa, 0xa, 0xc, 0x5e, 0x5e, 0x23, 0x21 },
    { 0x123, 0x61, 0x35f, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x6, 0x5e, 0x5e, 0x23, 0x32 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0x143, 0x35, 0x0, 0x0, 0x1, 0xaa, 0x46, 0x0, 0x1e, 0xe, 0x3, 0x3, 0x2, 0x32, 0x32, 0x1, 0x28 },
    { 0x124, 0x68, 0x3e1, 0x0, 0x1401, 0x0, 0x32, 0x0, 0x14, 0xc, 0x1, 0xa, 0x4, 0x50, 0x50, 0x1, 0x32 },
    { 0x125, 0x68, 0x3e1, 0x0, 0x1401, 0x0, 0x32, 0x0, 0x14, 0xc, 0x1, 0xa, 0x4, 0x50, 0x50, 0x1, 0x32 },
    { 0x126, 0x68, 0x3e1, 0x0, 0x1401, 0x0, 0x32, 0x0, 0x14, 0xc, 0x1, 0xa, 0x4, 0x50, 0x50, 0x1, 0x32 },
    { 0x127, 0x68, 0x3e1, 0x0, 0x1401, 0x0, 0x32, 0x0, 0x14, 0xc, 0x1, 0xa, 0x3, 0x50, 0x50, 0x1, 0x50 },
    { 0x154, 0x53, 0x32f, 0x0, 0x0, 0xaa, 0x46, 0x5, 0x8, 0x8, 0x2, 0xa, 0xa, 0x5e, 0x5e, 0x1, 0x0 },
    { 0xa3, 0x3d, 0x2b9, 0x0, 0x400, 0xaa, 0x46, 0x5, 0x8, 0x8, 0x2, 0xa, 0xa, 0x5e, 0x5e, 0x1, 0x0 },
    { 0xa4, 0x62, 0x31c, 0x0, 0x1000001, 0xaa, 0x46, 0x5, 0xc, 0xe, 0x3, 0x6, 0x6, 0x5e, 0x5e, 0x23, 0x46 },
};
void func_global_asm_80728300(s16 *, FenceDataStruct *, SpawnerDataStruct *);
void func_global_asm_80726744(Actor *, EnemySpawner *);


// .data
extern u8 D_807FDC80[];
Struct80755690 *D_global_asm_80755690 = (Struct80755690 *)D_807FDC80;
EnemySpawnerLocator* D_global_asm_80755694 = (EnemySpawnerLocator *)(D_807FDC80 + 8);

u8 D_global_asm_80755698[] = {
    0x02,
    0x05,
    0x00,
    0x04,
    0x00,
    0x04,
    0x00,
    0x09,
    0x07,
    0x00,
    0x00,
    0x06,
    0x06,
    0x06,
    0x02,
    0x06,
    0x00,
    0x04,
    0x0A,
    0x06,
    0x06,
    0x06,
    0x06,
    0x06,
    0x09,
    0x06,
    0x07,
    0x02,
    0x04,
    0x04,
    0x02,
    0x02,
    0x08,
    0x02,
    0x00,
    0x08,
    0x00,
    0x00,
    0x07,
    0x08,
    0x07,
    0x00,
    0x08,
    0x00,
    0x00,
    0x00,
    0x0A,
    0x00,
    0x08,
    0x00,
    0x00,
    0x03,
    0x03,
    0x0A,
    0x03,
    0x0A,
    0x03,
    0x07,
    0x00,
    0x00,
    0x05,
    0x01,
    0x01,
    0x01,
    0x01,
    0x01,
    0x05,
    0x06,
    0x0A,
    0x0A,
    0x00,
    0x00,
    0x0A,
    0x0A,
    0x09,
    0x08,
    0x08,
    0x08,
    0x03,
    0x03,
    0x06,
    0x00,
    0x09,
    0x04,
    0x00,
    0x05,
    0x05,
    0x03,
    0x03,
    0x03,
    0x02,
    0x00,
    0x02,
    0x00,
    0x02,
    0x02,
    0x0A,
    0x07,
    0x00,
    0x04,
    0x02,
    0x00,
    0x05,
    0x00,
    0x00,
    0x03,
    0x07,
    0x07,
    0x07,
    0x07,
    0x04,
    0x0A,
    0x02,
    0x00,
    0x00,
    0x00,
};

s16 D_global_asm_8075570C[] = {
    0x003E, 0x00A0,
    0x0021, 0x0022,
    0x0023, 0x003A,
    0x0011, 0x0041,
    0x0099, 0x000C,
    0x001C, 0x003B,
    0x003C, 0x0025,
    0x0046, 0x0049,
    0x003A, 0x0037,
    0x0031, 0x001D,
    0x0058, 0x0001,
    0x000C, 0x0006,
    0x0009, 0x0004,
    0x0017, 0x0060,
    0x0063, 0x0088,
    0x005B, 0x0045,
    0x0066, 0x0099,
    0x0018, 0x0038,
    0x0067, 0x00DA,
    0x0013, 0x0012,
    0x003D, 0x0027,
    0x002D, 0x0014,
    0x0068, 0x0069,
    0x00E2, 0x0061,
    0x00DC, 0x00DD,
    0x00DE, 0x00DF,
    0x00E3, 0x002C,
    0x0070, 0x0071,
    0x0072, 0x006B,
    0x00EA, 0x00E9,
    0x001A, 0x001B,
    0x0044, 0x0080,
    0x00EC, 0x00EB,
    0x00C3, 0x0000,
};

void *D_global_asm_80755794[] = {
    &D_global_asm_8071FFA0,
    &D_global_asm_8071FF40,
};

s16 D_global_asm_8075579C = 0x112;

void func_global_asm_807248B0(Actor *arg0, f32 arg1) {
    LedgeInfo *temp_v0;

    arg0->animation_state->scale_x = arg1;
    arg0->animation_state->scale_y = arg1;
    arg0->animation_state->scale_z = arg1;
    temp_v0 = arg0->ledge_info_pointer;
    if (temp_v0 != NULL) {
        arg0->unk15E = (temp_v0->unkC * arg1) * 0.5;
    }
}

void func_global_asm_80724994(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    s16 *sp24;
    Actor *sp20;

    sp24 = malloc(8);
    func_global_asm_8061134C(sp24);
    sp24[0] = arg1;
    sp24[1] = arg2;
    sp24[2] = arg3;
    sp24[3] = arg4;
    func_global_asm_8072E7DC(0xB, &sp20);
    func_global_asm_8067AB20(NULL, sp20, 0x01000000, arg0, sp24, 0);
}

s32 func_global_asm_80724A20(void) {
    s16 i;
    s32 found;

    found = FALSE;
    for (i = 0; !found && i < D_global_asm_807FBB70.unk254; i++) {
        if (D_global_asm_807FBB70.unk258[i] == 3) {
            found = TRUE;
            gCurrentActorPointer->control_state = D_global_asm_807FBB70.unk278[i]->unk2;
            gCurrentActorPointer->control_state_progress = 0;
        }
    }
    return found;
}

void func_global_asm_80724A9C(u8 arg0, u8 arg1, u8 arg2) {
    Struct80755690_unk4 *var_v0;
    s16 i;

    var_v0 = D_global_asm_80755690->unk4;
    for (i = 0; i < D_global_asm_80755690->unk0; i++) {
        if (var_v0->unk18 == arg0) {
            if (arg1 < var_v0->unk10) {
                if (arg2) {
                    var_v0->unk14[arg1].unk6 |= 0x80;
                    return;
                }
                var_v0->unk14[arg1].unk6 &= 0xFF7F;
            }
            break;
        }
        var_v0++;
    }
}

void func_global_asm_80724B5C(u8 arg0, u8 arg1, f32 *x, f32 *y, f32 *z) {
    Struct80755690_unk4 *var_v0;
    s16 i;

    var_v0 = D_global_asm_80755690->unk4;
    for (i = 0; i < D_global_asm_80755690->unk0; i++) {
        if (var_v0->unk18 == arg0) {
            if (arg1 < var_v0->unk10) {
                *x = var_v0->unk14[arg1].unk0;
                *y = var_v0->unk14[arg1].unk2;
                *z = var_v0->unk14[arg1].unk4;
            }
            break;
        }
        var_v0++;
    }
}

void func_global_asm_80724C2C(s16 arg0) {
    gCurrentActorPointer->y_rotation = \
    gCurrentActorPointer->unkEE = D_global_asm_807FBD6C->unkEE + 0x800 & 0xFFF;
    gCurrentActorPointer->unkB8 = arg0;
}

void func_global_asm_80724C78(void* arg0) {
    func_global_asm_80728300(arg0, D_global_asm_80755690, D_global_asm_80755694);
}

void func_global_asm_80724CA4(s16 arg0, s16 arg1) {
    AnimationStateUnk1C *temp_v0;
    gCurrentActorPointer->animation_state->unk1C = malloc(8 + (arg1 * 8U));
    func_global_asm_80611690(gCurrentActorPointer->animation_state->unk1C);
    temp_v0 = gCurrentActorPointer->animation_state->unk1C;
    temp_v0->unk0 = 0x7F;
    temp_v0->unk1 = arg0;
    temp_v0[arg1].unk0 = 0;
}

void func_global_asm_80724D28(s16 arg0, s16 arg1) {
    AnimationStateUnk24 *temp_v0;

    gCurrentActorPointer->animation_state->unk24 = malloc(arg1 * 0x10U + 0x10);
    func_global_asm_80611690(gCurrentActorPointer->animation_state->unk24);
    temp_v0 = gCurrentActorPointer->animation_state->unk24;
    temp_v0->unk0 = arg0;
    temp_v0->unk1 = arg0 + 1;
    temp_v0[arg1].unk0 = 0xFF;
}

void func_global_asm_80724DB0(s16 arg0, s16 arg1) {
    AnimationStateUnk20 *temp_v0;

    gCurrentActorPointer->animation_state->unk20 = malloc((arg1 * 0x10U) + 0x10);
    func_global_asm_80611690(gCurrentActorPointer->animation_state->unk20);
    temp_v0 = gCurrentActorPointer->animation_state->unk20;
    temp_v0->unk4 = 1.0f;
    temp_v0->unk8 = 1.0f;
    temp_v0->unkC = 1.0f;
    temp_v0->unk0 = arg0;
    temp_v0->unk1 = arg0;
    temp_v0[arg1].unk0 = 0xFF;
}

#define M_DTOR_F (3.14159265358979323846f/180.0f)
void func_global_asm_80724E48(u8 arg0) {
    f32 var_f2;
    f32 sp38;
    f32 sp34;
    AnimationStateUnk1C* sp30;
    f32 sp2C;
    f32 sp28;
    f64 temp_f4;
    s32 var_a0;

    sp38 = 0.0f;
    var_f2 = 0.0f;
    if (arg0 == 8) {
        var_a0 = 0x46;
        sp34 = (gPlayerPointer->y_rotation * MATH_PI_F) * 0.00048828125;
        sp30 = gPlayerPointer->animation_state->unk1C;
        sp28 = 1.0431069f;
    } else {
        sp34 = (gCurrentActorPointer->y_rotation * MATH_PI_F) * 0.00048828125;
        sp30 = gCurrentActorPointer->animation_state->unk1C;
        var_a0 = D_global_asm_8075EB80[D_global_asm_807FDC98->alternative_enemy_spawn].unkD;
        sp28 = ((D_global_asm_8075EB80[D_global_asm_807FDC98->alternative_enemy_spawn].unkC * 4) * MATH_PI_F) * 0.00048828125;
        if (var_a0 == 0xFF) {
            var_a0 = 0x3E8;
        }
    }
    if (!sp30) return;
    sp2C = (sp30->unk4_u16 / 65535.0) * TWO_PI;
    if ((is_cutscene_active == 1) && (arg0 != 5) && (arg0 != 7)) {
        arg0 = 6;
    }
    switch (arg0) {
    case 8:
        sp38 = func_global_asm_80665E94(
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->y_position,
            gCurrentActorPointer->z_position,
            gPlayerPointer->x_position,
            gPlayerPointer->y_position,
            gPlayerPointer->z_position,
            var_a0);
        var_f2 = func_global_asm_80665E48(
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->z_position,
            gPlayerPointer->x_position,
            gPlayerPointer->z_position) - sp34;
        break;
    case 7:
        sp38 = func_global_asm_80665E94(
            D_global_asm_807FDC94->x_position,
            D_global_asm_807FDC94->y_position,
            D_global_asm_807FDC94->z_position,
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->y_position,
            gCurrentActorPointer->z_position,
            var_a0);
        var_f2 = func_global_asm_80665E48(
            D_global_asm_807FDC94->x_position,
            D_global_asm_807FDC94->z_position,
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->z_position) - sp34;
        break;
    case 6:
        sp38 = func_global_asm_80665E94(
            character_change_array->look_at_eye[0],
            character_change_array->look_at_eye[1],
            character_change_array->look_at_eye[2],
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->y_position + gCurrentActorPointer->unk15E,
            gCurrentActorPointer->z_position,
            var_a0);
        var_f2 = func_global_asm_80665E48(
            character_change_array->look_at_eye[0],
            character_change_array->look_at_eye[2],
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->z_position) - sp34;
        break;
    case 0:
        sp38 = func_global_asm_80665E94(
            character_change_array->unk2B4.f[0],
            character_change_array->unk2B4.f[1],
            character_change_array->unk2B4.f[2],
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->y_position + gCurrentActorPointer->unk15E,
            gCurrentActorPointer->z_position,
            var_a0);
    case 1:
        var_f2 = func_global_asm_80665E48(
            character_change_array->unk2B4.f[0],
            character_change_array->unk2B4.f[2],
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->z_position) - sp34;
        break;
    case 2:
        var_f2 = M_DTOR_F * (D_global_asm_807FDC90->unk24 * 2);
        break;
    case 3:
        sp38 = func_global_asm_80665E94(
            D_global_asm_807FDC90->unkA,
            D_global_asm_807FDC90->unkC,
            D_global_asm_807FDC90->unkE,
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->y_position,
            gCurrentActorPointer->z_position,
            var_a0);
        var_f2 = func_global_asm_80665E48(
            D_global_asm_807FDC90->unkA,
            D_global_asm_807FDC90->unkE,
            gCurrentActorPointer->x_position,
            gCurrentActorPointer->z_position) - sp34;
        break;
    }
    if (var_f2 < 0.0f) {
        var_f2 += MATH_2PI_F;
    }
    if (sp28 != 0.0f) {
        if ((sp28 < var_f2) && (var_f2 <= MATH_PI_F)) {
            var_f2 = sp28;
            if (MATH_PI_F < sp2C) {
                var_f2 = sp28 + MATH_2PI_F;
            }
        } else {
            if ((var_f2 < (MATH_2PI_F - sp28)) && (MATH_PI_F < var_f2)) {
                var_f2 = (MATH_2PI_F - sp28);
                if (sp2C < MATH_PI_F) {
                    var_f2 = (MATH_2PI_F - sp28) - MATH_2PI_F;
                }
            }
        }
    }
    if (MATH_PI_F < var_f2) {
        var_f2 -= MATH_2PI_F;
    }
    if (MATH_PI_F < sp2C) {
        sp2C -= MATH_2PI_F;
    }
    temp_f4 = func_global_asm_806CC190(
        (sp2C * 2048.0) / 3.1415927410125732,
        (var_f2 * 2048.0) / 3.1415927410125732,
        5.0f);
    sp30->unk2_u16 = (sp38 / MATH_2PI_F) * 65535.0;
    sp30->unk4_u16 = (temp_f4 / 4095.0) * 65535.0;
    sp30->unk6 = 0;
}

// Fiddly floats
#if 1 // NMDRAFT func_global_asm_807255A8
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_1295B0/func_global_asm_807255A8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_807255A8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, void *arg8, void *arg9) {
    f32 sp44;
    f32 sp40;
    f32 sp20;
    f32 sp18;
    f32 sp10;
    f32 sp8;
    f32 sp4;
    f32 temp_f0_328;
    f32 temp_f10_315;
    f32 temp_f10_36;
    f32 temp_f12_21;
    f32 temp_f12_271;
    f32 temp_f14_26;
    f32 temp_f14_313;
    f32 temp_f16_143;
    f32 temp_f16_47;
    f32 temp_f18_155;
    f32 temp_f18_54;
    f32 temp_f2_149;
    f32 temp_f6_173;
    f32 temp_f8_165;
    f32 var_f0_283;
    f32 var_f2_302;
    f32 var_f2_323;
    s32 temp_f6_332;
    s32 var_v0_369;

    temp_f12_21 = (f32) (arg3 - arg1);
    temp_f14_26 = (f32) (arg0 - arg2);
    temp_f10_36 = (f32) ((arg2 * arg1) - (arg0 * arg3));
    sp18 = temp_f10_36;
    temp_f16_47 = ((f32) (s16) arg4 * temp_f12_21) + (temp_f14_26 * (f32) (s16) arg5) + temp_f10_36;
    temp_f18_54 = ((f32) (s16) arg6 * temp_f12_21) + (temp_f14_26 * (f32) (s16) arg7) + temp_f10_36;
    if ((temp_f16_47 != 0.0f) && (temp_f18_54 != 0.0f) && (((u32) temp_f16_47 ^ (u32) temp_f18_54) >= 0)) {
        return 0;
    }
    temp_f16_143 = (f32) ((s16) arg7 - (s16) arg5);
    temp_f2_149 = (f32) ((s16) arg4 - (s16) arg6);
    temp_f18_155 = (f32) (((s16) arg6 * (s16) arg5) - ((s16) arg4 * (s16) arg7));
    temp_f8_165 = ((f32) arg0 * temp_f16_143) + (temp_f2_149 * (f32) arg1) + temp_f18_155;
    sp8 = temp_f8_165;
    sp44 = temp_f8_165;
    temp_f6_173 = ((f32) arg2 * temp_f16_143) + (temp_f2_149 * (f32) arg3) + temp_f18_155;
    sp40 = temp_f6_173;
    if ((temp_f8_165 != 0.0f) && (temp_f6_173 != 0.0f) && (((u32) temp_f8_165 ^ (u32) temp_f6_173) >= 0)) {
        return 0;
    }
    sp20 = temp_f12_21;
    sp4 = temp_f16_143 * temp_f14_26;
    sp8 = temp_f12_21 * temp_f2_149;
    if (sp4 == sp8) {
        return 2;
    }
    temp_f12_271 = sp8 - sp4;
    if (temp_f12_271 < 0.0f) {
        var_f0_283 = -temp_f12_271 / 2.0f;
    } else {
        var_f0_283 = temp_f12_271 / 2.0f;
    }
    sp8 = temp_f14_26 * temp_f18_155;
    sp4 = temp_f2_149 * sp18;
    if (sp8 < sp4) {
        var_f2_302 = (sp8 - sp4) - var_f0_283;
    } else {
        var_f2_302 = (sp8 - sp4) + var_f0_283;
    }
    *arg8 = (f32) (var_f2_302 / temp_f12_271);
    temp_f14_313 = temp_f16_143 * sp18;
    temp_f10_315 = sp20 * temp_f18_155;
    sp10 = temp_f10_315;
    if (temp_f14_313 < temp_f10_315) {
        var_f2_323 = (temp_f14_313 - temp_f10_315) - var_f0_283;
    } else {
        var_f2_323 = (temp_f14_313 - sp10) + var_f0_283;
    }
    temp_f0_328 = var_f2_323 / temp_f12_271;
    *arg9 = temp_f0_328;
    temp_f6_332 = (s32) *arg8;
    if ((((s16) temp_f6_332 == arg0) && ((s16) (s32) temp_f0_328 == arg1)) || (((s16) temp_f6_332 == arg2) && ((s16) (s32) temp_f0_328 == arg3)) || (((s16) temp_f6_332 == (s16) arg4) && ((s16) (s32) temp_f0_328 == (s16) arg5)) || ((var_v0_369 = 1, ((s16) temp_f6_332 == (s16) arg6)) && ((s16) (s32) temp_f0_328 == (s16) arg7))) {
        var_v0_369 = 3;
    }
    return var_v0_369;
}
#endif

u8 func_global_asm_80725B38(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5) {
    return (arg0 >= arg2)
        && (arg4 >= arg0)
        && (arg1 >= arg3)
        && (arg5 >= arg1);
}

s32 func_global_asm_807255A8(s16, s16, s16, s16, s32, s32, s32, s32, void *, void *);

s32 func_global_asm_80725BA4(s16 x, s16 z, FenceStruct *arg2) {
    s32 var_v0;
    f32 sp68;
    f32 sp64;
    s16 i;
    u8 c0;
    u8 v0;
    s16 c1;

    c1 = 0;
    if (func_global_asm_80725B38(x, z, arg2->unk0, arg2->unk2, arg2->unk4, arg2->unk6)) {
        c0 = 0;
        for (i = 1; i < arg2->unk8; i++) {
            if ((i + 1) != arg2->unk8) {
                var_v0 = func_global_asm_807255A8(x, z, -0x8000, -0x8000, arg2->unkC[i].x, arg2->unkC[i].z, arg2->unkC[i + 1].x, arg2->unkC[i + 1].z, &sp68, &sp64);
            } else {
                var_v0 = func_global_asm_807255A8(x, z, -0x8000, -0x8000, arg2->unkC[i].x, arg2->unkC[i].z, arg2->unkC[1].x, arg2->unkC[1].z, &sp68, &sp64);
            }
            c1 += var_v0 != 0;
            if (var_v0 == 3) {
                c0++;
            }
        }
        if ((c0 != 0) && !(c0 & 1) && (c1 == c0)) {
            c1--;
        }
    }
    v0 = c1;
    return v0 & 1;
}

u8 func_global_asm_80725DC0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    f32 sp4C;
    f32 sp48;
    f32 sp44;

    func_global_asm_8061F2B8(arg4, 0.0f, arg5, arg0, 0.0f, arg1, arg2, 0.0f, arg3, &sp4C, &sp48, &sp44);
    return ((sp4C - arg4) * (sp4C - arg4) + (sp44 - arg5) * (sp44 - arg5)) < (arg6 * arg6);
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80725ED4)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_1295B0/func_global_asm_80725ED4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80725ED4(s32 arg0, Actor *arg1, FenceStruct *arg2, s16 *arg3, s16 *arg4, s16 *arg5) {
    s32 sp50;
    f32 temp_f0_114;
    f32 temp_f0_91;
    f32 temp_f2_115;
    f32 temp_f2_92;
    s16 var_s2_32;
    s32 temp_s6_4;
    s32 temp_v0_9;
    s32 var_a0_98;
    s32 var_fp_21;
    s32 var_s3_23;
    s32 var_s7_19;
    u8 temp_v0_40;
    void *temp_s0_39;

    temp_s6_4 = arg0 & 0xFF;
    temp_v0_9 = temp_s6_4 & 1;
    var_s7_19 = 0;
    var_fp_21 = 0;
    if (temp_v0_9 != 0) {
        var_s3_23 = 0;
    } else {
        var_s3_23 = 0xF423F;
    }
    var_s2_32 = 0;
    if (arg2->unk10 > 0) {
        sp50 = temp_v0_9;
loop_5:
        temp_s0_39 = arg2->unk14 + (var_s2_32 * 0xA);
        temp_v0_40 = M2C_FIELD(temp_s0_39, u8 *, 6);
        if (!(temp_v0_40 & 0x80) && ((temp_v0_40 & 0x7F) == 3) && (func_global_asm_80725DC0((s16) (s32) arg1->position.f[0], (s16) (s32) arg1->position.f[2], M2C_FIELD(temp_s0_39, s16 *, 0), M2C_FIELD(temp_s0_39, s16 *, 4), (s16) (s32) D_global_asm_807FDC94->position.f[0], (s16) (s32) D_global_asm_807FDC94->position.f[2], 0x14) == 0) && (func_global_asm_80726164(arg1, M2C_FIELD(temp_s0_39, s16 *, 0), M2C_FIELD(temp_s0_39, s16 *, 2), M2C_FIELD(temp_s0_39, s16 *, 4), arg2) != 0) && (((sp50 != 0) && (temp_f0_91 = D_global_asm_807FDC94->position.f[0] - (f32) M2C_FIELD(temp_s0_39, s16 *, 0), temp_f2_92 = D_global_asm_807FDC94->position.f[2] - (f32) M2C_FIELD(temp_s0_39, s16 *, 4), var_a0_98 = (s32) ((temp_f0_91 * temp_f0_91) + (temp_f2_92 * temp_f2_92)), ((var_s3_23 < var_a0_98) != 0))) || ((temp_s6_4 & 2) && (temp_f0_114 = arg1->position.f[0] - (f32) M2C_FIELD(temp_s0_39, s16 *, 0), temp_f2_115 = arg1->position.f[2] - (f32) M2C_FIELD(temp_s0_39, s16 *, 4), var_a0_98 = (s32) ((temp_f0_114 * temp_f0_114) + (temp_f2_115 * temp_f2_115)), ((var_a0_98 < var_s3_23) != 0))))) {
            var_s3_23 = var_a0_98;
            *arg3 = M2C_FIELD(temp_s0_39, s16 *, 0);
            var_fp_21 = 1;
            *arg4 = M2C_FIELD(temp_s0_39, s16 *, 2);
            *arg5 = M2C_FIELD(temp_s0_39, s16 *, 4);
            if ((temp_s6_4 & 0x80) && (((s32) (rand() >> 0xF) % 100) >= 0x33)) {
                var_s7_19 = 1;
            }
        }
        var_s2_32 += 1;
        if ((var_s2_32 < arg2->unk10) && (var_s7_19 == 0)) {
            goto loop_5;
        }
    }
    return var_fp_21;
}
#endif

s32 func_global_asm_80726164(Actor *actor, s16 x, s16 y, s16 z, FenceStruct *arg4) {
    s32 var_v0;
    f32 sp98;
    f32 sp94;
    f32 x0, y0, z0;
    u8 var_s3;
    u8 var_s5;
    s16 i;
    s16 var_s6;
    FenceAStruct *a;

    var_s6 = 0;
    var_s5 = 0;
    x0 = actor->x_position;
    y0 = actor->y_position + actor->unk15E;
    z0 = actor->z_position;
    for (i = 1; i < arg4->unk8; i++) {
        if ((i + 1) != arg4->unk8) {
            var_v0 = func_global_asm_807255A8(x, z, -0x8000, -0x8000, arg4->unkC[i].x, arg4->unkC[i].z, arg4->unkC[i + 1].x, arg4->unkC[i + 1].z, &sp98, &sp94);
        } else {
            var_v0 = func_global_asm_807255A8(x, z, -0x8000, -0x8000, arg4->unkC[i].x, arg4->unkC[i].z, arg4->unkC[1].x, arg4->unkC[1].z, &sp98, &sp94);
        }
        var_s6 += var_v0 != 0;
        if (var_v0 == 3) {
            var_s5++;
        }
    }
    if ((var_s5 != 0) && !(var_s5 & 1) && (var_s6 == var_s5)) {
        var_s6--;
    }
    var_s3 = TRUE;
    if (var_s6 & 1) {
        for (i = 0; var_s3 && i < arg4->unk10; i++) {
            a = &arg4->unk14[i];
            if (a->unk6 & 0x80) {
                continue;
            }
            if ((((a->unk6 & 0x7F) != 0) && ((a->unk6 & 0x7F) != 5))) {
                continue;
            }
            if (!func_global_asm_80725DC0(x0, z0, x, z, a->unk0, a->unk4, a->unk7)) {
                continue;
            }
            a = &arg4->unk14[i];
            if ((a->unk2 <= y0) && (y0 <= (a->unk8 + a->unk2))) {
                var_s3 = FALSE;
            }
        }
    } else {
        var_s3 = FALSE;
    }
    return var_s3;
}

// arg0 Actor, doable, rodata
#if 1 // NMDRAFT func_global_asm_807264B0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_1295B0/func_global_asm_807264B0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_807264B0(void *arg0, M2C_UNK arg1, M2C_UNK arg2, void *arg3) {
    f32 temp_f0_108;
    f32 temp_f20_35;
    f32 temp_f22_36;
    f32 temp_f24_37;
    f32 temp_f2_110;
    f64 var_f10_70;
    s16 temp_a2_99;
    s16 temp_a3_100;
    s16 temp_v0_81;
    s16 var_s1_39;
    s16 var_t0_31;
    s32 temp_t9_56;
    s32 var_s5_34;
    u8 temp_a1_53;
    u8 temp_t3_66;
    u8 temp_v0_101;
    void *temp_v1_52;

    M2C_FIELD(arg0, s16 *, 0xF4) = 0;
    M2C_FIELD(arg0, s16 *, 0xF6) = 0xFFF;
    var_t0_31 = M2C_FIELD(arg3, s16 *, 0x10);
    var_s5_34 = 0;
    temp_f20_35 = M2C_FIELD(arg0, f32 *, 0x7C);
    temp_f22_36 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f24_37 = M2C_FIELD(arg0, f32 *, 0x84);
    var_s1_39 = 0;
    if (var_t0_31 > 0) {
        do {
            temp_v1_52 = M2C_FIELD(arg3, s32 *, 0x14) + (var_s1_39 * 0xA);
            temp_a1_53 = M2C_FIELD(temp_v1_52, u8 *, 6);
            temp_t9_56 = temp_a1_53 & 0x7F;
            if (!(temp_a1_53 & 0x80)) {
                if ((temp_t9_56 != 0) && (temp_t9_56 != 1)) {
                    if (temp_t9_56 == 5) {
                        temp_t3_66 = D_global_asm_807FDC9C->unkD;
                        var_f10_70 = (f64) temp_t3_66;
                        if ((s32) temp_t3_66 < 0) {
                            var_f10_70 += 4294967296.0;
                        }
                        if ((f64) M2C_FIELD(arg0, f32 *, 0xB8) < (var_f10_70 * 1.4)) {
                            goto block_9;
                        }
                    }
                } else {
block_9:
                    temp_v0_81 = M2C_FIELD(temp_v1_52, s16 *, 2);
                    if (((f32) temp_v0_81 <= temp_f22_36) && (temp_f22_36 <= (f32) (temp_v0_81 + M2C_FIELD(temp_v1_52, u8 *, 8)))) {
                        temp_a2_99 = M2C_FIELD(temp_v1_52, s16 *, 0);
                        temp_a3_100 = M2C_FIELD(temp_v1_52, s16 *, 4);
                        temp_v0_101 = M2C_FIELD(temp_v1_52, u8 *, 7);
                        temp_f0_108 = temp_f20_35 - (f32) temp_a2_99;
                        temp_f2_110 = temp_f24_37 - (f32) temp_a3_100;
                        if (((temp_f0_108 * temp_f0_108) + (temp_f2_110 * temp_f2_110)) < (f32) (temp_v0_101 * temp_v0_101)) {
                            var_s5_34 = 1;
                            func_global_asm_806755A8((s32) temp_f20_35, (s32) temp_f24_37, (s32) temp_a2_99, (s32) temp_a3_100, (s32) (arg0 + 0xF4), (s32) (arg0 + 0xF6));
                            M2C_FIELD(arg0, s8 *, 0xFC) = 1;
                            M2C_FIELD(arg0, s8 *, 0xFD) = 1;
                            var_t0_31 = M2C_FIELD(arg3, s16 *, 0x10);
                        }
                    }
                }
            }
            var_s1_39 += 1;
        } while (var_s1_39 < var_t0_31);
    }
    return var_s5_34;
}
#endif

void func_global_asm_807266E8(Actor *arg0, CharacterSpawner *arg1) {
    arg0->x_position = arg1->unk4;
    arg0->y_position = arg1->unk6;
    arg0->unk8C = arg1->unk6;
    arg0->z_position = arg1->unk8;
    arg0->y_rotation = arg1->unk2;
}

extern s16 D_global_asm_807502E0;
extern f32 D_global_asm_807502E8;
extern s32 D_global_asm_807FBB68;

void func_global_asm_80726744(Actor* arg0, EnemySpawner* arg1) {
    AAD_global_asm_80729B00* AAD; // char spawner actor aad - 3C
    s16 rot;
    s16 pad2;
    u8 temp_v0;
    u8 temp_v0_3;
    s16 temp_a3; // 34
    Struct8075EB80* temp_v1;
    u8 var_a2; // 2f
    s16* temp_v1_2;
    s32 pad;

    temp_v0 = arg1->alternative_enemy_spawn;
    AAD = arg0->AAD_as_array[0];
    var_a2 = D_global_asm_80755698[temp_v0];
    arg1->spawn_state = 5;
    arg1->tied_actor = arg0;
    arg1->unk30 = 1.0f;
    temp_v1 = &D_global_asm_8075EB80[temp_v0];
    arg1->unk2C = 0.01f;
    if (temp_v1->unk17) {
        arg1->unk38 = 1.0 / temp_v1->unk17;
    } else {
        arg1->unk38 = 0.0f;
    }
    temp_a3 = temp_v1->unk4;
    if (temp_a3) {
        playActorAnimation(arg0, temp_a3);
    }
    D_global_asm_807FDC98 = arg1;
    func_global_asm_8072B79C(temp_a3, temp_a3, temp_a3);
    if (arg0->animation_state) {
        func_global_asm_807248B0(arg0, ((arg1->init.scale * 5) / 255.0) * 0.15);
    }
    func_global_asm_807266E8(arg0, (CharacterSpawner* ) arg1);
    arg0->unkDE = 0x400;
    arg0->y_acceleration = D_global_asm_807502E8;
    arg0->terminal_velocity = D_global_asm_807502E0;
    arg0->unk12C = arg1->chunk;
    if (temp_v1->unkE == 0) {
        arg0->draw_distance = 0x7D0;
    }
    func_global_asm_8072B324(arg0, (s32) arg1->init.max_idle_speed);
    AAD->unk0 = arg1;
    rot = arg0->y_rotation;
    arg0->unkEE = rot;
    AAD->unk25 = 0;
    AAD->unk34 = 0xFF;
    AAD->unk8 = rot;
    AAD->unk10 = arg0->x_position;
    AAD->unk12 = arg0->y_position;
    AAD->unk14 = arg0->z_position;
    arg0->noclip_byte = 0x24;
    arg0->object_properties_bitfield &= ~0x10000;
    arg0->object_properties_bitfield |= 0x20000;
    arg0->object_properties_bitfield |= temp_v1->unk8;
    if (arg0->animation_state != NULL) {
        arg0->unk68 |= 0xC0;
    }
    arg0->unk16E = temp_v1->unk14;
    arg0->unk16F = temp_v1->unk15;
    temp_v0_3 = temp_v1->unkF;
    AAD->unk22 = temp_v0_3;
    AAD->unk23 = temp_v0_3;
    AAD->unk1E = temp_v1->unk10;
    AAD->unk1F = temp_v1->unk11;
    AAD->unk21 = temp_v1->unk12;
    AAD->unk35 = temp_v1->unk13;
    AAD->unk37 = temp_v1->unk16;
    arg0->control_state = arg1->init.aggro;
    arg0->control_state_progress = 0;
    switch (var_a2) {                               /* switch 1 */
        case 0:                                         /* switch 1 */
        case 2:                                         /* switch 1 */
        case 3:                                         /* switch 1 */
            arg1->properties_bitfield |= 0x4000;
        case 1:                                         /* switch 1 */
            arg1->properties_bitfield |= 8;
            break;
        case 10:                                        /* switch 1 */
            arg1->properties_bitfield |= 0x80;
            break;
        case 6:                                         /* switch 1 */
            temp_v1_2 = arg0->AAD_as_array[2];
            if (arg0->unk58 == ACTOR_CUTSCENE_OBJECT) {
                *temp_v1_2 = D_global_asm_8075570C[arg1->init.cs_model];
            } else {
                *temp_v1_2 = func_global_asm_80613448(arg0);
            }
            break;
        }
        arg0->unk16A = 0xFF;
        arg0->unk16B = 0xFF;
        arg0->unk16C = 0xFF;
        switch (current_map) {
        case MAP_BUSY_BARREL_BARRAGE_EASY:
        case MAP_BUSY_BARREL_BARRAGE_NORMAL:
        case MAP_BUSY_BARREL_BARRAGE_HARD:
            arg1->init.max_aggro_speed = MIN(0xFF, arg1->init.max_aggro_speed + (arg1->counter * 0xA));
            break;
        case MAP_FUNGI_DOGADON:
        case MAP_AZTEC_DOGADON:
            if (var_a2 == 6) {
                case MAP_DK_RAP:
                    arg0->unk130 = 0x3C;
                    arg0->unk131 = 0x3C;
                    arg0->control_state = 0;
                    arg0->control_state_progress = 0;
                    arg0->noclip_byte = 1;
                    arg0->object_properties_bitfield |= 0x10000000;
                case MAP_JAPES_MINECART:
                case MAP_AZTEC_BEETLE_RACE:
                case MAP_FACTORY_CAR_RACE:
                case MAP_HELM_LEVEL_INTROS_GAME_OVER:
                case MAP_GALLEON_SEAL_RACE:
                case MAP_FUNGI_MINECART:
                case MAP_CAVES_BEETLE_RACE:
                case MAP_CASTLE_MINECART:
                case MAP_HELM_INTRO_STORY:
                case MAP_DK_ISLES_DK_THEATRE:
                case MAP_ROCK_INTRO_STORY:
                case MAP_CASTLE_CAR_RACE:
                case MAP_BLOOPERS_ENDING:
                    arg1->properties_bitfield |= 0x20;
                case MAP_KROOL_BARREL_LANKY_MAZE:
                case MAP_STASH_SNATCH_NORMAL:
                case MAP_MAD_MAZE_MAUL_EASY:
                case MAP_STASH_SNATCH_EASY:
                case MAP_KROOL_BARREL_CHUNKY_HIDDEN_KREMLING_GAME:
                    arg0->object_properties_bitfield |= 0x800000;
            }
            break;
        case MAP_MAD_MAZE_MAUL_NORMAL:
            arg0->object_properties_bitfield |= 0x800000;
        case MAP_MAD_MAZE_MAUL_HARD:
        case MAP_BEAVER_BOTHER_EASY:
        case MAP_MAD_MAZE_MAUL_INSANE:
        case MAP_BEAVER_BOTHER_NORMAL:
        case MAP_BEAVER_BOTHER_HARD:
        case MAP_KROOL_BARREL_DIDDY_KREMLING_GAME:
            if (arg1->init.aggro != 4) {
                AAD->unk37 = 7U;
            }
            break;
        case MAP_KROOL_BARREL_DK_RAMBI_GAME:
            arg0->draw_distance = 0x7D0;
        case MAP_KROOL_BARREL_CHUNKY_SHOOTING_GAME:
            arg1->properties_bitfield |= 4;
            break;
        case MAP_MAIN_MENU:
            arg0->object_properties_bitfield &= ~0x01000000;
            break;
    }
    if (cc_number_of_players >= 2) {
        AAD->unk4 = character_change_array[RandClamp(cc_number_of_players)].playerPointer;
    } else {
        AAD->unk4 = gPlayerPointer;
    }
    arg1->animation_speed = 0.75f;
    arg0->floor = arg1->init.y_pos;
    if (var_a2 != 8) {
        func_global_asm_80665564(arg0, 0.0f);
        if (D_global_asm_807FBB68 & 2) {
            arg0->locked_to_pad = 0;
        } else if ((var_a2 == 4) || (arg0->unk58 == ACTOR_FAIRY)) {
            arg1->properties_bitfield |= 0x800;
            arg0->locked_to_pad = 0;
        } else if (arg0->locked_to_pad == 1) {
            arg1->properties_bitfield |= 0x200;
        }
    }
    if (var_a2 == 5) {
        gCurrentActorPointer->unk6A |= 4;
        gCurrentActorPointer->unk6C |= 4;
    }
}

u8 func_global_asm_80726D7C(u8 arg0) {
    return func_global_asm_80726DEC(arg0, 5) || func_global_asm_80726DEC(arg0, 6);
}

u8 func_global_asm_80726DC0(u8 arg0) {
    return func_global_asm_80726DEC(arg0, 7);
}

u8 func_global_asm_80726DEC(u8 arg0, u8 arg1) {
    s16 i;
    EnemySpawner *var_v1;

    var_v1 = D_global_asm_80755694->firstSpawner;
    for (i = 0; i < D_global_asm_80755694->count; i++) {
        if (var_v1->init.spawn_trigger == arg0) {
            return (var_v1->spawn_state == arg1);
        }
        var_v1++;
    }
    return 0;
}

void func_global_asm_80726E60(u16 arg0, u8 arg1) {
    Actor *temp_v1;
    EnemySpawner *var_v0;
    s16 i;

    var_v0 = D_global_asm_80755694->firstSpawner;
    for (i = 0; i < D_global_asm_80755694->count; i++) {
        if (var_v0->spawn_state == 5) {
            temp_v1 = var_v0->tied_actor;
            if (temp_v1->interactable & arg0) {
                temp_v1->control_state = arg1;
            }
        }
        var_v0++;
    }
}

void func_global_asm_80726EE0(u8 arg0) {
    EnemySpawner *var_s0;
    s16 i;

    var_s0 = D_global_asm_80755694->firstSpawner;
    for (i = 0; i < D_global_asm_80755694->count; i++)  {
        if (!(var_s0->properties_bitfield & 0x80)) {
            if (var_s0->spawn_state == 5 && (var_s0->tied_actor->interactable & 2)) {
                func_global_asm_80679290(var_s0->tied_actor, 0, 8, 0, 0, 0, 1);
            } else if (var_s0->spawn_state == 6 && (var_s0->tied_actor->interactable & 2)) {
                var_s0->spawn_state = 7;
                var_s0->respawn_time = var_s0->init.respawn_timer_init * 0x1E;
                func_global_asm_8061CFCC(var_s0->tied_actor);
                deleteActor(var_s0->tied_actor);
            }
            switch (arg0) {
                case 0:
                case 1:
                    var_s0->properties_bitfield |= 2;
                    break;
                case 2:
                    var_s0->properties_bitfield &= ~2;
                    break;
                default:
                    break;
            }
        }
        var_s0++;
    }
}

void func_global_asm_8072707C(s16 spawn_trigger, u8 arg1, u16 arg2) {
    Actor *actor = getSpawnerTiedActor(spawn_trigger, arg2);
    if (actor) {
        actor->control_state = arg1;
        actor->control_state_progress = 0;
    }
}

Actor *getSpawnerTiedActor(s16 spawn_trigger, u16 arg1) {
    s16 i;
    EnemySpawner *var_v1;

    var_v1 = D_global_asm_80755694->firstSpawner;
    for (i = 0; i < D_global_asm_80755694->count; i++) {
        if (spawn_trigger == var_v1->init.spawn_trigger) {
            if (var_v1->spawn_state == 5) {
                var_v1->properties_bitfield |= arg1;
                return var_v1->tied_actor;
            }
            if ((var_v1->spawn_state == 6) && (arg1 & 0x400)) {
                func_global_asm_80678428(var_v1->tied_actor);
                var_v1->spawn_state = 5;
                return var_v1->tied_actor;
            }
        }
        var_v1++;
    }
    return NULL;
}

u8 func_global_asm_80727194(Actor *arg0) {
    s16 i;
    EnemySpawner *var_v1;

    var_v1 = D_global_asm_80755694->firstSpawner;
    for (i = 0; i < D_global_asm_80755694->count; i++) {
        if (arg0 == var_v1->tied_actor) {
            if (var_v1->spawn_state == 5) {
                return var_v1->init.spawn_trigger;
            }
        }
        var_v1++;
    }
    return 0;
}

Actor *func_global_asm_807271F4(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    s16 i;
    Struct8075EB80 *temp_v0;
    EnemySpawner *var_s0;

    var_s0 = D_global_asm_80755694->firstSpawner;
    for (i = 0; i < D_global_asm_80755694->count; i++) {
        if (arg0 == var_s0->init.spawn_trigger) {
            if (var_s0->spawn_state != 5) {
                temp_v0 = &D_global_asm_8075EB80[var_s0->alternative_enemy_spawn];
                if (spawnActor(temp_v0->unk0, temp_v0->unk2) != 0) {
                    var_s0->properties_bitfield |= 4;
                    func_global_asm_80726744(gLastSpawnedActor, var_s0);
                    if (arg1 != 0) {
                        gLastSpawnedActor->x_position = arg1;
                        gLastSpawnedActor->y_position = arg2;
                        gLastSpawnedActor->z_position = arg3;
                        gLastSpawnedActor->unkEE = arg4;
                        gLastSpawnedActor->y_rotation = arg4;
                    }
                    gLastSpawnedActor->unkB8 = arg5;
                    gLastSpawnedActor->y_velocity = arg6;
                    gLastSpawnedActor->unk6A = 0;
                    return gLastSpawnedActor;
                }
            }
        }
        var_s0++;
    }
    return NULL;
}

void func_global_asm_807273A8(s16 arg0, u8 arg1) {
    u8 temp_t0;
    s16 sp34;

    temp_t0 = D_global_asm_807FDC98->unk20[arg1].unk0;
    sp34 = (func_global_asm_80665AE4(D_global_asm_807FDC94->x_position, D_global_asm_807FDC94->z_position, D_global_asm_807FDCA0->unk14[temp_t0].unk0, D_global_asm_807FDCA0->unk14[temp_t0].unk4) * 4096.0f) / 360.0f;
    if (func_global_asm_807271F4(arg0, D_global_asm_807FDCA0->unk14[temp_t0].unk0, D_global_asm_807FDCA0->unk14[temp_t0].unk2, D_global_asm_807FDCA0->unk14[temp_t0].unk4, sp34, RandClamp(100) + 0x64, RandClamp(100) + 0xC8) != 0) {
        gLastSpawnedActor->control_state = 0x17;
        gLastSpawnedActor->control_state_progress = 0;
    }
}

void func_global_asm_8072752C(s16 arg0, s16 x1, s16 y1, s16 z1, s16 x2, s16 y2, s16 z2, s16 arg7, s16 arg8) {
    s16 sp46;
    f32 sp40;
    s32 pad[2];

    sp46 = func_global_asm_80665DE0(x2, z2, x1, z1);
    sp40 = sqrtf(((x2 - x1) * (x2 - x1)) + ((y2 - y1) * (y2 - y1)) + ((z2 - z1) * (z2 - z1)));
    if (func_global_asm_807271F4(arg0, x1, y1, z1, sp46, sqrtf(((x2 - x1) * (x2 - x1)) + ((z2 - z1) * (z2 - z1))) / (sp40 / arg7), arg8)) {
        gLastSpawnedActor->control_state = 0x17;
        gLastSpawnedActor->control_state_progress = 0;
    }
}

void func_global_asm_80727678(void) {
    s32 pad;
    s16 i, j;
    EnemySpawner *var_s0;
    Struct807FBB70_unk278 *temp_t0;

    var_s0 = D_global_asm_80755694->firstSpawner;
    for (i = 0; i < D_global_asm_80755694->count; i++) {
        for (j = 0; j < D_global_asm_807FBB70.unk254; j++) {
            temp_t0 = D_global_asm_807FBB70.unk278[j];
            if (temp_t0->unk0 != var_s0->init.spawn_trigger) {
                continue;
            }
            switch (D_global_asm_807FBB70.unk258[j]) {
            case 1:
                if (
                    (var_s0->spawn_state == 0) && 
                    func_global_asm_807317FC(current_map, var_s0->init.spawn_trigger) && 
                    spawnActor(D_global_asm_8075EB80[var_s0->alternative_enemy_spawn].unk0, D_global_asm_8075EB80[var_s0->alternative_enemy_spawn].unk2)) {
                    func_global_asm_80726744(gLastSpawnedActor, var_s0);
                } else if ((var_s0->spawn_state == 3) && 
                    func_global_asm_807317FC(current_map, var_s0->init.spawn_trigger)) {
                    if (spawnActor(D_global_asm_8075EB80[var_s0->alternative_enemy_spawn].unk0, D_global_asm_8075EB80[var_s0->alternative_enemy_spawn].unk2)) {
                        func_global_asm_80726744(gLastSpawnedActor, var_s0);
                        gLastSpawnedActor->control_state = 0x36;
                    }
                }
                break;
            case 2:
                if (var_s0->spawn_state == 7) {
                    var_s0->spawn_state = var_s0->init.something_spawn_state;
                    break;
                }
                break;
            case 3:
            case 4:
                if (var_s0->spawn_state == 5) {
                    func_global_asm_8067AB20(gCurrentActorPointer, var_s0->tied_actor, 0x01000000, D_global_asm_807FBB70.unk258[j], temp_t0, 0U);
                    break;
                }
                break;
            }
        }
        var_s0++;
    }
}

void func_global_asm_807278C0(EnemySpawner *arg0) {
    u8 temp_v0;

    if (current_map == MAP_FUNGI && extra_player_info_pointer->unk1F0 & 0x100000 && D_global_asm_80755698[arg0->init.enemy_value] != 0xA) {
        switch (arg0->init.enemy_value) {
            case 28: // TODO: Enemy type enum
                arg0->alternative_enemy_spawn = 0x63;
                return;
            case 9: // TODO: Enemy type enum
                arg0->alternative_enemy_spawn = 0x54;
                return;
            case 44: // TODO: Enemy type enum
                arg0->alternative_enemy_spawn = 0x67;
                return;
        }
    } else {
        arg0->alternative_enemy_spawn = arg0->init.enemy_value;
    }
}

u8 func_global_asm_8072818C(EnemySpawner *, s32);

void func_global_asm_80727958(void) {
    Actor *temp_a0;
    Actor *temp_a0_2;
    Actor *temp_a0_3;
    Actor *temp_a0_4;
    Actor *temp_a0_5;
    Actor *temp_a0_6;
    Actor *temp_v0_5;
    EnemyMovementBox *temp_v0_4;
    EnemySpawner *var_s0;
    Struct8075EB80 *temp_v0_2;
    Struct8075EB80 *temp_v0_3;
    f32 dz;
    f32 dx;
    s16 temp_v0;
    s16 j;
    s16 i;
    u8 temp_a1;
    s32 temp_f16;
    s32 temp_lo;
    s32 temp_t4;
    s32 var_s1;
    s32 min_dist;
    s32 var_v0;
    u8 temp_v0_6;
    u8 temp_v0_7;
    PlayerAdditionalActorData *PaaD;

    var_s0 = D_global_asm_80755694->firstSpawner;
    for (i = 0; i < D_global_asm_80755694->count; i++) {
        temp_a1 = (var_s0->spawn_state > 4) && (var_s0->spawn_state < 7);
        if (temp_a1 != 0) {
            D_global_asm_807FDC90 = var_s0->tied_actor->additional_actor_data;
        }
        var_s1 = D_global_asm_8075EB80[var_s0->alternative_enemy_spawn].unkE * 100;
        var_s1 = var_s1 * var_s1;
        if (temp_a1 != 0) {
            var_s0->chunk = var_s0->tied_actor->unk12C;
        }
        if ((var_s1 == 0) || (var_s0->properties_bitfield & 4) || (D_global_asm_807FBB64 & 0x100)) {
            var_s1 = 0x7FFFFFFF;
        }
        if ((temp_a1 != 0) && var_s0->tied_actor->control_state == 0x3B) {
            func_global_asm_8061CFCC(var_s0->tied_actor);
            deleteActor(var_s0->tied_actor);
            var_s0->spawn_state = 0;
        } else if ((temp_a1 != 0) && var_s0->tied_actor->control_state == 0x3C) {
            func_global_asm_8061CFCC(var_s0->tied_actor);
            deleteActor(var_s0->tied_actor);
            var_s0->spawn_state = var_s0->init.something_spawn_state;
            var_s0->properties_bitfield &= 0xFFFB;
        } else {
            if ((var_s0->spawn_state == 7) && (var_s0->respawn_time != 0)) {
                if (!(var_s0->properties_bitfield & 2)) {
                    var_s0->respawn_time--;
                    if (var_s0->respawn_time == 0) {
                        var_s0->counter += 1;
                        var_s0->spawn_state = var_s0->init.something_spawn_state;
                        var_s0->chunk = func_global_asm_806531B8(var_s0->init.x_pos, var_s0->init.y_pos, var_s0->init.z_pos, 0);
                        func_global_asm_807278C0(var_s0);
                        temp_v0_2 = &D_global_asm_8075EB80[var_s0->alternative_enemy_spawn];
                        if (spawnActor(temp_v0_2->unk0, temp_v0_2->unk2)) {
                            func_global_asm_80726744(gLastSpawnedActor, var_s0);
                            gLastSpawnedActor->control_state = 0x36;
                            var_s0->properties_bitfield |= 1;
                        }
                    }
                }
            } else if (var_s0->spawn_state == 2) {
                if ((func_global_asm_80727F20(var_s0, var_s1)) && (func_global_asm_807317FC(current_map, var_s0->init.spawn_trigger))) {
                    func_global_asm_807278C0(var_s0);
                    temp_v0_3 = &D_global_asm_8075EB80[var_s0->alternative_enemy_spawn];
                    if (spawnActor(temp_v0_3->unk0, temp_v0_3->unk2)) {
                        func_global_asm_80726744(gLastSpawnedActor, var_s0);
                    }
                }
            } else if ((temp_a1 != 0) && var_s0->tied_actor->control_state == 0x40) {
                temp_v0_4 = var_s0->movement_box_pointer;
                var_s0->spawn_state = 7;
                var_s0->respawn_time = var_s0->init.respawn_timer_init * 30;
                if (temp_v0_4->unk1C == var_s0->tied_actor) {
                    temp_v0_4->unk1C = 0;
                }
                func_global_asm_8061CFCC(var_s0->tied_actor);
                deleteActor(var_s0->tied_actor);
            } else if (temp_a1 != 0) {
                min_dist = 999999;
                temp_v0_5 = D_global_asm_807FDC90->unk4;
                if ((temp_v0_5->interactable & 1) && (temp_v0_5->control_state == 0x67)) {
                    temp_a0_4 = var_s0->tied_actor;
                    if ((temp_a0_4->interactable & 2) && (var_s0->spawn_state == 5)) {
                        temp_v0_6 = temp_a0_4->control_state;
                        if ((temp_v0_6 != 0x16) && (temp_v0_6 != 0x37) && !(var_s0->properties_bitfield & 0x40)) {
                            temp_a0_4->control_state = 0x16;
                            var_s0->tied_actor->control_state_progress = 0;
                        }
                    }
                }
                if (cc_number_of_players > 1) {
                    for (j = 0; j < cc_number_of_players; j++) {
                        PaaD = character_change_array->playerPointer->PaaD;
                        dz = gCurrentActorPointer->z_position - character_change_array[j].playerPointer->z_position;
                        dx = gCurrentActorPointer->x_position - character_change_array[j].playerPointer->x_position;
                        temp_f16 = SQ(dz) + SQ(dx);
                        if ((temp_f16 < min_dist) || (PaaD->unkD4 != 0)) {
                            min_dist = temp_f16;
                            D_global_asm_807FDC90->unk4 = character_change_array[j].playerPointer;
                        }

                    }
                }
                if (var_s0->spawn_state == 6) {
                    if (func_global_asm_8072818C(var_s0, var_s1) != 0) {
                        deleteActor(var_s0->tied_actor);
                        var_s0->spawn_state = var_s0->init.something_spawn_state;
                    } else if (func_global_asm_80728004(var_s0, var_s1) != 0) {
                        func_global_asm_80678428(var_s0->tied_actor);
                        var_s0->spawn_state = 5;
                        var_s0->properties_bitfield |= 0x8000;
                    }
                } else if ((var_s0->spawn_state == 5) && (func_global_asm_807280C8(var_s0, var_s1) != 0)) {
                    if ((var_s0->tied_actor->control_state != 0x16) && (var_s0->tied_actor->control_state != 0x37)) {
                        if (var_s0->tied_actor->unk58 == ACTOR_FAIRY) {
                            func_global_asm_80602B60(0x42, 0U);
                        }
                        func_global_asm_80605314(var_s0->tied_actor, 0U);
                        func_global_asm_80605314(var_s0->tied_actor, 1U);
                        func_global_asm_80678458(var_s0->tied_actor);
                        var_s0->spawn_state = 6;
                        D_global_asm_807FDC90->unk18 = 0;
                    }
                }
            }
        }
        var_s0++;
    }
}

u8 func_global_asm_80727F20(EnemySpawner *arg0, s32 arg1) {
    return (((character_change_array[0].look_at_eye_x - arg0->init.x_pos) * (character_change_array[0].look_at_eye_x - arg0->init.x_pos))
        + ((character_change_array[0].look_at_eye_y - arg0->init.y_pos) * (character_change_array[0].look_at_eye_y - arg0->init.y_pos))
        + ((character_change_array[0].look_at_eye_z - arg0->init.z_pos) * (character_change_array[0].look_at_eye_z - arg0->init.z_pos)) < arg1)
        && ((D_global_asm_80755698[arg0->alternative_enemy_spawn] == 6)
            || (arg0->properties_bitfield & 0x20)
            || func_global_asm_80652F24(0, arg0->chunk));
}

u8 func_global_asm_80728004(EnemySpawner *arg0, s32 arg1) {
    return (arg1 > (((character_change_array[0].look_at_eye_x - arg0->tied_actor->x_position) * (character_change_array[0].look_at_eye_x - arg0->tied_actor->x_position))
        + ((character_change_array[0].look_at_eye_y - arg0->tied_actor->y_position) * (character_change_array[0].look_at_eye_y - arg0->tied_actor->y_position))
        + ((character_change_array[0].look_at_eye_z - arg0->tied_actor->z_position) * (character_change_array[0].look_at_eye_z - arg0->tied_actor->z_position))))
        && ((arg0->tied_actor->interactable & 0x40)
            || (arg0->properties_bitfield & 0x20)
            || func_global_asm_80652F24(0, arg0->chunk));
}

u8 func_global_asm_807280C8(EnemySpawner *arg0, s32 arg1) {
    return (arg1 < (((character_change_array[0].look_at_eye_x - arg0->tied_actor->x_position) * (character_change_array[0].look_at_eye_x - arg0->tied_actor->x_position))
        + ((character_change_array[0].look_at_eye_y - arg0->tied_actor->y_position) * (character_change_array[0].look_at_eye_y - arg0->tied_actor->y_position))
        + ((character_change_array[0].look_at_eye_z - arg0->tied_actor->z_position) * (character_change_array[0].look_at_eye_z - arg0->tied_actor->z_position))))
        || (!(arg0->tied_actor->interactable & 0x40)
            && !(arg0->properties_bitfield & 0x20)
            && !func_global_asm_80652F24(0, arg0->chunk));
}

u8 func_global_asm_8072818C(EnemySpawner *arg0, s32 arg1) {
    s32 temp_f0;

    temp_f0 = sqrtf(arg1) * 1.5;
    return ((arg0->tied_actor->interactable & 2) && !(arg0->properties_bitfield & 0x20) && arg0->init.something_spawn_state == 2)
        && (SQ(temp_f0)) < 
            (SQ(character_change_array[0].look_at_eye_x - arg0->tied_actor->x_position))
            + (SQ(character_change_array[0].look_at_eye_y - arg0->tied_actor->y_position))
            + (SQ(character_change_array[0].look_at_eye_z - arg0->tied_actor->z_position));
}

void func_global_asm_8072827C(Struct80755690_unk4 *arg0) {
    s16 i;
    Struct80755690_unk4 *var_v0;

    var_v0 = D_global_asm_80755690->unk4;
    for (i = 0; i < D_global_asm_80755690->unk0; i++) {
        var_v0->unk1C = 0;
        var_v0->unk20 = 0;
        if (var_v0->unk18 == arg0->unkE) {
            arg0->unk1C = var_v0;
            break;
        } else {
            var_v0++;
        }
    }
    if (arg0->unk1C == NULL) {
        arg0->unk1C = D_global_asm_80755690->unk4;
    }
}

void func_global_asm_80728300(s16 *file, FenceDataStruct *fence, SpawnerDataStruct *spawner) {
    s16 j;
    s16 count;
    s16 *file_copy;
    FenceStruct *var_s0;
    Fence6Struct *file_fence_6;
    FenceAStruct *file_fence_a;
    EnemySpawner *var_s0_2;
    SpawnerFileData *file_spawner;
    SpawnerData_unk20 *file_spawner_sub;
    s32 var_s4;
    s16 i;
    s16 var_s3;

    file_copy = file;
    if (file_copy) {
        count = (fence->count = *(file_copy++));
    } else {
        count = (fence->count = 0);
    }
    var_s0 = malloc(count * (sizeof(FenceStruct)));
    fence->data = var_s0;
    for (i = 0; i < fence->count; i++) {
        var_s4 = TRUE;
        if (i) {
            var_s0++;
        }

        var_s0->unk0 = 0x7FFF;
        var_s0->unk2 = var_s0->unk0;
        var_s0->unk4 = -0x8000;
        var_s0->unk6 = var_s0->unk4;
        if (file_copy) {
            count = (var_s0->unk8 = *(file_copy++));
        } else {
            count = (var_s0->unk8 = 0);
        }

        file_fence_6 = file_copy;

        if (count != 0) {
            var_s0->unkC = malloc(count * (sizeof(Fence6Struct)));
        }

        for (j = 0; j < count; j++) {
            var_s0->unkC[j] = *(file_fence_6++);
            var_s0->unk0 = MIN(var_s0->unk0, var_s0->unkC[j].x);
            var_s0->unk2 = MIN(var_s0->unk2, var_s0->unkC[j].z);
            var_s0->unk4 = MAX(var_s0->unk4, var_s0->unkC[j].x);
            var_s0->unk6 = MAX(var_s0->unk6, var_s0->unkC[j].z);
            if (j == 0) {
                var_s3 = var_s0->unkC[j].y;
            } else {
                if (var_s3 != var_s0->unkC[j].y) {
                    var_s4 = FALSE;
                }
                var_s3 = var_s0->unkC[j].y;
            }
        }

        file_copy = file_fence_6;
        if (file_copy) {
            count = (var_s0->unk10 = *(file_copy++));
        } else {
            count = (var_s0->unk10 = 0);
        }

        file_fence_a = file_copy;

        if (count != 0) {
            var_s0->unk14 = malloc(count * (sizeof(FenceAStruct)));
        }

        for (j = 0; j < count; j++) {
            var_s0->unk14[j] = *(file_fence_a++);
        }

        file_copy = file_fence_a;
        if (file_copy) {
            var_s0->unk18 = *(file_copy++);
            var_s0->unk19 = *(file_copy++);
            if (var_s4) {
                var_s0->unk19 = TRUE;
            }
        }
    }

    if (file_copy) {
        count = (spawner->count = *(file_copy++));
    } else {
        count = (spawner->count = 0);
    }

    spawner->data = malloc(count * (sizeof(EnemySpawner)));
    func_global_asm_80611690(spawner->data);
    var_s0_2 = spawner->data;
    file_spawner = (SpawnerFileData *) file_copy;
    for (i = 0; i < spawner->count; i++) {
        if (i) {
            var_s0_2++;
        }
        var_s0_2->init = *(file_spawner++);
        var_s0_2->spawn_state = var_s0_2->init.something_spawn_state;
        var_s0_2->alternative_enemy_spawn = var_s0_2->init.enemy_value;
        var_s0_2->tied_actor = 0;
        var_s0_2->properties_bitfield = 0;
        var_s0_2->respawn_time = 0;
        var_s0_2->counter = 0;
        var_s0_2->unk3C = 0.0f;
        var_s0_2->chunk = func_global_asm_806531B8(var_s0_2->init.x_pos, var_s0_2->init.y_pos, var_s0_2->init.z_pos, 0);
        var_s0_2->unk20 = malloc(var_s0_2->init.unk11 * (sizeof(SpawnerData_unk20)));
        file_spawner_sub = (SpawnerData_unk20 *) file_spawner;
        for (j = 0; j < var_s0_2->init.unk11; j++) {
            var_s0_2->unk20[j] = *(file_spawner_sub++);
        }

        file_spawner = (SpawnerFileData *) file_spawner_sub;
        func_global_asm_8072827C(var_s0_2);
    }
}

u8 func_global_asm_8072881C(u8 arg0, u32 *arg1) {
    u8 phi_v1 = FALSE;
    if ((arg0 & 0x80)
        || (*arg1 + 50 < object_timer
            && (RandChance(0.04))
            && !func_global_asm_80688540(gCurrentActorPointer, arg0))) {
        arg0 &= 0x7F;
        func_global_asm_80688370(gCurrentActorPointer, arg0, 1.0f);
        func_global_asm_806883C8(gCurrentActorPointer, arg0, 1);
        func_global_asm_8068839C(gCurrentActorPointer, arg0, 0);
        func_global_asm_806884B8(gCurrentActorPointer, arg0, 3);
        func_global_asm_80688514(gCurrentActorPointer, arg0);
        func_global_asm_806883F4(gCurrentActorPointer, arg0, 0, 0);
        func_global_asm_8068842C(gCurrentActorPointer, arg0, 2);
        *arg1 = object_timer;
        phi_v1 = TRUE;
    }
    return phi_v1;
}

void func_global_asm_80728950(u8 arg0) {
    func_global_asm_8068842C(gCurrentActorPointer, arg0, 1);
    func_global_asm_80688460(gCurrentActorPointer, arg0, 1);
    func_global_asm_806883F4(gCurrentActorPointer, arg0, 2, 0);
}

void func_global_asm_807289B0(u8 arg0, u8 arg1) {
    func_global_asm_806883F4(gCurrentActorPointer, arg0, arg1, 0);
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_807289E8
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_1295B0/func_global_asm_807289E8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_7FFF;
extern M2C_UNK func_global_asm_80717404;

void func_global_asm_807289E8(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s32 unksp8B; /* m2c: undeclared stack slot */
    Struct80755690_unk4 *spE4;
    s16 spE2;
    s16 spE0;
    s16 spDE;
    f32 spD4;
    f32 spD0;
    u16 spC4;
    u8 spC3;
    s16 spBC;
    f32 spB4;
    f32 spB0;
    s8 spA3;
    s8 spA2;
    s8 spA1;
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    void (*sp8C)(Struct80717D84 *, s32);            /* compiler-managed */
    s32 sp88;                                       /* compiler-managed */
    f32 sp6C;
    f32 sp68;
    Struct80755690_unk4 *temp_t2_136;
    Struct80755690_unk4_unk14 *temp_v0_147;
    f32 temp_f0_761;
    f32 temp_f20_892;
    f32 temp_f22_910;
    f32 temp_f24_174;
    f32 temp_f24_678;
    f32 temp_f26_169;
    f32 temp_f26_535;
    f32 temp_f28_179;
    f32 temp_f28_540;
    f32 temp_f2_764;
    f32 var_f18_1154;
    f32 var_f18_1181;
    f32 var_f18_1208;
    f64 temp_f20_685;
    f64 var_f10_1000;
    f64 var_f8_1028;
    f64 var_f8_972;
    s16 temp_t0_154;
    s16 temp_t1_156;
    s16 temp_v1_153;
    s16 var_s0_1120;
    s16 var_s0_165;
    s16 var_s0_531;
    s16 var_s0_663;
    s16 var_s0_795;
    s16 var_s0_864;
    s16 var_s0_932;
    s32 temp_t3_240;
    s32 temp_t3_697;
    s32 temp_t4_187;
    s32 temp_t5_567;
    s32 temp_t6_726;
    s32 temp_t7_214;
    s32 var_t4_244;
    s32 var_t5_191;
    s32 var_t5_730;
    s32 var_t8_218;
    s32 var_t9_701;
    u32 temp_hi_1021;
    u32 temp_hi_1147;
    u32 temp_hi_1174;
    u32 temp_hi_1201;
    u32 temp_hi_965;
    u32 temp_hi_993;
    void *temp_v1_578;

    temp_t2_136 = D_global_asm_80755690->unk4;
    temp_v0_147 = &temp_t2_136->unk14[arg1];
    temp_v1_153 = temp_v0_147->unk0;
    temp_t0_154 = temp_v0_147->unk2;
    temp_t1_156 = temp_v0_147->unk4;
    switch (arg0) {                                 /* switch 1 */
    case 0:                                         /* switch 1 */
        var_s0_165 = 0;
        if (arg3 > 0) {
            temp_f26_169 = (f32) temp_v1_153;
            temp_f24_174 = (f32) temp_t0_154;
            sp8C = func_global_asm_80717D4C;
            temp_f28_179 = (f32) temp_t1_156;
            sp88 = arg2 & 0xFF;
            do {
                temp_t4_187 = rand() >> 0xF;
                var_t5_191 = temp_t4_187 & (s32) &D_7FFF;
                if ((temp_t4_187 < 0) && (var_t5_191 != 0)) {
                    var_t5_191 -= &D_7FFF + 1;
                }
                temp_t7_214 = rand() >> 0xF;
                var_t8_218 = temp_t7_214 & (s32) &D_7FFF;
                if ((temp_t7_214 < 0) && (var_t8_218 != 0)) {
                    var_t8_218 -= &D_7FFF + 1;
                }
                spD4 = (f32) (var_t8_218 % 20);
                temp_t3_240 = rand() >> 0xF;
                var_t4_244 = temp_t3_240 & (s32) &D_7FFF;
                if ((temp_t3_240 < 0) && (var_t4_244 != 0)) {
                    var_t4_244 -= &D_7FFF + 1;
                }
                spD0 = (f32) ((f64) (var_t4_244 % 40) - 20.0);
                changeActorColor(0xE6U, 0xE6U, 0xE6U, 0xC8U);
                func_global_asm_8071498C(sp8C);
                func_global_asm_80714950(-(var_s0_165 * 0x14));
                func_global_asm_807149B8(1U);
                func_global_asm_80714998(unksp8B);
                drawSpriteAtPosition(&D_global_asm_8071FFA0, 1.5f, temp_f26_169 + (f32) ((f64) (var_t5_191 % 40) - 20.0), temp_f24_174 + spD4, temp_f28_179 + spD0);
                var_s0_165 += 1;
            } while (var_s0_165 < arg3);
            return;
        }
    default:                                        /* switch 1 */
    default:                                        /* switch 2 */
        return;
    case 1:                                         /* switch 1 */
        func_global_asm_80685520(0.36f, 1U, (f32) temp_v1_153, (f32) (temp_t0_154 + 5), (f32) temp_t1_156);
        func_global_asm_8061F0B0(D_global_asm_807F5D10, 0x14U, 0xFU);
        return;
    case 2:                                         /* switch 1 */
        func_global_asm_8068B80C();
        return;
    case 3:                                         /* switch 1 */
        func_global_asm_806846B4((f32) temp_v1_153, (f32) temp_t0_154, (f32) temp_t1_156, (f32) ((f64) arg2 * 0.01), (f32) ((f64) arg3 * 0.01), NULL, 0U);
        return;
    case 4:                                         /* switch 1 */
        func_global_asm_8067DF44((f32) temp_v1_153, (f32) temp_t0_154, (f32) temp_t1_156, (f32) ((f64) arg2 * 0.01), 0U, 0U);
        return;
    case 5:                                         /* switch 1 */
        if (arg2 != 0x14) {
            spawnActor(ACTOR_BOSS_KROOL_OVERLAY, 0);
            gLastSpawnedActor->unk160 = (f64) arg3;
        }
        switch (arg2) {                             /* switch 2 */
        case 0:                                     /* switch 2 */
            gLastSpawnedActor->position.f[0] = 450.0f;
            gLastSpawnedActor->position.f[1] = 500.0f;
            gLastSpawnedActor->unk15F = 0x14;
            return;
        case 1:                                     /* switch 2 */
            gLastSpawnedActor->position.f[0] = 820.0f;
            gLastSpawnedActor->position.f[1] = 500.0f;
            gLastSpawnedActor->unk15F = 0x15;
            return;
        case 10:                                    /* switch 2 */
            playSound(0x3F3, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
            gLastSpawnedActor->unk15F = 0;
            gLastSpawnedActor->position.f[0] = 500.0f;
            gLastSpawnedActor->position.f[1] = 80.0f;
            return;
        case 11:                                    /* switch 2 */
            playSound(0x3F4, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
            gLastSpawnedActor->unk15F = 0x89;
            gLastSpawnedActor->position.f[0] = 600.0f;
            gLastSpawnedActor->position.f[1] = 80.0f;
            return;
        case 12:                                    /* switch 2 */
            playSound(0x3F4, 0x7FFF, 63.0f, 1.0f, 0U, 0U);
            gLastSpawnedActor->unk15F = 0x47;
            gLastSpawnedActor->position.f[0] = 600.0f;
            gLastSpawnedActor->position.f[1] = 80.0f;
            return;
        case 13:                                    /* switch 2 */
            gLastSpawnedActor->unk15F = 0x23;
            gLastSpawnedActor->position.f[0] = 600.0f;
            gLastSpawnedActor->position.f[1] = 80.0f;
            return;
        case 20:                                    /* switch 2 */
            spawnActor(ACTOR_UNKNOWN_146, 0x73);
            playActorAnimation(gLastSpawnedActor, 0x42A);
            return;
        case 30:                                    /* switch 2 */
        case 31:                                    /* switch 2 */
        case 32:                                    /* switch 2 */
        case 33:                                    /* switch 2 */
        case 34:                                    /* switch 2 */
        case 35:                                    /* switch 2 */
            gLastSpawnedActor->unk15F = (u8) arg2;
            gLastSpawnedActor->position.f[0] = 500.0f;
            gLastSpawnedActor->position.f[1] = 80.0f;
            return;
        }
        break;
    case 15:                                        /* switch 1 */
        spawnActor(ACTOR_UNKNOWN_146, 0x73);
        playActorAnimation(gLastSpawnedActor, 0x42A);
        return;
    case 6:                                         /* switch 1 */
        var_s0_531 = 0;
        if (arg3 > 0) {
            temp_f26_535 = (f32) temp_v1_153;
            temp_f28_540 = (f32) temp_t1_156;
            sp8C = arg2 * 0xA;
            sp88 = &func_global_asm_80717404;
            spE4 = temp_t2_136;
            do {
                M2C_FIELD(&spC8[0], void **, 0) = M2C_FIELD(D_global_asm_80755794, void **, 0);
                M2C_FIELD(&spC8[0], s32 *, 4) = (s32) M2C_FIELD(D_global_asm_80755794, s32 *, 4);
                spC4 = (u16) D_global_asm_8075579C;
                temp_t5_567 = (s32) (rand() >> 0xF) % 2;
                spC3 = (u8) temp_t5_567;
                temp_v1_578 = spE4->unk14 + sp8C;
                spBC = func_global_asm_80665DE0((f32) M2C_FIELD(temp_v1_578, s16 *, 0), (f32) M2C_FIELD(temp_v1_578, s16 *, 4), temp_f26_535, temp_f28_540);
                func_global_asm_807149B8(1U);
                func_global_asm_807149FC((s32) *(&spC4 + spC3));
                func_global_asm_8071498C(sp88);
                func_global_asm_80714950((spBC << 0x10) + 3);
                drawSpriteAtPosition((&spC8[0])[temp_t5_567], (f32) (((f64) ((s32) (rand() >> 0xF) % 1000) * 0.0005) + 0.2), temp_f26_535, (f32) (temp_t0_154 + 0xA), temp_f28_540);
                var_s0_531 += 1;
            } while (var_s0_531 < arg3);
            return;
        }
        break;
    case 12:                                        /* switch 1 */
        spE2 = temp_v1_153;
        spE0 = temp_t0_154;
        spDE = temp_t1_156;
        func_global_asm_807149A8(0x7D0);
        func_global_asm_80714998(1U);
        drawSpriteAtPosition(&D_global_asm_8071FC0C, (f32) ((f64) arg2 * 0.01), (f32) spE2, (f32) spE0, (f32) spDE);
        return;
    case 8:                                         /* switch 1 */
        var_s0_663 = 0;
        if (arg3 > 0) {
            temp_f24_678 = (f32) temp_t0_154;
            temp_f20_685 = (f64) (f32) ((f64) arg2 * 0.01);
            sp6C = (f32) (temp_f20_685 * 1.2);
            sp68 = (f32) (temp_f20_685 * 1.3);
            do {
                temp_t3_697 = rand() >> 0xF;
                var_t9_701 = temp_t3_697 & (s32) &D_7FFF;
                if ((temp_t3_697 < 0) && (var_t9_701 != 0)) {
                    var_t9_701 -= &D_7FFF + 1;
                }
                spB4 = (f32) (((f64) (var_t9_701 % 40) - 20.0) * temp_f20_685);
                temp_t6_726 = rand() >> 0xF;
                var_t5_730 = temp_t6_726 & (s32) &D_7FFF;
                if ((temp_t6_726 < 0) && (var_t5_730 != 0)) {
                    var_t5_730 -= &D_7FFF + 1;
                }
                spB0 = (f32) (((f64) (var_t5_730 % 40) - 20.0) * temp_f20_685);
                func_global_asm_807149A8(0x7D0);
                func_global_asm_807149B8(1U);
                temp_f0_761 = (f32) temp_v1_153 + spB4;
                temp_f2_764 = (f32) temp_t1_156 + spB0;
                sp8C = temp_f0_761;
                sp88 = temp_f2_764;
                drawSpriteAtPosition(&D_global_asm_8071FB54, sp68, temp_f0_761, temp_f24_678, temp_f2_764);
                changeActorColor(0xD2U, 0xD2U, 0xD2U, 0xC8U);
                func_global_asm_8068588C(NULL, 0, sp6C, sp8C, temp_f24_678, sp88, -0xB4);
                var_s0_663 += 1;
            } while (var_s0_663 < arg3);
            return;
        }
        break;
    case 9:                                         /* switch 1 */
        var_s0_795 = 0;
        if (arg2 > 0) {
            sp88 = (f32) ((f64) arg3 * 0.01);
            do {
                func_global_asm_80714998(2U);
                func_global_asm_8071498C(func_global_asm_8071720C);
                func_global_asm_807149B8(1U);
                func_global_asm_80714950(1);
                func_global_asm_8071496C((s16) (var_s0_795 * 3));
                drawSpriteAtPosition(D_global_asm_8074E880[(s32) ((s32) (rand() >> 0xF) % 1000) % 3], sp88, (f32) temp_v1_153, (f32) temp_t0_154, (f32) temp_t1_156);
                var_s0_795 += 1;
            } while (var_s0_795 < arg2);
            return;
        }
        break;
    case 10:                                        /* switch 1 */
        var_s0_864 = 0;
        if (arg2 > 0) {
            sp88 = (f32) ((f64) arg3 * 0.01);
            do {
                temp_f20_892 = (f32) ((s32) (rand() >> 0xF) % 300);
                temp_f22_910 = (f32) ((s32) (rand() >> 0xF) % 200);
                func_global_asm_8071495C();
                drawSpriteAtPosition(&D_global_asm_8071FB34, sp88, temp_f20_892, temp_f22_910, -10.0f);
                var_s0_864 += 1;
            } while (var_s0_864 < arg2);
            return;
        }
        break;
    case 11:                                        /* switch 1 */
        var_s0_932 = 0;
        if (arg2 > 0) {
            sp8C = func_global_asm_80717D4C;
            spE2 = temp_v1_153;
            spE0 = temp_t0_154;
            spDE = temp_t1_156;
            sp88 = (f32) ((f64) arg3 * 0.01);
            do {
                temp_hi_965 = (u32) (func_global_asm_806119A0() / 10000U) % 200U;
                var_f8_972 = (f64) temp_hi_965;
                if ((s32) temp_hi_965 < 0) {
                    var_f8_972 += 4294967296.0;
                }
                spA3 = (s8) (s32) ((var_f8_972 / 10.0) - 10.0);
                temp_hi_993 = (u32) (func_global_asm_806119A0() / 10000U) % 200U;
                var_f10_1000 = (f64) temp_hi_993;
                if ((s32) temp_hi_993 < 0) {
                    var_f10_1000 += 4294967296.0;
                }
                spA2 = (s8) (s32) ((var_f10_1000 / 10.0) - 7.0);
                temp_hi_1021 = (u32) (func_global_asm_806119A0() / 10000U) % 200U;
                var_f8_1028 = (f64) temp_hi_1021;
                if ((s32) temp_hi_1021 < 0) {
                    var_f8_1028 += 4294967296.0;
                }
                spA1 = (s8) (s32) ((var_f8_1028 / 10.0) - 10.0);
                func_global_asm_807149B8(1U);
                func_global_asm_807149FC(2);
                func_global_asm_80714950(0x64);
                func_global_asm_8071498C(sp8C);
                func_global_asm_8071496C((s16) (var_s0_932 / 7));
                drawSpriteAtPosition(&D_global_asm_8071FC58, sp88, (f32) (spE2 + spA3), (f32) (spE0 + spA2), (f32) (spDE + spA1));
                var_s0_932 += 1;
            } while (var_s0_932 < arg2);
            return;
        }
        break;
    case 13:                                        /* switch 1 */
        func_global_asm_80686390(NULL, (f32) ((f64) arg2 * 0.01), (f32) temp_v1_153, (f32) temp_t0_154, (f32) temp_t1_156);
        return;
    case 14:                                        /* switch 1 */
        var_s0_1120 = 0;
        if (arg2 > 0) {
            do {
                temp_hi_1147 = (u32) (func_global_asm_806119A0() / 10000U) % 200U;
                var_f18_1154 = (f32) temp_hi_1147;
                if ((s32) temp_hi_1147 < 0) {
                    var_f18_1154 += 4294967296.0f;
                }
                sp9C = (f32) (((f64) var_f18_1154 / 10.0) - 5.0);
                temp_hi_1174 = (u32) (func_global_asm_806119A0() / 10000U) % 200U;
                var_f18_1181 = (f32) temp_hi_1174;
                if ((s32) temp_hi_1174 < 0) {
                    var_f18_1181 += 4294967296.0f;
                }
                sp98 = (f32) (((f64) var_f18_1181 / 10.0) - 5.0);
                temp_hi_1201 = (u32) (func_global_asm_806119A0() / 10000U) % 200U;
                var_f18_1208 = (f32) temp_hi_1201;
                if ((s32) temp_hi_1201 < 0) {
                    var_f18_1208 += 4294967296.0f;
                }
                sp94 = (f32) (((f64) var_f18_1208 / 10.0) - 5.0);
                func_global_asm_807149B8(1U);
                func_global_asm_80714950(2);
                func_global_asm_807149FC(-1);
                func_global_asm_8071498C(func_global_asm_80718BF4);
                func_global_asm_80714A28(4U);
                drawSpriteAtPosition(&D_global_asm_8071FC40, 0.0f, (f32) temp_v1_153 + sp9C, (f32) temp_t0_154 + sp98, (f32) temp_t1_156 + sp94);
                var_s0_1120 += 1;
            } while (var_s0_1120 < arg2);
        }
        break;
    }
}
#endif

void func_global_asm_80729AA4(u8 spawn_trigger) {
    Actor *actor = getSpawnerTiedActor(spawn_trigger, 0);
    if (!actor) {
        actor = gPlayerPointer;
    }
    actor->unk6A |= 0x100;
}
