// Magma widget group, packet D0635 (0x803B3C7C-0x803B4474), speed mode (default "magma" profile, no include).
// Field access by raw offset (FLD); virtual calls go through the VX view below (slot k = byte offset 8 + 4k).

// The original saves 5 registers with _savegpr_N (not stmw): switch lmw/stmw off for this file.
#pragma use_lmw_stmw off

#define FLD(p, off, T) (*(T*)((char*)(p) + (off)))

// Vtable view: virtual slot k is the word at byte offset 8 + 4k; used slots: v0 (+8), v4 (+0x18), v7 (+0x24),
// v14 (+0x40), v41 (+0xac). Calls through it load the vptr into r12 as the original does.
struct VX {
    virtual void* v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*, long);
    virtual void v5();
    virtual void v6();
    virtual void v7(void*, void*, long, long, long);
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual long v14(void*);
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
    virtual long v41();
};

extern unsigned long lbl_80550FF8;
extern unsigned long lbl_80551018;
extern unsigned long lbl_805510E0;
extern unsigned long lbl_80550FC0;
extern unsigned long lbl_80550FA8;
extern void* lbl_80551448;                 // word compared with the result of a virtual call on the 0x28 object
extern void* lbl_80551460;                 // word passed to the sub-object constructor
extern void (*lbl_8054DA1C)(void*);        // Magma delete hook
extern char lbl_804995E8[];                // vtable of this class
extern char lbl_804996C8[], lbl_80497EA0[], lbl_80498DE8[], lbl_8049A838[], lbl_80499458[], lbl_804996B0[];
extern char lbl_804996A0[];
extern char lbl_8054D8B0, lbl_8054ECB8;    // small data: address taken with li r,sym@sda21
extern void* lbl_8054ECBC;                 // small data: registrar object (vptr only)
extern char lbl_80540A68[], lbl_80540A98[], lbl_80540A80[], lbl_80540A8C[];

extern "C" {
void* fn_803B08EC(void*);                  // base constructor
void fn_803A8FF4(void*, void*);            // sub-object constructor (this+0x24)
void* fn_803B0CF4(void*, long);            // tail-call target of fn_803B3CE4
void fn_803B15D8(void*);
void fn_803C9874(void*, long, long, long);
void fn_803C7C58(void*, void*);
void fn_803C7D24(void*, void*);
void fn_803B0A14(void*, long);
long fn_80400FC8(void*, void*);
void fn_80400E64(void*, void*);
void fn_804008CC(void*, long);
void fn_8040085C(void*, unsigned long, long, long, long);
void fn_804012AC(void*);
void fn_80402030(void*);
void fn_804012E8(void*, long);
void fn_802A5A10(void*);
void* fn_803B43F0(void*, short);
void* fn_803B4384(void*, short);
void __register_global_object(void*, void*, void*);
}

// ---- 0x803B3C7C: class id
extern "C" unsigned long fn_803B3C7C() { return lbl_80550FF8; }

// ---- 0x803B3C84: constructor (base, vptr, fields, sub-object), returns this
extern "C" void* fn_803B3C84(void* self) {
    fn_803B08EC(self);
    *(void**)self = lbl_804995E8;
    FLD(self, 0x68, long) = 0;
    FLD(self, 0x6c, long) = -1;
    FLD(self, 0x70, unsigned char) = 1;
    fn_803A8FF4((char*)self + 0x24, lbl_80551460);
    return self;
}

// ---- 0x803B3CE4: tail call
extern "C" void* fn_803B3CE4(void* a, long b) { return fn_803B0CF4(a, b); }

// ---- 0x803B3CE8 / 0x803B3D08: virtual call of slot 0x40 on the second argument, first argument passed on
extern "C" long fn_803B3CE8(void* a, void* b) { return ((VX*)b)->v14(a); }

// ---- 0x803B3D04: empty
extern "C" void fn_803B3D04() {}

// ---- 0x803B3D08
extern "C" long fn_803B3D08(void* a, void* b) { return ((VX*)b)->v14(a); }

// ---- 0x803B3D24: update (clamped by virtual slot 0xac of this), then fn_803B15D8
extern "C" void fn_803B3D24(void* self) {
    if (FLD(self, 0x2c, long) != 0) {
        void* o = FLD(self, 0x28, void*);
        if (((VX*)o)->v0() != lbl_80551448) {
            long r31 = FLD(self, 0x68, long);
            long d = ((VX*)self)->v41();
            if (d != 0) {
                if (d > 0 || (unsigned long)r31 >= (unsigned long)(-d)) r31 += d;
            }
            fn_803C9874(FLD(self, 0x2c, void*), r31, 0, 0);
        }
    }
    fn_803B15D8(self);
}

// ---- 0x803B3DD0: as fn_803B3D24, then fn_803C7C58(this, arg)
extern "C" void fn_803B3DD0(void* self, void* arg) {
    if (FLD(self, 0x2c, long) != 0) {
        void* o = FLD(self, 0x28, void*);
        if (((VX*)o)->v0() != lbl_80551448) {
            long r31 = FLD(self, 0x68, long);
            long d = ((VX*)self)->v41();
            if (d != 0) {
                if (d > 0 || (unsigned long)r31 >= (unsigned long)(-d)) r31 += d;
            }
            fn_803C9874(FLD(self, 0x2c, void*), r31, 0, 0);
        }
    }
    fn_803C7C58(self, arg);
}

