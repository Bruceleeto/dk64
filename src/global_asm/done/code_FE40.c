#include "common.h"
void func_dk64_boot_800024E0(u8 **arg0, s32 *arg1, void *arg2);
void func_dk64_boot_80002790(void *inBuf, void *outBuf, void *window, s32 windowBits);

extern void *D_global_asm_807ECE18;
extern s8 D_global_asm_80746834;
extern OSIoMesg D_global_asm_807ECE00;
extern OSMesgQueue D_global_asm_807655F0;

void dmaReadAssetDecompress(u32 arg0, u8 *arg1, s32 *arg2, u8 arg3, u8 arg4, u8 arg5, u8 *arg6) {
    s32 i;
    u32 var_a0;
    u8 *sp5C;
    u8 *sp58;
    u32 var_v1;
    u8 *sp50;
    u8 *var_s1;

    sp58 = arg1;
    if (arg3 || arg4) {
        if ((arg3 & 0xFFFFu) & 0x80) {
            sp5C = arg6;
            arg6 += 0x3800;
        } else if (arg6 != NULL) {
            sp5C = (void*)0x80024000; //TODO-shift: this number is hardcoded to the overlay starting address
        } else {
            sp50 = malloc(*arg2);
            sp5C = sp50;
        }
    } else {
        sp5C = arg1;
    }
#ifdef __GNUC__
    // Invalidating drops whole 16-byte lines: flush first, or dirty neighbours of a small,
    // unaligned buffer (e.g. *arg2 itself on the caller's stack) are lost. IDO's stack layout hid this.
    osWritebackDCache(sp5C, *arg2);
#endif
    osInvalDCache(sp5C, *arg2);
    var_v1 = *arg2;
    var_a0 = var_v1 >> 0xE;
    for (i = 0, var_s1 = sp5C; i < var_a0; i++) {
        osPiStartDma(&D_global_asm_807ECE00, 0, 0, arg0, var_s1, 0x4000, &D_global_asm_807655F0);
        D_global_asm_80746834 = 4;
        osRecvMesg(&D_global_asm_807655F0, NULL, 1);
        D_global_asm_80746834 = 0;
        var_v1 = *arg2;
        arg0 += 0x4000;
        var_s1 += 0x4000;
        var_a0 = var_v1 >> 0xE;
    }
    if (var_v1 - (var_a0 << 0xE) != 0) {
        osPiStartDma(&D_global_asm_807ECE00, 0, 0, arg0, var_s1, var_v1 - (var_a0 << 0xE), &D_global_asm_807655F0);
        D_global_asm_80746834 = 5;
        osRecvMesg(&D_global_asm_807655F0, NULL, 1);
        D_global_asm_80746834 = 0;
    }
    D_global_asm_807ECE18 = arg6;
    if ((arg6 == NULL) && ((arg5 == 1) || (arg5 == 2))) {
        D_global_asm_807ECE18 = malloc(0x4000);
    }
    switch (arg5) {
        case 1:
            if (arg3) {
                func_dk64_boot_800024E0(&sp5C, (s32 *)&arg1, D_global_asm_807ECE18);
            }
            if (arg4) {
                func_dk64_boot_800024E0(&sp5C, (s32 *)&arg1, D_global_asm_807ECE18);
            }
            break;
        case 2:
            if (arg3) {
                func_dk64_boot_80002790(&sp5C, &arg1, D_global_asm_807ECE18, arg3);
            }
            if (arg4) {
                func_dk64_boot_80002790(&sp5C, &arg1, D_global_asm_807ECE18, arg4);
            }
            break;
    }
    if ((arg6 == NULL) && ((arg5 == 1) || (arg5 == 2))) {
        free(D_global_asm_807ECE18);
    }
    if ((arg3) || (arg4)) {
        *arg2 = arg1 - sp58;
        if (arg6 == NULL) {
            free(sp50);
        }
    }
}
