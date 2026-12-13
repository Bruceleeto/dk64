/* 4 KB TMEM emulation and per-tile decode to RGBA8. Texels and TLUTs are big-endian in RDRAM.
 * Loads leave TMEM byte-identical to RT64's, whose replacement packs hash raw TMEM (gfx_rt64hash.c):
 * - every load swaps the 32-bit halves of each 64-bit word on odd lines (LoadTile/LoadTlut: odd rows; LoadBlock: odd
 *   lines of its dxt counter) and sampling swaps back on odd tile rows. Model textures loaded with dxt = 0 are stored
 *   pre-swizzled in RDRAM and only decode correctly this way.
 * - RGBA32 tiles split each texel: R,G in the lower 2 KB, B,A at the same offset in the upper 2 KB.
 * - a TLUT entry fills 8 bytes (its 2 bytes four times), as on hardware: entry i of a palette at 0x800 + i * 8. */
#include "gfx.h"
#include "profile.h"
#include "gfx_native.h"

u8 gGfxTmem[4096];
u32 gGfxTmemGen;

/* port-only, never game-visible: lives above 16 MB (see memory model) */
static u8 *sDecoded;
static u32 sDecodedSize;

int gfxTmemQsRanges(QsRange *out) {
    out[0] = QS_RANGE(sDecoded);
    return 1;
}

static u32 texelBytesX2(u32 siz) {
    /* bytes per texel times two (4b = 1) */
    return siz == G_IM_SIZ_4b ? 1 : siz == G_IM_SIZ_8b ? 2 : siz == G_IM_SIZ_16b ? 4 : 8;
}

enum { LOAD_NORMAL, LOAD_RGBA32, LOAD_TLUT };

/* tile `ti` as decoded by gfxTmemDecode: size, TMEM layout and the cache key of its texels and parameters */
typedef struct {
    u32 w, h, base, stride, tt;
} TileLayout;

static int isRgba32(const GfxTile *t) {
    return t->siz == G_IM_SIZ_32b && t->fmt == G_IM_FMT_RGBA;
}

static u64 hashBytes(u64 h, const u8 *p, u32 n);

/* Ported from RT64's loadToTMEMCommon (MIT, Copyright (c) 2024 RT64 Contributors, see port/third_party/rt64/LICENSE;
 * src/hle/rt64_rdp.cpp at d9817c68ffd7328cd0af383af124971489366e18). Packs need RT64's TMEM bytes, quirks included,
 * not hardware accuracy. Copies are fixed-size: a per-byte loop costs load throughput. */
static void loadToTmemBody(u32 src, u32 srcStride, u32 tmemStart, u32 tmemStride, u32 wordsPerRow, u32 rowCount, u32 dxt,
                       int mode) {
    const u32 tmemMask = mode == LOAD_RGBA32 ? 0x7FF : 0xFFF;
    const u32 tmemAdvance = mode == LOAD_RGBA32 ? 4 : 8;
    const u32 srcAdvance = mode == LOAD_TLUT ? 2 : 8;
    u32 xr = 0, counter = 0;
    u32 srcRow = src, tmemRow = tmemStart & tmemMask;
    gGfxTmemGen++;
    /* RT64 skips rows a wrapping load overwrites anyway (its tmemAddressRow line kept as is) */
    if (tmemStride > 0 && wordsPerRow * tmemAdvance <= tmemStride) {
        s32 rowsToSkip = (s32)rowCount - (s32)((tmemMask + tmemStride) / tmemStride);
        if (rowsToSkip > 0) {
            tmemRow += (tmemRow + tmemStride * (u32)rowsToSkip) & tmemMask;
            srcRow += srcStride * (u32)rowsToSkip;
            xr = ((u32)rowsToSkip & 1) << 2;
            rowCount -= (u32)rowsToSkip;
        }
    }
    for (; rowCount > 0; rowCount--) {
        const u8 *s = (const u8 *)srcRow;
        u32 tm = tmemRow & tmemMask; /* RT64 leaves the skip's row address unmasked: its first word lands past TMEM */
        u32 n;
        for (n = wordsPerRow; n > 0; n--) {
            u8 *d = &gGfxTmem[tm ^ xr];
            if (mode == LOAD_NORMAL) {
                if (xr == 0) {
                    memcpy(d, s, 8);
                } else {
                    /* tm is 8-aligned: the XOR exchanges the word's halves */
                    memcpy(&gGfxTmem[tm], s + 4, 4);
                    memcpy(&gGfxTmem[tm + 4], s, 4);
                }
            } else if (mode == LOAD_RGBA32) {
                /* tm is 4-aligned: R,G of both texels low, B,A high */
                d[0] = s[0];
                d[1] = s[1];
                d[2] = s[4];
                d[3] = s[5];
                d[0x800] = s[2];
                d[0x801] = s[3];
                d[0x802] = s[6];
                d[0x803] = s[7];
            } else {
                /* the entry four times: the XOR leaves the 2-byte pattern unchanged */
                u8 e[8] = { s[0], s[1], s[0], s[1], s[0], s[1], s[0], s[1] };
                memcpy(&gGfxTmem[tm], e, 8);
            }
            if (dxt != 0) {
                counter += dxt;
                while (counter >= 0x800) {
                    tm = (tm + tmemStride) & tmemMask;
                    counter -= 0x800;
                    xr ^= 4;
                }
            }
            s += srcAdvance;
            tm = (tm + tmemAdvance) & tmemMask;
        }
        tmemRow = (tmemRow + tmemStride) & tmemMask;
        srcRow += srcStride;
        xr ^= 4;
    }
}

