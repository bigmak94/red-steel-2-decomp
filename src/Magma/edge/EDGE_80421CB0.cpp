#include "mgm_mode_edge.h"

// Command: type (0 end, 1 evaluate, 2 push and evaluate, 3 blend and pop, 4 mirror) + blend tree record.
struct EdgeAnimCommand {
    long type;
    const void* ptr;
};
// Blend tree records, 16 bytes each (same definitions in EDGE_80420ECC.cpp).
struct EdgeAnimBlendLeaf {             // evaluate an animation
    const unsigned char* animation;    // 0x00  EdgeAnimAnimation
    unsigned short f4;                 // 0x04  not read by edgeAnim
    unsigned short flags;              // 0x06  bit 0 = mirror the result
    float time;                        // 0x08  seconds
    unsigned long userData;            // 0x0c  not read by edgeAnim
};
struct EdgeAnimBlendBranch {           // blend two results
    unsigned short operation;          // 0x00  0 linear; 1, 2 add; 3, 4 add at full weight; 5, 6 subtract
    unsigned short left;               // 0x02  child index, bit 14 = branch, bit 15 = leaf
    unsigned short right;              // 0x04
    unsigned short flags;              // 0x06  bit 0 = mirror the result
    float alpha;                       // 0x08  blend weight
    unsigned long userData;            // 0x0c  not read by edgeAnim
};

// Callbacks: see the types in EDGE_80420ECC.cpp.
extern "C" void edgeAnimProcessCommandList(void* ctx, const EdgeAnimCommand* commands, const void* skeleton,
                                           const void* mirror, int mirrorCount, const void* branchCallback,
                                           const void* leafCallback, const void* userCallback);

template <class T>
static inline void appendCommand(EdgeAnimCommand*& cursor, unsigned long type, const T* record) {
    cursor->type = type;
    cursor->ptr = record;
    cursor++;
    if (static_cast<const T*>(cursor[-1].ptr)->flags & 1) {
        cursor->type = 4;
        cursor++;
    }
}

// Keep the first leaf index and the command type in separate registers.
#pragma push
#pragma opt_propagation off
// Visit both children before emitting the branch command.
EdgeAnimCommand* _edgeAnimRecursiveProcessBlendTree(
    EdgeAnimCommand* cur, EdgeAnimCommand* end, unsigned int idx, const EdgeAnimBlendBranch* branches,
    const EdgeAnimBlendLeaf* leaves) {
    const EdgeAnimBlendBranch* br = branches + (idx & 0xFFFFBFFFu);
    if (cur >= end) return cur;
    unsigned short h1 = br->left;
    if (h1 & 0x4000) {
        cur = _edgeAnimRecursiveProcessBlendTree(cur, end, h1 & 0xFFFFBFFFu, branches, leaves);
    } else if (h1 & 0x8000) {
        const EdgeAnimBlendLeaf* lf = leaves + (h1 & 0x7FFFu);
        appendCommand(cur, 2, lf);
    }
    if (cur >= end) return cur;
    unsigned short h2 = br->right;
    if (h2 & 0x4000) {
        cur = _edgeAnimRecursiveProcessBlendTree(cur, end, h2 & 0xFFFFBFFFu, branches, leaves);
    } else if (h2 & 0x8000) {
        const EdgeAnimBlendLeaf* lf = leaves + (h2 & 0x7FFFu);
        appendCommand(cur, 2, lf);
    }
    if (cur >= end) return cur;
    appendCommand(cur, 3, br);
    return cur;
}
#pragma pop

extern "C" void edgeAnimProcessBlendTree(void* ctx, unsigned long root, const EdgeAnimBlendBranch* branches,
                                         unsigned long nBranches, const EdgeAnimBlendLeaf* leaves,
                                         unsigned long nLeaves, const void* skeleton, const void* mirror,
                                         int mirrorCount, const void* branchCallback, const void* leafCallback) {
    unsigned long count = nLeaves + nBranches;
    unsigned long n = count * 2 + 2;
    EdgeAnimCommand* buf = (EdgeAnimCommand*)__alloca(n * sizeof(EdgeAnimCommand));
    EdgeAnimCommand* end = buf + n;
    EdgeAnimCommand* cur = buf;
    unsigned short idx = (unsigned short)(root & 0x3FFF);
    if (root & 0x4000) {
        cur = _edgeAnimRecursiveProcessBlendTree(buf, end, idx, branches, leaves);
    } else if (root & 0x8000) {
        const EdgeAnimBlendLeaf* lf = leaves + idx;
        appendCommand(cur, 2, lf);
    }
    if (cur < end) cur->type = 0;
    edgeAnimProcessCommandList(ctx, buf, skeleton, mirror, mirrorCount, branchCallback, leafCallback, 0);
}

