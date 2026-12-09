#include "common.h"

typedef struct CritterStruct5Sub8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s32 unkC;
    s32 unk10;
} CritterStruct5Sub8;

typedef struct CritterStruct5 {
    s16 x_position; // 0x00
    s16 y_position; // 0x02
    s16 z_position; // 0x04
    s16 unk6;
    CritterStruct5Sub8 unk8;
    u8 unk1C;
    u8 pad1D[0x20 - 0x1D];
    f32 unk20;
    u8 unk24;
    u8 unk25;
    u8 unk26[0x2C - 0x26];
} CritterStruct5;

struct Critter {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6[2];
    f32 x_pos; // 0x8
    f32 y_pos; // 0xC
    f32 z_pos; // 0x10
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    u8 unk2C[0x30-0x2C];
    f32 unk30;
    f32 unk34; // Used
    f32 unk38; // Used
    f32 unk3C; // Used
    u8 unk40; // Used
    u8 unk41;
    s16 unk42;
    s16 unk44;
    u8 unk46[0x48-0x46];
    f32 unk48;
    f32 unk4C;
    u8 unk50[0x54-0x50];
    CritterStruct5 *unk54;
    CritterStruct5 *unk58;
    u8 unk5C[0x1E0-0x5C];
    u8 unk1E0;
    u8 unk1E1;
    u8 unk1E2;
    u8 unk1E3;
    s16 unk1E4[2];
    void *unk1E8[2];
};

typedef struct CritterControllerSub4 {
    u8 unk0;
    u8 pad1[0xC - 0x1];
} CritterControllerSub4;

typedef struct CritterController {
    u8 critter_count;
    u8 unk1;
    u8 unk2; // Also a count?
    u8 unk3;
    CritterControllerSub4 *unk4;
    Critter *critter;
} CritterController;

typedef struct CritterStruct6 {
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
    s32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} CritterStruct6;

typedef struct {
    u8 pad0[0x2C];
} CritterStruct0;

typedef struct {
    u8 pad0[0x4];
    CritterStruct0 *unk4;
} CritterStruct1;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    f32 unkC;
    f32 unk10;
} CritterStruct7;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6[0x24 - 0x6];
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27;
    s16 unk28;
    s16 unk2A;
} Struct80026E0C;

typedef struct Struct800247F4Sub58 {
    u8 unk0[0x26];
    u8 unk26;
    u8 unk27;
    s16 unk28;
} Struct800247F4Sub58;

typedef struct Struct800247F4 {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    u8 unk40[0x48 - 0x40];
    f32 unk48;
    f32 unk4C;
    u8 unk50[0x58 - 0x50];
    Struct800247F4Sub58* unk58;
    u8 unk5C[0x60 - 0x5C];
    f32 unk60[2][4][4]; // At least 2 4x4 matrices
    f32 unkE0[2][4][4]; // At least 2 4x4 matrices
    f32 unk160[2][4][4]; // At least 2 4x4 matrices
    u8 unk1E0;
    u8 unk1E1;
    u8 unk1E2[0x1E8 - 0x1E2];
    s32 unk1E8;
    s32 unk1EC;
} Struct800247F4;

typedef struct Struct80025AD0 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3[0x8 - 0x3];
    Struct800247F4* unk8;
} Struct80025AD0;

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    u8 unk40[0x60 - 0x40];
    f32 unk60[2][4][4]; // At least 2 4x4 matrices
} Struct80025A3C;

typedef struct {
    CritterStruct5Sub8 unk0;
    s16 unk14;
    s16 unk16;
} Struct80029BAC;

