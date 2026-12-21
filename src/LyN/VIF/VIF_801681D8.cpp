// VIF visual-instance runtime, 0x801681D8-0x80168F88 (part of a larger TU).
// VIF_tt_Visual_ = 0x18-byte table entry per visual (src, n, recs, list, inst); VIF_tt_Instance_ = 0xA0-byte record.
#include "LyN/lyn.h"

#define AT(T, p, off) (*(T*)((char*)(p) + (off)))
#define VFN(obj, off) (((void**)*(void**)(obj))[(off) / 4])

struct VIF;
struct VDel_ { virtual void del(long); };
struct VIFVt_ { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual VIFVt_* s25(OBJ*, MDF*); };   // VIF vtable slots 0x5C (s21) / 0x64 / 0x6C
// K3D_GraphicInstance vtable slots used here: +0x0C attach, +0x24 destroy, +0x2C unregister
struct VGfx_ { virtual void s0(); virtual void attach(void*); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void destroy(); virtual void s8(); virtual void unreg(void*, long); };
struct K3D_VisualInstance;
struct VIF_tt_Visual_;
struct DynPool_ { void** data; unsigned long count; unsigned long cap; unsigned long perChunk; unsigned long align; };
struct PoolBlk_ { unsigned long link; unsigned long perChunk; unsigned long used; char* items; };
struct HeapDesc_ { char pad00[0x24]; unsigned long pool; };

// Instance record: flags (bit 0 = not drawn), 0x8C-byte matrix copy, K3D_VisualInstance* at +0x94, slot, owner.
struct VIF_tt_Instance_ {
    unsigned long flags;             // +0x00
    char m[0x8C];                    // +0x04
    char pad90[4];
    K3D_VisualInstance* inst;        // +0x94
    long slot;                       // +0x98 (-1 = none)
    long owner;                      // +0x9C
};

struct VIF_tt_Visual_ {
    void* src;                       // +0x00 source K3D_VisualInstance
    char pad04[4];
    unsigned long n;                 // +0x08 record count
    VIF_tt_Instance_* recs;                   // +0x0C
    void* list;                      // +0x10 K3D_MeshList
    void* inst;                      // +0x14
};

extern char lbl_804A807C[0x480];     // K3D heap
extern char lbl_8044DC90[0xF8];      // VIF vtable
extern void* lbl_8054DDF0;           // script-VM globals (handle at +0x2380C, next head +0x23810)
extern void* lbl_8054DD84;           // universe
extern void* lbl_8054DF60;           // DynPool_ of K3D_VisualInstance blocks
extern void* lbl_8054E090;           // K3D engine (scene at +0x10)

extern "C" long fn_8007E2C0();
extern "C" void fn_8007E434(long v);
extern "C" void* fn_80169760(void* obj, unsigned long vi, unsigned long ii);
extern "C" void fn_80105190(void* inst, long v);
extern "C" long fn_80267530(void* inst, long c);
extern "C" unsigned long fn_8022F514(void* mat);
extern "C" void* spo_Copy__19K3D_material_atomicFP19K3D_material_atomic(void* m);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);   // ViD::po_ModifierGetByType
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long pool);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long pool);
extern "C" HeapDesc_* fn_80007368(void* heap);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_80040610(void* heap, void* p, unsigned long size, unsigned long align);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, OBJ* obj, void* inst, unsigned long n);
extern "C" void fn_801210A4(void* self);
extern "C" void fn_8022A8A8(void* m);
extern "C" void fn_8022ABB4(void* m);
extern "C" void fn_80267570(void* inst);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(void* inst, void* bv);
extern "C" void Duplicate__18K3D_VisualInstanceFRC18K3D_VisualInstance(void* inst, void* src);
extern "C" void* __ct__18K3D_VisualInstanceFv(void* p);
extern "C" void RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(void* scene, void* inst, const unsigned short* p, unsigned short f);
extern "C" void Release__17BV_BoundingVolumeFv(void* bv);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void* fn_80168918(void* blk);
extern "C" long fn_80168958(DynPool_* pool, unsigned long newcap);
extern "C" void* fn_80168748(unsigned long size);
extern "C" VIF* __ct__3VIFFv(VIF* self);
extern "C" VIF* __dt__3VIFFv(VIF* self, short which);

