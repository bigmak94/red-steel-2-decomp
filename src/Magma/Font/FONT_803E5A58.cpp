// Magma font/glyph-table object (packet D0703): init and table helpers. Speed mode = the default "magma" profile.
// The speed region of Magma never uses lmw/stmw (no stmw in 0x803A0000-0x8041E4A8): functions with >= 7 saved registers
// use bl _savegpr_N, which the "magma" profile only produces with -use_lmw_stmw off.
#pragma use_lmw_stmw off
// The Magma build has no loop alignment padding (nop after the loop entry branch): function alignment 4.
#pragma function_align 4

struct FontSlot {                         // 8-byte slot entries at +0x24 (8 of them): short x, short y, owner object
    short s; short t; void* obj;
};
struct FontEntry {                        // 8-byte entries of the object vector: owner object, flag byte (+4), level byte (+5)
    void* obj; unsigned char flag; signed char level;
};
struct FontVec8 {                         // vector header {data, size, cap} of FontEntry
    FontEntry* data; long size; long cap;
};

struct FontRec20 {                        // 16-byte record passed to fn_803D2D3C / fn_803D23CC (pad bytes implicit)
    long a; short s; short t; unsigned char k; long c;
};
struct FontBits {                         // flag byte of the blob (MSB first); bit 6 is never touched by the init
    unsigned char f0 : 1; unsigned char f1 : 1; unsigned char f2 : 1; unsigned char f3 : 1;
    unsigned char f4 : 1; unsigned char f5 : 1; unsigned char f6 : 1; unsigned char f7 : 1;
};
struct FontBlob {                         // 0x14-byte object built by fn_803D14F0 (flags at 0x12)
    char pad[0xc]; long c; unsigned char b10, b11; FontBits fl; unsigned char pad2;
};
struct FontCtx {                          // a FontEntry built on the stack (argument of fn_803E8BFC)
    void* obj; unsigned char r30; signed char arg3;
};
// the blob (= vector-like scratch object): constructed by fn_803D14F0, three fields and seven flag bits cleared,
// destroyed by fn_803A0DE0 behind five nested null checks (inlined destructor chain)
#define FONT_BLOB_INIT(b) do { fn_803D14F0(&(b)); (b).c = 4; fn_803D14E4(&(b).b10); fn_803D14E4(&(b).b11);     (b).fl.f0 = 0; (b).fl.f2 = 0; (b).fl.f3 = 0; (b).fl.f4 = 0; (b).fl.f5 = 0; (b).fl.f6 = 0; (b).fl.f7 = 0; } while (0)
#define FONT_BLOB_DONE(bp) do { if (bp) { if (bp) { if (bp) { if (bp) { if (bp) { if (bp) fn_803A0DE0(bp, 0); } } } } } } while (0)

struct FontObj {
    FontVec8 v;                           // 0x00 vector of FontEntry: data, size4, cap8
    long  f0C;                            // 0x0C current index
    unsigned char flag10;                 // 0x10
    unsigned char flag11;                 // 0x11
    long  f14, f18, f1C;                  // 0x14..0x1C vector of 0x14-byte records (data, size, cap)
    unsigned char flag20;                 // 0x20
    unsigned char flag21;                 // 0x21
    unsigned char flag22;                 // 0x22
    FontSlot slots[8];                    // 0x24..0x63
    FontVec8 sub;                         // 0x64 sub vector
};

