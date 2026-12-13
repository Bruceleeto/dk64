// sfxUpdateSourceGroups: C from the decomp_dk64 repo (its src/global/7130_sfx.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
// N64 NON_MATCHING link (tools/nm_link.py): .bss at D_global_asm_80770F38
#ifndef NMOFF_sfxUpdateSourceGroups
#include "common.h"
#include "seqplayer.h"
#include "map.h"
#include "actor.h"
#include "sched.h"
#include "model.h"
#include "cutscene.h"
#include "segment.h"
#include "proto/global/10E1D0_screen_transition.h"
#include "proto/global/135D30_flags.h"
#include "proto/global/136820_fault.h"
#include "proto/global/13A7A0_n_sndplayer.h"
#include "proto/global/13CB30_n_cspgetstate.h"
#include "proto/global/13CB50_csp_channel.h"
#include "proto/global/13CE70_csp_channel_mix.h"
#include "proto/global/13D020_n_cspsettempo.h"
#include "proto/global/13D0B0_n_cspgettempo.h"
#include "proto/global/13D170_n_cseq.h"
#include "proto/global/13EC00_seqp_control.h"
#include "proto/global/13EC90_n_seqpsetvol.h"
#include "proto/global/15050_heap.h"
#include "proto/global/166A0_random.h"
#include "proto/global/201B0_camera.h"
#include "proto/global/2F550_map_render.h"
#include "proto/global/36880_model_slot.h"
#include "proto/global/54150_model_anim.h"
#include "proto/global/55B20_map_chunk.h"
#include "proto/global/5A50_seq_player.h"
#include "proto/global/5E020_hash_table.h"
#include "proto/global/68AA0_target_entries.h"
#include "proto/global/69E60_actor_physics.h"
#include "proto/global/70FD0_collision_geometry.h"
#include "proto/global/7130_sfx.h"
#include "proto/global/FE40_asset_dma.h"

enum SeqVolumeSource {
    SEQ_VOLUME_MUSIC = 0,
    SEQ_VOLUME_SFX = 1024,
    SEQ_VOLUME_QUIETER = 2048
};


typedef struct {
    s16 map;
    s16 chunk;
    s16 sfxId;
    s16 altSfx;
    u8 indoors;
    u8 pad9;
} AmbientSfxEntry;
extern s16 sSeqBaseVolume[176];
extern u8 D_global_asm_80745650;
extern u8 D_global_asm_80745654;
extern u16 D_global_asm_80745658[176];
extern f32 sSeqVolumeScale[4];
extern struct GfSndState *gSfxPositionalHandle;
extern s32 D_807457CC;
extern struct GfSndState *sSfxRandomPanHandles[2];
extern u8 sSfxRandomPanIndex;
extern struct GfSndState *D_global_asm_807457DC;
extern s32 D_807457E0;
extern struct GfSndState *D_global_asm_807457E4[20];
extern u8 sSfxFreeSlotCursor;
extern u8 D_global_asm_80745838;
extern s8 gSfxVolume;
extern s8 gMusicVolume;
extern s8 gAudioOutputMode;
extern struct GfSndState *D_global_asm_80745848[22];
extern f32 D_807458A0[15];
extern s16 sSfxChannelSounds[12];
extern f32 sSfxChannelVolumes[12];
extern s16 sSfxChannelStates[12];
extern s32 sSfxChannelMasks[4][12];
extern AmbientSfxEntry sAmbientSfxTable[29];
extern u8 D_global_asm_80770560[4];
extern f32 gSeqVolume[4];
extern f32 gSeqTargetVolume[4];
extern f32 gSeqDefaultVolume;
extern u8 D_global_asm_8077058C[3];
extern f32 D_global_asm_80770590;
extern f32 D_global_asm_80770594;
extern u8 gSeqVolumeFading[4];
extern Actor *D_global_asm_807705A0[22];
extern s16 D_global_asm_807705F8[24];
extern s16 D_global_asm_80770628[24];
extern s16 D_global_asm_80770658[24];
extern f32 D_global_asm_80770688[22];
extern u8 D_global_asm_807706E0[24];
extern u8 D_global_asm_807706F8[24];
extern s16 D_global_asm_80770710[24];
extern s16 D_global_asm_80770740[24];
extern u8 D_global_asm_80770770[24];
extern u8 D_global_asm_80770788[24];
extern s16 D_global_asm_807707A0[22][22];
extern f32 D_global_asm_80770B68[22];
extern f32 D_global_asm_80770BC0[22];
extern f32 D_global_asm_80770C18[22];
extern f32 D_global_asm_80770C70[22];
extern u8 D_global_asm_80770CC8[24];
extern u8 D_global_asm_80770CE0[24];
extern s8 D_global_asm_80770CF8[24];
extern s16 D_global_asm_80770D10[24];
extern s16 D_global_asm_80770D40[24];
extern f32 D_global_asm_80770D70[22];
extern u8 D_global_asm_80770DC8;
extern u8 D_global_asm_80770DC9;
extern u8 D_global_asm_80770DCA;
extern u8 D_global_asm_80770DCB;
extern f32 D_global_asm_80770DCC;
extern f32 D_global_asm_80770DD0;
extern f32 D_global_asm_80770DD4;
extern u8 D_global_asm_80770DD8[4];
extern f32 D_global_asm_80770DDC;
extern f32 D_global_asm_80770DE0;
extern f32 D_global_asm_80770DE4;
extern f32 D_global_asm_80770DE8;
extern f32 D_global_asm_80770DEC;
extern f32 D_global_asm_80770DF0;
extern f32 D_global_asm_80770DF4;
extern struct GfSndState *D_global_asm_80770DF8[16];
extern u32 D_global_asm_80770E38[16];
extern f32 D_global_asm_80770E78[16];
extern f32 D_global_asm_80770EB8[16];
extern f32 D_global_asm_80770EF8[16];
u8 sfxGetBankIndex(s16 sfxId);
u8 sfxGetChannelIndex(s16 sfxId);
void sfxSetMode(u8 arg0);


