/* Converted display lists (gfx_native.h): which model files the game has loaded, their blocks of the pack,
 * and the list a G_DL lands on. Shared by the Linux and Dreamcast builds. */
#include "gfx_native.h"
#include "profile.h"
#include <stdio.h>

#ifndef PC_NAT_PATH
#define PC_NAT_PATH "build/models.bin"
#endif
#ifndef PC_TEX_PATH
#define PC_TEX_PATH "build/textures.bin"
#endif

#ifdef DREAMCAST
int gGfxNative = 1; /* the point of it: no list decoding or TMEM loads where a converted list exists */
#else
int gGfxNative; /* --native, --native-check */
#endif

typedef struct {
    u32 tableFile, offset, size;
} NatDir;

static FILE *sFile;
static NatDir *sDir;
static u32 sDirCount;
static int sTried;

/* The loaded files that have converted lists, sorted by address (a G_DL is looked up by binary search) */
#define NAT_SLOTS 256
typedef struct {
    u8 *buf;
    u32 size, age;
    NatBlock *block;
} NatSlot;
static NatSlot sSlot[NAT_SLOTS];
static u32 sSlots, sAge;

static void natOpen(void) {
    u32 head[4];
    sTried = 1;
    if ((sFile = fopen(PC_NAT_PATH, "rb")) == NULL) {
        printf("PORT: no converted lists (%s)\n", PC_NAT_PATH);
        return;
    }
    if (fread(head, 4, 4, sFile) != 4 || memcmp(head, "DKNM", 4) != 0 || head[1] != NAT_VERSION ||
        head[2] != sizeof(GfxState) || (sDir = malloc(head[3] * sizeof *sDir)) == NULL ||
        fread(sDir, sizeof *sDir, head[3], sFile) != head[3]) {
        printf("PORT: %s is not a version %d pack for this build: rebuild it\n", PC_NAT_PATH, NAT_VERSION);
        fclose(sFile);
        sFile = NULL;
        return;
    }
    sDirCount = head[3];
}

static void slotRemove(u32 i) {
    free(sSlot[i].block);
    memmove(&sSlot[i], &sSlot[i + 1], (sSlots - i - 1) * sizeof *sSlot);
    sSlots--;
}