/* ---------------------------------------------------------------- loads, as DKR does them
 * A load command only records where it reads from. TMEM is filled (the loads above, in order) only when something
 * needs its bytes: a texture seen for the first time. Otherwise a tile's key comes from what loaded it: the loads
 * that cover its bytes, read from a file the game loaded (its content doesn't change while it's loaded), name the
 * texture as well as its bytes would, and the key worked out the first time is kept for them. A tile whose bytes
 * came from anywhere else (a buffer the game writes), or from a load too awkward to follow, is hashed as before. */

/* TMEM in 4-byte units: which bytes a load writes, or a read needs */
#define MASK_WORDS (4096 / 4 / 32)
typedef u32 TmemMask[MASK_WORDS];

static void maskRange(TmemMask m, u32 lo, u32 hi) {
    u32 a = lo >> 2, b = (hi + 3) >> 2;
    if (b > 1024) {
        b = 1024;
    }
    while (a < b && (a & 31) != 0) {
        m[a >> 5] |= 1u << (a & 31);
        a++;
    }
    while (a + 32 <= b) {
        m[a >> 5] = ~0u;
        a += 32;
    }
    while (a < b) {
        m[a >> 5] |= 1u << (a & 31);
        a++;
    }
}

static int maskOverlaps(const TmemMask a, const TmemMask b) {
    u32 i, o = 0;
    for (i = 0; i < MASK_WORDS; i++) {
        o |= a[i] & b[i];
    }
    return o != 0;
}

static int maskEmpty(const TmemMask a) {
    u32 i, o = 0;
    for (i = 0; i < MASK_WORDS; i++) {
        o |= a[i];
    }
    return o == 0;
}

typedef struct {
    u32 src, srcStride, tmemStart, tmemStride, wordsPerRow, rowCount, dxt;
    u8 mode, applied, simple; /* simple: writes exactly the bytes of `mask` */
    u32 srcLo, srcHi;          /* the bytes it reads */
    TmemMask mask;             /* what it writes; all of TMEM if it isn't simple (it may write anywhere) */
} TmemLoadRec;

#define TMEM_LOADS 64
static TmemLoadRec sLoads[TMEM_LOADS]; /* a ring, newest at sLoadNext - 1 */
static u32 sLoadNext, sLoadCount;      /* sLoadCount: how many of the ring are known (since the last forget) */

#define LOAD_AT(i) (&sLoads[(sLoadNext - 1 - (i)) % TMEM_LOADS]) /* 0 the newest */

static void applyLoad(TmemLoadRec *r) {
    unsigned prof = PROF_ENTER(TmemLoad);
    loadToTmemBody(r->src, r->srcStride, r->tmemStart, r->tmemStride, r->wordsPerRow, r->rowCount, r->dxt, r->mode);
    PROF_LEAVE(prof);
    r->applied = 1;
}

