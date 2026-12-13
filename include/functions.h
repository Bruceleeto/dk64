#ifndef __FUNCTIONS_H__
#define __FUNCTIONS_H__

#include "port_libc.h"
#include <ultra64.h>
#include "common.h"
#include "enums.h"
#include "variables.h"

/* your function prototype definitions go here */

// Orphaned functions with signatures
// TODO: Assign these to a .c file
f32 mathSinF(s16 arg0);
u8 func_global_asm_806E770C(void);
void func_global_asm_8073243C(void);
void func_global_asm_80732924(void);
void func_global_asm_80735A44(void);
void func_global_asm_80737600(void);
void func_global_asm_80737630(void);
void func_global_asm_80737B48(void);
void func_global_asm_80737B50(void);
void func_global_asm_80737E9C(void);
void func_global_asm_80737F38(void);
void func_global_asm_807383EC(void);
void func_global_asm_807383F4(void);
void func_global_asm_80738BA8(void);
void func_global_asm_80738BB0(void);
void func_global_asm_8073AD48(void);
void func_global_asm_8073E8B4(void);

// dk64_boot/dk64_boot_1050.c
void func_dk64_boot_80000450(s32 devAddr, s32 arg1, void *dramAddr);
void func_dk64_boot_800004B4(s32 *arg0, s32 *arg1);
void func_dk64_boot_800004F4(s32 arg0);
// TODO: func_dk64_boot_800005A8 has no documented signature
void func_dk64_boot_80000980(void);
void func_dk64_boot_800009D0(void);

// dk64_boot/dk64_boot_1630.c
// TODO: func_dk64_boot_80000A30 has no documented signature
// TODO: func_dk64_boot_80000AA0 has no documented signature
void func_dk64_boot_80000CD4(void);
void func_dk64_boot_80000D8C(void *arg0);
// TODO: func_dk64_boot_80000E48 has no documented signature
// TODO: func_dk64_boot_80000EEC has no documented signature
void func_dk64_boot_8000102C(s32 offset, s32 size, void *dramAddr);

// dk64_boot/inflate.c
// TODO: func_dk64_boot_800010C0 has no documented signature but has been matched
// TODO: func_dk64_boot_80001700 has no documented signature but has been matched
int func_dk64_boot_80001AF4(void); // inflate_stored();
int func_dk64_boot_80001C48(void); // inflate_fixed();
int func_dk64_boot_80001DB0(void); // inflate_dynamic();
int func_dk64_boot_800022D4(int *e); // inflate_block();
int func_dk64_boot_800023F4(void); //int inflate()

// dk64_boot/dk64_boot_30E0.c
// TODO: func_dk64_boot_800024E0 has no documented signature but has been matched
// TODO: func_dk64_boot_800025A4 has no documented signature
u32 func_dk64_boot_80002724(u32 arg0, s32 arg1);
void func_dk64_boot_80002750(void);

// dk64_boot/dk64_boot_3390.c
// TODO: func_dk64_boot_80002790 has no documented signature
// TODO: func_dk64_boot_80002828 has no documented signature
// TODO: func_dk64_boot_800028E0 has no documented signature
// TODO: func_dk64_boot_800029EC has no documented signature
u8 *_strcpy(u8 *dest, const u8 *src);
u8 *_strncpy(u8 *dest, const u8 *src, u32 count);
u8 *func_dk64_boot_80002ABC(u8 *str, u8 *arg1);
// TODO: func_dk64_boot_80002B0C has no documented signature
s32 dk64_strncasecmp(const u8 *str1, const u8 *str2, u32 count);
u32 _strcspn(const u8 *str, const u8 *src);
// TODO: func_dk64_boot_80002CE8 has no documented signature
u8 *_strpbrk(const u8 *dest, const u8 *breakset);
u8 *_strtok(u8 *str, const u8 *delim);
#ifndef TARGET_PC // the ports use their libc's (port_libc.h)
void *memset(void *dest, s32 val, u32 len);
#endif
u8 *_strchr(const u8 *str, s32 c);
#ifndef TARGET_PC
u32 strlen(const u8 *str);
#endif
u8 *_strstr(const u8 *str, const u8 *substr);

// dk64_boot/dk64_boot_3C00.c
#ifndef TARGET_PC
void *memcpy(void *dest, void *src, u32 n);
#endif

// dk64_boot/dk64_boot_3D20.c
// TODO: func_dk64_boot_80003120 has no documented signature
// TODO: vsprintf has no documented signature

// dk64_boot/io/vimgr.c
// TODO: viMgrMain has no documented signature

// dk64_boot/io/aisetfreq.c
// TODO: osWritebackDCacheAll has no documented signature but has been matched

// dk64_boot/dk64_boot_61D0.c
void func_dk64_boot_800055D0(void);

// dk64_boot/ll.c
u64 __ull_rshift(u64 arg0, u64 arg1);
u64 __ull_rem(u64 arg0, u64 arg1);
u64 __ull_div(u64, u64);
s64 __ll_lshift(u64 arg0, u64 arg1);
s64 __ll_rem(u64 arg0, u64 arg1);
s64 __ll_div(s64 arg0, s64 arg1);
u64 __ll_mul(u64, u64);
void __ull_divremi(u64 *div, u64 *rem, u64 arg2, u16 arg3);
s64 __ll_mod(s64 arg0, s64 arg1);
s64 __ll_rshift(s64 arg0, s64 arg1);

// dk64_boot/io/contreaddata.c
s32 osContStartReadData(OSMesgQueue *arg0);
void osContGetReadData(OSContPad *data); //void osContGetReadData(OSContPad *data)
void func_dk64_boot_800074E0(void); //static void __osPackReadData(void)

// dk64_boot/libc/llcvt.c
s64 __d_to_ll(f64 d);
s64 __f_to_ll(f32 f);
u64 __d_to_ull(f64 d);
u64 __f_to_ull(f32 f);
f64 __ll_to_d(s64 l);
f32 __ll_to_f(s64 l);
f64 __ull_to_d(u64 l);
f32 __ull_to_f(u64 l);

// dk64_boot/io/motor.c
// TODO: __osMotorAccess has no documented signature
// TODO: _MakeMotorData has no documented signature

// dk64_boot/os/thread.c
// TODO: send_mesg has no documented signature but has been matched

// dk64_boot/gu/cosf.c
// TODO: fcos has no documented signature
// TODO: __cosf has no documented signature but has been matched

// dk64_boot/gu/sinf.c
// TODO: __sinf has no documented signature but has been matched
// TODO: fsin has no documented signature

// dk64_boot/io/contpfs.c
// TODO: __osCheckId has no documented signature
// TODO: __osPfsRWInode has no documented signature

// dk64_boot/dk64_boot_E790.c
// TODO: bcmp has no documented signature

// global_asm/code_0.c
void globalInit(OSMesgQueue *queue, s32 haltReason);
// TODO: mainThreadHalt has no documented signature

