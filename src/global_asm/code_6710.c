#include "common.h"
#pragma intrinsic sqrtf


extern s8 D_global_asm_807452CC;
extern u16 D_global_asm_80745658[];
extern u8 D_global_asm_80745654;
extern f32 D_global_asm_807457B8[];
extern s16 D_global_asm_807458DC[12]; // music_track_channels
extern OSThread D_global_asm_8076D4E8;
extern f32 D_global_asm_80770578[];
extern u8 D_global_asm_80770598[];

extern u8 D_global_asm_80770560[];
extern f32 D_global_asm_80770568[];
extern s16 D_global_asm_80770628[];
extern s16 D_global_asm_80770710[];
extern f32 D_global_asm_80770B68[];
extern f32 D_global_asm_80770BC0[];
extern f32 D_global_asm_80770C18[];
extern f32 D_global_asm_80770C70[];
extern u8 D_global_asm_80770CE0[];

extern f32 D_global_asm_807458F4[];
extern s16 D_global_asm_80745924[];

typedef struct {
    s32 unk0[12];
} Struct8074593C;

extern Struct8074593C D_global_asm_8074593C[4];

typedef struct {
    s32 unk0[0x43];
    s32 unk10C[0x43];
} Struct807452D0; // 0x218

typedef struct Struct80602144 {
    ALLink unk0;
    s32 unk8;
    u32 unkC;
    u8 *unk10;
} Struct80602144; // 0x14

typedef struct {
    void *unk0;
    u8 pad4[0x64];
    s16 unk68;
    u8 pad6A[2];
    void *unk6C;
} Struct8076D708_Obj; // 0x70

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct80601A10_arg2;

typedef struct {
    Struct8076D708_Obj* unk0[1];
    s32 unk4;
    s32 unk8[1];
} Struct8076D4D0;

extern s32 D_dk64_boot_8000DCB4;
extern Struct807452D0 D_global_asm_807452D0;
extern N_ALGlobals D_global_asm_8076D708;
extern Struct80602144 D_global_asm_8076FE68[];
extern Struct8076D4D0 D_global_asm_8076D4D0;
extern void *D_global_asm_8076D4D8;
extern void *D_global_asm_8076D4DC;
extern OSMesgQueue D_global_asm_8076D6D0;
extern OSMesg D_global_asm_8076D6E8[];
extern OSMesgQueue D_global_asm_8076D698;
extern OSMesg D_global_asm_8076D6B0[];
extern OSMesgQueue D_global_asm_807704A8;
extern OSMesg D_global_asm_807704C0[];
extern s32 D_global_asm_80770194;
extern s32 D_global_asm_8077019C;
extern s32 D_global_asm_807701A0;
extern N_ALGlobals *D_global_asm_807701A4;

void func_global_asm_80601D24(s32);

void *func_global_asm_806022DC(s32 *arg0);

void func_global_asm_80601A10(ALSynConfig *arg0, s32 arg1, Struct80601A10_arg2 *arg2) {
    u32 i;
    Struct807452D0 sp44;

    arg0->dmaproc = (void *) func_global_asm_806022DC;
    arg0->outputRate = D_dk64_boot_8000DCB4;
    D_global_asm_80770194 = 0x228;
    D_global_asm_8077019C = 0x398;
    sp44 = D_global_asm_807452D0;
    arg0->params[0] = (s32 *) sp44.unk0;
    arg0->params[1] = (s32 *) sp44.unk10C;
    n_alInit(&D_global_asm_8076D708, arg0);
    D_global_asm_807701A4 = &D_global_asm_8076D708;
    D_global_asm_8076FE68[0].unk0.prev = NULL;
    D_global_asm_8076FE68[0].unk0.next = NULL;
    for (i = 0; i < 0x27; i++) {
        alLink(&D_global_asm_8076FE68[i + 1].unk0, &D_global_asm_8076FE68[i].unk0);
        D_global_asm_8076FE68[i].unk10 = alHeapDBAlloc(NULL, 0, arg0->heap, 1, 0x800);
    }
    D_global_asm_8076FE68[i].unk10 = alHeapDBAlloc(NULL, 0, arg0->heap, 1, 0x800);

    for (i = 0; i < 2; i++) {
        D_global_asm_8076D4D0.unk0[i] = alHeapDBAlloc(NULL, 0, arg0->heap, 1, arg2->unk8 * 8);
    }
    D_global_asm_807701A0 = arg2->unk8;

    for (i = 0; i < 3; i++) {
        D_global_asm_8076D4D0.unk0[i + 2] = alHeapDBAlloc(NULL, 0, arg0->heap, 1, 0x70);
        D_global_asm_8076D4D0.unk0[i + 2]->unk68 = 2;
        D_global_asm_8076D4D0.unk0[i + 2]->unk6C = D_global_asm_8076D4D0.unk0[i + 2];
        D_global_asm_8076D4D0.unk0[i + 2]->unk0 = alHeapDBAlloc(NULL, 0, arg0->heap, 1, D_global_asm_8077019C * 4);
    }

    osCreateMesgQueue(&D_global_asm_8076D6D0, D_global_asm_8076D6E8, 8);
    osCreateMesgQueue(&D_global_asm_8076D698, D_global_asm_8076D6B0, 8);
    osCreateMesgQueue(&D_global_asm_807704A8, D_global_asm_807704C0, 0x20);
    osCreateThread(&D_global_asm_8076D4E8, 4, (void (*)(void *)) func_global_asm_80601D24, NULL, &D_global_asm_8076FE68, arg1);
}

void func_global_asm_80601CC0(void) {
    D_global_asm_807452CC = TRUE;
    osStartThread(&D_global_asm_8076D4E8);
}

void func_global_asm_80601CF0(s32 arg0) {
    if (D_global_asm_807452CC) {
        osStopThread(&D_global_asm_8076D4E8);
    }
}

extern u32 D_global_asm_807452C0;
extern OSMesgQueue D_global_asm_8076D698;
extern OSMesgQueue D_global_asm_8076D6D0;
extern N_ALGlobals D_global_asm_8076D708;
extern s32 D_global_asm_8076D4C0;

void func_global_asm_80602104(s32 arg0);
void func_global_asm_8060A500(void);
s32 func_global_asm_80601EE4(void *arg0, void *arg1);

void func_global_asm_80601D24(s32 arg0) {
    s32 temp_v0;
    s32 sp58;
    s32 var_s0;
    s32 found;
    s32 var_s6;

    found = FALSE;
    var_s0 = 0;
    var_s6 = 1;
    func_global_asm_8060ED6C(&D_global_asm_80767A40, &D_global_asm_8076D4C0, &D_global_asm_8076D698, 2, 2);
    osSendMesg(&D_global_asm_8076D698, 5, 0);
    while (!found) {
        osRecvMesg(&D_global_asm_8076D698, &sp58, 1);
        switch (sp58) {
            case 5:
                if (*((s32 *) D_global_asm_80767A40.unk264)) {
                    osSendMesg(&D_global_asm_80767A40, 0x29E, 1);
                }
                func_global_asm_80601EE4(D_global_asm_8076D4D0.unk8[D_global_asm_807452C0 % 3], var_s0);
                temp_v0 = var_s6 != 0;
                var_s6 = 0;
                var_s0 = D_global_asm_8076D4D0.unk8[(D_global_asm_807452C0 + 1) % 3];
                if (!temp_v0) {
                    osRecvMesg(&D_global_asm_8076D6D0, &sp58, 1);
                    func_global_asm_80602104(var_s0);
                }
                func_global_asm_8060A500();
                break;
            case 10:
                found = TRUE;
                break;
        }
    }
    n_alClose(&D_global_asm_8076D708);
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80601EE4)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6710/func_global_asm_80601EE4.s")
#else
// Audio frame: build the audio command list and send it to the scheduler.
// From Donkey-Kong-64-Recompiled patches_main.c, which reads the AI length with
// osAiGetLength(); the original reads AI_LEN_REG directly, as here.
typedef struct {
    s16 *data;      // 0x00
    s16 frameSamples; // 0x04
    u8 pad6[2];
    s32 unk8;       // 0x08 scheduler task: next
    u8 padC[4];
    s32 unk10;      // 0x10 flags
    u8 pad14[4];
    s32 unk18;      // 0x18 list.t.type
    s32 unk1C;      // 0x1C list.t.flags
    void *unk20;    // 0x20 ucode_boot
    s32 unk24;      // 0x24 ucode_boot_size
    void *unk28;    // 0x28 ucode
    u8 pad2C[4];
    void *unk30;    // 0x30 ucode_data
    s32 unk34;      // 0x34 ucode_data_size
    u8 pad38[0x10];
    Acmd *unk48;    // 0x48 data_ptr
    s32 unk4C;      // 0x4C data_size
    s32 unk50;      // 0x50 yield_data_ptr
    s32 unk54;      // 0x54 yield_data_size
    void *unk58;
    void *unk5C;    // msgQ
    void *unk60;    // msg
    u8 pad64[4];
    s16 unk68;
} AudioFrameTask;

extern u32 D_A4500004; // AI_LEN_REG
extern u32 D_global_asm_807452C8;
extern s32 D_global_asm_80770558;
extern u8 D_805FB000[];
extern u8 D_805FB0D0[];
extern u8 D_global_asm_80741310[];
extern u8 D_global_asm_80760590[];
void func_global_asm_80602314(void);

s32 func_global_asm_80601EE4(void *arg0v, void *lastInfov) {
    AudioFrameTask *arg0 = arg0v;
    AudioFrameTask *lastInfo = lastInfov;
    s16 *audioPtr;
    s32 samplesLeft;
    s32 cmdLen;
    Acmd *cmdList;
    Acmd *cmdEnd;
    s32 pending;

    audioPtr = (s16 *) osVirtualToPhysical(arg0->data);
    func_global_asm_80602314();
    samplesLeft = D_A4500004 >> 2;
    if (lastInfo != NULL) {
        osAiSetNextBuffer(lastInfo->data, lastInfo->frameSamples << 2);
    }
    pending = D_global_asm_80770558;
    if (samplesLeft < 0x5C && pending == 0) {
        arg0->frameSamples = D_global_asm_8077019C;
        D_global_asm_80770558 = 2;
    } else if (samplesLeft >= 0x115 && pending == 0) {
        arg0->frameSamples = D_global_asm_80770194;
        D_global_asm_80770558 = 2;
    } else {
        arg0->frameSamples = 0x2E0;
        if (pending != 0) {
            D_global_asm_80770558 = pending - 1;
        }
    }

    cmdList = ((Acmd **) &D_global_asm_8076D4D0)[D_global_asm_807452C8];
    cmdEnd = n_alAudioFrame(cmdList, &cmdLen, audioPtr, arg0->frameSamples);
    if (cmdLen == 0) {
        return 0;
    }

    arg0->unk8 = 0;
    arg0->unk5C = &D_global_asm_8076D6D0;
    arg0->unk60 = &arg0->unk68;
    arg0->unk10 = 1;
    arg0->unk58 = &D_global_asm_8076D4C0;
    arg0->unk48 = ((Acmd **) &D_global_asm_8076D4D0)[D_global_asm_807452C8];
    arg0->unk4C = (cmdEnd - ((Acmd **) &D_global_asm_8076D4D0)[D_global_asm_807452C8]) * sizeof(Acmd);
    arg0->unk18 = M_AUDTASK;
    arg0->unk20 = D_805FB000;
    arg0->unk24 = D_805FB0D0 - D_805FB000;
    arg0->unk1C = 0;
    arg0->unk28 = D_global_asm_80741310;
    arg0->unk30 = D_global_asm_80760590;
    arg0->unk34 = SP_UCODE_DATA_SIZE;
    arg0->unk50 = 0;
    arg0->unk54 = 0x400;
    osWritebackDCacheAll();
    osSendMesg((OSMesgQueue *) func_global_asm_8060EE58((s32) &D_global_asm_80767A40), &arg0->unk8, OS_MESG_NOBLOCK);
    D_global_asm_807452C8 ^= 1;
    return 1;
}
#endif

extern s32 D_global_asm_807454E8;

void func_global_asm_80602104(s32 arg0)
{
    s32 *temp_t7 = &D_global_asm_807454E8;

    if (((osAiGetLength() >> 2) == 0) && (*temp_t7 == 0)) {
        *temp_t7 = 0;
    }
}

#if 1 // NMDRAFT func_global_asm_80602144
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6710/func_global_asm_80602144.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
u32 func_global_asm_80602144(u32 arg0, s32 arg1, void *arg2) {
    void *sp44;
    ALLink *sp30;
    ALLink *temp_a0_39;
    ALLink *temp_s0_37;
    ALLink *temp_s1_62;
    ALLink *var_a2_11;
    ALLink *var_s0_13;
    s32 temp_s1_75;
    s32 temp_t4_89;
    u32 temp_a3_76;
    u32 temp_v0_14;
    void *temp_t0_84;

    var_a2_11 = NULL;
    var_s0_13 = D_global_asm_80770188.unk4;
    if (D_global_asm_80770188.unk4 != NULL) {
loop_1:
        temp_v0_14 = M2C_FIELD(var_s0_13, u32 *, 8);
        if (arg0 >= temp_v0_14) {
            var_a2_11 = var_s0_13;
            if ((temp_v0_14 + 0x800) >= (arg0 + arg1)) {
                M2C_FIELD(var_s0_13, u32 *, 0xC) = (u32) D_global_asm_807452C0;
                return osVirtualToPhysical((M2C_FIELD(var_s0_13, s32 *, 0x10) + arg0) - temp_v0_14);
            }
            var_s0_13 = var_s0_13->next;
            if (var_s0_13 == NULL) {
                goto block_5;
            }
            goto loop_1;
        }
        goto block_5;
    }
block_5:
    temp_s0_37 = D_global_asm_80770188.unk8;
    temp_a0_39 = temp_s0_37;
    if (temp_s0_37 == NULL) {
        return osVirtualToPhysical(D_global_asm_80770188.unk4);
    }
    sp30 = var_a2_11;
    D_global_asm_80770188.unk8 = temp_s0_37->next;
    alUnlink(temp_a0_39);
    if (var_a2_11 != NULL) {
        alLink(temp_s0_37, var_a2_11);
    } else {
        temp_s1_62 = D_global_asm_80770188.unk4;
        if (temp_s1_62 != NULL) {
            D_global_asm_80770188.unk4 = temp_s0_37;
            temp_s0_37->next = temp_s1_62;
            temp_s0_37->prev = NULL;
            temp_s1_62->prev = temp_s0_37;
        } else {
            D_global_asm_80770188.unk4 = temp_s0_37;
            temp_s0_37->next = NULL;
            temp_s0_37->prev = NULL;
        }
    }
    temp_s1_75 = arg0 & 1;
    temp_a3_76 = arg0 - temp_s1_75;
    M2C_FIELD(temp_s0_37, u32 *, 8) = temp_a3_76;
    M2C_FIELD(temp_s0_37, u32 *, 0xC) = (u32) D_global_asm_807452C0;
    temp_t0_84 = M2C_FIELD(temp_s0_37, void **, 0x10);
    temp_t4_89 = D_global_asm_807452C4 * 0x18;
    D_global_asm_807452C4 += 1;
    sp44 = temp_t0_84;
    osPiStartDma(temp_t4_89 + D_global_asm_807701A8, 1, 0, temp_a3_76, temp_t0_84, 0x800U, &D_global_asm_807704A8);
    return osVirtualToPhysical(sp44) + temp_s1_75;
}
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    ALLink *unk4;
    ALLink *unk8;
} Struct80770188;

typedef struct Struct807701A8 {
    // size: 0x18
    s32 pad0[6];
} Struct807701A8;

u32 func_global_asm_80602144(u32, s32, void *);

extern Struct80770188 D_global_asm_80770188;

extern u32 D_global_asm_807452C4;
extern Struct807701A8 D_global_asm_807701A8[];
extern OSMesgQueue D_global_asm_807704A8;

/*
u32 func_global_asm_80602144(u32 arg0, s32 arg1, void *arg2) {
    void *temp_t0; // 44
    Struct80602144 *temp_s0;
    ALLink *var_s1;
    Struct80602144 *var_s0;
    ALLink *var_a2; // 30
    s32 temp_s1; // nis

    var_s1 = D_global_asm_80770188.unk4;
    var_a2 = NULL;
    var_s0 = var_s1;
    while (var_s0) {
        if (arg0 >= var_s0->unk8) {
            var_a2 = var_s0;
            if ((var_s0->unk8 + 0x800) >= (s32)(arg0 + arg1)) {
                var_s0->unkC = D_global_asm_807452C0;
                return osVirtualToPhysical((var_s0->unk10 + arg0) - var_s0->unk8);
            }
            var_s0 = var_s0->unk0.next;
        } else {
            break;
        }
    }
    temp_s0 = D_global_asm_80770188.unk8;
    if (!temp_s0) {
        return osVirtualToPhysical(var_s1);
    }
    D_global_asm_80770188.unk8 = temp_s0->unk0.next;
    alUnlink(temp_s0);
    if (var_a2 != NULL) {
        alLink(temp_s0, var_a2);
    } else {
        var_s1 = D_global_asm_80770188.unk4;
        if (var_s1 != NULL) {
            D_global_asm_80770188.unk4 = temp_s0;
            temp_s0->unk0.next = var_s1;
            temp_s0->unk0.prev = NULL;
            var_s1->prev = temp_s0;
        } else {
            D_global_asm_80770188.unk4 = temp_s0;
            temp_s0->unk0.next = NULL;
            temp_s0->unk0.prev = NULL;
        }
    }
    temp_s1 = arg0 & 1;
    temp_s0->unk8 = arg0 - temp_s1;
    temp_s0->unkC = D_global_asm_807452C0;
    temp_t0 = temp_s0->unk10;
    osPiStartDma(&D_global_asm_807701A8[D_global_asm_807452C4++], 1, 0, temp_s0->unk8, temp_t0, 0x800U, &D_global_asm_807704A8);
    return osVirtualToPhysical(temp_t0) + temp_s1;
}
*/

void *func_global_asm_806022DC(s32 *arg0) {
    if (D_global_asm_80770188.unk0 == 0) {
        D_global_asm_80770188.unk4 = NULL;
        D_global_asm_80770188.unk8 = &D_global_asm_8076FE68;
        D_global_asm_80770188.unk0 = 1;
    }
    *arg0 = &D_global_asm_80770188;
    return func_global_asm_80602144;
}

extern OSMesgQueue D_global_asm_807704A8;
extern u32 D_global_asm_807452C0;

void func_global_asm_80602314(void) {
    ALLink *next;
    void *sp40;
    ALLink *current;
    u32 i;

    sp40 = NULL;
    for (i = 0; i < D_global_asm_807452C4; i++) {
        osRecvMesg(&D_global_asm_807704A8, &sp40, 0);
    }
    current = D_global_asm_80770188.unk4;
    while (current != NULL) {
        next = current->next;
        // TODO: What's going on in this comparison?
        if ((((s32*)current)[3] + 1) < D_global_asm_807452C0) {
            if (current == D_global_asm_80770188.unk4) {
                D_global_asm_80770188.unk4 = current->next;
            }
            alUnlink(current);
            if (D_global_asm_80770188.unk8 != NULL) {
                alLink(current, D_global_asm_80770188.unk8);
            } else {
                D_global_asm_80770188.unk8 = current;
                current->next = NULL;
                current->prev = NULL;
            }
        }
        current = next;
    }
    D_global_asm_807452C4 = 0;
    D_global_asm_807452C0++;
}

u8 func_global_asm_80602430(s16 arg0) {
    return ((D_global_asm_80745658[arg0] & 6) >> 1);
}

u8 func_global_asm_8060245C(s16 arg0) {
    return (D_global_asm_80745658[arg0] & 0x78) >> 3;
}

void func_global_asm_80602488(u8 arg0) {
    D_global_asm_80745654 = arg0;
}

typedef struct {
    u8 unk0;
    u8 unk1;
} Struct80770DD8;

extern Struct80770DD8 D_global_asm_80770DD8;
extern u8 D_global_asm_80745650;

typedef struct {
    s16 unk0; // map
    s16 unk2;
    s16 unk4; // song index
    s16 unk6;
    u8 unk8;
    u8 unk9;
} Struct807459FC;

extern Struct807459FC D_global_asm_807459FC[];
extern u8 D_global_asm_80770DC9;

void func_global_asm_80602498(void) {
    s16 temp_v0;
    s16 max;
    u8 i;

    D_global_asm_80745650 = 1;
    if (D_global_asm_80745654 != 0) {
        if (D_global_asm_80770DD8.unk1 == 0xFF) {
            D_global_asm_80770DD8.unk1 = 0;
        }
    } else {
        max = 0x1D;
        temp_v0 = func_global_asm_806531B8(character_change_array->look_at_eye_x, character_change_array->look_at_eye_y, character_change_array->look_at_eye_z, 0);
        for (i = 0; i < max; i++) {
            if ((current_map == D_global_asm_807459FC[i].unk0) && (temp_v0 == D_global_asm_807459FC[i].unk2)) {
                D_global_asm_80770DC9 = D_global_asm_807459FC[i].unk8;
                playSong(D_global_asm_807459FC[i].unk4, 1.0f);
                if (D_global_asm_807459FC[i].unk6 != 0) {
                    D_global_asm_80770DD8.unk1 = D_global_asm_807459FC[i].unk6;
                }
                return;
            }
        }
        D_global_asm_80770DD8.unk1 = 0xFF;
        return;
    }
}

void func_global_asm_806025AC(s32 arg0, s32 arg1, s32 arg2) {
    func_global_asm_80602498();
}

typedef struct {
    s8 slot[4];
} ChannelSlots;

typedef struct {
    u8 state[4];
} ChannelStates;

extern ChannelSlots D_global_asm_80745B20;
extern ChannelStates D_global_asm_80745B24;

void func_global_asm_8060A6A0(s32 arg0, u8 arg1, f32 arg2);

