// GOM (geometry modifier) morph targets: GOM_morph, its MORPH_tt_Instance list (TOOvector), the GOM_morph
// entry table (0x34 bytes each), and the GOM_empty1/GOM_empty2 stubs. Engine functions 0x80255210-0x80255BF4.
//
// GOM base (virtual slots): 0 ~GOM, 1 po_CreateFromBuffer, 2 po_GetNewInstance, 3 po_Duplicate, 4 (fn_802561D4),
// 5 Reinit (fn_80255648 for morph), 6 Destroy, 7/8 (fn_80255150/158), 9 b_Applyable, 10+ Apply/AfterLoading/UseIt...
// GOM_morph (0x42C bytes): +0x04 flags (GOM base), +0x0C K3D_geometric*, +0x10 entry count, +0x14 entries,
// +0x18 value of geometric+0x24, +0x1C TOOvector<MORPH_tt_Instance> (data/count/max), +0x28 active count,
// +0x2C active entry indices [128] (-1 = free), +0x22C active weights [128].
#include "LyN/lyn.h"

struct K3D_VisualInstance;
struct K3D_geometric;
struct K3D_geo_ { char pad[0x24]; unsigned long f24; };     // K3D_geometric: +0x24 copied into GOM_morph+0x18
struct K3D_S_ {                                             // lbl_8054E178: K3D state root
    char p0[0x430];
    K3D_VisualInstance* vi430;                              // +0x430 visual instance used by Apply
    char p1[0x444 - 0x434];
    MTH_tt_Vector3* vtx444;                                 // +0x444 deformed vertex array (12 bytes each)
};

extern char lbl_804A807C[0x480];                            // K3D heap manager
extern K3D_S_* lbl_8054E178;                                // K3D state root
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // realloc
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);

// K3D heap free for every delete (the deleting destructors call this).
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

// Engine GOM base class (layout only what these functions need).
class GOM {
public:
    GOM();
    virtual ~GOM();                                           // slot 0
    virtual GOM* po_CreateFromBuffer(unsigned long**) const;  // slot 1
    virtual GOM* po_GetNewInstance(K3D_geometric* g) const;   // slot 2
    virtual GOM* po_Duplicate() const;                        // slot 3
    virtual void vf4();                                       // slot 4
    virtual void Reinit(K3D_VisualInstance* vi);              // slot 5
    virtual void Destroy();                                   // slot 6
    virtual void vf7();                                       // slot 7
    virtual void vf8();                                       // slot 8
    virtual bool b_Applyable() const;                         // slot 9
    void UseCBVertex();
    unsigned long f04;                                        // +0x04 flags (bit 0 = not applyable)
};

// GOM_empty1: standalone entry (no base destructor call in the target).
class GOM_empty1 {
public:
    virtual ~GOM_empty1();                                    // slot 0
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void Destroy();                                   // slot 6
};

// Morph target (MORPH_tt_Instance): one per driving K3D_VisualInstance, stride 0x40C.
struct MORPH_tt_Instance {
    K3D_VisualInstance* owner;                                // +0x000 (matched by Reinit)
    unsigned long targets[128];                               // +0x004 entry indices, -1 = unused
    float weights[128];                                       // +0x204
    unsigned long count;                                      // +0x404 targets set by SetTargetListEx
    float weight;                                             // +0x408 instance weight (1.0 after Reinit)
};

template <class T, class U, int N>
class TOOvector {
public:
    T* data;                                                  // +0x00
    unsigned long count;                                      // +0x04
    unsigned long max;                                        // +0x08
    ~TOOvector();
    bool SetMaxSize(U n);
    void SetSize(U n);
};

// One GOM_morph entry (0x34 bytes): a00 == 0 is a direct target (count / index list / vector list),
// otherwise a group of six (index, weight) sub-targets.
struct GOM_entry {
    unsigned long a00;                                        // +0x00
    union {
        struct { unsigned long count; unsigned long* idx; MTH_tt_Vector3* vec; } d;   // +0x04 .. +0x10
        struct { unsigned long sub[6]; float w[6]; } g;                               // +0x04 .. +0x33
    };
};

class GOM_morph : public GOM {
public:
    GOM_morph();
    virtual ~GOM_morph();
    inline void* operator new(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }

    unsigned long f08;                                        // +0x08
    K3D_geometric* geo;                                       // +0x0C
    unsigned long numEntries;                                 // +0x10
    GOM_entry* entries;                                       // +0x14
    unsigned long f18;                                        // +0x18
    TOOvector<MORPH_tt_Instance, unsigned long, 0> insts;     // +0x1C
    unsigned long activeCount;                                // +0x28
    unsigned long activeIdx[128];                             // +0x2C
    float activeW[128];                                       // +0x22C

