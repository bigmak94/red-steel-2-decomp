// Magma timing-strategy TU (packet D0769, speed mode = default "magma" profile, no extra header).
// Class kit of the timing class (class id lbl_80551460), its static initialiser fn_80412708 and its
// deleting destructor fn_804127B0. Virtual slot = (offset - 8) / 4.
struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassDesc lbl_8054C798;                    // static class descriptor of the timing class
extern char lbl_8049F698[];                       // class name string
extern char lbl_8049F558[], lbl_8049F684[];       // registrar vtables (per level)
extern char lbl_8054DAA8;                         // 8-byte static object (vptr + 0), address stored in the descriptor
extern char lbl_8054EFF8;                         // address stored in the descriptor (pC)
extern void* lbl_8054EFFC;                        // registrar object (vptr only), static
extern char lbl_8054C7B0[];                       // __register_global_object chain node
extern unsigned long lbl_80551460, lbl_80551468;  // class ids (QueryInterface / class id getter)
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
struct Timing {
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
    virtual void v15(unsigned char a, long b);
    virtual void v16(void* a, long b);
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
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69(void* a);
    virtual void v70(void* a);
};

extern "C" {
void fn_803C9874(void* self, unsigned long x, void* y, long z);
void fn_804012AC(void*);                          // registrar base constructor
void fn_80402030(void*);                          // per-level registration step
void fn_804012E8(void* self, long del);           // registrar base destructor
void fn_802A5A10(void* p);                        // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_804127B0(void* self, short del);
}

#define TM_W(p, off) (*(unsigned long*)((char*)(p) + (off)))
#define TM_B(p, off) (*(unsigned char*)((char*)(p) + (off)))
struct Rec { unsigned long w0; unsigned long w4; unsigned char b8; };

// 0x80412558: forwards to obj->v16(a4, 1) (tail call)
extern "C" void fn_80412558(void* a1, Timing* obj, void* a3, void* a4) { obj->v16(a4, 1); }

// 0x80412574: call obj->v15(src->b8, 0), fn_803C9874(obj, src->w0, a6, 0), copy src->w4 to obj, obj->v16(a5, 1), copy obj fields back
extern "C" void fn_80412574(void* a1, Rec* src, Timing* obj, void* a4, void* a5, void* a6) {
    obj->v15(src->b8, 0);
    fn_803C9874(obj, src->w0, a6, 0);
    TM_W(obj, 0x48) = src->w4;
    obj->v16(a5, 1);
    src->w0 = TM_W(obj, 0x44);
    src->w4 = TM_W(obj, 0x48);
    src->b8 = TM_B(obj, 0x4c);
}

// 0x8041262C: obj->v69(a)  (arguments swapped)
extern "C" void fn_8041262C(void* a, Timing* obj) { obj->v69(a); }

// 0x80412648: obj->v70(a)  (arguments swapped)
extern "C" void fn_80412648(void* a, Timing* obj) { obj->v70(a); }

// 0x80412664: empty
extern "C" void fn_80412664() {}

// 0x80412668: scalar deleting destructor without a base call (delete hook through a pointer)
extern "C" void* fn_80412668(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x804126B8: class id getter
extern "C" unsigned long fn_804126B8() { return lbl_80551460; }

// 0x804126C0 / 0x804126E0: QueryInterface by class id (this or 0)
extern "C" void* fn_804126C0(void* self, unsigned long id) {
    if (id == lbl_80551460) return self;
    if (id == lbl_80551468) return self;
    return 0;
}
extern "C" void* fn_804126E0(void* self, unsigned long id) {
    if (id == lbl_80551460) return self;
    if (id == lbl_80551468) return self;
    return 0;
}

// 0x80412700: returns 1
extern "C" unsigned long fn_80412700() { return 1; }

// 0x80412708: static initialiser of the timing TU (class descriptor + two-level registrar object)
extern "C" void fn_80412708() {
    ClassDesc* d = &lbl_8054C798;
    d->name = lbl_8049F698;
    d->idptr = &lbl_8054DAA8;
    d->p8 = 0;
    d->pC = &lbl_8054EFF8;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EFFC);
    lbl_8054EFFC = lbl_8049F558; fn_80402030(&lbl_8054EFFC);
    lbl_8054EFFC = lbl_8049F684; fn_80402030(&lbl_8054EFFC);
    __register_global_object(&lbl_8054EFFC, (void*)fn_804127B0, lbl_8054C7B0);
}

// 0x804127B0: destructor of the registrar object (two levels: null checks + base dtor), then delete when del > 0
extern "C" void* fn_804127B0(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x80412810 / 0x8041281C: address of the static class descriptor
extern "C" ClassDesc* fn_80412810() { return &lbl_8054C798; }
extern "C" ClassDesc* fn_8041281C() { return &lbl_8054C798; }
