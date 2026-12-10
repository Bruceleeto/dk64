#include "common.h"


extern u8 D_global_asm_80747D78;

extern f32 D_global_asm_80747E00;
extern f32 D_global_asm_80747E04;

extern s16 D_global_asm_807F6028;
extern s16 D_global_asm_807F60A8;

extern u8 D_global_asm_807F6148;
extern s16 D_global_asm_807F6140[];
extern s16 D_global_asm_807F6150[];
extern f32 D_global_asm_807F6170;
extern f32 D_global_asm_807F6174;
extern f32 D_global_asm_807F6178;
extern void* D_global_asm_807F617C; // Texture
extern f32 D_global_asm_807F6180;
extern f32 D_global_asm_807F6184;
extern void* D_global_asm_807F6188; // Texture
extern void* D_global_asm_807F618C; // Texture
extern void* D_global_asm_807F6190; // Texture
extern u8 D_global_asm_807F6194;
extern f32 D_global_asm_807F6198;
extern void* D_global_asm_807F619C; // Texture
extern f32 D_global_asm_807F61A0;
extern u8 D_global_asm_807F6938;

void func_global_asm_80631B80(void) {
    D_global_asm_807F6148 = 0;
}

void func_global_asm_80631B8C(s16 arg0) {
    if (D_global_asm_807F6148 != 4) {
        D_global_asm_807F6140[D_global_asm_807F6148] = arg0;
        D_global_asm_807F6148++;
    }
}

