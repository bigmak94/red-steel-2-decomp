struct Byte4 { unsigned char c; char pad[3]; };   // a byte temporary in its own 4-byte stack slot

// Magma widget packet D0694 (0x803DDD9C-0x803DE874), speed mode (default "magma" profile).
// Virtual slot n of a class is at vptr + 8 + 4*n, so a call through offset 0xNN is slot (0xNN-8)/4.

struct Obj {                                       // generic widget/item object (only used slots typed)
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual long v17();                            // 0x4C
    virtual void v18(); virtual void v19();
    virtual long v20(unsigned char*);              // 0x58
    virtual void v21();
    virtual void v22(unsigned char*, long);        // 0x60
    virtual long v23(unsigned char*);              // 0x64
    virtual void v24(); virtual void v25();
    virtual long v26(unsigned char*);              // 0x70
    virtual void v27(); virtual void v28();
    virtual void v29(unsigned char*);              // 0x7C
    virtual void v30(unsigned char*);              // 0x80
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual long v37(void*);                       // 0x9C
};

struct Elem {                                      // refcounted list element (fn_803D6310 output)
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual long v22(unsigned char*, long, long, void*, long*);   // 0x60
};

struct Sub {                                       // sub-object at element +4
    virtual void v0(long);                         // 0x8
};

struct ElemRef {                                   // element layout: vptr, sub-object, count, flag
    void* vptr; void* sub; long count; unsigned char flag;
};

struct WidObj {                                    // widget: field 0x14 (flags block), 0x30 (list)
    void* vptr; char p4[0x10]; void* d14; char p18[0x18]; void* d30;
};

struct WidD { char p[0x10]; unsigned char flags; };   // target of d14: bit 0x80 of byte 0x10

struct Rec2 {                                      // local copy of an 0x10-byte record (member-wise)
    long a; short b; short c; unsigned char d; unsigned char pad[3]; long e;
};

extern "C" {
void fn_803D9E40(void*);
void fn_803D9ECC(void*, long);
long fn_80400FC8(void*, void*);
void fn_80400E64(void*, void*);
long fn_803DA124(void*, unsigned char*);
long fn_803DA230(void*);
long fn_803DA2C4(void*, unsigned char*);
long fn_803DA3FC(void*, unsigned char*);
long fn_803DA534(void*, unsigned char*);
long fn_803DA824(void*);
long fn_803DA92C(void*);
void* fn_803DE554(void*);
void* fn_803DE54C(void*);
void* fn_803B780C(void*);
void* fn_803B7814(void*);
long fn_803D4C30(void*, unsigned char*);
long fn_803D7C98(void*, unsigned char*);
void fn_803D6C4C(void*, void*);
long fn_803D6C0C(void*);
void* fn_803D6BF4(void*);
void fn_803D6BE4(void*);
void fn_803D6310(void**, void*, long);
void* fn_803D3A90(unsigned char*);
long fn_803A00FC(void*, long, void*);
long fn_803D11C0(void*, void*, long);
long fn_803D1558(void*, void*, long);
long fn_803D18B4(void*, void*, long);
long fn_803D1CD4(void*, void*, long);
void fn_803DADA0(void*);
void fn_803DAC44(void*);
void fn_803DAEFC(void*);
void fn_803DB078(void*);
void fn_803DEC08(void*, void*);
}
extern char lbl_8049B8A8[];
extern char lbl_80544610[];
extern void (*lbl_8054DA1C)(void*);               // delete hook of Magma (called through a pointer)

// 0x803DDD9C: constructor (base ctor, then vptr store, returns this)
extern "C" void* fn_803DDD9C(void* self) {
    fn_803D9E40(self);
    *(void**)self = lbl_8049B8A8;
    return self;
}