struct VIF {
    void* vptr;                      // +0x00
    unsigned long flags04;           // +0x04 0x10000 = mesh list needs reinit, 0x01000000 CheckVisualInstance, 0x02000000 vtbl+0x5C
    char pad08[2];
    short id0a;                      // +0x0A (0x2A)
    char pad0c[0x0C];
    void* src18;                     // +0x18 owner object
    char pad1c[4];
    unsigned long count20;           // +0x20 visual count
    VIF_tt_Visual_* vis24;           // +0x24 visual table
    void* bv28;                      // +0x28 bounding volume

    void* po_GetMaterial(unsigned long i);
    static VIF* spo_GetNewVIFInstance(OBJ* obj, MDF* mdf);
    VIF* po_GetNewInstance(OBJ* obj, MDF* mdf);
    VIF* po_Duplicate(OBJ* obj, unsigned long n, MDF* mdf);
    void DestroyInstance(K3D_VisualInstance* inst);
    void DestroyInstanceList(unsigned long i);
    void UnregisterInstance(VIF_tt_Instance_* rec);
    void DestroyData(unsigned long i);
    void Destroy(unsigned long a, unsigned long b);
    void Reinit();
    void ApplyAlways();
    void CheckVisualInstance();
    void MeshList_Destroy(VIF_tt_Visual_* e);
    void MeshList_Reinit(VIF_tt_Visual_* e);
};

// ---- 801681D8: add a material copy to an instance's table (script native helper) ----
extern "C" long fn_801681D8(void* obj, long a, long b, long c) {
    void* rec = fn_80169760(obj, a, b);
    if (rec == 0) return 0;
    void* inst = AT(void*, rec, 0x94);
    if (inst == 0) return 0;
    void* cp;
    void* m;
    fn_80105190(inst, -1);
    m = AT(void*, inst, 0xC0);
    long r = fn_80267530(inst, c);
    if (r != 0) return r;
    cp = spo_Copy__19K3D_material_atomicFP19K3D_material_atomic(((void**)AT(void*, m, 4))[c]);
    fn_8022F514(cp);
    AT(void*, cp, 0x10) = ((void**)AT(void*, m, 4))[c];
    AT(void*, cp, 0x14) = inst;
    unsigned long cnt = AT(unsigned long, inst, 0x17C);
    AT(void*, inst, 0x178) = fn_800404E8(lbl_804A807C, AT(void*, inst, 0x178), (cnt + 1) * 8);
    *(void**)((char*)AT(void*, inst, 0x178) + AT(unsigned long, inst, 0x17C) * 8) = cp;
    *(long*)((char*)AT(void*, inst, 0x178) + AT(unsigned long, inst, 0x17C) * 8 + 4) = c;
    AT(unsigned long, inst, 0x17C) = AT(unsigned long, inst, 0x17C) + 1;
    AT(unsigned long, inst, 0x10) |= 0x80000000;
    return (long)cp;
}

// ---- 801682D8: script native (pops 3 longs, resolves the pending handle, pushes the result) ----
// NONMATCHING: 91.4% register allocation of the pop order
extern "C" char* fn_801682D8(char* pc) {
    long c;
    void* obj;
    long b;
    long a;
    char* s_ = (char*)lbl_8054DDF0 + 0x20000;
    unsigned long v = *(unsigned long*)(s_ + 0x380c);
    if (v & 1) {
        if (v & 0x10000) {
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v & 0xffff0000) >> 17, (unsigned short)((v & 0xffff) >> 1));
        } else {
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v & 0xffff0000) >> 17, (unsigned short)((v & 0xffff) >> 1));
        }
    }
    obj = *(void**)((char*)lbl_8054DDF0 + 0x2380c);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    c = fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_8007E434(fn_801681D8(obj, a, b, c));
    return pc + 4;
}

// ---- 801683CC / 801683D4 / 8016840C: trivial accessors ----
extern "C" void* fn_801683CC() { return 0; }
extern "C" void* fn_801683D4() { return 0; }

