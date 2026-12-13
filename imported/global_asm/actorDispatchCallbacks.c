// actorDispatchCallbacks: C from the decomp_dk64 repo (its src/global/7CA80_actor_manager.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_actorDispatchCallbacks
#include "common.h"
#include "compiler/ido/memory.h"
#include "actor.h"
#include "sched.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/11BC10_effect_update.h"
#include "proto/global/127B00_path_playback.h"
#include "proto/global/133A90_prox_path.h"
#include "proto/global/136820_fault.h"
#include "proto/global/15050_heap.h"
#include "proto/global/17B90_anim_controller.h"
#include "proto/global/19A00_actor_script.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/79890_collision_hit.h"
#include "proto/global/7A510_collision_interact.h"
#include "proto/global/7BBD0_actor_collision.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/89250_effect_spawn.h"
#include "proto/global/8CA50_anim_list.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/EFDC0_player_state_enter.h"

enum HitKind {
    HIT_KIND_STOMP_BOUNCE = 0,
    HIT_KIND_TAKE_HIT = 1,
    HIT_KIND_CHARGE_HIT = 3,
    HIT_KIND_LIGHT_HIT = 4,
    HIT_KIND_HEAVY_HIT = 6
};
extern s32 (*gActorInitFuncs[10])(s32 *);
extern u16 D_global_asm_8074DA58[117];
extern u16 D_8074DB44[1];
extern u16 D_8074DB48[1];
extern u16 D_8074DB4C[3];
extern u16 D_8074DB54[3];
extern u16 D_8074DB5C[3];
extern u16 D_8074DB64[3];
extern u16 D_8074DB6C[3];
extern u16 D_8074DB74[3];
extern u16 D_8074DB7C[3];
extern u16 D_8074DB84[3];
extern u16 D_8074DB8C[1];
extern u16 D_8074DB90[1];
extern u16 D_8074DB94[2];
extern u16 D_8074DB98[1];
extern u16 D_8074DB9C[1];
extern u16 D_8074DBA0[1];
extern u16 D_8074DBA4[1];
extern u16 D_8074DBA8[2];
extern u16 D_8074DBAC[2];
extern u16 D_8074DBB0[2];
extern u16 D_8074DBB4[1];
extern u16 D_8074DBB8[2];
extern u16 D_8074DBBC[2];
extern u16 D_8074DBC0[2];
extern u16 D_8074DBC4[2];
extern u16 D_8074DBC8[2];
extern u16 D_8074DBCC[2];
extern u16 D_8074DBD0[2];
extern u16 D_8074DBD4[2];
extern u16 D_8074DBD8[2];
extern u16 D_8074DBDC[2];
extern u16 D_8074DBE0[2];
extern u16 D_8074DBE4[2];
extern u16 D_8074DBE8[2];
extern u16 D_8074DBEC[3];
extern u16 D_8074DBF4[2];
extern u16 D_8074DBF8[2];
extern u16 D_8074DBFC[2];
extern u16 D_8074DC00[2];
extern u16 D_8074DC04[2];
extern u16 D_8074DC08[2];
extern u16 D_8074DC0C[2];
extern u16 D_8074DC10[2];
extern u16 D_8074DC14[2];
extern u16 D_8074DC18[2];
extern u16 D_8074DC1C[2];
extern u16 D_8074DC20[3];
extern u16 D_8074DC28[2];
extern u16 D_8074DC2C[2];
extern u16 D_8074DC30[2];
extern u16 D_8074DC34[2];
extern u16 D_8074DC38[2];
extern u16 D_8074DC3C[2];
extern u16 D_8074DC40[2];
extern u16 D_8074DC44[2];
extern u16 D_8074DC48[2];
extern u16 D_8074DC4C[2];
extern u16 D_8074DC50[2];
extern u16 D_8074DC54[2];
extern u16 D_8074DC58[2];
extern u16 D_8074DC5C[2];
extern u16 D_8074DC60[2];
extern u16 D_8074DC64[2];
extern u16 D_8074DC68[2];
extern u16 D_8074DC6C[2];
extern u16 D_8074DC70[2];
extern u16 D_8074DC74[2];
extern u16 D_8074DC78[2];
extern u16 D_8074DC7C[2];
extern u16 D_8074DC80[2];
extern u16 D_8074DC84[2];
extern u16 D_8074DC88[1];
extern u16 D_8074DC8C[2];
extern u16 D_8074DC90[2];
extern u16 D_8074DC94[2];
extern u16 D_8074DC98[2];
extern u16 D_8074DC9C[2];
extern u16 D_8074DCA0[2];
extern u16 D_8074DCA4[2];
extern u16 D_8074DCA8[2];
extern u16 D_8074DCAC[2];
extern u16 D_8074DCB0[2];
extern u16 D_8074DCB4[2];
extern u16 D_8074DCB8[2];
extern u16 D_8074DCBC[1];
extern u16 D_8074DCC0[2];
extern u16 D_8074DCC4[2];
extern u16 D_8074DCC8[2];
extern u16 D_8074DCCC[2];
extern u16 D_8074DCD0[2];
extern u16 D_8074DCD4[2];
extern u16 D_8074DCD8[2];
extern u16 D_8074DCDC[1];
extern u16 D_8074DCE0[2];
extern u16 D_8074DCE4[1];
extern u16 D_8074DCE8[2];
extern u16 D_8074DCEC[2];
extern u16 D_8074DCF0[2];
extern u16 D_8074DCF4[2];
extern u16 D_8074DCF8[2];
extern u16 D_8074DCFC[1];
extern u16 D_8074DD00[1];
extern u16 D_8074DD04[1];
extern u16 D_8074DD08[1];
extern u16 D_8074DD0C[1];
extern u16 D_8074DD10[1];
extern u16 D_8074DD14[2];
extern u16 D_8074DD18[2];
extern u16 D_8074DD1C[2];
extern u16 D_8074DD20[1];
extern u16 D_8074DD24[2];
extern u16 D_8074DD28[2];
extern u16 D_8074DD2C[2];
extern u16 D_8074DD30[2];
extern u16 D_8074DD34[2];
extern u16 D_8074DD38[1];
extern u16 D_8074DD3C[2];
extern u16 D_8074DD40[1];
extern u16 D_8074DD44[2];
extern u16 D_8074DD48[2];
extern u16 D_8074DD4C[2];
extern u16 D_8074DD50[2];
extern u16 D_8074DD54[2];
extern u16 D_8074DD58[2];
extern u16 D_8074DD5C[3];
extern u16 D_8074DD64[3];
extern u16 D_8074DD6C[2];
extern u16 D_8074DD70[2];
extern u16 D_8074DD74[1];
extern u16 D_8074DD78[2];
extern u16 D_8074DD7C[2];
extern u16 D_8074DD80[1];
extern u16 D_8074DD84[2];
extern u16 D_8074DD88[2];
extern u16 D_8074DD8C[2];
extern u16 D_8074DD90[1];
extern u16 D_8074DD94[2];
extern u16 D_8074DD98[2];
extern u16 D_8074DD9C[2];
extern u16 D_8074DDA0[2];
extern u16 D_8074DDA4[2];
extern u16 D_8074DDA8[1];
extern u16 D_8074DDAC[1];
extern u16 D_8074DDB0[1];
extern u16 D_8074DDB4[1];
extern u16 D_8074DDB8[1];
extern u16 D_8074DDBC[1];
extern u16 D_8074DDC0[2];
extern u16 D_8074DDC4[2];
extern u16 D_8074DDC8[2];
extern u16 D_8074DDCC[1];
extern u16 D_8074DDD0[1];
extern u16 D_8074DDD4[1];
extern u16 D_8074DDD8[1];
extern u16 D_8074DDDC[1];
extern u16 D_8074DDE0[1];
extern u16 D_8074DDE4[1];
extern u16 D_8074DDE8[1];
extern u16 D_8074DDEC[1];
extern u16 D_8074DDF0[1];
extern u16 D_8074DDF4[1];
extern u16 D_8074DDF8[1];
extern u16 D_8074DDFC[1];
extern u16 D_8074DE00[2];
extern u16 D_8074DE04[3];
extern u16 D_8074DE0C[2];
extern u16 D_8074DE10[2];
extern u16 D_8074DE14[2];
extern u16 D_8074DE18[2];
extern u16 D_8074DE1C[2];
extern u16 D_8074DE20[2];
extern u16 D_8074DE24[2];
extern u16 D_8074DE28[1];
extern u16 D_8074DE2C[1];
extern u16 D_8074DE30[3];
extern u16 D_8074DE38[3];
extern u16 D_8074DE40[2];
extern u16 D_8074DE44[1];
extern u16 D_8074DE48[2];
extern u16 D_8074DE4C[1];
extern u16 D_8074DE50[3];
extern u16 D_8074DE58[2];
extern u16 D_8074DE5C[2];
extern u16 D_8074DE60[3];
extern u16 D_8074DE68[5];
extern u16 D_8074DE74[4];
extern u16 D_8074DE7C[2];
extern u16 D_8074DE80[3];
extern u16 D_8074DE88[2];
extern u16 D_8074DE8C[4];
extern u16 D_8074DE94[4];
extern u16 D_8074DE9C[4];
extern u16 D_8074DEA4[4];
extern u16 D_8074DEAC[4];
extern u16 D_8074DEB4[4];
extern u16 D_8074DEBC[3];
extern u16 D_8074DEC4[4];
extern u16 D_8074DECC[4];
extern u16 D_8074DED4[4];
extern u16 D_8074DEDC[4];
extern u16 D_8074DEE4[4];
extern u16 D_8074DEEC[4];
extern u16 D_8074DEF4[2];
extern u16 D_8074DEF8[2];
extern u16 D_8074DEFC[4];
extern u16 D_8074DF04[3];
extern u16 D_8074DF0C[3];
extern u16 D_8074DF14[5];
extern u16 D_8074DF20[3];
extern u16 D_8074DF28[3];
extern u16 D_8074DF30[3];
extern u16 D_8074DF38[2];
extern u16 D_8074DF3C[2];
extern u16 D_8074DF40[2];
extern u16 D_8074DF44[3];
extern u16 D_8074DF4C[3];
extern u16 D_8074DF54[3];
extern u16 D_8074DF5C[2];
extern u16 D_8074DF60[2];
extern u16 D_8074DF64[2];
extern u16 D_8074DF68[4];
extern u16 D_8074DF70[1];
extern u16 D_8074DF74[1];
extern u16 D_8074DF78[4];
extern u16 D_8074DF80[2];
extern u16 D_8074DF84[1];
extern u16 D_8074DF88[2];
extern u16 D_8074DF8C[4];
extern u16 D_8074DF94[2];
extern u16 D_8074DF98[3];
extern u16 D_8074DFA0[3];
extern u16 D_8074DFA8[2];
extern u16 D_8074DFAC[2];
extern u16 D_8074DFB0[3];
extern u16 D_8074DFB8[2];
extern u16 D_8074DFBC[3];
extern u16 D_8074DFC4[4];
extern u16 D_8074DFCC[1];
extern u16 D_8074DFD0[2];
extern u16 D_8074DFD4[1];
extern u16 D_8074DFD8[3];
extern u16 D_8074DFE0[2];
extern u16 D_8074DFE4[2];
extern u16 D_8074DFE8[2];
extern u16 D_8074DFEC[2];
extern u16 D_8074DFF0[2];
extern u16 D_8074DFF4[2];
extern u16 D_8074DFF8[4];
extern u16 D_8074E000[2];
extern u16 D_8074E004[3];
extern u16 D_8074E00C[5];
extern u16 D_8074E018[3];
extern u16 D_8074E020[2];
extern u16 D_8074E024[3];
extern u16 D_8074E02C[4];
extern u16 D_8074E034[2];
extern u16 D_8074E038[3];
extern u16 D_8074E040[2];
extern u16 D_8074E044[1];
extern u16 D_8074E048[2];
extern u16 D_8074E04C[1];
extern u16 D_8074E050[3];
extern u16 D_8074E058[3];
extern u16 D_8074E060[2];
extern u16 D_8074E064[1];
extern u16 D_8074E068[1];
extern u16 D_8074E06C[2];
extern u16 D_8074E070[2];
extern u16 D_8074E074[2];
extern u16 D_8074E078[3];
extern u16 D_8074E080[3];
extern u16 D_8074E088[3];
extern u16 D_8074E090[2];
extern u16 D_8074E094[2];
extern u16 D_8074E098[2];
extern u16 D_8074E09C[3];
extern u16 D_8074E0A4[2];
extern u16 D_8074E0A8[5];
extern u16 D_8074E0B4[2];
extern u16 D_8074E0B8[1];
extern u16 D_8074E0BC[1];
extern u16 D_8074E0C0[4];
extern u16 D_8074E0C8[3];
extern u16 D_8074E0D0[2];
extern u16 D_8074E0D4[2];
extern u16 D_8074E0D8[3];
extern u16 D_8074E0E0[2];
extern u16 D_8074E0E4[1];
extern u16 D_8074E0E8[2];
extern u16 D_8074E0EC[2];
extern u16 D_8074E0F0[2];
extern u16 D_8074E0F4[2];
extern u16 D_8074E0F8[4];
extern u16 D_8074E100[4];
extern u16 D_8074E108[4];
extern u16 D_8074E110[4];
extern u16 D_8074E118[1];
extern u16 D_8074E11C[3];
extern u16 D_8074E124[1];
extern u16 D_8074E128[2];
extern u16 D_8074E12C[2];
extern u16 D_8074E130[2];
extern u16 D_8074E134[3];
extern u16 D_8074E13C[6];
extern u16 D_8074E148[4];
extern u16 D_8074E150[4];
extern u16 D_8074E158[2];
extern u16 D_8074E15C[3];
extern u16 D_8074E164[5];
extern u16 D_8074E170[2];
extern u16 D_8074E174[1];
extern u16 D_8074E178[2];
extern u16 D_8074E17C[4];
extern u16 D_8074E184[2];
extern u16 D_8074E188[2];
extern u16 D_8074E18C[2];
extern u16 D_8074E190[3];
extern u16 D_8074E198[2];
extern u16 D_8074E19C[2];
extern u16 D_8074E1A0[3];
extern u16 D_8074E1A8[2];
extern u16 D_8074E1AC[2];
extern u16 D_8074E1B0[2];
extern u16 D_8074E1B4[4];
extern u16 D_8074E1BC[2];
extern u16 D_8074E1C0[2];
extern u16 D_8074E1C4[2];
extern u16 D_8074E1C8[4];
extern u16 D_8074E1D0[2];
extern u16 D_8074E1D4[2];
extern u16 D_8074E1D8[2];
extern u16 D_8074E1DC[2];
extern u16 D_8074E1E0[2];
extern u16 D_8074E1E4[2];
extern u16 D_8074E1E8[2];
extern u16 D_8074E1EC[2];
extern u16 D_8074E1F0[2];
extern u16 D_8074E1F4[4];
extern u16 D_8074E1FC[1];
extern u16 D_8074E200[2];
extern u16 D_8074E204[3];
extern u16 D_8074E20C[2];
extern u16 D_8074E210[1];
extern u16 D_8074E214[1];
extern u16 *D_global_asm_8074E218[344];
extern s32 D_8074E778;
extern u8 current_character_index[4];

