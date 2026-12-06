// Magma widget packet D0656 (17 functions, 0x803C3F04-0x803C4AC0). Speed mode (default magma profile).
struct WRec { unsigned long w0; unsigned long w4; char* w8; };   // record: bit 31 of w0 = pointer form
struct WBlk { short x, y; unsigned char c; short z; unsigned char d; };
struct WSrc { char p0[0x40]; unsigned long w40; char p44[0x0C]; unsigned long w50; };
struct WObj12 { void* vt; unsigned long w4; unsigned long w8; };  // 12-byte object, refcount in w4
struct Virt {                                      // virtual slots v0..v7, slot 8 (offset 0x28) used
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();
};

extern "C" {
long fn_80404F70(void* rec, short* pos, long arg2, short width, long one, short r8, short* counter, short count, float f1, float f2);
void* fn_80400B98(void* pool);                     // pool allocator
void fn_802A5A10(void* p);                         // operator delete
void fn_803C5BD0(void* self, long a, long b);
float fn_80404684(void* font, float x);
float fn_8040479C(void* font, short s, float x);
}
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma operator new hook (size, flags)
extern unsigned char lbl_80540388[], lbl_8053F428[], lbl_8053F2D8[];
extern char lbl_80541C18[];
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80499020[], lbl_80497190[], lbl_80497400[];
extern unsigned long lbl_80551280, lbl_80551254;
extern unsigned char lbl_8055128C;

// 0x803C3F04: counts the entries of a record whose running width stays below the limit (returns the count)
// NONMATCHING: 77% logic verified (sixth argument of fn_80404F70 is the running counter); register allocation and the ternary layout differ
extern "C" long fn_803C3F04(void* self, WRec* rec, long arg2, float f1, float f2) {
    char* lay = (char*)((void**)self)[2];
    WBlk blk;
    short sp8;
    long n;
    blk.x = -1; blk.y = -1; blk.c = 0; blk.z = 0; blk.d = 0;
    sp8 = 0;
    n = 0;
    bool flag;
    while ((flag = (unsigned long)rec->w0 >> 31, sp8 < (short)(!flag ? (*(unsigned char*)rec & 0x7F) : rec->w4))) {
        fn_80404F70(rec, &blk.x, arg2, (short)(*(short*)(lay + 0x26) - *(short*)(lay + 0x24)), 1, sp8, &sp8,
                    (short)(!flag ? (*(unsigned char*)rec & 0x7F) : rec->w4), f1, f2);
        n += 1;
    }
    return n;
}

// 0x803C401C: word-wraps a character record into the line box o[0..3] (x0, line x, cursor x, end x)
// NONMATCHING: 72% logic verified block by block (metric calls, newline/advance paths, end-of-record box); register allocation, stack temporaries and the layout of the re-evaluated font/cursor fields differ; r6 is an unused argument
extern "C" void fn_803C401C(void* self, WRec* in, short* o, long unused6, void* cur_arg) {
    char* S = (char*)self;
    void* cur = cur_arg;
    if (!cur) cur = *(void**)(S + 8);
    void* holder = *(void**)(S + 0x40);
    void* font = holder ? *(void**)((char*)holder + 0x10) : 0;
    if (!font) {
        o[1] = o[0];
        o[3] = o[2];
        return;
    }
    long r30 = 1, r29 = 0, r28 = 0, r26 = 0, r21 = 0;
    float f29 = fn_80404684(holder ? *(void**)((char*)holder + 0x10) : 0, *(float*)((char*)cur + 0x40));
    float f30 = fn_8040479C(holder ? *(void**)((char*)holder + 0x10) : 0, *(short*)((char*)cur + 0x3E), *(float*)((char*)cur + 0x40));
    bool flag;
    while ((flag = (unsigned long)in->w0 >> 31, r26 < (flag ? (long)in->w4 : (*(unsigned char*)in & 0x7F)))) {
        char* p = flag ? (char*)in->w8 : (char*)in + 2;
        unsigned short c = *(unsigned short*)(p + r21);
        if (c == 0xA) {
            o[1] = (short)(o[1] > o[0] + (short)(int)((float)r29 * f29 + (float)r28 * f30) ? o[1] : o[0] + (short)(int)((float)r29 * f29 + (float)r28 * f30));
            r30 += 1;
            r29 = 0;
            r28 = 0;
        } else {
            void* vt = *(void**)font;
            long (*adv)(void*, WRec*, long) = *(long (**)(void*, WRec*, long))((char*)vt + 0x58);
            r29 += adv(font, in, r26);
        }
        r26 += 1;
        r21 += 2;
        r28 += 1;
    }
    // end of the record: the metrics are re-evaluated from the fields (as in the original)
    float g29 = fn_80404684(*(void**)(S + 0x40) ? *(void**)((char*)*(void**)(S + 0x40) + 0x10) : 0, *(float*)((char*)(cur ? cur : *(void**)(S + 8)) + 0x40));
    float g30 = fn_8040479C((*(void**)(S + 0x40) ? *(void**)((char*)*(void**)(S + 0x40) + 0x10) : 0), *(short*)((char*)(cur ? cur : *(void**)(S + 8)) + 0x3E), *(float*)((char*)(cur ? cur : *(void**)(S + 8)) + 0x40));
    long v;
    if (o[1] > o[0] + (short)(int)((float)r29 * g29 + (float)r28 * g30)) {
        v = o[1];
    } else {
        float h29 = fn_80404684((*(void**)(S + 0x40) ? *(void**)((char*)*(void**)(S + 0x40) + 0x10) : 0), *(float*)((char*)(cur ? cur : *(void**)(S + 8)) + 0x40));
        float h30 = fn_8040479C((*(void**)(S + 0x40) ? *(void**)((char*)*(void**)(S + 0x40) + 0x10) : 0), *(short*)((char*)(cur ? cur : *(void**)(S + 8)) + 0x3E), *(float*)((char*)(cur ? cur : *(void**)(S + 8)) + 0x40));
        v = o[0] + (short)(int)((float)r29 * h29 + (float)r28 * h30);
    }
    o[1] = (short)v;
    o[3] = (short)(o[2] + (short)(r30 * *(short*)((char*)cur + 0x3C)));
}

