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
struct SPGStream_ { char* base; unsigned long count; unsigned long u8; unsigned long idxOff; char pad[0x10]; };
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

// NONMATCHING: 95.7% argument register moves and pointer scheduling differ
void SPGUpdateVertexSprite(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c)
{
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3* p = (MTH_tt_Vector3*)(lbl_804C1650.base + lbl_804C1650.count * 12);
    fn_80010CE0(&tmp, a, b);
    fn_80010CE0(p, &tmp, c);
    MTH_tt_Vector3* q = p + 1;
    MTH_Vec3Add(q, &tmp, c);
    MTH_tt_Vector3* r = q + 1;
    MTH_Vec3Add(&tmp, a, b);
    MTH_Vec3Add(r, &tmp, c);
    MTH_tt_Vector3* s = r + 1;
    fn_80010CE0(s, &tmp, c);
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
    void SPGUpdate(class K3D_veg* veg, unsigned long flag);
    void ReleaseContent(K3D_VisualInstance* vi);
};

class K3D_veg {
public:
    char p0[0x14];
    BV_BoundingVolume* bv;   // +0x14
    char p18[0x8];
    K3D_VegUnit* units;      // +0x20: array of K3D_VegUnit, stride 0x144
    unsigned long count;     // +0x24
    char p28[0x220];         // +0x28..0x247
    float time;              // +0x248
    float f24C, f250, f254, f258, f25C, f260, f264, f268, f26C, f270, f274, f278, f27C, f280, f284;
    char p288[0x4];          // +0x288
    unsigned long mask28C;   // +0x28C: unit flag mask tested against unit+0xE0
    void SPGRender(K3D_VegUnit* unit);
    static void VGCallbackGEO(K3D_VegUnit* unit, void* user);
    static void VGCallbackSPG(K3D_VegUnit* unit, void* user);
    void CreateUnits(unsigned long n);
    void Destroy();
    unsigned long UpdateVertexFormat();
    void OnChangeRootVisual();
    void UpdateVeg(unsigned long flag);
};

// Vegetation wind/time update (defined after the K3D_veg class, which it needs).
extern "C" float fn_8018D758(float phase);
extern float lbl_8054DBB8;
// clamp to [-1, 1] with fsel (the target has no branches here)
#define UV_CLAMP1(x) ((float)__fsel(1.0f - (x), (float)__fsel((x) - (-1.0f), (x), -1.0), 1.0))
// NONMATCHING: 85% logic verified (time step, two wind sines, clamps to [-1,1]); fsel/fmul order and register allocation differ
void K3D_veg::UpdateVeg(unsigned long flag)
{
    if (flag != 0) {
        time = time + lbl_8054DBB8;
        this->f24C = f270 * fn_8018D758(time * f26C);
        float t = time;
        float s = fn_8018D758(t * f26C);
        float a = f270 * s;
        f24C = f24C * UV_CLAMP1(f258);
        f250 = a * UV_CLAMP1(f25C);
        f254 = 0.0f * UV_CLAMP1(f260);
    }
    for (unsigned long i = 0; i < count; i++) {
        K3D_VegUnit* u = (K3D_VegUnit*)((char*)units + i * 0x144);
        if ((*(unsigned long*)((char*)u + 0xE0) & mask28C) != 0) {
            u->SPGUpdate(this, flag);
        }
    }
}

// NONMATCHING: 99.7% register allocation of the pointer chain differs
// Adds 4 quads (5 vertices, 4 pointer outputs) to the SPG stream; the index words go to base + idxOff.
void SPGAddVertex(K3D_VegUnit* unit, MTH_tt_Vector3* v1, MTH_tt_Vector3* v2, MTH_tt_Vector3* v3,
                  MTH_tt_Vector3* v4, MTH_tt_Vector3* v5, unsigned long ul1, unsigned long ul2,
                  MTH_tt_Vector3** pp1, MTH_tt_Vector3** pp2, MTH_tt_Vector3** pp3, MTH_tt_Vector3** pp4)
{
    MTH_tt_Vector3* p = (MTH_tt_Vector3*)(lbl_804C1650.base + lbl_804C1650.count * 12);
    fn_80010CE0(p, v1, v4);
    fn_80010CE0(p, p, v5);
    *pp1 = p;
    MTH_tt_Vector3* q = p + 1;
    fn_80010CE0(q, v1, v2);
    MTH_Vec3Add(q, q, v3);
    *pp2 = q;
    MTH_tt_Vector3* r = q + 1;
    MTH_Vec3Add(r, v1, v2);
    MTH_Vec3Add(r, r, v3);
    *pp3 = r;
    MTH_tt_Vector3* s = r + 1;
    MTH_Vec3Add(s, v1, v4);
    fn_80010CE0(s, s, v5);
    *pp4 = s;
    unsigned long sel = ul2;
    if ((*(unsigned long*)((char*)unit + 0xE0) & 0x2000) != 0) sel = ul1;
    unsigned long* idx = (unsigned long*)(lbl_804C1650.base + lbl_804C1650.idxOff + lbl_804C1650.count * 2);
    idx[0] = ul1 | 0xFF;
    idx[1] = sel | 0xFF;
}

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_8024A668(K3D_VegUnit* unit, void* a, long b, void (*cb)(K3D_VegUnit*, void*), K3D_veg* ctx);
extern "C" void fn_8028006C(void* a, void* b);

