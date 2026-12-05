// VIF mesh list (K3D_MeshList instance records) and heap helpers, 0x801A53AC-0x801A6538 (part of a larger TU).
#include "LyN/lyn.h"

struct K3D_VisualInstance;
struct VIF_tt_Visual_;
struct K3D_MeshList;
struct MTH_tt_TrMatrix;
struct HeapDesc_ { char pad00[0x24]; unsigned long pool; };

// Instance record of a visual: 0xA0 bytes. Records are addressed both by owner id and by matrix slot.
struct MeshRec {
    unsigned long flags;             // +0x00 bit 0 = not drawn
    char m[0x8C];                    // +0x04 MTH_tt_TrMatrix copied to the list
    char pad90[4];
    K3D_VisualInstance* inst;        // +0x94
    long slot;                       // +0x98 matrix slot (-1 = none)
    long owner;                      // +0x9C owner (record) index
};

struct K3D_MeshList {
    char pad00[0x20];
    unsigned long cap;               // +0x20
    unsigned long count;             // +0x24
    char* matrices;                  // +0x28, stride 0x34 per slot, +0x30 = 0xFF7F7F7F
    char pad2c[8];
    void* unk34;                     // +0x34
    void Enlarge(unsigned long n);
    void SetInstanceMatrix(unsigned long slot, MTH_tt_TrMatrix* m);
};

struct VIF_tt_Visual_ {
    void* src;                       // +0x00 source K3D_VisualInstance
    char pad04[4];
    unsigned long n;                 // +0x08 number of records
    MeshRec* recs;                   // +0x0C
    K3D_MeshList* list;              // +0x10
    K3D_VisualInstance* inst;        // +0x14
};

struct VIF {
    char pad00[4];
    unsigned long flags04;           // +0x04 bit 0x10000 = mesh list must be rebuilt
    char pad08[0x10];
    void* src18;                     // +0x18 source graphic object (flags at +0x18, matrix at +0)
    void MeshList_Create(VIF_tt_Visual_* vis, unsigned long n);
    void MeshList_AdaptSize(VIF_tt_Visual_* vis, unsigned long n);
    void MeshList_Check(VIF_tt_Visual_* vis);
    void DestroyInstance(K3D_VisualInstance* inst);
};

extern char lbl_804A807C[0x480];     // K3D heap
extern void* lbl_8054DFA8;           // cached helper object (fn_801A5CD4)

extern "C" HeapDesc_* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long pool);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long pool);
extern "C" void fn_8041E424(void* a, long b, long c, long d, long e);
extern "C" void fn_801A5B6C(VIF* self, VIF_tt_Visual_* vis, unsigned long index);
extern "C" void fn_801A5C30(VIF* self, VIF_tt_Visual_* vis, unsigned long index);
extern "C" void* fn_801A5CD4();
extern "C" void* fn_801A5D38(void** p);

// ---- 801A53AC ----
// Virtual slot helper: byte offset in the vtable (vptr at 0, first virtual at 8).
#define VFN(obj, off) (((void**)*(void**)(obj))[(off) / 4])

struct DynPool_ { void** data; unsigned long count; unsigned long cap; unsigned long perChunk; unsigned long align; };
struct PoolBlk_ { unsigned long link; unsigned long perChunk; unsigned long used; char* items; };

extern "C" void* __ct__12K3D_MeshListFv(void* p);
extern "C" void* __ct__18K3D_VisualInstanceFv(void* p);
extern "C" void* __ct__11BV_InfiniteFv(void* p);
extern "C" void Init__12K3D_MeshListFUlQ212K3D_MeshList19eInstanceColorUsageUlUl(void* list, unsigned long n, long usage, unsigned long a, unsigned long b);
extern "C" void Duplicate__18K3D_VisualInstanceFRC18K3D_VisualInstance(void* inst, void* src);
extern "C" void SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(void* inst, void* bv);
extern "C" void Release__17BV_BoundingVolumeFv(void* bv);
extern "C" void SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(void* inst, void* m);
extern "C" void fn_801109FC(void* a, long b, long c);
extern "C" void fn_8021DCF0(void* scene, void* inst);
extern "C" void RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(void* scene, void* inst, const unsigned short* p, unsigned short f);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void* fn_80168918(void* blk);
template<class T> struct TOOdynpool { struct PoolHeader { void* po_AllocItem(); }; };
struct BV_Infinite;
extern "C" long fn_80168958(void* pool, unsigned long newcap);
extern "C" long fn_8001707C(void* pool, unsigned long newcap);
extern void* lbl_8054DF60;
extern void* lbl_8054DB40;
extern void* lbl_8054E090;

