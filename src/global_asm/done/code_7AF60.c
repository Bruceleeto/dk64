#include "common.h"

extern u8 D_global_asm_807F6902;

s32 playerCanTakeHit(Actor *);

void actorCheckPlayerSmallerThanAttacker(Actor *arg0, Actor *arg1, s32 arg2) {
    playerIsSmallerThanAttacker(arg0, arg1);
}

u8 actorTargetIsVulnerable(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2) {
    return playerCanCollideWithActor(arg1) && D_global_asm_807F6902 == 0;
}

u8 actorListHasId2TargetVulnerable(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2) {
    return actorHitTargetNode2(arg0, arg1, arg2) && actorTargetIsVulnerable(arg0, arg1, arg2);
}

u8 actorIsDamageFatal(Actor *arg0, Actor *arg1, s32 arg2) {
    s16 diff = arg0->health - arg1->unk136;
    if (diff <= 0) {
        return TRUE;
    }
    return FALSE;
}

// TODO: Can we clean this up any more?
u8 actorsFacingEachOther(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2) {
    u8 var_a0;

    var_a0 = mathAngleDistance(mathAngleBetweenPoints2D((s16)arg0->x_position, (s16)arg0->z_position, (s16)arg1->x_position, (s16)arg1->z_position), arg0->y_rotation) < 0x200;
    if (var_a0) {
        var_a0 = actorIsFacingTarget(arg0, arg1, arg2);
    }
    return var_a0;
}

u8 actorIsFacingTarget(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2) {
    return (mathAngleDistance(mathAngleBetweenPoints2D((s16)arg0->x_position, (s16)arg0->z_position, (s16)arg1->x_position, (s16)arg1->z_position), arg1->y_rotation) < 0x3A9);
}

u8 actorIsTargetAbovePitchThreshold(Actor *arg0, Actor *arg1, Actor *arg2) {
    return 0.7 < mathCalculatePitchAngle(arg0->x_position, arg0->y_position, arg0->z_position, arg1->x_position, arg1->y_position, arg1->z_position, 0);
}

u8 actorIsTargetFallingFromAbove(Actor *arg0, Actor *arg1, Actor *arg2) {
    return actorIsTargetAbovePitchThreshold(arg0, arg1, arg2) && arg1->y_velocity < -100.0f;
}

u8 actorIsBelowTargetStationary(Actor *arg0, Actor *arg1, s32 arg2) {
    return arg0->distance_from_floor < 10.0f && arg0->y_position < arg1->y_position;
}

u8 actorIsTargetBelowNode(Actor *arg0, Actor *arg1, s32 arg2) {
    f32 position[3];

    if (arg0->unkCC) {
        getBonePosition(arg0, arg0->unkCC, &position[2], &position[1], &position[0]);
    } else {
        position[2] = arg0->x_position;
        position[1] = arg0->y_position;
        position[0] = arg0->z_position;
    }

    return arg1->distance_from_floor < 10.f && arg1->y_position < position[1];
}

u8 actorListHasId1FacingTarget(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2) {
    return actorListContainsId(arg2, 1) && actorIsFacingTarget(arg0, arg1, arg2);
}

u8 actorListHasId2FacingTarget(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2) {
    return actorListContainsId(arg2, 2) && actorIsFacingTarget(arg0, arg1, arg2);
}

u8 actorHitTargetNode1(s32 arg0, s32 arg1, Struct80676CB0 *arg2) {
    return actorListContainsId(arg2, 1);
}

u8 actorHitTargetNode3(s32 arg0, s32 arg1, Struct80676CB0 *arg2) {
    return actorListContainsId(arg2, 3);
}

u8 actorHitTargetNode5(s32 arg0, s32 arg1, Struct80676CB0 *arg2) {
    return actorListContainsId(arg2, 5);
}

u8 actorHitTargetNode4(s32 arg0, s32 arg1, Struct80676CB0 *arg2) {
    return actorListContainsId(arg2, 4);
}

u8 actorHitTargetNode2(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2) {
    return actorListContainsId(arg2, 2);
}

extern u8 D_global_asm_807FBBA9;