    GOM_morph* po_GetNewInstance(K3D_geometric* g) const;
    GOM_morph* po_Duplicate() const;
    void DestroyTarget(unsigned long i);
    void DestroyContent();
    void Destroy();
    bool b_Applyable() const;
    void Apply();
    void Play();
    void SetTargetListEx(MORPH_tt_Instance* m, unsigned long* targets, float* weights, unsigned long n);
    MORPH_tt_Instance* pt_SearchInstance(K3D_VisualInstance* vi, unsigned long* out);
};

// ---- GOM_empty2 stubs (unnamed) ----
extern "C" void* fn_80255210(void* self, void* g) { return 0; }
extern "C" void* fn_80255218(void* self, unsigned long** buf) { return 0; }

// ---- GOM_empty1 ----
GOM_empty1::~GOM_empty1() {}

extern "C" long fn_80255270(void* self) { return 7; }

void GOM_empty1::Destroy() { delete this; }

extern "C" void fn_80255298(void* self, void* vi) {}
extern "C" void fn_8025529C(void* self) {}
extern "C" void* fn_802552A0(void* self) { return 0; }
extern "C" void* fn_802552A8(void* self, void* g) { return 0; }
extern "C" void* fn_802552B0(void* self, unsigned long** buf) { return 0; }

// ---- GOM_morph ----
GOM_morph::GOM_morph() {
    insts.data = 0;
    insts.count = 0;
    insts.max = 0;
    numEntries = 0;
    entries = 0;
    f18 = 0;
    activeCount = 0;
    memset_generic(activeIdx, -1, 0x200);
    memset(activeW, 0, 0x200);
}

template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

template <class T, class U, int N>
bool TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != max) {
        if (count > n) {
            count = n;
        }
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) {
            return false;
        }
        data = p;
        max = n;
    }
    return true;
}

GOM_morph* GOM_morph::po_GetNewInstance(K3D_geometric* g) const {
    GOM_morph* p = new GOM_morph();
    p->geo = g;
    if (p->geo != 0) {
        p->f18 = ((K3D_geo_*)p->geo)->f24;
    }
    return p;
}

void GOM_morph::DestroyTarget(unsigned long i) {
    if (entries[i].a00 == 0 && entries[i].d.count != 0) {
        fn_800403C4(lbl_804A807C, entries[i].d.idx);
        fn_800403C4(lbl_804A807C, entries[i].d.vec);
    }
    entries[i].a00 = 0;
    entries[i].d.count = 0;
    entries[i].d.idx = 0;
    entries[i].d.vec = 0;
}

void GOM_morph::DestroyContent() {
    if (numEntries != 0) {
        for (unsigned long i = 0; i < numEntries; i++) {
            DestroyTarget(i);
        }
        fn_800403C4(lbl_804A807C, entries);
    }
    insts.SetMaxSize(0);
    insts.data = 0;
}

void GOM_morph::Destroy() {
    DestroyContent();
    delete this;
}

GOM_morph::~GOM_morph() {}

// Reinit (virtual slot 5): the instance of this visual is reset to weight 1, no targets.
#define GOM_INST(off) ((MORPH_tt_Instance*)((char*)self->insts.data + (off)))
extern "C" void fn_80255648(GOM_morph* self, K3D_VisualInstance* vi) {
    unsigned long off = 0;
    for (unsigned long i = 0; i < self->insts.count; i++) {
        if (GOM_INST(off)->owner == vi) {
            GOM_INST(off)->weight = 1.0f;
            GOM_INST(off)->count = 0;
            memset_generic(GOM_INST(off)->targets, -1, 0x200);
            memset(GOM_INST(off)->weights, 0, 0x200);
            return;
        }
        off += 0x40c;
    }
}
#undef GOM_INST

