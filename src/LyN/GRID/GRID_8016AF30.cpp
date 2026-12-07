// GRID capacity filters and cell-index helpers, engine 0x8016AF30-0x8016ED30 (packet D0508, whole TU).
// The capacity filter table is lbl_804B2FD8: a count byte, up to 19 filter bytes, and a word at +0x18.
#include "LyN/lyn.h"

struct GRID_CapFilter {
    unsigned char count;         // 0x00
    unsigned char list[0x13];    // 0x01
    char pad14[4];               // 0x14
    long extra;                  // 0x18 (cleared by fn_8016AF30; mode of fn_8016B59C)
};

struct GRI {
    void* vptr;                  // 0x00
    unsigned long flags04;       // 0x04 (bit 0x2 = active grid)
    char pad08[0x20 - 0x08];
    GRI* next20;                 // 0x20 grid list link (lbl_8054DF70 = head)
    char pad24[0x30 - 0x24];
    unsigned char* cellFlags;    // 0x30 (one byte per cell, bit 0x20 = blocked)
    unsigned short width;        // 0x34
    unsigned short length;       // 0x36
    float curPosX;               // 0x38
    float curPosY;               // 0x3c
    float cellSize;              // 0x40
    char* entries;               // 0x44 (12-byte records)
    char pad48[0x54 - 0x48];
    MTH_tt_Vector3* startPos;    // 0x54
    unsigned short unitX;        // 0x58
    unsigned short unitY;        // 0x5a
    unsigned short offX;         // 0x5c
    unsigned short offY;         // 0x5e
    unsigned char scaleX;        // 0x60
    unsigned char scaleY;        // 0x61
};

extern GRID_CapFilter lbl_804B2FD8;
extern "C" void fn_800068C0(const char*, ...);       // debug print

// ---- 0x8016AF30: clears the capacity filters
extern "C" void fn_8016AF30() {
    lbl_804B2FD8.count = 0;
    lbl_804B2FD8.extra = 0;
}

// ---- 0x8016AF48: adds a capacity filter byte (ERR0001 when the table is full)
// NONMATCHING: 90% register allocation of the count reload (logic and size verified)
extern "C" void fn_8016AF48(unsigned char x) {
    unsigned char i;
    for (i = 0; i < lbl_804B2FD8.count; i++) {
        if (x == lbl_804B2FD8.list[i]) {
            return;
        }
    }
    if (lbl_804B2FD8.count < 0x13) {
        unsigned long n = lbl_804B2FD8.count;
        lbl_804B2FD8.list[n] = x;
        lbl_804B2FD8.count = n + 1;
    } else {
        fn_800068C0("[GRI]ERR0001: Capacity filters array overflow, use GRID_ResetCapacityFilters \n");
    }
}

// ---- 0x8016AFC0: removes a capacity filter byte (slot cleared, count decremented)
extern "C" void fn_8016AFC0(unsigned char x) {
    unsigned char i;
    for (i = 0; i < lbl_804B2FD8.count; i++) {
        if (x == lbl_804B2FD8.list[i]) {
            lbl_804B2FD8.list[i] = 0;
            lbl_804B2FD8.count--;
            return;
        }
    }
}

// ---- 0x8016B018: default capacity filters (0x20, 7, 4) when the table is empty
extern "C" void fn_8016B018() {
    if (lbl_804B2FD8.count == 0) {
        fn_8016AF48(0x20);
        fn_8016AF48(7);
        fn_8016AF48(4);
    }
}

// ---- 0x8016B05C: converts a position to cell indices along x and y (clamped to the grid)
extern "C" long fn_8016B05C(GRI* g, MTH_tt_Vector3* p, unsigned long* ix, unsigned long* iy) {
    long r = 1;
    MTH_tt_Vector3* s = g->startPos;
    if (p->x < s->x) {
        *ix = 0;
        r = 0;
    } else {
        unsigned long n = g->unitX * g->scaleX;
        if (p->x > g->cellSize * (float)n + s->x) {
            *ix = n - 1;
            r = 0;
        } else {
            *ix = (long)((p->x - s->x) / g->cellSize);
        }
    }
    s = g->startPos;
    if (p->y < s->y) {
        *iy = 0;
        r = 0;
    } else {
        unsigned long n = g->unitY * g->scaleY;
        if (p->y > g->cellSize * (float)n + s->y) {
            *iy = n - 1;
            r = 0;
        } else {
            *iy = (long)((p->y - s->y) / g->cellSize);
        }
    }
    return r;
}

// 8 neighbour offsets (dx, dy) as longs, copied to the stack by the callee.
struct GRID_NeighbourTab { long v[16]; };
extern GRID_NeighbourTab lbl_8044DD88;
extern "C" unsigned char* fn_8016B460(GRI* g, unsigned long x, unsigned long y);
extern double lbl_8054F058;
extern float lbl_8054F0DC;
extern float lbl_8054F060;
extern float lbl_8054F418;

// ---- 0x8016B170: offsets two cell indices by the grid origin cell and clamps them to the grid
extern "C" long fn_8016B170(GRI* g, unsigned long* ix, unsigned long* iy) {
    long r = 1;
    *ix -= g->offX * g->scaleX;
    *iy -= g->offY * g->scaleY;
    if (*ix >= g->width * g->scaleX) {
        *ix = g->width * g->scaleX - 1;
        r = 0;
    }
    if (*iy >= g->length * g->scaleY) {
        *iy = g->length * g->scaleY - 1;
        r = 0;
    }
    return r;
}

// ---- 0x8016B1F4: position to cell centre, moved to a free neighbour cell when the cell is blocked
// (the neighbour table is a local initialised array: it sits in the unit's pooled .rodata at lbl_80427AD8)
extern "C" long fn_8016B1F4(GRI* g, MTH_tt_Vector3* p) {
    long tab[16] = { -1, 0, -1, -1, 0, -1, 1, -1, 1, 0, 1, 1, 0, 1, -1, 1 };
    unsigned long ix, iy;
    unsigned long bx, by;
    long k;

    if (fn_8016B05C(g, p, &ix, &iy) == 0) {
        return 0;
    }
    if (fn_8016B170(g, &ix, &iy) == 0) {
        return 0;
    }
    if (((signed char)*fn_8016B460(g, ix, iy) & 0x20) != 0) {
        bx = ix;
        by = iy;
        for (k = 0; k < 16; k += 2) {
            ix = bx + tab[k];
            iy = by + tab[k + 1];
            if (((signed char)*fn_8016B460(g, ix, iy) & 0x20) == 0) {
                p->x = g->startPos->x + (0.5f * g->cellSize + (float)ix) + (float)(unsigned long)(g->offX * g->scaleX);
                p->y = g->startPos->y + (0.5f * g->cellSize + (float)iy) + (float)(unsigned long)(g->offY * g->scaleY);
                return 1;
            }
        }
    } else {
        p->x = g->startPos->x + (0.5f * g->cellSize + (float)ix) + (float)(unsigned long)(g->offX * g->scaleX);
        p->y = g->startPos->y + (0.5f * g->cellSize + (float)iy) + (float)(unsigned long)(g->offY * g->scaleY);
        return 1;
    }
    return 0;
}

// ---- 0x8016B460: flag byte of the cell (x, y)
// NONMATCHING: 96% register assignment of the scaleX/cellFlags loads (logic verified)
extern "C" unsigned char* fn_8016B460(GRI* g, unsigned long x, unsigned long y) {
    unsigned long t = (unsigned char)g->scaleX;
    t = t * y;
    return g->cellFlags + x + t * g->width;
}

