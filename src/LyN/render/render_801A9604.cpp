// Render texture / JPEG stream natives at 0x801A9604-0x801AA9F4 (packet D0100).
// Script natives pop their arguments (last first), call the _C-level helpers below, push the result, return pc + 4.
// lbl_8054DFC4 = TexState_ (two texture slots A and B, each a buffer pointer plus a K3D texture index).
// RND_Buf_ = {data, size} buffer; RND_Stream = {base, cur, size} output stream.
#include "LyN/lyn.h"

struct RND_Buf_ { char* data; unsigned long size; };
struct RND_Stream { char* base; char* cur; unsigned long size; };
struct RND_Chunk_ { unsigned long len; char payload[4]; };
struct RND_Ent_ { char p00[4]; unsigned long size; char p08[8]; char payload[4]; };   // payload at +0x10

struct TexState_ {
    unsigned long f00;            // +0x00 (100 = default quality)
    unsigned long f04;            // +0x04 (0x10000 = size budget)
    unsigned long w08;            // +0x08
    unsigned long h0C;            // +0x0C
    unsigned long f10;            // +0x10 flag
    char* pA;                     // +0x14
    char* pB;                     // +0x18
    long idxA;                    // +0x1C K3D texture index (-1 = none)
    long idxB;                    // +0x20
};

struct _jpegdata {               // JpegInfo / JpegRead / JpegWrite record (0x30 bytes)
    unsigned long data;           // +0x00
    unsigned long w;              // +0x04
    unsigned long h;              // +0x08
    unsigned long dst0C;          // +0x0C
    char pad10[0xC];
    unsigned long q1C;            // +0x1C quality
    char pad20[0xC];
    unsigned long size2C;         // +0x2C output size
};

class K3D_texture {
public:
    unsigned long flags00;        // +0x00
    void* p04;                    // +0x04
    unsigned short w08;           // +0x08
    unsigned short h0A;           // +0x0A
    char p0C[4];
    unsigned char b10;            // +0x10 format
    char p11[0x24 - 0x11];
    unsigned short h24;           // +0x24 first mip level
    char p26[0x28 - 0x26];
    void* p28;                    // +0x28
    unsigned char b2C;            // +0x2C
    char p2D[0x30 - 0x2D];
    unsigned long u30;            // +0x30 (must be 0)
    char p34[4];
    void* u38;                    // +0x38 (must be set)
    unsigned char u8_GetNumMipMapLevel();
    unsigned long u32_GetMemNeededMipMapLevel(unsigned long mip, unsigned long n);
};

struct K3D_S {
    void TexConvertRGBATileToUntile(void* dst, const void* src, unsigned short w, unsigned short h);
    void TexConvertRGBAUntileToTile(void* dst, const void* src, unsigned short w, unsigned short h);
};

typedef void* (*K3DFn6C)(void* self, void* a, unsigned long b, unsigned long c);
typedef void (*K3DFn70)(void* self, void* a);
inline void* K3D_Call6C(void* self, void* a) { return ((K3DFn6C)(*(void***)self)[27])(self, a, 0, 0); }
inline void K3D_Call70(void* self, void* a) { ((K3DFn70)(*(void***)self)[28])(self, a); }

extern TexState_* lbl_8054DFC4;       // texture state
extern unsigned long lbl_8054DFC0;    // flag: set by fn_801AA91C, cleared by the texture upload
extern void* lbl_8054DDE8;            // table used by fn_80271490 (key lookup)
extern void* lbl_8054E178;            // K3D root (texture manager at +0x1AFA8)
extern char lbl_804A807C[0x480];      // heap manager
extern char lbl_804B2768[0x40];       // helper table (+0x24 = enable word)
extern unsigned long lbl_8054FBE0;
extern char* lbl_8054DE18;            // VM stack data
extern unsigned long lbl_8054DE20;    // VM stack byte counter
extern unsigned long lbl_8054DE24;    // VM stack entry count
extern void** lbl_8054DE1C;           // VM pointer stack

