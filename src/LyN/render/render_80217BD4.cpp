// Render sector and state helpers, K3D_Sector_KDTree constructor and template instances, 0x80217BD4-0x802191E0
// (packet D0060).
// K3D_S: the K3D renderer (lbl_8054E178): +0x104 K3D_SectorEFB_* (current sector), +0x418 flags (bit 0x10),
// +0x430 K3D_Sub_* (+0x130 long), +0x5C0/+0x5C4 viewport size, +0x5C8/+0x5CC viewport origin,
// +0x1AFA8 AFX_S_Buffers* (EFB copy and texture manager).
// RSState_: the render state block (lbl_8054E1C8): +0x0 long, +0xAA byte (mode), +0x1BC/+0x1C0 pixel format,
// +0x1E8/+0x1EC/+0x1F0 fog cache, +0x1F4/+0x1F8 copy-clear cache.
// K3D_SectorEFB_: the sector class these render passes run on (a K3D_Sector subclass, not the KD-tree one: its
// +0x50/+0x54 hold EFB-copy buffer slots, +0x5C the pass mode); vtable slot 1 (0x0C) takes a node and returns int, slot 6 (0x20) is called without arguments.
// RNode_: a K3D object link; +0x10 flags (bit 0x8), +0xBC object (RVirt_, slot 16), +0x130 long, +0x134 child.
#include "LyN/lyn.h"

// Virtual slots of the engine vtables: slot k is at vtable + 8 + 4*k. Only the slots used here are typed.
struct RNode_;
class RVirt_ {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(RNode_* n);
};

struct RNode_ {
    char p000[0x10];
    unsigned long f010;          // +0x10 flags
    char p014[0xBC - 0x14];
    RVirt_* f0BC;                // +0xBC object with slot 16
    char p0C0[0x130 - 0xC0];
    long f130;                   // +0x130
    RNode_* f134;                // +0x134 child node
};

class K3D_SectorEFB_ {
public:
    virtual void s0();
    virtual long s1(RNode_* n);  // slot 1 (0x0C): int result
    virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6();           // slot 6 (0x20)
    char p004[0x14 - 4];
    long f14;                    // +0x14
    char p018[0x50 - 0x18];
    long f50;                    // +0x50
    long f54;                    // +0x54
    long f58;                    // +0x58
    long f5C;                    // +0x5C
    long f60;                    // +0x60
    long f64;                    // +0x64
};

enum _GXTexFmt { _GX_TF_DEFAULT = 0 };

struct GXColor { unsigned char r, g, b, a; };
enum _GXAttr { _GX_VA_DEFAULT = 0 };
enum _GXAttrType { _GX_NONE = 0 };

class AFX_S_Buffers {
public:
    void FB_CopyEFB(unsigned long idx, unsigned char clear, unsigned long a, enum _GXTexFmt fmt, unsigned long b,
                    unsigned long c);
    void FB_CopyEFB_VP(unsigned long a, unsigned short b, unsigned short c, unsigned short d, unsigned short e,
                       unsigned long f, unsigned long g, enum _GXTexFmt fmt, unsigned long h, unsigned long i,
                       unsigned long j);
};

struct K3D_Sub_ {
    char p000[0x130];
    unsigned long f130;          // +0x130
};

class K3D_S {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6();
    virtual void s7(long a, long b);     // slot 7 (0x24)
    void RSFogged(unsigned long on);
    char p004[0x104 - 4];
    K3D_SectorEFB_* f104;            // +0x104 current sector
    char p108[0x418 - 0x108];
    unsigned long f418;          // +0x418 flags
    char p41C[0x430 - 0x41C];
    K3D_Sub_* f430;              // +0x430
    char p434[0x47C - 0x434];
    GXColor f47C;                // +0x47C blend colour (alpha used as the blend factor)
    char p480[0x5BC - 0x480];
    long f5BC;                   // +0x5BC
    unsigned long f5C0;          // +0x5C0 viewport width
    unsigned long f5C4;          // +0x5C4 viewport height
    unsigned long f5C8;          // +0x5C8 viewport x
    unsigned long f5CC;          // +0x5CC viewport y
    char p5D0[0x870 - 0x5D0];
    unsigned long f870;          // +0x870
    unsigned long f874;          // +0x874
    char p878[0x1AE59 - 0x878];
    unsigned char f1AE59;        // +0x1AE59 copy filter: anti-aliasing flag
    unsigned char f1AE5A[12][2]; // +0x1AE5A copy filter: sample pattern
    unsigned char f1AE72[7];     // +0x1AE72 copy filter: vertical filter
    char p1AE79[0x1AF18 - 0x1AE79];
    float f1AF18[4][4];          // +0x1AF18 projection matrix
    float f1AF58[3][4];          // +0x1AF58 view (position) matrix
    char p1AF88[0x1AFA8 - 0x1AF88];
    AFX_S_Buffers* f1AFA8;       // +0x1AFA8 EFB copy / texture manager
};

