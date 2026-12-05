// K3D sector code at 0x802173F4-0x80217BD4: K3D_Sub_Sector link lists, K3D_Sector_Simple wrappers,
// K3D_VisibilityManager visibility pass (lbl_8054E090), the K3D_S render-state helpers (RSBlend,
// RSDepthFunc, RSDepthApplyAlways on lbl_8054E178) and the pass setup fn_802177AC.
#include "LyN/lyn.h"

struct K3D_Portal;
struct K3D_Sector;
struct K3D_Sub_Sector;
struct K3D_GraphicInstance;
struct K3D_Object_Link_Surface;
struct K3D_FastOccluder;
struct K3D_RenderListPool;
struct BV_GraphicRegion;
struct K3D_VisibilityManager;
struct K3D_S;

extern char lbl_804A807C[0x480];            // K3D heap manager (see render_80229E98.cpp)
extern K3D_S* lbl_8054E178;                 // K3D video/render root
extern K3D_VisibilityManager* lbl_8054E090; // visibility manager (stamp at +0x20)
extern unsigned long* lbl_8054E1C8;         // render-state cache (+0x1D4 compared with K3D_S::u1AE0C)

extern "C" void fn_800403C4(void* heap, void* p);                                  // free
extern "C" void fn_8003DF10(void* base, unsigned long n, unsigned long size, int (*cmp)(const void*, const void*));
int i_InstanceSortCallback(const void* a, const void* b);
extern "C" void fn_80217008(K3D_Sub_Sector* sub, K3D_FastOccluder* occ);           // RemoveOccluder body
extern "C" void fn_80217E9C(void* self);                                           // reads self+0x5C
extern "C" void fn_8020A740(unsigned char a, long b, unsigned char c);                               // RS depth apply
extern "C" void fn_8020A71C(unsigned long* p, unsigned long* q);
extern "C" void fn_80340080(unsigned long* p);
extern "C" void fn_8029B41C(K3D_S* s, void* a);
extern "C" void fn_80006778(long a, float f1, float f2, float f3, float f4);

enum GXBlendMode { GX_BM_NONE = 0, GX_BM_BLEND = 1, GX_BM_LOGIC = 2, GX_BM_SUBTRACT = 3 };
enum GXBlendFactor {
    GX_BL_ZERO = 0, GX_BL_ONE = 1, GX_BL_SRCCLR = 2, GX_BL_INVSRCCLR = 3,
    GX_BL_SRCALPHA = 4, GX_BL_INVSRCALPHA = 5, GX_BL_DSTALPHA = 6, GX_BL_INVDSTALPHA = 7
};
enum GXLogicOp { GX_LO_CLEAR = 0, GX_LO_AND, GX_LO_REVAND, GX_LO_COPY, GX_LO_INVAND, GX_LO_NOOP,
                 GX_LO_XOR, GX_LO_OR, GX_LO_NOR, GX_LO_EQUIV, GX_LO_INV, GX_LO_REVOR,
                 GX_LO_INVCOPY, GX_LO_INVOR, GX_LO_NAND, GX_LO_SET };
extern "C" void WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
    GXBlendMode mode, GXBlendFactor src, GXBlendFactor dst, GXLogicOp op);

enum K3D_RS_AlphaBlend { K3D_RS_AlphaBlend_0 = 0, K3D_RS_AlphaBlend_27 = 27 };

// Sector link: {sector, portal}, 8 bytes per element.
struct K3D_Sector_Link {
    K3D_Sector* sector;     // +0
    K3D_Portal* portal;     // +4
};

template <class T, class U, int N>
struct TOOvector {
    T* data;                // +0
    unsigned long count;    // +4
    void RemoveAt(U index);
};

struct K3D_Portal {
    void GoToSectorThroughPortal(const BV_GraphicRegion* r, K3D_Sector* sector,
                                 K3D_FastOccluder** occ, unsigned int n);
};

struct K3D_Sub_Sector {
    K3D_Sub_Sector();
    ~K3D_Sub_Sector();
    void** inst_data;                                   // +0x00 (instance array, 4-byte elements)
    unsigned long inst_count;                           // +0x04
    char pad08[0x10];                                   // +0x08..0x17
    TOOvector<K3D_Sector_Link, unsigned long, 0> links; // +0x18 (data, count)
    char pad20[0x8];                                    // +0x20..0x27
    unsigned short occ_src;                             // +0x28 (read by ProcessVisibility as sector +0x48)

