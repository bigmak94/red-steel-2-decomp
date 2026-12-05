// K3D shadow renderers (0x80204BF8-0x80205F84, part of the renderer TU).
// Class layout (K3D_renderer base, then the derived classes):
//   +0x00 vptr, +0x08 long 1, +0x0C long 1, +0x10 flags (0x64801002 + class bits), +0x14 pass/size word,
//   +0x45..+0x47 byte flags (Basic).
// lbl_8054E178 = K3D_S (render root), lbl_804A807C = K3D heap, lbl_8054E078 = current shadow stack node,
// lbl_8054E07C = shadow stack owner.
#include "LyN/lyn.h"

extern char __vt__24K3D_renderer_ApplyShadow[];
extern char __vt__24K3D_renderer_BasicShadow[];
extern char __vt__18K3D_renderer_Basic[];
extern char __vt__23K3D_renderer_FillShadow[];
extern char lbl_8045ECD0[];                 // vtable of K3D_renderer_BasicTransparency
extern char lbl_804A807C[0x480];            // K3D heap manager
extern void* lbl_8054E178;                  // K3D_S render root
extern void* lbl_8054E078;                  // shadow stack node
extern void* lbl_8054E07C;                  // shadow stack owner
extern float lbl_8054F0DC;                  // 0.5f
extern float lbl_8054F238;                  // 0.0001f
extern unsigned long ABGR_gau32_LinearTable[256];
extern void* lbl_8054DBD8;
extern "C" void fn_80010CE0(float* out, void* a, void* b);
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
extern "C" void DisplayShadowsOnInstance__24K3D_renderer_ApplyShadowFP18K3D_VisualInstance(void* self, void* inst);
extern "C" long e_ShadowMode__24K3D_renderer_ApplyShadowFP18K3D_VisualInstancePQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_RQ224K3D_renderer_ApplyShadow9SdwLimitsP10MTH_tt_BoxRUl(void* self, void* inst, void* ent, void* lim, void* box, unsigned long* out);
extern "C" void fn_802054B8(void* self, void* inst, void* ent, unsigned long mode, void* trm, void* Aptr, void* Bptr, unsigned long* out);
extern "C" long ShadowBefore__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_PQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(void* a, void* b);
extern "C" void CheckShadowStack__24K3D_renderer_BasicShadowFv();
extern "C" void* __ct__18K3D_renderer_BasicFv(void* self);
extern "C" void* __ct__30K3D_renderer_BasicTransparencyFv(void* self);
extern "C" void MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(void* out, const void* m, const void* in);
extern "C" float MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(const void* a, const void* b);
extern "C" void fn_80015FD4(float* out, const float* in, float s);
extern "C" float fn_800D65D8(float x);
extern "C" void fn_80025230(void* o, void* rec);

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

// ApplyShadow: BasicShadow + an IO buffer at 0x48 (0x14 bytes) and two words at 0x64 / 0x68.
struct K3D_ApplyShadow_ : K3D_rendObj_ {
    char buf48[0x1c];           // 0x48 (IO buffer, then 0x64)
};

struct K3D_ShadowNode_ {
    char p00[4];
    unsigned long w04;          // 0x04: cleared by ClearShadowStack
    void* p08;                  // 0x08: heap block freed with the node
};

// NONMATCHING: 99.3% vptr/IO-buffer register allocation
extern "C" void* __ct__24K3D_renderer_ApplyShadowFv(void* self) {
    __ct__24K3D_renderer_BasicShadowFUl(self, 0x23);
    K3D_ApplyShadow_* s = (K3D_ApplyShadow_*)self;
    s->vptr = (void**)__vt__24K3D_renderer_ApplyShadow;
    fn_80025028(&s->buf48);
    unsigned long f = s->w10;
    *(long*)((char*)self + 0x64) = 0;
    *(long*)((char*)self + 0x68) = 1;
    s->w10 = f | 0x40000;
    fn_80025094(&s->buf48, 0x3c, 4, 0);
    return self;
}