// Virtual-call views of a Magma object: sK is vtable offset 8 + 4*K (CodeWarrior: two header words); one class per
// signature (Vv: void(), Vl: void(long), Vll: void(long,long), Vs: short(), Vp: void*())
struct FontV {
    virtual void s0(long, long);
    virtual void s1(long, long);
    virtual void s2(long, long);
    virtual void s3(long, long);
    virtual void s4(long, long);
    virtual void s5(long, long);
    virtual void s6(long, long);
    virtual void s7(long, long);
    virtual void s8(long, long);
    virtual void s9(long, long);
    virtual void s10(long, long);
    virtual void s11(long, long);
    virtual void s12(long, long);
    virtual void s13(long, long);
    virtual void s14(long, long);
    virtual void s15(long, long);
    virtual void s16(long, long);
    virtual void s17(long, long);
    virtual void s18(long, long);
    virtual void s19(long, long);
    virtual void s20(long, long);
    virtual void s21(long, long);
    virtual void s22(long, long);
    virtual void s23(long, long);
    virtual void s24(long, long);
    virtual void s25(long, long);
    virtual void s26(long, long);
    virtual void s27(long, long);
    virtual void s28(long, long);
    virtual void s29(long, long);
    virtual void s30(long, long);
    virtual void s31(long, long);
    virtual void s32(long, long);
    virtual void s33(long, long);
    virtual void s34(long, long);
    virtual void s35(long, long);
    virtual void s36(long, long);
    virtual void s37(long, long);
    virtual void s38(long, long);
    virtual void s39(long, long);
    virtual void s40(long, long);
};
struct FontVv {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
};
struct FontVl {
    virtual void s0(long);
    virtual void s1(long);
    virtual void s2(long);
    virtual void s3(long);
    virtual void s4(long);
    virtual void s5(long);
    virtual void s6(long);
    virtual void s7(long);
    virtual void s8(long);
    virtual void s9(long);
    virtual void s10(long);
    virtual void s11(long);
    virtual void s12(long);
    virtual void s13(long);
    virtual void s14(long);
    virtual void s15(long);
    virtual void s16(long);
    virtual void s17(long);
    virtual void s18(long);
    virtual void s19(long);
    virtual void s20(long);
    virtual void s21(long);
    virtual void s22(long);
    virtual void s23(long);
    virtual void s24(long);
    virtual void s25(long);
    virtual void s26(long);
    virtual void s27(long);
    virtual void s28(long);
    virtual void s29(long);
    virtual void s30(long);
    virtual void s31(long);
    virtual void s32(long);
    virtual void s33(long);
    virtual void s34(long);
    virtual void s35(long);
    virtual void s36(long);
    virtual void s37(long);
    virtual void s38(long);
    virtual void s39(long);
    virtual void s40(long);
};
struct FontVs {
    virtual short s0();
    virtual short s1();
    virtual short s2();
    virtual short s3();
    virtual short s4();
    virtual short s5();
    virtual short s6();
    virtual short s7();
    virtual short s8();
    virtual short s9();
    virtual short s10();
    virtual short s11();
    virtual short s12();
    virtual short s13();
    virtual short s14();
    virtual short s15();
    virtual short s16();
    virtual short s17();
    virtual short s18();
    virtual short s19();
    virtual short s20();
    virtual short s21();
    virtual short s22();
    virtual short s23();
    virtual short s24();
    virtual short s25();
    virtual short s26();
    virtual short s27();
    virtual short s28();
    virtual short s29();
    virtual short s30();
    virtual short s31();
    virtual short s32();
    virtual short s33();
    virtual short s34();
    virtual short s35();
    virtual short s36();
    virtual short s37();
    virtual short s38();
    virtual short s39();
    virtual short s40();
};
struct FontVp {
    virtual void* s0();
    virtual void* s1();
    virtual void* s2();
    virtual void* s3();
    virtual void* s4();
    virtual void* s5();
    virtual void* s6();
    virtual void* s7();
    virtual void* s8();
    virtual void* s9();
    virtual void* s10();
    virtual void* s11();
    virtual void* s12();
    virtual void* s13();
    virtual void* s14();
    virtual void* s15();
    virtual void* s16();
    virtual void* s17();
    virtual void* s18();
    virtual void* s19();
    virtual void* s20();
    virtual void* s21();
    virtual void* s22();
    virtual void* s23();
    virtual void* s24();
    virtual void* s25();
    virtual void* s26();
    virtual void* s27();
    virtual void* s28();
    virtual void* s29();
    virtual void* s30();
    virtual void* s31();
    virtual void* s32();
    virtual void* s33();
    virtual void* s34();
    virtual void* s35();
    virtual void* s36();
    virtual void* s37();
    virtual void* s38();
    virtual void* s39();
    virtual void* s40();
};

struct Tg { unsigned char v; };            // 1-byte dispatch tag of the MSL vector code (passed by hidden copy)
struct E8 {                               // FontEntry as copied by the vector code (member-wise, no integral promotion:
    void* obj; bool flag; bool level;     // the bool members reproduce the plain lbz/stb of the original copies)
    E8() {}
    E8(const E8& o) { obj = o.obj; flag = o.flag; level = o.level; }
    E8& operator=(const E8& o) { obj = o.obj; flag = o.flag; level = o.level; return *this; }
};
struct VecU { E8* data; unsigned long size; unsigned long cap; };   // FontVec8 with unsigned counters

// Prototypes of unnamed / other-TU functions used in this file
extern "C" {
long fn_803E7030(FontObj* self, FontRec20* rec);
void fn_803E8670(void* self, long n);     // vector reserve (unnamed)
void fn_803E82E0(void* self, long n);     // vector reserve (unnamed)
long fn_803E812C(FontObj* self, unsigned char* k);
long fn_803E7D68(FontObj* self, unsigned char* k);
void fn_803E8BFC(FontObj* self, FontEntry* pos, FontCtx* ent, unsigned char* tag);
void fn_803D2E94(void* obj);
void fn_803D3028(void* obj, void* other);
void fn_803D2DDC(void* obj);
void fn_803C9874(void* obj, long a, long b, long c);
void fn_803D2D3C(void* obj, FontRec20* r);
void fn_803D14F0(FontBlob* b);
void fn_803D14E4(void* p);
long fn_803D23CC(void* obj, FontRec20* r, FontBlob* b, long c);
void fn_803A0DE0(FontBlob* b, long c);
long fn_803CA178(void* v);
long fn_803D18B4(void* obj, FontRec20* r, FontBlob* b);
long fn_803D1CD4(void* obj, FontRec20* r, FontBlob* b);
long fn_803D3874(void* v);
void fn_803D2C60(void* obj, void* rec);
long fn_803E6B88(FontObj* self, FontRec20* rec, long c);
void fn_803E8194(void* self, void* rec, unsigned char* out);
void fn_803E7668(VecU* self, E8* first, E8* last, Tg tag);
long fn_803D2964(void* obj, FontRec20* r, FontBlob* b);
void fn_803C9A00(void* obj, short* bounds, long c);
long fn_803D2778(void* obj, FontRec20* r, FontBlob* b);
void fn_803E8B80(FontObj* self, FontEntry* ent, unsigned char* out);
void fn_803D3330(void* obj, void* rec);
void fn_803E7A5C(FontObj* self);
long fn_803E892C(void* self, long n);
void fn_803E8AC4(void* self, long n, long m);
long fn_803AA370(long fc);
void* fn_803AA378(long fc, long i);
void fn_803D364C(void* obj, long arg1);
}
struct FontRS {                           // the render-state object (global pointer lbl_8054EB28)
    char pad0[0x9c];
    short w9c, w9e, wa0, wa2;
    char pad1[0xd8 - 0xa4];
    unsigned char idx;                    // 0xd8
    char pad2[3];
    long arrA[12];                        // 0xdc
    long arrB[12];                        // 0x10c
    float f13c, f140, f144;
    char pad3[0x178 - 0x148];
    unsigned char b178;
    char pad4[3];
    long l17c;
    unsigned char b180;
    char pad5[3];
    long l184, l188;
};
extern FontRS* lbl_8054EB28;               // global: the render-state object (pointer)
extern FontVv* lbl_8054ECE0;               // global: the GX/draw object (pointer)
extern float lbl_805511D8[2];              // global: float pair (x, y)
extern long lbl_8054EB10;                  // global: Magma class-table base (pointer value)