s32 func_global_asm_80631BCC(s16 arg0) {
    s32 i;

    for (i = 0; i <  D_global_asm_807F6148; i++) {
        if (arg0 == D_global_asm_807F6140[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

s16 func_global_asm_80631C20(u8 arg0) {
    return D_global_asm_807F6150[arg0];
}

typedef struct PropSetup {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    u8 pad10[0x18 - 0x10];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    s16 unk28;
    s16 unk2A;
    u8 pad2C[2];
    u8 unk2E;
    u8 unk2F;
} PropSetup;

typedef struct PropData {
    s32 count;
    PropSetup setup[];
} PropData;

typedef struct MysterySetup {
    s32 unk0;
    s32 unk4; // unsure of type, using for reference
    u8 pad8[0x24 - 0x8];
} MysterySetup;

typedef struct MysteryData {
    s32 count;
    MysterySetup setup[];
} MysteryData;

typedef struct ActorSetup {
    u8 pad0[0x38];
} ActorSetup;

typedef struct ActorData {
    s32 count;
    ActorSetup setup[];
} ActorData;

typedef struct SetupFile {
    PropData props;
    MysteryData mys;
    ActorData actors;
} SetupFile;

void func_global_asm_80631F58(SetupFile *arg0, PropData **arg1, ActorData **arg2);

void func_global_asm_80631C3C(void) {
    void *setupFile;
    PropSetup *var_s0;
    s32 propCount;
    s32 *sp58;
    s32 sp54;
    s32 i;
    u8 levelIndex;
    s32 j;

    if (D_global_asm_80747D78 == 0) {
        D_global_asm_80747D78 = 1;
        for (i = 0; i < 8; i++) {
            D_global_asm_807F6150[i] = 0;
        }
        for (i = 0; i < 0xDD; i++) {
            // Load setup for map
            setupFile = getPointerTableFile(9, i, 1, 1);
            if (setupFile != NULL) {
                levelIndex = getLevelIndex(i, 1);
                func_global_asm_80631F58(setupFile, &sp58, &sp54);
                propCount = *sp58;
                var_s0 = sp58 + 1;
                for (j = 0; j < propCount; j++) {
                    if (func_global_asm_80631EB8(var_s0->unk28)) {
                        D_global_asm_807F6150[levelIndex]++;
                    }
                    var_s0++;
                }
                func_global_asm_8066B424();
                func_global_asm_8066B434(setupFile, 0x10C, 7);
            }
        }
    }
}

s32 func_global_asm_80631D8C(u8 map) {
    s32 temp;
    s32 j;
    s32 propCount;
    s32 i;
    s32 *sp5C;
    s32 sp58;
    u8 levelIndex;
    u16 singleCoinOrBunchCount;
    PropSetup *phi_s0;

    levelIndex = getLevelIndex(map, 1);
    singleCoinOrBunchCount = 0;
    for (i = 0; i < map; i++) {
        if (levelIndex == getLevelIndex(i, 1)) {
            // Load setup for map
            void *setupFile = getPointerTableFile(9, i, 1, 1);
            if (setupFile) {
                func_global_asm_80631F58(setupFile, &sp5C, &sp58);
                propCount = *sp5C;
                phi_s0 = sp5C + 1;
                for (j = 0; j < propCount; j++) {
                    if (func_global_asm_80631EB8(phi_s0->unk28)) {
                        singleCoinOrBunchCount++;
                    }
                    phi_s0++;
                }
                func_global_asm_8066B424();
                func_global_asm_8066B434(setupFile, 0x13A, 7);
            }
        }
    }
    return singleCoinOrBunchCount;
}

s32 func_global_asm_80631EB8(u16 arg0) {
    switch (arg0) {
        case 10:
        case 13:
        case 22:
        case 28:
        case 29:
        case 30:
        case 31:
        case 35:
        case 36:
        case 39:
        case 43:
        case 517:
        case 518:
        case 519:
        case 520:
            return TRUE;
    }
    return FALSE;
}

// TODO: This is heavily permuted to fix regalloc. There should be a better match possible somehow.
void func_global_asm_80631F58(SetupFile *arg0, PropData **arg1, ActorData **arg2) {
    MysteryData *temp;
    s32 new_var4;
    MysterySetup *new_var;
    SetupFile *new_var2;

    new_var4 = 0;

    if (arg0 == NULL) {
        *arg1 = NULL;
        *arg2 = NULL;
        return;
    }
    *arg1 = arg0;

    new_var = &temp->setup[temp->count];
    new_var2 = arg0;

    // fake match
    if (1) {
    }

    new_var4 = new_var2->props.count;
    temp = &new_var2->props.setup[new_var4];

    // fake match
    if (1) {
    }

    new_var = &temp->setup[temp->count];
    arg0 = new_var;
    *arg2 = arg0;
}

extern s16 D_global_asm_807F614A;

// TODO: Rename to allocatePropArray
s16 func_global_asm_80631FAC(Maps map, u8 arg1) {
    switch (map) {
        case MAP_FUNGI:
            D_global_asm_807F614A = 530;
            break;
        case MAP_FACTORY:
            D_global_asm_807F614A = 500;
            break;
        case MAP_AZTEC:
            D_global_asm_807F614A = 500;
            break;
        case MAP_GALLEON:
            D_global_asm_807F614A = 485;
            break;
        case MAP_JAPES:
            D_global_asm_807F614A = 465;
            break;
        default:
            D_global_asm_807F614A = 450;
            break;
    }
    if (arg1) {
        D_global_asm_807F6000 = malloc(D_global_asm_807F614A * sizeof(Prop));
        func_global_asm_80611690(D_global_asm_807F6000);
    }
    return D_global_asm_807F614A;
}

s16 func_global_asm_80632860(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, u8 argA, u8 argB, Chunk14 **argC);
void func_global_asm_8063DC58(void *);
extern s32 D_global_asm_80747D70;
extern s32 D_global_asm_807F6004;

void func_global_asm_80632084(PropData *arg0, s32 arg1, u8 arg2, u16 arg3, u8 arg4) {
    Chunk14 *sp94;
    s32 sp90;
    PropSetup *var_s1;
    MysterySetup *var_s0_2;
    u8 var_s0;
    s16 var_s4;
    s32 j;
    s32 var_s5;
    s32 i;
    s16 temp_s3;
    u16 var_s7;
    void *script;

    sp94 = NULL;
    var_s5 = 0;
    i = 0;
    var_s7 = 0;
    D_global_asm_80747D70 = 0;
    if (arg0 == NULL) {
        sp90 = 0;
    } else {
        var_s1 = &arg0->setup;
        sp90 = arg0->count;
    }
    D_global_asm_807F6004 = 0;
    func_global_asm_80659320();
    func_global_asm_8063D930();
    func_global_asm_8065051C();
    if (arg0 == NULL) {
        return;
    }
    for (; i < sp90; i++) {
        var_s0 = 0;
        var_s4 = FALSE;
        if (arg2 && func_global_asm_80631EB8(var_s1->unk28)) {
            var_s0 = func_global_asm_8060E3B0(arg3 + var_s7, arg4);
            var_s4 = TRUE;
        }
        if (!var_s0) {
            if (!func_global_asm_80631BCC(var_s1->unk28)) {
                if (!func_global_asm_807315D4(current_map, var_s1->unk2A)) {
                    if (func_global_asm_8063253C(var_s1->unk28, arg1)) {
                        D_global_asm_807F6000[var_s5].x_position = var_s1->unk0;
                        D_global_asm_807F6000[var_s5].y_position = var_s1->unk4;
                        D_global_asm_807F6000[var_s5].z_position = var_s1->unk8;
                        D_global_asm_807F6000[var_s5].hitbox_scale = var_s1->unkC;
                        D_global_asm_807F6000[var_s5].x_rotation = var_s1->unk18;
                        D_global_asm_807F6000[var_s5].y_rotation = var_s1->unk1C;
                        D_global_asm_807F6000[var_s5].z_rotation = var_s1->unk20;
                        D_global_asm_807F6000[var_s5].unk1C = var_s1->unk24;
                        D_global_asm_807F6000[var_s5].unk8A = var_s1->unk2A;
                        temp_s3 = func_global_asm_80632860(var_s5, var_s1->unk28, var_s1->unk0,
                            var_s1->unk4, var_s1->unk8, var_s1->unk18, var_s1->unk1C,
                            var_s1->unk20, var_s1->unkC, var_s1->unk24,
                            var_s1->unk2F, var_s1->unk2E, &sp94);
                        func_global_asm_80632E74(current_map, D_global_asm_807F6000[var_s5].unk8A, &D_global_asm_807F6000[var_s5].unk8C);
                        D_global_asm_807F6240[var_s1->unk2A] = temp_s3;
                        D_global_asm_80747D70++;
                        var_s5++;
                    }
                }
            }
        }
        if (var_s4) {
            var_s7++;
        }
        var_s1++;
    }
    func_global_asm_8062D3E4(sp94);
    func_global_asm_806306D0(sp94);
    func_global_asm_8062D1A8();
    script = getPointerTableFile(TABLE_10_SCRIPTS, current_map, 1U, 0U);
    func_global_asm_8063DC58(script);
    j = ((MysteryData *) var_s1)->count;
    var_s0_2 = &((MysteryData *) var_s1)->setup;
    while (j--) {
        func_global_asm_8063DFEC(var_s0_2->unk0, &var_s0_2->unk4);
        var_s0_2++;
    }
    func_global_asm_80631B80();
}

void func_global_asm_806323C0(Chunk14 *arg0) {
    s16 flagIndex;
    PropModel *temp_s0;

    while (arg0 != NULL) {
        if (arg0->unk24 == 2) {
            temp_s0 = arg0->unk0;
            switch (temp_s0->unk4A) {
                case 0xA:
                case 0x24:
                case 0x208:
                    flagIndex = PERMFLAG_KONG_DIDDY;
                    break;
                case 0x1F:
                case 0x27:
                case 0x206:
                    flagIndex = PERMFLAG_KONG_CHUNKY;
                    break;
                case 0x16:
                case 0x1C:
                case 0x207:
                    flagIndex = PERMFLAG_KONG_TINY;
                    break;
                case 0x1E:
                case 0x23:
                case 0x205:
                    flagIndex = PERMFLAG_KONG_LANKY;
                    break;
                default:
                    flagIndex = -1;
                    break;
            }
            if (flagIndex != -1) {
                if (!isFlagSet(flagIndex, FLAG_TYPE_PERMANENT)) {
                    temp_s0->unk4E |= 0x10;
                } else {
                    temp_s0->unk4E &= ~0x10;
                }
            }
        }
        arg0 = arg0->next;
    }
}

s32 func_global_asm_8063253C(s32 arg0, s32 arg1) {
    return 1;
}

s32 func_global_asm_8063254C(s32 objectType, s32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, s16 *arg5, s16 *arg6) {
    s32 found;
    s32 i;
    found = FALSE;
    i = *arg1;

    while (!found && i < D_global_asm_80747D70) {
        if (objectType == D_global_asm_807F6000[i].object_type) {
            found = TRUE;
            *arg5 = D_global_asm_807F6000[i].unk88;
            *arg6 = D_global_asm_807F6000[i].unk8A;
            *arg2 = D_global_asm_807F6000[i].x_position;
            *arg3 = D_global_asm_807F6000[i].y_position;
            *arg4 = D_global_asm_807F6000[i].z_position;
        }
        i++;
    }
    *arg1 = i;
    return found;
}

extern u8 D_global_asm_807F6008;
extern s16 D_global_asm_807F614A;

s16 func_global_asm_80632630(s32 arg0, f32 x, f32 y, f32 z, f32 arg4, u8 arg5) {
    void *sp5C;
    s16 temp_v0;
    f32 hitboxScale;

    sp5C = NULL;
    if (D_global_asm_80747D70 >= D_global_asm_807F614A) {
        raiseException(8, 0, 0, 0);
    }
    if (arg5 == 0 && D_global_asm_807F6008 != 0) {
        return -1;
    }
    hitboxScale = func_global_asm_80636A44(arg0);
    D_global_asm_807F6000[D_global_asm_80747D70].x_position = x;
    D_global_asm_807F6000[D_global_asm_80747D70].y_position = y;
    D_global_asm_807F6000[D_global_asm_80747D70].z_position = z;
    D_global_asm_807F6000[D_global_asm_80747D70].hitbox_scale = hitboxScale;
    D_global_asm_807F6000[D_global_asm_80747D70].x_rotation = 0.0f;
    D_global_asm_807F6000[D_global_asm_80747D70].y_rotation = 0.0f;
    D_global_asm_807F6000[D_global_asm_80747D70].z_rotation = 0.0f;
    D_global_asm_807F6000[D_global_asm_80747D70].unk1C = (y - arg4);
    D_global_asm_807F6000[D_global_asm_80747D70].unk8C = 0;
    temp_v0 = func_global_asm_80632860(D_global_asm_80747D70, arg0, x, y, z, 0.0f, 0.0f, 0.0f, hitboxScale, (y - arg4), 1, 0, &sp5C);
    func_global_asm_8062D3E4(sp5C);
    func_global_asm_806306D0(sp5C);
    D_global_asm_807F6000[D_global_asm_80747D70].unk8A = func_global_asm_8063D9D0(temp_v0, arg5);
    D_global_asm_80747D70++;
    return temp_v0;
}

void func_global_asm_80632F20(s32, Prop_unk24*);       /* extern */
void func_global_asm_806330C4(s16, Prop_unk24*, f32);  /* extern */
void func_global_asm_806333F8(s32, Prop_unk24*, f32, f32, f32, f32, f32, f32, f32, u8); /* extern */
void func_global_asm_8063373C(s32, Prop_unk24*, f32, f32, f32, f32, f32, f32, f32, u8); /* extern */
void func_global_asm_80633A1C(s32, Prop_unk24*, f32, f32, f32, f32, f32, f32, f32); /* extern */
void func_global_asm_806349FC(Prop_unk24*, Prop*, s32); /* extern */
void func_global_asm_8063524C(Prop*, f32, f32, f32, f32, f32, f32, f32, f32); /* extern */
void func_global_asm_80636D38(Prop*, s32, s32);            /* extern */
void func_global_asm_8064F450(Prop_unk78**, Prop_unk24*); /* extern */
void func_global_asm_8066C2D0(s32, Prop_unk24*, f32, f32, f32, f32, f32, f32, f32); /* extern */
extern s32 D_global_asm_807F6004;
extern s32 D_global_asm_807FBB68;

s16 func_global_asm_80632860(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, u8 arg10, u8 arg11, Chunk14** arg12) {
    Prop_unk24* temp_s0;
    Chunk14* sp68;
    PropModel54_BC* temp_v0;
    PropModel* temp_v1_2;
    PropModel* temp_v1;
    s32 pad0;
    s32 sp54;
    PropModel54_BC* sp50;
    PropModel54_BC** sp4C;

    sp68 = *arg12;
    func_global_asm_806368F0(&D_global_asm_807F6000[arg0], arg1);
    D_global_asm_807F6000[arg0].unk88 = (s16) D_global_asm_807F6004;
    func_global_asm_806593C8((s32) D_global_asm_807F6000[arg0].unk88, arg0);
    temp_s0 = D_global_asm_807F6000[arg0].unk24;
    sp54 = (s32) temp_s0->unk1C;
    if (D_global_asm_807FBB68 & 0x100) {
        temp_s0->unk0 &= ~0x10;
    }
    func_global_asm_80632F20(arg1, temp_s0);
    if (D_global_asm_807FBB64 & 0x100) {
        temp_s0->unk1E = 2000;
    } else if (D_global_asm_807FBB64 & 0x400000) {
        temp_s0->unk1E = 500;
    }
    func_global_asm_8064F450(&D_global_asm_807F6000[arg0].unk78, temp_s0);
    D_global_asm_807F6000[arg0].unk28.unk14 = 0;
    D_global_asm_807F6000[arg0].unk28.unk15 = 0;
    func_global_asm_8066C2D0(arg0, temp_s0, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    func_global_asm_8066C904((Prop_unk28* ) &D_global_asm_807F6000[arg0].unk28);
    func_global_asm_806338F4(arg0);
    D_global_asm_807F6000[arg0].unk48.unk24 = 0;
    func_global_asm_80633A1C(arg0, temp_s0, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    func_global_asm_806348B4((Prop_unk48* ) &D_global_asm_807F6000[arg0].unk48);
    func_global_asm_806333F8(arg0, temp_s0, arg2, arg3, arg4, arg5, arg6, arg7, arg8, 0);
    func_global_asm_8063373C(arg0, temp_s0, arg2, arg3, arg4, arg5, arg6, arg7, arg8, 0);
    func_global_asm_806330C4(D_global_asm_807F6000[arg0].unk88, temp_s0, arg8);
    if (sp54 == 1) {
        func_global_asm_80636AE8(&D_global_asm_807F6000[arg0]);
    }
    switch (sp54) {
        case 2:
            func_global_asm_8063524C(&D_global_asm_807F6000[arg0], arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
            func_global_asm_806349FC(temp_s0, &D_global_asm_807F6000[arg0], sp54);
            temp_v1 = D_global_asm_807F6000[arg0].model_pointer;
            sp4C = &temp_v1->unk54;
            temp_v1->unk4C = D_global_asm_807F6004;
            temp_v1->unk4E = arg10;
            temp_v1->unk5B = arg11;
            temp_v1->unk58 = temp_s0->unk1E;
            temp_v1->unk5A = temp_s0->unk1D;
            temp_v1->unk5C = func_global_asm_80632F74(arg2, arg3, arg4);
            break;
        case 1:
            temp_v1_2 = D_global_asm_807F6000[arg0].model_pointer;
            temp_v1_2->unk0[0] = arg2;
            temp_v1_2->unk0[1] = arg3;
            temp_v1_2->unk0[2] = arg4;
            temp_v1_2->unk0[3] = arg8;
            temp_v1_2->unk10[0] = arg5;
            temp_v1_2->unk10[1] = arg6;
            temp_v1_2->unk10[2] = arg7;
            temp_v1_2->unk10[3] = arg9;
            temp_v1_2->unkB6 = D_global_asm_807F6004;
            temp_v1_2->unkC0 = temp_s0->unk1E;
            temp_v1_2->unkC2 = temp_s0->unk1D;
            temp_v1_2->unkC3 = arg11;
            temp_v1_2->unkC4 = func_global_asm_80632F74(arg2, arg3, arg4);
            temp_v1_2->unkC5 = 0;
            func_global_asm_80632E10(arg1, &temp_v1_2->unkC5);
            func_global_asm_806349FC(temp_s0, &D_global_asm_807F6000[arg0], sp54);
            sp4C = &temp_v1_2->unkBC;
            break;
    }
    func_global_asm_80636D38(&D_global_asm_807F6000[arg0], 0, 0);
    if (sp54 == 2) {
        func_global_asm_8063495C(temp_s0, &D_global_asm_807F6000[arg0]);
    }
    D_global_asm_807F6000[arg0].object_type = arg1;
    D_global_asm_807F6000[arg0].unk86 = sp54;
    D_global_asm_807F6000[arg0].unk7C = NULL;
    if (temp_s0->unk28 != -1) {
        temp_v0 = malloc(0x38);
        sp50 = temp_v0;
        *sp4C = temp_v0;
        temp_v0->unk34 = 0;
        temp_v0->unk4 = 1.0f;
        temp_v0->unkC = temp_s0->unk2E;
        temp_v0->unkE = temp_s0->unk30;
        temp_v0->unkA = temp_s0->unk34;
        temp_v0->unkB = temp_s0->unk35;
        temp_v0->unk8 = temp_s0->unk32;
        temp_v0->unk9 = temp_s0->unk33;
        temp_v0->unk24 = temp_s0->unk2A;
        temp_v0->unk28 = temp_s0->unk2C;
        temp_v0->unk2A = (temp_s0->unk36 * 0xA);
        temp_v0->unk2C = (temp_s0->unk37 * 0xA);
        temp_v0->unk2E = temp_s0->unk38;
        temp_v0->unk30 = temp_s0->unk39;
        sp50->unk0 = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, temp_s0->unk28, 1U, 0U);
        func_global_asm_80632FCC(arg0, 0U);
    }
    *arg12 = func_global_asm_806303C4(sp68, sp54, D_global_asm_807F6000[arg0].model_pointer, arg2, arg3, arg4, (s16) (s32) temp_s0->unk1E, (s16) D_global_asm_807F6004, 0U, 0, 0U);
    D_global_asm_807F6004++;
    return D_global_asm_807F6004 - 1;
}

typedef struct {
    u16 unk0; // Map
    u16 unk2;
} Struct80747D50;

extern Struct80747D50 D_global_asm_80747D50[];

void func_global_asm_80632E10(s16 arg0, u8 *arg1) {
    s32 i = 0;
    s32 max = 8;
    Maps map;
    Struct80747D50 *temp;

    map = current_map;temp = D_global_asm_80747D50; // Unreal...

    while (i < max) {
        if (temp->unk0 == map && temp->unk2 == arg0) {
            *arg1 |= 1;
            return;
        } else {
            i++;
            temp++;
        }
    }
}

void func_global_asm_80632E74(s16 arg0, s16 arg1, u8 *arg2) {
    switch (func_global_asm_80731654(arg0, arg1)) {
        case 2:
            *arg2 |= 8;
            break;
        case 5:
            *arg2 |= 4;
            break;
        case 6:
            *arg2 |= 1;
            break;
        case 3:
            *arg2 |= 2;
            break;
        case 4:
            *arg2 |= 0x10;
            break;
    }
    return;
}

typedef struct {
    u16 unk0; // Map
    u16 unk2;
    u16 unk4;
} Struct80747D30;

extern Struct80747D30 D_global_asm_80747D30[];

typedef struct {
    u8 unk0[0x1E - 0x0];
    s16 unk1E;
} Struct80632F20;

void func_global_asm_80632F20(s32 arg0, Prop_unk24 *arg1) {
    s32 i;
    s32 max;
    Maps map;
    Struct80747D30 *var_a3;

    max = 5;
    i = 0;map = current_map;var_a3 = &D_global_asm_80747D30; // Cringe...

    while (i < max) {
        if (map == var_a3->unk0 && arg0 == var_a3->unk2) {
            arg1->unk1E = var_a3->unk4;
            return;
        } else {
            i++;
            var_a3++;
        }
    }
}

u8 func_global_asm_80632F74(f32 arg0, f32 arg1, f32 arg2) {
    f32 sp1C;

    sp1C = arg1 + 10.0f;
    if (func_global_asm_80667110(arg0, arg2, &sp1C) != 0) {
        return func_global_asm_80667174();
    }
    return 0xF;
}

void func_global_asm_80632FCC(s16 arg0, u8 arg1) {
    s32 pad[4];
    PropModel *model;
    PropModel54_BC *var_a0_2;
    Prop_unk24 *temp;
    f32 sp28;
    s16 sp26;
    s16 sp24;

    if (arg1 == 1) {
        arg0 = func_global_asm_80659470(arg0);
    }
    sp28 = D_global_asm_807F6000[arg0].y_position + 20.0f;
    if (func_global_asm_80667110(D_global_asm_807F6000[arg0].x_position, D_global_asm_807F6000[arg0].z_position, &sp28) != 0) {
        func_global_asm_80666AC4(&sp26, &sp24);
        temp = D_global_asm_807F6000[arg0].unk24;
        switch (temp->unk1C) {
            case 1:
                model = D_global_asm_807F6000[arg0].model_pointer;
                var_a0_2 = model->unkBC;
                break;
            case 2:
                model = D_global_asm_807F6000[arg0].model_pointer;
                var_a0_2 = model->unk54;
                break;
        }
        if (var_a0_2 != NULL) {
            var_a0_2->unk20 = sp26;
            var_a0_2->unk22 = sp24;
        }
    }
}

typedef struct {
    f32 unk0;
    f32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
} Struct806330C4_Inner; // size 0x14

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16; // inner element count ?
    u8 unk17;
    Struct806330C4_Inner inner[8];
} Struct806330C4_Entry; // size 0xB8

typedef struct {
    s32 count;
    Struct806330C4_Entry entries[1];
} Struct806330C4_Anim; // name is a guess, might not be animation related

void func_global_asm_806330C4(s16 arg0, Prop_unk24 *arg1, f32 arg2) {
    s32 count;
    Struct806330C4_Entry *entries;
    s32 i;
    s32 j;
    f32 spC4;
    f32 spC0;
    f32 spBC;
    f32 spB8;
    f32 spB4;
    f32 spB0;
    f32 var_f20;

    count = ((Struct806330C4_Anim *) ((u8 *) arg1 + *(s32 *) ((u8 *) arg1 + 0x5C)))->count;
    entries = ((Struct806330C4_Anim *) ((u8 *) arg1 + *(s32 *) ((u8 *) arg1 + 0x5C)))->entries;
    for (i = 1; i <= count; i++) {
        var_f20 = 0.0f;

        for (j = 0; j < entries[i - 1].unk16; j++) {
            func_global_asm_806335B0(arg0, 1, entries[i - 1].inner[j].unk10, &spC0, &spB8, &spB0);
            func_global_asm_806335B0(arg0, 1, entries[i - 1].inner[j].unk11, &spC4, &spBC, &spB4);

            var_f20 += sqrtf(SQ(spB0 - spB4) + (SQ(spC0 - spC4) + SQ(spB8 - spBC)));
        }

        func_global_asm_8072EE7C(arg0, 1, i, 1, entries[i - 1].unk16, 0.0f, var_f20, entries[i - 1].unk0 * arg2,
                                 entries[i - 1].unkC * arg2, entries[i - 1].unk10 * arg2, entries[i - 1].unk10 * arg2,
                                 entries[i - 1].unk14, entries[i - 1].unk4, entries[i - 1].unk8, entries[i - 1].unk15);

        for (j = 0; j < entries[i - 1].unk16; j++) {
            func_global_asm_806335B0(arg0, 1, entries[i - 1].inner[j].unk10, &spC0, &spB8, &spB0);
            func_global_asm_806335B0(arg0, 1, entries[i - 1].inner[j].unk11, &spC4, &spBC, &spB4);
            func_global_asm_8072EF7C(
                arg0, i, j, entries[i - 1].inner[j].unk10, entries[i - 1].inner[j].unk11,
                sqrtf(SQ(spB0 - spB4) + (SQ(spC0 - spC4) + SQ(spB8 - spBC))), entries[i - 1].inner[j].unk0 * arg2,
                entries[i - 1].inner[j].unk4 * arg2, entries[i - 1].inner[j].unk12, entries[i - 1].inner[j].unk8,
                entries[i - 1].inner[j].unkC, entries[i - 1].inner[j].unkA, entries[i - 1].inner[j].unkE);
        }
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s8 bone;
    s8 unk7;
} Struct806333F8_entry;

void func_global_asm_806333F8(s32 arg0, Prop_unk24 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, u8 arg9) {
    GlobalASMStruct83 *node;
    GlobalASMStruct83 **tail;
    Struct806333F8_entry *entry;
    f32 mtx[4][4];
    s32 count;

    node = NULL;
    tail = &D_global_asm_807F6000[arg0].unk70;
    if (arg9 == 0) {
        *tail = NULL;
    }
    count = *(s32 *)(arg1->unk54 + (u8 *)arg1);
    entry = (Struct806333F8_entry *)((s32 *)(arg1->unk54 + (u8 *)arg1) + 1);
    while (count != 0) {
        switch (arg9) {
            case 0:
                node = malloc(sizeof(GlobalASMStruct83));
                *tail = node;
                tail = &node->next;
                node->next = NULL;
                break;
            case 1:
                if (node == NULL) {
                    node = *tail;
                } else {
                    node = node->next;
                }
                break;
        }
        func_global_asm_8066C610(arg0, entry->bone, mtx);
        guMtxXFMF(mtx, entry->x, entry->y, entry->z, (f32 *)&node->unk0, (f32 *)&node->unk4, (f32 *)&node->unk8);
        count--;
        entry++;
    }
}

void func_global_asm_80633570(GlobalASMStruct83 *arg0) {
    GlobalASMStruct83 *next;

    while (arg0 != NULL) {
        next = arg0->next;
        free(arg0);
        arg0 = next;
    }
}

void func_global_asm_806335B0(s32 arg0, u8 arg1, s32 boneIndex, f32 *x, f32 *y, f32 *z) {
    s32 var_v0;
    Prop_unk74 *var_v1;

    if (arg1 == 1) {
        arg0 = func_global_asm_80659470(arg0);
    }
    var_v1 = D_global_asm_807F6000[arg0].unk74;
    var_v0 = boneIndex - 1;
    while (var_v1 != 0 && var_v0 != 0) {
        var_v1 = var_v1->next;
        var_v0 -= 1;
    }
    if (var_v1 != 0) {
        *x = var_v1->unk0;
        *y = var_v1->unk4;
        *z = var_v1->unk8;
    } else {
        *z = 0.0f;
        *y = 0.0f;
        *x = 0.0f;
    }
}

// Matrix stuff
Mtx *func_global_asm_8063367C(s32 arg0, u8 arg1, s32 boneIndex) {
    Prop_unk24 *model;
    f32 mtx[4][4];
    Mtx *m;
    Struct806333F8_entry *entry;

    if (arg1 == 1) {
        arg0 = func_global_asm_80659470(arg0);
    }
    model = D_global_asm_807F6000[arg0].unk24;
    entry = (Struct806333F8_entry *)((s32 *)(model->unk58 + (u8 *)model) + 1);
    boneIndex--;
    while (entry != NULL && boneIndex != 0) {
        entry++;
        boneIndex--;
    }
    func_global_asm_8066C610(arg0, entry->bone, mtx);
    m = malloc(sizeof(Mtx));
    guMtxF2L(mtx, m);
    return m;
}

// Matrix stuff
void func_global_asm_8063373C(s32 arg0, Prop_unk24 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, u8 arg9) {
    Prop_unk74 *node;
    Prop_unk74 **tail;
    Struct806333F8_entry *entry;
    f32 mtx[4][4];
    s32 count;
    s32 pad[16];

    node = NULL;
    tail = &D_global_asm_807F6000[arg0].unk74;
    if (arg9 == 0) {
        *tail = NULL;
    }
    count = *(s32 *)(arg1->unk58 + (u8 *)arg1);
    entry = (Struct806333F8_entry *)((s32 *)(arg1->unk58 + (u8 *)arg1) + 1);
    while (count != 0) {
        switch (arg9) {
            case 0:
                node = malloc(sizeof(Prop_unk74));
                *tail = node;
                tail = &node->next;
                node->next = NULL;
                break;
            case 1:
                if (node == NULL) {
                    node = *tail;
                } else {
                    node = node->next;
                }
                break;
        }
        func_global_asm_8066C610(arg0, entry->bone, mtx);
        guMtxXFMF(mtx, entry->x, entry->y, entry->z, &node->unk0, &node->unk4, &node->unk8);
        count--;
        entry++;
    }
}

void func_global_asm_806338B4(Prop_unk74 *current) {
    Prop_unk74 *next;

    if (current != NULL) {
        do {
            next = current->next;
            free(current);
            current = next;
        } while (next != NULL);
    }
}

void func_global_asm_806338F4(s32 arg0) {
    Prop_unk48 *temp_v0;
    u8 i;

    temp_v0 = &D_global_asm_807F6000[arg0].unk48;
    for (i = 0; i < 2; i++) {
        temp_v0->unk25[i] = 0xFF;
    }
    temp_v0->unk24 = 0;
}

void func_global_asm_8063393C(s32 arg0, u8 arg1, u8 arg2, u8 arg3) {
    s32 i;
    u8 var_t0;
    u8 var_a1;
    u8 *temp_a2;

    i = 0;
    var_t0 = FALSE;
    if (arg1 == 1) {
        arg0 = func_global_asm_80659470(arg0);
    }
    temp_a2 = &D_global_asm_807F6000[arg0].unk48.unk25[i];
    if (arg3) {
        var_a1 = arg2;
    } else {
        var_a1 = 0xFF;
    }
    while (i < 2 && !var_t0) {
        if (var_a1 == temp_a2[i]) {
            var_t0 = TRUE;
        } else {
            i++;
        }
    }
    if (arg3) {
        temp_a2[i] = 0xFF;
    } else {
        temp_a2[i] = arg2;
    }
}

#if 1 // NMDRAFT func_global_asm_80633A1C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_80633A1C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_8066C7F4(void *, s32, f32 (*)[4]); /* extern */

void func_global_asm_80633A1C(s32 arg0, Prop_unk24 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8) {
    s32 sp17C;
    s32 sp64;
    void *sp60;
    Prop_sub48 *temp_s6_26;
    Prop_unk48 *var_s0_90;
    Prop_unk78 *temp_a2_21;
    Struct80634768 *var_s1_89;
    s32 temp_t1_55;
    s32 var_s2_144;
    s8 temp_v0_149;
    s8 var_s7_24;

    temp_a2_21 = D_global_asm_807F6000[arg0].unk78;
    var_s7_24 = -1;
    temp_s6_26 = &D_global_asm_807F6000[arg0].unk48;
    if (temp_a2_21 != NULL) {
        sp64 = *(temp_a2_21 + (D_global_asm_807444FC * 4));
    } else {
        sp64 = 0;
    }
    sp60 = arg1->unk60 + arg1;
    if (arg1->unk0 & 4) {
        temp_s6_26->unk24 |= 2;
    } else {
        temp_s6_26->unk24 &= 0xFFFD;
    }
    temp_t1_55 = *(arg1->unk50 + arg1);
    sp17C = temp_t1_55;
    if (temp_t1_55 == 0) {
        temp_s6_26->unk0 = NULL;
        temp_s6_26->unk4 = 0;
        temp_s6_26->unk24 |= 1;
        temp_s6_26->unk8 = (s32) object_timer;
        return;
    }
    if (!(temp_s6_26->unk24 & 1)) {
        temp_s6_26->unk0 = malloc(sp17C * 0x28);
    }
    temp_s6_26->unk24 |= 4;
    var_s1_89 = arg1->unk50 + arg1 + 0x10;
    var_s0_90 = temp_s6_26->unk0;
    guScaleF((f32 (*)[4]) &sp138[0], arg8, arg8, arg8);
    guRotateF((f32 (*)[4]) &spF8[0], arg5, 1.0f, 0.0f, 0.0f);
    guMtxCatF((f32 (*)[4]) &sp138[0], (f32 (*)[4]) &spF8[0], (f32 (*)[4]) &sp138[0]);
    guRotateF((f32 (*)[4]) &spF8[0], arg6, 0.0f, 1.0f, 0.0f);
    guMtxCatF((f32 (*)[4]) &sp138[0], (f32 (*)[4]) &spF8[0], (f32 (*)[4]) &sp138[0]);
    guRotateF((f32 (*)[4]) &spF8[0], arg7, 0.0f, 0.0f, 1.0f);
    guMtxCatF((f32 (*)[4]) &sp138[0], (f32 (*)[4]) &spF8[0], (f32 (*)[4]) &sp138[0]);
    guTranslateF((f32 (*)[4]) &spF8[0], arg2, arg3, arg4);
    guMtxCatF((f32 (*)[4]) &sp138[0], (f32 (*)[4]) &spF8[0], (f32 (*)[4]) &sp138[0]);
    func_global_asm_80633DC0((f32 (*)[4]) &sp138[0], arg1->unk50 + arg1 + 4, (Struct80633DC0_arg2 *) temp_s6_26);
    var_s2_144 = 0;
    if (sp17C > 0) {
        do {
            temp_v0_149 = var_s1_89->unk13;
            if (temp_v0_149 == -1) {
                if (func_global_asm_80634768(var_s1_89, (Struct80634768_arg1 *) var_s0_90, (f32 (*)[4]) &sp138[0]) != 0) {
                    goto block_19;
                }
            } else {
                if (var_s7_24 != temp_v0_149) {
                    func_global_asm_8066C7F4((temp_v0_149 << 5) + sp60, sp64, (f32 (*)[4]) &spB8[0]);
                    guMtxCatF((f32 (*)[4]) &spB8[0], (f32 (*)[4]) &sp138[0], (f32 (*)[4]) &sp78[0]);
                    var_s7_24 = var_s1_89->unk13;
                }
                if (func_global_asm_80634768(var_s1_89, (Struct80634768_arg1 *) var_s0_90, (f32 (*)[4]) &sp78[0]) != 0) {
                    func_global_asm_80633D30((f32 *) var_s0_90, (f32 *) &temp_s6_26->unkC);
block_19:
                    var_s0_90 += 0x28;
                }
            }
            var_s2_144 += 1;
            var_s1_89 += 0x18;
        } while (var_s2_144 != sp17C);
    }
    temp_s6_26->unk4 = (s32) var_s0_90;
    temp_s6_26->unk24 |= 1;
    temp_s6_26->unk8 = (s32) object_timer;
}
#endif

void func_global_asm_80633D30(f32 *arg0, f32 *arg1) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (arg0[i] < arg1[0]) {
            arg1[0] = arg0[i];
        }
        if (arg0[i + 6] < arg1[2]) {
            arg1[2] = arg0[i + 6];
        }
        if (arg1[3] < arg0[i + 0]) {
            arg1[3] = arg0[i + 0];
        }
        if (arg1[5] < arg0[i + 6]) {
            arg1[5] = arg0[i + 6];
        }
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct80633DC0_arg1;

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
} Struct80633DC0_arg2;

void func_global_asm_80633DC0(f32 (*arg0)[4], Struct80633DC0_arg1 *arg1, Struct80633DC0_arg2 *arg2) {
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    guMtxXFMF(arg0, arg1->unk0, arg1->unk2, arg1->unk4, &sp3C, &sp38, &sp34);
    arg2->unkC = sp3C;
    arg2->unk10 = sp38;
    arg2->unk14 = sp34;
    arg2->unk18 = sp3C;
    arg2->unk1C = sp38;
    arg2->unk20 = sp34;
    guMtxXFMF(arg0, arg1->unk6, arg1->unk2, arg1->unk4, &sp3C, &sp38, &sp34);
    arg2->unkC = MIN(arg2->unkC, sp3C);
    arg2->unk10 = MIN(arg2->unk10, sp38);
    arg2->unk14 = MIN(arg2->unk14, sp34);
    arg2->unk18 = MAX(arg2->unk18, sp3C);
    arg2->unk1C = MAX(arg2->unk1C, sp38);
    arg2->unk20 = MAX(arg2->unk20, sp34);
    guMtxXFMF(arg0, arg1->unk0, arg1->unk2, arg1->unkA, &sp3C, &sp38, &sp34);
    arg2->unkC = MIN(arg2->unkC, sp3C);
    arg2->unk10 = MIN(arg2->unk10, sp38);
    arg2->unk14 = MIN(arg2->unk14, sp34);
    arg2->unk18 = MAX(arg2->unk18, sp3C);
    arg2->unk1C = MAX(arg2->unk1C, sp38);
    arg2->unk20 = MAX(arg2->unk20, sp34);
    guMtxXFMF(arg0, arg1->unk6, arg1->unk2, arg1->unkA, &sp3C, &sp38, &sp34);
    arg2->unkC = MIN(arg2->unkC, sp3C);
    arg2->unk10 = MIN(arg2->unk10, sp38);
    arg2->unk14 = MIN(arg2->unk14, sp34);
    arg2->unk18 = MAX(arg2->unk18, sp3C);
    arg2->unk1C = MAX(arg2->unk1C, sp38);
    arg2->unk20 = MAX(arg2->unk20, sp34);
    guMtxXFMF(arg0, arg1->unk0, arg1->unk8, arg1->unk4, &sp3C, &sp38, &sp34);
    arg2->unkC = MIN(arg2->unkC, sp3C);
    arg2->unk10 = MIN(arg2->unk10, sp38);
    arg2->unk14 = MIN(arg2->unk14, sp34);
    arg2->unk18 = MAX(arg2->unk18, sp3C);
    arg2->unk1C = MAX(arg2->unk1C, sp38);
    arg2->unk20 = MAX(arg2->unk20, sp34);
    guMtxXFMF(arg0, arg1->unk6, arg1->unk8, arg1->unk4, &sp3C, &sp38, &sp34);
    arg2->unkC = MIN(arg2->unkC, sp3C);
    arg2->unk10 = MIN(arg2->unk10, sp38);
    arg2->unk14 = MIN(arg2->unk14, sp34);
    arg2->unk18 = MAX(arg2->unk18, sp3C);
    arg2->unk1C = MAX(arg2->unk1C, sp38);
    arg2->unk20 = MAX(arg2->unk20, sp34);
    guMtxXFMF(arg0, arg1->unk0, arg1->unk8, arg1->unkA, &sp3C, &sp38, &sp34);
    arg2->unkC = MIN(arg2->unkC, sp3C);
    arg2->unk10 = MIN(arg2->unk10, sp38);
    arg2->unk14 = MIN(arg2->unk14, sp34);
    arg2->unk18 = MAX(arg2->unk18, sp3C);
    arg2->unk1C = MAX(arg2->unk1C, sp38);
    arg2->unk20 = MAX(arg2->unk20, sp34);
    guMtxXFMF(arg0, arg1->unk6, arg1->unk8, arg1->unkA, &sp3C, &sp38, &sp34);
    arg2->unkC = MIN(arg2->unkC, sp3C);
    arg2->unk10 = MIN(arg2->unk10, sp38);
    arg2->unk14 = MIN(arg2->unk14, sp34);
    arg2->unk18 = MAX(arg2->unk18, sp3C);
    arg2->unk1C = MAX(arg2->unk1C, sp38);
    arg2->unk20 = MAX(arg2->unk20, sp34);
}

typedef struct {
    s16 unk0; // X1
    s16 unk2; // Y1
    s16 unk4; // Z1
    s16 unk6; // X2
    s16 unk8; // Y2
    s16 unkA; // Z2
    s16 unkC; // X3
    s16 unkE; // Y3
    s16 unk10; // Z3
    u8 unk12;
    s8 unk13;
    u8 unk14;
    u8 unk15;
} Struct80634768;

typedef struct {
    f32 unk0; // X1
    f32 unk4; // Y1
    f32 unk8; // Z1
    f32 unkC; // X2
    f32 unk10; // Y2
    f32 unk14; // Z2
    f32 unk18; // X3
    f32 unk1C; // Y3
    f32 unk20; // Z3
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
} Struct80634768_arg1;

s32 func_global_asm_80634768(Struct80634768 *arg0, Struct80634768_arg1 *arg1, f32 (*arg2)[4]) {
    guMtxXFMF(arg2, arg0->unk0, arg0->unk2, arg0->unk4, &arg1->unk0, &arg1->unkC, &arg1->unk18);
    guMtxXFMF(arg2, arg0->unk6, arg0->unk8, arg0->unkA, &arg1->unk4, &arg1->unk10, &arg1->unk1C);
    guMtxXFMF(arg2, arg0->unkC, arg0->unkE, arg0->unk10, &arg1->unk8, &arg1->unk14, &arg1->unk20);
    arg1->unk24 = arg0->unk12;
    arg1->unk25 = arg0->unk14;
    arg1->unk26 = arg0->unk13;
    arg1->unk27 = arg0->unk15;
    return 1;
}

void func_global_asm_806348B4(Prop_unk48 *arg0) {
    void *temp_a2 = arg0->unk0;

    if (temp_a2 != NULL) {
        if (arg0->unk24 & 1) {
            free(temp_a2);
        }
    }
    arg0->unk24 &= 0xFFFE;
}

void func_global_asm_80633A1C(s32 arg0, Prop_unk24 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8);

void func_global_asm_80634908(s32 arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8) {
    func_global_asm_80633A1C(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
}

void func_global_asm_8063495C(Prop_unk24 *arg0, Prop *arg1) {
    PropModel50_B8 *var_v0;
    s16 *var_t0;
    s32 count;
    s32 target;
    s32 found;
    s32 i;

    var_v0 = arg1->model_pointer->unk50;
    if (var_v0 != NULL) {
        do {
            target = var_v0->unk5C;
            count = *(s32 *) (arg0->unk70 + ((u8 *) arg0));
            var_t0 = (s16 *) ((s32 *) (arg0->unk70 + ((u8 *) arg0)) + 1);
            found = FALSE;
            i = 0;
            if (count != 0) {
                do {
                    if (target == (*var_t0)) {
                        found = TRUE;
                    } else {
                        count -= 1;
                        var_t0 += 0x18;
                        i += 1;
                    }
                } while ((count != 0) && (found == 0));
            }
            if (found != FALSE) {
                var_v0->unk44 = (s32) arg1->model_pointer->unk24[i];
            } else {
                var_v0->unk44 = 0;
            }
            var_v0 = var_v0->next;
        } while (var_v0 != NULL);
    }
}

// Init for PropModel50_B8
#if 1 // NMDRAFT func_global_asm_806349FC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_806349FC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_806349FC(Prop_unk24 *arg0, Prop *arg1, s32 arg2) {
    s32 sp74;
    PropModel *sp5C;
    u32 sp58;
    u32 sp54;
    Gfx **temp_v0_75;
    Gfx **var_a0_88;
    Gfx **var_s7_24;
    PropModel *temp_v0_31;
    s32 *temp_v0_16;
    s32 temp_t3_87;
    s32 temp_t7_95;
    s32 temp_v0_38;
    s32 temp_v0_48;
    s32 var_s0_76;
    s32 var_s4_70;
    u32 temp_v0_35;
    u32 temp_v0_45;
    void *var_s2_18;
    void *var_v1_81;

    temp_v0_16 = arg0->unk6C + arg0;
    var_s2_18 = temp_v0_16 + 4;
    sp74 = *temp_v0_16;
    if (arg2 != 1) {
        if (arg2 != 2) {
            var_s7_24 = sp60;
        } else {
            var_s7_24 = (Gfx **) &arg1->model_pointer->unk50;
        }
    } else {
        temp_v0_31 = arg1->model_pointer;
        var_s7_24 = (Gfx **) &temp_v0_31->unkB8;
        if (sp74 != 0) {
            temp_v0_35 = func_global_asm_80635214((Gfx *) temp_v0_31->unkA0[0]);
            temp_v0_38 = malloc(temp_v0_35);
            temp_v0_31->unkA0[1] = temp_v0_38;
            memcpy((void *) temp_v0_38, (void *) temp_v0_31->unkA0[0], temp_v0_35);
            temp_v0_45 = func_global_asm_80635214((Gfx *) temp_v0_31->unkA0[2]);
            temp_v0_48 = malloc(temp_v0_45);
            temp_v0_31->unkA0[3] = temp_v0_48;
            memcpy((void *) temp_v0_48, (void *) temp_v0_31->unkA0[2], temp_v0_45);
            sp5C = temp_v0_31;
            sp54 = temp_v0_45;
            sp58 = temp_v0_35;
        }
    }
    var_s4_70 = 0;
    if (sp74 > 0) {
        do {
            var_s0_76 = 0;
            temp_v0_75 = malloc(0xD8U);
            M2C_FIELD(temp_v0_75, s8 *, 0x48) = 1;
            M2C_FIELD(temp_v0_75, s8 *, 0x49) = 0;
            var_v1_81 = var_s2_18;
            M2C_FIELD(temp_v0_75, s8 *, 0x4A) = (s8) M2C_FIELD(var_s2_18, s32 *, 4);
            M2C_FIELD(temp_v0_75, s32 *, 0x50) = 0;
            M2C_FIELD(temp_v0_75, s32 *, 0x54) = 0;
            M2C_FIELD(temp_v0_75, s32 *, 0x4C) = (s32) M2C_FIELD(var_s2_18, s32 *, 8);
            temp_t3_87 = M2C_FIELD(var_s2_18, s32 *, 0xC);
            var_a0_88 = temp_v0_75;
            M2C_FIELD(temp_v0_75, s32 *, 0x58) = temp_t3_87;
            M2C_FIELD(temp_v0_75, s32 *, 0x5C) = (s32) M2C_FIELD(var_s2_18, s32 *, 0);
            if ((temp_t3_87 - 1) > 0) {
                do {
                    temp_t7_95 = M2C_FIELD(var_v1_81, s32 *, 0x10);
                    var_s0_76 += 1;
                    var_v1_81 += 4;
                    M2C_FIELD(var_a0_88, s32 *, 0x60) = temp_t7_95;
                    var_a0_88 += 4;
                } while (var_s0_76 < (M2C_FIELD(temp_v0_75, s32 *, 0x58) - 1));
            }
            M2C_FIELD(temp_v0_75, s8 *, 0xD0) = (s8) M2C_FIELD(var_s2_18, s32 *, 0x80);
            if (D_global_asm_807FBB64 & 0x02000000) {
                M2C_FIELD(temp_v0_75, s8 *, 0xD0) = 0;
            }
            M2C_FIELD(temp_v0_75, s32 *, 0x3C) = 0;
            M2C_FIELD(temp_v0_75, s32 *, 0x40) = 0;
            M2C_FIELD(temp_v0_75, s16 *, 0x34) = 0;
            M2C_FIELD(temp_v0_75, s16 *, 0x36) = 0;
            M2C_FIELD(temp_v0_75, s16 *, 0x38) = 0;
            M2C_FIELD(temp_v0_75, s16 *, 0x3A) = 0;
            M2C_FIELD(temp_v0_75, s32 *, 0x30) = -1;
            if (arg2 == 1) {
                func_global_asm_80635114(sp5C->unkA0[0], (s32) sp58, M2C_FIELD(var_s2_18, s32 *, 0), M2C_FIELD(var_s2_18, s32 *, 4), temp_v0_75, temp_v0_75 + 4, temp_v0_75 + 8);
                func_global_asm_80635114(sp5C->unkA0[1], (s32) sp58, M2C_FIELD(var_s2_18, s32 *, 0), M2C_FIELD(var_s2_18, s32 *, 4), temp_v0_75 + 0xC, temp_v0_75 + 0x10, temp_v0_75 + 0x14);
                func_global_asm_80635114(sp5C->unkA0[2], (s32) sp54, M2C_FIELD(var_s2_18, s32 *, 0), M2C_FIELD(var_s2_18, s32 *, 4), temp_v0_75 + 0x18, temp_v0_75 + 0x1C, temp_v0_75 + 0x20);
                func_global_asm_80635114(sp5C->unkA0[3], (s32) sp54, M2C_FIELD(var_s2_18, s32 *, 0), M2C_FIELD(var_s2_18, s32 *, 4), temp_v0_75 + 0x24, temp_v0_75 + 0x28, temp_v0_75 + 0x2C);
            }
            *var_s7_24 = (Gfx *) temp_v0_75;
            var_s4_70 += 1;
            var_s7_24 = temp_v0_75 + 0xD4;
            var_s2_18 += 0x84;
        } while (var_s4_70 != sp74);
    }
    *var_s7_24 = NULL;
}
#endif

void func_global_asm_80634CC8(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    func_global_asm_80634D64(arg0, arg1, arg2, arg3, &arg2, &arg3, 0);
}

void func_global_asm_80634D14(s32 arg0, s16 arg1, s32 arg2, s32 arg3) {
    s16 temp2;
    s16 temp;
    func_global_asm_80634D64(arg0, arg1, temp2, temp, arg2, arg3, 1);
}

void func_global_asm_80634D64(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5, u8 arg6) {
    s32 propIndex = func_global_asm_80659470(arg0);
    PropModel *model = D_global_asm_807F6000[propIndex].model_pointer;

    switch (D_global_asm_807F6000[propIndex].unk86) {
        case 2:
            func_global_asm_80634E10(model->unk50, arg1, arg2, arg3, arg4, arg5, arg6);
            break;
        case 1:
            func_global_asm_80634E10(model->unkB8, arg1, arg2, arg3, arg4, arg5, arg6);
            break;
    }
}

void func_global_asm_80634E10(PropModel50_B8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 *arg4, s16 *arg5, u8 arg6) {
    // TODO: Better match for arg1--, this syntax is weird
    arg1--;
    while (arg0 && arg1) {
        arg1--;
        arg0 = arg0->next;
    }
    if (arg0) {
        if (arg6) {
            *arg4 = arg0->unk38;
            *arg5 = arg0->unk3A;
        } else {
            arg0->unk38 = arg2;
            arg0->unk3A = arg3;
        }
    }
}

void func_global_asm_80634EA4(s32 arg0, s16 arg1, u8 arg2) {
    func_global_asm_80634F14(arg0, arg1, arg2, &arg2, 0);
}

void func_global_asm_80634EDC(s32 arg0, s16 arg1, u8 *arg2) {
    u8 temp;
    func_global_asm_80634F14(arg0, arg1, temp, arg2, 1);
}

void func_global_asm_80634F14(s32 arg0, s16 arg1, u8 arg2, u8 *arg3, u8 arg4) {
    s32 propIndex = func_global_asm_80659470(arg0);
    PropModel *model = D_global_asm_807F6000[propIndex].model_pointer;

    switch (D_global_asm_807F6000[propIndex].unk86) {
        case 2:
            func_global_asm_80634FA0(model->unk50, arg1, arg2, arg3, arg4);
            break;
        case 1:
            func_global_asm_80634FA0(model->unkB8, arg1, arg2, arg3, arg4);
            break;
    }
}

void func_global_asm_80634FA0(PropModel50_B8 *arg0, s16 arg1, u8 arg2, u8 *arg3, u8 arg4) {
    // TODO: Better match for arg1--, this syntax is weird
    arg1--;
    while (arg0 && arg1) {
        arg1--;
        arg0 = arg0->next;
    }
    if (arg0) {
        if (arg4) {
            *arg3 = arg0->unk48;
        } else {
            arg0->unk48 = arg2;
        }
    }
}

void func_global_asm_80635018(s32 arg0, s16 arg1, s32 arg2, s32 arg3) {
    s32 propIndex = func_global_asm_80659470(arg0);
    PropModel *model = D_global_asm_807F6000[propIndex].model_pointer;

    switch (D_global_asm_807F6000[propIndex].unk86) {
        case 2:
            func_global_asm_80635098(model->unk50, arg1, arg2, arg3);
            break;
        case 1:
            func_global_asm_80635098(model->unkB8, arg1, arg2, arg3);
            break;
    }
}

void func_global_asm_80635098(PropModel50_B8 *arg0, s16 arg1, s32 arg2, s32 arg3) {
    // TODO: Better match for arg1--, this syntax is weird
    arg1--;
    while (arg0 && arg1) {
        arg1--;
        arg0 = arg0->next;
    }
    if (arg0) {
        if (arg2 != arg0->unk54 || arg3 != arg0->unk50) {
            arg0->unk49 = 1;
        }
        arg0->unk54 = arg2;
        arg0->unk50 = arg3;
    }
}

// Similar to below, loops over DL looking for specific commands (G_SETTIMG (0xFD), G_SETPRIMCOLOR (0xFA))
// Displaylist stuff
void func_global_asm_80635114(Gfx *gfx, s32 len, s32 img, s32 arg3, Gfx **fd1, Gfx **fd2, Gfx **fa) {
    s32 found;
    u32 new_var4;
    u32 new_var2;
    Gfx **new_var;
    *fd1 = 0;
    *fd2 = 0;
    *fa = 0;
    found = FALSE;

    if (len != 0) {
        while (1) {
            len -= 8;
            new_var4 = gfx->words.w0 >> 24;
            if (new_var4 == G_SETTIMG) {
                if (gfx->words.w1 == ((u32) img)) {
                    *fd1 = gfx;
                    found = TRUE;
                }
            }
            gfx++;
            if (found) {
                break;
            }
            if (len == 0) {
                break;
            }
        }
    }

    if (arg3 != 0) {
        found = ((u32) img) * 0;
        if (len != 0) {
            while (1) {
                len -= 8;
                new_var2 = gfx->words.w0 >> 24;
                if (new_var2 == G_SETTIMG) {
                    if (gfx->words.w1 == ((u32) img)) {
                        *fd2 = gfx;
                        found = TRUE;
                    }
                }
                gfx++;
                if (found) {
                    break;
                }
                if (len == 0) {
                    break;
                }
            }
        }
        found = 0;
        if (len != 0) {
            while (1) {
                new_var4 = gfx->words.w0 >> 24;
                len -= 8;
                if (new_var4 == G_SETPRIMCOLOR) {
                    new_var = fa;
                    *new_var = gfx;
                    found = TRUE;
                }
                gfx++;
                if (found) {
                    break;
                }
                if (len == 0) {
                    break;
                }
            }
        }
    }
}

// Appears to find the offset of the first G_ENDDL command in a Display List
s32 func_global_asm_80635214(Gfx *dl) {
    s32 found;
    s32 new_var;
    s32 offset;
    u32 command;

    offset = 0;
    found = FALSE;
    while (!found) {
        offset += 8;
        new_var = dl->words.w0 >> 0x18;
        if (new_var == G_ENDDL) {
            found = TRUE;
        }
        dl++;
    }

    return offset;
}

#if 1 // NMDRAFT func_global_asm_8063524C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_8063524C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8063524C(Prop *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8) {
    PropModel *sp2C;
    void *sp28;
    s16 sp1A;
    PropModel *temp_a1_8;
    Prop_unk24 *temp_v0_7;
    s16 temp_t6_69;
    s16 temp_t9_74;
    s16 var_t1_33;
    s32 temp_t0_44;
    s32 temp_t5_59;
    s32 temp_t9_23;
    s32 var_a2_43;
    s32 var_a3_51;
    s32 var_t4_36;
    void *temp_t3_15;
    void *var_a0_48;
    void *var_t3_34;
    void *var_v1_47;

    temp_v0_7 = arg0->unk24;
    temp_a1_8 = arg0->model_pointer;
    temp_a1_8->unk0[0] = arg1;
    temp_a1_8->unk0[1] = arg2;
    temp_t3_15 = temp_v0_7->unk70 + temp_v0_7 + 4;
    temp_a1_8->unk0[2] = arg3;
    temp_a1_8->unk0[3] = arg7;
    temp_a1_8->unk10[0] = arg8;
    temp_t9_23 = *(temp_v0_7->unk70 + temp_v0_7);
    temp_a1_8->unk20 = (u8) temp_t9_23;
    sp28 = temp_t3_15;
    sp1A = 0;
    sp2C = temp_a1_8;
    var_t1_33 = sp1A;
    var_t3_34 = temp_t3_15;
    var_t4_36 = 0;
    temp_a1_8->unk10[3] = m2c_bits_to_f32(malloc((temp_t9_23 & 0xFF) << 6));
    if ((s32) temp_a1_8->unk20 > 0) {
        do {
            var_a2_43 = 0;
            temp_t0_44 = var_t4_36 * 4;
            M2C_FIELD(temp_a1_8, u8 *, 0x44) = (u8) M2C_FIELD(var_t3_34, u8 *, 0x2C);
            var_v1_47 = var_t3_34;
            var_a0_48 = var_t3_34;
            M2C_FIELD(temp_a1_8, u8 *, 0x45) = (u8) M2C_FIELD(var_t3_34, u8 *, 0x2D);
            var_a3_51 = 0;
            M2C_FIELD(temp_a1_8, u8 *, 0x46) = (u8) M2C_FIELD(var_t3_34, u8 *, 0x2E);
            M2C_FIELD(temp_a1_8, u8 *, 0x47) = (u8) M2C_FIELD(var_t3_34, u8 *, 0x2F);
loop_3:
            temp_t5_59 = (temp_t0_44 + var_a2_43) * 0x10;
            *(M2C_BITWISE(s32, temp_a1_8->unk10[3]) + temp_t5_59) = M2C_FIELD(var_v1_47, s16 *, 4);
            var_a2_43 += 2;
            M2C_FIELD((M2C_BITWISE(s32, temp_a1_8->unk10[3]) + temp_t5_59), s16 *, 2) = (s16) M2C_FIELD(var_v1_47, s16 *, 0xC);
            temp_t6_69 = M2C_FIELD(var_v1_47, s16 *, 0x14);
            var_v1_47 += 4;
            M2C_FIELD((M2C_BITWISE(s32, temp_a1_8->unk10[3]) + temp_t5_59), s16 *, 4) = temp_t6_69;
            temp_t9_74 = M2C_FIELD(var_a0_48, s16 *, 0x1C);
            var_a0_48 += 8;
            M2C_FIELD((M2C_BITWISE(s32, temp_a1_8->unk10[3]) + temp_t5_59), s16 *, 8) = temp_t9_74;
            M2C_FIELD((M2C_BITWISE(s32, temp_a1_8->unk10[3]) + (temp_t0_44 * 0x10) + var_a3_51), s16 *, 0xA) = (s16) M2C_FIELD(var_a0_48, s16 *, 0x16);
            M2C_FIELD((M2C_BITWISE(s32, temp_a1_8->unk10[3]) + temp_t5_59), s16 *, 0x10) = (s16) M2C_FIELD(var_v1_47, s16 *, 2);
            M2C_FIELD((M2C_BITWISE(s32, temp_a1_8->unk10[3]) + temp_t5_59), s16 *, 0x12) = (s16) M2C_FIELD(var_v1_47, s16 *, 0xA);
            M2C_FIELD((M2C_BITWISE(s32, temp_a1_8->unk10[3]) + temp_t5_59), s16 *, 0x14) = (s16) M2C_FIELD(var_v1_47, s16 *, 0x12);
            M2C_FIELD((M2C_BITWISE(s32, temp_a1_8->unk10[3]) + temp_t5_59), s16 *, 0x18) = (s16) M2C_FIELD(var_a0_48, s16 *, 0x18);
            M2C_FIELD((M2C_BITWISE(s32, temp_a1_8->unk10[3]) + (temp_t0_44 * 0x10) + var_a3_51), s16 *, 0x1A) = (s16) M2C_FIELD(var_a0_48, s16 *, 0x1A);
            var_a3_51 += 0x20;
            var_t1_33 = var_t1_33 + M2C_FIELD(var_v1_47, s16 *, 8) + M2C_FIELD(var_v1_47, s16 *, 0xA);
            if (var_a2_43 != 4) {
                goto loop_3;
            }
            var_t4_36 += 1;
            var_t3_34 += 0x30;
        } while (var_t4_36 < (s32) temp_a1_8->unk20);
    }
    temp_a1_8->unk48 = (s16) (var_t1_33 / (s32) (temp_a1_8->unk20 * 4));
}
#endif

typedef struct {
    s32 unk0; // TODO: proper members
} Struct80635548_unk24;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    Struct80635548_unk24 *unk24[1]; // TODO: How many?
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    void *unk34[1]; // TODO: How many?
} Struct80635548;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct80635468_arg0_elem;

typedef struct {
    char pad[0x20];
    u8 unk20;
    char pad21[3];
    void *unk24[1];
    char pad28[0xC];
    void *unk34[1];
} Struct80635468_arg1;

// I think arg0 is Prop_unk24, but it might not be.
void func_global_asm_80635468(Prop_unk24 *arg0, Struct80635468_arg1 *arg1) {
    s16 temp_a1;
    s32 i;
    u8 var_v0;
    Struct80635468_arg0_elem *var_s2;

    var_s2 = (Struct80635468_arg0_elem *) ((arg0->unk70 + ((u8 *) arg0)) + 4);
    if ((*((s32 *) (arg0->unk6C + ((u8 *) arg0)))) != 0) {
        var_v0 = TABLE_07_TEXTURES_UNCOMPRESSED;
    } else {
        var_v0 = TABLE_25_TEXTURES_GEOMETRY;
    }
    for (i = 0; i < arg1->unk20; i++) {
        arg1->unk24[i] = getPointerTableFile(var_v0, var_s2->unk0, 1, 0);
        temp_a1 = var_s2->unk2;
        if (temp_a1 != ((-1) & 0xFFFFFFFFu)) {
            arg1->unk34[i] = getPointerTableFile(var_v0, temp_a1, 1, 0);
        } else {
            arg1->unk34[i] = NULL;
        }
        var_s2 = (Struct80635468_arg0_elem *) (((u8 *) var_s2) + 0x30);
    }
}

void func_global_asm_80635548(s32 arg0, Struct80635548 *arg1) {
    s32 i;

    for (i = 0; i < arg1->unk20; i++) {
        arg1->unk24[i] = 0;
        arg1->unk34[i] = 0;
    }
}

extern s32 D_global_asm_80747D70;

void func_global_asm_80635588(void) {
    s32 temp_s1;
    s32 i;

    temp_s1 = D_global_asm_80747D70;
    for (i = 0; i < temp_s1; i++) {
        func_global_asm_806355DC(0, 0);
    }
    func_global_asm_80659350();
}

void func_global_asm_8063DE68(void*);

void func_global_asm_8066C904(Prop_unk28 *arg0);

void func_global_asm_806355DC(s32 arg0, u8 arg1) {
    s16 sp36;
    s16 sp34;
    u8 sp33;

    if (arg1 == 1) {
        arg0 = func_global_asm_80659470(arg0);
    }
    func_global_asm_8062D2AC(D_global_asm_807F6000[arg0].model_pointer, &sp34, 0);
    func_global_asm_80630588(0, D_global_asm_807F6000[arg0].model_pointer, 2, &sp33);
    func_global_asm_8066C904(&D_global_asm_807F6000[arg0].unk28);
    func_global_asm_806348B4(&D_global_asm_807F6000[arg0].unk48);
    func_global_asm_80633570(D_global_asm_807F6000[arg0].unk70);
    func_global_asm_806338B4(D_global_asm_807F6000[arg0].unk74);
    func_global_asm_8064F804(D_global_asm_807F6000[arg0].unk78);
    func_global_asm_80636074(&D_global_asm_807F6000[arg0]);
    if (D_global_asm_807F6000[arg0].unk7C != NULL) {
        func_global_asm_8063DE68(D_global_asm_807F6000[arg0].unk7C);
    }
    D_global_asm_807F6240[D_global_asm_807F6000[arg0].unk8A] = -1;
    func_global_asm_806645B8(D_global_asm_807F6000[arg0].unk88);
    sp36 = D_global_asm_807F6000[arg0].unk88;
    func_global_asm_806594C8(sp36);
    func_global_asm_8072F09C(sp36);
    if (D_global_asm_807F6000[arg0].unk7C != NULL) {
        if (D_global_asm_807F6000[arg0].unk7C->unk10[0] != -1) {
            func_global_asm_80605380(D_global_asm_807F6000[arg0].unk7C->unk10[0]);
        }
        if (D_global_asm_807F6000[arg0].unk7C->unk10[1] != -1) {
            func_global_asm_80605380(D_global_asm_807F6000[arg0].unk7C->unk10[1]);
        }
    }
    if ((arg0 + 1) != D_global_asm_80747D70) {
        func_global_asm_806593C8(D_global_asm_807F6000[D_global_asm_80747D70 - 1].unk88, arg0);
    }
    memcpy(&D_global_asm_807F6000[arg0], &D_global_asm_807F6000[D_global_asm_80747D70 - 1], sizeof(Prop));
    D_global_asm_80747D70 -= 1;
}

void func_global_asm_806357F8(s32 arg0, f32 *x, f32 *y, f32 *z, f32 *xRot, f32 *yRot, f32 *zRot, f32 *scale, f32 *arg8, u8 arg9) {
    if (arg9 == 1) {
        arg0 = func_global_asm_80659470(arg0);
    }
    *x = D_global_asm_807F6000[arg0].x_position;
    *y = D_global_asm_807F6000[arg0].y_position;
    *z = D_global_asm_807F6000[arg0].z_position;
    *xRot = D_global_asm_807F6000[arg0].x_rotation;
    *yRot = D_global_asm_807F6000[arg0].y_rotation;
    *zRot = D_global_asm_807F6000[arg0].z_rotation;
    *scale = D_global_asm_807F6000[arg0].hitbox_scale;
    *arg8 = D_global_asm_807F6000[arg0].unk1C;
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_806358E8
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_806358E8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80669BE8(s32 *, f32, f32, s32); /* extern */
s32 func_global_asm_80669C6C(s32, f32);             /* extern */

void func_global_asm_806358E8(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13) {
    s16 sp76;
    s32 sp54;
    Actor *temp_v1_257;
    Actor *temp_v1_300;
    CharacterChange *temp_v0_241;
    CharacterChange *temp_v0_296;
    Prop *temp_v1_122;
    Prop *temp_v1_139;
    Prop *temp_v1_168;
    Prop *temp_v1_365;
    Prop *temp_v1_403;
    Prop *temp_v1_51;
    Prop *temp_v1_86;
    Prop *var_v1_190;
    PropModel *temp_v0_126;
    PropModel *temp_v0_92;
    PropModel *temp_v0_98;
    Prop_ScriptData *temp_a0_207;
    s16 temp_v0_140;
    s16 temp_v0_52;
    s16 temp_v0_87;
    s32 temp_a3_240;
    s32 temp_t2_314;
    s32 temp_t2_70;
    s32 temp_t5_273;
    s32 var_s0_232;
    s32 var_s0_287;
    s32 var_s3_29;
    s32 var_v0_328;
    s32 var_v1_251;
    u8 temp_v0_211;

    var_s3_29 = 0;
    if (arg13 == 1) {
        arg0 = func_global_asm_80659470(arg0);
    }
    if (arg12 != 0) {
        D_global_asm_807F6000[arg0].unk1C = arg8;
        temp_v1_51 = &D_global_asm_807F6000[arg0];
        temp_v0_52 = temp_v1_51->unk86;
        if (temp_v0_52 != 1) {
            if (temp_v0_52 == 2) {
                temp_v1_51->model_pointer->unk10[0] = arg8;
            }
        } else {
            temp_v1_51->model_pointer->unk10[3] = arg8;
        }
    }
    temp_t2_70 = arg0 * 0x90;
    if (arg9 != 0) {
        D_global_asm_807F6000[arg0].x_position = arg1;
        D_global_asm_807F6000[arg0].y_position = arg2;
        D_global_asm_807F6000[arg0].z_position = arg3;
        temp_v1_86 = &D_global_asm_807F6000[arg0];
        temp_v0_87 = temp_v1_86->unk86;
        if (temp_v0_87 != 1) {
            if (temp_v0_87 == 2) {
                temp_v0_92 = temp_v1_86->model_pointer;
                temp_v0_92->unk0[0] = arg1;
                temp_v0_92->unk0[1] = arg2;
                temp_v0_92->unk0[2] = arg3;
            }
        } else {
            temp_v0_98 = temp_v1_86->model_pointer;
            temp_v0_98->unk0[0] = arg1;
            temp_v0_98->unk0[1] = arg2;
            temp_v0_98->unk0[2] = arg3;
        }
    }
    if (arg10 != 0) {
        D_global_asm_807F6000[arg0].x_rotation = arg4;
        D_global_asm_807F6000[arg0].y_rotation = arg5;
        D_global_asm_807F6000[arg0].z_rotation = arg6;
        temp_v1_122 = &D_global_asm_807F6000[arg0];
        if (temp_v1_122->unk86 == 1) {
            temp_v0_126 = temp_v1_122->model_pointer;
            temp_v0_126->unk10[0] = arg4;
            temp_v0_126->unk10[1] = arg5;
            temp_v0_126->unk10[2] = arg6;
        }
    }
    if (arg11 != 0) {
        D_global_asm_807F6000[arg0].hitbox_scale = arg7;
        temp_v1_139 = &D_global_asm_807F6000[arg0];
        temp_v0_140 = temp_v1_139->unk86;
        if (temp_v0_140 != 1) {
            if (temp_v0_140 == 2) {
                goto block_20;
            }
        } else {
block_20:
            temp_v1_139->model_pointer->unk0[3] = arg7;
        }
    }
    if (((arg9 != 0) || (arg12 != 0)) && (func_global_asm_8062D2AC(D_global_asm_807F6000[arg0].model_pointer, &sp76, 0U) != 0)) {
        temp_v1_168 = &D_global_asm_807F6000[arg0];
        func_global_asm_806303C4(NULL, M2C_FIELD(temp_v1_168, u8 *, 0x87), temp_v1_168->model_pointer, temp_v1_168->x_position, temp_v1_168->y_position, temp_v1_168->z_position, (s16) (s32) temp_v1_168->unk24->unk1E, (s16) (s32) temp_v1_168->unk88, 0U, (s16) (s32) sp76, 2U);
    }
    var_v1_190 = &D_global_asm_807F6000[arg0];
    if ((arg9 != 0) || (arg12 != 0) || (arg10 != 0)) {
        func_global_asm_806644B0(var_v1_190->unk88, var_v1_190->x_position, var_v1_190->y_position, var_v1_190->z_position, var_v1_190->hitbox_scale, var_v1_190->y_rotation);
        var_v1_190 = &D_global_asm_807F6000[arg0];
    }
    temp_a0_207 = var_v1_190->unk7C;
    if (temp_a0_207 != NULL) {
        temp_v0_211 = temp_a0_207->unk67;
        switch (temp_v0_211) {
        case 0:
            var_s3_29 = 1;
            break;
        case 2:
            if (character_change_array != NULL) {
                var_s0_232 = 0;
                if ((s32) cc_number_of_players > 0) {
                    do {
                        temp_a3_240 = var_s0_232 * 0x2F0;
                        temp_v0_241 = &character_change_array[var_s0_232];
                        if (temp_v0_241->does_player_exist != 0) {
                            sp54 = temp_a3_240;
                            var_v1_251 = func_global_asm_80669C6C(temp_t2_70 + D_global_asm_807F6000 + 0x54, temp_v0_241->playerPointer->position.f[1]) != 0;
                            if (var_v1_251 != 0) {
                                temp_v1_257 = character_change_array[var_s0_232].playerPointer;
                                var_v1_251 = func_global_asm_80669BE8(&D_global_asm_807F6000[arg0].unk48.unkC, temp_v1_257->position.f[0], temp_v1_257->position.f[2], temp_a3_240) != 0;
                            }
                            var_s3_29 = (var_s3_29 | var_v1_251) & 0xFF;
                        }
                        temp_t5_273 = (var_s0_232 + 1) & 0xFF;
                        var_s0_232 = temp_t5_273;
                    } while (temp_t5_273 < (s32) cc_number_of_players);
                    var_v1_190 = D_global_asm_807F6000 + temp_t2_70;
                }
            }
            break;
        case 1:
            if (character_change_array != NULL) {
                var_s0_287 = 0;
                if ((s32) cc_number_of_players > 0) {
                    do {
                        temp_v0_296 = &character_change_array[var_s0_287];
                        if (temp_v0_296->does_player_exist != 0) {
                            temp_v1_300 = temp_v0_296->playerPointer;
                            var_s3_29 = (var_s3_29 | func_global_asm_80669BE8(temp_t2_70 + D_global_asm_807F6000 + 0x54, temp_v1_300->position.f[0], temp_v1_300->position.f[2])) & 0xFF;
                        }
                        temp_t2_314 = (var_s0_287 + 1) & 0xFF;
                        var_s0_287 = temp_t2_314;
                    } while (temp_t2_314 < (s32) cc_number_of_players);
                    var_v1_190 = D_global_asm_807F6000 + temp_t2_70;
                }
            }
            break;
        case 3:
        case 4:
            if (character_change_array != NULL) {
                var_v0_328 = 1;
                if (temp_v0_211 == 3) {
                    var_v0_328 = 0xEF;
                }
                var_s3_29 = func_global_asm_80635EF0(var_v1_190->x_position, var_v1_190->y_position, var_v1_190->z_position, temp_a0_207->unk68, (s16) (s32) temp_a0_207->unk6A, (s16) (s32) temp_a0_207->unk6C, (u16) var_v0_328) & 0xFF;
                var_v1_190 = &D_global_asm_807F6000[arg0];
            }
            break;
        }
    }
    if (var_s3_29 != 0) {
        func_global_asm_8066C8B0(arg0, (s32) var_v1_190->unk24, var_v1_190->x_position, var_v1_190->y_position, var_v1_190->z_position, var_v1_190->x_rotation, var_v1_190->y_rotation, var_v1_190->z_rotation, var_v1_190->hitbox_scale);
        temp_v1_365 = &D_global_asm_807F6000[arg0];
        func_global_asm_80634908(arg0, temp_v1_365->unk24, temp_v1_365->x_position, temp_v1_365->y_position, temp_v1_365->z_position, temp_v1_365->x_rotation, temp_v1_365->y_rotation, temp_v1_365->z_rotation, temp_v1_365->hitbox_scale);
        var_v1_190 = &D_global_asm_807F6000[arg0];
    }
    func_global_asm_806333F8(arg0, var_v1_190->unk24, var_v1_190->x_position, var_v1_190->y_position, var_v1_190->z_position, var_v1_190->x_rotation, var_v1_190->y_rotation, var_v1_190->z_rotation, var_v1_190->hitbox_scale, 1U);
    temp_v1_403 = &D_global_asm_807F6000[arg0];
    func_global_asm_8063373C(arg0, temp_v1_403->unk24, temp_v1_403->x_position, temp_v1_403->y_position, temp_v1_403->z_position, temp_v1_403->x_rotation, temp_v1_403->y_rotation, temp_v1_403->z_rotation, temp_v1_403->hitbox_scale, 1U);
}
#endif

s32 func_global_asm_80635EF0(f32 x1, f32 y1, f32 z1, s16 x2, s16 y2, s16 z2, u16 arg6) {
    s32 i;
    f32 dx = x1 - x2;
    f32 dy = y1 - y2;
    f32 dz = z1 - z2;
    f32 dx2 = x2 + x1;
    f32 dy2 = y2 + y1;
    f32 dz2 = z2 + z1;

    for (i = 0; i < D_global_asm_807FBB34; i++) {
        Actor *temp = D_global_asm_807FB930[i].unk0;
        if (temp->interactable & arg6) {
            if (dx <= temp->x_position
            && dy <= temp->y_position
            && dz <= temp->z_position
            && temp->x_position <= dx2
            && temp->y_position <= dy2
            && temp->z_position <= dz2) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

void func_global_asm_80636014(s32 arg0, u8 arg1, u8 arg2) {
    if (arg1 == 1) {
        arg0 = func_global_asm_80659470(arg0);
    }
    func_global_asm_8062D094(D_global_asm_807F6000[arg0].model_pointer, arg2);
}

void func_global_asm_80636380(Prop_unk24 *arg0, Struct80635548 *arg1);

void func_global_asm_80636074(Prop *arg0) {
    PropModel50_B8 *var_s0;
    PropModel50_B8 *temp_a0_3;
    PropModel54_BC *sp24;
    s32 temp_a0;

    switch (arg0->unk86) {
        case 2:
            var_s0 = arg0->model_pointer->unk50;
            sp24 = arg0->model_pointer->unk54;
            func_global_asm_80636380(arg0->unk24, arg0->model_pointer);
            break;
        case 1:
            var_s0 = arg0->model_pointer->unkB8;
            sp24 = arg0->model_pointer->unkBC;
            func_global_asm_806365D0(arg0, arg0->unk24, arg0->model_pointer);
            break;
    }
    while (var_s0 != NULL) {
        temp_a0 = var_s0->unk3C;
        if (temp_a0 != 0) {
            func_global_asm_8066B434(temp_a0, 0x9DB, 7);
        }
        temp_a0 = var_s0->unk40;
        if (temp_a0 != 0) {
            func_global_asm_8066B434(temp_a0, 0x9DC, 7);
        }
        temp_a0_3 = var_s0;
        var_s0 = var_s0->next;
        free(temp_a0_3);
    }
    if (sp24 != NULL) {
        func_global_asm_8066B434(sp24->unk0, 0x9E5, 7);
        free(sp24);
    }
}

void func_global_asm_80636164(PropModel *arg0, u8 arg1) {
    PropModel50_B8 *temp_a0;
    PropModel50_B8 *var_s0;

    switch (arg1) {
        case 2:
            var_s0 = arg0->unk50;
            break;
        case 1:
            var_s0 = arg0->unkB8;
            break;
        default:
            return;
    }

    while (var_s0 != NULL) {
        temp_a0 = var_s0->unk3C;
        if (temp_a0 != NULL) {
            if (var_s0->unkD0 == 0) {
                func_global_asm_8066B434(temp_a0, 0xA09, 7);
                var_s0->unk3C = NULL;
            }
        }
        temp_a0 = var_s0->unk40;
        if (temp_a0 != NULL) {
            if (var_s0->unkD0 == 0) {
                func_global_asm_8066B434(temp_a0, 0xA0E, 7);
                var_s0->unk40 = NULL;
            }
        }
        var_s0 = var_s0->next;
    }
}

void func_global_asm_80636210(PropModel *arg0, u8 arg1) {
    if (arg1 == 2) {
        if (arg0->unk50 == 0) {
            s32 i;
            PropModel *temp = arg0;
            for (i = 0; i < temp->unk20; i++) {
                if (temp->unk24[i] != NULL) {
                    func_global_asm_8066B434(temp->unk24[i], 0xA2B, 7);
                    temp->unk24[i] = NULL;
                }
                if (temp->unk34[i] != NULL) {
                    func_global_asm_8066B434(temp->unk34[i], 0xA30, 7);
                    temp->unk34[i] = NULL;
                }
            }
        }
    }
}

void func_global_asm_806362C4(s32 arg0, u8 arg1) {
    PropModel54_BC *temp_a3;
    PropModel54_BC **sp18;
    Prop *temp_v0;
    s16 temp_v1;

    if (arg1 == 1) {
        arg0 = func_global_asm_80659470(arg0);
    }
    temp_v0 = &D_global_asm_807F6000[arg0];
    switch (temp_v0->unk86) {
        case 2:
            sp18 = &temp_v0->model_pointer->unk54;
            break;
        case 1:
            sp18 = &temp_v0->model_pointer->unkBC;
            break;
    }
    if (sp18 != NULL) {
        temp_a3 = *sp18;
        if (temp_a3 != NULL) {
            func_global_asm_8066B434(temp_a3->unk0, 0xA56, 7);
            free(temp_a3);
            *sp18 = NULL;
        }
    }
}

void func_global_asm_80636380(Prop_unk24 *arg0, Struct80635548 *arg1) {
    s32 i;

    for (i = 0; i < arg1->unk20; i++) {
        if (arg1->unk24[i] != NULL) {
            func_global_asm_8066B434(arg1->unk24[i], 0xA69, 7);
        }
        if (arg1->unk34[i] != NULL) {
            func_global_asm_8066B434(arg1->unk34[i], 0xA6A, 7);
        }
    }
    func_global_asm_8066B434(arg0, 0xA6E, 7);
    func_global_asm_8061134C(arg1->unk1C);
    func_global_asm_8061134C(arg1);
    func_global_asm_8061134C(arg1->unk14);
    func_global_asm_8061134C(arg1->unk18);
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s16 unk3C; // Used
} Struct807F6160_unk10;

typedef struct struct_807F6160 Struct807F6160;

struct struct_807F6160 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    Struct807F6160_unk10 *unk10; // Pointer to something at least 0x3C big, see func_global_asm_806364C4
    s32 unk14;
    Struct807F6160 *unk18; // Linked list
};

extern Struct807F6160 *D_global_asm_807F6160;

void func_global_asm_8063643C(void) {
    D_global_asm_807F6160 = NULL;
}

void func_global_asm_80636448(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    Struct807F6160 *new;
    Struct807F6160 *old;

    new = malloc(sizeof(Struct807F6160));
    old = D_global_asm_807F6160;
    D_global_asm_807F6160 = new;
    new->unk18 = old;
    new->unk0 = arg0;
    new->unk4 = arg1;
    new->unk8 = arg2;
    new->unkC = arg3;
    new->unk14 = object_timer + 2;
    new->unk10 = arg4;
}

void func_global_asm_80636784(Gfx *, Gfx *, PropModel50_B8 *, u8, u8);

void func_global_asm_806364C4(void) {
    Struct807F6160 *next;
    Struct807F6160 *current;
    Struct807F6160 *var_s1;

    current = D_global_asm_807F6160;
    var_s1 = NULL;
    while (current != NULL) {
        next = current->unk18;
        if (object_timer == current->unk14) {
            current->unk10->unk3C--;
            func_global_asm_80636784((Gfx *)current->unk0, (Gfx *)current->unk4, NULL, 0, current->unk10->unk3C == 0);
            func_global_asm_80636784((Gfx *)current->unk8, (Gfx *)current->unkC, NULL, 1, current->unk10->unk3C == 0);
            func_global_asm_8066B434(current->unk10, 0xAB1, 7);
            if (var_s1 == NULL) {
                D_global_asm_807F6160 = current->unk18;
            } else {
                var_s1->unk18 = current->unk18;
            }
            free(current);
        } else {
            var_s1 = current;
        }
        current = next;
    }
}

void func_global_asm_806365D0(Prop *arg0, Prop_unk24 *arg1, PropModel *arg2) {
    s32 var_v0;
    u32 count1;
    u32 count2;
    u8 sp33;

    count1 = arg2->unkA0[2] - arg2->unkA0[0];
    count2 = arg2->unkB0 - arg2->unkA0[2];
    count1 /= sizeof(Gfx);
    count2 /= sizeof(Gfx);
    if ((arg2->unkB8 == NULL) && (var_v0 = arg0->unk8C & 0x20)) {
        sp33 = 0;
    } else {
        sp33 = 1;
        var_v0 = arg0->unk8C & 0x20;
    }
    if (var_v0 != 0) {
        if (sp33) {
            arg1->unk3C--;
            func_global_asm_80636784((Gfx *)arg2->unkA0[0], (Gfx *)(arg2->unkA0[0] + count1 * 8), arg2->unkB8, 0, 0);
            func_global_asm_80636784((Gfx *)arg2->unkA0[2], (Gfx *)(arg2->unkA0[2] + count2 * 8), arg2->unkB8, 1, 0);
        } else {
            func_global_asm_80636448(arg2->unkA0[0], (s32)((Gfx *)arg2->unkA0[0] + count1), arg2->unkA0[2], (s32)((Gfx *)arg2->unkA0[2] + count2), arg1);
        }
    }
    if (arg2->unkB8 != NULL) {
        func_global_asm_80636784((Gfx *)arg2->unkA0[1], (Gfx *)arg2->unkA0[1] + count1, arg2->unkB8, 0, 0);
        func_global_asm_80636784((Gfx *)arg2->unkA0[3], (Gfx *)arg2->unkA0[3] + count2, arg2->unkB8, 1, 0);
        func_global_asm_8061134C(arg2->unkA0[1]);
        func_global_asm_8061134C(arg2->unkA0[3]);
    }
    if (sp33) {
        func_global_asm_8066B434(arg1, 0xAF7, 7);
    }
    func_global_asm_8061134C(arg2);
}

// Appears to parse a displaylist looking for 0xFD command
// Displaylist stuff
void func_global_asm_80636784(Gfx *arg0, Gfx *arg1, PropModel50_B8 *arg2, u8 arg3, u8 arg4) {
    u8 found;
    PropModel50_B8 *node;
    u32 w0;
    s32 sp40;
    s32 sp3C;
    s32 cmd;

    while (arg0 != arg1) {
        found = 0;
        w0 = arg0->words.w0;
        cmd = w0 >> 24;
        if (0xFD == cmd) {
            node = arg2;
            while (!found && node != NULL) {
                switch (arg3) {
                    case 0:
                        if ((s32)arg0 == node->unk0[0]) {
                            found = 1;
                        }
                        if ((s32)arg0 == node->unk0[1]) {
                            found = 1;
                        }
                        if ((s32)arg0 == node->unk0[3]) {
                            found = 1;
                        }
                        if ((s32)arg0 == node->unk10[0]) {
                            found = 1;
                        }
                        break;
                    case 1:
                        if ((s32)arg0 == node->unk10[2]) {
                            found = 1;
                        }
                        if ((s32)arg0 == node->unk10[3]) {
                            found = 1;
                        }
                        if ((s32)arg0 == node->unk20[1]) {
                            found = 1;
                        }
                        if ((s32)arg0 == node->unk20[2]) {
                            found = 1;
                        }
                        break;
                }
                node = node->next;
            }
            if (!found) {
                if (arg4) {
                    func_global_asm_8066B7AC(arg0->words.w1, &sp40, &sp3C);
                }
                func_global_asm_8066B434(arg0->words.w1, 0xB27, 7);
                if (arg4) {
                    arg0->words.w1 = sp3C;
                }
            }
        }
        arg0++;
    }
}

extern u8 D_global_asm_80750AB4;

// TODO: Move this to structs.h once the shape is locked in
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 unk4E;
    u8 unk4F;
    s32 unk50;
    s32 unk54;
    u8 unk58;
    u8 unk59;
    u8 unk5A;
    u8 unk5B;
    s32 unk5C;
} PropModelAlt;

void func_global_asm_806368F0(Prop *arg0, s32 propType) {
    Prop_unk24 *new_var2;
    s32 new_var4;
    Prop_unk24 *new_var3;
    void *sp28;
    PropModelAlt *temp_v0_2;
    PropModel *temp_v0_3;
    Prop_unk24 *temp_v1;
    void *var_v0;

    if (func_global_asm_80636A8C(propType) != 0) {
        var_v0 = getPointerTableFile(4, propType, 1, 1);
    } else {
        var_v0 = getPointerTableFile(4, propType, 1, 0);
    }
    arg0->unk24 = var_v0;

    // fake match
    if (((!temp_v0_3) && (!temp_v0_3)) && (!temp_v0_3)) {
    }

    new_var2 = arg0->unk24;
    temp_v1 = (new_var3 = new_var2);
    arg0->unk8C = 0;
    arg0->unk86 = temp_v1->unk1C;
    arg0->object_type = propType;
    switch (temp_v1->unk1C) {
        case 2:
            temp_v0_2 = malloc(0x60);
            sp28 = temp_v0_2;
            temp_v0_2->unk4A = propType;
            temp_v0_2->unk50 = 0;
            temp_v0_2->unk54 = 0;
            temp_v0_2->unk4C = -1;
            temp_v0_2->unk4E = 0;
            temp_v0_2->unk5B = 0;
            temp_v0_2->unk14 = malloc(D_global_asm_80750AB4 << 6);
            temp_v0_2->unk18 = malloc(D_global_asm_80750AB4 << 6);
            break;

        case 1:
            temp_v0_3 = malloc(0xC8);
            sp28 = temp_v0_3;
            temp_v0_3->unkB4 = propType;
            temp_v0_3->unkB8 = 0;
            temp_v0_3->unkA0[0] = temp_v1->unk40 + ((s32) temp_v1);
            new_var4 = (s32) temp_v1;
            temp_v0_3->unkA0[2] = temp_v1->unk44 + new_var4;
            temp_v0_3->unkB0 = temp_v1->unk48 + new_var4;
            temp_v0_3->unkBC = 0;
            temp_v0_3->unkB6 = -1;
            temp_v0_3->unkC3 = 0;
            break;
    }

    arg0->model_pointer = sp28;
}

f32 func_global_asm_80636A44(s32 arg0) {
    s32 pad2; // TODO: Why is this needed?
    s32 pad; // TODO: Why is this needed?
    f32 sp1C;
    f32 *propGeometry;

    // Prop Geometry
    propGeometry = getPointerTableFile(4, arg0, 1, 0);
    sp1C = propGeometry[1];
    func_global_asm_8066B434(propGeometry, 0xB87, 7);
    return sp1C;
}

u8 func_global_asm_80636A8C(s32 arg0) {
    s32 pad; // TODO: Why is this needed?
    s32 pad2; // TODO: Why is this needed?
    s32 phi_v1;
    s32 *propGeometry;

    // Prop Geometry
    propGeometry = getPointerTableFile(4, arg0, 1, 0);
    if (*propGeometry & 8) {
        phi_v1 = TRUE;
    } else {
        phi_v1 = FALSE;
    }
    func_global_asm_8066B434(propGeometry, 0xBA3, 7);
    return phi_v1;
}

void func_global_asm_80636AE8(Prop *arg0) {
    u32 count1;
    PropModel *model;
    s32 start;
    u32 count2;

    model = arg0->model_pointer;
    count1 = model->unkA0[2];
    start = model->unkA0[0];
    count1 = count1 - start;
    count2 = model->unkB0 - model->unkA0[2];
    count1 /= sizeof(Gfx);
    count2 /= sizeof(Gfx);
    func_global_asm_8065CDB0((Gfx *)start, (Gfx *)start + count1);
    func_global_asm_8065CDB0((Gfx *)model->unkA0[2], (Gfx *)model->unkA0[2] + count2);
}

// Appears to parse a displaylist looking for 0xFD commands
// Displaylist stuff
void func_global_asm_80636B50(Gfx *arg0, Gfx *arg1, u8 arg2) {
    s32 cmd;
    u32 w0;
    s32 sp34;
    s32 sp30;

    while (arg0 != arg1) {
        w0 = arg0->words.w0;
        cmd = w0 >> 24;
        if (G_SETTIMG == cmd) {
            if (arg2) {
                func_global_asm_8066B7AC(arg0->words.w1, &sp34, &sp30);
            }
            func_global_asm_8066B434(arg0->words.w1, 0xBCD, 7);
            if (arg2) {
                arg0->words.w1 = sp30;
            }
        }
        arg0++;
    }
}

extern s32 D_global_asm_80747D70;
extern s16 D_global_asm_80747D74;

void func_global_asm_80636B50(Gfx *arg0, Gfx *arg1, u8 arg2);

void func_global_asm_80636C00(void) {
    u32 count1;
    PropModel *model;
    s32 start;
    u32 count2;
    u8 var_a2;
    Prop_unk24 *temp_v0;

    if (D_global_asm_80747D70 != 0) {
        D_global_asm_80747D74 += 1;
        if (D_global_asm_80747D74 >= D_global_asm_80747D70) {
            D_global_asm_80747D74 = 0;
        }
        temp_v0 = D_global_asm_807F6000[D_global_asm_80747D74].unk24;
        if (temp_v0->unk0 & 0x10) {
            if ((D_global_asm_807F6000[D_global_asm_80747D74].unk8C & 0x20) && (object_timer != temp_v0->unk8)) {
                D_global_asm_807F6000[D_global_asm_80747D74].unk8C &= 0xFFDF;
                temp_v0->unk3C--;
                if (temp_v0->unk3C != 0) {
                    var_a2 = 0;
                } else {
                    var_a2 = 1;
                }
                model = D_global_asm_807F6000[D_global_asm_80747D74].model_pointer;
                count1 = model->unkA0[2];
                start = model->unkA0[0];
                count1 = count1 - start;
                count2 = model->unkB0 - model->unkA0[2];
                count1 /= sizeof(Gfx);
                count2 /= sizeof(Gfx);
                func_global_asm_80636B50((Gfx *)start, (Gfx *)start + count1, var_a2);
                func_global_asm_80636B50((Gfx *)model->unkA0[2], (Gfx *)model->unkA0[2] + count2, var_a2);
            }
        }
    }
}

#if 1 // NMDRAFT func_global_asm_80636D38
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_80636D38.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80636D38(Prop *arg0, s32 arg1, s32 arg2) {
    PropModel *sp3C;
    u32 sp30;
    PropModel50_B8 *sp2C;
    u8 sp2B;
    s32 sp24;
    s32 sp20;
    PropModel *temp_s0_9;
    PropModel50_B8 *temp_a2_46;
    Prop_unk24 *temp_v0_11;
    s32 temp_a0_41;
    s32 temp_a0_57;
    s32 temp_a0_72;
    s32 temp_a0_78;
    s32 temp_t1_49;
    s32 temp_t1_59;
    s32 temp_v1_40;
    u8 temp_a3_19;
    u8 temp_t8_69;
    u8 var_v1_71;

    temp_s0_9 = arg0->model_pointer;
    temp_v0_11 = arg0->unk24;
    sp3C = temp_s0_9;
    temp_v0_11->unk8 = (s32) object_timer;
    temp_a3_19 = arg0->unk8C;
    if (!(temp_a3_19 & 0x20) && (!(temp_v0_11->unk0 & 0x10) || ((u8) arg2 != 0))) {
        arg0->unk8C = temp_a3_19 | 0x20;
        temp_v0_11->unk3C += 1;
        if (temp_v0_11->unk1C == 1) {
            temp_v1_40 = temp_s0_9->unkA0[2];
            temp_a0_41 = temp_s0_9->unkA0[0];
            temp_a2_46 = arg0->model_pointer->unkB8;
            temp_t1_49 = ((u32) (temp_v1_40 - temp_a0_41) >> 3) * 8;
            sp24 = temp_t1_49;
            sp30 = (u32) (temp_s0_9->unkB0 - temp_v1_40) >> 3;
            sp2C = temp_a2_46;
            temp_a0_57 = temp_s0_9->unkA0[2];
            sp2B = func_global_asm_80636EFC((Gfx *) temp_a0_41, temp_a0_41 + temp_t1_49, (GlobalASMStruct35 *) temp_a2_46, (u8) arg2);
            temp_t1_59 = sp30 * 8;
            sp20 = temp_t1_59;
            temp_t8_69 = (sp2B | func_global_asm_80636EFC((Gfx *) temp_a0_57, temp_a0_57 + temp_t1_59, (GlobalASMStruct35 *) temp_a2_46, (u8) arg2)) & 0xFF;
            var_v1_71 = temp_t8_69;
            if (temp_a2_46 != NULL) {
                temp_a0_72 = temp_s0_9->unkA0[1];
                sp2B = temp_t8_69;
                temp_a0_78 = temp_s0_9->unkA0[3];
                sp2B |= func_global_asm_80636EFC((Gfx *) temp_a0_72, temp_a0_72 + sp24, (GlobalASMStruct35 *) temp_a2_46, (u8) arg2);
                var_v1_71 = (sp2B | func_global_asm_80636EFC((Gfx *) temp_a0_78, temp_a0_78 + sp20, (GlobalASMStruct35 *) sp2C, (u8) arg2)) & 0xFF;
            }
            if (var_v1_71 != 0) {
                temp_v0_11->unk0 &= ~0x10;
            }
        } else {
            if ((sp3C->unk50 != NULL) || (arg1 & 0xFF)) {
                func_global_asm_80635468(temp_v0_11, (Struct80635468_arg1 *) sp3C);
                return;
            }
            func_global_asm_80635548((s32) temp_v0_11, (Struct80635548 *) sp3C);
        }
    }
}
#endif

s32 func_global_asm_80636EFC(Gfx *arg0, Gfx *arg1, GlobalASMStruct35 *arg2, u8 arg3) {
    s32 ret;
    s32 found;
    GlobalASMStruct35 *node;
    u32 cmd;
    u32 op;

    ret = 0;
    while (arg0 != arg1) {
        found = 0;
        cmd = arg0->words.w0;
        op = cmd >> 24;
        if (0xFD == op) {
            if (arg2 != NULL) {
                node = arg2;
                do {
                    if (node->unk5C == arg0->words.w1) {
                        found = 1;
                    } else {
                        node = (GlobalASMStruct35 *) node->unkD4;
                    }
                } while (!found && (node != NULL));
            }
            if (!found) {
                arg0->words.w1 = (u32) getPointerTableFile(0x19, arg0->words.w1, arg3 == 0, 0);
                if (arg0->words.w1 & 7) {
                    arg0->words.w1 = arg0->words.w1 & ~0xF;
                    ret = 1;
                }
            }
        }
        arg0++;
    }
    return ret;
}

// Displaylist stuff
#if 1 // NMDRAFT func_global_asm_80636FFC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_80636FFC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_80639968(void *);           /* extern */
M2C_UNK func_global_asm_8065EB10(u8, s16, f32, f32, f32, s32, f32, s32); /* extern */

Gfx *func_global_asm_80636FFC(void *arg0, Gfx *arg1, M2C_UNK arg2, M2C_UNK arg3, u8 arg5, s16 arg6) {
    u8 spAB;
    Prop_unk78 *spA4;
    u8 sp97;
    u8 sp96;
    u8 sp95;
    s16 sp92;
    s16 sp90;
    f32 sp88;
    f32 sp84;
    void *sp7C;
    Gfx *sp78;
    Gfx *sp74;
    void *sp70;
    Gfx *sp58;
    s32 sp40;
    void *sp3C;
    CharacterChange *temp_v0_21;
    Gfx *temp_a0_766;
    Gfx *temp_s1_748;
    Gfx *temp_s1_753;
    Gfx *temp_v0_738;
    Gfx *temp_v1_244;
    Gfx *var_s1_202;
    Gfx *var_s1_516;
    Prop *temp_v1_230;
    Prop *temp_v1_638;
    Prop_ScriptData *temp_a0_319;
    Prop_ScriptData *temp_a0_529;
    Prop_ScriptData *temp_a0_571;
    Prop_ScriptData *temp_a0_593;
    Prop_ScriptData *temp_a0_610;
    Prop_unk78 *temp_a2_232;
    Prop_unk78 *var_a2_205;
    f32 temp_f0_106;
    f32 temp_f0_114;
    f32 temp_f0_133;
    f32 temp_f0_153;
    f32 temp_f0_26;
    f32 temp_f0_356;
    f32 temp_f14_31;
    f32 temp_f2_29;
    f32 var_f0_326;
    f32 var_f16_347;
    f32 var_f2_43;
    f32 var_f4_451;
    f32 var_f6_404;
    f32 var_f8_354;
    s16 temp_a1_207;
    s16 temp_v0_210;
    s16 temp_v0_79;
    u8 temp_a0_61;
    u8 temp_a0_639;
    u8 temp_t1_341;
    u8 temp_v0_277;
    u8 var_v0_273;
    void *temp_s1_191;
    void *temp_s1_265;
    void *temp_s1_294;
    void *temp_s1_303;
    void *temp_v1_288;

    if (arg5 != 0) {
        temp_v0_21 = &character_change_array[cc_player_index];
        temp_f0_26 = temp_v0_21->unk21C - M2C_FIELD(arg0, f32 *, 0);
        temp_f2_29 = temp_v0_21->unk220 - M2C_FIELD(arg0, f32 *, 4);
        temp_f14_31 = temp_v0_21->unk224 - M2C_FIELD(arg0, f32 *, 8);
        sp88 = sqrtf((temp_f0_26 * temp_f0_26) + (temp_f2_29 * temp_f2_29) + (temp_f14_31 * temp_f14_31));
        var_f2_43 = func_global_asm_8065D0FC((f32) M2C_FIELD(arg0, s16 *, 0xC0));
        if (M2C_FIELD(arg0, u8 *, 0xC5) & 1) {
            var_f2_43 = (f32) M2C_FIELD(arg0, s16 *, 0xC0);
        }
        sp84 = var_f2_43;
        if (var_f2_43 < sp88) {
            return arg1;
        }
        goto block_5;
    }
block_5:
    temp_a0_61 = M2C_FIELD(arg0, u8 *, 0xC3);
    if (temp_a0_61 != 0) {
        func_global_asm_8065EB10(temp_a0_61, M2C_FIELD(arg0, s16 *, 0xB6), M2C_FIELD(arg0, f32 *, 0), M2C_FIELD(arg0, f32 *, 4), M2C_FIELD(arg0, f32 *, 8), (s32) M2C_FIELD(arg0, s16 *, 0xC0), sp88 / sp84, (s32) arg6);
    }
    temp_v0_79 = M2C_FIELD(arg0, s16 *, 0xB4);
    if ((temp_v0_79 == 0) || (temp_v0_79 == 0x241)) {
        return arg1;
    }
    if ((temp_v0_79 == 0x74) || (temp_v0_79 == 0x288) || (temp_v0_79 == 0x290)) {
        M2C_FIELD(arg0, f32 *, 0x14) = (f32) ((f64) M2C_FIELD(arg0, f32 *, 0x14) + 10.0);
    }
    temp_f0_106 = M2C_FIELD(arg0, f32 *, 0xC);
    guScaleF((f32 (*)[4]) &spF8[0], temp_f0_106, temp_f0_106, temp_f0_106);
    temp_f0_114 = M2C_FIELD(arg0, f32 *, 0x10);
    if ((f64) temp_f0_114 != 0.0) {
        guRotateF((f32 (*)[4]) &spB8[0], temp_f0_114, 1.0f, 0.0f, 0.0f);
        guMtxCatF((f32 (*)[4]) &spF8[0], (f32 (*)[4]) &spB8[0], (f32 (*)[4]) &spF8[0]);
    }
    temp_f0_133 = M2C_FIELD(arg0, f32 *, 0x14);
    if ((f64) temp_f0_133 != 0.0) {
        guRotateF((f32 (*)[4]) &spB8[0], temp_f0_133, 0.0f, 1.0f, 0.0f);
        guMtxCatF((f32 (*)[4]) &spF8[0], (f32 (*)[4]) &spB8[0], (f32 (*)[4]) &spF8[0]);
    }
    temp_f0_153 = M2C_FIELD(arg0, f32 *, 0x18);
    if ((f64) temp_f0_153 != 0.0) {
        guRotateF((f32 (*)[4]) &spB8[0], temp_f0_153, 0.0f, 0.0f, 1.0f);
        guMtxCatF((f32 (*)[4]) &spF8[0], (f32 (*)[4]) &spB8[0], (f32 (*)[4]) &spF8[0]);
    }
    guTranslateF((f32 (*)[4]) &spB8[0], M2C_FIELD(arg0, f32 *, 0), M2C_FIELD(arg0, f32 *, 4), M2C_FIELD(arg0, f32 *, 8));
    guMtxCatF((f32 (*)[4]) &spF8[0], (f32 (*)[4]) &spB8[0], (f32 (*)[4]) &spF8[0]);
    guMtxF2L((f32 (*)[4]) &spF8[0], arg0 + (D_global_asm_807444FC << 6) + 0x20);
    temp_s1_191 = arg1 + 8;
    arg1->words.w0 = 0xE7000000;
    arg1->words.w1 = 0;
    M2C_FIELD(arg1, s32 *, 8) = 0xDB060020;
    sp7C = temp_s1_191;
    var_s1_202 = temp_s1_191 + 8;
    var_a2_205 = NULL;
    M2C_FIELD(temp_s1_191, u32 *, 4) = osVirtualToPhysical(M2C_FIELD(arg0, void **, 0xB0));
    temp_a1_207 = M2C_FIELD(arg0, s16 *, 0xB6);
    if (temp_a1_207 != -1) {
        temp_v0_210 = func_global_asm_80659470((s32) temp_a1_207);
        sp90 = temp_v0_210;
        func_global_asm_80636D38(&D_global_asm_807F6000[temp_v0_210], 0, 1);
        temp_v1_230 = &D_global_asm_807F6000[sp90];
        temp_a2_232 = temp_v1_230->unk78;
        spA4 = temp_a2_232;
        var_a2_205 = temp_a2_232;
        if (func_global_asm_806D0964(temp_v1_230->unk24->unk0, cc_player_index) != 0) {
            return var_s1_202;
        }
    }
    temp_v1_244 = var_s1_202;
    if (var_a2_205 != NULL) {
        M2C_FIELD(temp_s1_191, s32 *, 8) = 0xDB060024;
        var_s1_202 += 8;
        sp78 = temp_v1_244;
        temp_v1_244->words.w1 = osVirtualToPhysical(*(var_a2_205 + (D_global_asm_807444FC * 4)));
    }
    var_s1_202->words.w0 = 0xDA380000;
    sp74 = var_s1_202;
    temp_s1_265 = var_s1_202 + 8;
    var_s1_202->words.w1 = osVirtualToPhysical(arg0 + (D_global_asm_807444FC << 6) + 0x20);
    var_v0_273 = 0;
    if (M2C_FIELD(arg0, s32 *, 0xB8) != 0) {
        temp_v0_277 = D_global_asm_807444FC;
        spAB = temp_v0_277;
        func_global_asm_80639968(arg0);
        var_v0_273 = temp_v0_277;
    }
    temp_v1_288 = arg0 + (var_v0_273 * 4);
    M2C_FIELD(var_s1_202, s32 *, 8) = 0xDB060028;
    sp70 = temp_s1_265;
    sp3C = temp_v1_288;
    temp_s1_294 = temp_s1_265 + 8;
    M2C_FIELD(temp_s1_265, u32 *, 4) = osVirtualToPhysical(M2C_FIELD(temp_v1_288, void **, 0xA0));
    M2C_FIELD(temp_s1_265, s32 *, 8) = 0xD9FEF9FF;
    M2C_FIELD(temp_s1_294, s32 *, 4) = 0;
    temp_s1_303 = temp_s1_294 + 8;
    if ((arg5 != 0) && (M2C_FIELD(arg0, u8 *, 0xC2) == 0)) {
        temp_a0_319 = D_global_asm_807F6000[sp90].unk7C;
        if (temp_a0_319 != NULL) {
            var_f0_326 = (f32) temp_a0_319->unk98;
        } else {
            var_f0_326 = 0.0f;
        }
        func_global_asm_8065C334(M2C_FIELD(arg0, f32 *, 0), M2C_FIELD(arg0, f32 *, 4) + var_f0_326, M2C_FIELD(arg0, f32 *, 8), 0, &sp97, &sp96, &sp95, (s16) (s32) arg6);
        temp_t1_341 = M2C_FIELD(arg0, u8 *, 0xC4);
        var_f16_347 = (f32) temp_t1_341;
        if ((s32) temp_t1_341 < 0) {
            var_f16_347 += 4294967296.0f;
        }
        var_f8_354 = (f32) sp97;
        temp_f0_356 = var_f16_347 / 15.0f;
        if ((s32) sp97 < 0) {
            var_f8_354 += 4294967296.0f;
        }
        sp97 = (u8) (u32) (var_f8_354 * temp_f0_356);
        var_f6_404 = (f32) sp96;
        if ((s32) sp96 < 0) {
            var_f6_404 += 4294967296.0f;
        }
        sp96 = (u8) (u32) (var_f6_404 * temp_f0_356);
        var_f4_451 = (f32) sp95;
        if ((s32) sp95 < 0) {
            var_f4_451 += 4294967296.0f;
        }
        sp95 = (u8) (u32) (var_f4_451 * temp_f0_356);
    } else {
        sp95 = 0xFF;
        sp96 = 0xFF;
        sp97 = 0xFF;
    }
    M2C_FIELD(temp_s1_294, s32 *, 8) = 0xFA0000FF;
    M2C_FIELD(temp_s1_303, s32 *, 4) = (s32) ((sp97 << 0x18) | (sp96 << 0x10) | (sp95 << 8) | 0xFF);
    var_s1_516 = temp_s1_303 + 8;
    if (arg5 != 0) {
        if ((M2C_FIELD(arg0, s16 *, 0xB6) != -1) && (temp_a0_529 = D_global_asm_807F6000[sp90].unk7C, (temp_a0_529 != NULL)) && (temp_a0_529->unk60 == 1)) {
            sp40 = sp90 * 0x90;
            func_global_asm_8063E6B4(temp_a0_529);
            sp92 = M2C_FIELD(M2C_FIELD((D_global_asm_807F6000 + sp40), void **, 0x7C), s16 *, 0x64);
        } else {
            func_global_asm_8065CE4C(M2C_FIELD(arg0, f32 *, 0), M2C_FIELD(arg0, f32 *, 4), M2C_FIELD(arg0, f32 *, 8), (f32) M2C_FIELD(arg0, s16 *, 0xC0), (s16) (s32) M2C_FIELD(arg0, s16 *, 0xB4), &sp92);
            if (M2C_FIELD(arg0, s16 *, 0xB6) != -1) {
                temp_a0_571 = D_global_asm_807F6000[sp90].unk7C;
                if ((temp_a0_571 != NULL) && (D_global_asm_80750AB4 == 1)) {
                    temp_a0_571->unk62 = sp92;
                }
            }
            if (M2C_FIELD(arg0, s16 *, 0xB6) != -1) {
                temp_a0_593 = D_global_asm_807F6000[sp90].unk7C;
                if (temp_a0_593 != NULL) {
                    func_global_asm_8063E6B4(temp_a0_593);
                }
            }
            if (M2C_FIELD(arg0, s16 *, 0xB6) != -1) {
                temp_a0_610 = D_global_asm_807F6000[sp90].unk7C;
                if ((temp_a0_610 != NULL) && (D_global_asm_80750AB4 == 1)) {
                    sp92 = temp_a0_610->unk64;
                }
            }
        }
    } else {
        sp92 = 0xFF;
    }
    if (sp92 != 0) {
        if (M2C_FIELD(arg0, s16 *, 0xB6) != -1) {
            temp_v1_638 = &D_global_asm_807F6000[sp90];
            temp_a0_639 = temp_v1_638->unk8C;
            if (temp_a0_639 != 0) {
                if ((temp_a0_639 & 8) && (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_DK)) {
                    sp92 = 0x64;
                }
                if ((temp_v1_638->unk8C & 2) && (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_DIDDY)) {
                    sp92 = 0x64;
                }
                if ((temp_v1_638->unk8C & 4) && (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_TINY)) {
                    sp92 = 0x64;
                }
                if ((temp_v1_638->unk8C & 1) && (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_CHUNKY)) {
                    sp92 = 0x64;
                }
                if ((temp_v1_638->unk8C & 0x10) && (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_LANKY)) {
                    sp92 = 0x64;
                }
            }
        }
        temp_v0_738 = func_global_asm_8065D008(var_s1_516, sp92, 0U);
        temp_v0_738->words.w0 = 0xE7000000;
        temp_v0_738->words.w1 = 0;
        sp58 = temp_v0_738 + 8;
        M2C_FIELD(temp_v0_738, s32 *, 8) = 0xDE000000;
        temp_s1_748 = temp_v0_738 + 0x10;
        temp_s1_753 = temp_s1_748 + 8;
        sp58->words.w1 = osVirtualToPhysical(M2C_FIELD(sp3C, void **, 0xA0));
        M2C_FIELD(temp_v0_738, s32 *, 0x10) = 0xE7000000;
        temp_s1_748->words.w1 = 0;
        M2C_FIELD(temp_s1_748, s32 *, 8) = 0xDE000000;
        var_s1_516 = temp_s1_753 + 8;
        temp_s1_753->words.w1 = osVirtualToPhysical(M2C_FIELD(sp3C, void **, 0xA8));
    }
    temp_a0_766 = var_s1_516 + 8;
    var_s1_516->words.w0 = 0xE7000000;
    var_s1_516->words.w1 = 0;
    temp_a0_766->words.w1 = 0x40;
    M2C_FIELD(var_s1_516, s32 *, 8) = 0xD8380002;
    return temp_a0_766 + 8;
}
#endif

// Displaylist stuff
#if 1 // NMDRAFT func_global_asm_80637B6C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_80637B6C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
typedef struct {
    /* 0x00 */ f32 unk0;                            /* inferred */
    /* 0x04 */ f32 unk4;                            /* inferred */
    /* 0x08 */ f32 unk8;                            /* inferred */
    /* 0x0C */ f32 unkC;                            /* inferred */
    /* 0x10 */ char pad10[4];
    /* 0x14 */ s32 unk14;                           /* inferred */
    /* 0x18 */ s32 unk18;                           /* inferred */
    /* 0x1C */ s32 unk1C;                           /* inferred */
    /* 0x20 */ u8 unk20;
    /* 0x21 */ char pad21[3];                       /* maybe part of unk20[4]? */
    /* 0x24 */ void *unk24[1];
    /* 0x28 */ char pad28[0xC];                     /* maybe part of unk24[4]? */
    /* 0x34 */ void *unk34[1];
} Struct80635468_arg1;                              /* size = 0x38 */

M2C_UNK func_global_asm_806392BC(s16, u8 *, s16 *); /* extern */
M2C_UNK func_global_asm_80639FC0(f32, f32, f32, f32, f32, f32, f32 *, f32 *, M2C_UNK *, s32); /* extern */
M2C_UNK func_global_asm_8065EB10(u8, s16, f32, f32, f32, s32, f32, s32); /* extern */
extern s32 D_global_asm_807F5FD8;
extern u8 D_global_asm_807F6009;
extern s32 D_global_asm_807F600C;

void *func_global_asm_80637B6C(Struct80635468_arg1 *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, u8 arg5, s16 arg6) {
    f32 sp1F4;
    f32 sp1F0;
    M2C_UNK sp1EC;
    s32 sp1E8;
    s32 sp1E4;
    s8 sp1E3;
    s16 sp1E0;
    f32 sp1D8;
    f32 sp1D4;
    f32 sp1D0;
    s16 sp1BE;
    s32 sp1B4;
    s16 sp1B0;
    u8 sp1AF;
    u8 sp1AE;
    u8 sp1AD;
    u8 sp1AC;
    u8 sp1AB;
    void *sp7C;
    Mtx *var_s3_278;
    f32 temp_f0_21;
    f32 temp_f0_232;
    f32 temp_f0_322;
    f32 temp_f0_395;
    f32 temp_f14_26;
    f32 temp_f2_24;
    f32 var_f10_393;
    f32 var_f6_443;
    f32 var_f8_490;
    s16 var_s4_55;
    s16 var_v0_348;
    s32 temp_a1_1072;
    s32 temp_a1_1191;
    s32 temp_a1_746;
    s32 temp_a1_909;
    s32 temp_f8_37;
    s32 temp_t7_1198;
    s32 temp_t7_1410;
    s32 temp_t8_1079;
    s32 temp_t9_1332;
    s32 temp_v1_1324;
    s32 temp_v1_1402;
    s32 temp_v1_753;
    s32 temp_v1_916;
    s32 var_a2_1087;
    s32 var_a2_1206;
    s32 var_a2_1340;
    s32 var_a2_1418;
    s32 var_a2_759;
    s32 var_a2_922;
    s32 var_s3_546;
    s32 var_t0_1068;
    s32 var_t0_1187;
    s32 var_t0_1319;
    s32 var_t0_1398;
    s32 var_t0_741;
    s32 var_t0_904;
    s32 var_v0_1094;
    s32 var_v0_1213;
    s32 var_v0_1347;
    s32 var_v0_1425;
    s32 var_v0_766;
    s32 var_v0_929;
    u8 temp_a0_53;
    u8 temp_a2_1066;
    u8 temp_a2_1185;
    u8 temp_a2_1317;
    u8 temp_a2_1394;
    u8 temp_a2_739;
    u8 temp_a2_902;
    u8 temp_v0_695;
    u8 temp_v1_562;
    u8 temp_v1_618;
    u8 temp_v1_92;
    void *temp_s0_1003;
    void *temp_s0_1012;
    void *temp_s0_1016;
    void *temp_s0_1022;
    void *temp_s0_1045;
    void *temp_s0_1050;
    void *temp_s0_1060;
    void *temp_s0_1067;
    void *temp_s0_1121;
    void *temp_s0_1134;
    void *temp_s0_1164;
    void *temp_s0_1169;
    void *temp_s0_1179;
    void *temp_s0_1186;
    void *temp_s0_1241;
    void *temp_s0_1254;
    void *temp_s0_1283;
    void *temp_s0_1287;
    void *temp_s0_1296;
    void *temp_s0_1303;
    void *temp_s0_1305;
    void *temp_s0_1311;
    void *temp_s0_1318;
    void *temp_s0_1374;
    void *temp_s0_1376;
    void *temp_s0_1382;
    void *temp_s0_1388;
    void *temp_s0_1395;
    void *temp_s0_1450;
    void *temp_s0_1466;
    void *temp_s0_1481;
    void *temp_s0_1527;
    void *temp_s0_1554;
    void *temp_s0_1559;
    void *temp_s0_1565;
    void *temp_s0_294;
    void *temp_s0_299;
    void *temp_s0_569;
    void *temp_s0_619;
    void *temp_s0_642;
    void *temp_s0_674;
    void *temp_s0_711;
    void *temp_s0_723;
    void *temp_s0_733;
    void *temp_s0_740;
    void *temp_s0_793;
    void *temp_s0_805;
    void *temp_s0_832;
    void *temp_s0_835;
    void *temp_s0_839;
    void *temp_s0_848;
    void *temp_s0_852;
    void *temp_s0_858;
    void *temp_s0_881;
    void *temp_s0_886;
    void *temp_s0_896;
    void *temp_s0_903;
    void *temp_s0_957;
    void *temp_s0_969;
    void *temp_s0_996;
    void *temp_s0_999;
    void *var_s0_1576;
    void *var_s0_306;
    void *var_s0_588;
    void *var_s0_652;

    sp1B4 = 0;
    sp1AF = 0;
    if (arg5 != 0) {
        temp_f0_21 = arg2 - arg0->unk0;
        temp_f2_24 = arg3 - arg0->unk4;
        temp_f14_26 = arg4 - arg0->unk8;
        sp1D0 = sqrtf((temp_f0_21 * temp_f0_21) + (temp_f2_24 * temp_f2_24) + (temp_f14_26 * temp_f14_26));
        temp_f8_37 = (s32) func_global_asm_8065D0FC((f32) M2C_FIELD(arg0, s16 *, 0x58));
        sp1BE = (s16) temp_f8_37;
        if ((f32) (s16) temp_f8_37 < sp1D0) {
            return arg1;
        }
    }
    temp_a0_53 = M2C_FIELD(arg0, u8 *, 0x5B);
    var_s4_55 = sp1BE;
    if (temp_a0_53 != 0) {
        func_global_asm_8065EB10(temp_a0_53, M2C_FIELD(arg0, s16 *, 0x4C), arg0->unk0, arg0->unk4, arg0->unk8, (s32) M2C_FIELD(arg0, s16 *, 0x58), sp1D0 / (f32) var_s4_55, (s32) arg6);
    }
    if (arg5 != 0) {
        if (func_global_asm_80658E8C(arg0->unk0, arg0->unk4, arg0->unk8, 0U, 0U) != 0) {
            return arg1;
        }
        goto block_9;
    }
    var_s4_55 = -0x8000;
    sp1D0 = 1.0f;
block_9:
    temp_v1_92 = M2C_FIELD(arg0, u8 *, 0x4E);
    if (temp_v1_92 & 0x10) {
        return arg1;
    }
    if (temp_v1_92 & 8) {
        func_global_asm_80626F8C(arg0->unk0, arg0->unk4, arg0->unk8, &sp1D8, &sp1D4, 0, 1.0f, (s32) cc_player_index);
        func_global_asm_80658C10((s32) arg0, (s16) (s32) sp1D8, (s16) (s32) sp1D4, (s16) (s32) sp1D0);
        if (func_global_asm_80658DAC((s32) arg0) != 0) {
            return arg1;
        }
    }
    D_global_asm_807F5FD8 += 1;
    if (arg0->unk24[0] == NULL) {
        func_global_asm_80635468(D_global_asm_807F6000[func_global_asm_80659470((s32) M2C_FIELD(arg0, s16 *, 0x4C))].unk24, arg0);
    }
    func_global_asm_80639FC0(arg0->unk0, arg0->unk4, arg0->unk8, arg2, arg3, arg4, &sp1F4, &sp1F0, &sp1EC, M2C_FIELD(arg0, u8 *, 0x4E) & 4);
    guTranslateF((f32 (*)[4]) &sp238[0], 0.0f, (f32) -M2C_FIELD(arg0, s16 *, 0x48), 0.0f);
    if ((f64) sp1F4 != 0.0) {
        guRotateF((f32 (*)[4]) &sp1F8[0], sp1F4, 1.0f, 0.0f, 0.0f);
        guMtxCatF((f32 (*)[4]) &sp238[0], (f32 (*)[4]) &sp1F8[0], (f32 (*)[4]) &sp238[0]);
    }
    if ((f64) sp1F0 != 0.0) {
        guRotateF((f32 (*)[4]) &sp1F8[0], sp1F0, 0.0f, 1.0f, 0.0f);
        guMtxCatF((f32 (*)[4]) &sp238[0], (f32 (*)[4]) &sp1F8[0], (f32 (*)[4]) &sp238[0]);
    }
    temp_f0_232 = arg0->unkC;
    if ((f64) temp_f0_232 != 1.0) {
        guScaleF((f32 (*)[4]) &sp1F8[0], temp_f0_232, temp_f0_232, temp_f0_232);
        guMtxCatF((f32 (*)[4]) &sp238[0], (f32 (*)[4]) &sp1F8[0], (f32 (*)[4]) &sp238[0]);
    }
    guTranslateF((f32 (*)[4]) &sp1F8[0], arg0->unk0, arg0->unk4 + ((f32) M2C_FIELD(arg0, s16 *, 0x48) * arg0->unkC), arg0->unk8);
    guMtxCatF((f32 (*)[4]) &sp238[0], (f32 (*)[4]) &sp1F8[0], (f32 (*)[4]) &sp238[0]);
    if (D_global_asm_807444FC != 0) {
        if (D_global_asm_807444FC != 1) {
            var_s3_278 = sp1A4;
        } else {
            var_s3_278 = arg0->unk18 + (cc_player_index << 6);
        }
    } else {
        var_s3_278 = arg0->unk14 + (cc_player_index << 6);
    }
    guMtxF2L((f32 (*)[4]) &sp238[0], var_s3_278);
    temp_s0_294 = arg1 + 8;
    M2C_FIELD(arg1, s32 *, 0) = 0xE7000000;
    M2C_FIELD(arg1, s32 *, 4) = 0;
    temp_s0_299 = temp_s0_294 + 8;
    M2C_FIELD(arg1, s32 *, 8) = 0xD9000000;
    M2C_FIELD(temp_s0_294, s32 *, 4) = 0;
    M2C_FIELD(temp_s0_294, s32 *, 8) = 0xDA380000;
    var_s0_306 = temp_s0_299 + 8;
    M2C_FIELD(temp_s0_299, u32 *, 4) = osVirtualToPhysical(var_s3_278);
    temp_f0_322 = (f32) ((s32) (var_s4_55 * 3) / 4);
    if (sp1D0 < temp_f0_322) {
        sp1AE = 1;
        sp1B0 = 0xFF;
    } else {
        sp1AE = 0;
        var_v0_348 = (s16) (s32) (((sp1D0 - temp_f0_322) / ((f32) var_s4_55 - temp_f0_322)) * 255.0f);
        if (var_v0_348 >= 0x100) {
            var_v0_348 = 0xFF;
        }
        sp1B0 = 0xFF - var_v0_348;
    }
    func_global_asm_806392BC(M2C_FIELD(arg0, s16 *, 0x4A), &sp1AE, &sp1B0);
    if ((arg5 != 0) && (M2C_FIELD(arg0, u8 *, 0x5A) == 0)) {
        func_global_asm_8065C334(arg0->unk0, arg0->unk4, arg0->unk8, 0, &sp1AD, &sp1AC, &sp1AB, (s16) (s32) arg6);
        var_f10_393 = (f32) sp1AD;
        temp_f0_395 = (f32) M2C_FIELD(arg0, u8 *, 0x5C) / 15.0f;
        if ((s32) sp1AD < 0) {
            var_f10_393 += 4294967296.0f;
        }
        sp1AD = (u8) (u32) (var_f10_393 * temp_f0_395);
        var_f6_443 = (f32) sp1AC;
        if ((s32) sp1AC < 0) {
            var_f6_443 += 4294967296.0f;
        }
        sp1AC = (u8) (u32) (var_f6_443 * temp_f0_395);
        var_f8_490 = (f32) sp1AB;
        if ((s32) sp1AB < 0) {
            var_f8_490 += 4294967296.0f;
        }
        sp1AB = (u8) (u32) (var_f8_490 * temp_f0_395);
    } else {
        sp1AC = 0xFF;
        sp1AB = 0xFF;
        sp1AD = 0xFF;
    }
    var_s3_546 = 0;
    if ((s32) arg0->unk20 > 0) {
        do {
            func_global_asm_80639C04((Struct80639C04_arg0 *) arg0, var_s3_546, &sp1E8, (s32) &sp1E4, &sp1E3, (s32) &sp1E0);
            M2C_FIELD(var_s0_306, s32 *, 0) = 0xE7000000;
            M2C_FIELD(var_s0_306, s32 *, 4) = 0;
            temp_v1_562 = M2C_FIELD(arg0, u8 *, 0x4E);
            temp_s0_569 = var_s0_306 + 8;
            if (temp_v1_562 & 2) {
                if (sp1AE != 0) {
                    M2C_FIELD(var_s0_306, s32 *, 8) = 0xE200001C;
                    M2C_FIELD(temp_s0_569, s32 *, 4) = 0x0C193078;
                    goto block_51;
                }
                M2C_FIELD(temp_s0_569, s32 *, 4) = 0x0C184A50;
                var_s0_588 = temp_s0_569 + 8;
                M2C_FIELD(var_s0_306, s32 *, 8) = 0xE200001C;
            } else {
                if (temp_v1_562 & 1) {
                    M2C_FIELD(var_s0_306, s32 *, 8) = 0xE200001C;
                    M2C_FIELD(temp_s0_569, s32 *, 4) = 0x0C184A50;
                } else {
                    M2C_FIELD(var_s0_306, s32 *, 8) = 0xE200001C;
                    M2C_FIELD(temp_s0_569, s32 *, 4) = 0x0C184240;
                }
block_51:
                var_s0_588 = temp_s0_569 + 8;
            }
            M2C_FIELD(var_s0_588, s32 *, 0) = 0xE3000A01;
            M2C_FIELD(var_s0_588, s32 *, 4) = 0x100000;
            temp_v1_618 = M2C_FIELD(arg0, u8 *, 0x4E);
            temp_s0_619 = var_s0_588 + 8;
            if ((temp_v1_618 & 1) || (temp_v1_618 & 2)) {
                M2C_FIELD(var_s0_588, s32 *, 8) = 0xD9FFFFFF;
                M2C_FIELD(temp_s0_619, s32 *, 4) = 0x210005;
            } else {
                M2C_FIELD(var_s0_588, s32 *, 8) = 0xD9FFFFFF;
                M2C_FIELD(temp_s0_619, s32 *, 4) = 0x210004;
            }
            temp_s0_642 = temp_s0_619 + 8;
            M2C_FIELD(temp_s0_619, s32 *, 8) = (s32) ((sp1E0 & 0xFF) | 0xFA000000);
            var_s0_652 = temp_s0_642 + 8;
            M2C_FIELD(temp_s0_642, s32 *, 4) = (s32) ((sp1AD << 0x18) | (sp1AC << 0x10) | (sp1AB << 8) | (sp1B0 & 0xFF));
            switch ((u8) sp1E3) {                   /* switch 1; irregular */
            case 0:                                 /* switch 1 */
                temp_s0_674 = var_s0_652 + 8;
                M2C_FIELD(temp_s0_642, s32 *, 8) = 0xFC1197FF;
                M2C_FIELD(var_s0_652, s32 *, 4) = -0x1C8;
                M2C_FIELD(temp_s0_674, s32 *, 4) = -1;
                M2C_FIELD(var_s0_652, s32 *, 8) = 0xD7000002;
                var_s0_652 = temp_s0_674 + 8;
                if ((D_global_asm_807F6009 != 2) || (sp1E8 != D_global_asm_807F600C)) {
                    temp_v0_695 = M2C_FIELD(arg0, u8 *, 0x46);
                    switch (temp_v0_695) {          /* switch 2; irregular */
                    case 0:                         /* switch 2 */
                        temp_s0_711 = var_s0_652 + 8;
                        M2C_FIELD(temp_s0_674, s32 *, 8) = (s32) (((M2C_FIELD(arg0, u8 *, 0x47) & 7) << 0x15) | 0xFD000000 | 0x100000);
                        M2C_FIELD(var_s0_652, s32 *, 4) = (s32) (sp1E8 + 0x80000000);
                        temp_s0_723 = temp_s0_711 + 8;
                        M2C_FIELD(var_s0_652, s32 *, 8) = (s32) (((M2C_FIELD(arg0, u8 *, 0x47) & 7) << 0x15) | 0xF5000000 | 0x100000);
                        M2C_FIELD(temp_s0_711, s32 *, 4) = 0x07080200;
                        temp_s0_733 = temp_s0_723 + 8;
                        M2C_FIELD(temp_s0_723, s32 *, 4) = 0;
                        M2C_FIELD(temp_s0_711, s32 *, 8) = 0xE6000000;
                        M2C_FIELD(temp_s0_723, s32 *, 8) = 0xF3000000;
                        temp_a2_739 = M2C_FIELD(arg0, u8 *, 0x44);
                        temp_s0_740 = temp_s0_733 + 8;
                        var_t0_741 = 0x7FF;
                        temp_a1_746 = ((s32) ((temp_a2_739 * M2C_FIELD(arg0, u8 *, 0x45)) + 3) >> 2) - 1;
                        if (temp_a1_746 < 0x7FF) {
                            var_t0_741 = temp_a1_746;
                        }
                        temp_v1_753 = (s32) temp_a2_739 / 16;
                        var_a2_759 = temp_v1_753;
                        if (temp_v1_753 <= 0) {
                            var_a2_759 = 1;
                        }
                        if (temp_v1_753 <= 0) {
                            var_v0_766 = 1;
                        } else {
                            var_v0_766 = temp_v1_753;
                        }
                        M2C_FIELD(temp_s0_733, s32 *, 4) = (s32) ((((s32) (var_a2_759 + 0x7FF) / var_v0_766) & 0xFFF) | 0x07000000 | ((var_t0_741 & 0xFFF) << 0xC));
                        M2C_FIELD(temp_s0_733, s32 *, 8) = 0xE7000000;
                        M2C_FIELD(temp_s0_740, s32 *, 4) = 0;
                        temp_s0_793 = temp_s0_740 + 8;
                        temp_s0_805 = temp_s0_793 + 8;
                        M2C_FIELD(temp_s0_740, s32 *, 8) = (s32) (((M2C_FIELD(arg0, u8 *, 0x47) & 7) << 0x15) | 0xF5000000 | ((((s32) (((s32) M2C_FIELD(arg0, u8 *, 0x44) >> 1) + 7) >> 3) & 0x1FF) << 9));
                        M2C_FIELD(temp_s0_793, s32 *, 4) = 0x80200;
                        M2C_FIELD(temp_s0_793, s32 *, 8) = 0xF2000000;
                        var_s0_652 = temp_s0_805 + 8;
                        M2C_FIELD(temp_s0_805, s32 *, 4) = (s32) (((((M2C_FIELD(arg0, u8 *, 0x44) - 1) * 4) & 0xFFF) << 0xC) | (((M2C_FIELD(arg0, u8 *, 0x45) - 1) * 4) & 0xFFF));
                        if (M2C_FIELD(arg0, u8 *, 0x47) == 2) {
                            M2C_FIELD(temp_s0_805, s32 *, 8) = 0xFD100000;
                            temp_s0_832 = var_s0_652 + 8;
                            M2C_FIELD(var_s0_652, void **, 4) = (void *) arg0->unk34[var_s3_546];
                            temp_s0_835 = temp_s0_832 + 8;
                            M2C_FIELD(var_s0_652, s32 *, 8) = 0xE8000000;
                            temp_s0_839 = temp_s0_835 + 8;
                            M2C_FIELD(temp_s0_832, s32 *, 4) = 0;
                            M2C_FIELD(temp_s0_832, s32 *, 8) = 0xF5000100;
                            M2C_FIELD(temp_s0_835, s32 *, 4) = 0x07000000;
                            M2C_FIELD(temp_s0_839, s32 *, 4) = 0;
                            M2C_FIELD(temp_s0_835, s32 *, 8) = 0xE6000000;
                            temp_s0_848 = temp_s0_839 + 8;
                            sp1AF = 1;
                            temp_s0_852 = temp_s0_848 + 8;
                            M2C_FIELD(temp_s0_839, s32 *, 8) = 0xF0000000;
                            temp_s0_858 = temp_s0_852 + 8;
                            M2C_FIELD(temp_s0_848, s32 *, 4) = 0x0703C000;
                            M2C_FIELD(temp_s0_852, s32 *, 4) = 0;
                            M2C_FIELD(temp_s0_848, s32 *, 8) = 0xE7000000;
                            M2C_FIELD(temp_s0_858, s32 *, 4) = 0x8000;
                            M2C_FIELD(temp_s0_852, s32 *, 8) = 0xE3001001;
                            var_s0_652 = temp_s0_858 + 8;
                        }
                        break;
                    case 1:                         /* switch 2 */
                        M2C_FIELD(temp_s0_674, s32 *, 8) = (s32) (((M2C_FIELD(arg0, u8 *, 0x47) & 7) << 0x15) | 0xFD000000 | 0x100000);
                        temp_s0_881 = var_s0_652 + 8;
                        M2C_FIELD(var_s0_652, s32 *, 4) = (s32) (sp1E8 + 0x80000000);
                        temp_s0_886 = temp_s0_881 + 8;
                        M2C_FIELD(var_s0_652, s32 *, 8) = (s32) (((M2C_FIELD(arg0, u8 *, 0x47) & 7) << 0x15) | 0xF5000000 | 0x100000);
                        M2C_FIELD(temp_s0_881, s32 *, 4) = 0x07080200;
                        temp_s0_896 = temp_s0_886 + 8;
                        M2C_FIELD(temp_s0_886, s32 *, 4) = 0;
                        M2C_FIELD(temp_s0_881, s32 *, 8) = 0xE6000000;
                        M2C_FIELD(temp_s0_886, s32 *, 8) = 0xF3000000;
                        temp_a2_902 = M2C_FIELD(arg0, u8 *, 0x44);
                        temp_s0_903 = temp_s0_896 + 8;
                        var_t0_904 = 0x7FF;
                        temp_a1_909 = ((s32) ((temp_a2_902 * M2C_FIELD(arg0, u8 *, 0x45)) + 1) >> 1) - 1;
                        if (temp_a1_909 < 0x7FF) {
                            var_t0_904 = temp_a1_909;
                        }
                        temp_v1_916 = (s32) temp_a2_902 / 8;
                        var_a2_922 = temp_v1_916;
                        if (temp_v1_916 <= 0) {
                            var_a2_922 = 1;
                        }
                        if (temp_v1_916 <= 0) {
                            var_v0_929 = 1;
                        } else {
                            var_v0_929 = temp_v1_916;
                        }
                        M2C_FIELD(temp_s0_896, s32 *, 4) = (s32) ((((s32) (var_a2_922 + 0x7FF) / var_v0_929) & 0xFFF) | 0x07000000 | ((var_t0_904 & 0xFFF) << 0xC));
                        M2C_FIELD(temp_s0_896, s32 *, 8) = 0xE7000000;
                        M2C_FIELD(temp_s0_903, s32 *, 4) = 0;
                        temp_s0_957 = temp_s0_903 + 8;
                        temp_s0_969 = temp_s0_957 + 8;
                        M2C_FIELD(temp_s0_903, s32 *, 8) = (s32) (((M2C_FIELD(arg0, u8 *, 0x47) & 7) << 0x15) | 0xF5000000 | 0x80000 | ((((s32) (M2C_FIELD(arg0, u8 *, 0x44) + 7) >> 3) & 0x1FF) << 9));
                        M2C_FIELD(temp_s0_957, s32 *, 4) = 0x80200;
                        M2C_FIELD(temp_s0_957, s32 *, 8) = 0xF2000000;
                        var_s0_652 = temp_s0_969 + 8;
                        M2C_FIELD(temp_s0_969, s32 *, 4) = (s32) (((((M2C_FIELD(arg0, u8 *, 0x44) - 1) * 4) & 0xFFF) << 0xC) | (((M2C_FIELD(arg0, u8 *, 0x45) - 1) * 4) & 0xFFF));
                        if (M2C_FIELD(arg0, u8 *, 0x47) == 2) {
                            M2C_FIELD(temp_s0_969, s32 *, 8) = 0xFD100000;
                            temp_s0_996 = var_s0_652 + 8;
                            M2C_FIELD(var_s0_652, void **, 4) = (void *) arg0->unk34[var_s3_546];
                            temp_s0_999 = temp_s0_996 + 8;
                            M2C_FIELD(var_s0_652, s32 *, 8) = 0xE8000000;
                            temp_s0_1003 = temp_s0_999 + 8;
                            M2C_FIELD(temp_s0_996, s32 *, 4) = 0;
                            M2C_FIELD(temp_s0_996, s32 *, 8) = 0xF5000100;
                            M2C_FIELD(temp_s0_999, s32 *, 4) = 0x07000000;
                            M2C_FIELD(temp_s0_1003, s32 *, 4) = 0;
                            M2C_FIELD(temp_s0_999, s32 *, 8) = 0xE6000000;
                            temp_s0_1012 = temp_s0_1003 + 8;
                            sp1AF = 1;
                            temp_s0_1016 = temp_s0_1012 + 8;
                            M2C_FIELD(temp_s0_1003, s32 *, 8) = 0xF0000000;
                            temp_s0_1022 = temp_s0_1016 + 8;
                            M2C_FIELD(temp_s0_1012, s32 *, 4) = 0x073FC000;
                            M2C_FIELD(temp_s0_1016, s32 *, 4) = 0;
                            M2C_FIELD(temp_s0_1012, s32 *, 8) = 0xE7000000;
                            M2C_FIELD(temp_s0_1022, s32 *, 4) = 0x8000;
                            M2C_FIELD(temp_s0_1016, s32 *, 8) = 0xE3001001;
                            var_s0_652 = temp_s0_1022 + 8;
                        }
                        break;
                    case 2:                         /* switch 2 */
                        M2C_FIELD(temp_s0_674, s32 *, 8) = (s32) (((M2C_FIELD(arg0, u8 *, 0x47) & 7) << 0x15) | 0xFD000000 | 0x100000);
                        temp_s0_1045 = var_s0_652 + 8;
                        M2C_FIELD(var_s0_652, s32 *, 4) = (s32) (sp1E8 + 0x80000000);
                        temp_s0_1050 = temp_s0_1045 + 8;
                        M2C_FIELD(var_s0_652, s32 *, 8) = (s32) (((M2C_FIELD(arg0, u8 *, 0x47) & 7) << 0x15) | 0xF5000000 | 0x100000);
                        M2C_FIELD(temp_s0_1045, s32 *, 4) = 0x07080200;
                        temp_s0_1060 = temp_s0_1050 + 8;
                        M2C_FIELD(temp_s0_1050, s32 *, 4) = 0;
                        M2C_FIELD(temp_s0_1045, s32 *, 8) = 0xE6000000;
                        M2C_FIELD(temp_s0_1050, s32 *, 8) = 0xF3000000;
                        temp_a2_1066 = M2C_FIELD(arg0, u8 *, 0x44);
                        temp_s0_1067 = temp_s0_1060 + 8;
                        var_t0_1068 = 0x7FF;
                        temp_a1_1072 = (temp_a2_1066 * M2C_FIELD(arg0, u8 *, 0x45)) - 1;
                        if (temp_a1_1072 < 0x7FF) {
                            var_t0_1068 = temp_a1_1072;
                        }
                        temp_t8_1079 = (s32) (temp_a2_1066 * 2) / 8;
                        if (temp_t8_1079 <= 0) {
                            var_a2_1087 = 1;
                        } else {
                            var_a2_1087 = temp_t8_1079;
                        }
                        if (temp_t8_1079 <= 0) {
                            var_v0_1094 = 1;
                        } else {
                            var_v0_1094 = temp_t8_1079;
                        }
                        M2C_FIELD(temp_s0_1060, s32 *, 4) = (s32) ((((s32) (var_a2_1087 + 0x7FF) / var_v0_1094) & 0xFFF) | 0x07000000 | ((var_t0_1068 & 0xFFF) << 0xC));
                        M2C_FIELD(temp_s0_1060, s32 *, 8) = 0xE7000000;
                        M2C_FIELD(temp_s0_1067, s32 *, 4) = 0;
                        temp_s0_1121 = temp_s0_1067 + 8;
                        temp_s0_1134 = temp_s0_1121 + 8;
                        M2C_FIELD(temp_s0_1067, s32 *, 8) = (s32) (((M2C_FIELD(arg0, u8 *, 0x47) & 7) << 0x15) | 0xF5000000 | 0x100000 | ((((s32) ((M2C_FIELD(arg0, u8 *, 0x44) * 2) + 7) >> 3) & 0x1FF) << 9));
                        M2C_FIELD(temp_s0_1121, s32 *, 4) = 0x80200;
                        M2C_FIELD(temp_s0_1121, s32 *, 8) = 0xF2000000;
                        var_s0_652 = temp_s0_1134 + 8;
                        M2C_FIELD(temp_s0_1134, s32 *, 4) = (s32) (((((M2C_FIELD(arg0, u8 *, 0x44) - 1) * 4) & 0xFFF) << 0xC) | (((M2C_FIELD(arg0, u8 *, 0x45) - 1) * 4) & 0xFFF));
                        break;
                    case 3:                         /* switch 2 */
                        M2C_FIELD(temp_s0_674, s32 *, 8) = (s32) (((M2C_FIELD(arg0, u8 *, 0x47) & 7) << 0x15) | 0xFD000000 | 0x180000);
                        temp_s0_1164 = var_s0_652 + 8;
                        M2C_FIELD(var_s0_652, s32 *, 4) = (s32) (sp1E8 + 0x80000000);
                        temp_s0_1169 = temp_s0_1164 + 8;
                        M2C_FIELD(var_s0_652, s32 *, 8) = (s32) (((M2C_FIELD(arg0, u8 *, 0x47) & 7) << 0x15) | 0xF5000000 | 0x180000);
                        M2C_FIELD(temp_s0_1164, s32 *, 4) = 0x07080200;
                        temp_s0_1179 = temp_s0_1169 + 8;
                        M2C_FIELD(temp_s0_1169, s32 *, 4) = 0;
                        M2C_FIELD(temp_s0_1164, s32 *, 8) = 0xE6000000;
                        M2C_FIELD(temp_s0_1169, s32 *, 8) = 0xF3000000;
                        temp_a2_1185 = M2C_FIELD(arg0, u8 *, 0x44);
                        temp_s0_1186 = temp_s0_1179 + 8;
                        var_t0_1187 = 0x7FF;
                        temp_a1_1191 = (temp_a2_1185 * M2C_FIELD(arg0, u8 *, 0x45)) - 1;
                        if (temp_a1_1191 < 0x7FF) {
                            var_t0_1187 = temp_a1_1191;
                        }
                        temp_t7_1198 = (s32) (temp_a2_1185 * 4) / 8;
                        if (temp_t7_1198 <= 0) {
                            var_a2_1206 = 1;
                        } else {
                            var_a2_1206 = temp_t7_1198;
                        }
                        if (temp_t7_1198 <= 0) {
                            var_v0_1213 = 1;
                        } else {
                            var_v0_1213 = temp_t7_1198;
                        }
                        M2C_FIELD(temp_s0_1179, s32 *, 4) = (s32) ((((s32) (var_a2_1206 + 0x7FF) / var_v0_1213) & 0xFFF) | 0x07000000 | ((var_t0_1187 & 0xFFF) << 0xC));
                        M2C_FIELD(temp_s0_1179, s32 *, 8) = 0xE7000000;
                        M2C_FIELD(temp_s0_1186, s32 *, 4) = 0;
                        temp_s0_1241 = temp_s0_1186 + 8;
                        temp_s0_1254 = temp_s0_1241 + 8;
                        M2C_FIELD(temp_s0_1186, s32 *, 8) = (s32) (((M2C_FIELD(arg0, u8 *, 0x47) & 7) << 0x15) | 0xF5000000 | 0x180000 | ((((s32) ((M2C_FIELD(arg0, u8 *, 0x44) * 2) + 7) >> 3) & 0x1FF) << 9));
                        M2C_FIELD(temp_s0_1241, s32 *, 4) = 0x80200;
                        M2C_FIELD(temp_s0_1241, s32 *, 8) = 0xF2000000;
                        var_s0_652 = temp_s0_1254 + 8;
                        M2C_FIELD(temp_s0_1254, s32 *, 4) = (s32) (((((M2C_FIELD(arg0, u8 *, 0x44) - 1) * 4) & 0xFFF) << 0xC) | (((M2C_FIELD(arg0, u8 *, 0x45) - 1) * 4) & 0xFFF));
                        break;
                    }
                }
                D_global_asm_807F600C = sp1E8;
                break;
            case 1:                                 /* switch 1 */
                temp_s0_1283 = var_s0_652 + 8;
                M2C_FIELD(temp_s0_642, s32 *, 8) = 0xFC272C03;
                M2C_FIELD(var_s0_652, s32 *, 4) = 0x1F1C93F8;
                temp_s0_1287 = temp_s0_1283 + 8;
                M2C_FIELD(temp_s0_1283, s32 *, 4) = -1;
                M2C_FIELD(var_s0_652, s32 *, 8) = 0xD7000002;
                temp_s0_1296 = temp_s0_1287 + 8;
                M2C_FIELD(temp_s0_1283, s32 *, 8) = 0xE3000F00;
                M2C_FIELD(temp_s0_1287, s32 *, 4) = 0;
                M2C_FIELD(temp_s0_1287, s32 *, 8) = 0xFD100000;
                temp_s0_1303 = temp_s0_1296 + 8;
                temp_s0_1305 = temp_s0_1303 + 8;
                M2C_FIELD(temp_s0_1296, s32 *, 4) = sp1E8;
                M2C_FIELD(temp_s0_1296, s32 *, 8) = 0xF5100000;
                M2C_FIELD(temp_s0_1303, s32 *, 4) = 0x07000000;
                temp_s0_1311 = temp_s0_1305 + 8;
                M2C_FIELD(temp_s0_1305, s32 *, 4) = 0;
                M2C_FIELD(temp_s0_1303, s32 *, 8) = 0xE6000000;
                M2C_FIELD(temp_s0_1305, s32 *, 8) = 0xF3000000;
                temp_a2_1317 = M2C_FIELD(arg0, u8 *, 0x44);
                temp_s0_1318 = temp_s0_1311 + 8;
                var_t0_1319 = 0x7FF;
                temp_v1_1324 = ((s32) (temp_a2_1317 * M2C_FIELD(arg0, u8 *, 0x45) * 2) >> 1) - 1;
                if (temp_v1_1324 < 0x7FF) {
                    var_t0_1319 = temp_v1_1324;
                }
                temp_t9_1332 = (s32) (temp_a2_1317 * 2) / 8;
                if (temp_t9_1332 <= 0) {
                    var_a2_1340 = 1;
                } else {
                    var_a2_1340 = temp_t9_1332;
                }
                if (temp_t9_1332 <= 0) {
                    var_v0_1347 = 1;
                } else {
                    var_v0_1347 = temp_t9_1332;
                }
                M2C_FIELD(temp_s0_1311, s32 *, 4) = (s32) ((((s32) (var_a2_1340 + 0x7FF) / var_v0_1347) & 0xFFF) | 0x07000000 | ((var_t0_1319 & 0xFFF) << 0xC));
                M2C_FIELD(temp_s0_1311, s32 *, 8) = 0xFD100000;
                temp_s0_1374 = temp_s0_1318 + 8;
                temp_s0_1376 = temp_s0_1374 + 8;
                M2C_FIELD(temp_s0_1318, s32 *, 4) = sp1E4;
                M2C_FIELD(temp_s0_1318, s32 *, 8) = 0xE8000000;
                M2C_FIELD(temp_s0_1374, s32 *, 4) = 0;
                temp_s0_1382 = temp_s0_1376 + 8;
                M2C_FIELD(temp_s0_1374, s32 *, 8) = 0xF5100100;
                M2C_FIELD(temp_s0_1376, s32 *, 4) = 0x07000000;
                temp_s0_1388 = temp_s0_1382 + 8;
                M2C_FIELD(temp_s0_1382, s32 *, 4) = 0;
                M2C_FIELD(temp_s0_1376, s32 *, 8) = 0xE6000000;
                M2C_FIELD(temp_s0_1382, s32 *, 8) = 0xF3000000;
                temp_a2_1394 = M2C_FIELD(arg0, u8 *, 0x44);
                temp_s0_1395 = temp_s0_1388 + 8;
                var_t0_1398 = 0x7FF;
                temp_v1_1402 = ((s32) (temp_a2_1394 * M2C_FIELD(arg0, u8 *, 0x45) * 2) >> 1) - 1;
                if (temp_v1_1402 < 0x7FF) {
                    var_t0_1398 = temp_v1_1402;
                }
                temp_t7_1410 = (s32) (temp_a2_1394 * 2) / 8;
                if (temp_t7_1410 <= 0) {
                    var_a2_1418 = 1;
                } else {
                    var_a2_1418 = temp_t7_1410;
                }
                if (temp_t7_1410 <= 0) {
                    var_v0_1425 = 1;
                } else {
                    var_v0_1425 = temp_t7_1410;
                }
                M2C_FIELD(temp_s0_1388, s32 *, 4) = (s32) ((((s32) (var_a2_1418 + 0x7FF) / var_v0_1425) & 0xFFF) | 0x07000000 | ((var_t0_1398 & 0xFFF) << 0xC));
                temp_s0_1450 = temp_s0_1395 + 8;
                M2C_FIELD(temp_s0_1388, s32 *, 8) = (s32) (((((s32) M2C_FIELD(arg0, u8 *, 0x44) / 4) & 0x1FF) << 9) | 0xF5100000);
                M2C_FIELD(temp_s0_1395, s32 *, 4) = 0x80200;
                M2C_FIELD(temp_s0_1395, s32 *, 8) = 0xF2002002;
                temp_s0_1466 = temp_s0_1450 + 8;
                M2C_FIELD(temp_s0_1450, s32 *, 4) = (s32) ((((((M2C_FIELD(arg0, u8 *, 0x44) - 1) * 4) + 2) & 0xFFF) << 0xC) | ((((M2C_FIELD(arg0, u8 *, 0x45) - 1) * 4) + 2) & 0xFFF));
                temp_s0_1481 = temp_s0_1466 + 8;
                M2C_FIELD(temp_s0_1450, s32 *, 8) = (s32) (((((s32) M2C_FIELD(arg0, u8 *, 0x44) / 4) & 0x1FF) << 9) | 0xF5100000 | 0x100);
                M2C_FIELD(temp_s0_1466, s32 *, 4) = 0x01080200;
                M2C_FIELD(temp_s0_1466, s32 *, 8) = 0xF2002002;
                var_s0_652 = temp_s0_1481 + 8;
                M2C_FIELD(temp_s0_1481, s32 *, 4) = (s32) ((((((M2C_FIELD(arg0, u8 *, 0x44) - 1) * 4) + 2) & 0xFFF) << 0xC) | 0x01000000 | ((((M2C_FIELD(arg0, u8 *, 0x45) - 1) * 4) + 2) & 0xFFF));
                D_global_asm_807F600C = 0;
                break;
            }
            M2C_FIELD(var_s0_652, s32 *, 0) = 0x01004008;
            sp7C = var_s0_652;
            temp_s0_1527 = var_s0_652 + 8;
            M2C_FIELD(var_s0_652, u32 *, 4) = osVirtualToPhysical(arg0->unk1C + (sp1B4 * 0x10));
            M2C_FIELD(temp_s0_1527, s32 *, 4) = 0x406;
            M2C_FIELD(var_s0_652, s32 *, 8) = 0x06000204;
            sp1B4 += 4;
            D_global_asm_807F6009 = 2;
            var_s3_546 += 1;
            var_s0_306 = temp_s0_1527 + 8;
        } while (var_s3_546 < (s32) arg0->unk20);
    }
    temp_s0_1554 = var_s0_306 + 8;
    M2C_FIELD(var_s0_306, s32 *, 0) = 0xD8380002;
    M2C_FIELD(var_s0_306, s32 *, 4) = 0x40;
    temp_s0_1559 = temp_s0_1554 + 8;
    M2C_FIELD(temp_s0_1554, s32 *, 4) = 0;
    M2C_FIELD(var_s0_306, s32 *, 8) = 0xE7000000;
    temp_s0_1565 = temp_s0_1559 + 8;
    M2C_FIELD(temp_s0_1554, s32 *, 8) = 0xE3000A01;
    M2C_FIELD(temp_s0_1559, s32 *, 4) = 0;
    M2C_FIELD(temp_s0_1565, s32 *, 4) = 0x10000;
    M2C_FIELD(temp_s0_1559, s32 *, 8) = 0xE3000F00;
    var_s0_1576 = temp_s0_1565 + 8;
    if (sp1AF != 0) {
        M2C_FIELD(temp_s0_1565, s32 *, 8) = 0xE3001001;
        M2C_FIELD(var_s0_1576, s32 *, 4) = 0;
        var_s0_1576 += 8;
    }
    M2C_FIELD(var_s0_1576, s32 *, 0) = 0xE2001D00;
    M2C_FIELD(var_s0_1576, s32 *, 4) = 0;
    return var_s0_1576 + 8;
}
#endif

// Jumptable
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_806392BC)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_806392BC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_807FC952;

void func_global_asm_806392BC(s16 arg0, s8 *arg1, s16 *arg2) {
    s32 var_v0_50;

    var_v0_50 = 0;
    switch (arg0) {                                 /* irregular */
    case 0x24:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_DIDDY) {
block_52:
            var_v0_50 = 1;
        }
        break;
    case 0x1D:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_DK) {
            goto block_52;
        }
        break;
    case 0x1C:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_TINY) {
            goto block_52;
        }
        break;
    case 0x23:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_LANKY) {
            goto block_52;
        }
        break;
    case 0x27:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_CHUNKY) {
            goto block_52;
        }
        break;
    case 0xD:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_DK) {
            goto block_52;
        }
        break;
    case 0xA:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_DIDDY) {
            goto block_52;
        }
        break;
    case 0x16:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_TINY) {
            goto block_52;
        }
        break;
    case 0x1E:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_LANKY) {
            goto block_52;
        }
        break;
    case 0x1F:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_CHUNKY) {
            goto block_52;
        }
        break;
    case 0x2B:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_DK) {
            goto block_52;
        }
        break;
    case 0x208:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_DIDDY) {
            goto block_52;
        }
        break;
    case 0x207:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_TINY) {
            goto block_52;
        }
        break;
    case 0x205:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_LANKY) {
            goto block_52;
        }
        break;
    case 0x206:
        if (character_change_array[cc_player_index].playerPointer->unk58 != ACTOR_CHUNKY) {
            goto block_52;
        }
        break;
    case 0x11:
        if ((*(&D_global_asm_807FC952 + ((cc_player_index * 0x306) + (current_character_index[cc_player_index] * 0x5E))) & 3) != 3) {
            goto block_52;
        }
        break;
    case 0x8F:
        if (!(*(&D_global_asm_807FC952 + ((cc_player_index * 0x306) + (current_character_index[cc_player_index] * 0x5E))) & 1)) {
            goto block_52;
        }
        break;
    case 0x98:
        if (!(M2C_FIELD(character_change_array[cc_player_index].playerPointer->AAD_as_array[0], s32 *, 0x1F4) & 1)) {
            goto block_52;
        }
        break;
    case 0x8E:
        if (!(M2C_FIELD(character_change_array[cc_player_index].playerPointer->AAD_as_array[0], s32 *, 0x1F4) & 2)) {
            goto block_52;
        }
        break;
    }
    if (var_v0_50 != 0) {
        *arg1 = 0;
        if (*arg2 >= 0x65) {
            *arg2 = 0x64;
        }
    }
}
#endif

