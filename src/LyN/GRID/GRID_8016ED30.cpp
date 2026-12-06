// GRID cell-grid object: intrusive list, constructor, table setup, reset and destructor, engine 0x8016ED30-0x80170464
// (packet D0518). Object layout from the asm: 0x20 list link, 0x24 long per cell, 0x28 pointer per cell, 0x2C cell
// byte stream, 0x30 cell flag bytes, 0x34/0x36 width/length, 0x44 12-byte entries, 0x48 start vector (0x54 points
// to it), 0x58/0x5A unit counts, 0x5C/0x5E offsets, 0x60/0x61 scale, 0x62 flag byte.
#include "LyN/lyn.h"

struct GRI {
    void* vptr;                      // 0x00
    unsigned long flags04;           // 0x04
    unsigned short n08;              // 0x08
    unsigned short id0A;             // 0x0A
    char pad0c[0x18 - 0x0C];
    unsigned long owner18;           // 0x18 (pointer to the owning object, see fn_8016F8C8)
    char pad1c[0x20 - 0x1C];
    GRI* next20;                     // 0x20 grid list link
    unsigned long* f24;              // 0x24
    void** f28;                      // 0x28
    unsigned char* f2c;              // 0x2C
    unsigned char* f30;              // 0x30
    unsigned short width;            // 0x34
    unsigned short length;           // 0x36
    float curPosX;                   // 0x38
    float curPosY;                   // 0x3C
    float cellSize;                  // 0x40
    char* entries;                   // 0x44 (12-byte records)
    MTH_tt_Vector3 start48;          // 0x48
    MTH_tt_Vector3* startPos;        // 0x54
    unsigned short unitX;            // 0x58
    unsigned short unitY;            // 0x5A
    unsigned short offX;             // 0x5C
    unsigned short offY;             // 0x5E
    unsigned char scaleX;            // 0x60
    unsigned char scaleY;            // 0x61
    unsigned char b62;               // 0x62
};

// Owner object reached through GRI::owner18.
struct GRI_Owner {
    char* base;                      // 0x00
    char pad04[0x18 - 0x04];
    unsigned long flags18;           // 0x18
};

extern GRI* lbl_8054DF70;            // head of the grid list
extern char lbl_8044DE10[0xF8];      // GRI vtable
extern char lbl_804A807C[0x480];     // engine heap
extern float lbl_8054F060;           // 0.0f
extern float lbl_8054F078;           // 1.0f
extern float lbl_8054F0DC;           // 0.5f
extern float lbl_8054F07C;           // 2.0f

extern "C" void fn_80120F20(void*);                              // MDF base constructor
extern "C" void fn_80120F5C(void*, unsigned long, unsigned long); // MDF base destructor
extern "C" void* fn_8001CBD8(char* heap, unsigned long size);    // heap allocation
extern "C" void fn_800403C4(char* heap, void* p);                // heap free
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_80031E0C(void*);
extern "C" void fn_801109FC(void*, long, long);
extern "C" unsigned long fn_8016B758(GRI* g);                    // cell count helper (used as allocation size)
extern "C" long fn_8016EF64(GRI* g);                             // unitX*scaleX * unitY*scaleY
extern "C" long fn_8016F5A8(GRI* g);
extern "C" void fn_8016F194(GRI* g);
extern "C" void fn_8016EF84(GRI* g, long i, long j);
extern "C" long fn_8016B05C(GRI* g, MTH_tt_Vector3* p, unsigned long* ix, unsigned long* iy);
extern "C" long fn_8016B170(GRI* g, unsigned long* ix, unsigned long* iy);
extern "C" unsigned char* fn_8016B460(GRI* g, unsigned long x, unsigned long y);
extern "C" void fn_8016B018();
extern "C" long fn_8016FB5C(GRI* g, MTH_tt_Vector3* p, MTH_tt_Vector3* out, float r);

