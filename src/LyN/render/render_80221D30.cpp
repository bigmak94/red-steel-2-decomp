// K3D_material_WiiBrush span/texel helpers (packet D0152), 0x80221D30-0x80223EBC.
// Layer views and the K3D_material_WiiBrush layout follow src/LyN/render/render_8021EFB0.cpp.
// Face record (Face_ below): +0x00 flag byte (0x1 left-first, 0x2/0x4 per-edge span flags summary, 0x8 dirty,
// 0x20 done), +0x01..+0x03 sorted vertex order, +0x04/+0x14/+0x24 the three edge records (Edge_: start/end rows,
// ushort span of columns, float slope, flags 0x2 = has span, 0x4 = border edge: no neighbour face shares it), +0x34 pointer to the id table
// (ushort [0..2] mesh position ids, [3..5] uv ids), +0x38 the 2x3 UV matrix handed to DrawTriangleFlat,
// +0x58 ushort vertex ids into the vertex records at ctx+0x174 and the Vec2 array at ctx+0x170.
// Ctx: +0x20 brush sub-object, +0x44 mesh (+0x28 Vec3 array), +0x48 mesh index, +0x6A/+0x6C ushort limits,
// +0xB8 flag (1 = no drawers), +0xBC / +0xC8 the two span drawers, +0x16C Vec2* table, +0x170 Vec2 array,
// +0x174 0x24-byte vertex records (+0x18 distance, +0x1C first link, +0x20 visited), +0x178 link table
// (+0x4 Vec2 base, +0x8 u32 links: high half = next node, low half = face id), +0xD4 float[6] UV transform,
// +0x12C its inverted 4x4 matrix.
// Float constants are written as literals: an extern float label is a variable for the compiler (not hoisted
// out of loops, not folded), which changed the code of fn_80221E84 / fn_80223B54.
#include "LyN/lyn.h"

#define FLD(T, p, o) (*(T*)((char*)(p) + (o)))

struct MTH_tt_Vector2 { float x, y; };
struct Face_;
struct Edge_;

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern const unsigned char lbl_8054FE24[3];            // edge index table
extern unsigned long lbl_8054FE88;               // bit masks for Copy (32 entries)
extern const unsigned short lbl_8054D210;         // 0xFFFF
extern const unsigned short lbl_8054D212;

extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long zero);
extern "C" float fn_80032FAC(float f);           // 1/sqrt (frsqrte + one Newton step): x * fn(x) = sqrt(x)
extern "C" float fn_80016250(float f);           // fabs
extern "C" int fn_802AAD6C(int x);               // abs
extern "C" void fn_8003BBF0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, float s);
extern "C" void fn_8021E970(void* self, void* obj);
extern "C" void fn_80033584(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);          // dst = normalised src
extern "C" void fn_800381D8(MTH_tt_Matrix44* m, const MTH_tt_Vector3* axis, float angle);  // rotation about axis
extern "C" double fn_802B8440(double x);                                               // acos
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" float fn_80221908(const MTH_tt_Vector2* v);          // squared length
extern "C" void fn_80221D0C(MTH_tt_Vector2* a, const MTH_tt_Vector2* b);   // a += b
extern "C" void fn_80220EC4(void* ctx, unsigned short idx);
extern "C" void fn_80220FB8(void* ctx, void* list, unsigned short idx);
extern "C" void* fn_80220DD8(void* ctx, void* tri, unsigned char a, unsigned char b);
extern "C" void* fn_80220BF4(void* ctx, long* idx);
extern "C" unsigned char fn_80220A8C(void* ctx, void* rec, unsigned short v);
extern "C" void fn_80220940(void* ctx, void* p);
extern "C" void fn_80220A10(void* ctx, void* rec, void* tri);
extern "C" void fn_80220C4C(void* ctx, void* list, void* rec);
extern "C" unsigned char fn_80221580(void* ctx, void* rec, unsigned short a, unsigned short b);
extern "C" void fn_80025230(void* list, void** item);
extern "C" void fn_80223A54(void* ctx, void* out, void* src, const unsigned short* a, const unsigned short* b);
extern "C" void fn_80239E18(void* unused, float* out, void* uvp);
extern "C" void fn_80223FB8(void* ctx, void* rec, unsigned long n, void* m);
extern "C" unsigned short fn_80222DCC(void* ctx, const float* p);
extern "C" unsigned short fn_80222D90(void* ctx, const short* p);
extern "C" int fn_8022300C(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b, float eps);
extern "C" void fn_8022305C(void* ctx, unsigned char* out, float** v);
extern "C" int fn_8022315C(void* ctx, void* rec);
extern "C" void fn_80222548(void* ctx, Face_* rec);
extern "C" void fn_8022271C(void* ctx, Face_* rec);
extern "C" void fn_80222AA0(void* ctx, Edge_* e, const float* a, const float* b, long flag);
extern "C" void fn_80222DF0(void* ctx, Face_* rec, Edge_* edge, unsigned char a, unsigned char b, const float* va, const float* vb);
extern "C" void fn_802232B4(void* ctx, void* rec);
extern "C" void fn_80222180(void* ctx, void* list, Face_* tri, const MTH_tt_Vector2* P);
extern "C" void fn_802220E8(void* s, unsigned short idx, float d, float e);
extern "C" float fn_80221D30(const MTH_tt_Vector2* P, const MTH_tt_Vector2* B, const MTH_tt_Vector2* C, MTH_tt_Vector2* out);
extern "C" float fn_80221E14(const MTH_tt_Vector2* P, const MTH_tt_Vector2* Q, const MTH_tt_Vector2* C, const MTH_tt_Vector2* D);

// C++ helpers of the engine (mangled names from the symbol table).
void MTH_Vec2Add(MTH_tt_Vector2* out, const MTH_tt_Vector2* a, const MTH_tt_Vector2* b);
float MTH_f32_Vec2DotProduct(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b);
void MTH_Vec2NormalizeEqual(MTH_tt_Vector2* v);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
void MTH_Matrix44InvertReal(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in);
void MTH_Matrix44RealMul(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);
void MTH_Matrix44Invert33(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in);
void MTH_Matrix44Vertex3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* b, const MTH_tt_Matrix44* c);

