// The on-screen profiler (dreamcast/profile.h), from SWROTS-PC's rewrite/gfx/dc/profile.cpp and overlay.cpp, in C.
// The frame rate, a graph of the last frames (CPU, then the wait for the PVR, stacked), and on the full page the zones
// by time and the counters. Both triggers held and Y cycle it: full, the frame rate alone, off. The text is the BIOS
// font halved to 6 x 12 as visprof does it (MIT, David Reichelt): a 2 x 2 block of the 12 x 24 glyph inked where any
// of it is, at the offsets keeping the most detail. It's made again from the summary twice a second.
#include "profile.h"
#include <kos.h>
#include <dc/biosfont.h>
#include <malloc.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef uint64_t u64;
typedef int64_t s64;
typedef float f32;

#define HISTORY 128

int gProfCounts[PROF_COUNTERS];
unsigned gProfZoneCalls[PROF_ZONES];

static const char *sZoneName[PROF_ZONES] = { "Other" };
static u32 sZones = 1;
static const char *sCounterName[PROF_COUNTERS];
static u8 sCounterValue[PROF_COUNTERS];
static u32 sCounters;
static int sOn;
static u32 sCurrent;
static u64 sLast, sFrameStart;
static u64 sZoneNs[PROF_ZONES];
static u32 sReads;

// the window being summed (about half a second)
static u64 sWinStart, sWinFrameNs, sWinMaxNs, sWinWaitNs, sWinGpuNs, sWinReads;
static u32 sWinFrames;
static u64 sWinZoneNs[PROF_ZONES], sWinZoneMaxNs[PROF_ZONES], sWinZoneCalls[PROF_ZONES];
static s64 sWinCounts[PROF_COUNTERS];

typedef struct {
    u32 frames;
    f32 fps, frameMs, frameMaxMs, waitMs, gpuMs;
    f32 zoneMs[PROF_ZONES], zoneMaxMs[PROF_ZONES], zoneCalls[PROF_ZONES];
    f32 counts[PROF_COUNTERS];
    f32 reads, readNs;
} Summary;
static Summary sSum;
static int sFresh;
typedef struct {
    f32 frameMs, waitMs;
} Sample;
static Sample sSamples[HISTORY];
static u32 sNextSample;
static f32 sReadNs;
static int sCalibrated;

static inline u64 clockNs(void) {
    sReads++;
    return timer_ns_gettime64();
}

static void calibrate(void) {
    u64 begin = timer_ns_gettime64();
    u32 i;
    for (i = 0; i < 256; i++) {
        (void)timer_ns_gettime64();
    }
    sReadNs = (f32)(timer_ns_gettime64() - begin) / 257.0f;
    sCalibrated = 1;
}

static void closeWindow(u64 t) {
    struct mallinfo heap = mallinfo();
    f32 n = (f32)sWinFrames, ms = 1e-6f / n;
    u32 i;
    PROF_VALUE(HeapKB, heap.uordblks >> 10);
    PROF_VALUE(HeapFreeKB, heap.fordblks >> 10);
    sSum.frames = sWinFrames;
    sSum.frameMs = (f32)sWinFrameNs * ms;
    sSum.fps = sSum.frameMs > 0 ? 1000.0f / sSum.frameMs : 0;
    sSum.frameMaxMs = (f32)sWinMaxNs * 1e-6f;
    sSum.waitMs = (f32)sWinWaitNs * ms;
    sSum.gpuMs = (f32)sWinGpuNs * ms;
    for (i = 0; i < PROF_ZONES; i++) {
        sSum.zoneMs[i] = (f32)sWinZoneNs[i] * ms;
        sSum.zoneMaxMs[i] = (f32)sWinZoneMaxNs[i] * 1e-6f;
        sSum.zoneCalls[i] = (f32)sWinZoneCalls[i] / n;
        sWinZoneNs[i] = sWinZoneMaxNs[i] = sWinZoneCalls[i] = 0;
    }
    for (i = 0; i < sCounters; i++) {
        sSum.counts[i] = sCounterValue[i] ? (f32)gProfCounts[i] : (f32)sWinCounts[i] / n;
        sWinCounts[i] = 0;
    }
    sSum.reads = (f32)sWinReads / n;
    sSum.readNs = sReadNs;
    sWinStart = t;
    sWinFrames = 0;
    sWinFrameNs = sWinMaxNs = sWinWaitNs = sWinGpuNs = sWinReads = 0;
    sFresh = 1;
}

