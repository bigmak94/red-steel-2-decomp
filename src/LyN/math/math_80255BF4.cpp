// GOM (geometry modifier) functions 0x80255BF4-0x802572BC (packet D0232): the rest of GOM_morph (buffer
// loader, AfterLoading, pt_SearchInstance, UseIt), the GOM_recnor and GOM_sinus classes and the GOM_sinus
// Apply. The GOM base and GOM_morph class are the same as in math_80255210.cpp.
#include "LyN/lyn.h"

struct K3D_VisualInstance;
struct K3D_geometric;
struct K3D_geo_ { char pad[0x24]; unsigned long f24; };     // K3D_geometric: +0x24 copied into GOM_morph+0x18
struct K3D_geo_rec { char p0[0xc]; unsigned long* w; char p1[0x14 - 0x10]; };   // 0x14-byte record (+0x0C weight words)
struct K3D_geometric {
    char p0[0x44];
    unsigned long n44;                                        // +0x44 record count
    K3D_geo_rec* recs48;                                      // +0x48
    void ComputeBasicNormals(const MTH_tt_Vector3* in, MTH_tt_Vector3* out);
    void InitRLI(unsigned long mode);
};
struct K3D_VisualInstance {
    char p0[0x104];
    unsigned long f104;                                       // +0x104 index for mode 1
    unsigned long f108;                                       // +0x108 index for mode 2
};
struct K3D_S_ {                                             // lbl_8054E178: K3D state root
    char p0[0x41c];
    unsigned long f41c;                                     // +0x41C render flags (0x40000: RLI ready)
    char p1[0x430 - 0x420];
    K3D_VisualInstance* vi430;                              // +0x430
    unsigned long n434;                                     // +0x434 vertex count
    char p2[0x444 - 0x438];
    MTH_tt_Vector3* vtx444;                                 // +0x444 deformed vertex array (12 bytes each)
    unsigned long f448;                                     // +0x448
    char p3[0x460 - 0x44c];
    unsigned long* f460;                                    // +0x460 per-vertex weight words (low byte used)
    char p4[0x8a0 - 0x464];
    unsigned long f8a0;                                     // +0x8A0 normal array
    char p5[0xd28 - 0x8a4];
    unsigned long fd28;                                     // +0xD28 frame id (phase advances when it changes)
    char p6[0x1aac0 - 0xd2c];
    unsigned long f1aac0;                                   // +0x1AAC0 pause flag (0 = running)
};
extern K3D_S_* lbl_8054E178;
extern "C" void* fn_80076B78(unsigned long size);
extern "C" float fn_800ECD38(float x, float period);      // x modulo period
extern "C" float fn_8018D758(float x);                    // sine
extern "C" float MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(const void* curve, float t);
extern float lbl_8054DBB8;                                // frame step (seconds)
extern void* lbl_8054E0D0;                                // curve loader context
extern "C" void fn_800312A4(unsigned long id, void* slot, void (*cb)(), void* a, long b);
extern "C" unsigned char fn_8002C964(void** cur, unsigned char mode, const char* name);
struct LOA_tt_Ref;
void MTH_p_Callback_CurveLoad(LOA_tt_Ref* r);
void LOA_AddRefToAddress(void* p, long n);
struct MTH_tt_Curve;
void MTH_CurveDestroyFile(MTH_tt_Curve* c);
extern char lbl_804A807C[0x480];                            // K3D heap manager
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);

// Buffer readers (cursor = void** read pointer of the stream, see IO_8002CC1C.cpp).
extern "C" unsigned long fn_8002CCDC(void** cur, unsigned char mode, const char* name, const char* type);
extern "C" float fn_8002CE54(void** cur, unsigned char mode, const char* name);
extern "C" void fn_8002D720(unsigned char* dst, void** cur, long size, unsigned char mode, const char* name);
extern "C" void fn_8002D9B8(unsigned long* dst, void** cur, long count, unsigned char mode, const char* name);
extern "C" void fn_8002DA90(float* dst, void** cur, long count, unsigned char mode, const char* name);
extern "C" void fn_8002DB78(MTH_tt_Vector3* dst, void** cur, long count, unsigned char mode, const char* name);
extern "C" void fn_8002DD9C(unsigned long* dst, void** cur, unsigned char mode, const char* name);
extern "C" void Priv_ReadDOEf32(float* dst, void** cur, unsigned char mode, const char* name);