// K3D_material_WiiBrush: only the nested Drawer, as used here (the full class is in render_8021EFB0.cpp).
class K3D_material_WiiBrush {
public:
    class DrawUtils;                               // the layer object (K3D_Layer layout)
    class Drawer {
    public:
        virtual ~Drawer() {}
        virtual void vf0C(const unsigned short* a, const unsigned short* b, const unsigned short& c,
                          const unsigned short& d) const;   // vtable +0x0C (span pair between two edges)
        virtual void DrawTriangleFlat(const unsigned short* a, unsigned short& b, unsigned long c, const unsigned short* d,
                                      unsigned short& e, unsigned long f, const unsigned short& g, const unsigned short& h,
                                      const float (&m)[6]) const;   // vtable +0x10
        unsigned char u8_GetTexMaskAlpha(const unsigned short& x, const unsigned short& y) const;
        void CopyTexel(const unsigned short& a, const unsigned short& b, const unsigned short& c, const unsigned short& d) const;
        void Copy(unsigned long& dst, unsigned long a, const unsigned long& src, unsigned long b) const;
        static long b_IsNewTexel(DrawUtils* du, const unsigned short& x, const unsigned short& y);
        void* owner;                               // +0x04 (K3D_Layer*)
        short mode;                                // +0x08
    };
};

typedef K3D_material_WiiBrush::Drawer Drawer_;

// Face record (see the header comment): three edge records at +0x04, +0x14, +0x24.
struct Edge_ {
    unsigned short start;                          // +0x0
    unsigned short end;                            // +0x2
    unsigned short* span;                          // +0x4
    float slope;                                   // +0x8
    unsigned char flags;                           // +0xC
    char padD[3];
};
struct Face_ {
    unsigned char flags;                           // +0x00
    unsigned char order[3];                        // +0x01
    Edge_ e[3];                                    // +0x04
    unsigned short* ids;                           // +0x34
    float uv[6];                                   // +0x38
    char pad50[0x58 - 0x50];
    unsigned short vid[3];                         // +0x58
};
extern "C" void fn_80223568(Drawer_* d, Edge_* e);


// Closest point on segment B..C to P: out = that point; returns the squared distance from out to P.
// Paired-single temporaries as register variables (no fixed f0/f1 in the asm): f-registers follow declaration order.
extern "C" float fn_80221D30(const MTH_tt_Vector2* P, const MTH_tt_Vector2* B, const MTH_tt_Vector2* C, MTH_tt_Vector2* out) {
    MTH_tt_Vector2 v1, v2;
    register MTH_tt_Vector2* p1 = &v1;
    register MTH_tt_Vector2* p2 = &v2;
    register const MTH_tt_Vector2* pP = P;
    register const MTH_tt_Vector2* pB = B;
    register const MTH_tt_Vector2* pC = C;
    register float b, c, p;
    asm {
        psq_l c, 0(pC), 0, 0
        psq_l b, 0(pB), 0, 0
        psq_l p, 0(pP), 0, 0
        ps_sub c, c, b
        ps_sub p, p, b
        psq_st c, 0(p1), 0, 0
        psq_st p, 0(p2), 0, 0
    }
    float len = fn_80221908(&v1);
    register float t = MTH_f32_Vec2DotProduct(&v1, &v2) / len;
    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }
    {
        register MTH_tt_Vector2* pv = &v1;
        register float s;
        asm {
            psq_l s, 0(pv), 0, 0
            ps_muls0 s, s, t
            psq_st s, 0(pv), 0, 0
        }
    }
    MTH_Vec2Add(out, &v1, B);
    register MTH_tt_Vector2* po = out;
    register float o0, o1;
    asm {
        psq_l o1, 0(po), 0, 0
        psq_l o0, 0(pP), 0, 0
        ps_sub o1, o1, o0
        psq_st o1, 0(po), 0, 0
    }
    return fn_80221908(out);
}

// dot( normalize(Q - P), normalize(D - C) ).
extern "C" float fn_80221E14(const MTH_tt_Vector2* P, const MTH_tt_Vector2* Q, const MTH_tt_Vector2* C, const MTH_tt_Vector2* D) {
    MTH_tt_Vector2 a, b;
    register MTH_tt_Vector2* pa = &a;
    register MTH_tt_Vector2* pb = &b;
    register const MTH_tt_Vector2* pq = Q;
    register const MTH_tt_Vector2* pp = P;
    register const MTH_tt_Vector2* pd = D;
    register const MTH_tt_Vector2* pc = C;
    asm {
        psq_l f1, 0(pq), 0, 0
        psq_l f0, 0(pp), 0, 0
        psq_l f3, 0(pd), 0, 0
        psq_l f2, 0(pc), 0, 0
        ps_sub f1, f1, f0
        ps_sub f3, f3, f2
        psq_st f1, 0(pa), 0, 0
        psq_st f3, 0(pb), 0, 0
    }
    MTH_Vec2NormalizeEqual(&a);
    MTH_Vec2NormalizeEqual(&b);
    return MTH_f32_Vec2DotProduct(&a, &b);
}

