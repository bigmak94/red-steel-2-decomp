// VIF visual-instance runtime, 0x80168F88-0x8016AF30 (packet D0535, part of a larger TU).
// VIF_tt_Visual_ = 0x18-byte table entry per visual (src, n, recs, list, inst); VIF_tt_Instance_ = 0xA0-byte record.
#include "LyN/lyn.h"

#define AT(T, p, off) (*(T*)((char*)(p) + (off)))
#define VFN(obj, off) (((void**)*(void**)(obj))[(off) / 4])

struct VIF;
struct BV_BoundingVolume;
struct BV_OOBox;
struct VIFObjV_ {                 // dummy vtable of the OBJ owner: slot 0x14 = v3, 0x20 = v6
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* v3(void* a);
    virtual void v4(); virtual void v5();
    virtual unsigned long v6();
};
struct VIFVirt_ {                  // dummy vtable: slot at 8 + 4*k, so f4 = VFN(obj, 0x18)
    virtual void f0(long a); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
};
struct K3D_VisualInstance;
struct VIF_tt_Visual_;
struct MDF;
struct LOA_tt_Ref;
struct MTH_tt_TrMatrix { char pad[0x90]; };      // 4x4 transform block (matrix copy at instance +4)
struct DynPool_ { void** data; unsigned long count; unsigned long cap; unsigned long perChunk; unsigned long align; };
struct MTH_tt_Box { float center[3]; float lo[3]; float hi[3]; };   // 0x24
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long n;          // 0x04
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
    };
};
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
    VIF_tt_Instance_* recs;          // +0x0C
    void* list;                      // +0x10 K3D_MeshList
    void* inst;                      // +0x14
};

extern char lbl_804A807C[0x480];     // K3D heap
extern void* lbl_8054DD80;           // script/load context
extern void* lbl_8054DD84;           // universe
extern void* lbl_8054DF60;           // DynPool_ of K3D_VisualInstance blocks
extern void* lbl_8054DB48;           // DynPool_ of BV_OOBox pages (TOOdynpool<BV_OOBox>)
extern void* lbl_8054E090;           // K3D engine (scene at +0x10)
extern void* lbl_8054E178;           // K3D render root (vertex format manager at +0x19E58)

extern "C" long fn_8007E2C0();
extern "C" void fn_8007E434(long v);
extern "C" void fn_80105190(void* inst, long v);
extern "C" void fn_8022B144(void* ctx, unsigned long v);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long pool);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long pool);
extern "C" HeapDesc_* fn_80007368(void* heap);
extern "C" void* fn_80168748(unsigned long size);
extern "C" void* fn_80168918(void* blk);
extern "C" long fn_80168958(DynPool_* pool, unsigned long newcap);
extern "C" long fn_800179D0(void* pool, unsigned long n);
extern "C" void Release__17BV_BoundingVolumeFv(void* self);
extern "C" void* __ct__8BV_OOBoxFRC10MTH_tt_Box(void* self, const MTH_tt_Box* b);
// BV objects: vptr at +4 (kind word at +0); slot offset 8 + 4*k as in VFN
#define VFN4(obj, off) (((void**)*(void**)((char*)(obj) + 4))[(off) / 4])
struct VIFVV_ {                        // dummy vtable: 0xC = v1, 0x34 = v11
    virtual void v0();
    virtual void v1(void* a);
    virtual void v2(void* a);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(void* a);
};
extern "C" void fn_801A5B6C(void* self, VIF_tt_Visual_* entry, unsigned long idx);
extern "C" void fn_801A5C30(void* self, VIF_tt_Visual_* entry);
extern "C" void fn_801109FC(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8021DCF0(void* scene, void* inst);
extern "C" void fn_800312A4(unsigned long a, void** b, void* cb, void* c, unsigned long d);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(void* inst, void* bv);
extern "C" void SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(void* inst, void* m);
extern "C" void Duplicate__18K3D_VisualInstanceFRC18K3D_VisualInstance(void* inst, void* src);
extern "C" void* __ct__18K3D_VisualInstanceFv(void* p);
extern "C" void RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(void* scene, void* inst, const unsigned short* p, unsigned short f);
extern "C" void UnregisterInstance2D__9K3D_SceneFP19K3D_GraphicInstance(void* scene, void* inst);
extern "C" void MTH_TrMatrixMul__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix(void* out, const void* a, const void* b);
extern "C" void* fn_8006D108(void* owner, unsigned long a, unsigned long b);
extern "C" void ReleaseVertexFormat__23K3D_VertexFormatManagerFP16K3D_VertexFormat(void* mgr, void* fmt);
extern "C" void SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatUl(void* mgr, void** slot, unsigned long mask);
extern "C" void SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatP16K3D_VertexFormat(void* mgr, void** slot, void* fmt);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" long fn_8003101C(void* ctx, void* ref, void* out, long a, long b, long c);
extern "C" long fn_801216E8(long cursor, unsigned long a);
extern "C" void fn_8002DD9C(long a, long* cursor, long b, long c);
extern "C" unsigned long fn_8002CCDC(long* cursor, long kind, long flags, long pad);
extern "C" signed char fn_8002C964(long* cursor, long kind, long flags);
extern "C" float fn_8002CE54(long* cursor, long kind, long flags);
extern "C" void fn_8002D1D0(void* dst, long* cursor, long kind, long flags);
extern "C" void fn_801217E8(VIF* v, unsigned long a);
extern "C" void p_Callback_LoadVisual__10K3D_visualFP10LOA_tt_Ref(void* ref);
extern "C" void p_Callback_LoadMaterial__12K3D_materialFP10LOA_tt_Ref(void* ref);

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

    void ComputeRenderMask();
    void CheckVisualInstance();
    void CleanIfOld(unsigned long a);
    static void* p_Callback_LoadVIF(LOA_tt_Ref* ref);
    static VIF* spo_GetNewVIFInstance(OBJ* obj, MDF* mdf);
    long Load(OBJ* obj, unsigned long a, void** b);
    void AfterLoading();
    void ComputeVertexFormat(K3D_VisualInstance* inst);
    void ComputeVertexFormat();
    void UpdateRenderState(unsigned char on);
    void* po_UpdateBVChange(BV_BoundingVolume* bv);
    void UpdateDisplayMatrix();
    void MeshList_Check(VIF_tt_Visual_* e);
    void DestroyInstance(K3D_VisualInstance* inst);
    void DestroyData(unsigned long i);
    void DestroyInstanceList(unsigned long i);
    void UnregisterInstance(VIF_tt_Instance_* rec);
};

