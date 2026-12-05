// K3D texture engine functions, 0x8026E6CC-0x8026FDEC: texture resource destroy and load callbacks
// (TGA, JPEG, texture object, texture data), the procedural texture set-up and the Bink texture/memory glue.
// Globals: lbl_804A807C = K3D heap manager; lbl_804C1950 = procedural texture slots (6 objects, +0x00..+0x14).
#include "LyN/lyn.h"

struct BIG_S;
class K3D_texture;

// Resource load reference (LOA_tt_Ref): f0 = loader handle, f4 = key (printed as %x), f8 = texture object.
struct LOA_tt_Ref {
    void* f0;
    unsigned long f4;
    K3D_texture* f8;
};

// K3D texture (only the fields these functions touch).
class K3D_texture {
public:
    unsigned long u00;              // 0x00 flags
    unsigned long u04;              // 0x04 state (0 = resident)
    char p08[0x24 - 0x08];
    unsigned short u24;             // 0x24 first mip level
    char p26[0x3C - 0x26];
    void* u3C;                      // 0x3C load request object (0xC bytes)
    static void DestroyTga(void* p);
    static void DestroyJpeg(void* p);
    static void* p_Callback_LoadTga(LOA_tt_Ref* ref);
    static unsigned long u32_GetMemNeeded(unsigned short w, unsigned short h, unsigned char fmt, unsigned long mip);
    long pu32_LoadFromBuffer(BIG_S* buf, unsigned long* stream);
};

// Bink player record (lbl_8054E128 = current player). Only the fields used in this file.
struct BIG_S_P4;
struct BIG_tt_DynAccess;
struct K3D_BinkPlayer_ {
    char p00[0x0C];
    unsigned long f0C;              // 0x0C
    unsigned long f10;              // 0x10
    void* f14;                      // 0x14 (passed to fn_80374550)
    char p18[0x04];
    unsigned char f1C;              // 0x1C
    unsigned char f1D;              // 0x1D flag byte (bits 1 and 2 gate the set-up)
    char p1E[0x02];
    char p20[0x14];                 // 0x20 block copied from lbl_804C1968 / passed to fn_80273528
    unsigned long f34;              // 0x34 size
    void* f38;                      // 0x38 (passed to fn_80376A60)
    void* f3C;                      // 0x3C load request / player active
    char p40[0x0C];
    unsigned char f4C;              // 0x4C
    char p4D[0x50 - 0x4D];
    char p50[0x60 - 0x50];          // 0x50 position (passed to Draw_Bink_textures)
    void* f60;                      // 0x60
    char p64[0x1DC - 0x64];         // 0x64 texture list (Free_Bink_textures)
    unsigned long f1DC;             // 0x1DC
    char p1E0[0x240 - 0x1E0];
    unsigned long f240;             // 0x240
    unsigned long f244;             // 0x244
    unsigned long f248;             // 0x248
};
extern K3D_BinkPlayer_* lbl_8054E128;
extern void* lbl_8054E120;
extern unsigned long lbl_8054E140;
extern long lbl_8054D238;
extern char lbl_804C1968[0x18];
extern void* lbl_8054E144;
extern unsigned long lbl_8054E154;
extern K3D_BinkPlayer_* lbl_8054E138;
extern char* lbl_8054D170;
extern "C" void Free_Bink_textures(void* list);
extern "C" void fn_80376A60(void* o);
extern "C" void fn_80273528(void* a, unsigned long key);
extern "C" void fn_80272B90(long ms, long doWork);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" void* fn_8027368C(long a, long b, long c, long d);
extern "C" void fn_80272A88(void* a, long b);
extern "C" long fn_802735F4(void* a, unsigned long key);
extern "C" void fn_80373DD0(const char* msg);
extern "C" void* fn_8003DDE0(void* f);
extern "C" void fn_802733DC();
extern "C" void fn_80273278();
extern "C" void fn_802732E4();
extern "C" void fn_802733D0();
extern "C" void fn_802733D4();
extern "C" void fn_8026F350();
extern "C" void fn_80272D2C(long a, unsigned long b);
extern unsigned long lbl_8054FF50;
extern void* lbl_8054E13C;
struct BIG_S_P4 {
    void ChangePrioDynAccess(unsigned long prio, BIG_tt_DynAccess* a);
};

