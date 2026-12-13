// Converted display lists (linux/gfx/gfx_native.h): pc_texwalk's second pass, over the same model files.
//
// Each list is run through the renderer twice, from two opposite starting states (every state bit and TMEM
// byte clear, then every one set), recording what it does. Vertex loads, triangles and G_CULLDLs are kept
// as they are. The state at each load and triangle becomes a record of the bits that came out the same in
// both runs (the list decided them) over a mask; the rest the list inherits. A tile's texture becomes its
// key when both runs agree on it.
//
// Matrices (G_MTX, G_POPMTX) are kept as they are and run by the interpreter, so they stay live.
//
// A list stays with the interpreter (not converted) when it does something a replay can't: segments, lights
// or viewport (G_MOVEWORD, G_MOVEMEM), rectangles, G_BRANCH_Z, G_MODIFYVTX, a
// texture or sub-list through a segment that doesn't point into its own file (texture animations bind
// those per frame), or anything at a host address.
//
// Every converted list is replayed here from both starting states and must draw exactly what the list drew.
#include "gfx_native.h"
#include <PR/mbi.h>

void pc_fatal(const char *fmt, ...);
extern u8 gGfxTmem[4096];

int gNatCapturing;

// ---------------------------------------------------------------- recording one run

typedef struct {
    GfxState st;
    float ts[2];
} Snap;

typedef struct {
    u32 w0, w1;
} Op;

typedef struct {
    Op *op;
    u32 nOp, capOp;
    Snap *snap;
    u32 nSnap, capSnap;
} Run;

static Run sRun[4], *sCur; // 0, 1: from the clear and set states; 2, 3: the same with every section skipped
static const u8 *sFile;
static u32 sFileSize;
static const u32 *sSeg;
static const char *sReject;
static int sDirty;
static u8 sReqSeg[2];
static u32 sReqRel[2];
static u32 sSub[256], sNSub; // sub-lists the list calls, converted on their own after it
static int sObject;          // an object or actor model: its render modes were patched into segment-6 calls
static int sActor;           // an actor model (table 5): it may have optional sections
static u32 sSecOn[16], sSecOff[16]; // per segment: where a section's branch goes to draw it and to skip it
// the state commands since the last op, which become a NAT_LIVE when one loads a texture through a segment
// outside the file: where they start in the list (0: not yet), whether one is in a sub-list, and whether one did
static u32 sLiveStart;
static int sLiveBad, sLive;
// segments outside the file point at these, all clear in the first run and all set in the second, so a texture
// read through one differs between the runs and the state after it leaves it to TMEM; each starts with G_ENDDL
static u32 sDummy[2][0x4000];
// Segment 5 of an actor: the player view's highlight list (mapRenderPlayerView: gDPSetHilite1Tile, so a
// G_SETTILESIZE of the render tile, then G_ENDDL), all clear in the first run and all set in the second. A call
// to it makes its state run live, and the tile size after it is left to it.
static const u32 sSeg5[2][4] = { { 0xF2000000, 0x00000000, 0xDF000000, 0 }, { 0xF2FFFFFF, 0x00FFFFFF, 0xDF000000, 0 } };
static int sInCall; // in the segment 5 or 6 list: its commands run as part of the call

// Segment 6 while converting: six render modes as renderSetSegment6AndFog's tables have them (each a
// G_SETOTHERMODE_L of bits 3-31, then G_ENDDL), all bits clear in the first run and all set in the second, so
// the state records after a call leave the render mode to it.
static u32 sSeg6[6 * 4];

static void seg6ForRun(int ones) {
    int i;
    for (i = 0; i < 6; i++) {
        sSeg6[i * 4 + 0] = 0xE200001C;
        sSeg6[i * 4 + 1] = ones ? 0xFFFFFFF8 : 0;
        sSeg6[i * 4 + 2] = 0xDF000000;
        sSeg6[i * 4 + 3] = 0;
    }
}

// renderReplaceSegment6Commands (code_61AA0.c), which modelSlotReplaceSegment6Commands runs over both lists of
// every kind-1 object when its slot is set up: each of these render modes (D_global_asm_80748310) becomes a
// call to the same entry of segment 6
void natReplaceSegment6Commands(u32 *dl, u32 *end) {
    static const u32 modes[6] = { 0x00552078, 0x0C192078, 0x0C193078, 0x0C192038, 0x0C1849D8, 0x00552048 };
    int i;
    for (; dl < end; dl += 2) {
        for (i = 0; i < 6; i++) {
            if (dl[0] == 0xE200001C && dl[1] == modes[i]) {
                dl[0] = (u32)G_DL << 24;
                dl[1] = 0x06000000 + (u32)i * 0x10;
                break;
            }
        }
    }
}

