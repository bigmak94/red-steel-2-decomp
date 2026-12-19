// VP (viewpoint) and VIS helpers, packet D0292: 0x801033A4-0x80104C98 (22 functions).
// VP objects are 0x158 bytes: vptr at +0, u16 type at +0xA (0x18), OBJ* at +0x18, the 0x118-byte view record at +0x20,
// render-target handles at +0xFC/+0x100, the frame-gate word at +0x154, texture at +0x13C.
// The VP constructor and deleting destructor are extern "C" (called by symbol from the spawn native).
// The helpers fn_80103B94 and MTH_Matrix44Vertex3Transform are defined after their callers (fn_80103C44 calls
// them out of line in the target, so they must not be inlined).
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix;
struct MDF { struct K3D_geometric* po_GetGeometric(long); };
struct K3D_geometric;
struct K3D_texture { void LinkToRenderTarget(K3D_texture* target); };
struct K3D_tt_ViewPoint;
struct K3D_ShadowInstance;
struct LOA_tt_Ref;
struct ViD { void AddViewpoint(K3D_tt_ViewPoint* vp, MTH_tt_TrMatrix* m); };

#define VP_U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define VP_U16(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define VP_U8(p, o) (*(unsigned char*)((char*)(p) + (o)))
#define VP_PTR(p, o) (*(void**)((char*)(p) + (o)))
#define VP_F32(p, o) (*(float*)((char*)(p) + (o)))

