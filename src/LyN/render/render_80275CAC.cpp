// Render object set (0x80275CAC-0x80276608, part of the render TU).
// A 0x2c-byte object from the TOO dynpool (lbl_804A807C) with vtable lbl_80470C20 (slot 3 = init(n)).
// Layout (verified from the asm):
//   +0x00 vtable   +0x04 n4 (count of 0x10 entries and of 0x68 items)   +0x08 p8 (16-byte entries)
//   +0x0c p12 (u32 handle array, count u16 @0x10)   +0x14 flags (byte0 set by init; byte1 = "use local value")
//   +0x18 p18 (0x68-byte items)   +0x1c slot selector: nibbles at >>28, >>24, >>20, >>16, >>12, >>8
//   +0x20 u16, +0x22 u16, +0x24 u16, +0x26..+0x2b six local bytes (one per slot accessor)
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

typedef void (*RNDInitFn)(void*, unsigned long);

extern char lbl_804A807C[0x480];          // TOO dynpool
extern char lbl_80470C20[0x100];          // vtable of the render object set
extern void* lbl_8054E178;                // render root; its +0x8e0 pointer is the handle manager

extern "C" void* fn_8001CBD8(void* pool, unsigned long size);     // pool alloc
extern "C" void fn_800403C4(void* pool, void* p);                 // pool free
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void* fn_802A5A20(unsigned long size);                 // general alloc
extern "C" void fn_802AB9F8(void* d, void* s, unsigned long n);   // move bytes
extern "C" void fn_80275464(void* mgr, void* handle);             // release handle
extern "C" void fn_8027743C(void* mgr, void* handle);             // release handle
extern "C" void* fn_80277574(void* item);                         // clone item

struct RND_Ent16 { unsigned long a0; unsigned short a4; unsigned short a6; unsigned short a8; unsigned char a10; unsigned long a12; };

static inline void* RND_Mgr() { return *(void**)((char*)lbl_8054E178 + 0x8e0); }

extern "C" void fn_80276230(RND_Ent16* d, const RND_Ent16* s);
extern "C" void fn_80276278(void* self, long n);
extern "C" void* fn_80276398(void* self);
extern "C" void* fn_80276400(void* self);
extern "C" void* fn_80276468(void* self);
extern "C" void* fn_802764D0(void* self);
extern "C" void* fn_80276538(void* self);
extern "C" void* fn_802765A0(void* self);
// NONMATCHING: 92% register choice for the flag word and the -1 store
extern "C" void fn_80275F3C(void* self, unsigned long n);
// NONMATCHING: 99% loop-counter register swap
extern "C" void fn_802762D4(void* self);

extern "C" void* fn_80275CC8(void* p, long flag) {
    if (p && (short)flag > 0) fn_800403C4(lbl_804A807C, p);
    return p;
}

extern "C" void fn_80275CAC(void* self, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
    FLD(unsigned long, self, 0x00) = 0;
    FLD(unsigned long, self, 0x08) = a;
    FLD(unsigned long, self, 0x0c) = b;
    FLD(unsigned long, self, 0x10) = c;
    FLD(unsigned long, self, 0x04) = d;
}

// NONMATCHING: 88% register choice for the zero/vtable constants; flag word masked with clrlwi instead of two rlwimi
extern "C" void* fn_80275D18(void* self, long n, long m, unsigned short c) {
    unsigned long w = FLD(unsigned long, self, 0x14) & 0x0000FFFF;
    FLD(unsigned long, self, 0x18) = 0;
    FLD(void*, self, 0x00) = lbl_80470C20;
    FLD(unsigned long, self, 0x14) = w;
    FLD(unsigned short, self, 0x20) = 0;
    FLD(unsigned short, self, 0x22) = 0;
    FLD(unsigned short, self, 0x24) = 0;
    FLD(unsigned char, self, 0x26) = 0;
    FLD(unsigned char, self, 0x27) = 0;
    FLD(unsigned char, self, 0x28) = 0;
    FLD(unsigned char, self, 0x29) = 0;
    FLD(unsigned char, self, 0x2a) = 0;
    FLD(unsigned char, self, 0x2b) = 0;
    FLD(unsigned short, self, 0x10) = 0;
    FLD(unsigned long, self, 0x0c) = 0;
    FLD(unsigned long, self, 0x08) = 0;
    FLD(unsigned long, self, 0x04) = 0;
    if (n != 0) ((RNDInitFn*)(*(void* volatile*)self))[3](self, (unsigned long)n);
    if (m != 0) fn_80276278(self, m);
    FLD(unsigned short, self, 0x12) = c;
    return self;
}

