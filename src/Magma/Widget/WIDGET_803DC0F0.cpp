// Magma widget functions 0x803DC0F0-0x803DCE84 (packet D0692, speed mode = default "magma" profile).

extern char lbl_8053F380[];                        // pool object (flag byte at +8)
extern char lbl_805443B0[];                        // class descriptor (address only)
extern char lbl_8053F428[];                        // pool object (flag byte at +8)
extern char lbl_80540388[];                        // pool object (flag byte at +8)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_804972C8[], lbl_80499020[], lbl_80497400[];   // vtables
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook (size, flags)
extern void* lbl_8054EEA0;                         // fallback pointer cell (address used)
extern long lbl_80551190;                          // long value passed to a virtual call

extern "C" {
long fn_803A00FC(void* self, long id, void* ev);
long fn_803D7C98(void* self, unsigned char* b);
void fn_803D93F0(void* self);
void* fn_803D3C58(void* x, unsigned char* b);
void* fn_80400B98(void* pool);
void fn_802A5A10(void* p);
void* fn_803B7A84(void* c, void* key);
void fn_803B7A80(void* c, void* key, unsigned long v);
void fn_803B7F80(void* c, void* key, void* val);
void fn_803B7EB8(void* it, void* c);
void fn_803B7E7C(void* out, void* it);
long fn_803B7E8C(void* it);
void fn_803B7E74(void* it);
void* fn_803B7E68(void* it);
void fn_803B7F04(void* c);
void* fn_803C9F28(void* obj, void* key);
}

// virtual call through the vtable slot at byte offset off (offset as in the asm: lwz r12,off(r12))
#define VFN(obj, off) (*(void**)(*(char**)(obj) + (off)))

struct VecP { void** begin; unsigned long count; };

struct Widget {
    char p0[0x14];
    void* o14;                 // 0x14: child object (vtable)
    char p18[0x15];
    unsigned char b2d;         // 0x2d
    char p2e[2];
    VecP* vec30;               // 0x30: pointer to {begin, count}
    char p34[8];
    unsigned char b3c;         // 0x3c
    unsigned char b3d;         // 0x3d
    unsigned char b3e;         // 0x3e
    unsigned char b3f;         // 0x3f
    unsigned char b40;         // 0x40 (bit 0x80 = flag)
};

struct Arg2 { unsigned long w0; unsigned long w4; unsigned char b8; unsigned long wc; };

// event record built on the stack: 0x34 bytes at sp+0x38
struct Ev {
    unsigned long w0;          // 0x00
    unsigned long w4;          // 0x04
    unsigned short h8;         // 0x08
    unsigned short h10;        // 0x0a
    unsigned char b12;         // 0x0c
    unsigned long w16;         // 0x10
    long w20;                  // 0x14
    unsigned long w24[7];      // 0x18..0x33
};

struct RIt { void** e; void** c; };
struct RefB { void* vptr; unsigned long w4; unsigned char b8; };
struct RefW { void* vptr; unsigned long w4; unsigned long w8; };

// 0x803DC0F0: child dispatch with event 8 (loop slot 0x78, final slot 0x8C)
// NONMATCHING: 95.7% stack frame (original has one more dead iterator copy) and vtable register choice
extern "C" long fn_803DC0F0(Widget* self, Arg2* a2, void* a3) {
    Ev ev;
    ev.w0 = 0;
    ev.w4 = 0;
    ev.h8 = 0;
    ev.h10 = 0;
    ev.b12 = 0xff;
    ev.w16 = 0;
    ev.w20 = -1;
    ev.w24[0] = 0; ev.w24[1] = 0; ev.w24[2] = 0; ev.w24[3] = 0;
    ev.w24[4] = 0; ev.w24[5] = 0; ev.w24[6] = 0;
    ev.w4 = a2->w0;
    *(unsigned long*)&ev.h8 = a2->w4;
    ev.b12 = a2->b8;
    ev.w16 = a2->wc;
    long hit = 0;
    if (!fn_803A00FC(self, 8, &ev)) {
        if (self->vec30) {
            RIt a;
            a.c = self->vec30->begin + self->vec30->count;
            RIt it = a;
            RIt bg;
            bg.c = self->vec30->begin;
            RIt bg2 = bg;
            while (it.c != bg2.c) {
                it.e = it.c - 1;
                void* p = *it.e;
                hit = 0;
                if (((unsigned char*)p)[0xc]) {
                    if (((long (**)(void*, void*, void*))(*(void**)p))[0x78 / 4](p, self, a2)) hit = 1;
                }
                if (hit) break;
                it.c = it.c - 1;
                bg.c = self->vec30->begin;
                bg2 = bg;
            }
        }
    }
    hit = 0;
    if ((((unsigned char*)self->o14)[0x10] >> 7) & 1) {
        unsigned char t = a2->b8;
        if (fn_803D7C98(self, &t)) hit = 1;
    }
    if (hit) return ((long (*)(void*, void*, void*, void*))VFN(self->o14, 0x8c))(self->o14, self, a2, a3);
    return 0;
}

