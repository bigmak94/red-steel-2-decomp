// LOA file layer engine functions, 0x800683C4-0x8006A8B8: the big constructor of the 0x2420-byte loader
// object (memset to -1, the 16 + 4 record tables, the 0x1000 / 0xDE0 / 0xDE default buffers), the deleting
// dtors and small ctors of the record / heap-table helpers, the table init and free (fn_8006A40C / fn_8006A5A8),
// the sub-object init fn_8006A234 (render state), the pointer-stack helpers and the static init of the file layer.
#include "LyN/lyn.h"

extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void fn_800403C4(char* heap, void* p);
extern char lbl_804A807C[0x10];          // engine heap (fn_800400DC / fn_800403C4)
extern char lbl_80449C00[0x10];          // vtable of the preloader variant built by fn_8006A188
extern unsigned long lbl_804AAEB4[6];    // static records of the file layer (sinit fn_8006A83C)
extern unsigned long lbl_804AAECC[3];
extern char lbl_804AAEA8[0x0C];
extern "C" void fn_800679C0(void* self, unsigned long* init);
extern "C" void* fn_80067AE8(void* self, long flags);
extern "C" void fn_8006A8B8(void* p);
extern "C" void* fn_800400DC(char* heap, unsigned long size, unsigned long align);
extern "C" void* fn_802CC540(long id);
extern "C" void fn_8006A110(unsigned char* d, const unsigned char* s);
extern "C" void* fn_800404E8(char* heap, void* p, unsigned long size);   // realloc
extern "C" void __register_global_object(void* obj, void (*dtor)(void*), void* handle);
extern "C" void fn_8006A04C(unsigned long* r);                  // record init: two words
extern "C" void fn_8006A098(unsigned char* r, long a, long b);  // record init: flags word + 8 bytes
extern "C" void fn_8006A0D4(void* r);                           // record init: 8 bytes + float + word

// offsets into the 0x2420-byte object of fn_800683C4
#define W32(o) (*(unsigned long*)((char*)self + (o)))
#define B8(o)  (*(unsigned char*)((char*)self + (o)))
#define H16(o) (*(unsigned short*)((char*)self + (o)))
#define F32(o) (*(float*)((char*)self + (o)))

// 0x10-byte table record filled by fn_8006A0D4 and copied field by field
struct LOA_TabRec {
    unsigned char b[8];
    float f;
    unsigned long w;
};

// 0x100-byte block of the object, copied as words
struct LOA_Blk256 { unsigned long w[64]; };

// reference-counted object: the count at +0x10, a deleting virtual dtor at slot 8 (v0)
struct LOA_RefObj {
    virtual void v0(long deleting);
    char pad_04[0x0C];
    long refs;                           // +0x10
};

// Flags byte of the loader object: three bit fields (first field = MSB)
struct LOA_FlagByte { unsigned char f80:1; unsigned char f40:1; unsigned char f20:1; unsigned char rest:5; };

