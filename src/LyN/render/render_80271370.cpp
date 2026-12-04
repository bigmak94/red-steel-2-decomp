// K3D Wii back-end: render record buffers and the small objects around them (0x80271370-0x80271C84).
// Record buffer ("RND_Buf"): 0x28-byte header, then records {u32 key; u32 size (incl. 0x10 header); u16 f8; u16 fA; u32 fC; payload}.
// Header: +0x00 bytes used (incl. header), +0x04 owner / current key (overwritten by RND_BufTruncate), +0x08..0x17 = -1,
// +0x18 = 100, +0x1C = 0x10000, +0x24 = link word. The header is allocated from the render heap lbl_804A807C.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern unsigned char lbl_804A807C[0x480];   // render heap / state block; +0x388 = table selector
extern char lbl_80470AB0[];                  // "Photo Displayer"
extern char lbl_80470AC0[];                  // vtable of the 0xC-byte object (fn_80271A44)
extern char lbl_80470AF0[];                  // "ViewPoint"
extern char lbl_80470B20[];                  // vtable of the big object (fn_80271BA0)
extern float lbl_8054F060;                   // 0.0f
extern float lbl_8054F078;                   // 1.0f
extern float lbl_8054F288;                   // 60.0f
extern long lbl_8054E134;
extern long lbl_8054E150;

extern "C" void* fn_80007368(void*);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_802AB9F8(void* dst, const void* src, unsigned long n);      // memmove
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void fn_80270264(void* o);
extern "C" void fn_80270274(void* o, long flag);
extern "C" void fn_802702C4(void* o, long a, long b);
extern "C" long fn_8002CCDC(long* p, long a, long b, long c);
extern "C" void fn_8002C0E4(void* o, long flag);
extern "C" void fn_802739A8(void* o);
extern "C" void* fn_80271A08(void* o);

struct RND_Buf { unsigned long used; unsigned long w4; };
struct RND_Holder { RND_Buf* buf; };
struct RND_Ent { unsigned long key; unsigned long size; short f8; short fA; unsigned long fC; };

// Buffer create: header of 0x28 bytes from the render heap, owner stored at +4.
extern "C" void* fn_80271370(void* owner) {
    void* st = fn_80007368(lbl_804A807C);
    unsigned long user = FLD(unsigned long, st, 0x24);
    void* b = fn_800400DC(lbl_804A807C, 0x28, user);
    FLD(long, b, 0x08) = -1;
    FLD(long, b, 0x0c) = -1;
    FLD(long, b, 0x10) = -1;
    FLD(long, b, 0x14) = -1;
    FLD(long, b, 0x18) = 0x64;
    FLD(long, b, 0x1c) = 0x10000;
    FLD(unsigned long, b, 0x00) = 0x28;
    FLD(void*, b, 0x04) = owner;
    FLD(unsigned long, b, 0x24) = 0;
    return b;
}

// Re-create the buffer of a holder: free the old header, make a new one for the same owner.
extern "C" void fn_80271430(RND_Holder* h) {
    if (h == 0) return;
    RND_Buf* b = h->buf;
    if (b == 0) return;
    void* owner = (void*)b->w4;
    fn_800403C4(lbl_804A807C, b);
    h->buf = 0;
    h->buf = (RND_Buf*)fn_80271370(owner);
}

extern "C" void fn_802713F0(RND_Holder* h) {
    fn_800403C4(lbl_804A807C, h->buf);
    h->buf = 0;
}

// Find the record with key `key`; returns 0 if none.
extern "C" RND_Ent* fn_80271490(RND_Buf* b, long key) {
    char* p = (char*)b + 0x28;
    char* end = (char*)b + b->used;
    while ((unsigned long)p < (unsigned long)end) {
        if ((long)((RND_Ent*)p)->key == key) return (RND_Ent*)p;
        p += ((RND_Ent*)p)->size;
    }
    return 0;
}

// Remove record e from b: shift the tail down and shrink the used size.
extern "C" void fn_802714CC(RND_Buf* b, RND_Ent* e) {
    if (e != 0) {
        char* next = (char*)e + e->size;
        char* end = (char*)b + b->used;
        unsigned long size = (unsigned long)next - (unsigned long)e;
        unsigned long tail = (unsigned long)end - (unsigned long)next;
        if (tail != 0) fn_802AB9F8(e, next, tail);
        b->used -= size;
    }
}