extern const char sCharacterNameDonkey[];

extern const char sCharacterNameDiddy[];

extern const char sCharacterNameLanky[];

extern const char sCharacterNameTiny[];

extern const char sCharacterNameChunky[];

extern const char sCharacterNameKrusha[];

extern const char sCharacterNameRambi[];

extern const char sCharacterNameEnguarde[];
extern const char *gCharacterNames[8];


typedef struct ActorMovePayload2D {
    f32 x;
    f32 z;
    u8 priority;
    u8 skipArcCheck;
} ActorMovePayload2D;


typedef struct ActorMovePayload3D {
    f32 x;
    f32 y;
    f32 z;
    u8 priority;
    u8 skipArcCheck;
} ActorMovePayload3D;


typedef struct ActorStatePayload {
    s16 yaw;
    f32 speedY;
    s16 speedXZ;
} ActorStatePayload;


typedef struct ActorRiderPayload {
    f32 x;
    f32 y;
    f32 z;
    s32 pointIndex;
    u8 spansNodes;
} ActorRiderPayload;


typedef struct ActorEventPayload {
    f32 x;
    f32 y;
    f32 z;
    s16 value0;
    s16 value1;
} ActorEventPayload;


extern u16 D_global_asm_8074D624[];

extern u8 D_global_asm_807F94B4;

