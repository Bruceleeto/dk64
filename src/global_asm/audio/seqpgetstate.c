#include "common.h"
#ifdef DK64_AICAFLOW
#include "dreamcast/audio_aicaflow.h"
#endif

s32 func_global_asm_80737E30(ALSeqPlayer *arg0) {
    // alSeqpGetState
#ifdef DK64_AICAFLOW
    return dk64_afx_music_state(dk64AfxPlayer(arg0));
#endif
    return arg0->state;
}
