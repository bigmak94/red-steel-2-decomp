// Render object and hash-table helpers at 0x801AB39C-0x801ABEE8.
// RND_Tab = open-addressing hash table of 8-byte entries { val, key } (RND_Tab::empty is the empty-key marker),
// capacity = power of two (mask = size - 1), grown by rehashing (fn_801AB900).
// RND_Holder = { f0, RND_Tab tab } (fn_801AB7D4 reads a stream into it).
// The render object (0x684 bytes, vtable lbl_8054EB58) is built by fn_801ABD50 and fn_801ABE1C.
#include "LyN/lyn.h"

struct RND_Ent { unsigned long val; unsigned long key; };
struct RND_Dat { RND_Ent* data; unsigned long lim; unsigned long count; };
struct RND_Tab { unsigned long empty; RND_Dat dat; unsigned long used; unsigned long shift; unsigned long mask; };
struct RND_Holder { unsigned long f0; RND_Tab tab; };
struct RND_Pair { long a; long b; };

extern char lbl_804A807C[0x480];      // heap manager of the tables
extern char lbl_8054EB58[];           // render object vtable
extern void* lbl_8054DD80;            // resource loader global
extern float lbl_8054FA40;            // 1.2f

typedef void (*RND_VFn)(void*, long);
typedef void* (*RND_Vm3)(void*, void*, void*);

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_80031C30(void* a, void* b);
extern "C" void fn_80120F5C();
extern "C" void fn_80120F20(void* o);
extern "C" void fn_8012107C(void* a, void* b, void* c, void* d);
extern "C" void fn_802A2B3C(void* p);
extern "C" void fn_802A2B44(void* p, float v);
extern "C" void fn_802A2B70(void* p);
extern "C" void fn_802A2B78(void* p);
extern "C" void fn_802A2920(void* p, void* m);
extern "C" void fn_802A4E98(void* p);
extern "C" void fn_802A5A10(void* p);
extern "C" void fn_801AD868(void* a, void* b);
extern "C" void fn_801ADAF4(void* a, void* b);
extern "C" void fn_801AE2C4(void* p);
extern "C" void fn_801210A4(void* p);
extern "C" char* fn_8006D108(OBJ* obj, long, long);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
extern "C" void fn_80038654(MTH_tt_Vector3* out, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
extern "C" void fn_8010FF28(OBJ* obj, MTH_tt_Vector3* v, long a, long b);
extern "C" void fn_8003A818(void* out, char* m);
extern "C" RND_Pair fn_8002B628(void* r, unsigned long key);
extern "C" long fn_8002ACD8(void* r, void* pair, long* out, long a, long b);
extern "C" unsigned long fn_8002CCDC(void* cur, long mode, long a, long b);

extern "C" long fn_801AB670(RND_Tab* t, unsigned long bits, unsigned long val);
extern "C" long fn_801AB70C(RND_Dat* d, unsigned long n);
extern "C" long fn_801AB7D4(RND_Holder* o, void* r);
extern "C" long fn_801AB900(RND_Tab* t, unsigned long key, unsigned long val);
extern "C" long fn_801ABA44(RND_Tab* t, unsigned long key, unsigned long val, unsigned long* out);
extern "C" unsigned long fn_801ABAE0(RND_Tab* t, unsigned long key);
extern "C" void fn_801ABB28(RND_Tab* t);
extern "C" RND_Dat* fn_801ABB48(RND_Dat* d, short n);
extern "C" RND_Tab* fn_801ABBAC(RND_Tab* t, short n);
extern "C" RND_Holder* fn_801ABCB4(RND_Holder* h);
extern "C" RND_Holder* fn_801ABCF0(RND_Holder* h, short n);
extern "C" char* fn_801ABD50(char* x);
extern "C" char* fn_801ABE1C(void* v, char* x);

// NONMATCHING: 91.5% vptr load is scheduled before the argument setup (target loads it from r3 after li r4,1)
extern "C" void fn_801AB39C(void* a, void* b, long flag) {
    if (flag == 0) {
        fn_80120F5C();
        if (b && a) {
            RND_VFn fn = (*(RND_VFn**)a)[2];
            fn(a, 1);
        }
    }
}

inline void* RND_Sub20(void* p) { return &((char*)p)[0x20]; }

// NONMATCHING: 82.7% target keeps only 4 saved GPRs and recomputes the a+0x20 sub-object for each call (CSE differs)
extern "C" void* fn_801AB3FC(void* a, void* b, void* c, void* d) {
    void* x = ((RND_Vm3*)*(void**)a)[27](a, b, d);
    fn_802A2B3C(RND_Sub20(a));
    ((void (*)(void*))fn_802A2B44)(RND_Sub20(x));
    *(unsigned long*)((char*)x + 0xa0) = *(unsigned long*)((char*)a + 0xa0);
    fn_802A2B70(RND_Sub20(a));
    fn_802A2B78(RND_Sub20(x));
    *(unsigned long*)((char*)x + 0xac) = *(unsigned long*)((char*)a + 0xac);
    fn_8012107C(a, b, x, c);
    return x;
}

// NONMATCHING: 91.6% frame is 0x60 instead of 0x70 (local layout) and the 1.2f constant is scheduled differently
extern "C" void fn_801AB48C(void* rp) {
    char* r = (char*)rp;
    char v20[0x30];
    MTH_tt_Vector3 v14;
    MTH_tt_Vector3 v8;
    if ((*(unsigned long*)(r + 0xac) & 0x10) && *(void**)(r + 0xb0)) {
        char* a = fn_8006D108(*(OBJ**)(r + 0x18), 1, 1) + 0x80;
        char* b = fn_8006D108(*(OBJ**)(r + 0xb0), 1, 1) + 0x80;
        fn_80010CE0(&v14, (MTH_tt_Vector3*)b, (MTH_tt_Vector3*)a);
        MTH_M_VecCopy(&v8, (MTH_tt_Vector3*)(fn_8006D108(*(OBJ**)(r + 0x18), 1, 1) + 0x60));
        fn_80038654((MTH_tt_Vector3*)v20, &v14, &v8);
        fn_8010FF28(*(OBJ**)(r + 0x18), (MTH_tt_Vector3*)v20, 1, 1);
    }
    if ((*(unsigned long*)(r + 0xac) & 0x20) && *(void**)(r + 0xb4)) {
        MTH_M_VecCopy(&v14, (MTH_tt_Vector3*)(fn_8006D108(*(OBJ**)(r + 0x18), 1, 1) + 0x50));
        char* c = fn_8006D108(*(OBJ**)(r + 0x18), 1, 1) + 0x80;
        char* d = fn_8006D108(*(OBJ**)(r + 0xb4), 1, 1) + 0x80;
        fn_80010CE0(&v8, (MTH_tt_Vector3*)d, (MTH_tt_Vector3*)c);
        fn_80038654((MTH_tt_Vector3*)v20, &v14, &v8);
        fn_8010FF28(*(OBJ**)(r + 0x18), (MTH_tt_Vector3*)v20, 1, 1);
    }
    if (*(unsigned long*)(r + 0xac) & 0x100) {
        fn_8003A818(v20, fn_8006D108(*(OBJ**)(r + 0x18), 1, 1));
        float k = lbl_8054FA40;
        float s = k * *(float*)(v20 + 0x28);
        ((void (*)(void*, float))fn_802A2B44)(r + 0x20, s);
    }
    fn_802A2920(r + 0x20, fn_8006D108(*(OBJ**)(r + 0x18), 1, 1));
}

extern "C" long fn_801AB644() { return 0x80; }

extern "C" long fn_801AB64C(RND_Holder* o) {
    if (o->f0) return fn_801AB7D4(o, lbl_8054DD80);
    return fn_801AB670(&o->tab, 1, 0);
}

// NONMATCHING: 81% stores/branch order around the grow call differs (compare kept live across the stores)
extern "C" long fn_801AB670(RND_Tab* t, unsigned long bits, unsigned long val) {
    unsigned long shift = 3;
    if (bits > 3) shift = bits;
    unsigned long one = 1;
    t->shift = shift;
    unsigned long cnt = one << shift;
    bool grow = cnt > t->dat.count;
    t->mask = cnt - 1;
    t->empty = val;
    if (grow) fn_801AB70C(&t->dat, cnt);
    t->dat.lim = cnt;
    unsigned long i;
    for (i = 0; i < cnt; i++) {
        RND_Ent* e = (RND_Ent*)((char*)t->dat.data + i * 8);
        e->key = t->empty;
    }
    t->used = 0;
    return (long)(i * 8);
}

extern "C" long fn_801AB70C(RND_Dat* d, unsigned long n) {
    if (n != d->count) {
        if (d->lim > n) d->lim = n;
        void* p = fn_800404E8(lbl_804A807C, d->data, n * 8);
        if (n != 0 && p == 0) return 0;
        d->data = (RND_Ent*)p;
        d->count = n;
    }
    return 1;
}

extern "C" void fn_801AB78C(RND_Tab* x) {
    fn_801AB70C(&x->dat, 0);
    x->dat.data = 0;
    x->shift = 0;
    x->mask = 0;
    x->used = 0;
}

// NONMATCHING: 96.9% locals ordering (frame 0x30 vs 0x40) and bit-count expression scheduling
extern "C" long fn_801AB7D4(RND_Holder* o, void* r) {
    long ret = 0;
    if (o->f0) {
        RND_Pair p = fn_8002B628(r, o->f0);
        if ((unsigned long)(p.a + 0x10000) != 0xFFFF) {
            RND_Pair p2 = p;
            long c;
            long h = fn_8002ACD8(r, &p2, &c, 0, 0);
            if (fn_8002CCDC(&h, 2, 0, 0) == 1) {
                unsigned long n = fn_8002CCDC(&h, 2, 0, 0);
                register unsigned long clz;
                register unsigned long nn = n;
                asm { cntlzw clz, nn }
                unsigned long bits = 0x1f - clz;
                bits += 1;
                fn_801AB670(&o->tab, bits, 0);
                for (unsigned long i = 0; i < n; i++) {
                    unsigned long a = fn_8002CCDC(&h, 2, 0, 0);
                    unsigned long b = fn_8002CCDC(&h, 2, 0, 0);
                    fn_801AB900(&o->tab, a, b);
                }
            }
            ret = 1;
        }
    }
    return ret;
}

// NONMATCHING: 99.6% loop index register swap
extern "C" long fn_801AB900(RND_Tab* t, unsigned long key, unsigned long val) {
    if (t->dat.lim * 3 < t->used * 4) {
        RND_Tab tmp;
        fn_801ABB28(&tmp);
        fn_801AB670(&tmp, t->shift + 1, t->empty);
        unsigned long n = t->dat.lim;
        unsigned long i;
        for (i = 0; i < n; i++) {
            RND_Ent* e = t->dat.data + i;
            if (e->key != t->empty) {
                unsigned long idx;
                fn_801ABA44(&tmp, e->key, e->val, &idx);
                tmp.used++;
            }
        }
        RND_Ent* old = t->dat.data;
        t->dat.data = tmp.dat.data;
        tmp.dat.data = old;
        fn_80031C30(&t->dat.lim, &tmp.dat.lim);
        fn_80031C30(&t->dat.count, &tmp.dat.count);
        fn_80031C30(&t->used, &tmp.used);
        fn_80031C30(&t->shift, &tmp.shift);
        fn_80031C30(&t->mask, &tmp.mask);
        fn_801ABBAC(&tmp, -1);
    }
    unsigned long idx;
    if (fn_801ABA44(t, key, val, &idx)) {
        t->used++;
        return 1;
    }
    return 0;
}

extern "C" long fn_801ABA44(RND_Tab* t, unsigned long key, unsigned long val, unsigned long* out) {
    RND_Ent* base;
    unsigned long idx = fn_801ABAE0(t, key);
    base = t->dat.data;
    RND_Ent* e = base + idx;
    for (;;) {
        if (e->key == t->empty) {
            e->key = key;
            e->val = val;
            *out = idx;
            return 1;
        }
        if (e->key == key) {
            e->val = val;
            *out = idx;
            return 0;
        }
        idx = (idx + 1) & t->mask;
        e = base + idx;
    }
}

// NONMATCHING: 99.4% the two shifts are scheduled in the opposite order
extern "C" unsigned long fn_801ABAE0(RND_Tab* t, unsigned long key) {
    unsigned long h = ~key;
    h += key << 15;
    h ^= h >> 12;
    h += h << 2;
    h ^= h >> 4;
    unsigned long q = h << 3;
    unsigned long p = h << 11;
    unsigned long x = p + h;
    h = q + x;
    h ^= h >> 16;
    return t->mask & h;
}

extern "C" void fn_801ABB28(RND_Tab* t) {
    t->dat.data = 0;
    t->dat.lim = 0;
    t->dat.count = 0;
    t->used = 0;
    t->shift = 0;
    t->mask = 0;
}

extern "C" RND_Dat* fn_801ABB48(RND_Dat* d, short n) {
    if (d) {
        fn_801AB70C(d, 0);
        d->data = 0;
        if (n > 0) fn_800403C4(lbl_804A807C, d);
    }
    return d;
}

extern "C" RND_Tab* fn_801ABBAC(RND_Tab* t, short n) {
    if (t) {
        fn_801ABB48(&t->dat, -1);
        if (n > 0) fn_800403C4(lbl_804A807C, t);
    }
    return t;
}

// NONMATCHING: 91.2% target re-reads the key after the probe loop (extra compare)
extern "C" long fn_801ABC0C(RND_Holder* x, unsigned long key, unsigned long* out) {
    unsigned long idx = fn_801ABAE0(&x->tab, key);
    unsigned long empty = x->tab.empty;
    RND_Ent* base = x->tab.dat.data;
    RND_Ent* e = base + idx;
    while (e->key != empty && e->key != key) {
        idx = (idx + 1) & x->tab.mask;
        e = base + idx;
    }
    if (e->key == empty) e = 0;
    if (e) {
        *out = e->val;
        return 1;
    }
    return 0;
}

extern "C" RND_Holder* fn_801ABCB4(RND_Holder* h) {
    h->f0 = 0;
    fn_801ABB28(&h->tab);
    return h;
}

extern "C" RND_Holder* fn_801ABCF0(RND_Holder* h, short n) {
    if (h) {
        fn_801AB78C(&h->tab);
        fn_801ABBAC(&h->tab, -1);
        if (n > 0) fn_802A5A10(h);
    }
    return h;
}

// NONMATCHING: 99.2% float constant scheduling in the stores
extern "C" char* fn_801ABD50(char* x) {
    fn_80120F20(x);
    *(void**)x = lbl_8054EB58;
    fn_802A4E98(x + 0x20);
    fn_801AD868(x + 0x22c, x);
    *(long*)(x + 0x638) = 10;
    *(float*)(x + 0x630) = 10.0f;
    *(float*)(x + 0x634) = 0.97f;
    *(float*)(x + 0x63c) = 0.05f;
    *(float*)(x + 0x640) = 0.0f;
    *(float*)(x + 0x644) = 0.0f;
    *(float*)(x + 0x648) = 0.4f;
    *(long*)(x + 0x64c) = 3;
    *(long*)(x + 0x650) = 0;
    *(float*)(x + 0x654) = 1.0f;
    *(long*)(x + 0x658) = 1;
    *(long*)(x + 0x65c) = 0;
    *(long*)(x + 0x660) = 0;
    *(long*)(x + 0x664) = 0;
    *(long*)(x + 0x668) = 0;
    *(short*)(x + 0x66c) = 0;
    *(short*)(x + 0xa) = 0x3e;
    *(long*)(x + 0x674) = 0;
    *(long*)(x + 0x678) = 0;
    *(long*)(x + 0x670) = 0;
    return x;
}

extern "C" char* fn_801ABE1C(void* v, char* x) {
    char* p;
    if (x != 0) {
        p = x;
    } else {
        p = (char*)fn_8001CBD8(lbl_804A807C, 0x684);
        if (p) p = fn_801ABD50(p);
    }
    *(void**)(p + 0x18) = v;
    fn_801ADAF4(p + 0x22c, p + 0x630);
    return p;
}

extern "C" char* fn_801ABE8C(void* a, void* b, char* c) {
    return fn_801ABE1C(b, c);
}

extern "C" void fn_801ABE98(char* x) {
    fn_801ADAF4(x + 0x22c, x + 0x630);
}

extern "C" void fn_801ABEA8(char* x) {
    fn_801AE2C4(x + 0x22c);
    fn_801210A4(x);
}

extern "C" long fn_801ABEE0() { return 0x80; }