// Constructor of the loader object: default state, the two record tables, the flag table and the
// 0x1000 / 0x100 / 0xDE0 / 0xDE buffers, each copied from a zeroed stack buffer.
// NONMATCHING: 71% stack frame layout and register allocation of the stack buffers; the record and table stores match the asm
extern "C" void fn_800683C4(char* self) {
    unsigned long r10[2];
    LOA_TabRec r18;
    LOA_TabRec r28;
    unsigned char r38[12];
    unsigned long s50, s54, s58;
    unsigned char a5C[0xDE];
    unsigned char a140[0xDE0];
    struct { unsigned long s20, s24, s28; unsigned char a2C[0x100]; } f20;
    unsigned char a1030[0x1000];
    unsigned long* p;
    unsigned long i;

    memset_generic(self, -1, 0x2420);
    W32(0x28C) = 0;
    ((LOA_FlagByte*)self)->f40 = 0;
    W32(0x288) = 0;
    ((LOA_FlagByte*)self)->f20 = 0;
    W32(0x3F4) = 0;
    W32(0x3F8) = 0;
    ((LOA_FlagByte*)self)->f80 = 0;

    fn_8006A04C(r10);
    W32(0x74) = r10[0];
    W32(0x78) = r10[1];

    fn_8006A098(r38, 0, 0);
    W32(0x7C) = *(unsigned long*)&r38[0];
    B8(0x80) = r38[4];
    B8(0x81) = r38[5];
    B8(0x82) = r38[6];
    B8(0x83) = r38[7];
    B8(0x84) = r38[8];
    B8(0x85) = r38[9];
    B8(0x86) = r38[10];
    B8(0x87) = r38[11];

    for (i = 0; i < 16; i++) {
        W32(0x2E0 + 4 * i) = 0;
        W32(0x290 + 4 * i) = 0;
        fn_8006A0D4(&r28);
        {
            unsigned char* d = (unsigned char*)self + 0x88 + 16 * i;
            d[0] = r28.b[0]; d[1] = r28.b[1]; d[2] = r28.b[2]; d[3] = r28.b[3];
            d[4] = r28.b[4]; d[5] = r28.b[5]; d[6] = r28.b[6]; d[7] = r28.b[7];
            *(float*)(d + 8) = r28.f;
            *(unsigned long*)(d + 12) = r28.w;
        }
    }

    for (i = 0; i < 4; i++) {
        W32(0x320 + 4 * i) = 0;
        W32(0x2D0 + 4 * i) = 0;
        fn_8006A0D4(&r18);
        {
            unsigned char* d = (unsigned char*)self + 0x188 + 16 * i;
            d[0] = r18.b[0]; d[1] = r18.b[1]; d[2] = r18.b[2]; d[3] = r18.b[3];
            d[4] = r18.b[4]; d[5] = r18.b[5]; d[6] = r18.b[6]; d[7] = r18.b[7];
            *(float*)(d + 8) = r18.f;
            *(unsigned long*)(d + 12) = r18.w;
        }
    }

    W32(0x330) = 0; W32(0x370) = 0; W32(0x3B0) = 0;
    W32(0x334) = 0; W32(0x374) = 0; W32(0x3B4) = 0;
    W32(0x338) = 0; W32(0x378) = 0; W32(0x3B8) = 0;
    W32(0x33C) = 0; W32(0x37C) = 0; W32(0x3BC) = 0;
    W32(0x340) = 0; W32(0x380) = 0; W32(0x3C0) = 0;
    W32(0x344) = 0; W32(0x384) = 0; W32(0x3C4) = 0;
    W32(0x348) = 0; W32(0x388) = 0; W32(0x3C8) = 0;
    W32(0x34C) = 0; W32(0x38C) = 0; W32(0x3CC) = 0;
    W32(0x350) = 0; W32(0x390) = 0; W32(0x3D0) = 0;
    W32(0x354) = 0; W32(0x394) = 0; W32(0x3D4) = 0;
    W32(0x358) = 0; W32(0x398) = 0; W32(0x3D8) = 0;
    W32(0x35C) = 0; W32(0x39C) = 0; W32(0x3DC) = 0;
    W32(0x360) = 0; W32(0x3A0) = 0; W32(0x3E0) = 0;
    W32(0x364) = 0; W32(0x3A4) = 0; W32(0x3E4) = 0;
    W32(0x368) = 0; W32(0x3A8) = 0; W32(0x3E8) = 0;
    W32(0x36C) = 0; W32(0x3AC) = 0; W32(0x3EC) = 0;
    W32(0x3F0) = 0;
    W32(0x40C) = 0;
    W32(0x414) = 0;
    W32(0x41C) = 0;
    W32(0x424) = 0;
    W32(0x404) = 0;
    f20.s20 = 0x100;
    f20.s24 = 0;
    f20.s28 = 0;
    memset_generic(a1030, 0, 0x1000);
    memset_generic(f20.a2C, 0, 0x100);
    W32(0x430) = f20.s20;
    W32(0x434) = f20.s24;
    W32(0x438) = f20.s28;
    p = &f20.s28;
    {
        unsigned long* d = (unsigned long*)(self + 0x438);
        for (i = 0; i < 0x20; i++) {
            d[1] = p[1];
            d[2] = p[2];
            d += 2;
            p += 2;
        }
    }
    p = (unsigned long*)(a1030 - 4);
    {
        unsigned long* d = (unsigned long*)(self + 0x53C);
        for (i = 0; i < 0x200; i++) {
            d[1] = p[1];
            d[2] = p[2];
            d += 2;
            p += 2;
        }
    }

    s50 = 0xDE;
    s54 = 0;
    s58 = 0;
    memset_generic(a140, 0, 0xDE0);
    memset_generic(a5C, 0, 0xDE);
    W32(0x1540) = s50;
    W32(0x1544) = s54;
    W32(0x1548) = s58;
    {
        unsigned long* d = (unsigned long*)(self + 0x1548);
        p = (unsigned long*)(a5C - 4);
        for (i = 0; i < 0x1B; i++) {
            d[1] = p[1];
            d[2] = p[2];
            d += 2;
            p += 2;
        }
        d[1] = p[1];
        *(unsigned short*)(d + 2) = *(unsigned short*)((unsigned char*)p + 8);
    }
    {
        unsigned long* d = (unsigned long*)(self + 0x162C);
        p = (unsigned long*)(a140 - 4);
        for (i = 0; i < 0x1BC; i++) {
            d[1] = p[1];
            d[2] = p[2];
            d += 2;
            p += 2;
        }
    }

    W32(0x2414) = 0;
    W32(0x3FC) = 0;
    W32(0x2410) = 0;
    H16(0x2414) = 0x1000;
    H16(0x2416) = 0x1000;
}

// Release one reference; the last one deletes the object through its virtual dtor.
extern "C" void fn_800687E0(LOA_RefObj* p) {
    p->refs = p->refs - 1;
    if (p->refs != 0) return;
    if (p == 0) return;
    p->v0(1);
}

