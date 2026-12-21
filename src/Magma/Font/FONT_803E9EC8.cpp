// Magma "MGM:Font" class kits and type walks (packet D0705, 0x803E9EC8-0x803EAA94). Speed mode = default "magma" profile.
// The class at +0 is a vptr with an embedded std::vector<unsigned long> at +4 (MSL layout: data, size, capacity).

// use_lmw_stmw off: the speed functions of this file save their registers with separate stw / _savegpr_N (not stmw).
#pragma use_lmw_stmw off
extern "C" {
void fn_803A1D40(void* vec);                        // vector ctor
void fn_803A0DE0(void* vec, long del);              // vector dtor
void fn_803A0C0C(void* vec, unsigned long* val, unsigned char* flag);   // vector insert at end (slow path)
void fn_803A0C58(void* vec, unsigned long* it, unsigned char* flag);    // vector erase
long fn_803E0E5C(void* obj, unsigned long* arg);
void fn_803E2984(void* walk, long n);               // pushes parent types onto a TypeWalk
void fn_803AD4E8(void* obj);
void* fn_803D8888(void* obj);
void fn_803D9484(void* obj, unsigned long arg);
void* fn_803D9E40(void* obj);
void* fn_803DDD9C(void* obj);
void* fn_80400B98(void* pool);
void fn_80407718(void* obj);
void fn_804107E4(void* obj);
void fn_8040A9F4(void* obj);
void fn_8040DDC0(void* obj);
void fn_8040C460(void* obj);
void* fn_803EB21C(void* self, unsigned long arg);
}

extern char lbl_8049C5D8[];                         // vtable (class with vector at +4)
extern char lbl_8049C680[];                         // vtable (vptr-only class)
extern void (*lbl_8054DA1C)(void*);                 // Magma delete hook
extern void* (*lbl_8054DA18)(unsigned long size, long flags);   // Magma new hook
extern unsigned long lbl_805510E0;                  // type-walk cookie

struct ItemVec { unsigned long* data; unsigned long size; unsigned long cap; };
struct Owner { void* vptr; ItemVec items; };
struct Pair { unsigned long key; unsigned long value; };
struct Elem { char pad[8]; unsigned long key; };

// class with 33 virtual slots (slot n at offset 8 + 4n); only the used slots carry real signatures
struct Dispatch {
    virtual long v0(); virtual long v1(); virtual long v2(); virtual long v3(unsigned long);
    virtual long v4(); virtual long v5(); virtual long v6(); virtual long v7();
    virtual long v8(); virtual long v9(); virtual long v10(); virtual long v11();
    virtual long v12(); virtual long v13(); virtual long v14(); virtual long v15();
    virtual long v16(); virtual long v17(); virtual long v18(); virtual long v19();
    virtual long v20(); virtual long v21(); virtual long v22();
    virtual long v23(void*); virtual long v24(void*); virtual long v25(void*); virtual long v26(void*); virtual long v27(void*);
    virtual long v28(); virtual long v29(); virtual long v30(); virtual long v31(); virtual long v32();
};
struct Obj {
    virtual long v0(long); virtual long v1(); virtual long v2(); virtual long v3(long);
};

// type-id walk: a stack of class ids (count = top), with the cookie and the argument
struct TypeWalk { unsigned long cookie; unsigned long arg; unsigned long ids[15]; long count; long pad50; long pad54; };

struct Flagged { char pad[8]; unsigned char flag; };
extern Flagged lbl_8054AB04, lbl_8054C3C8, lbl_8054B1F8, lbl_8054BB88, lbl_8054B5E0, lbl_80543F98, lbl_80544278, lbl_80544610;

extern Obj* lbl_8054EDF0;                           // singleton instance (vtable Obj)
extern unsigned long lbl_80551030, lbl_805510B0, lbl_80551070, lbl_80550FF8, lbl_80551018, lbl_80551020, lbl_80551058;
extern unsigned long lbl_80551028, lbl_80551068, lbl_80551090, lbl_80551060, lbl_80551480;
extern unsigned long lbl_80551380, lbl_80551438, lbl_805513C0, lbl_805513F8, lbl_805513C8, lbl_80551420;
extern unsigned long lbl_80551178, lbl_80551190, lbl_80551198, lbl_80551170, lbl_805511A0;

// 0x803E9EC8: constructor (vptr, base constructor on the vector at +4)
extern "C" void* fn_803E9EC8(Owner* self) {
    self->vptr = lbl_8049C5D8;
    fn_803A1D40(&self->items);
    return self;
}

