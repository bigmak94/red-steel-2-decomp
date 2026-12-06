// Magma widget TU (packet D0628, speed mode = default "magma" profile).
// Save registers with separate stw/_savegpr like the original (the magma profile uses stmw for 6 registers).
#pragma use_lmw_stmw off
// Class kit of the widget class at 0x803AE7E8 (base destructor, deleting destructor, registrar destructor),
// the ref-counted element list (Buf, see WIDGET_803AEFBC.cpp), the element factories (12-byte refcounted pair
// objects created from a static pool or the allocator) and small QueryInterface / accessor helpers.

extern "C" {
void fn_803EFF80(void* self, long del);            // base class destructor
long fn_80400FC8(void* pool, void* obj);           // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);           // pool: release obj
void* fn_80400B98(void* pool);                     // pool: new
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
unsigned long fn_803AF304(void* self, unsigned long extra);   // new capacity for an insert
void fn_803AF0A4(void* self, long n, void* src);   // insert n copies of *src at the end
void* fn_803AF3DC(void* self, void* xy, void* o);  // xy += o->v3(lbl_80550FE8)
}

extern unsigned char lbl_805403B0[0x1c];                    // static pool object of the widget class (flag at +8)
extern unsigned char lbl_80540388[0x1c];                    // static pool object of the second element type (flag at +8)
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook
extern void* (*lbl_8054DA18)(unsigned long, void*);   // Magma allocator
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80499054[], lbl_80499020[];   // vtables
extern unsigned long lbl_80550FE4, lbl_80550FE8, lbl_80551228;

struct Obj {                                       // virtual deleting dtor at slot 0 (offset 8)
    virtual void v0(long del);
    long rc;                                       // +0x4 relative to the object
};
struct Elem { char pad[0xc]; Obj obj; };           // list element: its object sits at +0xc (refcount at +0x10)
struct Buf {                                       // data, size, cap, link (temporaries), begin
    Elem** data; long size; long cap; void* link; long begin;
};
struct Pt { char pad[8]; short x, y; };            // (x,y) pair at +8
struct Xy { short x, y; };
struct Shim {                                      // virtual slot 3 (offset 0x14) returns an (x,y) pair
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual Pt* v3(unsigned long id);
};
struct LongAt { char pad[8]; long v; };            // one long at +8
struct Pair {                                      // 12-byte refcounted (x,y) object created below
    void* vptr; long rc; short x, y;
};
struct PairL {                                     // 12-byte refcounted object with one long at +8
    void* vptr; long rc; long v;
};