// global_asm/code_450.c
void seg11DmaRead(s32 arg0, s32 arg1, void* arg2);
void viModeApplyHighRes(void);
// TODO: viModeSetup has no documented signature
void mainSystemInit(void);
void mainResetEngineState(void);
// TODO: mainThreadLoop has no documented signature
void gfxSubmitFrame(void);
// TODO: pauseStateUpdate has no documented signature
u32 playTimeGetSeconds(void);
u8 hudCanRender(void); // getCutsceneBarState()
// TODO: playerViewsBuildMatrices has no documented signature
Gfx *gfxSetViewportDisplayList(Gfx *dl);
Gfx *gfxInit2DDisplayList(Gfx *dl);
// TODO: gfxBuildFrameDisplayLists has no documented signature but has been matched
Gfx *gfxClearZBuffer(Gfx *dl);
Gfx *gfxSetFrameBufferColorImage(Gfx *dl);
void gfxAllocateBuffers(u8 arg0);
Gfx *gfxClearFramebuffer(Gfx *dl, u8 arg1);
void gfxEndDisplayList(Gfx *dl, u8 arg1, s32 *arg2, u8 arg3);
void gfxEndSubDisplayList(Gfx *dl, Gfx *arg1, s32 *arg2, u8 arg3);
void mapLoadLevel(void);
void viewportSetMargins(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void alignInt(s32 *arg0, s32 arg1);

// global_asm/code_3C10.c
s32 playerGetActorTypeFlag(s32 *arg0);
s32 mapIsLobby(Maps map);
u8 mapGetWorldIndex(u8 map);
s32 mapGetConfigValue(s32 actorBehaviour, s32 kongIndex);
u8 getLevelIndex(u8 map, u8 arg1);
u8 mapHasCollectedSufficientItems(void);
void mapSlotArrayInit(void);
void screenSetTransitionFadeType(u8 arg0);
void screenApplyTransitionFadeType(void);
void mapSetPendingTransition(s16 map, u8 exit);
void mapExecuteDeathTransition(s32 player_index);
void mapExecuteVoidTransition(void);
void mapRequestTransition(Maps nextMap, s32 nextExit);
void mapRequestTransitionFast(Maps map, s32 exit);
void mapCheckAutoTransition(void);
void mapLoadSavedSlotSpawn(Maps map);
void mapTransitionExitCurrent(Maps map, s32 exit);
void mapSetTransitionExtraCounter(u8 arg0);
void mapSpawnPendingPickups(void);
s32 mapFindPreviousSavedMap(Maps *arg0, s32 *arg1);
void mapTransitionToPreviousOrExit(void);
void mapTransitionToMenuOrPrevious(void);
s32 mapFindSlotByMap(s16 arg0);
// TODO: mapSaveSlotAndTransition has no documented signature
s32 mapSlotSetModelRecord(s32 arg0, s16 arg1, s16 arg2);
void mapSlotFree(Maps map);
void mapSlotArrayResetAll(void);
void mapTransitionToWorldHub(s32 arg0);
s32 mapFindSlotIndex(Maps map);
// TODO: mapFindSavedPositionSlot has no documented signature
s32 mapFindClosestTargetNearSavedPos(s32 arg0, u8 arg1, s32 *arg2);
void mapApplyLevelFlags(s16 arg0);
s32 mapGetOverlayBufferSize(s16 arg0);
u8 mapTitleCheckShow(s16 arg0, u8 *arg1);
s32 frameTimingGetMapIndex(void);
void frameTimingReset(Maps map);
// TODO: frameTimingUpdate has no documented signature

// global_asm/code_5650.c
void timerQueueInit(void);
void* timerQueueDecodePiCheck(s32 arg0, s32 *arg1, s32 *arg2);
void timerQueueAdd(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void timerQueueUpdate(void);
void timerQueueCancel(void *arg0);
void timerQueuePurgeFlagged(void);

// global_asm/done/code_5A50.c
void audioInit(void);
void audioLoadSeqRomOffsets(void);
void seqPlayerPlay(u8 arg0);
void seqPlayerGetState(u8 arg0);
void seqPlayerSetEventQueue(u8 arg0, s32 arg1);
void func_global_asm_806011D4(s32 arg0, s32 arg1, s32 arg2);
void seqPlayerSetChannelState(u8 arg0, s32 arg1, u8 arg2);
void seqPlayerDisableChannel(u8 arg0, s32 arg1);
void seqPlayerEnableChannel(u8 arg0, s32 arg1);
void seqPlayerSetChannelControl(u8 arg0, s32 arg1, u8 arg2);
void seqPlayerSetChannelPortamento(u8 arg0, u8 arg1, u8 arg2);
void seqPlayerSetChannelControlMask(u8 arg0, s32 arg1, u8 arg2);
void seqPlayerSetChannelStopControl(u8 arg0, u8 arg1, u8 arg2);
void seqPlayerSetChannelStopControlMask(u8 arg0, s32 arg1, u8 arg2);
void seqPlayerEnableChannelMask(u8 arg0, s32 arg1, s32 arg2);
void seqPlayerSetChannelMask(u8 arg0, s32 arg1, s32 arg2);
void seqPlayerSetChannelFX2MixMask(u8 arg0, s32 arg1, s32 arg2);
void seqPlayerSetChannelLowpassGain(u8 arg0, u8 arg1, u8 arg2);
void seqPlayerSetChannelLowpassKeyOffset(u8 arg0, u8 arg1, u8 arg2);
void seqPlayerSetChannelRspFxLevel(u8 arg0, u8 arg1, u8 arg2);
void seqPlayerSetTempo(u8 arg0, s32 arg1);
void seqPlayerGetTempo(u8 arg0);
void seqPlayerSetFXParam(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4);
void seqPlayerSetChannelPanVolume(u8 arg0, f32 arg1, f32 arg2);
void seqPlayerAddDeltaTime(u8 arg0, s32 arg1);
ALMicroTime seqPlayerGetCurTime(u8 arg0);
void seqPlayerFindMarkers(u8 arg0, u8 arg1, s32 arg2);
void seqPlayerSetMarkerLocation(u8 arg0, u8 arg1);
void seqPlayerSendMidi(u8 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

// global_asm/code_6710.c
// TODO: audioThreadInit has no documented signature
void audioThreadStart(void);
void audioThreadStop(s32 arg0);
// TODO: audioThreadMain has no documented signature
// TODO: audioBuildTask has no documented signature
// TODO: audioCheckAiLength has no documented signature
// TODO: audioDmaCallback has no documented signature
void *audioDmaNew(s32 *arg0);
// TODO: audioDmaFrameUpdate has no documented signature
u8 sfxGetBankIndex(s16 arg0);
u8 sfxGetChannelIndex(s16 arg0);
void sfxSetMode(u8 arg0);
void sfxStartAreaAmbient(void);
void sfxPlayCurrent(s32 arg0, s32 arg1, s32 arg2);
// TODO: sfxUpdateChannels has no documented signature
void playSong(MUSIC_E arg0, f32 arg1);
void sfxStopChannel(s32 arg0, u8 arg1);
void sfxStopAllChannels(void);
void seqRouteChannelVolume(s32 arg0, f32 arg1);
void sfxSetChannelParam(s32 arg0, s32 arg1, u8 arg2);
f32 sfxGetChannelVolume(s32 arg0);
void sfxSetChannelTempo(s32 arg0, f32 arg1);
// TODO: sfxCalcDistanceVolumePan has no documented signature
f32 sfxUpdateDistanceVolumeAndPan(f32 arg0, f32 arg1, f32 arg2, u8 arg3, u8 arg4, f32 arg5);
// TODO: sfxUpdateLevelAmbient has no documented signature
void seqUpdateUnderwaterAudio(s32 arg0);
void sfxSetVolumeAndPan(u8 arg0, f32 arg1, f32 arg2);
void sfxSetChannelPriority(u8 arg0, u8 arg1);
void sfxPlayActorSound(Actor* arg0, s16 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, f32 arg6, s8 arg7);
// TODO: sfxSlotAllocateActor has no documented signature
// TODO: sfxSlotAllocateSource has no documented signature
void sfxStopSlotSound(Actor *arg0, u8 arg1);
void sfxSlotFreeSource(s16 arg0);
// TODO: audioResetAll has no documented signature
// TODO: sfxUpdateSourceGroups has no documented signature
void playSoundAtActorPosition(Actor *arg0, s16 arg1, u8 arg2, s16 arg3, u8 arg4);
void playSoundAtProp(s16 arg0, s16 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, f32 arg6);
void sfxPlayFromActorDirect(Actor *arg0, s16 arg1, u8 arg2, f32 arg3, u8 arg4, u8 arg5);
s16 playSoundAtPosition(f32 x, f32 y, f32 z, s16 arg3, u8 arg4, s16 arg5, u8 arg6, u8 arg7, f32 arg8, u8 arg9);
// TODO: sfxPlayWithRandomPan has no documented signature
s16 playSound(s16 arg0, s32 arg1, f32 arg2, f32 arg3, u8 arg4, u8 arg5);
// TODO: sfxPlayAtPosition has no documented signature
// TODO: sfxPlayAtPositionForPlayer has no documented signature
// TODO: seqLoadAndPlay has no documented signature
// TODO: seqUpdateVolume has no documented signature
void seqSetChannelVolumeScale(s32 arg0, f32 arg1);
// TODO: seqUpdateVolumeFades has no documented signature
void seqSetTargetVolume(s32 arg0, f32 arg1);
void seqSetVolumeInstant(s32 arg0, f32 arg1);
void seqPlayWithDefaultVolume(s32 arg0, u8 arg1);
// TODO: seqLoadAndPlayWithReverb has no documented signature

// global_asm/done/code_F4C0.c
s16 mapActionLookupEntry(s16 arg0, Actor *arg1, u8 arg2);

// global_asm/code_F600.c
u8 controllerInit(void);
// TODO: controllerStartRead has no documented signature
void controllerWaitRead(void);
// TODO: controllerSetActiveMask has no documented signature
u8 controllerGetPort(s32 arg0);
void controllerCompactPads(OSContPad *arg0);
u8 controllerGetActiveMask(void);
// TODO: controllerGetReadData has no documented signature
// TODO: controllerUpdate has no documented signature
void controllerLatchPad(OSContPad *arg0);

// global_asm/code_FE40.c
// TODO: dmaReadAssetDecompress has no documented signature

// global_asm/done/dktv.c
void demoApplyPositionRecord(Actor *arg0, DKTVExtraData *arg1);
s16 demoPlaybackStart(Actor *arg0, s32 arg1);
void demoPlaybackReadPad(OSContPad *arg0);
void demoPlaybackReadCamYaw(u16 *arg0);
void recordInitPositionBuffers(u8 *file);
void demoPlaybackReset(void);
void demoPlaybackFree(void);
void demoPlaybackLoad(s32 fileIndex);
u8 demoGetStartKong(void);
void demoGetStartMap(Maps *mapPointer, s32 *exitPointer);

// global_asm/saveFile.c
void eepromInitModelCount(void);
void sleepMilliseconds(f32 arg0);
void eepromDispatchCommand(s32 arg0);
s32 eepromCalculateCrc32(u8 *arg0, u16 arg1);
u8 getEEPROMSaveSlot(s32 fileIndex);
void eepromCopySlot(void);
// TODO: eepromWriteBitfield has no documented signature
// TODO: eepromReadBitfield has no documented signature
void eepromGetKongFieldOffset(s32 arg0, u8 arg1, u8 arg2, u16 *arg3, u8 *arg4);
void eepromGetSaveDataSectionOffset(s32 arg0, u8 arg1, u16 *arg2, u8 *arg3);
void eepromGetGlobalFieldOffset(s32 arg0, u8 arg1, u16 *arg2, u8 *arg3);
void eepromCalculateTotalModelCount(s32 arg0, s32 arg1, u8 arg2, u16 *arg3, s8 *arg4);
void eepromGetSectorOffset(u16 *arg0, u8 *arg1, s32 arg2, u8 arg3, u8 arg4, u8 arg5);
u32 eepromScaleFieldValue(s32 arg0, u32 arg1, s32 arg2);
void eepromSetField(s32 arg0, u8 arg1, u8 arg2, u8 fileIndex, u32 arg4);
s32 eepromGetField(s32 arg0, u8 arg1, u8 arg2, u8 fileIndex);
s32 eepromGetNextSaveCount(u8 fileIndex);
// TODO: eepromClearSlotData has no documented signature
void eepromSetCurrentSlot(u8 fileIndex, s32 arg1);
void eepromInitConfigs(u8 arg0);
void eepromResetGlobalData(void);
void eepromRequestValidateSlots(void);
// TODO: eepromValidateSaveSlots has no documented signature
void eepromResetAllSlots(void);
void eepromReadAllSectors(void);
// TODO: eepromSaveRecords has no documented signature
void eepromSaveRecordsAll(void);
void eepromSaveRecordsOffset(void);
void eepromRefillHalfConsumables(void);
void eepromLoadPlayerData(u8 fileIndex, s32 arg1);
void eepromRequestSaveRecords(void);
void eepromSavePlayerData(void); // saveTheGame()
void eepromThreadMain(s32 arg0);
void eepromInit(void);
u8 *getFlagBlockAddress(u8 flagType); // TODO: Can we use the FlagTypes enum? Needs to be a u8 to match
u8 eepromReadChecksumBit(u16 arg0, u8 arg1);
void eepromWriteChecksumBit(u16 arg0, u8 arg1, u8 arg2);

// global_asm/code_131B0.c
void rumbleInfoClear(Struct807F0470 *arg0);
void rumbleMotorStart(u8 arg0);
void rumbleMotorInit(u8 arg0);
void rumbleMotorStop(u8 arg0);
void rumbleResetAll(s32 arg0);
s32 rumbleGetPakState(u8 arg0);
void rumbleRequest(u8 arg0, u8 arg1, s32 arg2);
void rumbleInfoCancel(Struct807F0470 *arg0);
void rumbleCancel(u8 arg0);
void rumbleShutdown(void);
void rumbleInit(void);
int rumbleShouldPause(void);
void rumbleUpdate(void);
void rumbleSetPaused(s32 arg0);
// TODO: schedCreate has no documented signature
void schedAddClient(Struct131B0_2 *arg0, Struct131B0_1 *arg1, s32 arg2, s32 arg3, s32 arg4);
void schedRemoveClient(Struct131B0_2 *arg0, Struct131B0_1 *arg1);
s32 schedGetCmdQueue(s32 arg0);
// TODO: schedMain has no documented signature
void schedHandleNewTask(Struct131B0_2 *arg0, Struct131B0_1 *arg1);
// TODO: schedStartAudioOrYield has no documented signature
// TODO: schedHandleRetrace has no documented signature
// TODO: schedHandleRSP has no documented signature
// TODO: schedHandleRDP has no documented signature
// TODO: schedTaskDone has no documented signature
void schedAppendTask(Struct131B0_2 *arg0, Struct131B0_1 *arg1);
// TODO: schedStartTask has no documented signature
// TODO: schedYield has no documented signature
void schedSendMesgTimed(OSMesgQueue *arg0, OSMesg arg1, s32 arg2);
// TODO: schedDlDebugDump has no documented signature

// global_asm/done/code_14CF0.c
void schedInitGfxUcodes(void);
void schedSubmitGfxTask(void *arg0, s32 arg1, u8 arg2, u8 arg3, s32 arg4, u8 arg5); // TODO: arg0 Gfx*?
void schedWaitGfxTask(u32 arg0);
// TODO: func_global_asm_80610310 has no documented signature but has been matched
// TODO: func_global_asm_8061032C has no documented signature but has been matched

// global_asm/heap.c
// TODO: loadOverlay has no documented signature
// TODO: heapSortSurvivors has no documented signature
// TODO: heapMoveWords has no documented signature
void heapRebaseHandles(s32 arg0, s32 arg1, u32 arg2);
// TODO: heapInitGeneralPool has no documented signature
// TODO: heapInitBlockPool has no documented signature
// TODO: heapSortPools has no documented signature
// TODO: heapReleasePool has no documented signature
void *malloc(u32 size);
u8 heapGetFlags(void);
void heapClearReclaimFlag(void);
s32 heapReclaimMatrixCache(void);
s32 heapFreeBytes(void);
s32 heapAllocFromPool(s32 arg0, s32 arg1);
// TODO: heapBestFitAlloc has no documented signature
void free(void *ptr);
void heapFreeDeferred(void *arg0);
void heapQueueDeferredFree(void *arg0);
// TODO: heapFreeToPool has no documented signature
// TODO: heapCoalesce has no documented signature
void heapUnlockBlock(HeapHeader *arg0);
void heapLockBlock(HeapHeader *arg0);
// TODO: heapRegisterSurvivor has no documented signature
// TODO: heapUnregisterSurvivor has no documented signature
s32 heapBlockSize(HeapHeader *arg0);
void heapClearBlock(void *arg0);
void heapFillBlock(HeapHeader *arg0, s32 arg1);
void heapTickDeferredFreesHook(s32 arg0, s32 arg1);
// TODO: heapTickDeferredFrees has no documented signature
void heapCodeEnd(void);

// global_asm/math/inverse_trig.c
f32 acosApprox(f32 arg0);
f32 asinApprox(f32 arg0);

// global_asm/math/random.c
u32 randomLcgNext(void);
void setRandomSeed(s32 arg0);
f32 randomFloat(void);
s32 rand(void);
void mathNudgeCoords(f32 arg0, f32 arg1, f32 *arg2, f32 *arg3);
f32 mathAtan2(f32 arg0, f32 arg1);

// global_asm/math/float_convert.c
f32 truncateFloat(f32 arg0);
s32 floatToS32(f32 arg0);

// global_asm/math/fixed_point_trig.c
s32 mathFixedPointInterp(s32);
u16 acosFixed16(s16 arg0);
s16 asinFixed16(s16 arg0);
s32 mathAsinFixed(s32);
// TODO: func_global_asm_80611E88 has no documented signature but has been matched
// TODO: D_global_asm_80611F0C has no documented signature
// TODO: D_global_asm_80612710 has no documented signature
f32 mathCosF(s16 arg0);
// TODO: func_global_asm_80612800 has no documented signature but has been matched

// global_asm/code_17540.c
tuple_f *vec3fSub(tuple_f *output, tuple_f a0, tuple_f a1);
tuple_f *vec3fAdd(tuple_f *output, tuple_f arg1, tuple_f arg4);
tuple_f *vec3fScale(tuple_f *output, tuple_f input, f32 scale);
tuple_f *vec3fNormalize(tuple_f *output, tuple_f arg1);
f32 vec3fDot(tuple_f a0, tuple_f a1);
// TODO: vec3fCross has no documented signature
void vec3fSet(f32 *arg0, f32 arg1, f32 arg2, f32 arg3);

// global_asm/math/matrix_rotation.c
f32 powfInt(f32 arg0, s16 arg1);
f32 floorLog10(s16 arg0);
void matrixMakeRotationX(f32 (*arg0)[4], f32 arg1);
void matrixMakeRotationY(f32 (*arg0)[4], f32 arg1);
void matrixMakeRotationZ(f32 (*arg0)[4], f32 arg1);
f32 cosApprox(f32 arg0);
f32 sinApprox(f32 arg0);

// global_asm/math/float_ceil.c
f32 floatCeil(f32 arg0);

// global_asm/code_17B90.c
// TODO: controllerAnimStateLoadAsset has no documented signature
// TODO: gfxSwapGeometryModeCullBits has no documented signature
void controllerAnimLoadStateAsset(Actor *actor, s16 arg1);
void controllerAnimLoadStateAsset1(Actor *actor, s16 arg1);
void controllerAnimFreeStateAsset(Actor *actor);
// TODO: controllerBuildSubcommandList has no documented signature
// TODO: controllerSetCommand has no documented signature
// TODO: controllerCommandRelocateAssets has no documented signature
// TODO: controllerLookupModelAssetId has no documented signature but has been matched
#ifdef TARGET_PC
u16 controllerLookupModelAssetId(Actor *arg0); // callers used an implicit int, reading junk above the u16
#endif
// TODO: controllerAnimInit has no documented signature
void controllerAnimFree(Actor *arg0);
void controllerAnimFreeModel(Actor *arg0, u8 arg1);
// TODO: controllerAnimCacheFree has no documented signature
void controllerAnimScaleInterpolate(Actor *arg0, s8 arg1);
void controllerAnimSetStateRemap(Actor *arg0, s16 arg1, f32 arg2, f32 arg3);
// TODO: controllerAnimSetStateRemapDirect has no documented signature
void controllerAnimSetStateIfChanged(Actor *arg0, s16 arg1, f32 arg2, f32 arg3);
// TODO: controllerAnimSetState has no documented signature
// TODO: controllerAnimSetFromTable has no documented signature
void controllerAnimSetDirect(Actor *arg0, u16 arg1, f32 arg2, u8 arg3);
// TODO: controllerAnimCacheGetOrLoad has no documented signature
// TODO: controllerStepMotionWindows has no documented signature
void controllerApplyMotionWindow(Actor *, AnimationStateUnk0 *, f32);
f32 actorGetAnimProgress(Actor *arg0);
void actorCheckWorldBounds(Actor *arg0);
Gfx *renderActorDisplayList(Gfx *dl, Actor *arg1);
// TODO: renderEmitSegmentNodes has no documented signature
void scriptSetActorRampTarget(Actor *arg0, f32 arg1, f32 arg2);
void scriptSetRampValue(Actor *arg0, f32 arg1, f32 arg2);
void actorScriptExecute(Actor *arg0);
void playAnimation(Actor *arg0, s32 arg2);
void playActorAnimation(Actor *arg0, s32 arg1);
void getAnimationArg8(u8 *arg0);
void getAnimationArg16(s16 *arg0);
void getAnimationArg24(s32 *arg0);
void getAnimationArg32(s32 *arg0);
s32 scriptOpNop(Actor *arg0);
s32 scriptOpYield(Actor *arg0);
s32 scriptOpSetRegister(Actor *arg0);
s32 scriptOpDecrementRegister(Actor *arg0);
s32 scriptOpWaitRegisterCountdown(Actor *arg0);
s32 scriptOpCheckSelectorActive(Actor *arg0);
s32 scriptOpSetCountdownFromByte(Actor *arg0);
s32 scriptOpSetRandomByteInRange(Actor *arg0);
s32 scriptOpEnableFlag4(Actor *arg0);
s32 scriptOpOrFlags(Actor *arg0);
s32 scriptOpSetRampTarget(Actor *arg0);
s32 scriptOpApproachRampTarget(Actor *arg0);
s32 scriptOpEnableValueState10(Actor *arg0);
s32 scriptOpStepRampValue(Actor *arg0);
s32 scriptOpWaitRegisterNonZero(Actor *arg0);
s32 scriptOpWaitRegisterZero(Actor *arg0);
s32 scriptOpWaitValueZero(Actor *arg0);
s32 scriptOpWaitValueEqual(Actor *arg0);
s32 scriptOpSetActionVelocity(Actor *arg0);
s32 scriptOpAccelerateAction(Actor *arg0);
s32 scriptOpApproachActionTarget(Actor *arg0);
s32 scriptOpAnimResetFrameRange(Actor *arg0);
s32 scriptOpAnimSetRemapDefault(Actor *arg0);
s32 scriptOpAnimSetRemapDirectDefault(Actor *arg0);
s32 scriptOpAnimSetStateDefault(Actor *arg0);
s32 scriptOpAnimSetRemapBlend(Actor *arg0);
s32 scriptOpAnimScaleInterpolate(Actor *arg0);
s32 scriptOpAnimSetDirect(Actor *arg0);
s32 scriptOpAnimSetStateRemap(Actor *arg0);
s32 scriptOpAnimSetStateRemapBlend(Actor *arg0);
s32 scriptOpAnimSetFromTable(Actor *arg0);
s32 scriptOpReadRampInterpolation(Actor *arg0);
s32 scriptOpApplyMotionWindowStep(Actor *arg0);
s32 scriptOpUpdateMotionDelta(Actor *arg0);
s32 scriptOpRemapMotionFrame(Actor *arg0);
s32 scriptOpSetMotionAngleFlags(Actor *arg0);
s32 scriptOpClearMotionAngleFlags(Actor *arg0);
s32 scriptOpScaleMotionVelocity(Actor *arg0);
s32 scriptOpAccelerateMotionVelocity(Actor *arg0);
s32 scriptOpCapMotionVelocityMax(Actor *arg0);
s32 scriptOpCapMotionVelocityMin(Actor *arg0);
s32 scriptOpSetActorRampTarget(Actor *arg0);
s32 scriptOpCallScriptByIndex(Actor *arg0);
s32 scriptOpGotoScript(Actor *arg0);
s32 scriptOpEnableFlag8000(Actor *arg0);
s32 scriptOpResetRampVelocity(Actor *arg0);
s32 scriptOpCompareStateToU16(Actor *arg0);
s32 scriptOpCompareSubStateToU16(Actor *arg0);
s32 scriptOpCompareAnimIdToU16(Actor *arg0);
s32 scriptOpCompareGlobalCountdown(Actor *arg0);
s32 scriptOpJump(Actor *arg0);
s32 scriptOpJumpIfRegisterNonZero(Actor *arg0);
s32 scriptOpJumpIfRegisterZero(Actor *arg0);
s32 scriptOpJumpIfRegisterPositive(Actor *arg0);
s32 scriptOpJumpIfRegisterNegative(Actor *arg0);
s32 scriptOpRestart(Actor *arg0);
s32 scriptOpJumpTable(Actor *arg0);
s32 scriptOpCallSaveReturn(Actor *arg0);
s32 scriptOpCall(Actor *arg0);
s32 scriptOpReturn(Actor *arg0);
s32 scriptOpRunCommand(Actor *arg0);
s32 scriptOpSetCommandHandler(Actor *arg0);
// TODO: scriptOpPlaySoundOnFreeSlot has no documented signature
s32 scriptOpSetActorState(Actor *arg0);
s32 scriptOpIncrementActorState(Actor *arg0);
s32 scriptOpSetActorSubState(Actor *arg0);
s32 scriptOpIncrementActorSubState(Actor *arg0);
s32 scriptOpIncrementChildActorSubState(Actor *arg0);
s32 scriptOpSetRegisterRandom(Actor *arg0);
s32 scriptOpEnableFlag84(Actor *arg0);
s32 scriptOpDisableFlag84(Actor *arg0);
s32 scriptOpHalt(Actor *arg0);
s32 scriptOpOrComponentFlags(Actor *arg0);
// TODO: scriptOpPlaySoundAndShake has no documented signature
s32 scriptOpPlayMapActionSound(Actor *arg0);
// TODO: scriptOpPlayPositionalSoundPlayerStateVolume has no documented signature
s32 scriptOpPlayPositionalSound(Actor *arg0);
s32 scriptOpPlayPositionalSoundAtNode(Actor *arg0);
// TODO: scriptOpPlayDistanceVolumeSound has no documented signature
// TODO: sfxPlayScriptActorSoundForPlayer has no documented signature
s32 scriptOpPlayActorSoundForPlayer(Actor *arg0);
s32 scriptOpRestartSlotSound(Actor *arg0);
s32 scriptOpSetSoundVolumeAndPan(Actor *arg0);
s32 scriptOpStopSlotSound(Actor *arg0);
s32 scriptOpPlaySlotSound(Actor *arg0);
s32 scriptOpAllocateSoundChannel(Actor *arg0);
s32 scriptOpStopSoundChannel(Actor *arg0);
s32 scriptOpSetActorTextState(Actor *arg0);
s32 scriptOpNoopReturn1(Actor *arg0);
void scriptOpBranchOnFrame(Actor *arg0); // TODO: s32 return?
void scriptOpBranchOnResult(Actor *arg0); // TODO: s32 return?
void scriptSkipBranchCases(s32 arg0);
s32 scriptOpBranchOnCondition(Actor*, s16);
s32 scriptOpSetTimer(Actor *arg0);
s32 scriptOpWaitTimer(Actor *arg0);
void scriptCmdNop(Actor *arg0);
// TODO: projectileTrySpawnFromSlot has no documented signature
void scriptCmdSpawnDownwardDriftEffect(Actor *arg0);
void scriptCmdEnablePlayerFlag40000(Actor *arg0);
void scriptCmdSpawnUpwardDriftEffect(Actor *arg0);
void scriptCmdSpawnSineDriftEffect(Actor *arg0);
// TODO: scriptCmdSpawnAttachedActor has no documented signature
void scriptCmdSpawnBoneEffects(Actor *arg0);
void scriptCmdSetActorShadowScale(s32 arg0);
void scriptCmdSetActorFlag146(Actor *arg0);
void scriptCmdClearActorFlag146(Actor *arg0);
void scriptCmdPlayActorSound(Actor *arg0);
void scriptCmdCheckGlobalToggle(Actor *arg0);
void scriptCmdCheckFalling(Actor *arg0);
void scriptCmdResetActorScale(Actor *arg0);
void scriptCmdSetActorSpeedY(Actor *arg0);
void scriptCmdSetActorAccelY(Actor *arg0);
void scriptCmdActorCamShake(Actor *arg0);
void scriptCmdSetActorAlpha(Actor *arg0);
void actorSpawnFloorEffectAtNode(Actor *actor, u8 boneIndex);
void scriptCmdSpawnActorParticleBurst(Actor *arg0);
void scriptCmdSetActorNodeFlag(Actor *arg0);
void scriptCmdClearActorNodeFlag(Actor *arg0);
// TODO: scriptCmdSpawnOrbitEffects has no documented signature
void scriptCmdToggleActorVisibility(Actor *arg0);
void scriptCmdSpawnCharacterCompanion(Actor *arg0);
void scriptCmdSpawnSmokeRing(Actor *arg0);
void scriptCmdSpawnSplashPuff(Actor *arg0);
void scriptCmdSpawnFallingEffect(Actor *arg0);
void scriptCmdSpawnEffectChildAndNode(Actor *arg0);
void scriptCmdDespawnActor(Actor *arg0); // TODO: s32 return?
// TODO: actorGetRacerParticipant has no documented signature but has been matched
void scriptCmdSetActorResultByte35(Actor *arg0);
void scriptCmdIncrementActorResultByte35(Actor *arg0);
void scriptCmdCheckSlopePitch(Actor *arg0);

// global_asm/code_201B0.c
u8 camCueTimerIsRunning(void);
// TODO: camCueTimerTick has no documented signature
void camResetPlayerViewports(s16 playerIndex);
void camSnapToTargetHeight(Actor *arg0);
void camSetHoldMode(Actor *arg0);
// TODO: camApplySway has no documented signature but has been matched
// TODO: camSampleFloorHeight has no documented signature but has been matched
// TODO: camSetSettleMode has no documented signature but has been matched
// TODO: camSortFloorHits has no documented signature
// TODO: camFloorSnap has no documented signature
// TODO: camUpdatePlayerYaw has no documented signature but has been matched
void camSetFlags(Actor *arg0, s32 arg1);
void camClearFlags(Actor *camera, s32 arg1);
void camSetFixedView(Actor *camera, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, u8 arg7);
void camApplyFixedView(Actor *camera);
void camSetTargetFocusActor(Actor *camera, s32 arg1);
void camSetTarget(Actor *arg0, Actor *arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, f32 argA);
void camSetTargetCutsceneUnscaled(Actor *arg0, Actor *arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, f32 argA);
void camSetTargetCutscene(Actor *arg0, Actor *arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, f32 argA);
void camSetTargetScaled(Actor *arg0, Actor *arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, f32 arg10);
// TODO: camPathGetLength has no documented signature
void camPausePath(void);
void camResumePath(void);
u8 camIsPathPaused(void);
u8 camIsCutsceneActive(void);
u8 camIsPathFlag4Active(void);
u8 camIsPlayingPath(u8 arg0);
void camRestartPath(void);
u8 camIsFollowingActive(void);
void camRequestPathLength(void);
s32 playCutscene(Actor *arg0, s16 arg1, u8 arg2);
void camGetPathStartPose(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3);
void camSetPathLookAhead(s16 arg0);
void camSetPathLookActor(Actor *arg0, s16 arg1);
void camClearActorRefs(Actor *arg0);
void camNoop201B0(void);
// TODO: camUpdateFollowHeight has no documented signature
// TODO: camUpdateFollowTargetDistance has no documented signature
void camEndPath(Actor *arg0);
// TODO: camCalculateTargetDistanceAndAngles has no documented signature
void camLoadPathPoint(void);
void camSetPath(u8 arg0);
void camLoopPathStep(u8 arg0, u8 arg1);
void screenFadeOutCompleteCallback(s32 arg0, s32 arg1, s32 arg2);
void screenFadeInStartCallback(s32 arg0, s32 arg1, s32 arg2);
void camResumePathCallback(s32 arg0, s32 arg1, s32 arg2);
void camSetRollBlend(s16 arg0, s16 arg1, u16 arg2);
void camSnapBehindTarget(Actor *arg0);
// TODO: camUpdate has no documented signature
void camResetAllPlayers(void);
s32 camResetPlayer(Actor *playerPointer, u8 playerIndex);
// TODO: camApplyShake has no documented signature but has been matched
void camStartShakeFromPoint(Actor*, u8, u16, f32, f32, f32, f32, f32);
void camStartShake(Actor *arg0, u8 arg1, u16 arg2);
// TODO: camStartBlendRamp has no documented signature but has been matched
void camStartBlendRampToEye(Actor *arg0, f32 arg1, f32 arg2, f32 arg3);
void camClosestPointOnSegment(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 *arg9, f32 *argA, f32 *argB);
// TODO: camApplyZoneWeightLinks has no documented signature
// TODO: camSetZoneWeight has no documented signature
// TODO: camEvaluateZones has no documented signature
// TODO: camFindClearYaw has no documented signature
// TODO: camResolveWallCollision has no documented signature
// TODO: camHandleOcclusion has no documented signature
// TODO: camShouldAutoRotate has no documented signature
// TODO: camComputeFollowPos has no documented signature
// TODO: camComputeFocusPos has no documented signature
// TODO: camComputeFocusPosOffset has no documented signature but has been matched
u8 camSetZoomLevel(Actor*, s16);
// TODO: camSetZoomForDistance has no documented signature
void camReturnToFollow(Actor *arg0, Actor *arg1);
void camSetFollowMode(Actor *arg0);
// TODO: camComputeTargetEyePos has no documented signature
// TODO: camComputeTargetFocusPos has no documented signature but has been matched
void camComputeFirstPersonEyeFocus(Actor *actor, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, f32 *arg6);
f32 camAngleLerpRad(f32 arg0, f32 arg1, f32 arg2);
// TODO: camComputeEyeFocus has no documented signature
// TODO: camTurnYawToward has no documented signature
// TODO: camUpdateFollowBlend has no documented signature
f32 camApproachFloat(f32 arg0, f32 arg1, f32 arg2);
// TODO: camUpdateFollow has no documented signature
// TODO: camUpdateEyePos has no documented signature
void camUpdateFocusPos(Actor *arg0, f32 arg1, f32 *arg2, f32 *arg3, f32 *arg4);
// TODO: camIsCellNeighbour has no documented signature
s16 camGetZoneCell(s32 lockRegionIndex);
void camGetZoneBounds(s16 *arg0, s16 *arg1, s16 *arg2);
// TODO: camInitZones has no documented signature
void camSetSecondTarget(Actor *arg0, s16 arg1, s16 arg2);
void camClearSecondTarget(Actor *arg0);
// TODO: camLoadPathTable has no documented signature but has been matched
// TODO: camInit has no documented signature
// TODO: camCopyVec3s has no documented signature
// TODO: camCopyPathPayload has no documented signature
// TODO: camLoadPathData has no documented signature
// TODO: camDistance3D has no documented signature
// TODO: camClampEyeAngle has no documented signature
s32 camProjectToScreen(f32 arg0, f32 arg1, f32 arg2, f32 *arg3, f32 *arg4, s32 arg5, f32 arg6, s32 arg7);
// TODO: camTransformPoint has no documented signature
// TODO: camPolarFromPoints has no documented signature
void camSetSharedViewEye(f32 arg0);
f32 camSetSharedViewFocus(void);
s16 camExitFirstPerson(Actor *arg0);
void camSaveYaw(Actor *arg0);
void camRestoreYaw(Actor *arg0);
void camStartPathNearWall(Actor *arg0, u8 arg1, u8 arg2, u8 arg3);

// global_asm/code_2C700.c
// TODO: splineEvalCubic has no documented signature
void splineSetBasisTension(f32 arg0);

// global_asm/code_2C910.c
void actorSetTintFromPalette(u8 arg0);
// TODO: textSpawnSubtitle has no documented signature
Actor *actorFromSpawnNodeOrDefault(s16 spawn_trigger);
// TODO: camPathCommandDispatch has no documented signature
s32 currentActorTestClearFlag(void);
void currentActorClearFlag(void);

// global_asm/code_2DE90.c
void screenWipeReset(void);
u8 screenWipeGetState(void);
u8 screenWipeGetCooldown(void);
void screenWipeStart(u8 arg0);
Gfx *screenWipeDraw(Gfx *dl);
void screenWipeAlphaRadialSweep(s32 arg0, s32 arg1, void *arg2);
void screenWipeAlphaFromCorner(s32 arg0, s32 arg1, void *arg2);
void screenWipeAlphaFromCentre(s32 arg0, s32 arg1, void *arg2);
void screenWipeAlphaByDistance(s32 arg0, s32 arg1, void *arg2, s32 arg3, s32 arg4);
void blurBuildDivTable(void);
// TODO: screenBlurApply has no documented signature
void screenBufferAllocate(void);
void screenBufferFree(void);
void screenRectSetSize(s32 arg0, s32 arg1);
Gfx *gfxPassThrough(Gfx *dl);

// global_asm/code_2F550.c
f32 cameraStepAspectScale(void);
void frustumCalculateCornerRays(f32 arg0, f32 arg1, f32 arg2);
void frustumCornersTransformByInverse(void *arg0);
void frustumOrientPolyNormals(f32 arg0, f32 arg1, f32 arg2, GlobalASMStruct64 *arg3, f32 *arg4);
void polyFlipWinding(GlobalASMStruct64 *arg0);
// TODO: planePolyCalcEquation has no documented signature
// TODO: mapNodeTreeInitSurfaceEffects has no documented signature
void mapOffsetSlotsInit(s32 arg0);
void mapOffsetSlotSetEnabled(s16 arg0, u8 arg1);
// TODO: mapOffsetSlotsUpdate has no documented signature
f32 mapOffsetSlotGetValue(s8 arg0);
void mapOffsetSlotSetTarget(s32 arg0, f32 arg1, f32 arg2);
void mapOffsetSlotAddTarget(s32 arg0, f32 arg1, f32 arg2);
void mapOffsetSlotsGetTargets(f32 *arg0);
void mapOffsetSlotsSetValues(f32 *arg0);
// TODO: mapTreeCloneShape has no documented signature but has been matched
void mapUpdateModelNodes(void);
// TODO: mapTreeUpdateModelNodes has no documented signature
u8 mapTestModelFloor(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4);
// TODO: mapTreeTestModelFloor has no documented signature
// TODO: playerViewsRender has no documented signature
void mapFrameBegin(s32 arg0);
void mapFrameEnd(void);
// TODO: mapRenderPlayerView has no documented signature
// TODO: viewportSetFromRect has no documented signature but has been matched
Gfx *renderScreenSpaceEffects(Gfx *dl, f32 arg1, f32 arg2, f32 arg3);
// TODO: mapTreeRender has no documented signature
// TODO: mapViewDrawPass has no documented signature
void mapSetDistanceOverride(PropModel *arg0, u8 arg1);
// TODO: mapTreeSetDistanceOverride has no documented signature but has been matched
void mapResolveNodeAssets(void);
// TODO: mapTreeResolveNodeAssets has no documented signature
void renderEntryPurgeObject(Actor *arg0);
u8 mapPurgeNodeList(void *arg0, void *arg1, u8 arg2);
// TODO: mapTreePurgeNodeList has no documented signature but has been matched
void mapDistributeEntries(void *arg0);
// TODO: mapTreeDistributeEntries has no documented signature but has been matched
// TODO: mapTreeFrameUpdate has no documented signature
// TODO: mapNodeBoxInFrustum has no documented signature but has been matched
void planeFromTwoPoints(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
// TODO: mapBspBoxInFrustum has no documented signature
// TODO: boxMinCornerDistance has no documented signature
// TODO: clipPolyToBox has no documented signature
// TODO: clipPolyAgainstAxis has no documented signature
s32 clipVertexTestAxis(s16 *arg0, u8 arg1, f64 arg3, u8 arg4);
void clipVertexAppend(void *arg0, s32 *arg1, s32 arg2);
// TODO: clipEdgeIntersectAxis has no documented signature but has been matched
// TODO: mapBspPlaneSideTest has no documented signature
// TODO: mapBspPlaneDistanceCheck has no documented signature
Gfx *mapChunkEmitSegmentCommands(Gfx *dl, u8 arg1);
void mapChunkAnimateTextures(u8 arg0);
void mapChunkFreeHiddenBuffers(void);
void mapHeaderLoad(MapGeometryHeader *arg0);
void renderEnableOnePrimitiveMode(void);
void mapRelocateOffsetTable(s32 arg0);
s32 mapGetSoundEmitters(s32 *arg0);
// TODO: displayListResolveTextureImages has no documented signature
// TODO: mapTreeRelocate has no documented signature
// TODO: matrix3SwapRows has no documented signature
// TODO: matrix3InvertEliminateRest has no documented signature
// TODO: matrix3Invert has no documented signature
// TODO: matrix4NormalizeProjective has no documented signature
// TODO: matrix4Invert has no documented signature

// global_asm/code_35000.c
void renderEntryListsReset(void);
s32 renderEntryIsTranslucent(u8 arg0, Struct80652374_arg0_unk0 *arg1);
void renderEntryListFreeTranslucent(void);
Chunk14 *renderEntryAddOrUpdate(Chunk14 *arg0, u8 arg1, PropModel *arg2, f32 arg3, f32 arg4, f32 arg5, s16 arg6, s16 arg7, u8 arg8, s16 arg9, u8 argA);
Chunk14 *renderEntryRemove(Chunk14 *arg0, PropModel *arg1, u8 arg2, u8 *arg3);
void renderEntryListFree(Chunk14 *current);
Chunk14 *renderEntryListPurgeUntouched(Chunk14 *arg0);
void renderEntryListClearTouched(Chunk14 *current);
void renderEntrySetDistanceOverride(Chunk14 *arg0, PropModel *arg1, u8 arg2, u8 arg3, s8 *arg4);
// TODO: renderEntryListSortByDistance has no documented signature
Gfx *renderEntryListBuildDisplayList(Gfx*, Struct80630B70 *, f32, f32, f32, s32, s16, u8);
// TODO: renderActorEntryBuildDisplayList has no documented signature
void actorBuildModelMatrix(Actor *arg0, f32 arg1[4][4]);
void actorBuildModelMatrixFromAngles(Actor *arg0, f32 arg1[4][4], f32 arg2, f32 arg3, f32 arg4);
void renderActor(Actor *arg0, u8 arg1);

// global_asm/code_36880.c
void modelSkipListClear(void);
void modelSkipListAdd(s16 arg0);
s32 modelSkipListContains(s16 arg0);
s16 modelTypeCountGet(u8 arg0);
void modelTypeCountsInit(void);
s32 modelTypeCountBeforeMap(u8 map);
s32 modelTypeIsCounted(u16 arg1);
// TODO: modelAssetGetSubtables has no documented signature
s16 modelSlotsAllocate(Maps arg0, u8 arg1);
// TODO: modelSlotsLoadMap has no documented signature
void modelNodeListSyncFlags(Chunk14 *arg0);
s32 modelTypeAllowedOnMap(s32 arg0, s32 arg1);
s32 modelSlotFindByType(s32 objectType, s32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, s16 *arg5, s16 *arg6);
s16 modelSlotAppend(s32 arg0, f32 x, f32 y, f32 z, f32 arg4, u8 arg5);
// TODO: modelSlotInit has no documented signature
void modelFlagsApplyMapPairs(s16 arg0, u8 *arg1);
void modelFlagsApplyState(s16 arg0, s16 arg1, u8 *arg2);
// TODO: modelApplyMapOverrideValue has no documented signature but has been matched
u8 groundSurfaceTypeAt(f32 arg0, f32 arg1, f32 arg2);
void modelSlotUpdateGroundCoords(s16 arg0, u8 arg1);
// TODO: modelSlotBuildProxPaths has no documented signature
// TODO: modelSlotBuildVertPosList has no documented signature
void modelPosNodeListFree(GlobalASMStruct83 *arg0);
void modelSlotGetNodePos(s32 arg0, u8 arg1, s32 boneIndex, f32* x, f32* y, f32* z);
// TODO: modelSlotGetNodeMatrix has no documented signature
// TODO: modelSlotBuildNodePosList has no documented signature
void modelLinkedNodeListFree(Prop_unk74 *arg0);
void modelSlotClearTail(s32 arg0);
void modelSlotUpdateTailKey(s32 arg0, u8 arg1, u8 arg2, u8 arg3);
// TODO: modelSlotBuildTriangleBuffer has no documented signature
void bboxExpandFromTriangle(f32 *arg0, f32 *arg1);
// TODO: boundsTransformToAabb has no documented signature but has been matched
// TODO: modelTriangleTransform has no documented signature but has been matched
void modelSlotTriBufferRelease(Prop_unk48 *arg0);
void modelSlotBuildTriangleBufferThunk(s32 arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8);
void modelSlotLinkTexAnimTextures(Prop_unk24 *arg0, Prop *arg1);
// TODO: modelSlotInitTexAnimNodes has no documented signature
void modelSlotSetNodeScrollSpeed(s32 arg0, s16 arg1, s16 arg2, s16 arg3);
void modelSlotGetNodeScrollSpeed(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
void modelSlotAccessNodeScrollSpeed(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5, u8 arg6);
void modelNodeAccessScrollSpeed(PropModel50_B8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 *arg4, s16 *arg5, u8 arg6);
void modelSlotSetNodeAnimMode(s32 arg0, s16 arg1, u8 arg2);
void modelSlotGetNodeAnimMode(s32 arg0, s16 arg1, u8 *arg2);
void modelSlotAccessNodeAnimMode(s32 arg0, s16 arg1, u8 arg2, u8 *arg3, u8 arg4);
void modelNodeAccessAnimMode(PropModel50_B8 *arg0, s16 arg1, u8 arg2, u8 *arg3, u8 arg4);
void modelSlotSetNodeFrame(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
void modelNodeSetFrame(PropModel50_B8 *arg0, s16 arg1, s32 arg2, s32 arg3);
// TODO: dlFindTextureCommands has no documented signature
s32 dlLengthToEndDL(Gfx *dl);
// TODO: modelQuadBuildOutput has no documented signature
// TODO: modelSlotLoadAssetTextures has no documented signature
// TODO: modelSlotClearAssetTextures has no documented signature but has been matched
void modelSlotsFreeAll(void);
void modelSlotFreeByIndex(s32 arg0, u8 arg1);
void modelSlotGetTransformVectors(s32 arg0, f32 *x, f32 *y, f32 *z, f32 *xRot, f32 *yRot, f32 *zRot, f32 *scale, f32 *arg8, u8 arg9);
// TODO: modelSlotTransformBoundsAndNodes has no documented signature
s32 activeActorBoxOverlapTest(f32 x1, f32 y1, f32 z1, s16 x2, s16 y2, s16 z2, u16 arg6);
void modelSlotSetDistanceOverride(s32 arg0, u8 arg1, u8 arg2);
void modelSlotFreeTexAnimNodes(Prop *arg0);
void modelSlotFreeTexAnimBuffers(PropModel *arg0, u8 arg1);
void modelSlotFreeAssetTextures(PropModel *arg0, u8 arg1);
void modelSlotFreeNestedBuffer(s32 arg0, u8 arg1);
// TODO: modelSlotFreeAssetEntry has no documented signature but has been matched
void displayListFreeQueueReset(void);
void displayListFreeQueueAdd(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4);
void displayListFreeQueueProcess(void);
void modelSegmentFreeUnusedTextures(Prop *arg0, Prop_unk24 *arg1, PropModel *arg2);
// TODO: dlFreeUnusedTextures has no documented signature
void modelSlotInitFromAsset(Prop *arg0, s32 propType);
f32 modelTypeGetDefaultScale(s32 arg0);
u8 modelTypeNeedsPrivateAsset(s32 arg0);
void modelSlotReplaceSegment6Commands(Prop *arg0);
// TODO: dlFreeSegmentCommandTextures has no documented signature
// TODO: modelSlotsStepSegmentCommands has no documented signature
// TODO: modelSlotResolveAssetTextures has no documented signature
// TODO: dlResolveNodeTextures has no documented signature
// TODO: renderModelAnimatedSlot has no documented signature
// TODO: renderModelQuadGfx has no documented signature
// TODO: modelKongVisibilityCheck has no documented signature
void modelSlotSetTranslucent(s32 propIndex, u8 arg1, u8 arg2);
// TODO: texAnimUpdateNodes has no documented signature
// TODO: texAnimFindNodeFrame has no documented signature
// TODO: texAnimNodeUpdateBuffers has no documented signature but has been matched
s32 texAnimNodeAdvance(PropModel50_B8 *arg0, s32 *arg1, s32 *arg2);
// TODO: modelCalcFacingAngles has no documented signature
s32 spriteListBuildDisplayChain(Chunk14 *arg0, Chunk14 *arg1, f32 arg2, f32 arg3, f32 arg4);
// TODO: spriteListInsertByTexture has no documented signature
void modelSlotSetScaleXZ(s16 arg0, u8 arg1, f32 arg2);
// TODO: spriteListRender has no documented signature
void modelPendingCountsReset(void);
// TODO: modelPendingQueueInsert has no documented signature
// TODO: modelPendingEntriesProcess has no documented signature
// TODO: modelSlotSerializeAll has no documented signature
// TODO: modelSlotsPackRecords has no documented signature
// TODO: modelRecordFindAndSet has no documented signature but has been matched
// TODO: modelSlotsApplyRecords has no documented signature
void modelSlotOrFlags(s32 arg0, u8 arg1);
void modelSlotClearFlags(s32 arg0, u8 arg1);
s32 modelSlotIsAlphaVisible(s16 arg0);
s16 modelSlotGetType(s16 arg0);
void mapSurfaceEffectsReset(void);
void mapSurfaceEffectInit(s16 arg0);
Gfx *mapSurfaceEffectDraw(Gfx *dl, s16 arg1);
void mapSurfaceEffectsUpdate(void);
void envTextureInitWater(void);
Gfx *envTextureDrawWater(Gfx *dl);
void envTextureUpdateWaterScroll(void);
void envTextureInitAsset565(void);
// TODO: envTextureDrawMipChain has no documented signature
void envTextureUpdateScroll78(void);
void envTextureInitAsset3B7(void);
// TODO: envTextureDrawDualScroll has no documented signature
void envTextureUpdateScroll80(void);
void envTextureInitAsset3B9(void);
Gfx *envTextureDrawLayered(Gfx *dl);
void envTextureUpdateScroll8C(void);
void envTextureInitAsset3BB(void);
Gfx *envTextureDrawFlipbook(Gfx *dl);
void envTextureUpdateScroll98(void);
void envTextureInitAsset3BC(void);
Gfx *envTextureDrawScrollOnly(Gfx *dl);
void envTextureUpdateScrollA0(void);
void envTextureInitAsset3BD(void);
Gfx *envTextureDrawSingleScroll(Gfx *dl);
void envTextureUpdateScrollAC(void);

// global_asm/code_42630.c
void csModelIdTableReset(void);
s16 csModelSlotGetTableIndex(s16 arg0);
s16 csModelIdTableAlloc(s16 arg0, u8 arg1);
void csModelStateSetFirstByte(s16 arg0, s16 arg1);
void csModelStateSetByte(s16 arg0, s16 arg1, s16 arg2);
void csTimerQueueClear(void);
void csTimerQueueAdd(s16 arg0, s16 arg1, s16 arg2);
void csTimerQueueFire(s16 arg0);
// TODO: csScriptLoad has no documented signature
// TODO: csStateFree has no documented signature but has been matched
void csStateInit(Prop_ScriptData *arg0);
void csModelStateSetVars(s32 arg0, void *arg1);
void csStateTickTimers(Prop_ScriptData *arg0);
// TODO: csStateUpdate has no documented signature
void csStateEndUpdate(Prop_ScriptData *arg0);
void csStepAlpha(Prop_ScriptData *arg0);
void csStateIntegrateMotion(Prop_ScriptData *arg0);
// TODO: csCondEval has no documented signature
// TODO: csCmdExec has no documented signature
void csSetDamageCooldownForModel(s16 arg0);
void csSendMsgByActorType(s16 arg0, s16 arg1);
void csSendActorMessagePayload(s16 arg0, s16 arg1);
s32 csModelStateTrySetByte(s16 arg0, s16 arg1, s16 arg2);
void csSetObjectTrackParam(Struct8064199C_arg0 *arg0, s8 arg1, s16 arg2);
s32 csIsPlayerInCutsceneState(void);
void csFreeTrackedModels(void);
void csStateShareScript(s16 arg0, s16 arg1, s16 arg2);
void csSetActorAlphaByType(s16 arg0, s16 arg1, s16 arg2);
void csSetActorScaleFadeByType(s16 arg0, s16 arg1, s16 arg2);
// TODO: csStartCamPath has no documented signature but has been matched
void csCamPathActorUpdate(void);
u8 csPosOnScreenOfNearPlayer(s16 arg0);
u8 csPosWithinRadius(s16 cap, f32 x, f32 y, f32 z);
s32 csPlayerNearPos(s16 arg0);
s32 csPlayerSavedPosNearPos(s16 arg0);
s32 csSpawnNodeNearPos(s16 distance, s16 startSpawnTrigger, s16 endSpawnTrigger);
void csSnapToGround(s16 arg0, s32 arg1);
s32 csCompareVar(f32 *arg0, s16 arg1, s16 arg2);
s32 csEvaluateParamCondition(s16 arg0, s16 arg1);
// TODO: csSetRot has no documented signature but has been matched
// TODO: csSetPos has no documented signature but has been matched
void csCmdSpawnSparkAndLight(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

// global_asm/propScripts.c
void csCmdSpawnFixedNodeEffects(Prop_ScriptData *arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdSpawnSparksAtNodes(Prop_ScriptData *arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdFlickerLight(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s32 arg3);
void csCmdBouncePos(Prop_ScriptData *arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdPeriodicNodeEffect(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s16 arg3);
void csPeriodicPointEffect(s32 arg0, u32 arg1, u32 arg2);
void csCmdBobbingLights(Prop_ScriptData *arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdPeriodicPointEffect(Prop_ScriptData *arg0, s32 arg1, s16 arg2, s16 arg3);
void csCmdPointCycleEffect(Prop_ScriptData *arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdTagBarrelSpawnSmokeAndPuffs(Prop_ScriptData *arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdSpawnBurstAtNodeOrPos(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s16 boneIndex);
void csCmdPeriodicEffectPair(Prop_ScriptData *arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdLightPulse(Prop_ScriptData *arg0, s32 arg1, s16 arg2, s32 arg3);
void csCmdSpawnEffectsAtPos(Prop_ScriptData *arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdPeriodicSfxAlloc(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s16 arg3);
void csCmdNodeSpotLight(Prop_ScriptData *arg0, s16 arg1, s32 arg2, s32 arg3);
// TODO: csCmdStormLightningRain has no documented signature
void csCmdSpawnEffectAtNode(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s32 arg3);
void csSplineLightStep(s32 arg0, s32 arg1, s32 arg2, f32 arg3);
void csCmdSplineLights(void **arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdNodeSpotLightFov(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdSpawnRandomEffectAtPos(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdRandomPointEffects(s32 arg0, s32 arg1, s16 arg2, s16 arg3);
void csCmdGroundPointEffect(s32 arg0, s32 arg1, s16 arg2, s16 arg3);
void csCmdSpawnMultiRingParticles(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdChanceNodeEffect(s32 arg0, s16 arg1, s16 arg2, s16 arg3);
// TODO: csCmdInterpolateFloatPair has no documented signature but has been matched
void csCmdPeriodicIntervalEffects(s32 arg0, s32 arg1, s16 arg2, s32 arg3);
void csCmdSpawnEffectsAtNodeRange(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
void csCmdPeriodicSfx(gASMStruct3 *arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdNodeTargetLights(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdExtraObjectAttach(s32 **arg0, s32 arg1, s16 arg2, s32 arg3);
void csCmdPeriodicProximityEffects(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
// TODO: csCmdPointHitEffectSpawn has no documented signature
// TODO: csCmdPlayerProximityPointCheck has no documented signature
// TODO: csCmdSpawnDirectionalEffects has no documented signature
void csCmdSpawnScaledSphereEffects(s32 arg0, s16 arg1, s16 arg2, s16 arg3);
void csCmdSpawnModelNodeEffects(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdGetModelNodeAndProject(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
void csCmdSpawnRandomJitterEffects(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdSpawnEffectAtRandomNode(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdPointListEffect(Prop_ScriptData *arg0, s32 arg1, s16 arg2, s16 arg3);
void csCmdSpawnFallingSparkles(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdSpawnTumbleBounceRing(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdSpawnOrbitingPuffs(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdBlinkNodeFrames(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s16 arg3);
void csCmdSpawnPointParticles(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
void csCmdSpawnDustPuffs(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
// TODO: csCmdCameraLookAtMatrixUpdate has no documented signature
// TODO: csCmdSpawnOrbitingSparks has no documented signature but has been matched
void csCmdSpawnSphereEffects(s32 arg0, s32 arg1, s16 arg2, s16 arg3);
// TODO: csCmdSpawnPuffBurst has no documented signature
int csIsCamChunk4OrC(void);
// TODO: csCmdSfxFadeLoop has no documented signature
void csCmdSpawnFallingWhiteSparks(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
// TODO: csCmdHubWorldItemsAdjust has no documented signature
void csCmdSpawnRandomNodeParticles(s32 arg0, s32 arg1, s16 arg2, s16 arg3);
void csCmdShowRemainingDigits(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
// TODO: csCmdCameraVectorTargetUpdate has no documented signature
// TODO: csCmdStepSequenceProgress has no documented signature
void csCmdLookupSlotKey(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdSetParam49(GlobalASMStruct49 *arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdModelStepAnimation(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s16 arg3);
void csCmdSetModelSlotByte5F(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
// TODO: csCmdCountdownTimer has no documented signature
void csCmdNop(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdFindSlotIdMatch(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
// TODO: csCmdStepCameraFrac has no documented signature
void csCmdResolveNodePair(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s16 arg3);
void csCmdEnemyGridCellSet(s32 arg0, s16 arg1, s8 arg2, s32 arg3);
s32 csCondSyncActorAnim(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
void csCmdStepMultiModelAnimations(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s16 arg3);
void csCmdFreeModelSlotIndex(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
// TODO: csCmdVarAdd has no documented signature but has been matched
// TODO: csCmdCopyTargetPosSub10 has no documented signature but has been matched
// TODO: csCmdVarIncrement has no documented signature but has been matched
// TODO: csCmdStoreAttachLocalPos has no documented signature but has been matched
// TODO: csCmdTransformSave has no documented signature but has been matched
// TODO: csCmdTransformRestore has no documented signature but has been matched
void csCmdVarSlotDelta(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s16 arg3);
void csCmdPosFromNode(s32 arg0, s32 arg1, s16 arg2, s16 arg3);
void csCmdSlotQueueSelectPlayer(u8 arg0, u8 arg1, s8 arg2, s16 arg3);
void csCmdSetSpawnRespawnHold(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdStepLightColor(s32 arg0, s32 arg1, s16 arg2, s16 arg3);
void csCmdSetCartDamage(s32 arg0, s32 arg1, s8 arg2, s32 arg3);
void csCmdNoop(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdAllocSlotPointer(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdEnableEffectNodes5And6(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdResetEffectNodes5And6(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdEffectNodeStepAlpha(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdSpawnActorNodeByCase(s32 arg0, s32 arg1, s16 arg2, s32 arg3);
void csCmdSetPositionPreset(s32 arg0, s32 arg1, s16 arg2, s32 arg3);
// TODO: csCondVarLess has no documented signature but has been matched
void csCondCollectedSufficientItems(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 csCondWorldHubFlagSet(s32 arg0, s32 arg1, s32 levelIndex, s32 arg3);
u8 csCondActorFacingPos(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 csFindPlayerSlotByModel(s32 arg0, s32 arg1);
s32 csCondFindPlayerSlotByModel(s32 arg0, s16 arg1, s16 arg2, s16 arg3);
u8 csCondIsMpGameMode5(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 csCondDepositItem(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
s32 csCondPlayerNearFixedPoint(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdDecayTargetPosCoord(Prop_ScriptData *arg0, s32 arg1, s16 arg2, s16 arg3);
void csCmdRotXAdjust(Prop_ScriptData *arg0, s32 arg1, s16 arg2, s32 arg3);
void csCmdSpawnFourNodeEntries(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
// TODO: csCmdCamShakeOnAnim has no documented signature but has been matched
// TODO: csCmdPlayAnimSlotB has no documented signature but has been matched
// TODO: csCmdPlayAnimSlot1 has no documented signature but has been matched
void csCmdAllocAnimTracking(s32 **arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdCameraShakeOnModelAnim(void **arg0, s16 arg1, s32 arg2, s32 arg3);
// TODO: csCmdSpawnSparksOnModelAnim has no documented signature but has been matched
void csCmdSpawnPuffsOnModelAnim(s32 **arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdSfxOnAnimChange(s32 **arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdSpawnParticleTrail(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s16 arg3);
void csCmdSetCeilAndFloorAtPos(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s32 arg3);
// TODO: csCmdSineMotionUpdate has no documented signature
// TODO: csCmdBeatSyncAnimation has no documented signature
void csCmdAnimProgressFromCounter(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
// TODO: csCmdAnimProgressFromHubItems has no documented signature but has been matched
void csCmdAnimStepInterpolate(s32 **arg0, s16 arg1, s32 arg2, s32 arg3);
void csCmdFindNearestActorToCamera(Prop_ScriptData *arg0, s32 arg1, s16 arg2, s32 arg3);
// TODO: csCmdPatternBufferMatch has no documented signature
void csSeqMatch(Prop_ScriptData *arg0, s16 arg1, s16 arg2, u8 *array, s32 size, s16 arg5, s16 arg6);
void csCmdSeqMatchPattern4(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s32 arg3);
void csCmdSeqMatchPattern5(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s32 arg3);
void csCmdSeqMatchPattern3(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s32 arg3);
void csCmdSeqMatchPattern4B(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s32 arg3);
// TODO: csCmdRandomizeCutsceneTimer has no documented signature but has been matched
void csCmdSpawnBurstColoredLights(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s16 arg3);
void csCmdSlotQueuePurchaseFlag(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
// TODO: csCmdSumFlagsE6ThroughEA has no documented signature but has been matched
s32 csCondFlags82Or83(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u8 csCondCheckSlotMapIndex(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u8 csCondCheckFrameTimingMap(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u8 csCondCheckKongItems(Prop_ScriptData *arg0, s16 arg1, s16 arg2, s16 arg3);
s32 csCondCheckAllKongs(s32 arg0, s16 arg1, s32 arg2, s32 arg3);
// TODO: csEffectBobAndPulseUpdate has no documented signature but has been matched
void csCmdSpawnActorAtPoint(s32 arg0, s32 arg1, s16 arg2, s32 arg3);
u8 csCondAudioFlag(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
// TODO: csCondActorInFront has no documented signature
s32 csCondTrue(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void csCmdSetFlag1C1Or1C2(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u8 csCondKongHasHubItems(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u8 csCondCountFlags261Ge4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

// global_asm/code_54150.c
// TODO: modelSlotAllocAnimBuffers has no documented signature
// TODO: modelSlotDataSize has no documented signature
void modelSlotCopyData(void *arg0, s16 arg1);
void modelSlotFree(Prop_unk78 *arg0);
u8 modelSlotStepAnimations(s16 arg0);
void modelAnimEntryStep(s32 arg0);
// TODO: modelAnimEntryBuildNodeMatrices has no documented signature
void modelAnimEntryQueueMatrixCopies(void *arg0, void *arg1);
// TODO: modelAnimEntryBuildKeyMatrix has no documented signature
// TODO: modelAnimEntryAdvance has no documented signature
void mtxCopyQueueReset(void);
void mtxCopyQueuePush(Prop_unk78 *arg0, void *arg1, void *arg2);
void mtxCopyQueueCancelDest(Prop_unk78 *arg0);
void mtxCopyQueueCancelGroup(Prop_unk78 *arg0);
void mtxCopyQueueFlush(Prop_unk78 *arg0);
void modelAnimEntrySetUnk13(s16 arg0, s16 arg1, u8 arg2, f32 arg3);
void modelAnimEntryStart(s16 arg0, s16 arg1, s16 arg2);
void modelAnimEntryStop(s16 arg0, s16 arg1);
void modelAnimEntryClearTime(s16 arg0, s16 arg1);
void modelAnimEntrySetUnkC(s16 arg0, s16 arg1, s16 arg2);
s16 modelAnimEntryGetUnkC(s16 arg0, s16 arg1);
void modelAnimEntrySetTime(s16 arg0, s16 arg1, s16 arg2, f32 arg3);
void modelAnimEntrySetUnkF(s16 arg0, s16 arg1, s16 arg2);
void modelAnimEntrySetUnk10(s16 arg0, s16 arg1, s16 arg2);
void modelAnimEntryResetFrame(s16 arg0, s16 arg1, s16 arg2);
void modelAnimEntrySetUnk12(s16 arg0, s16 arg1, s16 arg2);
u8 modelAnimEntryIsActive(s16 arg0, s16 arg1);
void modelAnimEntryGetState(s16 arg0, s16 arg1, s16 *arg2, f32 *arg3, u8 *arg4);

// global_asm/code_55B20.c
// TODO: mapChunkAllocLists has no documented signature
// TODO: mapChunksInitFromMapData has no documented signature
// TODO: mapFaceBuildTriangleFan has no documented signature
// TODO: mapChunkBuildCellTable has no documented signature
u8 mapChunkIsInUse(s16 arg0);
void mapChunkSetEnabled(s16 arg0, u8 arg1);
void mapPortalSlotSetEnabled(s16 arg0, u8 arg1, u8 arg2);
// TODO: mapGridTriangleBuildPlane has no documented signature
void mapChunkResetFlags(void);
void mapChunkClearBounds(void);
s32 mapChunkContainsPoint(s16 arg0, s16 arg1, s16 arg2);
// TODO: mapChunkUpdateEntryNode has no documented signature but has been matched
void mapChunkMarkRenderEntry(PropModel *arg0, u8 arg1);
u8 mapChunkPurgeNodeList(PropModel *arg0, s16 *arg1, u8 arg2);
void mapChunkClearNodeFlags(u8 arg0);
void mapChunkFreeNodeLists(u8 arg0);
void mapChunkRebuildNodeLists(f32 arg0, f32 arg1, f32 arg2, u8 arg3);
void mapChunkResolveNodeAssets(void);
void mapChunkBuildSpriteChains(f32 arg0, f32 arg1, f32 arg2, u8 arg3);
void mapChunkUpdateModelNodes(void);
u8 mapChunkCheckActorCollision(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4);
s32 mapPointIsInRenderedChunk(f32 arg0, f32 arg1, f32 arg2);
u8 mapChunkIsVisible(s16 arg0);
u8 mapChunkIsActive(s16 arg0);
u8 mapChunkIsVisibleForPlayer(s16 arg0, s16 arg1);
s16 mapChunkFindAtPoint(f32 arg0, f32 arg1, f32 arg2, s16 arg3);
void mapCellFindAtPoint(f32 arg0, f32 arg1, f32 arg2, s16 arg3, s16 arg4, s16 *arg5);
s16 mapChunkFindByPosition(f32 arg0, f32 arg1, f32 arg2, s16 arg3);
s32 mapFloorHeightIsBetter(f32 arg0, f32 arg1, f32 arg2);
s32 mapChunkFindNodeAtPoint(f32 arg0, f32 arg1, f32 arg2, s16 chunkIndex, s8 *arg4, f32 *arg5);
s32 mapNodeBoxContainsPoint(Chunk78_7C *arg0, f32 arg1, f32 arg2);
u8 mapNodeTriangleContainsPoint(Chunk78_7C *arg0, f32 arg1, f32 arg2);
void mapChunkActivate(s16 chunkIndex);
void mapChunkSetIndexOverride(u8 arg0);
void mapChunkFrameUpdate(f32 arg0, f32 arg1, f32 arg2);
// TODO: mapChunkLoadAssetRefs has no documented signature
void mapChunkReleaseAssets(Gfx *dl, Gfx *arg1);
void mapChunkRequestStreaming(s16 index);
// TODO: mapChunkUpdateAssetStreaming has no documented signature
void mapChunkRenderNodes(f32 arg0, f32 arg1, f32 arg2);
void mapChunkBuildClipFrusta(f32 arg0, f32 arg1, f32 arg2);
// TODO: mapScreenRectBuildFrustum has no documented signature
void mapTriggerCollectZonesAtPoint(f32 arg0, f32 arg1, f32 arg2);
void mapTriggerApplyZones(f32 arg0, f32 arg1, f32 arg2);
void mapCellSetFlag(s32 arg0, u8 arg1);
// TODO: mapTriangleHeightAtPoint has no documented signature
// TODO: mapTriangleBoundsContainPoint has no documented signature but has been matched
// TODO: mapTriangleContainsPoint has no documented signature
void mapCellUpdateVisibility(f32 arg0, f32 arg1, f32 arg2, s32 arg3);
void mapChunksApplyLights(f32 arg0, f32 arg1, f32 arg2);
void mapChunkFreeIdleBuffers(void);
void mapChunkReleaseAndAdvance(void);
s32 mapPortalChunkStackContains(s16 arg0, s32 arg1);
// TODO: mapChunksRender has no documented signature
// TODO: mapChunkEmitLayerDisplayLists has no documented signature
void mapChunkEffectSetFlag(s16 arg0, s16 arg1, u8 arg2, u8 arg3);
// TODO: mapChunkTraversePortals has no documented signature
// TODO: mapPortalIsUnblocked has no documented signature
void mapVisiblePortalAdd(s32 arg0);
void mapVisibleChunkAdd(s16 arg0);
u8 mapGridPointEmit(s32 arg0, f32 arg1, f32 arg2, f32 arg3);
// TODO: mapGridQuadContainsPoint has no documented signature
// TODO: mapGridPointBuildVectors has no documented signature
void mapGridPlaneProjectPoint(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 *arg4, f32 *arg5, f32 *arg6);
void mapRectIntersect(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8, s32 *arg9, s32 *argA, s32 *argB);
s32 mapRectOverlapTest(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8, s32 *arg9, s32 *argA, s32 *argB);
u8 mapGridPointPlaneDistanceWithin(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4);
// TODO: mapGridQuadClipToFrustum has no documented signature
// TODO: mapPolyClipToFrustumPlane has no documented signature
void mapFrustumPlaneIntersectEdge(f32 arg0[4][4], f32 arg1[4][4], s32 arg2, f32 arg3[4][4]);
void mapPolyProjectToScreenRect(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4);
void mapLoadNodeAsset(s32 fileIndex);
// TODO: mapNodeAssetParse has no documented signature
s16 mapPortalCollectTargets(s8 arg0, u8 *arg1, s16 arg2);
void mapSearchTableReset(void);
void mapSearchTableAddProbe(s32 arg0, s16 arg1, s16 arg2, s16 arg3);
void mapSearchTableUpdateVisibility(void);
u8 mapSearchTableGetValue(s32 arg0);
void mapSetClipBounds(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
s32 mapPointOutsideClipBounds(f32 arg0, f32 arg1, f32 arg2, u8 arg3, u8 arg4);

// global_asm/done/code_5DE10.c
void fogSetParams(u8 arg0);
u8 fogGetEnabled(void);
Gfx *fogApply(Gfx *dl);
Gfx *fogRender(Gfx *dl);

// global_asm/done/code_5E020.c
void hashTableInit(void);
void hashTableClear(void);
void hashTableInsert(s32 arg0, s32 arg1);
s32 hashTableLookup(s32 arg0);
void hashTableRemove(s32 arg0);
s32 hashTableHashKey(s32 arg0);
void hashTableTraverse(void);
void hashTableTraverseDuplicate(void);

// global_asm/code_5E2F0.c
void lightSetFlags(u8 arg0);
void lightSetTargetId(s16 arg0);
void lightSetRadius(s16 arg0);
void lightGetColor(f32 *arg0, f32 *arg1, f32 *arg2, s16 arg3);
void lightSetColor(f32 arg0, f32 arg1, f32 arg2, s16 arg3);
void lightCopyTargetColors(s16 arg0);
void lightSetTargetColor(f32 arg0, f32 arg1, f32 arg2, s16 arg3);
// TODO: lightLerpColors has no documented signature
void lightInitGlobals(void);
void lightClearCount(void);
void lightClearActiveCount(void);
void lightSetFovAngles(f32 arg0, f32 arg1);
void lightSetDistanceThreshold(u16 arg0);
void createLight(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, f32 radius, u8 arg7, u8 red, u8 green, u8 blue);
// TODO: lightApplyToActors has no documented signature
s16 lightCollectVolumesInBounds(f32 arg0, f32 arg1, f32 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s32 arg9, s8 *argA);
void lightAddDedupEntry(s16 arg0);
// TODO: lightCheckVolumeBounds has no documented signature
// TODO: lightCheckPlayerDistance has no documented signature but has been matched
void lightSampleColorAtPosition(f32 arg0, f32 arg1, f32 arg2, s16 arg3, u8 *arg4, u8 *arg5, u8 *arg6, s16 arg7);

// global_asm/code_61690.c
// TODO: lightApplyToVertices has no documented signature

// global_asm/code_61AA0.c
void renderSetSegment6Override(u8 arg0);
void renderReplaceSegment6Commands(Gfx *dl, Gfx *endDL);
void renderCalcPlayerDistanceAlpha(f32 arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4, s16 *arg5);
f32 renderAdjustActorDistance(s16 arg0, f32 arg1);
Gfx *renderSetSegment6AndFog(Gfx *dl, s16 arg1, u8 arg2);
f32 renderScaleDistanceByFov(f32 arg0);
void billboardCacheInit(void);
void billboardCacheEvictStale(void);
void billboardSetFlags(u16 arg0);
void billboardSubmit(Actor *actor, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, u8 arg6, s16 arg7, u8 arg8, s16 arg9, f32 arg10);
// TODO: billboardSetVertex has no documented signature but has been matched
// TODO: billboardRenderQueued has no documented signature
void matrixCacheInit(s32 arg0);
s32 mapIsBonusOrSpecial(void);
void matrixCacheResetStats(void);
// TODO: matrixCacheLookup has no documented signature
// TODO: matrixCacheInsert has no documented signature
u8 matrixCacheEvict(u8 arg0, s16 arg1);
s32 matrixCacheDecayLimit(void);
s32 matrixCacheHash(s32 arg0, s16 arg1, u8 arg2);
void matrixCacheSetDefaultLimit(void);
void matrixCacheRestoreLimit(void);

// global_asm/code_63810.c
// TODO: lightQueueKeyframed has no documented signature
void lightFlushQueued(void);
void actorSetTargetSlotByte(s32 arg0, u8 arg1);

// global_asm/code_63EC0.c
// TODO: effectWaterInitNodes has no documented signature
void effectNodeSetTargetPosition(s32 arg0, f32 arg1, f32 arg2, f32 arg3);
void effectNodeApproachTargetPos(GlobalASMStruct58 *arg0);
u8 effectGetTableFlag(GlobalASMStruct58 *arg0);
void effectUpdateNodes(void);
void effectWaterUpdateMeshes(f32 arg0, f32 arg1, f32 arg2, u8 arg3);
void effectNodeComputeBounds(GlobalASMStruct58 *arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4, f32 arg5[4][4], s32 arg6);
// TODO: effectCheckTargetActive has no documented signature but has been matched
// TODO: effectWaterApplyLights has no documented signature
// TODO: effectWaterRenderSurfaces has no documented signature
// TODO: effectWaterSetScissor has no documented signature but has been matched
// TODO: effectWaterBuildMeshGdl has no documented signature
// TODO: effectWaterSetMeshHeightsAlpha has no documented signature
// TODO: effectWaterSetMeshColors has no documented signature
// TODO: effectWaterGetHeightAt has no documented signature
// TODO: effectWaterSetMeshPositionsUV has no documented signature
s32 mathBitwiseNot(s32 arg0);
// TODO: effectUpdateAndDispatch has no documented signature
void effectNodeSetSubVal(s32 arg0, u8 arg1);
void effectNodeSetUnk4A(s32 arg0, u8 arg1);
u8 effectNodeGetUnk4B(s32 arg0);
void effectNodeSetUnk4B(s32 arg0, u8 arg1);
void effectNodeSetTargetAndStep(s32 arg0, f32 arg1, f32 arg2);
void effectNodeAddTargetAndStep(s32 arg0, f32 arg1, f32 arg2);
void effectNodeCopyValues(f32 *arg0);
void effectNodeSetValues(f32 *arg0);
f32 effectNodeGetValue(s32 arg0);
void waterRippleStart(f32 x, f32 y, f32 z, f32 arg3, f32 arg4, f32 arg5);
void waterRippleStep(void);
void waterRippleStop(void);
void effectInitTextureTableRGBA32(u8 arg0);
// TODO: effectBuildGdlTexture32x32RGBA has no documented signature
// TODO: effectBuildGdlTexture32x32RGBAWithPrim has no documented signature
// TODO: effectNodeStepUVAndPos has no documented signature but has been matched
void effectInitTextureTableCI4(u8 arg0);
// TODO: effectBuildGdlTexture64x64CI4 has no documented signature but has been matched
// TODO: effectNodeUpdateAlphaOffset has no documented signature but has been matched
void effectInitTextureTable0(u8 arg0);
Gfx *effectBuildMipmapGdl(Gfx *dl, s32 arg1, u8 arg2);
void effectNoopCallback1(s32 arg0);
void effectInitTextureTable1(u8 arg0);
void effectBuildMipmapGdlWrapper(Gfx *dl, s32 arg1, u8 arg2);
void effectNoopCallback2(s32 arg0);
void effectInitTextureTable2(u8 arg0);
Gfx *effectBuildMipmapGdlDup(Gfx *dl, s32 arg1, u8 arg2);
void effectNoopCallback3(s32 arg0);
void effectInitTextureTable3(u8 arg0);
// TODO: effectBuildSingleTextureGdl has no documented signature but has been matched
void effectInitTextureTable4(u8 arg0);
// TODO: effectBuildSingleTextureGdlDup has no documented signature but has been matched
void effectInitTextureTableDual(u8 arg0);
// TODO: effectBuildMultiBlockTextureGdl has no documented signature
// TODO: effectNodeUpdateDualAlphaOffset has no documented signature but has been matched

// global_asm/code_67890.c
// TODO: actorTargetTableLoad has no documented signature
s32 actorTargetTableHasPortalSlot(s32 arg0);
void actorCalculateTargetDistancesAndAngles(f32 arg0, f32 arg1, f32 arg2);
Gfx *renderDepthSortedTargets(Gfx *dl);
Gfx *renderTargetQuad(Gfx *dl, s32 arg1);

// global_asm/code_684C0.c
void triggerZoneInit(MapGeometryHeader *arg0);
void triggerZoneCheckEntry(Actor *arg0);
s32 triggerZoneContainsActor(Actor *arg0, GlobalASMStruct83 *arg1);
// TODO: triggerZoneSpawnTrigger has no documented signature but has been matched
void triggerZoneUpdate(void);
void triggerZoneRemoveSpawned(Actor *arg0);

// global_asm/done/code_68960.c
void mapUpdateFogDistance(f32 *arg0, s16 arg1);

// global_asm/code_68AA0.c
void actorInitTargetEntries(void);
u8 mapObjectIsTargetType(s16 propIndex);
void actorTargetEntriesUpdateSfx(u8 arg0, u8 arg1, u8 arg2, f32 arg3);

// global_asm/done/code_68EA0.c
void modelEmittersInit(void);
void modelEmitterApplyOffset(s32 arg0, s32 arg1, f32 arg2);
void modelEmitterSetPosition(s16 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
void modelEmitterDisable(s16 arg0);
s32 modelTypeIsEmitter(s16 arg0);
void modelEmittersUpdate(void);
void modelEmitterSpawnJitterParticle(s16 arg0);
void modelEmitterSpawnScaledParticle(s16 arg0);

// global_asm/done/code_699B0.c
void particleFindPathIndices(s16 arg0);
void particleSpawnPathTrail(void);

// global_asm/code_69E60.c
void actorStepPhysics(Actor *arg0, s16 arg1, s16 arg2);
void actorApplyVelocity(Actor *arg0);
void actorApplyVelocityCustom(Actor *arg0, f32 arg1, f32 arg2);
void actorSkipFloorSnap(void);
u8 actorGetFloorSnapped(void);
void actorUpdateFloorContactAndTilt(Actor *arg0, f32 arg1);
u8 actorFloorIsReflective(Actor *arg0);
void actorEnableShadowTiltAndPushOut(Actor *arg0);
f32 mathAngleBetweenPointsDeg(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s16 mathAngleDiscrete(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
s16 mathAngleBetweenPoints2D(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
f32 mathAngleBetweenPointsRad(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
f32 mathCalculatePitchAngle(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s16 arg6);
LedgeInfo *actorSub140CreateFromModel(Actor *arg0);
void actorUpdatePositionAndSub140(Actor *arg0);
void collisionBuildCellTable(MapGeometryHeader *arg0);

// global_asm/code_6AF80.c
void collisionSetQueryMode(u8 arg0);
void collisionQueryActorFloor(Actor *arg0, void *arg1, void *arg2, void *arg3, void *arg4, u8 arg5);
u8 collisionCheckActorFloor(Actor *arg0, f32 x, f32 y, f32 z, f32 *arg4);
void collisionClearFlags(void);
u8 collisionGetFloorSource(void);
u8 collisionFindFloorAtPoint(Actor *arg0, f32 x, f32 y, f32 z, void *arg4, void *arg5, void *arg6, void *arg7, u8 arg8);
u8 collisionGetHitStatus(void);
u8 collisionGetHazardFloorContact(void);
u8 collisionGetHazardFloorKind(void);
u8 collisionIsBelowHazardSurface(void);
u8 collisionGetVoidFloorContact(void);
void collisionGetFloorTilt(s16 *arg0, s16 *arg1);
u8 collisionGetFloorTriSurface(void);
u8 collisionIsFloorGrabbable(void);
void collisionStoreSurfaceNormalAngles(s32 arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4, u8 arg5, u8 arg6);
void collisionCheckSlopeAngle(f32 arg0, f32 arg1, u8 arg2, Actor *arg3, u8 arg4);
s32 collisionGetFloorTriangleNormal(f32 arg0, f32 arg1, u8 arg2, u8 arg3);
s32 collisionPickCloserFloor(f32 arg0, f32 arg1, f32 arg2, u8 arg3);
s32 collisionCheckGroundAtPoint(f32 arg0, f32 arg1, f32 *arg2);
u8 collisionGetWaterSurface(f32 *arg0);
u8 collisionGetFloorLightLevel(void);
u8 collisionTestSubmeshBoundary(f32 arg0, f32 arg1, f32 *arg2, s32 arg3);
s32 collisionTestGridMeshHeight(f32 arg0, f32 arg1, f32 *arg2, s32 arg3);
f32 collisionTriangleHeightAtXZ(void *arg0, f32 arg1, f32 arg2);
#ifdef TARGET_PC
u8 collisionTestStaticMeshFloor(f32 arg0, f32 arg1, f32 *arg2, s32 actor);
#else
u8 collisionTestStaticMeshFloor(f32 arg0, f32 arg1, f32 *arg2); // 4th arg (actor) left in a3 by the caller
#endif
s32 collisionTestHardcodedFloorPlane(f32 *arg0, f32 arg1, f32 arg2, f32 *arg3);
// TODO: collisionRecordTriangleS has no documented signature but has been matched
void collisionCellEnsureLoaded(s32 arg0);
void collisionCellPurgeExpired(void);
void collisionCellClearActorRefs(s32 arg0);
// TODO: collisionCheckTriangleWindingS16 has no documented signature but has been matched
// TODO: collisionStoreTriangleNormalAnglesS16 has no documented signature
// TODO: collisionCheckTriangleXZBoundsS16 has no documented signature but has been matched
// TODO: collisionPointInTriangleXZS16 has no documented signature
u8 collisionTestDynamicActorFloor(void *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 *arg5);
void collisionRecordTriangleF(s32 arg0, f32 arg1);
s32 collisionCheckSurfaceFilter(u8 arg0, u8 *arg1);
// TODO: actorCheckNearbyNodeInteractions has no documented signature but has been matched
// TODO: collisionStoreTriangleNormalAnglesF32 has no documented signature
s32 collisionCheckTriangleWindingF32(f32[4][4]);
// TODO: collisionAttachActorToObjectNode has no documented signature but has been matched
void actorUpdateSubnodeRotationAndMtx(Actor *arg0);
// TODO: collisionCheckBoundingBoxXZ has no documented signature but has been matched
// TODO: collisionCheckBoundingBoxY has no documented signature but has been matched
// TODO: collisionCheckTriangleBoundingBoxXZ has no documented signature but has been matched
// TODO: collisionCheckTriangleContainsPointXZ has no documented signature
// TODO: collisionTestActorBoxFloor has no documented signature
void collisionRecordBoxTriangle(Struct8066AC10 *arg0, f32 arg1);
// TODO: collisionTransformPointToActorLocal has no documented signature
// TODO: collisionTransformPointByActorMtx has no documented signature
// TODO: collisionCheckBoxTriangleBoundsXZ has no documented signature
// TODO: collisionCheckBoxTriangleContainsPointXZ has no documented signature
// TODO: collisionCheckBoxTriangleWinding has no documented signature
void collisionStoreBoxTriangleNormalAngles(s32 arg0, Struct8066AC10 *arg1, s32 arg2);
void assetInitTables(void);
void assetInflateAndFree(void *arg0, s32 arg1);
void dmaDrainQueueAndFreeBuffer(void);
s32 assetGetRomAddress(s32 pointerTableIndex, s32 fileIndex);
s32 assetGetCachedSizeOrResolve(s32 pointerTableIndex, s32 fileIndex);
void assetSetLoadPersistent(void);
void assetSetLoadPool(s32 arg0);
void *getPointerTableFile(enum pointertable_e pointerTableIndex, s32 fileIndex, u8 arg2, u8 arg3);
void assetSetImmediateFree(void);
void assetFreeBuffer(void *arg0, s32 arg1, s32 arg2);
void assetSetTableEntry(s32 arg0, s32 arg1, s32 arg2);
s32 assetResolveRomRange(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3);
s32 assetGetTableEntry(s32 pointerTableIndex, s32 fileIndex);
void assetEnsureTableLoaded(s32 pointerTableIndex);
// TODO: assetRefBstCountNodes has no documented signature but has been matched
void assetRefBstLookupByHash(s32 arg0, s32 arg1, s32 arg2);
// TODO: assetRefBstLookupOrAssert has no documented signature but has been matched
void assetRefBstInsertByHash(u32 arg0, s32 pointerTableIndex, s32 arg2);
// TODO: assetRefBstInsert has no documented signature but has been matched
s32 assetRefBstLookupAndDecrementByHash(void *arg0);
void assetFreeHistorySearch(s32 arg0, u8 *arg1, u16 *arg2, s32 *arg3);
void assetFreeHistoryAppend(s32 arg0, u8 arg1, u16 arg2);
// TODO: assetRefBstLookupAndDecrement has no documented signature but has been matched
void assetRefBstDeleteByHash(s32 arg0, s32 arg1, s32 arg2);
// TODO: assetRefBstDelete has no documented signature but has been matched
// TODO: assetRefBstExtractMin has no documented signature but has been matched
void assetRefBstRebalanceAll(void);
void assetRefBstRebalanceBucket(s32 arg0);
// TODO: assetRefBstFreeTree has no documented signature but has been matched
// TODO: assetRefBstBuildBalanced has no documented signature but has been matched
// TODO: assetRefBstFlatten has no documented signature
// TODO: assetRefBstSortFlatItems has no documented signature
u32 assetRefBucketIndex(u32 arg0);

// global_asm/code_70FD0.c
// TODO: collisionBuildSlotBoxes has no documented signature but has been matched
void modelSlotBuildTransformMatrix(s16 arg0, s8 arg1, f32 (*arg2)[4]);
// TODO: modelBuildBoneChainMatrix has no documented signature but has been matched
void collisionTransformNode(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8);
void dynamicBufferFree(Prop_unk28 *arg0);
// TODO: collisionInitStaticCache has no documented signature
// TODO: collisionLoadStaticCell has no documented signature
// TODO: modelSlotExpireNextBuffers has no documented signature
void collisionBufferCacheUpdate(void);
void collisionPurgeExpiredBuffers(void);
// TODO: collisionTransformTriangle has no documented signature but has been matched
// TODO: collisionIsTriangleDegenerate has no documented signature but has been matched
// TODO: collisionTriangleSlopeClass has no documented signature
// TODO: collisionTriangleNormalYaw has no documented signature
// TODO: collisionBuildStaticTri has no documented signature
// TODO: collisionBuildPlane has no documented signature
void actorSub140Free(LedgeInfo *ledgeInfo);
// TODO: actorSub140CreateFromData has no documented signature
void actorSetNodeValue(Actor *arg0, s32 arg1, u16 arg2);
void actorOrNodeFlags(Actor *arg0, s32 arg1, u8 arg2);
void actorClearNodeFlags(Actor *arg0, s32 arg1, u8 arg2);
void actorSetBoxEnableById(Actor *arg0, s32 arg1, u8 arg2);
void actorSetTriangleEnableById(Actor *arg0, s32 arg1, u8 arg2);
LedgeInfo *actorSub140Alloc(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6, void *arg7, s32 arg8);
void actorAppendModelSubNode(Actor *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4);
void actorAppendModelNode(Actor *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5);
void actorFreeModelNodeList(Actor *arg0);
f32 actorGetOrSetNodeScale(Actor *arg0, s32 arg1, f32 arg2);
void actorSetNodeFlag(Actor *arg0, s32 arg1);
void actorClearNodeFlag(Actor *arg0, s32 arg1);
void actorClearAllNodeFlags(Actor *arg0);
LedgeInfo8C *actorGetModelNodeByIndex(Actor *arg0, s32 arg1);
void actorSetCollisionRadius(Actor *arg0, f32 arg1);
void actorSub140SetVectors(Actor *actor, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
void actorUpdateModelMatrices(Actor *arg0);
void actorSub140BuildBoxes(LedgeInfo *arg0);
// TODO: collisionBuildBoxFromMatrix has no documented signature but has been matched
void actorSub140TransformTriangles(LedgeInfo *arg0);
u8 actorSetTargetAngleAndCheck(Actor *arg0, s16 arg1);
u8 actorClearTargetAngle(Actor *arg0, s16 *arg1, s16 *arg2, s8 *arg3);
u8 actorCheckTargetAngle(Actor *arg0, s16 *arg1, s16 *arg2, s8 *arg3);
void actorQueueCollisionCallbacks(Actor *arg0);
// TODO: actorCollideModelSlots has no documented signature
// TODO: actorBuildCollisionHit has no documented signature
// TODO: actorReflectCollisionAngle has no documented signature
s32 actorGetCollisionThreshold(Actor *arg0);
// TODO: modelSlotUpdateFacingTrigger has no documented signature
// TODO: actorResolveModelSlotCollision has no documented signature
// TODO: actorCalcPlaneContactPoint has no documented signature
void actorSetTargetAngleBounds(LedgeInfo *arg0);
u8 actorCheckTargetAngleBounds(Actor *arg0, s16 *arg1, s16 *arg2);
// TODO: actorUpdateFacingAndOffset has no documented signature
void actorUpdateCollisionExtents(Actor *arg0);
// TODO: actorUpdateSubActorOffsets has no documented signature
// TODO: actorComputeBoxNormal has no documented signature
s32 actorGetPlayerThreshold(Actor *arg0);
// TODO: actorUpdateCollisionSpheres has no documented signature
// TODO: actorUpdateNodePositions has no documented signature
u8 getBonePosition(Actor *actor, s32 boneIndex, f32 *x, f32 *y, f32 *z);
void actorGetSubNodePos(Actor *arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4);
// TODO: actorStepSubNodeList has no documented signature
u8 collisionTestSphere(f32 arg0, f32 arg1, f32 arg2, f32 arg3, s16 *arg4, s16 *arg5, u8 arg6, u16 arg7);
// TODO: collisionTestSphereSlots has no documented signature
s16 mathAngleArcProximityScale(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
// TODO: actorCheckPointInAngleArc has no documented signature
s32 actorAngleInArc(Actor *arg0, s16 arg1);
s32 mathAngleInArcWithMargin(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
s32 actorAngleInArcWithMargin(Actor *arg0, s16 arg1, s16 arg2);
s32 mathAngleClampToArc(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16* arg4);
s32 mathAngleClampToArcWithMargin(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 *arg4, s16 arg5);
s32 mathAngleNearestArcPoint(s16 arg0, s16 arg1, s16 arg2);
s16 mathAngleArcMidpoint(s16 arg0, s16 arg1);
void actorTouchSub140Timestamp(Actor *actor);
void actorUpdateMovementFlags(Actor *actor);
u8 actorHasActiveMovementFlags(Actor *arg0);
void actorClearMovementFlags(Actor *arg0);
void actorSetCameraBoundaryMode(s32 arg0);
s32 actorCheckCameraBoundaryCondition(s8 arg0);
void actorBoundaryStub(void);
void actorRng(void);

// global_asm/code_77B90.c
// TODO: func_global_asm_80672E90 has no documented signature
// TODO: func_global_asm_80672EBC has no documented signature
// TODO: func_global_asm_80672F94 has no documented signature
// TODO: func_global_asm_806730A4 has no documented signature
// TODO: func_global_asm_80673240 has no documented signature
// TODO: collisionBuildHitBox has no documented signature
// TODO: func_global_asm_80673324 has no documented signature
// TODO: func_global_asm_806734E4 has no documented signature
// TODO: func_global_asm_80673708 has no documented signature
// TODO: func_global_asm_806738D0 has no documented signature
// TODO: func_global_asm_806739D8 has no documented signature
// TODO: func_global_asm_80673A40 has no documented signature
// TODO: func_global_asm_80673A94 has no documented signature
// TODO: func_global_asm_80673B78 has no documented signature
// TODO: func_global_asm_80673C34 has no documented signature
// TODO: func_global_asm_80673D48 has no documented signature
// TODO: func_global_asm_80673FDC has no documented signature
// TODO: func_global_asm_80674080 has no documented signature
// TODO: func_global_asm_80674150 has no documented signature
// TODO: func_global_asm_806742C0 has no documented signature
// TODO: func_global_asm_80674330 has no documented signature
// TODO: func_global_asm_8067443C has no documented signature
// TODO: func_global_asm_806744A8 has no documented signature
// TODO: func_global_asm_8067457C has no documented signature
// TODO: func_global_asm_80674688 has no documented signature
// TODO: func_global_asm_8067470C has no documented signature
// TODO: func_global_asm_80674884 has no documented signature
// TODO: func_global_asm_80674A5C has no documented signature
// TODO: collisionSpheresOverlap has no documented signature

// global_asm/code_79890.c
// TODO: actorCollisionGetNodeHitPoint has no documented signature
void actorCollisionCheckNodeSpheres(Actor *arg0);
// TODO: collisionWorldToNodeLocal has no documented signature
f32 collisionPointToSphereDistance(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void collisionHitRecordAppend(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6);
void collisionHitRecordsFlush(Actor *arg0, Actor *arg1);
// TODO: collisionNodeLocalToWorldXZ has no documented signature
void collisionComputeArcYawBounds(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

// global_asm/done/code_7A510.c
// TODO: actorCollisionProcessHit has no documented signature but has been matched
void actorCollisionRunInteractionTable(Actor *arg0, Actor *arg1);
s32 actorCollisionPatternMatches(s16 arg0, s16 arg1, s16 arg2);
void actorCollisionRecordDefaultHit(Actor *arg0);
void actorApplyDamage(Actor *arg0, Actor *arg1);
// TODO: actorCollisionFindTableEntry has no documented signature but has been matched
void actorCollisionCheckBoundingBoxes(Actor *arg0);
void actorCollisionUpdateNodeFlags(Actor *arg0, u8 arg1);
void actorCollisionOverrideNodeFlagSet(Actor *arg0, u8 *arg1);
void actorInitHealth(Actor *arg0);
void actorInitDamage(Actor *arg0);
u8 actorGetInvulnBlocksDamage(Actor *arg0);
s32 actorTypeStopsPlayerOnContact(s16 arg0);

// global_asm/done/code_7AF60.c
void actorCheckPlayerSmallerThanAttacker(Actor *arg0, Actor *arg1, s32 arg2);
u8 actorTargetIsVulnerable(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2);
u8 actorListHasId2TargetVulnerable(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2);
u8 actorIsDamageFatal(Actor *arg0, Actor *arg1, s32 arg2);
u8 actorsFacingEachOther(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2);
u8 actorIsFacingTarget(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2);
u8 actorIsTargetAbovePitchThreshold(Actor *arg0, Actor *arg1, Actor *arg2);
u8 actorIsTargetFallingFromAbove(Actor *arg0, Actor *arg1, Actor *arg2);
u8 actorIsBelowTargetStationary(Actor *arg0, Actor *arg1, s32 arg2);
u8 actorIsTargetBelowNode(Actor *arg0, Actor *arg1, s32 arg2);
u8 actorListHasId1FacingTarget(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2);
u8 actorListHasId2FacingTarget(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2);
u8 actorHitTargetNode1(s32 arg0, s32 arg1, Struct80676CB0 *arg2);
u8 actorHitTargetNode3(s32 arg0, s32 arg1, Struct80676CB0 *arg2);
u8 actorHitTargetNode5(s32 arg0, s32 arg1, Struct80676CB0 *arg2);
u8 actorHitTargetNode4(s32 arg0, s32 arg1, Struct80676CB0 *arg2);
u8 actorHitTargetNode2(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2);
s32 actorCheckPlayerProximityVertical(Actor *arg0, Actor *arg1, Struct80676CB0 *arg2);
int actorTargetIsGiantKong(s32 arg0, Actor *arg1, s32 arg2);
int actorTargetIsMiniKong(s32 arg0, Actor *arg1, s32 arg2);
u8 actorGiantKongInReach(s32 arg0, Actor *arg1, s32 arg2);
u8 playerIsGiantAgainstEnemy(Actor *arg0, Actor *arg1, Actor *arg2);
u8 playerIsGiantGroundedAgainstEnemy(Actor *arg0, Actor *arg1, Actor *arg2);
u8 playerIsGiantLandingOnEnemy(Actor *arg0, Actor *arg1, Actor *arg2);
u8 actorTargetIsLargeMode(s32 arg0, Actor *arg1, s32 arg2);
u8 actorCheckTargetOnSurfaceOrSmaller(s32 arg0, Actor *arg1, s32 arg2);
u8 actorHitTargetNode1GroundPound(s32 arg0, Actor *arg1, Struct80676CB0 *arg2);
u8 actorListContainsId(Struct80676CB0 *arg0, u8 arg1);

// global_asm/done/code_7BA00.c
void actorTriggerPlayerKnockbackSound(Actor *arg0, Actor *arg1, s32 arg2, s32 arg3);

// global_asm/code_7BBD0.c
u8 actorCheckCollisionsAgainstActiveActors(Actor *arg0, s16 *arg1, s16 *arg2);
// TODO: actorCollisionReflectAndPush has no documented signature
// TODO: actorGetMatrix has no documented signature
// TODO: actorCollisionResolveSurfaceHit has no documented signature
s32 actorIsTargetWithinAngle(s16 arg0, s16 arg1);
s32 actorCheckFacingTarget(Actor *arg0);

// global_asm/code_7CA80.c
void actorInit(void);
void func_global_asm_80677EC8(s32 arg0);
// TODO: actorSpawnFromInfo has no documented signature but has been matched
s32 spawnActor(Actors actorIndex, s32 modelIndex);
s32 actorSpawnSkipTypeInit(s32 arg0);
s32 actorAllocate(u16);
s32 deleteActor(Actor*);
s32 actorQueueOrDespawn(Actor *arg0);
void actorFlushDespawnQueue(void);
void actorRegisterActive(Actor *arg0);
void actorDeregisterActive(Actor *arg0);
void actorDespawnByOwner(Actor *arg0);
void actorFreeImmediate(Actor *arg0);
void actorUpdateSpawnsWrapper(void);
void actorStub7CA80_00(void);
void actorStub7CA80_01(void);
void actorStub7CA80_02(void);
void actorStub7CA80_03(void);
void actorStub7CA80_04(void);
void actorStub7CA80_05(void);
void actorStub7CA80_06(void);
// TODO: actorGlobalCallbacksReset has no documented signature
// TODO: actorUpdateActiveList has no documented signature
// TODO: actorUpdateWhilePaused has no documented signature
void actorUpdateLightingAndFog(void);
void actorPreTick(Actor *arg0);
void actorPostTick(Actor *arg0);
void actorCheckBoundsAndMotion(Actor *arg0);
void actorUpdatePeakHeight(Actor *arg0);
void actorUpdateArcBounds(Actor *arg0);
void actorRiderListFree(Actor *arg0);
void actorRiderListAdd(Actor *arg0, s32 arg1);
s32 actorRiderListContains(Actor *arg0, Actor *arg1);
void actorRegisterGlobalCallback(void *arg0);
void actorGlobalCallbacksDispatchAndFree(u8 arg0);
void actorFreeCallbackList(Actor *arg0);
void actorCallbackMaskEnable(Actor *arg0, s32 arg1);
void actorCallbackMaskDisable(Actor *arg0, s32 arg1);
void actorAppendCallback(Actor *arg0, Actor *arg1, s32 arg2, u8 arg3, s32 arg4, void *arg5);
void actorQueueDelayedCallback(Actor *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4, s32 arg5, s32 arg6);
// TODO: actorDelayedCallbacksTick has no documented signature
ActorCollision *actorAllocCallbackNode(Actor *arg0, s32 arg1, u8 arg2, s32 arg3, void *arg4);
// TODO: actorDispatchCallbacks has no documented signature
void playerHandleDamageReaction(Actor *arg0, Actor *arg1, u8 arg2);
// TODO: actorCallbackListSort has no documented signature but has been matched
void actorCollisionEventsCancel(Actor *arg0, u8 arg1);
void actorDispatchCollisionResults(Actor *arg0);
void actorAppendMoveTarget2D(Actor *arg0, Actor *arg1, f32 arg2, f32 arg3, u8 arg4, u8 arg5);
void actorAppendMoveTarget3D(Actor *arg0, Actor *arg1, f32 arg2, f32 arg3, f32 arg4, u8 arg5, u8 arg6);
void actorAppendLaunch(Actor *arg0, Actor *arg1, s16 arg2, f32 arg3, s16 arg4);
void actorAppendRiderPoint(Actor *arg0, Actor *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, u8 arg6);
void actorAppendSurfaceHit(Actor *arg0, Actor *arg1, s16 arg2, s16 arg3, void *arg4, void *arg5, s32 arg6, s32 arg7, s32 arg8);
void actorAppendCollisionHit(Actor *arg0, Actor *arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, s32 arg6);
void actorAppendCallbackS32(Actor *arg0, Actor *arg1, s32 arg2);
void actorAppendCallbackVec3f(Actor *arg0, Actor *arg1, f32 arg2, f32 arg3, f32 arg4);
void actorAppendCallbackVec2f(Actor *arg0, Actor *arg1, f32 arg2, f32 arg3);
void actorAppendPlayerLaunch(Actor *arg0, Actor *arg1, s16 arg2, f32 arg3, s16 arg4);
void actorAppendCallbackMemcpy8(Actor *arg0, Actor *arg1, s32 arg2, u8 arg3, void *arg4, u8 arg5);
void actorAppendEvent(Actor *arg0, Actor *arg1, u8 arg2, s16 arg3, s16 arg4, f32 arg5, f32 arg6, f32 arg7);
void actorGlobalStateClearEvents(void);
void actorUpdatePrevContactFlags(Actor *arg0);
u16 actorLookupClass(u16 index);
s32 actorCountOwnedByClass(Actor *arg0, u16 arg1, s32 (*arg2)(Actor *));
Actor *actorFindByType(u16);
s32 actorIsActive(Actor *arg0);
void actorTableClear(void);
void actorTableInsert(Actor *arg0);
void actorTableRemove(Actor *arg0);
s32 actorTableContains(Actor *arg0);
s16 actorTableBinarySearch(Actor *arg0);
void actorTableSort(void);
void playerSetActiveGlobals(Actor *player);
u8 playerFindIndexByActor(Actor *arg0);
void moveAndScaleActorToAnother(Actor *destination, Actor *source, f32 scale);
void actorTypeAEUpdate(void);
void func_global_asm_8067B288(void);
void func_global_asm_8067B290(void);
void func_global_asm_8067B298(void);
void func_global_asm_8067B2A0(void);
void func_global_asm_8067B2A8(void);
void func_global_asm_8067B2B0(s32 arg0);
void func_global_asm_8067B2B8(s32 arg0);
s32 actorInitFloorAttachment(s32 arg0);
s32 actorInitAnimAndCollision(ActorSpawner *arg0);
s32 actorInitCollisionFromModel(s32 arg0);
s32 actorInitStaticMeshFlag(s32 arg0);

// global_asm/code_80150.c
// TODO: tagBarrelIsSpecial has no documented signature
// TODO: launchBarrelUpdate has no documented signature
void tagBarrelPeerUpdate(void);
// TODO: tagBarrelAnimSetSpeed has no documented signature
void tagBarrelSpawnType13A(void);
void tagBarrelSpawnType13B(void);
void tagBarrelSpawnType13C(void);
void tagBarrelSpawnType13D(void);
void tagBarrelSpawnType13E(void);
void tagBarrelSpawnType13F(void);
void tagBarrelCheckPlayerState(void);
void tagBarrelSpawnType95(void);
void tagBarrelCheckProximity(void);
// TODO: tagBarrelInitDrawDistanceAndState has no documented signature
void tagBarrelCheckProximity1A(void);
u8 tagBarrelCheckProximityAndFall(s16 arg0, u8 *arg1, u8 *arg2, u8 *arg3);
void tagBarrelRotateUpdate(void);
void actorTransformCameraUpdateA(void);
void actorTransformCameraUpdateB(void);
void actorTransformCameraUpdateC(void);
void textMarkerUpdateMatrixWrapper(void);
void actorTransformCameraUpdateD(void);
// TODO: throwableBarrelUpdate has no documented signature
void tagBarrelDespawnEffects(void);
void tagBarrelSpawnSmokeAndPuffs(f32 x, f32 y, f32 z, f32 arg3, u8 arg4, u8 arg5);
void tagBarrelSpawnActorSmokePuffs(u8 arg0, u8 arg1);
void tagBarrelSpawnNodeSmokePuffs(Actor *arg0, u8 arg1, f32 arg2);
void tagBarrelResetMovement(void);
void tagBarrelTriggerRecoil(void);
void tagBarrelCheckRecoil(void);
void tagBarrelUpdateRecoilState0(void);
void transformBarrelInitScale(void);
void tagBarrelUpdateAndCheckRecoil(void);
void transformBarrelWrapperUpdateA(void);
void transformBarrelWrapperUpdateB(void);
void transformBarrelWrapperUpdateC(void);
void transformBarrelUpdateNear(void);
void transformBarrelWrapperUpdateD(void);
// TODO: transformBarrelUpdate has no documented signature
void tagBarrelDespawnOnKongDeselect(void);
// TODO: movingLaunchBarrelUpdate has no documented signature
void tagBarrelUpdateInteractable(void);
void tagBarrelCheckPlayerCollision(void);
u8 tagBarrelGetKongType(void);
// TODO: tagBarrelActorUpdate has no documented signature
void tagBarrelCheckDespawn(void);
void tagBarrelUpdateStateCheck(void);
void rocketbarrelUpdate(void);
// TODO: cannonUpdate has no documented signature
// TODO: tagBarrelOrbitKongs has no documented signature
// TODO: actorScriptStartByKongIndex has no documented signature
// TODO: tagBarrelSpawnKongs has no documented signature but has been matched
void tagBarrelUpdateSelectedKong(void);
void tagBarrelInteractiveUpdate(void);
int tagBarrelCheckKongFlag(Actors arg0, s32 arg1);
// TODO: tagBarrelStartSelection has no documented signature
// TODO: tagBarrelUpdateSelection has no documented signature
// TODO: tagBarrelGetKongName has no documented signature
Gfx *tagBarrelRenderSelectionHud(Gfx *dl, Actor *arg1);
void tagBarrelInitUnlockedKongs(Actor *arg0);
void tagBarrelUpdate(void);
void tagBarrelWrapperUpdateA(void);
void tagBarrelWrapperUpdateB(void);
void tagBarrelWrapperUpdateC(void);

// global_asm/code_89250.c
void effectSpawnActorBone(Actor* actor, u8 boneIndex, f32 scale);
void effectSpawnRandomBoneDebris(u8 arg0, u8 arg1);
void actorSpawnEffectChild(f32 xPosition, f32 yPosition, f32 zPosition, f32 xzScale, f32 yScale, Actor *arg5, u8 arg6);
void effectSpawnSmoke(u8 arg0);
void effectSpawnBurst(u8 arg0);
void effectSpawnBoneDebris(s16 arg0, s8 arg1);
void effectSpawnBoneDebrisScaled(s16 arg0, s16 arg1, s16 arg2);
void effectSpawnAuraBurst(u8 arg0);
void effectSpawnSparks(u8 arg0, u8 arg1);
void effectSpawnRing(void);
void effectSpawnSpeedDustAtBone(f32 arg0, s16 arg1, s16 arg2);
void effectSpawnOctagonRing(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void actorScaleGrowthUpdate(void);
void effectSpawnMultiTierRing(f32 arg0, u8 arg1, f32 arg2, f32 arg3, f32 arg4);
void effectSpawnMultiTierRingWithActor(Actor *arg0, u8 arg1);
void effectSpawnBoneWhite(Actor *actor, s16 boneIndex, f32 scale, f32 x, f32 y, f32 z, s32 arg6);
void effectSpawnBoneDefault(Actor *actor, s16 boneIndex, f32 scale, f32 x, f32 y, f32 z, s32 arg6);
void effectSpawnBone(Actor *actor, s16 boneIndex, f32 scale, f32 x, f32 y, f32 z, s32 arg6);
void effectSpawnScatter(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void effectSpawnScatterRandom(void *arg0, u8 arg1, f32 arg2, u8 arg3, u8 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8);
void actorUpdateEffects(Actor *arg0);
void effectSpawnActorScale(Actor *arg0);
void effectActorCheckGroundScaleSpawn(Actor *actor);
void effectSpawnBurstParticles(Actor *arg0);
void particleInitDefaultState(void);
void effectSpawnDebrisParticles(Actor *actor, f32 arg1, f32 x, f32 y, f32 z);
void effectSpawnActorOrbitParticles(Actor *arg0);
void effectSpawnRingBursts(Actor *arg0, f32 arg1, f32 arg2, s32 arg3);
void effectSpawnBurstParticleCluster(Actor *actor);
void effectSpawnParticleRingAtPosition(f32 x, f32 y, f32 z, s32 arg3);
void effectSpawnChildAtNode(u8 arg0, s16 arg1, s16 arg2);
void effectActorGrowthTick(void);
void effectSpawnActorBoneEffects(u8 arg0);
void effectScreenCenterFlash(void);
void actorSpawnAttachment(Actor *arg0, f32 arg1);
void effectSpawnKongRing(void);
void effectSpawnBoneSparkAttached(u8 arg0);
void effectSpawnJointBeam(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void effectShowBananaMedalIcon(void);
void effectShowCrownIcon(void);

// global_asm/code_8CA50.c
// TODO: animListInit has no documented signature
Gfx *animSetSegments(Gfx *dl, Actor *arg1);
void animListUpdate(Actor *actor);
void animNodeAdvanceTime(GlobalASMStruct60 *arg0);
s32 animGetNodeItem(Actor *actor, s32 arg1, s16 arg2);
void animSetNodeItem(Actor *actor, s32 arg1, s16 arg2, void *arg3);
void animSetSpeed(Actor *actor, s32 arg1, f32 arg2);
void animSetDirection(Actor *actor, s32 arg1, u8 arg2);
void animSetLoopMode(Actor *actor, s32 arg1, u8 arg2);
void animSetFrameAndSubframe(Actor *actor, s32 arg1, s16 arg2, f32 arg3);
void animSetLoopLimit(Actor *actor, s32 arg1, s16 arg2);
void animSetFinished(Actor *actor, s32 arg1, u8 arg2);
void animSetStartFrame(Actor *actor, s32 arg1, s16 arg2);
void animSetEndFrame(Actor *actor, s32 arg1, s16 arg2);
void animResetEndFrame(Actor *actor, s32 arg1);
void animClearStartFrame(Actor *actor, s32 arg1);
s32 animIsPlaying(Actor *actor, s32 arg1);
GlobalASMStruct60 *animGetNodeByIndex(Actor *arg0, s32 arg1);
void animListFree(GlobalASMStruct60 **arg0);

// global_asm/code_8D3E0.c
// TODO: actorMapModelsSetup has no documented signature
void actorListInitOffsets(void);
void actorListBuildLookupTable(void);
s16 actorListLookupEntry(u16 arg0);
u16 actorListGetTypeIdCount(u16 arg0);
void actorSetCustomFloat(Actor *arg0, s16 arg1, f32 arg2);
void actorSetCustomInt(Actor *arg0, s16 arg1, s32 arg2);
// TODO: actorListSetCustomFloat has no documented signature
s32 actorListAllocId(void);
s16 actorListFindIdByActor(Actor *arg0);
Actor *actorListFindActorById(s16 id);
void actorListSetPosById(s16 id, f32 x, f32 y, f32 z);
void actorListSetPosByActor(Actor *arg0, f32 x, f32 y, f32 z);
// TODO: actorListSpawnFromRecords has no documented signature
void actorListSpawnNodePersistent(s16 arg0, f32 x, f32 y, f32 z, s16 arg4, f32 arg5);
void actorListSpawnNodeEntryDefault(s16 arg0, f32 x, f32 y, f32 z, s16 arg4, f32 arg5, Actor *arg6);
void actorListSpawnNodeEntry(s16 arg0, f32 x, f32 y, f32 z, s16 arg4, f32 arg5, Actor *arg6, Struct807500B4 *arg7);
ActorSpawner *actorListSpawnNodeInternal(s16 arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4, f32 arg5, Struct807500B4 *arg6, u8 arg7, Actor *arg8, s16 arg9);
void actorListUpdateSpawns(void);
void actorListRemoveAndDespawn(ActorSpawner *arg0);
void actorListRemoveNode(ActorSpawner *arg0);
void actorListRemoveNodeInternal(ActorSpawner *arg0, u8 arg1);
void actorListRemoveByActor(Actor *arg0);
void actorListFreeAll(void);
s32 actorListGetSerializedSize(void);
void actorListSerialize(s32 *arg0);
void actorListDispatchEvent(s16 arg0, void *arg1);
u8 actorListGetOrSetState(s16 arg0, u8 arg1, u8 arg2);
s32 actorListIsIdActive(s16 arg0);
// TODO: actorListFindClosestTargetIndex has no documented signature
f32 playerGetMinSquaredDist3D(f32 x, f32 y, f32 z);
s32 actorListSpawnAlways(s32 arg0);
#ifdef TARGET_PC
u8 actorListSpawnIfNearOrChunkVisible(ActorSpawner *spawner);
#else
void actorListSpawnIfNearOrChunkVisible(ActorSpawner *spawner);
#endif
u8 actorListDespawnIfFarOrChunkHidden(ActorSpawner *spawner);
s32 mapUsesChunkCulling(void);
u8 actorListSpawnIfNear(ActorSpawner *spawner);
u8 actorListDespawnIfFar(ActorSpawner *spawner);
u8 actorListDespawnIfFarAndIdle(ActorSpawner *spawner);
s32 actorListDespawnNever(s32 arg0);
u8 actorListIsPlayerInRadius(ActorSpawner *arg0);
u8 actorListIsPlayerOutsideRadius(ActorSpawner *spawner);
void actorListClearForcedIds(void);
void actorListForceSpawnId(s16 arg0);
void actorListForceDespawnId(s16 arg0);
s32 actorListSpawnIfForced(ActorSpawner *spawner);
s32 func_global_asm_8068A2AC(ActorSpawner *spawner);
void actorHideAndDisable(Actor *actor);

// global_asm/code_8F050.c
void animStopAtFrame(Actor *arg0, s32 arg1, s32 arg2);
// TODO: actorConfigLookup has no documented signature
void actorConfigApplyAnimFrame(Actor *arg0, s32 arg1, s32 arg2);
void actorConfigApplyAnimFrameByType(Actor *arg0, s32 arg1, s32 arg2);
// TODO: actorProximityUpdate has no documented signature
void actorSetSegmentFlag(Actor *arg0, u8 arg1);
void actorClearSegmentFlag(Actor *arg0, u8 arg1);

// global_asm/code_8F4B0.c
void actorSpawnInitialSet(void); // spawnPersistentActors()
void actorVolumeTriggersUpdate(void);
void actorSpawnNodesUpdate(void);
// TODO: lightUpdateFromActorLighting has no documented signature
s32 cutsceneTriggerCheck(s16 arg0);
// TODO: actorCutsceneDispatchEvents has no documented signature
void weatherTriggerLightningFlash(void);
void cutsceneLightReset(void);
void weatherSetMode(s16 arg0, s16 arg1, s16 arg2);
void weatherSetLightLevel(f32 arg0);
void weatherStop(void);
void volumeHookModelStateUpdate(void);
void volumeHookActorEventUpdate(void);
void volumeHookCameraLightUpdate(void);
// TODO: playerCameraUpdateFromTarget has no documented signature
void texCacheReset(void);
void texCacheUpdate(void);
void *texCacheFindOrLoad(u16 textureIndex);
// TODO: renderCallbacksExecute has no documented signature
void renderCallbacksReset(void);
void renderCallbacksDisableForActor(Actor *arg0);
void addActorToTextOverlayRenderArray(void *arg0, Actor *arg1, u8 arg2);

// global_asm/code_910A0.c
Gfx *renderRotatedQuad(Gfx *dl, s32 arg1, s16 x, s16 y, s16 arg4);
Gfx *displayImage(Gfx *dl, u16 textureIndex, s32 arg3, s32 codec, s32 width, s32 height, s16 x, s16 y, f32 xScale, f32 yScale, s32 arg11, f32 arg12);
Gfx *renderScrollingBackdropQuad(Gfx *dl, f32 *arg1);
void renderBonusTargetMarker(Gfx *dl, s32 arg1);
// TODO: renderHitCounterHUD has no documented signature
Gfx *renderRemainingShotsHUD(Gfx *dl, u8 *arg1);
// TODO: renderCountdownTimerHUD has no documented signature
Gfx *hudDrawRollingCounter(Gfx *, s16, s16, s16 *, s16, u8 *);
Gfx *actorDrawAnimatedEffect(Gfx *dl, Actor *arg1);
Gfx *renderTimerMinutesSecondsHUD(Gfx *dl, f32 arg1, f32 arg2, s32 seconds);

// global_asm/code_936B0.c
void actorSnapToBone(Actor **arg0);
void actorSyncTransformFromParent(Actor **arg0);
// TODO: mathPickCloserTargetPoint3D has no documented signature but has been matched
void actorSpawnNodeEffectFacingCamera(s32 arg0, u8 arg1);
// TODO: mountedBarrelUpdate has no documented signature
// TODO: vehicleUpdateMotion has no documented signature
// TODO: actorInterpolateAngles has no documented signature but has been matched
void actorAllocSubBuffer(Actor *arg0, s32 arg1);
void actorInitAnimations(Actor *arg0, Actor *arg1);
// TODO: vehicleUpdateEngineSound has no documented signature but has been matched
void actorInitFromSpawnPoint(Actor *actor, RaceAdditionalActorData *arg1);
void actorSpawnChildActor(Actor *arg0);
void actorUpdatePlayerInteraction(void);
void actorClearSubState(void);
void projectileSetSpawnFlag(void);
void projectileSetTargetCoords(f32 x, f32 y, f32 z);
void projectileGetTargetCoords(Actor *arg0, s32 arg1);
void projectileSpawnNodeEntry(s16 arg0, s16 arg1, f32 arg2, s16 arg3, f32 arg4, f32 arg5, Actor *arg6);
void projectileCalculateTrajectoryAndSpawn(s16 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, Actor *arg8);
void projectileAimAndSpawn(s16 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, Actor *arg7);
void projectileClampAngleAndSpawn(s16 arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, Actor *arg9);
void projectileAimFromActorAndSpawn(s16 arg0, s16 arg1, f32 arg2, Actor *arg3, s32 arg4, f32 arg5, Actor *arg6);
// TODO: projectileSteerTowardTarget has no documented signature
// TODO: projectileFindHomingTarget has no documented signature
void actorSpawnSparkleBurst(void);
void projectileSpawnWithShockwave(s16 arg0, f32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9);
void projectileSpawnSpriteRing(u8 arg0, u8 arg1, f32 arg2, f32 arg3, u8 arg4, u8 arg5);
// TODO: projectileBounceParticleUpdate has no documented signature
void projectileSparkleUpdate(u8 arg0);
void projectileSparkleUpdateGold(void);
void projectileSparkleUpdateSilver(void);
void projectileSpawnParticleEffect(void);
void projectileSpawnParticleEffect2(void);
void projectileSpawnParticleEffect3(void);
void projectileSpawnParticleEffectWithScale(void);
void projectileDespawnOrExplode(void);
void projectileHomingUpdate(void);
void projectileMultiplayerUpdate(void);
void projectileSpawnExplosion(void);
// TODO: projectileBounceExplodeScaledUpdate has no documented signature
void projectileBounceExplodeGreenUpdate(void);
void projectileBeamUpdate(void);
// TODO: projectileImpactExplosionUpdate has no documented signature
void projectileRotatingUpdate(void);
s32 actorIsActiveType2B(Actor *arg0);
// TODO: projectileMatrixRotationUpdate has no documented signature
void projectileRotatingLightUpdate(f32 arg0, u8 arg1);
void actorApplyTransformAndRender(void);
void projectileParticleSpawnerTick(void);
void projectileHomingParticleUpdate(void);
void projectileFallBounceUpdate(void);
void projectileChaseTargetUpdate(void);
void projectileChaseReflectUpdate(void);
void actorAppendActiveCallback8(void);

// global_asm/code_9BF30.c
// TODO: projectileRenderSpriteRing has no documented signature
void loadModelAssetTable(void);
// TODO: projectileSpriteRingUpdate has no documented signature
void projectileActorUpdate(void);

// global_asm/code_9CE20.c
void actorBoneChainSwingUpdate(u8 arg0);
void projectileBehaviourEntryA(void);
void projectileBehaviourEntryB(void);
void projectileBehaviourEntryC(void);
void projectileBehaviourEntryD(void);

// global_asm/code_9DD70.c
void mathAngleBetweenPoints3D(s16 *arg0, s16 *arg1, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2);
// TODO: renderSetupSegmentsAndFog has no documented signature but has been matched
void actorPhotoUpdate(void);
void actorPhotoUpdateEntry(void);
void func_global_asm_806998E8(void);
void actorBridgeUpdate(void);
void actorLongBridgeUpdate(void);
// TODO: actorSagWaveUpdate has no documented signature
// TODO: actorAddNodeForceSlot has no documented signature
// TODO: actorBridgeCheckCollapse has no documented signature
// TODO: actorSagSingleUpdate has no documented signature
// TODO: actorSpotLightUpdate has no documented signature
void actorSpotLightUpdateEntry(void);
// TODO: actorNumberedTargetUpdate has no documented signature
void actorPlayerWarpEffectUpdate(void);
s32 actorHasCallbackTargetThisFrame(void);
// TODO: carryObjectUpdate has no documented signature
void carryObjectUpdateScaled(void);
void actorSpawnEffectAndTick(void);
void carryObjectUpdateWithDrawDistance(void);
void actorUrnType1Update(void);
void actorUrnType2Update(void);
void actorUrnType3Update(void);
void actorUrnType4Update(void);
void actorChunkyCannonballUpdate(void);
void textSpawnMarker(u8 arg0, s16 arg1, s16 arg2, char *arg3, u16 arg4, u16 arg5, u8 arg6, u8 arg7);
void textSpawnMarkerChecked(u8 arg0, s16 arg1, s16 arg2, char *arg3, u16 arg4, u16 arg5, u8 arg6, u8 arg7);
Gfx *renderAppendScaledMatrix(Gfx *dl, Actor *arg1, s16 xOffset, f32 scale);
Gfx *textMarkerRenderString(Gfx *dl, Actor *arg1);
Gfx *textMarkerRender(Gfx *dl, Actor *arg1);
void textMarkerUpdate(void);
// TODO: textCopyGlyphBlock has no documented signature
void *textBuildDigitNode(u8 arg0, void *arg1, u8 arg2, u8 arg3, u8 arg4);
void textUpdateThreeDigitCounter(void);
void textUpdateTwoDigitCounter(void);
void actorUpdateModelMatrixOnly(void);
void actorPlaySoundAndFinish(void);
void actorHintTextUpdate(void);

// global_asm/code_A2F10.c
// TODO: actorTriggerRampWithSfx has no documented signature
void actorSpawnNodeEntryAtActor(u16 arg0, s16 arg1);
void actorPlaceAttachedChildren(s16 arg0);
void actorAttachChildCallbacks(void);
int actorIsTargetInRange(Actor *arg0, f32 arg1, f32 arg2);
s32 actorTypeToNodeIndex(Actors actorBehaviourIndex);
void actorLightPulseUpdate(void);
s32 actorIsTargetInCylinder(s16 arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4);
void actorShockwaveUpdate(void);
#ifdef TARGET_PC
Gfx *renderScaledSprite(Gfx *dl, Actor *arg1);
#else
void renderScaledSprite(Gfx *dl, Actor *arg1);
#endif
Gfx *actorBannerTextRender(Gfx *dl, Actor *arg1);
// TODO: actorUpdateBannerFade has no documented signature
void actorUpdateSpinAndVelocity(void);
void actorUpdateSpinAndVelocityWrapperA(void);
void actorUpdateSpinAndVelocityWrapperB(void);
void actorFallAndBurstUpdate(void);
void actorUpdateModelMatrixCurrent(void);
void actorShadowFollowUpdate(void);
void actorSpawnAttachedTo(Actor *arg0);
void actorMirrorParentModelY(void);
void actorMirrorParentModelAxis(void);
void animSetChannelFrames(Actor *arg0, u8 arg1, u8 arg2);
void actorSetGroupState(u8 arg0, u8 arg1);
// TODO: actorSetNodeValuesForFrame has no documented signature
// TODO: actorGroupBoneFrameUpdate has no documented signature

// global_asm/done/code_A6280.c
void actorSeekTargetUpdate(void);
void actorFollowParentPulseUpdate(void);
void actorNoopA6280(void);
void actorSparkCutsceneUpdate(void);
void actorFinishInRange(void);
void actorPlaySoundVariantAndFinish(void);
void func_global_asm_806A1FD0(void);
void actorSinkAndDespawn(void);
void actorOrbitPlayerMidpointUpdate(void);
void actorPlaceModelAtCamera(void);

// global_asm/code_A7710.c
// TODO: hudSpawnCountdownTimer has no documented signature
void hudCountdownTimerStart(Actor *arg0);
void hudCountdownTimerHold(Actor *arg0);
// TODO: hudCountdownTimerSaveElapsed has no documented signature
void hudCountdownTimerResume(Actor *arg0);
Gfx *renderActorSpriteCallback(Gfx *dl, Actor *arg1);
void hudCountdownTimerUpdate(void);
void hudCountdownTimerHostUpdate(void);

// global_asm/code_A8400.c
void textBoxRowStartHook(s32 arg0, s32 arg1);
// TODO: textBoxRenderNode has no documented signature
void renderAppendNodeChain(s32 *arg0, AAD_global_asm_806A4DDC *arg1, Struct806A57C0_2 *arg2, u8 arg3, u8 *arg4);
Gfx *renderTextureSprite(Gfx *dl, s32 arg1, u8 arg2, s32 arg3);
// TODO: mathAddWaveOffset has no documented signature but has been matched
// TODO: textBoxRenderTail has no documented signature
Gfx *textBoxRender(Gfx *dl, Actor *arg1);
// TODO: textBoxRowUpdateIcon has no documented signature
// TODO: textBoxRowUpdateGlyphs has no documented signature
// TODO: textBoxUpdateRows has no documented signature
void textBoxUpdatePosition(Actor *arg0, void *arg1, f32 arg2);
void renderCalcChainCenterOffset(AAD_global_asm_806A4DDC *arg0);
void textBoxUpdate(void);
void sfxSpawnTableNodes(Actor *arg0);

// global_asm/done/code_AAAF0.c
void actorSpawnNodeEntryScaled(s16 arg0, f32 x, f32 y, f32 z, s16 arg4, u8 arg5, s16 arg6, s32 arg7);
// TODO: effectSpawnAttachedSprite has no documented signature but has been matched
void actorHealthDropUpdate(void);
void actorAbilityEnergyDropUpdate(void);
void effectSpawnAttachedSpriteColored(void *arg0, Actors arg1);
void effectSpawnAttachedSpriteColoredType3(void);
void effectSpawnAttachedSpriteColoredType6(void);
void effectSpawnAttachedSpriteColoredType4(void);
void effectSpawnAttachedSpriteColoredType2(void);
void effectSpawnAttachedSpriteColoredType5(void);
void actorAmmoCrateDropUpdate(void);
void actorThrowAmmoDropUpdate(void);
void actorMinigameCoinDropUpdate(void);
void effectSpawnA6230Wrapper(void);
void actorRandomEffectDropUpdate(void);
void actorOpponentKnockbackDropUpdate(void);
void actorSpeedBoostDropUpdate(void);
void actorLargeDropUpdate(void);
void actorKongDropUpdate(void);
void actorKongDropPersistentUpdate(void);
void actorDropBounceExpireUpdate(f32 arg0);
void actorBounceFadeInSpinUpdate(u8 arg0);
void actorBounceFadeInSpinUpdateType1(void);
void actorUpdateSfxAndGround(void);
void actorSpawnRingBurstAndUpdate(void);
void actorPathCollectibleUpdate(void *arg0);
void actorPathCollectibleUpdateFBC(void);
void actorPathCollectibleUpdateF98(void);
void actorPathCollectibleUpdate1028(void);
void actorPathCollectibleUpdate1004A(void);
void actorPathCollectibleUpdateFE0(void);
void actorPathCollectibleUpdate1004B(void);
void effectActorSparkleTick(void);
void effectActorShrinkTick(void);
void actorStaticModelUpdate(void);

// global_asm/code_ACDC0.c
s32 hudFindLevelSlot(s8 arg0);
// TODO: hudPauseMenuUpdate has no documented signature
// TODO: hudFreeBuffers has no documented signature
Gfx *hudSetupTextState(Gfx *dl);
// TODO: hudPauseMenuRender has no documented signature
Gfx *hudDrawCountPair(s16 x, s16 y, s16 arg2, s16 arg3, Gfx *dl, s8 arg5, f32 scale);
// TODO: hudPauseMenuBuildPage has no documented signature
// TODO: hudPauseMenuSpawnIcon has no documented signature
// TODO: hudPauseMenuAddCounter has no documented signature
// TODO: hudDrawItemLabel has no documented signature
Gfx *printText(Gfx *dl, s16 x, s16 y, f32 scale, char *string);
// TODO: hudPauseMenuSlidePage has no documented signature
void hudPauseMenuRefreshTotals(void);
Gfx *hudDrawDimOverlay(Gfx *dl, Actor *arg1);
// TODO: hudPauseMenuIconUpdate has no documented signature
Gfx *hudDrawTextScreen(Gfx *dl, Actor *arg1);
void hudSpawnTextScreen(u8 arg0);
void hudFreeTextAndDespawn(void);
void hudTextScreenUpdate(void);
Gfx *hudDrawTwoOptionMenu(Gfx* dl, Actor *arg1);
// TODO: hudTwoOptionMenuUpdate has no documented signature

// global_asm/done/code_B1F60.c
void actorPatrolFollowerUpdate(s16 arg0, u8 arg1, s32 arg2);
void behaviourTrackingPatrolEnemyEvadeUpdate(void);
void behaviourTrackingPatrolEnemyUpdate(void);
void actorFollowLinkedNodeFadeUpdate(void);
void actorSpawnLinkedFollower(void);
void behaviourDropInEnemyUpdate(void);
void behaviourProximityChaseEnemyUpdate(void);

// global_asm/code_B2CE0.c
void behaviourTumbleDebrisUpdate(void);
void actorSpawnChildAtNode(s32 arg0, s16 arg1, s16 arg2, s16 arg3);
void behaviourSearchlightScan(f32 arg0, f32 arg1);
// TODO: behaviourMeleePatrolEnemyUpdate has no documented signature
void behaviourTryStartShot(void);
// TODO: behaviourProjectileEnemyUpdate has no documented signature
void behaviourSearchlightGuardUpdate(void);
void effectSpawnActorParticleBurst(u8 arg0);
// TODO: behaviourArmoredEnemyUpdate has no documented signature
void behaviourSimplePatrolEnemyUpdate(void);
void behaviourAmbushEnemyUpdate(void);
s32 behaviourDetectNearbyExplosive(void);
// TODO: behaviourExplosiveAwareEnemyUpdate has no documented signature

// global_asm/code_B5EC0.c
void actorSpawnGroundEffectAtNode(u8 arg0);
void kongItemEnemyTryGroundSlam(void);
void kongItemEnemyTryAttack(void);
void kongItemEnemyStateUpdate(u8 arg0);
void actorSetAnimStartFrame(u8 arg0);
void kongItemEnemyUpdate(u8 arg0);
void b5ec0SetMode4(void);
void b5ec0SetMode2(void);
void b5ec0SetMode3(void);
void b5ec0SetMode0(void);
void b5ec0SetMode1(void);

// global_asm/done/code_B6C50.c
void timedSmokeTargetHostUpdate(void);
void smokeTargetChaserUpdate(void);

// global_asm/code_B7490.c
void behaviourSwimLungeUpdate(void);
void actorEmptyStub(void);
// TODO: behaviourSwimShooterUpdate has no documented signature
void behaviourTimedScriptCycleUpdate(void);
void actorSwellBurstUpdate(void);
void projectileSpawnFromActorNode(u8 arg0);
void projectileAimAtTargetFromActor(void);
void projectileSpawnScriptedInRange(void);
void projectileSpawnWithTimer(void);
void projectileAimAndSpawnWithTimer(void);
void behaviourCheckZoneReachAndSpawn(void);
void behaviourRandomZoneWander(void);
// TODO: actorFlyTowardPosition has no documented signature but has been matched
void actorSpawnPeriodicBoneEffect(void);
void behaviourFlyPatrolWithCallback(int (*arg0)(), u16 arg1, u16 arg2, s16 arg3);
void behaviourFlyPatrolState(void);
void behaviourFlyPatrolState2(void);
void behaviourFlyPatrolState3(void);
void behaviourFlyPatrolState4(void);
void actorAirPatrolStep(u8 arg0, s16 arg1, s16 arg2);
void behaviourEnemyBatUpdate(void);
void behaviourEnemyFlyStep(void);
void behaviourEnemyFlyIdle(void);
void behaviourEnemyFlySwoop(void);
void behaviourEnemyFlyReturn(void);

// global_asm/code_BA790.c
// TODO: chaserEnemyStep has no documented signature
void chaserEnemyUpdate(void);
void explodingChaserUpdate(void);

// global_asm/done/code_BB300.c
void actorUpdatePulseIntensity(u8 arg0);
void behaviourPulseEnemyDeathChaserUpdate(void);
void behaviourPulseEnemySpawnDeathChaser(s16 arg0, s16 arg1);
void behaviourPulseEnemyUpdate(s32 arg0);
void behaviourPulseEnemyVulnerableUpdate(void);
void behaviourPulseEnemyExplosiveOnlyUpdate(void);
void behaviourPulseEnemyProjectileOnlyUpdate(void);

// global_asm/code_BC3B0.c
#ifdef TARGET_PC
Gfx *actorCursorDrawSprite(Gfx *dl, Actor *arg1);
#else
void actorCursorDrawSprite(Gfx *dl, Actor *arg1);
#endif
Gfx *actorCursorDrawBurst(Gfx *dl, Actor *arg1);
void actorCursorFireProjectile(s32 arg0);
// TODO: actorCursorSteer has no documented signature but has been matched
// TODO: actorUpdateLockOnCursor has no documented signature
void actorUpdatePeriodicParticleEmitter(void);
void actorUpdateAimedProjectileEmitter(void);
void actorUpdateCannonballBurstEmitter(void);
void actorUpdateFlameBurstEmitter(void);
void actorUpdateBurstProjectileEmitter(void);

// global_asm/done/code_BD820.c
void effectSpawnRandomParticleAtPoint(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void effectSpawnSinkingSpark(s16 arg0, s16 arg1, s16 arg2);
void bananaDeliveryDoorUnlockSequence(void);
void bananaDeliveryDoorLockUpdate(void);

// global_asm/code_BDEE0.c
// TODO: behaviourArmadilloPatrol has no documented signature
void behaviourArmadilloUpdateMatrix(void);
void actorSpawnRandomParticleNearActor(u8 arg0, s8 arg1);
s32 actorBuildNodeAlignedMatrix(u8 arg0, u8 arg1, f32 arg2, f32 arg3, f32 arg4);
void behaviourArmadilloInitRollState(void);
s32 behaviourAttachToZoneOccupant(u8 arg0, s16 arg1);
void behaviourArmadilloMoveTowardTarget(f32 arg0);
void behaviourArmadilloStepPatrol(void);
// TODO: behaviourRockingWalk has no documented signature
void behaviourFairyUpdate(void);
void behaviourFairyInitPlayerScale(void);
s32 actorSpawnJitteredChild(u8 arg0, s16 arg1, s16 arg2, s32 arg3);
void behaviourFairyPlaySound(void);
// TODO: behaviourFairyWanderUpdate has no documented signature
void behaviourFairyIdle1(void);
void behaviourFairyIdle2(void);
void behaviourFairyIdle3(void);
void behaviourFairyIdle4(void);

// global_asm/IceTomato.c
// TODO: enemyGridStateStep has no documented signature
Gfx *enemyGridDrawYesNoPrompt(Gfx *dl, s32 arg1);
void enemyGridCellSet(s16 arg0, s8 arg1);
void enemyGridReset(void);

// global_asm/code_C1E70.c
void actorNodeRingSpawnRings(void);
// TODO: actorNodeRingUpdate has no documented signature
// TODO: actorRingUpdate has no documented signature
s32 areAllKeysTurnedIn(void);

// global_asm/code_C2A90.c
u8 bananaDeliveryNpcBeginFrame(void);
void bananaDeliveryPartnerUpdate(void);
void bananaDeliveryNpcUpdate(void);
void targetCourseSetTargetsSpawned(u8 arg0);
Gfx *targetCourseDrawCountdown(Gfx *dl, Actor *arg1);
void actorTargetCourseHostUpdate(void);
// TODO: appleWormUpdate has no documented signature
void actorKongChainUpdate(void);
void actorScriptedAnimSideEffects(u16 arg0);
void actorStepMotionAndBounds(void);
void actorScriptedCommandUpdate(void);
void actorNpcKongTalkThenWarpOut(u8 arg0, u16 arg1, s16 arg2);
void actorNpcKongWarpEffectUpdate(void);
void actorSetAnimForMoveTier(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void actorShowTextOnceWhenNear(u16 arg0, u8 arg1, s16 tempFlagIndex);
void actorNpcKongInit(void);
void actorNpcDonkeyUpdate(void);
void actorNpcDiddyUpdate(void);
void actorNpcLankyUpdate(void);
void actorNpcTinyUpdate(void);
void actorNpcChunkyUpdate(void);
void actorNpcSleepWakePatrolUpdate(void);
void actorNpcSealUpdate(void);
void actorPlaySoundSpawnBoneEffects(void);
void actorSpawnOctagonRingsByTimer(void);
void effectSpawnColoredParticleAtPoint(u8 arg0, u8 arg1, u8 arg2, f32 arg3, f32 arg4, f32 arg5, void *arg6, f32 arg7);
// TODO: actorSpawnParticlesAlongNodeLoop has no documented signature
void actorSpawnParticlesAlongNodeRanges(void);
// TODO: actorScriptedUpdate has no documented signature
void actorNpcFlagCountQuestUpdate(void);

// global_asm/code_C8C10.c
void actorCarryMiniPlayerUpdate(u8 arg0, u8 arg1, u8 arg2);
void actorRestoreMapMusic(void);
// TODO: actorCountGoalRewardUpdate has no documented signature
void minecartCoinGoalUpdateJungleJapes(void);
void minecartCoinGoalUpdateFungiForest(void);
void minecartCoinGoalUpdateCreepyCastle(void);
void actorPerMapCarrierUpdate(void);
u8 actorSpawnNumberedTargetsUpdate(u16 arg0, u16 arg1);
void targetGameHideCounter(void);
void targetGameEndRound(void);
void actorStartRewardCutscene(u8 arg0, u8 arg1);
// TODO: actorTargetGameHostUpdate has no documented signature
void actorBehaviourNoop(void);
void actorGatedTargetGameHostUpdate(void);
void actorPhotoSubjectUpdate(void);
void cutsceneRestoreUpdate(void);
void actorPresentBeforePlayerUpdate(void);

// global_asm/done/code_CB230.c
void actorUpdateNearestSpotlight(void);
void spotlightFollowerStep(s16 arg0, s16 arg1, u16 arg2);
void spotlightFollowerSubmergedUpdate(void);
void spotlightFollowerUpdate(void);
void timedWarpTargetUpdate(void);

// global_asm/code_CBEA0.c
void actorStubCBEA0_00(void);
void actorStubCBEA0_01(void);
void actorStubCBEA0_02(void);
void actorStubCBEA0_03(void);
void actorStubCBEA0_04(void);
void actorStubCBEA0_05(void);
void actorStubCBEA0_06(void);
void actorStubCBEA0_07(void);
void actorStubCBEA0_08(void);
void actorStubCBEA0_09(void);
void actorStubCBEA0_10(void);
void actorStubCBEA0_11(void);
void actorStubCBEA0_12(void);
void actorStubCBEA0_13(void);
void actorStubCBEA0_14(void);
void actorStubCBEA0_15(void);
void actorStubCBEA0_16(void);
void actorStubCBEA0_17(void);
void actorStubCBEA0_18(void);
void actorStubCBEA0_19(void);
void actorStubCBEA0_20(void);
void actorStubCBEA0_21(void);
void actorStubCBEA0_22(void);
void actorStubCBEA0_23(void);
void actorStubCBEA0_24(void);
void actorStubCBEA0_25(void);
// TODO: bannerTextUpdate has no documented signature
// TODO: renderBannerText has no documented signature

// global_asm/code_CC800.c
void collectibleCountsClear(void);
s32 playerGetModelAssetId(void);
void playerSpawnMinecart(Actors actorIndex, u8 arg1, Actor *player);
void playerMountBarrel(Actor *arg0, Actor *arg1);
void playerSetupViewports(void);
Struct80750948 *cameraFindViewportEntry(u8 arg0);
// TODO: playerAllocSlots has no documented signature
void playerRestoreHeldActor(void);
void cameraSetViewportYRange(s16 arg0, s16 arg1);
// TODO: kongChainInit has no documented signature
void playerSetupCharacterForSlot(s32 arg0, u8 arg1);
void playerSpawnMapHelpers(void);
void actorSetInteractionTimer(Actor *arg0);
u8 playerLookupKongByActorType(s16 arg0);
s32 playerGetResolvedKongId(s32 playerIndex);
// TODO: playerSetKongByActorType has no documented signature
void playerCycleKongDebug(void);
// TODO: playerApplyCharacterModel has no documented signature but has been matched
void playerWarpToSpawnPoint(s32 exitIndex);
void playerRespawnResetPhysics(s32 arg0);
void playerRevertAnimalTransformation(Actor *arg0, PlayerAdditionalActorData *arg1);
void playerRestoreKongState(Actor *arg0, PlayerAdditionalActorData *arg1);
void playerSyncInventoryOnSpawn(s32 arg0);
void loadExits(Maps map);
void playerCheckSpawnerFlagFixup(Maps);
ExitData *getExitData(s32 exitIndex);
s8 playerResolveHitDamage(s8 arg0, Actor *arg1);
s32 playerAddHealthDelta(u8 playerIndex, s8 arg1);
void playerResetSpawnGlobals(void);
void playerRefillConsumables(s32 arg0);
void playerDebugMaxKongAbilities(s32 playerIndex, s32 arg1, s32 arg2);
void playerCopyCameraToEye(u8 playerIndex);
s32 playerKongHasWorldGoldenBanana(void);

// global_asm/code_CEAE0.c
void playerUpdateSoundEffect0(void);
void playerUpdateSoundEffect2(void);
void playerUpdateSoundEffect3(void);
void playerUpdateSoundEffect4(void);
void playerUpdateSoundEffect6(void);
void playerUpdateSoundEffect1(void);
void playerUpdateSoundEffect7(void);
void playerUpdateSoundEffect5(void);
void playerCheckAndResetCarriedActor(Actor *arg0);
Actor *actorResolveKillCreditOwner(Actor *actor);
void playerSetRecentAttacker(Actor *actor, PlayerAdditionalActorData *arg1);
void playerRecordHitSource(Actor *arg0, Actor *arg1, s32 arg2);
s32 playerHitSourceIsStale(s32 arg0);
void playerClearStaleHitSource(void);
void playerClearCarriedItemState(void);
void playerCheckAndClearCarriedItem(void);
void playerUpdateSlopeSlidePhysics(void);
// TODO: playerUpdateCommon has no documented signature
void playerUpdateScaleAndPhysics(void);
void playerCheckQueueDropCallback(void);
void playerCheckLandingSfx(void);
s16 mathAngleSignedDistance(s16 arg0, s16 arg1);
s16 mathAngleDistance(s16 arg0, s16 arg1);
s16 mathAngleEaseToward(s16 arg0, s16 arg1, f32 arg2);
s16 mathAngleLerp(s16 arg0, s16 arg1, f32 arg2);
// TODO: playerClampToWaterSurface has no documented signature
void playerDecelerateAndApplyMotion(void);
void playerApplyDecelVelocityVector(f32 arg0);
void playerSetUnk586Flag(void);
void playerApplyFullPhysics(void);
void playerApplyMotionWithHorizontalVelocity(void);
void playerApplyHorizontalMotion(void);
void playerApplyGravityAndMotion(void);
void playerApplyMotion(void);
void applyActorYAcceleration(void);
void playerApproachOrApplyMotion(void);
s32 playerIsDamageOrKnockbackState(void);
// TODO: playerUpdateHorizontalVelocity has no documented signature
// TODO: playerApproachVelocity has no documented signature
f32 mathApproachF32(f32 currentSpeed, f32 desiredSpeed, f32 boostAmount);
void playerApplyDeceleration(void);
s16 actorGetStateFlags(Actor *arg0);
s16 playerSelectMoveTier(Actor *arg0, f32 arg1, f32 arg2, s16 arg3, s16 arg4);
s32 playerSelectWalkRunState(Actor *arg0, f32 arg1, f32 arg2, s32 arg3);
u32 playerSelectCarryState(Actor *arg0, f32 arg1, f32 arg2, s32 arg3);
s16 playerSelectSurfaceState(Actor *arg0, f32 arg1, f32 arg2, s32 arg3);
s32 playerSelectSurfaceMoveTier(Actor *arg0, f32 arg1, f32 arg2, s16 arg3, s16 arg4);
s16 playerSelectCarryMoveState(Actor *arg0, f32 arg1, f32 arg2, s32 arg3);
s32 playerSelectCarryMoveTier(f32 arg0, f32 arg1);
// TODO: playerStartPickupApproach has no documented signature
void playerRegisterHeldActorFollow(f32 arg0);
void playerComputePickupHoldPitch(void);
// TODO: playerHeldActorFollowStep has no documented signature
void playerRegisterHeldActorAlign(void);
// TODO: playerHeldActorAlignStep has no documented signature
void playerGetHoldNodeIndices(s32 *arg0, s32 *arg1);
void playerThrowHeldActor(Actor *arg0);
void playerDropHeldActor(Actor *arg0);
void actorReleaseFromPlayerHold(Actor *arg0);
void playerUpdateIdleVariantsAndBubbles(void);
void playerSpawnJumpTrailEffects(void);
void playerSpawnSpiralDriftEffects(void);
// TODO: playerCheckLedgeGrab has no documented signature
u8 playerProbeLedgeAhead(Actor *arg0, f32 *arg1, u8 arg2, f32 arg3);
void playerSetBaseGravityIfFalling(void);
void playerSetTerminalVelocity700(void);
void playerSetTerminalVelocity658(void);
void playerSetTerminalVelocity754(void);
void setYAccelerationFrom80753578(void);
void playerSetTerminalVelocity594(void);
void playerSetTerminalVelocity5B0(void);
void playerSetTerminalVelocity6E4(void);
void playerEnterFall(Actor *arg0);
void playerResumeLocomotion(Actor *arg0);
void playerEnterBarrelTransition(Actor *arg0);
void playerSetCarryMoveParams(void);
void playerSetNormalMoveParams(void);
void playerSetTerminalVelocity578(void);
void playerInitMoveParams(void);
void playerInitNormalMoveParams(void);
void playerSetLargeModeScale(f32 arg0);
// TODO: playerSetSizeMode has no documented signature
void playerScaleTransitionStep(void);
s32 playerSlotMatchesSizeMask(s32 arg0, u8 playerIndex);
void playerOverrideUnderwaterSlopeType(Actor *arg0);
void playerSetRenderFlag4(Actor *arg0, s32 arg1, s32 arg2);
void actorChildEffectUpdate(void);
u8 playerIsSmallerThanAttacker(Actor *arg0, Actor *arg1);
void playerClampWaterSurfaceHeight(Actor *arg0);
s16 mathAngleFromVector2D(f32 arg0, f32 arg1);
s32 playerCanCollideWithActor(Actor *arg0);
void playerStateCarried(void);
void playerClampYAboveFloor(void);
void playerInputUpdate66(void);
void playerInputUpdateNoop(void);
void playerInputUpdate1AndCheckLocomotion(void);
void playerStateSwimAnimalSurface(void);
void playerStateSwimAnimalLeap(void);
void playerStateSwimAnimalUnderwater(void);
void playerStateSwimAnimalSurfaceCharge(void);
void playerStateSwimAnimalUnderwaterCharge(void);
void playerInputUpdate65(void);
void playerStateDamageFall(void);
void playerStateDeathTransition(void);
void playerStateExitTransition(void);
void playerStateGameOver(void);
void playerStateSquishDeath(void);
void playerInputUpdate0(void);
void playerInputUpdate1InitScript0(void);
void playerInputUpdate1(void);
void playerInputUpdate62(void);
void actorRegisterCurrentActorGlobalCallback(void *arg0);
void actorRegisterSnapToBoneCallback(void);
void playerInputUpdateByMap(void);
void playerInputUpdate5D(void);
void playerInputUpdate5E(void);
void playerInputUpdateByMapDirect(void);
void playerInputUpdateNode3(void);
void playerInputUpdateNode2(void);
void playerSyncParentAndInputUpdate(s32 arg0);
void playerInputUpdate61(void);
void playerInputUpdate63(void);
void playerStateRidingActor(void);
void playerInputUpdate64(void);
void playerInputUpdateWaitC9(void);
void playerRegisterWeaponHudRenderCallback(s16 arg0);
void playerRegisterInstrumentHudRenderCallback(s16 arg0);
void playerRegisterCameraHudRenderCallback(s16 arg0);
void playerStateFairyPhoto(void);
void playerStateFairyPhotoSwim(void);

// global_asm/code_D78D0.c
void playerStateFirstPerson(void);
void playerStateFairyCamera(void);
void playerStateFirstPersonSwim(void);
void playerStateFairyCameraSwim(void);
void playerStateIdle(void);
void playerStateThrustFlight(void);
void playerStateGunIdle(void);
void playerStateGunCrouch(void);
void playerStateMove(void);
void playerStateGunMove(void);
void playerUpdateFallTimer(void);
void playerUpdateFallAndStepSounds(void);
void playerStateFall(void);
void playerStateGunFall(void);
void playerStateLongFall(void);
void playerApplyImpactRumble(s32 arg0);
void playerStateSlideCameraInit(void);
void playerStateSlide(void);
void playerStateSlideSteep(void);
void playerStateSlideMedium(void);
void playerStateSlideGentle(void);
void playerStateFellOut(void);
void playerStateSlideFall(void);
void playerStateSlideBrake(void);
void playerStateSlideReverse(void);
void playerStateSkidTurn(void);
void playerUpdateTargetYawFromStick(void);
void playerStateBoostedJump(void);
void playerInputUpdate5(void);
void playerStateJump(void);
void playerStateSprintJump(void);
void playerStateAirAttack(void);
void playerStateGunJump(void);
void playerStateBackflip(void);
void playerStateFlapGlide(void);
void playerStateHover(void);
void playerStateGroundPound(void);
void playerStateTurnDecel(void);
void playerStateSlopeSlide(void);
void playerInputUpdate1WithZeroUnk4(void);
void playerStateAttack(void);
void playerStateWalkDecel(void);
void playerStateBrake(void);
void playerStateRunAttack(void);
void playerStateSteepSlide(void);
void playerStateDecelMotion(void);
s32 playerCheckSlopeLaunchArc(void);
void playerStateSlopeSlideArc(void);
void playerInputUpdate8(void);
void playerStateSwimTurn(void);
void playerStateSwimTread(void);
void playerStateSwimIdle(void);
void playerStateSwimDrown(void);
void playerStateSwimPaddle(void);
void playerStateHurtSwim(void);
void playerStateSurfaceSwimSprint(void);
void playerStateSwimSink(void);
void playerStateSwimDrift(void);
void playerStateDeath(void);
void playerStateUnderwaterPaddle(void);
void playerStateSprintIdle(void);
void playerStateSprintMove(void);
void playerStateScriptTransition(void);
void playerStateCrouchExit(void);
void playerStateCrouchHighJump(void);
void playerStateCrouchLeap(void);
int playerSwimSurfaceCheck(void);
void playerStateSurfaceSwim(void);
void playerStateSwimExit(void);
void playerStateSurfaceTreadWater(void);
void playerStateWaterJump(void);
void playerStateLaunchWait(void);
void playerStateLaunchWaitSwim(void);
void playerStateLaunched(void);
void playerStateDamageFallTumble(void);
void playerApproachAirVelocity(void);
void playerUpdateAirTumble(void);
void playerClearPitchRollFlags(Actor *actor);
void playerStateCutsceneIdle(void);
void playerStateTransformSparkles(void);
void playerStatePonytailFloat(void);
void playerStatePonytailTwirl(void);
void playerStateHoldMoveRamp(void);
void playerStateThrowCarried(void);
void playerStateHoldPickup(void);
void playerStateCrouch(void);
void playerStateCrawl(void);
void playerStateHoldWalk(void);
void playerStateHoldRun(void);
void playerStateHoldIdle(void);
void playerStateHoldPutDown(void);
void playerStateHoldThrow(void);
void playerStateHoldJump(void);
void playerInputUpdate12(void);
void playerStateWalkToDestPoint(void);
void playerStateWarpFade(void);
void playerStateWarpPad(void);
void playerStateKnockbackTumble(void);
void playerStateWarpShrink(void);
void playerStepForwardSpeedTowardTarget(f32 arg0);
void playerStateSwingHang(void);
// TODO: playerStateSwingLeap has no documented signature
void playerFindClosestTargetActor(void);
void playerStateMapPathHang(void);
void playerStateMapPathJumpOff(void);
void playerStateLedgeHang(void);
void playerStateLedgeClimb(void);
void playerStateCutsceneTransition(void);
void playerStateCutscenePause(void);
void playerStateBarrelBlast(void);
void playerStateResumeFromCutscene(void);
void playerStateDialogueWait(void);
void playerStateDialogueHold(void);
void playerStateShrinkToPoint(void);
void playerStateGrowFromPoint(void);

// global_asm/code_E4090.c
void playerHolsterGun(Actor* arg0, PlayerAdditionalActorData *arg1, u8 arg2);
void playerDrawGun(Actor* arg0, PlayerAdditionalActorData *arg1, u8 arg2);
void playerToggleGun(Actor* arg0, PlayerAdditionalActorData *arg1, u8 arg2);
void mathAngleStepToward(s16 *arg0, s16 arg1, s16 arg2);
void mathAngleStepTowardThreshold(s16 *arg0, s16 arg1, s16 arg2, s16 arg3);
void mathAngleStepForward(s16 *arg0, s16 arg1, s16 arg2);
// TODO: handleInputsForControlState has no documented signature
u16 inputRemapButtons(u16 arg0, u16 *arg1);
f32 mathScaleByAngleDeltaCos(f32 arg0, s16 arg1, s16 arg2);
void playerProjectMoveSpeedOntoAngle(s16 arg0);
void playerClearMoveTarget(void);
void playerUpdateMoveTargetFromStick(void);
void playerInputUpdateStickFacingYaw(void);
void playerInputUpdateStickFacingYawSlow(void);
f32 inputLerpByStickAbsX(f32 arg0, f32 arg1);
f32 inputLerpByStickAbsY(f32 arg0, f32 arg1);
void playerInputUpdateStickMoveTarget(void);
void playerStepYawTowardTarget(void);
void playerStepYawTowardAngle(void);
void playerInputUpdateFacingYawNormal(void);
void playerInputUpdateFacingYawOffset(void);
void playerInputUpdateMoveTargetClamped(void);
void playerInputUpdateMoveTargetWithDeadzone(void);
// TODO: playerTurnByStickX has no documented signature
// TODO: playerInputUpdateMoveTargetWithDeadzone2 has no documented signature
void playerPathMoveByStickYAndTurn(void);
void playerPathMoveByStickY(void);
void playerClampYawToArc(void);
void playerSetMoveSpeedFromStickX(void);
void playerStepYawAndProjectSpeed(void);
void playerInputNoop(void);
void playerInputHandleAButtonSlopeJump(void);
void playerInputHandleAButtonState0(void);
void playerInputHandleAButtonJump(void);
void playerInputHandleAButtonState17(void);
void playerInputHandleAButtonGravity(void);
void playerInputHandleAButtonState41(void);
void playerInputCheckBButtonChargeCallback(void);
void playerInputHandleAButtonState61(void);
// TODO: playerFireWeapon has no documented signature
// TODO: actorTestNodeSegmentCollision has no documented signature
void playerInputToggleActiveState(Actor *arg0);
u8 playerCanThrowOrange(void);
void playerInputHandlerCheckZAndTriggerState2C(void);
void playerFireWeaponIfOwned(void);
void playerFireWeaponFirstPerson(void);
void playerInputHandlerCheckBAndFireWeapon(void);
void playerInputHandleZButtonCrouch(void);
void playerInputCheckZButtonResume(void);
void playerInputHandleAButtonKong(void);
void playerInputHandleAButtonSub17(void);
void playerInputHandleAButtonSub61(void);
void playerInputHandleAButtonSub58(void);
void playerFlipHeading180(void);
void playerInputInitCannonLaunch(void);
void playerInputHandleAButtonSub5A(void);
void playerInputUpdateCannonAim(void);
void playerInputClearVelocity(void);
void playerInputSetBaseGravity(void);
void playerInputStepCannonPitch(void);
void playerInputHandleCannonBButton(void);
void playerInputHandlerResumeDecel(void);
void playerInputStopSoundOnZRelease(void);
void playerInputResetCannonPitch(void);
void playerStepPitchAngleToward(f32 arg0);
void playerInputHandleStickAction(void);
void playerInputHandlerStartScript15(void);
void playerInputHandleBButtonGun(void);
s32 playerInputCheckBButtonTarget(void);
void playerInputHandleBButtonPunch(void);
void playerInputHandleBButtonSpecial(void);
void playerInputHandleZButtonInteract(void);
void playerInputHandleZButtonState4B(void);
void playerInputThrowHeldActor(void);
void playerInputHandleAButtonFire(void);
void playerInputHandleZButtonFire(void);
void playerInputHandleZButtonShoot(void);
void playerInputUpdateStickSwimming(void);
s32 actorAnyActiveHasFlag2000000(void);
void playerInputCheckInstrumentPlayback(void);
s32 playerInputCheckTargetMoved(Actor *arg0);
u8 playerIsOnOwnInstrumentPad(Actor *arg0);
s32 playerInputCheckMultiplayerPlayerTarget(void);
void playerInputStartTransitionToMap(Maps map, s32 arg1, s32 arg2);
int playerInputCanSlam(void);
void playerInputCheckGroundPound(void);
void playerInputHandlerNoop1(void);
void playerInputHandlerNoop2(void);
void playerInputQueueCrouchCallback(void);
void playerInputQueueCrouchCallbackDirect(void);
void playerInputQueueGunState5F(void);
void playerInputQueueGunAimState60(void);
void playerInputHandleRButtonCameraLock(void);
void playerInputHandleRButtonReleaseCameraLock(void);
void playerInputRequestPause(void);
void playerInputRecordAPress(void);
void playerInputRecordBPress(void);
void playerInputCalculateStickForwardSpeed(void);
void playerInputCalculateStickTurnRate(void);
void playerInputStepTurnFacingAngle(void);
void playerInputUpdateStickTurnYaw(void);
void playerInputUpdateStickTurnYawFast(void);
void playerInputCalculateTurnStep(void);
void playerInputHandleAButtonJumpQueue(void);
void playerInputInitDashParams(void);

// global_asm/code_EBBE0.c
void playerInputCheckAButtonScriptTrigger(void);
void playerInputHandleBButtonDiveAttack(void);
void playerInputHandleBButtonRollingAttack(void);
void playerInputHandleBButtonSlideAttack(void);
void playerInputSetSubstate6(void);
void playerInputHandleBButtonComboPunch(void);
void playerInputHandleBButtonAttack(void);
void playerInputHandleAButtonSuperJump(void);
void playerInputHandleAButtonSuperJump2(void);
void playerInputHandleBButtonDashAttack(void);
void playerInputHandleCDownFairyCheck(void);
u8 playerCanDive(void);
void playerInputHandleCDownCameraSnap(void);
void playerInputSetCharacterDecelRate(void);
void playerInputResetDecelRate(void);
void playerInputSurfaceSwimBButtonNoop(void);
void playerInputHandleLadderClimb(void);
void playerInputUpdateLadderState(void);
void playerInputStepLadderClimb(void);
void playerInputCheckLadderTopOrBottom(void);
void playerInputRegisterAnimatedEffect(void);
void playerInputSetClimbTimer20(void);
void playerInputSetClimbTimer100(void);
void playerInputSetClimbTimer50(void);
// TODO: playerInputUpdateSteerAnim has no documented signature but has been matched
void playerInputReadLaneSteer(Actor *arg0, RaceAdditionalActorData *arg1);
void playerInputUpdateHeldActorVineClimb(void);
void playerInputSetHeldActorVineSpeed(void);
void playerInputClearHeldActorVineSpeed(void);
void playerInputPlayHeldActorClimbSfx(void);
void playerInputScaleHeldActorVineClimb(void);
void playerInputHandleZButtonReleaseVehicleThrottle(void);
void playerInputHandleAButtonVehicleJump(void);
void playerInputHandleRButtonVehicleSharpTurn(void);
void playerInputHandleRButtonReleaseVehicleSharpTurn(void);
void playerInputStepLane(void);
void playerInputHandleZButtonLaneRaceThrottle(void);
void playerInputHandleZButtonReleaseLaneRaceThrottle(void);
void playerInputHandleAButtonLaneRaceFire(void);
void playerInputHandleZButtonRideCrouch(void);
void playerInputHandleZButtonReleaseRideCrouch(void);
void playerInputHandleAButtonJumpOff(void);
void playerInputHandleAButtonLadderJump(void);
void playerInputHandleRButtonFixedLook(void);
void playerInputHandleBButtonSurfaceCharge(void);
void playerInputHandleBButtonUnderwaterCharge(void);
void playerInputDiveFromSurface(void);
u8 playerInputPostUpdate(void);
void playerInputTryEnterFairyCamera(s16 arg0);
void playerInputTryEnterFairyCameraOnLand(void);
void playerInputHandleCDownFairyCamera(void);
void playerLeaveFairyCamera(PlayerAdditionalActorData *PaaD);
void playerInputHandleCUpLeaveFairyCamera(void);
void playerInputHandleCDownLeaveFairyCamera(void);
void playerInputHandleZButtonLeaveFairyCamera(void);
void playerInputTakeFairyPhoto(s32 arg0);
void playerInputHandleBButtonFairyPhoto(void);
void playerInputHandleBButtonFairyPhotoInWater(void);
s32 playerTryEnterViewMode(s16 arg0, u8 arg1, u8 arg2);
void playerInputHandleCUpCameraZoomIn(void);
void playerInputHandleCLeftEnterFirstPerson(void);
void playerInputHandleCUpMode7(void);
void playerInputHandleCUpEnterFirstPersonInWater(void);
void playerInputCycleCameraZoom(void);
void playerInputCamRotateLeft(void);
void playerInputCamRotateRight(void);
f32 aimStickSpeedScale(void);
void cameraZoomIn(void);
void cameraZoomOut(void);
void cameraZoomStopSound(void);
void playerInputPostUpdateFirstPerson(void);
void playerInputUpdateStickFirstPersonAim(void);
void aimUpdateFromStick(void);
void playerInputHandleAButtonAimRight(void);
void playerInputHandleBButtonAimLeft(void);
void playerInputHandleAButtonAimUp(void);
void playerInputHandleBButtonAimDown(void);
void playerInputHandleCUpLeaveFirstPerson(void);
void playerInputHandleCDownLeaveFirstPerson(void);
void playerInputHandleCUpLeaveFirstPersonInWater(void);
void playerInputHandleCDownLeaveFirstPersonInWater(void);
void playerLeaveViewMode(Actor *arg0, u8 arg1);
void playerInputHandleAButtonShopConfirm(void);
void playerInputHandleBButtonShopDecline(void);
void playerInputHandleAButtonGroundJump(void);
void playerInputHandleBButtonPulse(void);
void playerInputWiggleOffStatusEffect(void);
void playerInputHandleAButtonReelGame(void);
void playerInputHandlerNoop3(void);
void playerInputHandleCUpRotate120(void);
void playerInputHandleCDownRotateMinus120(void);

// global_asm/code_EFDC0.c
u8 setAction(s16 actionIndex, Actor *actor, u8 playerIndex);
void playerStateSetCallbackParameters(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void playerStateDispatchQueuedCallback(void);
void playerStateInitApproachVelocity(void);
void playerStateEnterCrouchExit(void);
// TODO: playerCanTakeHit has no documented signature
void playerStateInitState23(void);
void playerStateInitState5F(void);
void playerStateInitState60(void);
void playerStateInitLaunchParams(void);
void playerStateInitTumble(void);
void playerEnterViewModeCommon(void);
void playerStateEnterFirstPerson(void);
void playerStateEnterFairyCamera(void);
void playerStateEnterFirstPersonSwim(void);
void playerStateEnterFairyCameraSwim(void);
void playerStateEnterState4F(void);
void playerStateEnterStunState1(void);
void playerStateEnterKnockbackState6(void);
void playerStateEnterElectrocute(void);
void playerStateEnterSquish(void);
void playerStateSetFlag8(void);
void playerStateInitKongAction69(void);
void playerStateBoostRiddenRacer(void);
void playerStateAdjustUpwardVelocity200(void);
void playerStateAdjustUpwardVelocity300(void);
void playerStateInitAnimalTransformation(void);
void playerStateInitKongAction78(void);
void playerStateDropAndResume(void);
void playerStateEnterFlattened(void);
void playerStateEnterSlideSlope(void);
void playerStateEnterFrozen(void);
void playerStateEnterState3C(void);
void playerStateEnterWaterFromAir(void);
void playerStateEnterWaterJump(void);
void playerStateEnterSwimExit(void);
void playerStateEnterHoldPickup(void);
void playerStateEnterGroundImpact(void);
void playerStateEnterAction24(void);
void playerStateEnterLedgeHang(void);
void playerStateEnterSwingHang(void);
void playerStateEnterMapPathHang(void);
void playerStateEnterState17(void);
void playerStateTakeHitAndDamage(void);
void playerStateEnterState10(void);
void playerStateEnterState11(void);
void playerStateEnterState12(void);
void playerStateEnterState29(void);
void playerStateEnterLaunchWait(void);
void playerStateDamageTargetCheck(void);
void playerStateDamageCheck4(void);
void playerStatePlayFirstAnimalCutscene(u16 actorBehaviourIndex);
void playerStatePlayFirstUseCutscene(Actor *arg0);
// TODO: playerStateSetLaunchVelocity has no documented signature
void playerRevertToSavedKong(void);
void playerStateThrowHeldActorAndResume(void);
void playerStateThrowHeldActorWithScript(void);
void playerStateEnterDamageTake(void);
void playerStateEnterLongFall(void);
void playerStateEnterFellOut(void);
void playerStateDamageSelector(void);
void playerTakeFallDamage(void);
void playerStateStopSfxAndClearCarried(void);
void playerStateEnterFallAndSetGravity(void);
void playerStateEnterWarpPad(void);
void playerStateEnterFadeWarp(void);
void playerStateEnterWarpShrink(void);
void playerStateDamageCheck(void);
void playerTakeQueuedDamage(void);
void playerStateCutsceneDamageCheck(void);
void playerStateDamageCheck5(void);
void playerStateTakeDamageAndDrop(void);
void playerStateDamageCheck2(void);
void playerStateDamageCheck3(void);
void playerTakeDamage(s16 arg0);
void playerStateEnterDamageReaction(void);
void playerStateEnterDamageReaction2(void);
void playerStateSetCartDamage(void);
void playerStateEnterBarrelBlast(void);
void playerStateSpawnParticles(void);
void playerStateStopChannelAndClearCarried(void);
void playerStateDropHeldActor(void);
void playerStateDropHeldActorAndScript(void);
void playerStateDropHeldActorSetKong(void);
void playerStateDropHeldActorSetKong2(void);
void playerStateNoop1(void);
void playerStateNoop2(void);
void playerStateEnterMpEliminated(void);
void playerStateClearCarriedSetFlags(void);
void playerStateLockMovementAndResume(void);
void playerStateEnterCutscenePause(void);
void playerStateClearCarriedAndCallF00BC(void);
void playerStateEnterClimbTree(void);
void playerStateEnterKnockbackState(void);
void playerStateEnterPulseForm(void);
// TODO: playerStateSetFlagsByActorType has no documented signature
void playerStateEnterFairyReward(void);
void playerStateEnterShrinkToSavedPoint(void);
void playerStateEnterGrowFromSavedPoint(void);
void playerStateEnterBoostedJump(void);
void playerStateEnterSlideBrake(void);
void playerStateEnterSlideReverse(void);

// global_asm/code_F56F0.c
void playerKongStopAudioChannels(Actor *arg0, u16 arg1);
void playerKongPlayHolsterSfx(Actor *arg0);
void playerKongHolsterGun(Actor *arg0);
void playerKongDrawGun(Actor *arg0);
void playerKongClearFlagsByActorType(Actor *arg0);
void playerKongSpawnTransformationSmoke(Actor *arg0);
void playerTransformAnimalStartSfx(Actor *arg0);
void playerTransformAnimalEndSfx(Actor *arg0);
void playerFireWeaponPrimary(s32 arg0);
void playerScriptCmdNop(s32 arg0);
void scriptCmdCompareSpeedXZ(Actor *arg0);
void scriptCmdCompareMoveTier(Actor *arg0);
void playerResumeLocomotionDecel(Actor *arg0);
void playerD0150Wrapper(Actor *arg0);
void playerKongCalculateHealthScale(Actor *arg0);
s32 mathCalculateRatioClamped(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
// TODO: playerWeaponCalculateTrajectory7 has no documented signature but has been matched
// TODO: playerWeaponCalculateTrajectory4 has no documented signature but has been matched
// TODO: playerWeaponCalculateTrajectory22 has no documented signature but has been matched
// TODO: playerWeaponCalculateTrajectory23 has no documented signature but has been matched
// TODO: playerWeaponCalculateTrajectory24 has no documented signature but has been matched
// TODO: playerWeaponCalculateTrajectory25 has no documented signature but has been matched
// TODO: playerWeaponCalculateTrajectory26 has no documented signature but has been matched
f32 mathAngleRadDeltaTurns(f32 *arg0, f32 arg1);
void playerWeaponAimTarget(Actor *arg0, AnimationStateUnk1C *arg1, s32 *arg2);
// TODO: playerWeaponSpawnProjectile has no documented signature
// TODO: kongChainUpdateDiddy has no documented signature
// TODO: playerWeaponCrosshairUpdate has no documented signature
// TODO: playerWeaponCrosshairRender has no documented signature but has been matched
// TODO: playerWeaponUpdateHomingTarget has no documented signature
// TODO: playerWeaponFireGun has no documented signature but has been matched
// TODO: playerWeaponReload has no documented signature but has been matched
// TODO: playerWeaponSpawnMuzzleFlash has no documented signature
void playerWaypointPathsLoad(s16 map);
// TODO: actorSetPositionAndFacingAngle has no documented signature but has been matched
void playerWaypointPathStart(u8 arg0, Actor *arg1, Actor *arg2, s16 arg3, u8 arg4);
// TODO: deferredEntryFree has no documented signature but has been matched
void playerWaypointPathStartPacked(Actor *arg0, Actor *arg1, s16 arg2, s16 arg3);
void playerWaypointPathStartLineFromPoint(Actor *arg0, ExitData *arg1, u8 arg2);
void playerWaypointPathStartLineFromActor(Actor *arg0, s16 arg1, s16 arg2, u8 arg3);
void playerWaypointSnapInput(void);
void timerDecrementOrSetFlag(u16 *arg0, s16 *arg1, u8 *arg2, u16 arg3);
// TODO: playerStateWaypointAimUpdate has no documented signature
// TODO: playerWaypointPathsParse has no documented signature but has been matched
f32 mapGetVoidHeightForCharacter(s16 arg0);

// global_asm/code_F9450.c
void gridRebuildNodeLists(void);
void gridBuildNodeLists(void);
void gridSetNodeBounds(u8 playerIndex, f32 x, f32 y, f32 z, f32 arg4);
// TODO: gridAppendPositionNode has no documented signature
s32 gridTypeEntryIndex(s16 arg0);
s32 gridCoordsToIndex(f32 arg0, f32 arg1);
// TODO: gridMoveNode has no documented signature
void gridAddModelNode(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5);
// TODO: gridFreeAllNodeLists has no documented signature
void gridFreeAllActiveNodes(void);
// TODO: gridActiveNodeCreate has no documented signature but has been matched
s32 gridResolveQueueSlot(s32 arg0, s32 actorBehaviourIndex, u8 arg2);
void cutsceneStartFlag16CPath(void);
// TODO: gridCollectItem has no documented signature
void gridSpawnBunchItems(u8 arg0, s16 arg1, Actor *arg2);
void gridSpawnAmmoCrateItems(u8 arg0, s16 arg1, Actor *arg2, u16 arg3);
s32 actorTypeIsRespawnPickup(s32 arg0);
s32 modelTypeIsRespawnPickup(s32 arg0);
void respawnPickRandomPickup(s32 *arg0, s32 *arg1);
void delayedSpawnQueueAdd(s32 arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5);
s32 delayedSpawnQueueContains(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void delayedSpawnQueueAddActor(s32 arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4);
void delayedSpawnQueueAddRandomEffectPickup(s16 arg0, s16 arg1, s16 arg2);
void delayedSpawnQueueAddModel(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
void delayedSpawnQueueTick(void);
// TODO: gridCollectNodesInBounds has no documented signature
// TODO: gridDispatchRect has no documented signature but has been matched
s32 gridCheckNodeCondition(s16 arg0, u8 arg1, u16 arg2);
void gridUpdatePlayerNodes(u8 playerIndex);
u8 kongUsesAbilityEnergy(s16 arg0);
s32 anyKongUsesAbilityEnergy(void);
void gridTickPlayers(void);
s32 listContainsS16(s16 arg0);
// TODO: effectSpawnRandomSpread has no documented signature
f32 pickupModelYOffset(s32 arg0);
// TODO: gridCollectActorsInRange has no documented signature
// TODO: playerStateHandleSoundEffects has no documented signature

// global_asm/hud.c
PlayerHUD* slotQueueGetAddress(u8 playerIndex);
void slotQueueAnglesToViewPoint(f32 xRotation, f32 yRotation, f32 *xOut, f32 *yOut, f32 *zOut);
void slotQueueGetPosition(s32 HUDItemIndex, f32 *xOut, f32 *yOut, f32 *zOut);
// TODO: slotQueueUpdateGoldenBananaTotal has no documented signature
void slotQueueInit(s32 arg0);
void slotQueueSetShownValue(u8 arg0, u8 playerIndex, s32 arg2);
u16 slotQueueGetValue(u8 arg0, u8 playerIndex);
void slotQueueUpdate(s32 HUDItemIndex, u8 arg1, s32 arg2);
void slotQueueStaggerNodeDelays(s32 HUDItemIndex);
void slotQueueClearFlags(s32 HUDItemIndex, s32 arg1);
void slotQueueCancel(s32 HUDItemIndex, s32 arg1);
void slotQueueSetIconAlpha(u8 *arg0, s32 arg1, s32 arg2);
s32 countBananaFairies(void);
u16 slotQueueGetMaxValue(s32 HUDItemIndex, s32 playerIndex); // getMaxItemCapacity(HUDItemIndex, playerIndex)
void changeCollectableCount(s32 HUDItemIndex, u8 playerIndex, s16 amount);
void bitfieldSetMappedFlag(u16 *arg0, Maps map);
void bitfieldClearMappedFlag(u16 *arg0, Maps map);
u8 bitfieldHasMappedFlag(u16 arg0, Maps map);
// TODO: slotQueueNormalizeSpriteScale has no documented signature but has been matched
void slotQueueReleaseSlot(s32 HUDItemIndex);
void slotQueueReleaseAll(void);
// TODO: slotQueueAllocSpriteNode has no documented signature but has been matched
// TODO: slotQueueAllocLabelNode has no documented signature but has been matched
// TODO: effectSetDirection has no documented signature but has been matched
// TODO: effectSpawnSprite has no documented signature but has been matched
// TODO: slotQueueSpawnNodes has no documented signature
// TODO: effectSpriteUpdatePosition has no documented signature but has been matched
// TODO: slotQueueInitEffectSprites has no documented signature
// TODO: slotQueueSpawnSingleNode has no documented signature
// TODO: slotQueueDrawLabel has no documented signature
// TODO: slotQueueDrawPlayerLabels has no documented signature
// TODO: slotQueueNodeUpdate has no documented signature but has been matched
Gfx *slotQueueStateFadeIn(s32 HUDItemIndex, Gfx *dl);
s32 slotQueueGetCountStep(s32 arg0);
Gfx *slotQueueStateMoveToTarget(s32 HUDItemIndex, Gfx *dl);
Gfx *slotQueueStateFadeOut(s32 HUDItemIndex, Gfx *dl);
Gfx *slotQueueBuildDisplayList(Gfx *dl);
void slotQueueSelectPlayerResource(u8 arg0);
void *slotQueueGetSpriteAsset(u32 arg0);
// TODO: slotQueuePushActiveMask has no documented signature
void slotQueueClearAllFlags(void);
void slotQueueReset(void);
// TODO: slotQueuePopActiveMask has no documented signature
void slotQueueSetDisplayMode(u8 HUDItemIndex, u8 playerIndex, u8 arg2);
u8 slotQueueGetDisplayMode(u8 HUDItemIndex, u8 playerIndex);
s32 inventoryGetGoldenBananaTotal(void);

// global_asm/code_100180.c
void func_global_asm_806FB480(void);
void textBlitNoop100180(void);
// TODO: textBlitGlyph has no documented signature
// TODO: textBlitString has no documented signature
void textBlitDash(s32 arg0);
// TODO: textMapCharToGlyph has no documented signature
void textFontInitTables(void);
void *textFontLoadSheet(s16 textureIndex);
void textFontAgeSheets(void);
s32 getCenterOfString(s16 renderStyle, u8 *string);
s16 textCountNonSpace(u8 *arg0);
Gfx *textLoadFontSheetGfx(Gfx *dl, u8 arg1, s16 arg2);
Gfx *printStyledText(Gfx *dl, s16 style, s16 x, s16 y, u8 *string, u32 extraBitfield);
// TODO: textObjectDrawFlat has no documented signature
// TODO: textObjectDrawRotated has no documented signature
// TODO: textDrawString has no documented signature
// TODO: textGetCharAdvance has no documented signature
u8 textGetFontHeight(s16 arg0);

// global_asm/code_1025E0.c
Gfx *textDrawStringCentered(Gfx *dl, s16 style, char *string, s16 y, u8 extraBitfield);
Gfx *textDrawStringLeftAligned(Gfx *dl, s16 style, char *string, s16 y);
void gfxResourceListReset(void);
Struct80754AD0 *gfxResourceFindById(s16 arg0);
// TODO: gfxResourceCopyEntry has no documented signature
f32 gfxResourceGetTimer(s16 arg0);
void gfxResourceSetTimer(s16 arg0, f32 arg1);
void gfxResourceFree(s16 arg0);
s16 gfxResourceCreate(s16 arg0, u8 *arg1, u8 arg2, f32 arg3, f32 arg4, f32 arg5);
void gfxResourceSetString(s16 arg0, char *arg1);
void mathRadianEaseToward(f32 *arg0, f32 *arg1);
Gfx *textDrawAnimated(Gfx *dl, s16 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);

// global_asm/code_103AB0.c
Gfx *playerViewGfxSetup(Gfx *dl, u8 arg1);
Gfx *playerViewDrawCenterMask(Gfx *dl, Actor *arg1);
Gfx *playerViewDrawCrosshair(Gfx *dl, Actor *arg1);
Gfx *playerViewDrawCornerMasks(Gfx *dl);
Gfx *playerViewCornerMasksCallback(Gfx *dl, Actor *arg1);
// TODO: playerViewDrawCameraViewfinder has no documented signature
Gfx *playerViewDrawPhotoResult(Gfx *dl, Actor *arg1);
// TODO: playerViewDrawScopeCrosshair has no documented signature
Gfx *playerViewDrawCameraShutter(Gfx *dl, Actor *arg1);
// TODO: color5551ToSepia has no documented signature
s16 *sepiaCopyFramebufferTile(s16 *arg0, s16 *arg1);
void *playerViewLoadPresetPhoto(void);
// TODO: playerViewCaptureSepiaPhoto has no documented signature
// TODO: color5551LerpToWhite has no documented signature
void color5551CopyLerpToWhite(u16 *arg0, s16 **arg1, f32 arg2);
void lensFlareAddSource(f32, f32, f32, f32, f32, f32, f32, u32, u32, u32);
Gfx *playerViewSetPrimaryViewport(Gfx *dl);
Gfx *lensFlareBuildDisplayList(Gfx *dl);
s16 zbufferDepthToDistance(s16 arg0);
u16 zbufferReadDepth(s16, s16);
// TODO: playerViewUpdateDepthProbes has no documented signature
// TODO: lensFlareDrawSource has no documented signature
void underwaterTintReset(void);
// TODO: underwaterTintBuildDisplayList has no documented signature
void gfxDrawTexturedTileGridDefault(Gfx **dl, void *texture, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 argA, f32 argB, f32 argC);
void gfxDrawTexturedTileGridSimple(Gfx **dl, void *texture, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 argA, f32 argB, f32 argC, u8 argD, u8 argE);
// TODO: gfxDrawTexturedTileGrid has no documented signature
Gfx *gfxFillScreenColor(Gfx *dl, u8 r, u8 g, u8 b, u8 a);
// TODO: gfxBuildScanlineNoise has no documented signature
void viewportShrinkToCenter(u8 arg0);
// TODO: screenFadeDrawGradient has no documented signature
// TODO: screenFadeDrawSpinTexture has no documented signature
void vtxGradientSetPosition(u16 arg0);
void vtxGradientSetColorA(u8 arg0, u8 arg1, u8 arg2);
void vtxGradientSetColorB(u8 arg0, u8 arg1, u8 arg2);
// TODO: vtxSetColor has no documented signature but has been matched
// TODO: vtxSetQuadGradientColors has no documented signature
// TODO: vtxSetPosTex has no documented signature
// TODO: screenFadeUpdate has no documented signature
Gfx *gfxDrawSplitScreenDividers(Gfx *);
void lightSetOverrideColor(f32 arg0, f32 arg1, f32 arg2);
// TODO: gfxDrawBackgroundQuad has no documented signature
// TODO: gfxDrawSkybox has no documented signature but has been matched
void gfxBackgroundReset(void);
void lensFlareAddFromAngle(s16 arg0, s16 arg1, u8 arg2);
// TODO: gfxDrawSkySprite has no documented signature
// TODO: gfxWrapRectSpan has no documented signature
// TODO: gfxGetBackgroundTint has no documented signature
// TODO: gfxDrawRotatedTiledBackground has no documented signature
// TODO: gfxBuildScrollingBackground has no documented signature
Gfx *gfxClearScreenSetViewportScissor(Gfx *dl);
// TODO: gfxDrawMapBackground has no documented signature
// TODO: gfxDrawPlayerViewBackground has no documented signature
void gfxSetBackgroundBlend(f32 arg0);

// global_asm/code_10D2D0.c
// TODO: healthHudDraw has no documented signature
// TODO: healthHudReset has no documented signature but has been matched
void healthApplyPendingDelta(s32 playerIndex, CharacterChange *arg1, PlayerProgress *arg2, s32 arg3);
Gfx *healthHudUpdateDraw(Gfx *dl, s16 arg1, CharacterChange* arg2);
Gfx *healthHudDrawAll(Gfx *dl);
s32 healthGetPerMelon(void);
void healthRefill(u8 playerIndex);

// global_asm/code_10E1D0.c
void transitionStart(u8 arg0);
// TODO: fbBuildTileTable has no documented signature
// TODO: meshBlobParse has no documented signature
// TODO: meshComputeVertexRanges has no documented signature but has been matched
// TODO: meshDrawTextured has no documented signature
// TODO: meshApplyAnimation has no documented signature
// TODO: fbCopySetAlpha has no documented signature
// TODO: transitionRunFrame has no documented signature
void transitionBeginDisplayList(Mtx *arg0, Gfx **dlp);
void transitionInit(void);
// TODO: transitionMaskFramebuffer has no documented signature
void setIntroStoryPlaying(u8 arg0);
u8 isIntroStoryPlaying(void);
// TODO: transitionSetAudioVolume has no documented signature
// TODO: transitionRender has no documented signature

// global_asm/math/matrix.c
s32 func_global_asm_8070C200(f32 x);
void mtxScaleTranslateF(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
void mtxScaleTranslateL(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
// TODO: mtxMulAffineAliasSafeF has no documented signature
void mtxMulAffineF(f32 (*arg0)[4], f32 (*arg1)[4], f32 (*arg2)[4]);
// TODO: mtxTransformPointF has no documented signature
void mtxRotateXRatioF(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3);
void mtxRotateYRatioF(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3);
void mtxRotateZRatioF(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3);
void mtxRotateXRatioL(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3);
void mtxRotateYRatioL(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3);
void mtxRotateZRatioL(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3);
void mtxRotateXDegF(float (*mf)[4], f32 arg1);
void mtxRotateYDegF(float (*mf)[4], f32 arg1);
void mtxRotateZDegF(float (*mf)[4], f32 arg1);
void mtxRotateXDegL(Mtx *arg0, f32 arg1);
void mtxRotateYDegL(Mtx *arg0, f32 arg1);
void mtxRotateZDegL(Mtx *arg0, f32 arg1);
void mtxIdentityF(float (*mf)[4]);
void mtxIdentityL(Mtx *arg0);
void mtxTranslateF(float (*mf)[4], f32 arg1, f32 arg2, f32 arg3);
void mtxTranslateL(Mtx *arg0, f32 arg1, f32 arg2, f32 arg3);
void mtxLookDirF(f32 (*arg0)[4], f32 (*arg1)[4], f32 arg2, f32 arg3, f32 arg4);
void mtxLookDirL(Mtx *arg0, Mtx *arg1, f32 arg2, f32 arg3, f32 arg4);
void mtxLookDirPosF(f32 (*mf)[4], f32 (*mf2)[4], f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
void mtxLookDirPosL(Mtx *arg0, Mtx *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);

// global_asm/code_112080.c
// TODO: streamReadBytes has no documented signature but has been matched
// TODO: resParseRecord has no documented signature but has been matched
// TODO: resParseVariant has no documented signature but has been matched
// TODO: resParseItem has no documented signature but has been matched
// TODO: resParseItemList has no documented signature but has been matched
// TODO: resParseList has no documented signature but has been matched
// TODO: resQueueGetOrCreate has no documented signature but has been matched
// TODO: resQueueAddEntry has no documented signature
void loadText(Actor *arg0, u16 fileIndex, u8 textIndex);
// TODO: resNodeFindById has no documented signature but has been matched
void resNodeDecRef(u16 arg0);
void resNodeFree(Struct806A57C0_2 *arg0);
void resNodeListFree(AAD_global_asm_806A4DDC *arg0);
void resQueueRemove(Actor *arg0);
// TODO: resFreeRecordData has no documented signature but has been matched
// TODO: resFreeRecord has no documented signature
// TODO: resFreeRecordList has no documented signature but has been matched
// TODO: resFreeRecordListArray has no documented signature but has been matched
// TODO: resNodeDestroy has no documented signature but has been matched
// TODO: resListTick has no documented signature
s32 resNodeGetOrLoad(u16 arg0, s32 arg1);
// TODO: textLayoutAppendRows has no documented signature
// TODO: textLayoutAppendCommandList has no documented signature but has been matched
void resGridBuildGroups(AAD_global_asm_8070E548 *arg0, Struct8070E548_unk4 *arg1, Struct8070DDDC *arg2);
void resApplyKind(Actor *arg0, u16 arg1, u8 arg2);
u8 *getTextString(s32 fileIndex, s32 stringIndex, s32 arg2);
void resQueueProcessNext(Actor *arg0, Actor *arg1);
void resListReset(void);
void resQueueSetValue(u8 arg0);

// global_asm/code_1135F0.c
// TODO: dlAppendTextureLoad has no documented signature
void dlSetTextureScaleAndFlip(s16 arg0, s16 arg1, u8 arg2, u8 arg3);
void dlAppendTextureRectangle(Gfx **arg0, s16 arg1, s16 arg2);

// global_asm/code_114270.c
void effectSpritePoolReset(void);
void effectSpritePoolSpawn(u8 arg0, s16 arg1, f32 arg2, s16 arg3, s16 arg4, u8 arg5);
// TODO: effectSpriteParticleTrackCamera has no documented signature but has been matched
// TODO: effectSpriteParticleWrapX has no documented signature but has been matched
// TODO: effectSpriteParticleUpdateRain has no documented signature
// TODO: effectSpriteParticleUpdateBanana has no documented signature but has been matched
// TODO: effectSpriteParticleUpdateSnow has no documented signature but has been matched
// TODO: effectSpriteParticleUpdateFluff has no documented signature
// TODO: effectSpriteParticleUpdateFlutter has no documented signature
// TODO: effectSpritePoolLoadTexture has no documented signature
Gfx *effectSpriteRenderPool(Gfx *dl, Actor *arg1);
void weatherSpawnRain(f32 arg0, s16 arg1, f32 arg2, s16 arg3, f32 arg4);
void weatherSpawnSnow(f32, s16, s16);
// TODO: weatherSpawnDriftParticles has no documented signature
void weatherSpawnBananas(f32 arg0, s16 arg1, f32 arg2, s16 arg3, f32 arg4);
s32 effectSpritePoolFadeOut(void);
void menuTransitionWithState(Maps newMap, s32 newExit, u8 newGameMode);
void menuTransitionRequest(Maps newMap, s32 cutsceneIndex, u8 newGameMode);
void menuTransitionToMap(Maps newMap, s32 cutsceneIndex);
s32 menuCalculateBonusDuration(void);
void menuTimerInit(void);
void menuClearTimerFlag(void);
u8 menuGetTimerFlag(void);
void menuTransitionRequestTypeB(Maps newMap, s32 arg1);
int gameIsInDKTheatreMode(void);
void menuSetTransitionTypeBFlag(void);
void menuSetupPlayerInventory(Maps newMap, s32 newExit, s32 characterIndex, s8 moves, s8 simianSlam, s8 instrument, s8 melons);
void menuTransitionWithStateD(Maps newMap);
s32 menuIsTransitionActive(void);
void menuResetAndTransitionToCredits(void);
void menuTransitionToCreditsOrMap28(s32 isDKTheatre);
void playerRefillHealth(Actor *arg0, s32 exit);
void controllerFilterInput(OSContPad *arg0);
void menuSeedRandom(void);

// global_asm/code_117880.c
void menuSetupDemoPlayback(void);
void menuCheckMapTransitionOnLoad(void);
void menuReturnToTitle(void);
void menuCheckCutsceneTransition(Maps *arg0, s32 *arg1);
void menuUpdateTitleOrTransition(void);
void menuHandleTitleScreenTransition(void);
void menuHandleCutsceneScreenTransition(void);
void menuHandleIntroScreenTransition(void);
void menuStartDemo(void);
void menuHandleBonusStageTransition(void);
void menuHandleDemoModeTransition(void);
Gfx *menuOverlayGfxInit(Gfx *dl);
Gfx *menuDrawDemoHeaderText(Gfx *dl);
Gfx *menuDrawDemoCaption(Gfx *dl, u8 arg1);
Gfx *menuDrawBlinkingPromptText(Gfx *dl);
s32 mathIdentityS32(s32 arg0);
Gfx *menuDrawDemoSprite(Gfx *dl, u8 arg1, f32 arg2);
Gfx *menuDrawPromptOverlay(Gfx *dl);
Gfx *menuDrawDemoOverlay(Gfx *dl);
Gfx *menuGameOverGfxInit(Gfx *dl);
Gfx *menuDrawGameOverText(Gfx *dl);
void menuTimerUpdateCountdown(void);
Gfx *hudDrawCountdownTimer(Gfx *dl);
s32 mathIdentityS32B(s32 arg0);
// TODO: menuTransitionToMapIfUnlocked has no documented signature
// TODO: screenStateTickAndDraw has no documented signature
int gameIsInDKTVMode(void);
int gameIsInAdventureMode(void);
int menuIsTransitionType8(void);
int gameIsInQuitGameMode(void);
int gameIsInSnidesBonusGameMode(void);
int gameIsInMysteryMenuMinigameMode(void);
int gameIsInMainMenuMode(void);
int menuIsTransitionTypeAOrE(void);
void menuStartGameFromSave(s8 arg0);
void mpStartMatch(void);
void menuSetDemoActive(void);
int mpIsMatchType(s32 arg0);
void menuReturnToTitleWithMode3(void);
void menuNoop714660(void);

// global_asm/code_119370.c
void effectResetLists(void);
s32 effectGridFindByTargetId(s32 arg0);
void effectGridGetByteDimensions(u8 *arg0, u8 *arg1, u8 *arg2);
void effectGridGetCellDimensions(s16 *arg0, s16 *arg1, s16 *arg2);
void effectGridGetScaledDimensions(u8 *arg0, s16 *arg1, s16 *arg2);
// TODO: effectGridRegister has no documented signature
void effectSetStartFrame(s32 arg0);
void effectSetSpeed(s32 arg0);
void effectSetScreenSpace(void);
void effectSetStartDelay(s16 arg0);
void effectSetScreenRotation(u16 arg0);
void effectSetCallback(void *arg0);
void effectSetFrameDelay(u8 arg0);
void effectSetMaxDistance(s16 arg0);
void effectSetDepth(u8 arg0);
void changeActorColor(u8 red, u8 green, u8 blue, u8 alpha);
void effectSetDuration(s32 arg0);
void effectSetScale(f32 arg0, f32 arg1);
void effectSetFlags(u16 arg0);
void effectFlagsOr(u8 arg0);
void effectSetChunkFilter(s16 arg0);
void effectSetBounds(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void effectResetState(void);
Struct80717D84 *effectCreateAtModelNode(void *arg0, f32 arg1, s32 arg2, s32 arg3, u8 arg4);
Struct80717D84 *effectCreateAtActorBone(void *sprite, f32 scale, Actor *actor, s32 boneIndex, u8 arg4);
Struct80717D84 *drawSpriteAtPosition(void *sprite, f32 scale, f32 x, f32 y, f32 z);
Struct80717D84 *effectCreate(void *sprite, f32 scale, f32 x, f32 y, f32 z, Actor *actor, s32 arg6, s32 boneIndex, u8 arg8);
// TODO: effectBuildGridVertices has no documented signature
// TODO: effectUpdateAll has no documented signature
void effectFreeByOwner(Actor *arg0);
void effectFreeAll(void);
void effectFreeAndUnlink(Struct80717D84 *arg0);
// TODO: effectLoadFrameAssets has no documented signature
// TODO: effectComputeTransformMatrix has no documented signature
f32 distance3D(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
// TODO: effectGridBuildDisplayList has no documented signature
void effectZRotationMatrixUpdate(Struct80717D84 *arg0, s32 arg1);
void effectZSpinMatrixUpdate(Struct80717D84 *arg0, s32 arg1);

// global_asm/code_11BE00.c
// TODO: effectOrbitXZUpdate has no documented signature
void effectPuffRiseUpdate(Struct80717D84 *arg0, s32 arg1);
// TODO: effectConfettiPhysicsUpdate has no documented signature
void effectTimerCountdownAlphaUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectRandomDriftVelocityUpdate(Struct80717D84 *arg0, s32 arg1);
void effectOrbitRiseUpdate(Struct80717D84 *arg0, s32 arg1);
void effectPlayerDistanceFadeUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectFadeInSinkUpdate(Struct80717D84 *arg0, s32 arg1);
void effectSinkBySpeedUpdate(Struct80717D84 *arg0, s32 arg1);
void effectLinearFadeAlphaUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectDriftXZUpdate(Struct80717D84 *arg0, s32 arg1);
void effectShrinkOffsetUpdate(Struct80717D84 *arg0, s32 arg1);
void effectShrinkAndVelocityUpdate(Struct80717D84 *arg0, s32 arg1);
void effectSinkZSpinUpdate(Struct80717D84 *arg0, s32 arg1);
void effectSpawnImpactPuff(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void effectFallUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectFadeOutMatrixUpdate(Struct80717D84 *arg0, s32 arg1);
void effectRandomYRotDecalUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectGroundDecalSpinUpdate(Struct80717D84 *arg0, s32 arg1);
// TODO: effectInterpolationUpdate has no documented signature
void effectProjectileDriftUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectWobbleRiseUpdate(Struct80717D84 *arg0, s8 *arg1);
// TODO: effectTumbleBounceUpdate has no documented signature
// TODO: effectSpiralDriftMatrixUpdate has no documented signature
// TODO: effectWobbleScaleUpdate has no documented signature
void effectDecelerateDriftUpdate(Struct80717D84 *arg0, s8 *arg1);
void timedEffectCountdownTick(Struct80717D84 *arg0, s8 *arg1);
void effectSpiralRiseUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectSpriteMotionUpdate(Struct80717D84 *arg0, s32 arg1);
void effectSpriteMatrixUpdate(Struct80717D84 *arg0, s32 arg1);
// TODO: effectParticleArcUpdate has no documented signature
void effectTimedLightIntensityFade(Struct80717D84 *arg0, s32 arg1);
// TODO: timedLightOrbitUpdate has no documented signature
void effectLightPulseOscillate(Struct80717D84 *arg0, s32 arg1);
void effectLightFlickerDecay(Struct80717D84 *arg0, s32 arg1);
void effectRadialSprayUpdate(Struct80717D84 *, s8 *); // TODO: Datatype
void effectFollowParentUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectDownwardDriftUpdate(Struct80717D84 *arg0, s32 arg1);
void effectUpwardDriftUpdate(Struct80717D84 *arg0, s32 arg1);
void effectSineHorizontalDriftUpdate(Struct80717D84 *arg0, s32 arg1);
void effectSineDriftUpdate(Struct80717D84 *arg0, s32 arg1);
// TODO: effectGroundBounceUpdate has no documented signature
void effectFadeRatioStepUpdate(Struct80717D84 *arg0, s32 arg1);
void effectPuffExpandFadeUpdate(Struct80717D84 *arg0, s32 arg1);
void effectSparkSpawnUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectSpinBillboardingUpdate(Struct80717D84 *arg0, s32 arg1);
void effectRandomPitchDriftUpdate(Struct80717D84 *arg0, s32 arg1);
void effectWaveMotionUpdate(Struct80717D84 *arg0, s32 arg1);
void timedLightPulse(Struct80717D84 *arg0, s8 *arg1);
void effectFallingSparkUpdate(Struct80717D84 *arg0, u8 *arg1);
// TODO: effectLightPulseTealUpdate has no documented signature
void effectRandomDirectionDriftUpdate(Struct80717D84 *arg0, s32 arg1);
void effectShrinkFadeMatrixUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectGrowExpandMatrixUpdate(Struct80717D84 *arg0, s32 arg1);
// TODO: effectWispWanderUpdate has no documented signature
// TODO: effectWispHomeUpdate has no documented signature
void effectConvergeOnNodeUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectLifetimeCountdownUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectOrbitSourceUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectShockwaveRingUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectBallisticUpdate(Struct80717D84 *arg0, s8 *arg1);
// TODO: effectFallStateInit has no documented signature
void effectFloorFallUpdate(Struct80717D84 *arg0, u8 *arg1);
void effectActorOrbitFollowUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectBeamRotateUpdate(Struct80717D84 *arg0, s32 arg1);
void effectArcMotionInit(Struct80717D84 *arg0, u8 arg1, u16 arg2, f32 arg3, f32 arg4, s32 arg5);
void effectArcAroundActorUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectLightGrowShrinkUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectDecelDriftFadeUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectBurstParticleUpdate(Struct80717D84 *arg0, s32 arg1);
void effectProximityFadeUpdate(Struct80717D84 *arg0, s32 arg1);
void effectEaseToTargetNodeUpdate(Struct80717D84 *arg0, s32 arg1);
void effectScaleYFromSpeedUpdate(Struct80717D84 *arg0, s32 arg1);
void effectScaleSpinUpdate(Struct80717D84 *arg0, s32 arg1);
void effectGrowFadeUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectFollowPlayerUpdate(Struct80717D84 *arg0, s32 arg1);
void effectScatterFallUpdate(Struct80717D84 *arg0, s32 arg1);
// TODO: effectCircleRiseFadeUpdate has no documented signature
void effectRiseWithGravityUpdate(Struct80717D84 *arg0, s32 arg1);
void effectScaleWithOwnerUpdate(Struct80717D84 *arg0, s32 arg1);
void effectSwayRiseUpdate(Struct80717D84 *arg0, s8 *arg1);
void effectSinePulseSpinUpdate(Struct80717D84 *arg0, s32 arg1);
void effectPulseSpinUpdate(Struct80717D84 *arg0, s32 arg1);
void effectLerpPathUpdate(Struct80717D84 *arg0, u8 *arg1);

// global_asm/code_126260.c
void commandSetParameters(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5);
void commandSetColor(s8 arg0, s8 arg1, s8 arg2);
void commandSetFlags(s8 arg0, s8 arg1);
void commandStateInit(void);
void lightEasePlayerTarget(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void addActorRecolor(Actor *actor, s16 x, s16 y, s16 z, u8 alpha, u8 red, u8 green, u8 blue, u8);
// TODO: commandApplyToLight has no documented signature
void commandQueueReset(void);
// TODO: actorBuildLightDisplayList has no documented signature

// global_asm/code_127B00.c
void pathFreeAsset(Maps map);
// TODO: pathTableLoad has no documented signature but has been matched
s32 pathExists(u8 arg0);
s32 pathPlaybackStart(Actor *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6);
void pathPlaybackSetSpeed(s32 arg0, u8 arg1);
void pathPlaybackSetLooping(s32 arg0, u8 arg1);
void pathPlaybackSetLoopMode(s32 arg0, u8 arg1);
void pathPlaybackSetLoopLimit(s32 arg0, s32 arg1);
void pathPlaybackSetActive(s32 arg0, u8 arg1);
void pathPlaybackSetDirection(s32 arg0, u8 arg1);
void pathPlaybackStopForActor(Actor *arg0);
void pathPlaybackFree(s32 arg0);
void pathPlaybackAdvance(s32 arg0, Actor *arg1);
void pathPlaybackGetPosition(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3);
u8 pathPlaybackIsActive(s32 arg0);
// TODO: pathSplineSample has no documented signature
// TODO: pathFindClosestPoint has no documented signature
void pathRefineClosestPoint(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 *arg4, f32 *arg5);
// TODO: pathSplineDistance has no documented signature
s16 pathEntryCount(s32 arg0);

// global_asm/done/code_1292F0.c
void pathFollowUpdateHeading(Actor *arg0, u8 arg1);
void pathFollowFree(Actor *arg0);

// global_asm/code_1295B0.c
void actorSetUniformScale(Actor *arg0, f32 arg1);
void spawnNodesSendVolumeTrigger(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
s32 volumeTriggerApplyActorState(void);
void zoneEntrySetDisabled(u8 arg0, u8 arg1, u8 arg2);
void zoneEntryGetPosition(u8 arg0, u8 arg1, f32 *x, f32 *y, f32 *z);
void actorKnockbackFromAttacker(s16 arg0);
void spawnNodesInitForMap(void* arg0);
void actorAllocBoneRotations(s16 arg0, s16 arg1);
void actorAllocBoneOffsets(s16 arg0, s16 arg1);
void actorAllocBoneScales(s16 arg0, s16 arg1);
void actorTrackBoneTowardTarget(u8 arg0);
// TODO: lineSegmentIntersect2D has no documented signature
u8 rectContainsPoint2D(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5);
// TODO: polygonContainsPoint2D has no documented signature but has been matched
u8 segmentIntersectsCircle2D(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6);
// TODO: zoneFindBestReachablePoint has no documented signature
s32 zoneCanReachPoint(Actor *actor, s16 x, s16 y, s16 z, FenceStruct *arg4);
// TODO: zoneCheckActorInside has no documented signature
void actorSetPositionFromPoint(Actor *arg0, CharacterSpawner *arg1);
// TODO: spawnNodeInitActorFromEntry has no documented signature
u8 spawnNodeHasActor(u8 arg0);
u8 spawnNodeIsInCooldown(u8 arg0);
u8 spawnNodeHasState(u8 arg0, u8 arg1);
void spawnNodesSetActorStateByFlag(u16 arg0, u8 arg1);
void spawnNodesSetRespawnHold(u8 arg0);
void spawnNodeActivateAndSetState(s16 arg0, u8 arg1, u16 arg2);
Actor *getSpawnerTiedActor(s16 spawn_trigger, u16 arg1);
u8 spawnNodeIdForActor(Actor *arg0);
Actor *spawnNodeSpawnById(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6);
void spawnNodeSpawnAtTablePoint(s16 arg0, u8 arg1);
void spawnNodeSpawnFacingPoint(s16 arg0, s16 x1, s16 y1, s16 z1, s16 x2, s16 y2, s16 z2, s16 arg7, s16 arg8);
void spawnNodesProcessVolumeTriggers(void);
void spawnNodeSelectEntry(EnemySpawner *arg0);
void spawnNodesUpdate(void);
u8 spawnNodeInRangeAndVisible(EnemySpawner *arg0, s32 arg1);
u8 spawnNodeActorInRangeAndVisible(EnemySpawner *arg0, s32 arg1);
u8 spawnNodeActorOutOfRangeOrHidden(EnemySpawner *arg0, s32 arg1);
// TODO: spawnNodeActorOutOfRangeScaled has no documented signature
// TODO: spawnNodeAssignZone has no documented signature but has been matched
// TODO: spawnNodeListInitFromMap has no documented signature
u8 currentActorAnimTryIdleVariant(u8 arg0, u32 *arg1);
void currentActorAnimFinish(u8 arg0);
void currentActorAnimSetFrame(u8 arg0, u8 arg1);
// TODO: zoneEntrySpawnEffect has no documented signature
void spawnNodeSignalActor(u8 arg0);

// global_asm/code_12E800.c
void initializeCharacterSpawnerActor(void);
void actorApplyGravity(void);
// TODO: actorTurnTowardTarget has no documented signature
// TODO: behaviourUpdateShadowAlpha has no documented signature
void behaviourCheckGroundImpactEffects(void);
void actorUpdateStationaryTimer(void);
// TODO: actorSetPitchVelocity has no documented signature
void actorPitchEaseTowardPoint(s16 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4, u8 arg5, f32 arg6, f32 arg7, u16 arg8);
// TODO: behaviourPickRandomTargetY has no documented signature
u8 actorMoveWithinZone(u8 arg0, f32 x, f32 z, u16 arg3, f32 arg4);
void actorSetTargetSpeed(Actor *arg0, s32 arg1);
void actorUpdateAnimSpeedFromSpeed(u16 arg0);
void actorApproachTargetSpeed(u16 arg0);
void actorSetBehaviourState(u8 arg0, s16 arg1, s32 arg2);
void actorAddPulsingLight(void);
void behaviourSetAnimIds(s16 arg0, s16 arg1, s16 arg2);
void behaviourUpdateContactAndState(s32 arg0);
u8 behaviourCheckTargetCollisionMode(u8 arg0, s8 *arg1);
void behaviourSetChaseState(u8 arg0, u8 arg1, s32 arg2);
// TODO: enemyAggroStateUpdate has no documented signature
void patrolGetNextWaypointPos(s16 *arg0, s16 *arg1, s16 *arg2);
#ifdef TARGET_PC
s16 patrolGetTargetAngle(void);
#else
void patrolGetTargetAngle(void);
#endif
u8 patrolPathStep(u8 arg0, s32 arg1);
void behaviourCalculateDamageForce(Actor *arg0, s32 arg1);
void behaviourSetFloorAndState40(void);
void behaviourSpawnPuffParticle(void);
void sfxPlayAtFBD6CPosition(void);
void behaviourSpawnDropParticle(void);
void behaviourAddSlotQueueValueB(s32 arg0);
void behaviourFadeOutWithinZone(u8 arg0);
// TODO: actorIsTargetWithinAngleDeg has no documented signature
s32 behaviourIsTargetWithinAngle(u16 arg0);
void actorSetDefaultState(s32 arg0);
void behaviourSpawnExplosionAndSound(s32 arg0, u8 arg1, Actor *arg2);
void actorRollEaseZero(void);
// TODO: behaviourIsTargetWithinRadiusAndAngle has no documented signature
#ifdef TARGET_PC
u8 behaviourIsTargetWithinRadiusAndAngle(s32 arg0, s16 arg1); // callers used an implicit int, reading junk above the u8
#endif
void actorTurnTowardActorYaw(u8 arg0, Actor *arg1);
u8 actorIsTargetWithinDistance(u16 arg0);
void actorGetNodePosOrPosition(Actor *arg0, f32 *arg1, f32 *arg2, f32 *arg3);
void actorAlignToMotion(f32 arg0);
u8 behaviourCheckRandomAnimTrigger(void);

// global_asm/done/triggers.c
u8 playerIsAirborne(void);
// TODO: volumeTriggerTableLoad has no documented signature but has been matched
void volumeTriggerTableInit(Maps map);
s32 actorFindActiveByType(s16 arg0, Actor **arg1);
void volumeTriggerUpdateAll(void);
// TODO: volumeTriggerUpdate has no documented signature but has been matched
void volumeTriggerSetEnabled(s32 arg0, u8 arg1);
void volumeTriggerSetPosition(s32 arg0, s16 arg1, s16 arg2, s16 arg3);

// global_asm/code_133A90.c
void proxPathListClear(void);
void proxPathSetEnabled(Actor *arg0, u8 arg1, u8 arg2);
void proxPathSetEndBehavior(Actor *arg0, u8 arg1, u8 arg2);
void proxPathAdd(Actor *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 argA, u8 argB, f32 argC, f32 argD, u8 argE);
void proxPathSetSegment(Actor *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, f32 arg5, f32 arg6, f32 arg7, u8 arg8, s16 arg9, s16 argA, s16 argB, s16 argC);
void proxPathRemoveOwner(Actor *arg0);
void proxPathUpdateAllPlayers(void);
// TODO: proxPathAttachNearestToPlayer has no documented signature
u8 proxPathGetActorPosition(Actor *arg0, u8 arg1, f32 *arg2, f32 *arg3, f32 *arg4);
// TODO: proxPathFindNearestSegment has no documented signature
s32 proxPathSegmentAngleCheck(Struct807FDCC0 *arg0, s32 arg1, s16 arg2);
f32 proxPathAttachToSegment(Actor *arg0, PlayerAdditionalActorData *arg1, Struct807FDCC0 *arg2, u8 arg3);
// TODO: proxPathGetDistanceAt has no documented signature
void proxPathFindDistanceSegment(Struct807FDCC0 *arg0, f32 arg1, s8 *arg2, f32 *arg3);
// TODO: proxPathAdvance has no documented signature
// TODO: proxPathFollowerStep has no documented signature
// TODO: proxPathActorFollowSpline has no documented signature
void proxPathInterpolatePosition(u8 arg0, f32 arg1, Struct807FDCC0 *arg2, f32 *arg3, f32 *arg4, f32 *arg5);
void proxPathGetSegmentMatrices(Actor *arg0, u8 arg1, u8 arg2, u8 arg3, void **arg4, void **arg5);
// TODO: mtxLerpL has no documented signature

// global_asm/code_135D30.c
void flagsClearAllBank2(void); // clearTemporaryFlags()
void clearPermanentFlags(void);
void clearGlobalFlags(void);
u8 isFlagSet(s16 flagIndex, u8 flagType);
void flagUpdateRangeCompletion(s16 arg0);
void setFlag(s16 flagIndex, u8 newValue, u8 flagType);
void flagTempsPruneUnloadedMaps(void);
void flagTempRegister(s16 arg0, s16 arg1, s16 arg2, u8 arg3);
void flagSetForMapObject(s16 arg0, s16 arg1);
u8 flagGetForMapObject(s16 arg0, s16 arg1);
u8 flagValueForMapObject(s16 arg0, s16 arg1);
s16 spawnFlagLookup(s16 map, s16 spawnerID, s32 *arg2);
s32 spawnFlagConditionMet(s16 arg0, s16 arg1);
s32 flagTryTriggerOnce(s16 arg0, s16 arg1);
s16 flagLookupIdByIndex(s16 arg0);
u8 flagLookupValueById(s16 arg0);
s32 flagGridIndex(s32 arg0, s32 arg1, s32 arg2);
s32 flagGridSumRows(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 countSetFlags(s32 startIndex, s32 length, u8 flagType);

// global_asm/code_136820.c
void faultFontInit(s32 arg0, s32 arg1, s32 arg2);
void faultFontSetColorMode(s32 arg0);
void faultDrawGlyph(u8 arg0);
void faultPrintf(char*, ...);
// TODO: faultDrawRegs has no documented signature
// TODO: unwindDecodeLoadRa has no documented signature
// TODO: unwindDecodeAddiuSp has no documented signature
s32 unwindDecodeJrRa(s32 instruction, s32 *shift, s32 *addr, s32 **addr_0);
void faultUnwindStack(OSThread *arg0);
// TODO: faultThreadMain has no documented signature
void raiseException(u8 arg0, s32 arg1, s32 arg2, s32 arg3);
void faultThreadInit(void);

// global_asm/audio/heap.c
// TODO: alHeapInit has no documented signature but has been matched
// TODO: alHeapDBAlloc has no documented signature but has been matched

// global_asm/audio/bnkf.c
// TODO: alSeqFileNew has no documented signature but has been matched
// TODO: alBnkfNew has no documented signature but has been matched
// TODO: _bnkfPatchBank has no documented signature but has been matched
// TODO: _bnkfPatchInst has no documented signature but has been matched
// TODO: _bnkfPatchSound has no documented signature but has been matched
// TODO: _bnkfPatchWaveTable has no documented signature but has been matched

// global_asm/audio/code_137630.c
// TODO: oscVibratoDepthPow has no documented signature
// TODO: oscInit has no documented signature but has been matched
// TODO: oscUpdate has no documented signature but has been matched
// TODO: oscStop has no documented signature but has been matched
f32 oscSinAngle(f32 arg0);
// TODO: oscSetupConfig has no documented signature but has been matched

// global_asm/audio/csplayer.c
// TODO: n_alCSPlayerNew has no documented signature but has been matched
// TODO: __n_CSPVoiceHandler has no documented signature
// TODO: __n_CSPHandleNextSeqEvent has no documented signature but has been matched
// TODO: __n_CSPUpdateChanVol has no documented signature
// TODO: __n_CSPUpdateChanFxPan has no documented signature
// TODO: __n_CSPHandleMIDIMsg has no documented signature
// TODO: __n_CSPHandleMetaMsg has no documented signature but has been matched
// TODO: __n_CSPRepostEvent has no documented signature but has been matched
// TODO: __n_setUsptFromTempo has no documented signature but has been matched
// TODO: __n_CSPPostNextSeqEvent has no documented signature but has been matched
// TODO: n_alCSPSetMaxVoices has no documented signature but has been matched

// global_asm/audio/cspsetbank.c
void func_global_asm_80735A50(ALSeqPlayer *arg0, ALBank *arg1);

// global_asm/audio/code_13A7A0.c
// TODO: func_global_asm_80735AA0 has no documented signature
// TODO: __n_sndpVoiceHandler has no documented signature but has been matched
// TODO: __n_handleEvent has no documented signature
// TODO: __n_sndpDestroyState has no documented signature but has been matched
// TODO: __n_sndpPostPitch has no documented signature but has been matched
// TODO: __n_removeEvents has no documented signature but has been matched
// TODO: n_alSndpCountStates has no documented signature but has been matched
// TODO: __n_allocState has no documented signature
// TODO: __n_freeState has no documented signature but has been matched
// TODO: func_global_asm_807375E0 has no documented signature but has been matched
// TODO: func_global_asm_80737608 has no documented signature but has been matched
struct sndstate *func_global_asm_80737638(ALBank *arg0, s16 soundnum, u16 vol, ALPan pan, f32 pitch, u8 fxmix, struct sndstate **handleptr);
// TODO: func_global_asm_80737924 has no documented signature but has been matched
void __n_sndpStopByFlags(u8 arg0);
void n_alSndpStopAll(void);
void n_alSndpStopChained(void);
void n_alSndpStopSustained(void);
void n_alSndpPostEvent(s32 arg0, s16 arg1, s32 arg2);
u16 n_alSndpGetGroupVol(u8 arg0);
void n_alSndpSetGroupVol(u8 arg0, u16 arg1);

// global_asm/audio/code_13C920.c
void configureCSPOutputMode(s32 arg0);
void updateCSPOutputChannelMode(s32 arg0, s32 arg1);

// global_asm/audio/seqpgetstate.c
s32 func_global_asm_80737E30(ALSeqPlayer *seqp);

// global_asm/audio/cspplay.c
void func_global_asm_80737E50(ALCSPlayer *seqp);

// global_asm/audio/code_13CB90.c
// TODO: alCSPSetEventQueue has no documented signature but has been matched
// TODO: setCSPInstrumentFlags has no documented signature but has been matched
// TODO: setCSPChannelStateValue has no documented signature but has been matched
// TODO: resetCSPChannelStates has no documented signature but has been matched
// TODO: alCSPChannelResetControl has no documented signature
// TODO: enableCSPChannel has no documented signature
// TODO: alCSPChannelSetControl has no documented signature
// TODO: setCSPChannelPortamento has no documented signature
// TODO: setCSPChannelStopControl has no documented signature

// global_asm/audio/code_13CE70.c
void alCSPSetChlFX1Mix(ALSeqPlayer *seqp, u8 arg1, u8 arg2);
void alCSPSetChlPanVolume(ALSeqPlayer *seqp, f32 arg1, f32 arg2);
void alCSPSetChlFX2Mix(ALSeqPlayer *seqp, u8 arg1, u8 arg2);

// global_asm/audio/code_13CFA0.c
void func_global_asm_807382A0(ALSeqPlayer *seqp, s32 arg1, u8 arg2, u8 arg3, u8 arg4);

// global_asm/audio/code_13D020.c
// TODO: func_global_asm_80738320 has no documented signature but has been matched

// global_asm/audio/code_13D0B0.c
s32 func_global_asm_807383B0(ALSeqPlayer *arg0);

// global_asm/audio/code_13D100.c
void alCSPSetFXParam(ALSeqPlayer *arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4);

// global_asm/audio/cseq.c
void alCSeqSetLoc(ALCSeq *seq, ALCSeqMarker *m);
void alCSeqGetLoc(ALCSeq *seq, ALCSeqMarker *marker);
void n_alCSeqNewMarker(ALCSeq *seq, ALCSeqMarker *m, u32 ticks);
// TODO: __n_alCSeqNextDelta has no documented signature
u8 __getTrackByte(ALCSeq *seq, s32 track);
s32 __readVarLen(ALCSeq *seq, s32 track);

// global_asm/audio/n_sl.c
void n_alInit(N_ALGlobals *g, ALSynConfig *c);
void n_alClose(N_ALGlobals *glob);

// global_asm/audio/link.c
void alLink(ALLink *ln, ALLink *to);
void alUnlink(ALLink *ln);

// global_asm/audio/synthesizer.c
void n_alSynNew(ALSynConfig *c);
Acmd *n_alAudioFrame(Acmd *cmdList, s32 *cmdLen, s16 *outBuf, s32 outLen);
ALParam *__n_allocParam(void);
void __n_freeParam(ALParam *param);
void _n_collectPVoices();
// void _n_freePVoice(N_PVoice *pvoice);
s32 _n_timeToSamplesNoRound(s32 micros);
s32 _n_timeToSamples(s32 micros);

// global_asm/audio/seqpstop.c
void alSeqpStop(ALSeqPlayer *seqp);

// global_asm/audio/seqpsetseq.c
void alSeqpSetSeq(ALSeqPlayer *seqp, ALSeq *seq);

// global_asm/audio/seqpsetvol.c
void alSepqSetVol(ALSeqPlayer *seqp, s16 vol);

// global_asm/audio/code_13ECE0.c
// TODO: func_global_asm_80739FE0 has no documented signature
// TODO: __n_unmapVoice has no documented signature
// TODO: __n_seqpReleaseVoice has no documented signature
// TODO: __n_voiceNeedsNoteKill has no documented signature
// TODO: __n_mapVoice has no documented signature
// TODO: __n_lookupVoice has no documented signature
// TODO: __n_lookupSoundQuick has no documented signature
// TODO: __n_vsVol has no documented signature but has been matched
// TODO: n_alCSPClampVoiceFXMix has no documented signature
// TODO: __n_vsDelta has no documented signature but has been matched
// TODO: __n_vsPan has no documented signature but has been matched
// TODO: __n_initFromBank has no documented signature but has been matched
// TODO: __n_initChanState has no documented signature but has been matched
// TODO: __n_resetPerfChanState has no documented signature but has been matched
// TODO: __n_setInstChanState has no documented signature but has been matched
// TODO: __n_seqpStopOsc has no documented signature

// global_asm/audio/event.c
void alEvtqNew(ALEventQueue *evtq, ALEventListItem *items, s32 itemCount);
ALMicroTime alEvtqNextEvent(ALEventQueue *evtq, ALEvent *evt);
void alEvtqPostEvent(ALEventQueue *evtq, ALEvent *evt, ALMicroTime delta);
void alEvtqFlushType(ALEventQueue *evtq, s16 type);

// global_asm/audio/synaddplayer.c
void func_global_asm_8073B560(ALPlayer *arg0);

// global_asm/audio/code_1402D0.c
void func_global_asm_8073B5D0(ALPlayer *arg0);
void n_alSynAddCSPPlayer(ALPlayer *arg0);

// global_asm/audio/n_synstopvoice.c
// TODO: n_alSynStopVoice has no documented signature but has been matched

// global_asm/audio/synfreevoice.c
// TODO: func_global_asm_8073B750 has no documented signature but has been matched

// global_asm/audio/synsetvol.c
// TODO: func_global_asm_8073B830 has no documented signature but has been matched

// global_asm/audio/n_synsetpitch.c
// TODO: func_global_asm_8073B900 has no documented signature but has been matched
// TODO: n_alSynSetLowpassCutoff has no documented signature but has been matched
// TODO: n_alSynSetLowpassGain has no documented signature but has been matched
void computeBiquadCoefficients(f32 arg0, f32 arg1, f32 arg2, f32 *arg3, f32 *arg4);
void _init_lpfilter(Struct8073BC74 *arg0);
// TODO: n_alSemitonesToPitchRatio has no documented signature
void rebuildLowPassCoefficients(Struct8073BC74 *arg0, f32 arg1);
// TODO: n_alFxNew has no documented signature but has been matched
// TODO: alN_PVoiceNew has no documented signature but has been matched

// global_asm/audio/code_141520.c
// TODO: func_global_asm_8073C820 has no documented signature but has been matched
// TODO: n_alSynGetFXDelay has no documented signature but has been matched
// TODO: n_alSynGetFXFeedback has no documented signature but has been matched
void func_global_asm_8073C9C0(s32 arg0, s16 arg1, s32 arg2);
// TODO: n_alSynSetFXFilterParam has no documented signature but has been matched

// global_asm/audio/synallocvoice.c
// TODO: func_global_asm_8073CAC0 has no documented signature
// TODO: __n_allocPVoice has no documented signature but has been matched

// global_asm/audio/synstartvoiceparam.c
// TODO: func_global_asm_8073CDD0 has no documented signature but has been matched

// global_asm/audio/code_141C00.c
// TODO: func_global_asm_8073CF00 has no documented signature but has been matched
// TODO: n_alSynAllocVoicePriorityB has no documented signature but has been matched
// TODO: __n_alCSeqGetNextDelta has no documented signature but has been matched

// global_asm/audio/n_syndelete.c
void n_alSynDelete(void);

// global_asm/audio/code_141E60.c
// TODO: n_alSynNewFx has no documented signature but has been matched

// global_asm/audio/code_141EF0.c
// TODO: n_alFxPull has no documented signature
// TODO: n_alFxParamHdl has no documented signature
// TODO: _n_loadOutputBuffer has no documented signature
// TODO: _n_loadBuffer has no documented signature
// TODO: _n_saveBuffer has no documented signature but has been matched
// TODO: func_global_asm_8073E63C has no documented signature but has been matched
// TODO: _doModFunc has no documented signature but has been matched
// TODO: n_alSynOutputPull has no documented signature but has been matched

// global_asm/audio/synsetpriority.c
// TODO: func_global_asm_8073E8A0 has no documented signature but has been matched

// global_asm/audio/env.c
// TODO: n_alEnvmixerPull has no documented signature but has been matched
// TODO: n_alEnvmixerParam has no documented signature but has been matched
// TODO: _pullSubFrame has no documented signature but has been matched
s16 _getRate(f32 arg0, f32 arg1, s32 arg2, u16 *arg3);
// TODO: _getVol has no documented signature

// global_asm/audio/code_1445A0.c
// TODO: func_global_asm_8073F8A0 has no documented signature

// global_asm/audio/code_144A90.c
// TODO: func_global_asm_8073FD90 has no documented signature but has been matched

// global_asm/audio/code_144E00.c
// TODO: func_global_asm_80740100 has no documented signature
// TODO: _decodeChunk has no documented signature
// TODO: func_global_asm_80740A90 has no documented signature but has been matched

// global_asm/audio/code_145950.c
// TODO: func_global_asm_80740C50 has no documented signature but has been matched
// TODO: func_global_asm_80740F48 has no documented signature but has been matched

// global_asm/audio/code_145D70.c
// TODO: func_global_asm_80741070 has no documented signature but has been matched
// TODO: func_global_asm_807412B4 has no documented signature but has been matched

// menu/code_0.c
// TODO: func_menu_80024000 has no documented signature but has been matched
// TODO: func_menu_800240BC has no documented signature but has been matched
// TODO: func_menu_80024154 has no documented signature but has been matched
void func_menu_800241E8(void);
// TODO: func_menu_80024224 has no documented signature but has been matched
// TODO: func_menu_80024418 has no documented signature but has been matched
Gfx *func_menu_800244EC(Gfx *dl, Actor *arg1);
// TODO: func_menu_80024788 has no documented signature
// TODO: func_menu_80024BFC has no documented signature but has been matched
void func_menu_80024CB0(void);
// TODO: func_menu_80024EF0 has no documented signature
// TODO: func_menu_800252AC has no documented signature
void func_menu_80025AE0(void);

// menu/code_1AF0.c
// TODO: func_menu_80025AF0 has no documented signature but has been matched
Gfx *func_menu_80025B64(Gfx *dl, Actor *arg1);
// TODO: func_menu_80025D14 has no documented signature but has been matched
// TODO: func_menu_80025D44 has no documented signature but has been matched
// TODO: func_menu_80025D8C has no documented signature but has been matched
// TODO: func_menu_80025E04 has no documented signature but has been matched
// TODO: func_menu_80025FB4 has no documented signature
// TODO: func_menu_800261C0 has no documented signature but has been matched
// TODO: func_menu_80026250 has no documented signature but has been matched
// TODO: func_menu_80026290 has no documented signature but has been matched
// TODO: func_menu_800262A8 has no documented signature
// TODO: func_menu_80026684 has no documented signature but has been matched
// TODO: func_menu_800266F0 has no documented signature but has been matched
// TODO: func_menu_80026804 has no documented signature but has been matched
// TODO: func_menu_80026874 has no documented signature but has been matched
// TODO: func_menu_80026B28 has no documented signature
// TODO: func_menu_80026DAC has no documented signature
// TODO: func_menu_80027028 has no documented signature but has been matched
// TODO: func_menu_800270E0 has no documented signature
s32 func_menu_800275EC(s32 arg0);
void func_menu_800275FC(void);
void func_menu_80027738(void);
Gfx *func_menu_80027808(Gfx *dl, Actor *arg1);
// TODO: func_menu_80027988 has no documented signature
void func_menu_80027DEC(void);

// menu/code_3E10.c
void func_menu_80027E10(void);
void func_menu_80027E60(Actor *arg0, s32 arg1);
Gfx *func_menu_80027F34(Actor *arg0, Gfx *dl);
void func_menu_80027F40(Actor *arg0, s32 arg1);
void func_menu_80027FAC(Actor *arg0, s32 arg1);
Gfx *func_menu_800286C8(Actor *arg0, Gfx *dl);
void func_menu_80028834(Actor *arg0, s32 arg1);
void func_menu_80028C18(void);
void func_menu_80028C20(Actor *arg0, s32 arg1);
Gfx *func_menu_80028D3C(Actor *arg0, Gfx *dl);
void func_menu_80028EA8(Actor *arg0, s32 arg1);
void func_menu_8002907C(void);
void func_menu_80029114(Actor *arg0, s32 arg1);
// TODO: func_menu_800291CC has no documented signature
s32 func_menu_800297A8(s32 arg0);
// TODO: func_menu_800297B8 has no documented signature
void func_menu_80029AAC(Actor *arg0, s32 arg1);
Gfx *func_menu_80029BB4(Actor *arg0, Gfx *dl);
void func_menu_80029D30(Actor *arg0, s32 arg1);
void func_menu_80029EF8(Actor *arg0, s32 arg1);
// TODO: func_menu_8002A088 has no documented signature
void func_menu_8002A36C(Actor *arg0, s32 arg1);
void func_menu_8002A468(Actor *arg0, s32 arg1);
// TODO: func_menu_8002A638 has no documented signature
void func_menu_8002AA98(s32 arg0, s32 arg1);
void func_menu_8002AB28(s32 arg0);
void func_menu_8002AB80(Actor *arg0, s32 arg1);
s32 func_menu_8002ACD4(s32 arg0);
s32 func_menu_8002AD50(s32 arg0);
// TODO: func_menu_8002ADC8 has no documented signature
// TODO: func_menu_8002B708 has no documented signature
void func_menu_8002C0C8(Actor *arg0, s32 arg1);
void func_menu_8002C584(Actor *arg0, s32 arg1);
// TODO: func_menu_8002C634 has no documented signature
// TODO: func_menu_8002C91C has no documented signature
void func_menu_8002CB18(void);
// TODO: func_menu_8002CFA4 has no documented signature
Gfx *func_menu_8002D520(Actor *arg0, Gfx *dl);
void func_menu_8002D7EC(Actor *arg0, s32 arg1);
void func_menu_8002D8AC(Actor *arg0, s32 arg1);
Gfx *func_menu_8002DBDC(Actor *arg0, Gfx *dl);
void func_menu_8002DEE8(Actor *arg0, s32 arg1);
void func_menu_8002DFA8(Actor *arg0, s32 arg1);
// TODO: func_menu_8002E420 has no documented signature
// TODO: func_menu_8002E8B8 has no documented signature
void func_menu_8002ECE8(void);
void func_menu_8002EE18(void);
// TODO: func_menu_8002EF68 has no documented signature
// TODO: func_menu_8002F284 has no documented signature
void func_menu_8002F6C8(Actor *arg0, s32 arg1);
// TODO: func_menu_8002F75C has no documented signature
void func_menu_8002F8EC(void);
// TODO: func_menu_8002F980 has no documented signature
// TODO: func_menu_8002FB88 has no documented signature
// TODO: func_menu_8002FC1C has no documented signature but has been matched
// TODO: func_menu_8002FD38 has no documented signature but has been matched
// TODO: func_menu_8002FE08 has no documented signature but has been matched
void func_menu_8002FEBC(void);
void func_menu_80030250(void);
Gfx *func_menu_80030258(Gfx *dl, Actor *arg1);
Gfx *func_menu_80030340(Actor *actor, s32 arg1, Gfx *dl, s32 arg3);
// TODO: func_menu_80030894 has no documented signature but has been matched
// TODO: func_menu_80030A90 has no documented signature but has been matched
// TODO: func_menu_80030C14 has no documented signature
// TODO: func_menu_8003155C has no documented signature
// TODO: func_menu_800317E8 has no documented signature but has been matched
// TODO: func_menu_80031980 has no documented signature
void func_menu_80031A5C(void);
void func_menu_80031B08(void);
// TODO: func_menu_80032024 has no documented signature
s32 func_menu_800322D0(s32 fileIndex);
s32 func_menu_80032304(void);
void func_menu_800324CC(void);

// menu/code_E550.c
void func_menu_80032550(void);
void func_menu_8003264C(void);
// TODO: func_menu_8003292C has no documented signature

// multiplayer/code_0.c
Gfx *func_multiplayer_80024000(Gfx *dl, Actor *arg1);
s32 func_multiplayer_800241F4(PlayerProgress *arg0, s32 playerIndex);
s32 func_multiplayer_80024254(s32 playerIndex);
void func_multiplayer_800242FC(void *aaD);
void func_multiplayer_800243C8(void);
void func_multiplayer_8002449C(void);
void func_multiplayer_8002452C(void);
// TODO: func_multiplayer_800245B0 has no documented signature
Gfx *func_multiplayer_800246EC(Gfx *dl, Struct800246EC *aaD, f32 arg2);
// TODO: func_multiplayer_800249D8 has no documented signature
// TODO: func_multiplayer_80024CA4 has no documented signature
// TODO: func_multiplayer_80025264 has no documented signature
// TODO: func_multiplayer_80025378 has no documented signature
s32 func_multiplayer_800253C8(void);
s32 func_multiplayer_80025404(void);
s32 func_multiplayer_80025608(s32 objectType);
// TODO: func_multiplayer_80025654 has no documented signature but has been matched
// TODO: func_multiplayer_80025794 has no documented signature
// TODO: func_multiplayer_80025B48 has no documented signature but has been matched
void func_multiplayer_80025CE8(s32 playerIndex);
void func_multiplayer_80025F84(void);
// TODO: func_multiplayer_80025FFC has no documented signature but has been matched
// TODO: func_multiplayer_80026094 has no documented signature
void func_multiplayer_800268C0(u8 arg0);
void func_multiplayer_800268DC(Actor *arg0, PlayerAdditionalActorData *arg1, PlayerProgress *arg2);
// TODO: func_multiplayer_8002698C has no documented signature but has been matched
void func_multiplayer_800269C8(u8 playerIndex, s8 arg1);
void func_multiplayer_80026B0C(s32 playerIndex);
s32 func_multiplayer_80026BD8(s32 arg0);
void func_multiplayer_80026D40(Actor *arg0, s32 arg1);
void func_multiplayer_80026E20(u8 playerIndex, s8 arg1);

// minecart/code_0.c
void func_minecart_80024000(u8 arg0, u8 arg1);
void func_minecart_800240DC(u8 arg0, u8 arg1);
void func_minecart_800241A0(s16 *arg0, u8 arg1, u8 arg2);
// TODO: func_minecart_80024254 has no documented signature but has been matched
void func_minecart_8002430C(u8 arg0, s32 arg1, s16 arg2, u8 arg3);
void func_minecart_80024768(void);
void func_minecart_80024890(void);
void func_minecart_80024914(void);
// TODO: func_minecart_80024B00 has no documented signature
// TODO: func_minecart_80024E78 has no documented signature but has been matched
void func_minecart_80024FD0(void);
// TODO: func_minecart_8002538C has no documented signature but has been matched
// TODO: func_minecart_800253C0 has no documented signature

// minecart/code_25F0.c
void func_minecart_800265F0(void);
// TODO: func_minecart_80026B6C has no documented signature but has been matched
void func_minecart_80026C54(void);
void func_minecart_80026DA8(void);
void func_minecart_80027778(void);
void func_minecart_80027CF4(void);
// TODO: func_minecart_80027DA0 has no documented signature but has been matched
void func_minecart_80027E04(void);
// TODO: func_minecart_80027EE8 has no documented signature but has been matched
void func_minecart_800280BC(void);
void func_minecart_8002835C(void);
void func_minecart_800286EC(void);

// bonus/code_0.c
Gfx *func_bonus_80024000(Gfx *dl, Actor *arg1);
void func_bonus_800240F0(void);
void func_bonus_80024158(void);
Gfx *func_bonus_80024D3C(Gfx *dl, s32 arg1);
s32 func_bonus_80024D8C(void);
void func_bonus_80024E38(void);

// bonus/code_12A0.c
Gfx *func_bonus_800252A0(Gfx *dl, Actor *arg1);
Actor* func_bonus_800253E4(s32 model, s16 x, s16 y, s16 z);
u8 func_bonus_80025480(Actor **arg0, u8 arg1);
void func_bonus_800254B0(s16 x, s16 y, s16 z, s16 count);
void func_bonus_8002563C(s32 arg0);
void func_bonus_800256C4(Actor **arg0, u8 arg1);
// TODO: func_bonus_8002570C has no documented signature
void func_bonus_800261B8(void);
void func_bonus_800264E0(u8 arg0, u8 textIndex);
void func_bonus_800265C0(u8 arg0, u8 textIndex);

// bonus/code_2690.c
Gfx *func_bonus_80026690(Gfx *dl, Actor *arg1);
Gfx *func_bonus_80026940(Gfx *dl, Actor *KoshController);
// TODO: func_bonus_80026CF0 has no documented signature
// TODO: func_bonus_800271B4 has no documented signature but has been matched
// TODO: func_bonus_80027308 has no documented signature but has been matched
// TODO: func_bonus_8002733C has no documented signature but has been matched
void func_bonus_800274A0(f32 arg0, f32 arg1, f32 arg2);
u8 func_bonus_80027548(f32 arg0, f32 arg1, f32 arg2);
void func_bonus_800277F8(void);
// TODO: func_bonus_80027F14 has no documented signature
void func_bonus_800284C0(void);
// TODO: func_bonus_80028648 has no documented signature but has been matched
// TODO: func_bonus_8002881C has no documented signature
// TODO: func_bonus_80028E3C has no documented signature
// TODO: func_bonus_80029364 has no documented signature
Gfx *func_bonus_80029B9C(Gfx *dl, Actor *arg1);
void func_bonus_80029E54(Actor *arg0);
void func_bonus_8002A010(void);
void func_bonus_8002A398(void);
void func_bonus_8002AAA4(void);
void func_bonus_8002AD10(void);
// TODO: func_bonus_8002AED8 has no documented signature
// TODO: func_bonus_8002B920 has no documented signature
// TODO: func_bonus_8002BE44 has no documented signature
void func_bonus_8002BF98(void);
void func_bonus_8002C8EC(void);
Gfx *func_bonus_8002CC08(Gfx *arg0, Actor *arg1);

// bonus/code_9010.c
Gfx *func_bonus_8002D010(Gfx *dl, Actor *arg1);
void func_bonus_8002D2F0(void);
void func_bonus_8002D6F8(s16 arg0);
void func_bonus_8002D7E8(s16 arg0);

// race/code_0.c
void func_race_80024000(void);
// TODO: func_race_80024634 has no documented signature but has been matched
void func_race_80024690(void);

// race/code_1770.c
s32 func_race_80025770(s32 arg0, s32 arg1);
s32 func_race_8002578C(s32 arg0, s32 arg1);
// TODO: func_race_800257A4 has no documented signature
void func_race_8002597C(void);
void func_race_80025E9C(Actor *arg0);
void func_race_80025FDC(void);
// TODO: func_race_80026004 has no documented signature but has been matched
// TODO: func_race_80026050 has no documented signature but has been matched
// TODO: func_race_80026098 has no documented signature but has been matched
// TODO: func_race_800261E0 has no documented signature but has been matched
// TODO: func_race_80026354 has no documented signature
// TODO: func_race_80026B20 has no documented signature but has been matched
void func_race_80026CA8(void);
void func_race_80026D2C(f32 arg0);
Gfx *func_race_80026EE4(Gfx *dl, Actor *arg1);
// TODO: func_race_80026F04 has no documented signature
void func_race_800274C0(void);

// race/code_36B0.c
// TODO: func_race_800276B0 has no documented signature but has been matched
// TODO: func_race_80027710 has no documented signature
f32 func_race_80027880(s32 arg0, u16 arg1, u16 arg2);
// TODO: func_race_80027920 has no documented signature
void func_race_80027AF8(RaceStruct3 *arg0, s8 arg1);
void func_race_80027B30(RaceStruct3 *arg0);
// TODO: func_race_80027BD0 has no documented signature but has been matched
void func_race_80027C60(void);
// TODO: func_race_80027CE8 has no documented signature
// TODO: func_race_800280E8 has no documented signature but has been matched
void func_race_800282D8(void);
void func_race_800283D4(f32 arg0);
void func_race_80028440(void);
// TODO: func_race_80028AD0 has no documented signature
// TODO: func_race_80028E20 has no documented signature
void func_race_80029054(void);

// race/code_52B0.c
Gfx *func_race_800292B0(Gfx *dl, Actor *arg1);
void func_race_800292D0(Actor *arg0);
void sealRaceSetup(void);
void func_race_800294A8(void);
f32 func_race_8002978C(void);
#ifdef TARGET_PC
void func_race_80029F88(Actor *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4);
#else
void func_race_80029F88(Actor *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
#endif
// TODO: func_race_8002A080 has no documented signature but has been matched
// TODO: func_race_8002A0AC has no documented signature

// race/code_6650.c
void initializeCastleCarRace(Actor *arg0);
// TODO: func_race_8002A7F8 has no documented signature but has been matched
#ifdef TARGET_PC
Gfx *func_race_8002AE6C(Gfx *dl, Actor *arg1);
#else
void func_race_8002AE6C(Gfx *dl, Actor *arg1);
#endif
void func_race_8002AE9C(void);
// TODO: func_race_8002B180 has no documented signature
// TODO: func_race_8002B518 has no documented signature but has been matched
// TODO: func_race_8002B610 has no documented signature but has been matched
// TODO: func_race_8002B6C8 has no documented signature but has been matched
// TODO: func_race_8002B6F4 has no documented signature but has been matched
// TODO: func_race_8002B76C has no documented signature but has been matched
void func_race_8002B964(void);

// race/code_7BD0.c
void func_race_8002BBD0(Actor *arg0, s32 numRacers);
// TODO: func_race_8002BC2C has no documented signature but has been matched
// TODO: func_race_8002BCB0 has no documented signature but has been matched
void func_race_8002BCD4(Actor *arg0);
// TODO: func_race_8002BDDC has no documented signature
Gfx *func_race_8002BEE8(Gfx *dl, Actor *arg1);
// TODO: func_race_8002C14C has no documented signature but has been matched
// TODO: func_race_8002C2E8 has no documented signature
// TODO: func_race_8002C63C has no documented signature but has been matched
// TODO: func_race_8002C76C has no documented signature
Gfx *func_race_8002CAC8(Gfx *dl, Actor *arg1, RaceAdditionalActorData *arg2);
Gfx *func_race_8002CBEC(Gfx *dl, Actor *arg1);
void func_race_8002CFF0(void);
void castleCarRaceSetup(void);
void initializeSealRace(void);
void func_race_8002D0FC(void);
// TODO: func_race_8002D148 has no documented signature but has been matched
void func_race_8002D224(u8 arg0);
// TODO: func_race_8002D2C0 has no documented signature but has been matched
// TODO: func_race_8002D338 has no documented signature but has been matched
Actor *func_race_8002D360(Actor *arg0);
void func_race_8002D40C(void);
void func_race_8002D4A0(void);
// TODO: func_race_8002D524 has no documented signature
void func_race_8002D72C(Actor *arg0);
void func_race_8002D754(Actor *arg0);
// TODO: func_race_8002D778 has no documented signature
void func_race_8002DA68(RaceStruct3 *arg0);
void func_race_8002DB90(void);
void func_race_8002DC24(void);
// TODO: func_race_8002DCF0 has no documented signature but has been matched
f32 func_race_8002DD70(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
// TODO: func_race_8002DDA0 has no documented signature but has been matched
// TODO: func_race_8002DE78 has no documented signature but has been matched
// TODO: func_race_8002DF38 has no documented signature but has been matched
// TODO: func_race_8002E1C8 has no documented signature but has been matched
void func_race_8002E2C8(Actor *arg0);
Gfx *func_race_8002E464(Gfx *dl, Actor *arg1);
void func_race_8002E484(void);
// TODO: func_race_8002E644 has no documented signature but has been matched
// TODO: func_race_8002E8EC has no documented signature but has been matched

// race/code_A960.c
u16 *func_race_8002E960(u8 arg0);
// TODO: func_race_8002E9AC has no documented signature
// TODO: func_race_8002E9F8 has no documented signature
void setupRaceOnMapLoad(Maps map);
void func_race_8002ECD4(Actor *arg0, f32 arg1);
void func_race_8002ED04(f32 arg0, s32 arg1, u8 arg2);
// TODO: func_race_8002EDD4 has no documented signature but has been matched
f32 func_race_8002F04C(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
// TODO: func_race_8002F0AC has no documented signature
// TODO: func_race_8002F280 has no documented signature but has been matched
// TODO: func_race_8002F304 has no documented signature but has been matched
// TODO: func_race_8002F36C has no documented signature but has been matched
// TODO: func_race_8002F420 has no documented signature but has been matched
void func_race_8002F490(Struct8002F490 *arg0);
// TODO: func_race_8002F784 has no documented signature
// TODO: func_race_8002F90C has no documented signature but has been matched
// TODO: func_race_8002F950 has no documented signature

// critter/code_0.c
// TODO: func_critter_80024000 has no documented signature but has been matched
// TODO: func_critter_8002409C has no documented signature but has been matched
// TODO: func_critter_800240EC has no documented signature but has been matched
// TODO: func_critter_80024154 has no documented signature but has been matched
// TODO: func_critter_8002427C has no documented signature but has been matched
// TODO: func_critter_8002448C has no documented signature but has been matched
// TODO: func_critter_80024518 has no documented signature but has been matched
// TODO: func_critter_80024578 has no documented signature but has been matched
// TODO: func_critter_800245B8 has no documented signature but has been matched
// TODO: func_critter_800247F4 has no documented signature but has been matched
// TODO: func_critter_80024B78 has no documented signature but has been matched
// TODO: func_critter_80024C88 has no documented signature but has been matched
// TODO: func_critter_80024F28 has no documented signature but has been matched
// TODO: func_critter_8002516C has no documented signature but has been matched
// TODO: func_critter_80025500 has no documented signature but has been matched
// TODO: func_critter_800255C4 has no documented signature but has been matched
Gfx *func_critter_800257D4(Gfx *dl);
void func_critter_800258B0(f32 arg0[4][4], s16 arg1, s16 arg2, s16 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
// TODO: func_critter_80025A3C has no documented signature but has been matched
// TODO: func_critter_80025AD0 has no documented signature but has been matched
// TODO: func_critter_80025D1C has no documented signature but has been matched
// TODO: func_critter_80025DB8 has no documented signature but has been matched
// TODO: func_critter_80025F3C has no documented signature but has been matched
// TODO: func_critter_80025F8C has no documented signature but has been matched
// TODO: func_critter_8002601C has no documented signature
// TODO: func_critter_80026298 has no documented signature but has been matched
// TODO: func_critter_800262C0 has no documented signature but has been matched
// TODO: func_critter_80026338 has no documented signature but has been matched
// TODO: func_critter_80026410 has no documented signature but has been matched
// TODO: func_critter_8002646C has no documented signature but has been matched
// TODO: func_critter_80026530 has no documented signature but has been matched
// TODO: func_critter_8002658C has no documented signature
// TODO: func_critter_80026874 has no documented signature but has been matched
// TODO: func_critter_80026904 has no documented signature but has been matched
// TODO: func_critter_80026A5C has no documented signature but has been matched
// TODO: func_critter_80026B78 has no documented signature but has been matched
// TODO: func_critter_80026C9C has no documented signature
// TODO: func_critter_80026E0C has no documented signature but has been matched
void func_critter_80026FD0(void *arg0);
Gfx *func_critter_80027034(Gfx *dl);
// TODO: func_critter_8002708C has no documented signature but has been matched
// TODO: func_critter_80027118 has no documented signature

// critter/code_3340.c
void func_critter_80027340(s32 arg0);
// TODO: func_critter_80027448 has no documented signature
void func_critter_80027DC0(void);
void func_critter_80028120(void);

// critter/code_4840.c
void func_critter_80028840(void);
// TODO: func_critter_800288A8 has no documented signature but has been matched
// TODO: func_critter_80028A9C has no documented signature
Gfx *func_critter_80028DE8(Gfx *dl, Actor *arg1);
// TODO: func_critter_80028EE8 has no documented signature but has been matched
// TODO: func_critter_8002904C has no documented signature but has been matched

// critter/code_5110.c
// TODO: func_critter_80029110 has no documented signature but has been matched
// TODO: func_critter_80029118 has no documented signature
Gfx *func_critter_800296DC(Gfx *dl, Actor *arg1);

// boss/ArmyDillo.c
// TODO: func_boss_80024000 has no documented signature but has been matched
// TODO: func_boss_8002413C has no documented signature
void func_boss_80024300(void);
// TODO: func_boss_8002450C has no documented signature but has been matched
void func_boss_80024524(u8 arg0, s16 arg1);
// TODO: func_boss_80024568 has no documented signature
void func_boss_80024EAC(void);
// TODO: func_boss_80024FA8 has no documented signature but has been matched
// TODO: func_boss_800251A0 has no documented signature but has been matched
void func_boss_8002531C(void);
void func_boss_80025364(void);
void func_boss_800253AC(void);
// TODO: func_boss_800254D0 has no documented signature
void func_boss_80027770(void);

// boss/KRoolGeneric.c
void func_boss_80027840(u8 *arg0);
// TODO: func_boss_800278F4 has no documented signature but has been matched
// TODO: func_boss_80027950 has no documented signature but has been matched
// TODO: func_boss_80027A30 has no documented signature but has been matched
// TODO: func_boss_80027BA8 has no documented signature
void func_boss_80028458(void);
void func_boss_80028478(u16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u8 arg5);
void func_boss_80028680(void);
Gfx *func_boss_800286B8(Gfx *dl, Actor *arg1);
void func_boss_80028818(void);
void func_boss_80028820(void);
void func_boss_80028878(u8 *arg0);
void func_boss_800290D4(u8 arg0);
void func_boss_80029140(s16* arg0);
void func_boss_8002920C(void);

// boss/Pufftoss.c
void func_boss_800292B0(f32 arg0);
void func_boss_800293C0(void);
// TODO: func_boss_80029468 has no documented signature

// boss/Dogadon.c
// TODO: func_boss_8002A240 has no documented signature
void func_boss_8002A41C(u8 arg0);
void func_boss_8002A55C(u8 arg0, f32 arg1);
void func_boss_8002A5CC(void);
void func_boss_8002A8B8(s32 arg0);
// TODO: func_boss_8002A92C has no documented signature

// boss/SpiderBoss.c
void func_boss_8002C520(s16 arg0, s16 arg1, s16 arg2);
void func_boss_8002C5F4(void);
void func_boss_8002C748(u8 arg0);
void func_boss_8002C7CC(void);
void func_boss_8002C8B4(void);
void func_boss_8002C964(void);

// boss/KRoolDK.c
void func_boss_8002D230(void);

// boss/KRoolDiddy.c
void func_boss_8002DC60(void);
void func_boss_8002DCE0(void);
void func_boss_8002DD7C(void);
// TODO: func_boss_8002DE04 has no documented signature

// boss/KRoolLanky.c
void func_boss_8002E7A0(Actor *arg0);
void func_boss_8002E82C(void);
void func_boss_8002E9B8(s32 arg0, s16 arg1);
void func_boss_8002EA14(void);
void func_boss_8002EA7C(void);

// boss/KRoolTiny.c
void func_boss_8002F100(void);
void func_boss_8002FB7C(u8 arg0);
void func_boss_8002FC48(Actor *arg0, u8 arg1);
// TODO: func_boss_8002FC98 has no documented signature
void func_boss_8002FDF8(Actor* arg0, u8 arg1);
void func_boss_8002FEC0(Actor* toes[], u8 toeIndex, s32 modelIndex);
void func_boss_8002FF74(void);
void func_boss_80030888(void);

// boss/KRoolChunky.c
void func_boss_80030920(KRoolChunkyAAD178 *arg0);
// TODO: func_boss_80030AE0 has no documented signature but has been matched
void func_boss_80030C30(f32 arg0);
void func_boss_80030D50(void);
void func_boss_80030E58(void);
void func_boss_80030EC4(void);

// boss/KutOut.c
// TODO: func_boss_80031AA0 has no documented signature
void func_boss_80032B08(void);

// boss/MadJack.c
// TODO: func_boss_800330D0 has no documented signature
// TODO: func_boss_8003340C has no documented signature but has been matched
// TODO: func_boss_800334A4 has no documented signature but has been matched
void func_boss_800336C0(void);
// TODO: func_boss_80033784 has no documented signature but has been matched
// TODO: func_boss_8003392C has no documented signature but has been matched
// TODO: func_boss_800339D8 has no documented signature but has been matched
void func_boss_80033A80(s8 arg0);
// TODO: func_boss_80033AF0 has no documented signature
void func_boss_8003575C(void);

// arcade/code_0.c
// TODO: func_arcade_80024000 has no documented signature but has been matched
// TODO: func_arcade_8002419C has no documented signature but has been matched
// TODO: func_arcade_80024320 has no documented signature but has been matched
// TODO: func_arcade_8002440C has no documented signature but has been matched
// TODO: arcade_set_text_rgba has no documented signature but has been matched
// TODO: arcade_set_text_position has no documented signature but has been matched
// TODO: arcade_draw_text has no documented signature but has been matched
// TODO: arcade_cycle_rng has no documented signature but has been matched
// TODO: arcade_add_points_to_score has no documented signature but has been matched
// TODO: func_arcade_800246C8 has no documented signature but has been matched
// TODO: arcade_get_first_empty_slot has no documented signature but has been matched
// TODO: func_arcade_80024764 has no documented signature but has been matched
// TODO: func_arcade_800247B8 has no documented signature but has been matched
// TODO: func_arcade_800247F0 has no documented signature but has been matched
// TODO: func_arcade_80024828 has no documented signature but has been matched
// TODO: arcade_get_first_object_of_type has no documented signature but has been matched
// TODO: arcade_get_object_type_count has no documented signature but has been matched
// TODO: func_arcade_80024940 has no documented signature but has been matched
// TODO: func_arcade_80024A50 has no documented signature but has been matched
// TODO: func_arcade_80024B04 has no documented signature but has been matched
// TODO: func_arcade_80024C34 has no documented signature but has been matched
// TODO: func_arcade_80024CF8 has no documented signature but has been matched
// TODO: func_arcade_80024D90 has no documented signature but has been matched
// TODO: func_arcade_80024E84 has no documented signature but has been matched
// TODO: func_arcade_800251D8 has no documented signature but has been matched
// TODO: func_arcade_80025240 has no documented signature but has been matched
// TODO: arcade_play_sfx has no documented signature but has been matched
// TODO: func_arcade_800252D8 has no documented signature but has been matched
// TODO: func_arcade_8002549C has no documented signature but has been matched
// TODO: func_arcade_800255A8 has no documented signature but has been matched
// TODO: func_arcade_800255F4 has no documented signature but has been matched
// TODO: func_arcade_800257D8 has no documented signature but has been matched
// TODO: func_arcade_80025960 has no documented signature but has been matched
// TODO: func_arcade_800259D0 has no documented signature but has been matched
// TODO: func_arcade_80025C08 has no documented signature but has been matched
// TODO: func_arcade_80026050 has no documented signature but has been matched
// TODO: func_arcade_8002628C has no documented signature but has been matched
// TODO: func_arcade_800263EC has no documented signature but has been matched
// TODO: func_arcade_80026518 has no documented signature but has been matched
// TODO: func_arcade_80026680 has no documented signature but has been matched
// TODO: func_arcade_800268AC has no documented signature but has been matched
// TODO: func_arcade_80026EF4 has no documented signature but has been matched
// TODO: func_arcade_800274E0 has no documented signature but has been matched
// TODO: func_arcade_800275E8 has no documented signature but has been matched
// TODO: func_arcade_80027A38 has no documented signature but has been matched
// TODO: func_arcade_80027E8C has no documented signature but has been matched
// TODO: arcade_25m_setup has no documented signature but has been matched
// TODO: arcade_100m_setup has no documented signature but has been matched
// TODO: arcade_75m_setup has no documented signature but has been matched
// TODO: arcade_50m_setup has no documented signature but has been matched
// TODO: func_arcade_80029968 has no documented signature but has been matched
// TODO: func_arcade_80029ACC has no documented signature but has been matched
// TODO: func_arcade_80029CD0 has no documented signature but has been matched
// TODO: func_arcade_80029EFC has no documented signature but has been matched
// TODO: func_arcade_8002A264 has no documented signature but has been matched
// TODO: func_arcade_8002A390 has no documented signature but has been matched
// TODO: func_arcade_8002A408 has no documented signature but has been matched
// TODO: func_arcade_8002A474 has no documented signature but has been matched
// TODO: func_arcade_8002A734 has no documented signature but has been matched
// TODO: func_arcade_8002AA24 has no documented signature but has been matched
// TODO: func_arcade_8002AC54 has no documented signature but has been matched
// TODO: func_arcade_8002AF2C has no documented signature but has been matched
// TODO: func_arcade_8002AFA4 has no documented signature but has been matched
// TODO: func_arcade_8002B2C0 has no documented signature but has been matched
// TODO: __arcade_abs_w has no documented signature but has been matched
// TODO: func_arcade_8002B390 has no documented signature but has been matched
// TODO: func_arcade_8002B89C has no documented signature but has been matched
// TODO: func_arcade_8002CBD8 has no documented signature but has been matched
// TODO: func_arcade_8002CD64 has no documented signature but has been matched
// TODO: func_arcade_8002D6FC has no documented signature but has been matched
// TODO: func_arcade_8002E158 has no documented signature but has been matched
// TODO: func_arcade_8002E3D4 has no documented signature but has been matched
// TODO: arcade_pauline_top_update has no documented signature but has been matched
// TODO: arcade_pauline_bottom_update has no documented signature but has been matched
// TODO: arcade_nintendo_coin_update has no documented signature but has been matched
// TODO: arcade_help_text_update has no documented signature but has been matched
// TODO: arcade_pulley_update has no documented signature but has been matched
// TODO: arcade_dk_title_update has no documented signature but has been matched
// TODO: func_arcade_8002EEB8 has no documented signature but has been matched
// TODO: func_arcade_8002F82C has no documented signature but has been matched
// TODO: func_arcade_8002FE28 has no documented signature but has been matched
// TODO: arcade_dk_50m_update has no documented signature but has been matched
// TODO: arcade_points_text_update has no documented signature but has been matched
// TODO: arcade_bonus_item_update has no documented signature but has been matched
// TODO: arcade_hammer_update has no documented signature but has been matched
// TODO: func_arcade_80030734 has no documented signature but has been matched
// TODO: arcade_rivet_update has no documented signature but has been matched
// TODO: func_arcade_80030A04 has no documented signature but has been matched
// TODO: arcade_pie_update has no documented signature but has been matched
// TODO: func_arcade_80030C70 has no documented signature but has been matched
// TODO: func_arcade_80030CEC has no documented signature but has been matched
// TODO: arcade_barrel_stack_update has no documented signature but has been matched
// TODO: func_arcade_80030FEC has no documented signature but has been matched
// TODO: func_arcade_800311E0 has no documented signature but has been matched
// TODO: func_arcade_800313B8 has no documented signature but has been matched
// TODO: func_arcade_8003159C has no documented signature but has been matched
// TODO: func_arcade_80031948 has no documented signature but has been matched
// TODO: func_arcade_800319D4 has no documented signature but has been matched

// jetpac/code_0.c
void func_jetpac_80024000(void);
// TODO: func_jetpac_8002419C has no documented signature but has been matched
void func_jetpac_80024390(void);
void func_jetpac_80024408(Gfx **arg0);
void func_jetpac_8002463C(void);
void func_jetpac_8002466C(Gfx **arg0);
void func_jetpac_800248A0(Gfx **arg0);
void func_jetpac_800248E8(Gfx **arg0);
void func_jetpac_80024A4C(void);
void func_jetpac_80024A8C(Gfx **arg0);
void func_jetpac_80024C90(Gfx **arg0);
void func_jetpac_80024D48(Gfx **arg0);
void func_jetpac_80024E70(s32 arg0);
void func_jetpac_80024F24(s32 arg0, f32 arg1);
void func_jetpac_80024F64(s32 arg0);
void func_jetpac_80024F9C(s32 arg0);
void func_jetpac_800250A0(void);
void func_jetpac_80025168(Gfx **arg0);
void func_jetpac_80025368(Competitor *arg0);

// jetpac/code_1460.c
void func_jetpac_80025460(void);
// TODO: func_jetpac_800254B8 has no documented signature
void func_jetpac_800255D4(Gfx **arg0);
// TODO: func_jetpac_80025700 has no documented signature
void func_jetpac_80025904(Gfx **arg0);
// TODO: func_jetpac_80025A60 has no documented signature but has been matched
// TODO: func_jetpac_80025B70 has no documented signature but has been matched
// TODO: func_jetpac_80025BB8 has no documented signature but has been matched
// TODO: func_jetpac_80025C40 has no documented signature but has been matched
// TODO: func_jetpac_80025CA0 has no documented signature but has been matched
// TODO: func_jetpac_80025CB0 has no documented signature
// TODO: func_jetpac_80025F48 has no documented signature but has been matched
void func_jetpac_80025FC4(JetpacStruct *arg0);
// TODO: func_jetpac_800260DC has no documented signature but has been matched
// TODO: func_jetpac_80026318 has no documented signature
// TODO: func_jetpac_80026A3C has no documented signature but has been matched
// TODO: func_jetpac_80026AB0 has no documented signature
void func_jetpac_80026CA4(void);
void func_jetpac_80026CEC(void);
void func_jetpac_80026D48(void);
void func_jetpac_80026DC8(void);
int func_jetpac_80026FE0(void);
// TODO: func_jetpac_80027010 has no documented signature but has been matched

// jetpac/code_3060.c
s32 func_jetpac_80027060(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
void func_jetpac_80027108(f32 arg0, f32 arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5);
f32 func_jetpac_80027210(void);
int func_jetpac_80027250(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
int func_jetpac_80027330(f32 arg0);
// TODO: func_jetpac_80027380 has no documented signature but has been matched
// TODO: func_jetpac_800273C8 has no documented signature but has been matched
f32 func_jetpac_80027410(f32 arg0);

// jetpac/code_3480.c
s32 func_jetpac_80027480(void);
s32 func_jetpac_800274C0(void);
// TODO: func_jetpac_80027510 has no documented signature but has been matched
void func_jetpac_800275F4(Competitor *arg0);
// TODO: func_jetpac_80027728 has no documented signature
// TODO: func_jetpac_80027BE8 has no documented signature
void func_jetpac_80027D64(Competitor *arg0);
// TODO: func_jetpac_80027EC0 has no documented signature
void func_jetpac_80028340(Competitor *arg0);
s32 func_jetpac_800283EC(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void func_jetpac_80028544(void);
void func_jetpac_800285DC(void);
void func_jetpac_80028634(void);
// TODO: func_jetpac_800286D0 has no documented signature
void func_jetpac_80028950(void);
// TODO: func_jetpac_800289EC has no documented signature
void func_jetpac_80028B54(Competitor *arg0);
// TODO: func_jetpac_80028BD0 has no documented signature but has been matched
void func_jetpac_80028C3C(void);
s32 func_jetpac_80028CF8(f32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4);
s32 func_jetpac_80028E04(s32 arg0, s32 arg1, s32 arg2);
// TODO: func_jetpac_80028E88 has no documented signature

// jetpac/code_4FC0.c
JetpacStruct *func_jetpac_80028FC0(void);
// TODO: func_jetpac_80029064 has no documented signature
// TODO: func_jetpac_800291AC has no documented signature but has been matched
void func_jetpac_80029204(JetpacStruct *arg0);
JetpacStruct *func_jetpac_800292C4(void);
void func_jetpac_80029450(void);
void func_jetpac_800294EC(JetpacStruct *arg0, s32 arg1);
// TODO: func_jetpac_80029640 has no documented signature but has been matched
void func_jetpac_8002976C(JetpacStruct *arg0);
// TODO: func_jetpac_80029884 has no documented signature but has been matched
void func_jetpac_800298C8(JetpacStruct *arg0);
void func_jetpac_8002992C(JetpacStruct *arg0);
void func_jetpac_8002998C(JetpacStruct *arg0);
void func_jetpac_80029AF8(JetpacStruct *arg0);
void func_jetpac_80029B90(JetpacStruct *arg0);
void func_jetpac_80029C1C(JetpacStruct *arg0);
// TODO: func_jetpac_80029E0C has no documented signature but has been matched
// TODO: func_jetpac_80029F7C has no documented signature
void func_jetpac_8002A254(JetpacStruct *arg0);
void func_jetpac_8002A2AC(JetpacStruct *arg0);
f32 func_jetpac_8002A2DC(f32 arg0, f32 arg1);
void func_jetpac_8002A374(JetpacStruct *arg0);
void func_jetpac_8002A530(JetpacStruct *arg0);
void func_jetpac_8002A67C(JetpacStruct *arg0);
void func_jetpac_8002A6C0(JetpacStruct *arg0);
void func_jetpac_8002A758(JetpacStruct *arg0);
// TODO: func_jetpac_8002A8F0 has no documented signature but has been matched
void func_jetpac_8002A944(JetpacStruct *arg0);
s32 func_jetpac_8002A974(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void func_jetpac_8002AAD4(void);
void func_jetpac_8002ABDC(void);
void func_jetpac_8002AD8C(void);
void func_jetpac_8002AE00(Gfx **arg0);
void func_jetpac_8002AE94(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void func_jetpac_8002AEC8(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void func_jetpac_8002AEFC(Gfx **arg0, char *string, s32 x, s32 y, s32 arg4);
void dmaReadAssetDecompress(u32 arg0, u8 *arg1, s32 *arg2, u8 arg3, u8 arg4, u8 arg5, u8 *arg6);

#endif