extern PlayerStruct *character_change_array;

extern s32 current_map;
void sfxStartAreaAmbient(void);
void sfxPlayCurrent(u8 unused0, u8 unused1, u8 unused2);


extern N_CSPlayer *D_global_asm_8076BF20[];
void sfxUpdateChannels(void);
void playSong(s32 sfxId, f32 volume);
void sfxStopChannel(s32 arg0, u8 arg1);
void sfxStopAllChannels(void);
void seqRouteChannelVolume(s32 sfxId, f32 volume);
void sfxSetChannelParam(s32 arg0, s32 arg1, u8 arg2);
f32 sfxGetChannelVolume(s32 arg0);
void sfxSetChannelTempo(s32 sfxId, f32 scale);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 sfxCalcDistanceVolumePan(f32 x, f32 y, f32 z, u8 volume, u8 range, f32 directionality);
f32 sfxUpdateDistanceVolumeAndPan(f32 x, f32 y, f32 z, u8 volume, u8 range, f32 directionality);


typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 facing;
    s16 radius;
    u8 reverb;
    u8 sfxId;
    u8 enterSfx;
    u8 extraSfx;
} AmbientEmitter;


typedef struct {
    s16 sfxId;
    u8 volume;
    u8 range;
    f32 directionality;
    f32 pitch;
} AmbientAudioParam;
extern AmbientAudioParam D_global_asm_80745B28[15];
extern MapAudioEntry D_global_asm_80745BDC[230];
extern AmbientEmitter D_global_asm_80745F74[7];
extern AmbientEmitter D_global_asm_80745FD8[4];
extern AmbientEmitter D_global_asm_80746010[3];
extern AmbientEmitter D_global_asm_8074603C[4];
extern AmbientEmitter D_global_asm_80746074[4];
extern AmbientEmitter D_global_asm_807460AC[4];
extern AmbientEmitter D_global_asm_807460E4[10];
extern AmbientEmitter D_global_asm_80746170[8];
extern AmbientEmitter D_global_asm_807461E0[7];
extern AmbientEmitter D_global_asm_80746244[4];
extern AmbientEmitter D_global_asm_8074627C[3];
extern u8 sSfxVoiceDefaults[69][2];


extern SchedStruct D_global_asm_80767A40;

extern ALBank *D_global_asm_8076D1F8;

extern ALBank *D_global_asm_8076D1FC;

extern PlayerState *extra_player_info_pointer;
void sfxUpdateLevelAmbient(void);
void seqUpdateUnderwaterAudio(s32 seqIndex);
void sfxSetVolumeAndPan(u8 source, f32 pitch, f32 rate);
void sfxSetChannelPriority(u8 source, u8 volume);
void sfxPlayActorSound(Actor *actor, s16 sfxId, u8 range, u8 exclusive, u8 slot, u8 volume, f32 pitch, s8 node);
u8 sfxSlotAllocateActor(Actor *actor, s16 sfxId, u8 range, u8 exclusive, u8 volume, f32 pitch, s8 node);
u8 sfxSlotAllocateSource(s16 modelSlot, s16 sfxId, u8 range, u8 exclusive, u8 volume, f32 pitch, s8 node);
void sfxStopSlotSound(Actor *actor, u8 slot);
void sfxSlotFreeSource(s16 source);



extern u8 D_global_asm_80750190;
void audioResetAll(void);


extern ModelSlot *D_global_asm_807F6000;


extern u8 cc_number_of_players;
#define RAND_UNIT() ((u32)randomLcgNext() / 4294967295.0)