// Engine, SDK and heap callees (declared, defined elsewhere)
extern char lbl_804A807C[0x480];                 // K3D heap manager
extern void* lbl_804C1950[6];                    // procedural texture slots
extern "C" void* fn_80076B78(unsigned long size);
extern "C" void* fn_80271BA0(void* self);
extern "C" void* fn_80271A08(void* self);
extern "C" void* fn_80270BF4(void* self);
extern "C" void* __ct__17K3D_texpro_perlinFv(void* self);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" char* fn_80007368(void* heap);       // heap entry lookup; +0x24 = user word
extern "C" long fn_8003101C(void* loader, void* src, unsigned long* out, long x, long y, long z);
extern "C" unsigned char fn_8002C964(void* cursor, long kind, long flags);
extern "C" unsigned short fn_8002CC1C(void* cursor, long kind, long flags);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" long fn_80031E0C(void* p);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* memset(void* dst, int v, unsigned long n);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" void* __ct__11K3D_textureFv(void* self);
extern "C" void fn_8026D244(void* req);
struct TexData_ { unsigned char b0; unsigned char b1; unsigned char b2; unsigned char b3; void* f4; void* f8; };
extern "C" long fn_8026EB14(TexData_* T, long stream, unsigned long n, unsigned long mip);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* user);
extern "C" void fn_800068C0(const char* fmt, ...);
int BIG_b_IsBinaryData();

extern "C" long fn_8026E6CC() { return 0; }

// Free a TGA or JPEG block (static): only if the loader accepts it.
void K3D_texture::DestroyTga(void* p) {
    if (p != 0 && fn_80031E0C(p) != 0) fn_800403C4(lbl_804A807C, p);
}

// TGA header as read from the stream: 0x12 bytes at 0x10 of the frame (the first 0x12 bytes of the block).
struct TgaHeader_ {
    unsigned char idLength;         // 0x00
    unsigned char cmapType;         // 0x01
    unsigned char imageType;        // 0x02
    unsigned char cmap[5];          // 0x03..0x07 (first index, length, entry size)
    unsigned short xOrigin;         // 0x08
    unsigned short yOrigin;         // 0x0A
    unsigned short width;           // 0x0C
    unsigned short height;          // 0x0E
    unsigned char pixelDepth;       // 0x10
    unsigned char descriptor;       // 0x11
};

// Loads a TGA: header check (32 bpp, no colour map, image type not 3 and below 9), then w*h 32-bit pixels.
void* K3D_texture::p_Callback_LoadTga(LOA_tt_Ref* ref) {
    unsigned long out;
    long stream;
    TgaHeader_ hdr;
    stream = fn_8003101C(ref->f0, ref, &out, 0, 0, -1);
    if (stream == 0) return 0;
    hdr.idLength = fn_8002C964(&stream, 2, 0);
    hdr.cmapType = fn_8002C964(&stream, 2, 0);
    hdr.imageType = fn_8002C964(&stream, 2, 0);
    hdr.cmap[0] = fn_8002C964(&stream, 2, 0);
    hdr.cmap[1] = fn_8002C964(&stream, 2, 0);
    hdr.cmap[2] = fn_8002C964(&stream, 2, 0);
    hdr.cmap[3] = fn_8002C964(&stream, 2, 0);
    hdr.cmap[4] = fn_8002C964(&stream, 2, 0);
    hdr.xOrigin = fn_8002CC1C(&stream, 2, 0);
    hdr.yOrigin = fn_8002CC1C(&stream, 2, 0);
    hdr.width = fn_8002CC1C(&stream, 2, 0);
    hdr.height = fn_8002CC1C(&stream, 2, 0);
    hdr.pixelDepth = fn_8002C964(&stream, 2, 0);
    hdr.descriptor = fn_8002C964(&stream, 2, 0);
    if (hdr.pixelDepth != 0x20 || hdr.cmap[2] != 0 || hdr.cmap[3] != 0 || hdr.imageType >= 9 || hdr.imageType == 3) {
        fn_800068C0("[K3D]ERR0204: Bad tga texture format $k%x.\n");
        return 0;
    }
    unsigned long* dst;
    unsigned long count;
    void* buf;
    count = (unsigned long)hdr.width * hdr.height * 4;
    char* ent = fn_80007368(lbl_804A807C);
    buf = fn_800400DC(lbl_804A807C, count + 0x32, *(void**)(ent + 0x24));
    memcpy(buf, &hdr, 0x12);
    dst = (unsigned long*)((char*)buf + 0x12);
    count >>= 2;
    while (count-- != 0) {
        *dst++ = fn_8002CCDC(&stream, 2, 0, 0);
    }
    return buf;
}

void K3D_texture::DestroyJpeg(void* p) {
    if (p != 0 && fn_80031E0C(p) != 0) fn_800403C4(lbl_804A807C, p);
}

// JPEG block: a count word then n bytes read from the stream.
extern "C" void* fn_8026E9A0(LOA_tt_Ref* ref) {
    long stream;
    unsigned long n;
    unsigned long count;
    void* buf;
    unsigned char* dst;
    stream = fn_8003101C(ref->f0, ref, &n, 0, 0, -1);
    if (stream == 0) return 0;
    count = n;
    char* ent = fn_80007368(lbl_804A807C);
    buf = fn_800400DC(lbl_804A807C, count + 4, *(void**)(ent + 0x24));
    memcpy(buf, &n, 4);
    dst = (unsigned char*)buf + 4;
    while (count-- != 0) {
        *dst++ = fn_8002C964(&stream, 2, 0);
    }
    return buf;
}

