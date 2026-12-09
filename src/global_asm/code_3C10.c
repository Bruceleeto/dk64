#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4; // Permanent Flag Index
} GlobalASMStruct41;
extern GlobalASMStruct41 D_global_asm_80744800[];

extern u8 D_global_asm_80744820;
extern u8 D_global_asm_80744824;
extern u8 D_global_asm_80744828;
extern u8 D_global_asm_807444F8;

// rodata
const u8 D_global_asm_807565E0[] = {
    0x01,
    0x0F,
    0x05,
    0x19,
    0x07,
    0x1A,
    0x1E,
    0x30,
    0x48,
    0x57,
    0x2A,
    0x11,
    0x26,
    0x0A,
    0x73,
    0x74,
    0x75,
    0x12,
    0x76,
    0x77,
    0x78,
    0x20,
    0x79,
    0x7A,
    0x7B,
    0x42,
    0x44,
    0x45,
    0x7C,
    0x43,
    0x4A,
    0x4B,
    0x7D,
    0x7E,
    0x7F,
    0x80,
    0x41,
    0x4D,
    0x81,
    0x82,
    0x4E,
    0x4F,
    0x83,
    0x60,
    0x84,
    0x85,
    0x63,
    0x86,
    0x87,
    0x68,
    0x88,
    0x89,
    0x67,
    0x8A,
    0x8B,
    0x8C,
    0x65,
    0x8D,
    0x8E,
    0x8F,
    0x90,
    0x91,
    0x92,
    0x93,
    0x66,
    0x94,
    0x95,
    0x96,
    0x35,
    0x49,
    0x9B,
    0x9C,
    0x9D,
    0x9E,
    0x9F,
    0xA0,
    0xA1,
    0xA2,
    0x00,
    0x00,
};

const u8 D_global_asm_80756630[] = {
    0x0A,
    0x0B,
    0x0C,
    0x0D,
    0x00,
    0x02,
    0x03,
    0x04,
    0x05,
    0x06,
    0x0E,
    0x08,
    0x01,
    0x0F,
    0x0F,
    0x0F,
    0x0F,
    0x10,
    0x10,
    0x10,
    0x10,
    0x11,
    0x11,
    0x11,
    0x11,
    0x12,
    0x12,
    0x12,
    0x12,
    0x13,
    0x13,
    0x13,
    0x13,
    0x14,
    0x14,
    0x14,
    0x14,
    0x15,
    0x15,
    0x15,
    0x16,
    0x16,
    0x16,
    0x17,
    0x17,
    0x17,
    0x18,
    0x18,
    0x18,
    0x19,
    0x19,
    0x19,
    0x1A,
    0x1A,
    0x1A,
    0x1A,
    0x1B,
    0x1B,
    0x1B,
    0x1B,
    0x1C,
    0x1C,
    0x1C,
    0x1C,
    0x1D,
    0x1D,
    0x1D,
    0x1D,
    0x1E,
    0x1F,
    0x20,
    0x21,
    0x27,
    0x23,
    0x24,
    0x25,
    0x22,
    0x26,
    0x00,
    0x00,
};

extern u8 D_global_asm_8076A0B1;
extern u8 D_global_asm_8076A0B2;
extern u8 loading_zone_transition_type;
extern f32 loading_zone_transition_speed;
extern s16 D_global_asm_8076AEF2;
extern u16 D_global_asm_8076AEF4;
extern u8 D_global_asm_8076AEF6;

extern Struct8076A160 D_global_asm_8076A160[];
extern s16 D_global_asm_8076AEE2;
extern f32 D_global_asm_8076AEE4; // X Position
extern f32 D_global_asm_8076AEE8; // Y Position
extern f32 D_global_asm_8076AEEC; // Z Position
extern s16 D_global_asm_8076AEF0; // Angle?

extern s32 D_global_asm_807F6010;
extern s32 D_global_asm_807FBB68;
extern u16 D_global_asm_807FC930[];

typedef struct {
    u16 void_map;
    u16 dest_map;
    u8 dest_exit;
    u8 unk5;
} struct_void_location;

extern struct_void_location D_global_asm_8074475C[];
extern u8 D_global_asm_80744828;
extern u16 D_global_asm_8076AEF4;
extern u8 D_global_asm_8076AEF6;

extern u16 D_global_asm_80744748[];

s32 func_global_asm_805FEF10(s32 *arg0) {
    s32 found;
    s32 i;

    found = FALSE;
    for (i = 0; i < 4U && !found; i++) {
        found = gPlayerPointer->unk58 == D_global_asm_80744800[i].unk0;
        if (found) {
            *arg0 = D_global_asm_80744800[i].unk4;
        }
    }
    return found;
}