// ---- 80168F88: give every visual's instance records the render mask of their visual ----
// NONMATCHING: 92.1% loop register allocation (target keeps r27-r31 saved, reloads vis table per pass)
void VIF::ComputeRenderMask() {
    CheckVisualInstance();
    for (unsigned long i = 0; i < count20; i++) {
        VIF_tt_Visual_* v = &vis24[i];
        void* src = v->src;
        AT(unsigned long, src, 0x10) = 0x2002;
        void* obj = AT(void*, src, 0xB8);
        if (obj != 0) {
            AT(unsigned long, src, 0x10) = ((unsigned long (*)(void*, void*, void*))VFN(obj, 0x4C))(obj, src, AT(void*, src, 0xC0));
            if (AT(long, src, 0x17C) != 0) {
                AT(unsigned long, src, 0x10) |= 0x80000000;
            }
        }
        for (unsigned long j = 0; j < v->n; j++) {
            void* inst = v->recs[j].inst;
            if (inst != 0) {
                AT(unsigned long, inst, 0x10) = AT(unsigned long, src, 0x10);
            }
        }
    }
}

// ---- 80169068: rebuild the instance records of every visual ----
// NONMATCHING: 91.4% record reload order and register allocation around the instance setup calls
void VIF::CheckVisualInstance() {
    MTH_tt_TrMatrix tmp;
    unsigned long f = flags04 & 0xFEFFFFFF;
    flags04 = f;
    long show = 0;
    if ((AT(unsigned long, src18, 0x18) & 0x800) != 0 && (f & 8) != 0) {
        show = 1;
    }
    long inScene = 0;
    if (show != 0 && (AT(unsigned long, src18, 0x18) & 0x800000) != 0) {
        inScene = 1;
    }
    for (unsigned long i = 0; i < count20; i++) {
        if ((flags04 & 0x10000) != 0) {
            MeshList_Check(&vis24[i]);
            continue;
        }
        if (vis24[i].inst != 0) {
            DestroyInstance((K3D_VisualInstance*)vis24[i].inst);
            vis24[i].inst = 0;
            vis24[i].list = 0;
        }
        for (unsigned long j = 0; j < vis24[i].n; j++) {
            VIF_tt_Instance_* rec = &vis24[i].recs[j];
            if ((rec->flags & 1) != 0) {
                if (rec->inst != 0) {
                    UnregisterInstance(rec);
                }
            } else if (rec->inst == 0) {
                void* inst = fn_80168748(0x180);
                if (inst != 0) {
                    inst = __ct__18K3D_VisualInstanceFv(inst);
                }
                rec->inst = (K3D_VisualInstance*)inst;
                Duplicate__18K3D_VisualInstanceFRC18K3D_VisualInstance(rec->inst, vis24[i].src);
                LOA_AddRefToAddress__FPvl(AT(void*, rec->inst, 0xC0), 1);
                if (AT(void*, rec->inst, 0xB8) != 0) {
                    void* obj = AT(void*, rec->inst, 0xB8);
                    LOA_AddRefToAddress__FPvl(obj, 1);
                    ((void (*)(void*, void*, long))VFN(obj, 0x2C))(obj, rec->inst, 1);
                    if (AT(long, rec->inst, 4) == 0) {
                        SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(rec->inst, AT(void*, AT(void*, rec->inst, 0xB8), 0x14));
                    }
                    if ((AT(unsigned long, src18, 0x18) & 0x08000000) != 0) {
                        fn_801109FC(src18, 1, 1);
                    }
                    MTH_TrMatrixMul__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix(&tmp, (char*)rec + 4, AT(void*, src18, 0));
                    SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(rec->inst, &tmp);
                    ((void (*)(void*, long))VFN(rec->inst, 0xC))(rec->inst, 0);
                    if (inScene != 0) {
                        fn_8021DCF0(AT(void*, lbl_8054E090, 0x10), rec->inst);
                    }
                    if (show != 0) {
                        RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(AT(void*, lbl_8054E090, 0x10), rec->inst, (const unsigned short*)((char*)src18 + 0x64), (unsigned short)AT(unsigned char, src18, 0x74));
                    }
                }
            }
        }
    }
}

