// audio functions of packet D0343 (engine 0x801DBD30-0x801DDD6C, partial): SLib_instanceance child helpers,
// SLib_buffer_history (cluster table, 12-byte entries), SLib_ginsert_3dvolume ctor/Copy, fn_801DDCE0.
// Layouts (raw offsets):
//   SLib_buffer_history: u16 cap +0, u16 count +2, SLib_cluster* data +4.
//   SLib_cluster (12 bytes): file pointer +0, unsigned long offset +4, u16 key +8 (table sorted by key).
//   SLib_instanceance children: count +0x230, child pointer array +0x234, pointer +0x238 (set by fn_801DBF1C).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // engine heap
extern char __vt__21SLib_ginsert_3dvolume[];
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void* fn_802CC540(long);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long fn_801BD388(void*);
extern "C" void fn_801D3CA8(void*);
extern "C" void fn_801E9C3C(void*);
extern "C" void fn_801D3CC8(void*, short);
extern "C" long fn_8003101C(void* res, void* ref, unsigned long* out, unsigned long a, unsigned long b, long c);
extern "C" long fn_801DCC28(void*);
extern "C" void fn_801DDB38(void*, void*);
extern "C" unsigned long fn_8002CCDC(void*, unsigned long, unsigned long, unsigned long);
extern "C" float fn_8002CE54(void*, unsigned long, unsigned long);
extern "C" long fn_80091ED0(void*);
#define U32F(p, o) (*(unsigned long*)((char*)(p) + (o)))

// instance: vtable slot 0x(8+4*n) is method fn (the vtable header takes the first two words)
class SLib;

class SLib_instance {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual float f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    void Update(const SLib* lib);
    void Stop();
    char pad[0x230 - 4];
    unsigned long childCount;                    // +0x230
    SLib_instance** children;                        // +0x234
};

struct SLib_file;

struct SLib_cluster {
    const SLib_file* file;                       // +0
    unsigned long offs;                          // +4
    unsigned short key;                          // +8
};

class SLib_buffer_history {
public:
    SLib_buffer_history();
    bool b_Create(unsigned long n);
    void Destroy();
    void Reset();
    void AddCluster(unsigned long key, unsigned long offs, const SLib_file* file);
    SLib_cluster* pt_GetCluster(unsigned long key);
    unsigned short cap;                          // +0
    unsigned short count;                        // +2
    SLib_cluster* data;                          // +4
};

// per-frame update of an instance: Update, child timers (+0x78 add, +0x7C min), then state 3 waits for the children
// to finish (Stop) and other states start the first child when the owner's SLib_smp flag 0x80 is clear
// NONMATCHING: 98% loop counter and state-compare register choice (logic verified)
extern "C" void fn_801DBD30(SLib_instance* self, const SLib* lib) {
    self->Update(lib);
    long state = U32F(self, 0x14);
    if (state == 2) return;
    unsigned long i = 0;
    for (unsigned long off = 0; i < U32F(self, 0x230); off += 4, i++) {
        SLib_instance* c = ((SLib_instance**)U32F(self, 0x234))[i];
        if (c) {
            U32F(c, 0x78) += U32F(self, 0x78);
            SLib_instance** arr = (SLib_instance**)U32F(self, 0x234);
            unsigned long m = U32F(self, 0x7c);
            SLib_instance* c2 = arr[i];
            unsigned long m2 = U32F(c2, 0x7c);
            if (m < m2) m2 = m;
            U32F(c2, 0x7c) = m2;
        }
    }
    if (state == 3) {
        for (unsigned long i = 0; i < U32F(self, 0x230); i++) {
            SLib_instance* c = ((SLib_instance**)U32F(self, 0x234))[i];
            if (c && fn_80091ED0(c)) return;
        }
        self->Stop();
        return;
    }
    SLib_instance** kids = (SLib_instance**)U32F(self, 0x234);
    if (kids && kids[0] && !(*(unsigned short*)((char*)(void*)U32F(self, 0xc) + 6) & 0x80)) {
        if (!fn_80091ED0(kids[0])) self->f4();
    }
}

// child slot 0x24 on the first child (0 when there is none)
extern "C" float fn_801DBE68(void* self) {
    SLib_instance** arr = *(SLib_instance***)((char*)self + 0x234);
    if (arr) {
        SLib_instance* c = arr[0];
        if (c) return c->f7();
    }
    return 0.0f;
}

// removes self from the children of other (vtable slot 0x3C of other, then the slot is cleared)
// NONMATCHING: 99% argument register order (target copies other before self)
extern "C" void fn_801DBE98(void* self, void* other) {
    SLib_instance* o = (SLib_instance*)other;
    for (unsigned long i = 0; i < o->childCount; i++) {
        if (o->children[i] && (void*)o->children[i] == self) {
            o->f13();
            o->children[i] = 0;
        }
    }
}

extern "C" void fn_801DBF1C(void* self, void* v) {
    *(void**)((char*)self + 0x238) = v;
}

SLib_buffer_history::SLib_buffer_history() {
    cap = 0;
    count = 0;
    data = 0;
}