s32 func_global_asm_805FEF74(Maps map) {
    s32 lobbyIndex;

    for (lobbyIndex = 0; lobbyIndex < 9; lobbyIndex++) {
        if (map == D_global_asm_80744734[lobbyIndex]) {
            return TRUE;
        }
    }

    return FALSE;
}

// level_index_mapping lookup
u8 func_global_asm_805FF000(u8 map) {
    return D_global_asm_807445E0[map];
}

// TODO: Yuk, get rid of temp variable if possible
// getKongUnlockedFlagIndex(s32 actorBehaviour, s32 kongIndex);
s32 func_global_asm_805FF018(s32 actorBehaviour, s32 kongIndex) {
    s32 temp;
    temp = D_global_asm_80744720[kongIndex];
    return temp;
}

// Returns a level index for a given map
u8 getLevelIndex(u8 map, u8 arg1) {
    u8 levelIndex;
    Maps _map;
    s32 sp24;
    s32 temp;

    _map = map;
    levelIndex = D_global_asm_807445E0[_map];
    if ((levelIndex == 0xD) || (levelIndex == 9)) {
        if (func_global_asm_805FF800(&_map, &sp24)) {
            levelIndex = D_global_asm_807445E0[_map];
        }
    }
    if (arg1) {
        if (func_global_asm_805FEF74(_map)) {
            levelIndex = 7;
        }
    }
    return levelIndex;
}

u8 func_global_asm_805FF0C8(void) {
    s32 levelIndex = getLevelIndex(current_map, FALSE);
    return D_global_asm_807FC930[levelIndex] >= D_global_asm_807446C0[levelIndex];
}

void func_global_asm_805FF118(void) {
    s32 i;
    for (i = 0; i < 18; i++) {
        D_global_asm_8076A160[i].unk0 = FALSE;
    }
}

void func_global_asm_805FF158(u8 arg0) {
    D_global_asm_80744824 = arg0;
}

void func_global_asm_805FF168(void) {
    loading_zone_transition_type = D_global_asm_80744824;
    D_global_asm_80744824 = 1;
}

void func_global_asm_805FF188(s16 map, u8 exit) {
    D_global_asm_80744828 = TRUE;
    D_global_asm_8076AEF4 = map;
    D_global_asm_8076AEF6 = exit;
}

void func_global_asm_805FF1B0(s32 player_index) {
    u16 pad;
    u16 new_map;
    s32 limit;
    s32 i;
    u16 new_exit;
    u8 found_special_void;

    limit = 0xB;
    i = 0;
    new_exit = 0;
    found_special_void = FALSE;
    if (D_global_asm_80744828) {
        new_map = D_global_asm_8076AEF4; // Void Map
        new_exit = D_global_asm_8076AEF6; // Void Exit
    } else {
        found_special_void = FALSE;
        if (func_global_asm_805FEF74(current_map) != 0) {
            new_map = current_map;
        } else {
            s32 level_index;
            found_special_void = FALSE;
            new_exit = 0;
            level_index = getLevelIndex((u8)current_map, 0U);
            new_map = D_global_asm_80744748[level_index];
            while ((!found_special_void) && (i < limit)) {
                if (current_map == D_global_asm_8074475C[i].void_map) {
                    new_map = D_global_asm_8074475C[i].dest_map;
                    new_exit = D_global_asm_8074475C[i].dest_exit;
                    found_special_void = TRUE;
                }
                i++;
            }
        }
    }
    if (!found_special_void) {
        func_global_asm_805FFFC8();
    }
    func_global_asm_805FF378(new_map, new_exit);
    D_global_asm_80744828 = FALSE;
}

void func_global_asm_805FF2F4(void) {
    Maps map;
    s32 exit;

    if (current_map != MAP_DK_ISLES_OVERWORLD) {
        func_global_asm_805FFFC8();
        map = D_global_asm_80744734[getLevelIndex(current_map, FALSE)];
        exit = 1;
    } else {
        map = current_map;
        exit = 0;
    }
    setFlag(TEMPFLAG_PLAYER_STUCK_CUTSCENE, TRUE, FLAG_TYPE_TEMPORARY);
    func_global_asm_805FF378(map, exit);
}

