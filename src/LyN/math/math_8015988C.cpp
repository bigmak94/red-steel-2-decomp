// COB navigation/collision natives and helpers, engine functions 0x8015988C-0x8015AF44 (packet D0243, part of a larger TU).
// COB: +0x18 desc (fn_8006D108), +0x24 K3D_geometric* geo, +0x40 crossable flags, +0x70 COB_tt_Layer** layers,
//      +0x78 entry table (COB_tt_Tbl_: u16 n @0, ents @4, stride 0xE4; u16 id @0, float @8 per layer, flags @4).
// K3D_geometric: +0x28 Vec3 pool (stride 0xC), +0x60 K3D_Grp_ table (stride 0x18: verts @8, normals @0xC),
//      +0x6C K3D_Lay_ table (stride 8: tris @4). Tri record (stride 0x1C): u32 e[3] @0,4,8; u16 v[3] @0xC,0xE,0x10;
//      char* extra @0x18 (extra->u32 @0xC = byte0 | (24-bit value << 8)).
// Vertex index record (stride 0xC): u16 x3.
// Handle context lbl_8054DDF0: +0x23804 list base, +0x2380C current handle (resolved to a COB* when bit 0 is set),
//      +0x23810 next handle.
#include "LyN/lyn.h"

struct COB_tt_Layer { char p0[0x84]; char* p84; char p88[0x98 - 0x88]; char* p98; };
struct COB_tt_Tbl_ { unsigned short n; char p2[2]; char* ents; };
struct MTH_tt_TrMatrix { char p[0x30]; };
struct INT_tt_RayCast;
struct ViD_tt_RayCast;
struct ViD;
struct K3D_Lay_ { char p0[4]; char* tris; };
struct K3D_Grp_ { char p0[8]; char* verts; char* nrm; char p16[8]; };
struct K3D_Tri_ { unsigned long e[3]; unsigned short v[3]; char p12[6]; char* extra; };

class K3D_geometric {
public:
    char p0[0x28];
    MTH_tt_Vector3* pool;              // +0x28
    char p2C[0x60 - 0x2C];
    K3D_Grp_* grp;                     // +0x60
    char p64[0x6C - 0x64];
    K3D_Lay_* lays;                    // +0x6C
    unsigned long GMatID(unsigned long a, unsigned long b, unsigned long c);
    void ProximityComputeFast();
    long b_RayCast(MTH_tt_TrMatrix* m, MTH_tt_Vector3* a, MTH_tt_Vector3* b, INT_tt_RayCast* r,
                   unsigned long* p1, unsigned long* p2, unsigned long* p3, unsigned long* p4,
                   unsigned long (*f1)(unsigned long), unsigned long (*f2)(unsigned long), unsigned long u, float f);
};

class COB {
public:
    char p0[0x18];
    char* desc18;                      // +0x18
    char p1C[0x24 - 0x1C];
    K3D_geometric* geo;                // +0x24
    char p28[0x40 - 0x28];
    unsigned long crossable;           // +0x40
    char p44[0x70 - 0x44];
    COB_tt_Layer** layers;             // +0x70
    char p74[4];
    COB_tt_Tbl_* tbl;                  // +0x78
    void NavNextTriGet(unsigned long& a, unsigned long& b, float f, MTH_tt_Vector3* p, MTH_tt_Vector3* q,
                       float& t, MTH_tt_Vector3* out);
};

extern "C" long fn_8007E2C0();                 // pop long
extern "C" void* fn_8007E2EC();                // pop pointer
extern "C" float fn_8007F238();                // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();      // pop vector pointer
extern "C" void fn_8007E434(long v);           // push long
extern "C" void fn_8007F298(float f);          // push float
extern "C" COB* fn_8010EA98(long id);          // engine object by id (0x14 = COB)
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" unsigned long fn_8013ED3C(COB* self, COB_tt_Layer* layer, unsigned short a5, unsigned short a6,
                                     unsigned long a7, unsigned long old, float f);