struct RSState_ {
    long f0;                     // +0x0 force: when non-zero every cached setter re-sends its state
    unsigned char f4;            // +0x4 z-mode: compare enable
    char p005[3];
    long f8;                     // +0x8 z-mode: compare function
    unsigned char fC;            // +0xC z-mode: update enable
    char p00D[0x34 - 0xD];
    char f34[0x50];              // +0x34 (cleared to 0 by fn_8021839C)
    long f84;                    // +0x84 alpha compare: comp0
    unsigned char f88;           // +0x88 alpha compare: ref0
    char p089[3];
    long f8C;                    // +0x8C alpha compare: op
    long f90;                    // +0x90 alpha compare: comp1
    unsigned char f94;           // +0x94 alpha compare: ref1
    unsigned char f95;           // +0x95 (fn_80340410 cache)
    char p096[2];
    long f98;                    // +0x98 blend mode: type
    long f9C;                    // +0x9C blend mode: src factor
    long fA0;                    // +0xA0 blend mode: dst factor
    long fA4;                    // +0xA4 blend mode: logic op
    char pA8;
    unsigned char fA9;           // +0xA9
    unsigned char fAA;           // +0xAA current mode byte
    char pAB[0xB4 - 0xAB];
    long fB4;                    // +0xB4 (fn_8033FB30 cache, stage 1 first value)
    char pB8[0xF4 - 0xB8];
    long fF4;                    // +0xF4 (fn_8033FB30 cache, stage 1 second value)
    char pF8[0x130 - 0xF8];
    unsigned char f130;          // +0x130 (fn_80340370 cache)
    char p131[0x1BC - 0x131];
    long f1BC;                   // +0x1BC
    long f1C0;                   // +0x1C0
    char p1C4[0x1E8 - 0x1C4];
    long f1E8;                   // +0x1E8
    long f1EC;                   // +0x1EC
    unsigned long f1F0;          // +0x1F0
    unsigned long f1F4;          // +0x1F4
    unsigned long f1F8;          // +0x1F8
};

struct SecList_ {                // the node list passed to fn_80217BD4 / fn_80217D04
    void* f0;
    RNode_** items;              // +0x04
    unsigned long count;         // +0x08
};

struct WGL_HW_States { char p[0x208]; };


extern K3D_S* lbl_8054E178;      // the K3D renderer
extern RSState_* lbl_8054E1C8;   // the render state block
extern unsigned long lbl_8054FE18;
extern unsigned long lbl_8054FE1C;
extern float lbl_8054F060;       // 0.0f
extern float lbl_8054F078;       // 1.0f
extern float lbl_8054F080;       // -1.0f
extern float lbl_8054FA70;       // 0.15f
extern float lbl_8054FCB0;       // 65536.0f
extern double lbl_8054F058;      // 2^52 (unsigned int to float conversion)