extern Actor *gCurrentActorPointer;

extern Actor *gLastSpawnedActor;

extern Actor *gCurrentPlayer;

extern ActorGlobalState D_global_asm_807FBB70;

extern PlayerState *extra_player_info_pointer;

extern u8 gCurrentActorDespawnQueued;

extern u8 D_global_asm_807FBE09;

extern Actor *gActorDespawnQueue[];

extern s16 D_global_asm_807FBF10;

extern ActorQueueEntry gActorDelayedCallbackQueue[16];

extern s16 gActorDelayedCallbackCount;

extern ActorCallbackNode *D_global_asm_807FBFE0[];

extern s32 gActorTable[];

extern s16 gActorTableCount;


extern u16 gModelCacheCount;

extern u16 *D_global_asm_807FBB54;

extern u16 *gActorScriptAnimTable;

extern s16 *D_global_asm_807FBB5C;

extern s32 D_global_asm_807FBB38;
void actorInit(void);
void func_80677EC8(s32 unused);


extern u8 gActorTypeInitIndex[];
s32 actorSpawnFromInfo(ActorSpawnInfo *info);
s32 spawnActor(s32 type, s32 spawnArg);
s32 actorSpawnSkipTypeInit(s32 type);


extern ActorTiltTableEntry D_global_asm_80748D40[];

