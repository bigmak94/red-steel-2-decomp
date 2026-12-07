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
    void* NavWallBitCheck(COB_tt_Layer* layer, unsigned short idx, unsigned short bit);
    void NavWallBitReset(COB_tt_Layer* layer);
    void NavNextTriGet(unsigned long& a, unsigned long& b, float f, MTH_tt_Vector3* p, MTH_tt_Vector3* q, float& t, MTH_tt_Vector3* r);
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
    COB_Pt3s_ pos[2];                  // +0x48 start / +0x50 goal position
};
// Accessors for the two end positions of a path record (start +0x48, goal +0x50, COB points).
inline COB_tt_Vector3* COB_PathPosA(COB_NavPathE_* r) { return (COB_tt_Vector3*)r->pos; }
inline COB_tt_Vector3* COB_PathPosB(COB_NavPathE_* r) { return (COB_tt_Vector3*)(r->pos + 1); }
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

// NONMATCHING: 97.8% register allocation only (every variable one register off; logic and layout follow the asm)
extern "C" void fn_80146294(COB* self, COB_NavPathE_* rec, unsigned short start, unsigned long unused3, unsigned short goal, COB_tt_Vector3* target) {
    MTH_Heap_ heap;
    NavSet_ open, closed;
    COB_Pt3s_ nrm;
    COB_Pt3s_ d;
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
    nrm.y = 0;
    nrm.x = 0;
    unsigned long side = 1;
    nrm.z = 0.0f;
    unsigned short best = 0xFFFF;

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
            float tf = node->h + 0.01f * node->g;
            if (best == 0xFFFF || tf < bestF) {
                bestF = tf;
                best = cur;
            }
        }

        unsigned long fromCorner = 0;
        unsigned long hasDir = 0;
        if (node->parent != 0xFFFF) {
            COB_tt_NavLink_* pl = self->NavLinkGet(layer, node->link);
            unsigned long fl = pl->f0C;
            if (fl & 4) {
                fromCorner = 0;
            } else if (node->flags & 1) {
                fromCorner = 1;
            } else {
                side = fl & 2;
                hasDir = 1;
                if (pl->u0 == cur) side = fl & 1;
                if (side != 0) {
                    nrm.x = (short)(node->pos->y - self->NavNodeGet(layer, node->parent)->pos->y);
                    nrm.y = (short)(self->NavNodeGet(layer, node->parent)->pos->x - node->pos->x);
                } else {
                    nrm.x = (short)(self->NavNodeGet(layer, node->parent)->pos->y - node->pos->y);
                    nrm.y = (short)(node->pos->x - self->NavNodeGet(layer, node->parent)->pos->x);
                }
            }
        }
        short ny = nrm.y;

        for (long k = 0; k < node->nlinks; k++) {
            COB_tt_NavLink_* L = self->NavLinkGet(layer, node->links[k]);
            unsigned short other = L->u0;
            unsigned long dir;
            unsigned long same;
            if (L->u0 == cur) {
                dir = 0;
                other = L->u2;
                same = L->f0C & 1;
            } else {
                dir = 0x40;
                same = L->f0C & 2;
            }
            if (node->parent == other) continue;
            if ((L->f0C & 0x10) != 0 && (node->flags & 4) == 0 && other != goal) continue;

            COB_NavNode_* O = self->NavNodeGet(layer, other);
            if (O->aux != 0xFFFF && (self->NavWallGet(layer, O->aux)->flags & 2) != 0) continue;

            if (hasDir != 0) {
                if (side != 0 && same != 0) continue;
                if (side == 0 && same == 0) continue;
                d.x = (short)(O->pos->x - node->pos->x);
                long dot = nrm.x * d.x;
                d.y = (short)(O->pos->y - node->pos->y);
                if ((float)(dot + ny * d.y) > 0.001f) continue;
            }

            if (fromCorner != 0) dir |= 1;
            if (fn_8013F950(self, layer, node->links[k], dir) == 0) continue;

            float g = node->g + fn_8013F00C(self, layer, L, dir);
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
        rec->u24 |= 2;
        if (best != goal) rec->u24 |= 0x10;
        unsigned short c = best;
        while (c != start) {
            COB_NavNode_* nd = self->NavNodeGet(layer, c);
            COB_tt_NavLink_* L = self->NavLinkGet(layer, nd->link);
            rec->p40[rec->u18] = c;
            rec->p44[rec->u18] = nd->link;
            rec->f8 = rec->f8 + L->f18;
            rec->u18++;
            c = nd->parent;
        }
        rec->p40[rec->u18++] = start;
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

// NONMATCHING: 99.8% float register numbering of the clamp constants (logic follows the asm)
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
    lbl_8054DED4[lbl_8054DED0++] = (arg3 & 0xFF) | (arg4 << 8);

    MTH_tt_Vector3* tv[3];
    MTH_tt_Vector3 v20, v14, v8;
    unsigned long i;
    unsigned short r30;
    unsigned long r29;
    char* rec28;
    char* gb = *(char**)((char*)self + 0x24);
    char* tri = *(char**)(*(char**)(gb + 0x60) + arg3 * 0x18 + 8) + arg4 * 0xC;
    rec28 = *(char**)(*(char**)(gb + 0x6C) + arg3 * 8 + 4) + arg4 * 0x1C;
    char* vb = *(char**)(gb + 0x28);
    tv[0] = (MTH_tt_Vector3*)(vb + *(unsigned short*)(tri + 0) * 0xC);
    tv[1] = (MTH_tt_Vector3*)(vb + *(unsigned short*)(tri + 2) * 0xC);
    tv[2] = (MTH_tt_Vector3*)(vb + *(unsigned short*)(tri + 4) * 0xC);

    for (i = 0; i < 3; i++) {
        r29 = *(unsigned long*)(rec28 + i * 4);
        r30 = *(unsigned short*)(rec28 + 0xC + i * 2);
        if (r30 == 0xFFFF) continue;
        if (r29 == 0xFFFFFFFF) continue;
        unsigned long k; unsigned long key;
        key = (unsigned long)(r30 & 0xFF) | (r29 << 8);
        for (k = 0; k < lbl_8054DED0; k++) {
            if (lbl_8054DED4[k] == key) break;
        }
        if (k < lbl_8054DED0) continue;

        fn_80010CE0(&v14, arg2, tv[i]);
        fn_80010CE0(&v20, tv[(i + 1) % 3], tv[i]);
        float len = fn_8001B77C(&v20);
        float t = MTH_f32_Vec3DotProduct(&v14, &v20) / len;
        float lo = 0.0f; float hi = 1.0f;
        float c = (float)__fsel(t - hi, 1.0, (float)__fsel(t - lo, t, 0.0));
        fn_80015FD4(&v20, &v20, c);
        MTH_Vec3Add(&v20, &v20, tv[i]);
        fn_80010CE0(&v8, arg2, &v20);
        if (fn_8001B77C(&v8) > *(float*)((char*)arg1 + 0x70) * *(float*)((char*)arg1 + 0x70)) continue;
        fn_80146B58(self, arg1, arg2, r30, r29);
    }
}