// Texture object load: allocate 0x54 bytes, construct, then read the texture data with pu32_LoadFromBuffer.
extern "C" K3D_texture* fn_8026EA58(LOA_tt_Ref* ref) {
    unsigned long out;
    long stream;
    stream = fn_8003101C(ref->f0, ref, &out, 0, 0, -1);
    if (stream == 0) return 0;
    void* data = ref->f0;
    char* ent = fn_80007368(lbl_804A807C);
    K3D_texture* tex = (K3D_texture*)fn_800400DC(lbl_804A807C, 0x54, *(void**)(ent + 0x24));
    if (tex != 0) {
        tex = (K3D_texture*)__ct__11K3D_textureFv(tex);
    }
    if (tex->pu32_LoadFromBuffer((BIG_S*)data, (unsigned long*)stream) == 0) return 0;
    tex->u04 = 0;
    return tex;
}

// Texture data reader: header (format, mip count, flags), then per-mip (w, h, offset) entries and the pixel
// buffer. Returns 1 on success, 0 when the data version is too recent.
struct TexEnt_ { unsigned short w; unsigned short h; unsigned long f4; };
extern "C" void fn_80083024(const char* fmt, ...);
void Priv_ReadDOEu8(unsigned char* dst, void** cursor, unsigned char n, const char* name);
extern "C" void fn_8002D720(void* dst, void* cursor, unsigned long size, long kind, long flags);
extern "C" unsigned long GXGetTexBufferSize(unsigned long w, unsigned long h, unsigned long fmt, unsigned long mip, unsigned long lod);
inline void* K3D_HeapAlloc_(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, *(void**)(fn_80007368(lbl_804A807C) + 0x24));
}
inline void* K3D_HeapAllocAlign_(unsigned long size, unsigned long align) {
    return fn_800401B0(lbl_804A807C, size, align, *(void**)(fn_80007368(lbl_804A807C) + 0x24));
}
// R4 (inferred): K3D_texture::LoadTexDataFromBuffer(K3D_texture_tt_texdata*, unsigned long*, unsigned long, unsigned short).
// Mips below the requested first level are skipped (offset 0); the rest go into one 32-byte aligned GX buffer.
extern "C" long fn_8026EB14(TexData_* T, long stream, unsigned long n, unsigned long mip) {
    unsigned long count;
    unsigned long version;
    unsigned long fmt;
    unsigned long mult;
    TexEnt_* e;
    version = fn_8002CCDC(&stream, 2, 0, 0);
    if (version > 1) {
        fn_80083024("[K3D]FAT0218: Can't load Texture Data, too recent for this LyN version (data version : %d, max supported : %d). \n", version, 1);
        return 0;
    }
    T->b0 = fn_8002C964(&stream, 2, 0);
    T->b1 = fn_8002C964(&stream, 2, 0);
    T->b2 = fn_8002C964(&stream, 2, 0);
    mult = (T->b2 & 1) ? 6 : 1;
    T->b3 = fn_8002C964(&stream, 2, 0);
    Priv_ReadDOEu8((unsigned char*)0, (void**)&stream, 1, (const char*)0);
    if (T->f8 == 0) {
        T->f8 = K3D_HeapAlloc_((mult * T->b1) << 3);
    }
    memset(T->f8, 0, (mult * T->b1) << 3);
    count = T->b1;
    if ((unsigned char)mip < count) count = (unsigned char)mip;
    unsigned short i;
    for (i = 0; i < count; i++) {
        e = (TexEnt_*)((char*)T->f8 + i * 8);
        e->w = fn_8002CC1C(&stream, 2, 0);
        e->h = fn_8002CC1C(&stream, 2, 0);
        unsigned long sz;
        if (version >= 1) {
            sz = K3D_texture::u32_GetMemNeeded(e->w, e->h, T->b0, 1);
        } else {
            sz = K3D_texture::u32_GetMemNeeded(e->w, e->h, T->b0, 0);
        }
        e->f4 = 0;
        fn_8002D720(0, &stream, sz, 2, 0);
    }
    switch (T->b0) {
    case 1:
    case 17:
    case 18:
        fmt = 1;
        break;
    case 9:
    case 27:
        fmt = 14;
        break;
    case 19:
        fmt = 3;
        break;
    case 21:
        fmt = 2;
        break;
    case 0:
        fmt = 6;
        break;
    default:
        fn_8006D598("Unimplimented texture format type %d for Wii.", T->b0);
        fmt = 6;
        break;
    }
    unsigned long base = 0;
    for (unsigned short k = (unsigned short)count; k < T->b1; k++) {
        e = (TexEnt_*)((char*)T->f8 + k * 8);
        e->w = fn_8002CC1C(&stream, 2, 0);
        e->h = fn_8002CC1C(&stream, 2, 0);
        if (base == 0) {
            unsigned char rem = T->b1 - count;
            base = (unsigned long)K3D_HeapAllocAlign_(GXGetTexBufferSize(e->w, e->h, fmt, rem > 1, rem), 0x20);
        }
        unsigned long sz2 = K3D_texture::u32_GetMemNeeded(e->w, e->h, T->b0, 1);
        unsigned long step = GXGetTexBufferSize(e->w, e->h, fmt, 0, 0);
        e->f4 = base;
        base += step;
        T->b2 |= 2;
        if (version < 1) {
            memset((void*)e->f4, 0, sz2);
            sz2 = K3D_texture::u32_GetMemNeeded(e->w, e->h, T->b0, 0);
        }
        fn_8002D720((void*)e->f4, &stream, sz2, 2, 0);
    }
    return 1;
}

