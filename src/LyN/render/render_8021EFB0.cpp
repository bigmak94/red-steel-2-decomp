// K3D_material_WiiBrush (material with a 2-layer texture view set) and render helpers, 0x8021EFB0-0x8021FBFC
// (packet D0078).
// K3D_View (0x14 bytes): +0x00 K3D_texture*, +0x04 data pointer, +0x08 long (stride), +0x0C ushort blocks per row,
// +0x0E ushort width-1, +0x10 ushort height-1. K3D_ViewF adds a flag word at +0x14 (checked by fn_8021FA40/FB6C).
// K3D_Layer (0x60 bytes, the object at this+0x5C): views at +0x00, +0x14, +0x28 (flagged), bits buffer +0x54, +0x5C ptr.
// K3D_texture: +0x00 flags word (bits 0x100/0x200/0x400), +0x04 data ptr, +0x08/+0x0A ushort w/h, +0x10 byte (must be 0
// for view init), +0x24 ushort (memory size argument), +0x28 pointer (mip filter), +0x2C byte bit0 (flag 0x10).
// lbl_8054E178 is the K3D renderer root: virtual slot 0x6C = allocate view data, slot 0x70 = release.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern void* lbl_8054E178;                       // K3D renderer root
extern float lbl_8054F060;                       // 0.0f
extern float lbl_8054F078;                       // 1.0f

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);                       // heap alloc
extern "C" void* fn_80040290(void* heap, unsigned long size);                       // heap alloc
extern "C" void* fn_800401B0(void* heap, unsigned long count, unsigned long align, unsigned long zero);
extern "C" void fn_80040488(void* heap, void* p);                                   // heap free
extern "C" void fn_800403C4(void* heap, void* p);                                   // heap free
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* __ct__21K3D_material_WiiBrushFv(void* self);

extern "C" void* fn_80226F68(void* self, unsigned long arg);                        // K3D_material_WiiMultiTex ctor
extern "C" void fn_80226FE4(void* self, short flags);                               // K3D_material_WiiMultiTex dtor
extern "C" void fn_802A5A10(void* p);                                               // operator delete
extern "C" void StartLevelBasic__24K3D_material_WiiMultiTexFv(void* self);
extern "C" long fn_802272C4(void* self, char* pc);                                  // sub-block load, returns bytes
extern "C" unsigned long fn_8002CCDC(char** pp, unsigned long n, unsigned long a, unsigned long b);  // read value
extern "C" void fn_80083024(const char* fmt, const char* name, unsigned long version, unsigned long max, ...);
extern "C" void fn_80239D88(void* self, void* buf, void* data, unsigned long w, unsigned long h);
extern "C" void fn_80239D98(void* self, void* layer, void* buf, unsigned long level, unsigned long w, unsigned long h);
extern "C" void fn_8001D228(unsigned short flags, unsigned long level, unsigned long* w, unsigned long* h,
                            void* src, void* dst, void* p28, float t);

void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* dst, const MTH_tt_Vector3* v, float s);

// K3D renderer root (lbl_8054E178): the first virtual sits at vtable offset 0x08, so the fillers cover 0x08-0x68.
// vf6c and vf70 are the slots used here.
class K3D_Root {
public:
    virtual void d00();     virtual void d04();     virtual void d08();     virtual void d0c();
    virtual void d10();     virtual void d14();     virtual void d18();     virtual void d1c();
    virtual void d20();     virtual void d24();     virtual void d28();     virtual void d2c();
    virtual void d30();     virtual void d34();     virtual void d38();     virtual void d3c();
    virtual void d40();     virtual void d44();     virtual void d48();     virtual void d4c();
    virtual void d50();     virtual void d54();     virtual void d58();     virtual void d5c();
    virtual void d60();
    virtual void* vf6c(void* tex, void* out, unsigned long flag);
    virtual void vf70(void* tex);
};

// virtual calls on the renderer root
inline void* K3D_Call6C(void* root, void* tex, void* out, unsigned long flag) {
    return ((K3D_Root*)root)->vf6c(tex, out, flag);
}
inline void K3D_Call70(void* root, void* tex) {
    ((K3D_Root*)root)->vf70(tex);
}

