// 0x800B5B70..0x800B68D0 (packet D0280): object init/link helpers, the IK3 two-bone solver and its callers.
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix;

struct OBJ {
    MTH_tt_TrMatrix* pt_GetGlobalMatrixInit(MTH_tt_TrMatrix* out);
    MTH_tt_TrMatrix* pt_GetMatrixInit();
    void Reinit();
    void HieComputeLocalWithGlobal();
    void HieUnvalidateChildren(unsigned long, unsigned long);
    void SetMatrixTranslation(const MTH_tt_Vector3*, unsigned long, unsigned long);
};

// Virtual table of the objects built here: slot offset 8 + 4*index (v0 at 0x8, v14 at 0x40, v25 at 0x6C).
struct VTab {
    virtual long v0(long);
    virtual long v1();
    virtual long v2();
    virtual long v3();
    virtual long v4();
    virtual long v5();
    virtual long v6();
    virtual long v7();
    virtual long v8();
    virtual long v9();
    virtual long v10();
    virtual long v11();
    virtual long v12();
    virtual long v13();
    virtual long v14();
    virtual long v15();
    virtual long v16();
    virtual long v17();
    virtual long v18();
    virtual long v19();
    virtual long v20();
    virtual long v21();
    virtual long v22();
    virtual long v23();
    virtual long v24();
    virtual char* v25(char*, char*);
};

struct IK3 {
    static void ComputeIK3(MTH_tt_Vector3* out, float a, float b, unsigned long flag,
                           const MTH_tt_Vector3* p, const MTH_tt_Vector3* q, const MTH_tt_Vector3* r);
    static long b_Compute(float a, float b, unsigned long flags, OBJ* x, OBJ* y, OBJ* z, unsigned long flag);
};

extern char lbl_8044B0F0[0x20];                // vtable of the object built in fn_800B5B70
extern char lbl_804A807C[0x400];               // object pool global
extern MTH_tt_Vector3 lbl_80424200;            // axis vector
extern void* lbl_8054DD80;                     // loader global
extern float lbl_8054F07C;                     // 2.0f (IK divisor)
extern float lbl_8054F1F4;                     // link-length tolerance
extern float lbl_8054F238;                     // tolerance
extern float lbl_8054F270;                     // fabs tolerance
extern float lbl_8054F338;                     // dot threshold
extern float lbl_8054F914;                     // zero threshold

extern "C" void fn_80120F20(char* self);
extern "C" void fn_80120F5C(char* self, long flag);
extern "C" void fn_801210A4(char* self);
extern "C" void fn_8012107C(char* self, char* a, char* r, char* b);
extern "C" void fn_801109FC(char* o, long a, long b);
extern "C" char* fn_8006D108(OBJ* o, long a, long b);
extern "C" char* fn_800400DC(void* heap, unsigned long size, void* desc);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" char* fn_802CC540(long kind);
extern "C" OBJ* fn_800858BC(OBJ* o);
extern "C" long fn_8003101C(void* loader, char* a, long* out, long b, long c, long d);
extern "C" long fn_801216E8(char* obj, long h, long n);
extern "C" void fn_801217E8(char* obj, long n);
extern "C" long fn_8002CCDC(long* h, long kind, long a, long b);
extern "C" float fn_8002CE54(long* h, long kind, long a);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80033584(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);
extern "C" void fn_80015FD4(MTH_tt_Vector3* o, const MTH_tt_Vector3* i, float s);
extern "C" float fn_80016250(float f);
extern "C" float fn_8001B77C(const MTH_tt_Vector3* v);
extern "C" float fn_80032FAC(float x);
extern "C" double fn_802B8440(double x);
extern "C" void fn_8003A818(float (*out)[4], char* m);
extern "C" void fn_8010FF28(OBJ* o, const MTH_tt_Matrix44* m, long a, long b);   // OBJ set rotation
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
void MTH_Vec3Add(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Rotate(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, float ang, const MTH_tt_Vector3* axis);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// Vector copy through a compiler-allocated f-register (MTH_M_VecCopy hard-codes f0, which keeps the compiler's
// own floats out of f0 in the whole function).
#define VCOPY_R(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t; \
    asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }

// Object init: base ctor, vtable, flags word, two links cleared, float at +0x28 = 1.0f.
extern "C" char* fn_800B5B70(char* self) {
    fn_80120F20(self);
    *(void**)self = lbl_8044B0F0;
    *(short*)(self + 0xa) = 12;
    *(unsigned long*)(self + 0x20) = 0;
    *(unsigned long*)(self + 0x24) = 0;
    *(float*)(self + 0x28) = 1.0f;
    *(unsigned long*)(self + 0x4) |= 0x240000;
    return self;
}

