// WRG (wire anchor object) and ROPe (rope render object) engine functions, 0x801B372C-0x801B5210 (packet D0155).
// WRG: vptr +0x00, owner OBJ* +0x18, anchor count +0x20, anchor records (0x24 bytes each) +0x2C, pointer arrays +0x30/+0x34/+0x38.
// ROPe: vptr +0x00, flags +0x04, owner OBJ* +0x18, count +0x20, element array +0x34, K3D_GraphicInstance +0x6C, BV +0x70.
#include "LyN/lyn.h"

struct OBJ;
struct MDF;
struct LOA_tt_Ref;
struct BV_BoundingVolume;
struct MTH_tt_TrMatrix { char pad[0x90]; };
struct K3D_GraphicInstance;
struct K3D_Scene {
    void RegisterInstanceVisibility(K3D_GraphicInstance* inst, const unsigned short* ids, unsigned short count);
    void ComputeSectorListFromBV(unsigned char flag, const MTH_tt_TrMatrix* m, const BV_BoundingVolume* bv,
                                 unsigned long ul, unsigned short* sectors, unsigned long& count);    void UpdateInstanceSorting(K3D_GraphicInstance* inst);
};
struct K3D_Engine_ { char pad[0x10]; K3D_Scene* scene; };
struct MTH_tt_Vector2;
class K3D_S {
public:
    void DrawQuad(MTH_tt_Vector3* verts, MTH_tt_Vector2* uv, unsigned long* colors, unsigned long a, unsigned long b, unsigned long c);
};
struct WRG_Obj { virtual ~WRG_Obj(); };     // polymorphic element deleted through its deleting dtor (slot 0x08)
class K3D_GraphicInstance {
public:
    void SetMatrix(const MTH_tt_TrMatrix& m);
    void SetBV(BV_BoundingVolume* bv);
};

#define U32(p, off) (*(unsigned long*)((char*)(p) + (off)))
#define U8(p, off) (*(unsigned char*)((char*)(p) + (off)))

// ROPe layout (only the fields used so far).
class ROPe {
public:
    void UpdateRenderState(unsigned char);
    BV_BoundingVolume* po_UpdateBVChange(BV_BoundingVolume* bv);

    void* vt;                             // 0x00
    unsigned long flags;                  // 0x04
    char p08[0x10];
    OBJ* obj;                             // 0x18
    char p1c[4];
    unsigned long count;                  // 0x20
    char p24[0x10];
    void** arr34;                         // 0x34
    char p38[0x6C - 0x38];
    char inst[4];                         // 0x6C K3D_GraphicInstance
    BV_BoundingVolume* bv;                // 0x70
    char p74[0x668 - 0x74];
    void* p668;                           // 0x668
};

extern char lbl_804A807C[0x480];          // engine heap
extern char lbl_8044EEC0[0xF8];           // WRG vtable
extern void* lbl_8054DD80;                // LOA resource handle
extern K3D_Engine_* lbl_8054E090;         // K3D engine (scene at +0x10)
extern MTH_tt_TrMatrix MTH_gt_TrMatrixIdentity;
extern float lbl_8054F950;                // 50.0f
extern float lbl_8054DFE4;                // z of the line plane
extern float lbl_8054F060;                // 0.0f
extern float lbl_8054FC20;                // 0.004f
extern float lbl_8054F0DC;                // 0.5f
extern float lbl_8054F320;                // 0.1f
extern float lbl_8054F07C;                // 2.0f
extern float lbl_8054FC28;                // pi
extern float lbl_8054FC24;                // 1/32
extern unsigned char lbl_8054DFE0;        // table init flag
extern void* lbl_8054DD84;                // universe (CAM views)
extern void* lbl_8054E194;                // CAM view used by the transform
extern void* lbl_8054E178;                // K3D_S renderer
extern float lbl_804BEFB8[64];            // (cos, sin) table of 32 angles
extern unsigned long lbl_8044EFB8[16];
extern float lbl_8054F078;                // 1.0f
extern float lbl_8054FC10;                // 300.0f

extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" long fn_80031E0C(void* self);
extern "C" long fn_800312A4(unsigned long, void**, void (*)(LOA_tt_Ref*), OBJ*, long);
extern "C" void fn_8022A8A8(void* p);
extern "C" void fn_8022B144(void* obj, void* res, long flag);
extern "C" void fn_801117E4(void* p, long a, long b);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" long fn_80035C10(long, unsigned long);
extern "C" void* fn_800829C0(void* universe, long id);
// Camera 3D -> 2D projection (defined in render_802A282C.cpp as (view, out, in, flag, vx, vy, vw, vh)). The PPC ABI
// assigns r3-r6 / f1-f4 per register class, so this order is call-compatible; the call-site evaluation order in
// ROPeSystem::Render shows the original prototype lists the four viewport floats before `in` and `flag`.
// The definition takes (view, out, in, flag, 4 floats). Same registers on the Wii; a PC build needs the real order.
#ifdef RS2_NATIVE
extern "C" void fn_802A2B94(void* view, MTH_tt_Vector3* out, const MTH_tt_Vector3* in, unsigned long flag, float vx, float vy, float vw, float vh);
#define ROPE_PROJECT(out, f, in) fn_802A2B94(lbl_8054E194, out, in, 1, (f)[0], (f)[1], (f)[2], (f)[3])
#else
extern "C" void fn_802A2B94(void* view, MTH_tt_Vector3* out, float vx, float vy, float vw, float vh, const MTH_tt_Vector3* in,
                            unsigned long flag);
