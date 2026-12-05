// K3D render-target pool (K3D_RenderTargetManager_S, PixFmt_TargetList), K3D_S sampler / fog / vertex-array
// state, WGL array cache, global cross-fade buffer and draw-level dispatch at 0x8029A4CC-0x8029B798.
// Layout notes: manager +0x74 = head of PixFmt_TargetList chain; list record {u16 count, u16 cap, u8 fmt,
// entries*, next*} (0x10 bytes); entry = 8 bytes {K3D_texture* tex, word used (top byte = in-use flag)};
// K3D_texture {+0 flags, +4 GX data/texobj word, +8 w, +0xA h, +0x11/+0x12 wrap bytes, +0x20 tlut}.
// K3D_S offsets used here: +0x104 sector, +0x410/+0x420/+0x424 geometry state, +0x418 flags, +0x42C/+0x450
// misc, +0x5BC fog-on, +0x8E0 state block, +0x8E4 draw-object list, +0x1ADDC/+0x1ADD8 cross-fade slot/counter,
// +0x1ADF0 default texobj, +0x1AE0C fog colour, +0x1AE28..+0x1AE34 2D prepare state, +0x1AF58 matrix,
// +0x1AF8C..+0x1AF9C vertex index slots, +0x1AFCC buffer table, +0x1AFE0 locked buffer, +0x1B050/+0x1B058 tev data.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

// placement new (the -O4 code null-checks the returned pointer before the constructor call)
inline void* operator new(unsigned long, void* p) { return p; }

struct K3D_tt_Fog_ { unsigned long f0; char p4[8]; unsigned long color; };      // color at +0xC
struct K3D_tt_ViewPoint { char p0[0x114]; float f114; };
struct K3D_VertexFormat;
struct K3D_IndexBufferSet;
struct K3D_VertexBuffer;
struct K3D_material_atomic;

enum K3D_RS_AlphaBlend { K3D_RS_AB0, K3D_RS_AB1, K3D_RS_AB2, K3D_RS_AB3, K3D_RS_AB4, K3D_RS_AB5, K3D_RS_AB6 };
enum _GXAttr { _GX_ATTR_NONE = 0 };
enum _GXTexFmt { _GX_TEXFMT_NONE = 0 };

class K3D_texture {
public:
    K3D_texture();
    unsigned long f0;            // +0x00 flags (bits 0x800 / 0x200000 compared)
    unsigned long f4;            // +0x04 GX texobj / data word
    unsigned short w8;           // +0x08
    unsigned short h10;          // +0x0A
    char p0C[0x11 - 0x0C];
    unsigned char b11;           // +0x11 (ucC)
    unsigned char b12;           // +0x12 (ucD)
    char p13[0x20 - 0x13];
    void* f20;                   // +0x20 tlut object
};

class AFX_S_External {
public:
    unsigned long u32_LockBuffer(unsigned long a, unsigned short w, unsigned short h, _GXTexFmt fmt);
    long b_IsBufferLocked(unsigned long lock);
    void UnlockBuffer(unsigned long lock);
    void RetreiveEFB(unsigned long lock, unsigned char a, unsigned long b, _GXTexFmt fmt, unsigned long c, unsigned long d);
};

class K3D_S {
public:
    void RSFogged(unsigned long on);
    void RSBlend(K3D_RS_AlphaBlend b);
    void RSFog(K3D_RS_AlphaBlend b);
    unsigned long AFX_u32_ExternalGetTypeIdx(unsigned long slot);
    long AFX_b_ExternalInit(unsigned long slot);
    void RSSetFogParams(K3D_tt_Fog_* fog);
    void SetSampler(K3D_texture* tex, unsigned long slot);
    void SetSamplerBind(unsigned long obj, unsigned long slot, unsigned char s, unsigned char t);
    void SetSamplerBindAddressing(unsigned long obj, unsigned char s, unsigned char t);
    void RSPrepare2D(unsigned long a, unsigned long b, unsigned long c);
    void SetGeometry(K3D_VertexFormat* vf, K3D_IndexBufferSet* ibs, K3D_VertexBuffer** vbs, unsigned long flags);
    void VP_SetGlobalCrossFade(K3D_tt_ViewPoint* vp);
    void VP_GlobalCrossFadeApply();
};

