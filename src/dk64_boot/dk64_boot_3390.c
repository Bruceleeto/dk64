#include "common.h"

// Handwritten.
// Wrapper for saving/restoring context for calling func_dk64_boot_800028E0
// handwritten asm, to rewrite in C
#ifndef __GNUC__
#pragma GLOBAL_ASM("hasm/dk64_boot/func_dk64_boot_80002790.s")
#endif

// Handwritten.
// Wrapper for saving/restoring context to the decompression function it calls. Also sets
// the decompression src/dest for the decompression function?
// handwritten asm, to rewrite in C
#ifndef __GNUC__
#pragma GLOBAL_ASM("hasm/dk64_boot/func_dk64_boot_80002828.s")
#endif

// Handwritten.
// LZ decompressor?
// handwritten asm, to rewrite in C
#ifndef __GNUC__
#pragma GLOBAL_ASM("hasm/dk64_boot/func_dk64_boot_800028E0.s")
#endif

// Handwritten.
// Decompression related, called by the above fn func_dk64_boot_800028E0. Extracts bits.
// handwritten asm, to rewrite in C
#ifndef __GNUC__
#pragma GLOBAL_ASM("hasm/dk64_boot/func_dk64_boot_800029EC.s")
#endif

#ifdef __GNUC__
// gcc: C for the four handwritten functions above (LZSS decoder and gunzip
// wrapper), adapted from webby-kong's port/src/asm/3390.c (CC0).
void func_dk64_boot_800024E0(u8 **arg0, s32 *arg1, void *arg2); // gunzip
extern u8 *D_dk64_boot_80013B00;
extern u8 *D_dk64_boot_80013B04;

typedef struct {
    u8 *src;
    u32 cur;
    u32 mask;
} LzBits;

// 800029EC: read bits MSB-first into topMask's position down to bit 0.
static u32 lzReadBits(LzBits *b, u32 topMask) {
    u32 v = 0;

    do {
        if (b->mask == 0x80) {
            b->cur = *b->src++;
        }
        if (b->cur & b->mask) {
            v |= topMask;
        }
        b->mask >>= 1;
        topMask >>= 1;
        if (b->mask == 0) {
            b->mask = 0x80;
        }
    } while (topMask != 0);
    return v;
}

// 800028E0: decode one stream; the asm returns the advanced src/dst in $a0/$a1.
static void lzDecode(u8 **srcPtr, u8 **dstPtr, u8 *window, s32 windowBits) {
    LzBits b;
    u8 *dst = *dstPtr;
    u32 winMask = (1u << (windowBits & 31)) - 1;
    u32 lenTop = 1u << ((15 - windowBits) & 31);
    u32 offTop = 1u << ((windowBits - 1) & 31);
    u32 pos = 1;

    b.src = *srcPtr;
    b.cur = 0;
    b.mask = 0x80;
    for (;;) {
        u32 flag;

        if (b.mask == 0x80) {
            b.cur = *b.src++;
        }
        flag = b.cur & b.mask;
        b.mask >>= 1;
        if (b.mask == 0) {
            b.mask = 0x80;
        }
        if (flag != 0) {
            u8 c = lzReadBits(&b, 0x80);

            *dst++ = c;
            window[pos] = c;
            pos = (pos + 1) & winMask;
        } else {
            u32 off = lzReadBits(&b, offTop);
            s32 last;
            s32 i;

            if (off == 0) {
                break;
            }
            last = (s32)lzReadBits(&b, lenTop) + 2;
            i = 0;
            do {
                u8 c = window[(off + i) & winMask];
                u32 wr = pos;

                i++;
                pos = (pos + 1) & winMask;
                *dst++ = c;
                window[wr] = c;
            } while (!(last < i));
        }
    }
    if ((u32)b.src & 1) {
        b.src++;
    }
    *srcPtr = b.src;
    *dstPtr = dst;
}

// Decode the LZ stream at *inBuf into *outBuf with a 1 << windowBits ring
// window; advances both pointers.
void func_dk64_boot_80002790(void *inBuf, void *outBuf, void *window, s32 windowBits) {
    lzDecode((u8 **)inBuf, (u8 **)outBuf, (u8 *)window, windowBits);
}

void func_dk64_boot_80002828(u8 *src, u8 *dst, void *huftStorage) {
    D_dk64_boot_80013B00 = src;
    D_dk64_boot_80013B04 = dst;
    func_dk64_boot_800024E0(&D_dk64_boot_80013B00, (s32 *)&D_dk64_boot_80013B04, huftStorage);
}
#endif

u8 *_strcpy(u8 *dest, const u8 *src) {
    u8 *ptr = dest;
    while ((*dest++ = *src++) != '\0');
    return ptr;
}

// Same as the standard strncpy, but doesn't pad remaining buffer with zeroes.
// It only writes a single null-terminator.
u8 *_strncpy(u8 *dest, const u8 *src, u32 count) {
    u8 *ptr = dest;

    while (count-- && (*dest++ = *src++) != '\0');

    if (count == 0) {
        *dest = '\0';
    }
    return ptr;
}