// Texture data load: validates the stream, reuses or allocates the 0xC-byte request, reads the body.
// NONMATCHING: 98.9% register assignment of tex, stream and req
extern "C" void* fn_8026EEA4(LOA_tt_Ref* ref) {
    K3D_texture* tex = ref->f8;
    if (tex == 0) return 0;
    long stream;
    unsigned long out;
    stream = fn_8003101C(ref->f0, ref, &out, 0, 0, -1);
    if (stream == 0) return 0;
    if (out == 0) return 0;
    unsigned long* req = (unsigned long*)tex->u3C;
    bool had = false;
    if (req != 0) {
        unsigned long keep = req[2];
        had = true;
        memset(req, 0, 0xc);
        req[2] = keep;
    } else {
        char* ent = fn_80007368(lbl_804A807C);
        req = (unsigned long*)fn_800400DC(lbl_804A807C, 0xc, *(void**)(ent + 0x24));
        memset(req, 0, 0xc);
    }
    long ok = fn_8026EB14((TexData_*)req, stream, out, tex->u24);
    if (BIG_b_IsBinaryData() == 0 && ok == 0) {
        fn_800068C0("[K3D]ERR0209: Buffer overrun while loading texture $k%x. Maybe are you reading a different platform's format ?\n", ref->f4);
        fn_8026D244(req);
        if (had) {
            tex->u3C = 0;
        } else {
            fn_800403C4(lbl_804A807C, req);
        }
        return 0;
    }
    return req;
}

// Procedural texture set-up: six slots in lbl_804C1950 (slot 0 is not written here).
// NONMATCHING: 95.4% last slot built with a ternary; the target keeps the result in r3 via a branch
extern "C" void fn_8026EFFC() {
    void* p;
    p = fn_80076B78(0x258);
    if (p != 0) p = fn_80271BA0(p);
    lbl_804C1950[1] = p;
    p = fn_80076B78(0xc);
    if (p != 0) p = fn_80271A08(p);
    lbl_804C1950[2] = p;
    p = fn_80076B78(0x38);
    if (p != 0) p = __ct__17K3D_texpro_perlinFv(p);
    lbl_804C1950[3] = p;
    p = fn_80076B78(0x130);
    lbl_804C1950[5] = p != 0 ? fn_80270BF4(p) : 0;
}

// Procedural texture close: calls virtual slot 2 (offset 0x8) with 1 on each of the six slots.
// NONMATCHING: 95.8% vtable pointer in r5 instead of r12, and the target repeats a beq
extern "C" void fn_8026F0B0() {
    for (unsigned long i = 0; i < 6; i++) {
        void* o = lbl_804C1950[i];
        if (o != 0) {
            void** vt = *(void***)o;
            ((void (*)(void*, long))vt[2])(o, 1);
        }
    }
}

// Bink memory allocator (bump pool at lbl_8054E118, size lbl_8054FF54, used offset lbl_8054E158).
extern char* lbl_8054E118;
extern unsigned long lbl_8054E158;
extern unsigned long lbl_8054FF54;

extern "C" void* fn_8026F118(unsigned long size) {
    unsigned long used = lbl_8054E158;
    if (used + size > lbl_8054FF54) {
        char* ent = fn_80007368(lbl_804A807C);
        return fn_800400DC(lbl_804A807C, size, *(void**)(ent + 0x24));
    }
    lbl_8054E158 = used + size;
    return lbl_8054E118 + used;
}

// Bink memory free: pointers outside the bump pool go to the heap, pool pointers reset the bump offset.
extern "C" void fn_8026F180(char* p) {
    char* base = lbl_8054E118;
    if (p < base || p >= base + lbl_8054FF54) {
        fn_800403C4(lbl_804A807C, p);
    } else {
        lbl_8054E158 = 0;
    }
}