class K3D_texture {
public:
    unsigned long flags00;                       // +0x00
    void* p04;                                   // +0x04
    unsigned short w08;                          // +0x08
    unsigned short h0A;                          // +0x0A
    char p0C[4];
    unsigned char b10;                           // +0x10
    char p11[0x24 - 0x11];
    unsigned short h24;                          // +0x24
    char p26[0x28 - 0x26];
    void* p28;                                   // +0x28
    unsigned char b2C;                           // +0x2C
    unsigned long u32_GetMemNeeded(unsigned long size, unsigned long count);
    unsigned char u8_GetNumMipMapLevel();
};

// View: a texture plus its data pointer and dimensions (see the header comment).
struct K3D_View {
    K3D_texture* tex;                            // +0x00
    void* data;                                  // +0x04
    long f08;                                    // +0x08
    unsigned short blocks;                       // +0x0C
    unsigned short w1;                           // +0x0E (width - 1)
    unsigned short h1;                           // +0x10 (height - 1)
};

// View with a trailing flag word at +0x14.
struct K3D_ViewF {
    K3D_View v;
    unsigned long flag14;                        // +0x14
};

// The layer object at this+0x5C (size 0x60, the drawer objects follow it).
struct K3D_Layer {
    K3D_View v00;                                // +0x00
    K3D_View v14;                                // +0x14
    K3D_ViewF v28;                               // +0x28 (flag at +0x3C)
    char p40[0x54 - 0x40];
    void* bits54;                                // +0x54 buffer (allocated by fn_8021F91C)
    unsigned long f58;                           // +0x58
    void* p5C;                                   // +0x5C

    K3D_Layer() : bits54(0), p5C(0) {}
};

// Identity helper: its parameter copy raises the allocation weight of the value (register order of fn_8021F714).
inline unsigned long K3D_Pass(unsigned long v) { return v; }

// Sub-object at this+0x20: its texture is at +0x48.
struct K3D_BrushSub {
    char p00[0x48];
    K3D_texture* tex48;                          // +0x48
};

// Base class K3D_material_WiiMultiTex: its ctor (fn_80226F68) and dtor (fn_80226FE4) are not renamed yet, so this
// stand-in base calls them from inline ctor/dtor. It has no data and no virtuals: the vptr of the derived class sits
// at +0x00 and is stored after the base ctor call, as in the target.
#pragma always_inline on
struct K3D_WiiMultiTexBase {
    K3D_WiiMultiTexBase(unsigned long n) { fn_80226F68(this, n); }
    ~K3D_WiiMultiTexBase() { fn_80226FE4(this, 0); }
};
#pragma always_inline reset

class K3D_material_WiiBrush : public K3D_WiiMultiTexBase {
public:
    K3D_material_WiiBrush();
    virtual ~K3D_material_WiiBrush();
    virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14();
    virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24();
    virtual void vf28(); virtual void vf2c(); virtual void vf30(); virtual void vf34();
    virtual long b_Copy(K3D_material_WiiBrush* src, unsigned long flags);   // slot 0x3C

    // Span drawers over the layer (direction +1 left to right, -1 right to left).
    class Drawer {
    public:
        Drawer(K3D_Layer* o, short m) : owner(o), mode(m) {}
        virtual ~Drawer() {}
        K3D_Layer* owner;                        // +0x04
        short mode;                              // +0x08
    };
    class DrawerL2R : public Drawer {
    public:
        DrawerL2R(K3D_Layer* o) : Drawer(o, 1) {}
        virtual ~DrawerL2R();
        static void operator delete(void* p) { fn_802A5A10(p); }
    };
    class DrawerR2L : public Drawer {
    public:
        DrawerR2L(K3D_Layer* o) : Drawer(o, -1) {}
        virtual ~DrawerR2L();
        static void operator delete(void* p) { fn_802A5A10(p); }
    };

    long u32_Load(char* data);
    K3D_material_WiiBrush* po_Duplicate(unsigned long flags);
    const char* spstr_GetClassName();
    const char* pstr_GetClassName() const;

    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    char p04[0x1C - 0x04];
    unsigned long w1C;                           // +0x1C
    K3D_BrushSub* sub20;                         // +0x20
    char p24[0x2C - 0x24];
    unsigned long w2C, w30, w34, w38;            // +0x2C..+0x38
    char p3C[0x4C - 0x3C];
    unsigned long w4C;                           // +0x4C
    unsigned long w50;                           // +0x50
    unsigned long w54;                           // +0x54
    char p58[4];
    K3D_Layer layer;                             // +0x5C (size 0x60)
    DrawerL2R drawerL2R;                         // +0xBC
    DrawerR2L drawerR2L;                         // +0xC8
    char pD4[0x16C - 0xD4];
    unsigned long w16C, w170, w174;              // +0x16C..+0x174
};