extern "C" void fn_801586EC(COB* self, long layer, unsigned short idx);
extern "C" long fn_80145844(COB* o, MTH_tt_Vector3* p, float f, void* b, MTH_tt_Vector3* a);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* v, float s);
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" long fn_8001DA6C(MTH_tt_Vector3* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* n, unsigned long flag);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" long fn_801526DC(COB* self, unsigned long v);
extern "C" void fn_800BAEF0(MTH_tt_Vector3* v, const MTH_tt_Matrix44* m);

void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* in);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Add(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

class ViD {
public:
    float InitRayCast(ViD_tt_RayCast* r, unsigned long a, MTH_tt_Vector3* v, unsigned long b);
};

extern char* lbl_8054DDF0;
extern char* lbl_8054DD84;
extern unsigned long lbl_8054DF18;
extern unsigned long lbl_8054DF1C;
extern unsigned short lbl_8054DE98;
extern char lbl_804B2AF0[0x4E4];

// Resolves the handle context's current entry (lbl_8054DDF0+0x2380C) when its bit 0 is set. Written in place
// in each function: it has branches, so it is never inlined by CodeWarrior.
#define COB_HANDLE_RESOLVE()                                                                          \
    {                                                                                                 \
        unsigned long s_ = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);                                 \
        if (s_ & 1) {                                                                                 \
            if (s_ & 0x10000) {                                                                       \
                char* u_ = lbl_8054DD84;                                                              \
                *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = fn_80076DE4(u_, *(char**)(u_ + 0xC) + 0x18, \
                    (s_ & 0xFFFF0000UL) >> 17, (unsigned short)((unsigned short)s_ >> 1));            \
            } else {                                                                                  \
                char* list_ = (char*)*(unsigned long*)(lbl_8054DDF0 + 0x23804) + 0x2C;                \
                *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, list_,         \
                    (s_ & 0xFFFF0000UL) >> 17, (unsigned short)((unsigned short)s_ >> 1));            \
            }                                                                                         \
        }                                                                                             \
    }

// NONMATCHING: 87% register allocation of the key == -1 loop (target keeps the entry index in r6)
extern "C" void fn_8015988C(COB* self, long bit, long key, float f) {
    lbl_8054DF18 = bit;
    lbl_8054DF1C = 1UL << bit;
    COB_tt_Tbl_* t = self->tbl;
    if (t == 0) return;
    if (key == -1) {
        unsigned long off = 0;
        unsigned long i = 0;
        for (; i < self->tbl->n; i++) {
            *(float*)(self->tbl->ents + off + (lbl_8054DF18 << 2) + 8) = f;
            off += 0xE4;
        }
    } else {
        unsigned long off = 0;
        unsigned short k = (unsigned short)key;
        for (unsigned long i = 0; i < t->n; i++) {
            char* base = t->ents;
            if (k == *(unsigned short*)(base + off)) {
                *(float*)(base + off + ((unsigned long)bit << 2) + 8) = f;
                return;
            }
            off += 0xE4;
        }
    }
}

extern "C" char* fn_80159938(char* pc) {
    float f = fn_8007F238();
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_8015988C(o, b, a, f);
    return pc + 4;
}

// NONMATCHING: 79% register allocation of the loop (target keeps the entry offset in r3 and reloads the table base each pass)
extern "C" float fn_8015999C(COB* self, long bit, long key) {
    COB_tt_Tbl_* t = self->tbl;
    if (t == 0) return -1.0f;
    unsigned long n = t->n;
    unsigned long off = 0;
    unsigned short k = (unsigned short)key;
    for (unsigned long i = 0; i < n; i++) {
        if (k == *(unsigned short*)(t->ents + off)) return *(float*)(t->ents + off + ((unsigned long)bit << 2) + 8);
        off += 0xE4;
    }
    return -1.0f;
}

