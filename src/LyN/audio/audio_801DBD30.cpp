// audio functions of packet D0343 (engine 0x801DBD30-0x801DDD6C, partial): SLib_instanceance child helpers,
// SLib_buffer_history (cluster table, 12-byte entries), SLib_ginsert_3dvolume ctor/Copy, fn_801DDCE0.
// Layouts (raw offsets):
//   SLib_buffer_history: u16 cap +0, u16 count +2, SLib_cluster* data +4.
//   SLib_cluster (12 bytes): file pointer +0, unsigned long offset +4, u16 key +8 (table sorted by key).
//   SLib_instanceance children: count +0x230, child pointer array +0x234, pointer +0x238 (set by fn_801DBF1C).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // engine heap
extern void* lbl_8054E004;                       // sound manager
extern float lbl_8054F320;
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
extern "C" long fn_801DCC28(void* self, void* stream);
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
    SLib_ginsert_3dvolume* po_Duplicate();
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

// generic vtable view for calls through slot 0x14 (index 3: Copy of SLib_ginsert_3dvolume, method of other sub-objects)
class SLib_vcall4 {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3(void* arg);
};

extern "C" void* __ct__21SLib_ginsert_3dvolumeFv(void* self);

// allocates a 0x1C-byte ginsert in the pool of the current heap entry, constructs it and copies this into it
SLib_ginsert_3dvolume* SLib_ginsert_3dvolume::po_Duplicate() {
    void* base = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long k;
    if (base) k = ((unsigned long*)base)[*(unsigned long*)(heap + 0x388)];
    else k = 0;
    void* pool = *(void**)(heap + k * 0x2c + 0x3c);
    void* p = fn_800400DC(heap, 0x1c, pool);
    SLib_ginsert_3dvolume* r = (SLib_ginsert_3dvolume*)p;
    if (p) r = (SLib_ginsert_3dvolume*)__ct__21SLib_ginsert_3dvolumeFv(p);
    ((SLib_vcall4*)r)->s3(this);     // Copy
    return r;
}

extern "C" unsigned long fn_801DC34C(void*, unsigned long) {
    return 0x1c;
}

// loads the resource x (fn_8003101C); when it is there, fn_801DCC28 decides whether fn_801DDB38 runs on it
extern "C" long fn_801DC354(void* self, void* x) {
    *(unsigned long*)self = *(unsigned long*)((char*)x + 4);
    unsigned long out;
    void* r = (void*)fn_8003101C(*(void**)x, x, &out, 0, 0, -1);
    if (!r) return 0;
    if (fn_801DCC28(self, r)) {
        fn_801DDB38(self, x);
        return 1;
    }
    return 0;
}

// clears the +0xF4 object: when set, fn_801E9C3C runs on the engine heap pointer first; then the virtual method
// in slot 0x14 of the vtable found at +0xC of self is called with self
// NONMATCHING: 90% vtable load scheduled before the this copy (logic verified)
extern "C" void fn_801DC3DC(void* self) {
    char* s = (char*)self;
    if (*(void**)(s + 0xf4) != 0) fn_801E9C3C(lbl_8054E004);
    *(void**)(s + 0xf4) = 0;
    ((void (*)(void*))((void**)(*(void**)(s + 0xc)))[5])(self);
}

extern "C" unsigned long fn_801D2068(void* wave, unsigned long* outSize);

// per-frame refresh of the sample table: entries (stride 4) whose ref at +8 is empty are released (the ref slot is
// cleared and the 0x18-stride sample gets the constant lbl_8054F320); with mode 2/3/8 the refs of type 1 with a
// payload are passed to fn_801D2068; then (when flag bit 0 is clear) the flags are set and the samples' +4 floats
// are copied to the output array at +0x3C
// NONMATCHING: 95% register allocation of the loop counters (logic verified)
extern "C" void fn_801DC434(void* self) {
    char* s = (char*)self;
    unsigned long k = 0;
    unsigned long so = 0;
    unsigned long ro = 0;
    float f31 = lbl_8054F320;
    unsigned long zero = ro;
    while (k < *(unsigned long*)(s + 0x14)) {
        void* r = *(void**)(*(char**)(s + 0x18) + ro);
        if (r && *(unsigned long*)((char*)r + 8) == 0) {
            fn_801E9C3C(lbl_8054E004);
            *(void**)(*(char**)(s + 0x18) + ro) = (void*)zero;
            *(float*)(*(char**)(s + 0x1c) + so) = f31;
        }
        k++;
        so += 0x18;
        ro += 4;
    }
    unsigned long mode = *(unsigned long*)(s + 0x10);
    if (mode == 2 || mode == 3 || mode == 8) {
        unsigned long k2 = 0;
        unsigned long ro2 = 0;
        while (k2 < *(unsigned long*)(s + 0x14)) {
            void* r = *(void**)(*(char**)(s + 0x18) + ro2);
            if (r && *(unsigned short*)((char*)r + 4) == 1 && *(void**)((char*)r + 8) != 0) {
                fn_801D2068(*(void**)((char*)r + 8), 0);
            }
            k2++;
            ro2 += 4;
        }
    }
    unsigned long flags = *(unsigned long*)(s + 0x2c);
    if ((flags & 1) == 0) {
        *(unsigned long*)(s + 0x30) = 0;
        *(unsigned long*)(s + 0x34) = 0;
        *(unsigned long*)(s + 0x2c) = flags | 0x80000000;
        *(unsigned short*)(s + 0xe4) = 0;
        if (*(void**)(s + 0x3c) != 0) {
            unsigned long i = 0;
            unsigned long oo = 0;
            so = 0;
            while (i < *(unsigned long*)(s + 0x14)) {
                *(float*)(*(char**)(s + 0x3c) + oo) = *(float*)(*(char**)(s + 0x1c) + so + 4);
                i++;
                so += 0x18;
                oo += 4;
            }
        }
    }
}

