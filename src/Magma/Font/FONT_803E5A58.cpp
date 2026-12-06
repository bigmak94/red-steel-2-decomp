// Magma font/glyph-table object (packet D0703): init and table helpers. Speed mode = the default "magma" profile.

struct FontTable {                        // 8-byte table entries at +0x2C (7 inline) and +0x64 (sub-object)
    short a; short b; long c;
};

struct FontRec20 {                        // 0x20-0x2F: record passed to fn_803D2D3C / fn_803D23CC
    long a; short s; short t; unsigned char k; unsigned char pad[3]; long c;
};
struct FontBlob {                         // 0x30-0x43: object built by fn_803D14F0 (flags at 0x42)
    char pad[0xc]; long c; unsigned char b10, b11, flags, pad2;
};
struct FontCtx {                          // 0x18-0x1D: argument block for fn_803E8BFC
    void* obj; unsigned char r30; signed char arg3;
};

struct FontObj {
    void* data0;                          // 0x00 vector: data
    long  size4;                          // 0x04
    long  count8;                         // 0x08
    long  f0C;                            // 0x0C
    unsigned char flag10;                 // 0x10
    unsigned char flag11;                 // 0x11
    long  f14, f18, f1C;                  // 0x14..0x1C
    unsigned char flag20;                 // 0x20
    unsigned char flag21;                 // 0x21
    unsigned char flag22;                 // 0x22
    short s24, s26;                       // 0x24, 0x26
    long  f28;                            // 0x28
    char  inl[0x40];                      // 0x2C..0x6B: inline entries and sub-object
};


// Prototypes of unnamed / other-TU functions used in this file
extern "C" {
long fn_803E7030(char* self, FontRec20* rec);
void fn_803E8670(void* self, long n);     // vector reserve (unnamed)
void fn_803E82E0(void* self, long n);     // vector reserve (unnamed)
long fn_803E812C(void* self, unsigned char* k);
long fn_803E7D68(void* self, unsigned char* k);
void fn_803E8BFC(void* self, void* ent, FontCtx* ctx, unsigned char* out);
void fn_803D2E94(long v);
void fn_803D3028(long v, void* obj);
void fn_803D2DDC(void* obj);
void fn_803C9874(void* obj, long a, long b, long c);
void fn_803D2D3C(void* obj, FontRec20* r);
void fn_803D14F0(FontBlob* b);
void fn_803D14E4(void* p);
long fn_803D23CC(void* obj, FontRec20* r, FontBlob* b, long c);
void fn_803A0DE0(FontBlob* b, long c);
long fn_803CA178(long v);
long fn_803D18B4(long obj, FontRec20* r, FontBlob* b);
long fn_803D1CD4(long obj, FontRec20* r, FontBlob* b);
long fn_803D3874(long v);
void fn_803D2C60(void* obj, void* rec);
long fn_803E6B88(char* self, FontRec20* rec, long c);
void fn_803E8194(void* self, void* rec, unsigned char* out);
void fn_803E7668(char* self, char* first, char* last, unsigned char* unused);
long fn_803D2964(long obj, FontRec20* r, FontBlob* b);
void fn_803C9A00(long obj, short* bounds, long c);
long fn_803D2778(long obj, FontRec20* r, FontBlob* b);
void fn_803E8B80(void* self, void* ent, unsigned char* out);
void fn_803D3330(long obj, void* rec);
void fn_803E7A5C(char* self);
long fn_803E892C(void* self, long n);
void fn_803E8AC4(void* self, long n, long m);
long fn_803AA370(long fc);
void* fn_803AA378(long fc, long i);
void fn_803D364C(void* obj, long arg1);
}
// Magma virtual slot of an object at byte offset `off` of its vtable (CodeWarrior: lwz r12,off(vptr))
#define FONT_VFN(o, off) (((void**)(*(void***)(o)))[(off) / 4])
extern void* lbl_8054EB28;                 // global: the render-state object (pointer)
extern void* lbl_8054ECE0;                 // global: the GX/draw object (pointer)
extern float lbl_805511D8[2];              // global: float pair (x, y)
struct FontEnt14 {
    long key; long a4; short s8; short sA; unsigned char bC; unsigned char pad[3]; long l10;
};
extern long lbl_8054EB10;                  // global: Magma class-table base (pointer value)