s32 actorCheckPlayerProximityVertical(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2) {
    u32 var_v0;
    f32 var_f0;
    f32 var_f12;
    f32 var_f14;
    PlayerAdditionalActorData *PaaD;

    if (arg1->interactable & 1) {
        PaaD = arg1->PaaD;
        if (PaaD->unk1F0 & 0x01000000) {
            return TRUE;
        }
    }
    if (!actorIsFacingTarget(arg0, arg1, arg2)) {
        return FALSE;
    }
    var_f0 = arg0->animation_state->scale[1] * arg0->unk0->unk1C;
    var_f12 = arg0->y_position + var_f0;
    var_f14 = ABS(var_f12 - arg1->y_position);
    var_v0 = arg0->unk58;
    switch (var_v0) {
        case ACTOR_BARREL_DIDDY_5DI:
        case ACTOR_TNT_BARREL:
        case ACTOR_STEEL_KEG:
        case ACTOR_BARREL:
        case ACTOR_BARREL_BANANA: 
            var_f0 = 8.0f;
            break;
        case ACTOR_VASE_OVAL:
        case ACTOR_VASE_DOTS:
        case ACTOR_VASE_TRIANGLE:
        case ACTOR_VASE_PLUS:
        case ACTOR_CANNON_BALL:
            var_f0 = 14.0f;
            break;
        case ACTOR_BOULDER:
        case ACTOR_APPLE:
            var_f0 = 25.0f;
            break;
        default:
            var_f0 = 0.0f;
            break;
    }
    if (var_f0 < var_f14) {
        return FALSE;
    }
    if (D_global_asm_807FBBA9) {
        return FALSE;
    }
    if ((arg0->unk68 & 1) == 0) {
        return FALSE;
    }
    return TRUE;
}

int actorTargetIsGiantKong(s32 arg0, Actor *arg1, s32 arg2) {
    if (arg1->unk58 == ACTOR_CHUNKY) {
        u8 temp = arg1->PaaD->unk1A4;
        if (character_change_array[temp].unk2C0 != 1) {
            return TRUE;
        }
    }
    return FALSE;
}

int actorTargetIsMiniKong(s32 arg0, Actor *arg1, s32 arg2) {
    if (arg1->unk58 == ACTOR_TINY) {
        u8 temp = arg1->PaaD->unk1A4;
        if (character_change_array[temp].unk2C0 != 1) {
            return TRUE;
        }
    }
    return FALSE;
}

u8 actorGiantKongInReach(s32 arg0, Actor *arg1, s32 arg2) {
    return actorTargetIsGiantKong(arg0, arg1, arg2) && actorCheckPlayerProximityVertical((Actor *)arg0, arg1, (Struct80676CB0 *)arg2);
}

// TODO: Simplify this
u8 playerIsGiantAgainstEnemy(Actor *arg0, Actor *arg1, Actor *arg2) {
    u8 var_v1;
    u8 temp = arg0->PaaD->unk1A4;

    var_v1 = 0;
    if (arg1->interactable & 2) {
        var_v1 = (character_change_array[temp].unk2C0 == 2);
        if (var_v1 != 0) {
            if (cc_number_of_players == 1) {
                var_v1 = (arg0->unk58 == ACTOR_CHUNKY);
            }
        }
    }
    return var_v1;
}

u8 playerIsGiantGroundedAgainstEnemy(Actor *arg0, Actor *arg1, Actor *arg2) {
    // Actor->isGrounded?
    return playerIsGiantAgainstEnemy(arg0, arg1, arg2) && arg0->unk6A & 1;
}

u8 playerIsGiantLandingOnEnemy(Actor *arg0, Actor *arg1, Actor *arg2) {
    return playerIsGiantAgainstEnemy(arg0, arg1, arg2)
        && (actorIsTargetFallingFromAbove(arg1, arg0, arg2)
            || mpIsMatchType(0));
}

u8 actorTargetIsLargeMode(s32 arg0, Actor *arg1, s32 arg2) {
    u8 temp = arg1->PaaD->unk1A4;
    return (character_change_array[temp].unk2C0 == 2);
}

u8 actorCheckTargetOnSurfaceOrSmaller(s32 arg0, Actor *arg1, s32 arg2) {
    PlayerAdditionalActorData* paad = arg1->PaaD;
    s32 phi_v1 = paad->unkD4 != 0 ? 1 : 0;
    return phi_v1 || actorTargetIsGiantKong(arg0, arg1, arg2);
}

u8 actorHitTargetNode1GroundPound(s32 arg0, Actor *arg1, Struct80676CB0 *arg2) {
    if (actorListContainsId(arg2, 1) && arg1->control_state == 0x1C) {
        return TRUE;
    }
    return FALSE;
}

u8 actorListContainsId(Struct80676CB0 *arg0, u8 arg1) {
    s32 i;
    Struct80676CB0_unk10 *var_a3;

    var_a3 = arg0->unk10;
    for (i = 0; i < arg0->unkC; i++) {
        if (arg1 == var_a3[i].unk14) {
            return TRUE;
        }
    }
    return FALSE;
}
