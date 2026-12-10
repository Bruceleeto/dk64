// A basic F3DEX2 interpreter: transforms vertices on the CPU and draws
// Gouraud-shaded triangles and fill rectangles. No textures or combiner yet.
#include <stdio.h>
#include "pc.h"
#include "gfx.h"
#include <math.h>

#define G_LIGHTING_BIT 0x00200000

typedef struct {
    float x, y, z, w;
    u8 r, g, b, a;
} Vert;

static u32 sSeg[16];
static float sModel[10][4][4];
static int sModelTop;
static float sProj[4][4];
static float sMvp[4][4];
static Vert sVerts[64];
static float sVpScale[3] = { 160, 120, 511 }, sVpTrans[3] = { 160, 120, 511 };
static u32 sGeomMode;
static u32 sFillColor;
static u32 sRdpHalf1;

extern char __executable_start[], _end[];

// NULL unless the address lands in the game's memory (the binary: code, data,
// BSS and gPcRam).
static void *seg_addr(u32 a) {
    if (a < 0x10000000) {
        a = sSeg[(a >> 24) & 0xF] + (a & 0x00FFFFFF);
    }
    if (a < (u32)__executable_start || a >= (u32)_end) {
        return NULL;
    }
    return (void *)a;
}

// Mtx: 16 s16 integer halves then 16 u16 fractions, packed two per word.
static void load_mtx(float m[4][4], const u32 *w) {
    int e;

    for (e = 0; e < 16; e++) {
        int hi = !(e & 1);
        s16 ip = hi ? (s16)(w[e / 2] >> 16) : (s16)w[e / 2];
        u16 fp = hi ? (u16)(w[8 + e / 2] >> 16) : (u16)w[8 + e / 2];
        m[e / 4][e % 4] = ip + fp / 65536.0f;
    }
}

static void mul(float out[4][4], float a[4][4], float b[4][4]) {
    float t[4][4];
    int i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            t[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + a[i][3] * b[3][j];
        }
    }
    __builtin_memcpy(out, t, sizeof(t));
}

static void update_mvp(void) {
    mul(sMvp, sModel[sModelTop], sProj);
}

static void do_mtx(u32 w0, u32 w1) {
    u32 p = (w0 & 0xFF) ^ G_MTX_PUSH;
    float m[4][4];

    if (seg_addr(w1) == NULL) {
        return;
    }
    load_mtx(m, seg_addr(w1));
    if (p & G_MTX_PROJECTION) {
        if (p & G_MTX_LOAD) {
            __builtin_memcpy(sProj, m, sizeof(m));
        } else {
            mul(sProj, m, sProj);
        }
    } else {
        if ((p & G_MTX_PUSH) && sModelTop < 9) {
            __builtin_memcpy(sModel[sModelTop + 1], sModel[sModelTop], sizeof(m));
            sModelTop++;
        }
        if (p & G_MTX_LOAD) {
            __builtin_memcpy(sModel[sModelTop], m, sizeof(m));
        } else {
            mul(sModel[sModelTop], m, sModel[sModelTop]);
        }
    }
    update_mvp();
}

static void do_vtx(u32 w0, u32 w1) {
    int n = (w0 >> 12) & 0xFF;
    int v0 = ((w0 >> 1) & 0x7F) - n;
    const Vtx *src = seg_addr(w1);
    int i;

    if (src == NULL || n > 64) {
        return;
    }
    for (i = 0; i < n && v0 + i < 64 && v0 + i >= 0; i++) {
        const Vtx_t *v = &src[i].v;
        Vert *d = &sVerts[v0 + i];
        float x = v->ob[0], y = v->ob[1], z = v->ob[2];

        d->x = x * sMvp[0][0] + y * sMvp[1][0] + z * sMvp[2][0] + sMvp[3][0];
        d->y = x * sMvp[0][1] + y * sMvp[1][1] + z * sMvp[2][1] + sMvp[3][1];
        d->z = x * sMvp[0][2] + y * sMvp[1][2] + z * sMvp[2][2] + sMvp[3][2];
        d->w = x * sMvp[0][3] + y * sMvp[1][3] + z * sMvp[2][3] + sMvp[3][3];
        if (sGeomMode & G_LIGHTING_BIT) {
            // cn is a normal: a fixed light from the viewer's upper left.
            float l = 0.4f + 0.6f * fabsf(((s8)v->cn[0] * 0.3f + (s8)v->cn[1] * 0.8f + (s8)v->cn[2] * 0.5f) / 128.0f);
            d->r = d->g = d->b = (u8)(l > 1 ? 255 : l * 255);
        } else {
            d->r = v->cn[0];
            d->g = v->cn[1];
            d->b = v->cn[2];
        }
        d->a = v->cn[3];
    }
}

static void tri(int a, int b, int c) {
    GfxTriVert out[3];
    int idx[3] = { a, b, c };
    int i;

    for (i = 0; i < 3; i++) {
        const Vert *v;
        if (idx[i] >= 64) {
            return;
        }
        v = &sVerts[idx[i]];
        if (v->w <= 0.0f) {
            return; // crude near clip
        }
        out[i].x = v->x / v->w * sVpScale[0] + sVpTrans[0];
        out[i].y = -v->y / v->w * sVpScale[1] + sVpTrans[1];
        out[i].z = -v->z / v->w;
        out[i].w = 1.0f;
        out[i].u = out[i].v = 0;
        out[i].fog = 0;
        out[i].r = v->r;
        out[i].g = v->g;
        out[i].b = v->b;
        out[i].a = 255;
    }
    gfx_draw_tris(out, 3);
}

