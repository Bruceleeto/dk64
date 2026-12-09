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
#endif
