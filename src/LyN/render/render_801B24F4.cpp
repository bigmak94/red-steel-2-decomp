// Render resource / byte-stream helpers at 0x801B24F4-0x801B2D88 (script natives push/pop through the VM stack).
// RND_Stream = { base, cursor, capacity } buffer, allocated from lbl_804A807C on first use; the "put" helpers
// copy into it when the bytes fit (fn_801B26BC) and return 1, or return 0 when full.
#include "LyN/lyn.h"

struct RND_Stream { char* base; char* cur; unsigned long size; };
struct RND_Desc { char pad0[8]; unsigned short f08; char pad1[0x16]; short f20; float f24; float f28; float f2c; void* f30; };
struct RND_Blob { void* data; unsigned long len; };
typedef void (*RND_VFn)(void*, long);

extern void* lbl_8054DD80;            // resource loader global
extern char lbl_804A807C[0x480];      // heap manager of the stream buffers
extern "C" char** lbl_8054DE1C;       // VM stack: pointer per slot
extern "C" long lbl_8054DE20;         // VM stack: byte offset of the top
extern "C" long lbl_8054DE24;         // VM stack: slot count

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);          // alloc
extern "C" void fn_800403C4(void* heap, void* p);                      // free
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" long fn_8003101C(void* loader, RND_Stream* a, long* out, long x, long y, long z);
extern "C" void* fn_801B1D9C(unsigned long size, long flag);
extern "C" long fn_801216E8(void* o, long h, void* cur);
extern "C" void fn_801217E8(void* o, void* cur);
extern "C" short fn_8002CC1C(long* h, long n, long f);
extern "C" float fn_8002CE54(long* h, long n, long f);
extern "C" void fn_8002CCDC(long* h, long n, long f, long g);
extern "C" void* fn_80026B40();
extern "C" void fn_800312A4(void* a, void* b, void* fn, long c, long d);
extern "C" long fn_8003C0FC(const char* s);
extern "C" long fn_8003C100(const unsigned short* s);
extern "C" long fn_8007E2C0();                                          // pop long
extern "C" void fn_8007E434(long v);                                    // push long
extern "C" RND_Stream* fn_800F00CC();                                   // pop object

extern "C" long fn_801B24F4() { return 0x80; }

// NONMATCHING: 97% register/stack slot order of the locals and the loader calls (logic verified)
extern "C" void* fn_801B24FC(RND_Stream* a) {
    long h;
    long tmp;
    h = fn_8003101C(lbl_8054DD80, a, &tmp, 0, 0, -1);
    if (h == 0) return 0;
    RND_Desc* o = (RND_Desc*)fn_801B1D9C(a->size, 0);
    h = fn_801216E8(o, h, a->cur);
    if (h == 0) {
        if (o != 0) {
            RND_VFn* vt = *(RND_VFn**)o;
            vt[2](o, 1);
        }
        return 0;
    }
    o->f20 = fn_8002CC1C(&h, 2, 0);
    o->f24 = fn_8002CE54(&h, 2, 0);
    o->f28 = fn_8002CE54(&h, 2, 0);
    o->f2c = fn_8002CE54(&h, 2, 0);
    if (o->f08 != 0) {
        fn_8002CCDC(&h, 2, 0, 0);
        o->f30 = fn_80026B40();
    }
    fn_801217E8(o, a->cur);
    return o;
}

extern "C" long fn_801B262C(long, long y, void* p, void* q) {
    fn_800312A4(p, q, (void*)fn_801B24FC, y, 0);
    return 1;
}

extern "C" void fn_801B266C() {}

extern "C" void fn_801B2670(RND_Stream* a) {
    if (a->base == 0) {
        a->base = (char*)fn_8001CBD8(lbl_804A807C, a->size);
        a->cur = a->base;
    }
}

extern "C" long fn_801B26BC(RND_Stream* a, unsigned long n) {
    unsigned long end = (unsigned long)a->cur + n;
    return end - (unsigned long)a->base <= a->size;
}

// native: pop long -> stream size (the object is the one below it)
extern "C" char* fn_801B26E0(char* pc) {
    long v = fn_8007E2C0();
    RND_Stream* o = fn_800F00CC();
    o->size = v;
    return pc + 4;
}

extern "C" void fn_801B271C(RND_Stream* a) {
    fn_800403C4(lbl_804A807C, a->base);
    a->base = 0;
    a->cur = 0;
}

// native: pop object, free its buffer
extern "C" char* fn_801B2760(char* pc) {
    fn_801B271C(fn_800F00CC());
    return pc + 4;
}

extern "C" long fn_801B2794(RND_Stream* a, long v) {
    fn_801B2670(a);
    if (fn_801B26BC(a, 4) == 0) return 0;
    long w = v;
    memcpy(a->cur, &w, 4);
    a->cur = a->cur + 4;
    return 1;
}

// native: pop long, pop object, put long, push result
extern "C" char* fn_801B2804(char* pc) {
    long v = fn_8007E2C0();
    RND_Stream* o = fn_800F00CC();
    fn_8007E434(fn_801B2794(o, v));
    return pc + 4;
}

