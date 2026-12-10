#ifndef M2C_MACROS_H
#define M2C_MACROS_H
/* Macros m2c --valid-syntax emits in drafted functions (tools/m2c_draft.py).
 * M2C_FIELD is an access at a byte offset with the exact type the original
 * load/store used, so it behaves like the asm until real struct types replace it.
 * Anything else m2c emits (M2C_ERROR, ...) is deliberately left undefined:
 * tools/m2c_draft.py keeps such drafts disabled until they are fixed by hand. */
#define M2C_FIELD(expr, type, offset) (*(type)((u8 *)(expr) + (offset)))
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;

/* Exact bit reinterpretations used by tools/m2c_draft.py fixup. */
static f32 m2c_bits_to_f32(u32 bits) {
    union { u32 i; f32 f; } u;
    u.i = bits;
    return u.f;
}
static f64 m2c_glue_f64(u32 hi, u32 lo) {
    union { u32 w[2]; f64 d; } u;
    u.w[0] = hi; /* big-endian: high word first */
    u.w[1] = lo;
    return u.d;
}
static s16 *m2c_ptr_s16(void *p) {
    return (s16 *)p;
}
#endif