// ---- 801683DC ----
void* VIF::po_GetMaterial(unsigned long i) {
    if (i < count20) {
        void* s = vis24[i].src;
        if (s != 0) return AT(void*, s, 0xC0);
    }
    return 0;
}

extern "C" long fn_8016840C() { return 0xA0; }

// ---- 80168414 (deleting destructor) ----
extern "C" VIF* __dt__3VIFFv(VIF* self, short which) {
    if (self != 0 && which > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

extern "C" void fn_80168464() {}
extern "C" void fn_80168468() {}

// ---- 8016846C ----
extern "C" VIF* __ct__3VIFFv(VIF* self) {
    fn_80120F20(self);
    self->vptr = (void*)lbl_8044DC90;
    self->id0a = 0x2A;
    self->count20 = 0;
    self->vis24 = 0;
    self->bv28 = 0;
    return self;
}

// ---- 801684C0 ----
VIF* VIF::spo_GetNewVIFInstance(OBJ* obj, MDF* mdf) {
    VIF* p;
    if (mdf != 0) {
        p = (VIF*)mdf;
    } else {
        p = (VIF*)fn_800400DC(lbl_804A807C, 0x2C, fn_80007368(lbl_804A807C)->pool);
        if (p) p = __ct__3VIFFv(p);
    }
    p->src18 = obj;
    return p;
}

// ---- 80168530 ----
VIF* VIF::po_GetNewInstance(OBJ* obj, MDF* mdf) {
    return spo_GetNewVIFInstance(obj, mdf);
}

// ---- 8016853C ----
VIF* VIF::po_Duplicate(OBJ* obj, unsigned long n, MDF* mdf) {
    VIF* nw;
    unsigned long i;
    unsigned long k;
    VIF_tt_Visual_* d;
    unsigned long sz;
    nw = (VIF*)((VIFVt_*)this)->s25(obj, mdf);
    fn_8012107C(this, obj, nw, n);
    nw->count20 = count20;
    unsigned long sz0 = nw->count20 * 0x18;
    nw->vis24 = (VIF_tt_Visual_*)fn_800400DC(lbl_804A807C, sz0, fn_80007368(lbl_804A807C)->pool);
    memset(nw->vis24, 0, nw->count20 * 0x18);
    d = nw->vis24;
    for (i = 0; i < count20; i++, d++) {
        void* ni = fn_80168748(0x180);
        if (ni) ni = __ct__18K3D_VisualInstanceFv(ni);
        d->src = ni;
        Duplicate__18K3D_VisualInstanceFRC18K3D_VisualInstance(d->src, vis24[i].src);
        if (AT(void*, d->src, 0xB8) != 0) {
            SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(d->src, AT(void*, AT(void*, d->src, 0xB8), 0x14));
            LOA_AddRefToAddress__FPvl(AT(void*, d->src, 0xB8), 1);
        }
        if (AT(void*, d->src, 0xC0) != 0) LOA_AddRefToAddress__FPvl(AT(void*, d->src, 0xC0), 1);
        *(unsigned long*)d->pad04 = *(unsigned long*)vis24[i].pad04;
        d->n = vis24[i].n;
        if (d->n != 0) {
            sz = d->n * 0xA0;
            d->recs = (VIF_tt_Instance_*)fn_800400DC(lbl_804A807C, sz, fn_80007368(lbl_804A807C)->pool);
            memset(d->recs, 0, sz);
            for (k = 0; k < d->n; k++) {
                char* src = vis24[i].recs[k].m;
                char* dst = d->recs[k].m;
                if (dst != src) memcpy(dst, src, 0x90);
                d->recs[k].flags = vis24[i].recs[k].flags;
            }
        }
    }
    ((VIFVt_*)nw)->s23();
    return nw;
}

// ---- 80168748: allocate a K3D_VisualInstance (0x180 bytes) from the dynamic pool ----
// = TOOdynpool<K3D_VisualInstance>::po_Alloc (operator new of K3D_VisualInstance; size unused).
// The original nests inline functions (heap wrapper, PoolHeader constructor and page-vector append inside
// TOOdynpool<K3D_VisualInstance>::po_Alloc); CodeWarrior only inlines nested functions with branches/loops inside an
// always_inline region (same form as math_8025C6F0.cpp / math_80250F54.cpp, see notes/fix239.md).
#pragma push
#pragma always_inline on
inline void* VIF_HeapAlloc(void* heap, unsigned long size, unsigned long align) {
    return fn_800401B0(heap, size, align, fn_80007368(heap)->pool);
}
struct VIF_PoolHeader_ {
    unsigned long freeHead;   // 0x00
    unsigned long capacity;   // 0x04
    unsigned long used;       // 0x08
    char* items;              // 0x0C
    static void* operator new(unsigned long, void* p) { return p; }
    inline VIF_PoolHeader_(void* buf, unsigned long cnt) {
        char* it;
        unsigned long k;
        freeHead = 0;
        capacity = cnt;
        used = 0;
        if (buf != 0) {
            items = (char*)buf;
        } else {
            items = (char*)(this + 1);
        }
        it = items;
        for (k = 0; k < cnt - 1; k++) {
            *(unsigned long*)it = k + 1;
            it += 0x180;
        }
        *(long*)it = -1;
    }
};
inline void* VIF_PoolAlloc(DynPool_* pool) {
    unsigned long al;
    unsigned long c;
    unsigned long i;
    unsigned long size;
    void* page;
    unsigned long hdr;
    unsigned long rem;
    VIF_PoolHeader_* ph;
    unsigned long last;
    for (i = 0; i < pool->count; i++) {
        void* p = fn_80168918(pool->data[i]);
        if (p != 0) {
            return p;
        }
    }
    al = pool->align;
    rem = 0x10 % al;
    hdr = ((rem != 0) ? al - rem : 0) + 0x10;
    size = hdr + pool->perChunk * 0x180;
    page = VIF_HeapAlloc(lbl_804A807C, size, al);
    ph = new (page) VIF_PoolHeader_((char*)page + hdr, pool->perChunk);
    long ok;
    if (pool->data == 0 || pool->count == pool->cap) {
        unsigned long want = (pool->cap * 3) / 2 + 4;
        if (want > pool->cap * 2) {
            want = pool->cap * 2;
        }
        if (want < 4) {
            want = 4;
        }
        ok = fn_80168958(pool, want);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pool->data[pool->count] = ph;
        c = pool->count + 1;
        if (c > pool->cap) {
            fn_80168958(pool, c);
        }
        pool->count = c;
    }
    last = pool->count - 1;
    return fn_80168918(pool->data[last]);
}
extern "C" void* fn_80168748(unsigned long size) {
    return VIF_PoolAlloc((DynPool_*)lbl_8054DF60);
}
#pragma pop


// ---- 80168918: pop the first free item of a block ----
extern "C" void* fn_80168918(void* p) {
    PoolBlk_* blk = (PoolBlk_*)p;
    unsigned long idx = blk->link;
    if (idx == 0xFFFFFFFF) return 0;
    char* item = blk->items + idx * 0x180;
    blk->link = *(unsigned long*)item;
    blk->used = blk->used + 1;
    return item;
}

// ---- 80168958: resize a dynamic pool table ----
extern "C" long fn_80168958(DynPool_* pool, unsigned long newcap) {
    if (newcap != pool->cap) {
        if (pool->count > newcap) pool->count = newcap;
        void* p = fn_80040610(lbl_804A807C, pool->data, newcap * 4, 0x10);
        if (newcap != 0 && p == 0) return 0;
        pool->data = (void**)p;
        pool->cap = newcap;
    }
    return 1;
}

// ---- 801689DC ----
void VIF::DestroyInstance(K3D_VisualInstance* inst) {
    if (AT(void*, inst, 0xB8) != 0) {
        ((VGfx_*)AT(void*, inst, 0xB8))->unreg(inst, 0);
        ((VGfx_*)AT(void*, inst, 0xB8))->destroy();
        AT(void*, inst, 0xB8) = 0;
    }
    if (AT(void*, inst, 0xC0) != 0) {
        fn_8022A8A8(AT(void*, inst, 0xC0));
        AT(void*, inst, 0xC0) = 0;
    }
    if (inst != 0) ((VDel_*)inst)->del(1);
}

// ---- 80168A78 ----
void VIF::DestroyInstanceList(unsigned long i) {
    if (i >= count20) return;
    for (unsigned long k = 0; k < vis24[i].n; k++) {
        VIF_tt_Instance_* r = &vis24[i].recs[k];
        if (r->inst == 0) continue;
        unsigned long saved = r->flags;
        UnregisterInstance(r);
        vis24[i].recs[k].flags = saved;
        K3D_VisualInstance* inst = vis24[i].recs[k].inst;
        if (inst != 0) ((VDel_*)inst)->del(1);
        vis24[i].recs[k].inst = 0;
    }
}

// ---- 80168B50 ----
void VIF::UnregisterInstance(VIF_tt_Instance_* rec) {
    if (rec == 0 || rec->inst == 0) return;
    void* scene = AT(void*, lbl_8054E090, 0x10);
    RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(scene, rec->inst, 0, 0);
    DestroyInstance(rec->inst);
    rec->inst = 0;
    rec->flags = 1;
}

// ---- 80168BC4 ----
void VIF::DestroyData(unsigned long i) {
    if (i >= count20) return;
    DestroyInstance((K3D_VisualInstance*)vis24[i].src);
    vis24[i].src = 0;
    MeshList_Destroy(&vis24[i]);
    if (vis24[i].n != 0 && vis24[i].recs != 0) {
        DestroyInstanceList(i);
        fn_800403C4(lbl_804A807C, vis24[i].recs);
        vis24[i].recs = 0;
    }
}

// ---- 80168C78 ----
void VIF::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) return;
    for (unsigned long i = 0; i < count20; i++) DestroyData(i);
    fn_800403C4(lbl_804A807C, vis24);
    if (bv28 != 0) {
        Release__17BV_BoundingVolumeFv(bv28);
        bv28 = 0;
    }
    fn_80120F5C(this, a, b);
    if (a != 0 && this != 0) ((VDel_*)this)->del(1);
}