extern "C" void fn_800312A4(void* a, void* dst, void (*cb)(), unsigned long kind, unsigned long flag);
extern "C" void fn_801E98B0();
extern "C" unsigned long fn_801BCC30(void* self);
extern "C" void PostRequest__13SLib_prefetchFUlUlUlUl(void* self, unsigned long a, unsigned long b, unsigned long c, unsigned long d);
extern void* lbl_8054DD80;

extern "C" unsigned long u_GetRAMSize__13SLib_aux_sendCFUl(void* self, unsigned long a);
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void* memset(void* p, int c, unsigned long n);

// vtable of the 0x4C-array objects: slot 0x18 is u_GetRAMSize (see fn_801DC34C)
class SLib_sizable {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned long u_GetRAMSize(unsigned long a) const;
};

extern "C" void fn_801CB1AC(void* self);
extern "C" void fn_801DC434(void* self);
extern "C" void* fn_801CB6C4(void* self, unsigned short key);
extern "C" void* fn_802AB9F8(void* dst, void* src, unsigned long n);
extern "C" void* __dt__13SLib_aux_sendFv(void* self, short flag);
extern "C" void Copy__13SLib_aux_sendFPC13SLib_aux_send(void* self, void* src);
extern "C" void* po_Duplicate__13SLib_aux_sendCFv(void* self);
extern float lbl_8054F060;

// virtual entries of the objects held in the +0x4C table: 0 deleting dtor, 1 clone, 2 copy-from
class SLib_node_ {
public:
    virtual void v0(short flag);
    virtual SLib_node_* v1();
    virtual void v2(void* src);
};