// NONMATCHING: 88% register allocation; loop layout and data[count-1] addressing differ
void VIF::MeshList_Create(VIF_tt_Visual_* vis, unsigned long n) {
    if (vis->list != 0) return;
    K3D_MeshList* list = (K3D_MeshList*)fn_800400DC(lbl_804A807C, 0x44, fn_80007368(lbl_804A807C)->pool);
    if (list) list = (K3D_MeshList*)__ct__12K3D_MeshListFv(list);
    vis->list = list;
    Init__12K3D_MeshListFUlQ212K3D_MeshList19eInstanceColorUsageUlUl(list, n, 0, 0, 1);
    vis->list->count = 0;
    void* a = *(void**)((char*)vis->src + 0xb8);
    vis->list->unk34 = ((void* (*)(void*, long))VFN(a, 0x10))(a, 0);
    ((void (*)(void*))VFN(vis->list, 0x20))(vis->list);

    // ---- first pool (K3D instances, stride 0x180) ----
    DynPool_* p1 = (DynPool_*)lbl_8054DF60;
    void* item = 0;
    unsigned long i;
    for (i = 0; i < p1->count; i++) {
        item = fn_80168918(p1->data[i]);
        if (item) break;
    }
    if (!item) {
        unsigned long align = p1->align;
        unsigned long r6 = 0x10 % align;
        unsigned long hdr = 0x10 + (r6 ? align - r6 : 0);
        unsigned long size = hdr + p1->perChunk * 0x180;
        PoolBlk_* blk = (PoolBlk_*)fn_800401B0(lbl_804A807C, size, align, fn_80007368(lbl_804A807C)->pool);
        if (blk) {
            blk->link = 0;
            blk->perChunk = p1->perChunk;
            blk->used = 0;
            char* it = (char*)blk + hdr;
            blk->items = it ? it : (char*)blk + 0x10;
            char* q = blk->items;
            unsigned long cnt = p1->perChunk - 1;
            for (unsigned long k = 0; k < cnt; k++) {
                *(unsigned long*)q = k + 1;
                q += 0x180;
            }
            *(long*)q = -1;
        }
        long ok;
        if (p1->data == 0 || p1->count == p1->cap) {
            unsigned long nc = ((p1->cap * 3) >> 1) + 4;
            unsigned long c2 = p1->cap * 2;
            if (nc > c2) nc = c2;
            if (nc < 4) nc = 4;
            ok = fn_80168958(p1, nc);
        } else {
            ok = 1;
        }
        if (ok) {
            p1->data[p1->count] = blk;
            unsigned long nc2 = p1->count + 1;
            if (nc2 > p1->cap) fn_80168958(p1, nc2);
            p1->count = nc2;
        }
        item = fn_80168918(p1->data[p1->count - 1]);
    }
    if (item) item = __ct__18K3D_VisualInstanceFv(item);
    vis->inst = (K3D_VisualInstance*)item;

    Duplicate__18K3D_VisualInstanceFRC18K3D_VisualInstance(vis->inst, vis->src);
    if (*(void**)((char*)vis->inst + 0xb8)) {
        void* o = *(void**)((char*)vis->inst + 0xb8);
        ((void (*)(void*, long))VFN(o, 0x2c))(o, 0);
    }
    *(void**)((char*)vis->inst + 0xb8) = vis->list;
    if (*(void**)((char*)vis->inst + 0xb8)) {
        void* o = *(void**)((char*)vis->inst + 0xb8);
        ((void (*)(void*, long))VFN(o, 0x2c))(o, 1);
    }
    if (*(void**)((char*)vis->inst + 0xc0)) {
        LOA_AddRefToAddress__FPvl(*(void**)((char*)vis->inst + 0xc0), 1);
    }

    // ---- second pool (BV_Infinite items, stride 0x10) ----
    DynPool_* p2 = (DynPool_*)lbl_8054DB40;
    void* bvItem = 0;
    for (i = 0; i < p2->count; i++) {
        bvItem = ((TOOdynpool<BV_Infinite>::PoolHeader*)p2->data[i])->po_AllocItem();
        if (bvItem) break;
    }
    if (!bvItem) {
        unsigned long align = p2->align;
        unsigned long r6 = 0x10 % align;
        unsigned long hdr = 0x10 + (r6 ? align - r6 : 0);
        unsigned long size = hdr + p2->perChunk * 0x10;
        PoolBlk_* blk = (PoolBlk_*)fn_800401B0(lbl_804A807C, size, align, fn_80007368(lbl_804A807C)->pool);
        if (blk) {
            blk->link = 0;
            blk->perChunk = p2->perChunk;
            blk->used = 0;
            char* it = (char*)blk + hdr;
            blk->items = it ? it : (char*)blk + 0x10;
            char* q = blk->items;
            unsigned long cnt = p2->perChunk - 1;
            for (unsigned long k = 0; k < cnt; k++) {
                *(unsigned long*)q = k + 1;
                q += 0x10;
            }
            *(long*)q = -1;
        }
        long ok;
        if (p2->data == 0 || p2->count == p2->cap) {
            unsigned long nc = ((p2->cap * 3) >> 1) + 4;
            unsigned long c2 = p2->cap * 2;
            if (nc > c2) nc = c2;
            if (nc < 4) nc = 4;
            ok = fn_8001707C(p2, nc);
        } else {
            ok = 1;
        }
        if (ok) {
            p2->data[p2->count] = blk;
            unsigned long nc2 = p2->count + 1;
            if (nc2 > p2->cap) fn_8001707C(p2, nc2);
            p2->count = nc2;
        }
        bvItem = ((TOOdynpool<BV_Infinite>::PoolHeader*)p2->data[p2->count - 1])->po_AllocItem();
    }
    void* bv = bvItem;
    if (bvItem) bv = __ct__11BV_InfiniteFv(bvItem);
    SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(vis->inst, bv);
    Release__17BV_BoundingVolumeFv(bv);

    if (*(unsigned long*)((char*)src18 + 0x18) & 0x08000000) fn_801109FC(src18, 1, 1);
    SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(vis->inst, *(void**)src18);
    void* lst = vis->list;
    *(void**)((char*)vis->inst + 0x10) = ((void* (*)(void*, long, void*))VFN(lst, 0x4c))(lst, 0, *(void**)((char*)vis->inst + 0xc0));

    bool visible = false;
    if ((*(unsigned long*)((char*)src18 + 0x18) & 0x800) && (flags04 & 8)) visible = true;
    if (visible && (*(unsigned long*)((char*)src18 + 0x18) & 0x800000)) {
        fn_8021DCF0(*(void**)((char*)lbl_8054E090 + 0x10), vis->inst);
    }
    if (visible) {
        RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(*(void**)((char*)lbl_8054E090 + 0x10), vis->inst, (const unsigned short*)((char*)src18 + 0x64), (unsigned short)(unsigned char)*((char*)src18 + 0x74));
    }
}