/* the first slot whose buffer ends after p */
static u32 slotFirstEndingAfter(const u8 *p) {
    u32 lo = 0, hi = sSlots;
    while (lo < hi) {
        u32 mid = (lo + hi) / 2;
        if (sSlot[mid].buf + sSlot[mid].size <= p) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

/* drops the slots of files overlapping [p, p + size): memory that has been freed or loaded over */
static void slotsDropRange(const u8 *p, u32 size) {
    u32 i = slotFirstEndingAfter(p);
    while (i < sSlots && sSlot[i].buf < p + size) {
        slotRemove(i);
    }
}

/* memory whose lists no longer are what was converted: freed (heapFreeToPool: it may be reused for anything), or
 * an actor model the game patches (controllerSetCommand, gfxSwapGeometryModeCullBits) */
void portNatForget(void *p) {
    u32 i;
    gfxTexFileFreed(p); /* textures read from it are named by their bytes again */
    if (sSlots == 0 || p == NULL) {
        return;
    }
    i = slotFirstEndingAfter(p);
    if (i < sSlots && sSlot[i].buf <= (u8 *)p) {
        slotRemove(i);
    }
}

/* getPointerTableFile: every file the game loads, so a file that reuses another's memory drops it */
void portNatFileLoaded(s32 table, s32 index, void *buf, u32 size) {
    u8 *p = buf;
    u32 key = (u32)table << 16 | (u32)index, lo = 0, hi, i;
    NatBlock *b;
    gfxTexFileLoaded(buf, size);
    if (!gGfxNative || buf == NULL) {
        return;
    }
    slotsDropRange(p, size);
    if (!sTried) {
        natOpen();
    }
    if (sFile == NULL) {
        return;
    }
    for (hi = sDirCount; lo < hi;) {
        u32 mid = (lo + hi) / 2;
        if (sDir[mid].tableFile < key) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo == sDirCount || sDir[lo].tableFile != key) {
        return;
    }
    if ((b = malloc(sDir[lo].size)) == NULL) {
        /* out of memory: the file's lists are interpreted */
        static u32 reported;
        if (reported++ < 16) {
            printf("PORT: no memory for the converted lists of %d/%d (%u bytes): interpreted\n", table, index,
                   sDir[lo].size);
        }
        PROF_COUNT(NatNoMemory, 1);
        return;
    }
    if (fseek(sFile, (long)sDir[lo].offset, SEEK_SET) != 0 || fread(b, 1, sDir[lo].size, sFile) != sDir[lo].size) {
        free(b);
        return;
    }
    if (sSlots == NAT_SLOTS) {
        u32 oldest = 0;
        for (i = 1; i < sSlots; i++) {
            if (sSlot[i].age < sSlot[oldest].age) {
                oldest = i;
            }
        }
        slotRemove(oldest);
    }
    i = slotFirstEndingAfter(p);
    memmove(&sSlot[i + 1], &sSlot[i], (sSlots - i) * sizeof *sSlot);
    sSlots++;
    sSlot[i].buf = p;
    sSlot[i].size = size;
    sSlot[i].age = ++sAge;
    sSlot[i].block = b;
}

const NatList *gfxNatFind(u32 host, const u32 *seg, const NatBlock **block) {
    u32 i = slotFirstEndingAfter((const u8 *)host), off, lo = 0, hi, k;
    const NatBlock *b;
    const NatList *lists, *l;
    const u32 *at = (const u32 *)host;
    if (i == sSlots || host < (u32)sSlot[i].buf) {
        return NULL;
    }
    b = sSlot[i].block;
    off = host - (u32)sSlot[i].buf;
    lists = (const NatList *)((const u8 *)b + b->listOff);
    for (hi = b->listCount; lo < hi;) {
        u32 mid = (lo + hi) / 2;
        if (lists[mid].offset < off) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo == b->listCount || lists[lo].offset != off) {
        return NULL;
    }
    l = &lists[lo];
    if (at[0] != l->check[0] || (l->check[1] != 0 && at[1] != l->check[1])) {
        return NULL;
    }
    if (l->texAt != 0xFFFF && at[l->texAt * 2 + 1] < 0x10000) {
        return NULL; // an unresolved texture id (renderModelAnimatedSlot resolves only objects with a slot)
    }
    for (k = 0; k < 2; k++) {
        if (l->reqSeg[k] != 0xFF && seg[l->reqSeg[k]] != (u32)sSlot[i].buf + l->reqRel[k]) {
            return NULL;
        }
    }
    *block = b;
    return l;
}

/* ---------------------------------------------------------------- textures by key (Linux)
 * The Dreamcast's pre-converted textures, decoded back: on the Dreamcast, gfx_pvr.c looks a key up in the
 * same pack before it asks for texels, so this only serves Linux. */

typedef struct {
    u32 keyLo, keyHi;
    u16 w, h, pw, ph;
    u32 flags, offset;
} TexEntry;

static FILE *sTexFile;
static TexEntry *sTex;
static u32 sTexCount;
static int sTexTried;

#define TWIDTAB(x) ((x & 1) | ((x & 2) << 1) | ((x & 4) << 2) | ((x & 8) << 3) | ((x & 16) << 4) | \
                    ((x & 32) << 5) | ((x & 64) << 6) | ((x & 128) << 7) | ((x & 256) << 8) | ((x & 512) << 9))
#define TWIDOUT(x, y) (TWIDTAB((y)) | (TWIDTAB((x)) << 1))

static const TexEntry *natTexFind(u64 key, u32 w, u32 h) {
    u32 lo = 0, hi;
    if (!sTexTried) {
        u32 head[4]; /* 'DKTX', version, count, pad */
        sTexTried = 1;
        if ((sTexFile = fopen(PC_TEX_PATH, "rb")) == NULL || fread(head, 4, 4, sTexFile) != 4 ||
            memcmp(head, "DKTX", 4) != 0 || (sTex = malloc(head[2] * sizeof *sTex)) == NULL ||
            fread(sTex, sizeof *sTex, head[2], sTexFile) != head[2]) {
            printf("PORT: no texture pack (%s) for the converted lists\n", PC_TEX_PATH);
            return NULL;
        }
        sTexCount = head[2];
    }
    for (hi = sTexCount; lo < hi;) {
        u32 mid = (lo + hi) / 2;
        u64 k = ((u64)sTex[mid].keyHi << 32) | sTex[mid].keyLo;
        int c = k != key ? (k < key ? -1 : 1) : sTex[mid].w != w ? (sTex[mid].w < w ? -1 : 1)
                                                                  : sTex[mid].h != h ? (sTex[mid].h < h ? -1 : 1) : 0;
        if (c == 0) {
            lo = mid;
            break;
        }
        if (c < 0) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo >= sTexCount || (((u64)sTex[lo].keyHi << 32) | sTex[lo].keyLo) != key || sTex[lo].w != w || sTex[lo].h != h) {
        return NULL;
    }
    return &sTex[lo];
}

/* the pack has texels for this key and size */
int gfxNatHas(const u32 natKey[2], u32 w, u32 h) {
    return natTexFind(((u64)natKey[1] << 32) | natKey[0], w, h) != NULL;
}

int __attribute__((weak)) gfxNatTexels(u64 key, u32 w, u32 h, u8 *rgba) {
    static u16 *tw;
    static u32 twSize;
    u32 x, y, min, mask;
    const TexEntry *e = natTexFind(key, w, h);
    if (e == NULL) {
        return 0;
    }
    if ((u32)e->pw * e->ph * 2 > twSize) { /* grown as needed */
        free(tw);
        twSize = (u32)e->pw * e->ph * 2;
        if ((tw = malloc(twSize)) == NULL) {
            twSize = 0;
            return 0;
        }
    }
    if (fseek(sTexFile, (long)e->offset, SEEK_SET) != 0 ||
        fread(tw, 2, (size_t)e->pw * e->ph, sTexFile) != (size_t)e->pw * e->ph) {
        return 0;
    }
    min = e->pw < e->ph ? e->pw : e->ph;
    mask = min - 1;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            u16 p = tw[TWIDOUT(x & mask, y & mask) + (x / min + y / min) * min * min];
            u8 *o = &rgba[(y * w + x) * 4];
            if (e->flags & 1) {
                o[0] = (u8)((p >> 11) << 3 | (p >> 13));
                o[1] = (u8)(((p >> 5) & 63) << 2 | ((p >> 9) & 3));
                o[2] = (u8)((p & 31) << 3 | ((p >> 2) & 7));
                o[3] = 255;
            } else {
                o[3] = (u8)((p >> 12) * 17);
                o[0] = (u8)(((p >> 8) & 15) * 17);
                o[1] = (u8)(((p >> 4) & 15) * 17);
                o[2] = (u8)((p & 15) * 17);
            }
        }
    }
    return 1;
}

