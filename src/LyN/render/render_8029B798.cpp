// K3D render-param manager (K3D_RenderParamsManager) with the TOOvector<K3D_tt_RenderParams*> it owns, and the
// K3D_PARticule_Elem particle emitter (buffers, params, VB locks, render) at 0x8029B798-0x8029CA7C. Packet D0118.
// Layout notes: manager = K3D_tt_RenderParams cur (0x00-0xE1) + TOOvector at +0xE4 {data, count, maxSize}.
// PARticule elem: +0x00 VB ptr, +0x04 VB object (vf +0x10 release), +0x08 heap buffer, +0x0C mesh word,
// +0x10 texture, +0x1C float 0.5, +0x20 material, +0x24 state byte, +0x26 u16 (0xFFFF), +0x28 flags, +0x2C params,
// +0x38 heap buffer, +0x54 vertex count, +0x58 / +0x5C / +0x60 / +0x64 counts, +0x74 mode flag, +0x108 matrix.
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

#define U32(p, off) (*(unsigned long*)((char*)(p) + (off)))
#define U16(p, off) (*(unsigned short*)((char*)(p) + (off)))
#define U8(p, off)  (*(unsigned char*)((char*)(p) + (off)))
#define PTR(p, off) (*(char**)((char*)(p) + (off)))

struct K3D_tt_RenderParams {                 // 0xE2 bytes used (layout as in ViD_8006FAE4.cpp)
    unsigned char b0, b1, b2, b3;            // +0x00
    unsigned long bgColor;                   // +0x04
    unsigned long ambient;                   // +0x08
    unsigned long ambient2;                  // +0x0C
    unsigned long color10;                   // +0x10
    unsigned long culling[9];                // +0x14 K3D_tt_CullingParams
    unsigned long fog[15];                   // +0x38 K3D_tt_Fog_
    unsigned long glow[4];                   // +0x74 K3D_tt_WiiGlow
    unsigned long cartoon[14];               // +0x84 K3D_tt_CartoonParams
    unsigned long wii[1];                    // +0xBC K3D_tt_WiiParams
    float layerAlpha[8];                     // +0xC0
    unsigned char bE0, bE1;                  // +0xE0
};

struct K3D_VisualInstance;
struct K3D_material;
struct K3D_renderer;
struct K3D_texture;
struct MTH_tt_TrMatrix;

extern char lbl_804A807C[0x480];             // K3D heap manager
extern char* lbl_8054E178;                   // K3D root (char view, offsets from the asm)
extern char lbl_804C1A18[0xF8];              // static object used by PARticule Render
extern float lbl_8054F060;                   // 0.0f
extern float lbl_8054F0DC;                   // 0.5f

#define ROOT_PTR(off) (*(char**)(lbl_8054E178 + (off)))
#define ROOT_U32(off) (*(unsigned long*)(lbl_8054E178 + (off)))

class K3D_S {
public:
    void SetWorldMatrix(const MTH_tt_TrMatrix* m);
};

extern "C" void fn_80285840(void* self);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_8027DA78(void* list, void* tex);
extern "C" void fn_8027D944(void* list, unsigned long n, void* tex);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void fn_80275464(void* vbm, void* vb);
extern "C" void* fn_80276FD4(void* vbm, unsigned long size);
extern "C" void* CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(void* vbm, unsigned long size, unsigned long flag);
extern "C" void fn_802762D4(void* p);
extern "C" void* fn_80275D18(void* mem, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_802768A4(void* vb, unsigned long a, unsigned long size, unsigned long mode, long c, unsigned long d);
extern "C" void fn_8003A7FC(void* dst, const void* src);
extern "C" void fn_8029B41C(char* root, unsigned long i);
extern "C" void __ct__25K3D_material_SimpleSpriteFv(void* p);
extern "C" int bAreFrameAndLODValid__28K3D_VertexBufferManager_BaseFP16K3D_VertexBufferUl(void* vbm, void* vb, unsigned long a);
extern "C" int LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(void* vbm, unsigned long off, unsigned long a, void* vb, void* d, unsigned char lock);
extern "C" void fn_80245AD0(void* vbm, void* vb, void* d, unsigned long mode);
extern "C" void* fn_8022AAD8(void* mat, unsigned long idx, unsigned long n, void* vi);

// ----------------------------------------------------------------------------------------------------------------
// TOOvector<K3D_tt_RenderParams*, unsigned long, 0>: {data, count, maxSize}
template <class T, class U, int N>
struct TOOvector {
    T* data;                      // +0
    unsigned long count;          // +4
    unsigned long maxSize;        // +8
    ~TOOvector();
    int SetMaxSize(U n);
};

inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // K3D heap free (delete flag in dtors)

template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != maxSize) {
        if (count > n) count = n;
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) return 0;
        data = p;
        maxSize = n;
    }
    return 1;
}

