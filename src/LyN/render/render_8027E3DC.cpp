// K3D texture upload/lock/copy-to-texture helpers, shader list and GZone queries (0x8027E910-0x8027F334,
// part of the renderer TU). lbl_8054E178 = K3D_S video root, lbl_8054E1C8 = render-state block (WGLState_ below),
// lbl_8054DD84 = universe (ViD), lbl_804A807C = dynamic pool heap (fn_800403C4 = free into a heap).
#include "LyN/lyn.h"

struct K3D_texture;
struct K3D_HLSL;
struct K3D_tt_GZone;
struct MTH_tt_TrMatrix;
struct K3D;

extern char lbl_804A807C[0x480];
extern void* lbl_8054DD84;

extern "C" void fn_800403C4(void* heap, void* p);                 // free into heap
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long owner);   // alloc from heap
extern "C" void* fn_802CC540(unsigned long);
extern "C" unsigned long fn_8033E750(void* p);                    // address -> GX/physical
extern "C" void* fn_8033EAD0(long handle);
extern "C" void fn_802C38E0(void* p, unsigned long size);
extern "C" void fn_80340370(long on);
extern "C" void fn_803403A0(long on);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" char* fn_800829C0(void* universe, long id);
extern "C" void fn_80010CE0(void* dst, const void* a, const void* b);
extern "C" void fn_800BAEF0(void* dst, const void* m);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* dst, const MTH_tt_TrMatrix* src);

extern "C" void DCInvalidateRange(void* p, unsigned long n);
extern "C" void GXSetZMode(unsigned char enable, unsigned long func, unsigned char update);
extern "C" void GXSetCopyClear(void* color, unsigned long z);
extern "C" void GXSetTexCopySrc(unsigned short left, unsigned short top, unsigned short w, unsigned short h);
extern "C" void GXSetTexCopyDst(unsigned short w, unsigned short h, unsigned long fmt, unsigned char mipmap);
extern "C" void GXCopyTex(void* dst, unsigned char clear);
extern "C" void GXPixModeSync();
extern "C" unsigned long GXGetTexBufferSize(unsigned short w, unsigned short h, unsigned long fmt,
                                            unsigned char mipmap, unsigned char levels);

extern char lbl_804709E0[];

// Render-state block (lbl_8054E1C8): the copy/Z-mode caches the texture copy path keeps.
struct WGLState_ {
    unsigned long u0;          // 0x00
    unsigned char b4;          // 0x04
    char pad5[3];
    unsigned long u8v;         // 0x08
    unsigned char b0c;         // 0x0C
    char pad0d[0x123];         // 0x0D..0x12F
    unsigned char b130;        // 0x130
    unsigned char b131;        // 0x131
    char pad132[0xC2];         // 0x132..0x1F3
    unsigned long color;       // 0x1F4 copy-clear colour
    unsigned long zclear;      // 0x1F8 copy-clear depth
};
extern WGLState_* lbl_8054E1C8;
long WGL_ConvertPixFmtFromK3D(unsigned char f);

struct ViD_Params_ { unsigned long u0; unsigned long u4; };
struct ViD {
    ViD_Params_* pt_GetActiverRenderParams(unsigned long which);
};

// K3D texture object (size of the struct is only what the functions here touch).
struct K3D_texture {
    unsigned long flags;        // 0x00 (bit 0x800 selects the non-mipmapped path)
    void* data;                 // 0x04 pixel data (pool block)
    unsigned short width;       // 0x08
    unsigned short height;      // 0x0A
    char pad0C[4];              // 0x0C
    unsigned char format;       // 0x10 K3D pixel format
    char pad11[7];              // 0x11..0x17
    void* extra18;              // 0x18 secondary pool block
    void* locked;               // 0x1C cached address while locked
    unsigned long handle20;     // 0x20 handle (-1 = none)
    unsigned short u24;         // 0x24 first mip level
    unsigned char u8_GetNumMipMapLevel();
    unsigned long u32_GetMemNeeded(unsigned long level, unsigned long n);
};

struct K3D_S {
    void* LockTexture(K3D_texture* t, unsigned long* p, unsigned long flag);
    void UnLockTexture(K3D_texture* t);
    void TexUnload(K3D_texture* t);
    void TexRenderTo(unsigned long a, unsigned long b, K3D_texture* t);
    void TexPostRenderTo(unsigned long a, unsigned long b, K3D_texture* t);
    void TexConvertRGBATileToUntile(void* dst, const void* src, unsigned short w, unsigned short h);
    void TexConvertRGBAUntileToTile(void* dst, const void* src, unsigned short w, unsigned short h);
    char pad0[0x5c8];
    unsigned long u5c8;         // 0x5C8 copy source left
    unsigned long u5cc;         // 0x5CC copy source top
    char pad1[0x870 - 0x5d0];
    unsigned long u870;         // 0x870 default width
    unsigned long u874;         // 0x874 default height
};

