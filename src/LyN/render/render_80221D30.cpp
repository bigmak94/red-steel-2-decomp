// K3D_material_WiiBrush span/texel helpers (packet D0152), 0x80221D30-0x80223EBC.
// Layer views and the K3D_material_WiiBrush layout follow src/LyN/render/render_8021EFB0.cpp.
// Face record "rec" (0x60+ bytes): +0x00 flag byte (0x1 left/right, 0x4 span, 0x8 skip, 0x20 done),
// +0x01..+0x03 sorted vertex order, +0x04/+0x14/+0x24 edge sub-records (0x10 bytes: +0 start, +2 end,
// +4 span pointer, +8 float slope, +0xC flags), +0x08 count, +0x18 count, +0x34 pointer to the vertex id table
// (ushort ids at +0x6, +0x8, +0xA), +0x58 ushort vertex ids into the vertex table at ctx+0x174.
// Ctx: +0x20 brush sub-object, +0x44 mesh (+0x28 Vec3 array), +0x48 mesh index, +0x6A/+0x6C ushort limits,
// +0xB8 flag (1 = no drawers), +0xBC / +0xC8 the two span drawers, +0x16C Vec2* table, +0x170 Vec2 array,
// +0x174 0x24-byte vertex records, +0x178 index link table (+0x4 Vec2 base, +0x8 u32 links).
#include "LyN/lyn.h"

#define FLD(T, p, o) (*(T*)((char*)(p) + (o)))

struct MTH_tt_Vector2 { float x, y; };

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern float lbl_8054F060;                       // 0.0f
extern float lbl_8054F068;                       // f64 bias for the ushort conversion
extern float lbl_8054F078;                       // 1.0f
extern float lbl_8054F0DC;                       // rounding bias for fn_80222DCC
extern float lbl_8054F19C;                       // 1/3 (centroid)
extern float lbl_8054FE20;                       // tolerance for fn_8022300C
extern unsigned char lbl_8054FE24[3];            // edge index table
extern unsigned long lbl_8054FE88;               // bit masks for Copy (32 entries)
extern char lbl_8054D210[];
extern char lbl_8054D212[];

extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long zero);
extern "C" float fn_80032FAC(float f);           // sqrt
extern "C" float fn_80016250(float f);           // fabs
extern "C" long fn_802AAD6C(long a, long b);     // integer helper (span count)
extern "C" void fn_8003BBF0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, float s);
extern "C" void fn_8021E970();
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
extern "C" void fn_8022305C(unsigned char* out, float* const* v);
extern "C" int fn_8022315C(void* ctx, void* rec);
extern "C" void fn_80222548(void* ctx, void* rec);
extern "C" void fn_8022271C(void* ctx, void* rec);
extern "C" void fn_80222AA0(void* ctx, void* rec, const float* a, const float* b, long flag);
extern "C" void fn_80222DF0(void* ctx, void* rec, void* edge, unsigned char a, unsigned char b, const float* va, const float* vb);
extern "C" void fn_802232B4(void* ctx, void* rec);
extern "C" void fn_80223568(void* drawer, void* rec);
extern "C" void fn_80222180(void* ctx, void* list, void* tri, const MTH_tt_Vector2* P);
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
        virtual void vf0C(void* a, void* b, void* c, void* d, void* e);
        virtual void vf10(void* a, unsigned short* b, long c, long d, unsigned short* e, long f, void* g);
        unsigned char u8_GetTexMaskAlpha(const unsigned short& x, const unsigned short& y) const;
        void CopyTexel(const unsigned short& a, const unsigned short& b, const unsigned short& c, const unsigned short& d) const;
        void Copy(unsigned long& dst, unsigned long a, const unsigned long& src, unsigned long b) const;
        static long b_IsNewTexel(DrawUtils* du, const unsigned short& x, const unsigned short& y);
        void* owner;                               // +0x04 (K3D_Layer*)
        short mode;                                // +0x08
    };
};

typedef K3D_material_WiiBrush::Drawer Drawer_;