class K3D_RenderParamsManager {
public:
    K3D_RenderParamsManager();
    ~K3D_RenderParamsManager();
    void Reset();
    void Init();
    K3D_tt_RenderParams* pt_Get(unsigned long i);
    void SetCurrentRenderParam(K3D_tt_RenderParams* p);
    K3D_tt_RenderParams cur;                                  // +0x00 (copied from the params)
    TOOvector<K3D_tt_RenderParams*, unsigned long, 0> vec;    // +0xE4
};

K3D_RenderParamsManager::K3D_RenderParamsManager() {
    fn_80285840(this);
    vec.data = 0;
    vec.count = 0;
    vec.maxSize = 0;
    Init();
}

K3D_RenderParamsManager::~K3D_RenderParamsManager() {
    vec.SetMaxSize(0);
    vec.data = 0;
}

extern "C" void fn_8029B944(TOOvector<K3D_tt_RenderParams*, unsigned long, 0>* v, unsigned long n);

void K3D_RenderParamsManager::Reset() {
    fn_8029B944(&vec, 0);
}

// SetSize: grow the capacity if needed, then set the count
extern "C" void fn_8029B944(TOOvector<K3D_tt_RenderParams*, unsigned long, 0>* v, unsigned long n) {
    if (n > v->maxSize) v->SetMaxSize(n);
    v->count = n;
}

// Append a params pointer (grows the vector by 3/2 + 4, clamped to [4, 2*max])
extern "C" void fn_8029B984(K3D_RenderParamsManager* self, K3D_tt_RenderParams* p) {
    int ok;
    if (self->vec.data == 0 || self->vec.count == self->vec.maxSize) {
        unsigned long n = (self->vec.maxSize * 3) >> 1;
        n = n + 4;
        if (n > self->vec.maxSize * 2) n = self->vec.maxSize * 2;
        if (n < 4) n = 4;
        ok = self->vec.SetMaxSize(n);
    } else {
        ok = 1;
    }
    if (ok) {
        self->vec.data[self->vec.count] = p;
        fn_8029B944(&self->vec, self->vec.count + 1);
    }
}

K3D_tt_RenderParams* K3D_RenderParamsManager::pt_Get(unsigned long i) {
    if (i < vec.count) return vec.data[i];
    return 0;
}

// Compiler-generated copy of K3D_tt_RenderParams: scalar members one by one, every sub-block as a block copy.
template <int N> struct RP_Words { unsigned long w[N]; };
#define RP_BLOCK(d, s, m, N) (*(RP_Words<N>*)&(d)->m = *(const RP_Words<N>*)&(s)->m)

void K3D_RenderParamsManager::SetCurrentRenderParam(K3D_tt_RenderParams* p) {
    cur.b0 = p->b0;
    cur.b1 = p->b1;
    cur.b2 = p->b2;
    cur.b3 = p->b3;
    cur.bgColor = p->bgColor;
    cur.ambient = p->ambient;
    cur.ambient2 = p->ambient2;
    cur.color10 = p->color10;
    RP_BLOCK(&cur, p, culling, 9);
    RP_BLOCK(&cur, p, fog, 15);
    RP_BLOCK(&cur, p, glow, 4);
    RP_BLOCK(&cur, p, cartoon, 14);
    RP_BLOCK(&cur, p, wii, 1);
    RP_BLOCK(&cur, p, layerAlpha, 8);
    cur.bE0 = p->bE0;
    cur.bE1 = p->bE1;
}

void K3D_RenderParamsManager::Init() {
    vec.SetMaxSize(16);
    memset(vec.data, 0, vec.count * 4);
}

// ----------------------------------------------------------------------------------------------------------------
// K3D_PARticule_Elem

struct K3D_VertexBuffer_S {
    char p0[0x1C];
    unsigned long w1C;
};