void func_global_asm_806398E4(s32 propIndex, u8 arg1, u8 arg2) {
    PropModel *temp_v0;

    if (arg1 == 1) {
        propIndex = func_global_asm_80659470(propIndex);
    }
    temp_v0 = D_global_asm_807F6000[propIndex].model_pointer;
    if (arg2 != 0) {
        temp_v0->unk4E |= 1;
    } else {
        temp_v0->unk4E &= 0xFFFE;
    }
    temp_v0->unk4E &= 0xFFFD;
}

#if 1 // NMDRAFT func_global_asm_80639968
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_80639968.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80639968(void *arg0) {
    void *sp60;
    void *sp5C;
    u8 sp5B;
    s16 sp58;
    Struct80639CD0 *var_s0_13;
    s32 *temp_v1_145;
    s32 *temp_v1_157;
    void *temp_v0_38;
    void *temp_v0_63;
    void *temp_v1_125;
    void *temp_v1_134;
    void *var_v0_124;

    var_s0_13 = M2C_FIELD(arg0, Struct80639CD0 **, 0xB8);
    if (var_s0_13 != NULL) {
        do {
            func_global_asm_80639CD0(var_s0_13, &sp60, &sp5C, &sp5B, &sp58);
            temp_v0_38 = *(var_s0_13 + (D_global_asm_807444FC * 0xC));
            if (temp_v0_38 != NULL) {
                M2C_FIELD(temp_v0_38, void **, 4) = sp60;
                if (sp5B == 0) {
                    M2C_FIELD(*(var_s0_13 + (D_global_asm_807444FC * 0xC)), s32 *, 0x30) = (s32) ((M2C_FIELD(var_s0_13, s16 *, 0x34) << 0xC) | 0xF2000000 | M2C_FIELD(var_s0_13, s16 *, 0x36));
                }
            }
            temp_v0_63 = M2C_FIELD((var_s0_13 + (D_global_asm_807444FC * 0xC)), void **, 0x18);
            if (temp_v0_63 != NULL) {
                M2C_FIELD(temp_v0_63, void **, 4) = sp60;
                if (sp5B == 0) {
                    M2C_FIELD(M2C_FIELD((var_s0_13 + (D_global_asm_807444FC * 0xC)), void **, 0x18), s32 *, 0x30) = (s32) ((M2C_FIELD(var_s0_13, s16 *, 0x34) << 0xC) | 0xF2000000 | M2C_FIELD(var_s0_13, s16 *, 0x36));
                }
            }
            if (object_timer != var_s0_13->unk30) {
                M2C_FIELD(var_s0_13, s16 *, 0x34) = (s16) (M2C_FIELD(var_s0_13, s16 *, 0x34) + M2C_FIELD(var_s0_13, s16 *, 0x38));
                if (M2C_FIELD(var_s0_13, s16 *, 0x34) >= 0x1000) {
                    M2C_FIELD(var_s0_13, s16 *, 0x34) = 0;
                }
                if (M2C_FIELD(var_s0_13, s16 *, 0x34) < 0) {
                    M2C_FIELD(var_s0_13, s16 *, 0x34) = 0xFFF;
                }
                M2C_FIELD(var_s0_13, s16 *, 0x36) = (s16) (M2C_FIELD(var_s0_13, s16 *, 0x36) + M2C_FIELD(var_s0_13, s16 *, 0x3A));
                if (M2C_FIELD(var_s0_13, s16 *, 0x36) >= 0x1000) {
                    M2C_FIELD(var_s0_13, s16 *, 0x36) = 0;
                }
                if (M2C_FIELD(var_s0_13, s16 *, 0x36) < 0) {
                    M2C_FIELD(var_s0_13, s16 *, 0x36) = 0xFFF;
                }
            }
            if (sp5B != 0) {
                var_v0_124 = var_s0_13 + (D_global_asm_807444FC * 0xC);
                temp_v1_125 = M2C_FIELD(var_v0_124, void **, 4);
                if (temp_v1_125 != NULL) {
                    M2C_FIELD(temp_v1_125, void **, 4) = sp5C;
                    var_v0_124 = var_s0_13 + (D_global_asm_807444FC * 0xC);
                }
                temp_v1_134 = M2C_FIELD(var_v0_124, void **, 0x1C);
                if (temp_v1_134 != NULL) {
                    M2C_FIELD(temp_v1_134, void **, 4) = sp5C;
                    var_v0_124 = var_s0_13 + (D_global_asm_807444FC * 0xC);
                }
                temp_v1_145 = M2C_FIELD(var_v0_124, s32 **, 8);
                if (temp_v1_145 != NULL) {
                    *temp_v1_145 = sp58 + 0xFA000000;
                    var_v0_124 = var_s0_13 + (D_global_asm_807444FC * 0xC);
                }
                temp_v1_157 = M2C_FIELD(var_v0_124, s32 **, 0x20);
                if (temp_v1_157 != NULL) {
                    *temp_v1_157 = sp58 + 0xFA000000;
                }
            }
            var_s0_13->unk30 = (s32) object_timer;
            var_s0_13 = M2C_FIELD(var_s0_13, Struct80639CD0 **, 0xD4);
        } while (var_s0_13 != NULL);
    }
}
#endif