// Owner-linked allocation: reuses obj, or takes a fresh record from the pool (type index at pool+0x388).
extern "C" char* fn_800B5BD4(char* owner, char* obj) {
    char* o;
    if (obj != 0) {
        o = obj;
    } else {
        unsigned long* tbl = (unsigned long*)fn_802CC540(0);
        char* pool = lbl_804A807C;
        unsigned long ent = tbl ? tbl[*(unsigned long*)(pool + 0x388)] : 0;
        void* user = *(void**)(pool + ent * 0x2c + 0x3c);
        o = fn_800400DC(pool, 0x2c, user);
        if (o != 0) {
            o = fn_800B5B70(o);
        }
    }
    *(char**)(o + 0x18) = owner;
    return o;
}

extern "C" char* fn_800B5C68(char* unused, char* owner, char* obj) {
    return fn_800B5BD4(owner, obj);
}

extern "C" void fn_800B5C74(char* self, char* arg, long flag) {
    if (flag == 0) {
        fn_80120F5C(self, (long)arg);
        if (arg && self) {
            ((VTab*)self)->v0(1);
        }
    }
}

// Frees p (only when n > 0) and returns it.
extern "C" char* fn_800B5CD4(char* p, short n) {
    if (p && n > 0) {
        fn_800403C4(lbl_804A807C, p);
    }
    return p;
}

// Virtual clone (slot 0x6c) plus field copies (+0x20, +0x24, +0x28) and a tail update.
extern "C" char* fn_800B5D24(char* self, char* a, char* b, char* c) {
    char* r = ((VTab*)self)->v25(a, c);
    *(unsigned long*)(r + 0x20) = *(unsigned long*)(self + 0x20);
    *(unsigned long*)(r + 0x24) = *(unsigned long*)(self + 0x24);
    *(float*)(r + 0x28) = *(float*)(self + 0x28);
    fn_8012107C(self, a, r, b);
    return r;
}

extern "C" void fn_800B5DA4(char* self, unsigned long old, unsigned long nw) {
    if (*(unsigned long*)(self + 0x20) == old) {
        *(unsigned long*)(self + 0x20) = nw;
    }
    if (*(unsigned long*)(self + 0x24) == old) {
        *(unsigned long*)(self + 0x24) = nw;
    }
}

extern "C" void fn_800B5DC8(char* self) {
    fn_801210A4(self);
    if (*(char**)(self + 0x20) && *(char**)(self + 0x24)) {
        if (*(char**)(self + 0x20) != *(char**)(self + 0x18)) {
            ((OBJ*)*(char**)(self + 0x20))->Reinit();
        }
        if (*(char**)(self + 0x24) != *(char**)(self + 0x18)) {
            ((OBJ*)*(char**)(self + 0x24))->Reinit();
        }
    }
}