struct K3D_HLSLlist {
    unsigned short cap;         // 0x00 (50 at construction)
    unsigned short count;       // 0x02
    K3D_HLSL** items;           // 0x04
    K3D_HLSLlist();
    void Close();
    void Init();
    void DelHLSL(K3D_HLSL* h);
};

struct K3D {
    long GZone_GetForMatrix(K3D_tt_GZone** out, unsigned long idx, unsigned long maskA, unsigned long maskB,
                            MTH_tt_TrMatrix* m, MTH_tt_Vector3* v1, MTH_tt_Vector3* v2, unsigned long flag);
    long GZone_GetForMatrixTransform(K3D_tt_GZone* dst, unsigned long idx, unsigned long maskA,
                                     unsigned long maskB, MTH_tt_TrMatrix* m, MTH_tt_Vector3* v1,
                                     MTH_tt_Vector3* v2, unsigned long flag);
};

// ---- AddrMode(unsigned char): address mode 1 -> 1, 2 -> 2, else 0 ----
long AddrMode(unsigned char m) {
    switch (m) {
    case 1: return 1;
    case 2: return 2;
    default: return 0;
    }
}

// b_TexReload stub in the original: returns 0
extern "C" long fn_8027E940() { return 0; }

// ---- K3D_S::LockTexture(K3D_texture*, unsigned long*, unsigned long): cached pointer for the texture ----
// NONMATCHING: 72% register order in the size/mip block (logic verified)
void* K3D_S::LockTexture(K3D_texture* t, unsigned long* p, unsigned long flag) {
    if (t->data == 0) return 0;
    void* addr = (void*)(fn_8033E750(t->data) + 0x80000000UL);
    if (flag == 0) {
        t->locked = addr;
        unsigned long mips = t->u8_GetNumMipMapLevel();
        unsigned long diff = mips - t->u24;
        unsigned long mip = (t->flags & 0x800) == 0;
        unsigned long levels = mip ? diff : 1;
        unsigned long fmt = WGL_ConvertPixFmtFromK3D(t->format);
        unsigned long size = GXGetTexBufferSize(t->width, t->height, fmt, mip, levels);
        DCInvalidateRange(addr, size);
    }
    return addr;
}

// ---- WGL_ConvertPixFmtFromK3D(unsigned char): K3D pixel format -> GX format ----
long WGL_ConvertPixFmtFromK3D(unsigned char f) {
    switch (f) {
    case 1:
    case 17:
    case 18: return 1;
    case 9:
    case 27: return 0xE;
    case 19: return 3;
    case 21: return 2;
    case 0:  return 6;
    default:
        fn_8006D598(lbl_804709E0, f);
        return 6;
    }
}

// ---- K3D_S::UnLockTexture(K3D_texture*) ----
void K3D_S::UnLockTexture(K3D_texture* t) {
    if (t->locked != 0) {
        unsigned long size = t->u32_GetMemNeeded(t->u24, 1);
        fn_802C38E0(t->locked, size);
        t->locked = 0;
    }
}

extern "C" long fn_8027EAE0() { return 0; }
extern "C" void fn_8027EAE8() {}

// ---- K3D_S::TexUnload(K3D_texture*): free the pixel, secondary and handle blocks ----
// NONMATCHING: 95% local reuse of the data/handle pointers (logic verified)
void K3D_S::TexUnload(K3D_texture* t) {
    if (t->data != 0) {
        void* d = t->data;
        if (t->extra18 != 0) {
            fn_800403C4(lbl_804A807C, t->extra18);
            t->extra18 = 0;
        }
        fn_800403C4(lbl_804A807C, d);
        t->data = 0;
    }
    unsigned long h = t->handle20;
    if (h != 0xFFFFFFFFUL) {
        void* v = fn_8033EAD0(h);
        if (v != 0) fn_800403C4(lbl_804A807C, v);
        fn_800403C4(lbl_804A807C, (void*)h);
        t->handle20 = -1;
    }
}

// ---- K3D_S::TexRenderTo(unsigned long, unsigned long, K3D_texture*): begin rendering into a texture ----
// NONMATCHING: 80% vtable call scheduling and w/h register order
void K3D_S::TexRenderTo(unsigned long a, unsigned long b, K3D_texture* t) {
    unsigned long h = t ? t->height : (unsigned short)u874;
    unsigned long w = t ? t->width : (unsigned short)u870;
    typedef void (*VF7)(void*, unsigned long, unsigned long, unsigned long, unsigned long, float, float);
    typedef void (*VF5)(void*, unsigned long, unsigned long, unsigned long, unsigned long);
    ((VF7)((*(void***)this)[0xA0 / 4]))(this, w, h, 0, 0, 0.0f, 1.0f);
    ((VF5)((*(void***)this)[0xA4 / 4]))(this, 0, 0, w, h);
}

