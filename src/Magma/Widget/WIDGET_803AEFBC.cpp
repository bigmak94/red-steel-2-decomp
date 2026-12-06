// Magma widget TU (packet D0629, speed mode = default "magma" profile).
// Class kit of the widget class at 0x803AEFBC: class-id getters, QueryInterface-style casts, a ref-counted
// element list (Buf: data/size/cap/link/begin, elements are pointers to ref-counted objects) with its
// insert, release and storage functions.

extern "C" {
void fn_804012AC(void*);
void fn_804012E8(void* self, long del);
void fn_804008CC(void* self, long del);
void fn_80402030(void*);
void* __register_global_object(void* obj, void* dtor, void* chain);
void fn_802A5A10(void* p);                        // operator delete
void fn_803A12E0(void);                           // length_error (fprintf + abort)
int fprintf(void* stream, const char* fmt, ...);
void abort(void);
int __ptmf_test(void* p);
}

extern char __files[];
extern char lbl_804991D8[];                       // string pool of the TU (error text at +0x73)
extern void* (*lbl_8054DA18)(unsigned long, void*);
extern char lbl_80544948[0x10];                   // heap object passed to the allocator (pointer at +0)
extern void (*lbl_8054DA1C)(void*);               // Magma delete hook
extern char lbl_80540400[];                       // static object returned by fn_803AFD48/54

extern unsigned long lbl_80550FE4, lbl_80551228, lbl_80550FE0, lbl_80550FB8, lbl_80551370, lbl_80551150;
extern unsigned long lbl_80550FC0, lbl_80550FA8, lbl_80550FE8;

