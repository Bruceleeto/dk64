#include "common.h"
#ifdef DK64_AICAFLOW
#include "dreamcast/audio_aicaflow.h"
#endif


void alSepqSetVol(ALSeqPlayer *seqp, s16 vol)
{
    ALEvent       evt;
#ifdef DK64_AICAFLOW
    dk64_afx_music_volume(dk64AfxPlayer(seqp), vol);
    return;
#endif

    evt.type            = AL_SEQP_VOL_EVT;
    evt.msg.spvol.vol   = vol;
    
    alEvtqPostEvent(&seqp->evtq, &evt, 0);
}
