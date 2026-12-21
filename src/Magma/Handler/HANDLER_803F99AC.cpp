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
struct HandlerSlots {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
    virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
    virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
    virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
    virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55();
    virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
    virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63();
    virtual void slot64(); virtual void slot65(); virtual void slot66(); virtual void slot67();
    virtual void slot68(); virtual void slot69(); virtual void slot70(); virtual void slot71();
    virtual void slot72(); virtual void slot73(); virtual void slot74();
};

struct StreamFactory {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void* create(long); virtual void slot11();
    virtual void* reader();
};

struct StreamHandle {
    virtual void release(long); virtual void slot1(); virtual void* status(); virtual void close();
};

struct StreamSource {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void* value();
};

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

// 0x803F9D58: n times, this->v4(p) with p advanced by 2 (slot 4 takes one argument here)
struct Vb4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(void* buf);
};
extern "C" void fn_803F9D58(Vb4* self, unsigned char* p, unsigned long n) {
    if (n != 0) {
        unsigned char* q;
        unsigned long i;
        for (i = 0, q = p; i < n; i++) {
            self->v4(q);
            q += 2;
        }
    }
}

// NONMATCHING: 82% the original clears with a store-with-update (stwu) bdnz loop; the C loop compiles to mtctr with a different register assignment
// 0x803F9DD8: constructor (base ctor, vtable, cleared fields, flag at +0x2C)
extern "C" void* fn_803F9DD8(void* self) {
    fn_803F96C8(self);
    *(void**)self = lbl_8049E130;
    char* b = (char*)self;
    unsigned long z = 0;
    *(unsigned long*)(b + 0x18) = z;
    *(unsigned long*)(b + 0x1C) = z;
    *(unsigned long*)(b + 0x20) = z;
    *(unsigned long*)(b + 0x24) = z;
    *(unsigned long*)(b + 0x28) = z;
    *(unsigned char*)(b + 0x2C) = 1;
    *(unsigned long*)(b + 0x30) = z;
    char* p = b + 0x30;
    unsigned long cnt = 0x1f;
    while (cnt--) {
        *(unsigned long*)(p + 4) = z;
        p += 8;
        *(unsigned long*)(p) = z;
    }
    *(unsigned long*)(p + 4) = z;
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

// 0x803F9F10: builds the owned objects (memset of +0x34, factory, new + constructor, handler setup)
extern "C" void* fn_803F9F10(void* self, void* arg2) {
    char* b = (char*)self;
    memset(b + 0x34, 0, 0xff);
    void* f = fn_803EA0CC();
    *(void**)(b + 0x18) = ((StreamFactory*)f)->create(1);
    void* n = lbl_8054DA18(0x10, 0);
    if (n) n = fn_804006D0(n, arg2, *(void**)(b + 0x18));
    *(void**)(b + 0x1C) = n;
    void* r = (*(StreamHandle**)(b + 0x1C))->status();
    if (r) {
        void* g = fn_803EA0CC();
        void* t = ((StreamFactory*)g)->reader();
        *(void**)(b + 0x20) = t;
        ((void**)t)[1] = *(void**)(b + 0x1C);
        long r31 = fn_803FA130(self);
        if (r31) {
            ((HandlerSlots*)self)->slot74();
            return (void*)r31;
        }
        goto a020;
    }
    {
        void* o = *(void**)(b + 0x1C);
        if (o) ((Vb0*)o)->v0(1);
        *(void**)(b + 0x1C) = 0;
        return (void*)2;
    }
a020:
    {
        void* a = *(void**)(b + 0xC);
        void* c = ((StreamSource*)arg2)->value();
        fn_803AD9AC(a, c);
        return 0;
    }
}

// 0x803FA064: reset/clear of the handler's three owned objects and the buffer at +0x34
extern "C" void fn_803FA064(void* self) {
    char* b = (char*)self;
    if (*(void**)(b + 0x20)) ((Vb0*)*(void**)(b + 0x20))->v0(1);
    *(void**)(b + 0x20) = 0;
    if (*(void**)(b + 0x1C)) {
        (*(StreamHandle**)(b + 0x1C))->close();
        if (*(void**)(b + 0x1C)) ((Vb0*)*(void**)(b + 0x1C))->v0(1);
        *(void**)(b + 0x1C) = 0;
    }
    if (*(void**)(b + 0x18)) ((Vb0*)*(void**)(b + 0x18))->v0(1);
    *(void**)(b + 0x18) = 0;
    memset(b + 0x34, 0, 0xff);
}

#define VCALLPV(o, off, a) ((void (*)(void*, void*))(*(void***)(o))[(off) / 4])((o), (a))
#define VCALLBUF(o, off, a, n) ((void (*)(void*, void*, long))(*(void***)(o))[(off) / 4])((o), (a), (n))
extern "C" {
int strcmp(const char*, const char*);
unsigned char fn_80402354(void* p);                // reads one byte from the stream object
}
extern char lbl_805512E0;                         // "MAGMA" (small data)

// NONMATCHING: 97.8% self/index registers swapped (original self r29, index r30) and vtable loads use r12
// 0x803FA130: file header reader ("MAGMA" magic, 0xAB tag, 0x1EAC58 word, count-prefixed table of bytes)
extern "C" long fn_803FA130(void* self) {
    char* b = (char*)self;
    char magic[6];
    long r31;
    magic[5] = 0;
    r31 = 0;
    VCALLBUF(*(void**)(b + 0x20), 0x2C, magic, 5);
    if (strcmp(magic, &lbl_805512E0) == 0) {
        unsigned long hdr;
        VCALLPV(*(void**)(b + 0x20), 0x10, &hdr);
        if (((hdr & 0xFF000000UL) >> 24) != 0xAB) {
            if (*(void**)(b + 0x20)) VCALL1(*(void**)(b + 0x20), 0x8, 1);
            void* f = fn_803EA0CC();
            void* nobj = ((void* (*)(void*))(*(void***)f)[0x3C / 4])(f);
            *(void**)(b + 0x20) = nobj;
            if (!nobj) return 1;
            ((void**)nobj)[1] = *(void**)(b + 0x1C);
        }
        if ((hdr & 0xFFUL) == 0xAB) {
            unsigned long w14;
            VCALLPV(*(void**)(b + 0x20), 0x10, &w14);
            if (w14 - 0x1E0000UL == 0xAC58UL) {
                unsigned char n9, count;
                VCALLPV(*(void**)(b + 0x20), 0x28, &n9);
                VCALLPV(*(void**)(b + 0x20), 0x20, &count);
                for (unsigned char i = 1; i < count; i++) {
                    unsigned long w10;
                    VCALLPV(*(void**)(b + 0x20), 0x10, &w10);
                    if (w10 != 0) {
                        unsigned long wc = w10;
                        *(unsigned char*)(b + 0x34 + i) = fn_80402354(&wc);
                    }
                }
            } else {
                r31 = 5;
            }
        } else {
            r31 = 6;
        }
    } else {
        r31 = 4;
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

// 0x803FA348 (1400 bytes): command-stream loader; per entry reads a key and an op, builds a 12-byte Value (vptr, tag, val) and hands it to fn_804061EC
extern "C" {
void fn_804061EC(void* arg2, unsigned long* key, void* v);
void fn_80406288(void* arg2, unsigned long n);
void fn_804071E8(void* v);
void fn_80407154(void* v, unsigned long* src);
void* fn_80400B98(void* pool);
void fn_8039FB8C(void* obj, void* s);
void fn_8039FB20(void* val, void* obj);
void fn_8039A4D0(void* obj, void* src);
void* fn_8038F8CC(void* obj, long del);
}
extern char lbl_80497E64[];                        // Value vtable
extern char lbl_8049E39C[];                        // default string
extern char lbl_8053FDD0[];                        // pooled object (flag byte at +8)
extern char lbl_80498D10[];                        // object vtables
extern char lbl_80498DA0[];
extern char lbl_8049DC20[];

struct MgmValue {
    void* vptr;                                    // +0x0
    unsigned long tag;                             // +0x4
    unsigned long val;                             // +0x8
};

// NONMATCHING: 0.0% (byte match not reached: frame 0xb0 and the hoisted constant addresses differ); logic transcribed block by block from the asm, not yet verified
extern "C" void fn_803FA348(void* self, void* arg2) {
    char* s = (char*)self;
    unsigned long cnt;
    unsigned char obj30[12];
    unsigned char obj3c[12];
    VCALL0(self, 0x10);
    cnt = 0;
    VCALLPV(*(void**)(s + 0x20), 0x10, &cnt);
    fn_80406288(arg2, cnt);
    for (unsigned long i = 0; i < cnt; i++) {
        MgmValue v;
        unsigned long key;
        unsigned long op;
        unsigned long k;
        v.vptr = lbl_80497E64;
        v.tag = 0;
        v.val = 0;
        VCALLPV(*(void**)(s + 0x20), 0x10, &k);
        key = k;
        VCALLPV(*(void**)(s + 0x20), 0x10, &op);
        switch (op) {
        case 2: {
            unsigned long x;
            VCALLPV(*(void**)(s + 0x20), 0xc, &x);
            fn_804071E8(&v);
            v.tag = 2;
            v.val = x;
            break;
        }
        case 7: {
            float f;
            VCALLPV(*(void**)(s + 0x20), 0x24, &f);
            float fv = f;
            fn_804071E8(&v);
            v.tag = 7;
            *(float*)&v.val = fv;
            break;
        }
        case 12: {
            char x8;
            VCALLPV(*(void**)(s + 0x20), 0x28, &x8);
            unsigned long bflag = (x8 != 0);
            fn_804071E8(&v);
            v.tag = 0xc;
            *(unsigned char*)&v.val = (unsigned char)bflag;
            break;
        }
        case 16: {
            unsigned long count;
            VCALLPV(*(void**)(s + 0x20), 0x10, &count);
            if (count != 0) {
                long n = (long)count + 1;
                if (n < 0x400) n = 0x400;
                if (n > *(long*)(s + 0x28)) {
                    if (*(void**)(s + 0x24)) lbl_8054DA1C(*(void**)(s + 0x24));
                    *(void**)(s + 0x24) = lbl_8054DA18(n, 0);
                    *(long*)(s + 0x28) = n;
                }
                *(unsigned char*)(s + 0x2c) = 0;
                unsigned char* buf = *(unsigned char**)(s + 0x24);
                buf[count] = 0;
                VCALLBUF(*(void**)(s + 0x20), 0x2c, buf, count);
                fn_8039FB8C(obj3c, buf);
                if (v.tag == 0x10) {
                    fn_8039FB20((void*)v.val, obj3c);
                } else {
                    fn_804071E8(&v);
                    void* nw = lbl_8054DA18(0xc, 0);
                    if (nw) fn_8039A4D0(nw, obj3c);
                    v.val = (unsigned long)nw;
                }
                v.tag = 0x10;
                fn_8038F8CC(obj3c, 0);
                *(unsigned char*)(s + 0x2c) = 1;
            } else {
                fn_8039FB8C(obj30, lbl_8049E39C);
                if (v.tag == 0x10) {
                    fn_8039FB20((void*)v.val, obj30);
                } else {
                    fn_804071E8(&v);
                    void* nw = lbl_8054DA18(0xc, 0);
                    if (nw) fn_8039A4D0(nw, obj30);
                    v.val = (unsigned long)nw;
                }
                v.tag = 0x10;
                fn_8038F8CC(obj30, 0);
            }
            break;
        }
        case 17:
        case 18:
        case 21: {
            void* nw;
            if (*(unsigned char*)(lbl_8053FDD0 + 8)) nw = fn_80400B98(lbl_8053FDD0);
            else nw = lbl_8054DA18(0x18, 0);
            if (nw) {
                *(void**)nw = lbl_80498D10;
                *(void**)nw = lbl_80498DA0;
                *(void**)nw = lbl_8049DC20;
                ((unsigned long*)nw)[1] = 0;
                ((unsigned long*)nw)[2] = 0;
                ((unsigned long*)nw)[3] = 0;
                ((unsigned long*)nw)[4] = 0;
                *((unsigned char*)nw + 0x14) = 0;
            }
            VCALLPV(self, 0xac, nw);
            fn_804071E8(&v);
            v.tag = (op == 17) ? 0x11 : (op == 18) ? 0x12 : 0x15;
            v.val = (unsigned long)nw;
            break;
        }
        case 19: {
            unsigned long l28[2];
            l28[0] = 0;
            l28[1] = 0;
            VCALLPV(self, 0xe0, l28);
            fn_80407154(&v, l28);
            break;
        }
        case 20:
            fn_804071E8(&v);
            v.tag = 0x14;
            v.val = 0;
            break;
        default:
            break;
        }
        fn_804061EC(arg2, &key, &v);
        v.vptr = lbl_80497E64;
        fn_804071E8(&v);
    }
}
