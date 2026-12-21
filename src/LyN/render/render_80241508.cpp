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

struct BV_OOBox {
    BV_OOBox();
    static inline void* operator new(unsigned long);   // TOOdynpool<BV_OOBox>::po_Alloc (lbl_8054DB48)
};
struct MTH_tt_Box;
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long capacity;   // 0x04
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
        inline PoolHeader(T* buf, unsigned long cnt);       // builds the free list 0, 1, .., cnt-1, -1
        static void* operator new(unsigned long, void* p) { return p; }
    };
    PoolHeader** pages;       // 0x00
    unsigned long count;      // 0x04
    unsigned long capacity;   // 0x08
    unsigned long perPage;    // 0x0C
    unsigned long align;      // 0x10
    inline T* po_Alloc();     // operator new of the pooled class
};
typedef TOOdynpool<BV_OOBox>::PoolHeader EFPage;
typedef TOOdynpool<BV_OOBox> EFPool;              // BV_OOBox pool at lbl_8054DB48
extern EFPool* lbl_8054DB48;

struct EFHeap { char p0[0x24]; void* w24; };
struct EFTab {                        // 0x10c material table: h02 entries at arr, enable at +0xc
    unsigned short h00;
    unsigned short h02;
    void** arr;
    unsigned long w08;
    unsigned long en0c;
};
struct EFMask { char p0[0x18]; unsigned long m18; };
struct EFIdx { unsigned short hi; unsigned short idx; };
struct EFStream {                     // index stream reached through the format object
    char p0[0xc];
    unsigned long fmt;                // 0x0c 1/2/4 bytes per index
    char p10[4];
    unsigned char* data;              // 0x14
};
class EFFmt_vt {                      // index-buffer object (0x2c bytes): virtual slot +0x14
public:
    virtual void f0(); virtual void f1(); virtual void f2();
    virtual void f3(unsigned long a, unsigned long n, unsigned long fmt, long b, unsigned long c);
};
struct EFFmt {
    char p0[0xc];
    EFStream** streams;               // 0x0c
    unsigned short h10;               // 0x10
    char p12[2];
    unsigned long b14 : 8;            // 0x14 top byte (cleared on creation)
    unsigned long w14 : 24;
};
struct EFSeg {                        // 0x1d4 effect description
    char p0[0xc];
    union { unsigned long n0c; unsigned short h0c; };   // 0x0c count (mode 3) / two-sided flag (mode 6)
    unsigned long n10;                // 0x10
};

class EFBV {                          // BV_BoundingVolume view: kind word at +0, vptr at +4, Clone at slot +8
public:
    unsigned long kind;
    virtual EFBV* Clone();
};
class EFDel {                         // objects deleted through their virtual destructor (slot +0x08)
public:
    virtual ~EFDel();
};
class EFVis_vt {                      // K3D_EFFects vtable view: slot +0x4c = index 17
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16();
    virtual long f17(unsigned long a, unsigned long b);
};

class K3D_EFFects {
public:
    void* vptr;                       // 0x00
    char p04[0x10];
    BV_BoundingVolume* bv14;          // 0x14
    char p18[0x08];
    void* vb20;                       // 0x20 vertex buffer
    char box24[0x24];                 // 0x24 MTH_tt_Box
    K3D_VertexFormat* fmt48;          // 0x48
    char vi4c[0x14];                  // 0x4c K3D_VisualInstance
    unsigned long w60;                // 0x60
    char p64[0x104 - 0x64];
    void* self104;                    // 0x104
    char p108[4];
    EFTab* tab10c;                    // 0x10c
    char p110[0x119 - 0x110];
    unsigned char b119;               // 0x119
    unsigned char b11a;               // 0x11a
    char p11b[3];
    unsigned char b11e;               // 0x11e
    char p11f[0x194 - 0x11f];
    K3D_VertexFormat* fmt194;         // 0x194
    char p198[0x1cc - 0x198];
    EFFmt* ib1cc;                     // 0x1cc
    EFIdx* idx1d0;                    // 0x1d0
    EFSeg* seg1d4;                    // 0x1d4
    unsigned char mode1d8;            // 0x1d8 1 = static, 2 = dynamic vertex buffer
    char p1d9[3];
    unsigned long n1dc;               // 0x1dc
    unsigned long n1e0;               // 0x1e0 material index count
    unsigned long n1e4;               // 0x1e4 vertex count
    unsigned long n1e8;               // 0x1e8 index count
    char p1ec[0x1f4 - 0x1ec];
    unsigned short h1f4;              // 0x1f4 material index
    unsigned short prim1f6;           // 0x1f6 primitive layout (2, 3, 4, 6)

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
extern "C" void fn_80241E54(K3D_EFFects* self);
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
extern "C" void __ct__10K3D_visualFv(void* self);
extern "C" void __ct__18K3D_VisualInstanceFv(void* self);
extern "C" void* __ct__8BV_OOBoxFv(void* self);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* user);
extern "C" long fn_800179D0(void* vec, unsigned long n);
void MTH_SetDefaultBox(MTH_tt_Box* b);
void LOA_AddRefToAddress(void* p, long n);