// ---- 801692E8: find or create an instance record (bit 0 = disabled), copy its matrix out ----
// NONMATCHING: 88.3% free-slot scan and record reload order
extern "C" unsigned long fn_801692E8(VIF* self, unsigned long vi, unsigned long ii, void* dst, long flag) {
    if (vi >= self->count20) {
        return -1;
    }
    unsigned long idx;
    if (ii == 0xFFFFFFFF) {
        unsigned long freeCount = 0;
        unsigned long cnt = self->vis24[vi].n;
        unsigned long off = 0;
        for (unsigned long q = 0; q < cnt; q++) {
            if ((AT(unsigned long, self->vis24[vi].recs, off) & 1) != 0) {
                break;
            }
            freeCount++;
            off += 0xA0;
        }
        if (freeCount == self->vis24[vi].n) {
            idx = self->vis24[vi].n;
            self->vis24[vi].n = idx + 1;
            self->vis24[vi].recs = (VIF_tt_Instance_*)fn_800404E8(lbl_804A807C, self->vis24[vi].recs, self->vis24[vi].n * 0xA0);
            memset((char*)self->vis24[vi].recs + idx * 0xA0, 0, 0xA0);
        } else {
            idx = freeCount;
        }
    } else {
        idx = ii;
        if (ii >= self->vis24[vi].n) {
            return -1;
        }
        if ((AT(unsigned long, self->vis24[vi].recs, idx * 0xA0) & 1) == 0) {
            return -1;
        }
    }
    char* rec = (char*)self->vis24[vi].recs + idx * 0xA0;
    if (rec + 4 != dst) {
        memcpy(dst, rec + 4, 0x90);
    }
    if (flag != 0) {
        AT(unsigned long, rec, 0) = 2;
    } else {
        AT(unsigned long, rec, 0) = 0;
    }
    unsigned long f = self->flags04;
    if ((f & 0x10000) != 0) {
        fn_801A5B6C(self, &self->vis24[vi], idx);
    } else {
        self->flags04 = f | 0x03000000;
    }
    return idx;
}

// ---- 801694B8: mark one instance record disabled (bit 0) and flag the visual list dirty ----
// NONMATCHING: 99.4% one register allocation difference
extern "C" void fn_801694B8(VIF* self, unsigned long vi, unsigned long ii) {
    if (vi >= self->count20) {
        return;
    }
    if (ii >= self->vis24[vi].n) {
        return;
    }
    AT(unsigned long, self->vis24[vi].recs, ii * 0xA0) |= 1;
    if ((self->flags04 & 0x10000) != 0) {
        fn_801A5C30(self, &self->vis24[vi]);
    } else {
        self->flags04 |= 0x01000000;
    }
}

// ---- 80169518: disable one visual's records (or all, for 0xFFFFFFFF), then re-check ----
// NONMATCHING: 84.5% loop register allocation in the set-disabled loop
extern "C" void fn_80169518(VIF* self, unsigned long vi) {
    if (vi == 0xFFFFFFFF) {
        for (unsigned long i = 0; i < self->count20; i++) {
            fn_80169518(self, i);
        }
        return;
    }
    VIF_tt_Visual_* e = vi < self->count20 ? &self->vis24[vi] : 0;
    if (e == 0) {
        return;
    }
    for (unsigned long j = 0; j < e->n; j++) {
        AT(unsigned long, e->recs, j * 0xA0) |= 1;
    }
    self->flags04 |= 0x01000000;
    if ((self->flags04 & 0x10000) != 0) {
        self->CheckVisualInstance();
    }
}

// ---- 801695EC: resize the visual table (creates or destroys visuals) ----
// NONMATCHING: 89.6% resize loop shape and constructor call order
extern "C" void fn_801695EC(VIF* self, unsigned long n) {
    if (n == self->count20) {
        return;
    }
    unsigned long i;
    for (i = n; i < self->count20; i++) {
        self->DestroyData(i);
    }
    if (n == 0) {
        fn_800403C4(lbl_804A807C, self->vis24);
        self->vis24 = 0;
    } else {
        self->vis24 = (VIF_tt_Visual_*)fn_800404E8(lbl_804A807C, self->vis24, n * 0x18);
        for (i = self->count20; i < n; i++) {
            memset(&self->vis24[i], 0, 0x18);
            void* inst = fn_80168748(0x180);
            if (inst != 0) {
                inst = __ct__18K3D_VisualInstanceFv(inst);
            }
            self->vis24[i].src = inst;
        }
    }
    self->count20 = n;
    ((VIFVirt_*)self)->f4();
}

// ---- 801696E8: remove one visual (swap-with-last) ----
extern "C" long fn_801696E8(VIF* self, unsigned long vi) {
    if (vi >= self->count20) {
        return 0;
    }
    self->DestroyData(vi);
    unsigned long last = self->count20 - 1;
    self->count20 = last;
    if (vi < last) {
        memcpy((char*)self->vis24 + vi * 0x18, (char*)self->vis24 + last * 0x18, 0x18);
    }
    return 1;
}

// ---- 80169760: address of one instance record, or 0 ----
extern "C" void* fn_80169760(VIF* self, unsigned long vi, unsigned long ii) {
    if (vi >= self->count20) {
        return 0;
    }
    VIF_tt_Visual_* e = &self->vis24[vi];
    if (ii >= e->n) {
        return 0;
    }
    return (char*)e->recs + ii * 0xA0;
}

// ---- 801697A4: forward a cleanup code to every visual's object ----
// NONMATCHING: 99.7% one register allocation difference
void VIF::CleanIfOld(unsigned long a) {
    for (unsigned long i = 0; i < count20; i++) {
        void* obj = AT(void*, vis24[i].src, 0xB8);
        if (obj != 0) {
            ((void (*)(void*, unsigned long))VFN(obj, 0x3C))(obj, a);
        }
    }
}