// Constructor of a container with three 64-slot tables (12-, 16- and 20-byte entries) and their headers.
// Table header layout: buffer, capacity, count, shift (6), mask (63).
// NONMATCHING: 25% the 8-entry unrolled fill loops of the three tables and the frame layout differ; the logic follows the asm
extern "C" void fn_80068814(char* self) {
    unsigned long rec8[2];
    unsigned char rec20[16];
    unsigned long n;
    unsigned long i;
    unsigned long w;
    unsigned long k;
    unsigned long j;
    unsigned long m;
    char* buf;
    unsigned char bytes[12];

    fn_8006A04C((unsigned long*)self);
    W32(0x8) = 0;
    W32(0xC) = 0;
    W32(0x10) = 0;
    W32(0x14) = 0;
    W32(0x18) = 0;
    W32(0x1C) = 0;

    // record of table B at +0x20, its header zeroed
    fn_8006A098((unsigned char*)(self + 0x20), 0, 0);
    W32(0x2C) = 0;
    W32(0x30) = 0;
    W32(0x34) = 0;
    W32(0x38) = 0;
    W32(0x3C) = 0;
    W32(0x40) = 0;

    // record of table C at +0x44, its header zeroed
    fn_8006A0D4(self + 0x44);
    W32(0x54) = 0;
    W32(0x58) = 0;
    W32(0x5C) = 0;
    W32(0x60) = 0;
    W32(0x64) = 0;
    W32(0x68) = 0;

    // table A: 64 entries of 12 bytes, key word at +4 = header word 0, value word at +8 = header word 4
    fn_8006A04C(rec8);
    memset_generic(rec8, 0, 8);
    w = rec8[0] | 1;
    rec8[0] = w;
    W32(0x0) = w;
    W32(0x4) = rec8[1];
    W32(0x18) = 6;
    n = 1 << 6;
    W32(0x1C) = n - 1;
    if (n > W32(0x10) && n != W32(0x10)) {
        if (W32(0xC) > n) {
            W32(0xC) = n;
        }
        buf = (char*)fn_800404E8(lbl_804A807C, (void*)W32(0x8), n * 0xC);
        if (n == 0 || buf != 0) {
            W32(0x8) = (unsigned long)buf;
            W32(0x10) = n;
        }
    }
    W32(0xC) = n;
    i = 0;
    if (n > 8) {
        unsigned long cnt = (n - 8 + 7) >> 3;
        unsigned long off = 0;
        for (k = 0; k < cnt; k++) {
            for (j = 0; j < 8; j++) {
                char* e = (char*)W32(0x8) + off + j * 0xC;
                *(unsigned long*)(e + 4) = W32(0x0);
                *(unsigned long*)(e + 8) = W32(0x4);
            }
            i += 8;
            off += 0x60;
        }
    }
    for (; i < n; i++) {
        char* e = (char*)W32(0x8) + i * 0xC;
        *(unsigned long*)(e + 4) = W32(0x0);
        *(unsigned long*)(e + 8) = W32(0x4);
    }
    W32(0x14) = 0;

    // table B: 64 entries of 16 bytes, word at +4 = record word at +0x20, bytes at +8..+0xF = record bytes +0x24..+0x2B
    fn_8006A098(bytes, 0, 0);
    memset_generic(bytes, 0, 0xC);
    w = *(unsigned long*)bytes | 0x100000;
    *(unsigned long*)bytes = w;
    W32(0x20) = w;
    for (i = 0; i < 8; i++) {
        B8(0x24 + i) = bytes[4 + i];
    }
    W32(0x3C) = 6;
    n = 1 << 6;
    W32(0x40) = n - 1;
    if (n > W32(0x34) && n != W32(0x34)) {
        if (W32(0x30) > n) {
            W32(0x30) = n;
        }
        buf = (char*)fn_800404E8(lbl_804A807C, (void*)W32(0x2C), n * 0x10);
        if (n == 0 || buf != 0) {
            W32(0x2C) = (unsigned long)buf;
            W32(0x34) = n;
        }
    }
    W32(0x30) = n;
    i = 0;
    if (n > 8) {
        unsigned long cnt = (n - 8 + 7) >> 3;
        unsigned long off = 0;
        for (k = 0; k < cnt; k++) {
            for (j = 0; j < 8; j++) {
                char* e = (char*)W32(0x2C) + off + j * 0x10;
                *(unsigned long*)(e + 4) = W32(0x20);
                for (m = 0; m < 8; m++) {
                    e[8 + m] = B8(0x24 + m);
                }
            }
            i += 8;
            off += 0x80;
        }
    }
    for (; i < n; i++) {
        char* e = (char*)W32(0x2C) + i * 0x10;
        *(unsigned long*)(e + 4) = W32(0x20);
        for (m = 0; m < 8; m++) {
            e[8 + m] = B8(0x24 + m);
        }
    }
    W32(0x38) = 0;

    // table C: 64 entries of 20 bytes; the record at +0x44 is bytes {0,0,0,0,0,0,0,1}, float 0, word 0
    memset_generic(rec20, 0, 0x10);
    rec20[7] = 1;
    for (i = 0; i < 8; i++) {
        B8(0x44 + i) = rec20[i];
    }
    *(float*)(self + 0x4C) = 0.0f;
    W32(0x50) = 0;
    W32(0x64) = 6;
    n = 1 << 6;
    W32(0x68) = n - 1;
    if (n > W32(0x5C) && n != W32(0x5C)) {
        if (W32(0x58) > n) {
            W32(0x58) = n;
        }
        buf = (char*)fn_800404E8(lbl_804A807C, (void*)W32(0x54), n * 0x14);
        if (n == 0 || buf != 0) {
            W32(0x54) = (unsigned long)buf;
            W32(0x5C) = n;
        }
    }
    W32(0x58) = n;
    i = 0;
    if (n > 8) {
        unsigned long cnt = (n - 8 + 7) >> 3;
        unsigned long off = 0;
        for (k = 0; k < cnt; k++) {
            for (j = 0; j < 8; j++) {
                char* e = (char*)W32(0x54) + off + j * 0x14;
                for (m = 0; m < 8; m++) {
                    e[4 + m] = B8(0x44 + m);
                }
                *(float*)(e + 0xC) = *(float*)(self + 0x4C);
                *(unsigned long*)(e + 0x10) = W32(0x50);
            }
            i += 8;
            off += 0xA0;
        }
    }
    for (; i < n; i++) {
        char* e = (char*)W32(0x54) + i * 0x14;
        for (m = 0; m < 8; m++) {
            e[4 + m] = B8(0x44 + m);
        }
        *(float*)(e + 0xC) = *(float*)(self + 0x4C);
        *(unsigned long*)(e + 0x10) = W32(0x50);
    }
    W32(0x60) = 0;
}