// 0x803E5A58-0x803E5A6C: empty bodies (blr)
extern "C" void fn_803E5A58() {}
extern "C" void fn_803E5A5C() {}
extern "C" void fn_803E5A60() {}
extern "C" void fn_803E5A64() {}
extern "C" void fn_803E5A68() {}
extern "C" void fn_803E5A6C() {}

struct Key {                              // slot index 0..7 (1-byte class; passed by address to the helpers)
    unsigned char v;
    Key(unsigned char c) { v = c; }
    inline unsigned long index() const { return v; }
};

inline void FontSet21(FontObj* o, Key k) { o->flag21 |= (unsigned char)(1 << k.index()); }

// 0x803E5A70: construct the object (7 slots set to {-1,-1,0}, two vectors reserved to 10 / 8)
extern "C" FontObj* fn_803E5A70(FontObj* self, unsigned char a1, unsigned char a2) {
    self->v.data = 0;
    self->v.size = 0;
    self->v.cap = 0;
    self->f0C = 0;
    self->flag10 = a2;
    self->flag11 = a1;
    self->f14 = 0;
    self->f18 = 0;
    self->f1C = 0;
    self->flag21 = 0;
    self->flag22 = 0;
    self->slots[0].obj = 0;
    self->slots[0].s = -1;
    self->slots[0].t = -1;
    for (FontSlot* p = self->slots + 1; p < self->slots + 8; ++p) {
        p->s = 0; p->t = 0; p->obj = 0;
        p->s = -1; p->t = -1;
    }
    self->sub.data = 0;
    self->sub.size = 0;
    self->sub.cap = 0;
    FontSet21(self, Key(0));
    if ((unsigned long)self->v.cap < 0xa) fn_803E8670(self, 0xa);
    if ((unsigned long)self->sub.cap < 0xa) fn_803E8670(&self->sub, 0xa);
    if ((unsigned long)self->f1C < 8) fn_803E82E0(&self->f14, 8);
    self->flag20 = 1;
    return self;
}

struct Idx4 { unsigned char v; char pad[3]; };


// 0x803E5B94: insert the object `obj` into the stack of objects (8-byte entries, level byte at +5), notify the objects
// above it, then re-send the 8 slot records (+0x24 table) to the new object
// NONMATCHING: 99.1% same instructions; the two reverse loops keep the index and its scaled copy in swapped registers (and the slot loop in other ones)
extern "C" void fn_803E5B94(FontObj* self, void* obj, long arg2, signed char arg3) {
    Idx4 sk, sc;
    long count = self->v.size;
    long var25;
    long r30;
    long k;
    long r29;
    long i;
    r29 = count;
    while (r29 > 0 && arg3 < ((FontEntry*)((char*)self->v.data + (r29 - 1) * 8))->level) r29--;
    r30 = 1;
    if (arg2 == 0 && count != 0) r30 = 0;
    if (self->flag10) {
        if (r30) {
            for (i = r29 - 1; i >= self->f0C; i--) fn_803D2E94(self->v.data[i].obj);
        } else {
            for (i = r29 - 1; i >= self->f0C; i--) fn_803D3028(self->v.data[i].obj, obj);
        }
    }
    long c = self->f0C;
    if (r29 <= c && self->v.size != 0) self->f0C = c + 1;
    var25 = 0;
    if (self->flag10) {
        long t = 0;
        if (r29 > self->f0C || self->v.size == 0) t = 1;
        if (t) var25 = 1;
    }
    FontCtx ctx;
    ctx.obj = obj;
    ctx.r30 = (unsigned char)r30;
    ctx.arg3 = arg3;
    FontEntry* pos = self->v.data + r29;
    Idx4 sp8; sp8.v = 0;
    fn_803E8BFC(self, pos, &ctx, &sp8.v);
    *((unsigned char*)obj + 0x58) = 1;
    if (r30 != 0 && r29 > self->f0C) self->f0C = r29;
    if (var25) fn_803D2DDC(obj);
    if (self->flag11) {
        fn_803C9874(obj, 0, 0, 1);
        ((FontV*)obj)->s15(1, 0);
    }
    for (k = 0; k < 8; k++) {
        sk.v = (signed char)k;
        if (fn_803E812C(self, &sk.v) != 0) {
            sc.v = (signed char)k;
            if (fn_803E7D68(self, &sc.v) != 0) {
                FontRec20 r;
                FontBlob b;
                r.a = 0;
                r.s = self->slots[k].s;
                r.t = self->slots[k].t;
                r.k = (signed char)k;
                r.c = 0;
                fn_803D2D3C(obj, &r);
                FONT_BLOB_INIT(b);
                fn_803D23CC(obj, &r, &b, 1);
                FontBlob* bp = &b;
                FONT_BLOB_DONE(bp);
            }
        }
    }
}

