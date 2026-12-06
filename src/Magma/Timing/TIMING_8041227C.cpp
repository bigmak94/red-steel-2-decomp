// Magma "MGM:Timing" class kit (packet D0768): TimingStrategy virtual thunks, a copy-in/copy-out
// constructor wrapper, QueryInterface-style casts, class-id getters, the deleting destructor, the
// SyncTimingStrategy class descriptor getters and the static initialiser (registrar object with two
// vtable levels). Magma speed mode = the default "magma" profile (no extra header).

// Virtual slot = (byte offset - 8) / 4. Only slots 15, 72, 73 are used here (0x44, 0x128, 0x12c).
struct TimingStrategy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(unsigned long a, long b);          // slot 0x44
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71();
    virtual void v72(void* a);                           // slot 0x128
    virtual void v73(void* a);                           // slot 0x12c
};

// Out-parameter of fn_804122C0: 12 bytes (word, word, byte)
struct TimingState { unsigned long w0; unsigned long w4; unsigned char b8; };

struct ClassDesc {                                       // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

extern "C" {
void fn_803C9874(void* self, long a, long b, long c);   // base-class init (this + 3 arguments)
void fn_804012AC(void*);                                 // registrar base constructor
void fn_80402030(void*);                                 // per-level registration step
void fn_804012E8(void* self, long del);                  // registrar base destructor
void fn_802A5A10(void* p);                               // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
}
extern void (*lbl_8054DA1C)(void*);                      // operator delete hook of Magma
extern char lbl_8049F638[], lbl_8049F558[], lbl_8049F624[];   // class name string, registrar vtables
extern char lbl_8054DAA0;                                // class id block (address only)
extern char lbl_8054EFF0;                                // address stored into the descriptor
extern char lbl_8054C788[16];                            // __register_global_object chain node
extern ClassDesc lbl_8054C770;                           // static class descriptor of SyncTimingStrategy
extern void* lbl_8054EFF4;                               // registrar object (vptr only), static
extern unsigned long lbl_80551458[2], lbl_80551468[2];   // class ids (first word compared/returned)

// 0x8041227C: tail call self->v15(a, 0)
extern "C" void fn_8041227C(void*, void* self, long a) {
    ((TimingStrategy*)self)->v15(a, 0);
}

// 0x80412298: tail call fn_803C9874(self, a, b, c)
extern "C" void fn_80412298(void*, void* self, long a, long b, long c) {
    fn_803C9874(self, a, b, c);
}

// 0x804122AC: tail call fn_803C9874(self, a, c, 0)
extern "C" void fn_804122AC(void*, void* self, long a, void*, long c, void*) {
    fn_803C9874(self, a, c, 0);
}

// 0x804122C0: copy the state in, base init, copy the state back out
extern "C" void fn_804122C0(void* p0, TimingState* out, void* self, long a, void* p4, long c) {
    ((TimingStrategy*)self)->v15(out->b8, 0);
    *(unsigned long*)((char*)self + 0x48) = out->w4;
    fn_803C9874(self, a, c, 0);
    out->w0 = *(unsigned long*)((char*)self + 0x44);
    out->w4 = *(unsigned long*)((char*)self + 0x48);
    out->b8 = *(unsigned char*)((char*)self + 0x4c);
}

// 0x8041235C: tail call self->v72(p0)
extern "C" void fn_8041235C(void* p0, void* self) {
    ((TimingStrategy*)self)->v72(p0);
}

// 0x80412378: tail call self->v73(p0)
extern "C" void fn_80412378(void* p0, void* self) {
    ((TimingStrategy*)self)->v73(p0);
}

// 0x80412394: empty function
extern "C" void fn_80412394() {
}

// 0x80412398: scalar deleting destructor (no base destructor), delete hook through a pointer
extern "C" void* fn_80412398(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x804123E8: class id getter
extern "C" unsigned long fn_804123E8() {
    return lbl_80551458[0];
}

// 0x804123F0 / 0x80412410: QueryInterface by class id (this or 0)
extern "C" void* fn_804123F0(void* self, unsigned long id) {
    if (id == lbl_80551458[0]) return self;
    if (id == lbl_80551468[0]) return self;
    return 0;
}
extern "C" void* fn_80412410(void* self, unsigned long id) {
    if (id == lbl_80551458[0]) return self;
    if (id == lbl_80551468[0]) return self;
    return 0;
}

// 0x80412430: returns 0
extern "C" void* fn_80412430() {
    return 0;
}

extern "C" void* fn_804124E0(void* self, short del);

// 0x80412438: static initialiser (SyncTimingStrategy class descriptor + registrar object)
extern "C" void fn_80412438() {
    ClassDesc* d = &lbl_8054C770;
    d->name = lbl_8049F638;
    d->idptr = &lbl_8054DAA0;
    d->p8 = 0;
    d->pC = &lbl_8054EFF0;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EFF4);
    lbl_8054EFF4 = lbl_8049F558; fn_80402030(&lbl_8054EFF4);
    lbl_8054EFF4 = lbl_8049F624; fn_80402030(&lbl_8054EFF4);
    __register_global_object(&lbl_8054EFF4, (void*)fn_804124E0, lbl_8054C788);
}

// 0x804124E0: deleting destructor of the registrar object (two inlined levels)
extern "C" void* fn_804124E0(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x80412540 / 0x8041254C: address of the static class descriptor
extern "C" void* fn_80412540() { return &lbl_8054C770; }
extern "C" void* fn_8041254C() { return &lbl_8054C770; }