// Two-bone link test between objects a, b, c: returns 0 when the target is out of reach (or degenerate),
// otherwise solves the chain with IK3 and returns 1. (IK3::b_ComputeIK3 in Raving Rabbids 4; symbol still fn_ here.)
// The 0.001 test on the matrix from fn_8003A818 detects a uniform scale: the bone lengths are then scaled by it.
struct TrMatrix_ { char pad[0x90]; };   // MTH_tt_TrMatrix (0x90 bytes, translation at +0x80)
extern "C" long fn_800B5E30(OBJ* a, OBJ* b, OBJ* c, unsigned long flags) {
    TrMatrix_ buf;
    MTH_tt_Matrix44 M;
    MTH_tt_Vector3 vA, vB, vC, d38, d2c, d20, d14, d8;
    fn_801109FC((char*)c, 1, 1);
    fn_801109FC((char*)b, 1, 1);
    MTH_tt_TrMatrix* m;
    m = a->pt_GetGlobalMatrixInit((MTH_tt_TrMatrix*)&buf);
    VCOPY_R(&vA, (MTH_tt_Vector3*)((char*)m + 0x80));
    m = b->pt_GetGlobalMatrixInit((MTH_tt_TrMatrix*)&buf);
    VCOPY_R(&vB, (MTH_tt_Vector3*)((char*)m + 0x80));
    m = c->pt_GetGlobalMatrixInit((MTH_tt_TrMatrix*)&buf);
    VCOPY_R(&vC, (MTH_tt_Vector3*)((char*)m + 0x80));

    fn_80010CE0(&d14, &vB, &vA);
    fn_80010CE0(&d8, &vC, &vB);

    {
        MTH_tt_Vector3* x = (MTH_tt_Vector3*)(fn_8006D108(a, 1, 1) + 0x80);
        MTH_tt_Vector3* y = (MTH_tt_Vector3*)(fn_8006D108(b, 1, 1) + 0x80);
        fn_80010CE0(&d2c, y, x);
    }
    {
        MTH_tt_Vector3* x = (MTH_tt_Vector3*)(fn_8006D108(b, 1, 1) + 0x80);
        MTH_tt_Vector3* y = (MTH_tt_Vector3*)(fn_8006D108(c, 1, 1) + 0x80);
        fn_80010CE0(&d20, y, x);
    }
    {
        MTH_tt_Vector3* x = (MTH_tt_Vector3*)(fn_8006D108(a, 1, 1) + 0x80);
        MTH_tt_Vector3* y = (MTH_tt_Vector3*)(fn_8006D108(c, 1, 1) + 0x80);
        fn_80010CE0(&d38, y, x);
    }

    float f30 = PSVECMag(&d14);
    float f29 = PSVECMag(&d8);
    PSVECMag(&d2c);
    PSVECMag(&d20);
    float f31 = PSVECMag(&d38);

    fn_8003A818(M.m, fn_8006D108(a, 1, 1));
    if (fn_80016250(M.m[0][1]) < lbl_8054F270 && fn_80016250(M.m[0][2]) < lbl_8054F270 && fn_80016250(M.m[1][0]) < lbl_8054F270 &&
        fn_80016250(M.m[1][2]) < lbl_8054F270 && fn_80016250(M.m[2][0]) < lbl_8054F270 && fn_80016250(M.m[2][1]) < lbl_8054F270 &&
        fn_80016250(M.m[0][0] - M.m[1][1]) < lbl_8054F270 && fn_80016250(M.m[0][0] - M.m[2][2]) < lbl_8054F270) {
        f30 *= M.m[0][0];
        f29 *= M.m[0][0];
    }

    float t2 = lbl_8054F238;
    long r;
    if (f31 > f30 + f29 + t2) {
        r = 1;
    } else if (f31 < f30 - f29 - t2) {
        r = 2;
    } else if (f31 < f29 - f30 - t2) {
        r = 3;
    } else {
        r = 0;
    }
    if (r != 0) {
        return 0;
    }

    if (IK3::b_Compute(f30, f29, flags, a, b, c, 1)) {
        a->HieComputeLocalWithGlobal();
        b->HieComputeLocalWithGlobal();
        c->HieComputeLocalWithGlobal();
        a->HieUnvalidateChildren(1, 0);
    }
    return 1;
}