// ---- 80168D34 ----
void VIF::Reinit() {
    for (unsigned long i = 0; i < count20; i++) {
        for (unsigned long k = 0; k < vis24[i].n; k++) {
            if (vis24[i].recs[k].flags & 2) {
                vis24[i].recs[k].flags |= 1;
                vis24[i].recs[k].slot = -1;
            }
        }
    }
    CheckVisualInstance();
    fn_801210A4(this);
    unsigned long i;
    unsigned long zero = 0;
    for (i = 0; i < count20; i++) {
        unsigned long k;
        unsigned long last;
        K3D_VisualInstance* inst;
        inst = (K3D_VisualInstance*)vis24[i].src;
        if (AT(void*, inst, 0xB8) != 0) {
            ((VGfx_*)AT(void*, inst, 0xB8))->attach(inst);
        }
        if (AT(void*, inst, 0xC0) != 0) fn_8022ABB4(AT(void*, inst, 0xC0));
        fn_80267570(inst);
        if (flags04 & 0x10000) {
            MeshList_Reinit(&vis24[i]);
            continue;
        }
        last = 0xFFFFFFFF;
        for (k = 0; k < vis24[i].n; k++) {
            if (vis24[i].recs[k].flags & 1) {
                if (vis24[i].recs[k].inst != 0) UnregisterInstance(&vis24[i].recs[k]);
            } else {
                fn_80267570(vis24[i].recs[k].inst);
                last = k;
            }
        }
        if (last == 0xFFFFFFFF) {
            vis24[i].n = zero;
            fn_800403C4(lbl_804A807C, vis24[i].recs);
            vis24[i].recs = 0;
        } else {
            vis24[i].n = last + 1;
        }
    }
}

// ---- 80168F28 ----
// ---- 80168F18 / 80168F20: accessors that return 0 ----
extern "C" long fn_80168F18() { return 0; }
extern "C" long fn_80168F20() { return 0; }

void VIF::ApplyAlways() {
    if (flags04 & 0x01000000) CheckVisualInstance();
    if (flags04 & 0x02000000) ((VIFVt_*)this)->s21();      // vtable +0x5C
}
