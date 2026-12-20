// COB navigation routing data and triangle helpers, engine functions 0x8015AF44-0x8015D890 (packet D0276, part of a larger TU).
// COB: +0x24 K3D_geometric* geo, +0x64 COB_tt_NavRouting_* nav, +0x70 COB_tt_Layer** layers.
// K3D_geometric: +0x28 Vec3 pool (stride 0xC), +0x5C group count, +0x60 K3D_Grp_ table (stride 0x18),
//      +0x6C K3D_Lay_ table (stride 8: tris @4). Tri record (stride 0x1C): u32 e[3] @0,4,8; u16 v[3] @0xC..0x10.
// COB_tt_NavRouting_ (0x10 bytes, nav routing over triangles): u16 n @0 (triangle count), u16* base @4 (u16 per
//      group: first node index of the group), COB_tt_NavRoutingNode_* nodes @8 (stride 0x10), unsigned long** rows @0xC:
//      rows[i] = (n>>4)+1 words per source node, 2 bits per destination node (16 nodes per word, 3 = unreachable).
// Node reference packed in a long: low byte = group, bits 8+ = triangle index inside the group.
#include "LyN/lyn.h"

// Vector copy through one compiler-allocated float register (the target uses f0 freely around these copies;
// MTH_M_VecCopy names f0 in the asm, which keeps the allocator off f0 for the whole function).
#define COB_M_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _f; asm { psq_l _f, 0(_s), 0, 0; psq_st _f, 0(_d), 0, 0; psq_l _f, 8(_s), 1, 0; psq_st _f, 8(_d), 1, 0 } }

struct K3D_Lay_ { char p0[4]; char* tris; };
struct K3D_Grp_ { unsigned long count; char p4[4]; char* verts; char* nrm; char p16[8]; };
struct K3D_Tri_ { unsigned long e[3]; unsigned short v[3]; unsigned short ent; char p14[4]; char* extra; };
struct NavExtra_ { unsigned long u0; unsigned long mask; char p8[4]; unsigned long packed; unsigned long u10; float cost; };
struct COB_tt_NavSearchNode_ {        // 0x2C bytes, one per triangle in the A* search
    unsigned long parent; unsigned long steps; unsigned long j; unsigned long k;
    float g; float h; float f; unsigned long flags; MTH_tt_Vector3 pos;
};

class K3D_geometric {
public:
    char p0[0x28];
    MTH_tt_Vector3* pool;              // +0x28
    char p2C[0x5C - 0x2C];
    unsigned long grpCount;            // +0x5C
    K3D_Grp_* grp;                     // +0x60
    char p64[0x6C - 0x64];
    K3D_Lay_* lays;                    // +0x6C
    unsigned long GMatID(unsigned long a, unsigned long b, unsigned long c);
    void ProximityComputeFast();
};

struct COB_tt_NavRoutingNode_ {        // 0x10 bytes, one per triangle
    unsigned long bits;                // +0x0 2 bits per edge
    unsigned short adj[3];             // +0x4 neighbour node index per edge (0xFFFF = none)
    unsigned short adjB[3];            // +0xA second neighbour list
};

struct COB_tt_NavRoutingNodeDijkstra_ { char p[8]; };   // one per triangle, search scratch

template <class T> class TOObheap { public: char pad[0x10]; };

struct COB_tt_NavRouting_ {
    unsigned short n;                  // +0x0
    char p2[2];
    unsigned short* base;              // +0x4
    COB_tt_NavRoutingNode_* nodes;     // +0x8
    unsigned long** rows;              // +0xC
};

struct COB_TblEnt_ { char p0[8]; float cost[(0xE4 - 8) / 4]; };   // 0xE4 bytes: +8 cost factor per layer
struct COB_tt_Tbl_ { unsigned short n; char p2[2]; COB_TblEnt_* ents; };   // entry table, stride 0xE4

class COB {
public:
    char p0[0x18];
    void* unk18;                       // +0x18 owner key for fn_8006D108
    char p1C[0x24 - 0x1C];
    K3D_geometric* geo;                // +0x24
    char p28[0x64 - 0x28];
    COB_tt_NavRouting_* nav;           // +0x64
    char p68[0x78 - 0x68];
    COB_tt_Tbl_* tbl;                  // +0x78
    void NavRoutingDataDestroy();
    void NavRoutingDataCompute(unsigned long a);
    void NavRoutingLoad(unsigned char** cursor);
    long NavTriangleIsValid(unsigned long k, unsigned long j);
};

void NavRoutingTableCompute(unsigned long i, unsigned long n, unsigned long* row, const COB_tt_NavRoutingNode_* nodes,
                            COB_tt_NavRoutingNodeDijkstra_* dj, TOObheap<unsigned long>& heap);

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" unsigned short fn_8002CC1C(void* cursor, long kind, long flags);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_80025B18(void* table, unsigned long key, void* entry);
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_8015DB48();
extern "C" void fn_8015DA58();
extern "C" void fn_8015D984();
extern "C" void fn_8015D890();

extern char lbl_804A807C[0x10];          // engine heap
extern char lbl_804B2904[0x100];         // callback registration table
extern char lbl_804B2AF0[0x4E4];         // nav scratch state
extern float lbl_8054F060;               // 0.0f
extern float lbl_8054F19C;               // 1/3
extern float lbl_8054F238;
extern float lbl_8054F8FC;               // 10.0f
extern unsigned long lbl_8054DF18;       // current layer index

