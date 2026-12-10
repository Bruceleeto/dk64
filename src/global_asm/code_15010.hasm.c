// gcc replacement for code_15010.s (handwritten): COP0 Status helpers. Reading
// and writing COP0 needs mfc0/mtc0, so these keep one instruction of inline asm;
// a native port replaces them.
#ifdef __GNUC__
#include <ultra64.h>

u32 func_global_asm_80610310(void) {
    u32 sr;
    __asm__ volatile("mfc0 %0, $12" : "=r"(sr));
    return sr;
}

// Clears Status.IE; returns the previous IE bit.
u32 func_global_asm_8061032C(void) {
    u32 sr;
    __asm__ volatile("mfc0 %0, $12" : "=r"(sr));
    __asm__ volatile("mtc0 %0, $12\n\tnop" : : "r"(sr & ~1u) : "memory");
    return sr & 1;
}
#endif
