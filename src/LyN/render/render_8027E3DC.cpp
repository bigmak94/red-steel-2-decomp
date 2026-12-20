// K3D texture upload/lock/copy-to-texture helpers, shader list and GZone queries (0x8027E910-0x8027F334,
// part of the renderer TU). lbl_8054E178 = K3D_S video root, lbl_8054E1C8 = render-state block (WGLState_ below),
// lbl_8054DD84 = universe (ViD), lbl_804A807C = dynamic pool heap (fn_800403C4 = free into a heap).
#include "LyN/lyn.h"

struct K3D_texture;
struct K3D_HLSL;
// Gravity zone (0x64 bytes; 32 banks of 32 zones at K3D+0xD54, counts at K3D+0x19D54).
struct K3D_tt_GZone {
    unsigned long type;         // 0x00 0 = sphere, 1 = capsule (segment centre +- halfLen * axis)
    float radius;               // 0x04
    float halfLen;              // 0x08
    unsigned long flags;        // 0x0C category bits (matched against maskA / maskB)
    MTH_tt_Vector3 axis;        // 0x10
    MTH_tt_Vector3 center;      // 0x1C
    char pad28[0x58 - 0x28];
    unsigned long flags58;      // 0x58 bit 0 selects the flag != 0 query set
    unsigned long mode;         // 0x5C 0 = pull towards the centre / segment, 1 = push along the axis
    float strength;             // 0x60
};
struct MTH_tt_TrMatrix;
struct K3D;

extern char lbl_804A807C[0x480];
extern void* lbl_8054DD84;

// Dynamic pool (lbl_804A807C): per-thread current arena record (0x2C bytes at +0x18, +0x24 = owner word),
// thread slot index at +0x388. fn_80007368 is the out-of-line copy of this lookup.
struct DynPoolArena_ { char pad[0x24]; unsigned long owner; char pad28[4]; };
extern "C" void* fn_802CC540(unsigned long);
extern "C" void fn_800403C4(void* heap, void* p);                 // free into heap
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long owner);   // alloc from heap
extern "C" unsigned long fn_8033E750(void* obj);                  // GXGetTexObjData: image address (physical)
extern "C" void* fn_8033EAD0(long handle);
extern "C" void fn_802C38E0(void* p, unsigned long size);
extern "C" void fn_80340370(long on);
extern "C" void fn_803403A0(long on);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" char* fn_800829C0(void* universe, long id);
extern "C" void fn_80010CE0(void* dst, const void* a, const void* b);   // dst = a - b
extern "C" float fn_8001B77C(const MTH_tt_Vector3* v);                // squared norm
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                       // zero
extern "C" void fn_80033584(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);   // normalize
extern "C" void fn_80015FD4(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src, float s);   // scale
extern "C" float fn_80016250(float f);                                // fabsf
long MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps);
void MTH_Vec3AddScale(MTH_tt_Vector3* dst, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
void MTH_Vec3Add(MTH_tt_Vector3* dst, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_800BAEF0(void* dst, const void* m);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* dst, const MTH_tt_TrMatrix* src);

extern "C" void DCInvalidateRange(void* p, unsigned long n);
extern "C" void DCFlushRange(void* p, unsigned long n);
extern "C" void GXInitTexObj(void* obj, void* image, unsigned short w, unsigned short h, unsigned long fmt,
                             unsigned long wrapS, unsigned long wrapT, unsigned char mipmap);
extern "C" void GXInitTexObjLOD(void* obj, unsigned long minF, unsigned long magF, float minLod, float maxLod,
                                float bias, unsigned char biasClamp, unsigned char edgeLod, unsigned long aniso);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long owner);   // aligned alloc
