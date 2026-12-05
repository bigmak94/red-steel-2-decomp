// K3D renderer root, GizmosArray and dum-object (DO_) functions. Engine functions 0x80280260-0x802816A4.
// K3D object: byte-offset access through F<T>(this, off) (the root is ~0x1ABC8 bytes, only the used fields are named).
// Heap manager lbl_804A807C; K3D root lbl_8054E178 (K3D_S); vtable lbl_80470F00.
#include "LyN/lyn.h"

struct K3D; struct K3D_S; struct K3D_VisualInstance; struct K3D_geometric; struct K3D_GizmosArray;
struct K3D_tt_DumObj_; struct MTH_tt_TrMatrix;

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern char lbl_80470F00[0xD8];                  // K3D vtable
extern float lbl_8054F060;                       // 0.0f
extern float lbl_8054F078;                       // 1.0f
extern float lbl_8054F0DC;                       // 0.5f
extern float lbl_8054F1D8;                       // 3.0f
extern float lbl_8054F258;                       // 100.0f
extern float lbl_8054F574;                       // 100000.0f
extern K3D_S* lbl_8054E178;                      // K3D render root
extern void* lbl_8054E090;
extern void* lbl_8054E0C8;
extern void* lbl_8054E0F0;
extern void* lbl_8054E188;
extern void* lbl_8054E194;
extern void* lbl_8054DE44;
extern void* lbl_8054DE48;
extern void* lbl_8054DF60;

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_80040610(void* heap, void* p, unsigned long size, unsigned long align);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long owner);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long owner);
extern "C" void fn_80036CC0(void* dst, const void* src);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void __ct__13K3D_geometricFv(void* self);
extern "C" void __ct__15K3D_texturelistFv(void* self);
extern "C" void __ct__12K3D_HLSLlistFv(void* self);
extern "C" void __ct__10K3D_CameraFv(void* self);
extern "C" void __ct__17K3D_RL_PoolOldGenFv(void* self);
extern "C" void __ct__21K3D_VisibilityManagerFv(void* self);
extern "C" void __ct__23K3D_RenderParamsManagerFv(void* self);
extern "C" void __dt__17K3D_RL_PoolOldGenFv(void* self, int flag);
extern "C" void __dt__15K3D_texturelistFv(void* self, int flag);
extern "C" void Init__15K3D_texturelistFv(void* self);
extern "C" void Init__12K3D_HLSLlistFv(void* self);
extern "C" void ABGR_Init__Fv(void);
extern "C" void MTH_TrMatrixInvert__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix(MTH_tt_TrMatrix* dst, const MTH_tt_TrMatrix* src);
extern "C" void RegisterAll__3GOMFv(void);
extern "C" void LIG_SetNoLight__5K3D_SFv(K3D_S* self);
extern "C" void fn_80025028(void* p);
extern "C" void fn_80025044(void* p, int flag);
extern "C" void fn_80025094(void* p, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_80285840(void* p);
extern "C" void fn_802A2720(void* p, int flag);
extern "C" void fn_8026EFFC(void);
extern "C" long fn_80282F9C(void);
extern "C" void fn_80281728(void* self);
extern "C" void fn_80276E80(void* p);
extern "C" void fn_800F8AC8(void* p, int arg);
extern "C" void fn_80168958(void* p, int arg);
extern "C" void fn_800FA4C4(void* p, int arg);
extern "C" long fn_802816A4(void* self, unsigned long n);

// Global K3D heap free (the deleting destructors call this).
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

// Byte-offset field access on a raw engine object.
template <class T> inline T& F(void* base, unsigned long off) { return *(T*)((char*)base + off); }

struct K3D_tt_DumObj_ {
    unsigned long count;                         // +0x00 element count (per-entry arrays)
    unsigned long n4;                            // +0x04
    unsigned long n8;                            // +0x08
    unsigned long* arr;                          // +0x0C per-entry element counts
    K3D_geometric* geo;                          // +0x10 geometry (K3D_geometric, 0xBC bytes)
};

class K3D_geometric {
public:
    virtual void vdel(unsigned long del);        // slot 0 (deleting destructor, del = 1)
    virtual void vf1();                          // slot 1
    void DestroyContent(K3D_geometric* arg);
};

class K3D_S {
public:
    void LIG_SetNoLight();
};

class GOM {
public:
    static void RegisterAll();
};

class K3D {
public:
    K3D();
    ~K3D();
    void SetCullingDistance(float f);
    void DO_NeedGeom(K3D_tt_DumObj_* d, unsigned long a, unsigned long b, unsigned long c);
    void DO_NeedElem(K3D_tt_DumObj_* d, unsigned long idx, unsigned long n);
    void DO_Destroy(K3D_tt_DumObj_* d, unsigned long del);
    void Render_BeginScene();
    void Render_EndScene();
};

class K3D_GizmosArray {
public:
    K3D_GizmosArray();
    ~K3D_GizmosArray();
    void LinkClientInstance(K3D_VisualInstance* vi);
    void UnlinkClientInstance(K3D_VisualInstance* vi);
    void SetGizmosNumber(unsigned long n);
    void ResetIndex();
    bool b_CopyGizmos2Matrix44(unsigned char idx, struct MTH_tt_Matrix44* dst);
    void Compute(unsigned short flags);
};

// ---- 0x80280260 ----
void K3D::SetCullingDistance(float f) {
    F<float>(this, 0x19DD4) = f;
}

// ---- 0x8028026C ----
extern "C" void fn_8028026C(void* self, float f) {
    F<float>(self, 0xD30) = f;
}

// ---- 0x80280274 ----
// NONMATCHING: 96% register allocation (r26/r27 temporaries); logic verified
void K3D::DO_NeedGeom(K3D_tt_DumObj_* d, unsigned long a, unsigned long b, unsigned long c) {
    if (d->geo == 0) {
        void* p = fn_8001CBD8(lbl_804A807C, 0xBC);
        if (p) __ct__13K3D_geometricFv(p);
        d->geo = (K3D_geometric*)p;
    }
    K3D_geometric* g = d->geo;
    if (d->count < a) {
        F<void*>(g, 0x60) = fn_800404E8(lbl_804A807C, F<void*>(g, 0x60), a * 0x18);
        memset(((char*)F<void*>(g, 0x60)) + d->count * 0x18, 0, (a - d->count) * 0x18);
        d->arr = (unsigned long*)fn_800404E8(lbl_804A807C, d->arr, a * 4);
        memset((char*)d->arr + d->count * 4, 0, (a - d->count) * 4);
        d->count = a;
    }
    if (F<unsigned long>(g, 0x44) == 0) {
        F<void*>(g, 0x48) = fn_8001CBD8(lbl_804A807C, 0x14);
        memset(F<void*>(g, 0x48), 0, 0x14);
        F<unsigned long>(g, 0x44) = 1;
        void* t = fn_8001CBD8(lbl_804A807C, b * 4);
        F<void*>(F<void*>(g, 0x48), 0xC) = t;
        F<unsigned long>(F<void*>(g, 0x48), 0) = 1;
    }
    if (d->n4 < b) {
        F<void*>(g, 0x28) = fn_800404E8(lbl_804A807C, F<void*>(g, 0x28), b * 12);
        F<void*>(g, 0x34) = fn_800404E8(lbl_804A807C, F<void*>(g, 0x34), b * 12);
        F<void*>(g, 0x40) = fn_800404E8(lbl_804A807C, F<void*>(g, 0x40), b * 4);
        F<void*>(F<void*>(g, 0x48), 0xC) = fn_800404E8(lbl_804A807C, F<void*>(F<void*>(g, 0x48), 0xC), b * 4);
        d->n4 = b;
    }
    if (d->n8 < c) {
        F<void*>(g, 0x50) = fn_800404E8(lbl_804A807C, F<void*>(g, 0x50), c * 8);
        d->n8 = c;
    }
}

// ---- 0x80280440 ----
// NONMATCHING: 72% entry-buffer reload order and register allocation; logic verified
void K3D::DO_NeedElem(K3D_tt_DumObj_* d, unsigned long idx, unsigned long n) {
    if (idx < d->count) {
        if (d->arr[idx] < n) {
            K3D_geometric* g = d->geo;
            F<void*>((char*)F<void*>(g, 0x60) + idx * 0x18, 8) =
                fn_800404E8(lbl_804A807C, F<void*>((char*)F<void*>(g, 0x60) + idx * 0x18, 8), n * 12);
            d->arr[idx] = n;
        }
    }
}

// ---- 0x802804C4 ----
// NONMATCHING: 98% r4 argument of DestroyContent is not reproduced (target passes a leftover register)
void K3D::DO_Destroy(K3D_tt_DumObj_* d, unsigned long del) {
    if (d->geo == 0) return;
    F<unsigned long>(d->geo, 0x24) = d->n4;
    F<unsigned long>(d->geo, 0x30) = d->n4;
    F<unsigned long>(d->geo, 0x3C) = d->n4;
    F<unsigned long>(d->geo, 0x4C) = d->n8;
    F<unsigned long>(d->geo, 0x5C) = d->count;
    for (unsigned long i = 0; i < d->count; i++) {
        F<unsigned long>(F<void*>(d->geo, 0x60), i * 0x18) = d->arr[i];
    }
    if (F<void*>(d->geo, 0x28)) fn_800403C4(lbl_804A807C, F<void*>(d->geo, 0x28));
    if (F<void*>(d->geo, 0x34)) fn_800403C4(lbl_804A807C, F<void*>(d->geo, 0x34));
    if (F<void*>(d->geo, 0x50)) fn_800403C4(lbl_804A807C, F<void*>(d->geo, 0x50));
    d->geo->DestroyContent((K3D_geometric*)0);
    if (del != 0) {
        if (d->geo) d->geo->vdel(1);
        d->geo = 0;
    }
    if (d->arr) fn_800403C4(lbl_804A807C, d->arr);
    d->arr = 0;
    d->count = 0;
    d->n4 = 0;
    d->n8 = 0;
    memset(d, 0, 0x14);
}

// ---- 0x80280638 ----
K3D_GizmosArray::K3D_GizmosArray() {
    F<unsigned short>(this, 2) = 0;
    F<unsigned short>(this, 0) = 0;
    F<unsigned long>(this, 4) = 0;
    F<unsigned long>(this, 0x22C) = 0;
    memset_generic((char*)this + 0x128, -1, 0x100);
    F<unsigned long>(this, 0x230) = 0;
    F<unsigned char>(this, 0x234) = 0;
    F<unsigned long>(this, 0x228) = 0;
}

// ---- 0x80280694 ----
K3D_GizmosArray::~K3D_GizmosArray() {
    for (unsigned char k = 0; k < F<unsigned char>(this, 0x234); k++) {
        K3D_VisualInstance* vi = (K3D_VisualInstance*)F<void*>(F<void*>(this, 0x230), k * 4);
        if (vi) F<unsigned long>(vi, 0xF0) = 0;
    }
    if (F<void*>(this, 0x230)) fn_800403C4(lbl_804A807C, F<void*>(this, 0x230));
    if (F<void*>(this, 0x22C)) fn_800403C4(lbl_804A807C, F<void*>(this, 0x22C));
    if (F<void*>(this, 0x228)) fn_800403C4(lbl_804A807C, F<void*>(this, 0x228));
}

// ---- 0x8028076C ----
// NONMATCHING: 95% register allocation of the scan loop; logic verified
void K3D_GizmosArray::LinkClientInstance(K3D_VisualInstance* vi) {
    if (F<void*>(vi, 0xF0) == (void*)this) return;
    F<void*>(vi, 0xF0) = (void*)this;
    unsigned long n = F<unsigned char>(this, 0x234);
    unsigned long used = 0;
    for (unsigned long k = 0; k < n; k++) {
        void** arr = (void**)F<void*>(this, 0x230);
        if (arr[k] == 0) {
            arr[k] = vi;
            break;
        }
        used++;
    }
    if (used < n) return;
    unsigned char c = F<unsigned char>(this, 0x234);
    F<unsigned char>(this, 0x234) = (unsigned char)(c + 1);
    void** arr = (void**)fn_800404E8(lbl_804A807C, F<void*>(this, 0x230), (unsigned char)(c + 1) * 4);
    F<void*>(this, 0x230) = arr;
    arr[used] = vi;
}

// ---- 0x8028081C ----
void K3D_GizmosArray::UnlinkClientInstance(K3D_VisualInstance* vi) {
    for (unsigned long i = 0; i < F<unsigned char>(this, 0x234); i++) {
        void** arr = (void**)F<void*>(this, 0x230);
        if (arr[i] == (void*)vi) arr[i] = 0;
    }
    F<void*>(vi, 0xF0) = 0;
}

// ---- 0x80280860 ----
void K3D_GizmosArray::SetGizmosNumber(unsigned long n) {
    if (F<unsigned long>(this, 4) < n) {
        F<void*>(this, 0x22C) = fn_800404E8(lbl_804A807C, F<void*>(this, 0x22C), n << 6);
    }
    F<unsigned long>(this, 4) = n;
}

// ---- 0x802808B4 ----
void K3D_GizmosArray::ResetIndex() {
    memset_generic((char*)this + 0x128, -1, 0x100);
}

// ---- 0x802808C4 ----
// NONMATCHING: 98% zero-store scheduling (f0 vs f1); logic verified
bool K3D_GizmosArray::b_CopyGizmos2Matrix44(unsigned char idx, MTH_tt_Matrix44* dst) {
    unsigned char slot = F<unsigned char>(this, 0x128 + idx);
    if (slot == 0xFF) return false;
    unsigned long off = (unsigned long)slot << 6;
    fn_80036CC0(dst, (char*)F<void*>(this, 0x22C) + off);
    char* m = (char*)F<void*>(this, 0x22C) + off;
    float zero = lbl_8054F060;
    MTH_M_VecCopy((MTH_tt_Vector3*)((char*)dst + 0x30), (const MTH_tt_Vector3*)(m + 0x30));
    F<float>(dst, 0x3C) = zero;
    return true;
}

// ---- 0x8028094C ----
// NONMATCHING: 87% register allocation and scheduling of the 4x4 product; logic verified
void K3D_GizmosArray::Compute(unsigned short flags) {
    long f = (unsigned short)flags;
    long cur = F<unsigned short>(this, 2);
    if (f == (f & cur)) return;
    long r = f;
    if (f & 1) r = (unsigned short)(flags | 2);
    if ((r & 2) && !(cur & 2)) {
        MTH_TrMatrixInvert__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix((MTH_tt_TrMatrix*)((char*)this + 0x98),
                                                                   (const MTH_tt_TrMatrix*)((char*)this + 8));
        F<unsigned short>(this, 2) = (unsigned short)(F<unsigned short>(this, 2) | 2);
    }
    if ((r & 1) && !(F<unsigned short>(this, 2) & 1)) {
        float zero = lbl_8054F060;
        float one = lbl_8054F078;
        // this 3x3 at +0x98 (rows +0x98/+0xA8/+0xB8, stride 0x10), translation at +0x118..+0x120
        for (unsigned long i = 0; i < F<unsigned long>(this, 4); i++) {
            float* M = (float*)((char*)F<void*>(this, 0x22C) + i * 0x40);
            float s[4][4];
            // translation row: out[j] = tv[j] + sum_k T[k][j] * M[3][k]
            float t;
            t = F<float>(this, 0xA8) * M[13];
            t = F<float>(this, 0x98) * M[12] + t;
            t = F<float>(this, 0xB8) * M[14] + t;
            s[3][0] = F<float>(this, 0x118) + t;
            t = F<float>(this, 0xAC) * M[13];
            t = F<float>(this, 0x9C) * M[12] + t;
            t = F<float>(this, 0xBC) * M[14] + t;
            s[3][1] = F<float>(this, 0x11C) + t;
            t = F<float>(this, 0xB0) * M[13];
            t = F<float>(this, 0xA0) * M[12] + t;
            t = F<float>(this, 0xC0) * M[14] + t;
            s[3][2] = F<float>(this, 0x120) + t;
            s[3][3] = one;
            // rows 0..2: M[row][0..2] * this 3x3, last column 0
            float a00 = M[1] * F<float>(this, 0xA8);
            a00 = M[0] * F<float>(this, 0x98) + a00;
            a00 = M[2] * F<float>(this, 0xB8) + a00;
            s[0][0] = a00;
            float a01 = M[1] * F<float>(this, 0xAC);
            a01 = M[0] * F<float>(this, 0x9C) + a01;
            a01 = M[2] * F<float>(this, 0xBC) + a01;
            s[0][1] = a01;
            float a02 = M[1] * F<float>(this, 0xB0);
            a02 = M[0] * F<float>(this, 0xA0) + a02;
            a02 = M[2] * F<float>(this, 0xC0) + a02;
            s[0][2] = a02;
            s[0][3] = zero;
            float a10 = M[5] * F<float>(this, 0xA8);
            a10 = M[4] * F<float>(this, 0x98) + a10;
            a10 = M[6] * F<float>(this, 0xB8) + a10;
            s[1][0] = a10;
            float a11 = M[5] * F<float>(this, 0xAC);
            a11 = M[4] * F<float>(this, 0x9C) + a11;
            a11 = M[6] * F<float>(this, 0xBC) + a11;
            s[1][1] = a11;
            float a12 = M[5] * F<float>(this, 0xB0);
            a12 = M[4] * F<float>(this, 0xA0) + a12;
            a12 = M[6] * F<float>(this, 0xC0) + a12;
            s[1][2] = a12;
            s[1][3] = zero;
            float a20 = M[9] * F<float>(this, 0xA8);
            a20 = M[8] * F<float>(this, 0x98) + a20;
            a20 = M[10] * F<float>(this, 0xB8) + a20;
            s[2][0] = a20;
            float a21 = M[9] * F<float>(this, 0xAC);
            a21 = M[8] * F<float>(this, 0x9C) + a21;
            a21 = M[10] * F<float>(this, 0xBC) + a21;
            s[2][1] = a21;
            float a22 = M[9] * F<float>(this, 0xB0);
            a22 = M[8] * F<float>(this, 0xA0) + a22;
            a22 = M[10] * F<float>(this, 0xC0) + a22;
            s[2][2] = a22;
            s[2][3] = zero;
            fn_80036CC0(M, s);
        }
    }
}


// ---- 0x80280BF8 ----
// NONMATCHING: 73% register allocation (this kept in r30 not r31) and float constant scheduling; logic verified
K3D::K3D() {
    *(void**)this = (void*)lbl_80470F00;
    fn_80025028((char*)this + 4);
    fn_80025028((char*)this + 0x18);
    __ct__15K3D_texturelistFv((char*)this + 0x498);
    __ct__12K3D_HLSLlistFv((char*)this + 0x4D0);
    float zero = lbl_8054F060;
    float half = lbl_8054F0DC;
    float hundred = lbl_8054F258;
    float one = lbl_8054F078;
    float three = lbl_8054F1D8;
    F<unsigned long>(this, 0x580) = 0;
    F<float>(this, 0x584) = zero;
    F<float>(this, 0x588) = hundred;
    F<long>(this, 0x58C) = -1;
    F<float>(this, 0x590) = zero;
    F<float>(this, 0x594) = zero;
    F<float>(this, 0x598) = one;
    F<float>(this, 0x59C) = zero;
    F<float>(this, 0x5A0) = half;
    F<long>(this, 0x5A4) = -0x1F30;
    F<long>(this, 0x5A8) = -0x4F70;
    F<long>(this, 0x5AC) = -0x2F50;
    F<unsigned long>(this, 0x5B0) = 0xFFB0FFFF;
    F<float>(this, 0x5B4) = three;
    F<float>(this, 0x5B8) = half;
    __ct__10K3D_CameraFv((char*)this + 0x5DC);
    __ct__17K3D_RL_PoolOldGenFv((char*)this + 0x8EC);
    char* p = (char*)this + 0x19E80;
    do {
        memset_generic(p + 0x10, 0, 0x20);
        p += 0x138;
    } while (p < (char*)this + 0x1AAB0);
    fn_80285840((char*)this + 0x1AAC8);
    F<void*>(this, 0x1ABB0) = 0;
    F<unsigned long>(this, 0x1ABB4) = 0;
    F<unsigned long>(this, 0x1ABB8) = 0;
    F<unsigned long>(this, 0x450) = 0;
    F<unsigned long>(this, 0xD28) = 1;
    F<unsigned long>(this, 0xD2C) = 1;
    lbl_8054E178 = (K3D_S*)this;
    lbl_8054E188 = (void*)1;
    fn_80025094((char*)this + 4, 4, 0x14, 0);
    fn_80025094((char*)this + 0x18, 4, 0x14, 0);
    F<unsigned char>(this, 0x564) = 0;
    F<unsigned long>(this, 0xFC) = 0;
    F<unsigned long>(this, 0x100) = 0;
    F<unsigned long>(this, 0x19E54) = 0;
    F<unsigned long>(this, 0x19E58) = 0;
    void* rec = fn_80007368(lbl_804A807C);
    void* vm = fn_800400DC(lbl_804A807C, 0x2C4, F<unsigned long>(rec, 0x24));
    if (vm) __ct__21K3D_VisibilityManagerFv(vm);
    lbl_8054E090 = vm;
    F<unsigned long>(this, 0x19E74) = 0;
    F<unsigned long>(this, 0x19E64) = 1;
    F<unsigned long>(this, 0x19E60) = 0;
    F<unsigned long>(this, 0x19E68) = 1;
    F<unsigned long>(this, 0xE0) = 0;
    F<unsigned long>(this, 0xE4) = 0;
    F<unsigned long>(this, 0xE8) = 0;
    F<unsigned long>(this, 0xEC) = 0;
    F<unsigned long>(this, 0xF0) = 0;
    F<unsigned long>(this, 0x414) = 0x0C42F5;
    F<unsigned long>(this, 0x41C) = 0;
    F<unsigned long>(this, 0x424) = 0;
    F<unsigned long>(this, 0x420) = 0;
    F<long>(this, 0x46C) = -0x100;
    F<long>(this, 0x474) = -0x100;
    F<long>(this, 0x470) = -0x100;
    F<long>(this, 0x478) = -0x100;
    F<long>(this, 0x468) = -0x100;
    F<unsigned long>(this, 0x484) = 0;
    F<unsigned long>(this, 0x494) = 0;
    F<unsigned long>(this, 0xF8) = 7;
    memset((char*)this + 0xD40, 0, 0x14);
    F<unsigned long>(this, 0x5BC) = 0;
    memset((char*)this + 0x19D54, 0, 0x80);
    lbl_8054E0C8 = 0;
    F<unsigned char>(this, 0x19E48) = 0xFF;
    F<unsigned long>(this, 0x490) = 0;
    F<float>(this, 0x19DD4) = lbl_8054F574;
    F<float>(this, 0xD30) = lbl_8054F258;
    F<unsigned long>(this, 0x19DDC) = 8;
    F<unsigned long>(this, 0x19DD8) = 0;
    F<unsigned long>(this, 0x440) = 0;
    F<unsigned long>(this, 0x444) = 0;
    F<unsigned long>(this, 0x448) = 0;
    F<unsigned long>(this, 0x44C) = 0;
    F<unsigned long>(this, 0x19E40) = 0;
    F<unsigned long>(this, 0x19E50) = 0;
    F<unsigned long>(this, 0x4E0) = 0;
    F<unsigned char>(this, 0x48C) = 0;
    F<unsigned long>(this, 0x8CC) = 0;
    F<unsigned long>(this, 0x8D8) = 0;
    F<unsigned long>(this, 0xD3C) = 0;
    F<unsigned char>(this, 0xBE) = 0;
    F<unsigned long>(this, 0x90) = 0;
    F<unsigned long>(this, 0x94) = 8;
    F<unsigned long>(this, 0xA8) = 0;
    F<unsigned long>(this, 0xAC) = 0;
    F<unsigned long>(this, 0xB0) = 0;
    F<unsigned long>(this, 0xB4) = 0;
    F<unsigned char>(this, 0xBF) = 1;
    F<unsigned char>(this, 0xC0) = 0;
    F<unsigned long>(this, 0x858) = 0;
    F<unsigned long>(this, 0x85C) = 3;
    F<long>(this, 0x864) = -1;
    F<long>(this, 0x868) = -1;
    F<long>(this, 0x86C) = -1;
    F<unsigned long>(this, 0x880) = 0;
    F<unsigned long>(this, 0x884) = 0;
    F<unsigned long>(this, 0x860) = 0;
    F<unsigned long>(this, 0x890) = 0;
    F<unsigned long>(this, 0x430) = 0;
    F<unsigned long>(this, 0x454) = 0;
    F<unsigned long>(this, 0x458) = 0;
    F<unsigned char>(this, 0xD38) = 0;
    F<unsigned long>(this, 0x19E5C) = 0;
    rec = fn_80007368(lbl_804A807C);
    void* pm = fn_800400DC(lbl_804A807C, 0xF0, F<unsigned long>(rec, 0x24));
    if (pm) __ct__23K3D_RenderParamsManagerFv(pm);
    F<void*>(this, 0x1AAC4) = pm;
    F<unsigned long>(this, 0x19E78) = 0;
    F<unsigned long>(this, 0x19E7C) = 0;
    F<unsigned long>(this, 0x1AAB0) = 0;
    lbl_8054E194 = (char*)this + 0x5DC;
    F<unsigned long>(this, 0x1AAB4) = 0;
    F<unsigned long>(this, 0x8B0) = 0;
    F<unsigned long>(this, 0x8AC) = 0;
    F<unsigned long>(this, 0x8A8) = 0;
    F<unsigned long>(this, 0x8A4) = 0;
    F<unsigned long>(this, 0x8A0) = 0;
    F<unsigned long>(this, 0x89C) = 0;
    F<unsigned long>(this, 0x898) = 0;
    F<unsigned long>(this, 0x8E0) = 0;
    F<unsigned long>(this, 0x8E4) = 0;
    memset((char*)this + 0x73C, 0, 0x118);
    F<unsigned long>(this, 0x1ABC0) = 1;
    F<unsigned long>(this, 0x1ABC4) = 0;
    F<unsigned long>(this, 0x19E6C) = 0;
    F<unsigned long>(this, 0x19E70) = 0;
    F<unsigned long>(this, 0x1ABAC) = 0;
    F<unsigned long>(this, 0x8DC) = 0;
    F<unsigned long>(this, 0x1AABC) = 1;
    F<unsigned long>(this, 0x1AAC0) = 0;
    F<unsigned char>(this, 0xBD) = 0;
    F<unsigned char>(this, 0xC1) = 0;
    F<unsigned char>(this, 0xC2) = 0;
    F<unsigned char>(this, 0xBC) = 0;
    for (unsigned long i = 0; i < 8; i++) {
        F<float>(this, 0x70 + i * 4) = lbl_8054F078;
    }
    F<float>(this, 0x1ABC8) = lbl_8054F078;
    F<unsigned char>(this, 0xD24) = 0;
    F<unsigned long>(this, 0x130) = 0;
}

// ---- 0x80281004 ----
template <class T, class U, int N>
class TOOvector {
public:
    T* data;                                     // +0x00
    U count;                                     // +0x04
    U cap;                                       // +0x08
    ~TOOvector();
};

template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    if (cap != 0) {
        if (count != 0) count = 0;
        data = (T*)fn_800404E8(lbl_804A807C, data, 0);
        cap = 0;
    }
    data = 0;
}