#define ROPE_PROJECT(out, f, in) fn_802A2B94(lbl_8054E194, out, (f)[0], (f)[1], (f)[2], (f)[3], in, 1)
#endif
extern "C" double cos(double);
extern "C" double sin(double);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void* __ct__3WRGFv(void* self);
extern "C" void fn_801B3E90(void* self, long i);
extern "C" long fn_8003101C(void* loader, void* ref, long* out, long b, long c, long d);
extern "C" long fn_801216E8(char* obj, long cur, void* ref4);
extern "C" void fn_801217E8(char* obj, void* p);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long a, long b);
extern "C" unsigned long fn_8002CD98(void* cursor, long n, long a);
extern "C" float fn_8002CE54(void* cursor, long n, long a);
extern "C" unsigned char fn_8002C964(void* cursor, long kind, long flags);
extern "C" void fn_8002D720(void* dst, void* cur, unsigned long n, long type, long flags);
extern "C" void fn_8002D9B8(void* dst, void* cur, long n, long type, long flags);
extern "C" void fn_8002DD9C(void* dst, void* cur, unsigned char mode, const char* name);
extern "C" unsigned long fn_80026B40(unsigned long v);
extern "C" void fn_80113E74(LOA_tt_Ref* ref);
struct K3D_visual { static void p_Callback_LoadVisual(LOA_tt_Ref* loa); };
struct K3D_material { static void p_Callback_LoadMaterial(LOA_tt_Ref* loa); };
#define U16(p, off) (*(unsigned short*)((char*)(p) + (off)))
#define PTR(p, off) (*(char**)((char*)(p) + (off)))
#define F32(p, off) (*(float*)((char*)(p) + (off)))
extern "C" unsigned long* fn_802CC540(long);       // current heap context table (index at heap +0x388)
struct WRG_Pool { void** data; unsigned long count; unsigned long cap; unsigned long perChunk; unsigned long align; };
struct WRG_PoolBlk { unsigned long link; unsigned long perChunk; unsigned long used; char* items; };
extern "C" void* fn_800401B0(void* heap, unsigned long total, unsigned long elem, void* slot);
extern "C" void* fn_80168918(void* blk);
extern "C" long fn_80168958(WRG_Pool* pool, unsigned long n);
extern "C" void* __ct__18K3D_VisualInstanceFv(void* self);
extern "C" void __ct__9BV_SphereFv(void* self);
extern "C" void __dt__9BV_SphereFv(void* self, long flag);
extern "C" void __register_global_object(void* obj, void* dtor, void* handle);
extern "C" void* memset(void* d, int c, unsigned long n);
float MTH_f32_TrMatrixGetMaxScaleDiag(const MTH_tt_TrMatrix* m);
extern float lbl_8054F178;                 // box init (large)
extern float lbl_8054FC18;                 // box init (small)
extern float lbl_8054DBB8;                 // float constant passed by address
extern "C" void fn_801AEC3C(void* self, void* p);
struct ROPeElemCopy { char b[0x38]; };
struct ROPeBoxArg { unsigned long pad[3]; float v[6]; };
extern char lbl_804BEF98[0x40];            // static BV_Sphere
extern char lbl_804BEF88[0x10];            // its global-object handle
extern signed char lbl_8054DFD8;           // sphere initialised flag
extern void* lbl_8054DF60;                 // instance pool (block list)
class K3D_geometric { public: void ComputeBV(MTH_tt_Vector3* v, MTH_tt_TrMatrix* m); };
class K3D_VertexFormatManager { public: unsigned long* GetVertexFormat(unsigned long flags); };

#define VT_OF(p) (*(void***)(void*)(p))

// Dummy class with virtual slots only: a virtual call through it loads `lwz r12,0(r3); lwz r12,slot(r12)` (slot k at
// 8 + 4*k). f7 = slot 0x24 (arr30 element release), f25 = slot 0x6c (po_GetNewInstance).
struct WRG_VD_ {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual void* f25(OBJ* o, MDF* m);
};

struct WRG_Rec {                          // 0x24 bytes: one anchor
    float a00;
    float a04;
    float a08;
    char p0c[8];
    void* p14;                            // freed with fn_801117E4 (zeroed by the dtor)
    unsigned long count18;                // number of entries in arr20
    unsigned long p1c;
    void** arr20;                         // +0x20
};

class WRG {
public:
    virtual ~WRG();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    static WRG* p_Callback_LoadWRG(LOA_tt_Ref* loa);
    WRG* po_GetNewInstance(OBJ* o, MDF* m);
    void Destroy(unsigned long a, unsigned long b);
    WRG* po_Duplicate(OBJ* o, unsigned long ul, MDF* m);
    void SetAnchorNumber(unsigned long n);
    void SetAnchorHungObjNumber(int idx, unsigned long n);
    void CreateWireMesh(int i);
    long Load(OBJ* obj, unsigned long ul, void** pp);
    void AfterLoading();

    char p04[6];                          // 0x00 vptr (compiler-supplied, lbl_8044EEC0)
    unsigned short kind;                  // 0x0A (0x43)
    char p0c[0x0C];
    OBJ* obj;                             // 0x18
    char p1c[4];
    unsigned long count;                  // 0x20 anchors
    unsigned long p24;                    // 0x24
    void* p28;                            // 0x28 (LOA-referenced object)
    WRG_Rec* recs;                        // 0x2C
    void** arr30;                         // 0x30
    void** arr34;                         // 0x34
    void** arr38;                         // 0x38
    long p3c;                             // 0x3C (-1)
    long p40;                             // 0x40 (-2)
    float p44;                            // 0x44 (1.0)
    float p48;                            // 0x48 (1.0)
    unsigned char p4c;                    // 0x4C (1)
    char p4d[3];
    float p50;                            // 0x50 (300.0)
    float p54;                            // 0x54 (1.0)
    long p58;                             // 0x58 (1)
};

// ---- 0x801B3984: WRG::po_GetNewInstance(OBJ*, MDF*), this unused: reuse the MDF block if given, else allocate.
WRG* WRG::po_GetNewInstance(OBJ* o, MDF* m) {
    WRG* w;
    if (m != 0) {
        w = (WRG*)m;
    } else {
        w = (WRG*)fn_8001CBD8(lbl_804A807C, 0x5C);
        if (w != 0) {
            w = (WRG*)__ct__3WRGFv(w);
        }
    }
    w->obj = o;
    return w;
}