// Shared body of one edge (fn_80221E84 / fn_80222180), inlined in both by the original compiler: clear the skip
// flag, queue the edge, find its sub-edge.
#define SPAN_EDGE_BODY(ctx, list, tri, P, r27, rec, kk) {                                      FLD(unsigned char, rec, 0) = (unsigned char)(FLD(unsigned char, rec, 0) & ~8);          void* hold_ = (rec);                                                                     fn_80025230((char*)(list) + 0x14, &hold_);                                               fn_80220A10(ctx, rec, tri);                                                              fn_80220C4C(ctx, list, rec);                                                             fn_80220940(ctx, (char*)FLD(void*, rec, 0x34) + 6);                                      unsigned short* tbl_ = (unsigned short*)FLD(void*, tri, 0x34);                          unsigned char r_ = fn_80221580(ctx, rec, tbl_[r27], tbl_[kk]);                           void* rec2_ = (char*)(rec) + r_ * 2;                                                     unsigned short idx2_ = FLD(unsigned short, rec2_, 0x58);                                 char* verts_ = (char*)FLD(void*, ctx, 0x174);                                            if (FLD(long, verts_ + idx2_ * 0x24, 0x20) == 0) {                                           MTH_tt_Vector2* vtx_ = (MTH_tt_Vector2*)FLD(void*, ctx, 0x170);                          unsigned short a_ = FLD(unsigned short, tri, 0x58 + (r27) * 2);                          unsigned short b_ = FLD(unsigned short, tri, 0x58 + (kk) * 2);                           MTH_tt_Vector2 q_;                                                                       float d1_ = fn_80221D30(P, &vtx_[a_], &vtx_[b_], &q_);                                   float d2_ = fn_80221E14(P, &q_, &vtx_[a_], &vtx_[b_]);                                   fn_80220FB8(ctx, list, idx2_);                                                           fn_802220E8(list, idx2_, d1_, d2_);                                                  }                                                                                    }

// Closest point on segment B..C to P: out = that point; returns the squared distance from out to P.
// NONMATCHING: 94.3% logic checked against the asm; not byte-exact (fmatch check)
extern "C" float fn_80221D30(const MTH_tt_Vector2* P, const MTH_tt_Vector2* B, const MTH_tt_Vector2* C, MTH_tt_Vector2* out) {
    MTH_tt_Vector2 v1, v2;
    register MTH_tt_Vector2* p1 = &v1;
    register MTH_tt_Vector2* p2 = &v2;
    register const MTH_tt_Vector2* pP = P;
    register const MTH_tt_Vector2* pB = B;
    register const MTH_tt_Vector2* pC = C;
    asm {
        psq_l f1, 0(pC), 0, 0
        psq_l f0, 0(pB), 0, 0
        psq_l f2, 0(pP), 0, 0
        ps_sub f1, f1, f0
        ps_sub f2, f2, f0
        psq_st f1, 0(p1), 0, 0
        psq_st f2, 0(p2), 0, 0
    }
    float len = fn_80221908(&v1);
    float t = MTH_f32_Vec2DotProduct(&v1, &v2) / len;
    if (t < lbl_8054F060) {
        t = lbl_8054F060;
    } else if (t > lbl_8054F078) {
        t = lbl_8054F078;
    }
    register float tt = t;
    asm {
        psq_l f0, 0(p1), 0, 0
        ps_muls0 f0, f0, tt
        psq_st f0, 0(p1), 0, 0
    }
    MTH_Vec2Add(out, &v1, B);
    register MTH_tt_Vector2* po = out;
    asm {
        psq_l f1, 0(po), 0, 0
        psq_l f0, 0(pP), 0, 0
        ps_sub f1, f1, f0
        psq_st f1, 0(po), 0, 0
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
// NONMATCHING: 65.7% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_80221E84(void* ctx, void* list, void* tri, const MTH_tt_Vector2* P) {
    unsigned short* ids = (unsigned short*)((char*)tri + 0x58);
    for (unsigned long k = 0; k < 3; k++) {
        unsigned short v = ids[k];
        char* rec = (char*)FLD(void*, ctx, 0x174) + v * 0x24;
        FLD(long, rec, 0x20) = 1;
        MTH_tt_Vector2* vp = (MTH_tt_Vector2*)((char*)FLD(void*, ctx, 0x170) + v * 8);
        float dx = vp->x - P->x;
        float dy = vp->y - P->y;
        float d2 = dx * dx + dy * dy;
        float w;
        if (d2 > lbl_8054F060) {
            w = d2 * fn_80032FAC(d2);
        } else {
            w = lbl_8054F060;
        }
        FLD(float, rec, 0x18) = w;
        fn_80220EC4(ctx, v);
    }
    for (unsigned char r27 = 0; r27 < 3; r27++) {
        unsigned char kk = lbl_8054FE24[r27];
        void* rec = fn_80220DD8(ctx, tri, r27, kk);
        if (rec != 0) {
            SPAN_EDGE_BODY(ctx, list, tri, P, r27, rec, kk)
        }
    }
    FLD(unsigned char, tri, 0) = (unsigned char)(FLD(unsigned char, tri, 0) & ~8);
}

// Keeps the per-index minimum: arrays at +0x3C (distance) and +0x40 (|e|).
// NONMATCHING: 91.7% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_802220E8(void* s, unsigned short idx, float d, float e) {
    float ae = fn_80016250(e);
    float* a1 = (float*)FLD(void*, s, 0x3C);
    float* a2 = (float*)FLD(void*, s, 0x40);
    if (d < a1[idx]) {
        a1[idx] = d;
        a2[idx] = ae;
    } else if (d == a1[idx] && ae < a2[idx]) {
        a2[idx] = ae;
    }
}