class K3D_RenderTargetManager_S {
public:
    struct PixFmt_Entry;
    class PixFmt_TargetList {
    public:
        PixFmt_TargetList(unsigned char f);
        ~PixFmt_TargetList();
        void po_AddRenderTarget(K3D_texture* tex);
        PixFmt_Entry* po_FindUnusedRenderTarget(unsigned short w, unsigned short h, unsigned long flags);
        PixFmt_Entry* po_FindUsedRenderTarget(K3D_texture* tex);
        unsigned short count;        // +0x0
        unsigned short cap;          // +0x2
        unsigned char fmt;           // +0x4
        PixFmt_Entry* entries;       // +0x8
        PixFmt_TargetList* next;     // +0xC
    };
    void AllocRenderTarget(unsigned short n, unsigned short w, unsigned short h, unsigned char fmt, unsigned long flags);
    PixFmt_TargetList* po_FindTargetList(unsigned char fmt);
    PixFmt_TargetList* po_CreateTargetList(unsigned char fmt);
    char p0[0x74];
    PixFmt_TargetList* head;         // +0x74
};

struct K3D_RenderTargetManager_S::PixFmt_Entry { K3D_texture* tex; unsigned long used; };

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern char* lbl_8054E1C8;                       // render-state block (WGL cache at +0x134 / +0x19C, dirty word +0)
extern K3D_S* lbl_8054E178;                      // K3D video/render root
extern void* lbl_8054E218;                       // last fog block
extern unsigned char lbl_8054E21C;               // static texture initialised flag
extern K3D_texture lbl_804C1EA8;                 // static texture object used by SetSamplerBind

void WGL_DrawLevel_Generic(unsigned long);
void WGL_DrawLevel_Stitch(unsigned long);
void WGL_SetColorUpdate(unsigned char);
void WGL_SetAlphaUpdate(unsigned char);
void WGL_SetFogColor(unsigned long c);
void WGL_SetArray(_GXAttr attr, void* p, unsigned char stride);

extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_80007368(void* heap);
extern "C" unsigned long fn_8033E750(void* data);
extern "C" unsigned long fn_8033EAE0(void* tlut);
extern "C" K3D_texture* fn_8029A1CC(void* self, unsigned short w, unsigned short h, unsigned char fmt, unsigned long flags);
extern "C" void fn_8020AD6C(long);
extern "C" void fn_8020B190(long, long, long, long, long);
extern "C" void fn_8020B248(long);
extern "C" void fn_80006778(long, float, float, float, float);
extern "C" void fn_80340080(unsigned long* p);
extern "C" void fn_8020A71C(unsigned long* p, unsigned long* q);

extern "C" void GXLoadTlut(void* tlut, unsigned long name);
extern "C" unsigned long GXGetTexObjTlut(void* obj);
extern "C" void GXGetTexObjAll(void* obj, void** img, unsigned short* w, unsigned short* h, unsigned char* fmt,
                               unsigned long* wrapS, unsigned long* wrapT, unsigned char* mip);
extern "C" void GXInitTexObjCI(void* obj, void* img, unsigned long w, unsigned long h, unsigned long fmt,
                               unsigned long wrapS, unsigned long wrapT, unsigned long mip, unsigned long tlut);
