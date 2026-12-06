// Magma widget class kit (packet D0617, speed mode = default "magma" profile, no extra header).
// Base widget object: vptr, three words, a value at 0x10, a sub-object at 0x14, a flag byte at 0x18.
struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct MgmVirt {                                   // virtual sub-object; slot 0x08 = v0, slot 0x58 = v20
    virtual void v0(long a);
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(void* a);
};
struct Bits3 { unsigned char a:1; unsigned char b:1; unsigned char c:1; unsigned char rest:5; };
struct WidgetBase {
    void* vptr;                                    // 0x00
    unsigned long f4, f8, fC;                      // 0x04 0x08 0x0C
    void* m10;                                     // 0x10
    MgmVirt* m14;                                  // 0x14
    Bits3 bits;                                    // 0x18
};
struct Sub12 { void* vptr; unsigned long a4, a8; };  // 12-byte sub-object (vptr lbl_80498D58)

extern unsigned long lbl_80550FB0, lbl_80550FC0, lbl_80550FA8;   // class ids
extern char lbl_80498CC8[];                        // vtable of WidgetBase
extern char lbl_80498D58[];                        // vtable of Sub12
extern void (*lbl_8054DA1C)(void*);               // Magma delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook (size, flags)
extern char lbl_80498D48[];                        // class name string "AreaLink"
extern char lbl_8054D868;                          // idptr of the class descriptor
extern char lbl_8054EC50;                          // pC of the class descriptor
extern ClassDesc lbl_8053FAF0;                     // static class descriptor
extern void* lbl_8054EC54;                         // registrar object (vptr only)
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_80498D30[];   // registrar vtables
extern char lbl_8053FB08[];                        // __register_global_object chain node

extern "C" {
void* fn_803A969C(void* self, long del);           // base-class deleting destructor (other packet)
void fn_803A943C(void* a, void* b);                // sub-object assign (other packet)
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // registrar per-level step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* fn_803A9394(void* self);                     // Sub12 constructor (defined below)
void* fn_803A9318(void* self, short del);          // registrar destructor (defined below)
void* __register_global_object(void* obj, void* dtor, void* chain);
}

// 0x803A908C: QueryInterface by class id (this or 0)
extern "C" void* fn_803A908C(void* self, unsigned long id) {
    if (id == lbl_80550FB0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803A90B8: scalar deleting destructor
extern "C" void* fn_803A90B8(WidgetBase* self, short del) {
    if (self) {
        self->vptr = lbl_80498CC8;
        if (self->m14) self->m14->v0(1);
        self->m14 = 0;
        fn_803A969C(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A915C / 0x803A9164: setter and getter of the value at 0x10
extern "C" void fn_803A915C(WidgetBase* self, void* v) { self->m10 = v; }
extern "C" void* fn_803A9164(WidgetBase* self) { return self->m10; }

// 0x803A916C: copy-assign of the widget fields (no vptr store)
// NONMATCHING: 94.3% the flag byte is written back with one extra clrlwi (the original has none after the last insert)
extern "C" void fn_803A916C(WidgetBase* self, WidgetBase* src) {
    unsigned long t8 = src->f8;
    self->f4 = src->f4;
    self->f8 = t8;
    self->fC = src->fC;
    if (src->m14) {
        if (!self->m14) {
            void* p = lbl_8054DA18(12, 0);
            if (p) p = fn_803A9394(p);
            self->m14 = (MgmVirt*)p;
        }
        fn_803A943C(self->m14, src->m14);
    } else {
        if (self->m14) {
            if (self->m14) self->m14->v0(1);
            self->m14 = 0;
        }
    }
    Bits3 sbits = src->bits;
    Bits3 dbits = self->bits;
    dbits.a = sbits.a;
    dbits.b = sbits.b;
    dbits.c = sbits.c;
    self->bits = dbits;
}

// 0x803A925C: static initialiser of the TU (class descriptor + three-level registrar object)
extern "C" void fn_803A925C() {
    ClassDesc* d = &lbl_8053FAF0;
    d->name = lbl_80498D48;
    d->idptr = &lbl_8054D868;
    d->p8 = 0;
    d->pC = &lbl_8054EC50;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EC54);
    lbl_8054EC54 = lbl_80497EA0; fn_80402030(&lbl_8054EC54);
    lbl_8054EC54 = lbl_80498DE8; fn_80402030(&lbl_8054EC54);
    lbl_8054EC54 = lbl_80498D30; fn_80402030(&lbl_8054EC54);
    __register_global_object(&lbl_8054EC54, (void*)fn_803A9318, lbl_8053FB08);
}

// 0x803A9318: destructor of the registrar object (three nested levels around the base destructor)
extern "C" void* fn_803A9318(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                fn_804012E8(self, 0);
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803A937C / 0x803A9388: address of the class descriptor
extern "C" void* fn_803A937C() { return &lbl_8053FAF0; }
extern "C" void* fn_803A9388() { return &lbl_8053FAF0; }

// 0x803A9394: Sub12 constructor (returns its argument; defined after its caller fn_803A916C)
extern "C" void* fn_803A9394(void* self) {
    Sub12* s = (Sub12*)self;
    s->vptr = lbl_80498D58;
    s->a4 = 0;
    s->a8 = 0;
    return self;
}

// 0x803A93B0: deleting destructor of Sub12
extern "C" void* fn_803A93B0(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A9400 / 0x803A941C: forward a call to the object's slot 0x58 (v20) with this as argument (tail calls)
extern "C" void fn_803A9400(void* self, MgmVirt* obj) { obj->v20(self); }
extern "C" void fn_803A941C(void* self, MgmVirt* obj) { obj->v20(self); }