void func_global_asm_805FF378(Maps nextMap, s32 nextExit) {
    func_global_asm_806F5378();
    if (is_cutscene_active == 6 || !func_global_asm_80712798()) {
        func_global_asm_80712F10(&nextMap, &nextExit);
        if (nextMap != -1) {
            if (current_character_index[0] >= 6) {
                current_character_index[0] = func_global_asm_806C8DE0(0);
            }
            D_global_asm_8076A0B1 |= 1;
            D_global_asm_8076AEF2 = current_map;
            next_map = nextMap;
            next_exit = nextExit;
            D_global_asm_8076A0B2 = 3;
            func_global_asm_805FF168();
            loading_zone_transition_speed = 1.0f;
            if (D_global_asm_807444F8 != 1 && loading_zone_transition_type == 1 && !(D_global_asm_807FBB68 & 2) && current_map != MAP_DK_RAP) {
                playSong(MUSIC_44_DK_TRANSITION_CLOSING, 1.0f);
            }
            func_global_asm_807313BC();
            func_global_asm_805FF5A0(nextMap);
            if (D_global_asm_807FBB64 & 1) {
                func_boss_8002920C();
            }
        }
    }
}

void func_global_asm_805FF4D8(Maps map, s32 exit) {
    func_global_asm_806F5378();
    global_properties_bitfield |= 0x100;
    next_map = map;
    next_exit = exit;
    D_global_asm_8076AEF2 = current_map;
    func_global_asm_807313BC();
    func_global_asm_805FF5A0(map);
}

typedef struct {
    Maps race_map; // Map
    Maps container_map; // Map
    s32 container_exit; // Exit
} GlobalASMStruct42;

// TODO: Use map enums
extern GlobalASMStruct42 D_global_asm_807447A0[]; // = {
    //{ 0x06, 0x07, 0x0E },
    //{ 0x0E, 0x26, 0x11 },
    //{ 0x1B, 0x1A, 0x10 },
    //{ 0x27, 0x1E, 0x13 },
    //{ 0x37, 0x30, 0x10 },
    //{ 0x52, 0x48, 0x06 },
    //{ 0x6A, 0x70, 0x01 },
    //{ 0xB9, 0x71, 0x01 },
//};

void func_global_asm_805FF544(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (current_map == D_global_asm_807447A0[i].race_map) {
            func_global_asm_805FF378(D_global_asm_807447A0[i].container_map, D_global_asm_807447A0[i].container_exit);
            return;
        }
    }
}

void func_global_asm_805FF5A0(Maps map) {
    s32 index = func_global_asm_80600080(map);

    if (index != -1) {
        D_global_asm_8076AEE2 = D_global_asm_8076A160[index].unk2;
        D_global_asm_8076AEE4 = D_global_asm_8076A160[index].xPosition; // X Position (exit)
        D_global_asm_8076AEE8 = D_global_asm_8076A160[index].yPosition; // Y Position (exit)
        D_global_asm_8076AEEC = D_global_asm_8076A160[index].zPosition; // Z Position (exit)
        D_global_asm_8076AEF0 = D_global_asm_8076A160[index].yRotation; // Angle? (exit)
    } else {
        D_global_asm_8076AEE2 = 0;
    }
}

void func_global_asm_805FF628(Maps map, s32 exit) {
    func_global_asm_805FFEF8(current_map);
    func_global_asm_805FF378(map, exit);
}

void func_global_asm_805FF660(u8 arg0) {
    D_global_asm_80744820 = arg0;
}

void func_global_asm_805FF670(void) {
    f32 temp_f20;
    s16 spawn_x;
    s16 spawn_z;
    s16 phi_s1;

    if (D_global_asm_80744820 != 0) {
        playCutscene(gPlayerPointer, 2, 5);
        func_global_asm_806F8BC4(1, 0, 0);
        for (phi_s1 = 0; phi_s1 < D_global_asm_80744820; phi_s1++) {
            temp_f20 = (phi_s1 * 2) + 0x1E;
            spawn_x = gPlayerPointer->x_position - (func_global_asm_80612794(gPlayerPointer->y_rotation) * temp_f20);
            spawn_z = gPlayerPointer->z_position - (func_global_asm_80612790(gPlayerPointer->y_rotation) * temp_f20);
            func_global_asm_806A5DF0(
                0x35,
                spawn_x,
                gPlayerPointer->y_position + 20.0f + (phi_s1 * 5),
                spawn_z,
                gPlayerPointer->y_rotation,
                1,
                -1,
                0
            );
        }
        D_global_asm_80744820 = 0;
    }
}