extern "C" void fn_80006778(long a, float f1, float f2, float f3, float f4);
extern "C" long fn_8020AD6C(long v);
extern "C" void fn_8020A71C(void* dst, void* src);
extern "C" void fn_8021817C(K3D_SectorEFB_* self);
extern "C" void fn_8021839C(K3D_SectorEFB_* self);
extern "C" void fn_8033FC30(long a, long b, unsigned long c);
extern "C" void fn_8033FE20(unsigned long v);
extern "C" void fn_80218334(long a, long b);
extern "C" void fn_802182C8(unsigned long* clr, unsigned long z);
extern "C" void fn_8021814C(unsigned char v);
extern "C" void fn_80217E5C(K3D_SectorEFB_* self, RNode_* n);
extern "C" long fn_80287638(AFX_S_Buffers* mgr, long halve, unsigned short w, unsigned short h, long fmt);
extern "C" unsigned long fn_80026B40(unsigned long v);
extern "C" void fn_8033F820(long a, long b, long c, long d, long e);
extern "C" void fn_8033F860(long a, long b, long c, long d, long e);
extern "C" void fn_8033F8A0(long a, long b, long c, long d, long e, long f);
extern "C" void fn_8033F900(long a, long b, long c, long d, long e, long f);
extern "C" void GXSetPixelFmt(long a, long b);
extern "C" void GXSetCopyClear(void* color, unsigned long z);
extern "C" void GXSetCopyFilter(unsigned char aa, unsigned char (*pattern)[2], unsigned char vf, unsigned char* vfilter);
extern "C" void GXSetTevKColor(long id, GXColor color);
extern "C" void GXSetTevKColorSel(long stage, long sel);
extern "C" void GXSetTevKAlphaSel(long stage, long sel);
extern "C" void GXSetViewport(float x, float y, float w, float h, float nearZ, float farZ);
extern "C" void GXSetDstAlpha(unsigned char enable, unsigned char alpha);
extern "C" void C_MTXOrtho(float (*m)[4], float t, float b, float l, float r, float n, float f);
extern "C" void PSMTXIdentity(float (*m)[4]);
extern "C" void GXSetProjection(float (*m)[4], long type);
extern "C" void GXLoadPosMtxImm(float (*m)[4], unsigned long id);
extern "C" void GXSetCurrentMtx(unsigned long id);
extern "C" void GXSetBlendMode(long type, long src, long dst, long op);
extern "C" void* memset(void* p, int v, unsigned long n);
extern "C" void GXClearVtxDesc();
extern "C" void GXSetZMode(unsigned char enable, unsigned long func, unsigned char update);
extern "C" void fn_80340370(unsigned char v);
extern "C" void fn_80340410(unsigned long v);
extern "C" void fn_8033FBF0(long a, long b, long c, long d, long e);
extern "C" void fn_8033FCC0(long a, long b, long c, long d);
extern "C" void GXSetTexCoordGen2(long a, long b, long c, long d, long e, long f);
extern "C" void fn_8033E6A0(void* texobj, long a, long b);
extern "C" void GXLoadTexObj(void* texobj, long map);
extern "C" void fn_8033C280(long n);
extern "C" void GXBegin(long prim, long fmt, unsigned short n);
extern "C" void fn_8028797C(AFX_S_Buffers* mgr, long idx);
extern "C" void fn_8033FB30(long a, long b, long c);
void WGL_SetAlphaUpdate(unsigned char on);
void WGL_SetNumChans(unsigned char n);
void WGL_SetVtxDesc(_GXAttr attr, _GXAttrType type);
void AFX_SaveRS(WGL_HW_States* s);
void AFX_RestoreRS(WGL_HW_States* s);

extern "C" void fn_80217BD4(K3D_SectorEFB_* self, SecList_* list, long flag) {
    if (list->count == 0) return;
    lbl_8054E178->s7(0x40, 0);
    self->f58 = 0;
    unsigned long count = list->count;
    self->f5C = 1;
    self->s6();
    RNode_* obj;
    for (unsigned long i = 0; i < count; i++) {
        obj = list->items[i];
        if (self->s1(obj) == 0) continue;
        unsigned long f = obj->f010 & 8;
        if (f != 0 && flag == 0) continue;
        if (f == 0 && flag != 0) continue;
        if (self->f58 == 0 && obj->f134 != 0) {
            lbl_8054E178->f104 = self;
            self->f14 = 0x2000;
            self->s6();
        }
        fn_80217E5C(self, obj);
    }
}

extern "C" void fn_80217D04(K3D_SectorEFB_* self, SecList_* list) {
    if (list->count == 0) return;
    lbl_8054E178->s7(0x40, 0);
    self->f58 = 0;
    self->f5C = 0;
    unsigned long n = list->count;
    RNode_* obj;
    for (unsigned long i = 0; i < n; i++) {
        obj = list->items[i];
        if (i == 0) {
            lbl_8054E178->f104 = self;
            self->f14 = 0x2000;
            fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
            self->f58 = 1;
            fn_8021817C(self);
        }
        self->f64 = 0;
        self->f60 = 0;
        self->s6();
        if (obj->f0BC) obj->f0BC->s16(obj);
        self->f60 = 1;
        self->s6();
        if (obj->f0BC) obj->f0BC->s16(obj);
    }
    if (self->f58 != 0) fn_8021839C(self);
}

extern "C" void fn_80217E5C(K3D_SectorEFB_* self, RNode_* n) {
    RNode_* c = n->f134;
    if (c == 0) return;
    c->f130 = n->f130;
    RVirt_* o = c->f0BC;
    if (o == 0) return;
    o->s16(c);
}

extern "C" long fn_80217E94() { return 0; }

extern "C" long fn_80217E9C(K3D_SectorEFB_* o) {
    if (o->f5C != 0) return fn_8020AD6C(0);
    if (o->f60 == 0) return fn_8020AD6C(2);
    return fn_8020AD6C(1);
}