// per-update sync of this object with its source (+0xF4): the fields flagged in +0xF8 are copied, the child tables
// (+0x4C entries keyed by their u16 at +6, +0xCC slots for the four aux senders, +0x13C/+0x13E masks) are rebuilt,
// the float sum of the samples is taken, then fn_801DC434 runs and bit 0 of +6 marks the object done
// NONMATCHING: 92% logic verified block by block; register allocation and the table-scan loop shape differ
extern "C" void fn_801DC5B8(void* self) {
    char* s = (char*)self;
    if (*(unsigned short*)(s + 6) & 1) return;
    if (*(char**)(s + 0xf4) != 0) {
        unsigned long nf8 = ~*(unsigned long*)(s + 0xf8);
        unsigned short f6 = *(unsigned short*)(s + 6);
        if (nf8 & 0x400000) *(unsigned short*)(s + 6) = (unsigned short)((f6 & ~0x19c) | (*(unsigned short*)((*(char**)(s + 0xf4)) + 6) & 0x198));
        if (nf8 & 0x80) *(unsigned long*)(s + 0x10) = *(unsigned long*)((*(char**)(s + 0xf4)) + 0x10);
        if (nf8 & 0x100) *(unsigned long*)(s + 0x20) = *(unsigned long*)((*(char**)(s + 0xf4)) + 0x20);
        if (nf8 & 0x200) *(unsigned long*)(s + 0x24) = *(unsigned long*)((*(char**)(s + 0xf4)) + 0x24);
        if (nf8 & 0x400) *(unsigned long*)(s + 0x28) = *(unsigned long*)((*(char**)(s + 0xf4)) + 0x28);
        if (nf8 & 0x800) *(unsigned long*)(s + 0x2c) = *(unsigned long*)((*(char**)(s + 0xf4)) + 0x2c);
        if (nf8 & 0x4) *(unsigned long*)(s + 0x40) = *(unsigned long*)((*(char**)(s + 0xf4)) + 0x40);
        if (nf8 & 0x1000) *(unsigned long*)(s + 0x44) = *(unsigned long*)((*(char**)(s + 0xf4)) + 0x44);
        if (nf8 & 0x2000) *(unsigned long*)(s + 0x48) = *(unsigned long*)((*(char**)(s + 0xf4)) + 0x48);
        if (nf8 & 0x4000) *(float*)(s + 0xdc) = *(float*)((*(char**)(s + 0xf4)) + 0xdc);
        if (nf8 & 0x8000) *(short*)(s + 0xe0) = *(short*)((*(char**)(s + 0xf4)) + 0xe0);
        if (nf8 & 0x10000) *(short*)(s + 0xe2) = *(short*)((*(char**)(s + 0xf4)) + 0xe2);
        if (nf8 & 0x20000) *(unsigned long*)(s + 0xe8) = *(unsigned long*)((*(char**)(s + 0xf4)) + 0xe8);
        if (nf8 & 0x10) *(unsigned long*)(s + 0xf0) = *(unsigned long*)((*(char**)(s + 0xf4)) + 0xf0);
        if (nf8 & 0x1000000) *(unsigned long*)(s + 0xec) = *(unsigned long*)((*(char**)(s + 0xf4)) + 0xec);
        fn_801CB1AC(self);
        for (unsigned long i = 0; i < 0x20; i++) {
            if (!*(char**)(*(char**)(s + 0xf4) + 0x4c + i * 4)) continue;
            unsigned char key = (unsigned char)*(unsigned short*)((*(char**)(*(char**)(s + 0xf4) + 0x4c + i * 4)) + 6);
            unsigned long idx = 0;
            while (idx < 0x20 && (unsigned char)s[0x11c + idx] != key) idx++;
            if (idx < 0x20) continue;
            bool matched = false;
            for (unsigned long k = 0; k < 0x20; k++) {
                if ((unsigned char)s[0xfc + k] == key) {
                    SLib_node_* p = (SLib_node_*)fn_801CB6C4(self, (unsigned short)idx);
                    if (p) {
                        for (unsigned long m = 0; m < 0x20; m++) {
                            void* slot = *(void**)(s + 0x4c + m * 4);
                            if (!slot) break;
                            if (*(unsigned short*)((char*)slot + 6) == *(unsigned short*)((*(char**)(*(char**)(s + 0xf4) + 0x4c + i * 4)) + 6)) {
                                ((SLib_node_*)slot)->v0(1);
                                fn_802AB9F8(s + 0x4c + m * 4, s + 0x4c + (m + 1) * 4, (0x1f - m) * 4);
                                break;
                            }
                        }
                    }
                    matched = true;
                    break;
                }
            }
            if (!matched) {
                SLib_node_* p2 = (SLib_node_*)fn_801CB6C4(self, *(unsigned short*)((*(char**)(*(char**)(s + 0xf4) + 0x4c + i * 4)) + 6));
                if (p2) {
                    p2->v2(*(void**)(*(char**)(s + 0xf4) + 0x4c + i * 4));
                } else {
                    for (unsigned long m = 0; m < 0x20; m++) {
                        if (*(void**)(s + 0x4c + m * 4) == 0) {
                            *(void**)(s + 0x4c + m * 4) = ((SLib_node_*)*(void**)(*(char**)(s + 0xf4) + 0x4c + i * 4))->v1();
                            break;
                        }
                    }
                }
            }
        }
        for (unsigned long k = 0; k < 4; k++) {
            unsigned long bit = 1UL << k;
            if ((*(unsigned short*)(s + 0x13c) & bit) == 0) {
                if (*(unsigned short*)(s + 0x13e) & bit) {
                    void* cc = *(void**)(s + 0xcc + k * 4);
                    if (cc) __dt__13SLib_aux_sendFv(cc, 1);
                    *(void**)(s + 0xcc + k * 4) = 0;
                } else {
                    void* sc = *(void**)((*(char**)(s + 0xf4)) + 0xcc + k * 4);
                    if (sc) {
                        void* mine = *(void**)(s + 0xcc + k * 4);
                        if (mine) Copy__13SLib_aux_sendFPC13SLib_aux_send(mine, sc);
                        else *(void**)(s + 0xcc + k * 4) = po_Duplicate__13SLib_aux_sendCFv(sc);
                    } else {
                        void* cc = *(void**)(s + 0xcc + k * 4);
                        if (cc) __dt__13SLib_aux_sendFv(cc, 1);
                        *(void**)(s + 0xcc + k * 4) = 0;
                    }
                }
            }
        }
    }
    if (*(void**)(s + 0x3c) != 0) {
        *(float*)(s + 0x38) = lbl_8054F060;
        unsigned long i = 0;
        unsigned long so = 0;
        unsigned long oo = 0;
        while (i < *(unsigned long*)(s + 0x14)) {
            char* e = *(char**)(s + 0x1c) + so;
            i++;
            so += 0x18;
            *(float*)(s + 0x38) = *(float*)(s + 0x38) + *(float*)(e + 4);
            *(float*)(*(char**)(s + 0x3c) + oo) = *(float*)(e + 4);
            oo += 4;
        }
    }
    fn_801DC434(self);
    *(unsigned short*)(s + 6) = (unsigned short)(*(unsigned short*)(s + 6) | 1);
}