// ---- 0x801B39E4: WRG::Destroy(unsigned long a, unsigned long b): when b == 0 and the object is released, the
// base teardown runs and a != 0 deletes the object through its vtable (slot 0x08, deleting flag 1).
void WRG::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        if (fn_80031E0C(this) != 0) {
            fn_80120F5C(this, 1, 0);
            if (a != 0) {
                delete this;
            }
        }
    }
}

// ---- 0x801B3A5C: WRG::po_Duplicate(OBJ*, unsigned long, MDF*)
WRG* WRG::po_Duplicate(OBJ* o, unsigned long ul, MDF* m) {
    WRG* n = (WRG*)((WRG_VD_*)this)->f25(o, m);
    n->p50 = this->p50;
    n->p54 = this->p54;
    n->p58 = this->p58;
    n->p28 = this->p28;
    LOA_AddRefToAddress__FPvl(this->p28, 1);
    fn_8012107C(this, o, n, ul);
    return n;
}

// ---- 0x801B3AF0: WRG::SetAnchorNumber(unsigned long n): resize the anchor records and their pointer arrays.
void WRG::SetAnchorNumber(unsigned long n) {
    if (n == this->count) {
        return;
    }
    if (n < this->count) {
        for (unsigned long i = n; i < this->count; i++) {
            if (this->recs[i].p14 != 0) {
                fn_801117E4(this->recs[i].p14, 0, 0);
            }
            for (unsigned long j = 0; j < this->recs[i].count18; j++) {
                if (this->recs[i].arr20[j] != 0) {
                    fn_801117E4(this->recs[i].arr20[j], 0, 0);
                }
                this->recs[i].arr20[j] = 0;
            }
            if (i != 0) {
                if (this->arr30[i - 1] != 0) {
                    ((WRG_VD_*)this->arr30[i - 1])->f7();
                    this->arr30[i - 1] = 0;
                }
            }
            if (i != 0) {
                if (this->arr34[i - 1] != 0) {
                    delete (WRG_Obj*)this->arr34[i - 1];
                    this->arr34[i - 1] = 0;
                }
            }
        }
    }
    if (this->count != 0) {
        this->recs = (WRG_Rec*)fn_800404E8(lbl_804A807C, this->recs, n * 0x24);
        this->arr30 = (void**)fn_800404E8(lbl_804A807C, this->arr30, n * 4);
        this->arr34 = (void**)fn_800404E8(lbl_804A807C, this->arr34, n * 4);
        this->arr38 = (void**)fn_800404E8(lbl_804A807C, this->arr38, n * 4);
    } else {
        this->recs = (WRG_Rec*)fn_8001CBD8(lbl_804A807C, n * 0x24);
        this->arr30 = (void**)fn_8001CBD8(lbl_804A807C, n * 4);
        this->arr34 = (void**)fn_8001CBD8(lbl_804A807C, n * 4);
        this->arr38 = (void**)fn_8001CBD8(lbl_804A807C, n * 4);
    }
    if (n > this->count) {
        for (unsigned long k = this->count; k < n; k++) {
            this->recs[k].a00 = 50.0f;
            this->recs[k].a04 = 1.0f;
            this->recs[k].a08 = 1.0f;
            this->recs[k].p14 = 0;
            this->recs[k].count18 = 0;
            this->recs[k].p1c = 0;
            this->arr30[k] = 0;
            this->arr34[k] = 0;
            this->arr38[k] = 0;
        }
    }
    this->count = n;
}

// ---- 0x801B3D94: WRG::SetAnchorHungObjNumber(int idx, unsigned long n): resize one anchor's arr20.
void WRG::SetAnchorHungObjNumber(int idx, unsigned long n) {
    WRG_Rec* rec = &this->recs[idx];
    if (n == rec->count18) {
        return;
    }
    if (n < rec->count18) {
        for (unsigned long k = n; k < rec->count18; k++) {
            if (rec->arr20[k] != 0) {
                fn_801117E4(rec->arr20[k], 0, 0);
            }
            rec->arr20[k] = 0;
        }
    }
    if (rec->count18 != 0) {
        rec->arr20 = (void**)fn_800404E8(lbl_804A807C, rec->arr20, n * 4);
    } else {
        rec->arr20 = (void**)fn_8001CBD8(lbl_804A807C, n * 4);
    }
    if (n > rec->count18) {
        for (unsigned long k = rec->count18; k < n; k++) {
            rec->arr20[k] = 0;
        }
    }
    rec->count18 = n;
}

// ---- 0x801B3E94: unsigned long WRG::u32_GetAbleFlags(): returns 0.
extern "C" unsigned long fn_801B3E94(void* self) {
    return 0;
}