extern char lbl_804A807C[0x480];                   // K3D heap manager
extern char lbl_8044CF78[0x10];                       // VP vtable
extern char lbl_8044D070[0x10];                       // VIS vtable
extern char lbl_80427110[];                        // "RenderTargetID_Viewpoint"
extern char* lbl_8054E178;                         // K3D render root
extern char* lbl_8054DD80;                         // loader
extern char* lbl_8054DD84;                         // universe (ViD)
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void* fn_8001CBD8(void* heap, long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void fn_801217E8(void* node, long n);
extern "C" unsigned long* fn_801216E8(void* node, unsigned long* cur, long n);
extern "C" unsigned long* fn_8003101C(void* loader, void* ref, unsigned long* out, long a, long b, long c);
extern "C" void fn_800312A4(unsigned long id, void* slot, void (*cb)(), void* a, long b);
extern "C" void fn_8027DA78(void* mgr, unsigned long handle);
extern "C" void fn_8027D944(void* mgr, void* loader, void* tex);
extern "C" void fn_80137B4C(void* universe, void* loader, void* node, long a, long b);
extern "C" unsigned long fn_80282F08(void* k3d);
extern "C" unsigned long fn_80282F18(void* k3d);
extern "C" void* fn_8006D108(void* obj, long a, long b);
extern "C" unsigned long fn_8002CCDC(void* h, long n, long a, long b);
extern "C" float fn_8002CE54(void* h, long n, long a);
extern "C" unsigned long fn_80026B40(unsigned long rgba);   // byte swap (RGBA <-> ABGR)
extern "C" void fn_8026EA58();
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void __ct__18K3D_VisualInstanceFv(void* self);
extern "C" double tan(double);
void Priv_ReadDOEu16(unsigned short* out, void** cur, unsigned char n, const char* what);
void LOA_AddRefToAddress(void* p, long n);
void MTH_Matrix44Vertex3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
extern "C" void fn_80103B94(float* o, const char* s);
struct MTH_tt_TrMatrix;

class VP {
public:
    static VP* spo_GetNewVPInstance(OBJ* o, MDF* m);
    VP* po_GetNewInstance(OBJ* o, MDF* m);
    void Destroy(unsigned long a, unsigned long b);
    VP* po_Duplicate(OBJ* o, unsigned long flags, MDF* m);
    void RenderVP();
    unsigned long* p_LoadViewpoint(unsigned long* stream);
    static VP* p_Callback_LoadVP(LOA_tt_Ref* ref);
    long Load(OBJ* o, unsigned long id, void** slot);
    void AfterLoading();
};

// A vtable-only view of a K3D node: slot 16 (0x48) sets a float instance field, slot 17 (0x4C) a vector one.
class VIS_Node {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15();
    virtual void SetF(void* self_, unsigned short id, float v);
    virtual void Set(void* self_, unsigned short id, MTH_tt_Vector3* v);
};

// The VP vtable: slot 0 (0x8) the deleting destructor, slot 25 (0x6C) po_GetNewInstance.
class VP_Virtual {
public:
    virtual void Delete(long flags);
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6();
    virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12();
    virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18();
    virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual VP* GetNewInstance(OBJ* o, MDF* m);
};

// Render-target manager (K3D root +0x19E54): slot 4 (0x18) creates a target, slot 5 (0x1C) releases one.
class RT_Manager {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void* Create(const char* name, unsigned long id, unsigned long w, unsigned long h, unsigned long a,
                         unsigned long flags, void* slot);
    virtual void Release(void* slot);
};
struct RT_Desc { unsigned long flags; char pad4[4]; unsigned short w; unsigned short h; char pad0c[4]; unsigned char b10; };

class VIS {
public:
    void IFVSetv(long id, MTH_tt_Vector3* v);
    void IFVSetf(long id, float v);
    void ComputeShadowInstance(unsigned long, unsigned long, const K3D_ShadowInstance*);
};

// ---- VP construction and destruction ----

extern "C" void fn_801033A4() {}

extern "C" void* __ct__2VPFv(void* self) {
    char* s = (char*)self;
    fn_80120F20(s);
    *(void**)s = (void*)lbl_8044CF78;
    VP_U16(s, 0xA) = 0x18;
    memset(s + 0x20, 0, 0x118);
    VP_U32(s, 0x20) = 1;
    VP_U32(s, 0xFC) = 0x80;
    VP_U32(s, 0x100) = 0x80;
    VP_F32(s, 0x104) = 1.2f;
    VP_U32(s, 0x108) = 0;
    VP_U32(s, 0x28) = 0;
    VP_U32(s, 0x144) = 0;
    VP_U32(s, 0x148) = 0;
    VP_U32(s, 0x14C) = 0;
    VP_U32(s, 0x150) = 0xFFFFFFFF;
    VP_U32(s, 0x13C) = 0;
    VP_U32(s, 0x140) = 0;
    VP_U32(s, 0x154) = 0;
    return s;
}

// spawn: a new VP (m == 0) or the given one, owner OBJ at +0x18
VP* VP::spo_GetNewVPInstance(OBJ* o, MDF* m) {
    VP* p;
    if (m != 0) {
        p = (VP*)m;
    } else {
        p = (VP*)fn_8001CBD8(lbl_804A807C, 0x158);
        if (p != 0) p = (VP*)__ct__2VPFv(p);
    }
    VP_PTR(p, 0x18) = o;
    return p;
}

VP* VP::po_GetNewInstance(OBJ* o, MDF* m) {
    return spo_GetNewVPInstance(o, m);
}

void VP::Destroy(unsigned long a, unsigned long b) {
    char* self = (char*)this;
    if (b != 0) return;
    fn_80120F5C(self, a, b);
    if (VP_PTR(self, 0x13C) != 0) {
        ((K3D_texture*)VP_PTR(self, 0x13C))->LinkToRenderTarget(0);
        fn_8027DA78(lbl_8054E178 + 0x498, (unsigned long)VP_PTR(self, 0x13C));
        VP_U32(self, 0x13C) = 0;
    }
    if (VP_PTR(self, 0x140) != 0) {
        RT_Manager* mgr = *(RT_Manager**)(lbl_8054E178 + 0x19E54);
        mgr->Release(self + 0x140);
    }
    VP_U32(self, 0x10C) = 0;
    fn_800403C4(lbl_804A807C, VP_PTR(self, 0x148));
    fn_800403C4(lbl_804A807C, VP_PTR(self, 0x14C));
    if (a != 0 && self != 0) {
        ((VP_Virtual*)self)->Delete(1);
    }
}

extern "C" void* __dt__2VPFv(void* self, short flag) {
    if (self != 0 && flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

VP* VP::po_Duplicate(OBJ* o, unsigned long flags, MDF* m) {
    char* self = (char*)this;
    char* n = (char*)((VP_Virtual*)self)->GetNewInstance(o, m);
    memcpy(n + 0x20, self + 0x20, 0x118);
    if (VP_PTR(self, 0x13C) != 0) LOA_AddRefToAddress(VP_PTR(self, 0x13C), 1);
    VP_U32(n, 0x150) = VP_U32(self, 0x150);
    VP_U32(n, 0x144) = VP_U32(self, 0x144);
    VP_U32(n, 0x148) = VP_U32(self, 0x148);
    if (VP_U32(n, 0x148) != 0) {
        VP_PTR(n, 0x148) = fn_8001CBD8(lbl_804A807C, VP_U32(self, 0x144) << 2);
        memcpy(VP_PTR(n, 0x148), VP_PTR(self, 0x148), VP_U32(self, 0x144) << 2);
    }
    VP_U32(n, 0x14C) = VP_U32(self, 0x14C);
    if (VP_U32(n, 0x14C) != 0) {
        VP_PTR(n, 0x14C) = fn_8001CBD8(lbl_804A807C, VP_U32(self, 0x144) << 2);
        memcpy(VP_PTR(n, 0x14C), VP_PTR(self, 0x14C), VP_U32(self, 0x144) << 2);
    }
    fn_8012107C(self, o, n, flags);
    return (VP*)n;
}

// ---- per-frame render (viewpoint into the ViD, render-target texture binding) ----
void VP::RenderVP() {
    char* self = (char*)this;
    unsigned long k = VP_U32(self, 0x28);
    if (k - 2 <= 1) {
        VP_U32(self, 0x124) = VP_U32(self, 0x148);
        VP_U32(self, 0x128) = VP_U32(self, 0x144);
        VP_U32(self, 0x12C) = VP_U32(self, 0x150);
        VP_U32(self, 0x130) = VP_U32(self, 0x14C);
    }
    if (VP_U32(self, 0x24) == 5) {
        if (VP_F32(self, 0x134) == 0.0f) return;
        if (VP_PTR(lbl_8054DD84, 0x85DC) != 0) return;
        VP_U32(self, 0xFC) = fn_80282F08(lbl_8054E178);
        VP_U32(self, 0x100) = fn_80282F18(lbl_8054E178);
        if (VP_U32(lbl_8054E178, 0xD28) == VP_U32(self, 0x154)) return;
        void* mtx = fn_8006D108(VP_PTR(self, 0x18), 1, 1);
        ((ViD*)lbl_8054DD84)->AddViewpoint((K3D_tt_ViewPoint*)(self + 0x20), (MTH_tt_TrMatrix*)mtx);
        VP_U32(self, 0x154) = VP_U32(lbl_8054E178, 0xD28);
        return;
    }
    if (VP_U32(self, 0x108) & 1) return;
    void* tex = VP_PTR(self, 0x13C);
    if (tex == 0) return;
    if ((VP_U32(tex, 0) & 0x80000) == 0) return;
    void* t30 = VP_PTR(tex, 0x30);
    if (t30 == 0) return;
    if (VP_U32(t30, 4) != 2) return;
    ((K3D_texture*)tex)->LinkToRenderTarget(0);
    unsigned long w, h;
    switch (VP_U32(self, 0x24)) {
    case 4:
    case 0:
        tex = VP_PTR(self, 0x13C);
        VP_U32(self, 0xFC) = w = VP_U16(tex, 8);
        VP_U32(self, 0x100) = h = VP_U16(tex, 0xA);
        break;
    default:
        return;
    }
    RT_Desc* r5 = (RT_Desc*)VP_PTR(self, 0x140);
    if (r5 != 0) {
        if (r5->b10 != 0 || r5->w != w || r5->h != h || (r5->flags & 0x200800) != 0x800) {
            RT_Manager* mgr = *(RT_Manager**)(lbl_8054E178 + 0x19E54);
            mgr->Release(self + 0x140);
        }
    }
    void* rt = VP_PTR(self, 0x140);
    if (rt == 0) {
        RT_Manager* mgr = *(RT_Manager**)(lbl_8054E178 + 0x19E54);
        rt = mgr->Create(lbl_80427110, VP_U32(self, 0x20), (unsigned short)VP_U32(self, 0xFC),
                         (unsigned short)VP_U32(self, 0x100), 0, 0x800, self + 0x140);
        VP_PTR(self, 0x140) = rt;
        if (rt == 0) return;
    }
    ((K3D_texture*)VP_PTR(self, 0x13C))->LinkToRenderTarget((K3D_texture*)rt);
    VP_U32(self, 0x10C) = VP_U32(self, 0x13C);
    if (VP_PTR(self, 0x13C) == 0) return;
    if (VP_U32(self, 0x24) != 4) {
        if (VP_U32(lbl_8054E178, 0xD28) == VP_U32(self, 0x154)) return;
    }
    void* mtx = fn_8006D108(VP_PTR(self, 0x18), 1, 1);
    ((ViD*)lbl_8054DD84)->AddViewpoint((K3D_tt_ViewPoint*)(self + 0x20), (MTH_tt_TrMatrix*)mtx);
    VP_U32(self, 0x154) = VP_U32(lbl_8054E178, 0xD28);
}

// Projects a world point (in) through the inverse of the object matrix; out = screen x, z (y = 1 after the divide).
// The inverse view matrix is hand-written paired-single asm in the original: an inlined MTH_Matrix44InvertOrtho
// (3x3 transposed, column 3 = (0,0,0,1)) followed by an inlined MTH_Matrix44Vec3Transform of the negated
// translation (v.T = -(m.T) * R^T). C equivalent for the PC port:
//   for (i < 3) for (j < 3) v[i*4+j] = m[j*4+i];  v[3] = v[7] = v[11] = 0; v[15] = 1;
//   v.T = -(m.T.x * v.row0 + m.T.y * v.row1 + m.T.z * v.row2)
// The asm loads 1.0f itself (lfs into the same register as the negated z), so the scheduler keeps that load late;
// a C-side 1.0f is hoisted to the top of the block and takes another register.
static const float sVP_One = 1.0f;

extern "C" void fn_80103978(char* self, MTH_tt_Vector3* out, const MTH_tt_Vector3* in) {
    MTH_tt_Vector3 p;
    float v[16];
    float m[16];
    void* obj = fn_8006D108(VP_PTR(self, 0x18), 1, 1);
    fn_80103B94(m, (const char*)obj);
    register const float* a = m;
    register float* b = v;
    register const float* at = m + 12;
    register float* bt = v + 12;
    register float nz;
    register float zero = 0.0f;
    register float q2, q3, q4, q5, q6, q7, q8, q9;
    register float sz;
    asm {
        psq_l q3, 0x0(a), 0, 0
        psq_l q4, 0x10(a), 0, 0
        psq_l q2, 0x0(at), 0, 0
        ps_merge00 q9, q3, q4
        lfs nz, 0x8(at)
        ps_merge11 q6, q3, q4
        psq_l q3, 0x20(a), 0, 0
        ps_neg q7, q2
        psq_l q8, 0x8(a), 0, 0
        ps_mr q2, q9
        psq_st q6, 0x10(b), 0, 0
        fneg nz, nz
        psq_l q4, 0x18(a), 0, 0
        ps_merge11 q6, q3, q3
        psq_st q9, 0x0(b), 0, 0
        ps_merge00 q9, q8, q4
        stfs nz, 0x8(bt)
        ps_muls0 q5, q2, q7
        psq_l q2, 0x10(b), 0, 0
        stfs q6, 0x18(b)
        ps_madds1 q4, q2, q7, q5
        psq_l q6, 0x8(bt), 1, 0
        stfs q3, 0x8(b)
        psq_l q8, 0x28(a), 0, 0
        ps_madds0 q5, q9, q6, q4
        psq_l q2, 0x18(b), 1, 0
        psq_l q4, 0x8(b), 1, 0
        stfs q8, 0x28(b)
        ps_merge00 q3, q4, q2
        lfs nz, sVP_One
        psq_l q2, 0x28(b), 1, 0
        stfs nz, 0x3c(b)
        ps_mul q4, q7, q3
        ps_mul q3, q6, q2
        stfs zero, 0xc(b)
        ps_sum0 q2, q4, q2, q4
        stfs zero, 0x1c(b)
        stfs zero, 0x2c(b)
        ps_add sz, q3, q2
        psq_st q9, 0x20(b), 0, 0
        psq_st q5, 0x0(bt), 0, 0
        psq_st sz, 0x8(bt), 1, 0
    }
    MTH_Matrix44Vertex3Transform(&p, (const MTH_tt_Matrix44*)v, in);
    if (p.y <= 0.0f) {
        out->y = 2147483600.0f;
        out->x = 2147483600.0f;
        return;
    }
    float inv = 0.0f;
    if (p.y == 0.0f) {
        inv = 0.0f;
    } else {
        register float rp = p.y;
        register float rr;
        asm { fres rr, rp }
        inv = rr;
    }
    fn_80015FD4(&p, &p, inv);
    unsigned long h, w;
    w = VP_U32(self, 0xFC);
    if (w != 0) {
        h = VP_U32(self, 0x100);
        if (h != 0) {
            if (VP_U32(lbl_8054E178, 0x860) != 0) {
                p.x = p.x / (float)(w / h);
            } else {
                p.z = p.z / (float)(h / w);
            }
        }
    }
    float t = (float)tan((double)(VP_F32(self, 0x104) / 2.0f));
    float neg = -t;
    p.x /= neg;
    p.z /= neg;
    out->x = p.x;
    out->y = p.z;
    out->z = 1.0f;
}

// Unprojects a screen point (in.x, in.y) at depth in.z through the object matrix into out.
extern "C" void fn_80103C44(char* self, MTH_tt_Vector3* out, const MTH_tt_Vector3* in) {
    float t = (float)tan((double)(VP_F32(self, 0x104) / 2.0f));
    float neg = -t;
    MTH_tt_Vector3 d;
    d.x = neg * in->x;
    d.z = neg * in->y;
    d.y = 1.0f;
    unsigned long h, w;
    w = VP_U32(self, 0xFC);
    if (w != 0) {
        h = VP_U32(self, 0x100);
        if (h != 0) {
            if (VP_U32(lbl_8054E178, 0x860) != 0) {
                d.x *= (float)(w / h);
            } else {
                d.z *= (float)(h / w);
            }
        }
    }
    fn_80015FD4(&d, &d, in->z);
    void* obj = fn_8006D108(VP_PTR(self, 0x18), 1, 1);
    float m[16];
    fn_80103B94(m, (const char*)obj);
    MTH_Matrix44Vertex3Transform(out, (const MTH_tt_Matrix44*)m, &d);
}

// Out-of-address-order helpers (their callers above call them out of line).
extern "C" void fn_80103B94(float* o, const char* s) {
    register float q0, q1, q2, q3, q4, q5, q6, q7;
    register const char* src = s;
    register float* dst = o;
    asm {
        psq_l q1, 0x40(src), 0, 0
        psq_l q3, 0x50(src), 0, 0
        ps_sub q0, q1, q1
        psq_l q2, 0x48(src), 1, 0
        psq_l q4, 0x58(src), 1, 0
        psq_l q6, 0x68(src), 1, 0
        ps_merge00 q2, q2, q0
        psq_l q5, 0x60(src), 0, 0
        ps_merge00 q4, q4, q0
        psq_l q7, 0x80(src), 0, 0
        ps_merge00 q0, q6, q0
        psq_l q6, 0x88(src), 1, 0
        psq_st q1, 0x0(dst), 0, 0
        psq_st q2, 0x8(dst), 0, 0
        psq_st q3, 0x10(dst), 0, 0
        psq_st q4, 0x18(dst), 0, 0
        psq_st q5, 0x20(dst), 0, 0
        psq_st q0, 0x28(dst), 0, 0
        psq_st q7, 0x30(dst), 0, 0
        psq_st q6, 0x38(dst), 0, 0
    }
}

void MTH_Matrix44Vertex3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* mm, const MTH_tt_Vector3* v) {
    register float q0, q1, q2, q3, q4, q5, q6, q7;
    register const float* m = (const float*)mm;
    register const float* vin = (const float*)v;
    register float* o = (float*)out;
    asm {
        psq_l q0, 0x0(vin), 0, 0
        psq_l q5, 0x0(m), 0, 0
        psq_l q2, 0x20(m), 0, 0
        ps_muls0 q3, q5, q0
        psq_l q5, 0x10(m), 0, 0
        psq_l q1, 0x8(vin), 1, 0
        psq_l q6, 0x30(m), 0, 0
        ps_madds1 q3, q5, q0, q3
        psq_l q4, 0x18(m), 1, 0
        psq_l q7, 0x38(m), 1, 0
        ps_madds0 q3, q2, q1, q3
        ps_add q3, q3, q6
        psq_st q3, 0x0(o), 0, 0
        psq_l q3, 0x8(m), 1, 0
        ps_merge00 q5, q3, q4
        psq_l q4, 0x28(m), 1, 0
        ps_mul q3, q0, q5
        ps_mul q5, q1, q4
        ps_sum0 q0, q3, q4, q3
        ps_add q0, q5, q0
        ps_add q0, q0, q7
        psq_st q0, 0x8(o), 1, 0
    }
}

extern "C" unsigned long fn_80103D64() { return 0x400; }

// ---- load ----
// Reads the 0x118-byte view record from a stream; the version (u16 at +8, or the first stream word when 0)
// selects which fields exist: v4-v6 carry two unused words after the size, v1/v5 one after the texture id,
// v3+ read the 0x28 mode, v7/v8 have no size words and end with two skipped u16. The texture id is resolved
// through the loader (fn_800312A4 -> 0x13C) after the read.
unsigned long* VP::p_LoadViewpoint(unsigned long* stream) {
    char* self = (char*)this;
    void* sp8 = stream;
    unsigned long var_r31 = 0;
    memset(self + 0x20, 0, 0x118);
    unsigned long t = VP_U16(self, 0x8);
    if (t == 0) t = fn_8002CCDC(&sp8, 2, 0, 0);
    if (t == 0) {
        VP_U32(self, 0xFC) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x100) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_F32(self, 0x104) = fn_8002CE54(&sp8, 2, 0);
        VP_U32(self, 0x20) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x108) = fn_8002CCDC(&sp8, 2, 0, 0);
        var_r31 = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x24) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x28) = 0;
        VP_U32(self, 0x114) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x118) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x11C) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x120) = fn_8002CCDC(&sp8, 2, 0, 0);
    } else if (t == 1) {
        VP_U32(self, 0xFC) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x100) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_F32(self, 0x104) = fn_8002CE54(&sp8, 2, 0);
        VP_U32(self, 0x20) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x108) = fn_8002CCDC(&sp8, 2, 0, 0);
        var_r31 = fn_8002CCDC(&sp8, 2, 0, 0);
        fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x24) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x28) = 0;
        VP_U32(self, 0x114) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x118) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x11C) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x120) = fn_8002CCDC(&sp8, 2, 0, 0);
    } else if (t == 2) {
        VP_U32(self, 0xFC) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x100) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_F32(self, 0x104) = fn_8002CE54(&sp8, 2, 0);
        VP_U32(self, 0x20) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x108) = fn_8002CCDC(&sp8, 2, 0, 0);
        var_r31 = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x24) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x28) = 0;
        VP_U32(self, 0x114) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x118) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x11C) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x120) = fn_8002CCDC(&sp8, 2, 0, 0);
    } else if (t == 3) {
        VP_U32(self, 0xFC) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x100) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_F32(self, 0x104) = fn_8002CE54(&sp8, 2, 0);
        VP_U32(self, 0x20) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x108) = fn_8002CCDC(&sp8, 2, 0, 0);
        var_r31 = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x24) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x28) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x114) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x118) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x11C) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x120) = fn_8002CCDC(&sp8, 2, 0, 0);
    } else if (t == 4) {
        VP_U32(self, 0xFC) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x100) = fn_8002CCDC(&sp8, 2, 0, 0);
        fn_8002CCDC(&sp8, 2, 0, 0);
        fn_8002CCDC(&sp8, 2, 0, 0);
        VP_F32(self, 0x104) = fn_8002CE54(&sp8, 2, 0);
        VP_U32(self, 0x20) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x108) = fn_8002CCDC(&sp8, 2, 0, 0);
        var_r31 = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x24) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x28) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x114) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x118) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x11C) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x120) = fn_8002CCDC(&sp8, 2, 0, 0);
    } else if (t == 5) {
        VP_U32(self, 0xFC) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x100) = fn_8002CCDC(&sp8, 2, 0, 0);
        fn_8002CCDC(&sp8, 2, 0, 0);
        fn_8002CCDC(&sp8, 2, 0, 0);
        VP_F32(self, 0x104) = fn_8002CE54(&sp8, 2, 0);
        VP_U32(self, 0x20) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x108) = fn_8002CCDC(&sp8, 2, 0, 0);
        var_r31 = fn_8002CCDC(&sp8, 2, 0, 0);
        fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x24) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x28) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x114) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x118) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x11C) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x120) = fn_8002CCDC(&sp8, 2, 0, 0);
    } else if (t == 6) {
        VP_U32(self, 0xFC) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x100) = fn_8002CCDC(&sp8, 2, 0, 0);
        fn_8002CCDC(&sp8, 2, 0, 0);
        fn_8002CCDC(&sp8, 2, 0, 0);
        VP_F32(self, 0x104) = fn_8002CE54(&sp8, 2, 0);
        VP_U32(self, 0x20) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x108) = fn_8002CCDC(&sp8, 2, 0, 0);
        var_r31 = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x24) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x28) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x114) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x118) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x11C) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x120) = fn_8002CCDC(&sp8, 2, 0, 0);
    } else if (t - 7 <= 1) {
        VP_F32(self, 0x104) = fn_8002CE54(&sp8, 2, 0);
        VP_U32(self, 0x20) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x108) = fn_8002CCDC(&sp8, 2, 0, 0);
        var_r31 = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x24) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x28) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x114) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x118) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x11C) = fn_8002CCDC(&sp8, 2, 0, 0);
        VP_U32(self, 0x120) = fn_8002CCDC(&sp8, 2, 0, 0);
        Priv_ReadDOEu16(0, (void**)&sp8, 1, 0);
        Priv_ReadDOEu16(0, (void**)&sp8, 1, 0);
    }
    if (var_r31 != 0) {
        fn_800312A4(var_r31, self + 0x13C, (void (*)())fn_8026EA58, 0, 0);
    }
    return (unsigned long*)sp8;
}