void MTH_Vec3Add(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

// Centroid of a triangle: out = (pool[v0] + pool[v1] + pool[v2]) / 3.
// The first vertex is copied with a paired-single asm block (plain C: *out = pool[v[0]];). The locals are declared in
// this order because the allocator colours named locals in declaration order (this order gives the exact registers).
extern "C" void fn_8015AF44(COB* self, unsigned short* v, MTH_tt_Vector3* out) {
    register const MTH_tt_Vector3* s0;
    MTH_tt_Vector3* pool;
    MTH_tt_Vector3* p1;
    register MTH_tt_Vector3* d0;
    register float f_;
    pool = self->geo->pool;
    d0 = out;
    s0 = &pool[v[0]];
    asm { psq_l f_, 0(s0), 0, 0; psq_st f_, 0(d0), 0, 0; psq_l f_, 8(s0), 1, 0; psq_st f_, 8(d0), 1, 0 }
    p1 = &pool[v[1]];
    MTH_Vec3Add(out, out, p1);
    MTH_Vec3Add(out, out, &self->geo->pool[v[2]]);
    fn_80015FD4(out, out, lbl_8054F19C);
}

// Frees one 8-byte entry (two pointers) of a layer list.
extern "C" void fn_8015D750(void** e) {
    fn_800403C4(lbl_804A807C, e[1]);
    e[1] = 0;
    e[0] = 0;
}

// Frees the layer list at +0x14 (count @0, entries @4).
extern "C" void fn_8015D6C8(char* self) {
    if (*(unsigned long*)(self + 0x14) != 0) {
        unsigned long off, i;
        for (i = 0, off = 0; i < **(unsigned long**)(self + 0x14); i++, off += 8) {
            fn_8015D750((void**)(*(char**)(*(char**)(self + 0x14) + 4) + off));
        }
        fn_800403C4(lbl_804A807C, *(void**)(*(char**)(self + 0x14) + 4));
        fn_800403C4(lbl_804A807C, *(void**)(self + 0x14));
        *(unsigned long*)(self + 0x14) = 0;
    }
}

void COB::NavRoutingDataDestroy() {
    if (nav == 0) return;
    if (nav->rows != 0) {
        if (nav->rows[0] != 0) {
            fn_800403C4(lbl_804A807C, nav->rows[0]);
        }
        fn_800403C4(lbl_804A807C, nav->rows);
    }
    if (nav->nodes != 0) {
        fn_800403C4(lbl_804A807C, nav->nodes);
    }
    if (nav->base != 0) {
        fn_800403C4(lbl_804A807C, nav->base);
    }
    fn_800403C4(lbl_804A807C, nav);
    nav = 0;
}

// Returns the packed node reference for the second packed argument's triangle corner:
// (e[code] << 8) | (v[code] & 0xFF), or -1 if no navigation data or the 2-bit route code is 3 (unreachable).
// NONMATCHING: 97.6% the first half is exact; only the registers of the final triangle lookup differ (the multiply temp is
// coloured before the geometry pointer). The locals are declared up front in this order: the allocator colours the
// named locals in declaration order (base before the nav pointer, w before idx2).
extern "C" long fn_8015D4A4(COB* self, unsigned long a, unsigned long b, unsigned long* out) {
    unsigned short* base;
    unsigned long w;
    long code;
    COB_tt_NavRouting_* p;
    unsigned long idx2;
    unsigned long j1;
    unsigned long bit;
    unsigned long k2;
    unsigned long j2;
    unsigned long idx1;
    unsigned long k1;
    K3D_Tri_* tri;
    p = self->nav;
    if (p == 0) return -1;
    base = p->base;
    j1 = a >> 8;
    k1 = a & 0xFF;
    j2 = b >> 8;
    k2 = b & 0xFF;
    idx1 = base[k2] + j2;
    idx2 = base[k1] + j1;
    w = idx2 >> 4;
    bit = idx2 - w * 16;
    code = (p->rows[idx1][w] >> (bit * 2)) & 3;
    *out = code;
    if (code == 3) return -1;
    tri = (K3D_Tri_*)(self->geo->lays[k1].tris + j1 * 0x1C);
    return (long)((tri->e[code] << 8) | (tri->v[code] & 0xFF));
}

// Builds two 32-bit flag masks in lbl_804B2AF0: bit i of the first (8 words at +0x41C) is set where
// a[i] == 0.0f (256 values); bit i of the second word (+0x4BC) is set where b[i] != 0.0f (32 values).
extern "C" void fn_8015CDF0(const float* a, const float* b) {
    char* s = lbl_804B2AF0;
    memset(s + 0x41C, 0, 0x20);
    for (unsigned long i = 0; i < 0x100; i++) {
        *(float*)(s + 0x1C + i * 4) = a[i];
        if (!*(float*)(s + 0x1C + i * 4)) {
            unsigned long w = i >> 5;
            *(unsigned long*)(s + 0x41C + w * 4) |= 1UL << (i - (w << 5));
        }
    }
    *(unsigned long*)(lbl_804B2AF0 + 0x4BC) = 0;
    for (unsigned long i = 0; i < 0x20; i++) {
        *(float*)(lbl_804B2AF0 + 0x43C + i * 4) = b[i];
        if (*(float*)(lbl_804B2AF0 + 0x43C + i * 4)) {
            *(unsigned long*)(lbl_804B2AF0 + 0x4BC) |= 1UL << i;
        }
    }
}

// Registers the four nav callbacks in lbl_804B2904, keyed by the u16 at self+0xA plus 0x10000..0x40000.
extern "C" void fn_8015D794(char* self) {
    struct Entry { void* fn; unsigned long key; unsigned long z; };
    Entry a, b, c, d;
    memset(&a, 0, 0xC);
    a.fn = (void*)fn_8015DB48;
    a.key = *(unsigned short*)(self + 0xA) + 0x10000;
    fn_80025B18(lbl_804B2904, a.key, &a);
    memset(&b, 0, 0xC);
    b.fn = (void*)fn_8015DA58;
    b.key = *(unsigned short*)(self + 0xA) + 0x20000;
    fn_80025B18(lbl_804B2904, b.key, &b);
    memset(&c, 0, 0xC);
    c.fn = (void*)fn_8015D984;
    c.key = *(unsigned short*)(self + 0xA) + 0x30000;
    fn_80025B18(lbl_804B2904, c.key, &c);
    memset(&d, 0, 0xC);
    d.fn = (void*)fn_8015D890;
    d.key = *(unsigned short*)(self + 0xA) + 0x40000;
    fn_80025B18(lbl_804B2904, d.key, &d);
}

extern "C" long fn_8015272C(COB* self, unsigned long packed);
extern "C" void fn_8015A630(COB* self, long layer, long tri, long k, MTH_tt_Vector3* out);
extern "C" void fn_8014A2EC(void* heap, unsigned long n, long zero);
extern "C" void fn_801469E8(void* heap, unsigned long idx, float key);
extern "C" unsigned long fn_80146A58(void* heap);
extern "C" void fn_80146AC0(void* heap, unsigned long idx, float key);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void fn_8015A6B0(COB* self, long layer, long tri, MTH_tt_Vector3* p, MTH_tt_Vector3* out);
extern "C" long fn_801526DC(COB* self, unsigned long k, unsigned long j);
extern "C" void fn_8015A480(COB* self, long layer, long tri, unsigned long k, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* out);
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);

struct COB_NavPond_ {                  // lbl_804B2AF0 (0x4E4 bytes): current navigation query settings
    unsigned long flags;               // +0x000 bit 0: fall back to the closest reached node
    unsigned long incMask;             // +0x004 extra-link mask that must match (-1 = any)
    unsigned long excMask;             // +0x008 extra-link mask that must not match
    char pC[0x14 - 0xC];
    float minDist;                     // +0x014
    float minDist2D;                   // +0x018
    float matCost[256];                // +0x01C cost factor per material (<= 0.0001 = not walkable)
    unsigned long matZero[8];          // +0x41C bitset: material cost == 0
    float bitCost[32];                 // +0x43C extra cost per triangle flag bit
    unsigned long bitMask;             // +0x4BC bitset: bitCost != 0
    float minNormalZ;                  // +0x4C0
    char p4C4[0x4E4 - 0x4C4];
};
#define NAVP ((COB_NavPond_*)lbl_804B2AF0)