extern float lbl_8054D098[8];

// Keep one base register for all eight stores in this static initializer.
#pragma push
#pragma opt_propagation off
#pragma peephole off
extern "C" void fn_80421F14(void) {
    float* p = lbl_8054D098;
    p[0] = 0.0f;
    p[1] = 1.0f;
    p[2] = 2.0f;
    p[3] = 0.99f;
    p[4] = 0.5f;
    p[5] = 0.5f;
    p[6] = 1.0f;
    p[7] = 1.0f;
}
#pragma pop

// Constants of the engine's vector math: sin at 0, cos at 10, acos at 18; each part is pi, pi/2, (sin: 2 pi, 1 / 2 pi,)
// polynomial from the highest power down.
extern float lbl_804A08B0[28];

// fn_80421F54: spherical interpolation of two quaternions, out = slerp(a, b, t[0]). t[1]: above this |dot| it is a
// plain lerp. The result is not normalised.
#ifndef RS2_NATIVE
typedef __vec2x32float__ PS;
extern PS lbl_805514B8;   // 0.5, 0.5
extern PS lbl_805514C0;   // 1, 1

// One paired-single instruction each. A float operand stands for the same value in both lanes.
#define PS_OP1(name, op) \
    static inline PS name(register PS a) { register PS r; asm { op r, a } return r; }
#define PS_OP2(name, op) \
    template <class A, class B> \
    static inline PS name(register A a, register B b) { register PS r; asm { op r, a, b } return r; }
#define PS_OP3(name, op) \
    template <class A, class B, class C> \
    static inline PS name(register A a, register B b, register C c) { register PS r; asm { op r, a, b, c } return r; }
PS_OP1(psAbs, ps_abs)
PS_OP1(psNeg, ps_neg)
PS_OP1(psRes, ps_res)           // estimate of 1 / a
PS_OP1(psRsqrte, ps_rsqrte)     // estimate of 1 / sqrt(a)
PS_OP2(psAdd, ps_add)
PS_OP2(psSub, ps_sub)
PS_OP2(psMul, ps_mul)
PS_OP2(psMuls0, ps_muls0)       // a * b0
PS_OP2(psMuls1, ps_muls1)       // a * b1
PS_OP2(psMerge00, ps_merge00)   // a0, b0
PS_OP2(psMerge10, ps_merge10)   // a1, b0
PS_OP2(psMerge11, ps_merge11)   // a1, b1
PS_OP3(psMadd, ps_madd)         // a * b + c
PS_OP3(psMadds0, ps_madds0)     // a * b0 + c
PS_OP3(psNmsub, ps_nmsub)       // c - a * b
PS_OP3(psSel, ps_sel)           // a >= 0 ? b : c

static inline unsigned long psLess0(register PS a, register PS b) {   // a0 < b0
    register unsigned long cr;
    asm {
        ps_cmpo0 cr0, a, b
        mfcr cr
    }
    return cr & 0x80000000;
}

static inline PS psSqrt(PS x) {
    PS half = lbl_805514B8;
    PS y = psRsqrte(x);
    PS g = psMul(y, x);
    PS h = psMul(y, half);
    return psMadd(psNmsub(g, h, half), g, g);
}

static inline PS psAcos(PS v) {
    const float* k = lbl_804A08B0 + 18;
    PS x = psAbs(v);
    PS p = psMadd(x, k[2], k[3]);
    p = psMadd(p, x, k[4]);
    p = psMadd(p, x, k[5]);
    PS q = psMadd(x, k[6], k[7]);
    q = psMadd(q, x, k[8]);
    q = psMadd(q, x, k[9]);
    PS x2 = psMul(x, x);
    PS x4 = psMul(x2, x2);
    p = psMadd(p, x4, q);
    PS s = psSqrt(psSub(lbl_804A08B0[17], x));
    return psSel(v, psMul(p, s), psNmsub(s, p, lbl_804A08B0[0]));
}

static inline PS psSin(PS v) {
    const float* k = lbl_804A08B0;
    PS x = psAbs(v);
    x = psSel(psSub(x, k[1]), psSub(k[0], x), x);
    PS z = psMul(x, x);
    PS p = psMadd(k[4], z, k[5]);
    p = psMadd(p, z, k[6]);
    p = psMadd(p, z, k[7]);
    p = psMadd(p, z, k[8]);
    p = psMadd(p, z, k[9]);
    return psMul(p, psSel(v, x, psNeg(x)));
}