unsigned profZone(const char *name) {
    u32 i;
    for (i = 0; i < sZones; i++) {
        if (strcmp(sZoneName[i], name) == 0) {
            return i;
        }
    }
    if (sZones == PROF_ZONES) {
        return 0;
    }
    sZoneName[sZones] = name;
    return sZones++;
}

unsigned profCounter(const char *name, int value) {
    u32 i;
    for (i = 0; i < sCounters; i++) {
        if (strcmp(sCounterName[i], name) == 0) {
            return i;
        }
    }
    if (sCounters == PROF_COUNTERS) {
        return PROF_COUNTERS - 1;
    }
    sCounterName[sCounters] = name;
    sCounterValue[sCounters] = value != 0;
    return sCounters++;
}

unsigned profEnter(unsigned zone) {
    u32 previous = sCurrent;
    if (sOn) {
        u64 t = clockNs();
        sZoneNs[sCurrent] += t - sLast;
        sLast = t;
    }
    sCurrent = zone;
    return previous;
}

static void timing(int on) {
    if (on && !sOn) {
        sLast = clockNs();
    }
    sOn = on;
}

void profEndFrame(void) {
    static u32 wait;
    pvr_stats_t stats;
    u64 t, frame;
    u32 i;
    if (wait == 0) {
        wait = profZone("Wait");
    }
    if (!sCalibrated) {
        calibrate();
    }
    t = clockNs();
    if (sOn) {
        sZoneNs[sCurrent] += t - sLast;
        sLast = t;
    }
    frame = sFrameStart ? t - sFrameStart : 0;
    sFrameStart = t;
    if (sWinStart == 0) {
        sWinStart = t;
    }
    pvr_get_stats(&stats);
    PROF_VALUE(VertexBufferKB, stats.vtx_buffer_used >> 10);
    sSamples[sNextSample].frameMs = (f32)frame * 1e-6f;
    sSamples[sNextSample].waitMs = (f32)sZoneNs[wait] * 1e-6f;
    sNextSample = (sNextSample + 1) % HISTORY;
    sWinFrames++;
    sWinFrameNs += frame;
    if (frame > sWinMaxNs) {
        sWinMaxNs = frame;
    }
    sWinWaitNs += sZoneNs[wait];
    sWinGpuNs += stats.rnd_last_time;
    sWinReads += sReads;
    sReads = 0;
    for (i = 0; i < sZones; i++) {
        sWinZoneNs[i] += sZoneNs[i];
        if (sZoneNs[i] > sWinZoneMaxNs[i]) {
            sWinZoneMaxNs[i] = sZoneNs[i];
        }
        sWinZoneCalls[i] += gProfZoneCalls[i];
        gProfZoneCalls[i] = 0;
        sZoneNs[i] = 0;
    }
    for (i = 0; i < sCounters; i++) {
        if (!sCounterValue[i]) {
            sWinCounts[i] += gProfCounts[i];
            gProfCounts[i] = 0;
        }
    }
    if (t - sWinStart >= 500000000) {
        closeWindow(t);
    }
}

// ---------------------------------------------------------------- the overlay

#define FONT_W 12
#define FONT_H 24
#define GLYPH_W 6
#define GLYPH_H 12
#define ATLAS_W 128
#define ATLAS_H 64
#define COLUMNS (ATLAS_W / GLYPH_W)
#define FIRST ' '
#define LAST '~'

enum { M_FULL, M_RATE, M_OFF, M_COUNT };
static int sMode = M_OFF;
static int sHeld, sDirty = 1, sInit;
static pvr_ptr_t sAtlas;
static pvr_poly_hdr_t sTextHdr, sRectHdr;