// The 4-byte stubs of the original (blr only).
extern "C" void fn_8027EC58() {}
extern "C" void fn_8027EC5C() {}
extern "C" void fn_8027EC60() {}

// ---- K3D_S::TexPostRenderTo(unsigned long, unsigned long, K3D_texture*): copy the framebuffer into a texture ----
// NONMATCHING: 86% colour-clear GXColor copy and register allocation
void K3D_S::TexPostRenderTo(unsigned long a, unsigned long b, K3D_texture* t) {
    if (t == 0) return;
    if (t->data == 0) return;
    unsigned long w = t->width;
    unsigned long h = t->height;
    unsigned long fmt = WGL_ConvertPixFmtFromK3D(t->format);
    unsigned long dstFmt = fmt;
    if (fmt == 1) dstFmt = 0x28;
    else if (fmt == 3) dstFmt = 0x23;

    WGLState_* s = lbl_8054E1C8;
    if (s->b130 != 1 || s->u0 != 0) {
        fn_80340370(1);
        s->b130 = 1;
    }
    s = lbl_8054E1C8;
    if (s->b131 != 1 || s->u0 != 0) {
        fn_803403A0(1);
        s->b131 = 1;
    }
    s = lbl_8054E1C8;
    if (s->b4 != 1 || s->b0c != 1 || s->u8v != 7 || s->u0 == 0) {
        GXSetZMode(1, 7, 1);
        s->b4 = 1;
        s->b0c = 1;
        s->u8v = 7;
    }

    unsigned long clr;
    void* uni = lbl_8054DD84;
    if (*(unsigned long*)((char*)uni + 0xC) != 0 && (*(unsigned long*)(fn_800829C0(uni, 0) + 0x9C) & 0x10)) {
        clr = 0xAAAAAA;
    } else {
        clr = ((ViD*)lbl_8054DD84)->pt_GetActiverRenderParams(0)->u4;
    }

    s = lbl_8054E1C8;
    if (clr != s->color || s->zclear != 0xFFFFFF) {
        unsigned long tmp = clr;
        GXSetCopyClear(&tmp, 0xFFFFFF);
        s->color = clr;
        s->zclear = 0xFFFFFF;
    }

    GXSetTexCopySrc((unsigned short)u5c8, (unsigned short)u5cc, (unsigned short)w, (unsigned short)h);
    GXSetTexCopyDst((unsigned short)w, (unsigned short)h, dstFmt, 0);
    GXCopyTex((void*)fn_8033E750(t->data), 1);
    GXPixModeSync();
}

// 4-byte stub of the original
extern "C" void fn_8027EE6C() {}

// ---- K3D_S::TexConvertRGBATileToUntile: 4x4 GX RGBA8 tiles -> linear rows ----
// NONMATCHING: 66% pixel repacking expression order (bit mapping verified)
void K3D_S::TexConvertRGBATileToUntile(void* dst, const void* src, unsigned short w, unsigned short h) {
    unsigned long* d = (unsigned long*)dst;
    const unsigned long* s = (const unsigned long*)src;
    for (unsigned short y = 0; y < h; y += 4) {
        for (int r = 0; r < 4; r++) {
            const unsigned long* p = s;
            for (unsigned short x = 0; x < w; x += 4) {
                for (int k = 0; k < 2; k++) {
                    unsigned long a = p[k];
                    unsigned long b = p[k + 8];
                    d[0] = (a >> 24) | (((a >> 16) & 0xFF) << 8) | (((b >> 24) & 0xFF) << 16) | (((b >> 16) & 0xFF) << 24);
                    d[1] = ((a >> 8) & 0xFF) | ((a & 0xFF) << 8) | (((b >> 8) & 0xFF) << 16) | ((b & 0xFF) << 24);
                    d += 2;
                }
                p += 16;
            }
            s += 2;
        }
        s += ((((int)w - 1) >> 2) * 16 + 8);
    }
}

