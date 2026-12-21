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
    // vtable: vptr at +0, slot k at 8 + 4*k
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(long a);                       // 0x10 (called on the source mesh, result -> +0x34)
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();                              // 0x20
    virtual void vf7();
    virtual void vf8();
    virtual void vf9(void* inst, long ref);          // 0x2C (instance, 0 = unlink / 1 = link)
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void* vf17(long a, void* b);             // 0x4C
    char pad04[0x1c];
    unsigned long cap;               // +0x20
    unsigned long count;             // +0x24
    char* matrices;                  // +0x28, stride 0x34 per slot, +0x30 = 0xFF7F7F7F
    char pad2c[8];
    void* unk34;                     // +0x34
    char pad38[0xc];
    K3D_MeshList();
    void* operator new(unsigned long size);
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
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long capacity;   // 0x04
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
        inline PoolHeader(T* buf, unsigned long cnt);       // builds the free list 0, 1, .., cnt-1, -1
        static void* operator new(unsigned long, void* p) { return p; }
        inline bool b_FreeItem(T* p);                       // false when p is not in this page
    };
    PoolHeader** pages;       // 0x00
    unsigned long count;      // 0x04
    unsigned long capacity;   // 0x08
    unsigned long perPage;    // 0x0C
    unsigned long align;      // 0x10
    inline T* po_Alloc();     // operator new of the pooled class
    inline void FreeItem(T* p);   // operator delete of the pooled class
};
struct BV_Infinite;
extern "C" long fn_80168958(void* pool, unsigned long newcap);
extern "C" long fn_8001707C(void* pool, unsigned long newcap);
extern void* lbl_8054DF60;
extern void* lbl_8054DB40;
extern void* lbl_8054E090;

inline void* K3D_MeshList::operator new(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, fn_80007368(lbl_804A807C)->pool);
}

// TOOdynpool<T>::po_Alloc (the pooled class's operator new): an item from the first page with a free one, otherwise
// a new page (header padded to the pool alignment + perPage items) on the K3D heap, its PoolHeader constructed in
// place (free list 0, 1, .., n-1, -1) and appended to the page vector (grow x1.5+4, at most x2, at least 4).
// The original nests inline functions (heap wrapper, PoolHeader constructor in po_Alloc, po_Alloc in operator new);
// CodeWarrior inlines nested functions with branches/loops only inside an always_inline region, which covers the
// helpers and their caller. Locals are declared up front in the order the allocator needs; the constructor's
// first argument is the named local `buf` (an argument held in a named local of po_Alloc gives the original
// argument registers, r4 = buf / r5 = n). Same text in every unit (math_8025C6F0.cpp form): shared-header material.
#pragma push
#pragma always_inline on
inline void* K3D_HeapAlloc(void* heap, unsigned long size, unsigned long align) {
    return fn_800401B0(heap, size, align, *(unsigned long*)((char*)fn_80007368(heap) + 0x24));
}
template <> inline TOOdynpool<K3D_VisualInstance>::PoolHeader::PoolHeader(K3D_VisualInstance* buf, unsigned long cnt) {
    unsigned long k;
    char* it;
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
template <> inline K3D_VisualInstance* TOOdynpool<K3D_VisualInstance>::po_Alloc() {
    unsigned long al;
    unsigned long hdr;
    void* page;
    unsigned long size;
    unsigned long c;
    unsigned long i;
    unsigned long rem;
    K3D_VisualInstance* buf;
    PoolHeader* ph;
    unsigned long last;
    for (i = 0; i < count; i++) {
        K3D_VisualInstance* p = (K3D_VisualInstance*)fn_80168918(pages[i]);
        if (p != 0) {
            return p;
        }
    }
    al = align;
    rem = 0x10 % al;
    hdr = ((rem != 0) ? al - rem : 0) + 0x10;
    size = hdr + perPage * 0x180;
    page = K3D_HeapAlloc(lbl_804A807C, size, al);
    ph = new (page) PoolHeader(buf = (K3D_VisualInstance*)((char*)page + hdr), perPage);
    long ok;
    if (pages == 0 || count == capacity) {
        unsigned long want = (capacity * 3) / 2 + 4;
        if (want > capacity * 2) {
            want = capacity * 2;
        }
        if (want < 4) {
            want = 4;
        }
        ok = fn_80168958(this, want);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pages[count] = ph;
        c = count + 1;
        if (c > capacity) {
            fn_80168958(this, c);
        }
        count = c;
    }
    last = count - 1;
    return (K3D_VisualInstance*)fn_80168918(pages[last]);
}
template <> inline TOOdynpool<BV_Infinite>::PoolHeader::PoolHeader(BV_Infinite* buf, unsigned long cnt) {
    unsigned long k;
    char* it;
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
        it += 0x10;
    }
    *(long*)it = -1;
}
template <> inline BV_Infinite* TOOdynpool<BV_Infinite>::po_Alloc() {
    unsigned long al;
    unsigned long hdr;
    void* page;
    unsigned long size;
    unsigned long c;
    unsigned long i;
    unsigned long rem;
    BV_Infinite* buf;
    PoolHeader* ph;
    unsigned long last;
    for (i = 0; i < count; i++) {
        BV_Infinite* p = pages[i]->po_AllocItem();
        if (p != 0) {
            return p;
        }
    }
    al = align;
    rem = 0x10 % al;
    hdr = ((rem != 0) ? al - rem : 0) + 0x10;
    size = hdr + perPage * 0x10;
    page = K3D_HeapAlloc(lbl_804A807C, size, al);
    ph = new (page) PoolHeader(buf = (BV_Infinite*)((char*)page + hdr), perPage);
    long ok;
    if (pages == 0 || count == capacity) {
        unsigned long want = (capacity * 3) / 2 + 4;
        if (want > capacity * 2) {
            want = capacity * 2;
        }
        if (want < 4) {
            want = 4;
        }
        ok = fn_8001707C(this, want);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pages[count] = ph;
        c = count + 1;
        if (c > capacity) {
            fn_8001707C(this, c);
        }
        count = c;
    }
    last = count - 1;
    return pages[last]->po_AllocItem();
}
// K3D_VisualInstance::operator new: the visual-instance pool at lbl_8054DF60.
inline void* K3D_NewVisualInstance() {
    return ((TOOdynpool<K3D_VisualInstance>*)lbl_8054DF60)->po_Alloc();
}
// BV_Infinite::operator new: the pool at lbl_8054DB40.
inline void* K3D_NewBVInfinite() {
    return ((TOOdynpool<BV_Infinite>*)lbl_8054DB40)->po_Alloc();
}