// 0x803E5A58-0x803E5A6C: empty bodies (blr)
extern "C" void fn_803E5A58() {}
extern "C" void fn_803E5A5C() {}
extern "C" void fn_803E5A60() {}
extern "C" void fn_803E5A64() {}
extern "C" void fn_803E5A68() {}
extern "C" void fn_803E5A6C() {}

// 0x803E5A70: construct the object (7 inline 8-byte entries set to {-1,-1,0}, two vectors reserved to 10 / 8)
// NONMATCHING: 59.0% entry loop not unrolled as in the original; register use differs
extern "C" FontObj* fn_803E5A70(FontObj* self, unsigned char a1, unsigned char a2) {
    self->data0 = 0;
    self->size4 = 0;
    self->count8 = 0;
    self->f0C = 0;
    self->flag10 = a2;
    self->flag11 = a1;
    self->f14 = 0;
    self->f18 = 0;
    self->f1C = 0;
    self->flag21 = 0;
    self->flag22 = 0;
    self->f28 = 0;
    self->s24 = -1;
    self->s26 = -1;
    char* p = (char*)self + 0x2c;
    char* end = (char*)self + 0x64;
    while (p != end) {
        *(short*)p = 0;
        *(short*)(p + 2) = 0;
        *(long*)(p + 4) = 0;
        *(short*)p = -1;
        *(short*)(p + 2) = -1;
        p += 8;
    }
    *(long*)((char*)self + 0x64) = 0;
    *(long*)((char*)self + 0x68) = 0;
    *(long*)((char*)self + 0x6c) = 0;
    self->flag21 = self->flag21 | 1;
    if ((unsigned long)self->count8 < 0xa) fn_803E8670(self, 0xa);
    if ((unsigned long)*(long*)((char*)self + 0x6c) < 0xa) fn_803E8670((char*)self + 0x64, 0xa);
    if ((unsigned long)self->f1C < 8) fn_803E82E0((char*)self + 0x14, 8);
    self->flag20 = 1;
    return self;
}

// 0x803E5B94: walk the 8-byte entry table of the object (entries at data + i*8, flag byte at +5),
// notify the Magma object arg1 for entries in range, then build the 8 per-slot records (+0x24 table)
// NONMATCHING: 74.7% stack/register layout and the flag bit sequence differ
extern "C" void fn_803E5B94(char* self, void* obj, long arg2, signed char arg3) {
    long count = *(long*)(self + 4);
    long r29 = count;
    while (r29 > 0 && arg3 < *(signed char*)(*(char**)self + (r29 - 1) * 8 + 5)) r29--;
    long r30 = 1;
    if (arg2 == 0 && count != 0) r30 = 0;
    if (self[0x10]) {
        if (r30) {
            for (long i = r29 - 1; i >= *(long*)(self + 0xc); i--) fn_803D2E94(*(long*)(*(char**)self + i * 8));
        } else {
            for (long i = r29 - 1; i >= *(long*)(self + 0xc); i--) fn_803D3028(*(long*)(*(char**)self + i * 8), obj);
        }
    }
    long c = *(long*)(self + 0xc);
    if (r29 <= c && *(long*)(self + 4) != 0) *(long*)(self + 0xc) = c + 1;
    long var25 = 0;
    if (self[0x10]) {
        if (r29 > *(long*)(self + 0xc) || *(long*)(self + 4) == 0) var25 = 1;
    }
    FontCtx ctx;
    ctx.obj = obj;
    ctx.r30 = (unsigned char)r30;
    ctx.arg3 = arg3;
    unsigned char sp8 = 0;
    fn_803E8BFC(self, *(char**)self + r29 * 8, &ctx, &sp8);
    *((unsigned char*)obj + 0x58) = 1;
    if (r30 != 0 && r29 > *(long*)(self + 0xc)) *(long*)(self + 0xc) = r29;
    if (var25) fn_803D2DDC(obj);
    if (self[0x11]) {
        fn_803C9874(obj, 0, 0, 1);
        ((void (*)(void*, long, long))(*(void***)obj)[15])(obj, 1, 0);
    }
    for (unsigned long k = 0; k < 8; k++) {
        unsigned char sk = (unsigned char)k;
        if (fn_803E812C(self, &sk) != 0) {
            unsigned char sc = (unsigned char)k;
            if (fn_803E7D68(self, &sc) != 0) {
                FontRec20 r;
                FontBlob b;
                r.a = 0;
                r.s = *(short*)(self + 0x24 + k * 8);
                r.t = *(short*)(self + 0x26 + k * 8);
                r.k = (unsigned char)k;
                r.c = 0;
                fn_803D2D3C(obj, &r);
                fn_803D14F0(&b);
                b.c = 4;
                fn_803D14E4(&b.b10);
                fn_803D14E4(&b.b11);
                b.flags = b.flags & 0x40;
                fn_803D23CC(obj, &r, &b, 1);
                fn_803A0DE0(&b, 0);
            }
        }
    }
}