/* make the loads still pending */
void gfxTmemSync(void) {
    u32 i;
    for (i = sLoadCount; i-- > 0;) {
        TmemLoadRec *r = LOAD_AT(i);
        if (!r->applied) {
            PROF_COUNT(TmemApplySync, 1);
            applyLoad(r);
        }
    }
}

/* make the pending loads that the bytes of `need` depend on: those that write them, and before each of those the
 * older pending loads it overlaps (so no pending load is ever older than an applied one it overlaps, and making the
 * rest later, in order, gives the same TMEM) */
static void syncMask(const TmemMask need) {
    TmemMask m;
    u64 marked = 0;
    u32 i, k;
    memcpy(m, need, sizeof m);
    for (i = 0; i < sLoadCount; i++) {
        const TmemLoadRec *r = LOAD_AT(i);
        if (!r->applied && maskOverlaps(r->mask, m)) {
            marked |= 1ull << i;
            for (k = 0; k < MASK_WORDS; k++) {
                m[k] |= r->mask[k];
            }
        }
    }
    for (i = sLoadCount; i-- > 0;) {
        if (marked >> i & 1) {
            PROF_COUNT(TmemApplyMask, 1);
            applyLoad(LOAD_AT(i));
        }
    }
}

/* TMEM is about to be read or written whole from outside: bring it up to date and stop following its loads */
void gfxTmemForgetLoads(void) {
    gfxTmemSync();
    sLoadCount = 0;
}

/* the same, dropping the loads not yet made (TMEM is about to be put back as it was) */
void gfxTmemDropLoads(void) {
    sLoadCount = 0;
}

/* every byte the oldest load writes is written again by newer simple loads: it needn't be made */
static int overwritten(const TmemLoadRec *old) {
    TmemMask m;
    u32 i, k;
    if (!old->simple) {
        return 0;
    }
    memcpy(m, old->mask, sizeof m);
    for (i = 0; i + 1 < sLoadCount; i++) {
        const TmemLoadRec *r = LOAD_AT(i);
        if (r->simple) {
            for (k = 0; k < MASK_WORDS; k++) {
                m[k] &= ~r->mask[k];
            }
        }
    }
    return maskEmpty(m);
}

static void loadToTmem(u32 src, u32 srcStride, u32 tmemStart, u32 tmemStride, u32 wordsPerRow, u32 rowCount, u32 dxt, int mode) {
    TmemLoadRec *r;
    u32 adv = mode == LOAD_RGBA32 ? 4 : 8, top = mode == LOAD_RGBA32 ? 0x800 : 0x1000, bytes = wordsPerRow * adv * rowCount;
    if (sLoadCount == TMEM_LOADS) {
        TmemLoadRec *old = LOAD_AT(TMEM_LOADS - 1);
        if (!old->applied && !overwritten(old)) {
            PROF_COUNT(TmemApplyEvict, 1);
            applyLoad(old); /* the oldest: nothing pending is older */
        }
        sLoadCount--;
    }
    r = &sLoads[sLoadNext % TMEM_LOADS];
    sLoadNext++;
    sLoadCount++;
    gGfxTmemGen++;
    PROF_COUNT(TmemLoads, 1);
    r->src = src;
    r->srcStride = srcStride;
    r->tmemStart = tmemStart;
    r->tmemStride = tmemStride;
    r->wordsPerRow = wordsPerRow;
    r->rowCount = rowCount;
    r->dxt = dxt;
    r->mode = (u8)mode;
    r->applied = 0;
    /* contiguous in TMEM, without wrapping: one row (a block, or a palette), or rows exactly a stride apart. RGBA32
     * writes the same span in both halves. */
    r->simple = tmemStart < top && wordsPerRow != 0 && rowCount != 0 &&
                (rowCount == 1 ? (dxt == 0 || tmemStride == 0) : tmemStride == wordsPerRow * adv) &&
                tmemStart + bytes <= top;
    memset(r->mask, 0, sizeof r->mask);
    if (!r->simple) {
        memset(r->mask, 0xFF, sizeof r->mask);
    } else {
        maskRange(r->mask, tmemStart, tmemStart + bytes);
        if (mode == LOAD_RGBA32) {
            maskRange(r->mask, tmemStart + 0x800, tmemStart + 0x800 + bytes);
        }
    }
    r->srcLo = src;
    r->srcHi = src + srcStride * (rowCount - 1) + wordsPerRow * (mode == LOAD_TLUT ? 2 : 8);
}

