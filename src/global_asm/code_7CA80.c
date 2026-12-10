#include "common.h"

// .rodata
static const char D_global_asm_80759260[] = "DONKEY";
static const char D_global_asm_80759268[] = "DIDDY";
static const char D_global_asm_80759270[] = "LANKY";
static const char D_global_asm_80759278[] = "TINY";
static const char D_global_asm_80759280[] = "CHUNKY";
static const char D_global_asm_80759288[] = "KRUSHA";
static const char D_global_asm_80759290[] = "RAMBI";
static const char D_global_asm_80759298[] = "ENGUARDE";

extern u8 D_global_asm_80748D4A;
extern u8 D_global_asm_807F94B4;

extern u8 D_global_asm_807FBC55;
extern u8 D_global_asm_807FBE08;
extern u8 D_global_asm_807FBE09;
extern Actor *D_global_asm_807FBE10[];
extern s16 D_global_asm_807FBF10;

extern u16 D_global_asm_8074D624[];
extern Actor *actor_list[256];
extern s16 actor_count;

extern Struct807FB630 D_global_asm_807FB630[];
extern Struct807FB7B0 D_global_asm_807FB7B0[];
extern s16 D_global_asm_807FBB30;
extern s16 D_global_asm_807FBB32;
extern s32 *D_global_asm_807FBB50;
extern u16 *D_global_asm_807FBB54;
extern s16 D_global_asm_807FBFD8;
extern s32 D_global_asm_807FBB38;
extern u16 *D_global_asm_807FBB58;
extern s16 *D_global_asm_807FBB5C;

void func_global_asm_80677D80(void) {
    u16 i;
    s32 *new_var;

    for (i = 0; i < 0x20; i++) {
        D_global_asm_807FB630[i].unk0 = 0;
        D_global_asm_807FB630[i].unk2 = 0;
        D_global_asm_807FB630[i].unk4 = 0;
    }
    D_global_asm_807FBB30 = 0;
    for (i = 0; i < 0x20; i++) {
        D_global_asm_807FB7B0[i].unk0 = 0xFFFF;
        D_global_asm_807FB7B0[i].unk4 = 0;
        D_global_asm_807FB7B0[i].unk8 = 0;
    }
    D_global_asm_807FBB32 = 0;
    D_global_asm_807FBB50 = getPointerTableFile(TABLE_13_ANIM_CODE, 0, 1, 1);
    new_var = D_global_asm_807FBB50;
    D_global_asm_807FBB54 = ((u8*)new_var) + new_var[3];
    D_global_asm_807FBB58 = ((u8*)new_var) + D_global_asm_807FBB50[2];
    D_global_asm_807FBB5C = (u8*)D_global_asm_807FBB50 + D_global_asm_807FBB50[1];
    for (i = 0; i < 0x40; i++) {
        D_global_asm_807FB930[i].unk0 = NULL;
        D_global_asm_807FB930[i].unk4 = 0;
    }
    D_global_asm_807FBB34 = 0;
    func_global_asm_8067AE58();
    D_global_asm_807FBB38 = 0;
    D_global_asm_807FBE09 = 0;
    D_global_asm_807FBFD8 = 0;
    gCurrentPlayer = NULL;
}

void func_global_asm_80677EC8(s32 arg0) {

}

/*
Functions in this table (D_global_asm_8074DA30):
All take 1 param and are tiny (some are empty bodies)
func_global_asm_8067B2B0
func_global_asm_8067B2C0
func_global_asm_8067B2DC
func_global_asm_8067B42C
func_global_asm_8067B3F4
func_global_asm_8067B2B8
func_global_asm_8067B290
func_global_asm_8067B298
func_global_asm_8067B2A0
func_global_asm_8067B2A8
*/

extern s32 (*D_global_asm_8074DA30[])(s32);
extern u8 D_global_asm_8074D8D4[];

typedef struct {
    s32 unk0; // Actor Behaviour Index
    s32 unk4;
    s32 unk8;
    f32 unkC; // X Position
    f32 unk10; // Y Position
    f32 unk14; // Z Position
    s16 unk18; // Y Rotation
    s16 unk1A;
    Actor124 *unk1C;
} Struct80677ED0;

s32 func_global_asm_80677ED0(Struct80677ED0 *arg0) {
    s32 master_type;

    if (func_global_asm_80678050(arg0->unk0)) {
        master_type = D_global_asm_8074D8D4[arg0->unk0];
        if (D_global_asm_8074DA30[master_type](&arg0->unk4)) {
            gLastSpawnedActor->x_position = arg0->unkC;
            gLastSpawnedActor->y_position = arg0->unk10;
            gLastSpawnedActor->z_position = arg0->unk14;
            gLastSpawnedActor->unk124 = arg0->unk1C;
            gLastSpawnedActor->y_rotation = arg0->unk18;
            gLastSpawnedActor->unk15C = arg0->unk1A;
            if (arg0->unk8 != 0) {
                playActorAnimation(gLastSpawnedActor, arg0->unk8);
            }
            return TRUE;
        }
    }
    return FALSE;
}

