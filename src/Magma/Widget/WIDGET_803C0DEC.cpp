// Magma widget packet D0653 (0x803C0DEC-0x803C1B08, speed mode = default "magma" profile).
// Two shapes: (a) factories that allocate a 12-byte refcounted object (vtable x3, refcount, one field) and
// hand it out through *out with an AddRef; (b) property readers/setters that query a property object through
// virtual slot 0x28 and fall back to a Magma default when it is null.

#define AT(T, p, off) (*(T*)((char*)(p) + (off)))
// virtual call through a class with 9 virtual functions: slot 0x8 = v0, slot 0x28 = v8 (2 vtable header words)
struct VObj {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3(); virtual void* v4();
    virtual void* v5(); virtual void* v6(); virtual void* v7(); virtual void* v8();
};
#define VCALL(obj, off) (((VObj*)(obj))->v8())   /* only the 0x28 slot is used by the readers below */
#define VCALL8(obj) (((VObj*)(obj))->v0())

struct Gate { char pad[8]; unsigned char on; char rest[3]; };   // lazy-allocation switch (lbz at +8)

extern Gate lbl_8053F2A0, lbl_8053F3B8, lbl_80540388;
extern "C" {
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497128[], lbl_80499020[], lbl_80497330[];
extern void* (*lbl_8054DA18)(unsigned long size, long flags);   // allocator hook
extern void* lbl_80551260;                                      // default words
extern void* lbl_80551258;
extern void* lbl_80551290;
extern void* lbl_80551280;
extern void* lbl_80551284;
extern unsigned char lbl_8055128C;                              // default byte
extern float lbl_8054EEAC;                                      // default float
struct F8 { int a; float b; };
extern F8 lbl_805510A0;                                         // float at +4 is used
}

extern "C" {
void* fn_80400B98(void* pool);                       // alternative allocator (gate on)
void fn_803BCB04(void* self, void* a, void* b);
void fn_803BCE34(void* self, float v);
void fn_803A8F74(void* self, void* a, void* b);
void fn_803A8FF4(void* self, void* a);
}

// 0x803C0DEC: refcounted object, float field computed from src+0xD8
extern "C" void fn_803C0DEC(void** out, void* src) {
    void* obj;
    if (lbl_8053F2A0.on) obj = fn_80400B98(&lbl_8053F2A0);
    else obj = lbl_8054DA18(0xc, 0);
    if (obj) {
        float f = (float)(int)(lbl_805510A0.b + AT(float, src, 0xd8));
        AT(void*, obj, 0) = lbl_80497488;
        AT(long, obj, 4) = 0;
        AT(void*, obj, 0) = lbl_8049C9E0;
        AT(void*, obj, 0) = lbl_80497128;
        AT(float, obj, 8) = f;
    }
    *out = obj;
    if (obj) AT(long, obj, 4) = AT(long, obj, 4) + 1;
}

// 0x803C0ED8: refcounted object, field 8 = src+0x5C
extern "C" void fn_803C0ED8(void** out, void* src) {
    void* obj;
    if (lbl_80540388.on) obj = fn_80400B98(&lbl_80540388);
    else obj = lbl_8054DA18(0xc, 0);
    if (obj) {
        void* p8 = AT(void*, src, 0x5c);
        AT(void*, obj, 0) = lbl_80497488;
        AT(long, obj, 4) = 0;
        AT(void*, obj, 0) = lbl_8049C9E0;
        AT(void*, obj, 0) = lbl_80499020;
        AT(void*, obj, 8) = p8;
    }
    *out = obj;
    if (obj) AT(long, obj, 4) = AT(long, obj, 4) + 1;
}

// 0x803C0F90: refcounted object, field 8 = virtual slot 0 of src+0x58
extern "C" void fn_803C0F90(void** out, void* src) {
    void* obj;
    if (lbl_8053F3B8.on) obj = fn_80400B98(&lbl_8053F3B8);
    else obj = lbl_8054DA18(0xc, 0);
    if (obj) {
        void* sub = AT(void*, src, 0x58);
        void* p8 = VCALL8(sub);
        AT(void*, obj, 0) = lbl_80497488;
        AT(long, obj, 4) = 0;
        AT(void*, obj, 0) = lbl_8049C9E0;
        AT(void*, obj, 0) = lbl_80497330;
        AT(void*, obj, 8) = p8;
    }
    *out = obj;
    if (obj) AT(long, obj, 4) = AT(long, obj, 4) + 1;
}

// 0x803C1068: refcounted object, field 8 = src+0x78
extern "C" void fn_803C1068(void** out, void* src) {
    void* obj;
    if (lbl_80540388.on) obj = fn_80400B98(&lbl_80540388);
    else obj = lbl_8054DA18(0xc, 0);
    if (obj) {
        void* p8 = AT(void*, src, 0x78);
        AT(void*, obj, 0) = lbl_80497488;
        AT(long, obj, 4) = 0;
        AT(void*, obj, 0) = lbl_8049C9E0;
        AT(void*, obj, 0) = lbl_80499020;
        AT(void*, obj, 8) = p8;
    }
    *out = obj;
    if (obj) AT(long, obj, 4) = AT(long, obj, 4) + 1;
}

