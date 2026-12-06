// Magma widget packet D0687 (0x803D81F4-0x803D8888), speed mode (default "magma" profile, no extra header).
// Class kit of one widget class (class-id getters, QueryInterface chains, deleting destructors, a registrar
// destructor, member-pointer call wrappers) and the TU static initialiser at 0x803D83C8.

struct ClassDesc { const char* name; void* idptr; void* p8; void* pC; unsigned char b10, b11, b12, b13, b14; };

// member-table entry of the 0x28-byte objects in lbl_80543D18: vptr, two words, two member pointers (12 bytes each), flag
struct Elem28 {
    void* vptr; unsigned long f4; unsigned long f8;
    unsigned long pm1[3]; unsigned long pm2[3];
    unsigned char flag; unsigned char pad[3];
};
// object at lbl_80543D68: vptr, three words, 116 pointer slots from +0x10, three flag bytes at +0x1E0
struct Obj3D68 {
    void* vptr; unsigned long f4; unsigned long f8; unsigned long fC;
    void* arr[116];
    unsigned char b1E0, b1E1, b1E2;
};

extern char lbl_8049B568[];                        // class name string (+0 of the class descriptor)
extern char lbl_8049B548[], lbl_8049B538[], lbl_8049CAC8[], lbl_8049B1A8[], lbl_80497EA0[], lbl_80498DE8[];
extern char lbl_80497E88[], lbl_80497F70[], lbl_8049B600[], lbl_8049B780[], lbl_8049B508[], lbl_8049752C[];
extern char lbl_80497468[], lbl_804977A0[];
extern unsigned long lbl_8049B52C[3], lbl_8049B520[3], lbl_8042DF28[3];   // member-pointer constants (copied)
extern char lbl_8054D958, lbl_8054EDA0;            // small data (sda21)
extern char lbl_80543CE0[], lbl_80543CEC[], lbl_80543F4C[], lbl_80543F58[];
extern void* lbl_8054EDA4;                         // registrar object (vptr only)
extern void* lbl_8054EB84;                         // registrar object (vptr only)
extern void* lbl_80543CF8[];                       // object (array of one, 0x44 bytes)
extern void* lbl_8053F428[];                       // object (array of one, 0xC bytes)
extern ClassDesc lbl_80543CC8;                     // static class descriptor of this widget class
extern Elem28 lbl_80543D18[2];                     // two member-table entries
extern Obj3D68 lbl_80543D68;                       // object filled by fn_803F0E08
extern signed char lbl_8054EB9C, lbl_8054EBAE;     // "registered" guards of the two static blocks
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern unsigned long lbl_80551170, lbl_80551190, lbl_80551178, lbl_80550F28, lbl_80551370, lbl_80551150;
extern unsigned long lbl_80550FC0, lbl_80550FA8;   // class ids

extern "C" {
void* fn_803D817C(void* self, short del);           // registrar destructor (other packet)
void* fn_803D8734(void* self, short del);           // deleting destructor of lbl_80543CF8's class
void* fn_804008CC(void* self, short del);           // base destructor of the 0x44-byte object
void fn_804012AC(void*);                            // registrar base constructor
void fn_804012E8(void* self, long del);             // registrar base destructor
void fn_80402030(void*);                            // per-level registration step
void fn_8040085C(void* obj, long size, long count, long a, void* b);   // array constructor
void fn_803F0E08(void* obj, void* elem);
void fn_802A5A10(void* p);                          // operator delete
void fn_8039C75C(void* self, short del);            // dtor of lbl_8053F428 class (other packet)
void fn_8039D274(void* self, short del);            // dtor of lbl_8054EB84 class (other packet)
void* __register_global_object(void* obj, void* dtor, void* chain);
int __ptmf_test(void* p);
}

