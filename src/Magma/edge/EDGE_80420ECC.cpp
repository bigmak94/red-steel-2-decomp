#include "mgm_mode_edge.h"
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
struct EdgeAnimPoseStack {
    unsigned long f0, f4, f8, fc, f10, f14;
    unsigned char* data;     // 0x18
    unsigned long cap;       // 0x1c
    unsigned char* hist;     // 0x20
    unsigned long histN;     // 0x24
    unsigned long stride;    // 0x28
    unsigned long off0;      // 0x2c
    unsigned long off1;      // 0x30
    unsigned long off2;      // 0x34
    unsigned long off3;      // 0x38
    unsigned long count;     // 0x3c
    unsigned long cur;       // 0x40
};
struct EdgeAnimPose { unsigned char* p[5]; };
// NONMATCHING: 94.8% register allocation of the index and pointer chain; logic verified
extern "C" int edgeAnimPoseStackGetPose(EdgeAnimPoseStack* s, EdgeAnimPose* out, unsigned long depth) {
    unsigned long cur = s->cur;
    unsigned char* data = s->data;
    unsigned long stride = s->stride;
    unsigned long idx;
    if (cur >= depth) idx = cur - depth;
    else idx = s->cap + cur - depth;
    unsigned long o0 = s->off0, o1 = s->off1, o3 = s->off3, o2 = s->off2;
    unsigned char* base = data + stride * idx;
    out->p[0] = base;
    unsigned char* a = base + o0;
    unsigned char* b = a + o1;
    unsigned char* c = b + o3;
    out->p[2] = a;
    out->p[1] = c;
    out->p[3] = c + o2;
    out->p[4] = b;
    return 0;
}
extern "C" void edgeAnimPoseStackPush(EdgeAnimPoseStack* s) {
    if (s->cur == s->cap - 1) s->cur = 0;
    else s->cur = s->cur + 1;
    unsigned long n = ++s->count;
    if (n < s->cap) return;
    unsigned long nxt = s->cur + 1;
    if (nxt == s->cap) nxt = 0;
    unsigned long k = n - s->cap;
    if (k >= s->histN) return;
    if (s->hist == 0) return;
    memcpy(s->hist + k * s->stride, s->data + nxt * s->stride, s->stride);
}
// Copies n quadwords (16 bytes each): 4 quadwords per unrolled pass, then the rest one at a time.
// NONMATCHING: 91% loop shape (original uses bdnz with a 4x unrolled body and subic-free counter); logic verified
extern "C" void _edgeAnimCopyQuadwords__FPvPCvUi(void* dst, const void* src, unsigned int n) {
    unsigned long* d = (unsigned long*)dst;
    const unsigned long* s = (const unsigned long*)src;
    if (n == 0) return;
    unsigned long groups = n >> 2;
    if (groups != 0) {
        do {
            d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
            d[4] = s[4]; d[5] = s[5]; d[6] = s[6]; d[7] = s[7];
            d[8] = s[8]; d[9] = s[9]; d[10] = s[10]; d[11] = s[11];
            d[12] = s[12]; d[13] = s[13]; d[14] = s[14]; d[15] = s[15];
            d += 16;
            s += 16;
        } while (--groups != 0);
        n &= 3;
        if (n == 0) return;
    }
    do {
        d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
        d += 4;
        s += 4;
    } while (--n != 0);
}
// Blend state of one blend call (arg 5): joint count at 0xc, user count at 0xe, user data offset at 0x28.
struct EdgeAnimBlendState {
    unsigned char pad0[0xc];
    unsigned short jointCount;   // 0xc
    unsigned short userCount;    // 0xe
    unsigned char pad1[0x18];
    unsigned long userOff;       // 0x28 (relative to this struct, +0x28 more)
};
extern "C" void edgeAnimBlendJointsLinear(void* out, unsigned char* outFlags, void* a, unsigned char* flagsA,
                                          void* b, unsigned char* flagsB, unsigned long count, float t);