// Face vertices first (flag + squared distance term), then the three edges of the face.
// P is non-const on purpose: a load through a const pointer in an asm block is hoisted above earlier stores.
// The edge table is const and re-read as lbl_8054FE24[i] (a j local gives a different CSE of j*2).
// NONMATCHING: 99.7% logic verified; only the registers of the first loop differ (constant 1 r27 vs r31, pv r29 vs r30)
extern "C" void fn_80221E84(void* ctx, void* list, Face_* tri, MTH_tt_Vector2* P) {
    for (unsigned char k = 0; k < 3; k++) {
        unsigned short* pv = &tri->vid[k];
        FLD(long, (char*)FLD(void*, ctx, 0x174) + *pv * 0x24, 0x20) = 1;
        register float d2;
        {
            register MTH_tt_Vector2* pp = P;
            register MTH_tt_Vector2* uv = (MTH_tt_Vector2*)FLD(void*, ctx, 0x170);
            register unsigned long off = *pv * 8;
            register float a, b;
            asm {
                psq_l b, 0(pp), 0, 0
                psq_lx a, uv, off, 0, 0
                ps_sub a, a, b
                ps_mul a, a, a
                ps_sum0 d2, a, b, a
            }
        }
        float w;
        if (d2 > 0.0f) {
            w = d2 * fn_80032FAC(d2);
        } else {
            w = 0.0f;
        }
        FLD(float, (char*)FLD(void*, ctx, 0x174) + *pv * 0x24, 0x18) = w;
        fn_80220EC4(ctx, *pv);
    }
    for (unsigned char i = 0; i < 3; i++) {
                Face_* rec = (Face_*)fn_80220DD8(ctx, tri, i, lbl_8054FE24[i]);
        if (rec != 0) {
            void* h = rec;
            rec->flags = (unsigned char)(rec->flags & ~8);
            fn_80025230((char*)list + 0x14, &h);
            fn_80220A10(ctx, rec, tri);
            fn_80220C4C(ctx, list, rec);
            fn_80220940(ctx, rec->ids + 3);
            unsigned char k = fn_80221580(ctx, rec, tri->ids[i], tri->ids[lbl_8054FE24[i]]);
            if (FLD(long, (char*)FLD(void*, ctx, 0x174) + rec->vid[k] * 0x24, 0x20) == 0) {
                MTH_tt_Vector2 q;
                float d1 = fn_80221D30(P, (MTH_tt_Vector2*)FLD(void*, ctx, 0x170) + tri->vid[i], (MTH_tt_Vector2*)FLD(void*, ctx, 0x170) + tri->vid[lbl_8054FE24[i]], &q);
                float d2 = fn_80221E14(P, &q, (MTH_tt_Vector2*)FLD(void*, ctx, 0x170) + tri->vid[i], (MTH_tt_Vector2*)FLD(void*, ctx, 0x170) + tri->vid[lbl_8054FE24[i]]);
                fn_80220FB8(ctx, list, rec->vid[k]);
                fn_802220E8(list, rec->vid[k], d1, d2);
            }
        }
    }
    tri->flags = (unsigned char)(tri->flags & ~8);
}

// Keeps the per-index minimum: arrays at +0x3C (distance) and +0x40 (|e|).
extern "C" void fn_802220E8(void* s, unsigned short idx, float d, float e) {
    float ae = fn_80016250(e);
    float* a1 = (float*)FLD(void*, s, 0x3C);
    if (d < a1[idx]) {
        a1[idx] = d;
        ((float*)FLD(void*, s, 0x40))[idx] = ae;
    } else if (d == a1[idx] && ae < ((float*)FLD(void*, s, 0x40))[idx]) {
        ((float*)FLD(void*, s, 0x40))[idx] = ae;
    }
}

// Same as fn_80221E84 for the edges flagged 0x8 (no vertex pass).
extern "C" void fn_80222180(void* ctx, void* list, Face_* tri, const MTH_tt_Vector2* P) {
    for (unsigned char i = 0; i < 3; i++) {
        Face_* rec = (Face_*)fn_80220DD8(ctx, tri, i, lbl_8054FE24[i]);
        if (rec != 0 && (rec->flags & 8) != 0) {
            void* h = rec;
            rec->flags = (unsigned char)(rec->flags & ~8);
            fn_80025230((char*)list + 0x14, &h);
            fn_80220A10(ctx, rec, tri);
            fn_80220C4C(ctx, list, rec);
            fn_80220940(ctx, rec->ids + 3);
            unsigned char k = fn_80221580(ctx, rec, tri->ids[i], tri->ids[lbl_8054FE24[i]]);
            if (FLD(long, (char*)FLD(void*, ctx, 0x174) + rec->vid[k] * 0x24, 0x20) == 0) {
                MTH_tt_Vector2 q;
                float d1 = fn_80221D30(P, (MTH_tt_Vector2*)FLD(void*, ctx, 0x170) + tri->vid[i], (MTH_tt_Vector2*)FLD(void*, ctx, 0x170) + tri->vid[lbl_8054FE24[i]], &q);
                float d2 = fn_80221E14(P, &q, (MTH_tt_Vector2*)FLD(void*, ctx, 0x170) + tri->vid[i], (MTH_tt_Vector2*)FLD(void*, ctx, 0x170) + tri->vid[lbl_8054FE24[i]]);
                fn_80220FB8(ctx, list, rec->vid[k]);
                fn_802220E8(list, rec->vid[k], d1, d2);
            }
        }
    }
}

