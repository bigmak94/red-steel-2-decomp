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
struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x24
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
extern "C" void fn_8022B144(void* p, void* ctx, long n);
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
extern "C" long fn_801216E8(VIF* v, long cursor, unsigned long size);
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

// Visual object at src+0xB8: slot 9 (0x2C) = attach instance, slot 10 (0x30) = resolve with the load
// context, slot 13 (0x3C) = CleanIfOld, slot 17 (0x4C) = render mask for (instance, src+0xC0).
struct VIFVisObj_ {
    virtual void w0(); virtual void w1(); virtual void w2(); virtual void w3(); virtual void w4();
    virtual void w5(); virtual void w6(); virtual void w7(); virtual void w8();
    virtual void w9(void* inst, long f);
    virtual void w10(void* ctx);
    virtual void w11(); virtual void w12();
    virtual void w13(unsigned long a);
    virtual void w14(); virtual void w15();
    virtual void w16();
    virtual unsigned long w17(void* inst, void* p);
};

// ---- 80168F88: give every visual's instance records the render mask of their visual ----
void VIF::ComputeRenderMask() {
    CheckVisualInstance();
    for (unsigned long i = 0; i < count20; i++) {
        void* src = vis24[i].src;
        AT(unsigned long, src, 0x10) = 0x2002;
        VIFVisObj_* obj = AT(VIFVisObj_*, src, 0xB8);
        if (obj != 0) {
            AT(unsigned long, src, 0x10) = obj->w17(src, AT(void*, src, 0xC0));
            if (AT(long, src, 0x17C) != 0) {
                AT(unsigned long, src, 0x10) |= 0x80000000;
            }
        }
        for (unsigned long j = 0; j < vis24[i].n; j++) {
            void* inst = vis24[i].recs[j].inst;
            if (inst != 0) {
                AT(unsigned long, inst, 0x10) = AT(unsigned long, src, 0x10);
            }
        }
    }
}