extern "C" char* fn_801599FC(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_8007F298(fn_8015999C(o, b, a));
    return pc + 4;
}

// NONMATCHING: 86% register allocation of the mask (target keeps it in r0) and the key == -1 loop
extern "C" void fn_80159A50(COB* self, long bit, long key) {
    lbl_8054DF18 = bit;
    lbl_8054DF1C = 1UL << bit;
    COB_tt_Tbl_* t = self->tbl;
    if (t == 0) return;
    if (key == -1) {
        unsigned long off = 0;
        for (unsigned long i = 0; i < self->tbl->n; i++) {
            char* base = self->tbl->ents;
            *(unsigned long*)(base + off + 4) &= ~lbl_8054DF1C;
            off += 0xE4;
        }
    } else {
        unsigned short k = (unsigned short)key;
        unsigned long mask = lbl_8054DF1C;
        unsigned long off = 0;
        for (unsigned long i = 0; i < t->n; i++) {
            char* base = t->ents;
            if (k == *(unsigned short*)(base + off)) {
                *(unsigned long*)(base + off + 4) &= ~mask;
                return;
            }
            off += 0xE4;
        }
    }
}

extern "C" char* fn_80159AFC(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_80159A50(o, b, a);
    return pc + 4;
}

extern "C" char* fn_80159B4C(char* pc) {
    long bit = fn_8007E2C0();
    lbl_8054DF18 = bit;
    lbl_8054DF1C = 1UL << bit;
    return pc + 4;
}

extern "C" char* fn_80159B8C(char* pc) {
    long x = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    unsigned short id = (unsigned short)o->geo->GMatID(1, (unsigned char)x, x >> 8);
    fn_8007E434(id);
    return pc + 4;
}

// NONMATCHING: 98% register allocation of the handle swap
extern "C" long fn_80159BE4(COB* self, long layer, long a5, long a6, long a7, float f) {
    COB_HANDLE_RESOLVE();
    unsigned long old = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);
    *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);
    return (unsigned short)fn_8013ED3C(self, self->layers[layer], (unsigned short)a5, (unsigned short)a6,
                                       a7, old, f);
}

// NONMATCHING: 98% register allocation of the four pops
extern "C" char* fn_80159CEC(char* pc) {
    float f = fn_8007F238();
    long a4, a3, a2, a1;
    a1 = fn_8007E2C0();
    a2 = fn_8007E2C0();
    a3 = fn_8007E2C0();
    a4 = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_801586EC(o, a4, (unsigned short)a3);
    fn_801586EC(o, a4, (unsigned short)a2);
    fn_8007E434(fn_80159BE4(o, a4, a3, a2, a1, f));
    return pc + 4;
}

// NONMATCHING: 98% register allocation of the handle swap (same body as fn_80159BE4)
extern "C" long fn_80159D90(COB* self, long layer, long a5, long a6, long a7, float f) {
    COB_HANDLE_RESOLVE();
    unsigned long old = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);
    *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);
    return (unsigned short)fn_8013ED3C(self, self->layers[layer], (unsigned short)a5, (unsigned short)a6,
                                       a7, old, f);
}

// NONMATCHING: 98% register allocation of the four pops
extern "C" char* fn_80159E98(char* pc) {
    float f = fn_8007F238();
    long a4, a3, a2, a1;
    a1 = fn_8007E2C0();
    a2 = fn_8007E2C0();
    a3 = fn_8007E2C0();
    a4 = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_801586EC(o, a4, (unsigned short)a3);
    fn_801586EC(o, a4, (unsigned short)a2);
    fn_8007E434(fn_80159D90(o, a4, a3, a2, a1, f));
    return pc + 4;
}