// .data
static Vtx D_critter_800297F0[] = {
    {{{ -28 , 28 , -20 }, 0x0000, { 1024, 1024 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ -28 , 28 , 20 }, 0x0000, { 1024, 0 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , 0 , 20 }, 0x0000, { 0, 0 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , 0 , -20 }, 0x0000, { 0, 1024 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
};

static Vtx D_critter_80029830[] = {
    {{{ 0 , 0 , -20 }, 0x0000, { 0, 1024 }, { 0xA5, 0xA5, 0xA5, 0xFF }}},
    {{{ 0 , 0 , 20 }, 0x0000, { 0, 0 }, { 0xA5, 0xA5, 0x78, 0xFF }}},
    {{{ 28 , 28 , 20 }, 0x0000, { 1024, 0 }, { 0xA5, 0xA5, 0xA5, 0xFF }}},
    {{{ 28 , 28 , -20 }, 0x0000, { 1024, 1024 }, { 0xA5, 0xA5, 0xA5, 0xFF }}},
};

static Vtx D_critter_80029870[] = {
    {{{ 0 , 9 , 12 }, 0x0000, { 285, 493 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , -4 , 33 }, 0x0000, { -13, 305 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 13 , -6 , 12 }, 0x0000, { 286, 265 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ -13 , -6 , 12 }, 0x0000, { 286, 265 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , -21 , 13 }, 0x0000, { 268, 48 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , -13 , -40 }, 0x0000, { 1028, 160 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
};

static Vtx D_critter_800298D0[] = {
    {{{ 13 , -6 , 12 }, 0x0000, { 157, 105 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
};

static Vtx D_critter_800298E0[] = {
    {{{ 0 , -13 , -40 }, 0x0000, { 1024, 0 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 5 , 93 , -22 }, 0x0000, { 646, 1598 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 18 , 83 , 31 }, 0x0000, { -215, 1451 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ -18 , 83 , 31 }, 0x0000, { -215, 1451 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ -5 , 93 , -22 }, 0x0000, { 646, 1598 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ -13 , -6 , 12 }, 0x0000, { 157, 105 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
};

static Vtx D_critter_80029940[] = {
    {{{ 0 , -4 , 0 }, 0x0000, { 975, 436 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , -24 , -31 }, 0x0000, { 1512, 94 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , 26 , -31 }, 0x0000, { 1512, 944 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , 5 , 0 }, 0x0000, { 975, 589 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
};

static Vtx D_critter_80029980[] = {
    {{{ -9 , 1 , 10 }, 0x0000, { 335, 512 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , -26 , -14 }, 0x0000, { 756, 49 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , -21 , 10 }, 0x0000, { 332, 138 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , 28 , -14 }, 0x0000, { 756, 975 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , 5 , -27 }, 0x0000, { 975, 589 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 9 , 1 , 10 }, 0x0000, { 335, 512 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , -4 , -27 }, 0x0000, { 975, 436 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , 23 , 10 }, 0x0000, { 332, 886 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , 1 , 29 }, 0x0000, { 14, 512 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
};

static Vtx D_critter_80029A10[] = {
    {{{ -19 , 13 , 6 }, 0x0000, { 418, 222 }, { 0xFF, 0xFF, 0xFF, 0xFF }}},
    {{{ 0 , 23 , -26 }, 0x0000, { 938, 376 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ -18 , 0 , -17 }, 0x0000, { 797, 16 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , 29 , -11 }, 0x0000, { 691, 477 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ -23 , 0 , 0 }, 0x0000, { 505, 16 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , 0 , 31 }, 0x0000, { -3, 16 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , 26 , 11 }, 0x0000, { 331, 428 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 0 , 0 , -31 }, 0x0000, { 1024, 16 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 18 , 0 , -17 }, 0x0000, { 797, 16 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
    {{{ 19 , 13 , 6 }, 0x0000, { 418, 222 }, { 0xFF, 0xFF, 0xFF, 0xFF }}},
    {{{ 23 , 0 , 0 }, 0x0000, { 505, 16 }, { 0xFE, 0xFE, 0xFE, 0xFF }}},
};

static Gfx D_critter_80029AC0[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineMode(G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH),
    gsDPSetTextureLOD(G_TL_TILE),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureLUT(G_TT_NONE),
    gsSPEndDisplayList(),
};

static Gfx D_critter_80029B18[] = {
    gsSPDisplayList(D_critter_80029AC0),
    gsSPClearGeometryMode(G_CULL_BOTH),
    gsSPEndDisplayList(),
};

static Gfx D_critter_80029B30[] = {
    gsSPDisplayList(D_critter_80029AC0),
    gsSPEndDisplayList(),
};

static Gfx D_critter_80029B40[] = {
    gsSP2Triangles(0, 1, 2, 0, 3, 1, 0, 0),
    gsSP2Triangles(4, 1, 3, 0, 4, 2, 1, 0),
    gsSP2Triangles(0, 2, 5, 0, 3, 0, 5, 0),
    gsSP2Triangles(4, 3, 5, 0, 2, 4, 5, 0),
    gsDPPipeSync(),
    gsSPClearGeometryMode(G_CULL_BOTH),
    gsSPEndDisplayList(),
};

static Gfx D_critter_80029B78[] = {
    gsSPDisplayList(D_critter_80029AC0),
    gsSPEndDisplayList(),
};


static Gfx D_critter_80029B88[] = {
    gsSPDisplayList(D_critter_80029AC0),
    gsSPSetGeometryMode(G_CULL_BACK),
    gsSPEndDisplayList(),
};

static CritterController *D_critter_80029BA0 = NULL;

static CritterStruct5 *D_critter_80029BA4 = NULL;

static s32 D_critter_80029BA8 = 0;

// TODO: Proper struct definition for this
static Struct80029BAC D_critter_80029BAC[8][5] = {
    // 0
    {
        
        { {0x000F, 0x00E1, 0x000E, 0x0028, 0x0000, 0x0000, 0x00000037, 0x00000BD1}, 0x14, 0, },
        { {0x0014, 0x0190, 0x0018, 0x0028, 0x0000, 0x0000, 0x0000003C, 0x00000E10}, 0, 0, },
        { {0x000F, 0x00E1, 0x0010, 0x001E, 0x0000, 0x0000, 0x0000002D, 0x000007E9}, 0xC, 0, },
        { {0x000E, 0x00C4, 0x000C, 0x0014, 0x0000, 0x0000, 0x00000022, 0x00000484}, 0x8, 0, },
        { {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00000000, 0x00000000}, 0, 0, },
    },
    // 1
    {
        { {0x000F, 0x00E1, 0x000C, 0x0028, 0x0000, 0x0000, 0x00000037, 0x00000BD1}, 0x000E, 0x0000, },
        { {0x0014, 0x0190, 0x0018, 0x0028, 0x0000, 0x0000, 0x0000003C, 0x00000E10}, 0x0000, 0x0000, },
        { {0x000F, 0x00E1, 0x000E, 0x001E, 0x0000, 0x0000, 0x0000002D, 0x000007E9}, 0x000A, 0x0000, },
        { {0x000E, 0x00C4, 0x000C, 0x0014, 0x0000, 0x0000, 0x00000022, 0x00000484}, 0x0008, 0x0000, },
        { {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00000000, 0x00000000}, 0x0000, 0x0000, },
    },
    // 2
    {
        { {0x0012, 0x0144, 0x0010, 0x0028, 0x0000, 0x0000, 0x0000003A, 0x00000D24}, 0x0014, 0x0000, },
        { {0x0014, 0x0190, 0x0018, 0x0028, 0x0000, 0x0000, 0x0000003C, 0x00000E10}, 0x0000, 0x0000, },
        { {0x0012, 0x0144, 0x0012, 0x001E, 0x0000, 0x0000, 0x00000030, 0x00000900}, 0x000C, 0x0000, },
        { {0x000E, 0x00C4, 0x000C, 0x0014, 0x0000, 0x0000, 0x00000022, 0x00000484}, 0x0008, 0x0000, },
        { {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00000000, 0x00000000}, 0x0000, 0x0000, },
    },
    // 3
    {
        { {0x000F, 0x00E1, 0x0010, 0x0028, 0x0000, 0x0000, 0x00000037, 0x00000BD1}, 0x0014, 0x0000, },
        { {0x0014, 0x0190, 0x0018, 0x0028, 0x0000, 0x0000, 0x0000003C, 0x00000E10}, 0x0000, 0x0000, },
        { {0x000F, 0x00E1, 0x0012, 0x001E, 0x0000, 0x0000, 0x0000002D, 0x000007E9}, 0x000C, 0x0000, },
        { {0x000E, 0x00C4, 0x000C, 0x0014, 0x0000, 0x0000, 0x00000022, 0x00000484}, 0x0008, 0x0000, },
        { {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00000000, 0x00000000}, 0x0000, 0x0000, },   
    },
    // 4
    {
        { {0x0015, 0x01B9, 0x0018, 0x0028, 0x0000, 0x0000, 0x0000003D, 0x00000E89}, 0x0018, 0x0000, },
        { {0x0014, 0x0190, 0x0018, 0x0028, 0x0000, 0x0000, 0x0000003C, 0x00000E10}, 0x0000, 0x0000, },
        { {0x0015, 0x01B9, 0x001C, 0x001E, 0x0000, 0x0000, 0x00000033, 0x00000A29}, 0x0012, 0x0000, },
        { {0x000E, 0x00C4, 0x000C, 0x0014, 0x0000, 0x0000, 0x00000022, 0x00000484}, 0x0008, 0x0000, },
        { {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00000000, 0x00000000}, 0x0000, 0x0000, },   
    },
    // 5
    {
        { {0x0015, 0x01B9, 0x0018, 0x0028, 0x0000, 0x0000, 0x0000003D, 0x00000E89}, 0x0018, 0x0000, },
        { {0x0014, 0x0190, 0x0018, 0x0028, 0x0000, 0x0000, 0x0000003C, 0x00000E10}, 0x0000, 0x0000, },
        { {0x0015, 0x01B9, 0x001C, 0x001E, 0x0000, 0x0000, 0x00000033, 0x00000A29}, 0x0012, 0x0000, },
        { {0x000E, 0x00C4, 0x000C, 0x0014, 0x0000, 0x0000, 0x00000022, 0x00000484}, 0x0008, 0x0000, },
        { {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00000000, 0x00000000}, 0x0000, 0x0000, },   
    },
    // 6
    {
        { {0x001E, 0x0384, 0x001C, 0x0028, 0x0000, 0x0000, 0x00000046, 0x00001324}, 0x001E, 0x0000, },
        { {0x0014, 0x0190, 0x0018, 0x0028, 0x0000, 0x0000, 0x0000003C, 0x00000E10}, 0x0000, 0x0000, },
        { {0x001E, 0x0384, 0x0020, 0x001E, 0x0000, 0x0000, 0x0000003C, 0x00000E10}, 0x0016, 0x0000, },
        { {0x000E, 0x00C4, 0x000C, 0x0014, 0x0000, 0x0000, 0x00000022, 0x00000484}, 0x0008, 0x0000, },
        { {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00000000, 0x00000000}, 0x0000, 0x0000, },   
    },
    // 7
    {
        { {0x000F, 0x00E1, 0x000C, 0x0028, 0x0000, 0x0000, 0x00000037, 0x00000BD1}, 0x000E, 0x0000, },
        { {0x0014, 0x0190, 0x0018, 0x0014, 0x0000, 0x0000, 0x00000028, 0x00000640}, 0xFFF6, 0x0000, },
        { {0x000F, 0x00E1, 0x000E, 0x001E, 0x0000, 0x0000, 0x0000002D, 0x000007E9}, 0x000A, 0x0000, },
        { {0x000E, 0x00C4, 0x000C, 0x0014, 0x0000, 0x0000, 0x00000022, 0x00000484}, 0x0008, 0x0000, },
        { {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x00000000, 0x00000000}, 0x0000, 0x0000, },
    },
};

typedef struct {
    s16 temp[3];
} D_80029F6C;

static D_80029F6C D_critter_80029F6C = {{0x0077, 0x0078, 0x0079}};

typedef struct {
    s16 temp[4];
} D_80029F74;

static D_80029F74 D_critter_80029F74 = {{0x007C, 0x007D, 0x007E, 0x007F}};

static f32 D_critter_80029F7C = 2.0f;

extern u8 D_global_asm_80770DC9;
extern s32 D_global_asm_807F6C28;

void func_critter_80024578(Critter *);
Gfx *func_critter_800247F4(Gfx *, Struct800247F4 *);
Gfx *func_critter_80024C88(Gfx *, Struct800247F4 *);
Gfx *func_critter_8002516C(Gfx *, Struct800247F4 *);
Gfx *func_critter_800255C4(Gfx *, Struct800247F4 *);
void func_critter_80025A3C(Struct800247F4 *);
Gfx *func_critter_80025AD0(Gfx *, Struct80025AD0 *);
void func_critter_80025DB8(CritterStruct6*, CritterStruct6*, u8, s16, u8);
void func_critter_800262C0(Critter*, CritterController*);
void func_critter_8002646C(Critter*, Critter*);
void func_critter_80026E0C(CritterController*);

void func_global_asm_8060956C(f32, f32, f32, s32, u8, f32, u8, u8);

void func_critter_80024000(Critter *arg0, u8 *arg1, f32 arg2) {
    switch (*arg1) {
        case 0:
        case 1:
            arg0->unk34 = arg2 * 3.0;
            break;
        case 2:
            arg0->unk34 = arg2 * 0.5;
            break;
        case 3:
            arg0->unk34 = arg2 * 1.1;
            break;
        case 4:
            arg0->unk34 = 2.0 * arg2;
            break;
    }
}

void func_critter_8002409C(CritterController *arg0) {
    Critter *phi_v0;
    s32 phi_v1;

    phi_v0 = arg0->critter;
    for (phi_v1 = 0; phi_v1 < arg0->unk2; phi_v1++) {
        phi_v0->unk24 = 7.0f;
        phi_v0->unk1E4[0] = 0x82;
        phi_v0->unk1E1 |= 2;
        phi_v0++;
    }
}

void func_critter_800240EC(CritterController *arg0) {
    Critter *critter;
    s16 phi_v1;
    s16 phi_a1;
    s32 i;

    critter = arg0->critter;
    phi_v1 = 0x7A;
    phi_a1 = 0x7B;
    if (arg0->critter_count == 1) {
        phi_v1 = 0x80;
        phi_a1 = 0x81;
    }
    for (i = 0; i < arg0->unk2; i++) {
        critter->unk24 = 5.0f;
        critter->unk1E4[0] = phi_v1;
        critter->unk1E4[1] = phi_a1;
        critter++;
    }
}

void func_critter_80024154(CritterController *arg0) {
    s32 i;
    s32 pad; // TODO: what?
    u8 var_v1;
    D_80029F6C sp10;
    Critter *critter;

    critter = arg0->critter;
    sp10 = D_critter_80029F6C;
    var_v1 = 0;
    for (i = 0; i < arg0->unk2; i++) {
        if ((var_v1 == 0 && ((arg0->unk2 * 0.4) < i))
             || (var_v1 == 1 && (arg0->unk2 * 0.7) < i)) {
            var_v1++;
        }
        critter->unk24 = 10.0f;
        critter->unk1E4[0] = sp10.temp[var_v1];
        critter->unk1E8[0] = 0;
        critter++;
    }
}

void func_critter_8002427C(CritterController *arg0) {
    Critter *critter;
    s32 i;
    D_80029F74 sp68;
    u8 var_s2;

    critter = arg0->critter;
    sp68 = D_critter_80029F74;
    var_s2 = 0;
    for (i = 0; i < arg0->unk2; i++) {
        if ((var_s2 == 0 && ((arg0->unk2 * 0.3) < i))
            ||(var_s2 == 1 && ((arg0->unk2 * 0.5) < i))
            ||(var_s2 == 2 && ((arg0->unk2 * 0.7) < i))) {
            var_s2++;
        }
        critter->unk24 = 20.0f;
        critter->unk1E4[0] = sp68.temp[var_s2];
        critter->unk1E8[0] = 0;
        critter->unk1E1 |= 4;
        func_critter_80024000(critter, arg0, critter->unk38 * 0.5);
        critter++;
    }
}

void func_critter_8002448C(Critter *arg0) {
    s32 i;
    u16 temp;

    for (i = 0; i < 2; i++) {
        temp = arg0->unk1E4[i];
        if (temp && arg0->unk1E8[i] == 0) {
            arg0->unk1E8[i] = getPointerTableFile(TABLE_14_TEXTURES_HUD, temp, 0, 0);
        }
    }
}

void func_critter_80024518(Critter *arg0) {
    s32 i;
    s32 temp;

    for (i = 0; i < 2; i++) {
        temp = arg0->unk1E8[i];
        if (temp != 0) {
            func_global_asm_8066B434(temp, 0x179, 0x5A);
            arg0->unk1E8[i] = 0;
        }
    }
}

void func_critter_80024578(Critter *arg0) {
    if (arg0->unk1E1 & 1) {
        func_critter_8002448C(arg0);
    } else {
        func_critter_80024518(arg0);
    }
}

// Listed as "Bat Critter Behavior" in Ghidra
void func_critter_800245B8(Critter *arg0) {
    f32 temp_f2;
    u32 rng_val;
    f32 sp3C;
    
    if ((arg0->unk1E0 != 0) && (arg0->unk1E1 & 1)) {
        rng_val = func_global_asm_806119A0();
        sp3C = arg0->unk28 * 0.333333333333333315;
        if ((s16)(rng_val % 255U) < 6) {
            playSoundAtPosition(arg0->x_pos, arg0->y_pos, arg0->z_pos, ((func_global_asm_806119A0() & 3) + 0x1A9), 0xFF, 0x7F, 0x1E, 0x5A, 0.7f, 0);
        }
        arg0->unk42 = arg0->unk42 + (1200.0f * sp3C);
        arg0->unk42 &= 0xFFF;
        if (arg0->unk44 >= 0x801) {
            if (arg0->unk42 < 0x800) {
                func_global_asm_8060956C(arg0->x_pos, arg0->y_pos, arg0->z_pos, 0x5E, (D_global_asm_80770DC9 * 0x64) + 0x73, 2.0f, 0x1E, 0x4B);
            }
        } else {
            if (arg0->unk42 >= 0x801) {
                func_global_asm_8060956C(arg0->x_pos, arg0->y_pos, arg0->z_pos, 0x5F, (D_global_asm_80770DC9 * 0x64) + 0x73, 2.0f, 0x1E, 0x4B);
            }
        }
        temp_f2 = 1.0f - func_global_asm_80612790(arg0->unk42);
        arg0->unk48 = 60.0f * temp_f2;
        arg0->unk14 = (arg0->unk28 * temp_f2) * 0.5;
    }
    func_critter_80024578(arg0);
}

Gfx *func_critter_800247F4(Gfx *dl, Struct800247F4 *arg1) {
    f32 sp90[4][4];
    f32 sp8C;

    sp8C = arg1->unk48;
    gSPSetGeometryMode(dl++, G_CULL_BACK);
    gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, arg1->unk1E8);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, 5, G_TX_NOLOD);\
    gDPLoadSync(dl++);\
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 511, 256);\
    gDPPipeSync(dl++);\
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, 5, G_TX_NOLOD);\
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x007C, 0x003C);
    func_critter_80025A3C(arg1);
    gSPMatrix(dl++, arg1->unk60[D_global_asm_807444FC], G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPVertex(dl++, &D_critter_80029870, 6, 0);
    gSPDisplayList(dl++, &D_critter_80029B40);
    gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, arg1->unk1EC);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, 5, G_TX_NOLOD);\
    gDPLoadSync(dl++);\
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1535, 256);\
    gDPPipeSync(dl++);\
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, 5, G_TX_NOLOD);\
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x007C, 0x00BC);
    func_global_asm_80612CA0(sp90, -sp8C);
    guMtxF2L(sp90, arg1->unkE0[D_global_asm_807444FC]);
    gSPMatrix(dl++, arg1->unkE0[D_global_asm_807444FC], G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    gSPVertex(dl++, &D_critter_800298D0, 4, 6);
    gSP2Triangles(dl++, 6, 7, 8, 0, 6, 8, 9, 0);
    gSPPopMatrix(dl++, G_MTX_MODELVIEW);
    func_global_asm_80612CA0(sp90, sp8C);
    guMtxF2L(sp90, arg1->unk160[D_global_asm_807444FC]);
    gSPMatrix(dl++, arg1->unk160[D_global_asm_807444FC], G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    gSPVertex(dl++, &D_critter_800298E0, 6, 7);
    gSP2Triangles(dl++, 10, 11, 7, 0, 10, 7, 12, 0);
    D_critter_80029BA8 = 0;
    gDPPipeSync(dl++);
    return dl;
}

void func_critter_80024B78(Critter *arg0) {
    f32 temp_f0;
    f32 temp_f2;

    if (arg0->unk1E1 & 1) {
        temp_f2 = (arg0->unk28 * 0.909090909090909061);
        arg0->unk42 = (arg0->unk42 + (90.0 * (0.5 + (10.0f * temp_f2))));
        arg0->unk42 &= 0xFFF;
        temp_f0 = func_global_asm_80612794(arg0->unk42);
        arg0->unk48 = ((((-15.0f * temp_f2) + 45.0f) * temp_f0) + (temp_f2 * 30.0f));
        arg0->unk14 = ((arg0->unk28 * temp_f0) * 0.4);
    }
    func_critter_80024578(arg0);
}

Gfx *func_critter_80024C88(Gfx *dl, Struct800247F4 *arg1) {
    f32 sp70[4][4];
    f32 sp6C;

    sp6C = arg1->unk48;
    if (D_critter_80029BA8 != arg1->unk1E8) {
        D_critter_80029BA8 = arg1->unk1E8;
        gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_critter_80029BA8);
        gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, 5, G_TX_NOLOD);\
        gDPLoadSync(dl++);\
        gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1023, 256);\
        gDPPipeSync(dl++);\
        gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, 5, G_TX_NOLOD);
        gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x007C, 0x007C);
    }
    func_critter_80025A3C(arg1);
    gSPMatrix(dl++, arg1->unk60[D_global_asm_807444FC], G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    func_global_asm_80612CA0(sp70, sp6C);
    guMtxF2L(sp70, arg1->unkE0[D_global_asm_807444FC]);
    gSPMatrix(dl++, arg1->unkE0[D_global_asm_807444FC], G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    gSPVertex(dl++, &D_critter_800297F0, 4, 0);
    gSP2Triangles(dl++, 0, 1, 2, 0, 0, 2, 3, 0);
    gSPPopMatrix(dl++, G_MTX_MODELVIEW);
    func_global_asm_80612CA0(sp70, -sp6C);
    guMtxF2L(sp70, arg1->unk160[D_global_asm_807444FC]);
    gSPMatrix(dl++, arg1->unk160[D_global_asm_807444FC], G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    gSPVertex(dl++, &D_critter_80029830, 4, 0);
    gSP2Triangles(dl++, 0, 1, 2, 0, 0, 2, 3, 0);
    gSPPopMatrix(dl++, G_MTX_MODELVIEW);
    gDPPipeSync(dl++);
    return dl;
}

void func_critter_80024F28(Critter *arg0) {
    s16 temp_v1;
    f32 temp_f2;
    f32 sp44;
    f32 sp40;
    s16 sp3E;
    s32 temp;

    if (arg0->unk1E1 & 1) {
        temp_v1 = func_global_asm_806119A0() % 400U;
        sp40 = MAX(0.0f, arg0->unk30);
        sp3E = func_global_asm_806CC10C(arg0->unk0, arg0->unk4);
        if (temp_v1 <= 0) {
            func_global_asm_807149B8(1U);
            func_global_asm_80714950(1);
            func_global_asm_807149FC(-1);
            func_global_asm_8071498C(func_global_asm_80718BF4);
            drawSpriteAtPosition(&D_global_asm_8071FC40, 0.0f, arg0->x_pos, arg0->y_pos, arg0->z_pos);
        }
        temp = ABS(sp3E);
        if (!(temp < 0x5B)) {
            playSoundAtPosition(arg0->x_pos, arg0->y_pos, arg0->z_pos, 0x16F, 0x46, 0xDC, 0x1E, 0x5A, 0.7f, 0);
        }
        arg0->unk42 = (arg0->unk42 + (200.0 * (1.5 + (150.0f * arg0->unk30))));
        arg0->unk42 &= 0xFFF;
        temp_f2 = func_global_asm_80612794(arg0->unk42) * (10.0f + (200.0f * sp40));
        temp_f2 += (temp_f2 * (sp3E * 0.00024414062f));
        sp44 = temp_f2;
        arg0->unk4C = (func_global_asm_80612794(arg0->unk42 + 0xC8) * 2);
        arg0->unk48 = (sp44 + (sp3E * 0.2));
    }
    func_critter_80024578(arg0);
}

Gfx *func_critter_8002516C(Gfx *dl, Struct800247F4 *arg1) {
    f32 spD0[4][4];
    f32 sp90[4][4];

    if (D_critter_80029BA8 != arg1->unk1E8) {
        D_critter_80029BA8 = arg1->unk1E8;
        gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_critter_80029BA8);
        gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, 6, G_TX_NOLOD);\
        gDPLoadSync(dl++);\
        gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1535, 171);\
        gDPPipeSync(dl++);\
        gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 12, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, 6, G_TX_NOLOD);
        gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x00BC, 0x007C);
    }
    func_critter_80025A3C(arg1);
    gSPMatrix(dl++, arg1->unk60[D_global_asm_807444FC], G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    func_global_asm_80612C30(spD0, arg1->unk4C);
    guMtxF2L(spD0, arg1->unk160[D_global_asm_807444FC]);
    gSPMatrix(dl++, arg1->unk160[D_global_asm_807444FC], G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    gSPClearGeometryMode(dl++, G_CULL_BOTH);
    guTranslateF(sp90, 0.0f, 0.0f, -27.0f);
    func_global_asm_80612C30(spD0, arg1->unk48);
    guMtxCatF(spD0, sp90, spD0);
    guMtxF2L(spD0, arg1->unkE0[D_global_asm_807444FC]);
    gSPMatrix(dl++, arg1->unkE0[D_global_asm_807444FC], G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    gSPVertex(dl++, &D_critter_80029940, 4, 0);
    gSP2Triangles(dl++, 0, 1, 2, 0, 2, 3, 0, 0);
    gSPPopMatrix(dl++, G_MTX_MODELVIEW);
    gSPSetGeometryMode(dl++, G_CULL_BACK);
    gSPVertex(dl++, &D_critter_80029980, 9, 0);
    gSP2Triangles(dl++, 0, 1, 2, 0, 0, 3, 4, 0);
    gSP2Triangles(dl++, 5, 1, 6, 0, 4, 3, 5, 0);
    gSP2Triangles(dl++, 0, 4, 6, 0, 0, 6, 1, 0);
    gSP2Triangles(dl++, 4, 5, 6, 0, 5, 2, 1, 0);
    gSP2Triangles(dl++, 0, 7, 3, 0, 3, 7, 5, 0);
    gSP2Triangles(dl++, 2, 5, 8, 0, 2, 8, 0, 0);
    gSP2Triangles(dl++, 0, 8, 7, 0, 7, 8, 5, 0);
    gDPPipeSync(dl++);
    return dl;
}

void func_critter_80025500(Critter *arg0) {
    if ((arg0->unk1E0 != 0) && (arg0->unk1E1 & 1) && ((s16) (func_global_asm_806119A0() % 255U) < 6)) {
        playSoundAtPosition(arg0->x_pos, arg0->y_pos, arg0->z_pos, ((func_global_asm_806119A0() & 3) + 0x1A9), 0xFF, 0x5A, 0x1E, 0x5A, 0.7f, 0);
    }
    func_critter_80024578(arg0);
}

Gfx *func_critter_800255C4(Gfx *dl, Struct800247F4 *arg1) {
    if (D_critter_80029BA8 != arg1->unk1E8) {
        D_critter_80029BA8 = arg1->unk1E8;

        gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_critter_80029BA8);
        gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, 5, G_TX_NOLOD);\
        gDPLoadSync(dl++);\
        gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 511, 256);\
        gDPPipeSync(dl++);\
        gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, 4, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, 5, G_TX_NOLOD);
        gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x007C, 0x003C);
    }
    func_critter_80025A3C(arg1);
    gSPMatrix(dl++, &arg1->unk60[D_global_asm_807444FC], G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPVertex(dl++, &D_critter_80029A10, 11, 0);
    gSP2Triangles(dl++, 0, 1, 2, 0, 0, 3, 1, 0);
    gSP2Triangles(dl++, 0, 2, 4, 0, 0, 5, 6, 0);
    gSP2Triangles(dl++, 0, 4, 5, 0, 0, 6, 3, 0);
    gSP2Triangles(dl++, 7, 2, 1, 0, 1, 8, 7, 0);
    gSP2Triangles(dl++, 3, 6, 9, 0, 5, 10, 9, 0);
    gSP2Triangles(dl++, 6, 5, 9, 0, 10, 8, 9, 0);
    gSP2Triangles(dl++, 1, 3, 9, 0, 8, 1, 9, 0);
    gDPPipeSync(dl++);
    return dl;
}

Gfx *func_critter_800257D4(Gfx *dl) {
    gSPDisplayList(dl++, &D_1000118);
    gDPPipeSync(dl++);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | 
                                    G_FOG | G_LIGHTING | G_TEXTURE_GEN | 
                                    G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | 
                                    G_CLIPPING | 0x0040F9FA);
    gSPMatrix(dl++, 
                (&character_change_array[cc_player_index].unk88[D_global_asm_807444FC]), 
                G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(dl++, &D_2000200, G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    return dl;
}

void func_critter_800258B0(f32 arg0[4][4], s16 arg1, s16 arg2, s16 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    s32 temp;
    f32 sp40;
    f32 sp3C;
    s32 temp2;
    f32 sp34;
    f32 temp_f0;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f20;
    f32 temp_f22;

    temp_f20 = func_global_asm_80612794(arg1);
    temp_f22 = func_global_asm_80612790(arg1);
    sp40 = func_global_asm_80612794(arg2);
    sp34 = func_global_asm_80612790(arg2);
    sp3C = func_global_asm_80612794(arg3);
    temp_f0 = func_global_asm_80612790(arg3);
    arg0[0][0] = sp34 * temp_f0 * arg4;
    arg0[0][1] = sp34 * sp3C * arg4;
    arg0[0][2] = -sp40 * arg4;
    arg0[0][3] = 0.0f;
    temp_f14 = temp_f20 * sp40;
    arg0[1][0] = ((temp_f14 * temp_f0) - (temp_f22 * sp3C)) * arg4;
    arg0[1][1] = ((temp_f14 * sp3C) + (temp_f22 * temp_f0)) * arg4;
    arg0[1][2] = temp_f20 * sp34 * arg4;
    arg0[1][3] = 0.0f;
    temp_f14_2 = temp_f22 * sp40;
    arg0[2][0] = ((temp_f14_2 * temp_f0) + (temp_f20 * sp3C)) * arg4;
    arg0[2][1] = ((temp_f14_2 * sp3C) - (temp_f20 * temp_f0)) * arg4;
    arg0[2][2] = temp_f22 * sp34 * arg4;
    arg0[2][3] = 0.0f;
    arg0[3][0] = arg5;
    arg0[3][1] = arg6;
    arg0[3][2] = arg7;
    arg0[3][3] = 1.0f;
}

void func_critter_80025A3C(Struct800247F4 *arg0) {
    f32 sp30[4][4];

    func_critter_800258B0(sp30, -arg0->unk2, arg0->unk0, 0, arg0->unk38 * 0.07f, arg0->unk8, arg0->unkC + arg0->unk14, arg0->unk10);
    guMtxF2L(sp30, arg0->unk60[D_global_asm_807444FC]);
}

Gfx *func_critter_80025AD0(Gfx *dl, Struct80025AD0 *arg1) {
    s32 i;
    Struct800247F4* var_s0;
    s32 pad;
    u8 red;
    u8 green;
    u8 blue;
    Gfx *(*sp6C)(Gfx *, Struct800247F4 *);

    var_s0 = arg1->unk8;
    switch (arg1->unk0) {
        case 0:
        case 1:
            gSPDisplayList(dl++, &D_critter_80029B30);
            sp6C = func_critter_800247F4;
            break;
        case 3:
            gSPDisplayList(dl++, &D_critter_80029B18);
            sp6C = func_critter_80024C88;
            break;
        case 2:
            gSPDisplayList(dl++, &D_critter_80029B78);
            sp6C = func_critter_8002516C;
            break;
        case 4:
            gSPDisplayList(dl++, &D_critter_80029B88);
            sp6C = func_critter_800255C4;
            break;
    }
    i = 0;
    for (i = 0; i < arg1->unk2; i++) {
        if (D_global_asm_807F6C28 != 0) {
            func_global_asm_8065C334(var_s0->unk8, var_s0->unkC, var_s0->unk10, 0, &red, &green, &blue, (s32) var_s0->unk58->unk28);
        } else {
            red = 0xFF;
            green = 0xFF;
            blue = 0xFF;
        }
        gDPPipeSync(dl++);
        gDPSetPrimColor(dl++, 0, 0, red, green, blue, var_s0->unk58->unk26);
        if (var_s0->unk1E1 & 1) {
            dl = sp6C(dl, var_s0);
        }
        var_s0++;
    }
    gDPPipeSync(dl++);
    return dl;
}

Gfx *func_critter_80025D1C(Gfx *dl, CritterController *arg1) {
    s32 i;
    s32 var_s1;

    if (arg1 == NULL) {
        return dl;
    }
    D_critter_80029BA8 = 0;
    var_s1 = arg1->unk4;
    if (var_s1 != 0) {
        dl = func_critter_800257D4(dl);
    }
    for (i = 0; i < arg1->critter_count; i++) {
        dl = func_critter_80025AD0(dl, var_s1);
        var_s1 += sizeof(CritterController);
    }
    return dl;
}

void func_critter_80025DB8(CritterStruct6 *arg0, CritterStruct6 *arg1, u8 arg2, s16 arg3, u8 arg4) {
    f32 sp2C;
    s32 temp;
    f32 var_f0;
    f32 *var_v0;
    f32 *var_v1;
    f32 *var_a2;
    f32 temp_f2;

    var_f0 = arg0->unkC;
    if (!(arg2)) {
        sp2C = arg0->unk14;
        var_f0 += arg0->unk10;
    } else {
        sp2C = ((u32)func_global_asm_806119A0() & 0xFFF) * 0.00024414062f * arg0->unk8;
    }
    temp_f2 = (((u32)func_global_asm_806119A0() & 0xFFF) * 0.00024414062f * var_f0) - (0.5 * var_f0);
    if (arg4 != 0) {
        var_v0 = &arg1->unk18;
        var_v1 = &arg1->unk1C;
        var_a2 = &arg1->unk20;
    } else {
        var_v0 = &arg1->unk8;
        var_v1 = &arg1->unkC;
        var_a2 = &arg1->unk10;
    }
    *var_v1 = temp_f2;
    *var_v0 = func_global_asm_80612794(arg3) * sp2C;
    *var_a2 = func_global_asm_80612790(arg3) * sp2C;
}

void func_critter_80025F3C(CritterStruct6 *arg0, CritterStruct6 *arg1, s32 arg2, u8 arg3) {
    func_critter_80025DB8(arg0, arg1, arg2, func_global_asm_806119A0() & 0xFFF, arg3);
}

void func_critter_80025F8C(CritterStruct7 *arg0, CritterStruct7 *arg1, s32 arg2) {
    func_critter_80025F3C(arg0, arg1, arg2 & 0xFF, 0);
    arg1->unk8 += arg0->unk0;
    arg1->unkC += arg0->unk2;
    arg1->unk10 += arg0->unk4;
}

// regalloc, close
#if !defined(NONMATCHING) || defined(NMOFF_func_critter_8002601C)
#pragma GLOBAL_ASM("asm/nonmatchings/critter/code_0/func_critter_8002601C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_critter_8002601C(void *arg0) {
    CharacterChange *temp_v1_87;
    f32 temp_f12_104;
    f32 temp_f14_39;
    f32 temp_f14_91;
    f32 temp_f16_43;
    f32 temp_f16_96;
    f32 temp_f18_98;
    f32 temp_f2_22;
    f32 var_f0_48;
    s16 temp_t0_41;
    s16 temp_t1_33;
    s32 temp_t4_38;
    s32 temp_v1_14;
    s32 var_a3_49;
    s8 var_a3_57;
    void *temp_v0_11;
    void *temp_v0_75;

    temp_v0_11 = M2C_FIELD(arg0, void **, 0x58);
    temp_v1_14 = M2C_FIELD(temp_v0_11, s32 *, 0x18);
    temp_f2_22 = (f32) (temp_v1_14 + 0x1DE84);
    if (D_global_asm_807444FC != M2C_FIELD(temp_v0_11, u8 *, 0x24)) {
        temp_t1_33 = M2C_FIELD(temp_v0_11, s16 *, 2);
        temp_t4_38 = (s32) (M2C_FIELD(temp_v0_11, s16 *, 0xC) + M2C_FIELD(temp_v0_11, s16 *, 0x10)) >> 1;
        temp_f14_39 = (f32) M2C_FIELD(temp_v0_11, s16 *, 0) - gCurrentPlayer->position.f[0];
        temp_t0_41 = D_critter_80029BA4->y_position;
        temp_f16_43 = (f32) M2C_FIELD(temp_v0_11, s16 *, 4) - gCurrentPlayer->position.f[2];
        var_f0_48 = 0.0f;
        var_a3_49 = temp_t0_41 < (temp_t1_33 + (s16) temp_t4_38);
        if (var_a3_49 != 0) {
            var_a3_49 = (temp_t1_33 - (s16) temp_t4_38) < temp_t0_41;
        }
        var_a3_57 = (var_a3_49 & 0xFF) != 0;
        if (var_a3_57 != 0) {
            var_a3_57 = 0;
            if (((temp_f14_39 * temp_f14_39) + (temp_f16_43 * temp_f16_43)) < (f32) temp_v1_14) {
                var_a3_57 = 1;
            }
        }
        M2C_FIELD(temp_v0_11, s8 *, 0x25) = var_a3_57;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x58), u8 *, 0x24) = (u8) D_global_asm_807444FC;
        temp_v0_75 = M2C_FIELD(arg0, void **, 0x58);
        temp_v1_87 = &character_change_array[cc_player_index];
        temp_f14_91 = (f32) M2C_FIELD(temp_v0_75, s16 *, 4) - temp_v1_87->look_at_eye[2];
        temp_f16_96 = (f32) M2C_FIELD(temp_v0_75, s16 *, 0) - temp_v1_87->look_at_eye[0];
        temp_f18_98 = (f32) M2C_FIELD(temp_v0_75, s16 *, 2) - temp_v1_87->look_at_eye[1];
        temp_f12_104 = (temp_f14_91 * temp_f14_91) + ((temp_f16_96 * temp_f16_96) + (temp_f18_98 * temp_f18_98));
        M2C_FIELD(temp_v0_75, f32 *, 0x20) = temp_f12_104;
        if (temp_f12_104 < temp_f2_22) {
            var_f0_48 = (temp_f2_22 - temp_f12_104) * 0.000051020408f;
            if (var_f0_48 > 1.0f) {
                var_f0_48 = 1.0f;
            }
        }
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x58), s8 *, 0x26) = (s8) (u32) (255.0f * var_f0_48);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x58), f32 *, 0x20) < temp_f2_22) {
        M2C_FIELD(arg0, u8 *, 0x1E1) = (u8) (M2C_FIELD(arg0, u8 *, 0x1E1) | 1);
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x1E1) = (u8) (M2C_FIELD(arg0, u8 *, 0x1E1) & 0xFFFE);
}
#endif

