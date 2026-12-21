#include "mgm_mode_edge.h"

// Blend tree records: 16 bytes each. Branch: child-index halfwords at +2/+4, flags at +6.
// Leaf: flags at +6. Command: type word + pointer (type 2 = leaf, 3 = branch, 4 = extra word, 0 = end).
struct EdgeAnimCommand {
    unsigned long type;
    const void* ptr;
};
struct EdgeAnimBlendBranch {
    unsigned char pad0[2];
    unsigned short a;        // 0x2
    unsigned short b;        // 0x4
    unsigned short flags;    // 0x6
    unsigned char pad1[8];
};
struct EdgeAnimBlendLeaf {
    unsigned char pad0[6];
    unsigned short flags;    // 0x6
    unsigned char pad1[8];
};

extern "C" void edgeAnimProcessCommandList(void* ctx, EdgeAnimCommand* cmds, unsigned long a6, unsigned long a7,
                                           unsigned long a8, unsigned long a9, unsigned long a10, unsigned long zero);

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
    unsigned short h1 = br->a;
    if (h1 & 0x4000) {
        cur = _edgeAnimRecursiveProcessBlendTree(cur, end, h1 & 0xFFFFBFFFu, branches, leaves);
    } else if (h1 & 0x8000) {
        const EdgeAnimBlendLeaf* lf = leaves + (h1 & 0x7FFFu);
        appendCommand(cur, 2, lf);
    }
    if (cur >= end) return cur;
    unsigned short h2 = br->b;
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
                                         unsigned long nLeaves, unsigned long a6, unsigned long a7,
                                         unsigned long a8, unsigned long a9, unsigned long a10) {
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
    edgeAnimProcessCommandList(ctx, buf, a6, a7, a8, a9, a10, 0);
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

// NONMATCHING: 0.0% paired-single codegen (original uses ps_madd/ps_sel and rsqrte/ps_res estimates; the C
// version compiles to ~2x the size). Logic verified: the slerp branch matches a reference slerp to ~6e-8 over 20000
// random pairs (decoded from the asm: sign-flip to dot>=0, acos = sqrt(1-x)*P(x), sin via sinc polynomials).
extern "C" float sqrtf(float x);
extern float lbl_804A08B0[40];

extern "C" void fn_80421F54(float* out, const float* a, const float* b, const float* t) {
    float dot = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
    float a0 = dot >= 0.0f ? a[0] : -a[0];
    float a1 = dot >= 0.0f ? a[1] : -a[1];
    float a2 = dot >= 0.0f ? a[2] : -a[2];
    float a3 = dot >= 0.0f ? a[3] : -a[3];
    float ad = dot < 0.0f ? -dot : dot;
    float t0 = t[0];
    if (t[1] < ad) {
        out[0] = a0 + (b[0] - a0) * t0;
        out[1] = a1 + (b[1] - a1) * t0;
        out[2] = a2 + (b[2] - a2) * t0;
        out[3] = a3 + (b[3] - a3) * t0;
        return;
    }
    // theta = acos(ad) = sqrt(1 - ad) * P(ad), P = degree-7 minimax polynomial (table 0x50..0x6c)
    float x = ad;
    float x4 = (x * x) * (x * x);
    float pa = lbl_804A08B0[20];
    pa = pa * x + lbl_804A08B0[21];
    pa = pa * x + lbl_804A08B0[22];
    pa = pa * x + lbl_804A08B0[23];
    float pb = lbl_804A08B0[24];
    pb = pb * x + lbl_804A08B0[25];
    pb = pb * x + lbl_804A08B0[26];
    pb = pb * x + lbl_804A08B0[27];
    float theta = sqrtf(1.0f - x) * (pa * x4 + pb);
    // sin(theta) with the pi-fold (sin(pi - u) = sin(u) for u > pi/2), then sinc polynomial (table 0x10..0x24)
    float tr = (theta - lbl_804A08B0[1] >= 0.0f) ? (lbl_804A08B0[0] - theta) : theta;
    float tr2 = tr * tr;
    float ps = lbl_804A08B0[4];
    ps = ps * tr2 + lbl_804A08B0[5];
    ps = ps * tr2 + lbl_804A08B0[6];
    ps = ps * tr2 + lbl_804A08B0[7];
    ps = ps * tr2 + lbl_804A08B0[8];
    ps = ps * tr2 + lbl_804A08B0[9];
    float sinTheta = ps * tr;
    float inv = 1.0f / sinTheta;
    // sin((1 - t0) * theta) and sin(t0 * theta), signed through the pi-fold
    float s0, s1;
    {
        float u = (1.0f - t0) * theta;
        float au = u < 0.0f ? -u : u;
        float r = (au - lbl_804A08B0[1] >= 0.0f) ? (lbl_804A08B0[0] - au) : au;
        float r2 = r * r;
        float p = lbl_804A08B0[4];
        p = p * r2 + lbl_804A08B0[5];
        p = p * r2 + lbl_804A08B0[6];
        p = p * r2 + lbl_804A08B0[7];
        p = p * r2 + lbl_804A08B0[8];
        p = p * r2 + lbl_804A08B0[9];
        s0 = u >= 0.0f ? p * r : -(p * r);
    }
    {
        float u = t0 * theta;
        float au = u < 0.0f ? -u : u;
        float r = (au - lbl_804A08B0[1] >= 0.0f) ? (lbl_804A08B0[0] - au) : au;
        float r2 = r * r;
        float p = lbl_804A08B0[4];
        p = p * r2 + lbl_804A08B0[5];
        p = p * r2 + lbl_804A08B0[6];
        p = p * r2 + lbl_804A08B0[7];
        p = p * r2 + lbl_804A08B0[8];
        p = p * r2 + lbl_804A08B0[9];
        s1 = u >= 0.0f ? p * r : -(p * r);
    }
    out[0] = (a0 * s0 + b[0] * s1) * inv;
    out[1] = (a1 * s0 + b[1] * s1) * inv;
    out[2] = (a2 * s0 + b[2] * s1) * inv;
    out[3] = (a3 * s0 + b[3] * s1) * inv;
}