s32 func_global_asm_805FF800(Maps *arg0, s32 *arg1) {
    s32 phi_v1 = FALSE;
    s32 i = 0;

    while (i < 18 && !phi_v1) {
        if (D_global_asm_8076A160[i].unk0 && (D_global_asm_8076A160[i].unk2 & 2)) {
            phi_v1 = TRUE;
        } else {
            i++;
        }
    }
    if (phi_v1) {
        *arg0 = D_global_asm_8076A160[i].unk12; // Map
        *arg1 = D_global_asm_8076A160[i].unk14;
    }
    return phi_v1;
}

void func_global_asm_805FF898(void) {
    Maps map;
    s32 exit;

    if (func_global_asm_805FF800(&map, &exit)) {
        func_global_asm_805FFEF8(current_map);
        func_global_asm_805FF378(map, exit);
        return;
    }
    if (gameIsInSnidesBonusGameMode()) {
        func_global_asm_805FF378(MAP_SNIDES_HQ, 0);
    }
}

void func_global_asm_805FF8F8(void) {
    if (gameIsInMysteryMenuMinigameMode()) {
        func_global_asm_805FF378(MAP_MAIN_MENU, 0);
    } else {
        func_global_asm_805FF898();
    }
}

// arg0 likely map
s32 func_global_asm_805FF938(s16 arg0) {
    s32 phi_v1 = FALSE;
    s32 i = 0;

    while (i < 18 && !phi_v1) {
        if (D_global_asm_8076A160[i].unk0 && (arg0 == D_global_asm_8076A160[i].unk12)) {
            phi_v1 = TRUE;
        } else {
            i++;
        }
    }
    return phi_v1;
}

#if 1 // NMDRAFT func_global_asm_805FF9AC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_3C10/func_global_asm_805FF9AC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_806115A8(void **);          /* extern */
M2C_UNK func_global_asm_8063B8D8(void **, M2C_UNK *); /* extern */
M2C_UNK func_global_asm_8063BBB0(void **, s32 *);   /* extern */

void func_global_asm_805FF9AC(enum map_e arg0, s32 arg1, s32 arg2, s16 arg3) {
    M2C_UNK sp50;
    s32 sp4C;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    Struct8076A160 *sp28;
    Struct8076A160 *var_s1_30;
    Struct8076A160 *var_s1_59;
    Struct8076A160 *var_s1_73;
    Struct8076A160 *var_v0_164;
    s16 var_s0_159;
    s32 var_v0_27;
    s32 var_v0_71;
    s32 var_v1_28;
    s32 var_v1_72;
    void **temp_s0_107;
    void **temp_s0_113;
    void *temp_v0_310;
    void *temp_v1_314;

    var_v0_27 = 0;
    var_v1_28 = 0;
    var_s1_30 = &D_global_asm_8076A160[0];
loop_1:
    if ((var_s1_30->unk0 != 0) && (current_map == var_s1_30->unk12)) {
        var_v0_27 = 1;
    } else {
        var_v1_28 += 1;
        var_s1_30 += 0xC0;
    }
    if ((var_v1_28 < 0x12) && (var_v0_27 == 0)) {
        goto loop_1;
    }
    if (var_v0_27 != 0) {
        var_s1_59 = &D_global_asm_8076A160[var_v1_28];
        sp4C = var_v1_28;
        func_global_asm_805FFEF8(current_map);
        goto block_17;
    }
    var_v0_71 = 0;
    var_v1_72 = 0;
    var_s1_73 = &D_global_asm_8076A160[0];
loop_10:
    if (var_s1_73->unk0 == 0) {
        var_v0_71 = 1;
    } else {
        var_v1_72 += 1;
        var_s1_73 += 0xC0;
    }
    if ((var_v1_72 < 0x12) && (var_v0_71 == 0)) {
        goto loop_10;
    }
    var_s1_59 = &D_global_asm_8076A160[var_v1_72];
    if (var_v0_71 == 0) {
        sp4C = var_v1_72;
        raiseException(0xAU, 0, 0, 0);
block_17:
        var_v1_72 = sp4C;
    }
    sp4C = var_v1_72;
    func_global_asm_806F5378();
    temp_s0_107 = &var_s1_59->unk18;
    func_global_asm_8063B8D8(temp_s0_107, &sp50);
    func_global_asm_806115A8(temp_s0_107);
    temp_s0_113 = &var_s1_59->unk20;
    func_global_asm_8063BBB0(temp_s0_113, &var_s1_59->unk1C);
    if (var_s1_59->unk20 != NULL) {
        func_global_asm_806115A8(temp_s0_113);
    }
    var_s1_59->unk2 = arg3;
    if (arg3 & 1) {
        var_s1_59->xPosition = gPlayerPointer->position.f[0];
        var_s1_59->yPosition = gPlayerPointer->position.f[1];
        var_s1_59->zPosition = gPlayerPointer->position.f[2];
        var_s1_59->yRotation = gPlayerPointer->y_rotation;
    }
    var_s1_59->unk12 = (s16) current_map;
    if (arg3 & 2) {
        var_s1_59->unk14 = (u8) arg2;
    }
    var_s0_159 = 0;
    if (D_global_asm_807F6C28 > 0) {
        var_v0_164 = &D_global_asm_8076A160[sp4C];
        do {
            sp28 = var_v0_164;
            func_global_asm_80659620(&sp40, &sp3C, &sp38, var_s0_159);
            sp28->chunk_rgb[0].red = (u8) (u32) ((f64) sp40 * 255.0);
            sp28->chunk_rgb[0].green = (u8) (u32) ((f64) sp3C * 255.0);
            sp28->chunk_rgb[0].blue = (u8) (u32) ((f64) sp38 * 255.0);
            var_s0_159 += 1;
            var_v0_164 = sp28 + 3;
        } while (var_s0_159 < D_global_asm_807F6C28);
    }
    D_global_asm_80750ACC = 1;
    temp_v0_310 = gPlayerPointer->AAD_as_array[0];
    D_global_asm_807FD56C = M2C_FIELD(temp_v0_310, s32 *, 0x1F0);
    temp_v1_314 = M2C_FIELD(temp_v0_310, void **, 0x1AC);
    if (temp_v1_314 != NULL) {
        D_global_asm_807FD570 = (s16) M2C_FIELD(temp_v1_314, s32 *, 0x58);
    } else {
        D_global_asm_807FD570 = 0;
    }
    var_s1_59->unk0 = 1;
    func_global_asm_805FF378(arg0, arg1);
}
#endif

