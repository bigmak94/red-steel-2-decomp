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
    char pad00[0x30];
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
extern GRID_NeighbourTab lbl_80427AD8;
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
// NONMATCHING: 93% register allocation of the float constants and the neighbour table copy (logic verified)
extern "C" long fn_8016B1F4(GRI* g, MTH_tt_Vector3* p) {
    GRID_NeighbourTab tab = lbl_80427AD8;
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
            ix = bx + tab.v[k];
            iy = by + tab.v[k + 1];
            if (((signed char)*fn_8016B460(g, ix, iy) & 0x20) == 0) {
                p->x = g->startPos->x + (lbl_8054F0DC * g->cellSize + (float)ix) + (float)(unsigned long)(g->offX * g->scaleX);
                p->y = g->startPos->y + (lbl_8054F0DC * g->cellSize + (float)iy) + (float)(unsigned long)(g->offY * g->scaleY);
                return 1;
            }
        }
        return 0;
    }
    p->x = g->startPos->x + (lbl_8054F0DC * g->cellSize + (float)ix) + (float)(unsigned long)(g->offX * g->scaleX);
    p->y = g->startPos->y + (lbl_8054F0DC * g->cellSize + (float)iy) + (float)(unsigned long)(g->offY * g->scaleY);
    return 1;
}

// ---- 0x8016B460: flag byte of the cell (x, y)
// NONMATCHING: 24% instruction order (scaleX loaded first in the target); logic verified
extern "C" unsigned char* fn_8016B460(GRI* g, unsigned long x, unsigned long y) {
    return g->cellFlags + x + (g->scaleX * y) * g->width;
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
// ---- 0x8016C534: collects the grid flag bytes of the cells around the point a + b within radius r
// NONMATCHING: 86.5% float radius/half-cell expression schedule; 8 bytes short (logic verified)
// (out-of-grid cells read through fn_8016C154 with their world position)
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" long fn_8016C154(MTH_tt_Vector3* p);
extern "C" long fn_8016C534(GRI* g, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long* out, long cap, float r) {
    MTH_tt_Vector3 p;
    unsigned long ix = 0;
    unsigned long iy = 0;
    long count = 0;
    long n;
    unsigned long x;
    unsigned long y;
    long v;
    float half;

    fn_8016B018();
    MTH_Vec3Add(&p, a, b);
    if (fn_8016B480(g, &p, &ix, &iy) == 0) {
        if (fn_8016C154(&p) == 0) {
            return 0;
        }
        if (fn_8016B480(g, &p, &ix, &iy) == 0) {
            return 0;
        }
    }
    half = lbl_8054F0DC * g->cellSize;
    if (r > half) {
        n = (long)(r - lbl_8054F0DC * g->cellSize) + 1;
        y = iy - n;
        while (y <= iy + n) {
            x = ix - n;
            while (x <= ix + n) {
                if (x >= g->width * g->scaleX || y >= g->length * g->scaleY) {
                    p.x = g->startPos->x + (lbl_8054F0DC * g->cellSize + ((float)x + (float)(unsigned long)(g->offX * g->scaleX)));
                    p.y = g->startPos->y + (lbl_8054F0DC * g->cellSize + ((float)y + (float)(unsigned long)(g->offY * g->scaleY)));
                    p.z = a->z;
                    if (fn_8016C154(&p) == 0) {
                        v = 0x20;
                    } else {
                        v = (signed char)*fn_8016B6E0(g, x, y) & 0x3F;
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
                x++;
            }
            y++;
        }
        return count;
    }
    count = 1;
    *out = (signed char)*fn_8016B6E0(g, ix, iy) & 0x3F;
    return count;
}

// ---- 0x8016C7E8: true when the 2D distance between two points is below the z-offset gap |c - f|
extern "C" double __fabs(double);
extern "C" float f32_Sqrt__Ff(float x);
extern "C" long fn_8016C7E8(float a, float b, float c, float d, float e, float f) {
    return f32_Sqrt__Ff((a - d) * (a - d) + (b - e) * (b - e)) < (float)__fabs(c - f);
}

// ---- 0x8016D218: true when a unit at pos can be placed at grid cell (cx, cy): no blocked cell within reach
// NONMATCHING: 85% cell loop block layout; 36 bytes short (logic verified)
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" long fn_8016D218(GRI* g, MTH_tt_Vector3* pos, long unused, unsigned long cx, unsigned long cy) {
    MTH_tt_Vector3 v;
    unsigned long x;
    unsigned long y;
    long n;
    float d;

    if (pos->x > lbl_8054F0DC * g->cellSize) {
        n = (long)(pos->x - lbl_8054F0DC * g->cellSize) + 1;
        for (x = cx - n; x <= cx + n; x++) {
            for (y = cy - n; y <= cy + n; y++) {
                if (x < g->width * g->scaleX && y < g->length * g->scaleY) {
                    v.x = (float)(x - cx);
                    v.y = (float)(y - cy);
                    v.z = lbl_8054F060;
                    d = PSVECMag(&v) - lbl_8054F418 * g->cellSize;
                    if (!(d > pos->x)) {
                        signed char f = (signed char)*fn_8016B6E0(g, x, y);
                        if (f != 0 && fn_8016B59C(f) != 0) {
                            return 0;
                        }
                    }
                }
            }
        }
        return 1;
    }
    signed char f = (signed char)*fn_8016B6E0(g, cx, cy);
    if (f != 0 && fn_8016B59C(f) != 0) {
        return 0;
    }
    return 1;
}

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

// ---- 0x8016ED14: clears the capacity filters (same body as fn_8016AF30)
// NONMATCHING: 59.3% target returns a pointer and branches to the next instruction before the stores
extern "C" void fn_8016ED14() {
    GRID_CapFilter* p = &lbl_804B2FD8;
    p->count = 0;
    p->extra = 0;
}