extern CritterStruct5 *D_critter_80029BA4;

/*
void func_critter_8002601C(Critter *arg0) {
    CharacterChange *cc;
    f32 temp_f12;
    f32 temp_f2;
    f32 var_f0;
    s16 temp_t0;
    s16 temp_t4;
    s32 var_a3_2;
    f32 dxz;
    f32 dx, dz;
    CritterStruct5 *temp;

    temp_f2 = arg0->unk58->unk8.unk10 + 122500;
    if (arg0->unk58->unk24 != D_global_asm_807444FC) {
        temp_t4 = (arg0->unk58->unk8.unk4 + arg0->unk58->unk8.unk8) >> 1;
        dxz = SQ(arg0->unk58->x_position - gCurrentPlayer->x_position) +
            SQ(arg0->unk58->z_position - gCurrentPlayer->z_position);
        var_f0 = 0.0f;
        var_a3_2 = (arg0->unk58->y_position + temp_t4) > D_critter_80029BA4->y_position;
        if (var_a3_2) {
            var_a3_2 = (arg0->unk58->y_position - temp_t4) < D_critter_80029BA4->y_position;
        }
        var_a3_2 = ((u8)var_a3_2 != 0);
        if (var_a3_2) {
            var_a3_2 = dxz < arg0->unk58->unk8.unk10;
        }
        arg0->unk58->unk25 = var_a3_2;
        arg0->unk58->unk24 = D_global_asm_807444FC;
        cc = &character_change_array[cc_player_index];
        temp = arg0->unk58;
        arg0->unk58->unk20 = temp_f12 = 
            SQ(temp->z_position - cc->look_at_eye_z) + 
            (SQ(temp->x_position - cc->look_at_eye_x) + 
            SQ(temp->y_position - cc->look_at_eye_y));
        if (temp_f12 < temp_f2) {
            var_f0 = (temp_f2 - temp_f12) * 0.000051020408f; // float = 1/19600
            if (var_f0 > 1) {
                var_f0 = 1;
            }
        }
        arg0->unk58->unk26[0] = 255.0f * var_f0;
    }
    if (arg0->unk58->unk20 < temp_f2) {
        arg0->unk1E1 |= 1;
    } else {
        arg0->unk1E1 &= ~1;
    }
}
*/