u8 *func_dk64_boot_80002ABC(u8 *str, u8 *arg1) {
    u8 *start_str;
    u8 temp_t7;

    start_str = str;
    while (*str) {
        str++;
    }
    str++;
    temp_t7 = *arg1;
    arg1++;
    str[-1] = temp_t7;
    while (temp_t7) {
        str++;
        temp_t7 = *arg1++;
        str[-1] = temp_t7;
    }
    return start_str;
}

// Case-insensitive strcmp
s32 func_dk64_boot_80002B0C(const u8 *str1, const u8 *str2) {
    u8 c1;
    u8 c2;

    while (*str1 != '\0' || *str2 != '\0') {
        c1 = *str1;
        // TODO: This is probably a TOUPPER macro? Doesn't affect matching though.
        if (c1 >= 'a' && c1 <= 'z') {
            c1 -= 0x20;
        }

        c2 = *str2;
        if (c2 >= 'a' && c2 <= 'z') {
            c2 -= 0x20;
        }

        if (c1 < c2) {
            return -1;
        }
        if (c1 > c2) {
            return 1;
        }

        str1++;
        str2++;
    }

    return 0;
}

// Case-insensitive strncmp
s32 dk64_strncasecmp(const u8 *str1, const u8 *str2, u32 count) {
    u8 c1;
    u8 c2;

    if (*str1 != '\0' || *str2 != '\0') {
        while (count > 0) {
            c1 = *str1;
            // TODO: This is probably a TOUPPER macro? Doesn't affect matching though.
            if (c1 >= 'a' && c1 <= 'z') {
                c1 -= 0x20;
            }

            c2 = *str2;
            if (c2 >= 'a' && c2 <= 'z') {
                c2 -= 0x20;
            }

            if (c1 < c2) {
                return -1;
            }
            if (c1 > c2) {
                return 1;
            }

            str1++;
            str2++;
            count--;

            if (*str1 == '\0' && *str2 == '\0') {
                break;
            }
        }
    }

    return 0;
}

u32 _strcspn(const u8 *str, const u8 *src) {
    u32 count;
    u8 ch;

    count = 0;
    while (*str & 0xFFU) {
        ch = *str & 0xFFU;
        if (_strchr(src, ch)) {
            return count;
        }
        str++;
        count++;
    }
    return count;
}

// strspn
s32 func_dk64_boot_80002CE8(const u8 *dest, const u8 *src) {
    s32 count = 0;

    if (*dest != '\0') {
        do {
            if (_strchr(src, (0, *dest)) != 0) {
                dest++;
            } else {
                return count;
            }
            count++;
        } while (*dest != '\0');
    }

    return count;
}

u8 *_strpbrk(const u8 *dest, const u8 *breakset) {
    u8 *curr_match;
    u8 *earliest_match;
    u8 delimiter;

    earliest_match = _strchr(dest, *breakset);
    while (*breakset != '\0') {
        delimiter = *breakset++;
        curr_match = _strchr(dest, delimiter);
        if ((curr_match) && ((curr_match < earliest_match) || (!earliest_match))) {
            earliest_match = curr_match;
        }
    }
    return earliest_match;
}

u8 *_strtok(u8 *str, const u8 *delim) {
    static u8 *oldstr = NULL;

    u8 *token;

    if (str != NULL) {
        // New string to tokenize.
        oldstr = str;
    }

    token = oldstr;

    if (oldstr == NULL) {
        return NULL;
    }

    oldstr = _strpbrk(oldstr, delim);
    if (oldstr != NULL) {
        *oldstr++ = '\0';

        while (_strchr(delim, *oldstr) != NULL) {
            oldstr++;
        }
        return token;
    }

    return token;
}

#ifndef TARGET_PC // the ports use their libc's (port_libc.h)
void *memset(void *dest, s32 val, u32 len)
{
  u8 *ptr = dest;
  while (len-- > 0) {
    *ptr++ = val;
  }
  return dest;
}
#endif

u8 *_strchr(const u8 *str, s32 c) {
    if (str == NULL) {
        return NULL;
    }

    while(*str != '\0') {
        if ((u8)c == *str) {
            return (u8*)str; // cast to remove const. it's ok.
        }
        ++str;
    }
    return NULL;
}

#ifndef TARGET_PC
u32 strlen(const u8 *str) {
    u32 len = 0;

    if (str == NULL) {
        return 0;
    }

    while(*str != '\0')
    {
        ++len;
        ++str;
    }
    return len;
}
#endif

u8 *_strstr(const u8 *str, const u8 *substr) {
    s32 i;
    s32 len;

    len = strlen(substr);
    i = 0;
    if ((!str) || (!substr)) {
        return NULL;
    }
    while ((i < len) && (*str)) {
        if (*(str + i) == substr[i]) {
            i += 1;
        } else {
            i = 0;
            str += 1;
        }
    }
    if (i != len) {
        str = NULL;
    }
    return (u8*)str;
}