// Destructor of the three-table container (fn_80068814): releases the referenced objects of the three tables,
// frees their buffers and the headers, then the object itself when flags > 0.
// NONMATCHING: 46% the scan loops and the release order compile to a different layout; the logic follows the asm
extern "C" void* fn_80068EE0(char* self, short flags) {
    unsigned long i;
    unsigned long n;
    if (self != 0) {
        n = W32(0xC);
        for (i = 0; i < n; i++) {
            char* e = (char*)W32(0x8) + i * 0xC;
            if (((*(unsigned long*)(e + 8) ^ W32(0x4)) | (*(unsigned long*)(e + 4) ^ W32(0x0))) == 0) {
                unsigned short* obj = *(unsigned short**)e;
                unsigned short c = (unsigned short)(*obj - 1);
                *obj = c;
                if (c == 0 && obj != 0) {
                    fn_800403C4(lbl_804A807C, obj);
                }
            }
        }
        n = W32(0x30);
        for (i = 0; i < n; i++) {
            char* e = (char*)W32(0x2C) + i * 0x10;
            if (((*(unsigned long*)(e + 8) ^ W32(0x24)) | (*(unsigned long*)(e + 4) ^ W32(0x20))) == 0 &&
                *(unsigned long*)(e + 0xC) == W32(0x28)) {
                unsigned short* obj = *(unsigned short**)e;
                unsigned short c = (unsigned short)(*obj - 1);
                *obj = c;
                if (c == 0 && obj != 0) {
                    fn_800403C4(lbl_804A807C, obj);
                }
            }
        }
        n = W32(0x58);
        for (i = 0; i < n; i++) {
            char* e = (char*)W32(0x54) + i * 0x14;
            if (((*(unsigned long*)(e + 8) ^ W32(0x48)) | (*(unsigned long*)(e + 4) ^ W32(0x44))) == 0 &&
                ((*(unsigned long*)(e + 0x10) ^ W32(0x50)) | (*(unsigned long*)(e + 0xC) ^ W32(0x4C))) == 0) {
                unsigned short* obj = *(unsigned short**)e;
                unsigned short c = (unsigned short)(*obj - 1);
                *obj = c;
                if (c == 0 && obj != 0) {
                    fn_800403C4(lbl_804A807C, obj);
                }
            }
        }
        if (W32(0x5C) != 0) {
            if (W32(0x58) != 0) {
                W32(0x58) = 0;
            }
            W32(0x54) = (unsigned long)fn_800404E8(lbl_804A807C, (void*)W32(0x54), 0);
            W32(0x5C) = 0;
        }
        W32(0x54) = 0;
        if (W32(0x34) != 0) {
            if (W32(0x30) != 0) {
                W32(0x30) = 0;
            }
            W32(0x2C) = (unsigned long)fn_800404E8(lbl_804A807C, (void*)W32(0x2C), 0);
            W32(0x34) = 0;
        }
        W32(0x2C) = 0;
        if (W32(0x10) != 0) {
            if (W32(0xC) != 0) {
                W32(0xC) = 0;
            }
            W32(0x8) = (unsigned long)fn_800404E8(lbl_804A807C, (void*)W32(0x8), 0);
            W32(0x10) = 0;
        }
        W32(0x8) = 0;
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// Deleting destructor of a plain heap block: frees it when flags > 0, returns the block.
extern "C" void* fn_80069404(void* p, short flags) {
    if (p != 0 && flags > 0) {
        fn_800403C4(lbl_804A807C, p);
    }
    return p;
}

// 16-byte key: the hash mixes its bytes one at a time (rotate-free one-at-a-time variant, multiplier 0x401).
inline unsigned long LOA_HashKey16(const unsigned long* kw) {
    unsigned long h = 0;
    unsigned long blk;
    for (blk = 0; blk < 2; blk++) {
        const unsigned char* b = (const unsigned char*)kw + 8 * blk;
        unsigned long x = (h + b[0]) * 0x401;
        unsigned long k;
        for (k = 1; k < 8; k++) {
            x = ((x ^ (x >> 6)) + b[k]) * 0x401;
        }
        h = x ^ (x >> 6);
    }
    {
        unsigned long v = h * 9;
        return (v ^ (v >> 11)) * 0x8001;
    }
}

// Two 16-byte keys equal (four words).
inline int LOA_EqKey16(const unsigned long* a, const unsigned long* b) {
    return ((a[0] ^ b[0]) | (a[1] ^ b[1]) | (a[2] ^ b[2]) | (a[3] ^ b[3])) == 0;
}

// Interns a 16-byte key: returns the object of the key with one reference added. A new object (0x1C bytes, refcount 1,
// key copied in) is created when the key is not in the 64-slot-and-up table (+0x54, 20-byte slots: object pointer
// at +0, key at +4..+0x13), and the table grows (x2, at least 8 slots) when count * 4 exceeds capacity * 3.
// The empty slot is the marker record at +0x44..+0x53.
// NONMATCHING: 18% the unrolled hash and fill loops of the rehash and the frame differ; the logic (lookup, grow, insert) follows the asm
extern "C" unsigned short* fn_80069454(char* self, unsigned long* key) {
    unsigned long kw[4];
    unsigned long mk[4];
    unsigned long idx;
    char* ent;
    unsigned short* obj;
    unsigned long i;
    int found;

    kw[0] = key[0];
    kw[1] = key[1];
    kw[2] = key[2];
    kw[3] = key[3];
    mk[0] = W32(0x44);
    mk[1] = W32(0x48);
    mk[2] = W32(0x4C);
    mk[3] = W32(0x50);

    idx = W32(0x68) & LOA_HashKey16(kw);
    ent = (char*)W32(0x54) + idx * 0x14;
    found = 0;
    for (;;) {
        if (LOA_EqKey16((unsigned long*)(ent + 4), mk)) {
            ent = 0;
            break;
        }
        if (LOA_EqKey16((unsigned long*)(ent + 4), kw)) {
            found = 1;
            break;
        }
        idx = (idx + 1) & W32(0x68);
        ent = (char*)W32(0x54) + idx * 0x14;
    }

    if (found) {
        obj = *(unsigned short**)ent;
    } else {
        unsigned long var = 0;
        char* t = (char*)fn_802CC540(0);
        unsigned long newcap;
        unsigned long newshift;
        char* nbuf = 0;
        unsigned long nalloc = 0;
        unsigned long ncap = 0;
        unsigned long ncount = 0;
        unsigned long nshift = 0;
        unsigned long nmask = 0;
        unsigned long nmk[4];
        unsigned long cap;

        if (t != 0) {
            var = *(unsigned long*)(t + *(unsigned long*)((char*)lbl_804A807C + 0x388) * 4);
        }
        obj = (unsigned short*)fn_800400DC(lbl_804A807C, 0x1C,
                                           *(unsigned long*)((char*)lbl_804A807C + var * 0x2C + 0x3C));
        if (obj != 0) {
            fn_8006A110((unsigned char*)obj, (const unsigned char*)key);
        }

        cap = W32(0x58);
        if (cap * 3 < W32(0x60) * 4) {
            // grow: the new table takes the marker of this one
            unsigned char nmkbytes[16];
            fn_8006A0D4(nmkbytes);
            newshift = W32(0x64) + 1;
            if (newshift <= 3) {
                newshift = 3;
            }
            newcap = 1 << newshift;
            nshift = newshift;
            nmask = newcap - 1;
            nmk[0] = mk[0];
            nmk[1] = mk[1];
            nmk[2] = mk[2];
            nmk[3] = mk[3];
            if (newcap > nalloc && newcap != nalloc) {
                if (ncap > newcap) {
                    ncap = newcap;
                }
                nbuf = (char*)fn_800404E8(lbl_804A807C, nbuf, newcap * 0x14);
                if (newcap == 0 || nbuf != 0) {
                    nalloc = newcap;
                }
            }
            ncap = newcap;
            for (i = 0; i < newcap; i++) {
                unsigned long* e = (unsigned long*)(nbuf + i * 0x14 + 4);
                e[0] = nmk[0];
                e[1] = nmk[1];
                e[2] = nmk[2];
                e[3] = nmk[3];
            }
            ncount = 0;
            for (i = 0; i < W32(0x58); i++) {
                char* oe = (char*)W32(0x54) + i * 0x14;
                unsigned long k2[4];
                unsigned long j;
                unsigned long idx2;
                char* ne;
                if (LOA_EqKey16((unsigned long*)(oe + 4), mk)) {
                    continue;
                }
                k2[0] = *(unsigned long*)(oe + 4);
                k2[1] = *(unsigned long*)(oe + 8);
                k2[2] = *(unsigned long*)(oe + 0xC);
                k2[3] = *(unsigned long*)(oe + 0x10);
                idx2 = nmask & LOA_HashKey16(k2);
                ne = nbuf + idx2 * 0x14;
                for (;;) {
                    if (LOA_EqKey16((unsigned long*)(ne + 4), nmk)) {
                        break;
                    }
                    if (LOA_EqKey16((unsigned long*)(ne + 4), k2)) {
                        break;
                    }
                    j = (idx2 + 1) & nmask;
                    idx2 = j;
                    ne = nbuf + j * 0x14;
                }
                *(unsigned long*)(ne + 4) = k2[0];
                *(unsigned long*)(ne + 8) = k2[1];
                *(unsigned long*)(ne + 0xC) = k2[2];
                *(unsigned long*)(ne + 0x10) = k2[3];
                *(unsigned long*)ne = *(unsigned long*)oe;
                ncount += 1;
            }
            {
                void* tmp;
                tmp = (void*)W32(0x54);
                W32(0x54) = (unsigned long)nbuf;
                nbuf = (char*)tmp;
                tmp = (void*)W32(0x58);
                W32(0x58) = ncap;
                ncap = (unsigned long)tmp;
                tmp = (void*)W32(0x5C);
                W32(0x5C) = nalloc;
                nalloc = (unsigned long)tmp;
                tmp = (void*)W32(0x60);
                W32(0x60) = ncount;
                ncount = (unsigned long)tmp;
                tmp = (void*)W32(0x64);
                W32(0x64) = nshift;
                nshift = (unsigned long)tmp;
                tmp = (void*)W32(0x68);
                W32(0x68) = nmask;
                nmask = (unsigned long)tmp;
            }
            if (nalloc != 0) {
                if (ncap != 0) {
                    ncap = 0;
                }
                nbuf = (char*)fn_800404E8(lbl_804A807C, nbuf, 0);
                nalloc = 0;
            }
            nbuf = 0;
        }

        // insert the new key into the (possibly grown) table
        {
            unsigned long idx3 = W32(0x68) & LOA_HashKey16(kw);
            char* e3 = (char*)W32(0x54) + idx3 * 0x14;
            for (;;) {
                if (LOA_EqKey16((unsigned long*)(e3 + 4), mk)) {
                    unsigned long* w = (unsigned long*)(e3 + 4);
                    w[0] = kw[0];
                    w[1] = kw[1];
                    w[2] = kw[2];
                    w[3] = kw[3];
                    *(unsigned short**)e3 = obj;
                    W32(0x60) = W32(0x60) + 1;
                    break;
                }
                if (LOA_EqKey16((unsigned long*)(e3 + 4), kw)) {
                    *(unsigned short**)e3 = obj;
                    break;
                }
                idx3 = (idx3 + 1) & W32(0x68);
                e3 = (char*)W32(0x54) + idx3 * 0x14;
            }
        }
    }
    *obj = (unsigned short)(*obj + 1);
    return obj;
}

// Bit fields of a record flag word (first field = MSB).
struct LOA_RecBits {
    unsigned long f0:4; unsigned long f1:4; unsigned long f2:4; unsigned long f3:4; unsigned long f4:4;
    unsigned long f5:3; unsigned long f6:3; unsigned long f7:1; unsigned long f8:1; unsigned long f9:3;
    unsigned long f10:1;
};

// Record init: the flag word of a 0x10 record (fields 1 and 3 set) and the 0xFFFF count.
extern "C" void fn_8006A04C(unsigned long* r) {
    LOA_RecBits* b = (LOA_RecBits*)r;
    b->f0 = 0;
    b->f1 = 1;
    b->f2 = 0;
    b->f5 = 0;
    b->f3 = 1;
    b->f4 = 0;
    b->f6 = 0;
    b->f7 = 0;
    b->f8 = 0;
    b->f9 = 0;
    b->f10 = 0;
    r[1] = 0xFFFF;
}

// Bit fields of the 0x0C record flag word of fn_8006A098.
struct LOA_RecBits12 {
    unsigned long a:1; unsigned long b:1; unsigned long c:10; unsigned long d:4; unsigned long e:16;
};

// Record init: a flag word with the two given flag bits at the top and the 4-bit field 7 at bits 16..19,
// then the byte 7 and the 0xFF pair of the 8-byte tail.
// NONMATCHING: 96% store order of the flag word and the tail bytes
extern "C" void fn_8006A098(unsigned char* r, long a, long b) {
    unsigned long w = 0;
    LOA_RecBits12* bits = (LOA_RecBits12*)&w;
    bits->a = a;
    bits->b = b;
    bits->d = 7;
    *(unsigned long*)(r + 4) = 0;
    *(unsigned long*)(r + 8) = 0;
    r[4] = 7;
    *(unsigned long*)r = w;
    r[8] = 7;
    r[9] = 0xFF;
    r[10] = 0xFF;
}

// Record default: bytes {0,1,1,1,0,6,1,0}, float 0.0, word 0 (0x10 bytes).
extern "C" void fn_8006A0D4(void* p) {
    unsigned char* r = (unsigned char*)p;
    r[0] = 0;
    r[1] = 1;
    r[2] = 1;
    r[3] = 1;
    r[4] = 0;
    r[5] = 6;
    r[6] = 1;
    r[7] = 0;
    *(float*)(r + 8) = 0.0f;
    *(unsigned long*)(r + 12) = 0;
}

// Record copy into a 0x18-byte entry: halfword 1, the 8 bytes / float / word of the source record, and
// the bytes 1..3 of the source again at +0x17..+0x19.
extern "C" void fn_8006A110(unsigned char* d, const unsigned char* s) {
    *(unsigned short*)d = 1;
    d[4] = s[0];
    d[5] = s[1];
    d[6] = s[2];
    d[7] = s[3];
    d[8] = s[4];
    d[9] = s[5];
    d[10] = s[6];
    d[11] = s[7];
    *(float*)(d + 12) = *(const float*)(s + 8);
    *(unsigned long*)(d + 16) = *(const unsigned long*)(s + 12);
    d[0x17] = s[1];
    d[0x18] = s[2];
    d[0x19] = s[3];
}

// Constructor of the preloader variant: the base constructor, then the vtable.
extern "C" void* fn_8006A188(void* self, unsigned long* init) {
    fn_800679C0(self, init);
    *(void**)self = lbl_80449C00;
    return self;
}

// Deleting destructor of the preloader variant: base dtor, then free when flags > 0.
// NONMATCHING: 87% register save order (target uses individual stw, ours stmw) and branch layout
extern "C" void* fn_8006A1C4(void* self, short flags) {
    if (self != 0) {
        fn_80067AE8(self, 0);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

extern "C" long fn_8006A228() {
    return 1;
}

extern "C" void fn_8006A230() {
}

// K3D render root (lbl_8054E178): virtual slots 0xA0 and 0xA4 (8 + 4 * index), used by fn_8006A234.
struct LOA_K3DRoot {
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
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void setViewRect(unsigned short a, unsigned short b, unsigned short c, unsigned short d,
                             float n, float f);                                   // slot 0xA0
    virtual void setScissorRect(long x, long y, long w, long h);                  // slot 0xA4
};

extern void* lbl_8054E178;

// Flags byte at +0x90 of the render object: the bit 0x10 is the fourth field (first field = MSB).
struct LOA_RenderFlags { unsigned char f80:1; unsigned char f40:1; unsigned char f20:1; unsigned char f10:1; unsigned char rest:4; };

// Render state setter: the view rectangle and depth range from the descriptor (or the K3D defaults when bit 0
// is clear), sent to the K3D root, then the descriptor copied into the object (+0x24B0..+0x24CC) with the
// flag 0x10 of +0x90 set.
// NONMATCHING: 73% stack slot layout of the two local copies, stw-vs-savegpr save choice, and copy order
extern "C" void fn_8006A234(char* self, unsigned char* p) {
    float fv2[2];
    unsigned short q2[4];
    float fv[2];
    unsigned short q[4];
    unsigned short* rect;

    if (p[0] & 1) {
        *(unsigned long*)&q[0] = *(unsigned long*)(p + 8);
        *(unsigned long*)&q[2] = *(unsigned long*)(p + 0xC);
        *(unsigned long*)&fv[0] = *(unsigned long*)(p + 0x10);
        *(unsigned long*)&fv[1] = *(unsigned long*)(p + 0x14);
    } else {
        q[0] = (unsigned short)*(unsigned long*)((char*)lbl_8054E178 + 0x5C8);
        q[1] = (unsigned short)*(unsigned long*)((char*)lbl_8054E178 + 0x5CC);
        q[2] = (unsigned short)*(unsigned long*)((char*)lbl_8054E178 + 0x5C0);
        q[3] = (unsigned short)*(unsigned long*)((char*)lbl_8054E178 + 0x5C4);
        fv[0] = 0.0f;
        fv[1] = 1.0f;
    }
    if (p[0] & 2) {
        rect = (unsigned short*)(p + 0x18);
    } else {
        rect = q;
    }

    ((LOA_K3DRoot*)lbl_8054E178)->setViewRect(q[2], q[3], q[0], q[1], fv[0], fv[1]);

    q2[0] = q[0];
    q2[1] = q[1];
    q2[2] = q[2];
    q2[3] = q[3];
    fv2[1] = fv[1];
    fv2[0] = fv[0];
    *(unsigned long*)(self + 0x2548) = *(unsigned long*)&q2[0];
    *(unsigned long*)(self + 0x254C) = *(unsigned long*)&q2[2];
    *(float*)(self + 0x2554) = fv2[1];
    *(float*)(self + 0x2550) = fv2[0];
    ((LOA_RenderFlags*)(self + 0x90))->f10 = 1;

    ((LOA_K3DRoot*)lbl_8054E178)->setScissorRect(rect[0], rect[1], rect[0] + rect[2], rect[1] + rect[3]);

    ((unsigned char*)self)[0x24B0] = p[0];
    ((unsigned char*)self)[0x24B1] = p[1];
    *(unsigned short*)(self + 0x24B2) = *(unsigned short*)(p + 2);
    *(float*)(self + 0x24B4) = *(float*)(p + 4);
    *(unsigned long*)(self + 0x24B8) = *(unsigned long*)(p + 8);
    *(unsigned long*)(self + 0x24BC) = *(unsigned long*)(p + 0xC);
    *(unsigned long*)(self + 0x24C0) = *(unsigned long*)(p + 0x10);
    *(unsigned long*)(self + 0x24C4) = *(unsigned long*)(p + 0x14);
    *(unsigned long*)(self + 0x24C8) = *(unsigned long*)(p + 0x18);
    *(unsigned long*)(self + 0x24CC) = *(unsigned long*)(p + 0x1C);
}

// 64-slot table with 8-byte entries: buffer at +0x04, count +0x08, capacity +0x0C, shift 6 and mask 63.
struct LOA_Table64 {
    unsigned long f00;
    void* f04;
    unsigned long f08;
    unsigned long f0C;
    unsigned long f10;
    unsigned long f14;
    unsigned long f18;
};

// Constructor of the 64-slot table: 512-byte buffer, every slot's word at +4 set to the value at +0.
// NONMATCHING: 55% n is folded to a constant (target keeps 1 << 6 in a register), register use in the unrolled loop
extern "C" LOA_Table64* fn_8006A40C(LOA_Table64* t0) {
    unsigned long n;
    unsigned long i;
    unsigned long k;
    void* p;
    LOA_Table64* t;
    t = t0;
    t->f04 = 0;
    t->f08 = 0;
    t->f0C = 0;
    t->f10 = 0;
    t->f14 = 6;
    n = 1 << t->f14;
    t->f18 = n - 1;
    t->f00 = 0;
    if (n != 0) {
        p = fn_800404E8(lbl_804A807C, t->f04, n * 8);
        if (n == 0 || p != 0) {
            t->f04 = p;
            t->f0C = n;
        }
    }
    t->f08 = n;
    i = 0;
    if (n > 8) {
        unsigned long cnt = (n - 8 + 7) >> 3;
        unsigned long off = 0;
        for (k = 0; k < cnt; k++) {
            unsigned char* e = (unsigned char*)t->f04 + off;
            i += 8;
            *(unsigned long*)(e + 0x04) = t->f00;
            *(unsigned long*)(e + 0x0C) = t->f00;
            *(unsigned long*)(e + 0x14) = t->f00;
            *(unsigned long*)(e + 0x1C) = t->f00;
            *(unsigned long*)(e + 0x24) = t->f00;
            *(unsigned long*)(e + 0x2C) = t->f00;
            *(unsigned long*)(e + 0x34) = t->f00;
            *(unsigned long*)(e + 0x3C) = t->f00;
            off += 0x40;
        }
    }
    if (i < n) {
        unsigned long cnt = n - i;
        unsigned long off = i * 8;
        for (k = 0; k < cnt; k++) {
            *(unsigned long*)((unsigned char*)t->f04 + off + 4) = t->f00;
            off += 8;
        }
    }
    t->f10 = 0;
    return t;
}

// Destructor of the 64-slot table: release the buffer when there is one, then free the object when flags > 0.
// NONMATCHING: 90% save order of the registers and the null-check branches
extern "C" void* fn_8006A5A8(LOA_Table64* t, short flags) {
    if (t != 0) {
        if ((unsigned char*)t + 4 != 0) {
            if (t->f0C != 0) {
                if (t->f08 != 0) {
                    t->f08 = 0;
                }
                t->f04 = fn_800404E8(lbl_804A807C, t->f04, 0);
                t->f0C = 0;
            }
            t->f04 = 0;
        }
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, t);
        }
    }
    return t;
}

// One slot of the 64-slot hash table: value at +0, key at +4.
struct LOA_HashEntry {
    unsigned long value;
    unsigned long key;
};

// Integer hash of a key, masked to the table size (the table mask is at +0x18).
inline unsigned long LOA_HashKey(unsigned long key) {
    unsigned long t = (~key) + (key << 15);
    unsigned long u = (t ^ (t >> 12)) * 5;
    unsigned long v = (u ^ (u >> 4)) * 0x809;
    return v ^ (v >> 16);
}

// Removes a key from the hash table with linear probing: the empty-key marker is at +0x00, the slots at +0x04,
// the count at +0x10 and the mask at +0x18. The following entries of the cluster are shifted back (backward-shift
// deletion, cyclic indices).
// NONMATCHING: 66% the hash is inlined by macro (shift/add forms); the backward-shift test and the loop layout differ
#define LOA_HASH_KEY(key, out) { unsigned long h_t = (~(key)) + ((key) << 15); unsigned long h_u = (h_t ^ (h_t >> 12)); h_u = h_u + (h_u << 2); unsigned long h_s11 = h_u << 11; unsigned long h_s3 = h_u << 3; h_s11 += h_u; h_s3 += h_s11; out = h_s3 ^ (h_s3 >> 16); }
extern "C" void fn_8006A65C(LOA_Table64* t, unsigned long key) {
    LOA_HashEntry* base = (LOA_HashEntry*)t->f04;
    unsigned long idx;
    LOA_HASH_KEY(key, idx);
    idx &= t->f18;
    LOA_HashEntry* e = base + idx;
    while (key != e->key && t->f00 != e->key) {
        idx = (idx + 1) & t->f18;
        e = base + idx;
    }
    if (e->key != t->f00) {
        LOA_HashEntry* hole = e;
        unsigned long j;
        LOA_HashEntry* ej;
        hole->key = t->f00;
        j = (idx + 1) & t->f18;
        ej = base + j;
        while (ej->key != t->f00) {
            unsigned long home;
            LOA_HASH_KEY(ej->key, home);
            home &= t->f18;
            long A = home <= j;
            long B = idx <= j;
            long C = home <= idx;
            if (home != j && ((A && B && C) || (!A && B) || (!A && !B && C))) {
                idx = j;
                hole->value = ej->value;
                hole->key = ej->key;
                hole = ej;
                ej->key = t->f00;
            }
            j = (j + 1) & t->f18;
            ej = base + j;
        }
        t->f10 = t->f10 - 1;
    }
}

// Clears the word at the pointer.
extern "C" void fn_8006A830(unsigned long* p) {
    *p = 0;
}

// Static initializer of the file layer: two records registered for destruction (fn_8006A8B8).
// NONMATCHING: 75% stmw instead of individual stw for the saved registers, and register allocation of the record base
extern "C" void fn_8006A83C() {
    unsigned long z;
    char* b;
    unsigned long* q;
    b = lbl_804AAEA8;
    z = 0;
    *(unsigned long*)(b + 0x0C) = z;
    q = (unsigned long*)(b + 0x0C);
    q[1] = z;
    q[2] = z;
    __register_global_object(q, fn_8006A8B8, b);
    *(unsigned long*)(b + 0x24) = z;
    q = (unsigned long*)(b + 0x24);
    q[1] = z;
    q[2] = z;
    __register_global_object(q, fn_8006A8B8, b + 0x18);
}