// RAM size of the filter: 0x144 + 0x1C per entry, +4 per entry when +0x3C is set, the four objects at +0xCC, the
// 32 objects at +0x4C (virtual u_GetRAMSize), and when a[0] is set, every distinct object of the +0x18 table (found
// through a temporary table on the heap) adds its slot 0x2C result (the object keeps its vtable at +0xC)
// NONMATCHING: 92% register allocation and frame size (logic verified)
extern "C" unsigned long fn_801DCA88(void* self, unsigned long arg1) {
    char* s = (char*)self;
    unsigned long total = *(unsigned long*)(s + 0x14) * 4 + 0x144;
    total += *(unsigned long*)(s + 0x14) * 0x18;
    if (*(void**)(s + 0x3c) != 0) total += *(unsigned long*)(s + 0x14) * 4;
    for (unsigned long i = 0; i < 4; i++) {
        void* o = *(void**)(s + 0xcc + i * 4);
        if (o) total += u_GetRAMSize__13SLib_aux_sendCFUl(o, arg1);
    }
    for (unsigned long i = 0; i < 0x20; i++) {
        SLib_sizable* o = *(SLib_sizable**)(s + 0x4c + i * 4);
        if (o) total += o->u_GetRAMSize(arg1);
    }
    if (arg1 != 0) {
        void** tmp = (void**)fn_80040290(lbl_804A807C, *(unsigned long*)(s + 0x14) * 4);
        memset(tmp, 0, *(unsigned long*)(s + 0x14) * 4);
        unsigned long cnt = 0;
        for (unsigned long i = 0; i < *(unsigned long*)(s + 0x14); i++) {
            void* e = ((void**)*(void**)(s + 0x18))[i];
            if (e) {
                unsigned long j = 0;
                while (j < cnt) {
                    if (tmp[j] == e) break;
                    j++;
                }
                if (j == cnt) {
                    tmp[cnt] = e;
                    cnt++;
                    total += ((unsigned long (*)(void*, unsigned long))((void**)*(void**)((char*)e + 0xc))[11])(e, 1);
                }
            }
        }
        fn_80040488(lbl_804A807C, tmp);
    }
    return total;
}


extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" short fn_8002CC1C(void* s, unsigned long, unsigned long);
extern "C" unsigned long fn_8002CCDC(void* s, unsigned long, unsigned long, unsigned long);
extern "C" long fn_8002CD98(void* s, unsigned long, unsigned long);
extern "C" float fn_8002CE54(void* s, unsigned long, unsigned long);
extern "C" long fn_801BB058(void* obj, long s);
extern "C" void* fn_801BDF28(unsigned short id);
extern "C" long iGetiVolFromfVol__4SLibFf(float f);
extern "C" void* __ct__13SLib_aux_sendFv(void* self);
extern "C" void* memset(void* p, int c, unsigned long n);
extern float lbl_8054F060;

// reader of the stream: vtable slot 0x14 is the load of an entry with (stream, high half of the header)
class SLib_stream_obj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void* stream, unsigned long hi);
};

extern "C" short Priv_Readi16__FPPvUcPCc(void* stream, unsigned char b, const char* c);
extern "C" float Priv_ReadDOEf32__FPfPPvUcPCc(float* p, void* stream, unsigned char b, const char* c);
extern "C" void fn_8002DD9C(void* p, void* stream, unsigned long b, const char* c);
extern "C" void fn_801CB1AC(void* self);
extern "C" short fn_8002CC1C(void* s, unsigned long, unsigned long);
extern "C" unsigned long fn_8002CCDC(void* s, unsigned long, unsigned long, unsigned long);
extern "C" long fn_8002CD98(void* s, unsigned long, unsigned long);
extern "C" float fn_8002CE54(void* s, unsigned long, unsigned long);
extern "C" long iGetiVolFromfVol__4SLibFf(float f);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* __ct__13SLib_aux_sendFv(void* self);
extern "C" void* fn_801BDF28(unsigned short id);
extern "C" long fn_801BB058(void* obj, long s);
extern "C" void fn_801E98B0();
extern "C" unsigned long fn_801DD6A0(void* self, unsigned long arg1);
extern void* lbl_8054E004;
extern char lbl_804A807C[0x480];
extern float lbl_8054F060;
extern "C" void* memset(void* p, int c, unsigned long n);

class SLib_gload_obj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void* stream, unsigned long hi);
};