extern u16 D_global_asm_807FBB3E;
#define ALIGN8_U16(x) ((u16)(((x) + 7) & ~7)) // FAKE: (u16) result narrowing makes the aligned size one CSE unit (add t5, mask t6, sw t6 sp+0x24 at 0x350, lw t8 at 0x378); without it 71 lines
s32 actorAllocate(u16 type);
s32 deleteActor(Actor *actor);
s32 actorQueueOrDespawn(Actor *actor);
void actorFlushDespawnQueue(void);
void actorRegisterActive(Actor *actor);
void actorDeregisterActive(Actor *actor);
void actorDespawnByOwner(s32 owner);
void actorFreeImmediate(Actor *actor);
void actorUpdateSpawnsWrapper(void);
void actorStub7CA80_00(void);
void actorStub7CA80_01(void);
void actorStub7CA80_02(void);
void actorStub7CA80_03(void);
void actorStub7CA80_04(void);
void actorStub7CA80_05(void);
void actorStub7CA80_06(void);
extern ActorCallbackNode *D_global_asm_807FBFE0[4];
void actorGlobalCallbacksReset(void);


extern void (*D_global_asm_8074C0A0[])(void);


extern u16 D_global_asm_807FBB3C;
void actorUpdateActiveList(u8 flags);
void actorUpdateWhilePaused(void);
void actorUpdateLightingAndFog(void);
void actorPreTick(Actor *actor);
void actorPostTick(Actor *actor);
void actorCheckBoundsAndMotion(Actor *actor);
void actorUpdatePeakHeight(Actor *actor);


