// Render state block (0x8020AC94-0x8020B628, part of the renderer TU).
// lbl_8054E178 = K3D video/render root (offsets 0x418.., 0x1AE28.. = video flags).
// lbl_8054E1C8 = render state block (0x84.., 0xb0/0xf0 per-slot tables, 0x1e8 dirty record).
// Offsets are written with FLD(type, base, off) so the displacement folds exactly like the original asm.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
typedef void (*VFnV)(void*);
typedef void* (*VFnP)(void*);
#define VCV(o, n) ((VFnV)((*(void***)(o))[n]))(o)
#define VCP(o, n) ((VFnP)((*(void***)(o))[n]))(o)

extern void* lbl_8054E178;
extern void* lbl_8054E1C8;
extern void* lbl_8054E194;
extern float* lbl_8054E218;
extern long lbl_8054E080;
extern char lbl_8045ECD0[0x20];
extern char lbl_804A807C[0x480];

extern "C" void fn_8033D240(long);
extern "C" void fn_80267E68(void* k3d);
extern "C" float fn_8027FF98(void*);
extern "C" float fn_8027FF90(void*);
extern "C" void fn_80006778(long, float, float, float, float);
extern "C" void fn_8033FC30(long, long, unsigned long);
extern "C" void fn_8020F3C8(void*, void*);
extern "C" void fn_8020F354(void*, long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void fn_8020A740(unsigned char, long, unsigned char);
extern "C" void fn_8033FBF0(long, long, long, long, long);
extern "C" void fn_80340410(unsigned long);
extern "C" void fn_8029B568(void*, void*);
extern "C" void fn_8029B41C(void*, void*);
extern "C" void fn_8033DE70(long, void*);
extern "C" void fn_8033DF50(long, void*);
extern "C" void fn_8033E030(long);
extern "C" void fn_8033E060(long, long, long, long, long, long, long);
extern "C" void fn_8033C280(long);
extern "C" void fn_8033FE20(long);
extern "C" void fn_8033FCC0(long, long, long, long);
extern "C" void fn_8033F820(long, long, long, long, long);
extern "C" void fn_8033F8A0(long, long, long, long, long, long);
extern "C" void fn_8033F860(long, long, long, long, long);
extern "C" void fn_8033F900(long, long, long, long, long, long);
extern "C" void fn_8033FB30(long, long, long);
extern "C" void fn_80340370(long);
extern "C" void fn_803403A0(long);
extern "C" void fn_8020B7C8(void*);
extern "C" void fn_8020B588(char*);
#ifdef RS2_NATIVE
extern "C" long fn_8020AD6C(long);   // the original leaves the argument in r3 (fn_8033D240 keeps it)
#else
extern "C" void fn_8020AD6C(long);
#endif
extern "C" void fn_8020B190(long, unsigned char, long, long, unsigned char);
extern "C" void fn_8020B248(unsigned char);

// Generic engine object with virtuals (vtable slot k at 8 + 4*k).
class K3D_VObj {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
};

// NONMATCHING: 95.7% original computes idx = 4*i + 0x20000, subi 0x5434 as a separate op, then add self; ours folds the subi into the displacement (same logic)
extern "C" void fn_8020AC94(char* self) {
    for (long i = 0; i < 16; i++) {
        if (*(long*)((char*)(self + 4 * i + 0x20000) - 0x5434) != 0) {
            FLD(K3D_VObj*, self, 0x19E54)->v5();
        }
    }
}

extern "C" void fn_8020AD04() {
}

extern "C" long fn_8020AD08() {
    return 0;
}

extern "C" long fn_8020AD10() {
    return 1;
}

extern "C" void fn_8020AD18() {
    char* K = (char*)lbl_8054E178;
    FLD(long, K, 0x1AE2C) = 1;
    FLD(long, K, 0x1AE28) = 1;
    fn_8020AD6C(1);
    K = (char*)lbl_8054E178;
    FLD(long, K, 0x1AE30) = 0;
    FLD(long, K, 0x1AE28) = 1;
}

#ifdef RS2_NATIVE
extern "C" long fn_8020AD6C(long v) {
    char* R = (char*)lbl_8054E1C8;
    if (FLD(long, R, 0xac) == v && FLD(long, R, 0) == 0) return v;
    FLD(long, R, 0xac) = v;
    fn_8033D240(v);
    return v;
}
#else
extern "C" void fn_8020AD6C(long v) {
    char* R = (char*)lbl_8054E1C8;
    if (FLD(long, R, 0xac) == v && FLD(long, R, 0) == 0) return;
    FLD(long, R, 0xac) = v;
    return fn_8033D240(v);
}
#endif

// GXSetZTexture state cache in the render state block (+0x1E8 op, +0x1EC fmt, +0x1F0 bias).
// The original inlines a cached setter whose arguments are read back from the cache itself, which leaves
// the self-compares (cmplw r31,r31 / cmpw r30,r30) unfolded; a plain local version gets them folded away.
struct WGL_ZTexState { long op; long fmt; unsigned long bias; };
struct WGL_RenderState { long force; char pad4[0x1e8 - 4]; WGL_ZTexState zt; };
inline __attribute__((always_inline)) void WGL_SetZTextureCached(const WGL_ZTexState& z) {
    WGL_RenderState* R = (WGL_RenderState*)lbl_8054E1C8;
    if (R->zt.op != z.op || R->zt.bias != z.bias || R->zt.fmt != z.fmt || R->force != 0) {
        fn_8033FC30(z.op, z.fmt, z.bias);
        R->zt.op = z.op;
        R->zt.fmt = z.fmt;
        R->zt.bias = z.bias;
    }
}

// fog (fn_80006778, probably a GXSetFog wrapper): type 2 (GX_FOG_PERSP_LIN) when end > start, else 0 (off);
// the first agent had the type inverted. lbl_8054E218 = fog params (+4 start, +8 end).
// NONMATCHING: 99.4% fog range pointer/mode get r30/r29 instead of r31/r30 (logic verified)
extern "C" void fn_8020AD94() {
    long flag = 0;
    char* K = (char*)lbl_8054E178;
    if ((FLD(long, K, 0x418) & 0x10) != 0 && FLD(long, K, 0x5bc) != 0) flag = 1;
    if (flag) {
        float* P = lbl_8054E218;
        long mode = 2;
        if (P[2] - P[1] <= 0.0f) mode = 0;
        fn_80006778(mode, P[1], P[2], fn_8027FF90(lbl_8054E194), fn_8027FF98(lbl_8054E194));
    } else {
        fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    {
        WGL_RenderState* R = (WGL_RenderState*)lbl_8054E1C8;
        WGL_ZTexState z;
        z.bias = R->zt.bias;
        z.fmt = R->zt.fmt;
        z.op = 0;
        WGL_SetZTextureCached(z);
    }
    FLD(long, lbl_8054E178, 0x4d8) = 0;
    if (FLD(long, lbl_8054E178, 0x430) != 0) fn_80267E68((void*)lbl_8054E178);
}

extern "C" void fn_8020AEE8() {
}

extern "C" void fn_8020AEEC(char* a, char* b) {
    if (FLD(long, b, 8) != 0) {
        char* K = (char*)lbl_8054E178;
        FLD(long, K, 0x41c) = FLD(long, K, 0x41c) | 0x40;
        fn_8020F3C8(a, b);
        K = (char*)lbl_8054E178;
        FLD(long, K, 0x41c) = FLD(long, K, 0x41c) & ~0x40;
    }
}


extern "C" void fn_8020AF38(char* a, char* b, char* c) {
    if (c == 0) return;
    char* K;
    for (unsigned long i = 0; i < *(unsigned short*)(c + 2); i++) {
        char* e = ((char**)FLD(char*, c, 0xc))[i];
        if (e != 0 && (FLD(long, e, 4) & 1)) continue;
        if (e != 0 && !(FLD(long, a, 0x14) & FLD(long, e, 0x14))) continue;
        K = (char*)lbl_8054E178;
        FLD(long, K, 0x424) = FLD(long, K, 0x420);
        fn_8029B568(lbl_8054E178, c);
        ((K3D_VObj*)e)->v5();
        fn_8029B41C(lbl_8054E178, b);
        ((K3D_VObj*)e)->v6();
    }
}

extern "C" void fn_8020B018() {
}

extern "C" void* fn_8020B01C(char* self, long arg) {
    if (self != 0) {
        *(void**)self = (void*)lbl_8045ECD0;
        ((K3D_VObj*)self)->v4();
        fn_8020F354(self, 0);
        if ((short)arg > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void fn_8020B098(char* self, float x) {
    long v = (long)(255.0f * x + 0.5f);
    unsigned char c = (unsigned char)v;
    FLD(unsigned char, self, 0x45) = c;
    FLD(unsigned char, self, 0x46) = c;
    FLD(unsigned char, self, 0x47) = c;
    FLD(unsigned char, self, 0x48) = c;
}

// Pending Z mode in the video root (+0x1AE28 dirty, +0x1AE2C compare enable, +0x1AE30 update enable,
// +0x1AE34 compare func), flushed through fn_8020A740 (cached GXSetZMode).
struct K3D_PendingZMode { char pad[0x1AE28]; long dirty; long enable; long update; long func; };

extern "C" void fn_8020B0D0() {
    fn_8020AD6C(0);
    fn_8020B190(7, 0, 1, 7, 0);
    fn_8020B248(1);
    K3D_PendingZMode* K = (K3D_PendingZMode*)lbl_8054E178;
    if (K->dirty != 0) {
        if (K->enable == 0 && K->update != 0) {
            fn_8020A740(1, 7, 1);
        } else {
            fn_8020A740(K->enable ? (unsigned char)1 : (unsigned char)0, K->func,
                        K->update ? (unsigned char)1 : (unsigned char)0);
        }
        K->dirty = 0;
    }
}

extern "C" void fn_8020B190(long a, unsigned char b, long c, long d, unsigned char e) {
    char* R = (char*)lbl_8054E1C8;
    if (FLD(long, R, 0x84) == a && FLD(unsigned char, R, 0x88) == b &&
        FLD(long, R, 0x8c) == c && FLD(long, R, 0x90) == d &&
        FLD(unsigned char, R, 0x94) == e && FLD(long, R, 0) == 0) {
        return;
    }
    fn_8033FBF0(a, b, c, d, e);
    FLD(long, R, 0x84) = a;
    FLD(unsigned char, R, 0x88) = b;
    FLD(long, R, 0x8c) = c;
    FLD(long, R, 0x90) = d;
    FLD(unsigned char, R, 0x94) = e;
}

extern "C" void fn_8020B248(unsigned char v) {
    char* R = (char*)lbl_8054E1C8;
    if (FLD(unsigned char, R, 0x95) == v && FLD(long, R, 0) == 0) return;
    FLD(unsigned char, R, 0x95) = v;
    return fn_80340410((unsigned long)v);
}

// Same cached setter as WGL_SetZTextureCached, with the three values passed by value (fn_8020B278 only: scores better than the struct form there).
inline __attribute__((always_inline)) void WGL_SetZTextureV(long op, long fmt, unsigned long bias) {
    WGL_RenderState* R = (WGL_RenderState*)lbl_8054E1C8;
    if (R->zt.op != op || R->zt.bias != bias || R->zt.fmt != fmt || R->force != 0) {
        fn_8033FC30(op, fmt, bias);
        R->zt.op = op;
        R->zt.fmt = fmt;
        R->zt.bias = bias;
    }
}
// NONMATCHING: 99.5% render-state base register (r30 vs r27, and r28 vs r27 for the two state-cache reloads); logic verified
extern "C" void fn_8020B278(char* self) {
    WGL_SetZTextureV(0, ((WGL_RenderState*)lbl_8054E1C8)->zt.fmt, ((WGL_RenderState*)lbl_8054E1C8)->zt.bias);
    char* R = (char*)lbl_8054E1C8;
    if (!(FLD(unsigned char, R, 0x130) == 1 && FLD(long, R, 0) == 0)) {
        fn_80340370(1);
        FLD(unsigned char, R, 0x130) = 1;
    }
    R = (char*)lbl_8054E1C8;
    if (!(FLD(unsigned char, R, 0x131) == 1 && FLD(long, R, 0) == 0)) {
        fn_803403A0(1);
        FLD(unsigned char, R, 0x131) = 1;
    }
    if (lbl_8054E080 != 0) {
        for (unsigned long i = 0; i < 16; i++) {
            R = (char*)lbl_8054E1C8;
            if (((long*)(R + 0xb0))[i] != 0 || ((long*)(R + 0xf0))[i] != 0 || FLD(long, R, 0) != 0) {
                ((long*)(R + 0xb0))[i] = 0;
                ((long*)(R + 0xf0))[i] = 0;
                fn_8033FB30(i, ((long*)(R + 0xb0))[i], ((long*)(R + 0xf0))[i]);
            }
        }
        lbl_8054E080 = 0;
    }
    unsigned long z = 0;
    fn_8033DE70(4, &z);
    unsigned long t = *(unsigned long*)(self + 0x45);
    fn_8033DF50(4, &t);
    R = (char*)lbl_8054E1C8;
    if (!(FLD(unsigned char, R, 0xa8) == 1 && FLD(long, R, 0) == 0)) {
        FLD(unsigned char, R, 0xa8) = 1;
        fn_8033E030(1);
    }
    fn_8033E060(4, 0, 0, 0, 0, 0, 2);
    R = (char*)lbl_8054E1C8;
    FLD(unsigned char, R, 0xa9) = 0;
    fn_8033C280(0);
    R = (char*)lbl_8054E1C8;
    if (!(FLD(unsigned char, R, 0xaa) == 1 && FLD(long, R, 0) == 0)) {
        FLD(unsigned char, R, 0xaa) = 1;
        fn_8033FE20(1);
    }
    fn_8033FCC0(0, 0xff, 0xff, 4);
    fn_8033F820(0, 0xf, 0xf, 0xf, 0xa);
    fn_8033F8A0(0, 0, 0, 0, 1, 0);
    fn_8033F860(0, 7, 7, 7, 7);
    fn_8033F900(0, 0, 0, 0, 0, 0);
}

extern "C" void fn_8020B4F8() {
}

extern "C" long fn_8020B4FC() {
    return 1;
}

extern "C" void fn_8020B504() {
}

extern "C" long fn_8020B508() {
    return 0;
}

extern "C" void fn_8020B510() {
}

extern "C" void fn_8020B514() {
}

// Stores the zero before reading the field (different offsets, no aliasing): matches the original register use.
extern "C" void fn_8020B518(char* self, char* arg) {
    if (FLD(long, arg, 8) != 0) {
        FLD(long, self, 0xb4) = 0;
        long v = FLD(long, self, 0xb0);
        if (v != 0) fn_8020B588(self);
        fn_8020F3C8(self, arg);
        if (FLD(long, self, 0xb0) != 0) fn_8020B7C8(self);
    }
}

class K3D_VObj18 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void* v15();
};

// NONMATCHING: 99.4% scheduling of the two float loads
extern "C" void fn_8020B588(char* self) {
    float f0;
    if (FLD(long, self, 0xb0) != 0) {
        char* K = (char*)lbl_8054E178;
        f0 = 0.025f * FLD(float, K, 0xd0);
    } else {
        char* K = (char*)lbl_8054E178;
        char* P = (char*)FLD(void*, K, 0x430);
        f0 = 0.05f * FLD(float, P, 0xe8);
    }
    FLD(float, self, 0x54) = f0;
    if (FLD(long, self, 0xb0) != 0) {
        f0 = FLD(float, lbl_8054E178, 0xcc);
    } else {
        char* P = (char*)FLD(void*, lbl_8054E178, 0x430);
        f0 = FLD(float, P, 0xec);
    }
    FLD(float, self, 0x58) = f0;
    FLD(void*, self, 0x5c) = ((K3D_VObj18*)self)->v15();
}
