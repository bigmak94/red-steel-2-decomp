// Magma Action class kit (packet D0608): constructor, deleting destructor, a table lookup helper,
// class-id getters, QueryInterface-style casts, static initialiser, registrar destructor, descriptor getters.
// Magma speed mode = the default "magma" profile (no extra header).

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

extern "C" {
void fn_8039F97C(void* self);                      // base-class constructor
void* fn_8039F9C0(void* self, short del);          // base-class deleting destructor
void* fn_804061E4(void* self, long zero);
void* fn_803AA90C(void* obj);
void* fn_803AA960(void* obj);
void* fn_803AA9B4(void* obj);
unsigned char fn_803C9874(void* obj, long size, long flag, long zero);
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803A50D0(void* self, short del);          // registrar destructor (defined below)
}

extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern char lbl_80498790[];                       // vtable of this class
extern char lbl_80498860[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80497E70[], lbl_80497EA0[], lbl_80498848[];
extern char lbl_8054D840, lbl_8054EC28;
extern char lbl_8053FA18[];                       // __register_global_object chain node
extern void* lbl_8054EC2C;                        // registrar object (vptr only), static
extern ClassDesc lbl_8053FA00;                    // static class descriptor
extern unsigned long lbl_80550F88, lbl_80550F20, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;

// 0x803A4D5C: constructor (base constructor, then the vtable pointer), returns this
extern "C" void* fn_803A4D5C(void* self) {
    fn_8039F97C(self);
    *(void**)self = lbl_80498790;
    return self;
}

// 0x803A4D98: scalar deleting destructor
extern "C" void* fn_803A4D98(void* self, short del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// ---- 0x803A4E04: field lookup in a record table (medium); names of the callees are unknown
struct Vt9_ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void* v8();
};
struct Vt16_ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(long a, long b);
};
struct Obj_ { char pad[0x18]; unsigned short f18; };
struct Tbl_ { char pad0[0x18]; Obj_** arr; char pad1[0x10]; long f2c; };
struct Lhs_ { char pad[0x10]; void* f10; };
struct Rec_ { char pad[0x14]; long f14; };

// NONMATCHING: 95.7% prologue/epilogue use stmw/lmw instead of _savegpr_25/_restgpr_25 (magma profile lmw flag, not logic)
extern "C" unsigned long fn_803A4E04(void* self, Rec_* a, unsigned char* out) {
    Obj_* r29 = 0;
    *out = 0;
    Obj_* r31 = (Obj_*)((Lhs_*)fn_804061E4(self, 0))->f10;
    Obj_* r28 = (Obj_*)fn_803AA90C(r31);
    Tbl_* r30 = (Tbl_*)fn_803AA960(r31);
    r31 = (Obj_*)fn_803AA9B4(r31);
    if (r28 && r31) {
        if (a && a->f14 > -1 && r30 && ((Vt9_*)self)->v8() == (void*)r30) {
            long idx = r30->f2c >> 20;
            if (idx < 0) r29 = 0; else r29 = r30->arr[idx];
            if ((int)r29->f18 == (int)r31->f18) {
                ((Vt16_*)r28)->v15(0, 0);
                goto done;
            }
        }
        long prod = r31->f18 * r28->f18;
        *out = fn_803C9874(r28, prod, 1, 0);
    }
done:
    return 0;
}

// 0x803A4F30: class id of this class
extern "C" unsigned long fn_803A4F30() { return lbl_80550F88; }

// 0x803A4F38 / 0x803A4F88: QueryInterface by class id (this or 0)
extern "C" void* fn_803A4F38(void* self, unsigned long id) {
    if (id == lbl_80550F88) return self;
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803A4F88(void* self, unsigned long id) {
    if (id == lbl_80550F88) return self;
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// ---- 0x803A4FD8: static initialiser of this TU (class descriptor + six-level registrar object)
extern "C" void fn_803A4FD8() {
    ClassDesc* d = &lbl_8053FA00;
    d->name = lbl_80498860;
    d->idptr = &lbl_8054D840;
    d->p8 = 0;
    d->pC = &lbl_8054EC28;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EC2C);
    lbl_8054EC2C = lbl_80497EA0; fn_80402030(&lbl_8054EC2C);
    lbl_8054EC2C = lbl_80498DE8; fn_80402030(&lbl_8054EC2C);
    lbl_8054EC2C = lbl_8049B1A8; fn_80402030(&lbl_8054EC2C);
    lbl_8054EC2C = lbl_80497E88; fn_80402030(&lbl_8054EC2C);
    lbl_8054EC2C = lbl_80497E70; fn_80402030(&lbl_8054EC2C);
    lbl_8054EC2C = lbl_80498848; fn_80402030(&lbl_8054EC2C);
    __register_global_object(&lbl_8054EC2C, (void*)fn_803A50D0, lbl_8053FA18);
}

// ---- 0x803A50D0: destructor of the registrar object (six inlined levels collapse to null checks + base dtor)
extern "C" void* fn_803A50D0(void* self, short del) {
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

// 0x803A5140 / 0x803A514C: address of the static class descriptor
extern "C" void* fn_803A5140() { return &lbl_8053FA00; }
extern "C" void* fn_803A514C() { return &lbl_8053FA00; }
