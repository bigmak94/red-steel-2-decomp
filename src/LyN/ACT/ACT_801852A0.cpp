// GBV (bounding-volume graphic instance) engine functions, 0x801852A0-0x80185D90 (packet D0460).
// Virtual calls are written as explicit vtable loads (same instructions as the original dispatch):
//   GBV vptr at +0, BV_BoundingVolume vptr at +4 (BV objects start with a kind word).
#include "LyN/lyn.h"

struct OBJ;
struct MDF;
struct BV_BoundingVolume;
struct BV_OOBox;
struct BV_Sphere;
struct LOA_tt_Ref { char pad0[4]; unsigned long size; OBJ* obj; };      // +4 size, +8 OBJ*
struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x24
struct MTH_tt_TrMatrix { char pad[0x90]; };

class K3D_GraphicInstance {
public:
    ~K3D_GraphicInstance();
    void SetBV(BV_BoundingVolume* bv);
    void SetMatrix(const MTH_tt_TrMatrix& m);
};
class K3D_Scene {
public:
    void RegisterInstanceVisibility(K3D_GraphicInstance* inst, const unsigned short* ids, unsigned short count);
};
struct K3D_Engine_ { char pad[0x10]; K3D_Scene* scene; };
extern K3D_Engine_* lbl_8054E090;

// Pool types: TOOdynpool<T>::PoolHeader is one page (freeHead, capacity, used, items); BVPool_ is the TOOvector of pages.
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
extern BVPool_* lbl_8054DB58;     // BV_Sphere pool
extern char lbl_804A807C[0x480];  // engine heap
extern char lbl_8044E3E8[0x40];   // GBV vtable
extern void* lbl_8054DD80;        // resource manager
extern float lbl_8054F320;        // 0.1f
extern float lbl_8054F080;        // -1.0f
extern float lbl_8054F078;        // 1.0f

extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void fn_801210A4(void* self);
extern "C" long fn_801216E8(void* gbv, long handle, unsigned long size);
extern "C" void fn_801217E8(void* gbv, unsigned long size);
extern "C" long fn_8003101C(void* res, LOA_tt_Ref* ref, unsigned long* out, unsigned long a, unsigned long b, long c);
extern "C" float fn_8002CE54(void* h, long kind, long flags);
extern "C" unsigned long fn_8002CCDC(void* h, long kind, long flags, long pad);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* owner);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* owner);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" long fn_800179D0(void* pool, unsigned long n);
extern "C" long fn_8001AD70(void* pool, unsigned long n);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void fn_80264780(void* inst, unsigned long v);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" void* __ct__8BV_OOBoxFv(void* self);
extern "C" void* __ct__8BV_OOBoxFRC10MTH_tt_Box(void* self, const MTH_tt_Box* b);
extern "C" void* __ct__9BV_SphereFv(void* self);
extern "C" void* fn_80185D1C(void* heap, unsigned long size, unsigned long align);
extern "C" void* __ct__3GBVFv(void* self);

#define VT_OF(p) (*(void***)(void*)(p))                    // vptr at +0
#define BVVT(p) (*(void***)((char*)(void*)(p) + 4))        // BV vptr at +4
#define BV_REFS(p) (*(unsigned long*)((char*)(void*)(p) + 0x0C))
#define GBV_INST(g) ((K3D_GraphicInstance*)((char*)(void*)(g) + 0x24))

struct GBV {
    static GBV* spo_GetNewGBVInstance(OBJ* o, MDF* m);
    GBV* po_GetNewInstance(OBJ* o, MDF* m);
    void Destroy(unsigned long a, unsigned long b);
    GBV* po_Duplicate(OBJ* o, unsigned long ul, MDF* m);
    void UpdateRenderState(unsigned char);
    void UpdateDisplayMatrix();
    long b_GetOOBox(MTH_tt_Box* box);
    long b_GetAABox(MTH_tt_Box* box, unsigned long ul);
    static GBV* p_Callback_LoadGBV(LOA_tt_Ref* loa);

    void* vt;                        // 0x00 (lbl_8044E3E8, stored by the ctor)
    unsigned long flags;             // 0x04
    char p08[2];
    unsigned short kind;             // 0x0A (0x35)
    char p0c[0x18 - 0x0C];
    OBJ* obj;                        // 0x18
    char p1c[0x20 - 0x1C];
    float time;                      // 0x20
    char p24[4];                     // 0x24 K3D_GraphicInstance (see GBV_INST)
    BV_BoundingVolume* bv;           // 0x28 bounding volume of the instance
};