extern "C" long fn_801B2848(RND_Stream* a, float f) {
    fn_801B2670(a);
    if (fn_801B26BC(a, 4) == 0) return 0;
    float w = f;
    memcpy(a->cur, &w, 4);
    a->cur = a->cur + 4;
    return 1;
}

// native: pop float (inline VM pop), pop object, put float, push result
// NONMATCHING: 98% register order of the inline VM stack pop (logic verified)
extern "C" char* fn_801B28C0(char* pc) {
    long cnt = lbl_8054DE24;
    long top = lbl_8054DE20;
    lbl_8054DE20 = top - 4;
    cnt -= 1;
    char** slots = lbl_8054DE1C;
    lbl_8054DE24 = cnt;
    float f = *(float*)slots[cnt];
    RND_Stream* o = fn_800F00CC();
    fn_8007E434(fn_801B2848(o, f));
    return pc + 4;
}

extern "C" long fn_801B2938(RND_Stream* a, const char* s) {
    long n = fn_8003C0FC(s) + 1;
    fn_801B2670(a);
    if (fn_801B26BC(a, n) == 0) return 0;
    memcpy(a->cur, s, n);
    a->cur = a->cur + n;
    return 1;
}

// native: pop string address, pop object, put string, push result
extern "C" char* fn_801B29B4(char* pc) {
    long s = fn_8007E2C0();
    RND_Stream* o = fn_800F00CC();
    fn_8007E434(fn_801B2938(o, (const char*)s));
    return pc + 4;
}

extern "C" long fn_801B29F8(RND_Stream* a, MTH_tt_Vector3* v) {
    fn_801B2670(a);
    if (fn_801B26BC(a, 12) == 0) return 0;
    memcpy(a->cur, v, 12);
    a->cur = a->cur + 12;
    return 1;
}

// native: pop vector (inline VM pop), pop object, put vector, push result
// NONMATCHING: 98% register order of the inline VM stack pop (logic verified)
extern "C" char* fn_801B2A64(char* pc) {
    long cnt = lbl_8054DE24;
    long top = lbl_8054DE20;
    lbl_8054DE20 = top - 12;
    cnt -= 1;
    char** slots = lbl_8054DE1C;
    lbl_8054DE24 = cnt;
    MTH_tt_Vector3* v = (MTH_tt_Vector3*)slots[cnt];
    RND_Stream* o = fn_800F00CC();
    fn_8007E434(fn_801B29F8(o, v));
    return pc + 4;
}

extern "C" long fn_801B2AC4(RND_Stream* a, long v) {
    fn_801B2670(a);
    if (fn_801B26BC(a, 4) == 0) return 0;
    long w = v;
    memcpy(a->cur, &w, 4);
    a->cur = a->cur + 4;
    return 1;
}

extern "C" char* fn_801B2B34(char* pc) {
    long v = fn_8007E2C0();
    RND_Stream* o = fn_800F00CC();
    fn_8007E434(fn_801B2AC4(o, v));
    return pc + 4;
}

extern "C" long fn_801B2B78(RND_Stream* a, const unsigned short* s) {
    long n = (fn_8003C100(s) + 1) * 2;
    fn_801B2670(a);
    if (fn_801B26BC(a, n) == 0) return 0;
    memcpy(a->cur, s, n);
    a->cur = a->cur + n;
    return 1;
}

extern "C" char* fn_801B2BF8(char* pc) {
    const unsigned short* s = (const unsigned short*)fn_8007E2C0();
    RND_Stream* o = fn_800F00CC();
    fn_8007E434(fn_801B2B78(o, s));
    return pc + 4;
}

extern "C" long fn_801B2C3C(RND_Stream* a, MTH_tt_Matrix44* m) {
    fn_801B2670(a);
    if (fn_801B26BC(a, 0x40) == 0) return 0;
    memcpy(a->cur, m, 0x40);
    a->cur = a->cur + 0x40;
    return 1;
}

// native: pop matrix (inline VM pop), pop object, put matrix, push result
// NONMATCHING: 98% register order of the inline VM stack pop (logic verified)
extern "C" char* fn_801B2CA8(char* pc) {
    long cnt = lbl_8054DE24;
    long top = lbl_8054DE20;
    lbl_8054DE20 = top - 0x40;
    cnt -= 1;
    char** slots = lbl_8054DE1C;
    lbl_8054DE24 = cnt;
    MTH_tt_Matrix44* m = (MTH_tt_Matrix44*)slots[cnt];
    RND_Stream* o = fn_800F00CC();
    fn_8007E434(fn_801B2C3C(o, m));
    return pc + 4;
}

extern "C" long fn_801B2D08(RND_Stream* a, RND_Blob* b) {
    if (b->len == 0) return 1;
    fn_801B2670(a);
    if (fn_801B26BC(a, b->len) == 0) return 0;
    memcpy(a->cur, b->data, b->len);
    a->cur = a->cur + b->len;
    return 1;
}