static void *grow(void *p, u32 *cap, u32 need, u32 size) {
    if (need > *cap) {
        *cap = need * 2 + 16;
        if ((p = realloc(p, (size_t)*cap * size)) == NULL) {
            pc_fatal("out of memory");
        }
    }
    return p;
}

static void emit(u32 w0, u32 w1) {
    u32 c = w0 >> 24;
    if (sLive && c != NAT_STATE && c != NAT_LIVE && sReject == NULL) {
        sReject = "a texture through a segment (animated)"; // its load isn't just before a draw
    }
    if (c != NAT_LIVE) {
        sLiveStart = 0;
        sLiveBad = sLive = 0;
    }
    sCur->op = grow(sCur->op, &sCur->capOp, sCur->nOp + 1, sizeof(Op));
    sCur->op[sCur->nOp].w0 = w0;
    sCur->op[sCur->nOp].w1 = w1;
    sCur->nOp++;
}

static void snap(void) {
    Snap *s;
    GfxTexImage img;
    int t;
    if (!sDirty) {
        return;
    }
    sDirty = 0;
    sCur->snap = grow(sCur->snap, &sCur->capSnap, sCur->nSnap + 1, sizeof(Snap));
    s = &sCur->snap[sCur->nSnap];
    s->st = gGfx;
    for (t = 0; t < 8; t++) {
        GfxTile *tile = &s->st.tiles[t];
        tile->natKey[0] = tile->natKey[1] = 0;
        if (gfxTmemKey(&gGfx, t, &img)) {
            tile->natKey[0] = (u32)img.key;
            tile->natKey[1] = (u32)(img.key >> 32);
        }
    }
    gfxToolTexScale(s->ts);
    if (sLive) {
        u32 n = (gGfxToolCmdAddr - sLiveStart) / 8;
        if (sLiveBad || sLiveStart == 0 || n == 0 || n > NAT_LIVE_MAX || sLiveStart < (u32)sFile ||
            sLiveStart >= (u32)sFile + sFileSize) {
            if (sReject == NULL) {
                sReject = "a texture through a segment (animated)";
            }
        } else {
            emit(((u32)NAT_LIVE << 24) | n, sLiveStart - (u32)sFile);
        }
    }
    emit((u32)NAT_STATE << 24, sCur->nSnap++);
}

// an address the list reaches its own file through: segmented, and that segment must point where it did here
static int fileAddr(u32 a, const char *what) {
    u32 s = (a >> 24) & 0xF, k;
    u32 base = sSeg[s];
    if (a >= 0x10000000 || base < (u32)sFile || base >= (u32)sFile + sFileSize) {
        sReject = what;
        return 0;
    }
    for (k = 0; k < 2; k++) {
        if (sReqSeg[k] == s) {
            return 1;
        }
        if (sReqSeg[k] == 0xFF) {
            sReqSeg[k] = (u8)s;
            sReqRel[k] = base - (u32)sFile;
            return 1;
        }
    }
    sReject = "more than two segments into its file";
    return 0;
}