// ---- 80169818: loader callback: read one VIF resource (visual records, instance records) into a new VIF ----
// NONMATCHING: 90.9% register allocation and stack layout; the 0x180 pool allocator is inlined here as in the target
void* VIF::p_Callback_LoadVIF(LOA_tt_Ref* ref) {
    char sp8[8];
    long spC = fn_8003101C(lbl_8054DD80, ref, sp8, 0, 0, -1);
    if (spC == 0) {
        return 0;
    }
    VIF* v = spo_GetNewVIFInstance((OBJ*)AT(void*, ref, 8), 0);
    spC = fn_801216E8(spC, AT(unsigned long, ref, 4));
    if (spC == 0) {
        if (v != 0) {
            ((VIFVirt_*)v)->f0(1);
        }
        return 0;
    }
    fn_8002DD9C(0, &spC, 1, 0);
    v->count20 = fn_8002CCDC(&spC, 2, 0, 0);
    v->vis24 = 0;
    unsigned long count = v->count20;
    if (count != 0) {
        unsigned long pool0 = fn_80007368(lbl_804A807C)->pool;
        v->vis24 = (VIF_tt_Visual_*)fn_800400DC(lbl_804A807C, count * 0x18, pool0);
        memset(v->vis24, 0, v->count20 * 0x18);
        for (unsigned long i = 0; i < count; i++) {
            void* inst;
            {   // fn_80168748(0x180) inlined here (the target inlines the pool allocator)
                DynPool_* pool = (DynPool_*)lbl_8054DF60;
                void* found = 0;
                for (unsigned long q = 0; q < pool->count; q++) {
                    found = fn_80168918(pool->data[q]);
                    if (found != 0) {
                        break;
                    }
                }
                if (found == 0) {
                    unsigned long align = pool->align;
                    unsigned long r6 = 0x10 % align;
                    unsigned long hdr = 0x10 + (r6 ? align - r6 : 0);
                    void* blk = 0;
                    {
                        unsigned long size2 = hdr + pool->perChunk * 0x180;
                        blk = fn_800401B0(lbl_804A807C, size2, align, fn_80007368(lbl_804A807C)->pool);
                    }
                    if (blk != 0) {
                        PoolBlk_* b = (PoolBlk_*)blk;
                        b->link = 0;
                        b->perChunk = pool->perChunk;
                        b->used = 0;
                        char* items = (char*)blk + hdr;
                        b->items = items == 0 ? (char*)blk + 0x10 : items;
                        unsigned long n = pool->perChunk - 1;
                        char* it = b->items;
                        for (unsigned long k = 0; k < n; k++) {
                            *(unsigned long*)it = k + 1;
                            it += 0x180;
                        }
                        *(long*)it = -1;
                    }
                    long ok = 1;
                    if (pool->data == 0 || pool->count == pool->cap) {
                        unsigned long nc = (pool->cap * 3) >> 1;
                        nc += 4;
                        if (nc > pool->cap * 2) {
                            nc = pool->cap * 2;
                        }
                        if (nc < 4) {
                            nc = 4;
                        }
                        ok = fn_80168958(pool, nc);
                    }
                    if (ok) {
                        pool->data[pool->count] = blk;
                        unsigned long c = pool->count + 1;
                        if (c > pool->cap) {
                            fn_80168958(pool, c);
                        }
                        pool->count = c;
                    }
                    unsigned long last = pool->count - 1;
                    found = fn_80168918(pool->data[last]);
                }
                inst = found;
            }
            if (inst != 0) {
                inst = __ct__18K3D_VisualInstanceFv(inst);
            }
            v->vis24[i].src = inst;
            AT(unsigned long, inst, 0x14) = fn_8002CCDC(&spC, 2, 0, 0) & 0xCDCD7FFF;
            unsigned long f1 = fn_8002CCDC(&spC, 2, 0, 0);
            if (f1 != 0) {
                fn_800312A4(f1, (void**)((char*)inst + 0xB8), (void*)&p_Callback_LoadVisual__10K3D_visualFP10LOA_tt_Ref, 0, 0);
            }
            unsigned long f2 = fn_8002CCDC(&spC, 2, 0, 0);
            if (f2 != 0) {
                fn_800312A4(f2, (void**)((char*)inst + 0xC0), (void*)&p_Callback_LoadMaterial__12K3D_materialFP10LOA_tt_Ref, 0, 0);
            }
            AT(signed char, inst, 0xCD) = fn_8002C964(&spC, 2, 0);
            if ((unsigned short)AT(unsigned short, v, 8) > 2) {
                AT(signed char, inst, 0xD2) = fn_8002C964(&spC, 2, 0);
            } else {
                AT(signed char, inst, 0xD2) = 0;
            }
            AT(signed char, inst, 0xCE) = fn_8002C964(&spC, 2, 0);
            AT(float, inst, 0xD8) = fn_8002CE54(&spC, 2, 0);
            AT(float, inst, 0xDC) = fn_8002CE54(&spC, 2, 0);
            AT(float, inst, 0xE8) = fn_8002CE54(&spC, 2, 0);
            AT(float, inst, 0xEC) = fn_8002CE54(&spC, 2, 0);
            for (unsigned long k = 0; k < 2; k++) {
                AT(unsigned long, inst, 0xFC + k * 4) = fn_8002CCDC(&spC, 2, 0, 0);
            }
            for (unsigned long k = 0; k < 2; k++) {
                AT(float, inst, 0x10C + k * 4) = fn_8002CE54(&spC, 2, 0);
            }
            if ((unsigned short)AT(unsigned short, v, 8) >= 2) {
                AT(unsigned char, inst, 0xD3) = (unsigned char)(AT(unsigned char, inst, 0xD3) & ~0x11);
                if (fn_8002CCDC(&spC, 2, 0, 0) != 0) {
                    AT(unsigned char, inst, 0xD3) = (unsigned char)(AT(unsigned char, inst, 0xD3) | 1);
                }
                if (fn_8002CCDC(&spC, 2, 0, 0) != 0) {
                    AT(unsigned char, inst, 0xD3) = (unsigned char)(AT(unsigned char, inst, 0xD3) | 0x10);
                }
            }
            AT(float, inst, 0x118) = fn_8002CE54(&spC, 2, 0);
            AT(unsigned long, inst, 8) = fn_8002CCDC(&spC, 2, 0, 0);
            fn_8002DD9C(0, &spC, 1, 0);
            if ((unsigned short)AT(unsigned short, v, 8) >= 4) {
                AT(unsigned long, inst, 0xE0) = fn_8002CCDC(&spC, 2, 0, 0);
            }
        }
    }
    for (unsigned long i = 0; i < v->count20; i++) {
        VIF_tt_Visual_* e = &v->vis24[i];
        AT(unsigned long, e, 4) = fn_8002CCDC(&spC, 2, 0, 0);
        e->n = fn_8002CCDC(&spC, 2, 0, 0);
        if (e->n != 0) {
            e->recs = (VIF_tt_Instance_*)fn_800400DC(lbl_804A807C, e->n * 0xA0, fn_80007368(lbl_804A807C)->pool);
            memset(e->recs, 0, e->n * 0xA0);
            for (unsigned long j = 0; j < e->n; j++) {
                fn_8002D1D0((char*)e->recs + j * 0xA0 + 4, &spC, 2, 0);
            }
        }
    }
    fn_801217E8(v, AT(unsigned long, ref, 4));
    return v;
}

