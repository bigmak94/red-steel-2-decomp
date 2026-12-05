// ViD engine core (LyN) and script VM natives for the ViD sector / always-apply tables. Packet D0165, main.dol 80079CF0-8007E4E4.
// ApplyAlwaysObjects, viewpoint rendering, view matrices, the script pointer-stack helpers and the object list natives.
#include "LyN/lyn.h"

class ViD;
class OBJ;
class WOR;
class K3D;
class BV_BoundingVolume;
struct MTH_tt_TrMatrix;
struct K3D_tt_ViewPoint { char pad0[4]; unsigned long f4; };

struct ViD_tt_View { char pad0[0x8C]; float vp[4]; unsigned long flags; };

// OBJ fields read directly (OBJ is opaque in lyn.h): apply-always link chains and flag words
struct OBJ_LinkA { char p0[4]; OBJ* f04; };
struct OBJ_LinkB { char p0[0x18]; OBJ* f18; };
struct OBJ_ {
    char p0[8]; OBJ_LinkA* f08;
    char p0C[0x18 - 0x0C]; unsigned long f18;
    char p1C[0x29 - 0x1C]; unsigned char f29;
    char p2A[0x8C - 0x2A]; OBJ_LinkB* f8C;
};

// OBJ member functions used by the ViD code
class OBJ {
public:
    long b_SameTickApplyAlways();
    void ApplyAlways();
    void RenderVP();
};

// ViD engine core: vtable, object list at +0x40BC (records, stride, count), apply-always table at +0x46E4 (stride 0x14),
// flag word at +0x7144, viewpoint records at +0x7AE8 (stride 0x118, count at +0x85D8)
class ViD {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    void ApplyAlwaysObjects();
    void ApplyAlways();
    void RenderViewpoint();
    void AddViewpoint(K3D_tt_ViewPoint* vp, MTH_tt_TrMatrix* trm);
    void RenderOneViewpoint(K3D_tt_ViewPoint* vp);
    void RenderView(ViD_tt_View* view);
    void RenderScene(ViD_tt_View* view, unsigned long flags, OBJ** objs, unsigned long n);
    void SetDisplayParams(ViD_tt_View* view, unsigned long flags);
    void CallCallback(unsigned long mode, void* data);
    long b_OBJCanApply(OBJ* o, unsigned char* p);
    char pad04[0x40BC - 4];
    char* objBase;                                       // +0x40BC object records
    unsigned long objStride;                             // +0x40C0
    char pad40C4[4];
    unsigned long objCount;                              // +0x40C8
    char pad40CC[0x7144 - 0x40CC];
    unsigned long flag7144;                              // +0x7144
};

// K3D render root (lbl_8054E178): virtual slot i is at 8 + 4*i
class K3D {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21();
    void InvertBackFaceCulling();
    void RenderViewpoint(bool b);
};

extern ViD* lbl_8054DD84;                               // the ViD manager
extern K3D* lbl_8054E178;                               // K3D render root
extern long lbl_8054DE20;                               // VM value pool offset (4 bytes per value)
extern long lbl_8054DE24;                               // VM pointer stack index
extern char* lbl_8054DE1C;                              // VM pointer stack base
extern char* lbl_8054DE18;                              // VM value pool base

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_8006CC74(ViD* self);
extern "C" long fn_80282558(K3D* k);
extern "C" void fn_80282560(K3D* k, long v);
extern "C" void fn_802858E4(K3D* k, long v);
extern "C" void fn_8007999C(ViD* self, ViD_tt_View* view);
extern "C" void MTH_Matrix44SetExtra__FP15MTH_tt_Matrix44(void* m);
extern "C" void MTH_Matrix44Transp33__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(void* d, const void* s);
extern "C" void ApplyAlways__3WORFv(WOR* w);
// the member b_OBJCanApply(OBJ*, unsigned char*) is called with two arguments only (r5 is not set in the original)
extern "C" long b_OBJCanApply__3ViDFP3OBJPUc(ViD* self, OBJ* o);
extern "C" long fn_8007E2C0();                          // pop long (defined below)
extern "C" unsigned long fn_8007E2EC();                 // pop pointer (defined below)
extern "C" void fn_8007E434(long v);                    // push long (defined below)
extern "C" long fn_8007E3E4(long i);                    // object record word i (defined below)
extern "C" void fn_8007E1C4(unsigned long k0, unsigned long k1, unsigned long k2, unsigned long k3);
extern "C" void fn_8007E314(unsigned long k0, unsigned long k1, unsigned long k2, unsigned long k3);

