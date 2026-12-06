// Magma handler family (packet D0750, speed mode = default "magma" profile, no extra header).
// Factories: allocate a 12-byte ref-counted object (pool or new hook), set its vptr chain, store it into the
// holder and bump the refcount. Setters: call a virtual getter on the source (slot 0x28) and copy a value or
// fall back to a Magma default.

extern "C" {
void* fn_80400B98(void* pool, void* src);          // pool allocator path (returns the new object)
}

extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497400[], lbl_804973CC[], lbl_80499054[];
extern unsigned char lbl_8053F428[16], lbl_8053F40C[16], lbl_805403B0[16];   // pool objects, flag byte at +8
extern void* (*lbl_8054DA18)(unsigned long size, long flags);                // Magma new hook
extern float lbl_80549190[4];                      // default vector
extern unsigned char lbl_8055128C;                 // default flag byte
extern unsigned long lbl_8054EE78;                 // default word
extern unsigned long lbl_8054EE74;                 // default packed pair of signed bytes

// source object: virtual getter at slot 0x28 (index 8) returns a pointer to the value, or 0
struct Src {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();
    char pad0[0x40 - 4];
    unsigned char b40;
    char pad1[0x44 - 0x41];
    unsigned long w44, w48, w4c, w50, w54;
    signed char b58, b59;
};

// the object allocated by the factories (12 bytes)
struct RefObj {
    unsigned long vp;
    long refs;
    union { unsigned long w8; unsigned char b8; short s8[2]; };
};

// flag byte at 0x40 (bits 7..5 used, MSB-first bitfields)
struct Bits40 { unsigned char b7:1; unsigned char b6:1; unsigned char b5:1; unsigned char rest:5; };

// holder written by the factories (ptr at 0) and by the setters (0x30..0x59)
struct HandlerRec {
    RefObj* ptr;
    char pad0[0x30 - 4];
    float vec[4];
    Bits40 bits40;
    char pad1[0x44 - 0x41];
    unsigned long w44, w48, w4c, w50, w54;
    signed char b58, b59;
};

// 0x8040867C: factory, pool 8053F428, flag bit 7 of src->b40
extern "C" void fn_8040867C(HandlerRec* self, Src* src) {
    RefObj* o;
    if (lbl_8053F428[8]) o = (RefObj*)fn_80400B98(lbl_8053F428, src);
    else o = (RefObj*)lbl_8054DA18(12, 0);
    if (o) {
        unsigned char bit = (src->b40 >> 7) & 1;
        o->vp = (unsigned long)lbl_80497488;
        o->refs = 0;
        o->vp = (unsigned long)lbl_8049C9E0;
        o->vp = (unsigned long)lbl_80497400;
        o->b8 = bit;
    }
    self->ptr = o;
    if (o) o->refs++;
}

// 0x80408738: factory, pool 8053F428, flag bit 6
extern "C" void fn_80408738(HandlerRec* self, Src* src) {
    RefObj* o;
    if (lbl_8053F428[8]) o = (RefObj*)fn_80400B98(lbl_8053F428, src);
    else o = (RefObj*)lbl_8054DA18(12, 0);
    if (o) {
        unsigned char bit = (src->b40 >> 6) & 1;
        o->vp = (unsigned long)lbl_80497488;
        o->refs = 0;
        o->vp = (unsigned long)lbl_8049C9E0;
        o->vp = (unsigned long)lbl_80497400;
        o->b8 = bit;
    }
    self->ptr = o;
    if (o) o->refs++;
}

// 0x804087F4: factory, pool 8053F428, flag bit 5
extern "C" void fn_804087F4(HandlerRec* self, Src* src) {
    RefObj* o;
    if (lbl_8053F428[8]) o = (RefObj*)fn_80400B98(lbl_8053F428, src);
    else o = (RefObj*)lbl_8054DA18(12, 0);
    if (o) {
        unsigned char bit = (src->b40 >> 5) & 1;
        o->vp = (unsigned long)lbl_80497488;
        o->refs = 0;
        o->vp = (unsigned long)lbl_8049C9E0;
        o->vp = (unsigned long)lbl_80497400;
        o->b8 = bit;
    }
    self->ptr = o;
    if (o) o->refs++;
}