extern "C" void GXLoadTexObj(void* obj, unsigned long slot);
extern "C" unsigned long GXGetTexObjWrapS(void* obj);
extern "C" unsigned long GXGetTexObjWrapT(void* obj);
extern "C" void GXInitTexObjWrapMode(void* obj, unsigned long s, unsigned long t);
extern "C" void GXSetArray(unsigned long attr, void* p, unsigned long stride);
extern "C" void GXSetVtxAttrFmt(unsigned long vtxfmt, unsigned long attr, unsigned long cnt, unsigned long fmt, unsigned long frac);
extern "C" void GXLoadPosMtxImm(float* m, unsigned long id);
extern "C" void GXLoadNrmMtxImm(float* m, unsigned long id);
extern "C" void GXLoadTexMtxImm(void* m, unsigned long id, unsigned long type);
extern "C" void GXSetTevKColor(unsigned long id, void* color);
extern "C" void PSMTXConcat(float* a, float* b, float* ab);
extern "C" void PSMTXInvXpose(float* a, float* b);

// virtual slot at byte offset 4*n of an object (vptr at +0)
#define VCALL0(o, n) (((void (*)(void*))((*(void***)(o))[n]))(o))

// ---------------------------------------------------------------------------------------------------------------
// render target pool (K3D_RenderTargetManager_S)
// ---------------------------------------------------------------------------------------------------------------

void K3D_RenderTargetManager_S::AllocRenderTarget(unsigned short n, unsigned short w, unsigned short h,
                                                  unsigned char fmt, unsigned long flags) {
    PixFmt_TargetList* list = po_FindTargetList(fmt);
    if (!list) list = po_CreateTargetList(fmt);
    for (unsigned long i = 0; i < n; i++) {
        K3D_texture* t = fn_8029A1CC(this, w, h, fmt, flags);
        list->po_AddRenderTarget(t);
    }
}

K3D_RenderTargetManager_S::PixFmt_TargetList* K3D_RenderTargetManager_S::po_FindTargetList(unsigned char fmt) {
    PixFmt_TargetList* p = head;
    while (p) {
        if (p->fmt == fmt) return p;
        p = p->next;
    }
    return 0;
}

K3D_RenderTargetManager_S::PixFmt_TargetList* K3D_RenderTargetManager_S::po_CreateTargetList(unsigned char fmt) {
    void* hs = fn_80007368(lbl_804A807C);
    PixFmt_TargetList* p = new (fn_800400DC(lbl_804A807C, 0x10, FLD(unsigned long, hs, 0x24))) PixFmt_TargetList(fmt);
    p->next = head;
    head = p;
    return p;
}

K3D_RenderTargetManager_S::PixFmt_TargetList::PixFmt_TargetList(unsigned char f) {
    count = 0;
    cap = 0;
    fmt = f;
    entries = 0;
    next = 0;
}

// The deleting variant (free of this) is generated by the compiler from the hidden flag argument.
// NONMATCHING: 89.8% the hidden delete flag (self free) is not expressible; chained delete is an explicit dtor+free
K3D_RenderTargetManager_S::PixFmt_TargetList::~PixFmt_TargetList() {
    for (unsigned long i = 0; i < count; i++) {
        K3D_texture* t = entries[i].tex;
        unsigned long data = t->f4;
        if (data) {
            fn_800403C4(lbl_804A807C, (void*)((unsigned long)fn_8033E750((void*)data) + 0x80000000UL));
            fn_800403C4(lbl_804A807C, (void*)data);
        }
        t->f4 = 0;
        fn_800403C4(lbl_804A807C, t);
    }
    fn_800403C4(lbl_804A807C, entries);
    if (next) {
        next->~PixFmt_TargetList();
        fn_800403C4(lbl_804A807C, next);
    }
}

// NONMATCHING: 88.1% count/cap load order and realloc argument scheduling differ
void K3D_RenderTargetManager_S::PixFmt_TargetList::po_AddRenderTarget(K3D_texture* tex) {
    unsigned short n0 = count;
    unsigned short cp = cap;
    if (n0 == cp) {
        cap = (unsigned short)(cp + 1);
        entries = (PixFmt_Entry*)fn_800404E8(lbl_804A807C, entries, (unsigned long)cap << 3);
    }
    unsigned long idx = count;
    count = (unsigned short)(idx + 1);
    PixFmt_Entry* e = &entries[idx];
    e->tex = tex;
    *(unsigned char*)&e->used = 0;
}