// ---- 0x801B3E9C: WRG::p_Callback_LoadWRG(LOA_tt_Ref*): LOA callback that builds the wire object from the stream
// (anchor records, per-anchor LOA sub-requests). Returns the new WRG or 0.
WRG* WRG::p_Callback_LoadWRG(LOA_tt_Ref* ref) {
    char tmpbuf[0x5C];
    __ct__3WRGFv(tmpbuf);
    long cur;
    long size;
    cur = fn_8003101C(lbl_8054DD80, ref, &size, 0, 0, -1);
    if (cur == 0) {
        ((WRG*)tmpbuf)->WRG::~WRG();
        return 0;
    }
    WRG* w = ((WRG*)tmpbuf)->po_GetNewInstance((OBJ*)PTR(ref, 0x8), 0);
    cur = fn_801216E8((char*)w, cur, PTR(ref, 0x4));
    if (cur == 0) {
        delete w;
        ((WRG*)tmpbuf)->WRG::~WRG();
        return 0;
    }
    w->SetAnchorNumber(fn_8002CCDC(&cur, 2, 0, 0));
    w->p24 = w->count;
    w->p3c = fn_8002CD98(&cur, 2, 0);
    w->p40 = fn_8002CD98(&cur, 2, 0);
    w->p44 = fn_8002CE54(&cur, 2, 0);
    w->p48 = fn_8002CE54(&cur, 2, 0);
    w->p4c = fn_8002C964(&cur, 2, 0);
    unsigned long h = fn_8002CCDC(&cur, 2, 0, 0);
    if (h != 0) {
        fn_800312A4(h, (void**)&w->p28, (void (*)(LOA_tt_Ref*))&K3D_material::p_Callback_LoadMaterial, 0, 0);
    }
    if (U16(w, 0x8) != 0) {
        fn_8002CE54(&cur, 2, 0);
        if (U16(w, 0x8) > 1) {
            fn_8002CE54(&cur, 2, 0);
            fn_8002CD98(&cur, 2, 0);
        }
        w->p50 = fn_8002CE54(&cur, 2, 0);
        w->p58 = fn_8002CCDC(&cur, 2, 0, 0);
    }
    if (U16(w, 0x8) > 2) {
        fn_8002CE54(&cur, 2, 0);
    }
    for (long i = 0; i < (long)w->count; i++) {
        w->recs[i].a00 = fn_8002CE54(&cur, 2, 0);
        w->recs[i].a04 = fn_8002CE54(&cur, 2, 0);
        w->recs[i].a08 = fn_8002CE54(&cur, 2, 0);
        if (U16(w, 0x8) == 0) {
            fn_8002CE54(&cur, 2, 0);
        }
        unsigned long h1 = fn_8002CCDC(&cur, 2, 0, 0);
        if (h1 != 0) {
            fn_800312A4(h1, (void**)&w->recs[i].p14, (void (*)(LOA_tt_Ref*))fn_80113E74, 0, 0);
        }
        if (fn_8002C964(&cur, 2, 0)) {
            w->arr38[i] = fn_8001CBD8(lbl_804A807C, 0x14);
            fn_8002D720(0, &cur, 0x20, 3, 0);
            ((unsigned long*)w->arr38[i])[0] = fn_8002CCDC(&cur, 2, 0, 0);
            ((unsigned long*)w->arr38[i])[2] = fn_8002CCDC(&cur, 2, 0, 0);
            ((unsigned long*)w->arr38[i])[1] = fn_8002CCDC(&cur, 2, 0, 0);
            ((void**)w->arr38[i])[3] = fn_8001CBD8(lbl_804A807C, ((unsigned long*)w->arr38[i])[1] * 4);
            fn_8002D9B8(((void**)w->arr38[i])[3], &cur, ((long*)w->arr38[i])[1], 2, 0);
            fn_8002DD9C(0, &cur, 1, 0);
            fn_8002DD9C(0, &cur, 1, 0);
            for (unsigned long j = 0; j < ((unsigned long*)w->arr38[i])[1]; j++) {
                ((unsigned long**)w->arr38[i])[3][j] = fn_80026B40(((unsigned long**)w->arr38[i])[3][j]);
            }
            ((void**)w->arr38[i])[4] = 0;
        } else {
            w->arr38[i] = 0;
        }
        if (fn_8002C964(&cur, 2, 0)) {
            unsigned long h2 = fn_8002CCDC(&cur, 2, 0, 0);
            if (h2 != 0) {
                fn_800312A4(h2, (void**)((char*)w->arr30 + i * 4), (void (*)(LOA_tt_Ref*))&K3D_visual::p_Callback_LoadVisual, 0, 0);
            }
        } else {
            w->arr30[i] = 0;
        }
        w->SetAnchorHungObjNumber((int)i, fn_8002CCDC(&cur, 2, 0, 0));
        w->recs[i].p1c = w->recs[i].count18;
        for (unsigned long j = 0; j < w->recs[i].count18; j++) {
            unsigned long h3 = fn_8002CCDC(&cur, 2, 0, 0);
            if (h3 != 0) {
                fn_800312A4(h3, (void**)((char*)w->recs[i].arr20 + j * 4), (void (*)(LOA_tt_Ref*))fn_80113E74, 0, 0);
            }
        }
    }
    fn_801217E8((char*)w, PTR(ref, 0x4));
    ((WRG*)tmpbuf)->WRG::~WRG();
    return w;
}

// ---- 0x801B4410: WRG::Load(OBJ*, unsigned long, void**), this unused
long WRG::Load(OBJ* obj, unsigned long ul, void** pp) {
    fn_800312A4(ul, pp, (void (*)(LOA_tt_Ref*))&WRG::p_Callback_LoadWRG, obj, 0);
    return 1;
}

// ---- 0x801B4450: WRG::AfterLoading()
void WRG::AfterLoading() {
    if (this->p28 != 0) {
        fn_8022B144(this->p28, lbl_8054DD80, 0);
    }
    if (this->count != 0) {
        for (long i = 0; i < (long)this->count - 1; i++) {
            fn_801B3E90(this, i);
            *(void**)((char*)this->arr34[i] + 0x16C) = this->arr38[i];
        }
    }
}

// Virtual interfaces used by CreateWireMesh (dummy slots fill the vtable up to the used one; slot = 8 + 4 * index).
class WRG_Geo {                           // K3D geometry: slot 0x20 returns its vertex-format flags
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual unsigned long GetVertexFlags();
};
struct WRG_VisualHead { unsigned long h; };
class WRG_Visual : public WRG_VisualHead {   // K3D visual (vptr at +4): slot 0x48 fills a bounding sphere from a matrix
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void ComputeBV(void* matrix, void* sphere);
};
class WRG_VT {                            // WRG's own vtable: slot 0x4C refreshes the render state (one byte arg, 0)
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void UpdateRenderState(unsigned char b);
};

