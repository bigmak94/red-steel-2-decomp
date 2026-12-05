// OCC (occluder) object, packet D0234 (whole TU): constructor, instance factories, Destroy, dtor, Reinit,
// fn_800C4748 (vertex-count resize), render state, BV change, display matrix, Duplicate, LoadOCC callback.
// UpdateOccluderShape (800C4214): paired-single transform plus the inlined TOOdynpool<BV_OOBox> allocator.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];          // K3D heap
extern void* lbl_8054DD80;                // loader handle for LoadOCC
struct K3D_FastOccluder;
class K3D_Scene {
public:
    void RemoveOccluder(K3D_FastOccluder* o);
};
struct K3D_Engine_ { char pad[0x10]; K3D_Scene* scene; };
extern K3D_Engine_* lbl_8054E090;

struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x24
struct LOA_tt_Ref { char pad0[4]; unsigned long size; OBJ* obj; };   // +4 size, +8 OBJ*

extern "C" void* __ct__3OCCFv(void* self);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* user);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" long fn_800179D0(void* vec, unsigned long n);
extern "C" void fn_801109FC(OBJ* obj, long a, long b);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void fn_801210A4(void* self);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_8021CD28(void* scene, void* arg, void* slot);
extern "C" void* fn_8003101C(void* loader, void* ref, void* out, long a, long b, long c);
extern "C" void* fn_801216E8(void* self, void* cursor, unsigned long len);
extern "C" void fn_801217E8(void* self, unsigned long len);
extern "C" unsigned char fn_8002C964(void** cursor, long kind, long flags);
extern "C" void fn_8002CE84(MTH_tt_Vector3* dst, void** cursor, long kind, long flags);
void MTH_pu8_LoadBoxFromBuffer(MTH_tt_Box* box, unsigned char* buf);
void MTH_ConvertPointListToPolygon(MTH_tt_Vector3* out, unsigned short* nout, const MTH_tt_Vector3* pts,
                                   unsigned short n, float eps);

// K3D heap allocation (size evaluated before the heap-entry call, as in the target)
inline void* OCC_Alloc(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
}

// Bounding volumes: kind word at +0, vptr at +4 (slot 2 = Set(const MTH_tt_Box&), slot 11 = get box).
class BV_BoundingVolume {
public:
    unsigned long kind;
    virtual void bv0();
    virtual void bv1();
    virtual void SetBox(const MTH_tt_Box& box);
    virtual void bv3(); virtual void bv4(); virtual void bv5(); virtual void bv6(); virtual void bv7();
    virtual void bv8(); virtual void bv9(); virtual void bv10();
    virtual void GetBox(MTH_tt_Box* box);
    void Release();
};

// TOOdynpool<BV_OOBox>: pages of 0x28-byte items in a TOOvector (lbl_8054DB48).
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long n;          // 0x04 items in the page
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

class BV_OOBox : public BV_BoundingVolume {
public:
    BV_OOBox(const MTH_tt_Box& box);
};
extern "C" void* __ct__8BV_OOBoxFRC10MTH_tt_Box(void* self, const MTH_tt_Box* box);

// Inlined TOOdynpool<BV_OOBox> allocation: a free item of an existing page, else a new page appended
// to the page vector (grown by 1.5x + 4, clamped to [4, 2x]).

// MDF base part: its constructor (fn_80120F20) runs before the OCC vtable is stored.
struct OCC_MDF_ {
    OCC_MDF_() { fn_80120F20(this); }
};

class OCC : public OCC_MDF_ {
public:
    OCC();
    virtual ~OCC();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();  virtual void vf5();
    virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();  virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(long arg);
    virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22();
    virtual void vf23(); virtual void vf24();
    virtual void* vf25(OBJ* o, MDF* m);

    static OCC* p_Callback_LoadOCC(LOA_tt_Ref* ref);
    static OCC* spo_GetNewOCCInstance(OBJ* obj, MDF* mdf);
    OCC* po_GetNewInstance(OBJ* a, MDF* b);
    void Destroy(unsigned long a, unsigned long b);
    void UpdateOccluderShape();
    void Reinit();
    void UpdateRenderState(unsigned char flag);
    BV_BoundingVolume* po_UpdateBVChange(BV_BoundingVolume* unused);
    void UpdateDisplayMatrix();
    OCC* po_Duplicate(OBJ* o, unsigned long flags, MDF* m);