// 0x803E5EB0: pop the objects above `level` (arg2) off the stack: each is released (entry erased, its slots cleared,
// the object notified); with arg1 set the walk goes on until an entry with the flag byte set was popped
// NONMATCHING: 98.8% register numbers and the order of the induction updates (index first in the original) differ; logic verified
extern "C" void fn_803E5EB0(FontObj* self, long arg1, signed char arg2, long arg3) {
    Idx4 sk1, sc1, sk2, sc2;
    long r26 = 0;
    for (;;) {
        long r25 = self->v.size - 1;
        while (r25 >= 0 && ((FontEntry*)((char*)self->v.data + r25 * 8))->level > arg2) r25--;
        if (r25 < 0) return;
        FontEntry* ent = self->v.data + r25;
        void* obj = ent->obj;
        unsigned char r28 = ent->flag;
        Idx4 sp8; sp8.v = 0;
        fn_803E8B80(self, ent, &sp8.v);
        *((unsigned char*)obj + 0x58) = 0;
        long k;
        for (k = 0; k < 8; k++) {
            sk1.v = (signed char)k;
            if (fn_803E812C(self, &sk1.v) != 0) {
                sc1.v = (signed char)k;
                if (fn_803E7D68(self, &sc1.v) != 0 && *(void**)((char*)self + k * 8 + 0x28) == obj) {
                    FontRec20 rec;
                    rec.a = 0;
                    rec.s = 0;
                    rec.t = 0;
                    rec.k = (signed char)k;
                    rec.c = 0;
                    fn_803E7030(self, &rec);
                    *(void**)((char*)self + k * 8 + 0x28) = 0;
                }
            }
        }
        if (self->flag10 != 0 && arg3 == 0) fn_803D2E94(obj);
        if (r28 != 0) {
            arg1 = 0;
            r26 = 1;
        } else if (self->flag10 != 0 && arg3 == 0) {
            for (long k2 = r25 - 1; k2 >= 0; k2--) {
                fn_803D3330(self->v.data[k2].obj, obj);
                if (self->v.data[k2].flag != 0) break;
            }
        }
        if (arg1 != 0) continue;
        fn_803E7A5C(self);
        if (r26 != 0) {
            long k3 = self->f0C;
            long a3z = (arg3 == 0);
            while (k3 < r25) {
                if (self->flag11 != 0) {
                    fn_803C9874(self->v.data[k3].obj, 0, a3z, 1);
                    ((FontV*)self->v.data[k3].obj)->s15(1, 0);
                }
                if (self->flag10 != 0 && arg3 == 0) fn_803D2DDC(self->v.data[k3].obj);
                k3 += 1;
            }
        }
        if (self->v.size != 0) {
            long k4;
            FontSlot* sl;
            for (k4 = 0, sl = self->slots; k4 < 8; k4++, sl++) {
                sk2.v = (signed char)k4;
                if (fn_803E812C(self, &sk2.v) != 0) {
                    sc2.v = (signed char)k4;
                    if (fn_803E7D68(self, &sc2.v) != 0) {
                        FontRec20 r;
                        FontBlob b;
                        r.a = 0;
                        r.s = sl->s;
                        r.t = sl->t;
                        r.k = (signed char)k4;
                        r.c = 0;
                        fn_803D2D3C(self->v.data[self->v.size - 1].obj, &r);
                        FONT_BLOB_INIT(b);
                        fn_803D23CC(self->v.data[self->v.size - 1].obj, &r, &b, 1);
                        FontBlob* bp = &b;
                        FONT_BLOB_DONE(bp);
                    }
                }
            }
        }
        return;
    }
}

// 0x803E6260: topmost object of the stack at or below level arg2 (arg1 set: only an entry with its flag byte set,
// searched downwards from the current index); 0 when there is none
// NONMATCHING: 97.3% same instructions; register numbers of the loop variables and the order of the two induction updates differ
extern "C" void* fn_803E6260(FontObj* self, long arg1, signed char arg2) {
    long count = self->v.size;
    if (count == 0) return 0;
    if (arg1 != 0) {
        long i = self->f0C;
        long lvl = arg2;
        while (i >= 0 && (((FontEntry*)((char*)self->v.data + i * 8))->level > lvl ||
                          ((FontEntry*)((char*)self->v.data + i * 8))->flag == 0)) i--;
        if (i >= 0 && ((FontEntry*)((char*)self->v.data + i * 8))->flag != 0) return ((FontEntry*)((char*)self->v.data + i * 8))->obj;
        return 0;
    }
    long i = count - 1;
    long lvl = arg2;
    while (i >= 0 && ((FontEntry*)((char*)self->v.data + i * 8))->level > lvl) i--;
    if (i >= 0) return ((FontEntry*)((char*)self->v.data + i * 8))->obj;
    return 0;
}

