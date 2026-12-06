// Magma "Handler" packet D0737 (speed mode = default "magma" profile, no include).
// 0x803FECEC-0x803FEDEC: 17 one-line setters: each stores its byte argument at offset 8 of a static object
// (lis/addi/stb r4,8(r3)/blr). 0x803FEDFC-0x803FF5B4: handler logic over the Magma virtual interface,
// a pointer-array swap (0x803FF4BC) and the static initialiser of the TU's 12-byte object (0x803FF5B4).

extern char lbl_80540728[], lbl_80540A98[], lbl_80540AE8[], lbl_80540B38[], lbl_80541228[], lbl_80540F38[];
extern char lbl_8053FE20[], lbl_8053F7D8[], lbl_805446B0[], lbl_8054AAA4[], lbl_8053FDD0[], lbl_8054A828[];
extern char lbl_8053F710[], lbl_8053F7B0[], lbl_8053F878[], lbl_8053F828[], lbl_8053F918[];
extern char lbl_80498284[], lbl_80549558[];
extern char lbl_8054EBE8;                          // guard byte of the static initialiser (sda)
extern char* lbl_8054EB10;                         // global object pointer (sda), +0x80 field
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern void* (*lbl_8054DA18)(long, long);         // operator new hook of Magma (called through a pointer)

// MSL basic_string as in the pilots: word 0 bit 31 = heap flag, characters at +1 (short) or at +8 (heap pointer)
struct MgmStr { unsigned long w0; char b4[4]; char* p8; };

// Virtual interfaces (CodeWarrior vtable slot n is at vptr + 8 + 4n). Only the used slots are declared.
struct IObj {                                      // object at MgmHandler+0x20
    virtual void v0(); virtual void v1();
    virtual void v2(long* out);                    // slot 0x10: count
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(char* out);                    // slot 0x28: flag
    virtual void v9(char* buf, long n);            // slot 0x2c: store into buffer
};
struct IStr;
struct IFac {                                      // result of fn_803EA0CC
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual IStr* v11(long kind);                  // slot 0x34
};
struct IStr {                                      // object at MgmHandler+0x30
    virtual void v0(); virtual void v1();
    virtual void v2(void* a, const char* s);       // slot 0x10
};

// Handler object (fields used by the functions of this TU)
struct MgmHandler {
    char h00[0x0c];
    long m0C;                                      // 0x0c: fallback object (0 = none)
    void* m10;                                     // 0x10
    char h14[0x0c];
    IObj* m20;                                     // 0x20
    char* m24;                                     // 0x24: text buffer
    long m28;                                      // 0x28: buffer capacity
    char m2C;                                      // 0x2c: busy flag
    IStr* m30;                                     // 0x30: lazily created object
};

// Pointer vector: {T** data; long size; long cap}
struct PtrVec { void** data; long size; long cap; };

extern "C" {
void fn_803F9964(void*);
long fn_803ADC14(long, const char*);
long fn_803AA4E4(void*, void*);
long fn_803AE2D0(long, long*);
long fn_803AE228(long, long*);
void fn_803F7EF4(void***, char*);
void fn_8039FB8C(MgmStr*, const char*);            // MgmString::MgmString(const char*)
void fn_8038F8CC(MgmStr*, long);                   // MgmString::~MgmString
IFac* fn_803EA0CC();
void fn_8040085C(void*, long, long, long, long);
void fn_803A324C(void*, short);                    // destructor of the static object
void* __register_global_object(void* obj, void* dtor, void* chain);
}

