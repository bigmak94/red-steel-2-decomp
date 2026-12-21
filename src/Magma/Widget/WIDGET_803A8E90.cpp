// Magma widget class kit (packet D0616, speed mode = default "magma" profile, no extra header).
// Class id getters, QueryInterface chains, a constructor that allocates a 12-byte sub-object through the
// Magma new hook, and the attribute setter. Vtable lbl_80498CC8: first virtual at +0x08, slot = (off-8)/4.

extern unsigned long lbl_80550FA8, lbl_80550FB0, lbl_80550FC0;
extern unsigned char lbl_80550FB4;                 // flag source byte (bit 0 used)
extern void* lbl_80551450;                         // pointer global passed to fn_803A8FF4
extern void* lbl_8054EC58;                         // 8-byte global read by fn_803A8FF4
extern void* lbl_80498CC8[18];                     // vtable of the widget class (address used as vptr)
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma allocation hook (called through a pointer)

struct Widget;

extern "C" {
void* fn_803A9394(void* p);                        // constructor of the 12-byte sub-object, returns it
void* fn_80412914(void* p, void* id);              // class-id lookup on the global value, returns a pointer
void fn_803A8FF4(Widget* self, void* id);            // stores fn_80412914(lbl_8054EC58, id) in the widget
}

struct MgmVirt {                                   // dispatch object: slot 40 is used (0xa8 = 8 + 4*40)
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void* v40(void* a);
};

struct WFlags { unsigned char f7 : 1, f6 : 1, f5 : 1, rest : 5; };   // first field = MSB
struct WSub { unsigned long v0, v4, v8; };                        // 12-byte sub-object (v4, v8 used)
struct WSrc { char pad[8]; unsigned long v8; };                   // source object, field at +0x8

struct Widget {
    void* vptr;          // 0x00
    void* p4;            // 0x04 (set from fn_80412914)
    void* p8;            // 0x08
    void* pC;            // 0x0c
    unsigned long p10;   // 0x10
    WSub* p14;           // 0x14
    WFlags flags;        // 0x18
};

// 0x803A8E90: class id getter
extern "C" unsigned long fn_803A8E90() { return lbl_80550FC0; }

// 0x803A8E98: constructor (vptr, zeroed fields, sub-object from the hook, flags)
extern "C" Widget* fn_803A8E98(Widget* self) {
    self->vptr = lbl_80498CC8;
    self->p8 = 0;
    self->pC = 0;
    self->p10 = 0;
    void* sub = (*lbl_8054DA18)(12, 0);
    if (sub) sub = fn_803A9394(sub);
    self->p14 = (WSub*)sub;
    fn_803A8FF4(self, lbl_80551450);
    self->flags.f7 = lbl_80550FB4;
    self->flags.f6 = 0;
    self->flags.f5 = 0;
    return self;
}

// 0x803A8F34: forwarder, calls virtual slot 40 of the second argument with the first one
extern "C" void* fn_803A8F34(void* self, MgmVirt* other) { return other->v40(self); }

// 0x803A8F50: empty virtual
extern "C" void fn_803A8F50() {}

// 0x803A8F54: forwarder, same as fn_803A8F34
extern "C" void* fn_803A8F54(void* self, MgmVirt* other) { return other->v40(self); }

// 0x803A8F70: empty virtual
extern "C" void fn_803A8F70() {}

// 0x803A8F74: sets the two source pointers and copies one field of each into the sub-object
extern "C" void fn_803A8F74(Widget* self, WSrc* a, WSrc* b) {
    self->pC = a;
    self->p8 = b;
    if (self->p14) {
        unsigned long ta, tb;
        unsigned long* pa;
        if (a) { ta = a->v8; pa = &ta; }
        else { tb = 0; pa = &tb; }
        self->p14->v4 = *pa;
        unsigned long uc, ud;
        unsigned long* pb;
        if (b) { uc = b->v8; pb = &uc; }
        else { ud = 0; pb = &ud; }
        self->p14->v8 = *pb;
    }
}

// 0x803A8FF4: stores the result of a call on the global lbl_8054EC58 in the widget (second argument: class id)
extern "C" void fn_803A8FF4(Widget* self, void* id) { self->p4 = fn_80412914(lbl_8054EC58, id); }

// 0x803A9028: class id getter
extern "C" unsigned long fn_803A9028() { return lbl_80550FA8; }

// 0x803A9030: QueryInterface by class id (self or 0)
extern "C" void* fn_803A9030(void* self, unsigned long id) {
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803A9044: QueryInterface by class id (self or 0), same as fn_803A9030
extern "C" void* fn_803A9044(void* self, unsigned long id) {
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803A9058: class id getter
extern "C" unsigned long fn_803A9058() { return lbl_80550FB0; }

// 0x803A9060: QueryInterface by class id over three classes
extern "C" void* fn_803A9060(void* self, unsigned long id) {
    if (id == lbl_80550FB0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