// Same as fn_80221E84 for the edges flagged 0x8 (no vertex pass).
// NONMATCHING: 76.2% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_80222180(void* ctx, void* list, void* tri, const MTH_tt_Vector2* P) {
    for (unsigned char r27 = 0; r27 < 3; r27++) {
        unsigned char kk = lbl_8054FE24[r27];
        void* rec = fn_80220DD8(ctx, tri, r27, kk);
        if (rec != 0 && (FLD(unsigned char, rec, 0) & 8) != 0) {
            SPAN_EDGE_BODY(ctx, list, tri, P, r27, rec, kk)
        }
    }
}

// Walks the face list of vertex idx (link table ctx+0x178 +8: high half = next, low half = face id), two passes.
// NONMATCHING: 86.4% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_80222330(void* ctx, void* list, unsigned short idx, const MTH_tt_Vector2* P) {
    unsigned long* tab = (unsigned long*)FLD(void*, FLD(void*, ctx, 0x178), 8);
    unsigned long start = FLD(unsigned short, (char*)FLD(void*, ctx, 0x174) + idx * 0x24, 0x1C);
    unsigned long node = start;
    unsigned long item = tab[node] & 0xFFFF;
    while (item != 0xFFFF) {
        long it = (long)item;
        void* rec = fn_80220BF4(ctx, &it);
        unsigned char k = fn_80220A8C(ctx, rec, idx);
        if ((FLD(unsigned char, rec, 0) & 8) == 0 && idx == FLD(unsigned short, rec, 0x58 + k * 2)) {
            fn_80222548(ctx, rec);
            fn_8022271C(ctx, rec);
            if (FLD(unsigned short, rec, 0x24) != FLD(unsigned short, rec, 0x26)) {
                fn_802232B4(ctx, rec);
                if (FLD(long, ctx, 0xB8) == 0 && (FLD(unsigned char, rec, 0) & 4) != 0) {
                    void* h = rec;
                    fn_80025230(list, &h);
                }
            }
        }
        unsigned long nxt = (tab[node] & 0xFFFF0000UL) >> 16;
        if (nxt == 0xFFFF) {
            break;
        }
        node = nxt;
        item = tab[node] & 0xFFFF;
    }
    node = start;
    item = tab[node] & 0xFFFF;
    while (item != 0xFFFF) {
        long it = (long)item;
        void* rec = fn_80220BF4(ctx, &it);
        unsigned char k = fn_80220A8C(ctx, rec, idx);
        if ((FLD(unsigned char, rec, 0) & 8) == 0 && (FLD(unsigned char, rec, 0) & 0x20) != 0 &&
            idx == FLD(unsigned short, rec, 0x58 + k * 2) && fn_8022315C(ctx, rec) != 0) {
            fn_80222180(ctx, list, rec, P);
        }
        unsigned long nxt = (tab[node] & 0xFFFF0000UL) >> 16;
        if (nxt == 0xFFFF) {
            break;
        }
        node = nxt;
        item = tab[node] & 0xFFFF;
    }
}

// Face transform: M = [P0 P1 P2 O] (O = centroid-like point of the three positions), inverted, times the UV
// matrix, handed to fn_80223FB8.
// NONMATCHING: 75.7% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_80222548(void* ctx, void* rec) {
    MTH_tt_Vector3* P[3];
    MTH_tt_Vector2* U[3];
    MTH_tt_Vector3* base = (MTH_tt_Vector3*)FLD(void*, FLD(void*, ctx, 0x44), 0x28);
    for (int i = 0; i < 3; i++) {
        P[i] = base + ((unsigned short*)FLD(void*, rec, 0x34))[i];
        U[i] = (MTH_tt_Vector2*)((char*)FLD(void*, ctx, 0x170) + FLD(unsigned short, rec, 0x58 + i * 2) * 8);
    }
    MTH_tt_Vector3 O;
    fn_8003BBF0(&O, P[0], P[1], P[2]);
    MTH_Vec3AddEqual(&O, P[0]);
    MTH_tt_Matrix44 M, Inv, B, R;
    float* m = &M.m[0][0];
    m[0] = P[0]->x; m[1] = P[0]->y; m[2] = P[0]->z; m[3] = lbl_8054F078;
    m[4] = P[1]->x; m[5] = P[1]->y; m[6] = P[1]->z; m[7] = lbl_8054F078;
    m[8] = P[2]->x; m[9] = P[2]->y; m[10] = P[2]->z; m[11] = lbl_8054F078;
    m[12] = O.x; m[13] = O.y; m[14] = O.z; m[15] = lbl_8054F078;
    MTH_Matrix44InvertReal(&Inv, &M);
    float* b = &B.m[0][0];
    b[0] = U[0]->x; b[1] = U[0]->y; b[2] = lbl_8054F078; b[3] = lbl_8054F078;
    b[4] = U[1]->x; b[5] = U[1]->y; b[6] = lbl_8054F078; b[7] = lbl_8054F078;
    b[8] = U[2]->x; b[9] = U[2]->y; b[10] = lbl_8054F078; b[11] = lbl_8054F078;
    b[12] = U[0]->x; b[13] = lbl_8054F078 + U[0]->y; b[14] = lbl_8054F060; b[15] = lbl_8054F078;
    MTH_Matrix44RealMul(&R, &Inv, &B);
    fn_80223FB8(ctx, rec, FLD(unsigned long, ctx, 0x48), &R);
}

