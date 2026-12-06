// Engine functions 0x80145F30-0x8014A414 (packet D0296, part of a larger TU).
// Min-heap of (float key, unsigned long value) pairs used by the nav search: the header is
//   +0x00 capacity, +0x04 count, +0x08 float* keys, +0x0C unsigned long* values.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                     // engine heap
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_8014A360(void* heap, unsigned long at);
extern "C" unsigned long fn_80146A58(void* heap);
extern "C" void fn_801469E8(void* heap, unsigned long idx, float key);
extern "C" void fn_80146AC0(void* heap, unsigned long idx, float key);
extern "C" void fn_8014A2EC(void* heap, unsigned long n, long zero);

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
struct COB_tt_NavLink_ { unsigned short u0; unsigned short u2; unsigned short u4; char p6[6]; unsigned long f0C; char p10[4]; unsigned long u14; float f18; unsigned short* p1C; };
struct COB_LayerU2_ { unsigned short u0; unsigned short u2; };
struct COB_tt_Vector3;
// A* node record (NavNodeGet): position, parent, costs and the list of link indices.
struct COB_NavNode_ {
    COB_Pt3s_* pos;                    // +0x00
    unsigned short parent;             // +0x04
    unsigned short link;               // +0x06
    unsigned short steps;              // +0x08
    unsigned short aux;                // +0x0A
    unsigned short u0C;                // +0x0C
    unsigned short nlinks;             // +0x0E
    char p10[4];
    unsigned long flags;               // +0x14
    unsigned long u18;                 // +0x18
    char p1C[4];
    float g;                           // +0x20
    float h;                           // +0x24
    float f;                           // +0x28
    unsigned short* links;             // +0x2C
};
struct COB_NavWall_ { char p0[6]; unsigned short u6; unsigned long flags; };   // +0x08
struct COB_LayerQ_ { unsigned short u0; unsigned short u2; char p4[8]; unsigned short uC; char pE[4]; unsigned short u12; };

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
    void ElemDataLoad(unsigned char** s, COB_tt_Layer* layer);
    COB_tt_NavLink_* NavLinkGet(COB_tt_Layer* layer, unsigned short idx);
    COB_NavNode_* NavNodeGet(COB_tt_Layer* layer, unsigned short idx);
    void NavLinkDel(COB_tt_Layer* layer, unsigned short idx);
    long NavTriGet(MTH_tt_Vector3* p, float tol, unsigned long& a, unsigned long& b);
    unsigned short NavLinkAdd(COB_tt_Layer* layer, unsigned short a, unsigned short b, unsigned long c, unsigned long d, float f, SCR* scr);
    unsigned short NavNodeAdd(COB_tt_Layer* layer, COB_tt_Vector3* pos, unsigned long a, unsigned long b, unsigned short c, unsigned short d, unsigned long e, SCR* scr, unsigned short g);
    long NavWallRayCast(COB_tt_Layer* layer, COB_tt_Vector3* p1, unsigned long a1, unsigned short b1, unsigned short c1, COB_tt_Vector3* p2, unsigned long a2, unsigned short b2, unsigned short c2, unsigned short d2, unsigned short e2, unsigned long f2);
    COB_NavWall_* NavWallGet(COB_tt_Layer* layer, unsigned short idx);
};
struct COB_NavPathE_ {
    COB* owner;                        // +0x00
    SCR* scr4;                         // +0x04
    float f8;                          // +0x08 path cost
    unsigned short u0C;                // +0x0C layer index
    unsigned short u0E;                // +0x0E node A (0xFFFF = none)
    unsigned short u10;                // +0x10
    unsigned short u12;                // +0x12 node B (0xFFFF = none)
    unsigned short u14;                // +0x14 next index
    char p16[2];
    unsigned short u18;                // +0x18 node count
    unsigned short u1A;                // +0x1A
    unsigned short u1C;                // +0x1C max steps
    char p1E[2];
    unsigned long u20;                 // +0x20 node id counter
    unsigned long u24;                 // +0x24
    char p28[0x34 - 0x28];
    unsigned long u34;                 // +0x34
    unsigned long u38;                 // +0x38
    unsigned long u3C;                 // +0x3C
    unsigned short* p40;               // +0x40 u16 list (node indices)
    unsigned short* p44;               // +0x44 u16 list (link indices)
    char p48[0x58 - 0x48];
};
struct COB_NavPathG_ { char p0[4]; unsigned short u4; char p6[6]; unsigned long uC; unsigned long u10; unsigned long u14; char p18[0x24 - 0x18]; char* p24; };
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