extern "C" void fn_8026F1B8() {}

// Bink player set-up: fills the six callback slots of this block, closes the player, then
// either attaches the player (same key) or changes its priority.
// NONMATCHING: 97.7% register order of the two loads from lbl_8054E154/E144 and the return path
extern "C" long fn_8026F1BC(void** tbl) {
    K3D_BinkPlayer_* p = lbl_8054E128;
    long r30 = 0;
    tbl[2] = (void*)fn_802733DC;
    tbl[0] = (void*)fn_80273278;
    tbl[1] = (void*)fn_802732E4;
    tbl[3] = (void*)fn_802733D0;
    tbl[4] = (void*)fn_802733D4;
    tbl[5] = (void*)fn_8026F350;
    fn_8026F350();
    if (lbl_8054E120 != 0 && (p->f1D & 2) == 0 && (p->f1D & 1) == 0) {
        if (lbl_8054E140 == p->f0C) {
            memcpy(p->p20, lbl_804C1968, 0x18);
            void* src = lbl_8054E144;
            unsigned long n = lbl_8054E154;
            void* dst = fn_8027368C(1, 0, 0, 0);
            memcpy(dst, src, n);
            void* h = fn_8003DDE0((void*)fn_8026F1B8);
            p->f240 = 0;
            p->f10 = lbl_8054E154;
            r30 = 1;
            p->f248 = 0;
            p->f244 = (unsigned long)-1;
            p->f3C = (void*)1;
            lbl_8054E138 = p;
            fn_8003DDE0(h);
            return r30;
        }
        void* h = fn_8003DDE0((void*)fn_8026F1B8);
        if (fn_802735F4(p->p20, p->f0C) != 0) {
            ((BIG_S_P4*)lbl_8054E120)->ChangePrioDynAccess(1, (BIG_tt_DynAccess*)p->p20);
            p->f10 = 0;
            r30 = 1;
            p->f3C = (void*)1;
            lbl_8054E138 = 0;
        } else {
            fn_80373DD0("Problem while opening file.");
        }
        fn_8003DDE0(h);
    }
    return r30;
}

// Bink player close: frees the player's texture list, releases its block (or the Bink file block) and resets state.
extern "C" void fn_8026F350() {
    K3D_BinkPlayer_* p = lbl_8054E128;
    if (lbl_8054E120 != 0 && p->f3C != 0) {
        Free_Bink_textures(p->p64);
        if (p->f4C == 0) {
            if (lbl_8054D238 != -1) {
                fn_8006D598("[Bink]WAR0006: Waiting that the video has finished reading the dvd to close it...\n");
                fn_80272B90(1, 0);
            }
            if (p->f0C != lbl_8054E140) {
                fn_80273528(p->p20, p->f0C);
            }
            lbl_8054D238 = -1;
        } else {
            fn_800403C4(lbl_804A807C, p->f60);
        }
        p->f3C = 0;
    }
    p->f1DC = 0;
    p->f60 = 0;
}

// Bink data block (0x38 bytes): f10 = read position, p20 = 0x14-byte block, f34 = end.
struct BinkBuf_ {
    char p00[0x10];
    unsigned long f10;
    char p14[0x0C];
    char p20[0x14];
    unsigned long f34;
};

// Pass-through: the first argument is unused (the caller's this).
extern "C" void fn_8026F414(void* self, void* a, long b) {
    fn_80272A88(a, b);
}

// Bink block read: a chunk of size min(unit, free) is handed to the Bink stream object (vtable slot 0x64 or 0x5C).
// NONMATCHING: 91.1% register allocation and one extra instruction block (+16 bytes) in the non-vcall path
extern "C" long fn_8026F420(BinkBuf_* a, unsigned long n, long useVCall) {
    if (lbl_8054D238 != -1) {
        fn_80272B90(1, 1);
    }
    unsigned long unit = lbl_8054FF50;
    void* fnp = (void*)fn_80272D2C;
    void* ret = fn_8027368C(1, 0, 0, 0);
    unsigned long want = n * unit;
    void* dst = (char*)ret + want;
    unsigned long size = unit;
    unsigned long avail = a->f34 - a->f10;
    if (avail < size) {
        size = avail;
    }
    if (size == 0) return 0;
    lbl_8054E138 = (K3D_BinkPlayer_*)a;
    lbl_8054D238 = n;
    if (useVCall != 0) {
        void* obj = lbl_8054E120;
        void** vt = *(void***)obj;
        long ok = ((long (*)(void*, void*, void*, unsigned long, unsigned long, void*, unsigned long, long))vt[25])(obj, a->p20, dst, a->f10, size, fnp, n, 0);
        if (ok != 0) {
            a->f10 += size;
            return size;
        }
        lbl_8054D238 = -1;
        return 0;
    }
    void* h = fn_8003DDE0((void*)fn_8026F1B8);
    lbl_8054E13C = h;
    void* obj = lbl_8054E120;
    void** vt = *(void***)obj;
    long ok = ((long (*)(void*, void*, void*, unsigned long, unsigned long, long))vt[23])(obj, a->p20, dst, a->f10, size, 0);
    if (ok != 0) {
        a->f10 += size;
        fn_80272D2C(0, n);
        fn_8003DDE0(lbl_8054E13C);
        return size;
    }
    fn_8003DDE0(lbl_8054E13C);
    lbl_8054D238 = -1;
    return 0;
}

