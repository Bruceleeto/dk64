#include "common.h"
#ifdef DK64_AICAFLOW
#include "dreamcast/audio_aicaflow.h"
#endif

void alCSPSetChlFX1Mix(ALSeqPlayer *seqp, u8 arg1, u8 arg2) {
    ALEvent sp18;
#ifdef DK64_AICAFLOW
    return; // TODO: the music's reverb send per channel (CC 91) through AICAflow's DSP_SEND lanes
#endif

    sp18.type = AL_SEQP_MIDI_EVT;
    sp18.msg.midi.ticks = 0;
    sp18.msg.midi.status = arg1 | 0xB0;
    sp18.msg.midi.byte1 = 0x5B;
    sp18.msg.midi.byte2 = arg2;
    alEvtqPostEvent(&seqp->evtq, &sp18, 0);
}

void alCSPSetChlPanVolume(ALSeqPlayer *seqp, f32 arg1, f32 arg2) {
    N_ALEvent sp18;
#ifdef DK64_AICAFLOW
    return; // TODO: the music's reverb boost (AL_18_EVT); AICAflow's lanes can't raise a send
#endif

    sp18.type = AL_18_EVT;
    sp18.msg.evt18.unk00 = arg1;
    sp18.msg.evt18.unk04 = arg2;
    alEvtqPostEvent(&seqp->evtq, (ALEvent *)&sp18, 0);
}

void alCSPSetChlFX2Mix(ALSeqPlayer *seqp, u8 arg1, u8 arg2) {
    ALEvent sp18;
#ifdef DK64_AICAFLOW
    return;
#endif

    sp18.type = AL_SEQP_MIDI_EVT;
    sp18.msg.midi.ticks = 0;
    sp18.msg.midi.status = arg1 | 0xB0;
    sp18.msg.midi.byte1 = 0x5C;
    sp18.msg.midi.byte2 = arg2;
    alEvtqPostEvent(&seqp->evtq, &sp18, 0);
}