static inline void VCallArg(void* o, unsigned long off, long a) {
    (*(void (**)(void*, long))(*(char**)o + off))(o, a);
}
static inline void* VCall2(void* o, unsigned long off, long a, long b) {
    return (*(void* (**)(void*, long, long))(*(char**)o + off))(o, a, b);
}

// 0x802417C8 K3D_material_WiiSubsurface::ApplyStrengthToSubsurfaceLevel_Start: matched.
// 0x80241860 ABGR_::operator=: matched.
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

ABGR_& ABGR_::operator=(const ABGR_& s) {
    c0 = s.c0; c1 = s.c1; c2 = s.c2; c3 = s.c3;
    return *this;
}

void K3D_material_WiiSubsurface::ApplyStrengthToSubsurfaceLevel_End(unsigned char strength, ABGR_* saved) {
    if (strength == 0xff) return;
    *(ABGR_*)((char*)this->desc + 0xa0) = *saved;
}

// TOOdynpool<T>::po_Alloc (the pooled class's operator new): an item from the first page with a free one, otherwise
// a new page (header padded to the pool alignment + perPage items) on the K3D heap, its PoolHeader constructed in
// place (free list 0, 1, .., n-1, -1) and appended to the page vector (grow x1.5+4, at most x2, at least 4).
// The original nests inline functions (heap wrapper, PoolHeader constructor in po_Alloc, po_Alloc in operator new);
// CodeWarrior inlines nested functions with branches/loops only inside an always_inline region, which covers the
// helpers and their caller. Locals are declared up front in the order the allocator needs; the constructor's
// first argument is the named local `buf` (an argument held in a named local of po_Alloc gives the original
// argument registers, r4 = buf / r5 = n). Same text in every unit (math_8025C6F0.cpp form): shared-header material.
#pragma push
#pragma always_inline on
inline void* K3D_HeapAlloc(void* heap, unsigned long size, unsigned long align) {
    return fn_800401B0(heap, size, align, *(void**)((char*)fn_80007368(heap) + 0x24));
}
template <> inline TOOdynpool<BV_OOBox>::PoolHeader::PoolHeader(BV_OOBox* buf, unsigned long cnt) {
    unsigned long k;
    char* it;
    freeHead = 0;
    capacity = cnt;
    used = 0;
    if (buf != 0) {
        items = (char*)buf;
    } else {
        items = (char*)(this + 1);
    }
    it = items;
    for (k = 0; k < cnt - 1; k++) {
        *(unsigned long*)it = k + 1;
        it += 0x28;
    }
    *(long*)it = -1;
}
template <> inline BV_OOBox* TOOdynpool<BV_OOBox>::po_Alloc() {
    unsigned long al;
    unsigned long hdr;
    void* page;
    unsigned long size;
    unsigned long c;
    unsigned long i;
    unsigned long rem;
    BV_OOBox* buf;
    PoolHeader* ph;
    unsigned long last;
    for (i = 0; i < count; i++) {
        BV_OOBox* p = pages[i]->po_AllocItem();
        if (p != 0) {
            return p;
        }
    }
    al = align;
    rem = 0x10 % al;
    hdr = ((rem != 0) ? al - rem : 0) + 0x10;
    size = hdr + perPage * 0x28;
    page = K3D_HeapAlloc(lbl_804A807C, size, al);
    ph = new (page) PoolHeader(buf = (BV_OOBox*)((char*)page + hdr), perPage);
    long ok;
    if (pages == 0 || count == capacity) {
        unsigned long want = (capacity * 3) / 2 + 4;
        if (want > capacity * 2) {
            want = capacity * 2;
        }
        if (want < 4) {
            want = 4;
        }
        ok = fn_800179D0(this, want);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pages[count] = ph;
        c = count + 1;
        if (c > capacity) {
            fn_800179D0(this, c);
        }
        count = c;
    }
    last = count - 1;
    return pages[last]->po_AllocItem();
}
inline void* BV_OOBox::operator new(unsigned long) {
    return lbl_8054DB48->po_Alloc();
}

