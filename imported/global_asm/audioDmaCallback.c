// audioDmaCallback: C from the decomp_dk64 repo (its src/global/6710_audio_thread.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_audioDmaCallback
#include "sched.h"
#include "common.h"
#include "actor.h"
#include "audio_config.h"
#include "proto/global/137120_al_heap.h"
#include "proto/global/13980_scheduler.h"
#include "proto/global/13D170_n_cseq.h"
#include "proto/global/13E0E0_al_link.h"
#include "proto/global/13E160_n_synthesizer.h"
#include "proto/global/6710_audio_thread.h"
#include "proto/global/7130_sfx.h"

typedef struct AudioDmaNode {
    struct AudioDmaNode *next;
    struct AudioDmaNode *prev;
    u32 startAddr;
    u32 lastFrame;
    void *ptr;
} AudioDmaNode;


typedef struct AudioTask {
    void *sampleBuffer;
    s16 sampleCount;
    s16 pad6;
    struct AudioTask *next;
    s32 state;
    u32 flags;
    void *framebuffer;
    OSTask task;
    void *client;
    OSMesgQueue *msgQ;
    OSMesg msg;
    u32 pad64;
    s16 msgBuf;
    s16 pad6A;
    void *self;
} AudioTask;


typedef struct AudioContext {
    void *cmdBuffers[2];
    AudioTask *tasks[3];
} AudioContext;


// Effect parameter tables for the two aux buses (AudioInitArgs.params).
typedef struct AudioSynthesizerConfig {
    s32 fxParams[2][0x10C / 4];
} AudioSynthesizerConfig;


// n_audio globals passed to n_alInit/n_alClose. n_alInit also points n_syn at this block, and
// n_audio's synthesizer outgrows libaudio's ALGlobals, hence the tail.
typedef struct AudioAlState {
    ALGlobals globals;
    u8 synthState[0x2760 - sizeof(ALGlobals)];
} AudioAlState;


typedef struct AudioDmaContext {
    u8 initialized;
    u8 pad1[3];
    AudioDmaNode *firstUsed;
    AudioDmaNode *firstFree;
} AudioDmaContext;


extern s32 sAudioFreq;
extern u32 D_global_asm_807452C0;
extern u32 D_global_asm_807452C4;
extern s32 sAudioCmdBufferIndex;
extern s8 sAudioThreadStarted;
extern AudioSynthesizerConfig sAudioSynthConfig;
extern SchedClient sAudioSchedClient;
extern AudioContext sAudioMgr;
extern OSThread sAudioThread;
extern OSMesgQueue sAudioFrameMsgQ;
extern OSMesg sAudioFrameMsgBuf[8];
extern OSMesgQueue sAudioTaskDoneMsgQ;
extern OSMesg sAudioTaskDoneMsgBuf[8];
extern AudioAlState sAudioAlGlobals;
extern AudioDmaNode sAudioDmaBuffers[40];
extern AudioDmaContext D_global_asm_80770188;
extern s32 sAudioMinFrameSize;
extern s32 D_80770198;
extern s32 sAudioMaxFrameSize;
extern s32 sAudioMaxCmdCount;
extern AudioAlState *sAudioAlGlobalsPtr;
extern OSIoMesg D_global_asm_807701A8[32];
extern OSMesgQueue D_global_asm_807704A8;
extern OSMesg sAudioDmaMsgBuf[32];
extern u8 D_80770540[0x18];
#include "common.h"
#include "actor.h"

enum AudioThreadMsg {
    AUDIO_MSG_FRAME = 5,
    AUDIO_MSG_QUIT = 10
};
void audioThreadInit(AudioInitArgs *initArgs, s32 threadPriority, AudioTaskConfig *taskConfig);
void audioThreadStart(void);
void audioThreadStop(s32 unused);


extern SchedStruct D_global_asm_80767A40;
void audioThreadMain(void *arg);


extern u64 gAudioUcodeText[];

extern u64 gAudioUcodeData[];
s32 audioBuildTask(AudioTask *task, AudioTask *prevTask);
void audioCheckAiLength(AudioTask *unused);



s32 audioDmaCallback(u32 addr, s32 len, void *state) {
    void *dmaBuf;
    s32 pad[3];
    AudioDmaNode *node;
    AudioDmaNode *last;
    s32 delta;
    s32 end;

    last = NULL;
    node = D_global_asm_80770188.firstUsed;
    while (node != NULL) {
        end = node->startAddr + 0x800;
        if (addr < node->startAddr) {
            break;
        }
        if ((s32)addr + len <= end) {
            node->lastFrame = D_global_asm_807452C0;
            dmaBuf = (u8 *)node->ptr + (addr - node->startAddr);
            return osVirtualToPhysical(dmaBuf);
        }
        last = node;
        node = node->next;
    }

    node = D_global_asm_80770188.firstFree;
    if (node == NULL) {
        return osVirtualToPhysical(D_global_asm_80770188.firstUsed);
    }

    D_global_asm_80770188.firstFree = node->next;
    alUnlink((ALLink *)node);
    if (last != NULL) {
        alLink((ALLink *)node, (ALLink *)last);
    } else if (D_global_asm_80770188.firstUsed != NULL) {
        last = D_global_asm_80770188.firstUsed;
        D_global_asm_80770188.firstUsed = node;
        node->next = last;
        node->prev = NULL;
        last->prev = node;
    } else {
        D_global_asm_80770188.firstUsed = node;
        node->next = NULL;
        node->prev = NULL;
    }

    delta = addr & 1;
    addr -= delta;
    node->startAddr = addr;
    node->lastFrame = D_global_asm_807452C0;
    dmaBuf = node->ptr;
    osPiStartDma(&D_global_asm_807701A8[D_global_asm_807452C4++], OS_MESG_PRI_HIGH, OS_READ, addr, dmaBuf, 0x800, &D_global_asm_807704A8);
    return osVirtualToPhysical(dmaBuf) + delta;
}
void *audioDmaNew(AudioDmaContext **outContext);
void audioDmaFrameUpdate(void);

#endif
