// K3D_material_WiiBrush::Drawer texel decode, colour blends and dilate (render TU at 0x802256DC-0x802260A0, packet D0094),
// plus the K3D_material_WiiCartoon accessors at the end of the range.
// Layout: Drawer = vptr +0x00, owner (K3D_material_WiiBrush*) +0x04, mode (short) +0x08.
// owner fields used here: +0x10 ushort clamp limit, +0x18 texel data, +0x1C word, +0x20 ushort blocks per row,
// +0x22 ushort x limit, +0x24 ushort y limit, +0x5C layer texture pointer (zero = no layer).
// Texel data: 0x40-byte blocks of 4x4 texels; a 32-bit word holds two 16-bit texels, the two bytes of each
// texel are the two channels, parity of the column picks the half-word (shift table below).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                                         // K3D heap manager
extern const unsigned long TXL_SHIFT__Q221K3D_material_WiiBrush6Drawer[4];  // {0, 8, 0x10, 0x18}: byte shifts
extern char __vt__23K3D_material_WiiCartoon[];

extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);   // K3D heap alloc
extern "C" void fn_800403C4(void* heap, void* p);                           // K3D heap free
extern "C" unsigned long* fn_802CC540(long);
extern "C" unsigned long fn_802A61DC(float);                                // float -> unsigned (__cvt_fp2unsigned)
extern "C" void* fn_80226F68(void* self, unsigned long arg);                // K3D_material_WiiMultiTex ctor
extern "C" void fn_80226FE4(void* self, unsigned long flags);               // K3D_material_WiiMultiTex dtor
extern "C" unsigned long fn_8002CCDC(char** pp, unsigned long n, unsigned long a, unsigned long b);
extern "C" long fn_802272C4(void* self, char* pc);
extern "C" void fn_80083024(const char* fmt, const char* name, unsigned long version, unsigned long max, ...);
extern "C" void fn_800268F4(unsigned long* out, void* sub);
extern "C" void fn_80227A78(void* self, unsigned long id, float v);
extern "C" void fn_80227AAC(void* self, unsigned long id, float a, float b);
extern "C" float fn_80227A94(void* self, unsigned long id);
extern "C" void fn_80227AC8(void* self, void* sub, unsigned long a, unsigned long b);

// Owner of the drawers (K3D_material_WiiBrush), only the fields these functions read.
struct WB_ {
    char p00[0x10];
    unsigned short h10;                  // +0x10 clamp limit
    char p12[0x18 - 0x12];
    unsigned long* data18;               // +0x18 texel data (words)
    unsigned long w1C;                   // +0x1C
    unsigned short bpr20;                // +0x20 blocks per row
    unsigned short xl22;                 // +0x22 x limit
    unsigned short yl24;                 // +0x24 y limit
    char p26[0x5C - 0x26];
    void* tex5C;                         // +0x5C layer texture (zero = no layer)
};

struct ABGRf_ {
    float c0;                            // +0x0
    float c1;                            // +0x4
    float c2;                            // +0x8
    float c3;                            // +0xC
    void operator=(const ABGRf_& o);
};

class K3D_material_WiiBrush {
public:
    class DrawUtils;
    class Drawer;
    class DrawerL2R;
    class DrawerR2L;
};

class K3D_material_WiiBrush::Drawer {
public:
    virtual ~Drawer();
    K3D_material_WiiBrush* owner;        // +0x04
    short mode;                          // +0x08

    void ItemTexelsForInterpo(ABGRf_* out, const long& x, const long& y) const;
    void MulColor(ABGRf_& dst, const ABGRf_& src, const float& s) const;
    void AddMulColor(ABGRf_& dst, const ABGRf_& src, const float& s) const;
    unsigned long BlendA(const float& a, const float& b) const;
    unsigned long RoundColor(const float& v) const;
    unsigned long BlendC(const unsigned long& w, const float& a, const float& b, const float& c, const float& d,
                         const unsigned long& sh) const;
    void CopyTexel(const unsigned short& a, const unsigned short& b, const unsigned short& c,
                   const unsigned short& d) const;
    void DoDilateY(const unsigned short& a, const unsigned short& b, const unsigned short& c, const short& d);
    void DoDrawTriangleFlat(const unsigned short* a, unsigned short& b, unsigned long c, const unsigned short* d,
                            unsigned short& e, unsigned long f, const unsigned short& g, const unsigned short& h,
                            const float (&m)[6]) const;
    static long b_IsNewTexel(K3D_material_WiiBrush::DrawUtils* u, const unsigned short& a, const unsigned short& b);
};

