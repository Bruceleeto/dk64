#include "common.h"
#ifdef TARGET_PC
#include "port/port.h"
void alCSPChannelResetControl(ALSeqPlayer *arg0, s32 arg1);
void alCSPSetEventQueue(void *arg0, s32 arg1);
void enableCSPChannel(ALSeqPlayer *arg0, s32 arg1);
void func_global_asm_80738320(void *arg0, s32 arg1);
#endif

typedef struct {
    u8 unk0[0xF8];
} struct_8076BF48;

typedef struct {
    u8 unk0[0xEC];
} struct_sub_8076C328;

typedef struct {
    struct_sub_8076C328 unk0[4];
} struct_8076C328;

extern u32 D_global_asm_8076D200;

extern struct_8076BF48 D_global_asm_8076BF48[];
extern struct_8076C328 D_global_asm_8076C328[];

typedef struct Struct80600D50_sp60 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct80600D50_sp60;

void func_global_asm_80737E50(ALCSPlayer *);
void setCSPChannelStateValue(ALSeqPlayer*, s32, u8);
void alCSPChannelSetControl(ALSeqPlayer*, u8, u8);
void setCSPChannelPortamento(ALSeqPlayer*, s32, u8);
void setCSPChannelStopControl(ALSeqPlayer*, s32, u8);
void __n_alCSeqNextDelta(struct_8076BF48*, struct_8076C328*, u8, s32);
void audioThreadInit(SynthConfig *, s32, Struct80600D50_sp60 *);
void oscSetupConfig(s32 *, s32);
void n_alCSPlayerNew(ALSeqPlayer *, s32 *);
void func_global_asm_80735AA0(s32 *);
extern u16 D_global_asm_8076BF30[];
extern void *D_global_asm_8076BF38[];
extern ALHeap D_global_asm_8076D1E8;
extern ALBank *D_global_asm_8076D1FC;
extern u8 D_global_asm_80770F50;
extern s32 D_global_asm_807452B0[];
extern ALBank *D_global_asm_8076D1F8;

typedef struct SeqpConfig {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    u8 padA[2];
    ALHeap *unkC;
    void *unk10;
    void *unk14;
    void *unk18;
    s32 unk1C;
} SeqpConfig;

typedef struct UnkConfig {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    ALHeap *unkC;
    s16 unk10;
} UnkConfig;

void audioInit(void) {
    UnkConfig spCC;
    ALBankFile *temp_v0_2;
    ALBankFile *temp_v0_3;
    s32 spC0;
    SynthConfig sp98;
    SeqpConfig sp78;
    Struct80600D50_sp60 sp6C;
    ALSeqPlayer *player;
    void *temp_v0;
    s32 i;

    alHeapInit(&D_global_asm_8076D1E8, &D_global_asm_80770F50, 0x7BD80);
    sp98.unk0 = 0x2C;
    sp98.unk4 = 0x1E;
    sp98.unk8 = 0x40;
    sp98.unkC = 1;
    sp98.unk10 = 0;
    sp98.unk1C = 6;
    sp98.unk1D = 6;
    sp98.unk18 = 0;
    sp98.unk14 = &D_global_asm_8076D1E8;
    sp6C.unk0 = 22050;
    sp6C.unk4 = 2;
    sp6C.unk8 = 0xC00;
    audioThreadInit(&sp98, 0x14, &sp6C);
    spC0 = gOverlayTable[15].rom_data_end - gOverlayTable[15].rom_code_start;
    temp_v0 = malloc(0x38000);
    dmaReadAssetDecompress(gOverlayTable[15].rom_code_start, temp_v0, &spC0, 0xD, 0, 2, 0);
    temp_v0_2 = alHeapDBAlloc(NULL, 0, &D_global_asm_8076D1E8, 1, spC0);
    dmaReadAssetDecompress(gOverlayTable[15].rom_code_start, (u8 *)temp_v0_2, &spC0, 0xD, 0, 2, 0);
#ifdef TARGET_PC
    portSwapBankFile(temp_v0_2);
#endif
    alBnkfNew(temp_v0_2, (u8 *)gOverlayTable[14].rom_code_start);
    D_global_asm_8076D1FC = temp_v0_2->bankArray[0];
    spC0 = gOverlayTable[16].rom_data_end - gOverlayTable[16].rom_code_start;
    dmaReadAssetDecompress(gOverlayTable[16].rom_code_start, temp_v0, &spC0, 0xD, 0, 2, 0);
    free(temp_v0);
    temp_v0_3 = alHeapDBAlloc(NULL, 0, &D_global_asm_8076D1E8, 1, spC0);
    dmaReadAssetDecompress(gOverlayTable[16].rom_code_start, (u8 *)temp_v0_3, &spC0, 0xD, 0, 2, 0);
#ifdef TARGET_PC
    portSwapBankFile(temp_v0_3);
#endif
    alBnkfNew(temp_v0_3, (u8 *)gOverlayTable[17].rom_code_start);
    D_global_asm_8076D1F8 = temp_v0_3->bankArray[0];
    sp78.unk0 = 0x2C;
    sp78.unk4 = 0x40;
    sp78.unk9 = 0;
    sp78.unk8 = 0x10;
    sp78.unkC = &D_global_asm_8076D1E8;
    oscSetupConfig((s32 *)&sp78, 0x58);
    for (i = 0; i < 4; i++) {
        D_global_asm_8076BF30[i] = 0xFFFF;
        D_global_asm_8076BF38[i] = alHeapDBAlloc(NULL, 0, &D_global_asm_8076D1E8, 1, D_global_asm_807452B0[i]);
        D_global_asm_8076BF20[i] = alHeapDBAlloc(NULL, 0, &D_global_asm_8076D1E8, 1, 0x8C);
        player = D_global_asm_8076BF20[i];
        if ((!D_global_asm_8076BF38[i]) || (player = D_global_asm_8076BF20[i], !player)) {
            player = D_global_asm_8076BF20[i];
        }
        n_alCSPlayerNew(player, (s32 *)&sp78);
        func_global_asm_80735A50(D_global_asm_8076BF20[i], temp_v0_2->bankArray[0]);
    }
    audioLoadSeqRomOffsets();
    spCC.unk4 = 0x40;
    spCC.unk0 = 0x40;
    spCC.unk8 = 0x14;
    spCC.unk10 = 8;
    spCC.unkC = &D_global_asm_8076D1E8;
    func_global_asm_80735AA0((s32 *)&spCC);
    configureCSPOutputMode(4);
    updateCSPOutputChannelMode(0, 4);
    audioThreadStart();
}

