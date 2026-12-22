#include <ultra64.h>
#include "osint.h"
u32 __osDisableInt(void);
void __osRestoreInt(u32);

void osYieldThread(void) {
    register u32 saveMask = __osDisableInt();
    __osRunningThread->state = OS_STATE_RUNNABLE;
    __osEnqueueAndYield(&__osRunQueue);
    __osRestoreInt(saveMask);
}
