// Magma handler/serializer group (packet D0731, 0x803F99AC-0x803FBDA0). Speed mode = default "magma" profile.

extern "C" {
void fn_803F96C8(void* self, void* a, void* b);    // base constructor
void fn_803F96F0(void* self, long del);            // base destructor
void* fn_804007E8(void* self);                     // base constructor (ser)
void* fn_80400800(void* self, long del);           // base destructor (ser)
void* fn_80402018(unsigned char c);                // class registered at an index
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
extern "C" void* fn_803F9DD8(void* self, void* a1, void* a2) {
    fn_803F96C8(self, a1, a2);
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

// Byte-order reader (loader +0x20). The read methods return the reader, so reads can be chained.
struct Reader {
    virtual void destroy(long);
    virtual Reader* readInt(void*);                // +0x0C
    virtual Reader* readUInt(void*);               // +0x10
    virtual Reader* readShort(void*);              // +0x14
    virtual void v4(); virtual void v5();
    virtual Reader* readByte(void*);               // +0x20
    virtual Reader* readFloat(void*);              // +0x24
    virtual Reader* readChar(void*);               // +0x28
    virtual void readBytes(void*, long);           // +0x2C
    void* source;                                  // +0x4: the stream it reads
};

struct Loader; struct Document;
// Any object made by the factories: type specific setup, then load(loader)
struct Part {
    virtual void destroy(long); virtual void v1(); virtual void v2(); virtual void* v3();
    virtual void load(Loader*);                    // +0x18
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void setOwner(Document*);              // +0x2C
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17();
    virtual void open(long, const char*, Document*);   // +0x50
};
struct PartFactory {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual Part* makePart54();                    // +0x1C
    virtual void v6();
    virtual Part* makePart58();                    // +0x24
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual Reader* makeOtherReader();             // +0x3C
    virtual void v14();
    virtual Part* makePage();                      // +0x44
};

extern void* (*lbl_8054DA18)(unsigned long, long);  // Magma new hook

// The loader itself. Slot k is at 8 + 4k:
//   s2/s3   (+0x010/+0x014) start of an object / property list (fn_803FA300 / fn_803FA348)
//   s75-s113 (+0x134-+0x1CC) add a block of n objects to one of the class pools (fn_804009EC)
//   s114-s152 (+0x1D0-+0x268) allow (1) or forbid (0) allocation from one of the class pools
#define SLOTS10(n)                                                                                                   \
    virtual void n##0(long); virtual void n##1(long); virtual void n##2(long); virtual void n##3(long);              \
    virtual void n##4(long); virtual void n##5(long); virtual void n##6(long); virtual void n##7(long);              \
    virtual void n##8(long); virtual void n##9(long)
struct Loader {
    virtual void s0(long); virtual void s1(long); virtual void s2(void*); virtual void s3(void*);
    virtual void s4(long); virtual void s5(long); virtual void s6(long); virtual void s7(long);
    virtual void s8(long); virtual void s9(long);
    SLOTS10(s1); SLOTS10(s2); SLOTS10(s3);
    virtual void s40(long); virtual void s41(void*); virtual void s42(long); virtual void s43(long);
    virtual void s44(long); virtual void s45(long); virtual void s46(long); virtual void s47(long);
    virtual void s48(long); virtual void s49(long); virtual void s50(long); virtual void s51(long);
    virtual void s52(long); virtual void s53(long); virtual void s54(void*); virtual void s55(long);
    virtual void s56(long); virtual void s57(long); virtual void s58(long); virtual void s59(long);
    SLOTS10(s6); SLOTS10(s7); SLOTS10(s8);
    SLOTS10(s9); SLOTS10(s10); SLOTS10(s11); SLOTS10(s12); SLOTS10(s13); SLOTS10(s14);
    virtual void s150(long); virtual void s151(long); virtual void s152(long);

    unsigned long n4, n8;                          // +0x4, +0x8: totals (HANDLER_803F96C8)
    void* pC;                                      // +0xC
    Part* p10;                                     // +0x10
    unsigned long n14;                             // +0x14
    void* p18;                                     // +0x18
    void* stream;                                  // +0x1C
    Reader* reader;                                // +0x20
    char* text;                                    // +0x24: text buffer, shared by all the reads
    long textCap;                                  // +0x28
    unsigned char textFree;                        // +0x2C: 0 while a caller uses the text buffer
    void* p30;                                     // +0x30
    unsigned char types[0xFF];                     // +0x34: file type number -> class index

    // reads n characters into the text buffer (at least 0x400 bytes, never shrinks) and terminates them
    char* readText(unsigned long& n) {
        long need = n + 1;
        if (need < 0x400) need = 0x400;
        if (need > textCap) {
            if (text) lbl_8054DA1C(text);
            text = (char*)lbl_8054DA18(need, 0);
            textCap = need;
        }
        textFree = 0;
        char* t = text;
        t[n] = 0;
        reader->readBytes(t, n);
        return t;
    }
};

extern "C" {
int strcmp(const char*, const char*);
unsigned char fn_80402354(void* p);                // class index of a class id (0 = unknown)
long fn_803FA130(Loader* self);
}
extern char lbl_805512E0;                          // "MAGMA" (small data)

extern "C" {
void* fn_803EA0CC();                               // factory (returns a new object)
void* fn_804006D0(void* obj, void* a, void* b);    // constructor with two arguments
void fn_803AD9AC(void* obj, void* a);
void memset(void*, int, unsigned long);
}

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
        long r31 = fn_803FA130((Loader*)self);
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

// 0x803FA130: file header reader ("MAGMA" magic, 0xAB tag, 0x1EAC58 word, count-prefixed table of bytes)
extern "C" long fn_803FA130(Loader* self) {
    char magic[6];
    long err;
    magic[5] = 0;
    err = 0;
    self->reader->readBytes(magic, 5);
    if (strcmp(magic, &lbl_805512E0) == 0) {
        unsigned long hdr;
        self->reader->readUInt(&hdr);
        // the tag is the first byte of the file; when it is not there, try the reader for the other byte order
        unsigned char tag = (hdr & 0xFF000000UL) >> 24;
        if (tag != 0xAB) {
            if (self->reader) self->reader->destroy(1);
            self->reader = ((PartFactory*)fn_803EA0CC())->makeOtherReader();
            if (!self->reader) return 1;
            self->reader->source = self->stream;
            tag = hdr & 0xFF;
        }
        if (tag == 0xAB) {
            unsigned long version;
            self->reader->readUInt(&version);
            if (version == 0x1EAC58UL) {
                unsigned char unused, count;
                self->reader->readChar(&unused);
                self->reader->readByte(&count);
                for (unsigned char i = 1; i < count; i++) {
                    unsigned long id;
                    self->reader->readUInt(&id);
                    if (id != 0) {
                        unsigned long key = id;
                        self->types[i] = fn_80402354(&key);
                    }
                }
            } else {
                err = 5;
            }
        } else {
            err = 6;
        }
    } else {
        err = 4;
    }
    return err;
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

extern "C" {
void* fn_804061EC(void* props, unsigned long* key, void* value);   // add or replace a property
void fn_80406288(void* props, unsigned long n);    // reserve room for n properties
void fn_804071E8(void* value);                     // clear: frees what the value owns
void fn_80407154(void* value, void* pair);         // set from a pair (type 0x13)
void* fn_80400B98(void* pool);                     // take an object from a class pool
void fn_8039FB8C(void* self, const char* s);       // string constructor
void* fn_8038F8CC(void* self, long del);           // string destructor
void fn_8039FB20(void* self, void* s);            // string assignment
void* fn_8039A4D0(void* self, void* s);            // string copy constructor
}
extern char lbl_80497E64[];                        // property value vtable
extern char lbl_8049E39C[];                        // ""
extern unsigned char lbl_8053FDD0[];                        // class pool of ObjectList (+8: allocation allowed)
extern char lbl_80498D10[];                        // ObjectList vtables, base classes first
extern char lbl_80498DA0[];
extern char lbl_8049DC20[];

struct MgmStr {                                    // short text in place (bit 31 clear) or a pointer at +8
    unsigned long w0, w1;
    char* w2;
    const char* str() const { return (w0 >> 31) == 0 ? (const char*)this + 1 : w2; }
    ~MgmStr() { MgmStr* t = this; if (t) fn_8038F8CC(t, 0); }
};

// property value: a type number and its data
struct MgmValue {
    void* vptr;                                    // +0x0
    long type;                                     // +0x4
    union { long i; float f; bool b; void* p; };   // +0x8

    MgmValue() { vptr = lbl_80497E64; type = 0; i = 0; }
    ~MgmValue() { vptr = lbl_80497E64; fn_804071E8(this); }
    void setInt(long x) { fn_804071E8(this); type = 2; i = x; }
    void setFloat(float x) { fn_804071E8(this); type = 7; f = x; }
    void setBool(bool x) { fn_804071E8(this); type = 0xC; b = x; }
    void setObject(long t, void* o) { fn_804071E8(this); type = t; p = o; }
    void setString(MgmStr& s) {
        if (type != 0x10) {
            fn_804071E8(this);
            void* n = lbl_8054DA18(sizeof(MgmStr), 0);
            if (n) fn_8039A4D0(n, &s);
            p = n;
        } else {
            fn_8039FB20(p, &s);
        }
        type = 0x10;
    }
    void setText(const char* t) {
        MgmStr s;
        fn_8039FB8C(&s, t);
        setString(s);
    }
};

struct ObjectList {
    void* vptr;
    unsigned long w4, w8, wC, w10;
    unsigned char b14;
    ObjectList() {
        vptr = lbl_80498D10;
        vptr = lbl_80498DA0;
        vptr = lbl_8049DC20;
        w4 = 0;
        w8 = 0;
        wC = 0;
        w10 = 0;
        b14 = 0;
    }
    void* operator new(unsigned long n) throw() {     // may return 0: `new` then skips the constructor
        if (lbl_8053FDD0[8]) return fn_80400B98(lbl_8053FDD0);
        return lbl_8054DA18(n, 0);
    }
};

// 0x803FA348: reads the property list of an object: its header (fn_803FA300), a count, then per property the key,
// the type and the value
// NONMATCHING: 97.9% register allocation only (same instructions); logic verified
extern "C" void fn_803FA348(Loader* self, void* props) {
    self->s2(props);
    unsigned long count = 0;
    self->reader->readUInt(&count);
    fn_80406288(props, count);
    for (unsigned long i = 0; i < count; i++) {
        MgmValue v;
        unsigned long rawKey;
        self->reader->readUInt(&rawKey);
        unsigned long key = rawKey;
        unsigned long type;
        self->reader->readUInt(&type);
        switch (type) {
        case 2: {
            long x;
            self->reader->readInt(&x);
            v.setInt(x);
            break;
        }
        case 7: {
            float x;
            self->reader->readFloat(&x);
            v.setFloat(x);
            break;
        }
        case 0x10: {
            unsigned long len;
            self->reader->readUInt(&len);
            const char* t = lbl_8049E39C;
            if (len != 0) {
                v.setText(self->readText(len));
                self->textFree = 1;
            } else {
                v.setText(t);
            }
            break;
        }
        case 0x11: {
            ObjectList* o = new ObjectList;
            self->s41(o);
            v.setObject(0x11, o);
            break;
        }
        case 0x12: {
            ObjectList* o = new ObjectList;
            self->s41(o);
            v.setObject(0x12, o);
            break;
        }
        case 0x15: {
            ObjectList* o = new ObjectList;
            self->s41(o);
            v.setObject(0x15, o);
            break;
        }
        case 0x13: {
            unsigned long pair[2];
            pair[0] = 0;
            pair[1] = 0;
            self->s54(pair);
            fn_80407154(&v, pair);
            break;
        }
        case 0x14:
            v.setObject(0x14, 0);
            break;
        case 0xC: {
            signed char x;
            self->reader->readChar(&x);
            v.setBool(x != 0);
            break;
        }
        }
        fn_804061EC(props, &key, &v);
    }
}

struct PtrVec { void** data; unsigned long size; unsigned long cap; };
struct Size2s {
    short a, b;
    void set(short x, short y) { a = x; b = y; }
};
// What the file describes: a set of pages with the fonts and textures they use
struct Document {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void accept(void* visitor);            // +0x18
    char pad4[0xC];
    PtrVec v10;                                    // +0x10
    PtrVec pages;                                  // +0x1C
    char pad28[0x1C];
    Size2s size44;                                 // +0x44
    Size2s size48;                                 // +0x48
    char pad4C[8];
    Part* p54;                                     // +0x54
    Part* p58;                                     // +0x58
};
struct FontSub { virtual void destroy(long); long ref; };
struct Font {                                      // reference counted: counter object at +0xC
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void load(Loader*);                    // +0x18
    unsigned long w4, w8;
    FontSub sub;                                   // +0xC
};
struct FontRef {
    Font* p;
    FontRef() {}
    FontRef(const FontRef& o) : p(o.p) { if (p) p->sub.ref++; }
    ~FontRef() {
        if (p) {
            FontSub* s = &p->sub;
            if (s->ref <= 1) {
                if (s) s->destroy(1);
            } else {
                s->ref = s->ref - 1;
            }
        }
    }
};
struct PartRef {                                   // the same count, as fn_803ADB34 takes it
    Font* p;
    PartRef(const FontRef& o) : p(o.p) { if (p) p->sub.ref++; }
    ~PartRef() {
        if (p) {
            if (p->sub.ref <= 1) {
                FontSub* s = &p->sub;
                if (s) s->destroy(1);
            } else {
                p->sub.ref = p->sub.ref - 1;
            }
        }
    }
};
struct PoolCounts { void* vptr; unsigned long c[65]; };    // visitor result: objects per class
struct Visitor8 { void* vptr; void* target; };
struct Visitor18 { void* vptr; unsigned long w[5]; };

extern "C" {
void fn_803F9740(Loader* self);
void fn_803F980C(Loader* self, Document* doc);
void fn_803F98F0(Loader* self, Document* doc);
void fn_803A283C(PtrVec* v, unsigned long n);      // reserve
void fn_803ADE8C(Document* doc, Part* page);       // add to +0x1C
void fn_803ADCA0(Document* doc, const char* name, Part* o);   // add a named object to +0x34
Part* fn_803ADD7C(Document* doc, const char* name);           // find a named object
void fn_803ADB34(Document* doc, const PartRef& f); // add to +0x28
void fn_803ADA54(Document* doc, Part* o);          // add to +0x5C
void fn_803ADF44(Document* doc, Part* o);          // add to +0x10
void fn_803AE0CC(Document* doc);
Part* fn_803AE264(Document* doc, MgmStr* name);    // page of that name
void fn_803ADE18(Document* doc, Part* page);       // current page
void fn_803EC994(void* fonts, void* path);
Part* fn_803ECF04(void* fonts, void* cls);
void fn_803ECA20(FontRef* out, void* fonts, const char* name, const char* file, void* cls, Document* doc);
Part* fn_803ECF38(void* fonts);
Part* fn_803EB944(void* factory, void* cls);
void fn_803E9F94(void* mgr, Part* o);
void fn_803E224C();
void fn_80416364(PoolCounts* self);
void fn_80416424(PoolCounts* self, short del);
void fn_803A61FC(Visitor8* self, PoolCounts* counts);
void fn_803A6210(Visitor8* self, short del);
void fn_8041513C(Visitor18* self, Visitor8* v);
void fn_80415168(Visitor18* self, short del);
void fn_80414D6C(Visitor8* self, Visitor18* v);
void fn_80414D80(Visitor8* self, short del);
void* fn_803FBD98(unsigned char c);
void* fn_803FBDA0(unsigned char c);
}
extern void* lbl_8054EC90;                         // font manager
extern void* lbl_8054ECB0;

// 0x803FA8C0: loads a whole document. The file starts with 65 object counts (by class): each class pool gets a block of
// that size before its objects are read. At the end the objects of the document are counted (visitor), the pools get a
// second block of the counted size, and allocation from the pools is switched off again.
// NONMATCHING: 99.6% registers saved with stmw instead of _savegpr_22 (use_lmw_stmw); logic verified
extern "C" void fn_803FA8C0(Loader* self, Document* doc) {
    unsigned long expected[65];
    fn_803F9740(self);
    for (long i = 0; i < 65; i++) self->reader->readInt(&expected[i]);
    self->s106(expected[52]);
    self->s107(expected[53]);
    self->s108(expected[54]);
    self->s3(doc);

    short w1, h1;
    self->reader->readShort(&w1)->readShort(&h1);
    doc->size44.set(w1, h1);
    short w2, h2;
    self->reader->readShort(&w2)->readShort(&h2);
    doc->size48.set(w2, h2);

    unsigned long pageCount, n40;
    self->reader->readUInt(&pageCount)->readUInt(&n40);
    self->s75(pageCount);
    self->s76(n40);
    if (pageCount > doc->pages.cap) fn_803A283C(&doc->pages, pageCount);
    for (unsigned long i = 0; i < pageCount; i++) {
        Part* page = ((PartFactory*)fn_803EA0CC())->makePage();
        page->load(self);
        fn_803ADE8C(doc, page);
    }
    self->s114(0);
    self->s115(0);

    void* fonts = lbl_8054EC90;
    fn_803EC994(fonts, self->p10->v3());

    // named resources: type, file, name
    unsigned long resCount;
    self->reader->readUInt(&resCount);
    for (unsigned long i = 0; i < resCount; i++) {
        unsigned char type;
        self->reader->readByte(&type);
        Part* res = fn_803ECF04(lbl_8054EC90, fn_803FBD98(self->types[type]));
        unsigned long fileLen;
        self->reader->readUInt(&fileLen);
        char* file = self->readText(fileLen);
        if (res) {
            res->open(0, file, doc);
            res->load(self);
        }
        self->textFree = 1;
        unsigned long nameLen;
        self->reader->readUInt(&nameLen);
        char* name = self->readText(nameLen);
        if (res) fn_803ADCA0(doc, name, res);
        self->textFree = 1;
    }

    // fonts: type, name, file; a name the document already has is skipped
    unsigned long fontCount;
    self->reader->readUInt(&fontCount);
    for (unsigned long i = 0; i < fontCount; i++) {
        unsigned char type;
        unsigned long len;
        self->reader->readByte(&type)->readUInt(&len);
        MgmStr name;
        fn_8039FB8C(&name, self->readText(len));
        self->textFree = 1;
        self->reader->readUInt(&len);
        MgmStr file;
        fn_8039FB8C(&file, self->readText(len));
        self->textFree = 1;
        if (!fn_803ADD7C(doc, name.str())) {
            FontRef font;
            void* cls = fn_803FBD98(self->types[type]);
            fn_803ECA20(&font, lbl_8054EC90, name.str(), file.str(), cls, doc);
            if (font.p) {
                font.p->load(self);
                fn_803ADB34(doc, PartRef(font));
            }
        }
        self->textFree = 1;
    }

    unsigned long n24;
    self->reader->readUInt(&n24);
    for (unsigned long i = 0; i < n24; i++) {
        Part* o = fn_803ECF38(lbl_8054EC90);
        o->load(self);
        fn_803ADA54(doc, o);
    }

    self->s77(expected[0]);
    self->s78(expected[1]);
    self->s79(expected[2]);
    self->s80(expected[3]);
    self->s81(expected[4]);
    self->s82(expected[5]);
    self->s83(expected[6]);
    self->s84(expected[51]);
    self->s85(expected[7]);
    self->s86(expected[8]);
    self->s87(expected[11]);
    self->s88(expected[12]);
    self->s89(expected[13]);
    self->s90(expected[15]);
    self->s91(expected[16]);
    self->s92(expected[17]);
    self->s93(expected[18]);
    self->s94(expected[20]);
    self->s95(expected[23]);
    self->s96(expected[24]);
    self->s97(expected[26]);
    self->s98(expected[27]);
    self->s99(expected[28]);
    self->s100(expected[29]);
    self->s101(expected[30]);
    self->s102(expected[50]);
    self->s103(expected[31]);
    self->s105(expected[49]);
    self->s104(expected[64]);
    self->s109(expected[55]);
    self->s110(expected[56]);
    self->s111(expected[57]);
    self->s112(expected[58]);
    self->s113(expected[59]);

    unsigned long n20;
    self->reader->readUInt(&n20);
    if (n20 > doc->v10.cap) fn_803A283C(&doc->v10, n20);
    for (unsigned long i = 0; i < n20; i++) {
        unsigned char type;
        self->reader->readByte(&type);
        void* o = fn_803FBDA0(self->types[type]);     // the class, then the object made from it
        o = fn_803EB944(fn_803EA0CC(), o);
        ((Part*)o)->load(self);
        fn_803ADF44(doc, (Part*)o);
    }
    fn_803AE0CC(doc);

    signed char has54;
    self->reader->readChar(&has54);
    if (has54 == 1) {
        Part* o = ((PartFactory*)fn_803EA0CC())->makePart54();
        doc->p54 = o;
        o->setOwner(doc);
        o->load(self);
        fn_803E9F94(lbl_8054ECB0, doc->p54);
    }
    signed char has58;
    self->reader->readChar(&has58);
    if (has58 == 1) {
        Part* o = ((PartFactory*)fn_803EA0CC())->makePart58();
        o->load(self);
        doc->p58 = o;
    }

    // name of the first page
    unsigned long len;
    self->reader->readUInt(&len);
    if (len != 0) {
        Part* page;
        {
            MgmStr name;
            fn_8039FB8C(&name, self->readText(len));
            page = fn_803AE264(doc, &name);
        }
        fn_803ADE18(doc, page);
        self->textFree = 1;
    }

    // count the objects of the document by class, and add a pool block for as many again
    fn_803F980C(self, doc);
    PoolCounts counts;
    fn_80416364(&counts);
    Visitor8 v50;
    fn_803A61FC(&v50, &counts);
    Visitor18 v80;
    fn_8041513C(&v80, &v50);
    Visitor8 v48;
    fn_80414D6C(&v48, &v80);
    doc->accept(&v48);

    self->s77(counts.c[0]);
    self->s78(counts.c[1]);
    self->s79(counts.c[2]);
    self->s80(counts.c[3]);
    self->s81(counts.c[4]);
    self->s82(counts.c[5]);
    self->s83(counts.c[6]);
    self->s84(counts.c[51]);
    self->s85(counts.c[7]);
    self->s86(counts.c[8]);
    self->s87(counts.c[11]);
    self->s88(counts.c[12]);
    self->s89(counts.c[13]);
    self->s90(counts.c[15]);
    self->s91(counts.c[16]);
    self->s92(counts.c[17]);
    self->s93(counts.c[18]);
    self->s94(counts.c[20]);
    self->s95(counts.c[23]);
    self->s96(counts.c[24]);
    self->s97(counts.c[26]);
    self->s98(counts.c[27]);
    self->s99(counts.c[28]);
    self->s100(counts.c[29]);
    self->s101(counts.c[30]);
    self->s102(counts.c[50]);
    self->s103(counts.c[31]);
    self->s106(counts.c[52]);
    self->s107(counts.c[53]);
    self->s108(counts.c[54]);
    self->s104(counts.c[64]);
    self->s109(counts.c[55]);
    self->s110(counts.c[56]);
    self->s111(counts.c[57]);
    self->s112(counts.c[58]);
    self->s113(counts.c[59]);
    fn_803F98F0(self, doc);

    // stop allocating from the pools: later objects come from the heap
    self->s116(0);
    self->s117(0);
    self->s118(0);
    self->s119(0);
    self->s120(0);
    self->s121(0);
    self->s122(0);
    self->s123(0);
    self->s124(0);
    self->s125(0);
    self->s126(0);
    self->s127(0);
    self->s128(0);
    self->s129(0);
    self->s130(0);
    self->s131(0);
    self->s132(0);
    self->s133(0);
    self->s134(0);
    self->s135(0);
    self->s136(0);
    self->s137(0);
    self->s138(0);
    self->s139(0);
    self->s140(0);
    self->s141(0);
    self->s142(0);
    self->s152(0);
    self->s144(0);
    self->s145(0);
    self->s146(0);
    self->s143(0);
    self->s147(0);
    self->s148(0);
    self->s149(0);
    self->s150(0);
    self->s151(0);
    fn_803E224C();
    fn_80414D80(&v48, -1);
    fn_80415168(&v80, -1);
    fn_803A6210(&v50, -1);
    fn_80416424(&counts, -1);
}

// 0x803FBD98 / 0x803FBDA0: class of a class index (tail call of fn_80402018 with the argument truncated to a byte)
extern "C" void* fn_803FBD98(unsigned char c) { return fn_80402018(c); }
extern "C" void* fn_803FBDA0(unsigned char c) { return fn_80402018(c); }
