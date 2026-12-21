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

// ViD parameter block (u4 at +4), the K3D basic camera (a ViD_tt_View on the stack: 0xA4 bytes, f0A0 = K3D state), the visibility state at lbl_8054E090
struct ViD_Params_ { char p0[4]; unsigned long u4; };
struct K3D_BasicCamera { char pad[0xA4]; void SetMatrix(const MTH_tt_Matrix44* m); void SetPerspective(unsigned long on); };
struct VisiStk_ { char p0[0x28A]; unsigned short cnt28A; unsigned long flags28C; unsigned long stack[1]; };
#define VPU(v, o) (*(unsigned long*)((char*)(v) + (o)))
#define VPF(v, o) (*(float*)((char*)(v) + (o)))
#define VPP(v, o) (*(void**)((char*)(v) + (o)))
#define K3DU(k, o) (*(unsigned long*)((char*)(k) + (o)))
extern K3D_BasicCamera* lbl_8054E194;
extern VisiStk_* lbl_8054E090;
extern float lbl_8054F354;
extern "C" void fn_802A26F0(void* buf);
extern "C" void fn_802A2720(void* buf, long flag);
extern "C" void fn_80282BE8(void* k3d, MTH_tt_Matrix44* a, MTH_tt_Matrix44* b, long c);
extern "C" void fn_802A2B44(void* view, float f);
extern "C" void fn_802A2B78(void* view, float f);
extern "C" void* fn_802A2B1C(char* view);
extern "C" void* fn_802A2B8C(void* p);
extern "C" void fn_800829D0(void* self, void* v);
extern "C" unsigned long fn_802825AC(void* self);
extern "C" void fn_802825B4(void* self, unsigned long m);
extern "C" unsigned long fn_80282F08(void* k);
extern "C" unsigned long fn_80282F18(void* k);
extern "C" void fn_80282F10(void* k, unsigned long v);
extern "C" void fn_80282F20(void* k, unsigned long v);
struct MTH_tt_Vector4 { float x, y, z, w; };
extern "C" void fn_80039174(MTH_tt_Matrix44* m, MTH_tt_Vector4 pl);   // MTH_Matrix44Reflect (plane passed by value)
void MTH_Matrix33MulTr(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* b, const MTH_tt_Matrix44* c);


// OBJ fields read directly (OBJ is opaque in lyn.h): apply-always link chains and flag words
struct OBJ_LinkA { char p0[4]; OBJ* f04; };
struct OBJ_LinkB { char p0[0x18]; OBJ* f18; };
struct OBJ_ {
    char p0[8]; OBJ_LinkA* f08;
    char p0C[0x18 - 0x0C]; unsigned long f18;
    char p1C[0x29 - 0x1C]; unsigned char f29;
    char p2A[0x8C - 0x2A]; OBJ_LinkB* f8C;
};

struct ViD_VPRec_ { char d[0x118]; };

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
    void RenderViewAssign(ViD_tt_View* view);
    ViD_Params_* pt_GetActiverRenderParams(unsigned long which);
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
    char pad7148[0x7AE8 - 0x7148];
    ViD_VPRec_ vpRec[10];                                // +0x7AE8 viewpoint records (K3D_tt_ViewPoint, 0x118 bytes)
    unsigned long vpCount;                               // +0x85D8 viewpoint records (max 10)
    unsigned long vpCount5;                              // +0x85DC records of kind 5
    unsigned long renderParam;                           // +0x85E0 render parameter of the current pass
    ViD_tt_View* curView;                                // +0x85E4 view being rendered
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
    void VP_SetViewPoints(K3D_tt_ViewPoint* vp);
    void VP_SetParam(unsigned long kind, unsigned long v, unsigned long idx);
    unsigned long VP_u32_GetParam(unsigned long kind, unsigned long idx);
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