// GXSetZTexture state cache (+0x1E8 op, +0x1EC fmt, +0x1F0 bias): the original inlines a cached setter whose
// arguments are read back from the cache itself, which leaves the self-compares (cmplw r31,r31) unfolded.
struct ZTexState_ { long op; long fmt; unsigned long bias; };
inline __attribute__((always_inline)) void RS_SetZTextureCached(const ZTexState_& z) {
    RSState_* rs = lbl_8054E1C8;
    if (rs->f1E8 != z.op || rs->f1F0 != z.bias || rs->f1EC != z.fmt || rs->f0 != 0) {
        fn_8033FC30(z.op, z.fmt, z.bias);
        rs->f1E8 = z.op;
        rs->f1EC = z.fmt;
        rs->f1F0 = z.bias;
    }
}

extern "C" void fn_80217ECC() {
    lbl_8054E178->f418 |= 0x10;
    unsigned long on = 0;
    if (lbl_8054E178->f418 & 0x10) {
        if (lbl_8054E178->f5BC != 0) on = 1;
    }
    lbl_8054E178->RSFogged(on);
    {
        RSState_* rs = lbl_8054E1C8;
        ZTexState_ z;
        z.bias = rs->f1F0;
        z.fmt = rs->f1EC;
        z.op = 0;
        RS_SetZTextureCached(z);
    }
}

extern "C" void fn_80217F80() {}

extern "C" void fn_80217F84(K3D_SectorEFB_* self) {
    unsigned long c10 = lbl_8054FE18;
    if (self->f5C != 0) {
        unsigned long c0c = fn_80026B40(lbl_8054E178->f430->f130);
        fn_8020A71C(&c10, &c0c);
        float r = lbl_8054FA70 / lbl_8054FCB0;
        float f6 = lbl_8054F078 - r;
        float h = (float)lbl_8054E178->f5C4;
        float w = (float)lbl_8054E178->f5C0;
        float y = (float)lbl_8054E178->f5CC;
        float x = (float)lbl_8054E178->f5C8;
        GXSetViewport(x, y, w, h, lbl_8054F060, f6);
    } else {
        float r = lbl_8054F080 / lbl_8054FCB0;
        float f6 = lbl_8054F078 - r;
        float h = (float)lbl_8054E178->f5C4;
        float w = (float)lbl_8054E178->f5C0;
        float y = (float)lbl_8054E178->f5CC;
        float x = (float)lbl_8054E178->f5C8;
        GXSetViewport(x, y, w, h, lbl_8054F060, f6);
    }
    GXSetTevKColor(0, *(GXColor*)&c10);
    GXSetTevKColorSel(0, 0xc);
    GXSetTevKAlphaSel(0, 0x1c);
    fn_8033F820(0, 0xf, 0xf, 0xf, 0xe);
    fn_8033F8A0(0, 0, 0, 0, 1, 0);
    fn_8033F860(0, 7, 7, 7, 6);
    fn_8033F900(0, 0, 0, 0, 1, 0);
    fn_8021814C(1);
}

extern "C" void fn_8021814C(unsigned char v) {
    RSState_* rs = lbl_8054E1C8;
    if (rs->fAA == v && rs->f0 == 0) return;
    rs->fAA = v;
    fn_8033FE20(v);
}

extern "C" void fn_8021817C(K3D_SectorEFB_* self) {
    WGL_HW_States hw;
    AFX_SaveRS(&hw);
    GXSetCopyFilter(0, 0, 0, 0);
    self->f50 = fn_80287638(lbl_8054E178->f1AFA8, 0, lbl_8054E178->f5C0, lbl_8054E178->f5C4, 6);
    if (self->f5C != 0) {
        unsigned long c1c = 0;
        fn_802182C8(&c1c, 0xFFFFFF);
    } else {
        unsigned long c18 = lbl_8054FE1C;
        fn_802182C8(&c18, 0xFFFFFF);
    }
    K3D_S* k = lbl_8054E178;
    k->f1AFA8->FB_CopyEFB_VP(self->f50, 0, 0, (unsigned short)k->f870, (unsigned short)k->f874, 0, 0,
                             (_GXTexFmt)6, 1, 0, 0);
    self->f54 = fn_80287638(lbl_8054E178->f1AFA8, 0, lbl_8054E178->f5C0, lbl_8054E178->f5C4, 6);
    if (self->f5C != 0) fn_80218334(1, 0);
    AFX_RestoreRS(&hw);
}