// 0x803FECEC-0x803FEDEC: setters (17 functions): obj+8 = arg
extern "C" void fn_803FECEC(void*, char v) { lbl_80540728[8] = v; }
extern "C" void fn_803FECFC(void*, char v) { lbl_80540A98[8] = v; }
extern "C" void fn_803FED0C(void*, char v) { lbl_80540AE8[8] = v; }
extern "C" void fn_803FED1C(void*, char v) { lbl_80540B38[8] = v; }
extern "C" void fn_803FED2C(void*, char v) { lbl_80541228[8] = v; }
extern "C" void fn_803FED3C(void*, char v) { lbl_80540F38[8] = v; }
extern "C" void fn_803FED4C(void*, char v) { lbl_8053FE20[8] = v; }
extern "C" void fn_803FED5C(void*, char v) { lbl_8053F7D8[8] = v; }
extern "C" void fn_803FED6C(void*, char v) { lbl_805446B0[8] = v; }
extern "C" void fn_803FED7C(void*, char v) { lbl_8054AAA4[8] = v; }
extern "C" void fn_803FED8C(void*, char v) { lbl_8053FDD0[8] = v; }
extern "C" void fn_803FED9C(void*, char v) { lbl_8054A828[8] = v; }
extern "C" void fn_803FEDAC(void*, char v) { lbl_8053F710[8] = v; }
extern "C" void fn_803FEDBC(void*, char v) { lbl_8053F7B0[8] = v; }
extern "C" void fn_803FEDCC(void*, char v) { lbl_8053F878[8] = v; }
extern "C" void fn_803FEDDC(void*, char v) { lbl_8053F828[8] = v; }
extern "C" void fn_803FEDEC(void*, char v) { lbl_8053F918[8] = v; }

// 0x803FEDFC: text update over the two virtual objects: count the text, grow the buffer to >= 0x400, fill it
// and convert it through the factory object; returns the converted value
extern "C" long fn_803FF024(MgmHandler* self, MgmStr* name);
extern "C" long fn_803FEDFC(MgmHandler* self) {
    long r30;
    long result = 0;
    long n1;
    long n2;
    MgmStr s1;
    MgmStr s2;

    self->m20->v2(&n1);
    if (n1 != 0) {
        long n = n1 + 1;
        if (n < 0x400) n = 0x400;
        if (n > self->m28) {
            if (self->m24) lbl_8054DA1C(self->m24);
            self->m24 = (char*)lbl_8054DA18(n, 0);
            self->m28 = n;
        }
        self->m2C = 0;
        char* buf = self->m24;
        buf[n1] = 0;
        self->m20->v9(buf, n1);
        fn_8039FB8C(&s1, buf);
        self->m2C = 1;
        self->m20->v2(&n2);
        if (n2 != 0) {
            long m = n2 + 1;
            if (m < 0x400) m = 0x400;
            if (m > self->m28) {
                if (self->m24) lbl_8054DA1C(self->m24);
                self->m24 = (char*)lbl_8054DA18(m, 0);
                self->m28 = m;
            }
            self->m2C = 0;
            char* buf2 = self->m24;
            buf2[n2] = 0;
            self->m20->v9(buf2, n2);
            self->m2C = 1;
            fn_8039FB8C(&s2, buf2);
            r30 = fn_803FF024(self, &s2);
            fn_8038F8CC(&s2, 0);
        } else {
            r30 = self->m0C;
        }
        if (r30 != 0) {
            const char* c;
    if ((s1.w0 >> 31) == 0) c = (const char*)&s1 + 1;
    else c = s1.p8;
            result = fn_803ADC14(r30, c);
        }
        if (r30 == 0 || result == 0) {
            fn_803F9964(self);
        }
        fn_8038F8CC(&s1, 0);
    }
    return result;
}

// 0x803FF024: hands a string to the lazily created object (IStr::v2) and returns the global's result
extern "C" long fn_803FF024(MgmHandler* self, MgmStr* name) {
    if (self->m30 == 0) {
        self->m30 = fn_803EA0CC()->v11(1);
    }
    const char* s;
    if ((name->w0 >> 31) == 0) s = (const char*)name + 1;
    else s = name->p8;
    self->m30->v2(self->m10, s);
    return fn_803AA4E4(lbl_8054EB10 + 0x80, self->m30);
}

