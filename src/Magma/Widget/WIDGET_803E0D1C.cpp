// Magma widget TU, packet D0698 (speed mode = default "magma" profile, no include).
// Class with vtable lbl_8049BC18 (member at +0xc, container at +0x0), its static initialiser, and two thunks.

struct VT53 {
    virtual void* v0();
    virtual void* v1();
    virtual void* v2();
    virtual void* v3();
    virtual void* v4();
    virtual void* v5();
    virtual void* v6();
    virtual void* v7();
    virtual void* v8();
    virtual void* v9();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual void* v18();
    virtual void* v19();
    virtual void* v20();
    virtual void* v21();
    virtual void* v22();
    virtual void* v23();
    virtual void* v24();
    virtual void* v25();
    virtual void* v26();
    virtual void* v27();
    virtual void* v28();
    virtual void* v29();
    virtual void* v30();
    virtual void* v31();
    virtual void* v32();
    virtual void* v33();
    virtual void* v34();
    virtual void* v35();
    virtual void* v36();
    virtual void* v37();
    virtual void* v38();
    virtual void* v39();
    virtual void* v40();
    virtual void* v41();
    virtual void* v42();
    virtual void* v43();
    virtual void* v44();
    virtual void* v45();
    virtual void* v46();
    virtual void* v47();
    virtual void* v48();
    virtual void* v49();
    virtual void* v50();
    virtual void* v51();
    virtual void* v52(void* a);
};

// virtual slot helper: function pointer stored at vptr + off (off = 8 + 4 * slot)
static inline void* vfn(void* obj, unsigned long off) { return *(void**)((char*)*(void**)obj + off); }

extern char lbl_8049BC18[];                       // vtable of the class (0x..C.. words)
extern char lbl_8049BC78[];                       // vtable of the static-initialised class
extern void (*lbl_8054DA1C)(void*);               // Magma delete hook, called through a pointer
extern unsigned long lbl_805511B0, lbl_80551150, lbl_80550FC0, lbl_80550FA8;   // class ids
extern char lbl_8049BC60[], lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[];   // registrar entries
extern char lbl_8054D988, lbl_8054EDD0;          // small-data objects (<= 8 bytes): address stored
extern void* lbl_8054EDD4;                       // registrar object (vptr only)
extern char lbl_80544938[];                      // __register_global_object chain node

