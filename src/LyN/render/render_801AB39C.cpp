// Render object and hash-table helpers at 0x801AB39C-0x801ABEE8.
// RND_Tab = open-addressing hash table of 8-byte entries { val, key } (RND_Tab::empty is the empty-key marker),
// capacity = power of two (mask = size - 1), grown by rehashing (fn_801AB900).
// RND_Holder = { f0, RND_Tab tab } (fn_801AB7D4 reads a stream into it).
// The render object (0x684 bytes, vtable lbl_8044EB58) is built by fn_801ABD50 and fn_801ABE1C.
#include "LyN/lyn.h"

struct RND_Ent { unsigned long val; unsigned long key; };
struct RND_Dat { RND_Ent* data; unsigned long lim; unsigned long count; };
struct RND_Tab { unsigned long empty; RND_Dat dat; unsigned long used; unsigned long shift; unsigned long mask; };
struct RND_Holder { unsigned long f0; RND_Tab tab; };
struct RND_Pair { long a; long b; };

extern char lbl_804A807C[0x480];      // heap manager of the tables
extern char lbl_8044EB58[];           // render object vtable
extern void* lbl_8054DD80;            // resource loader global
extern float lbl_8054FA40;            // 1.2f

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_80031C30(void* a, void* b);
extern "C" void fn_80120F5C(void* self, long flag);
extern "C" void fn_80120F20(void* o);
extern "C" void fn_8012107C(void* a, void* b, void* c, void* d);
extern "C" float fn_802A2B3C(void* p);          // view: get float at +0x84
extern "C" void fn_802A2B44(void* p, float v);   // view: set +0x84 (clamped)
extern "C" float fn_802A2B70(void* p);          // view: get float at +0x88
extern "C" void fn_802A2B78(void* p, float v);   // view: set +0x88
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
extern "C" long fn_8002ACD8(void* r, RND_Pair pos, long* out, long a, long b);
extern "C" unsigned long fn_8002CCDC(void* cur, long mode, long a, long b);

extern "C" void fn_801AB670(RND_Tab* t, unsigned long bits, unsigned long val);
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

// Virtual slot at vtable offset 8 (first virtual) = deleting destructor with flag 1.
struct RND_Del { virtual void Dtor(long flag); };

extern "C" void fn_801AB39C(void* a, void* b, long flag) {
    if (flag == 0) {
        fn_80120F5C(a, (long)b);
        if (b && a) {
            ((RND_Del*)a)->Dtor(1);
        }
    }
}

// Camera object: view sub-object at +0x20, flags words at +0xA0 / +0xAC.
struct RND_Cam { char pad0[0x20]; char view[0x80]; unsigned long fa0; char pad_a4[0x8]; unsigned long fac; };

// Dispatch view of the camera object: vtable slot 0x6C (= 8 + 4*25) creates the duplicate.
struct RND_CamV {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual RND_Cam* Dup(void* obj, void* mdf);
};

// R4: CAM::po_Duplicate(OBJ*, unsigned long, MDF*): virtual slot 0x6C creates the copy, then the two view
// floats (+0x84 clamped, +0x88) and the flag words are copied and fn_8012107C finishes the duplicate.
extern "C" RND_Cam* fn_801AB3FC(RND_Cam* self, void* obj, void* flags, void* mdf) {
    RND_Cam* x = ((RND_CamV*)self)->Dup(obj, mdf);
    fn_802A2B44(x->view, fn_802A2B3C(self->view));
    x->fa0 = self->fa0;
    fn_802A2B78(x->view, fn_802A2B70(self->view));
    x->fac = self->fac;
    fn_8012107C(self, obj, x, flags);
    return x;
}

// NONMATCHING: 99.9% one float register: the 1.2f product's second operand is loaded into f2 instead of f0
// (logic verified: local 0x40-byte matrix at +0x20 holds both the vector results and fn_8003A818's output)
extern "C" void fn_801AB48C(void* rp) {
    char* r = (char*)rp;
    MTH_tt_Matrix44 m;
    MTH_tt_Vector3 v14;
    MTH_tt_Vector3 v8;
    if ((*(unsigned long*)(r + 0xac) & 0x10) && *(void**)(r + 0xb0)) {
        char* a = fn_8006D108(*(OBJ**)(r + 0x18), 1, 1) + 0x80;
        char* b = fn_8006D108(*(OBJ**)(r + 0xb0), 1, 1) + 0x80;
        fn_80010CE0(&v14, (MTH_tt_Vector3*)b, (MTH_tt_Vector3*)a);
        MTH_tt_Vector3* s = (MTH_tt_Vector3*)(fn_8006D108(*(OBJ**)(r + 0x18), 1, 1) + 0x60);
        MTH_M_VecCopy(&v8, s);
        fn_80038654((MTH_tt_Vector3*)&m, &v14, &v8);
        fn_8010FF28(*(OBJ**)(r + 0x18), (MTH_tt_Vector3*)&m, 1, 1);
    }
    if ((*(unsigned long*)(r + 0xac) & 0x20) && *(void**)(r + 0xb4)) {
        MTH_tt_Vector3* s = (MTH_tt_Vector3*)(fn_8006D108(*(OBJ**)(r + 0x18), 1, 1) + 0x50);
        MTH_M_VecCopy(&v14, s);
        char* c = fn_8006D108(*(OBJ**)(r + 0x18), 1, 1) + 0x80;
        char* d = fn_8006D108(*(OBJ**)(r + 0xb4), 1, 1) + 0x80;
        fn_80010CE0(&v8, (MTH_tt_Vector3*)d, (MTH_tt_Vector3*)c);
        fn_80038654((MTH_tt_Vector3*)&m, &v14, &v8);
        fn_8010FF28(*(OBJ**)(r + 0x18), (MTH_tt_Vector3*)&m, 1, 1);
    }
    if (*(unsigned long*)(r + 0xac) & 0x100) {
        fn_8003A818(&m, fn_8006D108(*(OBJ**)(r + 0x18), 1, 1));
        float k = lbl_8054FA40;
        k *= m.m[2][2];
        fn_802A2B44(r + 0x20, k);
    }
    fn_802A2920(r + 0x20, fn_8006D108(*(OBJ**)(r + 0x18), 1, 1));
}

