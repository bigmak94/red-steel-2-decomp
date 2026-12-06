// K3D viewport / camera setup, throttle hook and the render-context projection helpers
// (0x802825D4-0x80282F78, part of the renderer TU).
#include "LyN/lyn.h"

#define AT(p, T, off) (*(T*)((char*)(p) + (off)))

typedef void (*K3D_ThrottleFn)(void);

struct K3D_RenderContext {
    void SetScissor(unsigned int x0, unsigned int y0, unsigned int x1, unsigned int y1);
    void SetProj(const MTH_tt_Matrix44& a, const MTH_tt_Matrix44& b);
    void SetView(const MTH_tt_Matrix44& m);
};
struct K3D_Camera { void UpdateParams(); };
struct K3D_BasicCamera { bool b_IsPerspective() const; };

struct K3D {
    void PrepareClassicRendering(unsigned long flag);
    void CameraLinearDepthBias(float f);
    void AssignViewport(float x, float y, float w, float h);
    void SetViewportRenderContext();
    K3D_ThrottleFn SetThrottleCallback(K3D_ThrottleFn cb);
    void Throttle();
};

extern void* lbl_8054E178;                 // K3D_S render root (+0x1ABC0 = flag word)

extern "C" void fn_80282BE8(K3D* self, MTH_tt_Matrix44* outA, MTH_tt_Matrix44* outB, long flag);
extern "C" float fn_80282E9C(K3D* self);

extern "C" unsigned long fn_802A61DC(float f);                      // float -> unsigned (__cvt_fp2unsigned)
extern "C" void fn_8028329C(void* k3d);
extern "C" void* fn_80283130(void* k3d);
extern "C" void fn_802833BC(void* ctx, long a, void* p, long b, long c);
extern "C" void fn_80036CC0(void* dst, const void* src);             // 64-byte matrix copy
extern "C" void fn_80282494(void* dst, const void* src);             // matrix store (K3D view/proj slot)
extern "C" void fn_80298524(void* k3d, const void* m);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const void* a, const void* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_800BAF3C(MTH_tt_Vector3* v);
extern "C" void* fn_802A2B1C(void* camera);
extern "C" MTH_tt_Vector3* fn_802A2B20(void* camera);
extern "C" float fn_802A2B3C(void* camera);
extern "C" float fn_802A2B70(void* camera);
extern "C" float fn_8027FF98(void* camera);
extern "C" float fn_8027FF90(void* camera);
extern "C" void MTH_Matrix44InvertOrtho__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* in);
extern "C" void MTH_Matrix44OrthoOffCenterLH__FP15MTH_tt_Matrix44ffffff(MTH_tt_Matrix44* m, float l, float r, float b, float t, float n, float f);
extern "C" void MTH_Matrix44PerspectiveFovLH__FP15MTH_tt_Matrix44ffff(MTH_tt_Matrix44* m, float fovy, float aspect, float n, float f);

// ---------------------------------------------------------------------------------------------------------------
extern "C" unsigned long fn_802825D4(void* k3d) { return AT(k3d, unsigned long, 0x5d8); }
extern "C" void fn_802825DC(void* k3d, unsigned long v) { AT(k3d, unsigned long, 0x5d8) = v; }