// 0x803C1120: refcounted object, field 8 = virtual slot 0 of src+0x74
extern "C" void fn_803C1120(void** out, void* src) {
    void* obj;
    if (lbl_8053F3B8.on) obj = fn_80400B98(&lbl_8053F3B8);
    else obj = lbl_8054DA18(0xc, 0);
    if (obj) {
        void* sub = AT(void*, src, 0x74);
        void* p8 = VCALL8(sub);
        AT(void*, obj, 0) = lbl_80497488;
        AT(long, obj, 4) = 0;
        AT(void*, obj, 0) = lbl_8049C9E0;
        AT(void*, obj, 0) = lbl_80497330;
        AT(void*, obj, 8) = p8;
    }
    *out = obj;
    if (obj) AT(long, obj, 4) = AT(long, obj, 4) + 1;
}

// 0x803C11F8: refcounted object, field 8 = src+0x94
extern "C" void fn_803C11F8(void** out, void* src) {
    void* obj;
    if (lbl_80540388.on) obj = fn_80400B98(&lbl_80540388);
    else obj = lbl_8054DA18(0xc, 0);
    if (obj) {
        void* p8 = AT(void*, src, 0x94);
        AT(void*, obj, 0) = lbl_80497488;
        AT(long, obj, 4) = 0;
        AT(void*, obj, 0) = lbl_8049C9E0;
        AT(void*, obj, 0) = lbl_80499020;
        AT(void*, obj, 8) = p8;
    }
    *out = obj;
    if (obj) AT(long, obj, 4) = AT(long, obj, 4) + 1;
}

// 0x803C12B0: refcounted object, field 8 = virtual slot 0 of src+0x90
extern "C" void fn_803C12B0(void** out, void* src) {
    void* obj;
    if (lbl_8053F3B8.on) obj = fn_80400B98(&lbl_8053F3B8);
    else obj = lbl_8054DA18(0xc, 0);
    if (obj) {
        void* sub = AT(void*, src, 0x90);
        void* p8 = VCALL8(sub);
        AT(void*, obj, 0) = lbl_80497488;
        AT(long, obj, 4) = 0;
        AT(void*, obj, 0) = lbl_8049C9E0;
        AT(void*, obj, 0) = lbl_80497330;
        AT(void*, obj, 8) = p8;
    }
    *out = obj;
    if (obj) AT(long, obj, 4) = AT(long, obj, 4) + 1;
}

// 0x803C1388: refcounted object, field 8 = src+0xB0
extern "C" void fn_803C1388(void** out, void* src) {
    void* obj;
    if (lbl_80540388.on) obj = fn_80400B98(&lbl_80540388);
    else obj = lbl_8054DA18(0xc, 0);
    if (obj) {
        void* p8 = AT(void*, src, 0xb0);
        AT(void*, obj, 0) = lbl_80497488;
        AT(long, obj, 4) = 0;
        AT(void*, obj, 0) = lbl_8049C9E0;
        AT(void*, obj, 0) = lbl_80499020;
        AT(void*, obj, 8) = p8;
    }
    *out = obj;
    if (obj) AT(long, obj, 4) = AT(long, obj, 4) + 1;
}

// 0x803C1440: refcounted object, field 8 = virtual slot 0 of src+0xAC
extern "C" void fn_803C1440(void** out, void* src) {
    void* obj;
    if (lbl_8053F3B8.on) obj = fn_80400B98(&lbl_8053F3B8);
    else obj = lbl_8054DA18(0xc, 0);
    if (obj) {
        void* sub = AT(void*, src, 0xac);
        void* p8 = VCALL8(sub);
        AT(void*, obj, 0) = lbl_80497488;
        AT(long, obj, 4) = 0;
        AT(void*, obj, 0) = lbl_8049C9E0;
        AT(void*, obj, 0) = lbl_80497330;
        AT(void*, obj, 8) = p8;
    }
    *out = obj;
    if (obj) AT(long, obj, 4) = AT(long, obj, 4) + 1;
}

// 0x803C1518: self+0x10C = prop->slot28() ? *(word*)that : default
extern "C" void fn_803C1518(void* self, void* prop) {
    void* v = VCALL(prop, 0x28);
    AT(void*, self, 0x10c) = (v == 0) ? lbl_80551260 : *(void**)v;
}

// 0x803C156C: self+0x18 = prop->slot28() ? *(word*)that : default
extern "C" void fn_803C156C(void* self, void* prop) {
    void* v = VCALL(prop, 0x28);
    AT(void*, self, 0x18) = (v == 0) ? lbl_80551258 : *(void**)v;
}

