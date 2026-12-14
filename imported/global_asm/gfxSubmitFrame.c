// gfxSubmitFrame: C from the decomp_dk64 repo (its src/global/450_main_loop.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_gfxSubmitFrame
#include "common.h"
#ifdef TARGET_PC
#include "dreamcast/profile.h"
#else
#define PROF_ENTER(name) 0u
#define PROF_LEAVE(prev) ((void)(prev))
#endif
#include "map.h"
#include "actor.h"
#include "render.h"
#include "sched.h"
#include "segment.h"
#include "proto/boot/30E0_gunzip.h"
#include "proto/global/100180_text_font.h"
#include "proto/global/1025E0_gfx_resource.h"
#include "proto/global/103AB0_view_effects.h"
#include "proto/global/109660_background.h"
#include "proto/global/10D2D0_health_hud.h"
#include "proto/global/10E1D0_screen_transition.h"
#include "proto/global/112080_resource_parse.h"
#include "proto/global/114270_sprite_particles.h"
#include "proto/global/117190_menu_transition.h"
#include "proto/global/119370_effect_grid.h"
#include "proto/global/126260_command_queue.h"
#include "proto/global/127B00_path_playback.h"
#include "proto/global/1295B0_spawn_nodes.h"
#include "proto/global/1332B0_volume_trigger.h"
#include "proto/global/133A90_prox_path.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/136820_fault.h"
#include "proto/global/13980_scheduler.h"
#include "proto/global/14CF0_gfx_task.h"
#include "proto/global/15050_heap.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2DE90_screen_wipe.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/35000_render_entry.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/3C10_map_transition.h"
#include "proto/global/42630_cutscene_interp.h"
#include "proto/global/450_main_loop.h"
#include "proto/global/5230_frame_timing.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5650_timer_queue.h"
#include "proto/global/5A50_seq_player.h"
#include "proto/global/5E2F0_light.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/63EC0_effect_water.h"
#include "proto/global/684C0_trigger_zone.h"
#include "proto/global/68AA0_target_entries.h"
#include "proto/global/68EA0_model_emitter.h"
#include "proto/global/699B0_particle_path.h"
#include "proto/global/6AD90_collision.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/7CA80_actor_manager.h"
#include "proto/global/8D3E0_actor_list.h"
#include "proto/global/8F050_actor_config.h"
#include "proto/global/8F4B0.h"
#include "proto/global/90D80_render_callbacks.h"
#include "proto/global/CC800_player_setup.h"
#include "proto/global/CEAE0_player_update.h"
#include "proto/global/F56F0_player_weapon.h"
#include "proto/global/F600_controller_input.h"
#include "proto/global/F9450_grid_nodes.h"
#include "proto/global/FCCD0_slot_queue.h"
#include "proto/global/FE40_asset_dma.h"
void func_80024000(void);
void func_80026FD0(void *);
void func_8002EC08(s32);


extern u8 D_1000020[];

extern u8 D_1000030[];

extern u8 D_1000040[];

extern u8 D_1000068[];

extern u8 D_1000090[];

extern u8 D_2000000[];

extern u8 D_2000180[];

extern u8 D_2000200[];


extern s8 gEepromLoaded;

extern u8 D_global_asm_807467E4;

extern s8 gWatchdogPaused;

extern s32 gPlayTimeBaseSeconds;

extern u8 D_global_asm_80750AB8;

extern u8 D_global_asm_80750AC0;

extern u16 gMinigameCoinCount;


extern s32 gGfxTaskBufferCap;

extern s16 D_global_asm_8076A0AA;

extern u8 loading_zone_transition_type;


extern OSIoMesg D_global_asm_807ECE00;

extern s16 *D_global_asm_807ECDF4;

extern s8 gModelSlotAppendBlocked;

extern u8 *gSavedMapModelData;

extern PlayerStruct *character_change_array;

extern u8 cc_number_of_players;

extern f32 D_global_asm_807FD888;

extern f32 loading_zone_transition_speed;

extern s32 gSegment1DataBuffer;


extern s8 _binary_bin_global_asm_f3dex2_bin_end;

extern u64 gStackCanary;