// Wall slide: pushes the point p (COB units) out of the walls found around the triangle (*a, *b) by the
// visited-triangle walk (fn_80146B58), up to the iteration count of the pond state (+0x4C4). Edges closer than
// the layer distance (+0x70) push the point along the edge normal; edge ends snap it to the wall corner. Each
// round re-locates the triangle (NavNextTriGet); at the end the point height is put back on the triangle plane.
// Returns 1 when the point moved.
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void COB_Vec3Copy(COB_tt_Vector3* d, const COB_tt_Vector3* s);
void COB_Vec3Copy(MTH_tt_Vector3* d, const COB_tt_Vector3* s);
extern "C" void fn_80147718(MTH_tt_Vector3* d, const COB_Pt3s_* a, const COB_Pt3s_* b);
extern "C" void fn_80147794(COB_Pt3s_* d, const MTH_tt_Vector3* v);

// Element lists of a layer (see COB::ElemDataLoad): per entry the wall/edge pairs to test.
struct COB_Elem4_ { unsigned short a; unsigned short b; };
struct COB_ElemP_ {
    unsigned short u0; unsigned short u2; unsigned short u4; unsigned short u6;
    unsigned short u8; unsigned short uA;
    COB_Elem4_* p0C; COB_Elem4_* p10; unsigned short* p14;
};
struct COB_ElemE_ { unsigned long n; COB_ElemP_** arr; };
// Wall polygon returned by NavWallBitCheck: point count, flags, edge lengths and points (COB units).
struct COB_WallP_ { unsigned short n; char p2[6]; unsigned long flags; unsigned short* vidx; char p10[8]; float* len; COB_Pt3s_* pts; MTH_tt_Vector3* verts; };
// Layer fields used by the wall slide: base index, slide distance, element lists and the wall records.
struct COB_LayerS_ { unsigned short u0; unsigned short u2; char p4[0xC - 4]; unsigned short uC; char pE[4]; unsigned short u12; char p14[0x70 - 0x14]; float f70; char p74[4]; COB_ElemE_* p78; char p7C[0x98 - 0x7C]; char* p98; };
struct COB_PondS_ { unsigned long u0; unsigned long u4; unsigned long u8; unsigned long uC; unsigned long u10; char p14[0x4BC - 0x14]; unsigned long u4BC; char p4C0[4]; unsigned long u4C4; char p4C8[4]; float f4CC; };
struct COB_GeoS_ { char p0[0x28]; MTH_tt_Vector3* verts; char p2C[0x60 - 0x2C]; char* tris; };