static void hook(u32 w0, u32 w1, int depth) {
    u8 op = w0 >> 24;
    if (sReject != NULL) {
        return;
    }
    if (depth != 0) {
        if (!sInCall) {
            sLiveBad = 1;
        } else if (op == G_ENDDL) {
            sInCall = 0;
        }
    } else if (sLiveStart == 0) {
        sLiveStart = gGfxToolCmdAddr;
    }
    if (sActor && (w0 >> 24) == 0 && w1 >= 7 && w1 < 16 && sSecOn[w1] != 0) {
        emit((u32)NAT_MARK << 24, w1);
        sDirty = 1;
        return;
    }
    if (sActor && op == G_DL && ((w0 >> 16) & 0xFF) != G_DL_NOPUSH && w1 == 0x05000000) {
        sLive = sInCall = sDirty = 1; // the highlight: the commands before the next draw run live, this call too
        return;
    }
    if (sActor && op == G_DL && ((w0 >> 16) & 0xFF) == G_DL_NOPUSH && w1 < 0x10000000 && sSecOn[(w1 >> 24) & 0xF]) {
        emit(((u32)NAT_SECTION << 24) | (w0 & 0x00FFFFFF), w1);
        sDirty = 1;
        return;
    }
    switch (op) {
    case G_NOOP:
    case G_SPNOOP:
    case G_RDPLOADSYNC:
    case G_RDPPIPESYNC:
    case G_RDPTILESYNC:
    case G_RDPFULLSYNC:
        break;
    case G_VTX:
        if (w1 >= 0x10000000) {
            sReject = "vertices at a host address";
            break;
        }
        snap();
        emit(((u32)NAT_VTX << 24) | (w0 & 0x00FFFFFF), w1);
        break;
    case G_TRI1:
        snap();
        emit(((u32)NAT_TRI << 24) | ((w0 >> 1) & 0x7F7F7F), 0);
        break;
    case G_TRI2:
    case G_QUAD:
        snap();
        emit(((u32)NAT_TRI << 24) | ((w0 >> 1) & 0x7F7F7F), 0);
        emit(((u32)NAT_TRI << 24) | ((w1 >> 1) & 0x7F7F7F), 0);
        break;
    case G_CULLDL:
        if (depth != 0) {
            // ends only its sub-list, which a flat replay can't do: the list stays with the interpreter, which
            // calls its sub-lists, and those are converted
            sReject = "a G_CULLDL in a sub-list";
            break;
        }
        emit(((u32)NAT_CULL << 24) | (w0 & 0x00FFFFFF), w1);
        break;
    case G_DL:
        if (sObject && w1 < 0x10000000 && ((w1 >> 24) & 0xF) == 6) {
            // the render mode for the object's alpha: called live, and what it sets is left to it (sSeg6)
            if (!sLive) {
                emit(((u32)NAT_CALL << 24) | (w0 & 0x00FFFFFF), w1);
            }
            sDirty = sInCall = 1;
            break;
        }
        if (fileAddr(w1, "a sub-list outside its file") && sNSub < 256) {
            sSub[sNSub++] = sSeg[(w1 >> 24) & 0xF] + (w1 & 0x00FFFFFF) - (u32)sFile;
        }
        break;
    case G_SETTIMG:
        sDirty = 1;
        if (w1 < 0x10000000) {
            u32 base = sSeg[(w1 >> 24) & 0xF];
            if (base == (u32)sDummy[0] || base == (u32)sDummy[1]) {
                sLive = 1; // loaded live, as the game points the segment
            } else {
                fileAddr(w1, "a texture through a segment (animated)");
            }
        }
        break;
    case G_ENDDL:
        if (depth == 0) {
            sDirty = 1;
            snap();
        }
        break;
    case G_GEOMETRYMODE:
    case G_SETOTHERMODE_H:
    case G_SETOTHERMODE_L:
    case G_RDPSETOTHERMODE:
    case G_TEXTURE:
    case G_SETSCISSOR:
    case G_SETPRIMDEPTH:
    case G_SETTILE:
    case G_SETTILESIZE:
    case G_LOADBLOCK:
    case G_LOADTILE:
    case G_LOADTLUT:
    case G_SETCOMBINE:
    case G_SETENVCOLOR:
    case G_SETPRIMCOLOR:
    case G_SETBLENDCOLOR:
    case G_SETFOGCOLOR:
    case G_SETFILLCOLOR:
        sDirty = 1;
        break;
    case G_BRANCH_Z:
        sReject = "G_BRANCH_Z";
        break;
    case G_MTX:
        if (!sLive) { // in a live run it runs with the rest
            emit(((u32)NAT_MTX << 24) | (w0 & 0x00FFFFFF), w1);
        }
        break;
    case G_POPMTX:
        if (!sLive) {
            emit(((u32)NAT_POPMTX << 24) | (w0 & 0x00FFFFFF), w1);
        }
        break;
    case G_MOVEWORD:
        sReject = "G_MOVEWORD";
        break;
    case G_MOVEMEM:
        sReject = "G_MOVEMEM";
        break;
    case G_MODIFYVTX:
        sReject = "G_MODIFYVTX";
        break;
    case G_TEXRECT:
    case G_TEXRECTFLIP:
    case G_FILLRECT:
        sReject = "a rectangle";
        break;
    case G_RDPHALF_1:
    case G_RDPHALF_2:
        break;
    default:
        sReject = "another command";
        break;
    }
}

// ---------------------------------------------------------------- the self-check's captures

typedef struct {
    GfxState st;
    u64 key[2];
    u32 first, count;
} CapBatch;

typedef struct {
    CapBatch *b;
    u32 nb, capB;
    GfxVtx *v;
    u32 nv, capV;
} Cap;

static Cap sCap[4], *sCapCur;

