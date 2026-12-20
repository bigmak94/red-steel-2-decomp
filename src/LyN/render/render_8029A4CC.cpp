// K3D render-target pool (K3D_RenderTargetManager_S, PixFmt_TargetList), K3D_S sampler / fog / vertex-array
// state, WGL array cache, global cross-fade buffer and draw-level dispatch at 0x8029A4CC-0x8029B798.
// Layout notes: manager +0x74 = head of PixFmt_TargetList chain; list record {u16 count, u16 cap, u8 fmt,
// entries*, next*} (0x10 bytes); entry = 8 bytes {K3D_texture* tex, word used (top byte = in-use flag)};
// K3D_texture {+0 flags, +4 GX data/texobj word, +8 w, +0xA h, +0x11/+0x12 wrap bytes, +0x20 tlut}.
// K3D_S offsets used here: +0x104 sector, +0x410/+0x420/+0x424 geometry state, +0x418 flags, +0x42C/+0x450
// misc, +0x5BC fog-on, +0x8E0 state block, +0x8E4 draw-object list, +0x1ADF0 default texobj, +0x1AE0C fog
// colour, +0x1AE28..+0x1AE34 2D prepare state, +0x1AF58 matrix, +0x1AF8C..+0x1AFA0 index-buffer element per
// attribute (POS, TEX0, TEX1, CLR0, CLR1, NRM), +0x1AFCC AFX_S_External* [3] / +0x1AFD8 count / +0x1AFDC global
// cross-fade slot (-1 = none) / +0x1AFE0 locked EFB buffer, +0x1B050/+0x1B058 tev data.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

// placement new (the -O4 code null-checks the returned pointer before the constructor call)
inline void* operator new(unsigned long, void* p) { return p; }

struct K3D_tt_Fog_ { unsigned long f0; char p4[8]; unsigned long color; };      // color at +0xC
struct K3D_tt_ViewPoint { char p0[0x114]; float f114; };
class K3D_VertexFormat {
public:
    char p0[0x18];
    unsigned long attrMap;       // +0x18 vertex-buffer slot per attribute group (nibbles, 0xF = absent)
    char p1C[4];
    unsigned long attrMask;      // +0x20 attribute mask
};
class K3D_IndexBufferSet {       // vptr at +0
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void Bind();         // vtable +0x10
};
struct K3D_VertexBuffer {
    unsigned long offset[5];     // +0x00 byte offset of TEX0 / TEX1 / CLR0 / CLR1 / NRM data (-1 = shared normal table)
    char p14[0x24 - 0x14];
    unsigned char flags;         // +0x24 bit0 = single value (stride 0), bit1 = compressed format
    char p25[3];
    char* data;                  // +0x28
};
class UniqueNormalArray {
public:
    static UniqueNormalArray* po_GetInstance();
};
extern "C" void* fn_802A39D4(UniqueNormalArray* a);      // returns the quantised normal table
struct K3D_material_atomic;

enum K3D_RS_AlphaBlend { K3D_RS_AB0, K3D_RS_AB1, K3D_RS_AB2, K3D_RS_AB3, K3D_RS_AB4, K3D_RS_AB5, K3D_RS_AB6 };
enum _GXAttr { _GX_ATTR_NONE = 0 };
enum _GXTexFmt { _GX_TEXFMT_NONE = 0 };
enum _GXCITexFmt { _GX_TF_C4 = 8, _GX_TF_C8 = 9, _GX_TF_C14X2 = 10 };
enum _GXTexWrapMode { _GX_CLAMP, _GX_REPEAT, _GX_MIRROR, _GX_MAX_TEXWRAPMODE };

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern "C" void fn_800403C4(void* heap, void* p);  // K3D heap free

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
    long HasObj() const { return f4 != 0; }
    void* GetObj() const { return (void*)f4; }
};