void func_global_asm_806025D4(void) {
    u8 i;
    u8 j;
    s16 track;
    ChannelSlots channelSlot;
    ChannelStates channelState;
    s16 *state;
    s32 *cmd;
    u8 vol;

    channelSlot = D_global_asm_80745B20;
    channelState = D_global_asm_80745B24;
    if (D_global_asm_80745650) {
        for (i = 0; i < (u8) ARRAY_COUNT(channelState.state); i++) {
            channelState.state[i] = func_global_asm_80737E30(D_global_asm_8076BF20[i]);
        }
        for (i = 0; i < (u8) ARRAY_COUNT(D_global_asm_807458DC); i++) {
            u8 channel;
            track = D_global_asm_807458DC[i];
            if (track != 0) {
                u8 channelA;
                channelA = func_global_asm_8060245C(track);
                channel = func_global_asm_80602430(track);
                if ((track == D_global_asm_80770560[channel]) && (channelState.state[channel] == 1)) {
                    state = &D_global_asm_80745924[i];
                    if (*state == 1) {
                        *state = 2;
                    }
                    if (*state == 2) {
                        for (j = 0; j < (u8) ARRAY_COUNT(D_global_asm_8074593C); j++) {
                            if (j & 1) {
                                vol = 0;
                            } else {
                                vol = 0xFF;
                            }
                            cmd = &D_global_asm_8074593C[j].unk0[channelA];
                            if (*cmd != 0) {
                                if (j & 2) {
                                    func_global_asm_8060131C(channel, *cmd, vol);
                                } else {
                                    func_global_asm_806013E8(channel, *cmd, vol);
                                }
                                *cmd = 0;
                            }
                        }
                    }
                }
                if (!(D_global_asm_80745658[track] & 0x100) && (D_global_asm_80745924[i] == 2) && ((channelState.state[func_global_asm_80602430(track)] == 0) || (track != D_global_asm_80770560[channel]))) {
                    func_global_asm_80602B60(track, 0);
                }
            }
        }
        for (i = 0; i < (u8) ARRAY_COUNT(D_global_asm_807458DC); i++) {
            track = D_global_asm_807458DC[i];
            if (track != 0) {
                if (D_global_asm_80745658[track] & 0x80) {
                    for (j = 0; j < (u8) ARRAY_COUNT(channelSlot.slot); j++) {
                        channelSlot.slot[j] = -1;
                    }
                }
                channelSlot.slot[func_global_asm_80602430(track)] = i;
            }
        }
        for (i = 0; i < (u8) ARRAY_COUNT(channelState.state); i++) {
            u8 stateI = channelState.state[i];
            s8 slotI = channelSlot.slot[i];
            if (stateI != 0) {
                if (stateI == 1) {
                    if (slotI == -1) {
                        func_global_asm_8060A60C(i, 0.0f);
                        if ((D_global_asm_80770568[i] < 0.1) || (D_global_asm_80770560[i] == 0x4B)) {
                            alSeqpStop(D_global_asm_8076BF20[i]);
                        }
                    } else {
                        if ((D_global_asm_80770560[i] != D_global_asm_807458DC[slotI]) || ((D_global_asm_80745924[slotI] == 0) && (D_global_asm_80745658[D_global_asm_807458DC[slotI]] & 0x200))) {
                            alSeqpStop(D_global_asm_8076BF20[i]);
                        } else if (D_global_asm_80770568[i] == 0.0f) {
                            func_global_asm_8060A60C(i, D_global_asm_807458F4[slotI]);
                        }
                    }
                }
            } else if (slotI != -1) {
                if ((D_global_asm_80770560[i] == D_global_asm_807458DC[slotI]) && (D_global_asm_80745924[slotI] == 2)) {
                    func_global_asm_8060A60C(i, D_global_asm_807458F4[slotI]);
                    func_global_asm_80737E50((ALCSPlayer *) D_global_asm_8076BF20[i]);
                } else {
                    func_global_asm_8060A6A0(i, D_global_asm_807458DC[slotI], D_global_asm_807458F4[slotI]);
                    D_global_asm_80745924[func_global_asm_8060245C(D_global_asm_807458DC[slotI])] = 1;
                }
            }
        }
    }
}

void playSong(MUSIC_E song, f32 arg1) {
    u8 i;
    u8 temp_v0;

    temp_v0 = func_global_asm_8060245C(song);
    if (song != MUSIC_0_SILENCE) {
        s32 temp = D_global_asm_807458DC[temp_v0];
        if (song != temp || (D_global_asm_80745658[song] & 0x200)) {
            D_global_asm_807458DC[temp_v0] = song;
            D_global_asm_807458F4[temp_v0] = arg1;
            D_global_asm_80745924[temp_v0] = 0;
            for (i = 0; i < 4; i++) {
                D_global_asm_8074593C[i].unk0[temp_v0] = 0;
            }
        }
    }
}

void func_global_asm_80602B60(s32 arg0, u8 arg1) {
    u8 sp1F;
    u8 temp_v0;

    sp1F = func_global_asm_8060245C(arg0);
    temp_v0 = func_global_asm_80602430(arg0);
    if (arg0 != 0) {
        if (arg0 == D_global_asm_807458DC[sp1F]) {
            D_global_asm_807458DC[sp1F] = 0;
            D_global_asm_80745924[sp1F] = 0;
            if (arg1 != 0) {
                if (arg0 == D_global_asm_80770560[temp_v0]) {
                    alSeqpStop(D_global_asm_8076BF20[temp_v0]);
                }
            }
        }
    }
}

void func_global_asm_80602C0C(void) {
    u8 i;
    for (i = 0; i < 0xC; i++) {
        if (D_global_asm_807458DC[i] != 0) {
            func_global_asm_80602B60(D_global_asm_807458DC[i], 1); // playMusic()?
        }
    }
}

void func_global_asm_80602C6C(s32 arg0, f32 arg1) {
    u8 sp1F;

    sp1F = func_global_asm_80602430(arg0);
    if ((arg0 == D_global_asm_807458DC[func_global_asm_8060245C(arg0)]) && (arg0 == D_global_asm_80770560[sp1F])) {
        func_global_asm_8060A60C(sp1F, arg1);
    }
}

void func_global_asm_80602CE0(s32 arg0, s32 arg1, u8 arg2) {
    s32 temp_v0;

    temp_v0 = func_global_asm_8060245C(arg0);
    if (arg0 == D_global_asm_807458DC[temp_v0]) {
        D_global_asm_8074593C[arg2].unk0[temp_v0] = arg1;
    }
}

f32 func_global_asm_80602D4C(s32 arg0) {
    u8 temp_v0 = func_global_asm_80602430(arg0);

    if (arg0 == D_global_asm_80770560[temp_v0]) {
        if (func_global_asm_80737E30(D_global_asm_8076BF20[temp_v0]) == 1) {
            return D_global_asm_80770568[temp_v0];
        }
    }
    return 0.0f;
}

void func_global_asm_80738320(void *arg0, s32 arg1);

void func_global_asm_80602DC4(s32 arg0, f32 arg1) {
    u8 sp27;
    sp27 = func_global_asm_80602430(arg0);
    if (arg0 == D_global_asm_807458DC[func_global_asm_8060245C(arg0)]) {
        if (arg0 == D_global_asm_80770560[sp27]) {
            func_global_asm_80738320(D_global_asm_8076BF20[sp27], func_global_asm_807383B0(D_global_asm_8076BF20[sp27]) * arg1);
        }
    }
}

#if 1 // NMDRAFT func_global_asm_80602E6C
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6710/func_global_asm_80602E6C.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
f32 func_global_asm_80602E6C(f32 arg0, f32 arg1, f32 arg2, u8 arg3, u8 arg4, f32 arg5) {
    f32 sp2C;
    f32 sp24;
    f32 sp20;
    f32 sp18;
    f32 temp_f16_138;
    f32 temp_f16_157;
    f32 temp_f16_338;
    f32 temp_f2_135;
    f32 temp_f2_154;
    f32 temp_f2_315;
    f32 var_f16_361;
    f32 var_f16_89;
    f64 temp_f0_191;
    f64 temp_f0_257;
    f64 temp_f2_92;
    f64 temp_f8_324;
    f64 var_f0_99;
    f64 var_f6_326;

    sp18 = 0.0f;
    sp2C = character_change_array->look_at_eye[0] - arg0;
    var_f16_89 = character_change_array->look_at_eye[1] - arg1;
    temp_f2_92 = (f64) arg5;
    sp24 = character_change_array->look_at_eye[2] - arg2;
    if (temp_f2_92 > 0.8) {
        var_f0_99 = temp_f2_92 - 0.8;
    } else {
        var_f0_99 = -(temp_f2_92 - 0.8);
    }
    if ((var_f0_99 < 0.1) && (var_f16_89 < 0.0f)) {
        var_f16_89 *= 20.0f;
    }
    D_global_asm_80770DE4 = sqrtf((sp2C * sp2C) + (var_f16_89 * var_f16_89) + (sp24 * sp24));
    if (temp_f2_92 >= 0.8) {
        temp_f2_135 = character_change_array->look_at_at_z - character_change_array->look_at_eye[2];
        temp_f16_138 = character_change_array->look_at_at_x - character_change_array->look_at_eye[0];
        sp18 = func_global_asm_80665E48(character_change_array->look_at_eye[1], 0.0f, character_change_array->look_at_at_y, sqrtf((temp_f2_135 * temp_f2_135) + (temp_f16_138 * temp_f16_138)));
        temp_f2_154 = arg2 - character_change_array->look_at_eye[2];
        temp_f16_157 = arg0 - character_change_array->look_at_eye[0];
        D_global_asm_80770DDC = func_global_asm_80665E48(character_change_array->look_at_eye[1], 0.0f, arg1, sqrtf((temp_f2_154 * temp_f2_154) + (temp_f16_157 * temp_f16_157))) - sp18;
        if (D_global_asm_80770DDC < 0.0f) {
            D_global_asm_80770DDC += 6.2831855f;
        }
        if (D_global_asm_80770DDC > 0.3926991f) {
            temp_f0_191 = (f64) D_global_asm_80770DDC;
            if (temp_f0_191 < 5.890486389398575) {
                D_global_asm_80770DE4 *= 1.0f - (func_global_asm_80612D1C((f32) (((temp_f0_191 * 4.0) / 7.0) + 2.942101601958275)) * 4.0f);
            }
        }
    }
    D_global_asm_80770DDC = func_global_asm_80665E48(character_change_array->look_at_eye[0], character_change_array->look_at_eye[2], arg0, arg2) - character_change_array->unk2C4;
    if (D_global_asm_80770DDC < 0.0f) {
        D_global_asm_80770DDC += 6.2831855f;
    }
    if (D_global_asm_80770DDC > 0.7853982f) {
        temp_f0_257 = (f64) D_global_asm_80770DDC;
        if ((temp_f0_257 < 5.497787296772003) && ((f64) sp18 < 4.0)) {
            D_global_asm_80770DE4 *= 1.0f - (func_global_asm_80612D1C((f32) (((2.0 * temp_f0_257) / 3.0) + 2.617993950843811)) * arg5);
        }
    }
    if (D_global_asm_80770DE4 < 1.0f) {
        D_global_asm_80770DE4 = 1.0f;
    }
    temp_f2_315 = (f32) (arg4 * 0xFA0);
    temp_f8_324 = (f64) (temp_f2_315 / sqrtf(D_global_asm_80770DE4)) - (((f64) temp_f2_315 * 0.12909946) - 32767.0);
    var_f6_326 = (f64) arg3;
    if ((s32) arg3 < 0) {
        var_f6_326 += 4294967296.0;
    }
    temp_f16_338 = (f32) (temp_f8_324 * var_f6_326 * 0.00392156862745098);
    if (temp_f16_338 < 10.0f) {
        return 0.0f;
    }
    sp20 = temp_f16_338;
    D_global_asm_80770DE0 = func_global_asm_80612D10(D_global_asm_80770DDC);
    var_f16_361 = temp_f16_338;
    D_global_asm_80770DDC = (f32) ((f64) (1.0f - func_global_asm_80612D1C(D_global_asm_80770DDC)) * 63.5);
    if (var_f16_361 < 10.0f) {
        return 0.0f;
    }
    if (var_f16_361 > 32767.0f) {
        var_f16_361 = 32767.0f;
    }
    return var_f16_361;
}
#endif

extern f32 D_global_asm_80770DDC;
extern f32 D_global_asm_80770DE0;
extern f32 D_80770DE4;

f32 func_global_asm_80602E6C(f32 arg0, f32 arg1, f32 arg2, u8 arg3, u8 arg4, f32 arg5);

/*
f32 func_global_asm_80602E6C(f32 arg0, f32 arg1, f32 arg2, u8 arg3, u8 arg4, f32 arg5) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 sp18;
    f32 temp_f16_3;
    f32 temp_f2_4;
    f64 temp_f0;
    f64 temp_f8;
    f64 var_f0;

    sp18 = 0.0f;
    dx = character_change_array->look_at_eye_x - arg0;
    dy = character_change_array->look_at_eye_y - arg1;
    dz = character_change_array->look_at_eye_z - arg2;
    if (0.8 < arg5) {
        var_f0 = arg5 - 0.8;
    } else {
        var_f0 = -(arg5 - 0.8);
    }
    if ((var_f0 < 0.1) && (dy < 0.0f)) {
        dy *= 20.0f;
    }
    D_global_asm_80770DE4 = sqrtf(SQ(dx) + SQ(dy) + SQ(dz));
    if (0.8 <= arg5) {
        dz = character_change_array->look_at_at_z - character_change_array->look_at_eye_z;
        dx = character_change_array->look_at_at_x - character_change_array->look_at_eye_x;
        sp18 = func_global_asm_80665E48(character_change_array->look_at_eye_y, 0.0f, character_change_array->look_at_at_y, sqrtf(SQ(dz) + SQ(dx)));
        dz = arg2 - character_change_array->look_at_eye_z;
        dx = arg0 - character_change_array->look_at_eye_x;
        D_global_asm_80770DDC = func_global_asm_80665E48(character_change_array->look_at_eye_y, 0.0f, arg1, sqrtf(SQ(dz) + SQ(dx))) - sp18;
        if (D_global_asm_80770DDC < 0.0f) {
            D_global_asm_80770DDC += MATH_2PI_F;
        }
        if (0.3926991 < D_global_asm_80770DDC) {
            temp_f0 = D_global_asm_80770DDC;
            if (temp_f0 < 5.890486389398575) {
                D_80770DE4 *= 1.0f - (func_global_asm_80612D1C(((temp_f0 * 4.0) / 7.0) + 2.942101601958275) * 4.0f);
            }
        }
    }
    D_global_asm_80770DDC = func_global_asm_80665E48(character_change_array->look_at_eye_x, character_change_array->look_at_eye_z, arg0, arg2) - character_change_array->unk2C4;
    if (D_global_asm_80770DDC < 0.0f) {
        D_global_asm_80770DDC += MATH_2PI_F;
    }
    if (0.7853982 < D_global_asm_80770DDC) {
        if ((D_global_asm_80770DDC < 5.497787296772003) && (sp18 < 4.0)) {
            D_80770DE4 *= 1.0f - (func_global_asm_80612D1C(((2.0 * D_global_asm_80770DDC) / 3.0) + 2.617993950843811) * arg5);
        }
    }
    if (D_80770DE4 < 1.0f) {
        D_global_asm_80770DE4 = 1.0f;
    }
    temp_f2_4 = arg4 * 4000;
    temp_f8 = (temp_f2_4 / sqrtf(D_80770DE4)) - ((temp_f2_4 * 0.12909946) - 32767.0);
    temp_f16_3 = temp_f8 * arg3 * 0.00392156862745098;
    if (temp_f16_3 < 10.0f) {
        return 0.0f;
    }
    D_global_asm_80770DE0 = func_global_asm_80612D10(D_global_asm_80770DDC);
    D_global_asm_80770DDC = (1.0f - func_global_asm_80612D1C(D_global_asm_80770DDC)) * 63.5;
    if (temp_f16_3 < 10.0f) {
        return 0.0f;
    }
    if (32767.0 < temp_f16_3) {
        temp_f16_3 = 32767.0;
    }
    return temp_f16_3;
}
*/

extern f32 D_global_asm_80770DDC;
extern f32 D_global_asm_80770DE0;
extern f32 D_global_asm_80770DE8;
extern f32 D_global_asm_80770DEC;
extern f32 D_global_asm_80770DF0;
extern f32 D_global_asm_80770DF4;

f32 func_global_asm_80603340(f32 arg0, f32 arg1, f32 arg2, u8 arg3, u8 arg4, f32 arg5) {
    f32 temp_f0;
    f32 temp_f2;

    temp_f0 = func_global_asm_80602E6C(arg0, arg1, arg2, arg3, arg4, arg5);
    if (temp_f0 < 10.0f) {
        return 0.0f;
    }
    temp_f2 = D_global_asm_80770DDC * 0.007874015748031496;
    D_global_asm_80770DE8 += temp_f0 * temp_f2;
    D_global_asm_80770DEC += temp_f0 * (1.0f - temp_f2);
    if (D_global_asm_80770DE0 > 0.0f) {
        D_global_asm_80770DF0 += temp_f0 * D_global_asm_80770DE0;
    }
    if (D_global_asm_80770DE0 < 0.0f) {
        D_global_asm_80770DF4 -= temp_f0 * D_global_asm_80770DE0;
    }
    return temp_f0;
}

// Jumptable, doable, decent progress
#if 1 // NMDRAFT func_global_asm_80603450
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6710/func_global_asm_80603450.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_80745BDD;
extern u32 D_global_asm_80767CC0;