// Inlined TOOdynpool<K3D_VisualInstance>::po_AllocItem: first free item of the existing pages, else a new page of
// perChunk 0x180-byte items (free list linked by index through the first word) appended to the page vector.
// Locals declared up front: "hdr" before "size" reproduces most of the target's register choice.
inline __attribute__((always_inline)) void* WRG_PoolAlloc(WRG_Pool* pool) {
    unsigned long hdr;
    unsigned long size;
    unsigned long k;
    unsigned long align;
    char* page;
    long ok;
    unsigned long* tbl;
    char* heap;
    for (k = 0; k < pool->count; k++) {
        void* it = fn_80168918(pool->data[k]);
        if (it != 0) {
            return it;
        }
    }
    align = pool->align;
    unsigned long rem = 0x10 % align;
    unsigned long pad = (rem != 0) ? align - rem : 0;
    hdr = pad + 0x10;
    size = hdr + pool->perChunk * 0x180;
    tbl = fn_802CC540(0);
    heap = lbl_804A807C;
    page = (char*)fn_800401B0(heap, size, align, *(void**)(heap + (tbl ? tbl[U32(heap, 0x388)] : 0) * 0x2c + 0x3c));
    if (page != 0) {
        WRG_PoolBlk* ph = (WRG_PoolBlk*)page;
        char* items;
        unsigned long cnt = pool->perChunk;
        ph->link = 0;
        ph->perChunk = cnt;
        ph->used = 0;
        items = page + hdr;
        if (items != 0) {
            ph->items = items;
        } else {
            ph->items = page + 0x10;
        }
        unsigned long j;
        char* it = ph->items;
        for (j = 0; j < cnt - 1; j++) {
            *(unsigned long*)it = j + 1;
            it += 0x180;
        }
        *(long*)it = -1;
    }
    if (pool->data == 0 || pool->count == pool->cap) {
        unsigned long mx = pool->cap;
        unsigned long nc = ((mx * 3) >> 1) + 4;
        if (nc > mx * 2) {
            nc = mx * 2;
        }
        if (nc < 4) {
            nc = 4;
        }
        ok = fn_80168958(pool, nc);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pool->data[pool->count] = page;
        unsigned long c = pool->count + 1;
        if (c > pool->cap) {
            fn_80168958(pool, c);
        }
        pool->count = c;
    }
    unsigned long last = pool->count - 1;
    return fn_80168918(pool->data[last]);
}

// ---- 0x801B44E4: WRG::CreateWireMesh(int i): builds the K3D visual instance of anchor i from its geometry.
// The instance comes from a block pool (lbl_8054DF60: block list +0x0, count +0x4, capacity +0x8, elements per block
// +0xC, element size +0x10); a new block is a free list of 0x180-byte elements linked through their first word.
// The old instance (arr34[i]) is deleted through its virtual destructor first; afterwards the geometry's vertex
// flags get 0x1000 / 0x2000 when the instance's sort ids (+0xFC / +0x100) are -1/-2 or found in the geometry's
// id list (+0x44 count, +0x48 entries of 0x14 bytes), and the vertex format is refreshed when it changed.
// NONMATCHING: 98.1% register numbering of the page alignment / header size in the inlined pool allocator (r29/r31 swapped) and the
// order of two argument setups before SetMatrix; logic verified
void WRG::CreateWireMesh(int i) {
    void* geo = this->arr30[i];
    if (geo == 0) {
        return;
    }
    ((K3D_geometric*)geo)->ComputeBV(0, 0);
    U32(geo, 0x20) |= 0x8000;
    if (this->arr34[i] != 0) {
        delete (WRG_Obj*)this->arr34[i];
    }
    void* inst = WRG_PoolAlloc((WRG_Pool*)lbl_8054DF60);
    if (inst != 0) {
        inst = __ct__18K3D_VisualInstanceFv(inst);
    }
    char* v = (char*)inst;
    U32(v, 0xB8) = (unsigned long)geo;
    U32(v, 0xBC) = (unsigned long)geo;
    U32(v, 0x148) = U32(geo, 0x9C);
    U32(v, 0xC0) = (unsigned long)this->p28;
    U32(v, 0xC4) = 0x40E1;
    U32(v, 0x14) = 0x40E1;
    U32(v, 0x8) |= 0x20000;
    MTH_tt_TrMatrix tm;
    memset(&tm, 0, 0x90);
    float* tf = (float*)&tm;
    tf[31] = lbl_8054F078;
    tf[26] = lbl_8054F078;
    tf[21] = lbl_8054F078;
    tf[16] = lbl_8054F078;
    tf[15] = lbl_8054F078;
    tf[10] = lbl_8054F078;
    tf[5] = lbl_8054F078;
    tf[0] = lbl_8054F078;
    ((K3D_GraphicInstance*)v)->SetMatrix(tm);
    ((K3D_GraphicInstance*)v)->SetBV(*(BV_BoundingVolume**)((char*)geo + 0x14));
    U32(v, 0xFC) = this->p3c;
    U32(v, 0x100) = this->p40;
    U32(v, 0x104) = this->p3c;
    U32(v, 0x108) = this->p3c;
    F32(v, 0x10C) = this->p44;
    F32(v, 0x110) = this->p48;
    U8(v, 0xCE) = this->p4c;
    U32(v, 0xE0) = this->p58;
    F32(v, 0x20) = this->p50;
    if (U32(lbl_8054E178, 0x19E68) != 0 && U32(v, 0x4) != 0) {
        if (lbl_8054DFD8 == 0) {
            __ct__9BV_SphereFv(lbl_804BEF98);
            __register_global_object(lbl_804BEF98, (void*)__dt__9BV_SphereFv, lbl_804BEF88);
            lbl_8054DFD8 = 1;
        }
        ((WRG_Visual*)*(void**)(v + 0x4))->ComputeBV(v + 0x28, lbl_804BEF98);
        if (F32(lbl_804BEF98, 0x1C) > lbl_8054F060) {
            float f1 = MTH_f32_TrMatrixGetMaxScaleDiag((const MTH_tt_TrMatrix*)(v + 0x28));
            float f2 = F32(lbl_8054E178, 0xD30) * F32(lbl_804BEF98, 0x1C);
            float f3 = f2 * f1;
            F32(v, 0xDC) = F32(v, 0x20) / f3;
            lbl_8054E090->scene->UpdateInstanceSorting((K3D_GraphicInstance*)v);
        }
    }
    unsigned long flags = ((WRG_Geo*)geo)->GetVertexFlags();
    long fc = (long)U32(v, 0xFC);
    if (fc == -1 && (long)U32(v, 0x100) == -2) {
        U32(v, 0x104) = (unsigned long)-2;
        flags |= 0x1000;
        U32(v, 0x108) = (unsigned long)-1;
        U32(geo, 0x10) |= 0x1000;
    } else if (fc == -2) {
        U32(v, 0x104) = (unsigned long)-2;
        flags |= 0x1000;
        U32(geo, 0x10) |= 0x1000;
    } else if ((long)U32(v, 0x100) == -2) {
        U32(v, 0x108) = (unsigned long)-2;
        flags |= 0x2000;
        U32(geo, 0x10) |= 0x2000;
    }
    long k;
    unsigned long j;
    for (j = 0; j < U32(geo, 0x44); j++) {
        k = *(long*)(*(char**)((char*)geo + 0x48) + j * 0x14);
        if ((long)U32(v, 0xFC) == k) {
            flags |= 0x1000;
            U32(geo, 0x10) |= 0x1000;
            if ((flags & 0x3000) == 0x3000) {
                break;
            }
        } else if ((long)U32(v, 0x100) == k) {
            flags |= 0x2000;
            U32(geo, 0x10) |= 0x2000;
            if ((flags & 0x3000) == 0x3000) {
                break;
            }
        }
    }
    unsigned long* fmt = (unsigned long*)U32(v, 0x148);
    if (fmt == 0 || *fmt != flags) {
        void* mgr = *(void**)((char*)lbl_8054E178 + 0x19E58);
        U32(v, 0x148) = (unsigned long)((K3D_VertexFormatManager*)mgr)->GetVertexFormat(flags);
    }
    this->arr30[i] = geo;
    this->arr34[i] = v;
    ((WRG_VT*)this)->UpdateRenderState(0);
}

