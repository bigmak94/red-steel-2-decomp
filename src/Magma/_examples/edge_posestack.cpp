// Examples, mode edge: Sony EDGE pose stack (edgeAnimPoseStackPush = 100%, GetPose = 94.8% register allocation only).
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