// apply every always-object table (64 entries, 0x14 bytes each at +0x46E4); unlinks chained objects
void ViD::ApplyAlwaysObjects() {
    char* rec;
    unsigned long i;
    unsigned long j;
    unsigned long count;
    OBJ_* ob;
    long r26;
    long r25;
    OBJ* q;
    for (i = 0; i < 0x40; i++) {
        rec = (char*)this + i * 0x14;
        count = *(unsigned long*)(rec + 0x46F0);
        for (j = 0; j < count; j++) {
            ob = *(OBJ_**)(*(char**)(rec + 0x46E4) + j * *(unsigned long*)(rec + 0x46E8));
            if (((OBJ*)ob)->b_SameTickApplyAlways()) {
                continue;
            }
            r25 = 0;
            for (;;) {
                OBJ_LinkB* p = ob->f8C;
                if (p == 0) break;
                q = p->f18;
                if (q == 0) break;
                if (q->b_SameTickApplyAlways()) break;
                ob = (OBJ_*)q;
                r25 = 1;
            }
            r26 = 0;
            for (;;) {
                OBJ_LinkA* a = ob->f08;
                if (a == 0) break;
                q = a->f04;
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

// an object is applied in the same tick when its flags allow it (bit 0x80000 blocks; bit 0x2000000 must match the ViD flag)
long OBJ::b_SameTickApplyAlways() {
    OBJ_* ob = (OBJ_*)this;
    unsigned long f = ob->f18;
    if (f & 0x80000) {
        return 0;
    }
    long result = 1;
    long a = (lbl_8054DD84->flag7144 != 0 && (f & 0x02000000)) ? 1 : 0;
    if (!a) {
        long b = (lbl_8054DD84->flag7144 != 0 || (f & 0x02000000)) ? 1 : 0;
        if (b) result = 0;
    }
    return result;
}

// render the viewpoints of the object table that can be applied
void ViD::RenderViewpoint() {
    unsigned long i;
    unsigned long n = *(unsigned long*)((char*)this + 0x41DC);
    for (i = 0; i < n; i++) {
        OBJ* o = *(OBJ**)(*(char**)((char*)this + 0x41D0) + i * *(unsigned long*)((char*)this + 0x41D4));
        if (o != 0) {
            if (b_OBJCanApply__3ViDFP3OBJPUc(this, o)) {
                o->RenderVP();
            }
        }
    }
}

// NONMATCHING: 99.1% register allocation only (vp/trm/off in r29/r30/r31 instead of r31/r29/r30); the record copy is paired-single asm
// append a viewpoint record (0x118 bytes, count at +0x85D8, max 10): its 4x4 transform is built from trm
extern "C" void fn_8003A7FC(void* dst, const void* src);
void ViD::AddViewpoint(K3D_tt_ViewPoint* vp, MTH_tt_TrMatrix* trm) {
    MTH_tt_Matrix44 m;
    unsigned long n;
    unsigned long off;
    if (fn_80282558(lbl_8054E178) != 0) {
        return;
    }
    if (this->vpCount == 0xA) {
        return;
    }
    n = *(unsigned long*)((char*)lbl_8054DD84 + 0x85D8);
    off = n * 0x118;
    memcpy((char*)this + off + 0x7AE8, vp, 0x118);
    MTH_M_VecCopy((MTH_tt_Vector3*)&m.m[3][0], (MTH_tt_Vector3*)((char*)trm + 0x80));
    MTH_Matrix44SetExtra__FP15MTH_tt_Matrix44(&m);
    MTH_M_VecCopy((MTH_tt_Vector3*)&m.m[2][0], (MTH_tt_Vector3*)((char*)trm + 0x50));
    fn_8003A7FC(&m.m[1][0], (char*)trm + 0x60);
    {
        register char* _r = (char*)lbl_8054DD84 + off + 0x7AF4;
        register char* _m = (char*)&m;
        register const char* _t = (const char*)trm;
        asm {
            psq_l f1, 0x40(_t), 0, 0
            psq_st f1, 0(_m), 0, 0
            psq_l f0, 0x48(_t), 1, 0
            psq_st f0, 8(_m), 1, 0
            psq_l f0, 8(_m), 0, 0
            psq_st f1, 0(_r), 0, 0
            psq_st f0, 8(_r), 0, 0
            psq_l f0, 0x18(_m), 0, 0
            psq_l f1, 0x10(_m), 0, 0
            psq_st f1, 0x10(_r), 0, 0
            psq_st f0, 0x18(_r), 0, 0
            psq_l f0, 0x28(_m), 0, 0
            psq_l f1, 0x20(_m), 0, 0
            psq_st f1, 0x20(_r), 0, 0
            psq_st f0, 0x28(_r), 0, 0
            psq_l f0, 0x38(_m), 0, 0
            psq_l f1, 0x30(_m), 0, 0
            psq_st f1, 0x30(_r), 0, 0
            psq_st f0, 0x38(_r), 0, 0
        }
    }
    this->vpCount += 1;
    if (vp->f4 == 5) {
        this->vpCount5 += 1;
    }

}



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

// render one viewpoint record: camera setup from the record, push the view state, draw (per record kind), restore.
// record kind f8: 0 = scene with the K3D viewpoint state, 1/2/3 = scene with an object list (3 = list with flags 0x20 cleared)
// kind 4 (f4) = mirror: reflection plane through the viewpoint (normal at +0x1C, position at +0x3C, stored at +0xCC);
// kind 3 = cube map: 6 faces (index at +0xF4), each face matrix gets the viewpoint position as translation.
void ViD::RenderOneViewpoint(K3D_tt_ViewPoint* vp) {
    K3D_BasicCamera cam;
    MTH_tt_Matrix44 refl;
    MTH_tt_Matrix44 mulm;
    MTH_tt_Matrix44 view;
    MTH_tt_Matrix44 cube;
    MTH_tt_Vector4 plane;
    ViD_Params_* prm;
    float* cpos;                    // cube face translation (&cube.m[3][0]), kept in a saved register
    unsigned long saveW;
    unsigned long saveH;
    OBJ* one;
    float eps;
    fn_802A26F0(&cam);
    if ((K3DU(lbl_8054E178, 0x41C) & 0x100000) != 0) {
        fn_802A2720(&cam, -1);
        return;
    }
    prm = this->pt_GetActiverRenderParams(0);
    eps = 0.005f;
    fn_80282560(lbl_8054E178, 1);
    if (VPU(vp, 4) != 5 && VPU(vp, 0xEC) == 0) {
        fn_802A2720(&cam, -1);
        return;
    }
    if (VPU(vp, 4) == 4) {
        this->RenderViewAssign(*(ViD_tt_View**)((char*)this + 0x85E4));
        fn_80282BE8(lbl_8054E178, (MTH_tt_Matrix44*)((char*)vp + 0x4C), (MTH_tt_Matrix44*)((char*)vp + 0x8C), 0);
    }
    // push the visibility flags (count at +0x28A, flags at +0x28C, stack at +0x290)
    {
        VisiStk_* st = lbl_8054E090;
        st->stack[st->cnt28A++] = st->flags28C;
        st->flags28C = 0;
        st->flags28C = st->flags28C | 9;
    }
    fn_800829D0(this, &cam);
    fn_802A2B44(&cam, VPU(vp, 4) == 3 ? lbl_8054F354 : VPF(vp, 0xE4));
    fn_802A2B78(&cam, VPF(vp, 0xE4));
    cam.SetPerspective((VPU(vp, 0xE8) & 0x200) == 0);
    saveW = fn_80282F08(lbl_8054E178);
    saveH = fn_80282F18(lbl_8054E178);
    fn_80282F10(lbl_8054E178, VPU(vp, 0xDC));
    fn_80282F20(lbl_8054E178, VPU(vp, 0xE0));
    if (VPU(vp, 4) == 4) {
        K3DU(lbl_8054E178, 0x41C) = K3DU(lbl_8054E178, 0x41C) | 0x100000;
        lbl_8054E178->InvertBackFaceCulling();
        // mirror plane (n, -n.pos + eps), stored in the record at +0xCC
        {
            register double d;
            register float w2;
            register float nx;
            register float ny;
            register float nz;
            register float zero;
            register MTH_tt_Vector4* p = &plane;
            register char* v = (char*)vp;
            register float a;
            register float b;
            zero = 0.0f;
            nz = VPF(vp, 0x24);
            ny = VPF(vp, 0x20);
            nx = VPF(vp, 0x1C);
            asm {
                ps_merge00 nz, nz, zero
                psq_l a, 0x40(v), 0, 0
                ps_merge00 nx, nx, ny
                psq_st nz, 8(p), 0, 0
                psq_l b, 0x3c(v), 0, 0
                psq_st nx, 0(p), 0, 0
                psq_l ny, 4(p), 0, 0
                psq_st nx, 0xcc(v), 0, 0
                ps_mul a, a, ny
                ps_madd ny, b, nx, a
                ps_sum0 d, ny, a, a
            }
            plane.w = (float)-d + eps;
            asm {
                psq_l w2, 8(p), 0, 0
                psq_st w2, 0xd4(v), 0, 0
            }
        }
        fn_80039174(&refl, plane);
        MTH_Matrix33MulTr(&view, &refl, (MTH_tt_Vector3*)&refl.m[3][0], (MTH_tt_Matrix44*)fn_802A2B8C(lbl_8054E194));
        MTH_Matrix44SetExtra__FP15MTH_tt_Matrix44(&mulm);
        MTH_Matrix44Transp33__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(&mulm, &view);
        fn_8003A7FC(&mulm.m[3][0], &view.m[3][0]);
        {
            register float* _e = &mulm.m[3][0];
            register float* _b = (float*)&mulm;
            register float t0;
            register float t1;
            register float t2;
            register float t3;
            register float t4;
            register float t5;
            asm {
                psq_l t5, 0(_e), 0, 0
                psq_l t1, 0(_b), 0, 0
                psq_l t4, 8(_e), 1, 0
                ps_muls0 t3, t1, t5
                psq_l t1, 0x10(_b), 0, 0
                psq_l t0, 0x18(_b), 1, 0
                ps_madds1 t2, t1, t5, t3
                psq_l t1, 0x20(_b), 0, 0
                ps_madds0 t3, t1, t4, t2
                psq_l t2, 8(_b), 1, 0
                ps_merge00 t1, t2, t0
                psq_l t0, 0x28(_b), 1, 0
                psq_st t3, 0(_e), 0, 0
                ps_mul t2, t5, t1
                ps_mul t1, t4, t0
                ps_sum0 t0, t2, t0, t2
                ps_add t0, t1, t0
                psq_st t0, 8(_e), 1, 0
            }
        }
        lbl_8054E194->SetMatrix(&mulm);
    } else {
        lbl_8054E194->SetMatrix((MTH_tt_Matrix44*)((char*)vp + 0xC));
    }
    lbl_8054E178->VP_SetViewPoints(vp);
    if (VPU(vp, 4) == 3) {
        VPU(vp, 0xF4) = 0;
    }
    do {
        if (VPU(vp, 4) == 3) {
            lbl_8054E178->VP_SetParam(1, VPU(vp, 0xF4), 1);
            ComputeCubeViewMatrix(&cube, lbl_8054E178->VP_u32_GetParam(1, 1));
            {
                register float* _d;
                cpos = &cube.m[3][0];
                _d = cpos;
                register char* _s = (char*)vp;
                register float _t;
                asm {
                    psq_l _t, 0x3c(_s), 0, 0
                    psq_st _t, 0(_d), 0, 0
                    psq_l _t, 0x44(_s), 1, 0
                    psq_st _t, 8(_d), 1, 0
                }
            }
            lbl_8054E194->SetMatrix(&cube);
        }
        cam.SetMatrix((const MTH_tt_Matrix44*)fn_802A2B1C((char*)lbl_8054E194));
        if (VPU(vp, 8) == 0) {
            {
                unsigned long saveFlags = fn_802825AC(lbl_8054E178);
                if (VPU(vp, 4) == 3) {
                    *(unsigned long*)((char*)this + 0x85E0) = VPU(vp, 0x108);
                } else {
                    *(unsigned long*)((char*)this + 0x85E0) = prm->u4;
                }
                this->RenderScene((ViD_tt_View*)&cam, 3, 0, 0);
                fn_802825B4(lbl_8054E178, saveFlags);
            }
        } else if (VPU(vp, 8) == 1) {
            one = (OBJ*)VPP(vp, 0x104);
            *(unsigned long*)((char*)this + 0x85E0) = VPU(vp, 0x108);
            this->RenderScene((ViD_tt_View*)&cam, 3, &one, 1);
        } else if (VPU(vp, 8) == 2) {
            *(unsigned long*)((char*)this + 0x85E0) = VPU(vp, 0x10C);
            this->RenderScene((ViD_tt_View*)&cam, 3, (OBJ**)VPP(vp, 0x104), VPU(vp, 0x108));
        } else if (VPU(vp, 8) == 3) {
            {
                OBJ** objs = (OBJ**)VPP(vp, 0x104);
                unsigned long cnt = VPU(vp, 0x108);
                unsigned long* saved = (unsigned long*)VPP(vp, 0x110);
                unsigned long i;
                for (i = 0; i < cnt; i++) {
                    if (objs[i] != 0) {
                        saved[i] = *(unsigned long*)((char*)objs[i] + 0x14);
                        *(unsigned long*)((char*)objs[i] + 0x14) &= 0xFFFFFFDFUL;
                    }
                }
                *(unsigned long*)((char*)this + 0x85E0) = prm->u4;
                this->RenderScene((ViD_tt_View*)&cam, 3, 0, 0);
                for (i = 0; i < cnt; i++) {
                    if (objs[i] != 0) {
                        *(unsigned long*)((char*)objs[i] + 0x14) = saved[i];
                    }
                }
            }
        }
    } while (VPU(vp, 4) == 3 && ++VPU(vp, 0xF4) < 6);
    if ((K3DU(lbl_8054E178, 0x41C) & 0x100000) != 0) {
        K3DU(lbl_8054E178, 0x41C) = K3DU(lbl_8054E178, 0x41C) & 0xFFEFFFFF;
        lbl_8054E178->InvertBackFaceCulling();
    }
    fn_80282F10(lbl_8054E178, saveW);
    fn_80282F20(lbl_8054E178, saveH);
    {
        VisiStk_* st = lbl_8054E090;
        st->flags28C = st->stack[--st->cnt28A];
    }
    fn_802A2720(&cam, -1);
}

// the K3D back-face culling flag toggles
void K3D::InvertBackFaceCulling() {
    unsigned long* p = (unsigned long*)((char*)this + 0x450);
    *p = (*p == 0);
}

// one view: clear its buffer, callbacks 5 and 6 around the viewpoints and the scene
void ViD::RenderView(ViD_tt_View* view) {
    unsigned long buf[0x8C / 4];
    unsigned long i;
    memset(buf, 0, 0x8C);
    buf[0] = *(unsigned long*)((char*)lbl_8054E178 + 0x5D8);
    this->CallCallback(5, buf);
    this->curView = view;
    this->RenderViewpoint();
    for (i = 0; i < this->vpCount; i++) {
        this->RenderOneViewpoint((K3D_tt_ViewPoint*)&this->vpRec[i]);
    }
    this->vpCount = 0;
    this->vpCount5 = 0;
    fn_80282560(lbl_8054E178, 0);
    this->RenderScene(view, ((*(unsigned long*)((char*)lbl_8054DD84 + 0xC) == 0) ? 3 : 0), 0, 0);
    memset(buf, 0, 0x8C);
    buf[0] = *(unsigned long*)((char*)lbl_8054E178 + 0x5D8);
    this->CallCallback(6, buf);
}

// scene pass for a view: display params, callback point and the K3D draw calls
void ViD::RenderScene(ViD_tt_View* view, unsigned long flags, OBJ** objs, unsigned long n) {
    this->SetDisplayParams(view, flags);
    if ((flags & 1) == 0) {
        fn_8007999C(this, view);
    }
    lbl_8054E178->s18();
    if ((unsigned long)fn_80282558(lbl_8054E178) == 1) {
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

// registers the 273 ViD script natives with the native table lbl_804B2904 (packet D0165).
// Each block builds a {fn, key, 0} record and calls fn_80025B18(table, key, record); key = (hi << 16) - 1.
struct ViD_NReg_ { void (*fn)(); unsigned long key; unsigned long zero; };
extern char lbl_804B2904[0x28];
extern "C" void fn_80025B18(void* tbl, unsigned long key, void** ent);
extern "C" void fn_8017C208();
extern "C" void fn_8007ECF4();
extern "C" void fn_8007ED30();
extern "C" void fn_8007ED6C();
extern "C" void fn_8007EE8C();
extern "C" void fn_8007EDF4();
extern "C" void fn_8007EE44();
extern "C" void fn_8007EF14();
extern "C" void fn_8007F0C4();
extern "C" void fn_8007EF9C();
extern "C" void fn_8007EFDC();
extern "C" void fn_8007EDB0();
extern "C" void fn_8007EECC();
extern "C" void fn_8007F150();
extern "C" void fn_8007F264();
extern "C" void fn_8007F204();
extern "C" void fn_8007F2D8();
extern "C" void fn_8007F30C();
extern "C" void fn_8007F340();
extern "C" void fn_8007F374();
extern "C" void fn_8007F3AC();
extern "C" void fn_8007F3E4();
extern "C" void fn_8007F1C8();
extern "C" void fn_8007F41C();
extern "C" void fn_8007F4B4();
extern "C" void fn_8007F558();
extern "C" void fn_8007F640();
extern "C" void fn_8007F73C();
extern "C" void fn_8007F8F4();
extern "C" void fn_8007FB68();
extern "C" void fn_8007FBA0();
extern "C" void fn_8007F030();
extern "C" void fn_8007F18C();
extern "C" void fn_8007F114();
extern "C" void fn_8007EF5C();
extern "C" void fn_8007F468();
extern "C" void fn_8007F508();
extern "C" void fn_8007F5B0();
extern "C" void fn_8007F6C8();
extern "C" void fn_8007F5FC();
extern "C" void fn_8007F8B0();
extern "C" void fn_8007F704();
extern "C" void fn_8007F960();
extern "C" void fn_8007F9CC();
extern "C" void fn_8007FA04();
extern "C" void fn_8007FA60();
extern "C" void fn_8007FAC4();
extern "C" void fn_8007FB1C();
extern "C" void fn_8007FBE0();
extern "C" void fn_8007FC20();
extern "C" void fn_8007FC60();
extern "C" void fn_8007FCA0();
extern "C" void fn_8007FCE4();
extern "C" void fn_80080C90();
extern "C" void fn_8007F778();
extern "C" void fn_8007FD1C();
extern "C" void fn_80080CC8();
extern "C" void fn_80080D10();
extern "C" void fn_8008005C();
extern "C" void fn_800800A0();
extern "C" void fn_8008033C();
extern "C" void fn_800800D8();
extern "C" void fn_80080114();
extern "C" void fn_80080154();
extern "C" void fn_80080250();
extern "C" void fn_800802F0();
extern "C" void fn_8007F68C();
extern "C" void fn_8007FD54();
extern "C" void fn_8007FEAC();
extern "C" void fn_8007FEDC();
extern "C" void fn_8007FD8C();
extern "C" void fn_8007FF14();
extern "C" void fn_8007FF80();
extern "C" void fn_8007FF48();
extern "C" void fn_8007FFEC();
extern "C" void fn_8007FFB4();
extern "C" void fn_80080020();
extern "C" void fn_8007FE50();
extern "C" void fn_80080374();
extern "C" void fn_800803B8();
extern "C" void fn_800803F0();
extern "C" void fn_80080428();
extern "C" void fn_80080470();
extern "C" void fn_800804A4();
extern "C" void fn_800804E4();
extern "C" void fn_8008051C();
extern "C" void fn_8008055C();
extern "C" void fn_800805D4();
extern "C" void fn_8008060C();
extern "C" void fn_80080654();
extern "C" void fn_8008068C();
extern "C" void fn_800806C8();
extern "C" void fn_80080710();
extern "C" void fn_800807C8();
extern "C" void fn_80080830();
extern "C" void fn_80080874();
extern "C" void fn_800808AC();
extern "C" void fn_800808F0();
extern "C" void fn_80080930();
extern "C" void fn_80080968();
extern "C" void fn_800809AC();
extern "C" void fn_800809E4();
extern "C" void fn_80080A20();
extern "C" void fn_80080A68();
extern "C" void fn_80080A9C();
extern "C" void fn_80080AD4();
extern "C" void fn_80080B0C();
extern "C" void fn_80080B48();
extern "C" void fn_80080B7C();
extern "C" void fn_80080C04();
extern "C" void fn_80080D90();
extern "C" void fn_80080E00();
extern "C" void fn_80080D24();
extern "C" void fn_80080E40();
extern "C" void fn_80080E84();
extern "C" void fn_80080EB8();
extern "C" void fn_80080EF0();
extern "C" void fn_80080F30();
extern "C" void fn_80080FA0();
extern "C" void fn_80080FD4();
extern "C" void fn_80081008();
extern "C" void fn_80081044();
extern "C" void fn_80081078();
extern "C" void fn_800810AC();
extern "C" void fn_80080D5C();
extern "C" void fn_800810E4();
extern "C" void fn_80080F64();
extern "C" void fn_80081124();
extern "C" void fn_80080DC8();
extern "C" void fn_800814AC();
extern "C" void fn_80081554();
extern "C" void fn_80081610();
extern "C" void fn_80081650();
extern "C" void fn_800815A8();
extern "C" void fn_80081164();
extern "C" void fn_8008119C();
extern "C" void fn_800811DC();
extern "C" void fn_8008121C();
extern "C" void fn_80081310();
extern "C" void fn_80081364();
extern "C" void fn_8008139C();
extern "C" void fn_800813D8();
extern "C" void fn_80081414();
extern "C" void fn_80081458();
extern "C" void fn_80081704();
extern "C" void fn_80081754();
extern "C" void fn_8008194C();
extern "C" void fn_800819A4();
extern "C" void fn_80081B60();
extern "C" void fn_80081E20();
extern "C" void fn_80082044();
extern "C" void fn_80081C24();
extern "C" void fn_800820E8();
extern "C" void fn_80081C80();
extern "C" void fn_80081BE8();
extern "C" void fn_80082694();
extern "C" void fn_80082260();
extern "C" void fn_80082488();
extern "C" void fn_80082700();
extern "C" void fn_80082360();
extern "C" void fn_800825D8();
extern "C" void fn_80081BAC();
extern "C" void fn_80081808();
extern "C" void fn_80081870();
extern "C" void fn_800818D4();
extern "C" void fn_800827CC();
extern "C" void fn_800819FC();
extern "C" void fn_80081A54();
extern "C" void fn_80081AAC();
extern "C" void fn_80081B24();
extern "C" void fn_80081AE8();
extern "C" void fn_80081CD4();
extern "C" void fn_8008289C();
extern "C" void fn_80082920();
extern "C" void fn_8008298C();
extern "C" char* fn_8007E38C(char* pc);
extern "C" char* fn_8007E268(char* pc);
extern "C" char* fn_8007E474(char* pc);
extern "C" char* fn_8007E3FC(char* pc);
extern "C" void fn_8007E894();
extern "C" void fn_8007E8C4();
extern "C" void fn_8007E974();
extern "C" void fn_8007E8F8();
extern "C" void fn_8007E940();
extern "C" char* fn_8007E4AC(char* pc);
extern "C" void fn_8007E548();
extern "C" void fn_8007E624();
extern "C" void fn_8007E6A0();
extern "C" void fn_8007E740();
extern "C" void fn_8007E594();
extern "C" void fn_8007E5DC();
extern "C" void fn_8007E6F4();
extern "C" void fn_8007E774();
extern "C" void fn_8007E824();
extern "C" void fn_8007E858();
extern "C" void fn_8007EC70();
extern "C" void fn_8007ECB0();
extern "C" void fn_8007E4EC();
extern "C" void fn_8007E9AC();
extern "C" void fn_8007E9E0();
extern "C" void fn_8007EA18();
extern "C" void fn_8007EA50();
extern "C" void fn_8007E860();
extern "C" void fn_8017F614();
extern "C" void fn_8017F688();
extern "C" void fn_8017F6E0();
extern "C" void fn_8017FE0C();
extern "C" void fn_8017FCB8();
extern "C" void fn_8017FD10();
extern "C" void fn_8017F738();
extern "C" void fn_8017F7B4();
extern "C" void fn_8017F838();
extern "C" void fn_8017F8B4();
extern "C" void fn_8017F930();
extern "C" void fn_8017F998();
extern "C" void fn_8017FA38();
extern "C" void fn_8017FA88();
extern "C" void fn_8017FAD8();
extern "C" void fn_8017FB40();
extern "C" void fn_8017FBA8();
extern "C" void fn_8017FC60();
extern "C" void fn_8017FD6C();
extern "C" void fn_8017FDBC();
extern "C" void fn_8017FEB0();
extern "C" void fn_8017FEF4();
extern "C" void fn_8017FE64();
extern "C" void fn_8017FF38();
extern "C" void fn_8017FF88();
extern "C" void fn_8017FFD4();
extern "C" void fn_80180018();
extern "C" void fn_80180064();
extern "C" void fn_801800CC();
extern "C" void fn_8017FC14();
extern "C" void fn_80180110();
extern "C" void fn_80180154();
extern "C" void fn_801801A0();
extern "C" void fn_801A80F0();
extern "C" void fn_801A834C();
extern "C" void fn_801A8318();
extern "C" void fn_801A8184();
extern "C" void fn_801A8188();
extern "C" void fn_801A81CC();
extern "C" void fn_801A8268();
extern "C" void fn_801A82A0();
extern "C" void fn_801A82E0();
extern "C" void fn_801A8384();
extern "C" void fn_801A8418();
extern "C" void fn_801A845C();
extern "C" void fn_801A8498();
extern "C" void fn_801A84CC();
extern "C" void fn_801A8504();
extern "C" void fn_801A853C();
extern "C" void fn_801A858C();
extern "C" void fn_801A85DC();
extern "C" void fn_801A862C();
extern "C" void fn_801A867C();
extern "C" void fn_801A86C0();
extern "C" void fn_801A8704();
extern "C" void fn_801A8780();
extern "C" void fn_801A8810();
extern "C" void fn_801A8870();
extern "C" void fn_801A841C();
extern "C" void fn_801A8134();
extern "C" void fn_801A83BC();
extern "C" void fn_801A873C();
extern "C" void fn_801A9904();
extern "C" void fn_801A9924();
extern "C" void fn_8007EA84();
extern "C" void fn_8007EB38();
extern "C" void fn_8007EAC0();
extern "C" void fn_8007EC30();
extern "C" void fn_8007EC60();
extern "C" void fn_8007EB74();
extern "C" void fn_8007EAF4();
// NONMATCHING: 98% the 33 keys built as lis+addis+subi in the original (here folded to one constant); store order matches;
// logic verified (all 273 registrations emulated on both sides: same function, key and order)
extern "C" void fn_8007A9A0() {
    ViD_NReg_ n0, n1, n2, n3, n4, n5, n6, n7;
    ViD_NReg_ n8, n9, n10, n11, n12, n13, n14, n15;
    ViD_NReg_ n16, n17, n18, n19, n20, n21, n22, n23;
    ViD_NReg_ n24, n25, n26, n27, n28, n29, n30, n31;
    ViD_NReg_ n32, n33, n34, n35, n36, n37, n38, n39;
    ViD_NReg_ n40, n41, n42, n43, n44, n45, n46, n47;
    ViD_NReg_ n48, n49, n50, n51, n52, n53, n54, n55;
    ViD_NReg_ n56, n57, n58, n59, n60, n61, n62, n63;
    ViD_NReg_ n64, n65, n66, n67, n68, n69, n70, n71;
    ViD_NReg_ n72, n73, n74, n75, n76, n77, n78, n79;
    ViD_NReg_ n80, n81, n82, n83, n84, n85, n86, n87;
    ViD_NReg_ n88, n89, n90, n91, n92, n93, n94, n95;
    ViD_NReg_ n96, n97, n98, n99, n100, n101, n102, n103;
    ViD_NReg_ n104, n105, n106, n107, n108, n109, n110, n111;
    ViD_NReg_ n112, n113, n114, n115, n116, n117, n118, n119;
    ViD_NReg_ n120, n121, n122, n123, n124, n125, n126, n127;
    ViD_NReg_ n128, n129, n130, n131, n132, n133, n134, n135;
    ViD_NReg_ n136, n137, n138, n139, n140, n141, n142, n143;
    ViD_NReg_ n144, n145, n146, n147, n148, n149, n150, n151;
    ViD_NReg_ n152, n153, n154, n155, n156, n157, n158, n159;
    ViD_NReg_ n160, n161, n162, n163, n164, n165, n166, n167;
    ViD_NReg_ n168, n169, n170, n171, n172, n173, n174, n175;
    ViD_NReg_ n176, n177, n178, n179, n180, n181, n182, n183;
    ViD_NReg_ n184, n185, n186, n187, n188, n189, n190, n191;
    ViD_NReg_ n192, n193, n194, n195, n196, n197, n198, n199;
    ViD_NReg_ n200, n201, n202, n203, n204, n205, n206, n207;
    ViD_NReg_ n208, n209, n210, n211, n212, n213, n214, n215;
    ViD_NReg_ n216, n217, n218, n219, n220, n221, n222, n223;
    ViD_NReg_ n224, n225, n226, n227, n228, n229, n230, n231;
    ViD_NReg_ n232, n233, n234, n235, n236, n237, n238, n239;
    ViD_NReg_ n240, n241, n242, n243, n244, n245, n246, n247;
    ViD_NReg_ n248, n249, n250, n251, n252, n253, n254, n255;
    ViD_NReg_ n256, n257, n258, n259, n260, n261, n262, n263;
    ViD_NReg_ n264, n265, n266, n267, n268, n269, n270, n271;
    ViD_NReg_ n272;
    memset(&n0, 0, 0xc);
    n0.fn = (void (*)())(fn_8007ECF4);
    n0.key = 0x0064FFFF;
    fn_80025B18(lbl_804B2904, n0.key, (void**)&n0);
    memset(&n1, 0, 0xc);
    n1.fn = (void (*)())(fn_8007ED30);
    n1.key = 0x0065FFFF;
    fn_80025B18(lbl_804B2904, n1.key, (void**)&n1);
    memset(&n2, 0, 0xc);
    n2.fn = (void (*)())(fn_8007ED6C);
    n2.key = 0x0066FFFF;
    fn_80025B18(lbl_804B2904, n2.key, (void**)&n2);
    memset(&n3, 0, 0xc);
    n3.fn = (void (*)())(fn_8007EE8C);
    n3.key = 0x006DFFFF;
    fn_80025B18(lbl_804B2904, n3.key, (void**)&n3);
    memset(&n4, 0, 0xc);
    n4.fn = (void (*)())(fn_8007EDF4);
    n4.key = 0x006EFFFF;
    fn_80025B18(lbl_804B2904, n4.key, (void**)&n4);
    memset(&n5, 0, 0xc);
    n5.fn = (void (*)())(fn_8007EE44);
    n5.key = 0x006FFFFF;
    fn_80025B18(lbl_804B2904, n5.key, (void**)&n5);
    memset(&n6, 0, 0xc);
    n6.fn = (void (*)())(fn_8007EF14);
    n6.key = 0x0070FFFF;
    fn_80025B18(lbl_804B2904, n6.key, (void**)&n6);
    memset(&n7, 0, 0xc);
    n7.fn = (void (*)())(fn_8007F0C4);
    n7.key = 0x0071FFFF;
    fn_80025B18(lbl_804B2904, n7.key, (void**)&n7);
    memset(&n8, 0, 0xc);
    n8.fn = (void (*)())(fn_8007EF9C);
    n8.key = 0x0072FFFF;
    fn_80025B18(lbl_804B2904, n8.key, (void**)&n8);
    memset(&n9, 0, 0xc);
    n9.fn = (void (*)())(fn_8007EFDC);
    n9.key = 0x0073FFFF;
    fn_80025B18(lbl_804B2904, n9.key, (void**)&n9);
    memset(&n10, 0, 0xc);
    n10.fn = (void (*)())(fn_8007EDB0);
    n10.key = 0x0074FFFF;
    fn_80025B18(lbl_804B2904, n10.key, (void**)&n10);
    memset(&n11, 0, 0xc);
    n11.fn = (void (*)())(fn_8007EECC);
    n11.key = 0x0075FFFF;
    fn_80025B18(lbl_804B2904, n11.key, (void**)&n11);
    memset(&n12, 0, 0xc);
    n12.fn = (void (*)())(fn_8007F150);
    n12.key = 0x0078FFFF;
    fn_80025B18(lbl_804B2904, n12.key, (void**)&n12);
    memset(&n13, 0, 0xc);
    n13.fn = (void (*)())(fn_8007F264);
    n13.key = 0x0079FFFF;
    fn_80025B18(lbl_804B2904, n13.key, (void**)&n13);
    memset(&n14, 0, 0xc);
    n14.fn = (void (*)())(fn_8007F204);
    n14.key = 0x007AFFFF;
    fn_80025B18(lbl_804B2904, n14.key, (void**)&n14);
    memset(&n15, 0, 0xc);
    n15.fn = (void (*)())(fn_8007F2D8);
    n15.key = 0x007BFFFF;
    fn_80025B18(lbl_804B2904, n15.key, (void**)&n15);
    memset(&n16, 0, 0xc);
    n16.fn = (void (*)())(fn_8007F30C);
    n16.key = 0x007CFFFF;
    fn_80025B18(lbl_804B2904, n16.key, (void**)&n16);
    memset(&n17, 0, 0xc);
    n17.fn = (void (*)())(fn_8007F340);
    n17.key = 0x007DFFFF;
    fn_80025B18(lbl_804B2904, n17.key, (void**)&n17);
    memset(&n18, 0, 0xc);
    n18.fn = (void (*)())(fn_8007F374);
    n18.key = 0x007EFFFF;
    fn_80025B18(lbl_804B2904, n18.key, (void**)&n18);
    memset(&n19, 0, 0xc);
    n19.fn = (void (*)())(fn_8007F3AC);
    n19.key = 0x007FFFFF;
    fn_80025B18(lbl_804B2904, n19.key, (void**)&n19);
    memset(&n20, 0, 0xc);
    n20.fn = (void (*)())(fn_8007F3E4);
    n20.key = 0x0080FFFF;
    fn_80025B18(lbl_804B2904, n20.key, (void**)&n20);
    memset(&n21, 0, 0xc);
    n21.fn = (void (*)())(fn_8007F1C8);
    n21.key = 0x0081FFFF;
    fn_80025B18(lbl_804B2904, n21.key, (void**)&n21);
    memset(&n22, 0, 0xc);
    n22.fn = (void (*)())(fn_8007F41C);
    n22.key = 0x0082FFFF;
    fn_80025B18(lbl_804B2904, n22.key, (void**)&n22);
    memset(&n23, 0, 0xc);
    n23.fn = (void (*)())(fn_8007F4B4);
    n23.key = 0x0083FFFF;
    fn_80025B18(lbl_804B2904, n23.key, (void**)&n23);
    memset(&n24, 0, 0xc);
    n24.fn = (void (*)())(fn_8007F558);
    n24.key = 0x0084FFFF;
    fn_80025B18(lbl_804B2904, n24.key, (void**)&n24);
    memset(&n25, 0, 0xc);
    n25.fn = (void (*)())(fn_8007F640);
    n25.key = 0x0085FFFF;
    fn_80025B18(lbl_804B2904, n25.key, (void**)&n25);
    memset(&n26, 0, 0xc);
    n26.fn = (void (*)())(fn_8007F73C);
    n26.key = 0x0086FFFF;
    fn_80025B18(lbl_804B2904, n26.key, (void**)&n26);
    memset(&n27, 0, 0xc);
    n27.fn = (void (*)())(fn_8007F8F4);
    n27.key = 0x0087FFFF;
    fn_80025B18(lbl_804B2904, n27.key, (void**)&n27);
    memset(&n28, 0, 0xc);
    n28.fn = (void (*)())(fn_8007FB68);
    n28.key = 0x0088FFFF;
    fn_80025B18(lbl_804B2904, n28.key, (void**)&n28);
    memset(&n29, 0, 0xc);
    n29.fn = (void (*)())(fn_8007FBA0);
    n29.key = 0x0089FFFF;
    fn_80025B18(lbl_804B2904, n29.key, (void**)&n29);
    memset(&n30, 0, 0xc);
    n30.fn = (void (*)())(fn_8007F030);
    n30.key = 0x008CFFFF;
    fn_80025B18(lbl_804B2904, n30.key, (void**)&n30);
    memset(&n31, 0, 0xc);
    n31.fn = (void (*)())(fn_8007F18C);
    n31.key = 0x008DFFFF;
    fn_80025B18(lbl_804B2904, n31.key, (void**)&n31);
    memset(&n32, 0, 0xc);
    n32.fn = (void (*)())(fn_8007F114);
    n32.key = 0x008EFFFF;
    fn_80025B18(lbl_804B2904, n32.key, (void**)&n32);
    memset(&n33, 0, 0xc);
    n33.fn = (void (*)())(fn_8007EF5C);
    n33.key = 0x008FFFFF;
    fn_80025B18(lbl_804B2904, n33.key, (void**)&n33);
    memset(&n34, 0, 0xc);
    n34.fn = (void (*)())(fn_8007F468);
    n34.key = 0x0096FFFF;
    fn_80025B18(lbl_804B2904, n34.key, (void**)&n34);
    memset(&n35, 0, 0xc);
    n35.fn = (void (*)())(fn_8007F508);
    n35.key = 0x0097FFFF;
    fn_80025B18(lbl_804B2904, n35.key, (void**)&n35);
    memset(&n36, 0, 0xc);
    n36.fn = (void (*)())(fn_8007F5B0);
    n36.key = 0x0098FFFF;
    fn_80025B18(lbl_804B2904, n36.key, (void**)&n36);
    memset(&n37, 0, 0xc);
    n37.fn = (void (*)())(fn_8007F6C8);
    n37.key = 0x0099FFFF;
    fn_80025B18(lbl_804B2904, n37.key, (void**)&n37);
    memset(&n38, 0, 0xc);
    n38.fn = (void (*)())(fn_8007F5FC);
    n38.key = 0x0090FFFF;
    fn_80025B18(lbl_804B2904, n38.key, (void**)&n38);
    memset(&n39, 0, 0xc);
    n39.fn = (void (*)())(fn_8007F8B0);
    n39.key = 0x0091FFFF;
    fn_80025B18(lbl_804B2904, n39.key, (void**)&n39);
    memset(&n40, 0, 0xc);
    n40.fn = (void (*)())(fn_8007F704);
    n40.key = 0x0092FFFF;
    fn_80025B18(lbl_804B2904, n40.key, (void**)&n40);
    memset(&n41, 0, 0xc);
    n41.fn = (void (*)())(fn_8007F960);
    n41.key = 0x009AFFFF;
    fn_80025B18(lbl_804B2904, n41.key, (void**)&n41);
    memset(&n42, 0, 0xc);
    n42.fn = (void (*)())(fn_8007F9CC);
    n42.key = 0x009BFFFF;
    fn_80025B18(lbl_804B2904, n42.key, (void**)&n42);
    memset(&n43, 0, 0xc);
    n43.fn = (void (*)())(fn_8007FA04);
    n43.key = 0x009CFFFF;
    fn_80025B18(lbl_804B2904, n43.key, (void**)&n43);
    memset(&n44, 0, 0xc);
    n44.fn = (void (*)())(fn_8007FA60);
    n44.key = 0x009DFFFF;
    fn_80025B18(lbl_804B2904, n44.key, (void**)&n44);
    memset(&n45, 0, 0xc);
    n45.fn = (void (*)())(fn_8007FAC4);
    n45.key = 0x009EFFFF;
    fn_80025B18(lbl_804B2904, n45.key, (void**)&n45);
    memset(&n46, 0, 0xc);
    n46.fn = (void (*)())(fn_8007FB1C);
    n46.key = 0x009FFFFF;
    fn_80025B18(lbl_804B2904, n46.key, (void**)&n46);
    memset(&n47, 0, 0xc);
    n47.fn = (void (*)())(fn_8007FBE0);
    n47.key = 0x00A0FFFF;
    fn_80025B18(lbl_804B2904, n47.key, (void**)&n47);
    memset(&n48, 0, 0xc);
    n48.fn = (void (*)())(fn_8007FC20);
    n48.key = 0x00A1FFFF;
    fn_80025B18(lbl_804B2904, n48.key, (void**)&n48);
    memset(&n49, 0, 0xc);
    n49.fn = (void (*)())(fn_8007FC60);
    n49.key = 0x00A2FFFF;
    fn_80025B18(lbl_804B2904, n49.key, (void**)&n49);
    memset(&n50, 0, 0xc);
    n50.fn = (void (*)())(fn_8007FCA0);
    n50.key = 0x00A3FFFF;
    fn_80025B18(lbl_804B2904, n50.key, (void**)&n50);
    memset(&n51, 0, 0xc);
    n51.fn = (void (*)())(fn_8007FCE4);
    n51.key = 0x00A4FFFF;
    fn_80025B18(lbl_804B2904, n51.key, (void**)&n51);
    memset(&n52, 0, 0xc);
    n52.fn = (void (*)())(fn_80080C90);
    n52.key = 0x00A5FFFF;
    fn_80025B18(lbl_804B2904, n52.key, (void**)&n52);
    memset(&n53, 0, 0xc);
    n53.fn = (void (*)())(fn_8007F778);
    n53.key = 0x00A6FFFF;
    fn_80025B18(lbl_804B2904, n53.key, (void**)&n53);
    memset(&n54, 0, 0xc);
    n54.fn = (void (*)())(fn_8007FD1C);
    n54.key = 0x00A7FFFF;
    fn_80025B18(lbl_804B2904, n54.key, (void**)&n54);
    memset(&n55, 0, 0xc);
    n55.fn = (void (*)())(fn_80080CC8);
    n55.key = 0x00A8FFFF;
    fn_80025B18(lbl_804B2904, n55.key, (void**)&n55);
    memset(&n56, 0, 0xc);
    n56.fn = (void (*)())(fn_80080D10);
    n56.key = 0x00A9FFFF;
    fn_80025B18(lbl_804B2904, n56.key, (void**)&n56);
    memset(&n57, 0, 0xc);
    n57.fn = (void (*)())(fn_8008005C);
    n57.key = 0x00AAFFFF;
    fn_80025B18(lbl_804B2904, n57.key, (void**)&n57);
    memset(&n58, 0, 0xc);
    n58.fn = (void (*)())(fn_800800A0);
    n58.key = 0x00ABFFFF;
    fn_80025B18(lbl_804B2904, n58.key, (void**)&n58);
    memset(&n59, 0, 0xc);
    n59.fn = (void (*)())(fn_8008033C);
    n59.key = 0x00ACFFFF;
    fn_80025B18(lbl_804B2904, n59.key, (void**)&n59);
    memset(&n60, 0, 0xc);
    n60.fn = (void (*)())(fn_800800D8);
    n60.key = 0x00ADFFFF;
    fn_80025B18(lbl_804B2904, n60.key, (void**)&n60);
    memset(&n61, 0, 0xc);
    n61.fn = (void (*)())(fn_80080114);
    n61.key = 0x00AEFFFF;
    fn_80025B18(lbl_804B2904, n61.key, (void**)&n61);
    memset(&n62, 0, 0xc);
    n62.fn = (void (*)())(fn_80080154);
    n62.key = 0x00AFFFFF;
    fn_80025B18(lbl_804B2904, n62.key, (void**)&n62);
    memset(&n63, 0, 0xc);
    n63.fn = (void (*)())(fn_80080250);
    n63.key = 0x00B0FFFF;
    fn_80025B18(lbl_804B2904, n63.key, (void**)&n63);
    memset(&n64, 0, 0xc);
    n64.fn = (void (*)())(fn_800802F0);
    n64.key = 0x00B1FFFF;
    fn_80025B18(lbl_804B2904, n64.key, (void**)&n64);
    memset(&n65, 0, 0xc);
    n65.fn = (void (*)())(fn_8007F68C);
    n65.key = 0x00B2FFFF;
    fn_80025B18(lbl_804B2904, n65.key, (void**)&n65);
    memset(&n66, 0, 0xc);
    n66.fn = (void (*)())(fn_8007FD54);
    n66.key = 0x00B4FFFF;
    fn_80025B18(lbl_804B2904, n66.key, (void**)&n66);
    memset(&n67, 0, 0xc);
    n67.fn = (void (*)())(fn_8007FEAC);
    n67.key = 0x00B5FFFF;
    fn_80025B18(lbl_804B2904, n67.key, (void**)&n67);
    memset(&n68, 0, 0xc);
    n68.fn = (void (*)())(fn_8007FEDC);
    n68.key = 0x00B6FFFF;
    fn_80025B18(lbl_804B2904, n68.key, (void**)&n68);
    memset(&n69, 0, 0xc);
    n69.fn = (void (*)())(fn_8007FD8C);
    n69.key = 0x00B7FFFF;
    fn_80025B18(lbl_804B2904, n69.key, (void**)&n69);
    memset(&n70, 0, 0xc);
    n70.fn = (void (*)())(fn_8007FF14);
    n70.key = 0x00B8FFFF;
    fn_80025B18(lbl_804B2904, n70.key, (void**)&n70);
    memset(&n71, 0, 0xc);
    n71.fn = (void (*)())(fn_8007FF80);
    n71.key = 0x00B9FFFF;
    fn_80025B18(lbl_804B2904, n71.key, (void**)&n71);
    memset(&n72, 0, 0xc);
    n72.fn = (void (*)())(fn_8007FF48);
    n72.key = 0x00BAFFFF;
    fn_80025B18(lbl_804B2904, n72.key, (void**)&n72);
    memset(&n73, 0, 0xc);
    n73.fn = (void (*)())(fn_8007FFEC);
    n73.key = 0x00BBFFFF;
    fn_80025B18(lbl_804B2904, n73.key, (void**)&n73);
    memset(&n74, 0, 0xc);
    n74.fn = (void (*)())(fn_8007FFB4);
    n74.key = 0x00BCFFFF;
    fn_80025B18(lbl_804B2904, n74.key, (void**)&n74);
    memset(&n75, 0, 0xc);
    n75.fn = (void (*)())(fn_80080020);
    n75.key = 0x00BDFFFF;
    fn_80025B18(lbl_804B2904, n75.key, (void**)&n75);
    memset(&n76, 0, 0xc);
    n76.fn = (void (*)())(fn_8007FE50);
    n76.key = 0x00BEFFFF;
    fn_80025B18(lbl_804B2904, n76.key, (void**)&n76);
    memset(&n77, 0, 0xc);
    n77.fn = (void (*)())(fn_80080374);
    n77.key = 0x00C8FFFF;
    fn_80025B18(lbl_804B2904, n77.key, (void**)&n77);
    memset(&n78, 0, 0xc);
    n78.fn = (void (*)())(fn_800803B8);
    n78.key = 0x00C9FFFF;
    fn_80025B18(lbl_804B2904, n78.key, (void**)&n78);
    memset(&n79, 0, 0xc);
    n79.fn = (void (*)())(fn_800803F0);
    n79.key = 0x00CAFFFF;
    fn_80025B18(lbl_804B2904, n79.key, (void**)&n79);
    memset(&n80, 0, 0xc);
    n80.fn = (void (*)())(fn_80080428);
    n80.key = 0x00CBFFFF;
    fn_80025B18(lbl_804B2904, n80.key, (void**)&n80);
    memset(&n81, 0, 0xc);
    n81.fn = (void (*)())(fn_80080470);
    n81.key = 0x00CCFFFF;
    fn_80025B18(lbl_804B2904, n81.key, (void**)&n81);
    memset(&n82, 0, 0xc);
    n82.fn = (void (*)())(fn_800804A4);
    n82.key = 0x00CDFFFF;
    fn_80025B18(lbl_804B2904, n82.key, (void**)&n82);
    memset(&n83, 0, 0xc);
    n83.fn = (void (*)())(fn_800804E4);
    n83.key = 0x00CEFFFF;
    fn_80025B18(lbl_804B2904, n83.key, (void**)&n83);
    memset(&n84, 0, 0xc);
    n84.fn = (void (*)())(fn_8008051C);
    n84.key = 0x00CFFFFF;
    fn_80025B18(lbl_804B2904, n84.key, (void**)&n84);
    memset(&n85, 0, 0xc);
    n85.fn = (void (*)())(fn_8008055C);
    n85.key = 0x00D0FFFF;
    fn_80025B18(lbl_804B2904, n85.key, (void**)&n85);
    memset(&n86, 0, 0xc);
    n86.fn = (void (*)())(fn_800805D4);
    n86.key = 0x00D1FFFF;
    fn_80025B18(lbl_804B2904, n86.key, (void**)&n86);
    memset(&n87, 0, 0xc);
    n87.fn = (void (*)())(fn_8008060C);
    n87.key = 0x00D2FFFF;
    fn_80025B18(lbl_804B2904, n87.key, (void**)&n87);
    memset(&n88, 0, 0xc);
    n88.fn = (void (*)())(fn_80080654);
    n88.key = 0x00D3FFFF;
    fn_80025B18(lbl_804B2904, n88.key, (void**)&n88);
    memset(&n89, 0, 0xc);
    n89.fn = (void (*)())(fn_8008068C);
    n89.key = 0x00D4FFFF;
    fn_80025B18(lbl_804B2904, n89.key, (void**)&n89);
    memset(&n90, 0, 0xc);
    n90.fn = (void (*)())(fn_800806C8);
    n90.key = 0x00D5FFFF;
    fn_80025B18(lbl_804B2904, n90.key, (void**)&n90);
    memset(&n91, 0, 0xc);
    n91.fn = (void (*)())(fn_80080710);
    n91.key = 0x00D6FFFF;
    fn_80025B18(lbl_804B2904, n91.key, (void**)&n91);
    memset(&n92, 0, 0xc);
    n92.fn = (void (*)())(fn_800807C8);
    n92.key = 0x00D7FFFF;
    fn_80025B18(lbl_804B2904, n92.key, (void**)&n92);
    memset(&n93, 0, 0xc);
    n93.fn = (void (*)())(fn_80080830);
    n93.key = 0x00D8FFFF;
    fn_80025B18(lbl_804B2904, n93.key, (void**)&n93);
    memset(&n94, 0, 0xc);
    n94.fn = (void (*)())(fn_80080874);
    n94.key = 0x00D9FFFF;
    fn_80025B18(lbl_804B2904, n94.key, (void**)&n94);
    memset(&n95, 0, 0xc);
    n95.fn = (void (*)())(fn_800808AC);
    n95.key = 0x00DAFFFF;
    fn_80025B18(lbl_804B2904, n95.key, (void**)&n95);
    memset(&n96, 0, 0xc);
    n96.fn = (void (*)())(fn_800808F0);
    n96.key = 0x00DBFFFF;
    fn_80025B18(lbl_804B2904, n96.key, (void**)&n96);
    memset(&n97, 0, 0xc);
    n97.fn = (void (*)())(fn_80080930);
    n97.key = 0x00DCFFFF;
    fn_80025B18(lbl_804B2904, n97.key, (void**)&n97);
    memset(&n98, 0, 0xc);
    n98.fn = (void (*)())(fn_80080968);
    n98.key = 0x00DDFFFF;
    fn_80025B18(lbl_804B2904, n98.key, (void**)&n98);
    memset(&n99, 0, 0xc);
    n99.fn = (void (*)())(fn_800809AC);
    n99.key = 0x00DEFFFF;
    fn_80025B18(lbl_804B2904, n99.key, (void**)&n99);
    memset(&n100, 0, 0xc);
    n100.fn = (void (*)())(fn_800809E4);
    n100.key = 0x00DFFFFF;
    fn_80025B18(lbl_804B2904, n100.key, (void**)&n100);
    memset(&n101, 0, 0xc);
    n101.fn = (void (*)())(fn_80080A20);
    n101.key = 0x00E0FFFF;
    fn_80025B18(lbl_804B2904, n101.key, (void**)&n101);
    memset(&n102, 0, 0xc);
    n102.fn = (void (*)())(fn_80080A68);
    n102.key = 0x00E1FFFF;
    fn_80025B18(lbl_804B2904, n102.key, (void**)&n102);
    memset(&n103, 0, 0xc);
    n103.fn = (void (*)())(fn_80080A9C);
    n103.key = 0x00E2FFFF;
    fn_80025B18(lbl_804B2904, n103.key, (void**)&n103);
    memset(&n104, 0, 0xc);
    n104.fn = (void (*)())(fn_80080AD4);
    n104.key = 0x00E3FFFF;
    fn_80025B18(lbl_804B2904, n104.key, (void**)&n104);
    memset(&n105, 0, 0xc);
    n105.fn = (void (*)())(fn_80080B0C);
    n105.key = 0x00E4FFFF;
    fn_80025B18(lbl_804B2904, n105.key, (void**)&n105);
    memset(&n106, 0, 0xc);
    n106.fn = (void (*)())(fn_80080B48);
    n106.key = 0x00E5FFFF;
    fn_80025B18(lbl_804B2904, n106.key, (void**)&n106);
    memset(&n107, 0, 0xc);
    n107.fn = (void (*)())(fn_80080B7C);
    n107.key = 0x00E6FFFF;
    fn_80025B18(lbl_804B2904, n107.key, (void**)&n107);
    memset(&n108, 0, 0xc);
    n108.fn = (void (*)())(fn_80080C04);
    n108.key = 0x00E7FFFF;
    fn_80025B18(lbl_804B2904, n108.key, (void**)&n108);
    memset(&n109, 0, 0xc);
    n109.fn = (void (*)())(fn_80080D90);
    n109.key = 0x012CFFFF;
    fn_80025B18(lbl_804B2904, n109.key, (void**)&n109);
    memset(&n110, 0, 0xc);
    n110.fn = (void (*)())(fn_80080E00);
    n110.key = 0x012DFFFF;
    fn_80025B18(lbl_804B2904, n110.key, (void**)&n110);
    memset(&n111, 0, 0xc);
    n111.fn = (void (*)())(fn_80080D24);
    n111.key = 0x012EFFFF;
    fn_80025B18(lbl_804B2904, n111.key, (void**)&n111);
    memset(&n112, 0, 0xc);
    n112.fn = (void (*)())(fn_80080E40);
    n112.key = 0x012FFFFF;
    fn_80025B18(lbl_804B2904, n112.key, (void**)&n112);
    memset(&n113, 0, 0xc);
    n113.fn = (void (*)())(fn_80080E84);
    n113.key = 0x0130FFFF;
    fn_80025B18(lbl_804B2904, n113.key, (void**)&n113);
    memset(&n114, 0, 0xc);
    n114.fn = (void (*)())(fn_80080EB8);
    n114.key = 0x0131FFFF;
    fn_80025B18(lbl_804B2904, n114.key, (void**)&n114);
    memset(&n115, 0, 0xc);
    n115.fn = (void (*)())(fn_80080EF0);
    n115.key = 0x0132FFFF;
    fn_80025B18(lbl_804B2904, n115.key, (void**)&n115);
    memset(&n116, 0, 0xc);
    n116.fn = (void (*)())(fn_80080F30);
    n116.key = 0x0133FFFF;
    fn_80025B18(lbl_804B2904, n116.key, (void**)&n116);
    memset(&n117, 0, 0xc);
    n117.fn = (void (*)())(fn_80080FA0);
    n117.key = 0x0134FFFF;
    fn_80025B18(lbl_804B2904, n117.key, (void**)&n117);
    memset(&n118, 0, 0xc);
    n118.fn = (void (*)())(fn_80080FD4);
    n118.key = 0x0135FFFF;
    fn_80025B18(lbl_804B2904, n118.key, (void**)&n118);
    memset(&n119, 0, 0xc);
    n119.fn = (void (*)())(fn_80081008);
    n119.key = 0x0136FFFF;
    fn_80025B18(lbl_804B2904, n119.key, (void**)&n119);
    memset(&n120, 0, 0xc);
    n120.fn = (void (*)())(fn_80081044);
    n120.key = 0x0137FFFF;
    fn_80025B18(lbl_804B2904, n120.key, (void**)&n120);
    memset(&n121, 0, 0xc);
    n121.fn = (void (*)())(fn_80081078);
    n121.key = 0x0138FFFF;
    fn_80025B18(lbl_804B2904, n121.key, (void**)&n121);
    memset(&n122, 0, 0xc);
    n122.fn = (void (*)())(fn_800810AC);
    n122.key = 0x0139FFFF;
    fn_80025B18(lbl_804B2904, n122.key, (void**)&n122);
    memset(&n123, 0, 0xc);
    n123.fn = (void (*)())(fn_80080D5C);
    n123.key = 0x013AFFFF;
    fn_80025B18(lbl_804B2904, n123.key, (void**)&n123);
    memset(&n124, 0, 0xc);
    n124.fn = (void (*)())(fn_800810E4);
    n124.key = 0x013BFFFF;
    fn_80025B18(lbl_804B2904, n124.key, (void**)&n124);
    memset(&n125, 0, 0xc);
    n125.fn = (void (*)())(fn_80080F64);
    n125.key = 0x013CFFFF;
    fn_80025B18(lbl_804B2904, n125.key, (void**)&n125);
    memset(&n126, 0, 0xc);
    n126.fn = (void (*)())(fn_80081124);
    n126.key = 0x013DFFFF;
    fn_80025B18(lbl_804B2904, n126.key, (void**)&n126);
    memset(&n127, 0, 0xc);
    n127.fn = (void (*)())(fn_80080DC8);
    n127.key = 0x013EFFFF;
    fn_80025B18(lbl_804B2904, n127.key, (void**)&n127);
    memset(&n128, 0, 0xc);
    n128.fn = (void (*)())(fn_800814AC);
    n128.key = 0x013FFFFF;
    fn_80025B18(lbl_804B2904, n128.key, (void**)&n128);
    memset(&n129, 0, 0xc);
    n129.fn = (void (*)())(fn_80081554);
    n129.key = 0x0190FFFF;
    fn_80025B18(lbl_804B2904, n129.key, (void**)&n129);
    memset(&n130, 0, 0xc);
    n130.fn = (void (*)())(fn_80081610);
    n130.key = 0x0191FFFF;
    fn_80025B18(lbl_804B2904, n130.key, (void**)&n130);
    memset(&n131, 0, 0xc);
    n131.fn = (void (*)())(fn_80081650);
    n131.key = 0x0192FFFF;
    fn_80025B18(lbl_804B2904, n131.key, (void**)&n131);
    memset(&n132, 0, 0xc);
    n132.fn = (void (*)())(fn_800815A8);
    n132.key = 0x0193FFFF;
    fn_80025B18(lbl_804B2904, n132.key, (void**)&n132);
    memset(&n133, 0, 0xc);
    n133.fn = (void (*)())(fn_80081164);
    n133.key = 0x01F4FFFF;
    fn_80025B18(lbl_804B2904, n133.key, (void**)&n133);
    memset(&n134, 0, 0xc);
    n134.fn = (void (*)())(fn_8008119C);
    n134.key = 0x01F5FFFF;
    fn_80025B18(lbl_804B2904, n134.key, (void**)&n134);
    memset(&n135, 0, 0xc);
    n135.fn = (void (*)())(fn_800811DC);
    n135.key = 0x01F6FFFF;
    fn_80025B18(lbl_804B2904, n135.key, (void**)&n135);
    memset(&n136, 0, 0xc);
    n136.fn = (void (*)())(fn_8008121C);
    n136.key = 0x01F7FFFF;
    fn_80025B18(lbl_804B2904, n136.key, (void**)&n136);
    memset(&n137, 0, 0xc);
    n137.fn = (void (*)())(fn_80081310);
    n137.key = 0x01F8FFFF;
    fn_80025B18(lbl_804B2904, n137.key, (void**)&n137);
    memset(&n138, 0, 0xc);
    n138.fn = (void (*)())(fn_80081364);
    n138.key = 0x01F9FFFF;
    fn_80025B18(lbl_804B2904, n138.key, (void**)&n138);
    memset(&n139, 0, 0xc);
    n139.fn = (void (*)())(fn_8008139C);
    n139.key = 0x01FAFFFF;
    fn_80025B18(lbl_804B2904, n139.key, (void**)&n139);
    memset(&n140, 0, 0xc);
    n140.fn = (void (*)())(fn_800813D8);
    n140.key = 0x01FBFFFF;
    fn_80025B18(lbl_804B2904, n140.key, (void**)&n140);
    memset(&n141, 0, 0xc);
    n141.fn = (void (*)())(fn_80081414);
    n141.key = 0x01FCFFFF;
    fn_80025B18(lbl_804B2904, n141.key, (void**)&n141);
    memset(&n142, 0, 0xc);
    n142.fn = (void (*)())(fn_80081458);
    n142.key = 0x01FDFFFF;
    fn_80025B18(lbl_804B2904, n142.key, (void**)&n142);
    memset(&n143, 0, 0xc);
    n143.fn = (void (*)())(fn_80081704);
    n143.key = 0x06A4FFFF;
    fn_80025B18(lbl_804B2904, n143.key, (void**)&n143);
    memset(&n144, 0, 0xc);
    n144.fn = (void (*)())(fn_80081754);
    n144.key = 0x06A5FFFF;
    fn_80025B18(lbl_804B2904, n144.key, (void**)&n144);
    memset(&n145, 0, 0xc);
    n145.fn = (void (*)())(fn_8008194C);
    n145.key = 0x06A6FFFF;
    fn_80025B18(lbl_804B2904, n145.key, (void**)&n145);
    memset(&n146, 0, 0xc);
    n146.fn = (void (*)())(fn_800819A4);
    n146.key = 0x06A7FFFF;
    fn_80025B18(lbl_804B2904, n146.key, (void**)&n146);
    memset(&n147, 0, 0xc);
    n147.fn = (void (*)())(fn_80081B60);
    n147.key = 0x06A8FFFF;
    fn_80025B18(lbl_804B2904, n147.key, (void**)&n147);
    memset(&n148, 0, 0xc);
    n148.fn = (void (*)())(fn_80081E20);
    n148.key = 0x06A9FFFF;
    fn_80025B18(lbl_804B2904, n148.key, (void**)&n148);
    memset(&n149, 0, 0xc);
    n149.fn = (void (*)())(fn_80082044);
    n149.key = 0x06AAFFFF;
    fn_80025B18(lbl_804B2904, n149.key, (void**)&n149);
    memset(&n150, 0, 0xc);
    n150.fn = (void (*)())(fn_80081C24);
    n150.key = 0x06ABFFFF;
    fn_80025B18(lbl_804B2904, n150.key, (void**)&n150);
    memset(&n151, 0, 0xc);
    n151.fn = (void (*)())(fn_800820E8);
    n151.key = 0x06ACFFFF;
    fn_80025B18(lbl_804B2904, n151.key, (void**)&n151);
    memset(&n152, 0, 0xc);
    n152.fn = (void (*)())(fn_80081C80);
    n152.key = 0x06ADFFFF;
    fn_80025B18(lbl_804B2904, n152.key, (void**)&n152);
    memset(&n153, 0, 0xc);
    n153.fn = (void (*)())(fn_80081BE8);
    n153.key = 0x06AEFFFF;
    fn_80025B18(lbl_804B2904, n153.key, (void**)&n153);
    memset(&n154, 0, 0xc);
    n154.fn = (void (*)())(fn_80082694);
    n154.key = 0x06AFFFFF;
    fn_80025B18(lbl_804B2904, n154.key, (void**)&n154);
    memset(&n155, 0, 0xc);
    n155.fn = (void (*)())(fn_80082260);
    n155.key = 0x06B0FFFF;
    fn_80025B18(lbl_804B2904, n155.key, (void**)&n155);
    memset(&n156, 0, 0xc);
    n156.fn = (void (*)())(fn_80082488);
    n156.key = 0x06B1FFFF;
    fn_80025B18(lbl_804B2904, n156.key, (void**)&n156);
    memset(&n157, 0, 0xc);
    n157.fn = (void (*)())(fn_80082700);
    n157.key = 0x06B2FFFF;
    fn_80025B18(lbl_804B2904, n157.key, (void**)&n157);
    memset(&n158, 0, 0xc);
    n158.fn = (void (*)())(fn_80082360);
    n158.key = 0x06B3FFFF;
    fn_80025B18(lbl_804B2904, n158.key, (void**)&n158);
    memset(&n159, 0, 0xc);
    n159.fn = (void (*)())(fn_800825D8);
    n159.key = 0x06B4FFFF;
    fn_80025B18(lbl_804B2904, n159.key, (void**)&n159);
    memset(&n160, 0, 0xc);
    n160.fn = (void (*)())(fn_80081BAC);
    n160.key = 0x06B5FFFF;
    fn_80025B18(lbl_804B2904, n160.key, (void**)&n160);
    memset(&n161, 0, 0xc);
    n161.fn = (void (*)())(fn_80081808);
    n161.key = 0x06B6FFFF;
    fn_80025B18(lbl_804B2904, n161.key, (void**)&n161);
    memset(&n162, 0, 0xc);
    n162.fn = (void (*)())(fn_80081870);
    n162.key = 0x06B7FFFF;
    fn_80025B18(lbl_804B2904, n162.key, (void**)&n162);
    memset(&n163, 0, 0xc);
    n163.fn = (void (*)())(fn_800818D4);
    n163.key = 0x06B8FFFF;
    fn_80025B18(lbl_804B2904, n163.key, (void**)&n163);
    memset(&n164, 0, 0xc);
    n164.fn = (void (*)())(fn_800827CC);
    n164.key = 0x06B9FFFF;
    fn_80025B18(lbl_804B2904, n164.key, (void**)&n164);
    memset(&n165, 0, 0xc);
    n165.fn = (void (*)())(fn_800819FC);
    n165.key = 0x06D6FFFF;
    fn_80025B18(lbl_804B2904, n165.key, (void**)&n165);
    memset(&n166, 0, 0xc);
    n166.fn = (void (*)())(fn_80081A54);
    n166.key = 0x06D7FFFF;
    fn_80025B18(lbl_804B2904, n166.key, (void**)&n166);
    memset(&n167, 0, 0xc);
    n167.fn = (void (*)())(fn_80081AAC);
    n167.key = 0x06D8FFFF;
    fn_80025B18(lbl_804B2904, n167.key, (void**)&n167);
    memset(&n168, 0, 0xc);
    n168.fn = (void (*)())(fn_80081B24);
    n168.key = 0x06D9FFFF;
    fn_80025B18(lbl_804B2904, n168.key, (void**)&n168);
    memset(&n169, 0, 0xc);
    n169.fn = (void (*)())(fn_80081AE8);
    n169.key = 0x06DAFFFF;
    fn_80025B18(lbl_804B2904, n169.key, (void**)&n169);
    memset(&n170, 0, 0xc);
    n170.fn = (void (*)())(fn_80081CD4);
    n170.key = 0x06DBFFFF;
    fn_80025B18(lbl_804B2904, n170.key, (void**)&n170);
    memset(&n171, 0, 0xc);
    n171.fn = (void (*)())(fn_8008289C);
    n171.key = 0x06EAFFFF;
    fn_80025B18(lbl_804B2904, n171.key, (void**)&n171);
    memset(&n172, 0, 0xc);
    n172.fn = (void (*)())(fn_80082920);
    n172.key = 0x06EBFFFF;
    fn_80025B18(lbl_804B2904, n172.key, (void**)&n172);
    memset(&n173, 0, 0xc);
    n173.fn = (void (*)())(fn_8008298C);
    n173.key = 0x06ECFFFF;
    fn_80025B18(lbl_804B2904, n173.key, (void**)&n173);
    memset(&n174, 0, 0xc);
    n174.fn = (void (*)())(fn_8007E38C);
    n174.key = 0x0708FFFF;
    fn_80025B18(lbl_804B2904, n174.key, (void**)&n174);
    memset(&n175, 0, 0xc);
    n175.fn = (void (*)())(fn_8007E268);
    n175.key = 0x0709FFFF;
    fn_80025B18(lbl_804B2904, n175.key, (void**)&n175);
    memset(&n176, 0, 0xc);
    n176.fn = (void (*)())(fn_8007E474);
    n176.key = 0x073AFFFF;
    fn_80025B18(lbl_804B2904, n176.key, (void**)&n176);
    memset(&n177, 0, 0xc);
    n177.fn = (void (*)())(fn_8007E3FC);
    n177.key = 0x073BFFFF;
    fn_80025B18(lbl_804B2904, n177.key, (void**)&n177);
    memset(&n178, 0, 0xc);
    n178.fn = (void (*)())(fn_8007E894);
    n178.key = 0x0744FFFF;
    fn_80025B18(lbl_804B2904, n178.key, (void**)&n178);
    memset(&n179, 0, 0xc);
    n179.fn = (void (*)())(fn_8007E8C4);
    n179.key = 0x0745FFFF;
    fn_80025B18(lbl_804B2904, n179.key, (void**)&n179);
    memset(&n180, 0, 0xc);
    n180.fn = (void (*)())(fn_8007E974);
    n180.key = 0x0746FFFF;
    fn_80025B18(lbl_804B2904, n180.key, (void**)&n180);
    memset(&n181, 0, 0xc);
    n181.fn = (void (*)())(fn_8007E8F8);
    n181.key = 0x0747FFFF;
    fn_80025B18(lbl_804B2904, n181.key, (void**)&n181);
    memset(&n182, 0, 0xc);
    n182.fn = (void (*)())(fn_8007E940);
    n182.key = 0x0748FFFF;
    fn_80025B18(lbl_804B2904, n182.key, (void**)&n182);
    memset(&n183, 0, 0xc);
    n183.fn = (void (*)())(fn_8007E4AC);
    n183.key = 0x076CFFFF;
    fn_80025B18(lbl_804B2904, n183.key, (void**)&n183);
    memset(&n184, 0, 0xc);
    n184.fn = (void (*)())(fn_8007E548);
    n184.key = 0x076DFFFF;
    fn_80025B18(lbl_804B2904, n184.key, (void**)&n184);
    memset(&n185, 0, 0xc);
    n185.fn = (void (*)())(fn_8007E624);
    n185.key = 0x076EFFFF;
    fn_80025B18(lbl_804B2904, n185.key, (void**)&n185);
    memset(&n186, 0, 0xc);
    n186.fn = (void (*)())(fn_8007E6A0);
    n186.key = 0x076FFFFF;
    fn_80025B18(lbl_804B2904, n186.key, (void**)&n186);
    memset(&n187, 0, 0xc);
    n187.fn = (void (*)())(fn_8007E740);
    n187.key = 0x0770FFFF;
    fn_80025B18(lbl_804B2904, n187.key, (void**)&n187);
    memset(&n188, 0, 0xc);
    n188.fn = (void (*)())(fn_8007E594);
    n188.key = 0x0771FFFF;
    fn_80025B18(lbl_804B2904, n188.key, (void**)&n188);
    memset(&n189, 0, 0xc);
    n189.fn = (void (*)())(fn_8007E5DC);
    n189.key = 0x0772FFFF;
    fn_80025B18(lbl_804B2904, n189.key, (void**)&n189);
    memset(&n190, 0, 0xc);
    n190.fn = (void (*)())(fn_8007E6F4);
    n190.key = 0x0773FFFF;
    fn_80025B18(lbl_804B2904, n190.key, (void**)&n190);
    memset(&n191, 0, 0xc);
    n191.fn = (void (*)())(fn_8007E774);
    n191.key = 0x0774FFFF;
    fn_80025B18(lbl_804B2904, n191.key, (void**)&n191);
    memset(&n192, 0, 0xc);
    n192.fn = (void (*)())(fn_8007E824);
    n192.key = 0x0775FFFF;
    fn_80025B18(lbl_804B2904, n192.key, (void**)&n192);
    memset(&n193, 0, 0xc);
    n193.fn = (void (*)())(fn_8007E858);
    n193.key = 0x0776FFFF;
    fn_80025B18(lbl_804B2904, n193.key, (void**)&n193);
    memset(&n194, 0, 0xc);
    n194.fn = (void (*)())(fn_8007EC70);
    n194.key = 0x0777FFFF;
    fn_80025B18(lbl_804B2904, n194.key, (void**)&n194);
    memset(&n195, 0, 0xc);
    n195.fn = (void (*)())(fn_8007ECB0);
    n195.key = 0x0778FFFF;
    fn_80025B18(lbl_804B2904, n195.key, (void**)&n195);
    memset(&n196, 0, 0xc);
    n196.fn = (void (*)())(fn_8007E4EC);
    n196.key = 0x0779FFFF;
    fn_80025B18(lbl_804B2904, n196.key, (void**)&n196);
    memset(&n197, 0, 0xc);
    n197.fn = (void (*)())(fn_8007E9AC);
    n197.key = 0x079EFFFF;
    fn_80025B18(lbl_804B2904, n197.key, (void**)&n197);
    memset(&n198, 0, 0xc);
    n198.fn = (void (*)())(fn_8007E9E0);
    n198.key = 0x079FFFFF;
    fn_80025B18(lbl_804B2904, n198.key, (void**)&n198);
    memset(&n199, 0, 0xc);
    n199.fn = (void (*)())(fn_8007EA18);
    n199.key = 0x07A0FFFF;
    fn_80025B18(lbl_804B2904, n199.key, (void**)&n199);
    memset(&n200, 0, 0xc);
    n200.fn = (void (*)())(fn_8007EA50);
    n200.key = 0x07A1FFFF;
    fn_80025B18(lbl_804B2904, n200.key, (void**)&n200);
    memset(&n201, 0, 0xc);
    n201.fn = (void (*)())(fn_8007E860);
    n201.key = 0x07D0FFFF;
    fn_80025B18(lbl_804B2904, n201.key, (void**)&n201);
    memset(&n202, 0, 0xc);
    n202.key = 0x0802FFFF;
    n202.fn = (void (*)())(fn_8017F614);
    fn_80025B18(lbl_804B2904, n202.key, (void**)&n202);
    memset(&n203, 0, 0xc);
    n203.key = 0x0803FFFF;
    n203.fn = (void (*)())(fn_8017F688);
    fn_80025B18(lbl_804B2904, n203.key, (void**)&n203);
    memset(&n204, 0, 0xc);
    n204.key = 0x0804FFFF;
    n204.fn = (void (*)())(fn_8017F6E0);
    fn_80025B18(lbl_804B2904, n204.key, (void**)&n204);
    memset(&n205, 0, 0xc);
    n205.key = 0x0805FFFF;
    n205.fn = (void (*)())(fn_8017FE0C);
    fn_80025B18(lbl_804B2904, n205.key, (void**)&n205);
    memset(&n206, 0, 0xc);
    n206.key = 0x0806FFFF;
    n206.fn = (void (*)())(fn_8017FCB8);
    fn_80025B18(lbl_804B2904, n206.key, (void**)&n206);
    memset(&n207, 0, 0xc);
    n207.key = 0x0807FFFF;
    n207.fn = (void (*)())(fn_8017FD10);
    fn_80025B18(lbl_804B2904, n207.key, (void**)&n207);
    memset(&n208, 0, 0xc);
    n208.key = 0x0808FFFF;
    n208.fn = (void (*)())(fn_8017F738);
    fn_80025B18(lbl_804B2904, n208.key, (void**)&n208);
    memset(&n209, 0, 0xc);
    n209.key = 0x0809FFFF;
    n209.fn = (void (*)())(fn_8017F7B4);
    fn_80025B18(lbl_804B2904, n209.key, (void**)&n209);
    memset(&n210, 0, 0xc);
    n210.key = 0x080AFFFF;
    n210.fn = (void (*)())(fn_8017F838);
    fn_80025B18(lbl_804B2904, n210.key, (void**)&n210);
    memset(&n211, 0, 0xc);
    n211.key = 0x080BFFFF;
    n211.fn = (void (*)())(fn_8017F8B4);
    fn_80025B18(lbl_804B2904, n211.key, (void**)&n211);
    memset(&n212, 0, 0xc);
    n212.key = 0x080CFFFF;
    n212.fn = (void (*)())(fn_8017F930);
    fn_80025B18(lbl_804B2904, n212.key, (void**)&n212);
    memset(&n213, 0, 0xc);
    n213.key = 0x080DFFFF;
    n213.fn = (void (*)())(fn_8017F998);
    fn_80025B18(lbl_804B2904, n213.key, (void**)&n213);
    memset(&n214, 0, 0xc);
    n214.key = 0x080EFFFF;
    n214.fn = (void (*)())(fn_8017FA38);
    fn_80025B18(lbl_804B2904, n214.key, (void**)&n214);
    memset(&n215, 0, 0xc);
    n215.key = 0x080FFFFF;
    n215.fn = (void (*)())(fn_8017FA88);
    fn_80025B18(lbl_804B2904, n215.key, (void**)&n215);
    memset(&n216, 0, 0xc);
    n216.key = 0x0810FFFF;
    n216.fn = (void (*)())(fn_8017FAD8);
    fn_80025B18(lbl_804B2904, n216.key, (void**)&n216);
    memset(&n217, 0, 0xc);
    n217.key = 0x0811FFFF;
    n217.fn = (void (*)())(fn_8017FB40);
    fn_80025B18(lbl_804B2904, n217.key, (void**)&n217);
    memset(&n218, 0, 0xc);
    n218.key = 0x0812FFFF;
    n218.fn = (void (*)())(fn_8017FBA8);
    fn_80025B18(lbl_804B2904, n218.key, (void**)&n218);
    memset(&n219, 0, 0xc);
    n219.key = 0x0813FFFF;
    n219.fn = (void (*)())(fn_8017FC60);
    fn_80025B18(lbl_804B2904, n219.key, (void**)&n219);
    memset(&n220, 0, 0xc);
    n220.key = 0x0814FFFF;
    n220.fn = (void (*)())(fn_8017FD6C);
    fn_80025B18(lbl_804B2904, n220.key, (void**)&n220);
    memset(&n221, 0, 0xc);
    n221.key = 0x0815FFFF;
    n221.fn = (void (*)())(fn_8017FDBC);
    fn_80025B18(lbl_804B2904, n221.key, (void**)&n221);
    memset(&n222, 0, 0xc);
    n222.key = 0x0816FFFF;
    n222.fn = (void (*)())(fn_8017FEB0);
    fn_80025B18(lbl_804B2904, n222.key, (void**)&n222);
    memset(&n223, 0, 0xc);
    n223.key = 0x0817FFFF;
    n223.fn = (void (*)())(fn_8017FEF4);
    fn_80025B18(lbl_804B2904, n223.key, (void**)&n223);
    memset(&n224, 0, 0xc);
    n224.key = 0x0818FFFF;
    n224.fn = (void (*)())(fn_8017FE64);
    fn_80025B18(lbl_804B2904, n224.key, (void**)&n224);
    memset(&n225, 0, 0xc);
    n225.key = 0x0819FFFF;
    n225.fn = (void (*)())(fn_8017FF38);
    fn_80025B18(lbl_804B2904, n225.key, (void**)&n225);
    memset(&n226, 0, 0xc);
    n226.key = 0x081AFFFF;
    n226.fn = (void (*)())(fn_8017FF88);
    fn_80025B18(lbl_804B2904, n226.key, (void**)&n226);
    memset(&n227, 0, 0xc);
    n227.key = 0x081BFFFF;
    n227.fn = (void (*)())(fn_8017FFD4);
    fn_80025B18(lbl_804B2904, n227.key, (void**)&n227);
    memset(&n228, 0, 0xc);
    n228.key = 0x081CFFFF;
    n228.fn = (void (*)())(fn_80180018);
    fn_80025B18(lbl_804B2904, n228.key, (void**)&n228);
    memset(&n229, 0, 0xc);
    n229.key = 0x081DFFFF;
    n229.fn = (void (*)())(fn_80180064);
    fn_80025B18(lbl_804B2904, n229.key, (void**)&n229);
    memset(&n230, 0, 0xc);
    n230.key = 0x081EFFFF;
    n230.fn = (void (*)())(fn_801800CC);
    fn_80025B18(lbl_804B2904, n230.key, (void**)&n230);
    memset(&n231, 0, 0xc);
    n231.key = 0x081FFFFF;
    n231.fn = (void (*)())(fn_8017FC14);
    fn_80025B18(lbl_804B2904, n231.key, (void**)&n231);
    memset(&n232, 0, 0xc);
    n232.key = 0x0820FFFF;
    n232.fn = (void (*)())(fn_80180110);
    fn_80025B18(lbl_804B2904, n232.key, (void**)&n232);
    memset(&n233, 0, 0xc);
    n233.key = 0x0821FFFF;
    n233.fn = (void (*)())(fn_80180154);
    fn_80025B18(lbl_804B2904, n233.key, (void**)&n233);
    memset(&n234, 0, 0xc);
    n234.key = 0x0822FFFF;
    n234.fn = (void (*)())(fn_801801A0);
    fn_80025B18(lbl_804B2904, n234.key, (void**)&n234);
    memset(&n235, 0, 0xc);
    n235.fn = (void (*)())(fn_801A80F0);
    n235.key = 0x0898FFFF;
    fn_80025B18(lbl_804B2904, n235.key, (void**)&n235);
    memset(&n236, 0, 0xc);
    n236.fn = (void (*)())(fn_801A834C);
    n236.key = 0x0899FFFF;
    fn_80025B18(lbl_804B2904, n236.key, (void**)&n236);
    memset(&n237, 0, 0xc);
    n237.fn = (void (*)())(fn_801A8318);
    n237.key = 0x089AFFFF;
    fn_80025B18(lbl_804B2904, n237.key, (void**)&n237);
    memset(&n238, 0, 0xc);
    n238.fn = (void (*)())(fn_801A8184);
    n238.key = 0x089BFFFF;
    fn_80025B18(lbl_804B2904, n238.key, (void**)&n238);
    memset(&n239, 0, 0xc);
    n239.fn = (void (*)())(fn_801A8188);
    n239.key = 0x089CFFFF;
    fn_80025B18(lbl_804B2904, n239.key, (void**)&n239);
    memset(&n240, 0, 0xc);
    n240.fn = (void (*)())(fn_801A81CC);
    n240.key = 0x089DFFFF;
    fn_80025B18(lbl_804B2904, n240.key, (void**)&n240);
    memset(&n241, 0, 0xc);
    n241.fn = (void (*)())(fn_801A8268);
    n241.key = 0x089EFFFF;
    fn_80025B18(lbl_804B2904, n241.key, (void**)&n241);
    memset(&n242, 0, 0xc);
    n242.fn = (void (*)())(fn_801A82A0);
    n242.key = 0x089FFFFF;
    fn_80025B18(lbl_804B2904, n242.key, (void**)&n242);
    memset(&n243, 0, 0xc);
    n243.fn = (void (*)())(fn_801A82E0);
    n243.key = 0x08A0FFFF;
    fn_80025B18(lbl_804B2904, n243.key, (void**)&n243);
    memset(&n244, 0, 0xc);
    n244.fn = (void (*)())(fn_801A8384);
    n244.key = 0x08A1FFFF;
    fn_80025B18(lbl_804B2904, n244.key, (void**)&n244);
    memset(&n245, 0, 0xc);
    n245.fn = (void (*)())(fn_801A8418);
    n245.key = 0x08A2FFFF;
    fn_80025B18(lbl_804B2904, n245.key, (void**)&n245);
    memset(&n246, 0, 0xc);
    n246.fn = (void (*)())(fn_801A845C);
    n246.key = 0x08A3FFFF;
    fn_80025B18(lbl_804B2904, n246.key, (void**)&n246);
    memset(&n247, 0, 0xc);
    n247.fn = (void (*)())(fn_801A8498);
    n247.key = 0x08A4FFFF;
    fn_80025B18(lbl_804B2904, n247.key, (void**)&n247);
    memset(&n248, 0, 0xc);
    n248.fn = (void (*)())(fn_801A84CC);
    n248.key = 0x08A5FFFF;
    fn_80025B18(lbl_804B2904, n248.key, (void**)&n248);
    memset(&n249, 0, 0xc);
    n249.fn = (void (*)())(fn_801A8504);
    n249.key = 0x08A6FFFF;
    fn_80025B18(lbl_804B2904, n249.key, (void**)&n249);
    memset(&n250, 0, 0xc);
    n250.fn = (void (*)())(fn_801A853C);
    n250.key = 0x08A7FFFF;
    fn_80025B18(lbl_804B2904, n250.key, (void**)&n250);
    memset(&n251, 0, 0xc);
    n251.fn = (void (*)())(fn_801A858C);
    n251.key = 0x08A8FFFF;
    fn_80025B18(lbl_804B2904, n251.key, (void**)&n251);
    memset(&n252, 0, 0xc);
    n252.fn = (void (*)())(fn_801A85DC);
    n252.key = 0x08A9FFFF;
    fn_80025B18(lbl_804B2904, n252.key, (void**)&n252);
    memset(&n253, 0, 0xc);
    n253.fn = (void (*)())(fn_801A862C);
    n253.key = 0x08AAFFFF;
    fn_80025B18(lbl_804B2904, n253.key, (void**)&n253);
    memset(&n254, 0, 0xc);
    n254.fn = (void (*)())(fn_801A867C);
    n254.key = 0x08ACFFFF;
    fn_80025B18(lbl_804B2904, n254.key, (void**)&n254);
    memset(&n255, 0, 0xc);
    n255.fn = (void (*)())(fn_801A86C0);
    n255.key = 0x08AFFFFF;
    fn_80025B18(lbl_804B2904, n255.key, (void**)&n255);
    memset(&n256, 0, 0xc);
    n256.fn = (void (*)())(fn_801A8704);
    n256.key = 0x08B0FFFF;
    fn_80025B18(lbl_804B2904, n256.key, (void**)&n256);
    memset(&n257, 0, 0xc);
    n257.fn = (void (*)())(fn_801A8780);
    n257.key = 0x08B1FFFF;
    fn_80025B18(lbl_804B2904, n257.key, (void**)&n257);
    memset(&n258, 0, 0xc);
    n258.fn = (void (*)())(fn_801A8810);
    n258.key = 0x08B2FFFF;
    fn_80025B18(lbl_804B2904, n258.key, (void**)&n258);
    memset(&n259, 0, 0xc);
    n259.fn = (void (*)())(fn_801A8870);
    n259.key = 0x08B3FFFF;
    fn_80025B18(lbl_804B2904, n259.key, (void**)&n259);
    memset(&n260, 0, 0xc);
    n260.fn = (void (*)())(fn_801A841C);
    n260.key = 0x08B4FFFF;
    fn_80025B18(lbl_804B2904, n260.key, (void**)&n260);
    memset(&n261, 0, 0xc);
    n261.fn = (void (*)())(fn_801A8134);
    n261.key = 0x08B5FFFF;
    fn_80025B18(lbl_804B2904, n261.key, (void**)&n261);
    memset(&n262, 0, 0xc);
    n262.fn = (void (*)())(fn_801A83BC);
    n262.key = 0x08B6FFFF;
    fn_80025B18(lbl_804B2904, n262.key, (void**)&n262);
    memset(&n263, 0, 0xc);
    n263.fn = (void (*)())(fn_801A873C);
    n263.key = 0x08B7FFFF;
    fn_80025B18(lbl_804B2904, n263.key, (void**)&n263);
    memset(&n264, 0, 0xc);
    n264.fn = (void (*)())(fn_801A9904);
    n264.key = 0x08FCFFFF;
    fn_80025B18(lbl_804B2904, n264.key, (void**)&n264);
    memset(&n265, 0, 0xc);
    n265.fn = (void (*)())(fn_801A9924);
    n265.key = 0x08FDFFFF;
    fn_80025B18(lbl_804B2904, n265.key, (void**)&n265);
    memset(&n266, 0, 0xc);
    n266.fn = (void (*)())(fn_8007EA84);
    n266.key = 0x0910FFFF;
    fn_80025B18(lbl_804B2904, n266.key, (void**)&n266);
    memset(&n267, 0, 0xc);
    n267.fn = (void (*)())(fn_8007EB38);
    n267.key = 0x0911FFFF;
    fn_80025B18(lbl_804B2904, n267.key, (void**)&n267);
    memset(&n268, 0, 0xc);
    n268.fn = (void (*)())(fn_8007EAC0);
    n268.key = 0x0912FFFF;
    fn_80025B18(lbl_804B2904, n268.key, (void**)&n268);
    memset(&n269, 0, 0xc);
    n269.fn = (void (*)())(fn_8007EC30);
    n269.key = 0x0913FFFF;
    fn_80025B18(lbl_804B2904, n269.key, (void**)&n269);
    memset(&n270, 0, 0xc);
    n270.fn = (void (*)())(fn_8007EC60);
    n270.key = 0x0914FFFF;
    fn_80025B18(lbl_804B2904, n270.key, (void**)&n270);
    memset(&n271, 0, 0xc);
    n271.fn = (void (*)())(fn_8007EB74);
    n271.key = 0x0915FFFF;
    fn_80025B18(lbl_804B2904, n271.key, (void**)&n271);
    memset(&n272, 0, 0xc);
    n272.fn = (void (*)())(fn_8007EAF4);
    n272.key = 0x0916FFFF;
    fn_80025B18(lbl_804B2904, n272.key, (void**)&n272);
    fn_8017C208();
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

// remove the table entry equal to (k0,k1,k2,k3) (the first match): the last entry is moved into its slot.
// table at ViD+0x8A14, 16 bytes per entry, count at ViD+0x9A14
extern "C" void fn_8007E1C4(unsigned long k0, unsigned long k1, unsigned long k2, unsigned long k3) {
    unsigned long* cnt;
    char* self = (char*)lbl_8054DD84;
    unsigned long i;
    cnt = (unsigned long*)(self + 0x9A14);
    for (i = 0; i < *cnt; i++) {
        char* ep = self + i * 16;
        if (k0 == *(unsigned long*)(ep + 0x8A14) && *(unsigned long*)(ep + 0x8A18) == k1 &&
            k2 == *(unsigned long*)(ep + 0x8A1C) && k3 == *(unsigned long*)(ep + 0x8A20)) {
            (*cnt)--;
            unsigned long m = *(unsigned long*)((char*)lbl_8054DD84 + 0x9A14);
            if (i < m) {
                memcpy((char*)lbl_8054DD84 + 0x8A14 + i * 16, (char*)lbl_8054DD84 + 0x8A14 + m * 16, 16);
            }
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

// push a long on the VM value stack
extern "C" void fn_8007E434(long v) {
    *(long*)(lbl_8054DE18 + lbl_8054DE20) = v;
    ((char**)lbl_8054DE1C)[lbl_8054DE24++] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE20 += 4;
}
