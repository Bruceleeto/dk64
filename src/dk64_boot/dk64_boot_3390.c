#include "common.h"

// Handwritten.
// Wrapper for saving/restoring context for calling func_dk64_boot_800028E0
#if 1 // NMDRAFT func_dk64_boot_80002790
#pragma GLOBAL_ASM("asm/nonmatchings/dk64_boot/dk64_boot_3390/func_dk64_boot_80002790.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_dk64_boot_800028E0(s32, s32);          /* extern */

void func_dk64_boot_80002790(s64 arg0, s64 arg1) {
    s32 unksp10; /* m2c: undeclared stack slot */
    s32 unksp8; /* m2c: undeclared stack slot */
    unksp8 = arg0;
    unksp10 = arg1;
    func_dk64_boot_800028E0(*arg0, *arg1);
    *unksp8 = (s32) M2C_ERROR(/* Read from unset register $a0 */);
    *unksp10 = (s32) M2C_ERROR(/* Read from unset register $a1 */);
}
#endif

// Handwritten.
// Wrapper for saving/restoring context to the decompression function it calls. Also sets
// the decompression src/dest for the decompression function?
#if !defined(NONMATCHING) || defined(NMOFF_func_dk64_boot_80002828)
#pragma GLOBAL_ASM("asm/nonmatchings/dk64_boot/dk64_boot_3390/func_dk64_boot_80002828.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
M2C_UNK func_dk64_boot_800024E0(s32 *, s32 *);      /* extern */
extern s32 D_dk64_boot_80013B00;
extern s32 D_dk64_boot_80013B04;

void func_dk64_boot_80002828(s32 arg0, s32 arg1, s64 arg2) {
    s32 unksp8; /* m2c: undeclared stack slot */
    D_dk64_boot_80013B00 = arg0;
    D_dk64_boot_80013B04 = arg1;
    unksp8 = arg2;
    func_dk64_boot_800024E0(&D_dk64_boot_80013B00, &D_dk64_boot_80013B04);
}
#endif

// Handwritten.
// LZ decompressor?
#if 1 // NMDRAFT func_dk64_boot_800028E0
#pragma GLOBAL_ASM("asm/nonmatchings/dk64_boot/dk64_boot_3390/func_dk64_boot_800028E0.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s8 func_dk64_boot_800029EC();                       /* extern */

void func_dk64_boot_800028E0(s32 arg3) {
    s32 temp_t9_49;
    s32 var_s7_50;
    s8 temp_v0_32;
    u8 temp_t8_55;

loop_1:
    if (M2C_ERROR(/* Read from unset register $t4 */) == 0x80) {

    }
    if (((u32) M2C_ERROR(/* Read from unset register $t4 */) >> 1) == 0) {

    }
    if (M2C_ERROR(/* Read from unset register $t3 */) & M2C_ERROR(/* Read from unset register $t4 */)) {
        temp_v0_32 = func_dk64_boot_800029EC();
        *M2C_ERROR(/* Read from unset register $a1 */) = temp_v0_32;
        *(M2C_ERROR(/* Read from unset register $a2 */) + M2C_ERROR(/* Read from unset register $t1 */)) = temp_v0_32;
        goto loop_1;
    }
    if (func_dk64_boot_800029EC() != 0) {
        temp_t9_49 = func_dk64_boot_800029EC() + 2;
        var_s7_50 = 0;
        do {
            temp_t8_55 = *(M2C_ERROR(/* Read from unset register $a2 */) + ((M2C_ERROR(/* Read from unset register $t0 */) + var_s7_50) & ((1 << arg3) - 1)));
            var_s7_50 += 1;
            *M2C_ERROR(/* Read from unset register $a1 */) = temp_t8_55;
            *(M2C_ERROR(/* Read from unset register $a2 */) + M2C_ERROR(/* Read from unset register $t1 */)) = temp_t8_55;
        } while (temp_t9_49 >= var_s7_50);
        goto loop_1;
    }
    if (M2C_ERROR(/* Read from unset register $a0 */) & 1) {

    }
}
#endif

// Handwritten.
// Decompression related, called by the above fn func_dk64_boot_800028E0. Extracts bits.
#if 1 // NMDRAFT func_dk64_boot_800029EC
#pragma GLOBAL_ASM("asm/nonmatchings/dk64_boot/dk64_boot_3390/func_dk64_boot_800029EC.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_dk64_boot_800029EC(u32 arg3) {
    u32 var_a3_0;

    var_a3_0 = arg3;
    do {
        if (M2C_ERROR(/* Read from unset register $t4 */) == saved_reg_s4) {

        }
        if (M2C_ERROR(/* Read from unset register $t3 */) & M2C_ERROR(/* Read from unset register $t4 */)) {

        }
        var_a3_0 = var_a3_0 >> 1;
        if (((u32) M2C_ERROR(/* Read from unset register $t4 */) >> 1) == 0) {

        }
    } while (var_a3_0 != 0);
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

void *memset(void *dest, s32 val, u32 len)
{
  u8 *ptr = dest;
  while (len-- > 0) {
    *ptr++ = val;
  }
  return dest;
}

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