// 0x803DDDD8: scalar deleting destructor
extern "C" void* fn_803DDDD8(void* self, short del) {
    if (self) {
        fn_803D9ECC(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80544610, self)) fn_80400E64(lbl_80544610, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803DDE6C / 0x803DDE8C: other->v37(self) (tail call)
extern "C" long fn_803DDE6C(void* self, void* other) {
    return ((Obj*)other)->v37(self);
}
extern "C" long fn_803DDE8C(void* self, void* other) {
    return ((Obj*)other)->v37(self);
}

// 0x803DDE88: empty
extern "C" void fn_803DDE88() {}

// 0x803DDEA8: test one byte through the sub-object and the 0x14 target
extern "C" long fn_803DDEA8(void* self, unsigned char* p) {
    Byte4 a;
    a.c = *p;
    if (fn_803DA124(self, &a.c) == 0) return 0;
    void* o = fn_803DE554(self);
    if (o != 0) {
        Byte4 b;
        b.c = *p;
        return fn_803D4C30(o, &b.c) != 0;
    }
    return 0;
}

// 0x803DDF30: iterate the list of self, true if an item's v17() is nonzero
extern "C" long fn_803DDF30(void* self) {
    long it[4];
    if (fn_803DA230(self) == 0) return 0;
    void* o = fn_803DE554(self);
    if (o != 0) {
        fn_803D6C4C(it, o);
        while (fn_803D6C0C(it) == 0) {
            if (((Obj*)fn_803D6BF4(it))->v17() != 0) return 1;
            fn_803D6BE4(it);
        }
    }
    return 0;
}

// 0x803DDFD0: iterate the list, true if an item's v20(*p) is nonzero
// NONMATCHING: 100.0% (rounded; not byte-exact) iterator loop, register order of the item test
extern "C" long fn_803DDFD0(void* self, unsigned char* p) {
    unsigned char a = *p;
    if (fn_803DA2C4(self, &a) == 0) return 0;
    void* o = fn_803DE554(self);
    if (o != 0) {
        long it[2];
        fn_803D6C4C(it, o);
        while (fn_803D6C0C(it) == 0) {
            Obj* item = (Obj*)fn_803D6BF4(it);
            unsigned char b = *p;
            if (item->v20(&b) != 0) return 1;
            fn_803D6BE4(it);
        }
    }
    return 0;
}

// 0x803DE094: as 0x803DDFD0 with a DA3FC test and item slot 0x64
// NONMATCHING: 100.0% (rounded; not byte-exact) iterator loop, register order of the item test
extern "C" long fn_803DE094(void* self, unsigned char* p) {
    unsigned char a = *p;
    if (fn_803DA3FC(self, &a) == 0) return 0;
    void* o = fn_803DE554(self);
    if (o != 0) {
        long it[2];
        fn_803D6C4C(it, o);
        while (fn_803D6C0C(it) == 0) {
            Obj* item = (Obj*)fn_803D6BF4(it);
            unsigned char b = *p;
            if (item->v23(&b) != 0) return 1;
            fn_803D6BE4(it);
        }
    }
    return 0;
}

// 0x803DE158: as 0x803DE094 with DA534 and item slot 0x70
// NONMATCHING: 100.0% (rounded; not byte-exact) iterator loop, register order of the item test
extern "C" long fn_803DE158(void* self, unsigned char* p) {
    unsigned char a = *p;
    if (fn_803DA534(self, &a) == 0) return 0;
    void* o = fn_803DE554(self);
    if (o != 0) {
        long it[2];
        fn_803D6C4C(it, o);
        while (fn_803D6C0C(it) == 0) {
            Obj* item = (Obj*)fn_803D6BF4(it);
            unsigned char b = *p;
            if (item->v26(&b) != 0) return 1;
            fn_803D6BE4(it);
        }
    }
    return 0;
}

// 0x803DE21C: self->v23(*p) == 0: self->v22(*p,1); element test; DA824
// NONMATCHING: 99.9% stack slot / branch layout of the byte temporaries
extern "C" long fn_803DE21C(void* self, unsigned char* p) {
    Byte4 a;
    a.c = *p;
    if (((Obj*)self)->v23(&a.c) == 0) {
        Byte4 b;
        b.c = *p;
        ((Obj*)self)->v22(&b.c, 1);
        if (fn_803DE54C(self) != 0) {
            Byte4 c;
            c.c = *p;
            Obj* t = (Obj*)fn_803D3A90(&c.c);
            if (t != 0) {
                Byte4 d;
                d.c = *p;
                t->v29(&d.c);
            }
        }
        return fn_803DA824(self);
    }
    return 0;
}

// 0x803DE2EC: self->v23(*p) != 0: self->v22(*p,0); element test; DA92C
// NONMATCHING: 99.9% stack slot / branch layout of the byte temporaries
extern "C" long fn_803DE2EC(void* self, unsigned char* p) {
    Byte4 a;
    a.c = *p;
    if (((Obj*)self)->v23(&a.c) != 0) {
        Byte4 b;
        b.c = *p;
        ((Obj*)self)->v22(&b.c, 0);
        if (fn_803DE54C(self) != 0) {
            Byte4 c;
            c.c = *p;
            Obj* t = (Obj*)fn_803D3A90(&c.c);
            if (t != 0) {
                Byte4 d;
                d.c = *p;
                t->v30(&d.c);
            }
        }
        return fn_803DA92C(self);
    }
    return 0;
}

// 0x803DE3BC: loop over the list, element->v22(...) on each flagged element, refcount release
// NONMATCHING: 94.4% loop entry jump missing (8 bytes short); register numbering of count/index/found
extern "C" long fn_803DE3BC(void* self, unsigned char* b, long a2, long a3, long* out) {
    struct Ctx {
        long a; long b2; short c; short d; unsigned char e; unsigned char pad[0x10 - 0x0D];
        long f20; long f24; long f28; long f2c; long f30; long a2f; long a3f; void* d14f; long res;
    } ctx;
    ctx.a = 0; ctx.b2 = 0; ctx.c = 0; ctx.d = 0; ctx.e = 0xFF;
    ctx.f20 = 0; ctx.f24 = -1; ctx.f28 = 0; ctx.f2c = 0; ctx.f30 = 0; ctx.d14f = 0; ctx.res = 0;
    ctx.a2f = a2; ctx.a3f = a3;
    ctx.d14f = ((WidObj*)self)->d14;
    fn_803A00FC(self, 0xF, &ctx.a);
    if (ctx.res != 0) {
        *out = ctx.res;
        return 1;
    }
    void* lst = ((WidObj*)self)->d30;
    long found;
    long count;
    if (lst != 0) count = *(long*)((char*)lst + 4);
    else count = 0;
    long i;
    for (i = 0; i < count; i++) {
        void* el;
        fn_803D6310(&el, self, i);
        void* d14 = ((WidObj*)self)->d14;
        unsigned char c = *b;
        found = 0;
        if (((ElemRef*)el)->flag != 0) {
            unsigned char bb = c;
            if (((Elem*)el)->v22(&bb, a2, a3, d14, out) != 0) found = 1;
        }
        if (el != 0) {
            ElemRef* e = (ElemRef*)el;
            long cnt = e->count;
            if (cnt <= 1) {
                Sub* s = (Sub*)((char*)e + 4);
                if (s != 0) s->v0(1);
            } else {
                e->count = cnt - 1;
            }
        }
        if (found != 0) return 1;
    }
    return 0;
}

// 0x803DE54C / 0x803DE554: tail calls on this->0x14
extern "C" void* fn_803DE54C(void* self) {
    return fn_803B780C(((WidObj*)self)->d14);
}
extern "C" void* fn_803DE554(void* self) {
    return fn_803B7814(((WidObj*)self)->d14);
}

// 0x803DE55C: flag test, record test, then fn_803B780C + fn_803D11C0
extern "C" long fn_803DE55C(void* self, unsigned char* rec, long a2) {
    fn_803DADA0(self);
    long found = 0;
    WidD* d = (WidD*)((WidObj*)self)->d14;
    if (((d->flags >> 7) & 1) != 0) {
        unsigned char b = rec[6];
        if (fn_803D7C98(self, &b) != 0) found = 1;
    }
    if (found != 0) {
        void* r = fn_803B780C(((WidObj*)self)->d14);
        return fn_803D11C0(r, rec, a2);
    }
    return 0;
}

// 0x803DE604: as 0x803DE55C with fn_803DAC44 and fn_803D1558
extern "C" long fn_803DE604(void* self, unsigned char* rec, long a2) {
    fn_803DAC44(self);
    long found = 0;
    WidD* d = (WidD*)((WidObj*)self)->d14;
    if (((d->flags >> 7) & 1) != 0) {
        unsigned char b = rec[6];
        if (fn_803D7C98(self, &b) != 0) found = 1;
    }
    if (found != 0) {
        void* r = fn_803B780C(((WidObj*)self)->d14);
        return fn_803D1558(r, rec, a2);
    }
    return 0;
}

// 0x803DE6AC: as 0x803DE604 with record byte 8, fn_803DAEFC, fn_803D18B4 (record copy by member)
extern "C" long fn_803DE6AC(void* self, unsigned char* rec, long a2) {
    fn_803DAEFC(self);
    long found = 0;
    WidD* d = (WidD*)((WidObj*)self)->d14;
    if (((d->flags >> 7) & 1) != 0) {
        unsigned char b = rec[8];
        if (fn_803D7C98(self, &b) != 0) found = 1;
    }
    if (found != 0) {
        void* r = fn_803B780C(((WidObj*)self)->d14);
        Rec2 t;
        t.a = *(long*)(rec + 0);
        t.b = *(short*)(rec + 4);
        t.c = *(short*)(rec + 6);
        t.d = rec[8];
        t.e = *(long*)(rec + 0xC);
        fn_803DEC08(self, &t);
        return fn_803D18B4(r, &t, a2);
    }
    return 0;
}

// 0x803DE790: as 0x803DE6AC with fn_803DB078 and fn_803D1CD4
extern "C" long fn_803DE790(void* self, unsigned char* rec, long a2) {
    fn_803DB078(self);
    long found = 0;
    WidD* d = (WidD*)((WidObj*)self)->d14;
    if (((d->flags >> 7) & 1) != 0) {
        unsigned char b = rec[8];
        if (fn_803D7C98(self, &b) != 0) found = 1;
    }
    if (found != 0) {
        void* r = fn_803B780C(((WidObj*)self)->d14);
        Rec2 t;
        t.a = *(long*)(rec + 0);
        t.b = *(short*)(rec + 4);
        t.c = *(short*)(rec + 6);
        t.d = rec[8];
        t.e = *(long*)(rec + 0xC);
        fn_803DEC08(self, &t);
        return fn_803D1CD4(r, &t, a2);
    }
    return 0;
}
