// CAM node records (0x24 bytes, allocated from the lbl_804A807C heap). Layout verified from the asm:
//   +0x00 vtable  +0x0A short (set to 0x1C by the constructor)  +0x18 void* payload  +0x20 long (-1 when created)
#include "LyN/lyn.h"

struct CAM_Node_ { void* vtbl; char pad4[6]; short f0a; char pad0c[0x0c]; void* f18; char pad1c[4]; long f20; };
struct CAM_Spec_ { char pad0[4]; void* f4; void* f8; };

extern char lbl_8044AE08[];                       // CAM node vtable
extern char lbl_804A807C[0x480];                  // heap manager

extern "C" void fn_80120F20(CAM_Node_* self);     // base constructor
extern "C" void fn_80120F5C(CAM_Node_* self);
extern "C" void fn_8012107C(CAM_Node_* self, long a, CAM_Node_* node, long b);
extern "C" void fn_801217E8(CAM_Node_* node, void* cur);
extern "C" long fn_801216E8(CAM_Node_* node, long h, void* cur);
extern "C" unsigned long fn_8002CCDC(long* h, long n, long f, long g);
extern "C" long fn_8003101C(void* loader, void* src, long* out, long x, long y, long z);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long* fn_802CC540(long);
extern void* lbl_8054DD80;                        // resource loader global

extern "C" CAM_Node_* fn_800B0494(CAM_Node_* self);   // defined below (callers are in address order, no inlining)

// NONMATCHING: 79% block layout (target branches beq to the alloc block, then b to the end) and p in r5 vs r3
extern "C" CAM_Node_* fn_800B04D8(void* value, CAM_Node_* node) {
    if (node != 0) {
    } else {
        unsigned long* p = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long size = 0x24;
        unsigned long k = 0;
        if (p != 0) k = p[*(unsigned long*)(heap + 0x388)];
        void* user = *(void**)(heap + k * 0x2c + 0x3c);
        node = (CAM_Node_*)fn_800400DC(heap, size, user);
        if (node != 0) node = fn_800B0494(node);
    }
    node->f18 = value;
    node->f20 = -1;
    return node;
}

extern "C" CAM_Node_* fn_800B0494(CAM_Node_* self) {
    fn_80120F20(self);
    self->vtbl = lbl_8044AE08;
    self->f0a = 0x1c;
    return self;
}

extern "C" CAM_Node_* fn_800B0574(void* unused, void* value, CAM_Node_* node) {
    return fn_800B04D8(value, node);
}

// NONMATCHING: 91% vtable pointer loaded into r5 instead of r12 before the virtual call
extern "C" void fn_800B0580(CAM_Node_* self, long on, long gate) {
    if (gate == 0) {
        fn_80120F5C(self);
        if (on != 0 && self != 0) {
            ((void (*)(void*, long))(*(void***)self)[2])(self, 1);
        }
    }
}

extern "C" void* fn_800B05E0(void* p, short n) {
    if (p != 0 && n > 0) fn_800403C4(lbl_804A807C, p);
    return p;
}

// NONMATCHING: 99% vtable pointer loaded into r7 instead of r12 (same register-choice issue as fn_800B0580)
extern "C" CAM_Node_* fn_800B0630(CAM_Node_* self, long a, long b, long c) {
    void** vt = *(void***)self;
    CAM_Node_* node = ((CAM_Node_* (*)(CAM_Node_*, long, long))vt[27])(self, a, c);
    fn_8012107C(self, a, node, b);
    node->f20 = self->f20;
    return node;
}

// Returns through CR0: the compare with 0x40 is kept as a second early return so the bltlr + cmpwi/blr shape matches.
extern "C" void fn_800B0698(CAM_Node_* self) {
    long v = self->f20;
    if (v < 0) return;
    if (v >= 0x40) return;
}

extern "C" long fn_800B06AC() {
    return 0x80;
}

// NONMATCHING: 96% vtable pointer loaded into r5 instead of r12 before the virtual call
extern "C" CAM_Node_* fn_800B06B4(CAM_Spec_* src) {
    long c;
    long out;
    c = fn_8003101C(lbl_8054DD80, src, &out, 0, 0, -1);
    if (c == 0) return 0;
    CAM_Node_* node = fn_800B04D8(src->f8, 0);
    c = fn_801216E8(node, c, src->f4);
    if (c == 0) {
        if (node != 0) ((void (*)(void*, long))(*(void***)node)[2])(node, 1);
        return 0;
    }
    node->f20 = fn_8002CCDC(&c, 2, 0, 0);
    fn_801217E8(node, src->f4);
    return node;
}