s32 spawnActor(Actors actorIndex, s32 modelIndex) {
    s32 master_type;

    if (func_global_asm_80678050(actorIndex)) {
        master_type = D_global_asm_8074D8D4[actorIndex];
        if (D_global_asm_8074DA30[master_type](&modelIndex)) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 func_global_asm_80678014(s32 arg0) {
    if (func_global_asm_80678050(arg0)) {
        func_global_asm_8067B2C0(0);
        return TRUE;
    }
    return FALSE;
}

// doable
#if 1 // NMDRAFT func_global_asm_80678050
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_7CA80/func_global_asm_80678050.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80678050(u16 arg0) {
    u16 **sp28;
    s32 sp24;
    Actor *temp_v0_37;
    GlobalASMStruct53 *temp_a0_147;
    s32 temp_t6_33;
    s32 var_a1_13;
    s32 var_a2_14;
    u16 **temp_t0_8;
    u16 *var_v0_48;
    u16 *var_v0_9;
    u16 temp_t2_21;
    u16 temp_t4_63;
    u16 temp_t5_59;
    u16 var_v1_12;
    void **var_v1_50;
    void *var_a0_55;

    temp_t0_8 = &D_global_asm_8074E218[arg0];
    var_v0_9 = *temp_t0_8;
    var_v1_12 = *var_v0_9;
    var_a1_13 = 0x174;
    var_a2_14 = 0;
    if (var_v1_12 != 0) {
        do {
            temp_t2_21 = D_global_asm_8074DA58[var_v1_12];
            var_v1_12 = M2C_FIELD(var_v0_9, u16 *, 2);
            var_a2_14 = (var_a2_14 + temp_t2_21) & 0xFFFF;
            var_a1_13 = (var_a1_13 + 4) & 0xFFFF;
            var_v0_9 += 2;
        } while (var_v1_12 != 0);
    }
    temp_t6_33 = (var_a1_13 + 7) & 0xFFF8;
    sp24 = temp_t6_33;
    sp28 = temp_t0_8;
    temp_v0_37 = malloc((var_a2_14 + temp_t6_33) & 0xFFFF);
    if (temp_v0_37 != NULL) {
        sp28 = temp_t0_8;
        func_global_asm_80611690(temp_v0_37);
        var_v0_48 = *temp_t0_8;
        var_v1_50 = temp_v0_37 + 0x174;
        var_a0_55 = temp_v0_37 + sp24;
        if (*var_v0_48 != 0) {
            do {
                *var_v1_50 = var_a0_55;
                temp_t5_59 = M2C_FIELD(var_v0_48, u16 *, 2);
                var_v1_50 += 4;
                temp_t4_63 = D_global_asm_8074DA58[M2C_FIELD(var_v0_48, u16 *, 0)];
                var_v0_48 += 2;
                var_a0_55 += temp_t4_63;
            } while (temp_t5_59 != 0);
        }
        temp_v0_37->collision_queue_pointer = NULL;
        temp_v0_37->unk138 = -1U;
        temp_v0_37->noclip_byte = 2;
        temp_v0_37->locked_to_pad = 0;
        temp_v0_37->unkF8 = 0x50;
        temp_v0_37->object_properties_bitfield = 0x58144;
        temp_v0_37->unk64 = 0;
        temp_v0_37->shadow_opacity = 0xFF;
        temp_v0_37->unk58 = (enum actors_e) arg0;
        if (D_global_asm_807FBB64 & 0x100) {
            temp_v0_37->draw_distance = 0x7D0;
        } else {
            temp_v0_37->draw_distance = 0x1F4;
        }
        temp_v0_37->unk68 = 0;
        temp_v0_37->unk156 = 0;
        temp_v0_37->unk78 = 0;
        temp_v0_37->unk6C = 1;
        temp_v0_37->unk6A = 1;
        temp_v0_37->unk132 = 1;
        temp_v0_37->unk114 = NULL;
        temp_v0_37->unk118 = NULL;
        temp_v0_37->unk11C = NULL;
        temp_v0_37->unk6E[0] = -1;
        temp_v0_37->unk70 = -1;
        temp_v0_37->unk150 = NULL;
        temp_v0_37->unk12C = -1;
        temp_v0_37->unk124 = NULL;
        temp_v0_37->unk148 = NULL;
        temp_v0_37->unk14C = NULL;
        temp_v0_37->unkD4 = &D_global_asm_80748D4A;
        temp_v0_37->unk146 = -1U;
        temp_v0_37->unkDA = 0x400;
        temp_v0_37->unkCC = 0;
        temp_v0_37->unkCD = 0;
        temp_v0_37->unk130 = 0;
        temp_v0_37->unk131 = 0;
        temp_v0_37->unk16D = 0xF;
        temp_v0_37->unkCE = 0;
        temp_v0_37->unkB0 = -1;
        temp_v0_37->interactable = D_global_asm_8074D624[arg0];
        temp_v0_37->unk54 = D_global_asm_807FBB38;
        D_global_asm_807FBB38 += 1;
        func_global_asm_8067AE90(temp_v0_37);
        func_global_asm_806761D0(temp_v0_37);
        temp_a0_147 = &D_global_asm_807FB930[D_global_asm_807FBB34];
        temp_a0_147->unk0 = temp_v0_37;
        temp_a0_147->unk4 = 0;
        D_global_asm_807FBB3E = D_global_asm_807FBB34;
        D_global_asm_807FBB34 += 1;
        gLastSpawnedActor = temp_v0_37;
        return 1;
    }
    return 0;
}
#endif

extern u16 D_global_asm_807FBB3E;
extern u16 *D_global_asm_8074E218[];
extern u16 D_global_asm_8074DA58[];

void func_global_asm_8067AE90(Actor *arg0);

/*
// initializeActor(behaviour)
s32 func_global_asm_80678050(u16 arg0) {
    Actor *newActor;
    u16 var_a1;
    u16 var_a2;
    u16 *var_v0;
    u16 *var_v0_2;
    u16 temp_t4;
    u16 var_v1;
    void **var_v1_2;
    s32 *var_a0;

    var_v0 = D_global_asm_8074E218[arg0];
    var_v1 = *var_v0;
    var_a1 = 0x174;
    var_a2 = 0;
    while (var_v1 != 0) {
        var_a2 += D_global_asm_8074DA58[var_v1];
        var_v1 = var_v0[1];
        var_a1 += 4;
        var_v0++;
    }
    // Align to next 8 byte boundary
    var_a1 = (var_a1 + 7) & 0xFFF8;
    newActor = malloc((var_a2 + var_a1) & 0xFFFF);
    if (newActor != NULL) {
        func_global_asm_80611690(newActor); // Something with the heap
        var_v0_2 = D_global_asm_8074E218[arg0];
        var_v1_2 = &newActor->additional_actor_data;
        var_a0 = &newActor + var_a1;
        while (var_v0_2[0] != 0) {
            *var_v1_2 = var_a0;
            var_v1_2++;
            temp_t4 = D_global_asm_8074DA58[var_v0_2[0]];
            var_v0_2++;
            var_a0 += temp_t4;
        }
        newActor->collision_queue_pointer = NULL;
        newActor->unk138 = -1;
        newActor->noclip_byte = 2;
        newActor->locked_to_pad = 0;
        newActor->unkF8 = 0x50;
        newActor->object_properties_bitfield = 0x58144;
        newActor->unk64 = 0;
        newActor->shadow_opacity = 0xFF;
        newActor->unk58 = arg0;
        if (D_global_asm_807FBB64 & 0x100) {
            newActor->draw_distance = 2000;
        } else {
            newActor->draw_distance = 500;
        }
        newActor->unk68 = 0;
        newActor->unk156 = 0;
        newActor->unk78 = 0;
        newActor->unk6C = 1;
        newActor->unk6A = 1;
        newActor->unk132 = 1;
        newActor->unk114 = NULL;
        newActor->unk118 = 0;
        newActor->unk11C = NULL;
        newActor->unk6E[0] = -1;
        newActor->unk70 = -1;
        newActor->unk150 = NULL;
        newActor->unk12C = -1;
        newActor->unk124 = 0;
        newActor->unk148 = 0;
        newActor->unk14C = 0;
        newActor->unkD4 = (s32)&D_global_asm_80748D4A;
        newActor->unk146 = -1;
        newActor->unkDA = 0x400;
        newActor->unkCC = 0;
        newActor->unkCD = 0;
        newActor->unk130 = 0;
        newActor->unk131 = 0;
        newActor->unk16D = 0xF;
        newActor->unkCE = 0;
        newActor->unkB0 = -1;
        newActor->interactable = D_global_asm_8074D624[arg0];
        newActor->unk54 = D_global_asm_807FBB38;
        D_global_asm_807FBB38++;
        func_global_asm_8067AE90(newActor); // Add to actor list
        func_global_asm_806761D0(newActor); // Set initial health
        D_global_asm_807FB930[D_global_asm_807FBB34].unk0 = newActor;
        D_global_asm_807FB930[D_global_asm_807FBB34].unk4 = 0;
        D_global_asm_807FBB3E = D_global_asm_807FBB34;
        D_global_asm_807FBB34++;
        gLastSpawnedActor = newActor;
        return TRUE;
    }
    return FALSE;
}
*/

s32 deleteActor(Actor *arg0) {
    func_global_asm_806897F0(arg0);
    return func_global_asm_806782E8(arg0);
}

s32 func_global_asm_806782E8(Actor *arg0) {
    s32 i;

    if (D_global_asm_807FBE09 != 0) {
        if (D_global_asm_807FBF10 == 0x40) {
            raiseException(0xC, 0, 0, 0);
        }
        if (arg0 == gCurrentActorPointer) {
            D_global_asm_807FBE08 = 1;
        }
        for (i = 0; i < D_global_asm_807FBF10; i++) {
            if (arg0 == D_global_asm_807FBE10[i]) {
                return FALSE;
            }
        }
        D_global_asm_807FBE10[D_global_asm_807FBF10] = arg0;
        D_global_asm_807FBF10++;
    } else {
        func_global_asm_806785D4(arg0);
    }
    return TRUE;
}

void func_global_asm_806783BC(void) {
    s32 *var_s1;
    s32 i;

    for (i = 0; i < D_global_asm_807FBF10; i++) {
        func_global_asm_806785D4(D_global_asm_807FBE10[i]);
    }
    D_global_asm_807FBF10 = 0;
}

void func_global_asm_80678428(Actor *arg0) {
    D_global_asm_807FB930[D_global_asm_807FBB34].unk0 = arg0;
    D_global_asm_807FB930[D_global_asm_807FBB34].unk4 = 0;
    D_global_asm_807FBB34++;
}

void func_global_asm_80678458(Actor *arg0) {
    s16 i;

    func_global_asm_80605314(arg0, 0);
    func_global_asm_80605314(arg0, 1);
    // Absolutely baffling way to write this
    i = 0;
    while ((arg0 != D_global_asm_807FB930[i].unk0) && (i < D_global_asm_807FBB34)) {
        i++;
    }
    D_global_asm_807FBB34--;
    if (D_global_asm_807FBB34 != 0) {
        D_global_asm_807FB930[i].unk0 = D_global_asm_807FB930[D_global_asm_807FBB34].unk0;
        D_global_asm_807FB930[i].unk4 = D_global_asm_807FB930[D_global_asm_807FBB34].unk4;
    }
    func_global_asm_8062D26C(arg0);
    arg0->unk150 = NULL;
}

void func_global_asm_80678530(Actor *arg0) {
    Actor *actor;
    s32 i;

    D_global_asm_807FBE09 = 1;
    D_global_asm_807FBF10 = 0;
    for (i = 0; i < D_global_asm_807FBB34; i++) {
        actor = D_global_asm_807FB930[i].unk0;
        if (arg0 == actor->unk11C) {
            deleteActor(actor);
            actor->unk11C = NULL;
        }
    }
    D_global_asm_807FBE09 = 0;
    func_global_asm_806783BC();
}

void func_global_asm_806785D4(Actor *arg0) {
    s16 i;
    Actor *temp_v0;

    if (arg0->unk0) {
        func_global_asm_806136B4(arg0);
    }
    if (arg0->unk11C) {
        func_global_asm_80679200(arg0->unk11C, arg0, 0x80000, 0, 0, 0);
    }
    for (i = 0; i < D_global_asm_807FBB34; i++) {
        temp_v0 = D_global_asm_807FB930[i].unk0;
        if (arg0 == temp_v0->unk11C) {
            temp_v0->unk11C = NULL;
        }
    }
    func_global_asm_8071586C(arg0);
    func_global_asm_807233B4(arg0);
    func_global_asm_80605314(arg0, 0);
    func_global_asm_80605314(arg0, 1);
    // Absolutely baffling way to write this
    i = 0;
    while (arg0 != D_global_asm_807FB930[i].unk0 && i < D_global_asm_807FBB34) {
        i++;
    }
    if (i != D_global_asm_807FBB34) {
        D_global_asm_807FBB34--;
        if (D_global_asm_807FBB34 != 0) {
            D_global_asm_807FB930[i].unk0 = D_global_asm_807FB930[D_global_asm_807FBB34].unk0;
            D_global_asm_807FB930[i].unk4 = D_global_asm_807FB930[D_global_asm_807FBB34].unk4;
        }
    }
    func_global_asm_8066E21C(arg0->ledge_info_pointer);
    func_global_asm_8072F09C(arg0);
    if (arg0->unk118) {
        free(arg0->unk118);
    }
    if (arg0->unk148) {
        free(arg0->unk148);
    }
    if (arg0->unk14C) {
        free(arg0->unk14C);
    }
    func_global_asm_8062D26C(arg0);
    if (arg0->unk58 != ACTOR_TEXT_BUBBLE) {
        func_global_asm_8070DA74(arg0);
    }
    func_global_asm_8068C2F8(arg0);
    func_global_asm_8067AEFC(arg0);
    free(arg0);
}

void func_global_asm_806787CC(void) {
    func_global_asm_80689418();
}

void func_global_asm_806787EC(void) {

}

void func_global_asm_806787F4(void) {

}

void func_global_asm_806787FC(void) {

}

void func_global_asm_80678804(void) {

}

void func_global_asm_8067880C(void) {

}

void func_global_asm_80678814(void) {

}

void func_global_asm_8067881C(void) {

}

// close, doable
#if 1 // NMDRAFT func_global_asm_80678824
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_7CA80/func_global_asm_80678824.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s32 D_global_asm_807FBFE4;
extern s32 D_global_asm_807FBFE8;

void func_global_asm_80678824(void) {
    D_global_asm_807FBE09 = 1;
    D_global_asm_807FBF10 = 0;
    D_global_asm_807FBFE4 = 0;
    D_global_asm_807FBFE4 = 0;
    D_global_asm_807FBFE8 = 0;
    D_global_asm_807FBFE8 = 0;
    func_global_asm_8067889C(1U);
    func_global_asm_8067889C(2U);
    func_global_asm_806790F4(1U);
    func_global_asm_80678B04();
    D_global_asm_807FBE09 = 0;
    func_global_asm_806783BC();
    func_global_asm_80679334();
}
#endif

extern s16 D_global_asm_807FBF10;
extern void* D_global_asm_807FBFE0[];

/*
void func_global_asm_80678824(void) {
    s32 i;
    D_global_asm_807FBE09 = 1;
    D_global_asm_807FBF10 = 0;
    for (i = 0; i < 4; i++) {
        D_global_asm_807FBFE0[i] = NULL;
    }
    func_global_asm_8067889C(1); // updateLoadedActors()?
    func_global_asm_8067889C(2); // updateLoadedActors()?
    func_global_asm_806790F4(1);
    func_global_asm_80678B04();
    D_global_asm_807FBE09 = 0;
    func_global_asm_806783BC();
    func_global_asm_80679334();
}
*/

void (*D_global_asm_8074C0A0[])();
extern u16 D_global_asm_807FBB3C;

void func_global_asm_8067889C(u8 arg0) {
    for (D_global_asm_807FBB3C = 0; D_global_asm_807FBB3C < D_global_asm_807FBB34; D_global_asm_807FBB3C++) {
        D_global_asm_807FBE08 = 0;
        gCurrentActorPointer = D_global_asm_807FB930[D_global_asm_807FBB3C].unk0;
        if (((arg0 == 1) && ((gCurrentActorPointer->object_properties_bitfield & 0x100000) == 0)) || 
            ((arg0 == 2) && ((gCurrentActorPointer->object_properties_bitfield & 0x100000) != 0))
        ) {
            func_global_asm_80678BBC(gCurrentActorPointer);
            D_global_asm_8074C0A0[gCurrentActorPointer->unk58]();
            func_global_asm_80678CC8(gCurrentActorPointer);
        }
    }
}

// Jumptable, close
#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_806789E4)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_7CA80/func_global_asm_806789E4.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern s32 D_global_asm_807FBFE4;
extern s32 D_global_asm_807FBFE8;

void func_global_asm_806789E4(void) {
    Actor *var_a0_33;
    s32 var_v0_15;
    u16 temp_t8_60;

    D_global_asm_807FBFE4 = 0;
    D_global_asm_807FBFE4 = 0;
    D_global_asm_807FBFE8 = 0;
    D_global_asm_807FBFE8 = 0;
    var_v0_15 = 0 & 0xFFFF;
    D_global_asm_807FBB3C = 0;
    if (var_v0_15 < (s32) D_global_asm_807FBB34) {
        do {
            var_a0_33 = D_global_asm_807FB930[var_v0_15].unk0;
            gCurrentActorPointer = var_a0_33;
            if (var_a0_33->unk64 & 2) {
                func_global_asm_80678BBC(var_a0_33);
                D_global_asm_8074C0A0[gCurrentActorPointer->unk58]();
                func_global_asm_80678CC8(gCurrentActorPointer);
                var_a0_33 = gCurrentActorPointer;
            }
            if (var_a0_33->animation_state != NULL) {
                func_global_asm_80614A64(var_a0_33);
            }
            temp_t8_60 = D_global_asm_807FBB3C + 1;
            var_v0_15 = temp_t8_60 & 0xFFFF;
            D_global_asm_807FBB3C = temp_t8_60;
        } while (var_v0_15 < (s32) D_global_asm_807FBB34);
    }
    func_global_asm_806790F4(1U);
    func_global_asm_80678B04();
}
#endif

/*
void func_global_asm_806789E4(void) {
    s32 i;
    
    for (i = 0; i < 4; i++) {
        D_global_asm_807FBFE0[i] = NULL;
    }
    for (D_global_asm_807FBB3C = 0 ; D_global_asm_807FBB3C < D_global_asm_807FBB34; D_global_asm_807FBB3C++) {
        gCurrentActorPointer = D_global_asm_807FB930[D_global_asm_807FBB3C].unk0;
        if (gCurrentActorPointer->unk64 & 2) {
            func_global_asm_80678BBC(gCurrentActorPointer);
            D_global_asm_8074C0A0[gCurrentActorPointer->unk58]();
            func_global_asm_80678CC8(gCurrentActorPointer);
        }
        if (gCurrentActorPointer->animation_state != NULL) {
            func_global_asm_80614A64(gCurrentActorPointer);
        }
    }
    func_global_asm_806790F4(1);
    func_global_asm_80678B04();
}
*/

void func_global_asm_80678B04(void) {
    Actor *temp_s0;
    s32 i;

    for (i = 0; i < D_global_asm_807FBB34; i++) {
        temp_s0 = D_global_asm_807FB930[i].unk0;
        if (!(temp_s0->object_properties_bitfield & 0x08000000) && (temp_s0->object_properties_bitfield & 0x500) && (temp_s0->object_properties_bitfield & 0x4000)) {
            func_global_asm_80614A64(temp_s0);
        }
        temp_s0->object_properties_bitfield &= ~0x100;
    }
}

void func_global_asm_80678BBC(Actor *arg0) {
    func_global_asm_806663F8();
    if (arg0->interactable & 1) {
        func_global_asm_8067B100(arg0);
    }
    arg0->unk88 = arg0->x_position;
    arg0->unk8C = arg0->y_position;
    arg0->unk90 = arg0->z_position;
    arg0->unkBC = arg0->unkB8;
    D_global_asm_807F94B4 = 0;
    if (arg0->ledge_info_pointer) {
        arg0->ledge_info_pointer->unk68 = 0;
    }
    func_global_asm_80678F64(arg0);
    if (arg0 == gCurrentPlayer) {
        func_global_asm_80675EE0(arg0);
    } else {
        func_global_asm_806761EC(arg0);
    }
    func_global_asm_806794EC(arg0);
    if (arg0 == gCurrentPlayer) {
        func_global_asm_806EB194();
    }
    if (arg0->noclip_byte & 4) {
        func_global_asm_80672B1C(arg0);
    } else {
        if (arg0->ledge_info_pointer) {
            arg0->ledge_info_pointer->unk6C = 0;
        }
    }
    if (arg0->locked_to_pad) {
        func_global_asm_80669A6C(arg0);
    }
}

void func_global_asm_80678CC8(Actor *arg0) {
    u32 temp_v0;
    u32 temp_v0_2;

    // TODO: Cleanup
    if (*(s32*)(&D_global_asm_8074DA30[D_global_asm_8074D8D4[arg0->unk58]]) == (s32)&func_global_asm_8067B3F4) {
        guTranslateF(&arg0->unkC, arg0->x_position, arg0->y_position, arg0->z_position);
    }
    func_global_asm_80665FB4(arg0);
    func_global_asm_80678E6C(arg0);
    if (!(arg0->object_properties_bitfield & 0x8000000)) {
        arg0->object_properties_bitfield &= ~0x200;
        if (arg0->animation_state && ((func_global_asm_8061421C(arg0), temp_v0_2 = arg0->object_properties_bitfield, ((temp_v0_2 & 0x500) != 0)) || (arg0->unk156 != 0)) && ((temp_v0_2 & 0x4000) == 0)) {
            func_global_asm_80614A64(arg0);
        }
    }
    func_global_asm_80678E14(arg0);
    func_global_asm_8066EBF4(arg0);
    func_global_asm_806790F4(0);
    func_global_asm_8067A1DC(arg0);
    func_global_asm_80679178(arg0);
    func_global_asm_80685D84(arg0);
    func_global_asm_80687F7C(arg0);
    arg0->object_properties_bitfield |= 0x10;
}

void func_global_asm_80678DD8(Actor *arg0) {
    func_global_asm_8061421C();
    if (arg0->object_properties_bitfield & 0x500) {
        func_global_asm_80614A64(arg0);
    }
}

void func_global_asm_80678E14(Actor *arg0) {
    if (arg0->unk8C < arg0->y_position) {
        arg0->unk9C = arg0->y_position;
        return;
    }
    if (arg0->unk6A & 5) {
        if (arg0->unk6C & 5) {
            arg0->unk9C = arg0->y_position;
            return;
        }
        arg0->unkA0 = arg0->unk9C;
    }
}

void func_global_asm_80678E6C(Actor *arg0) {
    u8 sp27;

    if ((arg0->noclip_byte & 4) && (D_global_asm_807FBE08 == 0)) {
        if (arg0->object_properties_bitfield & 0x10000) {
            arg0->unkFC = 0;
            arg0->unkFD = 0;
        }
        arg0->unkFC |= func_global_asm_8066F250(arg0, &arg0->unkF4, &arg0->unkF6, &sp27);
        sp27 |= D_global_asm_807FBC55;
        if (sp27 != 0) {
            if (!(arg0->unk6A & 0x10)) {
                arg0->unk6A |= 0x10;
                if (arg0 == gCurrentPlayer) {
                    setAction(4, NULL, cc_player_index);
                }
            }
        }
        if (sp27 == 0) {
            arg0->unk6A &= ~0x10;
            return;
        }
    } else {
        arg0->unkFC = 0;
        arg0->unkFD = 0;
        arg0->unk6A &= ~0x10;
    }
}

// This matched without a temp before, now it needs one
// This compiler owns
void func_global_asm_80678F64(Actor *arg0) {
    Actor114* temp = arg0->unk114;
    if (temp) {
        free(temp);
        arg0->unk114 = NULL;
    }
}

void func_global_asm_80678F9C(Actor *arg0, s32 arg1) {
    if (arg0->unk114 == NULL) {
        arg0->unk114 = malloc(sizeof(Actor114));
        arg0->unk114->unk10 = 0;
    }
    if (arg0->unk114->unk10 != 4) {
        arg0->unk114->unk0[arg0->unk114->unk10] = arg1;
        arg0->unk114->unk10++;
    }
}

s32 func_global_asm_80679010(Actor *arg0, Actor *arg1) {
    Actor114 *temp_v0;
    s32 i;

    temp_v0 = arg0->unk114;
    if (temp_v0 == NULL) {
        return FALSE;
    }
    for (i = 0; i < temp_v0->unk10; i++) {
        if (arg1 == temp_v0->unk0[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

// Several different types of structs are passed into this function
void func_global_asm_80679064(void *arg0) {
    s32 i = 0;
    s32 found = FALSE;

    while (i < 4 && !found) {
        if (!D_global_asm_807FBFE0[i]) {
            found = TRUE;
        } else {
            i++;
        }
    }
    if (!found) {
        raiseException(0xE, 0, 0, 0);
    } else {
        D_global_asm_807FBFE0[i] = arg0;
    }
}

typedef struct {
    void(* unk0)(void*);
    u8 unk4[4];
    s32 unk8;
} struct_807FBFE0;

void func_global_asm_806790F4(u8 arg0) {
    struct_807FBFE0 *temp_v0;
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        temp_v0 = D_global_asm_807FBFE0[i];
        if ((temp_v0 != NULL) && (arg0 == temp_v0->unk4[0])) {
            temp_v0->unk0(&temp_v0->unk8);
            free(D_global_asm_807FBFE0[i]);
            D_global_asm_807FBFE0[i] = NULL;
        }
    }
}

// This matched without a temp before, now it needs one
// This compiler owns
// resolveActorCollisions()?
void func_global_asm_80679178(Actor *arg0) {
    ActorCollision *nextCollision; // TODO: Can we get rid of this somehow?
    ActorCollision *currentCollision;
    ActorCollision *temp;

    currentCollision = arg0->collision_queue_pointer;
    if (currentCollision) {
        arg0->collision_queue_pointer = NULL;
    }
    while (currentCollision) {
        nextCollision = currentCollision->next;
        temp = currentCollision->unk10;
        if (temp) {
            free(temp);
        }
        free(currentCollision);
        currentCollision = nextCollision;
    }
}

void func_global_asm_806791DC(Actor *arg0, s32 arg1) {
    arg0->unk138 |= arg1;
}

void func_global_asm_806791EC(Actor *arg0, s32 arg1) {
    arg0->unk138 &= ~arg1;
}

// TODO: Clean this up
void func_global_asm_80679200(Actor *arg0, Actor *arg1, s32 arg2, u8 arg3, s32 arg4, void *arg5) {
    s32 pad;
    ActorCollision **var_v1;
    ActorCollision *var_t0;
    ActorCollision *current;

    var_t0 = NULL;
    if (func_global_asm_8067AF44(arg0)) {
        current = arg0->collision_queue_pointer;
        var_v1 = &arg0->collision_queue_pointer;
        while (current) {
            var_v1 = &current->next;
            var_t0 = current;
            current = current->next;
        }
        *var_v1 = func_global_asm_80679490(arg1, arg2, arg3, arg4, arg5);
        (*var_v1)->prev = var_t0;
    }
}

typedef struct {
    ActorCollision *unk0;
    Actor *unk4;
    s32 unk8;
} Struct807FBF18;

extern Struct807FBF18 D_global_asm_807FBF18[];
extern s16 D_global_asm_807FBFD8;

void func_global_asm_80679290(Actor *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4, s32 arg5, s32 arg6) {
    if (D_global_asm_807FBFD8 == 0x10) {
        raiseException(0xF, 0, 0, 0);
    }
    D_global_asm_807FBF18[D_global_asm_807FBFD8].unk0 = func_global_asm_80679490(arg1, arg2, arg3, arg4, arg5);
    D_global_asm_807FBF18[D_global_asm_807FBFD8].unk4 = arg0;
    D_global_asm_807FBF18[D_global_asm_807FBFD8].unk8 = arg6;
    D_global_asm_807FBFD8++;
}

void func_global_asm_80679334(void) {
    Struct807FBF18 *var_s0;
    Actor *temp_s2;
    ActorCollision *new_var3;
    ActorCollision **var_a0;
    ActorCollision *var_a1;
    ActorCollision *new_var5;
    ActorCollision *new_var7;
    u32 new_var;
    ActorCollision *var_v0;
    s32 found;
    s32 i;
    Struct807FBF18 *temp_v0;

    for (i = 0; i < D_global_asm_807FBFD8; i++) {
        D_global_asm_807FBF18[i].unk8--;
        if (D_global_asm_807FBF18[i].unk8 == 0) {
            temp_s2 = D_global_asm_807FBF18[i].unk4;
            if (func_global_asm_8067AF44(temp_s2)) {
                var_v0 = temp_s2->collision_queue_pointer;
                var_a0 = &temp_s2->collision_queue_pointer;
                var_a1 = NULL;

                while (var_v0 != NULL) {
                    var_a0 = &var_v0->next;
                    var_a1 = var_v0;
                    var_v0 = var_v0->next;
                }
                *var_a0 = D_global_asm_807FBF18[i].unk0;
                (*var_a0)->prev = var_a1;
            } else {
                temp_s2 = D_global_asm_807FBF18[i].unk0;
                new_var = D_global_asm_807FBF18[i].unk0->unk10;

                if (new_var != 0) {
                    free(new_var);
                }

                free(temp_s2);
            }
        }
    }

    do {
        found = FALSE;

        for (i = 0; i < D_global_asm_807FBFD8; i++) {
            if (D_global_asm_807FBF18[i].unk8 == 0) {
                D_global_asm_807FBF18[i].unk0 = D_global_asm_807FBF18[D_global_asm_807FBFD8 - 1].unk0;
                D_global_asm_807FBF18[i].unk4 = D_global_asm_807FBF18[D_global_asm_807FBFD8 - 1].unk4;
                D_global_asm_807FBF18[i].unk8 = D_global_asm_807FBF18[D_global_asm_807FBFD8 - 1].unk8;

                D_global_asm_807FBFD8--;

                found = TRUE;
            }
        }
    } while (found);
}

ActorCollision *func_global_asm_80679490(Actor * arg0, s32 arg1, u8 arg2, s32 arg3, void *arg4) {
    ActorCollision *temp_v0 = malloc(sizeof(ActorCollision));
    temp_v0->unk0 = arg1;
    temp_v0->unk4 = arg2;
    temp_v0->collisionSource = arg0;
    temp_v0->unkC = arg3;
    temp_v0->unk10 = arg4;
    temp_v0->next = NULL;
    return temp_v0;
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_806794EC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_7CA80/func_global_asm_806794EC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s32 func_global_asm_80672328(Actor *, f32, f32);    /* extern */
M2C_UNK func_global_asm_80675810(Actor *, Struct8067A09C *); /* extern */
extern M2C_UNK D_global_asm_807FBC08;
extern M2C_UNK D_global_asm_807FBC14;

void func_global_asm_806794EC(Actor *arg0) {
    u32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    s32 sp40;
    u8 sp3E;
    LedgeInfo *temp_v0_550;
    Struct8067A09C *temp_v0_65;
    Struct8067A09C *var_s2_69;
    f32 var_f4_572;
    s32 temp_a0_79;
    s32 temp_s0_432;
    s32 temp_s0_484;
    s32 temp_s0_523;
    s32 temp_v0_306;
    s32 temp_v0_331;
    s32 temp_v0_348;
    s32 temp_v0_367;
    s32 temp_v0_384;
    s32 temp_v0_560;
    s32 temp_v0_599;
    s32 temp_v1_273;
    s8 var_s7_64;
    u8 temp_t7_568;
    u8 temp_v0_195;
    u8 temp_v1_332;
    u8 temp_v1_349;
    void *temp_v0_281;

    var_s7_64 = -1;
    func_global_asm_8067AC38();
    temp_v0_65 = func_global_asm_8067A09C(arg0->collision_queue_pointer);
    arg0->collision_queue_pointer = temp_v0_65;
    var_s2_69 = temp_v0_65;
    sp50 = arg0->unk138;
    if (temp_v0_65 != NULL) {
        do {
            temp_a0_79 = var_s2_69->unk0;
            if (temp_a0_79 & sp50) {
                switch (temp_a0_79) {               /* switch 1; irregular */
                case 0x8000:                        /* switch 1 */
                    func_global_asm_80675810(arg0, var_s2_69);
                    if (((D_global_asm_807FBB70.unk200 == 9) || (D_global_asm_807FBB70.unk200 == 0xA)) && (arg0->interactable & 1)) {
                        func_global_asm_80679DC4(arg0, D_global_asm_807FBB70.unk1FC, (D_global_asm_807FBB70.unk200 == 0xA) & 0xFF);
                    }
                    break;
                case 0x2:                           /* switch 1 */
                    temp_v0_195 = M2C_FIELD(var_s2_69, u8 *, 4);
                    switch (temp_v0_195) {          /* switch 2 */
                    case 0:                         /* switch 2 */
                        D_global_asm_807FBB70.unk16 = 1;
                        if (arg0 == gCurrentPlayer) {
                            setAction(0x10, NULL, cc_player_index);
                        }
                        break;
                    case 1:                         /* switch 2 */
                        D_global_asm_807FBB70.unk17 = 1;
                        if (arg0 == gCurrentPlayer) {
                            setAction(0xE, (Actor *) var_s2_69->unk8, cc_player_index);
                        }
                        break;
                    case 2:                         /* switch 2 */
                        D_global_asm_807FBB70.unk18 = 1;
                        if (arg0 == gCurrentPlayer) {
                            setAction(0x12, NULL, cc_player_index);
                        }
                        break;
                    case 3:                         /* switch 2 */
                        D_global_asm_807FBB70.unk19 = 1;
                        if (arg0 == gCurrentPlayer) {
                            setAction(0x13, NULL, cc_player_index);
                        }
                        break;
                    case 6:                         /* switch 2 */
                        D_global_asm_807FBB70.unk1B = 1;
                        if (arg0 == gCurrentPlayer) {
                            setAction(0x36, (Actor *) var_s2_69->unk8, cc_player_index);
                        }
                        break;
                    case 4:                         /* switch 2 */
                    case 5:                         /* switch 2 */
                        if (arg0 == gCurrentPlayer) {
                            if (temp_v0_195 == 4) {
                                setAction(0x2B, (Actor *) var_s2_69->unk8, cc_player_index);
                            } else {
                                setAction(0x32, (Actor *) var_s2_69->unk8, cc_player_index);
                            }
                            temp_v1_273 = var_s2_69->unk8;
                            if ((temp_v1_273 != 0) && (M2C_FIELD(temp_v1_273, u16 *, 0x5C) & 2)) {
                                temp_v0_281 = M2C_FIELD(temp_v1_273, void **, 0x174);
                                M2C_FIELD(temp_v0_281, u16 *, 0x1A) = (u16) (M2C_FIELD(temp_v0_281, u16 *, 0x1A) | 0x100);
                            }
                        }
                        break;
                    }
                    break;
                case 0x8:                           /* switch 1 */
                    func_global_asm_80679DC4(arg0, (Actor *) var_s2_69->unk8, 0U);
                    break;
                case 0x4:                           /* switch 1 */
                    func_global_asm_80679DC4(arg0, (Actor *) var_s2_69->unk8, 1 & 0xFF);
                    break;
                case 0x800:                         /* switch 1 */
                    arg0->noclip_byte = M2C_FIELD(var_s2_69, u8 *, 4);
                    D_global_asm_807FBB70.unk90 = 1;
                    break;
                case 0x400:                         /* switch 1 */
                    temp_v0_306 = var_s2_69->unk10;
                    extra_player_info_pointer->unk70 = M2C_BITWISE(s16, M2C_FIELD(temp_v0_306, f32 *, 0));
                    extra_player_info_pointer->unk74 = M2C_FIELD(temp_v0_306, f32 *, 4);
                    extra_player_info_pointer->unk6C = (f32) M2C_BITWISE(s16, M2C_FIELD(temp_v0_306, f32 *, 8));
                    D_global_asm_807FBB70.unk1A = 1;
                    if (arg0 == gCurrentPlayer) {
                        setAction(0x17, (Actor *) var_s2_69->unk8, cc_player_index);
                    }
                    break;
                case 0x10:                          /* switch 1 */
                    temp_v0_331 = var_s2_69->unk10;
                    temp_v1_332 = M2C_BITWISE(u8, M2C_FIELD(temp_v0_331, f32 *, 8));
                    if (var_s7_64 < (s32) temp_v1_332) {
                        sp4C = M2C_FIELD(temp_v0_331, f32 *, 0);
                        sp40 = temp_a0_79;
                        var_s7_64 = (s8) temp_v1_332;
                        sp44 = M2C_FIELD(temp_v0_331, f32 *, 4);
                        sp3E = M2C_FIELD(temp_v0_331, u8 *, 9);
                    }
                    break;
                case 0x20:                          /* switch 1 */
                    temp_v0_348 = var_s2_69->unk10;
                    temp_v1_349 = (u8) M2C_FIELD(temp_v0_348, s16 *, 0xC);
                    if (var_s7_64 < (s32) temp_v1_349) {
                        sp4C = M2C_FIELD(temp_v0_348, f32 *, 0);
                        var_s7_64 = (s8) temp_v1_349;
                        sp48 = M2C_FIELD(temp_v0_348, f32 *, 4);
                        sp40 = temp_a0_79;
                        sp44 = M2C_FIELD(temp_v0_348, f32 *, 8);
                        sp3E = M2C_FIELD(temp_v0_348, u8 *, 0xD);
                    }
                    break;
                case 0x100000:                      /* switch 1 */
                    temp_v0_367 = var_s2_69->unk10;
                    D_global_asm_807FBB70.unkD8 = M2C_FIELD(temp_v0_367, f32 *, 0);
                    D_global_asm_807FBB70.unkDC = M2C_FIELD(temp_v0_367, f32 *, 4);
                    D_global_asm_807FBB70.unkE4 = 1;
                    D_global_asm_807FBB70.unkE0 = M2C_FIELD(temp_v0_367, f32 *, 8);
                    D_global_asm_807FBB70.unkEC = var_s2_69->unk8;
                    break;
                case 0x1000:                        /* switch 1 */
                    D_global_asm_807FBB70.unk1C = 1;
                    M2C_FIELD(&D_global_asm_807FBB70, s32 *, 0x20) = (s32) var_s2_69->unk8;
                    break;
                case 0x4000:                        /* switch 1 */
                    temp_v0_384 = var_s2_69->unk10;
                    D_global_asm_807FBB70.unk2C = 1;
                    D_global_asm_807FBB70.unk30 = M2C_FIELD(temp_v0_384, f32 *, 4);
                    D_global_asm_807FBB70.unk34 = M2C_BITWISE(s16, M2C_FIELD(temp_v0_384, f32 *, 8));
                    D_global_asm_807FBB70.unk36 = M2C_BITWISE(s16, M2C_FIELD(temp_v0_384, f32 *, 0));
                    break;
                case 0x2000:                        /* switch 1 */
                    if (M2C_FIELD(var_s2_69, u8 *, 4) != 0) {
                        D_global_asm_807FBB70.unk24 = 1;
                    } else {
                        D_global_asm_807FBB70.unk25 = 1;
                    }
                    M2C_FIELD(&D_global_asm_807FBB70, s32 *, 0x28) = (s32) var_s2_69->unk8;
                    break;
                case 0x80:                          /* switch 1 */
                    arg0->object_properties_bitfield |= 8;
                    if (arg0 == gCurrentPlayer) {
                        setAction(0x16, (Actor *) var_s2_69->unk8, cc_player_index);
                    }
                    break;
                case 0x40:                          /* switch 1 */
                    if (M2C_FIELD(var_s2_69, u8 *, 4) != 0) {
                        arg0->object_properties_bitfield |= 4;
                    } else {
                        arg0->object_properties_bitfield &= ~4;
                    }
                    break;
                case 0x1:                           /* switch 1 */
                    temp_s0_432 = var_s2_69->unk10;
                    if ((func_global_asm_8067AF44((Actor *) var_s2_69->unk8) != 0) && (D_global_asm_807FBB70.unk39 != 4)) {
                        M2C_FIELD((&D_global_asm_807FBB70 + (D_global_asm_807FBB70.unk39 * 0xC)), f32 *, 0x3C) = (f32) M2C_FIELD(temp_s0_432, f32 *, 0);
                        M2C_FIELD((&D_global_asm_807FBB70 + (D_global_asm_807FBB70.unk39 * 0xC)), f32 *, 0x40) = (f32) M2C_FIELD(temp_s0_432, f32 *, 4);
                        M2C_FIELD((&D_global_asm_807FBB70 + (D_global_asm_807FBB70.unk39 * 0xC)), f32 *, 0x44) = (f32) M2C_FIELD(temp_s0_432, f32 *, 8);
                        M2C_FIELD((&D_global_asm_807FBB70 + (D_global_asm_807FBB70.unk39 * 4)), s32 *, 0x6C) = (s32) M2C_FIELD(temp_s0_432, s32 *, 0xC);
                        D_global_asm_807FBB70.unk7C[D_global_asm_807FBB70.unk39] = (Actor *) var_s2_69->unk8;
                        M2C_FIELD((&D_global_asm_807FBB70 + D_global_asm_807FBB70.unk39), u8 *, 0x8C) = (u8) M2C_FIELD(temp_s0_432, u8 *, 0x10);
                        D_global_asm_807FBB70.unk39 += 1;
                        func_global_asm_80678F9C(arg0, var_s2_69->unk8);
                    }
                    break;
                case 0x20000:                       /* switch 1 */
                    temp_s0_484 = var_s2_69->unk10;
                    if (D_global_asm_807FBB70.unk1F8 != 4) {
                        memcpy(&D_global_asm_807FBB70 + (D_global_asm_807FBB70.unk1F8 << 6) + 0xF8, (void *) temp_s0_484, 0xCU);
                        memcpy(&D_global_asm_807FBB70 + (D_global_asm_807FBB70.unk1F8 << 6) + 0x104, temp_s0_484 + 0xC, 0x24U);
                        M2C_FIELD((&D_global_asm_807FBB70 + (D_global_asm_807FBB70.unk1F8 << 6)), s32 *, 0x128) = (s32) M2C_FIELD(temp_s0_484, s32 *, 0x30);
                        M2C_FIELD((&D_global_asm_807FBB70 + (D_global_asm_807FBB70.unk1F8 << 6)), s32 *, 0x12C) = (s32) M2C_FIELD(temp_s0_484, s32 *, 0x34);
                        M2C_FIELD((&D_global_asm_807FBB70 + (D_global_asm_807FBB70.unk1F8 << 6)), s32 *, 0x130) = (s32) M2C_FIELD(temp_s0_484, s32 *, 0x38);
                        M2C_FIELD((&D_global_asm_807FBB70 + (D_global_asm_807FBB70.unk1F8 << 6)), s32 *, 0x134) = (s32) var_s2_69->unk8;
                        D_global_asm_807FBB70.unk1F8 += 1;
                    }
                    break;
                case 0x10000:                       /* switch 1 */
                    temp_s0_523 = var_s2_69->unk10;
                    D_global_asm_807FBB70.unk91 = 1;
                    D_global_asm_807FBB70.unk92 = M2C_BITWISE(s16, M2C_FIELD(temp_s0_523, f32 *, 0));
                    D_global_asm_807FBB70.unk94 = M2C_FIELD(temp_s0_523, s16 *, 2);
                    memcpy(&D_global_asm_807FBC08, temp_s0_523 + 4, 0xCU);
                    memcpy(&D_global_asm_807FBC14, temp_s0_523 + 0x10, 0x24U);
                    D_global_asm_807FBB70.unkC8 = M2C_FIELD(temp_s0_523, s32 *, 0x34);
                    D_global_asm_807FBB70.unkCC = var_s2_69->unk8;
                    D_global_asm_807FBB70.unkD0 = M2C_FIELD(temp_s0_523, s32 *, 0x38);
                    D_global_asm_807FBB70.unkD4 = M2C_FIELD(temp_s0_523, s32 *, 0x3C);
                    break;
                case 0x40000:                       /* switch 1 */
                    temp_v0_550 = arg0->ledge_info_pointer;
                    if (temp_v0_550 != NULL) {
                        temp_v0_550->unk68 = M2C_FIELD(var_s2_69->unk10, f32 *, 0);
                    }
                    break;
                case 0x80000:                       /* switch 1 */
                    D_global_asm_807FBB70.unk38 = 1;
                    break;
                case 0x200000:                      /* switch 1 */
                    temp_v0_560 = var_s2_69->unk10;
                    D_global_asm_807FBB70.unkF0 = M2C_FIELD(temp_v0_560, f32 *, 0);
                    D_global_asm_807FBB70.unkF4 = M2C_FIELD(temp_v0_560, f32 *, 4);
                    break;
                case 0x400000:                      /* switch 1 */
                    temp_t7_568 = M2C_FIELD(var_s2_69, u8 *, 4);
                    var_f4_572 = (f32) temp_t7_568;
                    if ((s32) temp_t7_568 < 0) {
                        var_f4_572 += 4294967296.0f;
                    }
                    D_global_asm_807FBB70.unkE8 = var_f4_572;
                    D_global_asm_807FBB70.unkE5 = 1;
                    break;
                case 0x1000000:                     /* switch 1 */
                    if ((s32) D_global_asm_807FBB70.unk254 < 8) {
                        D_global_asm_807FBB70.unk258[D_global_asm_807FBB70.unk254] = (s32) M2C_FIELD(var_s2_69, u8 *, 4);
                        D_global_asm_807FBB70.unk278[D_global_asm_807FBB70.unk254] = (Struct807FBB70_unk278 *) var_s2_69->unk10;
                        D_global_asm_807FBB70.unk254 += 1;
                    }
                    break;
                case 0x800000:                      /* switch 1 */
                    temp_v0_599 = var_s2_69->unk10;
                    D_global_asm_807FBB70.unk4 = M2C_FIELD(temp_v0_599, f32 *, 0);
                    D_global_asm_807FBB70.unk8 = M2C_FIELD(temp_v0_599, f32 *, 4);
                    D_global_asm_807FBB70.unkC = M2C_FIELD(temp_v0_599, f32 *, 8);
                    D_global_asm_807FBB70.unk10 = M2C_FIELD(temp_v0_599, s16 *, 0xC);
                    D_global_asm_807FBB70.unk2 = 1;
                    D_global_asm_807FBB70.unk12 = M2C_FIELD(temp_v0_599, s16 *, 0xE);
                    D_global_asm_807FBB70.unk14 = M2C_FIELD(var_s2_69, u8 *, 4);
                    break;
                case 0x2000000:                     /* switch 1 */
                    D_global_asm_807FBB70.unk0 = 1;
                    D_global_asm_807FBB70.unk1 = M2C_FIELD(var_s2_69, u8 *, 4);
                    break;
                }
            }
            var_s2_69 = var_s2_69->unk14;
        } while (var_s2_69 != NULL);
    }
    if ((var_s7_64 != -1) && ((sp3E == 1) || (func_global_asm_80672328(arg0, sp4C, sp44) != 0))) {
        switch (sp40) {                             /* switch 3; irregular */
        case 16:                                    /* switch 3 */
            arg0->position.f[0] = sp4C;
            arg0->position.f[2] = sp44;
            return;
        case 32:                                    /* switch 3 */
            arg0->position.f[0] = sp4C;
            arg0->position.f[1] = sp48;
            arg0->position.f[2] = sp44;
            break;
        }
    }
}
#endif

extern u8 D_global_asm_807FBB85;

void func_global_asm_80679DC4(Actor *arg0, Actor *arg1, u8 arg2) {
    s32 sp3C;
    s32 var_a2;
    u16 pad;
    s32 var_v0;
    s32 temp;

    var_a2 = arg2;
    D_global_asm_807FBB85 = 1;
    if ((arg0 == gCurrentPlayer)) {
        if ((((character_change_array[extra_player_info_pointer->unk1A4].unk2C0 != 2)) || (arg1 == NULL) || !(arg1->interactable & 2))) {
            sp3C = 0x2E;
            var_a2 = TRUE;
            if (arg2) {
                sp3C = 0x30;
            }
            if ((arg1 != NULL) && (arg1->unk58 == ACTOR_PROJECTILE_SPIDER)) {
                func_global_asm_80686CF8(arg0);
                switch (arg1->control_state_progress) {
                    case 1:
                        var_a2 = FALSE;
                        extra_player_info_pointer->unk1F0 = extra_player_info_pointer->unk1F0 ^ 0x80;
                        break;
                    case 2:
                        sp3C = 0x27;
                        break;
                    case 3:
                        temp = func_global_asm_8071F758;
                        func_global_asm_807149FC(0xF0);
                        func_global_asm_807149B8(1);
                        func_global_asm_8071498C(temp);
                        func_global_asm_80714C08(&D_global_asm_80720E2C, 0.4f, arg0, 1, 2);
                        func_global_asm_807149FC(0xF0);
                        func_global_asm_807149B8(1);
                        func_global_asm_8071498C(temp);
                        func_global_asm_80714C08(&D_global_asm_80720E2C, 0.38f, arg0, 5, 2);
                        func_global_asm_807149FC(0xF0);
                        func_global_asm_807149B8(1);
                        func_global_asm_8071498C(temp);
                        func_global_asm_80714C08(&D_global_asm_80720E2C, 0.3f, arg0, 6, 2);
                        var_a2 = FALSE;
                        extra_player_info_pointer->unk1F0 |= 0x08000000;
                        break;
                }
                extra_player_info_pointer->unk200 = 0xF0;
            } else if ((arg1 != NULL) && ((((arg1->interactable & 1))) || (arg1->interactable & 4) || (arg1->interactable & 2))) {
                if (func_global_asm_80714608(0)) {
                    if (func_global_asm_806D0DE4(arg0, arg1)) {
                        sp3C = 0x31;
                    } else {
                        var_v0 = 1;
                        if (arg1->interactable & 4) {
                            var_v0 = 3;
                        }
                        if ((arg1->control_state != 0x28) && (var_v0 < 3)) {
                            sp3C = 0x2B;
                        } else {
                            sp3C = 0xE;
                        }
                    }
                }
            }
            if (var_a2 != 0) {
                setAction(sp3C, arg1, cc_player_index);
            }
        }
    }
}

typedef struct Struct8067A09C Struct8067A09C;

// TODO: Any overlap with existing structs?
struct Struct8067A09C {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    Struct8067A09C *unk14; // Doubly linked list
    Struct8067A09C *unk18; // Doubly linked list
};

Struct8067A09C *func_global_asm_8067A09C(Struct8067A09C *arg0) {
    s32 found;
    Struct8067A09C *temp;
    Struct8067A09C *current;
    Struct8067A09C *var_v1;

    var_v1 = arg0;
    if (arg0 != NULL) {
        current = arg0->unk14;
        while (current != NULL) {
            arg0 = current->unk18;
            found = FALSE;
            while (arg0 != NULL && !found) {
                if (current->unk0 >= arg0->unk0) {
                    found = TRUE;
                    current->unk18->unk14 = current->unk14;
                    if (current->unk14 != NULL) {
                        current->unk14->unk18 = current->unk18;
                    }
                    temp = arg0->unk14;
                    arg0->unk14 = current;
                    current->unk14 = temp;
                    if (current->unk14 != NULL) {
                        current->unk14->unk18 = current;
                    }
                    current->unk18 = arg0;
                }
                arg0 = arg0->unk18;
            }
            if (found == FALSE) {
                current->unk18->unk14 = current->unk14;
                if (current->unk14 != NULL) {
                    current->unk14->unk18 = current->unk18;
                }
                current->unk18 = NULL;
                current->unk14 = var_v1;
                var_v1->unk18 = current;
                var_v1 = current;
            }
            current = current->unk14;
        }
    }
    return var_v1;
}

void func_global_asm_8067A170(Actor* arg0, u8 arg1) {
    s32 i;

    for (i = 0; i < D_global_asm_807FBB70.unk201; i++) {
        if (arg1 == D_global_asm_807FBB70.unk244[i] && arg0 == D_global_asm_807FBB70.unk204[i]) {
            D_global_asm_807FBB70.unk244[i] = 0;
        }
    }
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_8067A1DC
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_7CA80/func_global_asm_8067A1DC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_global_asm_8066A75C(Actor *, s32, void *, s32, void *); /* extern */
s32 func_global_asm_80674B90(Actor *, Actor *, f32 *, f32 *); /* extern */
M2C_UNK func_global_asm_806776A0(Actor *, s32, M2C_UNK *, M2C_UNK *, s32, s32, s32, s32); /* extern */
extern M2C_UNK D_global_asm_807FBC08;
extern M2C_UNK D_global_asm_807FBC14;
extern M2C_UNK D_global_asm_807FBC68;
extern M2C_UNK D_global_asm_807FBC74;

void func_global_asm_8067A1DC(Actor *arg0) {
    f32 sp68;
    f32 sp64;
    f32 sp5C;
    f32 sp58;
    GlobalASMStruct35 *var_s0_319;
    GlobalASMStruct35 *var_s6_263;
    GlobalASMStruct35 *var_s6_42;
    M2C_UNK *var_s1_324;
    M2C_UNK *var_s3_323;
    s32 var_s2_40;
    u8 temp_v0_46;
    void *temp_s0_275;

    var_s2_40 = 0;
    if ((s32) D_global_asm_807FBB70.unk201 > 0) {
        var_s6_42 = &D_global_asm_807FBB70;
        do {
            temp_v0_46 = var_s6_42->unk244[0];
            switch (temp_v0_46) {
            case 1:
                if (func_global_asm_80674B90(arg0, D_global_asm_807FBB70.unk204[var_s2_40], &sp68, &sp64) != 0) {
                    func_global_asm_8067A69C(arg0, D_global_asm_807FBB70.unk204[var_s2_40], sp68, sp64, 0U, 1U);
                }
                break;
            case 2:
                func_global_asm_80674B90(arg0, D_global_asm_807FBB70.unk204[var_s2_40], &sp5C, &sp58);
                break;
            case 4:
                func_global_asm_80679200(D_global_asm_807FBB70.unk204[var_s2_40], arg0, 2, 1U, 0, NULL);
                break;
            case 3:
                func_global_asm_80679200(D_global_asm_807FBB70.unk204[var_s2_40], arg0, 2, 0U, 0, NULL);
                break;
            case 8:
                func_global_asm_80679200(D_global_asm_807FBB70.unk204[var_s2_40], arg0, 2, 2U, 0, NULL);
                break;
            case 10:
                func_global_asm_80679200(D_global_asm_807FBB70.unk204[var_s2_40], arg0, 2, 3U, 0, NULL);
                break;
            case 13:
                func_global_asm_80679200(D_global_asm_807FBB70.unk204[var_s2_40], arg0, 2, 6U, 0, NULL);
                break;
            case 11:
                func_global_asm_80679200(D_global_asm_807FBB70.unk204[var_s2_40], arg0, 2, 4U, 0, NULL);
                break;
            case 12:
                func_global_asm_80679200(D_global_asm_807FBB70.unk204[var_s2_40], arg0, 2, 5U, 0, NULL);
                break;
            case 6:
            case 7:
                if (temp_v0_46 == 6) {
                    func_global_asm_80679200(D_global_asm_807FBB70.unk204[var_s2_40], arg0, 0x40, 0U, 0, NULL);
                }
                func_global_asm_8067A70C(arg0, D_global_asm_807FBB70.unk204[var_s2_40], arg0->position.f[0], arg0->position.f[1], arg0->position.f[2], 2U, 1U);
                func_global_asm_80679200(D_global_asm_807FBB70.unk204[var_s2_40], arg0, 0x80, 0U, 0, NULL);
                func_global_asm_806CF42C(arg0);
                break;
            case 5:
                func_global_asm_80679200(D_global_asm_807FBB70.unk204[var_s2_40], arg0, 8, 0U, 0, NULL);
                break;
            case 15:
                func_global_asm_80679200(D_global_asm_807FBB70.unk204[var_s2_40], arg0, 4, 0U, 0, NULL);
                break;
            case 9:
                func_global_asm_80679200(D_global_asm_807FBB70.unk204[var_s2_40], arg0, 0x1000, 0U, 0, NULL);
                break;
            case 14:
                func_global_asm_80679200(D_global_asm_807FBB70.unk204[var_s2_40], arg0, 0x02000000, 0U, 0, NULL);
                break;
            }
            var_s2_40 += 1;
            var_s6_42 += 1;
        } while (var_s2_40 < (s32) D_global_asm_807FBB70.unk201);
        var_s2_40 = 0;
    }
    if ((D_global_asm_807FBB70.unk39 != 0) && ((s32) D_global_asm_807FBB70.unk39 > 0)) {
        var_s6_263 = &D_global_asm_807FBB70;
        do {
            if (M2C_FIELD(var_s6_263, u8 *, 0x8C) == 0) {
                temp_s0_275 = &D_global_asm_807FBB70 + (var_s2_40 * 0xC);
                func_global_asm_8066A75C(arg0, M2C_FIELD((&D_global_asm_807FBB70 + (var_s2_40 * 4)), s32 *, 0x6C), temp_s0_275 + 0x3C, M2C_FIELD(temp_s0_275, s32 *, 0x40), temp_s0_275 + 0x44);
                func_global_asm_8067A69C(arg0, D_global_asm_807FBB70.unk7C[var_s2_40], M2C_FIELD(temp_s0_275, f32 *, 0x3C), M2C_FIELD(temp_s0_275, f32 *, 0x44), 1U, 1U);
            }
            var_s2_40 += 1;
            var_s6_263 += 1;
        } while (var_s2_40 < (s32) D_global_asm_807FBB70.unk39);
        var_s2_40 = 0;
    }
    if (D_global_asm_807FBB70.unk91 != 0) {
        func_global_asm_806776A0(arg0, D_global_asm_807FBB70.unkCC, &D_global_asm_807FBC08, &D_global_asm_807FBC14, D_global_asm_807FBB70.unkC8, D_global_asm_807FBB70.unkD0, D_global_asm_807FBB70.unkD4, 1);
    }
    var_s0_319 = &D_global_asm_807FBB70;
    if (D_global_asm_807FBB70.unk1F8 > 0) {
        var_s3_323 = &D_global_asm_807FBC74;
        var_s1_324 = &D_global_asm_807FBC68;
        do {
            func_global_asm_806776A0(arg0, M2C_FIELD(var_s0_319, s32 *, 0x134), var_s1_324, var_s3_323, M2C_FIELD(var_s0_319, s32 *, 0x128), M2C_FIELD(var_s0_319, s32 *, 0x12C), M2C_FIELD(var_s0_319, s32 *, 0x130), 0);
            var_s2_40 += 1;
            var_s0_319 += 0x40;
            var_s1_324 += 0x40;
            var_s3_323 += 0x40;
        } while (var_s2_40 < D_global_asm_807FBB70.unk1F8);
    }
}
#endif

// TODO: What type is this actually?
typedef struct {
    f32 unk0;
    f32 unk4;
    u8 unk8;
    u8 unk9;
    s16 unkA;
} GlobalASMStruct38;

// TODO: What type is this actually?
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u8  unkC;
    u8  unkD;
} GlobalASMStruct26;

// TODO: What type is this actually?
typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    s16 unk8;
    s16 unkA;
} GlobalASMStruct27;

// TODO: What type is this actually?
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
} GlobalASMStruct28;

// TODO: What type is this actually?
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xC - 0x4];
    s32 unkC;
    s32 unk10;
    u8 pad14[0x30 - 0x14];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} GlobalASMStruct29;

// TODO: What type is this actually?
typedef struct {
    s32 unk0;
} GlobalASMStruct30;

// TODO: Position?
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} GlobalASMStruct31;

// TODO: What type is this actually?
typedef struct {
    f32 unk0;
    f32 unk4;
} GlobalASMStruct32;

// TODO: What type is this actually?
typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    s16 unk8;
} GlobalASMStruct33;