// ---- 0x801B3E90: WRG::ComputeWirePositions(int): tail call to CreateWireMesh.
extern "C" void fn_801B3E90(void* self, long i) {
    ((WRG*)self)->CreateWireMesh((int)i);
}

// ---- 0x801B37C4: WRG::~WRG() (deleting). Frees the anchor records and arrays.
WRG::~WRG() {
    void* p28 = this->p28;
    if (p28 != 0) {
        fn_8022A8A8(p28);
    }
    this->p28 = 0;
    for (unsigned long i = 0; i < this->count; i++) {
        if (this->recs[i].p14 != 0) {
            fn_801117E4(this->recs[i].p14, 0, 0);
        }
        this->recs[i].p14 = 0;
        for (unsigned long j = 0; j < this->recs[i].count18; j++) {
            if (this->recs[i].arr20[j] != 0) {
                fn_801117E4(this->recs[i].arr20[j], 0, 0);
            }
            this->recs[i].arr20[j] = 0;
        }
        if (this->recs[i].count18 != 0) {
            fn_800403C4(lbl_804A807C, this->recs[i].arr20);
        }
        if (this->arr30[i] != 0) {
            ((WRG_VD_*)this->arr30[i])->f7();
        }
        if (this->arr34[i] != 0) {
            delete (WRG_Obj*)this->arr34[i];
        }
    }
    if (this->count != 0) {
        fn_800403C4(lbl_804A807C, this->recs);
        fn_800403C4(lbl_804A807C, this->arr30);
        fn_800403C4(lbl_804A807C, this->arr34);
        fn_800403C4(lbl_804A807C, this->arr38);
    }
}

// ---- 0x801B372C: WRG constructor (returns this). Defined after its callers so it is not inlined into them.
extern "C" void* __ct__3WRGFv(void* self) {
    WRG* w = (WRG*)self;
    fn_80120F20(self);
    *(void**)self = (void*)lbl_8044EEC0;
    w->kind = 0x43;
    w->count = 0;
    w->p24 = 0;
    w->p28 = 0;
    w->recs = 0;
    w->arr30 = 0;
    w->arr34 = 0;
    w->arr38 = 0;
    w->p4c = 1;
    w->p3c = -1;
    w->p40 = -2;
    w->p44 = 1.0f;
    w->p48 = 1.0f;
    w->p50 = 300.0f;
    w->p54 = 1.0f;
    w->p58 = 1;
    return self;
}

class ROPeVT {                            // ROPe vtable: slot 0x5C refreshes the sector visibility of the elements
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20();
    virtual void RefreshVisibility();
};

// ---- 0x801B4A4C: fn_801B4A4C(ROPe*): sector registration of the element list (no real name yet).
extern "C" void fn_801B4A4C(ROPe* self) {
    unsigned long cnt = 0;
    unsigned short sectors[8];
    if (self->count != 0) {
        ((ROPeVT*)self)->RefreshVisibility();
        for (long i = 0; i < (long)self->count - 1; i++) {
            void* e = self->arr34[i];
            if (e != 0) {
                lbl_8054E090->scene->ComputeSectorListFromBV(U8(self->obj, 0x78), (const MTH_tt_TrMatrix*)((char*)e + 0x28),
                                                             *(const BV_BoundingVolume**)((char*)e + 4), 8, sectors, cnt);
                unsigned short n = (cnt != 0) ? (unsigned short)cnt : U8(self->obj, 0x74);
                const unsigned short* ids = (cnt != 0) ? sectors : (const unsigned short*)((char*)self->obj + 0x64);
                lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)self->arr34[i], ids, n);
            }
        }
    }
}

