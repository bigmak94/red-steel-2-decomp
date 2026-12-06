// Magma widget group, packet D0683 (0x803D5FE8-0x803D6A10), speed mode (default "magma" profile, no include).
// Widget object fields used here: +0x50 pointer to a {data,size} pointer vector, +0x54 chain pointer (virtual
// slot 0x28 walks it), +0x23C sub-object, +0x244 sub-object, +0x250 flags byte (bit 0x40 = bool).

struct PtrVec { void** data; unsigned long size; unsigned long cap; };
struct Cnt { void* vt; long refs; unsigned char flag; };  // ref-counted object (refs at +4)
struct Holder { char pad[0x30]; PtrVec* vec; };
struct Vec16 { char* data; long size; };                // vector of 16-byte records

struct FlagByte { unsigned char a7:1; unsigned char a6:1; unsigned char rest:6; };

struct W {
    char pad0[0x50];
    PtrVec* vec50;        // 0x50
    void* chain54;        // 0x54
    char pad58[0x23c - 0x58];
    char sub23c[8];       // 0x23C
    char sub244[0xc];     // 0x244
    FlagByte fb;          // 0x250 (bit 0x40 = a6)
};

// virtual slots: byte offset 8 + 4*index (CodeWarrior vtables have 2 header words)
struct Slots {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();                                   // slot 0x28
};
struct Slots1 {
    virtual void v0();
    virtual void* v1(void*);                              // slot 0x0C
};

typedef long (Slots::*PmfOne)(void*);
struct PmfBlock { long w[3]; };                           // 12-byte pointer-to-member block

extern "C" {
void fn_803D14F0(void*);
void fn_803D14E4(void*);
void fn_803D1558(void*, void*, void*);
void fn_803D1CD4(void*, void*, void*);
void fn_803A0DE0(void*, long);
void fn_803D3944();
void fn_803D59A8(void*, long);
void fn_803DA28C(void*, void*);
void fn_802A5A10(void*);
void fn_804012E8(void*, long);
void fn_803D7074(void*, long);
void fn_803D6D64(void*, long, void*);
void fn_803D3D4C(void*, long);
void* fn_803B7A84(void*, void*);
void fn_803B7B5C(void*, void*, void*, long);
void fn_803B72F8(void*, long);
void fn_803B7350(void*, long);
void fn_803C9168(void*, long);
void fn_803A0930(void*, long);
long fn_80400FC8(void*, void*);
void fn_80400E64(void*, void*);
void* fn_80400B98();
void fn_803A12E0();
void* memmove(void*, const void*, unsigned long);
extern void* (*lbl_8054DA18)(unsigned long, unsigned long);
extern void (*lbl_8054DA1C)(void*);
extern char lbl_80543AB0[];
extern unsigned char lbl_8055128C, lbl_8054EE90;
extern void* lbl_805512B8, *lbl_80551280;
extern void* lbl_805512C0;
extern void* lbl_80551190;
extern unsigned long lbl_80544948[4];
extern unsigned char lbl_8053F428[], lbl_80540388[];
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497400[], lbl_80499020[], lbl_80543A18[];
}

// 0x803D5FE8: local record (init helpers, flag byte), walks the chain at +0x54, two helpers, then 5 nested
// null checks around the record's helper call
struct LocBits { unsigned char b7:1; unsigned char b6:1; unsigned char b5:1; unsigned char b4:1; unsigned char b3:1; unsigned char b2:1; unsigned char b1:1; unsigned char b0:1; };
struct Loc { char obj[0xc]; long n; unsigned char b10; unsigned char b11; LocBits bits; };
extern "C" void fn_803D5FE8(W* self, unsigned char* idx, void* a5, long d6) {
    Loc loc;
    fn_803D14F0(&loc);
    loc.n = 4;
    fn_803D14E4(&loc.b10);
    fn_803D14E4(&loc.b11);
    loc.bits.b7 = 0; loc.bits.b5 = 0; loc.bits.b4 = 0; loc.bits.b3 = 0; loc.bits.b2 = 0; loc.bits.b1 = 0; loc.bits.b0 = 0;
    loc.bits.b7 = 1;
    W* cur = self;
    for (;;) { void* p = cur->chain54; if (p == 0) break; cur = (W*)((Slots*)p)->v8(); }
    char* e = (char*)cur + (*idx) * 60;
    if (a5 && *(void**)(e + 0x64)) fn_803D1558(cur, e + 0x68, &loc);
    if (d6 && *(void**)(e + 0x7c)) fn_803D1CD4(cur, e + 0x80, &loc);
    Loc* lp = &loc;
    if (lp) { if (lp) { if (lp) { if (lp) { if (lp) { if (lp) {
        fn_803A0DE0(lp, 0);
    } } } } } }
}