// IK3::OrientBoneChild in Raving Rabbids 4 (symbol still fn_ here). Re-orients bone a so that its Z axis
// points at bone b: R.z = normalize(b.pos - a.pos), optionally rotated by the angle between the world Z axis
// (lbl_80424200 = {0,0,1}) and b's initial local offset (flag != 0), around that rotation axis taken into a's frame.
// R.y = a's current Y axis when |R.z . a.X| > 0.9999 (nearly parallel), else R.z x a.X; R.x = R.y x R.z; both
// normalised; then fn_8010FF28 (OBJ set-rotation from a Matrix44) applies R (row 3 of R is left unset).
// The psq blocks are the original's inline paired-single helpers (not compiler output). C equivalents:
//   v8 = v14 * M3x3(a's world matrix)   (row vector: v8 = v14.x*M[0] + v14.y*M[1] + v14.z*M[2])
//   Mx = rows 0..3 of a's matrix (ab + 0x40 .. 0x80);  R.m[1] = Mx.m[1] (vector copy).
extern "C" void fn_800B61A4(OBJ* ao, OBJ* bo, unsigned long flag) {
    register MTH_tt_Vector3* pV;
    register MTH_tt_Matrix44* pD;
    char* ab;
    MTH_tt_Vector3* bP;
    MTH_tt_Vector3* aP;
    MTH_tt_Vector3* dir;
    ab = *(char**)ao;
    float ang = 0.0f;                          // rotation angle (acos of the dot)
    aP = (MTH_tt_Vector3*)(ab + 0x80);
    bP = (MTH_tt_Vector3*)(*(char**)bo + 0x80);
    MTH_tt_Matrix44 R;
    MTH_tt_Matrix44 Mx;
    MTH_tt_Vector3 v20, v14, v8;
    if (flag) {
        char* mi = (char*)bo->pt_GetMatrixInit() + 0x80;
        fn_80033584(&v20, (MTH_tt_Vector3*)mi);
        float dt = MTH_f32_Vec3DotProduct(&lbl_80424200, &v20);
        if (dt < lbl_8054F338) {
            ang = (float)fn_802B8440(dt);
            MTH_Vec3CrossProduct(&v14, &lbl_80424200, &v20);
            pV = &v14;
            register char* pR = fn_8006D108(ao, 1, 1);
            register MTH_tt_Vector3* pO = &v8;
            register float vxy, vz, row, acc, mrg;
            asm {
                psq_l vxy, 0(pV), 0, 0
                psq_l row, 0(pR), 0, 0
                psq_l vz, 8(pV), 1, 0
                ps_muls0 acc, row, vxy
                psq_l row, 0x10(pR), 0, 0
                ps_madds1 acc, row, vxy, acc
                psq_l row, 0x20(pR), 0, 0
                ps_madds0 acc, row, vz, acc
                psq_st acc, 0(pO), 0, 0
                psq_l acc, 8(pR), 1, 0
                psq_l row, 0x18(pR), 1, 0
                ps_merge00 mrg, acc, row
                psq_l row, 0x28(pR), 1, 0
                ps_mul acc, vxy, mrg
                ps_mul mrg, vz, row
                ps_sum0 vxy, acc, row, acc
                ps_add vxy, mrg, vxy
                psq_st vxy, 8(pO), 1, 0
            }
        } else {
            ang = 0.0f;
        }
    }
    dir = (MTH_tt_Vector3*)R.m[2];
    fn_80010CE0(dir, bP, aP);
    if (0.0f != ang && flag) {
        MTH_Vec3Rotate(dir, dir, ang, &v8);
    }
    fn_80033584(dir, dir);
    register char* pS = ab + 0x40;
    pD = &Mx;
    {
        register float qB, qA;
        asm {
            psq_l qA, 0(pS), 0, 0
            psq_l qB, 8(pS), 0, 0
            psq_st qB, 8(pD), 0, 0
            psq_st qA, 0(pD), 0, 0
            psq_l qA, 0x10(pS), 0, 0
            psq_l qB, 0x18(pS), 0, 0
            psq_st qB, 0x18(pD), 0, 0
            psq_st qA, 0x10(pD), 0, 0
            psq_l qA, 0x20(pS), 0, 0
            psq_l qB, 0x28(pS), 0, 0
            psq_st qB, 0x28(pD), 0, 0
            psq_st qA, 0x20(pD), 0, 0
            psq_l qA, 0x30(pS), 0, 0
            psq_l qB, 0x38(pS), 0, 0
            psq_st qB, 0x38(pD), 0, 0
            psq_st qA, 0x30(pD), 0, 0
        }
    }
    if (fn_80016250(MTH_f32_Vec3DotProduct(dir, (const MTH_tt_Vector3*)pD->m[0])) > lbl_8054F338) {
        register MTH_tt_Vector3* cd = (MTH_tt_Vector3*)R.m[1];
        register MTH_tt_Vector3* cs = (MTH_tt_Vector3*)Mx.m[1];
        register float cB, cA;
        asm {
            psq_l cA, 0(cs), 0, 0
            psq_l cB, 8(cs), 1, 0
            psq_st cA, 0(cd), 0, 0
            psq_st cB, 8(cd), 1, 0
        }
    } else {
        MTH_Vec3CrossProduct((MTH_tt_Vector3*)R.m[1], dir, (const MTH_tt_Vector3*)pD->m[0]);
    }
    fn_80033584((MTH_tt_Vector3*)R.m[1], (MTH_tt_Vector3*)R.m[1]);
    MTH_Vec3CrossProduct((MTH_tt_Vector3*)R.m[0], (MTH_tt_Vector3*)R.m[1], dir);
    fn_80033584((MTH_tt_Vector3*)R.m[0], (MTH_tt_Vector3*)R.m[0]);
    fn_8010FF28(ao, &R, 0, 0);
}