// 0x803E6348: redraw the stack of objects: set up the render state, draw every object from the current index up
// (each reports its size and position through its virtual slots 0x44-0x50), then the last object's slot records
// The render state is a global singleton reached through inlined accessors: every group of stores reloads it.
// NONMATCHING: 98.8% the original reloads v.size for the index of the last object (one lwz more), registers differ; logic verified
extern "C" void fn_803E6348(FontObj* self) {
    FontVs* o2;
    ((FontVl*)lbl_8054ECE0)->s7(1);
    {
        FontRS* o = lbl_8054EB28;
        o->f140 = o->f13c = lbl_805511D8[0];
        o->f144 = lbl_805511D8[1];
        o->arrA[o->idx] = 0;
        o->arrB[o->idx] = 0;
        o->b178 = 1;
    }
    {
        FontRS* o = lbl_8054EB28;
        o->l17c = -1;
        o->b180 = 0;
    }
    {
        FontRS* o = lbl_8054EB28;
        o->l184 = -1;
        o->l188 = -1;
    }
    long i = self->f0C;
    while ((unsigned long)i < (unsigned long)self->v.size) {
        FontVp* e = (FontVp*)self->v.data[i].obj;
        o2 = (FontVs*)e->s8();
        short s48 = o2->s16();
        short s44 = o2->s15();
        {
            FontRS* o = lbl_8054EB28;
            o->w9c = s44;
            o->w9e = s48;
        }
        short s50 = o2->s18();
        short s4c = o2->s17();
        {
            FontRS* o = lbl_8054EB28;
            o->wa0 = s4c;
            o->wa2 = s50;
        }
        lbl_8054ECE0->s9();
        ((FontVv*)self->v.data[i].obj)->s17();
        lbl_8054ECE0->s10();
        i += 1;
    }
    if (self->v.size != 0) {
        FontVs* o3 = (FontVs*)((FontVp*)((FontEntry*)((char*)self->v.data + (self->v.size - 1) * 8))->obj)->s8();
        short s48 = o3->s16();
        short s44 = o3->s15();
        {
            FontRS* o = lbl_8054EB28;
            o->w9c = s44;
            o->w9e = s48;
        }
        {
            FontRS* o = lbl_8054EB28;
            o->wa0 = 0;
            o->wa2 = 0;
        }
        lbl_8054ECE0->s9();
        long k = 0;
        FontSlot* sl = self->slots;
        do {
            Idx4 sk;
            sk.v = (unsigned char)k;
            if (fn_803E7D68(self, &sk.v) != 0) fn_803D2C60(self->v.data[self->v.size - 1].obj, sl);
            sl++;
            k += 1;
        } while (k < 8);
        lbl_8054ECE0->s10();
    }
    lbl_8054ECE0->s8();
}

// 0x803E65DC-0x803E65E8: empty bodies (blr)
extern "C" void fn_803E65DC() {}
extern "C" void fn_803E65E0() {}
extern "C" void fn_803E65E4() {}
extern "C" void fn_803E65E8() {}

// Reverse iterator over the FontEntry vector: two words (a scratch pointer written by operator*, and the position
// one past the element). It lives in memory (its address is taken by the member calls).
struct FontRIter {
    FontEntry* tmp;
    FontEntry* cur;
    FontRIter(FontEntry* p) { cur = p; }
    ~FontRIter() {}
    FontEntry& operator*() { tmp = cur; --tmp; return *tmp; }
    void operator++() { --cur; }
    bool operator!=(FontRIter b) const { return cur != b.cur; }
};
inline FontRIter FRend(FontObj* o) { return FontRIter(o->v.data); }
inline FontRIter FRbegin(FontObj* o) { return FontRIter(o->v.data + o->v.size); }

// 0x803E65EC: store the record's position in its slot, then walk the stack of objects from the top down:
// every object that accepts the record (fn_803CA178) is sent it (fn_803D18B4); stop at the first success,
// at an entry with the flag byte set, or when fn_803D3874 says so. Returns the result of fn_803D18B4.
// NONMATCHING: 95.6% the original compares the reverse iterator inline; here the by-value operator!= (the class has a destructor,
// which keeps the iterator in memory) is an out-of-line call; logic verified
extern "C" long fn_803E65EC(FontObj* self, FontRec20* rec) {
    long r26 = 1;
    long r27 = 1;
    if (self->v.size != 0) {
        Idx4 sc;
        sc.v = rec->k;
        if (fn_803E812C(self, &sc.v) != 0) r27 = 0;
    }
    if (r27 == 0) {
        Idx4 s8;
        s8.v = rec->k;
        if (fn_803E7D68(self, &s8.v) != 0) r26 = 0;
    }
    if (r26 != 0) return 0;
    FontSlot* sl = &self->slots[rec->k];
    sl->s = rec->s;
    sl->t = rec->t;
    r26 = 0;
    for (FontRIter it = FRbegin(self); it != FRend(self); ++it) {
        FontEntry& e = *it;
        void* r28 = e.obj;
        unsigned char r27b = e.flag;
        if (fn_803CA178(r28) != 0) {
            FontRec20 r;
            FontBlob b;
            r.a = rec->a;
            r.s = rec->s;
            r.t = rec->t;
            r.k = rec->k;
            r.c = rec->c;
            fn_803D2D3C(r28, &r);
            FONT_BLOB_INIT(b);
            r26 = fn_803D18B4(r28, &r, &b);
            FontBlob* bp = &b;
            FONT_BLOB_DONE(bp);
        }
        if (r26 != 0 || r27b != 0 || fn_803D3874(r28) != 0) break;
    }
    return r26;
}

// 0x803E6804: same as fn_803E65EC, but each accepting object is sent the record with fn_803D1CD4. Store the record's position in its slot, then walk the stack of objects from the top down:
// every object that accepts the record (fn_803CA178) is sent it (fn_803D1CD4); stop at the first success,
// at an entry with the flag byte set, or when fn_803D3874 says so. Returns the result of fn_803D1CD4.
// NONMATCHING: 95.6% same iterator compare difference as fn_803E65EC; logic verified
extern "C" long fn_803E6804(FontObj* self, FontRec20* rec) {
    long r26 = 1;
    long r27 = 1;
    if (self->v.size != 0) {
        Idx4 sc;
        sc.v = rec->k;
        if (fn_803E812C(self, &sc.v) != 0) r27 = 0;
    }
    if (r27 == 0) {
        Idx4 s8;
        s8.v = rec->k;
        if (fn_803E7D68(self, &s8.v) != 0) r26 = 0;
    }
    if (r26 != 0) return 0;
    FontSlot* sl = &self->slots[rec->k];
    sl->s = rec->s;
    sl->t = rec->t;
    r26 = 0;
    for (FontRIter it = FRbegin(self); it != FRend(self); ++it) {
        FontEntry& e = *it;
        void* r28 = e.obj;
        unsigned char r27b = e.flag;
        if (fn_803CA178(r28) != 0) {
            FontRec20 r;
            FontBlob b;
            r.a = rec->a;
            r.s = rec->s;
            r.t = rec->t;
            r.k = rec->k;
            r.c = rec->c;
            fn_803D2D3C(r28, &r);
            FONT_BLOB_INIT(b);
            r26 = fn_803D1CD4(r28, &r, &b);
            FontBlob* bp = &b;
            FONT_BLOB_DONE(bp);
        }
        if (r26 != 0 || r27b != 0 || fn_803D3874(r28) != 0) break;
    }
    return r26;
}