void func_global_asm_80603450(void) {
    s8 spE7;
    u8 spE5;
    f32 spD0;
    f32 spCC;
    s32 spC8;
    MusicCylData *spC0;
    s32 spBC;
    f32 *sp9C;
    f32 *sp80;
    MusicCylData *temp_s0_1549;
    MusicCylData *temp_s0_480;
    MusicCylData *temp_s0_607;
    MusicCylData *temp_s1_346;
    SoundState **temp_s5_1158;
    SoundState *temp_s0_1168;
    Struct80745B28 *temp_s1_980;
    f32 *temp_s2_1298;
    f32 *temp_v0_1153;
    f32 *temp_v1_1299;
    f32 temp_f0_1383;
    f32 temp_f12_358;
    f32 temp_f14_360;
    f32 temp_f20_822;
    f32 temp_f22_825;
    f32 temp_f2_400;
    f32 var_f20_1330;
    f32 var_f20_1568;
    f32 var_f20_339;
    f32 var_f20_473;
    f32 var_f22_329;
    f32 var_f22_685;
    f32 var_f22_912;
    f32 var_f2_1356;
    f32 var_f2_1403;
    f64 var_f0_702;
    f64 var_f0_804;
    f64 var_f4_1492;
    f64 var_f4_1513;
    f64 var_f6_713;
    s16 temp_a1_1063;
    s16 temp_s0_1177;
    s16 temp_v0_367;
    s16 temp_v0_490;
    s16 temp_v0_946;
    s16 var_s0_849;
    s16 var_s0_951;
    s16 var_s2_892;
    s16 var_s4_914;
    s32 temp_a0_1470;
    s32 var_a0_894;
    s32 var_a2_1203;
    s32 var_s1_193;
    s32 var_t2_1533;
    s8 var_s0_321;
    u16 temp_t4_1214;
    u32 *temp_v1_1079;
    u32 temp_lo_1073;
    u32 temp_v1_888;
    u8 temp_t9_697;
    u8 temp_v0_655;
    void *temp_v0_965;

    spE7 = -1;
    spE5 = 0;
    if (current_map >= 0x38) {
        var_s1_193 = 3;
        if (current_map != MAP_TRAINING_GROUNDS) {
            goto block_20;
        }
        spC0 = D_global_asm_8074627C;
    } else {
        switch (current_map) {
        case MAP_JAPES:
            var_s1_193 = 7;
            spC0 = D_global_asm_80745F74;
            break;
        case MAP_AZTEC:
            var_s1_193 = 4;
            spC0 = D_global_asm_80745FD8;
            break;
        case MAP_GALLEON:
            var_s1_193 = 3;
            spC0 = D_global_asm_80746010;
            break;
        case MAP_GALLEON_SEAL_RACE:
            var_s1_193 = 4;
            spC0 = D_global_asm_8074603C;
            break;
        case MAP_FACTORY:
            var_s1_193 = 4;
            spC0 = D_global_asm_80746074;
            break;
        case MAP_AZTEC_BEETLE_RACE:
            var_s1_193 = 4;
            spC0 = D_global_asm_807460AC;
            break;
        case MAP_FACTORY_CAR_RACE:
            var_s1_193 = 0xA;
            spC0 = D_global_asm_807460E4;
            break;
        case MAP_FUNGI_MINECART:
            var_s1_193 = 7;
            spC0 = D_global_asm_807461E0;
            break;
        case MAP_DK_ISLES_OVERWORLD:
            var_s1_193 = 4;
            spC0 = D_global_asm_80746244;
            break;
        case MAP_FUNGI:
            spC0 = D_global_asm_80746170;
            var_s1_193 = 8;
            if (extra_player_info_pointer->unk1F0 & 0x100000) {
                func_global_asm_80602B60(0x44, 0U);
                if ((f64) func_global_asm_80602D4C(0x44) < 0.1) {
                    playSong(MUSIC_70_FUNGI_FOREST_NIGHT, 1.0f);
                }
            } else {
                func_global_asm_80602B60(0x46, 0U);
                if ((f64) func_global_asm_80602D4C(0x46) < 0.1) {
                    playSong(MUSIC_68_FUNGI_FOREST_DAY, 1.0f);
                }
            }
            break;
        default:
block_20:
            var_s1_193 = 0;
            break;
        }
    }
    if ((var_s1_193 != 0) && (D_global_asm_80745650 != 0) && (var_s0_321 = 0, (D_global_asm_80745654 == 0))) {
        D_global_asm_80770DD4 = 1000000.0f;
        var_f22_329 = 0.0f;
        if (var_s1_193 > 0) {
            var_f20_339 = spD0;
            do {
                temp_s1_346 = &spC0[var_s0_321];
                temp_f12_358 = character_change_array->look_at_eye[0] - (f32) temp_s1_346->position.f[0];
                temp_f14_360 = character_change_array->look_at_eye[2] - (f32) temp_s1_346->position.f[2];
                if (temp_s1_346->unk6 == -1) {
                    D_global_asm_80770DE4 = sqrtf((temp_f12_358 * temp_f12_358) + (temp_f14_360 * temp_f14_360));
                    temp_v0_367 = temp_s1_346->range;
                    if (D_global_asm_80770DE4 < (f32) (temp_v0_367 - 0x14)) {
                        playSong((enum music_e) temp_s1_346->enter_song, 1.0f);
                    } else if ((f32) temp_v0_367 < D_global_asm_80770DE4) {
                        func_global_asm_80602B60((s32) temp_s1_346->enter_song, 0U);
                    }
                } else {
                    temp_f2_400 = character_change_array->look_at_eye[1] - (f32) temp_s1_346->position.f[1];
                    D_global_asm_80770DE4 = sqrtf((temp_f12_358 * temp_f12_358) + (temp_f2_400 * temp_f2_400) + (temp_f14_360 * temp_f14_360));
                    if ((var_s0_321 == 0) || (D_global_asm_80770DE4 < D_global_asm_80770DD4)) {
                        spE7 = var_s0_321;
                        D_global_asm_80770DD4 = D_global_asm_80770DE4;
                        var_f20_339 = (f32) ((((f64) func_global_asm_80611BB4(temp_f12_358, temp_f14_360) * 4096.0) / 6.2831854820251465) - (f64) temp_s1_346->unk6);
                    }
                }
                var_s0_321 = (s8) (s16) (var_s0_321 + 1);
                D_global_asm_80770DE8 = 32767.0f - ((D_global_asm_80770DE4 - 50.0f) * 120.0f);
                if (D_global_asm_80770DE8 > 32767.0f) {
                    D_global_asm_80770DE8 = 32767.0f;
                }
                if (D_global_asm_80770DE8 < 0.0f) {
                    D_global_asm_80770DE8 = 0.0f;
                }
                var_f22_329 += D_global_asm_80770DE8;
            } while (var_s0_321 < var_s1_193);
            spD0 = var_f20_339;
        }
        var_f20_473 = spD0;
        D_global_asm_80770DE4 = D_global_asm_80770DD4;
        if ((spE7 >= 0) && (temp_s0_480 = &spC0[spE7], (D_global_asm_80770DE4 < (f32) temp_s0_480->range))) {
            temp_v0_490 = temp_s0_480->unk6;
            if (temp_v0_490 >= 0x1001) {
                D_global_asm_80770DC9 = temp_v0_490 & 1;
            } else {
                if (var_f20_473 > 2048.0f) {
                    var_f20_473 -= 4096.0f;
                }
                if (var_f20_473 < -2048.0f) {
                    var_f20_473 += 4096.0f;
                }
                if ((var_f20_473 < 1024.0f) && (var_f20_473 > -1024.0f)) {
                    if (D_global_asm_80770DCB != 0) {
                        D_global_asm_80770DC9 = 1;
                    }
                } else {
                    D_global_asm_80770DCB = 1;
                    D_global_asm_80770DC9 = 0;
                    playSong((enum music_e) temp_s0_480->leave_song, 1.0f);
                }
            }
            if (D_global_asm_80770DC9 != 0) {
                D_global_asm_80770DC8 = temp_s0_480->unkA;
            } else {
                D_global_asm_80770DC8 = 0;
            }
            D_global_asm_80770DD9 = temp_s0_480->enter_song;
        } else {
            D_global_asm_80770DCB = 0;
        }
        if (D_global_asm_80745838 != 0) {
            goto block_65;
        }
        if (D_global_asm_80770DC9 != 0) {
            var_f22_329 = 32767.0f;
        } else {
            if (var_f22_329 > 32767.0f) {
                var_f22_329 = 32767.0f;
            }
            if (var_f22_329 < 500.0f) {
block_65:
                var_f22_329 = 0.0f;
            }
        }
        if (D_global_asm_80770DD8.unk1 == 0xFF) {
            temp_s0_607 = &spC0[spE7];
            D_global_asm_80770DD8.unk1 = temp_s0_607->enter_song;
            D_global_asm_80770DC8 = temp_s0_607->unkA;
            if (D_global_asm_80770DC9 == 0) {
                playSong((enum music_e) temp_s0_607->leave_song, 1.0f);
            }
        }
        if ((D_global_asm_80770DC9 != 0) && (D_global_asm_80770DD8.unk1 != 0)) {
            playSong((enum music_e) D_global_asm_80770DD8.unk1, 1.0f);
        } else if (D_global_asm_80745838 != 0) {
            func_global_asm_8060A60C(0, 1.0f);
        } else {
            func_global_asm_80602B60((s32) D_global_asm_80770DD8.unk1, 0U);
        }
        D_global_asm_80770DCA = D_global_asm_80770DC9;
        if (var_f22_329 != 0.0f) {
            temp_v0_655 = spC0[spE7].ambient_song;
            if (temp_v0_655 != 0) {
                playSong((enum music_e) temp_v0_655, 1.0f);
            }
        }
        if (M2C_FIELD(D_global_asm_80770560, u8 *, 2) == 0x26) {
            func_global_asm_8060A634(2, (f32) ((f64) var_f22_329 / 32767.0));
        }
        var_f22_685 = ((var_f22_329 - 28384.0f) * 100.0f) / 4383.0f;
        if (var_f22_685 < 0.0f) {
            var_f22_685 = 0.0f;
        }
        temp_t9_697 = *(&D_global_asm_80745BDD + (current_map * 4));
        var_f0_702 = (f64) temp_t9_697;
        if ((s32) temp_t9_697 < 0) {
            var_f0_702 += 4294967296.0;
        }
        var_f6_713 = (f64) D_global_asm_80770DC8;
        if ((s32) D_global_asm_80770DC8 < 0) {
            var_f6_713 += 4294967296.0;
        }
        D_global_asm_8077058E = (u8) (u32) (f32) ((((255.0 - var_f0_702) * (var_f6_713 / 127.0) * (f64) var_f22_685) / 255.0) + var_f0_702);
    } else {
        D_global_asm_8077058E = *(&D_global_asm_80745BDD + (current_map * 4));
    }
    if (D_global_asm_80745838 != 0) {
        D_global_asm_8077058E = 0xFF;
    }
    if (D_global_asm_8077058D != D_global_asm_8077058E) {
        var_f0_804 = (f64) D_global_asm_8077058E;
        if ((s32) D_global_asm_8077058E < 0) {
            var_f0_804 += 4294967296.0;
        }
        temp_f20_822 = (f32) ((var_f0_804 * 0.3) / 255.0);
        temp_f22_825 = (f32) (((var_f0_804 * 0.35) / 255.0) + 1.0);
        if (current_map == MAP_AZTEC_BEETLE_RACE) {
            if (D_global_asm_8077058E != 0) {
                func_global_asm_8060A634(0, 1.0f);
            } else {
                func_global_asm_8060A634(0, 0.6f);
            }
            func_global_asm_807381D8(*D_global_asm_8076BF20, temp_f20_822, temp_f22_825);
        }
        var_s0_849 = 0;
        do {
            if (D_global_asm_80745658[D_global_asm_80770560[var_s0_849]] & 1) {
                func_global_asm_807381D8(D_global_asm_8076BF20[var_s0_849], temp_f20_822, temp_f22_825);
            } else {
                func_global_asm_807381D8(D_global_asm_8076BF20[var_s0_849], 0.0f, 1.0f);
            }
            var_s0_849 += 1;
        } while (var_s0_849 < 4);
        D_global_asm_8077058D = D_global_asm_8077058E;
    }
    temp_v1_888 = global_properties_bitfield;
    spC8 = func_global_asm_8062F388(&spBC);
    var_s2_892 = 0;
    var_a0_894 = temp_v1_888 & 2;
    do {
        D_global_asm_80770DE8 = 0.0f;
        D_global_asm_80770DEC = 0.0f;
        D_global_asm_80770DF0 = 0.0f;
        D_global_asm_80770DF4 = 0.0f;
        if ((var_a0_894 != 0) || !(temp_v1_888 & 0x10)) {
            var_f22_912 = 0.0f;
            var_s4_914 = var_s2_892 + 1;
        } else {
            if (var_s2_892 == 0xB) {
                var_s4_914 = var_s2_892 + 1;
                if (isFlagSet(0x302, 0U) != 0) {
                    goto block_123;
                }
            }
            if (var_s2_892 == 0xD) {
                var_s4_914 = var_s2_892 + 1;
                if (isFlagSet(0x4C, 0U) != 0) {
                    goto block_123;
                }
            }
            temp_v0_946 = spC8 - 1;
            var_s0_951 = temp_v0_946;
            if (var_s2_892 == 1) {
                func_global_asm_80664044(1U, 0xFFU, 0xC8U, 0.3f);
            }
            if (temp_v0_946 >= 0) {
                do {
                    temp_v0_965 = spBC + (var_s0_951 * 8);
                    if ((var_s2_892 + 1) == M2C_FIELD(temp_v0_965, u8 *, 7)) {
                        temp_s1_980 = &D_global_asm_80745B28[var_s2_892];
                        func_global_asm_80603340((f32) M2C_FIELD(temp_v0_965, s16 *, 0), (f32) M2C_FIELD(temp_v0_965, s16 *, 2), (f32) M2C_FIELD(temp_v0_965, s16 *, 4), (u32) ((f64) (temp_s1_980->unk2 * M2C_FIELD(temp_v0_965, u8 *, 6)) / 255.0) & 0xFF, (u8) (s32) temp_s1_980->unk3, temp_s1_980->unk4);
                    }
                    var_s0_951 -= 1;
                } while (var_s0_951 >= 0);
            }
            var_f22_912 = D_global_asm_80770DE8 + D_global_asm_80770DEC;
            var_s4_914 = var_s2_892 + 1;
            if (var_f22_912 > 32767.0f) {
                var_f22_912 = 32767.0f;
            }
            if (var_f22_912 < 500.0f) {
block_123:
                var_f22_912 = 0.0f;
            }
        }
        temp_a1_1063 = D_global_asm_80745B28[var_s2_892].unk0;
        if (temp_a1_1063 == 0x1E) {
            temp_lo_1073 = (u32) D_global_asm_80767CC0 / 12U;
            temp_v1_1079 = &D_global_asm_80770E38[var_s2_892];
            var_f22_912 = (f32) ((f64) var_f22_912 * 0.6);
            if (temp_lo_1073 != *temp_v1_1079) {
                *temp_v1_1079 = temp_lo_1073;
                if (var_f22_912 > 10.0f) {
                    func_global_asm_80737638((ALBank *) D_global_asm_8076D1F8, temp_a1_1063, (u32) var_f22_912 & 0xFFFF, 0x3FU, 0.4f, 0U, (struct sndstate **) &D_global_asm_80770DF8[var_s2_892]);
                    D_global_asm_80770EB8[var_s2_892] = var_f22_912 + 1.0f;
                    D_global_asm_80770EF8[var_s2_892] = 300.0f;
                }
            }
        }
        temp_v0_1153 = &D_global_asm_80770EB8[var_s2_892];
        temp_s5_1158 = &D_global_asm_80770DF8[var_s2_892];
        sp9C = temp_v0_1153;
        if ((var_f22_912 != *temp_v0_1153) || (*temp_s5_1158 == NULL)) {
            temp_s0_1168 = *temp_s5_1158;
            if (var_f22_912 > 10.0f) {
                if (temp_s0_1168 == NULL) {
                    temp_s0_1177 = D_global_asm_80745B28[var_s2_892].unk0;
                    if (M2C_ERROR(/* cfc1 */) & 0x78) {
                        if (!(M2C_ERROR(/* cfc1 */) & 0x78)) {
                            var_a2_1203 = (s32) (var_f22_912 - 2.1474836e9f) | 0x80000000;
                        } else {
                            goto block_135;
                        }
                    } else {
                        var_a2_1203 = (s32) var_f22_912;
                        if (var_a2_1203 < 0) {
block_135:
                            var_a2_1203 = -1;
                        }
                    }
                    temp_t4_1214 = var_a2_1203 & 0xFFFF;
                    if (temp_s0_1177 < 0x800) {
                        func_global_asm_80737638((ALBank *) D_global_asm_8076D1F8, temp_s0_1177, temp_t4_1214, 0x3FU, D_global_asm_80745B28[var_s2_892].unk8, 0U, (struct sndstate **) temp_s5_1158);
                    } else {
                        func_global_asm_80737638((ALBank *) D_global_asm_8076D1FC, (s16) (temp_s0_1177 - 0x7FF), temp_t4_1214, 0x3FU, D_global_asm_80745B28[var_s2_892].unk8, 0U, (struct sndstate **) temp_s5_1158);
                    }
                    D_global_asm_80770E78[var_s2_892] = 0.0f;
                    D_global_asm_80770EF8[var_s2_892] = 255.0f;
                }
                if ((s32) *temp_s5_1158 != 0) {
                    func_global_asm_80737AC4((s32) *temp_s5_1158, 8, (s32) var_f22_912);
                }
                if (D_global_asm_80770DF0 < D_global_asm_80770DF4) {
                    spE5 = 0x80;
                }
                if ((s32) *temp_s5_1158 != 0) {
                    func_global_asm_80737AC4((s32) *temp_s5_1158, 0x100, (s32) spE5);
                }
            } else if (temp_s0_1168 != NULL) {
                func_global_asm_80737924(temp_s0_1168);
            }
            *sp9C = var_f22_912;
        }
        if ((s32) *temp_s5_1158 != 0) {
            temp_s2_1298 = &D_global_asm_80770EF8[var_s2_892];
            temp_v1_1299 = &D_global_asm_80770E78[var_s2_892];
            if (D_global_asm_80770DE8 > 32767.0f) {
                D_global_asm_80770DE8 = 32767.0f;
            }
            if (D_global_asm_80770DEC > 32767.0f) {
                D_global_asm_80770DEC = 32767.0f;
            }
            if (D_global_asm_80770DEC < D_global_asm_80770DE8) {
                if (D_global_asm_80770DE8 > 0.0f) {
                    var_f20_1330 = (f32) (127.0 - (((f64) D_global_asm_80770DEC * 63.5) / (f64) D_global_asm_80770DE8));
                } else {
                    goto block_162;
                }
            } else if (D_global_asm_80770DEC > 0.0f) {
                var_f20_1330 = (f32) (((f64) D_global_asm_80770DE8 * 63.5) / (f64) D_global_asm_80770DEC);
            } else {
block_162:
                var_f20_1330 = 0.0f;
            }
            if (D_global_asm_80745838 != 0) {
                var_f2_1356 = (f32) ((f64) D_global_asm_80745B28[var_s2_892].unk8 * 0.5);
            } else if ((D_global_asm_80770DC9 != 0) && (D_global_asm_80745B28[var_s2_892].unk0 == 0x106)) {
                var_f2_1356 = (f32) (1.0 / (((f64) D_global_asm_80770DD4 / 800.0) + 1.0));
            } else {
                var_f2_1356 = D_global_asm_80745B28[var_s2_892].unk8;
            }
            temp_f0_1383 = *temp_s2_1298;
            spCC = var_f2_1356;
            if (var_f20_1330 != temp_f0_1383) {
                if (temp_f0_1383 != 255.0f) {
                    if (temp_f0_1383 < var_f20_1330) {
                        var_f2_1403 = temp_f0_1383 + 8.0f;
                        if (var_f2_1403 < var_f20_1330) {
                            goto block_175;
                        }
                    } else {
                        var_f2_1403 = temp_f0_1383 - 8.0f;
                        if (var_f20_1330 < var_f2_1403) {
block_175:
                            var_f20_1330 = var_f2_1403;
                        }
                    }
                }
                sp80 = temp_v1_1299;
                func_global_asm_80737AC4((s32) *temp_s5_1158, 4, (s32) var_f20_1330);
                *temp_s2_1298 = var_f20_1330;
            }
            if (spCC != *temp_v1_1299) {
                sp80 = temp_v1_1299;
                func_global_asm_80737AC4((s32) *temp_s5_1158, 0x10, M2C_BITWISE(s32, spCC));
                *temp_v1_1299 = spCC;
            }
        }
        var_s2_892 = var_s4_914;
        var_a0_894 = global_properties_bitfield & 2;
    } while (var_s4_914 < 0xF);
    if ((var_a0_894 != 0) || !(global_properties_bitfield & 0x10)) {
        D_global_asm_8077058C = 0;
    }
    if (D_global_asm_8077058C != 0) {
        temp_a0_1470 = D_global_asm_807457DC;
        if (temp_a0_1470 == 0) {
            func_global_asm_80737638((ALBank *) D_global_asm_8076D1F8, 0x125, 0U, 0x3FU, 1.0f, 0U, (struct sndstate **) &D_global_asm_807457DC);
        }
        if (temp_a0_1470 != 0) {
            var_f4_1492 = (f64) D_global_asm_8077058C;
            if ((s32) D_global_asm_8077058C < 0) {
                var_f4_1492 += 4294967296.0;
            }
            func_global_asm_80737AC4(temp_a0_1470, 8, (s32) ((var_f4_1492 * 10767.0) / 255.0));
            var_f4_1513 = (f64) D_global_asm_8077058E;
            if ((s32) D_global_asm_8077058E < 0) {
                var_f4_1513 += 4294967296.0;
            }
            var_t2_1533 = 0;
            spCC = (f32) (1.0 - ((var_f4_1513 * 0.5) / 255.0));
            if (D_global_asm_80770DD4 < 1000.0f) {
                var_t2_1533 = 1;
            }
            if (D_global_asm_80770DC9 & var_t2_1533) {
                temp_s0_1549 = &spC0[spE7];
                var_f20_1568 = func_global_asm_80665E48(character_change_array->look_at_eye[0], character_change_array->look_at_eye[2], (f32) temp_s0_1549->position.f[0], (f32) temp_s0_1549->position.f[2]) - character_change_array->unk2C4;
                if (var_f20_1568 < 0.0f) {
                    var_f20_1568 += 6.2831855f;
                }
                if ((var_f20_1568 > 1.5707964f) && ((f64) var_f20_1568 < 4.71238911151886)) {
                    D_global_asm_80770DD0 = 128.0f;
                } else {
                    D_global_asm_80770DD0 = 0.0f;
                }
                D_global_asm_80770DCC = (f32) ((f64) (1.0f - func_global_asm_80612D1C(var_f20_1568)) * 63.5);
            } else {
                D_global_asm_80770DCC = 64.0f;
            }
            func_global_asm_80737AC4(D_global_asm_807457DC, 0x10, M2C_BITWISE(s32, spCC));
            func_global_asm_80737AC4(D_global_asm_807457DC, 0x100, (s32) D_global_asm_80770DD0);
            func_global_asm_80737AC4(D_global_asm_807457DC, 4, (s32) D_global_asm_80770DCC);
        }
    } else if (D_global_asm_807457DC != 0) {
        func_global_asm_80737924((SoundState *) D_global_asm_807457DC);
    }
}
/* Warning: struct N_PVoice_s is not defined (only forward-declared) */
#endif

typedef struct MusicCylData {
    tuple_s position;
    s16 unk6;
    s16 range;
    u8 unkA;
    u8 enter_song;
    u8 leave_song;
    u8 ambient_song;
} MusicCylData;

typedef struct Struct80745B28 {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    f32 unk4;
    f32 unk8;
} Struct80745B28;

typedef struct Struct80603450_0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 unk7;
} Struct80603450_0;

void func_global_asm_80737924(SoundState *);
extern s32 D_global_asm_807457DC;
extern u8 D_global_asm_80745838;
extern Struct80745B28 D_global_asm_80745B28[];
extern MapSongData D_global_asm_80745BDC[];
extern MusicCylData D_global_asm_80745F74[7];
extern MusicCylData D_global_asm_80745FD8[4];
extern MusicCylData D_global_asm_80746010[3];
extern MusicCylData D_global_asm_8074603C[4];
extern MusicCylData D_global_asm_80746074[4];
extern MusicCylData D_global_asm_807460AC[4];
extern MusicCylData D_global_asm_807460E4[10];
extern MusicCylData D_global_asm_80746170[8];
extern MusicCylData D_global_asm_807461E0[7];
extern MusicCylData D_global_asm_80746244[4];
extern MusicCylData D_global_asm_8074627C[3];
extern void *D_global_asm_8076D1F8;
extern void *D_global_asm_8076D1FC;
extern u8 D_global_asm_8077058C;
extern u8 D_global_asm_8077058D;
extern u8 D_global_asm_8077058E;
extern u8 D_global_asm_80770DC8;
extern u8 D_global_asm_80770DCA;
extern u8 D_global_asm_80770DCB;
extern f32 D_global_asm_80770DCC;
extern f32 D_global_asm_80770DD0;
extern f32 D_global_asm_80770DD4;
extern u8 D_global_asm_80770DD9;
extern SoundState *D_global_asm_80770DF8[];
extern u32 D_global_asm_80770E38[];
extern f32 D_global_asm_80770E78[];
extern f32 D_global_asm_80770EB8[];
extern f32 D_global_asm_80770EF8[];
extern f32 D_global_asm_80770DE4;

#define func_global_asm_80737AC4_f32(a, b, c) func_global_asm_80737AC4(a, b, *(s32*)(&c))