// 0x803C4404: scans a 16-bit character list (inline or by pointer) and reports whether the width fits
// NONMATCHING: 91% pointer/char register allocation swapped (r7 vs r4); logic verified block by block
extern "C" long fn_803C4404(void* self, WRec* rec) {
    char* lay = (char*)((void**)self)[2];
    long acc = 0;
    short limit = (short)(*(short*)(lay + 0x2A) - *(short*)(lay + 0x28));
    char* p = (rec->w0 >> 31) == 0 ? (char*)rec + 2 : (char*)rec->w8;
    for (;;) {
        unsigned short c = *(unsigned short*)p;
        if (c < 0x20) {
            acc += *(short*)(lay + 0x3C);
            if (acc > limit) return 1;
            if (c == 0) return 0;
        }
        p += 2;
    }
}

// 0x803C4474: empty function
extern "C" void fn_803C4474() {}

// 0x803C4478: scalar deleting destructor of a plain object (no base)
extern "C" void* fn_803C4478(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803C44BC / 0x803C44C8: address of the static descriptor lbl_80541C18
extern "C" void* fn_803C44BC() { return lbl_80541C18; }
extern "C" void* fn_803C44C8() { return lbl_80541C18; }

// 0x803C44D4: creates a 12-byte object from the pool (pool byte 8 set: pooled alloc) and stores it into *self
// NONMATCHING: 96% pool allocation and the store order of the refcount differ slightly
extern "C" void fn_803C44D4(void** self, WSrc* src) {
    void* p;
    unsigned long w40 = src->w40;
    if (lbl_80540388[8]) p = fn_80400B98(lbl_80540388);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        WObj12* o = (WObj12*)p;
        o->vt = lbl_80497488;
        o->w4 = 0;
        o->vt = lbl_8049C9E0;
        o->vt = lbl_80499020;
        o->w8 = w40;
    }
    *self = p;
    if (p) ((WObj12*)p)->w4 = ((WObj12*)p)->w4 + 1;
}

// 0x803C458C: as 0x803C44D4, pool lbl_8053F2D8, third vtable lbl_80497190, word 8 = top byte of w50 (signed)
extern "C" void fn_803C458C(void** self, WSrc* src) {
    void* p;
    if (lbl_8053F2D8[8]) p = fn_80400B98(lbl_8053F2D8);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        WObj12* o = (WObj12*)p;
        long v = (long)src->w50 >> 24;
        o->vt = lbl_80497488;
        o->w4 = 0;
        o->vt = lbl_8049C9E0;
        o->vt = lbl_80497190;
        o->w8 = (unsigned long)v;
    }
    *self = p;
    if (p) ((WObj12*)p)->w4 = ((WObj12*)p)->w4 + 1;
}

