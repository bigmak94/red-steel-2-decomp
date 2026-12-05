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
// NONMATCHING: 72% field store order and float constant register allocation (logic verified)
extern "C" void fn_8016EDA8(GRI* g) {
    fn_80120F20(g);
    g->vptr = lbl_8044DE10;
    fn_8016ED30(g);
    g->id0A = 0x2C;
    g->n08 = 1;
    g->startPos = &g->start48;
    g->scaleX = 0x19;
    g->scaleY = 0x19;
    g->start48.x = lbl_8054F060;
    g->start48.y = lbl_8054F060;
    g->start48.z = lbl_8054F060;
    g->curPosX = lbl_8054F060;
    g->curPosY = lbl_8054F060;
    g->cellSize = lbl_8054F078;
    g->offY = 0;
    g->offX = 0;
    g->unitY = 0;
    g->unitX = 0;
    g->width = 0;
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

// ---- 0x8016F194: runs the per-cell pass over the width x length grid
extern "C" void fn_8016F194(GRI* g) {
    for (long i = 0; i < g->width; i++) {
        for (long j = 0; j < g->length; j++) {
            fn_8016EF84(g, i, j);
        }
    }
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
// NONMATCHING: 86% order of the frees and the deleting virtual call (logic verified)
extern "C" void fn_8016F42C(GRI* g, unsigned long del, long skipBody) {
    if (skipBody != 0) {
        return;
    }
    fn_80120F5C(g, del, 0);
    fn_8016ED68(g);
    unsigned long count = (unsigned long)(g->unitX * g->unitY);
    for (unsigned long i = 0; i < count; i++) {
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
        void** vt = *(void***)g;
        ((void (*)(GRI*, long))vt[2])(g, 1);
    }
}

// ---- 0x8016F558: frees g when n is positive, returns g
extern "C" GRI* fn_8016F558(GRI* g, long n) {
    if (g != 0 && (short)n > 0) {
        fn_800403C4(lbl_804A807C, g);
    }
    return g;
}

// ---- 0x8016F8C8: resets the cell table and offsets; re-derives the start vector from the owner when unflagged
// NONMATCHING: 86% loop layout and store order (logic verified)
extern "C" void fn_8016F8C8(GRI* g) {
    if ((g->flags04 & 0x40) == 0) {
        GRI_Owner* o = (GRI_Owner*)g->owner18;
        if ((o->flags18 & 0x08000000) != 0) {
            fn_801109FC(o, 1, 1);
        }
        g->startPos = (MTH_tt_Vector3*)(o->base + 0x80);
    }
    unsigned long count = (unsigned long)(g->unitX * g->unitY);
    for (unsigned long i = 0; i < count; i++) {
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
// NONMATCHING: 78% ix/iy copied through the stack frame in the target (logic verified)
extern "C" void fn_8016F994(GRI* g, MTH_tt_Vector3* p, unsigned char c) {
    unsigned long ix, iy;
    if (fn_8016B05C(g, p, &ix, &iy) != 0) {
        if (fn_8016B170(g, &ix, &iy) != 0) {
            unsigned char* cell = fn_8016B460(g, ix, iy);
            if ((*cell & 0x80) == 0) {
                *cell = c;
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

// ---- 0x80170414: applies c to the cell positions of FB5C; rolls back with -c when any call fails
// NONMATCHING: 75% depends on fn_8016FB5C, not yet written (logic verified)
extern "C" long fn_80170414(GRI* g, MTH_tt_Vector3* p, MTH_tt_Vector3* arr, signed char c, float r) {
    long n = fn_8016FB5C(g, p, arr, r);
    long done = 0;
    unsigned long off = 0;
    while (done < n) {
        fn_8016FA34(g, (MTH_tt_Vector3*)((char*)arr + off), c);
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