// ---- 801A5950 ----
void VIF::MeshList_AdaptSize(VIF_tt_Visual_* vis, unsigned long n) {
    if (vis->list == 0) {
        MeshList_Create(vis, n);
        return;
    }
    if (vis->list->cap >= n) return;
    vis->list->Enlarge(n);
}

// ---- 801A597C ----
// NONMATCHING: 98.8% register allocation (loop pointer and this/vis registers)
void VIF::MeshList_Check(VIF_tt_Visual_* vis) {
    if (!(flags04 & 0x10000)) return;
    if (vis->n == 0) {
        if (vis->list) vis->list->count = 0;
        return;
    }
    MeshList_AdaptSize(vis, vis->n);
    char* mats = vis->list->matrices;
    if (mats == 0) return;
    unsigned long k = 0;
    MeshRec* r = vis->recs;
    for (unsigned long i = 0; i < vis->n; i++, r++) {
        if (r->inst) {
            DestroyInstance(r->inst);
            r->inst = 0;
        }
        if (r->flags & 1) {
            r->slot = -1;
            r->owner = -1;
        } else {
            r->slot = k;
            vis->recs[i].owner = i;
            vis->list->SetInstanceMatrix(k, (MTH_tt_TrMatrix*)r->m);
            *(unsigned long*)(mats + k * 0x34 + 0x30) = 0xFF7F7F7F;
            k++;
        }
    }
    vis->list->count = k;
}