    void AddObjectInstance(K3D_GraphicInstance* gi);
    void RemoveObjectInstance(K3D_GraphicInstance* gi);
    void UnlinkAllObjectInstance();
    void UpdateInstanceSorting(K3D_GraphicInstance* gi);
    void AddOccluder(K3D_FastOccluder* occ);
    void AddSectorLink(K3D_Sector* sector, K3D_Portal* portal);
    void RemoveSectorLink(K3D_Sector* sector);
    void RemoveSectorLink(K3D_Portal* portal);
    void GetAllGraphicInstances(K3D_RenderListPool* pool);
    void ComputeOccluders(BV_GraphicRegion* r, K3D_FastOccluder** occ, unsigned int& n);
};

// Base sector: 0x20 bytes; the sub-sector object of K3D_Sector_Simple sits at +0x20.
struct K3D_Sector {
    K3D_Sector(unsigned short id);
    virtual ~K3D_Sector();
    char pad04[0x8];
    unsigned char b0C;                  // +0x0C: visibility flag
    char pad0D[0x2];
    unsigned char b0F;                  // +0x0F: a linked sector is skipped when this is set
    char pad10[0x10];

    void AddDirectSectorLink(K3D_Sector* sector);
    void RemoveDirectSectorLink(K3D_Sector* sector);
    void ProcessDirectSectorLinks(BV_GraphicRegion* r);
};

class K3D_Sector_Simple : public K3D_Sector {
public:
    K3D_Sector_Simple(unsigned short id);
    virtual ~K3D_Sector_Simple();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    long po_AddObjectInstance(K3D_GraphicInstance* gi);
    void AddSectorLink(K3D_Sector* sector, K3D_Portal* portal);
    void RemoveSectorLink(K3D_Sector* sector);
    void SortInstances();
    void ProcessVisibility(BV_GraphicRegion* r, unsigned long doDirect);
    void ProcessFullVisibility(BV_GraphicRegion* r);

    K3D_Sub_Sector sub;                 // +0x20
};

struct K3D_VisibilityManager {
    char pad0[0x20];
    unsigned long stamp;                // +0x20
    void AddVisibleSubSector(K3D_Sub_Sector* sub, BV_GraphicRegion* r);
    void PostProcessOccluders(K3D_FastOccluder** occ, unsigned int& n);
    void AddObjectOccluders(unsigned int src, K3D_FastOccluder** occ, unsigned int mask);
};

struct K3D_S {
    void RSBlend(K3D_RS_AlphaBlend mode);
    void RSDepthFunc(long func);
    void RSDepthApplyAlways();
    void RSFogged(unsigned long v);
    char pad0[0x418];
    unsigned long u418;                 // +0x418
    char pad41c[0x5BC - 0x41C];
    unsigned long u5BC;                 // +0x5BC
    char pad5c0[0x1AE0C - 0x5C0];
    unsigned long u1AE0C;               // +0x1AE0C
    char pad1ae10[0x1AE28 - 0x1AE10];
    unsigned long u1AE28;               // +0x1AE28 (dirty flag)
    unsigned long u1AE2C;               // +0x1AE2C
    unsigned long u1AE30;               // +0x1AE30
    unsigned long u1AE34;               // +0x1AE34 (depth func code)
};

// Pass object: flags at +0x5C / +0x60.
struct K3D_Pass_ {
    char pad0[0x5C];
    unsigned long f5C;
    unsigned long f60;
};

// Cache record: +0x00 flag, +0x1D4 compared with K3D_S::u1AE0C.
struct K3D_Blend_Cache_ {
    unsigned long f0;
    char pad4[0x1D4 - 4];
    unsigned long f1D4;
};

// Interface with the virtual call at vtable offset 0x38 (slot 12).
struct K3D_Virt_ {
    virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14();
    virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24();
    virtual void vf28(); virtual void vf2c(); virtual void vf30(); virtual void vf34();
    virtual void vf38(long a, long b);
};

struct K3D_Flag4_ {
    unsigned long f0;
    unsigned long f4;
};

void K3D_Sub_Sector::RemoveSectorLink(K3D_Portal* portal) {
    unsigned long i = 0;
    while (i < links.count) {
        if (links.data[i].portal == portal) {
            links.RemoveAt(i);
        } else {
            i++;
        }
    }
}

K3D_Sector_Simple::K3D_Sector_Simple(unsigned short id) : K3D_Sector(id) {}

K3D_Sector_Simple::~K3D_Sector_Simple() {}

long K3D_Sector_Simple::po_AddObjectInstance(K3D_GraphicInstance* gi) {
    sub.AddObjectInstance(gi);
    return 0;
}

// Wrappers: `addi r3,r3,0x20` then a tail call into the sub-sector.
extern "C" void fn_80217540(K3D_Sector_Simple* self, K3D_GraphicInstance* gi, K3D_Object_Link_Surface* link) {
    self->sub.RemoveObjectInstance(gi);
}