    unsigned long u04;                    // 0x04 (bit 0x8 = visible flag used by UpdateRenderState)
    unsigned short u08;                   // 0x08 (count below 2 selects the box path in LoadOCC)
    unsigned short type;                  // 0x0A (0x23 after the constructor)
    char pad0c[0xc];                      // 0x0C..0x17
    OBJ* obj18;                           // 0x18 (owner object)
    char pad1c[4];                        // 0x1C..0x1F
    MTH_tt_Vector3* verts;                // 0x20 (local points, MTH_tt_Vector3[count])
    unsigned char count;                  // 0x24
    unsigned char lv25;                   // 0x25 (polygon point count)
    char pad26[2];                        // 0x26..0x27
    MTH_tt_Vector3* poly;                 // 0x28 (world polygon, MTH_tt_Vector3[lv25])
    BV_BoundingVolume* bv;                // 0x2C
    K3D_FastOccluder* occ;                // 0x30 (registered in the scene)
};

OCC::OCC() {
    type = 0x23;
    count = 0;
    verts = 0;
    lv25 = 0;
    poly = 0;
    bv = 0;
    occ = 0;
}

OCC::~OCC() {
}

// Reuses the given MDF storage, else allocates a new OCC; the owner object goes to +0x18.
OCC* OCC::spo_GetNewOCCInstance(OBJ* obj, MDF* mdf) {
    OCC* inst;
    if (mdf != 0) {
        inst = (OCC*)mdf;
    } else {
        inst = (OCC*)fn_800400DC(lbl_804A807C, 0x34, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        if (inst != 0) {
            inst = (OCC*)__ct__3OCCFv(inst);
        }
    }
    inst->obj18 = obj;
    return inst;
}

OCC* OCC::po_GetNewInstance(OBJ* a, MDF* b) {
    return spo_GetNewOCCInstance(a, b);
}

void OCC::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) {
        return;
    }
    if (occ != 0) {
        lbl_8054E090->scene->RemoveOccluder(occ);
        occ = 0;
    }
    if (bv != 0) {
        bv->Release();
    }
    fn_800403C4(lbl_804A807C, poly);
    fn_800403C4(lbl_804A807C, verts);
    fn_80120F5C(this, a, b);
    if (a != 0) {
        delete this;
    }
}