// 0x802418A4 K3D_EFFects::K3D_EFFects(): base ctors, zeroed state, default box, and a BV_OOBox from its pool.
extern "C" K3D_EFFects* __ct__11K3D_EFFectsFv(K3D_EFFects* self) {
    BV_OOBox* obj;
    __ct__10K3D_visualFv(self);
    self->vptr = __vt__11K3D_EFFects;
    self->vb20 = 0;
    self->fmt48 = 0;
    __ct__18K3D_VisualInstanceFv(self->vi4c);
    self->ib1cc = 0;
    self->idx1d0 = 0;
    self->self104 = self;
    self->tab10c = 0;
    self->mode1d8 = 3;
    memset(&self->n1dc, 0, 0x2c);
    memset(self->box24, 0, 0x24);
    MTH_SetDefaultBox((MTH_tt_Box*)self->box24);
    obj = new BV_OOBox;
    self->bv14 = (BV_BoundingVolume*)obj;
    ((K3D_GraphicInstance*)self->vi4c)->SetBV((BV_BoundingVolume*)obj);
    self->w60 = 0xC42F5;
    self->w60 &= ~4UL;
    self->w60 &= ~0x80UL;
    self->b11a = 1;
    self->b119 = 3;
    self->b11e = 0;
    return self;
}
#pragma pop