// 0x803E9F08: deleting destructor
extern "C" void* fn_803E9F08(Owner* self, short del) {
    if (self) {
        if (&self->items) {
            if (&self->items) {
                if (&self->items) {
                    if (&self->items) {
                        if (&self->items) fn_803A0DE0(&self->items, 0);
                    }
                }
            }
        }
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803E9F90: empty
extern "C" void fn_803E9F90() {
}

// 0x803E9F94: push_back of a value (fast path inline, slow path vector insert)
extern "C" void fn_803E9F94(Owner* self, unsigned long value) {
    unsigned char flag;
    if (self->items.size < self->items.cap) {
        unsigned long n = self->items.size + 1;
        self->items.size = n;
        self->items.data[--n] = value;
        return;
    }
    flag = 0;
    fn_803A0C0C(&self->items, &value, &flag);
}

// 0x803E9FFC: erase the first element equal to value
extern "C" void fn_803E9FFC(Owner* self, unsigned long value) {
    unsigned long* end = self->items.data + self->items.size;
    unsigned long* it = self->items.data;
    while (it != end) {
        if (*it == value) {
            unsigned char flag = 0;
            fn_803A0C58(&self->items, it, &flag);
            return;
        }
        it++;
    }
}

// 0x803EA060: forward a (key, value) pair to the first element whose +8 key matches
extern "C" long fn_803EA060(Owner* self, Pair* arg) {
    unsigned long* end = self->items.data + self->items.size;
    unsigned long* it = self->items.data;
    while (it != end) {
        if (((Elem*)*it)->key == arg->key) {
            unsigned long v = arg->value;
            return fn_803E0E5C((void*)*it, &v);
        }
        it++;
    }
    return 0;
}

// 0x803EA0CC / 0x803EA0D4: singleton accessors
extern "C" void* fn_803EA0CC() {
    return lbl_8054EDF0;
}
extern "C" void fn_803EA0D4(void* p) {
    lbl_8054EDF0 = (Obj*)p;
}

// 0x803EA0DC: destroy the singleton (virtual slot 0 with 1), clear the pointer
extern "C" void fn_803EA0DC() {
    if (lbl_8054EDF0) {
        lbl_8054EDF0->v0(1);
    }
    lbl_8054EDF0 = 0;
}

// 0x803EA120: vptr-only constructor
extern "C" void fn_803EA120(void* self) {
    *(void**)self = lbl_8049C680;
}

// 0x803EA130: deleting destructor without a base destructor
extern "C" void* fn_803EA130(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803EA180: factory (new 0x78 bytes, construct)
extern "C" void fn_803EA180() {
    void* p = lbl_8054DA18(0x78, 0);
    if (p) fn_803AD4E8(p);
}

// 0x803EA1BC: walk the type ids of the argument; dispatch on the first known id to a virtual slot
// NONMATCHING: 95.4% register allocation of the 12 cached class ids and the walk pointer (the original keeps the walk pointer in r18)
extern "C" long fn_803EA1BC(Dispatch* self, unsigned long arg) {
    TypeWalk w;
    w.cookie = lbl_805510E0;
    w.arg = arg;
    w.ids[0] = arg;
    w.pad50 = 1;
    w.pad54 = -1;
    w.count = 1;
    unsigned long* ids = w.ids;
    unsigned long t19 = lbl_80551030;
    unsigned long t20 = lbl_805510B0;
    unsigned long t21 = lbl_80551070;
    unsigned long t22 = lbl_80550FF8;
    unsigned long t23 = lbl_80551018;
    unsigned long t24 = lbl_80551020;
    unsigned long t25 = lbl_80551058;
    unsigned long t26 = lbl_80551028;
    unsigned long t27 = lbl_80551068;
    unsigned long t28 = lbl_80551090;
    unsigned long t29 = lbl_80551060;
    unsigned long t30 = lbl_80551480;
    while (w.count != 0) {
        unsigned long id = ids[w.count - 1];
        if (id == t19) {
            return self->v3(lbl_80551380);
        }
        if (id == t20) {
            return self->v3(lbl_80551438);
        }
        if (id == t21) {
            return self->v3(lbl_805513C0);
        }
        if (id == t22 || id == t23 || id == t24 || id == t25) {
            return self->v3(lbl_805513F8);
        }
        if (id == t26) {
            return self->v3(lbl_805513F8);
        }
        if (id == t27) {
            return self->v3(lbl_805513F8);
        }
        if (id == t28) {
            return self->v3(lbl_805513F8);
        }
        if (id == t29) {
            return self->v3(lbl_805513C8);
        }
        if (id == t30) {
            return self->v3(lbl_805513C8);
        }
        fn_803E2984(&w, 1);
    }
    return 0;
}

// 0x803EA3D4: same walk, dispatch to virtual slots 28..32 (no argument)
// NONMATCHING: 93.0% register allocation of the cached class ids and the walk pointer
extern "C" long fn_803EA3D4(Dispatch* self, unsigned long arg) {
    TypeWalk w;
    w.cookie = lbl_80551420;
    w.arg = arg;
    w.ids[0] = arg;
    w.pad50 = 1;
    w.pad54 = -1;
    w.count = 1;
    unsigned long* ids = w.ids;
    unsigned long t27 = lbl_80551380;
    unsigned long t28 = lbl_80551438;
    unsigned long t29 = lbl_805513C0;
    unsigned long t30 = lbl_805513F8;
    unsigned long t31 = lbl_805513C8;
    while (w.count != 0) {
        unsigned long id = ids[w.count - 1];
        if (id == t27) {
            return self->v28();
        }
        if (id == t28) {
            return self->v29();
        }
        if (id == t29) {
            return self->v30();
        }
        if (id == t30) {
            return self->v31();
        }
        if (id == t31) {
            return self->v32();
        }
        fn_803E2984(&w, 1);
    }
    return 0;
}

// 0x803EA514 / 0x803EA56C / 0x803EA5C4 / 0x803EA61C / 0x803EA674: static-or-new object, then its constructor
extern "C" void fn_803EA514() {
    void* p;
    if (lbl_8054AB04.flag) {
        p = fn_80400B98(&lbl_8054AB04);
    } else {
        p = lbl_8054DA18(0x5C, 0);
    }
    if (p) {
        fn_80407718(p);
    }
}

extern "C" void fn_803EA56C() {
    void* p;
    if (lbl_8054C3C8.flag) {
        p = fn_80400B98(&lbl_8054C3C8);
    } else {
        p = lbl_8054DA18(0x4C, 0);
    }
    if (p) {
        fn_804107E4(p);
    }
}

extern "C" void fn_803EA5C4() {
    void* p;
    if (lbl_8054B1F8.flag) {
        p = fn_80400B98(&lbl_8054B1F8);
    } else {
        p = lbl_8054DA18(0x50, 0);
    }
    if (p) {
        fn_8040A9F4(p);
    }
}

extern "C" void fn_803EA61C() {
    void* p;
    if (lbl_8054BB88.flag) {
        p = fn_80400B98(&lbl_8054BB88);
    } else {
        p = lbl_8054DA18(0x34, 0);
    }
    if (p) {
        fn_8040DDC0(p);
    }
}

extern "C" void fn_803EA674() {
    void* p;
    if (lbl_8054B5E0.flag) {
        p = fn_80400B98(&lbl_8054B5E0);
    } else {
        p = lbl_8054DA18(0x2C, 0);
    }
    if (p) {
        fn_8040C460(p);
    }
}

// 0x803EA6CC: walk the type ids; dispatch to virtual slots 23..27 with the result of fn_803EB21C
// NONMATCHING: 98.0% registers differ and the initial count (0 + 1) is folded to a constant; logic verified
extern "C" long fn_803EA6CC(Dispatch* self, unsigned long arg) {
    TypeWalk w;
    unsigned long var = 0;
    w.cookie = lbl_805510E0;
    w.arg = arg;
    w.pad50 = 1;
    w.pad54 = -1;
    long n = 0;
    w.ids[n] = arg;
    w.count = n + 1;
    unsigned long* arr = w.ids;
    unsigned long t28 = lbl_80551030;
    long k;
    while ((k = w.count) != 0) {
        unsigned long id = *(unsigned long*)((char*)arr + (k - 1) * 4);
        if (id == t28 || id == lbl_805510B0 || id == lbl_80550FF8 || id == lbl_80551018 || id == lbl_80551070
            || id == lbl_80551060 || id == lbl_80551480) {
            var = lbl_80551178;
        } else if (id == lbl_80551020 || id == lbl_80551090) {
            var = lbl_80551190;
            break;
        } else if (id == lbl_80551058) {
            var = lbl_80551198;
            break;
        } else if (id == lbl_80551028) {
            var = lbl_80551170;
            break;
        } else if (id == lbl_80551068) {
            var = lbl_805511A0;
            break;
        }
        fn_803E2984(&w, 1);
    }
    if (var == 0) {
        return 0;
    }
    void* r = fn_803EB21C(self, arg);
    if (var == lbl_80551178) {
        return self->v23(r);
    }
    if (var == lbl_80551190) {
        return self->v24(r);
    }
    if (var == lbl_80551198) {
        return self->v25(r);
    }
    if (var == lbl_80551170) {
        return self->v26(r);
    }
    if (var == lbl_805511A0) {
        return self->v27(r);
    }
    if (r != 0) {
        ((Obj*)r)->v3(1);
    }
    return 0;
}

// 0x803EA908 / 0x803EA98C / 0x803EAA10: static-or-new object, construct, then init with one argument
extern "C" void* fn_803EA908(void*, unsigned long arg) {
    void* p;
    if (lbl_80543F98.flag) {
        p = fn_80400B98(&lbl_80543F98);
    } else {
        p = lbl_8054DA18(0x30, 0);
    }
    void* r = p;
    if (p != 0) {
        r = fn_803D8888(p);
    }
    fn_803D9484(r, arg);
    return r;
}

extern "C" void* fn_803EA98C(void*, unsigned long arg) {
    void* p;
    if (lbl_80544278.flag) {
        p = fn_80400B98(&lbl_80544278);
    } else {
        p = lbl_8054DA18(0x44, 0);
    }
    void* r = p;
    if (p != 0) {
        r = fn_803D9E40(p);
    }
    fn_803D9484(r, arg);
    return r;
}

extern "C" void* fn_803EAA10(void*, unsigned long arg) {
    void* p;
    if (lbl_80544610.flag) {
        p = fn_80400B98(&lbl_80544610);
    } else {
        p = lbl_8054DA18(0x44, 0);
    }
    void* r = p;
    if (p != 0) {
        r = fn_803DDD9C(p);
    }
    fn_803D9484(r, arg);
    return r;
}
