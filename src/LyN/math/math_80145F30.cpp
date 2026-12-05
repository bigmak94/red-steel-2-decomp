// Engine functions 0x80145F30-0x8014A414 (packet D0296, part of a larger TU).
// Min-heap of (float key, unsigned long value) pairs used by the nav search: the header is
//   +0x00 capacity, +0x04 count, +0x08 float* keys, +0x0C unsigned long* values.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                     // engine heap
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_8014A360(void* heap, unsigned long at);

struct MTH_Heap_ {
    unsigned long cap;                               // +0x00
    unsigned long count;                             // +0x04
    float* keys;                                     // +0x08
    unsigned long* vals;                             // +0x0C
};

// Layer point as stored in the COB layers: 16-bit x, y and float z.
struct COB_Pt3s_ { short x; short y; float z; };

// Layer record fields used here: +0x2C u32 bit masks per group (8 groups), +0x6C float value.
struct COB_LayerM_ { char p0[0x2C]; unsigned long mask[8]; char p4C[0x6C - 0x4C]; float f6C; };
struct COB_LayersM_ { char p0[0x70]; COB_LayerM_** layers; };
extern char lbl_804B2AF0[0x4E8];                     // engine float/long state

// Copies six source bits of the record (+0x38 bits 0x10/8/4, +0x3C bits 0x10/8/4) into the flags at +0x24.
struct COB_FlagsM_ { char p0[0x24]; unsigned long flags; char p28[0x38 - 0x28]; unsigned long f38; unsigned long f3C; };

// Nav path entry (0x58 bytes) in the global table lbl_804B2AC8 (+0x24 base, +0x04 head index), chained by u14.
struct COB_tt_Layer;
struct COB_tt_NavLink_ { unsigned short u0; unsigned short u2; unsigned short u4; char p6[0x16]; unsigned short* p1C; };
struct COB_LayerU2_ { unsigned short u0; unsigned short u2; };
class COB {
public:
    char p0[8];
    unsigned short u8;                 // +0x08 data version (gates the later sections)
    char p0A[0x68 - 0x0A];
    unsigned long u68;                 // +0x68 section value
    unsigned short u6C;                // +0x6C layer count
    char p6E[2];
    COB_tt_Layer** layers;             // +0x70
    void NavPathInvalidate();
    void NavNodeDel(COB_tt_Layer* layer, unsigned short node);
    void Q3LoadFromBuffer(unsigned char** s);
    void NavLayerLoad(unsigned char** s, COB_tt_Layer*& layer);
    void NavZoneListLoad(unsigned char** s);
    void NavRoutingLoad(unsigned char** s);
    void NavDataLoad(unsigned char** s);
    COB_tt_NavLink_* NavLinkGet(COB_tt_Layer* layer, unsigned short idx);
};
struct COB_NavPathE_ {
    COB* owner;                        // +0x00
    char p4[8];
    unsigned short u0C;                // +0x0C layer index
    unsigned short u0E;                // +0x0E node A (0xFFFF = none)
    unsigned short u10;                // +0x10
    unsigned short u12;                // +0x12 node B (0xFFFF = none)
    unsigned short u14;                // +0x14 next index
    char p16[2];
    unsigned short u18;                // +0x18
    char p1A[0x24 - 0x1A];
    unsigned long u24;                 // +0x24
    char p28[0x34 - 0x28];
    unsigned long u34;                 // +0x34
    unsigned long u38;                 // +0x38
    unsigned long u3C;                 // +0x3C
    char p40[4];
    unsigned short* p44;               // +0x44 u16 list (node indices)
    char p48[0x58 - 0x48];
};
struct COB_NavPathG_ { char p0[4]; unsigned short u4; char p6[0x24 - 6]; char* p24; };
extern COB_NavPathG_ lbl_804B2AC8;

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);
extern "C" unsigned short fn_8002CC1C(void*, long, long);
void Priv_ReadDOEf32(float* out, void** h, unsigned char c, const char* s);