// NONMATCHING: 97.9% register allocation of the two scan loops
// Collects distinct keys of the path entry idx into two parallel arrays (outA: -1 for a link key, else the layer
// entry offset; outB: the key), up to limit. Returns the count.
extern "C" unsigned long fn_80146094(unsigned long idx, unsigned long limit, unsigned long* outA, unsigned long* outB) {
    COB_NavPathE_* rec = (COB_NavPathE_*)(lbl_804B2AC8.p24 + idx * 0x58);
    COB_tt_Layer* layer = rec->owner->layers[rec->u0C];
    if ((rec->u24 & 1) == 0) return 0;
    if (rec->u34 != 0) return 0;
    unsigned short count = 0;
    long n = (long)rec->u18 - 2;
    while (n >= 0) {
        unsigned short v;
        if (n == (long)rec->u18 - 2) v = rec->u10;
        else v = rec->p44[n];
        COB_tt_NavLink_* link = rec->owner->NavLinkGet(layer, v);
        if (link->f0C & 4) {
            unsigned long key = link->u14;
            unsigned long j;
            for (j = 0; j < count; j++) {
                if (outB[j] == key) break;
            }
            if (j >= count) {
                outA[count] = 0xFFFFFFFF;
                outB[count] = key;
                count++;
                if (count == limit) return count;
            }
        }
        for (unsigned long k = 0; k < link->u4; k++) {
            unsigned short v5 = link->p1C[k];
            if (v5 >= ((COB_LayerU2_*)layer)->u2) {
                unsigned short d = v5 - ((COB_LayerU2_*)layer)->u2;
                char* tab = *(char**)((char*)layer + 0x98);
                unsigned long key = *(unsigned long*)(tab + d * 0x304 + 0x14C);
                unsigned long j;
                for (j = 0; j < count; j++) {
                    if (outB[j] == key) break;
                }
                if (j >= count) {
                    outA[count] = d;
                    outB[count] = key;
                    count++;
                    if (count == limit) return count;
                }
            }
        }
        n--;
    }
    return count;
}

// Path-search entry point (A*): expands the open heap of the COB nav graph from start to goal, writes the found
// path into rec (u16 node and link lists) and resets the record flags. The heap and the two node sets live on the stack.
struct NavSet_ { char pad[8]; };
extern "C" void fn_8002570C(void* set);
extern "C" void fn_8002571C(void* set, unsigned short n);
extern "C" void fn_80025774(void* set);
extern "C" long fn_80025844(void* set, unsigned short n);
extern "C" void fn_800257D8(void* set, unsigned short n);
extern "C" void fn_8002580C(void* set, unsigned short n);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" long fn_8013F950(void* self, void* layer, unsigned short idx, unsigned long flags);
extern "C" float fn_8013F00C(void* self, void* layer, void* link, unsigned long flags);
void COB_Vec3Sub(COB_tt_Vector3* d, const COB_tt_Vector3* a, const COB_tt_Vector3* b);
float COB_f32_Vec3Norm(const COB_tt_Vector3* v);
void COB_Vec3Copy(COB_tt_Vector3* d, const COB_tt_Vector3* s);