// Bink preload: the key a (0 = invalid) becomes the current preload. Uses the Bink block lbl_804C1968.
extern unsigned long lbl_8054E148;
extern unsigned long lbl_8054E14C;
extern unsigned long lbl_8054E150;
extern unsigned long lbl_8054E154;
extern unsigned long lbl_8054D23C;
extern void* lbl_8054E13C;
extern void* lbl_8054E144;
extern "C" void fn_80272D6C(long a, long b);
extern "C" void fn_80272D0C(long a, unsigned long b);
extern "C" long fn_802735F4(void* hdr, unsigned long key);
extern "C" void* fn_8003DDE0(void* f);
// Bink file reader object (lbl_8054E120): vtable +0x5C = synchronous read, +0x64 = async
// read with a completion callback.
class BinkFile_ {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual long Read(void* acc, void* dst, unsigned long pos, unsigned long size, long z);
    virtual void v22();
    virtual long ReadAsync(void* acc, void* dst, unsigned long pos, unsigned long size, void* cb, void* user, long z);
};
// Bink preload of file key a (lbl_804C1968 = preload access block, lbl_8054E144 = preload buffer).
// flag != 0: asynchronous (deferred when a read is pending, lbl_8054D238 != -1); 0: synchronous read.
// NONMATCHING: 99.8% code identical; only the pooled-string offsets differ (0x70 vs 0x1B0): the original Bink TU
// pool starts at lbl_8042C688, here the texture strings of the same file come first.
#pragma pool_data on
extern "C" long fn_8026F590(void* a, long flag) {
    void* fnp;
    unsigned long size;
    void* h;
    long ok;
    if (a == 0) {
        fn_800068C0("[Bink]ERR0003: Invalid key given for preload: %0x\n", a);
        return 0;
    }
    if (lbl_8054E140 == (unsigned long)a) return 1;
    if (lbl_8054E148 != 0) {
        fn_8006D598("[Bink]WAR0007: A preload is already being done. Waiting that it's finished to proceed a new one(current:%0x, new one:%0x)\n", lbl_8054E140, a);
    }
    fnp = (void*)fn_80272D0C;
    if (lbl_8054E120 != 0) {
        h = fn_8003DDE0((void*)fn_8026F1B8);
        fn_80272D6C(1, 1);
        lbl_8054E140 = (unsigned long)a;
        lbl_8054D23C = 0;
        lbl_8054E14C = 1;
        if (fn_802735F4(lbl_804C1968, (unsigned long)a) != 0) {
            ((BIG_S_P4*)lbl_8054E120)->ChangePrioDynAccess(1, (BIG_tt_DynAccess*)lbl_804C1968);
        } else {
            lbl_8054E14C = 0;
            fn_80373DD0("Problem while preloading file.");
            fn_80272D6C(0, 1);
            return 0;
        }
        fn_8003DDE0(h);
        size = *(unsigned long*)(lbl_804C1968 + 0x14);
        if (lbl_8054FF50 < size) size = lbl_8054FF50;
        ok = 1;
        if (flag != 0) {
            if (lbl_8054D238 == -1) {
                lbl_8054E148 = 1;
                ok = ((BinkFile_*)lbl_8054E120)->ReadAsync(lbl_804C1968, lbl_8054E144, 0, size, fnp, a, 0);
            } else {
                lbl_8054E154 = size;
                lbl_8054E150 = 1;
            }
        } else {
            lbl_8054E13C = fn_8003DDE0((void*)fn_8026F1B8);
            ok = ((BinkFile_*)lbl_8054E120)->Read(lbl_804C1968, lbl_8054E144, 0, size, 0);
            fn_80272D0C(0, (unsigned long)a);
            fn_8003DDE0(lbl_8054E13C);
        }
        if (ok == 0) {
            fn_8006D598("[Bink]WAR0010: Couldn' preload from file %0x\n", a);
            lbl_8054E148 = 0;
            lbl_8054E154 = 0;
            return 0;
        }
        lbl_8054E154 = size;
    }
    return 1;
}

#pragma pool_data reset

