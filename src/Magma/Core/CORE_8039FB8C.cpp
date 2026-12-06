// Magma packet D0593 (0x8039FB8C-0x8039FF94): MgmString(const char*) ctor, string insert helper, the static
// initialiser of this TU (class descriptor + five-level registrar object), the registrar-style deleting destructors
// (1 to 5 nested `if (self)` levels around one base-dtor call), and small getters of static objects.
// Speed mode = default "magma" profile (no include): callee-saved registers are saved with separate stw.

extern "C" {
void* fn_80393778(void* self, unsigned long pos, unsigned long cnt, const char* first, const char* last,
                  unsigned char* c);
void fn_8039A55C(void* self, unsigned long res);
unsigned long strlen(const char* s);
void fn_804012AC(void* self);                      // registrar base constructor
void fn_80402030(void* self);                      // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
}

extern char lbl_80497EB4[];                        // class name string, class name at +0x5F
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80497E70[];
extern "C" void* fn_8039FEEC(void* self, short del);   // registrar destructor (defined below)
extern char lbl_8054D7E0;                          // class id pointer (small: @sda21)
extern char lbl_8054EBB8;                          // class descriptor pC (small: @sda21)
extern void* lbl_8054EBBC;                         // registrar object (vptr only), static, 4 bytes
extern char lbl_8053F658[];                        // __register_global_object chain node
extern char lbl_8053FAC8[];
extern char lbl_8054A7A8[];

struct ClassDesc {                                 // static class descriptor (0x18 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_8053F640;                     // static class descriptor of this TU

// MSL basic_string, 12 bytes: word 0 bit 31 = heap flag; short form: byte 0 = size (bit 7 clear), data at +1;
// heap form: word 1 = size, word 2 = data pointer (see CORE_8039A4A4.cpp).
struct MgmStr {
    unsigned long w0; unsigned long w1; void* w2;
};

// 0x8039FB8C: basic_string(const char* s): empty, reserve strlen(s), insert the characters
extern "C" void* fn_8039FB8C(void* self, const char* s) {
    unsigned long sp8w;
    volatile unsigned long spW;
    unsigned long n;
    MgmStr* str = (MgmStr*)self;
    str->w0 = 0;
    str->w1 = 0;
    str->w2 = 0;
    n = strlen(s);
    fn_8039A55C(self, n);
    *(unsigned char*)&sp8w = *(volatile unsigned char*)&spW;
    fn_80393778(self, 0, 0, s, s + n, (unsigned char*)&sp8w);
    return self;
}

// 0x8039FC18: returns 0
extern "C" void* fn_8039FC18() { return 0; }

// 0x8039FC20: insert the characters of string src at pos (n = count of its data)
extern "C" void* fn_8039FC20(void* self, unsigned long pos, unsigned long cnt, const void* src) {
    unsigned long sp8w;
    volatile unsigned long spW;
    const MgmStr* s = (const MgmStr*)src;
    const char* first;
    unsigned long size;
    if ((s->w0 >> 31) == 0) {
        first = (const char*)s + 1;
        size = ((const unsigned char*)s)[0] & 0x7F;
    } else {
        first = (const char*)s->w2;
        size = s->w1;
    }
    *(unsigned char*)&sp8w = *(volatile unsigned char*)&spW;
    return fn_80393778(self, pos, cnt, first, first + size, (unsigned char*)&sp8w);
}

// 0x8039FC7C: static initialiser of this TU (class descriptor, five registration steps, __register_global_object)
extern "C" void fn_8039FC7C() {
    ClassDesc* d = &lbl_8053F640;
    d->name = lbl_80497EB4 + 0x5F;
    d->idptr = &lbl_8054D7E0;
    d->p8 = 0;
    d->pC = &lbl_8054EBB8;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EBBC);
    lbl_8054EBBC = lbl_80497EA0; fn_80402030(&lbl_8054EBBC);
    lbl_8054EBBC = lbl_80498DE8; fn_80402030(&lbl_8054EBBC);
    lbl_8054EBBC = lbl_8049B1A8; fn_80402030(&lbl_8054EBBC);
    lbl_8054EBBC = lbl_80497E88; fn_80402030(&lbl_8054EBBC);
    lbl_8054EBBC = lbl_80497E70; fn_80402030(&lbl_8054EBBC);
    __register_global_object(&lbl_8054EBBC, (void*)fn_8039FEEC, lbl_8053F658);
}

// 0x8039FD64: scalar deleting destructor, four nested `if (self)` levels around the base destructor
extern "C" void* fn_8039FD64(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    fn_804012E8(self, 0);
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039FDCC: scalar deleting destructor, three nested levels
extern "C" void* fn_8039FDCC(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                fn_804012E8(self, 0);
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039FE30: scalar deleting destructor, two nested levels
extern "C" void* fn_8039FE30(void* self, short del) {
    if (self) {
        if (self) {
            fn_804012E8(self, 0);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039FE90: scalar deleting destructor, one level
extern "C" void* fn_8039FE90(void* self, short del) {
    if (self) {
        fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039FEEC: destructor of the registrar object (five nested levels collapse to null checks + base dtor)
extern "C" void* fn_8039FEEC(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    if (self) {
                        fn_804012E8(self, 0);
                    }
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039FF58 / 0x8039FF64: address of the static object lbl_8053FAC8
extern "C" void* fn_8039FF58() { return lbl_8053FAC8; }
extern "C" void* fn_8039FF64() { return lbl_8053FAC8; }

// 0x8039FF70 / 0x8039FF7C: address of the static object lbl_8054A7A8
extern "C" void* fn_8039FF70() { return lbl_8054A7A8; }
extern "C" void* fn_8039FF7C() { return lbl_8054A7A8; }

// 0x8039FF88: address of the class descriptor
extern "C" void* fn_8039FF88() { return &lbl_8053F640; }
