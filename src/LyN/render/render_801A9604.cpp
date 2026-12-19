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
    long w08;                     // +0x08 max width
    long h0C;                     // +0x0C max height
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

struct K3D_S {                  // global render object: virtual slot N at vtable +8+4*N
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void* vf25(K3D_texture* t, unsigned long a, unsigned long b);   // +0x6C lock texture data
    virtual void vf26(K3D_texture* t);                                       // +0x70 unlock texture data
    void TexConvertRGBATileToUntile(void* dst, const void* src, unsigned short w, unsigned short h);
    void TexConvertRGBAUntileToTile(void* dst, const void* src, unsigned short w, unsigned short h);
};

#define K3D_ ((K3D_S*)lbl_8054E178)

extern TexState_* lbl_8054DFC4;       // texture state
extern unsigned long lbl_8054DFC0;    // flag: set by fn_801AA91C, cleared by the texture upload
extern void* lbl_8054DDE8;            // table used by fn_80271490 (key lookup)
extern void* lbl_8054E178;            // K3D root (texture manager at +0x1AFA8)
extern char lbl_804A807C[0x480];      // heap manager
extern char lbl_804B2768[0x40];       // helper table (+0x24 = enable word)
extern unsigned long lbl_8054FBE0;
extern char* lbl_8054DE18;            // VM stack data
extern long lbl_8054DE20;    // VM stack byte counter
extern unsigned long lbl_8054DE24;    // VM stack entry count
extern char** lbl_8054DE1C;           // VM pointer stack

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
extern "C" long fn_800D1DD4(void* self, void* buf, long n, unsigned long add);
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
extern "C" void fn_8001D158(void* a, unsigned short w, unsigned short h, void* b, unsigned long c, unsigned long d);
extern "C" void fn_8001D1B8(void* a, unsigned long m, unsigned long w, unsigned long h, void* c);
extern "C" void fn_8001D228(unsigned long flags, unsigned long mip, unsigned long* w, unsigned long* h,
                            void* a, void* b, void* c, float ratio);
extern "C" void fn_8001D454(void* a, void* b, unsigned short w, unsigned short h, unsigned long k);
extern "C" void fn_8001D954(void* a, void* b, unsigned short w, unsigned short h);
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

