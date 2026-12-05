// K3D vegetation (K3D_veg / K3D_VegUnit) SPG vertex generation, render and creation, engine functions
// 0x80244C90-0x80247C4C (packet D0294, part of a larger TU).
#include "LyN/lyn.h"

void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void DCFlushRangeNoSync(void* p, unsigned long n);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8022A8A8(void* p);
extern "C" void* __construct_new_array(void* p, void* ctor, void* dtor, unsigned long size, unsigned long n);
extern "C" void __destroy_new_array3(void* p, void* dtor, void* dealloc, unsigned long flags);
extern "C" void __dt__16K3D_vg_generatorFv(void* self, long flag);
extern "C" void* __ct__11K3D_VegUnitFv(void* self);
extern "C" void SetDefaultParameters__11K3D_VegUnitFv(void* self);
extern "C" void fn_8024A918(void* generator);
extern "C" void* fn_80275D18(void* p, long a, long b, long c);
extern "C" void* __dt__11K3D_VegUnitFv(void* self, short flag);
extern "C" void __dla__15MEM_Allocator_SFPv(void* p);
extern char lbl_804A807C[0x480];
extern char* lbl_8054E178;
extern char __vt__7K3D_veg[0x70];
extern "C" void* __dt__18K3D_VisualInstanceFv(void* self, long flag);
extern "C" void* __dt__10K3D_visualFv(void* self, long flag);

// SPG vertex stream (lbl_804C1650): base pointer, element count (vertices are 12 bytes).
struct SPGStream_ { char* base; unsigned long count; char pad[0x10]; };
extern SPGStream_ lbl_804C1650;

// Lock/range record used by the SPG vertex buffer code (fields at the offsets the asm uses).
struct SPGRange_ {
    char p0[0x14];
    unsigned long u14;
    unsigned long u18;
    unsigned long u1C;
    unsigned long u20;
    unsigned long u24;
    unsigned long u28;
    unsigned long u2C;
    unsigned long u30;
};

struct K3D_VertexBuffer { char pad[0x1C]; unsigned long u1C; unsigned long u20; };
class K3D_VertexBufferManager_Base {
public:
    unsigned long m0;
    // Returns whether the buffer's frame/LOD stamp matches the manager's current stamp.
    bool bAreFrameAndLODValid(K3D_VertexBuffer* vb, unsigned long frame);
};

// NONMATCHING: 81.5% target is 2 instructions longer; argument register moves scheduled differently
void SPGUpdateVertexSprite(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c)
{
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3* p = (MTH_tt_Vector3*)(lbl_804C1650.base + lbl_804C1650.count * 12);
    fn_80010CE0(&tmp, a, b);
    fn_80010CE0(p, &tmp, c);
    MTH_Vec3Add(p + 1, &tmp, c);
    MTH_Vec3Add(&tmp, a, b);
    MTH_Vec3Add(p + 2, &tmp, c);
    fn_80010CE0(p + 3, &tmp, c);
    lbl_804C1650.count += 4;
}

bool K3D_VertexBufferManager_Base::bAreFrameAndLODValid(K3D_VertexBuffer* vb, unsigned long frame)
{
    if (vb == 0) return 0;
    unsigned long stamp = vb->u20;
    unsigned long m = this->m0;
    if (stamp != frame) return 0;
    return (vb->u1C & 0x3FFFFFFF) == (m & 0x00FFFFFF);
}

extern "C" void fn_80245AD0(unsigned long* src, SPGRange_* r, unsigned long* out, long flag)
{
    unsigned long zero = 0;
    *out = r->u28;
    r->u2C = zero;
    r->u30 = r->u14;
    if (flag == 0) return;
    unsigned long w = src[0];
    unsigned long old = r->u1C;
    r->u20 = zero;
    r->u1C = (old & 0xC0000000) | (w & 0x00FFFFFF);
}

// Decodes a packed normal (three 8-bit components) into floats in [-1, 1).
// NONMATCHING: 98.4% fmsubs operand order differs
void MTH_Vec3UncompressNormal(MTH_tt_Vector3* v, unsigned long n)
{
    v->x = (float)(n & 0xFF) * 0.0078125f - 1.0f;
    v->y = (float)((n >> 8) & 0xFF) * 0.0078125f - 1.0f;
    v->z = (float)((n >> 16) & 0xFF) * 0.0078125f - 1.0f;
}

// NONMATCHING: 93.1% scheduling and register allocation differ
void SPGUpdateVertex(MTH_tt_Vector3* a, MTH_tt_Vector3* b)
{
    MTH_tt_Vector3* p = (MTH_tt_Vector3*)(lbl_804C1650.base + (lbl_804C1650.count + 1) * 12);
    fn_80010CE0(p, a, b);
    MTH_Vec3Add(p + 1, a, b);
    lbl_804C1650.count += 4;
}