struct ClassDesc {                                // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_805400D0;

struct Obj {                                      // virtual deleting dtor at slot 0 (offset 8)
    virtual void v0(long del);
    long rc;                                      // +0x4 relative to the object
};
struct Pt { char pad[8]; short x, y; };
struct Xy { short x, y; };
struct Shim {                                     // virtual slot 3 (offset 0x14) returns an (x,y) pair
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual Pt* v3(unsigned long id);
};
struct Elem { char pad[0xc]; Obj obj; };          // list element: its object sits at +0xc (refcount at +0x10)
struct Buf {                                      // data, size, cap, link (temporaries), begin
    Elem** data; long size; long cap; void* link; long begin;
};

extern "C" void fn_803AF598(Buf* t, unsigned long cap, void* unused);
extern "C" void fn_803AF620(Buf* self, unsigned long k, void* unused);
extern "C" void* fn_803AF47C(Buf* self, short del);

// 0x803AEFBC: QueryInterface by id (self or 0)
extern "C" void* fn_803AEFBC(void* self, unsigned long id) {
    if (id == lbl_80550FE4) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803AEFDC: class id
extern "C" unsigned long fn_803AEFDC() { return lbl_80550FE4; }

// 0x803AEFE4 / 0x803AEFF0: address of the class descriptor
extern "C" void* fn_803AEFE4() { return &lbl_805400D0; }
extern "C" void* fn_803AEFF0() { return &lbl_805400D0; }

// 0x803AEFFC: class id
extern "C" unsigned long fn_803AEFFC() { return lbl_80550FE0; }

// 0x803AF004 / 0x803AF054: QueryInterface by id (self or 0)
extern "C" void* fn_803AF004(void* self, unsigned long id) {
    if (id == lbl_80550FE0) return self;
    if (id == lbl_80550FB8) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803AF054(void* self, unsigned long id) {
    if (id == lbl_80550FE0) return self;
    if (id == lbl_80550FB8) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803AF0A4: insert n copies of *src at the end (build a new buffer: new elements, then old ones
// copied backwards, then swap with self, then release the old storage through fn_803AF47C)
// NONMATCHING: 94.6% register allocation of the growth temporaries and the copy-back loop (stack slots, r4/r5 order)
extern "C" void fn_803AF0A4(Buf* self, long n, Elem** src) {
    unsigned long ga, gb;
    Buf t;
    unsigned long extra;
    unsigned long cap = self->cap;
    unsigned long newcap;
    t.data = 0; t.size = 0; t.cap = 0; t.link = &self->cap; t.begin = 0;
    extra = self->size + n - cap;
    if (extra > 0x3FFFFFFFUL - cap) fn_803A12E0();
    if (cap < 0x15555555UL) {
        ga = ((cap + 1) * 3) / 5;
        unsigned long* m = ga >= extra ? &ga : &extra;
        newcap = cap + *m;
    } else if (cap < 0x2AAAAAAAUL) {
        gb = (cap + 1) >> 1;
        unsigned long* m = gb >= extra ? &gb : &extra;
        newcap = cap + *m;
    } else {
        newcap = 0x3FFFFFFFUL;
    }
    unsigned char dummy = 0;
    fn_803AF598(&t, newcap, &dummy);
    t.begin = self->size;
    Elem** dst = (Elem**)((char*)t.data + self->size * 4 + t.size * 4);
    for (long k = n; k != 0; k--) {
        if (dst) {
            *dst = *src;
            if (*dst) (*dst)->obj.rc++;
        }
        dst++;
        t.size++;
    }
    Elem** send = (Elem**)((char*)self->data + self->size * 4);
    Elem** sbeg = self->data;
    dst = (Elem**)((char*)t.data + t.begin * 4);
    if ((unsigned long)send > (unsigned long)sbeg) {
        unsigned long cnt = ((unsigned long)send + 3 - (unsigned long)sbeg) >> 2;
        while (cnt--) {
            send--;
            dst--;
            if (dst) {
                *dst = *send;
                if (*dst) (*dst)->obj.rc++;
            }
            t.begin--;
            t.size++;
        }
    }
    long c = self->cap; self->cap = t.cap; t.cap = c;
    Elem** d = self->data; self->data = t.data; t.data = d;
    long sz = self->size; self->size = t.size; t.size = sz;
    fn_803AF47C(&t, -1);
}

// 0x803AF304: new capacity for an insert of `extra` elements
// NONMATCHING: 99.7% register allocation of the growth temporaries
extern "C" unsigned long fn_803AF304(Buf* self, unsigned long extra) {
    unsigned long cap = self->cap;
    if (extra > 0x3FFFFFFFUL - cap) fn_803A12E0();
    if (cap < 0x15555555UL) {
        unsigned long a = ((cap + 1) * 3) / 5;
        unsigned long* m = a >= extra ? &a : &extra;
        return cap + *m;
    }
    if (cap < 0x2AAAAAAAUL) {
        unsigned long b = (cap + 1) >> 1;
        unsigned long* m = b >= extra ? &b : &extra;
        return cap + *m;
    }
    return 0x3FFFFFFFUL;
}

// 0x803AF3DC: xy += o->v3(lbl_80550FE8) (x and y as shorts); returns self
// NONMATCHING: 99.8% register allocation
extern "C" void* fn_803AF3DC(void* self, Xy* xy, Shim* o) {
    Pt* p = o ? o->v3(lbl_80550FE8) : 0;
    Xy r;
    r.x = (short)(xy->x + p->x);
    r.y = (short)(xy->y + p->y);
    Xy s = r;
    *xy = s;
    return self;
}

// 0x803AF47C: release the elements [begin, begin+size) (refcount down, delete at zero), free the storage,
// delete self when del > 0
extern "C" void* fn_803AF47C(Buf* self, short del) {
    if (self) {
        Elem** beg = (Elem**)((char*)self->data + self->begin * 4);
        Elem** p = (Elem**)((char*)beg + self->size * 4);
        while (p > beg) {
            p--;
            if (p == 0) continue;
            if (*p == 0) continue;
            Obj* o = &(*p)->obj;
            if (o->rc <= 1) {
                if (o) o->v0(1);
            } else {
                o->rc--;
            }
        }
        self->size = 0;
        if (self && self->data) {
            unsigned char dummy = 0;
            fn_803AF620(self, 0, &dummy);
            lbl_8054DA1C(self->data);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803AF598: allocate storage for cap elements from the heap object, keep cap
// NONMATCHING: 98.2% fprintf argument register order (the format string is built in r3 in the original)
extern "C" void fn_803AF598(Buf* self, unsigned long cap, void* unused) {
    if (cap > 0x3FFFFFFFUL) {
        const char* msg = lbl_804991D8 + 0x73;
        fprintf(__files + 0xa0, msg);
        abort();
    }
    self->data = (Elem**)lbl_8054DA18(cap * 4, *(void**)lbl_80544948);
    self->cap = cap;
}

// 0x803AF620: drop the last k elements (release refs), size -= k
extern "C" void fn_803AF620(Buf* self, unsigned long k, void* unused) {
    Elem** p = (Elem**)((char*)self->data + self->size * 4);
    self->size -= k;
    while (k != 0) {
        p--;
        if (p != 0) {
            if (*p != 0) {
                Obj* o = &(*p)->obj;
                if (o->rc <= 1) {
                    if (o) o->v0(1);
                } else {
                    o->rc--;
                }
            }
        }
        k--;
    }
}

// 0x803AF6C8: static initialiser of this TU: class descriptor, registrar (six levels), the 4-entry table
// lbl_805400F8 (each entry: name, count, x, v[3], w[3], z; entries with count != 0 call fn_803F0E08), a zeroed
// object at lbl_80540198, and three more registrars with their destructors
struct Ent { const char* name; long cnt; long x; long v[3]; long w[3]; unsigned char z; char pad[3]; };
extern Ent lbl_805400F8[4];
extern "C" {
void fn_803F0E08(void* self, void* ent);
void fn_8040085C(void* obj, unsigned long n, long a, long b, const char* s);
void* fn_803AE87C(void* self, short del);
void fn_804012AC(void*);
void fn_80402030(void*);
void* fn_803AFC68(void* self, short del);
void* fn_803AFBFC(void* self, short del);
void* fn_803AFB9C(void* self, short del);
void* fn_803AFB3C(void* self, short del);
}
extern char lbl_804991B8[], lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[];
extern char lbl_8054D898, lbl_8054EC88;
extern char lbl_80497E88[], lbl_80498D70[], lbl_804990E0[], lbl_8049CAC8[], lbl_805400E8[];
extern long lbl_8042DF28[3];
extern long lbl_80499110[3], lbl_8049911C[3], lbl_80499128[3], lbl_80499134[3], lbl_80499140[3], lbl_8049914C[3];
extern char lbl_80499158[], lbl_80499168[], lbl_80499188[], lbl_80499198[], lbl_804991D8[], lbl_80497468[];
extern char lbl_8054037C[], lbl_805403A4[], lbl_805403CC[], lbl_805403D8[], lbl_80540198[];
extern char lbl_8054EC9C, lbl_8054EC9D, lbl_8054EC9E, lbl_8054EC9F;
extern void* lbl_8054EC8C;
extern void* lbl_8054EC94;
extern void* lbl_8054EC98;
extern void* lbl_80540388;
extern void* lbl_805403B0;

// NONMATCHING: 64.9% the zeroing loop is unrolled 8x (the original keeps a 58-iteration loop); table fill register order
extern "C" void fn_803AF6C8() {
    ClassDesc* d = &lbl_805400D0;
    d->name = lbl_804991D8 + 0x87;
    d->idptr = &lbl_8054D898;
    d->p8 = 0;
    d->pC = &lbl_8054EC88;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EC8C);
    lbl_8054EC8C = lbl_80497EA0; fn_80402030(&lbl_8054EC8C);
    lbl_8054EC8C = lbl_80498DE8; fn_80402030(&lbl_8054EC8C);
    lbl_8054EC8C = lbl_8049B1A8; fn_80402030(&lbl_8054EC8C);
    lbl_8054EC8C = lbl_80497E88; fn_80402030(&lbl_8054EC8C);
    lbl_8054EC8C = lbl_80498D70; fn_80402030(&lbl_8054EC8C);
    lbl_8054EC8C = lbl_804990E0; fn_80402030(&lbl_8054EC8C);
    __register_global_object(&lbl_8054EC8C, (void*)fn_803AE87C, lbl_805400E8);

    Ent* e = lbl_805400F8;
    long a0, a1, a2;
    a0 = lbl_8042DF28[0]; a1 = lbl_8042DF28[1]; a2 = lbl_8042DF28[2];
    e[0].name = lbl_804991B8; e[0].cnt = 0; e[0].x = 0;
    e[0].v[0] = a0; e[0].v[1] = a1; e[0].v[2] = a2;
    e[0].w[0] = a0; e[0].w[1] = a1; e[0].w[2] = a2;
    e[0].z = 0;
    a0 = lbl_8049911C[0]; a1 = lbl_8049911C[1]; a2 = lbl_8049911C[2];
    e[1].name = lbl_804991B8; e[1].cnt = 0x21; e[1].x = 2;
    e[1].v[0] = a0; e[1].v[1] = a1; e[1].v[2] = a2;
    a0 = lbl_80499110[0]; a1 = lbl_80499110[1]; a2 = lbl_80499110[2];
    e[1].w[0] = a0; e[1].w[1] = a1; e[1].w[2] = a2;
    e[1].z = 0;
    a0 = lbl_80499134[0]; a1 = lbl_80499134[1]; a2 = lbl_80499134[2];
    e[2].name = lbl_804991B8; e[2].cnt = 0x24; e[2].x = 2;
    e[2].v[0] = a0; e[2].v[1] = a1; e[2].v[2] = a2;
    a0 = lbl_80499128[0]; a1 = lbl_80499128[1]; a2 = lbl_80499128[2];
    e[2].w[0] = a0; e[2].w[1] = a1; e[2].w[2] = a2;
    e[2].z = 0;
    a0 = lbl_8049914C[0]; a1 = lbl_8049914C[1]; a2 = lbl_8049914C[2];
    e[3].name = lbl_804991B8; e[3].cnt = 0x6A; e[3].x = 0;
    e[3].v[0] = a0; e[3].v[1] = a1; e[3].v[2] = a2;
    a0 = lbl_80499140[0]; a1 = lbl_80499140[1]; a2 = lbl_80499140[2];
    e[3].w[0] = a0; e[3].w[1] = a1; e[3].w[2] = a2;
    e[3].z = 0;

    *(void**)lbl_80540198 = lbl_8049CAC8;
    *(long*)(lbl_80540198 + 4) = 0;
    *(long*)(lbl_80540198 + 8) = 0;
    *(long*)(lbl_80540198 + 0xC) = 0;
    char* p = lbl_80540198 + 0xC;
    long k = 0x3A;
    do {
        *(long*)(p + 4) = 0;
        p += 8;
        *(long*)(p + 8) = 0;
        k -= 1;
    } while (k != 0);
    lbl_80540198[0x1E0] = 0;
    lbl_80540198[0x1E1] = 0;
    lbl_80540198[0x1E2] = 0;
    for (long i = 0; i < 4; i++) {
        if (e[i].cnt != 0) fn_803F0E08(lbl_80540198, &e[i]);
    }
    if (lbl_8054EC9C == 0) {
        fn_8040085C(&lbl_80540388, 0xC, 0, 0x20, lbl_804991D8 + 0x8F);
        lbl_80540388 = lbl_80499158;
        __register_global_object(&lbl_80540388, (void*)fn_803AFC68, lbl_8054037C);
        lbl_8054EC9C = 1;
    }
    if (lbl_8054EC9D == 0) {
        fn_8040085C(&lbl_805403B0, 0xC, 0, 0x20, lbl_804991D8 + 0x8F);
        lbl_805403B0 = lbl_80499188;
        __register_global_object(&lbl_805403B0, (void*)fn_803AFBFC, lbl_805403A4);
        lbl_8054EC9D = 1;
    }
    if (lbl_8054EC9E == 0) {
        fn_804012AC(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80497468; fn_80402030(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80499168; fn_80402030(&lbl_8054EC94);
        __register_global_object(&lbl_8054EC94, (void*)fn_803AFB9C, lbl_805403CC);
        lbl_8054EC9E = 1;
    }
    if (lbl_8054EC9F == 0) {
        fn_804012AC(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80497468; fn_80402030(&lbl_8054EC98);
        lbl_8054EC98 = lbl_80499198; fn_80402030(&lbl_8054EC98);
        __register_global_object(&lbl_8054EC98, (void*)fn_803AFB3C, lbl_805403D8);
        lbl_8054EC9F = 1;
    }
}

// 0x803AFB3C: destructor helper: base dtor fn_804012E8, then delete when del > 0
extern "C" void* fn_803AFB3C(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803AFB9C: identical to fn_803AFB3C
extern "C" void* fn_803AFB9C(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803AFBFC: scalar deleting destructor (base fn_804008CC, delete hook when del > 0)
extern "C" void* fn_803AFBFC(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803AFC68: identical to fn_803AFBFC
extern "C" void* fn_803AFC68(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803AFCD4: field read (+4)
extern "C" long fn_803AFCD4(void* self) { return *(long*)((char*)self + 4); }

// 0x803AFCDC: self->f8 | (ptmf(self+0x18) ? 0x10 : 0) | (ptmf(self+0xc) ? 8 : 0)
extern "C" long fn_803AFCDC(char* self) {
    long a = __ptmf_test(self + 0x18) != 0 ? 0x10 : 0;
    long b = __ptmf_test(self + 0xc) != 0 ? 0x8 : 0;
    return *(long*)(self + 8) | (b | a);
}

// 0x803AFD48 / 0x803AFD54: address of a static object
extern "C" void* fn_803AFD48() { return (void*)lbl_80540400; }
extern "C" void* fn_803AFD54() { return (void*)lbl_80540400; }

// 0x803AFD60: zero three words
extern "C" void fn_803AFD60(long* p) { p[0] = 0; p[1] = 0; p[2] = 0; }

// 0x803AFD74: returns 0
extern "C" void* fn_803AFD74() { return 0; }