// ---- 0x801852F8: GBV* GBV::spo_GetNewGBVInstance(OBJ*, MDF*): reuse the MDF pointer if given, else allocate.
GBV* GBV::spo_GetNewGBVInstance(OBJ* o, MDF* m) {
    GBV* g;
    if (m != 0) {
        g = (GBV*)m;
    } else {
        g = (GBV*)fn_800400DC(lbl_804A807C, 0xdc, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        if (g != 0) {
            g = (GBV*)__ct__3GBVFv(g);
        }
    }
    g->obj = o;
    return g;
}

// ---- 0x801852A0: GBV ctor. Defined after its caller (spo) so it is not inlined into it.
// NONMATCHING: 82% store order of kind/time and the return value (logic verified)
extern "C" void* __ct__3GBVFv(void* self) {
    GBV* g = (GBV*)self;
    fn_80120F20(self);
    g->vt = (void*)lbl_8044E3E8;
    fn_80264780(GBV_INST(g), 0x1000000);
    float t = lbl_8054F320;
    g->kind = 0x35;
    g->time = t;
    return self;
}

// ---- 0x80185368: GBV* GBV::po_GetNewInstance(OBJ*, MDF*): new instance with a pooled BV_OOBox.
// NONMATCHING: 90% pool loop keeps item in r28 (target: r3 straight to the join), page-grow block layout (logic verified)
GBV* GBV::po_GetNewInstance(OBJ* o, MDF* m) {
    GBV* g = spo_GetNewGBVInstance(o, m);
    MTH_tt_Box box;
    fn_80017540(&box.lo, lbl_8054F080, lbl_8054F080, lbl_8054F080);
    fn_80017540(&box.hi, lbl_8054F078, lbl_8054F078, lbl_8054F078);

    BVPool_* pool = lbl_8054DB48;
    BV_OOBox* item;
    for (unsigned long i = 0; i < pool->count; i++) {
        BV_OOBox* t = ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[i])->po_AllocItem();
        if (t != 0) {
            item = t;
            goto found;
        }
    }
    {
        // no free item: add a page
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
        item = (BV_OOBox*)__ct__8BV_OOBoxFRC10MTH_tt_Box(item, &box);
    }
    GBV_INST(g)->SetBV((BV_BoundingVolume*)item);
    BV_REFS(item) = BV_REFS(item) - 1;
    return g;
}

// ---- 0x801855AC: void GBV::Destroy(unsigned long, unsigned long)
// NONMATCHING: 92% vtable load scheduled before the argument moves
void GBV::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        fn_80120F5C(this, a, b);
        if (a != 0 && this != 0) {
            ((void (*)(void*, long))VT_OF(this)[2])(this, 1);
        }
    }
}