// Bink block load: reads the file block of this player (f34 bytes) into the buffer at f60 and byte-swaps it.
extern "C" void fn_800401B0_decl_unused();
void STD_InvertU32BufferEndns(unsigned long* buf, unsigned long n);
// NONMATCHING: 92.7% branch layout of the success and failure paths
extern "C" void fn_8026F7B8(K3D_BinkPlayer_* p) {
    if (lbl_8054E120 == 0) return;
    if (p->f4C != 1) return;
    void* h = fn_8003DDE0((void*)fn_8026F1B8);
    if (fn_802735F4(p->p20, p->f0C) != 0) {
        unsigned long n = p->f34;
        char* ent = fn_80007368(lbl_804A807C);
        p->f60 = fn_800401B0(lbl_804A807C, n, 0x20, *(void**)(ent + 0x24));
        void** vt = *(void***)lbl_8054E120;
        long ok = ((long (*)(void*, void*, void*, long, unsigned long, long))vt[23])(lbl_8054E120, p->p20, p->f60, 0, p->f34, 0);
        if (ok != 0) {
            if (p->f34 != 0) {
                STD_InvertU32BufferEndns((unsigned long*)p->f60, p->f34 >> 2);
            }
            fn_80273528(p->p20, p->f0C);
            p->f10 = 0;
            p->f3C = (void*)1;
        } else {
            fn_80273528(p->p20, p->f0C);
            fn_800403C4(lbl_804A807C, p->f60);
            p->f60 = 0;
            fn_80373DD0("Problem while reading file.");
        }
    } else {
        fn_80373DD0("Problem while opening file.");
    }
    fn_8003DDE0(h);
}

// Bink memory hooks: registers the bump allocator (fn_8026F118 / fn_8026F180) with the Bink library.
extern "C" void fn_80377270(void* alloc, void* free);
extern "C" void fn_80373E30(void* f, void* args);
extern "C" void fn_803785D0();
extern void* lbl_8054FF48;
extern void* lbl_8054FF4C;
extern "C" void fn_8026F8F0() {
    void* args[2] = {lbl_8054FF48, lbl_8054FF4C};
    fn_80377270((void*)fn_8026F118, (void*)fn_8026F180);
    fn_80373E30((void*)fn_803785D0, args);
}

// Bink player state step: f4C 0 = open (preload), 1 = read, then create the Bink textures.
struct BinkTask_ { unsigned long z; void* q; };
extern "C" void fn_80374570(long a, void* t);
extern "C" void fn_80374560(void* f);
extern "C" void fn_80374550(void* a);
extern "C" void* fn_80374930(void* a, unsigned long b);
extern "C" void fn_80374810(void* a, void* b);
extern "C" void fn_80374910(void* a, void* b);
extern "C" long Create_Bink_textures(void* list, unsigned long flag);
extern "C" void fn_8026FA6C(K3D_BinkPlayer_* p, long flag);
// NONMATCHING: 99.9% register or schedule difference in the state switch, not diagnosed further
extern "C" long fn_8026F940(K3D_BinkPlayer_* p) {
    BinkTask_ t;
    long r31;
    t.z = 0;
    t.q = (char*)lbl_8054D170 + 0x64;
    fn_80374570(2, &t);
    switch (p->f4C) {
    case 0:
        fn_8026F590((void*)lbl_8054E128->f0C, 0);
        fn_80374560((void*)fn_8026F1BC);
        fn_80374550(lbl_8054E128->f14);
        r31 = (long)fn_80374930(0, 0x03105000);
        break;
    case 1:
        if (p->f60 == 0) {
            fn_8026F7B8(p);
        }
        if (p->f60 != 0) {
            r31 = (long)fn_80374930(p->f60, 0x04005400);
        }
        break;
    }
    if (r31 != 0) {
        fn_80374810((void*)r31, p->p64);
        if (Create_Bink_textures(p->p64, p->f1C & 4) != 0) {
            fn_80374910((void*)r31, p->p64);
        } else {
            fn_8026FA6C(p, 0);
            r31 = 0;
            fn_80373DD0("Problem while reading file.");
        }
    }
    return r31;
}

// Bink player close (flag 0): drops the texture list, the player block and resets the state words.
extern "C" void fn_8026FA6C(K3D_BinkPlayer_* p, long flag) {
    lbl_8054E128 = p;
    if (p->f38 != 0) {
        fn_80376A60(p->f38);
    }
    if (flag == 0) {
        if (lbl_8054E120 != 0 && p->f3C != 0) {
            Free_Bink_textures(p->p64);
            fn_800403C4(lbl_804A807C, p->f60);
            p->f3C = 0;
        }
        p->f1DC = 0;
        p->f60 = 0;
    }
}

