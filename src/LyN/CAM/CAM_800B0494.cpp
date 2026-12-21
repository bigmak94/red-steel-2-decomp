// CAM node records (0x24 bytes, allocated from the lbl_804A807C heap). Layout verified from the asm:
//   +0x00 vtable  +0x0A short (set to 0x1C by the constructor)  +0x18 void* payload  +0x20 long (-1 when created)
#include "LyN/lyn.h"

struct CAM_Node_ { void* vtbl; char pad4[6]; short f0a; char pad0c[0x0c]; void* f18; char pad1c[4]; long f20; };
// Virtual view of a node (vtable slots at 8 + 4*index): slot 0 = Destroy(flag), slot 25 = duplicate.
struct CAM_VNode_ {
    virtual void Destroy(long flag);
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual CAM_Node_* Duplicate(long a, long c);
};
struct CAM_Spec_ { char pad0[4]; void* f4; void* f8; };

extern char lbl_8044AE08[];                       // CAM node vtable
extern char lbl_804A807C[0x480];                  // heap manager

extern "C" void fn_80120F20(CAM_Node_* self);     // base constructor
extern "C" void fn_80120F5C(CAM_Node_* self, long on);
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

extern "C" CAM_Node_* fn_800B04D8(void* value, CAM_Node_* node) {
    CAM_Node_* p;
    if (node) {
        p = node;
    } else {
        unsigned long* tab = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx = tab ? tab[*(unsigned long*)(heap + 0x388)] : 0;
        void* user = *(void**)(heap + idx * 0x2c + 0x3c);
        p = (CAM_Node_*)fn_800400DC(heap, 0x24, user);
        if (p) p = fn_800B0494(p);
    }
    p->f18 = value;
    p->f20 = -1;
    return p;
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

extern "C" void fn_800B0580(CAM_Node_* self, long on, long gate) {
    if (gate == 0) {
        fn_80120F5C(self, on);
        if (on != 0 && self != 0) {
            ((CAM_VNode_*)self)->Destroy(1);
        }
    }
}

extern "C" void* fn_800B05E0(void* p, short n) {
    if (p != 0 && n > 0) fn_800403C4(lbl_804A807C, p);
    return p;
}

extern "C" CAM_Node_* fn_800B0630(CAM_Node_* self, long a, long b, long c) {
    CAM_Node_* node = ((CAM_VNode_*)self)->Duplicate(a, c);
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

extern "C" CAM_Node_* fn_800B06B4(CAM_Spec_* src) {
    long c;
    long out;
    c = fn_8003101C(lbl_8054DD80, src, &out, 0, 0, -1);
    if (c == 0) return 0;
    CAM_Node_* node = fn_800B04D8(src->f8, 0);
    c = fn_801216E8(node, c, src->f4);
    if (c == 0) {
        if (node != 0) ((CAM_VNode_*)node)->Destroy(1);
        return 0;
    }
    node->f20 = fn_8002CCDC(&c, 2, 0, 0);
    fn_801217E8(node, src->f4);
    return node;
}