static inline PS psReciprocal(PS x) {
    PS one = lbl_805514C0;
    PS r = psRes(x);
    r = psMadd(r, psNmsub(x, r, one), r);
    r = psMadd(r, psNmsub(x, r, one), r);
    return r;
}

// NONMATCHING: 27.8% instruction order and register allocation; logic verified (run against the original, bit-identical)
extern "C" void fn_80421F54(float* out, const float* a, const float* b, const float* t) {
    PS a0 = ((const PS*)a)[0];
    PS b0 = ((const PS*)b)[0];
    PS a1 = ((const PS*)a)[1];
    PS b1 = ((const PS*)b)[1];
    PS tv = *(const PS*)t;
    PS dot = psMadd(a1, b1, psMul(a0, b0));
    dot = psAdd(dot, psMerge10(dot, dot));
    PS cosine = psAbs(dot);
    a0 = psSel(dot, a0, psNeg(a0));   // the shorter way round
    a1 = psSel(dot, a1, psNeg(a1));
    if (psLess0(psMerge11(tv, tv), cosine)) {
        PS w = psMerge00(tv, tv);
        ((PS*)out)[0] = psMadd(psSub(b0, a0), w, a0);
        ((PS*)out)[1] = psMadd(psSub(b1, a1), w, a1);
    } else {
        PS theta = psAcos(cosine);
        PS w = psMerge00(tv, tv);
        PS angles = psMul(psMerge00(psSub(lbl_804A08B0[9], w), w), theta);   // (1 - t) * theta, t * theta
        PS sinTheta = psSin(psMul(lbl_804A08B0[9], theta));
        PS sines = psSin(angles);
        PS inv = psReciprocal(sinTheta);
        a0 = psMadds0(a0, sines, psMuls1(b0, sines));
        a1 = psMadds0(a1, sines, psMuls1(b1, sines));
        ((PS*)out)[0] = psMuls0(a0, inv);
        ((PS*)out)[1] = psMuls0(a1, inv);
    }
}
#else
// Form for the native build: the same arithmetic on plain floats. The square root and the reciprocal are exact here
// (estimate + Newton steps on the Wii).
extern "C" float sqrtf(float x);

static inline float edgeAnimAcos(float x) {   // 0 <= x <= 1
    const float* k = lbl_804A08B0 + 18;
    float x2 = x * x;
    float p = ((k[2] * x + k[3]) * x + k[4]) * x + k[5];
    float q = ((k[6] * x + k[7]) * x + k[8]) * x + k[9];
    return (p * (x2 * x2) + q) * sqrtf(1.0f - x);
}

static inline float edgeAnimSin(float v) {   // -pi <= v <= pi
    const float* k = lbl_804A08B0;
    float x = v >= 0.0f ? v : -v;
    if (x >= k[1]) x = k[0] - x;
    float z = x * x;
    float p = ((((k[4] * z + k[5]) * z + k[6]) * z + k[7]) * z + k[8]) * z + k[9];
    return v >= 0.0f ? p * x : -(p * x);
}

extern "C" void fn_80421F54(float* out, const float* a, const float* b, const float* t) {
    float a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3];
    float b0 = b[0], b1 = b[1], b2 = b[2], b3 = b[3];
    float w = t[0];
    float dot = a0 * b0 + a1 * b1 + a2 * b2 + a3 * b3;
    if (!(dot >= 0.0f)) {   // the shorter way round
        a0 = -a0; a1 = -a1; a2 = -a2; a3 = -a3;
        dot = -dot;
    }
    if (t[1] < dot) {
        out[0] = (b0 - a0) * w + a0;
        out[1] = (b1 - a1) * w + a1;
        out[2] = (b2 - a2) * w + a2;
        out[3] = (b3 - a3) * w + a3;
        return;
    }
    float theta = edgeAnimAcos(dot);
    float inv = 1.0f / edgeAnimSin(theta);
    float wa = edgeAnimSin((1.0f - w) * theta);
    float wb = edgeAnimSin(w * theta);
    out[0] = (a0 * wa + b0 * wb) * inv;
    out[1] = (a1 * wa + b1 * wb) * inv;
    out[2] = (a2 * wa + b2 * wb) * inv;
    out[3] = (a3 * wa + b3 * wb) * inv;
}
#endif