class K3D_material_WiiBrush::DrawerL2R : public K3D_material_WiiBrush::Drawer {
public:
    void DrawTriangleFlat(const unsigned short* a, unsigned short& b, unsigned long c, const unsigned short* d,
                          unsigned short& e, unsigned long f, const unsigned short& g, const unsigned short& h,
                          const float (&m)[6]) const;
};

class K3D_material_WiiBrush::DrawerR2L : public K3D_material_WiiBrush::Drawer {
public:
    void DilateY(const unsigned short& a, const unsigned short& b, const unsigned short& c, const short& d);
};

class K3D_material_WiiCartoon {
public:
    virtual ~K3D_material_WiiCartoon();
    char p04[0x20 - 0x04];
    void* sub20;                         // +0x20

    long u32_Load(char* data);
    const char* spstr_GetClassName();
    const char* pstr_GetClassName() const;
    void SetU32(unsigned long id, unsigned long v);
    unsigned long GetU32(unsigned long id) const;
    K3D_material_WiiCartoon* po_Duplicate(unsigned long flags);
};

static inline float TexByte(unsigned long w, unsigned long sh) {
    return (float)(unsigned char)(w >> sh);
}

// Texel pair p[0] / p[8] (the two 16-bit halves of a 4x4 block), shifts TXL_SHIFT[sel * 2 + 1] / [sel * 2].
#define ITEM_TEXEL(c, p, sel)                                                                      (c).c3 = TexByte((p)[0], TXL_SHIFT__Q221K3D_material_WiiBrush6Drawer[(sel) * 2 + 1]);           (c).c0 = TexByte((p)[0], TXL_SHIFT__Q221K3D_material_WiiBrush6Drawer[(sel) * 2]);               (c).c1 = TexByte((p)[8], TXL_SHIFT__Q221K3D_material_WiiBrush6Drawer[(sel) * 2 + 1]);           (c).c2 = TexByte((p)[8], TXL_SHIFT__Q221K3D_material_WiiBrush6Drawer[(sel) * 2])

// Four texels around (x, y) for bilinear interpolation: out[0] = (x, y), out[2] = next row (copy of out[0] when y is
// outside [0, y limit)), out[1] / out[3] = next column of both rows (copies when x is outside [0, x limit)).
// Texel words: 0x40-byte blocks of 4x4 texels, two texels per word; the parity of the column picks the shift pair.
// The next row is +2 words inside a block, or +owner->w1C words when crossing to the next block row (y % 4 == 3);
// the next column of an odd column is +1 word, or +15 words when crossing to the next block.
void K3D_material_WiiBrush::Drawer::ItemTexelsForInterpo(ABGRf_* out, const long& x, const long& y) const {
    long px = (x > -1) ? x : x + 1;
    long py = (y > -1) ? y : y + 1;
    long even = (px % 2) == 0;
    long blk = ((px >> 2) + (py >> 2) * ((WB_*)owner)->bpr20) * 16;
    long col = (px % 4) >> 1;
    long row = (py % 4) * 2;
    const unsigned long* a = ((WB_*)owner)->data18 + blk + col + row;
    const unsigned long* b;
    ITEM_TEXEL(out[0], a, even);
    if (y > -1 && y < (long)((WB_*)owner)->yl24) {
        b = a + ((y % 4) == 3 ? ((WB_*)owner)->w1C : 2);
        ITEM_TEXEL(out[2], b, even);
    } else {
        b = a;
        out[2] = out[0];
    }
    if (x > -1 && x < (long)((WB_*)owner)->xl22) {
        long odd = !even;
        if (odd) {
            unsigned long k = ((x % 4) / 2 == 1) ? 0xF : 1;
            a += k;
            b += k;
        }
        ITEM_TEXEL(out[1], a, odd);
        ITEM_TEXEL(out[3], b, odd);
    } else {
        out[1] = out[0];
        out[3] = out[2];
    }
}

