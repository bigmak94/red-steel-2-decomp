// K3D light / shadow instance functions (main.dol 0x80265660-0x80265A6C, packet D0244).
// K3D_LightInstance: base K3D_GraphicInstance (0xB8 bytes), K3D_light data at 0xB8.
// K3D_ShadowInstance: size 0x158, pooled through the TOO dyn pool (lbl_8054DE44) of 344-byte items.
#include "LyN/lyn.h"

struct BV_BoundingVolume { void Release(); };

struct K3D_light { static void Duplicate(K3D_light* dst, const K3D_light* src); };

struct K3D_GraphicInstance {
    char p0[0xB8];
    void Duplicate(const K3D_GraphicInstance& src);
};

struct K3D_LightInstance : K3D_GraphicInstance {
    void Preprocess(unsigned long flags);
    void Duplicate(const K3D_LightInstance& src);
};

struct K3D_renderer_BasicShadow { static void DestroyShadowStack(); };

struct K3D_ShadowInstance {
    void* vt;                        // 0x00
    char p004[0x24];
    char p28[0x90];                  // 0x28-0xB8 (zeroed by memset in the ctor)
    void* vi;                        // 0xB8 (K3D_VisualInstance*)
    char pBC[0x14];                  // 0xBC sub-object (fn_80025028 / fn_80025120 / fn_80025044 / fn_80025094)
    unsigned long tag;               // 0xD0
    BV_BoundingVolume* bv;           // 0xD4
    char pD8[0x118 - 0xD8];
    unsigned long n118;              // 0x118
    unsigned long n11C;              // 0x11C
    float f120, f124, f128;          // 0x120-0x128
    float f12C;                      // 0x12C
    float f130;                      // 0x130
    float f134;                      // 0x134
    unsigned long n138;              // 0x138
    char p13C[0x148 - 0x13C];
    unsigned long n148;              // 0x148
    unsigned char b14C, b14D;        // 0x14C, 0x14D
    unsigned long n150, n154;        // 0x150, 0x154
    void ReleaseTexture();
};

// TOO dyn pool: page = { free head, capacity, used, items (0x158-byte) }; list = { pages, count, capacity }.
struct DynPoolPage_ { unsigned long freeHead; unsigned long capacity; unsigned long used; char* items; inline bool b_FreeItem(void* p); };
struct K3D_ShadowInstance;
struct DynPoolList_ { DynPoolPage_** pages; unsigned long count; unsigned long capacity; inline void FreeItem(K3D_ShadowInstance* p); };
extern DynPoolList_* lbl_8054DE44;

struct K3D_PoolElem { virtual void Destroy(long flags); };
struct K3D_S_ { char p0[0x1AAB8]; unsigned long nAAB8; };   // render root (lbl_8054E178), nAAB8 at 0x1AAB8
extern K3D_S_* lbl_8054E178;
extern float lbl_8054E0E8;
extern char lbl_804A807C[0x20];                                    // heap manager (K3D heap)
extern "C" char __vt__18K3D_ShadowInstance[];

extern "C" void fn_80264780(void* self, unsigned long flags);
extern "C" void __dt__19K3D_GraphicInstanceFv(void* self, short flags);
extern "C" void fn_80025028(void* p);
extern "C" void fn_80025044(void* p, long v);
extern "C" void fn_80025094(void* p, long a, long b, long c);
extern "C" void fn_80025120(void* p);
extern "C" void fn_800403C4(void* mgr, void* p);
extern "C" void* fn_80040610(void* mgr, void* p, unsigned long size, long align);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);

void K3D_LightInstance::Preprocess(unsigned long flags) {
    *(unsigned long*)((char*)this + 0xC) = flags;
    if (lbl_8054E178->nAAB8 <= 1) {
        *(float*)((char*)this + 0x24) = lbl_8054E0E8;
    }
    *(unsigned long*)((char*)this + 0x10) = *(unsigned long*)((char*)this + 0xD8) | 0x800000;
}

void K3D_LightInstance::Duplicate(const K3D_LightInstance& src) {
    K3D_GraphicInstance::Duplicate(src);
    K3D_light::Duplicate((K3D_light*)((char*)this + 0xB8), (const K3D_light*)((const char*)&src + 0xB8));
}

extern "C" void* fn_802656CC(void* self, void* vi) {
    K3D_ShadowInstance* s = (K3D_ShadowInstance*)self;
    fn_80264780(self, 0x80000);
    s->vi = vi;
    s->vt = __vt__18K3D_ShadowInstance;
    fn_80025028(&s->pBC);
    s->tag = 0x4E041004;
    s->bv = 0;
    s->n118 = 0;
    s->n11C = 0;
    s->f120 = 1.0f;
    s->f124 = 1.0f;
    s->f128 = 1.0f;
    s->f12C = 0.0f;
    s->f130 = 2.0f;
    s->f134 = 0.4f;
    s->n138 = 0;
    s->n148 = 6;
    s->b14C = 0;
    s->b14D = 0;
    s->n150 = 0;
    s->n154 = 0;
    fn_80025094(&s->pBC, 4, 5, 0);
    memset(s->p28, 0, 0x90);
    *(float*)((char*)self + 0xA4) = 1.0f;
    *(float*)((char*)self + 0x90) = 1.0f;
    *(float*)((char*)self + 0x7C) = 1.0f;
    *(float*)((char*)self + 0x68) = 1.0f;
    *(float*)((char*)self + 0x64) = 1.0f;
    *(float*)((char*)self + 0x50) = 1.0f;
    *(float*)((char*)self + 0x3C) = 1.0f;
    *(float*)((char*)self + 0x28) = 1.0f;
    return self;
}