// ---- 0x8016B480: cell indices of the position p, clamped to the grid (true when inside)
extern "C" long fn_8016B480(GRI* g, MTH_tt_Vector3* p, unsigned long* ix, unsigned long* iy) {
    if (fn_8016B05C(g, p, ix, iy) == 0) {
        return 0;
    }
    return fn_8016B170(g, ix, iy) != 0;
}

// ---- 0x8016B4DC: blend factor (1 or 2) for two cells, 1 when the second grid is missing (wall-stack lookup)
// NONMATCHING: 99.6% float constant register allocation
extern "C" long fn_8016B59C(signed char arg);
extern "C" unsigned char* fn_8016B6E0(GRI* g, long x, long y);
extern float lbl_8054F078;
extern float lbl_8054F07C;
extern float lbl_8054F8FC;
extern "C" float fn_8016B4DC(GRI* g1, unsigned long x1, unsigned long y1, GRI* g2, unsigned long x2, unsigned long y2) {
    float f31 = lbl_8054F078;
    float f30 = f31;
    if (g2 == 0) {
        return lbl_8054F8FC;
    }
    if (fn_8016B59C((signed char)*fn_8016B6E0(g1, x1, y1)) != 0) {
        f31 = lbl_8054F07C;
    }
    if (fn_8016B59C((signed char)*fn_8016B6E0(g2, x2, y2)) != 0) {
        f31 = lbl_8054F07C;
    }
    return f31 + f30;
}

// ---- 0x8016B59C: tests a cell flag byte against the capacity filters (mode 0 = match, mode 1 = reject)
// NONMATCHING: 94.8% branch layout of the mode-1 loop (logic verified)
// The ERR0009 string is in .data in the target (lbl_8044DDC8, next to the lbl_8044DD88 table), not in the unit's
// pooled .rodata: compiled with readonly_strings off so the .rodata pool offsets of fn_8016C860 stay right.
#pragma push
#pragma readonly_strings off
extern "C" long fn_8016B59C(signed char arg) {
    unsigned char i;
    long lo;

    if (lbl_804B2FD8.count == 0) {
        fn_800068C0("[GRI]ERR0009: No Stack Filter are defined. Cannot found a wall \n");
    }
    if (lbl_804B2FD8.extra == 0) {
        for (i = 0; i < lbl_804B2FD8.count; i++) {
            unsigned char f = lbl_804B2FD8.list[i];
            if ((f & 0x70) != 0 && (arg & 0x70) != 0) {
                return 1;
            }
            lo = f & 0xF;
            if (lo > 0 && (arg & 0xF) == lo) {
                return 1;
            }
        }
    } else if (lbl_804B2FD8.extra == 1) {
        for (i = 0; i < lbl_804B2FD8.count; i++) {
            unsigned char f = lbl_804B2FD8.list[i];
            if ((f & 0x70) != 0 && (arg & 0x70) != 0) {
                continue;
            }
            lo = f & 0xF;
            if (lo <= 0) {
                return 1;
            }
            if ((arg & 0xF) == lo) {
                continue;
            }
            return 1;
        }
    }
    return 0;
}

#pragma pop

// ---- 0x8016B6E0: cell flag pointer for (x, y), or a shared dummy when the cell is outside the grid
extern unsigned char lbl_8054DF68;
extern "C" unsigned long fn_8016B758(GRI* g);
extern "C" unsigned char* fn_8016B6E0(GRI* g, long x, long y) {
    if (x >= 0 && y >= 0) {
        unsigned long w = g->width * g->scaleX;
        if ((unsigned long)(x + y * w) < fn_8016B758(g)) {
            return fn_8016B460(g, x, y);
        }
    }
    return &lbl_8054DF68;
}

// ---- 0x8016B758: number of cells in the grid (width * scaleX) * (length * scaleY)
extern "C" unsigned long fn_8016B758(GRI* g) {
    return (g->width * g->scaleX) * (g->length * g->scaleY);
}
// ---- 0x8016B778: shortest way between two grids through a pair of door cells (flag bit 0x80, low nibble 2 or 4:
// the grid lying higher uses 4, the lower one 2). Collects up to 10 doors per grid and up to 10 door pairs closer
// than 3 units (squared distance < 9), runs fn_8016D3E4 for door2 -> to in g2 and from -> door1 in g1 for each pair,
// and keeps the pair with the smallest total point count; the best pair is recomputed into buf unless it was the
// last pair evaluated. Returns the point count, -1 when no pair connects. Note: the door-pair distance test uses
// g2's offX * scaleX for the y coordinate of the g2 door as well (original code).
struct GRID_Door { short x; short y; };
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, MTH_tt_Vector3* a, MTH_tt_Vector3* b);   // out = a - b
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);     // dot(v, v)
extern "C" long fn_8016D3E4(OBJ* o, GRI* g1, GRI* g2, MTH_tt_Vector3* from, MTH_tt_Vector3* to, MTH_tt_Vector3* buf,
                            signed char c1, long c2, float fa, float fb, long c3, long c4, long c5);