// loads the ginsert filter from the stream: a header word (<= 8; 0 and 1 go through fn_801DD6A0 instead of the
// record loop) and then tagged records (type u16 from fn_8002CC1C; type 0 ends the list, type 3 and types above 0x19
// are skipped). Each record that is used sets bit (1 << type) in +0xF8 and reads its payload from the stream.
// After the list: the +6 flags, +0x2C bits, the sample reset for modes 2/3 and the final check against the
// virtual value of self (slot 0x28 of the vtable found at +0xC).
// NONMATCHING: 7% logic transcribed from the asm (all record types, header and tail); the jump-table body layout and the frame size differ
extern "C" long fn_801DCC28(void* self, void* stream) {
    char* s = (char*)self;
    unsigned long sp8 = (unsigned long)stream;
    unsigned long hdr = fn_8002CCDC(&sp8, 2, 0, 0);
    if (hdr > 8) return 0;
    if (hdr > 1) {
        *(unsigned long*)(s + 0xf8) = 0;
        *(unsigned short*)(s + 0x13e) = 0;
        *(unsigned short*)(s + 0x13c) = 0;
        memset(s + 0xfc, 0, 0x20);
        memset(s + 0x11c, 0, 0x20);
        unsigned long r21 = 0;
        unsigned long r22 = 0;
        unsigned long r25 = 0;
        for (;;) {
            unsigned long t = (unsigned short)fn_8002CC1C(&sp8, 2, 0);
            if (t > 0x19) continue;
            switch (t) {
            case 0:
                goto loop_end;
            case 3:
                continue;
            case 1: {
                fn_801CB1AC(self);
                unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
                if ((v >> 16) < 1) *(unsigned short*)(s + 6) = (unsigned short)(*(unsigned short*)(s + 6) | 0x40);
                unsigned long n = (unsigned short)v * 0x18;
                *(float*)(*(char**)(s + 0x1c) + n) = fn_8002CE54(&sp8, 2, 0);
                *(float*)(*(char**)(s + 0x1c) + n + 4) = fn_8002CE54(&sp8, 2, 0);
                *(float*)(*(char**)(s + 0x1c) + n + 8) = fn_8002CE54(&sp8, 2, 0);
                *(float*)(*(char**)(s + 0x1c) + n + 0xc) = fn_8002CE54(&sp8, 2, 0);
                *(float*)(*(char**)(s + 0x1c) + n + 0x10) = fn_8002CE54(&sp8, 2, 0);
                *(unsigned long*)(*(char**)(s + 0x1c) + n + 0x14) = fn_8002CCDC(&sp8, 2, 0, 0);
                break;
            }
            case 2:
                *(long*)(s + 0x40) = fn_8002CD98(&sp8, 2, 0);
                break;
            case 4:
                *(unsigned long*)(s + 0xf0) = fn_8002CCDC(&sp8, 2, 0, 0);
                break;
            case 5: {
                unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
                if (v == 0) continue;
                *(unsigned long*)(s + 0xf8) |= 1UL << t;
                fn_800312A4((void*)v, s + 0xf4, fn_801E98B0, 3, 0);
                continue;
            }
            case 6: {
                unsigned long mode = *(unsigned long*)(s + 0x10);
                *(unsigned long*)(s + 0x14) = fn_8002CCDC(&sp8, 2, 0, 0);
                *(unsigned long*)(s + 0xf8) |= 1UL << t;
                if (mode == 7) *(unsigned long*)(s + 0x14) = 1;
                continue;
            }
            case 7:
                *(unsigned long*)(s + 0x10) = fn_8002CCDC(&sp8, 2, 0, 0);
                break;
            case 8:
                *(unsigned long*)(s + 0x20) = fn_8002CCDC(&sp8, 2, 0, 0);
                break;
            case 9:
                *(unsigned long*)(s + 0x24) = fn_8002CCDC(&sp8, 2, 0, 0);
                break;
            case 10:
                *(unsigned long*)(s + 0x28) = fn_8002CCDC(&sp8, 2, 0, 0);
                break;
            case 11:
                *(unsigned long*)(s + 0x2c) = fn_8002CCDC(&sp8, 2, 0, 0);
                break;
            case 12:
                if (hdr > 5) *(long*)(s + 0x44) = fn_8002CD98(&sp8, 2, 0);
                else *(long*)(s + 0x44) = iGetiVolFromfVol__4SLibFf(fn_8002CE54(&sp8, 2, 0));
                break;
            case 13:
                if (hdr > 5) *(long*)(s + 0x48) = fn_8002CD98(&sp8, 2, 0);
                else *(long*)(s + 0x48) = iGetiVolFromfVol__4SLibFf(fn_8002CE54(&sp8, 2, 0));
                break;
            case 14:
                *(float*)(s + 0xdc) = fn_8002CE54(&sp8, 2, 0);
                break;
            case 15:
                *(short*)(s + 0xe0) = Priv_Readi16__FPPvUcPCc(&sp8, 2, 0);
                break;
            case 16:
                *(short*)(s + 0xe2) = Priv_Readi16__FPPvUcPCc(&sp8, 2, 0);
                break;
            case 17:
                *(unsigned long*)(s + 0xe8) = fn_8002CCDC(&sp8, 2, 0, 0);
                break;
            case 18: {
                unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
                unsigned short w = (unsigned short)v;
                void* o = fn_801BDF28(w);
                *(void**)(s + 0x4c + r25) = o;
                if (o) ((SLib_gload_obj*)o)->v3(&sp8, v >> 16);
                *(unsigned char*)(s + 0x11c + r21) = (unsigned char)w;
                *(unsigned long*)(s + 0xf8) |= 1UL << t;
                r25 += 4;
                r21 += 1;
                continue;
            }
            case 19:
                *(unsigned char*)(s + 0xfc + r22) = (unsigned char)fn_8002CCDC(&sp8, 2, 0, 0);
                r22 += 1;
                break;
            case 20: {
                unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
                if ((v >> 16) < 1) *(unsigned short*)(s + 6) = (unsigned short)(*(unsigned short*)(s + 6) | 0x40);
                unsigned long idx = (unsigned short)v;
                void* obj = fn_8001CBD8(lbl_804A807C, 0xc);
                if (obj) obj = __ct__13SLib_aux_sendFv(obj);
                *(void**)(s + 0xcc + idx * 4) = obj;
                sp8 = fn_801BB058(*(void**)(s + 0xcc + idx * 4), sp8);
                *(unsigned short*)(s + 0x13c) = (unsigned short)(*(unsigned short*)(s + 0x13c) | (1UL << idx));
                break;
            }
            case 21: {
                unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
                if ((v >> 16) < 1) *(unsigned short*)(s + 6) = (unsigned short)(*(unsigned short*)(s + 6) | 0x40);
                unsigned long idx = (unsigned short)v;
                *(unsigned short*)(s + 0x13e) = (unsigned short)(*(unsigned short*)(s + 0x13e) | (1UL << idx));
                break;
            }
            case 23: {
                long lim = (long)fn_801BCC30(lbl_8054E004);
                if (*(unsigned long*)(s + 0x14) == 0) *(unsigned long*)(s + 0x14) = 1;
                fn_801CB1AC(self);
                unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
                if ((v >> 16) < 1) *(unsigned short*)(s + 6) = (unsigned short)(*(unsigned short*)(s + 6) | 0x40);
                if (lim == (long)(unsigned short)v) {
                    *(float*)(*(char**)(s + 0x1c)) = fn_8002CE54(&sp8, 2, 0);
                    *(float*)(*(char**)(s + 0x1c) + 4) = fn_8002CE54(&sp8, 2, 0);
                    *(float*)(*(char**)(s + 0x1c) + 8) = fn_8002CE54(&sp8, 2, 0);
                    *(float*)(*(char**)(s + 0x1c) + 0xc) = fn_8002CE54(&sp8, 2, 0);
                    *(float*)(*(char**)(s + 0x1c) + 0x10) = fn_8002CE54(&sp8, 2, 0);
                    *(unsigned long*)(*(char**)(s + 0x1c) + 0x14) = fn_8002CCDC(&sp8, 2, 0, 0);
                } else {
                    Priv_ReadDOEf32__FPfPPvUcPCc(0, &sp8, 1, 0);
                    Priv_ReadDOEf32__FPfPPvUcPCc(0, &sp8, 1, 0);
                    Priv_ReadDOEf32__FPfPPvUcPCc(0, &sp8, 1, 0);
                    Priv_ReadDOEf32__FPfPPvUcPCc(0, &sp8, 1, 0);
                    Priv_ReadDOEf32__FPfPPvUcPCc(0, &sp8, 1, 0);
                    Priv_ReadDOEf32__FPfPPvUcPCc(0, &sp8, 1, 0);
                }
                break;
            }
            case 22:
                *(unsigned short*)(s + 6) = (unsigned short)((*(unsigned short*)(s + 6) & ~0x19c) | (fn_8002CC1C(&sp8, 2, 0) & 0x19c));
                break;
            case 24:
                *(unsigned long*)(s + 0xec) = fn_8002CCDC(&sp8, 2, 0, 0);
                break;
            case 25:
                *(unsigned long*)(s + 0x140) = fn_8002CCDC(&sp8, 2, 0, 0);
                break;
            default:
                continue;
            }
            *(unsigned long*)(s + 0xf8) |= 1UL << t;
        }
loop_end:;
    }
    if (hdr <= 1) sp8 = fn_801DD6A0(self, sp8);
    if (hdr < 3) *(unsigned short*)(s + 6) = (unsigned short)(*(unsigned short*)(s + 6) | 0x18);
    if (hdr >= 4) {
        fn_8002DD9C(0, &sp8, 1, 0);
        fn_8002DD9C(0, &sp8, 1, 0);
    }
    if (*(unsigned long*)(s + 0xe8) != 0 && *(short*)(s + 0xe2) == 0) {
        *(unsigned long*)(s + 0xe8) = 0;
        *(unsigned short*)(s + 6) = (unsigned short)(*(unsigned short*)(s + 6) | 0x40);
    }
    if (*(unsigned long*)(s + 0xe8) == 0 && *(short*)(s + 0xe2) != 0) {
        *(short*)(s + 0xe2) = 0;
        *(unsigned short*)(s + 6) = (unsigned short)(*(unsigned short*)(s + 6) | 0x40);
    }
    unsigned long mode = *(unsigned long*)(s + 0x10);
    if ((mode - 4) <= 3 || mode <= 1) {
        unsigned long f = *(unsigned long*)(s + 0x2c);
        if (f & 0x100) {
            f &= ~0x8UL;
        } else if (f & 0x8) {
            f &= ~0x100UL;
        } else {
            f |= 0x8;
        }
        *(unsigned long*)(s + 0x2c) = f;
    }
    {
        unsigned long f = *(unsigned long*)(s + 0x2c);
        if (f & 0x108) *(unsigned long*)(s + 0x2c) = f & ~0x200UL;
    }
    if (*(void**)(s + 0x1c) != 0 && (mode - 2) <= 1) {
        for (unsigned long i = 0; i < *(unsigned long*)(s + 0x14); i++) {
            *(float*)(*(char**)(s + 0x1c) + i * 0x18 + 0x10) = lbl_8054F060;
        }
    }
    unsigned long vr = ((unsigned long (*)(void*))((void**)*(void**)(s + 0xc))[10])(self);
    if (hdr < vr) *(unsigned short*)(s + 6) = (unsigned short)(*(unsigned short*)(s + 6) | 0x40);
    return (long)sp8;
}