// 0x803C4648 / 0x803C4704 / 0x803C47C0 / 0x803C487C: as 0x803C458C with pool lbl_8053F428, third vtable lbl_80497400,
// and byte 8 = one bit of the source (bit 7 of byte 0x51 / 0x48, bit 6 and bit 5 of byte 0x48)
extern "C" void fn_803C4648(void** self, WSrc* src) {
    void* p;
    if (lbl_8053F428[8]) p = fn_80400B98(lbl_8053F428);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        WObj12* o = (WObj12*)p;
        unsigned char v = (((unsigned char*)src)[0x51] >> 7) & 1;
        o->vt = lbl_80497488;
        o->w4 = 0;
        o->vt = lbl_8049C9E0;
        o->vt = lbl_80497400;
        *((unsigned char*)p + 8) = v;
    }
    *self = p;
    if (p) ((WObj12*)p)->w4 = ((WObj12*)p)->w4 + 1;
}

extern "C" void fn_803C4704(void** self, WSrc* src) {
    void* p;
    if (lbl_8053F428[8]) p = fn_80400B98(lbl_8053F428);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        WObj12* o = (WObj12*)p;
        unsigned char v = (((unsigned char*)src)[0x48] >> 7) & 1;
        o->vt = lbl_80497488;
        o->w4 = 0;
        o->vt = lbl_8049C9E0;
        o->vt = lbl_80497400;
        *((unsigned char*)p + 8) = v;
    }
    *self = p;
    if (p) ((WObj12*)p)->w4 = ((WObj12*)p)->w4 + 1;
}

extern "C" void fn_803C47C0(void** self, WSrc* src) {
    void* p;
    if (lbl_8053F428[8]) p = fn_80400B98(lbl_8053F428);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        WObj12* o = (WObj12*)p;
        unsigned char v = (((unsigned char*)src)[0x48] >> 6) & 1;
        o->vt = lbl_80497488;
        o->w4 = 0;
        o->vt = lbl_8049C9E0;
        o->vt = lbl_80497400;
        *((unsigned char*)p + 8) = v;
    }
    *self = p;
    if (p) ((WObj12*)p)->w4 = ((WObj12*)p)->w4 + 1;
}

extern "C" void fn_803C487C(void** self, WSrc* src) {
    void* p;
    if (lbl_8053F428[8]) p = fn_80400B98(lbl_8053F428);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        WObj12* o = (WObj12*)p;
        unsigned char v = (((unsigned char*)src)[0x48] >> 5) & 1;
        o->vt = lbl_80497488;
        o->w4 = 0;
        o->vt = lbl_8049C9E0;
        o->vt = lbl_80497400;
        *((unsigned char*)p + 8) = v;
    }
    *self = p;
    if (p) ((WObj12*)p)->w4 = ((WObj12*)p)->w4 + 1;
}

// 0x803C4938: copies a word from other->v8() (or a default) into self+0x40 and resets three shorts
extern "C" void fn_803C4938(void* self, Virt* other) {
    void* q = other->v8();
    unsigned long v;
    if (q == 0) v = lbl_80551280;
    else v = *(unsigned long*)q;
    *(unsigned long*)((char*)self + 0x40) = v;
    *(short*)((char*)self + 0x3A) = -1;
    *(short*)((char*)self + 0x3C) = -1;
    *(short*)((char*)self + 0x3E) = -1;
    fn_803C5BD0(self, 0, 1);
}

struct WBits50 { unsigned long top : 8; unsigned long rest : 24; };   // bitfield store = rlwimi
struct WBit7 { unsigned char b7 : 1; unsigned char rest : 7; };        // bit 7 of a byte

// 0x803C49AC: sets the top byte of self+0x50 from other->v8() (or a default)
extern "C" void fn_803C49AC(void* self, Virt* other) {
    void* q = other->v8();
    unsigned long v;
    if (q == 0) v = lbl_80551254;
    else v = *(unsigned long*)q;
    ((WBits50*)((char*)self + 0x50))->top = v;
}

// 0x803C4A08: sets bit 7 of byte self+0x51 from other->v8() (or a default)
extern "C" void fn_803C4A08(void* self, Virt* other) {
    void* q = other->v8();
    unsigned char v;
    if (q == 0) v = lbl_8055128C;
    else v = *(unsigned char*)q;
    ((WBit7*)((char*)self + 0x51))->b7 = v;
}

// 0x803C4A64: sets bit 7 of byte self+0x48 from other->v8() (or a default)
extern "C" void fn_803C4A64(void* self, Virt* other) {
    void* q = other->v8();
    unsigned char v;
    if (q == 0) v = lbl_8055128C;
    else v = *(unsigned char*)q;
    ((WBit7*)((char*)self + 0x48))->b7 = v;
}