// ---- 0x803D81F4: scalar deleting destructor of the registrar object (six nested null checks around the base dtor)
extern "C" void* fn_803D81F4(void* self, short del) {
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

// ---- 0x803D8264: same destructor shape (second registrar object of the TU)
extern "C" void* fn_803D8264(void* self, short del) {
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

// 0x803D82D8 / 0x803D82E4: address of the static class descriptor
extern "C" ClassDesc* fn_803D82D8() { return &lbl_80543CC8; }
extern "C" ClassDesc* fn_803D82E4() { return &lbl_80543CC8; }

// 0x803D82F0: class id of the widget class
extern "C" unsigned long fn_803D82F0() { return lbl_80551170; }

// 0x803D82F8 / 0x803D8360: QueryInterface by class id (this or 0), eight separate id tests
extern "C" void* fn_803D82F8(void* self, unsigned long id) {
    if (id == lbl_80551170) return self;
    if (id == lbl_80551190) return self;
    if (id == lbl_80551178) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803D8360(void* self, unsigned long id) {
    if (id == lbl_80551170) return self;
    if (id == lbl_80551190) return self;
    if (id == lbl_80551178) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// NONMATCHING: 84.6% the element stores and the zeroing loop are scheduled differently (stwu/bdnz, register order)
// ---- 0x803D83C8: static initialiser of the TU (class descriptor, two registrar objects, the member-table
// objects, the zeroed table and two guarded registrations)
extern "C" void fn_803D83C8() {
    ClassDesc* d = &lbl_80543CC8;
    d->name = lbl_8049B568;
    d->idptr = &lbl_8054D958;
    d->p8 = 0;
    d->pC = &lbl_8054EDA0;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;

    // registrar object with eight registration levels
    fn_804012AC(&lbl_8054EDA4);
    lbl_8054EDA4 = lbl_80497EA0; fn_80402030(&lbl_8054EDA4);
    lbl_8054EDA4 = lbl_80498DE8; fn_80402030(&lbl_8054EDA4);
    lbl_8054EDA4 = lbl_8049B1A8; fn_80402030(&lbl_8054EDA4);
    lbl_8054EDA4 = lbl_80497E88; fn_80402030(&lbl_8054EDA4);
    lbl_8054EDA4 = lbl_80497F70; fn_80402030(&lbl_8054EDA4);
    lbl_8054EDA4 = lbl_8049B600; fn_80402030(&lbl_8054EDA4);
    lbl_8054EDA4 = lbl_8049B780; fn_80402030(&lbl_8054EDA4);
    lbl_8054EDA4 = lbl_8049B508; fn_80402030(&lbl_8054EDA4);
    __register_global_object(&lbl_8054EDA4, (void*)fn_803D817C, lbl_80543CE0);

    // object of 0x44 bytes with its vptr, registered with the deleting destructor fn_803D8734
    fn_8040085C(lbl_80543CF8, 0x44, 1, 0, 0);
    lbl_80543CF8[0] = lbl_8049B538;
    __register_global_object(lbl_80543CF8, (void*)fn_803D8734, lbl_80543CEC);

    // two 0x28-byte member-table entries
    lbl_80543D18[0].vptr = lbl_8049B548;
    lbl_80543D18[0].f4 = 0;
    lbl_80543D18[0].f8 = 0;
    {
        unsigned long a = lbl_8042DF28[0], b = lbl_8042DF28[1], c = lbl_8042DF28[2];
        lbl_80543D18[0].pm1[0] = a; lbl_80543D18[0].pm1[1] = b; lbl_80543D18[0].pm1[2] = c;
        lbl_80543D18[0].pm2[0] = a; lbl_80543D18[0].pm2[1] = b; lbl_80543D18[0].pm2[2] = c;
    }
    lbl_80543D18[0].flag = 0;
    lbl_80543D18[1].vptr = lbl_8049B548;
    lbl_80543D18[1].f4 = 0x3D;
    lbl_80543D18[1].f8 = 0;
    for (int i = 0; i < 3; i++) lbl_80543D18[1].pm1[i] = lbl_8049B52C[i];
    for (int i = 0; i < 3; i++) lbl_80543D18[1].pm2[i] = lbl_8049B520[i];
    lbl_80543D18[1].flag = 0;

    // the object at lbl_80543D68: zeroed words from +0x10 (0x3A pairs), flag bytes, then the member-table entries
    lbl_80543D68.f4 = 0;
    lbl_80543D68.f8 = 0;
    lbl_80543D68.fC = 0;
    lbl_80543D68.vptr = lbl_8049CAC8;
    {
        unsigned long* w = (unsigned long*)((char*)&lbl_80543D68 + 0xC);
        int n = 0x3A;
        do {
            w[1] = 0;
            w += 2;
            w[0] = 0;
        } while (--n != 0);
    }
    {
        unsigned char* bp = (unsigned char*)&lbl_80543D68;
        bp[0x1E0] = 0;
        bp[0x1E1] = 0;
        bp[0x1E2] = 0;
    }
    for (unsigned long i = 0; i < 2; i++) {
        if (lbl_80543D18[i].f4 != 0) {
            fn_803F0E08(&lbl_80543D68, &lbl_80543D18[i]);
        }
    }

    if (lbl_8054EB9C == 0) {
        fn_8040085C(lbl_8053F428, 0xC, 0, 0x20, lbl_8049B568 + 0xA);
        lbl_8053F428[0] = lbl_8049752C;
        __register_global_object(lbl_8053F428, (void*)fn_8039C75C, lbl_80543F4C);
        lbl_8054EB9C = 1;
    }
    if (lbl_8054EBAE == 0) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = lbl_80497468; fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = lbl_804977A0; fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_80543F58);
        lbl_8054EBAE = 1;
    }
}

// ---- 0x803D8734: deleting destructor (base destructor fn_804008CC, delete through the Magma hook)
extern "C" void* fn_803D8734(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803D87A0: word at +4
extern "C" void* fn_803D87A0(void* self) { return *(void**)((char*)self + 0x4); }

// 0x803D87A8: flag word: bit 4 = member pointer at +0x18 is set, bit 3 = member pointer at +0xc is set, OR the field at +8
extern "C" unsigned long fn_803D87A8(void* self) {
    unsigned long first = (__ptmf_test((char*)self + 0x18) != 0) ? 0x10 : 0;
    unsigned long second = (__ptmf_test((char*)self + 0xc) != 0) ? 0x8 : 0;
    unsigned long field = *(unsigned long*)((char*)self + 0x8);
    return field | (second | first);
}

// 0x803D8814: byte member at offset 0x24
extern "C" unsigned char fn_803D8814(void* self) { return *((unsigned char*)self + 0x24); }

// 0x803D881C / 0x803D8850: member-pointer call wrappers. The original loads the member pointer address into r12 and
// calls the runtime's pointer-to-member stub (fn_802A61B4 / __ptmf_scall); the C++ form below is the closest expression.
struct MgmPmfHost;
typedef void (MgmPmfHost::*MgmPmf3)(void*, void*);
// NONMATCHING: 44% the original calls the runtime stub fn_802A61B4 (this in r4, r12 = self+0xc); a C member call puts this in r3
extern "C" void fn_803D881C(void* a1, char* self, MgmPmfHost* obj, void* a4) {
    MgmPmf3 p = *(MgmPmf3*)(self + 0xc);
    (obj->*p)(a1, a4);
}
// NONMATCHING: 59% calls __ptmf_scall (this in r3, r12 = self+0x18); the C member call is the closest form (as fn_803BA77C)
extern "C" void fn_803D8850(char* self, MgmPmfHost* obj, void* a, void* b) {
    MgmPmf3 p = *(MgmPmf3*)(self + 0x18);
    (obj->*p)(a, b);
}