typedef struct {
    u8 unk0[0x30 - 0x0];
    s32 unk30;
    u8 unk34[0x44 - 0x34];
    s32 unk44;
    u8 unk48[0xD4 - 0x48];
    s32 unkD4;
} Struct80639C04_arg0_unk50;

typedef struct {
    u8 unk0[0x24 - 0x0];
    s32 unk24[1];
    u8 unk28[0x50 - 0x28];
    Struct80639C04_arg0_unk50 *unk50;
} Struct80639C04_arg0;

typedef struct {
    u8 unk0[0x30 - 0x0];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    void *unk3C;
    void *unk40;
    s32 unk44;
    u8 unk48;
    u8 unk49;
    u8 unk4A;
    u8 unk4B;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C[1]; // TODO: How many?
    u8 unk60[0xD0 - 0x60];
    u8 unkD0;
} Struct80639CD0;

void func_global_asm_80639CD0(Struct80639CD0 *arg0, void **arg1, void **arg2, u8 *arg3, s16 *arg4);

void func_global_asm_80639C04(Struct80639C04_arg0 *arg0, s32 arg1, s32 *arg2, s32 arg3, s8 *arg4, s32 arg5) {
    s32 temp_v1;
    s32 found;
    Struct80639C04_arg0_unk50 *current;

    current = arg0->unk50;
    if (current != NULL) {
        temp_v1 = arg0->unk24[arg1];
        found = FALSE;
        while (current != NULL && !found) {
            if (temp_v1 == current->unk44) {
                found = TRUE;
            } else {
                current = current->unkD4;
            }
        }
        if (found) {
            func_global_asm_80639CD0(current, arg2, arg3, arg4, arg5);
            current->unk30 = object_timer;
        } else {
            *arg4 = 0;
            *arg2 = temp_v1;
        }
    } else {
        *arg4 = 0;
        *arg2 = arg0->unk24[arg1];
    }
}