CritterStruct0 *func_critter_80026298(CritterStruct1 *arg0, u8 arg1) {
    CritterStruct0 *temp_v1 = arg0->unk4;
    return &temp_v1[arg1];
}

void func_critter_800262C0(Critter *arg0, CritterController *arg1) {
    u8 var_a1;

    var_a1 = ((u32)func_global_asm_806119A0() % (arg1->unk1 - 1));
    if (var_a1 >= arg0->unk50[0]) {
        var_a1++;
    }
    arg0->unk50[0] = var_a1;
    arg0->unk54 = func_critter_80026298(arg1, var_a1);
}

void func_critter_80026338(Critter *arg0, CritterController *arg1) {
    s32 phi_v0;

    switch (arg1->critter_count) {
        case 3:
            phi_v0 = 6400;
            break;
        case 0:
        case 1:
            phi_v0 = 22500;
            break;
        default:
            phi_v0 = 6400;
            break;
    }
    if ((arg0->unk3C < phi_v0) && (arg0->unk58->unk25)) {
        arg0->unk1E0 = 2;
        if (arg0->unk1E2 == 0) {
            arg0->unk54 = D_critter_80029BA4;
        } else {
            func_critter_800262C0(arg0, arg1);
        }
        func_critter_80025F3C(arg0->unk54, arg0, 1, 1);
        func_critter_80024000(arg0, arg1, arg0->unk38);
    }
}

