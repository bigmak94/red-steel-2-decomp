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
extern "C" void* __ct__13K3D_geometricFv(void* self);
extern "C" void* __ct__21K3D_VisibilityManagerFv(void* self);
extern "C" void* __ct__23K3D_RenderParamsManagerFv(void* self);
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
extern "C" void* fn_80282F9C(void* self);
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
    static void DestroyContent(K3D_geometric* g);
};

class K3D_S {
public:
    void LIG_SetNoLight();
};

class GOM {
public:
    static void RegisterAll();
};

// K3D member sub-objects (only what the constructor initialises; the rest is padding).
struct K3D_DynArray {                            // 0x14 bytes, ctor fn_80025028, Init fn_80025094
    K3D_DynArray() { fn_80025028(this); }
    char pad[0x14];
};
class K3D_texturelist { public: K3D_texturelist(); char pad[0x38]; };
class K3D_HLSLlist { public: K3D_HLSLlist(); char pad[0x10]; };
class K3D_Camera { public: K3D_Camera(); char pad[0x310]; };
class K3D_RL_PoolOldGen { public: K3D_RL_PoolOldGen(); char pad[0x10]; };
struct K3D_ShadowSlot {                          // 0x138 bytes, 10 of them at +0x19E80
    K3D_ShadowSlot() { memset_generic(m10, 0, 0x20); }
    char pad0[0x10]; char m10[0x20]; char pad30[0x108];
};
struct K3D_Sub1AAC8 { K3D_Sub1AAC8() { fn_80285840(this); } char pad[0xE8]; };
struct K3D_VBase {                               // stores the vtable before the members are built
    K3D_VBase() { vt = (void*)lbl_80470F00; }
    void* vt;
};

