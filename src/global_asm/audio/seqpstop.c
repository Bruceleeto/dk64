#include "common.h"
#ifdef DK64_AICAFLOW
#include "dreamcast/audio_aicaflow.h"
#endif


void alSeqpStop(ALSeqPlayer *seqp) {
    ALEvent     evt;
#ifdef DK64_AICAFLOW
    dk64_afx_music_stop(dk64AfxPlayer(seqp));
    return;
#endif

    evt.type = AL_SEQP_STOPPING_EVT;                 
    alEvtqPostEvent(&seqp->evtq, &evt, 0);
}
