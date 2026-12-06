// Magma "MGM:Font" packet D0721 (0x803F7838-0x803F7C08). Speed mode = default "magma" profile.
// Object layout of the font class kit at 0x803F7838: primary vtable at +0 (lbl_8049DBC0), a second base
// (vtable lbl_8049DC20) at +0xC, four words at +0x10..+0x1C and a byte flag at +0x20.

extern "C" {
void fn_802A5A10(void* p);                              // operator delete
void fn_803D05EC(void* self);                           // base constructor (vtable lbl_8049B164)
void fn_803D0608(void* self, long del);                 // base destructor
void fn_803A969C(void* self, long del);                 // base destructor (second base)
void* fn_803AA9D4(void* self);                          // element lookup: self->data[self->count - 1] or 0
long fn_80400FC8(void* pool, void* obj);                // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);                // pool: release obj
void fn_804012E8(void* self, long del);                 // registrar base destructor
void* fn_803F7B2C(char* self, short del);               // owned pointer at +0 deleted, then operator delete
}

extern void (*lbl_8054DA1C)(void*);                     // Magma operator delete hook (called through a pointer)
extern char lbl_8049DBC0[], lbl_8049DC20[];             // vtables of the font class
extern char lbl_8053FDD0[], lbl_805491E8[];             // pools of the font class
extern char lbl_80549230[];                             // static object (0x1E8 bytes)
extern unsigned long lbl_80550FD0, lbl_80550FC0, lbl_80550FA8;   // class ids

// 0x803F7838: constructor (base constructor, vtables, zeroed members)
extern "C" void* fn_803F7838(char* self) {
    fn_803D05EC(self);
    *(void**)self = lbl_8049DBC0;
    *(void**)(self + 0xc) = lbl_8049DC20;
    *(unsigned long*)(self + 0x10) = 0;
    *(unsigned long*)(self + 0x14) = 0;
    *(unsigned long*)(self + 0x18) = 0;
    *(unsigned long*)(self + 0x1c) = 0;
    *(unsigned char*)(self + 0x20) = 0;
    return self;
}

// 0x803F7898: deleting destructor of the second base (vtable lbl_8049DC20)
extern "C" void* fn_803F7898(char* self, short del) {
    if (self) {
        if (self + 4) { if (self + 4) { if (self + 4) fn_803F7B2C(self + 4, 0); } }
        fn_803A969C(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053FDD0, self)) fn_80400E64(lbl_8053FDD0, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803F794C: deleting destructor of the primary class (vtable lbl_8049DBC0)
extern "C" void* fn_803F794C(char* self, short del) {
    if (self) {
        char* sec = self + 0xc;
        if (sec) {
            if (sec + 4) { if (sec + 4) { if (sec + 4) fn_803F7B2C(sec + 4, 0); } }
            fn_803A969C(sec, 0);
        }
        fn_803D0608(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_805491E8, self)) fn_80400E64(lbl_805491E8, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// Interface of the object's virtual table: 68 unused slots, then the two slots the wrappers call
// (the vtable pointer is at +0, slot n at 8+4n: 0x118 = slot 68, 0x11C = slot 69).
struct FNT_VI {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67();
    virtual void* v68(void* a);
    virtual void* v69(void* a);
};

// 0x803F7A20: forwards to virtual slot 0x118 of the object: obj->v68(a)
extern "C" void* fn_803F7A20(void* a, FNT_VI* obj) { return obj->v68(a); }

// 0x803F7A3C: empty virtual
extern "C" void fn_803F7A3C() {}

// 0x803F7A40: forwards to virtual slot 0x11C of the object: obj->v69(a)
extern "C" void* fn_803F7A40(void* a, FNT_VI* obj) { return obj->v69(a); }

// 0x803F7A5C: empty virtual
extern "C" void fn_803F7A5C() {}

// 0x803F7A60: scalar delete helper: operator delete when del > 0
extern "C" void* fn_803F7A60(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F7AA4: class id getter
extern "C" void* fn_803F7AA4() { return lbl_80549230; }

// 0x803F7AB0: class id getter (same object)
extern "C" void* fn_803F7AB0() { return lbl_80549230; }

// 0x803F7ABC: element lookup on the object at +0xC
extern "C" void* fn_803F7ABC(char* self) { return fn_803AA9D4(self + 0xc); }

// 0x803F7AC4: deleting destructor of a class with one base (registrar base at +0)
extern "C" void* fn_803F7AC4(char* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) fn_804012E8(self, 0); } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// NONMATCHING: 97.9% the original zeroes +4 with `lwz r0; subf r0,r0,r0` (x - x); a plain x - x folds to li 0, the volatile read keeps the load
// 0x803F7B2C: releases the owned pointer at +0 (through the delete hook), then operator delete when del > 0
extern "C" void* fn_803F7B2C(char* self, short del) {
    if (self) {
        void* p = *(void**)self;
        if (p) {
            unsigned long t = *(volatile unsigned long*)(self + 4);
            *(unsigned long*)(self + 4) = t - t;
            lbl_8054DA1C(p);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F7BA8: returns the word of lbl_80550FD0
extern "C" void* fn_803F7BA8() { return (void*)lbl_80550FD0; }

// 0x803F7BB0: QueryInterface: self when the id is one of the three class ids, else 0
extern "C" void* fn_803F7BB0(void* self, unsigned long id) {
    if (id == lbl_80550FD0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803F7BDC: same as fn_803F7BB0
extern "C" void* fn_803F7BDC(void* self, unsigned long id) {
    if (id == lbl_80550FD0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
