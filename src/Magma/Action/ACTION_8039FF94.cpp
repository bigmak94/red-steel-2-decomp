// The packet's "magma" profile has -use_lmw_stmw on, but the target saves its 5 registers with _savegpr (lmw off);
// only fn_803A01E0 (the one 5-register function) depends on it. Remove the pragma if the profile is changed.
#pragma use_lmw_stmw off
// Magma "Action" TU (packet D0594, speed mode = default "magma" profile, no include).
// Action class kit at 0x8039FF94-0x803A0500: class descriptor getters, class-id getters, QueryInterface
// by id, a constructor/destructor pair with a child pointer at +0x10, a static initialiser (.ctors) and the
// registrar objects of two registrations. Virtual slot = (offset - 8) / 4.

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

struct Iface {                                     // interface of the child object (virtual slots 0..57)
    virtual void v0();
    virtual void* v1(void* id);
    virtual void v2();
    virtual void v3(long on);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(void* arg);
    virtual long v10(long x, unsigned char* flag);
    virtual long v11(long a, long b, unsigned char* flag);
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual long v56(void* self);
    virtual long v57(void* self);
};

struct Obj {                                       // action object: vptr, +0x10 child
    void* vptr;
    char pad4[0xc];
    Iface* child;
};

struct ItemArr {                                   // child with an array of items (+4 items, +8 count)
    long pad0;
    Iface** items;
    unsigned long count;
};

extern unsigned long lbl_80550F38, lbl_80550F28, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8, lbl_80550F48;
extern char lbl_8053F640[0x18];                    // static object returned by fn_8039FF94
extern ClassDesc lbl_8053F668;                     // class descriptor of the TU's class
extern char lbl_8053F680[];                        // chain node of the first registration
extern char lbl_8053F68C[];                        // chain node of the second registration
extern void* lbl_8053F698[8];                      // 0x20-byte object of the second registration
extern char lbl_80497F20[], lbl_80497F64[], lbl_80497F88[], lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[];
extern char lbl_80497E88[], lbl_80497F70[];
extern char lbl_8054D7E8, lbl_8054EBC0;
extern void* lbl_8054EBC4;                       // registrar object (vptr only), static
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)

extern "C" {
void fn_8040593C(void*);                           // base constructor
void fn_80405980(void*, long);                     // base destructor
long fn_80400FC8(void*, void*);
void fn_80400E64(void*, void*);
void fn_804008CC(void*, long);                     // base destructor of fn_803A041C
void fn_804012E8(void*, long);                     // registrar base destructor
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_8040085C(void*, long, long, long, long);
void fn_802A5A10(void*);                           // operator delete
void* __register_global_object(void*, void*, void*);
void* fn_803A0488(void*, short);
void* fn_803A041C(void*, short);
}

// 0x8039FF94: address of the static object
extern "C" void* fn_8039FF94() { return lbl_8053F640; }

// 0x8039FFA0: constructor (base, vptr, child = 0)
extern "C" void* fn_8039FFA0(Obj* self) {
    fn_8040593C(self);
    self->vptr = lbl_80497F20;
    self->child = 0;
    return self;
}

// 0x8039FFE4: deleting destructor (child->v3(1), base destructor, delete through the Magma pool or the hook)
extern "C" void* fn_8039FFE4(Obj* self, short del) {
    if (self) {
        self->vptr = lbl_80497F20;
        if (self->child) self->child->v3(1);
        fn_80405980(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F698, self)) fn_80400E64(lbl_8053F698, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803A00A8: store the child pointer
extern "C" void fn_803A00A8(Obj* self, Iface* child) { self->child = child; }

// 0x803A00B0: child->v10(x, &flag) or 0
extern "C" long fn_803A00B0(Obj* self, long x) {
    if (self->child) {
        unsigned char flag = 0;
        return self->child->v10(x, &flag);
    }
    return 0;
}

// 0x803A00FC: child->v1(id); if it returns an object, its v11(a, b, &flag); else 0
extern "C" long fn_803A00FC(Obj* self, long a, long b) {
    Iface* x = self->child ? (Iface*)self->child->v1((void*)lbl_80550F48) : 0;
    if (x) {
        unsigned char flag = 0;
        return x->v11(a, b, &flag);
    }
    return 0;
}

// 0x803A018C: QueryInterface with one class id (self or 0)
extern "C" void* fn_803A018C(void* self, unsigned long id) {
    if (id == lbl_80550F38) return self;
    return 0;
}

// 0x803A01A0: tail call other->v56(self)
extern "C" long fn_803A01A0(void* self, Iface* other) { return other->v56(self); }

// 0x803A01BC: empty virtual
extern "C" void fn_803A01BC() {}

// 0x803A01C0: tail call other->v57(self)
extern "C" long fn_803A01C0(void* self, Iface* other) { return other->v57(self); }

// 0x803A01DC: empty virtual
extern "C" void fn_803A01DC() {}

// 0x803A01E0: for each item of the child array: item->v9(arg)
extern "C" void fn_803A01E0(Obj* self, void* arg) {
    if (self->child) {
        unsigned long n, offset, i;
        n = ((ItemArr*)self->child)->count;
        i = 0;
        offset = 0;
        for (; i < n; offset += sizeof(void*), i++) {
            Iface* item = *(Iface**)((char*)((ItemArr*)self->child)->items + offset);
            item->v9(arg);
        }
    }
}

// 0x803A0260: class id getter
extern "C" unsigned long fn_803A0260() { return lbl_80550F28; }

// 0x803A0268 / 0x803A02AC: QueryInterface with five class ids (self or 0)
extern "C" void* fn_803A0268(void* self, unsigned long id) {
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803A02AC(void* self, unsigned long id) {
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803A02F0: static initialiser of the TU (class descriptor, two registrations)
extern "C" void fn_803A02F0() {
    ClassDesc* d = &lbl_8053F668;
    d->name = lbl_80497F88;
    d->idptr = &lbl_8054D7E8;
    d->p8 = 0;
    d->pC = &lbl_8054EBC0;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EBC4);
    lbl_8054EBC4 = lbl_80497EA0; fn_80402030(&lbl_8054EBC4);
    lbl_8054EBC4 = lbl_80498DE8; fn_80402030(&lbl_8054EBC4);
    lbl_8054EBC4 = lbl_8049B1A8; fn_80402030(&lbl_8054EBC4);
    lbl_8054EBC4 = lbl_80497E88; fn_80402030(&lbl_8054EBC4);
    lbl_8054EBC4 = lbl_80497F70; fn_80402030(&lbl_8054EBC4);
    __register_global_object(&lbl_8054EBC4, (void*)fn_803A0488, lbl_8053F680);
    fn_8040085C(lbl_8053F698, 0x14, 1, 0, 0);
    lbl_8053F698[0] = lbl_80497F64;
    __register_global_object(lbl_8053F698, (void*)fn_803A041C, lbl_8053F68C);
}

// 0x803A041C: deleting destructor (base destructor fn_804008CC, delete through the Magma hook)
extern "C" void* fn_803A041C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A0488: destructor of the registrar object (five nested null checks around the base destructor)
extern "C" void* fn_803A0488(void* self, short del) {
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

// 0x803A04F4 / 0x803A0500: address of the class descriptor
extern "C" ClassDesc* fn_803A04F4() { return &lbl_8053F668; }
extern "C" ClassDesc* fn_803A0500() { return &lbl_8053F668; }