// TODO: What type is this actually?
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s16 unkC;
    s16 unkE;
} GlobalASMStruct34;

void func_global_asm_8067A69C(Actor *arg0, Actor *arg1, f32 arg2, f32 arg3, u8 arg4, u8 arg5) {
    GlobalASMStruct38 *temp_v0 = malloc(sizeof(GlobalASMStruct38));
    temp_v0->unk0 = arg2;
    temp_v0->unk4 = arg3;
    temp_v0->unk8 = arg4;
    temp_v0->unk9 = arg5;
    func_global_asm_80679200(arg1, arg0, 0x10, 0, 1, temp_v0);
}

void func_global_asm_8067A70C(Actor *arg0, Actor *arg1, f32 arg2, f32 arg3, f32 arg4, u8 arg5, u8 arg6) {
    GlobalASMStruct26 *temp_v0 = malloc(0x10);
    temp_v0->unk0 = arg2;
    temp_v0->unk4 = arg3;
    temp_v0->unk8 = arg4;
    temp_v0->unkC = arg5;
    temp_v0->unkD = arg6;
    func_global_asm_80679200(arg1, arg0, 0x20, 0, 1, temp_v0);
}

void func_global_asm_8067A784(Actor *arg0, Actor *arg1, s16 arg2, f32 arg3, s16 arg4) {
    GlobalASMStruct27 *temp_v0;

    temp_v0 = malloc(sizeof(GlobalASMStruct27));
    temp_v0->unk0 = arg2;
    temp_v0->unk4 = arg3;
    temp_v0->unk8 = arg4;
    func_global_asm_80679200(arg1, arg0, 0x4000, 0, 1, temp_v0);
}