// 0x803D613C: set flag bit 0x40 from the low bit of r4
extern "C" void fn_803D613C(W* self, unsigned char v) {
    self->fb.a6 = v;
}

// 0x803D614C: read flag bit 0x40
extern "C" unsigned long fn_803D614C(W* self) {
    return self->fb.a6;
}

struct Key { long w0; unsigned short h4; };
// 0x803D6158: compare two keys (long, then short when the long is zero)
extern "C" long fn_803D6158(void* x, Key* a, Key* b) {
    (void)x;
    if (a->w0 != b->w0) return 0;
    if (a->w0 == 0) { if (a->h4 != b->h4) return 0; }
    return 1;
}

// 0x803D6198: walks the vector at +0x50 from the back; each element's v1(lbl_805512C0) result gets the pointer-to-member
// call with arg; stops at the first nonzero call result
// NONMATCHING: 82.7% the iterator temporaries (one unused copy, a junk word read from the stack) and the register order differ
struct It6198 { void** junk; void** p; };
extern "C" void fn_803D6198(W* self, PmfBlock* src, void* arg) {
    PmfBlock pm = *src;
    PtrVec* v = self->vec50;
    if (!v) return;
    It6198 w;
    w.p = v->data + v->size;
    It6198 x = w;
    It6198 y = w;
    It6198 bg, bg2;
    void* a4 = lbl_805512C0;
    while ((bg.p = v->data, bg2 = bg, y.p != bg.p)) {
        y.junk = y.p - 1;
        Slots1* o = (Slots1*)*y.junk;
        long r = 0;
        if (o) r = (long)o->v1(a4);
        if (r) {
            if ((((Slots*)r)->*(*(PmfOne*)&pm))(arg)) return;
        }
        y.p = y.p - 1;
    }
}

// 0x803D62A4: fn_803D3944 when b is null, then fn_803DA28C(a,b), then reset via fn_803D59A8 when b is set
extern "C" void fn_803D62A4(W* self, void* a, void* b) {
    if (b == 0) fn_803D3944();
    fn_803DA28C(a, b);
    if (b != 0) fn_803D59A8(self, 0);
}

// 0x803D6310: out = h->vec[idx] and bump its refcount at +8
extern "C" void fn_803D6310(void** out, Holder* h, unsigned long idx) {
    void* p = h->vec->data[idx];
    *out = p;
    if (p) {
        long* r = (long*)((char*)p + 8);
        *r = *r + 1;
    }
}

// 0x803D633C: global pointer lbl_805512B8
extern "C" void* fn_803D633C() { return lbl_805512B8; }