extern "C" char* fn_80159F3C(char* pc) {
    lbl_8054DE98 = (unsigned short)fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 98% register allocation of the handle swap
extern "C" char* fn_80159F74(char* pc) {
    COB_HANDLE_RESOLVE();
    COB* old = (COB*)*(unsigned long*)(lbl_8054DDF0 + 0x2380C);
    *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);
    fn_8007E434((long)old->crossable);
    return pc + 4;
}

// NONMATCHING: 96% register allocation of the flags update
void COB_CrossableSet_C(COB* o, long a, long b) {
    o->crossable = (o->crossable | a) & ~b;
}

// NONMATCHING: 98% register allocation of the handle swap and the flags update
extern "C" char* fn_8015A05C(char* pc) {
    COB_HANDLE_RESOLVE();
    COB* old = (COB*)*(unsigned long*)(lbl_8054DDF0 + 0x2380C);
    *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    old->crossable = old->crossable | b;
    old->crossable = old->crossable & ~a;
    return pc + 4;
}

// NONMATCHING: 99% register allocation; reads an uninitialised local (r1+0x98) exactly as the asm does
extern "C" char* fn_8015A14C(char* pc) {
    MTH_tt_Vector3* a = fn_8007E678();
    void* b = fn_8007E2EC();
    float f = fn_8007F238();
    MTH_tt_Vector3* c = fn_8007E678();
    COB* o = fn_8010EA98(0x14);
    MTH_tt_TrMatrix inv;
    MTH_tt_Vector3 p;
    MTH_tt_Vector3 off;                // r1+0x98: read by the asm, never written in this function
    MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)fn_8006D108(o->desc18, 1, 1));
    MTH_Matrix44Vec3Transform(&p, (const MTH_tt_Matrix44*)&inv, c);
    MTH_Vec3AddEqual(&p, &off);
    fn_8007E434(fn_80145844(o, &p, f, b, a));
    return pc + 4;
}

extern "C" void fn_8015A200() {
    memset_generic(lbl_804B2AF0, 0, 0x4E4);
    *(long*)(lbl_804B2AF0 + 4) = -1;
    *(long*)(lbl_804B2AF0 + 0xC) = -1;
}

// NONMATCHING: 98% register allocation of the triangle record compares
extern "C" void fn_8015A248(COB* self, long layer, long tri, unsigned long p6, unsigned long p7,
                            unsigned long* o8, unsigned long* o9, unsigned long* o10) {
    K3D_geometric* g = self->geo;
    K3D_Tri_* t = (K3D_Tri_*)(g->lays[layer].tris + tri * 0x1C);
    unsigned short* vv = (unsigned short*)(g->grp[layer].verts + tri * 0xC);
    if (t->v[0] == p6 && t->e[0] == p7) {
        *o8 = vv[0]; *o9 = vv[1]; *o10 = vv[2];
    } else if (t->v[1] == p6 && t->e[1] == p7) {
        *o8 = vv[1]; *o9 = vv[2]; *o10 = vv[0];
    } else if (t->v[2] == p6 && t->e[2] == p7) {
        *o8 = vv[2]; *o9 = vv[0]; *o10 = vv[1];
    } else {
        *o8 = -1; *o9 = -1; *o10 = -1;
    }
}

extern "C" long fn_8015A32C(COB* self, long layer, long tri, unsigned long p6, unsigned long p7) {
    K3D_Tri_* t = (K3D_Tri_*)(self->geo->lays[layer].tris + tri * 0x1C);
    if (t->v[0] == p6 && t->e[0] == p7) return 0;
    if (t->v[1] == p6 && t->e[1] == p7) return 1;
    if (t->v[2] == p6 && t->e[2] == p7) return 2;
    if (t->extra != 0) {
        unsigned long w = *(unsigned long*)(t->extra + 0xC);
        if ((w & 0xFF) == p6 && (w >> 8) == p7) return 4;
    }
    return -1;
}