// 0x803E5EB0: walk the entries from the last one down to the level, release them (object notified, slots cleared)
// NONMATCHING: 67.2% register allocation and loop shape differ; logic from the asm
extern "C" void fn_803E5EB0(char* self, long arg1, signed char arg2, long arg3) {
    long r22 = arg1;
    long r26 = 0;
    for (;;) {
        long r25 = *(long*)(self + 4) - 1;
        while (r25 >= 0 && *(signed char*)(*(char**)self + r25 * 8 + 5) > arg2) r25--;
        if (r25 < 0) return;
        char* ent = *(char**)self + r25 * 8;
        long obj = *(long*)ent;
        unsigned char r28 = (unsigned char)ent[4];
        unsigned char s8 = 0;
        fn_803E8B80(self, ent, &s8);
        *((unsigned char*)obj + 0x58) = 0;
        unsigned char k = 0;
        do {
            unsigned char sk = k;
            if (fn_803E812C(self, &sk) != 0) {
                unsigned char sc = k;
                if (fn_803E7D68(self, &sc) != 0 && *(long*)(self + k * 8 + 0x28) == obj) {
                    FontRec20 rec;
                    rec.a = 0;
                    rec.s = 0;
                    rec.t = 0;
                    rec.k = k;
                    rec.c = 0;
                    fn_803E7030(self, &rec);
                    *(long*)(self + k * 8 + 0x28) = 0;
                }
            }
            k += 1;
        } while (k < 8);
        if (self[0x10] != 0 && arg3 == 0) fn_803D2E94(obj);
        if (r28 != 0) {
            r22 = 0;
            r26 = 1;
        } else if (self[0x10] != 0 && arg3 == 0) {
            long k2 = r25 - 1;
            while (k2 >= 0) {
                fn_803D3330(*(long*)(*(char**)self + k2 * 8), (void*)obj);
                if (*(unsigned char*)(*(char**)self + k2 * 8 + 4) == 0) {
                    k2--;
                } else {
                    break;
                }
            }
        }
        if (r22 != 0) continue;
        fn_803E7A5C(self);
        if (r26 != 0) {
            long k3 = *(long*)(self + 0xc);
            long off = k3 * 8;
            while (k3 < r25) {
                if (self[0x11] != 0) {
                    fn_803C9874((void*)*(long*)(*(char**)self + off), 0, arg3 == 0 ? 1 : 0, 1);
                    void* o = (void*)*(long*)(*(char**)self + off);
                    ((void (*)(void*, long, long))FONT_VFN(o, 0x44))(o, 1, 0);
                }
                if (self[0x10] != 0 && arg3 == 0) fn_803D2DDC((void*)*(long*)(*(char**)self + off));
                k3 += 1;
                off += 8;
            }
        }
        if (*(long*)(self + 4) != 0) {
            unsigned char k4 = 0;
            char* rec = self + 0x24;
            do {
                unsigned char sk = k4;
                if (fn_803E812C(self, &sk) != 0) {
                    unsigned char sc = k4;
                    if (fn_803E7D68(self, &sc) != 0) {
                        FontRec20 r;
                        FontBlob b;
                        r.a = 0;
                        r.s = *(short*)rec;
                        r.t = *(short*)(rec + 2);
                        r.k = k4;
                        r.c = 0;
                        long last = *(long*)(*(char**)self + (*(long*)(self + 4)) * 8 - 8);
                        fn_803D2D3C((void*)last, &r);
                        fn_803D14F0(&b);
                        b.c = 4;
                        fn_803D14E4(&b.b10);
                        fn_803D14E4(&b.b11);
                        b.flags = b.flags & 0x40;
                        fn_803D23CC((void*)last, &r, &b, 1);
                        fn_803A0DE0(&b, 0);
                    }
                }
                rec += 8;
                k4 += 1;
            } while (k4 < 8);
        }
        return;
    }
}