K3D_RenderTargetManager_S::PixFmt_Entry* K3D_RenderTargetManager_S::PixFmt_TargetList::po_FindUnusedRenderTarget(
    unsigned short w, unsigned short h, unsigned long flags) {
    unsigned long want = (flags & 0x800) | (flags & 0x200000);
    for (unsigned long i = 0; i < count; i++) {
        PixFmt_Entry* e = &entries[i];
        if (*(unsigned char*)&e->used == 0) {
            if (e->tex->w8 == w && e->tex->h10 == h) {
                unsigned long f = e->tex->f0;
                if (((f & 0x800) | (f & 0x200000)) == want) return e;
            }
        }
    }
    return 0;
}

K3D_RenderTargetManager_S::PixFmt_Entry* K3D_RenderTargetManager_S::PixFmt_TargetList::po_FindUsedRenderTarget(
    K3D_texture* tex) {
    for (unsigned long i = 0; i < count; i++) {
        PixFmt_Entry* e = &entries[i];
        if (*(unsigned char*)&e->used != 0 && e->tex == tex) return e;
    }
    return 0;
}

// Empty bodies below are the exact 'blr' functions of the target (called from other translation units).
extern "C" void fn_8029A84C() {}
extern "C" void fn_8029A850() {}

// ---------------------------------------------------------------------------------------------------------------
// fog
// ---------------------------------------------------------------------------------------------------------------