extern "C" void fn_80245BF4(void* a, SPGRange_* r, long flag)
{
    if (flag == 0) {
        *(unsigned long*)((char*)a + 0x1C) = 1;
        DCFlushRangeNoSync((void*)(r->u28 + r->u2C), r->u30);
    }
    r->u30 = 0;
}

class K3D_VegUnit;
class K3D_VertexFormat;
class K3D_VertexFormatManager {
public:
    void SetVertexFormat(K3D_VertexFormat** slot, unsigned long kind);
    void ReleaseVertexFormat(K3D_VertexFormat* fmt);
};

class K3D_VisualInstance;
class BV_BoundingVolume { public: void Release(); };
class K3D_GraphicInstance { public: void SetBV(BV_BoundingVolume* bv); };

// One vegetation unit (0x144 bytes). Fields used by the release path; +0x24 is the K3D_vg_generator.
class K3D_VegUnit {
public:
    void* u0;                // +0x00
    void* u4;                // +0x04 (virtual object, released with flag 1 through slot 0x08)
    char p8[0x10];
    void* u18;               // +0x18 (virtual object, slots 0x2C / 0x24)
    void* u1C;               // +0x1C (virtual object, released with flag 1 through slot 0x08)
    void* u20;               // +0x20 (virtual object, slot 0x24)
    char p24[0x120];         // +0x24: K3D_vg_generator and the rest of the unit
    void vClearPoints();
    void ReleaseContent(K3D_VisualInstance* vi);
};

class K3D_veg {
public:
    char p0[0x14];
    BV_BoundingVolume* bv;   // +0x14
    char p18[0x8];
    K3D_VegUnit* units;      // +0x20: array of K3D_VegUnit, stride 0x144
    unsigned long count;     // +0x24
    void SPGRender(K3D_VegUnit* unit);
    static void VGCallbackGEO(K3D_VegUnit* unit, void* user);
    static void VGCallbackSPG(K3D_VegUnit* unit, void* user);
    void CreateUnits(unsigned long n);
    void Destroy();
    unsigned long UpdateVertexFormat();
    void OnChangeRootVisual();
};

// Index buffer set element refs: 4 (index, vertex) pairs, 16-byte stride, the refs are 16-bit.
struct K3D_IndexBufferSet { char p0[0x8]; char* elements; };
// NONMATCHING: 93.7% loop body scheduling differs
void SPGSetElementRefData(K3D_IndexBufferSet* set, unsigned long* refs, unsigned long scale)
{
    unsigned long acc = 0;
    unsigned long dst = 0;
    for (int i = 0; i < 4; i++) {
        unsigned long w = refs[i] * scale;
        char* e = set->elements + dst;
        *(unsigned short*)(e + 4) = (unsigned short)acc;
        dst += 0x10;
        w <<= 2;
        *(unsigned short*)(e + 6) = (unsigned short)w;
        acc += w;
    }
}

void K3D_veg::VGCallbackSPG(K3D_VegUnit* unit, void* user)
{
    ((K3D_veg*)user)->SPGRender(unit);
    if (*(void**)((char*)unit + 0x18) != 0) {
        VGCallbackGEO(unit, user);
    }
}