// Render state block (lbl_8054E1C8 points to it): ZMode, indirect stage count and the cached matrix state.
struct WGLState_ {
    unsigned long f00;
    unsigned char f04;
    char p05[3];
    long f08;
    unsigned char f0C;
    char p0D[0xAB - 0x0D];
    unsigned char fAB;
    unsigned long fAC;
};
extern WGLState_* lbl_8054E1C8;
extern void* lbl_8054E178;
extern "C" void GXSetZMode(unsigned char enable, unsigned long func, unsigned char update);
extern "C" void GXGetProjectionv(float* v);
extern "C" void GXSetProjectionv(float* v);
extern "C" void GXSetProjection(void* m, long type);
extern "C" void GXLoadPosMtxImm(void* m, unsigned long id);
extern "C" void GXSetNumIndStages(unsigned char n);
extern "C" void GXSetTevDirect(unsigned char stage);
extern "C" void fn_8033D240(long a);
extern "C" void Draw_Bink_textures(void* list, void* pos, float w, float h);
struct K3D_S {
    void RSPrepare2D(unsigned long a, unsigned long b, unsigned long c);
};

// Bink frame draw: prepares 2D, resets the Z and indirect state, and when bit 4 of the player's flags is set
// draws its textures with an overridden projection (the player's w/h pair at f38).
// NONMATCHING: 98.0% block layout around the Z-mode and projection branches (one extra instruction)
extern "C" void fn_8026FAF8(K3D_BinkPlayer_* p) {
    ((K3D_S*)lbl_8054E178)->RSPrepare2D(0, 2, 0);
    if (lbl_8054E1C8->fAC != 0 || lbl_8054E1C8->f00 != 0) {
        lbl_8054E1C8->fAC = 0;
        fn_8033D240(0);
    }
    WGLState_* st = lbl_8054E1C8;
    if (st->f04 != 0 || st->f0C != 0 || st->f08 != 7 || st->f00 != 0) {
        GXSetZMode(0, 7, 0);
        st->f04 = 0;
        st->f0C = 0;
        st->f08 = 7;
    }
    if ((p->f1C & 4) != 0) {
        void** vt = *(void***)lbl_8054E178;
        ((void (*)(void*, long, long))vt[9])(lbl_8054E178, 0x10, 0);
        float proj[8];
        GXGetProjectionv(proj);
        GXSetProjection((char*)lbl_8054E178 + 0x1AE98, 1);
        GXLoadPosMtxImm((char*)lbl_8054E178 + 0x1AED8, 0);
        unsigned long* q = (unsigned long*)p->f38;
        float w = (float)q[0];
        float h = (float)q[1];
        Draw_Bink_textures(p->p64, p->p50, w, h);
        GXSetProjectionv(proj);
    }
    WGLState_* st2 = lbl_8054E1C8;
    if (st2->fAB != 0 || st2->f00 != 0) {
        st2->fAB = 0;
        GXSetNumIndStages(0);
    }
    GXSetTevDirect(0);
    GXSetTevDirect(1);
    GXSetTevDirect(2);
    GXSetTevDirect(3);
}

extern void* lbl_8054EAB8;
// Returns 1 when lbl_8054EAB8 is set (subic/subfe = "!= 0").
extern "C" long fn_8026FCB8() {
    return lbl_8054EAB8 != 0;
}

// Bink open/play request: returns 1 when the request is already there, otherwise queues it on the player (lbl_8054E120).
struct BinkObj_ { char p00[0x1C]; unsigned long f1C; };
struct DynAcc_ { char p00[0x18]; unsigned long f18; };
extern void* lbl_8054E12C;
extern "C" long fn_80273430(void** out, void* a);
extern "C" void fn_80025230(void* o, void* p);
// NONMATCHING: 90.0% frame layout and local ordering (target frame 0x40, ours 0x50)
extern "C" long fn_8026FCC8(void* a, long flag) {
    void* obj = 0;
    if (lbl_8054E12C == 0) return 0;
    long res = fn_80273430(&obj, a);
    long r31 = (res == 0);
    if (r31 == 0) {
        ((BinkObj_*)obj)->f1C += 1;
        if (flag == 0) return 1;
    }
    void* h = fn_8003DDE0((void*)fn_8026F1B8);
    DynAcc_ d;
    void* local10 = a;
    void** vt = *(void***)lbl_8054E120;
    long r = ((long (*)(void*, DynAcc_*, void*, long, long))vt[20])(lbl_8054E120, &d, a, flag, 0);
    if (r != 0) {
        if (r31 != 0) {
            ((BIG_S_P4*)lbl_8054E120)->ChangePrioDynAccess(1, (BIG_tt_DynAccess*)&d);
            d.f18 = 1;
            fn_80025230(lbl_8054E12C, &local10);
        } else if (flag != 0) {
            ((void (*)(void*, DynAcc_*))vt[21])(lbl_8054E120, &d);
        }
    }
    fn_8003DDE0(h);
    return r;
}