// ---- 0x8016ED30: appends g to the end of the grid list
extern "C" void fn_8016ED30(GRI* g) {
    g->next20 = 0;
    if (lbl_8054DF70 == 0) {
        lbl_8054DF70 = g;
        return;
    }
    GRI* p = lbl_8054DF70;
    while (p->next20 != 0) {
        p = p->next20;
    }
    p->next20 = g;
}

// ---- 0x8016ED68: unlinks g from the grid list
// NONMATCHING: 93% loop layout of the list unlink (logic verified)
extern "C" void fn_8016ED68(GRI* g) {
    GRI* p = lbl_8054DF70;
    if (p == g) {
        lbl_8054DF70 = 0;
        p = 0;
    }
    while (p->next20 != 0) {
        if (p->next20 == g) {
            p->next20 = g->next20;
            return;
        }
        p = p->next20;
    }
}

// ---- 0x8016EDA8: constructor (MDF base, vtable, list link, default fields)
// NONMATCHING: 87% store order and float constant register allocation (logic verified)
extern "C" void fn_8016EDA8(GRI* g) {
    fn_80120F20(g);
    g->vptr = lbl_8044DE10;
    fn_8016ED30(g);
    g->id0A = 0x2C;
    g->n08 = 1;
    g->startPos = &g->start48;
    g->scaleX = 0x19;
    g->scaleY = 0x19;
    float one = lbl_8054F078;
    float zero = lbl_8054F060;
    g->start48.z = zero;
    g->start48.y = zero;
    g->start48.x = zero;
    g->curPosX = zero;
    g->curPosY = zero;
    g->cellSize = one;
    g->offY = 0;
    g->offX = 0;
    g->unitX = 0;
    g->width = 0;
    g->unitY = 0;
    g->length = 0;
    g->b62 = 1;
    g->f24 = 0;
    g->f28 = 0;
    g->f2c = 0;
    g->f30 = 0;
    g->entries = 0;
}

// ---- 0x8016EE64: allocates the cell tables for a 1x1 grid and rebuilds the streams
// NONMATCHING: 94% first allocation size folded to 4 in the target, register use (logic verified)
extern "C" void fn_8016EE64(GRI* g) {
    unsigned long one = 1;
    g->unitX = one;
    g->width = one;
    g->unitY = one;
    g->length = one;
    g->f24 = (unsigned long*)fn_8001CBD8(lbl_804A807C, (one * one) << 2);
    memset(g->f24, 0, (unsigned long)(g->unitX * g->unitY) << 2);
    g->f28 = (void**)fn_8001CBD8(lbl_804A807C, (unsigned long)(g->unitX * g->unitY) << 2);
    memset(g->f28, 0, (unsigned long)(g->unitX * g->unitY) << 2);
    unsigned long n = fn_8016B758(g);
    g->f30 = (unsigned char*)fn_8001CBD8(lbl_804A807C, n);
    memset(g->f30, 0, n);
    g->entries = (char*)fn_8001CBD8(lbl_804A807C, fn_8016B758(g) * 12);
    g->f2c = (unsigned char*)fn_8001CBD8(lbl_804A807C, (unsigned long)fn_8016EF64(g) << 1);
    fn_8016F5A8(g);
}

// ---- 0x8016EF64: cell count = unitX*scaleX * unitY*scaleY
extern "C" long fn_8016EF64(GRI* g) {
    long a = g->unitX * g->scaleX;
    long b = g->unitY * g->scaleY;
    return a * b;
}