// 0x803E6260: find the entry (8-byte, data + i*8: value at 0, valid byte at 4, level byte at 5) for a level
// NONMATCHING: 85.5% register use differs
extern "C" long fn_803E6260(char* self, long arg1, signed char arg2) {
    long count = *(long*)(self + 4);
    if (count == 0) return 0;
    if (arg1 != 0) {
        long i = *(long*)(self + 0xc);
        long off = i * 8;
        while (i >= 0 && (*(signed char*)(*(char**)self + off + 5) > arg2 || *(unsigned char*)(*(char**)self + off + 4) == 0)) {
            i--;
            off -= 8;
        }
        if (i >= 0 && *(unsigned char*)(*(char**)self + off + 4) != 0) return *(long*)(*(char**)self + off);
        return 0;
    }
    long i = count - 1;
    long off = i * 8;
    while (i >= 0 && *(signed char*)(*(char**)self + off + 5) > arg2) {
        i--;
        off -= 8;
    }
    if (i >= 0) return *(long*)(*(char**)self + off);
    return 0;
}

// 0x803E6348: refresh the render-state object from the font table (virtual calls on the entries)
// NONMATCHING: 83.7% register use differs
extern "C" void fn_803E6348(char* self, long arg_sp0) {
    ((void (*)(void*, long))FONT_VFN(lbl_8054ECE0, 0x24))(lbl_8054ECE0, 1);
    char* obj = (char*)lbl_8054EB28;
    *(float*)(obj + 0x13c) = lbl_805511D8[0];
    *(float*)(obj + 0x140) = lbl_805511D8[0];
    *(float*)(obj + 0x144) = lbl_805511D8[1];
    *(long*)(obj + (*(unsigned char*)(obj + 0xd8)) * 4 + 0xdc) = 0;
    *(long*)(obj + (*(unsigned char*)(obj + 0xd8)) * 4 + 0x10c) = 0;
    *(unsigned char*)(obj + 0x178) = 1;
    *(long*)(obj + 0x17c) = -1;
    *(unsigned char*)(obj + 0x180) = 0;
    *(long*)(obj + 0x184) = -1;
    *(long*)(obj + 0x188) = -1;
    long count = *(long*)(self + 4);
    long i = *(long*)(self + 0xc);
    long off = i * 8;
    while (i < *(long*)(self + 4)) {
        void* e = *(void**)(*(char**)self + off);
        void* o2 = ((void* (*)(void*))FONT_VFN(e, 0x28))(e);
        short s48 = ((short (*)(void*))FONT_VFN(o2, 0x48))(o2);
        *(short*)(obj + 0x9c) = ((short (*)(void*))FONT_VFN(o2, 0x44))(o2);
        *(short*)(obj + 0x9e) = s48;
        short s50 = ((short (*)(void*, void*))FONT_VFN(o2, 0x50))(o2, obj);
        *(short*)(obj + 0xa0) = ((short (*)(void*))FONT_VFN(o2, 0x4c))(o2);
        *(short*)(obj + 0xa2) = s50;
        ((void (*)(void*, void*))FONT_VFN(lbl_8054ECE0, 0x2c))(lbl_8054ECE0, obj);
        void* e2 = *(void**)(*(char**)self + off);
        ((void (*)(void*))FONT_VFN(e2, 0x4c))(e2);
        ((void (*)(void*))FONT_VFN(lbl_8054ECE0, 0x30))(lbl_8054ECE0);
        off += 8;
        i += 1;
    }
    if (count != 0) {
        void* last = *(void**)(*(char**)self + (count - 1) * 8);
        void* o3 = ((void* (*)(void*))FONT_VFN(last, 0x28))(last);
        short s48 = ((short (*)(void*))FONT_VFN(o3, 0x48))(o3);
        *(short*)(obj + 0x9c) = ((short (*)(void*))FONT_VFN(o3, 0x44))(o3);
        *(short*)(obj + 0x9e) = s48;
        *(short*)(obj + 0xa0) = 0;
        *(short*)(obj + 0xa2) = 0;
        ((void (*)(void*, void*))FONT_VFN(lbl_8054ECE0, 0x2c))(lbl_8054ECE0, obj);
        unsigned char k = 0;
        char* rec = self + 0x24;
        do {
            unsigned char sk = k;
            if (fn_803E7D68(self, &sk) != 0) {
                fn_803D2C60(*(void**)(*(char**)self + (count - 1) * 8), rec);
            }
            rec += 8;
            k += 1;
        } while (k < 8);
        ((void (*)(void*))FONT_VFN(lbl_8054ECE0, 0x30))(lbl_8054ECE0);
    }
    ((void (*)(void*))FONT_VFN(lbl_8054ECE0, 0x28))(lbl_8054ECE0);
}