extern "C" char* fn_801A9660(char* pc) {
    long* dst = (long*)fn_8007E2EC();
    long v = fn_8007E2C0();
    void* buf = fn_801A8848();
    if (*(unsigned long*)(lbl_804B2768 + 0x24)) {
        *dst = *dst + fn_800D1DD4(lbl_804B2768, buf, v, *dst);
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

extern "C" void fn_801A9870(RND_Buf_* p, RND_Buf_* q) {
    unsigned long n = q->size;
    p->size = n;
    p->data = (char*)fn_800404E8(lbl_804A807C, p->data, n);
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

// NONMATCHING: 97.8% register choice only (the target keeps &lbl_8054FBE0 in r0); logic verified
extern "C" char* fn_801A9924(char* pc) {
    lbl_8054DE20 -= 4;
    lbl_8054DE24 -= 1;
    *(unsigned long**)lbl_8054DE1C[lbl_8054DE24] = &lbl_8054FBE0;
    *(long*)(lbl_8054DE18 + lbl_8054DE20) = 1;
    lbl_8054DE1C[lbl_8054DE24++] = lbl_8054DE18 + lbl_8054DE20;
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

// Decode helpers of fn_801A9B70 (inlined; their parameters reproduce the target's temporaries).
inline void RND_DecodeCmp(void* tex, unsigned long mode, unsigned long w, unsigned long h, char* b, char* a) {
    fn_8001D1B8(tex, mode, w, h, a);
    fn_8001D0DC(b, a, w, h);
}
inline void RND_DecodeCmpA(void* tex, unsigned long mode, unsigned long w, unsigned long h, char* a, char* b) {
    fn_8001D1B8(tex, mode, w, h, a);
    fn_8001D0DC(b, a, w, h);
}
inline void RND_Decode24(char* a, void* tex, unsigned long w, unsigned long h) {
    fn_8001C108(a, tex, w, h);
    GDK_images_Invert24YAndRB((unsigned char*)a, (unsigned char*)a, w, h);
}

// Texture upload core: encodes the texture for key as JPEG into *a (size *b), returns 0 or an error code
// (7 no work buffers, 1 unknown key / not loaded, 2 lock failed, 3 too large or size mismatch).
// NONMATCHING: 99.95% only the 2nd temporary of case 0xA lands in r23 (target r22); logic verified block by block
extern "C" long fn_801A9B70(unsigned long key, char** a, unsigned long* b, unsigned long flag, char** c) {
    unsigned short w;
    unsigned short h;
    K3D_texture* desc;
    unsigned long size;
    char* dst;
    unsigned long quality;
    char* src;
    unsigned long budget;
    if (!lbl_8054DFC4->pA || !lbl_8054DFC4->pB) return 7;
    desc = (K3D_texture*)LOA_pt_KeySearchRealAddress(key, 0);
    if (!desc || desc->u30 != 0) return 1;
    void* tex = K3D_->vf25(desc, 0, 0);
    if (!tex) return 2;
    {
        unsigned short dw = desc->w08;
        unsigned short dh = desc->h0A;
        w = dw < 0x20 ? 0x20 : dw;
        h = dh < 0x20 ? 0x20 : dh;
    }
    TexState_* g = lbl_8054DFC4;
    if (w > g->w08 || h > g->h0C) {
        K3D_->vf26(desc);
        return 3;
    }
    switch (desc->b10) {
    case 9:
        fn_8001D9E0(g->pA, tex, w, h);
        fn_8001D1B8(lbl_8054DFC4->pA, 0, w, h, lbl_8054DFC4->pB);
        fn_8001D0DC(lbl_8054DFC4->pA, lbl_8054DFC4->pB, w, h);
        src = lbl_8054DFC4->pA;
        break;
    case 0xa:
        RND_DecodeCmpA(tex, 1, w, h, g->pA, g->pB);
        src = lbl_8054DFC4->pB;
        break;
    case 0xb:
        RND_DecodeCmp(tex, 2, w, h, g->pB, g->pA);
        src = lbl_8054DFC4->pB;
        break;
    case 0x12:
        RND_Decode24(g->pA, tex, w, h);
        src = lbl_8054DFC4->pA;
        break;
    case 0x13: {
        unsigned char* d = (unsigned char*)g->pA;
        unsigned char* s = (unsigned char*)tex;
        for (unsigned long n = w * h; n != 0; n--) {
            d[0] = s[0];
            d[1] = s[0];
            d[2] = s[0];
            d += 3;
            s += 2;
        }
        src = lbl_8054DFC4->pA;
        GDK_images_Invert24YAndRB(d, d, w, h);   // engine passes the END of the buffer here
        break;
    }
    case 0x0:
        K3D_->TexConvertRGBATileToUntile(g->pA, tex, w, h);
        fn_8001D07C(lbl_8054DFC4->pB, lbl_8054DFC4->pA, w, h);
        src = lbl_8054DFC4->pB;
        break;
    default:
        K3D_->vf26(desc);
        return 0;
    }
    g = lbl_8054DFC4;
    dst = g->pA;
    if (src == dst) dst = g->pB;
    budget = g->f04;
    if (!flag) {
        if (!g->f10 && *b < budget) {
            budget = *b;
        } else if (g->f10 && *b != budget) {
            K3D_->vf26(desc);
            return 3;
        }
    }
    quality = g->f00;
    _jpegdata jp;
    do {
        memset(&jp, 0, 0x30);
        jp.w = w;
        jp.h = h;
        jp.data = (unsigned long)src;
        jp.dst0C = (unsigned long)dst;
        jp.q1C = quality;
        JpegWrite(&jp);
        size = jp.size2C;
        quality -= 5;
    } while ((long)size > (long)budget);
    if (flag) {
        if (lbl_8054DFC4->f10) size = lbl_8054DFC4->f04;
        *b = size;
        *a = !*a ? (char*)fn_800400DC(lbl_804A807C, size, *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24))
                 : (char*)fn_800404E8(lbl_804A807C, *a, size);
    }
    memcpy(*a, dst, jp.size2C);
    if (lbl_8054DFC4->f10) {
        memset(*a + jp.size2C, 0, lbl_8054DFC4->f04 - jp.size2C);
    }
    if (c) {
        *c = *a + (lbl_8054DFC4->f10 ? lbl_8054DFC4->f04 : jp.size2C);
    }
    K3D_->vf26(desc);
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

// Texture upload: JPEG A (+ optional JPEG B as alpha) into the K3D texture for key, rebuilding every mip level.
// NONMATCHING: 98.9% register coloring only (same instructions; params C/D and the loop locals get other
// callee-saved registers); logic verified block by block
extern "C" long fn_801AA2C8(char* A, char* B, unsigned long key, unsigned long C, unsigned long D) {
    char* tex;
    unsigned long mip;
    long e;
    unsigned char fmt;
    unsigned short flags = 0;
    unsigned long nmip;
    K3D_texture* desc;
    unsigned long off = 0;
    unsigned long w;
    unsigned long h;
    if (!lbl_8054DFC4->pA || !lbl_8054DFC4->pB) return 7;
    desc = (K3D_texture*)LOA_pt_KeySearchRealAddress(key, 0);
    if (!desc || desc->u30 != 0) return 1;
    if (!desc->u38) return 2;
    if (desc->w08 > lbl_8054DFC4->w08 || desc->h0A > lbl_8054DFC4->h0C) return 3;
    tex = (char*)K3D_->vf25(desc, 0, 0);
    if (!tex) return 1;
    w = desc->w08;
    h = desc->h0A;
    fmt = desc->b10;
    nmip = desc->u8_GetNumMipMapLevel() - desc->h24;
    e = fn_801AA150(A, w, h, fmt, lbl_8054DFC4->pA, C, D);
    if (e) {
        K3D_->vf26(desc);
        return e;
    }
    GDK_images_Convert24To32Bpp((unsigned char*)lbl_8054DFC4->pA, (unsigned char*)lbl_8054DFC4->pA, w, h);
    if (B) {
        e = fn_801AA150(B, w, h, fmt, lbl_8054DFC4->pB, C, D);
        if (e) {
            K3D_->vf26(desc);
            return e;
        }
        // alpha from the second image: A[4k+3] = B[3k]
        for (unsigned long j = 3, i = 0; j < w * h * 4; i += 3, j += 4) {
            ((unsigned char*)lbl_8054DFC4->pA)[j] = ((unsigned char*)lbl_8054DFC4->pB)[i];
        }
    }
    if (lbl_8054DFC0) {
        // clear the alpha of the border pixels (set once by fn_801AA91C)
        unsigned long i;
        char* p;
        char* q;
        lbl_8054DFC0 = 0;
        p = lbl_8054DFC4->pA + 3;
        q = p + w * (h - 1) * 4;
        for (i = 0; i < w; i++, p += 4, q += 4) {
            *p = 0;
            *q = 0;
        }
        p = lbl_8054DFC4->pA + 3;
        q = p + (w - 1) * 4;
        for (i = 0; i < h; i++) {
            *p = 0;
            p += w * 4;
            *q = 0;
            q += w * 4;
        }
    }
    if (nmip > 1) {
        unsigned long w0 = desc->flags00;
        flags = (unsigned short)(flags | ((w0 & 0x100) != 0));
        flags = (unsigned short)(flags | ((w0 & 0x200) ? 2 : 0));
        flags = (unsigned short)(flags | ((w0 & 0x400) ? 4 : 0));
        flags = (unsigned short)(flags | ((desc->b2C & 1) ? 0x10 : 0));
    }
    for (mip = desc->h24; mip < nmip; mip++) {
        TexState_* g = lbl_8054DFC4;
        char* out = tex + off;
        unsigned char* pA = (unsigned char*)g->pA;
        unsigned char* pB = (unsigned char*)g->pB;
        if (mip != 0) {
            fn_8001D228(flags, mip, &w, &h, pA, pA, desc->p28, (float)mip / (float)(nmip - 1));
        }
        switch (desc->b10) {
        case 9:
            fn_8001D158(pA, w, h, pB, 0, 1);
            fn_8001D954(out, pB, w, h);
            break;
        case 0xa:
            fn_8001D158(pA, w, h, out, 1, 1);
            break;
        case 0xb:
            fn_8001D158(pA, w, h, out, 2, 1);
            break;
        case 0x12: {
            unsigned char* d = pB;
            unsigned long n = w * h;
            while (n--) {
                *d = *pA;
                d++;
                pA += 4;
            }
            fn_8001D454(out, pB, w, h, 8);
            break;
        }
        case 0x13: {
            unsigned char* d = pB;
            unsigned long n = w * h;
            while (n--) {
                d[0] = pA[0];
                d[1] = B ? pA[3] : 0xFF;
                d += 2;
                pA += 4;
            }
            fn_8001D454(out, pB, w, h, 0x10);
            break;
        }
        case 0x11: {
            unsigned char* d = pB;
            unsigned long n = w * h;
            while (n--) {
                *d = B ? pA[3] : pA[0];
                d++;
                pA += 4;
            }
            fn_8001D454(out, pB, w, h, 8);
            break;
        }
        case 0x0:
            K3D_->TexConvertRGBAUntileToTile(lbl_8054DFC4->pB, pA, w, h);
            memcpy(out, lbl_8054DFC4->pB, w * h * 4);
            break;
        }
        off += desc->u32_GetMemNeededMipMapLevel(mip, 1);
    }
    K3D_->vf26(desc);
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
