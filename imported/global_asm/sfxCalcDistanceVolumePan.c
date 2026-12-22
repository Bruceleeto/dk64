// sfxCalcDistanceVolumePan: C from the decomp_dk64 repo (its src/global/7130_sfx.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_sfxCalcDistanceVolumePan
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

f32 sfxCalcDistanceVolumePan(f32 x, f32 y, f32 z, u8 volume, u8 range, f32 directionality) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 level;
    f32 pad;
    f32 viewPitch;
    f64 diff;

    viewPitch = 0.0f;
    dx = character_change_array->camX - x;
    dy = character_change_array->camY - y;
    dz = character_change_array->camZ - z;

    diff = ((f64)directionality > 0.8) ? ((f64)directionality - 0.8) : -((f64)directionality - 0.8);

    if (diff < 0.1 && dy < 0.0f) {
        dy *= 20.0f;
    }

    D_global_asm_80770DE4 = sqrtf((dx * dx) + (dy * dy) + (dz * dz));

    if ((f64)directionality >= 0.8) {
        f32 l_dz = character_change_array->focusZ - character_change_array->camZ;
        f32 l_dx = character_change_array->focusX - character_change_array->camX;
        viewPitch = mathAngleBetweenPointsRad(character_change_array->camY, 0.0f, character_change_array->focusY, sqrtf((l_dz * l_dz) + (l_dx * l_dx)));

        l_dz = z - character_change_array->camZ;
        l_dx = x - character_change_array->camX;
        D_global_asm_80770DDC = mathAngleBetweenPointsRad(character_change_array->camY, 0.0f, y, sqrtf((l_dz * l_dz) + (l_dx * l_dx))) - viewPitch;

        if (D_global_asm_80770DDC < 0.0f) {
            D_global_asm_80770DDC += 6.2831855f;
        }

        if (D_global_asm_80770DDC > 0.3926991f && (f64)D_global_asm_80770DDC < 5.890486389398575) {
            D_global_asm_80770DE4 = (1.0f - (sinApprox((f32)(((f64)D_global_asm_80770DDC * 4.0 / 7.0) + 2.942101601958275)) * 4.0f)) * D_global_asm_80770DE4;
        }
    }

    D_global_asm_80770DDC = mathAngleBetweenPointsRad(character_change_array->camX, character_change_array->camZ, x, z) - character_change_array->camYaw;
    if (D_global_asm_80770DDC < 0.0f) {
        D_global_asm_80770DDC += 6.2831855f;
    }

    if (D_global_asm_80770DDC > 0.7853982f && (f64)D_global_asm_80770DDC < 5.497787296772003 && (f64)viewPitch < 4.0) {
        D_global_asm_80770DE4 = (1.0f - (sinApprox((f32)(((2.0 * (f64)D_global_asm_80770DDC) / 3.0) + 2.617993950843811)) * directionality)) * D_global_asm_80770DE4;
    }

    if (D_global_asm_80770DE4 < 1.0f) {
        D_global_asm_80770DE4 = 1.0f;
    }

    {
        f32 dist = (f32)(range * 0xFA0);
        f64 temp = ((f64)(dist / sqrtf(D_global_asm_80770DE4))) - (((f64)dist * 0.12909946) - 32767.0);
        f64 volumeScale = (f64)volume;
        level = (f32)(temp * volumeScale * 0.00392156862745098);
    }

    if (level < 10.0f) {
        return 0.0f;
    }

    D_global_asm_80770DE0 = cosApprox(D_global_asm_80770DDC);
    D_global_asm_80770DDC = (f32)((f64)(1.0f - sinApprox(D_global_asm_80770DDC)) * 63.5);

    if (level < 10.0f) {
        return 0.0f;
    }

    if (level > 32767.0f) {
        level = 32767.0f;
    }

    return level;
}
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
