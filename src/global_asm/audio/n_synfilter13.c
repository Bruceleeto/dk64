#include "common.h"

ALParam *__n_allocParam();
void n_alEnvmixerParam(CustomPVoice *, s32, ALParam *);

void n_alSynSetLowpassCutoff(ALVoice *arg0, f32 arg1) {
    ALParam *sp1C;

    if (arg0->pvoice != NULL) {
        sp1C = __n_allocParam();
        if (sp1C == NULL) {
            return;
        }
        sp1C->delta = n_syn->paramSamples + ((CustomPVoice *)arg0->pvoice)->unk88;
        sp1C->type = 0x13;
        sp1C->data.f = arg1;
        sp1C->next = 0;
        n_alEnvmixerParam((CustomPVoice *)arg0->pvoice, 3, sp1C);
    }
}