/*
void func_global_asm_80603450(void) {
    s8 spE7;
    u8 temp;
    u8 spE5;
    f32 spCC;
    s32 spC8;
    MusicCylData *spC0;
    Struct80603450_0 *spBC;
    f32 temp_f0;
    f32 dx;
    f32 dz;
    f32 dy;
    f32 var_f20;
    f32 var_f22;
    f32 var_f2;
    s16 temp_a1;
    s16 temp_v0;
    s16 j;
    SoundState *temp_s0_3;
    s32 var_s1;
    s32 var_t2;
    s16 i;
    u32 temp_lo;

    spE7 = -1;
    spE5 = 0;
    switch (current_map) {
    case MAP_JAPES:
        var_s1 = ARRAY_COUNT(D_global_asm_80745F74);
        spC0 = &D_global_asm_80745F74;
        break;
    case MAP_AZTEC:
        var_s1 = ARRAY_COUNT(D_global_asm_80745FD8);
        spC0 = &D_global_asm_80745FD8;
        break;
    case MAP_GALLEON:
        var_s1 = ARRAY_COUNT(D_global_asm_80746010);
        spC0 = &D_global_asm_80746010;
        break;
    case MAP_GALLEON_SEAL_RACE:
        var_s1 = ARRAY_COUNT(D_global_asm_8074603C);
        spC0 = &D_global_asm_8074603C;
        break;
    case MAP_FACTORY:
        var_s1 = ARRAY_COUNT(D_global_asm_80746074);
        spC0 = &D_global_asm_80746074;
        break;
    case MAP_AZTEC_BEETLE_RACE:
        var_s1 = ARRAY_COUNT(D_global_asm_807460AC);
        spC0 = &D_global_asm_807460AC;
        break;
    case MAP_FACTORY_CAR_RACE:
        var_s1 = ARRAY_COUNT(D_global_asm_807460E4);
        spC0 = &D_global_asm_807460E4;
        break;
    case MAP_FUNGI_MINECART:
        var_s1 = ARRAY_COUNT(D_global_asm_807461E0);
        spC0 = &D_global_asm_807461E0;
        break;
    case MAP_DK_ISLES_OVERWORLD:
        var_s1 = ARRAY_COUNT(D_global_asm_80746244);
        spC0 = &D_global_asm_80746244;
        break;
    case MAP_TRAINING_GROUNDS:
        var_s1 = ARRAY_COUNT(D_global_asm_8074627C);
        spC0 = &D_global_asm_8074627C;
        break;
    case MAP_FUNGI:
        spC0 = &D_global_asm_80746170;
        var_s1 = ARRAY_COUNT(D_global_asm_80746170);
        if (extra_player_info_pointer->unk1F0 & 0x100000) {
            func_global_asm_80602B60(0x44, 0U);
            if (func_global_asm_80602D4C(0x44) < 0.1) {
                playSong(MUSIC_70_FUNGI_FOREST_NIGHT, 1.0f);
            }
        } else {
            func_global_asm_80602B60(0x46, 0U);
            if (func_global_asm_80602D4C(0x46) < 0.1) {
                playSong(MUSIC_68_FUNGI_FOREST_DAY, 1.0f);
            }
        }
        break;
    default:
        var_s1 = 0;
        break;
    }
    if ((var_s1 != 0) && (D_global_asm_80745650) && (D_global_asm_80745654 == 0)) {
        D_global_asm_80770DD4 = 1000000.0f;
        var_f22 = 0.0f;
        for (i = 0; i < var_s1;) {
            dx = character_change_array->look_at_eye_x - spC0[i].position.x;
            dz = character_change_array->look_at_eye_z - spC0[i].position.z;
            if (spC0[i].unk6 == -1) {
                D_global_asm_80770DE4 = sqrtf(SQ(dx) + SQ(dz));
                temp_v0 = spC0[i].range;
                if (D_global_asm_80770DE4 < temp_v0 - 0x14) {
                    playSong(spC0[i].enter_song, 1.0f);
                } else if (temp_v0 < D_global_asm_80770DE4) {
                    func_global_asm_80602B60(spC0[i].enter_song, 0U);
                }
            } else {
                dy = character_change_array->look_at_eye_y - spC0[i].position.y;
                D_global_asm_80770DE4 = sqrtf(SQ(dx) + SQ(dy) + SQ(dz));
                if ((i == 0) || (D_global_asm_80770DE4 < D_global_asm_80770DD4)) {
                    spE7 = i;
                    D_global_asm_80770DD4 = D_global_asm_80770DE4;
                    var_f20 = ((func_global_asm_80611BB4(dx, dz) * 4096.0) / TWO_PI) - spC0[i].unk6;
                }
            }
            i++;
            D_global_asm_80770DE8 = 32767.0f - ((D_global_asm_80770DE4 - 50.0f) * 120.0f);
            if (D_global_asm_80770DE8 > 32767.0f) {
                D_global_asm_80770DE8 = 32767.0f;
            }
            if (D_global_asm_80770DE8 < 0.0f) {
                D_global_asm_80770DE8 = 0.0f;
            }
            var_f22 += D_global_asm_80770DE8;
        }
        D_global_asm_80770DE4 = D_global_asm_80770DD4;
        if ((spE7 >= 0) && ((D_global_asm_80770DE4 < spC0[spE7].range))) {
            if (spC0[spE7].unk6 >= 0x1001) {
                D_global_asm_80770DC9 = spC0[spE7].unk6 & 1;
            } else {
                if (var_f20 > 2048.0f) {
                    var_f20 -= 4096.0f;
                }
                if (var_f20 < -2048.0f) {
                    var_f20 += 4096.0f;
                }
                if ((var_f20 < 1024.0f) && (var_f20 > -1024.0f)) {
                    if (D_global_asm_80770DCB) {
                        D_global_asm_80770DC9 = 1;
                    }
                } else {
                    D_global_asm_80770DCB = 1;
                    D_global_asm_80770DC9 = 0;
                    playSong(spC0[spE7].leave_song, 1.0f);
                }
            }
            if (D_global_asm_80770DC9) {
                D_global_asm_80770DC8 = spC0[spE7].unkA;
            } else {
                D_global_asm_80770DC8 = 0U;
            }
            D_global_asm_80770DD9 = spC0[spE7].enter_song;
        } else {
            D_global_asm_80770DCB = 0;
        }
        if (D_global_asm_80745838) {
            var_f22 = 0.0f;
        } else {
            if (D_global_asm_80770DC9) {
                var_f22 = 32767.0f;
            } else {
                if (var_f22 > 32767.0f) {
                    var_f22 = 32767.0f;
                }
                if (var_f22 < 500.0f) {
                    var_f22 = 0.0f;
                }
            }
        }
        if (D_global_asm_80770DD8.unk1 == 0xFF) {
            D_global_asm_80770DD8.unk1 = spC0[spE7].enter_song;
            D_global_asm_80770DC8 = spC0[spE7].unkA;
            if (D_global_asm_80770DC9 == 0) {
                playSong(spC0[spE7].leave_song, 1.0f);
            }
        }
        if ((D_global_asm_80770DC9 != 0) && (D_global_asm_80770DD8.unk1 != 0)) {
            playSong(D_global_asm_80770DD8.unk1, 1.0f);
        } else if (D_global_asm_80745838 != 0) {
            func_global_asm_8060A60C(0, 1.0f);
        } else {
            func_global_asm_80602B60(D_global_asm_80770DD8.unk1, 0U);
        }
        D_global_asm_80770DCA = D_global_asm_80770DC9;
        if (var_f22 != 0.0f) {
            if (spC0[spE7].ambient_song != 0) {
                playSong(spC0[spE7].ambient_song, 1.0f);
            }
        }
        if (D_global_asm_80770560[2] == 0x26) {
            func_global_asm_8060A634(2, var_f22 / 32767.0);
        }
        var_f22 = ((var_f22 - 28384.0f) * 100.0f) / 4383.0f;
        if (var_f22 < 0.0f) {
            var_f22 = 0.0f;
        }
        temp = D_global_asm_80745BDC[current_map].unk1;
        D_global_asm_8077058E = (f32)((((255.0 - temp) * (D_global_asm_80770DC8 / 127.0) * var_f22) / 255.0) + temp);
    } else {
        D_global_asm_8077058E = D_global_asm_80745BDC[current_map].unk1;
    }
    if (D_global_asm_80745838) {
        D_global_asm_8077058E = 0xFF;
    }
    if (D_global_asm_8077058D != D_global_asm_8077058E) {
        var_f20 = ((D_global_asm_8077058E * 0.3) / 255.0);
        var_f22 = (((D_global_asm_8077058E * 0.35) / 255.0) + 1.0);
        if (current_map == MAP_AZTEC_BEETLE_RACE) {
            if (D_global_asm_8077058E != 0) {
                func_global_asm_8060A634(0, 1.0f);
            } else {
                func_global_asm_8060A634(0, 0.6f);
            }
            func_global_asm_807381D8(*D_global_asm_8076BF20, var_f20, var_f22);
        }
        for (j = 0; j < 4; j++) {
            if (D_global_asm_80745658[D_global_asm_80770560[j]] & 1) {
                func_global_asm_807381D8(D_global_asm_8076BF20[j], var_f20, var_f22);
            } else {
                func_global_asm_807381D8(D_global_asm_8076BF20[j], 0.0f, 1.0f);
            }
        }
        D_global_asm_8077058D = D_global_asm_8077058E;
    }
    spC8 = func_global_asm_8062F388(&spBC);
    for (i = 0; i < 0xF; i++) {
        D_global_asm_80770DE8 = 0.0f;
        D_global_asm_80770DEC = 0.0f;
        D_global_asm_80770DF0 = 0.0f;
        D_global_asm_80770DF4 = 0.0f;
        if ((global_properties_bitfield & 2) || !(global_properties_bitfield & 0x10)) {
            var_f22 = 0.0f;
        } else if ((i == 0xB) && (isFlagSet(PERMFLAG_PROGRESS_HELM_SHUTDOWN, FLAG_TYPE_PERMANENT))) {
            var_f22 = 0.0f;
        } else if ((i == 0xD) && (isFlagSet(PERMFLAG_PROGRESS_LLAMA_TEMPLE_WATER_COOLED, FLAG_TYPE_PERMANENT))) {
            var_f22 = 0.0f;
        } else {
            if (i == 1) {
                func_global_asm_80664044(1U, 0xFFU, 0xC8U, 0.3f);
            }
            for (j = spC8 - 1; j >= 0; j--) {
                if ((i + 1) == spBC[j].unk7) {
                    func_global_asm_80603340(
                        spBC[j].unk0, spBC[j].unk2, spBC[j].unk4,
                        (D_global_asm_80745B28[i].unk2 * spBC[j].unk6) / 255.0,
                        D_global_asm_80745B28[i].unk3, D_global_asm_80745B28[i].unk4);
                }
            }
            var_f22 = D_global_asm_80770DE8 + D_global_asm_80770DEC;
            if (var_f22 > 32767.0f) {
                var_f22 = 32767.0f;
            }
            if (var_f22 < 500.0f) {
                var_f22 = 0.0f;
            }
        }
        temp_a1 = D_global_asm_80745B28[i].unk0;
        if (temp_a1 == 0x1E) {
            var_f22 *= 0.6;
            if (D_global_asm_80767A40.unk280 / 12U != D_global_asm_80770E38[i]) {
                D_global_asm_80770E38[i] = D_global_asm_80767A40.unk280 / 12U;
                if (var_f22 > 10.0f) {
                    func_global_asm_80737638(D_global_asm_8076D1F8, temp_a1, var_f22, 0x3FU, 0.4f, 0U, &D_global_asm_80770DF8[i]);
                    D_global_asm_80770EB8[i] = var_f22 + 1.0f;
                    D_global_asm_80770EF8[i] = 300.0f;
                }
            }
        }
        if ((var_f22 != D_global_asm_80770EB8[i]) || (D_global_asm_80770DF8[i] == 0)) {
            temp_s0_3 = D_global_asm_80770DF8[i];
            if (var_f22 > 10.0f) {
                if (temp_s0_3 == 0) {
                    if (D_global_asm_80745B28[i].unk0 < 0x800) {
                        func_global_asm_80737638(D_global_asm_8076D1F8, D_global_asm_80745B28[i].unk0, var_f22, 0x3FU, D_global_asm_80745B28[i].unk8, 0U, &D_global_asm_80770DF8[i]);
                    } else {
                        func_global_asm_80737638(D_global_asm_8076D1FC, D_global_asm_80745B28[i].unk0 - 0x7FF, var_f22, 0x3FU, D_global_asm_80745B28[i].unk8, 0U, &D_global_asm_80770DF8[i]);
                    }
                    D_global_asm_80770E78[i] = 0.0f;
                    D_global_asm_80770EF8[i] = 255.0f;
                }
                if (D_global_asm_80770DF8[i] != 0) {
                    func_global_asm_80737AC4(D_global_asm_80770DF8[i], 8, var_f22);
                }
                if (D_global_asm_80770DF0 < D_global_asm_80770DF4) {
                    spE5 = 0x80;
                }
                if (D_global_asm_80770DF8[i] != 0) {
                    func_global_asm_80737AC4(D_global_asm_80770DF8[i], 0x100, spE5);
                }
            } else if (temp_s0_3 != 0) {
                func_global_asm_80737924(temp_s0_3);
            }
            D_global_asm_80770EB8[i] = var_f22;
        }
        if (D_global_asm_80770DF8[i] != 0) {
            if (D_global_asm_80770DE8 > 32767.0f) {
                D_global_asm_80770DE8 = 32767.0f;
            }
            if (D_global_asm_80770DEC > 32767.0f) {
                D_global_asm_80770DEC = 32767.0f;
            }
            if (D_global_asm_80770DEC < D_global_asm_80770DE8) {
                if (D_global_asm_80770DE8 > 0.0f) {
                    var_f20 = (127.0 - ((D_global_asm_80770DEC * 63.5) / D_global_asm_80770DE8));
                } else {
                    var_f20 = 0.0f;
                }
            } else if (D_global_asm_80770DEC > 0.0f) {
                var_f20 = ((D_global_asm_80770DE8 * 63.5) / D_global_asm_80770DEC);
            } else {
                var_f20 = 0.0f;
            }
            if (D_global_asm_80745838 != 0) {
                var_f2 = (D_global_asm_80745B28[i].unk8 * 0.5);
            } else if ((D_global_asm_80770DC9 != 0) && (D_global_asm_80745B28[i].unk0 == 0x106)) {
                var_f2 = (1.0 / ((D_global_asm_80770DD4 / 800.0) + 1.0));
            } else {
                var_f2 = D_global_asm_80745B28[i].unk8;
            }
            temp_f0 = D_global_asm_80770EF8[i];
            spCC = var_f2;
            if (var_f20 != temp_f0) {
                if (temp_f0 != 255.0f) {
                    if (temp_f0 < var_f20) {
                        var_f2 = temp_f0 + 8.0f;
                        if (var_f2 < var_f20) {
                            var_f20 = var_f2;
                        }
                    } else {
                        var_f2 = temp_f0 - 8.0f;
                        if (var_f20 < var_f2) {
                            var_f20 = var_f2;
                        }
                    }
                }
                func_global_asm_80737AC4(D_global_asm_80770DF8[i], 4, var_f20);
                D_global_asm_80770EF8[i] = var_f20;
            }
            if (spCC != D_global_asm_80770E78[i]) {
                func_global_asm_80737AC4_f32(D_global_asm_80770DF8[i], 0x10, spCC);
                D_global_asm_80770E78[i] = spCC;
            }
        }
    }
    if ((global_properties_bitfield & 2) || !(global_properties_bitfield & 0x10)) {
        D_global_asm_8077058C = 0;
    }
    if (D_global_asm_8077058C != 0) {
        if (D_global_asm_807457DC == 0) {
            func_global_asm_80737638(D_global_asm_8076D1F8, 0x125, 0U, 0x3FU, 1.0f, 0U, &D_global_asm_807457DC);
        }
        if (D_global_asm_807457DC != 0) {
            func_global_asm_80737AC4(D_global_asm_807457DC, 8, (D_global_asm_8077058C * 10767.0) / 255.0);
            var_t2 = 0;
            spCC = 1.0 - ((D_global_asm_8077058E * 0.5) / 255.0);
            if (D_global_asm_80770DD4 < 1000.0f) {
                var_t2 = 1;
            }
            if (D_global_asm_80770DC9 & var_t2) {
                var_f20 = func_global_asm_80665E48(character_change_array->look_at_eye_x, character_change_array->look_at_eye_z, (f32) spC0[spE7].position.x, (f32) spC0[spE7].position.z) - character_change_array->unk2C4;
                if (var_f20 < 0.0f) {
                    var_f20 += 6.2831855f;
                }
                if ((var_f20 > 1.5707964f) && (var_f20 < 4.71238911151886)) {
                    D_global_asm_80770DD0 = 128.0f;
                } else {
                    D_global_asm_80770DD0 = 0.0f;
                }
                D_global_asm_80770DCC = (1.0f - func_global_asm_80612D1C(var_f20)) * 63.5;
            } else {
                D_global_asm_80770DCC = 64.0f;
            }
            func_global_asm_80737AC4_f32(D_global_asm_807457DC, 0x10, spCC);
            func_global_asm_80737AC4(D_global_asm_807457DC, 0x100, D_global_asm_80770DD0);
            func_global_asm_80737AC4(D_global_asm_807457DC, 4, D_global_asm_80770DCC);
        }
    } else if (D_global_asm_807457DC != 0) {
        func_global_asm_80737924(D_global_asm_807457DC);
    }
}
*/

extern u8 D_global_asm_80745838;
extern ALSeqPlayer *D_global_asm_8076BF24;

void func_global_asm_806049CC(s32 arg0) {
    if (D_global_asm_80745838 != 0) {
        if (arg0 == 0) {
            if (D_global_asm_80745658[D_global_asm_80770560[arg0]] & 1) {
                func_global_asm_807381D8(*D_global_asm_8076BF20, 0.3f, 1.35f);
            }
        }
        if (D_global_asm_80770560[arg0] == 0x38) {
            func_global_asm_80602CE0(0x38, 0x3C00, 1);
        }
        if (D_global_asm_80770560[arg0] == 0x60) {
            if (current_map == MAP_ENGUARDE_ARENA) {
                func_global_asm_80602CE0(0x60, 0xE, 1);
            } else {
                func_global_asm_80602CE0(0x60, 8, 1);
                func_global_asm_80738170(D_global_asm_8076BF24, 1, 0x7F);
                func_global_asm_80738170(D_global_asm_8076BF24, 2, 0x7F);
            }
            func_global_asm_80602CE0(0x60, 0x10, 0);
        }
    } else {
        if (arg0 == 0) {
            if (D_global_asm_80745658[D_global_asm_80770560[arg0]] & 1) {
                func_global_asm_807381D8(*D_global_asm_8076BF20, 0.0f, 1.0f);
            }
        }
        if (D_global_asm_80770560[arg0] == 0x38) {
            func_global_asm_80602CE0(0x38, 0x3C00, 0);
        }
        if (D_global_asm_80770560[arg0] == 0x60) {
            if (current_map == MAP_ENGUARDE_ARENA) {
                func_global_asm_80602CE0(0x60, 0x1E, 1);
                return;
            }
            func_global_asm_80602CE0(0x60, 0x10, 1);
            func_global_asm_80602CE0(0x60, 8, 0);
            func_global_asm_80738170(D_global_asm_8076BF24, 1, 0x64);
            func_global_asm_80738170(D_global_asm_8076BF24, 2, 0x64);
        }
    }
}

void func_global_asm_80604BE8(u8 arg0, f32 arg1, f32 arg2) {
    if (arg0 != -1) {
        if (arg2 == 0.0f) {
            D_global_asm_80770C18[D_global_asm_80770628[arg0]] = arg1;
            D_global_asm_80770C70[D_global_asm_80770628[arg0]] = arg1;
        } else {
            D_global_asm_80770B68[D_global_asm_80770628[arg0]] = arg1;
        }
        D_global_asm_80770BC0[D_global_asm_80770628[arg0]] = arg2;
    }
}

void func_global_asm_80604C80(u8 arg0, u8 arg1) {
    if (arg0 != -1) {
        D_global_asm_80770CE0[D_global_asm_80770628[arg0]] = arg1;
    }
}

s16 func_global_asm_80604D70(Actor *arg0, s16 arg1, u8 arg2, s32 arg3, u8 arg4, f32 arg5, s8 arg6);

void func_global_asm_80604CBC(Actor *arg0, s16 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, f32 arg6, s8 arg7) {
    if (arg0->unk6E[arg4] != -1) {
        if (arg1 == D_global_asm_80770710[D_global_asm_80770628[arg0->unk6E[arg4]]]) {
            return;
        }
        func_global_asm_80605314(arg0, arg4);
    }
    arg0->unk6E[arg4] = func_global_asm_80604D70(arg0, arg1, arg2, arg3, arg5, arg6, arg7);
}

#if 1 // NMDRAFT func_global_asm_80604D70
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6710/func_global_asm_80604D70.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_80745848;
extern M2C_UNK D_global_asm_807460AE;
extern M2C_UNK D_global_asm_80770788;
extern M2C_UNK D_global_asm_80770CC8;
extern M2C_UNK D_global_asm_80770CF8;
extern M2C_UNK D_global_asm_80770D10;
extern M2C_UNK D_global_asm_80770D40;
extern M2C_UNK D_global_asm_80770D70;

s16 func_global_asm_80604D70(Actor *arg0, s16 arg1, u8 arg2, s32 arg3, u8 arg4, f32 arg5, s8 arg6) {
    s16 *temp_a3_171;
    s16 temp_a0_172;
    s16 var_a2_24;
    s16 var_t0_15;
    s16 var_v0_39;
    s16 var_v1_46;
    s32 temp_t1_131;
    s8 temp_t7_7;

    temp_t7_7 = arg3 & 0xFF;
    var_t0_15 = 0;
loop_1:
    if (D_global_asm_80770628[var_t0_15] == -1) {
        var_a2_24 = var_t0_15;
    } else {
        var_a2_24 = (var_t0_15 + 1) & 0xFF;
        var_t0_15 = var_a2_24;
        if (var_a2_24 < 0x16) {
            goto loop_1;
        }
    }
    if (var_a2_24 == 0x16) {
        return 0xFF;
    }
    var_v0_39 = 0;
    if (temp_t7_7 != 0) {
        var_v0_39 = 0x16;
        var_v1_46 = 0x16;
    } else {
loop_9:
        if (((u8) D_global_asm_807706F8[var_v0_39] == 0) && (arg1 == D_global_asm_80770710[var_v0_39])) {
            var_v1_46 = var_v0_39;
        } else {
            var_v1_46 = (var_v0_39 + 1) & 0xFF;
            var_v0_39 = var_v1_46;
            if (var_v1_46 < 0x16) {
                goto loop_9;
            }
        }
    }
    if (var_v1_46 == 0x16) {
        var_v0_39 = 0;
loop_15:
        if ((D_global_asm_80770710[var_v0_39] == 0) && (*(&D_global_asm_80745848 + (var_v0_39 * 4)) == 0)) {
            var_v1_46 = var_v0_39;
        } else {
            var_v1_46 = (var_v0_39 + 1) & 0xFF;
            var_v0_39 = var_v1_46;
            if (var_v1_46 < 0x16) {
                goto loop_15;
            }
        }
        if (var_v1_46 == 0x16) {
            return 0xFF;
        }
        D_global_asm_80770710[var_v0_39] = arg1;
        D_global_asm_807706F8[var_v0_39] = temp_t7_7;
        D_global_asm_80770C18[var_v0_39] = arg5;
        D_global_asm_80770C70[var_v0_39] = arg5;
        D_global_asm_80770B68[var_v0_39] = 1.0f;
        D_global_asm_80770BC0[var_v0_39] = 0.0f;
        *(&D_global_asm_80770CC8 + var_v0_39) = 0;
        goto block_22;
    }
block_22:
    temp_t1_131 = var_v0_39 * 2;
    if (arg2 != 0) {
        *(&D_global_asm_80770788 + var_t0_15) = arg2;
    } else {
        *(&D_global_asm_80770788 + var_t0_15) = *(&D_global_asm_807460AE + (D_global_asm_80770710[var_v0_39] * 2));
    }
    D_global_asm_80770CE0[var_v0_39] = arg4;
    *(&D_global_asm_80770D10 + temp_t1_131) = -1;
    *(&D_global_asm_80770D70 + (var_v0_39 * 4)) = arg5;
    *(&D_global_asm_80770D40 + temp_t1_131) = -1;
    *(&D_global_asm_80770CF8 + var_v0_39) = arg6;
    D_global_asm_807706E0[var_v0_39] = 0;
    temp_a3_171 = &D_global_asm_80770740[var_v0_39];
    temp_a0_172 = *temp_a3_171;
    D_global_asm_80770628[var_t0_15] = var_v1_46;
    D_global_asm_80770658[var_t0_15] = temp_a0_172;
    *(D_global_asm_807707A0 + ((var_v0_39 * 0x2C) + (temp_a0_172 * 2))) = var_a2_24;
    *temp_a3_171 = temp_a0_172 + 1;
    D_global_asm_807705A0[var_t0_15] = (s32) arg0;
    return var_t0_15;
}
#endif

#if 1 // NMDRAFT func_global_asm_80605044
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6710/func_global_asm_80605044.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_80745848;
extern M2C_UNK D_global_asm_807460AE;
extern M2C_UNK D_global_asm_80770788;
extern M2C_UNK D_global_asm_80770CC8;
extern M2C_UNK D_global_asm_80770CF8;
extern M2C_UNK D_global_asm_80770D10;
extern M2C_UNK D_global_asm_80770D40;
extern M2C_UNK D_global_asm_80770D70;

s16 func_global_asm_80605044(s16 arg0, s16 arg1, u8 arg2, s32 arg3, u8 arg4, f32 arg5, s8 arg6) {
    s16 *temp_a3_171;
    s16 temp_a0_172;
    s16 var_a2_24;
    s16 var_t0_15;
    s16 var_v0_39;
    s16 var_v1_46;
    s32 temp_t1_131;
    s8 temp_t7_7;

    temp_t7_7 = arg3 & 0xFF;
    var_t0_15 = 0;
loop_1:
    if (D_global_asm_80770628[var_t0_15] == -1) {
        var_a2_24 = var_t0_15;
    } else {
        var_a2_24 = (var_t0_15 + 1) & 0xFF;
        var_t0_15 = var_a2_24;
        if (var_a2_24 < 0x16) {
            goto loop_1;
        }
    }
    if (var_a2_24 == 0x16) {
        return 0xFF;
    }
    var_v0_39 = 0;
    if (temp_t7_7 != 0) {
        var_v0_39 = 0x16;
        var_v1_46 = 0x16;
    } else {
loop_9:
        if (((u8) D_global_asm_807706F8[var_v0_39] == 0) && (arg1 == D_global_asm_80770710[var_v0_39])) {
            var_v1_46 = var_v0_39;
        } else {
            var_v1_46 = (var_v0_39 + 1) & 0xFF;
            var_v0_39 = var_v1_46;
            if (var_v1_46 < 0x16) {
                goto loop_9;
            }
        }
    }
    if (var_v1_46 == 0x16) {
        var_v0_39 = 0;
loop_15:
        if ((D_global_asm_80770710[var_v0_39] == 0) && (*(&D_global_asm_80745848 + (var_v0_39 * 4)) == 0)) {
            var_v1_46 = var_v0_39;
        } else {
            var_v1_46 = (var_v0_39 + 1) & 0xFF;
            var_v0_39 = var_v1_46;
            if (var_v1_46 < 0x16) {
                goto loop_15;
            }
        }
        if (var_v1_46 == 0x16) {
            return 0xFF;
        }
        D_global_asm_80770710[var_v0_39] = arg1;
        D_global_asm_807706F8[var_v0_39] = temp_t7_7;
        D_global_asm_80770C18[var_v0_39] = arg5;
        D_global_asm_80770C70[var_v0_39] = arg5;
        D_global_asm_80770B68[var_v0_39] = 1.0f;
        D_global_asm_80770BC0[var_v0_39] = 0.0f;
        *(&D_global_asm_80770CC8 + var_v0_39) = 0;
        goto block_22;
    }
block_22:
    temp_t1_131 = var_v0_39 * 2;
    if (arg2 != 0) {
        *(&D_global_asm_80770788 + var_t0_15) = arg2;
    } else {
        *(&D_global_asm_80770788 + var_t0_15) = *(&D_global_asm_807460AE + (D_global_asm_80770710[var_v0_39] * 2));
    }
    D_global_asm_80770CE0[var_v0_39] = arg4;
    *(&D_global_asm_80770D10 + temp_t1_131) = -1;
    *(&D_global_asm_80770D70 + (var_v0_39 * 4)) = arg5;
    *(&D_global_asm_80770D40 + temp_t1_131) = -1;
    *(&D_global_asm_80770CF8 + var_v0_39) = arg6;
    D_global_asm_807706E0[var_v0_39] = 0;
    temp_a3_171 = &D_global_asm_80770740[var_v0_39];
    temp_a0_172 = *temp_a3_171;
    D_global_asm_80770628[var_t0_15] = var_v1_46;
    D_global_asm_80770658[var_t0_15] = temp_a0_172;
    *(D_global_asm_807707A0 + ((var_v0_39 * 0x2C) + (temp_a0_172 * 2))) = var_a2_24;
    *temp_a3_171 = temp_a0_172 + 1;
    D_global_asm_807705F8[var_t0_15] = arg0;
    return var_t0_15;
}
#endif

void func_global_asm_80605314(Actor *arg0, u8 arg1) {
    if (arg0->unk6E[arg1] >= 0) {
        func_global_asm_80605380(arg0->unk6E[arg1]);
        arg0->unk6E[arg1] = -1;
        if (arg1 == 0) {
            arg0->unk72 = 0;
        }
    }
}