// K3D_veg destructor (deleting form): restores the vtable, runs the virtual slot 0x24, then the base destructors.
// NONMATCHING: 99.7% scheduling differs
extern "C" void* __dt__7K3D_vegFv(void* self, short flag)
{
    if (self) {
        *(void**)self = __vt__7K3D_veg;
        void** vt = (void**)*(void* volatile*)self;
        ((void (*)(void*))vt[9])(self);
        __dt__18K3D_VisualInstanceFv((char*)self + 0x2C, -1);
        __dt__10K3D_visualFv(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

void K3D_veg::CreateUnits(unsigned long n)
{
    if (n == this->count) return;
    if (this->units) {
        __destroy_new_array3(this->units, (void*)__dt__11K3D_VegUnitFv, (void*)__dla__15MEM_Allocator_SFPv, 0);
    }
    this->count = n;
    void* heap = fn_80007368(lbl_804A807C);
    void* mem = fn_800400DC(lbl_804A807C, n * 0x144 + 0x10, *(void**)((char*)heap + 0x24));
    this->units = (K3D_VegUnit*)__construct_new_array(mem, (void*)__ct__11K3D_VegUnitFv, (void*)__dt__11K3D_VegUnitFv, 0x144, n);
}

// NONMATCHING: 95.7% one extra instruction; scheduling differs
void K3D_veg::Destroy()
{
    void* mgr = *(void**)(lbl_8054E178 + 0x19E58);
    ((K3D_VertexFormatManager*)mgr)->ReleaseVertexFormat(*(K3D_VertexFormat**)((char*)this + 0x28));
    BV_BoundingVolume* bvp = this->bv;
    *(void**)((char*)this + 0x28) = 0;
    if (bvp) {
        bvp->Release();
        this->bv = 0;
    }
    void* ec = *(void**)((char*)this + 0xEC);
    if (ec) {
        fn_8022A8A8(ec);
        *(void**)((char*)this + 0xEC) = 0;
    }
    void* o = *(void**)((char*)this + 0x23C);
    if (o) {
        void** vt = *(void***)o;
        ((void (*)(void*, void*, long))vt[11])(o, (char*)this + 0x2C, 0);
        o = *(void**)((char*)this + 0x23C);
        vt = *(void***)o;
        ((void (*)(void*))vt[9])(o);
        *(void**)((char*)this + 0x23C) = 0;
    }
    ((K3D_GraphicInstance*)((char*)this + 0x2C))->SetBV(0);
    for (unsigned long i = 0; i < this->count; i++) {
        ((K3D_VegUnit*)((char*)this->units + i * 0x144))->ReleaseContent((K3D_VisualInstance*)((char*)this + 0x2C));
    }
    if (this->units) {
        __destroy_new_array3(this->units, (void*)__dt__11K3D_VegUnitFv, (void*)__dla__15MEM_Allocator_SFPv, 0);
        this->units = 0;
        this->count = 0;
    }
}

unsigned long K3D_veg::UpdateVertexFormat()
{
    K3D_VertexFormatManager* mgr = *(K3D_VertexFormatManager**)(lbl_8054E178 + 0x19E58);
    mgr->SetVertexFormat((K3D_VertexFormat**)((char*)this + 0x28), 0x1b);
    return 0x1b;
}

// NONMATCHING: 99.2% scheduling and register allocation differ
void K3D_veg::OnChangeRootVisual()
{
    void* a = *(void**)((char*)this + 0x23C);
    if (a) {
        void* o = *(void**)((char*)a + 0x14);
        void* arg = *(void**)((char*)this + 0x14);
        void** vt = *(void***)((char*)o + 4);
        ((void (*)(void*, void*))vt[12])(o, arg);
    }
    void* o2 = *(void**)((char*)this + 0x14);
    void** vt2 = *(void***)((char*)o2 + 4);
    ((void (*)(void*, void*))vt2[13])(o2, (char*)this + 0x29C);
}

// K3D_VegUnit constructor: zeroes the header fields, builds the generator, the default parameters and a helper object.
extern "C" void* __ct__11K3D_VegUnitFv(void* self)
{
    *(unsigned long*)((char*)self + 0x00) = 0;
    *(unsigned long*)((char*)self + 0x18) = 0;
    *(unsigned long*)((char*)self + 0x1C) = 0;
    *(unsigned long*)((char*)self + 0x20) = 0;
    fn_8024A918((char*)self + 0x24);
    *(unsigned long*)((char*)self + 0x140) = 0;
    SetDefaultParameters__11K3D_VegUnitFv(self);
    char* heap = (char*)fn_80007368(lbl_804A807C);
    void* p = fn_800400DC(lbl_804A807C, 0x2C, *(void**)(heap + 0x24));
    if (p) p = fn_80275D18(p, 4, 0, 3);
    *(void**)((char*)self + 0x04) = p;
    return self;
}

// K3D_VegUnit destructor (deleting form: flag > 0 frees the unit through the heap).
extern "C" void* __dt__11K3D_VegUnitFv(void* self, short flag)
{
    if (self) {
        __dt__16K3D_vg_generatorFv((char*)self + 0x24, -1);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void fn_80275464(void* root_obj, void* p);
extern "C" void fn_8024AA1C(void* generator);

// NONMATCHING: 90.4% target tests the u4 pointer with a second redundant branch; register allocation differs
void K3D_VegUnit::ReleaseContent(K3D_VisualInstance* vi)
{
    vClearPoints();
    void* a = this->u0;
    if (a) {
        fn_80275464(*(void**)(lbl_8054E178 + 0x8E0), a);
        this->u0 = 0;
    }
    void* b = this->u4;
    if (b) {
        void** vt = *(void***)b;
        ((void (*)(void*, long))vt[2])(b, 1);
    }
    this->u4 = 0;
    void* c = this->u18;
    if (c) {
        void** vt = *(void***)c;
        ((void (*)(void*, void*, long))vt[11])(c, vi, 0);
        c = this->u18;
        vt = *(void***)c;
        ((void (*)(void*))vt[9])(c);
        this->u18 = 0;
        void* d = this->u20;
        if (d) {
            void** vt2 = *(void***)d;
            ((void (*)(void*))vt2[9])(d);
            this->u20 = 0;
        }
        void* e = this->u1C;
        if (e) {
            void** vt3 = *(void***)e;
            ((void (*)(void*, long))vt3[2])(e, 1);
        }
        this->u1C = 0;
    }
    fn_8024AA1C((char*)this + 0x24);
}