// over anything the game draws (its z is 1/w), the text over the bars over the panels
#define PANEL_Z 1e6f
#define BAR_Z 2e6f
#define LINE_Z 2.5e6f
#define TEXT_Z 3e6f
#define C_WHITE 0xffffffffu
#define C_GREY 0xff9aa0b0u
#define C_GREEN 0xff40e060u
#define C_YELLOW 0xffffd040u
#define C_RED 0xffff5050u
#define C_WAIT 0xff505868u
#define C_PANEL 0xb0101010u
// the graph: two pixels a frame, 50 ms high
#define GRAPH_X 16.0f
#define GRAPH_Y 46.0f
#define GRAPH_H 64.0f
#define PX_PER_MS (GRAPH_H / 50.0f)
#define GRAPH_W (2 * HISTORY)

typedef struct {
    f32 x, y;
    u32 colour;
    u8 c, scale;
} Glyph;
typedef struct {
    f32 x0, y0, x1, y1;
    u32 colour;
} Rect;
#define MAX_GLYPHS 4608
#define MAX_PANELS 8
static Glyph sGlyph[MAX_GLYPHS];
static u32 sGlyphCount;
static Rect sPanel[MAX_PANELS];
static u32 sPanelCount;

// a BIOS glyph's ink, 12 x 24
static void biosGlyph(char c, u8 *ink) {
    u16 pixels[FONT_W * FONT_H];
    u32 i;
    memset(pixels, 0, sizeof pixels);
    bfont_draw_ex(pixels, FONT_W, 0xffff, 0, 16, 1, (u8)c, 0, 0);
    for (i = 0; i < FONT_W * FONT_H; i++) {
        ink[i] = pixels[i] != 0;
    }
}

static int inkAt(const u8 *ink, u32 x, u32 y) {
    return x < FONT_W && y < FONT_H && ink[y * FONT_W + x];
}

// halved from the 2 x 2 blocks at dx, dy
static void halve(const u8 *ink, u32 dx, u32 dy, u8 *out) {
    u32 x, y;
    for (y = 0; y < GLYPH_H; y++) {
        for (x = 0; x < GLYPH_W; x++) {
            u32 sx = 2 * x + dx, sy = 2 * y + dy;
            out[y * GLYPH_W + x] =
                inkAt(ink, sx, sy) || inkAt(ink, sx + 1, sy) || inkAt(ink, sx, sy + 1) || inkAt(ink, sx + 1, sy + 1);
        }
    }
}

// the detail a halved glyph keeps: where its ink changes along its rows and columns
static u32 edges(const u8 *g) {
    u32 n = 0, x, y;
    for (y = 0; y < GLYPH_H; y++) {
        for (x = 0; x < GLYPH_W; x++) {
            if (x + 1 < GLYPH_W && g[y * GLYPH_W + x] != g[y * GLYPH_W + x + 1]) {
                n++;
            }
            if (y + 1 < GLYPH_H && g[y * GLYPH_W + x] != g[(y + 1) * GLYPH_W + x]) {
                n++;
            }
        }
    }
    return n;
}

// the column offset keeping the most (0 when the first column is inked: 1 would lose it)
static u32 bestDx(const u8 *ink, u32 dy, u32 *kept) {
    int first = 0;
    u8 g[GLYPH_W * GLYPH_H];
    u32 best = 0, dx, y;
    for (y = 0; y < FONT_H; y++) {
        first |= ink[y * FONT_W] != 0;
    }
    for (dx = 0; dx < (first ? 1u : 2u); dx++) {
        u32 e;
        halve(ink, dx, dy, g);
        e = edges(g);
        if (dx == 0 || e > *kept) {
            *kept = e;
            best = dx;
        }
    }
    return best;
}