// Walks the face list of vertex idx (link table ctx+0x178 +8: high half = next, low half = face id), two passes.
extern "C" void fn_80222330(void* ctx, void* list, unsigned short idx, const MTH_tt_Vector2* P) {
    long it1;
    long it2;
    void* h;
    unsigned short head = FLD(unsigned short, (char*)FLD(void*, ctx, 0x174) + idx * 0x24, 0x1C);
    unsigned long* links = (unsigned long*)FLD(void*, FLD(void*, ctx, 0x178), 8);
    unsigned long node = head;
    unsigned short item = links[node] & 0xFFFF;
    while (item != 0xFFFF) {
        it1 = item;
        Face_* rec = (Face_*)fn_80220BF4(ctx, &it1);
        unsigned char k = fn_80220A8C(ctx, rec, head);
        if ((rec->flags & 8) == 0 && idx == rec->vid[k]) {
            fn_80222548(ctx, rec);
            fn_8022271C(ctx, rec);
            if (rec->e[2].start != rec->e[2].end) {
                fn_802232B4(ctx, rec);
                if (FLD(long, ctx, 0xB8) == 0 && (rec->flags & 4) != 0) {
                    h = rec;
                    fn_80025230(list, &h);
                }
            }
        }
        links = (unsigned long*)FLD(void*, FLD(void*, ctx, 0x178), 8);
        unsigned short nxt = (links[node] & 0xFFFF0000) >> 16;
        if (nxt == 0xFFFF) {
            break;
        }
        node = nxt;
        item = links[node] & 0xFFFF;
    }
    node = head;
    item = links[node] & 0xFFFF;
    while (item != 0xFFFF) {
        it2 = item;
        Face_* rec = (Face_*)fn_80220BF4(ctx, &it2);
        unsigned char k = fn_80220A8C(ctx, rec, head);
        if ((rec->flags & 8) == 0 && (*(volatile unsigned char*)&rec->flags & 0x20) != 0 && idx == rec->vid[k] && fn_8022315C(ctx, rec) != 0) {
            fn_80222180(ctx, list, rec, P);
        }
        links = (unsigned long*)FLD(void*, FLD(void*, ctx, 0x178), 8);
        unsigned short nxt = (links[node] & 0xFFFF0000) >> 16;
        if (nxt == 0xFFFF) {
            break;
        }
        node = nxt;
        item = links[node] & 0xFFFF;
    }
}

// Face transform: M = [P0 P1 P2 O] (O = centroid-like point of the three positions), inverted, times the UV
// matrix, handed to fn_80223FB8.
extern "C" void fn_80222548(void* ctx, Face_* rec) {
    MTH_tt_Vector3* P[3];
    MTH_tt_Vector2* U[3];
    MTH_tt_Vector3 O;
    MTH_tt_Matrix44 M, B, R, Inv;
    for (unsigned char i = 0; i < 3; i++) {
        P[i] = (MTH_tt_Vector3*)FLD(void*, FLD(void*, ctx, 0x44), 0x28) + rec->ids[i];
        U[i] = (MTH_tt_Vector2*)FLD(void*, ctx, 0x170) + rec->vid[i];
    }
    fn_8003BBF0(&O, P[0], P[1], P[2]);
    MTH_Vec3AddEqual(&O, P[0]);
    M.m[0][0] = P[0]->x;
    M.m[1][0] = P[1]->x;
    M.m[2][0] = P[2]->x;
    M.m[3][0] = O.x;
    M.m[0][1] = P[0]->y;
    M.m[1][1] = P[1]->y;
    M.m[2][1] = P[2]->y;
    M.m[3][1] = O.y;
    M.m[0][2] = P[0]->z;
    M.m[1][2] = P[1]->z;
    M.m[2][2] = P[2]->z;
    M.m[3][2] = O.z;
    M.m[0][3] = 1.0f;
    M.m[1][3] = 1.0f;
    M.m[2][3] = 1.0f;
    M.m[3][3] = 1.0f;
    B.m[0][0] = U[0]->x;
    B.m[0][1] = U[0]->y;
    B.m[0][2] = 1.0f;
    B.m[0][3] = 1.0f;
    B.m[1][0] = U[1]->x;
    B.m[1][1] = U[1]->y;
    B.m[1][2] = 1.0f;
    B.m[1][3] = 1.0f;
    B.m[2][0] = U[2]->x;
    B.m[2][1] = U[2]->y;
    B.m[2][2] = 1.0f;
    B.m[2][3] = 1.0f;
    B.m[3][0] = U[0]->x;
    B.m[3][1] = 1.0f + U[0]->y;
    B.m[3][2] = 0.0f;
    B.m[3][3] = 1.0f;
    MTH_Matrix44InvertReal(&Inv, &M);
    MTH_Matrix44RealMul(&R, &Inv, &B);
    fn_80223FB8(ctx, rec, FLD(unsigned long, ctx, 0x48), &R);
}

// Span limits of the face from its three vertices, sorted by y (fn_8022305C); fills the three edge records.
extern "C" void fn_8022271C(void* ctx, Face_* rec) {
    unsigned char o[3];
    float* v[3];
    unsigned long* t16c = (unsigned long*)FLD(void*, ctx, 0x16C);
    v[0] = (float*)t16c[rec->ids[3]];
    v[1] = (float*)t16c[rec->ids[4]];
    v[2] = (float*)t16c[rec->ids[5]];
    if (FLD(long, ctx, 0xB8) != 0) {
        fn_8022305C(ctx, o, v);
        for (unsigned char i = 0; i < 3; i++) {
            rec->order[i] = o[i];
        }
        fn_80222DF0(ctx, rec, &rec->e[0], o[0], o[1], v[o[0]], v[o[1]]);
        fn_80222DF0(ctx, rec, &rec->e[1], o[1], o[2], v[o[1]], v[o[2]]);
        fn_80222DF0(ctx, rec, &rec->e[2], o[0], o[2], v[o[0]], v[o[2]]);
        rec->flags = (unsigned char)(rec->flags | ((rec->e[2].flags | (rec->e[0].flags | rec->e[1].flags)) & 4));
        rec->flags |= 0x20;
        return;
    }
    fn_8022305C(ctx, o, v);
    for (unsigned char i = 0; i < 3; i++) {
        rec->order[o[i]] = i;
    }
    fn_80222DF0(ctx, rec, &rec->e[0], o[0], o[1], v[o[0]], v[o[1]]);
    fn_80222DF0(ctx, rec, &rec->e[1], o[1], o[2], v[o[1]], v[o[2]]);
    fn_80222DF0(ctx, rec, &rec->e[2], o[0], o[2], v[o[0]], v[o[2]]);
    rec->flags = (unsigned char)(rec->flags | ((rec->e[2].flags | (rec->e[0].flags | rec->e[1].flags)) & 4));
    long leftFirst;
    if (rec->e[0].start == rec->e[0].end) {
        leftFirst = *v[o[0]] < *v[o[1]];
    } else {
        leftFirst = rec->e[0].slope > rec->e[2].slope;
    }
    if (leftFirst != 0) {
        rec->flags |= 1;
    }
    if (FLD(long, ctx, 0xB8) != 0 && (rec->flags & 4) == 0) {
        rec->flags |= 0x20;
        return;
    }
    if ((rec->e[0].flags & 2) != 0) {
        fn_80222AA0(ctx, &rec->e[0], v[o[0]], v[o[1]], leftFirst);
    }
    if ((rec->e[1].flags & 2) != 0) {
        fn_80222AA0(ctx, &rec->e[1], v[o[1]], v[o[2]], leftFirst);
    }
    if ((rec->e[2].flags & 2) != 0) {
        fn_80222AA0(ctx, &rec->e[2], v[o[0]], v[o[2]], leftFirst == 0);
    }
    rec->flags |= 0x20;
}