// ---- 0x8016EF84: writes the run-length cell stream of cell (i, j) into the scaled cell bytes (f30)
// NONMATCHING: 89% register allocation and block order of the run decode (logic verified)
extern "C" void fn_8016EF84(GRI* g, long i, long j) {
    long xx = g->offX + i;
    if (xx >= g->width) {
        return;
    }
    long yy = g->offY + j;
    if (yy >= g->length) {
        return;
    }
    long sx = g->scaleX;
    long sy = g->scaleY;
    long idx = xx + g->width * yy;
    unsigned char* dst = g->f30 + i * sx + (j * sy) * (g->width * sx);
    long stride = sx * (g->width - 1);
    unsigned char* p = (unsigned char*)g->f28[idx];
    if (p == 0) {
        long off = (long)g->f24[idx];
        if (off == -1) {
            p = 0;
        } else {
            p = g->f2c + off;
        }
    }
    long colStart = i * sx * sx;
    long colEnd = colStart + sx;
    long row = j * sy * sy;
    long rowEnd = row + sy;
    if (p != 0) {
        p += 4;
    }
    long cur = colStart;
    long run = 0;
    unsigned char val = 0;
    while (row != rowEnd) {
        if (run == 0) {
            if (p == 0) {
                val = 0;
                run = g->scaleX * g->scaleY;
            } else {
                unsigned char b = p[0];
                if ((signed char)(b & 0xFFFFFFC0) != 0) {
                    if ((signed char)(b & 0xFFFFFFC0) == -64) {
                        val = p[1];
                        run = ((signed char)b) & 0x3F;
                        p += 2;
                    } else if ((signed char)(b & 0xFFFFFFC0) == -128) {
                        run = (unsigned char)(signed char)p[1];
                        val = p[2];
                        p += 3;
                    } else if ((signed char)(b & 0xFFFFFFC0) == 64) {
                        signed char b2 = p[2];
                        signed char b1 = p[1];
                        val = p[3];
                        p += 4;
                        run = (unsigned short)(b1 + (b2 << 8));
                    }
                } else {
                    val = b;
                    p += 1;
                    run = 1;
                }
            }
        }
        long avail = colEnd - cur;
        long cnt = run;
        if (avail < run) {
            cnt = avail;
        }
        if (((signed char)val & 0xFFFFFF7F) != 0) {
            memset(dst, ((signed char)val) | 0x80, cnt);
        } else {
            memset(dst, 0, cnt);
        }
        run -= cnt;
        dst += cnt;
        cur += cnt;
        if (run != 0 || cur == colEnd) {
            cur = colStart;
            dst += stride;
            row++;
        }
    }
}

// ---- 0x8016F194: runs the per-cell pass over the width x length grid
extern "C" void fn_8016F194(GRI* g) {
    for (long i = 0; i < g->width; i++) {
        for (long j = 0; j < g->length; j++) {
            fn_8016EF84(g, i, j);
        }
    }
}

// ---- 0x8016F1FC: rebuilds the cell stream of every grid cell inside the rectangle (x, y, width, length)
// NONMATCHING: 90% index arithmetic and frame size (logic verified)
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" long fn_8016F6A0(GRI* g, long x, long y, unsigned char* buf, long a, long b);
extern "C" void fn_8016F1FC(GRI* g, long x, long y) {
    unsigned char* buf = (unsigned char*)fn_8001CBD8(lbl_804A807C, g->scaleX * g->scaleY + 4);
    for (long i = 0; i < g->width; i++) {
        if (g->offX + i < g->unitX) {
            for (long j = 0; j < g->length; j++) {
                if (g->offY + j >= g->unitY) {
                    break;
                }
                long xx = g->offX + i;
                long yy = g->offY + j;
                long n = 0;
                if (xx >= x && yy >= y && xx < x + g->width && yy < y + g->length) {
                    n = fn_8016F6A0(g, i * g->scaleX, j * g->scaleY, buf, -1, 0x80);
                }
                long idx = xx + g->unitX * yy;
                if (n != 0) {
                    void* old = g->f28[idx];
                    if (old == 0 || (unsigned long)n != *(unsigned long*)old) {
                        if (old != 0) {
                            fn_800403C4(lbl_804A807C, old);
                        }
                        g->f28[idx] = fn_8001CBD8(lbl_804A807C, n);
                    }
                    memcpy(g->f28[idx], buf, n);
                } else if (g->f28[idx] != 0) {
                    fn_800403C4(lbl_804A807C, g->f28[idx]);
                    g->f28[idx] = 0;
                }
            }
        }
    }
    fn_800403C4(lbl_804A807C, buf);
}