// Span limits of the face from its three vertices, sorted by y (fn_8022305C); fills the three edge records.
// NONMATCHING: 78.6% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_8022271C(void* ctx, void* rec) {
    float* v[3];
    unsigned long* t16c = (unsigned long*)FLD(void*, ctx, 0x16C);
    unsigned short* ids = (unsigned short*)((char*)FLD(void*, rec, 0x34) + 6);
    v[0] = (float*)t16c[ids[0]];
    v[1] = (float*)t16c[ids[1]];
    v[2] = (float*)t16c[ids[2]];
    unsigned char o[3];
    fn_8022305C(o, v);
    if (FLD(long, ctx, 0xB8) != 0) {
        for (int i = 0; i < 3; i++) {
            FLD(unsigned char, rec, 1 + i) = o[i];
        }
        fn_80222DF0(ctx, rec, (char*)rec + 4, o[0], o[1], v[o[0]], v[o[1]]);
        fn_80222DF0(ctx, rec, (char*)rec + 0x14, o[1], o[2], v[o[1]], v[o[2]]);
        fn_80222DF0(ctx, rec, (char*)rec + 0x24, o[0], o[2], v[o[0]], v[o[2]]);
        unsigned char f = FLD(unsigned char, rec, 0);
        f = (unsigned char)((f | ((FLD(unsigned char, rec, 0x30) | (FLD(unsigned char, rec, 0x10) | FLD(unsigned char, rec, 0x20))) & 4)) | 0x20);
        FLD(unsigned char, rec, 0) = f;
        return;
    }
    for (int i = 0; i < 3; i++) {
        FLD(unsigned char, rec, 1 + o[i]) = (unsigned char)i;
    }
    fn_80222DF0(ctx, rec, (char*)rec + 4, o[0], o[1], v[o[0]], v[o[1]]);
    fn_80222DF0(ctx, rec, (char*)rec + 0x14, o[1], o[2], v[o[1]], v[o[2]]);
    fn_80222DF0(ctx, rec, (char*)rec + 0x24, o[0], o[2], v[o[0]], v[o[2]]);
    FLD(unsigned char, rec, 0) = (unsigned char)(FLD(unsigned char, rec, 0) |
        ((FLD(unsigned char, rec, 0x30) | (FLD(unsigned char, rec, 0x10) | FLD(unsigned char, rec, 0x20))) & 4));
    long leftFirst;
    if (FLD(unsigned short, rec, 4) == FLD(unsigned short, rec, 6)) {
        leftFirst = *v[o[0]] < *v[o[1]];
    } else {
        leftFirst = FLD(long, rec, 0xC) > FLD(long, rec, 0x2C);
    }
    if (leftFirst != 0) {
        FLD(unsigned char, rec, 0) = (unsigned char)(FLD(unsigned char, rec, 0) | 1);
    }
    if ((FLD(unsigned char, rec, 0x10) & 2) != 0) {
        fn_80222AA0(ctx, (char*)rec + 4, v[o[0]], v[o[1]], leftFirst);
    }
    if ((FLD(unsigned char, rec, 0x20) & 2) != 0) {
        fn_80222AA0(ctx, (char*)rec + 0x14, v[o[1]], v[o[2]], leftFirst);
    }
    if ((FLD(unsigned char, rec, 0x30) & 2) != 0) {
        fn_80222AA0(ctx, (char*)rec + 0x24, v[o[0]], v[o[2]], leftFirst == 0);
    }
    FLD(unsigned char, rec, 0) = (unsigned char)(FLD(unsigned char, rec, 0) | 0x20);
}

