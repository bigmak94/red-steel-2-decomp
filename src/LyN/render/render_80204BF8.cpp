// K3D shadow renderers (0x80204BF8-0x80205F84, part of the renderer TU).
// Class layout (K3D_renderer base, then the derived classes):
//   +0x00 vptr, +0x08 long 1, +0x0C long 1, +0x10 flags (0x64801002 + class bits), +0x14 pass/size word,
//   +0x45..+0x47 byte flags (Basic).
// lbl_8054E178 = K3D_S (render root), lbl_804A807C = K3D heap, lbl_8054E078 = current shadow stack node,
// lbl_8054E07C = shadow serial counter.
#include "LyN/lyn.h"

struct K3D_ApplyShadowIO_;
struct K3D_SdwNode_;
struct K3D_SdwLimits_;
struct K3D_SdwBox_;
struct MTH_tt_TrMatrix_;

extern char __vt__24K3D_renderer_ApplyShadow[];
extern char __vt__24K3D_renderer_BasicShadow[];
extern char __vt__18K3D_renderer_Basic[];
extern char __vt__23K3D_renderer_FillShadow[];
extern char lbl_8045ECD0[];                 // vtable of K3D_renderer_BasicTransparency
extern char lbl_804A807C[0x480];            // K3D heap manager
extern void* lbl_8054E178;                  // K3D_S render root
extern void* lbl_8054E078;                  // shadow stack node
extern unsigned long lbl_8054E07C;          // shadow serial counter (reset by ReleaseShadowStack)
extern float lbl_8054F0DC;                  // 0.5f
extern float lbl_8054F238;                  // 0.0001f
extern unsigned long ABGR_gau32_LinearTable[256];
extern void* lbl_8054DBD8;
extern "C" void fn_80010CE0(float* out, const void* a, const void* b);
extern "C" long b_Contains__18K3D_ShadowInstanceFP18K3D_VisualInstance(void* self, void* inst);
extern "C" void ABGR_U32_MulComp__FPUlfUc(unsigned long* p, float f, unsigned char shift);

extern "C" void __ct__12K3D_rendererFUl(void* self, unsigned long mask);
extern "C" void* __ct__24K3D_renderer_BasicShadowFUl(void* self, unsigned long mask);
extern "C" void fn_80025028(void* o);
extern "C" long fn_80025094(void* o, long stride, long cap, long dyn);
extern "C" void fn_80025120(void* o);
extern "C" void fn_8020AC14(void* self);
extern "C" void fn_8020AC94(void* self);
extern "C" void fn_8020F354(void* self, long arg);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80205A30();

#define OFF(T, p, o) (*(T*)((char*)(p) + (o)))
// Virtual slot n is at vtable offset 4*n (the vptr is the first word of the object).
#define VSLOT(o, n) ((*(void***)(o))[n])