// NONMATCHING: 99.6% register numbering only: in the K3D_VisualInstance pool allocation the page-scan index / size /
// count share r26 and align r25, hdr r27 in the target (r25 / r27 / r26 here); local orders tried; logic verified
void VIF::MeshList_Create(VIF_tt_Visual_* vis, unsigned long n) {
    void* item;
    void* bvItem;
    if (vis->list != 0) return;
    vis->list = new K3D_MeshList;
    Init__12K3D_MeshListFUlQ212K3D_MeshList19eInstanceColorUsageUlUl(vis->list, n, 0, 0, 1);
    vis->list->count = 0;
    void* x = (*(K3D_MeshList**)((char*)vis->src + 0xb8))->vf2(0);
    K3D_MeshList* l = vis->list;
    l->unk34 = x;
    l->vf6();

    item = K3D_NewVisualInstance();
    if (item) item = __ct__18K3D_VisualInstanceFv(item);
    vis->inst = (K3D_VisualInstance*)item;

    Duplicate__18K3D_VisualInstanceFRC18K3D_VisualInstance(vis->inst, vis->src);
    if (*(K3D_MeshList**)((char*)vis->inst + 0xb8)) {
        (*(K3D_MeshList**)((char*)vis->inst + 0xb8))->vf9(vis->inst, 0);
    }
    *(K3D_MeshList**)((char*)vis->inst + 0xb8) = vis->list;
    if (*(K3D_MeshList**)((char*)vis->inst + 0xb8)) {
        (*(K3D_MeshList**)((char*)vis->inst + 0xb8))->vf9(vis->inst, 1);
    }
    if (*(void**)((char*)vis->inst + 0xc0)) {
        LOA_AddRefToAddress__FPvl(*(void**)((char*)vis->inst + 0xc0), 1);
    }

    bvItem = K3D_NewBVInfinite();
    void* bv = bvItem;
    if (bvItem) bv = __ct__11BV_InfiniteFv(bvItem);
    SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(vis->inst, bv);
    Release__17BV_BoundingVolumeFv(bv);

    void* s = src18;
    if (*(unsigned long*)((char*)s + 0x18) & 0x08000000) fn_801109FC(s, 1, 1);
    SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(vis->inst, *(void**)s);
    *(void**)((char*)vis->inst + 0x10) = vis->list->vf17(0, *(void**)((char*)vis->inst + 0xc0));

    bool visible = false;
    unsigned long f = *(unsigned long*)((char*)src18 + 0x18);
    if ((f & 0x800) && (flags04 & 8)) visible = true;
    bool shadow = visible && (f & 0x800000);
    if (shadow) {
        fn_8021DCF0(*(void**)((char*)lbl_8054E090 + 0x10), vis->inst);
    }
    if (visible) {
        RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(*(void**)((char*)lbl_8054E090 + 0x10), vis->inst, (const unsigned short*)((char*)src18 + 0x64), (unsigned short)*((unsigned char*)((char*)src18 + 0x74)));
    }
}
#pragma pop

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
// NONMATCHING: 99.3% only the registers of the two strength-reduced offsets (i * 0xa0 / k * 0x34) are swapped
void VIF::MeshList_Check(VIF_tt_Visual_* vis) {
    char* mats;
    unsigned long i;
    MeshRec* r;
    unsigned long k;
    if (!(flags04 & 0x10000)) return;
    if (vis->n == 0) {
        if (vis->list) vis->list->count = 0;
        return;
    }
    MeshList_AdaptSize(vis, vis->n);
    mats = vis->list->matrices;
    if (mats == 0) return;
    k = 0;
    r = vis->recs;
    for (i = 0; i < vis->n; i++, r++) {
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

// ---- 801A5DCC ----
// edgeAnim pose blend: evaluates the blend tree of a skeleton, then rebuilds the world matrix of each joint's
// object from the blended pose (quaternion -> rotation rows, translation, scale). The math uses the paired-single
// type __vec2x32float__ (the compiler emits psq_lx/psq_stx for its loads and stores); the helpers below contain asm
// and stay out of line.
typedef __vec2x32float__ EAv2;

extern "C" void fn_801A6374(void* d, const void* s);
extern "C" EAv2 fn_801A638C(const void* a, const void* b);
extern "C" EAv2 fn_801A639C(const void* a, const void* b);
extern "C" EAv2 fn_801A63AC(const void* a, const void* b, const void* c);
extern "C" EAv2 fn_801A63C0(const void* a, const void* b);
extern "C" EAv2 fn_801A63D0(const void* a, const void* b);
extern "C" EAv2 fn_801A63E0(const void* a, const void* b);
extern "C" EAv2 fn_801A63F0(const void* a, const void* b);
extern "C" EAv2 fn_801A6400(const void* a, const void* b);
extern "C" void* fn_801201AC(void* list);
extern "C" void fn_800FA860(void* skl);
extern "C" float fn_80016250(float x);
extern "C" void fn_80015FD4(void* out, const void* in, float s);
extern "C" void AddToListObjectsMatrixChange__3ViDFP3OBJUl(void* vid, void* o);
extern "C" void fn_80072608(void* vid, void* o);
extern "C" void edgeAnimSpuInitialize(void* ctx, void* a, unsigned long z, void* b, unsigned long big, unsigned short c, unsigned short d, unsigned long e, unsigned long f);
extern "C" void edgeAnimProcessBlendTree(void* ctx, unsigned short a, unsigned long b, unsigned long c, void* leaves, unsigned long n, void* blob, unsigned long e, unsigned long f, unsigned long g, unsigned long h);
extern "C" void edgeAnimPoseStackGetPose(void* ctx, void** out, unsigned long idx);
extern char* lbl_8054DD84;                  // ViD singleton
extern long lbl_8054DE40;                   // enable flag
extern float lbl_8054F060;
extern float lbl_8054F078;
extern float lbl_8054F238;
extern char lbl_8054D098[16];               // constant pair

struct EALList_ { char* base; unsigned long stride; };
struct EASkl_ {                             // SKL fields used here
    char p00[0x20];
    EALList_* p20;                          // 0x20: joint record list (base +0, stride +4)
    char* p24;                              // 0x24: OBJ slots
    unsigned long u28;                      // 0x28: slot stride
    char p2c[0x44];
    unsigned long u70;                      // 0x70: skip threshold
};
struct EABlob_ { char p0[0xc]; unsigned short n0c; unsigned short n0e; };
struct EABlendItem_ { void* leaf; unsigned short n; short z; float w; unsigned long zero; };
struct EAOwner_ {                           // OBJ fields used here
    void* p0;                               // 0x00 parent object (flags at 0x8C)
    char p4[4];
    void* p8;                               // 0x08 hie link: +0x0C = world matrix block (0x40..0x7F matrix, 0x80 pos, 0x8C flags)
    char pc[4];
    unsigned long f10;                      // 0x10
    char p14[4];
    unsigned long f18;                      // 0x18
    char p1c[0x78];
    void* p94;                              // 0x94
};

// NONMATCHING: 97.6% GPR coloring (skl r31 in the target, i/pm share the arg registers); the target's frame has the
// 32-byte block at sp+0x90 BELOW the blend item (two dead EAv2 slots), ours sorts that struct above it; logic verified block by block
extern "C" void fn_801A5DCC(void* arg0, EASkl_* skl, void* arg2, float farg0) {
    char ctx[0x58];
    EAv2 mat[8];                            // rows 0-2 (rotation) and 3 (translation), two pairs per row
    struct { void* p; char pad[0x1c]; } pose;   // the target gives the pose pointer a 0x20 slot (sp+0xC0)
    EABlendItem_ item;
    struct { EAv2 g90, t98, ta0, ga8; } qq;     // the target's 32-byte block at sp+0x90 (only the middle two are written)
    EAv2 t88, t80, t78, t70, t68, t60, t58, t50, t48, t40, t38, t30, t28, t20, t18;
    EABlob_* blob;
    char* pm;
    long i;

    blob = (EABlob_*)fn_801201AC(skl->p20);
    item.n = *(unsigned short*)((char*)arg2 + 0xc);
    item.leaf = arg2;
    item.w = farg0;
    item.z = 0;
    item.zero = 0;
    edgeAnimSpuInitialize(ctx, *(void**)arg0, 0, *(void**)((char*)arg0 + 8), 0x20000, blob->n0c, blob->n0e, 0x2000, 0);
    edgeAnimProcessBlendTree(ctx, 0x8000, 0, 0, &item, 1, blob, 0, 0, 0, 0);
    edgeAnimPoseStackGetPose(ctx, &pose.p, 0);
    pm = (char*)pose.p + 0x30;
    float c2, c1, c0;
    c0 = lbl_8054F060;
    c1 = lbl_8054F078;
    c2 = lbl_8054F238;

    for (i = 1; i < blob->n0c; i++, pm += 0x30) {
        if (lbl_8054DE40 != 0 &&
            (unsigned long)*(unsigned short*)(skl->p20->base + i * skl->p20->stride + 6) > skl->u70) {
            continue;
        }
        fn_801A6374(&mat[6], pm + 0x10);
        t18 = fn_801A638C(pm, pm);
        t20 = fn_801A638C(pm + 8, pm + 8);
        t28 = *(EAv2*)lbl_8054D098;
        t30 = fn_801A639C(&t28, &t28);
        t38 = fn_801A63AC(&t18, pm, &t30);
        t40 = fn_801A63C0(&t20, pm + 8);
        t48 = fn_801A63D0(&t38, &t40);
        t50 = fn_801A63C0(&t18, pm);
        t38 = fn_801A63D0(&t38, &t50);
        {
            register EAv2 m = fn_801A63E0(pm, &t20);
            register EAv2 s;
            asm { ps_sum1 s, m, m, m }
            t58 = m;
            t60 = s;
        }
        t80 = fn_801A63F0(&t58, &t58);
        t58 = fn_801A63D0(&t58, &t80);
        t88 = fn_801A63F0(pm, pm + 8);
        t68 = fn_801A63E0(&t18, &t88);
        {
            register EAv2 mg = fn_801A63F0(pm + 8, pm);
            register EAv2 a0 = t20;
            register EAv2 a2 = t68;
            register EAv2 r;
            t70 = mg;
            asm { ps_madd r, a0, mg, a2 }
            t78 = r;
        }
        t68 = fn_801A63AC(&t20, &t70, &t68);
        mat[0] = fn_801A63F0(&t48, &t78);
        mat[1] = fn_801A6400(&t58, &t28);
        mat[2] = fn_801A6400(&t68, &t48);
        mat[3] = fn_801A63F0(&t78, &t28);
        mat[4] = fn_801A639C(&t60, &t68);
        mat[5] = fn_801A63F0(&t38, &t28);
        {
            EAv2* sc = (EAv2*)(pm + 0x20);
            *(volatile EAv2*)&qq.ta0 = sc[0];
            *(volatile EAv2*)&qq.t98 = sc[1];
        }

        EAOwner_* o = *(EAOwner_**)(skl->p24 + i * skl->u28);
        char* n = o->p8 ? *(char**)((char*)o->p8 + 0xc) : 0;
        char* r20 = n + 0x40;
        fn_801A6374(n + 0x80, &mat[6]);
        ((EAv2*)r20)[0] = mat[0];
        ((EAv2*)r20)[1] = mat[1];
        fn_801A6374(r20 + 0x10, &mat[2]);
        fn_801A6374(r20 + 0x20, &mat[4]);
        *(float*)(r20 + 0xc) = c0;
        *(float*)(r20 + 0x1c) = c0;
        *(float*)(r20 + 0x2c) = c0;
        *(float*)(r20 + 0x3c) = c1;
        *(float*)(r20 + 0x38) = c0;
        *(float*)(r20 + 0x34) = c0;
        *(float*)(r20 + 0x30) = c0;

        float sz, sy, sx;
        sx = *(float*)(pm + 0x20);
        sz = *(float*)(pm + 0x28);
        sy = *(float*)(pm + 0x24);
        if (fn_80016250(sx - c1) < c2 && fn_80016250(sy - c1) < c2 && fn_80016250(sz - c1) < c2) {
            register char* m = n;
            register EAv2 a, b;
            asm {
                psq_l b, 0x48(m), 0, 0
                psq_l a, 0x40(m), 0, 0
                psq_st a, 0x00(m), 0, 0
                psq_st b, 0x08(m), 0, 0
                psq_l b, 0x58(m), 0, 0
                psq_l a, 0x50(m), 0, 0
                psq_st a, 0x10(m), 0, 0
                psq_st b, 0x18(m), 0, 0
                psq_l b, 0x68(m), 0, 0
                psq_l a, 0x60(m), 0, 0
                psq_st a, 0x20(m), 0, 0
                psq_st b, 0x28(m), 0, 0
                psq_l b, 0x78(m), 0, 0
                psq_l a, 0x70(m), 0, 0
                psq_st a, 0x30(m), 0, 0
                psq_st b, 0x38(m), 0, 0
            }
            *(unsigned long*)(n + 0x8c) &= ~1UL;
        } else {
            r20 = n + 0x40;
            fn_80015FD4(n, r20, sx);
            fn_80015FD4(n + 0x10, r20 + 0x10, sy);
            fn_80015FD4(n + 0x20, r20 + 0x20, sz);
            *(unsigned long*)(n + 0x8c) |= 1UL;
        }

        o->f10 &= 0xFFFFFAAA;
        o->f18 |= 0x08000000;
        unsigned long v5 = (*(unsigned long*)(n + 0x8c) & 1) != 0;
        if (v5 == 0) v5 = (*(unsigned long*)((char*)o->p0 + 0x8c) & 1) != 0;
        if ((o->f18 & 0x400) == 0) {
            AddToListObjectsMatrixChange__3ViDFP3OBJUl(lbl_8054DD84, o);
        } else if (v5 != 0) {
            o->f18 |= 0x200;
        }
        if (o->p94 != 0 && (o->f18 & 0x40) == 0) {
            fn_80072608(lbl_8054DD84, o);
        }
    }
    fn_800FA860(skl);
}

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
extern "C" EAv2 fn_801A638C(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register EAv2 x, y, r;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        ps_add r, x, y
    }
    return r;
}

// ---- 801A639C (paired-single merge11) ----
extern "C" EAv2 fn_801A639C(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register EAv2 x, y, r;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        ps_merge11 r, x, y
    }
    return r;
}