// ---- 80169E5C: load entry point, callback in p_Callback_LoadVIF ----
long VIF::Load(OBJ* obj, unsigned long a, void** b) {
    fn_800312A4(a, b, (void*)&p_Callback_LoadVIF, obj, 0);
    return 1;
}

// ---- 80169E9C: after loading every visual: attach objects, render mask, bounding volume ----
// NONMATCHING: 88.6% call order and register allocation in the per-visual loop
void VIF::AfterLoading() {
    for (unsigned long i = 0; i < count20; i++) {
        void* src = vis24[i].src;
        if (AT(long, src, 0xC0) != 0) {
            fn_8022B144(lbl_8054DD80, 0);
        }
        void* obj = AT(void*, src, 0xB8);
        if (obj != 0) {
            ((void (*)(void*, void*))VFN(obj, 0x30))(obj, lbl_8054DD80);
            ((void (*)(void*, void*, long))VFN(obj, 0x2C))(obj, src, 1);
        }
        ((void (*)(void*))VFN(this, 0x64))(this);
        ComputeRenderMask();
        void* obj2 = AT(void*, src, 0xB8);
        if (obj2 != 0) {
            SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(src, AT(void*, obj2, 0x14));
        }
    }
}

// ---- 80169F74: pick the vertex format of one visual instance from its object's format list ----
// NONMATCHING: 90.9% vtable temporaries and format-list scan register allocation
void VIF::ComputeVertexFormat(K3D_VisualInstance* ki) {
    void* in = ki;
    void* obj = AT(void*, in, 0xB8);
    if (obj == 0) {
        void* mgr = AT(void*, lbl_8054E178, 0x19E58);
        ReleaseVertexFormat__23K3D_VertexFormatManagerFP16K3D_VertexFormat(mgr, AT(void*, in, 0x148));
        AT(void*, in, 0x148) = 0;
        return;
    }
    unsigned long mask = ((VIFObjV_*)obj)->v6();
    void* obj2 = AT(void*, in, 0xB8);
    void* fmt = 0;
    if (obj2 != 0) {
        fmt = ((VIFObjV_*)obj2)->v3(in);
    }
    if (fmt != 0) {
        unsigned long cnt = AT(unsigned long, fmt, 0x44);
        char* list = AT(char*, fmt, 0x48);
        unsigned long off = 0;
        for (unsigned long k = 0; k < cnt; k++, off += 0x14) {
            long id = *(long*)(list + off);
            if (AT(long, in, 0xFC) == id) {
                mask |= 0x1000;
                if ((mask & 0x3000) == 0x3000) {
                    break;
                }
            } else if (AT(long, in, 0x100) == id) {
                mask |= 0x2000;
                if ((mask & 0x3000) == 0x3000) {
                    break;
                }
            }
        }
    } else {
        mask |= 0x3000;
    }
    void* cur = AT(void*, in, 0x148);
    if (cur == 0 || *(unsigned long*)cur != mask) {
        void* mgr = AT(void*, lbl_8054E178, 0x19E58);
        SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatUl(mgr, (void**)((char*)in + 0x148), mask);
    }
}