class K3D : public K3D_VBase {
public:
    K3D_DynArray m4;                             // +0x004
    K3D_DynArray m18;                            // +0x018
    char pad2C[0x70 - 0x2C];
    float m70[8];                                // +0x070
    char pad90[0x498 - 0x90];
    K3D_texturelist texlist;                     // +0x498
    K3D_HLSLlist hlsl;                           // +0x4D0
    char pad4E0[0x580 - 0x4E0];
    unsigned long f580; float f584; float f588; long f58C; float f590; float f594; float f598; float f59C;
    float f5A0; long f5A4; long f5A8; long f5AC; unsigned long f5B0; float f5B4; float f5B8;   // +0x580..
    char pad5BC[0x5DC - 0x5BC];
    K3D_Camera camera;                           // +0x5DC
    K3D_RL_PoolOldGen pool;                      // +0x8EC
    char pad8FC[0x19E80 - 0x8FC];
    K3D_ShadowSlot slots[10];                    // +0x19E80
    char pad1AAB0[0x1AAC8 - 0x1AAB0];
    K3D_Sub1AAC8 sub1AAC8;                       // +0x1AAC8
    void* visData; unsigned long visCount; unsigned long visCap;   // +0x1ABB0 TOOvector<K3D_VisualInstance*,Ul,0>
    char pad1ABBC[0x1ABCC - 0x1ABBC];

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
void K3D::DO_NeedGeom(K3D_tt_DumObj_* d, unsigned long a, unsigned long b, unsigned long c) {
    if (d->geo == 0) {
        void* p = fn_8001CBD8(lbl_804A807C, 0xBC);
        if (p) p = __ct__13K3D_geometricFv(p);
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
        void* t = fn_800404E8(lbl_804A807C, F<void*>(F<void*>(g, 0x48), 0xC), b * 4);
        F<void*>(F<void*>(g, 0x48), 0xC) = t;
        d->n4 = b;
    }
    if (d->n8 < c) {
        F<void*>(g, 0x50) = fn_800404E8(lbl_804A807C, F<void*>(g, 0x50), c * 8);
        d->n8 = c;
    }
}

// ---- 0x80280440 ----
void K3D::DO_NeedElem(K3D_tt_DumObj_* d, unsigned long idx, unsigned long n) {
    if (idx < d->count) {
        K3D_geometric* g = d->geo;
        if (d->arr[idx] < n) {
            void* p = fn_800404E8(lbl_804A807C, F<void*>((char*)F<void*>(g, 0x60) + idx * 0x18, 8), n * 12);
            F<void*>((char*)F<void*>(g, 0x60) + idx * 0x18, 8) = p;
            d->arr[idx] = n;
        }
    }
}

// ---- 0x802804C4 ----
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
    K3D_geometric::DestroyContent(d->geo);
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
void K3D_GizmosArray::LinkClientInstance(K3D_VisualInstance* vi) {
    if (F<void*>(vi, 0xF0) == (void*)this) return;
    F<void*>(vi, 0xF0) = (void*)this;
    unsigned long n = F<unsigned char>(this, 0x234);
    unsigned long used = 0;
    for (unsigned long k = 0; k < n; k++) {
        void** arr = (void**)F<void*>(this, 0x230);
        if (arr[k] == 0) {
            arr[k] = vi;
            return;
        }
        used++;
    }
    if (used < n) return;
    F<unsigned char>(this, 0x234)++;
    void** arr = (void**)fn_800404E8(lbl_804A807C, F<void*>(this, 0x230), F<unsigned char>(this, 0x234) * 4);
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
bool K3D_GizmosArray::b_CopyGizmos2Matrix44(unsigned char idx, MTH_tt_Matrix44* dst) {
    unsigned char slot = ((unsigned char*)this + 0x128)[idx];
    if (slot == 0xFF) return false;
    unsigned long off = (unsigned long)slot << 6;
    fn_80036CC0(dst, (char*)F<void*>(this, 0x22C) + off);
    register char* m = (char*)F<void*>(this, 0x22C) + off;
    register MTH_tt_Matrix44* d = dst;
    register float t;
    asm {
        psq_l t, 0x30(m), 0, 0
        psq_st t, 0x30(d), 0, 0
        psq_l t, 0x38(m), 1, 0
        psq_st t, 0x38(d), 1, 0
    }
    F<float>(dst, 0x3C) = 0.0f;
    return true;
}

// ---- 0x8028094C ----
void K3D_GizmosArray::Compute(unsigned short flags) {
    unsigned short cur = F<unsigned short>(this, 2);
    if ((flags & cur) == flags) return;
    if (flags & 1) flags |= 2;
    if ((flags & 2) && !(cur & 2)) {
        MTH_TrMatrixInvert__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix((MTH_tt_TrMatrix*)((char*)this + 0x98),
                                                                   (const MTH_tt_TrMatrix*)((char*)this + 8));
        F<unsigned short>(this, 2) = (unsigned short)(F<unsigned short>(this, 2) | 2);
    }
    if ((flags & 1) && !(F<unsigned short>(this, 2) & 1)) {
        float* T = (float*)((char*)this + 0x98);
        unsigned long off, i;
        for (i = 0, off = 0; i < F<unsigned long>(this, 4); i++, off += 0x40) {
            float* M = (float*)((char*)F<void*>(this, 0x22C) + off);
            float s[4][4];
            s[3][0] = T[32] + (T[0] * M[12] + T[4] * M[13] + T[8] * M[14]);
            s[3][1] = T[33] + (T[1] * M[12] + T[5] * M[13] + T[9] * M[14]);
            s[3][2] = T[34] + (T[2] * M[12] + T[6] * M[13] + T[10] * M[14]);
            s[0][0] = M[0] * T[0] + M[1] * T[4] + M[2] * T[8];
            s[0][1] = M[0] * T[1] + M[1] * T[5] + M[2] * T[9];
            s[0][2] = M[0] * T[2] + M[1] * T[6] + M[2] * T[10];
            s[1][0] = M[4] * T[0] + M[5] * T[4] + M[6] * T[8];
            s[1][1] = M[4] * T[1] + M[5] * T[5] + M[6] * T[9];
            s[1][2] = M[4] * T[2] + M[5] * T[6] + M[6] * T[10];
            s[2][0] = M[8] * T[0] + M[9] * T[4] + M[10] * T[8];
            s[2][1] = M[8] * T[1] + M[9] * T[5] + M[10] * T[9];
            s[2][2] = M[8] * T[2] + M[9] * T[6] + M[10] * T[10];
            s[0][3] = 0.0f;
            s[1][3] = 0.0f;
            s[2][3] = 0.0f;
            s[3][3] = 1.0f;
            fn_80036CC0(M, s);
        }
    }
}


// ---- 0x80280BF8 ----
// NONMATCHING: 96% the +0x19E7C zero store is an indexed stwx in the target (offset built from the zero register) and the
// 8-float loop counter gets its own register; every store, call and order verified against the asm.
// Members with constructors are real sub-objects so their addresses are not CSE'd with the body's uses.
K3D::K3D()
    : f580(0), f584(0.0f), f588(100.0f), f58C(-1), f590(0.0f), f594(0.0f), f598(1.0f), f59C(0.0f), f5A0(0.5f),
      f5A4(-0x1F30), f5A8(-0x4F70), f5AC(-0x2F50), f5B0(0xFFB0FFFF), f5B4(3.0f), f5B8(0.5f),
      visData(0), visCount(0), visCap(0) {
    lbl_8054E178 = (K3D_S*)this;
    F<unsigned long>(this, 0x450) = 0;
    F<unsigned long>(this, 0xD28) = 1;
    F<unsigned long>(this, 0xD2C) = 1;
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
    if (vm) vm = __ct__21K3D_VisibilityManagerFv(vm);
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
    F<unsigned long>(this, 0x46C) = 0xFF00;
    F<unsigned long>(this, 0x474) = 0xFF00;
    F<unsigned long>(this, 0x470) = 0xFF00;
    F<unsigned long>(this, 0x478) = 0xFF00;
    F<long>(this, 0x468) = -0x100;
    F<unsigned long>(this, 0x484) = 0;
    F<unsigned long>(this, 0x494) = 0;
    F<unsigned long>(this, 0xF8) = 7;
    memset((char*)this + 0xD40, 0, 0x14);
    F<unsigned long>(this, 0x5BC) = 0;
    lbl_8054E0C8 = 0;
    memset((char*)this + 0x19D54, 0, 0x80);
    F<unsigned char>(this, 0x19E48) = 0xFF;
    F<unsigned long>(this, 0x490) = 0;
    F<float>(this, 0x19DD4) = 100000.0f;
    F<float>(this, 0xD30) = 100.0f;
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
    if (pm) pm = __ct__23K3D_RenderParamsManagerFv(pm);
    F<void*>(this, 0x1AAC4) = pm;
    F<unsigned long>(this, 0x19E78) = 0;
    F<unsigned long>(this, 0x19E7C) = 0;
    F<unsigned long>(this, 0x1AAB0) = 0;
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
    lbl_8054E194 = (char*)this + 0x5DC;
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
        m70[i] = 1.0f;
    }
    F<float>(this, 0x1ABC8) = 1.0f;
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
    void* r0 = a;
    if (a) r0 = fn_80282F9C(a);
    F<void*>(self, 0x19E60) = r0;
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