// the atlas: white glyphs on nothing, ARGB4444; one row offset for the font, so its baselines stay in line
static int bakeAtlas(void) {
    u8 ink[FONT_W * FONT_H], g[GLYPH_W * GLYPH_H];
    int top = 0;
    u32 total[2] = { 0, 0 }, kept = 0, dy, inked = 0, x, y;
    u16 *texels;
    char c;
    for (c = FIRST; c <= LAST; c++) {
        biosGlyph(c, ink);
        for (x = 0; x < FONT_W; x++) {
            top |= ink[x] != 0;
        }
        for (dy = 0; dy < 2; dy++) {
            bestDx(ink, dy, &kept);
            total[dy] += kept;
        }
    }
    dy = !top && total[1] > total[0] ? 1 : 0;
    texels = calloc(ATLAS_W * ATLAS_H, 2);
    if (texels == NULL) {
        return 0;
    }
    for (c = FIRST; c <= LAST; c++) {
        u32 i = (u32)(c - FIRST), x0 = i % COLUMNS * GLYPH_W, y0 = i / COLUMNS * GLYPH_H;
        biosGlyph(c, ink);
        halve(ink, bestDx(ink, dy, &kept), dy, g);
        for (y = 0; y < GLYPH_H; y++) {
            for (x = 0; x < GLYPH_W; x++) {
                if (g[y * GLYPH_W + x]) {
                    texels[(y0 + y) * ATLAS_W + x0 + x] = 0xffff;
                    inked++;
                }
            }
        }
    }
    sAtlas = pvr_mem_malloc(ATLAS_W * ATLAS_H * 2);
    pvr_txr_load(texels, sAtlas, ATLAS_W * ATLAS_H * 2);
    free(texels);
    return inked != 0;
}

// text: glyphs for the characters but spaces, in blocks each on a panel (on whole pixels: point sampled)
static f32 sBlockX, sBlockY, sBlockRight, sCursorY;

static void text(f32 x, f32 y, u32 colour, u32 scale, const char *s) {
    x = (f32)(s32)x;
    y = (f32)(s32)y;
    for (; *s; s++, x += (f32)(GLYPH_W * scale)) {
        if (*s > FIRST && *s <= LAST && sGlyphCount < MAX_GLYPHS) {
            Glyph *g = &sGlyph[sGlyphCount++];
            g->x = x;
            g->y = y;
            g->colour = colour;
            g->c = (u8)*s;
            g->scale = (u8)scale;
        }
    }
    if (x > sBlockRight) {
        sBlockRight = x;
    }
}

__attribute__((format(printf, 2, 3))) static void line(u32 colour, const char *format, ...) {
    char s[128];
    va_list a;
    va_start(a, format);
    vsnprintf(s, sizeof s, format, a);
    va_end(a);
    text(sBlockX, sCursorY, colour, 1, s);
    sCursorY += GLYPH_H;
}

static void beginBlock(f32 x, f32 y) {
    sBlockX = sBlockRight = x;
    sBlockY = sCursorY = y;
}

static void endBlock(void) {
    if (sPanelCount < MAX_PANELS) {
        Rect *r = &sPanel[sPanelCount++];
        r->x0 = sBlockX - 4;
        r->y0 = sBlockY - 3;
        r->x1 = sBlockRight + 4;
        r->y1 = sCursorY + 2;
        r->colour = C_PANEL;
    }
}

static u32 rateColour(f32 ms) {
    return ms <= 17.5f ? C_GREEN : ms <= 34.5f ? C_YELLOW : C_RED;
}

// a counter as few characters as it takes
static const char *number(f32 v, char *s, u32 n) {
    if (v == (f32)(s32)v) {
        snprintf(s, n, "%ld", (long)v);
    } else {
        snprintf(s, n, v < 10 ? "%.2f" : v < 1000 ? "%.1f" : "%.0f", (double)v);
    }
    return s;
}