// ---- 0x802810A0 ----
K3D::~K3D() {
    lbl_8054E178 = 0;
    typedef TOOvector<K3D_VisualInstance*, unsigned long, 0> VisVec;
    F<VisVec>(this, 0x1ABB0).~VisVec();
    __dt__17K3D_RL_PoolOldGenFv((char*)this + 0x8EC, -1);
    if ((char*)this + 0x5DC) fn_802A2720((char*)this + 0x5DC, 0);
    __dt__15K3D_texturelistFv((char*)this + 0x498, -1);
    fn_80025044((char*)this + 0x18, -1);
    fn_80025044((char*)this + 4, -1);
}

// ---- 0x80281150 ----
void K3D::Render_BeginScene() {
    unsigned long frame = F<unsigned long>(this, 0xD28);
    F<unsigned long>(this, 0x1ABAC) = 0;
    F<unsigned long>(this, 0xD28) = frame + 1;
}

// ---- 0x8028116C ----
void K3D::Render_EndScene() {
    void* p = F<void*>(this, 0x8E0);
    F<unsigned long>(p, 0) = F<unsigned long>(p, 0) + 1;
    F<unsigned long>(p, 0x10) = F<unsigned long>(p, 8);
}

// ---- 0x80281188 ----
extern "C" long fn_80281188(K3D* self) {
    void* rec = fn_80007368(lbl_804A807C);
    F<unsigned long>(rec, 0x24) = 1;
    unsigned long n = F<unsigned long>(rec, 0x20) + 1;
    F<unsigned long>(rec, 0x20) = n;
    F<unsigned long>(rec, n * 4) = 1;

    rec = fn_80007368(lbl_804A807C);
    F<void*>(self, 0x8AC) = fn_800401B0(lbl_804A807C, 60000, 0x20, F<unsigned long>(rec, 0x24));
    rec = fn_80007368(lbl_804A807C);
    F<void*>(self, 0x8B0) = fn_800401B0(lbl_804A807C, 60000, 0x20, F<unsigned long>(rec, 0x24));
    rec = fn_80007368(lbl_804A807C);
    F<void*>(self, 0x8A8) = fn_800401B0(lbl_804A807C, 60000, 0x20, F<unsigned long>(rec, 0x24));

    rec = fn_80007368(lbl_804A807C);
    F<void*>(self, 0x898) = fn_800400DC(lbl_804A807C, 20000, F<unsigned long>(rec, 0x24));
    rec = fn_80007368(lbl_804A807C);
    F<void*>(self, 0x89C) = fn_800400DC(lbl_804A807C, 20000, F<unsigned long>(rec, 0x24));
    F<void*>(self, 0x8A0) = F<void*>(self, 0x8A8);
    F<void*>(self, 0x8A4) = F<void*>(self, 0x8AC);

    rec = fn_80007368(lbl_804A807C);
    void* p = fn_800400DC(lbl_804A807C, 0x14, F<unsigned long>(rec, 0x24));
    if (p) {
        F<unsigned long>(p, 0) = 0;
        F<unsigned long>(p, 4) = 0;
        F<unsigned long>(p, 8) = 0;
        F<unsigned long>(p, 0xC) = 0x20;
        F<unsigned long>(p, 0x10) = 0x10;
    }
    lbl_8054DE48 = p;

    rec = fn_80007368(lbl_804A807C);
    p = fn_800400DC(lbl_804A807C, 0x14, F<unsigned long>(rec, 0x24));
    if (p) {
        F<unsigned long>(p, 0) = 0;
        F<unsigned long>(p, 4) = 0;
        F<unsigned long>(p, 8) = 0;
        F<unsigned long>(p, 0xC) = 0x20;
        F<unsigned long>(p, 0x10) = 0x10;
    }
    lbl_8054DF60 = p;

    rec = fn_80007368(lbl_804A807C);
    p = fn_800400DC(lbl_804A807C, 0x14, F<unsigned long>(rec, 0x24));
    if (p) {
        F<unsigned long>(p, 0) = 0;
        F<unsigned long>(p, 4) = 0;
        F<unsigned long>(p, 8) = 0;
        F<unsigned long>(p, 0xC) = 0x20;
        F<unsigned long>(p, 0x10) = 0x10;
    }
    lbl_8054DE44 = p;
    rec = fn_80007368(lbl_804A807C);
    p = fn_800400DC(lbl_804A807C, 0x14, F<unsigned long>(rec, 0x24));
    if (p) {
        F<unsigned long>(p, 0) = 0;
        F<unsigned long>(p, 4) = 0;
        F<unsigned long>(p, 8) = 0;
        F<unsigned long>(p, 0xC) = 0x20;
        F<unsigned long>(p, 0x10) = 0x10;
    }
    lbl_8054E0F0 = p;

    ABGR_Init__Fv();
    Init__15K3D_texturelistFv((char*)self + 0x498);
    Init__12K3D_HLSLlistFv((char*)self + 0x4D0);
    fn_8026EFFC();

    rec = fn_80007368(lbl_804A807C);
    void* a = fn_800400DC(lbl_804A807C, 4, F<unsigned long>(rec, 0x24));
    long r0 = (long)a;
    if (a) r0 = fn_80282F9C();
    F<long>(self, 0x19E60) = r0;
    fn_80281728(self);
    LIG_SetNoLight__5K3D_SFv(lbl_8054E178);

    if (F<void*>(self, 0x8E0) == 0) {
        rec = fn_80007368(lbl_804A807C);
        void* al = fn_800400DC(lbl_804A807C, 0x20, F<unsigned long>(rec, 0x24));
        if (al) fn_80276E80(al);
        F<void*>(self, 0x8E0) = al;
    }
    if (F<void*>(self, 0x8E4) == 0) {
        rec = fn_80007368(lbl_804A807C);
        void* al = fn_800400DC(lbl_804A807C, 0x34, F<unsigned long>(rec, 0x24));
        if (al) {
            F<unsigned long>(al, 0x00) = 0;
            F<unsigned long>(al, 0x04) = 0;
            F<unsigned long>(al, 0x08) = 0;
            F<unsigned long>(al, 0x0C) = 0;
            F<unsigned long>(al, 0x10) = 0;
            F<unsigned long>(al, 0x14) = 0;
            F<unsigned long>(al, 0x18) = 0;
            F<unsigned long>(al, 0x1C) = 0;
            F<unsigned long>(al, 0x20) = 0;
            F<unsigned char>(al, 0x24) = 0;
            F<unsigned long>(al, 0x28) = 0;
            F<unsigned long>(al, 0x2C) = 0;
            F<unsigned long>(al, 0x30) = 0;
        }
        F<void*>(self, 0x8E4) = al;
    }
    GOM::RegisterAll();

    rec = fn_80007368(lbl_804A807C);
    unsigned long c = F<unsigned long>(rec, 0x20);
    if (c == 0) {
        F<unsigned long>(rec, 0x24) = 0;
        F<long>(rec, 0x20) = -1;
    } else {
        F<unsigned long>(rec, 0x20) = c - 1;
        F<unsigned long>(rec, 0x24) = F<unsigned long>(rec, (c - 1) * 4);
    }
    return 1;
}