// Append a record (key, f8, fA, size, src, fC) to the buffer in h; grows the buffer.
// NONMATCHING: 96% register order of the parameters (logic verified)
extern "C" long fn_80271534(RND_Holder* h, long key, short a5, short a6, long size, void* src, long c9) {
    RND_Holder* ph;
    long pk;
    short p5;
    short p6;
    long psz;
    void* psrc;
    long pc9;
    ph = h; pk = key; p5 = a5; p6 = a6; psz = size; psrc = src; pc9 = c9;
    if (ph == 0) return 0;
    RND_Buf* b = ph->buf;
    if (b == 0) return 0;
    if ((unsigned long)pk >= b->w4) return 0;
    if (fn_80271490(b, pk) != 0) return 0;
    unsigned long total = psz + b->used + 0x10;
    b = (RND_Buf*)fn_800404E8(lbl_804A807C, b, total);
    RND_Ent* e = (RND_Ent*)((char*)b + b->used);
    e->fA = p6;
    e->f8 = p5;
    e->key = pk;
    e->size = psz + 0x10;
    e->fC = pc9;
    memcpy((char*)e + 0x10, psrc, psz);
    b->used = total;
    ph->buf = b;
    return 1;
}

// Update record `key` in h to (f8, fA, size); moves the tail and copies src when non-null.
// NONMATCHING: 95% register/branch layout of the early-exit tests; logic verified
extern "C" void fn_8027161C(RND_Holder* h, long key, unsigned short a5, unsigned short a6, long size, void* src) {
    if (h == 0) return;
    RND_Buf* b = h->buf;
    if (b == 0) return;
    RND_Ent* e = fn_80271490(b, key);
    if (e == 0) return;
    long delta = (size + 0x10) - (long)e->size;
    if (delta != 0) {
        if (delta > 0) {
            b = (RND_Buf*)fn_800404E8(lbl_804A807C, b, b->used + delta);
            h->buf = b;
            e = fn_80271490(b, key);
        }
        char* next = (char*)e + e->size;
        unsigned long tail = (unsigned long)((char*)b + b->used) - (unsigned long)next;
        fn_802AB9F8(next + delta, next, tail);
        b->used += delta;
    }
    e->size = size + 0x10;
    e->f8 = a5;
    e->fA = a6;
    if (src != 0) memcpy((char*)e + 0x10, src, size);
}

// Copy the f8/fA of record key5 and the size of record key4 into key5 (two updates).
// NONMATCHING: 97% lha order / unsigned arg casts; second update passes payload (char*)e3 + 1 (as in asm)
extern "C" void fn_8027176C(RND_Holder* h, long key4, long key5) {
    if (h == 0) return;
    RND_Buf* b = h->buf;
    if (b == 0) return;
    RND_Ent* e1 = fn_80271490(b, key5);
    if (e1 == 0) return;
    short fA = e1->fA;
    short f8 = e1->f8;
    RND_Ent* e2 = fn_80271490(h->buf, key4);
    if (e2 == 0) return;
    fn_8027161C(h, key5, (unsigned short)f8, (unsigned short)fA, (long)e2->size - 0x10, 0);
    RND_Ent* e3 = fn_80271490(h->buf, key4);
    fn_8027161C(h, key5, (unsigned short)f8, (unsigned short)fA, (long)e3->size - 0x10, (char*)e3 + 1);
}

// If key5 is absent, set key of record key4 to key4 (no visible effect).
extern "C" void fn_80271718(RND_Buf* b, long key4, long key5) {
    if (fn_80271490(b, key5) == 0) {
        RND_Ent* e = fn_80271490(b, key4);
        if (e != 0) e->key = key4;
    }
}

// Object of 0x20 min-size rect: x, y at +8/+C, w/h at +10/+14 clamped to at least 0x20.
struct RND_Rect { char pad[8]; long x; long y; long w; long h; };
extern "C" void fn_80271830(RND_Rect* r, long x, long y, long w, long h) {
    r->x = x;
    r->y = y;
    r->w = (w >= 0x20) ? w : 0x20;
    r->h = (h >= 0x20) ? h : 0x20;
}

extern "C" void fn_80271864(RND_Buf* b, unsigned long v) { FLD(unsigned long, b, 0x24) = v; }
extern "C" void fn_8027186C(RND_Buf* b) { FLD(unsigned long, b, 0x24) = 0; }

// Truncate: if the stored key is >= key, drop every record with key >= key; then store key.
extern "C" void fn_80271878(RND_Buf* b, unsigned long key) {
    char* end = (char*)b + b->used;
    if (b->w4 >= key) {
        char* p = (char*)b + 0x28;
        while ((unsigned long)p < (unsigned long)end) {
            if (((RND_Ent*)p)->key >= key) {
                fn_802714CC(b, (RND_Ent*)p);
                end = (char*)b + b->used;
            } else {
                p += ((RND_Ent*)p)->size;
            }
        }
    }
    b->w4 = key;
}

