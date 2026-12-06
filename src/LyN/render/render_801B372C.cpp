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
extern "C" void fn_802A2B94(void* view, MTH_tt_Vector3* out, MTH_tt_Vector3* in, long flag, float a, float b, float c, float d);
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
extern "C" void* fn_802CC540(void* a, unsigned long b, unsigned long c, unsigned long d);
extern "C" void* fn_800401B0(void* heap, unsigned long total, unsigned long elem, void* slot);
extern "C" void* fn_80168918(void* blk);
extern "C" long fn_80168958(void* pool, unsigned long n);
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
// NONMATCHING: 99% one register choice in the copy
WRG* WRG::po_Duplicate(OBJ* o, unsigned long ul, MDF* m) {
    WRG* n = ((WRG* (*)(void*, OBJ*, MDF*))VT_OF(this)[27])(this, o, m);
    n->p50 = this->p50;
    n->p54 = this->p54;
    n->p58 = this->p58;
    n->p28 = this->p28;
    LOA_AddRefToAddress__FPvl(this->p28, 1);
    fn_8012107C(this, o, n, ul);
    return n;
}

// ---- 0x801B3AF0: WRG::SetAnchorNumber(unsigned long n): resize the anchor records and their pointer arrays.
// NONMATCHING: 97% float constant load order in the grow loop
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
                    ((void (*)(void*))VT_OF(this->arr30[i - 1])[9])(this->arr30[i - 1]);
                }
                this->arr30[i - 1] = 0;
            }
            if (i != 0) {
                if (this->arr34[i - 1] != 0) {
                    delete (WRG_Obj*)this->arr34[i - 1];
                }
                this->arr34[i - 1] = 0;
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
        float f1 = lbl_8054F078;
        float f50 = lbl_8054F950;
        for (unsigned long k = this->count; k < n; k++) {
            this->recs[k].a00 = f50;
            this->recs[k].a04 = f1;
            this->recs[k].a08 = f1;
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
// NONMATCHING: 97% register allocation and loop schedule; logic verified block by block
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
        if (w != 0) {
            ((void (*)(WRG*, long))VT_OF(w)[2])(w, 1);
        }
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
                unsigned long* a2 = (unsigned long*)((void**)w->arr38[i])[3];
                a2[j] = fn_80026B40(a2[j]);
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

// ---- 0x801B44E4: WRG::CreateWireMesh(int i): builds the K3D visual instance of anchor i from its geometry.
// The instance comes from a block pool (lbl_8054DF60: block list +0x0, count +0x4, capacity +0x8, elements per block
// +0xC, element size +0x10); a new block is a free list of 0x180-byte elements linked through their first word.
// NONMATCHING: 90% pool search/creation branch layout and register allocation; logic verified
void WRG::CreateWireMesh(int i) {
    void* geo = this->arr30[i];
    if (geo == 0) {
        return;
    }
    ((K3D_geometric*)geo)->ComputeBV(0, 0);
    U32(geo, 0x20) |= 0x8000;
    if (this->arr34[i] != 0) {
        ((void (*)(void*, long))VT_OF(this->arr34[i])[2])(this->arr34[i], 1);
    }
    char* pool = (char*)lbl_8054DF60;
    void* inst = 0;
    for (unsigned long j = 0; j < U32(pool, 0x4); j++) {
        inst = fn_80168918(((void**)*(void**)pool)[j]);
        if (inst != 0) {
            goto have_inst;
        }
    }
    {
        unsigned long per = U32(pool, 0xC);
        unsigned long size = U32(pool, 0x10);
        unsigned long pad = 0x10 - ((0x10 / size) * size);
        unsigned long mask = (unsigned long)(0 - (pad != 0));
        unsigned long off = (size - pad) & mask;
        unsigned long hdr = off + 0x10;
        unsigned long total = hdr + per * 0x180;
        void* res = fn_802CC540(0, off, mask, pad);
        unsigned long hidx = (res != 0) ? *(unsigned long*)((char*)res + (*(unsigned long*)(lbl_804A807C + 0x388)) * 4) : 0;
        void* slot = *(void**)(lbl_804A807C + hidx * 0x2c + 0x3c);
        char* blk = (char*)fn_800401B0(lbl_804A807C, total, size, slot);
        if (blk != 0) {
            U32(blk, 0x0) = 0;
            U32(blk, 0x4) = U32(pool, 0xC);
            U32(blk, 0x8) = 0;
            char* arr = blk + hdr;
            *(char**)(blk + 0xC) = (arr != 0) ? arr : blk + 0x10;
            char* e = *(char**)(blk + 0xC);
            unsigned long n = U32(pool, 0xC) - 1;
            for (unsigned long k = 0; k < n; k++) {
                U32(e, 0x0) = k + 1;
                e += 0x180;
            }
            U32(e, 0x0) = (unsigned long)-1;
        }
        long pushOk;
        if (U32(pool, 0x0) == 0 || U32(pool, 0x4) == U32(pool, 0x8)) {
            unsigned long c = U32(pool, 0x8);
            unsigned long nc = ((c * 3) >> 1) + 4;
            if (nc > c * 2) {
                nc = c * 2;
            }
            if (nc < 4) {
                nc = 4;
            }
            pushOk = fn_80168958(pool, nc);
        } else {
            pushOk = 1;
        }
        if (pushOk != 0) {
            ((void**)*(void**)pool)[U32(pool, 0x4)] = blk;
            unsigned long nn = U32(pool, 0x4) + 1;
            if (nn > U32(pool, 0x8)) {
                fn_80168958(pool, nn);
            }
            U32(pool, 0x4) = nn;
        }
        inst = fn_80168918(((void**)*(void**)pool)[U32(pool, 0x4) - 1]);
    }
have_inst:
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
        void* vis = *(void**)(v + 0x4);
        void** visvt = *(void***)((char*)vis + 0x4);
        ((void (*)(void*, void*, void*))visvt[18])(vis, v + 0x28, lbl_804BEF98);
        if (F32(lbl_804BEF98, 0x1C) > lbl_8054F060) {
            float f1 = MTH_f32_TrMatrixGetMaxScaleDiag((const MTH_tt_TrMatrix*)(v + 0x28));
            float f2 = F32(lbl_8054E178, 0xD30) * F32(lbl_804BEF98, 0x1C);
            float f3 = f2 * f1;
            F32(v, 0xDC) = F32(v, 0x20) / f3;
            lbl_8054E090->scene->UpdateInstanceSorting((K3D_GraphicInstance*)v);
        }
    }
    unsigned long flags = ((unsigned long (*)(void*))VT_OF(geo)[8])(geo);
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
    for (unsigned long j = 0, off = 0; j < U32(geo, 0x44); j++, off += 0x14) {
        long k = *(long*)(*(char**)((char*)geo + 0x48) + off);
        if (fc == k) {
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
    ((void (*)(void*, long, void**))VT_OF(this)[19])(this, 0, this->arr34);
}

// ---- 0x801B3E90: WRG::ComputeWirePositions(int): tail call to CreateWireMesh.
extern "C" void fn_801B3E90(void* self, long i) {
    ((WRG*)self)->CreateWireMesh((int)i);
}

// ---- 0x801B37C4: WRG::~WRG() (deleting). Frees the anchor records and arrays.
// NONMATCHING: 99% one register choice in the anchor loop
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
            ((void (*)(void*))VT_OF(this->arr30[i])[9])(this->arr30[i]);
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
// NONMATCHING: 94% register choice of the float constants in the constructor
extern "C" void* __ct__3WRGFv(void* self) {
    WRG* w = (WRG*)self;
    fn_80120F20(self);
    float c300 = lbl_8054FC10;
    float one = lbl_8054F078;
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
    w->p44 = one;
    w->p48 = one;
    w->p50 = c300;
    w->p54 = one;
    w->p58 = 1;
    return self;
}

// ---- 0x801B4A4C: fn_801B4A4C(ROPe*): sector registration of the element list (no real name yet).
// NONMATCHING: 98% register choice of the element loads
extern "C" void fn_801B4A4C(ROPe* self) {
    unsigned long cnt = 0;
    unsigned short sectors[8];
    if (self->count != 0) {
        ((void (*)(void*))(*(void***)(void*)self)[23])(self);
        for (long i = 0; i < (long)self->count - 1; i++) {
            void* e = self->arr34[i];
            if (e != 0) {
                lbl_8054E090->scene->ComputeSectorListFromBV(U8(self->obj, 0x78), (const MTH_tt_TrMatrix*)((char*)e + 0x28),
                                                             *(const BV_BoundingVolume**)((char*)e + 4), 8, sectors, cnt);
                unsigned short n = (cnt != 0) ? (unsigned short)cnt : (unsigned short)U8(self->obj, 0x74);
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
// to 0 through its vtable slot 3.
// NONMATCHING: 87% register allocation and copy scheduling in the segment loop; logic verified
extern "C" void fn_801B4B40(void* self) {
    fn_801AEC3C((char*)self + 0x22C, &lbl_8054DBB8);
    if (U32(self, 0x674) != 0 && *(void**)((char*)self + 0x668) != 0) {
        float f1 = lbl_8054F178;
        float f2 = lbl_8054F178;
        float f3 = lbl_8054F178;
        float f4 = lbl_8054FC18;
        float f5 = lbl_8054FC18;
        float f6 = lbl_8054FC18;
        unsigned long n = U32(self, 0x674);
        for (unsigned long k = 0; k < n; k++) {
            ROPeElemCopy e = *(ROPeElemCopy*)((char*)self + k * 0x38 + 0x27C + 4);
            unsigned long cnt = *(unsigned long*)(*(char**)((char*)self + 0x670) + k * 0xC + 8);
            char* seg = *(char**)(e.b + 0x14);
            unsigned long j = 0;
            for (unsigned long c = cnt; c > 0; c--, j += 0xC) {
                char* a = *(char**)(seg + 0xC);
                char* b = *(char**)(seg + 0x10);
                char* recp = *(char**)((char*)self + 0x670) + k * 0xC;
                MTH_M_VecCopy((MTH_tt_Vector3*)(*(char**)recp + j), (MTH_tt_Vector3*)a);
                MTH_M_VecCopy((MTH_tt_Vector3*)(*(char**)(recp + 4) + j), (MTH_tt_Vector3*)b);
                if (F32(a, 0) < f1) {
                    f1 = F32(a, 0);
                }
                if (F32(b, 0) < f1) {
                    f1 = F32(b, 0);
                }
                if (F32(a, 0) > f4) {
                    f4 = F32(a, 0);
                }
                if (F32(b, 0) > f4) {
                    f4 = F32(b, 0);
                }
                if (F32(a, 4) < f2) {
                    f2 = F32(a, 4);
                }
                if (F32(b, 4) < f2) {
                    f2 = F32(b, 4);
                }
                if (F32(a, 4) > f5) {
                    f5 = F32(a, 4);
                }
                if (F32(b, 4) > f5) {
                    f5 = F32(b, 4);
                }
                if (F32(a, 8) < f3) {
                    f3 = F32(a, 8);
                }
                if (F32(b, 8) < f3) {
                    f3 = F32(b, 8);
                }
                if (F32(a, 8) > f6) {
                    f6 = F32(a, 8);
                }
                if (F32(b, 8) > f6) {
                    f6 = F32(b, 8);
                }
                seg = *(char**)(seg + 0x20);
            }
        }
        void* bv = *(void**)((char*)self + 0x70);
        if (bv != 0) {
            float m = F32(self, 0x680);
            f1 = f1 - m;
            f4 = f4 + m;
            f2 = f2 - m;
            f5 = f5 + m;
            f3 = f3 - m;
            f6 = f6 + m;
            ROPeBoxArg bx;
            bx.v[0] = f1;
            bx.v[1] = f2;
            bx.v[2] = f3;
            bx.v[3] = f4;
            bx.v[4] = f5;
            bx.v[5] = f6;
            void** bvt = *(void***)((char*)bv + 0x4);
            ((void (*)(void*, void*, float, float, float, float, float, float))bvt[4])(bv, &bx, f1, f2, f3, f4, f5, f6);
            ((void (*)(void*, long))VT_OF((char*)self + 0x6C)[3])((char*)self + 0x6C, 0);
        }
    }
}

// ---- 0x801B4D88: ROPe::UpdateRenderState(unsigned char): the argument is unused.
// NONMATCHING: 93% the flag words are reloaded differently, register temporaries
void ROPe::UpdateRenderState(unsigned char) {
    unsigned long on = 0;
    if (this->p668 != 0) {
        if ((this->flags & 0x40) != 0 || (U32(this->obj, 0x18) & 0x800) != 0) {
            if ((this->flags & 0x8) != 0) {
                on = 1;
            }
        }
    }
    ((void (*)(void*))(*(void***)(void*)this)[23])(this);
    if (on != 0) {
        lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)this->inst, (const unsigned short*)((char*)this->obj + 0x64), (unsigned short)U8(this->obj, 0x74));
    } else {
        lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)this->inst, 0, 0);
    }
}

// ---- 0x801B4E50: ROPe::po_UpdateBVChange(BV_BoundingVolume*): hands the bounding volume to the instance, returns this->bv.
// NONMATCHING: 99% argument load order
BV_BoundingVolume* ROPe::po_UpdateBVChange(BV_BoundingVolume* bv) {
    ((void (*)(void*, void*))VT_OF(this->inst)[3])(this->inst, bv);
    return this->bv;
}

// ---- 0x801B4E90: tail call, sets the instance matrix to identity.
extern "C" void fn_801B4E90(void* self) {
    ((K3D_GraphicInstance*)((char*)self + 0x6C))->SetMatrix(MTH_gt_TrMatrixIdentity);
}

// ---- 0x801B4EA0: Graphics_DrawLine(void*, MTH_tt_Vector3*, MTH_tt_Vector3*, unsigned long, float): a thin quad
// of half-width 0.5 * 0.004 / |b - a| in the xy plane, perpendicular to the segment. The float argument is unused.
// The reciprocal is the hardware estimate (fres), reproduced with inline asm.
// NONMATCHING: 89% register numbering of the parameters; the reciprocal uses inline fres and the scaling inline ps_muls0
void Graphics_DrawLine(void* self, MTH_tt_Vector3* p, MTH_tt_Vector3* q, unsigned long color, float width) {
    if (self != 0) {
        unsigned long c = ((color & 0xFFFFFF) << 8) | ((color & 0xFF000000) >> 24);
        MTH_tt_Vector3 quad[4];        // quad[0] at 0x28, quad[1] 0x34, quad[2] 0x40, quad[3] 0x4C
        MTH_tt_Vector3 d;              // 0x18
        unsigned long cols[4];         // 0x08..0x14
        fn_80017540(&quad[0], p->x, p->y, lbl_8054DFE4);
        fn_80017540(&quad[2], q->x, q->y, lbl_8054DFE4);
        fn_80010CE0(&d, &quad[2], &quad[0]);
        float m = PSVECMag(&d);
        if (lbl_8054F060 != m) {
            register float rm = m;
            register float ri;
            asm {
                fres ri, rm
            }
            register float s = lbl_8054F0DC * (lbl_8054FC20 * ri);
            register MTH_tt_Vector3* dp = &d;
            asm {
                psq_l f3, 0(dp), 0, 0
                psq_l f4, 8(dp), 1, 0
                ps_muls0 f3, f3, s
                ps_muls0 f4, f4, s
                psq_st f3, 0(dp), 0, 0
                psq_st f4, 8(dp), 1, 0
            }
            float ox = d.x;
            d.x = -d.y;
            d.y = ox;
            d.z = lbl_8054DFE4;
            MTH_Vec3Add(&quad[1], &quad[2], &d);
            fn_80010CE0(&quad[3], &quad[0], &d);
            MTH_Vec3Add(&quad[0], &quad[0], &d);
            fn_80010CE0(&quad[2], &quad[2], &d);
            cols[0] = c;
            cols[1] = c;
            cols[2] = c;
            cols[3] = c;
            ((K3D_S*)self)->DrawQuad(quad, 0, cols, 0, 1, 0);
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

// ---- 0x801B5000: ROPeSystem::Render(): builds the sin/cos tables once, then draws every segment.
// NONMATCHING: 89% register numbering of the table constants and call argument order
void ROPeSystem::Render() {
    void* cam = fn_800829C0(lbl_8054DD84, 0);
    if (lbl_8054DFE0 == 0) {
        lbl_8054DFE0 = 1;
        for (unsigned long k = 6; k < 16; k++) {
            lbl_8044EFB8[k] = (unsigned long)fn_80035C10(0x22222222, 0x7FFFFFFF);
        }
        register float c2 = lbl_8054F07C;
        register float cpi = lbl_8054FC28;
        register float c32 = lbl_8054FC24;
        for (unsigned long j = 0; j < 32; j++) {
            float ang = c2 * (float)j;
            ang = cpi * ang;
            ang = c32 * ang;
            lbl_804BEFB8[j * 2] = (float)cos((double)ang);
            lbl_804BEFB8[j * 2 + 1] = (float)sin((double)ang);
        }
    }
    if (*(unsigned long*)((char*)lbl_8054DD84 + 0x85E4) != 0) {
        for (unsigned long i = 0; i < this->count; i++) {
            ROPeSeg* seg = *(ROPeSeg**)((char*)this + i * 0x38 + 0x68);
            while (seg != 0) {
                MTH_tt_Vector3 p1;
                MTH_tt_Vector3 p2;
                fn_802A2B94(lbl_8054E194, &p1, seg->a, 1, *(float*)((char*)cam + 0x8C), *(float*)((char*)cam + 0x90),
                            *(float*)((char*)cam + 0x94), *(float*)((char*)cam + 0x98));
                fn_802A2B94(lbl_8054E194, &p2, seg->b, 1, *(float*)((char*)cam + 0x8C), *(float*)((char*)cam + 0x90),
                            *(float*)((char*)cam + 0x94), *(float*)((char*)cam + 0x98));
                Graphics_DrawLine(lbl_8054E178, &p1, &p2, 0, lbl_8054F320);
                seg = seg->next;
            }
        }
    }
}
