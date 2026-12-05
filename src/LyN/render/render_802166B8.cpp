// K3D sub-sector code at 0x802166B8-0x802173F4: TOOvector<K3D_GraphicInstance*> / TOOvector<K3D_FastOccluder*> /
// TOOvector<K3D_Sector_Link> container members, K3D_Sub_Sector instance list (sorted by key20), occluder list
// (score64), sector-link list (8-byte {sector, portal}). Containers keep {data, count, maxSize} at +0/+4/+8.
#include "LyN/lyn.h"

struct K3D_Sector;
struct K3D_Portal;
struct K3D_FastOccluder;
struct BV_GraphicRegion;
struct K3D_RenderListPool;

extern char lbl_804A807C[0x480];              // K3D heap manager (see render_80229E98.cpp)
extern char lbl_804C1A18[0xF8];               // occluder cull settings (float at +0xDC)
extern "C" void fn_800403C4(void* heap, void* p);                                  // free
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // K3D heap free (delete flag in dtors)
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);             // realloc
extern "C" void fn_802AB9F8(void* dst, const void* src, unsigned long n);          // memmove
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void fn_8003DF10(void* base, unsigned long n, unsigned long size, int (*cmp)(const void*, const void*));
extern "C" void fn_80214148(void* vec, unsigned long n);                           // Sector_Link vector: set count
extern "C" void fn_80216AAC(void* vec, unsigned long n);                           // GraphicInstance vector: set count
extern "C" void fn_80216FC8(void* vec, unsigned long n);                           // FastOccluder vector: set count
int i_InstanceSortCallback(const void* a, const void* b);

// Visibility manager: scene at +0x10, two stamps (+0x1C instance pass, +0x20 occluder pass).
struct K3D_Scene {
    void RegisterInstanceVisibility(struct K3D_GraphicInstance* gi, const unsigned short* p, unsigned short s);
};
struct K3D_VisibilityManager {
    char pad00[0x10];
    K3D_Scene* scene;             // +0x10
    char pad14[0x8];
    unsigned long stampA;         // +0x1C
    unsigned long stampB;         // +0x20
};
extern K3D_VisibilityManager* lbl_8054E090;   // (see render_80229E98.cpp)

// Instance: stamp at +0x18 (pass marker), sort key (float) at +0x20.
struct K3D_GraphicInstance {
    char pad00[0x18];
    unsigned long stamp18;
    char pad1C[0x4];
    float key20;
};

// Occluder: stamp at +0x08 (pass marker), score (float) at +0x64.
struct K3D_FastOccluder {
    char pad00[0x8];
    unsigned long stamp08;
    char pad0C[0x58];
    float score64;
    int ComputeInitialScore();
    int b_InGraphRegion(const BV_GraphicRegion* r);
};

// {sector, portal} pair, 8 bytes; constructor and destructor live in another TU.
struct K3D_Sector_Link {
    K3D_Sector_Link();
    ~K3D_Sector_Link();
    K3D_Sector* sector;           // +0
    K3D_Portal* portal;           // +4
    K3D_Sector_Link& operator=(const K3D_Sector_Link& o) { sector = o.sector; portal = o.portal; return *this; }
};

// Vector with a delete-flag destructor: the element storage comes from the K3D heap.
template <class T, class U, int N>
struct TOOvector {
    T* data;                      // +0
    unsigned long count;          // +4
    unsigned long maxSize;        // +8
    ~TOOvector();
    int SetMaxSize(U n);
    int b_CheckSize();
    long x_Add(const T& v);
    void RemoveAt(U index);
};

// Render-list pool: slot +0x10 (index 2) is the per-instance callback.
struct K3D_RenderListPool {
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(K3D_GraphicInstance* gi);
};

struct K3D_Sub_Sector {
    TOOvector<K3D_GraphicInstance*, unsigned long, 0> inst;   // +0x00 instances, sorted by key20 (descending)
    TOOvector<K3D_FastOccluder*, unsigned long, 0> occluders; // +0x0C
    TOOvector<K3D_Sector_Link, unsigned long, 0> links;       // +0x18

