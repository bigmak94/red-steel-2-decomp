// Render sector and state helpers, 0x80217BD4-0x802191E0 (packet D0060).
// K3D_S: the K3D renderer (lbl_8054E178): +0x104 K3D_Sector* (current sector), +0x418 flags (bit 0x10),
// +0x430 K3D_Sub_* (+0x130 long), +0x5C0/+0x5C4 viewport size, +0x5C8/+0x5CC viewport origin,
// +0x1AFA8 AFX_S_Buffers* (EFB copy and texture manager).
// RSState_: the render state block (lbl_8054E1C8): +0x0 long, +0xAA byte (mode), +0x1BC/+0x1C0 pixel format,
// +0x1E8/+0x1EC/+0x1F0 fog cache, +0x1F4/+0x1F8 copy-clear cache.
// K3D_Sector: vtable slot 1 (0x0C) takes a node and returns int, slot 6 (0x20) is called without arguments.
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

class K3D_Sector {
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

class AFX_S_Buffers {
public:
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
    K3D_Sector* f104;            // +0x104 current sector
    char p108[0x418 - 0x108];
    unsigned long f418;          // +0x418 flags
    char p41C[0x430 - 0x41C];
    K3D_Sub_* f430;              // +0x430
    char p434[0x47C - 0x434];
    long f47C;                   // +0x47C
    char p480[0x5BC - 0x480];
    long f5BC;                   // +0x5BC
    unsigned long f5C0;          // +0x5C0 viewport width
    unsigned long f5C4;          // +0x5C4 viewport height
    unsigned long f5C8;          // +0x5C8 viewport x
    unsigned long f5CC;          // +0x5CC viewport y
    char p5D0[0x870 - 0x5D0];
    unsigned long f870;          // +0x870
    unsigned long f874;          // +0x874
    char p878[0x1AFA8 - 0x878];
    AFX_S_Buffers* f1AFA8;       // +0x1AFA8 EFB copy / texture manager
};

struct RSState_ {
    long f0;                     // +0x0
    char p004[0xAA - 4];
    unsigned char fAA;           // +0xAA current mode byte
    char pAB[0x1BC - 0xAB];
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
extern "C" void fn_8021817C(K3D_Sector* self);
extern "C" void fn_8021839C(K3D_Sector* self);
extern "C" void fn_8033FC30(long a, long b, long c);
extern "C" void fn_8033FE20(unsigned long v);
extern "C" void fn_80218334(long a, long b);
extern "C" void fn_802182C8(unsigned long* clr, unsigned long z);
extern "C" void fn_8021814C(unsigned char v);
extern "C" void fn_80217E5C(K3D_Sector* self, RNode_* n);
extern "C" long fn_80287638(void* mgr, long z, unsigned long w, unsigned long h, long fmt);
extern "C" unsigned long fn_80026B40(unsigned long v);
extern "C" void fn_8033F820(long a, long b, long c, long d, long e);
extern "C" void fn_8033F860(long a, long b, long c, long d, long e);
extern "C" void fn_8033F8A0(long a, long b, long c, long d, long e, long f);
extern "C" void fn_8033F900(long a, long b, long c, long d, long e, long f);
extern "C" void GXSetPixelFmt(long a, long b);
extern "C" void GXSetCopyClear(void* color, unsigned long z);
extern "C" void GXSetCopyFilter(long a, long b, long c, long d);
extern "C" void GXSetTevKColor(long id, void* color);
extern "C" void GXSetTevKColorSel(long stage, long sel);
extern "C" void GXSetTevKAlphaSel(long stage, long sel);
extern "C" void GXSetViewport(float x, float y, float w, float h, float nearZ, float farZ);
void AFX_SaveRS(WGL_HW_States* s);
void AFX_RestoreRS(WGL_HW_States* s);

// NONMATCHING: 92% the save of the list pointer and the loop registers differ (r24-r31 in the target); logic verified
extern "C" void fn_80217BD4(K3D_Sector* self, SecList_* list, long flag) {
    if (list->count == 0) return;
    lbl_8054E178->s7(0x40, 0);
    self->f58 = 0;
    self->f5C = 1;
    unsigned long count = list->count;
    self->s6();
    unsigned long i = 0;
    unsigned long off = 0;
    for (; i < count; i++, off += 4) {
        RNode_* obj = list->items[i];
        if (self->s1(obj) == 0) continue;
        unsigned long f = obj->f010 & 8;
        if (f != 0) {
            if (flag == 0) continue;
        } else {
            if (flag != 0) continue;
        }
        if (self->f58 == 0 && obj->f134 != 0) {
            lbl_8054E178->f104 = self;
            self->f14 = 0x2000;
            self->s6();
        }
        fn_80217E5C(self, obj);
    }
}

// NONMATCHING: 99% register allocation of the loop counter differs by one register; logic verified
extern "C" void fn_80217D04(K3D_Sector* self, SecList_* list) {
    if (list->count == 0) return;
    lbl_8054E178->s7(0x40, 0);
    self->f58 = 0;
    self->f5C = 0;
    long i = 0;
    unsigned long n = list->count;
    for (; (unsigned long)i < n; i++) {
        RNode_* obj = list->items[i];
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

extern "C" void fn_80217E5C(K3D_Sector* self, RNode_* n) {
    RNode_* c = n->f134;
    if (c == 0) return;
    c->f130 = n->f130;
    RVirt_* o = c->f0BC;
    if (o == 0) return;
    o->s16(c);
}

extern "C" long fn_80217E94() { return 0; }

extern "C" long fn_80217E9C(K3D_Sector* o) {
    if (o->f5C != 0) return fn_8020AD6C(0);
    if (o->f60 == 0) return fn_8020AD6C(2);
    return fn_8020AD6C(1);
}

// NONMATCHING: 89% the target re-compares the cached fog values with themselves (cmplw r31,r31; cmpw r30,r30), which the compiler folds here; logic verified
extern "C" void fn_80217ECC() {
    lbl_8054E178->f418 |= 0x10;
    unsigned long on = 0;
    if (lbl_8054E178->f418 & 0x10) {
        if (lbl_8054E178->f5BC != 0) on = 1;
    }
    lbl_8054E178->RSFogged(on);
    RSState_* rs = lbl_8054E1C8;
    unsigned long b = rs->f1F0;
    long a = rs->f1EC;
    if (rs->f1E8 != 0 || b != b || a != a || rs->f0 != 0) {
        fn_8033FC30(0, a, b);
        rs->f1E8 = 0;
        rs->f1EC = a;
        rs->f1F0 = b;
    }
}

extern "C" void fn_80217F80() {}

extern "C" void fn_80217F84(K3D_Sector* self) {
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
    unsigned long c8 = c10;
    GXSetTevKColor(0, &c8);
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

// NONMATCHING: 89% the texture-manager loads are ordered differently (register choice); logic verified
extern "C" void fn_8021817C(K3D_Sector* self) {
    WGL_HW_States hw;
    AFX_SaveRS(&hw);
    GXSetCopyFilter(0, 0, 0, 0);
    K3D_S* k = lbl_8054E178;
    unsigned short w = k->f5C0;
    unsigned short h = k->f5C4;
    self->f50 = fn_80287638(k->f1AFA8, 0, w, h, 6);
    if (self->f5C != 0) {
        unsigned long c1c = 0;
        fn_802182C8(&c1c, 0xFFFFFF);
    } else {
        unsigned long c18 = lbl_8054FE1C;
        fn_802182C8(&c18, 0xFFFFFF);
    }
    k = lbl_8054E178;
    k->f1AFA8->FB_CopyEFB_VP(self->f50, 0, 0, (unsigned short)k->f870, (unsigned short)k->f874, 0, 0,
                             (_GXTexFmt)6, 1, 0, 0);
    k = lbl_8054E178;
    w = k->f5C0;
    h = k->f5C4;
    self->f54 = fn_80287638(k->f1AFA8, 0, w, h, 6);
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