// Loader callback: builds one VP from a LOA record (ref+8 = OBJ, ref+4 = key). Stream after the viewpoint:
// u32 id count, the ids (0x148), then a packed colour word stored byte-swapped at 0x150.
VP* VP::p_Callback_LoadVP(LOA_tt_Ref* ref) {
    char* r = (char*)ref;
    unsigned long off; VP* vp; unsigned long i;
    unsigned long* cur;
    unsigned long sz8;
    cur = fn_8003101C(lbl_8054DD80, ref, &sz8, 0, 0, -1);
    if (cur == 0) return 0;
    vp = spo_GetNewVPInstance((OBJ*)VP_PTR(r, 8), (MDF*)0);
    cur = fn_801216E8(vp, cur, VP_U32(r, 4));
    if (cur == 0) {
        if (vp != 0) ((VP_Virtual*)vp)->Delete(1);
        return 0;
    }
    cur = vp->p_LoadViewpoint(cur);
    VP_U32(vp, 0x144) = fn_8002CCDC(&cur, 2, 0, 0);
    if (VP_U32(vp, 0x144) != 0) {
        VP_PTR(vp, 0x148) = fn_8001CBD8(lbl_804A807C, VP_U32(vp, 0x144) << 2);
        for (i = 0, off = 0; i < VP_U32(vp, 0x144); i++, off += 4) {
            VP_U32(VP_PTR(vp, 0x148), off) = fn_8002CCDC(&cur, 2, 0, 0);
        }
        VP_PTR(vp, 0x14C) = fn_8001CBD8(lbl_804A807C, VP_U32(vp, 0x144) << 2);
    }
    VP_U32(vp, 0x150) = fn_80026B40(fn_8002CCDC(&cur, 2, 0, 0));
    fn_801217E8(vp, VP_U32(r, 4));
    return vp;
}