// ---- 0x8016F3C0: creates (or initialises the given) grid object and stores the owner in +0x18
// NONMATCHING: 90% allocation and constructor call register allocation (logic verified)
extern "C" GRI* fn_8016F3C0(unsigned long owner, GRI* g) {
    if (g == 0) {
        g = (GRI*)fn_8001CBD8(lbl_804A807C, 0x68);
        if (g != 0) {
            fn_8016EDA8(g);
        }
    }
    fn_8016EE64(g);
    g->owner18 = owner;
    return g;
}

// ---- 0x8016F42C: destructor body (optionally deleting, arg 2 nonzero); arg 3 nonzero skips everything
// NONMATCHING: 97% register allocation (logic verified)
extern "C" void fn_8016F42C(GRI* g, unsigned long del, long skipBody) {
    if (skipBody != 0) {
        return;
    }
    fn_80120F5C(g, del, skipBody);
    fn_8016ED68(g);
    for (long i = 0; i < g->unitX * g->unitY; i++) {
        if (g->f28[i] != 0) {
            fn_800403C4(lbl_804A807C, g->f28[i]);
        }
    }
    if (g->f2c != 0) {
        fn_80031E0C(g->f2c);
        fn_800403C4(lbl_804A807C, g->f2c);
    }
    if (g->f24 != 0) {
        fn_800403C4(lbl_804A807C, g->f24);
    }
    if (g->f28 != 0) {
        fn_800403C4(lbl_804A807C, g->f28);
    }
    if (g->f30 != 0) {
        fn_800403C4(lbl_804A807C, g->f30);
    }
    if (g->entries != 0) {
        fn_800403C4(lbl_804A807C, g->entries);
    }
    if (del != 0 && g != 0) {
        ((void (*)(GRI*, long))((void**)*(void**)g)[2])(g, 1);
    }
}

// ---- 0x8016F558: frees g when n is positive, returns g
extern "C" GRI* fn_8016F558(GRI* g, long n) {
    if (g != 0 && (short)n > 0) {
        fn_800403C4(lbl_804A807C, g);
    }
    return g;
}

// ---- 0x8016F5A8: rebuilds the cell byte stream (f2c) and the per-cell stream offsets (f24) for the whole grid
// NONMATCHING: 97% size computed before the heap call (logic verified)
extern "C" long fn_8016F5A8(GRI* g) {
    if (g->f2c != 0) {
        fn_800403C4(lbl_804A807C, g->f2c);
    }
    unsigned char* buf = (unsigned char*)fn_8001CBD8(lbl_804A807C, fn_8016EF64(g) * 2);
    g->f2c = buf;
    long off = 0;
    for (long i = 0; i < g->unitX; i++) {
        for (long j = 0; j < g->unitY; j++) {
            long n = fn_8016F6A0(g, i * g->scaleX, j * g->scaleY, buf + off, -1, 0x80);
            long idx = i + j * g->unitX;
            if (n != 0) {
                g->f24[idx] = off;
            } else {
                g->f24[idx] = -1;
            }
            off += n;
        }
    }
    return off;
}

// ---- 0x8016F6A0: run-length encodes the cells of the scaled rectangle at (x, y) into out (size word first)
// NONMATCHING: 58% block layout of the run emit, larger than target (logic verified)
extern "C" void fn_800068C0(const char* fmt, ...);

