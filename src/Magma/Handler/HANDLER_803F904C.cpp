// Magma "Handler" TU, packet D0727 (speed mode = default "magma" profile, no include).
// 0x803F904C-0x803F9260: accessors and empty stubs, a virtual forwarder (slot 0xbc), then the static initialiser
// of the TU (a 0x15-byte descriptor at lbl_805494B8 and a five-level registrar object lbl_8054EEFC) and its
// registrar destructor (five nested null checks around one base-class destructor call).

extern void* lbl_805512A0;                        // 8-byte global (sda21): returned by fn_803F904C

struct Desc {                                     // static descriptor at lbl_805494B8 (0x15 bytes)
    void* f0; void* f4; void* f8; void* fC;
    unsigned char b10, b11, b12, b13, b14;
};
extern Desc lbl_805494B8;

// virtual slot k is at byte offset 8 + 4k of the vtable: slot 45 (0xbc) is used by fn_803F90BC and fn_803F90D8
struct VCall {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(void* a);
};

extern char lbl_8049DEC0[], lbl_8049DD68[], lbl_8049DD80[], lbl_8049DEA8[], lbl_80498DE8[], lbl_80497EA0[];
extern char lbl_805494D0[];                       // __register_global_object chain node
extern char lbl_8054D9F0, lbl_8054EEF8;           // small data: addresses only (name / sub-object)
extern void* lbl_8054EEFC;                        // registrar object (vptr only), small data

extern "C" {
void fn_804012AC(void* self, Desc* d);            // registrar base constructor (takes the descriptor)
void fn_80402030(void* self);                     // per-level registration step
void fn_804012E8(void* self, long del);           // registrar base destructor
void fn_802A5A10(void* p);                        // operator delete
void* __register_global_object(void* obj, void* dtor, void* chain);
void* fn_803F91DC(void* self, short del);         // registrar destructor (defined below)
}

// 0x803F904C: returns the value of lbl_805512A0
extern "C" void* fn_803F904C() { return lbl_805512A0; }

// 0x803F9054 .. 0x803F90B4: return 0 (thirteen one-line accessors)
extern "C" void* fn_803F9054() { return 0; }
extern "C" void* fn_803F905C() { return 0; }
extern "C" void* fn_803F9064() { return 0; }
extern "C" void* fn_803F906C() { return 0; }
extern "C" void* fn_803F9074() { return 0; }
extern "C" void* fn_803F907C() { return 0; }
extern "C" void* fn_803F9084() { return 0; }
extern "C" void* fn_803F908C() { return 0; }
extern "C" void* fn_803F9094() { return 0; }
extern "C" void* fn_803F909C() { return 0; }
extern "C" void* fn_803F90A4() { return 0; }
extern "C" void* fn_803F90AC() { return 0; }
extern "C" void* fn_803F90B4() { return 0; }

// 0x803F90BC: forwards to the virtual function 45 of the second argument, the first argument is the parameter
extern "C" void fn_803F90BC(void* a, VCall* obj) { obj->v45(a); }

// 0x803F90D8: the same forwarder (the second copy in the TU)
extern "C" void fn_803F90D8(void* a, VCall* obj) { obj->v45(a); }

// 0x803F90F4: empty function
extern "C" void fn_803F90F4() {}

// 0x803F90F8: static initialiser of the TU (descriptor + registrar object + registration of its destructor)
extern "C" void fn_803F90F8() {
    Desc* d = &lbl_805494B8;
    d->f0 = lbl_8049DEC0;
    d->f4 = &lbl_8054D9F0;
    d->f8 = 0;
    d->fC = &lbl_8054EEF8;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EEFC, d);
    lbl_8054EEFC = lbl_80497EA0; fn_80402030(&lbl_8054EEFC);
    lbl_8054EEFC = lbl_80498DE8; fn_80402030(&lbl_8054EEFC);
    lbl_8054EEFC = lbl_8049DD80; fn_80402030(&lbl_8054EEFC);
    lbl_8054EEFC = lbl_8049DD68; fn_80402030(&lbl_8054EEFC);
    lbl_8054EEFC = lbl_8049DEA8; fn_80402030(&lbl_8054EEFC);
    __register_global_object(&lbl_8054EEFC, (void*)fn_803F91DC, lbl_805494D0);
}

// 0x803F91DC: destructor of the registrar object (five levels collapse to null checks + base dtor)
extern "C" void* fn_803F91DC(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    if (self) fn_804012E8(self, 0);
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F9248 / 0x803F9254: address of the static descriptor
extern "C" Desc* fn_803F9248() { return &lbl_805494B8; }
extern "C" Desc* fn_803F9254() { return &lbl_805494B8; }