extern u8 cc_player_index;
void actorUpdateArcBounds(Actor *actor);
void actorRiderListFree(Actor *actor);
void actorRiderListAdd(Actor *actor, Actor *item);
s32 actorRiderListContains(Actor *actor, Actor *item);
void actorRegisterGlobalCallback(ActorCallbackNode *node);
void actorGlobalCallbacksDispatchAndFree(u8 arg0);
void actorFreeCallbackList(Actor *actor);
void actorCallbackMaskEnable(Actor *actor, s32 mask);
void actorCallbackMaskDisable(Actor *actor, s32 mask);
void actorAppendCallback(Actor *actor, Actor *source, s32 type, u8 subtype, s32 ownsPayload, void *payload);
void actorQueueDelayedCallback(Actor *target, Actor *source, s32 type, u8 subtype, s32 ownsPayload, void *payload, s32 delay);
void actorDelayedCallbacksTick(void);
ActorCallbackNode *actorAllocCallbackNode(Actor *source, s32 type, u8 subtype, s32 ownsPayload, void *payload);


typedef struct ActorSurfacePayload {
    s16 yaw;
    s16 speed;
    u8 pos[0xC];
    u8 verts[0x24];
    s32 mtxIndex;
    s32 hitRadius;
    s32 maxClamp;
} ActorSurfacePayload;


typedef struct ActorHitPayload {
    u8 pos[0xC];
    u8 verts[0x24];
    s32 mtxIndex;
    s32 hitRadius;
    s32 maxClamp;
} ActorHitPayload;