inline unsigned long RdU32(unsigned long** b) { return fn_8002CCDC((void**)b, 2, 0, 0); }
inline float RdF32(unsigned long** b) { return fn_8002CE54((void**)b, 2, 0); }

// K3D heap free for every delete (the deleting destructors call this).
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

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

struct MORPH_tt_Instance {
    K3D_VisualInstance* owner;                                // +0x000
    unsigned long targets[128];                               // +0x004
    float weights[128];                                       // +0x204
    unsigned long count;                                      // +0x404
    float weight;                                             // +0x408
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

    GOM_morph* po_CreateFromBuffer(unsigned long** buf) const;
    GOM_morph* po_GetNewInstance(K3D_geometric* g) const;
    GOM_morph* po_Duplicate() const;
    void AfterLoading();
    void UseIt(K3D_VisualInstance* vi, unsigned long n);
    MORPH_tt_Instance* pt_SearchInstance(K3D_VisualInstance* vi, unsigned long* out);
    void DestroyTarget(unsigned long i);
    void DestroyContent();
    void Destroy();
    bool b_Applyable() const;
    void Apply();
    void Play();
    void SetTargetListEx(MORPH_tt_Instance* m, unsigned long* targets, float* weights, unsigned long n);
};

// ---- GOM_morph::po_CreateFromBuffer (slot 1, const): reads one morph target list from the stream ----
// Format: version, flags, f18, entry count, [extra count if version <= 1]; per entry an a00 word (0 = direct
// target: count, skip 0x40, index list and vector list; else six (index, weight) sub-targets); then the
// `extra` records of the legacy block, which are read and discarded.
// NONMATCHING: 98% register allocation (buffer/loop counters in r31/r25 instead of r30/r26) and a 16-byte smaller frame
GOM_morph* GOM_morph::po_CreateFromBuffer(unsigned long** buf) const {
    GOM_morph* p = new GOM_morph();
    unsigned long ver = RdU32(buf);
    p->f04 = RdU32(buf);
    p->f18 = RdU32(buf);
    p->numEntries = RdU32(buf);
    unsigned long extra = 0;
    if (ver <= 1) {
        extra = RdU32(buf);
    }
    unsigned long bytes = p->numEntries * 0x34;
    p->entries = (GOM_entry*)(bytes != 0 ? fn_8001CBD8(lbl_804A807C, bytes) : 0);
    unsigned long i = 0;
    GOM_entry* e = p->entries;
    for (; i < p->numEntries; i++) {
        if (ver >= 3) {
            fn_8002DD9C(0, (void**)buf, 3, 0);
        }
        if (ver >= 1) {
            e->a00 = RdU32(buf);
        } else {
            e->a00 = 0;
        }
        if (e->a00 == 0) {
            e->d.count = RdU32(buf);
            fn_8002D720(0, (void**)buf, 0x40, 3, 0);
            if (e->d.count != 0) {
                e->d.idx = (unsigned long*)fn_8001CBD8(lbl_804A807C, e->d.count * 4);
                fn_8002D9B8(e->d.idx, (void**)buf, e->d.count, 2, 0);
                e->d.vec = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, e->d.count * 12);
                fn_8002DB78(e->d.vec, (void**)buf, e->d.count, 2, 0);
            } else {
                e->d.idx = 0;
                e->d.vec = 0;
            }
        } else {
            fn_8002D9B8(e->g.sub, (void**)buf, 6, 2, 0);
            fn_8002DA90(e->g.w, (void**)buf, 6, 2, 0);
            fn_8002D720(0, (void**)buf, 0x40, 3, 0);
        }
        e++;
    }
    i = 0;
    for (; i < extra; i++) {
        struct {
            unsigned long a[4][12];
            float b[4][12];
            float c[4];
            float x;
        } s;
        s.x = RdF32(buf);
        fn_8002D720(0, (void**)buf, 0x40, 3, 0);
        for (unsigned long k = 0; k < 4; k++) {
            fn_8002D9B8(s.a[k], (void**)buf, 6, 2, 0);
            fn_8002DA90(s.b[k], (void**)buf, 6, 2, 0);
            s.c[k] = RdF32(buf);
            Priv_ReadDOEf32(0, (void**)buf, 1, 0);
        }
    }
    return p;
}