void func_global_asm_8067A7EC(Actor *arg0, Actor *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, u8 arg6) {
    GlobalASMStruct28 *temp_v0;

    temp_v0 = malloc(sizeof(GlobalASMStruct28));
    temp_v0->unk0 = arg2;
    temp_v0->unk4 = arg3;
    temp_v0->unk8 = arg4;
    temp_v0->unkC = arg5;
    temp_v0->unk10 = arg6;
    func_global_asm_80679200(arg1, arg0, 1, 0, 1, temp_v0);
}

void func_global_asm_8067A864(Actor *arg0, Actor *arg1, s16 arg2, s16 arg3, void *arg4, void *arg5, s32 arg6, s32 arg7, s32 arg8) {
    GlobalASMStruct29 *temp_v0;

    temp_v0 = malloc(0x40);
    temp_v0->unk0 = arg2;
    temp_v0->unk2 = arg3;
    memcpy(&temp_v0->pad4, arg4, 0xC);
    memcpy(&temp_v0->unk10, arg5, 0x24);
    temp_v0->unk34 = arg6;
    temp_v0->unk38 = arg7;
    temp_v0->unk3C = arg8;
    func_global_asm_80679200(arg1, arg0, 0x10000, 0, 1, temp_v0);
}

void func_global_asm_8067A908(Actor *arg0, Actor *arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, s32 arg6) {
    GlobalASMStruct29 *temp_v0; // TODO: What type is this actually? It's probably not the same struct as above since there's 0x40 vs 0x3C in the malloc call

    temp_v0 = malloc(0x3C);
    memcpy(&temp_v0->unk0, arg2, 0xC);
    memcpy(&temp_v0->unkC, arg3, 0x24);
    temp_v0->unk30 = arg4;
    temp_v0->unk34 = arg5;
    temp_v0->unk38 = arg6;
    func_global_asm_80679200(arg1, arg0, 0x20000, 0, 1, temp_v0);
}