void func_global_asm_80639CD0(Struct80639CD0 *arg0, void **arg1, void **arg2, u8 *arg3, s16 *arg4) {
    u8 var_v1;
    s32 sp30;
    s32 sp2C;

    if (object_timer == arg0->unk30) {
        var_v1 = 0;
    } else {
        var_v1 = func_global_asm_80639F1C(arg0, &sp30, &sp2C);
    }
    if (var_v1 || arg0->unk3C == NULL) {
        if (arg0->unk4A) {
            if (!(arg0->unk40 != NULL && !arg0->unk49)) {
                if (arg0->unk3C != NULL) {
                    func_global_asm_8066B434(arg0->unk3C, 0xFCB, 7);
                }
                if (arg0->unkD0) {
                    func_global_asm_8066B0DC();
                }
                arg0->unk3C = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, arg0->unk5C[sp30], 0, 0);
                if (arg0->unk40 != NULL) {
                    func_global_asm_8066B434(arg0->unk40, 0xFCE, 7);
                }
                if (arg0->unkD0) {
                    func_global_asm_8066B0DC();
                }
                arg0->unk40 = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, arg0->unk5C[sp2C], 0, 0);
            } else {
                if (arg0->unk3C != NULL) {
                    func_global_asm_8066B434(arg0->unk3C, 0xFD5, 7);
                }
                arg0->unk3C = arg0->unk40;
                if (arg0->unkD0) {
                    func_global_asm_8066B0DC();
                }
                arg0->unk40 = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, arg0->unk5C[sp2C], 0, 0);
            }
        } else {
            if (arg0->unk3C != NULL) {
                func_global_asm_8066B434(arg0->unk3C, 0xFDF, 7);
            }
            if (arg0->unkD0) {
                func_global_asm_8066B0DC();
            }
            arg0->unk3C = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, arg0->unk5C[sp30], 0, 0);
        }
    }
    arg0->unk49 = 0;
    *arg3 = arg0->unk4A;
    if (arg0->unk4A != 0) {
        *arg4 = ((f32)arg0->unk50 / arg0->unk4C) * 255.0f;
    }
    *arg1 = arg0->unk3C;
    *arg2 = arg0->unk40;
}