// NONMATCHING: 96% loop-index registers and the j-- placement differ (r29/r30 swapped)
// apply every always-object table (64 entries, 0x14 bytes each at +0x46E4); unlinks chained objects
void ViD::ApplyAlwaysObjects() {
    unsigned long i;
    unsigned long j;
    for (i = 0; i < 0x40; i++) {
        char* rec = (char*)this + i * 0x14;
        unsigned long count = *(unsigned long*)(rec + 0x46F0);
        for (j = 0; j < count; j++) {
            OBJ* obj = *(OBJ**)(*(char**)(rec + 0x46E4) + j * *(unsigned long*)(rec + 0x46E8));
            if (obj->b_SameTickApplyAlways()) {
                continue;
            }
            long r25 = 0;
            long r26 = 0;
            OBJ_* ob = (OBJ_*)obj;
            for (;;) {
                OBJ_LinkB* p = ob->f8C;
                if (p == 0) break;
                OBJ* q = p->f18;
                if (q == 0) break;
                if (q->b_SameTickApplyAlways()) break;
                ob = (OBJ_*)q;
                r25 = 1;
            }
            for (;;) {
                OBJ_LinkA* a = ob->f08;
                if (a == 0) break;
                OBJ* q = a->f04;
                if (q == 0) break;
                if (q->b_SameTickApplyAlways()) break;
                if (((OBJ_*)q)->f8C != ob->f8C) break;
                ob = (OBJ_*)q;
                r26 = 1;
            }
            ob->f18 &= ~0x80000UL;
            if (lbl_8054DD84->flag7144 != 0) {
                ob->f18 |= 0x02000000UL;
            } else {
                ob->f18 &= ~0x02000000UL;
            }
            OBJ* cur = (OBJ*)ob;
            if (b_OBJCanApply__3ViDFP3OBJPUc(this, cur)) {
                unsigned char before = ob->f29;
                cur->ApplyAlways();
                if (r26 == 0 && r25 == 0 && before != ob->f29) {
                    j--;
                }
            }
            if (r26 != 0 || r25 != 0) {
                j--;
            }
        }
    }
    this->flag7144 = (this->flag7144 == 0);
}

// NONMATCHING: 80% the original keeps the result in r3 and branches with bnelr; same logic
// an object is applied in the same tick when its flags allow it (bit 0x80000 blocks; bit 0x2000000 must match the ViD flag)
long OBJ::b_SameTickApplyAlways() {
    OBJ_* ob = (OBJ_*)this;
    unsigned long f = ob->f18;
    if (f & 0x80000) {
        return 0;
    }
    if (lbl_8054DD84->flag7144 != 0 && (f & 0x02000000)) {
        return 1;
    }
    if (lbl_8054DD84->flag7144 != 0 || (f & 0x02000000)) {
        return 0;
    }
    return 1;
}

// NONMATCHING: 99% register allocation of the loop counters
// render the viewpoints of the object table that can be applied
void ViD::RenderViewpoint() {
    unsigned long n = *(unsigned long*)((char*)this + 0x41DC);
    unsigned long i;
    for (i = 0; i < n; i++) {
        OBJ* o = *(OBJ**)(*(char**)((char*)this + 0x41D0) + i * *(unsigned long*)((char*)this + 0x41D4));
        if (o != 0) {
            if (b_OBJCanApply__3ViDFP3OBJPUc(this, o)) {
                o->RenderVP();
            }
        }
    }
}

// NONMATCHING: 68% the record matrix is copied with paired-single row pairs in the original; struct copy here
// append a viewpoint record (0x118 bytes, count at +0x85D8, max 10): its 4x4 transform is built from trm
extern "C" void fn_8003A7FC(void* dst, const void* src);
void ViD::AddViewpoint(K3D_tt_ViewPoint* vp, MTH_tt_TrMatrix* trm) {
    MTH_tt_Matrix44 m;
    unsigned long n;
    unsigned long off;
    if (fn_80282558(lbl_8054E178) != 0) {
        return;
    }
    if (*(unsigned long*)((char*)this + 0x85D8) == 0xA) {
        return;
    }
    n = *(unsigned long*)((char*)lbl_8054DD84 + 0x85D8);
    off = n * 0x118;
    memcpy((char*)this + off + 0x7AE8, vp, 0x118);
    MTH_M_VecCopy((MTH_tt_Vector3*)&m.m[3][0], (MTH_tt_Vector3*)((char*)trm + 0x80));
    MTH_Matrix44SetExtra__FP15MTH_tt_Matrix44(&m);
    MTH_M_VecCopy((MTH_tt_Vector3*)&m.m[2][0], (MTH_tt_Vector3*)((char*)trm + 0x50));
    fn_8003A7FC(&m.m[1][0], (char*)trm + 0x60);
    MTH_M_VecCopy((MTH_tt_Vector3*)&m.m[0][0], (MTH_tt_Vector3*)((char*)trm + 0x40));
    *(MTH_tt_Matrix44*)((char*)lbl_8054DD84 + off + 0x7AF4) = m;
    *(unsigned long*)((char*)this + 0x85D8) += 1;
    if (vp->f4 == 5) {
        *(unsigned long*)((char*)this + 0x85DC) += 1;
    }
}

