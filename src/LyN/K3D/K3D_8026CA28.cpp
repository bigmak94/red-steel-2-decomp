// K3D texture object, 0x8026CA28-0x8026E6C4 (packet D0168): K3D_texture constructor, destroy / bind / type /
// render-target links, mip-level and memory-size helpers, texdata request release, sampler creation, font and
// texture loaders, and the TOOhash<unsigned short, unsigned short, 2> glyph hash used by the font loader.
// Globals: lbl_804A807C = K3D heap manager; K3D_texture is 0x54 bytes (fn_800400DC(heap, 0x54, ...)).
#include "LyN/lyn.h"

struct BIG_S;
class K3D_texture;

extern char lbl_804A807C[0x480];                 // K3D heap manager

extern "C" long fn_80031E0C(char* p);            // validity check on a K3D object
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // realloc
extern "C" void fn_800403C4(void* heap, void* p);                        // free
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long extra);   // alloc
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);            // alloc (8-byte texdata)
extern "C" void fn_80069404(void* p, long flags);                        // GRD object release helper
extern "C" void fn_8006A0D4(void* desc);                                 // sampler descriptor defaults
extern "C" void* fn_80069454(void* mgr, void* desc);                     // create sampler state
extern "C" void fn_8026D244(void* req);                                  // texdata request contents release
extern "C" unsigned short fn_8002CC1C(void* cur, long kind, long flags); // stream reader, u16
extern "C" unsigned char fn_8002C964(void* cur, long kind, long flags);  // stream reader, u8
extern "C" unsigned long fn_8002CCDC(void* cur, long kind, long a, long b);   // stream reader, u32
extern "C" float fn_8002CE54(void* cur, long kind, long a);              // stream reader, f32
extern "C" void fn_800312A4(unsigned long id, void* slot, void* cb, long a, long b);
extern "C" void* fn_8003101C(void* loader, void* src, unsigned long* out, long x, long y, long z);
extern "C" char* fn_80007368(void* heap);
extern "C" void fn_80083024(const char* fmt, const char* name, ...);
extern "C" void fn_80031C30(unsigned long* a, unsigned long* b);         // swap two words
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void fn_8002DD9C(void* out, void* cur, unsigned char count, const char* tag);
void Priv_ReadDOEu8(unsigned char* out, void** cur, unsigned char count, const char* tag);
void Priv_ReadDOEu16(unsigned short* out, void** cur, unsigned char count, const char* tag);
void Priv_ReadDOEf32(float* out, void** cur, unsigned char count, const char* tag);
extern void* lbl_8054DD1C;                                               // sampler manager (+0x24 subobject)
extern void* lbl_8054E178;                                               // K3D render state (+0xF8 byte)
extern void* lbl_804C1950[6];                                            // procedural texture slots
extern float lbl_8054F078;                                               // 1.0f
extern float lbl_8054FF40;

// TOOvector {data, count (slots), maxSize}: 12 bytes (as in CFG_800317FC.cpp)
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    ~TOOvector();
    int SetMaxSize(U n);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// TOOhash<K, V, N>: 0x1C bytes. Element = {V value, K key}; open addressing, linear probing.
template <class K, class V, int N>
struct TOOhash {
    struct Element {
        V value;                                    // +0x00
        K key;                                      // +0x02 (after the value)
    };
    K emptyKey;                                     // +0x00
    TOOvector<Element, unsigned long, 0> vec;       // +0x04
    unsigned long count;                            // +0x10 used elements
    unsigned long bits;                             // +0x14
    unsigned long mask;                             // +0x18
    ~TOOhash();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void Create(unsigned long bitCount, K key);
    template <class KK, class VV> unsigned long bAddElement(KK key, VV value, unsigned long& idx);
};

// Member definitions of the templates (instantiated below for TOOhash<unsigned short, unsigned short, 2>).
// TOOhash::Create(unsigned long bitCount, K emptyKey): sets the table size (2^max(bitCount,3)) and empties it.
template <class K, class V, int N>
void TOOhash<K, V, N>::Create(unsigned long bitCount, K key) {
    unsigned long slots;
    unsigned long b = (bitCount > 3) ? bitCount : 3;
    bits = b;
    slots = 1UL << b;
    mask = slots - 1;
    emptyKey = key;
    if (slots > vec.maxSize) vec.SetMaxSize(slots);
    vec.count = slots;
    for (unsigned long i = 0; i < slots; i++) {
        vec.data[i].key = emptyKey;
    }
    count = 0;
}

// TOOvector<...>::SetMaxSize(unsigned long n): resizes the slot array (realloc, 4 bytes per element).
template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != maxSize) {
        if (count > n) count = n;
        void* p = fn_800404E8(lbl_804A807C, data, n * 4);
        if (n != 0 && p == 0) return 0;
        data = (T*)p;
        maxSize = n;
    }
    return 1;
}