static void build(void) {
    const Summary *s = &sSum;
    char big[16], buf[96], value[24];
    f32 detail, right, base, frame;
    u32 order[PROF_ZONES], n = 0, z, c;
    sGlyphCount = sPanelCount = 0;
    if (sMode == M_OFF) {
        return;
    }
    // the rate, the frame's split, the graph
    beginBlock(16, 16);
    snprintf(big, sizeof big, "%4.1f", (double)s->fps);
    text(16, 16, rateColour(s->frameMs), 2, big);
    detail = 16 + (f32)(GLYPH_W * 2 * 5);
    text(detail, 17, C_WHITE, 1, "fps");
    snprintf(buf, sizeof buf, "%.1f ms  max %.1f", (double)s->frameMs, (double)s->frameMaxMs);
    text(detail + 24, 17, C_WHITE, 1, buf);
    snprintf(buf, sizeof buf, "cpu %.1f  wait %.1f  gpu %.1f", (double)(s->frameMs - s->waitMs), (double)s->waitMs,
             (double)s->gpuMs);
    text(detail, 29, C_GREY, 1, buf);
    right = GRAPH_X + (f32)GRAPH_W + 4;
    base = GRAPH_Y + GRAPH_H;
    text(right, base - 16.7f * PX_PER_MS - 6, C_GREEN, 1, "16.7");
    text(right, base - 33.3f * PX_PER_MS - 6, C_YELLOW, 1, "33.3");
    sCursorY = base + 2;
    endBlock();
    if (sMode != M_FULL) {
        return;
    }
    // the zones by time (exclusive: they add up to the frame)
    beginBlock(16, base + 10);
    line(C_GREY, "%-16s %6s %6s %5s %3s", "zone", "ms", "max", "calls", "%");
    for (z = 0; z < sZones; z++) {
        u32 at;
        if (s->zoneMs[z] < 0.005f) {
            continue;
        }
        at = n++;
        while (at && s->zoneMs[order[at - 1]] < s->zoneMs[z]) {
            order[at] = order[at - 1];
            at--;
        }
        order[at] = z;
    }
    frame = s->frameMs > 0 ? s->frameMs : 1;
    for (z = 0; z < n && sCursorY < 456; z++) {
        f32 ms = s->zoneMs[order[z]];
        line(ms >= frame * 0.15f ? C_YELLOW : C_WHITE, "%-16.16s %6.2f %6.2f %5s %3.0f", sZoneName[order[z]],
             (double)ms, (double)s->zoneMaxMs[order[z]], number(s->zoneCalls[order[z]], value, sizeof value),
             (double)(ms * 100 / frame));
    }
    line(C_GREY, "profiler: %.0f clock reads, %.2f ms", (double)s->reads, (double)(s->reads * s->readNs * 1e-6f));
    endBlock();
    // the counters (none at 0)
    beginBlock(352, 16);
    line(C_GREY, "%-22s %10s", "counter", "a frame");
    for (c = 0; c < sCounters && sCursorY < 468; c++) {
        if (s->counts[c] != 0) {
            line(C_WHITE, "%-22.22s %10s", sCounterName[c], number(s->counts[c], value, sizeof value));
        }
    }
    endBlock();
}

static void vertex(f32 x, f32 y, f32 z, f32 u, f32 v, u32 colour, int last) {
    pvr_vertex_t p;
    p.flags = last ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
    p.x = x;
    p.y = y;
    p.z = z;
    p.u = u;
    p.v = v;
    p.argb = colour;
    p.oargb = 0;
    pvr_prim(&p, sizeof p);
}

static void quad(f32 x0, f32 y0, f32 x1, f32 y1, f32 z, u32 colour, f32 u0, f32 v0, f32 u1, f32 v1) {
    vertex(x0, y1, z, u0, v1, colour, 0);
    vertex(x0, y0, z, u0, v0, colour, 0);
    vertex(x1, y1, z, u1, v1, colour, 0);
    vertex(x1, y0, z, u1, v0, colour, 1);
}