// Collects the distinct link indices of path entry idx (layer nodes above the layer base u2) into out, up to limit.
// Returns the count; 0 when the entry is not active.
// NONMATCHING: 97.9% register allocation of the scan loops
extern "C" unsigned long fn_80145F30(unsigned long idx, unsigned long limit, unsigned long* out) {
    COB_NavPathE_* rec = (COB_NavPathE_*)(lbl_804B2AC8.p24 + idx * 0x58);
    COB_tt_Layer* layer = rec->owner->layers[rec->u0C];
    if ((rec->u24 & 1) == 0) return 0;
    if (rec->u34 != 0) return 0;
    unsigned long count = 0;
    long n = (long)rec->u18 - 2;
    while (n >= 0) {
        unsigned short v;
        if (n == (long)rec->u18 - 2) v = rec->u10;
        else v = rec->p44[n];
        COB_tt_NavLink_* link = rec->owner->NavLinkGet(layer, v);
        unsigned long k;
        for (k = 0; k < link->u4; k++) {
            unsigned short v5 = link->p1C[k];
            if (v5 >= ((COB_LayerU2_*)layer)->u2) {
                unsigned long d = v5 - ((COB_LayerU2_*)layer)->u2;
                unsigned long j;
                for (j = 0; j < count; j++) {
                    if (d == out[j]) break;
                }
                if (j >= count) {
                    out[count++] = d;
                    if (count == limit) return count;
                }
            }
        }
        n--;
    }
    return count;
}

// Sift up: insert (key, idx) at position i, moving larger parents down.
// NONMATCHING: 99.3% register allocation (the count store and parent index are swapped)
extern "C" void fn_801469E8(void* heap, unsigned long idx, float key) {
    MTH_Heap_* h = (MTH_Heap_*)heap;
    unsigned long i = h->count;
    h->count = i + 1;
    unsigned long p = (i - 1) >> 1;
    while (i != 0 && h->keys[p] > key) {
        h->keys[i] = h->keys[p];
        h->vals[i] = h->vals[p];
        i = p;
        p = (p - 1) >> 1;
    }
    h->keys[i] = key;
    h->vals[i] = idx;
}

// Pop the minimum: returns its value, moves the last entry to the root and sifts it down.
extern "C" unsigned long fn_80146A58(void* heap) {
    MTH_Heap_* h = (MTH_Heap_*)heap;
    unsigned long* vals = h->vals;
    unsigned long top = vals[0];
    h->count = h->count - 1;
    h->keys[0] = h->keys[h->count];
    vals = h->vals;
    vals[0] = vals[h->count];
    fn_8014A360(heap, 0);
    return top;
}

// Decrease key of entry idx: find its position, then sift up as in fn_801469E8.
// NONMATCHING: 98.3% loop shape of the position search
extern "C" void fn_80146AC0(void* heap, unsigned long idx, float key) {
    MTH_Heap_* h = (MTH_Heap_*)heap;
    unsigned long i = 0;
    unsigned long n = h->count;
    for (; n > 0; n--) {
        if (h->vals[i] == idx) break;
        i++;
    }
    unsigned long p = (i - 1) >> 1;
    while (i != 0 && h->keys[p] > key) {
        h->keys[i] = h->keys[p];
        h->vals[i] = h->vals[p];
        i = p;
        p = (p - 1) >> 1;
    }
    h->keys[i] = key;
    h->vals[i] = idx;
}

// Scaled difference of two layer points into a float vector (0.01 units).
// NONMATCHING: 78.0% float constant and store scheduling
extern "C" void fn_80147718(MTH_tt_Vector3* d, const COB_Pt3s_* a, const COB_Pt3s_* b) {
    float dz = a->z - b->z;
    float dx = (float)(a->x - b->x);
    float dy = (float)(a->y - b->y);
    d->z = 0.01f * dz;
    d->x = 0.01f * dx;
    d->y = 0.01f * dy;
}

// Moves a layer point by a vector scaled by 100 (truncated to integer units).
// NONMATCHING: 63.5% the 16-bit stores get an extsh the target does not have
extern "C" void fn_80147794(COB_Pt3s_* d, const MTH_tt_Vector3* v) {
    float tx = 100.0f * v->x;
    float ty = 100.0f * v->y;
    float tz = d->z - 100.0f * v->z;
    d->x = d->x - (long)tx;
    d->y = d->y - (long)ty;
    d->z = tz;
}

extern "C" void fn_80148564(void* unused, COB_FlagsM_* r) {
    if (r->f38 & 0x10) r->flags |= 0x100; else r->flags &= ~0x100;
    if (r->f38 & 0x08) r->flags |= 0x400; else r->flags &= ~0x400;
    if (r->f38 & 0x04) r->flags |= 0x1000; else r->flags &= ~0x1000;
    if (r->f3C & 0x10) r->flags |= 0x200; else r->flags &= ~0x200;
    if (r->f3C & 0x08) r->flags |= 0x800; else r->flags &= ~0x800;
    if (r->f3C & 0x04) { r->flags |= 0x2000; return; }
    r->flags &= ~0x2000;
}