// 0x803D6344: delete helper (self, del): deletes when del > 0
extern "C" void* fn_803D6344(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803D6388 / 0x803D6394: address of the static lbl_80543AB0
extern "C" void* fn_803D6388() { return lbl_80543AB0; }
extern "C" void* fn_803D6394() { return lbl_80543AB0; }

// 0x803D63A0: creates a ref-counted object (vtable chain, refs at +4, flag at +8) into *dst
extern "C" void fn_803D63A0(void** dst, W* src) {
    Cnt* o;
    if (lbl_8053F428[8]) o = (Cnt*)fn_80400B98();
    else o = (Cnt*)lbl_8054DA18(0xc, 0);
    if (o) {
        unsigned char fl = src->fb.a6;
        o->vt = lbl_80497488;
        o->refs = 0;
        o->vt = lbl_8049C9E0;
        o->vt = lbl_80497400;
        o->flag = fl;
    }
    *dst = o;
    if (o) o->refs = o->refs + 1;
}

// 0x803D645C: creates a sized record (vtables, refs, sub-object from fn_803B7A84) into *out
// NONMATCHING: 93.8% register assignment of the flag and object locals
extern "C" void fn_803D645C(void** out, W* a, Slots* it) {
    Cnt* o;
    unsigned char f;
    void* p = it->v8();
    if (p) f = *(unsigned char*)p; else f = lbl_8054EE90;
    if (lbl_80540388[8]) o = (Cnt*)fn_80400B98();
    else o = (Cnt*)lbl_8054DA18(0xc, 0);
    if (o) {
        unsigned char n = (f == 0xff) ? 8 : f;
        unsigned long size = n * 5 + 4;
        void* s = fn_803B7A84(a->sub23c, &size);
        o->vt = lbl_80497488;
        o->refs = 0;
        o->vt = lbl_8049C9E0;
        o->vt = lbl_80499020;
        ((void**)o)[2] = s;
    }
    *out = o;
    if (o) o->refs = o->refs + 1;
}

// 0x803D6580: flag bit 0x40 = low bit of the byte behind a virtual call (slot 0x28), or the default byte
// NONMATCHING: 94.6% branch sense of the null test (the target falls through to the default byte)
extern "C" void fn_803D6580(W* self, Slots* it) {
    void* p = it->v8();
    unsigned char b = p ? *(unsigned char*)p : lbl_8055128C;
    self->fb.a6 = b;
}

// 0x803D65DC: two virtual lookups for a size flag and a pointer, then fn_803B7B5C on the sub-object
// NONMATCHING: 91.0% the flag byte's branch sense (ternary) and the size local width differ
extern "C" void fn_803D65DC(W* self, Slots* a, Slots* it) {
    void* p1 = it->v8();
    unsigned char f = p1 ? *(unsigned char*)p1 : lbl_8054EE90;
    void* p2 = a->v8();
    Slots1* q = p2 ? *(Slots1**)p2 : (Slots1*)lbl_80551280;
    void* r5v = q ? q->v1(lbl_80551190) : 0;
    unsigned char n = (f == 0xff) ? 8 : f;
    unsigned long size = n * 5 + 4;
    fn_803B7B5C(self->sub23c, &size, r5v, 1);
}

// 0x803D66C4: teardown of the sub-objects, then fn_803C9168, then the delete helper (lbl_8054DA1C) when del > 0
extern "C" W* fn_803D66C4(W* self, short del) {
    if (self) {
        char* q = (char*)self + 0x244;
        if (q) fn_803A0930(q, 0);
        char* r = (char*)self + 0x23c;
        if (r) {
            fn_803B72F8(r + 4, -1);
            fn_803B7350(r, 0);
        }
        fn_803C9168(self, 0);
        if (del > 0) {
            if (self) {
                if (fn_80400FC8(lbl_80543A18, self)) fn_80400E64(lbl_80543A18, self);
                else lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// 0x803D679C: deleting destructor (nested null checks around the base dtor)
// NONMATCHING: 99.8% the inner null-check branches target a different block
extern "C" void* fn_803D679C(void* self, short del) {
    if (self) { if (self) { if (self) { if (self) { if (self) { if (self) { if (self) {
        fn_804012E8(self, 0);
    } } } } } } }
    if (del > 0) fn_802A5A10(self);
    return self;
}

// 0x803D6810: fn_803D7074(self,1) then fn_803D6D64(self,1,arg)
extern "C" void fn_803D6810(void* self, void* arg) {
    fn_803D7074(self, 1);
    fn_803D6D64(self, 1, arg);
}

extern "C" {
void* fn_803D689C(void* self, void* src);
PtrVec* fn_803D68CC(PtrVec* dst, PtrVec* src);
}

// 0x803D685C: copies one byte, then fn_803D689C on the advanced destination
extern "C" void* fn_803D685C(unsigned char* d, unsigned char* s) {
    *d = *s;
    fn_803D689C(d + 4, s + 4);
    return d;
}

// 0x803D689C: forwards the destination to fn_803D68CC (r3 kept as the return value)
extern "C" void* fn_803D689C(void* self, void* src) {
    fn_803D68CC((PtrVec*)self, (PtrVec*)src);
    return self;
}

// 0x803D68CC: copy-assign a {data,size,cap} pointer vector from another (length check, alloc, memmove)
// NONMATCHING: 78.3% the original keeps the byte count live across the memmove (r27) and recomputes n/size differently
extern "C" PtrVec* fn_803D68CC(PtrVec* dst, PtrVec* src) {
    dst->data = 0; dst->size = 0; dst->cap = 0;
    void** e;
    void** b = src->data;
    e = b + src->size;
    long bytes = (char*)e - (char*)b;
    long n = bytes / 4;
    if (n != 0) {
        if ((unsigned long)n > 0x3FFFFFFF) fn_803A12E0();
        dst->data = (void**)lbl_8054DA18((unsigned long)n * 4, lbl_80544948[0]);
        dst->cap = n;
        memmove(dst->data + dst->size, b, (e - b) * 4);
        dst->size += bytes / 4;
    }
    return dst;
}

// 0x803D69A0: returns its second argument
extern "C" void* fn_803D69A0(void* a, void* b) { (void)a; return b; }

// 0x803D69A8: drops n records from the end of a 16-byte-record vector (fn_803D3D4C(rec, -1) each)
extern "C" void fn_803D69A8(Vec16* v, long n) {
    char* p = v->data + v->size * 16;
    v->size -= n;
    while (n != 0) {
        p -= 0x10;
        fn_803D3D4C(p, -1);
        n--;
    }
}