extern s32 D_global_asm_807705A0[];
extern s16 D_global_asm_807705F8[];
extern s16 D_global_asm_80770658[];
extern s8 D_global_asm_807706F8[];
extern s16 D_global_asm_80770740[];

typedef struct {
    s16 unk0[22];
} Struct807707A0;

extern Struct807707A0 D_global_asm_807707A0[];

void func_global_asm_80605380(s16 arg0) {
    if ((--D_global_asm_80770740[D_global_asm_80770628[arg0]]) != 0) {
        D_global_asm_80770658[D_global_asm_807707A0[D_global_asm_80770628[arg0]].unk0[D_global_asm_80770740[D_global_asm_80770628[arg0]]]] = D_global_asm_80770658[D_global_asm_807707A0[D_global_asm_80770628[arg0]].unk0[D_global_asm_80770658[arg0]]];
        D_global_asm_807707A0[D_global_asm_80770628[arg0]].unk0[D_global_asm_80770658[arg0]] = D_global_asm_807707A0[D_global_asm_80770628[arg0]].unk0[D_global_asm_80770740[D_global_asm_80770628[arg0]]];
    } else {
        D_global_asm_80770710[D_global_asm_80770628[arg0]] = 0;
        D_global_asm_807706F8[D_global_asm_80770628[arg0]] = 0;
    }
    if ((D_global_asm_80770740[D_global_asm_80770628[arg0]] < 0) || (D_global_asm_80770740[D_global_asm_80770628[arg0]] >= 0x17)) {
        raiseException(9, (s32) (u32) D_global_asm_80770740[D_global_asm_80770628[arg0]], 0, 0);
    }
    D_global_asm_807707A0[D_global_asm_80770628[arg0]].unk0[D_global_asm_80770740[D_global_asm_80770628[arg0]]] = -1;
    D_global_asm_807705F8[arg0] = -1;
    D_global_asm_807705A0[arg0] = 0;
    D_global_asm_80770628[arg0] = -1;
    D_global_asm_80770658[arg0] = -1;
}

extern s8 D_global_asm_80750190;
extern u8 D_global_asm_807706E0[];
extern u8 D_global_asm_80770770[];

void func_global_asm_80605510(void) {
    u8 i;
    u8 j;
    ALSeqPlayer **seqp;
    u8 *state;

    i = 0;
    if (!isIntroStoryPlaying()) {
        func_global_asm_80737A4C();
    }
    D_global_asm_80750190 = 0;
    if (isIntroStoryPlaying()) {
        i = 1;
    }
    for (; i < 4; i++) {
        seqp = &D_global_asm_8076BF20[i];
        func_global_asm_807381D8(*seqp, 0.0f, 1.0f);
        state = &D_global_asm_80770560[i];
        if ((func_global_asm_80737E30(*seqp) == 1) && (*state != 0x12)) {
            alSeqpStop(*seqp);
            *state = NULL;
        }
    }
    (&D_global_asm_8077058C)[0] = 0;
    (&D_global_asm_8077058C)[1] = 0;
    (&D_global_asm_8077058C)[2] = 0;
    i = isIntroStoryPlaying() ? 1 : 0;
    for (; i < (u8) ARRAY_COUNT(D_global_asm_807458DC); i++) {
        if (D_global_asm_807458DC[i] != 0x12) {
            D_global_asm_807458F4[i] = 0.0f;
            for (j = 0; j < (u8) ARRAY_COUNT(D_global_asm_8074593C); j++) {
                D_global_asm_8074593C[j].unk0[i] = 0;
            }
            D_global_asm_807458DC[i] = 0;
            D_global_asm_80745924[i] = 0;
        }
    }
    D_global_asm_80745650 = 0;
    D_global_asm_80770DC9 = 0;
    D_global_asm_80745838 = 0;
    D_global_asm_80770DD9 = 0xFF;
    for (i = 0; i < 0x16; i++) {
        D_global_asm_807705A0[i] = 0;
        D_global_asm_807705F8[i] = -1;
        D_global_asm_80770628[i] = -1;
        D_global_asm_80770658[i] = -1;
        D_global_asm_80770770[i] = 0;
        D_global_asm_80770710[i] = 0;
        D_global_asm_807706F8[i] = 0;
        D_global_asm_80770740[i] = 0;
        D_global_asm_807706E0[i] = 0;

        for (j = 0; j < 0x16; j++) D_global_asm_807707A0[i].unk0[j] = -1;
    }
}

// Jumptable
#if 1 // NMDRAFT func_global_asm_806057F8
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6710/func_global_asm_806057F8.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
extern M2C_UNK D_global_asm_80745848;
extern M2C_UNK D_global_asm_807460AF;
extern f32 D_global_asm_80770590;
extern f32 D_global_asm_80770594;
extern M2C_UNK D_global_asm_80770688;
extern M2C_UNK D_global_asm_80770788;
extern M2C_UNK D_global_asm_807707A1;
extern M2C_UNK D_global_asm_80770CC8;
extern M2C_UNK D_global_asm_80770CF8;
extern M2C_UNK D_global_asm_80770D10;
extern M2C_UNK D_global_asm_80770D40;
extern M2C_UNK D_global_asm_80770D70;
extern f32 D_global_asm_80770F38;