void func_critter_80026410(Critter *arg0) {
    f32 dx, dz;

    if (arg0->unk40 != D_global_asm_807444FC) {
        Actor* temp = gCurrentPlayer;
        dx = arg0->x_pos - temp->x_position;
        dz = arg0->z_pos - temp->z_position;
        arg0->unk3C = SQ(dx) + SQ(dz);
        arg0->unk40 = D_global_asm_807444FC;
    }
}

void func_critter_8002646C(Critter *arg0, Critter *arg1) {
    arg0->unk28 = arg1->unk28;
    arg0->unk58 = arg1->unk58;
    arg0->unk1E1 = arg1->unk1E1;
    if (arg0->unk54 != arg1->unk54) {
        arg0->unk54 = arg1->unk54;
        func_critter_80025F3C(arg0->unk54, arg0, 1, 1);
    }
    arg0->unk1E0 = arg1->unk1E0;
    if (!arg0->unk1E0 && !(arg0->unk1E1 & 4)) {
        arg0->unk2 = 0;
    } else if ((func_global_asm_806119A0() % 255U) < 0x32) {
        func_critter_80025F3C(arg0->unk54, arg0, 1, 1);
    }
}

s32 func_critter_80026530(Critter *arg0, s32 arg1) {
    func_critter_80024000(arg0, arg1, arg0->unk38 * 0.5);
    func_critter_80025F3C(arg0->unk54, arg0, 1, 1);
    return 0;
}

