#include "common.h"


void actorStubCBEA0_00(void) {

}

void actorStubCBEA0_01(void) {

}

void actorStubCBEA0_02(void) {

}

void actorStubCBEA0_03(void) {

}

void actorStubCBEA0_04(void) {

}

void actorStubCBEA0_05(void) {

}

void actorStubCBEA0_06(void) {

}

void actorStubCBEA0_07(void) {

}

void actorStubCBEA0_08(void) {

}

void actorStubCBEA0_09(void) {

}

void actorStubCBEA0_10(void) {

}

void actorStubCBEA0_11(void) {

}

void actorStubCBEA0_12(void) {

}

void actorStubCBEA0_13(void) {

}

void actorStubCBEA0_14(void) {

}

void actorStubCBEA0_15(void) {

}

void actorStubCBEA0_16(void) {

}

void actorStubCBEA0_17(void) {

}

void actorStubCBEA0_18(void) {

}

void actorStubCBEA0_19(void) {

}

void actorStubCBEA0_20(void) {

}

void actorStubCBEA0_21(void) {

}

void actorStubCBEA0_22(void) {

}

void actorStubCBEA0_23(void) {

}

void actorStubCBEA0_24(void) {

}

void actorStubCBEA0_25(void) {

}

// float, regalloc, should be permutable
// https://decomp.me/scratch/poTWc

typedef struct {
    s16 duration;
    s16 cooldown;
    s8 squish_from;
    s8 text_count;
} EndSequenceCardStruct;

extern EndSequenceCardStruct D_global_asm_807506D0[];
extern s8 D_global_asm_80750754;
extern s16 D_global_asm_80750758;
extern f32 D_global_asm_8075075C[][2];

extern s16 D_global_asm_807FC8E0;
extern s16 D_global_asm_807FC8E2;
extern s16 D_global_asm_807FC8E4;
extern f32 D_global_asm_807FC8E8;
extern f32 D_global_asm_807FC8EC;
extern u8 *D_global_asm_807FC8F0;

Gfx *renderBannerText(Gfx *dl, Actor *arg1);

void bannerTextUpdate(void) {
    s32 temp1;
    f32 temp_f0;
    s32 temp;
    s32 var_v1;

    if (ACTOR_UNINITIALIZED(gCurrentActorPointer)) {
        D_global_asm_807FC8F0 = getPointerTableFile(TABLE_19_UNKNOWN, 7, 1, 1);
        D_global_asm_807FC8E0 = 0;
        var_v1 = 0;
        while (D_global_asm_807FC8F0[var_v1] != 0x2A) {
            if (D_global_asm_807FC8F0[var_v1] == 0xA) {
                D_global_asm_807FC8F0[var_v1] = 0;
                D_global_asm_807FC8E0 += 1;
            }
            var_v1 += 1;
        }
        if (D_global_asm_80750754 == -2) {
            D_global_asm_807FC8E4 = 800;
            D_global_asm_80750754 = -1;
            D_global_asm_807FC8E2 = 0;
            D_global_asm_807FC8E8 = 0;
        } else if (D_global_asm_80750754 == -1) {
            D_global_asm_807FC8E4 = 60;
            D_global_asm_807FC8E2 = 0;
            D_global_asm_807FC8E8 = 0;
        }
    }
    if (D_global_asm_807FC8E2 > 0) {
        D_global_asm_807FC8E2 -= 1;
    }
    if (D_global_asm_807FC8E2 == 0) {
        D_global_asm_807FC8E2 = 0;
        D_global_asm_807FC8E4 -= 1;
        if (D_global_asm_807FC8E4 <= 0) {
            if (D_global_asm_80750754 >= 0) {
                D_global_asm_80750758 += D_global_asm_807506D0[D_global_asm_80750754].text_count;
            }
            if (D_global_asm_80750758 >= D_global_asm_807FC8E0) {
                D_global_asm_80750758 = 0;
            }
            D_global_asm_80750754 += 1;
            D_global_asm_807FC8E2 = D_global_asm_807506D0[D_global_asm_80750754].duration;
            D_global_asm_807FC8E4 = D_global_asm_807506D0[D_global_asm_80750754].cooldown;
        }
    }
    if (D_global_asm_807FC8E2 < 0xB) {
        D_global_asm_807FC8E8 -= 0.1f;
        if (D_global_asm_807FC8E8 < 0.0f) {
            D_global_asm_807FC8E8 = 0.0f;
        }
        D_global_asm_807FC8EC = 1;
    } else {
        temp = D_global_asm_807506D0[D_global_asm_80750754].duration - D_global_asm_807FC8E2;
        temp1 = temp & 1;
        temp >>= 1;
        if (temp < 0x16) {
            if ((!gCurrentActorPointer->object_properties_bitfield) && (!gCurrentActorPointer->object_properties_bitfield)) {
            }
            temp_f0 = temp1;
            temp_f0 /= 2.0;
            temp1 = temp;
            D_global_asm_807FC8E8 = D_global_asm_8075075C[temp][0] + ((D_global_asm_8075075C[temp1][2] - D_global_asm_8075075C[temp][0]) * temp_f0);
            D_global_asm_807FC8EC = D_global_asm_8075075C[temp][1] + ((D_global_asm_8075075C[temp][3] - D_global_asm_8075075C[temp][1]) * temp_f0);
        } else {
            D_global_asm_807FC8E8 = 1.0f;
            D_global_asm_807FC8EC = 1.0f;
        }
    }
    addActorToTextOverlayRenderArray(renderBannerText, gCurrentActorPointer, 3);
}