void func_global_asm_806057F8(void) {
    s32 unkspB2; /* m2c: undeclared stack slot */
    s32 unkspD2; /* m2c: undeclared stack slot */
    f32 sp158;
    f32 sp154;
    f32 sp150;
    f32 spF4;
    f32 spF0;
    u8 spE6;
    s16 spE4;
    s32 spD0;
    s16 spCE;
    f32 spC8;
    u8 spC7;
    s32 spB8;
    s16 *spB4;
    s32 spB0;
    s32 sp9C;
    struct sndstate **sp98;
    Prop *temp_v1_549;
    Prop *temp_v1_905;
    Prop *temp_v1_999;
    SoundState *var_s1_683;
    Struct807707A0 *temp_fp_807;
    Struct807707A0 *temp_s0_1694;
    f32 *temp_a0_1528;
    f32 *temp_a0_1690;
    f32 *temp_s0_1377;
    f32 *temp_s0_1439;
    f32 *temp_s0_1493;
    f32 *temp_s0_1822;
    f32 *temp_s0_1902;
    f32 *temp_s0_1981;
    f32 *temp_s0_2349;
    f32 *temp_s0_2377;
    f32 *temp_s0_2447;
    f32 *temp_s0_2527;
    f32 *temp_s0_2607;
    f32 *temp_s0_2664;
    f32 *temp_s0_2692;
    f32 *temp_s0_2755;
    f32 *temp_s0_2860;
    f32 *temp_s5_837;
    f32 *temp_v0_2907;
    f32 *temp_v0_2971;
    f32 *temp_v0_3014;
    f32 *temp_v0_3465;
    f32 temp_f0_1336;
    f32 temp_f0_1361;
    f32 temp_f0_1559;
    f32 temp_f0_1570;
    f32 temp_f0_1710;
    f32 temp_f0_1759;
    f32 temp_f0_1789;
    f32 temp_f0_1801;
    f32 temp_f0_2252;
    f32 temp_f0_2910;
    f32 temp_f0_3015;
    f32 temp_f0_3327;
    f32 temp_f0_3378;
    f32 temp_f10_1142;
    f32 temp_f10_3164;
    f32 temp_f12_1547;
    f32 temp_f12_3225;
    f32 temp_f14_2615;
    f32 temp_f14_2672;
    f32 temp_f14_2700;
    f32 temp_f14_2763;
    f32 temp_f14_2868;
    f32 temp_f16_3179;
    f32 temp_f20_1454;
    f32 temp_f20_1508;
    f32 temp_f24_1575;
    f32 temp_f2_1385;
    f32 temp_f2_1523;
    f32 temp_f2_1823;
    f32 temp_f2_1903;
    f32 temp_f2_1982;
    f32 temp_f2_2350;
    f32 temp_f2_2380;
    f32 temp_f2_2448;
    f32 temp_f2_2528;
    f32 temp_f2_2608;
    f32 temp_f2_2665;
    f32 temp_f2_2693;
    f32 temp_f2_2756;
    f32 temp_f2_2861;
    f32 temp_f2_3191;
    f32 temp_f6_3274;
    f32 temp_f8_1114;
    f32 var_f0_2316;
    f32 var_f0_3155;
    f32 var_f0_3392;
    f32 var_f12_2245;
    f32 var_f12_2917;
    f32 var_f12_3023;
    f32 var_f16_2893;
    f32 var_f16_2939;
    f32 var_f16_2985;
    f32 var_f16_3045;
    f32 var_f16_3302;
    f32 var_f20_2919;
    f32 var_f20_3025;
    f32 var_f20_847;
    f32 var_f24_1199;
    f32 var_f24_1271;
    f32 var_f24_607;
    f32 var_f2_2248;
    f32 var_f2_2640;
    f32 var_f2_2731;
    f32 var_f2_2791;
    f32 var_f4_2397;
    f64 temp_f0_1304;
    f64 temp_f0_1594;
    f64 temp_f0_2834;
    f64 temp_f0_3103;
    f64 var_f0_2940;
    f64 var_f0_2986;
    f64 var_f0_3046;
    f64 var_f10_1255;
    f64 var_f10_1941;
    f64 var_f10_2091;
    f64 var_f18_2125;
    f64 var_f18_2184;
    f64 var_f18_2465;
    f64 var_f18_2545;
    f64 var_f4_1840;
    f64 var_f4_1920;
    f64 var_f4_2015;
    f64 var_f4_2073;
    f64 var_f4_2148;
    f64 var_f4_2209;
    f64 var_f4_2567;
    f64 var_f6_1861;
    f64 var_f8_2037;
    f64 var_f8_2487;
    s16 *temp_a3_3425;
    s16 *temp_s1_1021;
    s16 *temp_s1_536;
    s16 *temp_s1_892;
    s16 *temp_s1_934;
    s16 *temp_s1_985;
    s16 *temp_s3_861;
    s16 *temp_v1_3374;
    s16 *temp_v1_503;
    s16 temp_a0_1618;
    s16 temp_a0_808;
    s16 temp_v0_1022;
    s16 temp_v0_2000;
    s16 temp_v0_3282;
    s16 temp_v0_3315;
    s16 temp_v0_3375;
    s16 temp_v0_3426;
    s16 temp_v0_504;
    s16 temp_v0_828;
    s16 temp_v1_1741;
    s16 temp_v1_3438;
    s16 temp_v1_3439;
    s16 var_a2_3432;
    s16 var_s2_1695;
    s16 var_s2_2246;
    s16 var_s2_522;
    s16 var_s2_834;
    s32 temp_a1_1742;
    s32 temp_a2_1740;
    s32 temp_cond_2255;
    s32 temp_f10_3423;
    s32 temp_f18_2286;
    s32 temp_f18_3409;
    s32 temp_t0_1165;
    s32 temp_t2_3482;
    s32 temp_v0_1816;
    s32 temp_v0_1835;
    s32 temp_v0_1855;
    s32 temp_v0_1915;
    s32 temp_v0_1935;
    s32 temp_v0_2010;
    s32 temp_v0_2031;
    s32 temp_v0_2066;
    s32 temp_v0_2084;
    s32 temp_v0_2120;
    s32 temp_v0_2141;
    s32 temp_v0_2177;
    s32 temp_v0_2195;
    s32 temp_v0_2392;
    s32 temp_v0_2460;
    s32 temp_v0_2481;
    s32 temp_v0_2540;
    s32 temp_v0_2561;
    s32 temp_v0_541;
    s32 temp_v0_681;
    s32 temp_v0_896;
    s32 temp_v0_990;
    s32 var_s4_495;
    s32 var_s6_498;
    s32 var_v0_1744;
    s32 var_v0_1827;
    s32 var_v0_1907;
    s32 var_v0_1988;
    s32 var_v0_2384;
    s32 var_v0_2452;
    s32 var_v0_2532;
    s8 temp_s0_1025;
    s8 temp_s0_923;
    struct sndstate **temp_v1_682;
    u8 *temp_s0_692;
    u8 *temp_s0_719;
    u8 *temp_s1_1995;
    u8 temp_t2_1252;
    u8 temp_t7_843;
    u8 temp_v0_693;
    void *temp_s0_3496;

    var_s4_495 = 0;
    var_s6_498 = 0;
    do {
        temp_v1_503 = &D_global_asm_80770710[var_s6_498];
        temp_v0_504 = *temp_v1_503;
        spB4 = temp_v1_503;
        spB8 = var_s6_498 * 2;
        spB0 = (s32) temp_v0_504;
        if (temp_v0_504 == 0x88) {
            D_global_asm_80770DE8 = 0.0f;
            D_global_asm_80770DEC = 0.0f;
            D_global_asm_80770DF0 = 0.0f;
            var_s2_522 = D_global_asm_80770740[var_s6_498] - 1;
            D_global_asm_80770DF4 = 0.0f;
            spE6 = 0;
            if (var_s2_522 >= 0) {
                do {
                    temp_s1_536 = &D_global_asm_807707A0[var_s6_498].unk0[var_s2_522];
                    temp_v0_541 = func_global_asm_80659470((s32) D_global_asm_807705F8[*temp_s1_536]);
                    spD0 = temp_v0_541;
                    temp_v1_549 = &D_global_asm_807F6000[temp_v0_541];
                    func_global_asm_80603340(temp_v1_549->x_position, temp_v1_549->y_position, temp_v1_549->z_position, 0xFFU, 0x50U, 0.5f);
                    M2C_FIELD((sp + (var_s2_522 * 4)), f32 *, 0xF8) = (f32) D_global_asm_80770DE4;
                    func_global_asm_80605380(*temp_s1_536);
                    var_s2_522 -= 1;
                    D_global_asm_807F6000[spD0].unk7C->unk10[1] = -1;
                } while (var_s2_522 >= 0);
            }
            if (D_global_asm_80770DE8 > 32767.0f) {
                D_global_asm_80770DE8 = 32767.0f;
            }
            if (D_global_asm_80770DEC > 32767.0f) {
                D_global_asm_80770DEC = 32767.0f;
            }
            var_f24_607 = D_global_asm_80770DE8 + D_global_asm_80770DEC;
            if (D_global_asm_80770DEC < D_global_asm_80770DE8) {
                if (D_global_asm_80770DE8 > 0.0f) {
                    D_global_asm_80770DDC = (f32) (127.0 - (((f64) D_global_asm_80770DEC * 63.5) / (f64) D_global_asm_80770DE8));
                } else {
                    goto block_15;
                }
            } else if (D_global_asm_80770DEC > 0.0f) {
                D_global_asm_80770DDC = (f32) (((f64) D_global_asm_80770DE8 * 63.5) / (f64) D_global_asm_80770DEC);
            } else {
block_15:
                D_global_asm_80770DDC = 0.0f;
            }
            if (var_f24_607 > 32767.0f) {
                var_f24_607 = 32767.0f;
            }
            if (var_f24_607 < 0.0f) {
                var_f24_607 = 0.0f;
            }
            if (D_global_asm_80770DF0 < D_global_asm_80770DF4) {
                spE6 = 0x80;
            }
            playSound(0x88, (s32) var_f24_607, D_global_asm_80770DDC, 1.0f, 5U, (u8) (s32) spE6);
        } else {
            temp_v0_681 = var_s6_498 * 4;
            temp_v1_682 = temp_v0_681 + &D_global_asm_80745848;
            var_s1_683 = *temp_v1_682;
            sp98 = temp_v1_682;
            sp9C = temp_v0_681;
            if (var_s1_683 != NULL) {
                temp_s0_692 = &D_global_asm_807706E0[var_s6_498];
                if (spB0 == 0) {
                    temp_v0_693 = *temp_s0_692;
                    if (temp_v0_693 != 0) {
                        *temp_s0_692 = temp_v0_693 - 1;
                    } else {
                        func_global_asm_80737924(var_s1_683);
                        D_global_asm_80770770[var_s6_498] = 0;
                        *temp_s0_692 = 0xA;
                        var_s1_683 = (SoundState *) *sp98;
                    }
                }
            } else if (spB0 != 0) {
                if ((spB0 == 0x128) || (spB0 == 0x306)) {
                    temp_s0_719 = var_s6_498 + &D_global_asm_80770CC8;
                    if (*temp_s0_719 == 0) {
                        func_global_asm_80737638((ALBank *) D_global_asm_8076D1F8, unkspB2, 0U, 0x3FU, *(D_global_asm_80770C18 + sp9C), 0U, sp98);
                        *temp_s0_719 = 1;
                    } else {
                        func_global_asm_80605314((Actor *) D_global_asm_807705A0[*(&D_global_asm_807707A1 + (var_s6_498 * 0x2C))], 0U);
                    }
                    var_s1_683 = (SoundState *) *sp98;
                } else if (spB0 < 0x800) {
                    func_global_asm_80737638((ALBank *) D_global_asm_8076D1F8, unkspB2, 0U, 0x3FU, *(D_global_asm_80770C18 + sp9C), 0U, sp98);
                    var_s1_683 = (SoundState *) *sp98;
                } else {
                    func_global_asm_80737638((ALBank *) D_global_asm_8076D1FC, (s16) (spB0 - 0x7FF), 0U, 0x3FU, *(D_global_asm_80770C18 + sp9C), 0U, sp98);
                    var_s1_683 = (SoundState *) *sp98;
                }
            }
            if (var_s1_683 != NULL) {
                temp_fp_807 = &D_global_asm_807707A0[var_s6_498];
                temp_a0_808 = temp_fp_807->unk0[0];
                if ((temp_a0_808 != -1) && ((D_global_asm_807705A0[temp_a0_808] != 0) || (D_global_asm_807705F8[temp_a0_808] != -1))) {
                    D_global_asm_80770DE8 = 0.0f;
                    D_global_asm_80770DEC = 0.0f;
                    temp_v0_828 = *spB4;
                    spE4 = 0;
                    var_s2_834 = 0;
                    spB0 = (s32) temp_v0_828;
                    temp_s5_837 = sp9C + D_global_asm_80770C18;
                    if ((temp_v0_828 >= 0xFD) && (temp_v0_828 < 0x142)) {
                        temp_t7_843 = *(&D_global_asm_807460AF + (temp_v0_828 * 2));
                        var_f20_847 = (f32) temp_t7_843;
                        if ((s32) temp_t7_843 < 0) {
                            var_f20_847 += 4294967296.0f;
                        }
                    } else {
                        var_f20_847 = 0.3f;
                    }
                    temp_s3_861 = spB8 + D_global_asm_80770740;
                    if (*temp_s3_861 > 0) {
                        do {
                            if (D_global_asm_807705F8[temp_fp_807->unk0[0]] != -1) {
                                var_s4_495 = 0;
                                if (*spB4 == 0x12B) {
                                    temp_s1_892 = (var_s6_498 * 0x2C) + (var_s2_834 * 2) + D_global_asm_807707A0;
                                    temp_v0_896 = func_global_asm_80659470((s32) D_global_asm_807705F8[*temp_s1_892]);
                                    spD0 = temp_v0_896;
                                    temp_v1_905 = &D_global_asm_807F6000[temp_v0_896];
                                    func_global_asm_80603340(temp_v1_905->x_position, temp_v1_905->y_position + 320.0f, temp_v1_905->z_position, 0xFFU, (u8) (s32) *(&D_global_asm_80770788 + *temp_s1_892), var_f20_847);
                                } else {
                                    temp_s0_923 = *(&D_global_asm_80770CF8 + var_s6_498);
                                    if (temp_s0_923 > 0) {
                                        temp_s1_934 = (var_s6_498 * 0x2C) + (var_s2_834 * 2) + D_global_asm_807707A0;
                                        func_global_asm_806335B0((s32) D_global_asm_807705F8[*temp_s1_934], 1U, (s32) temp_s0_923, &sp158, &sp154, &sp150);
                                        func_global_asm_80603340(sp158, sp154, sp150, 0xFFU, (u8) (s32) *(&D_global_asm_80770788 + *temp_s1_934), var_f20_847);
                                    } else if (temp_s0_923 < 0) {
                                        D_global_asm_80770DE8 = 32767.0f;
                                        D_global_asm_80770DEC = 32767.0f;
                                        D_global_asm_80770DF0 = 32767.0f;
                                        D_global_asm_80770DF4 = 32767.0f;
                                    } else {
                                        temp_s1_985 = (var_s6_498 * 0x2C) + (var_s2_834 * 2) + D_global_asm_807707A0;
                                        temp_v0_990 = func_global_asm_80659470((s32) D_global_asm_807705F8[*temp_s1_985]);
                                        spD0 = temp_v0_990;
                                        temp_v1_999 = &D_global_asm_807F6000[temp_v0_990];
                                        func_global_asm_80603340(temp_v1_999->x_position, temp_v1_999->y_position, temp_v1_999->z_position, 0xFFU, (u8) (s32) *(&D_global_asm_80770788 + *temp_s1_985), var_f20_847);
                                    }
                                }
                            } else {
                                temp_s1_1021 = (var_s6_498 * 0x2C) + (var_s2_834 * 2) + D_global_asm_807707A0;
                                temp_v0_1022 = *temp_s1_1021;
                                temp_s0_1025 = *(&D_global_asm_80770CF8 + var_s6_498);
                                var_s4_495 = D_global_asm_807705A0[temp_v0_1022];
                                if (temp_s0_1025 > 0) {
                                    getBonePosition((Actor *) var_s4_495, (s32) temp_s0_1025, &sp158, &sp154, &sp150);
                                    func_global_asm_80603340(sp158, sp154, sp150, 0xFFU, (u8) (s32) *(&D_global_asm_80770788 + *temp_s1_1021), var_f20_847);
                                } else if (temp_s0_1025 < 0) {
                                    D_global_asm_80770DE8 = 32767.0f;
                                    D_global_asm_80770DEC = 32767.0f;
                                    D_global_asm_80770DF0 = 32767.0f;
                                    D_global_asm_80770DF4 = 32767.0f;
                                } else if ((*spB4 == 0x139) && ((u8) D_global_asm_807706F8[var_s6_498] != 0)) {
                                    sp154 = M2C_FIELD(var_s4_495, f32 *, 0x80);
                                    sp158 = M2C_FIELD(var_s4_495, f32 *, 0x7C);
                                    sp150 = M2C_FIELD(var_s4_495, f32 *, 0x84);
                                    func_global_asm_80603340(sp158, sp154, sp150, 0xFFU, (u8) (s32) *(&D_global_asm_80770788 + temp_v0_1022), var_f20_847);
                                    sp158 = (f32) (((f64) func_global_asm_80612790(M2C_FIELD(var_s4_495, s16 *, 0xE6)) * 300.0) + (f64) M2C_FIELD(var_s4_495, f32 *, 0x7C));
                                    temp_f8_1114 = (f32) ((f64) M2C_FIELD(var_s4_495, f32 *, 0x84) - ((f64) func_global_asm_80612794(M2C_FIELD(var_s4_495, s16 *, 0xE6)) * 300.0));
                                    sp150 = temp_f8_1114;
                                    func_global_asm_80603340(sp158, sp154, temp_f8_1114, 0xFFU, (u8) (s32) *(&D_global_asm_80770788 + *temp_s1_1021), var_f20_847);
                                    sp158 = (f32) ((f64) M2C_FIELD(var_s4_495, f32 *, 0x7C) - ((f64) func_global_asm_80612790(M2C_FIELD(var_s4_495, s16 *, 0xE6)) * 300.0));
                                    temp_f10_1142 = (f32) (((f64) func_global_asm_80612794(M2C_FIELD(var_s4_495, s16 *, 0xE6)) * 300.0) + (f64) M2C_FIELD(var_s4_495, f32 *, 0x84));
                                    sp150 = temp_f10_1142;
                                    func_global_asm_80603340(sp158, sp154, temp_f10_1142, 0xFFU, (u8) (s32) *(&D_global_asm_80770788 + *temp_s1_1021), var_f20_847);
                                } else {
                                    func_global_asm_80603340(M2C_FIELD(var_s4_495, f32 *, 0x7C), M2C_FIELD(var_s4_495, f32 *, 0x80), M2C_FIELD(var_s4_495, f32 *, 0x84), 0xFFU, (u8) (s32) *(&D_global_asm_80770788 + temp_v0_1022), var_f20_847);
                                }
                            }
                            temp_t0_1165 = var_s2_834 * 4;
                            var_s2_834 += 1;
                            M2C_FIELD((sp + temp_t0_1165), f32 *, 0xF8) = D_global_asm_80770DE4;
                        } while (var_s2_834 < *temp_s3_861);
                        spB0 = (s32) *spB4;
                    }
                    if (D_global_asm_80770DE8 > 32767.0f) {
                        D_global_asm_80770DE8 = 32767.0f;
                    }
                    if (D_global_asm_80770DEC > 32767.0f) {
                        D_global_asm_80770DEC = 32767.0f;
                    }
                    var_f24_1199 = D_global_asm_80770DE8 + D_global_asm_80770DEC;
                    if (D_global_asm_80770DEC < D_global_asm_80770DE8) {
                        if (D_global_asm_80770DE8 > 0.0f) {
                            D_global_asm_80770DDC = (f32) (127.0 - (((f64) D_global_asm_80770DEC * 63.5) / (f64) D_global_asm_80770DE8));
                        } else {
                            goto block_77;
                        }
                    } else if (D_global_asm_80770DEC > 0.0f) {
                        D_global_asm_80770DDC = (f32) (((f64) D_global_asm_80770DE8 * 63.5) / (f64) D_global_asm_80770DEC);
                    } else {
block_77:
                        D_global_asm_80770DDC = 0.0f;
                    }
                    if (var_f24_1199 > 32767.0f) {
                        var_f24_1199 = 32767.0f;
                    }
                    if (var_f24_1199 < 0.0f) {
                        var_f24_1199 = 0.0f;
                    }
                    temp_t2_1252 = D_global_asm_80770CE0[var_s6_498];
                    var_f10_1255 = (f64) temp_t2_1252;
                    if ((s32) temp_t2_1252 < 0) {
                        var_f10_1255 += 4294967296.0;
                    }
                    var_f24_1271 = (f32) ((f64) var_f24_1199 * (var_f10_1255 / 255.0));
                    if ((global_properties_bitfield & 2) || !(global_properties_bitfield & 0x10)) {
                        var_f24_1271 = 0.0f;
                    } else {
                        switch (spB0) {             /* switch 1; irregular */
                        case 0x12F:                 /* switch 1 */
                            temp_f0_1304 = (f64) *(D_global_asm_80770BC0 + sp9C);
                            var_f24_1271 = (f32) ((f64) var_f24_1271 * (temp_f0_1304 / 9.0));
                            spE4 = (s16) (s32) (temp_f0_1304 * 1.3);
                            break;
                        case 0x12B:                 /* switch 1 */
                            func_global_asm_80650D8C(unkspD2, 1, &spCE, &spC8, &spC7);
                            temp_f0_1336 = func_global_asm_80612D1C((f32) (((f64) spCE / 27.0) * 3.1415927410125732));
                            var_f24_1271 *= temp_f0_1336;
                            *(D_global_asm_80770B68 + sp9C) = temp_f0_1336;
                            *temp_s5_837 = (f32) (((f64) temp_f0_1336 * 0.4) + 0.8);
                            spB0 = (s32) *spB4;
                            break;
                        case 0x113:                 /* switch 1 */
                            temp_f0_1361 = *(D_global_asm_80770B68 + sp9C);
                            if (temp_f0_1361 == 0.0f) {
                                var_f24_1271 = 0.0f;
                            } else {
                                *temp_s5_837 = temp_f0_1361;
                            }
                            break;
                        case 0x111:                 /* switch 1 */
                            temp_s0_1377 = sp9C + D_global_asm_80770BC0;
                            *temp_s0_1377 += 1.0f;
                            temp_f2_1385 = *temp_s0_1377;
                            if (temp_f2_1385 > 30.0f) {
                                *temp_s5_837 = (f32) (1.0 - (((f64) temp_f2_1385 - 30.0) / 30.0));
                            }
                            if (temp_f2_1385 == 40.0f) {
                                func_global_asm_80605380(temp_fp_807->unk0[0]);
                                D_global_asm_807F6000[spD0].unk7C->unk10[0] = -1;
                                spB0 = (s32) *spB4;
                            }
                            break;
                        case 0x11F:                 /* switch 1 */
                            if ((u8) D_global_asm_807706F8[var_s6_498] != 0) {
                                temp_s0_1439 = sp9C + D_global_asm_80770BC0;
                                temp_f20_1454 = func_global_asm_80612D1C((f32) ((f64) *temp_s0_1439 * 0.027925));
                                *temp_s5_837 = (f32) (((f64) func_global_asm_80612D1C((f32) (((f64) *temp_s0_1439 * 0.261799) - 1.570795)) * 0.1) + (0.2 * (f64) temp_f20_1454) + 0.6);
                                *temp_s0_1439 += 1.0f;
                                if (*(&D_global_asm_80770788 + temp_fp_807->unk0[0]) == 0) {
                                    D_global_asm_80770DDC = 63.0f;
                                    D_global_asm_80770DF4 = 100.0f;
                                    D_global_asm_80770DF0 = 0.0f;
                                }
                            } else {
                                temp_s0_1493 = sp9C + D_global_asm_80770BC0;
                                temp_f20_1508 = func_global_asm_80612D1C((f32) ((f64) *temp_s0_1493 * 0.027925));
                                temp_f2_1523 = *temp_s0_1493;
                                temp_a0_1528 = sp9C + D_global_asm_80770B68;
                                *temp_s5_837 = (f32) (((f64) func_global_asm_80612D1C((f32) (((f64) *temp_s0_1493 * 0.261799) - 1.570795)) * 0.1) + (0.5 * (f64) temp_f20_1508) + 0.6);
                                temp_f12_1547 = (f32) (1.0 - (((f64) temp_f2_1523 - 90.0) / 20.0));
                                *temp_a0_1528 = temp_f12_1547;
                                if (temp_f12_1547 > 1.0f) {
                                    *temp_a0_1528 = 1.0f;
                                } else {
                                    *temp_a0_1528 = *temp_a0_1528;
                                }
                                temp_f0_1559 = *temp_a0_1528;
                                if (temp_f0_1559 < 0.0f) {
                                    *temp_a0_1528 = 0.0f;
                                } else {
                                    *temp_a0_1528 = temp_f0_1559;
                                }
                                temp_f0_1570 = temp_f2_1523 / 20.0f;
                                temp_f24_1575 = var_f24_1271 * *temp_a0_1528;
                                *temp_a0_1528 = temp_f0_1570;
                                if (temp_f0_1570 < 1.0f) {
                                    *temp_a0_1528 = *temp_a0_1528;
                                } else {
                                    *temp_a0_1528 = 1.0f;
                                }
                                temp_f0_1594 = (f64) *temp_s5_837;
                                *temp_s0_1493 = temp_f2_1523 + 1.0f;
                                var_f24_1271 = temp_f24_1575 * *temp_a0_1528;
                                if (temp_f0_1594 > 0.2) {
                                    *temp_s5_837 = (f32) temp_f0_1594;
                                } else {
                                    *temp_s5_837 = (f32) 0.2;
                                }
                                if (*temp_s0_1493 == 110.0f) {
                                    temp_a0_1618 = temp_fp_807->unk0[0];
                                    if (D_global_asm_807705F8[temp_a0_1618] != -1) {
                                        func_global_asm_80605380(temp_a0_1618);
                                        D_global_asm_807F6000[spD0].unk7C->unk10[0] = -1;
                                    } else {
                                        func_global_asm_80605314((Actor *) var_s4_495, 0U);
                                        func_global_asm_80602B60(0x3B, 0U);
                                    }
                                }
                            }
                            spB0 = (s32) *spB4;
                            break;
                        case 0x131:                 /* switch 1 */
                            if (M2C_FIELD(var_s4_495, s32 *, 0x58) == 0xB9) {
                                D_global_asm_80770770[var_s6_498] = 8;
                                *temp_s5_837 = (f32) (((f64) M2C_FIELD(var_s4_495, s16 *, 0x72) / 80.0) + 1.0);
                                var_f24_1271 *= 1.0f / *temp_s5_837;
                            } else {
                                temp_a0_1690 = sp9C + D_global_asm_80770B68;
                                *temp_a0_1690 = 0.0f;
                                temp_s0_1694 = &D_global_asm_807707A0[var_s6_498];
                                var_s2_1695 = 0;
                                *temp_s5_837 = 200.0f;
                                if (*temp_s3_861 > 0) {
                                    do {
                                        temp_f0_1710 = (f32) M2C_FIELD(D_global_asm_807705A0[temp_s0_1694->unk0[var_s2_1695]], s16 *, 0x72);
                                        if (temp_f0_1710 < *temp_s5_837) {
                                            *temp_s5_837 = temp_f0_1710;
                                            *temp_a0_1690 = (f32) var_s2_1695;
                                        }
                                        var_s2_1695 += 1;
                                    } while (var_s2_1695 < *temp_s3_861);
                                }
                                temp_a2_1740 = D_global_asm_807705A0[temp_s0_1694->unk0[(s16) (s32) *temp_a0_1690]];
                                temp_v1_1741 = M2C_FIELD(temp_a2_1740, s16 *, 0x72);
                                temp_a1_1742 = temp_v1_1741 - 0x78;
                                var_v0_1744 = 0x78 - temp_v1_1741;
                                if (temp_a1_1742 > 0) {
                                    var_v0_1744 = temp_a1_1742;
                                }
                                temp_f0_1759 = (f32) (2.0 - ((f64) var_v0_1744 / 120.0));
                                *temp_s5_837 = temp_f0_1759;
                                if ((f64) temp_f0_1759 > 0.2) {
                                    *temp_s5_837 = (f32) (f64) *temp_s5_837;
                                } else {
                                    *temp_s5_837 = (f32) 0.2;
                                }
                                *temp_a0_1690 = (f32) ((f64) M2C_FIELD(temp_a2_1740, f32 *, 0x74) / 20.0);
                                temp_f0_1789 = *temp_a0_1690;
                                if (temp_f0_1789 < 1.0f) {
                                    *temp_a0_1690 = temp_f0_1789;
                                } else {
                                    *temp_a0_1690 = 1.0f;
                                }
                                temp_f0_1801 = *temp_a0_1690;
                                if (temp_f0_1801 > 0.0f) {
                                    *temp_a0_1690 = temp_f0_1801;
                                } else {
                                    *temp_a0_1690 = 0.0f;
                                }
                                var_f24_1271 *= *temp_a0_1690;
                            }
                            break;
                        case 0x10E:                 /* switch 1 */
                            temp_v0_1816 = M2C_FIELD(var_s4_495, s32 *, 0x58);
                            if (temp_v0_1816 == 0x139) {
                                temp_s0_1822 = sp9C + D_global_asm_80770BC0;
                                temp_f2_1823 = *temp_s0_1822;
                                var_v0_1827 = 0;
                                if (temp_f2_1823 <= 0.0f) {
                                    var_v0_1827 = 1;
                                }
                                *temp_s0_1822 = temp_f2_1823 - 1.0f;
                                if (var_v0_1827 != 0) {
                                    temp_v0_1835 = func_global_asm_806119A0();
                                    var_f4_1840 = (f64) temp_v0_1835;
                                    if (temp_v0_1835 < 0) {
                                        var_f4_1840 += 4294967296.0;
                                    }
                                    *temp_s0_1822 = (f32) (((var_f4_1840 / 4294967295.0) * 2.0) + 2.0);
                                    temp_v0_1855 = func_global_asm_806119A0();
                                    var_f6_1861 = (f64) temp_v0_1855;
                                    if (temp_v0_1855 < 0) {
                                        var_f6_1861 += 4294967296.0;
                                    }
                                    *(D_global_asm_80770B68 + sp9C) = (f32) (((0.925 + (0.15 * (var_f6_1861 / 4294967295.0))) - (f64) *temp_s5_837) / (f64) *temp_s0_1822);
                                    spB0 = (s32) *spB4;
                                }
                                var_f24_1271 = (f32) ((f64) var_f24_1271 * 0.5);
                            } else if (temp_v0_1816 == 2) {
                                temp_s0_1902 = sp9C + D_global_asm_80770BC0;
                                temp_f2_1903 = *temp_s0_1902;
                                var_v0_1907 = 0;
                                if (temp_f2_1903 <= 0.0f) {
                                    var_v0_1907 = 1;
                                }
                                *temp_s0_1902 = temp_f2_1903 - 1.0f;
                                if (var_v0_1907 != 0) {
                                    temp_v0_1915 = func_global_asm_806119A0();
                                    var_f4_1920 = (f64) temp_v0_1915;
                                    if (temp_v0_1915 < 0) {
                                        var_f4_1920 += 4294967296.0;
                                    }
                                    *temp_s0_1902 = (f32) (((var_f4_1920 / 4294967295.0) * 2.0) + 2.0);
                                    temp_v0_1935 = func_global_asm_806119A0();
                                    var_f10_1941 = (f64) temp_v0_1935;
                                    if (temp_v0_1935 < 0) {
                                        var_f10_1941 += 4294967296.0;
                                    }
                                    *(D_global_asm_80770B68 + sp9C) = (f32) (((1.2 + (0.15 * (var_f10_1941 / 4294967295.0))) - (f64) *temp_s5_837) / (f64) *temp_s0_1902);
                                    spB0 = (s32) *spB4;
                                }
                                spE4 = 0xE;
                                var_f24_1271 = (f32) ((f64) var_f24_1271 * 0.9);
                            } else {
                            case 0x108:             /* switch 1 */
                            case 0x10F:             /* switch 1 */
                                temp_s0_1981 = sp9C + D_global_asm_80770BC0;
                                temp_f2_1982 = *temp_s0_1981;
                                var_v0_1988 = 0;
                                if (temp_f2_1982 <= 0.0f) {
                                    var_v0_1988 = 1;
                                }
                                *temp_s0_1981 = temp_f2_1982 - 1.0f;
                                temp_s1_1995 = &D_global_asm_80770770[var_s6_498];
                                if (var_v0_1988 != 0) {
                                    if (spB0 == 0x108) {
                                        temp_v0_2000 = M2C_FIELD(var_s4_495, s16 *, 0x134);
                                        if ((temp_v0_2000 != 0) && (temp_v0_2000 != 1)) {
                                            if (temp_v0_2000 != 2) {
                                                if (temp_v0_2000 == 3) {
                                                    temp_v0_2010 = func_global_asm_806119A0();
                                                    var_f4_2015 = (f64) temp_v0_2010;
                                                    if (temp_v0_2010 < 0) {
                                                        var_f4_2015 += 4294967296.0;
                                                    }
                                                    *temp_s0_1981 = (f32) (((var_f4_2015 / 4294967295.0) * 2.0) + 3.0);
                                                    temp_v0_2031 = func_global_asm_806119A0();
                                                    var_f8_2037 = (f64) temp_v0_2031;
                                                    if (temp_v0_2031 < 0) {
                                                        var_f8_2037 += 4294967296.0;
                                                    }
                                                    *(D_global_asm_80770B68 + sp9C) = (f32) (((0.95 + (0.1 * (var_f8_2037 / 4294967295.0))) - (f64) *temp_s5_837) / (f64) *temp_s0_1981);
                                                    spB0 = (s32) *spB4;
                                                }
                                            } else {
                                                temp_v0_2066 = func_global_asm_806119A0();
                                                var_f4_2073 = (f64) temp_v0_2066;
                                                if (temp_v0_2066 < 0) {
                                                    var_f4_2073 += 4294967296.0;
                                                }
                                                *temp_s0_1981 = (f32) (((var_f4_2073 / 4294967295.0) * 2.0) + 2.0);
                                                temp_v0_2084 = func_global_asm_806119A0();
                                                var_f10_2091 = (f64) temp_v0_2084;
                                                if (temp_v0_2084 < 0) {
                                                    var_f10_2091 += 4294967296.0;
                                                }
                                                *(D_global_asm_80770B68 + sp9C) = (f32) (((0.85 + (0.5 * (var_f10_2091 / 4294967295.0))) - (f64) *temp_s5_837) / (f64) *temp_s0_1981);
                                                spB0 = (s32) *spB4;
                                            }
                                        } else {
                                            temp_v0_2120 = func_global_asm_806119A0();
                                            var_f18_2125 = (f64) temp_v0_2120;
                                            if (temp_v0_2120 < 0) {
                                                var_f18_2125 += 4294967296.0;
                                            }
                                            *temp_s0_1981 = (f32) (((var_f18_2125 / 4294967295.0) * 1.0) + 2.0);
                                            temp_v0_2141 = func_global_asm_806119A0();
                                            var_f4_2148 = (f64) temp_v0_2141;
                                            if (temp_v0_2141 < 0) {
                                                var_f4_2148 += 4294967296.0;
                                            }
                                            *(D_global_asm_80770B68 + sp9C) = (f32) (((0.9 + (0.5 * (var_f4_2148 / 4294967295.0))) - (f64) *temp_s5_837) / (f64) *temp_s0_1981);
                                            spB0 = (s32) *spB4;
                                        }
                                    } else {
                                        temp_v0_2177 = func_global_asm_806119A0();
                                        var_f18_2184 = (f64) temp_v0_2177;
                                        if (temp_v0_2177 < 0) {
                                            var_f18_2184 += 4294967296.0;
                                        }
                                        *temp_s0_1981 = (f32) (((var_f18_2184 / 4294967295.0) * 2.0) + 2.0);
                                        temp_v0_2195 = func_global_asm_806119A0();
                                        var_f4_2209 = (f64) temp_v0_2195;
                                        if (temp_v0_2195 < 0) {
                                            var_f4_2209 += 4294967296.0;
                                        }
                                        *(D_global_asm_80770B68 + sp9C) = (f32) (((((f64) *(D_global_asm_80770C70 + sp9C) - 0.075) + (0.15 * (var_f4_2209 / 4294967295.0))) - (f64) *temp_s5_837) / (f64) *temp_s0_1981);
                                        spB0 = (s32) *spB4;
                                    }
                                }
                                *temp_s5_837 += *(D_global_asm_80770B68 + sp9C);
                                if (*temp_s3_861 >= 2) {
                                    var_f12_2245 = 10000.0f;
                                    var_s2_2246 = 0;
                                    var_f2_2248 = 10000.0f;
                                    if (*temp_s3_861 > 0) {
                                        do {
                                            temp_f0_2252 = M2C_FIELD((sp + (var_s2_2246 * 4)), f32 *, 0xF8);
                                            temp_cond_2255 = temp_f0_2252 < var_f2_2248;
                                            var_s2_2246 += 1;
                                            if (temp_cond_2255) {
                                                var_f12_2245 = var_f2_2248;
                                                var_f2_2248 = temp_f0_2252;
                                            } else if (temp_f0_2252 < var_f12_2245) {
                                                var_f12_2245 = temp_f0_2252;
                                            }
                                        } while (var_s2_2246 < *temp_s3_861);
                                    }
                                    spF0 = var_f2_2248;
                                    spF4 = var_f12_2245;
                                    temp_f18_2286 = (s32) (14.0 - ((f64) (var_f12_2245 - var_f2_2248) / 20.0));
                                    spE4 = (s16) temp_f18_2286;
                                    if ((s16) temp_f18_2286 < 0) {
                                        spE4 = 0;
                                    }
                                    var_f0_2316 = (f32) ((((f64) D_global_asm_80770DDC - 63.5) * (1.0 + ((f64) spE4 / 15.0))) + 63.5);
                                    D_global_asm_80770DDC = var_f0_2316;
                                    if (var_f0_2316 > 127.0f) {
                                        var_f0_2316 = 127.0f;
                                        D_global_asm_80770DDC = 127.0f;
                                    }
                                    if (var_f0_2316 < 0.0f) {
                                        D_global_asm_80770DDC = 0.0f;
                                    }
                                }
                                if (spE4 != *temp_s1_1995) {
                                    *temp_s1_1995 = (u8) spE4;
                                }
                            }
                            break;
                        case 0x104:                 /* switch 1 */
                            temp_s0_2349 = sp9C + D_global_asm_80770BC0;
                            temp_f2_2350 = *temp_s0_2349;
                            if (temp_f2_2350 < 30.0f) {
                                *temp_s0_2349 = temp_f2_2350 + 1.0f;
                                *temp_s5_837 = (f32) ((f64) *temp_s5_837 * 1.02);
                            }
                            break;
                        case 0x118:                 /* switch 1 */
                            if (M2C_FIELD(var_s4_495, s32 *, 0x58) != 0x139) {
                                temp_s0_2377 = sp9C + D_global_asm_80770BC0;
                                temp_f2_2380 = *temp_s0_2377;
                                var_v0_2384 = 0;
                                if (temp_f2_2380 >= 2.0f) {
                                    var_v0_2384 = 1;
                                }
                                *temp_s0_2377 = temp_f2_2380 + 1.0f;
                                if (var_v0_2384 != 0) {
                                    temp_v0_2392 = func_global_asm_806119A0();
                                    var_f4_2397 = (f32) temp_v0_2392;
                                    if (temp_v0_2392 < 0) {
                                        var_f4_2397 += 4294967296.0f;
                                    }
                                    *temp_s0_2377 = var_f4_2397;
                                    if (D_global_asm_80770DF0 < D_global_asm_80770DF4) {
                                        spE6 |= 0x80;
                                    }
                                    playSound((s16) ((func_global_asm_806119A0() & 3) + 0x90), (s32) var_f24_1271, D_global_asm_80770DDC, 1.0f, 0x1EU, (u8) (s32) spE6);
                                    *temp_s0_2377 = 0.0f;
                                    spB0 = (s32) *spB4;
                                }
                            }
                            *temp_s5_837 = (f32) ((f64) *temp_s5_837 * 0.99);
                            break;
                        case 0x219:                 /* switch 1 */
                            temp_s0_2447 = sp9C + D_global_asm_80770BC0;
                            temp_f2_2448 = *temp_s0_2447;
                            var_v0_2452 = 0;
                            if (temp_f2_2448 <= 0.0f) {
                                var_v0_2452 = 1;
                            }
                            *temp_s0_2447 = temp_f2_2448 - 1.0f;
                            if (var_v0_2452 != 0) {
                                temp_v0_2460 = func_global_asm_806119A0();
                                var_f18_2465 = (f64) temp_v0_2460;
                                if (temp_v0_2460 < 0) {
                                    var_f18_2465 += 4294967296.0;
                                }
                                *temp_s0_2447 = (f32) (((var_f18_2465 / 4294967295.0) * 6.0) + 2.0);
                                temp_v0_2481 = func_global_asm_806119A0();
                                var_f8_2487 = (f64) temp_v0_2481;
                                if (temp_v0_2481 < 0) {
                                    var_f8_2487 += 4294967296.0;
                                }
                                *(D_global_asm_80770B68 + sp9C) = (f32) (((0.84089 + (0.21857 * (var_f8_2487 / 4294967295.0))) - (f64) *temp_s5_837) / (f64) *temp_s0_2447);
                                spB0 = (s32) *spB4;
                            }
                            *temp_s5_837 += *(D_global_asm_80770B68 + sp9C);
                            break;
                        case 0x132:                 /* switch 1 */
                            temp_s0_2527 = sp9C + D_global_asm_80770BC0;
                            temp_f2_2528 = *temp_s0_2527;
                            var_v0_2532 = 0;
                            if (temp_f2_2528 <= 0.0f) {
                                var_v0_2532 = 1;
                            }
                            *temp_s0_2527 = temp_f2_2528 - 1.0f;
                            if (var_v0_2532 != 0) {
                                temp_v0_2540 = func_global_asm_806119A0();
                                var_f18_2545 = (f64) temp_v0_2540;
                                if (temp_v0_2540 < 0) {
                                    var_f18_2545 += 4294967296.0;
                                }
                                *temp_s0_2527 = (f32) (((var_f18_2545 / 4294967295.0) * 6.0) + 2.0);
                                temp_v0_2561 = func_global_asm_806119A0();
                                var_f4_2567 = (f64) temp_v0_2561;
                                if (temp_v0_2561 < 0) {
                                    var_f4_2567 += 4294967296.0;
                                }
                                *(D_global_asm_80770B68 + sp9C) = (f32) (((0.8 + (0.2 * (var_f4_2567 / 4294967295.0))) - (f64) *temp_s5_837) / (f64) *temp_s0_2527);
                                spB0 = (s32) *spB4;
                            }
                            *temp_s5_837 += *(D_global_asm_80770B68 + sp9C);
                            break;
                        case 0x116:                 /* switch 1 */
                            temp_s0_2607 = sp9C + D_global_asm_80770BC0;
                            temp_f2_2608 = *temp_s0_2607;
                            if (temp_f2_2608 > 0.0f) {
                                temp_f14_2615 = *temp_s5_837;
                                *temp_s0_2607 = temp_f2_2608 - 1.0f;
                                *temp_s5_837 = temp_f14_2615 + ((*(D_global_asm_80770B68 + sp9C) - temp_f14_2615) / temp_f2_2608);
                            }
                            D_global_asm_80770DE8 = (f32) (2.0 * ((f64) *temp_s5_837 - 0.2));
                            var_f2_2640 = D_global_asm_80770DE8;
                            if ((f64) var_f2_2640 > 1.0) {
                                var_f2_2640 = 1.0f;
                                D_global_asm_80770DE8 = 1.0f;
                            }
                            if (var_f2_2640 < 0.0f) {
                                D_global_asm_80770DE8 = 0.0f;
                                var_f2_2640 = D_global_asm_80770DE8;
                            }
                            var_f24_1271 *= var_f2_2640;
                            break;
                        case 0x107:                 /* switch 1 */
                        case 0x12E:                 /* switch 1 */
                            temp_s0_2664 = sp9C + D_global_asm_80770BC0;
                            temp_f2_2665 = *temp_s0_2664;
                            if (temp_f2_2665 > 0.0f) {
                                temp_f14_2672 = *temp_s5_837;
                                *temp_s0_2664 = temp_f2_2665 - 1.0f;
                                *temp_s5_837 = temp_f14_2672 + ((*(D_global_asm_80770B68 + sp9C) - temp_f14_2672) / temp_f2_2665);
                            }
                            var_f24_1271 *= M2C_FIELD(var_s4_495, f32 *, 0x74);
                            break;
                        case 0x115:                 /* switch 1 */
                            temp_s0_2692 = sp9C + D_global_asm_80770BC0;
                            temp_f2_2693 = *temp_s0_2692;
                            if (temp_f2_2693 > 0.0f) {
                                temp_f14_2700 = *temp_s5_837;
                                *temp_s0_2692 = temp_f2_2693 - 1.0f;
                                *temp_s5_837 = temp_f14_2700 + ((*(D_global_asm_80770B68 + sp9C) - temp_f14_2700) / temp_f2_2693);
                            }
                            D_global_asm_80770DE8 = (f32) (1.0 - (((f64) *temp_s5_837 - 1.0) * 0.9));
                            var_f2_2731 = D_global_asm_80770DE8;
                            if ((f64) var_f2_2731 > 1.0) {
                                var_f2_2731 = 1.0f;
                                D_global_asm_80770DE8 = 1.0f;
                            }
                            if (var_f2_2731 < 0.0f) {
                                D_global_asm_80770DE8 = 0.0f;
                                var_f2_2731 = D_global_asm_80770DE8;
                            }
                            var_f24_1271 *= var_f2_2731;
                            break;
                        case 0x12D:                 /* switch 1 */
                            temp_s0_2755 = sp9C + D_global_asm_80770BC0;
                            temp_f2_2756 = *temp_s0_2755;
                            if (temp_f2_2756 > 0.0f) {
                                temp_f14_2763 = *temp_s5_837;
                                *temp_s0_2755 = temp_f2_2756 - 1.0f;
                                *temp_s5_837 = temp_f14_2763 + ((*(D_global_asm_80770B68 + sp9C) - temp_f14_2763) / temp_f2_2756);
                            }
                            D_global_asm_80770DE8 = (f32) (1.0 - ((f64) (*temp_s5_837 - 1.0f) * 0.9));
                            var_f2_2791 = D_global_asm_80770DE8;
                            if ((f64) var_f2_2791 > 1.0) {
                                var_f2_2791 = 1.0f;
                                D_global_asm_80770DE8 = 1.0f;
                            }
                            if (var_f2_2791 < 0.0f) {
                                D_global_asm_80770DE8 = 0.0f;
                                var_f2_2791 = D_global_asm_80770DE8;
                            }
                            var_f24_1271 *= var_f2_2791;
                            break;
                        case 0x12C:                 /* switch 1 */
                            var_f24_1271 *= *(D_global_asm_80770B68 + sp9C);
                            break;
                        case 0x122:                 /* switch 1 */
                            D_global_asm_80770590 = (f32) ((f64) M2C_FIELD(var_s4_495, f32 *, 0xB8) / 600.0);
                            temp_f0_2834 = (f64) D_global_asm_80770590;
                            if (temp_f0_2834 > 0.8) {
                                D_global_asm_80770590 = (f32) 0.8;
                            } else {
                                D_global_asm_80770590 = (f32) temp_f0_2834;
                            }
                            var_f24_1271 *= D_global_asm_80770590;
                            break;
                        default:                    /* switch 1 */
                            temp_s0_2860 = sp9C + D_global_asm_80770BC0;
                            temp_f2_2861 = *temp_s0_2860;
                            if (temp_f2_2861 > 0.0f) {
                                temp_f14_2868 = *temp_s5_837;
                                *temp_s0_2860 = temp_f2_2861 - 1.0f;
                                *temp_s5_837 = temp_f14_2868 + ((*(D_global_asm_80770B68 + sp9C) - temp_f14_2868) / temp_f2_2861);
                            }
                            break;
                        }
                    }
                    switch (spB0) {                 /* switch 2 */
                    case 0x119:                     /* switch 2 */
                        var_f16_2893 = 1.0f;
                        var_f24_1271 = *temp_s5_837 * 32767.0f;
                        D_global_asm_80770DDC = 63.0f;
                        break;
                    case 0xFD:                      /* switch 2 */
                    case 0x108:                     /* switch 2 */
                    case 0x10E:                     /* switch 2 */
                        if (M2C_FIELD(var_s4_495, s32 *, 0x58) == 0x139) {
                            temp_v0_2907 = sp9C + &D_global_asm_80770688;
                            temp_f0_2910 = *temp_v0_2907;
                            if (D_global_asm_80770DE4 < temp_f0_2910) {
                                var_f12_2917 = temp_f0_2910 - D_global_asm_80770DE4;
                                var_f20_2919 = var_f12_2917;
                            } else {
                                var_f12_2917 = temp_f0_2910 - D_global_asm_80770DE4;
                                var_f20_2919 = -var_f12_2917;
                            }
                            if (var_f20_2919 < 20.0f) {
                                var_f16_2939 = (f32) (((f64) var_f12_2917 / 30.0) + 1.0);
                                var_f0_2940 = (f64) var_f16_2939;
                                if (var_f0_2940 > 1.18) {
                                    var_f16_2939 = 1.18f;
                                    var_f0_2940 = (f64) 1.18f;
                                }
                                if (var_f0_2940 < 0.85) {
                                    var_f16_2939 = 0.85f;
                                }
                                var_f16_2893 = *temp_s5_837 * (var_f16_2939 * var_f16_2939);
                            } else {
                                var_f16_2893 = *temp_s5_837;
                            }
                            *temp_v0_2907 = D_global_asm_80770DE4;
                        } else {
                        case 0x13F:                 /* switch 2 */
                        case 0x140:                 /* switch 2 */
                        case 0x141:                 /* switch 2 */
                            temp_v0_2971 = sp9C + &D_global_asm_80770688;
                            var_f16_2985 = (f32) (((f64) (*temp_v0_2971 - D_global_asm_80770DE4) / 900.0) + 1.0);
                            var_f0_2986 = (f64) var_f16_2985;
                            if (var_f0_2986 > 1.18) {
                                var_f16_2985 = 1.0f;
                                var_f0_2986 = (f64) 1.0f;
                            }
                            if (var_f0_2986 < 0.85) {
                                var_f16_2985 = 1.0f;
                            }
                            *temp_v0_2971 = D_global_asm_80770DE4;
                            var_f16_2893 = *temp_s5_837 * (var_f16_2985 * var_f16_2985);
                        }
                        break;
                    case 0x107:                     /* switch 2 */
                    case 0x10F:                     /* switch 2 */
                    case 0x114:                     /* switch 2 */
                    case 0x12E:                     /* switch 2 */
                    case 0x130:                     /* switch 2 */
                        temp_v0_3014 = sp9C + &D_global_asm_80770688;
                        temp_f0_3015 = *temp_v0_3014;
                        if (D_global_asm_80770DE4 < temp_f0_3015) {
                            var_f12_3023 = temp_f0_3015 - D_global_asm_80770DE4;
                            var_f20_3025 = var_f12_3023;
                        } else {
                            var_f12_3023 = temp_f0_3015 - D_global_asm_80770DE4;
                            var_f20_3025 = -var_f12_3023;
                        }
                        if (var_f20_3025 < 20.0f) {
                            var_f16_3045 = (f32) (((f64) var_f12_3023 / 100.0) + 1.0);
                            var_f0_3046 = (f64) var_f16_3045;
                            if (var_f0_3046 > 1.18) {
                                var_f16_3045 = 1.18f;
                                var_f0_3046 = (f64) 1.18f;
                            }
                            if (var_f0_3046 < 0.85) {
                                var_f16_3045 = 0.85f;
                            }
                            *temp_v0_3014 = D_global_asm_80770DE4;
                            var_f16_2893 = *temp_s5_837 * (var_f16_3045 * var_f16_3045);
                        } else {
                            *temp_v0_3014 = D_global_asm_80770DE4;
                        default:                    /* switch 2 */
                            var_f16_2893 = *temp_s5_837;
                        }
                        break;
                    }
                    D_global_asm_80770F38 = var_f16_2893;
                    if (spB0 == 0x10D) {
                        D_global_asm_80770F38 = var_f16_2893;
                        if (current_map != MAP_AZTEC_BEETLE_RACE) {
                            if (current_map == MAP_CAVES_BEETLE_RACE) {
                                D_global_asm_80770F38 = var_f16_2893;
                                goto block_303;
                            }
                            D_global_asm_80770F38 = var_f16_2893;
                            var_f0_3155 = D_global_asm_80770590;
                            if (D_global_asm_80770594 != M2C_FIELD(var_s4_495, f32 *, 0xB8)) {
                                temp_f10_3164 = (D_global_asm_80770594 * 32767.0f) / 200.0f;
                                D_global_asm_80770F38 = temp_f10_3164;
                                var_f0_3155 = (f32) ((f64) var_f0_3155 + ((f64) (temp_f10_3164 - var_f0_3155) * 0.3));
                                D_global_asm_80770590 = var_f0_3155;
                            } else {
                                temp_f16_3179 = D_global_asm_80770F38;
                                if (var_f0_3155 > 5000.0f) {
                                    temp_f2_3191 = var_f0_3155 - 350.0f;
                                    if (temp_f2_3191 < 5000.0f) {
                                        D_global_asm_80770590 = 5000.0f;
                                    } else {
                                        D_global_asm_80770590 = temp_f2_3191;
                                    }
                                    D_global_asm_80770F38 = temp_f16_3179;
                                    var_f0_3155 = D_global_asm_80770590;
                                } else {
                                    D_global_asm_80770F38 = temp_f16_3179;
                                    if (var_f0_3155 < 5000.0f) {
                                        D_global_asm_80770F38 = temp_f16_3179;
                                        temp_f12_3225 = var_f0_3155 + 350.0f;
                                        if (temp_f12_3225 > 5000.0f) {
                                            var_f0_3155 = 5000.0f;
                                            D_global_asm_80770590 = 5000.0f;
                                        } else {
                                            D_global_asm_80770590 = temp_f12_3225;
                                            var_f0_3155 = D_global_asm_80770590;
                                        }
                                    }
                                }
                            }
                            var_f24_1271 = (f32) ((f64) var_f24_1271 * ((f64) var_f0_3155 / 32767.0));
                            if ((M2C_FIELD(var_s4_495, f32 *, 0x80) - M2C_FIELD(var_s4_495, f32 *, 0xA4)) > 5.0f) {
                                var_f24_1271 = 0.0f;
                            }
                            D_global_asm_80770594 = M2C_FIELD(var_s4_495, f32 *, 0xB8);
                            temp_f6_3274 = (f32) ((f64) (M2C_FIELD(var_s4_495, f32 *, 0xB8) / 150.0f) + 0.5);
                            D_global_asm_80770F38 = temp_f6_3274;
                            D_global_asm_80770F38 = temp_f6_3274 * *temp_s5_837;
                        } else {
block_303:
                            D_global_asm_80770590 = (f32) ((f64) M2C_FIELD(var_s4_495, f32 *, 0xB8) / 600.0);
                            temp_f0_3103 = (f64) D_global_asm_80770590;
                            if (temp_f0_3103 > 0.8) {
                                D_global_asm_80770590 = (f32) 0.8;
                            } else {
                                D_global_asm_80770590 = (f32) temp_f0_3103;
                            }
                            var_f24_1271 *= D_global_asm_80770590;
                            if ((M2C_FIELD(var_s4_495, f32 *, 0x80) - M2C_FIELD(var_s4_495, f32 *, 0xA4)) > 5.0f) {
                                var_f24_1271 = 0.0f;
                            }
                            D_global_asm_80770594 = M2C_FIELD(var_s4_495, f32 *, 0xB8);
                            D_global_asm_80770F38 = (f32) ((f64) (M2C_FIELD(var_s4_495, f32 *, 0xB8) / 550.0f) + 0.5);
                        }
                    }
                    if (var_s4_495 != 0) {
                        temp_v0_3282 = M2C_FIELD(var_s4_495, s16 *, 0x72);
                        if ((temp_v0_3282 != 0) && (spB0 != 0x131) && (temp_v0_3282 != M2C_FIELD(*M2C_FIELD(var_s4_495, void ***, 4), s16 *, 0x10))) {
                            func_global_asm_80605314((Actor *) var_s4_495, 0U);
                        }
                    }
                    var_f16_3302 = D_global_asm_80770F38;
                    if (var_f24_1271 > 32767.0f) {
                        var_f24_1271 = 32767.0f;
                    }
                    if ((D_global_asm_80745838 != 0) && ((temp_v0_3315 = *spB4, (temp_v0_3315 == 0x101)) || (temp_v0_3315 == 0x126))) {
                        temp_f0_3327 = var_f24_1271 * 2.0f;
                        var_f16_3302 = (f32) ((f64) var_f16_3302 * 0.9);
                        if (temp_f0_3327 > 32767.0f) {
                            var_f24_1271 = 32767.0f;
                        } else {
                            var_f24_1271 = temp_f0_3327;
                        }
                    }
                    if (spE4 != 0) {
                        spE6 = spE4 * 8;
                    } else {
                        spE6 = 0;
                    }
                    if (D_global_asm_80770DF0 < D_global_asm_80770DF4) {
                        spE6 |= 0x80;
                    }
                    D_global_asm_80770F38 = var_f16_3302;
                    if ((f64) var_f16_3302 < 0.17) {
                        D_global_asm_80770F38 = 0.17f;
                    }
                    func_global_asm_80737AC4((s32) *sp98, 0x100, (s32) spE6);
                    temp_v1_3374 = spB8 + &D_global_asm_80770D10;
                    temp_v0_3375 = *temp_v1_3374;
                    temp_f0_3378 = (f32) temp_v0_3375;
                    if (var_f24_1271 != temp_f0_3378) {
                        if (temp_v0_3375 != -1) {
                            if (temp_f0_3378 < var_f24_1271) {
                                var_f0_3392 = (f32) (temp_v0_3375 + 0x1F40);
                                if (var_f0_3392 < var_f24_1271) {
                                    goto block_350;
                                }
                            } else {
                                var_f0_3392 = (f32) (temp_v0_3375 - 0x1F40);
                                if (var_f24_1271 < var_f0_3392) {
block_350:
                                    var_f24_1271 = var_f0_3392;
                                }
                            }
                        }
                        temp_f18_3409 = (s32) var_f24_1271;
                        *temp_v1_3374 = (s16) temp_f18_3409;
                        func_global_asm_80737AC4((s32) *sp98, 8, temp_f18_3409);
                    }
                    temp_f10_3423 = (s32) D_global_asm_80770DDC;
                    temp_a3_3425 = spB8 + &D_global_asm_80770D40;
                    temp_v0_3426 = *temp_a3_3425;
                    var_a2_3432 = (s16) temp_f10_3423;
                    if ((s16) temp_f10_3423 != temp_v0_3426) {
                        if (temp_v0_3426 != -1) {
                            temp_v1_3438 = temp_v0_3426 - 8;
                            if (temp_v0_3426 < (s16) temp_f10_3423) {
                                temp_v1_3439 = temp_v0_3426 + 8;
                                if (temp_v1_3439 < (s16) temp_f10_3423) {
                                    var_a2_3432 = temp_v1_3439;
                                }
                            } else if (var_a2_3432 < temp_v1_3438) {
                                var_a2_3432 = temp_v1_3438;
                            }
                        }
                        *temp_a3_3425 = var_a2_3432;
                        func_global_asm_80737AC4((s32) *sp98, 4, (s32) var_a2_3432);
                    }
                    temp_v0_3465 = sp9C + &D_global_asm_80770D70;
                    if (D_global_asm_80770F38 != *temp_v0_3465) {
                        *temp_v0_3465 = D_global_asm_80770F38;
                        func_global_asm_80737AC4((s32) *sp98, 0x10, M2C_BITWISE(s32, D_global_asm_80770F38));
                    }
                }
            }
        }
        temp_t2_3482 = (var_s6_498 + 1) & 0xFF;
        var_s6_498 = temp_t2_3482;
    } while (temp_t2_3482 < 0x16);
    extra_player_info_pointer = (PlayerAdditionalActorData *) character_change_array->playerPointer->AAD_as_array[0];
    temp_s0_3496 = extra_player_info_pointer->unk104->AAD_as_array[0];
    if ((M2C_FIELD(temp_s0_3496, u8 *, 0xFA) != 0) && (character_change_array->look_at_eye[1] < (M2C_FIELD(temp_s0_3496, f32 *, 0x90) + 3.0f)) && (D_global_asm_80745838 == 0) && ((s32) cc_number_of_players < 2)) {
        D_global_asm_80745838 = 1;
        func_global_asm_806049CC(0);
        func_global_asm_806049CC(1);
    }
    if (((M2C_FIELD(temp_s0_3496, u8 *, 0xFA) == 0) || ((M2C_FIELD(temp_s0_3496, f32 *, 0x90) + 3.0f) < character_change_array->look_at_eye[1])) && (D_global_asm_80745838 == 1)) {
        D_global_asm_80745838 = 0;
        func_global_asm_806049CC(0);
        func_global_asm_806049CC(1);
    }
}
/* Warning: struct N_PVoice_s is not defined (only forward-declared) */
#endif