f32 func_global_asm_80612800(s16);

void func_critter_8002658C(Critter *arg0, s32 arg1, void (*arg2)(Critter *, CritterController *), s32 (*arg3)(Critter *, CritterController *)) {
    f32 dx; // 70
    f32 temp;
    f32 dz; // 6c
    f32 temp_f14; // 68
    f32 sp64;
    f32 temp_f16; // 60
    f32 sp5C;
    f32 temp_f0;
    f32 temp_f0_3;
    s16 temp_a0;
    s16 temp_a1;
    f32 var_f12;
    f32 sp48;
    f32 var_f18; // 44
    s32 pad2;
    s32 pad3;
    f32 dy;
    s32 temp_t7;

    var_f18 = 0.02f;
    temp_t7 = (arg0->unk1E1 & 2) == 0;
    if (arg2) {
        arg2(arg0, arg1);
    }
    dx = arg0->unk18 + arg0->unk54->x_position;
    dy = arg0->unk1C + arg0->unk54->y_position;
    dz = arg0->unk20 + arg0->unk54->z_position;
    temp_f14 = dx - arg0->x_pos;
    sp64 = dy - arg0->y_pos;
    temp_f16 = dz - arg0->z_pos;
    if (arg0->unk1E2 != 2) {
        temp_f0 = SQ(temp_f14) + SQ(temp_f16);
        if ((u8)temp_t7) {
            temp_f0 += SQ(sp64);
        }
        var_f12 = arg0->unk34;
        if ((temp_f0 < 2500.0f)) {
            var_f12 = (var_f12 * 0.3) + (0.7 * var_f12 * (temp_f0 * 0.0004f));
            var_f18 = 0.1f;
            if ((temp_f0 < 25)) {
                if (arg3) {
                    if (arg3(arg0, arg1)) {
                        return;
                    }
                }
            }
        }
        temp_f0_3 = arg0->unk28;
        arg0->unk28 += ((var_f12 - arg0->unk28) * var_f18);
        arg0->unk30 = arg0->unk28 - temp_f0_3;
    }
    sp5C = sqrtf(SQ(temp_f14) + SQ(temp_f16));
    if ((u8)temp_t7) {
        temp = func_global_asm_80611BB4(sp64, sp5C);
        arg0->unk2 = func_global_asm_806CC190(arg0->unk2, ((temp * 2048.0) / 3.1415927410125732), arg0->unk24);
    }
    temp_a1 = func_global_asm_80665C18(dx, dz, arg0->x_pos, arg0->z_pos, sp5C);
    arg0->unk4 = arg0->unk0;
    arg0->unk0 = func_global_asm_806CC190(arg0->unk0, temp_a1, arg0->unk24);
    sp48 = arg0->unk28;
    arg0->x_pos += (sp48 * func_global_asm_80612794(arg0->unk0));
    arg0->z_pos += (sp48 * func_global_asm_80612790(arg0->unk0));
    if ((u8)temp_t7) {
        arg0->y_pos += (sp48 * func_global_asm_80612800(arg0->unk2));
    }
}