// NONMATCHING: 99.1% saved-register assignment of the loop counters/door pointers (logic verified block by block)
extern "C" long fn_8016B778(OBJ* o, GRI* g1, GRI* g2, MTH_tt_Vector3* from, MTH_tt_Vector3* to, MTH_tt_Vector3* buf,
                            signed char c1, long c2, float fa, float fb, long c3, long c4, long c5) {
    GRID_Door d1[10];
    GRID_Door d2[10];
    GRID_Door pairs[10];
    MTH_tt_Vector3 p;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 b;
    MTH_tt_Vector3 d;
    unsigned long ix2;
    unsigned long ix1;
    unsigned long iy2;
    unsigned long iy1;
    unsigned char k1;
    unsigned short x;
    unsigned short y;
    GRID_Door* p1;
    long r1;
    GRID_Door* pr;
    long n1;
    long n2;
    long np;
    long best;
    long bestLen;
    long last;
    long up;
    unsigned char k2;
    unsigned short k;
    unsigned long w1;
    unsigned long h1;
    unsigned long w2;
    unsigned long h2;
    GRID_Door* p2;
    long r2;

    bestLen = -1;
    last = -1;
    n1 = 0;
    n2 = 0;
    np = 0;
    best = -1;
    memset(d1, 0, sizeof(d1));
    memset(d2, 0, sizeof(d2));
    memset(pairs, 0, sizeof(pairs));
    up = g2->startPos->z > g1->startPos->z;
    if (up) {
        k2 = 4;
        k1 = 2;
    } else {
        k2 = 2;
        k1 = 4;
    }
    w1 = g1->width * g1->scaleX;
    h1 = g1->length * g1->scaleY;
    for (y = 0; y < h1; y++) {
        for (x = 0; x < w1; x++) {
            if (n1 >= 10) {
                break;
            }
            if (((signed char)*fn_8016B6E0(g1, x, y) & 0x80) != 0 && k1 == ((signed char)*fn_8016B6E0(g1, x, y) & 0xF)) {
                d1[n1].x = x;
                d1[n1].y = y;
                n1++;
            }
        }
    }
    w2 = g2->width * g2->scaleX;
    h2 = g2->length * g2->scaleY;
    for (y = 0; y < h2; y++) {
        if (n2 >= 10) {
            break;
        }
        for (x = 0; x < w2; x++) {
            if (n2 >= 10) {
                break;
            }
            if (((signed char)*fn_8016B6E0(g2, x, y) & 0x80) != 0 && k2 == ((signed char)*fn_8016B6E0(g2, x, y) & 0xF)) {
                d2[n2].x = x;
                d2[n2].y = y;
                n2++;
            }
        }
    }
    for (y = 0; y < n1; y++) {
        if (np >= 10) {
            break;
        }
        p1 = &d1[y];
        for (x = 0; x < n2; x++) {
            if (np >= 10) {
                break;
            }
            p2 = &d2[x];
            a.x = g1->startPos->x + (0.5f * g1->cellSize + ((float)p1->x + (float)(unsigned long)(g1->offX * g1->scaleX)));
            a.y = g1->startPos->y + (0.5f * g1->cellSize + ((float)p1->y + (float)(unsigned long)(g1->offY * g1->scaleY)));
            a.z = 0.0f;
            b.x = g2->startPos->x + (0.5f * g2->cellSize + ((float)p2->x + (float)(unsigned long)(g2->offX * g2->scaleX)));
            b.y = g2->startPos->y + (0.5f * g2->cellSize + ((float)p2->y + (float)(unsigned long)(g2->offX * g2->scaleX)));
            b.z = 0.0f;
            fn_80010CE0(&d, &a, &b);
            if (fn_8001B77C(&d) < 9.0f) {
                pairs[np].x = y;
                pairs[np].y = x;
                np++;
            }
        }
    }
    for (k = 0; k < np; k++) {
        pr = &pairs[k];
        p2 = &d2[pr->y];
        p.x = g2->startPos->x + (0.5f * g2->cellSize + ((float)p2->x + (float)(unsigned long)(g2->offX * g2->scaleX)));
        p.y = g2->startPos->y + (0.5f * g2->cellSize + ((float)p2->y + (float)(unsigned long)(g2->offY * g2->scaleY)));
        p.z = g2->startPos->z;
        r1 = fn_8016D3E4(o, g2, g2, &p, to, buf, c1, c2, fa, fb, c3, c4, c5);
        if (r1 == 0) {
            fn_8016B480(g2, &p, &ix1, &iy1);
            fn_8016B480(g2, to, &ix2, &iy2);
            if (ix1 != ix2 || iy1 != iy2) {
                continue;
            }
        }
        p1 = &d1[pr->x];
        p.x = g1->startPos->x + (0.5f * g1->cellSize + ((float)p1->x + (float)(unsigned long)(g1->offX * g1->scaleX)));
        p.y = g1->startPos->y + (0.5f * g1->cellSize + ((float)p1->y + (float)(unsigned long)(g1->offY * g1->scaleY)));
        p.z = g1->startPos->z;
        r2 = fn_8016D3E4(o, g1, g1, from, &p, buf + r1, c1, c2, fa - (float)r1, fb, c3 - r1, c4 - r1, c5);
        if (r2 == 0) {
            fn_8016B480(g1, from, &ix1, &iy1);
            fn_8016B480(g1, &p, &ix2, &iy2);
            if (ix1 != ix2 || iy1 != iy2) {
                continue;
            }
        }
        last = k;
        if (best == -1 || bestLen >= r1 + r2) {
            bestLen = r1 + r2;
            best = k;
        }
    }
    if (best != -1) {
        if (best == last) {
            return bestLen;
        }
        p.x = g2->startPos->x + (0.5f * g2->cellSize + ((float)d2[pairs[best].y].x + (float)(unsigned long)(g2->offX * g2->scaleX)));
        p.y = g2->startPos->y + (0.5f * g2->cellSize + ((float)d2[pairs[best].y].y + (float)(unsigned long)(g2->offY * g2->scaleY)));
        p.z = g2->startPos->z;
        r1 = fn_8016D3E4(o, g2, g2, &p, to, buf, c1, c2, fa, fb, c3, c4, c5);
        p.x = g1->startPos->x + (0.5f * g1->cellSize + ((float)d1[pairs[best].x].x + (float)(unsigned long)(g1->offX * g1->scaleX)));
        p.y = g1->startPos->y + (0.5f * g1->cellSize + ((float)d1[pairs[best].x].y + (float)(unsigned long)(g1->offY * g1->scaleY)));
        p.z = g1->startPos->z;
        return r1 + fn_8016D3E4(o, g1, g1, from, &p, buf + r1, c1, c2, fa - (float)r1, fb, c3 - r1, c4 - r1, c5);
    }
    return best;
}

// ---- 0x8016C154: grid of the list (lbl_8054DF70) whose cell range holds p: the first one found, then a nearer one
// by |p.z - start.z| (when the z gap differs by 0.01 or more), else the one whose far corner is nearest relative to
// its half-diagonal (ratio |corner - p|^2 / (0.25 * (sizeX^2 + sizeY^2))). 0 when no active grid holds p.
extern GRI* lbl_8054DF70;
extern float lbl_8054F060;                           // 0.0f
extern "C" float fn_80016250(float);                 // fabsf
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, MTH_tt_Vector3* a, MTH_tt_Vector3* b);   // out = a - b
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);     // dot(v, v)
extern "C" GRI* fn_8016C154(MTH_tt_Vector3* p) {
    GRI* g;
    GRI* best = 0;
    float bestZ = 0.0f;
    float bestRatio = 9999999.0f;
    unsigned long ix;
    unsigned long iy;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 d;

    for (g = lbl_8054DF70; g != 0; g = g->next20) {
        if ((g->flags04 & 2) == 0) continue;
        if (fn_8016B05C(g, p, &ix, &iy) == 0) continue;
        if (best == 0) {
            best = g;
            bestZ = fn_80016250(p->z - g->startPos->z);
            a.z = p->z;
            a.x = g->cellSize * (float)(unsigned long)(g->unitX * g->scaleX) + g->startPos->x;
            a.y = g->cellSize * (float)(unsigned long)(g->unitY * g->scaleY) + g->startPos->y;
            fn_80010CE0(&d, &a, p);
            bestRatio = fn_8001B77C(&d) / (
                (float)g->unitX * (g->cellSize * ((float)g->scaleX * (0.25f * ((float)g->unitX * ((float)g->scaleX * g->cellSize)))))
              + (float)g->unitY * (g->cellSize * ((float)g->scaleY * (0.25f * ((float)g->unitY * ((float)g->scaleY * g->cellSize))))));
        } else {
            float zd = fn_80016250(p->z - g->startPos->z);
            float ratio;
            a.z = p->z;
            a.x = (float)(unsigned long)g->unitX * ((float)(unsigned long)g->scaleX * g->cellSize) + g->startPos->x;
            a.y = (float)(unsigned long)g->unitY * ((float)(unsigned long)g->scaleY * g->cellSize) + g->startPos->y;
            fn_80010CE0(&d, &a, p);
            ratio = fn_8001B77C(&d) / (
                (float)g->unitX * (g->cellSize * ((float)g->scaleX * (0.25f * ((float)g->unitX * ((float)g->scaleX * g->cellSize)))))
              + g->cellSize * ((0.25f * (g->cellSize * (float)(unsigned long)(g->unitY * g->scaleY))) * (float)(unsigned long)(g->unitY * g->scaleY)));
            if (fn_80016250(bestZ - zd) < 0.01) {
                if (bestRatio > ratio) {
                    bestRatio = ratio;
                    best = g;
                    bestZ = zd;
                }
            } else if (bestZ > zd) {
                bestZ = zd;
                best = g;
                bestRatio = ratio;
            }
        }
    }
    return best;
}