// 0x803FF0C4: same text update as fn_803FEDFC, but a leading flag test and a different result function (fn_803AE2D0)
// NONMATCHING: 99.2% register allocation (self/result/temp order in r28-r31)
extern "C" long fn_803FF0C4(MgmHandler* self) {
    long result = 0;
    char ok;
    long a;
    long n;
    self->m20->v8(&ok);
    if (ok != 0) {
        self->m20->v2(&a);
        long aa = a;
        self->m20->v2(&n);
        long r30;
        if (n != 0) {
            long m = n + 1;
            if (m < 0x400) m = 0x400;
            if (m > self->m28) {
                if (self->m24) lbl_8054DA1C(self->m24);
                self->m24 = (char*)lbl_8054DA18(m, 0);
                self->m28 = m;
            }
            self->m2C = 0;
            char* buf = self->m24;
            buf[n] = 0;
            self->m20->v9(buf, n);
            self->m2C = 1;
            MgmStr s;
            fn_8039FB8C(&s, buf);
            if (self->m30 == 0) {
                self->m30 = fn_803EA0CC()->v11(1);
            }
            const char* c;
            if ((s.w0 >> 31) == 0) c = (const char*)&s + 1;
            else c = s.p8;
            self->m30->v2(self->m10, c);
            r30 = fn_803AA4E4(lbl_8054EB10 + 0x80, self->m30);
            fn_8038F8CC(&s, 0);
        } else {
            r30 = self->m0C;
        }
        if (r30 != 0) {
            long c2 = aa;
            result = fn_803AE2D0(r30, &c2);
        }
        if (r30 == 0 || result == 0) {
            fn_803F9964(self);
        }
    }
    return result;
}

// 0x803FF2C0: same text update as fn_803FEDFC, but a leading flag test and a different result function (fn_803AE228)
// NONMATCHING: 99.2% register allocation (self/result/temp order in r28-r31)
extern "C" long fn_803FF2C0(MgmHandler* self) {
    long result = 0;
    char ok;
    long a;
    long n;
    self->m20->v8(&ok);
    if (ok != 0) {
        self->m20->v2(&a);
        long aa = a;
        self->m20->v2(&n);
        long r30;
        if (n != 0) {
            long m = n + 1;
            if (m < 0x400) m = 0x400;
            if (m > self->m28) {
                if (self->m24) lbl_8054DA1C(self->m24);
                self->m24 = (char*)lbl_8054DA18(m, 0);
                self->m28 = m;
            }
            self->m2C = 0;
            char* buf = self->m24;
            buf[n] = 0;
            self->m20->v9(buf, n);
            self->m2C = 1;
            MgmStr s;
            fn_8039FB8C(&s, buf);
            if (self->m30 == 0) {
                self->m30 = fn_803EA0CC()->v11(1);
            }
            const char* c;
            if ((s.w0 >> 31) == 0) c = (const char*)&s + 1;
            else c = s.p8;
            self->m30->v2(self->m10, c);
            r30 = fn_803AA4E4(lbl_8054EB10 + 0x80, self->m30);
            fn_8038F8CC(&s, 0);
        } else {
            r30 = self->m0C;
        }
        if (r30 != 0) {
            long c2 = aa;
            result = fn_803AE228(r30, &c2);
        }
        if (r30 == 0 || result == 0) {
            fn_803F9964(self);
        }
    }
    return result;
}

// 0x803FF4BC: copy the pointers into a new buffer (fn_803F7EF4 allocates it), swap it in, free the old one
// NONMATCHING: 93.7% stack-slot and init order of the locals, loop guard placed inside the copy
extern "C" void fn_803FF4BC(PtrVec* self) {
    volatile long ncap = 0;
    volatile long count = 0;
    void** nd = 0;
    char ok = 0;
    fn_803F7EF4(&nd, &ok);
    void** src = self->data;
    void** end = self->data + self->size;
    void** dst = nd + count;
    unsigned long ctr = ((unsigned long)end + 3 - (unsigned long)src) >> 2;
    if (src < end) {
        do {
            if (dst) *dst = *src;
            src++;
            dst++;
            count = count + 1;
            ctr--;
        } while (ctr != 0);
    }
    self->size = 0;
    long tc = self->cap;
    self->cap = ncap;
    ncap = tc;
    void** td = self->data;
    self->data = nd;
    nd = td;
    self->size = count;
    count = 0;
    if (nd) {
        count = 0;
        lbl_8054DA1C(nd);
    }
}

// 0x803FF5B4: static initialiser of the TU (12-byte object: vptr at 0, byte field at 8; guard byte lbl_8054EBE8)
extern "C" void fn_803FF5B4() {
    if (lbl_8054EBE8 == 0) {
        fn_8040085C(lbl_8053F7D8, 12, 1, 0, 0);
        *(void**)lbl_8053F7D8 = lbl_80498284;
        __register_global_object(lbl_8053F7D8, (void*)fn_803A324C, lbl_80549558);
        lbl_8054EBE8 = 1;
    }
}