extern "C" long fn_801AB644() { return 0x80; }

extern "C" long fn_801AB64C(RND_Holder* o) {
    if (o->f0) return fn_801AB7D4(o, lbl_8054DD80);
    return ((long (*)(RND_Tab*, unsigned long, unsigned long))fn_801AB670)(&o->tab, 1, 0);
}

// R4: TOOhash<ulong, ulong, 4>::Create(bits, empty): capacity = 1 << max(bits, 3), every key = empty.
// Returns nothing (r3 is left as the loop's byte offset); fn_801AB64C tail-calls it as if it returned a value.
extern "C" void fn_801AB670(RND_Tab* t, unsigned long bits, unsigned long val) {
    unsigned long shift = 3;
    if (bits > 3) shift = bits;
    t->shift = shift;
    unsigned long n = 1 << shift;
    t->mask = n - 1;
    t->empty = val;
    if (n > t->dat.count) fn_801AB70C(&t->dat, n);
    t->dat.lim = n;
    for (unsigned long i = 0; i < n; i++) t->dat.data[i].key = t->empty;
    t->used = 0;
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

// By-value RND_Pair arguments are passed by reference to a stack copy (fn_8002ACD8). Locals are declared
// up front (n, i, a, ret, b, p) in the register order of the original; `p = f()` assigned, not initialised.
extern "C" long fn_801AB7D4(RND_Holder* o, void* r) {
    unsigned long n;
    unsigned long i;
    unsigned long a;
    long ret;
    unsigned long b;
    RND_Pair p;
    ret = 0;
    if (o->f0) {
        p = fn_8002B628(r, o->f0);
        if ((unsigned long)(p.a + 0x10000) != 0xFFFF) {
            long c;
            long h = fn_8002ACD8(r, p, &c, 0, 0);
            if (fn_8002CCDC(&h, 2, 0, 0) == 1) {
                n = fn_8002CCDC(&h, 2, 0, 0);
                unsigned long bits = 0x1f - __cntlzw(n);
                bits += 1;
                fn_801AB670(&o->tab, bits, 0);
                for (i = 0; i < n; i++) {
                    a = fn_8002CCDC(&h, 2, 0, 0);
                    b = fn_8002CCDC(&h, 2, 0, 0);
                    fn_801AB900(&o->tab, a, b);
                }
            }
            ret = 1;
        }
    }
    return ret;
}

extern "C" long fn_801AB900(RND_Tab* t, unsigned long key, unsigned long val) {
    unsigned long idx;
    if (t->dat.lim * 3 < t->used * 4) {
        RND_Tab tmp;
        fn_801ABB28(&tmp);
        fn_801AB670(&tmp, t->shift + 1, t->empty);
        unsigned long i;
        unsigned long n = t->dat.lim;
        for (i = 0; i < n; i++) {
            RND_Ent* e = t->dat.data + i;
            if (e->key != t->empty) {
                unsigned long idx2;
                fn_801ABA44(&tmp, e->key, e->val, &idx2);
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

extern "C" unsigned long fn_801ABAE0(RND_Tab* t, unsigned long key) {
    unsigned long h = ~key;
    h += key << 15;
    h ^= h >> 12;
    h += h << 2;
    h ^= h >> 4;
    h = h + (h << 3) + (h << 11);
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

// Probe loop of RND_Tab (find key -> *out). The volatile reads reproduce the original's reloads of the data
// pointer inside the loop and of the entry key after it (no CSE across the loop).
extern "C" long fn_801ABC0C(RND_Holder* x, unsigned long key, unsigned long* out) {
    unsigned long idx = fn_801ABAE0(&x->tab, key);
    unsigned long empty = x->tab.empty;
    RND_Ent* e = x->tab.dat.data + idx;
    while (e->key != empty && e->key != key) {
        idx = (idx + 1) & x->tab.mask;
        e = *(RND_Ent* volatile*)&x->tab.dat.data + idx;
    }
    RND_Ent* res;
    if (*(volatile unsigned long*)&e->key != empty) res = e; else res = 0;
    if (res) {
        *out = res->val;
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

extern "C" char* fn_801ABD50(char* x) {
    fn_80120F20(x);
    *(void**)x = lbl_8044EB58;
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