extern "C" long fn_8007E2C0();                                  // pop long
extern "C" void* fn_8007E2EC();                                 // pop (pointer variant)
extern "C" void fn_8007E434(long v);                            // push long
extern "C" void* fn_801A8848();                                 // pop buffer pointer
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long n);   // heap realloc
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);   // heap alloc
extern "C" char* fn_80007368(void* heap);                       // heap entry (+0x24 = user word)
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* memset(void* dst, int v, unsigned long n);
extern "C" void fn_800D1B40(void* self, void* buf, long n);
extern "C" long fn_800D1DD4(void* self, void* buf, long n);
extern "C" void* fn_800F00CC();
extern "C" void* fn_80271490(void* table, long key);
extern "C" void fn_8028797C(void* mgr, long idx);
extern "C" void fn_8001C108(void* a, void* b, unsigned long w, unsigned long h);
extern "C" void fn_8001C140(void* a, void* b, unsigned long w, unsigned long h);
extern "C" void fn_8001C1D4(void* a, void* b, unsigned long w, unsigned long h);
extern "C" void fn_8001C29C(void* a, void* b, unsigned long w, unsigned long h);
extern "C" void fn_8001C38C(void* a, void* b, unsigned long w, unsigned long h);
extern "C" void fn_8001C410(void* a, void* b, unsigned long w, unsigned long h);
extern "C" void fn_8001D07C(void* a, void* b, unsigned long w, unsigned long h);
extern "C" void fn_8001D0DC(void* a, void* b, unsigned long w, unsigned long h);
extern "C" void fn_8001D158(void* a, unsigned long w, unsigned long h, void* b, unsigned long c, unsigned long d);
extern "C" void fn_8001D1B8(void* a, unsigned long m, unsigned long w, unsigned long h, void* c);
extern "C" void fn_8001D228(unsigned long flags, unsigned long mip, unsigned long* w, unsigned long* h,
                            void* a, void* b, void* c, float ratio);
extern "C" void fn_8001D454(void* a, void* b, unsigned long w, unsigned long h, unsigned long k);
extern "C" void fn_8001D954(void* a, void* b, unsigned long w, unsigned long h);
extern "C" void fn_8001D9E0(void* a, void* b, unsigned long w, unsigned long h);

void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long flag);
void JpegInfo(_jpegdata* j, const void* buf);
void JpegRead(_jpegdata* j, const void* buf);
void JpegWrite(_jpegdata* j);
void GDK_images_Invert24YAndRB(unsigned char* a, unsigned char* b, unsigned long w, unsigned long h);
void GDK_images_Convert24To32Bpp(unsigned char* a, unsigned char* b, unsigned long w, unsigned long h);

// Pops the top of the VM pointer stack, writes the constant address into it, then replaces it with a new pointer.
extern "C" char* fn_801A9604(char* pc) {
    long a = fn_8007E2C0();
    void* buf = fn_801A8848();
    if (*(unsigned long*)(lbl_804B2768 + 0x24)) {
        fn_800D1B40(lbl_804B2768, buf, a);
    }
    return pc + 4;
}

// NONMATCHING: 96.6% the target loads *dst once more before the call (dead value); logic matches
extern "C" char* fn_801A9660(char* pc) {
    long* dst = (long*)fn_8007E2EC();
    long v = fn_8007E2C0();
    void* buf = fn_801A8848();
    if (*(unsigned long*)(lbl_804B2768 + 0x24)) {
        *dst = *dst + fn_800D1DD4(lbl_804B2768, buf, v);
    }
    return pc + 4;
}

extern "C" void fn_801A96D4(RND_Buf_* p, RND_Chunk_* q) {
    p->size += q->len;
    p->data = (char*)fn_800404E8(lbl_804A807C, p->data, p->size);
    memcpy(p->data + p->size - q->len, q->payload, q->len);
}

extern "C" char* fn_801A973C(char* pc) {
    RND_Chunk_* q = (RND_Chunk_*)fn_8007E2C0();
    RND_Buf_* p = (RND_Buf_*)fn_801A8848();
    fn_801A96D4(p, q);
    return pc + 4;
}

extern "C" void fn_801A977C(RND_Buf_* p, long key) {
    RND_Ent_* e = (RND_Ent_*)fn_80271490(lbl_8054DDE8, key);
    if (e) {
        p->size += e->size;
        p->data = (char*)fn_800404E8(lbl_804A807C, p->data, p->size);
        memcpy(p->data + p->size - e->size, e->payload, e->size);
    }
}