// ---- 0x803B3E8C: as fn_803B3DD0 with fn_803C7D24
extern "C" void fn_803B3E8C(void* self, void* arg) {
    if (FLD(self, 0x2c, long) != 0) {
        void* o = FLD(self, 0x28, void*);
        if (((VX*)o)->v0() != lbl_80551448) {
            long r31 = FLD(self, 0x68, long);
            long d = ((VX*)self)->v41();
            if (d != 0) {
                if (d > 0 || (unsigned long)r31 >= (unsigned long)(-d)) r31 += d;
            }
            fn_803C9874(FLD(self, 0x2c, void*), r31, 0, 0);
        }
    }
    fn_803C7D24(self, arg);
}

// ---- 0x803B3F48: virtual slot 0x18 of the 0x28 object with (0x2c, a)
extern "C" void fn_803B3F48(void* self, long a, long b) {
    if (FLD(self, 0x2c, long) != 0) {
        if (b != 0 || ((VX*)FLD(self, 0x28, void*))->v0() != lbl_80551448) {
            void* o = FLD(self, 0x28, void*);
            ((VX*)o)->v4(FLD(self, 0x2c, void*), a);
        }
    }
}

// ---- 0x803B3FCC: scroll/advance of the stored range (0x68, 0x6c, 0x70), returns 1
extern "C" long fn_803B3FCC(void* self, long a, long b, long c) {
    if (FLD(self, 0x2c, long) != 0) {
        struct Rng { long a; long b; unsigned char c; } rng;
        rng = *(struct Rng*)((char*)self + 0x68);
        long r30 = FLD(self, 0x68, long);
        long d1 = ((VX*)self)->v41();
        if (d1 != 0) {
            if (d1 > 0 || (unsigned long)r30 >= (unsigned long)(-d1)) r30 += d1;
        }
        rng.a = r30;
        long d2 = ((VX*)self)->v41();
        if (FLD(self, 0x68, long) + d2 < 0) {
            b += rng.a;
            if (b < 0) b = 0;
        }
        long d3 = ((VX*)self)->v41();
        if (d3 != 0) {
            if (d3 > 0 || (unsigned long)a >= (unsigned long)(-d3)) a += d3;
        }
        ((VX*)FLD(self, 0x28, void*))->v7(&rng, FLD(self, 0x2c, void*), a, b, c);
        FLD(self, 0x68, long) = rng.a;
        FLD(self, 0x6c, long) = rng.b;
        FLD(self, 0x70, unsigned char) = rng.c;
        long d4 = ((VX*)self)->v41();
        FLD(self, 0x68, long) -= d4;
    }
    return 1;
}

// ---- 0x803B412C: returns 0
extern "C" long fn_803B412C() { return 0; }

// ---- 0x803B4134: scalar deleting destructor (base dtor, then the class' release through lbl_80540A98 or the hook)
extern "C" void* fn_803B4134(void* self, short del) {
    if (self) {
        fn_803B0A14(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80540A98, self)) fn_80400E64(lbl_80540A98, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// ---- 0x803B41C8: class id (parent)
extern "C" unsigned long fn_803B41C8() { return lbl_80551018; }

// ---- 0x803B41D0 / 0x803B4214: QueryInterface by class id (this or 0)
extern "C" void* fn_803B41D0(void* self, unsigned long id) {
    if (id == lbl_80551018) return self;
    if (id == lbl_80550FF8) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803B4214(void* self, unsigned long id) {
    if (id == lbl_80551018) return self;
    if (id == lbl_80550FF8) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// ---- 0x803B4258: static initialiser (static object lbl_80540A68, registrar objects, lbl_80540A98)
struct SObj { void* vptr; void* p4; long p8; void* pC; unsigned char b10, b11, b12, b13, b14; };
extern "C" void fn_803B4258() {
    ((SObj*)lbl_80540A68)->vptr = lbl_804996C8;
    ((SObj*)lbl_80540A68)->p4 = &lbl_8054D8B0;
    SObj* o = (SObj*)lbl_80540A68;
    o->p8 = 0;
    o->pC = &lbl_8054ECB8;
    o->b10 = 1; o->b11 = 0; o->b12 = 0; o->b13 = 0; o->b14 = 0;
    fn_804012AC(&lbl_8054ECBC);
    lbl_8054ECBC = lbl_80497EA0; fn_80402030(&lbl_8054ECBC);
    lbl_8054ECBC = lbl_80498DE8; fn_80402030(&lbl_8054ECBC);
    lbl_8054ECBC = lbl_8049A838; fn_80402030(&lbl_8054ECBC);
    lbl_8054ECBC = lbl_80499458; fn_80402030(&lbl_8054ECBC);
    lbl_8054ECBC = lbl_804996B0; fn_80402030(&lbl_8054ECBC);
    __register_global_object(&lbl_8054ECBC, (void*)fn_803B43F0, lbl_80540A80);
    fn_8040085C(lbl_80540A98, 0x74, 1, 0, 0);
    *(void**)lbl_80540A98 = lbl_804996A0;
    __register_global_object(lbl_80540A98, (void*)fn_803B4384, lbl_80540A8C);
}

// ---- 0x803B4384: scalar deleting destructor of the class at lbl_80540A98
extern "C" void* fn_803B4384(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// ---- 0x803B43F0: registrar object destructor (five levels collapse to null checks + base dtor)
extern "C" void* fn_803B43F0(void* self, short del) {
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

// ---- 0x803B445C / 0x803B4468: address of the static object
extern "C" void* fn_803B445C() { return lbl_80540A68; }
extern "C" void* fn_803B4468() { return lbl_80540A68; }