// ---- 0x80281514 ----
extern "C" void* fn_80281514(void* p, short flag) {
    if (p) {
        fn_800F8AC8(p, 0);
        F<void*>(p, 0) = 0;
        if (flag > 0) fn_800403C4(lbl_804A807C, p);
    }
    return p;
}

// ---- 0x80281578 ----
extern "C" void* fn_80281578(void* p, short flag) {
    if (p) {
        fn_80168958(p, 0);
        F<void*>(p, 0) = 0;
        if (flag > 0) fn_800403C4(lbl_804A807C, p);
    }
    return p;
}

// ---- 0x802815DC ----
extern "C" void* fn_802815DC(void* p, short flag) {
    if (p) {
        fn_800FA4C4(p, 0);
        F<void*>(p, 0) = 0;
        if (flag > 0) fn_800403C4(lbl_804A807C, p);
    }
    return p;
}

// ---- 0x80281640 ----
extern "C" void* fn_80281640(void* p, short flag) {
    if (p) {
        fn_802816A4(p, 0);
        F<void*>(p, 0) = 0;
        if (flag > 0) fn_800403C4(lbl_804A807C, p);
    }
    return p;
}

// ---- 0x802816A4 ----
extern "C" long fn_802816A4(void* self, unsigned long n) {
    if (n != F<unsigned long>(self, 8)) {
        if (F<unsigned long>(self, 4) > n) F<unsigned long>(self, 4) = n;
        void* np = fn_80040610(lbl_804A807C, F<void*>(self, 0), n * 4, 0x10);
        if (n != 0 && np == 0) return 0;
        F<void*>(self, 0) = np;
        F<unsigned long>(self, 8) = n;
    }
    return 1;
}