// Recomputes the morph target list after loading: entries that point past the geometric's vertex count
// (geo+0x24) are removed (swap with the last index), and f18 takes the new vertex count.
// NONMATCHING: 91% loop register allocation (target keeps a pointer index) and the branch layout of the f18 test
void GOM_morph::AfterLoading() {
    if (geo != 0) {
        unsigned long v = ((K3D_geo_*)geo)->f24;
        if (v != f18) {
            if (v > f18) {
                f18 = v;
            } else {
                f18 = v;
                GOM_entry* end = entries + numEntries;
                for (GOM_entry* e = entries; e < end; e++) {
                    if (e->a00 == 0) {
                        unsigned long k = 0;
                        while (k < e->d.count) {
                            if (e->d.idx[k] >= f18) {
                                e->d.count--;
                                MTH_M_VecCopy(&e->d.vec[k], &e->d.vec[e->d.count]);
                                e->d.idx[k] = e->d.idx[e->d.count];
                            } else {
                                k++;
                            }
                        }
                    }
                }
            }
        }
    }
}

// NONMATCHING: 98% loop register allocation (index and offset swapped between r6 and r8)
// Finds the instance of vi in the instance list; stores its index in *out (-1 when absent) if out is set.
MORPH_tt_Instance* GOM_morph::pt_SearchInstance(K3D_VisualInstance* vi, unsigned long* out) {
    unsigned long off = 0;
    for (unsigned long i = 0; i < insts.count; i++) {
        if (((MORPH_tt_Instance*)((char*)insts.data + off))->owner == vi) {
            if (out != 0) {
                *out = i;
            }
            return (MORPH_tt_Instance*)((char*)insts.data + off);
        }
        off += 0x40c;
    }
    if (out != 0) {
        *out = -1;
    }
    return 0;
}

// Adds (n != 0) or removes (n == 0) the morph instance of vi.
// NONMATCHING: 91% register allocation (this/vi/instance kept in r30/r29 instead of r31/r30) and the stack frame
void GOM_morph::UseIt(K3D_VisualInstance* vi, unsigned long n) {
    if (n != 0) {
        MORPH_tt_Instance* m = pt_SearchInstance(vi, 0);
        if (m != 0) {
            return;
        }
        bool ok = true;
        if (insts.data == 0 || insts.count == insts.max) {
            unsigned long nm = (insts.max * 3) / 2 + 4;
            if (nm > insts.max * 2) {
                nm = insts.max * 2;
            }
            if (nm < 4) {
                nm = 4;
            }
            ok = insts.SetMaxSize(nm);
        }
        m = 0;
        if (ok) {
            insts.SetSize(insts.count + 1);
            m = (MORPH_tt_Instance*)((char*)insts.data + (insts.count - 1) * 0x40c);
        }
        m->owner = vi;
        memset_generic(m->targets, -1, 0x200);
        memset(m->weights, 0, 0x200);
        m->weight = 1.0f;
    } else {
        unsigned long idx = 0;
        MORPH_tt_Instance* m = pt_SearchInstance(vi, &idx);
        if (m == 0) {
            return;
        }
        if (idx != insts.count - 1) {
            memcpy((char*)insts.data + idx * 0x40c, (char*)insts.data + (insts.count - 1) * 0x40c, 0x40c);
        }
        insts.SetSize(insts.count - 1);
    }
}

extern "C" unsigned long fn_802561CC(void* self) { return 0x100000; }
extern "C" long fn_802561D4(void* self) { return 3; }

// ---- GOM_recnor (16 bytes): +0x0C K3D_geometric*; allocated from the fn_80076B78 heap ----
class GOM_recnor : public GOM {
public:
    GOM_recnor();
    virtual ~GOM_recnor();
    inline void* operator new(unsigned long n) { return fn_80076B78(n); }

    unsigned long f08;                                        // +0x08
    K3D_geometric* geo;                                       // +0x0C
    GOM_recnor* po_CreateFromBuffer(unsigned long**) const;
    GOM_recnor* po_GetNewInstance(K3D_geometric* g) const;
    GOM_recnor* po_Duplicate() const;
    void Apply();
    void Destroy();
};

GOM_recnor::GOM_recnor() {}