// ---- 0x8016C534: collects the grid flag bytes of the cells around the point a + b within radius r
// (out-of-grid cells: the grid holding the cell's world position, from fn_8016C154, is read at the same (x, y);
// 0x20 = blocked when no grid holds it). When a + b is outside g, the grid holding it gives the start cell.
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" long fn_8016C534(GRI* g, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long* out, long cap, float r) {
    MTH_tt_Vector3 p;
    unsigned long ix = 0;
    unsigned long iy = 0;
    long n;
    unsigned long x;
    unsigned long y;
    long count = 0;
    long v;

    fn_8016B018();
    MTH_Vec3Add(&p, a, b);
    if (fn_8016B480(g, &p, &ix, &iy) == 0) {
        GRI* o = fn_8016C154(&p);
        if (o != 0) {
            if (fn_8016B480(o, &p, &ix, &iy) == 0) {
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (r > 0.5f * g->cellSize) {
        n = (long)(r - 0.5f * g->cellSize) + 1;
        for (y = iy - n; y <= iy + n; y++) {
            for (x = ix - n; x <= ix + n; x++) {
                if (x >= g->width * g->scaleX || y >= g->length * g->scaleY) {
                    GRI* o;
                    p.x = g->startPos->x + (0.5f * g->cellSize + ((float)x + (float)(unsigned long)(g->offX * g->scaleX)));
                    p.y = g->startPos->y + (0.5f * g->cellSize + ((float)y + (float)(unsigned long)(g->offY * g->scaleY)));
                    p.z = a->z;
                    o = fn_8016C154(&p);
                    if (o == 0) {
                        v = 0x20;
                    } else {
                        v = (signed char)*fn_8016B6E0(o, x, y) & 0x3F;
                    }
                } else {
                    v = (signed char)*fn_8016B6E0(g, x, y) & 0x3F;
                }
                if (count < cap) {
                    out[count] = v;
                    count++;
                } else {
                    fn_800068C0("[GRI]ERR0013: GRID_GetCapaGroup: Array is too small for the given radius \n");
                    return count;
                }
            }
        }
    } else {
        *out = (signed char)*fn_8016B6E0(g, ix, iy) & 0x3F;
        count = 1;
    }
    return count;
}

// ---- 0x8016C7E8: true when the 2D distance between two points is below the z-offset gap |c - f|
extern "C" double __fabs(double);
extern "C" float f32_Sqrt__Ff(float x);
extern "C" long fn_8016C7E8(float a, float b, float c, float d, float e, float f) {
    return f32_Sqrt__Ff((a - d) * (a - d) + (b - e) * (b - e)) < (float)__fabs(c - f);
}

// ---- 0x8016C860: GRID_ValidatePosition: pushes the disc (pos, radius) out of the blocked cells around it and writes
// the corrected position to out (0 vector when even the corrected position is blocked, or when two opposite pushes
// cannot be reconciled). Uses the inlined GRID_TwoCirclesIntersectionPoints (pooled WAR0002/WAR0003 strings).
// NONMATCHING: 96.4% saved-register assignment of the four cell-range bounds and one float temp; logic verified
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                                     // v = 0
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);          // normalize
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s); // out = in * s
extern "C" void fn_8006D598(const char* fmt, ...);                                   // warning print
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
long MTH_b_Vec3Null(const MTH_tt_Vector3* v);
extern "C" long fn_8016D218(GRI* g, float* radius, long* unused, unsigned long cx, unsigned long cy);
#pragma push
#pragma pool_data on
// GRID_TwoCirclesIntersectionPoints (inlined): the two intersection points of the circles (x1, y1, r1) and
// (x2, y2, r2); 0 when they do not intersect or one encloses the other. Note: a and b use r1 - r2, not r1^2 - r2^2.
static inline __attribute__((always_inline)) long GRID_TwoCirclesIntersectionPoints(float x1, float y1, float r1, float x2, float y2, float r2,
                                              MTH_tt_Vector3* p1, MTH_tt_Vector3* p2) {
    long res;
    long ok;
    {
        float d = f32_Sqrt__Ff((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
        if (d < r1 + r2 || d < (float)__fabs(r1 - r2)) {
            ok = 1;
        } else {
            ok = 0;
        }
    }
    if (ok == 0 || fn_8016C7E8(x1, y1, r1, x2, y2, r2) != 0) {
        res = 0;
    } else {
        float d = f32_Sqrt__Ff((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
        float a = (d * d + (r1 - r2)) / (2.0f * d);
        float b = (d * d + (r2 - r1)) / (2.0f * d);
        float px;
        float py;
        float h;
        if (a > r1) {
            fn_8006D598("[GRI]WAR0002: GRID_TwoCirclesIntersectionPoints: a cannot be > than r1\n");
        }
        if (b > r2) {
            fn_8006D598("[GRI]WAR0003: GRID_TwoCirclesIntersectionPoints: b cannot be > than r2\n");
        }
        px = x1 + a * (x2 - x1) / d;
        py = y1 + a * (y2 - y1) / d;
        h = f32_Sqrt__Ff(r1 * r1 - a * a);
        p1->x = px - h * (y2 - y1) / d;
        p1->y = py + h * (x2 - x1) / d;
        h = f32_Sqrt__Ff(r2 * r2 - b * b);
        p2->x = px + h * (y2 - y1) / d;
        p2->y = py - h * (x2 - x1) / d;
        res = 1;
    }
    return res;
}
extern "C" void fn_8016C860(GRI* g, float radius, long n, MTH_tt_Vector3* pos, MTH_tt_Vector3* out) {
    MTH_tt_Vector3 push2;
    MTH_tt_Vector3 push;
    register MTH_tt_Vector3* pd;
    register MTH_tt_Vector3* ps;
    MTH_tt_Vector3 dir;
    MTH_tt_Vector3 cc;
    MTH_tt_Vector3 d;
    MTH_tt_Vector3 up;
    MTH_tt_Vector3 axis;
    MTH_tt_Vector3 c1;
    MTH_tt_Vector3 c2;
    MTH_tt_Vector3 t1;
    MTH_tt_Vector3 t2;
    MTH_tt_Vector3 i1;
    MTH_tt_Vector3 i2;
    float r1;
    float r2;
    float dd;
    unsigned long ix;
    unsigned long iy;
    long xlo;
    long xhi;
    long ylo;
    long yhi;
    unsigned long x;
    unsigned long y;
    float dist;
    float lim;
    float k;
    long ok;
    long res;

    fn_8016B018();
    fn_8001594C(out);
    fn_8001594C(&push);
    fn_8001594C(&up);
    up.z = 1.0f;
    fn_8016B480(g, pos, &ix, &iy);
    d.x = pos->x - (g->startPos->x + (0.5f * g->cellSize + ((float)ix + (float)(unsigned long)(g->offX * g->scaleX))));
    d.y = pos->y - (g->startPos->y + (0.5f * g->cellSize + ((float)iy + (float)(unsigned long)(g->offY * g->scaleY))));
    d.z = 0.0f;
    ylo = (long)(radius - d.y + 0.5f * g->cellSize);
    yhi = (long)(radius + d.y + 0.5f * g->cellSize);
    xlo = (long)(radius - d.x + 0.5f * g->cellSize);
    xhi = (long)(radius + d.x + 0.5f * g->cellSize);
    if (ix - xlo > ix + xhi) {
        fn_8006D598("[GRI]WAR0001: GRID_ValidatePosition: Something's wrong with the indexes \n");
    }
    if (iy - ylo > iy + yhi) {
        fn_8006D598("[GRI]WAR0001: GRID_ValidatePosition: Something's wrong with the indexes \n");
    }
    ps = &push2;
    pd = &push;
    for (x = ix - xlo; x <= ix + xhi; x++) {
        for (y = iy - ylo; y <= iy + yhi; y++) {
            if (x < g->width * g->scaleX && y < g->length * g->scaleY) {
                signed char f = (signed char)*fn_8016B6E0(g, x, y);
                if (f != 0 && fn_8016B59C(f) != 0) {
                    float fx = g->startPos->x + (0.5f * g->cellSize + ((float)x + (float)(unsigned long)(g->offX * g->scaleX)));
                    float fy = g->startPos->y + (0.5f * g->cellSize + ((float)y + (float)(unsigned long)(g->offY * g->scaleY)));
                    cc.x = fx;
                    cc.y = fy;
                    cc.z = g->startPos->z;
                    fn_80010CE0(&dir, pos, &cc);
                    dir.z = 0.0f;
                    if (dir.x != 0.0f || dir.y != 0.0f) {
                        dist = PSVECMag(&dir);
                        fn_80033584(&dir, &dir);
                        fn_8001594C(&axis);
                        if (dir.y < -0.70710677f) {
                            axis.y = -1.0f;
                        } else if (dir.y < 0.70710677f) {
                            if (dir.x <= 0.0) {
                                axis.x = -1.0f;
                            } else {
                                axis.x = 1.0f;
                            }
                        } else {
                            axis.y = 1.0f;
                        }
                        k = dir.x * axis.x + dir.y * axis.y;
                        if (k < 0.70710677f) {
                            k = 0.70710677f;
                        }
                        lim = (0.5f * g->cellSize + radius) / k;
                        k = 0.70710677f * g->cellSize;
                        if (lim > radius + k) {
                            lim = radius + k;
                        }
                        if (dist > lim) {
                            dist = lim;
                        }
                        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&push2, &dir);
                        fn_80015FD4(&push2, &push2, lim - dist);
                        if (push.x == 0.0f && push.y == 0.0f) {
                            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&push, &push2);
                        } else if (MTH_f32_Vec3DotProduct(&push, &push2) < 0.0f) {
                            r1 = radius + PSVECMag(&push);
                            r2 = radius + PSVECMag(&push2);
                            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&t1, &push);
                            fn_80033584(&t1, &t1);
                            fn_80015FD4(&t1, &t1, -radius);
                            MTH_Vec3Add(&c1, pos, &t1);
                            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&t2, &push2);
                            fn_80033584(&t2, &t2);
                            fn_80015FD4(&t2, &t2, -radius);
                            MTH_Vec3Add(&c2, pos, &t2);
                            res = GRID_TwoCirclesIntersectionPoints(c1.x, c1.y, r1, c2.x, c2.y, r2, &i1, &i2);
                            if (res == 0) {
                                if (fn_8016C7E8(c1.x, c1.y, r1, c2.x, c2.y, r2) == 0) {
                                    fn_800068C0("[GRI]ERR0010: ValidatePosition: Cannot find intersections: Circles are not overlaping or are enclosed\n");
                                    fn_8001594C(out);
                                    return;
                                }
                                if (r1 < r2) {
                                    register float _b;
                                    register float _a;
                                    asm {
                                        psq_l _a, 0(ps), 0, 0
                                        psq_l _b, 8(ps), 1, 0
                                        psq_st _a, 0(pd), 0, 0
                                        psq_st _b, 8(pd), 1, 0
                                    }
                                }
                            } else {
                                i1.z = i2.z = pos->z;
                                fn_80010CE0(&push2, pos, &i1);
                                dist = PSVECMag(&push2);
                                fn_80010CE0(&push2, pos, &i2);
                                if (dist > PSVECMag(&push2)) {
                                    fn_80010CE0(&push, &i2, pos);
                                } else {
                                    fn_80010CE0(&push, &i1, pos);
                                }
                            }
                        } else if (MTH_b_Vec3Null(&push2) == 0) {
                            if (push.x <= 0.0 && push2.x <= 0.0) {
                                if (push.x > push2.x) {
                                    push.x = push2.x;
                                }
                            } else if (push.x > 0.0 && push2.x > 0.0) {
                                if (push.x < push2.x) {
                                    push.x = push2.x;
                                }
                            } else {
                                push.x += push2.x;
                            }
                            if (push.y <= 0.0 && push2.y <= 0.0) {
                                if (push.y > push2.y) {
                                    push.y = push2.y;
                                }
                            } else if (push.y > 0.0 && push2.y > 0.0) {
                                if (push.y < push2.y) {
                                    push.y = push2.y;
                                }
                            } else {
                                push.y += push2.y;
                            }
                        }
                    }
                }
            }
        }
    }
    push.z = 0.0f;
    MTH_Vec3Add(out, pos, &push);
    fn_8016B480(g, out, &ix, &iy);
    if (fn_8016D218(g, &radius, &n, ix, iy) == 0) {
        out->x = out->y = out->z = 0.0f;
    }
}