// ---- 801A5A9C ----
void K3D_MeshList::SetInstanceMatrix(unsigned long slot, MTH_tt_TrMatrix* m) {
    if (slot >= cap) return;
    const float* s = (const float*)m;
    // matrices is reloaded for every store (the target does the same: the stores may alias this)
    *(float*)(matrices + slot * 0x34 + 0x00) = s[0];
    *(float*)(matrices + slot * 0x34 + 0x04) = s[4];
    *(float*)(matrices + slot * 0x34 + 0x08) = s[8];
    *(float*)(matrices + slot * 0x34 + 0x10) = s[1];
    *(float*)(matrices + slot * 0x34 + 0x14) = s[5];
    *(float*)(matrices + slot * 0x34 + 0x18) = s[9];
    *(float*)(matrices + slot * 0x34 + 0x20) = s[2];
    *(float*)(matrices + slot * 0x34 + 0x24) = s[6];
    *(float*)(matrices + slot * 0x34 + 0x28) = s[10];
    *(float*)(matrices + slot * 0x34 + 0x0C) = s[32];
    *(float*)(matrices + slot * 0x34 + 0x1C) = s[33];
    *(float*)(matrices + slot * 0x34 + 0x2C) = s[34];
}

// ---- 801A5B6C ----
extern "C" void fn_801A5B6C(VIF* self, VIF_tt_Visual_* vis, unsigned long index) {
    if (vis->list == 0) {
        self->MeshList_Create(vis, 100);
    } else if (vis->list->cap < vis->n) {
        vis->list->Enlarge(vis->n + 100);
    }
    unsigned long slot = vis->list->count;
    vis->list->SetInstanceMatrix(slot, (MTH_tt_TrMatrix*)vis->recs[index].m);
    *(unsigned long*)(vis->list->matrices + slot * 0x34 + 0x30) = 0xFF7F7F7F;
    vis->recs[index].slot = slot;
    vis->recs[slot].owner = index;
    vis->list->count = slot + 1;
}

// ---- 801A5C30 ----
extern "C" void fn_801A5C30(VIF* self, VIF_tt_Visual_* vis, unsigned long index) {
    MeshRec* rec = &vis->recs[index];
    unsigned long last = vis->list->count - 1;
    unsigned long slot = rec->slot;
    long owner = vis->recs[last].owner;
    rec->slot = -1;
    if (index != (unsigned long)owner) {
        vis->recs[owner].slot = slot;
        vis->recs[slot].owner = owner;
    }
    vis->list->SetInstanceMatrix(slot, (MTH_tt_TrMatrix*)vis->recs[owner].m);
    vis->list->count = last;
}

// ---- 801A5CD4 ----
extern "C" void* fn_801A5CD4() {
    if (lbl_8054DFA8 == 0) {
        void* p = fn_800400DC(lbl_804A807C, 0xc, fn_80007368(lbl_804A807C)->pool);
        if (p != 0) {
            p = fn_801A5D38((void**)p);
        }
        lbl_8054DFA8 = p;
    }
    return lbl_8054DFA8;
}

// ---- 801A5D38 ----
extern "C" void* fn_801A5D38(void** p) {
    void* a = fn_800401B0(lbl_804A807C, 0x30, 0x10, fn_80007368(lbl_804A807C)->pool);
    p[0] = a;
    p[1] = 0;
    fn_8041E424(a, 1, 0, 0, 0);
    p[2] = fn_800401B0(lbl_804A807C, 0x20000, 0x10, fn_80007368(lbl_804A807C)->pool);
    return p;
}

// 801A5DCC (1448 bytes, paired-single blend loop over edgeAnim jobs) is not attempted yet.

// ---- 801A6374 (paired-single 16-byte copy: 4 floats) ----
extern "C" void fn_801A6374(void* d, const void* s) {
    register void* _d = d;
    register const void* _s = s;
    register unsigned long off = 8;
    register double b, a;
    asm {
        psq_lx a, 0, _s, 0, 0
        psq_lx b, _s, off, 0, 0
        psq_stx a, 0, _d, 0, 0
        psq_stx b, _d, off, 0, 0
    }
}