void audioLoadSeqRomOffsets(void) {
    u32 sp34;
    u32 sp30;
    u32 sp2C;

    sp34 = 0x80;
    dmaReadAssetDecompress(gOverlayTable[11].rom_code_start, (u8*)&D_global_asm_8076D200, &sp34, 0, 0, 0, 0);
#ifdef TARGET_PC
    portSwap32(&D_global_asm_8076D200, 1);
#endif
    sp30 = 0x2C0;
    sp2C = D_global_asm_8076D200;
    dmaReadAssetDecompress(gOverlayTable[11].rom_code_start + sp2C, (u8*)&D_global_asm_8076D200, &sp30, 0, 0, 0, 0);
#ifdef TARGET_PC
    portSwap32(&D_global_asm_8076D200, 0x2C0 / 4); // sequence ROM offsets
#endif
}

void seqPlayerPlay(u8 arg0) {
    if (func_global_asm_80737E30(D_global_asm_8076BF20[arg0]) == 0) {
        func_global_asm_80737E50((ALCSPlayer *)D_global_asm_8076BF20[arg0]);
    }
}

void seqPlayerGetState(u8 arg0) {
    func_global_asm_80737E30(D_global_asm_8076BF20[arg0]);
}

void seqPlayerSetEventQueue(u8 arg0, s32 arg1) {
    alCSPSetEventQueue(D_global_asm_8076BF20[arg0], arg1);
}

void func_global_asm_806011D4(s32 arg0, s32 arg1, s32 arg2) {

}

void seqPlayerSetChannelState(u8 arg0, s32 arg1, u8 arg2) {
    setCSPChannelStateValue(D_global_asm_8076BF20[arg0], arg1, arg2);
}

void seqPlayerDisableChannel(u8 arg0, s32 arg1) {
    alCSPChannelResetControl(D_global_asm_8076BF20[arg0], arg1);
}

void seqPlayerEnableChannel(u8 arg0, s32 arg1) {
    enableCSPChannel(D_global_asm_8076BF20[arg0], arg1);
}

void seqPlayerSetChannelControl(u8 arg0, s32 arg1, u8 arg2) {
    alCSPChannelSetControl(D_global_asm_8076BF20[arg0], arg1, arg2);
}

void seqPlayerSetChannelPortamento(u8 arg0, u8 arg1, u8 arg2) {
    setCSPChannelPortamento(D_global_asm_8076BF20[arg0], arg1, arg2);
}

