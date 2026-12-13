#include <ultra64.h>
#include <R4300.h>
u32 __osDisableInt(void);
void __osRestoreInt(u32);

void __osSetGlobalIntMask(OSHWIntr mask)
{
    register u32 saveMask = __osDisableInt();
    __OSGlobalIntMask |= mask;
    __osRestoreInt(saveMask);
}
