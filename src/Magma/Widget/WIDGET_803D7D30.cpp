// Magma widget functions 0x803D7D30-0x803D81F4 (packet D0686, speed mode = default "magma" profile).

extern unsigned long lbl_80551190;                 // global word, returned by fn_803D7D30
extern char lbl_8049B448[];                        // vtable of the widget class (fn_803D7D38)
extern char lbl_80543D68[];                        // static object (fn_803D7FB0 / fn_803D7FBC return its address)
extern unsigned char lbl_8053F428[];               // static object with a byte flag at +8 (fn_803D7FC8)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497400[];   // vtables of the ref-counted object
extern char lbl_80543CF8[];                        // static object (fn_803D80E8)
extern unsigned char lbl_8055128C;                 // default byte value (fn_803D8080)
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook, called through a pointer
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook, called through a pointer

struct MGW_WidgetSlots {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void* value(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual long enabled(); virtual void slot18(); virtual void slot19();
    virtual long slot20(unsigned char*); virtual void slot21(); virtual void slot22(); virtual long slot23(unsigned char*);
    virtual void slot24(); virtual void slot25(); virtual long slot26(unsigned char*); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void* slot38(void*); virtual void slot39();
    virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
    virtual void setFlag(unsigned long);
};

struct MGW_W {                                     // widget base: vptr, child at +0x14, state byte at +0x41
    void* vt;
    char p04[0x10];
    void* p14;
    char p18[0x29];
    unsigned char b41;
};

struct MGW_Ref {                                   // ref-counted object made by fn_803D7FC8
    void* vt;
    long count;
    unsigned char b8;
};

extern "C" {
void fn_803D9E40(void* self);
long fn_803DA024(void* self);
long fn_803DAA34(void* self);
void fn_802A5A10(void* p);
void fn_804012E8(void* self, long n);
void fn_803D9ECC(void* self, long n);
long fn_80400FC8(void* a, void* b);
void fn_80400E64(void* a, void* b);
void* fn_80400B98(void* a);
}

static inline void** VT(void* o) { return *(void***)o; }

// 0x803D7D30: returns the global word
extern "C" unsigned long fn_803D7D30() { return lbl_80551190; }

// 0x803D7D38: constructor of the widget class (base ctor, vptr, state byte = 0)
extern "C" void* fn_803D7D38(void* self) {
    fn_803D9E40(self);
    *(void**)self = lbl_8049B448;
    ((MGW_W*)self)->b41 = 0;
    return self;
}

// 0x803D7D7C: tail call of virtual slot 0xa0 on arg2 with (arg2, arg1)
extern "C" void* fn_803D7D7C(void* a, void* b) {
    return ((MGW_WidgetSlots*)b)->slot38(a);
}

// 0x803D7D98: empty function
extern "C" void fn_803D7D98() {}

// 0x803D7D9C: same tail call as fn_803D7D7C (second copy in the binary)
extern "C" void* fn_803D7D9C(void* a, void* b) {
    return ((MGW_WidgetSlots*)b)->slot38(a);
}

// 0x803D7DB8: state machine query over vtable slots 0x4c, 0x58, 0x70, 0x64; returns a code
extern "C" long fn_803D7DB8(void* self) {
    struct Flag4 { unsigned char b; char pad[3]; };
    Flag4 f14, f10, fc, f8;
    if (((MGW_W*)self)->b41 != 0) {
        if (((MGW_WidgetSlots*)self)->enabled() == 0) return 8;
        f14.b = 0xff;
        if (((MGW_WidgetSlots*)self)->slot20(&f14.b) != 0) return 7;
        f10.b = 0xff;
        if (((MGW_WidgetSlots*)self)->slot26(&f10.b) != 0) {
            fc.b = 0xff;
            long r = ((MGW_WidgetSlots*)self)->slot23(&fc.b);
            return ((unsigned long)(-r | r) >> 31) + 0xa;
        }
        f8.b = 0xff;
        long r = ((MGW_WidgetSlots*)self)->slot23(&f8.b);
        return r != 0 ? 9 : 6;
    }
    return fn_803DA024(self);
}

// 0x803D7ECC: set the state byte; if it changed, forward to the child (slot 0x9c)
// NONMATCHING: 90.4% store of the state byte gets a clrlwi; the child call uses r5 for the vtable; logic verified
extern "C" void* fn_803D7ECC(MGW_W* self, unsigned long v) {
    if (self->b41 == v) return self;
    self->b41 = v;
    return ((void*(*)(void*, void*))VT(self->p14)[0x9c / 4])(self->p14, self);
}

// 0x803D7EFC: if slot 0x4c says yes, slot 0xb8 with (state == 0) then fn_803DAA34
extern "C" long fn_803D7EFC(MGW_W* self) {
    long r;
    if (((MGW_WidgetSlots*)self)->enabled() != 0) {
        ((MGW_WidgetSlots*)self)->setFlag(self->b41 == 0);
        r = fn_803DAA34(self);
    } else {
        r = 0;
    }
    return r;
}

// 0x803D7F6C: delete helper: frees self when del > 0
extern "C" void* fn_803D7F6C(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803D7FB0 / 0x803D7FBC: address of the static object
extern "C" void* fn_803D7FB0() { return lbl_80543D68; }
extern "C" void* fn_803D7FBC() { return lbl_80543D68; }

// 0x803D7FC8: create (or reuse) the ref-counted object and store it in *out, count + 1
extern "C" void fn_803D7FC8(MGW_Ref** out, MGW_W* arg) {
    MGW_Ref* obj;
    if (lbl_8053F428[8] != 0) {
        obj = (MGW_Ref*)fn_80400B98(lbl_8053F428);
    } else {
        obj = (MGW_Ref*)lbl_8054DA18(0xc, 0);
    }
    if (obj) {
        unsigned char b = arg->b41;
        obj->vt = lbl_80497488;
        obj->count = 0;
        obj->vt = lbl_8049C9E0;
        obj->vt = lbl_80497400;
        obj->b8 = b;
    }
    *out = obj;
    if (obj) obj->count = obj->count + 1;
}

// 0x803D8080: forward the byte of a sub-object (or the default) to slot 0xb8
extern "C" void fn_803D8080(void* self, void* arg) {
    void* p = ((MGW_WidgetSlots*)arg)->value();
    unsigned char v = (p == 0) ? lbl_8055128C : *(unsigned char*)p;
    ((MGW_WidgetSlots*)self)->setFlag(v);
}

// 0x803D80E8: delete with the static object's hook (fn_80400FC8 / fn_80400E64 / lbl_8054DA1C)
extern "C" void* fn_803D80E8(void* self, short del) {
    if (self) {
        fn_803D9ECC(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80543CF8, self)) fn_80400E64(lbl_80543CF8, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803D817C: delete helper on a non-null self
// (the seven nested re-tests of self reproduce the original's seven dead beq instructions)
extern "C" void* fn_803D817C(void* self, short del) {
    if (self) {
        if (self) if (self) if (self) if (self) if (self) if (self) if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}