extern "C" void fn_802182C8(unsigned long* clr, unsigned long z) {
    unsigned long a = *clr;
    unsigned long c12 = a;
    RSState_* rs = lbl_8054E1C8;
    if (a != rs->f1F4 || z != rs->f1F8) {
        unsigned long c8 = a;
        GXSetCopyClear(&c8, z);
        fn_8020A71C(&rs->f1F4, &c12);
        rs->f1F8 = z;
    }
}

extern "C" void fn_80218334(long a, long b) {
    RSState_* rs = lbl_8054E1C8;
    if (rs->f1BC != a || rs->f1C0 != b || rs->f0 != 0) {
        GXSetPixelFmt(a, b);
        rs->f1BC = a;
        rs->f1C0 = b;
    }
}

// GX FIFO writes (GXWGFifo at 0xCC008000).
#define GX_WRITE_F32(v) (*(volatile float*)0xCC008000 = (v))

// Texture object of an EFB-copy buffer slot (entries of 0x28 bytes, GXTexObj at +0x10).
#define FB_TEXOBJ(k, idx) ((char*)(k)->f1AFA8 + (idx) * 0x28 + 0x10)

// Composites the two EFB copies grabbed by fn_8021817C (slot +0x50 = scene before the sector, slot +0x54 = after)
// onto a full-screen quad, then releases both slots and restores the render states.
extern "C" void fn_8021839C(K3D_SectorEFB_* self) {
    GXColor col = lbl_8054E178->f47C;
    GXColor alpha;
    alpha.r = col.a;
    alpha.g = col.a;
    alpha.b = col.a;
    alpha.a = col.a;
    lbl_8054E178->f1AFA8->FB_CopyEFB(self->f54, 0, 0, (_GXTexFmt)6, 0, 0);
    WGL_SetAlphaUpdate(0);
    GXSetDstAlpha(0, 0);
    if (self->f5C != 0) fn_80218334(0, 0);
    float proj[4][4];
    float view[3][4];
    WGL_HW_States hw;
    C_MTXOrtho(proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f);
    PSMTXIdentity(view);
    AFX_SaveRS(&hw);
    GXSetProjection(proj, 1);
    GXLoadPosMtxImm(view, 0);
    GXSetCurrentMtx(0);
    {
        RSState_* rs = lbl_8054E1C8;
        GXSetBlendMode(0, 1, 0, 5);
        rs->f98 = 0;
        rs->f9C = 1;
        rs->fA0 = 0;
        rs->fA4 = 5;
    }
    memset(lbl_8054E1C8->f34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc((_GXAttr)9, (_GXAttrType)1);
    WGL_SetVtxDesc((_GXAttr)10, (_GXAttrType)0);
    WGL_SetVtxDesc((_GXAttr)11, (_GXAttrType)0);
    WGL_SetVtxDesc((_GXAttr)13, (_GXAttrType)1);
    {
        RSState_* rs = lbl_8054E1C8;
        if (rs->f4 != 0 || rs->fC != 0 || rs->f8 != 7 || rs->f0 != 0) {
            GXSetZMode(0, 7, 0);
            rs->f4 = 0;
            rs->fC = 0;
            rs->f8 = 7;
        }
    }
    fn_8020AD6C(0);
    {
        RSState_* rs = lbl_8054E1C8;
        if (rs->f130 != 1 || rs->f0 != 0) {
            fn_80340370(1);
            rs->f130 = 1;
        }
    }
    WGL_SetAlphaUpdate(0);
    fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    {
        RSState_* rs = lbl_8054E1C8;
        if (rs->f84 != 7 || rs->f88 != 0 || rs->f8C != 1 || rs->f90 != 7 || rs->f94 != 0 || rs->f0 != 0) {
            fn_8033FBF0(7, 0, 1, 7, 0);
            rs->f84 = 7;
            rs->f88 = 0;
            rs->f8C = 1;
            rs->f90 = 7;
            rs->f94 = 0;
        }
    }
    {
        RSState_* rs = lbl_8054E1C8;
        if (rs->f95 != 0 || rs->f0 != 0) {
            rs->f95 = 0;
            fn_80340410(0);
        }
    }
    fn_8033F820(0, 0xF, 0xF, 0xF, 8);
    fn_8033F8A0(0, 0, 0, 0, 1, 0);
    fn_8033F860(0, 7, 7, 7, 4);
    fn_8033F900(0, 0, 0, 0, 1, 0);
    fn_8033FCC0(0, 0, 0, 0xFF);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    fn_8033E6A0(FB_TEXOBJ(lbl_8054E178, self->f50), 0, 0);
    GXLoadTexObj(FB_TEXOBJ(lbl_8054E178, self->f50), 0);
    if (self->f5C == 0) {
        fn_8033F820(1, 8, 0xD, 0xC, 0xF);
        fn_8033F8A0(1, 9, 0, 0, 1, 1);
        fn_8033F860(1, 7, 7, 7, 7);
        fn_8033F900(1, 0, 0, 0, 1, 1);
        fn_8033FCC0(1, 0, 1, 0xFF);
        fn_8033E6A0(FB_TEXOBJ(lbl_8054E178, self->f54), 0, 0);
        GXLoadTexObj(FB_TEXOBJ(lbl_8054E178, self->f54), 1);
        GXSetTevKColor(1, alpha);
        GXSetTevKColorSel(2, 0xD);
        GXSetTevKAlphaSel(2, 0x1D);
        fn_8033F820(2, 0xE, 0xF, 2, 0xF);
        fn_8033F8A0(2, 0, 0, 0, 1, 2);
        fn_8033F860(2, 7, 7, 7, 7);
        fn_8033F900(2, 0, 0, 0, 1, 2);
        GXSetTevKColor(0, col);
        GXSetTevKColorSel(3, 0xC);
        GXSetTevKAlphaSel(3, 0x1C);
        fn_8033F820(3, 0xE, 0xF, 2, 0xF);
        fn_8033F8A0(3, 0, 0, 0, 1, 1);
        fn_8033F860(3, 7, 7, 7, 7);
        fn_8033F900(3, 0, 0, 0, 1, 1);
        fn_8033F820(4, 0, 2, 4, 0xF);
        fn_8033F8A0(4, 0, 0, 0, 1, 0);
        fn_8033F860(4, 7, 7, 7, 7);
        fn_8033F900(4, 0, 0, 0, 1, 0);
        WGL_SetNumChans(0);
        fn_8021814C(5);
        lbl_8054E1C8->fA9 = 1;
        fn_8033C280(1);
    } else {
        fn_8033F820(1, 0, 8, 9, 0xF);
        fn_8033F8A0(1, 0, 0, 0, 1, 0);
        fn_8033F860(1, 7, 7, 7, 7);
        fn_8033F900(1, 0, 0, 0, 1, 0);
        fn_8033FCC0(1, 0, 1, 0xFF);
        fn_8033E6A0(FB_TEXOBJ(lbl_8054E178, self->f54), 0, 0);
        GXLoadTexObj(FB_TEXOBJ(lbl_8054E178, self->f54), 1);
        WGL_SetNumChans(0);
        fn_8021814C(2);
        lbl_8054E1C8->fA9 = 1;
        fn_8033C280(1);
    }
    GXBegin(0x80, 3, 4);
    GX_WRITE_F32(0.0f); GX_WRITE_F32(0.0f); GX_WRITE_F32(-0.5f);
    GX_WRITE_F32(0.0f); GX_WRITE_F32(0.0f);
    GX_WRITE_F32(1.0f); GX_WRITE_F32(0.0f); GX_WRITE_F32(-0.5f);
    GX_WRITE_F32(1.0f); GX_WRITE_F32(0.0f);
    GX_WRITE_F32(1.0f); GX_WRITE_F32(1.0f); GX_WRITE_F32(-0.5f);
    GX_WRITE_F32(1.0f); GX_WRITE_F32(1.0f);
    GX_WRITE_F32(0.0f); GX_WRITE_F32(1.0f); GX_WRITE_F32(-0.5f);
    GX_WRITE_F32(0.0f); GX_WRITE_F32(1.0f);
    fn_8028797C(lbl_8054E178->f1AFA8, self->f50);
    fn_8028797C(lbl_8054E178->f1AFA8, self->f54);
    {
        RSState_* rs = lbl_8054E1C8;
        if (rs->fB4 != 0 || rs->fF4 != 0 || rs->f0 != 0) {
            rs->fB4 = 0;
            rs->fF4 = 0;
            fn_8033FB30(1, rs->fB4, rs->fF4);
        }
    }
    GXSetCopyFilter(lbl_8054E178->f1AE59, lbl_8054E178->f1AE5A, 1, lbl_8054E178->f1AE72);
    GXSetProjection(lbl_8054E178->f1AF18, 0);
    GXLoadPosMtxImm(lbl_8054E178->f1AF58, 0);
    AFX_RestoreRS(&hw);
}

// ---- K3D_Sector_KDTree constructor and the TOOvector / TOOkdtree / TOOkdLeaf instances of this TU ---------
// TOOkdtree (+0x5C in K3D_Sector_KDTree): +0x00 TOOvector<TOOkdTreeCell, Ul, 32> cells (root node = cells.data),
// +0x0C long, +0x10 / +0x18 bounds (min, max), +0x20 long (4), +0x24 long (12), +0x28 float, +0x30 30 node
// indices. TOOkdTreeCell (0x20): 7 nodes of a 3-level subtree in heap order (node i -> children 2i+1, 2i+2), +0x1C
// word: first child cell index << 4 | 4-bit mask of the bottom nodes (3..6) that have child cells.
// TOOkdNode word: leaf pointer | 3, or an inner node.
struct MTH_tt_Vector2 { float x, y; };
struct K3D_Object_Link_Surface;
struct K3D_Sector_KDTree_Desc { float f0; };
struct K3D_Sector_KDTree_Leave {
    void* sub;                    // +0x0 K3D_Sub_Sector*
    MTH_tt_Vector2 min;           // +0x4
    MTH_tt_Vector2 max;           // +0xC
};

extern char lbl_804A807C[0x480];                     // K3D heap
extern "C" void fn_800403C4(void* heap, void* p);    // heap free
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // heap realloc
extern "C" void* fn_80076B78(unsigned long size);    // operator new (K3D heap)
inline void* operator new(unsigned long n) { return fn_80076B78(n); }
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

template <int N> unsigned long MTH_CountBits(unsigned long v);

template <class T, class U, int N>
class TOOvector {
public:
    T* data;                      // +0
    U count;                      // +4
    U maxSize;                    // +8 (+6 for unsigned short)
    ~TOOvector();
    bool SetMaxSize(unsigned long n);
    void SetSize(unsigned long n);
};

struct TOOkdNode { unsigned long w0; };
struct TOOkdTreeCell {
    TOOkdNode nodes[7];           // +0x00
    unsigned long w1C;            // +0x1C first child cell << 4 | child mask
};
struct TOOkdNodeIndex {
    unsigned long cell : 24;
    unsigned long sub : 8;
};

// the TOOkdTreeCell vector members live in another TU
template <> TOOvector<TOOkdTreeCell, unsigned long, 32>::~TOOvector();
template <> bool TOOvector<TOOkdTreeCell, unsigned long, 32>::SetMaxSize(unsigned long n);
template <> void TOOvector<TOOkdTreeCell, unsigned long, 32>::SetSize(unsigned long n);

template <class T, int N>
class TOOkdLeaf {
public:
    TOOvector<T*, unsigned short, 0> values;   // +0
    K3D_Sector_KDTree_Leave* ref;              // +8
    TOOkdLeaf();
    ~TOOkdLeaf();
};

template <class T, class V, int N>
class TOOkdtree {
public:
    TOOvector<TOOkdTreeCell, unsigned long, 32> cells;   // +0x00
    long f0C;                     // +0x0C
    V min;                        // +0x10
    V max;                        // +0x18
    long f20;                     // +0x20
    long f24;                     // +0x24
    float f28;                    // +0x28
    long f2C;                     // +0x2C
    TOOkdNodeIndex stack[30];     // +0x30
    ~TOOkdtree();
    void DestroyTree();
    void DestroyNode(TOOkdNode* node);
    void ComputeChildPointers(const TOOkdNode* node, TOOkdNode** c0, TOOkdNode** c1);
    TOOkdNodeIndex uNodeAddressToIndex(const TOOkdNode* node);
    void Init();
};

class K3D_Sector {
public:
    K3D_Sector(unsigned short id);
    virtual ~K3D_Sector();
    char p004[0xB - 4];
    unsigned char fB;             // +0x0B sector kind (2 = KD-tree)
    char p00C[0x20 - 0xC];
    float f20;                    // +0x20
};

class K3D_Sector_KDTree : public K3D_Sector {
public:
    K3D_Sector_KDTree(unsigned short id, const K3D_Sector_KDTree_Desc& desc);
    virtual ~K3D_Sector_KDTree();
    char p024[0x4C - 0x24];
    TOOvector<K3D_Sector_KDTree_Leave, unsigned long, 0> leaves;         // +0x4C
    void* sub58;                                                         // +0x58 whole-sector K3D_Sub_Sector*
    TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4> tree;          // +0x5C
    char p104[0x35C - 0x104];
    unsigned long objCounter;                                            // +0x35C
};

// The member constructors (TOOvector: zeroed; TOOkdtree: zeroed cell vector, 30 zeroed node indices, depth 4,
// infinite bounds) are inline in the original; the check compiler does not inline template constructors, so
// they are written out here in the same order.
K3D_Sector_KDTree::K3D_Sector_KDTree(unsigned short id, const K3D_Sector_KDTree_Desc& desc) : K3D_Sector(id) {
    leaves.data = 0;
    leaves.count = 0;
    leaves.maxSize = 0;
    tree.cells.data = 0;
    tree.cells.count = 0;
    tree.cells.maxSize = 0;
    TOOkdNodeIndex* p = tree.stack;
    do {
        p->cell = 0;
        p->sub = 0;
        p++;
    } while (p < tree.stack + 30);
    tree.f20 = 4;
    tree.f24 = 0;
    tree.f28 = 0.0f;
    tree.min.x = -3.4028235e38f;
    tree.min.y = -3.4028235e38f;
    tree.max.x = 3.4028235e38f;
    tree.max.y = 3.4028235e38f;
    fB = 2;
    f20 = desc.f0;
    tree.Init();
    tree.f20 = 4;
    tree.f24 = 12;
    tree.f28 = desc.f0;
    objCounter = 10000000;
    sub58 = 0;
}

template <class T, int N>
TOOkdLeaf<T, N>::~TOOkdLeaf() {
}

template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

template <class T, class U, int N>
bool TOOvector<T, U, N>::SetMaxSize(unsigned long n) {
    if (n != maxSize) {
        if (count > n) count = n;
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) return 0;
        data = p;
        maxSize = n;
    }
    return 1;
}