// 0x803E65DC-0x803E65E8: empty bodies (blr)
extern "C" void fn_803E65DC() {}
extern "C" void fn_803E65E0() {}
extern "C" void fn_803E65E4() {}
extern "C" void fn_803E65E8() {}

// 0x803E65EC: add the record to the slot table and walk the entries back from the end, notifying the object
// NONMATCHING: 58.6% _savegpr/register layout differs (original saves r24-r31)
extern "C" long fn_803E65EC(char* self, FontRec20* rec) {
    long r26 = 1;
    long r27 = 1;
    if (*(long*)(self + 4) != 0) {
        unsigned char sc = rec->k;
        if (fn_803E812C(self, &sc) != 0) r27 = 0;
    }
    if (r27 == 0) {
        unsigned char s8 = rec->k;
        if (fn_803E7D68(self, &s8) != 0) r26 = 0;
    }
    if (r26 != 0) return 0;
    *(short*)(self + 0x24 + rec->k * 8) = rec->s;
    *(short*)(self + 0x26 + rec->k * 8) = rec->t;
    r26 = 0;
    char* end = *(char**)self + *(long*)(self + 4) * 8;
    while (end != *(char**)self) {
        char* ent = end - 8;
        long r28 = *(long*)ent;
        unsigned char r27b = (unsigned char)ent[4];
        if (fn_803CA178(r28) != 0) {
            FontRec20 r = *rec;
            FontBlob b;
            fn_803D2D3C((void*)r28, &r);
            fn_803D14F0(&b);
            b.c = 4;
            fn_803D14E4(&b.b10);
            fn_803D14E4(&b.b11);
            b.flags = b.flags & 0x40;
            r26 = fn_803D18B4(r28, &r, &b);
            fn_803A0DE0(&b, 0);
        }
        if (r26 == 0 && r27b == 0 && fn_803D3874(r28) == 0) {
            end -= 8;
        } else {
            break;
        }
    }
    return r26;
}

// 0x803E6804 (same as fn_803E65EC but calls fn_803D1CD4): add the record to the slot table and walk the entries back from the end, notifying the object
// NONMATCHING: 58.6% same as fn_803E65EC (calls fn_803D1CD4); same layout difference
extern "C" long fn_803E6804(char* self, FontRec20* rec) {
    long r26 = 1;
    long r27 = 1;
    if (*(long*)(self + 4) != 0) {
        unsigned char sc = rec->k;
        if (fn_803E812C(self, &sc) != 0) r27 = 0;
    }
    if (r27 == 0) {
        unsigned char s8 = rec->k;
        if (fn_803E7D68(self, &s8) != 0) r26 = 0;
    }
    if (r26 != 0) return 0;
    *(short*)(self + 0x24 + rec->k * 8) = rec->s;
    *(short*)(self + 0x26 + rec->k * 8) = rec->t;
    r26 = 0;
    char* end = *(char**)self + *(long*)(self + 4) * 8;
    while (end != *(char**)self) {
        char* ent = end - 8;
        long r28 = *(long*)ent;
        unsigned char r27b = (unsigned char)ent[4];
        if (fn_803CA178(r28) != 0) {
            FontRec20 r = *rec;
            FontBlob b;
            fn_803D2D3C((void*)r28, &r);
            fn_803D14F0(&b);
            b.c = 4;
            fn_803D14E4(&b.b10);
            fn_803D14E4(&b.b11);
            b.flags = b.flags & 0x40;
            r26 = fn_803D1CD4(r28, &r, &b);
            fn_803A0DE0(&b, 0);
        }
        if (r26 == 0 && r27b == 0 && fn_803D3874(r28) == 0) {
            end -= 8;
        } else {
            break;
        }
    }
    return r26;
}