extern "C" long fn_80146E74(COB* self, COB_tt_Layer* layer, COB_tt_Vector3* p, unsigned long* a, unsigned long* b) {
    MTH_tt_Vector3 v60, p54, v48, v3C, v30, v24, v18, vC;
    float t;
    long again;
    long ret;
    unsigned long i;
    unsigned long iter;
#define pond ((COB_PondS_*)lbl_804B2AF0)
    ret = 0;
    again = 1;
    iter = 0;
    COB_LayerS_* L = (COB_LayerS_*)layer;
#define P ((COB_Pt3s_*)p)
    while (iter < pond->u4C4 && again != 0 && *a != 0xFFFFFFFF) {
        iter++;
        again = 0;
        COB_Vec3Copy(&v3C, p);
        lbl_8054DED0 = 0;
        fn_80146B58(self, layer, &v3C, *a, *b);
        for (i = 0; i < lbl_8054DED0; i++) {
            unsigned long key = lbl_8054DED4[i];
            COB_ElemP_* E = L->p78[key & 0xFF].arr[key >> 8];
            if (E == 0) continue;
            unsigned long k;
            unsigned short e;
            for (k = 0; k < E->u0; k++) {
                e = E->p0C[k].b;
                COB_WallP_* W = (COB_WallP_*)self->NavWallBitCheck(layer, E->p0C[k].a, e);
                if (W == 0) continue;
                fn_80147718(&v48, P, &W->pts[e]);
                fn_80147718(&v60, &W->pts[(e + 1) % W->n], &W->pts[e]);
                v60.z = 0.0f;
                float len = W->len[e];
                fn_80015FD4(&v60, &v60, 1.0f / len);
                float dot = MTH_f32_Vec3DotProduct(&v48, &v60);
                float thr = L->f70;
                if (dot >= -thr && dot <= len + thr) {
                    p54.x = -v60.y;
                    p54.y = v60.x;
                    p54.z = 0.0f;
                    float d2 = MTH_f32_Vec3DotProduct(&v48, &p54);
                    if (d2 < 0.0f && d2 > -L->f70) {
                        if (dot < 0.0) {
                            fn_80147718(&v30, &W->pts[e], &W->pts[(e + W->n - 1) % W->n]);
                            MTH_Vec3CrossProduct(&v24, &v30, &v60);
                            if (!(v24.z < 0.0f)) {
                                COB_Vec3Copy(p, (const COB_tt_Vector3*)&W->pts[e]);
                                again = 1;
                                ret = 1;
                            }
                        } else if (dot > len) {
                            fn_80147718(&v30, &W->pts[(e + 2) % W->n], &W->pts[(e + 1) % W->n]);
                            MTH_Vec3CrossProduct(&v24, &v30, &v60);
                            if (!(v24.z > 0.0f)) {
                                COB_Vec3Copy(p, (const COB_tt_Vector3*)&W->pts[(e + 1) % W->n]);
                                again = 1;
                                ret = 1;
                            }
                        } else {
                            fn_80015FD4(&p54, &p54, d2 - 0.01f);
                            fn_80147794(P, &p54);
                            again = 1;
                            ret = 1;
                        }
                    }
                }
            }
            for (k = 0; k < E->u4; k++) {
                e = E->p10[k].b;
                unsigned short w = E->p10[k].a;
                COB_WallP_* W = (COB_WallP_*)self->NavWallBitCheck(layer, w, e);
                if (W == 0) continue;
                unsigned long f = W->flags;
                if (f & 2) continue;
                if (f & 1) {
                    char* R = L->p98 + (w - L->u2) * 0x304;
                    if ((pond->u4 != 0xFFFFFFFF && (*(unsigned long*)(R + 0x140) & pond->u4) == 0)
                        || (*(unsigned long*)(R + 0x140) & pond->u8) != 0
                        || (*(unsigned long*)(R + 0x140) & pond->u4BC) != 0) {
                        fn_80147718(&v48, P, &W->pts[e]);
                        fn_80147718(&v60, &W->pts[(e + 1) % W->n], &W->pts[e]);
                        v60.z = 0.0f;
                        float len = W->len[e];
                        fn_80015FD4(&v60, &v60, 1.0f / len);
                        float dot = MTH_f32_Vec3DotProduct(&v48, &v60);
                        if (dot >= 0.0 && dot <= len) {
                            p54.x = -v60.y;
                            p54.y = v60.x;
                            p54.z = 0.0f;
                            float d2 = MTH_f32_Vec3DotProduct(&v48, &p54);
                            if (d2 < 0.0f && d2 > -L->f70) {
                                again = 1;
                                ret = 1;
                                fn_80015FD4(&p54, &p54, d2 - 0.01f);
                                fn_80147794(P, &p54);
                            }
                        }
                    }
                } else {
                    fn_80147718(&v48, P, &W->pts[e]);
                    fn_80147718(&v60, &W->pts[(e + 1) % W->n], &W->pts[e]);
                    v60.z = 0.0f;
                    float len = W->len[e];
                    fn_80015FD4(&v60, &v60, 1.0f / len);
                    float dot = MTH_f32_Vec3DotProduct(&v48, &v60);
                    float thr = L->f70;
                    if (dot >= -thr && dot <= len + thr) {
                        p54.x = -v60.y;
                        p54.y = v60.x;
                        p54.z = 0.0f;
                        float d2 = MTH_f32_Vec3DotProduct(&v48, &p54);
                        if (d2 < 0.0f && d2 > -L->f70) {
                            if (dot < 0.0) {
                                fn_80147718(&v30, &W->pts[e], &W->pts[(e + W->n - 1) % W->n]);
                                MTH_Vec3CrossProduct(&v24, &v30, &v60);
                                if (!(v24.z < 0.0f)) {
                                    COB_Vec3Copy(p, (const COB_tt_Vector3*)&W->pts[e]);
                                    again = 1;
                                    ret = 1;
                                }
                            } else if (dot > len) {
                                fn_80147718(&v30, &W->pts[(e + 2) % W->n], &W->pts[(e + 1) % W->n]);
                                MTH_Vec3CrossProduct(&v24, &v30, &v60);
                                if (!(v24.z > 0.0f)) {
                                    COB_Vec3Copy(p, (const COB_tt_Vector3*)&W->pts[(e + 1) % W->n]);
                                    again = 1;
                                    ret = 1;
                                }
                            } else {
                                fn_80015FD4(&p54, &p54, d2 - 0.01f);
                                fn_80147794(P, &p54);
                                again = 1;
                                ret = 1;
                            }
                        }
                    }
                }
            }
        }
        if (again != 0) {
            COB_Vec3Copy(&v18, p);
            self->NavNextTriGet(*a, *b, 1.0f, &v3C, &v18, t, &v30);
        }
        self->NavWallBitReset(layer);
    }
    self->NavWallBitReset(layer);
    if (*a != 0xFFFFFFFF && *b != 0xFFFFFFFF) {
        COB_Vec3Copy(&v18, p);
        COB_GeoS_* G = *(COB_GeoS_**)((char*)self + 0x24);
        fn_80010CE0(&vC, &G->verts[*(unsigned short*)(*(char**)(G->tris + *a * 0x18 + 8) + *b * 0xC)], &v18);
        t = MTH_f32_Vec3DotProduct(&vC, (MTH_tt_Vector3*)(*(char**)((*(COB_GeoS_**)((char*)self + 0x24))->tris + *a * 0x18 + 0xC) + *b * 0xC));
        t = t / ((MTH_tt_Vector3*)(*(char**)((*(COB_GeoS_**)((char*)self + 0x24))->tris + *a * 0x18 + 0xC) + *b * 0xC))->z;
        P->z = 100.0f * t + P->z;
    }
    return ret;
}
#undef pond
#undef P

// Scaled difference of two layer points into a float vector (0.01 units).
extern "C" void fn_80147718(MTH_tt_Vector3* d, const COB_Pt3s_* a, const COB_Pt3s_* b) {
    d->x = 0.01f * (float)(a->x - b->x);
    d->y = 0.01f * (float)(a->y - b->y);
    d->z = 0.01f * (a->z - b->z);
}

// Moves a layer point by a vector scaled by 100 (truncated to integer units).
// NONMATCHING: 96.9% float register numbering only
extern "C" void fn_80147794(COB_Pt3s_* d, const MTH_tt_Vector3* v) {
    float tx = 100.0f * v->x;
    float ty = 100.0f * v->y;
    float tz = d->z - 100.0f * v->z;
    d->x -= (short)tx;
    d->y -= (short)ty;
    d->z = tz;
}