// NONMATCHING: 89.3% register allocation and the scheduling of the flag tests (logic follows the asm)
extern "C" void fn_80146294(COB* self, COB_NavPathE_* rec, unsigned short start, unsigned long unused3, unsigned short goal, COB_tt_Vector3* target) {
    NavSet_ open, closed;
    MTH_Heap_ heap;
    COB_Pt3s_ d;
    short sp10, sp12;
    fn_8002570C(&open);
    fn_8002570C(&closed);
    COB_tt_Layer* layer = self->layers[rec->u0C];
    rec->u18 = 0;
    rec->u1A = 0;
    rec->u24 = (rec->u24 | 4) & ~0x10UL;
    rec->u10 = 0xFFFF;
    rec->f8 = 0.0f;
    unsigned short n = (unsigned short)(((COB_LayerQ_*)layer)->uC + ((COB_LayerQ_*)layer)->u12);
    fn_8014A2EC(&heap, n, 0);
    fn_8002571C(&open, n);
    fn_8002571C(&closed, n);
    float bestF = 0.0f;
    unsigned short best = 0xFFFF;
    sp10 = 0;
    sp12 = 0;

    COB_NavNode_* s = self->NavNodeGet(layer, start);
    s->parent = 0xFFFF;
    s->link = 0xFFFF;
    s->steps = 0;
    s->g = 0.0f;
    COB_Vec3Sub((COB_tt_Vector3*)&d, (const COB_tt_Vector3*)s->pos, target);
    s->h = 0.01f * COB_f32_Vec3Norm((const COB_tt_Vector3*)&d);
    s->f = s->g + s->h;
    fn_801469E8(&heap, start, 0.0f);

    while (heap.count != 0) {
        unsigned short cur = (unsigned short)fn_80146A58(&heap);
        fn_8002580C(&open, cur);
        if (cur == goal) {
            best = cur;
            break;
        }
        COB_NavNode_* node = self->NavNodeGet(layer, cur);
        if ((long)(node->steps + 1) > (long)rec->u1C) continue;

        if ((*(unsigned long*)lbl_804B2AF0 & 1) != 0) {
            float tf = 0.01f * node->g + node->h;
            if (best == 0xFFFF || tf < bestF) {
                bestF = tf;
                best = cur;
            }
        }

        unsigned long r31 = 0;
        unsigned long r14 = 0;
        unsigned long r15 = 0;
        if (node->parent != 0xFFFF) {
            COB_tt_NavLink_* pl = self->NavLinkGet(layer, node->link);
            unsigned long fl = pl->f0C;
            if (fl & 4) {
                r31 = 0;
            } else if (node->flags & 1) {
                r31 = 1;
            } else {
                r15 = fl & 2;
                r14 = 1;
                if (pl->u0 == cur) r15 = fl & 1;
                if (r15 != 0) {
                    COB_NavNode_* P = self->NavNodeGet(layer, node->parent);
                    sp10 = (short)(node->pos->y - P->pos->y);
                    P = self->NavNodeGet(layer, node->parent);
                    sp12 = (short)(P->pos->x - node->pos->x);
                } else {
                    COB_NavNode_* P = self->NavNodeGet(layer, node->parent);
                    sp10 = (short)(P->pos->y - node->pos->y);
                    P = self->NavNodeGet(layer, node->parent);
                    sp12 = (short)(node->pos->x - P->pos->x);
                }
            }
        }
        short sp44 = sp12;

        for (unsigned long k = 0; k < node->nlinks; k++) {
            COB_tt_NavLink_* L = self->NavLinkGet(layer, node->links[k]);
            unsigned short other = L->u0;
            unsigned long r23;
            unsigned long r16;
            if (L->u0 == cur) {
                other = L->u2;
                r23 = 0;
                r16 = L->f0C & 1;
            } else {
                r23 = 0x40;
                r16 = L->f0C & 2;
            }
            if (node->parent == other) continue;
            unsigned long fl = L->f0C;
            if ((fl & 0x10) != 0 && (node->flags & 4) == 0 && other != goal) continue;

            COB_NavNode_* O = self->NavNodeGet(layer, other);
            if (O->aux != 0xFFFF && (self->NavWallGet(layer, O->aux)->flags & 2) != 0) continue;

            if (r14 != 0) {
                if ((r15 != 0) == (r16 != 0)) continue;
                d.x = (short)(O->pos->x - node->pos->x);
                d.y = (short)(O->pos->y - node->pos->y);
                long dot = (long)sp10 * d.x + (long)sp44 * d.y;
                if ((float)dot > 0.001f) continue;
            }

            if (r31 != 0) r23 |= 1;
            if (fn_8013F950(self, layer, node->links[k], r23) == 0) continue;

            float g = node->g + fn_8013F00C(self, layer, L, r23);
            long inOpen = fn_80025844(&open, other);
            long inClosed = fn_80025844(&closed, other);
            long upd = 0;
            if (inOpen == 0 && inClosed == 0) {
                upd = 1;
                COB_Vec3Sub((COB_tt_Vector3*)&d, (const COB_tt_Vector3*)O->pos, target);
                O->h = 0.01f * COB_f32_Vec3Norm((const COB_tt_Vector3*)&d);
            } else if (g < O->g) {
                upd = 1;
            }
            if (upd != 0) {
                if (inClosed != 0) fn_8002580C(&closed, other);
                O->parent = cur;
                O->link = node->links[k];
                O->steps = (unsigned short)(node->steps + 1);
                O->g = g;
                O->f = g + O->h;
                if (inOpen != 0) {
                    fn_80146AC0(&heap, other, O->f);
                } else {
                    fn_800257D8(&open, other);
                    fn_801469E8(&heap, other, O->f);
                }
            }
        }
        fn_800257D8(&closed, cur);
    }

    if (best != 0xFFFF) {
        rec->u24 = rec->u24 | 2;
        if (best != goal) rec->u24 = rec->u24 | 0x10;
        unsigned short c = best;
        while (c != start) {
            COB_NavNode_* nd = self->NavNodeGet(layer, c);
            COB_tt_NavLink_* L = self->NavLinkGet(layer, nd->link);
            rec->p40[rec->u18] = c;
            rec->p44[rec->u18] = nd->link;
            rec->f8 = rec->f8 + L->f18;
            rec->u18 = rec->u18 + 1;
            c = nd->parent;
        }
        rec->p40[rec->u18] = start;
        rec->u18 = rec->u18 + 1;
        if (rec->u18 > 1) rec->u10 = rec->p44[rec->u18 - 2];
    }
    rec->u1A = rec->u18;
    fn_80040488(lbl_804A807C, heap.keys);
    fn_80025774(&open);
    fn_80025774(&closed);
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

// Visibility/stab walk of the COB geometry: records (arg3, arg4) and the 3 triangle corners into a visited list
// (lbl_8054DED4/D8), then for each corner edge projects arg2 onto the edge and recurses while it is near.
extern unsigned short lbl_8054DED0;
extern unsigned short lbl_8054DED2;
extern unsigned long* lbl_8054DED4;
extern char* lbl_8054DED8;
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// NONMATCHING: 88.6% register allocation of the corner loop (logic follows the asm)
extern "C" void fn_80146B58(void* self, void* arg1, MTH_tt_Vector3* arg2, unsigned long arg3, unsigned long arg4) {
    if ((long)(lbl_8054DED0 + 1) > (long)lbl_8054DED2) {
        unsigned short cap = (unsigned short)(lbl_8054DED2 + 10);
        lbl_8054DED2 = cap;
        if (lbl_8054DED4 != 0) {
            lbl_8054DED4 = (unsigned long*)fn_800404E8(lbl_804A807C, lbl_8054DED4, cap * 4);
            lbl_8054DED8 = (char*)fn_800404E8(lbl_804A807C, lbl_8054DED8, lbl_8054DED2 * 0xC);
        } else {
            lbl_8054DED4 = (unsigned long*)fn_8001CBD8(lbl_804A807C, cap * 4);
            lbl_8054DED8 = (char*)fn_8001CBD8(lbl_804A807C, lbl_8054DED2 * 0xC);
        }
    }
    lbl_8054DED4[lbl_8054DED0] = (arg3 & 0xFF) | (arg4 << 8);
    lbl_8054DED0 = lbl_8054DED0 + 1;

    char* gb = *(char**)((char*)self + 0x24);
    char* tri = *(char**)(*(char**)(gb + 0x60) + arg3 * 0x18 + 8) + arg4 * 0xC;
    char* rec28 = *(char**)(*(char**)(gb + 0x6C) + arg3 * 8 + 4) + arg4 * 0x1C;
    char* vb = *(char**)(gb + 0x28);
    MTH_tt_Vector3* tv[3];
    tv[0] = (MTH_tt_Vector3*)(vb + *(unsigned short*)(tri + 0) * 0xC);
    tv[1] = (MTH_tt_Vector3*)(vb + *(unsigned short*)(tri + 2) * 0xC);
    tv[2] = (MTH_tt_Vector3*)(vb + *(unsigned short*)(tri + 4) * 0xC);
    float thr = *(float*)((char*)arg1 + 0x70);

    for (unsigned long i = 0; i < 3; i++) {
        unsigned long r29 = *(unsigned long*)(rec28 + i * 4);
        unsigned short r30 = *(unsigned short*)(rec28 + 0xC + i * 2);
        if (r30 == 0xFFFF) continue;
        if (r29 == 0xFFFFFFFF) continue;
        unsigned long key = (unsigned long)(r30 & 0xFF) | (r29 << 8);
        unsigned long cnt = lbl_8054DED0;
        unsigned long k;
        for (k = 0; k < cnt; k++) {
            if (lbl_8054DED4[k] == key) break;
        }
        if (k < cnt) continue;

        MTH_tt_Vector3 v14, v20, v8;
        fn_80010CE0(&v14, arg2, tv[i]);
        fn_80010CE0(&v20, tv[(i + 1) % 3], tv[i]);
        float len = fn_8001B77C(&v20);
        float dot = MTH_f32_Vec3DotProduct(&v14, &v20);
        float t = dot / len;
        float c0 = (float)__fsel(t, t, 0.0);
        float c = (float)__fsel(t - 1.0f, 1.0, c0);
        fn_80015FD4(&v20, &v20, c);
        MTH_Vec3Add(&v20, &v20, tv[i]);
        fn_80010CE0(&v8, arg2, &v20);
        if (fn_8001B77C(&v8) > thr * thr) continue;
        fn_80146B58(self, arg1, arg2, r30, r29);
    }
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

// NONMATCHING: 81.2% register use of the record fields (logic follows the asm)
// Path-tail rewrite: when the path has 3+ nodes, drops the last node and re-links the tail (wall ray cast
// between the last two nodes, or a single link when the link is marked).
extern "C" void fn_801477F4(unsigned short idx) {
    COB_NavPathE_* rec = (COB_NavPathE_*)(lbl_804B2AC8.p24 + (unsigned long)idx * 0x58);
    COB* self = rec->owner;
    COB_tt_Layer* layer = self->layers[rec->u0C];
    if (rec->u34 != 0) return;
    if ((rec->u24 & 2) == 0) return;
    if (rec->u18 < 3) return;
    self->NavLinkDel(layer, rec->u10);
    rec->u18 = rec->u18 - 1;
    COB_tt_NavLink_* L = self->NavLinkGet(layer, rec->p44[rec->u18 - 2]);
    if (L->f0C & 4) {
        rec->u10 = self->NavLinkAdd(layer, rec->u0E, rec->p40[rec->u18 - 2], 0x14, 0, 0.0f, 0);
        return;
    }
    COB_NavNode_* P = self->NavNodeGet(layer, rec->p40[rec->u18 - 1]);
    COB_Vec3Copy((COB_tt_Vector3*)rec->p48, (const COB_tt_Vector3*)P->pos);
    self->NavNodeDel(layer, rec->u0E);
    rec->u0E = self->NavNodeAdd(layer, (COB_tt_Vector3*)P->pos, (unsigned long)(P->u18 & 0xFF),
                                P->u18 >> 8, 0xFFFF, 0xFFFF, 4, rec->scr4, 0xFFFF);
    COB_NavNode_* Q = self->NavNodeGet(layer, rec->p40[rec->u18 - 2]);
    self->NavWallRayCast(layer, (COB_tt_Vector3*)P->pos, P->u18, P->aux, P->u0C,
                         (COB_tt_Vector3*)Q->pos, Q->u18, Q->aux, Q->u0C, 0xFFFF, 0xFFFF, 0);
    rec->u10 = self->NavLinkAdd(layer, rec->u0E, rec->p40[rec->u18 - 2], 0x10, 0, 0.0f, 0);
}

// Tests whether the wall segment between two path nodes is passable for the given masks (returns 0/1).
struct MTH_tt_TrMatrix;
extern "C" void* fn_8006D108(void* a, long b, long c);
void MTH_TrMatrixVec3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
void COB_Vec3Copy(MTH_tt_Vector3* d, const COB_tt_Vector3* s);
// NONMATCHING: 92.9% register allocation of the mask tests (logic follows the asm)
extern "C" long fn_80147A28(COB* self, COB_tt_Layer* layer, COB_LayerU2_* arg2, unsigned short arg3, unsigned long arg4, unsigned long arg5, unsigned long arg6) {
    COB_NavWall_* W = self->NavWallGet(layer, arg3);
    unsigned long f = W->flags;
    if (f & 0x4000) return 0;
    if (f & 2) return 1;
    if (f & 0x80) {
        unsigned short k = W->u6;
        long idx = (long)k >> 5;
        unsigned long bit = 1UL << (k - (idx << 5));
        unsigned long word = *(unsigned long*)(lbl_804B2AF0 + 0x41C + idx * 4);
        if (word & bit) return 0;
        return 1;
    }
    char* E = *(char**)((char*)layer + 0x98) + ((long)(unsigned short)arg3 - (long)((COB_LayerU2_*)layer)->u2) * 0x304;
    if (arg5 != 0xFFFFFFFF) {
        if ((*(unsigned long*)(E + 0x140) & arg5) == 0) return 0;
    }
    if ((*(unsigned long*)(E + 0x140) & arg6) != 0) return 0;
    if ((*(unsigned long*)(E + 0x13C) & 0x40) == 0) return 1;

    COB_NavNode_* A = self->NavNodeGet(layer, arg2->u0);
    COB_NavNode_* B = self->NavNodeGet(layer, arg2->u2);
    COB_Pt3s_ d;
    if (arg4 & 0x40) {
        COB_Vec3Sub((COB_tt_Vector3*)&d, (const COB_tt_Vector3*)A->pos, (const COB_tt_Vector3*)B->pos);
    } else {
        COB_Vec3Sub((COB_tt_Vector3*)&d, (const COB_tt_Vector3*)B->pos, (const COB_tt_Vector3*)A->pos);
    }
    MTH_tt_Vector3 v1, v2;
    COB_Vec3Copy(&v1, (const COB_tt_Vector3*)&d);
    MTH_TrMatrixVec3Transform(&v2, (const MTH_tt_TrMatrix*)fn_8006D108(*(void**)((char*)self + 0x18), 1, 1), (const MTH_tt_Vector3*)(E + 0x50));
    float dot = MTH_f32_Vec3DotProduct(&v1, &v2);
    if (dot < 0.0f) return 0;
    return 1;
}

// Per-path-record flag update: tests the link/triangle at the record's current node, sets the 0x1..0x10 result
// bits and stores the word into +0x38 (flag != 0) or +0x3C.
class K3D_geometric { public: unsigned short GMatID(unsigned long a, unsigned long b, unsigned long c); };
extern "C" long fn_80146E74(void* self, COB_tt_Layer* layer, COB_tt_Vector3* p, unsigned long* a, unsigned long* b);
float COB_f32_Vec3SqrNorm(const COB_tt_Vector3* v);
// NONMATCHING: 91.0% register use and the flag-word stores (logic follows the asm)
extern "C" void fn_80147BFC(COB* self, COB_tt_Layer* layer, COB_NavPathE_* rec, COB_tt_Vector3* p, unsigned long* a, unsigned long* b, long flag, float tol) {
    unsigned long flags = 0;
    COB_tt_Vector3* q = (COB_tt_Vector3*)(flag != 0 ? (char*)rec + 0x48 : (char*)rec + 0x50);
    if (rec->u24 & 2) {
        unsigned short idx = (flag != 0) ? rec->u10 : *(unsigned short*)rec->p44;
        COB_tt_NavLink_* L = self->NavLinkGet(layer, idx);
        if (L->f0C & 4) {
            *a = 0xFFFFFFFF;
            flags |= 2;
            *b = 0xFFFFFFFF;
        }
    }
    if ((flags & 2) == 0) {
        MTH_tt_Vector3 v;
        COB_Vec3Copy(&v, p);
        if (self->NavTriGet(&v, tol, *a, *b) != 0) {
            if (fn_80146E74(self, layer, p, a, b) != 0) flags |= 4;
            K3D_geometric* G = *(K3D_geometric**)((char*)self + 0x24);
            unsigned long id = G->GMatID(0, *a, *b);
            float fv = *(float*)((char*)lbl_804B2AF0 + 0x1C + (id & 0xFFFF) * 4);
            if (fv == 0.0f) flags |= 8;
        } else {
            flags |= 0x10;
        }
    }
    bool copy = true;
    if ((rec->u34 & 1) == 0) {
        COB_Pt3s_ d;
        COB_Vec3Sub((COB_tt_Vector3*)&d, p, q);
        float sq = COB_f32_Vec3SqrNorm((const COB_tt_Vector3*)&d);
        copy = !(sq >= 1.0f);
    }
    if (copy) {
        flags |= 1;
        COB_Vec3Copy(q, p);
    }
    if (flag != 0) rec->u38 = flags;
    else rec->u3C = flags;
}

// Re-links one path record after a blocked step: ray-casts the two ends, then rebuilds the record's two nodes and
// link (u0E/u12 nodes, u10 link, u18 = 2). Returns 1 when the record was rebuilt.
extern "C" long fn_8013F87C(void* self, void* layer, unsigned short idx);
// NONMATCHING: 76.5% scheduling of the two ray casts and the stack argument stores (logic follows the asm)
extern "C" long fn_80147DC8(COB* self, COB_tt_Layer* layer, COB_NavPathE_* rec, unsigned long a6, unsigned long a7, unsigned long a8, unsigned long a9) {
    if (rec->u34 != 0) return 0;
    if (rec->u38 & 2) return 0;
    unsigned long k1 = (a6 & 0xFF) | (a7 << 8);
    unsigned long k2 = (a8 & 0xFF) | (a9 << 8);
    COB_tt_Vector3* p1 = (COB_tt_Vector3*)((char*)rec + 0x48);
    COB_tt_Vector3* p2 = (COB_tt_Vector3*)((char*)rec + 0x50);
    unsigned short cnt = rec->u18;
    if (cnt == 0 || cnt > 2) {
        if (self->NavWallRayCast(layer, p1, k1, 0xFFFF, 0xFFFF, p2, k2, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x7C) != 0) return 0;
    } else {
        if (self->NavWallRayCast(layer, p1, k1, 0xFFFF, 0xFFFF, p2, k2, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x74) != 0) {
            rec->u34 |= 0x20;
            return 0;
        }
        if (rec->u10 != 0xFFFF) {
            if (fn_8013F87C(self, layer, rec->u10) == 0) {
                rec->u34 |= 0x20;
                return 0;
            }
        }
    }
    if (rec->u0E != 0xFFFF) {
        self->NavNodeDel(layer, rec->u0E);
        rec->u0E = 0xFFFF;
        rec->u10 = 0xFFFF;
    }
    rec->u0E = self->NavNodeAdd(layer, p1, a6, a7, 0xFFFF, 0xFFFF, 4, rec->scr4, 0xFFFF);
    if (rec->u12 != 0xFFFF) {
        self->NavNodeDel(layer, rec->u12);
        rec->u12 = 0xFFFF;
    }
    rec->u12 = self->NavNodeAdd(layer, p2, a8, a9, 0xFFFF, 0xFFFF, 4, rec->scr4, 0xFFFF);
    rec->u18 = 2;
    rec->p40[0] = rec->u12;
    rec->u10 = self->NavLinkAdd(layer, rec->u0E, rec->u12, 0x10, 0, 0.0f, 0);
    rec->p44[0] = rec->u10;
    COB_tt_NavLink_* L = self->NavLinkGet(layer, rec->u10);
    rec->f8 = L->f18;
    return 1;
}

// Path-record repair (variant of fn_80147DC8 for records with 3+ nodes): ray-casts the last segment, rebuilds the
// tail node or link when the cast is clear, otherwise flags the record 0x40.
// NONMATCHING: 83.7% rebuilt-record branch order and register allocation (logic follows the asm)
extern "C" void fn_80148080(COB* self, COB_tt_Layer* layer, COB_NavPathE_* rec, unsigned long a6, unsigned long a7) {
    if (rec->u34 != 0) return;
    if ((rec->u24 & 2) == 0) return;
    if (rec->u18 <= 2) return;
    if (rec->u38 & 2) return;
    if ((rec->u38 & 1) == 0) return;
    COB_NavNode_* P = self->NavNodeGet(layer, rec->p40[rec->u18 - 3]);
    unsigned long k = (a6 & 0xFF) | (a7 << 8);
    COB_tt_Vector3* p1 = (COB_tt_Vector3*)((char*)rec + 0x48);
    if (rec->u18 > 2) {
        long ray = self->NavWallRayCast(layer, p1, k, 0xFFFF, 0xFFFF, (COB_tt_Vector3*)P->pos, P->u18, P->aux, P->u0C, 0xFFFF, 0xFFFF, 0x75);
        if (ray == 0 && fn_8013F87C(self, layer, rec->u10) != 0) {
            if (rec->u0E != 0xFFFF) {
                self->NavNodeDel(layer, rec->u0E);
                rec->u0E = 0xFFFF;
                rec->u10 = 0xFFFF;
            }
            rec->u0E = self->NavNodeAdd(layer, p1, a6, a7, 0xFFFF, 0xFFFF, 4, rec->scr4, 0xFFFF);
            rec->u18 = rec->u18 - 1;
            rec->u10 = self->NavLinkAdd(layer, rec->u0E, rec->p40[rec->u18 - 2], 0x10, 0, 0.0f, 0);
            return;
        }
    }
    COB_NavNode_* Q = self->NavNodeGet(layer, rec->p40[rec->u18 - 2]);
    long ray2 = self->NavWallRayCast(layer, p1, k, 0xFFFF, 0xFFFF, (COB_tt_Vector3*)Q->pos, Q->u18, Q->aux, Q->u0C, 0xFFFF, 0xFFFF, 0x74);
    if (ray2 != 0) {
        rec->u34 |= 0x40;
        return;
    }
    if (fn_8013F87C(self, layer, rec->u10) != 0) {
        if (rec->u0E != 0xFFFF) {
            self->NavNodeDel(layer, rec->u0E);
            rec->u0E = 0xFFFF;
            rec->u10 = 0xFFFF;
        }
        rec->u0E = self->NavNodeAdd(layer, p1, a6, a7, 0xFFFF, 0xFFFF, 4, rec->scr4, 0xFFFF);
        rec->u10 = self->NavLinkAdd(layer, rec->u0E, rec->p40[rec->u18 - 2], 0x10, 0, 0.0f, 0);
        return;
    }
    rec->u34 |= 0x40;
}

// Repairs the tail of a path record: when the wall ray cast fails (or the link check fails) the record is flagged
// 0x80; otherwise its second node and link are re-added.
// NONMATCHING: 93.3% register allocation of the ray-cast arguments (logic follows the asm)
extern "C" void fn_801483AC(COB* self, COB_tt_Layer* layer, COB_NavPathE_* rec, unsigned long a6, unsigned long a7) {
    if (rec->u34 != 0) return;
    if ((rec->u24 & 2) == 0) return;
    if (rec->u18 <= 2) return;
    if (rec->u3C & 2) return;
    if ((rec->u3C & 1) == 0) return;
    COB_NavNode_* Q = self->NavNodeGet(layer, rec->p40[1]);
    unsigned long k = (a6 & 0xFF) | (a7 << 8);
    long ray = self->NavWallRayCast(layer, (COB_tt_Vector3*)Q->pos, Q->u18, Q->aux, Q->u0C,
                                    (COB_tt_Vector3*)((char*)rec + 0x50), k, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x74);
    if (ray != 0 || fn_8013F87C(self, layer, rec->p44[0]) == 0) {
        rec->u34 |= 0x80;
        return;
    }
    if (rec->u12 != 0xFFFF) {
        self->NavNodeDel(layer, rec->u12);
        rec->u12 = 0xFFFF;
    }
    rec->u12 = self->NavNodeAdd(layer, (COB_tt_Vector3*)((char*)rec + 0x50), a6, a7, 0xFFFF, 0xFFFF, 4, rec->scr4, 0xFFFF);
    rec->p40[0] = rec->u12;
    rec->p44[0] = self->NavLinkAdd(layer, rec->p40[1], rec->p40[0], 0x10, 0, 0.0f, 0);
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

// Updates one path record: re-derives its wall flags (0x100..0x800 and 0x4000/0x8000) from the two boundary tests,
// rebuilds its nodes or re-runs the path search (fn_80146294), and recomputes the record cost.
// NONMATCHING: 98.0% register use of the rebuild paths (logic follows the asm)
extern "C" unsigned long fn_80142884(void* self, unsigned short a, unsigned long b);
extern "C" void fn_8014872C(COB* self, unsigned long* idxp, unsigned short layerIdx, unsigned short arg3, COB_tt_Vector3* arg4, COB_tt_Vector3* arg5, unsigned long arg6, unsigned long arg7, float farg0) {
    fn_80148670(self, layerIdx);
    COB_tt_Layer* layer = self->layers[layerIdx];
    if (*idxp == 0xFFFFFFFF) *idxp = fn_80142884(self, arg3, arg6);
    COB_NavPathE_* rec = (COB_NavPathE_*)(lbl_804B2AC8.p24 + *idxp * 0x58);
    rec->u24 &= ~4UL;
    unsigned long old38 = rec->u38;
    unsigned long old3C = rec->u3C;
    unsigned long flags = arg7;
    unsigned long sp1C, sp18, sp14, sp10;
    fn_80147BFC(self, layer, rec, arg4, &sp1C, &sp18, 1, farg0);
    if (rec->u38 & 0x18) {
        rec->u34 = 0;
        rec->u24 = 1;
        fn_80148564(self, (COB_FlagsM_*)rec);
        return;
    }
    fn_80147BFC(self, layer, rec, arg5, &sp14, &sp10, 0, farg0);
    rec->u34 &= ~1UL;
    unsigned long t5 = *(unsigned long*)lbl_804B2AF0 & 1;
    if (t5 == 0 && (rec->u3C & 0x18) != 0) {
        rec->u34 = 0;
        rec->u24 = 1;
        fn_80148564(self, (COB_FlagsM_*)rec);
        return;
    }
    if (rec->u34 == 0) {
        unsigned long r4 = rec->u24;
        if ((r4 & 2) == 0) {
            if ((old38 & 0x10) && !(rec->u38 & 0x10)) rec->u34 |= 0x100;
            else if ((old38 & 8) && !(rec->u38 & 8)) rec->u34 |= 0x100;
            else if ((r4 & 0x4000) && (rec->u38 & 1)) rec->u34 |= 0x100;
            else if ((old3C & 0x10) && !(rec->u3C & 0x10)) rec->u34 |= 0x200;
            else if ((old3C & 8) && !(rec->u3C & 8)) rec->u34 |= 0x200;
            else if ((r4 & 0x8000) && (rec->u3C & 1)) rec->u34 |= 0x200;
        } else if (r4 & 0x10) {
            if (t5 == 0) rec->u34 |= 0x400;
            else if (rec->u3C & 1) rec->u34 |= 0x200;
        }
    }
    if (fn_80147DC8(self, layer, rec, sp1C, sp18, sp14, sp10) != 0) {
        rec->u34 = 0;
        rec->u24 = 3;
        fn_80148564(self, (COB_FlagsM_*)rec);
        return;
    }
    fn_801483AC(self, layer, rec, sp14, sp10);
    fn_80148080(self, layer, rec, sp1C, sp18);
    if (rec->u34 != 0) {
        rec->u18 = 0;
        rec->u34 = 0;
        rec->u24 = 0;
    }
    unsigned long f24 = rec->u24;
    if (f24 & 1) {
        if (f24 & 2) {
            rec->f8 = 0.0f;
            if (rec->u18 > 1) {
                COB_tt_NavLink_* L = self->NavLinkGet(layer, rec->u10);
                if (L->f0C & 4) {
                    COB_Pt3s_ d2;
                    COB_tt_Vector3* pb = (COB_tt_Vector3*)self->NavNodeGet(layer, L->u2)->pos;
                    COB_Vec3Sub((COB_tt_Vector3*)&d2, (const COB_tt_Vector3*)self->NavNodeGet(layer, L->u0)->pos, pb);
                    L->f18 = 0.01f * COB_f32_Vec3Norm((const COB_tt_Vector3*)&d2);
                }
                rec->f8 = rec->f8 + self->NavLinkGet(layer, rec->u10)->f18;
                for (long i = (long)rec->u18 - 3; i >= 0; i--) {
                    rec->f8 = rec->f8 + self->NavLinkGet(layer, rec->p44[i])->f18;
                }
            }
        }
        fn_80148564(self, (COB_FlagsM_*)rec);
        return;
    }
    rec->u18 = 0;
    rec->u1A = 0;
    rec->u34 = 0;
    rec->u24 &= ~2UL;
    unsigned long u20 = rec->u20;
    if (u20 == 0xFFFFFFFF || u20 < lbl_804B2AC8.uC) {
        rec->u20 = lbl_804B2AC8.u10;
        lbl_804B2AC8.u10 = lbl_804B2AC8.u10 + 1;
    }
    if (rec->u20 >= lbl_804B2AC8.uC + lbl_804B2AC8.u14) {
        fn_80148564(self, (COB_FlagsM_*)rec);
        return;
    }
    rec->u20 = 0xFFFFFFFF;
    if (rec->u38 & 2) flags |= 0x40;
    if (rec->u3C & 2) flags |= 0x80;
    rec->u24 |= 1;
    if ((flags & 0x40) == 0) {
        if (rec->u0E != 0xFFFF) {
            self->NavNodeDel(layer, rec->u0E);
            rec->u0E = 0xFFFF;
            rec->u10 = 0xFFFF;
        }
        rec->u0E = self->NavNodeAdd(layer, (COB_tt_Vector3*)((char*)rec + 0x48), sp1C, sp18, 0xFFFF, 0xFFFF, 0x2C, (SCR*)arg6, 0xFFFF);
        if (self->NavNodeGet(layer, rec->u0E)->nlinks == 0) {
            rec->u24 |= 0x4000;
            self->NavNodeDel(layer, rec->u0E);
            rec->u0E = 0xFFFF;
            rec->u10 = 0xFFFF;
            fn_80148564(self, (COB_FlagsM_*)rec);
            return;
        }
    }
    if (sp10 != 0xFFFFFFFF && (flags & 0x80) == 0) {
        if (rec->u12 != 0xFFFF) {
            self->NavNodeDel(layer, rec->u12);
            rec->u12 = 0xFFFF;
        }
        rec->u12 = self->NavNodeAdd(layer, (COB_tt_Vector3*)((char*)rec + 0x50), sp14, sp10, 0xFFFF, 0xFFFF, 0x4C, (SCR*)arg6, rec->u0E);
        if (self->NavNodeGet(layer, rec->u12)->nlinks == 0) {
            rec->u24 |= 0x8000;
            if ((*(unsigned long*)lbl_804B2AF0 & 1) != 0) {
                self->NavNodeDel(layer, rec->u12);
                rec->u12 = 0xFFFF;
            } else {
                self->NavNodeDel(layer, rec->u0E);
                rec->u0E = 0xFFFF;
                self->NavNodeDel(layer, rec->u12);
                rec->u12 = 0xFFFF;
                fn_80148564(self, (COB_FlagsM_*)rec);
                return;
            }
        }
    }
    fn_80146294(self, rec, rec->u0E, (unsigned long)((char*)rec + 0x48), rec->u12, (COB_tt_Vector3*)((char*)rec + 0x50));
    fn_80148564(self, (COB_FlagsM_*)rec);
}

// Element table loader: per layer a list of entries (count + array of 0x18-byte records with their point,
// slot and index lists). Version gates: the second list needs u8 > 4 (the third is always read).
struct COB_Elem4_ { unsigned short a; unsigned short b; };
struct COB_ElemP_ {
    unsigned short u0; unsigned short u2; unsigned short u4; unsigned short u6;
    unsigned short u8; unsigned short uA;
    COB_Elem4_* p0C; COB_Elem4_* p10; unsigned short* p14;
};
struct COB_ElemE_ { unsigned long n; COB_ElemP_** arr; };
struct COB_LayerE_ { char p0[0x74]; unsigned long n74; COB_ElemE_* p78; };
extern "C" unsigned char fn_8002C964(void* s, long a, long b);

// NONMATCHING: 98.9% register allocation of the loops (loads and stores match)
void COB::ElemDataLoad(unsigned char** s, COB_tt_Layer* layer) {
    COB_LayerE_* L = (COB_LayerE_*)layer;
    L->n74 = fn_8002CCDC(s, 2, 0, 0);
    L->p78 = (COB_ElemE_*)fn_8001CBD8(lbl_804A807C, L->n74 * 8);
    for (unsigned long k = 0; k < L->n74; k++) {
        COB_ElemE_* e = &L->p78[k];
        e->n = fn_8002CCDC(s, 2, 0, 0);
        e->arr = (COB_ElemP_**)fn_8001CBD8(lbl_804A807C, e->n * 4);
        for (unsigned long j = 0; j < e->n; j++) {
            if (fn_8002C964(s, 2, 0) != 0) {
                e->arr[j] = (COB_ElemP_*)fn_8001CBD8(lbl_804A807C, 0x18);
                e->arr[j]->u0 = fn_8002CC1C(s, 2, 0);
                e->arr[j]->u2 = e->arr[j]->u0;
                e->arr[j]->p0C = (COB_Elem4_*)fn_8001CBD8(lbl_804A807C, e->arr[j]->u0 * 4);
                for (unsigned long q = 0; q < e->arr[j]->u0; q++) {
                    e->arr[j]->p0C[q].a = fn_8002CC1C(s, 2, 0);
                    e->arr[j]->p0C[q].b = fn_8002CC1C(s, 2, 0);
                }
                if (this->u8 > 4) {
                    e->arr[j]->u4 = fn_8002CC1C(s, 2, 0);
                    e->arr[j]->u6 = e->arr[j]->u4;
                    e->arr[j]->p10 = (COB_Elem4_*)fn_8001CBD8(lbl_804A807C, e->arr[j]->u4 * 4);
                    for (unsigned long q = 0; q < e->arr[j]->u4; q++) {
                        e->arr[j]->p10[q].a = fn_8002CC1C(s, 2, 0);
                        e->arr[j]->p10[q].b = fn_8002CC1C(s, 2, 0);
                    }
                } else {
                    e->arr[j]->u4 = 0;
                    e->arr[j]->u6 = 0;
                    e->arr[j]->p10 = 0;
                }
                e->arr[j]->u8 = fn_8002CC1C(s, 2, 0);
                e->arr[j]->uA = e->arr[j]->u8;
                e->arr[j]->p14 = (unsigned short*)fn_8001CBD8(lbl_804A807C, e->arr[j]->u8 * 2);
                for (unsigned long q = 0; q < e->arr[j]->u8; q++) {
                    e->arr[j]->p14[q] = fn_8002CC1C(s, 2, 0);
                }
            } else {
                e->arr[j] = 0;
            }
        }
    }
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