void profOverlayInit(void) {
    pvr_poly_cxt_t c;
    if (sInit) {
        return;
    }
    sInit = 1;
    if (!bakeAtlas()) {
        printf("PORT: profiler overlay: the BIOS font came back empty\n");
    }
    pvr_poly_cxt_txr(&c, PVR_LIST_TR_POLY, PVR_TXRFMT_ARGB4444 | PVR_TXRFMT_NONTWIDDLED, ATLAS_W, ATLAS_H, sAtlas,
                     PVR_FILTER_NONE);
    c.gen.culling = PVR_CULLING_NONE;
    c.depth.comparison = PVR_DEPTHCMP_ALWAYS;
    c.depth.write = PVR_DEPTHWRITE_DISABLE;
    c.txr.env = PVR_TXRENV_MODULATEALPHA;
    pvr_poly_compile(&sTextHdr, &c);
    pvr_poly_cxt_col(&c, PVR_LIST_TR_POLY);
    c.gen.culling = PVR_CULLING_NONE;
    c.depth.comparison = PVR_DEPTHCMP_ALWAYS;
    c.depth.write = PVR_DEPTHWRITE_DISABLE;
    pvr_poly_compile(&sRectHdr, &c);
    timing(sMode != M_OFF);
}

int profOverlayVisible(void) {
    return sInit && sMode != M_OFF;
}

void profOverlayDraw(void) {
    const f32 base = GRAPH_Y + GRAPH_H, du = (f32)GLYPH_W / ATLAS_W, dv = (f32)GLYPH_H / ATLAS_H;
    u32 i;
    if (sFresh || sDirty) {
        build();
        sFresh = sDirty = 0;
    }
    pvr_prim(&sRectHdr, sizeof sRectHdr);
    for (i = 0; i < sPanelCount; i++) {
        const Rect *r = &sPanel[i];
        quad(r->x0, r->y0, r->x1, r->y1, PANEL_Z, r->colour, 0, 0, 0, 0);
    }
    // the graph's frames, oldest first, and the 60 and 30 fps lines over them
    for (i = 0; i < HISTORY; i++) {
        const Sample *sm = &sSamples[(sNextSample + i) % HISTORY];
        f32 x = GRAPH_X + (f32)(2 * i), frame = sm->frameMs * PX_PER_MS, wait = sm->waitMs * PX_PER_MS;
        f32 top = frame < GRAPH_H ? frame : GRAPH_H, cpu = frame - wait < top ? frame - wait : top;
        if (cpu > 0) {
            quad(x, base - cpu, x + 2, base, BAR_Z, rateColour(sm->frameMs), 0, 0, 0, 0);
        }
        if (top > cpu) {
            quad(x, base - top, x + 2, base - (cpu > 0 ? cpu : 0), BAR_Z, C_WAIT, 0, 0, 0, 0);
        }
    }
    quad(GRAPH_X, base - 16.7f * PX_PER_MS, GRAPH_X + GRAPH_W, base - 16.7f * PX_PER_MS + 1, LINE_Z, 0x90ffffff, 0, 0,
         0, 0);
    quad(GRAPH_X, base - 33.3f * PX_PER_MS, GRAPH_X + GRAPH_W, base - 33.3f * PX_PER_MS + 1, LINE_Z, 0x90ffffff, 0, 0,
         0, 0);
    pvr_prim(&sTextHdr, sizeof sTextHdr);
    for (i = 0; i < sGlyphCount; i++) {
        const Glyph *g = &sGlyph[i];
        u32 k = (u32)(g->c - FIRST);
        f32 u = (f32)(k % COLUMNS) * du, v = (f32)(k / COLUMNS) * dv;
        quad(g->x, g->y, g->x + (f32)(GLYPH_W * g->scale), g->y + (f32)(GLYPH_H * g->scale), TEXT_Z, g->colour, u, v,
             u + du, v + dv);
    }
}

int profOverlayPad(int ltrig, int rtrig, int y) {
    int combo = ltrig > 200 && rtrig > 200 && y;
    if (combo && !sHeld && sInit) {
        sMode = (sMode + 1) % M_COUNT;
        sDirty = 1;
        timing(sMode != M_OFF);
    }
    sHeld = combo;
    return combo;
}
