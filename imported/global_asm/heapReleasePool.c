// heapReleasePool: C from the decomp_dk64 repo (its src/global/15050_heap.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_heapReleasePool
#include "common.h"
#include "segment.h"
#include "heap.h"
#include "proto/global/136820_fault.h"
#include "proto/global/15050_heap.h"
#include "proto/global/61AA0_render_caches.h"
#include "proto/global/FE40_asset_dma.h"
extern s32 D_global_asm_80746A30;
extern s32 D_global_asm_80746A34;

extern u8 sHeapFlags;

extern HeapPool D_global_asm_807F0988[];

extern s32 D_global_asm_807F0A28;

extern u16 D_global_asm_807F0A30[];

extern u16 D_global_asm_807F0A40[];

extern s32 D_global_asm_807F0A50;

extern DeferredFree gHeapDeferredFrees[];

extern s32 gHeapDeferredFreeCount;

extern s32 gHeapDeferredFreeDelay;

extern u8 *gHeapGuardBlock;

extern s32 gHeapSurvivorCount;

extern u8 **gHeapSurvivorList[];



extern u8 gHiResScale;

extern s32 D_global_asm_80744470[];

extern s32 D_80744474;

extern u16 *gGfxDepthBuffer;

extern s32 gHeapPool16Index;

extern s32 gHeapPool32Index;

extern s32 gHeapPool48Index;

extern s32 gHeapPool4KIndex;

extern s32 gHeapUnused5A60;
void loadOverlay(u8 keepSurvivors, u8 overlayId, s32 bufferSize);
void heapSortSurvivors(void);
void heapMoveWords(u32 src, u32 dst, u32 size);
void heapRebaseHandles(u32 oldBase, u32 newBase, u32 size);
s32 heapInitGeneralPool(s32 *owner, u8 *start, s32 size);
s32 heapInitBlockPool(s32 *owner, u8 *start, u32 size, u16 blockSize);
void heapSortPools(void);


s32 heapReleasePool(s32 idx) {
    HeapBlock *blk;
    HeapBlock *tail;
    u8 *start;
    s32 ok;
    u16 bs;
    s32 tailEnd;
    s32 poolEnd;

    ok = 1;
    start = D_global_asm_807F0988[idx].start;
    if (idx != 0) {
        if (D_global_asm_807F0A28 >= 2) {
            bs = D_global_asm_807F0988[idx].blockSize;
            if (bs != 0) {
                tail = D_global_asm_807F0988[idx].freeList;
                blk = tail->next;
                while (blk != NULL) {
                    tail = blk;
                    if (blk->prev != blk->physPrev) {
                        ok = 0;
                        break;
                    }
                    blk = tail->next;
                }
                tailEnd = bs + (s32)tail + 0x20;
                if (tailEnd == (s32)start) {} // FAKE: second use keeps the tailEnd sum a coloured candidate in a0; the start use ties start with the bs conversion so start keeps a3 and bs t0
                poolEnd = (s32)start + D_global_asm_807F0988[idx].size;
                if (tailEnd != poolEnd) {
                    ok = 0;
                }
            } else {
                ok = 0;
            }
            if (ok != 0 && start == (u8 *)D_global_asm_807F0988[idx].freeList) {
                D_global_asm_807F0A28--;
                if (bs != 0) {
                    D_global_asm_807F0A50--;
                }
                *D_global_asm_807F0988[D_global_asm_807F0A28].owner = *D_global_asm_807F0988[idx].owner;
                D_global_asm_807F0988[idx].owner = D_global_asm_807F0988[D_global_asm_807F0A28].owner;
                D_global_asm_807F0988[idx].start = D_global_asm_807F0988[D_global_asm_807F0A28].start;
                D_global_asm_807F0988[idx].freeList = D_global_asm_807F0988[D_global_asm_807F0A28].freeList;
                D_global_asm_807F0988[idx].size = D_global_asm_807F0988[D_global_asm_807F0A28].size;
                D_global_asm_807F0988[idx].blockSize = D_global_asm_807F0988[D_global_asm_807F0A28].blockSize;
                heapSortPools();
            } else {
                return idx;
            }
        }
    }
    return 0;
}
void *malloc(u32 size);
u8 heapGetFlags(void);
void heapClearReclaimFlag(void);
s32 heapReclaimMatrixCache(void);
s32 heapFreeBytes(void);
void *heapAllocFromPool(s32 pool, s32 size);
HeapBlock *heapBestFitAlloc(s32 pool, u32 size);
void free(void *ptr);
void heapFreeDeferred(void *ptr);
void heapQueueDeferredFree(void *ptr);
void heapFreeToPool(HeapBlock *block);
void heapCoalesce(HeapBlock *block);
void heapUnlockBlock(u8 *ptr);
void heapLockBlock(u8 *ptr);
void heapRegisterSurvivor(u8 **handle);
void heapUnregisterSurvivor(u8 **handle);
s32 heapBlockSize(void *ptr);
void heapClearBlock(void *ptr);
void heapFillBlock(s32 *ptr, s32 val);
void heapTickDeferredFreesHook(s32 notExpected, s32 addrBias);
void heapTickDeferredFrees(void);
void heapCodeEnd(void);

#endif