template <class T, class V, int N>
TOOkdtree<T, V, N>::~TOOkdtree() {
    DestroyTree();
}

template <class T, class V, int N>
void TOOkdtree<T, V, N>::DestroyTree() {
    if (cells.count != 0) {
        DestroyNode(cells.data->nodes);
        cells.SetMaxSize(0);
        cells.data = 0;
    }
}

template <class T, class V, int N>
void TOOkdtree<T, V, N>::DestroyNode(TOOkdNode* node) {
    unsigned long w = node->w0;
    if ((w & 3) == 3) {
        delete (TOOkdLeaf<T, N>*)(w & ~3);
    } else {
        TOOkdNode* c0;
        TOOkdNode* c1;
        ComputeChildPointers(node, &c0, &c1);
        DestroyNode(c0);
        DestroyNode(c1);
    }
}

template <class T, class V, int N>
void TOOkdtree<T, V, N>::ComputeChildPointers(const TOOkdNode* node, TOOkdNode** c0, TOOkdNode** c1) {
    TOOkdNodeIndex idx = uNodeAddressToIndex(node);
    unsigned long sub = idx.sub;
    if (sub < 3) {
        *c0 = (TOOkdNode*)node + (sub + 1);
        *c1 = *c0 + 1;
    } else {
        unsigned long w = cells.data[idx.cell].w1C;
        unsigned long first = (w & ~0xF) >> 4;
        first += MTH_CountBits<4>((w & 0xF) & ((1 << (sub - 3)) - 1)) * 2;
        *c0 = cells.data[first].nodes;
        *c1 = cells.data[first + 1].nodes;
    }
}