long VP::Load(OBJ* o, unsigned long id, void** slot) {
    fn_800312A4(id, slot, (void (*)())p_Callback_LoadVP, o, 0);
    return 1;
}

// Relinks the render-target texture (if any) through the K3D texture manager, then resolves the 0x148 id table.
void VP::AfterLoading() {
    char* self = (char*)this;
    if (VP_PTR(self, 0x13C) != 0) {
        fn_8027D944(lbl_8054E178 + 0x498, lbl_8054DD80, VP_PTR(self, 0x13C));
    }
    unsigned long off, i;
    for (i = 0, off = 0; i < VP_U32(self, 0x144); i++, off += 4) {
        fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (char*)VP_PTR(self, 0x148) + off, 0, 0);
    }
}

// ---- VIS instance-field setters ----
// Type-tagged ids walk the object's list (type 1 = head only); the 0x4C slot takes the value.
void VIS::IFVSetv(long id, MTH_tt_Vector3* v) {
    char* self = (char*)this;
    if (((unsigned long)id & 0xFFFF0000) == 0) return;
    K3D_geometric* g = ((MDF*)this)->po_GetGeometric(-1);
    char* node = (char*)VP_PTR(g, 0x64);
    int first = (id >> 24) == 1;
    while (!first && node != 0) node = (char*)VP_PTR(node, 8);
    if (node == 0) return;
    ((VIS_Node*)node)->Set(self + 0x20, id, v);
}