// NONMATCHING: 99% one extra instruction in the this==0 path (register choice only)
extern "C" void* fn_80275DD8(void* self, long flag) {
    if (self) {
        FLD(void*, self, 0x00) = lbl_80470C20;
        if (FLD(void*, self, 0x18) != 0) {
            for (unsigned long i = 0; i < FLD(unsigned long, self, 0x04); i++) {
                char* elem = (char*)FLD(void*, self, 0x18) + i * 0x68;
                for (unsigned long j = 0; j < *(unsigned long*)elem; j++) {
                    char* e = elem + j * 0x10;
                    if (FLD(void*, e, 0x14) != 0) {
                        fn_80275464(RND_Mgr(), FLD(void*, e, 0x14));
                        FLD(unsigned long, e, 0x14) = 0;
                    }
                    if (FLD(void*, e, 0x10) != 0) {
                        fn_80275464(RND_Mgr(), FLD(void*, e, 0x10));
                        FLD(unsigned long, e, 0x10) = 0;
                    }
                }
                *(unsigned long*)elem = 0;
                FLD(unsigned long, elem, 0x04) = 0;
            }
            fn_800403C4(lbl_804A807C, FLD(void*, self, 0x18));
        }
        fn_802762D4(self);
        for (unsigned long j = 0; j < FLD(unsigned long, self, 0x04); j++) {
            char* e = (char*)FLD(void*, self, 0x08) + j * 0x10;
            if (FLD(unsigned short, e, 0x08) != 0) fn_800403C4(lbl_804A807C, FLD(void*, e, 0x0c));
        }
        fn_800403C4(lbl_804A807C, FLD(void*, self, 0x08));
        if ((short)flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void fn_80275F3C(void* self, unsigned long n) {
    FLD(unsigned long, self, 0x04) = n;
    FLD(void*, self, 0x08) = fn_8001CBD8(lbl_804A807C, n << 4);
    memset_generic(FLD(void*, self, 0x08), 0, FLD(unsigned long, self, 0x04) << 4);
    void* items = fn_8001CBD8(lbl_804A807C, n * 0x68);
    FLD(void*, self, 0x18) = items;
    memset_generic(items, 0, n * 0x68);
    unsigned long w = FLD(unsigned long, self, 0x14);
    w = (w & 0x00FFFFFF) | 0x01000000;
    FLD(unsigned long, self, 0x14) = w;
    FLD(long, self, 0x1c) = -1;
}

extern "C" void fn_80275FC8(void* self, unsigned long n) {
    unsigned long count = FLD(unsigned long, self, 0x04);
    if (count != 0) {
        long rest = (long)(count - n) - 1;
        if (rest > 0) {
            char* base = (char*)FLD(void*, self, 0x0c) + n * 4;
            fn_802AB9F8(base, base + 4, (unsigned long)rest << 4);
        }
        FLD(unsigned long, self, 0x04) = FLD(unsigned long, self, 0x04) - 1;
    }
}

// NONMATCHING: 98.9% register choice in the copy loops; logic follows the asm
extern "C" void* fn_80276030(void* src) {
    void* p = fn_8001CBD8(lbl_804A807C, 0x2c);
    if (p) {
        FLD(void*, p, 0x00) = lbl_80470C20;
        FLD(unsigned long, p, 0x04) = FLD(unsigned long, src, 0x04);
        FLD(unsigned long, p, 0x08) = FLD(unsigned long, src, 0x08);
        FLD(unsigned long, p, 0x0c) = FLD(unsigned long, src, 0x0c);
        FLD(unsigned short, p, 0x10) = FLD(unsigned short, src, 0x10);
        FLD(unsigned short, p, 0x12) = FLD(unsigned short, src, 0x12);
        FLD(unsigned long, p, 0x14) = FLD(unsigned long, src, 0x14);
        FLD(unsigned long, p, 0x18) = FLD(unsigned long, src, 0x18);
        FLD(unsigned long, p, 0x1c) = FLD(unsigned long, src, 0x1c);
        FLD(unsigned short, p, 0x20) = FLD(unsigned short, src, 0x20);
        FLD(unsigned short, p, 0x22) = FLD(unsigned short, src, 0x22);
        FLD(unsigned short, p, 0x24) = FLD(unsigned short, src, 0x24);
        FLD(unsigned char, p, 0x26) = FLD(unsigned char, src, 0x26);
        FLD(unsigned char, p, 0x27) = FLD(unsigned char, src, 0x27);
        FLD(unsigned char, p, 0x28) = FLD(unsigned char, src, 0x28);
        FLD(unsigned char, p, 0x29) = FLD(unsigned char, src, 0x29);
        FLD(unsigned char, p, 0x2a) = FLD(unsigned char, src, 0x2a);
        FLD(unsigned char, p, 0x2b) = FLD(unsigned char, src, 0x2b);
    }
    FLD(unsigned long, p, 0x0c) = 0;
    FLD(unsigned short, p, 0x10) = 0;
    FLD(unsigned long, p, 0x18) = 0;
    FLD(unsigned long, p, 0x08) = 0;
    FLD(unsigned long, p, 0x04) = 0;
    ((RNDInitFn*)(*(void**)p))[3](p, FLD(unsigned long, src, 0x04));
    fn_80276278(p, FLD(unsigned short, src, 0x10));
    FLD(unsigned long, p, 0x1c) = FLD(unsigned long, src, 0x1c);
    for (unsigned long i = 0; i < FLD(unsigned long, src, 0x04); i++) {
        memcpy((char*)FLD(void*, p, 0x18) + i * 0x68 + 8, (char*)FLD(void*, p, 0x18) + i * 0x68 + 8, 0x60);
    }
    FLD(void*, p, 0x08) = fn_802A5A20(FLD(unsigned long, p, 0x04) << 4);
    for (unsigned long i = 0; i < FLD(unsigned long, src, 0x04); i++) {
        RND_Ent16* d = (RND_Ent16*)FLD(void*, p, 0x08) + i;
        RND_Ent16* s = (RND_Ent16*)FLD(void*, src, 0x08) + i;
        fn_80276230(d, s);
        unsigned long bytes = (unsigned long)s->a8 << 2;
        d->a12 = (unsigned long)fn_8001CBD8(lbl_804A807C, bytes);
        memcpy((void*)d->a12, (void*)s->a12, bytes);
    }
    for (unsigned long j = 0; j < FLD(unsigned short, src, 0x10); j++) {
        void* item = ((void**)FLD(void*, src, 0x0c))[j];
        ((void**)FLD(void*, p, 0x0c))[j] = fn_80277574(item);
    }
    return p;
}

extern "C" void fn_80276230(RND_Ent16* d, const RND_Ent16* s) {
    unsigned long a0 = s->a0;
    d->a0 = a0;
    d->a4 = s->a4;
    d->a6 = s->a6;
    d->a8 = s->a8;
    d->a10 = s->a10;
    d->a12 = s->a12;
}

extern "C" void fn_80276264(void* self, unsigned long idx, const RND_Ent16* src) {
    return fn_80276230((RND_Ent16*)FLD(void*, self, 0x08) + idx, src);
}

extern "C" void fn_80276278(void* self, long n) {
    if (n != 0) {
        FLD(unsigned short, self, 0x10) = (unsigned short)n;
        unsigned long bytes = (unsigned long)n << 2;
        FLD(void*, self, 0x0c) = fn_8001CBD8(lbl_804A807C, bytes);
        memset_generic(FLD(void*, self, 0x0c), 0, bytes);
    }
}

extern "C" void fn_802762D4(void* self) {
    unsigned long i = 0;
    unsigned long off = 0;
    for (; i < FLD(unsigned short, self, 0x10); i++) {
        void* h = *(void**)((char*)FLD(void*, self, 0x0c) + off);
        if (h != 0) fn_8027743C(RND_Mgr(), h);
        off += 4;
    }
    if (FLD(void*, self, 0x0c) != 0) fn_800403C4(lbl_804A807C, FLD(void*, self, 0x0c));
    FLD(unsigned long, self, 0x0c) = 0;
    FLD(unsigned short, self, 0x10) = 0;
}

// Slot accessors: returns the handle at slot nibble of +0x1c, or 0 when the slot is out of range.
extern "C" unsigned long fn_8027635C(void* self) {
    if (((FLD(unsigned long, self, 0x14) >> 16) & 0xff) != 0) return FLD(unsigned char, self, 0x26);
    return FLD(unsigned long, fn_80276398(self), 0x0c);
}

extern "C" void* fn_80276398(void* self) {
    unsigned long nib = FLD(unsigned long, self, 0x1c) >> 28;
    if (nib < FLD(unsigned short, self, 0x10)) return ((void**)FLD(void*, self, 0x0c))[nib];
    return 0;
}

extern "C" unsigned long fn_802763C4(void* self) {
    if (((FLD(unsigned long, self, 0x14) >> 16) & 0xff) != 0) return FLD(unsigned char, self, 0x27);
    return FLD(unsigned long, fn_80276400(self), 0x0c);
}

extern "C" void* fn_80276400(void* self) {
    unsigned long nib = (FLD(unsigned long, self, 0x1c) >> 16) & 0xf;
    if (nib < FLD(unsigned short, self, 0x10)) return ((void**)FLD(void*, self, 0x0c))[nib];
    return 0;
}

extern "C" unsigned long fn_8027642C(void* self) {
    if (((FLD(unsigned long, self, 0x14) >> 16) & 0xff) != 0) return FLD(unsigned char, self, 0x28);
    return FLD(unsigned long, fn_80276468(self), 0x0c);
}

extern "C" void* fn_80276468(void* self) {
    unsigned long nib = (FLD(unsigned long, self, 0x1c) >> 12) & 0xf;
    if (nib < FLD(unsigned short, self, 0x10)) return ((void**)FLD(void*, self, 0x0c))[nib];
    return 0;
}

extern "C" unsigned long fn_80276494(void* self) {
    if (((FLD(unsigned long, self, 0x14) >> 16) & 0xff) != 0) return FLD(unsigned char, self, 0x29);
    return FLD(unsigned long, fn_802764D0(self), 0x0c);
}

extern "C" void* fn_802764D0(void* self) {
    unsigned long nib = (FLD(unsigned long, self, 0x1c) >> 8) & 0xf;
    if (nib < FLD(unsigned short, self, 0x10)) return ((void**)FLD(void*, self, 0x0c))[nib];
    return 0;
}

extern "C" unsigned long fn_802764FC(void* self) {
    if (((FLD(unsigned long, self, 0x14) >> 16) & 0xff) != 0) return FLD(unsigned char, self, 0x2a);
    return FLD(unsigned long, fn_80276538(self), 0x0c);
}

extern "C" void* fn_80276538(void* self) {
    unsigned long nib = (FLD(unsigned long, self, 0x1c) >> 24) & 0xf;
    if (nib < FLD(unsigned short, self, 0x10)) return ((void**)FLD(void*, self, 0x0c))[nib];
    return 0;
}

extern "C" unsigned long fn_80276564(void* self) {
    if (((FLD(unsigned long, self, 0x14) >> 16) & 0xff) != 0) return FLD(unsigned char, self, 0x2b);
    return FLD(unsigned long, fn_802765A0(self), 0x0c);
}

extern "C" void* fn_802765A0(void* self) {
    unsigned long nib = (FLD(unsigned long, self, 0x1c) >> 20) & 0xf;
    if (nib < FLD(unsigned short, self, 0x10)) return ((void**)FLD(void*, self, 0x0c))[nib];
    return 0;
}

extern "C" unsigned long fn_802765CC(void* self) {
    if (((FLD(unsigned long, self, 0x14) >> 16) & 0xff) != 0) return FLD(unsigned short, self, 0x20);
    return FLD(unsigned long, fn_80276398(self), 0x00);
}
