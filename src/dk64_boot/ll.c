#include "common.h"


u64 __ull_rshift(u64 arg0, u64 arg1) {
    return arg0 >> arg1;
}

u64 __ull_rem(u64 arg0, u64 arg1) {
    return arg0 % arg1;
}

u64 __ull_div(u64 arg0, u64 arg1) {
    return arg0 / arg1;
}

s64 __ll_lshift(u64 arg0, u64 arg1) {
    return arg0 << arg1;
}

s64 __ll_rem(u64 arg0, u64 arg1) {
    return arg0 % arg1;
}

s64 __ll_div(s64 arg0, s64 arg1) {
    return arg0 / arg1;
}

u64 __ll_mul(u64 arg0, u64 arg1) {
    return arg0 * arg1;
}

void __ull_divremi(u64 *div, u64 *rem, u64 arg2, u16 arg3) {
    *div = arg2 / arg3;
    *rem = arg2 % arg3;
}

s64 __ll_mod(s64 arg0, s64 arg1) {
    s64 temp = arg0 % arg1;
    if ((temp < 0 && arg1 > 0) || (temp > 0 && arg1 < 0)) {
        temp += arg1;
    }
    return temp;
}

s64 __ll_rshift(s64 arg0, s64 arg1) {
    return arg0 >> arg1;
}

#ifdef __GNUC__
/*
 * gcc's 64-bit helpers. The system libgcc.a is PIC (Linux, -mabicalls) and
 * breaks in a ROM, so they are defined here like IDO's intrinsics above: with
 * the VR4300's 64-bit instructions, as IDO -mips3 code does. o32 passes a 64-bit
 * value in a register pair (high word first) and returns it in v0 (high), v1 (low).
 */
#define GCC_LL_JOIN(hi, lo, dst) \
    "dsll32 " dst ", " hi ", 0\n" \
    "dsll32 $15, " lo ", 0\n" \
    "dsrl32 $15, $15, 0\n" \
    "or " dst ", " dst ", $15\n"
#define GCC_LL_SPLIT(src) \
    "dsra32 $2, " src ", 0\n" \
    "dsll32 $3, " src ", 0\n" \
    "jr $31\n" \
    "dsra32 $3, $3, 0\n"
#define GCC_LL_BINOP(name, op, res) \
    ".globl " name "\n.type " name ", @function\n.ent " name "\n" name ":\n" \
    GCC_LL_JOIN("$4", "$5", "$12") GCC_LL_JOIN("$6", "$7", "$13") \
    op " $0, $12, $13\n" \
    res " $12\n" \
    "nop\nnop\n" \
    GCC_LL_SPLIT("$12") ".end " name "\n.size " name ", . - " name "\n"
#define GCC_LL_SHIFT(name, op) \
    ".globl " name "\n.type " name ", @function\n.ent " name "\n" name ":\n" \
    GCC_LL_JOIN("$4", "$5", "$12") \
    op " $12, $12, $6\n" \
    GCC_LL_SPLIT("$12") ".end " name "\n.size " name ", . - " name "\n"
#define GCC_LL_FTOI(name, op) \
    ".globl " name "\n.type " name ", @function\n.ent " name "\n" name ":\n" \
    op " $f4, $f12\n" \
    "dmfc1 $12, $f4\n" \
    "nop\n" \
    GCC_LL_SPLIT("$12") ".end " name "\n.size " name ", . - " name "\n"
#define GCC_LL_ITOF(name, op) \
    ".globl " name "\n.type " name ", @function\n.ent " name "\n" name ":\n" \
    GCC_LL_JOIN("$4", "$5", "$12") \
    "dmtc1 $12, $f4\n" \
    "nop\n" \
    "jr $31\n" \
    op " $f0, $f4\n" \
    ".end " name "\n.size " name ", . - " name "\n"

__asm__(
    ".text\n.set push\n.set mips3\n.set noreorder\n.set noat\n"
    GCC_LL_BINOP("__divdi3", "ddiv", "mflo")
    GCC_LL_BINOP("__moddi3", "ddiv", "mfhi")
    GCC_LL_BINOP("__udivdi3", "ddivu", "mflo")
    GCC_LL_BINOP("__umoddi3", "ddivu", "mfhi")
    GCC_LL_SHIFT("__ashldi3", "dsllv")
    GCC_LL_SHIFT("__ashrdi3", "dsrav")
    GCC_LL_SHIFT("__lshrdi3", "dsrlv")
    GCC_LL_FTOI("__fixsfdi", "trunc.l.s")
    GCC_LL_FTOI("__fixdfdi", "trunc.l.d")
    GCC_LL_ITOF("__floatdisf", "cvt.s.l")
    GCC_LL_ITOF("__floatdidf", "cvt.d.l")
    ".set pop\n"
);

s64 __fixsfdi(f32 f);
s64 __fixdfdi(f64 d);
f32 __floatdisf(s64 l);
f64 __floatdidf(s64 l);

u64 __fixunssfdi(f32 f) {
    if (f < 9223372036854775808.0f) {
        return __fixsfdi(f);
    }
    return __fixsfdi(f - 9223372036854775808.0f) ^ 0x8000000000000000ULL;
}

u64 __fixunsdfdi(f64 d) {
    if (d < 9223372036854775808.0) {
        return __fixdfdi(d);
    }
    return __fixdfdi(d - 9223372036854775808.0) ^ 0x8000000000000000ULL;
}

/* Top bit set: halve, keeping the lost bit as a sticky bit so rounding is right. */
f32 __floatundisf(u64 u) {
    if ((s64)u >= 0) {
        return __floatdisf(u);
    }
    u = (u >> 1) | (u & 1);
    return __floatdisf(u) * 2.0f;
}

f64 __floatundidf(u64 u) {
    if ((s64)u >= 0) {
        return __floatdidf(u);
    }
    u = (u >> 1) | (u & 1);
    return __floatdidf(u) * 2.0;
}
#endif
