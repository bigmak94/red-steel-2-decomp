// Magma widget TU 0x803B4E24-0x803B5334 (packet D0638, speed mode = default "magma" profile).
// Class kit of one widget class (class-id getters, QueryInterface, deleting destructors, registrar,
// static initialiser) plus a few virtual-dispatch helpers. Shapes copied from the pilot ACTION_803A050C.cpp.

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

struct MgmObj {                                    // only the vtable slots used here are named (slot = (off-8)/4)
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void* v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16(void* a);
    virtual void v17();
    virtual void v18();
    virtual void v19(unsigned char* id, long zero);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual long v26(unsigned char* id);
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
};

struct WidgetArg2 { unsigned long flags; char pad4[4]; unsigned char id; };
struct WidgetBits { unsigned char f0:1, f1:1, f2:1, f3:1, f4:1, f5:1, f6:1, f7:1; };
struct WidgetArg3 { char pad[0x12]; WidgetBits bits; };

extern unsigned long lbl_80551020, lbl_80551028, lbl_80551018, lbl_80550FF8, lbl_805510E0, lbl_80550FC0, lbl_80550FA8;
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern char lbl_804998B0[], lbl_80499888[], lbl_80540B20[], lbl_80540B2C[];
extern char lbl_8054D8C0, lbl_8054ECD0;      // small data (sda21)
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049A838[], lbl_80499458[], lbl_804996B0[], lbl_804997A8[], lbl_80499898[];
extern ClassDesc lbl_80540B08;                    // static class descriptor of this widget class
extern char lbl_80540B38[0x78];                   // static manager object (constructed in the initialiser)
extern void* lbl_8054ECD4;                        // registrar object (vptr only), static

extern "C" {
void fn_803B44C0(void* self, void* src);
void fn_803B0A14(void* self, long del);            // base-class deleting destructor
void fn_804008CC(void* self, long del);            // base-class deleting destructor
long fn_80400FC8(void* obj, void* self);
void fn_80400E64(void* obj, void* self);
void fn_8040085C(void* obj, long size, long a, long b, long c);
void fn_803C8000();
unsigned long fn_803D3A90(void* first, unsigned char* id);
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803B52A8(void* self, short del);
void* fn_803B523C(void* self, short del);
}

// 0x803B4E24: class id of the widget class
extern "C" unsigned long fn_803B4E24() { return lbl_80551020; }

// 0x803B4E2C: tail call to the base class function
extern "C" void fn_803B4E2C(void* self, void* src) { fn_803B44C0(self, src); }

// 0x803B4E30 / 0x803B4E50: virtual dispatch on the second argument (slot 16), first argument passed through
extern "C" void fn_803B4E30(void* a, MgmObj* b) { b->v16(a); }

// 0x803B4E4C: empty virtual function
extern "C" void fn_803B4E4C() {}

extern "C" void fn_803B4E50(void* a, MgmObj* b) { b->v16(a); }

// 0x803B4E6C: update of one widget entry from its flags (returns 1 when the entry is handled)
extern "C" long fn_803B4E6C(void* unused, MgmObj* obj, WidgetArg2* a2, WidgetArg3* a3) {
    struct Byte4 { unsigned char c; char pad[3]; };
    Byte4 id;
    Byte4 id2;
    Byte4 id3;
    fn_803C8000();
    if ((a2->flags & 1) != 0) {
        id.c = a2->id;
        obj->v19(&id.c, 0);
        if (a3->bits.f0 == 0) {
            id2.c = a2->id;
            if (obj->v26(&id2.c) != 0) {
                void* first = obj->v8();
                id3.c = a2->id;
                if ((void*)fn_803D3A90(first, &id3.c) != (void*)obj) {
                    a3->bits.f4 = 1;
                }
                obj->v31();
            } else {
                a3->bits.f5 = 1;
            }
        }
        return 1;
    }
    return 0;
}

// 0x803B4F8C: scalar deleting destructor (base destructor, then the class' manager object)
extern "C" void* fn_803B4F8C(void* self, short del) {
    if (self) {
        if (self) { if (self) { fn_803B0A14(self, 0); } }
    if (del > 0 && self) {
        if (fn_80400FC8(lbl_80540B38, self)) {
            fn_80400E64(lbl_80540B38, self);
        } else {
            lbl_8054DA1C(self);
        }
    }
    }
    return self;
}

// 0x803B5028: class id of the parent class
extern "C" unsigned long fn_803B5028() { return lbl_80551028; }

// 0x803B5030 / 0x803B508C: QueryInterface by class id (this or 0)
extern "C" void* fn_803B5030(void* self, unsigned long id) {
    if (id == lbl_80551028) return self;
    if (id == lbl_80551020) return self;
    if (id == lbl_80551018) return self;
    if (id == lbl_80550FF8) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803B508C: QueryInterface by class id (this or 0), second class of the TU
extern "C" void* fn_803B508C(void* self, unsigned long id) {
    if (id == lbl_80551028) return self;
    if (id == lbl_80551020) return self;
    if (id == lbl_80551018) return self;
    if (id == lbl_80550FF8) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803B50E8: static initialiser of the widget TU (class descriptor + registrar + manager object)
extern "C" void fn_803B50E8() {
    ClassDesc* d = &lbl_80540B08;
    d->name = lbl_804998B0;
    d->idptr = &lbl_8054D8C0;
    d->p8 = 0;
    d->pC = &lbl_8054ECD0;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054ECD4);
    lbl_8054ECD4 = lbl_80497EA0; fn_80402030(&lbl_8054ECD4);
    lbl_8054ECD4 = lbl_80498DE8; fn_80402030(&lbl_8054ECD4);
    lbl_8054ECD4 = lbl_8049A838; fn_80402030(&lbl_8054ECD4);
    lbl_8054ECD4 = lbl_80499458; fn_80402030(&lbl_8054ECD4);
    lbl_8054ECD4 = lbl_804996B0; fn_80402030(&lbl_8054ECD4);
    lbl_8054ECD4 = lbl_804997A8; fn_80402030(&lbl_8054ECD4);
    lbl_8054ECD4 = lbl_80499898; fn_80402030(&lbl_8054ECD4);
    __register_global_object(&lbl_8054ECD4, (void*)fn_803B52A8, lbl_80540B20);
    fn_8040085C(lbl_80540B38, 0x78, 1, 0, 0);
    *(void**)lbl_80540B38 = lbl_80499888;
    __register_global_object(lbl_80540B38, (void*)fn_803B523C, lbl_80540B2C);
}

// 0x803B523C: scalar deleting destructor
extern "C" void* fn_803B523C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803B52A8: destructor of the registrar object (nested null checks around one base-dtor call)
extern "C" void* fn_803B52A8(void* self, short del) {
    if (self) {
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
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803B531C / 0x803B5328: address of the static class descriptor
extern "C" void* fn_803B531C() { return &lbl_80540B08; }
extern "C" void* fn_803B5328() { return &lbl_80540B08; }