struct FontRecDef : FontRec20 {           // default record: a=0, s=t=0, k=0xff, c=0
    FontRecDef() { a = 0; s = 0; t = 0; k = 0xff; c = 0; }
    ~FontRecDef() {}
};
struct FontElem14;
inline FontElem14* FFind(FontElem14* first, FontElem14* last, unsigned long key);
struct FontElem14 {                       // 0x14-byte element of the vector at +0x14: key (slot index) and the record
    unsigned long key; FontRec20 val;
    FontElem14(unsigned long k, const FontRec20& v) { key = k; val = v; }
};

inline void FPush(FontObj* s, const FontElem14& x) {
    if ((unsigned long)s->f18 < (unsigned long)s->f1C) {
        FontElem14* ne = (FontElem14*)((char*)s->f14 + s->f18 * 0x14);
        if (ne != 0) {
            ne->key = x.key;
            ne->val = x.val;
        }
        s->f18 = s->f18 + 1;
    } else {
        Idx4 tag; tag.v = 0;
        fn_803E8194(&s->f14, (void*)&x, &tag.v);
    }
}
inline FontElem14* FFind(FontElem14* first, FontElem14* last, unsigned long key) {
    for (; first != last; first = (FontElem14*)((char*)first + 0x14)) {
        if (key == first->key) return first;
    }
    return last;
}

// 0x803E6A1C: set the record stored for slot rec->k in the 0x14-byte element vector (+0x14, size +0x18, cap +0x1c):
// the element is found by its key or appended (a default record: a=0, s=t=0, k=0xff, c=0), then overwritten with
// *rec; finally the slot is re-bound with fn_803E6B88(self, rec, 1)
extern "C" void fn_803E6A1C(FontObj* self, FontRec20* rec) {
    FontElem14* p = FFind((FontElem14*)self->f14, (FontElem14*)((char*)self->f14 + self->f18 * 0x14), rec->k);
    FontElem14* end = (FontElem14*)((char*)self->f14 + self->f18 * 0x14);
    unsigned char t5 = rec->k;
    FontRec20* target;
    if (p != end) {
        target = &p->val;
    } else {
        FPush(self, FontElem14(t5, FontRecDef()));
        target = &((FontElem14*)((char*)self->f14 + (self->f18 - 1) * 0x14))->val;
    }
    *(long*)target = *(long*)rec;
    ((long*)target)[1] = ((long*)rec)[1];
    ((unsigned char*)target)[8] = rec->k;
    ((long*)target)[3] = ((long*)rec)[3];
    fn_803E6B88(self, rec, 1);
}

// 0x803E6B88: (re)bind slot rec->k to the object whose bounds (fn_803C9A00) contain the record position, and send
// the record to every object from the top of the stack down (fn_803D23CC) until one takes it, an entry with the
// flag byte set is passed, or fn_803D3874 says so. The slot's old owner is released (fn_803D2964) and the new
// one entered (fn_803D2778). Returns the result of the last fn_803D23CC (arg2 is passed through to it).
// NONMATCHING: 98.1% the original compares the reverse iterator inline (see fn_803E65EC); logic verified
extern "C" long fn_803E6B88(FontObj* self, FontRec20* rec, long arg2) {
    Idx4 sc, s8;
    FontBlob bA, bC, bB, bD;
    long r22 = 1;
    long r23 = 1;
    long var5 = 0;
    if (self->flag20 == 0 || self->v.size == 0) var5 = 1;
    if (var5 == 0) {
        sc.v = rec->k;
        if (fn_803E812C(self, &sc.v) != 0) r23 = 0;
    }
    if (r23 == 0) {
        s8.v = rec->k;
        if (fn_803E7D68(self, &s8.v) != 0) r22 = 0;
    }
    if (r22 != 0) return 0;
    FontSlot* slot = &self->slots[rec->k];
    slot->s = rec->s;
    slot->t = rec->t;
    r22 = 0;
    short bounds[4];
    bounds[0] = 0; bounds[1] = 0; bounds[2] = 0; bounds[3] = 0;
    for (FontRIter it = FRbegin(self); it != FRend(self); ++it) {
        FontEntry& e = *it;
        void* obj = e.obj;
        unsigned char r23b = e.flag;
        if (fn_803CA178(obj) != 0) {
            FontRec20 r;
            r.a = rec->a;
            r.s = rec->s;
            r.t = rec->t;
            r.k = rec->k;
            r.c = rec->c;
            fn_803D2D3C(obj, &r);
            fn_803C9A00(obj, bounds, 0);
            long r4 = 0;
            long r5 = 0;
            long r3 = 0;
            if (r.s >= bounds[0] && r.s <= bounds[1]) r3 = 1;
            if (r3 != 0 && r.t >= bounds[2]) r5 = 1;
            if (r5 != 0 && r.t <= bounds[3]) r4 = 1;
            if (r4 != 0) {
                if (obj != slot->obj) {
                    if (slot->obj != 0) {
                        FONT_BLOB_INIT(bA);
                        fn_803D2964(slot->obj, &r, &bA);
                        FontBlob* bpA = &bA;
                        FONT_BLOB_DONE(bpA);
                    }
                    slot->obj = obj;
                    FONT_BLOB_INIT(bC);
                    fn_803D2778(slot->obj, &r, &bC);
                    FontBlob* bpC = &bC;
                    FONT_BLOB_DONE(bpC);
                }
            } else if (slot->obj == obj) {
                FONT_BLOB_INIT(bB);
                fn_803D2964(slot->obj, &r, &bB);
                slot->obj = 0;
                FontBlob* bpB = &bB;
                FONT_BLOB_DONE(bpB);
            }
            FONT_BLOB_INIT(bD);
            r22 = fn_803D23CC(obj, &r, &bD, arg2);
            FontBlob* bpD = &bD;
            FONT_BLOB_DONE(bpD);
        }
        if (r22 != 0 || r23b != 0 || fn_803D3874(obj) != 0) break;
    }
    return r22;
}

