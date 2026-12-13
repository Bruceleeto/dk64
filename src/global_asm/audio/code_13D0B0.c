#include "common.h"
#ifdef DK64_AICAFLOW
#include "dreamcast/audio_aicaflow.h"
#endif

s32 func_global_asm_807383B0(ALSeqPlayer *arg0) {
#ifdef DK64_AICAFLOW
    return dk64_afx_music_tempo_get(dk64AfxPlayer(arg0));
#endif
    if (!arg0->target) {
        return 0;
    }
    // TODO: Oof, I think our audio headers may be the wrong version...
    return arg0->uspt / ((f32*)arg0->target)[2];
}