static void fill_rect(u32 w0, u32 w1) {
    GfxTriVert v[6];
    float x0 = ((w1 >> 14) & 0x3FF), y0 = ((w1 >> 2) & 0x3FF);
    float x1 = ((w0 >> 14) & 0x3FF) + 1, y1 = ((w0 >> 2) & 0x3FF) + 1;
    // 16-bit fill colour (5551), as the game draws to a 16-bit framebuffer
    u16 c = sFillColor >> 16;
    u8 r = ((c >> 11) & 0x1F) << 3, g = ((c >> 6) & 0x1F) << 3, b = ((c >> 1) & 0x1F) << 3;
    float xs[6] = { x0, x1, x1, x0, x1, x0 }, ys[6] = { y0, y0, y1, y0, y1, y1 };
    int i;

    for (i = 0; i < 6; i++) {
        v[i].x = xs[i];
        v[i].y = ys[i];
        v[i].z = 0.999f;
        v[i].w = 1;
        v[i].u = v[i].v = v[i].fog = 0;
        v[i].r = r;
        v[i].g = g;
        v[i].b = b;
        v[i].a = 255;
    }
    gfx_set_depth_test(0);
    gfx_draw_tris(v, 6);
    gfx_set_depth_test(1);
}

static int sBudget; // commands left this task: a bad list can loop forever

static void run_dl(const u32 *dl, int depth) {
    for (;;) {
        u32 w0, w1;

        if (--sBudget < 0) {
            return;
        }
        w0 = dl[0];
        w1 = dl[1];

        dl += 2;
        switch (w0 >> 24) {
            case 0x01: // G_VTX
                do_vtx(w0, w1);
                break;
            case 0x05: // G_TRI1
                tri(((w0 >> 16) & 0xFF) / 2, ((w0 >> 8) & 0xFF) / 2, (w0 & 0xFF) / 2);
                break;
            case 0x06: // G_TRI2
            case 0x07: // G_QUAD
                tri(((w0 >> 16) & 0xFF) / 2, ((w0 >> 8) & 0xFF) / 2, (w0 & 0xFF) / 2);
                tri(((w1 >> 16) & 0xFF) / 2, ((w1 >> 8) & 0xFF) / 2, (w1 & 0xFF) / 2);
                break;
            case 0x04: // G_BRANCH_Z: take it
                dl = seg_addr(sRdpHalf1);
                if (dl == NULL) {
                    return;
                }
                break;
            case 0xDA: // G_MTX
                do_mtx(w0, w1);
                break;
            case 0xD8: // G_POPMTX
                sModelTop -= w1 / 64;
                if (sModelTop < 0) {
                    sModelTop = 0;
                }
                update_mvp();
                break;
            case 0xD9: // G_GEOMETRYMODE
                sGeomMode = (sGeomMode & (w0 & 0xFFFFFF)) | w1;
                break;
            case 0xDB: // G_MOVEWORD
                if (((w0 >> 16) & 0xFF) == G_MW_SEGMENT) {
                    sSeg[((w0 & 0xFFFF) / 4) & 0xF] = w1;
                }
                break;
            case 0xDC: // G_MOVEMEM
                if ((w0 & 0xFF) == G_MV_VIEWPORT) {
                    const s16 *vp = seg_addr(w1);
                    int i;
                    for (i = 0; vp != NULL && i < 3; i++) {
                        sVpScale[i] = vp[i] / 4.0f;
                        sVpTrans[i] = vp[4 + i] / 4.0f;
                    }
                }
                break;
            case 0xDE: // G_DL
                if (seg_addr(w1) == NULL) {
                    break;
                }
                if (((w0 >> 16) & 0xFF) == G_DL_NOPUSH) {
                    dl = seg_addr(w1);
                } else if (depth < 18) {
                    run_dl(seg_addr(w1), depth + 1);
                }
                break;
            case 0xDF: // G_ENDDL
                return;
            case 0xE1: // G_RDPHALF_1
                sRdpHalf1 = w1;
                break;
            case 0xF6: // G_FILLRECT
                fill_rect(w0, w1);
                break;
            case 0xF7: // G_SETFILLCOLOR
                sFillColor = w1;
                break;
            default:
                break;
        }
    }
}

void pc_rsp_run(OSTask *task) {
    int i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            sModel[0][i][j] = sProj[i][j] = (i == j);
        }
    }
    sModelTop = 0;
    update_mvp();
    __builtin_memset(sSeg, 0, sizeof(sSeg));
    sBudget = 1 << 20;
    gfx_frame_begin();
    if (seg_addr((u32)task->t.data_ptr) != NULL) {
        run_dl((const u32 *)task->t.data_ptr, 0);
    }
    if (sBudget < 0) {
        fprintf(stderr, "rsp: display list ran over budget\n");
    }
    gfx_frame_end();
}
