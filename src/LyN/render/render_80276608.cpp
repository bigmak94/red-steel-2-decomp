// Render object set (0x80276608-0x802770A4, part of the render TU).
// Continues render_80275CAC.cpp. Object layout (see that file): +0x04 n4 (entry count), +0x08 16-byte entries
// (a6 = owner key, a10 = active flag), +0x0c handle array (u32, count u16 @0x10), +0x14 flags (byte at >>16 =
// "use local value"), +0x18 items (0x68 each), +0x1c slot selector nibbles (>>28, >>24, >>20, >>16, >>12, >>8),
// +0x20/+0x22/+0x24 u16 locals, +0x26..+0x2b u8 locals.
// Item (0x68): +0x00 count of 0x10 entries, +0x04 owner key, +0x08 entries E_j = item + 8 + j*0x10:
// E+0 key0, E+4 key1 (flags, 0x200 = dead), E+8 handle A, E+0xc handle B.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern char lbl_804A807C[0x480];          // TOO dynpool
extern void* lbl_8054E178;                // render root; its +0x8e0 pointer is the handle manager

extern "C" void* fn_8001CBD8(void* pool, unsigned long size);       // pool alloc
extern "C" void fn_800403C4(void* pool, void* p);                   // pool free
extern "C" void* fn_800400DC(void* pool, unsigned long size, unsigned long x);
extern "C" void* fn_800401B0(void* pool, unsigned long a, unsigned long b, long c);
extern "C" void* fn_80007368(void* pool);
extern "C" void* fn_8024420C(void* p);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80275408(void* self);
extern "C" void fn_80275414(void* self, long n);
extern "C" void fn_80275464(void* mgr, void* handle);               // release handle
extern "C" void fn_8027743C(void* mgr, void* handle);               // release handle
extern "C" void fn_802762D4(void* self);
extern "C" void* fn_80276398(void* self);
extern "C" void* fn_80276400(void* self);
extern "C" void* fn_80276468(void* self);
extern "C" void* fn_802764D0(void* self);
extern "C" void* fn_80276538(void* self);
extern "C" void* fn_802765A0(void* self);
extern "C" void* fn_80277390(void* mgr, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_80277294(void* mgr, void* p);
extern "C" void fn_802C38E0(void* a, void* b);
extern "C" void* fn_802774B4(void* p, unsigned long a, unsigned long b, unsigned long c, long d);
extern "C" void fn_802966F8(void* root, unsigned long pos);   // draw-sync wait; pos unused
extern "C" void fn_80276DE8(void* self, unsigned long idx, unsigned long bits);

struct RND_Ent16 { unsigned long a0; unsigned short a4; unsigned short a6; unsigned short a8; unsigned char a10; unsigned long a12; };

static inline void* RND_Mgr() { return *(void**)((char*)lbl_8054E178 + 0x8e0); }

// Slot getters: the u16 / u8 local when the flag byte is set, else the first word of the slot handle.
extern "C" unsigned long fn_80276608(void* self) {
    if (((FLD(unsigned long, self, 0x14) >> 16) & 0xff) != 0) return FLD(unsigned short, self, 0x22);
    return FLD(unsigned long, fn_80276400(self), 0x00);
}

extern "C" unsigned long fn_80276644(void* self) {
    if (((FLD(unsigned long, self, 0x14) >> 16) & 0xff) != 0) return FLD(unsigned short, self, 0x24);
    return FLD(unsigned long, fn_80276468(self), 0x00);
}

// Copies the slot-handle locals into the object when the entries are all active; sets the local-value flag.
extern "C" long fn_80276680(void* self) {
    long ok = 1;
    if (FLD(unsigned short, self, 0x10) == 0) return 0;
    if (FLD(unsigned long, self, 0x04) == 0) return 0;
    for (unsigned long j = 0; j < FLD(unsigned long, self, 0x04); j++) {
        if (((RND_Ent16*)FLD(void*, self, 0x08))[j].a10 == 0) { ok = 0; break; }
    }
    if (ok) {
        if (fn_80276398(self) != 0) {
            FLD(unsigned short, self, 0x20) = (unsigned short)FLD(unsigned long, fn_80276398(self), 0x00);
            FLD(unsigned char, self, 0x26) = (unsigned char)FLD(unsigned long, fn_80276398(self), 0x0c);
        }
        if (fn_80276400(self) != 0) {
            FLD(unsigned short, self, 0x22) = (unsigned short)FLD(unsigned long, fn_80276400(self), 0x00);
            FLD(unsigned char, self, 0x27) = (unsigned char)FLD(unsigned long, fn_80276400(self), 0x0c);
        }
        if (fn_80276468(self) != 0) {
            FLD(unsigned short, self, 0x24) = (unsigned short)FLD(unsigned long, fn_80276468(self), 0x00);
            FLD(unsigned char, self, 0x28) = (unsigned char)FLD(unsigned long, fn_80276468(self), 0x0c);
        }
        if (fn_802764D0(self) != 0) {
            FLD(unsigned char, self, 0x29) = (unsigned char)FLD(unsigned long, fn_802764D0(self), 0x0c);
        }
        if (fn_80276538(self) != 0) {
            FLD(unsigned char, self, 0x2a) = (unsigned char)FLD(unsigned long, fn_80276538(self), 0x0c);
        }
        if (fn_802765A0(self) != 0) {
            FLD(unsigned char, self, 0x2b) = (unsigned char)FLD(unsigned long, fn_802765A0(self), 0x0c);
        }
        unsigned long w = FLD(unsigned long, self, 0x14);
        {
            register unsigned long _w = w;
            register unsigned long _one = 1;
            asm { rlwimi _w, _one, 16, 8, 15 }
            w = _w;
        }
        FLD(unsigned long, self, 0x14) = w;
        fn_802762D4(self);
    }
    return ok;
}

// Stores handle B of slot idx (from an allocated handle manager call) and updates the slot selector.
extern "C" void fn_80276840(void* self, unsigned long idx, unsigned long a, unsigned long b, unsigned long c) {
    void* h = fn_80277390(RND_Mgr(), a, b, c);
    ((void**)FLD(void*, self, 0x0c))[idx] = h;
    fn_80276DE8(self, idx, c);
}

extern "C" void fn_802768A4(void* self, unsigned long idx, unsigned long a, unsigned long b, unsigned long c) {
    void* h = fn_8001CBD8(lbl_804A807C, 0x1c);
    if (h != 0) h = fn_802774B4(h, a, b, c, 0);
    ((void**)FLD(void*, self, 0x0c))[idx] = h;
    fn_80276DE8(self, idx, c);
}

extern "C" void fn_8027692C(void* self, unsigned long idx, const void* src, unsigned long c) {
    void* h = ((void**)FLD(void*, self, 0x0c))[idx];
    memcpy(FLD(void*, h, 0x14), src, FLD(unsigned long, h, 0x08) << 1);
    FLD(unsigned long, h, 0x00) = c;
}

// NONMATCHING: 92% register allocation (target keeps self in r24 and saves r24-r31); logic and calls follow the asm
extern "C" void fn_80276978(void* self) {
    if ((FLD(unsigned long, self, 0x14) >> 24) == 0) return;
    void* mgr = RND_Mgr();
    unsigned long i = 0;
    unsigned long ioff = 0;
    for (; i < FLD(unsigned long, self, 0x04); i++) {
        char* item = (char*)FLD(void*, self, 0x18) + ioff;
        unsigned long eoff = 0;
        for (unsigned long j = 0; j < FLD(unsigned long, item, 0x00); j++) {
            char* e = item + eoff;
            void* hA = FLD(void*, e, 0x10);
            if (hA != 0) {
                fn_80277294(mgr, FLD(void*, hA, 0x14));
                fn_802C38E0(FLD(void*, hA, 0x28), FLD(void*, hA, 0x14));
            }
            void* hB = FLD(void*, e, 0x14);
            if (hB != 0) {
                fn_80277294(mgr, FLD(void*, hB, 0x14));
                fn_802C38E0(FLD(void*, hB, 0x28), FLD(void*, hB, 0x14));
            }
            eoff += 0x10;
        }
        ioff += 0x68;
    }
}

// NONMATCHING: 99% register choice in the loop; logic follows the asm
// Finds the entry of item i with key0 == a and key1 == b; returns it or 0.
extern "C" void* fn_80276A54(void* self, unsigned long key0, unsigned long key1, unsigned long i) {
    char* item = (char*)FLD(void*, self, 0x18) + i * 0x68;
    if (FLD(unsigned long, item, 0x04) == 0) return 0;
    for (unsigned long j = 0; j < FLD(unsigned long, item, 0x00); j++) {
        char* e = item + 8 + j * 0x10;
        if (FLD(unsigned long, e, 0x00) == key0 && FLD(unsigned long, e, 0x04) == key1) return e;
    }
    return 0;
}

// First entry of item i whose key1 has none of the bits 0x0FFFF600 set; returns it or 0.
extern "C" void* fn_80276AB8(void* self, unsigned long i) {
    char* item = (char*)FLD(void*, self, 0x18) + i * 0x68;
    if (FLD(unsigned long, item, 0x04) == 0) return 0;
    for (unsigned long j = 0; j < FLD(unsigned long, item, 0x00); j++) {
        char* e = item + 8 + j * 0x10;
        if ((FLD(unsigned long, e, 0x04) & 0x0FFFF600) == 0) return e;
    }
    return 0;
}

// Appends an entry (key0, key1) to item i and returns it; the first entry also sets the owner key.
extern "C" void* fn_80276B1C(void* self, unsigned long key0, unsigned long key1, unsigned long i) {
    char* item = (char*)FLD(void*, self, 0x18) + i * 0x68;
    unsigned long n = FLD(unsigned long, item, 0x00);
    FLD(unsigned long, item, 0x00) = n + 1;
    char* e = item + 8 + n * 0x10;
    if (FLD(unsigned long, item, 0x00) == 1) {
        FLD(unsigned long, item, 0x04) = ((RND_Ent16*)FLD(void*, self, 0x08))[i].a6;
    }
    FLD(unsigned long, e, 0x00) = key0;
    FLD(unsigned long, e, 0x04) = key1;
    return e;
}

// Returns 1 when there are no entries or item i's owner key matches entry i's a6; else 0.
extern "C" long fn_80276B70(void* self, unsigned long i) {
    char* item = (char*)FLD(void*, self, 0x18) + i * 0x68;
    RND_Ent16* ent = ((RND_Ent16*)FLD(void*, self, 0x08)) + i;
    long r = 0;
    if (FLD(unsigned short, self, 0x10) == 0 || FLD(unsigned long, item, 0x04) == ent->a6) r = 1;
    return r;
}

// NONMATCHING: 90% register allocation (target holds three zero constants in r28-r30); logic follows the asm
extern "C" void fn_80276BB0(void* self, unsigned long i) {
    char* item = (char*)FLD(void*, self, 0x18) + i * 0x68;
    RND_Ent16* ent = ((RND_Ent16*)FLD(void*, self, 0x08)) + i;
    unsigned long eoff = 0;
    unsigned long z0 = 0;
    void* z1 = 0;
    void* z2 = 0;
    for (unsigned long j = 0; j < FLD(unsigned long, item, 0x00); j++) {
        char* e = item + eoff;
        FLD(unsigned long, e, 0x0c) = z0;
        fn_80275464(RND_Mgr(), FLD(void*, e, 0x10));
        FLD(void*, e, 0x10) = z1;
        fn_80275464(RND_Mgr(), FLD(void*, e, 0x14));
        FLD(void*, e, 0x14) = z2;
        eoff += 0x10;
    }
    FLD(unsigned long, item, 0x00) = 0;
    FLD(unsigned long, item, 0x04) = 0;
    ent->a10 = 0;
}

// NONMATCHING: 98% register choice in the compaction loop; logic follows the asm
// Removes the entries of item i whose key1 has bit 0x200 set (swap-with-last compaction).
extern "C" void fn_80276C58(void* self, unsigned long i) {
    char* item = (char*)FLD(void*, self, 0x18) + i * 0x68;
    long j = (long)FLD(unsigned long, item, 0x00) - 1;
    long off = j << 4;
    for (; j >= 0; j--, off -= 0x10) {
        char* e = item + off + 8;
        if (FLD(unsigned long, e, 0x04) & 0x200) {
            FLD(unsigned long, e, 0x04) = 0;
            fn_80275464(RND_Mgr(), FLD(void*, e, 0x08));
            FLD(void*, e, 0x08) = 0;
            fn_80275464(RND_Mgr(), FLD(void*, e, 0x0c));
            FLD(void*, e, 0x0c) = 0;
            FLD(unsigned long, item, 0x00) = FLD(unsigned long, item, 0x00) - 1;
            if ((unsigned long)j != FLD(unsigned long, item, 0x00)) {
                memcpy(e, item + 8 + FLD(unsigned long, item, 0x00) * 0x10, 0x10);
                memset(item + 8 + FLD(unsigned long, item, 0x00) * 0x10, 0, 0x10);
            }
        }
    }
    if (FLD(unsigned long, item, 0x00) == 0) FLD(unsigned long, item, 0x04) = 0;
}

extern "C" void fn_80276D50(void* self) {
    for (unsigned long i = 0; i < FLD(unsigned long, self, 0x04); i++) fn_80276BB0(self, i);
}

extern "C" void fn_80276D9C(void* self) {
    for (unsigned long i = 0; i < FLD(unsigned long, self, 0x04); i++) fn_80276C58(self, i);
}

// Sets the slot selector nibbles of +0x1c for each bit set in bits (0x01 whole word, 0x02 >>24, 0x04 >>20,
// 0x20 >>16, 0x08 >>12, 0x10 >>8).
// rlwimi w, idx, sh, mb, me: inserts the rotated index into the bit field of the slot selector word.
#define RND_SLOT_INS(w, idx, sh, mb, me) { register unsigned long _w = (w); register unsigned long _i = (idx); asm { rlwimi _w, _i, sh, mb, me } (w) = _w; }

extern "C" void fn_80276DE8(void* self, unsigned long idx, unsigned long bits) {
    if (bits & 0x01) {
        unsigned long w = idx;
        RND_SLOT_INS(w, idx, 28, 0, 3);
        FLD(unsigned long, self, 0x1c) = w;
    }
    if (bits & 0x02) {
        unsigned long w = FLD(unsigned long, self, 0x1c);
        RND_SLOT_INS(w, idx, 24, 4, 7);
        FLD(unsigned long, self, 0x1c) = w;
    }
    if (bits & 0x04) {
        unsigned long w = FLD(unsigned long, self, 0x1c);
        RND_SLOT_INS(w, idx, 20, 8, 11);
        FLD(unsigned long, self, 0x1c) = w;
    }
    if (bits & 0x20) {
        unsigned long w = FLD(unsigned long, self, 0x1c);
        RND_SLOT_INS(w, idx, 16, 12, 15);
        FLD(unsigned long, self, 0x1c) = w;
    }
    if (bits & 0x08) {
        unsigned long w = FLD(unsigned long, self, 0x1c);
        RND_SLOT_INS(w, idx, 12, 16, 19);
        FLD(unsigned long, self, 0x1c) = w;
    }
    if (bits & 0x10) {
        unsigned long w = FLD(unsigned long, self, 0x1c);
        RND_SLOT_INS(w, idx, 8, 20, 23);
        FLD(unsigned long, self, 0x1c) = w;
    }
}

extern "C" void fn_80276E7C(void) {}

extern "C" void* fn_80276E80(void* self) {
    fn_80275408(self);
    FLD(unsigned long, self, 0x14) = 0;
    FLD(unsigned long, self, 0x04) = 0;
    FLD(unsigned long, self, 0x08) = 0;
    FLD(unsigned long, self, 0x10) = 0;
    FLD(unsigned long, self, 0x0c) = 0;
    FLD(unsigned long, self, 0x18) = 0;
    FLD(unsigned long, self, 0x1c) = 0;
    return self;
}

// Frees the item table and the entry table (pool free) and calls the 0x80275414 teardown.
extern "C" void* fn_80276ED0(void* self, long flag) {
    if (self != 0) {
        if (FLD(void*, self, 0x04) != 0) fn_800403C4(lbl_804A807C, FLD(void*, self, 0x04));
        FLD(unsigned long, self, 0x04) = 0;
        fn_80275414(self, 0);
        if ((short)flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void fn_80276F50(void* self) {
    FLD(void*, self, 0x04) = fn_800401B0(lbl_804A807C, 0x100000, 0x20, 2);
}

extern "C" void fn_80276F94(void* self) {
    fn_800403C4(lbl_804A807C, FLD(void*, self, 0x04));
    FLD(unsigned long, self, 0x04) = 0;
}

extern "C" void fn_80276FD4(void) {
    void* q = fn_80007368(lbl_804A807C);
    void* p = fn_800400DC(lbl_804A807C, 0x34, FLD(unsigned long, q, 0x24));
    if (p != 0) p = fn_8024420C(p);
    FLD(unsigned long, p, 0x1c) = 0x80000000;
    FLD(unsigned long, p, 0x20) = 0;
}

// Frees a block from the pool (tail call). The first argument is not used by the body.
extern "C" void fn_80277034(void* unused, void* p) {
    fn_800403C4(lbl_804A807C, p);
}

// Waits for the GPU (draw-sync token wait fn_802966F8) before the vertex ring buffer is overwritten, then
// records the current write offset (+0x0c) as the last synced offset (+0x14) and bumps the frame counter (+0x00).
// The position argument is ignored by the callee; the compares on +0x08 (end) / +0x14 (last) have no effect
// (their branch collapses), but they must be written to reproduce the code.
extern "C" void fn_80277040(void* self, unsigned long flag) {
    unsigned long pos = flag;
    if (!flag) {
        pos = FLD(unsigned long, self, 0x0c);
        if (pos <= FLD(unsigned long, self, 0x08)) {
            if (pos > FLD(unsigned long, self, 0x14)) pos = FLD(unsigned long, self, 0x0c);
        }
    }
    fn_802966F8(lbl_8054E178, pos);
    FLD(unsigned long, self, 0x14) = FLD(unsigned long, self, 0x0c);
    FLD(unsigned long, self, 0x00) = FLD(unsigned long, self, 0x00) + 1;
}