// 0x803DC2CC: child dispatch with event 9 (loop slot 0x7C, final slot 0x90)
// NONMATCHING: 95.7% stack frame (original has one more dead iterator copy) and vtable register choice
extern "C" long fn_803DC2CC(Widget* self, Arg2* a2, void* a3) {
    Ev ev;
    ev.w0 = 0;
    ev.w4 = 0;
    ev.h8 = 0;
    ev.h10 = 0;
    ev.b12 = 0xff;
    ev.w16 = 0;
    ev.w20 = -1;
    ev.w24[0] = 0; ev.w24[1] = 0; ev.w24[2] = 0; ev.w24[3] = 0;
    ev.w24[4] = 0; ev.w24[5] = 0; ev.w24[6] = 0;
    ev.w4 = a2->w0;
    *(unsigned long*)&ev.h8 = a2->w4;
    ev.b12 = a2->b8;
    ev.w16 = a2->wc;
    long hit = 0;
    if (!fn_803A00FC(self, 9, &ev)) {
        if (self->vec30) {
            RIt a;
            a.c = self->vec30->begin + self->vec30->count;
            RIt it = a;
            RIt bg;
            bg.c = self->vec30->begin;
            RIt bg2 = bg;
            while (it.c != bg2.c) {
                it.e = it.c - 1;
                void* p = *it.e;
                hit = 0;
                if (((unsigned char*)p)[0xc]) {
                    if (((long (**)(void*, void*, void*))(*(void**)p))[0x7c / 4](p, self, a2)) hit = 1;
                }
                if (hit) break;
                it.c = it.c - 1;
                bg.c = self->vec30->begin;
                bg2 = bg;
            }
        }
    }
    hit = 0;
    if ((((unsigned char*)self->o14)[0x10] >> 7) & 1) {
        unsigned char t = a2->b8;
        if (fn_803D7C98(self, &t)) hit = 1;
    }
    if (hit) return ((long (*)(void*, void*, void*, void*))VFN(self->o14, 0x90))(self->o14, self, a2, a3);
    return 0;
}

// 0x803DC4A8: child dispatch with event 10 (loop slot 0x80, final slot 0x94)
// NONMATCHING: 95.7% stack frame (original has one more dead iterator copy) and vtable register choice
extern "C" long fn_803DC4A8(Widget* self, Arg2* a2, void* a3) {
    Ev ev;
    ev.w0 = 0;
    ev.w4 = 0;
    ev.h8 = 0;
    ev.h10 = 0;
    ev.b12 = 0xff;
    ev.w16 = 0;
    ev.w20 = -1;
    ev.w24[0] = 0; ev.w24[1] = 0; ev.w24[2] = 0; ev.w24[3] = 0;
    ev.w24[4] = 0; ev.w24[5] = 0; ev.w24[6] = 0;
    ev.w4 = a2->w0;
    *(unsigned long*)&ev.h8 = a2->w4;
    ev.b12 = a2->b8;
    ev.w16 = a2->wc;
    long hit = 0;
    if (!fn_803A00FC(self, 10, &ev)) {
        if (self->vec30) {
            RIt a;
            a.c = self->vec30->begin + self->vec30->count;
            RIt it = a;
            RIt bg;
            bg.c = self->vec30->begin;
            RIt bg2 = bg;
            while (it.c != bg2.c) {
                it.e = it.c - 1;
                void* p = *it.e;
                hit = 0;
                if (((unsigned char*)p)[0xc]) {
                    if (((long (**)(void*, void*, void*))(*(void**)p))[0x80 / 4](p, self, a2)) hit = 1;
                }
                if (hit) break;
                it.c = it.c - 1;
                bg.c = self->vec30->begin;
                bg2 = bg;
            }
        }
    }
    hit = 0;
    if ((((unsigned char*)self->o14)[0x10] >> 7) & 1) {
        unsigned char t = a2->b8;
        if (fn_803D7C98(self, &t)) hit = 1;
    }
    if (hit) return ((long (*)(void*, void*, void*, void*))VFN(self->o14, 0x94))(self->o14, self, a2, a3);
    return 0;
}

extern "C" unsigned long fn_803DC734(Widget* a);
extern "C" void fn_803DC740(Widget* self, unsigned char* p);