void func_global_asm_8067A99C(Actor *arg0, Actor *arg1, s32 arg2) {
    GlobalASMStruct30 *temp_v0; // TODO: What type is this actually?

    temp_v0 = malloc(4);
    temp_v0->unk0 = arg2;
    func_global_asm_80679200(arg1, arg0, 0x40000, 0, 1, temp_v0);
}

void func_global_asm_8067A9F0(Actor *arg0, Actor *arg1, f32 arg2, f32 arg3, f32 arg4) {
    GlobalASMStruct31 *temp_v0;

    temp_v0 = malloc(sizeof(GlobalASMStruct31));
    temp_v0->unk0 = arg2;
    temp_v0->unk4 = arg3;
    temp_v0->unk8 = arg4;
    func_global_asm_80679200(arg1, arg0, 0x100000, 0, 1, temp_v0);
}

void func_global_asm_8067AA58(Actor *arg0, Actor *arg1, f32 arg2, f32 arg3) {
    GlobalASMStruct32 *temp_v0;

    temp_v0 = malloc(sizeof(GlobalASMStruct32));
    temp_v0->unk0 = arg2;
    temp_v0->unk4 = arg3;
    func_global_asm_80679200(arg1, arg0, 0x200000, 0, 1, temp_v0);
}

void func_global_asm_8067AAB8(Actor* arg0, Actor *arg1, s16 arg2, f32 arg3, s16 arg4) {
    GlobalASMStruct33 *temp_v0;

    temp_v0 = malloc(sizeof(GlobalASMStruct33));
    temp_v0->unk4 = arg3;
    temp_v0->unk8 = arg4;
    temp_v0->unk0 = arg2;
    func_global_asm_80679200(arg1, arg0, 0x400, 0, 1, temp_v0);
}