struct K3D_VBObj {                       // object whose vtable (at +4 in the elem's VB object) has the release slots
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(unsigned long del);
    virtual void vf3();
    virtual void vf4(unsigned long del);
};

struct PAR_p_VBdata { unsigned char* p0; unsigned char* p4; unsigned char* p8; unsigned char* pC; };
struct PAR_p_VBdataBLD { unsigned char* p0; unsigned char* p4; unsigned char* p8; unsigned char* pC; unsigned char* p10; };

class K3D_PARticule_Elem {
public:
    ~K3D_PARticule_Elem();
    int DestroyBuffers();
    void Reinit();
    void SetParams();
    int CreateBuffers();
    void SetTexture(K3D_texture* t);
    void Render(K3D_VisualInstance* vi);
    void DrawElements(K3D_VisualInstance* vi, K3D_material* mat, K3D_renderer* rnd);
    int LockVertexBuffer(K3D_VertexBuffer_S* vb, PAR_p_VBdata* d);
    int LockVertexBufferBLD(K3D_VertexBuffer_S* vb, PAR_p_VBdataBLD* d);
    int SetPARticuleGeometry(K3D_VisualInstance* vi);
    K3D_VertexBuffer_S* buf0;            // +0x00
    K3D_VBObj* vb4;                      // +0x04
    void* buf8;                          // +0x08
    unsigned long w0C;                   // +0x0C
    void* tex10;                         // +0x10
    long w14;                            // +0x14
    unsigned long w18;                   // +0x18
    float f1C;                           // +0x1C
    void* mat20;                         // +0x20 K3D_material_SimpleSprite
    unsigned char state24;               // +0x24
    unsigned char p25;
    unsigned short u26;                  // +0x26
    unsigned long flags28;               // +0x28
    char* params2C;                      // +0x2C
    unsigned long w30;                   // +0x30
    unsigned long w34;                   // +0x34
    void* buf38;                         // +0x38
    float f3C;                           // +0x3C
    float f40;                           // +0x40
    unsigned long w44;                   // +0x44
    float f48;                           // +0x48
    unsigned long w4C;                   // +0x4C
    float f50;                           // +0x50
    unsigned long w54;                   // +0x54
    unsigned long w58;                   // +0x58
    unsigned long w5C;                   // +0x5C
    unsigned long w60;                   // +0x60
    unsigned long w64;                   // +0x64
    unsigned long w68;                   // +0x68
    float f6C;                           // +0x6C
    unsigned long w70;                   // +0x70
    unsigned long w74;                   // +0x74
    char p78[0x108 - 0x78];
    char m108[0x198 - 0x108];            // 0x108 matrix (SetWorldMatrix)
    char pV198[0x1C8 - 0x198];
    char pV1C8[0x1D4 - 0x1C8];
    char pV1D4[0x1E0 - 0x1D4];
};

// fn_8029BBB8: K3D_PARticule_Elem constructor body (R4: K3D_PARticule_Elem::K3D_PARticule_Elem())
// NONMATCHING: 92% float constant load order
extern "C" void fn_8029BBB8(K3D_PARticule_Elem* p) {
    float zero = lbl_8054F060;
    float half = lbl_8054F0DC;
    p->buf0 = 0;
    p->vb4 = 0;
    p->buf8 = 0;
    p->w30 = 0;
    p->w34 = 0;
    p->buf38 = 0;
    p->state24 = 2;
    p->f3C = zero;
    p->f40 = zero;
    p->w44 = 0;
    p->w0C = 0;
    p->w4C = 1;
    p->flags28 = 0;
    p->mat20 = 0;
    p->tex10 = 0;
    p->w14 = 1;
    p->w18 = 0;
    p->f1C = half;
    p->f6C = zero;
    p->w70 = (unsigned long)-1;
    p->f50 = zero;
}

extern "C" void fn_8029BD30(K3D_PARticule_Elem* self);

// deleting destructor: release the content, then the heap block when the delete flag is set
K3D_PARticule_Elem::~K3D_PARticule_Elem() {
    fn_8029BD30(this);
}

