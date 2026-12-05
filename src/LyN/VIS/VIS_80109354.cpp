// VIS bounding-box, draw-mask, z/render list order and visual-float natives 0x80109354-0x8010A178 (packet D0501).
// Every native starts with the same pending-request resolve and dequeue on the VM state (lbl_8054DDF0, +0x2380C / +0x23810)
// as the other VIS natives (see VIS_8010A178.cpp).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_M_VecCopy, opaque VIS

#define VIS_U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define VIS_PTR(p, o) (*(char**)((char*)(p) + (o)))
#define VIS_FLT(p, o) (*(float*)((char*)(p) + (o)))

extern char* lbl_8054DDF0;                  // script-VM globals (pointer)
extern char* lbl_8054DD84;                  // ViD singleton (universe)
extern char* lbl_8054E178;                  // K3D render root
extern float lbl_8054E0E8;                  // global float (BSS)

// VM stack helpers
extern "C" long fn_8007E2C0();              // pop long
extern "C" float fn_8007F238();             // pop float
extern "C" void fn_8007E434(long);          // push long
extern "C" void fn_8007F298(float);         // push float
extern "C" void fn_8007F080(MTH_tt_Vector3*); // push vector

extern "C" void* fn_80076DE4(char*, char*, unsigned long, unsigned long);
extern "C" void fn_8001594C(MTH_tt_Vector3*);
extern "C" long fn_80082B1C(void*, long, char*, long, unsigned char*, float*);

// Box buffer filled by the visual's vtable slot 0x34: min at +0xC, max at +0x18.
struct VIS_BVBuf { char pad[0xc]; MTH_tt_Vector3 mn; MTH_tt_Vector3 mx; };

// Resolve the pending request packed in the state word (common prologue of every native). Macro, as in ACT.
#define VIS_RESOLVE_PENDING()                                                                     \
    {                                                                                             \
        char* s_ = lbl_8054DDF0 + 0x20000;                                                        \
        unsigned long v_ = VIS_U32(s_, 0x380C);                                                   \
        if (v_ & 1) {                                                                             \
            if (v_ & 0x10000) {                                                                   \
                VIS_U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(                      \
                    lbl_8054DD84, VIS_PTR(lbl_8054DD84, 0xc) + 0x18, (v_ & 0xFFFF0000) >> 17,     \
                    (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));                  \
            } else {                                                                              \
                VIS_U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(                      \
                    lbl_8054DD84, VIS_PTR(s_, 0x3804) + 0x2c, (v_ & 0xFFFF0000) >> 17,            \
                    (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));                  \
            }                                                                                     \
        }                                                                                         \
    }

// Dequeue the current target (the next one moves into its place).
#define VIS_DEQUEUE(dst)                                                                          \
    {                                                                                             \
        (dst) = (char*)VIS_U32(lbl_8054DDF0, 0x2380C);                                            \
        VIS_U32(lbl_8054DDF0, 0x2380C) = VIS_U32(lbl_8054DDF0, 0x23810);                          \
    }

// Calls the visual's object (+0xD8 -> +0x14) through vtable slot 0x34 with the box buffer.
#define VIS_BV_CALL(visual, buf)                                                                  \
    {                                                                                             \
        char* obj_ = VIS_PTR(visual, 0x14);                                                       \
        ((void (*)(char*, VIS_BVBuf*))(*(void**)(VIS_PTR(obj_, 4) + 0x34)))(obj_, &(buf));        \
    }

// NONMATCHING: 99.6% register allocation of the box copy; logic verified
void VIS_BVMinGet_C(VIS* v, MTH_tt_Vector3* out) {
    char* visual = VIS_PTR(v, 0xd8);
    if (!visual) {
        fn_8001594C(out);
        return;
    }
    VIS_BVBuf buf;
    VIS_BV_CALL(visual, buf);
    MTH_M_VecCopy(out, &buf.mn);
}

// NONMATCHING: 90.8% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_801093C0(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    MTH_tt_Vector3 out;
    VIS_BVMinGet_C((VIS*)v, &out);
    fn_8007F080(&out);
    return pc + 4;
}

// NONMATCHING: 99.6% register allocation of the box copy; logic verified
void VIS_BVMaxGet_C(VIS* v, MTH_tt_Vector3* out) {
    char* visual = VIS_PTR(v, 0xd8);
    if (!visual) {
        fn_8001594C(out);
        return;
    }
    VIS_BVBuf buf;
    VIS_BV_CALL(visual, buf);
    MTH_M_VecCopy(out, &buf.mx);
}

// NONMATCHING: 90.8% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_80109504(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    MTH_tt_Vector3 out;
    VIS_BVMaxGet_C((VIS*)v, &out);
    fn_8007F080(&out);
    return pc + 4;
}