/* the files the game has loaded: their bytes stay as loaded until they go */
typedef struct {
    u32 lo, hi, id; /* id: new for every load, so a file loaded where another was names its textures afresh */
} FileRange;
static FileRange *sFiles;
static u32 sNFiles, sCapFiles, sFileIds;

static u32 fileFirstEndingAfter(u32 a) {
    u32 lo = 0, hi = sNFiles;
    while (lo < hi) {
        u32 mid = (lo + hi) / 2;
        if (sFiles[mid].hi <= a) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

/* the id of the file holding lo .. hi, 0 if none */
static u32 inFile(u32 lo, u32 hi) {
    u32 i = fileFirstEndingAfter(lo);
    return i < sNFiles && sFiles[i].lo <= lo && hi <= sFiles[i].hi ? sFiles[i].id : 0;
}

void gfxTexFileLoaded(void *buf, u32 size) {
    u32 lo = (u32)buf, hi = lo + size, i, j;
    if (buf == NULL || size == 0) {
        return;
    }
    i = fileFirstEndingAfter(lo);
    for (j = i; j < sNFiles && sFiles[j].lo < hi; j++) {
    }
    if (j > i) {
        memmove(&sFiles[i], &sFiles[j], (sNFiles - j) * sizeof *sFiles);
        sNFiles -= j - i;
    }
    if (sNFiles == sCapFiles) {
        FileRange *n = realloc(sFiles, (sCapFiles = sCapFiles ? sCapFiles * 2 : 256) * sizeof *sFiles);
        if (n == NULL) {
            sNFiles = 0;
            return;
        }
        sFiles = n;
    }
    memmove(&sFiles[i + 1], &sFiles[i], (sNFiles - i) * sizeof *sFiles);
    sFiles[i].lo = lo;
    sFiles[i].hi = hi;
    sFiles[i].id = ++sFileIds;
    sNFiles++;
}

void gfxTexFileFreed(void *p) {
    u32 a = (u32)p, i = fileFirstEndingAfter(a);
    if (i < sNFiles && sFiles[i].lo <= a) {
        memmove(&sFiles[i], &sFiles[i + 1], (sNFiles - i - 1) * sizeof *sFiles);
        sNFiles--;
    }
}

/* the loads that wrote the bytes of `need`, newest first, hashed into *h; 0 if they can't name them */
static int loadsCover(const TmemMask need, u64 *h) {
    TmemMask left;
    u32 i, k, id;
    memcpy(left, need, sizeof left);
    for (i = 0; i < sLoadCount; i++) {
        const TmemLoadRec *r = LOAD_AT(i);
        if (!maskOverlaps(r->mask, left)) {
            continue;
        }
        if (!r->simple || (id = inFile(r->srcLo, r->srcHi)) == 0) {
            return 0;
        }
        {
            u32 d[9] = { r->src, r->srcStride, r->tmemStart, r->tmemStride, r->wordsPerRow, r->rowCount, r->dxt, r->mode,
                         id };
            *h = hashBytes(*h, (const u8 *)d, sizeof d);
        }
        for (k = 0; k < MASK_WORDS; k++) {
            left[k] &= ~r->mask[k];
        }
        if (maskEmpty(left)) {
            return 1;
        }
    }
    return 0;
}

/* the TMEM a tile reads: its texels (both halves for RGBA32) and a palette's whole area (all 256 entries for
 * 8-bit); 0 if it wraps around TMEM */
static int tileNeeds(const GfxState *st, const GfxTile *t, const TileLayout *l, u32 span, TmemMask m) {
    memset(m, 0, sizeof(TmemMask));
    if (isRgba32(t)) {
        if (l->base + span > 0x800) {
            return 0;
        }
        maskRange(m, l->base, l->base + span);
        maskRange(m, l->base + 0x800, l->base + 0x800 + span);
        return 1;
    }
    if (l->base + span > 0x1000) {
        return 0;
    }
    maskRange(m, l->base, l->base + span);
    if (t->fmt == G_IM_FMT_CI && l->tt != G_TT_NONE) {
        u32 first = t->siz == G_IM_SIZ_4b ? (u32)t->palette << 4 : 0, count = t->siz == G_IM_SIZ_4b ? 16 : 256;
        maskRange(m, 0x800 + first * 8, 0x800 + (first + count) * 8);
    }
    (void)st;
    return 1;
}

/* what the loads came to: a tile's key, by the name of its loads */
#define KEY_CACHE 4096
static struct {
    u64 name, key;
} sKeyCache[KEY_CACHE];


void gfxTmemLoadBlock(const GfxState *st, u32 timg, u32 timgSiz, u32 timgWidth, int tile, u32 uls, u32 ult, u32 lrs,
                      u32 dxt) {
    const GfxTile *t = &st->tiles[tile];
    u32 srcStride = (timgWidth << timgSiz) >> 1;
    if (lrs < uls) {
        return;
    }
    loadToTmem(timg + ((uls << timgSiz) >> 1) + srcStride * ult, srcStride, (u32)t->tmem << 3, (u32)t->line << 3,
               ((lrs - uls) >> (4 - t->siz)) + 1, 1, dxt, isRgba32(t) ? LOAD_RGBA32 : LOAD_NORMAL);
}

void gfxTmemLoadTile(const GfxState *st, u32 timg, u32 timgSiz, u32 timgWidth, int tile, u32 uls, u32 ult, u32 lrs,
                     u32 lrt) {
    const GfxTile *t = &st->tiles[tile];
    u32 srcStride = (timgWidth << timgSiz) >> 1;
    u32 x0 = uls >> 2, y0 = ult >> 2, x1 = lrs >> 2, y1 = lrt >> 2;
    if (x1 < x0 || y1 < y0) {
        return;
    }
    loadToTmem(timg + ((x0 << timgSiz) >> 1) + srcStride * y0, srcStride, (u32)t->tmem << 3, (u32)t->line << 3,
               ((x1 - x0) >> (4 - t->siz)) + 1, y1 - y0 + 1, 0, isRgba32(t) ? LOAD_RGBA32 : LOAD_NORMAL);
}

void gfxTmemLoadTlut(const GfxState *st, u32 timg, u32 timgSiz, u32 timgWidth, int tile, u32 uls, u32 ult, u32 lrs,
                     u32 lrt) {
    const GfxTile *t = &st->tiles[tile];
    u32 srcStride = (timgWidth << timgSiz) >> 1;
    u32 x0 = uls >> 2, y0 = ult >> 2, x1 = lrs >> 2, y1 = lrt >> 2;
    if (x1 < x0 || y1 < y0) {
        return;
    }
    loadToTmem(timg + ((x0 << timgSiz) >> 1) + srcStride * y0, srcStride, (u32)t->tmem << 3, (u32)t->line << 5,
               x1 - x0 + 1, y1 - y0 + 1, 0, LOAD_TLUT);
}

/* texels decoded along one tile axis. A masked axis repeats every 2^mask texels whatever the tile size: games
 * scroll by moving ul (sampling subtracts it), which can shrink lr - ul or turn it negative (Aztec's sand). Only a
 * clamped axis smaller than its mask period ends at the tile size. 0: no texels (unmasked, lr above ul). */
static u32 tileDim(u16 ul, u16 lr, u8 mask, u8 cm) {
    s32 span = ((s32)lr - (s32)ul) >> 2;
    u32 size = span >= 0 ? (u32)span + 1 : 0;
    if (mask == 0) {
        return size;
    }
    if (mask > 10) {
        mask = 10; /* the RDP's wrap counter is 10 bits */
    }
    if ((cm & G_TX_CLAMP) && size != 0 && size < (1u << mask)) {
        return size;
    }
    return 1u << mask;
}

u32 gfxTileWidth(const GfxTile *t) {
    return tileDim(t->uls, t->lrs, t->masks, t->cms);
}

u32 gfxTileHeight(const GfxTile *t) {
    return tileDim(t->ult, t->lrt, t->maskt, t->cmt);
}

/* FNV-1a style over 64-bit words (tail bytewise): the key covers up to all of TMEM on every textured draw. Four
 * lanes with distinct seeds take 32 bytes per step, so their multiply chains overlap. */
static u64 hashBytes(u64 h, const u8 *p, u32 n) {
    const u64 prime = 1099511628211ull;
    u32 i = 0;
    if (n >= 32) {
        u64 a = h, b = h ^ 0x9E3779B97F4A7C15ull, c = h ^ 0xC2B2AE3D27D4EB4Full, d = h ^ 0x165667B19E3779F9ull;
        for (; i + 32 <= n; i += 32) {
            u64 w[4];
            memcpy(w, p + i, 32);
            a = (a ^ w[0]) * prime;
            b = (b ^ w[1]) * prime;
            c = (c ^ w[2]) * prime;
            d = (d ^ w[3]) * prime;
            a ^= a >> 32;
            b ^= b >> 32;
            c ^= c >> 32;
            d ^= d >> 32;
        }
        h = (((((a * prime) ^ b) * prime ^ c) * prime) ^ d) * prime;
        h ^= h >> 32;
    }
    for (; i + 8 <= n; i += 8) {
        u64 w;
        memcpy(&w, p + i, 8);
        h = (h ^ w) * prime;
        h ^= h >> 32;
    }
    for (; i < n; i++) {
        h = (h ^ p[i]) * prime;
    }
    return h;
}

static void rgba16(u16 c, u8 *o) {
    o[0] = ((c >> 11) & 0x1F) * 255 / 31;
    o[1] = ((c >> 6) & 0x1F) * 255 / 31;
    o[2] = ((c >> 1) & 0x1F) * 255 / 31;
    o[3] = (c & 1) ? 255 : 0;
}

static void tlutColor(u32 tt, u32 index, u8 *o) {
    const u8 *e = &gGfxTmem[0x800 + (index & 0xFF) * 8];
    u16 c = (u16)((e[0] << 8) | e[1]);
    if (tt == G_TT_IA16) {
        o[0] = o[1] = o[2] = e[0];
        o[3] = e[1];
    } else {
        rgba16(c, o);
    }
}


/* hashes n bytes of TMEM from start & mask, wrapping at mask + 1, each address OR'd with orAddr */
static u64 hashSpan(u64 k, u32 start, u32 n, u32 mask, u32 orAddr) {
    u32 s = start & mask, first = mask + 1 - s;
    if (n <= first) {
        return hashBytes(k, &gGfxTmem[s | orAddr], n);
    }
    k = hashBytes(k, &gGfxTmem[s | orAddr], first);
    return hashBytes(k, &gGfxTmem[orAddr], n - first);
}

static int tileLayoutHash(const GfxState *st, int ti, const TileLayout *l, u32 span, u64 *key);

static int tileLayout(const GfxState *st, int ti, TileLayout *l, u64 *key) {
    const GfxTile *t = &st->tiles[ti];
    int rgba32 = isRgba32(t);
    u32 span;
    l->w = gfxTileWidth(t);
    l->h = gfxTileHeight(t);
    l->base = (u32)t->tmem * 8;
    l->stride = (u32)t->line * 8;
    l->tt = st->otherH & (3u << G_MDSFT_TEXTLUT);
    if (l->w == 0 || l->h == 0 || l->w > 1024 || l->h > 1024) {
        return 0;
    }
    if (l->stride == 0) {
        l->stride = rgba32 ? l->w * 2 : (l->w * texelBytesX2(t->siz) + 1) / 2; /* RGBA32: bytes per half */
    }
    if (t->natKey[0] | t->natKey[1]) { /* a converted list's texture: TMEM was never loaded */
        *key = ((u64)t->natKey[1] << 32) | t->natKey[0];
        return 1;
    }
    span = l->stride * l->h;
    {
        /* named by its loads: the tile's bytes, and a palette's whole area (all 256 entries for 8-bit) */
        u64 name = 0xCBF29CE484222325ull;
        u32 params[7] = { t->fmt, t->siz, l->w, l->h, l->stride, t->fmt == G_IM_FMT_CI ? t->palette | (l->tt << 8) : 0,
                          l->base };
        TmemMask need;
        int wraps = !tileNeeds(st, t, l, span, need);
        if (!wraps && loadsCover(need, &name)) {
            u32 slot;
            name = hashBytes(name, (const u8 *)params, sizeof params);
            /* two ways a set: textures drawn alternately mustn't keep evicting each other */
            slot = ((u32)(name >> 32) ^ (u32)name) * 0x9E3779B1u >> 20 & (KEY_CACHE - 2);
            if (sKeyCache[slot].name != name && sKeyCache[slot + 1].name == name) {
                slot++;
            }
            if (sKeyCache[slot].name == name) {
                PROF_COUNT(TexKeyHits, 1);
                *key = sKeyCache[slot].key;
#ifndef __DREAMCAST__
                if (gGfxNative == 2) { /* --native-check: the bytes must say the same */
                    u64 real;
                    syncMask(need);
                    if (tileLayoutHash(st, ti, l, span, &real) && real != *key) {
                        gfxWarnOnce("texname", "PORT: gfx texture named by its loads differs from its bytes");
                    }
                }
#endif
                return 1;
            }
            PROF_COUNT(TexKeyMisses, 1);
            syncMask(need);
            if (!tileLayoutHash(st, ti, l, span, key)) {
                return 0;
            }
            sKeyCache[slot + 1] = sKeyCache[slot]; /* the older of the set goes */
            sKeyCache[slot].name = name;
            sKeyCache[slot].key = *key;
            return 1;
        }
        PROF_COUNT(TexKeyHashed, 1);
        if (wraps) {
            gfxTmemSync();
        } else {
            syncMask(need);
        }
        return tileLayoutHash(st, ti, l, span, key);
    }
}

/* the key from TMEM's bytes (synced) */
static int tileLayoutHash(const GfxState *st, int ti, const TileLayout *l, u32 span, u64 *key) {
    const GfxTile *t = &st->tiles[ti];
    int rgba32 = isRgba32(t);
    u64 k = 1469598103934665603ull;
    /* sampling wraps at the end of TMEM (TMEM_AT below), so the key covers the wrapped span */
    if (rgba32) {
        if (span > 0x800) {
            span = 0x800;
        }
        k = hashSpan(k, l->base, span, 0x7FF, 0);
        k = hashSpan(k, l->base, span, 0x7FF, 0x800);
    } else {
        if (span > sizeof gGfxTmem) {
            span = sizeof gGfxTmem;
        }
        k = hashSpan(k, l->base, span, 0xFFF, 0);
    }
    {
        /* palette and TLUT mode only change the texels of CI textures; elsewhere they're leftovers of other draws */
        u32 params[6] = { t->fmt, t->siz, l->w, l->h, l->stride, t->fmt == G_IM_FMT_CI ? t->palette | (l->tt << 8) : 0 };
        k = hashBytes(k, (const u8 *)params, sizeof params);
    }
    if (t->fmt == G_IM_FMT_CI && l->tt != G_TT_NONE) {
        /* only the palette entries the texels can reach: the rest of the palette area holds whatever earlier
         * draws loaded, and the key has to be the same whatever came before (tools/pc_texwalk.c computes
         * it at build time for the Dreamcast) */
        u32 first = 0, count = 256, i;
        if (t->siz == G_IM_SIZ_4b) {
            first = (u32)t->palette << 4;
            count = 16;
        } else {
            u32 n = span, max = 0;
            for (i = 0; i < n && max < 255; i++) {
                u32 b = gGfxTmem[(l->base + i) & 0xFFF];
                if (b > max) {
                    max = b;
                }
            }
            count = max + 1;
        }
        for (i = first; i < first + count; i++) {
            k = hashBytes(k, &gGfxTmem[0x800 + i * 8], 2); /* tlutColor reads the first copy */
        }
    }
    *key = k;
    return 1;
}

/* size and key only (rgba NULL): backends look the key up before paying for gfxTmemDecode */
int gfxTmemKey(const GfxState *st, int ti, GfxTexImage *out) {
    TileLayout l;
    if (!tileLayout(st, ti, &l, &out->key)) {
        return 0;
    }
    out->width = l.w;
    out->height = l.h;
    out->rgba = NULL;
    return 1;
}

int gfxTmemDecode(const GfxState *st, int ti, GfxTexImage *out) {
    const GfxTile *t = &st->tiles[ti];
    TileLayout l;
    u32 w, h, base, stride, tt, x, y;
    if (!tileLayout(st, ti, &l, &out->key)) {
        return 0;
    }
    w = l.w;
    h = l.h;
    base = l.base;
    stride = l.stride;
    tt = l.tt;
    out->width = w;
    out->height = h;
    if (w * h * 4 > sDecodedSize) { /* grown as needed: 4 MB for the largest would not fit a 16 MB Dreamcast */
        free(sDecoded);
        sDecodedSize = w * h * 4;
        if ((sDecoded = malloc(sDecodedSize)) == NULL) {
            sDecodedSize = 0;
            return 0;
        }
    }
    out->rgba = sDecoded;
    if (t->natKey[0] | t->natKey[1]) {
        return gfxNatTexels(out->key, w, h, sDecoded);
    }
    {
        /* named by its loads: TMEM may not hold them yet */
        TmemMask need;
        if (tileNeeds(st, t, &l, l.stride * l.h, need)) {
            syncMask(need);
        } else {
            gfxTmemSync();
        }
    }
    for (y = 0; y < h; y++) {
        u32 rowAddr = base + y * stride;
        u32 xr = (y & 1) ? 4 : 0; /* sampling undoes the odd-line swap */
        u8 *o = &sDecoded[(y * w) * 4];
#define TMEM_AT(off) (&gGfxTmem[(rowAddr + ((off) ^ xr)) & 0xFFF])
        for (x = 0; x < w; x++, o += 4) {
            u8 b;
            switch (t->siz) {
            case G_IM_SIZ_4b:
                b = *TMEM_AT(x / 2);
                b = (x & 1) ? (b & 0xF) : (b >> 4);
                switch (t->fmt) {
                case G_IM_FMT_CI:
                    if (tt != G_TT_NONE) {
                        tlutColor(tt, (t->palette << 4) | b, o);
                        break;
                    }
                    /* fallthrough */
                case G_IM_FMT_I:
                    o[0] = o[1] = o[2] = o[3] = b * 17;
                    break;
                case G_IM_FMT_IA:
                    o[0] = o[1] = o[2] = (b >> 1) * 255 / 7;
                    o[3] = (b & 1) ? 255 : 0;
                    break;
                default:
                    o[0] = o[1] = o[2] = o[3] = b * 17;
                    break;
                }
                break;
            case G_IM_SIZ_8b:
                b = *TMEM_AT(x);
                switch (t->fmt) {
                case G_IM_FMT_CI:
                    if (tt != G_TT_NONE) {
                        tlutColor(tt, b, o);
                        break;
                    }
                    /* fallthrough */
                case G_IM_FMT_I:
                    o[0] = o[1] = o[2] = o[3] = b;
                    break;
                case G_IM_FMT_IA:
                    o[0] = o[1] = o[2] = (b >> 4) * 17;
                    o[3] = (b & 0xF) * 17;
                    break;
                default:
                    o[0] = o[1] = o[2] = o[3] = b;
                    break;
                }
                break;
            case G_IM_SIZ_16b: {
                const u8 *p = TMEM_AT(x * 2);
                if (t->fmt == G_IM_FMT_IA) {
                    o[0] = o[1] = o[2] = p[0];
                    o[3] = p[1];
                } else {
                    rgba16((u16)((p[0] << 8) | p[1]), o);
                }
                break;
            }
            default: {
                if (t->fmt == G_IM_FMT_RGBA) {
                    /* R,G in the lower half, B,A at the same offset in the upper half */
                    u32 a = (rowAddr + ((x * 2) ^ xr)) & 0x7FF;
                    o[0] = gGfxTmem[a];
                    o[1] = gGfxTmem[a + 1];
                    o[2] = gGfxTmem[0x800 | a];
                    o[3] = gGfxTmem[(0x800 | a) + 1];
                } else {
                    const u8 *p = TMEM_AT(x * 4);
                    o[0] = p[0];
                    o[1] = p[1];
                    o[2] = p[2];
                    o[3] = p[3];
                }
                break;
            }
            }
        }
#undef TMEM_AT
    }
    return 1;
}