extern "C" char* fn_801A97F4(char* pc) {
    long key = fn_8007E2C0();
    RND_Buf_* p = (RND_Buf_*)fn_801A8848();
    fn_801A977C(p, key);
    return pc + 4;
}

extern "C" char* fn_801A9834(char* pc) {
    fn_801A8848();
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

// NONMATCHING: 99.0% register allocation of the copy
extern "C" void fn_801A9870(RND_Buf_* p, const RND_Buf_* q) {
    p->size = q->size;
    p->data = (char*)fn_800404E8(lbl_804A807C, p->data, q->size);
    memcpy(p->data, q->data, p->size);
}

extern "C" char* fn_801A98C4(char* pc) {
    RND_Buf_* src = (RND_Buf_*)fn_801A8848();
    RND_Buf_* dst = (RND_Buf_*)fn_801A8848();
    fn_801A9870(dst, src);
    return pc + 4;
}

extern "C" char* fn_801A9904(char* pc) {
    unsigned long b = lbl_8054DE20;
    unsigned long c = lbl_8054DE24;
    lbl_8054DE20 = b - 4;
    lbl_8054DE24 = c - 1;
    return pc + 4;
}

// NONMATCHING: 85.2% VM stack store order and register choice (logic matches)
extern "C" char* fn_801A9924(char* pc) {
    lbl_8054DE20 -= 4;
    lbl_8054DE24 -= 1;
    *(unsigned long*)lbl_8054DE1C[lbl_8054DE24] = (unsigned long)&lbl_8054FBE0;
    *(unsigned long*)(lbl_8054DE18 + lbl_8054DE20) = 1;
    ((char**)lbl_8054DE1C)[lbl_8054DE24] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE24 += 1;
    lbl_8054DE20 += 4;
    return pc + 4;
}

extern "C" void fn_801A9998() {
    if (!lbl_8054DFC4) {
        char* ent = fn_80007368(lbl_804A807C);
        lbl_8054DFC4 = (TexState_*)fn_800400DC(lbl_804A807C, 0x24, *(unsigned long*)(ent + 0x24));
    }
    lbl_8054DFC4->f00 = 100;
    lbl_8054DFC4->f04 = 0x10000;
    lbl_8054DFC4->w08 = -1;
    lbl_8054DFC4->h0C = -1;
    lbl_8054DFC4->f10 = 0;
    lbl_8054DFC4->pA = 0;
    lbl_8054DFC4->pB = 0;
    lbl_8054DFC4->idxA = -1;
    lbl_8054DFC4->idxB = -1;
}

extern "C" void fn_801A9A44() {
    if (lbl_8054DFC4->pA) {
        fn_8028797C(*(void**)((char*)lbl_8054E178 + 0x1AFA8), lbl_8054DFC4->idxA);
        lbl_8054DFC4->pA = 0;
    }
    if (lbl_8054DFC4->pB) {
        fn_8028797C(*(void**)((char*)lbl_8054E178 + 0x1AFA8), lbl_8054DFC4->idxB);
        lbl_8054DFC4->pB = 0;
    }
    lbl_8054DFC4->f00 = 100;
    lbl_8054DFC4->f04 = 0x10000;
    lbl_8054DFC4->w08 = -1;
    lbl_8054DFC4->h0C = -1;
    lbl_8054DFC4->f10 = 0;
}

extern "C" char* fn_801A9AF8(char* pc) {
    long v = fn_8007E2C0();
    lbl_8054DFC4->f04 = v;
    return pc + 4;
}

extern "C" char* fn_801A9B30(char* pc) {
    long v = fn_8007E2C0();
    lbl_8054DFC4->f10 = (v != 0);
    return pc + 4;
}

// Texture upload core: decodes a (key-addressed) texture into the stream a, returns 0 or an error code.
// NONMATCHING: 84.5% register allocation and block layout of the 1192-byte body (logic transcribed)
extern "C" long fn_801A9B70(unsigned long key, char** a, unsigned long* b, unsigned long flag, char** c) {
    TexState_* g = lbl_8054DFC4;
    if (!g->pA || !g->pB) return 7;
    K3D_texture* desc = (K3D_texture*)LOA_pt_KeySearchRealAddress(key, 0);
    if (!desc || desc->u30 != 0) return 1;
    void* tex = K3D_Call6C(lbl_8054E178, desc);
    if (!tex) return 2;
    unsigned long w = desc->w08 >= 0x20 ? desc->w08 : 0x20;
    unsigned long h = desc->h0A >= 0x20 ? desc->h0A : 0x20;
    w &= 0xFFFF;
    h &= 0xFFFF;
    g = lbl_8054DFC4;
    if (w > g->w08 || h > g->h0C) {
        K3D_Call70(lbl_8054E178, desc);
        return 3;
    }
    char* r21 = 0;
    unsigned char type = desc->b10;
    switch (type) {
    case 9:
        fn_8001D9E0(g->pA, tex, w, h);
        fn_8001D1B8(g->pA, 0, w, h, g->pB);
        fn_8001D0DC(g->pA, g->pB, w, h);
        r21 = lbl_8054DFC4->pA;
        break;
    case 0xa:
        fn_8001D1B8(tex, 1, w, h, g->pA);
        fn_8001D0DC(g->pB, g->pA, w, h);
        r21 = lbl_8054DFC4->pB;
        break;
    case 0xb:
        fn_8001D1B8(tex, 2, w, h, g->pA);
        fn_8001D0DC(g->pB, g->pA, w, h);
        r21 = lbl_8054DFC4->pB;
        break;
    case 0x12:
        fn_8001C108(g->pA, tex, w, h);
        GDK_images_Invert24YAndRB((unsigned char*)g->pA, (unsigned char*)g->pA, w, h);
        r21 = lbl_8054DFC4->pA;
        break;
    case 0x13: {
        unsigned char* d = (unsigned char*)g->pA;
        unsigned char* s = (unsigned char*)tex;
        unsigned long n = w * h;
        for (unsigned long i = 0; i < n; i++) {
            d[0] = s[0];
            d[1] = s[0];
            d[2] = s[0];
            d += 3;
            s += 2;
        }
        GDK_images_Invert24YAndRB((unsigned char*)d, (unsigned char*)d, w, h);
        r21 = lbl_8054DFC4->pA;
        break;
    }
    case 0x0:
        ((K3D_S*)lbl_8054E178)->TexConvertRGBATileToUntile(g->pA, tex, w, h);
        fn_8001D07C(g->pB, g->pA, w, h);
        r21 = lbl_8054DFC4->pB;
        break;
    default:
        K3D_Call70(lbl_8054E178, desc);
        return 0;
    }
    g = lbl_8054DFC4;
    char* r24 = (r21 != g->pA) ? g->pA : g->pB;
    unsigned long r20 = g->f04;
    if (!flag) {
        if (!g->f10) {
            if (*b < r20) r20 = *b;
        } else {
            if (*b != r20) {
                K3D_Call70(lbl_8054E178, desc);
                return 3;
            }
        }
    }
    unsigned long r22 = g->f00;
    _jpegdata jp;
    long r23;
    do {
        memset(&jp, 0, 0x30);
        jp.data = (unsigned long)r21;
        jp.w = w;
        jp.h = h;
        jp.dst0C = (unsigned long)r24;
        jp.q1C = r22;
        JpegWrite(&jp);
        r23 = jp.size2C;
        r22 -= 5;
    } while ((long)r23 > (long)r20);
    if (flag) {
        if (lbl_8054DFC4->f10) r23 = lbl_8054DFC4->f04;
        *b = r23;
    }
    if (!*a) {
        *a = (char*)fn_800400DC(lbl_804A807C, r23, *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
    } else {
        *a = (char*)fn_800404E8(lbl_804A807C, *a, r23);
    }
    memcpy(*a, r24, jp.size2C);
    g = lbl_8054DFC4;
    if (g->f10) {
        memset(*a + jp.size2C, 0, g->f04 - jp.size2C);
    }
    if (c) {
        *c = *a + (g->f10 ? g->f04 : jp.size2C);
    }
    K3D_Call70(lbl_8054E178, desc);
    return 0;
}

extern "C" long fn_801AA018(unsigned long key, RND_Buf_* p) {
    if (!p) return 4;
    return fn_801A9B70(key, (char**)p, &p->size, 1, 0);
}

extern "C" char* fn_801AA038(char* pc) {
    RND_Buf_* buf = (RND_Buf_*)fn_801A8848();
    long key = fn_8007E2C0();
    long r = fn_801AA018(key, buf);
    fn_8007E434(r);
    return pc + 4;
}

extern "C" long fn_801AA07C(unsigned long key, RND_Stream* s) {
    unsigned long n;
    if (!s || !(n = s->size)) return 4;
    if (!s->base) {
        char* ent = fn_80007368(lbl_804A807C);
        s->base = (char*)fn_800400DC(lbl_804A807C, n, *(unsigned long*)(ent + 0x24));
        s->cur = s->base;
    }
    return fn_801A9B70(key, (char**)s, &s->size, 0, (char**)&s->cur);
}

extern "C" char* fn_801AA10C(char* pc) {
    RND_Stream* o = (RND_Stream*)fn_800F00CC();
    long key = fn_8007E2C0();
    fn_8007E434(fn_801AA07C(key, o));
    return pc + 4;
}

// JPEG load into a fixed-size destination; returns 0 when the decoded size matches the requested mip size.
extern "C" long fn_801AA150(char* buf, unsigned long wantW, unsigned long wantH, unsigned char mode,
                            char* dst, unsigned long flagA, unsigned long flagB) {
    _jpegdata jp;
    memset(&jp, 0, 0x30);
    JpegInfo(&jp, buf);
    unsigned long w = jp.w;
    unsigned long h = jp.h;
    if (w > lbl_8054DFC4->w08 || h > lbl_8054DFC4->h0C) return 3;
    jp.data = (unsigned long)dst;
    JpegRead(&jp, buf);
    if (flagA) fn_8001C38C(dst, dst, w, h);
    if (!(mode & 0xFF)) {
        if (flagB) fn_8001C29C(dst, dst, w, h);
        else fn_8001C410(dst, dst, w, h);
    } else {
        if (flagB) GDK_images_Invert24YAndRB((unsigned char*)dst, (unsigned char*)dst, w, h);
    }
    while (w > wantW) {
        fn_8001C140(dst, dst, w, h);
        w >>= 1;
    }
    while (h > wantH) {
        fn_8001C1D4(dst, dst, w, h);
        h >>= 1;
    }
    if (wantW != w || wantH != h) return 3;
    return 0;
}

// Texture upload: decodes the texture for key into the A/B slots of the state and writes the stream.
// NONMATCHING: 85.1% register allocation and block layout in the mip loop (logic transcribed)
extern "C" long fn_801AA2C8(char* A, char* B, unsigned long key, unsigned long C, unsigned long D) {
    TexState_* g = lbl_8054DFC4;
    if (!g->pA || !g->pB) return 7;
    K3D_texture* desc = (K3D_texture*)LOA_pt_KeySearchRealAddress(key, 0);
    if (!desc || desc->u30 != 0) return 1;
    if (!desc->u38) return 2;
    g = lbl_8054DFC4;
    if (desc->w08 > g->w08 || desc->h0A > g->h0C) return 3;
    char* tex = (char*)K3D_Call6C(lbl_8054E178, desc);
    if (!tex) return 1;
    unsigned long wtmp = desc->w08;
    unsigned long htmp = desc->h0A;
    unsigned long nmip = desc->u8_GetNumMipMapLevel();
    unsigned long r24 = (nmip & 0xFF) - desc->h24;
    unsigned char fmt = desc->b10;
    long e = fn_801AA150(A, wtmp, htmp, fmt, lbl_8054DFC4->pA, C, D);
    if (e) {
        K3D_Call70(lbl_8054E178, desc);
        return e;
    }
    GDK_images_Convert24To32Bpp((unsigned char*)lbl_8054DFC4->pA, (unsigned char*)lbl_8054DFC4->pA, wtmp, htmp);
    if (B) {
        e = fn_801AA150(B, wtmp, htmp, fmt, lbl_8054DFC4->pB, C, D);
        if (e) {
            K3D_Call70(lbl_8054E178, desc);
            return e;
        }
        unsigned long j = 3;
        unsigned long i = 0;
        while (j < wtmp * htmp * 4) {
            lbl_8054DFC4->pA[j] = lbl_8054DFC4->pB[i];
            i += 3;
            j += 4;
        }
    }
    if (lbl_8054DFC0) {
        lbl_8054DFC0 = 0;
        char* p = lbl_8054DFC4->pA + 3;
        char* q = p + wtmp * (htmp - 1) * 4;
        for (unsigned long x = 0; x < wtmp; x++) {
            *p = 0;
            *q = 0;
            p += 4;
            q += 4;
        }
        p = lbl_8054DFC4->pA + 3;
        q = p + (wtmp - 1) * 4;
        for (unsigned long y = 0; y < htmp; y++) {
            *p = 0;
            *q = 0;
            p += wtmp * 4;
            q += wtmp * 4;
        }
    }
    unsigned long r25 = 0;
    if (r24 > 1) {
        unsigned long w0 = desc->flags00;
        unsigned long t = (w0 & 0x100) != 0;
        t |= (w0 & 0x200) ? 2 : 0;
        t |= (w0 & 0x400) ? 4 : 0;
        t |= (desc->b2C & 1) ? 0x10 : 0;
        r25 = (unsigned short)t;
    }
    unsigned long mip = desc->h24;
    unsigned long off = 0;
    while (mip < r24) {
        g = lbl_8054DFC4;
        char* r28 = tex + off;
        char* pA = g->pA;
        char* pB = g->pB;
        if (mip != 0) {
            float ratio = (float)(unsigned long)mip / (float)(unsigned long)(r24 - 1);
            fn_8001D228(r25, mip, &wtmp, &htmp, pA, pA, desc->p28, ratio);
        }
        switch (desc->b10) {
        case 9:
            fn_8001D158(pA, wtmp, htmp, pB, 0, 1);
            fn_8001D954(r28, pB, wtmp, htmp);
            break;
        case 0xa:
            fn_8001D158(pA, wtmp, htmp, r28, 1, 1);
            break;
        case 0xb:
            fn_8001D158(pA, wtmp, htmp, r28, 2, 1);
            break;
        case 0x12: {
            unsigned long n = wtmp * htmp;
            char* s = pA;
            for (unsigned long i = 0; i < n; i++) {
                pB[i] = s[0];
                s += 4;
            }
            fn_8001D454(r28, pB, wtmp, htmp, 8);
            break;
        }
        case 0x13: {
            unsigned long n = wtmp * htmp;
            char* s = pA;
            char* d = pB;
            for (unsigned long i = 0; i < n; i++) {
                d[0] = s[0];
                d[1] = (B == 0) ? (char)0xff : s[3];
                d += 2;
                s += 4;
            }
            fn_8001D454(r28, pB, wtmp, htmp, 0x10);
            break;
        }
        case 0x11: {
            unsigned long n = wtmp * htmp;
            char* s = pA;
            char* d = pB;
            for (unsigned long i = 0; i < n; i++) {
                d[i] = (B == 0) ? s[0] : s[3];
                s += 4;
            }
            fn_8001D454(r28, pB, wtmp, htmp, 8);
            break;
        }
        case 0x0:
            ((K3D_S*)lbl_8054E178)->TexConvertRGBAUntileToTile(pB, pA, wtmp, htmp);
            memcpy(r28, pB, wtmp * htmp * 4);
            break;
        default:
            break;
        }
        off += desc->u32_GetMemNeededMipMapLevel(mip, 1);
        mip++;
    }
    K3D_Call70(lbl_8054E178, desc);
    return 0;
}

extern "C" char* fn_801AA91C(char* pc) {
    lbl_8054DFC0 = 1;
    return pc + 4;
}

extern "C" long fn_801AA92C(RND_Buf_* s, unsigned long mode) {
    if (!s || !s->size || !s->data) return 4;
    RND_Buf_ tmp;
    RND_Buf_* r31 = s;
    if (s->size & 0xFFF) {
        unsigned long n = s->size + (0x1000 - (s->size & 0xFFF));
        tmp.size = n;
        tmp.data = (char*)fn_80040290(lbl_804A807C, tmp.size);
        memcpy(tmp.data, s->data, s->size);
        r31 = &tmp;
    }
    long r30 = fn_801AA2C8(r31->data, 0, mode, 0, 1);
    if (r31 != s) fn_80040488(lbl_804A807C, r31->data);
    return r30;
}