// 0x803E7030: release the object bound to slot rec->k: fn_803D2D3C and fn_803D2964 are called for it with a copy of
// the record, then the slot's owner is cleared. Returns the result of fn_803D2964 (0 when the slot was empty or
// not valid).
extern "C" long fn_803E7030(FontObj* self, FontRec20* rec) {
    Idx4 sc, s8;
    long r30 = 1;
    long r31 = 1;
    if (self->v.size != 0) {
        sc.v = rec->k;
        if (fn_803E812C(self, &sc.v) != 0) r31 = 0;
    }
    if (r31 == 0) {
        s8.v = rec->k;
        if (fn_803E7D68(self, &s8.v) != 0) r30 = 0;
    }
    if (r30 != 0) return 0;
    unsigned char kk = rec->k;
    FontSlot* slot = &self->slots[kk];
    long r29 = 0;
    if (slot->obj != 0) {
        FontRec20 r;
        FontBlob b;
        r.a = rec->a;
        r.s = rec->s;
        r.t = rec->t;
        r.k = kk;
        r.c = rec->c;
        fn_803D2D3C(slot->obj, &r);
        FONT_BLOB_INIT(b);
        r29 = fn_803D2964(slot->obj, &r, &b);
        slot->obj = 0;
        FontBlob* bp = &b;
        FONT_BLOB_DONE(bp);
    }
    return r29;
}

// ---- From here on the original code was compiled WITHOUT optimisation (-O0: every temporary lives in the frame,
// r31 is a frame pointer, only the parameters stay in registers, bl _savegpr_N / separate stw): this is another
// translation unit (the vector-based update code and the MSL vector member instantiations, 0x803E71C4-0x803E9xxx).
// The helper functions below model the inline layers of that build (each inlined call keeps its return value and
// parameter copies in the frame); they are what reproduces the long stw/lwz chains of the original.
#pragma optimization_level 0

struct FObj { char pad[0x58]; unsigned char act; char pad2[0x0f]; long cnt; };   // +0x58 active flag, +0x68 remaining count
struct FTbl {                             // the manager singleton (global pointer lbl_8054EB10): +0x80 the object list
    char pad[0x80]; long list;
    inline long L1() { return (long)&list; }
    inline long L2() { return L1(); }
    static inline FTbl* G1() { return (FTbl*)lbl_8054EB10; }
    static inline FTbl* G2() { return G1(); }
    static inline FTbl* G3() { return (FTbl*)G2(); }
};
inline long FCnt1(FObj* o) { return o->cnt; }
inline long FCnt2(FObj* o) { return FCnt1(o); }
inline unsigned char FAct(FObj* o) { return o->act; }
inline long FSize(FontVec8* v) { return v->size; }
inline FontEntry* FBeg(FontVec8* v) { return v->data; }
inline FontEntry* FEnd(FontVec8* v) { return v->data + v->size; }
inline void FAssign(FontVec8* t, FontEntry* first, FontEntry* last) {
    Tg tg; tg.v = 0;
    fn_803E7668((VecU*)t, (E8*)first, (E8*)last, tg);
}
inline FontVec8& FVecSet(FontVec8* t, FontVec8& x) {          // vector::operator=
    if (t != &x) { FAssign(t, FBeg(&x), FEnd(&x)); }
    return *t;
}
inline FontEntry& FAt(FontVec8* v, long i) { return v->data[i]; }
inline char* FData14(FontObj* s) { return (char*)s->f14; }
inline char* FEnd14(FontObj* s) { return (char*)s->f14 + s->f18 * 0x14; }
struct FIter {                            // iterator wrapper of the 0x14-byte element vector
    char* p;
    FIter(char* q) { p = q; }
    char* B1() { return p; }
    char* B2() { return (char*)B1(); }
    char* B3() { return (char*)B2(); }
};
inline bool FEq(char* a, char* b) { return a == b; }
inline bool FNe(char* a, char* b) { return !FEq(a, b); }
inline char* FDeref(char* a) { return a; }