// pc_texwalk's backend, while gNatCapturing
void natCapture(const GfxState *st, const GfxVtx *v, u32 count) {
    CapBatch *c;
    GfxTexImage img;
    int i;
    sCapCur->b = grow(sCapCur->b, &sCapCur->capB, sCapCur->nb + 1, sizeof(CapBatch));
    sCapCur->v = grow(sCapCur->v, &sCapCur->capV, sCapCur->nv + count, sizeof(GfxVtx));
    c = &sCapCur->b[sCapCur->nb];
    c->st = *st;
    for (i = 0; i < 8; i++) {
        c->st.tiles[i].natKey[0] = c->st.tiles[i].natKey[1] = 0;
    }
    for (i = 0; i < 2; i++) {
        c->key[i] = st->texOn && (i == 0 || gfxUsesTile1(st)) && gfxTmemKey(st, (st->texTile + i) & 7, &img)
                        ? img.key : 0;
    }
    // a batch drawn as the last one was is the same draw (a texture load ends a batch, a replay doesn't load)
    if (sCapCur->nb != 0 && memcmp(&c[-1].st, &c->st, sizeof c->st) == 0 && c[-1].key[0] == c->key[0] &&
        c[-1].key[1] == c->key[1]) {
        memcpy(&sCapCur->v[sCapCur->nv], v, count * sizeof *v);
        gfxCanonTris(&sCapCur->v[sCapCur->nv], count);
        sCapCur->nv += count;
        c[-1].count += count;
        return;
    }
    sCapCur->nb++;
    c->first = sCapCur->nv;
    c->count = count;
    memcpy(&sCapCur->v[sCapCur->nv], v, count * sizeof *v);
    gfxCanonTris(&sCapCur->v[sCapCur->nv], count);
    sCapCur->nv += count;
}

static int capSame(const Cap *a, const Cap *b) {
    u32 i;
    if (a->nb != b->nb) {
        return 0;
    }
    for (i = 0; i < a->nb; i++) {
        const CapBatch *x = &a->b[i], *y = &b->b[i];
        if (memcmp(&x->st, &y->st, sizeof x->st) != 0 || x->key[0] != y->key[0] || x->key[1] != y->key[1] ||
            x->count != y->count || memcmp(&a->v[x->first], &b->v[y->first], x->count * sizeof(GfxVtx)) != 0) {
            return 0;
        }
    }
    return 1;
}

// ---------------------------------------------------------------- the pack being made

typedef struct {
    NatList list;
    u32 tris;
} OutList;

static struct {
    int table;
    u32 index;
    OutList *lists;
    u32 nLists, capLists;
    Op *ops;
    u32 nOps, capOps;
    NatState *states;
    u32 nStates, capStates;
} sOut;

typedef struct {
    u32 tableFile;
    u8 *block;
    u32 size;
} OutFile;

static OutFile *sFiles;
static u32 sNFiles, sCapFiles;

static struct {
    u32 lists, converted, tris, trisConverted;
    const char *why[32];
    u32 whyLists[32], whyTris[32];
    u32 nWhy;
} sStat;

static void reject(const char *why, u32 tris) {
    u32 i;
    for (i = 0; i < sStat.nWhy && strcmp(sStat.why[i], why) != 0; i++) {
    }
    if (i == sStat.nWhy && sStat.nWhy < 32) {
        sStat.why[sStat.nWhy++] = why;
    }
    if (i < 32) {
        sStat.whyLists[i]++;
        sStat.whyTris[i] += tris;
    }
}

static u32 *sDone, sNDone, sCapDone; // lists of this file already tried

// an actor's optional section through segment seg: drawn, its branch goes to on; skipped, to off (its marker)
void natSection(int seg, const void *on, const void *off) {
    sSecOn[seg] = (u32)on;
    sSecOff[seg] = (u32)off;
}

void natBeginFile(int table, u32 index, const u8 *native, u32 size) {
    sNDone = 0;
    sOut.table = table;
    sOut.index = index;
    sObject = table == 4 || table == 5;
    sActor = table == 5;
    memset(sSecOn, 0, sizeof sSecOn);
    memset(sSecOff, 0, sizeof sSecOff);
    sOut.nLists = sOut.nOps = sOut.nStates = 0;
    sFile = native;
    sFileSize = size;
}

static u32 stateIndex(const NatState *ns) {
    u32 i;
    for (i = sOut.nStates; i-- > 0;) {
        if (memcmp(&sOut.states[i], ns, sizeof *ns) == 0) {
            return i;
        }
    }
    sOut.states = grow(sOut.states, &sOut.capStates, sOut.nStates + 1, sizeof(NatState));
    sOut.states[sOut.nStates] = *ns;
    return sOut.nStates++;
}

static void startState(GfxState *st, float ts[2], int ones) {
    memset(st, ones ? 0xFF : 0, sizeof *st);
    for (int t = 0; t < 8; t++) {
        st->tiles[t].natKey[0] = st->tiles[t].natKey[1] = 0; // not RDP state: the interpreter never sets them
    }
    gfxTmemDropLoads();
    memset(gGfxTmem, ones ? 0xFF : 0, sizeof gGfxTmem);
    ts[0] = ones ? 0.5f : 1.0f;
    ts[1] = ones ? 0.25f : 1.0f;
}

// the triangles waiting to become strips, in their order
static u16 sTri[4096][3];
static u32 sNTri;
static int sTriPts;      // the waiting triangles are vertex numbers (NAT_PSTRIP), not slots
static int sSlotPt[64];  // the vertex number in each slot (-1: none this list loaded, or past NAT_POINTS)
static u32 sPtNext;