void ABGRf_::operator=(const ABGRf_& o) {
    c0 = o.c0;
    c1 = o.c1;
    c2 = o.c2;
    c3 = o.c3;
}

void K3D_material_WiiBrush::Drawer::MulColor(ABGRf_& dst, const ABGRf_& src, const float& s) const {
    dst.c3 = src.c3 * s;
    dst.c2 = src.c2 * s;
    dst.c1 = src.c1 * s;
    dst.c0 = src.c0 * s;
}

void K3D_material_WiiBrush::Drawer::AddMulColor(ABGRf_& dst, const ABGRf_& src, const float& s) const {
    dst.c3 = dst.c3 + src.c3 * s;
    dst.c2 = dst.c2 + src.c2 * s;
    dst.c1 = dst.c1 + src.c1 * s;
    dst.c0 = dst.c0 + src.c0 * s;
}

// RoundColor(255 * ((1 - b) * a + b))
unsigned long K3D_material_WiiBrush::Drawer::BlendA(const float& a, const float& b) const {
    float v = 255.0f * ((1.0f - b) * a + b);
    return RoundColor(v);
}

// 0 for v <= 0, 255 for v >= 255, else round(v).
// fn_802A61DC = __cvt_fp2unsigned (float -> unsigned); called by name so the tail call matches the unnamed symbol.
unsigned long K3D_material_WiiBrush::Drawer::RoundColor(const float& v) const {
    if (v <= 0.0f) {
        return 0;
    }
    if (v >= 255.0f) {
        return 0xFF;
    }
    return fn_802A61DC(v + 0.5f);
}

// RoundColor(d * (c * (b - t) + t)) << sh, with t = a * byte(w >> sh)
unsigned long K3D_material_WiiBrush::Drawer::BlendC(const unsigned long& w, const float& a, const float& b,
                                                    const float& c, const float& d, const unsigned long& sh) const {
    float t = a * TexByte(w, sh);
    float v = c * (b - t) + t;
    float r = d * v;
    return RoundColor(r) << sh;
}

// DrawerR2L::DilateY swaps the first two arguments and forwards.
void K3D_material_WiiBrush::DrawerR2L::DilateY(const unsigned short& a, const unsigned short& b,
                                               const unsigned short& c, const short& d) {
    DoDilateY(b, a, c, d);
}

// Rows lo = min(a, b) .. hi: layer mode copies (row, c - d) pairs with columns c and c + d; no layer: CopyTexel(row, c + d,
// row, c) where b_IsNewTexel. Note: lo <= b always holds, so hi is always b (when a > b only row b is processed);
// the asm really compares lo, not a, with b.
void K3D_material_WiiBrush::Drawer::DoDilateY(const unsigned short& a, const unsigned short& b,
                                              const unsigned short& c, const short& d) {
    WB_* o = (WB_*)owner;
    if (o->tex5C != 0) {
        unsigned short hi = a;
        unsigned short bv = b;
        unsigned short cmd = (unsigned short)(c - d);
        unsigned short cpd = (unsigned short)(c + d);
        if (cpd > o->h10) {
            return;
        }
        unsigned short lo = (hi <= bv) ? hi : bv;
        if (lo <= bv) {
            hi = bv;
        }
        for (unsigned short yy = lo; yy <= hi; yy++) {
            CopyTexel(yy, c, yy, cmd);
            CopyTexel(yy, cpd, yy, cmd);
        }
    } else {
        unsigned short hi = a;
        unsigned short bv = b;
        unsigned short cpd = (unsigned short)(c + d);
        if (cpd > o->h10) {
            return;
        }
        unsigned short lo = (hi <= bv) ? hi : bv;
        if (lo <= bv) {
            hi = bv;
        }
        for (unsigned short yy = lo; yy <= hi; yy++) {
            if (b_IsNewTexel((DrawUtils*)owner, yy, cpd)) {
                CopyTexel(yy, cpd, yy, c);
            }
        }
    }
}