void actorDispatchCallbacks(Actor *actor) {
    s16 pad[2];
    s32 mask;
    f32 targetX;
    f32 targetY;
    f32 targetZ;
    s32 bestType;
    u8 pad1;
    u8 skipArcCheck;
    s8 bestPriority;
    s32 priority2D;
    s32 priority3D;
    ActorRiderPayload *riderPayload;
    ActorHitPayload *hit;
    ActorSurfacePayload *surfacePayload;
    f32 *pointPair;
    ActorEventPayload *eventPayload;
    BehaviourWorkState *attackerWork;
    ActorMovePayload2D *move2D;
    ActorMovePayload3D *move3D;
    f32 *vecPayload;
    ActorStatePayload *launchPayload;
    ActorSub140 *collision;
    s32 *collisionValue;
    Actor *player;
    ActorCallbackNode *node;

    bestPriority = -1;
    actorGlobalStateClearEvents();
    node = actorCallbackListSort(actor->callbacks);
    actor->callbacks = node;
    mask = actor->callbackMask;
    while (node != NULL) {
        if (node->eventType & mask) {
            switch (node->eventType) {
            case ACTOR_CB_COLLISION_HIT:
                actorCollisionProcessHit(actor, node);
                if (((D_global_asm_807FBB70.bossFightPhase == 9) || (D_global_asm_807FBB70.bossFightPhase == 0xA)) && (actor->collisionFlags & 1)) {
                    playerHandleDamageReaction(actor, D_global_asm_807FBB70.targetActor, (D_global_asm_807FBB70.bossFightPhase == 0xA));
                }
                break;
            case ACTOR_CB_HIT_RECEIVED:
                switch (node->subtype) {
                case HIT_KIND_STOMP_BOUNCE:
                    D_global_asm_807FBB70.stompBounceReceived = 1;
                    if (actor == gCurrentPlayer) {
                        setAction(PLAYER_CALLBACK_BOUNCE, NULL, cc_player_index);
                    }
                    break;
                case HIT_KIND_TAKE_HIT:
                    D_global_asm_807FBB70.takeHitReceived = 1;
                    if (actor == gCurrentPlayer) {
                        setAction(PLAYER_CALLBACK_HIT, node->source, cc_player_index);
                    }
                    break;
                case 2:
                    D_global_asm_807FBB70.unk18 = 1;
                    if (actor == gCurrentPlayer) {
                        setAction(0x12, NULL, cc_player_index);
                    }
                    break;
                case HIT_KIND_CHARGE_HIT:
                    D_global_asm_807FBB70.chargeHitReceived = 1;
                    if (actor == gCurrentPlayer) {
                        setAction(PLAYER_CALLBACK_RUN_ATTACK, NULL, cc_player_index);
                    }
                    break;
                case HIT_KIND_HEAVY_HIT:
                    D_global_asm_807FBB70.heavyHitReceived = 1;
                    if (actor == gCurrentPlayer) {
                        setAction(0x36, node->source, cc_player_index);
                    }
                    break;
                case HIT_KIND_LIGHT_HIT:
                case 5:
                    if (actor == gCurrentPlayer) {
                        if (node->subtype == HIT_KIND_LIGHT_HIT) {
                            setAction(PLAYER_CALLBACK_LIGHT_HIT, node->source, cc_player_index);
                        } else {
                            setAction(0x32, node->source, cc_player_index);
                        }
                        player = node->source;
                        if ((player != NULL) && (player->collisionFlags & 2)) {
                            attackerWork = player->customState;
                            attackerWork->flags |= 0x100;
                        }
                    }
                    break;
                }
                break;
            case ACTOR_CB_DAMAGE_REACTION:
                playerHandleDamageReaction(actor, node->source, 0);
                break;
            case ACTOR_CB_DAMAGE_REACTION_HEAVY:
                playerHandleDamageReaction(actor, node->source, 1);
                break;
            case ACTOR_CB_COLLISION_MODE:
                actor->collisionMode = node->subtype;
                D_global_asm_807FBB70.collisionModeReceived = 1;
                break;
            case ACTOR_CB_PLAYER_LAUNCH:
                launchPayload = node->payload;
                extra_player_info_pointer->launchYaw = launchPayload->yaw;
                extra_player_info_pointer->launchSpeedY = launchPayload->speedY;
                extra_player_info_pointer->launchSpeedXZ = launchPayload->speedXZ;
                D_global_asm_807FBB70.playerLaunchReceived = 1;
                if (actor == gCurrentPlayer) {
                    setAction(PLAYER_CALLBACK_LAUNCH, node->source, cc_player_index);
                }
                break;
            case ACTOR_CB_MOVE_TARGET_2D:
                move2D = node->payload;
                priority2D = move2D->priority;
                if (bestPriority < priority2D) {
                    bestPriority = priority2D;
                    targetX = move2D->x;
                    targetZ = move2D->z;
                    bestType = node->eventType;
                    skipArcCheck = move2D->skipArcCheck;
                }
                break;
            case ACTOR_CB_MOVE_TARGET_3D:
                move3D = node->payload;
                priority3D = move3D->priority;
                if (bestPriority < priority3D) {
                    bestPriority = priority3D;
                    targetX = move3D->x;
                    targetY = move3D->y;
                    targetZ = move3D->z;
                    bestType = node->eventType;
                    skipArcCheck = move3D->skipArcCheck;
                }
                break;
            case ACTOR_CB_DEST_POINT:
                vecPayload = node->payload;
                D_global_asm_807FBB70.destPointX = vecPayload[0];
                D_global_asm_807FBB70.destPointY = vecPayload[1];
                D_global_asm_807FBB70.destPointZ = vecPayload[2];
                D_global_asm_807FBB70.destPointReceived = 1;
                D_global_asm_807FBB70.destPointSource = node->source;
                break;
            case ACTOR_CB_GRAB_CANDIDATE:
                D_global_asm_807FBB70.grabCandidateReceived = 1;
                D_global_asm_807FBB70.grabCandidate = node->source;
                break;
            case ACTOR_CB_LAUNCH:
                launchPayload = node->payload;
                D_global_asm_807FBB70.launchReceived = 1;
                D_global_asm_807FBB70.launchSpeedY = launchPayload->speedY;
                D_global_asm_807FBB70.launchSpeedXZ = launchPayload->speedXZ;
                D_global_asm_807FBB70.launchYaw = launchPayload->yaw;
                break;
            case ACTOR_CB_PICKUP_RELEASE:
                if (node->subtype != 0) {
                    D_global_asm_807FBB70.pickupReceived = 1;
                } else {
                    D_global_asm_807FBB70.releaseReceived = 1;
                }
                D_global_asm_807FBB70.holderActor = node->source;
                break;
            case ACTOR_CB_LAUNCH_WAIT:
                actor->flags |= 8;
                if (actor == gCurrentPlayer) {
                    setAction(PLAYER_CALLBACK_LAUNCH_WAIT, node->source, cc_player_index);
                }
                break;
            case ACTOR_CB_SET_VISIBLE:
                if (node->subtype != 0) {
                    actor->flags |= 4;
                } else {
                    actor->flags &= ~4;
                }
                break;
            case ACTOR_CB_RIDER_POINT:
                riderPayload = node->payload;
                if (actorTableContains(node->source) != 0 && D_global_asm_807FBB70.riderCount != 4) {
                    D_global_asm_807FBB70.riderPoints[D_global_asm_807FBB70.riderCount][0] = riderPayload->x;
                    D_global_asm_807FBB70.riderPoints[D_global_asm_807FBB70.riderCount][1] = riderPayload->y;
                    D_global_asm_807FBB70.riderPoints[D_global_asm_807FBB70.riderCount][2] = riderPayload->z;
                    D_global_asm_807FBB70.riderMtxOffsets[D_global_asm_807FBB70.riderCount] = riderPayload->pointIndex;
                    D_global_asm_807FBB70.riderActors[D_global_asm_807FBB70.riderCount] = node->source;
                    D_global_asm_807FBB70.riderSpansNodes[D_global_asm_807FBB70.riderCount] = riderPayload->spansNodes;
                    D_global_asm_807FBB70.riderCount++;
                    actorRiderListAdd(actor, node->source);
                }
                break;
            case ACTOR_CB_COLLISION_HIT_RECORD:
                hit = node->payload;
                if (D_global_asm_807FBB70.collisionHitCount != 4) {
                    memcpy(D_global_asm_807FBB70.collisionHits[D_global_asm_807FBB70.collisionHitCount].pos, hit->pos, 0xC);
                    memcpy(D_global_asm_807FBB70.collisionHits[D_global_asm_807FBB70.collisionHitCount].verts, hit->verts, 0x24);
                    D_global_asm_807FBB70.collisionHits[D_global_asm_807FBB70.collisionHitCount].mtxIndex = hit->mtxIndex;
                    D_global_asm_807FBB70.collisionHits[D_global_asm_807FBB70.collisionHitCount].hitRadius = hit->hitRadius;
                    D_global_asm_807FBB70.collisionHits[D_global_asm_807FBB70.collisionHitCount].maxClamp = hit->maxClamp;
                    D_global_asm_807FBB70.collisionHits[D_global_asm_807FBB70.collisionHitCount].source = node->source;
                    D_global_asm_807FBB70.collisionHitCount++;
                }
                break;
            case ACTOR_CB_SURFACE_HIT:
                surfacePayload = node->payload;
                D_global_asm_807FBB70.surfaceHitReceived = 1;
                D_global_asm_807FBB70.surfaceHitYaw = surfacePayload->yaw;
                D_global_asm_807FBB70.surfaceHitSpeed = surfacePayload->speed;
                memcpy(D_global_asm_807FBB70.surfaceHitPos, surfacePayload->pos, 0xC);
                memcpy(D_global_asm_807FBB70.surfaceHitVerts, surfacePayload->verts, 0x24);
                D_global_asm_807FBB70.surfaceHitMtxIndex = surfacePayload->mtxIndex;
                D_global_asm_807FBB70.surfaceHitActor = node->source;
                D_global_asm_807FBB70.surfaceHitRadius = surfacePayload->hitRadius;
                D_global_asm_807FBB70.surfaceHitMaxClamp = surfacePayload->maxClamp;
                break;
            case ACTOR_CB_PUSH_DISTANCE:
                collisionValue = node->payload;
                collision = actor->collision;
                if (collision != NULL) {
                    collision->actorPushDist = *collisionValue;
                }
                break;
            case ACTOR_CB_CHILD_FREED:
                D_global_asm_807FBB70.childFreed = 1;
                break;
            case ACTOR_CB_HELD_ALIGN:
                pointPair = node->payload;
                D_global_asm_807FBB70.heldAlignPitch = pointPair[0];
                D_global_asm_807FBB70.heldAlignYaw = pointPair[1];
                break;
            case ACTOR_CB_FORCED_CONTACT_SPEED:
                D_global_asm_807FBB70.forcedContactSpeed = node->subtype;
                D_global_asm_807FBB70.forcedContactReceived = 1;
                break;
            case ACTOR_CB_VOLUME_TRIGGER:
                if (D_global_asm_807FBB70.volumeTriggerQueueCount < 8) {
                    D_global_asm_807FBB70.volumeTriggerQueueOp[D_global_asm_807FBB70.volumeTriggerQueueCount] = node->subtype;
                    D_global_asm_807FBB70.volumeTriggerQueueId[D_global_asm_807FBB70.volumeTriggerQueueCount] = node->payload;
                    D_global_asm_807FBB70.volumeTriggerQueueCount++;
                }
                break;
            case ACTOR_CB_EVENT:
                eventPayload = node->payload;
                D_global_asm_807FBB70.eventX = eventPayload->x;
                D_global_asm_807FBB70.eventY = eventPayload->y;
                D_global_asm_807FBB70.eventZ = eventPayload->z;
                D_global_asm_807FBB70.eventValue0 = eventPayload->value0;
                D_global_asm_807FBB70.eventValue1 = eventPayload->value1;
                D_global_asm_807FBB70.eventReceived = 1;
                D_global_asm_807FBB70.eventSubtype = node->subtype;
                break;
            case ACTOR_CB_NOTIFY:
                D_global_asm_807FBB70.notifyReceived = 1;
                D_global_asm_807FBB70.notifyValue[0] = node->subtype;
                break;
            }
        }
        node = node->next;
    }
    if ((bestPriority != -1) && ((skipArcCheck == 1) || (actorCheckPointInAngleArc(actor, targetX, targetZ) != 0))) {
        switch (bestType) {
        case ACTOR_CB_MOVE_TARGET_2D:
            actor->x = targetX;
            actor->z = targetZ;
            break;
        case ACTOR_CB_MOVE_TARGET_3D:
            actor->x = targetX;
            actor->y = targetY;
            actor->z = targetZ;
            break;
        }
    }
}