extern "C" void fn_80217548(K3D_Sector_Simple* self) {
    self->sub.UnlinkAllObjectInstance();
}

extern "C" void fn_80217550(K3D_Sector_Simple* self, K3D_GraphicInstance* gi, K3D_Object_Link_Surface* link) {
    self->sub.UpdateInstanceSorting(gi);
}

extern "C" void fn_80217558(K3D_Sector_Simple* self, K3D_FastOccluder* occ) {
    self->sub.AddOccluder(occ);
}

extern "C" void fn_80217560(K3D_Sector_Simple* self, K3D_FastOccluder* occ) {
    fn_80217008(&self->sub, occ);
}

void K3D_Sector_Simple::AddSectorLink(K3D_Sector* sector, K3D_Portal* portal) {
    if (portal != 0) {
        sub.AddSectorLink(sector, portal);
    } else {
        AddDirectSectorLink(sector);
    }
}

void K3D_Sector_Simple::RemoveSectorLink(K3D_Sector* sector) {
    RemoveDirectSectorLink(sector);
    sub.RemoveSectorLink(sector);
}

extern "C" void fn_802175B8(K3D_Sector_Simple* self, K3D_Portal* portal) {
    self->sub.RemoveSectorLink(portal);
}

extern "C" void fn_802175C0(K3D_Sector_Simple* self, K3D_RenderListPool* pool) {
    self->sub.GetAllGraphicInstances(pool);
}

void K3D_Sector_Simple::SortInstances() {
    fn_8003DF10(sub.inst_data, sub.inst_count, 4, i_InstanceSortCallback);
}

void K3D_Sector_Simple::ProcessVisibility(BV_GraphicRegion* r, unsigned long doDirect) {
    K3D_FastOccluder* occ[27];
    unsigned int sp8;
    sp8 = 0;
    K3D_VisibilityManager* m = lbl_8054E090;
    m->stamp = m->stamp + 1;
    if ((long)m->stamp == 0) {
        m->stamp = 1;
    }
    sub.ComputeOccluders(r, occ, sp8);
    lbl_8054E090->PostProcessOccluders(occ, sp8);
    lbl_8054E090->AddVisibleSubSector(&sub, r);
    if (b0C != 0) {
        unsigned int lvl = (sp8 > 2) ? 2 : sp8;
        lbl_8054E090->AddObjectOccluders(sub.occ_src, occ, (1u << lvl) - 1);
    }
    unsigned long i = 0;
    while (i < sub.links.count) {
        K3D_Sector_Link* e = &sub.links.data[i];
        if (e->sector->b0F == 0) {
            e->portal->GoToSectorThroughPortal(r, e->sector, occ, sp8);
        }
        i++;
    }
    if (doDirect != 0) {
        ProcessDirectSectorLinks(r);
    }
}

void K3D_Sector_Simple::ProcessFullVisibility(BV_GraphicRegion* r) {
    lbl_8054E090->AddVisibleSubSector(&sub, r);
}

extern "C" void fn_80217724(K3D_Sector_Simple* self) {
}

// Derived renderer object: base ctor __ct__12K3D_rendererFUl(this, -1), then the derived vptr and fields.
extern char lbl_8045F040[];                 // derived vtable
extern "C" void __ct__12K3D_rendererFUl(void* self, unsigned long mask);

struct K3D_renderer_Raw_ {
    void* vptr;                         // +0x00
    char pad04[0x4];
    unsigned long w08;
    unsigned long w0c;
    unsigned long w10;
    char pad14[0x45 - 0x14];
    unsigned char b45[6];               // +0x45..0x4A
};

extern "C" void* fn_80217728(void* self) {
    K3D_renderer_Raw_* r = (K3D_renderer_Raw_*)self;
    __ct__12K3D_rendererFUl(self, 0xffffffff);
    r->vptr = lbl_8045F040;
    r->b45[0] = 0; r->b45[1] = 0; r->b45[2] = 0; r->b45[3] = 0; r->b45[4] = 0; r->b45[5] = 0;
    r->w08 = 0x11;
    r->w0c = 0x11;
    r->w10 = 0x64801002;
    return self;
}

extern "C" long fn_8021779C(K3D_Flag4_* self) {
    self->f4 = 1;
    return 1;
}