static void putOp(u32 w0, u32 w1) {
    sOut.ops = grow(sOut.ops, &sOut.capOps, sOut.nOps + 1, sizeof(Op));
    sOut.ops[sOut.nOps].w0 = w0;
    sOut.ops[sOut.nOps].w1 = w1;
    sOut.nOps++;
}

// the waiting triangles as strips, their order kept: each strip starts with the corner rotation that carries it
// furthest
static void flushStrips(void) {
    static u16 batch[NAT_PSTRIP_MAX];
    u32 i = 0, nb = 0;
    while (i < sNTri) {
        static u16 best[4096 + 2];
        u32 bestN = 0, bestEnd = i, r;
        for (r = 0; r < 3; r++) {
            static u16 st[4096 + 2];
            u32 n = 3, k = i + 1;
            st[0] = sTri[i][r];
            st[1] = sTri[i][(r + 1) % 3];
            st[2] = sTri[i][(r + 2) % 3];
            for (; k < sNTri; k++) {
                // triangle n - 2 of the strip: its first two corners, swapped when odd, are the last two
                u16 a = (n - 2) % 2 == 0 ? st[n - 2] : st[n - 1], b = (n - 2) % 2 == 0 ? st[n - 1] : st[n - 2];
                u32 q;
                int found = -1;
                for (q = 0; q < 3; q++) {
                    if (sTri[k][q] == a && sTri[k][(q + 1) % 3] == b) {
                        found = (int)q;
                    }
                }
                if (found < 0) {
                    break;
                }
                st[n++] = sTri[k][(found + 2) % 3];
            }
            if (k > bestEnd) {
                bestEnd = k;
                bestN = n;
                memcpy(best, st, n * sizeof *st);
            }
        }
        if (sTriPts) {
            if (nb + bestN > NAT_PSTRIP_MAX) {
                pc_fatal("pc_natconv: a run of strips past NAT_PSTRIP_MAX");
            }
            for (r = 0; r < bestN; r++) {
                batch[nb++] = best[r] | (r == bestN - 1 ? NAT_PEND : 0);
            }
            i = bestEnd;
            continue;
        }
        putOp(((u32)NAT_STRIP << 24) | bestN, 0);
        for (r = 0; r < bestN; r += 8) {
            u32 w[2] = { 0, 0 }, q;
            for (q = 0; q < 8 && r + q < bestN; q++) {
                w[q / 4] |= (u32)best[r + q] << (8 * (q % 4));
            }
            putOp(w[0], w[1]);
        }
        i = bestEnd;
    }
    if (nb != 0) {
        u32 r;
        putOp(((u32)NAT_PSTRIP << 24) | nb, 0);
        for (r = 0; r < nb; r += 4) {
            u32 w[2] = { 0, 0 }, q;
            for (q = 0; q < 4 && r + q < nb; q++) {
                w[q / 2] |= (u32)batch[r + q] << (16 * (q % 2));
            }
            putOp(w[0], w[1]);
        }
    }
    sNTri = 0;
}

static int countTris(const Run *r) {
    u32 i, n = 0;
    for (i = 0; i < r->nOp; i++) {
        n += (r->op[i].w0 >> 24) == NAT_TRI;
    }
    return (int)n;
}

static void natOne(u32 offset, const u32 *seg);

static void dummiesForRun(u32 *segs, const int *outside, int ones) {
    int i;
    if (sActor) {
        segs[5] = (u32)sSeg5[ones];
    }
    for (i = 0; i < 16; i++) {
        if (outside[i]) {
            segs[i] = (u32)sDummy[ones];
        }
    }
}

static void sectionsForRun(u32 *segs, int drawn) {
    int i;
    for (i = 7; i < 16; i++) {
        if (sSecOn[i] != 0) {
            segs[i] = drawn ? sSecOn[i] : sSecOff[i];
        }
    }
}

// match[i]: the op of the runs that skip every section (2, 3) that op i of the runs that draw them (0, 1) is,
// or ~0 inside a section; the two must be the same list outside them
static int alignSections(u32 *match) {
    u32 i, j = 0;
    int in = 0;
    for (i = 0; i < sRun[0].nOp; i++) {
        const Op *a = &sRun[0].op[i];
        u32 c = a->w0 >> 24;
        if (in) {
            match[i] = 0xFFFFFFFF;
            if (c == NAT_MARK && a->w1 == (u32)in) {
                in = 0;
            } else {
                continue;
            }
        }
        if (j >= sRun[2].nOp) {
            return 0;
        }
        {
            const Op *b = &sRun[2].op[j], *b1 = &sRun[3].op[j];
            if ((b->w0 >> 24) != c || b1->w0 != b->w0 || b1->w1 != b->w1 || (c != NAT_STATE && b->w1 != a->w1)) {
                return 0;
            }
        }
        match[i] = j++;
        if (c == NAT_SECTION) {
            in = (int)((a->w1 >> 24) & 0xF);
        }
    }
    return j == sRun[2].nOp;
}

