// Magma handler/serializer group (packet D0731, 0x803F99AC-0x803FBDA0). Speed mode = default "magma" profile.

extern "C" {
void fn_803F96C8(void* self);                      // base constructor
void fn_803F96F0(void* self, long del);            // base destructor
void* fn_804007E8(void* self);                     // base constructor (ser)
void* fn_80400800(void* self, long del);           // base destructor (ser)
void fn_80402018(unsigned char c);
}
extern char lbl_8049E0A0[];                        // vtable
extern char lbl_8049E130[];                        // vtable
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook, called through a pointer

// The serialiser object used by the stream helpers: its member at +4 is a stream (slot 4 = read/write n bytes)
struct Stream {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(void* buf, long n);
};
struct Ser {
    void* vptr;
    Stream* st;                                    // +0x4
};

extern "C" void fn_803F99AC() {}
extern "C" void fn_803F99B0() {}

// 0x803F99B4: constructor, sets the vtable
extern "C" void* fn_803F99B4(void* self) {
    fn_804007E8(self);
    *(void**)self = lbl_8049E0A0;
    return self;
}

// 0x803F99F0: scalar deleting destructor
extern "C" void* fn_803F99F0(void* self, short del) {
    if (self) {
        fn_80400800(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F9A5C: read a 4-byte value through the stream and byte-reverse it
extern "C" void* fn_803F9A5C(Ser* self, void* buf) {
    self->st->v4(buf, 4);
    unsigned char* p = (unsigned char*)buf;
    unsigned char t;
    t = p[0]; p[0] = p[3]; p[3] = t;
    t = p[1]; p[1] = p[2]; p[2] = t;
    return self;
}

// 0x803F9ACC: same code as fn_803F9A5C
extern "C" void* fn_803F9ACC(Ser* self, void* buf) {
    self->st->v4(buf, 4);
    unsigned char* p = (unsigned char*)buf;
    unsigned char t;
    t = p[0]; p[0] = p[3]; p[3] = t;
    t = p[1]; p[1] = p[2]; p[2] = t;
    return self;
}

// 0x803F9B3C: read a 2-byte value and byte-reverse it
extern "C" void* fn_803F9B3C(Ser* self, void* buf) {
    self->st->v4(buf, 2);
    unsigned char* p = (unsigned char*)buf;
    unsigned char t = p[0]; p[0] = p[1]; p[1] = t;
    return self;
}

// 0x803F9B9C: same code as fn_803F9B3C
extern "C" void* fn_803F9B9C(Ser* self, void* buf) {
    self->st->v4(buf, 2);
    unsigned char* p = (unsigned char*)buf;
    unsigned char t = p[0]; p[0] = p[1]; p[1] = t;
    return self;
}

// 0x803F9BFC: read one byte
extern "C" void* fn_803F9BFC(Ser* self, void* buf) {
    self->st->v4(buf, 1);
    return self;
}

// 0x803F9C40: read one byte (same code as fn_803F9BFC)
extern "C" void* fn_803F9C40(Ser* self, void* buf) {
    self->st->v4(buf, 1);
    return self;
}

// 0x803F9CF4: read one byte (same code as fn_803F9BFC)
extern "C" void* fn_803F9CF4(Ser* self, void* buf) {
    self->st->v4(buf, 1);
    return self;
}

// 0x803F9C84: read a 4-byte value and byte-reverse it (same code as fn_803F9A5C)
extern "C" void* fn_803F9C84(Ser* self, void* buf) {
    self->st->v4(buf, 4);
    unsigned char* p = (unsigned char*)buf;
    unsigned char t;
    t = p[0]; p[0] = p[3]; p[3] = t;
    t = p[1]; p[1] = p[2]; p[2] = t;
    return self;
}

// 0x803F9D38: read n bytes (tail call, nothing when n == 0)
extern "C" void fn_803F9D38(Ser* self, void* buf, long n) {
    if (n == 0) return;
    self->st->v4(buf, n);
}

// NONMATCHING: 89% (register allocation/frame size)
// 0x803F9D58: n times, this->v4(p, n) with p advanced by 2
extern "C" void fn_803F9D58(Stream* self, unsigned char* p, unsigned long n) {
    if (n != 0) {
        for (unsigned long i = 0; i < n; i++) {
            self->v4(p, n);
            p += 2;
        }
    }
}

// NONMATCHING: 82% the original clears with a bdnz loop that the speed-mode unroller does not reproduce
// 0x803F9DD8: constructor (base ctor, vtable, cleared fields, flag at +0x2C)
extern "C" void* fn_803F9DD8(void* self) {
    fn_803F96C8(self);
    *(void**)self = lbl_8049E130;
    char* b = (char*)self;
    *(unsigned long*)(b + 0x18) = 0;
    *(unsigned long*)(b + 0x1C) = 0;
    *(unsigned long*)(b + 0x20) = 0;
    *(unsigned long*)(b + 0x24) = 0;
    *(unsigned long*)(b + 0x28) = 0;
    *(unsigned char*)(b + 0x2C) = 1;
    *(unsigned long*)(b + 0x30) = 0;
    char* p = b + 0x30;
    unsigned long cnt = 0x1f;
    while (cnt--) {
        *(unsigned long*)(p + 4) = 0;
        p += 8;
        *(unsigned long*)(p) = 0;
    }
    *(unsigned long*)(p + 4) = 0;
    *(unsigned short*)(p + 8) = 0;
    *(unsigned char*)(p + 0xa) = 0;
    return self;
}

// 0x803F9E5C: deleting destructor of the handler (vtable, delete the +0x24 and +0x30 members, base dtor)
struct Vb0 { virtual void v0(long a); };
extern "C" void* fn_803F9E5C(void* self, short del) {
    if (self) {
        *(void**)self = lbl_8049E130;
        if (*(void**)((char*)self + 0x24)) lbl_8054DA1C(*(void**)((char*)self + 0x24));
        Vb0* o = *(Vb0**)((char*)self + 0x30);
        if (o) o->v0(1);
        fn_803F96F0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// virtual call through the vtable: slot offset (0x8 = first virtual), the object is the first argument
#define VCALL0(o, off) ((void (*)(void*))(*(void***)(o))[(off) / 4])(o)
#define VCALL1(o, off, a) ((void (*)(void*, long))(*(void***)(o))[(off) / 4])((o), (a))
#define VCALLP(o, off, a) ((void* (*)(void*, void*))(*(void***)(o))[(off) / 4])((o), (a))
#define VCALLR(o, off) ((void* (*)(void*))(*(void***)(o))[(off) / 4])(o)

extern "C" {
void* fn_803EA0CC();                               // factory (returns a new object)
void* fn_804006D0(void* obj, void* a, void* b);    // constructor with two arguments
void fn_803AD9AC(void* obj, void* a);
long fn_803FA130(void* self);
void memset(void*, int, unsigned long);
}
extern void* (*lbl_8054DA18)(unsigned long, long);  // Magma new hook

// NONMATCHING: 99% register allocation of the vtable loads (lwz r5 vs r12)
// 0x803F9F10: builds the owned objects (memset of +0x34, factory, new + constructor, handler setup)
extern "C" void* fn_803F9F10(void* self, void* arg2) {
    char* b = (char*)self;
    memset(b + 0x34, 0, 0xff);
    void* f = fn_803EA0CC();
    *(void**)(b + 0x18) = ((void* (*)(void*, long))(*(void***)f)[0x30 / 4])(f, 1);
    void* n = lbl_8054DA18(0x10, 0);
    if (n) n = fn_804006D0(n, arg2, *(void**)(b + 0x18));
    *(void**)(b + 0x1C) = n;
    void* r = VCALLR(*(void**)(b + 0x1C), 0x10);
    if (r) {
        void* g = fn_803EA0CC();
        void* t = VCALLR(g, 0x38);
        *(void**)(b + 0x20) = t;
        ((void**)t)[1] = *(void**)(b + 0x1C);
        long r31 = fn_803FA130(self);
        if (r31) {
            VCALL0(self, 0x130);
            return (void*)r31;
        }
        goto a020;
    }
    {
        void* o = *(void**)(b + 0x1C);
        if (o) VCALL1(o, 0x8, 1);
        *(void**)(b + 0x1C) = 0;
        return (void*)2;
    }
a020:
    {
        void* a = *(void**)(b + 0xC);
        void* c = VCALLR(arg2, 0x14);
        fn_803AD9AC(a, c);
        return 0;
    }
}

// NONMATCHING: 99% vtable loads use r5/r4 instead of r12
// 0x803FA064: reset/clear of the handler's three owned objects and the buffer at +0x34
extern "C" void fn_803FA064(void* self) {
    char* b = (char*)self;
    if (*(void**)(b + 0x20)) VCALL1(*(void**)(b + 0x20), 0x8, 1);
    *(void**)(b + 0x20) = 0;
    if (*(void**)(b + 0x1C)) {
        VCALL0(*(void**)(b + 0x1C), 0x14);
        if (*(void**)(b + 0x1C)) VCALL1(*(void**)(b + 0x1C), 0x8, 1);
        *(void**)(b + 0x1C) = 0;
    }
    if (*(void**)(b + 0x18)) VCALL1(*(void**)(b + 0x18), 0x8, 1);
    *(void**)(b + 0x18) = 0;
    memset(b + 0x34, 0, 0xff);
}

#define VCALLPV(o, off, a) ((void (*)(void*, void*))(*(void***)(o))[(off) / 4])((o), (a))
#define VCALLBUF(o, off, a, n) ((void (*)(void*, void*, long))(*(void***)(o))[(off) / 4])((o), (a), (n))
extern "C" {
int strcmp(const char*, const char*);
unsigned char fn_80402354(void* p);                // reads one byte from the stream object
}
extern char lbl_805512E0[];                        // "MAGMA"

// NONMATCHING: 78% frame layout (extra flag local, return value kept in a register)
// 0x803FA130: file header reader ("MAGMA" magic, 0xAB tag, 0x1EAC58 word, count-prefixed table of bytes)
extern "C" long fn_803FA130(void* self) {
    char* b = (char*)self;
    long r31 = 0;
    char magic[5];
    VCALLBUF(*(void**)(b + 0x20), 0x2C, magic, 5);
    if (strcmp(magic, lbl_805512E0) != 0) return 4;
    unsigned long hdr;
    VCALLPV(*(void**)(b + 0x20), 0x10, &hdr);
    unsigned char t = (unsigned char)(hdr >> 24);
    if (t != 0xAB) {
        if (*(void**)(b + 0x20)) VCALL1(*(void**)(b + 0x20), 0x8, 1);
        void* nobj = VCALLR(fn_803EA0CC(), 0x3C);
        *(void**)(b + 0x20) = nobj;
        if (!nobj) return 1;
        ((void**)nobj)[1] = *(void**)(b + 0x1C);
        t = (unsigned char)hdr;
    }
    if (t != 0xAB) return 6;
    unsigned long w14;
    VCALLPV(*(void**)(b + 0x20), 0x10, &w14);
    if (w14 - 0x1E0000UL != 0xAC58UL) return 5;
    unsigned char n9, count;
    VCALLPV(*(void**)(b + 0x20), 0x28, &n9);
    VCALLPV(*(void**)(b + 0x20), 0x20, &count);
    for (unsigned char i = 1; i < count; i++) {
        unsigned long w10;
        VCALLPV(*(void**)(b + 0x20), 0x10, &w10);
        if (w10 != 0) {
            unsigned long wc = w10;
            b[0x34 + i] = (char)fn_80402354(&wc);
        }
    }
    return r31;
}

struct Ref {
    virtual void v0(); virtual void v1();
    virtual void v2(void* out);
};
// 0x803FA300: calls the object at +0x20 (slot 2) into a local and stores the word at out+8
extern "C" void fn_803FA300(void* self, void* out) {
    unsigned long tmp;
    Ref* r = *(Ref**)((char*)self + 0x20);
    r->v2(&tmp);
    *(unsigned long*)((char*)out + 8) = tmp;
}


// 0x803FBD98 / 0x803FBDA0: tail call of fn_80402018 with the argument truncated to a byte
extern "C" void fn_803FBD98(unsigned char c) { fn_80402018(c); }
extern "C" void fn_803FBDA0(unsigned char c) { fn_80402018(c); }

// Not written in this packet: 0x803FA348 (1400 bytes, jump-table command parser) and 0x803FA8C0 (5336 bytes).