void K3D_material_WiiBrush::DrawerL2R::DrawTriangleFlat(const unsigned short* a, unsigned short& b, unsigned long c,
                                                        const unsigned short* d, unsigned short& e, unsigned long f,
                                                        const unsigned short& g, const unsigned short& h,
                                                        const float (&m)[6]) const {
    DoDrawTriangleFlat(a, b, c, d, e, f, g, h, m);
}

// DrawerL2R::DilateY (unnamed): forwards to the shared dilate.
extern "C" void fn_80225E1C(K3D_material_WiiBrush::Drawer* self, const unsigned short& a, const unsigned short& b,
                            const unsigned short& c, const short& d) {
    self->DoDilateY(a, b, c, d);
}

// Dtor: base dtor, then free when the flag (short) is positive.
extern "C" void* fn_80225E5C(void* self, short flags) {
    if (self) {
        fn_80226FE4(self, 0);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

long K3D_material_WiiCartoon::u32_Load(char* data) {
    char* p = data;
    unsigned long ver = fn_8002CCDC(&p, 2, 0, 0);
    if (ver < 3) {
        return 0;
    }
    if (ver > 3) {
        fn_80083024("[K3D]FAT0014: Can't load %s info, too recent for this LyN version (data version : %d, max supported : %d). \n",
                    "Cartoon Material", ver, 3);
        return 0;
    }
    long n = fn_802272C4(this, p);
    return (long)((p + n) - data);
}

const char* K3D_material_WiiCartoon::spstr_GetClassName() {
    return "K3D_material_WiiCartoon";
}

const char* K3D_material_WiiCartoon::pstr_GetClassName() const {
    return "K3D_material_WiiCartoon";
}

extern "C" unsigned long fn_80225F68(void* self) {
    return 0x50;
}

extern "C" void fn_80225F70(void* self, unsigned long id, float v) {
    fn_80227A78(self, id, v);
}

extern "C" void fn_80225F74(void* self, unsigned long id, float a, float b) {
    fn_80227AAC(self, id, a, b);
}

extern "C" float fn_80225F78(void* self, unsigned long id) {
    return fn_80227A94(self, id);
}

void K3D_material_WiiCartoon::SetU32(unsigned long id, unsigned long v) {
    fn_80227AC8(this, sub20, id, v);
}

unsigned long K3D_material_WiiCartoon::GetU32(unsigned long id) const {
    switch (id) {
    case 1: {
        unsigned long v;
        fn_800268F4(&v, sub20);
        return v;
    }
    case 2:
        return *((unsigned char*)sub20 + 3);
    case 3:
        return *((unsigned char*)sub20 + 0x46);
    default:
        return -1;
    }
}

// Declared before po_Duplicate, defined after it (it is small and would be inlined into the caller).
extern "C" void* fn_80225E20(void* self, unsigned long n);

// Virtual slot 0x3C (index 13) of the material vtable: copy from another material.
struct WC_VCopy_ {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void CopyFrom(void* src, unsigned long flags);
};

K3D_material_WiiCartoon* K3D_material_WiiCartoon::po_Duplicate(unsigned long flags) {
    unsigned long* tab = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx = tab ? tab[*(unsigned long*)(heap + 0x388)] : 0;
    void* user = *(void**)(heap + idx * 0x2c + 0x3c);
    void* p = fn_800400DC(heap, 0x50, user);
    if (p) {
        p = fn_80225E20(p, 1);
    }
    ((WC_VCopy_*)p)->CopyFrom(this, flags);
    return (K3D_material_WiiCartoon*)p;
}

// Base ctor, then the WiiCartoon vtable. Defined after its caller po_Duplicate (out of address order on purpose:
// as a small function defined earlier it is inlined into po_Duplicate, which the target calls with bl).
extern "C" void* fn_80225E20(void* self, unsigned long n) {
    fn_80226F68(self, n);
    *(void**)self = (void*)__vt__23K3D_material_WiiCartoon;
    return self;
}