// 0x80241B24 K3D_EFFects::~K3D_EFFects() (deleting when del > 0)
extern "C" K3D_EFFects* __dt__11K3D_EFFectsFv(K3D_EFFects* self, short del) {
    if (self) {
        self->vptr = __vt__11K3D_EFFects;
        self->ReleaseContent();
        __dt__18K3D_VisualInstanceFv(self->vi4c, -1);
        __dt__10K3D_visualFv(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// 0x80241BA0 DestroyBuffers: index-buffer object (virtual delete), vertex buffer (released to the manager
// when static/dynamic), material index table.
bool K3D_EFFects::DestroyBuffers() {
    if (ib1cc) {
        delete (EFDel*)ib1cc;
        ib1cc = 0;
    }
    if (vb20) {
        if (mode1d8 == 1 || mode1d8 == 2) fn_80275464(*(void**)((char*)lbl_8054E178 + 0x8e0), vb20);
        vb20 = 0;
    }
    if (idx1d0) {
        fn_800403C4(lbl_804A807C, idx1d0);
        idx1d0 = 0;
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
void K3D_EFFects::Destroy() {
    if (fn_80031E0C(this)) {
        ReleaseContent();
        delete (EFDel*)this;
    }
}

// 0x80241D34 GetRenderMask: OR of the render masks of the materials used (the parameters are not read).
// 0x2002 when the material table or the index table is missing.
// NONMATCHING: 99.4% table pointer / entry count registers r5/r6 swapped in the loop (logic verified)
unsigned long K3D_EFFects::GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat) {
    EFTab* t = tab10c;
    unsigned long mask = 0;
    if (t == 0 || t->h02 == 0) return 0x2002;
    if (idx1d0 == 0) return 0x2002;
    if (t->en0c) fn_8022AC14(t);
    for (unsigned long i = 0; i < n1e0; i++) {
        EFTab* t2 = tab10c;
        EFMask* m;
        if (idx1d0[i].idx >= t2->h02) m = (EFMask*)t2->arr[t2->h02 - 1];
        else m = (EFMask*)t2->arr[idx1d0[i].idx];
        if (m) mask |= m->m18;
    }
    return mask;
}

// 0x80241E1C UpdateVertexFormat
unsigned long K3D_EFFects::UpdateVertexFormat() {
    K3D_VertexFormatManager* mgr = *(K3D_VertexFormatManager**)((char*)lbl_8054E178 + 0x19E58);
    mgr->SetVertexFormat((K3D_VertexFormat**)((char*)this + 0x48), 0xb);
    return 0xb;
}

// 0x80241E54 FillIndexBuffer (R4 name inferred): writes the quad index pattern into the index stream
// (1, 2 or 4 bytes per index). Layout 2: one quad 0,1,2,2,3,0. Layout 3: a strip of n0c+1 quads
// b,b+1,b+3,b+3,b+2,b (b += 2). Layout 6: one or two (h0c == 1) strips of n10+1 quads b,b+2,b+3,b+3,b+1,b,
// with b skipping one vertex pair between the strips.
extern "C" void fn_80241E54(K3D_EFFects* self) {
    EFStream* s = *self->ib1cc->streams;
    unsigned char* data = s->data;
    switch (self->prim1f6) {
    case 2:
        switch (s->fmt) {
        case 1:
            data[0] = 0; data[1] = 1; data[2] = 2; data[3] = 2; data[4] = 3; data[5] = 0;
            break;
        case 2:
            ((unsigned short*)data)[0] = 0; ((unsigned short*)data)[1] = 1; ((unsigned short*)data)[2] = 2;
            ((unsigned short*)data)[3] = 2; ((unsigned short*)data)[4] = 3; ((unsigned short*)data)[5] = 0;
            break;
        case 4:
            ((unsigned long*)data)[0] = 0; ((unsigned long*)data)[1] = 1; ((unsigned long*)data)[2] = 2;
            ((unsigned long*)data)[3] = 2; ((unsigned long*)data)[4] = 3; ((unsigned long*)data)[5] = 0;
            break;
        }
        break;
    case 3: {
        for (unsigned long i = 0; i <= self->seg1d4->n0c; i++) {
            switch (s->fmt) {
            case 1:
                data[0] = i * 2; data[1] = i * 2 + 1; data[2] = i * 2 + 3;
                data[3] = i * 2 + 3; data[4] = i * 2 + 2; data[5] = i * 2;
                data += 6;
                break;
            case 2:
                ((unsigned short*)data)[0] = i * 2; ((unsigned short*)data)[1] = i * 2 + 1;
                ((unsigned short*)data)[2] = i * 2 + 3; ((unsigned short*)data)[3] = i * 2 + 3;
                ((unsigned short*)data)[4] = i * 2 + 2; ((unsigned short*)data)[5] = i * 2;
                data += 0xc;
                break;
            case 4:
                ((unsigned long*)data)[0] = i * 2; ((unsigned long*)data)[1] = i * 2 + 1;
                ((unsigned long*)data)[2] = i * 2 + 3; ((unsigned long*)data)[3] = i * 2 + 3;
                ((unsigned long*)data)[4] = i * 2 + 2; ((unsigned long*)data)[5] = i * 2;
                data += 0x18;
                break;
            }
        }
        break;
    }
    case 6: {
        unsigned long base = 0;
        unsigned long sides = (self->seg1d4->h0c == 1) + 1;
        for (unsigned long k = 0; k < sides; k++) {
            for (unsigned long i = 0; i <= self->seg1d4->n10; i++) {
                switch (s->fmt) {
                case 1:
                    data[0] = base; data[1] = base + 2; data[2] = base + 3;
                    data[3] = base + 3; data[4] = base + 1; data[5] = base;
                    data += 6;
                    break;
                case 2:
                    ((unsigned short*)data)[0] = base; ((unsigned short*)data)[1] = base + 2;
                    ((unsigned short*)data)[2] = base + 3; ((unsigned short*)data)[3] = base + 3;
                    ((unsigned short*)data)[4] = base + 1; ((unsigned short*)data)[5] = base;
                    data += 0xc;
                    break;
                case 4:
                    ((unsigned long*)data)[0] = base; ((unsigned long*)data)[1] = base + 2;
                    ((unsigned long*)data)[2] = base + 3; ((unsigned long*)data)[3] = base + 3;
                    ((unsigned long*)data)[4] = base + 1; ((unsigned long*)data)[5] = base;
                    data += 0x18;
                    break;
                }
                base += 2;
            }
            base += 2;
        }
        break;
    }
    }
}

// 0x80242124 CreateBuffers: vertex buffer (dynamic or static, 0x18 bytes per vertex), a 4-byte material
// index table and the index-buffer object (1- or 2-byte indices); layout 4 uses fn_802768A4, the others
// are filled by fn_80241E54. Returns false when already created or empty.
bool K3D_EFFects::CreateBuffers() {
    unsigned long count = n1e4;
    if (count == 0) return false;
    if (idx1d0 != 0) return false;
    if (ib1cc != 0) return false;
    unsigned long size = count * 0x18;
    if (vb20 == 0) {
        unsigned char m = mode1d8;
        if (m == 2) {
            vb20 = fn_80276FD4(*(void**)((char*)lbl_8054E178 + 0x8e0));
        } else if (m == 1) {
            vb20 = ((K3D_VertexBufferManager_WII*)*(void**)((char*)lbl_8054E178 + 0x8e0))->CreateStatic(size, 0);
        }
    }
    EFHeap* hp = (EFHeap*)fn_80007368(lbl_804A807C);
    idx1d0 = (EFIdx*)fn_800400DC(lbl_804A807C, 4, hp->w24);
    memset(idx1d0, 0, 4);
    hp = (EFHeap*)fn_80007368(lbl_804A807C);
    void* o = fn_800400DC(lbl_804A807C, 0x2c, hp->w24);
    if (o) o = fn_80275D18(o, 1, 1, 0);
    ib1cc = (EFFmt*)o;
    unsigned long fmt = (n1e8 < 0x100) ? 1 : 2;
    ib1cc->b14 = 0;
    if (prim1f6 == 4) {
        fn_802768A4(ib1cc, 0, n1e8, fmt, -1, 0);
    } else {
        ((EFFmt_vt*)ib1cc)->f3(0, n1e8, fmt, -1, 0);
        fn_80241E54(this);
    }
    return true;
}

// 0x802422B8 Duplicate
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
    EF_PTR(dst, 0x14) = ((EFBV*)sbv)->Clone();
    dst->InitVisualInstance();
    EF_U8(dst, 0x119) = EF_U8(this, 0x119);
    EF_U8(dst, 0x11e) = EF_U8(this, 0x11e);
    EF_U32(dst, 0x5c) = EF_U32(this, 0x5c);
    dst->CreateBuffers();
}

// 0x80242360 InitVisualInstance
void K3D_EFFects::InitVisualInstance() {
    ((K3D_VisualInstance*)vi4c)->ForceUseFirstRLI();
    ((K3D_GraphicInstance*)vi4c)->SetMatrix(MTH_gt_TrMatrixIdentity);
    ((K3D_GraphicInstance*)vi4c)->SetBV(bv14);
    if (fmt194 == 0) {
        K3D_VertexFormatManager* mgr = *(K3D_VertexFormatManager**)((char*)lbl_8054E178 + 0x19E58);
        fmt194 = mgr->GetVertexFormat(0xb);
    }
}

// 0x802423D0 Reinit: rebuild the buffers, then store the virtual (+0x4c) result in the visual instance.
void K3D_EFFects::Reinit(K3D_VisualInstance* vi) {
    if (*(void**)((char*)vi + 0xc0)) fn_8022ABB4(*(void**)((char*)vi + 0xc0));
    Clear();
    DestroyBuffers();
    fn_802448A4(this);
    CreateBuffers();
    if (idx1d0) idx1d0->idx = h1f4;
    long r = ((EFVis_vt*)this)->f17(0, 0);
    *(long*)((char*)vi + 0x10) = r;
}

// 0x80242464 Clear: reset the index object and the vertex-buffer write mask (keeps the top 2 bits).
void K3D_EFFects::Clear() {
    EFFmt* a = ib1cc;
    if (a && a->h10) fn_802762D4(a);
    if ((mode1d8 == 1 || mode1d8 == 2) && vb20) {
        unsigned long* w = (unsigned long*)((char*)vb20 + 0x1c);
        *w = (*w & 0xC0000000) | 0x3FFFFFFF;
    }
}

// 0x802424E0-0x802424F8: K3D_visual virtual stubs that return 0.
extern "C" long fn_802424E0() { return 0; }
extern "C" long fn_802424E8() { return 0; }
extern "C" long fn_802424F0() { return 0; }
extern "C" long fn_802424F8() { return 0; }