// 0x803E6A1C: find or add a 0x14-byte entry keyed by the class byte (self+0x14 table, count 0x18, cap 0x1C), then fill it
// NONMATCHING: 69.5% table entry fresh-insert layout not verified against the asm
extern "C" void fn_803E6A1C(char* self, char* rec) {
    unsigned char t5 = (unsigned char)rec[8];
    char* arr = *(char**)(self + 0x14);
    unsigned long count = *(unsigned long*)(self + 0x18);
    FontEnt14* p = (FontEnt14*)arr;
    FontEnt14* end = (FontEnt14*)(arr + count * 0x14);
    while (p != end && !((unsigned char)p->key == t5)) p = (FontEnt14*)((char*)p + 0x14);
    char* target;
    if (p != end) {
        target = (char*)p + 4;
    } else {
        long sp10 = 0;
        short sp14 = 0, sp16 = 0;
        signed char sp18 = -1;
        long sp1c = 0, sp20 = t5, sp24 = 0;
        short sp28 = 0, sp2a = 0;
        unsigned char sp2c = 0xff;
        long sp30 = 0;
        if (count < *(unsigned long*)(self + 0x1c)) {
            FontEnt14* ne = (FontEnt14*)(arr + count * 0x14);
            if (ne != 0) {
                ne->key = t5;
                ne->a4 = sp24;
                ne->s8 = sp28;
                ne->sA = sp2a;
                ne->bC = sp2c;
                ne->l10 = sp30;
            }
            *(unsigned long*)(self + 0x18) = count + 1;
        } else {
            unsigned char sp8 = 0;
            fn_803E8194(self + 0x14, &sp20, &sp8);
        }
        target = *(char**)(self + 0x14) + (*(unsigned long*)(self + 0x18) - 1) * 0x14 + 4;
    }
    *(long*)(target + 0) = *(long*)(rec + 0);
    *(long*)(target + 4) = *(long*)(rec + 4);
    *(unsigned char*)(target + 8) = (unsigned char)rec[8];
    *(long*)(target + 0xc) = *(long*)(rec + 0xc);
    fn_803E6B88(self, (FontRec20*)rec, 1);
}