// Tests one triangle corner (layer a, tri b, corner k, group c, index d) against the flag bits in
// flags; returns a rejection reason (1 material, 2 normal, 4 link, 8/0x10 distance, 0x20 extra mask) or 0.
extern "C" long fn_8015AFE8(COB* self, long a, long b, unsigned long c, unsigned long d, unsigned long e, unsigned long flags) {
    unsigned long mat = self->geo->GMatID(0, c, d) & 0xFFFF;
    if (mat > 0xFF) return 1;
    if (flags & 1) {
        if (*(float*)((char*)lbl_804B2AF0 + 0x1C + mat * 4) <= 0.001f) return 1;
    }
    if (flags & 4) {
        if (fn_8015272C(self, (c & 0xFF) | (d << 8))) return 4;
    }
    K3D_Tri_* t = (K3D_Tri_*)(self->geo->lays[c].tris + d * 0x1C);
    if (flags & 0x20) {
        if (t->extra != 0) {
            unsigned long m1 = *(unsigned long*)((char*)lbl_804B2AF0 + 4);
            if (m1 != 0xFFFFFFFF && (*(unsigned long*)t->extra & m1) == 0) return 0x20;
            if (*(unsigned long*)t->extra & *(unsigned long*)((char*)lbl_804B2AF0 + 8)) return 0x20;
        }
    }
    if (flags & 2) {
        if ((double)*(float*)((char*)lbl_804B2AF0 + 0x4C0) > 0.001) {
            MTH_tt_Vector3* nv = (MTH_tt_Vector3*)(self->geo->grp[c].nrm + d * 12);
            if (nv->z < *(float*)((char*)lbl_804B2AF0 + 0x4C0)) return 2;
        }
    }
    if (e < 3 && (flags & 0x18)) {
        if (*(float*)((char*)lbl_804B2AF0 + 0x18) > 0.0f || *(float*)((char*)lbl_804B2AF0 + 0x14) > 0.0f) {
            MTH_tt_Vector3 v;
            fn_8015A630(self, a, b, e, &v);
            if ((flags & 8) && NAVP->minDist2D > 0.0f) {
                float sy = v.y * v.y;
                float d2 = v.x * v.x + sy;
                if (d2 < NAVP->minDist2D) return 8;
            }
            if ((flags & 0x10) && *(float*)((char*)lbl_804B2AF0 + 0x14) > 0.0f) {
                float n2 = fn_8001B77C(&v);
                if (n2 < *(float*)((char*)lbl_804B2AF0 + 0x14)) return 0x10;
            }
        }
    }
    return 0;
}

struct COB_NavHeap_ { unsigned long n; unsigned long count; void* keys; void* idx; };   // TOObheap (fn_8014A2EC)

// Builds the navigation routing table of the COB: one node per triangle (group base + index), per-edge adjacency and
// cost, the 2-bit mutual-edge code, then the all-pairs route rows (one Dijkstra run per node).
void COB::NavRoutingDataCompute(unsigned long a) {
    unsigned long k;
    unsigned long j;
    unsigned long e;
    COB_tt_NavRoutingNode_* node;
    K3D_Tri_* tri;
    float m8;
    unsigned long i;
    MTH_tt_Vector3 out1;
    MTH_tt_Vector3 out3;
    MTH_tt_Vector3 out2;
    COB_NavHeap_ hp;
    MTH_tt_Vector3 v14;
    MTH_tt_Vector3 v8;
    if (a != 0) NavRoutingDataDestroy();
    if (nav != 0) return;
    if (geo->lays == 0) geo->ProximityComputeFast();
    nav = (COB_tt_NavRouting_*)fn_8001CBD8(lbl_804A807C, 0x10);
    memset(nav, 0, 0x10);
    nav->n = 0;
    nav->base = (unsigned short*)fn_8001CBD8(lbl_804A807C, geo->grpCount * 2);
    for (k = 0; k < geo->grpCount; k++) {
        nav->base[k] = nav->n;
        nav->n = (unsigned short)(nav->n + geo->grp[k].count);
    }
    nav->nodes = (COB_tt_NavRoutingNode_*)fn_8001CBD8(lbl_804A807C, nav->n * 16);
    for (k = 0; k < geo->grpCount; k++) {
        for (j = 0; j < geo->grp[k].count; j++) {
            node = (COB_tt_NavRoutingNode_*)((char*)nav->nodes + (nav->base[k] + j) * 16);
            node->bits = 0;
            tri = (K3D_Tri_*)(geo->lays[k].tris + j * 0x1C);
            for (e = 0; e < 3; e++) {
                if (tri->v[e] == 0xFFFF || tri->e[e] == 0xFFFFFFFF) {
                    node->adj[e] = 0xFFFF;
                    node->adjB[e] = 0xFFFF;
                    node->bits |= 3 << (e * 2);
                } else {
                    fn_8015AF44(this, (unsigned short*)(geo->grp[k].verts + j * 12), &out1);
                    fn_8015AF44(this, (unsigned short*)(geo->grp[tri->v[e]].verts + tri->e[e] * 12), &out2);
                    fn_8015A480(this, k, j, e, &out1, &out2, &out3);
                    fn_80010CE0(&v8, &out3, &out2);
                    m8 = PSVECMag(&v8);
                    fn_80010CE0(&v14, &out1, &out3);
                    float m14 = PSVECMag(&v14);
                    node->adj[e] = (unsigned short)((unsigned short)tri->e[e] + nav->base[tri->v[e]]);
                    node->adjB[e] = (10.0f * (m14 + m8));
                    K3D_Tri_* nb = (K3D_Tri_*)(geo->lays[tri->v[e]].tris + tri->e[e] * 0x1C);
                    if (nb->v[1] == (unsigned short)k && nb->e[1] == j) {
                        node->bits |= 1 << (e * 2);
                    } else if (nb->v[2] == (unsigned short)k && nb->e[2] == j) {
                        node->bits |= 2 << (e * 2);
                    }
                }
            }
        }
    }
    unsigned long rowWords = ((((((unsigned long)nav->n) + 15) >> 4) + 3) & ~3UL);
    if (rowWords == 0) {
        NavRoutingDataDestroy();
        return;
    }
    nav->rows = (unsigned long**)fn_8001CBD8(lbl_804A807C, nav->n * 4);
    nav->rows[0] = (unsigned long*)fn_8001CBD8(lbl_804A807C, nav->n * rowWords * 4);
    for (unsigned long i = 1; i < nav->n; i++) {
        nav->rows[i] = (unsigned long*)((char*)nav->rows[i - 1] + rowWords * 4);
    }
    COB_tt_NavRoutingNodeDijkstra_* dj = (COB_tt_NavRoutingNodeDijkstra_*)fn_8001CBD8(lbl_804A807C, nav->n * 8);
    unsigned long nn = nav->n;
    hp.n = nn;
    hp.count = 0;
    hp.keys = fn_80040290(lbl_804A807C, nn * 8);
    hp.idx = (unsigned long*)hp.keys + hp.n;
    for (i = 0; i < nav->n; i++) {
        NavRoutingTableCompute(i, nav->n, nav->rows[i], nav->nodes, dj, *(TOObheap<unsigned long>*)&hp);
    }
}