// 0x804088B0: factory, pool 8053F40C, word src->w44 into +8
extern "C" void fn_804088B0(HandlerRec* self, Src* src) {
    RefObj* o;
    if (lbl_8053F40C[8]) o = (RefObj*)fn_80400B98(lbl_8053F40C, src);
    else o = (RefObj*)lbl_8054DA18(12, 0);
    if (o) {
        o->vp = (unsigned long)lbl_80497488;
        o->refs = 0;
        o->vp = (unsigned long)lbl_8049C9E0;
        o->vp = (unsigned long)lbl_804973CC;
        o->w8 = src->w44;
    }
    self->ptr = o;
    if (o) o->refs++;
}

// 0x80408968: as above, word src->w48
extern "C" void fn_80408968(HandlerRec* self, Src* src) {
    RefObj* o;
    if (lbl_8053F40C[8]) o = (RefObj*)fn_80400B98(lbl_8053F40C, src);
    else o = (RefObj*)lbl_8054DA18(12, 0);
    if (o) {
        o->vp = (unsigned long)lbl_80497488;
        o->refs = 0;
        o->vp = (unsigned long)lbl_8049C9E0;
        o->vp = (unsigned long)lbl_804973CC;
        o->w8 = src->w48;
    }
    self->ptr = o;
    if (o) o->refs++;
}

// 0x80408A20: as above, word src->w4c
extern "C" void fn_80408A20(HandlerRec* self, Src* src) {
    RefObj* o;
    if (lbl_8053F40C[8]) o = (RefObj*)fn_80400B98(lbl_8053F40C, src);
    else o = (RefObj*)lbl_8054DA18(12, 0);
    if (o) {
        o->vp = (unsigned long)lbl_80497488;
        o->refs = 0;
        o->vp = (unsigned long)lbl_8049C9E0;
        o->vp = (unsigned long)lbl_804973CC;
        o->w8 = src->w4c;
    }
    self->ptr = o;
    if (o) o->refs++;
}

// 0x80408AD8: as above, word src->w50
extern "C" void fn_80408AD8(HandlerRec* self, Src* src) {
    RefObj* o;
    if (lbl_8053F40C[8]) o = (RefObj*)fn_80400B98(lbl_8053F40C, src);
    else o = (RefObj*)lbl_8054DA18(12, 0);
    if (o) {
        o->vp = (unsigned long)lbl_80497488;
        o->refs = 0;
        o->vp = (unsigned long)lbl_8049C9E0;
        o->vp = (unsigned long)lbl_804973CC;
        o->w8 = src->w50;
    }
    self->ptr = o;
    if (o) o->refs++;
}

// 0x80408B90: as above, word src->w54
extern "C" void fn_80408B90(HandlerRec* self, Src* src) {
    RefObj* o;
    if (lbl_8053F40C[8]) o = (RefObj*)fn_80400B98(lbl_8053F40C, src);
    else o = (RefObj*)lbl_8054DA18(12, 0);
    if (o) {
        o->vp = (unsigned long)lbl_80497488;
        o->refs = 0;
        o->vp = (unsigned long)lbl_8049C9E0;
        o->vp = (unsigned long)lbl_804973CC;
        o->w8 = src->w54;
    }
    self->ptr = o;
    if (o) o->refs++;
}

// 0x80408C48: factory, pool 805403B0, two signed bytes src->b58/b59 as shorts into +8/+A
extern "C" void fn_80408C48(HandlerRec* self, Src* src) {
    RefObj* o;
    if (lbl_805403B0[8]) o = (RefObj*)fn_80400B98(lbl_805403B0, src);
    else o = (RefObj*)lbl_8054DA18(12, 0);
    if (o) {
        short a = src->b58;
        short b = src->b59;
        o->vp = (unsigned long)lbl_80497488;
        o->refs = 0;
        o->vp = (unsigned long)lbl_8049C9E0;
        o->vp = (unsigned long)lbl_80499054;
        o->s8[0] = a;
        o->s8[1] = b;
    }
    self->ptr = o;
    if (o) o->refs++;
}