// NONMATCHING: 90% the vtable load is scheduled before the argument setup
void K3D::PrepareClassicRendering(unsigned long flag) {
    fn_8028329C(this);
    AT(this, unsigned long, 0x104) = AT(this, unsigned long, 0x108);
    if (flag != 0) {
        void* m468 = AT(this, void*, 0x468);
        void (*fn)(void*, unsigned long, void*) = (void (*)(void*, unsigned long, void*))(*(void***)this)[9];
        fn(this, 0xb0, m468);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// NONMATCHING: 96% paired-single / register order in the normalize block
void K3D::CameraLinearDepthBias(float f) {
    if (AT(this, float, 0x6c) != 0.0f) {
        if (f != 0.0f) fn_80036CC0((char*)this + 0x2d0, (char*)this + 0x2c);
        else fn_80298524(this, (char*)this + 0x2c);
    }
    if (f != 0.0f) {
        if (AT(this, float, 0x6c) == 0.0f) fn_80036CC0((char*)this + 0x2c, (char*)this + 0x2d0);
        MTH_tt_Matrix44 m18;
        fn_80036CC0(&m18, (char*)this + 0x2d0);
        MTH_tt_Vector3 v8;
        void* r31 = AT(this, void*, 0x430);
        if (r31 != 0) fn_80010CE0(&v8, fn_802A2B20((char*)this + 0x5dc), (char*)r31 + 0xa8);
        else fn_80010CE0(&v8, fn_802A2B20((char*)this + 0x5dc), (char*)this + 0x300);

        // |v|^2 exactly as the asm computes it (ps_sum0 of the paired squares), then one frsqrte Newton step.
        register const MTH_tt_Vector3* pv = &v8;
        register float sq;
        register float l2;
        asm {
            psq_l sq, 0(pv), 0, 0
            ps_mul sq, sq, sq
            lfs l2, 8(pv)
            ps_madd l2, l2, l2, sq
            ps_sum0 l2, l2, sq, sq
        }
        if (0.0f != l2) {
            register float est;
            register float c05 = 0.5f;
            register float c3 = 3.0f;
            register float t;
            register float s;
            asm {
                frsqrte est, l2
                fmuls t, est, est
                fmuls est, est, c05
                fnmsubs t, t, l2, c3
                fmuls s, t, est
            }
            fn_80015FD4(&v8, &v8, s);
        } else {
            v8.x = 0.0f;
            v8.y = 0.0f;
            v8.z = 0.0f;
        }
        fn_80015FD4(&v8, &v8, f);
        // m18 translation += v8 (paired-single add, as the asm does it)
        register float* pd = &m18.m[3][0];
        register float* psrc = (float*)&v8;
        register float a01, a2, b01, b2;
        asm {
            psq_l a01, 0(pd), 0, 0
            psq_l b01, 0(psrc), 0, 0
            psq_l a2, 8(pd), 1, 0
            psq_l b2, 8(psrc), 1, 0
            ps_add a01, a01, b01
            ps_add a2, a2, b2
            psq_st a01, 0(pd), 0, 0
            psq_st a2, 8(pd), 1, 0
        }
        fn_80298524(this, &m18);
    }
    AT(this, float, 0x6c) = f;
}

// ---------------------------------------------------------------------------------------------------------------
// NONMATCHING: 87% fmadds operand order and stack-temp load order differ; logic verified block by block
void K3D::AssignViewport(float x, float y, float w, float h) {
    unsigned long W = AT(this, unsigned long, 0x870);
    unsigned long left = fn_802A61DC(x * (float)W + 0.5f);
    unsigned long H = AT(this, unsigned long, 0x874);
    unsigned long top = fn_802A61DC(y * (float)H + 0.5f);
    unsigned long pw = fn_802A61DC(w * (float)W + 0.5f);
    unsigned long ph = fn_802A61DC(h * (float)H + 0.5f);
    if (left + pw > W) pw--;
    if (top + ph > H) ph--;

    AT(this, unsigned long, 0x5c8) = left;
    AT(this, unsigned long, 0x5cc) = H - top - ph;
    AT(this, unsigned long, 0x5c0) = pw;
    AT(this, unsigned long, 0x5c4) = ph;
    AT(this, float, 0x5d0) = (float)pw * 0.5f + (float)left;
    AT(this, float, 0x5d4) = (float)ph * 0.5f + (float)(H - top - ph);
    ((K3D_Camera*)((char*)this + 0x5dc))->UpdateParams();
}

// ---------------------------------------------------------------------------------------------------------------
// NONMATCHING: 91% viewport field load order
void K3D::SetViewportRenderContext() {
    void* ctx = fn_80283130(this);
    fn_802833BC(ctx, 0, AT(this, void*, 0x19E78), 0, 0);

    long x = AT(this, long, 0x5c8);
    long w = AT(this, long, 0x5c0);
    long y = AT(this, long, 0x5cc);
    long h = AT(this, long, 0x5c4);
    unsigned long W = AT(this, unsigned long, 0x870);
    unsigned long H = AT(this, unsigned long, 0x874);
    unsigned long y1 = (unsigned long)(y + h);
    if (y1 > H) y1 = H;
    unsigned long x1 = (unsigned long)(x + w);
    if (x1 > W) x1 = W;
    unsigned long sy = (unsigned long)y >> 31;
    unsigned long sx = (unsigned long)x >> 31;
    ((K3D_RenderContext*)ctx)->SetScissor((unsigned short)(x & (sx - 1)), (unsigned short)(y & (sy - 1)), (unsigned short)x1, (unsigned short)y1);

    MTH_tt_Matrix44 ma, mb;
    fn_80282BE8(this, &ma, &mb, 0);
    ((K3D_RenderContext*)ctx)->SetProj(ma, mb);

    MTH_tt_Matrix44 m48;
    fn_80282494(&m48, fn_802A2B1C((char*)this + 0x5dc));
    fn_800BAF3C((MTH_tt_Vector3*)((char*)&m48 + 0x10));
    MTH_tt_Matrix44 inv;
    MTH_Matrix44InvertOrtho__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(&inv, &m48);
    ((K3D_RenderContext*)ctx)->SetView(inv);
}

// ---------------------------------------------------------------------------------------------------------------
// NONMATCHING: 94% load and register order
extern "C" void fn_80282A6C(K3D* self) {
    void* ctx = fn_80283130(self);
    void* p = AT(self, void*, 0x828);
    if (p != 0) {
        if (*(unsigned long*)p & 0x00200000) fn_802833BC(ctx, 0, p, 0, (long)(signed char)AT(self, long, 0x830));
        else fn_802833BC(ctx, 0, p, 0, 0);
    } else {
        fn_802833BC(ctx, 0, AT(self, void*, 0x19E78), 0, 0);
    }

    long y = AT(self, long, 0x5cc);
    long h = AT(self, long, 0x5c4);
    unsigned long H = AT(self, unsigned long, 0x874);
    long x = AT(self, long, 0x5c8);
    long w = AT(self, long, 0x5c0);
    unsigned long W = AT(self, unsigned long, 0x870);
    unsigned long y1 = (unsigned long)(y + h);
    if (y1 > H) y1 = H;
    unsigned long x1 = (unsigned long)(x + w);
    if (x1 > W) x1 = W;
    unsigned long sy = (unsigned long)y >> 31;
    unsigned long sx = (unsigned long)x >> 31;
    ((K3D_RenderContext*)ctx)->SetScissor((unsigned short)(x & (sx - 1)), (unsigned short)(y & (sy - 1)), (unsigned short)x1, (unsigned short)y1);

    MTH_tt_Matrix44 m48;
    fn_80282494(&m48, fn_802A2B1C((char*)self + 0x5dc));
    fn_800BAF3C((MTH_tt_Vector3*)((char*)&m48 + 0x10));
    MTH_tt_Matrix44 inv;
    MTH_Matrix44InvertOrtho__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(&inv, &m48);
    ((K3D_RenderContext*)ctx)->SetView(inv);

    if (AT(self, unsigned long, 0x740) != 4) {
        unsigned long saved = AT(lbl_8054E178, unsigned long, 0x1ABC0);
        AT(lbl_8054E178, unsigned long, 0x1ABC0) = 0;
        fn_80282BE8((K3D*)lbl_8054E178, (MTH_tt_Matrix44*)((char*)self + 0x788), (MTH_tt_Matrix44*)((char*)self + 0x7c8), 0);
        AT(lbl_8054E178, unsigned long, 0x1ABC0) = saved;
    }
    ((K3D_RenderContext*)ctx)->SetProj(*(MTH_tt_Matrix44*)((char*)self + 0x788), *(MTH_tt_Matrix44*)((char*)self + 0x7c8));
}

// ---------------------------------------------------------------------------------------------------------------
// NONMATCHING: 93% register allocation (self/outA/outB one register higher, 16 bytes more frame); logic verified
extern "C" void fn_80282BE8(K3D* self, MTH_tt_Matrix44* outA, MTH_tt_Matrix44* outB, long flag) {
    MTH_tt_Matrix44 m;
    // identity via paired-single merges and psq stores (the target does the same)
    {
        register float* mp = &m.m[0][0];
        register float one = 1.0f;
        register float zero = 0.0f;
        register float t0;
        register float t2;
        asm {
            psq_st zero, 8(mp), 0, 0
            ps_merge00 t0, zero, one
            ps_merge00 t2, one, zero
            psq_st zero, 0x18(mp), 0, 0
            psq_st t2, 0(mp), 0, 0
            psq_st t0, 0x10(mp), 0, 0
            psq_st zero, 0x20(mp), 0, 0
            psq_st t2, 0x28(mp), 0, 0
            psq_st zero, 0x30(mp), 0, 0
            psq_st t0, 0x38(mp), 0, 0
        }
    }

    unsigned long w = AT(self, unsigned long, 0x5c0);
    unsigned long h = AT(self, unsigned long, 0x5c4);
    if (flag != 0) {
        MTH_Matrix44OrthoOffCenterLH__FP15MTH_tt_Matrix44ffffff(&m, 0.0f, (float)w, -(float)h, 0.0f, 3.0f, -3.0f);
        fn_80282494((char*)self + 0x6fc, &m);
    } else {
        void* cam = (char*)self + 0x5dc;
        if (((K3D_BasicCamera*)cam)->b_IsPerspective()) {
            float b, a;
            a = fn_8027FF98(cam);
            b = fn_8027FF90(cam);
            MTH_Matrix44PerspectiveFovLH__FP15MTH_tt_Matrix44ffff(&m, fn_802A2B3C(cam), 1.0f, b, a);
        } else {
            float far, p1, p2, p3, p4, near;
            p1 = -1.0f * fn_802A2B70(cam);
            p2 = fn_802A2B70(cam);
            p3 = fn_802A2B70(cam);
            p4 = -1.0f * fn_802A2B70(cam);
            far = fn_8027FF98(cam);
            near = fn_8027FF90(cam);
            MTH_Matrix44OrthoOffCenterLH__FP15MTH_tt_Matrix44ffffff(&m, p1, p2, p4, p3, near, far);
        }

        unsigned long fld = AT(self, unsigned long, 0x1ABC0);
        unsigned long r860 = AT(self, unsigned long, 0x860);
        if (fld != 0) {
            if (r860 != 0) m.m[0][0] /= fn_80282E9C(self);
            else m.m[1][1] *= fn_80282E9C(self);
        } else {
            if (r860 != 0) m.m[0][0] *= (float)h / (float)w;
            else m.m[1][1] *= (float)w / (float)h;
        }
        fn_80282494(outB, &m);
    }
    fn_80282494(outA, &m);
}

// ---------------------------------------------------------------------------------------------------------------
extern "C" float fn_80282E9C(K3D* self) {
    switch (AT(self, unsigned long, 0x85c)) {
    case 0: return 1.0f;
    case 1: return 1.3333334f;
    case 2: return 2.4f;
    case 3: return 1.7777778f;
    case 4: return 1.6f;
    case 5: return 1.25f;
    case 6: return 1.5f;
    case 7: return 0.0f;
    default: return 0.0f;
    }
}

// ---------------------------------------------------------------------------------------------------------------
extern "C" unsigned long fn_80282F08(void* k3d) { return AT(k3d, unsigned long, 0x870); }
extern "C" void fn_80282F10(void* k3d, unsigned long v) { AT(k3d, unsigned long, 0x870) = v; }
extern "C" unsigned long fn_80282F18(void* k3d) { return AT(k3d, unsigned long, 0x874); }
extern "C" void fn_80282F20(void* k3d, unsigned long v) { AT(k3d, unsigned long, 0x874) = v; }

K3D_ThrottleFn K3D::SetThrottleCallback(K3D_ThrottleFn cb) {
    K3D_ThrottleFn old = AT(this, K3D_ThrottleFn, 0x130);
    AT(this, K3D_ThrottleFn, 0x130) = cb;
    return old;
}

void K3D::Throttle() {
    K3D_ThrottleFn cb = AT(this, K3D_ThrottleFn, 0x130);
    if (cb) cb();
}

// Empty on Wii (the target is a bare blr).
extern "C" long fn_80282F50(void) { return 1; }
extern "C" void fn_80282F58(void) {}
extern "C" void fn_80282F5C(void) {}
extern "C" void fn_80282F60(void* k3d) {}
extern "C" void fn_80282F64(void) {}
extern "C" void fn_80282F68(void* list) {}
extern "C" void fn_80282F6C(void) {}
extern "C" void fn_80282F70(long a, long b, long c, long d) {}
extern "C" void fn_80282F74(long a, long b, long c, long d, float f1, float f2) {}