extern "C" DynPoolArena_* fn_80007368(void* heap);               // current arena of a pool (out-of-line copy)
extern "C" void* fn_8026D3A0(K3D_texture* t, unsigned long level, unsigned long face);   // source data of a mip level
extern float lbl_8054E110;                                         // global texture LOD bias
long AddrMode(unsigned char m);
extern "C" void GXSetZMode(unsigned char enable, unsigned long func, unsigned char update);
struct _GXColor { unsigned char r, g, b, a; };
extern "C" void GXSetCopyClear(_GXColor color, unsigned long z);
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
    long l8;                   // 0x08 cached Z compare func
    unsigned char b0c;         // 0x0C
    char pad0d[0x123];         // 0x0D..0x12F
    unsigned char b130;        // 0x130
    unsigned char b131;        // 0x131
    char pad132[0xC2];         // 0x132..0x1F3
    _GXColor color;            // 0x1F4 copy-clear colour
    unsigned long zclear;      // 0x1F8 copy-clear depth
};
extern WGLState_* lbl_8054E1C8;
long WGL_ConvertPixFmtFromK3D(unsigned char f);

struct ViD_Params_ { unsigned long u0; unsigned long u4; };
struct ViD {
    ViD_Params_* pt_GetActiverRenderParams(unsigned long which);
};

// K3D texture object (size of the struct is only what the functions here touch).
// Mip table of a texture source (+0x3C): one entry per level, 8 bytes.
struct K3D_TexMip_ { unsigned short w; unsigned short h; void* data; };
struct K3D_TexSrc_ {
    char pad0;
    unsigned char nMips;        // 0x01 levels in the source
    unsigned char flags;        // 0x02 bit 2: the level blocks may be taken over by the texture
    char pad3[5];
    K3D_TexMip_* mips;          // 0x08
};

// K3D texture object (only the fields the functions here touch).
struct K3D_texture {
    unsigned long flags;        // 0x00 0x8 render target, 0x800 no mipmaps, 0x8000 own LOD bias, 0x80000 no load,
                                //      0x02000000/0x04000000/0x08000000 filter quality, 0x10000000 bias clamp
    void* data;                 // 0x04 GXTexObj (0x20-byte pool block)
    unsigned short width;       // 0x08
    unsigned short height;      // 0x0A
    char pad0C[2];              // 0x0C
    short lodBias;              // 0x0E LOD bias in 1/8192 units (flag 0x8000)
    unsigned char format;       // 0x10 K3D pixel format
    unsigned char wrapS;        // 0x11 address mode (AddrMode)
    unsigned char wrapT;        // 0x12
    char pad13[5];              // 0x13..0x17
    void* extra18;              // 0x18 image data (32-byte aligned pool block)
    void* locked;               // 0x1C cached address while locked
    unsigned long handle20;     // 0x20 handle (-1 = none)
    unsigned short u24;         // 0x24 first mip level
    char pad26[0x3c - 0x26];
    K3D_TexSrc_* src;           // 0x3C source mip chain
    unsigned char u8_GetNumMipMapLevel();
    unsigned long u32_GetMemNeeded(unsigned long level, unsigned long n);
    void SetFlags(unsigned long set, unsigned long clr) { flags |= set; flags &= ~clr; }   // inline flag update
};

struct K3D_S {
    // vtable slots 0xA0 / 0xA4 (index 38 / 39 after the two header words): viewport and scissor setters.
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37();
    virtual void SetViewport(unsigned long x, unsigned long y, unsigned long w, unsigned long h, float zn, float zf);
    virtual void SetScissor(unsigned long x, unsigned long y, unsigned long w, unsigned long h);
    void TexLoad(K3D_texture* t);
    void* LockTexture(K3D_texture* t, unsigned long* p, unsigned long flag);
    void UnLockTexture(K3D_texture* t);
    void TexUnload(K3D_texture* t);
    void TexRenderTo(unsigned long a, unsigned long b, K3D_texture* t);
    void TexPostRenderTo(unsigned long a, unsigned long b, K3D_texture* t);
    void TexConvertRGBATileToUntile(void* dst, const void* src, unsigned short w, unsigned short h);
    void TexConvertRGBAUntileToTile(void* dst, const void* src, unsigned short w, unsigned short h);
    void LockDisplay();
    void UnlockDisplay();
    // vptr at 0x00
    char pad4[0xf8 - 4];
    unsigned long uF8;          // 0xF8 anisotropy level (< 4 -> GX_ANISO_2, else GX_ANISO_4)
    char padFC[0x5c8 - 0xfc];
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
    void GZone_GetForce(MTH_tt_Vector3* out, K3D_tt_GZone* z, MTH_tt_Vector3* pos);
    long GZone_GetForMatrix(K3D_tt_GZone** out, unsigned long idx, unsigned long maskA, unsigned long maskB,
                            MTH_tt_TrMatrix* m, MTH_tt_Vector3* v1, MTH_tt_Vector3* v2, unsigned long flag);
    long GZone_GetForMatrixTransform(K3D_tt_GZone* dst, unsigned long idx, unsigned long maskA,
                                     unsigned long maskB, MTH_tt_TrMatrix* m, MTH_tt_Vector3* v1,
                                     MTH_tt_Vector3* v2, unsigned long flag);
    char pad0[0xd54];
    K3D_tt_GZone gzones[32][32];        // 0xD54
    unsigned long gzoneCount[32];       // 0x19D54
};