extern "C" long fn_8016F6A0(GRI* g, long x, long y, unsigned char* out, long mask, long flag) {
    long sx = g->scaleX;
    long w = g->width;
    long xEnd = x + sx;
    long yEnd = y + g->scaleY;
    long stride = sx * (w - 1);
    unsigned char* p = g->f30 + x + y * (w * sx);
    unsigned char* o = out + 4;
    long c0 = (signed char)p[0];
    if ((c0 & flag) == 0 || c0 == flag) {
        p[0] = 0;
    }
    signed char v = (signed char)(p[0] & mask);
    p++;
    short cnt = 1;
    long nchg = 0;
    long xx = x + 1;
    long yy = y;
    long done = 0;
    for (;;) {
        long flush = 0;
        if (!done) {
            if (yy == yEnd) {
                done = 1;
                flush = 1;
            } else if (xx == xEnd) {
                xx = x;
                yy++;
                p += stride;
                continue;
            } else {
                long c = (signed char)p[0];
                if ((c & flag) == 0 || c == flag) {
                    p[0] = 0;
                }
                long m = (signed char)mask & (signed char)p[0];
                if (v == m) {
                    cnt++;
                    p++;
                    xx++;
                    continue;
                }
                nchg++;
                flush = 1;
            }
        } else {
            flush = 1;
        }
        if (flush) {
            if (cnt == 1) {
                if ((v & 0xC0) != 0) {
                    o[0] = 0x80;
                    o[1] = 1;
                    o[2] = v;
                    o += 3;
                } else {
                    o[0] = v;
                    o += 1;
                }
            } else if (cnt <= 0x3F && (v & 0xFFFFFFC0) == 0) {
                o[0] = (signed char)((signed char)cnt | 0xFFFFFFC0);
                o[1] = v;
                o += 2;
            } else if (cnt <= 0xFF) {
                o[0] = 0x80;
                o[1] = cnt;
                o[2] = v;
                o += 3;
            } else if (cnt <= 0xFFFF) {
                o[0] = 0x40;
                *(unsigned short*)(o + 1) = (unsigned short)cnt;
                o[3] = v;
                o += 4;
            } else {
                fn_800068C0("[GRI]ERR0005: Grid Compression Error : Group is too big! \n");
            }
            if (done) {
                break;
            }
            cnt = 1;
            v = (signed char)(p[0] & mask);
            p++;
            xx++;
        }
    }
    *(long*)out = o - out;
    if (v != 0 || nchg != 0) {
        return o - out;
    }
    return 0;
}

// ---- 0x8016F8C8: resets the cell table and offsets; re-derives the start vector from the owner when unflagged
extern "C" void fn_8016F8C8(GRI* g) {
    if ((g->flags04 & 0x40) == 0) {
        GRI_Owner* o = (GRI_Owner*)g->owner18;
        if ((o->flags18 & 0x08000000) != 0) {
            fn_801109FC(o, 1, 1);
        }
        g->startPos = (MTH_tt_Vector3*)(o->base + 0x80);
    }
    for (long i = 0; i < g->unitX * g->unitY; i++) {
        if (g->f28[i] != 0) {
            fn_800403C4(lbl_804A807C, g->f28[i]);
            g->f28[i] = 0;
        }
    }
    g->offX = 0;
    g->offY = 0;
    fn_8016F194(g);
}

// ---- 0x8016F994: writes the cell value c at p unless the cell has bit 0x80 set
extern "C" void fn_8016F994(GRI* g, MTH_tt_Vector3* p, unsigned char c) {
    unsigned long ix, iy;
    if (fn_8016B05C(g, p, &ix, &iy) != 0) {
        unsigned long jx = ix;
        unsigned long jy = iy;
        if (fn_8016B170(g, &jx, &jy) != 0) {
            if (((signed char)*fn_8016B460(g, jx, jy) & 0x80) == 0) {
                *fn_8016B460(g, jx, jy) = c;
            }
        }
    }
}

// ---- 0x8016FA34: sets the cell at p to c with bit 0x80 cleared (always reports 1)
// NONMATCHING: 91% call ordering around fn_8016B018 and the cell store (logic verified)
extern "C" long fn_8016FA34(GRI* g, MTH_tt_Vector3* p, signed char c) {
    unsigned long ix, iy;
    if (fn_8016B05C(g, p, &ix, &iy) == 0) {
        return 1;
    }
    if (fn_8016B170(g, &ix, &iy) == 0) {
        return 1;
    }
    fn_8016B018();
    unsigned char* cell = fn_8016B460(g, ix, iy);
    if ((*cell & 0x80) == 0) {
        *cell = (unsigned char)(c & ~0x80);
    }
    return 1;
}