// TOOdynpool<K3D_ShadowInstance>::FreeItem (the pool's free, with its "[TOOdynpool]ERR1002" message) calls the page's
// own free (PoolHeader::b_FreeItem): two nested inline member functions. CodeWarrior inlines a function with branches
// or loops only when forced, and a forced-inline function called from another one only inside an always_inline
// region, hence the push/pop around the two helpers and their caller. The nesting (not the hand-expanded form) is
// what gives the original register numbering; locals are declared up front in the order the allocator needs.
#pragma push
#pragma always_inline on
// Page free: returns the item to the page's index-chained free list (kept sorted), false if not in this page.
inline bool DynPoolPage_::b_FreeItem(void* p) {
    unsigned long head;
    unsigned long prev;
    unsigned long cur;
    unsigned long idx;
    idx = (unsigned long)((char*)p - items) / 0x158u;
    if (idx < capacity) {
        head = freeHead;
        if (head == -1UL || idx < head) {
            *(unsigned long*)(items + idx * 0x158) = head;
            freeHead = idx;
        } else {
            prev = head;
            cur = *(unsigned long*)(items + head * 0x158);
            while (cur != -1UL && cur < idx) {
                prev = cur;
                cur = *(unsigned long*)(items + cur * 0x158);
            }
            *(unsigned long*)(items + prev * 0x158) = idx;
            *(unsigned long*)(items + idx * 0x158) = cur;
        }
        used = used - 1;
        return true;
    }
    return false;
}

// Pool free: find the page holding p; when that page becomes empty, destroy its live items, free it and remove it
// from the page vector (TOOvector RemoveAt + SetSize, shrinking the slot array).
inline void DynPoolList_::FreeItem(K3D_ShadowInstance* p) {
    DynPoolList_* list;
    unsigned long i;
    DynPoolPage_* pg2;
    unsigned long fh;
    unsigned long j;
    unsigned long cnt;
    unsigned long off;
    unsigned long last;
    void* np;
    DynPoolPage_* pg;
    bool freed;
    i = 0;
    list = this;
    while (i < list->count) {
        pg = list->pages[i];
        freed = pg->b_FreeItem(p);
        if (freed) {
            if (pg->used != 0) {
                return;
            }
            pg2 = list->pages[i];
            if (pg2 != 0 && pg2->used != 0) {
                fh = pg2->freeHead;
                j = 0;
                off = 0;
                while (j < pg2->capacity) {
                    if (fh == -1UL || j < fh) {
                        ((K3D_PoolElem*)(pg2->items + off))->Destroy(-1);
                    } else {
                        fh = *(unsigned long*)(pg2->items + fh * 0x158);
                    }
                    j++;
                    off += 0x158;
                }
                pg2->freeHead = 0;
                pg2->used = 0;
            }
            fn_800403C4(lbl_804A807C, list->pages[i]);
            last = list->count - 1;
            if (i != last) {
                memcpy(&list->pages[i], &list->pages[last], 4);
            }
            cnt = list->count - 1;
            if (cnt > list->capacity && cnt != list->capacity) {
                if (list->count > cnt) {
                    list->count = cnt;
                }
                np = fn_80040610(lbl_804A807C, list->pages, cnt * 4, 0x10);
                if (cnt == 0 || np != 0) {
                    list->pages = (DynPoolPage_**)np;
                    list->capacity = cnt;
                }
            }
            list->count = cnt;
            return;
        } else {
            i++;
        }
    }
    fn_800068C0("[TOOdynpool]ERR1002: Pointer not in pools.\n");
}

extern "C" void* fn_802657CC(void* arg0, short arg1) {
    K3D_ShadowInstance* self = (K3D_ShadowInstance*)arg0;
    if (self != 0) {
        BV_BoundingVolume* bv = self->bv;
        self->vt = __vt__18K3D_ShadowInstance;
        if (bv != 0) {
            bv->Release();
        }
        fn_80025120(self->pBC);
        self->ReleaseTexture();
        K3D_renderer_BasicShadow::DestroyShadowStack();
        fn_80025044(self->pBC, -1);
        __dt__19K3D_GraphicInstanceFv(self, 0);
        if (arg1 > 0) {
            lbl_8054DE44->FreeItem(self);
        }
    }
    return arg0;
}
#pragma pop
