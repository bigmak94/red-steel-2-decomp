#include "mgm_mode_edge.h"

// Blend tree records: 16 bytes each. Branch: child-index halfwords at +2/+4, flags at +6.
// Leaf: flags at +6. Command: type word + pointer (type 2 = leaf, 3 = branch, 4 = extra word, 0 = end).
struct EdgeAnimCommand {
    unsigned long type;
    void* ptr;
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

// NONMATCHING: 88.1% register allocation and branch layout of the record stores; logic verified against the asm
EdgeAnimCommand* _edgeAnimRecursiveProcessBlendTree(
    EdgeAnimCommand* cur, EdgeAnimCommand* end, unsigned int idx, const EdgeAnimBlendBranch* branches,
    const EdgeAnimBlendLeaf* leaves) {
    EdgeAnimCommand* out = cur;
    const EdgeAnimBlendBranch* br = branches + (idx & 0xFFFFBFFFu);
    if (cur >= end) return cur;
    unsigned short h1 = br->a;
    if (h1 & 0x4000) {
        out = _edgeAnimRecursiveProcessBlendTree(cur, end, h1 & 0xFFFFBFFFu, branches, leaves);
    } else if (h1 & 0x8000) {
        const EdgeAnimBlendLeaf* lf = leaves + (h1 & 0x7FFFu);
        out->type = 2;
        out->ptr = (void*)lf;
        out++;
        if (lf->flags & 1) {
            out->type = 4;
            out++;
        }
    }
    if (out >= end) return out;
    unsigned short h2 = br->b;
    if (h2 & 0x4000) {
        out = _edgeAnimRecursiveProcessBlendTree(out, end, h2 & 0xFFFFBFFFu, branches, leaves);
    } else if (h2 & 0x8000) {
        const EdgeAnimBlendLeaf* lf = leaves + (h2 & 0x7FFFu);
        out->type = 2;
        out->ptr = (void*)lf;
        out++;
        if (lf->flags & 1) {
            out->type = 4;
            out++;
        }
    }
    if (out >= end) return out;
    out->type = 3;
    out->ptr = (void*)br;
    out++;
    if (br->flags & 1) {
        out->type = 4;
        out++;
    }
    return out;
}

// NONMATCHING: 54.1% dynamic stack buffer. The original alloca()s (2n+2) commands on the stack (MWCC has no alloca here);
// a fixed 256-command buffer stands in, so counts above 255 are not handled.
extern "C" void edgeAnimProcessBlendTree(void* ctx, unsigned long root, const EdgeAnimBlendBranch* branches,
                                         unsigned long nBranches, const EdgeAnimBlendLeaf* leaves,
                                         unsigned long nLeaves, unsigned long a6, unsigned long a7,
                                         unsigned long a8, unsigned long a9, unsigned long a10) {
    unsigned long count = nBranches + nLeaves;
    EdgeAnimCommand bufStore[256];
    EdgeAnimCommand* buf = bufStore;
    EdgeAnimCommand* end = buf + (count * 2 + 2);
    EdgeAnimCommand* cur = buf;
    if (root & 0x4000) {
        cur = _edgeAnimRecursiveProcessBlendTree(
            buf, end, root & 0x3FFF, branches, leaves);
    } else if (root & 0x8000) {
        const EdgeAnimBlendLeaf* lf = leaves + (root & 0x3FFF);
        cur->type = 2;
        cur->ptr = (void*)lf;
        cur++;
        if (lf->flags & 1) {
            cur->type = 4;
            cur++;
        }
    }
    if (cur < end) cur->type = 0;
    edgeAnimProcessCommandList(ctx, buf, a6, a7, a8, a9, a10, 0);
}

extern float lbl_8054D098[8];
extern float lbl_805514A0;
extern float lbl_805514A4;
extern float lbl_805514A8;
extern float lbl_805514AC;
extern float lbl_805514B0;

// NONMATCHING: 91.9% load/store order and base register (same instructions)
extern "C" void fn_80421F14(void) {
    float* p = lbl_8054D098;
    float v0 = lbl_805514A0;
    float v1 = lbl_805514A4;
    float v4 = lbl_805514B0;
    float v2 = lbl_805514A8;
    float v3 = lbl_805514AC;
    p[0] = v0;
    p[1] = v1;
    p[2] = v2;
    p[3] = v3;
    p[4] = v4;
    p[5] = v4;
    p[6] = v1;
    p[7] = v1;
}

// NONMATCHING: 0.0% Quaternion slerp (paired singles). Logic: a is negated when dot < 0;
// linear blend when t[1] < |dot| (lerp with t[0]); otherwise a slerp. The original slerp branch evaluates
// acos/sin with the polynomial table at lbl_804A08B0 and rsqrte; here libm is used instead (not reproduced).
extern "C" float sinf(float x);
extern "C" float acosf(float x);
extern "C" float sqrtf(float x);

extern "C" void fn_80421F54(float* out, const float* a, const float* b, const float* t) {
    float dot = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
    float s = dot < 0.0f ? -1.0f : 1.0f;
    float ax = a[0] * s, ay = a[1] * s, az = a[2] * s, aw = a[3] * s;
    float ad = dot < 0.0f ? -dot : dot;
    float t0 = t[0];
    if (t[1] < ad) {
        out[0] = ax + (b[0] - ax) * t0;
        out[1] = ay + (b[1] - ay) * t0;
        out[2] = az + (b[2] - az) * t0;
        out[3] = aw + (b[3] - aw) * t0;
        return;
    }
    float theta = acosf(ad);
    float sn = sinf(theta);
    float w1 = sinf((1.0f - t0) * theta) / sn;
    float w2 = sinf(t0 * theta) / sn;
    out[0] = w1 * ax + w2 * b[0];
    out[1] = w1 * ay + w2 * b[1];
    out[2] = w1 * az + w2 * b[2];
    out[3] = w1 * aw + w2 * b[3];
}