extern PlayerStruct *character_change_array;


extern EffectGridAsset gEffectSpriteGooGreen;
void playerHandleDamageReaction(Actor *actor, Actor *attacker, u8 heavy);
ActorCallbackNode *actorCallbackListSort(ActorCallbackNode *head);
void actorCollisionEventsCancel(Actor *node, u8 event);
void actorDispatchCollisionResults(Actor *actor);
void actorAppendMoveTarget2D(Actor *source, Actor *target, f32 x, f32 z, u8 priority, u8 skipArcCheck);
void actorAppendMoveTarget3D(Actor *source, Actor *target, f32 x, f32 y, f32 z, u8 priority, u8 skipArcCheck);
void actorAppendLaunch(Actor *source, Actor *target, s16 yaw, f32 speedY, s16 speedXZ);
void actorAppendRiderPoint(Actor *source, Actor *target, f32 x, f32 y, f32 z, s32 pointIndex, u8 spansNodes);
void actorAppendSurfaceHit(Actor *source, Actor *target, s16 yaw, s16 speed, void *pos, void *verts, s32 mtxIndex, s32 hitRadius, s32 maxClamp);
void actorAppendCollisionHit(Actor *source, Actor *target, void *pos, void *verts, s32 mtxIndex, s32 hitRadius, s32 maxClamp);
void actorAppendCallbackS32(Actor *source, Actor *target, s32 value);
void actorAppendCallbackVec3f(Actor *source, Actor *target, f32 x, f32 y, f32 z);
void actorAppendCallbackVec2f(Actor *source, Actor *target, f32 x, f32 z);
void actorAppendPlayerLaunch(Actor *source, Actor *target, s16 yaw, f32 speedY, s16 speedXZ);
void actorAppendCallbackMemcpy8(Actor *source, Actor *target, s32 type, u8 subtype, void *data, u8 delayed);
void actorAppendEvent(Actor *source, Actor *target, u8 subtype, s16 value0, s16 value1, f32 x, f32 y, f32 z);
void actorGlobalStateClearEvents(void);
void actorUpdatePrevContactFlags(Actor *actor);
u16 actorLookupClass(u16 type);
s32 actorCountOwnedByClass(Actor *arg0, u16 arg1, s32 (*arg2) (Actor *));