extern "C" void fn_8015A3E0(COB* self, long layer, long tri, unsigned long k, unsigned long* o7, unsigned long* o8,
                            unsigned long* o9) {
    unsigned short* v = (unsigned short*)(self->geo->grp[layer].verts + tri * 0xC);
    switch (k) {
    case 0: *o7 = v[0]; *o8 = v[1]; *o9 = v[2]; break;
    case 1: *o7 = v[1]; *o8 = v[2]; *o9 = v[0]; break;
    case 2: *o7 = v[2]; *o8 = v[0]; *o9 = v[1]; break;
    default: *o7 = -1; *o8 = -1; *o9 = -1; break;
    }
}

// NONMATCHING: 99% register allocation of the closest-point blend
extern "C" void fn_8015A480(COB* self, long layer, long tri, unsigned long k, MTH_tt_Vector3* a, MTH_tt_Vector3* b,
                            MTH_tt_Vector3* out) {
    unsigned long i7, i8, i9;
    fn_8015A3E0(self, layer, tri, k, &i7, &i8, &i9);
    MTH_tt_Vector3 d1, d2, n, t0;
    fn_80010CE0(&d1, &self->geo->pool[i8], &self->geo->pool[i7]);
    fn_80010CE0(&d2, b, a);
    MTH_Vec3CrossProduct(&n, &d2, (MTH_tt_Vector3*)self->geo->grp[layer].nrm + tri);
    float dot = MTH_f32_Vec3DotProduct(&d1, &n);
    fn_80010CE0(&t0, a, &self->geo->pool[i7]);
    float t = 0.0f;
    if (dot != 0.0f) {
        t = MTH_f32_Vec3DotProduct(&t0, &n) / dot;
    }
    if (t <= 0.0f) {
        MTH_M_VecCopy(out, &self->geo->pool[i7]);
    } else if (t >= 1.0f) {
        MTH_M_VecCopy(out, &self->geo->pool[i8]);
    } else {
        fn_80015FD4(&d1, &d1, t);
        MTH_Vec3Add(out, &self->geo->pool[i7], &d1);
    }
}

// NONMATCHING: 99% register allocation of the edge vector
extern "C" void fn_8015A630(COB* self, long layer, long tri, long k, MTH_tt_Vector3* out) {
    unsigned long i7, i8, i9;
    fn_8015A3E0(self, layer, tri, k, &i7, &i8, &i9);
    MTH_tt_Vector3* pool = self->geo->pool;
    MTH_M_VecCopy(out, &pool[i8]);
    fn_80010CE0(out, out, &pool[i7]);
}

// Closest point of the triangle (vertices P0,P1,P2 from the vertex record) to point out, computed from the
// projection of p onto the triangle plane.
extern "C" long fn_8001DA6C(MTH_tt_Vector3* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c,
                            MTH_tt_Vector3* n, unsigned long flag);

