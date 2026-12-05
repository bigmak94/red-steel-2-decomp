// K3D_material_WiiChrome / K3D_material_WiiSubsurface level setup, ABGR_ copy and the K3D_EFFects render object
// at 0x80241508-0x80242500 (packet D0119).
#include "LyN/lyn.h"

#define DESC_U8(p, off) (*(unsigned char*)((char*)(p) + (off)))
#define DESC_U32(p, off) (*(unsigned long*)((char*)(p) + (off)))
#define EF_U8(p, off) (*(unsigned char*)((char*)(p) + (off)))
#define EF_U16(p, off) (*(unsigned short*)((char*)(p) + (off)))
#define EF_U32(p, off) (*(unsigned long*)((char*)(p) + (off)))
#define EF_PTR(p, off) (*(void**)((char*)(p) + (off)))

extern void* lbl_8054E178;              // K3D video/render root (+0x430 = subsurface visual instance, +0x8e0 = VB manager)
extern char lbl_804A807C[0x480];        // K3D heap manager
extern char __vt__11K3D_EFFects[];

struct K3D { void CameraLinearDepthBias(float f); };
struct K3D_VisualInstance {
    void CalculateSubsurfaceTexgenMatrix(float a, float b, unsigned long flag, const MTH_tt_Vector3* v, unsigned char* out) const;
    void ForceUseFirstRLI();
};
struct K3D_material_template;

// One level block: 0x50 bytes. Callers also index it as a flat array (desc + 1 = +0x50, desc + 2 = +0xa0).
struct K3D_material_template_WiiBasicLevelDesc_ {   // 0x50 bytes
    char p00[0x44];
    unsigned char b44;                // +0x44 blend mode
    char p45[0x0b];
};

// Per-level-set object (0xC0 bytes) at root + 0x1B000.
struct WGL_material_MultiLevelNfo {
    char p00[0x1c];
    unsigned long f1c;
    unsigned long f20;
    char p24[0xc0 - 0x24];
};

struct DescFlag31_ { unsigned long m : 1; unsigned long rest : 31; };   // word with MSB flag

struct ABGR_ {
    unsigned char c0, c1, c2, c3;
    ABGR_& operator=(const ABGR_& s);
};