// 0x803E71C4: advance the stack of objects by `arg1` ticks: the step is limited by the smallest remaining count
// (field 0x68 of the objects of the list at lbl_8054EB10+0x80, when above 1), the sub-vector (self+0x64) is
// refreshed from the main one (vector assignment), every active object (byte 0x58) is ticked in steps (slot 0x48),
// finished (fn_803D364C) and notified (slot 0x5c), and finally the slot records (0x14-byte elements at +0x14) are
// re-bound.
// NONMATCHING: 94.7% logic complete (verified block by block); missing: the empty-allocator copy before the vector assign, three of the four
// `return *this` temporaries of the inlined vector::operator=, one named `this` temporary in the iterator chains
extern "C" void fn_803E71C4(FontObj* self, long arg1) {
    long lim = arg1;
    long rem = arg1;
    long fc = FTbl::G3()->L2();
    long i = 0;
    while (i < fn_803AA370(fc)) {
        long f4 = FCnt2((FObj*)fn_803AA378(fc, i));
        if (f4 > 1) {
            f4 = f4 - 1;
            if (f4 < lim) lim = f4;
        }
        i = i + 1;
    }
    long step = lim;
    long count = FSize(&self->v);
    FVecSet(&self->sub, self->v);
    while (rem > 0) {
        for (long e8 = self->f0C; e8 < count; e8 = e8 + 1) {
            if (FAct((FObj*)FAt(&self->sub, e8).obj)) ((FontV*)FAt(&self->sub, e8).obj)->s16(step, 0);
        }
        rem = rem - step;
        if (rem < lim) step = rem;
    }
    for (long e4 = self->f0C; e4 < count; e4 = e4 + 1) {
        if (FAct((FObj*)FAt(&self->sub, e4).obj)) fn_803D364C(FAt(&self->sub, e4).obj, arg1);
    }
    for (long e0 = self->f0C; e0 < count; e0 = e0 + 1) {
        if (FAct((FObj*)FAt(&self->sub, e0).obj)) ((FontVl*)FAt(&self->sub, e0).obj)->s21(arg1);
    }
    char* dc = FIter(FData14(self)).B3();
    while (FNe(dc, FIter(FEnd14(self)).B3())) {
        fn_803E6B88(self, (FontRec20*)(FDeref(dc) + 4), 0);
        dc = dc + 0x14;
    }
}

// vector<E8> helpers of fn_803E7668 (MSL: distance, capacity reference, min by reference, copy, placement construct)
struct Al { char b; };                    // empty MSL tag object (iterator category / allocator): copied by value
inline void* operator new(unsigned long, void* p) { return p; }
struct Alloc { void construct(E8* p, const E8& x) { new (p) E8(x); } };
inline long D1(E8* a, E8* b) { return b - a; }
inline long D2(E8* a, E8* b) { return (long)D1(a, b); }
inline long D3(E8* a, E8* b) { return (long)D2(a, b); }
inline unsigned long* CapP(VecU* v) { return &v->cap; }
inline Alloc* AllocOf(VecU* v) { return (Alloc*)&v->cap; }
inline const unsigned long& MinR1(const unsigned long& a, const unsigned long& b) { return (a < b) ? a : b; }
inline const unsigned long& MinR(const unsigned long& a, const unsigned long& b) { return MinR1(a, b); }
inline E8* Copy1(E8* first, E8* last, E8* dst) {
    while (first < last) {
        *dst = *first;
        first++; dst++;
    }
    return dst;
}
inline E8* Copy2(E8* first, E8* last, E8* dst) { return (E8*)Copy1(first, last, dst); }

// 0x803E7668: vector<E8>::assign(first, last) (forward iterators): n = last - first; when n exceeds the capacity the
// storage is regrown (fn_803E892C recommends the size, fn_803E8AC4 reallocates) and all of [first,last) is
// constructed at the end; otherwise min(size,n) elements are assigned over the existing ones and the size is
// reduced to n, or the remaining tail [first+size, last) is constructed at the end. The tag argument is unused.
// NONMATCHING: 98.7% logic complete (verified block by block); frame slots of the MSL inline temporaries differ; one parameter copy (last) of the inlined copy is missing
extern "C" void fn_803E7668(VecU* self, E8* first, E8* last, Tg tag) {
    Al a0; Al a1(a0);
    long u0, u1, u2, u3;                  // (unused locals: the -O0 build keeps every inline temporary in the frame)
    unsigned long n = D3(first, last);
    long r;
    if (n > *CapP(self)) {
        unsigned long need = n - *CapP(self);
        Tg t30 = {0}; Tg t2c = t30;
        r = fn_803E892C(self, need);
        Tg t9 = {0}; Tg t8 = t9;
        if (t8.v == 0) goto pathA;
    }
    {
    E8* mid = first;
    unsigned long m = MinR(self->size, n);
    Al a2; Al a3(a2);
    mid = mid + m;
    Copy2(first, mid, self->data);
    if (n < self->size) {
        unsigned long k = self->size - n;
        Tg t20 = {0}; Tg t1c = t20;
        self->size = self->size - k;
    } else if (self->size < n) {
        E8* ac = mid;
        Tg t18 = {0}; Tg t14 = t18;
        E8* s2 = ac;
        E8* d2 = self->data + self->size;
        while (s2 != last) {
            AllocOf(self)->construct(d2, *s2);
            s2++; d2++;
            self->size = self->size + 1;
        }
    }
    }
    goto done;
pathA:
    {
    fn_803E8AC4(self, n, r);
    Tg t10 = {0}; Tg t0c = t10;
    E8* s = first;
    E8* d = self->data + self->size;
    while (s != last) {
        AllocOf(self)->construct(d, *s);
        s++; d++;
        self->size = self->size + 1;
    }
    }
done:;
}

// 0x803E7A5C: reset the current index to the last entry whose flag byte (+4) is set (0 if none)
extern "C" void fn_803E7A5C(FontObj* self) {
    self->f0C = 0;
    long n = self->v.size;
    long i = n - 1;
    for (; i >= 0; i--) {
        FontEntry* e = self->v.data + i;
        if (e->flag != 0) { self->f0C = i; break; }
    }
}