// ---- 0x8018560C: deleting destructor (flag > 0 frees the block).
extern "C" void* __dt__3GBVFv(void* self, short flag) {
    if (self != 0) {
        GBV_INST(self)->~K3D_GraphicInstance();
        if (flag > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// ---- 0x8018566C: GBV* GBV::po_Duplicate(OBJ*, unsigned long, MDF*)
// NONMATCHING: 99% vtable load scheduling
GBV* GBV::po_Duplicate(OBJ* o, unsigned long ul, MDF* m) {
    GBV* n = (GBV*)((GBV* (*)(void*, void*, void*))VT_OF(this)[27])(this, o, m);
    fn_8012107C(this, o, n, ul);
    BV_BoundingVolume* bv = (BV_BoundingVolume*)((void* (*)(void*))BVVT(this->bv)[2])(this->bv);
    GBV_INST(n)->SetBV(bv);
    return n;
}

// ---- 0x801856EC: Reinit (tail call)
extern "C" void fn_801856EC(void* self) {
    fn_801210A4(self);
}

// ---- 0x801856F0: void GBV::UpdateRenderState(unsigned char): the argument is unused.
// NONMATCHING: 95% register allocation of the flag tests and the vtable load
void GBV::UpdateRenderState(unsigned char) {
    long r4 = 1;
    if ((flags & 0x40) == 0) {
        if ((*(unsigned long*)((char*)(void*)obj + 0x18) & 0x800) == 0) {
            r4 = 0;
        }
    }
    unsigned long r31 = 0;
    if (r4 != 0 && (flags & 0x8) != 0) {
        r31 = 1;
    }
    ((void (*)(void*))VT_OF(this)[23])(this);
    if (r31 != 0) {
        lbl_8054E090->scene->RegisterInstanceVisibility(GBV_INST(this),
                                                        (const unsigned short*)((char*)(void*)obj + 0x64),
                                                        (unsigned short)*(unsigned char*)((char*)(void*)obj + 0x74));
    } else {
        lbl_8054E090->scene->RegisterInstanceVisibility(GBV_INST(this), 0, 0);
    }
}

// ---- 0x801857B8: BV_BoundingVolume* accessor (returns the bv field)
extern "C" void* fn_801857B8(GBV* self) {
    return self->bv;
}

// ---- 0x801857C0: void GBV::UpdateDisplayMatrix()
void GBV::UpdateDisplayMatrix() {
    char* m = fn_8006D108(obj, 1, 1);
    GBV_INST(this)->SetMatrix(*(const MTH_tt_TrMatrix*)m);
}

// ---- 0x80185804: long GBV::b_GetOOBox(MTH_tt_Box*)
// NONMATCHING: 99% vtable load scheduling
long GBV::b_GetOOBox(MTH_tt_Box* box) {
    BV_BoundingVolume* bv = this->bv;
    ((void (*)(void*, void*))BVVT(bv)[13])(bv, box);
    return 1;
}

// ---- 0x80185838: long GBV::b_GetAABox(MTH_tt_Box*, unsigned long)
// NONMATCHING: 92% vtable load scheduling
long GBV::b_GetAABox(MTH_tt_Box* box, unsigned long ul) {
    if (ul != 0) {
        return 0;
    }
    BV_BoundingVolume* bv = this->bv;
    char* desc = fn_8006D108(obj, 1, 1);
    ((void (*)(void*, void*, void*))BVVT(bv)[16])(bv, desc, box);
    return 1;
}

// ---- 0x801858A4: resource load callback. Returns the new GBV, or 0.
// NONMATCHING: 91% vptr load scheduled early in the destroy call, pool-page register allocation (logic verified)
GBV* GBV::p_Callback_LoadGBV(LOA_tt_Ref* loa) {
    long total;
    unsigned long tmp;
    total = fn_8003101C(lbl_8054DD80, loa, &tmp, 0, 0, -1);
    if (total == 0) {
        return 0;
    }
    GBV* g = spo_GetNewGBVInstance(loa->obj, 0);
    total = fn_801216E8(g, total, loa->size);
    if (total == 0) {
        if (g != 0) {
            ((void (*)(void*, long))VT_OF(g)[2])(g, 1);
        }
        return 0;
    }
    g->time = fn_8002CE54(&total, 2, 0);

    BV_BoundingVolume* bv;
    if (fn_8002CCDC(&total, 2, 0, 0) != 0) {
        // BV_OOBox from its pool
        BVPool_* pool = lbl_8054DB48;
        BV_OOBox* item;
        for (unsigned long i = 0; i < pool->count; i++) {
            BV_OOBox* t = ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[i])->po_AllocItem();
            if (t != 0) {
                item = t;
                goto found_oo;
            }
        }
        {
            unsigned long align = pool->align;
            unsigned long rem = 0x10 % align;
            unsigned long pad = (rem != 0) ? align - rem : 0;
            unsigned long hdr = pad + 0x10;
            unsigned long size = hdr + pool->n * 0x28;
            char* page = (char*)fn_80185D1C(lbl_804A807C, size, align);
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
    found_oo:
        if (item != 0) {
            item = (BV_OOBox*)__ct__8BV_OOBoxFv(item);
        }
        bv = (BV_BoundingVolume*)item;
    } else {
        // BV_Sphere from its pool
        BVPool_* pool = lbl_8054DB58;
        BV_Sphere* item = 0;
        for (unsigned long i = 0; i < pool->count; i++) {
            item = ((TOOdynpool<BV_Sphere>::PoolHeader*)pool->data[i])->po_AllocItem();
            if (item != 0) {
                break;
            }
        }
        if (item == 0) {
            unsigned long align = pool->align;
            unsigned long rem = 0x10 % align;
            unsigned long pad = (rem != 0) ? align - rem : 0;
            unsigned long hdr = pad + 0x10;
            unsigned long size = hdr + pool->n * 0x20;
            char* page = (char*)fn_80185D1C(lbl_804A807C, size, align);
            if (page != 0) {
                TOOdynpool<BV_Sphere>::PoolHeader* ph = (TOOdynpool<BV_Sphere>::PoolHeader*)page;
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
                    it += 0x20;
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
                ok = fn_8001AD70(pool, nc);
            } else {
                ok = 1;
            }
            if (ok != 0) {
                pool->data[pool->count] = page;
                unsigned long c = pool->count + 1;
                if (c > pool->max) {
                    fn_8001AD70(pool, c);
                }
                pool->count = c;
            }
            item = ((TOOdynpool<BV_Sphere>::PoolHeader*)pool->data[pool->count - 1])->po_AllocItem();
        }
        if (item != 0) {
            item = (BV_Sphere*)__ct__9BV_SphereFv(item);
        }
        bv = (BV_BoundingVolume*)item;
    }

    total = total + ((long (*)(void*, unsigned long))BVVT(bv)[27])(bv, total);
    GBV_INST(g)->SetBV(bv);
    BV_REFS(bv) = BV_REFS(bv) - 1;
    fn_801217E8(g, loa->size);
    return g;
}

// ---- 0x80185D1C: page allocation from the heap with the per-table owner
extern "C" void* fn_80185D1C(void* heap, unsigned long size, unsigned long align) {
    unsigned long* tbl = fn_802CC540(0);
    unsigned long idx;
    if (tbl != 0) {
        idx = tbl[*(unsigned long*)((char*)heap + 0x388)];
    } else {
        idx = 0;
    }
    void* owner = *(void**)((char*)heap + idx * 0x2c + 0x3c);
    return fn_800401B0(heap, size, align, owner);
}