struct SCR_tt_Signal_;
struct SCR { static unsigned long CallEGLTrigger(SCR_tt_Signal_* sig, ViD_tt_Stock_* stock, unsigned long flag); };

struct COB_NavStock_ {                 // 0x8C bytes: ViD_tt_Stock record handed to the script trigger
    long result;                       // +0x00 written by the script: 0 go on, 1 stop the search, 2 skip the neighbours
    unsigned long cur;                 // +0x04 packed node (group | tri << 8)
    unsigned long nb;                  // +0x08 packed node across the edge (-1 = border edge)
    char pC[8];
    float g;                           // +0x14 path cost to the node
    char p18[0x28 - 0x18];
    void* owner;                       // +0x28 COB +0x18 (matrix owner)
    char p2C[0x3C - 0x2C];
    COB* cob;                          // +0x3C
    char p40[0x50 - 0x40];
    MTH_tt_Vector3 v50;                // +0x50 world positions / normals (meaning depends on the search)
    MTH_tt_Vector3 v5C;
    MTH_tt_Vector3 v68;
    MTH_tt_Vector3 v74;
    MTH_tt_Vector3 v80;
};

// Vector copy split in two: the loads into two register floats, then the stores (the compiler schedules them apart).
#define COB_M_VecLoad(a, b, s) { register const MTH_tt_Vector3* _s = (s); asm { psq_l a, 0(_s), 0, 0; psq_l b, 8(_s), 1, 0 } }
#define COB_M_VecStore(d, a, b) { register MTH_tt_Vector3* _d = (d); asm { psq_st a, 0(_d), 0, 0; psq_st b, 8(_d), 1, 0 } }


// A* search over the routing triangles from packed start `start` (group | tri << 8) to packed `goal`, starting at
// position sv and aiming at gv. Edge cost = material factor * entry cost factor * distance through the shared edge
// point (fn_8015A480) plus the per-flag extra costs; heuristic = distance from the edge point to gv (for the extra link,
// e == 3, the edge point of the previous edge is reused, as in the original). Without a path and with NAVP->flags bit
// 0 set, the reached node closest to gv is used instead. Writes the packed path (goal first) into out and returns its
// length, 0 when no path exists, or -1 when the COB has no layer data.
extern "C" long fn_8015B270(COB* self, unsigned long* out, unsigned long maxSteps, unsigned long start,
                            MTH_tt_Vector3* sv, unsigned long goal, MTH_tt_Vector3* gv) {
    unsigned long L[256];
    COB_tt_NavSearchNode_* s2;
    COB_tt_NavSearchNode_* sn;
    unsigned long total;
    unsigned long k0;
    unsigned long mat0;
    MTH_tt_Vector3 d;
    MTH_tt_Vector3 mid;
    COB_NavHeap_ hp;
    // @hoist
    float c2;
    float c1;
    float best;
    MTH_tt_Vector3* np;
    unsigned long j0;
    COB_tt_NavSearchNode_* cn;
    COB_tt_NavSearchNode_* nb;
    unsigned long e;
    unsigned long c;
    K3D_Tri_* t;
    COB_tt_NavSearchNode_* pool;
    unsigned long found;
    unsigned long n;
    unsigned long* open;
    unsigned long nbGroup;
    unsigned long nbTri;
    unsigned long nbIdx;
    unsigned long cur;
    // @end
    unsigned long cnt;
    if (self->geo->lays == 0) return -1;
    if (fn_8015272C(self, start)) return 0;
    j0 = start >> 8;
    k0 = start & 0xFF;
    mat0 = self->geo->GMatID(0, k0, j0) & 0xFFFF;
    if (mat0 > 0xFF) return 0;
    if (*(float*)((char*)lbl_804B2AF0 + 0x1C + mat0 * 4) <= 0.0001f) return 0;
    total = 0;
    for (unsigned long g = 0; g < self->geo->grpCount; g++) {
        L[g] = total;
        total += self->geo->grp[g].count;
    }
    if (total == 0) return 0;
    unsigned long goalJ;
    goalJ = goal >> 8;
    unsigned long goalK;
    goalK = goal & 0xFF;
    fn_8014A2EC(&hp, total, 0);
    pool = (COB_tt_NavSearchNode_*)fn_8001CBD8(lbl_804A807C, total * 0x2C);
    open = (unsigned long*)fn_8001CBD8(lbl_804A807C, total * 4);
    memset_generic(pool, 0, total * 0x2C);
    unsigned long startIdx;
    startIdx = L[k0] + j0;
    sn = pool + startIdx;
    register float vb;
    register float va;
    COB_M_VecLoad(va, vb, sv);
    best = 0.0f;
    found = 0;
    cur = 0xFFFFFFFF;
    n = 1;
    sn->flags |= 4;
    open[0] = startIdx;
    COB_M_VecStore(&sn->pos, va, vb);
    fn_80010CE0(&d, gv, &sn->pos);
    float h0;
    h0 = PSVECMag(&d);
    sn->parent = 0xFFFFFFFF;
    s2 = (COB_tt_NavSearchNode_*)((char*)pool + startIdx * 0x2C);
    s2->steps = 0;
    s2->j = j0;
    s2->k = k0;
    s2->g = 0.0f;
    s2->h = h0;
    s2->f = h0;
    sn->flags |= 1;
    fn_801469E8(&hp, startIdx, s2->f);
    while (hp.count != 0) {
        c = fn_80146A58(&hp);
        cn = pool + c;
        cn->flags &= ~1UL;
        if (cn->steps >= maxSteps) continue;
        if (goalJ == cn->j && goalK == cn->k) {
            cur = c;
            found = 1;
            break;
        }
        t = (K3D_Tri_*)(self->geo->lays[cn->k].tris + cn->j * 0x1C);
        for (e = 0; e < 4; e++) {
            if (e == 3) {
                NavExtra_* x = (NavExtra_*)t->extra;
                if (x == 0) break;
                if (x->packed == 0xFFFFFFFF) continue;
                if (NAVP->incMask != 0xFFFFFFFF && (x->u10 & NAVP->incMask) == 0) continue;
                if (x->u10 & NAVP->excMask) continue;
                nbGroup = ((NavExtra_*)t->extra)->packed & 0xFF;
                nbTri = ((NavExtra_*)t->extra)->packed >> 8;
            } else {
                nbTri = t->e[e];
                nbGroup = t->v[e];
                if (nbTri == 0xFFFFFFFF) continue;
            }
            nbIdx = L[nbGroup] + nbTri;
            if (nbIdx == cn->parent) continue;
            if (fn_8015AFE8(self, cn->k, cn->j, nbGroup, nbTri, e, 0xFFFFFFFF)) continue;
            nb = pool + nbIdx;
            np = &nb->pos;
            fn_8015AF44(self, (unsigned short*)(self->geo->grp[nbGroup].verts + nbTri * 12), np);
            float cost;
            if (e == 3) {
                cost = ((NavExtra_*)t->extra)->cost;
            } else {
                fn_8015A480(self, cn->k, cn->j, e, &cn->pos, np, &mid);
                c1 = NAVP->matCost[self->geo->GMatID(0, cn->k, cn->j) & 0xFFFF];
                c1 *= self->tbl->ents[((K3D_Tri_*)(self->geo->lays[cn->k].tris + cn->j * 0x1C))->ent].cost[lbl_8054DF18];
                fn_80010CE0(&d, &cn->pos, &mid);
                c1 *= PSVECMag(&d);
                c2 = NAVP->matCost[self->geo->GMatID(0, nbGroup, nbTri) & 0xFFFF];
                c2 *= self->tbl->ents[((K3D_Tri_*)(self->geo->lays[nbGroup].tris + nbTri * 0x1C))->ent].cost[lbl_8054DF18];
                fn_80010CE0(&d, &nb->pos, &mid);
                cost = c2 * PSVECMag(&d) + c1;
            }
            K3D_Tri_* nt = (K3D_Tri_*)(self->geo->lays[nbGroup].tris + nbTri * 0x1C);
            if (nt->extra != 0 && ((NavExtra_*)nt->extra)->mask != 0) {
                unsigned long mask = ((NavExtra_*)nt->extra)->mask;
                for (unsigned long b = 0; b < 32; b++) {
                    if (mask & (1UL << b)) cost += NAVP->bitCost[b];
                }
            }
            cost += cn->g;
            if ((nb->flags & 3) != 0 && !(cost < nb->g)) continue;
            nb->flags &= ~2UL;
            if (!(nb->flags & 4)) {
                nb->flags |= 4;
                open[n] = nbIdx;
                n++;
            }
            fn_80010CE0(&d, &mid, gv);
            float h = PSVECMag(&d);
            nb->parent = c;
            nb->steps = cn->steps + 1;
            nb->g = cost;
            nb->h = h;
            nb->f = cost + h;
            nb->j = nbTri;
            nb->k = nbGroup;
            if (nb->flags & 1) {
                fn_80146AC0(&hp, nbIdx, nb->f);
            } else {
                nb->flags |= 1;
                fn_801469E8(&hp, nbIdx, nb->f);
            }
        }
        cn->flags |= 2;
    }
    if (!found && (NAVP->flags & 1)) {
        for (unsigned long i = 0; i < n; i++) {
            COB_tt_NavSearchNode_* on = pool + open[i];
            fn_8015A6B0(self, on->k, on->j, gv, &d);
            fn_80010CE0(&d, &d, gv);
            float dist = fn_8001B77C(&d);
            if (i == 0 || dist < best) {
                best = dist;
                cur = open[i];
                found = 1;
            }
        }
    }
    cnt = 0;
    if (found) {
        while (cur != 0xFFFFFFFF) {
            COB_tt_NavSearchNode_* pn = pool + cur;
            out[cnt] = (pn->j << 8) + pn->k;
            cnt++;
            cur = pn->parent;
        }
    }
    fn_80040488(lbl_804A807C, hp.keys);
    fn_800403C4(lbl_804A807C, pool);
    fn_800403C4(lbl_804A807C, open);
    return (long)cnt;
}