// NONMATCHING: 94% register allocation of the three edge blocks and a frame layout difference
extern "C" void fn_8015A6B0(COB* self, long layer, long tri, MTH_tt_Vector3* p, MTH_tt_Vector3* out) {
    MTH_tt_Vector3* nrm = (MTH_tt_Vector3*)self->geo->grp[layer].nrm + tri;
    unsigned short* vi = (unsigned short*)(self->geo->grp[layer].verts + tri * 0xC);
    MTH_tt_Vector3 e, cl, d, bestpt;
    float best, len;
    fn_80010CE0(out, p, &self->geo->pool[vi[0]]);
    float dot = MTH_f32_Vec3DotProduct(out, nrm);
    fn_80015FD4(&cl, nrm, dot);
    fn_80010CE0(out, out, &cl);
    MTH_Vec3Add(out, out, &self->geo->pool[vi[0]]);
    if (fn_8001DA6C(out, &self->geo->pool[vi[0]], &self->geo->pool[vi[1]], &self->geo->pool[vi[2]], nrm, 0) != 0) {
        return;
    }
    // edge 0 -> 1
    fn_80010CE0(&e, &self->geo->pool[vi[1]], &self->geo->pool[vi[0]]);
    len = PSVECMag(&e);
    fn_80015FD4(&e, &e, 1.0f / len);
    fn_80010CE0(&cl, out, &self->geo->pool[vi[0]]);
    float s = MTH_f32_Vec3DotProduct(&cl, &e);
    if (s <= 0.0f) {
        MTH_M_VecCopy(&cl, &self->geo->pool[vi[0]]);
    } else if (s >= len) {
        MTH_M_VecCopy(&cl, &self->geo->pool[vi[1]]);
    } else {
        fn_80015FD4(&e, &e, s);
        MTH_Vec3Add(&cl, &self->geo->pool[vi[0]], &e);
    }
    fn_80010CE0(&d, out, &cl);
    best = fn_8001B77C(&d);
    MTH_M_VecCopy(&bestpt, &cl);
    // edge 1 -> 2
    fn_80010CE0(&e, &self->geo->pool[vi[2]], &self->geo->pool[vi[1]]);
    len = PSVECMag(&e);
    fn_80015FD4(&e, &e, 1.0f / len);
    fn_80010CE0(&cl, out, &self->geo->pool[vi[1]]);
    s = MTH_f32_Vec3DotProduct(&cl, &e);
    if (s <= 0.0f) {
        MTH_M_VecCopy(&cl, &self->geo->pool[vi[1]]);
    } else if (s >= len) {
        MTH_M_VecCopy(&cl, &self->geo->pool[vi[2]]);
    } else {
        fn_80015FD4(&e, &e, s);
        MTH_Vec3Add(&cl, &self->geo->pool[vi[1]], &e);
    }
    fn_80010CE0(&d, out, &cl);
    float dd = fn_8001B77C(&d);
    if (dd < best) {
        best = dd;
        MTH_M_VecCopy(&bestpt, &cl);
    }
    // edge 2 -> 0
    fn_80010CE0(&e, &self->geo->pool[vi[0]], &self->geo->pool[vi[2]]);
    len = PSVECMag(&e);
    fn_80015FD4(&e, &e, 1.0f / len);
    fn_80010CE0(&cl, out, &self->geo->pool[vi[2]]);
    s = MTH_f32_Vec3DotProduct(&cl, &e);
    if (s <= 0.0f) {
        MTH_M_VecCopy(&cl, &self->geo->pool[vi[2]]);
    } else if (s >= len) {
        MTH_M_VecCopy(&cl, &self->geo->pool[vi[0]]);
    } else {
        fn_80015FD4(&e, &e, s);
        MTH_Vec3Add(&cl, &self->geo->pool[vi[2]], &e);
    }
    fn_80010CE0(&d, out, &cl);
    dd = fn_8001B77C(&d);
    if (dd < best) {
        best = dd;
        MTH_M_VecCopy(&bestpt, &cl);
    }
    MTH_M_VecCopy(out, &bestpt);
}

extern "C" void* memset(void* p, int c, unsigned long n);
extern unsigned short lbl_8054DEC4;
extern unsigned short lbl_8054DED0;
extern unsigned short lbl_8054DEBC;
extern unsigned long lbl_8054DF28;