void func_critter_80026874(Critter *arg0, CritterController *arg1) {
    if (arg0->unk1E1 & 1) {
        if (arg0->unk1E1 & 4) {
            func_critter_8002658C(arg0, arg1, 0, func_critter_80026530);
        }
    }
    if (arg0->unk1E2 == 2) {
        func_critter_8002646C(arg0, arg1->critter);
        return;
    }
    if (arg0->unk58->unk25 != 0) {
        func_critter_80026410(arg0);
        func_critter_80026338(arg0, arg1);
    }
}

void func_critter_80026904(Critter *arg0, CritterController *arg1) {
    if (arg0->unk1E2 == 2) {
        func_critter_8002646C(arg0, arg1->critter);
        return;
    }
    if (arg0->unk1E2 == 0) {
        if (arg0->unk58->unk25 != 0) {
            func_critter_80026410(arg0);
            if (D_critter_80029BA4 != arg0->unk54) {
                func_critter_80026338(arg0, arg1);
                return;
            }
            if ((arg0->unk1E0 == 2) && (arg0->unk3C < D_critter_80029BA4->unk8.unk2)) {
                s16 temp;
                temp = func_global_asm_80665DE0(arg0->x_pos, arg0->z_pos, gCurrentPlayer->x_position, gCurrentPlayer->z_position);
                temp += (func_global_asm_806119A0() & 0x7FF) - 0x400;
                arg0->unk1E0 = 1;
                func_critter_80025DB8(arg0->unk54, arg0, 0, temp, 1);
            }
        } else if (D_critter_80029BA4 == arg0->unk54) {
            arg0->unk54 = arg0->unk58;
            func_critter_80025F3C(arg0->unk58, arg0, 1, 1);
            arg0->unk40 = 0xFF;
        }
    }
}

s32 func_critter_80026A5C(Critter *arg0, CritterController *arg1) {
    CritterStruct5 *temp_v0;

    if (arg0->unk1E2 == 1) {
        temp_v0 = arg0->unk54;
        arg0->unk58 = temp_v0;
        if ((temp_v0->unk1C & 1) != 0) {
            arg0->unk2 = 0;
            arg0->unk1E0 = 0;
            arg0->unk28 = 0.0f;
            arg0->unk34 = 0;
            return TRUE;
        }
        func_critter_800262C0(arg0, arg1);
    } else if (D_critter_80029BA4 == arg0->unk54) {
        if (arg0->unk1E0 == 2) {
            arg0->unk1E0 = 1;
        } else {
            arg0->unk1E0 = 2;
        }
        func_critter_80025F3C(arg0->unk54, arg0, (u8)(arg0->unk1E0 == 2), 1);
    } else {
        arg0->unk2 = 0;
        arg0->unk34 = 0.0f;
        if (arg0->unk28 < 0.05) {
            arg0->unk1E0 = 0;
            arg0->unk28 = 0;
            return TRUE;
        }
    }
    return FALSE;
}

void func_critter_80026B78(CritterController *arg0) {
    void (*var_s3)(Critter *);
    s32 i;
    u8 temp_t6;
    Critter *critter;

    critter = arg0->critter;
    switch (arg0->critter_count) {
        case 0:
        case 1:
            var_s3 = func_critter_800245B8;
            break;
        case 2:
            var_s3 = func_critter_80024F28;
            break;
        case 3:
            var_s3 = func_critter_80024B78;
            break;
        case 4:
            var_s3 = func_critter_80025500;
            break;
        default:
            var_s3 = NULL;
            break;
    }
    for (i = 0; i < arg0->unk2; i++) {
        func_critter_8002601C(critter);
        if (critter->unk1E0 == 0) {
            func_critter_80026874(critter, arg0);
        } else {
            func_critter_8002658C(critter, arg0, func_critter_80026904, func_critter_80026A5C);
        }
        critter->unk44 = critter->unk42;
        if (var_s3 != NULL) {
            var_s3(critter);
        }
        critter++;
    }
}

void func_critter_80026C9C(CritterController *arg0) {
    CritterStruct5 *temp_t5;
    Struct80029BAC *temp_v0;
    Struct80029BAC *temp_v0_2;
    CritterControllerSub4 *phi_s0;
    s16 phi_v1;
    u8 kong;
    s32 i;

    kong = current_character_index[0];
    if (arg0 != NULL) {
        phi_s0 = arg0->unk4;
        D_critter_80029BA4->x_position = gCurrentPlayer->x_position;
        D_critter_80029BA4->z_position = gCurrentPlayer->z_position;
        for (i = 0; i < arg0->critter_count; i++) {
            phi_v1 = phi_s0->unk0;
            if (phi_v1 > 0) {
                phi_v1--;
            }
            temp_v0 = D_critter_80029BAC[kong];
            temp_v0_2 = &temp_v0[phi_v1];
            D_critter_80029BA4->y_position = gCurrentPlayer->y_position + temp_v0_2->unk14;
            D_critter_80029BA4->unk8 = temp_v0_2->unk0;
            func_critter_80026B78(phi_s0);
            phi_s0++;
        }
    }
}