void VIS::IFVSetf(long id, float v) {
    unsigned long r0 = 0;
    if (((unsigned long)id & 0xFF000000) != 0) {
        K3D_geometric* g = ((MDF*)this)->po_GetGeometric(-1);
        char* node = (char*)VP_PTR(g, 0x64);
        int first = (id >> 24) == 1;
        while (!first && node != 0) node = (char*)VP_PTR(node, 8);
        if (node == 0) return;
        ((VIS_Node*)node)->SetF(this, id, v);
        return;
    }
    switch (id) {
    case 1:
        VP_F32(this, 0x12C) = v;
        break;
    case 2:
        VP_F32(this, 0x130) = v;
        break;
    case 3:
        VP_F32(this, 0x138) = v;
        break;
    case 4: {
        char* p = (char*)VP_PTR(this, 0x1A8);
        if (p != 0 && VP_F32(p, 0x120) != v) {
            VP_F32(p, 0x120) = v;
            r0 = 1;
        }
        break;
    }
    case 5: {
        char* p = (char*)VP_PTR(this, 0x1A8);
        if (p != 0 && VP_F32(p, 0x124) != v) {
            VP_F32(p, 0x124) = v;
            r0 = 1;
        }
        break;
    }
    case 6: {
        char* p = (char*)VP_PTR(this, 0x1A8);
        if (p != 0 && VP_F32(p, 0x130) != v) {
            VP_F32(p, 0x130) = v;
            r0 = 1;
        }
        break;
    }
    case 7: {
        char* p = (char*)VP_PTR(this, 0x1A8);
        if (p != 0 && VP_F32(p, 0x12C) != v) {
            VP_F32(p, 0x12C) = v;
            r0 = 1;
        }
        break;
    }
    default:
        break;
    }
    if (r0 != 0) {
        unsigned long flags = VP_U32(VP_PTR(this, 0x1A8), 0xD0);
        if ((flags & 0x40000) != 0 && (flags & 0x2000000) == 0) {
            ComputeShadowInstance(1, 0, 0);
        }
    }
}

extern "C" void fn_80104A5C() {}

extern "C" void fn_80104C34() {}

// VIS constructor (called by symbol)
extern "C" void* fn_80104C38(char* self) {
    fn_80120F20(self);
    *(void**)self = (void*)lbl_8044D070;
    __ct__18K3D_VisualInstanceFv(self + 0x20);
    VP_U16(self, 0xA) = 3;
    VP_U8(self, 0x1A0) = 0;
    VP_U32(self, 0x1AC) = 0;
    VP_U32(self, 0x1A8) = 0;
    VP_U32(self, 0x1A4) = 0;
    return self;
}