    ~K3D_Sub_Sector();
    void AddObjectInstance(K3D_GraphicInstance* gi);
    void RemoveObjectInstance(K3D_GraphicInstance* gi);
    void UnlinkAllObjectInstance();
    void UpdateInstanceSorting(K3D_GraphicInstance* gi);
    void SortInstances();
    void GetAllGraphicInstances(K3D_RenderListPool* pool);
    void SearchInstanceThresholdCull(float thr, K3D_GraphicInstance**& out, unsigned long& n);
    void AddOccluder(K3D_FastOccluder* occ);
    void ComputeOccluders(BV_GraphicRegion* r, K3D_FastOccluder** out, unsigned int& n);
    void AddSectorLink(K3D_Sector* sector, K3D_Portal* portal);
    void RemoveSectorLink(K3D_Sector* sector);
};

typedef TOOvector<K3D_GraphicInstance*, unsigned long, 0> GI_Vec_;
typedef TOOvector<K3D_FastOccluder*, unsigned long, 0> Occ_Vec_;
typedef TOOvector<K3D_Sector_Link, unsigned long, 0> Link_Vec_;

// ---- TOOvector<K3D_GraphicInstance*> -------------------------------------------------------------------

template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != maxSize) {
        if (count > n) count = n;
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * 4);
        if (n != 0 && p == 0) return 0;
        data = p;
        maxSize = n;
    }
    return 1;
}

// ---- K3D_Sub_Sector destructor ------------------------------------------------------------------------

K3D_Sub_Sector::~K3D_Sub_Sector() {
}

// ---- sorted insertion of an instance (descending key20) ------------------------------------------------

extern "C" long fn_80216AEC(GI_Vec_* self, unsigned long index, K3D_GraphicInstance* const& v);

void K3D_Sub_Sector::AddObjectInstance(K3D_GraphicInstance* gi) {
    unsigned long c = inst.count;
    if (c == 0) {
        inst.x_Add(gi);
        return;
    }
    K3D_GraphicInstance** d = inst.data;
    if (gi->key20 > d[0]->key20) {
        fn_80216AEC(&inst, 0, gi);
        return;
    }
    if (gi->key20 >= d[c - 1]->key20) {
        unsigned long lo = 0;
        unsigned long hi = c - 1;
        while (lo + 1 < hi) {
            unsigned long mid = (lo + hi) >> 1;
            if (gi->key20 < d[mid]->key20) {
                hi = mid;
            } else if (gi->key20 > d[mid]->key20) {
                lo = mid;
            } else {
                fn_80216AEC(&inst, mid, gi);
                return;
            }
        }
        fn_80216AEC(&inst, lo + 1, gi);
    } else {
        fn_80216AEC(&inst, c, gi);
    }
}

template <class T, class U, int N>
long TOOvector<T, U, N>::x_Add(const T& v) {
    if (!b_CheckSize()) return -1;
    data[count] = v;
    fn_80216AAC(this, count + 1);
    return (long)count - 1;
}

template <class T, class U, int N>
int TOOvector<T, U, N>::b_CheckSize() {
    if (data == 0 || count == maxSize) {
        unsigned long n = ((maxSize * 3) >> 1) + 4;
        unsigned long lim = maxSize * 2;
        if (n > lim) n = lim;
        if (n < 4) n = 4;
        return SetMaxSize(n);
    }
    return 1;
}

extern "C" void fn_80216AAC(void* self, unsigned long n) {
    GI_Vec_* v = (GI_Vec_*)self;
    if (n > v->maxSize) v->SetMaxSize(n);
    v->count = n;
}

extern "C" long fn_80216AEC(GI_Vec_* self, unsigned long index, K3D_GraphicInstance* const& v) {
    if (self->count == 0) return self->x_Add(v);
    if (!self->b_CheckSize()) return -1;
    unsigned long c = self->count;
    unsigned long off = index * 4;
    fn_802AB9F8((char*)self->data + off + 4, (char*)self->data + off, (c - index) * 4);
    fn_80216AAC(self, self->count + 1);
    memcpy((char*)self->data + off, &v, 4);
    return (long)index;
}