// 0x803DC684: copy the flag bytes of a2 into self, then sync flag 0x80 of self->b40 with a2's virtual query
// NONMATCHING: 91.1% bit update: rlwimi form and register choice
extern "C" void fn_803DC684(Widget* self, Widget* a2) {
    fn_803D93F0(self);
    unsigned char t = (unsigned char)(fn_803DC734(a2) >> 24);
    fn_803DC740(self, &t);
    self->b3d = a2->b3d;
    self->b3e = a2->b3e;
    self->b3f = a2->b3f;
    unsigned long v = ((unsigned long (*)(void*))VFN(a2, 0x4c))(a2);
    unsigned char b40 = self->b40;
    if (((b40 >> 7) & 1) != v) {
        unsigned long nb = b40;
        nb = (nb & ~0x80UL) | ((v << 7) & 0x80UL);
        self->b40 = (unsigned char)nb;
        ((void (*)(void*, void*))VFN(self->o14, 0x9c))(self->o14, self);
    }
}

// 0x803DC734: return a->b3c << 24
extern "C" unsigned long fn_803DC734(Widget* a) {
    return a->b3c << 24;
}

// 0x803DC740: self->b3c = *p
extern "C" void fn_803DC740(Widget* self, unsigned char* p) {
    self->b3c = *p;
}

// 0x803DC74C: index table entry (0xff -> 8, stride 5) passed to a container insert
// NONMATCHING: 92.9% index byte kept in r0 in the original (register choice)
extern "C" void fn_803DC74C(Widget* self, unsigned char* idxp, char* base) {
    unsigned long r = *idxp;
    if (r == 0xff) r = 8;
    unsigned long i = (unsigned char)r;
    void* key = base + i * 5;
    fn_803B7A84((char*)self + 0x34, &key);
}

// 0x803DC798: same index as fn_803DC74C, plus a stored value
// NONMATCHING: 93.7% index byte kept in r0 in the original (register choice)
extern "C" void fn_803DC798(Widget* self, unsigned char* idxp, char* base, unsigned long* valp) {
    unsigned long v = *valp;
    unsigned long r = *idxp;
    if (r == 0xff) r = 8;
    unsigned long i = (unsigned char)r;
    void* key = base + i * 5;
    fn_803B7F80((char*)self + 0x34, &key, &v);
}

// 0x803DC7F0: walk the list at self+0x38, insert (key -> value) pairs into self+0x34
// NONMATCHING: 81.4% prologue save style and iterator stack slots differ
extern "C" long fn_803DC7F0(Widget* self) {
    void* obj = ((void* (*)(void*))VFN(self, 0x28))(self);
    unsigned long it[2];
    fn_803B7EB8(&it, (char*)self + 0x38);
    long arg = lbl_80551190;
    while (!fn_803B7E8C(&it)) {
        void* v;
        fn_803B7E7C(&v, &it);
        unsigned long r29 = 0;
        if (v) {
            void* tmp = v;
            void* o = fn_803C9F28(obj, &tmp);
            if (o) r29 = ((unsigned long (*)(void*, long))VFN(o, 0xc))(o, arg);
        }
        unsigned long rem = *(unsigned long*)fn_803B7E68(&it) % 5;
        unsigned long x = *(unsigned long*)fn_803B7E68(&it);
        unsigned char idx;
        if (x < 0x28) idx = (unsigned char)(x / 5);
        else idx = 0xff;
        if (idx == 0xff) idx = 8;
        unsigned long key = idx * 5 + rem;
        fn_803B7A80((char*)self + 0x34, &key, r29);
        fn_803B7E74(&it);
    }
    fn_803B7F04((char*)self + 0x34);
    return 1;
}

// 0x803DC940: test bit idx of flags (idx 0xff: test the whole byte)
extern "C" long fn_803DC940(void* self, unsigned char* flags, unsigned char* idxp) {
    unsigned char i = *idxp;
    if (i == 0xff) return (*flags) != 0;
    return (*flags & (1 << i)) != 0;
}

// 0x803DC980: set bit idx (or the byte as a bool) and notify the child object
// NONMATCHING: 89.9% argument register allocation; original reloads *flags in each branch
extern "C" void fn_803DC980(Widget* self, unsigned char* flags, unsigned char* idxp, unsigned long v) {
    unsigned char i = *idxp;
    if (i == 0xff) {
        if (v == ((*flags) == 8)) return;
        *flags = (unsigned char)(v ? 8 : 0);
        ((void (*)(void*, void*))VFN(self->o14, 0x9c))(self->o14, self);
        return;
    }
    unsigned long mask = 1 << i;
    if (v == ((*flags & mask) != 0)) return;
    if (v) *flags |= mask;
    else *flags &= ~mask;
    ((void (*)(void*, void*))VFN(self->o14, 0x9c))(self->o14, self);
}