// NONMATCHING: 99.2% paired-single scheduling of the centre; logic verified
void VIS_BVCenterGet_C(VIS* v, MTH_tt_Vector3* out) {
    char* visual = VIS_PTR(v, 0xd8);
    if (!visual) {
        fn_8001594C(out);
        return;
    }
    VIS_BVBuf buf;
    VIS_BV_CALL(visual, buf);
    // out = (min + max) * 0.5, paired singles as in the target
    register MTH_tt_Vector3* _o = out;
    register const MTH_tt_Vector3* _mn = &buf.mn;
    register const MTH_tt_Vector3* _mx = &buf.mx;
    register float h = 0.5f;
    asm {
        psq_l f1, 0(_mn), 0, 0
        psq_l f0, 0(_mx), 0, 0
        ps_add f0, f1, f0
        psq_st f0, 0(_o), 0, 0
        ps_muls0 f3, f0, h
        psq_l f1, 8(_mn), 1, 0
        psq_l f0, 8(_mx), 1, 0
        ps_add f0, f1, f0
        psq_st f3, 0(_o), 0, 0
        ps_muls0 f0, f0, h
        psq_st f0, 8(_o), 1, 0
    }
}

// NONMATCHING: 90.8% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_8010966C(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    MTH_tt_Vector3 out;
    VIS_BVCenterGet_C((VIS*)v, &out);
    fn_8007F080(&out);
    return pc + 4;
}

// v->+0x34 = (v->+0x34 | a) & ~b (straight-line, inlined into its native as in the target)
// NONMATCHING: 95.8% register allocation of the mask update; logic verified
void VIS_DrawMaskSet_C(VIS* v, long a, long b) {
    unsigned long* m = (unsigned long*)((char*)v + 0x34);
    *m = (*m | a) & ~b;
}

// NONMATCHING: 91.8% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_8010975C(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    VIS_U32(v, 0x34) = VIS_U32(v, 0x34) | a;
    VIS_U32(v, 0x34) = VIS_U32(v, 0x34) & ~b;
    return pc + 4;
}

// NONMATCHING: 90.5% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_8010984C(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    fn_8007E434((long)VIS_U32(v, 0x34));
    return pc + 4;
}

// Z list order byte at +0xED, clamped to 7 (unsigned compare, as in the target).
void VIS_ZListOrderSet_C(VIS* v, long a) {
    if (v) {
        unsigned char z = 7;
        if ((unsigned long)a < 8) z = (unsigned char)a;
        *(unsigned char*)((char*)v + 0xED) = z;
    }
}

// NONMATCHING: 90.8% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_8010993C(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    VIS_ZListOrderSet_C((VIS*)v, fn_8007E2C0());
    return pc + 4;
}

extern "C" long fn_80109A14(VIS* v) {
    if (v) return *(unsigned char*)((char*)v + 0xED);
    return 0;
}

// NONMATCHING: 90.5% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_80109A2C(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    fn_8007E434(fn_80109A14((VIS*)v));
    return pc + 4;
}

// Render list order byte at +0xF2: a if a < count (signed), else count - 1.
void VIS_RenderListOrderSet_C(VIS* v, long a) {
    if (!v) return;
    unsigned char n = *(unsigned char*)(lbl_8054E178 + 0xd24);
    unsigned char r = (unsigned char)(n - 1);
    if (a < (long)n) r = (unsigned char)a;
    *(unsigned char*)((char*)v + 0xF2) = r;
}

// NONMATCHING: 90.8% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_80109B28(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    VIS_RenderListOrderSet_C((VIS*)v, fn_8007E2C0());
    return pc + 4;
}

extern "C" long fn_80109C00(VIS* v) {
    if (v) return *(unsigned char*)((char*)v + 0xF2);
    return 0;
}

// NONMATCHING: 90.5% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_80109C18(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    fn_8007E434(fn_80109C00((VIS*)v));
    return pc + 4;
}

// NONMATCHING: 91.8% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_80109CE8(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    unsigned char b;
    fn_80082B1C(lbl_8054DD84, fn_8007E2C0(), v, 0, &b, 0);
    fn_8007E434(b);
    return pc + 4;
}

// NONMATCHING: 92.0% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_80109DD8(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    float f;
    fn_80082B1C(lbl_8054DD84, fn_8007E2C0(), v, 0, 0, &f);
    fn_8007F298(f);
    return pc + 4;
}

// NONMATCHING: 91.5% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_80109ED0(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    unsigned char b;
    fn_80082B1C(lbl_8054DD84, 0, v, 0, &b, 0);
    fn_8007E434(b);
    return pc + 4;
}

// NONMATCHING: 90.8% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_80109FB8(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    fn_8007F298(lbl_8054E0E8 - VIS_FLT(v, 0x44));
    return pc + 4;
}

// NONMATCHING: 91.5% pending-request prologue register allocation (same as the VIS pilot natives); logic verified
extern "C" char* fn_8010A090(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    float f = fn_8007F238();
    long idx = fn_8007E2C0();
    VIS_FLT(v + idx * 4, 0x12C) = f;
    return pc + 4;
}