extern u8 D_global_asm_80750ACC;
extern s32 D_global_asm_807FD56C;
extern s16 D_global_asm_807FD570;

extern s32 D_global_asm_807F6C28;

/*
// Eh, made some progress...
void func_global_asm_805FF9AC(Maps arg0, s32 arg1, s32 arg2, s16 arg3) {
    s32 sp50;
    s32 sp4C;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    Struct8076A160 *var_s1;
    Struct8076A160 *var_v0_3;
    f64 temp_f20;
    s16 var_s0;
    s32 var_v0;
    s32 i;
    PlayerAdditionalActorData *temp_v0;

    var_v0 = FALSE;
    i = 0;
    while ((i < 0x12) && (!var_v0)) {
        if ((D_global_asm_8076A160[i].unk0 != 0) && (current_map == D_global_asm_8076A160[i].unk12)) {
            var_v0 = TRUE;
        } else {
            i += 1;
        }
    }
    if (var_v0) {
        var_s1 = &D_global_asm_8076A160[i];
        sp4C = i;
        func_global_asm_805FFEF8(current_map);
        goto block_17;
    }
    var_v0 = FALSE;
    i = 0;
    while ((i < 0x12) && (!var_v0)) {
        if (D_global_asm_8076A160[i].unk0 == 0) {
            var_v0 = TRUE;
        } else {
            i++;
        }
    }
    var_s1 = &D_global_asm_8076A160[i];
    if (!var_v0) {
        sp4C = i;
        raiseException(0xA, 0, 0, 0);
block_17:
        i = sp4C;
    }
    sp4C = i;
    func_global_asm_806F5378();
    func_global_asm_8063B8D8(&var_s1->unk18, &sp50);
    func_global_asm_806115A8(&var_s1->unk18);
    func_global_asm_8063BBB0(&var_s1->unk20, &var_s1->unk1C);
    if (var_s1->unk20 != 0) {
        func_global_asm_806115A8(&var_s1->unk20);
    }
    var_s1->unk2 = arg3;
    if (arg3 & 1) {
        var_s1->xPosition = gPlayerPointer->x_position;
        var_s1->yPosition = gPlayerPointer->y_position;
        var_s1->zPosition = gPlayerPointer->z_position;
        var_s1->yRotation = gPlayerPointer->y_rotation;
    }
    var_s1->unk12 = current_map;
    if (arg3 & 2) {
        var_s1->unk14 = arg2;
    }
    var_s0 = 0;
    temp_f20 = 255.0;
    var_v0_3 = &D_global_asm_8076A160[sp4C];
    for (var_s0 = 0; var_s0 < D_global_asm_807F6C28; var_s0++) {
        func_global_asm_80659620(&sp40, &sp3C, &sp38, var_s0);
        var_v0_3->pad24[0] = sp40 * temp_f20;
        var_v0_3->pad24[1] = sp3C * temp_f20;
        var_v0_3->pad24[2] = sp38 * temp_f20;
        var_v0_3 += 3;
    }
    D_global_asm_80750ACC = 1;
    temp_v0 = gPlayerPointer->PaaD;
    D_global_asm_807FD56C = temp_v0->unk1F0;
    if (temp_v0->unk1AC != NULL) {
        D_global_asm_807FD570 = temp_v0->unk1AC->unk58;
    } else {
        D_global_asm_807FD570 = 0;
    }
    var_s1->unk0 = 1;
    func_global_asm_805FF378(arg0, arg1);
}
*/

