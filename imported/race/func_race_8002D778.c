// func_race_8002D778: C from the decomp_dk64 repo (its src/race/7BD0_manager.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_func_race_8002D778
#include "common.h"
#include "race.h"
#include "sched.h"
#include "proto/boot/3630_string.h"
#include "proto/boot/3D20_sprintf.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/1025E0_gfx_resource.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/8CA50_anim_list.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/race/1770_path_follow.h"
#include "proto/race/52B0_competitor_motion.h"
#include "proto/race/6650_participant_motion.h"
#include "proto/race/7BD0_manager.h"
#include "proto/race/A960_route_gates.h"

extern PlayerStruct *character_change_array;
void raceInitParticipantArray(Actor *actor, s32 count);
void raceRegisterParticipant(Actor *manager, s32 slot, Actor *participant, RaceParticipant *participantData);
void raceGetParticipantPair(Actor *manager, s32 slot, Actor **outActor, RaceParticipant **outData);
void raceCalculatePathBoundingBox(Actor *actor);
Gfx *raceRenderMinimapIcon(Gfx *dl, Actor *actor, f32 posX, f32 posZ, u8 red, u8 green, u8 blue);


extern Gfx D_1000118;

extern Mtx D_20000C0;

extern Mtx D_2000180;

extern u8 D_global_asm_807444FC;

extern s16 D_global_asm_80744490;
Gfx *raceRenderCountdownText(Gfx *dl, Actor *actor);
Gfx *raceRenderSpeedBoostHud(Gfx *dl, RaceParticipant *tracker);
Gfx *raceRenderCoinHud(Gfx *dl, RaceParticipant *tracker);
Gfx *raceInitHudDisplayList(Gfx *dl, RaceParticipant *tracker);
extern s32 sRacePlaceTextIds[5];
Gfx *raceDrawHudText(Gfx *dl, RaceParticipant *tracker);
Gfx *raceRenderHud(Gfx *dl, Actor *actor, RaceParticipant *tracker);
Gfx *func_race_8002CBEC(Gfx *dl, Actor *actor);



extern Actor *gLastSpawnedActor;
void raceInitCarRaceManager(void);
void raceInitGenericRaceManager(void);
void raceInitCompetitorRaceManager(void);
void raceInitBeetleRaceManager(void);


extern Actor *gCurrentActorPointer;
extern s32 sRaceResultTextIds[4];
void func_race_8002D148(RacePair *pair, u8 newStatus);
void func_race_8002D224(u8 newStatus);
f32 func_race_8002D2C0(RaceParticipant *participant);
void raceDespawnProjectile(Actor *projectile, RaceAuxState *projectileData);
Actor *raceFindNearestParticipant(Actor *self);
void func_race_8002D40C(void);


extern s32 current_map;
void func_race_8002D4A0(void);
void func_race_8002D524(void);
void func_race_8002D72C(Actor *actor);
void func_race_8002D754(Actor *actor);