// ---- 0x8016FADC: returns the low 6 bits of the cell at p, 0 when p is outside the grid
// NONMATCHING: 97% register allocation of the cell read (logic verified)
extern "C" long fn_8016FADC(GRI* g, MTH_tt_Vector3* p) {
    unsigned long ix, iy;
    if (fn_8016B05C(g, p, &ix, &iy) == 0) {
        return 0;
    }
    if (fn_8016B170(g, &ix, &iy) != 0) {
        unsigned char* cell = fn_8016B460(g, ix, iy);
        return *cell & 0x3F;
    }
    return 0;
}

// ---- 0x8016FB5C: centres the four corners of the cell at point a on the cell centre and widens them by the cell size
// NONMATCHING: 49% corner stores are paired-single in the target (logic verified)
// on the sides where a lies outside the radius r; returns 4, 2 or 1 (number of corners touched, 1 = none)
extern "C" long fn_8016FB5C(GRI* g, MTH_tt_Vector3* a, MTH_tt_Vector3* out, float r) {
    unsigned long ix;
    unsigned long iy;
    fn_8016B05C(g, a, &ix, &iy);
    float cell = g->cellSize;
    float cx = g->startPos->x + ((lbl_8054F0DC * cell) + (float)ix);
    float cy = g->startPos->y + ((lbl_8054F0DC * cell) + (float)iy);
    float f8 = (lbl_8054F0DC * cell) - r;
    float dx = a->x - cx;
    float dy = a->y - cy;
    for (long k = 0; k < 4; k++) {
        out[k].x = cx;
        out[k].y = cy;
        out[k].z = lbl_8054F060;
    }
    if (dx > f8) {
        if (dy > f8) {
            out[1].x = out[1].x + cell;
            out[2].y = out[2].y + cell;
            out[3].x = out[3].x + cell;
            out[3].y = out[3].y + cell;
            return 4;
        }
        if (dy < -f8) {
            out[1].x = out[1].x + cell;
            out[2].y = out[2].y - cell;
            out[3].x = out[3].x + cell;
            out[3].y = out[3].y - cell;
            return 4;
        }
        out[1].x = out[1].x + cell;
        return 2;
    }
    if (dx < -f8) {
        if (dy > f8) {
            out[1].x = out[1].x - cell;
            out[2].y = out[2].y + cell;
            out[3].x = out[3].x - cell;
            out[3].y = out[3].y + cell;
            return 4;
        }
        if (dy < -f8) {
            out[1].x = out[1].x - cell;
            out[2].y = out[2].y - cell;
            out[3].x = out[3].x - cell;
            out[3].y = out[3].y - cell;
            return 4;
        }
        out[1].x = out[1].x - cell;
        return 2;
    }
    if (dy > f8) {
        out[1].y = out[1].y + cell;
        return 2;
    }
    if (dy < -f8) {
        out[1].y = out[1].y - cell;
        return 2;
    }
    return 1;
}

// ---- 0x8016FEA4: writes the start cell (buf[0] = a) and, when flag is 0, the neighbour cell next to it (buf[1]);
// NONMATCHING: 54% paired-single vector copies and frame (logic verified)
// the neighbour is shifted by the cell size on the axis of the smaller component of b. Returns the cell count.
extern "C" float fn_80016250(float);
extern "C" long fn_8016FEA4(GRI* g, MTH_tt_Vector3* a, long flag, long unused, MTH_tt_Vector3* b, MTH_tt_Vector3* buf) {
    unsigned long ix;
    unsigned long iy;
    fn_8016B05C(g, a, &ix, &iy);
    MTH_tt_Vector3* st = g->startPos;
    long n = 1;
    float x0 = st->x + (float)ix;
    float y0 = st->y + (float)iy;
    MTH_tt_Vector3 t;
    MTH_M_VecCopy(&t, a);
    MTH_M_VecCopy(buf, a);
    MTH_tt_Vector3 d;
    MTH_M_VecCopy(&d, b);
    if (fn_80016250(d.x) >= fn_80016250(d.y)) {
        d.y = lbl_8054F060;
    } else {
        d.x = lbl_8054F060;
    }
    if (flag == 0) {
        float cell = g->cellSize;
        float half = lbl_8054F0DC * cell;
        if (d.x == lbl_8054F060) {
            float dd = fn_80016250(y0 - a->y);
            if (dd > half) {
                t.y = t.y + cell;
            } else {
                t.y = t.y - cell;
            }
        } else {
            float dd = fn_80016250(x0 - a->x);
            if (dd > half) {
                t.x = t.x + cell;
            } else {
                t.x = t.x - cell;
            }
        }
        n = 2;
        MTH_M_VecCopy(buf + 1, &t);
    }
    return n;
}