// ---- 0x801B4B3C: ROPe::ApplyAlways() (empty)
extern "C" void fn_801B4B3C(void* self) {
}

// ---- 0x801B4B40: ROPe bounding box (no real name yet): min/max over every element's segment list, grown by the
// margin at +0x680, handed to the bounding volume at +0x70 (vptr at +4, slot 4), then the instance at +0x6C is set
// to 0 through its vtable slot 3. Every segment's two end points are also copied into the per-element arrays of
// the record list at +0x670 (stride 0xC: point array A, point array B, count).
// The box virtual receives the 6 bounds both in the 0x24-byte box at +0xC..+0x24 and in f1-f6 (the target keeps
// minx..maxz in f1..f6 for the call).
// BV object with its vptr at +4 (a 4-byte non-polymorphic head first).
struct ROPeBVHead { unsigned long h; };
class ROPeBV : public ROPeBVHead {
public:
    virtual void v0();
    virtual void v1();
    virtual void SetBox(ROPeBoxArg* box, float x0, float y0, float z0, float x1, float y1, float z1);
};
class ROPeInst {                          // K3D graphic instance at ROPe+0x6C
public:
    virtual void v0();
    virtual void SetBV(BV_BoundingVolume* bv);
};
// NONMATCHING: 99.7% only the struct-copy counter/pointer pair (r7/r6 swapped in the e = element copy); logic verified
extern "C" void fn_801B4B40(void* self) {
    fn_801AEC3C((char*)self + 0x22C, &lbl_8054DBB8);
    // Declared up front in this order (searched): it reproduces the target's register choice for the loop variables;
    // the variable declared last (seg) gets the callee-saved register.
    char* rec;
    register float t;                     // paired-single copy temp (f0)
    unsigned long n;
    register MTH_tt_Vector3* d;
    register MTH_tt_Vector3* a;
    unsigned long j;
    register MTH_tt_Vector3* b;
    unsigned long k;
    char* seg;
    n = U32(self, 0x674);
    if (n != 0 && *(void**)((char*)self + 0x668) != 0) {
        float minx, miny, minz, maxx, maxy, maxz;
        minx = miny = minz = lbl_8054F178;
        maxx = maxy = maxz = lbl_8054FC18;
        for (k = 0; k < n; k++) {
            ROPeElemCopy e = *(ROPeElemCopy*)((char*)self + k * 0x38 + 0x27C + 4);
            rec = *(char**)((char*)self + 0x670) + k * 0xC;
            seg = *(char**)(e.b + 0x14);
            for (j = 0; j < *(unsigned long*)(rec + 8); j++) {
                a = *(MTH_tt_Vector3**)(seg + 0xC);
                d = &(*(MTH_tt_Vector3**)rec)[j];
                asm {
                    psq_l t, 0(a), 0, 0
                    psq_st t, 0(d), 0, 0
                    psq_l t, 8(a), 1, 0
                    psq_st t, 8(d), 1, 0
                }
                b = *(MTH_tt_Vector3**)(seg + 0x10);
                d = &(*(MTH_tt_Vector3**)(rec + 4))[j];
                asm {
                    psq_l t, 0(b), 0, 0
                    psq_st t, 0(d), 0, 0
                    psq_l t, 8(b), 1, 0
                    psq_st t, 8(d), 1, 0
                }
                if (a->x < minx) {
                    minx = a->x;
                }
                if (b->x < minx) {
                    minx = b->x;
                }
                if (a->x > maxx) {
                    maxx = a->x;
                }
                if (b->x > maxx) {
                    maxx = b->x;
                }
                if (a->y < miny) {
                    miny = a->y;
                }
                if (b->y < miny) {
                    miny = b->y;
                }
                if (a->y > maxy) {
                    maxy = a->y;
                }
                if (b->y > maxy) {
                    maxy = b->y;
                }
                if (a->z < minz) {
                    minz = a->z;
                }
                if (b->z < minz) {
                    minz = b->z;
                }
                if (a->z > maxz) {
                    maxz = a->z;
                }
                if (b->z > maxz) {
                    maxz = b->z;
                }
                seg = *(char**)(seg + 0x20);
            }
        }
        void* bv = *(void**)((char*)self + 0x70);
        if (bv != 0) {
            float m = F32(self, 0x680);
            minx = minx - m;
            maxx = maxx + m;
            miny = miny - m;
            maxy = maxy + m;
            minz = minz - m;
            maxz = maxz + m;
            ROPeBoxArg bx;
            bx.v[0] = minx;
            bx.v[1] = miny;
            bx.v[2] = minz;
            bx.v[3] = maxx;
            bx.v[4] = maxy;
            bx.v[5] = maxz;
            ((ROPeBV*)bv)->SetBox(&bx, minx, miny, minz, maxx, maxy, maxz);
            ((ROPeInst*)((char*)self + 0x6C))->SetBV(0);
        }
    }
}

// ---- 0x801B4D88: ROPe::UpdateRenderState(unsigned char): the argument is unused. Visible in the owner's sectors
// when the rope has elements (+0x668), is enabled (flags 0x8) and either always visible (0x40) or its OBJ has 0x800.
// The flags word is read through two different access paths (U32 / member): the target reloads it after the OBJ test.
void ROPe::UpdateRenderState(unsigned char) {
    unsigned long on = 0;
    if (this->p668 != 0) {
        if ((U32(this, 4) & 0x40) != 0 || (U32(this->obj, 0x18) & 0x800) != 0) {
            if ((this->flags & 0x8) != 0) {
                on = 1;
            }
        }
    }
    ((ROPeVT*)this)->RefreshVisibility();
    if (on != 0) {
        lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)this->inst, (const unsigned short*)((char*)this->obj + 0x64), (unsigned short)U8(this->obj, 0x74));
    } else {
        lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)this->inst, 0, 0);
    }
}