extern OSMesgQueue *D_global_asm_807655E0;
extern u16 *D_global_asm_80744470[2];
extern u32 D_global_asm_80744478;
extern u8 gViewportInsetLeft;
extern u8 gViewportInsetRight;
extern u8 gViewportInsetTop;
extern u8 gViewportInsetBottom;
extern u8 gViewportInsetActive;
extern s16 D_global_asm_80744490;
extern s16 D_global_asm_80744494;
extern s16 gGfxScreenLeft;
extern s16 gGfxScreenTop;
extern s16 gGfxScreenRight;
extern s16 gGfxScreenBottom;
extern s16 gLetterboxTopBarTop;
extern s16 gLetterboxTopBarBottom;
extern s16 gLetterboxBottomBarTop;
extern s16 gLetterboxBottomBarBottom;
extern f32 gGfxFovY;
extern f32 gGfxAspect;
extern s8 gWidescreenEnabled;
extern f32 gGfxFarClip;
extern f32 gGfxNearClip;
extern f32 D_global_asm_807444CC;
extern f32 D_global_asm_807444D0;
extern f32 D_global_asm_807444D4;
extern f32 D_global_asm_807444D8;
extern f32 D_global_asm_807444DC;
extern f32 D_global_asm_807444E0;
extern s32 gInitialMap;
extern s32 gInitialExit;
extern u8 is_cutscene_active;
extern u8 gGameModeLastFrame;
extern u8 gPrevGameMode;
extern u8 gTransitionPhase;
extern u8 D_global_asm_807444FC;
extern s8 D_80744500;
extern s8 D_global_asm_80744504;
extern s16 enemies_killed;
extern u8 gHiResScale;
extern u8 gBootScreenState;
extern u8 D_global_asm_80744514;
extern s16 gMinigameScore;
extern s8 D_global_asm_8074451C;
extern s8 D_80744520;
extern s16 D_80744524[4];
extern s8 gSkipCutscenes;
extern u8 D_global_asm_80744530;
extern s8 D_80744534;
extern s8 D_global_asm_80744538;
extern s8 gMenuCheatOptions[5];
extern s16 gCheatFlags;
extern MenuHighScoreEntry D_global_asm_80744548[5];
extern MenuHighScoreEntry D_global_asm_80744568[5];
extern u32 gViModeIndexByTvType[6];
extern s8 sBootScreenShown;
extern s8 sViModeFirstSetup;
extern u32 D_807445A8[2];
extern u64 D_global_asm_807445B0;
extern u64 gPauseTimeTotal;
extern u64 gPauseStartTime;
extern s8 sPauseOpenDelay;
extern s32 sViewFrameCounter[5];
extern OSMesgQueue D_global_asm_807655F0;
extern OSMesg gPiDmaMesgs[0x32];
extern OSMesgQueue gAssetDmaDoneQueue;
extern OSMesg gAssetDmaDoneMesgs[0xC0];
extern OSMesgQueue gGfxDoneQueue;
extern OSMesg gGfxDoneMesgs[0x10];
extern u64 gSchedThreadStack[0x400];
extern SchedStruct D_global_asm_80767A40;
extern SchedClient gGfxSchedClient;
extern FrameMatrices D_global_asm_80767CE8[2];
extern FrameMatrices *D_global_asm_8076A048;
extern u32 D_8076A04C;
extern Gfx *D_global_asm_8076A050[4];
extern u8 *gGfxDepthBuffer;
extern u32 object_timer;
extern u32 D_global_asm_8076A068;
extern s32 gMapLoadFrame;
extern s32 D_8076A070[3];
extern s32 D_8076A07C;
extern void *gSegment1Data;
extern u32 gSegment1DataSize;
extern s32 D_global_asm_8076A088;
extern s32 D_global_asm_8076A08C;
extern s32 D_global_asm_8076A090;
extern s32 D_global_asm_8076A094;
extern s32 D_global_asm_8076A098;
extern u16 gPerspNorm;
extern u16 D_8076A09E;
extern s16 *gZbufferDistanceTable;
extern u8 D_global_asm_8076A0A4;
extern u8 D_8076A0A5;
extern u16 D_global_asm_8076A0A6;
extern s32 current_map;
extern s32 gHubReturnExit;
extern u8 D_8076A0B0;
extern u8 D_global_asm_8076A0B1;
extern u8 gMapLoadCountdown;
extern u8 D_global_asm_8076A0B3;
extern f32 *D_global_asm_8076A0B4;
extern f32 *D_global_asm_8076A0B8;
extern f32 *D_global_asm_8076A0BC;
extern f32 *gChunkLightTargetR;
extern f32 *gChunkLightTargetG;
extern f32 *gChunkLightTargetB;
extern u32 D_8076A0CC;
extern s8 gMenuScreenSelection[20];
extern s8 D_global_asm_8076A0E4[4];
extern s8 gMenuCharacterVariantOwner[6][4];
extern u32 D_global_asm_8076A100;
extern u8 D_global_asm_8076A104;
extern s8 D_global_asm_8076A105;
extern u16 D_8076A106;
extern OSMesg gBootDelayMesgs[2];
extern OSMesgQueue gBootDelayMesgQueue;
extern OSMesg gBootDelayMesg;
extern u32 D_8076A12C;
extern OSTimer gBootDelayTimer;
extern void *D_global_asm_8076A150;
extern u32 D_8076A154;
void seg11DmaRead(s32 romOffset, s32 size, void *dst);
void viModeApplyHighRes(void);
void viModeSetup(u8 overlaySlot);
void mainSystemInit(void);
void mainResetEngineState(void);


extern s16 gMainLoopWatchdog;

extern u8 gGfxTaskPending[];
void mainThreadLoop(void *arg);