#pragma pop

// ---- 0x8016D218: true when a unit of radius *radius can stand at grid cell (cx, cy): no cell within reach (centre
// distance - 0.7071 * cellSize <= radius) has a flag byte that the capacity filters reject
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" long fn_8016D218(GRI* g, float* radius, long* unused, unsigned long cx, unsigned long cy) {
    MTH_tt_Vector3 v;
    unsigned long x;
    unsigned long y;
    long n;

    if (*radius > 0.5f * g->cellSize) {
        n = (long)(*radius - 0.5f * g->cellSize) + 1;
        for (x = cx - n; x <= cx + n; x++) {
            for (y = cy - n; y <= cy + n; y++) {
                if (x < g->width * g->scaleX && y < g->length * g->scaleY) {
                    v.x = (float)(x - cx);
                    v.y = (float)(y - cy);
                    v.z = 0.0f;
                    if (!(PSVECMag(&v) - 0.70710677f * g->cellSize > *radius)) {
                        signed char f = (signed char)*fn_8016B6E0(g, x, y);
                        if (f != 0 && fn_8016B59C(f) != 0) {
                            return 0;
                        }
                    }
                }
            }
        }
    } else {
        signed char f = (signed char)*fn_8016B6E0(g, cx, cy);
        if (f != 0 && fn_8016B59C(f) != 0) {
            return 0;
        }
    }
    return 1;
}