// Release the GPU buffers (VB, heap buffer). Returns 1.
// NONMATCHING: 96% VB pointer reload order around the virtual release
int K3D_PARticule_Elem::DestroyBuffers() {
    if (vb4 != 0) {
        ((void (*)(void*, unsigned long))((*(void***)vb4)[2]))(vb4, 1);
        vb4 = 0;
    }
    if (buf0 != 0) {
        unsigned char st = (unsigned char)((state24 + 0xFF) & 0xFF);
        if (st <= 1) fn_80275464(ROOT_PTR(0x8E0), buf0);
        buf0 = 0;
    }
    if (buf8 != 0) {
        fn_800403C4(lbl_804A807C, buf8);
        buf8 = 0;
    }
    return 1;
}

// Full release: sorting state, heap buffer, material, texture.
extern "C" void fn_8029C2A4(K3D_PARticule_Elem* self);

// NONMATCHING: 99.8% register allocation of the material release
extern "C" void fn_8029BD30(K3D_PARticule_Elem* self) {
    fn_8029C2A4(self);
    self->DestroyBuffers();
    if (self->buf38 != 0) {
        fn_800403C4(lbl_804A807C, self->buf38);
        self->buf38 = 0;
    }
    self->w34 = 0;
    if (self->mat20 != 0) {
        ((void (*)(void*, unsigned long))((*(void***)self->mat20)[4]))(self->mat20, 1);
        self->mat20 = 0;
    }
    if (self->tex10 != 0) {
        fn_8027DA78(lbl_8054E178 + 0x498, self->tex10);
        self->tex10 = 0;
    }
}

void K3D_PARticule_Elem::SetTexture(K3D_texture* t) {
    void* old = tex10;
    if (old != t) {
        if (old != 0) fn_8027DA78(lbl_8054E178 + 0x498, old);
        tex10 = t;
        if (t != 0) {
            LOA_AddRefToAddress__FPvl(t, 1);
            fn_8027D944(lbl_8054E178 + 0x498, 0, tex10);
        }
    }
}

// Fill the index buffer for the vertex-index table of the current type (quads of 4 vertices).
// NONMATCHING: 95% register allocation only (logic and schedule verified)
extern "C" void fn_8029BE4C(K3D_PARticule_Elem* self) {
    unsigned long base;
    unsigned long i;
    unsigned char* out;
    char* desc;
    i = 0;
    base = 0;
    desc = PTR(PTR(ROOT_PTR(0xF4), 0xC), 0);
    out = (unsigned char*)PTR(desc, 0x14);
    while (i < U32(self->params2C, 0x244)) {
        switch (U32(desc, 0xC)) {
        case 1: {
            unsigned char* o = out;
            unsigned char v0 = (unsigned char)base, v1 = (unsigned char)(base + 1);
            unsigned char v2 = (unsigned char)(base + 2), v3 = (unsigned char)(base + 3);
            o[0] = v0; o[1] = v1; o[2] = v2; o[3] = v2; o[4] = v3; o[5] = v0;
            out += 6;
            break;
        }
        case 2: {
            unsigned short* o = (unsigned short*)out;
            unsigned short v0 = (unsigned short)base, v1 = (unsigned short)(base + 1);
            unsigned short v2 = (unsigned short)(base + 2), v3 = (unsigned short)(base + 3);
            o[0] = v0; o[1] = v1; o[2] = v2; o[3] = v2; o[4] = v3; o[5] = v0;
            out += 0xC;
            break;
        }
        case 4: {
            unsigned long* o = (unsigned long*)out;
            unsigned long v0 = base, v1 = base + 1, v2 = base + 2, v3 = base + 3;
            o[0] = v0; o[1] = v1; o[2] = v2; o[3] = v2; o[4] = v3; o[5] = v0;
            out += 0x18;
            break;
        }
        }
        i++;
        base += 4;
    }
}

struct K3D_IBufV {                                  // index buffer: vtable +0x08 delete, +0x14 create
    virtual void Delete(unsigned long del);
    virtual void v1();
    virtual void v2();
    virtual void Create(unsigned long a, unsigned long n, unsigned long mode, long c, unsigned long d);
};
struct K3D_IBuf { char p0[0x14]; unsigned long top : 8; unsigned long rest : 24; };   // index buffer flags word