void sfxUpdateSourceGroups(void) {
    static f32 sFramePitch;
    u8 slotIdx;
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 dist[22];
    f32 nearest[2];
    f32 factor;
    f32 volume;
    u8 i;
    u8 fxFlags;
    s16 fxLevel;
    Actor *actor;
    CamState *camState;
    s16 j;
    s16 pan;
    Actor *camActor;
    s32 slot;
    s16 animFrame;
    f32 animSpeed;
    u8 animFlags;
    s32 pad;

    actor = NULL;
    if (extra_player_info_pointer != NULL) {}  // FAKE: dead test keeps &extra_player_info_pointer out of a register so the store/reload after the loop stays split
    for (i = 0; i < 22; i++) {
        if (D_global_asm_80770710[i] == 0x88) {
            D_global_asm_80770DE8 = 0.0f;
            D_global_asm_80770DEC = 0.0f;
            D_global_asm_80770DF0 = 0.0f;
            D_global_asm_80770DF4 = 0.0f;
            fxFlags = 0;
            for (j = D_global_asm_80770740[i] - 1; j >= 0; j--) {
                slot = hashTableLookup(D_global_asm_807705F8[D_global_asm_807707A0[i][j]]);
                sfxUpdateDistanceVolumeAndPan(D_global_asm_807F6000[slot].x, D_global_asm_807F6000[slot].y, D_global_asm_807F6000[slot].z, 0xFF, 0x50, 0.5f);
                dist[j] = D_global_asm_80770DE4;
                sfxSlotFreeSource(D_global_asm_807707A0[i][j]);
                D_global_asm_807F6000[slot].csState->sfxSources[1] = -1;
            }
            if (D_global_asm_80770DE8 > 32767.0f) {
                D_global_asm_80770DE8 = 32767.0f;
            }
            if (D_global_asm_80770DEC > 32767.0f) {
                D_global_asm_80770DEC = 32767.0f;
            }
            volume = D_global_asm_80770DE8 + D_global_asm_80770DEC;
            if (D_global_asm_80770DEC < D_global_asm_80770DE8) {
                if (D_global_asm_80770DE8 > 0.0f) {
                    D_global_asm_80770DDC = 127.0 - ((D_global_asm_80770DEC * 63.5) / D_global_asm_80770DE8);
                } else {
                    D_global_asm_80770DDC = 0.0f;
                }
            } else if (D_global_asm_80770DEC > 0.0f) {
                D_global_asm_80770DDC = (D_global_asm_80770DE8 * 63.5) / D_global_asm_80770DEC;
            } else {
                D_global_asm_80770DDC = 0.0f;
            }
            if (volume > 32767.0f) {
                volume = 32767.0f;
            }
            if (volume < 0.0f) {
                volume = 0.0f;
            }
            if (D_global_asm_80770DF0 < D_global_asm_80770DF4) {
                fxFlags = 0x80;
            }
            playSound(0x88, volume, D_global_asm_80770DDC, 1.0f, 5, fxFlags);
        } else {
            if (D_global_asm_80745848[i] != 0) {
                if (D_global_asm_80770710[i] == 0) {
                    if (D_global_asm_807706E0[i] != 0) {
                        D_global_asm_807706E0[i]--;
                    } else {
                        func_global_asm_80737924(D_global_asm_80745848[i]);
                        D_global_asm_80770770[i] = 0;
                        D_global_asm_807706E0[i] = 10;
                    }
                }
            } else if (D_global_asm_80770710[i] != 0) {
                if (D_global_asm_80770710[i] == 0x128 || D_global_asm_80770710[i] == 0x306) {
                    if (D_global_asm_80770CC8[i] == 0) {
                        func_global_asm_80737638(D_global_asm_8076D1F8, D_global_asm_80770710[i], 0, 0x3F, D_global_asm_80770C18[i], 0, &D_global_asm_80745848[i]);
                        D_global_asm_80770CC8[i] = 1;
                    } else {
                        slotIdx = D_global_asm_807707A0[i][0];
                        sfxStopSlotSound(D_global_asm_807705A0[slotIdx], 0);
                    }
                } else if (D_global_asm_80770710[i] < 0x800) {
                    func_global_asm_80737638(D_global_asm_8076D1F8, D_global_asm_80770710[i], 0, 0x3F, D_global_asm_80770C18[i], 0, &D_global_asm_80745848[i]);
                } else {
                    func_global_asm_80737638(D_global_asm_8076D1FC, D_global_asm_80770710[i] - 0x7FF, 0, 0x3F, D_global_asm_80770C18[i], 0, &D_global_asm_80745848[i]);
                }
            }
            if (D_global_asm_80745848[i] != 0) {
                if (D_global_asm_807707A0[i][0] != -1 && (D_global_asm_807705A0[D_global_asm_807707A0[i][0]] != NULL || D_global_asm_807705F8[D_global_asm_807707A0[i][0]] != -1)) {
                    D_global_asm_80770DE8 = 0.0f;
                    D_global_asm_80770DEC = 0.0f;
                    if (D_global_asm_80770710[i] >= 0xFD && D_global_asm_80770710[i] < 0x142) {
                        factor = sSfxVoiceDefaults[D_global_asm_80770710[i] - 0xFD][1];
                    } else {
                        factor = 0.3f;
                    }
                    fxLevel = 0;
                    j = 0;
                    if (D_global_asm_80770740[i] > 0) {
                        do {
                            if (D_global_asm_807705F8[D_global_asm_807707A0[i][0]] != -1) {
                                actor = NULL;
                                if (D_global_asm_80770710[i] == 0x12B) {
                                    slot = hashTableLookup(D_global_asm_807705F8[D_global_asm_807707A0[i][j]]);
                                    sfxUpdateDistanceVolumeAndPan(D_global_asm_807F6000[slot].x, D_global_asm_807F6000[slot].y + 320.0f, D_global_asm_807F6000[slot].z, 0xFF, D_global_asm_80770788[D_global_asm_807707A0[i][j]], factor);
                                } else if (D_global_asm_80770CF8[i] > 0) {
                                    modelSlotGetNodePos(D_global_asm_807705F8[D_global_asm_807707A0[i][j]], 1, D_global_asm_80770CF8[i], &posX, &posY, &posZ);
                                    sfxUpdateDistanceVolumeAndPan(posX, posY, posZ, 0xFF, D_global_asm_80770788[D_global_asm_807707A0[i][j]], factor);
                                } else if (D_global_asm_80770CF8[i] < 0) {
                                    D_global_asm_80770DE8 = 32767.0f;
                                    D_global_asm_80770DEC = 32767.0f;
                                    D_global_asm_80770DF0 = 32767.0f;
                                    D_global_asm_80770DF4 = 32767.0f;
                                } else {
                                    slot = hashTableLookup(D_global_asm_807705F8[D_global_asm_807707A0[i][j]]);
                                    sfxUpdateDistanceVolumeAndPan(D_global_asm_807F6000[slot].x, D_global_asm_807F6000[slot].y, D_global_asm_807F6000[slot].z, 0xFF, D_global_asm_80770788[D_global_asm_807707A0[i][j]], factor);
                                }
                            } else {
                                actor = D_global_asm_807705A0[D_global_asm_807707A0[i][j]];
                                if (D_global_asm_80770CF8[i] > 0) {
                                    getBonePosition(actor, D_global_asm_80770CF8[i], &posX, &posY, &posZ);
                                    sfxUpdateDistanceVolumeAndPan(posX, posY, posZ, 0xFF, D_global_asm_80770788[D_global_asm_807707A0[i][j]], factor);
                                } else if (D_global_asm_80770CF8[i] < 0) {
                                    D_global_asm_80770DE8 = 32767.0f;
                                    D_global_asm_80770DEC = 32767.0f;
                                    D_global_asm_80770DF0 = 32767.0f;
                                    D_global_asm_80770DF4 = 32767.0f;
                                } else if (D_global_asm_80770710[i] == 0x139 && D_global_asm_807706F8[i] != 0) {
                                    posY = actor->y;
                                    posX = actor->x;
                                    posZ = actor->z;
                                    sfxUpdateDistanceVolumeAndPan(posX, posY, posZ, 0xFF, D_global_asm_80770788[D_global_asm_807707A0[i][j]], factor);
                                    posX = (mathCosF(actor->yaw) * 300.0) + actor->x;
                                    posZ = actor->z - (mathSinF(actor->yaw) * 300.0);
                                    sfxUpdateDistanceVolumeAndPan(posX, posY, posZ, 0xFF, D_global_asm_80770788[D_global_asm_807707A0[i][j]], factor);
                                    posX = actor->x - (mathCosF(actor->yaw) * 300.0);
                                    posZ = (mathSinF(actor->yaw) * 300.0) + actor->z;
                                    sfxUpdateDistanceVolumeAndPan(posX, posY, posZ, 0xFF, D_global_asm_80770788[D_global_asm_807707A0[i][j]], factor);
                                } else {
                                    sfxUpdateDistanceVolumeAndPan(actor->x, actor->y, actor->z, 0xFF, D_global_asm_80770788[D_global_asm_807707A0[i][j]], factor);
                                }
                            }
                            dist[j++] = D_global_asm_80770DE4;
                        } while (j < D_global_asm_80770740[i]);
                    }
                    if (D_global_asm_80770DE8 > 32767.0f) {
                        D_global_asm_80770DE8 = 32767.0f;
                    }
                    if (D_global_asm_80770DEC > 32767.0f) {
                        D_global_asm_80770DEC = 32767.0f;
                    }
                    volume = D_global_asm_80770DE8 + D_global_asm_80770DEC;
                    if (D_global_asm_80770DEC < D_global_asm_80770DE8) {
                        if (D_global_asm_80770DE8 > 0.0f) {
                            D_global_asm_80770DDC = 127.0 - ((D_global_asm_80770DEC * 63.5) / D_global_asm_80770DE8);
                        } else {
                            D_global_asm_80770DDC = 0.0f;
                        }
                    } else if (D_global_asm_80770DEC > 0.0f) {
                        D_global_asm_80770DDC = (D_global_asm_80770DE8 * 63.5) / D_global_asm_80770DEC;
                    } else {
                        D_global_asm_80770DDC = 0.0f;
                    }
                    if (volume > 32767.0f) {
                        volume = 32767.0f;
                    }
                    if (volume < 0.0f) {
                        volume = 0.0f;
                    }
                    volume *= D_global_asm_80770CE0[i] / 255.0;
                    if ((global_properties_bitfield & 2) || !(global_properties_bitfield & 0x10)) {
                        volume = 0.0f;
                    } else {
                        switch (D_global_asm_80770710[i]) {
                        case 0x12F:
                            volume *= D_global_asm_80770BC0[i] / 9.0;
                            fxLevel = D_global_asm_80770BC0[i] * 1.3;
                            break;
                        case 0x12B:
                            modelAnimEntryGetState(slot, 1, &animFrame, &animSpeed, &animFlags);
                            factor = sinApprox((animFrame / 27.0) * 3.1415927410125732);
                            volume *= factor;
                            D_global_asm_80770B68[i] = factor;
                            D_global_asm_80770C18[i] = (factor * 0.4) + 0.8;
                            break;
                        case 0x113:
                            if (D_global_asm_80770B68[i] == 0.0f) {
                                volume = 0.0f;
                            } else {
                                D_global_asm_80770C18[i] = D_global_asm_80770B68[i];
                            }
                            break;
                        case 0x111:
                            D_global_asm_80770BC0[i] += 1.0f;
                            if (D_global_asm_80770BC0[i] > 30.0f) {
                                D_global_asm_80770C18[i] = 1.0 - ((D_global_asm_80770BC0[i] - 30.0) / 30.0);
                            }
                            if (D_global_asm_80770BC0[i] == 40.0f) {
                                sfxSlotFreeSource(D_global_asm_807707A0[i][0]);
                                D_global_asm_807F6000[slot].csState->sfxSources[0] = -1;
                            }
                            break;
                        case 0x11F:
                            if (D_global_asm_807706F8[i] != 0) {
                                factor = sinApprox(D_global_asm_80770BC0[i] * 0.027925);
                                D_global_asm_80770C18[i] = (sinApprox((D_global_asm_80770BC0[i] * 0.261799) - 1.570795) * 0.1) + (0.2 * factor) + 0.6;
                                D_global_asm_80770BC0[i] += 1.0f;
                                if (D_global_asm_80770788[D_global_asm_807707A0[i][0]] == 0) {
                                    D_global_asm_80770DDC = 63.0f;
                                    D_global_asm_80770DF4 = 100.0f;
                                    D_global_asm_80770DF0 = 0.0f;
                                }
                            } else {
                                factor = sinApprox(D_global_asm_80770BC0[i] * 0.027925);
                                D_global_asm_80770C18[i] = (sinApprox((D_global_asm_80770BC0[i] * 0.261799) - 1.570795) * 0.1) + (0.5 * factor) + 0.6;
                                D_global_asm_80770B68[i] = 1.0 - ((D_global_asm_80770BC0[i] - 90.0) / 20.0);
                                D_global_asm_80770B68[i] = (D_global_asm_80770B68[i] > 1.0f) ? 1.0f : D_global_asm_80770B68[i];
                                D_global_asm_80770B68[i] = (D_global_asm_80770B68[i] < 0.0f) ? 0.0f : D_global_asm_80770B68[i];
                                volume *= D_global_asm_80770B68[i];
                                D_global_asm_80770B68[i] = D_global_asm_80770BC0[i] / 20.0f;
                                D_global_asm_80770B68[i] = (D_global_asm_80770B68[i] < 1.0f) ? D_global_asm_80770B68[i] : 1.0f;
                                volume *= D_global_asm_80770B68[i];
                                D_global_asm_80770BC0[i] += 1.0f;
                                D_global_asm_80770C18[i] = (D_global_asm_80770C18[i] > 0.2) ? D_global_asm_80770C18[i] : 0.2;
                                if (D_global_asm_80770BC0[i] == 110.0f) {
                                    if (D_global_asm_807705F8[D_global_asm_807707A0[i][0]] != -1) {
                                        sfxSlotFreeSource(D_global_asm_807707A0[i][0]);
                                        D_global_asm_807F6000[slot].csState->sfxSources[0] = -1;
                                    } else {
                                        sfxStopSlotSound(actor, 0);
                                        sfxStopChannel(0x3B, 0);
                                    }
                                }
                            }
                            break;
                        case 0x131:
                            if (actor->actorType == ACTOR_ARMYDILLO) {
                                D_global_asm_80770770[i] = 8;
                                D_global_asm_80770C18[i] = (actor->soundTimer / 80.0) + 1.0;
                                volume *= 1.0f / D_global_asm_80770C18[i];
                            } else {
                                D_global_asm_80770B68[i] = 0.0f;
                                D_global_asm_80770C18[i] = 200.0f;
                                for (j = 0; j < D_global_asm_80770740[i]; j++) {
                                    if (D_global_asm_807705A0[D_global_asm_807707A0[i][j]]->soundTimer < D_global_asm_80770C18[i]) {
                                        D_global_asm_80770C18[i] = D_global_asm_807705A0[D_global_asm_807707A0[i][j]]->soundTimer;
                                        D_global_asm_80770B68[i] = j;
                                    }
                                }
                                j = D_global_asm_80770B68[i];
                                D_global_asm_80770C18[i] = 2.0 - (((D_global_asm_807705A0[D_global_asm_807707A0[i][j]]->soundTimer - 120) > 0 ? (D_global_asm_807705A0[D_global_asm_807707A0[i][j]]->soundTimer - 120) : -(D_global_asm_807705A0[D_global_asm_807707A0[i][j]]->soundTimer - 120)) / 120.0);
                                D_global_asm_80770C18[i] = (D_global_asm_80770C18[i] > 0.2) ? D_global_asm_80770C18[i] : 0.2;
                                D_global_asm_80770B68[i] = D_global_asm_807705A0[D_global_asm_807707A0[i][j]]->soundVolume / 20.0;
                                D_global_asm_80770B68[i] = (D_global_asm_80770B68[i] < 1.0f) ? D_global_asm_80770B68[i] : 1.0f;
                                D_global_asm_80770B68[i] = (D_global_asm_80770B68[i] > 0.0f) ? D_global_asm_80770B68[i] : 0.0f;
                                volume *= D_global_asm_80770B68[i];
                            }
                            break;
                        case 0x10E:
                            if (actor->actorType == 0x139) {
                                if (D_global_asm_80770BC0[i]-- <= 0.0f) {
                                    D_global_asm_80770BC0[i] = (RAND_UNIT() * 2) + 2.0;
                                    D_global_asm_80770B68[i] = ((0.925 + (0.15 * RAND_UNIT())) - D_global_asm_80770C18[i]) / D_global_asm_80770BC0[i];
                                }
                                volume *= 0.5;
                                break;
                            }
                            if (actor->actorType == ACTOR_PLAYER_DONKEY) {
                                if (D_global_asm_80770BC0[i]-- <= 0.0f) {
                                    D_global_asm_80770BC0[i] = (RAND_UNIT() * 2) + 2.0;
                                    D_global_asm_80770B68[i] = ((1.2 + (0.15 * RAND_UNIT())) - D_global_asm_80770C18[i]) / D_global_asm_80770BC0[i];
                                }
                                fxLevel = 0xE;
                                volume *= 0.9;
                                break;
                            }
                            /* fallthrough */
                        case 0x108:
                        case 0x10F:
                            if (D_global_asm_80770BC0[i]-- <= 0.0f) {
                                if (D_global_asm_80770710[i] == 0x108) {
                                    switch (actor->health) { // NUMERIC: actor hit points
                                        case 3:
                                            D_global_asm_80770BC0[i] = (RAND_UNIT() * 2) + 3.0f;
                                            D_global_asm_80770B68[i] = ((0.95 + (0.1 * RAND_UNIT())) - D_global_asm_80770C18[i]) / D_global_asm_80770BC0[i];
                                            break;
                                        case 2:
                                            D_global_asm_80770BC0[i] = (RAND_UNIT() * 2.0f) + 2.0f;
                                            D_global_asm_80770B68[i] = ((0.85 + (0.5 * RAND_UNIT())) - D_global_asm_80770C18[i]) / D_global_asm_80770BC0[i];
                                            break;
                                        case 0:
                                        case 1:
                                            D_global_asm_80770BC0[i] = (RAND_UNIT() * 1.0f) + 2.0;
                                            D_global_asm_80770B68[i] = ((0.9 + (0.5 * RAND_UNIT())) - D_global_asm_80770C18[i]) / D_global_asm_80770BC0[i];
                                            break;
                                    }
                                } else {
                                    D_global_asm_80770BC0[i] = (RAND_UNIT() * 2.0f) + 2.0f;
                                    D_global_asm_80770B68[i] = (((D_global_asm_80770C70[i] - 0.075) + (0.15 * RAND_UNIT())) - D_global_asm_80770C18[i]) / D_global_asm_80770BC0[i];
                                }
                            }
                            D_global_asm_80770C18[i] += D_global_asm_80770B68[i];
                            if (D_global_asm_80770740[i] >= 2) {
                                nearest[0] = 10000.0f;
                                nearest[1] = 10000.0f;
                                for (j = 0; j < D_global_asm_80770740[i]; j++) {
                                    if (dist[j] < nearest[0]) {
                                        nearest[1] = nearest[0];
                                        nearest[0] = dist[j];
                                    } else if (dist[j] < nearest[1]) {
                                        nearest[1] = dist[j];
                                    }
                                }
                                fxLevel = 14.0 - ((nearest[1] - nearest[0]) / 20.0);
                                if (fxLevel < 0) {
                                    fxLevel = 0;
                                }
                                D_global_asm_80770DDC = ((D_global_asm_80770DDC - 63.5) * (1.0 + (fxLevel / 15.0))) + 63.5;
                                if (D_global_asm_80770DDC > 127.0f) {
                                    D_global_asm_80770DDC = 127.0f;
                                }
                                if (D_global_asm_80770DDC < 0.0f) {
                                    D_global_asm_80770DDC = 0.0f;
                                }
                            }
                            if (fxLevel != D_global_asm_80770770[i]) {
                                D_global_asm_80770770[i] = fxLevel;
                            }
                            break;
                        case 0x104:
                            if (D_global_asm_80770BC0[i] < 30.0f) {
                                D_global_asm_80770BC0[i] += 1.0f;
                                D_global_asm_80770C18[i] *= 1.02;
                            }
                            break;
                        case 0x118:
                            if (actor->actorType != 0x139) {
                                if (D_global_asm_80770BC0[i]++ >= 2.0f) {
                                    D_global_asm_80770BC0[i] = randomLcgNext();
                                    if (D_global_asm_80770DF0 < D_global_asm_80770DF4) {
                                        fxFlags |= 0x80;
                                    }
                                    playSound((randomLcgNext() & 3) + 0x90, volume, D_global_asm_80770DDC, 1.0f, 0x1E, fxFlags);
                                    D_global_asm_80770BC0[i] = 0.0f;
                                }
                            }
                            D_global_asm_80770C18[i] *= 0.99;
                            break;
                        case 0x219:
                            if (D_global_asm_80770BC0[i]-- <= 0.0f) {
                                D_global_asm_80770BC0[i] = (RAND_UNIT() * 6.0f) + 2.0;
                                D_global_asm_80770B68[i] = ((0.84089 + (0.21857 * RAND_UNIT())) - D_global_asm_80770C18[i]) / D_global_asm_80770BC0[i];
                            }
                            D_global_asm_80770C18[i] += D_global_asm_80770B68[i];
                            break;
                        case 0x132:
                            if (D_global_asm_80770BC0[i]-- <= 0.0f) {
                                D_global_asm_80770BC0[i] = (RAND_UNIT() * 6.0f) + 2.0;
                                D_global_asm_80770B68[i] = ((0.8 + (0.2 * RAND_UNIT())) - D_global_asm_80770C18[i]) / D_global_asm_80770BC0[i];
                            }
                            D_global_asm_80770C18[i] += D_global_asm_80770B68[i];
                            break;
                        case 0x116:
                            if (D_global_asm_80770BC0[i] > 0.0f) {
                                D_global_asm_80770C18[i] += (D_global_asm_80770B68[i] - D_global_asm_80770C18[i]) / D_global_asm_80770BC0[i]--;
                            }
                            D_global_asm_80770DE8 = (D_global_asm_80770C18[i] - 0.2) * 2.0;
                            if (D_global_asm_80770DE8 > 1.0) {
                                D_global_asm_80770DE8 = 1.0f;
                            }
                            if (D_global_asm_80770DE8 < 0.0f) {
                                D_global_asm_80770DE8 = 0.0f;
                            }
                            volume *= D_global_asm_80770DE8;
                            break;
                        case 0x107:
                        case 0x12E:
                            if (D_global_asm_80770BC0[i] > 0.0f) {
                                D_global_asm_80770C18[i] += (D_global_asm_80770B68[i] - D_global_asm_80770C18[i]) / D_global_asm_80770BC0[i]--;
                            }
                            volume *= actor->soundVolume;
                            break;
                        case 0x115:
                            if (D_global_asm_80770BC0[i] > 0.0f) {
                                D_global_asm_80770C18[i] += (D_global_asm_80770B68[i] - D_global_asm_80770C18[i]) / D_global_asm_80770BC0[i]--;
                            }
                            D_global_asm_80770DE8 = 1.0 - ((D_global_asm_80770C18[i] - 1.0) * 0.9);
                            if (D_global_asm_80770DE8 > 1.0) {
                                D_global_asm_80770DE8 = 1.0f;
                            }
                            if (D_global_asm_80770DE8 < 0.0f) {
                                D_global_asm_80770DE8 = 0.0f;
                            }
                            volume *= D_global_asm_80770DE8;
                            break;
                        case 0x12D:
                            if (D_global_asm_80770BC0[i] > 0.0f) {
                                D_global_asm_80770C18[i] += (D_global_asm_80770B68[i] - D_global_asm_80770C18[i]) / D_global_asm_80770BC0[i]--;
                            }
                            D_global_asm_80770DE8 = 1.0 - ((D_global_asm_80770C18[i] - 1.0f) * 0.9);
                            if (D_global_asm_80770DE8 > 1.0) {
                                D_global_asm_80770DE8 = 1.0f;
                            }
                            if (D_global_asm_80770DE8 < 0.0f) {
                                D_global_asm_80770DE8 = 0.0f;
                            }
                            volume *= D_global_asm_80770DE8;
                            break;
                        case 0x12C:
                            volume *= D_global_asm_80770B68[i];
                            break;
                        case 0x122:
                            D_global_asm_80770590 = actor->speedXZ / 600.0;
                            D_global_asm_80770590 = (D_global_asm_80770590 > 0.8) ? 0.8 : D_global_asm_80770590;
                            volume *= D_global_asm_80770590;
                            break;
                        default:
                            if (D_global_asm_80770BC0[i] > 0.0f) {
                                D_global_asm_80770C18[i] += (D_global_asm_80770B68[i] - D_global_asm_80770C18[i]) / D_global_asm_80770BC0[i]--;
                            }
                            break;
                        }
                    }
                    switch (D_global_asm_80770710[i]) {
                    case 0x119:
                        sFramePitch = 1.0f;
                        volume = D_global_asm_80770C18[i] * 32767.0f;
                        D_global_asm_80770DDC = 63.0f;
                        break;
                    case 0xFD:
                    case 0x108:
                    case 0x10E:
                        if (actor->actorType == 0x139) {
                            if (D_global_asm_80770DE4 < D_global_asm_80770688[i]) {
                                factor = D_global_asm_80770688[i] - D_global_asm_80770DE4;
                            } else {
                                factor = -(D_global_asm_80770688[i] - D_global_asm_80770DE4);
                            }
                            if (factor < 20.0f) {
                                sFramePitch = ((D_global_asm_80770688[i] - D_global_asm_80770DE4) / 30.0) + 1.0;
                                if (sFramePitch > 1.18) {
                                    sFramePitch = 1.18f;
                                }
                                if (sFramePitch < 0.85) {
                                    sFramePitch = 0.85f;
                                }
                                sFramePitch = D_global_asm_80770C18[i] * (sFramePitch * sFramePitch);
                            } else {
                                sFramePitch = D_global_asm_80770C18[i];
                            }
                            D_global_asm_80770688[i] = D_global_asm_80770DE4;
                            break;
                        }
                        /* fallthrough */
                    case 0x13F:
                    case 0x140:
                    case 0x141:
                        sFramePitch = ((D_global_asm_80770688[i] - D_global_asm_80770DE4) / 900.0) + 1.0;
                        if (sFramePitch > 1.18) {
                            sFramePitch = 1.0f;
                        }
                        if (sFramePitch < 0.85) {
                            sFramePitch = 1.0f;
                        }
                        D_global_asm_80770688[i] = D_global_asm_80770DE4;
                        sFramePitch = D_global_asm_80770C18[i] * (sFramePitch * sFramePitch);
                        break;
                    case 0x107:
                    case 0x10F:
                    case 0x114:
                    case 0x12E:
                    case 0x130:
                        if (D_global_asm_80770DE4 < D_global_asm_80770688[i]) {
                            factor = D_global_asm_80770688[i] - D_global_asm_80770DE4;
                        } else {
                            factor = -(D_global_asm_80770688[i] - D_global_asm_80770DE4);
                        }
                        if (factor < 20.0f) {
                            sFramePitch = ((D_global_asm_80770688[i] - D_global_asm_80770DE4) / 100.0) + 1.0;
                            if (sFramePitch > 1.18) {
                                sFramePitch = 1.18f;
                            }
                            if (sFramePitch < 0.85) {
                                sFramePitch = 0.85f;
                            }
                            D_global_asm_80770688[i] = D_global_asm_80770DE4;
                            sFramePitch = D_global_asm_80770C18[i] * (sFramePitch * sFramePitch);
                            break;
                        }
                        D_global_asm_80770688[i] = D_global_asm_80770DE4;
                        /* fallthrough */
                    default:
                        sFramePitch = D_global_asm_80770C18[i];
                        break;
                    }
                    if (D_global_asm_80770710[i] == 0x10D) {
                        if (current_map == MAP_ANGRY_AZTEC_RACE || current_map == MAP_CRYSTAL_CAVES_RACE) {
                            D_global_asm_80770590 = actor->speedXZ / 600.0;
                            D_global_asm_80770590 = (D_global_asm_80770590 > 0.8) ? 0.8 : D_global_asm_80770590;
                            volume *= D_global_asm_80770590;
                            if ((actor->y - actor->floorY) > 5.0f) {
                                volume = 0.0f;
                            }
                            D_global_asm_80770594 = actor->speedXZ;
                            sFramePitch = (actor->speedXZ / 550.0f) + 0.5;
                        } else {
                            if (D_global_asm_80770594 != actor->speedXZ) {
                                sFramePitch = (D_global_asm_80770594 * 32767.0f) / 200.0f;
                                D_global_asm_80770590 = D_global_asm_80770590 + ((sFramePitch - D_global_asm_80770590) * 0.3);
                            } else if (D_global_asm_80770590 > 5000.0f) {
                                D_global_asm_80770590 = ((D_global_asm_80770590 - 350.0f) < 5000.0f) ? 5000.0f : (D_global_asm_80770590 - 350.0f);
                            } else if (D_global_asm_80770590 < 5000.0f) {
                                D_global_asm_80770590 = ((D_global_asm_80770590 + 350.0f) > 5000.0f) ? 5000.0f : (D_global_asm_80770590 + 350.0f);
                            }
                            volume *= D_global_asm_80770590 / 32767.0;
                            if ((actor->y - actor->floorY) > 5.0f) {
                                volume = 0.0f;
                            }
                            D_global_asm_80770594 = actor->speedXZ;
                            sFramePitch = (actor->speedXZ / 150.0f) + 0.5;
                            sFramePitch *= D_global_asm_80770C18[i];
                        }
                    }
                    if (actor != NULL) {
                        if (actor->soundAnimId != 0 && D_global_asm_80770710[i] != 0x131 && actor->sub4->model->animId != actor->soundAnimId) {
                            sfxStopSlotSound(actor, 0);
                        }
                    }
                    if (volume > 32767.0f) {
                        volume = 32767.0f;
                    }
                    if (D_global_asm_80745838 != 0) {
                        switch (D_global_asm_80770710[i]) {
                            case 0x101:
                            case 0x126:
                                sFramePitch *= 0.9;
                                volume = ((volume * 2) > 32767.0f) ? 32767.0f : (volume * 2);
                                break;
                        }
                    }
                    if (fxLevel != 0) {
                        fxFlags = fxLevel * 8;
                    } else {
                        fxFlags = 0;
                    }
                    if (D_global_asm_80770DF0 < D_global_asm_80770DF4) {
                        fxFlags |= 0x80;
                    }
                    if (sFramePitch < 0.17) {
                        sFramePitch = 0.17f;
                    }
                    n_alSndpPostEvent(D_global_asm_80745848[i], SNDP_EVT_FX_MIX, fxFlags);
                    if (volume != D_global_asm_80770D10[i]) {
                        if (D_global_asm_80770D10[i] != -1) {
                            if (D_global_asm_80770D10[i] < volume) {
                                if ((D_global_asm_80770D10[i] + 8000) < volume) {
                                    volume = D_global_asm_80770D10[i] + 8000;
                                }
                            } else if (volume < (D_global_asm_80770D10[i] - 8000)) {
                                volume = D_global_asm_80770D10[i] - 8000;
                            }
                        }
                        D_global_asm_80770D10[i] = volume;
                        n_alSndpPostEvent(D_global_asm_80745848[i], SNDP_EVT_VOL, volume);
                    }
                    pan = D_global_asm_80770DDC;
                    if (pan != D_global_asm_80770D40[i]) {
                        if (D_global_asm_80770D40[i] != -1) {
                            if (D_global_asm_80770D40[i] < pan) {
                                if ((D_global_asm_80770D40[i] + 8) < pan) {
                                    pan = D_global_asm_80770D40[i] + 8;
                                }
                            } else if (pan < (D_global_asm_80770D40[i] - 8)) {
                                pan = D_global_asm_80770D40[i] - 8;
                            }
                        }
                        D_global_asm_80770D40[i] = pan;
                        n_alSndpPostEvent(D_global_asm_80745848[i], SNDP_EVT_PAN, pan);
                    }
                    if (sFramePitch != D_global_asm_80770D70[i]) {
                        D_global_asm_80770D70[i] = sFramePitch;
                        n_alSndpPostEvent(D_global_asm_80745848[i], SNDP_EVT_PITCH, *(s32 *)&sFramePitch);  // ORIG: the target passes the static's raw bits by an integer reload (lw a2,0x148(a2) at 0x5f98) although the value is already in $f4 (lwc1 at 0x5f74, swc1 $f4 at 0x5f90); an s32 value argument would emit cvt.w.s, an f32 one mfc1 (Q0026)
                    }
                }
            }
        }
    }

    extra_player_info_pointer = character_change_array->actor->customState;
    camActor = extra_player_info_pointer->camActor;
    camState = camActor->customState;
    if (camState->hasWater != 0 && character_change_array->camY < (camState->waterY + 3.0f) && D_global_asm_80745838 == 0 && cc_number_of_players < 2) {
        D_global_asm_80745838 = 1;
        seqUpdateUnderwaterAudio(0);
        seqUpdateUnderwaterAudio(1);
    }
    if ((camState->hasWater == 0 || (camState->waterY + 3.0f) < character_change_array->camY) && D_global_asm_80745838 == 1) {
        D_global_asm_80745838 = 0;
        seqUpdateUnderwaterAudio(0);
        seqUpdateUnderwaterAudio(1);
    }
}
s16 playSoundAtActorPosition(Actor *actor, s16 sfxId, u8 volume, s16 pitch, u8 spread);
void playSoundAtProp(s16 modelSlot, s16 sfxId, u8 volume, u8 pitch, u8 spread, u8 range, f32 directionality);
void sfxPlayFromActorDirect(Actor *actor, s16 sfxId, u8 volume, f32 pitch, u8 spread, u8 range);