extern u8 cc_number_of_players;
Actor *actorFindByType(u16 type);
s32 actorIsActive(Actor *target);
void actorTableClear(void);
void actorTableInsert(Actor *actor);
void actorTableRemove(Actor *actor);
s32 actorTableContains(Actor *actor);
s32 actorTableBinarySearch(Actor *key);
void actorTableSort(void);


extern OSContPad *D_global_asm_807ECDEC;

extern u16 D_global_asm_807ECDF0;

extern s16 D_global_asm_807FD584;
void playerSetActiveGlobals(Actor *actor);
u8 playerFindIndexByActor(Actor *actor);
void moveAndScaleActorToAnother(Actor *dest, Actor *src, f32 scale);
void actorTypeAEUpdate(void);
void func_8067B288(void);
void func_8067B290(void);
void func_8067B298(void);
void func_8067B2A0(void);
void func_8067B2A8(void);
void func_8067B2B0(s32 unused);
void func_8067B2B8(s32 unused);
s32 actorInitFloorAttachment(s32 unused);


typedef struct ActorInitArg {
    u8 pad0[2];
    u16 animId;
} ActorInitArg;
s32 actorInitAnimAndCollision(ActorInitArg *init);
s32 actorInitCollisionFromModel(s32 unused);
s32 actorInitStaticMeshFlag(s32 unused);
extern const char sCharacterNameDonkey[7];
extern const char sCharacterNameDiddy[6];
extern const char sCharacterNameLanky[6];
extern const char sCharacterNameTiny[5];
extern const char sCharacterNameChunky[7];
extern const char sCharacterNameKrusha[7];
extern const char sCharacterNameRambi[6];
extern const char sCharacterNameEnguarde[9];

#endif