GOM_recnor* GOM_recnor::po_GetNewInstance(K3D_geometric* g) const {
    GOM_recnor* p = new GOM_recnor();
    p->geo = g;
    return p;
}

GOM_recnor* GOM_recnor::po_Duplicate() const {
    GOM_recnor* p = (GOM_recnor*)po_GetNewInstance(geo);
    p->f04 = f04;
    p->geo = geo;
    return p;
}

extern "C" void fn_802562A4(void* self, void* vi) {}

void GOM_recnor::Apply() {
    geo->ComputeBasicNormals(lbl_8054E178->vtx444, (MTH_tt_Vector3*)lbl_8054E178->f8a0);
    lbl_8054E178->f448 = lbl_8054E178->f8a0;
    lbl_8054E178->f41c |= 0x01000000;
    lbl_8054E178->f41c &= ~0x04000000;
}

GOM_recnor* GOM_recnor::po_CreateFromBuffer(unsigned long** buf) const {
    return new GOM_recnor();
}

GOM_recnor::~GOM_recnor() {}

extern "C" unsigned long fn_80256390(void* self) { return 0x200000; }
extern "C" long fn_80256398(void* self) { return 4; }

void GOM_recnor::Destroy() {
    delete this;
}

// ---- GOM_sinus (0x88 bytes): +0x0C K3D_geometric*, three 3-float vectors at +0x10/+0x1C/+0x28/+0x34/+0x40,
// four 3-pointer curve lists at +0x4C/+0x58/+0x64/+0x70 (MTH_tt_Curve*), +0x7C float (0), +0x84 byte ----
class GOM_sinus : public GOM {
public:
    GOM_sinus();
    virtual ~GOM_sinus();
    inline void* operator new(unsigned long n) { return fn_80076B78(n); }

    unsigned long f08;                                        // +0x08
    K3D_geometric* geo;                                       // +0x0C
    float a10[3];                                             // +0x10 (0 after ctor, copied to b1C by Reinit)
    float b1C[3];                                             // +0x1C
    float c28[3];                                             // +0x28 (1.0)
    float d34[3];                                             // +0x34 (1.0)
    float e40[3];                                             // +0x40 (1.0)
    MTH_tt_Curve* p4C[3];                                     // +0x4C curve list (AddRef on duplicate)
    MTH_tt_Curve* p58[3];                                     // +0x58
    MTH_tt_Curve* p64[3];                                     // +0x64
    MTH_tt_Curve* p70[3];                                     // +0x70
    float f7C;                                                // +0x7C phase (advanced by the frame step)
    unsigned long f80;                                        // +0x80 last frame id seen
    unsigned char g84;                                        // +0x84

    GOM_sinus* po_CreateFromBuffer(unsigned long**) const;
    GOM_sinus* po_GetNewInstance(K3D_geometric* g) const;
    GOM_sinus* po_Duplicate() const;
    void Apply();
    void Reinit(K3D_VisualInstance* vi);
    void Destroy();
};

GOM_sinus::GOM_sinus() {
    a10[2] = 0.0f; a10[1] = 0.0f; a10[0] = 0.0f;
    b1C[2] = 0.0f; b1C[1] = 0.0f; b1C[0] = 0.0f;
    c28[2] = 1.0f; c28[1] = 1.0f; c28[0] = 1.0f;
    d34[2] = 1.0f; d34[1] = 1.0f; d34[0] = 1.0f;
    e40[2] = 1.0f; e40[1] = 1.0f; e40[0] = 1.0f;
    p4C[2] = 0; p4C[1] = 0; p4C[0] = 0;
    p58[2] = 0; p58[1] = 0; p58[0] = 0;
    p64[2] = 0; p64[1] = 0; p64[0] = 0;
    p70[2] = 0; p70[1] = 0; p70[0] = 0;
    f7C = 0.0f;
    g84 = 0;
}

GOM_sinus* GOM_sinus::po_GetNewInstance(K3D_geometric* g) const {
    GOM_sinus* p = new GOM_sinus();
    p->geo = g;
    return p;
}