// ---- 8016A0A8: vertex formats of every visual and its instances ----
// NONMATCHING: 98.5% one stack-frame and register difference
void VIF::ComputeVertexFormat() {
    CheckVisualInstance();
    for (unsigned long i = 0; i < count20; i++) {
        ComputeVertexFormat((K3D_VisualInstance*)vis24[i].src);
        if ((flags04 & 0x10000) != 0) {
            void* inst = vis24[i].inst;
            if (inst != 0 && AT(void*, inst, 0x148) != AT(void*, vis24[i].src, 0x148)) {
                SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatP16K3D_VertexFormat(AT(void*, lbl_8054E178, 0x19E58), (void**)((char*)inst + 0x148), AT(void*, vis24[i].src, 0x148));
            }
        } else {
            for (unsigned long j = 0; j < vis24[i].n; j++) {
                void* inst = vis24[i].recs[j].inst;
                if (inst != 0 && AT(void*, inst, 0x148) != AT(void*, vis24[i].src, 0x148)) {
                    SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatP16K3D_VertexFormat(AT(void*, lbl_8054E178, 0x19E58), (void**)((char*)inst + 0x148), AT(void*, vis24[i].src, 0x148));
                }
            }
        }
    }
}

// ---- 8016A1B8: show/hide visual instances in the K3D scene (the argument is not used) ----
// NONMATCHING: 99.3% one register allocation difference
void VIF::UpdateRenderState(unsigned char on) {
    ((void (*)(void*))VFN(this, 0x5C))(this);
    long show = 0;
    unsigned long ownerFlags = AT(unsigned long, src18, 0x18);
    if ((ownerFlags & 0x800) != 0 && (flags04 & 8) != 0) {
        show = 1;
    }
    long inScene = 0;
    if (show != 0 && (ownerFlags & 0x800000) != 0) {
        inScene = 1;
    }
    CheckVisualInstance();
    for (unsigned long i = 0; i < count20; i++) {
        if ((flags04 & 0x10000) != 0) {
            void* inst = vis24[i].inst;
            if (inst != 0 && AT(void*, inst, 0xB8) != 0) {
                if (inScene != 0) {
                    fn_8021DCF0(AT(void*, lbl_8054E090, 0x10), inst);
                } else {
                    UnregisterInstance2D__9K3D_SceneFP19K3D_GraphicInstance(AT(void*, lbl_8054E090, 0x10), inst);
                }
                if (show != 0) {
                    RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(AT(void*, lbl_8054E090, 0x10), inst, (const unsigned short*)((char*)src18 + 0x64), (unsigned short)AT(unsigned char, src18, 0x74));
                } else {
                    RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(AT(void*, lbl_8054E090, 0x10), inst, 0, 0);
                }
            }
        } else {
            for (unsigned long j = 0; j < vis24[i].n; j++) {
                void* inst = vis24[i].recs[j].inst;
                if (inst != 0 && AT(void*, inst, 0xB8) != 0) {
                    if (inScene != 0) {
                        fn_8021DCF0(AT(void*, lbl_8054E090, 0x10), inst);
                    } else {
                        UnregisterInstance2D__9K3D_SceneFP19K3D_GraphicInstance(AT(void*, lbl_8054E090, 0x10), inst);
                    }
                    if (show != 0) {
                        RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(AT(void*, lbl_8054E090, 0x10), inst, (const unsigned short*)((char*)src18 + 0x64), (unsigned short)AT(unsigned char, src18, 0x74));
                    } else {
                        RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(AT(void*, lbl_8054E090, 0x10), inst, 0, 0);
                    }
                }
            }
        }
    }
}