// ---- 80169068: rebuild the instance records of every visual ----
void VIF::CheckVisualInstance() {
    MTH_tt_TrMatrix tmp;
    long inScene, show;
    flags04 &= 0xFEFFFFFF;
    show = 0;
    unsigned long of = AT(unsigned long, src18, 0x18);
    if ((of & 0x800) != 0 && (flags04 & 8) != 0) {
        show = 1;
    }
    inScene = 0;
    if (show != 0 && (of & 0x800000) != 0) {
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
        unsigned long j;
        VIF_tt_Instance_* rec = vis24[i].recs;
        for (j = 0; j < vis24[i].n; j++, rec++) {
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
                    LOA_AddRefToAddress__FPvl(AT(void*, rec->inst, 0xB8), 1);
                    AT(VIFVisObj_*, rec->inst, 0xB8)->w9(rec->inst, 1);
                    if (AT(long, rec->inst, 4) == 0) {
                        SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(rec->inst, AT(void*, AT(void*, rec->inst, 0xB8), 0x14));
                    }
                    void* o = src18;
                    if ((AT(unsigned long, o, 0x18) & 0x08000000) != 0) {
                        fn_801109FC(o, 1, 1);
                    }
                    MTH_TrMatrixMul__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix(&tmp, rec->m, AT(void*, o, 0));
                    SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(rec->inst, &tmp);
                    ((VIFVV_*)rec->inst)->v1(0);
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
// Takes instance slot ii of visual vi (or the first free one, growing the record array, when ii = -1),
// copies the 0x90-byte matrix block from src into it, sets its flags (2 if flag) and returns the slot.
extern "C" unsigned long fn_801692E8(VIF* self, unsigned long vi, unsigned long ii, void* src, long flag) {
    if (vi >= self->count20) {
        return -1;
    }
    unsigned long idx;
    if (ii == 0xFFFFFFFF) {
        VIF_tt_Visual_* e = &self->vis24[vi];
        unsigned long cnt = e->n;
        for (idx = 0; idx < cnt; idx++) {
            if ((e->recs[idx].flags & 1) != 0) {
                break;
            }
        }
        if (idx == cnt) {
            idx = e->n++;
            self->vis24[vi].recs = (VIF_tt_Instance_*)fn_800404E8(lbl_804A807C, self->vis24[vi].recs, self->vis24[vi].n * 0xA0);
            memset(&self->vis24[vi].recs[idx], 0, 0xA0);
        }
    } else {
        idx = ii;
        if (ii >= self->vis24[vi].n) {
            return -1;
        }
        if ((self->vis24[vi].recs[ii].flags & 1) == 0) {
            return -1;
        }
    }
    if ((void*)self->vis24[vi].recs[idx].m != src) {
        memcpy(self->vis24[vi].recs[idx].m, src, 0x90);
    }
    if (flag != 0) {
        self->vis24[vi].recs[idx].flags = 2;
    } else {
        self->vis24[vi].recs[idx].flags = 0;
    }
    unsigned long f = self->flags04;
    if ((f & 0x10000) != 0) {
        fn_801A5B6C(self, &self->vis24[vi], idx);
    } else {
        self->flags04 = f | 0x03000000;
    }
    return idx;
}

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
void VIF::CleanIfOld(unsigned long a) {
    for (unsigned long i = 0; i < count20; i++) {
        VIFVisObj_* obj = AT(VIFVisObj_*, vis24[i].src, 0xB8);
        if (obj != 0) {
            obj->w13(a);
        }
    }
}

// ---- 80169818: loader callback: read one VIF resource (visual records, instance records) into a new VIF ----
// NONMATCHING: 98.0% register allocation only (logic verified); the 0x180 pool allocator is inlined here as in the target
void* VIF::p_Callback_LoadVIF(LOA_tt_Ref* ref) {
    long spC;
    long sp8;
    spC = fn_8003101C(lbl_8054DD80, ref, &sp8, 0, 0, -1);
    if (spC == 0) {
        return 0;
    }
    VIF* v = spo_GetNewVIFInstance((OBJ*)AT(void*, ref, 8), 0);
    spC = fn_801216E8(v, spC, AT(unsigned long, ref, 4));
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
        v->vis24 = (VIF_tt_Visual_*)fn_800400DC(lbl_804A807C, count * 0x18, fn_80007368(lbl_804A807C)->pool);
        memset(v->vis24, 0, v->count20 * 0x18);
        for (unsigned long i = 0; i < v->count20; i++) {
            // inlined TOOdynpool<K3D_VisualInstance> allocation (fn_80168748(0x180) in other TUs)
            void* item;
            DynPool_* pool = (DynPool_*)lbl_8054DF60;
            unsigned long q;
            for (q = 0; q < pool->count; q++) {
                void* it = fn_80168918(pool->data[q]);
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
                unsigned long size = hdr + pool->perChunk * 0x180;
                char* page = (char*)fn_800401B0(lbl_804A807C, size, align, fn_80007368(lbl_804A807C)->pool);
                if (page != 0) {
                    PoolBlk_* ph = (PoolBlk_*)page;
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
                    char* it = ph->items;
                    for (unsigned long k = 0; k < cnt - 1; k++) {
                        *(unsigned long*)it = k + 1;
                        it += 0x180;
                    }
                    *(long*)it = -1;
                }
                long ok;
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
                item = fn_80168918(pool->data[pool->count - 1]);
            }
        got:
            void* inst = item;
            if (item != 0) {
                inst = __ct__18K3D_VisualInstanceFv(item);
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
    VIF_tt_Visual_* e = v->vis24;
    for (unsigned long i = 0; i < v->count20; i++, e++) {
        AT(unsigned long, e, 4) = fn_8002CCDC(&spC, 2, 0, 0);
        e->n = fn_8002CCDC(&spC, 2, 0, 0);
        unsigned long n = e->n;
        if (n != 0) {
            e->recs = (VIF_tt_Instance_*)fn_800400DC(lbl_804A807C, n * 0xA0, fn_80007368(lbl_804A807C)->pool);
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
// VIF's own vtable: slot 21 (0x5C) is called by UpdateRenderState, slot 23 (0x64) after loading.
struct VIFSelfV_ {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void s23();
};
void VIF::AfterLoading() {
    for (unsigned long i = 0; i < count20; i++) {
        void* src = vis24[i].src;
        if (AT(void*, src, 0xC0) != 0) {
            fn_8022B144(AT(void*, src, 0xC0), lbl_8054DD80, 0);
        }
        if (AT(VIFVisObj_*, src, 0xB8) != 0) {
            AT(VIFVisObj_*, src, 0xB8)->w10(lbl_8054DD80);
            AT(VIFVisObj_*, src, 0xB8)->w9(src, 1);
        }
        ((VIFSelfV_*)this)->s23();
        ComputeRenderMask();
        if (AT(void*, src, 0xB8) != 0) {
            SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(src, AT(void*, AT(void*, src, 0xB8), 0x14));
        }
    }
}

// ---- 80169F74: pick the vertex format of one visual instance from its object's format list ----
struct VIFKInst_ { char pad[0x148]; void* fmt; };                     // K3D_VisualInstance: vertex format at +0x148
struct VIFFmtEnt_ { long id; char pad[0x10]; };                       // 0x14
struct VIFFmtList_ { char pad[0x44]; unsigned long n; VIFFmtEnt_* list; };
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
    VIFFmtList_* fmt;
    if (AT(void*, in, 0xB8) != 0) {
        fmt = (VIFFmtList_*)AT(VIFObjV_*, in, 0xB8)->v3(in);
    } else {
        fmt = 0;
    }
    if (fmt != 0) {
        for (unsigned long k = 0; k < fmt->n; k++) {
            long id = fmt->list[k].id;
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
    VIFKInst_* kin = (VIFKInst_*)in;
    if (kin->fmt == 0 || *(unsigned long*)kin->fmt != mask) {
        void* mgr = AT(void*, lbl_8054E178, 0x19E58);
        SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatUl(mgr, &kin->fmt, mask);
    }
}

// ---- 8016A0A8: vertex formats of every visual and its instances ----
// NONMATCHING: 98.5% register allocation only (vis-table base kept in r5 by the target); logic verified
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
void VIF::UpdateRenderState(unsigned char on) {
    long inScene, show;
    ((VIFSelfV_*)this)->s21();
    show = 0;
    unsigned long ownerFlags = AT(unsigned long, src18, 0x18);
    if ((ownerFlags & 0x800) != 0 && (flags04 & 8) != 0) {
        show = 1;
    }
    inScene = 0;
    if (show != 0 && (ownerFlags & 0x800000) != 0) {
        inScene = 1;
    }
    CheckVisualInstance();
    for (unsigned long i = 0; i < count20; i++) {
        void* inst;
        if ((flags04 & 0x10000) != 0) {
            inst = vis24[i].inst;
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
                inst = vis24[i].recs[j].inst;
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
// Bounding volumes: kind word at +0, vptr at +4 (slot 2 = SetBox, slot 11 = GetBox).
struct VIFBV_ {
    unsigned long kind;
    virtual void bv0();
    virtual void bv1();
    virtual void SetBox(const MTH_tt_Box& box);
    virtual void bv3(); virtual void bv4(); virtual void bv5(); virtual void bv6(); virtual void bv7();
    virtual void bv8(); virtual void bv9(); virtual void bv10();
    virtual void GetBox(MTH_tt_Box* box);
};
extern "C" unsigned long* fn_802CC540(long);
// NONMATCHING: 97.9% register allocation only (&corner kept in r24 by the target); logic verified
void* VIF::po_UpdateBVChange(BV_BoundingVolume* bv) {
    unsigned long any = 0;
    CheckVisualInstance();
    MTH_tt_Box sb;                     // at 0x38: box of the graphic instance
    MTH_tt_Box acc;                    // at 0x14: lo/hi = running extent (center unused)
    MTH_tt_Vector3 p;                  // at 0x08: current corner
    acc.lo.x = acc.lo.y = acc.lo.z = 3.402823466e+38f;
    acc.hi.x = acc.hi.y = acc.hi.z = -3.402823466e+38f;
    for (unsigned long i = 0; i < count20; i++) {
        ((VIFVV_*)vis24[i].src)->v1(bv);
        for (unsigned long j = 0; j < vis24[i].n; j++) {
            void* inst = vis24[i].recs[j].inst;
            if (inst != 0) {
                ((VIFVV_*)inst)->v1(bv);
                VIFBV_* g = AT(VIFBV_*, inst, 4);
                if (g != 0) {
                    g->GetBox(&sb);
                    for (unsigned long k = 0; k < 8; k++) {
                        p.x = (k & 4) ? sb.hi.x : sb.lo.x;
                        p.y = (k & 2) ? sb.hi.y : sb.lo.y;
                        p.z = (k & 1) ? sb.hi.z : sb.lo.z;
                        // p = record matrix (3x3 at +4, translation at +0x84) * p
                        register MTH_tt_Vector3* pv = &p;
                        register char* m = (char*)&vis24[i].recs[j];
                        register float txy, tz, vxy, vz, row, a0, a1, c, res;
                        asm {
                            psq_l vxy, 0x0(pv), 0, 0
                            psq_l vz, 0x8(pv), 1, 0
                            psq_l row, 0x4(m), 0, 0
                            psq_l c, 0x1c(m), 1, 0
                            ps_muls0 a0, row, vxy
                            psq_l row, 0x14(m), 0, 0
                            psq_l txy, 0x84(m), 0, 0
                            psq_l tz, 0x8c(m), 1, 0
                            ps_madds1 a1, row, vxy, a0
                            psq_l row, 0x24(m), 0, 0
                            ps_madds0 a0, row, vz, a1
                            psq_l a1, 0xc(m), 1, 0
                            ps_merge00 row, a1, c
                            psq_l c, 0x2c(m), 1, 0
                            ps_add txy, a0, txy
                            ps_mul a1, vxy, row
                            psq_st txy, 0x0(pv), 0, 0
                            ps_mul row, vz, c
                            ps_sum0 vxy, a1, c, a1
                            ps_add res, row, vxy
                            ps_add res, res, tz
                            psq_st res, 0x8(pv), 1, 0
                        }
                        if (p.x < acc.lo.x) acc.lo.x = p.x;
                        if (p.x > acc.hi.x) acc.hi.x = p.x;
                        if (p.y < acc.lo.y) acc.lo.y = p.y;
                        if (p.y > acc.hi.y) acc.hi.y = p.y;
                        if (p.z < acc.lo.z) acc.lo.z = p.z;
                        if (p.z > acc.hi.z) acc.hi.z = p.z;
                    }
                    any = 1;
                }
            }
        }
    }
    if (any != 0) {
        if (bv28 == 0) {
            // inlined TOOdynpool<BV_OOBox> allocation: a free item of an existing page, else a new page
            // appended to the page vector (grown by 1.5x + 4, clamped to [4, 2x])
            void* item;
            DynPool_* pool = (DynPool_*)lbl_8054DB48;
            unsigned long q;
            for (q = 0; q < pool->count; q++) {
                void* it = ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[q])->po_AllocItem();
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
                unsigned long size = hdr + pool->perChunk * 0x28;
                unsigned long* tbl = fn_802CC540(0);
                char* h = lbl_804A807C;
                unsigned long ent = tbl ? tbl[AT(unsigned long, h, 0x388)] : 0;
                char* page = (char*)fn_800401B0(h, size, align, AT(unsigned long, h + ent * 0x2c, 0x3c));
                if (page != 0) {
                    TOOdynpool<BV_OOBox>::PoolHeader* ph = (TOOdynpool<BV_OOBox>::PoolHeader*)page;
                    char* items;
                    unsigned long cnt = pool->perChunk;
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
                    for (unsigned long k = 0; k < cnt - 1; k++) {
                        *(unsigned long*)it = k + 1;
                        it += 0x28;
                    }
                    *(long*)it = -1;
                }
                long ok;
                if (pool->data == 0 || pool->count == pool->cap) {
                    unsigned long mx = pool->cap;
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
                    if (c > pool->cap) {
                        fn_800179D0(pool, c);
                    }
                    pool->count = c;
                }
                unsigned long last = pool->count - 1;
                item = ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[last])->po_AllocItem();
            }
        got:
            if (item != 0) {
                item = __ct__8BV_OOBoxFRC10MTH_tt_Box(item, &acc);
            }
            bv28 = item;
        } else {
            ((VIFBV_*)bv28)->SetBox(acc);
        }
    } else if (bv28 != 0) {
        Release__17BV_BoundingVolumeFv(bv28);
        bv28 = 0;
    }
    return bv28;
}

// ---- 8016A84C: push the owner's display matrix into every visual and instance ----
void VIF::UpdateDisplayMatrix() {
    MTH_tt_TrMatrix tmp_;
    CheckVisualInstance();
    for (unsigned long i = 0; i < count20; i++) {
        void* inst;
        unsigned long j;
        void* src = vis24[i].src;
        SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(src, fn_8006D108(src18, 1, 1));
        if ((flags04 & 0x10000) != 0) {
            inst = vis24[i].inst;
            if (inst != 0) {
                SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(inst, fn_8006D108(src18, 1, 1));
            }
        } else {
            for (j = 0; j < vis24[i].n; j++) {
                inst = vis24[i].recs[j].inst;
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
extern "C" void fn_8016AAEC(VIF* self, unsigned long vi, unsigned long set, unsigned long clr) {
    void** p = vi < self->count20 ? (void**)((char*)self->vis24 + vi * 0x18) : 0;
    if (p != 0 && *p != 0) {
        AT(unsigned long, *p, 0x14) |= set;
        AT(unsigned long, *p, 0x14) &= ~clr;
    }
    VIF_tt_Visual_* e = &self->vis24[vi];
    unsigned long cnt = e->n;
    VIF_tt_Instance_* rec = e->recs;
    for (unsigned long k = 0; k < cnt; k++, rec++) {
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

// NONMATCHING: 98.2% register allocation in the decrease-key sift (logic verified)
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
        heap.count--;
        heap.keys[0] = heap.keys[heap.count];
        heap.vals[0] = heap.vals[heap.count];
        heap.build(0);
        unsigned long k = 0;
        COB_tt_NavRoutingNodeDijkstra_* d = &dj[node];
        d->inHeap = 0;
        const COB_tt_NavRoutingNode_* nd = &nodes[node];
        do {
            unsigned long nb = nd->adj[k];
            if (nb != 0xFFFF && d->parent != nb) {
                unsigned long w8 = nd->adjB[k];
                COB_tt_NavRoutingNodeDijkstra_* t = &dj[nb];
                unsigned long nc = d->cost;
                nc += w8;
                if ((t->inHeap | t->closed) == 0 || nc < t->cost) {
                    // 2-bit exit edge of nb in the routing row
                    unsigned long w = nb >> 4;
                    unsigned long shift = (nb - (w << 4)) * 2;
                    unsigned long v = nd->bits >> (k * 2);
                    row[w] &= ~(3 << shift);
                    row[w] |= (v & 3) << shift;
                    t->parent = (unsigned short)node;
                    t->cost = nc;
                    if (t->inHeap != 0) {
                        // decrease-key: find nb in the heap and sift it up
                        unsigned long key = t->cost;
                        unsigned long i;
                        for (i = 0; i < heap.count; i++) {
                            if (heap.vals[i] == nb) {
                                break;
                            }
                        }
                        unsigned long p = (i - 1) >> 1;
                        while (i != 0 && heap.keys[p] > key) {
                            heap.keys[i] = heap.keys[p];
                            heap.vals[i] = heap.vals[p];
                            i = p;
                            p = (p - 1) >> 1;
                        }
                        heap.keys[i] = key;
                        heap.vals[i] = nb;
                    } else {
                        t->inHeap = 1;
                        heap.Insert(t->cost, nb);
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
template <class T> void TOObheap<T>::build(T i) {
    unsigned long l = i * 2 + 1;
    unsigned long r = l + 1;
    unsigned long m;
    if (l < count && keys[l] < keys[i]) {
        m = l;
    } else {
        m = i;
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
