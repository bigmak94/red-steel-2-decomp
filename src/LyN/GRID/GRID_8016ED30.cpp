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

// Paired-single vector helpers (asm in the original, scheduled with the surrounding code): VecCopy loads/stores
// xy then z, VecCopy2 issues both loads first, VecSub computes d = a - b (z first).
#define GRI_M_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _b; register float _a;     asm { psq_l _a, 0(_s), 0, 0; psq_st _a, 0(_d), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _b, 8(_d), 1, 0 } }
#define GRI_M_VecCopy2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _b; register float _a;     asm { psq_l _a, 0(_s), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _a, 0(_d), 0, 0; psq_st _b, 8(_d), 1, 0 } }
#define GRI_M_VecSub(d, a, b) { register const MTH_tt_Vector3* _pa = (a); register const MTH_tt_Vector3* _pb = (b); register MTH_tt_Vector3* _pd = (d); register float _az, _bz, _axy, _bxy, _rz, _rxy; asm { psq_l _az, 8(_pa), 1, 0 ; psq_l _bz, 8(_pb), 1, 0 ; psq_l _axy, 0(_pa), 0, 0 ; ps_sub _rz, _az, _bz ; psq_l _bxy, 0(_pb), 0, 0 ; psq_st _rz, 8(_pd), 1, 0 ; ps_sub _rxy, _axy, _bxy ; psq_st _rxy, 0(_pd), 0, 0 } }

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
// Note: when g is the head, the list is emptied and the loop then reads through a null pointer (as in the target).
extern "C" void fn_8016ED68(GRI* g) {
    GRI* p = lbl_8054DF70;
    if (p == g) {
        lbl_8054DF70 = p = 0;
    }
    while (p->next20 != 0) {
        if (p->next20 == g) {
            p->next20 = g->next20;
            return;
        }
        p = p->next20;
    }
}

// ---- 0x8016EDA8: constructor (MDF base, vtable, list link, default fields); returns g
extern "C" GRI* fn_8016EDA8(GRI* g) {
    fn_80120F20(g);
    g->vptr = lbl_8044DE10;
    fn_8016ED30(g);
    g->n08 = 1;
    g->startPos = &g->start48;
    g->scaleX = 0x19;
    g->scaleY = 0x19;
    g->id0A = 0x2C;
    g->start48.z = 0.0f;
    g->start48.y = 0.0f;
    g->start48.x = 0.0f;
    g->curPosX = 0.0f;
    g->curPosY = 0.0f;
    g->cellSize = 1.0f;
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
    return g;
}