// Per-frame vegetation update (unnamed): wind phase, then one pass over the units.
// NONMATCHING: logic verified; the wind block has the same ordering difference as UpdateVeg
extern "C" void fn_80245C48(K3D_veg* self)
{
    void* o = *(void**)((char*)self + 0x23C);
    void** vt = *(void***)o;
    long flag = ((long (*)(void*, long))vt[4])(o, 0);
    if (flag != 0) {
        unsigned long sel = 0;
        *(unsigned long*)((char*)self + 0x2C8) = 0;
        *(unsigned long*)((char*)self + 0x2CC) = 0;
        self->time = self->time + lbl_8054DBB8;
        self->f24C = self->f270 * fn_8018D758(self->time * self->f26C);
        float s = fn_8018D758(self->time * self->f26C);
        float a = self->f270 * s;
        self->f24C = self->f24C * UV_CLAMP1(self->f258);
        self->f250 = a * UV_CLAMP1(self->f25C);
        self->f254 = 0.0f * UV_CLAMP1(self->f260);
        *(void**)(lbl_8054E178 + 0x430) = (char*)self + 0x2C;
        void* g = *(void**)(lbl_8054E178 + 0x430);
        if (g != 0) {
            sel = *(unsigned char*)((char*)g + 0xCC);
        }
        *(unsigned long*)(lbl_8054E178 + 0x428) = sel;
        fn_8028006C(lbl_8054E178, *(void**)((char*)self + 0xEC));
        if (self->count != 0) {
            unsigned long i = 0;
            long off = 0;
            for (; i < self->count; i++, off += 0x144) {
                K3D_VegUnit* u = (K3D_VegUnit*)((char*)self->units + off);
                u->vClearPoints();
                if ((char*)u + 0x40 != (char*)self + 0x54) {
                    memcpy((char*)u + 0x40, (char*)self + 0x54, 0x90);
                }
                unsigned long e0 = *(unsigned long*)((char*)u + 0xE0);
                if (e0 & 0x20) {
                    if (e0 & 0x200) {
                        *(unsigned long*)((char*)self + 0x2CC) = 1;
                    }
                    fn_8024A668(u, *(void**)((char*)self + 0x240), flag, K3D_veg::VGCallbackSPG, self);
                } else if (*(void**)((char*)u + 0x18) != 0) {
                    fn_8024A668(u, *(void**)((char*)self + 0x240), flag, K3D_veg::VGCallbackGEO, self);
                } else {
                    void* x = *(void**)((char*)u + 0x20);
                    if (x != 0) {
                        void** xvt = *(void***)x;
                        ((void (*)(void*))xvt[9])(x);
                        *(void**)((char*)u + 0x20) = 0;
                    }
                }
            }
        }
        *(void**)(lbl_8054E178 + 0x430) = 0;
    }
}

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

// Pool of BV_OOBox pages (TOOdynpool<BV_OOBox>::PoolHeader is one page; BVPool_ is the page vector).
struct BV_OOBox;
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long n;          // 0x04
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
    };
};
struct BVPool_ {
    void** data;                  // 0x00
    unsigned long count;          // 0x04
    unsigned long max;            // 0x08
    unsigned long n;              // 0x0C items per new page
    unsigned long align;          // 0x10
};
extern BVPool_* lbl_8054DB48;     // BV_OOBox pool
extern float lbl_8054F07C;        // 2.0f
extern float lbl_8054F320;        // 0.1f
extern float lbl_8054F574;        // 100000.0f
extern float lbl_8054FEC0;        // 200000.0f
extern "C" void __ct__10K3D_visualFv(void* self);
extern "C" void __ct__18K3D_VisualInstanceFv(void* self);
extern "C" void fn_8001594C(void* p);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* __ct__8BV_OOBoxFv(void* self);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* owner);
extern "C" long fn_800179D0(void* pool, unsigned long n);