// 0x803E6B88: (re)bind the entry of a slot to the object whose bounds contain the record (bounds from fn_803C9A00)
// NONMATCHING: 59.6% register allocation and frame size differ
extern "C" long fn_803E6B88(char* self, FontRec20* rec, long arg2) {
    long r22 = 1;
    long r23 = 1;
    long var5 = 0;
    if (self[0x20] == 0 || *(long*)(self + 4) == 0) var5 = 1;
    if (var5 == 0) {
        unsigned char sc = rec->k;
        if (fn_803E812C(self, &sc) != 0) r23 = 0;
    }
    if (r23 == 0) {
        unsigned char s8 = rec->k;
        if (fn_803E7D68(self, &s8) != 0) r22 = 0;
    }
    if (r22 != 0) return 0;
    char* slot = self + rec->k * 8;
    *(short*)(slot + 0x24) = rec->s;
    *(short*)(slot + 0x26) = rec->t;
    r22 = 0;
    short bounds[4] = {0, 0, 0, 0};
    char* end = *(char**)self + *(long*)(self + 4) * 8;
    while (end != *(char**)self) {
        char* ent = end - 8;
        long obj = *(long*)ent;
        unsigned char r23b = (unsigned char)ent[4];
        if (fn_803CA178(obj) != 0) {
            FontRec20 r = *rec;
            fn_803D2D3C((void*)obj, &r);
            fn_803C9A00(obj, bounds, 0);
            long r4 = 0;
            long r5 = 0;
            long r3 = 0;
            if (rec->s >= bounds[0] && rec->s <= bounds[1]) r3 = 1;
            if (r3 != 0 && rec->t >= bounds[2]) r5 = 1;
            if (r5 != 0 && rec->t <= bounds[3]) r4 = 1;
            if (r4 != 0) {
                long old = *(long*)(slot + 0x28);
                if (obj != old) {
                    if (old != 0) {
                        FontBlob b;
                        fn_803D14F0(&b);
                        b.c = 4;
                        fn_803D14E4(&b.b10);
                        fn_803D14E4(&b.b11);
                        b.flags = b.flags & 0x40;
                        fn_803D2964(old, &r, &b);
                        fn_803A0DE0(&b, 0);
                    }
                    *(long*)(slot + 0x28) = obj;
                    FontBlob b2;
                    fn_803D14F0(&b2);
                    b2.c = 4;
                    fn_803D14E4(&b2.b10);
                    fn_803D14E4(&b2.b11);
                    b2.flags = b2.flags & 0x40;
                    fn_803D2778(*(long*)(slot + 0x28), &r, &b2);
                    fn_803A0DE0(&b2, 0);
                }
            } else if (*(long*)(slot + 0x28) == obj) {
                FontBlob b3;
                fn_803D14F0(&b3);
                b3.c = 4;
                fn_803D14E4(&b3.b10);
                fn_803D14E4(&b3.b11);
                b3.flags = b3.flags & 0x40;
                fn_803D2964(*(long*)(slot + 0x28), &r, &b3);
                *(long*)(slot + 0x28) = 0;
                fn_803A0DE0(&b3, 0);
            }
            FontBlob b4;
            fn_803D14F0(&b4);
            b4.c = 4;
            fn_803D14E4(&b4.b10);
            fn_803D14E4(&b4.b11);
            b4.flags = b4.flags & 0x40;
            r22 = fn_803D23CC((void*)obj, &r, &b4, arg2);
            fn_803A0DE0(&b4, 0);
        }
        if (r22 == 0 && r23b == 0 && fn_803D3874(obj) == 0) {
            end -= 8;
        } else {
            break;
        }
    }
    return r22;
}

// 0x803E7030: clear one slot (its object at slot+0x28, slot = self + k*8) and notify that object
// NONMATCHING: 68.4% register allocation and frame size differ
extern "C" long fn_803E7030(char* self, FontRec20* rec) {
    long r30 = 1;
    long r31 = 1;
    if (*(long*)(self + 4) != 0) {
        unsigned char sc = rec->k;
        if (fn_803E812C(self, &sc) != 0) r31 = 0;
    }
    if (r31 == 0) {
        unsigned char s8 = rec->k;
        if (fn_803E7D68(self, &s8) != 0) r30 = 0;
    }
    if (r30 != 0) return 0;
    char* slot = self + rec->k * 8;
    long r29 = 0;
    if (*(long*)(slot + 0x28) != 0) {
        long obj = *(long*)(slot + 0x28);
        FontRec20 r = *rec;
        FontBlob b;
        fn_803D2D3C((void*)obj, &r);
        fn_803D14F0(&b);
        b.c = 4;
        fn_803D14E4(&b.b10);
        fn_803D14E4(&b.b11);
        b.flags = b.flags & 0x40;
        r29 = fn_803D2964(obj, &r, &b);
        *(long*)(slot + 0x28) = 0;
        fn_803A0DE0(&b, 0);
    }
    return r29;
}