// 0x803AE7E8: scalar deleting destructor of the widget class (base dtor, then pool release or delete hook)
extern "C" void* fn_803AE7E8(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_805403B0, self)) fn_80400E64(lbl_805403B0, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803AE87C: registrar-style destructor (six nested null checks around one base-dtor call)
extern "C" void* fn_803AE87C(void* self, short del) {
    if (self) {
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
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803AE8EC: push_back of one element
extern "C" void fn_803AE8EC(Buf* self, Elem** src) {
    fn_803AF304(self, 1);
    fn_803AF0A4(self, 1, src);
}

// 0x803AE938: drop the last n elements (release each), size -= n
extern "C" void fn_803AE938(Buf* self, long n) {
    Elem** p = self->data + self->size;
    self->size -= n;
    for (; n != 0; n--) {
        p--;
        if (p) {
            Elem* e = *p;
            if (e) {
                Obj* o = &e->obj;
                if (o->rc <= 1) {
                    if (o) o->v0(1);
                } else {
                    o->rc = o->rc - 1;
                }
            }
        }
    }
}

// 0x803AE9E0: erase(first): shift the elements after `first` down by one, release the replaced
// ones and the last slot; returns first
// NONMATCHING: 99.3% register allocation of the loop variables (end/q/nv in r26/r27/r29 in the original)
extern "C" Elem** fn_803AE9E0(Buf* self, Elem** first) {
    Elem** end = self->data + self->size;
    long count = end - first;
    if (count - 1 != 0) {
        Elem** p = first;
        for (Elem** q = first + 1; q < end; q++, p++) {
            Elem* nv = *q;
            Elem* ov = *p;
            if (nv != ov) {
                if (ov) {
                    Obj* o = &ov->obj;
                    if (o->rc <= 1) {
                        if (o) o->v0(1);
                    } else {
                        o->rc = o->rc - 1;
                    }
                }
                *p = nv;
                if (*p) (*p)->obj.rc++;
            }
        }
    }
    Elem** base = self->data;
    self->size = self->size - 1;
    Elem** slot = base + self->size;
    if (slot) {
        Elem* e = *slot;
        if (e) {
            Obj* o = &e->obj;
            if (o->rc <= 1) {
                if (o) o->v0(1);
            } else {
                o->rc = o->rc - 1;
            }
        }
    }
    return first;
}

// 0x803AEB2C: destructor of the element list: release all elements, free the storage, delete when del > 0
extern "C" Buf* fn_803AEB2C(Buf* self, short del) {
    if (self) {
        if (self->data) {
            long n = self->size;
            Elem** p = self->data + n;
            self->size -= n;
            while (n != 0) {
                p--;
                if (p) {
                    Elem* e = *p;
                    if (e) {
                        Obj* o = &e->obj;
                        if (o->rc <= 1) {
                            if (o) o->v0(1);
                        } else {
                            o->rc = o->rc - 1;
                        }
                    }
                }
                n--;
            }
            lbl_8054DA1C((void*)self->data);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803AEC20: (x,y) at +8 of a equals (x,y) of b
extern "C" long fn_803AEC20(Pt* a, Xy* b) {
    long r = 0;
    if (a->x == b->x) {
        if (a->y == b->y) r = 1;
    }
    return r;
}

// 0x803AEC50: copy (x,y) of b into a at +8
extern "C" void fn_803AEC50(Pt* a, Xy* b) {
    a->x = b->x;
    a->y = b->y;
}

// 0x803AEC64: address of the (x,y) at +8
extern "C" void* fn_803AEC64(void* self) {
    return (char*)self + 8;
}

// 0x803AEC6C: global id
extern "C" unsigned long fn_803AEC6C() {
    return lbl_80550FE8;
}

// 0x803AEC74: xy (at +8 of self) += o->v3(lbl_80550FE8); returns the temporary
extern "C" void* fn_803AEC74(void* self, Shim* o) {
    Xy tmp;
    return fn_803AF3DC(&tmp, (char*)self + 8, o);
}

// 0x803AECA4: factory of a Pair (pool or allocator), (x,y) copied from src; *out = new pair (refcount +1)
extern "C" void fn_803AECA4(void** out, Pt* src) {
    Pair* p;
    if (lbl_805403B0[8]) p = (Pair*)fn_80400B98(lbl_805403B0);
    else p = (Pair*)lbl_8054DA18(12, 0);
    if (p) {
        *(void**)p = (void*)lbl_80497488;
        p->rc = 0;
        *(void**)p = (void*)lbl_8049C9E0;
        *(void**)p = (void*)lbl_80499054;
        p->x = src->x;
        p->y = src->y;
    }
    *out = p;
    if (p) p->rc++;
}

// 0x803AED64: true when self's (x,y) equals the (x,y) returned by o->v3(lbl_80550FE8)
extern "C" long fn_803AED64(Pt* self, Shim* o) {
    Pt* p;
    if (o) p = o->v3(lbl_80550FE8);
    else p = 0;
    if (p == 0) return 0;
    long r = 0;
    if (p->x == self->x) {
        if (p->y == self->y) r = 1;
    }
    return r;
}

// 0x803AEDF0: QueryInterface by id (self or 0)
extern "C" void* fn_803AEDF0(void* self, unsigned long id) {
    if (id == lbl_80550FE8) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803AEE10: QueryInterface by id (self or 0)
extern "C" void* fn_803AEE10(void* self, unsigned long id) {
    if (id == lbl_80550FE8) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803AEE30: global id
extern "C" unsigned long fn_803AEE30() {
    return lbl_80550FE8;
}

// 0x803AEE38: (long at +8 of self) == *arg
extern "C" long fn_803AEE38(LongAt* self, unsigned long* arg) {
    return self->v == (long)*arg;
}

// 0x803AEE50: copy *arg into the long at +8
extern "C" void fn_803AEE50(LongAt* self, unsigned long* arg) {
    self->v = (long)*arg;
}

// 0x803AEE5C: address of the field at +8
extern "C" void* fn_803AEE5C(void* self) {
    return (char*)self + 8;
}

// 0x803AEE64: global id
extern "C" unsigned long fn_803AEE64() {
    return lbl_80550FE4;
}

// 0x803AEE6C: empty function
extern "C" void fn_803AEE6C() {
}

// 0x803AEE70: factory of a PairL (pool or allocator), long at +8 copied from src; *out = new (refcount +1)
extern "C" void fn_803AEE70(void** out, LongAt* src) {
    PairL* p;
    if (lbl_80540388[8]) p = (PairL*)fn_80400B98(lbl_80540388);
    else p = (PairL*)lbl_8054DA18(12, 0);
    if (p) {
        *(void**)p = (void*)lbl_80497488;
        p->rc = 0;
        *(void**)p = (void*)lbl_8049C9E0;
        *(void**)p = (void*)lbl_80499020;
        p->v = src->v;
    }
    *out = p;
    if (p) p->rc++;
}

// 0x803AEF28: true when the long at +8 of self equals that of o->v3(lbl_80550FE4)
extern "C" long fn_803AEF28(LongAt* self, Shim* o) {
    LongAt* p;
    if (o) p = (LongAt*)o->v3(lbl_80550FE4);
    else p = 0;
    if (p == 0) return 0;
    return p->v == self->v;
}

// 0x803AEF9C: QueryInterface by id (self or 0)
extern "C" void* fn_803AEF9C(void* self, unsigned long id) {
    if (id == lbl_80550FE4) return self;
    if (id == lbl_80551228) return self;
    return 0;
}