GOM_morph* GOM_morph::po_Duplicate() const {
    GOM_morph* p = (GOM_morph*)po_GetNewInstance(geo);
    p->f04 = f04;
    p->geo = geo;
    p->f18 = f18;
    p->numEntries = numEntries;
    if (numEntries != 0) {
        p->entries = (GOM_entry*)fn_8001CBD8(lbl_804A807C, numEntries * 0x34);
        memcpy(p->entries, entries, numEntries * 0x34);
        unsigned long i;
        GOM_entry* d = p->entries;
        for (i = 0; i < numEntries; i++, d++) {
            if (d->a00 == 0 && d->d.count != 0) {
                d->d.idx = (unsigned long*)fn_8001CBD8(lbl_804A807C, d->d.count * 4);
                memcpy(d->d.idx, entries[i].d.idx, d->d.count * 4);
                d->d.vec = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, d->d.count * 12);
                memcpy(d->d.vec, entries[i].d.vec, d->d.count * 12);
            }
        }
    }
    p->insts.SetMaxSize(0);
    p->insts.data = 0;
    p->insts.SetMaxSize(0);
    p->insts.data = 0;
    p->insts.SetMaxSize(insts.max);
    p->insts.SetSize(insts.count);
    if (insts.data != 0) {
        memcpy(p->insts.data, insts.data, p->insts.count * 0x40C);
    }
    return p;
}

template <class T, class U, int N>
void TOOvector<T, U, N>::SetSize(U n) {
    if (n > max) {
        SetMaxSize(n);
    }
    count = n;
}

void GOM_morph::SetTargetListEx(MORPH_tt_Instance* m, unsigned long* targets, float* weights, unsigned long n) {
    unsigned long bytes = n << 2;
    memcpy(m->targets, targets, bytes);
    memcpy(m->weights, weights, bytes);
    m->count = n;
}

bool GOM_morph::b_Applyable() const {
    if (f18 == 0) {
        return false;
    }
    return (f04 & 1) == 0;
}

void GOM_morph::Apply() {
    if (!b_Applyable()) {
        return;
    }
    MORPH_tt_Instance* inst = 0;
    if (lbl_8054E178->vi430 != 0) {
        inst = pt_SearchInstance(lbl_8054E178->vi430, 0);
    }
    activeCount = 0;
    memset_generic(activeIdx, -1, 0x200);
    if (inst != 0 && inst->weight > 0.001f) {
        activeCount = 0;
        for (unsigned long i = 0; i < 0x80; i++) {
            unsigned long t = inst->targets[i];
            if (t >= numEntries) {
                continue;
            }
            float f1 = inst->weight * inst->weights[i];
            if (f1 <= 0.001f) {
                continue;
            }
            if (activeCount >= 0x80) {
                goto done;
            }
            if (entries[t].a00 == 0) {
                activeIdx[activeCount] = t;
                activeW[activeCount] = f1;
                activeCount++;
                continue;
            }
            for (unsigned long k = 0; k < 6; k++) {
                unsigned long u = entries[t].g.sub[k];
                if (u >= numEntries) {
                    continue;
                }
                if (entries[t].g.w[k] <= 0.001f) {
                    continue;
                }
                if (activeCount >= 0x80) {
                    break;
                }
                activeIdx[activeCount] = u;
                activeW[activeCount] = f1 * entries[t].g.w[k];
                activeCount++;
            }
        }
    }
done:
    Play();
}

// Forced-inline asm helper: its register parameters land in volatile GPRs like the target (parameter order d,t,s,w matters).
// NONMATCHING: 98.4% register allocation only (Play: s/d share one GPR in the target; asm block operands; logic verified)
static inline __attribute__((always_inline)) void GOM_morph_AddScaled(register MTH_tt_Vector3* d, register MTH_tt_Vector3* t, register MTH_tt_Vector3* s, register float w) {
    register float z, xy, dxy, dz;
    asm {
        psq_l xy, 0(s), 0, 0
        psq_l z, 8(s), 1, 0
        ps_muls0 xy, xy, w
        ps_muls0 w, z, w
        psq_st xy, 0(t), 0, 0
        psq_l dxy, 0(d), 0, 0
        psq_st w, 8(t), 1, 0
        ps_add dxy, dxy, xy
        psq_st dxy, 0(d), 0, 0
        psq_l dz, 8(d), 1, 0
        ps_add w, dz, w
        psq_st w, 8(d), 1, 0
    }
}

void GOM_morph::Play() {
    if (activeCount == 0) {
        return;
    }
    UseCBVertex();
    MTH_tt_Vector3* vtx = lbl_8054E178->vtx444;
    MTH_tt_Vector3 tmp;
    for (unsigned long j = 0; j < activeCount; j++) {
        GOM_entry* e = &entries[activeIdx[j]];
        MTH_tt_Vector3* vec = e->d.vec;
        for (unsigned long i = 0; i < e->d.count; i++) {
            // dst += src * w as paired singles (x,y) + (z), with the scaled copy staged in tmp
            GOM_morph_AddScaled(&vtx[e->d.idx[i]], &tmp, &vec[i], activeW[j]);
        }
    }
}