void func_global_asm_8067AB20(Actor *arg0, Actor *arg1, s32 arg2, u8 arg3, void *arg4, u8 arg5) {
    void *sp2C;

    sp2C = malloc(8);
    memcpy(sp2C, arg4, 8);
    if (arg5 == 0) {
        func_global_asm_80679200(arg1, arg0, arg2, arg3, 1, sp2C);
        return;
    }
    func_global_asm_80679290(arg1, arg0, arg2, arg3, 1, sp2C, 1);
}

void func_global_asm_8067ABC0(Actor *arg0, Actor *arg1, u8 arg2, s16 arg3, s16 arg4, f32 arg5, f32 arg6, f32 arg7) {
    GlobalASMStruct34 *temp_v0;

    temp_v0 = malloc(sizeof(GlobalASMStruct34));
    temp_v0->unk0 = arg5;
    temp_v0->unk4 = arg6;
    temp_v0->unk8 = arg7;
    temp_v0->unkC = arg3;
    temp_v0->unkE = arg4;
    func_global_asm_80679200(arg1, arg0, 0x800000, arg2, 1, temp_v0);
}

void func_global_asm_8067AC38(void) {
    D_global_asm_807FBB70.unkE5 = 0;
    D_global_asm_807FBB70.unk15 = 0;
    D_global_asm_807FBB70.unk16 = 0;
    D_global_asm_807FBB70.unk17 = 0;
    D_global_asm_807FBB70.unk18 = 0;
    D_global_asm_807FBB70.unk19 = 0;
    D_global_asm_807FBB70.unk1B = 0;
    D_global_asm_807FBB70.unk1A = 0;
    D_global_asm_807FBB70.unk1C = 0;
    D_global_asm_807FBB70.unk24 = 0;
    D_global_asm_807FBB70.unk25 = 0;
    D_global_asm_807FBB70.unk2C = 0;
    D_global_asm_807FBB70.unk38 = 0;
    D_global_asm_807FBB70.unkE4 = 0;
    D_global_asm_807FBB70.unk90 = 0;
    D_global_asm_807FBB70.unk39 = 0;
    D_global_asm_807FBB70.unk91 = 0;
    D_global_asm_807FBB70.unk1F8 = 0;
    D_global_asm_807FBB70.unk1FC = 0;
    D_global_asm_807FBB70.unk200 = 0;
    D_global_asm_807FBB70.unk201 = 0;
    D_global_asm_807FBB70.unk254 = 0;
    D_global_asm_807FBB70.unk2 = 0;
    D_global_asm_807FBB70.unk0 = 0;
    D_global_asm_807FBB70.unkE8 = 0.0f;
    D_global_asm_807FBB70.unkF0 = 0.0f;
    D_global_asm_807FBB70.unkF4 = 0.0f;
}