// NONMATCHING: 94% mask reload and register allocation in the probe loop (logic verified)
// TOOhash::bAddElement(KK key, VV value, unsigned long& idx): Jenkins one-at-a-time hash, linear probe.
// Returns 1 when a new slot was taken, 0 when the key existed (value updated).
template <class K, class V, int N>
template <class KK, class VV>
unsigned long TOOhash<K, V, N>::bAddElement(KK key, VV value, unsigned long& idx) {
    unsigned short k = (unsigned short)key;
    unsigned char* kb = (unsigned char*)&k;
    unsigned long h = 0;
    for (int i = 0; i < 2; i++) {
        h += kb[i];
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    h += h << 15;
    unsigned long slot = h & mask;
    Element* e = &vec.data[slot];
    for (;;) {
        if (e->key == emptyKey) {
            e->key = key;
            e->value = value;
            idx = slot;
            return 1;
        }
        if (e->key == (K)key) {
            e->value = value;
            idx = slot;
            return 0;
        }
        slot = (slot + 1) & mask;
        e = &vec.data[slot];
    }
}

// TOOvector::~TOOvector(): drops the slots (delete flag handled by the compiler).
template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

// TOOhash::~TOOhash(): the vector member is destroyed.
template <class K, class V, int N>
TOOhash<K, V, N>::~TOOhash() {
}

typedef TOOhash<unsigned short, unsigned short, 2> K3D_HashUs;

// Virtual object reached through K3D_texture+0x30 (texdata): vtable slot 0x8 = index 0 (8 + 4*index).
struct K3D_tt_Virt {
    virtual void v0(long a);
    virtual void v1();
    virtual K3D_tt_Virt* v2(BIG_S* buf, K3D_texture* tex);
    virtual void v3();
    virtual void v4();
    virtual unsigned long* v5(unsigned long* cur);
    virtual void v6();
    virtual void v7();
    virtual unsigned long v8();
    virtual void v9();
};

// K3D texture data block (8 bytes, allocated by SetType): +0 virtual object, +4 owner pointer.
struct K3D_texture_tt_texdata {
    K3D_tt_Virt* p00;
    void* p04;
};

// GRD sampler state: refcount at +0, shared descriptor copied by SetBind.
class GRD_SamplerState {
public:
    unsigned short u00;             // 0x00 reference count
    char p02[0x06];
    unsigned long u08;              // 0x08 (copied from the source)
    void Destroy();
};

// Font descriptor (K3D_texture+0x34, 0x30 bytes): glyph table + glyph hash (TOOhash<Us,Us,2> at +0x14).
struct K3D_texture_tt_FontDesc {
    void* p00;                      // 0x00 glyph table (0x20 bytes per glyph), freed by DestroyFont
    char p04[0x08 - 0x04];
    float f08;                      // 0x08
    float f0C;                      // 0x0C
    unsigned short u10;             // 0x10 glyph count
    unsigned short u12;             // 0x12
    unsigned short u14;             // 0x14 hash empty key
    unsigned short u16;             // 0x16
    void* p18;                      // 0x18 hash slots (vec.data), realloc'd to 0 by DestroyFont
    unsigned long u1C;              // 0x1C hash slot count (vec.count)
    unsigned long u20;              // 0x20 hash slot capacity (vec.maxSize)
    unsigned long u24;              // 0x24 hash element count
    unsigned long u28;              // 0x28 hash bits
    unsigned long u2C;              // 0x2C hash mask
};

// Load request as passed by the loader (LOA_tt_Ref): f0 = loader handle, f4 = key, f8 = texture object.
struct LOA_tt_Ref {
    void* f0;
    unsigned long f4;
    K3D_texture* f8;
};

// Texdata request (K3D_texture+0x3C, 0xC bytes): +1 count per group, +2 flags, +8 entry table (8 bytes each).
struct K3D_texture_tt_Req {
    char p00;
    unsigned char b1;
    unsigned char b2;
    char p03[0x05];
    void* p08;
};

// Entry of a request table: +4 owned pointer.
struct K3D_texture_tt_ReqEntry {
    unsigned long p00;
    void* p04;
};

// K3D texture (only the fields these functions touch).
class K3D_texture {
public:
    unsigned long u00;              // 0x00 flags (0x800: mip count forced to 1, 0x20000: loaded)
    unsigned long u04;              // 0x04 state (0 = resident)
    unsigned short u08;             // 0x08 width
    unsigned short u0A;             // 0x0A height
    unsigned short u0C;             // 0x0C (0xFFFF at construction)
    unsigned short u0E;             // 0x0E
    unsigned char u10;              // 0x10
    unsigned char u11;              // 0x11 (1 at construction)
    unsigned char u12;              // 0x12 (1 at construction)
    unsigned char u13;              // 0x13 (2 at construction)
    void* u14;                      // 0x14 GRD_SamplerState
    void* u18;                      // 0x18
    unsigned long u1C;              // 0x1C
    long u20;                       // 0x20 (-1 at construction)
    unsigned short u24;             // 0x24 first mip level
    unsigned short u26;             // 0x26 mip level limit
    unsigned long u28;              // 0x28
    unsigned char u2C;              // 0x2C
    char p2D[0x30 - 0x2D];
    K3D_texture_tt_texdata* u30;    // 0x30 texdata
    K3D_texture_tt_FontDesc* u34;   // 0x34 font descriptor
    unsigned long u38;              // 0x38
    void* u3C;                      // 0x3C load request object (0xC bytes)
    unsigned long u40;              // 0x40
    unsigned long u44;              // 0x44
    unsigned long u48;              // 0x48
    unsigned long u4C;              // 0x4C
    unsigned char u50;              // 0x50
    unsigned char u51;              // 0x51
    unsigned char u52;              // 0x52
    unsigned char u53;              // 0x53

    K3D_texture();
    static void DestroyFont(K3D_texture_tt_FontDesc* fd);
    void Destroy();
    void SetBind(K3D_texture* src);
    void SetType(unsigned long type, unsigned long owner);
    void LinkToRenderTarget(K3D_texture* target);
    void Reinit();
    unsigned char u8_GetNumMipMapLevel();
    void DestroyTexData();
    static unsigned long u32_GetMemNeeded(unsigned short w, unsigned short h, unsigned char fmt, unsigned long mip);
    unsigned long u32_GetMemNeededMipMapLevel(unsigned long level, unsigned long mip);
    unsigned long u32_GetMemNeeded(unsigned long level, unsigned long mip);
    void CreateSamplerState();
    static K3D_texture_tt_FontDesc* p_Callback_LoadFont(LOA_tt_Ref* ref);
    void LoadDesc(unsigned long*& cur, unsigned long ver, unsigned long skip);
    unsigned long* pu32_LoadFromBuffer(BIG_S* buf, unsigned long* stream);
};

// K3D_texture::K3D_texture(): every field at its default (flags 0x16000000, mips 1, sizes -1 / 0xFFFF).
K3D_texture::K3D_texture() {
    u40 = 0;
    u44 = 0;
    u48 = 0;
    u4C = 0;
    u50 = 0;
    u51 = 0;
    u52 = 0;
    u53 = 0;
    u00 = 0x16000000;
    u11 = 1;
    u12 = 1;
    u04 = 0;
    u10 = 0;
    u24 = 0;
    u26 = 0;
    u08 = 0;
    u0A = 0;
    u28 = 0;
    u2C = 0;
    u0E = 0;
    u38 = 0;
    u14 = 0;
    u30 = 0;
    u34 = 0;
    u3C = 0;
    u13 = 2;
    u18 = 0;
    u1C = 0;
    u20 = -1;
    u0C = 0xFFFF;
}

// K3D_texture::DestroyFont(K3D_texture_tt_FontDesc* fd): frees a font descriptor (static, takes fd in r3).
void K3D_texture::DestroyFont(K3D_texture_tt_FontDesc* fd) {
    if (fd == 0) return;
    if (!fn_80031E0C((char*)fd)) return;
    if (fd->u20 != 0) {
        if (fd->u1C != 0) fd->u1C = 0;
        fd->p18 = fn_800404E8(lbl_804A807C, fd->p18, 0);
        fd->u20 = 0;
    }
    fd->p18 = 0;
    fd->u28 = 0;
    fd->u2C = 0;
    fd->u24 = 0;
    fn_800403C4(lbl_804A807C, fd->p00);
    fn_800403C4(lbl_804A807C, fd);
}

// K3D_texture::Destroy(): releases the texdata, font, sampler and the texture object itself.
void K3D_texture::Destroy() {
    if (!(u00 & 0x20000)) {
        if (!fn_80031E0C((char*)this)) return;
    }
    if (u30 != 0) {
        if (u30->p00 != 0) {
            u30->p00->v1();
            if (u30->p00 != 0) u30->p00->v0(1);
            u30->p00 = 0;
        }
        fn_800403C4(lbl_804A807C, u30);
        u30 = 0;
    }
    DestroyTexData();
    DestroyFont(u34);
    if (u14 != 0) {
        ((GRD_SamplerState*)u14)->Destroy();
        u14 = 0;
    }
    fn_800403C4(lbl_804A807C, this);
}

// GRD_SamplerState::Destroy(): drops one reference, frees the object when the last one goes.
void GRD_SamplerState::Destroy() {
    if (--u00 == 0 && this != 0) {
        fn_80069404(this, 0);
        fn_800403C4(lbl_804A807C, this);
    }
}

// K3D_texture::SetType(unsigned long type, unsigned long owner): switches the texture between its kinds.
// NONMATCHING: 98% register allocation in the type-bit branches (logic verified)
void K3D_texture::SetType(unsigned long type, unsigned long owner) {
    if (type & 1) {
        if (u30 != 0) {
            if (u30->p00 != 0) {
                u30->p00->v1();
                if (u30->p00 != 0) u30->p00->v0(1);
                u30->p00 = 0;
            }
            fn_800403C4(lbl_804A807C, u30);
            u30 = 0;
        }
        u00 = (u00 & ~0x8UL) | 0x1;
    } else if (type & 8) {
        u00 = u00 & ~0x1UL;
        if (u30 == 0) {
            u00 = u00 | 0x8;
            u30 = (K3D_texture_tt_texdata*)fn_8001CBD8(lbl_804A807C, 8);
            u30->p00 = 0;
            u30->p04 = (void*)owner;
            u08 = 0x80;
            u0A = 0x80;
            u10 = 0;
        }
    } else if (type & 4) {
        if (u30 != 0) {
            if (u30->p00 != 0) {
                u30->p00->v1();
                if (u30->p00 != 0) u30->p00->v0(1);
                u30->p00 = 0;
            }
            fn_800403C4(lbl_804A807C, u30);
            u30 = 0;
        }
        u00 = (u00 & ~0x9UL) | 0x4;
    }
}

// K3D_texture::LinkToRenderTarget(K3D_texture* target): ties this texture to a render target (or unties it).
// NONMATCHING: 91% register choice for the saved flags and an extra no-op clear per flag write (logic verified)
void K3D_texture::LinkToRenderTarget(K3D_texture* target) {
    unsigned long flags = u00;
    if (!(flags & 0x80000)) return;
    if (target == 0) {
        u04 = 0;
        u00 = flags & 0xFFDBFFFF;
        return;
    }
    if (target->u00 & 0x200000) {
        u00 = flags | 0x200000;
    } else {
        u00 = flags & ~0x200000UL;
    }
    u00 = u00 | 0x40000;
    SetBind(target);
}

// K3D_texture::SetBind(K3D_texture* src): copies the binding state of another texture.
// Defined after LinkToRenderTarget, which tail-calls it: defining it first would inline the copy into the caller.
void K3D_texture::SetBind(K3D_texture* src) {
    u04 = src->u04;
    u08 = src->u08;
    u0A = src->u0A;
    u10 = src->u10;
}

// K3D_texture::Reinit(): forwards to the texdata object (vtable slot 0x2C).
void K3D_texture::Reinit() {
    if (u30 == 0) return;
    if (u30->p00 == 0) return;
    u30->p00->v9();
}

// K3D_texture::u8_GetNumMipMapLevel(): number of mip levels, clamped by u26 when it is set.
// NONMATCHING: 98% register allocation in the mip loop (logic verified)
unsigned char K3D_texture::u8_GetNumMipMapLevel() {
    if (u00 & 0x800) return 1;
    unsigned short m = u08;
    if (m > u0A) m = u0A;
    unsigned long n = 0;
    while (m != 0) {
        n++;
        m = m >> 1;
    }
    if (u26 != 0) {
        unsigned long r3 = u26;
        if ((unsigned char)n < r3) r3 = (unsigned char)n;
        n = (unsigned char)r3;
    }
    return (unsigned char)n;
}

// K3D_texture::u32_GetMemNeeded(unsigned short w, unsigned short h, unsigned char fmt, unsigned long mip):
// bytes of one mip level (static). fmt selects the bits per texel (switch below); fmt 9..11 and 27 are block-coded.
// NONMATCHING: 80% switch jump-table scheduling, block-path ternaries and operand order (476 bytes, target 484)
unsigned long K3D_texture::u32_GetMemNeeded(unsigned short w, unsigned short h, unsigned char fmt, unsigned long mip) {
    unsigned short bpp;
    switch (fmt) {
    case 16: bpp = 0x20; break;
    case 0: bpp = 0x20; break;
    case 20: bpp = 0x10; break;
    case 1: bpp = 0x10; break;
    case 2: bpp = 0x20; break;
    case 22: bpp = 0x40; break;
    case 3: bpp = 0x40; break;
    case 4: bpp = 0x20; break;
    case 5: bpp = 0x40; break;
    case 6: bpp = 0x80; break;
    case 7: bpp = 0x10; break;
    case 8: bpp = 0x20; break;
    case 9: bpp = 0x4; break;
    case 27: bpp = 0x4; break;
    case 10: bpp = 0x8; break;
    case 11: bpp = 0x8; break;
    case 12: bpp = 0x10; break;
    case 13: bpp = 0x20; break;
    case 14: bpp = 0x10; break;
    case 15: bpp = 0x20; break;
    case 17: bpp = 0x8; break;
    case 18: bpp = 0x8; break;
    case 19: bpp = 0x10; break;
    case 23: bpp = 0x10; break;
    default: bpp = 0; break;
    }
    if (((unsigned char)(fmt - 9) <= 2) || fmt == 0x1B) {
        long pitch = (mip != 0) ? 8 : 4;
        unsigned char tiny = (unsigned char)((mip != 0) + 1);
        unsigned short bw = ((long)(unsigned short)w < pitch) ? tiny : (unsigned short)((unsigned short)w >> 2);
        unsigned short bh = ((long)(unsigned short)h < pitch) ? tiny : (unsigned short)((unsigned short)h >> 2);
        return (bpp * (unsigned long)(bw * bh)) << 1;
    }
    if (mip != 0) {
        if (fmt == 0x15) bpp = 8;
        unsigned long minW = (bpp == 8) ? 8 : 4;
        if ((unsigned short)w < minW) w = (bpp == 8) ? 8 : 4;
        h = ((unsigned short)h < 4) ? 4 : h;
    }
    long t = bpp * (unsigned short)w;
    return (t * (unsigned short)h) >> 3;
}

// K3D_texture::u32_GetMemNeededMipMapLevel(unsigned long level, unsigned long mip): size of one mip level.
unsigned long K3D_texture::u32_GetMemNeededMipMapLevel(unsigned long level, unsigned long mip) {
    unsigned short w = (unsigned short)(u08 >> level);
    unsigned short h = (unsigned short)(u0A >> level);
    return u32_GetMemNeeded(w, h, u10, mip);
}

// NONMATCHING: 98% register allocation in the level loop (logic verified)
// K3D_texture::u32_GetMemNeeded(unsigned long level, unsigned long mip): size of all mip levels from level on.
unsigned long K3D_texture::u32_GetMemNeeded(unsigned long level, unsigned long mip) {
    unsigned long mult = (u00 & 0x200000) ? 6 : 1;
    unsigned long n = u8_GetNumMipMapLevel();
    unsigned long lvl = (level != 0) ? u24 : 0;
    unsigned long total = 0;
    while (lvl < n) {
        total += mult * u32_GetMemNeededMipMapLevel(lvl, mip);
        lvl++;
    }
    return total;
}

// Releases the contents of a texdata request (unnamed, called from DestroyTexData).
extern "C" void fn_8026D244(void* req) {
    K3D_texture_tt_Req* r = (K3D_texture_tt_Req*)req;
    long n = (r->b2 & 1) ? 6 : 1;
    if (r == 0) return;
    if (r->b2 & 2) {
        K3D_texture_tt_ReqEntry* e = (K3D_texture_tt_ReqEntry*)r->p08;
        if (e->p04 != 0) fn_800403C4(lbl_804A807C, e->p04);
        r->b2 = r->b2 & ~0x2;
    } else {
        unsigned short g = 0;
        while (g < n) {
            unsigned short k = 0;
            while (k < r->b1) {
                K3D_texture_tt_ReqEntry* e = (K3D_texture_tt_ReqEntry*)((char*)r->p08 + ((r->b1 * g) << 3) + (k << 3));
                fn_800403C4(lbl_804A807C, e->p04);
                k++;
            }
            g++;
        }
    }
    fn_800403C4(lbl_804A807C, r->p08);
}

// K3D_texture::DestroyTexData(): releases the texture request (+0x3C).
void K3D_texture::DestroyTexData() {
    if (u3C != 0) {
        if (fn_80031E0C((char*)u3C) != 0) {
            fn_8026D244(u3C);
            fn_800403C4(lbl_804A807C, u3C);
            u3C = 0;
        }
    }
}

// Unnamed helper: entry pointer of request tex->u3C at (a, b): b * b1 + a entries of 8 bytes; NULL past the count.
extern "C" void* fn_8026D3A0(K3D_texture* tex, unsigned long a, unsigned long b) {
    K3D_texture_tt_Req* r = (K3D_texture_tt_Req*)tex->u3C;
    if (a < r->b1) {
        K3D_texture_tt_ReqEntry* e = (K3D_texture_tt_ReqEntry*)((char*)r->p08 + ((b * r->b1 + a) << 3));
        return e->p04;
    }
    return 0;
}

// K3D_texture::CreateSamplerState(): builds the 16-byte sampler descriptor from the texture's wrap / filter bits
// and (re)creates this->u14 when the descriptor changed.
// NONMATCHING: 99% register allocation in the descriptor compare (logic verified)
void K3D_texture::CreateSamplerState() {
    unsigned long f = u00;
    unsigned char d[0x10];
    fn_8006A0D4(d);
    switch (u11) {
    case 0: d[1] = 0; break;
    case 1: d[1] = 1; break;
    case 2: d[1] = 2; break;
    case 3: d[1] = 3; break;
    }
    switch (u12) {
    case 0: d[2] = 0; break;
    case 1: d[2] = 1; break;
    case 2: d[2] = 2; break;
    case 3: d[2] = 3; break;
    }
    if (f & 0x2000000) {
        if (f & 0x4000000) {
            if (f & 0x8000000) d[0] = 6;
            else d[0] = 5;
        } else {
            if (f & 0x800) d[0] = 3;
            else d[0] = 4;
        }
    } else {
        d[0] = 1;
    }
    d[6] = (unsigned char)(*(unsigned long*)((char*)lbl_8054E178 + 0xF8));
    if (u14 != 0) {
        unsigned long* s = (unsigned long*)((char*)u14 + 4);
        unsigned long* dw = (unsigned long*)d;
        long same = 0;
        if (((s[0] ^ dw[0]) | (s[1] ^ dw[1])) == 0) {
            if (((s[2] ^ dw[2]) | (s[3] ^ dw[3])) == 0) same = 1;
        }
        if (same) return;
        if (u14 != 0) ((GRD_SamplerState*)u14)->Destroy();
    }
    u14 = fn_80069454((char*)lbl_8054DD1C + 0x24, d);
}

// K3D_texture::p_Callback_LoadFont(LOA_tt_Ref* ref): loader callback that builds a K3D_texture_tt_FontDesc from the
// stream (version 0..4; the magic 0xC0DE opens versioned data, anything else is an old glyph record) and returns it.
// NONMATCHING: 87% fd / hash pointer register allocation and the tail layout (logic verified)
K3D_texture_tt_FontDesc* K3D_texture::p_Callback_LoadFont(LOA_tt_Ref* ref) {
    unsigned long size = 0;
    void* cur = fn_8003101C(ref->f0, ref, &size, 0, 0, -1);
    if (cur == 0) return 0;
    K3D_texture_tt_FontDesc* fd = (K3D_texture_tt_FontDesc*)fn_800400DC(lbl_804A807C, 0x30,
                                                                        *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
    memset(fd, 0, 0x30);
    fd->f08 = lbl_8054F078;
    fd->f0C = lbl_8054F078;
    K3D_HashUs* h = (K3D_HashUs*)&fd->u14;
    h->Create(8, 0);
    if (size == 0) return fd;

    unsigned long ver = 0;          // version of the record (0 for the old layout)
    unsigned long first = 0;        // first glyph index to read in the loop
    unsigned long magic = fn_8002CC1C(&cur, 2, 0);
    if ((unsigned short)magic == 0xC0DE) {
        ver = fn_8002CC1C(&cur, 2, 0);
        if ((unsigned short)ver > 4) {
            fn_80083024("[K3D]FAT0216: Can't load Font data $k%x, too recent for this LyN version (data version : %d, max supported : %d). \n", 0, ver, 4);
            return 0;
        }
        fd->f08 = fn_8002CE54(&cur, 2, 0);
        fd->f0C = fn_8002CE54(&cur, 2, 0);
        if ((unsigned short)ver >= 2) {
            fd->u10 = fn_8002CC1C(&cur, 2, 0);
            fd->p00 = fn_800400DC(lbl_804A807C, (unsigned long)fd->u10 << 5,
                                  *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
            size -= 4;
            unsigned short count2 = fn_8002CC1C(&cur, 2, 0);
            for (unsigned short j = 0; j < count2; j++) {
                unsigned short code = fn_8002CC1C(&cur, 2, 0);
                unsigned short value = fn_8002CC1C(&cur, 2, 0);
                if (3 * h->vec.count < 4 * h->count) {
                    K3D_HashUs tmp;
                    tmp.vec.data = 0;
                    tmp.vec.count = 0;
                    tmp.vec.maxSize = 0;
                    tmp.count = 0;
                    tmp.bits = 0;
                    tmp.mask = 0;
                    tmp.Create(h->bits + 1, h->emptyKey);
                    unsigned long oldSlots = h->vec.count;
                    for (unsigned long i = 0; i < oldSlots; i++) {
                        K3D_HashUs::Element* e = &h->vec.data[i];
                        if (e->key != h->emptyKey) {
                            unsigned long t;
                            tmp.bAddElement(e->key, e->value, t);
                            tmp.count++;
                        }
                    }
                    K3D_HashUs::Element* oldData = h->vec.data;
                    h->vec.data = tmp.vec.data;
                    tmp.vec.data = oldData;
                    fn_80031C30(&h->vec.count, &tmp.vec.count);
                    fn_80031C30(&h->vec.maxSize, &tmp.vec.maxSize);
                    fn_80031C30(&h->count, &tmp.count);
                    fn_80031C30(&h->bits, &tmp.bits);
                    fn_80031C30(&h->mask, &tmp.mask);
                    tmp.~K3D_HashUs();
                }
                unsigned long slot;
                if (h->bAddElement(code, value, slot)) h->count++;
            }
        } else {
            fd->u10 = 0x100;
            fd->p00 = fn_800400DC(lbl_804A807C, 0x2000, *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
        }
        memset(fd->p00, 0, (unsigned long)fd->u10 << 5);
        size -= 0xC;
        first = 0;
    } else {
        fd->u10 = 0x100;
        fd->p00 = fn_800400DC(lbl_804A807C, 0x2000, *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
        memset(fd->p00, 0, 0x2000);
        unsigned long off = (unsigned long)(unsigned short)magic << 5;
        ((float*)((char*)fd->p00 + off))[0] = fn_8002CE54(&cur, 2, 0);
        ((float*)((char*)fd->p00 + off))[1] = fn_8002CE54(&cur, 2, 0);
        ((float*)((char*)fd->p00 + off))[2] = fn_8002CE54(&cur, 2, 0);
        ((float*)((char*)fd->p00 + off))[3] = fn_8002CE54(&cur, 2, 0);
        fd->f08 = lbl_8054F078;
        fd->f0C = lbl_8054F078;
        size -= 0x12;
        first = 1;
    }

    unsigned long j = first;
    while (j < fd->u10 && size != 0) {
        unsigned long idx = fn_8002CC1C(&cur, 2, 0);
        unsigned long off = (idx & 0xFFFF) << 5;
        ((float*)((char*)fd->p00 + off))[0] = fn_8002CE54(&cur, 2, 0);
        ((float*)((char*)fd->p00 + off))[1] = fn_8002CE54(&cur, 2, 0);
        ((float*)((char*)fd->p00 + off))[2] = fn_8002CE54(&cur, 2, 0);
        ((float*)((char*)fd->p00 + off))[3] = fn_8002CE54(&cur, 2, 0);
        if ((unsigned short)ver >= 3) {
            ((float*)((char*)fd->p00 + off))[4] = fn_8002CE54(&cur, 2, 0);
            ((float*)((char*)fd->p00 + off))[5] = fn_8002CE54(&cur, 2, 0);
            ((float*)((char*)fd->p00 + off))[6] = fn_8002CE54(&cur, 2, 0);
            ((float*)((char*)fd->p00 + off))[7] = fn_8002CE54(&cur, 2, 0);
            size -= 4;
        }
        size -= 0x12;
        j++;
    }
    return fd;
}

// TOOhash<unsigned short, unsigned short, 2> / TOOvector<...>: instantiated for the font glyph hash.
template void K3D_HashUs::Create(unsigned long, unsigned short);
template int TOOvector<K3D_HashUs::Element, unsigned long, 0>::SetMaxSize(unsigned long);
template TOOvector<K3D_HashUs::Element, unsigned long, 0>::~TOOvector();
template K3D_HashUs::~TOOhash();

// K3D_texture::LoadDesc(unsigned long*& cur, unsigned long ver, unsigned long skip): reads the texture header
// from the stream. skip != 0 consumes the fields without storing them.
// NONMATCHING: 94% register allocation in the header reads (logic verified)
void K3D_texture::LoadDesc(unsigned long*& cur, unsigned long ver, unsigned long skip) {
    if (skip != 0) {
        fn_8002CC1C(&cur, 2, 0);
        fn_8002CC1C(&cur, 2, 0);
        fn_8002C964(&cur, 2, 0);
        fn_8002C964(&cur, 2, 0);
        fn_8002CC1C(&cur, 2, 0);
        if (ver >= 8) fn_8002CCDC(&cur, 2, 0, 0);
        fn_8002CCDC(&cur, 2, 0, 0);
        if (ver >= 2) {
            if (ver < 5) {
                unsigned long n = fn_8002CCDC(&cur, 2, 0, 0);
                for (unsigned long k = 0; k < n; k++) fn_8002CCDC(&cur, 2, 0, 0);
            }
            if (ver >= 5) fn_8002CCDC(&cur, 2, 0, 0);
        }
    } else {
        u08 = fn_8002CC1C(&cur, 2, 0);
        unsigned long h = fn_8002CC1C(&cur, 2, 0);
        u0A = h;
        if (u00 & 0x200000) {
            if ((int)(unsigned short)h == u08 * 6) u0A = u08;
        }
        if (ver >= 6) {
            u10 = fn_8002C964(&cur, 2, 0);
        } else {
            u10 = 0;
            fn_8002C964(&cur, 2, 0);
        }
        u13 = fn_8002C964(&cur, 2, 0);
        if (ver < 5) {
            u00 = u00 | ((unsigned long)fn_8002CC1C(&cur, 2, 0) << 8);
        } else {
            if (ver < 6) {
                fn_8002CC1C(&cur, 2, 0);
            } else {
                Priv_ReadDOEu8(0, (void**)&cur, 1, 0);
                if (ver < 9) fn_8002C964(&cur, 2, 0);
            }
        }
        if (ver >= 8) {
            u11 = fn_8002C964(&cur, 2, 0);
            u12 = fn_8002C964(&cur, 2, 0);
            if (ver < 9) {
                fn_8002C964(&cur, 2, 0);
                fn_8002C964(&cur, 2, 0);
            }
        } else {
            if (u00 & 0x400000) u11 = 0;
            else u11 = 1;
            if (u00 & 0x800000) u12 = 0;
            else u12 = 1;
        }
        unsigned long cnt = fn_8002CCDC(&cur, 2, 0, 0);
        if (cnt == 0) {
            u34 = 0;
        } else {
            fn_800312A4(cnt, (void*)&u34, (void*)p_Callback_LoadFont, 0, 0);
        }
        if (ver >= 2) {
        if (ver < 5) {
            unsigned long n = fn_8002CCDC(&cur, 2, 0, 0);
            for (unsigned long k = 0; k < n; k++) fn_8002CCDC(&cur, 2, 0, 0);
        }
        if (ver >= 5) u28 = fn_8002CCDC(&cur, 2, 0, 0);
        if (ver >= 9) u26 = fn_8002CC1C(&cur, 2, 0);
        if (ver >= 0xA) u2C = fn_8002C964(&cur, 2, 0);
        if (ver >= 0xB) {
            float f = fn_8002CE54(&cur, 2, 0);
            u0E = (unsigned short)(long)(lbl_8054FF40 * f);
        }
        }
    }
    CreateSamplerState();
}


// K3D_texture::pu32_LoadFromBuffer(BIG_S* buf, unsigned long* stream): reads the texture from the stream and returns
// the stream position after it (0 when the data version is too recent). The magic is the word 0xC0DEC0DE.
// NONMATCHING: 94% register allocation around the texdata calls (logic verified)
unsigned long* K3D_texture::pu32_LoadFromBuffer(BIG_S* buf, unsigned long* stream) {
    unsigned long* cur = stream;
    unsigned long ver = 0;
    unsigned long skip = 0;
    u00 = fn_8002CCDC(&cur, 2, 0, 0);
    if (u00 == 0xC0DEC0DE) {
        ver = fn_8002CCDC(&cur, 2, 0, 0);
        if (ver > 0xD) {
            fn_80083024("[K3D]FAT0217: Can't load Texture $k%x, too recent for this LyN version (data version : %d, max supported : %d). \n", 0, ver, 0xD);
            return 0;
        }
        u00 = fn_8002CCDC(&cur, 2, 0, 0);
    }
    if (ver < 3) u00 = (u00 & 0xF33FFFFF) | 0x02000000;
    if (ver < 0xC) u00 = u00 & ~0x8000UL;
    if (ver < 0xD) u00 = u00 | 0x10000000;
    if (ver < 5) u00 = u00 & ~0x0000FF00UL;
    SetType(u00, 2);
    if (ver >= 5) LoadDesc(cur, ver, 0);
    if (ver >= 6) {
        Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
        Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
        Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
        Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
    }
    if (u00 & 1) {
        if (ver < 5) LoadDesc(cur, ver, 0);
        fn_8002DD9C(0, &cur, 1, 0);
        if (ver < 5) fn_8002CCDC(&cur, 2, 0, 0);
        if (ver - 5 <= 1) u38 = fn_8002CCDC(&cur, 2, 0, 0);
        if (ver != 0 && ver < 5) u28 = fn_8002CCDC(&cur, 2, 0, 0);
        if (ver >= 6) {
            Priv_ReadDOEu16(0, (void**)&cur, 1, 0);
            Priv_ReadDOEu16(0, (void**)&cur, 1, 0);
            Priv_ReadDOEu8(0, (void**)&cur, 1, 0);
        }
        skip = 1;
    }
    if (ver < 5) {
        if (u00 & 2) {
            LoadDesc(cur, ver, skip);
            fn_8002CCDC(&cur, 2, 0, 0);
            fn_8002CCDC(&cur, 2, 0, 0);
            if (ver != 0) fn_8002CCDC(&cur, 2, 0, 0);
        }
        if (u00 & 4) {
            LoadDesc(cur, ver, skip);
            fn_8002CCDC(&cur, 2, 0, 0);
            fn_8002CCDC(&cur, 2, 0, 0);
            if (ver != 0) fn_8002CCDC(&cur, 2, 0, 0);
        }
    }
    if (u00 & 8) {
        if (ver < 5) LoadDesc(cur, ver, 0);
        u30->p04 = (void*)fn_8002CCDC(&cur, 2, 0, 0);
        unsigned long type = (unsigned long)u30->p04;
        if (type < 6 && lbl_804C1950[type] != 0) {
            void* obj = lbl_804C1950[type];
            u30->p00 = ((K3D_tt_Virt*)obj)->v2(buf, this);
        } else {
            u30->p04 = (void*)2;
            u30->p00 = ((K3D_tt_Virt*)lbl_804C1950[2])->v2(buf, this);
        }
        if (u30->p00 != 0) {
            cur = u30->p00->v5(cur);
        }
        if (u30->p00 != 0) {
            u00 = u00 | u30->p00->v8();
        }
    }
    if ((u00 & 0x100000) || (u00 & 0x1000000)) {
        if (ver >= 4) {
            Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
            Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
        }
    }
    if (ver >= 7) u38 = fn_8002CCDC(&cur, 2, 0, 0);
    return cur;
}

// Unnamed helper (K3D_texpro base): returns the buffer position unchanged.
extern "C" unsigned long* fn_8026E6C4(void* self, unsigned long* buf) {
    return buf;
}