// ---- 0x8016D3E4: GRID_ShortestPath: A* from `from` to `to` over the cells of g1 (g2 = grid holding `to`); writes
// the path cell centres to buf (destination first, at most c4 points) and returns their count.
//  - c1 != 0 disables the direction penalties (20 * |1 - sight.dir| + 30 * |1 - dir.goal|), c2 = minimum Manhattan
//    distance below which the end cell is validated, c3 = maximum distance from the start cell, c5 = flags (0 adds
//    capacity filter 4, 4 removes it; bit 0x4 with two grids tries fn_8016B778 through door cells first),
//    fa = maximum reach of `to` from `from`, fb = unit radius (cells within reach are tested with fn_8016D218).
//  - open list lbl_804B2FF8 (2000 entries), closed list lbl_804B6E78 (8000 entries); node = 12-byte cell entry.
//  - when g1 and g2 differ and no door path exists, the other grid's path is returned when it has more points,
//    else the path in g1 is recomputed (so buf holds it) and returned.
// NONMATCHING: 99.3% saved-register assignment (the `other` grid takes r30, target r26; the rest shifts with it);
// logic verified block by block
// The direction-cost constants are 20 (sight) and 30 (goal); the end-cell search when the target cell is blocked
// checks the 8 neighbours (small radius) or a square ring at +/-(2n+1) (large radius).
struct GRID_Node {
    float cost;                  // 0x00
    short px;                    // 0x04 previous cell (-1 = start)
    short py;                    // 0x06
    signed char state;           // 0x08 (0 none, 1 closed, 2 open)
};
struct GRID_Open { GRID_Node* node; short x; short y; };
struct GRID_Closed { short x; short y; };
extern GRID_Open lbl_804B2FF8[2000];
extern GRID_Closed lbl_804B6E78[8000];
extern "C" char* fn_8016E5F8(GRI* g, long x, long y);
extern "C" long fn_802AAD7C(long v) __attribute__((const));   // abs (MSL; const: values stay in registers across it)
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
void OBJ_SightGet_C(OBJ* obj, MTH_tt_Vector3* out);
#pragma push
#pragma pool_data on
extern "C" long fn_8016D3E4(OBJ* o, GRI* g1, GRI* g2, MTH_tt_Vector3* from, MTH_tt_Vector3* to, MTH_tt_Vector3* buf,
                            signed char c1, long c2, float fa, float fb, long c3, long c4, long c5) {
    long found = 0;
    unsigned short bx = 0;
    unsigned short by = 0;
    GRI* other = 0;
    long tab[16] = { 0, -1, 1, 0, 0, 1, -1, 0, -1, -1, 1, -1, 1, 1, -1, 1 };
    long tab2[10] = { -1, 0, 0, -1, 1, 0, 0, 1, -1, 0 };
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3 lim;
    MTH_tt_Vector3 sight;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 b;
    MTH_tt_Vector3 v;
    MTH_tt_Vector3 dir;
    unsigned long cx;
    unsigned long cy;
    unsigned long ex;
    unsigned long ey;
    unsigned long sx;
    unsigned long sy;
    long d;
    long dy;
    long count;
    unsigned char flag;

    if (fn_8016B480(g1, from, &sx, &sy) == 0) {
        fn_800068C0("[GRI]ERR0002: in GRID_ShortestPath : Start pos is outside source Grid! \n");
        return 0;
    }
    fn_8016B018();
    if (c5 == 0) {
        fn_8016AF48(4);
    }
    if (c5 == 4) {
        fn_8016AFC0(4);
    }
    if (g2 != g1 && (c5 & 4) != 0) {
        long r = fn_8016B778(o, g1, g2, from, to, buf, c1, c2, fa, fb, c3, c4, c5);
        if (r != -1) {
            return r;
        }
        other = g2;
        g2 = g1;
    } else if (g2 != g1) {
        if (fn_80016250(g1->startPos->z - g2->startPos->z) < 0.5) {
            if (fn_8016B05C(g1, to, &cx, &cy) != 0) {
                g2 = g1;
            } else if (fn_8016B05C(g2, from, &cx, &cy) != 0) {
                g1 = g2;
                sx = cx;
                sy = cy;
            }
        }
    }
    OBJ_SightGet_C(o, &sight);
    MTH_Vec3Add(&tmp, &sight, from);
    fn_8016B480(g1, to, &ex, &ey);
    fn_80010CE0(&tmp, to, from);
    {
        register MTH_tt_Vector3* _d = &lim;
        register MTH_tt_Vector3* _s = to;
        register float _t;
        asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 }
    }
    if (fn_8001B77C(&tmp) > fa * fa) {
        fn_80033584(&tmp, &tmp);
        fn_80015FD4(&tmp, &tmp, fa);
        MTH_Vec3Add(&lim, &tmp, from);
        fn_8016B480(g1, &lim, &ex, &ey);
    }
    dy = fn_802AAD7C(ey - sy);
    d = fn_802AAD7C(ex - sx) + dy;
    if (ex == sx && ey == sy) {
        buf->x = g1->startPos->x + (0.5f * g1->cellSize + ((float)sx + (float)(unsigned long)(g1->offX * g1->scaleX)));
        buf->y = g1->startPos->y + (0.5f * g1->cellSize + ((float)sy + (float)(unsigned long)(g1->offY * g1->scaleY)));
        buf->z = g1->startPos->z;
        if (other != 0) {
            count = 1;
        } else {
            return 1;
        }
    } else {
        long nOpen;
        long nClosed;
        long k;
        GRID_Node* cur;
        flag = *fn_8016B6E0(g2, ex, ey);
        if (d < c2 || (fb < 0.5f * g2->cellSize && (signed char)flag != 0 && fn_8016B59C((signed char)flag) != 0) ||
            (fb >= 0.5f * g2->cellSize && fn_8016D218(g2, &fb, &c5, ex, ey) == 0)) {
            if ((fb < 0.5f * g2->cellSize && (signed char)flag != 0 && fn_8016B59C((signed char)flag) != 0) ||
                (fb >= 0.5f * g2->cellSize && fn_8016D218(g2, &fb, &c5, ex, ey) == 0)) {
                if (fb < 0.5f * g2->cellSize) {
                    unsigned long ex0 = ex;
                    unsigned long ey0 = ey;
                    for (k = 0; k < 16; k += 2) {
                        signed char f;
                        ex = ex0 + tab[k];
                        ey = ey0 + tab[k + 1];
                        f = *fn_8016B6E0(g2, ex, ey);
                        if (f == 0 || fn_8016B59C(f) == 0) {
                            break;
                        }
                    }
                } else {
                    unsigned long ex0 = ex;
                    unsigned long ey0 = ey;
                    long n = (long)(fb - 0.5f * g2->cellSize) + 1;
                    long m = n * 2 + 1;
                    long found2 = 0;
                    unsigned long x;
                    unsigned long y;
                    float best = ((float)sx - (float)ex0) * ((float)sx - (float)ex0) +
                                 ((float)sy - (float)ey0) * ((float)sy - (float)ey0);
                    x = ex0 - m;
                    for (y = ey0 - n; y <= ey0 + n; y++) {
                        if (fn_8016D218(g2, &fb, &c5, x, y) != 0 && x < g1->width * g1->scaleX &&
                            y < g1->length * g1->scaleY) {
                            float dd;
                            ex = x;
                            ey = y;
                            dd = (float)((sx - x) * (sx - x) + (sy - y) * (sy - y));
                            if (best > dd) {
                                best = dd;
                            }
                            found2 = 1;
                            break;
                        }
                    }
                    x = ex0 + m;
                    for (y = ey0 - n; y <= ey0 + n; y++) {
                        if (fn_8016D218(g2, &fb, &c5, x, y) != 0 && x < g1->width * g1->scaleX &&
                            y < g1->length * g1->scaleY &&
                            (best > (float)((sx - x) * (sx - x) + (sy - y) * (sy - y)) || found2 == 0)) {
                            ex = x;
                            found2 = 1;
                            ey = y;
                            break;
                        }
                    }
                    y = ey0 + m;
                    for (x = ex0 - n; x <= ex0 + n; x++) {
                        if (fn_8016D218(g2, &fb, &c5, x, y) != 0 && x < g1->width * g1->scaleX &&
                            y < g1->length * g1->scaleY &&
                            (best > (float)((sx - x) * (sx - x) + (sy - y) * (sy - y)) || found2 == 0)) {
                            ex = x;
                            found2 = 1;
                            ey = y;
                            break;
                        }
                    }
                    y = ey0 - m;
                    for (x = ex0 - n; x <= ex0 + n; x++) {
                        if (fn_8016D218(g2, &fb, &c5, x, y) != 0 && x < g1->width * g1->scaleX &&
                            y < g1->length * g1->scaleY &&
                            (best > (float)((sx - x) * (sx - x) + (sy - y) * (sy - y)) || found2 == 0)) {
                            ex = x;
                            found2 = 1;
                            ey = y;
                            break;
                        }
                    }
                }
            }
            if (fb < 0.5f * g2->cellSize) {
                signed char f = *fn_8016B6E0(g2, ex, ey);
                if (f != 0 && fn_8016B59C(f) != 0) {
                    return 0;
                }
            } else if (fn_8016D218(g2, &fb, &c5, ex, ey) == 0) {
                return 0;
            }
        }
        nClosed = 0;
        nOpen = 1;
        cur = (GRID_Node*)fn_8016E5F8(g1, sx, sy);
        cur->state = 2;
        cur->cost = 0.0f;
        cur->px = -1;
        cur->py = -1;
        lbl_804B2FF8[0].node = cur;
        lbl_804B2FF8[0].x = sx;
        lbl_804B2FF8[0].y = sy;
        cx = sx;
        cy = sy;
        a.x = (float)ex;
        a.y = (float)ey;
        a.z = 0.0f;
        b.x = (float)sx;
        b.y = (float)sy;
        b.z = 0.0f;
        fn_80010CE0(&dir, &a, &b);
        if (MTH_b_Vec3Null(&dir) != 0) {
            register MTH_tt_Vector3* _d = buf;
            register MTH_tt_Vector3* _s = &a;
            register float _t;
            asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 }
            return 0;
        }
        fn_80033584(&dir, &dir);
        while (nOpen != 0 && found == 0) {
            float bestCost = 3.4028235e38f;
            long bi = -1;
            long i;
            for (i = 0; i < nOpen; i++) {
                if (lbl_804B2FF8[i].node->cost < bestCost) {
                    bestCost = lbl_804B2FF8[i].node->cost;
                    bx = lbl_804B2FF8[i].x;
                    bi = i;
                    by = lbl_804B2FF8[i].y;
                }
            }
            cx = bx;
            cy = by;
            cur = (GRID_Node*)fn_8016E5F8(g1, cx, cy);
            cur->state = 1;
            if (nClosed >= 8000) {
                fn_800068C0("[GRI]ERR0011: GRID_ShortestPath : Too much elements explored \n");
                break;
            }
            nOpen--;
            lbl_804B6E78[nClosed].x = bx;
            lbl_804B6E78[nClosed].y = by;
            nClosed++;
            memcpy(&lbl_804B2FF8[bi], &lbl_804B2FF8[nOpen], 8);
            if (cx == ex && cy == ey) {
                found = 1;
            }
            for (k = 0; k < 16; k += 2) {
                unsigned long nx;
                unsigned long ny;
                GRID_Node* nn;
                float cost;
                float w;
                long g;
                nx = cx + tab[k];
                if (nx >= g1->width * g1->scaleX) {
                    continue;
                }
                if (fn_802AAD7C(nx - sx) > c3) {
                    continue;
                }
                ny = cy + tab[k + 1];
                if (ny >= g1->length * g1->scaleY) {
                    continue;
                }
                if (fn_802AAD7C(ny - sy) > c3) {
                    continue;
                }
                if (k >= 8) {
                    long j = k - 8;
                    signed char f = *fn_8016B6E0(g2, cx + tab2[j], cy + tab2[j + 1]);
                    if (f != 0 && fn_8016B59C(f) != 0) {
                        continue;
                    }
                    f = *fn_8016B6E0(g2, cx + tab2[j + 2], cy + tab2[j + 3]);
                    if (f != 0 && fn_8016B59C(f) != 0) {
                        continue;
                    }
                }
                if (fn_8016B59C(*fn_8016B6E0(g2, nx, ny)) != 0) {
                    continue;
                }
                g = fn_802AAD7C(nx - sx) + fn_802AAD7C(ny - sy);
                if (fn_8016D218(g1, &fb, &c5, nx, ny) == 0) {
                    continue;
                }
                nn = (GRID_Node*)fn_8016E5F8(g1, nx, ny);
                if (nn->state == 1) {
                    continue;
                }
                g = fn_802AAD7C(ey - ny);
                cost = (float)(fn_802AAD7C(ex - nx) + g);
                if (c1 == 0 && (nx != sx || ny != sy) && (ex != sx || ey != sy)) {
                    a.x = (float)nx;
                    a.y = (float)ny;
                    a.z = 0.0f;
                    b.x = (float)sx;
                    b.y = (float)sy;
                    b.z = 0.0f;
                    fn_80010CE0(&v, &a, &b);
                    fn_80033584(&v, &v);
                    cost = 20.0f * fn_80016250(1.0f - MTH_f32_Vec3DotProduct(&sight, &v)) + cost;
                    cost = 30.0f * fn_80016250(1.0f - MTH_f32_Vec3DotProduct(&v, &dir)) + cost;
                }
                w = fn_8016B4DC(g1, nx, ny, g1, cx, cy);
                if (nn->state == 2) {
                    if (nn->cost > cost + (cur->cost + w)) {
                        nn->cost = cost + (cur->cost + w);
                        nn->px = cx;
                        nn->py = cy;
                    }
                } else {
                    nn->state = 2;
                    nn->cost = cost + (cur->cost + w);
                    nn->px = cx;
                    nn->py = cy;
                    if (nOpen >= 2000) {
                        fn_800068C0("[GRI]ERR0012: GRID_ShortestPath : Too much elements reached \n");
                        goto done;
                    }
                    lbl_804B2FF8[nOpen].node = nn;
                    lbl_804B2FF8[nOpen].x = nx;
                    lbl_804B2FF8[nOpen].y = ny;
                    nOpen++;
                }
            }
        }
    done:
        for (k = 0; k < nClosed; k++) {
            ((GRID_Node*)fn_8016E5F8(g1, lbl_804B6E78[k].x, lbl_804B6E78[k].y))->state = 0;
        }
        for (k = 0; k < nOpen; k++) {
            ((GRID_Node*)fn_8016E5F8(g1, lbl_804B2FF8[k].x, lbl_804B2FF8[k].y))->state = 0;
        }
        if (found != 0) {
            long len = 0;
            cx = ex;
            cy = ey;
            while (cx != -1) {
                GRID_Node* n = (GRID_Node*)fn_8016E5F8(g1, cx, cy);
                cx = n->px;
                len++;
                cy = n->py;
            }
            count = 0;
            cx = ex;
            cy = ey;
            while (cx != -1) {
                GRID_Node* n;
                if (len <= c4) {
                    buf[count].x = g1->startPos->x + (0.5f * g1->cellSize + ((float)cx + (float)(unsigned long)(g1->offX * g1->scaleX)));
                    buf[count].y = g1->startPos->y + (0.5f * g1->cellSize + ((float)cy + (float)(unsigned long)(g1->offY * g1->scaleY)));
                    buf[count].z = g1->startPos->z;
                    count++;
                } else {
                    len--;
                }
                n = (GRID_Node*)fn_8016E5F8(g1, cx, cy);
                cx = n->px;
                cy = n->py;
            }
        } else {
            count = 0;
        }
    }
    if (other != 0) {
        long r = fn_8016D3E4(o, other, other, from, to, buf, c1, c2, fa, fb, c3, c4, c5);
        if (r > count) {
            return r;
        }
        return fn_8016D3E4(o, g1, g1, from, to, buf, c1, c2, fa, fb, c3, c4, c5);
    }
    return count;
}