// Builds the per-column ushort span list of an edge (count = end - start + 1 entries at edge+4).
// NONMATCHING: 99.8% logic verified; first loop counter register only (r19 vs r22)
extern "C" void fn_80222AA0(void* ctx, Edge_* e, const float* a, const float* b, long flag) {
    if (e->start != e->end) {
        unsigned short n = e->end - e->start;
        e->span = (unsigned short*)fn_800400DC(lbl_804A807C, (n + 1) * 2, 1);
        if (fn_80016250(e->slope) <= 1.0f) {
            float t = a[0];
            for (unsigned short i = 0; i < n; i++) {
                short c = fn_80222DCC(ctx, &t);
                e->span[i] = fn_80222D90(ctx, &c);
                t = t + e->slope;
            }
            short c = fn_80222DCC(ctx, b);
            e->span[n] = fn_80222D90(ctx, &c);
        } else {
            float y = a[1];
            short c0 = fn_80222DCC(ctx, a);
            unsigned short x = fn_80222D90(ctx, &c0);
            short c1 = fn_80222DCC(ctx, b);
            unsigned short x1 = fn_80222D90(ctx, &c1);
            long dx = x1 - x;
            unsigned short cnt = (unsigned short)fn_802AAD6C(dx) + 1;
            unsigned short written = 0;
            unsigned short prev = 0;
            int step;
            if (e->slope < 0.0f) {
                step = -1;
                flag = (flag == 0);
            } else {
                step = 1;
            }
            float sl = 0.0f;
            float fdx = dx;
            if (sl != fdx) {
                sl = fn_80016250((b[1] - a[1]) / fdx);
            }
            for (unsigned short k = 0; k < cnt && written <= n; k++, x = x + step) {
                unsigned short row = fn_80222DCC(ctx, &y);
                if (written == 0 || row != prev) {
                    prev = row;
                    e->span[written] = x;
                    written++;
                } else if (flag != 0) {
                    e->span[written - 1] = x;
                }
                y = y + sl;
            }
            if (flag != 0) {
                e->span[n] = x1;
                n--;
            }
            while (written <= n) {
                e->span[written++] = x1;
            }
        }
    }
}

// Clamps *p (signed short, negatives to 0) to the limit at ctx+0x6A.
// min written as (mx <= c ? mx : c): gives the target's "bgt; b" layout.
extern "C" unsigned short fn_80222D90(void* ctx, const short* p) {
    short v = *p;
    unsigned short mx = FLD(unsigned short, ctx, 0x6A);
    return (unsigned short)(mx <= (unsigned short)(v <= 0 ? 0 : v) ? mx : (unsigned short)(v <= 0 ? 0 : v));
}

// (int)(1.0 bias + *p) as an unsigned short (the stack round trip of the asm is the store/load pair).
extern "C" unsigned short fn_80222DCC(void* ctx, const float* p) {
    (void)ctx;
    register float v = 0.5f + *p;
    unsigned short out;
    register unsigned short* o = &out;
    asm {
        psq_st v, 0(o), 1, 3
    }
    return out;
}

// Sub-edge set-up for the edge pair (a, b) of rec: counts the vertices that lie within the tolerance of the
// pair, sets the flag 0x4 on the edge when the count is not 2, and fills start/end/slope when flag 0x2 is set.
// Locals declared up front in this order give the target registers.
extern "C" void fn_80222DF0(void* ctx, Face_* rec, Edge_* edge, unsigned char a, unsigned char b, const float* va, const float* vb) {
    Face_* R = (Face_*)fn_80220DD8(ctx, rec, a, b);
    int ok = 1;
    if (R != 0) {
        unsigned short* pb;
        unsigned short* pa;
        unsigned char n;
        unsigned char k;
        unsigned char cnt;
        MTH_tt_Vector2* A;
        MTH_tt_Vector2* B;
        unsigned short* idsR = R->ids;
        int deg = idsR[3] == idsR[4] || idsR[3] == idsR[5] || idsR[4] == idsR[5];
        if (deg == 0) {
            pa = &rec->ids[a];
            pb = &rec->ids[b];
            A = (MTH_tt_Vector2*)FLD(void*, FLD(void*, ctx, 0x178), 4) + pa[3];
            B = (MTH_tt_Vector2*)FLD(void*, FLD(void*, ctx, 0x178), 4) + pb[3];
            cnt = 0;
            for (k = 0, n = 0; k < 3; k++) {
                unsigned short id = idsR[k + 3];
                MTH_tt_Vector2* V = (MTH_tt_Vector2*)FLD(void*, FLD(void*, ctx, 0x178), 4) + id;
                if (id == pa[3] || id == pb[3] || fn_8022300C(V, A, 0.00001f) != 0 || fn_8022300C(V, B, 0.00001f) != 0) {
                    cnt++;
                    if (n < 2) {
                        n++;
                    }
                }
            }
            ok = (cnt == 2);
        }
    }
    if (ok == 0) {
        edge->flags |= 4;
    }
    if ((edge->flags & 2) != 0) {
        edge->start = fn_80222DCC(ctx, va + 1);
        edge->end = fn_80222DCC(ctx, vb + 1);
        float s;
        if (edge->end != edge->start) {
            s = (vb[0] - va[0]) / (float)(edge->end - edge->start);
        } else {
            s = 0.0f;
        }
        edge->slope = s;
    }
}