void func_critter_80027118(CritterController *arg0);

void func_critter_80026E0C(CritterController *arg0) {
    s32 j;
    CritterController *var_s2;
    Struct80026E0C *var_s0;
    s32 i;
    s32 var_s3;

    if (arg0 != NULL) {
        memcpy(D_critter_80029BA0, arg0, 1);
        var_s3 = &arg0->unk1;
        for (i = 0; i < D_critter_80029BA0->critter_count; i++) {
            j = 0;
            if (i == 0) {
                D_critter_80029BA0->unk4 = malloc(D_critter_80029BA0->critter_count * 0xC);
                func_global_asm_80611690(D_critter_80029BA0->unk4);
                var_s2 = D_critter_80029BA0->unk4;
            } else {
                var_s2++;
            }
            memcpy(var_s2, var_s3, 3);
            var_s3 += 3;
            while (j < var_s2->unk1) {
                if (j == 0) {
                    var_s2->unk4 = malloc(var_s2->unk1 * sizeof(Struct80026E0C));
                    func_global_asm_80611690(var_s2->unk4);
                    var_s0 = var_s2->unk4;
                } else {
                    var_s0++;
                }
                memcpy(var_s0, var_s3, 0x20);
                if (D_global_asm_807F6C28 != 0) {
                    var_s0->unk28 = func_global_asm_806531B8(var_s0->unk0, var_s0->unk2, var_s0->unk4, 0);
                    var_s0->unk24 = 0xFF;
                }
                j++;
                var_s3 += 0x20;
            }
            func_critter_80027118(var_s2);
        }
    }
}

void func_critter_80026FD0(void *arg0) {
    D_critter_80029BA8 = 0;
    D_critter_80029BA0 = malloc(8); // TODO: Something up here...
    func_global_asm_80611690(D_critter_80029BA0);
    func_critter_80026E0C(arg0);
    D_critter_80029BA4 = malloc(sizeof(CritterStruct5));
    func_global_asm_80611690(D_critter_80029BA4);
}

Gfx *func_critter_80027034(Gfx *dl) {
    if (global_properties_bitfield & 0x10) {
        if (!(global_properties_bitfield & 2)) {
            func_critter_80026C9C(D_critter_80029BA0);
        }
        dl = func_critter_80025D1C(dl, D_critter_80029BA0);
    }
    return dl;
}

void func_critter_8002708C(CritterController *arg0) {
    Critter *var_s0;
    s32 i;
    u8 temp_s2;

    var_s0 = arg0->critter;
    temp_s2 = arg0->unk2;
    for (i = 0; i < temp_s2 && var_s0 != NULL; i++) {
        func_critter_80024518(var_s0);
        var_s0++;
    }
    if (arg0->critter != NULL) {
        func_global_asm_8061134C(arg0->critter);
    }
    arg0->critter = NULL;
    arg0->unk2 = 0;
}

// Jumptable, regalloc, close
// https://decomp.me/scratch/gO0lz
#if !defined(NONMATCHING) || defined(NMOFF_func_critter_80027118)
#pragma GLOBAL_ASM("asm/nonmatchings/critter/code_0/func_critter_80027118.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_critter_80027118(CritterController *arg0) {
    void (*sp50)(CritterController *);
    Critter *temp_v0_68;
    Critter *var_s0_75;
    CritterControllerSub4 *temp_v0_107;
    f32 temp_f0_135;
    f32 var_f6_128;
    s32 var_s1_82;
    u32 temp_hi_119;
    u8 temp_t6_36;
    u8 temp_v0_30;
    u8 var_s3_77;

    temp_v0_30 = arg0->unk2;
    if (temp_v0_30 == 0) {
        arg0->critter = NULL;
        return;
    }
    temp_t6_36 = arg0->critter_count;
    switch (temp_t6_36) {
    case 0:
    case 1:
        sp50 = func_critter_800240EC;
        break;
    case 3:
        sp50 = func_critter_80024154;
        break;
    case 4:
        sp50 = func_critter_8002409C;
        break;
    case 2:
        sp50 = func_critter_8002427C;
        break;
    }
    temp_v0_68 = malloc(temp_v0_30 * 0x1F0);
    arg0->critter = temp_v0_68;
    func_global_asm_80611690(temp_v0_68);
    var_s0_75 = arg0->critter;
    var_s3_77 = 1;
    if (arg0->unk1 == 1) {
        var_s3_77 = 0;
    }
    var_s1_82 = 0;
    if ((s32) arg0->unk2 > 0) {
        do {
            func_critter_80025F8C((CritterStruct7 *) arg0->unk4, (CritterStruct7 *) var_s0_75, 1);
            if (gameIsInDKTVMode() == 0) {
                func_critter_80025F3C((CritterStruct6 *) arg0->unk4, (CritterStruct6 *) var_s0_75, 1, 1U);
            }
            temp_v0_107 = arg0->unk4;
            var_s0_75->unk1E2 = var_s3_77;
            var_s0_75->unk40 = 0xFF;
            var_s0_75->unk58 = (CritterStruct5 *) temp_v0_107;
            var_s0_75->unk54 = (CritterStruct5 *) temp_v0_107;
            var_s0_75->unk0 = func_global_asm_806119A0() & 0xFFF;
            var_s0_75->unk42 = func_global_asm_806119A0() & 0xFFF;
            temp_hi_119 = func_global_asm_806119A0() % 1000U;
            var_f6_128 = (f32) temp_hi_119;
            if ((s32) temp_hi_119 < 0) {
                var_f6_128 += 4294967296.0f;
            }
            var_s0_75 += 0x1F0;
            temp_f0_135 = 1.0f - (var_f6_128 / 4000.0f);
            M2C_FIELD(var_s0_75, f32 *, -0x1B8) = temp_f0_135;
            M2C_FIELD(var_s0_75, f32 *, -0x1B8) = (f32) (temp_f0_135 * D_critter_80029F7C);
            if (var_s3_77 == 1) {
                var_s3_77 = 2;
            }
            var_s1_82 += 1;
        } while (var_s1_82 < (s32) arg0->unk2);
    }
    sp50(arg0);
}
#endif

/*
void func_critter_80027118(CritterController *arg0) {
    s32 i;
    u32 rnd;
    void *temp_hi;
    void (*sp50)(CritterController *);
    Critter *critter;
    s16 var_s2;
    s16 var_s3;

    if (arg0->unk2 == 0) {
        arg0->critter = NULL;
        return;
    }
    switch (arg0->critter_count) {
        case 0:
        case 1:
            sp50 = func_critter_800240EC;
            break;
        case 3:
            sp50 = func_critter_80024154;
            break;
        case 4:
            sp50 = func_critter_8002409C;
            break;
        case 2:
            sp50 = func_critter_8002427C;
            break;
    }
    arg0->critter = malloc(arg0->unk2 * sizeof(Critter));
    func_global_asm_80611690(arg0->critter);
    critter = arg0->critter;
    var_s3 = arg0->unk1 == 1U ? 0 : 1;
    for (i = 0; i < arg0->unk2; i++) {
        var_s2 = var_s3;
        func_critter_80025F8C(arg0->unk4, critter, 1);
        if (!gameIsInDKTVMode()) {
            func_critter_80025F3C(arg0->unk4, critter, 1, 1);
        }
        temp_hi = arg0->unk4;
        critter->unk58 = temp_hi;
        critter->unk54 = temp_hi;
        critter->unk1E2 = var_s3;
        critter->unk40 = 0xFF;
        critter->unk0 = func_global_asm_806119A0() & 0xFFF;
        critter->unk42 = func_global_asm_806119A0() & 0xFFF;
        rnd = func_global_asm_806119A0();
        critter->unk38 = 1 - ((rnd % 1000U) / 4000.0f);
        critter->unk38 *= D_critter_80029F7C;
        critter++;
        if (var_s2 == 1U) {
            var_s3 = 2;
        }
    }
    sp50(arg0);
}
*/