// Path-tail rewrite: when the path has 3+ nodes, drops the last node and re-links the tail (wall ray cast
// between the last two nodes, or a single link when the link is marked).
extern "C" void fn_801477F4(unsigned short idx) {
    COB_NavPathE_* rec = (COB_NavPathE_*)(lbl_804B2AC8.p24 + (unsigned long)idx * 0x58);
    COB_tt_Layer* layer = rec->owner->layers[rec->u0C];
    if (rec->u34 != 0) return;
    if ((rec->u24 & 2) == 0) return;
    if (rec->u18 < 3) return;
    rec->owner->NavLinkDel(layer, rec->u10);
    rec->u18--;
    COB_tt_NavLink_* L = rec->owner->NavLinkGet(layer, rec->p44[rec->u18 - 2]);
    if (L->f0C & 4) {
        rec->u10 = rec->owner->NavLinkAdd(layer, rec->u0E, rec->p40[rec->u18 - 2], 0x14, 0, 0.0f, 0);
        return;
    }
    COB_NavNode_* P = rec->owner->NavNodeGet(layer, rec->p40[rec->u18 - 1]);
    COB_Vec3Copy(COB_PathPosA(rec), (const COB_tt_Vector3*)P->pos);
    rec->owner->NavNodeDel(layer, rec->u0E);
    rec->u0E = rec->owner->NavNodeAdd(layer, (COB_tt_Vector3*)P->pos, (unsigned long)(P->u18 & 0xFF),
                                      P->u18 >> 8, 0xFFFF, 0xFFFF, 4, rec->scr4, 0xFFFF);
    COB_NavNode_* Q = rec->owner->NavNodeGet(layer, rec->p40[rec->u18 - 2]);
    rec->owner->NavWallRayCast(layer, (COB_tt_Vector3*)P->pos, P->u18, P->aux, P->u0C,
                               (COB_tt_Vector3*)Q->pos, Q->u18, Q->aux, Q->u0C, 0xFFFF, 0xFFFF, 0);
    rec->u10 = rec->owner->NavLinkAdd(layer, rec->u0E, rec->p40[rec->u18 - 2], 0x10, 0, 0.0f, 0);
}

// Tests whether the wall segment between two path nodes is passable for the given masks (returns 0/1).
struct MTH_tt_TrMatrix;
extern "C" void* fn_8006D108(void* a, long b, long c);
void MTH_TrMatrixVec3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
void COB_Vec3Copy(MTH_tt_Vector3* d, const COB_tt_Vector3* s);
extern "C" long fn_80147A28(COB* self, COB_tt_Layer* layer, COB_LayerU2_* arg2, unsigned short arg3, unsigned long arg4, unsigned long arg5, unsigned long arg6) {
    COB_NavWall_* W = self->NavWallGet(layer, arg3);
    unsigned long f = W->flags;
    if (f & 0x4000) return 0;
    if (f & 2) return 1;
    if (f & 0x80) {
        unsigned short k = W->u6;
        long idx = (long)k >> 5;
        if (((1UL << (k - (idx << 5))) & *(unsigned long*)(lbl_804B2AF0 + 0x41C + idx * 4)) != 0) return 0;
    } else {
        char* E = *(char**)((char*)layer + 0x98) + ((long)(unsigned short)arg3 - (long)((COB_LayerU2_*)layer)->u2) * 0x304;
        if (arg5 != 0xFFFFFFFF) {
            if ((*(unsigned long*)(E + 0x140) & arg5) == 0) return 0;
        }
        if ((*(unsigned long*)(E + 0x140) & arg6) != 0) return 0;
        if ((*(unsigned long*)(E + 0x13C) & 0x40) != 0) {
            MTH_tt_Vector3 v1, v2;
            COB_Pt3s_ d;
            COB_NavNode_* A = self->NavNodeGet(layer, arg2->u0);
            COB_NavNode_* B = self->NavNodeGet(layer, arg2->u2);
            if (arg4 & 0x40) {
                COB_Vec3Sub((COB_tt_Vector3*)&d, (const COB_tt_Vector3*)A->pos, (const COB_tt_Vector3*)B->pos);
            } else {
                COB_Vec3Sub((COB_tt_Vector3*)&d, (const COB_tt_Vector3*)B->pos, (const COB_tt_Vector3*)A->pos);
            }
            COB_Vec3Copy(&v1, (const COB_tt_Vector3*)&d);
            MTH_TrMatrixVec3Transform(&v2, (const MTH_tt_TrMatrix*)fn_8006D108(*(void**)((char*)self + 0x18), 1, 1), (const MTH_tt_Vector3*)(E + 0x50));
            if (MTH_f32_Vec3DotProduct(&v1, &v2) < 0.0f) return 0;
        }
    }
    return 1;
}

// Per-path-record flag update: tests the link/triangle at the record's current node, sets the 0x1..0x10 result
// bits and stores the word into +0x38 (flag != 0) or +0x3C. Bit 1 = the stored end point (+0x48/+0x50) was
// refreshed from p (forced by +0x34 bit 0, or p moved at least 1 squared COB unit away).
class K3D_geometric { public: unsigned short GMatID(unsigned long a, unsigned long b, unsigned long c); };
float COB_f32_Vec3SqrNorm(const COB_tt_Vector3* v);
// Pond node weights (+0x1C, one float per material id).
struct COB_PondN_ { char p0[0x1C]; float fNode[256]; };
// Squared distance of two COB points (inline helper).
inline float COB_DistSq(const COB_tt_Vector3* a, const COB_tt_Vector3* b) {
    COB_Pt3s_ d;
    COB_Vec3Sub((COB_tt_Vector3*)&d, a, b);
    return COB_f32_Vec3SqrNorm((const COB_tt_Vector3*)&d);
}
// NONMATCHING: 99.8% float register numbering of the two compares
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
            if (((COB_PondN_*)lbl_804B2AF0)->fNode[(unsigned short)id] == 0.0f) flags |= 8;
        } else {
            flags |= 0x10;
        }
    }
    if ((rec->u34 & 1) != 0 || COB_DistSq(p, q) >= 1.0f) {
        flags |= 1;
        COB_Vec3Copy(q, p);
    }
    if (flag != 0) rec->u38 = flags;
    else rec->u3C = flags;
}

