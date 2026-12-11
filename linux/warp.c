// Warp menu (M): pick any map and go there with the game's own map change.
// Keys come from linux/gfx/gfx_gl.c's event pump; drawing goes through a rectangle
// callback, so this file needs neither SDL nor GL. While it is open the game gets
// a neutral controller (linux/input.c).
#include "warp_maps.h" // sWarpMapNames, generated from include/enums.h

#define COUNT ((int)(sizeof(sWarpMapNames) / sizeof(sWarpMapNames[0])))
#define LINES 20

extern int pcBootMap; // linux/main.c: picked up by the main loop (code_450.c)

enum { WARP_UP, WARP_DOWN, WARP_PAGE_UP, WARP_PAGE_DOWN, WARP_GO, WARP_CLOSE };

static int sOpen;
static int sSel = 1;

int pc_warp_is_open(void) {
    return sOpen;
}

void pc_warp_toggle(void) {
    sOpen = !sOpen;
}

void pc_warp_key(int key) {
    switch (key) {
        case WARP_UP:
            sSel = (sSel + COUNT - 1) % COUNT;
            break;
        case WARP_DOWN:
            sSel = (sSel + 1) % COUNT;
            break;
        case WARP_PAGE_UP:
            sSel = sSel >= LINES ? sSel - LINES : 0;
            break;
        case WARP_PAGE_DOWN:
            sSel = sSel + LINES < COUNT ? sSel + LINES : COUNT - 1;
            break;
        case WARP_GO:
            // the --map path: once no map change is pending, start save slot 0 as the file menu does,
            // then warp. Calling the map change directly worked from anywhere, also from the menus with no
            // file loaded, which the game never does (a lighting-cache crash after warping from the main menu)
            pcBootMap = sSel;
            sOpen = 0;
            break;
        case WARP_CLOSE:
            sOpen = 0;
            break;
    }
}

// 5x7 glyphs, one byte per row, bit 4 = leftmost column.
typedef struct {
    char c;
    unsigned char rows[7];
} Glyph;

static const Glyph sFont[] = {
    { '0', { 0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E } },
    { '1', { 0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E } },
    { '2', { 0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F } },
    { '3', { 0x1F, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0E } },
    { '4', { 0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02 } },
    { '5', { 0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E } },
    { '6', { 0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E } },
    { '7', { 0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08 } },
    { '8', { 0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E } },
    { '9', { 0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C } },
    { 'A', { 0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 } },
    { 'B', { 0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E } },
    { 'C', { 0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E } },
    { 'D', { 0x1C, 0x12, 0x11, 0x11, 0x11, 0x12, 0x1C } },
    { 'E', { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F } },
    { 'F', { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10 } },
    { 'G', { 0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F } },
    { 'H', { 0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 } },
    { 'I', { 0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E } },
    { 'J', { 0x07, 0x02, 0x02, 0x02, 0x02, 0x12, 0x0C } },
    { 'K', { 0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11 } },
    { 'L', { 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F } },
    { 'M', { 0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11 } },
    { 'N', { 0x11, 0x11, 0x19, 0x15, 0x13, 0x11, 0x11 } },
    { 'O', { 0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E } },
    { 'P', { 0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10 } },
    { 'Q', { 0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D } },
    { 'R', { 0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11 } },
    { 'S', { 0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E } },
    { 'T', { 0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04 } },
    { 'U', { 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E } },
    { 'V', { 0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04 } },
    { 'W', { 0x11, 0x11, 0x11, 0x15, 0x15, 0x15, 0x0A } },
    { 'X', { 0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11 } },
    { 'Y', { 0x11, 0x11, 0x11, 0x0A, 0x04, 0x04, 0x04 } },
    { 'Z', { 0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F } },
    { '>', { 0x08, 0x04, 0x02, 0x01, 0x02, 0x04, 0x08 } },
    { '/', { 0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10 } },
    { ':', { 0x00, 0x0C, 0x0C, 0x00, 0x0C, 0x0C, 0x00 } },
    { ',', { 0x00, 0x00, 0x00, 0x00, 0x0C, 0x04, 0x08 } },
    { '-', { 0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00 } },
    { '.', { 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C } },
};

typedef void (*WarpRect)(int x, int y, int w, int h, unsigned int rgb);

static const unsigned char *glyph(char c) {
    unsigned i;

    if (c >= 'a' && c <= 'z') {
        c -= 'a' - 'A';
    }
    for (i = 0; i < sizeof(sFont) / sizeof(sFont[0]); i++) {
        if (sFont[i].c == c) {
            return sFont[i].rows;
        }
    }
    return 0; // space and anything unknown
}

// One horizontal run per lit stretch of a glyph row: few rectangles.
static void text(WarpRect rect, int x, int y, int px, const char *s, unsigned int rgb) {
    for (; *s != '\0'; s++, x += 6 * px) {
        const unsigned char *g = glyph(*s);
        int row, col;

        if (g == 0) {
            continue;
        }
        for (row = 0; row < 7; row++) {
            for (col = 0; col < 5;) {
                int start = col;

                while (col < 5 && (g[row] & (0x10 >> col))) {
                    col++;
                }
                if (col > start) {
                    rect(x + start * px, y + row * px, (col - start) * px, px, rgb);
                } else {
                    col++;
                }
            }
        }
    }
}

static void hex2(char *out, int v) {
    out[0] = "0123456789ABCDEF"[(v >> 4) & 0xF];
    out[1] = "0123456789ABCDEF"[v & 0xF];
}

// Window coordinates, origin top left.
void pc_warp_draw(WarpRect rect, int winW, int winH) {
    int px = winH >= 480 ? winH / 240 : 1;
    int lineH = 10 * px;
    int panelW = 46 * 6 * px, panelH = (LINES + 3) * lineH + 4 * px;
    int x0 = (winW - panelW) / 2, y0 = (winH - panelH) / 2;
    int first = sSel - LINES / 2, i;

    if (first > COUNT - LINES) {
        first = COUNT - LINES;
    }
    if (first < 0) {
        first = 0;
    }
    rect(x0, y0, panelW, panelH, 0x101828);
    text(rect, x0 + 4 * px, y0 + 4 * px, px, "WARP  UP/DOWN, PGUP/PGDN, ENTER, M CLOSES", 0xFFD040);
    for (i = 0; i < LINES && first + i < COUNT; i++) {
        int map = first + i, y = y0 + 4 * px + (i + 2) * lineH;
        char id[3] = { 0, 0, 0 };

        if (map == sSel) {
            rect(x0 + 2 * px, y - 2 * px, panelW - 4 * px, lineH, 0x3050A0);
        }
        char name[43];
        int n;

        for (n = 0; n < 42 && sWarpMapNames[map][n] != '\0'; n++) {
            name[n] = sWarpMapNames[map][n];
        }
        name[n] = '\0';
        hex2(id, map);
        text(rect, x0 + 4 * px, y, px, id, 0x90A0B0);
        text(rect, x0 + 4 * px + 18 * px, y, px, name, 0xFFFFFF);
    }
}