struct K3D_SdwStack_ {
    unsigned long cap;          // 0x00
    unsigned long count;        // 0x04
    void* entries;              // 0x08
};

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_802AB9F8(void* dst, const void* src, unsigned long n);
extern "C" void* memset_generic(void* p, long c, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" float fn_80016250(float f);
extern "C" void fn_80025170(void* o);
extern "C" void* po_GetGOM__13K3D_geometricF8GOM_TypeUl(void* self, long type, unsigned long flags);
extern "C" void fn_8029B41C(void* k3d, void* id);
extern "C" void DisplayShadowsOnInstance__24K3D_renderer_ApplyShadowFP18K3D_VisualInstance(K3D_ApplyShadowIO_* self, void* inst);
extern "C" long e_ShadowMode__24K3D_renderer_ApplyShadowFP18K3D_VisualInstancePQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_RQ224K3D_renderer_ApplyShadow9SdwLimitsP10MTH_tt_BoxRUl(K3D_ApplyShadowIO_* self, void* inst, K3D_SdwNode_* ent, K3D_SdwLimits_* lim, K3D_SdwBox_* box, unsigned long* out);
extern "C" void fn_802054B8(void* self, void* inst, K3D_SdwNode_* ent, unsigned long mode, MTH_tt_TrMatrix_* trm, float* Aptr, float* Bptr, unsigned long* out);
extern "C" long ShadowBefore__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_PQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(void* a, void* b);
extern "C" void CheckShadowStack__24K3D_renderer_BasicShadowFv();
extern "C" void* __ct__18K3D_renderer_BasicFv(void* self);
extern "C" void* __ct__30K3D_renderer_BasicTransparencyFv(void* self);
extern "C" void MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(void* out, const void* m, const void* in);
extern "C" float MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(const void* a, const void* b);
extern "C" void fn_80015FD4(float* out, const float* in, float s);
extern "C" float fn_800D65D8(float x);
extern "C" void fn_80025230(void* o, void* rec);

// Dummy class with virtual slots only: a virtual call through it loads the vptr and slot into r12.
struct K3D_VDummy_ {
    virtual void f0();
    virtual long f1(void* a);   // slot 0x0C (RenderPass)
    virtual void f2();
    virtual void* f3();         // slot 0x14 (DisplayShadowsOnInstance)
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(void* a);   // slot 0x2c (DrawElement)
    virtual void f10();
    virtual void f11();
    virtual void f12(void* a, void* b);   // slot 0x38 (DrawElement)
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16(void* a);            // slot 0x48 (DisplayShadowsOnInstance)
};

// Common header of every shadow renderer object.
struct K3D_rendObj_ {
    void** vptr;                // 0x00
    char p04[4];                // 0x04
    long w08;                   // 0x08
    long w0c;                   // 0x0C
    unsigned long w10;          // 0x10
    unsigned long w14;          // 0x14
    char p18[0x2d];             // 0x18
    unsigned char b45;          // 0x45
    unsigned char b46;          // 0x46
    unsigned char b47;          // 0x47
};

// ApplyShadow data members used by e_ShadowMode / DisplayShadowsOnInstance: the record IO buffer (data +0x48, stride +0x4c, count +0x54).
struct K3D_ApplyShadowIO_ : K3D_rendObj_ {
    char* data48;               // 0x48
    unsigned long stride4c;     // 0x4C
    unsigned long cap50;        // 0x50
    unsigned long count54;      // 0x54
};

// ApplyShadow: BasicShadow + an IO buffer at 0x48 (0x14 bytes) and two words at 0x64 / 0x68.
struct K3D_ApplyShadow_ : K3D_rendObj_ {
    char buf48[0x1c];           // 0x48 (IO buffer, then 0x64)
};

struct K3D_ShadowNode_ {
    char p00[4];
    unsigned long w04;          // 0x04: cleared by ClearShadowStack
    void* p08;                  // 0x08: heap block freed with the node
};

struct K3D_SdwObj_ {
    char p00[0xd0];
    unsigned long flags;        // 0xD0
    char pd4[0x14c - 0xd4];
    unsigned char b14c;         // 0x14C
};
// Shadow stack entry (K3D_renderer_BasicShadow::DD_tdst_ShadowStackNode_, 0x78 bytes).
// The implicit copy assignment copies it member by member: +4 block of 9 words, four vectors, five floats,
// then +0x6C word, +0x70 byte (priority), +0x74 serial.
struct K3D_SdwBlock_ { float f[9]; };
struct K3D_SdwVec_ { float f[3]; };
struct K3D_SdwNode_ {
    K3D_SdwObj_* obj;           // 0x00 shadow object (flags +0xD0, byte +0x14C)
    K3D_SdwBlock_ b04;          // 0x04 position 0x04, box 0x10..0x24
    K3D_SdwVec_ v28;            // 0x28
    K3D_SdwVec_ v34;            // 0x34 direction
    K3D_SdwVec_ v40;            // 0x40 projection axis U
    K3D_SdwVec_ v4c;            // 0x4C projection axis V
    float f58;                  // 0x58 U scale
    float f5c;                  // 0x5C V scale
    float f60;                  // 0x60 depth scale
    float f64;                  // 0x64 intensity
    float f68;                  // 0x68
    unsigned long w6c;          // 0x6C colour
    unsigned char b70;          // 0x70 priority
    unsigned long w74;          // 0x74 serial
};

extern "C" void* __ct__24K3D_renderer_ApplyShadowFv(void* self) {
    __ct__24K3D_renderer_BasicShadowFUl(self, 0x23);
    K3D_ApplyShadow_* s = (K3D_ApplyShadow_*)self;
    s->vptr = (void**)__vt__24K3D_renderer_ApplyShadow;
    fn_80025028(&s->buf48);
    *(long*)((char*)self + 0x64) = 0;
    *(long*)((char*)self + 0x68) = 1;
    s->w10 |= 0x40000;
    fn_80025094(&s->buf48, 0x3c, 4, 0);
    return self;
}

extern "C" void* __dt__24K3D_renderer_BasicShadowFv(void* self, short del) {
    if (self != 0) {
        *(void***)self = (void**)__vt__24K3D_renderer_BasicShadow;
        ((K3D_VDummy_*)self)->f4();   // target slot at 0x18 (dummy class: f_k at (k+2)*4)
        fn_8020F354(self, 0);
        if (del > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

extern "C" void Destroy__24K3D_renderer_ApplyShadowFv(void* self) {
    fn_80025120((char*)self + 0x48);
    fn_8020AC14(self);
}

// K3D_S flag word 0x41c: bit 0x40 = transparency pass.
extern "C" void StartOpaquePass__24K3D_renderer_ApplyShadowFv() {
    unsigned long* f = (unsigned long*)((char*)lbl_8054E178 + 0x41c);
    *f &= 0xffffffbfU;
}

extern "C" void StartTransparencyPass__24K3D_renderer_ApplyShadowFv() {
    unsigned long* f = (unsigned long*)((char*)lbl_8054E178 + 0x41c);
    *f |= 0x40;
}

extern "C" void RenderPass__24K3D_renderer_ApplyShadowFP14K3D_RenderList(void* self, void* list) {
    if (OFF(unsigned long, list, 8) == 0) return;
    void* node = lbl_8054E078;
    if (node == 0) return;
    if (OFF(unsigned long, node, 4) == 0) return;
    OFF(void*, lbl_8054E178, 0x104) = self;
    ((K3D_VDummy_*)self)->f6();
    unsigned long off;
    unsigned long n = OFF(unsigned long, list, 8);
    void* el;
    unsigned long i;
    i = 0;
    off = 0;
    for (; i < n; ) {
        el = *(void**)((char*)OFF(void*, list, 4) + off);
        if (((K3D_VDummy_*)self)->f1(el) != 0) {
            DisplayShadowsOnInstance__24K3D_renderer_ApplyShadowFP18K3D_VisualInstance((K3D_ApplyShadowIO_*)self, el);
        }
        i++;
        off += 4;
    }
    ((K3D_VDummy_*)self)->f7();
}

struct K3D_DrawInfo_ {
    unsigned long flags;        // 0x00 bit 0 = transparent
    float f;                    // 0x04 opacity
    long w8;
    long wc;
};

// DrawElement: walks the material's pass items (+0xC array, +2 count); the first item that passes the
// transparency test draws its shadows through virtual slot 14 and returns.
extern "C" void DrawElement__24K3D_renderer_ApplyShadowFUlP19K3D_material_atomic(void* self, unsigned long id, void* mat) {
    unsigned long count = OFF(unsigned short, mat, 2);
    for (unsigned long i = 0; i < count; i++) {
        void* item = ((void**)OFF(void*, mat, 0xc))[i];
        if (OFF(unsigned long, item, 4) & 1) continue;
        if ((OFF(unsigned long, self, 0x14) & OFF(unsigned long, item, 0x14)) == 0) continue;
        K3D_DrawInfo_ info;
        memset(&info, 0, 0x10);
        ((K3D_VDummy_*)item)->f9(&info);
        long trans;
        long flag;
        flag = info.flags & 1;
        OFF(unsigned long, self, 0x64) = flag;
        char* ks = (char*)lbl_8054E178;
        trans = (OFF(unsigned long, ks, 0x41c) & 0x40) == 0x40;
        if (trans == flag) {
            // fall through: the draw path
        } else {
            if (flag == 0) return;
            if (0.0f == info.f) return;
        }
        unsigned long m = 0;
        if (OFF(unsigned long, ks, 0x418) & 4) {
            if ((OFF(unsigned short, mat, 0) & 0x80) == 0) m = 1;
        }
        OFF(unsigned long, self, 0x68) = m;
        OFF(void*, lbl_8054E178, 0x458) = item;
        ((K3D_VDummy_*)self)->f12(mat, item);
        fn_8029B41C(lbl_8054E178, (void*)id);
        return;
    }
}

// Limits of the shadow batch being built (K3D_renderer_ApplyShadow::SdwLimits, 0x28 bytes).
struct K3D_SdwLimits_ {
    unsigned char b0;           // 0x00 object byte 0x14C
    unsigned char b1;           // 0x01 entry priority
    char pad02[2];
    unsigned long w4;           // 0x04 object flags & 0x48000000
    long w8;                    // 0x08 count
    unsigned long wc;           // 0x0C
    unsigned long w10;          // 0x10 colour
    long w14;                   // 0x14 valid
    unsigned long w18;          // 0x18
    MTH_tt_Vector3 v1c;         // 0x1C direction
};
struct K3D_SdwMatrix_ { float m[16]; };
struct K3D_SdwBox_ { float f00, f04, f08, f0c, f10, f14, f18, f1c, f20, f24; };       // MTH_tt_Box (0x28 bytes)

// DisplayShadowsOnInstance: one shadow per entry of the shadow stack (count +4, array +8, stride 0x78).
// NONMATCHING: 98.6% register order: the target colours the hoisted &lim.v1c pointer first (r31, then count, ent, p28);
// ours colours it after p28 (r28). Frame, call shape and every offset match.
extern "C" void DisplayShadowsOnInstance__24K3D_renderer_ApplyShadowFP18K3D_VisualInstance(K3D_ApplyShadowIO_* self, void* inst) {
    char* stk = (char*)lbl_8054E078;
    unsigned long count = OFF(unsigned long, stk, 4);
    K3D_SdwNode_* ent = (K3D_SdwNode_*)OFF(char*, stk, 8);
    char* p28 = 0;
    unsigned long boxDone;
    unsigned long built;
    K3D_SdwBox_ box;
    K3D_SdwMatrix_ A;
    K3D_SdwMatrix_ B;
    K3D_SdwLimits_ lim;
    boxDone = 0;
    built = 0;
    if (OFF(void*, inst, 0xf0) != 0) {
        void* o = OFF(void*, inst, 0xbc);
        void* g = ((K3D_VDummy_*)o)->f3();
        if (g != 0) {
            if (po_GetGOM__13K3D_geometricF8GOM_TypeUl(g, 2, 0) != 0) {
                p28 = (char*)OFF(void*, inst, 0xf0) + 8;
            }
        }
    }
    if (p28 == 0) p28 = (char*)inst + 0x28;
    while (count-- != 0) {
        long mode = e_ShadowMode__24K3D_renderer_ApplyShadowFP18K3D_VisualInstancePQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_RQ224K3D_renderer_ApplyShadow9SdwLimitsP10MTH_tt_BoxRUl(self, inst, ent, &lim, &box, &boxDone);
        switch (mode) {
        case 2: {
            if (self->count54 != 0) {
                void* o = OFF(void*, inst, 0xbc);
                ((K3D_VDummy_*)o)->f16(inst);
                fn_80025170(&self->data48);
            }
            lim.wc = 0;
            lim.w18 = 0;
            lim.w14 = 1;
        }
        /* fall through */
        case 1: {
            fn_802054B8(self, inst, ent, lim.w10, (MTH_tt_TrMatrix_*)p28, A.m, B.m, &built);
            K3D_SdwObj_* obj = ent->obj;
            unsigned long w3 = obj->flags;
            unsigned char b5 = ent->b70;
            unsigned char b4 = obj->b14c;
            lim.b0 = b4;
            lim.b1 = b5;
            lim.w4 = w3 & 0x48000000;
            lim.wc = lim.wc + lim.w8;
            if (lim.w14 != 0) {
                lim.w18 = lim.w18 + 1;
            }
            MTH_M_VecCopy(&lim.v1c, (MTH_tt_Vector3*)&ent->v34);
        }
        break;
        }
        ent++;
    }
    if (self->count54 != 0) {
        void* o = OFF(void*, inst, 0xbc);
        ((K3D_VDummy_*)o)->f16(inst);
        fn_80025170(&self->data48);
    }
}

extern "C" void ABGR_U32_MulComp__FPUlfUc(unsigned long* p, float f, unsigned char shift) {
    unsigned long v;
    unsigned long mask = 0xff << shift;
    v = *p;
    unsigned long c = (v & mask) >> shift;
    c &= 0xff;
    unsigned long r = (long)(f * (float)c + lbl_8054F0DC);
    *p = (v & ~mask) | ((r & 0xff) << shift);
}

// Object with a non-virtual leading word: the vptr sits at +4 (slot k at 8 + 4*k).
struct K3D_PadBase_ { long pad; };
struct K3D_V4Dummy_ : K3D_PadBase_ {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14(void* a, void* b);   // slot 0x40 (box of the instance)
};

// ShadowMode: classifies one entry against the instance box (0 = skip, 1 = draw now, 2 = pending).
// lim = SdwLimits (+0 byte, +1 byte, +4 word, +8 count, +0xc, +0x10 value, +0x14 valid, +0x18), box = MTH_tt_Box.
extern "C" long e_ShadowMode__24K3D_renderer_ApplyShadowFP18K3D_VisualInstancePQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_RQ224K3D_renderer_ApplyShadow9SdwLimitsP10MTH_tt_BoxRUl(K3D_ApplyShadowIO_* self, void* inst, K3D_SdwNode_* ent, K3D_SdwLimits_* lim, K3D_SdwBox_* box, unsigned long* out) {
    if ((ent->obj->flags & 0x1000) != 0) {
        if (b_Contains__18K3D_ShadowInstanceFP18K3D_VisualInstance(ent->obj, inst) != 0) return 0;
    }
    if (*out == 0) {
        K3D_V4Dummy_* y = (K3D_V4Dummy_*)OFF(void*, OFF(void*, inst, 0xbc), 0x14);
        y->f14((char*)inst + 0x28, box);
        *out = 1;
    }
    if (ent->b04.f[3] > box->f18) return 0;
    if (ent->b04.f[4] > box->f1c) return 0;
    if (ent->b04.f[6] < box->f0c) return 0;
    if (ent->b04.f[7] < box->f10) return 0;
    if (ent->b04.f[8] < box->f14) return 0;
    if (ent->b04.f[5] > box->f20) return 0;
    lbl_8054DBD8 = ABGR_gau32_LinearTable;
    if (ent->obj->flags & 0x04000000) {
        lim->w8 = 4;
        lim->w10 = ent->w6c;
    } else {
        lim->w8 = 3;
        lim->w10 = ent->w6c;
        ABGR_U32_MulComp__FPUlfUc(&lim->w10, ent->f64, 24);
        ABGR_U32_MulComp__FPUlfUc(&lim->w10, ent->f64, 16);
        ABGR_U32_MulComp__FPUlfUc(&lim->w10, ent->f64, 8);
    }
    lim->w14 = 1;
    unsigned long cnt = self->count54;
    for (unsigned long i = 0; i < cnt; i++) {
        char* el = self->data48 + i * self->stride4c;
        if (lim->w10 == OFF(unsigned long, el, 0x38)) {
            lim->w14 = 0;
            break;
        }
    }
    if (self->count54 != 0) {
        if ((signed char)ent->b70 == (signed char)lim->b1 && (ent->obj->flags & 0x48000000) == lim->w4 && ent->obj->b14c == lim->b0) {
            unsigned long gate = 0;
            if (lim->wc + lim->w8 <= 0xd && lim->w18 + (lim->w14 != 0) <= 4) gate = 1;
            if (gate) {
                float t[3];
                fn_80010CE0(t, &ent->v34, &lim->v1c);
                unsigned long z = fn_80016250(t[0]) <= lbl_8054F238;
                if (z) z = fn_80016250(t[1]) <= lbl_8054F238;
                if (z) z = fn_80016250(t[2]) <= lbl_8054F238;
                if (z) goto RET1;
            }
        }
    }
    lim->w8 -= 2;
    return 2;
RET1:
    return 1;
}

// AddShadowToDisplay (R4 name, position-inferred): builds the projection record of one shadow for this
// instance and appends it to the renderer's record buffer (+0x48).
//  * First call for the instance (*built == 0): A = instance matrix (trm+0 when trm->flags & 1, else trm+0x40)
//    with the translation from trm+0x80; B = its inverse rotation (3x3 transpose, w column 0, w row = -T
//    rotated by the transpose, then the w column replaced by its safe reciprocal = 0); *built = 1.
//  * rec.u = U' (B * ent.U * ent.uscale), rec.u0 = ent.uscale * dot(U, A.T - ent.pos) + 0.5; same for V;
//    W (depth) only when the shadow object has flag 0x04000000: scale -ent.f60, w0 = 1 - f60 * dot(W, d).
//  * self+0x6C = normalised shadow direction (negated unless the instance has flag 0x8 at +0xC4).
// Shadow record pushed to the IO buffer: 0x3C bytes.
struct K3D_SdwRec_ {
    K3D_SdwNode_* ent;          // 0x00
    unsigned long tex;          // 0x04 texture (per-serial table in K3D_S for flag-8 shadows, else obj+0x11C)
    MTH_tt_Vector3 u;           // 0x08
    float u0;                   // 0x14
    MTH_tt_Vector3 v;           // 0x18
    float v0;                   // 0x24
    MTH_tt_Vector3 w;           // 0x28
    float w0;                   // 0x34
    unsigned long mode;         // 0x38
};
struct MTH_tt_TrMatrix_ {
    float m[16];                // 0x00
    float m2[16];               // 0x40
    MTH_tt_Vector3 t;           // 0x80
    unsigned long flags;        // 0x8C
};
// NONMATCHING: 96.8% logic verified; only the scheduling / FPR choice of the asm matrix copy (A = TrMatrix) differs:
// the target keeps the 0.0f / 1.0f constants out of the asm block (f1/f0 are the asm temporaries there).
extern "C" void fn_802054B8(void* pself, void* inst, K3D_SdwNode_* ent, unsigned long mode, MTH_tt_TrMatrix_* trm, float* A, float* B, unsigned long* built) {
    MTH_tt_Vector3 d;
    K3D_SdwRec_ rec;
    rec.ent = ent;
    rec.mode = mode;
    if (ent->obj->flags & 0x8) {
        rec.tex = *(unsigned long*)((char*)lbl_8054E178 + 0x1abcc + ent->w74 * 4);
    } else {
        rec.tex = OFF(unsigned long, ent->obj, 0x11c);
    }
    if (*built == 0) {
        register const float* src;
        if (trm->flags & 1) {
            src = trm->m;
        } else {
            src = trm->m2;
        }
        register float* a = A;
        register float* b = B;
        register float* bt = &B[12];
        register const MTH_tt_TrMatrix_* t = trm;
        register float m0, m6, m7, ty, tx, m1, m2, m3, m4, m5;
        asm {
            psq_l m6, 0x30(src), 0, 0
            psq_l m7, 0x38(src), 0, 0
            psq_st m6, 0x30(a), 0, 0
            psq_l m0, 0x00(src), 0, 0
            psq_l m1, 0x08(src), 0, 0
            psq_l m2, 0x10(src), 0, 0
            psq_l m3, 0x18(src), 0, 0
            psq_l m4, 0x20(src), 0, 0
            psq_l m5, 0x28(src), 0, 0
            lfs tx, 0x80(t)
            lfs ty, 0x84(t)
            psq_st m7, 0x38(a), 0, 0
            lfs m7, 0x88(t)
            psq_st m0, 0x00(a), 0, 0
            psq_st m1, 0x08(a), 0, 0
            psq_st m2, 0x10(a), 0, 0
            psq_st m3, 0x18(a), 0, 0
            psq_st m4, 0x20(a), 0, 0
            psq_st m5, 0x28(a), 0, 0
            stfs tx, 0x30(a)
            stfs ty, 0x34(a)
            stfs m7, 0x38(a)
        }
        B[3] = 0.0f;
        B[7] = 0.0f;
        B[11] = 0.0f;
        B[15] = 1.0f;
        // B rotation = transpose of A's 3x3; B translation = -A.T (rotated by the call below).
        register float x0, x1, x2, x3;
        asm {
            psq_l x0, 0x00(a), 0, 0
            psq_l x1, 0x10(a), 0, 0
            psq_l x2, 0x08(a), 0, 0
            ps_merge00 x3, x0, x1
            ps_merge11 x1, x0, x1
            psq_st x3, 0x00(b), 0, 0
            psq_l x0, 0x18(a), 0, 0
            psq_st x1, 0x10(b), 0, 0
            ps_merge00 x3, x2, x0
            psq_l x0, 0x20(a), 0, 0
            psq_st x3, 0x20(b), 0, 0
            ps_merge11 x1, x0, x0
            psq_l x2, 0x28(a), 0, 0
            stfs x2, 0x28(b)
            stfs x0, 0x08(b)
            stfs x1, 0x18(b)
            psq_l x0, 0x30(a), 0, 0
            ps_neg x0, x0
            psq_st x0, 0(bt), 0, 0
            lfs x0, 0x38(a)
            fneg x0, x0
            stfs x0, 0x38(b)
        }
        MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(bt, B, bt);
        B[3] = fn_800D65D8(B[3]);
        B[7] = fn_800D65D8(B[7]);
        B[11] = fn_800D65D8(B[11]);
        *built = 1;
    }
    fn_80010CE0(&d.x, &A[12], &ent->b04);
    rec.u0 = ent->f58 * MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&ent->v40, &d) + 0.5f;
    rec.v0 = ent->f5c * MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&ent->v4c, &d) + 0.5f;
    if (ent->obj->flags & 0x04000000) {
        rec.w0 = -ent->f60 * MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&ent->v28, &d) + 1.0f;
        MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(&d, B, &ent->v28);
        fn_80015FD4(&d.x, &d.x, -ent->f60);
        rec.w.x = d.x;
        rec.w.y = d.y;
        rec.w.z = d.z;
    }
    MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(&d, B, &ent->v40);
    fn_80015FD4(&d.x, &d.x, ent->f58);
    rec.u.x = d.x;
    rec.u.y = d.y;
    rec.u.z = d.z;
    MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(&d, B, &ent->v4c);
    fn_80015FD4(&d.x, &d.x, ent->f5c);
    rec.v.x = d.x;
    rec.v.y = d.y;
    rec.v.z = d.z;
    {
        register MTH_tt_Vector3* pd = &d;
        register const K3D_SdwVec_* ps = &ent->v34;
        register float n2, sq;
        asm {
            psq_l n2, 0(ps), 0, 0
            psq_st n2, 0(pd), 0, 0
            ps_mul sq, n2, n2
            psq_l n2, 8(ps), 1, 0
            psq_st n2, 8(pd), 1, 0
            lfs n2, 8(pd)
            ps_madd n2, n2, n2, sq
            ps_sum0 n2, n2, sq, sq
        }
        if (0.0f != n2) {
            register float three = 3.0f;
            register float half = 0.5f;
            register float rr, r, inv;
            asm {
                frsqrte r, n2
                fmuls rr, r, r
                fmuls half, r, half
                fnmsubs rr, rr, n2, three
                fmuls inv, rr, half
            }
            fn_80015FD4(&d.x, &d.x, inv);
        } else {
            d.z = 0.0f;
            d.y = 0.0f;
            d.x = 0.0f;
        }
    }
    if (OFF(unsigned long, inst, 0xc4) & 0x8) {
        OFF(float, pself, 0x6c) = d.x;
        OFF(float, pself, 0x70) = d.y;
        OFF(float, pself, 0x74) = d.z;
    } else {
        OFF(float, pself, 0x6c) = -d.x;
        OFF(float, pself, 0x70) = -d.y;
        OFF(float, pself, 0x74) = -d.z;
    }
    fn_80025230((char*)pself + 0x48, &rec);
}

extern "C" void* __ct__18K3D_renderer_BasicFv(void* self) {
    __ct__12K3D_rendererFUl(self, 0xffffffff);
    K3D_rendObj_* s = (K3D_rendObj_*)self;
    s->vptr = (void**)__vt__18K3D_renderer_Basic;
    s->b45 = 0;
    s->b46 = 0;
    s->b47 = 0;
    s->w14 = 0x2000;
    s->w08 = 1;
    s->w0c = 1;
    s->w10 = 0x64801002;
    return self;
}

extern "C" long fn_802058C4(void*) {
    return 1;
}

extern "C" void fn_802058CC(void*) {
}

extern "C" void* __dt__18K3D_renderer_BasicFv(void* self, short del) {
    if (self != 0) {
        *(void***)self = (void**)__vt__18K3D_renderer_Basic;
        ((K3D_VDummy_*)self)->f4();   // virtual slot 0x18 (see __dt__24K3D_renderer_BasicShadowFv)
        fn_8020F354(self, 0);
        if (del > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

extern "C" void* __ct__24K3D_renderer_BasicShadowFUl(void* self, unsigned long mask) {
    __ct__12K3D_rendererFUl(self, mask);
    K3D_rendObj_* s = (K3D_rendObj_*)self;
    s->vptr = (void**)__vt__24K3D_renderer_BasicShadow;
    s->w14 = 0x82008;
    s->w08 = 1;
    s->w0c = 1;
    s->w10 = 0x64801002;
    return self;
}

extern "C" void DestroyShadowStack__24K3D_renderer_BasicShadowFv(void* self) {
    fn_80205A30();
    if (lbl_8054E078 != 0) {
        K3D_ShadowNode_* n = (K3D_ShadowNode_*)lbl_8054E078;
        fn_800403C4(lbl_804A807C, n->p08);
        fn_800403C4(lbl_804A807C, lbl_8054E078);
        lbl_8054E078 = 0;
    }
}

extern "C" void ReleaseShadowStack__24K3D_renderer_BasicShadowFP5K3D_S(void* self, void* s) {
    fn_8020AC94(self);
    lbl_8054E07C = 0;
    fn_80205A30();
}

extern "C" void fn_80205A30() {
    K3D_ShadowNode_* n = (K3D_ShadowNode_*)lbl_8054E078;
    if (n == 0) return;
    n->w04 = 0;
}

// Grows the shadow stack by 10 entries (0x78 bytes each) when full; first call allocates it.
// Note: the first allocation only clears cap*4 bytes of the cap*0x78 entry array (engine quirk).
#define SDW_STACK ((K3D_SdwStack_*)lbl_8054E078)
extern "C" void CheckShadowStack__24K3D_renderer_BasicShadowFv() {
    if (lbl_8054E078 == 0) {
        lbl_8054E078 = fn_8001CBD8(lbl_804A807C, 0xc);
        SDW_STACK->cap = 10;
        SDW_STACK->count = 0;
        SDW_STACK->entries = fn_8001CBD8(lbl_804A807C, SDW_STACK->cap * 0x78);
        memset_generic(SDW_STACK->entries, 0, SDW_STACK->cap * 4);
    } else if (SDW_STACK->count == SDW_STACK->cap) {
        SDW_STACK->cap += 10;
        SDW_STACK->entries = fn_800404E8(lbl_804A807C, SDW_STACK->entries, SDW_STACK->cap * 0x78);
        memset_generic((char*)SDW_STACK->entries + SDW_STACK->count * 0x78, 0, 0x4b0);
    }
}

// Comparator for the shadow sort: 0 or 1 (or a flag word) by the object flags, then the 0x14C byte,
// then flag bits, then the float fields 0x34/0x38/0x3c, then the 0x6C word and the 0xD0 flags.
extern "C" long ShadowBefore__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_PQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(void* pa, void* pb) {
    K3D_SdwNode_* a = (K3D_SdwNode_*)pa;
    K3D_SdwNode_* b = (K3D_SdwNode_*)pb;
    if ((a->obj->flags & 0x80000) != (b->obj->flags & 0x80000)) return a->obj->flags & 0x80000;
    if (a->obj->b14c != b->obj->b14c) return a->obj->b14c < b->obj->b14c;
    if ((a->obj->flags & 0x08000000) != (b->obj->flags & 0x08000000)) return a->obj->flags & 0x08000000;
    if ((a->obj->flags & 0x40000000) != (b->obj->flags & 0x40000000)) return a->obj->flags & 0x40000000;
    if ((signed char)a->b70 != (signed char)b->b70) return (signed char)a->b70 < (signed char)b->b70;
    if (fn_80016250(a->v34.f[0] - b->v34.f[0]) > lbl_8054F238) return a->v34.f[0] < b->v34.f[0];
    if (fn_80016250(a->v34.f[1] - b->v34.f[1]) > lbl_8054F238) return a->v34.f[1] < b->v34.f[1];
    if (fn_80016250(a->v34.f[2] - b->v34.f[2]) > lbl_8054F238) return a->v34.f[2] < b->v34.f[2];
    if (a->w6c != b->w6c) return a->w6c < b->w6c;
    return a->obj->flags <= b->obj->flags;
}

// Index of the first entry that ShadowBefore says sorts after ent (count if none).
extern "C" unsigned long SortShadowNode__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(void* ent) {
    unsigned long off;
    unsigned long i;
    i = 0;
    off = 0;
    while (i < ((K3D_SdwStack_*)lbl_8054E078)->count) {
        K3D_SdwStack_* st = (K3D_SdwStack_*)lbl_8054E078;
        if (ShadowBefore__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_PQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(ent, (char*)st->entries + off) != 0) {
            goto DONE;
        }
        i++;
        off += 0x78;
    }
DONE:
    return i;
}

// Sorted insert of a shadow entry (ent->+0 = its object; flag 0x8 in the object flags gives it a serial).
extern "C" void AddShadowNode__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(void* ent) {
    CheckShadowStack__24K3D_renderer_BasicShadowFv();
    if (OFF(unsigned long, OFF(void*, ent, 0), 0xd0) & 0x8) {
        OFF(unsigned long, ent, 0x74) = lbl_8054E07C++;
    }
    unsigned long idx = SortShadowNode__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(ent);
    if (idx != SDW_STACK->count) {
        K3D_SdwNode_* base = (K3D_SdwNode_*)SDW_STACK->entries;
        fn_802AB9F8(&base[idx + 1], &base[idx], (SDW_STACK->count - idx) * sizeof(K3D_SdwNode_));
    }
    K3D_SdwNode_* d = &((K3D_SdwNode_*)SDW_STACK->entries)[idx];
    K3D_SdwNode_* e = (K3D_SdwNode_*)ent;
    d->obj = e->obj;
    d->b04 = e->b04;
    d->v28 = e->v28;
    d->v34 = e->v34;
    d->v40 = e->v40;
    d->v4c = e->v4c;
    d->f58 = e->f58;
    d->f5c = e->f5c;
    d->f60 = e->f60;
    d->f64 = e->f64;
    d->f68 = e->f68;
    d->w6c = e->w6c;
    d->b70 = e->b70;
    d->w74 = e->w74;
    SDW_STACK->count++;
}

extern "C" void* __ct__30K3D_renderer_BasicTransparencyFv(void* self) {
    __ct__12K3D_rendererFUl(self, 0xffffffff);
    K3D_rendObj_* s = (K3D_rendObj_*)self;
    s->vptr = (void**)lbl_8045ECD0;
    OFF(unsigned long, self, 0x48) = 0;
    OFF(unsigned char, self, 0x4c) = 0;
    s->w14 = 0x8;
    s->w08 = 1;
    s->w0c = 1;
    s->w10 = 0x64801002;
    return self;
}

extern "C" void* __ct__23K3D_renderer_FillShadowFv(void* self) {
    __ct__24K3D_renderer_BasicShadowFUl(self, 1);
    K3D_rendObj_* s = (K3D_rendObj_*)self;
    s->vptr = (void**)__vt__23K3D_renderer_FillShadow;
    return self;
}