// Ray-casts down onto the COB triangles from pos and steps through the navigation triangles (NavNextTriGet)
// until it finds one or cycles. *io packs (layer | tri << 8) of the previous hit; *outid receives the new pack.
// NONMATCHING: 93% register allocation and frame layout; the found-block layout and the float rounding of the height
// correction differ slightly from the target
extern "C" long fn_8015ABC8(COB* self, MTH_tt_Vector3* pos, unsigned long* io, MTH_tt_Vector3* out,
                            unsigned long* outid) {
    *outid = -1;
    if (self->geo->lays == 0) self->geo->ProximityComputeFast();
    MTH_tt_TrMatrix inv;
    MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)fn_8006D108(self->desc18, 1, 1));
    fn_800BAEF0(out, (const MTH_tt_Matrix44*)&inv);
    MTH_tt_Vector3 v1a8;                       // r1+0x1A8: read by the asm, never written in this function
    MTH_Vec3Add(out, out, &v1a8);
    lbl_8054DEC4 = 0;
    lbl_8054DED0 = 0;
    lbl_8054DEBC = 0;
    unsigned long ul1, ul2;
    if (*io == 0xFFFFFFFFUL) {
        fn_800BAEF0(pos, (const MTH_tt_Matrix44*)&inv);
        MTH_Vec3Add(pos, pos, &v1a8);
        float m98[36];
        memset(m98, 0, 0x90);
        m98[0] = 1.0f; m98[5] = 1.0f; m98[10] = 1.0f; m98[15] = 1.0f;
        m98[16] = 1.0f; m98[21] = 1.0f; m98[26] = 1.0f; m98[31] = 1.0f;
        MTH_tt_Vector3 vdir;
        vdir.x = 0.0f;
        vdir.y = 0.0f;
        vdir.z = -1000.0f;
        char ray[0x4C];
        unsigned long ul3, ul4;
        float fr = ((ViD*)lbl_8054DD84)->InitRayCast((ViD_tt_RayCast*)ray, 0, &vdir, 1);
        vdir.z = -1.0f;
        long hit = self->geo->b_RayCast((MTH_tt_TrMatrix*)m98, pos, &vdir, (INT_tt_RayCast*)ray, &ul1, &ul2, &ul3, &ul4,
                                        0, 0, *(unsigned long*)(self->desc18 + 0x14), fr);
        if (hit == 0) {
            lbl_8054DF28 = 0;
            return 1;
        }
        *io = (ul1 & 0xFF) | (ul2 << 8);
    } else {
        ul1 = *io & 0xFF;
        ul2 = (long)*io >> 8;
    }
    float t18;
    MTH_tt_Vector3 v30;
    unsigned long c1 = 0xFFFFFFFFUL, c2 = 0xFFFFFFFFUL, d1, d2;
    long found = 0;
    for (;;) {
        d1 = c1;
        d2 = c2;
        c1 = ul1;
        c2 = ul2;
        self->NavNextTriGet(ul1, ul2, 1.0001f, pos, out, t18, &v30);
        if (ul1 == 0xFFFFFFFFUL) {
            found = 1;
            MTH_M_VecCopy(out, &v30);
            break;
        }
        if ((lbl_8054DF28 & 1) && fn_801526DC(self, ul2)) {
            found = 1;
            MTH_M_VecCopy(out, &v30);
            break;
        }
        if (ul1 == c1 && ul2 == c2) break;
        if (ul1 == d1 && ul2 == d2) break;
    }
    *outid = (c1 & 0xFF) | (c2 << 8);
    if (found == 0 && ul1 != 0xFFFFFFFFUL) {
        MTH_tt_Vector3 tmp;
        K3D_geometric* g = self->geo;
        unsigned short* vi = (unsigned short*)(g->grp[ul1].verts + ul2 * 0xC);
        fn_80010CE0(&tmp, &g->pool[vi[0]], out);
        float dot = MTH_f32_Vec3DotProduct(&tmp, (MTH_tt_Vector3*)g->grp[ul1].nrm + ul2);
        t18 = dot;
        float tt = t18 / ((MTH_tt_Vector3*)g->grp[ul1].nrm + ul2)->z;
        t18 = tt;
        out->z += t18;
    }
    char* matrix = fn_8006D108(self->desc18, 1, 1);
    fn_800BAEF0(out, (const MTH_tt_Matrix44*)matrix);
    MTH_Vec3Add(out, out, (MTH_tt_Vector3*)(matrix + 0x80));
    lbl_8054DF28 = 0;
    return found;
}