// ---- 801A63AC (paired-single c - a*b) ----
extern "C" EAv2 fn_801A63AC(const void* a, const void* b, const void* c) {
    register const void* _a = a;
    register const void* _b = b;
    register const void* _c = c;
    register EAv2 x, y, z, r;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        psq_lx z, 0, _c, 0, 0
        ps_nmsub r, x, y, z
    }
    return r;
}

// ---- 801A63C0 (scalar product of the first floats) ----
extern "C" EAv2 fn_801A63C0(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register EAv2 r;
    register EAv2 x, y;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        fmuls r, x, y
    }
    return r;
}

// ---- 801A63D0 (paired-single sub) ----
extern "C" EAv2 fn_801A63D0(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register EAv2 x, y, r;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        ps_sub r, x, y
    }
    return r;
}

// ---- 801A63E0 (paired-single mul) ----
extern "C" EAv2 fn_801A63E0(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register EAv2 x, y, r;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        ps_mul r, x, y
    }
    return r;
}

// ---- 801A63F0 (paired-single merge10) ----
extern "C" EAv2 fn_801A63F0(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register EAv2 x, y, r;
    asm {
        psq_lx x, 0, _a, 0, 0
        psq_lx y, 0, _b, 0, 0
        ps_merge10 r, x, y
    }
    return r;
}

// ---- 801A6400 (paired-single merge00) ----
extern "C" EAv2 fn_801A6400(const void* a, const void* b) {
    register const void* _a = a;
    register const void* _b = b;
    register EAv2 x, y, r;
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