// parses the header of the ginsert from the stream (bitstream reads through fn_8002CCDC / fn_8002CE54): counts, the
// tables +0x18 / +0x1C / +0x3C, the 0x4C object list, the four +0xCC slots, then tagged records (1 = sample, 2 = volume,
// 3 = fixed values, 4 = flags) until the record word is zero
// NONMATCHING: 96% register allocation and one instruction of frame (logic verified)
extern "C" unsigned long fn_801DD6A0(void* self, unsigned long arg1) {
    char* s = (char*)self;
    unsigned long sp8 = arg1;
    *(unsigned long*)(s + 0x14) = fn_8002CCDC(&sp8, 2, 0, 0);
    *(unsigned long*)(s + 0x10) = fn_8002CCDC(&sp8, 2, 0, 0);
    *(unsigned long*)(s + 0x20) = fn_8002CCDC(&sp8, 2, 0, 0);
    *(unsigned long*)(s + 0x24) = fn_8002CCDC(&sp8, 2, 0, 0);
    *(unsigned long*)(s + 0x28) = fn_8002CCDC(&sp8, 2, 0, 0);
    unsigned long n = *(unsigned long*)(s + 0x14);
    *(unsigned long*)(s + 0x2c) = fn_8002CCDC(&sp8, 2, 0, 0);
    if (n != 0) {
        *(void**)(s + 0x18) = fn_8001CBD8(lbl_804A807C, n * 4);
        memset(*(void**)(s + 0x18), 0, *(unsigned long*)(s + 0x14) * 4);
        *(void**)(s + 0x1c) = fn_8001CBD8(lbl_804A807C, *(unsigned long*)(s + 0x14) * 0x18);
        memset(*(void**)(s + 0x1c), 0, *(unsigned long*)(s + 0x14) * 0x18);
        unsigned long t = *(unsigned long*)(s + 0x10);
        if (t == 1 || t == 3 || t == 6 || t == 4) {
            *(void**)(s + 0x3c) = fn_8001CBD8(lbl_804A807C, *(unsigned long*)(s + 0x14) * 4);
            memset(*(void**)(s + 0x3c), 0, *(unsigned long*)(s + 0x14) * 4);
        }
    }
    unsigned long k = 0;
    unsigned long w;
    do {
        w = fn_8002CCDC(&sp8, 2, 0, 0);
        SLib_stream_obj* o = (SLib_stream_obj*)fn_801BDF28((unsigned short)w);
        if (o) o->v3(&sp8, w >> 16);
        *(void**)(s + 0x4c + k * 4) = o;
        k++;
    } while (w != 0);
    unsigned long id;
    do {
        id = fn_8002CCDC(&sp8, 2, 0, 0);
        if ((unsigned short)id <= 3) {
            void* obj = fn_8001CBD8(lbl_804A807C, 0xc);
            if (obj) obj = __ct__13SLib_aux_sendFv(obj);
            *(void**)(s + 0xcc + ((unsigned short)id) * 4) = obj;
            if ((id >> 16) == 0) {
                *(long*)(*(char**)(s + 0xcc + ((unsigned short)id) * 4) + 4) = fn_8002CD98(&sp8, 2, 0);
                *(unsigned long*)(*(char**)(s + 0xcc + ((unsigned short)id) * 4)) = fn_8002CCDC(&sp8, 2, 0, 0);
                fn_8002CE54(&sp8, 2, 0);
            } else {
                sp8 = fn_801BB058(obj, sp8);
            }
        }
    } while ((unsigned short)id != 0xffff);
    float f31 = lbl_8054F060;
    unsigned long v;
    do {
        v = fn_8002CCDC(&sp8, 2, 0, 0);
        switch ((unsigned short)v) {
        case 1: {
            unsigned long off = fn_8002CCDC(&sp8, 2, 0, 0) * 0x18;
            *(float*)(*(char**)(s + 0x1c) + off) = fn_8002CE54(&sp8, 2, 0);
            *(float*)(*(char**)(s + 0x1c) + off + 4) = fn_8002CE54(&sp8, 2, 0);
            *(float*)(*(char**)(s + 0x1c) + off + 8) = fn_8002CE54(&sp8, 2, 0);
            *(float*)(*(char**)(s + 0x1c) + off + 0xc) = fn_8002CE54(&sp8, 2, 0);
            *(unsigned long*)(*(char**)(s + 0x1c) + off + 0x14) = fn_8002CCDC(&sp8, 2, 0, 0);
            if ((v >> 16) == 1) *(float*)(*(char**)(s + 0x1c) + off + 0x10) = fn_8002CE54(&sp8, 2, 0);
            else *(float*)(*(char**)(s + 0x1c) + off + 0x10) = f31;
            break;
        }
        case 2:
            *(unsigned long*)(s + 0x40) = fn_8002CCDC(&sp8, 2, 0, 0);
            *(long*)(s + 0x44) = iGetiVolFromfVol__4SLibFf(fn_8002CE54(&sp8, 2, 0));
            *(long*)(s + 0x48) = iGetiVolFromfVol__4SLibFf(fn_8002CE54(&sp8, 2, 0));
            break;
        case 3:
            *(float*)(s + 0xdc) = fn_8002CE54(&sp8, 2, 0);
            *(short*)(s + 0xe0) = fn_8002CC1C(&sp8, 2, 0);
            *(short*)(s + 0xe2) = fn_8002CC1C(&sp8, 2, 0);
            *(unsigned long*)(s + 0xe8) = fn_8002CCDC(&sp8, 2, 0, 0);
            break;
        case 4:
            *(unsigned long*)(s + 0xf0) = fn_8002CCDC(&sp8, 2, 0, 0) & 0x7fffffff;
            fn_8002CCDC(&sp8, 2, 0, 0);
            break;
        }
    } while (v != 0);
    return sp8;
}