s32 func_global_asm_80639F1C(PropModel50_B8 *arg0, s32 *arg1, s32 *arg2) {
    s32 new_var;
    s32 new_var2;
    s32 var_v1;
    s32 temp;

    var_v1 = FALSE;
    new_var = TRUE;
    switch (arg0->unk48) {
        case 1:
            if (arg0->unk4C == (++arg0->unk50)) {
                arg0->unk50 = 0;
                if (arg0->unk58 == (++arg0->unk54)) {
                    arg0->unk54 = 0;
                }
                var_v1 = new_var;
            }
            break;

        case 0:
            if (arg0->unk49) {
                var_v1 = new_var;
            }
            break;
    }

    *arg1 = arg0->unk54;
    temp = arg0->unk54 + new_var;
    if ((arg0->unk54 + new_var) == arg0->unk58) {
        *arg2 = 0;
    } else {
        new_var2 = arg0->unk54;
        *arg2 = new_var2 + new_var;
    }
    return var_v1;
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80639FC0)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_80639FC0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80639FC0(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 *arg6, f32 *arg7, f32 *arg8, u8 arg9) {
    f32 sp4C;
    s16 sp4A;
    f32 sp28;
    f32 sp24;
    f32 temp_f0_217;
    f32 temp_f0_232;
    f32 temp_f0_61;
    f32 temp_f0_66;
    f32 temp_f14_60;
    f32 var_f2_225;
    f32 var_f2_242;
    f32 var_f2_72;
    s16 var_a0_264;
    s16 var_v1_108;
    s32 temp_v1_260;

    if (arg9 == 0) {
        temp_f14_60 = arg3 - arg0;
        temp_f0_61 = arg5 - arg2;
        sp28 = temp_f14_60;
        sp24 = temp_f0_61;
        temp_f0_66 = sqrtf((temp_f14_60 * temp_f14_60) + (temp_f0_61 * temp_f0_61));
        var_f2_72 = temp_f0_66;
        if ((f64) temp_f0_66 < 1.0) {
            var_f2_72 = 1.0f;
        }
        if ((arg0 <= arg3) && (arg2 <= arg5)) {
            sp4C = var_f2_72;
            sp4A = (s16) (func_global_asm_80611E60((s32) (((f64) temp_f14_60 * 65535.9) / (f64) var_f2_72)) >> 4);
        }
        var_v1_108 = sp4A;
        if ((arg0 <= arg3) && (arg5 < arg2)) {
            sp4C = var_f2_72;
            var_v1_108 = (func_global_asm_80611E60((s32) (((f64) (arg2 - arg5) * 65535.9) / (f64) var_f2_72)) >> 4) + 0x400;
        }
        if ((arg3 < arg0) && (arg5 < arg2)) {
            sp4C = var_f2_72;
            var_v1_108 = (func_global_asm_80611E60((s32) (((f64) (arg0 - arg3) * 65535.9) / (f64) var_f2_72)) >> 4) + 0x800;
        }
        if ((arg3 < arg0) && (arg2 <= arg5)) {
            var_v1_108 = (func_global_asm_80611E60((s32) (((f64) sp24 * 65535.9) / (f64) var_f2_72)) >> 4) + 0xC00;
        }
        *arg8 = 0.0f;
        *arg6 = 0.0f;
        *arg7 = (f32) (((f64) var_v1_108 / 4095.0) * 360.0);
        return;
    }
    temp_f0_217 = func_global_asm_80715E38(arg3, arg4, arg5, arg0, arg1, arg2);
    var_f2_225 = temp_f0_217;
    if ((f64) temp_f0_217 < 0.1) {
        var_f2_225 = 1.0f;
    }
    temp_f0_232 = (arg4 - arg1) / var_f2_225;
    if (temp_f0_232 > 0.0f) {
        var_f2_242 = temp_f0_232;
    } else {
        var_f2_242 = -temp_f0_232;
    }
    sp24 = temp_f0_232;
    temp_v1_260 = func_global_asm_80611E60((s32) (f32) (s32) ((f64) var_f2_242 * 65536.0)) >> 4;
    var_a0_264 = (s16) temp_v1_260;
    if (temp_f0_232 >= 0.0f) {
        var_a0_264 = 0xFFF - temp_v1_260;
    }
    *arg6 = (f32) (((f64) var_a0_264 / 4095.0) * 360.0);
    *arg7 = func_global_asm_80665E48(arg3, arg5, arg0, arg2) * 57.295776f;
    *arg8 = 0.0f;
}
#endif

#if 1 // NMDRAFT func_global_asm_8063A38C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_8063A38C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_80639FC0(f32, f32, f32, f32, f32, f32, M2C_UNK *, f32 *, M2C_UNK *, s32); /* extern */

s32 func_global_asm_8063A38C(Chunk14 *arg0, Chunk14 *arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 spCC;
    f32 spC8;
    f32 spC4;
    f32 spB8;
    PropModel50_B8 *spA4;
    M2C_UNK sp9C;
    f32 sp98;
    M2C_UNK sp94;
    Chunk14 *var_s3_15;
    PropModel *temp_s1_56;
    PropModel *temp_v0_89;
    PropModel50_B8 *var_s0_47;
    PropModel54_BC *var_s2_55;
    Struct8063A848 *var_s5_32;
    f32 temp_f0_107;
    f32 temp_f0_137;
    f32 temp_f12_111;
    f32 temp_f14_118;
    f32 temp_f2_109;
    f32 var_f22_43;
    f32 var_f24_42;
    f32 var_f26_41;
    f32 var_f28_40;
    f32 var_f2_143;
    s16 temp_v0_105;
    s16 temp_v0_123;
    s16 temp_v0_148;
    s16 temp_v1_198;
    s32 temp_v0_231;
    s32 var_s4_34;
    s32 var_v0_203;
    u8 temp_t4_139;
    u8 temp_v0_48;

    var_s3_15 = arg0;
    var_s5_32 = NULL;
    var_s4_34 = 0;
    if (arg0 == NULL) {
        var_s3_15 = arg1;
        var_s4_34 = 1;
    }
    if (var_s3_15 != NULL) {
        var_f28_40 = spB8;
        var_f26_41 = spC4;
        var_f24_42 = spC8;
        var_f22_43 = spCC;
        var_s0_47 = spA4;
        do {
            temp_v0_48 = var_s3_15->unk24;
            if (temp_v0_48 != 1) {
                if (temp_v0_48 != 2) {
                    var_s2_55 = NULL;
                } else {
                    temp_s1_56 = var_s3_15->unk0;
                    if (temp_s1_56->unk4E & 0x10) {
                        var_s2_55 = NULL;
                    } else {
                        var_f22_43 = temp_s1_56->unk0[0];
                        var_f26_41 = temp_s1_56->unk0[2];
                        var_s2_55 = temp_s1_56->unk54;
                        var_s0_47 = temp_s1_56->unk50;
                        var_f24_42 = temp_s1_56->unk0[1] - temp_s1_56->unk10[0];
                        func_global_asm_80639FC0(var_f22_43, var_f24_42, var_f26_41, arg2, arg3, arg4, &sp9C, &sp98, &sp94, 0);
                        var_f28_40 = temp_s1_56->unk0[3];
                    }
                }
            } else {
                temp_v0_89 = var_s3_15->unk0;
                var_s2_55 = temp_v0_89->unkBC;
                var_s0_47 = temp_v0_89->unkB8;
                var_f22_43 = temp_v0_89->unk0[0];
                var_f26_41 = temp_v0_89->unk0[2];
                sp98 = temp_v0_89->unk10[1];
                var_f28_40 = temp_v0_89->unk0[3];
                var_f24_42 = temp_v0_89->unk0[1] - temp_v0_89->unk10[3];
            }
            if (var_s2_55 != NULL) {
                temp_v0_105 = var_s2_55->unk2C;
                temp_f0_107 = arg2 - var_f22_43;
                temp_f2_109 = arg3 - var_f24_42;
                temp_f12_111 = arg4 - var_f26_41;
                temp_f14_118 = (temp_f0_107 * temp_f0_107) + (temp_f2_109 * temp_f2_109) + (temp_f12_111 * temp_f12_111);
                if (temp_f14_118 < (f32) (temp_v0_105 * temp_v0_105)) {
                    temp_v0_123 = var_s2_55->unk2A;
                    if (temp_f14_118 < (f32) (temp_v0_123 * temp_v0_123)) {
                        var_s2_55->unk2F = var_s2_55->unk2E;
                    } else {
                        temp_f0_137 = sqrtf(temp_f14_118);
                        temp_t4_139 = var_s2_55->unk2E;
                        var_f2_143 = (f32) temp_t4_139;
                        if ((s32) temp_t4_139 < 0) {
                            var_f2_143 += 4294967296.0f;
                        }
                        temp_v0_148 = var_s2_55->unk2A;
                        var_s2_55->unk2F = (u8) (u32) (var_f2_143 - ((var_f2_143 * (temp_f0_137 - (f32) temp_v0_148)) / (f32) (var_s2_55->unk2C - temp_v0_148)));
                    }
                    temp_v1_198 = var_s2_55->unk24;
                    if (temp_v1_198 != -1) {
                        var_v0_203 = 0;
                        if (var_s0_47 != NULL) {
loop_20:
                            if (temp_v1_198 == var_s0_47->unk5C) {
                                var_v0_203 = 1;
                            } else {
                                var_s0_47 = var_s0_47->next;
                            }
                            if ((var_v0_203 == 0) && (var_s0_47 != NULL)) {
                                goto loop_20;
                            }
                        }
                        var_s2_55->unk26 = (s16) (s32) sp98;
                        temp_v0_231 = var_s0_47->unk58;
                        var_s2_55->unk26 = (s16) (s32) ((f64) var_s2_55->unk26 + ((f64) ((s32) (var_s0_47->unk54 * 0x168) / temp_v0_231) + ((((f64) var_s0_47->unk50 * 360.0) / (f64) temp_v0_231) / (f64) var_s0_47->unk4C)));
                    } else {
                        var_s2_55->unk26 = (s16) (s32) sp98;
                    }
                    var_s2_55->unk14 = M2C_BITWISE(s32, var_f22_43);
                    var_s2_55->unk26 += var_s2_55->unk28;
                    var_s2_55->unk18 = M2C_BITWISE(s32, var_f24_42);
                    var_s2_55->unk1C = M2C_BITWISE(s32, var_f26_41);
                    var_s2_55->unk34 = 0;
                    M2C_FIELD(var_s2_55, s16 *, 0x10) = (s16) (s32) ((f32) var_s2_55->unkC * var_f28_40);
                    M2C_FIELD(var_s2_55, s16 *, 0x12) = (s16) (s32) ((f32) var_s2_55->unkE * var_f28_40);
                    var_s5_32 = func_global_asm_8063A848(var_s5_32, (Struct8063A848 *) var_s2_55);
                }
            }
            var_s3_15 = var_s3_15->next;
            if ((var_s3_15 == NULL) && (var_s4_34 == 0)) {
                var_s3_15 = arg1;
                var_s4_34 = 1;
            }
        } while (var_s3_15 != NULL);
        spB8 = var_f28_40;
        spC4 = var_f26_41;
        spC8 = var_f24_42;
        spCC = var_f22_43;
        spA4 = var_s0_47;
    }
    return (s32) var_s5_32;
}
#endif

typedef struct Struct8063A848 {
    u32 unk0;
    u8 pad4[0x34 - 0x4];
    struct Struct8063A848 *unk34;
} Struct8063A848;

Struct8063A848 *func_global_asm_8063A848(Struct8063A848 *arg0, Struct8063A848 *arg1) {
    Struct8063A848 *prev;
    Struct8063A848 *head;
    s32 inserted;

    prev = NULL;
    head = arg0;
    inserted = FALSE;
    while ((arg0 != NULL) && !inserted) {
        if (!(arg0->unk0 < arg1->unk0)) {
            inserted = TRUE;
            arg1->unk34 = arg0;
            if (prev != NULL) {
                prev->unk34 = arg1;
            } else {
                head = arg1;
            }
        }
        prev = arg0;
        if (!inserted) {
            arg0 = arg0->unk34;
        }
    }
    if (!inserted) {
        if (prev == NULL) {
            head = arg1;
        } else {
            prev->unk34 = arg1;
        }
    }
    return head;
}

void func_global_asm_8063A8C4(s16 arg0, u8 arg1, f32 arg2) {
    PropModel *temp_v1;
    PropModel54_BC *phi_v0;

    if (arg1 == 1) {
        arg0 = func_global_asm_80659470(arg0);
    }
    temp_v1 = D_global_asm_807F6000[arg0].model_pointer;
    if (D_global_asm_807F6000[arg0].unk86 != 1) {
        if (D_global_asm_807F6000[arg0].unk86 != 2) {

        } else {
            phi_v0 = temp_v1->unk54;
        }
    } else {
        phi_v0 = temp_v1->unkBC;
    }
    if (phi_v0 != NULL) {
        phi_v0->unk4 = arg2;
    }
}

