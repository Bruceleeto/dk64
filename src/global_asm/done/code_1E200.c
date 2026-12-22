#include "common.h"

void scriptCmdDespawnActor(Actor *arg0) {
    deleteActor(arg0);
}

typedef struct {
    u8 unk0[0x35 - 0x0];
    u8 unk35;
} A178_80619580;

A178_80619580 *actorGetRacerParticipant(Actor *arg0) {
    A178_80619580 *a178;

    a178 = NULL;
    if (arg0->unk58 == ACTOR_SEAL_0) {
        a178 = arg0->unk178;
    }
    return a178;
}

void scriptCmdSetActorResultByte35(Actor *arg0) {
    u8 sp1F;
    A178_80619580 *a178;

    a178 = actorGetRacerParticipant(arg0);
    getAnimationArg8(&sp1F);
    if (a178 != NULL) {
        a178->unk35 = sp1F;
    }
}

void scriptCmdIncrementActorResultByte35(Actor *arg0) {
    A178_80619580 *a178;

    a178 = actorGetRacerParticipant(arg0);
    if (a178 != NULL) {
        a178->unk35++;
    }
}

void scriptCmdCheckSlopePitch(Actor *arg0) {
    arg0->animation_state->unk88 = (arg0->unkDE >= 0x3DA);
}