void seqPlayerSetChannelControlMask(u8 arg0, s32 arg1, u8 arg2) {
    s32 i;
    for (i = 0; i < 0x10; i++) {
        if ((1 << i) & arg1) {
            seqPlayerSetChannelControl(arg0, i & 0xFF, arg2);
        }
    }
}

void seqPlayerSetChannelStopControl(u8 arg0, u8 arg1, u8 arg2) {
    setCSPChannelStopControl(D_global_asm_8076BF20[arg0], arg1, arg2);
}

void seqPlayerSetChannelStopControlMask(u8 arg0, s32 arg1, u8 arg2) {
    s32 i;
    for (i = 0; i < 0x10; i++) {
        if ((1 << i) & arg1) {
            setCSPChannelStopControl(D_global_asm_8076BF20[arg0], i, arg2);
        }
    }
}

void seqPlayerEnableChannelMask(u8 arg0, s32 arg1, s32 arg2) {
    s32 i;
    for (i = 0; i < 0x10; i++) {
        if ((1 << i) & arg1) {
            if (arg2 != 0) {
                seqPlayerEnableChannel(arg0, i);
            } else {
                seqPlayerDisableChannel(arg0, i);
            }
        }
    }
}

void seqPlayerSetChannelMask(u8 arg0, s32 arg1, s32 arg2) {
    s32 i;
    for (i = 0; i < 0x10; i++) {
        if ((1 << i) & arg1) {
            if (arg2 != 0) {
                D_global_asm_8076BF20[arg0]->chanMask |= arg1;
            } else {
                D_global_asm_8076BF20[arg0]->chanMask &= (arg1 ^ 0xFFFF);
            }
        }
    }
}

void seqPlayerSetChannelFX2MixMask(u8 arg0, s32 arg1, s32 arg2) {
    s32 i;
    for (i = 0; i < 0x10; i++) {
        if ((1 << i) & arg1) {
            alCSPSetChlFX2Mix(D_global_asm_8076BF20[arg0], i, arg2);
        }
    }
}

void seqPlayerSetChannelLowpassGain(u8 arg0, u8 arg1, u8 arg2) {
    func_global_asm_807382A0(D_global_asm_8076BF20[arg0], 0, arg1 | 0xB0, 0x21, arg2);
}

void seqPlayerSetChannelLowpassKeyOffset(u8 arg0, u8 arg1, u8 arg2) {
    func_global_asm_807382A0(D_global_asm_8076BF20[arg0], 0, arg1 | 0xB0, 0x22, arg2);
}

void seqPlayerSetChannelRspFxLevel(u8 arg0, u8 arg1, u8 arg2) {
    func_global_asm_807382A0(D_global_asm_8076BF20[arg0], 0, arg1 | 0xB0, 0x23, arg2);
}

void seqPlayerSetTempo(u8 arg0, s32 arg1) {
    func_global_asm_80738320(D_global_asm_8076BF20[arg0], arg1);
}

void seqPlayerGetTempo(u8 arg0) {
    func_global_asm_807383B0(D_global_asm_8076BF20[arg0]);
}

void seqPlayerSetFXParam(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4) {
    alCSPSetFXParam(D_global_asm_8076BF20[arg0], arg1, arg2, arg3, arg4);
}

void seqPlayerSetChannelPanVolume(u8 arg0, f32 arg1, f32 arg2) {
    alCSPSetChlPanVolume(D_global_asm_8076BF20[arg0], arg1, arg2);
}

void seqPlayerAddDeltaTime(u8 arg0, s32 arg1) {
    D_global_asm_8076BF20[arg0]->nextDelta += arg1;
}

ALMicroTime seqPlayerGetCurTime(u8 arg0) {
    return D_global_asm_8076BF20[arg0]->curTime;
}

void seqPlayerFindMarkers(u8 arg0, u8 arg1, s32 arg2) {
    __n_alCSeqNextDelta(&D_global_asm_8076BF48[arg0], &D_global_asm_8076C328[arg0], arg1, arg2);
}

void seqPlayerSetMarkerLocation(u8 arg0, u8 arg1) {
    alCSeqSetLoc(
        (ALCSeq *)&D_global_asm_8076BF48[arg0], 
        (ALCSeqMarker *)&D_global_asm_8076C328[arg0].unk0[arg1]);
}

void seqPlayerSendMidi(u8 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_global_asm_807382A0(D_global_asm_8076BF20[arg0], arg1, arg2, arg3, arg4);
}
