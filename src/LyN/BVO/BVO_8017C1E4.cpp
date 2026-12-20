// WOL (world object lists, loaded through the LOA/fn_8003101C loader) and its sequence / iterator helpers, 0x8017C1E4-0x8017C9A0.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];          // engine heap (fn_8001CBD8 / fn_800400DC / fn_800403C4)
extern void* lbl_8054DD80;                // world loader (fn_8003101C)
struct Universe_ { char pad[0x0c]; void* x0c; };
struct LOA_tt_Ref;
extern Universe_* lbl_8054DD84;
extern char lbl_8044E0F8[0xF8];           // vtable of the 0x4C sequence object
extern char lbl_8044E230[0x18];           // vtable of WOL
extern "C" void fn_8038E500();            // element callback for fn_800312A4

extern "C" void fn_8038FAE0();
extern "C" void fn_8039E710();                 // takes one pointer argument at the call sites below (cast)
extern "C" void fn_8039E858(void*, void*);
extern "C" void fn_8039E78C(void*, void*);
extern "C" void fn_80025028(void*);
extern "C" void fn_80025044(void*, long);
extern "C" void fn_80025094(void*, unsigned long, unsigned long, long);
extern "C" void fn_80025120(void*);
extern "C" void fn_80025440(void*, const void*);
extern "C" void fn_80120F20(void*);
extern "C" void fn_80120F5C(void*, unsigned long, unsigned long);
extern "C" void fn_801210A4(void*);
extern "C" void fn_8012107C(void*, void*, void*, long);
extern "C" long fn_801216E8(void*, long, void*);
extern "C" void fn_801217E8(void*, void*);
extern "C" void* fn_800400DC(void*, unsigned long, void*);
extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void fn_800403C4(void*, void*);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);
extern "C" unsigned long fn_8003101C(void*, void*, unsigned long*, long, long, long);
extern "C" unsigned long* fn_802CC540(long);
extern "C" long fn_80031E0C(void*);
extern "C" void fn_800312A4();                 // 5- and 6-argument call sites (cast)

// Sequence object: 0x4C bytes. Two 0x14-byte pointer arrays (A at 0x20, B at 0x34): base, stride, cap, count.
struct BVOArr { void* base; unsigned long stride; unsigned long cap; unsigned long count; unsigned long x10; };
struct BVOSeq {
    char pad0[4];                     // 0x00 vptr (lbl_8044E0F8, stored by fn_8017C20C)
    char pad4[4];
    unsigned short n8;                // 0x08 (count read from the WOL stream)
    short s0a;                        // 0x0A (0x30)
    char pad0c[0x0c];
    void* arg18;                      // 0x18
    char pad1c[4];
    BVOArr a;                         // 0x20
    BVOArr b;                         // 0x34
    unsigned char flag48;             // 0x48
    char pad49[3];
};

// Virtual view of the sequence object: slot 0 (vtable +8) is the deleting destructor, slot 25 (+0x6C) creates the copy used by fn_8017C480.
class BVOSeqV {
public:
    virtual ~BVOSeqV();
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6();
    virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12();
    virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18();
    virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual void* s25(void* a, long c);
};

// Element of the sequence arrays (virtual slots 1 and 2 are called by fn_8017C344 / fn_8017C748).
class BVOElem {
public:
    virtual void f0();
    virtual void f1();
    virtual void* f2();
};

// WOL: 0x10 bytes. +0x04 copied from the LOA ref, +0x08 count, +0x0C handle of the loaded list.
// The target stores x4 BEFORE the vptr (and the iterator's fields before its vptr): a polymorphic base class holds
// those words and its inline ctor runs first (the base vptr store is dead and dropped). Stand-in names (WOL_Hdr,
// RefIterator_Hdr); the weak inline base destructors they emit are not in the target.
class WOL_Hdr {
public:
    WOL_Hdr() : x4(0) {}
    virtual ~WOL_Hdr() {}
    unsigned long x4;
};

class WOL : public WOL_Hdr {
public:
    WOL();
    virtual ~WOL();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    static void* operator new(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }
    bool b_IsValid() const;
    void Destroy();
    static WOL* p_Callback_LoadWorldList(LOA_tt_Ref* r);

    class RefIterator_Hdr {
    public:
        RefIterator_Hdr(WOL* w_) : w(w_), idx(0) {}
        virtual ~RefIterator_Hdr() {}
        WOL* w;
        unsigned long idx;
    };

    class RefIterator : public RefIterator_Hdr {
    public:
        RefIterator(const WOL& w);
        virtual ~RefIterator() {}
        static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
        static void* operator new(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }
        void* operator*() const;
    };

    unsigned long x8;
    void* handle;
};

// ---------------------------------------------------------------------------------------------

extern "C" void fn_8017C1E4() {
    fn_8038FAE0();
    fn_8039E710();
}

extern "C" void fn_8017C208() {
}

extern "C" void* fn_8017C20C(void* self) {
    fn_80120F20(self);
    *(void**)self = lbl_8044E0F8;
    fn_80025028((char*)self + 0x20);
    fn_80025028((char*)self + 0x34);
    *(short*)((char*)self + 0x0A) = 0x30;
    return self;
}

extern "C" BVOSeq* fn_8017C260(void* arg0, BVOSeq* arg1) {
    BVOSeq* s;
    if (arg1 != 0) {
        s = arg1;
    } else {
        unsigned long* tbl = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long k = tbl ? tbl[*(unsigned long*)(heap + 0x388)] : 0;
        void* user = *(void**)(heap + k * 0x2c + 0x3c);
        s = (BVOSeq*)fn_800400DC(heap, 0x4c, user);
        if (s != 0) {
            s = (BVOSeq*)fn_8017C20C(s);
        }
    }
    fn_80025120(&s->b);
    fn_80025094(&s->b, 4, 1, 1);
    fn_80025120(&s->a);
    fn_80025094(&s->a, 4, 1, 1);
    s->flag48 = 0;
    s->arg18 = arg0;
    return s;
}