// Point-in-tolerance test: 1 when |a - b| is within eps on both axes.
extern "C" int fn_8022300C(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b, float eps) {
    int r = 0;
    MTH_tt_Vector2 d;
    register MTH_tt_Vector2* pd = &d;
    register const MTH_tt_Vector2* pa = a;
    register const MTH_tt_Vector2* pb = b;
    register float fb, fa;
    asm {
        psq_l fa, 0(pa), 0, 0
        psq_l fb, 0(pb), 0, 0
        ps_sub fa, fa, fb
        psq_st fa, 0(pd), 0, 0
    }
    long e = *(long*)&eps;
    if ((*(long*)&d.x & 0x7FFFFFFF) <= e) {
        if ((*(long*)&d.y & 0x7FFFFFFF) <= e) {
            r = 1;
        }
    }
    return r;
}

// Orders the three vertices by y ascending; out[0..2] = vertex indices in that order.
extern "C" void fn_8022305C(void* ctx, unsigned char* out, float** v) {
    if (v[0][1] < v[1][1]) {
        if (v[0][1] < v[2][1]) {
            out[0] = 0;
            if (v[1][1] < v[2][1]) {
                out[1] = 1;
                out[2] = 2;
            } else {
                out[1] = 2;
                out[2] = 1;
            }
        } else {
            out[0] = 2;
            out[1] = 0;
            out[2] = 1;
        }
    } else if (v[0][1] < v[2][1]) {
        out[0] = 1;
        out[1] = 0;
        out[2] = 2;
    } else {
        out[2] = 0;
        if (v[1][1] < v[2][1]) {
            out[0] = 1;
            out[1] = 2;
        } else {
            out[0] = 2;
            out[1] = 1;
        }
    }
}

// Probes the centroid of the face (its three vertices from the table at ctx+0x16C) in the left drawer's mask.
extern "C" int fn_8022315C(void* ctx, void* rec) {
    unsigned short* ids = (unsigned short*)FLD(void*, rec, 0x34);
    MTH_tt_Vector2** tbl = (MTH_tt_Vector2**)FLD(void*, ctx, 0x16C);
    MTH_tt_Vector2* p2 = tbl[ids[5]];
    MTH_tt_Vector2 s;
    MTH_Vec2Add(&s, tbl[ids[3]], tbl[ids[4]]);
    fn_80221D0C(&s, p2);
    {
        register MTH_tt_Vector2* ps = &s;
        register float k = 0.33333334f;
        register float t;
        asm {
            psq_l t, 0(ps), 0, 0
            ps_muls0 t, t, k
            psq_st t, 0(ps), 0, 0
        }
    }
    for (unsigned long i = 0; i < 4; i++) {
        if (((Drawer_*)((char*)ctx + 0xBC))->u8_GetTexMaskAlpha((unsigned short)s.x, (unsigned short)s.y) != 0) {
            return 1;
        }
    }
    return 0;
}

// Mask alpha of texel (x, y): 32-byte 4x4 blocks of the layer's view at +0x28, inverted when the layer flag is set.
unsigned char K3D_material_WiiBrush::Drawer::u8_GetTexMaskAlpha(const unsigned short& x, const unsigned short& y) const {
    int ix = x;
    int iy = y;
    char* layer = (char*)owner;
    unsigned char* bp = (unsigned char*)FLD(void*, layer, 0x2C) + ((ix >> 3) + (iy >> 2) * FLD(unsigned short, layer, 0x34)) * 32;
    int v = (bp + ((ix % 4) >> 1))[(iy % 4) * 2];
    if (FLD(unsigned long, layer, 0x40) != 0) v = 255 - v;
    return (unsigned char)v;
}

// Pushes the face's span into the drawer(s): two passes through the drawer virtuals.
extern "C" void fn_802232B4(void* ctx, void* rec) {
    unsigned short b = 0;
    unsigned short e = 0;
    if (FLD(long, ctx, 0xB8) != 0) {
        fn_8021E970(ctx, rec);
        return;
    }
    Drawer_* d = ((FLD(unsigned char, rec, 0) & 1) != 0) ? (Drawer_*)((char*)ctx + 0xBC) : (Drawer_*)((char*)ctx + 0xC8);
    if (FLD(unsigned short*, rec, 8) != 0) {
        short adj = (FLD(unsigned char, rec, 0x20) & 2) ? 0 : -1;
        unsigned short h = FLD(unsigned short, rec, 6) + adj;
        d->DrawTriangleFlat(FLD(unsigned short*, rec, 0x28), b, FLD(unsigned char, rec, 0x30) & 2, FLD(unsigned short*, rec, 8), e,
                            FLD(unsigned char, rec, 0x10) & 2, FLD(unsigned short, rec, 4), h, *(const float (*)[6])((char*)rec + 0x38));
        e = (adj == 0) ? 1 : 0;
    } else if ((FLD(unsigned char, rec, 0x10) & 2) == 0) {
        b = 1;
        e = 1;
    }
    if (FLD(unsigned short*, rec, 0x18) != 0) {
        unsigned short g = FLD(unsigned short, rec, 0x14) + e;
        d->DrawTriangleFlat(FLD(unsigned short*, rec, 0x28), b, FLD(unsigned char, rec, 0x30) & 2, FLD(unsigned short*, rec, 0x18), e,
                            FLD(unsigned char, rec, 0x20) & 2, g, FLD(unsigned short, rec, 0x16), *(const float (*)[6])((char*)rec + 0x38));
    }
}