// Displaylist stuff
#if 1 // NMDRAFT func_global_asm_8063A968
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_8063A968.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void *func_global_asm_8063A968(void *arg0, void *arg1) {
    s32 sp1BC;
    void *sp1B8;
    void *sp1B4;
    s32 sp1A8;
    s32 sp1A4;
    void *sp94;
    void *sp90;
    Mtx *sp74;
    Mtx *temp_a1_708;
    f32 temp_f0_611;
    s32 temp_a2_233;
    s32 temp_a2_357;
    s32 temp_a2_481;
    s32 temp_t5_488;
    s32 temp_v1_240;
    s32 temp_v1_364;
    s32 var_a2_248;
    s32 var_a2_372;
    s32 var_a2_496;
    s32 var_a3_228;
    s32 var_a3_352;
    s32 var_a3_477;
    s32 var_s7_40;
    s32 var_v0_255;
    s32 var_v0_379;
    s32 var_v0_503;
    s32 var_v1_87;
    u32 temp_s2_96;
    u8 temp_a1_226;
    u8 temp_a1_350;
    u8 temp_a1_475;
    u8 temp_v0_182;
    void *temp_s0_127;
    void *temp_s0_143;
    void *temp_s0_162;
    void *temp_s0_196;
    void *temp_s0_208;
    void *temp_s0_218;
    void *temp_s0_227;
    void *temp_s0_283;
    void *temp_s0_296;
    void *temp_s0_327;
    void *temp_s0_332;
    void *temp_s0_342;
    void *temp_s0_351;
    void *temp_s0_407;
    void *temp_s0_421;
    void *temp_s0_42;
    void *temp_s0_452;
    void *temp_s0_457;
    void *temp_s0_467;
    void *temp_s0_46;
    void *temp_s0_476;
    void *temp_s0_52;
    void *temp_s0_532;
    void *temp_s0_546;
    void *temp_s0_61;
    void *temp_s0_65;
    void *temp_s0_717;
    void *temp_s0_724;
    void *temp_s0_72;
    void *temp_s0_739;
    void *temp_v0_102;
    void *temp_v0_97;
    void *var_s0_134;
    void *var_s0_23;
    void *var_s1_24;
    void *var_s2_124;
    void *var_v0_89;

    var_s0_23 = arg0;
    var_s1_24 = arg1;
    sp1BC = 0;
    sp1A8 = 0;
    sp1A4 = 0;
    var_s7_40 = 1;
    if (arg1 != NULL) {
        temp_s0_42 = arg0 + 8;
        M2C_FIELD(arg0, s32 *, 0) = 0xE7000000;
        M2C_FIELD(arg0, s32 *, 4) = 0;
        temp_s0_46 = temp_s0_42 + 8;
        M2C_FIELD(arg0, s32 *, 8) = 0xE3000A01;
        M2C_FIELD(temp_s0_42, s32 *, 4) = 0;
        temp_s0_52 = temp_s0_46 + 8;
        M2C_FIELD(temp_s0_42, s32 *, 8) = 0xD9000000;
        M2C_FIELD(temp_s0_46, s32 *, 4) = 0;
        temp_s0_61 = temp_s0_52 + 8;
        M2C_FIELD(temp_s0_46, s32 *, 8) = 0xD9FFFFFF;
        M2C_FIELD(temp_s0_52, s32 *, 4) = 0x200005;
        temp_s0_65 = temp_s0_61 + 8;
        M2C_FIELD(temp_s0_61, s32 *, 4) = -1;
        M2C_FIELD(temp_s0_52, s32 *, 8) = 0xD7000002;
        temp_s0_72 = temp_s0_65 + 8;
        M2C_FIELD(temp_s0_61, s32 *, 8) = 0xE200001C;
        M2C_FIELD(temp_s0_65, s32 *, 4) = 0x504DD8;
        M2C_FIELD(temp_s0_72, s32 *, 4) = 0xFF2FFFFF;
        M2C_FIELD(temp_s0_65, s32 *, 8) = 0xFC119623;
        var_s0_23 = temp_s0_72 + 8;
        var_v1_87 = 0;
        var_v0_89 = var_s1_24;
        if (var_s1_24 != NULL) {
            do {
                var_v0_89 = M2C_FIELD(var_v0_89, void **, 0x34);
                var_v1_87 += 1;
            } while (var_v0_89 != NULL);
        }
        temp_s2_96 = var_v1_87 << 6;
        temp_v0_97 = malloc(temp_s2_96);
        sp1B8 = temp_v0_97;
        func_global_asm_8061134C(temp_v0_97);
        temp_v0_102 = malloc(temp_s2_96);
        sp1B4 = temp_v0_102;
        func_global_asm_8061134C(temp_v0_102);
    }
    if (var_s1_24 != NULL) {
        var_s2_124 = sp1B8 + (sp1A8 * 0x10);
        do {
            temp_s0_127 = var_s0_23 + 8;
            M2C_FIELD(var_s0_23, s32 *, 0) = 0xE7000000;
            M2C_FIELD(var_s0_23, s32 *, 4) = 0;
            M2C_FIELD(var_s0_23, s32 *, 8) = 0xFA000000;
            var_s0_134 = temp_s0_127 + 8;
            M2C_FIELD(temp_s0_127, s32 *, 4) = (s32) M2C_FIELD(var_s1_24, u8 *, 0x2F);
            if ((M2C_FIELD(var_s1_24, u8 *, 0x30) != 0) && (var_s7_40 == 0)) {
                temp_s0_143 = var_s0_134 + 8;
                M2C_FIELD(var_s0_134, s32 *, 4) = 1;
                M2C_FIELD(temp_s0_127, s32 *, 8) = 0xD9FFFFFF;
                M2C_FIELD(var_s0_134, s32 *, 8) = 0xE200001C;
                M2C_FIELD(temp_s0_143, s32 *, 4) = 0x504DD8;
                var_s0_134 = temp_s0_143 + 8;
                var_s7_40 = 1;
            }
            if ((M2C_FIELD(var_s1_24, u8 *, 0x30) == 0) && (var_s7_40 != 0)) {
                temp_s0_162 = var_s0_134 + 8;
                M2C_FIELD(var_s0_134, s32 *, 0) = 0xD9FFFFFE;
                M2C_FIELD(var_s0_134, s32 *, 4) = 0;
                M2C_FIELD(var_s0_134, s32 *, 8) = 0xE200001C;
                M2C_FIELD(temp_s0_162, s32 *, 4) = 0x5041C8;
                var_s0_134 = temp_s0_162 + 8;
                var_s7_40 = 0;
            }
            if (sp1BC != M2C_FIELD(var_s1_24, s32 *, 0)) {
                temp_v0_182 = M2C_FIELD(var_s1_24, u8 *, 0xB);
                switch (temp_v0_182) {              /* irregular */
                case 0:
                    temp_s0_196 = var_s0_134 + 8;
                    M2C_FIELD(var_s0_134, s32 *, 0) = (s32) (((M2C_FIELD(var_s1_24, u8 *, 0xA) & 7) << 0x15) | 0xFD000000 | 0x100000);
                    M2C_FIELD(var_s0_134, s32 *, 4) = (s32) (M2C_FIELD(var_s1_24, s32 *, 0) + 0x80000000);
                    temp_s0_208 = temp_s0_196 + 8;
                    M2C_FIELD(temp_s0_196, s32 *, 4) = 0x07080200;
                    M2C_FIELD(var_s0_134, s32 *, 8) = (s32) (((M2C_FIELD(var_s1_24, u8 *, 0xA) & 7) << 0x15) | 0xF5000000 | 0x100000);
                    temp_s0_218 = temp_s0_208 + 8;
                    M2C_FIELD(temp_s0_196, s32 *, 8) = 0xE6000000;
                    M2C_FIELD(temp_s0_208, s32 *, 4) = 0;
                    M2C_FIELD(temp_s0_208, s32 *, 8) = 0xF3000000;
                    temp_a1_226 = M2C_FIELD(var_s1_24, u8 *, 8);
                    temp_s0_227 = temp_s0_218 + 8;
                    var_a3_228 = 0x7FF;
                    temp_a2_233 = ((s32) ((temp_a1_226 * M2C_FIELD(var_s1_24, u8 *, 9)) + 3) >> 2) - 1;
                    if (temp_a2_233 < 0x7FF) {
                        var_a3_228 = temp_a2_233;
                    }
                    temp_v1_240 = (s32) temp_a1_226 / 16;
                    if (temp_v1_240 <= 0) {
                        var_a2_248 = 1;
                    } else {
                        var_a2_248 = temp_v1_240;
                    }
                    if (temp_v1_240 <= 0) {
                        var_v0_255 = 1;
                    } else {
                        var_v0_255 = temp_v1_240;
                    }
                    M2C_FIELD(temp_s0_218, s32 *, 4) = (s32) ((((s32) (var_a2_248 + 0x7FF) / var_v0_255) & 0xFFF) | 0x07000000 | ((var_a3_228 & 0xFFF) << 0xC));
                    M2C_FIELD(temp_s0_218, s32 *, 8) = 0xE7000000;
                    M2C_FIELD(temp_s0_227, s32 *, 4) = 0;
                    temp_s0_283 = temp_s0_227 + 8;
                    temp_s0_296 = temp_s0_283 + 8;
                    M2C_FIELD(temp_s0_283, s32 *, 4) = 0x80200;
                    M2C_FIELD(temp_s0_227, s32 *, 8) = (s32) (((M2C_FIELD(var_s1_24, u8 *, 0xA) & 7) << 0x15) | 0xF5000000 | ((((s32) (((s32) M2C_FIELD(var_s1_24, u8 *, 8) >> 1) + 7) >> 3) & 0x1FF) << 9));
                    M2C_FIELD(temp_s0_283, s32 *, 8) = 0xF2000000;
                    var_s0_134 = temp_s0_296 + 8;
                    M2C_FIELD(temp_s0_296, s32 *, 4) = (s32) (((((M2C_FIELD(var_s1_24, u8 *, 8) - 1) * 4) & 0xFFF) << 0xC) | (((M2C_FIELD(var_s1_24, u8 *, 9) - 1) * 4) & 0xFFF));
                    break;
                case 1:
                    M2C_FIELD(var_s0_134, s32 *, 0) = (s32) (((M2C_FIELD(var_s1_24, u8 *, 0xA) & 7) << 0x15) | 0xFD000000 | 0x100000);
                    temp_s0_327 = var_s0_134 + 8;
                    M2C_FIELD(var_s0_134, s32 *, 4) = (s32) (M2C_FIELD(var_s1_24, s32 *, 0) + 0x80000000);
                    temp_s0_332 = temp_s0_327 + 8;
                    M2C_FIELD(var_s0_134, s32 *, 8) = (s32) (((M2C_FIELD(var_s1_24, u8 *, 0xA) & 7) << 0x15) | 0xF5000000 | 0x100000);
                    M2C_FIELD(temp_s0_327, s32 *, 4) = 0x07080200;
                    temp_s0_342 = temp_s0_332 + 8;
                    M2C_FIELD(temp_s0_327, s32 *, 8) = 0xE6000000;
                    M2C_FIELD(temp_s0_332, s32 *, 4) = 0;
                    M2C_FIELD(temp_s0_332, s32 *, 8) = 0xF3000000;
                    temp_a1_350 = M2C_FIELD(var_s1_24, u8 *, 8);
                    temp_s0_351 = temp_s0_342 + 8;
                    var_a3_352 = 0x7FF;
                    temp_a2_357 = ((s32) ((temp_a1_350 * M2C_FIELD(var_s1_24, u8 *, 9)) + 1) >> 1) - 1;
                    if (temp_a2_357 < 0x7FF) {
                        var_a3_352 = temp_a2_357;
                    }
                    temp_v1_364 = (s32) temp_a1_350 / 8;
                    if (temp_v1_364 <= 0) {
                        var_a2_372 = 1;
                    } else {
                        var_a2_372 = temp_v1_364;
                    }
                    if (temp_v1_364 <= 0) {
                        var_v0_379 = 1;
                    } else {
                        var_v0_379 = temp_v1_364;
                    }
                    M2C_FIELD(temp_s0_342, s32 *, 4) = (s32) ((((s32) (var_a2_372 + 0x7FF) / var_v0_379) & 0xFFF) | 0x07000000 | ((var_a3_352 & 0xFFF) << 0xC));
                    M2C_FIELD(temp_s0_342, s32 *, 8) = 0xE7000000;
                    M2C_FIELD(temp_s0_351, s32 *, 4) = 0;
                    temp_s0_407 = temp_s0_351 + 8;
                    temp_s0_421 = temp_s0_407 + 8;
                    M2C_FIELD(temp_s0_351, s32 *, 8) = (s32) (((M2C_FIELD(var_s1_24, u8 *, 0xA) & 7) << 0x15) | 0xF5000000 | 0x80000 | ((((s32) (M2C_FIELD(var_s1_24, u8 *, 8) + 7) >> 3) & 0x1FF) << 9));
                    M2C_FIELD(temp_s0_407, s32 *, 4) = 0x80200;
                    M2C_FIELD(temp_s0_407, s32 *, 8) = 0xF2000000;
                    var_s0_134 = temp_s0_421 + 8;
                    M2C_FIELD(temp_s0_421, s32 *, 4) = (s32) (((((M2C_FIELD(var_s1_24, u8 *, 8) - 1) * 4) & 0xFFF) << 0xC) | (((M2C_FIELD(var_s1_24, u8 *, 9) - 1) * 4) & 0xFFF));
                    break;
                case 2:
                    M2C_FIELD(var_s0_134, s32 *, 0) = (s32) (((M2C_FIELD(var_s1_24, u8 *, 0xA) & 7) << 0x15) | 0xFD000000 | 0x100000);
                    temp_s0_452 = var_s0_134 + 8;
                    M2C_FIELD(var_s0_134, s32 *, 4) = (s32) (M2C_FIELD(var_s1_24, s32 *, 0) + 0x80000000);
                    temp_s0_457 = temp_s0_452 + 8;
                    M2C_FIELD(var_s0_134, s32 *, 8) = (s32) (((M2C_FIELD(var_s1_24, u8 *, 0xA) & 7) << 0x15) | 0xF5000000 | 0x100000);
                    M2C_FIELD(temp_s0_452, s32 *, 4) = 0x07080200;
                    temp_s0_467 = temp_s0_457 + 8;
                    M2C_FIELD(temp_s0_452, s32 *, 8) = 0xE6000000;
                    M2C_FIELD(temp_s0_457, s32 *, 4) = 0;
                    M2C_FIELD(temp_s0_457, s32 *, 8) = 0xF3000000;
                    temp_a1_475 = M2C_FIELD(var_s1_24, u8 *, 8);
                    temp_s0_476 = temp_s0_467 + 8;
                    var_a3_477 = 0x7FF;
                    temp_a2_481 = (temp_a1_475 * M2C_FIELD(var_s1_24, u8 *, 9)) - 1;
                    if (temp_a2_481 < 0x7FF) {
                        var_a3_477 = temp_a2_481;
                    }
                    temp_t5_488 = (s32) (temp_a1_475 * 2) / 8;
                    if (temp_t5_488 <= 0) {
                        var_a2_496 = 1;
                    } else {
                        var_a2_496 = temp_t5_488;
                    }
                    if (temp_t5_488 <= 0) {
                        var_v0_503 = 1;
                    } else {
                        var_v0_503 = temp_t5_488;
                    }
                    M2C_FIELD(temp_s0_467, s32 *, 4) = (s32) ((((s32) (var_a2_496 + 0x7FF) / var_v0_503) & 0xFFF) | 0x07000000 | ((var_a3_477 & 0xFFF) << 0xC));
                    M2C_FIELD(temp_s0_467, s32 *, 8) = 0xE7000000;
                    M2C_FIELD(temp_s0_476, s32 *, 4) = 0;
                    temp_s0_532 = temp_s0_476 + 8;
                    temp_s0_546 = temp_s0_532 + 8;
                    M2C_FIELD(temp_s0_476, s32 *, 8) = (s32) (((M2C_FIELD(var_s1_24, u8 *, 0xA) & 7) << 0x15) | 0xF5000000 | 0x100000 | ((((s32) ((M2C_FIELD(var_s1_24, u8 *, 8) * 2) + 7) >> 3) & 0x1FF) << 9));
                    M2C_FIELD(temp_s0_532, s32 *, 4) = 0x80200;
                    M2C_FIELD(temp_s0_532, s32 *, 8) = 0xF2000000;
                    var_s0_134 = temp_s0_546 + 8;
                    M2C_FIELD(temp_s0_546, s32 *, 4) = (s32) (((((M2C_FIELD(var_s1_24, u8 *, 8) - 1) * 4) & 0xFFF) << 0xC) | (((M2C_FIELD(var_s1_24, u8 *, 9) - 1) * 4) & 0xFFF));
                    break;
                }
                sp1BC = M2C_FIELD(var_s1_24, s32 *, 0);
            }
            M2C_FIELD(var_s2_124, s16 *, 8) = 0;
            M2C_FIELD(var_s2_124, s16 *, 0xA) = 0;
            M2C_FIELD(var_s2_124, s16 *, 0x1A) = 0;
            M2C_FIELD(var_s2_124, s16 *, 0x18) = (s16) (M2C_FIELD(var_s1_24, u8 *, 8) << 5);
            M2C_FIELD(var_s2_124, s16 *, 0x28) = (s16) (M2C_FIELD(var_s1_24, u8 *, 8) << 5);
            M2C_FIELD(var_s2_124, s16 *, 0x38) = 0;
            M2C_FIELD(var_s2_124, s16 *, 0x2A) = (s16) (M2C_FIELD(var_s1_24, u8 *, 9) << 5);
            M2C_FIELD(var_s2_124, s16 *, 2) = 0;
            M2C_FIELD(var_s2_124, s16 *, 0x12) = 0;
            M2C_FIELD(var_s2_124, s16 *, 0x3A) = (s16) (M2C_FIELD(var_s1_24, u8 *, 9) << 5);
            M2C_FIELD(var_s2_124, s16 *, 0x22) = 0;
            M2C_FIELD(var_s2_124, s16 *, 0x32) = 0;
            M2C_FIELD(var_s2_124, s16 *, 0) = (s16) -M2C_FIELD(var_s1_24, s16 *, 0x10);
            M2C_FIELD(var_s2_124, s16 *, 4) = (s16) -M2C_FIELD(var_s1_24, s16 *, 0x12);
            M2C_FIELD(var_s2_124, s16 *, 0x10) = (s16) M2C_FIELD(var_s1_24, s16 *, 0x10);
            M2C_FIELD(var_s2_124, s16 *, 0x14) = (s16) -M2C_FIELD(var_s1_24, s16 *, 0x12);
            M2C_FIELD(var_s2_124, s16 *, 0x20) = (s16) M2C_FIELD(var_s1_24, s16 *, 0x10);
            M2C_FIELD(var_s2_124, s16 *, 0x24) = (s16) M2C_FIELD(var_s1_24, s16 *, 0x12);
            M2C_FIELD(var_s2_124, s16 *, 0x30) = (s16) -M2C_FIELD(var_s1_24, s16 *, 0x10);
            M2C_FIELD(var_s2_124, s16 *, 0x34) = (s16) M2C_FIELD(var_s1_24, s16 *, 0x12);
            temp_f0_611 = M2C_FIELD(var_s1_24, f32 *, 4);
            guScaleF((f32 (*)[4]) &sp164[0], temp_f0_611, 1.0f, temp_f0_611);
            guRotateF((f32 (*)[4]) &sp124[0], (f32) M2C_FIELD(var_s1_24, s16 *, 0x26), 0.0f, 1.0f, 0.0f);
            guMtxCatF((f32 (*)[4]) &sp164[0], (f32 (*)[4]) &sp124[0], (f32 (*)[4]) &sp164[0]);
            if (M2C_FIELD(var_s1_24, s16 *, 0x22) < 0x3E8) {
                guRotateF((f32 (*)[4]) &sp124[0], (f32) -(((f64) M2C_FIELD(var_s1_24, s16 *, 0x20) / 4095.0) * 360.0), 0.0f, 1.0f, 0.0f);
                guMtxCatF((f32 (*)[4]) &sp164[0], (f32 (*)[4]) &sp124[0], (f32 (*)[4]) &sp164[0]);
            }
            guRotateF((f32 (*)[4]) &sp124[0], (f32) (90.0 - (((f64) M2C_FIELD(var_s1_24, s16 *, 0x22) / 4095.0) * 360.0)), 1.0f, 0.0f, 0.0f);
            guMtxCatF((f32 (*)[4]) &sp164[0], (f32 (*)[4]) &sp124[0], (f32 (*)[4]) &sp164[0]);
            if (M2C_FIELD(var_s1_24, s16 *, 0x22) < 0x3E8) {
                guRotateF((f32 (*)[4]) &sp124[0], (f32) (((f64) M2C_FIELD(var_s1_24, s16 *, 0x20) / 4095.0) * 360.0), 0.0f, 1.0f, 0.0f);
                guMtxCatF((f32 (*)[4]) &sp164[0], (f32 (*)[4]) &sp124[0], (f32 (*)[4]) &sp164[0]);
            }
            guTranslateF((f32 (*)[4]) &sp124[0], M2C_FIELD(var_s1_24, f32 *, 0x14), M2C_FIELD(var_s1_24, f32 *, 0x18), M2C_FIELD(var_s1_24, f32 *, 0x1C));
            guMtxCatF((f32 (*)[4]) &sp164[0], (f32 (*)[4]) &sp124[0], (f32 (*)[4]) &sp164[0]);
            temp_a1_708 = (sp1A4 << 6) + sp1B4;
            sp74 = temp_a1_708;
            guMtxF2L((f32 (*)[4]) &sp164[0], temp_a1_708);
            M2C_FIELD(var_s0_134, s32 *, 0) = 0xDA380000;
            sp94 = var_s0_134;
            temp_s0_717 = var_s0_134 + 8;
            M2C_FIELD(var_s0_134, u32 *, 4) = osVirtualToPhysical(sp74);
            temp_s0_724 = temp_s0_717 + 8;
            sp1A4 += 1;
            M2C_FIELD(var_s0_134, s32 *, 8) = 0x01004008;
            sp90 = temp_s0_717;
            M2C_FIELD(temp_s0_717, u32 *, 4) = osVirtualToPhysical((sp1A8 * 0x10) + sp1B8);
            temp_s0_739 = temp_s0_724 + 8;
            M2C_FIELD(temp_s0_724, s32 *, 4) = 0x406;
            M2C_FIELD(temp_s0_717, s32 *, 8) = 0x06000204;
            M2C_FIELD(temp_s0_739, s32 *, 4) = 0x40;
            M2C_FIELD(temp_s0_724, s32 *, 8) = 0xD8380002;
            var_s0_23 = temp_s0_739 + 8;
            var_s2_124 += 0x40;
            sp1A8 += 4;
            var_s1_24 = M2C_FIELD(var_s1_24, void **, 0x34);
        } while (var_s1_24 != NULL);
    }
    M2C_FIELD(var_s0_23, s32 *, 0) = 0xE7000000;
    M2C_FIELD(var_s0_23, s32 *, 4) = 0;
    return var_s0_23 + 8;
}
#endif

void func_global_asm_8063B4A4(void) {
    D_global_asm_807F6028 = 0;
    D_global_asm_807F60A8 = 0;
    D_global_asm_807F6938 = 0;
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_8063B4C0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_8063B4C0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern u8 D_global_asm_807F7140;

void func_global_asm_8063B4C0(void *arg0, u8 arg1) {
    Prop_ScriptData *sp54;
    u8 sp53;
    s16 sp46;
    Prop *sp34;
    Actor *temp_v0_96;
    CharacterChange *temp_a3_88;
    CharacterChange *temp_v0_102;
    Prop_ScriptData *temp_t6_49;
    Struct807F6030 *temp_v0_158;
    f32 *var_a0_98;
    f32 *var_a1_100;
    f32 temp_f0_113;
    f32 temp_f12_111;
    f32 temp_f14_117;
    f32 temp_f2_110;
    f32 var_f22_75;
    s16 temp_v0_37;
    s32 temp_t6_85;
    s32 var_ra_51;
    s32 var_t0_77;
    s32 var_t9_128;
    tuple_f *var_v1_97;
    u8 temp_t5_54;

    if (M2C_FIELD(arg0, u8 *, 0x24) == 1) {
        sp53 = 1;
        arg1 &= 0xFF;
        temp_v0_37 = func_global_asm_80659470((s32) M2C_FIELD(arg0, s16 *, 0x1E));
        sp46 = temp_v0_37;
        sp34 = D_global_asm_807F6000;
        temp_t6_49 = D_global_asm_807F6000[temp_v0_37].unk7C;
        var_ra_51 = 1;
        sp54 = temp_t6_49;
        if (temp_t6_49 != NULL) {
            temp_t5_54 = (u8) temp_t6_49->unk54;
            switch (temp_t5_54) {
            case 2:
                var_ra_51 = 0;
            default:
block_21:
                if (var_ra_51 != 0) {
                    D_global_asm_807F7140 += 1;
                    if (D_global_asm_807F60A8 != 0x46) {
                        D_global_asm_807F60B0[D_global_asm_807F60A8] = sp34[sp46].unk8A;
                        D_global_asm_807F60A8 += 1;
                        func_global_asm_8063E078(sp54);
                        func_global_asm_8063E0D4(sp54, M2C_FIELD(arg0, s16 *, 0x1E));
                    }
                }
                break;
            case 0:
                var_ra_51 = arg1 & 0xFF;
                goto block_21;
            case 4:
                var_ra_51 = arg1 & 0xFF;
                /* fallthrough */
            case 3:
            case 6:
                var_f22_75 = 1e8f;
                var_t0_77 = 0;
                if ((s32) D_global_asm_80750AB4 > 0) {
                    do {
                        temp_t6_85 = (var_t0_77 + 1) & 0xFF;
                        temp_a3_88 = &character_change_array[var_t0_77];
                        if (temp_a3_88->does_player_exist != 0) {
                            if (temp_t5_54 == 6) {
                                temp_v0_96 = temp_a3_88->playerPointer;
                                var_v1_97 = &temp_v0_96->position;
                                var_a0_98 = &temp_v0_96->position.f[1];
                                var_a1_100 = &temp_v0_96->position.f[2];
                            } else {
                                temp_v0_102 = &character_change_array[var_t0_77];
                                var_v1_97 = (tuple_f *) &temp_v0_102->unk21C;
                                var_a0_98 = &temp_v0_102->unk220;
                                var_a1_100 = &temp_v0_102->unk224;
                            }
                            temp_f2_110 = var_v1_97->f[0] - M2C_FIELD(arg0, f32 *, 4);
                            temp_f12_111 = *var_a0_98 - M2C_FIELD(arg0, f32 *, 8);
                            temp_f0_113 = *var_a1_100 - M2C_FIELD(arg0, f32 *, 0xC);
                            temp_f14_117 = (temp_f0_113 * temp_f0_113) + ((temp_f2_110 * temp_f2_110) + (temp_f12_111 * temp_f12_111));
                            if (temp_f14_117 < var_f22_75) {
                                var_f22_75 = temp_f14_117;
                            }
                        }
                        var_t0_77 = temp_t6_85;
                    } while (temp_t6_85 < (s32) D_global_asm_80750AB4);
                }
                var_t9_128 = 0;
                if (var_f22_75 < (f32) sp54->unk58) {
                    var_t9_128 = 1;
                }
                var_ra_51 = var_ra_51 & var_t9_128 & 0xFF;
                goto block_21;
            case 5:
                if (D_global_asm_807F6028 != 0x14) {
                    var_ra_51 = 0;
                    temp_v0_158 = &D_global_asm_807F6030[D_global_asm_807F6028];
                    temp_v0_158->unk0 = M2C_FIELD(arg0, s16 *, 0x1E);
                    D_global_asm_807F6028 += 1;
                    temp_v0_158->unk4 = 0;
                    temp_v0_158->unk2 = (s16) sp54->unk58;
                    goto block_21;
                }
                break;
            }
        }
    }
}
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
} Struct807F6030;

extern Struct807F6030 D_global_asm_807F6030[];
extern s16 D_global_asm_807F60B0[];

void func_global_asm_8063E0D4(Prop_ScriptData *arg0, s16 arg1);

void func_global_asm_8063B758(void) {
    s32 j;
    s32 i;
    u8 found;
    u8 changed;
    s32 index;
    Prop_ScriptData *script;

    do {
        changed = 0;
        for (i = 0; i < D_global_asm_807F6028; i++) {
            if (D_global_asm_807F6030[i].unk4 == 0) {
                found = 0;
                for (j = 0; !found && j < D_global_asm_807F60A8; j++) {
                    if (D_global_asm_807F60B0[j] == D_global_asm_807F6030[i].unk2) {
                        found = 1;
                        changed = 1;
                        D_global_asm_807F6030[i].unk4 = 1;
                        index = func_global_asm_80659470(D_global_asm_807F6030[i].unk0);
                        script = D_global_asm_807F6000[index].unk7C;
                        if (D_global_asm_807F60A8 == 70) {
                            return;
                        }
                        D_global_asm_807F60B0[D_global_asm_807F60A8] = D_global_asm_807F6000[index].unk8A;
                        D_global_asm_807F60A8++;
                        func_global_asm_8063E078(script);
                        func_global_asm_8063E0D4(script, D_global_asm_807F6030[i].unk0);
                    }
                }
            }
        }
    } while (changed == 1);
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    u8 unk10[0x18 - 0x10];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 unk2E;
    u8 unk2F;
} Struct8063B8D8;

extern s32 *D_global_asm_807F6010;
extern u8 D_global_asm_807F66F0[0x212];

void func_global_asm_8063B8D8(s32 **arg0, s32 *arg1) {
    s32 count;
    s32 size;
    s32 i;
    Struct8063B8D8 *out;
    u8 *extra;
    s32 index;

    count = 0;
    if (D_global_asm_807F6010 != NULL) {
        free(D_global_asm_807F6010);
    }
    size = D_global_asm_80747D70 * sizeof(Struct8063B8D8);
    size += sizeof(s32);
    size += sizeof(s32);
    for (i = 0; i < 0x212; i++) {
        if (D_global_asm_807F66F0[i]) {
            size += 0x24;
            count++;
        }
    }
    size += func_global_asm_806898F8();
    D_global_asm_807F6010 = malloc(size);
    *D_global_asm_807F6010 = D_global_asm_80747D70;
    out = (Struct8063B8D8 *)(D_global_asm_807F6010 + 1);
    for (i = 0; i < D_global_asm_80747D70; i++) {
        out->unk0 = D_global_asm_807F6000[i].x_position;
        out->unk4 = D_global_asm_807F6000[i].y_position;
        out->unk8 = D_global_asm_807F6000[i].z_position;
        out->unkC = D_global_asm_807F6000[i].hitbox_scale;
        out->unk18 = D_global_asm_807F6000[i].x_rotation;
        out->unk1C = D_global_asm_807F6000[i].y_rotation;
        out->unk20 = D_global_asm_807F6000[i].z_rotation;
        out->unk28 = D_global_asm_807F6000[i].object_type;
        out->unk2C = D_global_asm_807F6000[i].unk86;
        out->unk24 = D_global_asm_807F6000[i].unk1C;
        out->unk2A = D_global_asm_807F6000[i].unk8A;
        switch (out->unk2C) {
            case 2:
                out->unk2F = D_global_asm_807F6000[i].model_pointer->unk4E;
                out->unk2E = D_global_asm_807F6000[i].model_pointer->unk5B;
                break;
            case 1:
                out->unk2F = 0;
                out->unk2E = D_global_asm_807F6000[i].model_pointer->unkC3;
                break;
        }
        out++;
    }
    *(s32 *)out = count;
    extra = (u8 *)out + 4;
    for (i = 0; i != 0x212; i++) {
        if (D_global_asm_807F66F0[i]) {
            *(s32 *)extra = i;
            index = func_global_asm_80659470(D_global_asm_807F6240[i]);
            memcpy(extra + 4, (u8 *)D_global_asm_807F6000[index].unk7C + 0x14, 0x20);
            extra += 0x24;
        }
    }
    func_global_asm_80689958((s32 *)extra);
    *arg0 = D_global_asm_807F6010;
    *arg1 = size;
}

// big, prop
#if 1 // NMDRAFT func_global_asm_8063BBB0
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_8063BBB0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
u32 func_global_asm_8064F6C0(s16);                  /* extern */

void func_global_asm_8063BBB0(void **arg0, s32 *arg1) {
    s32 unksp52; /* m2c: undeclared stack slot */
    s32 sp54;
    s32 sp50;
    void *sp48;
    void *sp44;
    s16 var_s0_146;
    s32 temp_t7_58;
    s32 temp_t9_187;
    s32 temp_v1_114;
    s32 var_s0_20;
    s32 var_s6_25;
    s32 var_s6_81;
    u8 *var_s1_143;
    void *temp_v0_141;
    void *temp_v0_28;
    void *temp_v0_75;
    void *temp_v0_85;
    void *temp_v1_29;
    void *temp_v1_86;
    void *var_s2_144;
    void *var_s3_145;
    void *var_s5_79;

    sp54 = 0;
    sp48 = NULL;
    var_s0_20 = 0;
    sp50 = 0;
    if (D_global_asm_80747D70 > 0) {
        var_s6_25 = 0;
        do {
            temp_v0_28 = D_global_asm_807F6000 + var_s6_25;
            temp_v1_29 = M2C_FIELD(temp_v0_28, void **, 0x7C);
            if ((temp_v1_29 != NULL) && ((M2C_FIELD(M2C_FIELD(temp_v0_28, void **, 0x24), u8 *, 0x3A) != 0) || (M2C_FIELD(temp_v1_29, u8 *, 0x9B) & 1)) && !(M2C_FIELD(temp_v1_29, u8 *, 0x9B) & 2)) {
                sp54 += 1;
                if (M2C_FIELD(temp_v0_28, s32 *, 0x78) != 0) {
                    var_s0_20 += func_global_asm_8064F6C0(unksp52);
                }
            }
            var_s6_25 += 0x90;
            temp_t7_58 = sp50 + 1;
            sp50 = temp_t7_58;
        } while (temp_t7_58 < D_global_asm_80747D70);
    }
    if (sp54 != 0) {
        sp50 = 0;
        temp_v0_75 = malloc((sp54 * 0x254) + var_s0_20);
        sp48 = temp_v0_75;
        var_s5_79 = temp_v0_75;
        var_s6_81 = 0;
        if (D_global_asm_80747D70 > 0) {
            do {
                temp_v0_85 = D_global_asm_807F6000 + var_s6_81;
                temp_v1_86 = M2C_FIELD(temp_v0_85, void **, 0x7C);
                if ((temp_v1_86 != NULL) && ((M2C_FIELD(M2C_FIELD(temp_v0_85, void **, 0x24), u8 *, 0x3A) != 0) || (M2C_FIELD(temp_v1_86, u8 *, 0x9B) & 1)) && !(M2C_FIELD(temp_v1_86, u8 *, 0x9B) & 2)) {
                    sp44 = var_s5_79;
                    M2C_FIELD(var_s5_79, s16 *, 0) = (s16) M2C_FIELD(temp_v0_85, s16 *, 0x8A);
                    memcpy(var_s5_79 + 0xCC, M2C_FIELD((D_global_asm_807F6000 + var_s6_81), void **, 0x7C), 0x9CU);
                    temp_v1_114 = M2C_FIELD((D_global_asm_807F6000 + var_s6_81), s32 *, 0x78);
                    if (temp_v1_114 != 0) {
                        memcpy(var_s5_79 + 4, temp_v1_114 + 8, 0xC8U);
                        M2C_FIELD(var_s5_79, s8 *, 0x250) = (s8) (func_global_asm_8064F6C0(unksp52) >> 6);
                        memcpy(var_s5_79 + 0x254, *M2C_FIELD((D_global_asm_807F6000 + var_s6_81), void ***, 0x78), func_global_asm_8064F6C0(unksp52));
                    } else {
                        M2C_FIELD(var_s5_79, s8 *, 0x250) = 0;
                    }
                    temp_v0_141 = var_s5_79 + 6;
                    var_s1_143 = temp_v0_141 + 0x236;
                    var_s2_144 = temp_v0_141 + 0x232;
                    var_s3_145 = temp_v0_141 + 0x234;
                    var_s0_146 = 1;
                    do {
                        func_global_asm_80634D14((s32) M2C_FIELD((D_global_asm_807F6000 + var_s6_81), s16 *, 0x88), var_s0_146, (s32) var_s2_144, (s32) var_s3_145);
                        func_global_asm_80634EDC((s32) M2C_FIELD((D_global_asm_807F6000 + var_s6_81), s16 *, 0x88), var_s0_146, var_s1_143);
                        var_s0_146 += 1;
                        var_s1_143 += 6;
                        var_s2_144 += 6;
                        var_s3_145 += 6;
                    } while (var_s0_146 != 5);
                    func_global_asm_8062B8E4(var_s5_79 + 0x168);
                    func_global_asm_80661440(var_s5_79 + 0x1B8);
                    var_s5_79 = var_s5_79 + (M2C_FIELD(sp44, u8 *, 0x250) << 6) + 0x254;
                }
                var_s6_81 += 0x90;
                temp_t9_187 = sp50 + 1;
                sp50 = temp_t9_187;
            } while (temp_t9_187 < D_global_asm_80747D70);
        }
    }
    *arg1 = sp54;
    *arg0 = sp48;
}
#endif