void natList(u32 offset, const u32 *seg) {
    u32 sub[256], n, i;
    natOne(offset, seg);
    n = sNSub;
    memcpy(sub, sSub, n * 4);
    for (i = 0; i < n; i++) {
        natList(sub[i], seg);
    }
}

static void natOne(u32 offset, const u32 *seg) {
    u32 i, k, firstOp, firstState, tris;
    GfxState start;
    float ts[2];
    u32 host = (u32)sFile + offset;
    NatList *l;
    NatBlock blk;
    u32 lastState = 0xFFFFFFFF;
    u32 segs[16], runs, *match = NULL;
    int outside[16];
    int hasSec = 0;

    memcpy(segs, seg, sizeof segs);
    if (sObject) {
        segs[6] = (u32)sSeg6; // object lists only: renderReplaceSegment6Commands patches nothing else
    }
    if (sDummy[1][0] == 0) {
        memset(sDummy[1], 0xFF, sizeof sDummy[1]);
        sDummy[0][0] = sDummy[1][0] = (u32)G_ENDDL << 24;
        sDummy[1][1] = 0;
    }
    for (i = 0; i < 16; i++) {
        outside[i] = !(sObject && i == 6) && !(sActor && i == 5) && sSecOn[i] == 0 && (segs[i] < (u32)sFile || segs[i] >= (u32)sFile + sFileSize);
    }
    seg = segs;
    sNSub = 0;
    for (i = 0; i < sOut.nLists; i++) {
        if (sOut.lists[i].list.offset == offset) {
            return;
        }
    }
    for (i = 0; i < sNDone; i++) {
        if (sDone[i] == offset) {
            return; // tried already (not converted)
        }
    }
    sDone = grow(sDone, &sCapDone, sNDone + 1, 4);
    sDone[sNDone++] = offset;
    sSeg = seg;
    sReqSeg[0] = sReqSeg[1] = 0xFF;
    sReqRel[0] = sReqRel[1] = 0;
    sReject = NULL;
    gGfxToolCmd = hook;
    gNatCapturing = 1;
    for (i = 7; i < 16; i++) {
        hasSec |= sSecOn[i] != 0;
    }
    runs = hasSec ? 4 : 2;
    for (k = 0; k < runs; k++) {
        sCur = &sRun[k];
        sCur->nOp = sCur->nSnap = 0;
        sCapCur = &sCap[k];
        sCapCur->nb = sCapCur->nv = 0;
        sDirty = 1;
        startState(&start, ts, (int)(k & 1));
        seg6ForRun((int)(k & 1));
        sectionsForRun(segs, k < 2);
        dummiesForRun(segs, outside, (int)(k & 1));
        sLiveStart = 0;
        sLiveBad = sLive = sInCall = 0;
        gfxRunListForConvert(host, seg, &start, ts);
    }
    gGfxToolCmd = NULL;
    tris = (u32)countTris(&sRun[0]);
    sStat.lists++;
    sStat.tris += tris;
    if (sReject == NULL && (sRun[0].nOp != sRun[1].nOp || sRun[0].nSnap != sRun[1].nSnap)) {
        sReject = "runs differ";
    }
    for (i = 0; sReject == NULL && i < sRun[0].nOp; i++) {
        if (sRun[0].op[i].w0 != sRun[1].op[i].w0 || sRun[0].op[i].w1 != sRun[1].op[i].w1) {
            sReject = "runs differ";
        }
    }
    if (sReject == NULL && hasSec) {
        static u32 *sMatch, sCapMatch;
        sMatch = grow(sMatch, &sCapMatch, sRun[0].nOp + 1, 4);
        match = sMatch;
    }
    if (sReject == NULL && hasSec && (sRun[2].nOp != sRun[3].nOp || !alignSections(match))) {
        sReject = "sections differ";
    }
    if (sReject != NULL) {
        gNatCapturing = 0;
        reject(sReject, tris);
        return;
    }

    // the ops, each state merged from the two runs (four with sections: a state after a section keeps only
    // what it is whether the section was drawn or not)
    firstOp = sOut.nOps;
    firstState = sOut.nStates;
    sPtNext = 0;
    sTriPts = 1;
    for (i = 0; i < 64; i++) {
        sSlotPt[i] = -1;
    }
    for (i = 0; i < sRun[0].nOp; i++) {
        Op o = sRun[0].op[i];
        if ((o.w0 >> 24) == NAT_SECTION || (o.w0 >> 24) == NAT_MARK) {
            lastState = 0xFFFFFFFF; // a state either side of one is needed whichever way it goes
        }
        if ((o.w0 >> 24) == NAT_STATE) {
            const Snap *sn[4];
            NatState ns;
            u8 *m = (u8 *)&ns.mask, *v = (u8 *)&ns.value;
            int t, ns4 = 2, r;
            u32 j;
            sn[0] = &sRun[0].snap[o.w1];
            sn[1] = &sRun[1].snap[o.w1];
            if (hasSec && match[i] != 0xFFFFFFFF) {
                sn[2] = &sRun[2].snap[sRun[2].op[match[i]].w1];
                sn[3] = &sRun[3].snap[sRun[3].op[match[i]].w1];
                ns4 = 4;
            }
            for (j = 0; j < sizeof(GfxState); j++) {
                const u8 x = ((const u8 *)&sn[0]->st)[j];
                u8 same = 0xFF;
                for (r = 1; r < ns4; r++) {
                    same &= (u8)~(x ^ ((const u8 *)&sn[r]->st)[j]);
                }
                m[j] = same;
                v[j] = (u8)(x & same);
            }
            for (t = 0; t < 8; t++) {
                const GfxTile *ta = &sn[0]->st.tiles[t];
                int same = (ta->natKey[0] | ta->natKey[1]) != 0;
                for (r = 1; r < ns4; r++) {
                    same &= ta->natKey[0] == sn[r]->st.tiles[t].natKey[0] &&
                            ta->natKey[1] == sn[r]->st.tiles[t].natKey[1];
                }
                ns.value.tiles[t].natKey[0] = same ? ta->natKey[0] : 0;
                ns.value.tiles[t].natKey[1] = same ? ta->natKey[1] : 0;
                ns.mask.tiles[t].natKey[0] = ns.mask.tiles[t].natKey[1] = same ? 0xFFFFFFFF : 0;
            }
            const Snap *a = sn[0];
            ns.texScaleSet = 1;
            for (r = 1; r < ns4; r++) {
                ns.texScaleSet &= a->ts[0] == sn[r]->ts[0] && a->ts[1] == sn[r]->ts[1];
            }
            ns.texScale[0] = ns.texScaleSet ? a->ts[0] : 0;
            ns.texScale[1] = ns.texScaleSet ? a->ts[1] : 0;
            o.w1 = stateIndex(&ns);
            if (o.w1 == lastState) {
                continue; // the same as the last one
            }
            lastState = o.w1;
        }
        if ((o.w0 >> 24) == NAT_TRI) {
            u32 s3[3] = { (o.w0 >> 16) & 0xFF, (o.w0 >> 8) & 0xFF, o.w0 & 0xFF }, q;
            int pts = 1;
            for (q = 0; q < 3; q++) {
                pts &= s3[q] < 64 && sSlotPt[s3[q]] >= 0;
            }
            if (sNTri == 4096 || (sNTri != 0 && sTriPts && !pts)) {
                flushStrips(); // a slot no load of this list filled: slots from here, as the triangle is
            }
            if (sNTri == 0) {
                sTriPts = pts;
            }
            for (q = 0; q < 3; q++) {
                sTri[sNTri][q] = (u16)(sTriPts ? (u32)sSlotPt[s3[q]] : s3[q]);
            }
            sNTri++;
            continue;
        }
        if ((o.w0 >> 24) == NAT_VTX || (o.w0 >> 24) == NAT_MTX || (o.w0 >> 24) == NAT_POPMTX) {
            // vertex numbers outlive the slots and the matrices: strips over them run on
            if (!sTriPts) {
                flushStrips();
            }
            putOp(o.w0, o.w1);
            if ((o.w0 >> 24) == NAT_VTX) {
                u32 n = (o.w0 >> 12) & 0xFF, end = (o.w0 >> 1) & 0x7F, q;
                for (q = 0; q < n; q++) {
                    if (end - n + q < 64) {
                        sSlotPt[end - n + q] = sPtNext + q < NAT_POINTS ? (int)(sPtNext + q) : -1;
                    }
                }
                sPtNext += n;
            }
            continue;
        }
        flushStrips();
        putOp(o.w0, o.w1);
    }
    flushStrips();
    sOut.lists = grow(sOut.lists, &sOut.capLists, sOut.nLists + 1, sizeof(OutList));
    l = &sOut.lists[sOut.nLists].list;
    memset(l, 0, sizeof *l);
    l->offset = offset;
    l->op = firstOp;
    l->opCount = sOut.nOps - firstOp;
    for (k = 0; k < 2; k++) {
        l->reqSeg[k] = sReqSeg[k];
        l->reqRel[k] = sReqRel[k];
    }
    l->texAt = 0xFFFF;
    for (i = 0; i < 0xFFFF && host + i * 8 + 8 <= (u32)sFile + sFileSize; i++) {
        u32 c = ((const u32 *)host)[i * 2] >> 24;
        if (c == G_SETTIMG) {
            l->texAt = (u16)i;
            break;
        }
        if (c == G_ENDDL || (c == G_DL && ((((const u32 *)host)[i * 2] >> 16) & 0xFF) == G_DL_NOPUSH)) {
            break;
        }
    }
    l->check[0] = ((const u32 *)host)[0];
    l->check[1] = (((const u32 *)host)[0] >> 24) == G_SETTIMG ? 0 : ((const u32 *)host)[1];

    // replayed from both starting states, it must draw what the list did
    blk.listCount = 1;
    blk.listOff = 0;
    blk.opOff = (u32)((u8 *)sOut.ops - (u8 *)&blk);
    blk.stateOff = (u32)((u8 *)sOut.states - (u8 *)&blk);
    for (k = 0; k < runs; k++) {
        Cap replay = { 0 };
        sCapCur = &replay;
        startState(&start, ts, (int)(k & 1));
        seg6ForRun((int)(k & 1));
        sectionsForRun(segs, k < 2);
        dummiesForRun(segs, outside, (int)(k & 1));
        gfxNatRunForTool(&blk, l, (u32)sFile, seg, &start, ts);
        if (!capSame(&sCap[k], &replay)) {
            sReject = k >= 2 ? "self-check (sections skipped)"
                      : k    ? "self-check (from the set state)"
                             : "self-check (from the clear state)";
        }
        free(replay.b);
        free(replay.v);
    }
    gNatCapturing = 0;
    if (sReject != NULL) {
        sOut.nOps = firstOp;
        sOut.nStates = firstState;
        reject(sReject, tris);
        return;
    }
    sOut.lists[sOut.nLists].tris = tris;
    sOut.nLists++;
    sStat.converted++;
    sStat.trisConverted += tris;
}