#pragma pop

// ---- 0x8016E5F8: pointer to the 12-byte entry of cell (x, y), or the grid base entry when outside
extern "C" char* fn_8016E5F8(GRI* g, long x, long y) {
    if (x >= 0 && y >= 0) {
        unsigned long w = g->width * g->scaleX;
        if ((unsigned long)(x + y * w) < fn_8016B758(g)) {
            return g->entries + (x + (y * (g->width * g->scaleX))) * 12;
        }
    }
    return g->entries;
}

// ---- 0x8016E680: checks a list of points from last to first (each with its 8 neighbours) against the grid;
// NONMATCHING: 97.5% register allocation (logic verified)
// returns 0 when all are free, otherwise (index of the failing point + 1)
extern "C" long fn_8016E680(GRI* g1, GRI* g2, MTH_tt_Vector3* pts, long n) {
    GRI* sel = g1;
    long i;
    long k;
    unsigned long ix;
    unsigned long iy;
    unsigned long cx;
    unsigned long cy;

    if (g1 != g2) {
        sel = g2;
    }
    for (i = n - 1; i >= 0; i--) {
        if (fn_8016B05C(g2, &pts[i], &ix, &iy) == 0) {
            return i + 1;
        }
        for (k = 0; k < 16; k += 2) {
            cx = ix + lbl_8044DD88.v[k];
            cy = iy + lbl_8044DD88.v[k + 1];
            if (fn_8016B170(g2, &cx, &cy) == 0) {
                return i + 1;
            }
            signed char f = (signed char)*fn_8016B460(g2, cx, cy);
            if (f != 0 && fn_8016B59C(f) != 0 && g2 == sel) {
                return i + 1;
            }
        }
    }
    return 0;
}