// ---- 801A638C (paired-single add) ----
extern "C" double fn_801A638C(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register double x, y, r;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        ps_add r, x, y
    }
    return r;
}

// ---- 801A639C (paired-single merge11) ----
extern "C" double fn_801A639C(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register double x, y, r;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        ps_merge11 r, x, y
    }
    return r;
}

// ---- 801A63AC (paired-single c - a*b) ----
extern "C" double fn_801A63AC(const void* a, const void* b, const void* c) {
    register const void* _a = a;
    register const void* _b = b;
    register const void* _c = c;
    register double x, y, z, r;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        psq_lx z, 0, _c, 0, 0
        ps_nmsub r, x, y, z
    }
    return r;
}

// ---- 801A63C0 (scalar product of the first floats) ----
// NONMATCHING: 97.5% fmuls operand register (f1 vs f2)
extern "C" float fn_801A63C0(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register float r;
    register double x, y;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        fmuls r, x, y
    }
    return r;
}

// ---- 801A63D0 (paired-single sub) ----
extern "C" double fn_801A63D0(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register double x, y, r;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        ps_sub r, x, y
    }
    return r;
}

// ---- 801A63E0 (paired-single mul) ----
extern "C" double fn_801A63E0(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register double x, y, r;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        ps_mul r, x, y
    }
    return r;
}

// ---- 801A63F0 (paired-single merge10) ----
extern "C" double fn_801A63F0(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register double x, y, r;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        ps_merge10 r, x, y
    }
    return r;
}

// ---- 801A6400 (paired-single merge00) ----
extern "C" double fn_801A6400(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register double x, y, r;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        ps_merge00 r, x, y
    }
    return r;
}

// ---- 801A6410 ----
struct RSOModule;
struct SCR;
typedef void* (*IADllCreateFn)(long);
struct IADllObj { virtual void v0(); virtual long v1(); virtual void v2(); virtual void v3(float); };
struct SCR_IADll_Manager {
    static SCR_IADll_Manager* oGet();
    RSOModule* LoadDll(const char* name, struct SCR_IADll* dll);
    void UnLoadDll(RSOModule* mod, struct SCR_IADll* dll);
};
struct SCR_IADll {
    SCR* scr;                        // +0x00 (0xC0DEC0DE after the constructor)
    RSOModule* module;               // +0x04
    IADllCreateFn create;            // +0x08
    IADllObj* obj;                   // +0x0C
    SCR_IADll();
    void Init(SCR* s);
    void ReInit(SCR* s);
    void LoadDll();
    void UnloadDll();
};
extern "C" IADllCreateFn fn_8019A048(RSOModule* module, const char* name);

SCR_IADll::SCR_IADll() {
    scr = (SCR*)0xC0DEC0DE;
}

// ---- 801A6420 ----
void SCR_IADll::Init(SCR* s) {
    scr = s;
    module = 0;
    create = 0;
    obj = 0;
}

// ---- 801A6438 ----
void SCR_IADll::ReInit(SCR* s) {
    scr = s;
    if (*(char*)(*(char**)((char*)s + 0x24) + 0x4c) != 0) {
        LoadDll();
    }
    if (obj) {
        obj->v2();
    }
}

// ---- 801A6498 ----
extern "C" void fn_801A6498(SCR_IADll* p) {
    p->UnloadDll();
}

// ---- 801A649C ----
void SCR_IADll::LoadDll() {
    if (module) return;
    module = SCR_IADll_Manager::oGet()->LoadDll(*(char**)((char*)scr + 0x24) + 0x4c, this);
    if (module) {
        create = fn_8019A048(module, *(char**)((char*)scr + 0x24) + 0xcc);
        if (create) {
            obj = (IADllObj*)create(0);
        }
        if (obj) {
            ((SCR**)obj)[1] = scr;
        }
    }
}

// ---- 801A6538 ----
void SCR_IADll::UnloadDll() {
    if (module) {
        SCR_IADll_Manager::oGet()->UnLoadDll(module, this);
    }
}