// 0x80408D10: copy a vec4 (0x30..0x3c) from the source, default lbl_80549190
extern "C" void fn_80408D10(HandlerRec* self, Src* src) {
    float* p = (float*)src->v8();
    if (!p) p = lbl_80549190;
    self->vec[0] = p[0];
    self->vec[1] = p[1];
    self->vec[2] = p[2];
    self->vec[3] = p[3];
}

// 0x80408D7C: bit 7 of the flag byte from a source byte (default lbl_8055128C)
extern "C" void fn_80408D7C(HandlerRec* self, Src* src) {
    unsigned char* p = (unsigned char*)src->v8();
    unsigned char v;
    if (p == 0) { v = lbl_8055128C; } else { v = *p; }
    self->bits40.b7 = v;
}

// 0x80408DD8: bit 6
extern "C" void fn_80408DD8(HandlerRec* self, Src* src) {
    unsigned char* p = (unsigned char*)src->v8();
    unsigned char v;
    if (p == 0) { v = lbl_8055128C; } else { v = *p; }
    self->bits40.b6 = v;
}

// 0x80408E34: bit 5
extern "C" void fn_80408E34(HandlerRec* self, Src* src) {
    unsigned char* p = (unsigned char*)src->v8();
    unsigned char v;
    if (p == 0) { v = lbl_8055128C; } else { v = *p; }
    self->bits40.b5 = v;
}

// 0x80408E90: word at 0x44, default lbl_8054EE78
extern "C" void fn_80408E90(HandlerRec* self, Src* src) {
    unsigned long* p = (unsigned long*)src->v8();
    unsigned long v;
    if (p == 0) { v = lbl_8054EE78; } else { v = *p; }
    self->w44 = v;
}

// 0x80408EE4: word at 0x48, default lbl_8054EE78
extern "C" void fn_80408EE4(HandlerRec* self, Src* src) {
    unsigned long* p = (unsigned long*)src->v8();
    unsigned long v;
    if (p == 0) { v = lbl_8054EE78; } else { v = *p; }
    self->w48 = v;
}

// 0x80408F38: word at 0x4c, default lbl_8054EE78
extern "C" void fn_80408F38(HandlerRec* self, Src* src) {
    unsigned long* p = (unsigned long*)src->v8();
    unsigned long v;
    if (p == 0) { v = lbl_8054EE78; } else { v = *p; }
    self->w4c = v;
}

// 0x80408F8C: word at 0x50, default lbl_8054EE78
extern "C" void fn_80408F8C(HandlerRec* self, Src* src) {
    unsigned long* p = (unsigned long*)src->v8();
    unsigned long v;
    if (p == 0) { v = lbl_8054EE78; } else { v = *p; }
    self->w50 = v;
}

// 0x80408FE0: word at 0x54, default lbl_8054EE78
extern "C" void fn_80408FE0(HandlerRec* self, Src* src) {
    unsigned long* p = (unsigned long*)src->v8();
    unsigned long v;
    if (p == 0) { v = lbl_8054EE78; } else { v = *p; }
    self->w54 = v;
}

// 0x80409034: two signed bytes at 0x58/0x59 from a word (default lbl_8054EE74), big-endian halfwords
extern "C" void fn_80409034(HandlerRec* self, Src* src) {
    unsigned long* p = (unsigned long*)src->v8();
    unsigned long tmp;
    if (p == 0) { tmp = lbl_8054EE74; } else { tmp = *p; }
    short* h = (short*)&tmp;
    self->b58 = (signed char)h[0];
    self->b59 = (signed char)h[1];
}