// arg0 likely map
s32 func_global_asm_805FFE50(s32 arg0, s16 arg1, s16 arg2) {
    s32 i = 0;
    s32 phi_a3 = FALSE;

    while (!phi_a3 && i < 18) {
        if (arg0 == D_global_asm_8076A160[i].unk12) {
            phi_a3 = TRUE;
        } else {
            i++;
        }
    }
    if (!phi_a3) {
        return FALSE;
    }
    func_global_asm_8063BEC0(D_global_asm_8076A160[i].unk20, D_global_asm_8076A160[i].unk1C, arg1, arg2);
    return TRUE;
}

void func_global_asm_805FFEF8(Maps map) {
    s32 phi_v1 = FALSE;
    s32 i = 0;

    while (i < 18 && !phi_v1) {
        if (D_global_asm_8076A160[i].unk0 && (map == D_global_asm_8076A160[i].unk12)) {
            phi_v1 = TRUE;
        } else {
            i++;
        }
    }
    if (phi_v1) {
        func_global_asm_80611614(&D_global_asm_8076A160[i].unk18);
        free(D_global_asm_8076A160[i].unk18);
        if (D_global_asm_8076A160[i].unk1C != 0) {
            func_global_asm_80611614(&D_global_asm_8076A160[i].unk20);
            free(D_global_asm_8076A160[i].unk20);
        }
        D_global_asm_8076A160[i].unk0 = FALSE;
        D_global_asm_807F6010 = 0;
    }
}

void func_global_asm_805FFFC8(void) {
    s32 i;
    for (i = 0; i < 18; i++) {
        if (D_global_asm_8076A160[i].unk0) {
            func_global_asm_80611614(&D_global_asm_8076A160[i].unk18);
            free(D_global_asm_8076A160[i].unk18);
            if (D_global_asm_8076A160[i].unk1C != 0) {
                func_global_asm_80611614(&D_global_asm_8076A160[i].unk20);
                free(D_global_asm_8076A160[i].unk20);
            }
            D_global_asm_8076A160[i].unk0 = FALSE;
        }
    }
}

void func_global_asm_80600044(s32 arg0) {
    func_global_asm_805FFFC8();
    func_global_asm_805FF378(D_global_asm_80744734[arg0], 1);
}

s32 func_global_asm_80600080(Maps map) {
    s32 i;
    for (i = 0; i < 18; i++) {
        if (D_global_asm_8076A160[i].unk0 && map == D_global_asm_8076A160[i].unk12) {
            return i;
        }
    }
    return -1;
}

// matching, but D_global_asm_8076A160 needs .bss fixing
// https://decomp.me/scratch/XElo0
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80600174)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_3C10/func_global_asm_80600174.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s16 D_global_asm_8076A162;
extern f32 D_global_asm_8076A164;
extern f32 D_global_asm_8076A168;
extern u8 D_global_asm_8076A220;
extern s16 D_global_asm_8076A222;
extern f32 D_global_asm_8076A224;
extern f32 D_global_asm_8076A228;
extern M2C_UNK D_global_asm_8076A2E0;

