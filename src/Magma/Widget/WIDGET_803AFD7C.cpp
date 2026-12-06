// Magma widget helpers (packet D0630): lazy-created 0x1C objects, a zeroing helper, pmf dispatch, a virtual
// forwarder and a deleting destructor. Speed mode = the default "magma" profile (no extra header).

struct PMF_Target { void method(long, long); };
typedef void (PMF_Target::*PMF)(long, long);

extern char lbl_805403B0[];                        // 0x1C object, flag byte at +8
extern char lbl_80540388[];                        // 0x1C object, flag byte at +8
extern char lbl_805403E8[];                        // 0x18 object (address only)
extern char lbl_80540448[];                        // 0x20 pool object
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80499054[], lbl_80499020[], lbl_80499298[];   // vtables
extern short lbl_8054EE74;                         // two shorts: +0 and +2
extern unsigned long lbl_80551280;                 // word stored at +8
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook

extern "C" {
void* fn_80400B98(void* obj);                      // re-acquire the cached object (returns it)
void fn_803A969C(void* self, long del);            // base destructor of the pool class
long fn_80400FC8(void* pool, void* obj);           // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);           // pool: release obj
void fn_802A5A10(void* p);                         // operator delete
}

// 0x803AFD7C: lazily creates the 0x1C object at lbl_805403B0 (cached object if its flag is set, else new 0xC)
extern "C" void fn_803AFD7C() {
    void* p;
    if (((unsigned char*)lbl_805403B0)[8]) {
        p = fn_80400B98(lbl_805403B0);
    } else {
        p = lbl_8054DA18(12, 0);
    }
    if (p) {
        *(void**)p = lbl_80497488;
        *(unsigned long*)((char*)p + 4) = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_80499054;
        *(short*)((char*)p + 8) = lbl_8054EE74;
        *(short*)((char*)p + 0xA) = *(short*)((char*)&lbl_8054EE74 + 2);
    }
}

// 0x803AFE10 / 0x803AFE1C: address of lbl_805403E8
extern "C" void* fn_803AFE10() { return lbl_805403E8; }
extern "C" void* fn_803AFE1C() { return lbl_805403E8; }

// 0x803AFE28: zeroes three words at r3
extern "C" void fn_803AFE28(void* p) {
    *(unsigned long*)p = 0;
    *(unsigned long*)((char*)p + 4) = 0;
    *(unsigned long*)((char*)p + 8) = 0;
}

// 0x803AFE3C: returns 0
extern "C" void* fn_803AFE3C() { return 0; }

// 0x803AFE44: same lazy creation as fn_803AFD7C for the object at lbl_80540388 (word from lbl_80551280 at +8)
extern "C" void fn_803AFE44() {
    void* p;
    if (((unsigned char*)lbl_80540388)[8]) {
        p = fn_80400B98(lbl_80540388);
    } else {
        p = lbl_8054DA18(12, 0);
    }
    if (p) {
        *(void**)p = lbl_80497488;
        *(unsigned long*)((char*)p + 4) = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_80499020;
        *(unsigned long*)((char*)p + 8) = lbl_80551280;
    }
}

// 0x803AFECC: byte at +0x24
extern "C" unsigned char fn_803AFECC(void* self) { return *(unsigned char*)((char*)self + 0x24); }

// NONMATCHING: 99.6% the original calls fn_802A61B4 (__ptmf_scall4, the 4-byte-pmf helper), this build calls __ptmf_scall
// 0x803AFED4: calls the pmf stored at holder+0xC on self with (a, b) (runtime __ptmf_scall4)
extern "C" void fn_803AFED4(PMF_Target* self, void* holder, long a, long b) {
    (self->*(*(PMF*)((char*)holder + 0xC)))(a, b);
}

// 0x803AFF08: calls the pmf stored at self+0x18 on obj with (a, b) (runtime __ptmf_scall)
extern "C" void fn_803AFF08(void* self, PMF_Target* obj, long a, long b) {
    (obj->*(*(PMF*)((char*)self + 0x18)))(a, b);
}

// 0x803AFF40: stores the vtable of lbl_80499298 at +0
extern "C" void fn_803AFF40(void* self) { *(void**)self = lbl_80499298; }

// 0x803AFF50: scalar deleting destructor (base fn_803A969C; pool release or delete hook)
extern "C" void* fn_803AFF50(void* self, short del) {
    if (self) {
        fn_803A969C(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80540448, self)) fn_80400E64(lbl_80540448, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803AFFE4 / 0x803B0000: virtual call of slot 0xB4 (function 43) on obj with a (tail call)
struct VirtN {
    virtual void v0();    virtual void v1();    virtual void v2();    virtual void v3();    virtual void v4();    virtual void v5();    virtual void v6();    virtual void v7();
    virtual void v8();    virtual void v9();    virtual void v10();    virtual void v11();    virtual void v12();    virtual void v13();    virtual void v14();    virtual void v15();
    virtual void v16();    virtual void v17();    virtual void v18();    virtual void v19();    virtual void v20();    virtual void v21();    virtual void v22();    virtual void v23();
    virtual void v24();    virtual void v25();    virtual void v26();    virtual void v27();    virtual void v28();    virtual void v29();    virtual void v30();    virtual void v31();
    virtual void v32();    virtual void v33();    virtual void v34();    virtual void v35();    virtual void v36();    virtual void v37();    virtual void v38();    virtual void v39();
    virtual void v40();    virtual void v41();    virtual void v42();
    virtual void* v43(void* a);
};
extern "C" void* fn_803AFFE4(void* a, void* obj) { return ((VirtN*)obj)->v43(a); }
extern "C" void* fn_803B0000(void* a, void* obj) { return ((VirtN*)obj)->v43(a); }

// 0x803B001C: empty
extern "C" void fn_803B001C() {}

// 0x803B0020: scalar deleting tail: operator delete for del > 0, returns self
extern "C" void* fn_803B0020(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}