// Create the vertex buffer (dynamic or static by state24), regrow the shared index buffer (6 indices per
// particle, 8-bit if < 256 else 16-bit), the per-element table and the optional extra index buffer.
// NONMATCHING: 99.3% register allocation of the index-format temp (logic verified)
int K3D_PARticule_Elem::CreateBuffers() {
    char* prm = params2C;
    if (prm == 0) return 0;
    unsigned long n = U32(prm, 0x244);
    if (n == 0) return 0;
    unsigned long size = (n * 0x24) << 2;
    if (w74 == 0) {
        unsigned long f = U32(prm, 0x240);
        if ((f & 0x200000) && U32(prm, 0x294) != 0) {
            size = (n * 0x24) << 2;
        } else if (!(f & 0x800000)) {
            size = (n * 0x18) << 2;
        }
    }
    if (buf0 == 0) {
        if (state24 == 2) {
            buf0 = (K3D_VertexBuffer_S*)fn_80276FD4(ROOT_PTR(0x8E0), size);
        } else if (state24 == 1) {
            buf0 = (K3D_VertexBuffer_S*)CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(ROOT_PTR(0x8E0), size, 0);
        }
    }
    char* ib = ROOT_PTR(0xF4);
    if (U16(ib, 0x10) != 0 && U32(PTR(PTR(ib, 0xC), 0), 8) < U32(params2C, 0x244) * 6) {
        fn_802762D4(ib);
        if (ROOT_PTR(0xF4) != 0) ((K3D_IBufV*)ROOT_PTR(0xF4))->Delete(1);
        char* mem = (char*)fn_8001CBD8(lbl_804A807C, 0x2C);
        if (mem != 0) mem = (char*)fn_80275D18(mem, 0x14, 1, 0);
        ROOT_PTR(0xF4) = mem;
        unsigned long cnt = U32(params2C, 0x244) * 6;
        ((K3D_IBuf*)ROOT_PTR(0xF4))->top = 0;
        ((K3D_IBufV*)ROOT_PTR(0xF4))->Create(0, cnt, cnt < 0x100 ? 1 : 2, -1, 0);
        fn_8029BE4C(this);
    }
    buf8 = fn_8001CBD8(lbl_804A807C, U32(params2C, 0x248) << 2);
    memset(buf8, 0, U32(params2C, 0x248) << 2);
    if (U32(params2C, 0x14C) != 0) {
        char* mem = (char*)fn_8001CBD8(lbl_804A807C, 0x2C);
        if (mem != 0) mem = (char*)fn_80275D18(mem, 1, 1, 0);
        vb4 = (K3D_VBObj*)mem;
        unsigned long cnt = U32(params2C, 0x244) * U32(params2C, 0x14C) * 6;
        ((K3D_IBuf*)mem)->top = 0;
        fn_802768A4(vb4, 0, cnt, cnt < 0x100 ? 1 : 2, -1, 0);
    }
    w5C = U32(params2C, 0x244);
    return 1;
}

extern "C" void fn_8029C1D4(K3D_PARticule_Elem* self) {
}

void K3D_PARticule_Elem::SetParams() {
    char* prm = params2C;
    if (prm == 0) return;
    long mode = (long)U32(prm, 0x54);
    switch (mode) {
    case 0:
    case 4:
        w58 = U32(prm, 0x248);
        w74 = 0;
        w54 = w60 * 4;
        break;
    case 1:
        w74 = 1;
        w58 = 1;
        w54 = U32(prm, 0x14C) * (w60 * 4);
        break;
    }
}

void K3D_PARticule_Elem::Reinit() {
    float zero = lbl_8054F060;
    f3C = zero;
    f40 = zero;
    w44 = 0;
    f48 = zero;
    fn_8029C2A4(this);
    SetParams();
    DestroyBuffers();
    CreateBuffers();
}

// Clear the per-frame state and mark the first buffer dirty.
extern "C" void fn_8029C2A4(K3D_PARticule_Elem* self) {
    K3D_VBObj* vb = self->vb4;
    self->w54 = 0;
    self->w60 = 0;
    self->w64 = 0;
    self->u26 = 0xFFFF;
    self->w58 = 0;
    if (vb != 0 && U16(vb, 0x10) != 0) fn_802762D4(vb);
    unsigned char st = (unsigned char)((self->state24 + 0xFF) & 0xFF);
    if (st <= 1) {
        K3D_VertexBuffer_S* b = self->buf0;
        if (b != 0) b->w1C = (b->w1C & 0xC0000000) | 0x3FFFFFFF;
    }
}