// Re-links one path record after a blocked step: ray-casts the two ends, then rebuilds the record's two nodes and
// link (u0E/u12 nodes, u10 link, u18 = 2). Returns 1 when the record was rebuilt.
extern "C" long fn_8013F87C(void* self, void* layer, unsigned short idx);
extern "C" long fn_80147DC8(COB* self, COB_tt_Layer* layer, COB_NavPathE_* rec, unsigned long a6, unsigned long a7, unsigned long a8, unsigned long a9) {
    if (rec->u34 != 0) return 0;
    if (rec->u38 & 2) return 0;
    if (rec->u18 == 0 || rec->u18 > 2) {
        if (self->NavWallRayCast(layer, COB_PathPosA(rec), (a6 & 0xFF) | (a7 << 8), 0xFFFF, 0xFFFF,
                                 COB_PathPosB(rec), (a8 & 0xFF) | (a9 << 8), 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x7C) != 0) return 0;
    } else {
        if (self->NavWallRayCast(layer, COB_PathPosA(rec), (a6 & 0xFF) | (a7 << 8), 0xFFFF, 0xFFFF,
                                 COB_PathPosB(rec), (a8 & 0xFF) | (a9 << 8), 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x74) != 0
            || (rec->u10 != 0xFFFF && fn_8013F87C(self, layer, rec->u10) == 0)) {
            rec->u34 |= 0x20;
            return 0;
        }
    }
    if (rec->u0E != 0xFFFF) {
        self->NavNodeDel(layer, rec->u0E);
        rec->u0E = 0xFFFF;
        rec->u10 = 0xFFFF;
    }
    rec->u0E = self->NavNodeAdd(layer, COB_PathPosA(rec), a6, a7, 0xFFFF, 0xFFFF, 4, rec->scr4, 0xFFFF);
    if (rec->u12 != 0xFFFF) {
        self->NavNodeDel(layer, rec->u12);
        rec->u12 = 0xFFFF;
    }
    rec->u12 = self->NavNodeAdd(layer, COB_PathPosB(rec), a8, a9, 0xFFFF, 0xFFFF, 4, rec->scr4, 0xFFFF);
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
extern "C" void fn_80148080(COB* self, COB_tt_Layer* layer, COB_NavPathE_* rec, unsigned long a6, unsigned long a7) {
    if (rec->u34 != 0) return;
    if ((rec->u24 & 2) == 0) return;
    if (rec->u18 <= 2) return;
    if (rec->u38 & 2) return;
    if ((rec->u38 & 1) == 0) return;
    COB_NavNode_* P = self->NavNodeGet(layer, rec->p40[rec->u18 - 3]);
    if (rec->u18 > 2) {
        if (self->NavWallRayCast(layer, COB_PathPosA(rec), (a6 & 0xFF) | (a7 << 8), 0xFFFF, 0xFFFF,
                                 (COB_tt_Vector3*)P->pos, P->u18, P->aux, P->u0C, 0xFFFF, 0xFFFF, 0x75) == 0
            && fn_8013F87C(self, layer, rec->u10) != 0) {
            if (rec->u0E != 0xFFFF) {
                self->NavNodeDel(layer, rec->u0E);
                rec->u0E = 0xFFFF;
                rec->u10 = 0xFFFF;
            }
            rec->u0E = self->NavNodeAdd(layer, COB_PathPosA(rec), a6, a7, 0xFFFF, 0xFFFF, 4, rec->scr4, 0xFFFF);
            rec->u18--;
            rec->u10 = self->NavLinkAdd(layer, rec->u0E, rec->p40[rec->u18 - 2], 0x10, 0, 0.0f, 0);
            return;
        }
    }
    COB_NavNode_* Q = self->NavNodeGet(layer, rec->p40[rec->u18 - 2]);
    if (self->NavWallRayCast(layer, COB_PathPosA(rec), (a6 & 0xFF) | (a7 << 8), 0xFFFF, 0xFFFF,
                             (COB_tt_Vector3*)Q->pos, Q->u18, Q->aux, Q->u0C, 0xFFFF, 0xFFFF, 0x74) != 0
        || fn_8013F87C(self, layer, rec->u10) == 0) {
        rec->u34 |= 0x40;
        return;
    }
    if (rec->u0E != 0xFFFF) {
        self->NavNodeDel(layer, rec->u0E);
        rec->u0E = 0xFFFF;
        rec->u10 = 0xFFFF;
    }
    rec->u0E = self->NavNodeAdd(layer, COB_PathPosA(rec), a6, a7, 0xFFFF, 0xFFFF, 4, rec->scr4, 0xFFFF);
    rec->u10 = self->NavLinkAdd(layer, rec->u0E, rec->p40[rec->u18 - 2], 0x10, 0, 0.0f, 0);
}

// Repairs the tail of a path record: when the wall ray cast fails (or the link check fails) the record is flagged
// 0x80; otherwise its second node and link are re-added.
extern "C" void fn_801483AC(COB* self, COB_tt_Layer* layer, COB_NavPathE_* rec, unsigned long a6, unsigned long a7) {
    if (rec->u34 != 0) return;
    if ((rec->u24 & 2) == 0) return;
    if (rec->u18 <= 2) return;
    if (rec->u3C & 2) return;
    if ((rec->u3C & 1) == 0) return;
    COB_NavNode_* Q = self->NavNodeGet(layer, rec->p40[1]);
    unsigned long k = (a6 & 0xFF) | (a7 << 8);
    long ray = self->NavWallRayCast(layer, (COB_tt_Vector3*)Q->pos, Q->u18, Q->aux, Q->u0C,
                                    COB_PathPosB(rec), k, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x74);
    if (ray != 0 || fn_8013F87C(self, layer, rec->p44[0]) == 0) {
        rec->u34 |= 0x80;
        return;
    }
    if (rec->u12 != 0xFFFF) {
        self->NavNodeDel(layer, rec->u12);
        rec->u12 = 0xFFFF;
    }
    rec->u12 = self->NavNodeAdd(layer, COB_PathPosB(rec), a6, a7, 0xFFFF, 0xFFFF, 4, rec->scr4, 0xFFFF);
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
        rec->u0E = self->NavNodeAdd(layer, COB_PathPosA(rec), sp1C, sp18, 0xFFFF, 0xFFFF, 0x2C, (SCR*)arg6, 0xFFFF);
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
        rec->u12 = self->NavNodeAdd(layer, COB_PathPosB(rec), sp14, sp10, 0xFFFF, 0xFFFF, 0x4C, (SCR*)arg6, rec->u0E);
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
    fn_80146294(self, rec, rec->u0E, (unsigned long)COB_PathPosA(rec), rec->u12, COB_PathPosB(rec));
    fn_80148564(self, (COB_FlagsM_*)rec);
}

// Stock record passed to the script trigger for each candidate cover position (0x8C bytes).
struct SCR_tt_Signal_;
struct ViD_tt_Stock_;
struct COB_NavStock_ {
    long result;                       // +0x00 set by the script: 1 = accept and stop
    unsigned long node;                // +0x04 nav node index
    long wall;                         // +0x08 wall record index (-1 = none)
    long tri;                          // +0x0C last visited triangle key (-1 = none)
    char p10[4];
    float g;                           // +0x14 path cost to the node
    char p18[0x50 - 0x18];
    MTH_tt_Vector3 pos;                // +0x50 candidate position (world)
    MTH_tt_Vector3 dir;                // +0x5C wall normal (world)
    MTH_tt_Vector3 vPrev;              // +0x68 wall corner before (world)
    MTH_tt_Vector3 vCur;               // +0x74 wall corner (world)
    MTH_tt_Vector3 vNext;              // +0x80 wall corner after (world)
};
struct SCR { static unsigned long CallEGLTrigger(SCR_tt_Signal_* sig, ViD_tt_Stock_* stock, unsigned long flag); };
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v);
void COB_Vec3Copy(COB_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);
extern "C" float fn_80016250(float x);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
#define COB_M_VecCopy2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _b; register float _a; \
    asm { psq_l _a, 0(_s), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _a, 0(_d), 0, 0; psq_st _b, 8(_d), 1, 0 } }