// ---- instance removal / unlink -------------------------------------------------------------------------

void K3D_Sub_Sector::RemoveObjectInstance(K3D_GraphicInstance* gi) {
    unsigned long c = inst.count;
    for (unsigned long i = 0; i < c; i++) {
        if (inst.data[i] == gi) {
            if (i < inst.count) {
                fn_802AB9F8(&inst.data[i], &inst.data[i + 1], (inst.count - i - 1) * 4);
                fn_80216AAC(&inst, inst.count - 1);
            }
            return;
        }
    }
}

void K3D_Sub_Sector::UnlinkAllObjectInstance() {
    while (inst.count != 0) {
        lbl_8054E090->scene->RegisterInstanceVisibility(inst.data[0], 0, 0);
    }
}

// ---- sorting ---------------------------------------------------------------------------------------------

template <class T>
void BAS_Swap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void K3D_Sub_Sector::UpdateInstanceSorting(K3D_GraphicInstance* gi) {
    K3D_GraphicInstance* e = 0;
    K3D_GraphicInstance** d = inst.data;
    unsigned long c = inst.count;
    unsigned long k = 0;
    for (; k < c; k++) {
        e = d[k];
        if (e == gi) break;
    }
    if (k >= c) return;
    while (k != 0) {
        if (!(e->key20 < d[k - 1]->key20)) break;
        BAS_Swap<K3D_GraphicInstance*>(d[k - 1], d[k]);
        k--;
    }
    for (; k + 1 < c; k++) {
        if (!(e->key20 > d[k + 1]->key20)) break;
        BAS_Swap<K3D_GraphicInstance*>(d[k + 1], d[k]);
    }
}

int i_InstanceSortCallback(const void* a, const void* b) {
    K3D_GraphicInstance* ga = *(K3D_GraphicInstance**)a;
    K3D_GraphicInstance* gb = *(K3D_GraphicInstance**)b;
    if (!(ga->key20 < gb->key20)) return -1;
    return 1;
}

void K3D_Sub_Sector::SortInstances() {
    fn_8003DF10(inst.data, inst.count, 4, i_InstanceSortCallback);
}

void K3D_Sub_Sector::GetAllGraphicInstances(K3D_RenderListPool* pool) {
    unsigned long stamp = lbl_8054E090->stampA;
    K3D_GraphicInstance** d = inst.data;
    unsigned long c = inst.count;
    for (unsigned long i = 0; i < c; i++) {
        K3D_GraphicInstance* g = d[i];
        if (g->stamp18 != stamp) {
            g->stamp18 = stamp;
            pool->vf10(g);
        }
    }
}

// ---- threshold search ----------------------------------------------------------------------------------

