// K3D texture flags/bound test, GX/WGL TEV and channel setters, simple-sprite and Wii simple-texture level ends,
// and the simple-sprite kind destructor at 0x80235220-0x8023534C, 0x80236D3C-0x80237394 (part of the renderer TU).
// K3D_texture: +0x00 flags word, +0x04 data pointer.
// K3D_S render-state block lbl_8054E1C8: +0xA9 texgen count byte.
#include "LyN/lyn.h"

class K3D_texture {
public:
    unsigned long bTestTextureFlags(unsigned long f) const;
    bool b_IsBound() const;
    unsigned long flags;     // +0x00
    void* data;              // +0x04
};

extern void* lbl_8054E1C8;
extern char lbl_804A807C[0x480];

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void fn_8033DE70(long chan, void* color);
extern "C" void fn_8033E060(long a, unsigned char b, long c, long d, long e, long f, long g);
extern "C" void fn_8033FCC0(long a, long b, long c, long d);
extern "C" void fn_8033F820(long a, long b, long c, long d, long e);
extern "C" void fn_8033F860(long a, long b, long c, long d, long e);
extern "C" void fn_8033F8A0(long a, long b, long c, long d, unsigned char e, long f);
extern "C" void fn_8033F900(long a, long b, long c, long d, unsigned char e, long f);
extern "C" void fn_8033C280(unsigned char n);
extern "C" void GXSetTevDirect(long stage);
extern "C" void WGL_SetNumIndStages__FUc(unsigned char n);
extern "C" void fn_800403C4(void* heap, void* p);

struct K3D_material_SimpleSprite {
    char p0[0x1a4];
    long f1A4;               // +0x1A4 indirect-stage count
    void EndLevel();
};

struct K3D_material_WiiMultiTex {
    void EndLevel();
};

struct K3D_material_WiiSimpleTex : K3D_material_WiiMultiTex {
    char p0[0x2c];
    long f2C;                // +0x2C indirect-stage count
    void EndLevel();
};

struct K3D_template_kind {
    ~K3D_template_kind();
};

struct K3D_SimpleSprite_kind : K3D_template_kind {
    ~K3D_SimpleSprite_kind();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

K3D_SimpleSprite_kind::~K3D_SimpleSprite_kind() {}

unsigned long K3D_texture::bTestTextureFlags(unsigned long f) const {
    return flags & f;
}

extern "C" void* fn_8023522C(void* dst, const void* src, unsigned long n) {
    return memcpy(dst, src, n);
}

bool K3D_texture::b_IsBound() const {
    return data != 0;
}

enum _GXChannelID { GX_CHANNEL_DUMMY_ };
struct _GXColor { unsigned char r, g, b, a; };

void WGL_SetChanAmbColor(_GXChannelID chan, _GXColor color) {
    _GXColor local = color;
    fn_8033DE70(chan, &local);
}

extern "C" void fn_8023526C(long a, unsigned long b, long c, long d, long e, long f, long g) {
    fn_8033E060(a, b, c, d, e, f, g);
}

extern "C" void fn_80235274(long a, long b, long c, long d) {
    fn_8033FCC0(a, b, c, d);
}

extern "C" void fn_80235278(long a, long b, long c, long d, long e) {
    fn_8033F820(a, b, c, d, e);
}

extern "C" void fn_8023527C(long a, long b, long c, long d, long e) {
    fn_8033F860(a, b, c, d, e);
}

extern "C" void fn_80235280(long a, long b, long c, long d, unsigned long e, long f) {
    fn_8033F8A0(a, b, c, d, e, f);
}

extern "C" void fn_80235288(long a, long b, long c, long d, unsigned long e, long f) {
    fn_8033F900(a, b, c, d, e, f);
}

void WGL_SetNumTexGens(unsigned char n) {
    *((unsigned char*)lbl_8054E1C8 + 0xA9) = n;
    fn_8033C280(n);
}

void K3D_material_SimpleSprite::EndLevel() {
    if (f1A4 != 0) {
        WGL_SetNumIndStages__FUc(0);
        GXSetTevDirect(0);
        GXSetTevDirect(1);
        GXSetTevDirect(2);
        GXSetTevDirect(3);
    }
}

void K3D_material_WiiSimpleTex::EndLevel() {
    K3D_material_WiiMultiTex::EndLevel();
    if (f2C != 0) {
        WGL_SetNumIndStages__FUc(0);
        GXSetTevDirect(0);
        GXSetTevDirect(1);
        GXSetTevDirect(2);
        GXSetTevDirect(3);
    }
}

// KColorSetC: the TEV konst-color table of WGL_material_MultiLevelNfo: four 4-byte stage records at +0x5C
// (color/alpha bytes c0, c1, c2 of the constant selection), stage flags word at +0x6C (0xE per stage).
enum _GXTevKColorSel { GX_TEV_KCSEL_DUMMY_ };
extern unsigned char lbl_8054D1E8[8];

struct WGL_material_MultiLevelNfo {
    void KColorSetC(_GXTevKColorSel& sel, unsigned long arg);
    char p0[0x5c];
    unsigned char rec[4][4];
    unsigned short flags;    // +0x6C
};

// NONMATCHING: 85.7% logic verified; the target re-reads the spilled argument bytes per use (register pressure differs)
void WGL_material_MultiLevelNfo::KColorSetC(_GXTevKColorSel& sel, unsigned long arg) {
    unsigned long word = arg;
    unsigned char* bytes = (unsigned char*)&word;   // the argument is spilled and read back bytewise
    unsigned char c2 = bytes[2];
    unsigned char c0 = bytes[0];
    unsigned char c1 = bytes[1];
    long found = 0;
    long r7 = 0;

    if (c0 == c2 && c0 == c1) {
        for (long i = 0; i < 8; i++) {
            if (c0 == lbl_8054D1E8[i]) {
                sel = (_GXTevKColorSel)i;
                found = 1;
                break;
            }
        }
    }
    if (!found) {
        long r5 = 0;
        for (long k = 0; k < 4; k++) {
            unsigned long sh = k * 4;
            if (c0 == rec[k][0] || !(flags & (8u << sh))) {
                if (c1 == rec[k][1] || !(flags & (4u << sh))) {
                    if (c2 == rec[k][2] || !(flags & (2u << sh))) {
                        found = 1;
                        unsigned long mask = 0xEu << sh;
                        if (mask != (mask & flags)) {
                            r7 = r5 + 1;
                        }
                        sel = (_GXTevKColorSel)(r5 + 0xC);
                        break;
                    }
                }
            }
            r5++;
        }
    }
    if (!found || r7 != 0) {
        if (!found) {
            long r8;
            if ((flags & 0xE) == 0) {
                r8 = 0;
            } else if ((flags & 0xE0) == 0) {
                r8 = 1;
            } else if ((flags & 0xE00) == 0) {
                r8 = 2;
            } else if ((flags & 0xE000) == 0) {
                r8 = 3;
            } else {
                r8 = c0;
            }
            sel = (_GXTevKColorSel)(r8 + 0xC);
            r7 = r8 + 1;
        }
        if (r7 != 0) {
            long idx = r7 - 1;
            rec[idx][0] = c0;
            rec[idx][1] = c1;
            rec[idx][2] = c2;
            flags = (unsigned short)(flags | (0xE << (idx * 4)));
        }
    }
}
