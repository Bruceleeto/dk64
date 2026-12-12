// The Dreamcast's pre-converted textures (pc/textures.bin), from captures of the textures the shared
// renderer decodes (./dk64 --texcapture FILE; tools/pc_texcapture.sh runs one over the maps).
//
// DK64's texture files carry no format (the display lists choose it), so textures are known by the key
// the renderer caches them under: a hash of the TMEM bytes and tile settings (linux/gfx/gfx_tmem.c),
// the same on every platform. Each becomes what dreamcast/gfx_pvr.c's texUpload would make of it: padded
// to powers of two (at least 8) by repeating the edge texels, RGB565 when every texel is opaque or else
// ARGB4444, twiddled as KallistiOS's pvr_txr_load_ex does. The Dreamcast copies it to video memory as it
// is; textures not in the pack are still decoded there.
//
// Layout (little-endian): 'DKTX', version, count, then count x { u64 key; u16 w, h, pw, ph; u32 flags
// (1 = opaque, RGB565); u32 offset } sorted by (key, w, h), then the texels, each 32-aligned.
//
// usage: pc_textures OUT CAPTURE... (one file per run: a run cut off mid-write loses only its last texture)
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint64_t key;
    uint16_t w, h, pw, ph;
    uint32_t flags, offset;
} Entry;

static Entry *sEntries;
static uint32_t sCount, sCap;
static uint8_t *sData;
static size_t sDataSize, sDataCap;

#define SEEN_SLOTS (1u << 21)
static uint64_t *sSeen;

static int seen(uint64_t key, uint32_t w, uint32_t h) {
    uint64_t k = key ^ ((uint64_t)w << 40) ^ ((uint64_t)h << 20), slot;
    if (k == 0) {
        k = 1;
    }
    if (sSeen == NULL) {
        sSeen = calloc(SEEN_SLOTS, 8);
    }
    for (slot = (k ^ (k >> 29)) & (SEEN_SLOTS - 1);; slot = (slot + 1) & (SEEN_SLOTS - 1)) {
        if (sSeen[slot] == k) {
            return 1;
        }
        if (sSeen[slot] == 0) {
            sSeen[slot] = k;
            return 0;
        }
    }
}

static uint32_t pot(uint32_t v) {
    uint32_t p = 8;
    while (p < v) {
        p <<= 1;
    }
    return p;
}

// KallistiOS pvr_texture.c
#define TWIDTAB(x) ((x & 1) | ((x & 2) << 1) | ((x & 4) << 2) | ((x & 8) << 3) | ((x & 16) << 4) | \
                    ((x & 32) << 5) | ((x & 64) << 6) | ((x & 128) << 7) | ((x & 256) << 8) | ((x & 512) << 9))
#define TWIDOUT(x, y) (TWIDTAB((y)) | (TWIDTAB((x)) << 1))

static void add(uint64_t key, uint32_t w, uint32_t h, const uint8_t *rgba) {
    uint32_t pw = pot(w), ph = pot(h), x, y, min, mask, i;
    int opaque = 1;
    uint16_t *lin, *tw;
    Entry *e;

    if (pw > 1024 || ph > 1024) {
        return; // gfx_pvr.c can't use it either
    }
    if (seen(key, w, h)) {
        return; // captures from several runs repeat textures
    }
    for (i = 0; i < w * h; i++) {
        if (rgba[i * 4 + 3] != 0xFF) {
            opaque = 0;
            break;
        }
    }
    lin = malloc(pw * ph * 2);
    for (y = 0; y < ph; y++) {
        const uint8_t *row = rgba + (y < h ? y : h - 1) * w * 4;
        for (x = 0; x < pw; x++) {
            const uint8_t *p = row + (x < w ? x : w - 1) * 4;
            lin[y * pw + x] = opaque ? (uint16_t)(((p[0] >> 3) << 11) | ((p[1] >> 2) << 5) | (p[2] >> 3))
                                     : (uint16_t)(((p[3] >> 4) << 12) | ((p[0] >> 4) << 8) | ((p[1] >> 4) << 4) | (p[2] >> 4));
        }
    }
    if (sDataSize + pw * ph * 2 + 32 > sDataCap) {
        while (sDataSize + pw * ph * 2 + 32 > sDataCap) {
            sDataCap = sDataCap ? sDataCap * 2 : (64 << 20);
        }
        sData = realloc(sData, sDataCap);
    }
    sDataSize = (sDataSize + 31) & ~(size_t)31;
    tw = (uint16_t *)(sData + sDataSize);
    min = pw < ph ? pw : ph;
    mask = min - 1;
    for (y = 0; y < ph; y++) {
        for (x = 0; x < pw; x++) {
            tw[TWIDOUT(x & mask, y & mask) + (x / min + y / min) * min * min] = lin[y * pw + x];
        }
    }
    free(lin);
    if (sCount == sCap) {
        sCap = sCap ? sCap * 2 : 4096;
        sEntries = realloc(sEntries, sCap * sizeof *sEntries);
    }
    e = &sEntries[sCount++];
    e->key = key;
    e->w = (uint16_t)w;
    e->h = (uint16_t)h;
    e->pw = (uint16_t)pw;
    e->ph = (uint16_t)ph;
    e->flags = opaque;
    e->offset = (uint32_t)sDataSize; // relative to the texels for now
    sDataSize += pw * ph * 2;
}