// Cover search: like fn_8014872C it (re)builds the path record of *idxp for the start position pos, then runs
// an A* expansion from the start node; at every reachable wall corner node it looks for a spot along the two wall
// edges hidden from all nTargets positions (the target array), offset from the wall by the layer distance (+0x70)
// plus the pond margin (+0x4CC). Each spot that passes the wall ray cast is handed to the script trigger sig
// (SCR::CallEGLTrigger with a stock record); the cheapest one is kept, and the search stops when the script sets
// result = 1. The best spot (raised by 0.1) becomes the record's end node and the path is searched with fn_80146294.
// NONMATCHING: 96.8% register allocation and spill slots; the corner vertex index is not reloaded after the two
// vertex scans (logic follows the asm). Note: the spot test converts the node position with 0.01 for x/y/z when
// adding it back but with 100.0 for z when subtracting it (as in the original code).
extern "C" void fn_80148E8C(COB* self, unsigned long* idxp, unsigned short layerIdx, unsigned short maxSteps,
                            COB_tt_Vector3* pos, unsigned long nTargets, MTH_tt_Vector3* targets, SCR_tt_Signal_* sig,
                            float tol, SCR* scr) {
    COB_NavStock_ st;
    COB_NavStock_ bestSt;
    MTH_Heap_ heap;
    MTH_tt_Vector3 v78, v6C, v60, p54, bestPos;
    NavSet_ open, closed;
    COB_Pt3s_ c30;
    unsigned long a, b;
    fn_8002570C(&open);
    fn_8002570C(&closed);
    fn_80148670(self, layerIdx);
    COB_tt_Layer* layer = self->layers[layerIdx];
    if (*idxp == 0xFFFFFFFF) *idxp = fn_80142884(self, maxSteps, (unsigned long)scr);
    COB_NavPathE_* rec = (COB_NavPathE_*)(lbl_804B2AC8.p24 + *idxp * 0x58);
    fn_80147BFC(self, layer, rec, pos, &a, &b, 1, tol);
    if (rec->u38 & 0x18) {
        rec->u34 = 0;
        rec->u24 = 1;
        fn_80148564(self, (COB_FlagsM_*)rec);
        return;
    }
    unsigned long u20 = rec->u20;
    if (u20 == 0xFFFFFFFF || u20 < lbl_804B2AC8.uC) {
        rec->u20 = lbl_804B2AC8.u10;
        lbl_804B2AC8.u10 = lbl_804B2AC8.u10 + 1;
    }
    if (rec->u20 >= lbl_804B2AC8.uC + lbl_804B2AC8.u14) return;
    rec->u20 = 0xFFFFFFFF;
    rec->u34 = 0;
    rec->u24 = 0;
    if (rec->u0E != 0xFFFF) {
        self->NavNodeDel(layer, rec->u0E);
        rec->u0E = 0xFFFF;
    }
    rec->u0E = self->NavNodeAdd(layer, COB_PathPosA(rec), a, b, 0xFFFF, 0xFFFF, 0xC, scr, 0xFFFF);
    if (self->NavNodeGet(layer, rec->u0E)->nlinks == 0) {
        self->NavNodeDel(layer, rec->u0E);
        rec->u0E = 0xFFFF;
        rec->u24 |= 0x4000;
        return;
    }

    float bestG = 0.0f;
    unsigned short best = 0xFFFF;
    fn_8001594C(&bestPos);
    COB_WallP_* W = 0;
    rec->u24 |= 4;
    unsigned short n = (unsigned short)(((COB_LayerS_*)layer)->uC + ((COB_LayerS_*)layer)->u12);
    fn_8014A2EC(&heap, n, 0);
    fn_8002571C(&open, n);
    fn_8002571C(&closed, n);
    COB_NavNode_* s = self->NavNodeGet(layer, rec->u0E);
    s->parent = 0xFFFF;
    s->link = 0xFFFF;
    s->steps = 0;
    s->g = 0.0f;
    fn_801469E8(&heap, rec->u0E, 0.0f);
    long found = 0;
    long steps = maxSteps;

    while (heap.count != 0) {
        unsigned short cur = (unsigned short)fn_80146A58(&heap);
        fn_8002580C(&open, cur);
        COB_NavNode_* node = self->NavNodeGet(layer, cur);
        if ((long)(node->steps + 1) > steps) continue;

        long ok = 1;
        if (node->aux == 0xFFFF) {
            ok = 0;
        } else {
            W = (COB_WallP_*)self->NavWallGet(layer, node->aux);
            if (W->flags & 2) {
                ok = 0;
            } else if (node->aux >= ((COB_LayerS_*)layer)->u2) {
                char* R = ((COB_LayerS_*)layer)->p98 + (node->aux - ((COB_LayerS_*)layer)->u2) * 0x304;
                if (((COB_PondS_*)lbl_804B2AF0)->uC != 0xFFFFFFFF && (*(unsigned long*)(R + 0x140) & ((COB_PondS_*)lbl_804B2AF0)->uC) == 0) ok = 0;
                if ((*(unsigned long*)(R + 0x140) & ((COB_PondS_*)lbl_804B2AF0)->u10) != 0) ok = 0;
            } else if (((COB_PondS_*)lbl_804B2AF0)->uC != 0xFFFFFFFF) {
                ok = 0;
            }
        }
        if (ok != 0) {
            long j;
            unsigned short nxt;
            for (j = (node->u0C + 1) % W->n; W->vidx[node->u0C] == (nxt = W->vidx[j]); j = (j + 1) % W->n) {
            }
            fn_80010CE0(&v78, &W->verts[nxt], &W->verts[W->vidx[node->u0C]]);
            float t = -v78.y;
            v78.y = v78.x;
            v78.x = t;
            v78.z = 0.0f;
            unsigned short prv;
            for (j = (node->u0C + W->n - 1) % W->n; W->vidx[node->u0C] == (prv = W->vidx[j]); j = (j + W->n - 1) % W->n) {
            }
            fn_80010CE0(&v6C, &W->verts[W->vidx[node->u0C]], &W->verts[prv]);
            long i = 0;
            t = -v6C.y;
            v6C.y = v6C.x;
            v6C.x = t;
            v6C.z = 0.0f;
            for (; i < (long)nTargets; i++) {
                fn_80010CE0(&v60, &W->verts[W->vidx[node->u0C]], &targets[i]);
                if (MTH_f32_Vec3DotProduct(&v78, &v60) < 0.0f && MTH_f32_Vec3DotProduct(&v6C, &v60) < 0.0f) break;
            }
            if (i == nTargets) {
                unsigned long vi = W->vidx[node->u0C];
                fn_80010CE0(&v60, &W->verts[vi], targets);
                MTH_Vec3NormalizeEqual(&v78);
                MTH_Vec3NormalizeEqual(&v6C);
                float d1 = MTH_f32_Vec3DotProduct(&v78, &v60);
                float d2 = MTH_f32_Vec3DotProduct(&v6C, &v60);
                long tryPrev = 1;
                long tryNext = 1;
                if (d1 < 0.0f) {
                    tryNext = 0;
                    COB_M_VecCopy2(&p54, &v6C);
                } else if (d2 < 0.0f) {
                    tryPrev = 0;
                    COB_M_VecCopy2(&p54, &v78);
                } else if (d1 > d2) {
                    vi = prv;
                    fn_80010CE0(&v60, &W->verts[prv], targets);
                    COB_M_VecCopy2(&p54, &v6C);
                } else {
                    vi = nxt;
                    fn_80010CE0(&v60, &W->verts[nxt], targets);
                    COB_M_VecCopy2(&p54, &v78);
                }
                t = -v60.y;
                v60.y = v60.x;
                v60.x = t;
                v60.z = 0.0f;
                register float sgn;
                register float dp = MTH_f32_Vec3DotProduct(&v60, &p54);
                register float one = 1.0f;
                register float mone = -1.0f;
                asm { fsel sgn, dp, one, mone }
                float k = (((COB_LayerS_*)layer)->f70 + ((COB_PondS_*)lbl_804B2AF0)->f4CC) * -sgn;
                MTH_Vec3NormalizeEqual(&v60);
                fn_80015FD4(&v60, &v60, k);
                for (long side = 0; side < 2; side++) {
                    if (side != 0) {
                        if (tryPrev == 0) continue;
                        fn_80147718(&v78, &W->pts[(W->n + node->u0C - 1) % W->n], node->pos);
                    } else {
                        if (tryNext == 0) continue;
                        fn_80147718(&v78, &W->pts[(node->u0C + 1) % W->n], node->pos);
                    }
                    float dd = MTH_f32_Vec3DotProduct(&v78, &v60);
                    if (fn_80016250(dd) == 0.0f) continue;
                    MTH_Vec3Add(&v6C, &W->verts[vi], &v60);
                    COB_Pt3s_* P = node->pos;
                    float fx = 0.01f * (float)P->x;
                    v6C.x -= fx;
                    float fy = 0.01f * (float)P->y;
                    v6C.y -= fy;
                    v6C.z -= 100.0f * P->z;
                    float u = MTH_f32_Vec3DotProduct(&v6C, &v60) / dd;
                    if (!(u >= 0.0f)) continue;
                    if (!(u <= 1.0f)) continue;
                    fn_80015FD4(&v78, &v78, u);
                    P = node->pos;
                    fx = 0.01f * (float)P->x;
                    v78.x += fx;
                    fy = 0.01f * (float)P->y;
                    v78.y += fy;
                    v78.z += 0.01f * P->z;
                    COB_Vec3Copy((COB_tt_Vector3*)&c30, &v78);
                    if (self->NavWallRayCast(layer, (COB_tt_Vector3*)node->pos, node->u18, node->aux, node->u0C,
                                             (COB_tt_Vector3*)&c30, 0xFFFFFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x3D) != 0) continue;
                    memset(&st, 0, sizeof(st));
                    st.result = 0;
                    st.node = cur;
                    if (node->aux == 0xFFFF) {
                        st.wall = -1;
                    } else if (node->aux >= ((COB_LayerS_*)layer)->u2) {
                        st.wall = node->aux - ((COB_LayerS_*)layer)->u2;
                    } else {
                        st.wall = -1;
                    }
                    if (lbl_8054DED0 != 0) st.tri = lbl_8054DED4[lbl_8054DED0 - 1];
                    else st.tri = -1;
                    st.g = node->g;
                    MTH_tt_TrMatrix* M = (MTH_tt_TrMatrix*)fn_8006D108(*(void**)((char*)self + 0x18), 1, 1);
                    MTH_TrMatrixVec3Transform(&st.pos, M, &v78);
                    MTH_Vec3Add(&st.pos, &st.pos, (MTH_tt_Vector3*)((char*)M + 0x80));
                    MTH_TrMatrixVec3Transform(&st.dir, (MTH_tt_TrMatrix*)fn_8006D108(*(void**)((char*)self + 0x18), 1, 1), &p54);
                    MTH_tt_Vector3* pv = &W->verts[prv];
                    M = (MTH_tt_TrMatrix*)fn_8006D108(*(void**)((char*)self + 0x18), 1, 1);
                    MTH_TrMatrixVec3Transform(&st.vPrev, M, pv);
                    MTH_Vec3Add(&st.vPrev, &st.vPrev, (MTH_tt_Vector3*)((char*)M + 0x80));
                    pv = &W->verts[W->vidx[node->u0C]];
                    M = (MTH_tt_TrMatrix*)fn_8006D108(*(void**)((char*)self + 0x18), 1, 1);
                    MTH_TrMatrixVec3Transform(&st.vCur, M, pv);
                    MTH_Vec3Add(&st.vCur, &st.vCur, (MTH_tt_Vector3*)((char*)M + 0x80));
                    pv = &W->verts[nxt];
                    M = (MTH_tt_TrMatrix*)fn_8006D108(*(void**)((char*)self + 0x18), 1, 1);
                    MTH_TrMatrixVec3Transform(&st.vNext, M, pv);
                    MTH_Vec3Add(&st.vNext, &st.vNext, (MTH_tt_Vector3*)((char*)M + 0x80));
                    SCR::CallEGLTrigger(sig, (ViD_tt_Stock_*)&st, 0);
                    if (best == 0xFFFF || st.g < bestG) {
                        COB_M_VecCopy2(&bestPos, &v78);
                        best = cur;
                        bestG = st.g;
                        memcpy(&bestSt, &st, sizeof(st));
                    }
                    if (st.result == 1) {
                        found = 1;
                        break;
                    }
                }
            }
        }
        if (found != 0) break;

        for (long l = 0; l < node->nlinks; l++) {
            COB_tt_NavLink_* L = self->NavLinkGet(layer, node->links[l]);
            unsigned short other = L->u0;
            unsigned long dir;
            if (L->u0 == cur) {
                other = L->u2;
                dir = 0;
            } else {
                dir = 0x40;
            }
            if (node->parent == other) continue;
            COB_NavNode_* O = self->NavNodeGet(layer, other);
            if (O->aux != 0xFFFF && (self->NavWallGet(layer, O->aux)->flags & 2) != 0) continue;
            long inOpen = fn_80025844(&open, other);
            long inClosed = fn_80025844(&closed, other);
            if (inOpen != 0 || inClosed != 0) continue;
            if (fn_8013F950(self, layer, node->links[l], dir) == 0) continue;
            float g = node->g + L->f18;
            if (inClosed != 0) fn_8002580C(&closed, other);
            O->parent = cur;
            O->link = node->links[l];
            O->steps = (unsigned short)(node->steps + 1);
            O->g = g;
            O->f = g;
            if (inOpen != 0) {
                fn_80146AC0(&heap, other, O->f);
            } else {
                fn_800257D8(&open, other);
                fn_801469E8(&heap, other, O->f);
            }
        }
        fn_800257D8(&closed, cur);
    }

    fn_80040488(lbl_804A807C, heap.keys);
    fn_80025774(&open);
    fn_80025774(&closed);
    rec->u18 = 0;
    rec->u1A = 0;
    rec->u34 = 0;
    rec->u24 = 1;
    if (best != 0xFFFF) {
        bestSt.result = 1;
        SCR::CallEGLTrigger(sig, (ViD_tt_Stock_*)&bestSt, 0);
        bestPos.z += 0.1f;
        COB_Vec3Copy((COB_tt_Vector3*)&c30, &bestPos);
        COB_Vec3Copy(COB_PathPosB(rec), &bestPos);
        if (rec->u12 != 0xFFFF) {
            self->NavNodeDel(layer, rec->u12);
            rec->u12 = 0xFFFF;
        }
        rec->u12 = self->NavNodeAdd(layer, COB_PathPosB(rec), bestSt.tri & 0xFF, bestSt.tri >> 8,
                                    0xFFFF, 0xFFFF, 0x4C, scr, rec->u0E);
        if (self->NavNodeGet(layer, rec->u12)->nlinks == 0) {
            rec->u24 |= 0x8000;
            if ((((COB_PondS_*)lbl_804B2AF0)->u0 & 1) != 0) {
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
        fn_80146294(self, rec, rec->u0E, (unsigned long)COB_PathPosA(rec), rec->u12, COB_PathPosB(rec));
    } else {
        rec->u24 |= 0x10000;
    }
    fn_80148564(self, (COB_FlagsM_*)rec);
}

// Element table loader: per layer a list of entries (count + array of 0x18-byte records with their point,
// slot and index lists). Version gates: the second list needs u8 > 4 (the third is always read).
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
