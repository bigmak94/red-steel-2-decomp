// Magma action class kit (packet D0607, speed mode = default "magma" profile, no extra header).
// Shapes copied from the verified pilot src/Magma/Action/ACTION_803A050C.cpp.
struct MgmString { char buf[12]; };

extern unsigned long lbl_80550F80, lbl_80550F20, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern void* lbl_80551178;                        // pointer global, passed as the argument of v1
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern char lbl_80498710[];                       // literal pool: "Area", "Frame" (+5)
extern char lbl_80498640[];                       // vtable of this class
extern char lbl_8054D838;                         // sda data referenced by the descriptor
extern char lbl_8054EC20;                         // sda data referenced by the descriptor
extern void* lbl_8054EC24;                        // registrar object (vptr only)
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80497E70[], lbl_804986F8[];
extern char lbl_8053F9F0[];                       // __register_global_object chain node

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_8053F9D8;                    // static class descriptor of this class

struct MgmObj {                                    // Magma object: vtable + members
    virtual void v0(); virtual long v1x(void* a); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7();
    virtual MgmObj* v8();                          // slot 0x28
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(long a, long b);              // slot 0x44
};
struct MgmSizeObj { char pad[0x14]; long unk14; };
struct MgmElem { char pad[0x14]; unsigned short unk18; };

extern "C" {
void* fn_8039F97C(void* self);                     // base-class constructor
void* fn_8039F9C0(void* self, short del);          // base-class deleting destructor
void* fn_8039FB8C(MgmString*, const char*);        // MgmString::MgmString(const char*)
void fn_80405E6C(void* self, MgmString* name, void** out);
void fn_80405A9C(void* self, MgmString* name, long* out);
void fn_8038F8CC(MgmString*, long);                // MgmString::~MgmString
void* fn_803AA90C(void* p);
long fn_803C9EE4(void* obj, long a);
unsigned char fn_803C9874(void* obj, long a, long b, long c);
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803A4CD4(void* self, short del);
}

// 0x803A4910: constructor (base constructor, then vptr)
extern "C" void* fn_803A4910(void* self) {
    fn_8039F97C(self);
    *(char**)self = lbl_80498640;
    return self;
}

// 0x803A494C: scalar deleting destructor
extern "C" void* fn_803A494C(void* self, short del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A49B8: name lookups, virtual call chain, 16-bit element size
// NONMATCHING: 89.1% the original builds the two MgmString names with a real constructor (this evaluated last), which
// the out-of-line extern "C" form cannot reproduce; register allocation of elem/var31 and one extra zero load differ
extern "C" void* fn_803A49B8(MgmObj* self, MgmSizeObj* arg, unsigned char* out) {
    MgmString name1;
    *out = 0;
    void* spC = 0;
    fn_8039FB8C(&name1, lbl_80498710);
    fn_80405E6C(self, &name1, &spC);
    fn_8038F8CC(&name1, 0);
    MgmObj* elem = 0;
    if (spC) {
        elem = (MgmObj*)fn_803AA90C(spC);
    }
    long var31 = 0;
    long sp8 = var31;
    MgmString name2;
    fn_8039FB8C(&name2, lbl_80498710 + 5);
    fn_80405A9C(self, &name2, &sp8);
    fn_8038F8CC(&name2, 0);
    if (elem) {
        if (arg && sp8 == arg->unk14 / (long)((MgmElem*)elem)->unk18) {
            MgmObj* temp = self->v8();
            if (temp) var31 = temp->v1x(lbl_80551178);
            if (var31 != 0 && fn_803C9EE4(elem, var31) >= 0) elem->v15(0, 0);
        }
        *out = fn_803C9874(elem, sp8 * ((MgmElem*)elem)->unk18, 1, 0);
    }
    return 0;
}

// 0x803A4B30: class id getter
extern "C" unsigned long fn_803A4B30() { return lbl_80550F80; }

// 0x803A4B38 / 0x803A4B88: QueryInterface by class id (this or 0)
extern "C" void* fn_803A4B38(void* self, unsigned long id) {
    if (id == lbl_80550F80) return self;
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803A4B88(void* self, unsigned long id) {
    if (id == lbl_80550F80) return self;
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803A4BD8: static initialiser (class descriptor + six-level registrar object)
extern "C" void fn_803A4BD8() {
    ClassDesc* d = &lbl_8053F9D8;
    d->name = lbl_80498710 + 0x64;
    d->idptr = &lbl_8054D838;
    d->p8 = 0;
    d->pC = &lbl_8054EC20;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EC24);
    lbl_8054EC24 = lbl_80497EA0; fn_80402030(&lbl_8054EC24);
    lbl_8054EC24 = lbl_80498DE8; fn_80402030(&lbl_8054EC24);
    lbl_8054EC24 = lbl_8049B1A8; fn_80402030(&lbl_8054EC24);
    lbl_8054EC24 = lbl_80497E88; fn_80402030(&lbl_8054EC24);
    lbl_8054EC24 = lbl_80497E70; fn_80402030(&lbl_8054EC24);
    lbl_8054EC24 = lbl_804986F8; fn_80402030(&lbl_8054EC24);
    __register_global_object(&lbl_8054EC24, (void*)fn_803A4CD4, lbl_8053F9F0);
}

// 0x803A4CD4: destructor of the registrar object (six inlined levels collapse to null checks + base dtor)
extern "C" void* fn_803A4CD4(void* self, short del) {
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

// 0x803A4D44 / 0x803A4D50: address of the static class descriptor
extern "C" void* fn_803A4D44() { return &lbl_8053F9D8; }
extern "C" void* fn_803A4D50() { return &lbl_8053F9D8; }