// ---- 8016A3BC: rebuild the owner's bounding volume: union of the transformed boxes of all instances ----
// NONMATCHING: 59.0% logic reconstructed from the asm (corner transform in C instead of the paired-single sequence, stack frame layout differs; the center word of the box is left unset)
void* VIF::po_UpdateBVChange(BV_BoundingVolume* bv) {
    unsigned long any = 0;
    CheckVisualInstance();
    MTH_tt_Box acc;                    // at 0x14: lo/hi = running extent, center left alone by the target
    MTH_tt_Box sb;                     // at 0x38: filled by the graphic instance
    acc.lo[0] = acc.lo[1] = acc.lo[2] = 3.402823466e+38f;
    acc.hi[0] = acc.hi[1] = acc.hi[2] = -3.402823466e+38f;
    for (unsigned long i = 0; i < count20; i++) {
        ((VIFVV_*)vis24[i].src)->v1(bv);
        for (unsigned long j = 0; j < vis24[i].n; j++) {
            void* inst = vis24[i].recs[j].inst;
            if (inst != 0) {
                ((VIFVV_*)inst)->v1(bv);
                void* g = AT(void*, inst, 4);
                if (g != 0) {
                    ((VIFVV_*)g)->v11(&sb);
                    float* m = (float*)((char*)&vis24[i].recs[j] + 4);
                    for (unsigned long k = 0; k < 8; k++) {
                        float x = (k & 4) ? sb.hi[0] : sb.lo[0];
                        float y = (k & 2) ? sb.hi[1] : sb.lo[1];
                        float z = (k & 1) ? sb.hi[2] : sb.lo[2];
                        float cx = m[0] * x + m[4] * y + m[8] * z + m[32];
                        float cy = m[1] * x + m[5] * y + m[9] * z + m[33];
                        float cz = m[2] * x + m[6] * y + m[10] * z + m[34];
                        if (cx < acc.lo[0]) acc.lo[0] = cx;
                        if (cx > acc.hi[0]) acc.hi[0] = cx;
                        if (cy < acc.lo[1]) acc.lo[1] = cy;
                        if (cy > acc.hi[1]) acc.hi[1] = cy;
                        if (cz < acc.lo[2]) acc.lo[2] = cz;
                        if (cz > acc.hi[2]) acc.hi[2] = cz;
                    }
                    any = 1;
                }
            }
        }
    }
    if (any == 0) {
        if (bv28 != 0) {
            Release__17BV_BoundingVolumeFv(bv28);
            bv28 = 0;
        }
    } else if (bv28 != 0) {
        ((void (*)(void*, MTH_tt_Box*))VFN4(bv28, 0x10))(bv28, &acc);
    } else {
        DynPool_* pool = (DynPool_*)lbl_8054DB48;
        void* item = 0;
        for (unsigned long q = 0; q < pool->count; q++) {
            item = ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[q])->po_AllocItem();
            if (item != 0) {
                break;
            }
        }
        if (item == 0) {
            unsigned long align = pool->align;
            unsigned long rem = 0x10 % align;
            unsigned long pad = rem != 0 ? align - rem : 0;
            unsigned long hdr = pad + 0x10;
            unsigned long size = hdr + pool->perChunk * 0x28;
            char* page = (char*)fn_800401B0(lbl_804A807C, size, align, fn_80007368(lbl_804A807C)->pool);
            if (page != 0) {
                TOOdynpool<BV_OOBox>::PoolHeader* ph = (TOOdynpool<BV_OOBox>::PoolHeader*)page;
                ph->freeHead = 0;
                ph->n = pool->perChunk;
                ph->used = 0;
                ph->items = (page + hdr) == 0 ? page + 0x10 : page + hdr;
                char* it = ph->items;
                unsigned long cnt = pool->perChunk - 1;
                for (unsigned long k = 0; k < cnt; k++) {
                    *(unsigned long*)it = k + 1;
                    it += 0x28;
                }
                *(long*)it = -1;
            }
            long ok = 1;
            if (pool->data == 0 || pool->count == pool->cap) {
                unsigned long nc = (pool->cap * 3) / 2 + 4;
                if (nc > pool->cap * 2) {
                    nc = pool->cap * 2;
                }
                if (nc < 4) {
                    nc = 4;
                }
                ok = fn_800179D0(pool, nc);
            }
            if (ok != 0) {
                pool->data[pool->count] = page;
                unsigned long c = pool->count + 1;
                if (c > pool->cap) {
                    fn_800179D0(pool, c);
                }
                pool->count = c;
            }
            item = ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[pool->count - 1])->po_AllocItem();
        }
        if (item != 0) {
            item = __ct__8BV_OOBoxFRC10MTH_tt_Box(item, &acc);
        }
        bv28 = item;
    }
    return bv28;
}

// ---- 8016A84C: push the owner's display matrix into every visual and instance ----
// NONMATCHING: 92.1% matrix call order and register allocation
void VIF::UpdateDisplayMatrix() {
    MTH_tt_TrMatrix tmp_;
    CheckVisualInstance();
    for (unsigned long i = 0; i < count20; i++) {
        SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(vis24[i].src, fn_8006D108(src18, 1, 1));
        if ((flags04 & 0x10000) != 0) {
            void* inst = vis24[i].inst;
            if (inst != 0) {
                SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(inst, fn_8006D108(src18, 1, 1));
            }
        } else {
            for (unsigned long j = 0; j < vis24[i].n; j++) {
                void* inst = vis24[i].recs[j].inst;
                if (inst != 0) {
                    AT(unsigned long, inst, 0xFC) = AT(unsigned long, vis24[i].src, 0xFC);
                    MTH_TrMatrixMul__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix(&tmp_, (char*)&vis24[i].recs[j] + 4, fn_8006D108(src18, 1, 1));
                    SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(inst, &tmp_);
                }
            }
        }
    }
    flags04 &= 0xFDFFFFFF;
}

// ---- 8016A990: store one instance's transform into the list entry (or recompute its matrix) ----
// NONMATCHING: 98.4% register allocation of the list base and index
extern "C" void fn_8016A990(VIF* self, long vi, void* rec) {
    if ((self->flags04 & 0x10000) != 0) {
        VIF_tt_Visual_* e = &self->vis24[vi];
        void* list = e->list;
        if (list != 0) {
            unsigned long idx = AT(unsigned long, rec, 0x98);
            if (idx < AT(unsigned long, list, 0x20)) {
#define VIF_DST(off, so) AT(float, (char*)AT(void*, list, 0x28) + idx * 0x34, off) = AT(float, rec, so)
                VIF_DST(0x0, 0x4);
                VIF_DST(0x4, 0x14);
                VIF_DST(0x8, 0x24);
                VIF_DST(0x10, 0x8);
                VIF_DST(0x14, 0x18);
                VIF_DST(0x18, 0x28);
                VIF_DST(0x20, 0xC);
                VIF_DST(0x24, 0x1C);
                VIF_DST(0x28, 0x2C);
                VIF_DST(0xC, 0x84);
                VIF_DST(0x1C, 0x88);
                VIF_DST(0x2C, 0x8C);
#undef VIF_DST
            }
        }
    } else if (AT(void*, rec, 0x94) != 0) {
        MTH_tt_TrMatrix tmp;
        MTH_TrMatrixMul__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix(&tmp, (char*)rec + 4, fn_8006D108(self->src18, 1, 1));
        SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(AT(void*, rec, 0x94), &tmp);
    }
}

