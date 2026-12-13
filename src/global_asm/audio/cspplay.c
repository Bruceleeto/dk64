#include "common.h"
#ifdef DK64_AICAFLOW
#include "dreamcast/audio_aicaflow.h"
#endif

void func_global_asm_80737E50(ALCSPlayer * seqp) {
    // alCSPPlay
    ALEvent evt;
#ifdef DK64_AICAFLOW
    dk64_afx_music_resume(dk64AfxPlayer(seqp));
    return;
#endif

    evt.type = AL_SEQP_PLAY_EVT;
    alEvtqPostEvent(&seqp->evtq, &evt, 0);
}