// Hands the face's edges to the drawers: edge 1 and 2 to the first drawer, edge 3 to the other.
extern "C" void fn_80223428(void* ctx, Face_* rec) {
    Drawer_* d1;
    Drawer_* d2;
    if ((rec->flags & 1) != 0) {
        d1 = (Drawer_*)((char*)ctx + 0xBC);
        d2 = (Drawer_*)((char*)ctx + 0xC8);
    } else {
        d1 = (Drawer_*)((char*)ctx + 0xC8);
        d2 = (Drawer_*)((char*)ctx + 0xBC);
    }
    if ((rec->e[0].flags & 4) != 0) {
        if (rec->e[0].span != 0) {
            fn_80223568(d1, &rec->e[0]);
        } else if (rec->e[1].span != 0) {
            d1->vf0C(rec->e[2].span, rec->e[1].span, rec->e[2].start, lbl_8054D210);
        }
    }
    if ((rec->e[1].flags & 4) != 0) {
        if (rec->e[1].span != 0) {
            fn_80223568(d1, &rec->e[1]);
        } else if (rec->e[0].span != 0) {
            d1->vf0C(rec->e[2].span + (rec->e[2].end - rec->e[2].start), rec->e[0].span + (rec->e[0].end - rec->e[0].start),
                     rec->e[2].end, lbl_8054D212);
        }
    }
    if ((rec->e[2].flags & 4) != 0) {
        fn_80223568(d2, &rec->e[2]);
    }
}

// Copies the new texels of an edge span into the layer (one CopyTexel per texel pair).
extern "C" void fn_80223568(Drawer_* d, Edge_* e) {
    if (FLD(void*, d->owner, 0x5C) != 0) {
        unsigned short k = 0;
        for (unsigned short y = e->start; y < e->end; y++, k++) {
            unsigned short x0 = e->span[k] - d->mode;
            unsigned short x1 = x0 + d->mode;
            unsigned short x2 = x1 + d->mode;
            if (x1 <= FLD(unsigned short, d->owner, 0x0E)) {
                d->CopyTexel(x1, y, x0, y);
            }
            if (x2 <= FLD(unsigned short, d->owner, 0x0E)) {
                d->CopyTexel(x2, y, x0, y);
            }
        }
    } else {
        unsigned short k = 0;
        for (unsigned short y = e->start; y < e->end; y++, k++) {
            unsigned short x = d->mode + e->span[k];
            if (x <= FLD(unsigned short, d->owner, 0x0E) &&
                Drawer_::b_IsNewTexel((K3D_material_WiiBrush::DrawUtils*)d->owner, x, y) != 0) {
                d->CopyTexel(x, y, e->span[k], y);
            }
            x = e->span[k] + d->mode * 2;
            if (x <= FLD(unsigned short, d->owner, 0x0E) &&
                Drawer_::b_IsNewTexel((K3D_material_WiiBrush::DrawUtils*)d->owner, x, y) != 0) {
                d->CopyTexel(x, y, e->span[k], y);
            }
        }
    }
}

// Copies the AR and GB texel words of one texel pair from the source tile to the destination tile.
void K3D_material_WiiBrush::Drawer::CopyTexel(const unsigned short& a, const unsigned short& b, const unsigned short& c, const unsigned short& d) const {
    int ia = a;
    int ib = b;
    int ic = c;
    unsigned short blocks = FLD(unsigned short, owner, 0x0C);
    int id = d;
    unsigned long* dst = &((unsigned long*)FLD(void*, owner, 0x04) + ((ia >> 2) + (ib >> 2) * blocks) * 16 + ((ia % 4) >> 1))[(ib % 4) * 2];
    unsigned long* src = &((unsigned long*)FLD(void*, owner, 0x04) + ((ic >> 2) + (id >> 2) * blocks) * 16 + ((ic % 4) >> 1))[(id % 4) * 2];
    unsigned long sa = ia % 2 == 0;
    unsigned long sc = ic % 2 != 0;
    Copy(dst[0], sa, src[0], sc);
    Copy(dst[8], sa, src[8], sc);
}

// Masked merge of a packed word: dst = (dst & M[a]) | (src & M[b]); the 16-bit shifted form when a == b.
void K3D_material_WiiBrush::Drawer::Copy(unsigned long& dst, unsigned long a, const unsigned long& src, unsigned long b) const {
    if (a != b) {
        dst = (dst & (&lbl_8054FE88)[a]) | (src & (&lbl_8054FE88)[b]);
    } else if (a != 0) {
        dst = (dst & (&lbl_8054FE88)[a]) | ((src & (&lbl_8054FE88)[b]) << 16);
    } else {
        dst = (dst & (&lbl_8054FE88)[a]) | ((src & (&lbl_8054FE88)[b]) >> 16);
    }
}

// Bit-plane new-texel test: returns 1 (and sets the bit) when the texel was clear, else 0.
long K3D_material_WiiBrush::Drawer::b_IsNewTexel(DrawUtils* du, const unsigned short& x, const unsigned short& y) {
    char* layer = (char*)du;
    if (FLD(void*, layer, 0x5C) != 0) {
        return 1;
    }
    unsigned long bit = (unsigned long)x + (unsigned long)y * ((unsigned long)FLD(unsigned short, layer, 0x0E) + 1UL);
    unsigned char* bits = (unsigned char*)FLD(void*, layer, 0x54);
    unsigned char* pb = &bits[bit >> 3];
    unsigned char mask = (unsigned char)(1 << (bit & 7));
    if ((*pb & mask) != 0) {
        return 0;
    }
    *pb |= mask;
    return 1;
}

// Brush sub-object matrix: the 3x3 block from the ctx vectors at +0xD4..+0xE8 (via fn_80223A54) is inverted
// into the matrix at ctx+0x12C.
extern "C" void fn_802239AC(void* ctx) {
    struct C_ { char p0[0x20]; char* sub; char p24[0x6A - 0x24]; unsigned short w; unsigned short h; char p6E[0xD4 - 0x6E];
                float uv[6]; char pEC[0x12C - 0xEC]; MTH_tt_Matrix44 inv; };
    C_* c = (C_*)ctx;
    fn_80223A54(c, c->uv, c->sub + 8, &c->w, &c->h);
    MTH_tt_Matrix44 m;
    m.m[0][0] = c->uv[0];
    m.m[0][1] = c->uv[3];
    m.m[0][2] = 0.0f;
    m.m[1][0] = c->uv[1];
    m.m[1][1] = c->uv[4];
    m.m[1][2] = 0.0f;
    m.m[2][0] = c->uv[2];
    m.m[2][1] = c->uv[5];
    m.m[2][2] = 1.0f;
    m.m[0][3] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][3] = 0.0f;
    m.m[3][3] = 1.0f;
    MTH_Matrix44SetIdentity(&c->inv);
    MTH_Matrix44Invert33(&c->inv, &m);
}

