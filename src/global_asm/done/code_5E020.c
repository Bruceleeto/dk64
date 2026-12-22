#include "common.h"

typedef struct global_asm_struct_78 {
    s32 unk0;
    s32 unk4; // Index into prop array?
    struct global_asm_struct_78 *unk8; // Linked list?
} global_asm_struct_78;

extern global_asm_struct_78 *D_global_asm_807F7370[100];

void hashTableInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_global_asm_807F7370); i++) {
        D_global_asm_807F7370[i] = NULL;
    }
}

void hashTableClear(void) {
    s32 i;
    global_asm_struct_78 *current;
    global_asm_struct_78 *next;

    for (i = 0; i < ARRAY_COUNT(D_global_asm_807F7370); i++) {
        current = D_global_asm_807F7370[i];
        while (current) {
            next = current->unk8;
            free(current);
            current = next;
        }
    }
    hashTableInit();
}

void hashTableInsert(s32 arg0, s32 arg1) {
    global_asm_struct_78 *temp_v0;
    global_asm_struct_78 *var_a1;
    global_asm_struct_78 *var_v1;

    var_a1 = (global_asm_struct_78 *)&D_global_asm_807F7370[hashTableHashKey(arg0)];
    var_v1 = (global_asm_struct_78 *)var_a1->unk0;
    while ((var_v1 != NULL) && (arg0 != var_v1->unk0)) {
        var_a1 = (global_asm_struct_78 *)&var_v1->unk8;
        var_v1 = var_v1->unk8;
    }
    if (var_v1 == NULL) {
        temp_v0 = malloc(sizeof(global_asm_struct_78));
        var_a1->unk0 = (s32)temp_v0;
        temp_v0->unk0 = arg0;
        temp_v0->unk4 = arg1;
        temp_v0->unk8 = 0;
        return;
    }
    var_v1->unk4 = arg1;
}

// Returns an index into prop array
s32 hashTableLookup(s32 arg0) {
    global_asm_struct_78 *phi_v1;

    phi_v1 = D_global_asm_807F7370[hashTableHashKey(arg0)];
    while (phi_v1) {
        if (arg0 == phi_v1->unk0) {
            return phi_v1->unk4;
        }
        phi_v1 = phi_v1->unk8;
    }
    return -1;
}

void hashTableRemove(s32 arg0) {
    // TODO: Clean up these temp variables
    // Probably don't need so much indirection
    global_asm_struct_78 **temp_v1;
    global_asm_struct_78 *phi_a0;
    global_asm_struct_78 **phi_v1;

    temp_v1 = &D_global_asm_807F7370[hashTableHashKey(arg0)];
    phi_a0 = *temp_v1;
    phi_v1 = temp_v1;
    while (phi_a0 && arg0 != phi_a0->unk0) {
        phi_v1 = &phi_a0->unk8;
        phi_a0 = phi_a0->unk8;
    }
    if (phi_a0) {
        *phi_v1 = phi_a0->unk8;
        free(phi_a0);
    }
}

s32 hashTableHashKey(s32 arg0) {
    // Yes the ternary is required
    // ABS macro doesn't match
    return (arg0 > 0 ? arg0 : -arg0) % 100; //maybe should be `ARRAY_COUNT(D_global_asm_807F7370)` instead of 100?
}

void hashTableTraverse(void) {
    global_asm_struct_78 *var_v0;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_global_asm_807F7370); i++) {
        var_v0 = (global_asm_struct_78 *)&D_global_asm_807F7370[i]->unk0;
        while (var_v0 != NULL) {
            var_v0 = var_v0->unk8;
        }
    }
}

// Did they literally make the same function twice?
void hashTableTraverseDuplicate(void) {
    global_asm_struct_78 *var_v0;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_global_asm_807F7370); i++) {
        var_v0 = (global_asm_struct_78 *)&D_global_asm_807F7370[i]->unk0;
        while (var_v0 != NULL) {
            var_v0 = var_v0->unk8;
        }
    }
}