static int byOffset(const void *a, const void *b) {
    u32 x = ((const OutList *)a)->list.offset, y = ((const OutList *)b)->list.offset;
    return x < y ? -1 : x > y;
}

void natEndFile(void) {
    NatBlock *b;
    NatList *lists;
    u32 size, i;
    if (sOut.nLists == 0) {
        return;
    }
    qsort(sOut.lists, sOut.nLists, sizeof(OutList), byOffset);
    size = sizeof(NatBlock) + sOut.nLists * sizeof(NatList) + sOut.nOps * 8 + sOut.nStates * sizeof(NatState);
    b = calloc(1, size);
    b->listCount = sOut.nLists;
    b->listOff = sizeof(NatBlock);
    b->opOff = b->listOff + sOut.nLists * sizeof(NatList);
    b->stateCount = sOut.nStates;
    b->stateOff = b->opOff + sOut.nOps * 8;
    lists = (NatList *)((u8 *)b + b->listOff);
    for (i = 0; i < sOut.nLists; i++) {
        lists[i] = sOut.lists[i].list;
    }
    memcpy((u8 *)b + b->opOff, sOut.ops, sOut.nOps * 8);
    memcpy((u8 *)b + b->stateOff, sOut.states, sOut.nStates * sizeof(NatState));
    sFiles = grow(sFiles, &sCapFiles, sNFiles + 1, sizeof(OutFile));
    sFiles[sNFiles].tableFile = (u32)sOut.table << 16 | sOut.index;
    sFiles[sNFiles].block = (u8 *)b;
    sFiles[sNFiles].size = size;
    sNFiles++;
}

