#include "common.h"

typedef struct global_asm_struct_72 GlobalASMStruct72;

struct global_asm_struct_72 {
    s32 unk0;
    GlobalASMStruct72 *unk4; // Next?
};

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    s16 unkE;
} Struct806F94AC_arg0_unk330;

typedef struct {
    u8 unk0[0x330 - 0x0];
    Struct806F94AC_arg0_unk330 *unk330;
    u8 unk334[0x360 - 0x334];
    f32 unk360;
    f32 unk364;
} Struct806F94AC_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s8 unk4;
    s8 unk5;
    s8 unk6;
    s8 unk7;
    s32 unk8;
} Struct806F9744_arg0_unk14;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    Struct806F9744_arg0_unk14 *unk14;
} Struct806F9744_arg0;

typedef struct {
    u8 unk0[0x340 - 0x0];
    f32 unk340;
    f32 unk344;
    u8 unk348[0x35E - 0x348];
    s16 unk35E;
    f32 unk360;
    f32 unk364;
} Struct806F9AF0_arg0;

extern f32 D_global_asm_807FD7A0[];
extern f32 D_global_asm_807FD7B8[];
extern f32 D_global_asm_807FD7D0[];

extern s32 D_global_asm_80754288;

extern PlayerHUD *D_global_asm_80754280; // HUD

extern GlobalASMStruct71 *D_global_asm_80754284;

extern s16 D_global_asm_80744544;
extern u16 D_global_asm_80750AC4;
extern u16 D_global_asm_80750AC8;

// rodata
// static const char D_global_asm_8075DA60[] = "o";
// static const char D_global_asm_8075DA64[] = "NA";
// static const char D_global_asm_8075DA68[] = "%d";

PlayerHUD* func_global_asm_806F7FD0(u8 playerIndex) {
    return &D_global_asm_80754280[playerIndex];
}

void func_global_asm_806F8004(f32 xRotation, f32 yRotation, f32 *xOut, f32 *yOut, f32 *zOut) {
    float sp88[4][4];
    float sp48[4][4];
    f32 z;
    f32 y;
    f32 x;
    f32 temp_f2_2;
    f32 sp34;

    sp34 = character_change_array[cc_player_index].near;
    guRotateF(sp88, xRotation, 1.0f, 0.0f, 0.0f);
    guMtxXFMF(sp88, 0.0f, 0.0f, -sp34, &x, &y, &z);
    guRotateF(sp48, yRotation, 0.0f, 1.0f, 0.0f);
    guMtxXFMF(sp48, x, y, z, xOut, yOut, zOut);
    temp_f2_2 = -sp34 / *zOut;
    *xOut *= temp_f2_2;
    *yOut *= temp_f2_2;
    *zOut = -sp34;
    *xOut = *xOut * 10.5;
    *yOut = *yOut * 10.5;
    *zOut = *zOut * 10.5;
}

void func_global_asm_806F8170(s32 HUDItemIndex, f32 *xOut, f32 *yOut, f32 *zOut) {
    s32 temp_v0;

    if (HUDItemIndex < 0) {
        func_global_asm_806F8004(16.5f, 0.0f, xOut, yOut, zOut);
        return;
    }
    if (HUDItemIndex == 8) {
        func_global_asm_806F8004(1.5 - (D_global_asm_80754280->hud_item[HUDItemIndex].hud_count * 7), 26.0f, xOut, yOut, zOut);
        return;
    }
    *xOut = D_global_asm_80754280->hud_item[HUDItemIndex].unk_10;
    *yOut = D_global_asm_80754280->hud_item[HUDItemIndex].unk_14;
    *zOut = D_global_asm_80754280->hud_item[HUDItemIndex].unk_18;
}

void func_global_asm_806F8278(u8 playerIndex) {
    s32 new_var;
    PlayerProgress *new_var2;
    s32 levelIndex;
    s32 totalGBs;
    s32 kong;

    totalGBs = 0;
    new_var2 = &D_global_asm_807FC950[playerIndex];
    new_var = 14;
    for (levelIndex = 0; levelIndex < new_var; levelIndex++) {
        for (kong = 0; kong < 5; kong++) {
            totalGBs += new_var2->character_progress[kong].golden_bananas[levelIndex];
        }
    }

    D_global_asm_80754280->hud_item[(playerIndex * 0xF) + 9].hud_count = totalGBs;
}