void func_global_asm_8067ACB4(Actor *arg0) {
    arg0->unk6C = arg0->unk6A;
}

u16 func_global_asm_8067ACC0(u16 index) {
    return D_global_asm_8074D624[index];
}

s32 func_global_asm_8067ACDC(Actor *arg0, u16 arg1, s32 (*arg2)(Actor *)) {
    Actor *temp_a0;
    s32 i;
    u16 count = 0;
    for (i = 0; i < D_global_asm_807FBB34; i++) {
        temp_a0 = D_global_asm_807FB930[i].unk0;
        if ((arg0 == temp_a0->unk11C) && (temp_a0->interactable == arg1) && ((arg2 == NULL) || (arg2(temp_a0) != 0))) {
            count++;
        }
    }
    return count;
}

Actor *func_global_asm_8067ADB4(u16 arg0) {
    s32 i;
    Actor *temp;
    for (i = 0; i < D_global_asm_807FBB34; i++) {
        temp = D_global_asm_807FB930[i].unk0;
        if (temp->unk58 == arg0) {
            return temp;
        }
    }
    return NULL;
}

s32 func_global_asm_8067AE0C(Actor *arg0) {
    s32 i;
    Actor *temp;

    i = 0;
    while (i < D_global_asm_807FBB34) {
        temp = D_global_asm_807FB930[i].unk0;
        if (arg0 == temp) {
            return TRUE;
        }
        i++;
    }
    return FALSE;
}