// Two-bone IK: solves the middle joint of the chain A (root) -> out -> C (end), lengths a (A-out) and b (out-C).
// flag bit 0x80000 selects the bend side.
void IK3::ComputeIK3(MTH_tt_Vector3* out, float a, float b, unsigned long flag,
                     const MTH_tt_Vector3* A, const MTH_tt_Vector3* B, const MTH_tt_Vector3* C) {
    MTH_tt_Vector3 v2c, v20, v14, v8;
    fn_80010CE0(&v8, A, B);
    float d = PSVECMag(&v8);
    float f31 = (d * d + (a * a - b * b)) / (lbl_8054F07C * d);
    if (f31 > a) {
        f31 = a;
    }
    // h = sqrt(a^2 - f31^2) (x * invsqrt(x), the guarded sqrt helper inlined: hence the double test)
    float h = 0.0f;
    if (a * a - f31 * f31 > h) {
        h = (a * a - f31 * f31 > 0.0f) ? (a * a - f31 * f31) * fn_80032FAC(a * a - f31 * f31) : 0.0f;
    }
    fn_80010CE0(&v20, B, A);
    fn_80033584(&v20, &v20);
    fn_80015FD4(&v20, &v20, f31);
    if (flag & 0x80000) {
        MTH_Vec3CrossProduct(&v14, C, &v20);
    } else {
        MTH_Vec3CrossProduct(&v14, &v20, C);
    }
    MTH_Vec3CrossProduct(&v2c, &v20, &v14);
    fn_80033584(&v2c, &v2c);
    fn_80015FD4(&v2c, &v2c, h);
    MTH_Vec3Add(out, &v20, A);
    MTH_Vec3Add(out, out, &v2c);
}

// Solves IK3 for the three objects; returns 0 when both bone lengths already match, else 1.
long IK3::b_Compute(float a1, float a2, unsigned long flags, OBJ* x, OBJ* y, OBJ* z, unsigned long flag2) {
    MTH_tt_Vector3 d44, vA, vB, vC, d14, d8;
    VCOPY_R(&vA, (MTH_tt_Vector3*)(*(char**)x + 0x80));
    VCOPY_R(&vB, (MTH_tt_Vector3*)(*(char**)y + 0x80));
    VCOPY_R(&vC, (MTH_tt_Vector3*)(*(char**)z + 0x80));
    fn_80010CE0(&d14, &vA, &vB);
    if (fn_80016250(fn_8001B77C(&d14) - a1 * a1) < lbl_8054F1F4) {
        fn_80010CE0(&d8, &vB, &vC);
        if (fn_80016250(fn_8001B77C(&d8) - a2 * a2) < lbl_8054F1F4) {
            return 0;
        }
    }
    fn_80010CE0(&d44, &vB, &vA);
    fn_80033584(&d44, &d44);
    IK3::ComputeIK3(&vB, a1, a2, flags, &vA, &vC, &d44);
    y->SetMatrixTranslation(&vB, 0, 0);
    if (flags & 0x800000) {
        if (a1 > lbl_8054F914) {
            fn_800B61A4(x, y, flag2);
        }
        if (a2 > lbl_8054F914) {
            fn_800B61A4(y, z, flag2);
        }
    }
    return 1;
}

// Walks from the second object up to the first (flag bit 8 = already visited) and, if reached, runs the solver.
extern "C" void fn_800B6708(char* self) {
    if (*(char**)(self + 0x20) == 0) {
        return;
    }
    if (*(char**)(self + 0x24) == 0) {
        return;
    }
    *(unsigned long*)(*(char**)(self + 0x24) + 0x18) |= 8;
    OBJ* p = fn_800858BC(*(OBJ**)(self + 0x24));
    while ((OBJ*)p != *(OBJ**)(self + 0x20)) {
        if (*(unsigned long*)((char*)p + 0x18) & 8) {
            return;
        }
        p = fn_800858BC(*(OBJ**)(self + 0x24));
    }
    OBJ* b2 = *(OBJ**)(self + 0x24);
    OBJ* q = fn_800858BC(b2);
    fn_800B5E30(*(OBJ**)(self + 0x20), q, b2, *(unsigned long*)(self + 0x4));
}

// Virtual slot 0x40 (index 14) tail call.
extern "C" long fn_800B67A4(char* o) {
    return ((VTab*)o)->v14();
}

extern "C" long fn_800B67B4() {
    return 16;
}

// Loader: resolves the record, creates an object, fills its fields from the stream, and returns it (or 0).
extern "C" char* fn_800B67BC(char* a) {
    long h;
    long sp8;
    h = fn_8003101C(lbl_8054DD80, a, &sp8, 0, 0, -1);
    if (h == 0) {
        return 0;
    }
    char* obj = fn_800B5BD4(*(char**)(a + 0x8), 0);
    h = fn_801216E8(obj, h, *(long*)(a + 0x4));
    if (h == 0) {
        if (obj) {
            ((VTab*)obj)->v0(1);
        }
        return 0;
    }
    *(long*)(obj + 0x20) = fn_8002CCDC(&h, 2, 0, 0);
    *(long*)(obj + 0x24) = fn_8002CCDC(&h, 2, 0, 0);
    *(long*)(obj + 0x4) = fn_8002CCDC(&h, 2, 0, 0);
    *(float*)(obj + 0x28) = fn_8002CE54(&h, 2, 0);
    fn_801217E8(obj, *(long*)(a + 0x4));
    return obj;
}