void playSoundAtActorPosition(Actor *arg0, s16 arg1, u8 arg2, s16 arg3, u8 arg4) {
    s32 var_v0;

    if (((arg0->y_position + 20.0f) < arg0->unkAC) && ((arg1 < 0x355) || (arg1 >= 0x35E))) {
        var_v0 = 0x5A;
    } else {
        var_v0 = 0;
    }
    playSoundAtPosition(arg0->x_position, arg0->y_position, arg0->z_position, arg1, arg2, arg3, arg4, 0x4B, 0.3f, var_v0);
}

void playSoundAtProp(s16 arg0, s16 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, f32 arg6) {
    playSoundAtPosition(D_global_asm_807F6000[arg0].x_position, D_global_asm_807F6000[arg0].y_position, D_global_asm_807F6000[arg0].z_position, arg1, arg2, arg3, arg4, arg5, arg6, 0);
}

void func_global_asm_8060956C(f32, f32, f32, s16, u8, f32, u8, u8);

void func_global_asm_8060866C(Actor *arg0, s16 arg1, u8 arg2, f32 arg3, u8 arg4, u8 arg5) {
    func_global_asm_8060956C(arg0->x_position, arg0->y_position, arg0->z_position, arg1, arg2, arg3, arg4, arg5);
}

// https://decomp.me/scratch/JkiWe
#if !defined(NONMATCHING) || defined(NMOFF_playSoundAtPosition)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6710/playSoundAtPosition.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
s16 playSoundAtPosition(f32 x, f32 y, f32 z, s16 arg3, u8 arg4, s16 arg5, u8 arg6, u8 arg7, f32 arg8, u8 arg9) {
    s32 sp78;
    f32 sp74;
    s16 sp62;
    s16 sp60;
    s16 sp5E;
    s16 sp5C;
    s32 sp48;
    f64 sp30;
    CharacterChange *temp_v0_117;
    CharacterChange *temp_v0_200;
    f32 temp_f0_383;
    f32 temp_f12_387;
    f32 temp_f12_486;
    f32 temp_f16_350;
    f32 temp_f16_376;
    f32 temp_f20_369;
    f32 temp_f2_266;
    f32 temp_f2_349;
    f32 temp_f2_372;
    f32 var_f2_391;
    f64 temp_f18_326;
    f64 var_f10_302;
    s16 var_v0_517;
    s32 temp_f4_133;
    s32 temp_f6_127;
    s32 temp_f8_126;
    s32 temp_t6_175;
    s32 var_a1_317;
    s32 var_a1_496;
    s32 var_a2_110;
    s32 var_t3_108;

    D_global_asm_80770DE4 = -1.0f;
    var_t3_108 = 0;
    var_a2_110 = 0;
    if ((s32) cc_number_of_players > 0) {
        do {
            temp_v0_117 = &character_change_array[var_a2_110];
            if ((temp_v0_117->does_player_exist != 0) && ((temp_f8_126 = (s32) (temp_v0_117->look_at_eye[0] - x), temp_f6_127 = (s32) (temp_v0_117->look_at_eye[1] - y), temp_f4_133 = (s32) (temp_v0_117->look_at_eye[2] - z), (D_global_asm_80770DE4 == -1.0f)) || ((f32) ((temp_f8_126 * temp_f8_126) + (temp_f6_127 * temp_f6_127) + (temp_f4_133 * temp_f4_133)) < D_global_asm_80770DE4))) {
                var_t3_108 = var_a2_110 & 0xFF;
                D_global_asm_80770DE4 = (f32) ((temp_f8_126 * temp_f8_126) + (temp_f6_127 * temp_f6_127) + (temp_f4_133 * temp_f4_133));
            }
            temp_t6_175 = (var_a2_110 + 1) & 0xFF;
            var_a2_110 = temp_t6_175;
        } while (temp_t6_175 < (s32) cc_number_of_players);
    }
    if (D_global_asm_80770DE4 == -1.0f) {
        return -1;
    }
    temp_v0_200 = &character_change_array[var_t3_108];
    sp5C = (s16) (s32) temp_v0_200->look_at_eye[0];
    sp5E = (s16) (s32) temp_v0_200->look_at_eye[1];
    sp60 = (s16) (s32) temp_v0_200->look_at_eye[2];
    sp62 = (s16) (s32) (((f64) temp_v0_200->unk2C4 * 4096.0) / 6.2831854820251465);
    func_global_asm_8061CF24(&sp5C, &sp5E, &sp60, &sp62);
    if (D_global_asm_80770DE4 < 500.0f) {
        sp74 = 0.0f;
    } else {
        temp_f2_266 = (f32) ((f64) func_global_asm_80665E48((f32) sp5C, (f32) sp60, x, z) - ((f64) ((f32) sp62 * 6.2831855f) * 0.000244140625));
        sp74 = temp_f2_266;
        if (sp74 < 0.0f) {
            sp74 = temp_f2_266 + 6.2831855f;
        }
        if ((sp74 > 1.5707964f) && ((f64) sp74 < 4.71238911151886)) {
            arg9 |= 0x80;
        }
    }
    sp48 = (s32) arg7;
    if (arg7 == 0) {
        var_f10_302 = (f64) arg4;
        if ((s32) arg4 < 0) {
            var_f10_302 += 4294967296.0;
        }
        var_a1_317 = (s32) ((var_f10_302 * 32767.0) / 255.0);
    } else {
        temp_f18_326 = (f64) sp74;
        D_global_asm_80770DE4 = sqrtf(D_global_asm_80770DE4);
        if ((cc_number_of_players == 1) && ((f64) arg8 >= 0.8)) {
            sp30 = temp_f18_326;
            temp_f2_349 = z - (f32) sp60;
            temp_f16_350 = x - (f32) sp5C;
            temp_f20_369 = func_global_asm_80665E48((f32) sp5E, 0.0f, y, sqrtf((temp_f2_349 * temp_f2_349) + (temp_f16_350 * temp_f16_350)));
            temp_f2_372 = character_change_array->look_at_at_z - (f32) sp60;
            temp_f16_376 = character_change_array->look_at_at_x - (f32) sp5C;
            temp_f0_383 = func_global_asm_80665E48((f32) sp5E, 0.0f, character_change_array->look_at_at_y, sqrtf((temp_f2_372 * temp_f2_372) + (temp_f16_376 * temp_f16_376)));
            temp_f12_387 = temp_f20_369 - temp_f0_383;
            var_f2_391 = temp_f12_387;
            if (temp_f20_369 < temp_f0_383) {
                var_f2_391 = temp_f12_387 + 6.2831855f;
            }
            if (var_f2_391 > 3.1415927f) {
                var_f2_391 = 6.2831855f - var_f2_391;
            }
            if ((f64) var_f2_391 > 0.39269909262657166) {
                D_global_asm_80770DE4 = (f32) ((f64) D_global_asm_80770DE4 * (1.0 + ((f64) (var_f2_391 - 0.3926991f) * 20.0)));
            }
        }
        if ((temp_f18_326 > 0.7853981852531433) && (temp_f18_326 < 5.497787296772003)) {
            D_global_asm_80770DE4 *= 1.0f - (func_global_asm_80612D1C((f32) (((2.0 * temp_f18_326) / 3.0) + 2.617993950843811)) * arg8);
        }
        if (D_global_asm_80770DE4 < 1.0f) {
            D_global_asm_80770DE4 = 1.0f;
        }
        temp_f12_486 = (f32) (sp48 * 0xFA0);
        var_a1_496 = (s32) ((f64) (temp_f12_486 / sqrtf(D_global_asm_80770DE4)) - (((f64) temp_f12_486 / 7.745966) - 32767.0));
        if (var_a1_496 >= 0x8000) {
            var_a1_496 = 0x7FFF;
        }
        var_a1_317 = (s32) ((f64) (arg4 * var_a1_496) / 255.0);
    }
    var_v0_517 = -1;
    if (var_a1_317 >= 0x3E9) {
        sp78 = var_a1_317;
        var_v0_517 = playSound(arg3, var_a1_317, (f32) ((f64) (1.0f - func_global_asm_80612D1C(sp74)) * 63.5), (f32) ((f64) arg5 / 127.0), (u8) (s32) arg6, (u8) (s32) arg9);
    }
    return var_v0_517;
}
#endif