// NONMATCHING: 82% logic verified; pool search branch layout and constant load order differ
// K3D_veg constructor: base constructors, vtable, default fields and parameters, then one BV_OOBox from the pool.
extern "C" void* __ct__7K3D_vegFv(void* self)
{
    __ct__10K3D_visualFv(self);
    *(void**)self = __vt__7K3D_veg;
    __ct__18K3D_VisualInstanceFv((char*)self + 0x2C);
    unsigned long fl = 0xC42F5;
    fl &= ~0x4UL;
    *(unsigned long*)((char*)self + 0x40) = fl;
    *(void**)((char*)self + 0xE4) = self;
    *(void**)((char*)self + 0x20) = 0;
    *(unsigned long*)((char*)self + 0x24) = 0;
    *(unsigned long*)((char*)self + 0x28) = 0;
    *(void**)((char*)self + 0x23C) = 0;
    *(void**)((char*)self + 0x240) = 0;
    *(long*)((char*)self + 0x244) = -1;
    *(float*)((char*)self + 0x248) = 0.0f;
    fn_8001594C((char*)self + 0x24C);
    fn_8001594C((char*)self + 0x258);
    *(long*)((char*)self + 0x290) = -1;
    *(long*)((char*)self + 0x294) = -1;
    *(unsigned long*)((char*)self + 0x298) = 0;
    *(float*)((char*)self + 0x268) = lbl_8054F320;
    *(float*)((char*)self + 0x264) = lbl_8054F07C;
    *(float*)((char*)self + 0x26C) = 0.0f;
    *(float*)((char*)self + 0x270) = 0.0f;
    *(float*)((char*)self + 0x27C) = 0.0f;
    *(unsigned long*)((char*)self + 0x2C8) = 1;
    *(float*)((char*)self + 0x274) = 0.0f;
    *(float*)((char*)self + 0x278) = 0.0f;
    *(float*)((char*)self + 0x280) = lbl_8054F574;
    *(float*)((char*)self + 0x284) = lbl_8054FEC0;
    memset((char*)self + 0x29C, 0, 0x24);

    BVPool_* pool = lbl_8054DB48;
    void* item = 0;
    for (unsigned long i = 0; i < pool->count; i++) {
        item = ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[i])->po_AllocItem();
        if (item != 0) {
            goto found;
        }
    }
    {
        unsigned long align = pool->align;
        unsigned long rem = 0x10 % align;
        unsigned long pad = (rem != 0) ? align - rem : 0;
        unsigned long hdr = pad + 0x10;
        unsigned long size = hdr + pool->n * 0x28;
        char* page = (char*)fn_800401B0(lbl_804A807C, size, align, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        if (page != 0) {
            TOOdynpool<BV_OOBox>::PoolHeader* ph = (TOOdynpool<BV_OOBox>::PoolHeader*)page;
            ph->freeHead = 0;
            ph->n = pool->n;
            ph->used = 0;
            char* items = page + hdr;
            if (items != 0) {
                ph->items = items;
            } else {
                ph->items = page + 0x10;
            }
            char* it = ph->items;
            unsigned long k;
            unsigned long cnt = pool->n - 1;
            for (k = 0; k < cnt; k++) {
                *(unsigned long*)it = k + 1;
                it += 0x28;
            }
            *(long*)it = -1;
        }
        long ok;
        if (pool->data == 0 || pool->count == pool->max) {
            unsigned long mx = pool->max;
            unsigned long nc = ((mx * 3) >> 1) + 4;
            if (nc > mx * 2) {
                nc = mx * 2;
            }
            if (nc < 4) {
                nc = 4;
            }
            ok = fn_800179D0(pool, nc);
        } else {
            ok = 1;
        }
        if (ok != 0) {
            pool->data[pool->count] = page;
            unsigned long c = pool->count + 1;
            if (c > pool->max) {
                fn_800179D0(pool, c);
            }
            pool->count = c;
        }
        item = ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[pool->count - 1])->po_AllocItem();
    }
found:
    if (item != 0) {
        __ct__8BV_OOBoxFv(item);
    }
    *(void**)((char*)self + 0x14) = item;
    ((K3D_GraphicInstance*)((char*)self + 0x2C))->SetBV((BV_BoundingVolume*)item);
    *(unsigned char*)((char*)self + 0xFA) = 1;
    *(unsigned long*)((char*)self + 0x2C0) = 0;
    *(unsigned long*)((char*)self + 0x2C4) = 0;
    return self;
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