// 2D affine transform of (px, py) by the 2x3 float matrix m: out = (m0*x + m1*y + m2, m3*x + m4*y + m5).
extern "C" void fn_8021EFB0(float* out, const float* px, const float* py, const float* m) {
    float a3 = m[1] * *py;
    out[0] = m[2] + (m[0] * *px + a3);
    out[1] = m[5] + (m[3] * *px + (m[4] * *py));
}

void WGL_Position3f32(float x, float y, float z) {
    *(volatile float*)0xCC008000 = x;
    *(volatile float*)0xCC008000 = y;
    *(volatile float*)0xCC008000 = z;
}

extern "C" void fn_8021F008(float x, float y) {
    *(volatile float*)0xCC008000 = x;
    *(volatile float*)0xCC008000 = y;
}

// dst += v * (-(dst . v))  (projection of dst off v)
extern "C" void fn_8021F018(MTH_tt_Vector3* dst, const MTH_tt_Vector3* v) {
    register float p1, p0, q2;
    register MTH_tt_Vector3* rd = dst;
    register const MTH_tt_Vector3* rv = v;
    asm {
        psq_l p1, 4(rd), 0, 0
        psq_l p0, 4(rv), 0, 0
        psq_l q2, 0(rd), 0, 0
        ps_mul p1, p1, p0
        psq_l p0, 0(rv), 0, 0
        ps_madd p0, q2, p0, p1
        ps_sum0 p0, p0, p1, p1
        fneg p1, p0
    }
    MTH_Vec3AddScaleEqual(dst, v, p1);
}

// Constructor: base ctor (kind 4), vtable, then the zeroed fields and the two drawers (owner = layer).
// always_inline: without it the member ctors (K3D_Layer, the drawers) are called out of line; the target inlines them.
#pragma always_inline on
K3D_material_WiiBrush::K3D_material_WiiBrush()
    : K3D_WiiMultiTexBase(4), w2C(0), w30(0), w34(0), w38(0), w4C(0), drawerL2R(&layer), drawerR2L(&layer),
      w16C(0), w170(0), w174(0) {
    w50 = 0;
    w54 = 0;
}

#pragma always_inline reset

// Destructor: the drawers, then the base dtor; frees through the K3D heap when deleting.
// NONMATCHING: 93.3% the inlined stand-in base dtor adds a redundant this != 0 test before fn_80226FE4 (logic
// verified). Exact once fn_80226F68/fn_80226FE4 carry their real K3D_material_WiiMultiTex ctor/dtor names and
// K3D_WiiMultiTexBase is replaced by the real base class (the target calls the base dtor out of line).
K3D_material_WiiBrush::~K3D_material_WiiBrush() {
}

// Drawer destructors (0x8021F0E4, 0x8021F128): defined after ~K3D_material_WiiBrush, out of address order on purpose
// (defined earlier they are inlined into it, the target calls them).
K3D_material_WiiBrush::DrawerL2R::~DrawerL2R() {
}

K3D_material_WiiBrush::DrawerR2L::~DrawerR2L() {
}

// Loads a sub-block: version (2 bytes), optional second word; returns bytes consumed.
// NONMATCHING: 99.2% register allocation (data and version swapped: r30/r31; logic verified)
long K3D_material_WiiBrush::u32_Load(char* data) {
    char* p = data;
    unsigned long version = fn_8002CCDC(&p, 2, 0, 0);
    if (version < 1) {
        return 0;
    }
    if (version > 2) {
        fn_80083024("[K3D]FAT0014: Can't load %s info, too recent for this LyN version (data version : %d, max supported : %d). \n",
                    "WiiBrush Material", version, 2);
        return 0;
    }
    if (version == 1) {
        if (fn_8002CCDC(&p, 2, 0, 0) < 3) {
            return 0;
        }
    }
    p += fn_802272C4(this, p);
    if (version == 1) {
        w1C = 2;
    }
    return p - data;
}

const char* K3D_material_WiiBrush::spstr_GetClassName() {
    return "K3D_material_WiiBrush";
}

const char* K3D_material_WiiBrush::pstr_GetClassName() const {
    return "K3D_material_WiiBrush";
}

extern "C" unsigned long fn_8021F2DC() {
    return 0x194;
}