// (RenderOneViewpoint: not written yet)

// 6 cube-face view matrices (face 0..5), then the transposed 3x3 part
void ComputeCubeViewMatrix(MTH_tt_Matrix44* m, unsigned long face) {
    float* f = (float*)m;
    MTH_tt_Matrix44 tmp;
    memset(m, 0, 0x40);
    MTH_Matrix44SetExtra__FP15MTH_tt_Matrix44(m);
    switch (face) {
    case 0:
        f[2] = 1.0f; f[5] = 1.0f; f[8] = -1.0f;
        break;
    case 1:
        f[2] = -1.0f; f[5] = 1.0f; f[8] = 1.0f;
        break;
    case 2:
        f[0] = 1.0f; f[6] = 1.0f; f[9] = -1.0f;
        break;
    case 3:
        f[0] = 1.0f; f[6] = -1.0f; f[9] = 1.0f;
        break;
    case 4:
        f[0] = 1.0f; f[5] = 1.0f; f[10] = 1.0f;
        break;
    case 5:
        f[0] = -1.0f; f[5] = 1.0f; f[10] = -1.0f;
        break;
    }
    tmp = *m;
    MTH_Matrix44Transp33__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(m, &tmp);
}

// the K3D back-face culling flag toggles
void K3D::InvertBackFaceCulling() {
    unsigned long* p = (unsigned long*)((char*)this + 0x450);
    *p = (*p == 0);
}

// NONMATCHING: 98% loop counter and offset registers swapped (r29/r31); 4-byte extra in the original
// one view: clear its buffer, callbacks 5 and 6 around the viewpoints and the scene
void ViD::RenderView(ViD_tt_View* view) {
    unsigned long buf[0x8C / 4];
    unsigned long off;
    unsigned long i;
    char* hi;
    memset(buf, 0, 0x8C);
    buf[0] = *(unsigned long*)((char*)lbl_8054E178 + 0x5D8);
    this->CallCallback(5, buf);
    hi = (char*)this + 0x10000;
    *(ViD_tt_View**)(hi - 0x7A1C) = view;
    this->RenderViewpoint();
    off = 0;
    i = 0;
    while (i < *(unsigned long*)(hi - 0x7A28)) {
        this->RenderOneViewpoint((K3D_tt_ViewPoint*)((char*)this + off + 0x7AE8));
        i++;
        off += 0x118;
    }
    *(unsigned long*)(hi - 0x7A28) = 0;
    *(unsigned long*)(hi - 0x7A24) = 0;
    fn_80282560(lbl_8054E178, 0);
    this->RenderScene(view, ((*(unsigned long*)((char*)lbl_8054DD84 + 0xC) == 0) ? 3 : 0), 0, 0);
    memset(buf, 0, 0x8C);
    buf[0] = *(unsigned long*)((char*)lbl_8054E178 + 0x5D8);
    this->CallCallback(6, buf);
}

// NONMATCHING: 99% one instruction order difference in the vtable calls
// scene pass for a view: display params, callback point and the K3D draw calls
void ViD::RenderScene(ViD_tt_View* view, unsigned long flags, OBJ** objs, unsigned long n) {
    this->SetDisplayParams(view, flags);
    if ((flags & 1) == 0) {
        fn_8007999C(this, view);
    }
    lbl_8054E178->s18();
    if (fn_80282558(lbl_8054E178) == 1) {
        lbl_8054E178->RenderViewpoint((view->flags & 0x800000) == 0);
    } else {
        fn_802858E4(lbl_8054E178, (view->flags & 0x800000) == 0);
    }
    lbl_8054E178->s19();
}

// apply the K3D pre-step, the always objects and the WOR list
void ViD::ApplyAlways() {
    unsigned long i;
    lbl_8054E178->s21();
    this->ApplyAlwaysObjects();
    for (i = 0; i < *(unsigned long*)((char*)this + 0x10); i++) {
        WOR* w = *(WOR**)((char*)this + 0x18 + i * 4);
        if (w != 0) {
            ApplyAlways__3WORFv(w);
        }
    }
}

// script native: pop 3 keys + 1 pointer, remove the table entry (pc + 4)
extern "C" char* fn_8007E268(char* pc) {
    unsigned long c;
    long b;
    long a;
    long d;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2EC();
    d = fn_8007E2C0();
    fn_8007E1C4(d, c, b, a);
    return pc + 4;
}