s16 func_global_asm_80600174(f32 *arg0, f32 *arg1, f32 *arg2) {
    M2C_UNK *var_a0_43;
    s16 var_v1_25;

    if ((D_global_asm_8076A160->unk0 != 0) && (D_global_asm_8076A162 & 1)) {
        *arg0 = D_global_asm_8076A164;
        *arg1 = D_global_asm_8076A168;
        *arg2 = D_global_asm_8076A168;
        return 0;
    }
    var_v1_25 = 2;
    if ((D_global_asm_8076A220 != 0) && (D_global_asm_8076A222 & 1)) {
        *arg0 = D_global_asm_8076A224;
        *arg1 = D_global_asm_8076A228;
        *arg2 = D_global_asm_8076A228;
        return 1;
    }
    var_a0_43 = &D_global_asm_8076A2E0;
loop_7:
    if ((M2C_FIELD(var_a0_43, u8 *, 0) != 0) && (M2C_FIELD(var_a0_43, s16 *, 2) & 1)) {
        *arg0 = M2C_FIELD(var_a0_43, f32 *, 4);
        *arg1 = M2C_FIELD(var_a0_43, f32 *, 8);
        *arg2 = M2C_FIELD(var_a0_43, f32 *, 0xC);
        return var_v1_25;
    }
    if ((M2C_FIELD(var_a0_43, u8 *, 0xC0) != 0) && (M2C_FIELD(var_a0_43, s16 *, 0xC2) & 1)) {
        *arg0 = M2C_FIELD(var_a0_43, f32 *, 0xC4);
        *arg1 = M2C_FIELD(var_a0_43, f32 *, 0xC8);
        *arg2 = M2C_FIELD(var_a0_43, f32 *, 0xCC);
        return (s16) (var_v1_25 + 1);
    }
    if ((M2C_FIELD(var_a0_43, u8 *, 0x180) != 0) && (M2C_FIELD(var_a0_43, s16 *, 0x182) & 1)) {
        *arg0 = M2C_FIELD(var_a0_43, f32 *, 0x184);
        *arg1 = M2C_FIELD(var_a0_43, f32 *, 0x188);
        *arg2 = M2C_FIELD(var_a0_43, f32 *, 0x18C);
        return (s16) (var_v1_25 + 2);
    }
    if ((M2C_FIELD(var_a0_43, u8 *, 0x240) != 0) && (M2C_FIELD(var_a0_43, s16 *, 0x242) & 1)) {
        *arg0 = M2C_FIELD(var_a0_43, f32 *, 0x244);
        *arg1 = M2C_FIELD(var_a0_43, f32 *, 0x248);
        *arg2 = M2C_FIELD(var_a0_43, f32 *, 0x24C);
        return (s16) (var_v1_25 + 3);
    }
    var_v1_25 += 4;
    var_a0_43 += 0x300;
    if (var_v1_25 == 0x12) {
        return -1;
    }
    goto loop_7;
}
#endif

int func_global_asm_80689C20(s32, s32, s32, f32, f32, f32);
void func_global_asm_80631F58(void*, void*, void*);
s16 func_global_asm_80600174(f32*, f32*, f32*);

/*
static Struct8076A160 D_global_asm_8076A160[18];

s16 func_global_asm_80600174(f32 *x, f32 *y, f32 *z) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(D_global_asm_8076A160); i++) {
        if (D_global_asm_8076A160[i].unk0) {
            if ((D_global_asm_8076A160[i].unk2 & 1)) {
                *x = D_global_asm_8076A160[i].xPosition;
                *y = D_global_asm_8076A160[i].yPosition;
                *z = D_global_asm_8076A160[i].zPosition;
                return i;
            }
        }
    }
    return -1;
}
*/

s32 func_global_asm_80600340(s32 arg0, u8 arg1, s32 *arg2) {
    s32 sp3C;
    s32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    u8 temp_1 = func_global_asm_80600174(&sp34, &sp30, &sp2C);
    if (temp_1 == -1) {
        return -1;
    }
    func_global_asm_80631F58(D_global_asm_8076A160[temp_1].unk18, &sp3C, &sp38);
    *arg2 = D_global_asm_8076A160[temp_1].unk12;
    return func_global_asm_80689C20(sp38, arg0, arg1, sp34, sp30, sp2C);
}

typedef struct global_asm_struct_2 {
    s32 unk0; // Bitfield
    s32 unk4;
    s32 unk8;
} GlobalASMStruct2;

extern GlobalASMStruct2 D_global_asm_8074482C[];
extern GlobalASMStruct2 D_global_asm_80744834[];

void func_global_asm_806003EC(s16 arg0) {
    D_global_asm_807FBB64 = D_global_asm_8074482C[arg0].unk0;
    D_global_asm_807FBB68 = D_global_asm_8074482C[arg0].unk4;
}

s32 func_global_asm_8060042C(s16 arg0) {
    return D_global_asm_80744834[arg0].unk0;
}