struct COB_tt_NavDijkNode_ {           // 0x24 bytes, one per triangle in the Dijkstra search
    unsigned long parent; unsigned long steps; unsigned long j; unsigned long k;
    float g; unsigned long flags; MTH_tt_Vector3 pos;
};

// Dijkstra search from packed start (group | tri << 8), starting at position sv, to the nearest triangle that is valid
// (NavTriangleIsValid) and not rejected by fn_801526DC. Edge cost = distance through the shared edge point; the edge
// loop only covers the three triangle edges (the e == 3 extra-link cost branch is dead code, as in the original).
// Writes the packed path (goal first) into out and returns its length (0 when none, -1 when the COB has no layers).
// NONMATCHING: 99.9% only the order of the two psq_l of the start vector differs (8-part first here; the registers match)
extern "C" long fn_8015BA20(COB* self, unsigned long* out, unsigned long maxSteps, unsigned long start, MTH_tt_Vector3* sv) {
    unsigned long L[256];
    MTH_tt_Vector3 d;
    MTH_tt_Vector3 mid;
    COB_NavHeap_ hp;
    // @hoist
    register float vb;
    register float va;
    MTH_tt_Vector3* np;
    COB_tt_NavDijkNode_* cn;
    COB_tt_NavDijkNode_* nb;
    unsigned long e;
    unsigned long c;
    K3D_Tri_* t;
    COB_tt_NavDijkNode_* pool;
    unsigned long found;
    unsigned long nbGroup;
    unsigned long nbTri;
    unsigned long nbIdx;
    unsigned long foundIdx;
    // @end
    if (self->geo->lays == 0) return -1;
    unsigned long k0 = start & 0xFF;
    unsigned long j0 = start >> 8;
    if ((self->geo->GMatID(0, k0, j0) & 0xFFFF) > 0xFF) return 0;
    unsigned long total = 0;
    for (unsigned long g = 0; g < self->geo->grpCount; g++) {
        L[g] = total;
        total += self->geo->grp[g].count;
    }
    if (total == 0) return 0;
    fn_8014A2EC(&hp, total, 0);
    pool = (COB_tt_NavDijkNode_*)fn_8001CBD8(lbl_804A807C, total * 0x24);
    memset_generic(pool, 0, total * 0x24);
    float zero = 0.0f;
    COB_M_VecLoad(va, vb, sv);
    unsigned long startIdx = L[k0] + j0;
    COB_tt_NavDijkNode_* sn = pool + startIdx;
    found = 0;
    foundIdx = 0xFFFFFFFF;
    COB_M_VecStore(&sn->pos, va, vb);
    sn->parent = 0xFFFFFFFF;
    sn->steps = 0;
    sn->j = j0;
    sn->k = k0;
    sn->g = zero;
    sn->flags |= 1;
    fn_801469E8(&hp, startIdx, sn->g);
    while (hp.count != 0) {
        c = fn_80146A58(&hp);
        cn = pool + c;
        cn->flags &= ~1UL;
        if (cn->steps >= maxSteps) continue;
        if (self->NavTriangleIsValid(cn->k, cn->j) && fn_801526DC(self, cn->k, cn->j) == 0) {
            foundIdx = c;
            found = 1;
            break;
        }
        t = (K3D_Tri_*)(self->geo->lays[cn->k].tris + cn->j * 0x1C);
        for (e = 0; e < 3; e++) {
            nbTri = t->e[e];
            nbGroup = t->v[e];
            if (nbTri == 0xFFFFFFFF) continue;
            nbIdx = L[nbGroup] + nbTri;
            if (nbIdx == cn->parent) continue;
            if (fn_8015AFE8(self, cn->k, cn->j, nbGroup, nbTri, e, 0x3A)) continue;
            nb = pool + nbIdx;
            np = &nb->pos;
            fn_8015AF44(self, (unsigned short*)(self->geo->grp[nbGroup].verts + nbTri * 12), np);
            float cost;
            if (e == 3) {
                cost = ((NavExtra_*)t->extra)->cost;
            } else {
                fn_8015A480(self, cn->k, cn->j, e, &cn->pos, np, &mid);
                fn_80010CE0(&d, &cn->pos, &mid);
                float c1 = PSVECMag(&d);
                fn_80010CE0(&d, &nb->pos, &mid);
                cost = c1 + PSVECMag(&d);
            }
            K3D_Tri_* nt = (K3D_Tri_*)(self->geo->lays[nbGroup].tris + nbTri * 0x1C);
            if (nt->extra != 0 && ((NavExtra_*)nt->extra)->mask != 0) {
                unsigned long mask = ((NavExtra_*)nt->extra)->mask;
                for (unsigned long b = 0; b < 32; b++) {
                    if (mask & (1UL << b)) cost += NAVP->bitCost[b];
                }
            }
            cost = cost + cn->g;
            if ((nb->flags & 3) != 0 && !(cost < nb->g)) continue;
            nb->flags &= ~2UL;
            nb->parent = c;
            nb->steps = cn->steps + 1;
            nb->g = cost;
            nb->j = nbTri;
            nb->k = nbGroup;
            if (nb->flags & 1) {
                fn_80146AC0(&hp, nbIdx, nb->g);
            } else {
                nb->flags |= 1;
                fn_801469E8(&hp, nbIdx, nb->g);
            }
        }
        cn->flags |= 2;
    }
    unsigned long cnt = 0;
    if (found) {
        while (foundIdx != 0xFFFFFFFF) {
            COB_tt_NavDijkNode_* pn = pool + foundIdx;
            out[cnt] = (pn->j << 8) + pn->k;
            cnt++;
            foundIdx = pn->parent;
        }
    }
    fn_80040488(lbl_804A807C, hp.keys);
    fn_800403C4(lbl_804A807C, pool);
    return (long)cnt;
}

