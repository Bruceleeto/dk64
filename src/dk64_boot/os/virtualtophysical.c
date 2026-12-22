#include <ultra64.h>
u32 __osProbeTLB(void *);


u32 osVirtualToPhysical(void *addr)
{
#ifdef TARGET_PC
    return (u32)addr; // host pointers, no mapping
#endif
    if (IS_KSEG0(addr))
    {
        return K0_TO_PHYS(addr);
    }
    else if (IS_KSEG1(addr))
    {
        return K1_TO_PHYS(addr);
    }
    else
    {
        return __osProbeTLB(addr);
    }
}