// script native: same pops, but adds the table entry (pc + 4)
extern "C" char* fn_8007E38C(char* pc) {
    unsigned long c;
    long b;
    long a;
    long d;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2EC();
    d = fn_8007E2C0();
    fn_8007E314(d, c, b, a);
    return pc + 4;
}

// script native: push the first long of object record n (pc + 4)
extern "C" char* fn_8007E3FC(char* pc) {
    fn_8007E434(fn_8007E3E4(fn_8007E2C0()));
    return pc + 4;
}

// script native: push the object count (pc + 4)
extern "C" char* fn_8007E474(char* pc) {
    fn_8007E434(lbl_8054DD84->objCount);
    return pc + 4;
}

// script native: drop the top value and push 0 (pc + 4)
extern "C" char* fn_8007E4AC(char* pc) {
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

// tail call of the ViD reapply with the manager
void ViD_Reapply_C() {
    fn_8006CC74(lbl_8054DD84);
}

// ---- helpers below: defined after their callers so that they are called out of line (bl) ----------------------

// NONMATCHING: 94% register allocation of the loop index and the table pointer
// remove the table entry equal to (k0,k1,k2,k3) (the first match): the last entry is moved into its slot.
// table at ViD+0x8A14, 16 bytes per entry, count at ViD+0x9A14
extern "C" void fn_8007E1C4(unsigned long k0, unsigned long k1, unsigned long k2, unsigned long k3) {
    unsigned long i;
    char* self = (char*)lbl_8054DD84;
    unsigned long n = *(unsigned long*)(self + 0x9A14);
    for (i = 0; i < n; i++) {
        char* ep = self + i * 16;
        if (k0 == *(unsigned long*)(ep + 0x8A14) && *(unsigned long*)(ep + 0x8A18) == k1 &&
            k2 == *(unsigned long*)(ep + 0x8A1C) && k3 == *(unsigned long*)(ep + 0x8A20)) {
            unsigned long c = *(unsigned long*)((char*)lbl_8054DD84 + 0x9A14);
            *(unsigned long*)((char*)lbl_8054DD84 + 0x9A14) = c - 1;
            unsigned long m = *(unsigned long*)((char*)lbl_8054DD84 + 0x9A14);
            if (i >= m) {
                return;
            }
            memcpy((char*)lbl_8054DD84 + 0x8A14 + i * 16, (char*)lbl_8054DD84 + 0x8A14 + m * 16, 16);
            return;
        }
    }
}

// pop a long from the VM value stack
extern "C" long fn_8007E2C0() {
    lbl_8054DE20 -= 4;
    lbl_8054DE24--;
    return *(long*)((char**)lbl_8054DE1C)[lbl_8054DE24];
}

// pop a pointer from the VM pointer stack (the value itself, not dereferenced)
extern "C" unsigned long fn_8007E2EC() {
    lbl_8054DE20 -= 4;
    lbl_8054DE24--;
    return ((unsigned long*)lbl_8054DE1C)[lbl_8054DE24];
}

// append the key (k0,k1,k2,k3) to the table at ViD+0x8A14 (count at ViD+0x9A14)
#define VID_TBL_PUT(k, off) *(unsigned long*)((char*)lbl_8054DD84 + 0x10000 + *(unsigned long*)((char*)lbl_8054DD84 + 0x10000 - 0x65EC) * 16 - 0x75EC + (off)) = (k)
extern "C" void fn_8007E314(unsigned long k0, unsigned long k1, unsigned long k2, unsigned long k3) {
    VID_TBL_PUT(k0, 0);
    VID_TBL_PUT(k1, 4);
    VID_TBL_PUT(k2, 8);
    VID_TBL_PUT(k3, 12);
    unsigned long* cnt = (unsigned long*)((char*)lbl_8054DD84 + 0x10000 - 0x65EC);
    *cnt = *cnt + 1;
}

// object record word at index i (stride objStride from objBase)
extern "C" long fn_8007E3E4(long i) {
    return *(long*)(lbl_8054DD84->objBase + i * lbl_8054DD84->objStride);
}

// NONMATCHING: 84% scheduling of the pool loads around the stores
// push a long on the VM value stack
extern "C" void fn_8007E434(long v) {
    *(long*)(lbl_8054DE18 + lbl_8054DE20) = v;
    long idx = lbl_8054DE24;
    char* base = lbl_8054DE18;
    long off = lbl_8054DE20;
    long next = idx + 1;
    char** stk = (char**)lbl_8054DE1C;
    stk[idx] = base + off;
    lbl_8054DE24 = next;
    lbl_8054DE20 += 4;
}