static int cmp(const void *a, const void *b) {
    const Entry *x = a, *y = b;
    if (x->key != y->key) {
        return x->key < y->key ? -1 : 1;
    }
    if (x->w != y->w) {
        return x->w - y->w;
    }
    return x->h - y->h;
}

int main(int argc, char **argv) {
    uint32_t i, n, head, dataAt;
    int a;
    FILE *f;
    uint8_t *rgba = malloc(1024 * 1024 * 4);

    if (argc < 3) {
        fprintf(stderr, "usage: pc_textures OUT CAPTURE...\n");
        return 1;
    }
    for (a = 2; a < argc; a++) {
        uint64_t key;
        uint32_t wh[2];
        f = fopen(argv[a], "rb");
        if (f == NULL) {
            fprintf(stderr, "pc_textures: can't open %s\n", argv[a]);
            return 1;
        }
        while (fread(&key, 8, 1, f) == 1 && fread(wh, 4, 2, f) == 2) {
            if (wh[0] == 0 || wh[1] == 0 || wh[0] > 1024 || wh[1] > 1024) {
                fprintf(stderr, "pc_textures: %s is corrupt\n", argv[a]);
                return 1;
            }
            if (fread(rgba, 4, wh[0] * wh[1], f) != wh[0] * wh[1]) {
                break; // a run stopped mid-write: its last texture is cut short
            }
            add(key, wh[0], wh[1], rgba);
        }
        fclose(f);
    }
    qsort(sEntries, sCount, sizeof *sEntries, cmp);
    // (key, w, h) is unique already; a mixed hash that collided would show here
    for (i = 0, n = 0; i < sCount; i++) {
        if (n == 0 || cmp(&sEntries[n - 1], &sEntries[i]) != 0) {
            sEntries[n++] = sEntries[i];
        }
    }
    head = 16 + n * 24;
    dataAt = (head + 31) & ~31u;
    f = fopen(argv[1], "wb");
    if (f == NULL) {
        fprintf(stderr, "pc_textures: can't write %s\n", argv[1]);
        return 1;
    }
    fwrite("DKTX", 1, 4, f);
    i = 1;
    fwrite(&i, 4, 1, f);
    fwrite(&n, 4, 1, f);
    i = 0;
    fwrite(&i, 4, 1, f);
    for (i = 0; i < n; i++) {
        Entry e = sEntries[i];
        e.offset += dataAt;
        fwrite(&e.key, 8, 1, f);
        fwrite(&e.w, 2, 4, f);
        fwrite(&e.flags, 4, 1, f);
        fwrite(&e.offset, 4, 1, f);
    }
    for (i = head; i < dataAt; i++) {
        fputc(0, f);
    }
    fwrite(sData, 1, sDataSize, f);
    fclose(f);
    printf("pc_textures: %u textures, %.1f MB\n", n, (dataAt + sDataSize) / 1048576.0);
    return 0;
}