// ---- 0x801B4E50: ROPe::po_UpdateBVChange(BV_BoundingVolume*): hands the bounding volume to the instance, returns this->bv.
BV_BoundingVolume* ROPe::po_UpdateBVChange(BV_BoundingVolume* bv) {
    ((ROPeInst*)this->inst)->SetBV(bv);
    return this->bv;
}

// ---- 0x801B4E90: tail call, sets the instance matrix to identity.
extern "C" void fn_801B4E90(void* self) {
    ((K3D_GraphicInstance*)((char*)self + 0x6C))->SetMatrix(MTH_gt_TrMatrixIdentity);
}

// ---- 0x801B4EA0: Graphics_DrawLine(void*, MTH_tt_Vector3*, MTH_tt_Vector3*, unsigned long, float): a thin quad
// of half-width 0.5 * 0.004 / |b - a| in the xy plane, perpendicular to the segment. The float argument is unused.
// The reciprocal is the hardware estimate (fres, guarded against 0) and the scaling is inline ps_muls0. The colour is
// rotated from 0xAARRGGBB to 0xRRGGBBAA.
// qq (a copy of q) is reused as the pointer to the direction vector for the inline paired-single scaling: that shares
// one saved register between them like the target (without the copy the r29/r30/r31 order of self/colour/q comes out
// permuted).
void Graphics_DrawLine(void* self, MTH_tt_Vector3* p, MTH_tt_Vector3* q, unsigned long color, float width) {
    if (self != 0) {
        MTH_tt_Vector3* qq = q;
        K3D_S* ks = (K3D_S*)self;
        color = ((color & 0xFFFFFF) << 8) | ((color & 0xFF000000) >> 24);
        MTH_tt_Vector3 quad[4];        // quad[0] at 0x28, quad[1] 0x34, quad[2] 0x40, quad[3] 0x4C
        MTH_tt_Vector3 d;              // 0x18
        unsigned long cols[4];         // 0x08..0x14
        fn_80017540(&quad[0], p->x, p->y, lbl_8054DFE4);
        fn_80017540(&quad[2], qq->x, qq->y, lbl_8054DFE4);
        fn_80010CE0(&d, &quad[2], &quad[0]);
        float m = PSVECMag(&d);
        if (0.0f != m) {
            float inv = (0.0f == m) ? 0.0f : (float)__fres(m);
            register float s = 0.5f * (0.004f * inv);
            qq = &d;
            register MTH_tt_Vector3* dp = qq;
            register float va, vb, rb;
            asm {
                psq_l va, 0(dp), 0, 0
                psq_l vb, 8(dp), 1, 0
                ps_muls0 va, va, s
                ps_muls0 rb, vb, s
                psq_st va, 0(dp), 0, 0
                psq_st rb, 8(dp), 1, 0
            }
            float ox = d.x;
            d.x = -d.y;
            d.y = ox;
            d.z = lbl_8054DFE4;
            MTH_Vec3Add(&quad[1], &quad[2], &d);
            fn_80010CE0(&quad[3], &quad[0], &d);
            MTH_Vec3Add(&quad[0], &quad[0], &d);
            fn_80010CE0(&quad[2], &quad[2], &d);
            cols[0] = color;
            cols[1] = color;
            cols[2] = color;
            cols[3] = color;
            ks->DrawQuad(quad, 0, cols, 0, 1, 0);
        }
    }
}

struct ROPeSeg {                          // segment of a ROPe system list
    char p0[0xC];
    MTH_tt_Vector3* a;                    // +0x0C
    MTH_tt_Vector3* b;                    // +0x10
    char p14[0xC];
    ROPeSeg* next;                        // +0x20
};

class ROPeSystem {
public:
    void Render();
    char p00[0x3D4];
    unsigned long count;                  // 0x3D4
};

// ---- 0x801B5000: ROPeSystem::Render(): builds the sin/cos tables once (32 angles 2*pi*j/32), then projects both
// ends of every segment with CAM view 0's viewport (+0x8C..+0x98) and draws a thin line between them.
struct ROPeCamView { char pad[0x8c]; float fa[4]; };   // CAM view: viewport (x, y, w, h) at +0x8C
void ROPeSystem::Render() {
    ROPeCamView* cam = (ROPeCamView*)fn_800829C0(lbl_8054DD84, 0);
    if (lbl_8054DFE0 == 0) {
        lbl_8054DFE0 = 1;
        for (unsigned long k = 6; k < 16; k++) {
            lbl_8044EFB8[k] = (unsigned long)fn_80035C10(0x22222222, 0x7FFFFFFF);
        }
        for (unsigned long j = 0; j < 32; j++) {
            float ang = 0.03125f * (3.141593f * (2.0f * (float)j));
            float c = (float)cos((double)ang);
            lbl_804BEFB8[j * 2] = c;
            lbl_804BEFB8[j * 2 + 1] = (float)sin((double)ang);
        }
    }
    if (*(unsigned long*)((char*)lbl_8054DD84 + 0x85E4) != 0) {
        for (unsigned long i = 0; i < this->count; i++) {
            ROPeSeg* seg = *(ROPeSeg**)((char*)this + i * 0x38 + 0x68);
            while (seg != 0) {
                MTH_tt_Vector3 p2;
                MTH_tt_Vector3 p1;
                ROPE_PROJECT(&p1, cam->fa, seg->a);
                ROPE_PROJECT(&p2, cam->fa, seg->b);
                Graphics_DrawLine(lbl_8054E178, &p1, &p2, 0, lbl_8054F320);
                seg = seg->next;
            }
        }
    }
}
