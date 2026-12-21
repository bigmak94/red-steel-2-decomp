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
extern "C" void fn_801E9C3C(void* slib, void* file);        // unregisters a sound file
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
    virtual void f13(SLib_instance* child);      // slot 0x3C: detach a child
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
extern "C" void fn_801DBD30(SLib_instance* self, const SLib* lib) {
    self->Update(lib);
    if ((long)U32F(self, 0x14) == 2) return;
    for (unsigned long i = 0; i < self->childCount; i++) {
        if (self->children[i]) {
            U32F(self->children[i], 0x78) += U32F(self, 0x78);
            unsigned long m = U32F(self, 0x7c);
            unsigned long m2 = U32F(self->children[i], 0x7c);
            if (m < m2) m2 = m;
            U32F(self->children[i], 0x7c) = m2;
        }
    }
    if ((long)U32F(self, 0x14) == 3) {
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

// removes self from the children of other (vtable slot 0x3C of other with the child, then the slot is cleared)
extern "C" void fn_801DBE98(void* self, void* other) {
    SLib_instance* o = (SLib_instance*)other;
    for (unsigned long i = 0; i < o->childCount; i++) {
        if (o->children[i] && (void*)o->children[i] == self) {
            o->f13(o->children[i]);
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
SLib_cluster* SLib_buffer_history::pt_GetCluster(unsigned long key) {
    if (count == 0) return 0;
    unsigned long lo = 0;
    unsigned long hi = count - 1;
    unsigned long mid;
    if (key < data[lo].key) return 0;
    if (data[hi].key < key) return &data[hi];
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

// loader of the ginsert sub-objects: vtable slot 0x14 loads an entry with (stream, high half of the header)
class SLib_gload_obj {
public:
    virtual void v0(short flag);                                 // slot 0x08: deleting destructor
    virtual SLib_gload_obj* v1();                                // slot 0x0C: clone
    virtual void v2(SLib_gload_obj* src);                        // slot 0x10: copy from src
    virtual void v3(void* stream, unsigned long hi);             // slot 0x14: load
    virtual unsigned long u_GetRAMSize(unsigned long a) const;   // slot 0x18
    char pad4[2];
    unsigned short id;                                           // +0x06 key (low byte in the +0x11C / +0xFC tables)
};

// aux sender (0xC bytes) as filled by the old-format loader fn_801DD6A0
struct SLib_aux_send_ {
    unsigned long x0;                            // +0x0
    long x4;                                     // +0x4
    char pad8[4];
};

// 12-byte entry of the resource table returned by fn_8003101C (see fn_801DDB38)
struct SLib_gres_entry {
    void* res;                                   // +0x0
    unsigned long flags;                         // +0x4 (bit 28 = skip)
    unsigned long kind;                          // +0x8 (3 = skip, 2 = may prefetch)
};

// resource ref held in the +0x18 table of the ginsert filter
struct SLib_gref_head {
    char pad0[4];
    unsigned short type;                         // +0x04
    void* payload;                               // +0x08
};
class SLib_gref : public SLib_gref_head {        // vtable at +0xC
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual unsigned long u_GetRAMSize(unsigned long a);   // slot 0x2C
};

// sample record of the ginsert filter table (+0x1C, stride 0x18): five floats and a word
struct SLib_gfilter_sample {
    float f[5];                                  // +0x00..+0x10 (+0x10 is reset to 0 for modes 2/3)
    unsigned long v;                             // +0x14
};

// leading data words of the ginsert filter (the vtable sits at +0xC, after them)
struct SLib_gfilter_head {
    char pad0[6];
    unsigned short flags6;                       // +0x06 (0x40 = needs rebuild, 0x08/0x10 old-format defaults)
    char pad8[4];
};

// ginsert filter as seen by the stream loader fn_801DCC28 (raw offsets)
class SLib_gfilter : public SLib_gfilter_head {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned long v8();                  // slot 0x28: current format version
    unsigned long mode;                          // +0x10
    unsigned long count;                         // +0x14
    struct SLib_gref** refs;                     // +0x18 resource refs (u16 type +4, payload +8)
    SLib_gfilter_sample* samples;                // +0x1C
    unsigned long x20;                           // +0x20
    unsigned long x24;                           // +0x24
    unsigned long x28;                           // +0x28
    unsigned long x2c;                           // +0x2C flags (0x8 / 0x100 exclusive, 0x200)
    unsigned long x30;                           // +0x30
    unsigned long x34;                           // +0x34
    float x38;                                   // +0x38 sum of the samples' +4 floats
    float* out;                                  // +0x3C per-sample output (+4 float of each sample)
    long x40;                                    // +0x40
    long x44;                                    // +0x44 volume
    long x48;                                    // +0x48 volume
    SLib_gload_obj* objs[0x20];                  // +0x4C
    struct SLib_aux_send_* aux[4];               // +0xCC aux senders
    float xdc;                                   // +0xDC
    short xe0;                                   // +0xE0
    short xe2;                                   // +0xE2
    unsigned short xe4;                          // +0xE4
    char pade6[2];
    unsigned long xe8;                           // +0xE8
    unsigned long xec;                           // +0xEC
    unsigned long xf0;                           // +0xF0
    SLib_gfilter* xf4;                           // +0xF4 loaded source filter (resource)
    unsigned long used;                          // +0xF8 bit (1 << record type) per record read
    unsigned char xfc[0x20];                     // +0xFC
    unsigned char ids[0x20];                     // +0x11C ids of the +0x4C objects
    unsigned short auxMask;                      // +0x13C
    unsigned short x13e;                         // +0x13E
    unsigned long x140;                          // +0x140
};

// releases the +0xF4 sound file (fn_801E9C3C(sound manager, file) when set, then cleared); then the virtual method
// in slot 0x14 of the vtable found at +0xC of self is called with self
extern "C" void fn_801DC3DC(void* self) {
    SLib_gfilter* f = (SLib_gfilter*)self;
    if (f->xf4 != 0) fn_801E9C3C(lbl_8054E004, f->xf4);
    f->xf4 = 0;
    f->v3();
}

extern "C" unsigned long fn_801D2068(void* wave, unsigned long* outSize);

// per-frame refresh of the sample table: entries (stride 4) whose ref at +8 is empty are released (the ref slot is
// cleared, the sound file is unregistered (fn_801E9C3C) and the 0x18-stride sample gets 0.1f); with mode 2/3/8 the refs of type 1 with a
// payload are passed to fn_801D2068; then (when flag bit 0 is clear) the flags are set and the samples' +4 floats
// are copied to the output array at +0x3C
extern "C" void fn_801DC434(void* self_) {
    SLib_gfilter* self = (SLib_gfilter*)self_;
    unsigned long i;
    for (i = 0; i < self->count; i++) {
        SLib_gref* r = self->refs[i];
        if (r && r->payload == 0) {
            fn_801E9C3C(lbl_8054E004, r);
            self->refs[i] = 0;
            self->samples[i].f[0] = 0.1f;
        }
    }
    if (self->mode == 2 || self->mode == 3 || self->mode == 8) {
        for (i = 0; i < self->count; i++) {
            SLib_gref* r = self->refs[i];
            if (r && r->type == 1 && r->payload != 0) fn_801D2068(r->payload, 0);
        }
    }
    unsigned long flags = self->x2c;
    if ((flags & 1) == 0) {
        self->x30 = 0;
        self->x34 = 0;
        self->x2c = flags | 0x80000000;
        self->xe4 = 0;
        if (self->out != 0) {
            for (i = 0; i < self->count; i++) self->out[i] = self->samples[i].f[1];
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

extern "C" void fn_801CB1AC(void* self);
extern "C" void fn_801DC434(void* self);
extern "C" void* fn_801CB6C4(void* self, unsigned short key);
extern "C" void* fn_802AB9F8(void* dst, void* src, unsigned long n);
extern "C" void* __dt__13SLib_aux_sendFv(void* self, short flag);
extern "C" void Copy__13SLib_aux_sendFPC13SLib_aux_send(void* self, void* src);
extern "C" void* po_Duplicate__13SLib_aux_sendCFv(void* self);
extern float lbl_8054F060;

// per-update sync of this object with its source (+0xF4): the fields flagged in +0xF8 are copied, the child tables
// (+0x4C entries keyed by their u16 at +6, +0xCC slots for the four aux senders, +0x13C/+0x13E masks) are rebuilt,
// the float sum of the samples is taken, then fn_801DC434 runs and bit 0 of +6 marks the object done
// NONMATCHING: 99.8% the +6 flag merge temporaries (bits 0x198 from the source) get r4/r5 swapped
extern "C" void fn_801DC5B8(void* self_) {
    unsigned long i;
    SLib_gfilter* self = (SLib_gfilter*)self_;
    if (self->flags6 & 1) return;
    if (self->xf4 != 0) {
        unsigned long nf = ~self->used;
        if (nf & 0x400000) { unsigned short f = (unsigned short)(self->flags6 & ~0x19c); f |= self->xf4->flags6 & 0x198; self->flags6 = f; }
        if (nf & 0x80) self->mode = self->xf4->mode;
        if (nf & 0x100) self->x20 = self->xf4->x20;
        if (nf & 0x200) self->x24 = self->xf4->x24;
        if (nf & 0x400) self->x28 = self->xf4->x28;
        if (nf & 0x800) self->x2c = self->xf4->x2c;
        if (nf & 0x4) self->x40 = self->xf4->x40;
        if (nf & 0x1000) self->x44 = self->xf4->x44;
        if (nf & 0x2000) self->x48 = self->xf4->x48;
        if (nf & 0x4000) self->xdc = self->xf4->xdc;
        if (nf & 0x8000) self->xe0 = self->xf4->xe0;
        if (nf & 0x10000) self->xe2 = self->xf4->xe2;
        if (nf & 0x20000) self->xe8 = self->xf4->xe8;
        if (nf & 0x10) self->xf0 = self->xf4->xf0;
        if (nf & 0x1000000) self->xec = self->xf4->xec;
        fn_801CB1AC(self);
        for (i = 0; i < 0x20; i++) {
            unsigned long k;
            unsigned long m;
            int found;
            if (self->xf4->objs[i] == 0) break;
            found = 0;
            for (k = 0; k < 0x20; k++) {
                if (self->ids[k] == (unsigned char)self->xf4->objs[i]->id) {
                    found = 1;
                    break;
                }
            }
            if (found) continue;
            found = 0;
            for (k = 0; k < 0x20; k++) {
                if (self->xfc[k] == (unsigned char)self->xf4->objs[i]->id) {
                    if (fn_801CB6C4(self, self->xf4->objs[i]->id)) {
                        for (m = 0; m < 0x20; m++) {
                            if (self->objs[m] == 0) break;
                            if (self->objs[m]->id == self->xf4->objs[i]->id) {
                                if (self->objs[m]) self->objs[m]->v0(1);
                                fn_802AB9F8(&self->objs[m], &self->objs[m + 1], (0x1f - m) * 4);
                                break;
                            }
                        }
                    }
                    found = 1;
                    break;
                }
            }
            if (found) continue;
            SLib_gload_obj* p = (SLib_gload_obj*)fn_801CB6C4(self, self->xf4->objs[i]->id);
            if (p) {
                p->v2(self->xf4->objs[i]);
            } else {
                for (m = 0; m < 0x20; m++) {
                    if (self->objs[m] == 0) {
                        self->objs[m] = self->xf4->objs[i]->v1();
                        break;
                    }
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if ((self->auxMask & (1 << i)) == 0) {
                if (self->x13e & (1 << i)) {
                    if (self->aux[i]) __dt__13SLib_aux_sendFv(self->aux[i], 1);
                    self->aux[i] = 0;
                } else if (self->xf4->aux[i]) {
                    if (self->aux[i]) Copy__13SLib_aux_sendFPC13SLib_aux_send(self->aux[i], self->xf4->aux[i]);
                    else self->aux[i] = (SLib_aux_send_*)po_Duplicate__13SLib_aux_sendCFv(self->xf4->aux[i]);
                } else {
                    if (self->aux[i]) __dt__13SLib_aux_sendFv(self->aux[i], 1);
                    self->aux[i] = 0;
                }
            }
        }
    }
    if (self->out != 0) {
        self->x38 = 0.0f;
        for (unsigned long i = 0; i < self->count; i++) {
            self->x38 = self->x38 + self->samples[i].f[1];
            self->out[i] = self->samples[i].f[1];
        }
    }
    fn_801DC434(self);
    self->flags6 |= 1;
}


// RAM size of the filter: 0x144 + 0x1C per entry, +4 per entry when +0x3C is set, the four objects at +0xCC, the
// 32 objects at +0x4C (virtual u_GetRAMSize), and when a[0] is set, every distinct object of the +0x18 table (found
// through a temporary table on the heap) adds its slot 0x2C result (the object keeps its vtable at +0xC)
// NONMATCHING: 95.9% the post-increment store tmp[cnt++] is scheduled differently (logic verified)
extern "C" unsigned long fn_801DCA88(void* self_, unsigned long arg1) {
    SLib_gfilter* self = (SLib_gfilter*)self_;
    unsigned long total = self->count * 4 + 0x144;
    total += self->count * 0x18;
    unsigned long i;
    if (self->out != 0) total += self->count * 4;
    for (i = 0; i < 4; i++) {
        if (self->aux[i]) total += u_GetRAMSize__13SLib_aux_sendCFUl(self->aux[i], arg1);
    }
    for (i = 0; i < 0x20; i++) {
        if (self->objs[i]) total += self->objs[i]->u_GetRAMSize(arg1);
    }
    if (arg1 != 0) {
        SLib_gref** tmp = (SLib_gref**)fn_80040290(lbl_804A807C, self->count * 4);
        unsigned long cnt;
        unsigned long k;
        memset(tmp, 0, self->count * 4);
        cnt = 0;
        for (k = 0; k < self->count; k++) {
            SLib_gref* e = self->refs[k];
            if (e) {
                unsigned long j;
                for (j = 0; j < cnt; j++) {
                    if (tmp[j] == self->refs[k]) break;
                }
                if (j == cnt) {
                    tmp[cnt++] = e;
                    total += self->refs[k]->u_GetRAMSize(1);
                }
            }
        }
        fn_80040488(lbl_804A807C, tmp);
    }
    return total;
}



extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" unsigned short fn_8002CC1C(void* s, unsigned long, unsigned long);
extern "C" unsigned long fn_8002CCDC(void* s, unsigned long, unsigned long, unsigned long);
extern "C" long fn_8002CD98(void* s, unsigned long, unsigned long);
extern "C" float fn_8002CE54(void* s, unsigned long, unsigned long);
extern "C" long fn_801BB058(void* obj, long s);
extern "C" void* fn_801BDF28(unsigned short id);
extern "C" long iGetiVolFromfVol__4SLibFf(float f);
extern "C" void* __ct__13SLib_aux_sendFv(void* self);
extern "C" void* memset(void* p, int c, unsigned long n);
extern float lbl_8054F060;

extern "C" short Priv_Readi16__FPPvUcPCc(void* stream, unsigned char b, const char* c);
extern "C" float Priv_ReadDOEf32__FPfPPvUcPCc(float* p, void* stream, unsigned char b, const char* c);
extern "C" void fn_8002DD9C(void* p, void* stream, unsigned long b, const char* c);
extern "C" void fn_801CB1AC(void* self);
extern "C" unsigned short fn_8002CC1C(void* s, unsigned long, unsigned long);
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



// loads the ginsert filter from the stream: a header word (<= 8; 0 and 1 go through fn_801DD6A0 instead of the
// record loop) and then tagged records (type u16 from fn_8002CC1C; type 0 ends the list, type 3 and types above 0x19
// are skipped). Each record that is used sets bit (1 << type) in +0xF8 and reads its payload from the stream.
// After the list: the +6 flags, +0x2C bits, the sample reset for modes 2/3 and the final check against the
// virtual value of self (slot 0x28 of the vtable found at +0xC).
extern "C" long fn_801DCC28(void* self_, void* stream) {
    SLib_gfilter* self = (SLib_gfilter*)self_;
    unsigned long sp8 = (unsigned long)stream;
    unsigned long hdr = fn_8002CCDC(&sp8, 2, 0, 0);
    if (hdr > 8) return 0;
    if (hdr > 1) {
        unsigned long nFc;
        unsigned long nId;
        unsigned long nObj;
        unsigned short t;
        self->used = 0;
        self->x13e = 0;
        self->auxMask = 0;
        memset(self->xfc, 0, 0x20);
        memset(self->ids, 0, 0x20);
        nObj = 0;
        nFc = 0;
        nId = 0;
        do {
            t = fn_8002CC1C(&sp8, 2, 0);
            switch (t) {
            case 5: {
                unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
                if ((long)v != 0) {
                    self->used |= 1 << t;
                    fn_800312A4((void*)v, &self->xf4, fn_801E98B0, 3, 0);
                }
                break;
            }
            case 22: {
                unsigned short m = fn_8002CC1C(&sp8, 2, 0);
                self->flags6 = (unsigned short)(self->flags6 & ~0x19c) | (m & 0x19c);
                self->used |= 1 << t;
                break;
            }
            case 6:
                self->count = fn_8002CCDC(&sp8, 2, 0, 0);
                self->used |= 1 << t;
                if (self->mode == 7) self->count = 1;
                break;
            case 7:
                self->mode = fn_8002CCDC(&sp8, 2, 0, 0);
                self->used |= 1 << t;
                break;
            case 8:
                self->x20 = fn_8002CCDC(&sp8, 2, 0, 0);
                self->used |= 1 << t;
                break;
            case 9:
                self->x24 = fn_8002CCDC(&sp8, 2, 0, 0);
                self->used |= 1 << t;
                break;
            case 10:
                self->x28 = fn_8002CCDC(&sp8, 2, 0, 0);
                self->used |= 1 << t;
                break;
            case 11:
                self->x2c = fn_8002CCDC(&sp8, 2, 0, 0);
                self->used |= 1 << t;
                break;
            case 2:
                self->x40 = fn_8002CD98(&sp8, 2, 0);
                self->used |= 1 << t;
                break;
            case 12:
                if (hdr > 5) self->x44 = fn_8002CD98(&sp8, 2, 0);
                else self->x44 = iGetiVolFromfVol__4SLibFf(fn_8002CE54(&sp8, 2, 0));
                self->used |= 1 << t;
                break;
            case 13:
                if (hdr > 5) self->x48 = fn_8002CD98(&sp8, 2, 0);
                else self->x48 = iGetiVolFromfVol__4SLibFf(fn_8002CE54(&sp8, 2, 0));
                self->used |= 1 << t;
                break;
            case 14:
                self->xdc = fn_8002CE54(&sp8, 2, 0);
                self->used |= 1 << t;
                break;
            case 15:
                self->xe0 = Priv_Readi16__FPPvUcPCc(&sp8, 2, 0);
                self->used |= 1 << t;
                break;
            case 16:
                self->xe2 = Priv_Readi16__FPPvUcPCc(&sp8, 2, 0);
                self->used |= 1 << t;
                break;
            case 17:
                self->xe8 = fn_8002CCDC(&sp8, 2, 0, 0);
                self->used |= 1 << t;
                break;
            case 4:
                self->xf0 = fn_8002CCDC(&sp8, 2, 0, 0);
                self->used |= 1 << t;
                break;
            case 24:
                self->xec = fn_8002CCDC(&sp8, 2, 0, 0);
                self->used |= 1 << t;
                break;
            case 25:
                self->x140 = fn_8002CCDC(&sp8, 2, 0, 0);
                self->used |= 1 << t;
                break;
            case 18: {
                unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
                unsigned short id = (unsigned short)v;
                self->objs[nObj] = (SLib_gload_obj*)fn_801BDF28(id);
                if (self->objs[nObj]) self->objs[nObj]->v3(&sp8, v >> 16);
                nObj++;
                self->ids[nId++] = (unsigned char)id;
                self->used |= 1 << t;
                break;
            }
            case 19: {
                unsigned short v = (unsigned short)fn_8002CCDC(&sp8, 2, 0, 0);
                self->xfc[nFc++] = (unsigned char)v;
                self->used |= 1 << t;
                break;
            }
            case 20: {
                unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
                unsigned long idx;
                void* obj;
                if ((v >> 16) < 1) self->flags6 |= 0x40;
                idx = (unsigned short)v;
                obj = fn_8001CBD8(lbl_804A807C, 0xc);
                if (obj) obj = __ct__13SLib_aux_sendFv(obj);
                self->aux[idx] = (SLib_aux_send_*)obj;
                sp8 = fn_801BB058(self->aux[idx], sp8);
                self->auxMask = self->auxMask | (1 << idx);
                self->used |= 1 << t;
                break;
            }
            case 21: {
                unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
                if ((v >> 16) < 1) self->flags6 |= 0x40;
                self->x13e = self->x13e | (1 << (unsigned short)v);
                self->used |= 1 << t;
                break;
            }
            case 1: {
                unsigned long v;
                unsigned short idx;
                fn_801CB1AC(self);
                v = fn_8002CCDC(&sp8, 2, 0, 0);
                idx = (unsigned short)v;
                if ((v >> 16) < 1) self->flags6 |= 0x40;
                self->samples[idx].f[0] = fn_8002CE54(&sp8, 2, 0);
                self->samples[idx].f[1] = fn_8002CE54(&sp8, 2, 0);
                self->samples[idx].f[2] = fn_8002CE54(&sp8, 2, 0);
                self->samples[idx].f[3] = fn_8002CE54(&sp8, 2, 0);
                self->samples[idx].f[4] = fn_8002CE54(&sp8, 2, 0);
                self->samples[idx].v = fn_8002CCDC(&sp8, 2, 0, 0);
                self->used |= 1 << t;
                break;
            }
            case 23: {
                unsigned long lim = fn_801BCC30(lbl_8054E004);
                unsigned long v;
                unsigned short id;
                if (self->count == 0) self->count = 1;
                fn_801CB1AC(self);
                v = fn_8002CCDC(&sp8, 2, 0, 0);
                id = (unsigned short)v;
                if ((v >> 16) < 1) self->flags6 |= 0x40;
                if (lim == id) {
                    self->samples->f[0] = fn_8002CE54(&sp8, 2, 0);
                    self->samples->f[1] = fn_8002CE54(&sp8, 2, 0);
                    self->samples->f[2] = fn_8002CE54(&sp8, 2, 0);
                    self->samples->f[3] = fn_8002CE54(&sp8, 2, 0);
                    self->samples->f[4] = fn_8002CE54(&sp8, 2, 0);
                    self->samples->v = fn_8002CCDC(&sp8, 2, 0, 0);
                } else {
                    Priv_ReadDOEf32__FPfPPvUcPCc(0, &sp8, 1, 0);
                    Priv_ReadDOEf32__FPfPPvUcPCc(0, &sp8, 1, 0);
                    Priv_ReadDOEf32__FPfPPvUcPCc(0, &sp8, 1, 0);
                    Priv_ReadDOEf32__FPfPPvUcPCc(0, &sp8, 1, 0);
                    Priv_ReadDOEf32__FPfPPvUcPCc(0, &sp8, 1, 0);
                    Priv_ReadDOEf32__FPfPPvUcPCc(0, &sp8, 1, 0);
                }
                self->used |= 1 << t;
                break;
            }
            }
        } while (t != 0);
    } else {
        sp8 = fn_801DD6A0(self, sp8);
    }
    if (hdr < 3) {
        self->flags6 |= 0x8;
        self->flags6 |= 0x10;
    }
    if (hdr >= 4) {
        fn_8002DD9C(0, &sp8, 1, 0);
        fn_8002DD9C(0, &sp8, 1, 0);
    }
    if (self->xe8 != 0 && self->xe2 == 0) {
        self->flags6 |= 0x40;
        self->xe8 = 0;
    }
    if (self->xe8 == 0 && self->xe2 != 0) {
        self->flags6 |= 0x40;
        self->xe2 = 0;
    }
    if ((self->mode - 4) <= 3 || self->mode <= 1) {
        unsigned long f = self->x2c;
        if (f & 0x100) {
            self->x2c = f & ~0x8;
        } else if (f & 0x8) {
            self->x2c = f & ~0x100;
        } else {
            self->x2c = f | 0x8;
        }
    }
    if (self->x2c & 0x108) self->x2c &= ~0x200;
    if (self->samples != 0 && (self->mode - 2) <= 1) {
        for (unsigned long i = 0; i < self->count; i++) self->samples[i].f[4] = 0.0f;
    }
    if (hdr < self->v8()) self->flags6 |= 0x40;
    return (long)sp8;
}

// parses the header of the ginsert from the stream (bitstream reads through fn_8002CCDC / fn_8002CE54): counts, the
// tables +0x18 / +0x1C / +0x3C, the 0x4C object list, the four +0xCC slots, then tagged records (1 = sample, 2 = volume,
// 3 = fixed values, 4 = flags) until the record type (low half of the word) is zero. The aux-sender list ends on the
// full word 0xFFFFFFFF; sender ids above 3 are skipped. fn_8002CC1C reads a u16 (stored raw into the short fields).
extern "C" unsigned long fn_801DD6A0(void* self_, unsigned long arg1) {
    SLib_gfilter* self = (SLib_gfilter*)self_;
    unsigned long sp8 = arg1;
    self->count = fn_8002CCDC(&sp8, 2, 0, 0);
    self->mode = fn_8002CCDC(&sp8, 2, 0, 0);
    self->x20 = fn_8002CCDC(&sp8, 2, 0, 0);
    self->x24 = fn_8002CCDC(&sp8, 2, 0, 0);
    self->x28 = fn_8002CCDC(&sp8, 2, 0, 0);
    self->x2c = fn_8002CCDC(&sp8, 2, 0, 0);
    if (self->count != 0) {
        self->refs = (SLib_gref**)fn_8001CBD8(lbl_804A807C, self->count * 4);
        memset(self->refs, 0, self->count * 4);
        self->samples = (SLib_gfilter_sample*)fn_8001CBD8(lbl_804A807C, self->count * 0x18);
        memset(self->samples, 0, self->count * 0x18);
        if (self->mode == 1 || self->mode == 3 || self->mode == 6 || self->mode == 4) {
            self->out = (float*)fn_8001CBD8(lbl_804A807C, self->count * 4);
            memset(self->out, 0, self->count * 4);
        }
    }
    unsigned long k = 0;
    unsigned long w;
    SLib_gload_obj* o;
    do {
        w = fn_8002CCDC(&sp8, 2, 0, 0);
        o = (SLib_gload_obj*)fn_801BDF28((unsigned short)w);
        if (o) o->v3(&sp8, w >> 16);
        self->objs[k++] = o;
    } while (w != 0);
    unsigned long id;
    do {
        id = fn_8002CCDC(&sp8, 2, 0, 0);
        unsigned short n = (unsigned short)id;
        if (n <= 3) {
            void* obj = fn_8001CBD8(lbl_804A807C, 0xc);
            if (obj) obj = __ct__13SLib_aux_sendFv(obj);
            self->aux[n] = (SLib_aux_send_*)obj;
            if ((id >> 16) < 1) {
                self->aux[n]->x4 = fn_8002CD98(&sp8, 2, 0);
                self->aux[n]->x0 = fn_8002CCDC(&sp8, 2, 0, 0);
                fn_8002CE54(&sp8, 2, 0);
            } else {
                sp8 = fn_801BB058(self->aux[n], sp8);
            }
        }
    } while (id != 0xffffffff);
    unsigned long v;
    unsigned short t;
    do {
        v = fn_8002CCDC(&sp8, 2, 0, 0);
        t = (unsigned short)v;
        switch ((unsigned long)t) {
        case 1: {
            unsigned long i = fn_8002CCDC(&sp8, 2, 0, 0);
            self->samples[i].f[0] = fn_8002CE54(&sp8, 2, 0);
            self->samples[i].f[1] = fn_8002CE54(&sp8, 2, 0);
            self->samples[i].f[2] = fn_8002CE54(&sp8, 2, 0);
            self->samples[i].f[3] = fn_8002CE54(&sp8, 2, 0);
            self->samples[i].v = fn_8002CCDC(&sp8, 2, 0, 0);
            if ((v >> 16) == 1) self->samples[i].f[4] = fn_8002CE54(&sp8, 2, 0);
            else self->samples[i].f[4] = 0.0f;
            break;
        }
        case 2:
            self->x40 = fn_8002CCDC(&sp8, 2, 0, 0);
            self->x44 = iGetiVolFromfVol__4SLibFf(fn_8002CE54(&sp8, 2, 0));
            self->x48 = iGetiVolFromfVol__4SLibFf(fn_8002CE54(&sp8, 2, 0));
            break;
        case 3:
            self->xdc = fn_8002CE54(&sp8, 2, 0);
            *(unsigned short*)&self->xe0 = fn_8002CC1C(&sp8, 2, 0);
            *(unsigned short*)&self->xe2 = fn_8002CC1C(&sp8, 2, 0);
            self->xe8 = fn_8002CCDC(&sp8, 2, 0, 0);
            break;
        case 4:
            self->xf0 = fn_8002CCDC(&sp8, 2, 0, 0) & 0x7fffffff;
            fn_8002CCDC(&sp8, 2, 0, 0);
            break;
        }
    } while (t != 0);
    return sp8;
}


// per-frame pass over the resource table (count +0x14, mode +0x10, ring offsets +0x20/+0x24): entries of the table
// returned by fn_8003101C that are neither flagged (bit 28 of +4) nor of type 3 are either counted (mode 7, while under
// fn_801BCC30's limit), or registered with fn_800312A4 (type-2 entries with flag 4 also post a prefetch request), or
// have their slot cleared
extern "C" void fn_801DDB38(void* self_, void* x) {
    SLib_gfilter* self = (SLib_gfilter*)self_;
    if (self->count == 0) return;
    if (self->x20 >= self->count) self->x20 = 0;
    if (self->x24 >= self->count) self->x24 = self->count ? self->count - 1 : 0;
    unsigned long n;
    SLib_gres_entry* t = (SLib_gres_entry*)fn_8003101C(lbl_8054DD80, x, &n, 1, 0, -1);
    if (!t) return;
    void* prefetch;
    SLib_gres_entry* e;
    unsigned long i;
    unsigned long j;
    unsigned long skipped;
    skipped = 0;
    j = 0;
    prefetch = *(void**)((char*)lbl_8054E004 + 0xa68);
    for (i = 0; i < n && j < self->count; i++) {
        e = &t[i];
        if ((e->flags & 0x10000000) == 0 && e->kind != 3) {
            if (self->mode == 7 && skipped < fn_801BCC30(lbl_8054E004)) {
                skipped++;
            } else if (e->res != 0) {
                fn_800312A4(e->res, &self->refs[j], fn_801E98B0, e->kind, 0);
                if (e->kind == 2 && (self->samples[j].v & 4) != 0) {
                    PostRequest__13SLib_prefetchFUlUlUlUl(prefetch, (unsigned long)e->res, self->xe0, 0, 1);
                }
                j++;
            } else {
                self->refs[j++] = 0;
            }
        }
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