// Clone: allocate, construct, copy from this.
K3D_material_WiiBrush* K3D_material_WiiBrush::po_Duplicate(unsigned long flags) {
    K3D_material_WiiBrush* p = (K3D_material_WiiBrush*)fn_8001CBD8(lbl_804A807C, 0x194);
    if (p != 0) {
        p = (K3D_material_WiiBrush*)__ct__21K3D_material_WiiBrushFv(p);
    }
    p->b_Copy(this, flags);
    return p;
}

extern "C" void fn_8021F354(K3D_material_WiiBrush* self) {
    K3D_texture* tex = self->sub20->tex48;
    if (tex == 0) return;
    void* p = ((K3D_Root*)lbl_8054E178)->vf6c(tex, 0, 0);
    if (p == 0) return;
    memset(p, 0, tex->u32_GetMemNeeded(tex->h24, 1));
    ((K3D_Root*)lbl_8054E178)->vf70(tex);
}

extern "C" void fn_8021F3EC(K3D_material_WiiBrush* self) {
    unsigned long saved = self->w1C;
    self->w1C = 1;
    StartLevelBasic__24K3D_material_WiiMultiTexFv(self);
    self->w1C = saved;
}

extern "C" void fn_8021F5F0(K3D_View* v, K3D_texture* t);
extern "C" bool fn_8021F620(K3D_View* v, void* root, unsigned long flag);
extern "C" void fn_8021F6BC(K3D_View* v, void* root);
extern "C" bool fn_8021FA40(K3D_ViewF* v, void* root, unsigned long flag);
extern "C" void fn_8021FB6C(K3D_ViewF* v, void* root);

// Mip chain generation for the layer's view.
extern "C" void fn_8021F428(K3D_material_WiiBrush* self) {
    K3D_Layer* x = &self->layer;
    K3D_texture* tex = self->sub20->tex48;
    fn_8021F5F0(&x->v00, tex);
    if (fn_8021F620(&x->v00, lbl_8054E178, 0)) {
        unsigned long nmip = x->v00.tex->u8_GetNumMipMapLevel();
        if (nmip > 1) {
            unsigned short fl = 0;
            unsigned long w = x->v00.w1 + 1;
            unsigned long h = x->v00.h1 + 1;
            K3D_texture* t = x->v00.tex;
            unsigned long flags = t->flags00;
            if (flags & 0x100) {
                fl |= 1;
            }
            if (flags & 0x200) {
                fl |= 2;
            }
            if (flags & 0x400) {
                fl |= 4;
            }
            if (t->b2C & 1) {
                fl |= 0x10;
            }
            void* buf = fn_80040290(lbl_804A807C, w * h * 4);
            fn_80239D88(self, buf, x->v00.data, w, h);
            for (unsigned long i = 1; i < nmip; i++) {
                float t = (float)i / (float)(nmip - 1);
                fn_8001D228(fl, i, &w, &h, buf, buf, x->v00.tex->p28, t);
                fn_80239D98(self, x, buf, i, w, h);
            }
            fn_80040488(lbl_804A807C, buf);
        }
        fn_8021F6BC(&x->v00, lbl_8054E178);
    }
}

// Initializes a view from its texture: data pointer from the renderer, blocks per row and stride.
extern "C" void fn_8021F5F0(K3D_View* v, K3D_texture* t) {
    v->tex = t;
    v->data = 0;
    v->w1 = (unsigned short)(t->w08 - 1);
    v->h1 = (unsigned short)(t->h0A - 1);
}

extern "C" bool fn_8021F620(K3D_View* v, void* root, unsigned long flag) {
    K3D_texture* t = v->tex;
    if (t != 0 && t->p04 != 0 && t->b10 == 0) {
        v->data = K3D_Call6C(root, t, &v->f08, flag);
        v->blocks = (unsigned short)((v->w1 >> 2) + 1);
        v->f08 = (v->blocks << 4) - 6;
    }
    return v->data != 0;
}

extern "C" void fn_8021F6BC(K3D_View* v, void* root) {
    if (v->data != 0) {
        K3D_Call70(root, v->tex);
    }
    v->tex = 0;
    v->data = 0;
}

