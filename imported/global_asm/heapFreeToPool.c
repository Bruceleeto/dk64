// heapFreeToPool: C from the decomp_dk64 repo (its src/global/15050_heap.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_heapFreeToPool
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
s32 heapReleasePool(s32 idx);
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



void heapFreeToPool(HeapBlock *block) {
    s32 i;
    s32 off;
    HeapPool *pool;
    HeapBlock *cur;

#ifdef TARGET_PC
    {
        void portNatForget(void *p); // linux/gfx/gfx_native.c: a loaded file's converted lists go with it
        portNatForget(block + 1);
    }
    {
        void portGfxFreed(void *p, s32 size); // dreamcast/dl.c: textures drawn from the block leave video memory
        portGfxFreed(block + 1, block->size);
    }
#endif

    for (i = 0; i < D_global_asm_807F0A28; i++) {
        off = (s32)block - (s32)D_global_asm_807F0988[i].start;
        if (off >= 0 && (u32)off < (u32)D_global_asm_807F0988[i].size) {
            break;
        }
    }
    pool = &D_global_asm_807F0988[i];
    cur = pool->freeList;
    if (cur != NULL) {
        while (cur->next != NULL && cur->next < block) {
            cur = cur->next;
        }
    }
    if (cur != NULL && cur < block) {
        block->prev = cur;
        block->next = cur->next;
        cur->next = block;
        if (block->next != NULL) {
            block->next->prev = block;
        }
    } else {
        block->prev = NULL;
        block->next = cur;
        if (cur != NULL) {
            cur->prev = block;
        }
        pool->freeList = block;
        if (block->next != NULL) {
            block->next->prev = block;
        }
    }
    if (pool->blockSize == 0) {
        heapCoalesce(block->next);
        heapCoalesce(block);
    }
}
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