void func_global_asm_806F833C(s32 arg0) {
    u32 HUDItemIndex;
    s32 playerIndex;
    s16 sp96;
    PlayerProgress *pad88;
    u8 levelIndex;
    u8 var_s7;
    HUDDisplay *playerHUD;
    CharacterProgress *sp84;

    sp96 = D_global_asm_80744544;
    levelIndex = getLevelIndex(current_map, 1);
    if (cc_number_of_players > 1) {
        sp96 = 0;
    }
    if (arg0 != 0) {
        D_global_asm_80754280 = malloc(cc_number_of_players * sizeof(PlayerHUD));
        func_global_asm_80611690(D_global_asm_80754280);
        D_global_asm_80754284 = NULL;
    }
    for (playerIndex = 0; playerIndex < cc_number_of_players; playerIndex++) {
        pad88 = &D_global_asm_807FC950[playerIndex];
        sp84 = &pad88->character_progress[func_global_asm_806C8DE0(playerIndex)];
        playerHUD = func_global_asm_806F7FD0(playerIndex);
        for (HUDItemIndex = 0; HUDItemIndex < 0xF; HUDItemIndex++) {
            var_s7 = 0;
            if (arg0 != 0) {
                playerHUD[HUDItemIndex].hud_state = 0;
                playerHUD[HUDItemIndex].counter_timer = 0;
                playerHUD[HUDItemIndex].unk_24 = 0;
                playerHUD[HUDItemIndex].freeze_timer = 0;
                playerHUD[HUDItemIndex].counter_pointer = NULL;
                playerHUD[HUDItemIndex].unk_2c = 0;
            }
            if (gameIsInDKTVMode()) {
                playerHUD[HUDItemIndex].unk_2c = 1;
            }
            switch (HUDItemIndex) {
                case 0:
                    playerHUD[HUDItemIndex].actual_count_pointer = &sp84->coloured_bananas[levelIndex];
                    playerHUD[HUDItemIndex].screen_x = 30;playerHUD[HUDItemIndex].screen_y = 38;
                    func_global_asm_806F8004(15.5f, 26.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
                case 13:
                    playerHUD[HUDItemIndex].actual_count_pointer = NULL;
                    playerHUD[HUDItemIndex].screen_x = 290;playerHUD[HUDItemIndex].screen_y = 38;
                    func_global_asm_806F8004(-5.5f, -26.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
                case 8:
                    playerHUD[HUDItemIndex].actual_count_pointer = &sp84->golden_bananas[levelIndex];
                    playerHUD[HUDItemIndex].screen_x = 30;playerHUD[HUDItemIndex].screen_y = 72;
                    func_global_asm_806F8004(1.5f, 26.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
                case 12:
                    playerHUD[HUDItemIndex].actual_count_pointer = NULL;
                    playerHUD[HUDItemIndex].screen_x = 194;playerHUD[HUDItemIndex].screen_y = 208;
                    func_global_asm_806F8004(-26.5f, 26.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
                case 10:
                    playerHUD[HUDItemIndex].actual_count_pointer = NULL;
                    playerHUD[HUDItemIndex].screen_x = 82;playerHUD[HUDItemIndex].screen_y = 208;
                    func_global_asm_806F8004(-26.5f, 26.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
                case 9:
                    playerHUD[HUDItemIndex].actual_count_pointer = NULL;
                    playerHUD[HUDItemIndex].screen_x = 122;playerHUD[HUDItemIndex].screen_y = 208;
                    break;
                case 5:
                    if (sp96 & 0x20) {
                        pad88->crystals = func_global_asm_806F8EDC(5, playerIndex);
                        var_s7 = 1;
                    }
                    playerHUD[HUDItemIndex].actual_count_pointer = &pad88->crystals;
                    playerHUD[HUDItemIndex].screen_x = 290;playerHUD[HUDItemIndex].screen_y = 140;
                    func_global_asm_806F8004(-5.5f, -19.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
                case 2:
                    playerHUD[HUDItemIndex].actual_count_pointer = &pad88->standardAmmo;
                    playerHUD[HUDItemIndex].screen_x = 290;playerHUD[HUDItemIndex].screen_y = 72;
                    func_global_asm_806F8004(8.5f, -19.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
                case 3:
                    if (sp96 & 4) {
                        pad88->homingAmmo = func_global_asm_806F8EDC(3, playerIndex);
                        var_s7 = 1;
                    }
                    playerHUD[HUDItemIndex].actual_count_pointer = &pad88->homingAmmo;
                    playerHUD[HUDItemIndex].screen_x = 290;playerHUD[HUDItemIndex].screen_y = 72;
                    func_global_asm_806F8004(8.5f, -19.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
                case 4:
                    if (sp96 & 8) {
                        pad88->oranges = func_global_asm_806F8EDC(4, playerIndex);
                        var_s7 = 1;
                    }
                    playerHUD[HUDItemIndex].actual_count_pointer = &pad88->oranges;
                    playerHUD[HUDItemIndex].screen_x = 290;playerHUD[HUDItemIndex].screen_y = 106;
                    func_global_asm_806F8004(1.5f, -19.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
                case 6:
                    if (sp96 & 0x10) {
                        pad88->film = func_global_asm_806F8EDC(6, playerIndex);
                        var_s7 = 1;
                    }
                    playerHUD[HUDItemIndex].actual_count_pointer = &pad88->film;
                    playerHUD[HUDItemIndex].screen_x = 290;playerHUD[HUDItemIndex].screen_y = 208;
                    func_global_asm_806F8004(-19.5f, -19.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
                case 11:
                    playerHUD[HUDItemIndex].actual_count_pointer = &D_global_asm_80750AC4;
                    playerHUD[HUDItemIndex].screen_x = 290;playerHUD[HUDItemIndex].screen_y = 38;
                    func_global_asm_806F8004(16.5f, -19.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
                case 1:
                    if (sp96 & 2) {
                        sp84->coins = func_global_asm_806F8EDC(1, playerIndex);
                        var_s7 = 1;
                    }
                    playerHUD[HUDItemIndex].actual_count_pointer = &sp84->coins;
                    playerHUD[HUDItemIndex].screen_x = 290;playerHUD[HUDItemIndex].screen_y = 38;
                    func_global_asm_806F8004(16.5f, -19.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
                case 7:
                    if (sp96 & 0x40) {
                        sp84->instrument_ammo = func_global_asm_806F8EDC(7, playerIndex);
                        var_s7 = 1;
                    }
                    playerHUD[HUDItemIndex].actual_count_pointer = &sp84->instrument_ammo;
                    playerHUD[HUDItemIndex].screen_x = 290;playerHUD[HUDItemIndex].screen_y = 174;
                    func_global_asm_806F8004(-12.5f, -19.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
                case 14:
                    playerHUD[HUDItemIndex].actual_count_pointer = &D_global_asm_80750AC8;
                    playerHUD[HUDItemIndex].screen_x = 30;playerHUD[HUDItemIndex].screen_y = 38;
                    func_global_asm_806F8004(15.5f, 26.0f, &playerHUD[HUDItemIndex].unk_10, &playerHUD[HUDItemIndex].unk_14, &playerHUD[HUDItemIndex].unk_18);
                    break;
            }
            playerHUD[HUDItemIndex].unk_2d = var_s7;
            if (var_s7 & 0xFF) {
                playerHUD[HUDItemIndex].unk_2c = 1;
            }
            if (playerHUD[HUDItemIndex].actual_count_pointer != NULL) {
                playerHUD[HUDItemIndex].hud_count = *playerHUD[HUDItemIndex].actual_count_pointer;
            }
        }
        func_global_asm_806F8278(playerIndex);
    }
    if (current_map == MAP_HELM || current_map == MAP_CAVES_BEETLE_RACE) {
        func_global_asm_806FB370(5, 0, 1);
    }
}

void func_global_asm_806F8A8C(u8 arg0, u8 playerIndex, s32 arg2) {
    PlayerHUD* temp = func_global_asm_806F7FD0(playerIndex);
    temp->hud_item[arg0].hud_count = arg2;
}

u16 func_global_asm_806F8AD4(u8 arg0, u8 playerIndex) {
    u16 phi_a2;
    u16 *temp;
    s32 kong;
    HUDDisplay *HUDItem;
    s32 levelIndex;

    phi_a2 = 0;
    HUDItem = &func_global_asm_806F7FD0(playerIndex)->hud_item[arg0];
    switch (HUDItem->unk_2c) {
        case 0:
            // Astonishing...
            temp = HUDItem->actual_count_pointer;
            if (temp) {
                phi_a2 = *((u16*)HUDItem->actual_count_pointer);
            } else {
                kong = func_global_asm_806C8DE0(playerIndex);
                levelIndex = getLevelIndex(current_map, TRUE);
                phi_a2 = 0;
                switch (arg0) {
                    case 0xC:
                        phi_a2 = func_global_asm_80731A04(0x1D5, levelIndex, levelIndex, kong);
                        break;
                    case 0xA:
                        phi_a2 = func_global_asm_80731A04(0x225, levelIndex, levelIndex, kong);
                        break;
                }
            }
            break;
        case 1:
            phi_a2 = 20;
            break;
        case 2:
            break;
    }
    return phi_a2;
}

void func_global_asm_806F8BC4(s32 HUDItemIndex, u8 arg1, s32 arg2) {
    if ((cc_number_of_players < 2) && (!gameIsInDKTVMode())) {
        // TODO: Can this syntax be simplified
        if ((HUDItemIndex != 8) || (func_global_asm_806F8BC4(9, arg1, arg2 + 0xA), (current_map != MAP_SNIDES_HQ))) {
            D_global_asm_80754280->hud_item[HUDItemIndex].unk_24 = arg1;
            if (D_global_asm_80754280->hud_item[HUDItemIndex].hud_state == 0) {
                D_global_asm_80754280->hud_item[HUDItemIndex].counter_timer = arg2;
            } else {
                D_global_asm_80754280->hud_item[HUDItemIndex].counter_timer = 0;
            }
            D_global_asm_80754280->hud_item[HUDItemIndex].hud_state = 1;
            if (D_global_asm_80754280->hud_item[HUDItemIndex].freeze_timer == 0) {
                D_global_asm_80754280->hud_item[HUDItemIndex].freeze_timer = arg1 != 0;
            }
        }
    }
}

void func_global_asm_806F8CB0(s32 HUDItemIndex) {
    s32 phi_v1;
    GlobalASMStruct71 *phi_v0;

    // GB Count (Character)?
    if (HUDItemIndex == 8) {
        phi_v0 = D_global_asm_80754280->hud_item[HUDItemIndex].counter_pointer;
        phi_v1 = 0;
        while (phi_v0) {
            phi_v0->unkC = phi_v1;
            phi_v1 += 2;
            phi_v0 = phi_v0->unk18;
        }
    }
}

void func_global_asm_806F8CFC(s32 HUDItemIndex, s32 arg1) {
    D_global_asm_80754280->hud_item[HUDItemIndex].counter_timer = 0;
    D_global_asm_80754280->hud_item[HUDItemIndex].freeze_timer = 0;
    if (HUDItemIndex == 8) {
        func_global_asm_806F8D58(9, 0);
    }
}

void func_global_asm_806F8D58(s32 HUDItemIndex, s32 arg1) {
    GlobalASMStruct71 *phi_v0 = D_global_asm_80754284;

    D_global_asm_80754280->hud_item[HUDItemIndex].unk_1c = 0;
    while (phi_v0) {
        phi_v0->unk0 &= ~(1 << HUDItemIndex);
        phi_v0 = phi_v0->unk4;
    }
    func_global_asm_806F8CFC(HUDItemIndex, arg1);
}

void func_global_asm_806F8DC4(u8 *arg0, s32 arg1, s32 arg2) {
    s32 levelIndex;
    s32 kongIndex;

    levelIndex = getLevelIndex(current_map, TRUE);
    kongIndex = func_global_asm_806C8DE0(0);
    *arg0 = 0x7F;
    switch (arg2) {
        case 0xC:
            if (func_global_asm_80731A04(0x1D5, levelIndex, levelIndex, kongIndex)) {
                *arg0 = 0xFF;
            }
            break;
        case 0xA:
            if (func_global_asm_80731A04(0x225, levelIndex, levelIndex, kongIndex)) {
                *arg0 = 0xFF;
            }
            break;
        case 8:
            if (arg1 < D_global_asm_807FC950[0].character_progress[kongIndex].golden_bananas[levelIndex]) {
                *arg0 = 0xFF;
            }
            break;
    }
}

s32 func_global_asm_806F8EB4(void) {
    // Count how many fairies have been photographed
    return countSetFlags(PERMFLAG_ITEM_FAIRY_JAPES_POOL, 20, FLAG_TYPE_PERMANENT);
}

// getMaxItemCapacity ?
u16 func_global_asm_806F8EDC(s32 HUDItemIndex, s32 playerIndex) {
    s32 kong;
    u16 var_a0;
    s32 var_v1;
    s32 temp_a0;
    s32 var_v0;

    kong = func_global_asm_806C8DE0(playerIndex);
    var_a0 = 100;
    switch (HUDItemIndex) {
        case 1:
            var_a0 = 999;
            break;
        case 2:
            var_a0 = ((1 << D_global_asm_807FC950[playerIndex].character_progress[kong].ammo_belt) * 50);
            break;
        case 3:
            if (cc_number_of_players >= 2) {
                var_a0 = 10;
            } else {
                var_a0 = ((1 << D_global_asm_807FC950[playerIndex].character_progress[kong].ammo_belt) * 50);
            }
            break;
        case 4:
            var_a0 = ((D_global_asm_807FC950[playerIndex].character_progress[kong].ammo_belt * 5) + 20);
            break;
        case 5:
            if (cc_number_of_players >= 2) {
                var_a0 = 3000;
            } else if (func_global_asm_806F6EDC() != 0) {
                var_a0 = ((func_global_asm_806F8EB4() * 150) + 3000);
            } else {
                var_a0 = 0;
            }
            break;
        case 7:
            if (cc_number_of_players >= 2) {
                var_a0 = 20;
            } else {
                temp_a0 = D_global_asm_807FC950[playerIndex].character_progress[kong].instrument;
                var_v1 = 1;
                if (temp_a0 & 1) {
                    var_v0 = temp_a0;
                    while (var_v0) {
                        var_v1++;
                        var_v0 >>= 1;
                    }
                    var_a0 = (var_v1 * 5);
                } else {
                    var_a0 = 0;
                }
            }
            break;
        case 6:
            if (isFlagSet(PERMFLAG_ITEM_MOVE_SHOCKWAVE_CAMERA, FLAG_TYPE_PERMANENT)) {
                var_a0 = (func_global_asm_806F8EB4() + 10);
            } else {
                var_a0 = 0;
            }
            break;
        case 9:
            var_a0 = 200;
            break;
    }
    return var_a0;
}

void changeCollectableCount(s32 HUDItemIndex, u8 playerIndex, s16 amount) {
    HUDDisplay *HUDItem;
    CharacterProgress *sp48;
    s32 maxItemCapacity;
    s32 levelIndex;
    s32 flagIndex;
    s32 amountBefore; // 38
    s32 pad;
    s32 pad2;

    sp48 = &D_global_asm_807FC950[playerIndex].character_progress[func_global_asm_806C8DE0(playerIndex)];
    HUDItem = func_global_asm_806F7FD0(playerIndex);
    if (((HUDItem[HUDItemIndex].unk_2d == 0) || (amount >= 0)) && (HUDItem[HUDItemIndex].unk_2c == 0)) {
        if ((HUDItemIndex != 0xA) && (HUDItemIndex != 0xC)) {
            if (((*HUDItem[HUDItemIndex].actual_count_pointer) + amount) < 0) {
                *HUDItem[HUDItemIndex].actual_count_pointer = 0;
            } else {
                *HUDItem[HUDItemIndex].actual_count_pointer += amount;
                maxItemCapacity = func_global_asm_806F8EDC(HUDItemIndex, playerIndex);
                if (maxItemCapacity < (*HUDItem[HUDItemIndex].actual_count_pointer)) {
                    *HUDItem[HUDItemIndex].actual_count_pointer = maxItemCapacity;
                }
                if ((HUDItemIndex == 8) && (func_global_asm_805FEF10(&flagIndex) != 0)) {
                    setFlag(flagIndex, TRUE, FLAG_TYPE_PERMANENT);
                }
                if ((amount > 0) && (HUDItemIndex == 0)) {
                    levelIndex = getLevelIndex(current_map, 1);
                    amountBefore = sp48->coloured_bananas[levelIndex] + sp48->coloured_bananas_fed_to_tns[levelIndex];
                    if ((amountBefore >= 75) && ((amountBefore - amount) < 75)) {
                        // Award banana medal
                        setFlag(func_global_asm_807319D8(PERMFLAG_ITEM_MEDAL_JAPES_DK, levelIndex, current_character_index[playerIndex]), TRUE, FLAG_TYPE_PERMANENT);
                        func_global_asm_80687C48();
                    }
                    if ((amountBefore == 100) && ((amountBefore - amount) < 100)) {
                        // Play 100 bananas collected jingle
                        playSong(0xAC, 1.0f);
                    }
                }
            }

            // fake match
            if (0) {
            }
        }
        if (HUDItemIndex == 8) {
            func_global_asm_806F8278(playerIndex);
        }
    }
}

void func_global_asm_806F93EC(u16 *arg0, Maps map) {
    *arg0 |= 1 << getLevelIndex(map, TRUE);
}

void func_global_asm_806F942C(u16 *arg0, Maps map) {
    *arg0 &= ~(1 << getLevelIndex(map, TRUE));
}

u8 func_global_asm_806F9470(u16 arg0, Maps map) {
    return (1 << getLevelIndex(map, 1)) & arg0;
}

void func_global_asm_806F94AC(Struct806F94AC_arg0 *arg0, s32 arg1) {
    f32 temp_f12;
    f32 var_f2;
    f32 temp;
    Struct806F94AC_arg0_unk330 *temp_v0;

    temp = (arg0->unk330->unk9 * arg0->unk330->unkE);
    var_f2 = 32.0f / temp;
    if (arg1 == 9) {
        var_f2 = 32.0f / temp * 1.2;
    }
    arg0->unk360 *= var_f2;
    arg0->unk364 *= var_f2;
}

void func_global_asm_806F9518(s32 HUDItemIndex) {
    GlobalASMStruct71 **pp;
    GlobalASMStruct71 **next;
    GlobalASMStruct71 *sub;

    pp = &(*(HUDItemIndex + D_global_asm_80754280->hud_item)).counter_pointer;
    D_global_asm_80754280->hud_item[HUDItemIndex].hud_state = 0;
    while (*pp != NULL) {
        next = &(*pp)->unk18;
        if ((*pp)->unk0 == 1) {
            sub = (*pp)->unk14;
            func_global_asm_80715908((Struct80717D84 *)sub->unk8);
        }
        free((*pp)->unk14);
        free(*pp);
        *pp = NULL;
        pp = next;
    }
}

void func_global_asm_806F95C8(void) {
    s32 HUDItemIndex;
    for (HUDItemIndex = 0; HUDItemIndex < 15; HUDItemIndex++) {
        func_global_asm_806F9518(HUDItemIndex);
    }
}

void func_global_asm_806F9608(Struct806F9744_arg0 **arg0) {
    *arg0 = malloc(0x1C);
    func_global_asm_80611690(*arg0);
    (*arg0)->unk0 = 1;
    (*arg0)->unk14 = malloc(0xC);
    func_global_asm_80611690((*arg0)->unk14);
}

void func_global_asm_806F966C(Struct806F9744_arg0 **arg0) {
    *arg0 = malloc(0x1C);
    func_global_asm_80611690(*arg0);
    (*arg0)->unk0 = 0;
    (*arg0)->unk14 = malloc(0x88);
    func_global_asm_80611690((*arg0)->unk14);
}

void func_global_asm_806F96CC(GS71_F32 *arg0, u32 arg1) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = 0;
    var_v1 = 0;
    arg0->unkC = 0;
    switch (arg1) {
        case 0:
        case 13:
        case 14:
            var_v0 = -1;
            break;
        case 9:
        case 10:
        case 12:
            var_v1 = 1;
            break;
        default:
            var_v0 = 1;
            break;
    }
    arg0->unk4 = var_v0 * 0x30;
    arg0->unk8 = var_v1 * 0x30;
}

void func_global_asm_806F9744(Struct806F9744_arg0 *arg0, s32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    s32 temp[2]; // TODO: Hmm
    s32 sp2C;
    Struct806F9744_arg0_unk14 *temp_s0;

    temp_s0 = arg0->unk14;
    sp2C = 2;
    func_global_asm_8071495C();
    func_global_asm_807149FC(-1);
    if (arg1 == 0xE) {
        sp2C = 1;
    }
    func_global_asm_80714998(sp2C);
    func_global_asm_80714944(arg4);
    func_global_asm_80714950((s32)arg0);
    func_global_asm_8071498C(func_global_asm_8071BE04);
    func_global_asm_80714A28(0x21);
    if (arg1 == 3) {
        changeActorColor(0xFF, 0, 0, 0xFF);
    }
    temp_s0->unk8 = drawSpriteAtPosition(func_global_asm_806FACE8(arg1), 1.0f, arg2, arg3, -10.0f);
    temp_s0->unk2 = 0;
    if (arg1 == 7) {
        temp_s0->unk4 = 1;
    } else {
        temp_s0->unk4 = 0;
    }
    // TODO: unk8 is Struct80717D84*?
    func_global_asm_806F94AC(temp_s0->unk8, arg1);
}

#if 1 // NMDRAFT func_global_asm_806F9848
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/hud/func_global_asm_806F9848.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_806F9848(u32 arg0) {
    GlobalASMStruct71 *sp44;
    s32 sp3C;
    s32 sp30;
    GlobalASMStruct71 **temp_s0_147;
    GlobalASMStruct71 **var_s0_25;
    GlobalASMStruct71 *temp_a0_117;
    GlobalASMStruct71 *temp_a0_39;
    GlobalASMStruct71 *temp_v0_164;
    s32 var_a1_26;
    s32 var_s1_27;
    void *temp_v0_127;
    void *temp_v0_49;

    var_s0_25 = &D_global_asm_80754280->hud_item[arg0].counter_pointer;
    var_a1_26 = 1;
    var_s1_27 = -1;
    if (((f64) D_global_asm_80744490 * 0.5) < (f64) D_global_asm_80754280->hud_item[arg0].screen_x) {
        var_a1_26 = -1;
    }
    sp30 = arg0 * 0x30;
    sp3C = var_a1_26;
    func_global_asm_806F9608((Struct806F9744_arg0 **) var_s0_25);
    temp_a0_39 = *var_s0_25;
    sp44 = temp_a0_39->unk14;
    func_global_asm_806F96CC((GS71_F32 *) temp_a0_39, arg0);
    temp_v0_49 = D_global_asm_80754280 + sp30;
    func_global_asm_806F9744((Struct806F9744_arg0 *) *var_s0_25, (s32) arg0, (f32) M2C_FIELD(temp_v0_49, s32 *, 8), (f32) M2C_FIELD(temp_v0_49, s32 *, 0xC), 0);
    *sp44 = 0xFF;
    (*var_s0_25)->unk10 = 0;
    if (current_map != MAP_FUNKYS_STORE) {
        if (current_map != MAP_CRANKYS_LAB) {
            if (current_map != MAP_CANDYS_MUSIC_SHOP) {
                if ((current_map == MAP_TROFF_N_SCOFF) && (arg0 == 0xD)) {
                    var_s1_27 = 0x10;
                }
            } else {
                goto block_13;
            }
        } else {
            goto block_10;
        }
    } else {
        if (arg0 == 0xE) {
            var_s1_27 = 0x11;
        }
block_10:
        if ((var_s1_27 == -1) && (arg0 == 0xE)) {
            var_s1_27 = 0x13;
        }
block_13:
        if ((var_s1_27 == -1) && (arg0 == 0xE)) {
            var_s1_27 = 0x12;
        } else if (arg0 == 1) {
            var_s1_27 = *current_character_index + 0x14;
        }
    }
    if (var_s1_27 >= 0) {
        var_s0_25 = &(*var_s0_25)->unk18;
        func_global_asm_806F9608((Struct806F9744_arg0 **) var_s0_25);
        temp_a0_117 = *var_s0_25;
        sp44 = temp_a0_117->unk14;
        func_global_asm_806F96CC((GS71_F32 *) temp_a0_117, arg0);
        temp_v0_127 = D_global_asm_80754280 + sp30;
        func_global_asm_806F9744((Struct806F9744_arg0 *) *var_s0_25, var_s1_27, (f32) M2C_FIELD(temp_v0_127, s32 *, 8), (f32) (M2C_FIELD(temp_v0_127, s32 *, 0xC) + 0x20), 0);
        *sp44 = 0xFF;
        (*var_s0_25)->unk10 = 0;
    }
    temp_s0_147 = &(*var_s0_25)->unk18;
    func_global_asm_806F966C((Struct806F9744_arg0 **) temp_s0_147);
    func_global_asm_806F96CC((GS71_F32 *) *temp_s0_147, arg0);
    (*temp_s0_147)->unk10 = 0;
    temp_v0_164 = (*temp_s0_147)->unk14;
    temp_v0_164->unk0 = M2C_FIELD((D_global_asm_80754280 + sp30), s32 *, 8) + (sp3C * 0x14);
    temp_v0_164->unk4 = M2C_FIELD((D_global_asm_80754280 + sp30), s32 *, 0xC) - 0xA;
}
#endif

void func_global_asm_806F9AF0(Struct806F9AF0_arg0 *arg0, s8 *arg1) {
    s32 temp = arg0->unk35E;
    if (D_global_asm_807FD7A0[temp] == -200.0f) {
        *arg1 = 1;
        return;
    }
    arg0->unk340 = D_global_asm_807FD7A0[temp];
    arg0->unk344 = D_global_asm_807FD7B8[temp];
    arg0->unk360 = D_global_asm_807FD7D0[temp];
    arg0->unk364 = D_global_asm_807FD7D0[temp];
    D_global_asm_807FD7A0[temp] = -200.0f;
}

extern void *D_global_asm_80750518;

void func_global_asm_806F9B64(s32 arg0) {
    GlobalASMStruct71 **counter;
    GlobalASMStruct71 *previousCounter;
    s32 i;
    void **var_s2;

    // Below is equivalent to &D_global_asm_80754280->hud_item[arg0].counter_pointer
    // but need to change the syntax to fix regalloc.
    counter = &(*(arg0 + D_global_asm_80754280->hud_item)).counter_pointer;
    func_global_asm_806F966C(counter);
    func_global_asm_806F96CC(*counter, 0);
    (*counter)->unk10 = 0;
    previousCounter = (*counter)->unk14;
    previousCounter->unk0 = D_global_asm_80754280->hud_item[arg0].screen_x + 20;
    previousCounter->unk4 = D_global_asm_80754280->hud_item[arg0].screen_y - 20;
    var_s2 = &D_global_asm_80750518;
    for (i = 0; i < 5; i++) {
        func_global_asm_8071495C();
        func_global_asm_807149FC(-1);
        func_global_asm_8071498C(func_global_asm_806F9AF0);
        func_global_asm_80714950(i);
        D_global_asm_807FD7A0[i] = -100.0f;
        drawSpriteAtPosition(var_s2[i], 1.0f, -200.0f, 0.0f, -10.0f);
    }
}

void func_global_asm_806F9CD0(s32 arg0) {
    GlobalASMStruct71 **temp_s0;
    GlobalASMStruct71 *sp30;

    // Below is equivalent to &D_global_asm_80754280->hud_item[arg0].counter_pointer
    // but need to change the syntax to fix regalloc.
    temp_s0 = &(*(arg0 + D_global_asm_80754280->hud_item)).counter_pointer;
    func_global_asm_806F9608(temp_s0);
    sp30 = (*temp_s0)->unk14;
    func_global_asm_806F96CC(*temp_s0, arg0);
    func_global_asm_806F9744(*temp_s0, arg0, D_global_asm_80754280->hud_item[arg0].screen_x, D_global_asm_80754280->hud_item[arg0].screen_y, 0);
    func_global_asm_806F8DC4(sp30, 0, arg0);
    (*temp_s0)->unk10 = 0;
}

// Displaylist stuff

typedef struct {
    s32 unk0; // screen x
    s32 unk4; // screen y
    Mtx unk8[2];
} Struct806F9D8C_arg14;

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    void *unk14;
} Struct806FA504_arg1;

extern u8 D_global_asm_807FD7E4;
extern s16 D_global_asm_80744490;

Gfx *func_global_asm_806F9D8C(s32 arg0, Struct806FA504_arg1 *arg1, Gfx *dl) {
    Struct806F9D8C_arg14 *sp74;
    Struct80750948 *temp_v0_3;
    char sp6C[4];
    u8 sp6B;
    f32 temp_f0;
    s32 var_a2;
    s32 sp5C;

    sp74 = arg1->unk14;
    temp_f0 = func_global_asm_80612794(arg1->unk10);
    sp6B = temp_f0 * 255.0;
    sp5C = 0;
    gSPMatrix(dl++, &D_2000080, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    guTranslate(&sp74->unk8[D_global_asm_807444FC], arg1->unk4 * (1.0f - temp_f0), arg1->unk8 * (1.0f - temp_f0), 0.0f);

    switch (D_global_asm_80754280->hud_item[arg0].unk_2c) { /* irregular */
        case 1:
            _sprintf(sp6C, "o");
            break;
        case 2:
            _sprintf(sp6C, "NA");
            break;
        default:
            if (arg0 == 5) {
                var_a2 = func_global_asm_80612E40(D_global_asm_80754280->hud_item[arg0].hud_count * 0.006666667f);
            } else {
                var_a2 = D_global_asm_80754280->hud_item[arg0].hud_count;
            }
            _sprintf(sp6C, "%d", var_a2);
            break;
    }
    gSPMatrix(dl++, &sp74->unk8[D_global_asm_807444FC], G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 0, 0, 0, 0, 0, sp6B);
    D_global_asm_807FD7E4 = sp6B;
    gSPDisplayList(dl++, &D_1000118);
    gDPSetCombine(dl++, 0xFF97FF, 0xFF2CFE7F); // some combiner stuff to decode still
    temp_v0_3 = func_global_asm_806C7C94(0U);
    gDPSetScissor(dl++, G_SC_NON_INTERLACE, temp_v0_3->unk4, temp_v0_3->unk6, temp_v0_3->unk8, temp_v0_3->unkA);

    if ((D_global_asm_80744490 * 0.5) < D_global_asm_80754280->hud_item[arg0].screen_x) {
        sp5C = getCenterOfString(0x81, sp6C);
    }
    dl = printStyledText(dl, 0x81, (s16) ((sp74->unk0 - sp5C) * 4), (s16) (sp74->unk4 * 4), (u8 *) sp6C, 0U);
    gSPPopMatrix(dl++, G_MTX_MODELVIEW);
    gDPPipeSync(dl++);
    return dl;
}

extern s16 D_global_asm_807505AE[];
extern u16 D_global_asm_807FC992[][47];
extern u8 D_global_asm_807FD7E4;

Gfx *func_global_asm_806FA1A4(s32 arg0, GS71_F32 *arg1, Gfx *dl) {
    f32 scale;
    s32 hudCount;
    s32 savedUnk4;
    f32 startX;
    f32 initialRowSpacing;
    s32 kongIndex;
    GlobalASMStruct71 *counter;
    s32 levelIndex;
    s32 i;
    s8 shouldDraw;

    counter = arg1->unk14;
    levelIndex = getLevelIndex(current_map, 1U);
    kongIndex = func_global_asm_806C8DE0(0);
    hudCount = D_global_asm_80754280->hud_item[arg0].hud_count;
    savedUnk4 = counter->unk4;
    startX = counter->unk0 * 4.0;
    initialRowSpacing = counter->unk4 * 4.0;

    startX -= 4.0 * (6.0 - ((1.0 - func_global_asm_80612794(arg1->unk10)) * arg1->unk4));
    initialRowSpacing += 92.0;

    for (i = 0; i < 5; i++) {
        shouldDraw = 1;
        if (i > 0) {
            shouldDraw = isFlagSet(D_global_asm_807505AE[i], FLAG_TYPE_PERMANENT);
        }
        if (shouldDraw != 0) {
            if (i == kongIndex) {
                scale = 2.0f;
                D_global_asm_80754280->hud_item[arg0].hud_count = (u16) hudCount;
            } else {
                scale = 1.5f;
                D_global_asm_80754280->hud_item[arg0].hud_count = D_global_asm_807FC992[i][levelIndex];
            }
            dl = func_global_asm_806F9D8C(arg0, arg1, dl);
            if (i != kongIndex) {
                gDPSetPrimColor(dl++, 0, 0, 0, 0, 0, D_global_asm_807FD7E4 >> 1);
            }
            D_global_asm_807FD7A0[i] = startX - (10.0 * scale);
            D_global_asm_807FD7B8[i] = initialRowSpacing - (30.0 * scale);
            D_global_asm_807FD7D0[i] = scale * 1.15;
            initialRowSpacing += 136.0;
            counter->unk4 += 0x22;
        }
    }

    D_global_asm_80754280->hud_item[arg0].hud_count = (u16) hudCount;
    counter->unk4 = savedUnk4;
    gSPMatrix(dl++, &D_2000180, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    return dl;
}

// TODO: Which struct is arg1?
Gfx *func_global_asm_806FA504(s32 arg0, Struct806FA504_arg1 *arg1, s32 arg2, Gfx *dl) {
    if (arg1->unk0 == 0) {
        if (arg0 != 8) {
            dl = func_global_asm_806F9D8C(arg0, arg1, dl);
        } else {
            dl = func_global_asm_806FA1A4(arg0, arg1, dl);
        }
    } else if ((arg0 == 8) || (arg0 == 0xA) || (arg0 == 0xC)) {
        func_global_asm_806F8DC4(arg1->unk14, arg2, arg0);
    }
    return dl;
}

Gfx *func_global_asm_806FA5A4(s32 HUDItemIndex, Gfx *dl) {
    GlobalASMStruct71 *counter;
    s32 var_s2;
    s32 var_s1;
    s32 var_s3;

    counter = D_global_asm_80754280->hud_item[HUDItemIndex].counter_pointer;
    var_s2 = 0;
    var_s3 = 0;
    var_s1 = 0;
    if (D_global_asm_80754280->hud_item[HUDItemIndex].counter_timer != 0) {
        D_global_asm_80754280->hud_item[HUDItemIndex].counter_timer--;
        return dl;
    }
    if (counter == NULL) {
        switch (HUDItemIndex) {
            case 8:
                func_global_asm_806F9B64(HUDItemIndex);
                // fake match
                if (1) {
                }
                return dl;
            case 10:
            case 12:
                func_global_asm_806F9CD0(HUDItemIndex);
                return dl;
            default:
                func_global_asm_806F9848(HUDItemIndex);
                return dl;
        }
    }
    while (counter) {
        var_s3++;
        if (counter->unkC != 0) {
            counter->unkC--;
        } else {
            if (counter->unk10 < 0x400) {
                counter->unk10 = counter->unk10 + 102.4f;
            } else {
                var_s2++;
            }
            if (counter->unk10 > 0x400) {
                counter->unk10 = 0x400;
            }
            dl = func_global_asm_806FA504(HUDItemIndex, counter, var_s1, dl);
        }
        if (counter->unk0 == 1) {
            var_s1++;
        }
        counter = counter->unk18;
    }

    if (var_s2 == var_s3) {
        if (((HUDItemIndex * 0x30) == 0x180) || ((HUDItemIndex * 0x30) == 0x1B0)) {
            D_global_asm_80754280->hud_item[HUDItemIndex].counter_timer = 0x5A;
        } else {
            D_global_asm_80754280->hud_item[HUDItemIndex].counter_timer = 0x1E;
        }
        D_global_asm_80754280->hud_item[HUDItemIndex].hud_state = 2;
    }
    return dl;
}

// TODO: This matches but is ugly, can we minify it somehow
// Ternary doesn't work
s32 func_global_asm_806FA7A4(s32 arg0) {
    s32 phi_v1;

    phi_v1 = 1;
    if (arg0 == 5) {
        phi_v1 = 150;
    }
    return phi_v1;
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_806FA7BC)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/hud/func_global_asm_806FA7BC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
Gfx *func_global_asm_806FA7BC(s32 HUDItemIndex, Gfx *dl) {
    u8 sp4F;
    s32 sp30;
    Gfx *var_s3_17;
    GlobalASMStruct71 *var_s0_19;
    HUDDisplay *var_v0_15;
    s32 temp_v0_63;
    s32 temp_v1_65;
    s32 var_a0_69;
    s32 var_a0_75;
    s32 var_a3_67;
    s32 var_s1_21;
    s32 var_v0_77;
    u16 *temp_v1_16;
    u16 *temp_v1_57;
    u16 var_a1_61;
    u16 var_a2_58;
    u8 temp_v1_108;
    void *temp_v0_93;

    sp30 = HUDItemIndex * 0x30;
    var_v0_15 = &D_global_asm_80754280->hud_item[HUDItemIndex];
    temp_v1_16 = var_v0_15->actual_count_pointer;
    var_s3_17 = dl;
    var_s0_19 = var_v0_15->counter_pointer;
    var_s1_21 = 0;
    if (temp_v1_16 != NULL) {
        sp4F = *temp_v1_16 == var_v0_15->hud_count;
    } else {
        sp4F = 1;
    }
    if (var_s0_19 != NULL) {
        do {
            var_s3_17 = func_global_asm_806FA504(HUDItemIndex, (Struct806FA504_arg1 *) var_s0_19, var_s1_21, var_s3_17);
            if (var_s0_19->unk0 == 1) {
                var_s1_21 += 1;
            }
            var_s0_19 = var_s0_19->unk18;
        } while (var_s0_19 != NULL);
        var_v0_15 = D_global_asm_80754280 + sp30;
    }
    if (sp4F == 0) {
        temp_v1_57 = var_v0_15->actual_count_pointer;
        var_a2_58 = var_v0_15->hud_count;
        var_a1_61 = *temp_v1_57;
        if (temp_v1_57 != NULL) {
            temp_v0_63 = func_global_asm_806FA7A4(HUDItemIndex);
            temp_v1_65 = var_a1_61 - var_a2_58;
            var_a3_67 = temp_v0_63;
            if (temp_v1_65 > 0) {
                var_a0_69 = temp_v1_65;
            } else {
                var_a0_69 = -temp_v1_65;
            }
            var_a0_75 = -1;
            if (var_a0_69 < temp_v0_63) {
                var_v0_77 = -temp_v1_65;
                if (temp_v1_65 > 0) {
                    var_v0_77 = temp_v1_65;
                }
                var_a3_67 = var_v0_77;
            }
            if (temp_v1_65 >= 0) {
                var_a0_75 = 1;
            }
            temp_v0_93 = D_global_asm_80754280 + sp30;
            M2C_FIELD(temp_v0_93, u16 *, 4) = (u16) (M2C_FIELD(temp_v0_93, u16 *, 4) + (var_a0_75 * var_a3_67));
            var_v0_15 = D_global_asm_80754280 + sp30;
            var_a2_58 = var_v0_15->hud_count;
            var_a1_61 = *var_v0_15->actual_count_pointer;
        }
        sp4F = var_a1_61 == var_a2_58;
    }
    temp_v1_108 = var_v0_15->counter_timer;
    if ((temp_v1_108 == 0) && (sp4F != 0)) {
        var_v0_15->hud_state = 3;
        func_global_asm_806F8CB0(HUDItemIndex);
        if (sp30 == 0x180) {
            func_global_asm_806F8D58(9, 5);
        }
    } else if ((temp_v1_108 != 0) && (var_v0_15->freeze_timer == 0)) {
        var_v0_15->counter_timer = temp_v1_108 - 1;
    }
    return var_s3_17;
}
#endif

Gfx *func_global_asm_806FA9C0(s32 arg0, Gfx *dl) {
    s32 var_a0;
    s32 var_s1;
    s32 var_v1;
    GlobalASMStruct71 *counter;

    counter = D_global_asm_80754280->hud_item[arg0].counter_pointer;
    var_s1 = 0;
    while (counter != NULL) {
        dl = func_global_asm_806FA504(arg0, counter, var_s1, dl);
        if (counter->unk0 == 1) {
            var_s1++;
        }
        counter = counter->unk18;
    }
    if (D_global_asm_80754280->hud_item[arg0].counter_timer != 0) {
        D_global_asm_80754280->hud_item[arg0].counter_timer--;
    } else {
        counter = D_global_asm_80754280->hud_item[arg0].counter_pointer;
        var_v1 = 0;
        var_a0 = 0;
        while (counter != NULL) {
            var_a0++;
            if (counter->unkC != 0) {
                counter->unkC--;
            } else {
                if (counter->unk10 > 0) {
                    counter->unk10 -= 102.4f;
                }
                if (counter->unk10 < 0) {
                    counter->unk10 = 0;
                    var_v1++;
                }
            }
            counter = counter->unk18;
        }
        if (var_a0 == var_v1) {
            D_global_asm_80754280->hud_item[arg0].hud_state = 0;
        }
    }
    return dl;
}

Gfx *func_global_asm_806FAB20(Gfx *dl) {
    s32 HUDItemIndex;

    if (cc_number_of_players >= 2) {
        return dl;
    }
    gDPPipeSync(dl++);
    gSPMatrix(dl++, &D_2000180, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    for (HUDItemIndex = 0; HUDItemIndex < 0xF; HUDItemIndex++) {
        switch (D_global_asm_80754280->hud_item[HUDItemIndex].hud_state) {
            case 0:
                func_global_asm_806F9518(HUDItemIndex);
                break;
            case 1:
                dl = func_global_asm_806FA5A4(HUDItemIndex, dl);
                break;
            case 2:
                dl = func_global_asm_806FA7BC(HUDItemIndex, dl);
                break;
            case 3:
                dl = func_global_asm_806FA9C0(HUDItemIndex, dl);
                break;
        }
    }
    return dl;
}

void func_global_asm_806FAC64(u8 arg0) {
    D_global_asm_80754280->hud_item[0xD].actual_count_pointer = &D_global_asm_807FC950[0].character_progress[arg0].coloured_bananas_fed_to_tns[getLevelIndex(current_map, 0)];
    D_global_asm_80754280->hud_item[0xD].hud_count = *D_global_asm_80754280->hud_item[0xD].actual_count_pointer;
    D_global_asm_80754288 = arg0;
}

void *func_global_asm_806FACE8(u32 arg0) {
    void *sprite;
    u32 kong;

    sprite = NULL;
    kong = func_global_asm_806C8DE0(0);
    if (arg0 == 0xD) {
        kong = D_global_asm_80754288;
    }
    switch (arg0) {
        case 0:
        case 13:
            switch (kong) {
                case 1:
                    sprite = &D_global_asm_8072057C;
                    break;
                case 0:
                    sprite = &D_global_asm_807205E8;
                    break;
                case 3:
                    sprite = &D_global_asm_8072060C;
                    break;
                case 2:
                    sprite = &D_global_asm_807205C4;
                    break;
                case 4:
                case 5:
                    sprite = &D_global_asm_807205A0;
                    break;
            }
            break;
        case 6:
            sprite = &D_global_asm_80720488;
            break;
        case 4:
            sprite = &D_global_asm_807204BC;
            break;
        case 2:
        case 3:
            switch (kong) {
                case 1:
                    sprite = &D_global_asm_807200A0;
                    break;
                case 0:
                    sprite = &D_global_asm_807206A8;
                    break;
                case 3:
                    sprite = &D_global_asm_80720854;
                    break;
                case 2:
                    sprite = &D_global_asm_8072029C;
                    break;
                case 4:
                    sprite = &D_global_asm_807201A0;
                    break;
                case 5:
                    sprite = &D_global_asm_80720268;
                    break;
            }
            break;
        case 1:
        case 14:
            switch (kong) {
                case 1:
                    sprite = &D_global_asm_807203B0;
                    break;
                case 0:
                    sprite = &D_global_asm_8072041C;
                    break;
                case 3:
                    sprite = &D_global_asm_80720440;
                    break;
                case 2:
                    sprite = &D_global_asm_807203F8;
                    break;
                case 4:
                case 5:
                    sprite = &D_global_asm_807203D4;
                    break;
            }
            break;
        case 11:
            sprite = &D_global_asm_807207BC;
            break;
        case 7:
            switch (kong) {
                case 1:
                    sprite = &D_global_asm_80720878;
                    break;
                case 0:
                    sprite = &D_global_asm_80720890;
                    break;
                case 3:
                    sprite = &D_global_asm_807208A8;
                    break;
                case 2:
                    sprite = &D_global_asm_807208D8;
                    break;
                case 4:
                case 5:
                    sprite = &D_global_asm_807208C0;
                    break;
            }
            break;
        case 5:
            sprite = &D_global_asm_80720508;
            break;
        case 8:
            sprite = &D_global_asm_8072052C;
            break;
        case 9:
            sprite = &D_global_asm_8072052C;
            break;
        case 10:
            sprite = &D_global_asm_80720558;
            break;
        case 12:
            switch (kong) {
                case 1:
                    sprite = &D_global_asm_807209EC;
                    break;
                case 0:
                    sprite = &D_global_asm_80720A34;
                    break;
                case 3:
                    sprite = &D_global_asm_80720A58;
                    break;
                case 2:
                    sprite = &D_global_asm_807207E0;
                    break;
                case 4:
                case 5:
                    sprite = &D_global_asm_80720A10;
                    break;
            }
            break;
        case 16:
            sprite = &D_global_asm_8072145C;
            break;
        case 17:
            sprite = &D_global_asm_80721250;
            break;
        case 18:
            sprite = &D_global_asm_80721200;
            break;
        case 19:
            sprite = &D_global_asm_8072121C;
            break;
        case 20:
            sprite = &D_global_asm_807214A0;
            break;
        case 21:
            sprite = &D_global_asm_807214B8;
            break;
        case 22:
            sprite = &D_global_asm_807214D0;
            break;
        case 23:
            sprite = &D_global_asm_807214E8;
            break;
        case 24:
            sprite = &D_global_asm_80721500;
            break;
    }
    return sprite;
}

void func_global_asm_806FAFE4(void) {
    s32 i;
    GlobalASMStruct71 **var_a2 = &D_global_asm_80754284;

    while (*var_a2 != NULL) {
        var_a2 = &(*var_a2)->unk4;
    }

    *var_a2 = malloc(8);
    func_global_asm_80611690(*var_a2); // memset
    if (((D_global_asm_80754280->hud_item[0].hud_state == 1) || (D_global_asm_80754280->hud_item[0].hud_state == 2)) && (D_global_asm_80754280->hud_item[0].freeze_timer != 0)) {
        (*var_a2)->unk0 |= 1;
    }
    if (((D_global_asm_80754280->hud_item[1].hud_state == 1) || (D_global_asm_80754280->hud_item[1].hud_state == 2)) && (D_global_asm_80754280->hud_item[1].freeze_timer != 0)) {
        (*var_a2)->unk0 |= 2;
    }
    if (((D_global_asm_80754280->hud_item[2].hud_state == 1) || (D_global_asm_80754280->hud_item[2].hud_state == 2)) && (D_global_asm_80754280->hud_item[2].freeze_timer != 0)) {
        (*var_a2)->unk0 |= 4;
    }

    for (i = 3; i < 0xF; i += 4) {
        if (((D_global_asm_80754280->hud_item[i].hud_state == 1) || (D_global_asm_80754280->hud_item[i].hud_state == 2)) && (D_global_asm_80754280->hud_item[i].freeze_timer != 0)) {
            (*var_a2)->unk0 |= 1 << i;
        }
        if (((D_global_asm_80754280->hud_item[i+1].hud_state == 1) || (D_global_asm_80754280->hud_item[i+1].hud_state == 2)) && (D_global_asm_80754280->hud_item[i+1].freeze_timer != 0)) {
            (*var_a2)->unk0 |= 1 << (i + 1);
        }
        if (((D_global_asm_80754280->hud_item[i+2].hud_state == 1) || (D_global_asm_80754280->hud_item[i+2].hud_state == 2)) && (D_global_asm_80754280->hud_item[i+2].freeze_timer != 0)) {
            (*var_a2)->unk0 |= 1 << (i + 2);
        }
        if (((D_global_asm_80754280->hud_item[i+3].hud_state == 1) || (D_global_asm_80754280->hud_item[i+3].hud_state == 2)) && (D_global_asm_80754280->hud_item[i+3].freeze_timer != 0)) {
            (*var_a2)->unk0 |= 1 << (i + 3);
        }
    }
}

void func_global_asm_806FB218(void) {
    s32 i;

    func_global_asm_806FAFE4();
    for (i = 0; i < 0xF; i++) {
        if (D_global_asm_80754280->hud_item[i].freeze_timer != 0) {
            func_global_asm_806F8CFC(i, 0);
        }
    }
}

void func_global_asm_806FB290(void) {
    func_global_asm_806FAFE4();
    func_global_asm_806F95C8();
}

void func_global_asm_806FB2B8(void) {
    GlobalASMStruct71 **var_s1;
    s32 i;

    var_s1 = &D_global_asm_80754284;
    if (D_global_asm_80754284) {
        while ((*var_s1)->unk4) {
            var_s1 = &(*var_s1)->unk4;
        }
        for (i = 0; i != 0xF; i++) {
            if ((*var_s1)->unk0 & (1 << i)) {
                func_global_asm_806F8BC4(i, 1, 0);
            }
        }
        free(*var_s1);
        *var_s1 = NULL;
    }
}

// setHudItemAsInfinite(hudItemIndex, playerIndex, unknownValue)
void func_global_asm_806FB370(u8 HUDItemIndex, u8 playerIndex, u8 arg2) {
    HUDDisplay *temp_v0;

    temp_v0 = &D_global_asm_80754280->hud_item[playerIndex * 0xF + HUDItemIndex];
    if (temp_v0->unk_2d == 0) {
        temp_v0->unk_2c = arg2;
    }
}

u8 func_global_asm_806FB3D0(u8 HUDItemIndex, u8 playerIndex) {
    return D_global_asm_80754280->hud_item[playerIndex * 0xF + HUDItemIndex].unk_2c;
}

s32 func_global_asm_806FB418(void) {
    s32 kongIndex;
    s32 levelIndex;
    s32 GBCount = 0;

    for (kongIndex = 0; kongIndex < 5; kongIndex++) {
        for (levelIndex = 0; levelIndex < 8; levelIndex++) {
            GBCount += D_global_asm_807FC950[0].character_progress[kongIndex].golden_bananas[levelIndex];
        }
    }
    return GBCount;
}