// ---- 0x80170088: the cells around the segment start a: dir 0 gives a and three cells next to it (4), dir 2 the
// NONMATCHING: 21% paired-single cell stores in the target (logic verified)
// eight neighbours of a (9), any other dir only a (1). Returns the cell count.
extern "C" long fn_80170088(GRI* g, MTH_tt_Vector3* a, long dir, long unused, MTH_tt_Vector3* buf) {
    unsigned long ix;
    unsigned long iy;
    fn_8016B05C(g, a, &ix, &iy);
    MTH_tt_Vector3* st = g->startPos;
    float x0 = st->x + (float)ix;
    float y0 = st->y + (float)iy;
    MTH_tt_Vector3 t;
    MTH_M_VecCopy(&t, a);
    MTH_M_VecCopy(buf, a);
    float cell = g->cellSize;
    float half = lbl_8054F0DC * cell;
    long n = 1;
    if (dir == 0) {
        float ex;
        if (fn_80016250(x0 - a->x) > half) {
            ex = cell;
        } else {
            ex = -cell;
        }
        t.x = t.x + ex;
        MTH_M_VecCopy(buf + 1, &t);
        float ey;
        if (fn_80016250(y0 - a->y) > half) {
            ey = cell;
        } else {
            ey = -cell;
        }
        t.y = t.y + ey;
        MTH_M_VecCopy(buf + 2, &t);
        t.x = t.x - ex;
        MTH_M_VecCopy(buf + 3, &t);
        n = 4;
    } else if (dir == 2) {
        t.x = a->x - cell;
        MTH_M_VecCopy(buf + 1, &t);
        t.x = lbl_8054F07C * cell + t.x;
        MTH_M_VecCopy(buf + 2, &t);
        t.y = t.y - cell;
        MTH_M_VecCopy(buf + 3, &t);
        t.x = t.x - cell;
        MTH_M_VecCopy(buf + 4, &t);
        t.x = t.x - cell;
        MTH_M_VecCopy(buf + 5, &t);
        t.y = lbl_8054F07C * cell + t.y;
        MTH_M_VecCopy(buf + 6, &t);
        t.x = t.x + cell;
        MTH_M_VecCopy(buf + 7, &t);
        t.x = t.x + cell;
        MTH_M_VecCopy(buf + 8, &t);
        n = 9;
    }
    return n;
}

// ---- 0x80170414: applies c to the cell positions of FB5C; rolls back with -c when any call fails
// NONMATCHING: 81% block layout of the rollback (logic verified)
extern "C" long fn_80170414(GRI* g, MTH_tt_Vector3* p, MTH_tt_Vector3* arr, signed char c, float r) {
    long n = fn_8016FB5C(g, p, arr, r);
    long done = 0;
    unsigned long off = 0;
    while (done < n) {
        if (fn_8016FA34(g, (MTH_tt_Vector3*)((char*)arr + off), c) == 0) {
            break;
        }
        done++;
        off += 12;
    }
    if (done == n) {
        return 1;
    }
    signed char nc = -c;
    long k = 0;
    off = 0;
    while (k < done) {
        fn_8016FA34(g, (MTH_tt_Vector3*)((char*)arr + off), nc);
        k++;
        off += 12;
    }
    return 0;
}