GOM_sinus* GOM_sinus::po_Duplicate() const {
    GOM_sinus* p = (GOM_sinus*)po_GetNewInstance(geo);
    p->f04 = f04;
    p->geo = geo;
    p->g84 = g84;
    for (unsigned long k = 0; k < 3; k++) {
        p->b1C[k] = b1C[k];
        p->a10[k] = a10[k];
        p->c28[k] = c28[k];
        p->d34[k] = d34[k];
        p->e40[k] = e40[k];
        p->p4C[k] = p4C[k];
        LOA_AddRefToAddress(p4C[k], 1);
        p->p58[k] = p58[k];
        LOA_AddRefToAddress(p58[k], 1);
        p->p64[k] = p64[k];
        LOA_AddRefToAddress(p64[k], 1);
        p->p70[k] = p70[k];
        LOA_AddRefToAddress(p70[k], 1);
    }
    return p;
}

// One coordinate K (0 x, 1 y, 2 z) of a sinus-deformed vertex c: when its flag is set it takes the curve value
// p70[K] at the phase f7C (times FW), or without a curve two sine terms of the coordinates O1 and O2 (amplitude A[K]*FW).
#define SINUS_AXIS(K, O1, O2, FW)                                                                           if (f04 & (0x10000u << (K))) {                                                                            if (p70[K] != 0) {                                                                                        c[K] = c[K] + MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(p70[K], f7C) * (FW);                   } else {                                                                                                  float amp = A[K] * (FW);                                                                              c[K] = c[K] + amp * fn_8018D758(fn_800ECD38(c[O1] * B[K] + b1C[K], 6.2831855f));                      c[K] = c[K] + amp * fn_8018D758(fn_800ECD38(c[O2] * B[K] + b1C[K], 6.2831855f));                  }                                                                                                 }
// Unweighted variant (no multiply by a weight).
#define SINUS_AXIS_NW(K, O1, O2)                                                                            if (f04 & (0x10000u << (K))) {                                                                            if (p70[K] != 0) {                                                                                        c[K] = c[K] + MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(p70[K], f7C);                          } else {                                                                                                  float amp = A[K];                                                                                     c[K] = c[K] + amp * fn_8018D758(fn_800ECD38(c[O1] * B[K] + b1C[K], 6.2831855f));                      c[K] = c[K] + amp * fn_8018D758(fn_800ECD38(c[O2] * B[K] + b1C[K], 6.2831855f));                  }                                                                                                 }

// NONMATCHING: 95% fused multiply-add choice on the curve path (target keeps fmuls + fadds) and the register order of the sin terms
void GOM_sinus::Apply() {
    float dt;
    if (lbl_8054E178->f1aac0 == 0 && lbl_8054E178->fd28 != f80) {
        f80 = lbl_8054E178->fd28;
        dt = lbl_8054DBB8;
    } else {
        dt = 0.0f;
    }
    f7C = f7C + dt;
    UseCBVertex();
    MTH_tt_Vector3* V = lbl_8054E178->vtx444;
    MTH_tt_Vector3* end = V + lbl_8054E178->n434;
    float A[3];
    float B[3];
    float C[3];
    for (unsigned long k = 0; k < 3; k++) {
        if (p4C[k] != 0) {
            A[k] = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(p4C[k], f7C);
        } else {
            A[k] = d34[k];
        }
        if (p58[k] != 0) {
            B[k] = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(p58[k], f7C);
        } else {
            B[k] = e40[k];
        }
        if (p64[k] != 0) {
            C[k] = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(p64[k], f7C);
        } else {
            C[k] = c28[k];
        }
    }
    b1C[0] += (10.0f * C[0]) * dt;
    b1C[1] += (10.0f * C[1]) * dt;
    b1C[2] += (10.0f * C[2]) * dt;
    unsigned long* wp = 0;
    if (f04 & 0x100000) {
        switch (g84) {
        case 0:
            if ((lbl_8054E178->f41c & 0x40000) == 0) {
                geo->InitRLI(1);
            }
            wp = lbl_8054E178->f460;
            break;
        case 1: {
            unsigned long idx = lbl_8054E178->vi430->f104;
            if (idx < geo->n44) {
                wp = geo->recs48[idx].w;
            }
            break;
        }
        case 2: {
            unsigned long idx = lbl_8054E178->vi430->f108;
            if (idx < geo->n44) {
                wp = geo->recs48[idx].w;
            }
            break;
        }
        }
    }
    MTH_tt_Vector3* pv;
    float* c;
    if ((f04 & 0x100000) && wp != 0) {
        unsigned long* w = wp;
        if (f04 & 0x200000) {
            for (pv = V; pv < end; pv++, w++) {
                c = (float*)pv;
                SINUS_AXIS(0, 1, 2, 1.0f - (float)(unsigned char)*w * 0.003921569f);
                SINUS_AXIS(1, 0, 2, 1.0f - (float)(unsigned char)*w * 0.003921569f);
                SINUS_AXIS(2, 0, 1, 1.0f - (float)(unsigned char)*w * 0.003921569f);
            }
        } else {
            for (pv = V; pv < end; pv++, w++) {
                c = (float*)pv;
                SINUS_AXIS(0, 1, 2, (float)(unsigned char)*w * 0.003921569f);
                SINUS_AXIS(1, 0, 2, (float)(unsigned char)*w * 0.003921569f);
                SINUS_AXIS(2, 0, 1, (float)(unsigned char)*w * 0.003921569f);
            }
        }
    } else {
        for (pv = V; pv < end; pv++) {
            c = (float*)pv;
            SINUS_AXIS_NW(0, 1, 2);
            SINUS_AXIS_NW(1, 0, 2);
            SINUS_AXIS_NW(2, 0, 1);
        }
    }
}