// ---- 8016AAEC: OR/AND render flags into the visual's source and all of its instances ----
// NONMATCHING: 95.5% register allocation in the record loop
extern "C" void fn_8016AAEC(VIF* self, unsigned long vi, unsigned long set, unsigned long clr) {
    void** p = vi < self->count20 ? (void**)((char*)self->vis24 + vi * 0x18) : 0;
    if (p != 0) {
        void* src = *p;
        if (src != 0) {
            AT(unsigned long, src, 0x14) |= set;
            AT(unsigned long, src, 0x14) &= ~clr;
        }
    }
    VIF_tt_Visual_* e = &self->vis24[vi];
    unsigned long cnt = e->n;
    VIF_tt_Instance_* rec = e->recs;
    for (; cnt != 0; cnt--, rec++) {
        if (rec->inst != 0) {
            AT(unsigned long, rec->inst, 0x14) |= set;
            AT(unsigned long, rec->inst, 0x14) &= ~clr;
        }
    }
}

// ---- 8016AB94: Dijkstra over the nav triangles from one start node (fills the 2-bit first-hop table) ----
struct COB_tt_NavRoutingNode_ {        // 0x10 bytes, one per triangle
    unsigned long bits;                // +0x0 2 bits per edge
    unsigned short adj[3];             // +0x4 neighbour node index per edge (0xFFFF = none)
    unsigned short adjB[3];            // +0xA edge cost
};
struct COB_tt_NavRoutingNodeDijkstra_ {   // 8 bytes, one per triangle, search scratch
    unsigned short parent;             // +0
    unsigned char inHeap;              // +2
    unsigned char closed;              // +3
    unsigned long cost;                // +4
};

template <class T> class TOObheap {
public:
    unsigned long pad0;                // +0
    unsigned long count;               // +4
    T* keys;                           // +8
    T* vals;                           // +0xC
    void Insert(T key, T val);
    void build(T i);
};

// NONMATCHING: 82.1% heap position scan and sift order; register allocation
void NavRoutingTableCompute(unsigned long start, unsigned long n, unsigned long* row,
                            const COB_tt_NavRoutingNode_* nodes, COB_tt_NavRoutingNodeDijkstra_* dj,
                            TOObheap<unsigned long>& heap) {
    memset(dj, 0, n * 8);
    memset_generic(row, -1, ((((n + 0xF) >> 4) + 3) & 0xFFFFFFFC) * 4);
    dj[start].inHeap = 1;
    dj[start].parent = 0xFFFF;
    heap.count = 0;
    heap.Insert(0, start);
    while (heap.count != 0) {
        unsigned long node = heap.vals[0];
        unsigned long last = heap.count - 1;
        heap.count = last;
        heap.keys[0] = heap.keys[last];
        heap.vals[0] = heap.vals[last];
        heap.build(0);
        COB_tt_NavRoutingNodeDijkstra_* d = &dj[node];
        d->inHeap = 0;
        unsigned long k = 0;
        const COB_tt_NavRoutingNode_* nd = &nodes[node];
        do {
            unsigned short nb = nd->adj[k];
            if (nb != 0xFFFF && d->parent != nb) {
                COB_tt_NavRoutingNodeDijkstra_* t = &dj[nb];
                unsigned long nc = d->cost + nd->adjB[k];
                if ((t->inHeap | t->closed) == 0 || nc < t->cost) {
                    unsigned long shift = (nb % 16) * 2;
                    row[nb >> 4] &= ~(3UL << shift);
                    row[nb >> 4] |= ((nd->bits >> (k * 2)) & 3) << shift;
                    t->parent = (unsigned short)node;
                    t->cost = nc;
                    if (t->inHeap != 0) {
                        unsigned long i;
                        for (i = 0; i < heap.count; i++) {
                            if (heap.vals[i] == nb) {
                                break;
                            }
                        }
                        unsigned long p = (i - 1) >> 1;
                        while (i != 0 && heap.keys[p] > nc) {
                            heap.keys[i] = heap.keys[p];
                            heap.vals[i] = heap.vals[p];
                            i = p;
                            p = (p - 1) >> 1;
                        }
                        heap.keys[i] = nc;
                        heap.vals[i] = nb;
                    } else {
                        t->inHeap = 1;
                        heap.Insert(nc, nb);
                    }
                }
            }
            k++;
        } while (k < 3);
        d->closed = 1;
    }
}

// ---- 8016AE10: heap insert (sift-up) ----
template <class T> void TOObheap<T>::Insert(T key, T val) {
    unsigned long i = count;
    unsigned long p = (i - 1) >> 1;
    count = i + 1;
    while (i != 0 && keys[p] > key) {
        keys[i] = keys[p];
        vals[i] = vals[p];
        i = p;
        p = (p - 1) >> 1;
    }
    keys[i] = key;
    vals[i] = val;
}

// ---- 8016AE7C: heap sift-down of element i ----
// NONMATCHING: 93.4% register allocation in the sift-down
template <class T> void TOObheap<T>::build(T i) {
    unsigned long l = i * 2 + 1;
    unsigned long r = l + 1;
    unsigned long m = i;
    if (l < count && keys[l] < keys[i]) {
        m = l;
    }
    if (r < count && keys[r] < keys[m]) {
        m = r;
    }
    if (m == i) {
        return;
    }
    T tk = keys[i];
    T tv = vals[i];
    keys[i] = keys[m];
    vals[i] = vals[m];
    keys[m] = tk;
    vals[m] = tv;
    build(m);
}
