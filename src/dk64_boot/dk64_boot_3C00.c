#include "common.h"

// handwritten asm, to rewrite in C
#ifndef __GNUC__
#pragma GLOBAL_ASM("hasm/dk64_boot/memcpy.s")
#elif !defined(TARGET_PC) // the ports use their libc's (port_libc.h)
// Copies in the widest unit that n, dest and src are all aligned to. The
// attribute stops gcc turning the loops back into a memcpy call.
__attribute__((optimize("no-tree-loop-distribute-patterns")))
void *memcpy(void *dest, void *src, u32 n) {
    u32 d = (u32)dest, s = (u32)src;

    if (n == 0) {
        return dest;
    }
    if (((n | d | s) & 7) == 0) {
        for (; n != 0; n -= 8, d += 8, s += 8) {
            *(u64 *)d = *(u64 *)s;
        }
    } else if (((n | d | s) & 3) == 0) {
        for (; n != 0; n -= 4, d += 4, s += 4) {
            *(u32 *)d = *(u32 *)s;
        }
    } else if (((n | d | s) & 1) == 0) {
        for (; n != 0; n -= 2, d += 2, s += 2) {
            *(u16 *)d = *(u16 *)s;
        }
    } else {
        for (; n != 0; n--, d++, s++) {
            *(u8 *)d = *(u8 *)s;
        }
    }
    return dest;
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