extern "C" BVOSeq* fn_8017C338(void* a, BVOSeq* b, void* c) {
    return fn_8017C260(b, (BVOSeq*)c);
}

extern "C" void fn_8017C344(BVOSeq* self, long a, long b) {
    if (b == 0) {
        long n = self->a.count;
        for (long i = 0; i < n; i++) {
            void* base = self->a.base;
            void* item = *(void**)((char*)base + i * self->a.stride);
            base = ((void* (*)(void*))fn_8039E710)(base);
            fn_8039E858(base, item);
            ((BVOElem*)item)->f1();
        }
        fn_80025120(&self->a);
        fn_80025120(&self->b);
        fn_80120F5C(self, a, b);
        if (a != 0) {
            delete (BVOSeqV*)self;
        }
    }
}

extern "C" void* fn_8017C40C(void* self, short flag) {
    if (self != 0) {
        fn_80025044((char*)self + 0x34, -1);
        fn_80025044((char*)self + 0x20, -1);
        if (flag > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

extern "C" void* fn_8017C478() {
    return 0;
}

extern "C" void* fn_8017C480(void* self, void* a, long b, long c) {
    void* o = ((BVOSeqV*)self)->s25(a, c);
    fn_80025440((char*)o + 0x34, (char*)self + 0x34);
    fn_80025440((char*)o + 0x20, (char*)self + 0x20);
    fn_8012107C(self, a, o, b);
    return o;
}

extern "C" void fn_8017C4F8(void* self) {
    fn_801210A4(self);
    *((unsigned char*)self + 0x48) = 0;
}

extern "C" void fn_8017C52C(void* self) {
    if (*((unsigned char*)self + 0x48) != 0) {
        return;
    }
    *((unsigned char*)self + 0x48) = 1;
}

extern "C" void* fn_8017C544(WOL* w) {
    long spC;
    unsigned long sp8;
    spC = fn_8003101C(lbl_8054DD80, w, &sp8, 0, 0, -1);
    if (spC == 0) {
        return 0;
    }
    BVOSeq* seq = fn_8017C260((void*)(unsigned long)w->x8, 0);
    spC = fn_801216E8(seq, spC, (void*)w->x4);
    if (spC == 0) {
        delete (BVOSeqV*)seq;
        return 0;
    }
    if (seq->n8 >= 1) {
        unsigned long n = fn_8002CCDC(&spC, 2, 0, 0);
        sp8 = n;
        if (n != 0) {
            fn_80025120(&seq->b);
            fn_80025094(&seq->b, 4, sp8, 1);
            fn_80025120(&seq->a);
            fn_80025094(&seq->a, 4, sp8, 1);
            for (unsigned long i = 0; i < sp8; i++) {
                unsigned long r27 = fn_8002CCDC(&spC, 2, 0, 0);
                fn_8002CCDC(&spC, 2, 0, 0);
                seq->b.count = seq->b.count + 1;
                *(unsigned long*)((char*)seq->b.base + (seq->b.count - 1) * seq->b.stride) = r27;
                seq->a.count = seq->a.count + 1;
                void* base = seq->a.base;
                ((void (*)(void*, void*, void (*)(), void*, long, void*))fn_800312A4)(
                    (void*)r27, (char*)base + (seq->a.count - 1) * seq->a.stride, fn_8038E500, lbl_8054DD84->x0c, 0, base);
            }
        }
    }
    fn_801217E8(seq, (void*)w->x4);
    return seq;
}

extern "C" long fn_8017C708(void*, long a2, void* a3, void* a4) {
    ((void (*)(void*, void*, void*, long, long))fn_800312A4)(a3, a4, (void*)fn_8017C544, a2, 0);
    return 1;
}

extern "C" void fn_8017C748(BVOSeq* self) {
    void* elem;
    long n = self->a.count;
    long i;
    for (i = 0; i < n; i++) {
        elem = *(void**)((char*)self->a.base + i * self->a.stride);
        void* r = ((BVOElem*)elem)->f2();
        r = ((void* (*)(void*))fn_8039E710)(r);
        fn_8039E78C(r, elem);
    }
}

extern "C" void fn_8017C7B8() {
}

extern "C" void fn_8017C7BC() {
}

// ---------------------------------------------------------------------------------------------

WOL::WOL() : x8(0), handle(0) {
}

bool WOL::b_IsValid() const {
    return handle != 0;
}

void WOL::Destroy() {
    if (fn_80031E0C(this)) {
        if (handle != 0) {
            fn_800403C4(lbl_804A807C, handle);
        }
        delete this;
    }
}

WOL::~WOL() {
}

WOL* WOL::p_Callback_LoadWorldList(LOA_tt_Ref* r) {
    WOL* w = new WOL;
    w->x4 = ((unsigned long*)r)[1];
    w->handle = (void*)fn_8003101C(lbl_8054DD80, r, &w->x8, 1, 1, -1);
    return w;
}

WOL::RefIterator::RefIterator(const WOL& w) : RefIterator_Hdr((WOL*)&w) {
}

void* WOL::RefIterator::operator*() const {
    return (char*)w->handle + idx * 12;
}

extern "C" WOL::RefIterator* fn_8017C924(WOL* w) {
    return new WOL::RefIterator(*w);
}