// per-frame pass over the resource table (count +0x14, mode +0x10, ring offsets +0x20/+0x24): entries of the table
// returned by fn_8003101C that are neither flagged (bit 28 of +4) nor of type 3 are either counted (mode 7, while under
// fn_801BCC30's limit), or registered with fn_800312A4 (type-2 entries with flag 4 also post a prefetch request), or
// have their slot cleared
// NONMATCHING: 96% register allocation of the counters (logic verified)
extern "C" void fn_801DDB38(void* self, void* x) {
    char* s = (char*)self;
    if (*(unsigned long*)(s + 0x14) == 0) return;
    if (*(unsigned long*)(s + 0x20) >= *(unsigned long*)(s + 0x14)) *(unsigned long*)(s + 0x20) = 0;
    unsigned long n = *(unsigned long*)(s + 0x14);
    if (*(unsigned long*)(s + 0x24) >= n) *(unsigned long*)(s + 0x24) = n ? n - 1 : 0;
    unsigned long sp8;
    char* t = (char*)fn_8003101C(lbl_8054DD80, x, &sp8, 1, 0, -1);
    if (!t) return;
    unsigned long v25 = 0;
    unsigned long v26 = 0;
    unsigned long v23 = 0;
    void* prefetch = *(void**)((char*)lbl_8054E004 + 0xa68);
    unsigned long v22 = 0;
    unsigned long v27 = 0;
    unsigned long v21 = 0;
    while (v27 < sp8 && v26 < *(unsigned long*)(s + 0x14)) {
        char* e = t + v21;
        if ((*(unsigned long*)(e + 4) & 0x10000000) == 0 && *(unsigned long*)(e + 8) != 3) {
            if (*(unsigned long*)(s + 0x10) == 7 && v25 < fn_801BCC30(lbl_8054E004)) {
                v25++;
            } else if (*(void**)e != 0) {
                fn_800312A4(*(void**)e, *(char**)(s + 0x18) + v22, fn_801E98B0, *(unsigned long*)(e + 8), 0);
                if (*(unsigned long*)(e + 8) == 2 && (*(unsigned long*)(*(char**)(s + 0x1c) + v23 + 0x14) & 4) != 0) {
                    PostRequest__13SLib_prefetchFUlUlUlUl(prefetch, *(unsigned long*)e, (unsigned long)(long)*(short*)(s + 0xe0), 0, 1);
                }
                v26++;
                v23 += 0x18;
                v22 += 4;
            } else {
                unsigned long idx = v26;
                v26++;
                v23 += 0x18;
                ((void**)*(char**)(s + 0x18))[idx] = 0;
                v22 += 4;
            }
        }
        v27++;
        v21 += 0xc;
    }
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