// Builds the occluder polygon from the local points: MTH_ConvertPointListToPolygon, then each point is
// transformed by the owner's matrix (obj+0: 3x3 at 0x00/0x10/0x20, translation at 0x80) into `poly`; the local
// box of the polygon points (centre 0) goes into the BV_OOBox (allocated from its pool on first use).
// NONMATCHING: 98.8% register allocation only (obj/this and pool temporaries permuted); logic verified
void OCC::UpdateOccluderShape() {
    OBJ* obj = obj18;
    if (*(unsigned long*)((char*)obj + 0x18) & 0x08000000) {
        fn_801109FC(obj, 1, 1);
    }
    register float* m = *(float**)obj;
    unsigned short n;
    MTH_tt_Box box;
    MTH_tt_Vector3 pts[100];
    MTH_ConvertPointListToPolygon(pts, &n, verts, count, 0.0001f);
    lv25 = n;
    poly = (MTH_tt_Vector3*)fn_800404E8(lbl_804A807C, poly, lv25 * 0xc);
    unsigned long i = 0;
    if (n != 0) {
        for (; i < n; i++) {
            register MTH_tt_Vector3* d = &poly[i];
            register MTH_tt_Vector3* s = &pts[i];
            register float t0, mr, t2, vz, vxy;
            asm {
                psq_l mr, 0x0(m), 0, 0
                psq_l vxy, 0x0(s), 0, 0
                psq_l vz, 0x8(s), 1, 0
                ps_muls0 t0, mr, vxy
                psq_l mr, 0x10(m), 0, 0
                ps_madds1 t2, mr, vxy, t0
                psq_l mr, 0x20(m), 0, 0
                ps_madds0 t0, mr, vz, t2
                psq_st t0, 0x0(d), 0, 0
                psq_l t2, 0x8(m), 1, 0
                psq_l t0, 0x18(m), 1, 0
                ps_merge00 mr, t2, t0
                psq_l t0, 0x28(m), 1, 0
                ps_mul t2, vxy, mr
                ps_mul mr, vz, t0
                ps_sum0 t0, t2, t0, t2
                ps_add t0, mr, t0
                psq_st t0, 0x8(d), 1, 0
                psq_l mr, 0x0(d), 0, 0
                psq_l t0, 0x80(m), 0, 0
                ps_add t0, mr, t0
                psq_st t0, 0x0(d), 0, 0
                psq_l mr, 0x8(d), 1, 0
                psq_l t0, 0x88(m), 1, 0
                ps_add t0, mr, t0
                psq_st t0, 0x8(d), 1, 0
            }
        }
    }
    if (n != 0) {
        box.center.x = box.center.y = box.center.z = 0.0f;
        box.lo = pts[0];
        box.hi = pts[0];
        for (i = 1; i < n; i++) {
            register MTH_tt_Vector3* hi = &box.hi;
            register MTH_tt_Vector3* lo = &box.lo;
            register MTH_tt_Vector3* p = &pts[i];
            register float hxy, hdxy, hz, hdz, lxy, pxy, ldxy, lz, pz, ldz;
            asm {
                psq_l lxy, 0x0(lo), 0, 0
                psq_l lz, 0x8(lo), 1, 0
                psq_l pxy, 0x0(p), 0, 0
                psq_l pz, 0x8(p), 1, 0
                psq_l hxy, 0x0(hi), 0, 0
                ps_sub ldxy, lxy, pxy
                psq_l hz, 0x8(hi), 1, 0
                ps_sub ldz, lz, pz
                ps_sub hdxy, hxy, pxy
                ps_sub hdz, hz, pz
                ps_sel ldxy, ldxy, pxy, lxy
                ps_sel ldz, ldz, pz, lz
                ps_sel hdxy, hdxy, hxy, pxy
                psq_st ldxy, 0x0(lo), 0, 0
                ps_sel hdz, hdz, hz, pz
                psq_st ldz, 0x8(lo), 1, 0
                psq_st hdxy, 0x0(hi), 0, 0
                psq_st hdz, 0x8(hi), 1, 0
            }
        }
    } else {
        memset(&box, 0, sizeof(box));
    }
    if (bv == 0) {
        // inlined TOOdynpool<BV_OOBox> allocation: a free item of an existing page, else a new page appended
        // to the page vector (grown by 1.5x + 4, clamped to [4, 2x])
        void* item;
        BVPool_* pool = lbl_8054DB48;
        unsigned long k;
        for (k = 0; k < pool->count; k++) {
            void* it = ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[k])->po_AllocItem();
            if (it != 0) {
                item = it;
                goto got;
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
                char* items;
                unsigned long cnt = pool->n;
                ph->freeHead = 0;
                ph->n = cnt;
                ph->used = 0;
                items = page + hdr;
                if (items != 0) {
                    ph->items = items;
                } else {
                    ph->items = page + 0x10;
                }
                char* it = ph->items;
                for (unsigned long j = 0; j < cnt - 1; j++) {
                    *(unsigned long*)it = j + 1;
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
            unsigned long last = pool->count - 1;
            item = ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[last])->po_AllocItem();
        }
    got:
        if (item != 0) {
            item = __ct__8BV_OOBoxFRC10MTH_tt_Box(item, &box);
        }
        bv = (BV_BoundingVolume*)item;
    } else {
        bv->SetBox(box);
    }
}