// ---- K3D_S::TexLoad(K3D_texture*): build the GX texture object of a texture ----
// Render targets (flag 0x8) get an empty RGBA8 image of the texture size. Other textures copy their mip chain
// (from the first mip level t->u24) into one 32-byte aligned block (or take over the source block when the source
// owns exactly the needed levels, flag 2), then set wrap modes, filters, LOD range and LOD bias.
// NONMATCHING: 99.8% only the block-local obj of the render-target path takes r27 where the target has r21 (logic
// verified). The render-target size, the final obj and the wrapT address mode are function-level locals declared
// first: that gives the target's r26 / r31 / r22.
void K3D_S::TexLoad(K3D_texture* t) {
    long wrapTm;
    void* finalObj;
    unsigned long rtSize;
    unsigned long size;
    unsigned short w;
    unsigned short h;
    unsigned long level;
    unsigned long levels;
    long fmt;
    unsigned long reuse;
    unsigned long fl = t->flags;
    t->data = 0;
    t->handle20 = -1;
    if (fl & 0x8) {
        void* obj = fn_800400DC(lbl_804A807C, 0x20, fn_80007368(lbl_804A807C)->owner);
        rtSize = GXGetTexBufferSize(t->width, t->height, 6, 0, 0);
        t->extra18 = fn_800401B0(lbl_804A807C, rtSize, 0x20, fn_80007368(lbl_804A807C)->owner);
        t->SetFlags(0x800, 0);
        LockDisplay();
        GXInitTexObj(obj, t->extra18, t->width, t->height, 6, AddrMode(t->wrapS), AddrMode(t->wrapT), 0);
        GXInitTexObjLOD(obj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        UnlockDisplay();
        t->data = obj;
        t->format = 0;
        return;
    }
    if (fl & 0x80000) return;

    K3D_TexSrc_* src = t->src;
    level = t->u24;
    unsigned long n = src->nMips;
    K3D_TexMip_* m0 = src->mips;
    unsigned long last = n - 1;
    unsigned short mw = m0->w;
    unsigned short mh = m0->h;
    w = mw >> (unsigned short)(level < last ? level : last);
    h = mh >> (unsigned short)(level < last ? level : last);
    if (n <= 1 || (fl & 0x800)) {
        t->SetFlags(0x800, 0);
        level = 0;
        levels = 1;
    } else {
        unsigned long first;
        unsigned long m;
        m = (unsigned char)t->u8_GetNumMipMapLevel();
        first = t->u24;
        if (m < n) n = m;
        unsigned long cnt = n - first;
        levels = 1;
        if (cnt > 1) levels = cnt;
    }

    switch (t->format) {
    case 1:
    case 17:
    case 18: fmt = 1; break;
    case 9:
    case 27: fmt = 0xE; break;
    case 19: fmt = 3; break;
    case 21: fmt = 2; break;
    case 0:  fmt = 6; break;
    default:
        fn_8006D598(lbl_804709E0, t->format);
        fmt = 6;
        break;
    }

    size = GXGetTexBufferSize(w, h, fmt, levels > 1, levels);
    src = t->src;
    reuse = 0;
    // reuse++ (not = 1): keeps the compiler from sharing this constant 1 with the one of `levels > 1` above
    if ((src->flags & 2) && levels == src->nMips - t->u24) reuse++;
    if (reuse) {
        t->extra18 = src->mips[level].data;
        t->src->mips[level].data = 0;
    } else {
        t->extra18 = fn_800401B0(lbl_804A807C, size, 0x20, fn_80007368(lbl_804A807C)->owner);
    }
    if (!reuse) {
        fn_8026D3A0(t, 0, 0);
        unsigned long sz;
        unsigned long cw;
        unsigned long ch;
        char* dst;
        void* p;
        dst = (char*)t->extra18;
        cw = w;
        ch = h;
        for (; level < levels; level++) {
            p = fn_8026D3A0(t, level, 0);
            sz = GXGetTexBufferSize(cw, ch, fmt, 0, 0);
            memcpy(dst, p, sz);
            dst += sz;
            cw >>= 1;
            ch >>= 1;
        }
    }

    DCFlushRange(t->extra18, size);
    finalObj = fn_800400DC(lbl_804A807C, 0x20, fn_80007368(lbl_804A807C)->owner);
    LockDisplay();
    wrapTm = AddrMode(t->wrapT);
    GXInitTexObj(finalObj, t->extra18, w, h, fmt, AddrMode(t->wrapS), wrapTm, 1);
    float maxLod = (float)levels - 1.0f;
    if (levels > 1) {
        long minF;
        long magF = 1;
        long aniso = 0;
        if (fmt == 6) {
            minF = 2;
        } else {
            unsigned long f = t->flags;
            if (f & 0x02000000) {
                magF = 1;
                if (f & 0x04000000) {
                    minF = 5;
                    if (f & 0x08000000) {
                        if (uF8 < 4) aniso = 1;
                        else aniso = 2;
                    }
                } else {
                    minF = 3;
                }
            } else {
                minF = 2;
                magF = 0;
            }
        }
        unsigned char clamp = (t->flags & 0x10000000) != 0;
        float bias;
        if (t->flags & 0x8000) {
            bias = (1.0f / 8192.0f) * (float)t->lodBias;
        } else {
            bias = lbl_8054E110;
        }
        GXInitTexObjLOD(finalObj, minF, magF, 0.0f, maxLod, bias, clamp, 1, aniso);
    } else {
        GXInitTexObjLOD(finalObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
    UnlockDisplay();
    t->data = finalObj;
}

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
void* K3D_S::LockTexture(K3D_texture* t, unsigned long* p, unsigned long flag) {
    if (*(void* volatile*)&t->data == 0) return 0;
    void* addr = (void*)(fn_8033E750(t->data) + 0x80000000UL);
    if (flag == 0) {
        t->locked = addr;
        unsigned long levels = (unsigned char)t->u8_GetNumMipMapLevel() - t->u24;
        unsigned long mip = (t->flags & 0x800) == 0;
        unsigned long fmt = WGL_ConvertPixFmtFromK3D(t->format);
        unsigned long w = t->width;
        unsigned long h = t->height;
        DCInvalidateRange(addr, GXGetTexBufferSize(w, h, fmt, mip, mip ? levels : 1));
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
void K3D_S::TexUnload(K3D_texture* t) {
    if (*(void* volatile*)&t->data != 0) {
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
void K3D_S::TexRenderTo(unsigned long a, unsigned long b, K3D_texture* t) {
    unsigned short w = t ? t->width : u870;
    unsigned short h = t ? t->height : u874;
    SetViewport(w, h, 0, 0, 0.0f, 1.0f);
    SetScissor(0, 0, w, h);
}

// The 4-byte stubs of the original (blr only).
extern "C" void fn_8027EC58() {}
extern "C" void fn_8027EC5C() {}
extern "C" void fn_8027EC60() {}

// ---- K3D_S::TexPostRenderTo(unsigned long, unsigned long, K3D_texture*): copy the framebuffer into a texture ----
// NONMATCHING: 99.9% the stack slots of the GXColor local and of its by-value copy are swapped (logic verified);
// declaring col with its initialiser (not at the top) gives the target's registers
void K3D_S::TexPostRenderTo(unsigned long a, unsigned long b, K3D_texture* t) {
    if (t == 0) return;
    void* obj = t->data;
    if (obj == 0) return;
    unsigned short w = t->width;
    unsigned short h = t->height;
    long fmt = WGL_ConvertPixFmtFromK3D(t->format);
    switch (fmt) {
    case 1: fmt = 0x28; break;     // GX_TF_IA8 -> GX_CTF_YUVA8? (copy format)
    case 3: fmt = 0x23; break;
    }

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
    if (s->b4 != 1 || s->b0c != 1 || s->l8 != 7 || s->u0 != 0) {
        GXSetZMode(1, 7, 1);
        s->b4 = 1;
        s->b0c = 1;
        s->l8 = 7;
    }

    unsigned long clr;
    if (*(unsigned long*)((char*)lbl_8054DD84 + 0xC) != 0 &&
        (*(unsigned long*)(fn_800829C0(lbl_8054DD84, 0) + 0x9C) & 0x10)) {
        clr = 0xAAAAAA;
    } else {
        clr = ((ViD*)lbl_8054DD84)->pt_GetActiverRenderParams(0)->u4;
    }
    _GXColor col = *(_GXColor*)&clr;

    s = lbl_8054E1C8;
    if (clr != *(unsigned long*)&s->color || s->zclear != 0xFFFFFF) {
        GXSetCopyClear(col, 0xFFFFFF);
        s->color.r = col.r;
        s->color.g = col.g;
        s->color.b = col.b;
        s->color.a = col.a;
        s->zclear = 0xFFFFFF;
    }

    GXSetTexCopySrc(u5c8, u5cc, w, h);
    GXSetTexCopyDst(w, h, fmt, 0);
    GXCopyTex((void*)fn_8033E750(obj), 1);
    GXPixModeSync();
}

// 4-byte stub of the original
extern "C" void fn_8027EE6C() {}

// ---- K3D_S::TexConvertRGBATileToUntile: 4x4 GX RGBA8 tiles -> linear rows ----
// GX RGBA8 tile = 32 bytes AR pairs then 32 bytes GB pairs; each output word is B,G,R,A in memory
// (= little-endian A8R8G8B8 / D3D layout). `this` is unused.
void K3D_S::TexConvertRGBATileToUntile(void* dst, const void* src, unsigned short w, unsigned short h) {
    unsigned long* d = (unsigned long*)dst;
    const unsigned long* s = (const unsigned long*)src;
    const unsigned long* p;
    unsigned short y;
    unsigned long r;
    unsigned short x;
    unsigned short k;
    for (y = 0; y < h; y = y + 4) {
        for (r = 0; r < 4; r++) {
            p = s;
            for (x = 0; x < w; x = x + 4, p += 14) {
                for (k = 0; k < 2; k++) {
                    unsigned long b = p[8];
                    unsigned long a = p[0];
                    p++;
                    d[0] = (((a & 0xFF000000) >> 24) | ((b & 0xFF000000) >> 8)) |
                           (((a & 0xFF0000) >> 8) | ((b & 0xFF0000) << 8));
                    d[1] = (((a & 0xFF00) >> 8) | ((b & 0xFF00) << 8)) | (((a & 0xFF) << 8) | ((b & 0xFF) << 24));
                    d += 2;
                }
            }
            s += 2;
        }
        s += (((w - 1) >> 2) * 16 + 8);
    }
}

// ---- K3D_S::TexConvertRGBAUntileToTile: linear rows -> 4x4 GX RGBA8 tiles ----

void K3D_S::TexConvertRGBAUntileToTile(void* dst, const void* src, unsigned short w, unsigned short h) {
    unsigned long* base = (unsigned long*)dst;
    const unsigned long* s = (const unsigned long*)src;
    unsigned long b;
    unsigned short y;
    unsigned long* t;
    unsigned long r;
    unsigned short x;
    unsigned short k;
    for (y = 0; y < h; y = y + 4) {
        for (r = 0; r < 4; r++, base += 2) {
            t = base;
            for (x = 0; x < w; x = x + 4, t += 14) {
                for (k = 0; k < 2; k++) {
                    unsigned long a = s[0];
                    b = s[1];
                    s += 2;
                    t[0] = ((a & 0xFF) << 24) | ((a & 0xFF00) << 8);
                    t[8] = ((a & 0xFF0000) << 8) | ((a & 0xFF000000) >> 8);
                    t[0] |= ((b & 0xFF) << 8) | ((b & 0xFF00) >> 8);
                    t[8] |= ((b & 0xFF0000) >> 8) | ((b & 0xFF000000) >> 24);
                    t++;
                }
            }
        }
        base += (((w - 1) >> 2) * 16 + 8);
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

void K3D_HLSLlist::Init() {
    unsigned long size = cap * 4;
    unsigned long* tls = (unsigned long*)fn_802CC540(0);
    char* heap = lbl_804A807C;
    items = (K3D_HLSL**)fn_800400DC(heap, size,
                                    ((DynPoolArena_*)(heap + 0x18))[tls ? tls[*(unsigned long*)(heap + 0x388)] : 0].owner);
}

void K3D_HLSLlist::DelHLSL(K3D_HLSL* h) {
    if (count == 0) return;
    for (unsigned short i = 0; (int)i < count - 1; i++) {
        if (items[i] == h) {
            items[i] = items[count - 1];
            count--;
            return;
        }
    }
    if (items[count - 1] != h) return;
    count--;
}

// ---- K3D::GZone_GetForMatrixTransform: copy the matching zones and transform them by a matrix ----
long K3D::GZone_GetForMatrixTransform(K3D_tt_GZone* dst, unsigned long idx, unsigned long maskA,
                                      unsigned long maskB, MTH_tt_TrMatrix* m, MTH_tt_Vector3* v1,
                                      MTH_tt_Vector3* v2, unsigned long flag) {
    char inv[0x94];   // MTH_tt_TrMatrix
    K3D_tt_GZone* list[0x20];
    long n = GZone_GetForMatrix(list, idx, maskA, maskB, m, v1, v2, flag);
    if (n != 0) {
        unsigned long i;
        char* src = (char*)list[0];
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
        char* out = (char*)dst;
        // NOTE (engine bug kept): walks the zone array from list[0] instead of using list[i]; only correct when
        // the matching zones are contiguous in the bank.
        for (i = 0; i < n; i++) {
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

// ---- K3D::GZone_GetForMatrix: collect the zones of one bank whose flags pass both masks ----
// (flag != 0 keeps only zones with bit 0 of +0x58 set, flag == 0 only those without it)
// The zone address stays an expression (&zones[i]) and only the flags word is a named local: a named zone
// pointer takes the flags register of the original.
long K3D::GZone_GetForMatrix(K3D_tt_GZone** out, unsigned long idx, unsigned long maskA, unsigned long maskB,
                             MTH_tt_TrMatrix* m, MTH_tt_Vector3* v1, MTH_tt_Vector3* v2, unsigned long flag) {
    K3D_tt_GZone* zones; unsigned long count; long n; unsigned long i;
    n = 0;
    count = idx >= 32 ? 0 : gzoneCount[idx];
    zones = gzones[idx];
    for (i = 0; i < count; i++) {
        unsigned long f = zones[i].flags;
        if ((f & maskA) != 0 && (f & maskB) == 0 &&
            (flag == 0 || (zones[i].flags58 & 1) != 0) && (flag != 0 || (zones[i].flags58 & 1) == 0)) {
            *out++ = &zones[i];
            n++;
        }
    }
    return n;
}

// Vector copy as paired-single asm with compiler-allocated temporaries (lets the scheduler interleave it).
#define VEC_COPY_R(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s);     register float _t1, _t0;     asm { psq_l _t0, 0(_s), 0, 0; psq_st _t0, 0(_d), 0, 0; psq_l _t1, 8(_s), 1, 0; psq_st _t1, 8(_d), 1, 0 } }

// ---- K3D::GZone_GetForce: force a gravity zone applies at a point (zero outside the zone) ----
// Sphere (type 0): inside radius r, k = 1 - dist^2 / r^2. Capsule (type 1): segment centre +- halfLen * axis,
// radius r around it, same falloff on the distance to the segment. Mode 0 pulls towards the centre / segment,
// mode 1 pushes along the zone axis; the result is scaled by strength * k.
// NONMATCHING: 99.8% sphere falloff k lands in f31 instead of f29 (logic verified)
void K3D::GZone_GetForce(MTH_tt_Vector3* out, K3D_tt_GZone* z, MTH_tt_Vector3* pos) {
    MTH_tt_Vector3 center;
    MTH_tt_Vector3 axis;
    MTH_tt_Vector3 d;
    MTH_tt_Vector3 diff;
    MTH_tt_Vector3 c;
    MTH_tt_Vector3 a;
    float k;
    VEC_COPY_R(&center, &z->center);
    VEC_COPY_R(&axis, &z->axis);
    fn_80010CE0(&diff, pos, &center);
    float dist2 = fn_8001B77C(&diff);
    fn_8001594C(out);
    switch (z->type) {
    case 0: {
        float r2 = z->radius * z->radius;
        if (dist2 >= r2) return;
        if (z->mode == 0) {
            k = 1.0f - dist2 / r2;
            fn_80010CE0(out, &center, pos);
            if (!MTH_b_Vec3NullEpsilon(out, 0.001f)) {
                fn_80033584(out, out);
                fn_80015FD4(out, out, z->strength * k);
            }
        } else if (z->mode == 1) {
            fn_80015FD4(out, &axis, z->strength * (1.0f - dist2 / r2));
        }
        break;
    }
    case 1: {
        fn_80010CE0(&diff, pos, &center);
        register MTH_tt_Vector3* _a = &diff;
        register const MTH_tt_Vector3* _b = &z->axis;
        register float dot;
        register float t0, t1, t2, t3;
        asm {
            psq_l t1, 4(_b), 0, 0
            psq_l t2, 4(_a), 0, 0
            psq_l t3, 0(_a), 0, 0
            ps_mul t2, t2, t1
            psq_l t0, 0(_b), 0, 0
            ps_madd t1, t3, t0, t2
            ps_sum0 dot, t1, t2, t2
        }
        float h = z->halfLen;
        float r = z->radius;
        VEC_COPY_R(&c, &center);
        VEC_COPY_R(&a, &axis);
        if (dot > h + r) return;
        if (fn_80016250(dot) > h) {
            if (dot > 0.0f) {
                MTH_Vec3AddScale(&diff, &c, &a, h);
            } else {
                MTH_Vec3AddScale(&diff, &c, &a, -h);
            }
            fn_80010CE0(&d, pos, &diff);
            float l2 = fn_8001B77C(&d);
            if (l2 > r * r) return;
            dist2 = 1.0f - l2 / (r * r);
        } else {
            fn_80015FD4(&diff, &a, dot);
            MTH_Vec3Add(&diff, &diff, &c);
            fn_80010CE0(&d, pos, &diff);
            float l2 = fn_8001B77C(&d);
            if (l2 > r * r) return;
            dist2 = 1.0f - l2 / (r * r);
        }
        if (z->mode == 0) {
            register MTH_tt_Vector3* _s = &d;
            register MTH_tt_Vector3* _o = out;
            register float _n;
            asm {
                psq_l _n, 0(_s), 0, 0
                ps_neg _n, _n
                psq_st _n, 0(_o), 0, 0
            }
            out->z = -d.z;
            if (!MTH_b_Vec3NullEpsilon(out, 0.001f)) {
                fn_80033584(out, out);
                fn_80015FD4(out, out, z->strength * dist2);
            }
        } else if (z->mode == 1) {
            fn_80015FD4(out, &axis, z->strength * dist2);
        }
        break;
    }
    }
}
