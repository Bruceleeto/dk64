// Stage 2 of the asset pack: runs every pointer-table file of a version 1 pack (tools/pc_pack.py)
// through the port's own swappers (port/endian, portAssetSwap), so the game loads it ready to use.
// Built for the host by Makefile.pc and linked with port/endian: the swappers work on byte offsets
// and write little-endian values, which suits x86 and the Dreamcast's SH4 alike.
//
// A file gets the top bit of its size set once it is ready. A swapper that gives up on a file (some
// formats are only known for the files the game loads) leaves it unmarked, and the game swaps it when
// it loads it, as without a pack.
//
// The ROM ranges stay as they are: the game swaps what it reads raw (audio, streamed collision
// cells) itself. A file the raw index also points at (uncompressed tables) keeps its raw copy for
// that, and gets a swapped one of its own when swapping changes it.
//
// usage: pc_packswap IN OUT
#include <setjmp.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int32_t s32; // not ultra64.h: its headers clash with the host's C library
typedef uint32_t u32;
typedef uint8_t u8;

void portAssetSwap(s32 table, s32 index, void *buffer, u32 size);
extern int gPortAssetStrict;

static jmp_buf sSwapFail; // a swapper gave up on a file
static int sInSwap;

void pc_fatal(const char *fmt, ...) {
    va_list ap;
    if (sInSwap) {
        longjmp(sSwapFail, 1);
    }
    va_start(ap, fmt);
    fprintf(stderr, "pc_packswap: ");
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
    exit(1);
}

void pc_log(const char *fmt, ...) {
    (void)fmt; // the lax notes about tables without a swapper: those files stay as they are
}

static u8 *sIn, *sOut;
static size_t sInSize, sOutSize, sOutCap;

static u32 rd(size_t off) {
    u32 v;
    memcpy(&v, sIn + off, 4);
    return v;
}

static void wr(size_t off, u32 v) {
    memcpy(sOut + off, &v, 4);
}

static size_t append(const void *p, size_t n) {
    size_t at = (sOutSize + 15) & ~(size_t)15;
    if (at + n > sOutCap) {
        while (at + n > sOutCap) {
            sOutCap *= 2;
        }
        sOut = realloc(sOut, sOutCap);
        if (sOut == NULL) {
            pc_fatal("out of memory");
        }
    }
    memset(sOut + sOutSize, 0, at - sOutSize);
    memcpy(sOut + at, p, n);
    sOutSize = at + n;
    return at;
}

typedef struct {
    u32 inOff, outOff, size; // a swapped blob, to share with files that swap to the same bytes
} Done;

int main(int argc, char **argv) {
    FILE *f;
    u32 fileIdx, rawIdx, rawCount, entriesAt, i, t, total = 0, swapped = 0, failed = 0, nDone = 0;
    size_t dataAt;
    Done *done;

    if (argc != 3) {
        pc_fatal("usage: pc_packswap IN OUT");
    }
    f = fopen(argv[1], "rb");
    if (f == NULL) {
        pc_fatal("can't open %s", argv[1]);
    }
    fseek(f, 0, SEEK_END);
    sInSize = ftell(f);
    fseek(f, 0, SEEK_SET);
    sIn = malloc(sInSize);
    if (sIn == NULL || fread(sIn, 1, sInSize, f) != sInSize) {
        pc_fatal("can't read %s", argv[1]);
    }
    fclose(f);
    if (memcmp(sIn, "DKPK", 4) != 0 || rd(4) != 1) {
        pc_fatal("%s isn't a version 1 pack", argv[1]);
    }
    gPortAssetStrict = 0;
    fileIdx = rd(8);
    rawIdx = rd(12);
    rawCount = rd(rawIdx);
    entriesAt = rd(fileIdx + 4);
    dataAt = (rawIdx + 4 + rawCount * 12 + 15) & ~15u;

    // the header and indexes as they are, then every byte of data the version 1 pack had (the raw
    // ranges and the unswapped files point into it; they stay where they were)
    sOutCap = sInSize * 2;
    sOut = malloc(sOutCap);
    memcpy(sOut, sIn, sInSize);
    sOutSize = sInSize;
    wr(4, 2);
    for (t = 0; t < 32; t++) {
        total += rd(fileIdx + t * 8);
    }
    done = calloc(total, sizeof *done);
    for (i = 0, t = 0; t < 32; t++) {
        u32 n = rd(fileIdx + t * 8), k;
        for (k = 0; k < n; k++, i++) {
            size_t e = entriesAt + (size_t)i * 8;
            u32 off = rd(e), size = rd(e + 4), d;
            u8 *buf;
            if (size == 0) {
                continue;
            }
            buf = malloc(size);
            memcpy(buf, sIn + off, size);
            sInSwap = 1;
            if (setjmp(sSwapFail)) {
                sInSwap = 0;
                failed++;
                free(buf);
                continue;
            }
            portAssetSwap((s32)t, (s32)k, buf, size);
            sInSwap = 0;
            wr(e + 4, size | 0x80000000u);
            if (memcmp(buf, sIn + off, size) != 0) {
                // redirects and duplicates: reuse a swapped copy of the same blob when it came out the same
                for (d = 0; d < nDone; d++) {
                    if (done[d].inOff == off && done[d].size == size && !memcmp(sOut + done[d].outOff, buf, size)) {
                        break;
                    }
                }
                if (d == nDone) {
                    done[nDone].inOff = off;
                    done[nDone].size = size;
                    done[nDone].outOff = (u32)append(buf, size);
                    nDone++;
                }
                wr(e, done[d].outOff);
                swapped++;
            }
            free(buf);
        }
    }
    (void)dataAt;
    f = fopen(argv[2], "wb");
    if (f == NULL || fwrite(sOut, 1, sOutSize, f) != sOutSize || fclose(f) != 0) {
        pc_fatal("can't write %s", argv[2]);
    }
    printf("pc_packswap: %u of %u files changed by swapping, %u left to the game, %.1f MB\n", swapped, total, failed,
           sOutSize / 1048576.0);
    return 0;
}