// Reinit (virtual slot 5): the b vector takes the a vector, f7C is cleared.
void GOM_sinus::Reinit(K3D_VisualInstance* vi) {
    b1C[0] = a10[0];
    b1C[1] = a10[1];
    b1C[2] = a10[2];
    f7C = 0.0f;
}

void GOM_sinus::Destroy() {
    for (unsigned long k = 0; k < 3; k++) {
        MTH_CurveDestroyFile(p4C[k]);
        MTH_CurveDestroyFile(p58[k]);
        MTH_CurveDestroyFile(p64[k]);
        MTH_CurveDestroyFile(p70[k]);
    }
    delete this;
}

GOM_sinus::~GOM_sinus() {}

// Loads the sinus: version, flags, then the twelve (or three) base floats; from version 2 the curve references
// of the four 3-curve lists (the curve 0x70 list from version 4), and from version 3 the mode byte.
GOM_sinus* GOM_sinus::po_CreateFromBuffer(unsigned long** buf) const {
    GOM_sinus* p = new GOM_sinus();
    unsigned long ver = RdU32(buf);
    if (ver == 0) {
        p->f04 = RdU32(buf);
        p->c28[0] = RdF32(buf);
        p->d34[0] = RdF32(buf);
        p->e40[0] = RdF32(buf);
    } else {
        p->f04 = RdU32(buf);
        p->c28[0] = RdF32(buf);
        p->d34[0] = RdF32(buf);
        p->e40[0] = RdF32(buf);
        p->c28[1] = RdF32(buf);
        p->d34[1] = RdF32(buf);
        p->e40[1] = RdF32(buf);
        p->c28[2] = RdF32(buf);
        p->d34[2] = RdF32(buf);
        p->e40[2] = RdF32(buf);
        p->a10[0] = RdF32(buf);
        p->a10[1] = RdF32(buf);
        p->a10[2] = RdF32(buf);
    }
    if (ver > 1) {
        for (unsigned long k = 0; k < 3; k++) {
            unsigned long v = RdU32(buf);
            if (v != 0) {
                fn_800312A4(v, &p->p4C[k], (void (*)())&MTH_p_Callback_CurveLoad, lbl_8054E0D0, 0);
            }
            v = RdU32(buf);
            if (v != 0) {
                fn_800312A4(v, &p->p58[k], (void (*)())&MTH_p_Callback_CurveLoad, lbl_8054E0D0, 0);
            }
            v = RdU32(buf);
            if (v != 0) {
                fn_800312A4(v, &p->p64[k], (void (*)())&MTH_p_Callback_CurveLoad, lbl_8054E0D0, 0);
            }
            if (ver > 3) {
                v = RdU32(buf);
                if (v != 0) {
                    fn_800312A4(v, &p->p70[k], (void (*)())&MTH_p_Callback_CurveLoad, lbl_8054E0D0, 0);
                }
            }
        }
    }
    if (ver > 2) {
        p->g84 = fn_8002C964((void**)buf, 2, 0);
    }
    return p;
}

extern "C" unsigned long fn_802572B4(void* self) { return 0x100000; }