void K3D_Sub_Sector::SearchInstanceThresholdCull(float thr, K3D_GraphicInstance**& out, unsigned long& n) {
    unsigned long c = inst.count;
    K3D_GraphicInstance** d = inst.data;
    if (c == 0) {
        out = 0;
        n = 0;
        return;
    }
    if (!(d[0]->key20 >= thr)) {
        out = d;
        n = c;
        return;
    }
    if (!(d[c - 1]->key20 >= thr)) {
        out = 0;
        n = 0;
        return;
    }
    unsigned long lo = 0;
    unsigned long hi = c - 1;
    while (lo + 1 < hi) {
        unsigned long mid = (lo + hi) >> 1;
        if (thr <= d[mid]->key20) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    out = (K3D_GraphicInstance**)((char*)d + (lo << 2) + 4);
    n = c - (lo + 1);
}

// ---- occluder list -------------------------------------------------------------------------------------

void K3D_Sub_Sector::AddOccluder(K3D_FastOccluder* occ) {
    int ok;
    if (occluders.data == 0 || occluders.count == occluders.maxSize) {
        unsigned long n = ((occluders.maxSize * 3) >> 1) + 4;
        unsigned long lim = occluders.maxSize * 2;
        if (n > lim) n = lim;
        if (n < 4) n = 4;
        ok = occluders.SetMaxSize(n);
    } else {
        ok = 1;
    }
    if (ok) {
        occluders.data[occluders.count] = occ;
        fn_80216FC8(&occluders, occluders.count + 1);
    }
}

extern "C" void fn_80216FC8(void* self, unsigned long n) {
    Occ_Vec_* v = (Occ_Vec_*)self;
    if (n > v->maxSize) v->SetMaxSize(n);
    v->count = n;
}

extern "C" void fn_80217008(K3D_Sub_Sector* sub, K3D_FastOccluder* occ) {
    unsigned long n = sub->occluders.count;
    if (n == 0) return;
    K3D_FastOccluder** data = sub->occluders.data;
    K3D_FastOccluder** last = data + (n - 1);
    for (K3D_FastOccluder** p = data; p <= last; p++) {
        if (*p == occ) {
            if (p < last) *p = *last;
            fn_80216FC8(&sub->occluders, sub->occluders.count - 1);
            return;
        }
    }
}

// Occluder pass: collects visible occluders for region r into out[], sorted by score64.
void K3D_Sub_Sector::ComputeOccluders(BV_GraphicRegion* r, K3D_FastOccluder** out, unsigned int& n) {
    unsigned int cnt = n;
    K3D_FastOccluder** p = occluders.data;
    K3D_FastOccluder** end = occluders.data + occluders.count;
    if (*(float*)(lbl_804C1A18 + 0xDC) < -0.9f) {
        n = 0;
    }
    while (p < end) {
        K3D_FastOccluder* occ = *p;
        p++;
        if (occ->stamp08 == lbl_8054E090->stampB) continue;
        if (!occ->b_InGraphRegion(r)) continue;
        occ->stamp08 = lbl_8054E090->stampB;
        if (!occ->ComputeInitialScore()) continue;
        float s = occ->score64;
        if (cnt == 0) {
            unsigned int idx = cnt;
            cnt++;
            out[idx] = occ;
            continue;
        }
        if (out[0]->score64 <= s) {
            if (out[cnt - 1]->score64 > s) {
                if (cnt < 0x19) {
                    out[cnt] = occ;
                    cnt++;
                }
            } else {
                unsigned int lo = 0;
                unsigned int hi = cnt - 1;
                while (lo + 1 < hi) {
                    unsigned int mid = (lo + hi) >> 1;
                    if (s >= out[mid]->score64) {
                        hi = mid;
                    } else {
                        lo = mid;
                    }
                }
                if (cnt >= 0x19) cnt--;
                K3D_FastOccluder** q = &out[hi];
                fn_802AB9F8(q + 1, q, (cnt - hi) * 4);
                *q = occ;
                cnt++;
            }
        } else {
            if (cnt >= 0x19) cnt--;
            fn_802AB9F8(out + 1, out, cnt * 4);
            out[0] = occ;
            cnt++;
        }
    }
    n = cnt;
}

// ---- sector links ------------------------------------------------------------------------------------

void K3D_Sub_Sector::AddSectorLink(K3D_Sector* sector, K3D_Portal* portal) {
    K3D_Sector_Link tmp;
    tmp.sector = sector;
    tmp.portal = portal;
    int ok;
    if (links.data == 0 || links.count == links.maxSize) {
        unsigned long n = ((links.maxSize * 3) >> 1) + 4;
        unsigned long lim = links.maxSize * 2;
        if (n > lim) n = lim;
        if (n < 4) n = 4;
        ok = links.SetMaxSize(n);
    } else {
        ok = 1;
    }
    if (ok) {
        links.data[links.count] = tmp;
        fn_80214148(&links, links.count + 1);
    }
}

void K3D_Sub_Sector::RemoveSectorLink(K3D_Sector* sector) {
    unsigned long i = 0;
    while (i < links.count) {
        if (links.data[i].sector == sector) {
            links.RemoveAt(i);
        } else {
            i++;
        }
    }
}

template <class T, class U, int N>
void TOOvector<T, U, N>::RemoveAt(U index) {
    U last = count - 1;
    if (index != last) {
        memcpy(&data[index], &data[last], sizeof(T));
    }
    fn_80214148(this, count - 1);
}