void K3D_S::RSSetFogParams(K3D_tt_Fog_* fog) {
    lbl_8054E218 = fog;
    if (fog->f0 & 1) {
        FLD(unsigned long, this, 0x5BC) = 1;
        RSFogged(1);
        unsigned long c = fog->color;
        FLD(unsigned long, this, 0x1AE0C) = c;
        FLD(unsigned long, this, 0x1AE10) = 0;
        WGL_SetFogColor(c);
    } else {
        FLD(unsigned long, this, 0x5BC) = 0;
        fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}

void WGL_SetFogColor(unsigned long c) {
    unsigned long arg = c;
    char* st = lbl_8054E1C8;
    if (*(unsigned long*)(st + 0x1D4) != c || *(unsigned long*)st != 0) {
        unsigned long t = c;
        fn_80340080(&t);
        fn_8020A71C((unsigned long*)(st + 0x1D4), &arg);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// texture sampler binding
// ---------------------------------------------------------------------------------------------------------------

// NONMATCHING: 49.5% logic follows the asm; GX out-parameter stack layout and register allocation differ
void K3D_S::SetSampler(K3D_texture* tex, unsigned long slot) {
    if (tex && tex->f4) {
        void* texobj = (void*)tex->f4;
        unsigned long tlut = (unsigned long)tex->f20;
        if (tlut != 0xFFFFFFFF && tlut != 0) {
            GXLoadTlut((void*)tlut, slot);
            if (slot != GXGetTexObjTlut(texobj)) {
                void* img;
                unsigned short w, h;
                unsigned char fmtL, mip;
                unsigned long wrapS, wrapT;
                GXGetTexObjAll(texobj, &img, &w, &h, &fmtL, &wrapS, &wrapT, &mip);
                unsigned long f = (fn_8033EAE0(tex->f20) & 0xFFFF) <= 0x10 ? 8 : 9;
                GXInitTexObjCI(texobj, img, w, h, f, wrapS, wrapT, mip, slot);
            }
        }
        GXLoadTexObj(texobj, slot);
    } else {
        unsigned long def = FLD(unsigned long, this, 0x1ADF0);
        if (def) GXLoadTexObj((void*)def, slot);
    }
}

// NONMATCHING: 71.0% static texture init and local stack layout differ
void K3D_S::SetSamplerBind(unsigned long obj, unsigned long slot, unsigned char s, unsigned char t) {
    if (lbl_8054E21C == 0) {
        new (&lbl_804C1EA8) K3D_texture();
        lbl_8054E21C = 1;
    }
    K3D_texture* tex = &lbl_804C1EA8;
    tex->b11 = s;
    tex->b12 = t;
    tex->f4 = obj;
    void* img;
    unsigned short w, h;
    unsigned char fmt, mip;
    unsigned long wrapS, wrapT;
    GXGetTexObjAll((void*)obj, &img, &w, &h, &fmt, &wrapS, &wrapT, &mip);
    SetSamplerBindAddressing(obj, s, t);
    SetSampler(tex, slot);
    if (wrapS != GXGetTexObjWrapS((void*)obj) || wrapT != GXGetTexObjWrapT((void*)obj)) {
        GXInitTexObjWrapMode((void*)obj, wrapS, wrapT);
    }
}

// NONMATCHING: 92.1% switch-to-wrap mapping scheduled differently
void K3D_S::SetSamplerBindAddressing(unsigned long obj, unsigned char s, unsigned char t) {
    unsigned long wS = 0, wT = 0;
    switch (s) {
        case 0: wS = 0; break;
        case 1: wS = 1; break;
        case 2: wS = 2; break;
    }
    switch (t) {
        case 0: wT = 0; break;
        case 1: wT = 1; break;
        case 2: wT = 2; break;
    }
    if (GXGetTexObjWrapS((void*)obj) != wS || GXGetTexObjWrapT((void*)obj) != wT) {
        GXInitTexObjWrapMode((void*)obj, wS, wT);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// 2D pass setup
// ---------------------------------------------------------------------------------------------------------------

// NONMATCHING: 91.1% switch tables and call scheduling differ
void K3D_S::RSPrepare2D(unsigned long a, unsigned long b, unsigned long c) {
    fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_8020AD6C(0);
    FLD(unsigned long, this, 0x1AE2C) = 0;
    FLD(unsigned long, this, 0x1AE30) = 0;
    FLD(unsigned long, this, 0x1AE28) = 1;
    fn_8020B190(7, 0, 1, 7, 0);
    fn_8020B248(1);
    switch (b) {
        case 0: FLD(unsigned long, this, 0x1AE34) = 7; break;
        case 1: FLD(unsigned long, this, 0x1AE34) = 6; break;
        case 2: FLD(unsigned long, this, 0x1AE34) = 3; break;
        case 3: FLD(unsigned long, this, 0x1AE34) = 2; break;
        case 4: FLD(unsigned long, this, 0x1AE34) = 4; break;
        case 5: FLD(unsigned long, this, 0x1AE34) = 1; break;
    }
    FLD(unsigned long, this, 0x1AE28) = 1;
    switch (c & 0x30) {
        case 0x10: WGL_SetColorUpdate(0); WGL_SetAlphaUpdate(1); break;
        case 0x20: WGL_SetColorUpdate(1); WGL_SetAlphaUpdate(0); break;
        case 0x30: WGL_SetColorUpdate(0); WGL_SetAlphaUpdate(0); break;
        default:   WGL_SetColorUpdate(1); WGL_SetAlphaUpdate(1); break;
    }
    if (a & 0x2) {
        RSBlend(K3D_RS_AB1);
        RSFog(K3D_RS_AB1);
    } else if (a & 0x10) {
        RSBlend(K3D_RS_AB5);
        RSFog(K3D_RS_AB5);
    } else if (a & 0x20) {
        RSBlend(K3D_RS_AB6);
        RSFog(K3D_RS_AB6);
    } else {
        RSBlend(K3D_RS_AB0);
        RSFog(K3D_RS_AB0);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// vertex arrays
// ---------------------------------------------------------------------------------------------------------------

// index into the index-buffer set for attribute group 'sh' (value from the high nibble of ibs+0x1C)
#define IBS_SLOT(ibs, sh, out)                                                           \
    do {                                                                                 \
        unsigned long r_ = (FLD(unsigned long, ibs, 0x1C) >> (sh)) & 0xF;               \
        out = (r_ < FLD(unsigned short, ibs, 0x10)) ? ((unsigned long*)FLD(void*, ibs, 0xC))[r_] : 0; \
    } while (0)

// NONMATCHING: 71.4% per-attribute-group code follows the asm; register allocation and scheduling differ
void K3D_S::SetGeometry(K3D_VertexFormat* vf, K3D_IndexBufferSet* ibs, K3D_VertexBuffer** vbs, unsigned long) {
    void* o = FLD(void*, this, 0x8E0);
    FLD(unsigned long, o, 0xC) = FLD(unsigned long, o, 0x8);
    unsigned long vfm = FLD(unsigned long, vf, 0x20);
    unsigned long m = FLD(unsigned long, FLD(void*, this, 0x104), 0x40) & vfm;
    FLD(unsigned long, this, 0x424) = m;
    FLD(unsigned long, this, 0x410) = (unsigned long)ibs;
    m = m | (vfm & 0x600);
    FLD(unsigned long, this, 0x424) = m;
    FLD(unsigned long, this, 0x420) = m;
    VCALL0(ibs, 4);

    const unsigned long w = FLD(unsigned long, vf, 0x18);
    unsigned long idx;

    // attribute 9 (POS)
    void* vb0 = vbs[w >> 28];
    IBS_SLOT(ibs, 28, idx);
    FLD(unsigned long, this, 0x1AF8C) = idx;
    WGL_SetArray((_GXAttr)9, FLD(void*, vb0, 0x28), (FLD(unsigned char, vb0, 0x24) & 1) ? 0 : 0xC);

    // attribute 0xD (TEX0 style)
    unsigned long g1 = (w >> 24) & 0xF;
    if (g1 != 0xF) {
        void* vb1 = vbs[g1];
        IBS_SLOT(ibs, 24, idx);
        FLD(unsigned long, this, 0x1AF90) = idx;
        unsigned long t6;
        if (FLD(unsigned char, vb1, 0x24) & 2) {
            GXSetVtxAttrFmt(6, 0xD, 1, 3, 0xA);
            t6 = 4;
        } else {
            GXSetVtxAttrFmt(6, 0xD, 1, 4, 0);
            t6 = 8;
        }
        void* p1 = (void*)((unsigned long)FLD(void*, vb1, 0x0) + (unsigned long)FLD(void*, vb1, 0x28));
        WGL_SetArray((_GXAttr)0xD, p1, (FLD(unsigned char, vb1, 0x24) & 1) ? 0 : t6);
    } else {
        FLD(unsigned long, this, 0x1AF90) = 0;
        FLD(unsigned long, this, 0x1AF94) = 0;
    }

    // attribute 0xE (TEX1 style)
    unsigned long g2 = (w >> 20) & 0xF;
    if (g2 != 0xF) {
        void* vb2 = vbs[g2];
        IBS_SLOT(ibs, 20, idx);
        FLD(unsigned long, this, 0x1AF94) = idx;
        unsigned long t6;
        if (FLD(unsigned char, vb2, 0x24) & 2) {
            GXSetVtxAttrFmt(6, 0xE, 1, 3, 0xA);
            t6 = 4;
        } else {
            GXSetVtxAttrFmt(6, 0xE, 1, 4, 0);
            t6 = 8;
        }
        void* p2 = (void*)((unsigned long)FLD(void*, vb2, 0x4) + (unsigned long)FLD(void*, vb2, 0x28));
        WGL_SetArray((_GXAttr)0xE, p2, (FLD(unsigned char, vb2, 0x24) & 1) ? 0 : t6);
    } else {
        FLD(unsigned long, this, 0x1AF94) = 0;
    }

    // attribute 0xB (CLR0)
    unsigned long g3 = (w >> 12) & 0xF;
    if (g3 != 0xF) {
        void* vb3 = vbs[g3];
        IBS_SLOT(ibs, 12, idx);
        FLD(unsigned long, this, 0x1AF98) = idx;
        void* p3 = (void*)((unsigned long)FLD(void*, vb3, 0x8) + (unsigned long)FLD(void*, vb3, 0x28));
        WGL_SetArray((_GXAttr)0xB, p3, (FLD(unsigned char, vb3, 0x24) & 1) ? 0 : 4);
    } else {
        FLD(unsigned long, this, 0x1AF98) = 0;
    }

    // attribute 0xC (CLR1)
    unsigned long g4 = (w >> 8) & 0xF;
    if (g4 != 0xF) {
        void* vb4 = vbs[g4];
        IBS_SLOT(ibs, 8, idx);
        FLD(unsigned long, this, 0x1AF9C) = idx;
        void* p4 = (void*)((unsigned long)FLD(void*, vb4, 0xC) + (unsigned long)FLD(void*, vb4, 0x28));
        WGL_SetArray((_GXAttr)0xC, p4, (FLD(unsigned char, vb4, 0x24) & 1) ? 0 : 4);
    } else {
        FLD(unsigned long, this, 0x1AF9C) = 0;
    }

    // attributes 0x15 / 0x16 / 0x17 (NBT style)
    unsigned long g5 = (w >> 4) & 0xF;
    if (g5 != 0xF) {
        void* vb5 = vbs[g5];
        WGL_SetArray((_GXAttr)0x15, FLD(void*, vb5, 0x28), (FLD(unsigned char, vb5, 0x24) & 1) ? 0 : 0x30);
        void* vb6 = vbs[w & 0xF];
        WGL_SetArray((_GXAttr)0x16, FLD(void*, vb6, 0x28), (FLD(unsigned char, vb6, 0x24) & 1) ? 0 : 0x24);
        void* vb7 = vbs[g5 + 2];
        if (!vb7) vb7 = vbs[g5];
        WGL_SetArray((_GXAttr)0x17, FLD(void*, vb7, 0x28), (FLD(unsigned char, vb7, 0x24) & 1) ? 0 : 0x30);
    }
}

void WGL_SetArray(_GXAttr attr, void* p, unsigned char stride) {
    char* st = lbl_8054E1C8;
    unsigned long a = (unsigned long)attr;
    if (*(void**)(st + 0x134 + a * 4) != p || *(unsigned char*)(st + 0x19C + a) != stride ||
        *(unsigned long*)st != 0) {
        GXSetArray(a, p, stride);
        *(void**)(st + 0x134 + a * 4) = p;
        *(unsigned char*)(st + 0x19C + a) = stride;
    }
}

// ---------------------------------------------------------------------------------------------------------------
// draw-level dispatch and render-state helpers
// ---------------------------------------------------------------------------------------------------------------

// NONMATCHING: 93.0% loop-invariant reloads and matrix temporaries ordered differently
extern "C" void fn_8029B41C(const K3D_S* self, unsigned long id) {
    void (*draw)(unsigned long) = WGL_DrawLevel_Generic;
    K3D_S* g = lbl_8054E178;
    if (FLD(unsigned long, g, 0x424) & 0x200) draw = WGL_DrawLevel_Stitch;
    void* obj = FLD(void*, g, 0x8E4);
    if (FLD(unsigned long, obj, 0x18) != 0) {
        unsigned long count = FLD(unsigned long, FLD(void*, g, 0x42C), 0x38);
        unsigned long lastFlag = (count - 1) >= 1;
        unsigned long kId = (unsigned long)(unsigned char)FLD(unsigned long, g, 0x1B050) - 12;
        char* ent = (char*)FLD(void*, obj, 0x28);
        for (unsigned long i = 0; i < FLD(unsigned long, FLD(void*, lbl_8054E178, 0x8E4), 0x18); i++) {
            float m1[12];
            float nm[12];
            PSMTXConcat((float*)((char*)self + 0x1AF58), (float*)ent, m1);
            GXLoadPosMtxImm(m1, 0);
            PSMTXInvXpose(m1, nm);
            GXLoadNrmMtxImm(nm, 0);
            if (lastFlag) {
                unsigned long col = FLD(unsigned long, ent, 0x30);
                GXSetTevKColor(kId, &col);
            }
            unsigned long tm = FLD(unsigned long, lbl_8054E178, 0x1B058);
            if (tm) GXLoadTexMtxImm(ent, tm * 3 + 0x1E, 0);
            draw(id);
            ent += 0x34;
        }
    } else {
        draw(id);
    }
}

// NONMATCHING: 78.2% cull-mode test branch layout differs
extern "C" void fn_8029B568(const K3D_S* self, const K3D_material_atomic* m) {
    unsigned long f = FLD(unsigned long, self, 0x418);
    if (!(f & 4) || (m && (*(const unsigned short*)m & 0x80))) {
        return fn_8020AD6C(0);
    }
    unsigned long x = FLD(unsigned long, self, 0x450) ^ (f & 8);
    fn_8020AD6C(x == 0 ? 1 : 2);
}

extern "C" void fn_8029B5C0() {}

// ---------------------------------------------------------------------------------------------------------------
// global cross-fade buffer
// ---------------------------------------------------------------------------------------------------------------

// NONMATCHING: 78.5% slot store and buffer address computation ordered differently
void K3D_S::VP_SetGlobalCrossFade(K3D_tt_ViewPoint* vp) {
    FLD(unsigned long, this, 0x1ADDC) = AFX_u32_ExternalGetTypeIdx(0xB);
    if (FLD(unsigned long, this, 0x1ADDC) == 0xFFFFFFFF) {
        if (!AFX_b_ExternalInit(0xB)) return;
        unsigned long c = FLD(unsigned long, this, 0x1ADD8);
        FLD(unsigned long, this, 0x1ADDC) = c;
        FLD(unsigned long, this, 0x1ADD8) = c + 1;
    }
    unsigned long idx = FLD(unsigned long, this, 0x1ADDC);
    if (idx == 0xFFFFFFFF) return;
    float v = FLD(float, vp, 0x114);
    FLD(float, FLD(void*, this, 0x1AFCC + idx * 4), 0x38) = v;
}

// NONMATCHING: 78.0% lock/render argument register order differs
extern "C" void fn_8029B664(K3D_S* self) {
    unsigned long idx = FLD(unsigned long, self, 0x1ADDC);
    if (idx == 0xFFFFFFFF) return;
    K3D_S* g = lbl_8054E178;
    AFX_S_External* b = (AFX_S_External*)FLD(void*, self, 0x1AFCC + idx * 4);
    unsigned short w = (unsigned short)FLD(unsigned long, g, 0x870);
    unsigned short h = (unsigned short)FLD(unsigned long, g, 0x874);
    unsigned long lockAddr = b->u32_LockBuffer(0, w, h, (_GXTexFmt)6);
    FLD(unsigned long, self, 0x1AFE0) = lockAddr;
    if (b->b_IsBufferLocked(lockAddr)) {
        b->RetreiveEFB(lockAddr, 0, 0, (_GXTexFmt)6, 1, 0);
    }
}

// NONMATCHING: 87.6% vtable call and buffer address computation ordered differently
void K3D_S::VP_GlobalCrossFadeApply() {
    unsigned long idx = FLD(unsigned long, this, 0x1ADDC);
    if (idx != 0xFFFFFFFF) {
        AFX_S_External* b = (AFX_S_External*)FLD(void*, this, 0x1AFCC + idx * 4);
        VCALL0(b, 3);
        b->UnlockBuffer(FLD(unsigned long, this, 0x1AFE0));
    }
}

extern "C" long fn_8029B77C(K3D_S* self) {
    char* base = (char*)self + 0x20000;
    unsigned long idx = FLD(unsigned long, base, -0x5024);
    unsigned long lock = FLD(unsigned long, base, -0x5020);
    AFX_S_External* b = (AFX_S_External*)FLD(void*, base + idx * 4, -0x5034);
    return b->b_IsBufferLocked(lock);
}