// 0x803E71C4: update the sub-table (self+0x64) and the entries of the table at self+0x14 for a frame
// NONMATCHING: 27.5% transliterated from the m2c draft; control flow not verified against the asm
extern "C" void fn_803E71C4(char* self, long arg1) {
    long lim = arg1;
    long rem = arg1;
    long fc = lbl_8054EB10 + 0x80;
    long i = 0;
    while (i < fn_803AA370(fc)) {
        char* o = (char*)fn_803AA378(fc, i);
        long f4 = *(long*)(o + 0x68);
        if (f4 > 1) {
            f4 = f4 - 1;
            if (f4 < lim) lim = f4;
        }
        i += 1;
    }
    long step = lim;
    long count = *(long*)(self + 4);
    unsigned char zero = 0;
    if (self + 0x64 != self) {
        fn_803E7668(self + 0x64, *(char**)self, *(char**)self + count * 8, &zero);
    }
    while (rem > 0) {
        long e8 = *(long*)(self + 0xc);
        while (e8 < count) {
            char* ent = *(char**)(self + 0x64) + e8 * 8;
            char* obj = *(char**)ent;
            if (obj[0x58] != 0) {
                void* o2 = *(void**)(*(char**)(self + 0x64) + e8 * 8);
                ((void (*)(void*, long, long))FONT_VFN(o2, 0x48))(o2, step, 0);
            }
            e8 += 1;
        }
        rem -= step;
        if (rem < lim) step = rem;
    }
    long e4 = *(long*)(self + 0xc);
    while (e4 < count) {
        char* obj = *(char**)(*(char**)(self + 0x64) + e4 * 8);
        if (obj[0x58] != 0) fn_803D364C(obj, arg1);
        e4 += 1;
    }
    long e0 = *(long*)(self + 0xc);
    while (e0 < count) {
        void* o3 = *(void**)(*(char**)(self + 0x64) + e0 * 8);
        if (((char*)o3)[0x58] != 0) ((void (*)(void*, long))FONT_VFN(o3, 0x5c))(o3, arg1);
        e0 += 1;
    }
    char* dc = *(char**)(self + 0x14);
    char* end = *(char**)(self + 0x14) + *(long*)(self + 0x18) * 0x14;
    while (dc != end) {
        fn_803E6B88(self, (FontRec20*)(dc + 4), 0);
        dc += 0x14;
    }
}

// 0x803E7668: range insert of 8-byte entries [first, last) into the table (grow via fn_803E892C / fn_803E8AC4)
// NONMATCHING: 26.3% vector range-insert control flow transliterated from the m2c draft, not verified
extern "C" void fn_803E7668(char* self, char* first, char* last, unsigned char* unused) {
    long nn = (last - first) / 8;
    long cap = *(long*)(self + 8);
    if ((unsigned long)nn <= (unsigned long)cap) {
        long sz = *(long*)(self + 4);
        long local_n = nn;
        long* pcnt = (unsigned long)sz < (unsigned long)nn ? (long*)(self + 4) : &local_n;
        long cnt = *pcnt;
        char* mid = first + cnt * 8;
        char* dst = *(char**)self;
        char* src = first;
        while (src < mid) {
            *(long*)dst = *(long*)src;
            *(unsigned char*)(dst + 4) = *(unsigned char*)(src + 4);
            *(unsigned char*)(dst + 5) = *(unsigned char*)(src + 5);
            src += 8;
            dst += 8;
        }
        if (sz > nn) {
            *(long*)(self + 4) = nn;
        } else if (sz < nn) {
            char* s = mid;
            char* d = *(char**)self + sz * 8;
            while (s != last) {
                *(long*)d = *(long*)s;
                *(unsigned char*)(d + 4) = *(unsigned char*)(s + 4);
                *(unsigned char*)(d + 5) = *(unsigned char*)(s + 5);
                s += 8;
                d += 8;
                *(long*)(self + 4) = *(long*)(self + 4) + 1;
            }
        }
        return;
    }
    fn_803E892C(self, nn - cap);
    fn_803E8AC4(self, nn, 0);
    char* d = *(char**)self + *(long*)(self + 4) * 8;
    char* s = first;
    while (s != last) {
        *(long*)d = *(long*)s;
        *(unsigned char*)(d + 4) = *(unsigned char*)(s + 4);
        *(unsigned char*)(d + 5) = *(unsigned char*)(s + 5);
        s += 8;
        d += 8;
        *(long*)(self + 4) = *(long*)(self + 4) + 1;
    }
}

// 0x803E7A5C: reset the current index to the last entry whose flag byte (+4) is set (0 if none)
// NONMATCHING: 20.3% loop shape differs from the original (frame of 5 saved registers)
extern "C" void fn_803E7A5C(char* self) {
    *(long*)(self + 0xc) = 0;
    long r29 = *(long*)(self + 4) - 1;
    while (r29 >= 0) {
        if (*(unsigned char*)(*(char**)self + r29 * 8 + 4) != 0) {
            *(long*)(self + 0xc) = r29;
            return;
        }
        r29 -= 1;
    }
}