struct SObj {                                    // static object at lbl_80544920 (0x15 bytes)
    void* vptr; void* p4; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern SObj lbl_80544920;

extern "C" {
void fn_803D05EC(void* self);                    // base constructor
void fn_803A1D40(void* member);                  // member constructor
void fn_803A0DE0(void* member, long del);        // member destructor
void fn_803D0608(void* self, long del);          // base destructor
void fn_804044E4(void* local);                   // constructs a 4-byte key local
void fn_803A0C0C(void* arr, void* elem, void* flag);   // grow-and-insert helper of the array
void fn_804012AC(void* reg);                     // registrar base constructor
void fn_80402030(void* reg);                     // per-level registration step
void fn_804012E8(void* reg, long del);           // registrar base destructor
void fn_802A5A10(void* p);                       // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
}

// 0x803E0D1C: constructor (base, vptr, member)
extern "C" void* fn_803E0D1C(void* self) {
    fn_803D05EC(self);
    *(void**)self = lbl_8049BC18;
    fn_803A1D40((char*)self + 0xc);
    return self;
}

extern "C" void fn_803E0F94(char* self);         // clear the pointer array (virtual slot 3 on each element)

// 0x803E0D60: scalar deleting destructor (container cleared, member destroyed, base destructor)
extern "C" void* fn_803E0D60(void* self, short del) {
    if (self) {
        *(void**)self = lbl_8049BC18;
        fn_803E0F94((char*)self);
        void* m = (char*)self + 0xc;
        if (m) { if (m) { if (m) { if (m) { if (m) {
            fn_803A0DE0(m, 0);
        } } } } }
        fn_803D0608(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803E0E04: thunk: b->v52(a)
extern "C" void* fn_803E0E04(void* a, void* b) {
    return ((VT53*)b)->v52(a);
}

// 0x803E0E20: empty virtual
extern "C" void fn_803E0E20() {}

// 0x803E0E24: same thunk as fn_803E0E04
extern "C" void* fn_803E0E24(void* a, void* b) {
    return ((VT53*)b)->v52(a);
}

// 0x803E0E40: empty virtual
extern "C" void fn_803E0E40() {}

// 0x803E0E44: getter of the word at +0x10
extern "C" void* fn_803E0E44(char* self) {
    return *(void**)(self + 0x10);
}

// 0x803E0E4C: element getter arr[index] (arr at +0xc)
extern "C" void* fn_803E0E4C(char* self, long index) {
    void** arr = *(void***)(self + 0xc);
    return arr[index];
}

// 0x803E0E5C: find the element whose id (+8) equals *key; 0 if none
// NONMATCHING: 90.7% loop register assignment (iterator in r6, original r7); logic exact
extern "C" void* fn_803E0E5C(char* self, unsigned long* key) {
    void** p = *(void***)(self + 0xc);
    void** end = p + *(unsigned long*)(self + 0x10);
    while (p != end) {
        if (*(unsigned long*)((char*)*p + 8) == *key) return *p;
        p++;
    }
    return 0;
}

// 0x803E0E98: same search with a local key constructed by fn_804044E4
// NONMATCHING: 91.1% the found element is reloaded from the array in the original (CSE here); logic exact
extern "C" void* fn_803E0E98(char* self) {
    unsigned long key;
    fn_804044E4(&key);
    void** p = *(void***)(self + 0xc);
    void** end = p + *(unsigned long*)(self + 0x10);
    for (; p != end; ++p) {
        if (*(unsigned long*)((char*)*p + 8) == key) return *p;
    }
    return 0;
}

// 0x803E0F08: append value to the array (grow helper when full), then value->v9(self)
// NONMATCHING: 99.5% stack slot of the flag local (original 0x8, here 0xc)
extern "C" void fn_803E0F08(char* self, void* value) {
    void* v = value;
    unsigned long n = *(unsigned long*)(self + 0x10);
    unsigned long cap = *(unsigned long*)(self + 0x14);
    if (n < cap) {
        unsigned long m = n + 1;
        *(unsigned long*)(self + 0x10) = m;
        void** arr = *(void***)(self + 0xc);
        unsigned long idx = m - 1;
        arr[idx] = v;
    } else {
        unsigned char flag = 0;
        fn_803A0C0C(self + 0xc, &v, &flag);
    }
    ((void(*)(void*, void*))vfn(v, 0x2c))(v, self);
}

// 0x803E0F94: call virtual slot 3 (arg 1) on every non-null element, then count = 0
// NONMATCHING: 97.2% register order of the loop check and the count reset (original reuses the loaded count)
extern "C" void fn_803E0F94(char* self) {
    void** p = *(void***)(self + 0xc);
    unsigned long n;
    while (p != *(void***)(self + 0xc) + (n = *(unsigned long*)(self + 0x10))) {
        void* obj = *p;
        if (obj) ((void(*)(void*, long))vfn(obj, 0x14))(obj, 1);
        p++;
    }
    *(unsigned long*)(self + 0x10) = n - n;
}

// 0x803E1010: the class id stored at lbl_805511B0
extern "C" unsigned long fn_803E1010() { return lbl_805511B0; }

// 0x803E1018: QueryInterface by class id (self or 0)
extern "C" void* fn_803E1018(void* self, unsigned long id) {
    if (id == lbl_805511B0) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803E1050: same QueryInterface as fn_803E1018
extern "C" void* fn_803E1050(void* self, unsigned long id) {
    if (id == lbl_805511B0) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

extern "C" void* fn_803E115C(void* self, short del);

// 0x803E1088: static initialiser (static object + registrar object with four levels + __register_global_object)
extern "C" void fn_803E1088() {
    lbl_80544920.vptr = (char*)lbl_8049BC78 + 0x14;
    lbl_80544920.p4 = &lbl_8054D988;
    lbl_80544920.p8 = 0;
    lbl_80544920.pC = &lbl_8054EDD0;
    lbl_80544920.b10 = 1; lbl_80544920.b11 = 0; lbl_80544920.b12 = 0;
    lbl_80544920.b13 = 0; lbl_80544920.b14 = 0;
    fn_804012AC(&lbl_8054EDD4);
    lbl_8054EDD4 = lbl_80497EA0; fn_80402030(&lbl_8054EDD4);
    lbl_8054EDD4 = lbl_80498DE8; fn_80402030(&lbl_8054EDD4);
    lbl_8054EDD4 = lbl_8049B1A8; fn_80402030(&lbl_8054EDD4);
    lbl_8054EDD4 = lbl_8049BC60; fn_80402030(&lbl_8054EDD4);
    __register_global_object(&lbl_8054EDD4, (void*)fn_803E115C, lbl_80544938);
}

// 0x803E115C: destructor of the registrar object (nested null checks around the base destructor)
extern "C" void* fn_803E115C(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) {
            fn_804012E8(self, 0);
        } } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803E11C4 / 0x803E11D0: address of the static object
extern "C" void* fn_803E11C4() { return &lbl_80544920; }
extern "C" void* fn_803E11D0() { return &lbl_80544920; }