// Reads the 4x4 UV matrix (fn_80239E18) and scales its columns 0 and 1 by the two ushort limits into the 6 floats of out.
extern "C" void fn_80223A54(void* ctx, void* out, void* src, const unsigned short* a, const unsigned short* b) {
    float t[16];
    fn_80239E18(ctx, t, src);
    float* o = (float*)out;
    o[0] = t[0];
    o[1] = t[4];
    o[2] = t[12];
    o[3] = t[1];
    o[4] = t[5];
    o[5] = t[13];
    o[0] *= *a;
    o[1] *= *a;
    o[2] *= *a;
    o[3] *= *b;
    o[4] *= *b;
    o[5] *= *b;
}

// Face transform from the three positions (mesh Vec3 array) and the accumulated vertex record; the result
// is written into arg1 (matrix) and arg4 (accumulator).
// NONMATCHING: 99.0% logic verified; register allocation only (uv r30/r31, first loop temps)
extern "C" void fn_80223B54(void* ctx, MTH_tt_Matrix44* m, void* rec, const MTH_tt_Vector3* w, MTH_tt_Vector2* uv) {
    MTH_tt_Vector3* P[3];
    MTH_tt_Vector3 n;
    MTH_tt_Vector3 sc;
    MTH_tt_Vector3 v;
    MTH_tt_Vector3 axis;
    MTH_tt_Vector2* U[3];
    MTH_tt_Vector3 c;
    for (unsigned char i = 0; i < 3; i++) {
        unsigned short* ids = (unsigned short*)FLD(void*, rec, 0x34) + i;
        P[i] = (MTH_tt_Vector3*)FLD(void*, FLD(void*, ctx, 0x44), 0x28) + ids[0];
        U[i] = (MTH_tt_Vector2*)FLD(void*, FLD(void*, ctx, 0x178), 4) + ids[3];
    }
    MTH_Matrix44SetIdentity(m);
    fn_8003BBF0(&n, P[0], P[1], P[2]);
    v.x = n.x;
    v.y = n.y;
    v.z = 0.0f;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    MTH_tt_Matrix44 R1;
    int isNull = 0;
    if ((*(long*)&v.x & 0x7FFFFFFF) == 0 && (*(long*)&v.y & 0x7FFFFFFF) == 0 && (*(long*)&v.z & 0x7FFFFFFF) == 0) {
        isNull = 1;
    }
    if (isNull == 0) {
        fn_80033584(&v, &v);
        v.y = (float)__fsel(1.0f - v.y, (float)__fsel(v.y - -1.0f, v.y, -1.0), 1.0);
        float a = (float)fn_802B8440(-v.y);
        if (v.x > 0.0f) {
            a = -a;
        }
        fn_800381D8(&R1, &axis, a);
    } else {
        MTH_Matrix44SetIdentity(&R1);
    }
    axis.z = 0.0f;
    axis.x = 1.0f;
    n.z = (float)__fsel(1.0f - n.z, (float)__fsel(n.z - -1.0f, n.z, -1.0), 1.0);
    MTH_tt_Matrix44 R2;
    fn_800381D8(&R2, &axis, -(float)fn_802B8440(n.z));
    MTH_Matrix33MulTr(m, &R1, (MTH_tt_Vector3*)&R1.m[3][0], &R2);
    fn_80015FD4(&sc, P[0], w->x);
    MTH_Vec3AddScaleEqual(&sc, P[1], w->y);
    MTH_Vec3AddScaleEqual(&sc, P[2], w->z);
    MTH_Matrix44Vertex3Transform(&c, m, &sc);
    MTH_tt_Vector2 tmp;
    {
        register MTH_tt_Vector2* d = uv;
        register const MTH_tt_Vector2* s = U[0];
        register float k = w->x;
        register float t;
        asm {
            psq_l t, 0(s), 0, 0
            ps_muls0 t, t, k
            psq_st t, 0(d), 0, 0
        }
    }
    {
        register MTH_tt_Vector2* d = &tmp;
        register const MTH_tt_Vector2* s = U[1];
        register float k = w->y;
        register float t;
        asm {
            psq_l t, 0(s), 0, 0
            ps_muls0 t, t, k
            psq_st t, 0(d), 0, 0
        }
    }
    uv->x += tmp.x;
    uv->y += tmp.y;
    {
        register MTH_tt_Vector2* d = &tmp;
        register const MTH_tt_Vector2* s = U[2];
        register float k = w->z;
        register float t;
        asm {
            psq_l t, 0(s), 0, 0
            ps_muls0 t, t, k
            psq_st t, 0(d), 0, 0
        }
    }
    uv->x += tmp.x;
    uv->y += tmp.y;
    m->m[3][0] = uv->x - c.x;
    m->m[3][1] = uv->y - c.y;
    m->m[3][2] = 1.0f - c.z;
    for (unsigned char j = 0; j < 3; j++) {
        MTH_tt_Vector3 t;
        MTH_Matrix44Vertex3Transform(&t, m, P[j]);
        unsigned short* id = (unsigned short*)((char*)rec + 0x58) + j;
        ((MTH_tt_Vector2*)FLD(void*, ctx, 0x170))[*id].x = t.x;
        ((MTH_tt_Vector2*)FLD(void*, ctx, 0x170))[*id].y = t.y;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)((char*)FLD(void*, ctx, 0x174) + *id * 0x24), &sc);
    }
}