void func_global_asm_8067AE58(void) { // clearActorList()
    s32 i;
    for (i = 0; i < 256; i++) {
        actor_list[i] = -1;
    }
    actor_count = 0;
}

void func_global_asm_8067AE90(Actor *arg0) { // addActorToList()
    if (actor_count < 256) {
        actor_list[actor_count] = arg0;
        actor_count++;
    } else {
        raiseException(0x13, arg0->unk58, 0, 0);
    }
    func_global_asm_8067B01C();
}

void func_global_asm_8067AEFC(Actor *arg0) {
    s16 temp_v0;

    temp_v0 = func_global_asm_8067AF74(arg0);
    if (temp_v0 != -1) {
        actor_list[temp_v0] = -1;
        func_global_asm_8067B01C();
    }
}

s32 func_global_asm_8067AF44(Actor *arg0) {
    if (func_global_asm_8067AF74(arg0) != -1) {
        return TRUE;
    }
    return FALSE;
}

s16 func_global_asm_8067AF74(Actor *arg0) {
    s16 earlyIndex;
    s16 lateIndex;
    s16 combinedIndex;

    earlyIndex = 0;
    lateIndex = actor_count - 1;
    if (actor_count == 0) {
        return -1;
    }
    combinedIndex = lateIndex;
    if (-1 < lateIndex) {
        while (TRUE) {
            combinedIndex = earlyIndex + lateIndex >> 1;
            if (arg0 == actor_list[combinedIndex]) {
                return combinedIndex;
            }
            if (arg0 < actor_list[combinedIndex]) {
                lateIndex = combinedIndex - 1;
            } else {
                earlyIndex = combinedIndex + 1;
            }
            if (lateIndex < earlyIndex) {
                break;
            }
        }
    }
    return -1;
}

void func_global_asm_8067B01C(void) {
    Actor *temp_a1;
    s16 i;
    s16 newSlot;
    s32 phi_v0;

    phi_v0 = FALSE;
    for (i = 1; i < actor_count; i++) {
        temp_a1 = actor_list[i];
        newSlot = i;
        while ((u32) temp_a1 < (u32) actor_list[newSlot - 1]) {
            actor_list[newSlot] = actor_list[newSlot - 1];
            newSlot--;
        }
        actor_list[newSlot] = temp_a1;
    }

    actor_count = 0;
    while (!phi_v0) {
        if ((s32)actor_list[actor_count] == -1) {
            phi_v0 = TRUE;
        } else {
            actor_count++;
        }
    }
}

extern u16 D_global_asm_807ECDF0; // Button input bitfield

extern const Struct8075C410 D_global_asm_8075C410[];

void func_global_asm_8067B100(Actor *player) {
    u8 character;
    extra_player_info_pointer = player->PaaD;
    cc_player_index = extra_player_info_pointer->unk1A4;
    character = current_character_index[cc_player_index];
    gCurrentPlayer = character_change_array[cc_player_index].playerPointer;
    D_global_asm_807FD568 = &D_global_asm_807FC950[cc_player_index].character_progress[character];
    D_global_asm_807ECDEC = character_change_array[cc_player_index].unk294;
    D_global_asm_807ECDF0 = character_change_array[cc_player_index].new_controller_inputs->button;
    D_global_asm_807FD584 = D_global_asm_8075C410[character].unk4;
    character_change_array[cc_player_index].unk2C1 = 0;
}

u8 func_global_asm_8067B1E0(Actor *arg0) {
    s32 i;
    for (i = 0; i < cc_number_of_players; i++) {
        if (character_change_array[i].does_player_exist && (arg0 == character_change_array[i].playerPointer)) {
            return i;
        }
    }
    return 0;
}

void moveAndScaleActorToAnother(Actor *destination, Actor *source, f32 scale) {
    destination->x_position = source->x_position;
    destination->y_position = source->y_position;
    destination->z_position = source->z_position;
    destination->y_rotation = source->y_rotation;
    if (destination->animation_state) {
        destination->animation_state->scale_x = scale;
        destination->animation_state->scale_y = scale;
        destination->animation_state->scale_z = scale;
    }
}

void func_global_asm_8067B280(void) {

}

void func_global_asm_8067B288(void) {

}

void func_global_asm_8067B290(void) {

}

void func_global_asm_8067B298(void) {

}

void func_global_asm_8067B2A0(void) {

}

void func_global_asm_8067B2A8(void) {

}

void func_global_asm_8067B2B0(s32 arg0) {

}

void func_global_asm_8067B2B8(s32 arg0) {

}

s32 func_global_asm_8067B2C0(s32 arg0) {
    gLastSpawnedActor->noclip_byte = 1;
    return 1;
}

// TODO: arg0 is probably not an actor spawner, it just so happened to have a u16 at unk2 for the match
s32 func_global_asm_8067B2DC(ActorSpawner *arg0) {
    if (func_global_asm_806134B4(gLastSpawnedActor, arg0->unk2, arg0)) {
        gLastSpawnedActor->ledge_info_pointer = func_global_asm_80665F24(gLastSpawnedActor);
        gLastSpawnedActor->unk15E = gLastSpawnedActor->ledge_info_pointer->unkC * 0.15 * 0.5;
        return TRUE;
    }
    return FALSE;
}

s32 func_global_asm_8067B3F4(s32 arg0) {
    gLastSpawnedActor->ledge_info_pointer = func_global_asm_80665F24(gLastSpawnedActor);
    return 1;
}

s32 func_global_asm_8067B42C(s32 arg0) {
    gLastSpawnedActor->object_properties_bitfield |= 0x2000;
    return 1;
}