// Builds the per-column ushort span list of an edge (count = end - start + 1 entries at edge+4).
// NONMATCHING: 73.5% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_80222AA0(void* ctx, void* rec, const float* a, const float* b, long flag) {
    unsigned short start = FLD(unsigned short, rec, 0);
    unsigned short end = FLD(unsigned short, rec, 2);
    long dirFlag = flag;
    if (start != end) {
        unsigned short n = (unsigned short)(end - start);
        unsigned short* out = (unsigned short*)fn_800400DC(lbl_804A807C, (n + 1) * 2, 1);
        FLD(void*, rec, 4) = out;
        if (fn_80016250(FLD(float, rec, 8)) == lbl_8054F078) {
            unsigned short i = 0;
            float t = a[0];
            while (i < n) {
                out[i] = fn_80222DCC(ctx, &t);
                t = t + FLD(float, rec, 8);
                i++;
            }
            out[n] = fn_80222DCC(ctx, b);
        }
        float yA = a[1];
        unsigned short xa = fn_80222DCC(ctx, a);
        unsigned short x0 = fn_80222D90(ctx, (const short*)&xa);
        unsigned short xb = fn_80222DCC(ctx, b);
        unsigned short x1 = fn_80222D90(ctx, (const short*)&xb);
        long dx = (long)x1 - (long)x0;
        long cnt = fn_802AAD6C(dx, x0) + 1;
        unsigned short cur = 0;
        unsigned short prev = 0;
        int step;
        if (FLD(float, rec, 8) < lbl_8054F060) {
            step = -1;
            dirFlag = (dirFlag == 0);
        } else {
            step = 1;
        }
        float slope = lbl_8054F060;
        if (lbl_8054F060 != (float)dx) {
            slope = (b[1] - a[1]) / (float)dx;
        }
        unsigned short k = 0;
        unsigned short x = x0;
        unsigned short written = 0;
        while (k < cnt && written <= n) {
            unsigned short row = fn_80222DCC(ctx, &yA);
            cur = row;
            if (written == 0 || cur != prev) {
                prev = cur;
                out[written] = x;
                written++;
            } else if (dirFlag != 0) {
                out[written - 1] = x;
            }
            k++;
            x = (unsigned short)((int)x + step);
            yA = yA + slope;
        }
        if (dirFlag != 0) {
            out[n] = x1;
            n = (unsigned short)(n - 1);
        }
        long ctr = (long)(n + 1) - written;
        if (written <= n) {
            do {
                out[written] = x1;
                written++;
                ctr--;
            } while (ctr != 0);
        }
    }
}

// (int)(1.0 bias + *p) as an unsigned short (the stack round trip of the asm is the store/load pair).
extern "C" unsigned short fn_80222DCC(void* ctx, const float* p) {
    (void)ctx;
    register float v = lbl_8054F0DC + *p;
    unsigned short out;
    register unsigned short* o = &out;
    asm {
        psq_st v, 0(o), 1, 3
    }
    return out;
}

// Clamps *p (signed short, negatives to 0) to the limit at ctx+0x6A.
// NONMATCHING: 92.7% logic checked against the asm; not byte-exact (fmatch check)
extern "C" unsigned short fn_80222D90(void* ctx, const short* p) {
    short v = *p;
    unsigned short mx = FLD(unsigned short, ctx, 0x6A);
    unsigned short r = mx;
    if (mx > (unsigned short)(v <= 0 ? 0 : v)) {
        r = (unsigned short)(v <= 0 ? 0 : v);
    }
    return (unsigned short)r;
}

// Sub-edge set-up for the edge pair (a, b) of rec: counts the vertices that lie within the tolerance of the
// pair, sets the flag 0x4 on the edge when the count is not 2, and fills start/end/slope when flag 0x2 is set.
// NONMATCHING: 72.9% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_80222DF0(void* ctx, void* rec, void* edge, unsigned char a, unsigned char b, const float* va, const float* vb) {
    int r7 = 1;
    void* R = fn_80220DD8(ctx, rec, a, b);
    if (R != 0) {
        unsigned short* tbR = (unsigned short*)((char*)FLD(void*, R, 0x34) + 6);
        int r4v = 1;
        if (tbR[0] != tbR[1] && tbR[0] != tbR[2]) {
            r4v = 0;
        }
        int r3v = 1;
        if (r4v == 0 && tbR[1] != tbR[2]) {
            r3v = 0;
        }
        if (r3v == 0) {
            unsigned short* tb = (unsigned short*)((char*)FLD(void*, rec, 0x34));
            unsigned short tA = FLD(unsigned short, tb, a * 2 + 6);
            unsigned short tB = FLD(unsigned short, tb, b * 2 + 6);
            MTH_tt_Vector2* base = (MTH_tt_Vector2*)FLD(void*, FLD(void*, ctx, 0x178), 4);
            MTH_tt_Vector2* A = base + tA;
            MTH_tt_Vector2* B = base + tB;
            unsigned long cnt = 0;
            for (int k = 0; k < 3; k++) {
                unsigned short Ik = tbR[k];
                MTH_tt_Vector2* V = base + Ik;
                if (Ik == tA || Ik == tB) {
                    cnt++;
                } else if (fn_8022300C(V, A, lbl_8054FE20) != 0) {
                    cnt++;
                } else if (fn_8022300C(V, B, lbl_8054FE20) != 0) {
                    cnt++;
                }
            }
            r7 = (cnt == 2);
        }
    }
    if (r7 == 0) {
        FLD(unsigned char, edge, 0x0C) = (unsigned char)(FLD(unsigned char, edge, 0x0C) | 4);
    }
    if ((FLD(unsigned char, edge, 0x0C) & 2) != 0) {
        unsigned short u0 = fn_80222DCC(ctx, va + 1);
        FLD(unsigned short, edge, 0) = u0;
        unsigned short u2 = fn_80222DCC(ctx, vb + 1);
        FLD(unsigned short, edge, 2) = u2;
        if (u0 == u2) {
            FLD(float, edge, 8) = lbl_8054F060;
        } else {
            FLD(float, edge, 8) = (vb[0] - va[0]) / (float)((long)u2 - (long)u0);
        }
    }
}