// Samples the RGBA8 texture of the view at the wrapped UV (pf[0], pf[1]) (fractional part, negative wrapped to [0, 1)).
// RGBA8 tiles are 4x4 texels of 64 bytes: AR words at +0x00, GB words at +0x20, two texels per word (even x = high half).
// Returns the texel packed as R | G << 8 | B << 16 | A << 24.
// NONMATCHING: 96.5% only the destination register of the first final or differs (logic verified);
// fn_802A61DC = __cvt_fp2unsigned (runtime helper not yet named)
extern "C" unsigned long fn_8021F714(K3D_material_WiiBrush* self, float* pf) {
    K3D_View v;
    unsigned long result = 0;
    fn_8021F5F0(&v, self->sub20->tex48);
    if (fn_8021F620(&v, lbl_8054E178, 1)) {
        float fracx = pf[0] - (float)(int)pf[0];
        float fracy = pf[1] - (float)(int)pf[1];
        if (fracx < 0.0f) {
            fracx = 1.0f + fracx;
        }
        if (fracy < 0.0f) {
            fracy = 1.0f + fracy;
        }
        unsigned long yt = (unsigned long)(fracy * (float)v.h1);
        unsigned long xt = (unsigned long)(fracx * (float)v.w1);
        bool even = (xt & 1) == 0;
        unsigned long* p = (unsigned long*)v.data + (((xt >> 2) + (yt >> 2) * v.blocks) << 4) + ((xt & 3) >> 1) + ((yt & 3) << 1);
        unsigned long sb = K3D_Pass(even ? 16 : 0);
        unsigned long sa = even ? 24 : 8;
        unsigned long sg = even ? 24 : 8;
        unsigned long sr = even ? 16 : 0;
        unsigned long gb = p[8];
        unsigned long ar = p[0];
        unsigned char b = gb >> sb;
        unsigned char a = ar >> sa;
        unsigned char g = gb >> sg;
        unsigned char r = ar >> sr;
        result = (r | (g << 8)) | ((a << 24) | (b << 16));
    }
    fn_8021F6BC(&v, lbl_8054E178);
    return result;
}


// NONMATCHING: 99.5% the target loads the height (+0x10) before the width (+0xe); logic verified
extern "C" long fn_8021F91C(K3D_Layer* x) {
    if (x->p5C != 0) {
        return fn_8021FA40(&x->v28, lbl_8054E178, 0) != false;
    }
    if (!fn_8021F620(&x->v14, lbl_8054E178, 1)) {
        return 0;
    }
    if (!fn_8021F620(&x->v00, lbl_8054E178, 0)) {
        fn_8021F6BC(&x->v14, lbl_8054E178);
        return 0;
    }
    if (!fn_8021FA40(&x->v28, lbl_8054E178, 0)) {
        fn_8021F6BC(&x->v14, lbl_8054E178);
        fn_8021F6BC(&x->v00, lbl_8054E178);
        return 0;
    }
    unsigned long n = (x->v00.w1 + 1) * (x->v00.h1 + 1);
    x->bits54 = fn_800401B0(lbl_804A807C, (n >> 3) + ((n & 7) != 0), 0x20, 1);
    memset(x->bits54, 0, n >> 3);
    return 1;
}

extern "C" bool fn_8021FA40(K3D_ViewF* v, void* root, unsigned long flag) {
    if (v->flag14 == 0) {
        return 1;
    }
    K3D_texture* t = v->v.tex;
    if (t != 0 && t->p04 != 0 && t->b10 == 0x11) {
        v->v.data = K3D_Call6C(root, t, &v->v.f08, flag);
        v->v.blocks = (unsigned short)((v->v.w1 >> 3) + 1);
        v->v.f08 = (v->v.blocks << 3) - 6;
    }
    return v->v.data != 0;
}

extern "C" void fn_8021FAF0(K3D_Layer* x) {
    if (x->p5C != 0) {
        fn_8021FB6C(&x->v28, lbl_8054E178);
    } else {
        fn_8021F6BC(&x->v00, lbl_8054E178);
        fn_8021F6BC(&x->v14, lbl_8054E178);
        fn_8021FB6C(&x->v28, lbl_8054E178);
        fn_800403C4(lbl_804A807C, x->bits54);
        x->bits54 = 0;
    }
}

extern "C" void fn_8021FB6C(K3D_ViewF* v, void* root) {
    if (v->flag14 != 0) {
        if (v->v.data != 0) {
            K3D_Call70(root, v->v.tex);
        }
        v->v.tex = 0;
        v->v.data = 0;
    }
}

extern "C" bool fn_8021FBD0(K3D_material_WiiBrush* self) {
    return fn_8021F91C(&self->layer) != 0;
}