// ---- K3D_S::TexConvertRGBAUntileToTile: linear rows -> 4x4 GX RGBA8 tiles ----
// NONMATCHING: 68% pixel repacking expression order (inverse of TileToUntile, verified)
void K3D_S::TexConvertRGBAUntileToTile(void* dst, const void* src, unsigned short w, unsigned short h) {
    unsigned long* base = (unsigned long*)dst;
    const unsigned long* s = (const unsigned long*)src;
    for (unsigned short y = 0; y < h; y += 4) {
        for (int r = 0; r < 4; r++) {
            unsigned long* t = base;
            for (unsigned short x = 0; x < w; x += 4) {
                for (int k = 0; k < 2; k++) {
                    unsigned long w1 = s[0];
                    unsigned long w2 = s[1];
                    s += 2;
                    t[k] = ((w1 & 0xFF) << 24) | (((w1 >> 8) & 0xFF) << 16) | ((w2 & 0xFF) << 8) | ((w2 >> 8) & 0xFF);
                    t[k + 8] = (((w1 >> 16) & 0xFF) << 24) | ((w1 >> 24) << 16) | (((w2 >> 16) & 0xFF) << 8) | (w2 >> 24);
                }
                t += 16;
            }
            base += 2;
        }
        base += ((((int)w - 1) >> 2) * 16 + 8);
    }
}

// ---- K3D_HLSLlist ----
K3D_HLSLlist::K3D_HLSLlist() {
    cap = 50;
    count = 0;
}

void K3D_HLSLlist::Close() {
    fn_800403C4(lbl_804A807C, items);
    items = 0;
}

// NONMATCHING: 64% pool-owner lookup (table at lbl_804A807C+0x388, 0x2C records) reconstructed
void K3D_HLSLlist::Init() {
    unsigned long size = (unsigned long)cap * 4;
    void* a = fn_802CC540(0);
    unsigned long idx = 0;
    if (a != 0) {
        idx = *(unsigned long*)((char*)a + *(unsigned long*)(lbl_804A807C + 0x388) * 4);
    }
    unsigned long owner = *(unsigned long*)(lbl_804A807C + idx * 0x2c + 0x3c);
    items = (K3D_HLSL**)fn_800400DC(lbl_804A807C, size, owner);
}

// NONMATCHING: 92% loop/count register order
void K3D_HLSLlist::DelHLSL(K3D_HLSL* h) {
    if (count == 0) return;
    int last = count - 1;
    for (unsigned short i = 0; (int)i < last; i++) {
        if (items[i] == h) {
            items[i] = items[last];
            count = count - 1;
            return;
        }
    }
    if (items[last] != h) return;
    count = count - 1;
}

// ---- K3D::GZone_GetForMatrixTransform: copy the matching zones and transform them by a matrix ----
// NONMATCHING: 98% loop shape (logic verified)
long K3D::GZone_GetForMatrixTransform(K3D_tt_GZone* dst, unsigned long idx, unsigned long maskA,
                                      unsigned long maskB, MTH_tt_TrMatrix* m, MTH_tt_Vector3* v1,
                                      MTH_tt_Vector3* v2, unsigned long flag) {
    char inv[0x64];
    K3D_tt_GZone* list[0x20];
    long n = GZone_GetForMatrix(list, idx, maskA, maskB, m, v1, v2, flag);
    if (n != 0) {
        char* src = (char*)list[0];
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
        char* out = (char*)dst;
        for (long i = 0; i < n; i++) {
            memcpy(out, src, 0x64);
            fn_80010CE0(out + 0x1c, src + 0x1c, (char*)m + 0x80);
            fn_800BAEF0(out + 0x1c, inv);
            fn_800BAEF0(out + 0x10, inv);
            out += 0x64;
            src += 0x64;
        }
    }
    return n;
}

// ---- K3D::GZone_GetForMatrix: collect the zones of one set whose flags pass both masks ----
// NONMATCHING: 78% loop shape and pointer walk (logic verified)
long K3D::GZone_GetForMatrix(K3D_tt_GZone** out, unsigned long idx, unsigned long maskA, unsigned long maskB,
                             MTH_tt_TrMatrix* m, MTH_tt_Vector3* v1, MTH_tt_Vector3* v2, unsigned long flag) {
    char* self = (char*)this;
    unsigned long count = 0;
    if (idx < 0x20) count = *(unsigned long*)(self + 0x19D54 + idx * 4);
    char* base = self + idx * 0xC80 + 0xD54;
    long n = 0;
    for (unsigned long i = 0; i < count; i++) {
        char* item = base + i * 0x64;
        unsigned long fl = *(unsigned long*)(item + 0xC);
        if ((fl & maskA) == 0) continue;
        if ((fl & maskB) != 0) continue;
        unsigned long bit = *(unsigned long*)(item + 0x58) & 1;
        if (flag != 0) {
            if (bit == 0) continue;
        } else {
            if (bit != 0) continue;
        }
        *out++ = (K3D_tt_GZone*)item;
        n++;
    }
    return n;
}