extern "C" void* fn_8006D108(void* key, long a, long b);
extern "C" void fn_800BAEF0(MTH_tt_Vector3* out, const void* m);

// Local -> world: rotate by the owner matrix, then add its translation (+0x80). Written as a macro: an inline
// function is not expanded here.
#define COB_NAV_TO_WORLD(self, v) { void* m_ = fn_8006D108((self)->unk18, 1, 1); fn_800BAEF0(v, m_);     MTH_Vec3Add(v, v, (MTH_tt_Vector3*)((char*)m_ + 0x80)); }

inline void COB_NavAddBitCost(float& cost, unsigned long mask) {
    for (unsigned long b = 0; b < 32; b++) {
        if (mask & (1UL << b)) cost += NAVP->bitCost[b];
    }
}

// Trigger-driven A* from packed start `start` towards cover: nodes pop in cost order (cost as in fn_8015B270, without
// a heuristic). For each of the three edges of a node, the edge is offered to the script signal `sig` when its midpoint
// is hidden from all nPts positions pts[] (behind the neighbour's normal and behind the edge's outward horizontal
// normal); the stock record holds both packed nodes, the cost and the edge's two world corners and world normal. The
// cheapest offered record is kept; result 1 stops the search. The best record is sent again with result = 1 and its
// path (node first) is written to out. Returns the path length, 0 when none, or -1 when the COB has no layer data.
// NONMATCHING: 98.4% register numbering (float constants f24-f31, GPRs of the loop variables); size and logic match
extern "C" long fn_8015BECC(COB* self, unsigned long* out, unsigned long maxSteps, unsigned long start, MTH_tt_Vector3* sv,
                            unsigned long nPts, MTH_tt_Vector3* pts, SCR_tt_Signal_* sig) {
    unsigned long L[256];
    unsigned long k0;
    COB_NavStock_ st;
    COB_NavStock_ bestSt;
    MTH_tt_Vector3 d2;
    MTH_tt_Vector3 edge;
    MTH_tt_Vector3 mid;
    MTH_tt_Vector3 n;
    MTH_tt_Vector3 up;
    MTH_tt_Vector3 d;
    MTH_tt_Vector3 cross;
    COB_NavHeap_ hp;
    register float va;
    unsigned long stop;
    unsigned long bestIdx;
    unsigned short* vt;
    COB_tt_NavDijkNode_* nb;
    COB_tt_NavDijkNode_* cn;
    unsigned long e;
    K3D_Tri_* t;
    COB_tt_NavDijkNode_* pool;
    unsigned long nbTri;
    unsigned long i;
    if (self->geo->lays == 0) return -1;
    if (fn_8015272C(self, start)) return 0;
    unsigned long j0;
    j0 = start >> 8;
    k0 = start & 0xFF;
    unsigned long mat0;
    mat0 = self->geo->GMatID(0, k0, j0) & 0xFFFF;
    if (mat0 > 0xFF) return 0;
    if (*(float*)((char*)lbl_804B2AF0 + 0x1C + mat0 * 4) <= 0.0001f) return 0;
    unsigned long total;
    total = 0;
    for (unsigned long g = 0; g < self->geo->grpCount; g++) {
        L[g] = total;
        total += self->geo->grp[g].count;
    }
    if (total == 0) return 0;
    memset(&st, 0, 0x8C);
    fn_8014A2EC(&hp, total, 0);
    pool = (COB_tt_NavDijkNode_*)fn_8001CBD8(lbl_804A807C, total * 0x24);
    memset_generic(pool, 0, total * 0x24);
    unsigned long startIdx;
    startIdx = L[k0] + j0;
    float zero = 0.0f;
    up.z = 1.0f;
    up.x = zero;
    up.y = zero;
    COB_tt_NavDijkNode_* sn;
    sn = pool + startIdx;
    unsigned long nbGroup;
    register float vb;
    COB_M_VecLoad(va, vb, sv);
    stop = 0;
    sn->parent = 0xFFFFFFFF;
    sn->steps = 0;
    sn->j = j0;
    sn->k = k0;
    sn->g = zero;
    sn->flags |= 3;
    COB_M_VecStore(&sn->pos, va, vb);
    sn->flags |= 1;
    fn_801469E8(&hp, startIdx, sn->g);
    float best;
    best = 0.0f;
    bestIdx = 0xFFFFFFFF;
    unsigned long c;
    while (hp.count != 0 && stop == 0) {
        c = fn_80146A58(&hp);
        cn = pool + c;
        cn->flags &= ~1UL;
        if (cn->steps >= maxSteps) continue;
        t = (K3D_Tri_*)(self->geo->lays[cn->k].tris + cn->j * 0x1C);
        vt = (unsigned short*)(self->geo->grp[cn->k].verts + cn->j * 12);
        for (e = 0; e < 4; e++) {
            if (e == 3) {
                NavExtra_* x = (NavExtra_*)t->extra;
                if (x == 0) break;
                if (x->packed == 0xFFFFFFFF) continue;
                unsigned long m1 = NAVP->incMask;
                if (m1 != 0xFFFFFFFF && (x->u10 & m1) == 0) continue;
                if (x->u10 & NAVP->excMask) continue;
                nbGroup = ((NavExtra_*)t->extra)->packed & 0xFF;
                nbTri = ((NavExtra_*)t->extra)->packed >> 8;
            } else {
                nbTri = t->e[e];
                nbGroup = t->v[e];
                fn_8015A630(self, cn->k, cn->j, e, &edge);
                fn_80015FD4(&edge, &edge, 0.5f);
                COB_M_VecCopyR(&mid, &self->geo->pool[vt[e]]);
                MTH_Vec3Add(&mid, &mid, &edge);
                MTH_Vec3CrossProduct(&n, &up, &edge);
                register MTH_tt_Vector3* pv = &n;
                register float l = fn_8001B77C(pv);
                if (0.0f != l) {
                    register float c3 = 3.0f;
                    register float c05 = 0.5f;
                    register float y;
                    register float y2;
                    register float s;
                    asm {
                        frsqrte y, l
                        fmuls y2, y, y
                        fmuls y, y, c05
                        fnmsubs y2, y2, l, c3
                        fmuls s, y2, y
                    }
                    fn_80015FD4(pv, pv, s);
                } else {
                    n.z = 0.0f;
                    n.y = 0.0f;
                    n.x = 0.0f;
                }
                for (i = 0; i < nPts; i++) {
                    fn_80010CE0(&d, &mid, &pts[i]);
                    if (nbTri != 0xFFFFFFFF &&
                        MTH_f32_Vec3DotProduct((MTH_tt_Vector3*)(self->geo->grp[nbGroup].nrm + nbTri * 12), &d) < 0.0f) break;
                    if (MTH_f32_Vec3DotProduct(&n, &d) < 0.0f) break;
                }
                if (i == nPts) {
                    st.result = 0;
                    st.cur = cn->k | (cn->j << 8);
                    if (nbTri == 0xFFFFFFFF) {
                        st.nb = 0xFFFFFFFF;
                    } else {
                        st.nb = nbGroup | (nbTri << 8);
                    }
                    st.g = cn->g;
                    COB_M_VecCopyR(&st.v50, &self->geo->pool[vt[e]]);
                    COB_NAV_TO_WORLD(self, &st.v50);
                    COB_M_VecCopyR(&st.v5C, &self->geo->pool[vt[(e + 1) % 3]]);
                    COB_NAV_TO_WORLD(self, &st.v5C);
                    fn_800BAEF0(&n, fn_8006D108(self->unk18, 1, 1));
                    {
                        register float nb_;
                        register float na_;
                        COB_M_VecLoad(na_, nb_, &n);
                        COB_M_VecStore(&st.v68, na_, nb_);
                    }
                    SCR::CallEGLTrigger(sig, (ViD_tt_Stock_*)&st, 0);
                    if (bestIdx == 0xFFFFFFFF || st.g < best) {
                        best = st.g;
                        bestIdx = c;
                        memcpy(&bestSt, &st, 0x8C);
                    }
                    if (st.result == 1) {
                        stop = 1;
                        break;
                    }
                }
                if (stop) break;
                if (nbTri == 0xFFFFFFFF) continue;
            }
            unsigned long nbIdx = L[nbGroup] + nbTri;
            if (nbIdx == cn->parent) continue;
            if (fn_8015AFE8(self, cn->k, cn->j, nbGroup, nbTri, e, 0xFFFFFFFF)) continue;
            nb = pool + nbIdx;
            MTH_tt_Vector3* np = &nb->pos;
            fn_8015AF44(self, (unsigned short*)(self->geo->grp[nbGroup].verts + nbTri * 12), np);
            float cost;
            if (e == 3) {
                cost = ((NavExtra_*)t->extra)->cost;
            } else {
                fn_8015A480(self, cn->k, cn->j, e, &cn->pos, np, &cross);
                float c1 = NAVP->matCost[self->geo->GMatID(0, cn->k, cn->j) & 0xFFFF];
                c1 *= self->tbl->ents[((K3D_Tri_*)(self->geo->lays[cn->k].tris + cn->j * 0x1C))->ent].cost[lbl_8054DF18];
                fn_80010CE0(&d2, &cn->pos, &cross);
                c1 *= PSVECMag(&d2);
                float c2 = NAVP->matCost[self->geo->GMatID(0, nbGroup, nbTri) & 0xFFFF];
                c2 *= self->tbl->ents[((K3D_Tri_*)(self->geo->lays[nbGroup].tris + nbTri * 0x1C))->ent].cost[lbl_8054DF18];
                fn_80010CE0(&d2, &nb->pos, &cross);
                cost = c2 * PSVECMag(&d2) + c1;
            }
            K3D_Tri_* nt = (K3D_Tri_*)(self->geo->lays[nbGroup].tris + nbTri * 0x1C);
            if (nt->extra != 0 && ((NavExtra_*)nt->extra)->mask != 0) {
                unsigned long mask = ((NavExtra_*)nt->extra)->mask;
                for (unsigned long b = 0; b < 32; b++) {
                    if (mask & (1UL << b)) cost += NAVP->bitCost[b];
                }
            }
            cost += cn->g;
            if ((nb->flags & 3) != 0 && !(cost < nb->g)) continue;
            nb->flags &= ~2UL;
            nb->parent = c;
            nb->steps = cn->steps + 1;
            nb->g = cost;
            nb->j = nbTri;
            nb->k = nbGroup;
            if (nb->flags & 1) {
                fn_80146AC0(&hp, nbIdx, nb->g);
            } else {
                nb->flags |= 1;
                fn_801469E8(&hp, nbIdx, nb->g);
            }
        }
        cn->flags |= 2;
    }
    unsigned long cnt = 0;
    if (bestIdx != 0xFFFFFFFF) {
        bestSt.result = 1;
        SCR::CallEGLTrigger(sig, (ViD_tt_Stock_*)&bestSt, 0);
        while (bestIdx != 0xFFFFFFFF) {
            COB_tt_NavDijkNode_* pn = pool + bestIdx;
            out[cnt] = (pn->j << 8) + pn->k;
            cnt++;
            bestIdx = pn->parent;
        }
    }
    fn_80040488(lbl_804A807C, hp.keys);
    fn_800403C4(lbl_804A807C, pool);
    return (long)cnt;
}