template <class T, class V, int N>
TOOkdNodeIndex TOOkdtree<T, V, N>::uNodeAddressToIndex(const TOOkdNode* node) {
    TOOkdNodeIndex idx;
    unsigned long sub = ((unsigned long)node >> 2) & 7;
    idx.cell = (TOOkdTreeCell*)((TOOkdNode*)node - sub) - cells.data;
    idx.sub = sub;
    return idx;
}

template <class T, class V, int N>
void TOOkdtree<T, V, N>::Init() {
    cells.SetMaxSize(16);
    cells.SetSize(1);
    cells.data->w1C = 0;
    cells.data->nodes[0].w0 = (unsigned long)new TOOkdLeaf<T, N> + 3;
    f0C = 0;
}

// Emitted in address order.
template TOOvector<K3D_Sector_KDTree_Leave, unsigned long, 0>::~TOOvector();
template bool TOOvector<K3D_Sector_KDTree_Leave, unsigned long, 0>::SetMaxSize(unsigned long);
template TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4>::~TOOkdtree();
template void TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4>::DestroyTree();
template void TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4>::DestroyNode(TOOkdNode*);
template TOOkdLeaf<K3D_Object_Link_Surface, 4>::~TOOkdLeaf();
template TOOvector<K3D_Object_Link_Surface*, unsigned short, 0>::~TOOvector();
template bool TOOvector<K3D_Object_Link_Surface*, unsigned short, 0>::SetMaxSize(unsigned long);
template void TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4>::ComputeChildPointers(const TOOkdNode*,
                                                                                          TOOkdNode**, TOOkdNode**);
template TOOkdNodeIndex TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4>::uNodeAddressToIndex(const TOOkdNode*);
template void TOOkdtree<K3D_Object_Link_Surface, MTH_tt_Vector2, 4>::Init();