void func_global_asm_807375E0(N_ALVoice *, u8);
extern N_ALVoice *D_global_asm_807457D0[];
extern u8 D_global_asm_807457D8;
extern void *D_global_asm_8076D1F8;
extern u8 D_global_asm_8077058E;

void func_global_asm_80608DA8(s16 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    s32 temp_f16;
    f32 sp40;
    f32 temp_f0;
    u8 var_t0; // 3b

    temp_f16 = (arg1 * 0x7FFF) / 255.0;
    var_t0 = 0;
    if (temp_f16 < 0x3E9) {
        return;
    }
    temp_f0 = arg2 / 127.0;
    sp40 = (((func_global_asm_806119A0() / (f64)0xFFFFFFFF) * (2.0 * arg3)) + (63.5 - arg3));
    if (arg3 != 0) {
        temp_f16 = ((1.0 - ((func_global_asm_806119A0() / (f64)0xFFFFFFFF) * (arg3 / 155.0))) * (f64) temp_f16);
        var_t0 = 0;
        temp_f0 = (((func_global_asm_806119A0() / (f64)0xFFFFFFFF) * (arg3 / 100.0)) + ((f64) temp_f0 - (arg3 / 255.0)));
    }
    if (D_global_asm_8077058E >= 0x15) {
        var_t0 = (D_global_asm_8077058E * 100) / 255;
    }
    if (arg4 != 0) {
        var_t0 |= 0x80;
    }
    if (D_global_asm_807457D0[D_global_asm_807457D8]) {
        func_global_asm_80737924(D_global_asm_807457D0[D_global_asm_807457D8]);
    }
    func_global_asm_80737638(D_global_asm_8076D1F8, arg0, temp_f16, sp40, temp_f0, var_t0, &D_global_asm_807457D0[D_global_asm_807457D8]);
    func_global_asm_807375E0(D_global_asm_807457D0[D_global_asm_807457D8], 0);
    D_global_asm_807457D8 ^= 1;
}

extern SoundState *D_global_asm_807457E4[];
extern u8 D_global_asm_80745834;
extern void *D_global_asm_8076D1F8;
extern void *D_global_asm_8076D1FC;
extern u8 D_global_asm_8077058E;

s16 playSound(s16 arg0, s32 arg1, f32 arg2, f32 arg3, u8 arg4, u8 arg5) {
    s16 var_v1;

    if (arg4) {
        arg1 = (1.0 - ((f64)func_global_asm_806119A0() / 0xFFFFFFFF) * (arg4 / 155.0)) * arg1; // Is 155.0 a typo?
        arg3 = ((((f64)func_global_asm_806119A0() / 0xFFFFFFFF) * (arg4 / 100.0)) + (arg3 - (arg4 / 255.0)));
    }
    for (var_v1 = 0x14; var_v1 > 0; var_v1--) {
        if (!D_global_asm_807457E4[D_global_asm_80745834]) {
            break;
        }
        D_global_asm_80745834++;
        if (D_global_asm_80745834 == 0x14) {
            D_global_asm_80745834 = 0;
        }

    }
    if (var_v1 > 0) {
        osSetThreadPri(NULL, 0x1A);
        if (D_global_asm_8077058E >= 0x15) {
            arg5 = ((((D_global_asm_8077058E * 100) / 255) < (arg5 & 0x7F)) ? (arg5 & 0x7F) : ((D_global_asm_8077058E * 100) / 255)) | (arg5 & 0x80);
        }
        if (arg0 < 0x800) {
            func_global_asm_80737638(D_global_asm_8076D1F8, arg0, arg1, arg2, arg3, arg5, &D_global_asm_807457E4[D_global_asm_80745834]);
        } else {
            func_global_asm_80737638(D_global_asm_8076D1FC, arg0 - 0x7FF, arg1, arg2, arg3, arg5, &D_global_asm_807457E4[D_global_asm_80745834]);
        }
        if (arg0 == 0x137) {
            func_global_asm_807375E0(D_global_asm_807457E4[D_global_asm_80745834], 0x64);
        }
        var_v1 = D_global_asm_807457E4[D_global_asm_80745834] ? D_global_asm_80745834 : -1;
        osSetThreadPri(NULL, 0xA);
        return var_v1;
    }
    return -1;
}

extern s32 D_global_asm_807457C8;
extern u8 D_global_asm_80745838;
extern void *D_global_asm_8076D1F8;
extern void *D_global_asm_8076D1FC;
extern u8 D_global_asm_8077058E;
extern f32 D_global_asm_80770DE4;

void func_global_asm_8060956C(f32 arg0, f32 arg1, f32 arg2, s16 arg3, u8 arg4, f32 arg5, u8 arg6, u8 arg7) {
    f32 temp_f2;
    f32 var_f14;
    SoundState *temp;
    s32 var_v1; // 48
    f32 temp_f14; // 44
    u8 sp43;
    f64 var_f6;

    sp43 = 0;
    D_global_asm_80770DE4 = sqrtf(
        SQ((s32)(character_change_array->look_at_eye_x - arg0)) +
        SQ((s32)(character_change_array->look_at_eye_y - arg1)) +
        SQ((s32)(character_change_array->look_at_eye_z - arg2)));
    if (D_global_asm_80770DE4 < 1.0f) {
        D_global_asm_80770DE4 = 1.0f;
    }
    temp_f2 = arg7 * 4000;
    var_v1 = ((temp_f2 / sqrtf(D_global_asm_80770DE4)) - ((temp_f2 / 7.745966) - 32767.0));
    if (var_v1 >= 0x8000) {
        var_v1 = 0x7FFF;
    }
    var_v1 = (arg4 * var_v1) / 255.0;
    if (var_v1 >= 0x8000) {
        var_v1 = 0x7FFF;
    }
    if (var_v1 >= 0x3E9) {
        var_v1 = (arg4 * var_v1) / 255.0;
        if (arg6 != 0) {
            var_f6 = func_global_asm_806119A0() / (f64)0xFFFFFFFF;
            var_f6 *= (arg6 / 155.0); // Is 155.0 a typo?
            var_v1 = (1.0 - var_f6) * var_v1;
            arg5 = ((func_global_asm_806119A0() / (f64)0xFFFFFFFF) * (arg6 / 100.0)) + (arg5 - (arg6 / 255.0));
        }
        temp_f14 = func_global_asm_80665E48(character_change_array->look_at_eye_x, character_change_array->look_at_eye_z, arg0, arg2) - character_change_array->unk2C4;
        if (temp_f14 < 0.0f) {
            temp_f14 += MATH_2PI_F;
        }
        if ((0.25f * MATH_PI_F) < temp_f14) {
            if (temp_f14 < (1.75 * MATH_PI_F)) {
                var_v1 = ((func_global_asm_80612D1C(((2.0 * temp_f14) / 3.0) + 2.617993950843811) * 0.3) + 1.0) * var_v1;
            }
        }
        temp_f14 = (1.0f - func_global_asm_80612D1C(temp_f14)) * 63.5;
        if (D_global_asm_80745838) {
            sp43 = 0x1E;
        } else if (D_global_asm_8077058E >= 0x15) {
            sp43 = (D_global_asm_8077058E * 100) / 255;
        }
        temp = D_global_asm_807457C8;
        if (temp) {
            func_global_asm_80737924(temp);
        }
        osSetThreadPri(NULL, 0x1A);
        if (arg3 < 0x800) {
            func_global_asm_80737638(D_global_asm_8076D1F8, arg3, var_v1, temp_f14, arg5, sp43, &D_global_asm_807457C8);
        } else {
            func_global_asm_80737638(D_global_asm_8076D1FC, arg3 - 0x7FF, var_v1, temp_f14, arg5, sp43, &D_global_asm_807457C8);
        }
        osSetThreadPri(NULL, 0xA);
    }
}

#if !defined(NONMATCHING) || defined(NMOFF_func_global_asm_80609B80)
#pragma GLOBAL_ASM("asm/nonmatchings/global_asm/code_6710/func_global_asm_80609B80.s")
#else
// m2c draft, not yet verified
#include "m2c_macros.h"
void func_global_asm_80609B80(f32 arg0, f32 arg1, f32 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, f32 arg8) {
    s32 sp50;
    f32 sp4C;
    f32 sp48;
    u8 sp47;
    u8 sp46;
    f64 sp30;
    s32 sp2C;
    CharacterChange *temp_a1_101;
    CharacterChange *temp_a1_116;
    f32 temp_f14_441;
    f32 temp_f2_282;
    f32 temp_f2_415;
    f32 var_f12_211;
    f32 var_f14_120;
    f32 var_f2_386;
    f32 var_f4_396;
    f64 temp_f0_226;
    f64 var_f0_324;
    f64 var_f10_331;
    f64 var_f4_153;
    f64 var_f4_362;
    s32 temp_a0_86;
    s32 temp_f10_353;
    s32 temp_f16_187;
    s32 temp_f6_185;
    s32 temp_f8_195;
    s32 temp_v0_355;
    s32 var_v1_171;
    s32 var_v1_290;
    u32 temp_f8_319;
    u32 temp_v0_316;

    sp47 = 0;
    sp46 = 0;
    temp_a0_86 = extra_player_info_pointer->unkC4;
    if (temp_a0_86 != 0) {
        func_global_asm_80737924((SoundState *) temp_a0_86);
    }
    temp_a1_101 = &character_change_array[cc_player_index];
    temp_a1_116 = &character_change_array[cc_player_index];
    var_f14_120 = func_global_asm_80665E48(temp_a1_101->look_at_eye[0], temp_a1_101->look_at_eye[2], arg0, arg2) - temp_a1_116->unk2C4;
    if (var_f14_120 < 0.0f) {
        var_f14_120 += 6.2831855f;
    }
    if ((var_f14_120 > 1.5707964f) && ((f64) var_f14_120 < 4.71238911151886)) {
        sp47 = 1;
    }
    if (arg7 == 0) {
        var_f4_153 = (f64) arg4;
        if ((s32) arg4 < 0) {
            var_f4_153 += 4294967296.0;
        }
        var_v1_171 = (s32) ((var_f4_153 * 32767.0) / 255.0);
        if (D_global_asm_80770DE4 < 23.0f) {
            var_f14_120 = 0.0f;
        }
    } else {
        temp_f6_185 = (s32) (temp_a1_116->look_at_eye[0] - arg0);
        temp_f16_187 = (s32) (temp_a1_116->look_at_eye[1] - arg1);
        temp_f8_195 = (s32) (temp_a1_116->look_at_eye[2] - arg2);
        D_global_asm_80770DE4 = sqrtf((f32) ((temp_f6_185 * temp_f6_185) + (temp_f16_187 * temp_f16_187) + (temp_f8_195 * temp_f8_195)));
        var_f12_211 = D_global_asm_80770DE4;
        if (var_f12_211 < 23.0f) {
            var_f14_120 = 0.0f;
            sp47 = 0;
        }
        if (var_f14_120 > 0.7853982f) {
            temp_f0_226 = (f64) var_f14_120;
            if (temp_f0_226 < 5.497787296772003) {
                sp2C = (s32) arg7;
                sp4C = var_f14_120;
                D_global_asm_80770DE4 *= 1.0f - (func_global_asm_80612D1C((f32) (((2.0 * temp_f0_226) / 3.0) + 2.617993950843811)) * arg8);
                var_f12_211 = D_global_asm_80770DE4;
            }
        }
        if (var_f12_211 < 1.0f) {
            D_global_asm_80770DE4 = 1.0f;
            var_f12_211 = D_global_asm_80770DE4;
        }
        temp_f2_282 = (f32) (arg7 * 0xFA0);
        var_v1_290 = (s32) ((f64) (temp_f2_282 / sqrtf(var_f12_211)) - (((f64) temp_f2_282 / 7.745966) - 32767.0));
        if (var_v1_290 >= 0x8000) {
            var_v1_290 = 0x7FFF;
        }
        var_v1_171 = (s32) ((f64) (arg4 * var_v1_290) / 255.0);
    }
    if (var_v1_171 >= 0x3E9) {
        if (arg6 != 0) {
            sp50 = var_v1_171;
            sp4C = var_f14_120;
            temp_v0_316 = func_global_asm_806119A0();
            temp_f8_319 = temp_v0_316;
            var_f0_324 = (f64) arg6;
            if ((s32) arg6 < 0) {
                var_f0_324 += 4294967296.0;
            }
            var_f10_331 = (f64) temp_f8_319;
            if ((s32) temp_v0_316 < 0) {
                var_f10_331 += 4294967296.0;
            }
            sp30 = var_f0_324;
            temp_f10_353 = (s32) ((1.0 - ((var_f10_331 / 4294967295.0) * (var_f0_324 / 155.0))) * (f64) var_v1_171);
            sp50 = temp_f10_353;
            temp_v0_355 = func_global_asm_806119A0();
            var_v1_171 = temp_f10_353;
            var_f14_120 = sp4C;
            var_f4_362 = (f64) temp_v0_355;
            if (temp_v0_355 < 0) {
                var_f4_362 += 4294967296.0;
            }
            var_f2_386 = (f32) (((var_f4_362 / 4294967295.0) * (var_f0_324 / 100.0)) + (1.0 - (var_f0_324 / 255.0)));
        } else {
            var_f2_386 = 1.0f;
        }
        var_f4_396 = (f32) arg5;
        if ((s32) arg5 < 0) {
            var_f4_396 += 4294967296.0f;
        }
        temp_f2_415 = (f32) ((f64) (var_f4_396 * var_f2_386) / 127.0);
        if ((s32) D_global_asm_8077058E >= 0x15) {
            sp46 = (u8) ((s32) (D_global_asm_8077058E * 0x64) / 255);
        }
        sp50 = var_v1_171;
        sp48 = temp_f2_415;
        temp_f14_441 = (f32) ((f64) (1.0f - func_global_asm_80612D1C(var_f14_120)) * 63.5);
        if (sp47 != 0) {
            sp46 |= 0x80;
        }
        func_global_asm_80737638((ALBank *) D_global_asm_8076D1F8, arg3, var_v1_171 & 0xFFFF, (u32) temp_f14_441 & 0xFF, temp_f2_415, (u8) (s32) sp46, (struct sndstate **) &extra_player_info_pointer->unkC4);
    }
}
/* Warning: struct N_PVoice_s is not defined (only forward-declared) */
#endif

void func_global_asm_80737F40(ALSeqPlayer*);
void func_global_asm_8060A398(s32 arg0);
extern void *D_global_asm_8076BF38[];
extern s32 D_global_asm_8076D200[];
extern u8 D_global_asm_80770560[];
extern f32 D_global_asm_80770568[];
extern u8 D_global_asm_80770598[];
extern ALCSeq D_global_asm_8076BF48[];

void func_global_asm_8060A1B0(s32 arg0, u8 arg1, f32 arg2) {
    u32 i;
    u8* temp_s0;
    s32 temp_a0;
    s32 temp_a1;
    
    i = 0;
    alSeqpStop(D_global_asm_8076BF20[arg0]);
    while (func_global_asm_80737E30(D_global_asm_8076BF20[arg0]) && i < 2000000) i++;
    if (i >= 2000000) {
        alSeqpStop(D_global_asm_8076BF20[arg0]);
        while (func_global_asm_80737E30(D_global_asm_8076BF20[arg0]) && i < 4000000) i++;
    }
    D_global_asm_80770598[arg0] = 0;
    D_global_asm_80770568[arg0] = arg2;
    D_global_asm_80770560[arg0] = arg1;
    temp_s0 = malloc(0x8000);
    temp_a0 = gOverlayTable[11].rom_code_start + D_global_asm_8076D200[arg1];
    temp_a1 = D_global_asm_8076D200[arg1 + 1] - D_global_asm_8076D200[arg1];
    if (temp_a1 & 1) {
        temp_a1++;
    }
    func_global_asm_8060B140(
        temp_a0,
        D_global_asm_8076BF38[arg0], &temp_a1, 0x80U, 0U, 1U, temp_s0);
    free(temp_s0);
    n_alCSeqNew(&D_global_asm_8076BF48[arg0], D_global_asm_8076BF38[arg0]);
    alSeqpSetSeq(D_global_asm_8076BF20[arg0], &D_global_asm_8076BF48[arg0]);
    func_global_asm_80737F40(D_global_asm_8076BF20[arg0]);
    func_global_asm_8060A398(arg0);
    func_global_asm_80737E50((ALCSPlayer* ) D_global_asm_8076BF20[arg0]);
}

extern s16 D_global_asm_807454F0[];
extern s8 D_global_asm_8074583C;
extern s8 D_global_asm_80745840;

void func_global_asm_8060A398(s32 arg0) {
    u8 *new_var;
    f32 var_f0;
    u8 temp_v1;

    new_var = &D_global_asm_80770560[arg0];
    var_f0 = (f32) D_global_asm_80745840;
    switch (D_global_asm_80745658[D_global_asm_80770560[arg0]] & 0xC00) {
        case 0x400:
            var_f0 = (f32) D_global_asm_8074583C;
            break;

        case 0x800:
            if (!(D_global_asm_8074583C < var_f0)) {
                var_f0 = (f32) D_global_asm_8074583C;
            }
            break;
    }

    alSepqSetVol(D_global_asm_8076BF20[arg0], (s16) ((s32) (((((f64) ((((f32) D_global_asm_807454F0[*new_var]) * D_global_asm_80770568[arg0]) * D_global_asm_807457B8[arg0])) * (((f64) var_f0) / 40.0)) * 25000.0) / 32767.0)));
}

void func_global_asm_8060A4D0(s32 arg0, f32 arg1) {
    D_global_asm_807457B8[arg0] = arg1;
    func_global_asm_8060A398(arg0);
}

void func_global_asm_8060A500(void) {
    f32 var_f12;
    f64 temp_f20;
    f64 temp_f22;
    s8 i;

    temp_f22 = 0.05;
    temp_f20 = 0.075;
    for (i = 0; i < 4; i++) {
        if (D_global_asm_80770598[i] != 0) {
            D_global_asm_80770568[i] += (D_global_asm_80770578[i] - D_global_asm_80770568[i]) * temp_f20;
            var_f12 = ABS(D_global_asm_80770578[i] - D_global_asm_80770568[i]);
            if (var_f12 < temp_f22) {
                D_global_asm_80770568[i] = D_global_asm_80770578[i];
                D_global_asm_80770598[i] = 0;
            }
            func_global_asm_8060A398(i);
        }
    }
}

void func_global_asm_8060A60C(s32 arg0, f32 arg1) {
    D_global_asm_80770578[arg0] = arg1;
    D_global_asm_80770598[arg0] = 1;
}

void func_global_asm_8060A634(s32 arg0, f32 arg1) {
    D_global_asm_80770578[arg0] = arg1;
    D_global_asm_80770568[arg0] = arg1;
    func_global_asm_8060A398(arg0);
}

extern f32 D_global_asm_80770588; // TODO: f32?

void func_global_asm_8060A1B0(s32, u8, f32);

void func_global_asm_8060A670(s32 arg0, u8 arg1) {
    func_global_asm_8060A1B0(arg0, arg1, D_global_asm_80770588);
}

void func_global_asm_8060A6A0(s32 arg0, u8 arg1, f32 arg2) {
    f32 temp;
    f32 temp2;

    func_global_asm_8060A1B0(arg0, arg1, arg2);
    temp = (D_global_asm_8077058E * 0.3) / 255.0;
    temp2 = ((D_global_asm_8077058E * 0.35) / 255.0) + 1.0f;
    if (arg0) {
        if (D_global_asm_80745658[D_global_asm_80770560[arg0]] & 1) {
            func_global_asm_807381D8(D_global_asm_8076BF20[arg0], temp, temp2);
        } else {
            func_global_asm_807381D8(D_global_asm_8076BF20[arg0], 0.0f, 1.0f);
        }
    }
    func_global_asm_806049CC(arg0);
}