// 0x803DCA44: returns whether a2's key matches self, using the child objects
// NONMATCHING: 94.2% register allocation of the flag variables
extern "C" long fn_803DCA44(Widget* self, unsigned char* a2) {
    long r28 = 0, r30 = 0, r29 = 0, r31 = 0;
    unsigned char b = a2[0];
    long c = 1;
    unsigned char c3c = self->b3c;
    if (c3c != 0xff && c3c != b) c = 0;
    if (c) {
        if (((long (*)(void*))VFN(self, 0x4c))(self)) r28 = 1;
    }
    if (r28 != 0) {
        if (self->b2d & 1) r29 = 1;
    }
    if (r29 != 0) {
        if (self->o14) r30 = 1;
    }
    if (r30 != 0) {
        unsigned char t = a2[0];
        if (((long (*)(void*, void*, void*))VFN(self->o14, 0xa4))(self->o14, &t, self)) r31 = 1;
    }
    return r31;
}

// 0x803DCB40: out = (fn_803D3C58(self->vf28(), &b) == self)
// NONMATCHING: 95.8% extra clrlwi on the stored bool (register choice)
extern "C" long fn_803DCB40(void* self, unsigned char* b, void* a3, void* a4, unsigned char* out) {
    unsigned char t = *b;
    void* x = ((void* (*)(void*))VFN(self, 0x28))(self);
    void* y = fn_803D3C58(x, &t);
    *out = (y == self);
    return 1;
}

// 0x803DCBA8: self->vf7C(&b)
// NONMATCHING: 99.3% vtable load register (compiler schedules the cast call differently)
extern "C" long fn_803DCBA8(void* self, unsigned char* b) {
    unsigned char t = *b;
    return ((long (*)(void*, void*))VFN(self, 0x7c))(self, &t);
}

// 0x803DCBE0: self->vf80(&b)
// NONMATCHING: 99.3% vtable load register (compiler schedules the cast call differently)
extern "C" long fn_803DCBE0(void* self, unsigned char* b) {
    unsigned char t = *b;
    return ((long (*)(void*, void*))VFN(self, 0x80))(self, &t);
}

// 0x803DCC18: scalar deleting helper (delete when del > 0)
extern "C" void* fn_803DCC18(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803DCC5C: class descriptor address
extern "C" void* fn_803DCC5C() {
    return lbl_805443B0;
}

// 0x803DCC68: class descriptor address
extern "C" void* fn_803DCC68() {
    return lbl_805443B0;
}

// 0x803DCC74: create a ref-counted object holding self->b3c of a2 and store it in *out
extern "C" void fn_803DCC74(void** out, Widget* a2) {
    RefB* p;
    if (((unsigned char*)lbl_8053F380)[8]) p = (RefB*)fn_80400B98(lbl_8053F380);
    else p = (RefB*)lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned char b = a2->b3c;
        p->vptr = lbl_80497488;
        p->w4 = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_804972C8;
        p->b8 = b;
    }
    *out = p;
    if (p) p->w4 = p->w4 + 1;
}

// 0x803DCD2C: create a ref-counted object from obj->vf28() word and a key into self+0x34
// NONMATCHING: 99.8% one instruction (vtable load register)
extern "C" void fn_803DCD2C(void** out, Widget* self, void* obj) {
    void* q = ((void* (*)(void*))VFN(obj, 0x28))(obj);
    if (!q) q = &lbl_8054EEA0;
    unsigned long w = *(unsigned long*)q;
    RefW* p;
    if (((unsigned char*)lbl_80540388)[8]) p = (RefW*)fn_80400B98(lbl_80540388);
    else p = (RefW*)lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned long k = w;
        void* r = fn_803B7A84((char*)self + 0x34, &k);
        p->vptr = lbl_80497488;
        p->w4 = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80499020;
        p->w8 = (unsigned long)r;
    }
    *out = p;
    if (p) p->w4 = p->w4 + 1;
}

// 0x803DCE2C: create a ref-counted object whose byte is obj->vf4C() and store it in *out
// NONMATCHING: 97.8% register allocation of the vptr constants and the byte result
extern "C" void fn_803DCE2C(void** out, void* obj) {
    RefB* p;
    if (((unsigned char*)lbl_8053F428)[8]) p = (RefB*)fn_80400B98(lbl_8053F428);
    else p = (RefB*)lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned long b = ((unsigned long (*)(void*))VFN(obj, 0x4c))(obj);
        p->vptr = lbl_80497488;
        p->w4 = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80497400;
        p->b8 = b;
    }
    *out = p;
    if (p) p->w4 = p->w4 + 1;
}
