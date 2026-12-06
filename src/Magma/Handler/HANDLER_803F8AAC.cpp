// Magma "DrawHandler" class (packet D0725, whole TU, speed mode = default "magma" profile, no extra header).
// Two vtables: primary at +0, secondary (offset 0x44 into the same table) at +4; flag byte at +0xC (base ctor).

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_80549440;                     // static class descriptor of DrawHandler
extern char lbl_8049DE18[];                        // class name string "DrawHandler"
extern char lbl_8049DDA8[];                        // vtable of DrawHandler (primary)
extern char lbl_8054D9D8;                          // static object (idptr of the descriptor)
extern char lbl_8054EEE0;                          // static object (pC of the descriptor)
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern unsigned long lbl_805512A8, lbl_805512B8;   // class ids
extern unsigned long lbl_80550FC0, lbl_80550FA8;   // class ids (parent classes)
extern void* lbl_8054EEE4;                         // registrar object (vptr only), static
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049DD80[], lbl_8049DE00[];   // registrar levels (vtables)
extern char lbl_80549458[];                        // __register_global_object chain node

extern "C" {
void fn_803F8ECC(void* self, long flag);  // base class constructor (outside this packet)
void* fn_803F8EF0(void* self, long del);           // base class deleting destructor (outside this packet)
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803F8CF0(void* self, short del);          // registrar destructor (defined below)
void* fn_803F8AF0(void* self, short del);          // scalar deleting destructor (defined below)
}

// Dispatch target of fn_803F8B6C / fn_803F8B88: virtual slot 46 (0xC0 = 8 + 46 * 4)
struct Dispatch {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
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
    virtual void* v46(void* arg);
};

// 0x803F8AAC: constructor (flag passed through to the base constructor)
extern "C" void* fn_803F8AAC(void* self, long flag) {
    fn_803F8ECC(self, flag);
    *(void**)self = lbl_8049DDA8;
    ((void**)self)[1] = lbl_8049DDA8 + 0x44;
    return self;
}

// 0x803F8D70 (out of address order: defined before its callee fn_803F8AF0, which would otherwise be inlined into it)
// 0x803F8D70: deleting destructor thunk for the secondary base (this - 4)
// The original forwards r4 unchanged (no extsh): the call goes through a long-typed cast of fn_803F8AF0 (tail b).
extern "C" void* fn_803F8D70(void* self, long del) { return ((void* (*)(void*, long))fn_803F8AF0)((char*)self - 4, del); }

// 0x803F8AF0: scalar deleting destructor
extern "C" void* fn_803F8AF0(void* self, short del) {
    if (self) {
        fn_803F8EF0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F8B5C / 0x803F8B64: virtual getters returning 0
extern "C" void* fn_803F8B5C() { return 0; }
extern "C" void* fn_803F8B64() { return 0; }

// 0x803F8B6C / 0x803F8B88: tail call of virtual slot 46 on the second argument, first argument passed on
extern "C" void* fn_803F8B6C(void* a, Dispatch* b) { return b->v46(a); }
extern "C" void* fn_803F8B88(void* a, Dispatch* b) { return b->v46(a); }

// 0x803F8BA4: empty virtual
extern "C" void fn_803F8BA4() {}

// 0x803F8BA8: class id of DrawHandler
extern "C" unsigned long fn_803F8BA8() { return lbl_805512A8; }

// 0x803F8BB0 / 0x803F8BE8: QueryInterface by class id (this or 0)
extern "C" void* fn_803F8BB0(void* self, unsigned long id) {
    if (id == lbl_805512A8) return self;
    if (id == lbl_805512B8) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803F8BE8(void* self, unsigned long id) {
    if (id == lbl_805512A8) return self;
    if (id == lbl_805512B8) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803F8C20: static initialiser (class descriptor + four-level registrar object)
extern "C" void fn_803F8C20() {
    ClassDesc* d = &lbl_80549440;
    d->name = lbl_8049DE18;
    d->idptr = &lbl_8054D9D8;
    d->p8 = 0;
    d->pC = &lbl_8054EEE0;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EEE4);
    lbl_8054EEE4 = lbl_80497EA0; fn_80402030(&lbl_8054EEE4);
    lbl_8054EEE4 = lbl_80498DE8; fn_80402030(&lbl_8054EEE4);
    lbl_8054EEE4 = lbl_8049DD80; fn_80402030(&lbl_8054EEE4);
    lbl_8054EEE4 = lbl_8049DE00; fn_80402030(&lbl_8054EEE4);
    __register_global_object(&lbl_8054EEE4, (void*)fn_803F8CF0, lbl_80549458);
}

// 0x803F8CF0: destructor of the registrar object (four levels collapse to null checks + base dtor)
extern "C" void* fn_803F8CF0(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    fn_804012E8(self, 0);
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F8D58 / 0x803F8D64: address of the static class descriptor
extern "C" void* fn_803F8D58() { return &lbl_80549440; }
extern "C" void* fn_803F8D64() { return &lbl_80549440; }

