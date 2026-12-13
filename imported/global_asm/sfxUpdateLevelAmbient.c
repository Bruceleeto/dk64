// sfxUpdateLevelAmbient: C from the decomp_dk64 repo (its src/global/7130_sfx.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_sfxUpdateLevelAmbient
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



void sfxUpdateLevelAmbient(void) {
    s8 nearest;
    u8 emitterCount; // FAKE: u8 width chosen for codegen: the count is a per-map constant (li s1,N at 0x1088..0x1194), never a byte load or store; its int promotion is the ucvt copy uopt colours s3 (move s3,s1 at 0x1254) as the loop bound; on the entry-pointer body (byte slot 0xe6) s32/u32 counts are text 32/33 at their best slot, u16 50, s16 67 (replaces the n bound copy of 417de3)
    u8 fxFlags;
    u8 extraSfx;
    AmbientEmitter *entry;
    s16 group;
    s16 k;
    f32 volume;
    f32 pan;
    f32 angle;
    f32 pitch;
    u32 count;
    s16 sfxId;
    s16 seq;
    AmbientEmitter *emitters;
    LevelSoundEmitter *soundEmitters;

    nearest = -1;
    fxFlags = 0;

    switch (current_map) {
    case MAP_JUNGLE_JAPES:
        emitterCount = 7;
        emitters = D_global_asm_80745F74;
        break;
    case MAP_ANGRY_AZTEC:
        emitterCount = 4;
        emitters = D_global_asm_80745FD8;
        break;
    case MAP_GLOOMY_GALLEON:
        emitterCount = 3;
        emitters = D_global_asm_80746010;
        break;
    case MAP_GLOOMY_GALLEON_RACE:
        emitterCount = 4;
        emitters = D_global_asm_8074603C;
        break;
    case MAP_FRANTIC_FACTORY:
        emitterCount = 4;
        emitters = D_global_asm_80746074;
        break;
    case MAP_ANGRY_AZTEC_RACE:
        emitterCount = 4;
        emitters = D_global_asm_807460AC;
        break;
    case MAP_FRANTIC_FACTORY_RACE:
        emitterCount = 10;
        emitters = D_global_asm_807460E4;
        break;
    case MAP_FUNGI_FOREST_MINECART:
        emitterCount = 7;
        emitters = D_global_asm_807461E0;
        break;
    case MAP_DK_ISLES:
        emitterCount = 4;
        emitters = D_global_asm_80746244;
        break;
    case MAP_TRAINING_GROUNDS:
        emitterCount = 3;
        emitters = D_global_asm_8074627C;
        break;
    case MAP_FUNGI_FOREST:
        emitters = D_global_asm_80746170;
        emitterCount = 8;
        if (extra_player_info_pointer->stateFlags & 0x100000) {
            sfxStopChannel(0x44, 0);
            if (sfxGetChannelVolume(0x44) < 0.1) {
                playSong(0x46, 1.0f);
            }
        } else {
            sfxStopChannel(0x46, 0);
            if (sfxGetChannelVolume(0x46) < 0.1) {
                playSong(0x44, 1.0f);
            }
        }
        break;
    default:
        emitterCount = 0;
        break;
    }

    if (emitterCount && D_global_asm_80745650 != 0 && D_global_asm_80745654 == 0) {
        D_global_asm_80770DD4 = 1000000.0f;
        volume = 0.0f;
        for (k = 0; k < emitterCount; k++) {
            f32 dx = character_change_array->camX - emitters[k].x;
            f32 dz = character_change_array->camZ - emitters[k].z;
            if (emitters[k].facing == -1) {
                D_global_asm_80770DE4 = sqrtf(dx * dx + dz * dz);
                if (D_global_asm_80770DE4 < emitters[k].radius - 20) {
                    playSong(emitters[k].sfxId, 1.0f);
                } else if (D_global_asm_80770DE4 > emitters[k].radius) {
                    sfxStopChannel(emitters[k].sfxId, 0);
                }
            } else {
                f32 dy = character_change_array->camY - emitters[k].y;
                D_global_asm_80770DE4 = sqrtf(dx * dx + dy * dy + dz * dz);
                if (k == 0 || D_global_asm_80770DE4 < D_global_asm_80770DD4) {
                    nearest = k;
                    D_global_asm_80770DD4 = D_global_asm_80770DE4;
                    angle = (mathAtan2(dx, dz) * 4096.0) / 6.2831854820251465 - emitters[k].facing;
                }
            }
            D_global_asm_80770DE8 = 32767.0f - (D_global_asm_80770DE4 - 50.0f) * 120.0f;
            if (D_global_asm_80770DE8 > 32767.0f) {
                D_global_asm_80770DE8 = 32767.0f;
            }
            if (D_global_asm_80770DE8 < 0.0f) {
                D_global_asm_80770DE8 = 0.0f;
            }
            volume += D_global_asm_80770DE8;
        }
        D_global_asm_80770DE4 = D_global_asm_80770DD4;
        entry = emitters;
        entry += nearest;
        if (nearest >= 0 && D_global_asm_80770DE4 < entry->radius) {
            if (entry->facing >= 0x1001) {
                D_global_asm_80770DC9 = entry->facing & 1;
            } else {
                if (angle > 2048.0f) {
                    angle -= 4096.0f;
                }
                if (angle < -2048.0f) {
                    angle += 4096.0f;
                }
                if (angle < 1024.0f && angle > -1024.0f) {
                    if (D_global_asm_80770DCB != 0) {
                        D_global_asm_80770DC9 = 1;
                    }
                } else {
                    D_global_asm_80770DCB = 1;
                    D_global_asm_80770DC9 = 0;
                    playSong(entry->enterSfx, 1.0f);
                }
            }
            if (D_global_asm_80770DC9 != 0) {
                D_global_asm_80770DC8 = entry->reverb;
            } else {
                D_global_asm_80770DC8 = 0;
            }
            D_global_asm_80770DD8[1] = entry->sfxId;
        } else {
            D_global_asm_80770DCB = 0;
        }
        if (D_global_asm_80745838 != 0) {
            volume = 0.0f;
        } else if (D_global_asm_80770DC9 != 0) {
            volume = 32767.0f;
        } else {
            if (volume > 32767.0f) {
                volume = 32767.0f;
            }
            if (volume < 500.0f) {
                volume = 0.0f;
            }
        }
        if (D_global_asm_80770DD8[1] == 0xFF) {
            entry = emitters;
            entry += nearest;
            D_global_asm_80770DD8[1] = entry->sfxId;
            D_global_asm_80770DC8 = entry->reverb;
            if (D_global_asm_80770DC9 == 0) {
                playSong(entry->enterSfx, 1.0f);
            }
        }
        if (D_global_asm_80770DC9 != 0 && D_global_asm_80770DD8[1] != 0) {
            playSong(D_global_asm_80770DD8[1], 1.0f);
        } else if (D_global_asm_80745838 != 0) {
            seqSetTargetVolume(0, 1.0f);
        } else {
            sfxStopChannel(D_global_asm_80770DD8[1], 0);
        }
        D_global_asm_80770DCA = D_global_asm_80770DC9;
        if (volume != 0.0f) {
            entry = emitters;
            entry += nearest;
            if ((extraSfx = entry->extraSfx)) {
                playSong(extraSfx, 1.0f);
            }
        }
        if (D_global_asm_80770560[2] == 0x26) {
            seqSetVolumeInstant(2, volume / 32767.0);
        }
        volume = ((volume - 28384.0f) * 100.0f) / 4383.0f;
        if (volume < 0.0f) {
            volume = 0.0f;
        }
        volume = D_global_asm_80745BDC[current_map].volume + (((255.0 - D_global_asm_80745BDC[current_map].volume) * (D_global_asm_80770DC8 / 127.0) * volume) / 255.0);
        D_global_asm_8077058C[2] = volume;
    } else {
        D_global_asm_8077058C[2] = D_global_asm_80745BDC[current_map].volume;
    }

    if (D_global_asm_80745838 != 0) {
        D_global_asm_8077058C[2] = 0xFF;
    }

    if (D_global_asm_8077058C[1] != D_global_asm_8077058C[2]) {
        pan = (D_global_asm_8077058C[2] * 0.3) / 255.0;
        volume = ((D_global_asm_8077058C[2] * 0.35) / 255.0) + 1.0;
        if (current_map == MAP_ANGRY_AZTEC_RACE) {
            if (D_global_asm_8077058C[2]) {
                seqSetVolumeInstant(0, 1.0f);
            } else {
                seqSetVolumeInstant(0, 0.6f);
            }
            alCSPSetChlPanVolume(&D_global_asm_8076BF20[0]->al, pan, volume);
        }
        for (seq = 0; seq < 4; seq++) {
            if (D_global_asm_80745658[D_global_asm_80770560[seq]] & 1) {
                alCSPSetChlPanVolume(&D_global_asm_8076BF20[seq]->al, pan, volume);
            } else {
                alCSPSetChlPanVolume(&D_global_asm_8076BF20[seq]->al, 0.0f, 1.0f);
            }
        }
        D_global_asm_8077058C[1] = D_global_asm_8077058C[2];
    }

    count = mapGetSoundEmitters(&soundEmitters);
    for (group = 0; group < 15; group++) {
        D_global_asm_80770DE8 = 0.0f;
        D_global_asm_80770DEC = 0.0f;
        D_global_asm_80770DF0 = 0.0f;
        D_global_asm_80770DF4 = 0.0f;
        if ((global_properties_bitfield & 2) || !(global_properties_bitfield & 0x10)) {
            volume = 0.0f;
        } else {
            if (group == 11 && isFlagSet(0x302, 0)) {
                volume = 0.0f;
            } else if (group == 13 && isFlagSet(0x4C, 0)) {
                volume = 0.0f;
            } else {
                if (group == 1) {
                    actorTargetEntriesUpdateSfx(1, 0xFF, 0xC8, 0.3f);
                }
                for (k = count - 1; k >= 0; k--) {
                    if (group + 1 == soundEmitters[k].group) {
                        sfxUpdateDistanceVolumeAndPan(soundEmitters[k].x, soundEmitters[k].y, soundEmitters[k].z,
                            (soundEmitters[k].volume * D_global_asm_80745B28[group].volume) / 255.0,
                            D_global_asm_80745B28[group].range, D_global_asm_80745B28[group].directionality);
                    }
                }
                volume = D_global_asm_80770DE8 + D_global_asm_80770DEC;
                if (volume > 32767.0f) {
                    volume = 32767.0f;
                }
                if (volume < 500.0f) {
                    volume = 0.0f;
                }
            }
        }
        if (D_global_asm_80745B28[group].sfxId == 0x1E) {
            volume *= 0.6;
            if ((D_global_asm_80767A40.tickCount / 12U) != D_global_asm_80770E38[group]) {
                D_global_asm_80770E38[group] = (D_global_asm_80767A40.tickCount / 12U);
                if (volume > 10.0f) {
                    func_global_asm_80737638(D_global_asm_8076D1F8, D_global_asm_80745B28[group].sfxId, volume, 0x3F, 0.4f, 0, &D_global_asm_80770DF8[group]);
                    D_global_asm_80770EB8[group] = volume + 1.0f;
                    D_global_asm_80770EF8[group] = 300.0f;
                }
            }
        }
        if (volume != D_global_asm_80770EB8[group] || D_global_asm_80770DF8[group] == 0) {
            if (volume > 10.0f) {
                if (D_global_asm_80770DF8[group] == 0) {
                    sfxId = D_global_asm_80745B28[group].sfxId;
                    if (sfxId < 0x800) {
                        func_global_asm_80737638(D_global_asm_8076D1F8, sfxId, volume, 0x3F, D_global_asm_80745B28[group].pitch, 0, &D_global_asm_80770DF8[group]);
                    } else {
                        func_global_asm_80737638(D_global_asm_8076D1FC, sfxId - 0x7FF, volume, 0x3F, D_global_asm_80745B28[group].pitch, 0, &D_global_asm_80770DF8[group]);
                    }
                    D_global_asm_80770E78[group] = 0.0f;
                    D_global_asm_80770EF8[group] = 255.0f;
                }
                if (D_global_asm_80770DF8[group] != 0) {
                    n_alSndpPostEvent(D_global_asm_80770DF8[group], SNDP_EVT_VOL, volume);
                }
                if (D_global_asm_80770DF0 < D_global_asm_80770DF4) {
                    fxFlags = 0x80;
                }
                if (D_global_asm_80770DF8[group] != 0) {
                    n_alSndpPostEvent(D_global_asm_80770DF8[group], SNDP_EVT_FX_MIX, fxFlags);
                }
            } else if (D_global_asm_80770DF8[group] != 0) {
                func_global_asm_80737924(D_global_asm_80770DF8[group]);
            }
            D_global_asm_80770EB8[group] = volume;
        }
        if (D_global_asm_80770DF8[group] != 0) {
            if (D_global_asm_80770DE8 > 32767.0f) {
                D_global_asm_80770DE8 = 32767.0f;
            }
            if (D_global_asm_80770DEC > 32767.0f) {
                D_global_asm_80770DEC = 32767.0f;
            }
            if (D_global_asm_80770DEC < D_global_asm_80770DE8) {
                if (D_global_asm_80770DE8 > 0.0f) {
                    angle = 127.0 - ((D_global_asm_80770DEC * 63.5) / D_global_asm_80770DE8);  // FAKE: angle reused for the per-group pan value (to the n_alSndpPostEvent(.., 4, angle) below); the target keeps it in angle f20 (cvt.s.d $f20 at 0x20cc/0x2100): a separate local here is 561-598 (block scope or any declaration slot), sharing pan with the seq-player block 366 (pre-existing part of 7d249b)
                } else {
                    angle = 0.0f;
                }
            } else if (D_global_asm_80770DEC > 0.0f) {
                angle = (D_global_asm_80770DE8 * 63.5) / D_global_asm_80770DEC;
            } else {
                angle = 0.0f;
            }
            if (D_global_asm_80745838 != 0) {
                pitch = D_global_asm_80745B28[group].pitch * 0.5;
            } else if (D_global_asm_80770DC9 != 0 && D_global_asm_80745B28[group].sfxId == 0x106) {
                pitch = 1.0 / ((D_global_asm_80770DD4 / 800.0) + 1.0);
            } else {
                pitch = D_global_asm_80745B28[group].pitch;
            }
            if (angle != D_global_asm_80770EF8[group]) {
                if (D_global_asm_80770EF8[group] != 255.0f) {
                    if (D_global_asm_80770EF8[group] < angle) {
                        if (D_global_asm_80770EF8[group] + 8.0f < angle) {
                            angle = D_global_asm_80770EF8[group] + 8.0f;
                        }
                    } else {
                        if (angle < D_global_asm_80770EF8[group] - 8.0f) {
                            angle = D_global_asm_80770EF8[group] - 8.0f;
                        }
                    }
                }
                n_alSndpPostEvent(D_global_asm_80770DF8[group], SNDP_EVT_PAN, angle);
                D_global_asm_80770EF8[group] = angle;
            }
            if (pitch != D_global_asm_80770E78[group]) {
                n_alSndpPostEvent(D_global_asm_80770DF8[group], SNDP_EVT_PITCH, *(s32 *)&pitch);  // ORIG: the target passes the raw bits of pitch from its home slot (swc1 $f2,0xcc(sp) at 0x218c, lw a2,0xcc(sp) at 0x2244); an f32 parameter would pass them by mfc1 with no home store (Q0026)
                D_global_asm_80770E78[group] = pitch;
            }
        }
    }

    if ((global_properties_bitfield & 2) || !(global_properties_bitfield & 0x10)) {
        D_global_asm_8077058C[0] = 0;
    }
    if (D_global_asm_8077058C[0] != 0) {
        if (D_global_asm_807457DC == 0) {
            func_global_asm_80737638(D_global_asm_8076D1F8, 0x125, 0, 0x3F, 1.0f, 0, &D_global_asm_807457DC);
        }
        if (D_global_asm_807457DC != 0) {
            n_alSndpPostEvent(D_global_asm_807457DC, SNDP_EVT_VOL, (D_global_asm_8077058C[0] * 10767.0) / 255.0);
            pitch = 1.0 - ((D_global_asm_8077058C[2] * 0.5) / 255);
            if (D_global_asm_80770DC9 & (D_global_asm_80770DD4 < 1000.0f)) {
                entry = emitters;
                entry += nearest;
                angle = mathAngleBetweenPointsRad(character_change_array->camX, character_change_array->camZ, entry->x, entry->z) - character_change_array->camYaw;
                if (angle < 0.0f) {
                    angle += 6.2831855f;
                }
                if (angle > 1.5707964f && angle < 4.71238911151886) {
                    D_global_asm_80770DD0 = 128.0f;
                } else {
                    D_global_asm_80770DD0 = 0.0f;
                }
                D_global_asm_80770DCC = (1.0f - sinApprox(angle)) * 63.5;
            } else {
                D_global_asm_80770DCC = 64.0f;
            }
            n_alSndpPostEvent(D_global_asm_807457DC, SNDP_EVT_PITCH, *(s32 *)&pitch);  // ORIG: the target passes the raw bits of pitch from its home slot (swc1 $f2,0xcc(sp) at 0x23d0, lw a2,0xcc(sp) at 0x24fc)
            n_alSndpPostEvent(D_global_asm_807457DC, SNDP_EVT_FX_MIX, D_global_asm_80770DD0);
            n_alSndpPostEvent(D_global_asm_807457DC, SNDP_EVT_PAN, D_global_asm_80770DCC);
        }
    } else if (D_global_asm_807457DC != 0) {
        func_global_asm_80737924(D_global_asm_807457DC);
    }
}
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
void sfxUpdateSourceGroups(void);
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