// Point-in-tolerance test: 1 when |a - b| is within eps on both axes.
// NONMATCHING: 42.5% logic checked against the asm; not byte-exact (fmatch check)
extern "C" int fn_8022300C(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b, float eps) {
    int r = 0;
    MTH_tt_Vector2 d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    long e = *(long*)&eps;
    if ((*(long*)&d.x & 0x7FFFFFFF) <= e) {
        if ((*(long*)&d.y & 0x7FFFFFFF) <= e) {
            r = 1;
        }
    }
    return r;
}

// Orders the three vertices by y ascending; out[0..2] = vertex indices in that order.
// NONMATCHING: 68.6% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_8022305C(unsigned char* out, float* const* v) {
    float y0 = v[0][1];
    float y1 = v[1][1];
    float y2 = v[2][1];
    if (y0 < y1) {
        if (y0 < y2) {
            out[0] = 0;
            if (y1 < y2) {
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
    } else {
        if (y0 < y2) {
            out[0] = 1;
            out[1] = 0;
            out[2] = 2;
        } else {
            out[2] = 0;
            if (y1 < y2) {
                out[0] = 1;
                out[1] = 2;
            } else {
                out[0] = 2;
                out[1] = 1;
            }
        }
    }
}

// Probes the centroid of the face (its three vertices from the table at ctx+0x16C) in the left drawer's mask.
// NONMATCHING: 70.3% logic checked against the asm; not byte-exact (fmatch check)
extern "C" int fn_8022315C(void* ctx, void* rec) {
    unsigned short* ids = (unsigned short*)FLD(void*, rec, 0x34);
    MTH_tt_Vector2** tbl = (MTH_tt_Vector2**)FLD(void*, ctx, 0x16C);
    MTH_tt_Vector2* p0 = tbl[ids[3]];
    MTH_tt_Vector2* p1 = tbl[ids[4]];
    MTH_tt_Vector2* p2 = tbl[ids[5]];
    MTH_tt_Vector2 s;
    MTH_Vec2Add(&s, p0, p1);
    fn_80221D0C(&s, p2);
    s.x = s.x * lbl_8054F19C;
    s.y = s.y * lbl_8054F19C;
    Drawer_* drawer = (Drawer_*)((char*)ctx + 0xBC);
    unsigned short x = (unsigned short)(int)s.x;
    unsigned short y = (unsigned short)(int)s.y;
    for (int i = 0; i < 4; i++) {
        if (drawer->u8_GetTexMaskAlpha(x, y) != 0) {
            return 1;
        }
    }
    return 0;
}

// Mask alpha of texel (x, y): 32-byte 4x4 blocks of the layer's view at +0x28, inverted when the layer flag is set.
// NONMATCHING: 48.1% logic checked against the asm; not byte-exact (fmatch check)
unsigned char K3D_material_WiiBrush::Drawer::u8_GetTexMaskAlpha(const unsigned short& x, const unsigned short& y) const {
    char* layer = (char*)owner;
    unsigned long inv = FLD(unsigned long, layer, 0x40);
    unsigned short blocks = FLD(unsigned short, layer, 0x34);
    unsigned char* data = (unsigned char*)FLD(void*, layer, 0x2C);
    int bi = (x >> 3) + (y >> 2) * blocks;
    unsigned char* bp = data + bi * 32;
    int idx = ((x % 4) >> 1) + (y % 4) * 2;
    int v = bp[idx];
    if (inv != 0) {
        v = 255 - v;
    }
    return (unsigned char)v;
}

// Pushes the face's span into the drawer(s): two passes through the drawer virtuals.
// NONMATCHING: 62.5% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_802232B4(void* ctx, void* rec) {
    if (FLD(long, ctx, 0xB8) != 0) {
        fn_8021E970();
        return;
    }
    void* drawer = ((FLD(unsigned char, rec, 0) & 1) != 0) ? (char*)ctx + 0xBC : (char*)ctx + 0xC8;
    unsigned short sp14 = 0;
    unsigned short sp16 = 0;
    unsigned short var6 = 0;
    if (FLD(long, rec, 8) != 0) {
        long t9 = -((FLD(unsigned char, rec, 0x20) & 2) == 0);
        var6 = (unsigned short)(t9 == 0);
        sp14 = var6;
        ((Drawer_*)drawer)->vf10(FLD(void*, rec, 0x28), &sp16, FLD(unsigned char, rec, 0x30) & 2,
                                 FLD(long, rec, 8), &sp14, FLD(unsigned char, rec, 0x10) & 2, (char*)rec + 4);
        var6 = (unsigned short)(t9 == 0);
        sp14 = var6;
    } else if ((FLD(unsigned char, rec, 0x10) & 2) == 0) {
        var6 = 1;
        sp16 = 1;
        sp14 = 1;
    }
    if (FLD(long, rec, 0x18) != 0) {
        unsigned short sp10 = (unsigned short)(FLD(unsigned short, rec, 0x14) + var6);
        ((Drawer_*)drawer)->vf10(FLD(void*, rec, 0x28), &sp16, FLD(unsigned char, rec, 0x30) & 2,
                                 FLD(long, rec, 0x18), &sp14, FLD(unsigned char, rec, 0x20) & 2, &sp10);
    }
}