void WGL_material_MultiLevelNfoInit(WGL_material_MultiLevelNfo& nfo, const K3D_material_template_WiiBasicLevelDesc_* desc);
void WGL_material_StartLevelRenderStates(const K3D_material_template* t, WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelRenderStates(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelChanels(WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelSetTextures(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelTEVDiffuseLighting(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelTEVBlendDesc(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo,
                                         const K3D_material_template_WiiBasicLevelDesc_* base, unsigned long mode);
void WGL_material_StartLevelDepthDark(WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelEndDesc(WGL_material_MultiLevelNfo& nfo);
extern "C" void fn_8023101C(const void* desc, void* nfo, const void* desc2, unsigned long mode);

static inline WGL_material_MultiLevelNfo* WGL_NfoGet() {
    return (WGL_material_MultiLevelNfo*)((char*)lbl_8054E178 + 0x1B000);
}

struct K3D_material_WiiChrome {
    char p00[0x20];
    K3D_material_template_WiiBasicLevelDesc_* desc;   // +0x20
    float fl24;                                       // +0x24
    unsigned long f28;                                // +0x28 flags (bit 0x08000000 = nfo flag)
    void StartLevelBasic();
};

struct K3D_material_WiiSubsurface {
    char p00[0x20];
    K3D_material_template_WiiBasicLevelDesc_* desc;   // +0x20
    float fl24;                                       // +0x24
    unsigned long f28;                                // +0x28 flags
    unsigned long f2c;                                // +0x2c count
    float fl30;                                       // +0x30
    MTH_tt_Vector3 v34;                               // +0x34
    float fl40;                                       // +0x40
    void StartLevelBasic();
    void ApplyStrengthToSubsurfaceLevel_Start(unsigned char strength, ABGR_* out);
    void ApplyStrengthToSubsurfaceLevel_End(unsigned char strength, ABGR_* saved);
};

// ---- K3D_EFFects declarations (object fields are accessed by offset, see the EF_* macros).
struct BV_BoundingVolume { void Release(); };
struct K3D_VertexFormat;
struct K3D_VertexFormatManager {
    void ReleaseVertexFormat(K3D_VertexFormat* f);
    void SetVertexFormat(K3D_VertexFormat** slot, unsigned long kind);
    K3D_VertexFormat* GetVertexFormat(unsigned long kind);
};
struct K3D_VertexBufferManager_WII {
    void* CreateStatic(unsigned long a, unsigned long b);
};
struct MTH_tt_TrMatrix { char pad[0x40]; };
extern MTH_tt_TrMatrix MTH_gt_TrMatrixIdentity;
struct K3D_GraphicInstance {
    void SetMatrix(const MTH_tt_TrMatrix& m);
    void SetBV(BV_BoundingVolume* bv);
};
struct K3D_material;

class K3D_EFFects {
public:
    void Clear();
    void ReleaseContent();
    bool DestroyBuffers();
    void Destroy();
    unsigned long GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat);
    unsigned long UpdateVertexFormat();
    bool CreateBuffers();
    void Duplicate(K3D_EFFects* dst);
    void InitVisualInstance();
    void Reinit(K3D_VisualInstance* vi);
};

extern "C" void __dt__10K3D_visualFv(void* self, long flag);
extern "C" void __dt__18K3D_VisualInstanceFv(void* self, long flag);
extern "C" void fn_80241E54(void* self);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_802448A4(void* self);
extern "C" void fn_8022A8A8(void* pool);
extern "C" void fn_8022AC14(void* pool);
extern "C" void fn_8022ABB4(void* p);
extern "C" void fn_802762D4(void* p);
extern "C" void fn_80275464(void* mgr, void* obj);
extern "C" void* fn_80276FD4(void* mgr);
extern "C" void* fn_80275D18(void* obj, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_802768A4(void* obj, unsigned long a, unsigned long b, unsigned long c, long d, unsigned long e);
extern "C" long fn_80031E0C(void* self);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void LOA_AddRefToAddress(void* p, long n);

static inline void VCallArg(void* o, unsigned long off, long a) {
    (*(void (**)(void*, long))(*(char**)o + off))(o, a);
}
static inline void* VCall2(void* o, unsigned long off, long a, long b) {
    return (*(void* (**)(void*, long, long))(*(char**)o + off))(o, a, b);
}

// 0x802417C8 K3D_material_WiiSubsurface::ApplyStrengthToSubsurfaceLevel_Start: matched.
// 0x80241860 ABGR_::operator=: 97% (register allocation of the four byte copies, logic exact).
// 0x80241884 ApplyStrengthToSubsurfaceLevel_End: matched.
// 0x80241508 K3D_material_WiiChrome::StartLevelBasic: matched.
// 0x802415FC K3D_material_WiiSubsurface::StartLevelBasic: matched.

void K3D_material_WiiChrome::StartLevelBasic() {
    WGL_material_MultiLevelNfo* nfo = WGL_NfoGet();
    WGL_material_MultiLevelNfoInit(*nfo, this->desc);
    nfo->f1c = ((this->f28 >> 27) & 1) != 0;
    ((K3D*)lbl_8054E178)->CameraLinearDepthBias(this->fl24);
    WGL_material_StartLevelRenderStates((const K3D_material_template*)this, *nfo);
    WGL_material_StartLevelRenderStates(*this->desc, *nfo);
    WGL_material_StartLevelChanels(*nfo);
    WGL_material_StartLevelSetTextures(*this->desc, *nfo);
    WGL_material_StartLevelTEVDiffuseLighting(*this->desc, *nfo);
    fn_8023101C(this->desc, nfo, this->desc, 0);
    if (DESC_U32(this->desc, 0x54) >> 31) {
        nfo->f20 = 0;
        WGL_material_StartLevelTEVBlendDesc(this->desc[1], *nfo, this->desc, 1);
    }
    WGL_material_StartLevelDepthDark(*nfo);
    WGL_material_StartLevelEndDesc(*nfo);
}

void K3D_material_WiiSubsurface::StartLevelBasic() {
    WGL_material_MultiLevelNfo* nfo = WGL_NfoGet();
    WGL_material_MultiLevelNfoInit(*nfo, this->desc);
    nfo->f1c = ((this->f28 >> 27) & 1) != 0;
    unsigned char flag;
    ABGR_ saved;
    K3D_VisualInstance* vi = *(K3D_VisualInstance**)((char*)lbl_8054E178 + 0x430);
    vi->CalculateSubsurfaceTexgenMatrix(this->fl30, this->fl40, this->f2c == 1, &this->v34, &flag);
    ((K3D*)lbl_8054E178)->CameraLinearDepthBias(this->fl24);
    if (flag == 0) {
        ((DescFlag31_*)((char*)this->desc + 0xa4))->m = 0;
        if (DESC_U8(this->desc, 0xe4) == 0x19) DESC_U8(this->desc, 0x44) = 0x1a;
    } else {
        ((DescFlag31_*)((char*)this->desc + 0xa4))->m = 1;
        if (DESC_U8(this->desc, 0xe4) == 0x19) DESC_U8(this->desc, 0x44) = 0;
    }
    WGL_material_StartLevelRenderStates((const K3D_material_template*)this, *nfo);
    WGL_material_StartLevelRenderStates(*this->desc, *nfo);
    WGL_material_StartLevelChanels(*nfo);
    WGL_material_StartLevelSetTextures(*this->desc, *nfo);
    WGL_material_StartLevelTEVDiffuseLighting(*this->desc, *nfo);
    fn_8023101C(this->desc, nfo, this->desc, 0);
    nfo->f20 = 0;
    if (DESC_U32(this->desc, 0x54) >> 31) {
        WGL_material_StartLevelTEVBlendDesc(this->desc[1], *nfo, this->desc, 1);
    }
    if (((DescFlag31_*)((char*)this->desc + 0xa4))->m) {
        this->ApplyStrengthToSubsurfaceLevel_Start(flag, &saved);
        WGL_material_StartLevelTEVBlendDesc(this->desc[2], *nfo, this->desc, 2);
        this->ApplyStrengthToSubsurfaceLevel_End(flag, &saved);
    }
    WGL_material_StartLevelDepthDark(*nfo);
    WGL_material_StartLevelEndDesc(*nfo);
}

void K3D_material_WiiSubsurface::ApplyStrengthToSubsurfaceLevel_Start(unsigned char strength, ABGR_* out) {
    if (strength == 0xff) return;
    *out = *(ABGR_*)((char*)this->desc + 0xa0);
    DESC_U8(this->desc, 0xa0) = (unsigned char)((DESC_U8(this->desc, 0xa0) * strength) / 255);
    DESC_U8(this->desc, 0xa1) = (unsigned char)((DESC_U8(this->desc, 0xa1) * strength) / 255);
    DESC_U8(this->desc, 0xa2) = (unsigned char)((DESC_U8(this->desc, 0xa2) * strength) / 255);
}

// NONMATCHING: 97% register allocation of the four byte copies (logic exact)
ABGR_& ABGR_::operator=(const ABGR_& s) {
    unsigned char a = s.c0, b = s.c1, c = s.c2, d = s.c3;
    c0 = a; c1 = b; c2 = c; c3 = d;
    return *this;
}

void K3D_material_WiiSubsurface::ApplyStrengthToSubsurfaceLevel_End(unsigned char strength, ABGR_* saved) {
    if (strength == 0xff) return;
    *(ABGR_*)((char*)this->desc + 0xa0) = *saved;
}

// 0x802418A4 K3D_EFFects::K3D_EFFects(): not written (pool allocation loop with TOO dynpool calls, not verified).

// 0x80241B24 K3D_EFFects::~K3D_EFFects(): NONMATCHING, deleting-dtor glue and vptr store not verified.
// NONMATCHING: 96% vptr store and deleting-dtor glue differ from the original
extern "C" K3D_EFFects* __dt__11K3D_EFFectsFv(K3D_EFFects* self, short flag) {
    if (self == 0) return self;
    *(void**)self = __vt__11K3D_EFFects;
    self->ReleaseContent();
    __dt__18K3D_VisualInstanceFv((char*)self + 0x4c, -1);
    __dt__10K3D_visualFv(self, 0);
    if (flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// 0x80241BA0 DestroyBuffers
// NONMATCHING: 95% scheduling of the NULL checks and the store of the buffer pointers
bool K3D_EFFects::DestroyBuffers() {
    void* o = EF_PTR(this, 0x1cc);
    if (o) {
        VCallArg(o, 8, 1);
        EF_PTR(this, 0x1cc) = 0;
    }
    void* p = EF_PTR(this, 0x20);
    if (p) {
        unsigned char t = (unsigned char)(EF_U8(this, 0x1d8) - 1);
        if (t <= 1) fn_80275464(*(void**)((char*)lbl_8054E178 + 0x8e0), p);
        EF_PTR(this, 0x20) = 0;
    }
    void* q = EF_PTR(this, 0x1d0);
    if (q) {
        fn_800403C4(lbl_804A807C, q);
        EF_PTR(this, 0x1d0) = 0;
    }
    return true;
}

// 0x80241C50 ReleaseContent
void K3D_EFFects::ReleaseContent() {
    Clear();
    DestroyBuffers();
    K3D_VertexFormatManager* mgr = *(K3D_VertexFormatManager**)((char*)lbl_8054E178 + 0x19E58);
    mgr->ReleaseVertexFormat((K3D_VertexFormat*)EF_PTR(this, 0x48));
    void* p = EF_PTR(this, 0x10c);
    EF_PTR(this, 0x48) = 0;
    if (p) {
        fn_8022A8A8(p);
        EF_PTR(this, 0x10c) = 0;
    }
    void* bv = EF_PTR(this, 0x14);
    if (bv) {
        ((BV_BoundingVolume*)bv)->Release();
        EF_PTR(this, 0x14) = 0;
    }
    ((K3D_GraphicInstance*)((char*)this + 0x4c))->SetBV(0);
}

// 0x80241CD8 Destroy
// NONMATCHING: 91% call-site order and null checks around the virtual delete call
void K3D_EFFects::Destroy() {
    if (fn_80031E0C(this)) {
        ReleaseContent();
        if (this) VCallArg(this, 8, 1);
    }
}

// 0x80241D34 GetRenderMask (the two parameters are not read by the original)
// NONMATCHING: 88% loop codegen (pool index selection), logic exact
unsigned long K3D_EFFects::GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat) {
    unsigned long mask = 0;
    void* p = EF_PTR(this, 0x10c);
    if (p == 0 || EF_U16(p, 2) == 0) return 0x2002;
    if (EF_PTR(this, 0x1d0) == 0) return 0x2002;
    if (EF_PTR(p, 0xc)) fn_8022AC14(p);
    unsigned long n = EF_U32(this, 0x1e0);
    for (unsigned long i = 0; i < n; ++i) {
        unsigned short ix = EF_U16((char*)EF_PTR(this, 0x1d0) + i * 4, 2);
        unsigned short pc = EF_U16(p, 2);
        void* obj;
        if (ix < pc) obj = ((void**)EF_PTR(p, 4))[ix];
        else obj = ((void**)EF_PTR(p, 4))[pc - 1];
        if (obj) mask |= EF_U32(obj, 0x18);
    }
    return mask;
}

// 0x80241E1C UpdateVertexFormat
unsigned long K3D_EFFects::UpdateVertexFormat() {
    K3D_VertexFormatManager* mgr = *(K3D_VertexFormatManager**)((char*)lbl_8054E178 + 0x19E58);
    mgr->SetVertexFormat((K3D_VertexFormat**)((char*)this + 0x48), 0xb);
    return 0xb;
}

// 0x80241E54 FillIndexBuffer: index pattern 0,1,2,2,3,0 per quad; formats 1/2/4 bytes.
#define EMIT6(fmt, data, v0, v1, v2, v3, v4, v5)                                                   \
    if ((fmt) == 1) { data[0] = (v0); data[1] = (v1); data[2] = (v2); data[3] = (v3);             \
                      data[4] = (v4); data[5] = (v5); data += 6; }                                    \
    else if ((fmt) == 2) { unsigned short* h = (unsigned short*)data;                              \
                      h[0] = (v0); h[1] = (v1); h[2] = (v2); h[3] = (v3); h[4] = (v4); h[5] = (v5); \
                      data += 12; }                                                                 \
    else if ((fmt) == 4) { unsigned long* w = (unsigned long*)data;                                 \
                      w[0] = (v0); w[1] = (v1); w[2] = (v2); w[3] = (v3); w[4] = (v4); w[5] = (v5); \
                      data += 24; }

// NONMATCHING: 56% index-buffer fill loops: register allocation and loop shape differ
extern "C" void fn_80241E54(void* self) {
    void* ib = EF_PTR(self, 0x1cc);
    void* y = *(void**)EF_PTR(ib, 0xc);
    unsigned char* data = (unsigned char*)EF_PTR(y, 0x14);
    unsigned short mode = EF_U16(self, 0x1f6);
    if (mode == 2) {
        unsigned long fmt = EF_U32(y, 0xc);
        if (fmt == 1) {
            data[0] = 0; data[1] = 1; data[2] = 2; data[3] = 2; data[4] = 3; data[5] = 0;
        } else if (fmt == 2) {
            unsigned short* h = (unsigned short*)data;
            h[0] = 0; h[1] = 1; h[2] = 2; h[3] = 2; h[4] = 3; h[5] = 0;
        } else if (fmt == 4) {
            unsigned long* w = (unsigned long*)data;
            w[0] = 0; w[1] = 1; w[2] = 2; w[3] = 2; w[4] = 3; w[5] = 0;
        }
        return;
    }
    if (mode == 3) {
        unsigned long count = EF_U32(EF_PTR(self, 0x1d4), 0xc);
        unsigned long base = 0;
        for (unsigned long i = 0; i <= count; ++i) {
            unsigned long fmt = EF_U32(y, 0xc);
            unsigned long b = base;
            EMIT6(fmt, data, (unsigned char)b, (unsigned char)(b + 1), (unsigned char)(b + 3),
                  (unsigned char)(b + 3), (unsigned char)(b + 2), (unsigned char)b);
            base += 2;
        }
        return;
    }
    if (mode == 6) {
        unsigned long outer = (EF_U16(EF_PTR(self, 0x1d4), 0xc) == 1) + 1;
        unsigned long base = 0;
        for (unsigned long k = 0; k < outer; ++k) {
            unsigned long count2 = EF_U32(EF_PTR(self, 0x1d4), 0x10);
            for (unsigned long i = 0; i <= count2; ++i) {
                unsigned long fmt = EF_U32(y, 0xc);
                unsigned long b = base;
                EMIT6(fmt, data, (unsigned char)b, (unsigned char)(b + 2), (unsigned char)(b + 3),
                      (unsigned char)(b + 3), (unsigned char)(b + 1), (unsigned char)b);
                base += 2;
            }
            base += 2;
        }
    }
}

// 0x80242124 CreateBuffers
// NONMATCHING: 63% allocation order and vertex-buffer call sequence differ
bool K3D_EFFects::CreateBuffers() {
    unsigned long count = EF_U32(this, 0x1e4);
    if (count == 0) return false;
    if (EF_PTR(this, 0x1d0) != 0) return false;
    if (EF_PTR(this, 0x1cc) != 0) return false;
    if (EF_PTR(this, 0x20) == 0) {
        void* mgr = *(void**)((char*)lbl_8054E178 + 0x8e0);
        unsigned char t = EF_U8(this, 0x1d8);
        if (t == 2) {
            EF_PTR(this, 0x20) = fn_80276FD4(mgr);
        } else if (t == 1) {
            EF_PTR(this, 0x20) = ((K3D_VertexBufferManager_WII*)mgr)->CreateStatic(count * 0x18, 0);
        }
    }
    EF_PTR(this, 0x1d0) = fn_800400DC(lbl_804A807C, 4, EF_PTR(fn_80007368(lbl_804A807C), 0x24));
    memset(EF_PTR(this, 0x1d0), 0, 4);
    void* o = fn_800400DC(lbl_804A807C, 0x2c, EF_PTR(fn_80007368(lbl_804A807C), 0x24));
    if (o) o = fn_80275D18(o, 1, 1, 0);
    EF_PTR(this, 0x1cc) = o;
    EF_U32(o, 0x14) &= 0x00ffffffu;
    unsigned long n = EF_U32(this, 0x1e8);
    unsigned long idxSize = (n >= 0x100) ? 2 : 1;
    if (EF_U16(this, 0x1f6) == 4) {
        fn_802768A4(o, 0, n, idxSize, -1, 0);
    } else {
        (*(void (**)(void*, unsigned long, unsigned long, unsigned long, long, unsigned long))(*(char**)o + 0x14))(o, 0, n, idxSize, -1, 0);
        fn_80241E54(this);
    }
    return true;
}

// 0x802422B8 Duplicate
// NONMATCHING: 99% register allocation
void K3D_EFFects::Duplicate(K3D_EFFects* dst) {
    void* pool = EF_PTR(this, 0x10c);
    EF_PTR(dst, 0x10c) = pool;
    LOA_AddRefToAddress(pool, 1);
    memcpy((char*)dst + 0x24, (char*)this + 0x24, 0x24);
    void* dbv = EF_PTR(dst, 0x14);
    if (dbv) {
        ((BV_BoundingVolume*)dbv)->Release();
        EF_PTR(dst, 0x14) = 0;
    }
    void* sbv = EF_PTR(this, 0x14);
    void* (*clone)(void*) = *(void* (**)(void*))(*(char**)((char*)sbv + 4) + 8);
    EF_PTR(dst, 0x14) = clone(sbv);
    dst->InitVisualInstance();
    EF_U8(dst, 0x119) = EF_U8(this, 0x119);
    EF_U8(dst, 0x11e) = EF_U8(this, 0x11e);
    EF_U32(dst, 0x5c) = EF_U32(this, 0x5c);
    dst->CreateBuffers();
}

// 0x80242360 InitVisualInstance
static inline K3D_GraphicInstance* EF_VisInst(const void* e) { return (K3D_GraphicInstance*)((char*)e + 0x4c); }
// NONMATCHING: 81% the this+0x4c address is recomputed per call in the original
void K3D_EFFects::InitVisualInstance() {
    ((K3D_VisualInstance*)((char*)this + 0x4c))->ForceUseFirstRLI();
    EF_VisInst(this)->SetMatrix(MTH_gt_TrMatrixIdentity);
    EF_VisInst(this)->SetBV((BV_BoundingVolume*)EF_PTR(this, 0x14));
    if (EF_PTR(this, 0x194) == 0) {
        K3D_VertexFormatManager* mgr = *(K3D_VertexFormatManager**)((char*)lbl_8054E178 + 0x19E58);
        EF_PTR(this, 0x194) = mgr->GetVertexFormat(0xb);
    }
}

// 0x802423D0 Reinit
// NONMATCHING: 95% register allocation and the vtable call sequence
void K3D_EFFects::Reinit(K3D_VisualInstance* vi) {
    void* a = EF_PTR(vi, 0xc0);
    if (a) fn_8022ABB4(a);
    Clear();
    DestroyBuffers();
    fn_802448A4(this);
    CreateBuffers();
    void* p = EF_PTR(this, 0x1d0);
    if (p) EF_U16(p, 2) = EF_U16(this, 0x1f4);
    EF_PTR(vi, 0x10) = VCall2(this, 0x4c, 0, 0);
}

// 0x80242464 Clear
// NONMATCHING: 99% register allocation of the mask update
void K3D_EFFects::Clear() {
    void* p = EF_PTR(this, 0x1cc);
    if (p && EF_U16(p, 0x10) != 0) fn_802762D4(p);
    unsigned char t = (unsigned char)(EF_U8(this, 0x1d8) - 1);
    if (t <= 1) {
        void* o = EF_PTR(this, 0x20);
        if (o) EF_U32(o, 0x1c) = (EF_U32(o, 0x1c) & 0xfffffffcu) | 0x3fffffffu;
    }
}

// 0x802424E0-0x802424F8: K3D_visual virtual stubs that return 0.
extern "C" long fn_802424E0() { return 0; }
extern "C" long fn_802424E8() { return 0; }
extern "C" long fn_802424F0() { return 0; }
extern "C" long fn_802424F8() { return 0; }