// Smallest record key greater than key (signed), or -1 when there is none.
extern "C" long fn_802718F8(RND_Buf* b, long key) {
    char* p = (char*)b + 0x28;
    unsigned long best = 0xFFFFFFFF;
    char* end = (char*)b + b->used;
    while ((unsigned long)p < (unsigned long)end) {
        long k = (long)((RND_Ent*)p)->key;
        if (k > key && (unsigned long)k < best) best = (unsigned long)k;
        p += ((RND_Ent*)p)->size;
    }
    return (long)best;
}

// Find record key in h; stores its size in *out and returns its payload, or 0.
extern "C" void* fn_8027193C(RND_Holder* h, long key, unsigned long* out) {
    if (h == 0 || h->buf == 0) return 0;
    RND_Ent* e = fn_80271490(h->buf, key);
    if (e == 0) return 0;
    *out = e->size;
    return (char*)e + 0x10;
}

extern "C" char* fn_802719A0() { return lbl_80470AB0; }

// Destroy helper: base release (fn_80270274), frees the block when the flags are positive.
extern "C" void* fn_802719AC(void* o, long flags) {
    if (o != 0) {
        fn_80270274(o, 0);
        if ((short)flags > 0) fn_800403C4(lbl_804A807C, o);
    }
    return o;
}

// NONMATCHING: 81% register allocation of the table lookup (lbl base kept in r3 in the original)
extern "C" void* fn_80271A44(long, long a, long b) {
    unsigned long* t = fn_802CC540(0);
    unsigned char* g = lbl_804A807C;
    unsigned long idx = 0;
    if (t != 0) idx = t[FLD(long, g, 0x388)];
    void* o = fn_800400DC(g, 0xc, FLD(unsigned long, g + idx * 0x2c, 0x3c));
    if (o != 0) o = fn_80271A08(o);
    fn_802702C4(o, a, b);
    return o;
}

// Defined after its caller fn_80271A44 (the original calls it with bl; defined earlier it gets inlined).
extern "C" void* fn_80271A08(void* o) {
    fn_80270264(o);
    FLD(void*, o, 0) = lbl_80470AC0;
    return o;
}

// Read the value at a local through fn_8002CCDC (second call only when the first returns 0).
// NONMATCHING: 99.8% stack local placement (logic verified)
extern "C" long fn_80271ADC(long v) {
    if (fn_8002CCDC(&v, 2, 0, 0) == 0) fn_8002CCDC(&v, 2, 0, 0);
    return v;
}

extern "C" long fn_80271B30() { return 0x80000; }

extern "C" char* fn_80271B38() { return lbl_80470AF0; }

extern "C" void* fn_80271B44(void* o, long flags) {
    if (o != 0) {
        fn_80270274(o, 0);
        if ((short)flags > 0) fn_800403C4(lbl_804A807C, o);
    }
    return o;
}

// Construct the big render object (vtable lbl_80470B20, 0x250+ bytes).
// NONMATCHING: 82% register choice for the vtable address and the 0x24c sub-call argument (logic verified)
extern "C" void* fn_80271BA0(void* o) {
    fn_80270264(o);
    float f60 = lbl_8054F288;
    FLD(void*, o, 0x00) = lbl_80470B20;
    FLD(long, o, 0x24c) = 0;
    FLD(long, o, 0x250) = 0;
    FLD(long, o, 0x254) = 0;
    FLD(long, o, 0x10) = 0;
    FLD(long, o, 0x14) = 0x10000;
    FLD(unsigned char, o, 0x1c) = 2;
    FLD(unsigned char, o, 0x1d) = 0;
    FLD(unsigned char, o, 0x1e) = 0;
    FLD(unsigned char, o, 0x1f) = 0;
    FLD(long, o, 0x0c) = 0;
    FLD(long, o, 0x38) = 0;
    FLD(long, o, 0x3c) = 0;
    FLD(long, o, 0x40) = 0;
    FLD(float, o, 0x18) = f60;
    FLD(long, o, 0x44) = 0;
    FLD(long, o, 0x48) = 0;
    fn_8002C0E4((char*)o + 0x24c, 0);
    FLD(unsigned char, o, 0x4c) = 0;
    float f1 = lbl_8054F060;
    FLD(long, o, 0x240) = 0;
    float f0 = lbl_8054F078;
    FLD(long, o, 0x244) = -1;
    long c = lbl_8054E134;
    lbl_8054E150 = 0;
    lbl_8054E134 = c + 1;
    FLD(float, o, 0x50) = f1;
    FLD(float, o, 0x54) = f1;
    FLD(float, o, 0x58) = f0;
    FLD(float, o, 0x5c) = f0;
    FLD(long, o, 0x60) = 0;
    fn_802739A8((char*)o + 0x64);
    return o;
}