// Default occluder: 4 points on the owner's box face (z = max), or a 4x4 square at z = 2 without a shape.
void OCC::Reinit() {
    if (verts == 0 || count == 0) {
        count = 4;
        verts = (MTH_tt_Vector3*)OCC_Alloc(count * 0xc);
        BV_BoundingVolume* shape = *(BV_BoundingVolume**)((char*)obj18 + 0x90);
        if (shape != 0) {
            MTH_tt_Box b;
            shape->GetBox(&b);
            fn_80017540(&verts[0], b.lo.x, b.lo.y, b.hi.z);
            fn_80017540(&verts[1], b.hi.x, b.lo.y, b.hi.z);
            fn_80017540(&verts[2], b.hi.x, b.hi.y, b.hi.z);
            fn_80017540(&verts[3], b.lo.x, b.hi.y, b.hi.z);
        } else {
            fn_80017540(&verts[0], -2.0f, -2.0f, 2.0f);
            fn_80017540(&verts[1], 2.0f, -2.0f, 2.0f);
            fn_80017540(&verts[2], 2.0f, 2.0f, 2.0f);
            fn_80017540(&verts[3], -2.0f, 2.0f, 2.0f);
        }
    }
    fn_801210A4(this);
}

extern "C" void fn_800C4748(OCC* self, long n) {
    if (n < 3) {
        n = 3;
    }
    if (n > 10) {
        n = 10;
    }
    unsigned char old = self->count;
    unsigned char nn = (unsigned char)n;
    self->count = nn;
    if (old != nn) {
        self->verts = (MTH_tt_Vector3*)fn_800404E8(lbl_804A807C, self->verts, nn * 0xc);
        if (self->count > old) {
            memset((char*)self->verts + old * 0xc, 0, (self->count - old) * 0xc);
        }
    }
}

// Registers the polygon as a K3D fast occluder when the owner is displayed (obj+0x18 bit 0x800) and the
// occluder is enabled (bit 0x8); occluders with 3 points or fewer are not registered.
void OCC::UpdateRenderState(unsigned char flag) {
    long visible = 0;
    if ((*(unsigned long*)((char*)obj18 + 0x18) & 0x800) && (u04 & 0x8)) {
        visible = 1;
    }
    UpdateOccluderShape();
    if (occ != 0) {
        lbl_8054E090->scene->RemoveOccluder(occ);
        occ = 0;
    }
    if (lv25 > 3 && visible != 0) {
        struct RenderArg { void* poly; unsigned short n; unsigned short m; void* p; } arg;
        arg.poly = poly;
        arg.n = lv25;
        arg.m = *(unsigned char*)((char*)obj18 + 0x74);
        arg.p = (char*)obj18 + 0x64;
        fn_8021CD28(lbl_8054E090->scene, &arg, &occ);
    }
}

BV_BoundingVolume* OCC::po_UpdateBVChange(BV_BoundingVolume* unused) {
    vf17(2);
    return bv;
}

void OCC::UpdateDisplayMatrix() {
    vf17(2);
}

OCC* OCC::po_Duplicate(OBJ* o, unsigned long flags, MDF* m) {
    OCC* dup = (OCC*)vf25(o, m);
    dup->count = count;
    dup->verts = (MTH_tt_Vector3*)OCC_Alloc(count * 0xc);
    memcpy(dup->verts, verts, count * 0xc);
    fn_8012107C(this, o, dup, flags);
    return dup;
}

OCC* OCC::p_Callback_LoadOCC(LOA_tt_Ref* ref) {
    void* cursor;
    unsigned long tmp;
    cursor = fn_8003101C(lbl_8054DD80, ref, &tmp, 0, 0, -1);
    if (cursor == 0) {
        return 0;
    }
    OCC* inst = spo_GetNewOCCInstance(ref->obj, 0);
    cursor = fn_801216E8(inst, cursor, ref->size);
    if (cursor == 0) {
        delete inst;
        return 0;
    }
    if (inst->u08 < 2) {
        MTH_tt_Box box;
        MTH_pu8_LoadBoxFromBuffer(&box, (unsigned char*)cursor);
    } else {
        inst->count = fn_8002C964(&cursor, 2, 0);
        inst->verts = (MTH_tt_Vector3*)fn_800404E8(lbl_804A807C, inst->verts, inst->count * 0xc);
        for (unsigned long i = 0; i < inst->count; i++) {
            fn_8002CE84((MTH_tt_Vector3*)((char*)inst->verts + i * 0xc), &cursor, 2, 0);
        }
        inst->UpdateOccluderShape();
    }
    fn_801217E8(inst, ref->size);
    return inst;
}