bool SLib_buffer_history::b_Create(unsigned long n) {
    void* base = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long k;
    if (base) k = ((unsigned long*)base)[*(unsigned long*)(heap + 0x388)];
    else k = 0;
    void* pool = *(void**)(heap + k * 0x2c + 0x3c);
    data = (SLib_cluster*)fn_800400DC(heap, n * 12, pool);
    if (data) { cap = (unsigned short)n; Reset(); return true; }
    return false;
}
void SLib_buffer_history::Destroy() {
    if (data) fn_800403C4(lbl_804A807C, data);
    data = 0;
    cap = 0;
    count = 0;
}

void SLib_buffer_history::Reset() {
    count = 0;
    memset_generic(data, -1, cap * 12);
}

void SLib_buffer_history::AddCluster(unsigned long key, unsigned long offs, const SLib_file* file) {
    data[count].key = (unsigned short)key;
    data[count].file = file;
    data[count].offs = offs;
    count++;
}

// binary search of the cluster table: the entry with the largest key <= key (0 below the first key)
// NONMATCHING: 99% register assignment of lo/hi/mid (logic verified)
SLib_cluster* SLib_buffer_history::pt_GetCluster(unsigned long key) {
    if (count == 0) return 0;
    char* kp = (char*)data + 8;
    unsigned long lo = 0;
    unsigned long hi = count - 1;
    unsigned long mid;
    if (key < *(unsigned short*)kp) return 0;
    if (*(unsigned short*)(kp + hi * 12) < key) return &data[hi];
    while (hi - lo > 1) {
        mid = (lo + hi) >> 1;
        if (key < data[mid].key) hi = mid;
        else lo = mid;
    }
    return &data[lo];
}

struct SLib_ginsert_3dvolume_v {
    char pad[8];
    float f8;
    float fc;
    float f10;
    float f14;
    float f18;
};

class SLib_ginsert_3dvolume {
public:
    SLib_ginsert_3dvolume();
    void Copy(class SLib_ginsert* src);
};

SLib_ginsert_3dvolume::SLib_ginsert_3dvolume() {
    fn_801D3CA8(this);
    *(void**)this = __vt__21SLib_ginsert_3dvolume;
    *(long*)((char*)this + 4) = 2;
    SLib_ginsert_3dvolume_v* v = (SLib_ginsert_3dvolume_v*)this;
    v->fc = 1.0f;
    v->f10 = 1.0f;
    v->f14 = 1.0f;
    v->f18 = 1.0f;
}

// deleting destructor: base dtor with flag 0, then the heap free when flag > 0
extern "C" void* __dt__21SLib_ginsert_3dvolumeFv(void* self, short flag) {
    if (self) {
        fn_801D3CC8(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// parses the four floats (fields +0xC..+0x18) of the ginsert with fn_8002CE54 when fn_8002CCDC reports at least one value
extern "C" unsigned long fn_801DC1E0(SLib_ginsert_3dvolume_v* self, unsigned long v) {
    unsigned long t = v;
    if (fn_8002CCDC(&t, 2, 0, 0) < 1) return t;
    self->fc = fn_8002CE54(&t, 2, 0);
    self->f10 = fn_8002CE54(&t, 2, 0);
    self->f14 = fn_8002CE54(&t, 2, 0);
    self->f18 = fn_8002CE54(&t, 2, 0);
    return t;
}

void SLib_ginsert_3dvolume::Copy(class SLib_ginsert* src) {
    SLib_ginsert_3dvolume_v* d = (SLib_ginsert_3dvolume_v*)this;
    SLib_ginsert_3dvolume_v* s = (SLib_ginsert_3dvolume_v*)src;
    d->fc = s->fc;
    d->f10 = s->f10;
    d->f14 = s->f14;
    d->f18 = s->f18;
    d->f8 = s->f8;
}

extern "C" unsigned long fn_801DC34C(void*, unsigned long) {
    return 0x1c;
}

// loads the resource x (fn_8003101C); when it is there, fn_801DCC28 decides whether fn_801DDB38 runs on it
// NONMATCHING: 97% target keeps the fn_8003101C result in r4 (variable reuse)
extern "C" long fn_801DC354(void* self, void* x) {
    *(unsigned long*)self = *(unsigned long*)((char*)x + 4);
    unsigned long out;
    void* r = (void*)fn_8003101C(*(void**)x, x, &out, 0, 0, -1);
    if (!r) return 0;
    if (fn_801DCC28(self)) {
        fn_801DDB38(self, x);
        return 1;
    }
    return 0;
}

// ORs fn_801BD388 over the pointer array at +0x18 (count +0x14); flag bit 2 at +6 is set once done
extern "C" unsigned long fn_801DDCE0(void* self) {
    char* s = (char*)self;
    if (*(unsigned short*)(s + 6) & 0x2) return 0;
    unsigned long r = 0;
    for (unsigned long i = 0; i < *(unsigned long*)(s + 0x14); i++) {
        void* p = ((void**)*(void***)(s + 0x18))[i];
        if (p) r |= fn_801BD388(p);
    }
    *(unsigned short*)(s + 6) |= 0x2;
    return r;
}