// Visible-particle setup: material, sprite fields, geometry, draw.
// NONMATCHING: 96% register allocation
void K3D_PARticule_Elem::Render(K3D_VisualInstance* vi) {
    char* prm = params2C;
    if (U32(prm, 0x240) & 0x80000) {
        unsigned long m = U32(prm, 0x54);
        if (m == 0 || m == 4 || m == 2) {
            float tmp = lbl_8054F060;
            char* obj = *(char**)((char*)vi + 4);
            void** vt = *(void***)(obj + 4);
            ((void (*)(void*, void*, void*, void*, void*))vt[7])(obj, (char*)vi + 0x28, lbl_804C1A18 + 0x40,
                                                                  &f50, &tmp);
            f50 = -f50;
        }
    }
    if (w60 != 0 && w4C != 0 && (flags28 & 1)) {
        char* p = params2C;
        if (U32(p, 0x54) == 4 && mat20 == 0) {
            void* m = fn_8001CBD8(lbl_804A807C, 0x1A8);
            if (m != 0) __ct__25K3D_material_SimpleSpriteFv(m);
            mat20 = m;
        }
        ROOT_U32(0x454) = w0C;
        *(void**)(lbl_8054E178 + 0x440) = m108;
        ((K3D_S*)lbl_8054E178)->SetWorldMatrix((const MTH_tt_TrMatrix*)m108);
        ROOT_U32(0x418) = flags28;
        MTH_M_VecCopy((MTH_tt_Vector3*)pV198, (MTH_tt_Vector3*)(lbl_8054E178 + 0x250));
        MTH_M_VecCopy((MTH_tt_Vector3*)(pV198 + 0xC), (MTH_tt_Vector3*)(lbl_8054E178 + 0x260));
        MTH_M_VecCopy((MTH_tt_Vector3*)(pV198 + 0x18), (MTH_tt_Vector3*)(lbl_8054E178 + 0x270));
        fn_8003A7FC(pV198 + 0x24, lbl_8054E178 + 0x250);
        fn_8003A7FC(pV1C8, lbl_8054E178 + 0x260);
        fn_8003A7FC(pV1D4, lbl_8054E178 + 0x270);
        if (SetPARticuleGeometry(vi)) {
            if (!(U32(vi, 0xC4) & 0x10)) ROOT_U32(0x418) &= ~0x10UL;
            K3D_renderer* r = (K3D_renderer*)ROOT_PTR(0x104);
            ((void (*)(void*))((*(void***)r)[0x2C / 4]))(r);
            DrawElements(vi, (K3D_material*)ROOT_PTR(0x454), (K3D_renderer*)ROOT_PTR(0x104));
            r = (K3D_renderer*)ROOT_PTR(0x104);
            ((void (*)(void*))((*(void***)r)[0x30 / 4]))(r);
        }
    }
}

struct PAR_SortMgr {                    // K3D root +0x19E74: vtable +0x0C = flush
    virtual void v0();
    virtual void Flush();
};
struct PAR_SpriteMatV {                 // K3D_material_SimpleSprite: vtable +0x1C = draw
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Draw();
};
struct PAR_RendererV {                  // K3D_renderer: vtable +0x34 = draw one element
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    virtual void DrawElement(unsigned long idx, void* elem);
};

// Sprite path (mode 4): draw through the SimpleSprite material; otherwise one renderer call per material element.
void K3D_PARticule_Elem::DrawElements(K3D_VisualInstance* vi, K3D_material* mat, K3D_renderer* rnd) {
    unsigned long idx = 0;
    unsigned long* p;
    unsigned long* end;
    unsigned long k;
    if (mat == 0 || U16(mat, 2) == 0) {
        if ((long)U32(params2C, 0x54) != 4) return;
    }
    if ((long)U32(params2C, 0x54) == 4) {
        ((PAR_SortMgr*)ROOT_PTR(0x19E74))->Flush();
        U32(mat20, 0x3C) = (unsigned long)-1;
        idx = U32(mat20, 0x16C);
        U32(mat20, 0x16C) = (unsigned long)tex10;
        U32(mat20, 0x190) = (unsigned long)w14;
        U32(mat20, 0x170) = 0;
        U32(mat20, 0x178) = 0;
        U8(mat20, 0x194) = 0;
        U8(mat20, 0x195) = 0;
        if (U32(params2C, 0x294) != 0) {
            U32(mat20, 0x19C) = 1;
            U32(mat20, 0x1A0) = U32(params2C, 0x29C);
            if (U32(params2C, 0x240) & 0x200000) {
                U32(mat20, 0x38) = 1;
            } else {
                U32(mat20, 0x38) = 0;
            }
        } else {
            U32(mat20, 0x19C) = 0;
            U32(mat20, 0x38) = 0;
        }
        ((PAR_SpriteMatV*)mat20)->Draw();
        for (k = 0; k < w58; k++) fn_8029B41C(lbl_8054E178, k);
        U32(mat20, 0x16C) = idx;
    } else {
        unsigned long n = w58;
        p = (unsigned long*)buf8;
        end = p + n;
        for (; p < end; p++) {
            char* ret = (char*)fn_8022AAD8(mat, idx, U16(p, 2), vi);
            if (ret != 0 && (U32(ret, 0x18) & U32(rnd, 0x14)) != 0) {
                if (U16(PTR(ROOT_PTR(0x410), 8) + idx * 0x10, 6) != 0) ((PAR_RendererV*)rnd)->DrawElement(idx, ret);
            }
            idx++;
        }
    }
}