// 0x803C15C0: self+0x20 = prop->slot28() ? *(word*)that : default
extern "C" void fn_803C15C0(void* self, void* prop) {
    void* v = VCALL(prop, 0x28);
    AT(void*, self, 0x20) = (v == 0) ? lbl_80551290 : *(void**)v;
}

// 0x803C1614: fn_803BCB04(self, prop->slot28() value, self+0xD4)
extern "C" void fn_803C1614(void* self, void* prop) {
    void* r31 = AT(void*, self, 0xd4);
    void* v = VCALL(prop, 0x28);
    void* t;
    t = (v == 0) ? lbl_80551290 : *(void**)v;
    fn_803BCB04(self, t, r31);
}

// 0x803C1680: fn_803BCB04(self, self+0xD0, prop->slot28() value)
extern "C" void fn_803C1680(void* self, void* prop) {
    void* v = VCALL(prop, 0x28);
    fn_803BCB04(self, AT(void*, self, 0xd0), (v == 0) ? lbl_80551290 : *(void**)v);
}

// 0x803C16E0: top bit of self+0x1C = low bit of prop->slot28() byte (bitfield store = rlwimi)
struct Flag1C { unsigned char top:1; unsigned char rest:7; };
extern "C" void fn_803C16E0(void* self, void* prop) {
    void* v = VCALL(prop, 0x28);
    unsigned char b = (v == 0) ? lbl_8055128C : *(unsigned char*)v;
    AT(Flag1C, self, 0x1c).top = b;
}

// 0x803C173C: fn_803BCE34(self, prop->slot28() float)
extern "C" void fn_803C173C(void* self, void* prop) {
    void* v = VCALL(prop, 0x28);
    float f;
    f = (v == 0) ? lbl_8054EEAC : *(float*)v;
    fn_803BCE34(self, f);
}

// 0x803C1794: obj = prop->slot28() value; fn_803A8F74(self+0x54, obj->slot28(), obj) or (self+0x54, 0, 0)
extern "C" void fn_803C1794(void* self, void* prop) {
    void* v = VCALL(prop, 0x28);
    void* obj;
    obj = (v == 0) ? lbl_80551280 : *(void**)v;
    if (obj) {
        void* x = VCALL(obj, 0x28);
        fn_803A8F74((char*)self + 0x54, x, obj);
    } else {
        fn_803A8F74((char*)self + 0x54, 0, 0);
    }
}

// 0x803C182C: fn_803A8FF4(self+0x54, prop->slot28() value)
extern "C" void fn_803C182C(void* self, void* prop) {
    void* v = VCALL(prop, 0x28);
    void* t;
    t = (v == 0) ? lbl_80551284 : *(void**)v;
    fn_803A8FF4((char*)self + 0x54, t);
}

// 0x803C1888: as 0x803C1794 with self+0x70
extern "C" void fn_803C1888(void* self, void* prop) {
    void* v = VCALL(prop, 0x28);
    void* obj;
    obj = (v == 0) ? lbl_80551280 : *(void**)v;
    if (obj) {
        void* x = VCALL(obj, 0x28);
        fn_803A8F74((char*)self + 0x70, x, obj);
    } else {
        fn_803A8F74((char*)self + 0x70, 0, 0);
    }
}

// 0x803C1920: fn_803A8FF4(self+0x70, prop->slot28() value)
extern "C" void fn_803C1920(void* self, void* prop) {
    void* v = VCALL(prop, 0x28);
    void* t;
    t = (v == 0) ? lbl_80551284 : *(void**)v;
    fn_803A8FF4((char*)self + 0x70, t);
}

// 0x803C197C: as 0x803C1794 with self+0x8C
extern "C" void fn_803C197C(void* self, void* prop) {
    void* v = VCALL(prop, 0x28);
    void* obj;
    obj = (v == 0) ? lbl_80551280 : *(void**)v;
    if (obj) {
        void* x = VCALL(obj, 0x28);
        fn_803A8F74((char*)self + 0x8c, x, obj);
    } else {
        fn_803A8F74((char*)self + 0x8c, 0, 0);
    }
}

// 0x803C1A14: fn_803A8FF4(self+0x8C, prop->slot28() value)
extern "C" void fn_803C1A14(void* self, void* prop) {
    void* v = VCALL(prop, 0x28);
    void* t;
    t = (v == 0) ? lbl_80551284 : *(void**)v;
    fn_803A8FF4((char*)self + 0x8c, t);
}

// 0x803C1A70: as 0x803C1794 with self+0xA8
extern "C" void fn_803C1A70(void* self, void* prop) {
    void* v = VCALL(prop, 0x28);
    void* obj;
    obj = (v == 0) ? lbl_80551280 : *(void**)v;
    if (obj) {
        void* x = VCALL(obj, 0x28);
        fn_803A8F74((char*)self + 0xa8, x, obj);
    } else {
        fn_803A8F74((char*)self + 0xa8, 0, 0);
    }
}