u8 func_global_asm_80600454(s16 arg0, u8 *arg1) {
    u8 i = 0;
    u8 hadSeenFirstTimeText = FALSE;

    while (D_global_asm_807565E0[i] && arg0 != D_global_asm_807565E0[i]) {
        i++;
    }
    if (D_global_asm_807565E0[i] != 0) {
        *arg1 = D_global_asm_80756630[i];
        if (i < 0xD) {
            // Level first time caption (FTT) seen
            hadSeenFirstTimeText = !isFlagSet(PERMFLAG_CAPTION_FUNKY + i, FLAG_TYPE_PERMANENT);
            setFlag(PERMFLAG_CAPTION_FUNKY + i, TRUE, FLAG_TYPE_PERMANENT);
        } else {
            hadSeenFirstTimeText = TRUE;
        }
    }
    return hadSeenFirstTimeText;
}

// TODO: This is pretty ugly, can it be turned into a for loop while still matching?
s32 func_global_asm_80600530(void) { // getLobbyIndex()
    s32 foundLobby;
    s32 i;

    i = 0;
    foundLobby = FALSE;

    while (!foundLobby && i < 8) {
        if (current_map == D_global_asm_80744734[i]) {
            foundLobby = TRUE;
        } else {
            i++;
        }
    }

    if (!foundLobby) {
        i = 0;
    }
    return i;
}

extern s32 D_global_asm_80767CC4;

extern s16 D_global_asm_8076AF00[];

extern s32 D_global_asm_8076AF10;
extern u8 D_global_asm_8076AF14;

void func_global_asm_80600590(Maps map) {
    s32 i;

    for (i = 0; i < 8; i++) {
        D_global_asm_8076AF00[i] = 2;
    }
    D_global_asm_8076AF10 = D_global_asm_80767CC4;
    switch (map) {
        case MAP_JAPES_MINECART:
        case MAP_FACTORY_CAR_RACE:
        case MAP_GALLEON_SEAL_RACE:
        case MAP_NINTENDO_LOGO:
        case MAP_FUNGI_MINECART:
        case MAP_DK_RAP:
        case MAP_CASTLE_MINECART:
        case MAP_HELM_INTRO_STORY:
        case MAP_DK_ISLES_DK_THEATRE:
        case MAP_ROCK_INTRO_STORY:
        case MAP_BLOOPERS_ENDING:
            D_global_asm_8076AF14 = FALSE;
            return;
        default:
            D_global_asm_8076AF14 = TRUE;
            return;
    }
}

extern u8 D_global_asm_80745290;

// close
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80600674)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_3C10/func_global_asm_80600674.s")
#else
void func_global_asm_80600674(void) {
    s32 max_boost = 1;
    s32 min_boost = 20;
    s32 newBoost;
    s32 pad;
    s32 cap;
    s32 idx;
    s32 updateLagBoost;
    u32 oldBoost;
    s32 i;
    Struct80767A40 *osdata;

    if (D_global_asm_8076AF14) {
        osdata = &D_global_asm_80767A40;
        newBoost = osdata->frame_count - D_global_asm_8076AF10;
        newBoost = MAX(1, newBoost);
        D_global_asm_8076AF00[D_global_asm_80745290++] = newBoost;
        updateLagBoost = FALSE;
        if (D_global_asm_80745290 == 8) {
            D_global_asm_80745290 = 0;
        }
        oldBoost = D_global_asm_80744478;
        if (oldBoost >= 4) {
            cap = 1;
        } else if (oldBoost < newBoost) {
            cap = 2;
        } else {
            cap = 4;
        }
        idx = D_global_asm_80745290;
        for (i = 0; i < cap; i++) {
            idx--;
            if (idx < 0) {
                idx = 7;
            }
            max_boost = MAX(max_boost, D_global_asm_8076AF00[idx]);
            min_boost = MIN(min_boost, D_global_asm_8076AF00[idx]);
        }
        if ((oldBoost < newBoost) && (oldBoost < min_boost)) {
            updateLagBoost = TRUE;
        } else if ((newBoost < oldBoost) && (max_boost < oldBoost)) {
            updateLagBoost = TRUE;
        }
        if (updateLagBoost) {
            D_global_asm_80744478 = newBoost;
        }
        if (object_timer > 10) {
            // frame_count is advanced by the VI thread: read it fresh each pass.
            while (D_global_asm_8076AF10 + D_global_asm_80744478 > *(volatile u32 *)&osdata->frame_count);
        }
        D_global_asm_8076AF10 = osdata->frame_count;
        return;
    }
    osdata = &D_global_asm_80767A40;
    D_global_asm_80744478 = osdata->frame_count - D_global_asm_8076AF10;
    D_global_asm_8076AF10 = osdata->frame_count;
}
#endif