typedef struct struct80750814 {
    u8 data[4];
} struct80750814;

extern struct80750814 D_global_asm_80750814;
extern f32 D_global_asm_80750818[];
extern f32 D_global_asm_80750828[];

extern Mtx D_20000C0;

Gfx *renderBannerText(Gfx *dl, Actor *arg1) {
    s16 i;
    s16 y;
    u8 *str;
    f32 var_f12;
    f32 var_f2;
    f32 var_f0;
    f32 sp108;
    struct80750814 sp104;
    f32 spC4[4][4];
    f32 sp84[4][4];
    Mtx *temp_v0_2;
    s16 var_v1;
    s16 temp_a2;

    sp104 = D_global_asm_80750814;
    if (D_global_asm_80750754 < 0) {
        return dl;
    }
    i = D_global_asm_807506D0[D_global_asm_80750754].squish_from;

    var_v1 = (((D_global_asm_807FC8E8 - 0.5) * D_global_asm_80750818[i]) + (D_global_asm_80750828[i] * D_global_asm_807FC8EC));
    if (var_v1 < 0) {
        var_v1 = 0;
    }
    sp104.data[i] = var_v1;
    viewportSetMargins(sp104.data[1], sp104.data[3], sp104.data[0], sp104.data[2]);

    if (D_global_asm_807FC8E8 == 0.0f) {
        return dl;
    }
    temp_v0_2 = malloc(sizeof(Mtx));
    heapFreeDeferred(temp_v0_2);
    gDPPipeSync(dl++);
    gSPDisplayList(dl++, &D_1000118);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gDPSetRenderMode(dl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPSetCombineMode(dl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gSPMatrix(dl++, &D_20000C0, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(dl++, temp_v0_2, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    var_f2 = 1.0f;
    var_f12 = 1.0f;

    if (i & 1) {
        // left/right
        var_f2 = D_global_asm_807FC8EC;
    } else {
        // top/bottom
        var_f12 = D_global_asm_807FC8EC;
    }
    guScaleF(spC4, var_f2 * 0.55, var_f12 * 0.55, 1.f);
    switch (i) {
        case 0:
            // Top
            var_f0 = 160.0f;
            sp108 = (D_global_asm_80750818[i] * D_global_asm_807FC8E8) + -55.0;
            break;
        case 2:
            // Bottom
            var_f0 = 160.0f;
            sp108 = 265.0 - (D_global_asm_80750818[i] * D_global_asm_807FC8E8);
            break;
        case 1:
            // Left
            var_f0 = (D_global_asm_80750818[i] * D_global_asm_807FC8E8) + -70.0;
            var_f0 += 8.0;
            sp108 = 120.0f;
            break;
        case 3:
            // Right
            var_f0 = 390.0 - (D_global_asm_80750818[i] * D_global_asm_807FC8E8);
            var_f0 -= 8.0;
            sp108 = 120.0f;
            break;
    }
    guTranslateF(sp84, var_f0 * 4.0, sp108 * 4.0, 0.0f);
    guMtxCatF(spC4, sp84, spC4);
    guMtxF2L(spC4, temp_v0_2);
    str = D_global_asm_807FC8F0;
    for (i = 0; i < D_global_asm_80750758; str++) {
        if (*str == '\0') {
            i++;
        }
    }
    y = -D_global_asm_807506D0[D_global_asm_80750754].text_count * 35;
    for (i = 0; i < D_global_asm_807506D0[D_global_asm_80750754].text_count; str++, i++) {
        temp_a2 = getCenterOfString(1, str) * 2;
        dl = printStyledText(dl, 1, -temp_a2, y, str, 0);
        y += 0x60;
        while (*str) {
            str++;
        }
    }
    gSPPopMatrix(dl++, G_MTX_MODELVIEW);
    gDPPipeSync(dl++);
    return dl;
}