class AFX_S_External {
public:
    virtual ~AFX_S_External();
    virtual void vf0C();             // vtable +0xC (fn_8029254C for the base class)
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
    char p0[0x1AE28];
    unsigned long m_2dFlag;          // +0x1AE28 set to 1 by RSPrepare2D
    unsigned long m_2d2C;            // +0x1AE2C
    unsigned long m_2d30;            // +0x1AE30
    unsigned long m_2dBlend;         // +0x1AE34 GX blend factor chosen from RSPrepare2D's 2nd argument
    char p1AE38[0x1AFCC - 0x1AE38];
    AFX_S_External* m_xfBuf[3];      // +0x1AFCC external buffers (AFX types)
    unsigned long m_xfCount;         // +0x1AFD8 number of external buffers created
    unsigned long m_xfSlot;          // +0x1AFDC global cross-fade buffer slot (-1 = none)
    unsigned long m_xfLock;          // +0x1AFE0 locked buffer handle
};

class K3D_RenderTargetManager_S {
public:
    struct PixFmt_Entry;
    class PixFmt_TargetList {
    public:
        PixFmt_TargetList(unsigned char f);
        ~PixFmt_TargetList();
        void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // K3D heap free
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

extern char* lbl_8054E1C8;                       // render-state block (WGL cache at +0x134 / +0x19C, dirty word +0)
extern K3D_S* lbl_8054E178;                      // K3D video/render root
extern void* lbl_8054E218;                       // last fog block
extern signed char lbl_8054E21C;                 // guard of the function-local static texture of SetSamplerBind
extern "C" void __ct__11K3D_textureFv(K3D_texture*);
extern K3D_texture lbl_804C1EA8;                 // static texture object used by SetSamplerBind

void WGL_DrawLevel_Generic(unsigned long);
void WGL_DrawLevel_Stitch(unsigned long);
void WGL_SetColorUpdate(unsigned char);
void WGL_SetAlphaUpdate(unsigned char);
void WGL_SetFogColor(unsigned long c);
void WGL_SetArray(_GXAttr attr, void* p, unsigned char stride);

extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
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
extern "C" void GXGetTexObjAll(void* obj, void** img, unsigned short* w, unsigned short* h, _GXTexFmt* fmt,
                               _GXTexWrapMode* wrapS, _GXTexWrapMode* wrapT, unsigned char* mip);
extern "C" void GXInitTexObjCI(void* obj, void* img, unsigned short w, unsigned short h, _GXCITexFmt fmt,
                               _GXTexWrapMode wrapS, _GXTexWrapMode wrapT, unsigned char mip, unsigned long tlut);
extern "C" void GXLoadTexObj(void* obj, unsigned long slot);
extern "C" _GXTexWrapMode GXGetTexObjWrapS(void* obj);
extern "C" _GXTexWrapMode GXGetTexObjWrapT(void* obj);
extern "C" void GXInitTexObjWrapMode(void* obj, _GXTexWrapMode s, _GXTexWrapMode t);
extern "C" void GXSetArray(unsigned long attr, void* p, unsigned long stride);
extern "C" void GXSetVtxAttrFmt(unsigned long vtxfmt, unsigned long attr, unsigned long cnt, unsigned long fmt, unsigned long frac);
extern "C" void GXLoadPosMtxImm(float* m, unsigned long id);
extern "C" void GXLoadNrmMtxImm(float* m, unsigned long id);
extern "C" void GXLoadTexMtxImm(void* m, unsigned long id, unsigned long type);
extern "C" void GXSetTevKColor(unsigned long id, void* color);
extern "C" void PSMTXConcat(float* a, float* b, float* ab);
extern "C" void PSMTXInvXpose(float* a, float* b);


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

// Deleting destructor (hidden flag > 0 frees this through the class operator delete = K3D heap).
K3D_RenderTargetManager_S::PixFmt_TargetList::~PixFmt_TargetList() {
    K3D_texture* t;
    unsigned long data;
    unsigned long i;
    for (i = 0; i < count; i++) {
        t = entries[i].tex;
        data = t->f4;
        if (data) {
            fn_800403C4(lbl_804A807C, (void*)((unsigned long)fn_8033E750((void*)data) + 0x80000000UL));
            fn_800403C4(lbl_804A807C, (void*)data);
        }
        t->f4 = 0;
        fn_800403C4(lbl_804A807C, t);
    }
    fn_800403C4(lbl_804A807C, entries);
    if (next) {
        delete next;
    }
}

void K3D_RenderTargetManager_S::PixFmt_TargetList::po_AddRenderTarget(K3D_texture* tex) {
    if (count == cap) {
        cap++;
        entries = (PixFmt_Entry*)fn_800404E8(lbl_804A807C, entries, cap * sizeof(PixFmt_Entry));
    }
    PixFmt_Entry* e = &entries[count++];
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

// NONMATCHING: 99.7% the two parameter copies (mr r26,r4 / mr r27,r5) are emitted in the opposite order.
// The wrap/mip copies before the fn_8033EAE0 call and the HasObj() accessor (keeps tex->f4 reloaded) are needed.
void K3D_S::SetSampler(K3D_texture* tex, unsigned long slot) {
    if (tex && tex->HasObj()) {
        _GXTexWrapMode s, t;
        unsigned char m;
        unsigned long tlut = (unsigned long)tex->f20;
        void* texobj = (void*)tex->f4;
        if (tlut != 0xFFFFFFFF && tlut != 0) {
            GXLoadTlut((void*)tlut, slot);
            if (slot != GXGetTexObjTlut(texobj)) {
                void* img;
                _GXTexFmt fmt;
                _GXTexWrapMode wrapS, wrapT;
                unsigned short w, h;
                unsigned char mip;
                GXGetTexObjAll(texobj, &img, &w, &h, &fmt, &wrapS, &wrapT, &mip);
                m = mip;
                t = wrapT;
                s = wrapS;
                GXInitTexObjCI(texobj, img, w, h, (fn_8033EAE0(tex->f20) & 0xFFFF) > 0x10 ? _GX_TF_C8 : _GX_TF_C4,
                               s, t, m, slot);
            }
        }
        GXLoadTexObj(texobj, slot);
    } else {
        unsigned long def = FLD(unsigned long, this, 0x1ADF0);
        if (def) GXLoadTexObj((void*)def, slot);
    }
}

// lbl_804C1EA8 / lbl_8054E21C are a function-local 'static K3D_texture' and its guard byte (extsb test):
// written out by hand so the labels stay the DOL's.
// NONMATCHING: 92.7% logic verified; 'mr r3,obj' for GXGetTexObjAll is scheduled before the texture-address 'lis'
// (target: lis r3 / addi r4,&img / addi r31 ... mr r3,obj later). Passing the first argument as *(void**)&obj makes the
// schedule identical (97.8%) but takes the address of the parameter, which moves obj to r31 and shifts every other
// saved register by one; it also breaks on a 64-bit build, so it is not used. Tried without effect: stores/locals in
// all orders, a copy of obj, tex->f4 as the argument, a static local, cast spellings, comma-expression stores.
void K3D_S::SetSamplerBind(unsigned long obj, unsigned long slot, unsigned char s, unsigned char t) {
    _GXTexWrapMode ws, wt;
    if (lbl_8054E21C == 0) {
        __ct__11K3D_textureFv(&lbl_804C1EA8);
        lbl_8054E21C = 1;
    }
    K3D_texture* tex = &lbl_804C1EA8;
    tex->b11 = s;
    tex->b12 = t;
    tex->f4 = obj;
    void* img;
    _GXTexFmt fmt;
    _GXTexWrapMode wrapS, wrapT;
    unsigned short w, h;
    unsigned char mip;
    GXGetTexObjAll((void*)obj, &img, &w, &h, &fmt, &wrapS, &wrapT, &mip);
    SetSamplerBindAddressing(obj, s, t);
    SetSampler(tex, slot);
    wt = wrapT;
    ws = wrapS;
    if (ws != GXGetTexObjWrapS((void*)obj) || wt != GXGetTexObjWrapT((void*)obj)) {
        GXInitTexObjWrapMode((void*)obj, ws, wt);
    }
}

// Out-of-range s/t (> 2) leave the wrap mode uninitialised in the original too (no default case).
void K3D_S::SetSamplerBindAddressing(unsigned long obj, unsigned char s, unsigned char t) {
    void* o = (void*)obj;
    _GXTexWrapMode wS, wT;
    switch (s) {
        case 0: wS = _GX_CLAMP; break;
        case 1: wS = _GX_REPEAT; break;
        case 2: wS = _GX_MIRROR; break;
    }
    switch (t) {
        case 0: wT = _GX_CLAMP; break;
        case 1: wT = _GX_REPEAT; break;
        case 2: wT = _GX_MIRROR; break;
    }
    if (wS != GXGetTexObjWrapS(o) || wT != GXGetTexObjWrapT(o)) {
        GXInitTexObjWrapMode(o, wS, wT);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// 2D pass setup
// ---------------------------------------------------------------------------------------------------------------

// the blend selector is compared signed (cmpwi): probably an enum in the original
void K3D_S::RSPrepare2D(unsigned long a, unsigned long b, unsigned long c) {
    fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_8020AD6C(0);
    m_2d2C = 0;
    m_2d30 = 0;
    m_2dFlag = 1;
    fn_8020B190(7, 0, 1, 7, 0);
    fn_8020B248(1);
    switch ((long)b) {
        case 0: m_2dBlend = 7; break;
        case 1: m_2dBlend = 6; break;
        case 2: m_2dBlend = 3; break;
        case 3: m_2dBlend = 2; break;
        case 4: m_2dBlend = 4; break;
        case 5: m_2dBlend = 1; break;
    }
    m_2dFlag = 1;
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

// element 'sh' of the index-buffer set (slot from the nibble of ibs+0x1C, 0 when out of range)
#define IBS_ELEM(ibs, sh)                                                                            ((((FLD(unsigned long, ibs, 0x1C) >> (sh)) & 0xF) < FLD(unsigned short, ibs, 0x10))                  ? ((unsigned long*)FLD(void*, ibs, 0xC))[(FLD(unsigned long, ibs, 0x1C) >> (sh)) & 0xF]          : 0)

void K3D_S::SetGeometry(K3D_VertexFormat* vf, K3D_IndexBufferSet* ibs, K3D_VertexBuffer** vbs, unsigned long) {
    void* o = FLD(void*, this, 0x8E0);
    FLD(unsigned long, o, 0xC) = FLD(unsigned long, o, 0x8);
    FLD(unsigned long, this, 0x424) = FLD(unsigned long, FLD(void*, this, 0x104), 0x40) & vf->attrMask;
    FLD(unsigned long, this, 0x424) |= vf->attrMask & 0x600;
    FLD(K3D_IndexBufferSet*, this, 0x410) = ibs;
    FLD(unsigned long, this, 0x420) = FLD(unsigned long, this, 0x424);
    ibs->Bind();

    // position
    K3D_VertexBuffer* vb = vbs[vf->attrMap >> 28];
    FLD(unsigned long, this, 0x1AF8C) = IBS_ELEM(ibs, 28);
    WGL_SetArray((_GXAttr)9, vb->data, (vb->flags & 1) ? 0 : 0xC);

    // texture coordinates 0 / 1 (TEX1 only with TEX0)
    if (((vf->attrMap >> 24) & 0xF) != 0xF) {
        vb = vbs[(vf->attrMap >> 24) & 0xF];
        FLD(unsigned long, this, 0x1AF90) = IBS_ELEM(ibs, 24);
        unsigned char st;
        if (vb->flags & 2) {
            GXSetVtxAttrFmt(6, 0xD, 1, 3, 0xA);
            st = 4;
        } else {
            GXSetVtxAttrFmt(6, 0xD, 1, 4, 0);
            st = 8;
        }
        WGL_SetArray((_GXAttr)0xD, vb->data + vb->offset[0], (vb->flags & 1) ? 0 : st);
        if (((vf->attrMap >> 20) & 0xF) != 0xF) {
            vb = vbs[(vf->attrMap >> 20) & 0xF];
            FLD(unsigned long, this, 0x1AF94) = IBS_ELEM(ibs, 20);
            if (vb->flags & 2) {
                GXSetVtxAttrFmt(6, 0xE, 1, 3, 0xA);
                st = 4;
            } else {
                GXSetVtxAttrFmt(6, 0xE, 1, 4, 0);
                st = 8;
            }
            WGL_SetArray((_GXAttr)0xE, vb->data + vb->offset[1], (vb->flags & 1) ? 0 : st);
        } else {
            FLD(unsigned long, this, 0x1AF94) = 0;
        }
    } else {
        FLD(unsigned long, this, 0x1AF90) = 0;
        FLD(unsigned long, this, 0x1AF94) = 0;
    }

    // colours: the second colour set goes to CLR0 when the first one is absent
    _GXAttr clr = (_GXAttr)0xB;
    if (((vf->attrMap >> 12) & 0xF) != 0xF) {
        vb = vbs[(vf->attrMap >> 12) & 0xF];
        FLD(unsigned long, this, 0x1AF98) = IBS_ELEM(ibs, 12);
        WGL_SetArray(clr, vb->data + vb->offset[2], (vb->flags & 1) ? 0 : 4);
        clr = (_GXAttr)(clr + 1);
    } else {
        FLD(unsigned long, this, 0x1AF98) = 0;
    }
    if (((vf->attrMap >> 8) & 0xF) != 0xF) {
        vb = vbs[(vf->attrMap >> 8) & 0xF];
        FLD(unsigned long, this, 0x1AF9C) = IBS_ELEM(ibs, 8);
        WGL_SetArray(clr, vb->data + vb->offset[3], (vb->flags & 1) ? 0 : 4);
    } else {
        FLD(unsigned long, this, 0x1AF9C) = 0;
    }

    // normals (offset -1 = shared quantised normal table)
    if (((vf->attrMap >> 16) & 0xF) != 0xF) {
        vb = vbs[(vf->attrMap >> 16) & 0xF];
        FLD(unsigned long, this, 0x1AFA0) = IBS_ELEM(ibs, 16);
        unsigned char st;
        if (vb->flags & 2) {
            GXSetVtxAttrFmt(6, 0xA, 0, 1, 6);
            st = 3;
        } else {
            GXSetVtxAttrFmt(6, 0xA, 0, 4, 0);
            st = 0xC;
        }
        if (vb->offset[4] == 0xFFFFFFFF) {
            WGL_SetArray((_GXAttr)0xA, fn_802A39D4(UniqueNormalArray::po_GetInstance()), (vb->flags & 1) ? 0 : st);
        } else {
            WGL_SetArray((_GXAttr)0xA, vb->data + vb->offset[4], (vb->flags & 1) ? 0 : st);
        }
    } else {
        FLD(unsigned long, this, 0x1AFA0) = 0;
    }

    // normal / binormal / tangent
    if (((vf->attrMap >> 4) & 0xF) != 0xF) {
        vb = vbs[(vf->attrMap >> 4) & 0xF];
        WGL_SetArray((_GXAttr)0x15, vb->data, (vb->flags & 1) ? 0 : 0x30);
        vb = vbs[vf->attrMap & 0xF];
        WGL_SetArray((_GXAttr)0x16, vb->data, (vb->flags & 1) ? 0 : 0x24);
        vb = vbs[((vf->attrMap >> 4) & 0xF) + 2];
        if (!vb) vb = vbs[(vf->attrMap >> 4) & 0xF];
        WGL_SetArray((_GXAttr)0x17, vb->data, (vb->flags & 1) ? 0 : 0x30);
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

extern "C" void fn_8029B41C(const K3D_S* self, unsigned long id) {
    void (*draw)(unsigned long) = WGL_DrawLevel_Generic;
    K3D_S* g = lbl_8054E178;
    if (FLD(unsigned long, g, 0x424) & 0x200) draw = WGL_DrawLevel_Stitch;
    void* obj = FLD(void*, g, 0x8E4);
    if (FLD(unsigned long, obj, 0x18) != 0) {
        unsigned long count = FLD(unsigned long, FLD(void*, g, 0x42C), 0x38);
        unsigned long lastFlag = (count - 1) != 0;
        unsigned long kId = (unsigned long)(unsigned char)FLD(unsigned long, g, 0x1B050) - 12;
        char* ent = (char*)FLD(void*, obj, 0x28);
        for (unsigned long i = 0; i < FLD(unsigned long, FLD(void*, lbl_8054E178, 0x8E4), 0x18); i++, ent += 0x34) {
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
        }
    } else {
        draw(id);
    }
}

// NONMATCHING: 95.5% logic verified; the target symbol ends with an extra dead 'blr' after the three tail calls
// (probably a separate empty function at 0x8029B5BC merged into this symbol, like fn_8029B5C0 after it)
extern "C" void fn_8029B568(const K3D_S* self, const K3D_material_atomic* m) {
    unsigned long f = FLD(unsigned long, self, 0x418);
    if (!(f & 4) || (m && (*(const unsigned short*)m & 0x80))) {
        fn_8020AD6C(0);
    } else if (FLD(unsigned long, self, 0x450) ^ (f & 8)) {
        fn_8020AD6C(2);
    } else {
        fn_8020AD6C(1);
    }
}

// 0x8029B5BC: an empty function (lone blr) that the symbol table still counts inside fn_8029B568 (size 0x58);
// split the symbol (fn_8029B568 size 0x54 + fn_8029B5BC size 0x4) and fn_8029B568 becomes [OK]
extern "C" void fn_8029B5BC() {}

extern "C" void fn_8029B5C0() {}

// ---------------------------------------------------------------------------------------------------------------
// global cross-fade buffer
// ---------------------------------------------------------------------------------------------------------------

void K3D_S::VP_SetGlobalCrossFade(K3D_tt_ViewPoint* vp) {
    if ((m_xfSlot = AFX_u32_ExternalGetTypeIdx(0xB)) == 0xFFFFFFFF) {
        if (!AFX_b_ExternalInit(0xB)) return;
        m_xfSlot = m_xfCount++;
    }
    if (m_xfSlot != 0xFFFFFFFF) {
        FLD(float, m_xfBuf[m_xfSlot], 0x38) = vp->f114;
    }
}


extern "C" void fn_8029B664(K3D_S* self) {
    if (self->m_xfSlot != 0xFFFFFFFF) {
        AFX_S_External* b = self->m_xfBuf[self->m_xfSlot];
        self->m_xfLock = b->u32_LockBuffer(0, (unsigned short)FLD(unsigned long, lbl_8054E178, 0x870),
                                           (unsigned short)FLD(unsigned long, lbl_8054E178, 0x874), (_GXTexFmt)6);
        if (b->b_IsBufferLocked(self->m_xfLock)) {
            b->RetreiveEFB(self->m_xfLock, 0, 0, (_GXTexFmt)6, 1, 0);
        }
    }
}

void K3D_S::VP_GlobalCrossFadeApply() {
    if (m_xfSlot != 0xFFFFFFFF) {
        AFX_S_External* b = m_xfBuf[m_xfSlot];
        b->vf0C();
        b->UnlockBuffer(m_xfLock);
    }
}

extern "C" long fn_8029B77C(K3D_S* self) {
    char* base = (char*)self + 0x20000;
    unsigned long idx = FLD(unsigned long, base, -0x5024);
    unsigned long lock = FLD(unsigned long, base, -0x5020);
    AFX_S_External* b = (AFX_S_External*)FLD(void*, base + idx * 4, -0x5034);
    return b->b_IsBufferLocked(lock);
}