void natWrite(const char *path) {
    FILE *f = fopen(path, "wb");
    u32 head[4] = { 0 }, off, i;
    memcpy(head, "DKNM", 4);
    head[1] = NAT_VERSION;
    head[2] = sizeof(GfxState);
    head[3] = sNFiles;
    if (f == NULL) {
        pc_fatal("can't write %s", path);
    }
    fwrite(head, 4, 4, f);
    off = 16 + sNFiles * 12;
    for (i = 0; i < sNFiles; i++) {
        u32 d[3] = { sFiles[i].tableFile, off, sFiles[i].size };
        fwrite(d, 4, 3, f);
        off += (sFiles[i].size + 31) & ~31u;
    }
    for (i = 0; i < sNFiles; i++) {
        static const u8 zero[32];
        fwrite(sFiles[i].block, 1, sFiles[i].size, f);
        fwrite(zero, 1, ((sFiles[i].size + 31) & ~31u) - sFiles[i].size, f);
    }
    if (fclose(f) != 0) {
        pc_fatal("can't write %s", path);
    }
    printf("pc_natconv: %u of %u lists converted (%u of %u triangles), %u files\n", sStat.converted, sStat.lists,
           sStat.trisConverted, sStat.tris, sNFiles);
    for (i = 0; i < sStat.nWhy; i++) {
        printf("  not converted: %5u lists, %7u triangles: %s\n", sStat.whyLists[i], sStat.whyTris[i], sStat.why[i]);
    }
}