// NONMATCHING: 99.7% vptr reload uses r4 where target uses r12
extern "C" void* __dt__24K3D_renderer_BasicShadowFv(void* self, short del) {
    if (self != 0) {
        *(void***)self = (void**)__vt__24K3D_renderer_BasicShadow;
        void** vt = (void**)(*(void* volatile*)self);   // volatile reload of the vptr
        ((void (*)(void*))vt[6])(self);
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

// NONMATCHING: 90.3% saved-register set and loop register allocation
extern "C" void RenderPass__24K3D_renderer_ApplyShadowFP14K3D_RenderList(void* self, void* list) {
    if (OFF(unsigned long, list, 8) == 0) return;
    void* node = lbl_8054E078;
    if (node == 0) return;
    if (OFF(unsigned long, node, 4) == 0) return;
    OFF(void*, lbl_8054E178, 0x104) = self;
    ((void (*)(void*))VSLOT(self, 8))(self);
    unsigned long n = OFF(unsigned long, list, 8);
    unsigned long off = 0;
    for (unsigned long i = 0; i < n; i++) {
        void* el = *(void**)((char*)OFF(void*, list, 4) + off);
        if (((long (*)(void*, void*))VSLOT(self, 3))(self, el) != 0) {
            DisplayShadowsOnInstance__24K3D_renderer_ApplyShadowFP18K3D_VisualInstance(self, el);
        }
        off += 4;
    }
    ((void (*)(void*))VSLOT(self, 9))(self);
}

// DrawElement: walks the material's pass items (+0xC array, +2 count); the first item that passes the
// transparency test draws its shadows through virtual slot 14 and returns.
// NONMATCHING: 96.2% register allocation of the vtable loads and float constant
extern "C" void DrawElement__24K3D_renderer_ApplyShadowFUlP19K3D_material_atomic(void* self, unsigned long id, void* mat) {
    unsigned long count = OFF(unsigned short, mat, 2);
    for (unsigned long i = 0; i < count; i++) {
        void* item = ((void**)OFF(void*, mat, 0xc))[i];
        if (OFF(unsigned long, item, 4) & 1) continue;
        if ((OFF(unsigned long, self, 0x14) & OFF(unsigned long, item, 0x14)) == 0) continue;
        char local[0x10];
        memset(local, 0, 0x10);
        ((void (*)(void*, void*))VSLOT(item, 11))(item, local);
        unsigned long flag = *(unsigned long*)local & 1;
        OFF(unsigned long, self, 0x64) = flag;
        unsigned long trans = (OFF(unsigned long, lbl_8054E178, 0x41c) & 0x40) == 0x40;
        if (trans == flag) {
            // fall through: the draw path
        } else {
            if (flag == 0) return;
            if (0.0f == *(float*)(local + 4)) return;
        }
        unsigned long m = 0;
        if (OFF(unsigned long, lbl_8054E178, 0x418) & 4) {
            if ((OFF(unsigned short, mat, 0) & 0x80) == 0) m = 1;
        }
        OFF(unsigned long, self, 0x68) = m;
        OFF(void*, lbl_8054E178, 0x458) = item;
        ((void (*)(void*, void*, void*))VSLOT(self, 14))(self, mat, item);
        fn_8029B41C(lbl_8054E178, (void*)id);
        return;
    }
}

// DisplayShadowsOnInstance: one shadow per entry of the shadow stack (count +4, array +8, stride 0x78).
// NONMATCHING: 90.3% scratch frame layout (0x100 vs 0x130) and constant register allocation
extern "C" void DisplayShadowsOnInstance__24K3D_renderer_ApplyShadowFP18K3D_VisualInstance(void* self, void* inst) {
    char* stk = (char*)lbl_8054E078;
    unsigned long count = OFF(unsigned long, stk, 4);
    char* ent = (char*)OFF(char*, stk, 8);
    char* p28 = 0;
    char sp[0x100];
    OFF(unsigned long, sp, 0xc) = 0;
    OFF(unsigned long, sp, 0x8) = 0;
    if (OFF(void*, inst, 0xf0) != 0) {
        void* o = OFF(void*, inst, 0xbc);
        void* g = ((void* (*)(void*))VSLOT(o, 5))(o);
        if (g != 0) {
            if (po_GetGOM__13K3D_geometricF8GOM_TypeUl(g, 2, 0) != 0) {
                p28 = (char*)OFF(void*, inst, 0xf0) + 8;
            }
        }
    }
    if (p28 == 0) p28 = (char*)inst + 0x28;
    while (count != 0) {
        long mode = e_ShadowMode__24K3D_renderer_ApplyShadowFP18K3D_VisualInstancePQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_RQ224K3D_renderer_ApplyShadow9SdwLimitsP10MTH_tt_BoxRUl(self, inst, ent, sp + 0x10, sp + 0xb8, (unsigned long*)(sp + 0xc));
        if (mode == 2) {
            if (OFF(unsigned long, self, 0x54) != 0) {
                void* o = OFF(void*, inst, 0xbc);
                ((void (*)(void*, void*))VSLOT(o, 18))(o, inst);
                fn_80025170((char*)self + 0x48);
            }
            OFF(unsigned long, sp, 0x1c) = 0;
            OFF(unsigned long, sp, 0x28) = 0;
            OFF(unsigned long, sp, 0x24) = 1;
        }
        if (mode == 1 || mode == 2) {
            fn_802054B8(self, inst, ent, OFF(unsigned long, sp, 0x20), p28, sp + 0x78, sp + 0x38, (unsigned long*)(sp + 0x8));
            char* obj = OFF(char*, ent, 0);
            unsigned long w3 = OFF(unsigned long, obj, 0xd0);
            unsigned char b4 = OFF(unsigned char, obj, 0x14c);
            unsigned char b5 = OFF(unsigned char, ent, 0x70);
            OFF(unsigned char, sp, 0x10) = b4;
            OFF(unsigned char, sp, 0x11) = b5;
            OFF(unsigned long, sp, 0x14) = w3 & 0x48000000;
            OFF(unsigned long, sp, 0x1c) = OFF(unsigned long, sp, 0x1c) + OFF(unsigned long, sp, 0x18);
            if (OFF(unsigned long, sp, 0x24) != 0) {
                OFF(unsigned long, sp, 0x28) = OFF(unsigned long, sp, 0x28) + 1;
            }
            MTH_M_VecCopy((MTH_tt_Vector3*)(sp + 0x2c), (MTH_tt_Vector3*)(ent + 0x34));
        }
        ent += 0x78;
        count--;
    }
    if (OFF(unsigned long, self, 0x54) != 0) {
        void* o = OFF(void*, inst, 0xbc);
        ((void (*)(void*, void*))VSLOT(o, 18))(o, inst);
        fn_80025170((char*)self + 0x48);
    }
}

// NONMATCHING: 98.7% float constant pool label and register allocation
extern "C" void ABGR_U32_MulComp__FPUlfUc(unsigned long* p, float f, unsigned char shift) {
    unsigned long mask = 0xff << shift;
    unsigned long v = *p;
    unsigned long c = (v & mask) >> shift;
    c &= 0xff;
    unsigned long r = (long)(f * (float)c + lbl_8054F0DC);
    *p = (v & ~mask) | ((r & 0xff) << shift);
}

// ShadowMode: classifies one entry against the instance box (0 = skip, 1 = draw now, 2 = pending).
// lim = SdwLimits (+0 byte, +1 byte, +4 word, +8 count, +0xc, +0x10 value, +0x14 valid, +0x18), box = MTH_tt_Box.
// NONMATCHING: 91.1% register allocation and one extra instruction in the gate
extern "C" long e_ShadowMode__24K3D_renderer_ApplyShadowFP18K3D_VisualInstancePQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_RQ224K3D_renderer_ApplyShadow9SdwLimitsP10MTH_tt_BoxRUl(void* self, void* inst, void* ent, void* lim, void* box, unsigned long* out) {
    void* obj = OFF(void*, ent, 0);
    if ((OFF(unsigned long, obj, 0xd0) & 0x1000) != 0) {
        if (b_Contains__18K3D_ShadowInstanceFP18K3D_VisualInstance(obj, inst) != 0) return 0;
    }
    if (*out == 0) {
        void* y = OFF(void*, OFF(void*, inst, 0xbc), 0x14);
        void** vt = *(void***)((char*)y + 4);
        ((void (*)(void*, void*, void*))vt[16])(y, (char*)inst + 0x28, box);
        *out = 1;
    }
    if (OFF(float, ent, 0x10) > OFF(float, box, 0x18)) return 0;
    if (OFF(float, ent, 0x14) > OFF(float, box, 0x1c)) return 0;
    if (OFF(float, ent, 0x1c) < OFF(float, box, 0xc)) return 0;
    if (OFF(float, ent, 0x20) < OFF(float, box, 0x10)) return 0;
    if (OFF(float, ent, 0x24) < OFF(float, box, 0x14)) return 0;
    if (OFF(float, ent, 0x18) > OFF(float, box, 0x20)) return 0;
    lbl_8054DBD8 = ABGR_gau32_LinearTable;
    if (OFF(unsigned long, obj, 0xd0) & 0x04000000) {
        OFF(long, lim, 8) = 4;
        OFF(unsigned long, lim, 0x10) = OFF(unsigned long, ent, 0x6c);
    } else {
        OFF(long, lim, 8) = 3;
        OFF(unsigned long, lim, 0x10) = OFF(unsigned long, ent, 0x6c);
        ABGR_U32_MulComp__FPUlfUc((unsigned long*)((char*)lim + 0x10), OFF(float, ent, 0x64), 24);
        ABGR_U32_MulComp__FPUlfUc((unsigned long*)((char*)lim + 0x10), OFF(float, ent, 0x64), 16);
        ABGR_U32_MulComp__FPUlfUc((unsigned long*)((char*)lim + 0x10), OFF(float, ent, 0x64), 8);
    }
    OFF(long, lim, 0x14) = 1;
    unsigned long cnt = OFF(unsigned long, self, 0x54);
    for (unsigned long i = 0; i < cnt; i++) {
        char* el = (char*)OFF(void*, self, 0x48) + i * OFF(unsigned long, self, 0x4c);
        if (OFF(unsigned long, lim, 0x10) == OFF(unsigned long, el, 0x38)) {
            OFF(unsigned long, lim, 0x14) = 0;
            break;
        }
    }
    if (OFF(unsigned long, self, 0x54) != 0) {
        unsigned long gate = 0;
        if (OFF(signed char, ent, 0x70) == OFF(signed char, lim, 1)) {
            if ((OFF(unsigned long, obj, 0xd0) & 0x48000000) == OFF(unsigned long, lim, 4)) {
                if (OFF(unsigned char, obj, 0x14c) == OFF(unsigned char, lim, 0)) {
                    if (OFF(unsigned long, lim, 0xc) + OFF(unsigned long, lim, 8) <= 0xd) {
                        if (OFF(unsigned long, lim, 0x18) + (OFF(unsigned long, lim, 0x14) != 0) <= 4) gate = 1;
                    }
                }
            }
        }
        if (gate) {
            float t[3];
            fn_80010CE0(t, (char*)ent + 0x34, (char*)lim + 0x1c);
            unsigned long z = fn_80016250(t[0]) <= lbl_8054F238;
            if (z) z = fn_80016250(t[1]) <= lbl_8054F238;
            if (z) z = fn_80016250(t[2]) <= lbl_8054F238;
            if (z) return 1;
        }
    }
    OFF(unsigned long, lim, 8) -= 2;
    return 2;
}

// NONMATCHING: 51.0% paired-single matrix copy and ps ops written as scalar float code; frsqrte inline asm; schedule differs
extern "C" void fn_802054B8(void* self, void* inst, void* ent, unsigned long mode, void* trm, void* Aptr, void* Bptr, unsigned long* out) {
    char rec[0x3c];                                   // sp+0x14..0x50
    float* tmp = (float*)out;                         // sp+0x8 (the out word is also the scratch vector)
    float* A = (float*)Aptr;
    float* B = (float*)Bptr;
    void* obj = OFF(void*, ent, 0);
    *(void**)(rec + 0x00) = ent;
    if (OFF(unsigned long, obj, 0xd0) & 0x8) {
        *(unsigned long*)(rec + 0x04) = *(unsigned long*)((char*)lbl_8054E178 + 0x1abcc + OFF(unsigned long, ent, 0x74) * 4);
    } else {
        *(unsigned long*)(rec + 0x04) = OFF(unsigned long, obj, 0x11c);
    }
    if (*out == 0) {
        float* src = (OFF(unsigned long, trm, 0x8c) & 1) ? (float*)trm : (float*)((char*)trm + 0x40);
        for (int i = 0; i < 16; i++) A[i] = src[i];
        A[12] = OFF(float, trm, 0x80);
        A[13] = OFF(float, trm, 0x84);
        A[14] = OFF(float, trm, 0x88);
        B[0] = A[0];  B[1] = A[4];  B[2] = A[8];  B[3] = 0.0f;
        B[4] = A[1];  B[5] = A[5];  B[6] = A[9];  B[7] = 0.0f;
        B[8] = A[2];  B[9] = A[6];  B[10] = A[10]; B[11] = 0.0f;
        B[12] = -A[12]; B[13] = -A[13]; B[14] = -A[14]; B[15] = 1.0f;
        MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(&B[12], B, &B[12]);
        B[3] = fn_800D65D8(B[3]);
        B[7] = fn_800D65D8(B[7]);
        B[11] = fn_800D65D8(B[11]);
        *out = 1;
    }
    fn_80010CE0(tmp, &A[12], (char*)ent + 0x4);
    float dA = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3((char*)ent + 0x40, tmp);
    *(float*)(rec + 0x14) = OFF(float, ent, 0x58) * dA + 0.5f;
    float dB = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3((char*)ent + 0x4c, tmp);
    *(float*)(rec + 0x24) = OFF(float, ent, 0x5c) * dB + 0.5f;
    if (OFF(unsigned long, obj, 0xd0) & 0x04000000) {
        float dC = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3((char*)ent + 0x28, tmp);
        *(float*)(rec + 0x34) = (-OFF(float, ent, 0x60)) * dC + 1.0f;
        MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(tmp, B, (char*)ent + 0x28);
        fn_80015FD4(tmp, tmp, -OFF(float, ent, 0x60));
        *(float*)(rec + 0x28) = tmp[0];
        *(float*)(rec + 0x2c) = tmp[1];
        *(float*)(rec + 0x30) = tmp[2];
    }
    MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(tmp, B, (char*)ent + 0x40);
    fn_80015FD4(tmp, tmp, OFF(float, ent, 0x58));
    *(float*)(rec + 0x08) = tmp[0];
    *(float*)(rec + 0x0c) = tmp[1];
    *(float*)(rec + 0x10) = tmp[2];
    MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(tmp, B, (char*)ent + 0x4c);
    fn_80015FD4(tmp, tmp, OFF(float, ent, 0x5c));
    *(float*)(rec + 0x18) = tmp[0];
    *(float*)(rec + 0x1c) = tmp[1];
    *(float*)(rec + 0x20) = tmp[2];
    // tmp = (ent34, ent38, ent3c); normalized by the length from the paired-single sum.
    tmp[0] = OFF(float, ent, 0x34);
    tmp[1] = OFF(float, ent, 0x38);
    tmp[2] = OFF(float, ent, 0x3c);
    float x = tmp[0], y = tmp[1], z = tmp[2];
    float l2 = (z * z + x * x) + (z * z + y * y);
    if (0.0f == l2) {
        tmp[0] = 0.0f;
        tmp[1] = 0.0f;
        tmp[2] = 0.0f;
    } else {
        register float rin = l2;
        register float rr;
        asm { frsqrte rr, rin }
        float r = rr;
        float inv = (r * 0.5f) * (3.0f - (r * r) * l2);
        fn_80015FD4(tmp, tmp, inv);
    }
    if (OFF(unsigned long, inst, 0xc4) & 0x8) {
        OFF(float, self, 0x6c) = tmp[0];
        OFF(float, self, 0x70) = tmp[1];
        OFF(float, self, 0x74) = tmp[2];
    } else {
        OFF(float, self, 0x6c) = -tmp[0];
        OFF(float, self, 0x70) = -tmp[1];
        OFF(float, self, 0x74) = -tmp[2];
    }
    *(unsigned long*)(rec + 0x38) = mode;
    fn_80025230((char*)self + 0x48, rec);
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

// NONMATCHING: 99.7% vptr reload uses r4 where target uses r12
extern "C" void* __dt__18K3D_renderer_BasicFv(void* self, short del) {
    if (self != 0) {
        *(void***)self = (void**)__vt__18K3D_renderer_Basic;
        void** vt = (void**)(*(void* volatile*)self);   // volatile reload of the vptr
        ((void (*)(void*))vt[6])(self);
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

// NONMATCHING: 78.9% first-allocation branch layout
extern "C" void CheckShadowStack__24K3D_renderer_BasicShadowFv() {
    K3D_SdwStack_* st = (K3D_SdwStack_*)lbl_8054E078;
    if (st == 0) {
        st = (K3D_SdwStack_*)fn_8001CBD8(lbl_804A807C, 0xc);
        lbl_8054E078 = st;
        st->cap = 10;
        st->count = 0;
        st->entries = fn_8001CBD8(lbl_804A807C, st->cap * 0x78);
        memset_generic(st->entries, 0, st->cap * 4);
    } else {
        if (st->count == st->cap) {
            st->cap += 10;
            st->entries = fn_800404E8(lbl_804A807C, st->entries, st->cap * 0x78);
            memset_generic((char*)st->entries + st->count * 0x78, 0, 0x4b0);
        }
    }
}

// Comparator for the shadow sort: 0 or 1 (or a flag word) by the object flags, then the 0x14C byte,
// then flag bits, then the float fields 0x34/0x38/0x3c, then the 0x6C word and the 0xD0 flags.
// NONMATCHING: 89.6% float compare result (fcmpo/mfcr) and branch layout
extern "C" long ShadowBefore__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_PQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(void* a, void* b) {
    char* oa = (char*)OFF(void*, a, 0);
    char* ob = (char*)OFF(void*, b, 0);
    unsigned long da = OFF(unsigned long, oa, 0xd0);
    unsigned long db = OFF(unsigned long, ob, 0xd0);
    unsigned long fa = da & 0x80000;
    unsigned long fb = db & 0x80000;
    if (fa != fb) return fa;
    unsigned char na = OFF(unsigned char, oa, 0x14c);
    unsigned char nb = OFF(unsigned char, ob, 0x14c);
    if (na != nb) return (unsigned long)((int)(na - nb)) >> 31;
    unsigned long ga = da & 0x08000000;
    unsigned long gb = db & 0x08000000;
    if (ga != gb) return ga;
    ga = da & 0x40000000;
    gb = db & 0x40000000;
    if (ga != gb) return ga;
    signed char pa = OFF(signed char, a, 0x70);
    signed char pb = OFF(signed char, b, 0x70);
    if (pa != pb) {
        int x = (int)pb ^ (int)pa;
        int t = x >> 1;
        return (unsigned long)(t - (x & pb)) >> 31;
    }
    float d = fn_80016250(OFF(float, a, 0x34) - OFF(float, b, 0x34));
    if (d > lbl_8054F238) {
        return OFF(float, a, 0x34) < OFF(float, b, 0x34);
    }
    d = fn_80016250(OFF(float, a, 0x38) - OFF(float, b, 0x38));
    if (d > lbl_8054F238) {
        return OFF(float, a, 0x38) < OFF(float, b, 0x38);
    }
    d = fn_80016250(OFF(float, a, 0x3c) - OFF(float, b, 0x3c));
    if (d > lbl_8054F238) {
        return OFF(float, a, 0x3c) < OFF(float, b, 0x3c);
    }
    unsigned long wa = OFF(unsigned long, a, 0x6c);
    unsigned long wb = OFF(unsigned long, b, 0x6c);
    if (wa != wb) return wa < wb;
    return db >= da;
}

// Index of the first entry that ShadowBefore says sorts after ent (count if none).
// NONMATCHING: 90.2% loop layout
extern "C" long SortShadowNode__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(void* ent) {
    unsigned long i = 0;
    unsigned long off = 0;
    while (i < ((K3D_SdwStack_*)lbl_8054E078)->count) {
        K3D_SdwStack_* st = (K3D_SdwStack_*)lbl_8054E078;
        if (ShadowBefore__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_PQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(ent, (char*)st->entries + off) != 0) {
            return i;
        }
        i++;
        off += 0x78;
    }
    return i;
}

// Sorted insert of a shadow entry (ent->+0 = its object; flag 0x8 in the object flags gives it a serial).
// NONMATCHING: 72.9% entry field copy scheduling (target copies field by field with reloads)
extern "C" void AddShadowNode__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(void* ent) {
    CheckShadowStack__24K3D_renderer_BasicShadowFv();
    void* obj = OFF(void*, ent, 0);
    if (OFF(unsigned long, obj, 0xd0) & 0x8) {
        OFF(unsigned long, ent, 0x74) = (unsigned long)lbl_8054E07C;
        lbl_8054E07C = (void*)((unsigned long)lbl_8054E07C + 1);
    }
    long idx = SortShadowNode__24K3D_renderer_BasicShadowFPQ224K3D_renderer_BasicShadow24DD_tdst_ShadowStackNode_(ent);
    K3D_SdwStack_* st = (K3D_SdwStack_*)lbl_8054E078;
    if ((unsigned long)idx != st->count) {
        char* base = (char*)st->entries;
        fn_802AB9F8(base + (idx + 1) * 0x78, base + idx * 0x78, (st->count - idx) * 0x78);
    }
    char* dst = (char*)((K3D_SdwStack_*)lbl_8054E078)->entries + idx * 0x78;
    OFF(void*, dst, 0) = obj;
    for (int k = 0; k < 4; k++) {
        OFF(unsigned long, dst, 8 * k + 4) = OFF(unsigned long, ent, 8 * k + 4);
        OFF(unsigned long, dst, 8 * k + 8) = OFF(unsigned long, ent, 8 * k + 8);
    }
    OFF(unsigned long, dst, 0x24) = OFF(unsigned long, ent, 0x24);
    OFF(unsigned long, dst, 0x28) = OFF(unsigned long, ent, 0x28);
    OFF(unsigned long, dst, 0x2c) = OFF(unsigned long, ent, 0x2c);
    OFF(unsigned long, dst, 0x30) = OFF(unsigned long, ent, 0x30);
    OFF(unsigned long, dst, 0x34) = OFF(unsigned long, ent, 0x34);
    OFF(unsigned long, dst, 0x38) = OFF(unsigned long, ent, 0x38);
    OFF(unsigned long, dst, 0x3c) = OFF(unsigned long, ent, 0x3c);
    OFF(unsigned long, dst, 0x40) = OFF(unsigned long, ent, 0x40);
    OFF(unsigned long, dst, 0x44) = OFF(unsigned long, ent, 0x44);
    OFF(unsigned long, dst, 0x48) = OFF(unsigned long, ent, 0x48);
    OFF(unsigned long, dst, 0x4c) = OFF(unsigned long, ent, 0x4c);
    OFF(unsigned long, dst, 0x50) = OFF(unsigned long, ent, 0x50);
    OFF(unsigned long, dst, 0x54) = OFF(unsigned long, ent, 0x54);
    OFF(unsigned long, dst, 0x6c) = OFF(unsigned long, ent, 0x6c);
    OFF(unsigned long, dst, 0x74) = OFF(unsigned long, ent, 0x74);
    OFF(float, dst, 0x58) = OFF(float, ent, 0x58);
    OFF(float, dst, 0x5c) = OFF(float, ent, 0x5c);
    OFF(float, dst, 0x60) = OFF(float, ent, 0x60);
    OFF(float, dst, 0x64) = OFF(float, ent, 0x64);
    OFF(float, dst, 0x68) = OFF(float, ent, 0x68);
    OFF(unsigned char, dst, 0x70) = OFF(unsigned char, ent, 0x70);
    st = (K3D_SdwStack_*)lbl_8054E078;
    st->count += 1;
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