// Hands the face's edges to the drawers: edge 1 and 2 to the first drawer, edge 3 to the other.
// NONMATCHING: 81.7% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_80223428(void* ctx, void* rec) {
    void* d1 = ((FLD(unsigned char, rec, 0) & 1) != 0) ? (char*)ctx + 0xBC : (char*)ctx + 0xC8;
    void* d2 = ((FLD(unsigned char, rec, 0) & 1) != 0) ? (char*)ctx + 0xC8 : (char*)ctx + 0xBC;
    if ((FLD(unsigned char, rec, 0x10) & 4) != 0) {
        if (FLD(long, rec, 8) != 0) {
            fn_80223568(d1, (char*)rec + 4);
        } else if (FLD(long, rec, 0x18) != 0) {
            ((Drawer_*)d1)->vf0C(FLD(void*, rec, 0x28), (char*)rec + 0x24, lbl_8054D210, 0, 0);
        }
    }
    if ((FLD(unsigned char, rec, 0x20) & 4) != 0) {
        if (FLD(long, rec, 0x18) != 0) {
            fn_80223568(d1, (char*)rec + 0x14);
        } else if (FLD(long, rec, 8) != 0) {
            char* base = (char*)FLD(void*, rec, 0x28);
            char* ptr2 = (char*)FLD(void*, rec, 8);
            ((Drawer_*)d1)->vf0C(base + (FLD(unsigned short, rec, 0x26) - FLD(unsigned short, rec, 0x24)) * 2,
                                 ptr2 + (FLD(unsigned short, rec, 6) - FLD(unsigned short, rec, 4)) * 2,
                                 (char*)rec + 0x26, lbl_8054D212, base);
        }
    }
    if ((FLD(unsigned char, rec, 0x30) & 4) != 0) {
        fn_80223568(d2, (char*)rec + 0x24);
    }
}

// Copies the new texels of an edge span into the layer (one CopyTexel per texel pair).
// NONMATCHING: 72.2% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_80223568(void* drawer, void* rec) {
    Drawer_* d = (Drawer_*)drawer;
    char* L = (char*)d->owner;
    unsigned short* tbl = (unsigned short*)FLD(void*, rec, 4);
    unsigned short w1 = FLD(unsigned short, L, 0x0E);
    if (FLD(void*, L, 0x5C) != 0) {
        unsigned short i = FLD(unsigned short, rec, 0);
        unsigned long k = 0;
        while (i < FLD(unsigned short, rec, 2)) {
            unsigned short e0 = (unsigned short)(tbl[k] - d->mode);
            unsigned short e1 = tbl[k];
            unsigned short e2 = (unsigned short)(tbl[k] + d->mode);
            if (e1 <= w1) {
                d->CopyTexel(e1, i, e0, i);
            }
            if (e2 <= w1) {
                d->CopyTexel(e2, i, e0, i);
            }
            k++;
            i++;
        }
    }
    unsigned short j = FLD(unsigned short, rec, 0);
    unsigned long m = 0;
    while (j < FLD(unsigned short, rec, 2)) {
        unsigned short p8 = (unsigned short)(d->mode + tbl[m]);
        if (p8 <= w1 && d->b_IsNewTexel((K3D_material_WiiBrush::DrawUtils*)L, p8, j) != 0) {
            d->CopyTexel(p8, j, tbl[m], j);
        }
        unsigned short q8 = (unsigned short)(tbl[m] + d->mode * 2);
        if (q8 <= w1 && d->b_IsNewTexel((K3D_material_WiiBrush::DrawUtils*)L, q8, j) != 0) {
            d->CopyTexel(q8, j, tbl[m], j);
        }
        m++;
        j++;
    }
}