extern u8 cc_number_of_players;
s16 playSoundAtPosition(f32 x, f32 y, f32 z, s16 sfxId, u8 volume, s16 pitch, u8 spread, u8 range, f32 directionality, u8 fx);
void sfxPlayWithRandomPan(s16 sfxId, u8 volume, u8 pitchByte, u8 spread, u8 behind);
s16 playSound(s16 sfxId, s32 volume, f32 pan, f32 pitch, u8 spread, u8 fx);
void sfxPlayAtPosition(f32 x, f32 y, f32 z, s16 sfxId, u8 volume, f32 pitch, u8 spread, u8 range);


extern u8 cc_player_index;
void sfxPlayAtPositionForPlayer(f32 x, f32 y, f32 z, s16 sfxId, u8 volume, u8 pitchByte, u8 spread, u8 range, f32 directionality);


extern s32 sSeqRomOffsets[];

extern void *gSeqBuffers[];

extern ALCSeq gSeqCSeqs[];
void seqLoadAndPlay(s32 seqIndex, u8 seqId, f32 volume);
void seqUpdateVolume(s32 seqIndex);
void seqSetChannelVolumeScale(s32 seqIndex, f32 scale);
void seqUpdateVolumeFades(void);
void seqSetTargetVolume(s32 seqIndex, f32 targetVolume);
void seqSetVolumeInstant(s32 seqIndex, f32 volume);
void seqPlayWithDefaultVolume(s32 seqIndex, u8 seqId);
void seqLoadAndPlayWithReverb(s32 seqIndex, u8 seqId, f32 volume);

#endif
