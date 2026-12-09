#include "common.h"

#if 1 // NMDRAFT memcpy
#pragma GLOBAL_ASM("asm/nonmatchings/dk64_boot/dk64_boot_3C00/memcpy.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void *memcpy(void *dest, void *src, u32 n) {
    u32 var_a2_0;
    void *temp_v0_3;
    void *var_a0_0;
    void *var_a1_0;

    var_a0_0 = dest;
    var_a1_0 = src;
    var_a2_0 = n;
    temp_v0_3 = var_a0_0;
    if (var_a2_0 != 0) {
        if ((((var_a2_0 | 7) ^ 7) != var_a2_0) || ((((s32) var_a0_0 | 7) ^ 7) != var_a0_0) || ((((s32) var_a1_0 | 7) ^ 7) != var_a1_0)) {
            if ((((var_a2_0 | 3) ^ 3) != var_a2_0) || ((((s32) var_a0_0 | 3) ^ 3) != var_a0_0) || ((((s32) var_a1_0 | 3) ^ 3) != var_a1_0)) {
                if ((((var_a2_0 | 1) ^ 1) != var_a2_0) || ((((s32) var_a0_0 | 1) ^ 1) != var_a0_0) || ((((s32) var_a1_0 | 1) ^ 1) != var_a1_0)) {
                    do {
                        var_a2_0 -= 1;
                        *var_a0_0 = (u8) *var_a1_0;
                        var_a1_0 += 1;
                        var_a0_0 += 1;
                    } while (var_a2_0 != 0);
                    return temp_v0_3;
                }
                do {
                    var_a2_0 -= 2;
                    *var_a0_0 = (u16) *var_a1_0;
                    var_a1_0 += 2;
                    var_a0_0 += 2;
                } while (var_a2_0 != 0);
                return temp_v0_3;
            }
            do {
                var_a2_0 -= 4;
                *var_a0_0 = (s32) *var_a1_0;
                var_a1_0 += 4;
                var_a0_0 += 4;
            } while (var_a2_0 != 0);
            return temp_v0_3;
        }
        do {
            var_a2_0 -= 8;
            *var_a0_0 = (s64) *var_a1_0;
            var_a1_0 += 8;
            var_a0_0 += 8;
        } while (var_a2_0 != 0);
        /* Duplicate return node #17. Try simplifying control flow for better match */
        return temp_v0_3;
    }
    return temp_v0_3;
}
#endif

/*
void *memcpy(u32 dest, u32 src, u32 n)
{
    void* _dest = dest;
    if (n != 0)
    {
        if ((((n | 7) ^ 7) != n) || (((dest | 7) ^ 7) != dest) || (((src | 7) ^ 7) != src))
        {
            if ((((n | 3) ^ 3) != n) || (((dest | 3) ^ 3) != dest) || (((src | 3) ^ 3) != src))
            {
                if ((((n | 1) ^ 1) != n) || (((dest | 1) ^ 1) != dest) || (((src | 1) ^ 1) != src))
                {
                    while(n > 0) {
                        *((u8 *)dest)++ = *((u8 *)src)++;
                        n--;
                    }
                } else {
                    while(n > 0) {
                        *((u16 *)dest)++ = *((u16 *)src)++;
                        n -= sizeof(u16);
                    }
                }
            } else {
                while(n > 0) {
                    *((u32 *)dest)++ = *((u32 *)src)++;
                    n -= sizeof(u32);
                }
            }
        } else {
            while(n > 0) {
                *((u64 *)dest)++ = *((u64 *)src)++;
                n -= sizeof(u64);
            }
        }
    }
    return _dest;
}
*/