// Copies the AR and GB texel words of one texel pair from the source tile to the destination tile.
// NONMATCHING: 39.4% logic checked against the asm; not byte-exact (fmatch check)
void K3D_material_WiiBrush::Drawer::CopyTexel(const unsigned short& a, const unsigned short& b, const unsigned short& c, const unsigned short& d) const {
    char* layer = (char*)owner;
    unsigned short blocks = FLD(unsigned short, layer, 0x34);
    unsigned long* data = (unsigned long*)FLD(void*, layer, 0x2C);
    unsigned long srcTile = (unsigned long)(a >> 2) + (unsigned long)(b >> 2) * blocks;
    unsigned long dstTile = (unsigned long)(c >> 2) + (unsigned long)(d >> 2) * blocks;
    unsigned long* sp = data + srcTile * 8;
    unsigned long* dp = data + dstTile * 8;
    unsigned long sel = (unsigned long)((a & 3) >> 1);
    unsigned long dsel = (unsigned long)((c & 3) >> 1);
    this->Copy(dp[0], sel, sp[0], dsel);
    this->Copy(dp[8], sel, sp[8], dsel);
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
// NONMATCHING: 90.6% logic checked against the asm; not byte-exact (fmatch check)
long K3D_material_WiiBrush::Drawer::b_IsNewTexel(DrawUtils* du, const unsigned short& x, const unsigned short& y) {
    char* layer = (char*)du;
    if (FLD(void*, layer, 0x5C) != 0) {
        return 1;
    }
    unsigned long w = (unsigned long)FLD(unsigned short, layer, 0x0E) + 1UL;
    unsigned long bit = (unsigned long)x + (unsigned long)y * w;
    unsigned char* bits = (unsigned char*)FLD(void*, layer, 0x54);
    unsigned char mask = (unsigned char)(1u << (bit & 7));
    if ((bits[bit >> 3] & mask) != 0) {
        return 0;
    }
    bits[bit >> 3] |= mask;
    return 1;
}

// Brush sub-object matrix: the 3x3 block from the ctx vectors at +0xD4..+0xE8 (via fn_80223A54) is inverted
// into the matrix at ctx+0x12C.
// NONMATCHING: 72.6% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_802239AC(void* ctx) {
    fn_80223A54(ctx, (char*)ctx + 0xD4, (char*)FLD(void*, ctx, 0x20) + 8, (unsigned short*)((char*)ctx + 0x6A), (unsigned short*)((char*)ctx + 0x6C));
    MTH_tt_Matrix44 m;
    m.m[0][0] = FLD(float, ctx, 0xD4);
    m.m[0][1] = FLD(float, ctx, 0xE0);
    m.m[0][2] = lbl_8054F060;
    m.m[0][3] = lbl_8054F060;
    m.m[1][0] = FLD(float, ctx, 0xD8);
    m.m[1][1] = FLD(float, ctx, 0xE4);
    m.m[1][2] = lbl_8054F060;
    m.m[1][3] = lbl_8054F060;
    m.m[2][0] = FLD(float, ctx, 0xDC);
    m.m[2][1] = FLD(float, ctx, 0xE8);
    m.m[2][2] = lbl_8054F078;
    m.m[2][3] = lbl_8054F060;
    m.m[3][3] = lbl_8054F078;
    MTH_Matrix44SetIdentity((MTH_tt_Matrix44*)((char*)ctx + 0x12C));
    MTH_Matrix44Invert33((MTH_tt_Matrix44*)((char*)ctx + 0x12C), &m);
}

// Reads the 4x4 UV matrix (fn_80239E18) and scales its columns 0 and 1 by the two ushort limits into the 6 floats of out.
// NONMATCHING: 50.8% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_80223A54(void* ctx, void* out, void* src, const unsigned short* a, const unsigned short* b) {
    float t[16];
    fn_80239E18(ctx, t, src);
    float* o = (float*)out;
    float x = (float)*a;
    float y = (float)*b;
    o[0] = t[0] * x;
    o[1] = t[4] * y;
    o[2] = t[12] * x;
    o[3] = t[1] * y;
    o[4] = t[5] * x;
    o[5] = t[13] * y;
}

// Face transform from the three positions (mesh Vec3 array) and the accumulated vertex record; the result
// is written into arg1 (matrix) and arg4 (accumulator).
// NONMATCHING: 30.4% logic checked against the asm; not byte-exact (fmatch check)
extern "C" void fn_80223B54(void* ctx, MTH_tt_Matrix44* arg1, void* rec, MTH_tt_Vector3* arg3, MTH_tt_Vector3* arg4) {
    MTH_tt_Vector3* P[3];
    MTH_tt_Vector3* base = (MTH_tt_Vector3*)FLD(void*, FLD(void*, ctx, 0x44), 0x28);
    for (int i = 0; i < 3; i++) {
        P[i] = base + ((unsigned short*)FLD(void*, rec, 0x34))[i];
    }
    MTH_Matrix44SetIdentity(arg1);
    MTH_tt_Vector3 c;
    fn_8003BBF0(&c, P[0], P[1], P[2]);
    MTH_tt_Vector3 sc;
    fn_80015FD4(&sc, P[0], arg3->x);
    MTH_Vec3AddScaleEqual(&sc, P[1], arg3->y);
    MTH_Vec3AddScaleEqual(&sc, P[2], arg3->z);
    MTH_Matrix44Vertex3Transform(&c, arg1, &sc);
    arg4->x = arg4->x + c.x;
    arg4->y = arg4->y + c.y;
    arg1->m[3][0] = arg4->x - c.x;
    arg1->m[3][1] = arg4->y - c.y;
    arg1->m[3][2] = lbl_8054F078 - c.z;
}