void func_race_8002D778(void) {
    RaceParticipant *managerData;
    u16 sound;
    u8 i;
    RaceParticipant *participantData;
    f32 scale;
    Actor *playerActor;
    s32 axis;
    RacePair *pairs;

    managerData = gCurrentActorPointer->customState;
    if (!(gCurrentActorPointer->flags & 0x10)) {
        managerData->phaseTimer = 0x1E;
    }
    switch (gCurrentActorPointer->state) {
    case RACE_STATUS_INTRO:
        if (managerData->phaseTimer) {
            managerData->phaseTimer--;
        } else {
            func_race_8002D224(RACE_STATUS_COUNTDOWN);
        }
        break;
    case RACE_STATUS_COUNTDOWN:
        if (managerData->phaseTimer < 0x5B) {
            if (managerData->phaseTimer % 30 == 0) {
                sound = 0x75;
                if (managerData->phaseTimer == 0x5A) {
                    func_race_8002D224(RACE_STATUS_RACING);
                    sound = 0x74;
                    func_race_8002D4A0();
                }
                playSound(sound, 0x7FFF, 64.0f, 1.0, 0, 0x80);
            }
            managerData->phaseTimer++;
        }
        break;
    case RACE_STATUS_RACING:
        if (managerData->phaseTimer < 0x78) {
            managerData->phaseTimer++;
        }
        func_race_8002D524();
        break;
    case RACE_STATUS_FINISHED:
        if (current_map == MAP_ANGRY_AZTEC_RACE || current_map == MAP_CRYSTAL_CAVES_RACE) {
            func_race_8002D224(RACE_STATUS_FINISH_CAMERA);
            managerData->phaseTimer = 0x32;
        } else {
            managerData->phaseTimer++;
            if (managerData->phaseTimer >= 0x78) {
                if (managerData->hasCpuRival == 1) {
                    func_race_8002D224(RACE_STATUS_FINISH_CAMERA);
                    managerData->phaseTimer = 0x32;
                } else {
                    func_race_8002D224(RACE_STATUS_ENDED);
                }
            }
        }
        break;
    case RACE_STATUS_FINISH_CAMERA:
        if (managerData->phaseTimer) {
            managerData->phaseTimer--;
        } else {
            pairs = managerData->pairs;
            for (i = 0; i < managerData->participantCount; i++) {
                participantData = pairs[i].data;
                if (participantData->isCpu == 0) {
                    playerActor = character_change_array[participantData->playerIdx].actor;
                    scale = 1.0f;
                    playerActor->alpha = 0xFF;
                    playerActor->flags |= 0x8000;
                    if (current_map == MAP_CREEPY_CASTLE_RACE) {
                        scale = 0.3f;
                    }
                    for (axis = 0; axis < 3; axis++) {
                        playerActor->sub4->scale[axis] = scale * 0.15;
                    }
                    playerActor->roll = 0;
                    playerActor->pitch = 0;
                }
            }
            func_race_8002D224(RACE_STATUS_POST_RACE);
        }
        break;
    }
    func_race_8002F950(managerData);
    if (gameIsInDKTVMode() == 0) {
        if (gCurrentActorPointer->state > 0 && gCurrentActorPointer->state < 5) {
            addActorToTextOverlayRenderArray(func_race_8002CBEC, gCurrentActorPointer, 3);
        }
    }
}



// Finish-line banner/flag component (raceFinishBannerBehaviorUpdate): which banner it is, the flag's
// bob angle and the model scale it bobs around.
typedef struct RaceBannerState {
    /* 0x0 */ u8 kind;
    /* 0x1 */ u8 pad1;
    /* 0x2 */ s16 bobAngle;
    /* 0x4 */ f32 baseScale;
} RaceBannerState;
void raceUpdateFinishLineFlagBobbing(RaceBannerState *banner);
void raceUpdateCheckeredFlagAnimation(void);
void raceFinishBannerBehaviorUpdate(void);


// Gate post component: how many participants currently have this gate active.
typedef struct RaceGatePostState {
    /* 0x0 */ u8 pad0[8];
    /* 0x8 */ u8 refCount;
} RaceGatePostState;
void raceSetGateVisualState(RaceWaypoint *waypoint, s32 state);
f32 raceLerp(f32 t, f32 x0, f32 y0, f32 x1, f32 y1);
f32 raceEvaluatePiecewiseCurve(f32 targetX, RaceCurvePoint *points);
void func_race_8002DE78(RaceTarget *target, u8 mode, RaceCurvePoint *points, RaceVec3f *values);
f32 func_race_8002DF38(RaceTarget *target, f32 t, RaceCurvePoint *points, RaceVec3f *values);
f32 func_race_8002E1C8(RaceTarget *target, f32 t, RaceCurvePoint *points, RaceVec3f *values);


extern u8 cc_number_of_players;
void raceInitBeetleRaceParticipants(Actor *raceManager);
Gfx *racePlayerHudRenderCallback(Gfx *gfx, Actor *actor);
void racePlayerTrackerBehaviorUpdate(void);
void func_race_8002E644(RaceTarget *target);
s32 func_race_8002E8EC(RaceParticipant *participant, RaceParticipant *other, s32 threshold);

#endif