// ---- 0x8016EE64: allocates the cell tables for a 1x1 grid and rebuilds the streams
extern "C" void fn_8016EE64(GRI* g) {
    g->length = g->unitY = g->width = g->unitX = 1;
    g->f24 = (unsigned long*)fn_8001CBD8(lbl_804A807C, (unsigned long)(g->unitX * g->unitY) << 2);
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

// ---- 0x8016EF84: decodes the run-length cell stream of grid cell (i, j) (the cell's own stream f28[idx], else
// the shared stream f2c + f24[idx]; none = all zero) into the scaled cell bytes (f30); nonzero values get bit 0x80.
// NONMATCHING: 97.3% register coloring (logic and block layout verified): the target keeps xx = offX + i in the volatile r9
// (so the first values of col/row land in their saved registers r22/r23, g in r21, run in r25); ours puts the named xx in a
// saved register. Tried: xx/yy/idx inlined or declared first, `long run = 0` at the declaration, both inits: none matches.
extern "C" void fn_8016EF84(GRI* g, long i, long j) {
    unsigned char* p;
    long colEnd;
    long rowEnd;
    long cur;
    long stride;
    unsigned char val = 0;
    long run;
    unsigned char* dst;
    long row;
    long col;
    long xx = g->offX + i;
    if (xx >= g->width) {
        return;
    }
    long yy = g->offY + j;
    if (yy >= g->length) {
        return;
    }
    long idx = xx + g->width * yy;
    stride = g->scaleX * (g->width - 1);
    col = i * g->scaleX;
    row = j * g->scaleY;
    p = (unsigned char*)g->f28[idx];
    dst = g->f30 + col + row * (g->width * g->scaleX);
    p = p ? p : ((long)g->f24[idx] == -1 ? 0 : g->f2c + g->f24[idx]);
    col *= g->scaleX;
    row *= g->scaleY;
    colEnd = col + g->scaleX;
    rowEnd = row + g->scaleY;
    if (p != 0) {
        p += 4;
    }
    cur = col;
    run = 0;
    while (row != rowEnd) {
        if (run == 0) {
            if (p == 0) {
                val = 0;
                run = g->scaleX * g->scaleY;
            } else {
                unsigned char b = *p;
                signed char t = (signed char)(b & 0xFFFFFFC0);
                if (t != 0) {
                    if (t == -64) {
                        val = p[1];
                        run = (signed char)b & 0x3F;
                        p += 2;
                    } else if (t == -128) {
                        run = (unsigned char)(signed char)p[1];
                        val = p[2];
                        p += 3;
                    } else if (t == 64) {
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
        long n = run;
        if (colEnd - cur < run) {
            n = colEnd - cur;
        }
        if (((signed char)val & 0xFFFFFF7F) != 0) {
            memset(dst, (signed char)val | 0x80, n);
        } else {
            memset(dst, 0, n);
        }
        run -= n;
        dst += n;
        cur += n;
        if (run != 0 || cur == colEnd) {
            cur = col;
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

// ---- 0x8016F1FC: re-encodes, into its own stream (f28[idx]), every grid cell inside the rectangle (x, y) .. (x + width,
// y + length) in unit coordinates; cells outside the rectangle (or encoding to nothing) lose their own stream.
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" long fn_8016F6A0(GRI* g, long x, long y, char* out, char mask, long flag);
extern "C" void fn_8016F1FC(GRI* g, long x, long y) {
    long i;
    long j;
    char* buf = (char*)fn_8001CBD8(lbl_804A807C, g->scaleX * g->scaleY + 4);
    for (i = 0; i < g->width; i++) {
        if (g->offX + i >= g->unitX) {
            continue;
        }
        for (j = 0; j < g->length; j++) {
            if (g->offY + j >= g->unitY) {
                break;
            }
            long n;
            if (i + g->offX < x || g->offY + j < y || i + g->offX >= x + g->width || g->offY + j >= y + g->length) {
                n = 0;
            } else {
                n = fn_8016F6A0(g, i * g->scaleX, j * g->scaleY, buf, -1, 0x80);
            }
            long idx = g->unitX * (j + g->offY) + (g->offX + i);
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
    fn_800403C4(lbl_804A807C, buf);
}

// ---- 0x8016F3C0: creates (or initialises the given) grid object and stores the owner in +0x18
extern "C" GRI* fn_8016F3C0(unsigned long owner, GRI* g) {
    GRI* r;                        // result kept apart from the parameter: the target allocates into r31 directly
    if (g != 0) {
        r = g;
    } else {
        r = (GRI*)fn_8001CBD8(lbl_804A807C, 0x68);
        if (r != 0) {
            r = fn_8016EDA8(r);
        }
    }
    fn_8016EE64(r);
    r->owner18 = owner;
    return r;
}

// Deleting-destructor slot (first virtual, vtable +0x8) of the grid object.
struct GRI_VDel { virtual void Delete(long); };

// ---- 0x8016F42C: destructor body (optionally deleting, arg 2 nonzero); arg 3 nonzero skips everything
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
        ((GRI_VDel*)g)->Delete(1);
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
inline void* GRI_AllocShorts(long n) { return fn_8001CBD8(lbl_804A807C, n * sizeof(short)); }
extern "C" long fn_8016F5A8(GRI* g) {
    if (g->f2c != 0) {
        fn_800403C4(lbl_804A807C, g->f2c);
    }
    unsigned char* buf = (unsigned char*)GRI_AllocShorts(fn_8016EF64(g));
    g->f2c = buf;
    long off = 0;
    for (long i = 0; i < g->unitX; i++) {
        for (long j = 0; j < g->unitY; j++) {
            long n = fn_8016F6A0(g, i * g->scaleX, j * g->scaleY, (char*)(buf + off), -1, 0x80);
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

// ---- 0x8016F6A0: run-length encodes the cells of the scaled rectangle at (x, y) into out (size word first).
// Cells (signed bytes) without a bit of flag, or equal to flag, are cleared first; each cell is masked with mask.
// Runs: 1 cell = the value (or 0x80,1,v when v uses bits 0xC0), <= 0x3F = (0xC0|n),v, <= 0xFF = 0x80,n,v,
// otherwise 0x40,n16,v. Returns the stream size, 0 when the rectangle is all zero in a single run.
extern "C" void fn_800068C0(const char* fmt, ...);

extern "C" long fn_8016F6A0(GRI* g, long x, long y, char* out, char mask, long flag) {
    char* p;
    char v;
    long xx;
    long stride;
    long xEnd;
    long yEnd;
    long nchg;
    char* o;
    long done;
    short cnt;
    long sx = g->scaleX;
    long w = g->width;
    p = (char*)g->f30 + x + y * (g->width * g->scaleX);
    yEnd = y + g->scaleY;
    xEnd = x + sx;
    cnt = 1;
    nchg = 0;
    stride = sx * (w - 1);
    if ((*p & flag) == 0 || *p == flag) {
        *p = 0;
    }
    v = *p & mask;
    p++;
    xx = x + 1;
    o = out + 4;
    done = 0;
    for (; y != yEnd; y++, p += stride) {
        for (; xx != xEnd; p++, xx++) {
            if ((*p & flag) == 0 || *p == flag) {
                *p = 0;
            }
            if (v == (*p & mask)) {
                cnt++;
                continue;
            }
            nchg++;
        emit:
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
                o[0] = (char)cnt | -64;
                o[1] = v;
                o += 2;
            } else if (cnt <= 0xFF) {
                o[0] = 0x80;
                o[1] = cnt;
                o[2] = v;
                o += 3;
            } else if (cnt <= 0xFFFF) {
                o[0] = 0x40;
                *(short*)(o + 1) = (long)cnt;
                o[3] = v;
                o += 4;
            } else {
                fn_800068C0("[GRI]ERR0005: Grid Compression Error : Group is too big! \n");
            }
            if (done) {
                goto end;
            }
            v = *p & mask;
            cnt = 1;
        }
        xx = x;
    }
    done = 1;
    goto emit;
end:
    long size = o - out;
    *(long*)out = size;
    if (v == 0 && nchg == 0) {
        return 0;
    }
    return size;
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

// ---- 0x8016FA34: sets the cell at p to c with bit 0x80 cleared unless the cell has bit 0x80 set (always reports 1)
extern "C" long fn_8016FA34(GRI* g, MTH_tt_Vector3* p, signed char c) {
    unsigned long ix, iy;
    if (fn_8016B05C(g, p, &ix, &iy) == 0) {
        return 1;
    }
    if (fn_8016B170(g, &ix, &iy) == 0) {
        return 1;
    }
    fn_8016B018();
    signed char* cell = (signed char*)fn_8016B460(g, ix, iy);
    if ((*cell & 0x80) != 0) {
        return 1;
    }
    *cell = (signed char)(c & ~0x80);
    return 1;
}

// ---- 0x8016FADC: returns the low 6 bits of the cell at p, 0 when p is outside the grid
extern "C" long fn_8016FADC(GRI* g, MTH_tt_Vector3* p) {
    unsigned long ix, iy;
    if (fn_8016B05C(g, p, &ix, &iy) == 0) {
        return 0;
    }
    if (fn_8016B170(g, &ix, &iy) != 0) {
        signed char* cell = (signed char*)fn_8016B460(g, ix, iy);
        return *cell & 0x3F;
    }
    return 0;
}

// ---- 0x8016FB5C: the cells touched by a circle of radius r at a: out[0] = centre of the cell of a; when a lies
// closer than r to a cell border, the neighbour cell centres across that border (out[1]) and, for a corner, the two
// others (out[2], out[3]) follow. Returns the cell count (1, 2 or 4).
// NONMATCHING: 96.0% paired-single scheduling / f-register coloring of the d = a - c, out[0] = c block (logic verified): the target
// loads a.z, c.z, a.xy in text order into f4/f3/f7 (limit f8), ours schedules a.xy first and needs one f-register less (limit f7).
extern "C" long fn_8016FB5C(GRI* g, MTH_tt_Vector3* a, MTH_tt_Vector3* out, float r) {
    unsigned long ix;
    unsigned long iy;
    fn_8016B05C(g, a, &ix, &iy);
    MTH_tt_Vector3 c;
    MTH_tt_Vector3 d;
    float lim = lbl_8054F0DC * g->cellSize - r;
    c.x = g->startPos->x + (lbl_8054F0DC * g->cellSize + (float)ix);
    c.y = g->startPos->y + (lbl_8054F0DC * g->cellSize + (float)iy);
    c.z = lbl_8054F060;
    MTH_tt_Vector3* pd = &d;       // r5 = &d, r6 = &c as in the target (the macros take their addresses from these)
    MTH_tt_Vector3* pc = &c;
    GRI_M_VecSub(pd, a, pc);
    GRI_M_VecCopy(&out[0], pc);
    float dx = d.x;
    float dy = d.y;
    if (dx > lim) {
        if (dy > lim) {
            GRI_M_VecCopy(&out[1], &c);
            out[1].x += g->cellSize;
            GRI_M_VecCopy(&out[2], &c);
            out[2].y += g->cellSize;
            GRI_M_VecCopy(&out[3], &c);
            out[3].x += g->cellSize;
            out[3].y += g->cellSize;
            return 4;
        }
        if (dy < -lim) {
            GRI_M_VecCopy(&out[1], &c);
            out[1].x += g->cellSize;
            GRI_M_VecCopy(&out[2], &c);
            out[2].y -= g->cellSize;
            GRI_M_VecCopy(&out[3], &c);
            out[3].x += g->cellSize;
            out[3].y -= g->cellSize;
            return 4;
        }
        GRI_M_VecCopy(&out[1], &c);
        out[1].x += g->cellSize;
        return 2;
    }
    if (dx < -lim) {
        if (dy > lim) {
            GRI_M_VecCopy(&out[1], &c);
            out[1].x -= g->cellSize;
            GRI_M_VecCopy(&out[2], &c);
            out[2].y += g->cellSize;
            GRI_M_VecCopy(&out[3], &c);
            out[3].x -= g->cellSize;
            out[3].y += g->cellSize;
            return 4;
        }
        if (dy < -lim) {
            GRI_M_VecCopy(&out[1], &c);
            out[1].x -= g->cellSize;
            GRI_M_VecCopy(&out[2], &c);
            out[2].y -= g->cellSize;
            GRI_M_VecCopy(&out[3], &c);
            out[3].x -= g->cellSize;
            out[3].y -= g->cellSize;
            return 4;
        }
        GRI_M_VecCopy(&out[1], &c);
        out[1].x -= g->cellSize;
        return 2;
    }
    if (dy > lim) {
        GRI_M_VecCopy(&out[1], &c);
        out[1].y += g->cellSize;
        return 2;
    }
    if (dy < -lim) {
        GRI_M_VecCopy(&out[1], &c);
        out[1].y -= g->cellSize;
        return 2;
    }
    return 1;
}

// ---- 0x8016FEA4: writes the start cell (buf[0] = a) and, when flag is 0, the neighbour cell next to it (buf[1]);
// the neighbour is shifted by one cell size, towards the nearer cell border, along the dominant axis of b (the
// smaller component of b is cleared first). Returns the cell count.
extern "C" float fn_80016250(float);
// Vector copies written with paired singles (asm): load/store xy then load/store z, or both loads first.
extern "C" long fn_8016FEA4(GRI* g, MTH_tt_Vector3* a, long flag, long unused, MTH_tt_Vector3* b, MTH_tt_Vector3* buf) {
    unsigned long ix;
    unsigned long iy;
    fn_8016B05C(g, a, &ix, &iy);
    MTH_tt_Vector3 c;
    MTH_tt_Vector3 t;
    MTH_tt_Vector3 d;
    long n = 1;
    MTH_tt_Vector3* pt = &t;       // address temporaries declared in the target's register order (r5 = &t, r6 = &d, r7 = start)
    MTH_tt_Vector3* pd = &d;
    MTH_tt_Vector3* st = g->startPos;
    c.x = (float)ix + st->x;
    c.y = (float)iy + st->y;
    GRI_M_VecCopy(pt, a);
    GRI_M_VecCopy(buf, a);
    GRI_M_VecCopy(pd, b);
    if (fn_80016250(d.x) < fn_80016250(d.y)) {
        d.x = lbl_8054F060;
    } else {
        d.y = lbl_8054F060;
    }
    if (flag == 0) {
        if (lbl_8054F060 == d.x) {
            if (fn_80016250(c.y - a->y) > lbl_8054F0DC * g->cellSize) {
                t.y += g->cellSize;
            } else {
                t.y -= g->cellSize;
            }
            n = 2;
            GRI_M_VecCopy2(&buf[1], &t);
        } else {
            if (fn_80016250(c.x - a->x) > lbl_8054F0DC * g->cellSize) {
                t.x += g->cellSize;
            } else {
                t.x -= g->cellSize;
            }
            n = 2;
            GRI_M_VecCopy2(&buf[1], &t);
        }
    }
    return n;
}

// ---- 0x80170088: the cells around the cell of a: dir 0 gives a and the three cells next to it towards the nearer
// cell corner (4), dir 2 a and its eight neighbours (9), any other dir only a (1). Returns the cell count.
extern "C" long fn_80170088(GRI* g, MTH_tt_Vector3* a, long dir, long unused, MTH_tt_Vector3* buf) {
    unsigned long ix;
    unsigned long iy;
    fn_8016B05C(g, a, &ix, &iy);
    MTH_tt_Vector3 c;
    MTH_tt_Vector3 t;
    long n = 1;
    c.x = (float)ix + g->startPos->x;
    c.y = (float)iy + g->startPos->y;
    GRI_M_VecCopy(&t, a);
    GRI_M_VecCopy(buf, a);
    switch (dir) {
    case 0:
        if (fn_80016250(c.x - a->x) > lbl_8054F0DC * g->cellSize) {
            t.x += g->cellSize;
            GRI_M_VecCopy(&buf[n++], &t);
            if (fn_80016250(c.y - a->y) > lbl_8054F0DC * g->cellSize) {
                t.y += g->cellSize;
            } else {
                t.y -= g->cellSize;
            }
            GRI_M_VecCopy(&buf[n++], &t);
            t.x -= g->cellSize;
            GRI_M_VecCopy(&buf[n++], &t);
        } else {
            t.x -= g->cellSize;
            GRI_M_VecCopy(&buf[n++], &t);
            if (fn_80016250(c.y - a->y) > lbl_8054F0DC * g->cellSize) {
                t.y += g->cellSize;
            } else {
                t.y -= g->cellSize;
            }
            GRI_M_VecCopy(&buf[n++], &t);
            t.x += g->cellSize;
            GRI_M_VecCopy(&buf[n++], &t);
        }
        break;
    case 2: {
        float two = lbl_8054F07C;
        t.x -= g->cellSize;
        GRI_M_VecCopy(&buf[n++], &t);
        t.x += two * g->cellSize;
        GRI_M_VecCopy(&buf[n++], &t);
        t.y -= g->cellSize;
        GRI_M_VecCopy(&buf[n++], &t);
        t.x -= g->cellSize;
        GRI_M_VecCopy(&buf[n++], &t);
        t.x -= g->cellSize;
        GRI_M_VecCopy(&buf[n++], &t);
        t.y += two * g->cellSize;
        GRI_M_VecCopy(&buf[n++], &t);
        t.x += g->cellSize;
        GRI_M_VecCopy(&buf[n++], &t);
        t.x += g->cellSize;
        GRI_M_VecCopy(&buf[n++], &t);
        break;
    }
    }
    return n;
}

// ---- 0x80170414: adds c to the cells touched by the circle (a, r) (see fn_8016FB5C); when a cell write fails,
// the cells already written are restored with -c and 0 is returned.
extern "C" long fn_80170414(GRI* g, MTH_tt_Vector3* p, MTH_tt_Vector3* arr, long c, float r) {
    long n = fn_8016FB5C(g, p, arr, r);
    long k;
    long i;
    for (i = 0; i < n; i++) {
        if (fn_8016FA34(g, &arr[i], c) == 0) {
            break;
        }
    }
    if (i != n) {
        for (k = 0; k < i; k++) {
            fn_8016FA34(g, &arr[k], -c);
        }
        return 0;
    }
    return 1;
}