// NONMATCHING: 97.6% register reuse of lbl_8054E178 around the 5BC/1AE0C block differs (one reload)
// Render-state setup for a pass: alpha-blend path (f5C set) or the opaque/subtract path.
extern float lbl_8054F060;                  // 0.0f
extern "C" void fn_802177AC(K3D_Pass_* arg0) {
    unsigned long spC;
    unsigned int sp8;
    fn_80217E9C(arg0);
    if (arg0->f5C != 0) {
        lbl_8054E178->RSBlend((K3D_RS_AlphaBlend)1);
        K3D_S* k = lbl_8054E178;
        k->u1AE30 = 0;
        k->u1AE28 = 1;
        lbl_8054E178->RSDepthFunc(2);
        k = lbl_8054E178;
        k->u1AE2C = 1;
        k->u1AE28 = 1;
        lbl_8054E178->RSDepthApplyAlways();
        k = lbl_8054E178;
        k->u418 = k->u418 | 0x10;
        lbl_8054E178->RSFogged(1);
        k = lbl_8054E178;
        unsigned long t = k->u5BC;
        if ((t & 1) != 0 && t != 1) {
            k->u5BC = 1;
            unsigned long v = k->u1AE0C;
            spC = v;
            K3D_Blend_Cache_* c = (K3D_Blend_Cache_*)lbl_8054E1C8;
            if (c->f1D4 != v || c->f0 != 0) {
                sp8 = v;
                fn_80340080((unsigned long*)&sp8);
                fn_8020A71C(&c->f1D4, &spC);
            }
        }
    } else {
        if (arg0->f60 != 0) {
            WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
                GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
        } else {
            lbl_8054E178->RSBlend((K3D_RS_AlphaBlend)5);
        }
        K3D_S* k = lbl_8054E178;
        k->u1AE30 = 0;
        k->u1AE28 = 1;
        k->u1AE2C = 1;
        k->u1AE28 = 1;
        k = lbl_8054E178;
        k->RSDepthFunc(4);
        lbl_8054E178->RSDepthApplyAlways();
        fn_80006778(0, lbl_8054F060, lbl_8054F060, lbl_8054F060, lbl_8054F060);
    }
}

// Blend state table: jump table jumptable_8045EFD0 (index = mode, 0..27; unlisted indices use default).
void K3D_S::RSBlend(K3D_RS_AlphaBlend mode) {
    switch (mode) {
    case 1:
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
            GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        break;
    case 2:
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
            GX_BM_BLEND, GX_BL_ONE, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        break;
    case 5:
    case 27:
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
            GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
        break;
    case 14:
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
            GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
        break;
    case 6:
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
            GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVSRCCLR, GX_LO_CLEAR);
        break;
    case 11:
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
            GX_BM_BLEND, GX_BL_ZERO, GX_BL_SRCCLR, GX_LO_CLEAR);
        break;
    case 12:
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
            GX_BM_BLEND, GX_BL_ZERO, GX_BL_SRCALPHA, GX_LO_CLEAR);
        break;
    case 13:
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
            GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        break;
    case 7:
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
            GX_BM_BLEND, GX_BL_INVSRCALPHA, GX_BL_SRCALPHA, GX_LO_CLEAR);
        break;
    case 8:
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
            GX_BM_BLEND, GX_BL_ONE, GX_BL_SRCALPHA, GX_LO_CLEAR);
        break;
    case 17:
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
            GX_BM_BLEND, GX_BL_ONE, GX_BL_INVSRCCLR, GX_LO_CLEAR);
        break;
    case 3:
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
            GX_BM_BLEND, GX_BL_DSTALPHA, GX_BL_INVDSTALPHA, GX_LO_CLEAR);
        break;
    default:
        WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(
            GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        break;
    }
}

void K3D_S::RSDepthFunc(long func) {
    switch (func) {
    case 0:
        u1AE34 = 7;
        break;
    case 1:
        u1AE34 = 6;
        break;
    case 2:
        u1AE34 = 3;
        break;
    case 3:
        u1AE34 = 2;
        break;
    case 4:
        u1AE34 = 4;
        break;
    case 5:
        u1AE34 = 1;
        break;
    }
    u1AE28 = 1;
}

// NONMATCHING: 81.6% the compiler computes the (u1AE2C != 0) argument first, the target computes the bool args right to left
void K3D_S::RSDepthApplyAlways() {
    if (u1AE2C == 0 && u1AE30 != 0) {
        fn_8020A740(1, 7, 1);
    } else {
        fn_8020A740(u1AE2C != 0, u1AE34, u1AE30 != 0);
    }
    u1AE28 = 0;
}

extern "C" void fn_80217B80() {
}

// Virtual call through vtable slot 12 (0x38) with (arg, 0), then K3D_S::... on lbl_8054E178.
extern "C" void fn_80217B84(K3D_Virt_* self, void* a, long b) {
    self->vf38(b, 0);
    fn_8029B41C(lbl_8054E178, a);
}