// Trigger-driven Dijkstra from packed start `start` (group | tri << 8) over the triangle graph (edge cost = distance
// between centroids). Each popped node that is valid (NavTriangleIsValid) and not rejected by fn_8015272C is handed to
// the script signal `sig` through a stock record (node, cost, world centroid, three world corners, world normal); the
// script's result word: 1 stops the search, 2 skips the node's neighbours. sv is not used. Returns 0, or -1 when the
// COB has no layer data.
extern "C" long fn_8015C8EC(COB* self, unsigned long start, MTH_tt_Vector3* sv, SCR_tt_Signal_* sig) {
    unsigned long L[256];
    COB_NavStock_ st;
    MTH_tt_Vector3 d;
    COB_NavHeap_ hp;
    // @hoist
    register MTH_tt_Vector3* p50;
    register MTH_tt_Vector3* p5C;
    register MTH_tt_Vector3* p68;
    register MTH_tt_Vector3* p74;
    register MTH_tt_Vector3* p80;
    COB_tt_NavDijkNode_* cn;
    COB_tt_NavDijkNode_* nb;
    unsigned long e;
    K3D_Tri_* t;
    COB_tt_NavDijkNode_* pool;
    unsigned long nbGroup;
    unsigned long nbTri;
    unsigned long nbIdx;
    unsigned short* vt;
    unsigned long packed;
    unsigned long c;
    // @end
    if (self->geo->lays == 0) return -1;
    unsigned long total = 0;
    for (unsigned long g = 0; g < self->geo->grpCount; g++) {
        L[g] = total;
        total += self->geo->grp[g].count;
    }
    if (total == 0) return 0;
    fn_8014A2EC(&hp, total, 0);
    pool = (COB_tt_NavDijkNode_*)fn_8001CBD8(lbl_804A807C, total * 0x24);
    memset_generic(pool, 0, total * 0x24);
    memset(&st, 0, 0x8C);
    unsigned long j0 = start >> 8;
    unsigned long k0 = start & 0xFF;
    st.cob = self;
    COB_tt_NavDijkNode_* sn;
    unsigned long startIdx;
    startIdx = L[k0] + j0;
    st.owner = self->unk18;
    sn = pool + startIdx;
    sn->parent = 0xFFFFFFFF;
    sn->steps = 0;
    sn->j = j0;
    sn->k = k0;
    sn->g = 0.0f;
    sn->flags |= 3;
    fn_8015AF44(self, (unsigned short*)(self->geo->grp[k0].verts + j0 * 12), &sn->pos);
    sn->flags |= 1;
    fn_801469E8(&hp, startIdx, sn->g);
    p50 = &st.v50;
    p5C = &st.v5C;
    p68 = &st.v68;
    p74 = &st.v74;
    p80 = &st.v80;
    while (hp.count != 0) {
        c = fn_80146A58(&hp);
        cn = pool + c;
        cn->flags &= ~1UL;
        t = (K3D_Tri_*)(self->geo->lays[cn->k].tris + cn->j * 0x1C);
        vt = (unsigned short*)(self->geo->grp[cn->k].verts + cn->j * 12);
        packed = cn->k | (cn->j << 8);
        if (self->NavTriangleIsValid(cn->k, cn->j) && fn_8015272C(self, packed) == 0) {
            st.result = 0;
            st.cur = packed;
            st.g = cn->g;
            COB_M_VecCopyR(p50, &cn->pos);
            COB_NAV_TO_WORLD(self, p50);
            COB_M_VecCopyR(p5C, &self->geo->pool[vt[0]]);
            COB_NAV_TO_WORLD(self, p5C);
            COB_M_VecCopyR(p68, &self->geo->pool[vt[1]]);
            COB_NAV_TO_WORLD(self, p68);
            COB_M_VecCopyR(p74, &self->geo->pool[vt[2]]);
            COB_NAV_TO_WORLD(self, p74);
            COB_M_VecCopyR(p80, (MTH_tt_Vector3*)(self->geo->grp[cn->k].nrm + cn->j * 12));
            fn_800BAEF0(p80, fn_8006D108(self->unk18, 1, 1));
            SCR::CallEGLTrigger(sig, (ViD_tt_Stock_*)&st, 0);
            if (st.result == 1) break;
            if (st.result == 2) continue;
        }
        for (e = 0; e < 3; e++) {
            nbTri = t->e[e];
            nbGroup = t->v[e];
            if (nbTri == 0xFFFFFFFF) continue;
            nbIdx = L[nbGroup] + nbTri;
            if (nbIdx == cn->parent) continue;
            nb = pool + nbIdx;
            if ((nb->flags & 3) != 0) continue;
            fn_8015AF44(self, (unsigned short*)(self->geo->grp[nbGroup].verts + nbTri * 12), &nb->pos);
            fn_80010CE0(&d, &cn->pos, &nb->pos);
            float g = PSVECMag(&d);
            g += cn->g;
            nb->parent = c;
            nb->steps = cn->steps + 1;
            nb->g = g;
            nb->j = nbTri;
            nb->k = nbGroup;
            nb->flags |= 1;
            fn_801469E8(&hp, nbIdx, nb->g);
        }
        cn->flags |= 2;
    }
    fn_80040488(lbl_804A807C, hp.keys);
    fn_800403C4(lbl_804A807C, pool);
    return 0;
}

// Reads the routing table from the stream: count (u16), then count rows of (count>>4)+1 u32 words.
void COB::NavRoutingLoad(unsigned char** cursor) {
    unsigned short count = fn_8002CC1C(cursor, 2, 0);
    if (count == 0) return;
    nav = (COB_tt_NavRouting_*)fn_8001CBD8(lbl_804A807C, 0x10);
    memset(nav, 0, 0x10);
    nav->n = count;
    unsigned long w = (unsigned long)nav->n >> 4;
    nav->rows = (unsigned long**)fn_8001CBD8(lbl_804A807C, nav->n * 4);
    nav->rows[0] = (unsigned long*)fn_8001CBD8(lbl_804A807C, nav->n * (w + 1) * 4);
    for (unsigned long i = 1; i < nav->n; i++) {
        nav->rows[i] = (unsigned long*)((char*)nav->rows[i - 1] + (w + 1) * 4);
    }
    unsigned long i = 0;
    for (; i < nav->n; i++) {
        for (unsigned long j = 0; j < w + 1; j++) {
            nav->rows[i][j] = fn_8002CCDC(cursor, 2, 0, 0);
        }
    }
}