// NONMATCHING: 93% register allocation and reload pattern
int K3D_PARticule_Elem::LockVertexBuffer(K3D_VertexBuffer_S* vbp, PAR_p_VBdata* d) {
    unsigned long off = 0;
    if (state24 != 3) {
        if (buf0 == 0) return 0;
        if (bAreFrameAndLODValid__28K3D_VertexBufferManager_BaseFP16K3D_VertexBufferUl(ROOT_PTR(0x8E0), buf0, 0))
            return 1;
    }
    if (((state24 + 0xFE) & 0xFF) <= 1) off = w54 * 0x24;
    K3D_VertexBuffer_S* out = vbp;
    if (state24 == 2) {
        LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(ROOT_PTR(0x8E0), off, 0, buf0, d, 0);
        out = buf0;
    } else if (state24 == 1) {
        fn_80245AD0(ROOT_PTR(0x8E0), buf0, d, 1);
        out = buf0;
    } else if (state24 == 3) {
        LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(ROOT_PTR(0x8E0), off, 0, vbp, d, 1);
        out = vbp;
    } else {
        return 0;
    }
    U32(out, 0x10) = w54 * 12;
    U32(out, 0x8) = U32(out, 0x10) + w54 * 12;
    U32(out, 0x0) = U32(out, 0x8) + w54 * 4;
    U32(d, 0xC) = U32(d, 0x0) + U32(out, 0x10);
    U32(d, 0x8) = U32(d, 0x0) + U32(out, 0x8);
    U32(d, 0x4) = U32(d, 0x0) + U32(out, 0x0);
    return 2;
}

// NONMATCHING: 93% register allocation and reload pattern
int K3D_PARticule_Elem::LockVertexBufferBLD(K3D_VertexBuffer_S* vbp, PAR_p_VBdataBLD* d) {
    unsigned long off = 0;
    if (state24 != 3) {
        if (buf0 == 0) return 0;
        if (bAreFrameAndLODValid__28K3D_VertexBufferManager_BaseFP16K3D_VertexBufferUl(ROOT_PTR(0x8E0), buf0, 0))
            return 1;
    }
    if (((state24 + 0xFE) & 0xFF) <= 1) off = w54 * 0x24;
    K3D_VertexBuffer_S* out = vbp;
    if (state24 == 2) {
        LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(ROOT_PTR(0x8E0), off, 0, buf0, d, 0);
        out = buf0;
    } else if (state24 == 1) {
        fn_80245AD0(ROOT_PTR(0x8E0), buf0, d, 1);
        out = buf0;
    } else if (state24 == 3) {
        LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(ROOT_PTR(0x8E0), off, 0, vbp, d, 1);
        out = vbp;
    } else {
        return 0;
    }
    U32(out, 0x8) = w54 * 12;
    U32(out, 0xC) = U32(out, 0x8) + w54 * 4;
    U32(out, 0x0) = U32(out, 0xC) + w54 * 4;
    U32(out, 0x4) = U32(out, 0x0) + w54 * 8;
    U32(d, 0xC) = U32(d, 0x0) + U32(out, 0x8);
    U32(d, 0x10) = U32(d, 0x0) + U32(out, 0xC);
    U32(d, 0x4) = U32(d, 0x0) + U32(out, 0x0);
    U32(d, 0x8) = U32(d, 0x0) + U32(out, 0x4);
    return 2;
}