extern "C" void edgeAnimBlendJointsRelative(void* out, unsigned char* outFlags, void* a, unsigned char* flagsA,
                                            void* ref, unsigned char* flagsR, unsigned long mode, unsigned long count, float t);
extern "C" void edgeAnimBlendUserLinear(float* out, unsigned char* outFlags, float* a, unsigned char* flagsA,
                                        float* b, unsigned char* flagsB, unsigned char* flagsC,
                                        unsigned long count, float t);
extern "C" void edgeAnimBlendUserRelative(float* out, unsigned char* outFlags, float* a, unsigned char* flagsA,
                                          float* ref, unsigned char* flagsR, unsigned char* flagsC,
                                          unsigned long mode, float t, unsigned long count);
// Inline copy of edgeAnimPoseStackGetPose for the blend (the original blend has the three lookups inlined).
static inline void edgeAnimPoseAt(EdgeAnimPoseStack* s, volatile EdgeAnimPose* out, unsigned long depth) {
    unsigned long cur = s->cur;
    unsigned long idx;
    if (cur >= depth) idx = cur - depth;
    else idx = s->cap + cur - depth;
    unsigned char* base = s->data + s->stride * idx;
    out->p[0] = base;
    unsigned char* a = base + s->off0;
    unsigned char* b = a + s->off1;
    unsigned char* c = b + s->off3;
    out->p[2] = a;
    out->p[1] = c;
    out->p[3] = c + s->off2;
    out->p[4] = b;
}
// Blends the poses at depths da (result), db and dc (inputs) of the pose stack. The blend mode selects linear
// (0x100) or relative blending (0x0, 0x10, 0x11); the flag word of each pose gates the per-component flag arrays.
// Result flags get bits 0-1 set.
// NONMATCHING: 81% stack layout of the three pose structs and register allocation of the flag bits; the logic is verified against the asm
extern "C" void edgeAnimBlendPose(EdgeAnimPoseStack* s, unsigned long da, unsigned long db, unsigned long dc,
                                  long mode, EdgeAnimBlendState* st, float t) {
    volatile EdgeAnimPose A, B, C;
    edgeAnimPoseAt(s, &A, da);
    edgeAnimPoseAt(s, (EdgeAnimPose*)&B, db);
    edgeAnimPoseAt(s, (EdgeAnimPose*)&C, dc);
    unsigned char* userC = st->userOff != 0 ? (unsigned char*)st + st->userOff + 0x28 : 0;
    unsigned long fC = *(unsigned long*)C.p[4];
    unsigned long fB = *(unsigned long*)B.p[4];
    unsigned long cB0 = fB & 1, cB1 = (fB >> 1) & 1;
    unsigned long cC0 = fC & 1, cC1 = (fC >> 1) & 1;
    long m;
    if (mode < 5) {
        if (mode < 3) {
            if (mode < 1) m = 0x100;
            else m = 0;
        } else {
            m = 0x10;
        }
    } else if (mode < 7) {
        m = 0x11;
    } else {
        m = 0x100;
    }
    if (m == 0x100) {
        edgeAnimBlendJointsLinear(A.p[0], A.p[1], B.p[0], cB0 ? B.p[1] : 0,
                                  C.p[0], cC0 ? C.p[1] : 0, st->jointCount, t);
        if (st->userCount != 0) {
            edgeAnimBlendUserLinear((float*)A.p[2], A.p[3], (float*)B.p[2], cB1 ? B.p[3] : 0,
                                    (float*)C.p[2], cC1 ? C.p[3] : 0, userC, st->userCount, t);
        }
    } else {
        edgeAnimBlendJointsRelative(A.p[0], A.p[1], B.p[0], cB0 ? B.p[1] : 0,
                                    C.p[0], cC0 ? C.p[1] : 0, m, st->jointCount, t);
        if (st->userCount != 0) {
            edgeAnimBlendUserRelative((float*)A.p[2], A.p[3], (float*)B.p[2], cB1 ? B.p[3] : 0,
                                      (float*)C.p[2], cC1 ? C.p[3] : 0, userC, m, t, st->userCount);
        }
    }
    *(unsigned long*)A.p[4] |= 3;
}