// Marks the bits of layer idx in the engine state: per group a flag word (+0x41C) and a float (+0x1C) per bit;
// the layer's float at +0x6C goes to +0x4C0.
// NONMATCHING: 97.8% register allocation of the flag loop
extern "C" void fn_80148670(void* self, unsigned short idx) {
    unsigned short g;
    COB_LayerM_* L = ((COB_LayersM_*)self)->layers[idx];
    for (g = 0; g < 8; g++) {
        unsigned short b;
        for (b = 0; b < 32; b++) {
            unsigned long bit = 1UL << b;
            if (L->mask[g] & bit) {
                *(unsigned long*)(lbl_804B2AF0 + 0x41C + g * 4) |= bit;
                *(float*)((char*)lbl_804B2AF0 + ((g << 5) * 4) + b * 4 + 0x1C) = 0.0f;
            }
        }
    }
    *(float*)(lbl_804B2AF0 + 0x4C0) = L->f6C;
}

// Loads the nav data of a COB from the stream: a 32-bit value, the layer table, then the optional sections by version.
void COB::NavDataLoad(unsigned char** s) {
    if (u8 >= 0x10) {
        u68 = fn_8002CCDC(s, 2, 0, 0);
    }
    u6C = fn_8002CC1C(s, 2, 0);
    if (u6C != 0) {
        Q3LoadFromBuffer(s);
        layers = (COB_tt_Layer**)fn_8001CBD8(lbl_804A807C, u6C * 4);
        for (unsigned short k = 0; k < u6C; k++) {
            NavLayerLoad(s, layers[k]);
        }
    }
    if (u8 >= 0x12) {
        Priv_ReadDOEf32(0, (void**)s, 1, 0);
    }
    if (u8 >= 0x0E) {
        NavZoneListLoad(s);
    }
    if (u8 >= 0x18) {
        NavRoutingLoad(s);
    }
}

// Clears every nav path entry owned by this COB: frees its two nodes and resets the entry.
// NONMATCHING: 98.5% register allocation
void COB::NavPathInvalidate() {
    unsigned short i = lbl_804B2AC8.u4;
    while (i != 0xFFFF) {
        unsigned long off = i * 0x58;
        COB_tt_Layer* layer;
        COB_NavPathE_* r = (COB_NavPathE_*)(lbl_804B2AC8.p24 + off);
        if (r->owner == this) {
            layer = this->layers[r->u0C];
            if (r->u0E != 0xFFFF) {
                NavNodeDel(layer, r->u0E);
                r->u0E = 0xFFFF;
            }
            if (r->u12 != 0xFFFF) {
                NavNodeDel(layer, r->u12);
                r->u12 = 0xFFFF;
            }
            r->u10 = 0xFFFF;
            r->u18 = 0;
            r->u24 = 0;
            r->u34 = 1;
            r->u38 = 0;
            r->u3C = 0;
        }
        i = ((COB_NavPathE_*)(lbl_804B2AC8.p24 + off))->u14;
    }
}

// Heap init: capacity n; zero != 0 uses the caller buffer r5 (keys then values), else allocates n*8 bytes.
extern "C" void fn_8014A2EC(void* heap, unsigned long n, long zero) {
    MTH_Heap_* h = (MTH_Heap_*)heap;
    h->cap = n;
    h->count = 0;
    if (zero == 0) {
        char* p = (char*)fn_80040290(lbl_804A807C, n * 8);
        h->keys = (float*)p;
        h->vals = (unsigned long*)(p + h->cap * 4);
    } else {
        h->keys = (float*)zero;
        h->vals = (unsigned long*)(zero + n * 4);
    }
}

// Sift down from entry i (min-heap): swap with the smaller child until the heap order holds.
extern "C" void fn_8014A360(void* heap, unsigned long i) {
    MTH_Heap_* h = (MTH_Heap_*)heap;
    unsigned long l = (i << 1) + 1;
    unsigned long r = l + 1;
    unsigned long m;
    if (l < h->count && h->keys[l] < h->keys[i]) m = l;
    else m = i;
    if (r < h->count && h->keys[r] < h->keys[m]) m = r;
    if (m == i) return;
    float kt = h->keys[i];
    unsigned long vt = h->vals[i];
    h->keys[i] = h->keys[m];
    h->vals[i] = h->vals[m];
    h->keys[m] = kt;
    h->vals[m] = vt;
    fn_8014A360(heap, m);
}