typedef struct {
    s16 unk0;
    u8 unk2[0x117 - 0x2];
    u8 unk117;
    u8 unk118[0x120 - 0x118];
    u8 unk120;
    u8 unk121[0x250 - 0x121];
    u8 unk250; // Index into array at unk254
    u8 unk251[0x254 - 0x251];
    s32 unk254[1][16]; // TODO: What is this? Matrix array? Substruct array?
} Struct8063BEC0_arg0;

void func_global_asm_8063BEC0(Struct8063BEC0_arg0 *arg0, s32 arg1, s16 arg2, s16 arg3) {
    s32 found;
    s32 i;

    found = FALSE;
    for (i = 0; !found && i < arg1;) {
        if (arg2 == arg0->unk0) {
            found = TRUE;
        } else {
            i++;
            arg0 = arg0->unk254[arg0->unk250];
        }
    }
    if (found) {
        arg0->unk117 = arg3;
        arg0->unk120 = 1;
    }
}

// Prop -> 0x48, 0x49, 0x4E, 0x7C -> 0x10, 0x12, 0x38, 0x94, 0x9A
#if 1 // NMDRAFT func_global_asm_8063BF34
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_8063BF34.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_8063BF34(void *arg0, s32 arg1) {
    s32 sp10C;
    s16 sp100;
    s32 spEC;
    void *sp50;
    Prop_ScriptData *temp_v1_76;
    Prop_ScriptData *temp_v1_82;
    Prop_ScriptData *temp_v1_87;
    s16 temp_s4_27;
    s16 temp_v0_28;
    s16 var_s1_132;
    s32 temp_v0_164;
    s32 var_s0_54;
    void *temp_t3_125;
    void *var_s0_134;
    void *var_s1_57;
    void *var_s5_4;

    var_s5_4 = arg0;
    sp10C = 0;
    if (arg1 > 0) {
        do {
            temp_s4_27 = D_global_asm_807F6240[M2C_FIELD(var_s5_4, s16 *, 0)];
            temp_v0_28 = func_global_asm_80659470((s32) temp_s4_27);
            sp100 = temp_v0_28;
            memcpy(&sp50, D_global_asm_807F6000[temp_v0_28].unk7C, 0x9CU);
            memcpy(D_global_asm_807F6000[sp100].unk7C, var_s5_4 + 0xCC, 0x9CU);
            var_s0_54 = 0;
            var_s1_57 = var_s5_4 + 4;
            D_global_asm_807F6000[sp100].unk7C->unk0 = sp50;
            D_global_asm_807F6000[sp100].unk7C->unk10[0] = sp60;
            D_global_asm_807F6000[sp100].unk7C->unk10[1] = sp62;
            D_global_asm_807F6000[sp100].unk7C->unk94 = spE4;
            temp_v1_76 = D_global_asm_807F6000[sp100].unk7C;
            temp_v1_76->unk48[0] = temp_v1_76->next_state[0];
            temp_v1_82 = D_global_asm_807F6000[sp100].unk7C;
            temp_v1_82->unk48[1] = temp_v1_82->next_state[1];
            temp_v1_87 = D_global_asm_807F6000[sp100].unk7C;
            temp_v1_87->unk48[2] = temp_v1_87->next_state[2];
            D_global_asm_807F6000[sp100].unk7C->unk9A = 0;
            D_global_asm_807F6000[sp100].unk7C->unk38 = -1;
            if (D_global_asm_807F6000[sp100].unk78 != NULL) {
                do {
                    memcpy(&spEC, D_global_asm_807F6000[sp100].unk78 + var_s0_54 + 8, 0x14U);
                    memcpy(D_global_asm_807F6000[sp100].unk78 + var_s0_54 + 8, var_s1_57, 0x14U);
                    var_s1_57 += 0x14;
                    temp_t3_125 = D_global_asm_807F6000[sp100].unk78 + var_s0_54;
                    var_s0_54 += 0x14;
                    M2C_FIELD(temp_t3_125, s32 *, 8) = spEC;
                } while (var_s0_54 != 0xC8);
                func_global_asm_8064F6F8(var_s5_4 + 0x254, sp100);
            }
            var_s1_132 = 1;
            var_s0_134 = var_s5_4 + 6;
loop_6:
            func_global_asm_80634CC8((s32) temp_s4_27, var_s1_132, M2C_FIELD(var_s0_134, s16 *, 0x232), M2C_FIELD(var_s0_134, s16 *, 0x234));
            func_global_asm_80634EA4((s32) temp_s4_27, var_s1_132, M2C_FIELD(var_s0_134, u8 *, 0x236));
            var_s1_132 += 1;
            var_s0_134 += 6;
            if (var_s1_132 != 5) {
                goto loop_6;
            }
            func_global_asm_8062BA0C(var_s5_4 + 0x168);
            func_global_asm_80661484(var_s5_4 + 0x1B8);
            temp_v0_164 = sp10C + 1;
            sp10C = temp_v0_164;
            var_s5_4 = var_s5_4 + (M2C_FIELD(var_s5_4, u8 *, 0x250) << 6) + 0x254;
        } while (temp_v0_164 != arg1);
    }
}
#endif

void func_global_asm_8063C1EC(s32 arg0, u8 arg1) {
    D_global_asm_807F6000[func_global_asm_80659470(D_global_asm_807F6240[arg0])].model_pointer->unk4E |= arg1;
}

void func_global_asm_8063C248(s32 arg0, u8 arg1) {
    D_global_asm_807F6000[func_global_asm_80659470(D_global_asm_807F6240[arg0])].model_pointer->unk4E &= ~arg1;
}

s32 func_global_asm_8063C2A8(s16 arg0) {
    Prop_ScriptData *temp_v1;

    // TODO: Find a way to get rid of s16 typecast...?
    temp_v1 = D_global_asm_807F6000[(s16)func_global_asm_80659470(arg0)].unk7C;
    if (temp_v1 != NULL) {
        if ((temp_v1->unk60 == 1) && (temp_v1->unk64 == 0)) {
            return FALSE;
        }
        return TRUE;
    }
    return TRUE;
}

s16 func_global_asm_8063C328(s16 arg0) {
    s16 propIndex = func_global_asm_80659470(arg0);
    if (propIndex == -1) {
        return -1;
    }
    return D_global_asm_807F6000[propIndex].object_type;
}

typedef struct {
    void (*unk0)(void); // Function pointer, used
    Gfx *(*unk4)(Gfx*); // Function pointer, used
    void (*unk8)(void); // Function pointer, used
    u8 unkC; // Used
    s8 unkD;
    s8 unkE;
    s8 unkF;
} Struct80747D80;

extern Struct80747D80 D_global_asm_80747D80[];

void func_global_asm_8063C390(void) {
    s32 i = 0;

    for (i = 0; i < 8; i++) {
        D_global_asm_80747D80[i].unkC = FALSE;
    }
}

void func_global_asm_8063C3C0(s16 arg0) {
    if (!D_global_asm_80747D80[arg0].unkC) {
        D_global_asm_80747D80[arg0].unk0();
        D_global_asm_80747D80[arg0].unkC = TRUE;
    }
}

Gfx *func_global_asm_8063C418(Gfx *dl, s16 arg1) {
    return D_global_asm_80747D80[arg1].unk4(dl);
}

void func_global_asm_8063C450(void) {
    s32 i = 0;

    for (i = 0; i < 8; i++) {
        if (D_global_asm_80747D80[i].unkC) {
            D_global_asm_80747D80[i].unk8();
        }
    }
}

void func_global_asm_8063C4A8(void) {
    D_global_asm_807F6170 = 255.0f;
    D_global_asm_807F6174 = 255.0f;
}

Gfx *func_global_asm_8063C4C4(Gfx *dl) {
    gDPPipeSync(dl++);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_TILE);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 3, 1, G_ON);
    gDPSetRenderMode(dl++, G_RM_PASS, G_RM_RA_OPA_SURF2);
    gDPSetCombineLERP(dl++, TEXEL0, 0, TEXEL1, 0, TEXEL0, 0, TEXEL1, 0, 1, 0, COMBINED, PRIMITIVE, 0, 0, 0, SHADE);
    gDPSetEnvColor(dl++, 0x00, 0x40, 0x7F, 0xFF);
    gDPSetPrimColor(dl++, 0, 0, 0x50, 0x50, 0xB4, 0x46);
    gDPSetTileSize(dl++, 1, (s32)D_global_asm_807F6170, 0, 0x007C, 0x007C);
    gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_8b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_MIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_MIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
    gDPLoadSync(dl++);
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1023, 512);
    gDPTileSync(dl++);
    gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_8b, 4, 0x0000, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, 15);
    gDPSetTileSize(dl++, 2, (s32)D_global_asm_807F6174, 0, 0x007C, 0x007C);
    gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_8b, 0, 0x0100, G_TX_LOADTILE, 0, G_TX_MIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_MIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
    gDPLoadSync(dl++);
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1023, 512);
    gDPTileSync(dl++);
    gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_8b, 4, 0x0100, 2, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, 15);
    return dl;
}

void func_global_asm_8063C6D8(void) {
    D_global_asm_807F6170 -= 1.0;
    if (D_global_asm_807F6170 < 0.0) {
        D_global_asm_807F6170 = 255.0f;
    }
    D_global_asm_807F6174 -= 0.439;
    if (D_global_asm_807F6174 < 0.0) {
        D_global_asm_807F6174 = 255.0f;
    }
}

void func_global_asm_8063C784(void) {
    D_global_asm_807F6178 = 255.0f;
    D_global_asm_807F617C = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0x565, 1, 0); // Texture
}

// Displaylist stuff
#if 1 // NMDRAFT func_global_asm_8063C7C4
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_8063C7C4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void *func_global_asm_8063C7C4(void *arg0) {
    s32 temp_a1_69;
    s32 temp_a2_71;
    s32 temp_t6_73;
    s32 temp_t8_85;
    s32 var_t0_65;
    s32 var_t1_55;
    s32 var_t2_56;
    s32 var_t3_61;
    s32 var_t4_57;
    void *temp_a3_99;
    void *temp_s0_14;
    void *temp_s0_157;
    void *temp_s0_164;
    void *temp_s0_19;
    void *temp_s0_28;
    void *temp_s0_36;
    void *temp_s0_39;
    void *temp_s0_45;
    void *temp_s0_72;
    void *temp_s0_7;
    void *temp_v0_135;
    void *var_s0_132;
    void *var_s0_60;

    temp_s0_7 = arg0 + 8;
    M2C_FIELD(arg0, s32 *, 0) = 0xE7000000;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    temp_s0_14 = temp_s0_7 + 8;
    M2C_FIELD(temp_s0_7, s32 *, 4) = 0x100000;
    M2C_FIELD(arg0, s32 *, 8) = 0xE3000A01;
    temp_s0_19 = temp_s0_14 + 8;
    M2C_FIELD(temp_s0_7, s32 *, 8) = 0xD9000000;
    M2C_FIELD(temp_s0_14, s32 *, 4) = 0;
    temp_s0_28 = temp_s0_19 + 8;
    M2C_FIELD(temp_s0_19, s32 *, 4) = 0x200405;
    M2C_FIELD(temp_s0_14, s32 *, 8) = 0xD9FFFFFF;
    M2C_FIELD(temp_s0_19, s32 *, 8) = 0xFD100000;
    temp_s0_36 = temp_s0_28 + 8;
    M2C_FIELD(temp_s0_28, void **, 4) = (void *) D_global_asm_807F617C;
    temp_s0_39 = temp_s0_36 + 8;
    M2C_FIELD(temp_s0_36, s32 *, 4) = 0x07000000;
    M2C_FIELD(temp_s0_28, s32 *, 8) = 0xF5100000;
    temp_s0_45 = temp_s0_39 + 8;
    M2C_FIELD(temp_s0_36, s32 *, 8) = 0xE6000000;
    M2C_FIELD(temp_s0_39, s32 *, 4) = 0;
    var_t1_55 = 0x20;
    var_t2_56 = 0x20;
    var_t4_57 = 5;
    M2C_FIELD(temp_s0_39, s32 *, 8) = 0xF3000000;
    M2C_FIELD(temp_s0_45, s32 *, 4) = 0x077FF000;
    var_s0_60 = temp_s0_45 + 8;
    var_t3_61 = 0;
    var_t0_65 = 0;
    do {
        temp_a1_69 = var_t4_57 & 0xF;
        temp_a2_71 = var_t0_65 & 0xF;
        temp_s0_72 = var_s0_60 + 8;
        temp_t6_73 = (s32) (var_t1_55 + 3) / 4;
        temp_t8_85 = (var_t0_65 & 7) << 0x18;
        M2C_FIELD(var_s0_60, s32 *, 0) = (s32) (((temp_t6_73 & 0x1FF) << 9) | 0xF5100000 | (var_t3_61 & 0x1FF));
        M2C_FIELD(var_s0_60, s32 *, 4) = (s32) (temp_t8_85 | (temp_a1_69 << 0xE) | (temp_a2_71 << 0xA) | (temp_a1_69 * 0x10) | temp_a2_71);
        temp_a3_99 = temp_s0_72;
        var_t0_65 += 1;
        var_s0_60 = temp_s0_72 + 8;
        var_t4_57 -= 1;
        M2C_FIELD(temp_a3_99, s32 *, 0) = (s32) (((s32) D_global_asm_807F6178 & 0xFFF) | 0xF2002000);
        M2C_FIELD(temp_a3_99, s32 *, 4) = (s32) (temp_t8_85 | (((((var_t1_55 - 1) * 4) + 2) & 0xFFF) << 0xC) | ((((var_t2_56 - 1) * 4) + 2) & 0xFFF));
        var_t3_61 += temp_t6_73 * var_t2_56;
        var_t1_55 = var_t1_55 >> 1;
        var_t2_56 = var_t2_56 >> 1;
    } while (var_t0_65 != 4);
    M2C_FIELD(var_s0_60, s32 *, 0) = 0xE3000F00;
    M2C_FIELD(var_s0_60, s32 *, 4) = 0x10000;
    var_s0_132 = var_s0_60 + 8;
    if (func_global_asm_80659190() != 0) {
        temp_v0_135 = var_s0_132;
        var_s0_132 += 8;
        M2C_FIELD(temp_v0_135, s32 *, 0) = 0xD9FFFFFF;
        M2C_FIELD(temp_v0_135, s32 *, 4) = 0x10000;
        M2C_FIELD(var_s0_132, s32 *, 0) = 0xE200001C;
        M2C_FIELD(var_s0_132, s32 *, 4) = 0xC8112230;
    } else {
        M2C_FIELD(var_s0_60, s32 *, 8) = 0xE200001C;
        M2C_FIELD(var_s0_132, s32 *, 4) = 0x0C192230;
    }
    temp_s0_157 = var_s0_132 + 8;
    temp_s0_164 = temp_s0_157 + 8;
    M2C_FIELD(var_s0_132, s32 *, 8) = 0xFC26A004;
    M2C_FIELD(temp_s0_157, s32 *, 4) = 0x1F1093FF;
    M2C_FIELD(temp_s0_164, s32 *, 4) = -1;
    M2C_FIELD(temp_s0_157, s32 *, 8) = 0xD7001802;
    return temp_s0_164 + 8;
}
#endif

void func_global_asm_8063CA7C(void) {
    D_global_asm_807F6178 -= 1.0;
    if (D_global_asm_807F6178 < 0.0) {
        D_global_asm_807F6178 = 255.0f;
    }
}

void func_global_asm_8063CADC(void) {
    D_global_asm_807F6180 = 255.0f;
    D_global_asm_807F6184 = 255.0f;
    D_global_asm_807F6188 = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3B7, 0, 0); // Texture
    D_global_asm_807F618C = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3B8, 0, 0); // Texture
}

// Jumptable, Displaylist stuff
#if 1 // NMDRAFT func_global_asm_8063CB40
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_36880/func_global_asm_8063CB40.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void *func_global_asm_8063CB40(void *arg0) {
    void *temp_a0_101;
    void *temp_a0_148;
    void *temp_a0_171;
    void *temp_a0_204;
    void *temp_a0_91;
    void *temp_a1_167;
    void *temp_a1_197;
    void *temp_a1_217;
    void *temp_a1_40;
    void *temp_a2_202;
    void *temp_a2_220;
    void *temp_a2_43;
    void *temp_a3_176;
    void *temp_a3_225;
    void *temp_a3_50;
    void *temp_v0_182;
    void *temp_v0_54;
    void *temp_v0_67;
    void *temp_v1_160;
    void *temp_v1_188;
    void *temp_v1_205;
    void *temp_v1_33;
    void *var_a0_66;

    M2C_FIELD(arg0, s32 *, 0) = 0xE7000000;
    temp_v1_33 = arg0 + 8;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(temp_v1_33, s32 *, 4) = 0x100000;
    M2C_FIELD(arg0, s32 *, 8) = 0xE3000A01;
    temp_a1_40 = temp_v1_33 + 8;
    M2C_FIELD(temp_v1_33, s32 *, 8) = 0xD9000000;
    temp_a2_43 = temp_a1_40 + 8;
    M2C_FIELD(temp_a1_40, s32 *, 4) = 0;
    M2C_FIELD(temp_a1_40, s32 *, 8) = 0xD9FFFFFF;
    temp_a3_50 = temp_a2_43 + 8;
    M2C_FIELD(temp_a2_43, s32 *, 4) = 0x200005;
    temp_v0_54 = temp_a3_50 + 8;
    M2C_FIELD(temp_a2_43, s32 *, 8) = 0xE3000F00;
    M2C_FIELD(temp_a3_50, s32 *, 4) = 0;
    M2C_FIELD(temp_v0_54, s32 *, 4) = -1;
    M2C_FIELD(temp_a3_50, s32 *, 8) = 0xD7000902;
    arg0 = temp_v0_54 + 8;
    var_a0_66 = arg0;
    if (func_global_asm_80659190() != 0) {
        temp_v0_67 = var_a0_66;
        var_a0_66 += 8;
        M2C_FIELD(temp_v0_67, s32 *, 4) = 0x10000;
        M2C_FIELD(temp_v0_67, s32 *, 0) = 0xD9FFFFFF;
        M2C_FIELD(var_a0_66, s32 *, 0) = 0xE200001C;
        M2C_FIELD(var_a0_66, s32 *, 4) = 0xC8104A50;
    } else {
        M2C_FIELD(var_a0_66, s32 *, 0) = 0xE200001C;
        M2C_FIELD(var_a0_66, s32 *, 4) = 0x0C184A50;
    }
    temp_a0_91 = var_a0_66 + 8;
    M2C_FIELD(temp_a0_91, s32 *, 4) = -0x2D;
    M2C_FIELD(var_a0_66, s32 *, 8) = 0xFCFFFE41;
    temp_a0_101 = temp_a0_91 + 8;
    switch (current_map) {
    case MAP_FUNKYS_STORE:
        M2C_FIELD(temp_a0_101, s32 *, 4) = -0x4C;
        M2C_FIELD(temp_a0_91, s32 *, 8) = 0xFA000000;
        break;
    case MAP_TEST_MAP:
    case MAP_JAPES_MOUNTAIN:
    case MAP_JAPES:
    case MAP_AZTEC_BEETLE_RACE:
        M2C_FIELD(temp_a0_101, s32 *, 4) = -0xB0;
        M2C_FIELD(temp_a0_91, s32 *, 8) = 0xFA000000;
        break;
    case MAP_AZTEC_TINY_TEMPLE:
        M2C_FIELD(temp_a0_101, s32 *, 4) = -0xC4;
        M2C_FIELD(temp_a0_91, s32 *, 8) = 0xFA000000;
        break;
    case MAP_JAPES_SHELL:
        M2C_FIELD(temp_a0_101, s32 *, 4) = -0x6A;
        M2C_FIELD(temp_a0_91, s32 *, 8) = 0xFA000000;
        break;
    default:
        M2C_FIELD(temp_a0_101, s32 *, 4) = -0xB0;
        M2C_FIELD(temp_a0_91, s32 *, 8) = 0xFA000000;
        break;
    }
    temp_a0_148 = temp_a0_101 + 8;
    M2C_FIELD(temp_a0_148, s32 *, 4) = 0x0107C07C;
    temp_v1_160 = temp_a0_148 + 8;
    M2C_FIELD(temp_a0_101, s32 *, 8) = (s32) (((s32) D_global_asm_807F6180 & 0xFFF) | 0xF2000000);
    M2C_FIELD(temp_a0_148, s32 *, 8) = 0xFD100000;
    temp_a1_167 = temp_v1_160 + 8;
    M2C_FIELD(temp_v1_160, void **, 4) = (void *) D_global_asm_807F6188;
    temp_a0_171 = temp_a1_167 + 8;
    M2C_FIELD(temp_v1_160, s32 *, 8) = 0xF5100000;
    M2C_FIELD(temp_a1_167, s32 *, 4) = 0x07014050;
    temp_a3_176 = temp_a0_171 + 8;
    M2C_FIELD(temp_a1_167, s32 *, 8) = 0xE6000000;
    M2C_FIELD(temp_a0_171, s32 *, 4) = 0;
    temp_v0_182 = temp_a3_176 + 8;
    M2C_FIELD(temp_a0_171, s32 *, 8) = 0xF3000000;
    M2C_FIELD(temp_a3_176, s32 *, 4) = 0x073FF200;
    M2C_FIELD(temp_a3_176, s32 *, 8) = 0xE8000000;
    M2C_FIELD(temp_v0_182, s32 *, 4) = 0;
    temp_v1_188 = temp_v0_182 + 8;
    M2C_FIELD(temp_v0_182, s32 *, 8) = 0xF5101000;
    M2C_FIELD(temp_v1_188, s32 *, 4) = 0x01014050;
    temp_a1_197 = temp_v1_188 + 8;
    M2C_FIELD(temp_a1_197, s32 *, 4) = 0x0207C07C;
    temp_a2_202 = temp_a1_197 + 8;
    temp_a0_204 = temp_a2_202 + 8;
    temp_v1_205 = temp_a0_204 + 8;
    M2C_FIELD(temp_v1_188, s32 *, 8) = (s32) (((s32) D_global_asm_807F6184 & 0xFFF) | 0xF2000000);
    M2C_FIELD(temp_a1_197, s32 *, 8) = 0xFD100000;
    M2C_FIELD(temp_a2_202, void **, 4) = (void *) D_global_asm_807F618C;
    M2C_FIELD(temp_a0_204, s32 *, 4) = 0x07014050;
    M2C_FIELD(temp_a2_202, s32 *, 8) = 0xF5100100;
    temp_a1_217 = temp_v1_205 + 8;
    M2C_FIELD(temp_v1_205, s32 *, 4) = 0;
    M2C_FIELD(temp_a0_204, s32 *, 8) = 0xE6000000;
    temp_a2_220 = temp_a1_217 + 8;
    M2C_FIELD(temp_a1_217, s32 *, 4) = 0x073FF200;
    M2C_FIELD(temp_v1_205, s32 *, 8) = 0xF3000000;
    M2C_FIELD(temp_a2_220, s32 *, 4) = 0;
    M2C_FIELD(temp_a1_217, s32 *, 8) = 0xE8000000;
    temp_a3_225 = temp_a2_220 + 8;
    M2C_FIELD(temp_a2_220, s32 *, 8) = 0xF5101100;
    M2C_FIELD(temp_a3_225, s32 *, 4) = 0x02014050;
    return temp_a3_225 + 8;
}
#endif

void func_global_asm_8063CE64(void) {
    D_global_asm_807F6180 -= 1.234;
    if (D_global_asm_807F6180 < 0.0) {
        D_global_asm_807F6180 = 255.0f;
    }
    D_global_asm_807F6184 -= 0.45;
    if (D_global_asm_807F6184 < 0.0) {
        D_global_asm_807F6184 = 255.0f;
    }
}

void func_global_asm_8063CF0C(void) {
    D_global_asm_807F6190 = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, 0x3E0, 1, 0); // Texture
}

extern f32 D_global_asm_80747E00;
extern f32 D_global_asm_80747E04;
extern s16 D_global_asm_80747E08;

Gfx *func_global_asm_8063CF3C(Gfx *dl) {
    gDPPipeSync(dl++);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
    gDPSetTextureLOD(dl++, G_TL_TILE);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 1, 1, G_ON);
    if (func_global_asm_80659190()) {
        gSPSetGeometryMode(dl++, G_FOG);
        gDPSetRenderMode(dl++, G_RM_FOG_SHADE_A, G_RM_ZB_XLU_SURF2);
        gDPSetCombineLERP(dl++, 0, 0, 0, 0, TEXEL0, 0, TEXEL1, 0, TEXEL1, 0, TEXEL0, 0, COMBINED, 0, PRIMITIVE, 0);
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, D_global_asm_80747E08);
    } else {
        gDPSetRenderMode(dl++, G_RM_PASS, G_RM_ZB_XLU_SURF2);
        gDPSetCombineLERP(dl++, 0, 0, 0, 0, TEXEL0, 0, TEXEL1, 0, TEXEL1, 0, TEXEL0, 0, COMBINED, 0, SHADE, 0);
    }
    gDPSetTextureImage(dl++, G_IM_FMT_IA, G_IM_SIZ_16b, 1, (s32)D_global_asm_807F6190 + 0x80000000);
    gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD);
    gDPLoadSync(dl++);
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 2047, 256);
    gDPPipeSync(dl++);\
    gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD);\
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x00FC, 0x00FC);
    gDPSetTileSize(dl++, 1, 0, (s32)D_global_asm_80747E00, 0x00FC, 0x00FC);
    gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 0x0000, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 6, 1, G_TX_NOMIRROR | G_TX_WRAP, 6, 1);
    gDPSetTileSize(dl++, 2, 0, (s32)D_global_asm_80747E04, 0x00FC, 0x00FC);
    gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 0x0000, 2, 0, G_TX_NOMIRROR | G_TX_WRAP, 6, 1, G_TX_NOMIRROR | G_TX_WRAP, 6, 1);
    return dl;
}

void func_global_asm_8063D1D8(void) {
    D_global_asm_80747E00 -= 5.0;
    if (D_global_asm_80747E00 < 0.0) {
        D_global_asm_80747E00 = 255.0f;
    }
    D_global_asm_80747E04 -= 2.0;
    if (D_global_asm_80747E04 < 0.0) {
        D_global_asm_80747E04 = 255.0f;
    }
}

typedef struct {
    s16 unk0; // Texture index
    s16 unk2;
    void *unk4; // Pointer to an uncompressed texture
} GlobalASMStruct77;

extern GlobalASMStruct77 D_global_asm_80747E0C[];

void func_global_asm_8063D288(void) {
    s32 i;

    D_global_asm_807F6194 = 0;
    for (i = 0; i < 11; i++) {
        // Texture (Uncompressed)
        D_global_asm_80747E0C[i].unk4 = getPointerTableFile(TABLE_07_TEXTURES_UNCOMPRESSED, D_global_asm_80747E0C[i].unk0, 1, 0);
    }
}

typedef struct {
    void *unk0;
    s32 unk4;
} GlobalASMStruct78;

extern GlobalASMStruct78 D_global_asm_80747E10[];

Gfx *func_global_asm_8063D2E4(Gfx *dl) {
    s32 new_var;
    gDPPipeSync(dl++);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPClearGeometryMode(dl++, (((((((((G_ZBUFFER | G_SHADE) | G_CULL_BOTH) | G_FOG) | G_LIGHTING) | G_TEXTURE_GEN) | G_TEXTURE_GEN_LINEAR) | G_LOD) | G_SHADING_SMOOTH) | G_CLIPPING) | 0x0040F9FA);
    gSPSetGeometryMode(dl++, ((G_ZBUFFER | G_SHADE) | G_CULL_BACK) | G_SHADING_SMOOTH);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_PASS, G_RM_ZB_XLU_SURF2);
    gDPSetCombineMode(dl++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    new_var = D_global_asm_80747E10[D_global_asm_807F6194].unk0;
    gDPSetTextureImage(dl++, G_IM_FMT_IA, G_IM_SIZ_16b, 1, (void *) (new_var + 0x80000000));
    gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD);
    gDPLoadSync(dl++);
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 1023, 256);
    gDPPipeSync(dl++);
    gDPSetTile(dl++, G_IM_FMT_IA, G_IM_SIZ_8b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD);\
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, 0, 0x00FC, 0x007C);
    return dl;
}

void func_global_asm_8063D468(void) {
    D_global_asm_807F6194++;
    if (D_global_asm_807F6194 == 11) {
        D_global_asm_807F6194 = 0;
    }
}

void func_global_asm_8063D494(void) {
    D_global_asm_807F6198 = 0.0f;
}

extern f32 D_global_asm_807F6198;

Gfx *func_global_asm_8063D4A4(Gfx *dl) {
    gDPPipeSync(dl++);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_PASS, G_RM_ZB_XLU_SURF2);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA2);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, (s32)D_global_asm_807F6198, 0x00FC, 0x00FC);
    return dl;
}

void func_global_asm_8063D5AC(void) {
    D_global_asm_807F6198 -= 0.865;
    if (D_global_asm_807F6198 < 0.0) {
        D_global_asm_807F6198 = 255.0f;
    }
}

void func_global_asm_8063D608(void) {
    D_global_asm_807F619C = getPointerTableFile(TABLE_25_TEXTURES_GEOMETRY, 0x1765, 1, 0); // Texture
}

extern f32 D_global_asm_807F61A0;

Gfx *func_global_asm_8063D638(Gfx *dl) {
    s32 alpha;

    gDPPipeSync(dl++);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);
    gDPSetTextureLOD(dl++, G_TL_LOD);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetRenderMode(dl++, G_RM_PASS, G_RM_ZB_XLU_SURF2);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA, G_CC_MODULATEIA_PRIM2);

    switch (current_map) {
        case MAP_DK_ISLES_OVERWORLD:
        case MAP_CASTLE_BARREL_BLAST:
            alpha = 0xFF;
            break;
        case MAP_GALLEON_BARREL_BLAST:
        case MAP_FUNGI_BARREL_BLAST:
            alpha = 0x96;
            break;
        default:
            alpha = 0x50;
            break;
    }

    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, alpha);
    // TODO: Better match for this
    gDPLoadTextureBlock(dl++, (s32)D_global_asm_807F619C + 0x80000000, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetTileSize(dl++, G_TX_RENDERTILE, 0, (s32)D_global_asm_807F61A0, 0x007C, 0x007C);
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);

    return dl;
}

void func_global_asm_8063D854(void) {
    switch (current_map) {
        case MAP_CASTLE_BARREL_BLAST:
            D_global_asm_807F61A0 -= 2.0;
            break;
        case MAP_FUNGI_BARREL_BLAST:
            D_global_asm_807F61A0 -= 1.0;
            break;
        default:
            D_global_asm_807F61A0 -= 1.0;
            break;
    }
    if (D_global_asm_807F61A0 < 0.0) {
        D_global_asm_807F61A0 = 255.0f;
    }
}