// ---- 0x8016E7A0: moves the grid's current cell to the cell of (x, y), clamped to the grid, and updates its position
// NONMATCHING: 98.4% float position expression schedule (logic verified)
extern "C" void fn_8016F1FC(GRI* g, long x, long y);
extern "C" void fn_8016F194(GRI* g);
extern "C" void fn_8016E7A0(GRI* g, long x, long y) {
    long px = x / g->scaleX - (g->width >> 1);
    long py;

    if (px < 0) {
        px = 0;
    } else if (px >= g->unitX) {
        px = g->unitX - 1;
    }
    py = y / g->scaleY - (g->length >> 1);
    if (py < 0) {
        py = 0;
    } else if (py >= g->unitY) {
        py = g->unitY - 1;
    }
    if (px != g->offX || py != g->offY) {
        fn_8016F1FC(g, px, py);
        g->offX = (unsigned short)px;
        g->offY = (unsigned short)py;
        fn_8016F194(g);
        g->curPosX = g->startPos->x + (float)(unsigned long)(g->offX * g->scaleX);
        g->curPosY = g->startPos->y + (float)(unsigned long)(g->offY * g->scaleY);
    }
}

// ---- 0x8016E8D4: sweeps the cells beside a step from p along dir (the minor axis gets the two side cells, the major
// axis the diagonal cells); returns 1 when blocked cells lie on both sides, 0 otherwise.
// NONMATCHING: 98.5% register order of the two side counters (logic verified block by block)
extern "C" long fn_8016FADC(GRI* g, MTH_tt_Vector3* p);     // low 6 cell bits at p, 0 outside
#define GRID_BLK(xe, ye) ((q.x = (xe)), (q.y = (ye)), (fn_8016FADC(g, &q) & 0x20) != 0)
extern "C" long fn_8016E8D4(GRI* g, MTH_tt_Vector3* p, MTH_tt_Vector3* dir) {
    long sideA = 0;
    long sideB = 0;
    MTH_tt_Vector3 q;

    fn_8016B018();
    if (fn_80016250(dir->y) > fn_80016250(dir->x)) {
        if (GRID_BLK(p->x - g->cellSize, p->y)) {
            sideA = 1;
        }
        if (GRID_BLK(p->x + g->cellSize, p->y)) {
            sideB = 1;
        }
        if (sideA != 0 && sideB != 0) {
            return 1;
        }
        if (dir->y > lbl_8054F060) {
            if (GRID_BLK(p->x - g->cellSize, p->y + g->cellSize)) {
                sideA += 1;
            }
            if (sideA != 0 && sideB != 0) {
                return 1;
            }
            if (GRID_BLK(p->x + g->cellSize, p->y + g->cellSize)) {
                sideB += 1;
            }
            if (sideA != 0 && sideB != 0) {
                return 1;
            }
        }
        if (dir->y < lbl_8054F060) {
            if (GRID_BLK(p->x - g->cellSize, p->y - g->cellSize)) {
                sideA += 1;
            }
            if (sideA != 0 && sideB != 0) {
                return 1;
            }
            if (GRID_BLK(p->x + g->cellSize, p->y - g->cellSize)) {
                sideB += 1;
            }
            if (sideA != 0 && sideB != 0) {
                return 1;
            }
        }
        return 0;
    }
    if (GRID_BLK(p->x, p->y + g->cellSize)) {
        sideA = 1;
    }
    if (GRID_BLK(p->x, p->y - g->cellSize)) {
        sideB = 1;
    }
    if (sideA != 0 && sideB != 0) {
        return 1;
    }
    if (dir->x > lbl_8054F060) {
        if (GRID_BLK(p->x + g->cellSize, p->y + g->cellSize)) {
            sideA += 1;
        }
        if (sideA != 0 && sideB != 0) {
            return 1;
        }
        if (GRID_BLK(p->x + g->cellSize, p->y - g->cellSize)) {
            sideB += 1;
        }
        if (sideA != 0 && sideB != 0) {
            return 1;
        }
    }
    if (dir->x < lbl_8054F060) {
        if (GRID_BLK(p->x - g->cellSize, p->y + g->cellSize)) {
            sideA += 1;
        }
        if (sideA != 0 && sideB != 0) {
            return 1;
        }
        if (GRID_BLK(p->x - g->cellSize, p->y - g->cellSize)) {
            sideB += 1;
        }
        if (sideA != 0 && sideB != 0) {
            return 1;
        }
    }
    return 0;
}

// ---- 0x8016ED14: the unit's static initializer (in .ctors, no callers) merged by dtk with the weak inline
// constructor of the capacity-filter object at 0x8016ED20: `lis/addi r3,&lbl_804B2FD8; b ctor; ctor: count = 0;
// extra = 0`. Source form: `GRID_CapFilter lbl_804B2FD8;` defined in this unit with an inline constructor (the
// sinit would be named after this file and only scores once tools/sinit_map.json maps it). Kept as the plain body.
// NONMATCHING: 59.3% sinit + merged inline ctor (needs a symbol split at 0x8016ED20); logic identical
extern "C" void fn_8016ED14() {
    GRID_CapFilter* p = &lbl_804B2FD8;
    p->count = 0;
    p->extra = 0;
}