void gfxSubmitFrame(void) {
    Gfx *glist;
    Gfx *gfxEnd;
    unsigned prof;

    controllerStartRead();
    schedSubmitGfxTask(D_global_asm_8076A050[D_global_asm_807444FC], D_global_asm_8076A088, 3, (D_global_asm_8076A0A4 != 0) ? 0 : 1, 0x4D2, 1);
    if (D_global_asm_8076A0A4 != 0) {
        schedSubmitGfxTask(D_global_asm_80767CE8[D_global_asm_807444FC].subDisplayList, D_global_asm_8076A08C, 0, 1, 0x929, 1);
    }
    D_global_asm_807444FC ^= 1;
    object_timer++;
    if (!(global_properties_bitfield & 2)) {
        D_global_asm_8076A068++;
    }
    D_global_asm_8076A048 = &D_global_asm_80767CE8[D_global_asm_807444FC];
    controllerUpdate();
    if (pauseStateUpdate() != 0) {
        billboardCacheEvictStale();
        actorUpdateWhilePaused();
        effectUpdateAll(1);
        sfxUpdateLevelAmbient();
        sfxUpdateSourceGroups();
        sfxUpdateChannels();
        playerViewsBuildMatrices(D_global_asm_8076A048);
    } else {
        lightClearCount();
        prof = PROF_ENTER(GameActors);
        actorUpdateSpawnsWrapper();
        PROF_LEAVE(prof);
        playerViewsBuildMatrices(D_global_asm_8076A048);
        billboardCacheEvictStale();
        prof = PROF_ENTER(GameCollision);
        actorProximityUpdate();
        collisionBufferCacheUpdate();
        PROF_LEAVE(prof);
        modelSlotExpireNextBuffers();
        prof = PROF_ENTER(GameEffects);
        effectUpdateAndDispatch();
        actorGlobalCallbacksReset();
        triggerZoneUpdate();
        effectUpdateAll(0);
        PROF_LEAVE(prof);
        prof = PROF_ENTER(GameSfx);
        sfxUpdateLevelAmbient();
        sfxUpdateChannels();
        sfxUpdateSourceGroups();
        PROF_LEAVE(prof);
        gridTickPlayers();
    }
    resListTick();
    D_global_asm_8076A150 = D_global_asm_8076A050[D_global_asm_807444FC];
    if ((D_global_asm_8076A0B1 & 1) && D_global_asm_807FD888 == 31.0f) {
        glist = D_global_asm_8076A050[D_global_asm_807444FC];
        gfxEnd = D_global_asm_8076A048->subDisplayList;
        renderCallbacksReset();
    } else {
        prof = PROF_ENTER(GameDisplayLists);
        gfxBuildFrameDisplayLists(D_global_asm_8076A048, &glist, &gfxEnd);
        PROF_LEAVE(prof);
    }
    if (global_properties_bitfield & 0x100) {
        global_properties_bitfield &= ~0x100;
        transitionStart(TRANSITION_START_OUT);
    } else if (global_properties_bitfield & 0x200) {
        D_global_asm_80744504--;
        if (D_global_asm_80744504 == 0) {
            global_properties_bitfield &= ~0x200;
            transitionStart(TRANSITION_START_IN);
        }
    } else {
        glist = screenFadeUpdate(glist, loading_zone_transition_type);
    }
    if (D_global_asm_8076A0A4 != 0 && is_cutscene_active != GAME_MODE_TRANSITION) {
        gfxEndDisplayList(glist, D_global_asm_807444FC, &D_global_asm_8076A088, 0);
        gfxEndSubDisplayList(gfxEnd, D_global_asm_8076A048, &D_global_asm_8076A08C, 1);
    } else {
        gfxEndDisplayList(glist, D_global_asm_807444FC, &D_global_asm_8076A088, 1);
    }
}



extern Actor *gLastSpawnedActor;
s32 pauseStateUpdate(void);
s32 playTimeGetSeconds(void);
u8 hudCanRender(void);


extern u8 D_global_asm_80750AB4;
#define ABS_DIFF(a, b) (((b) < (a)) ? ((a) - (b)) : -((a) - (b)))
void playerViewsBuildMatrices(FrameMatrices *frame);
Gfx *gfxSetViewportDisplayList(Gfx *glistp);
Gfx *gfxInit2DDisplayList(Gfx *glistp);
void gfxBuildFrameDisplayLists(FrameMatrices *frameGfx, Gfx **outGlist, Gfx **outGlist2);
Gfx *gfxClearZBuffer(Gfx *glistp);
Gfx *gfxSetFrameBufferColorImage(Gfx *glistp);
void gfxAllocateBuffers(u8 numScreens);
Gfx *gfxClearFramebuffer(Gfx *glistp, u8 fbIndex);
void gfxEndDisplayList(Gfx *inGlist, u8 bufIdx, s32 *outSize, u8 fullSync);
void gfxEndSubDisplayList(Gfx *inGlist, FrameMatrices *frame, s32 *outSize, u8 fullSync);
void mapLoadLevel(void);
void viewportSetMargins(u8 val0, u8 val1, u8 val2, u8 val3);
void alignInt(s32 *val, s32 alignment);

#endif
