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
                                 unsigned long ul, unsigned short* sectors, unsigned long& count);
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
    static void p_Callback_LoadWRG(LOA_tt_Ref* loa);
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

// ---- 0x801B4410: WRG::Load(OBJ*, unsigned long, void**), this unused
long WRG::Load(OBJ* obj, unsigned long ul, void** pp) {
    fn_800312A4(ul, pp, &WRG::p_Callback_LoadWRG, obj, 0);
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
        float c2 = lbl_8054F07C;
        float cpi = lbl_8054FC28;
        float c32 = lbl_8054FC24;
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
