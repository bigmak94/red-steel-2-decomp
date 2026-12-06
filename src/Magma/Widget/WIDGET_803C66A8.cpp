// Magma widget TU (packet D0659, 0x803C66A8-0x803C7090). Speed mode = default "magma" profile (no extra header).
// Reference-counted object (12/20-byte): vtable at 0, refcount at +4, payload at +8. Factories store the new object
// into an output slot and bump its count. Setters copy a word/byte/bit of the source (or a default global) and
// reset the three shorts at +0x3a/+0x3c/+0x3e.

#define FLD(p, off, T) (*(T*)((char*)(p) + (off)))
struct WFlags { unsigned char f7 : 1, f6 : 1, f5 : 1, f4 : 1, f3 : 1, rest : 3; };   // first field = MSB (0x80)
struct Pair8 { unsigned long a, b; };
#define VFN(obj, off) (((void**)*(void**)(obj))[(off) / 4])   // vtable word at byte offset `off` (raw index)
// virtual slots: byte offset off = vtable index (off - 8) / 4 (v0 at vtable word 2)
struct IVX { virtual void v0(); virtual void* v1(unsigned long a); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void* v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(void* a, long b); virtual void v41(); virtual Pair8 v42(); virtual void v43(); };

extern "C" {
void fn_802A5A10(void* p);                         // operator delete
void* fn_80400B98(void* pool);                     // pool allocation
void fn_8039A714(void* a, void* b);                // sub-object init
void* fn_803EA060(void* a, void* b);               // lookup/alloc helper (two arguments)
void fn_803B30B0(void* dst, void* src);            // sub-object copy
void fn_803C5BD0(void* self, long a, long b);      // widget reset (shared tail)
}
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook (size, 0)
extern char lbl_80542000[];                        // static object (address only)
extern char lbl_80549184[];                        // default string (address)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_804970F4[], lbl_80497260[], lbl_80497294[], lbl_80497400[], lbl_80499020[];   // vtables
extern char lbl_8053F284[0x20], lbl_80540388[0x20], lbl_8053F348[0x20], lbl_8053F364[0x20], lbl_8053F428[0x20];   // allocator objects (flag byte at +8)
extern void* lbl_8054ECB0;                         // global object
extern unsigned long lbl_80551264, lbl_80551268, lbl_805511A8;   // word defaults
extern unsigned long lbl_80551280;                 // pointer slot (address taken)
extern unsigned char lbl_8055128C;                 // byte default

// ---- 0x803C66A8: scalar deleting destructor (no base): frees the object when del > 0
extern "C" void* fn_803C66A8(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// ---- 0x803C66EC / 0x803C66F8: address of a static object
extern "C" void* fn_803C66EC() { return lbl_80542000; }
extern "C" void* fn_803C66F8() { return lbl_80542000; }

// NONMATCHING: 94.5% the original keeps the new object in r3 for the stores and copies it to r31 after the join
// ---- 0x803C6704: allocates a 0x14-byte object, its sub-object at +8 is initialised from src (+0x2c or +0x18),
// stores it in *out and takes a reference
extern "C" void fn_803C6704(void** out, char* src) {
    void* p = (((unsigned char*)lbl_8053F284)[8]) ? fn_80400B98(lbl_8053F284) : lbl_8054DA18(0x14, 0);
    if (p) {
        void* q = FLD(src, 0x2c, void*);
        char* arg = q ? (char*)q + 0x10 : src + 0x18;
        FLD(p, 0, void*) = lbl_80497488;
        FLD(p, 4, unsigned long) = 0;
        FLD(p, 0, void*) = lbl_8049C9E0;
        FLD(p, 0, void*) = lbl_804970F4;
        fn_8039A714((char*)p + 8, arg);
    }
    *out = p;
    if (p) FLD(p, 4, unsigned long) = FLD(p, 4, unsigned long) + 1;
}

// NONMATCHING: 99.8% vtable load register (r5 instead of r12) before the sret call
// ---- 0x803C67E4: object from the value that src returns through its virtual slot 0xB0 (sret), then the
// lookup helper; 0xC-byte object with two vtable steps
extern "C" void fn_803C67E4(void** out, void* src) {
    Pair8 tmp;
    ((void (*)(Pair8*, void*))VFN(src, 0xb0))(&tmp, src);
    void* r31 = fn_803EA060(lbl_8054ECB0, &tmp);
    void* p;
    if (((unsigned char*)lbl_80540388)[8]) p = fn_80400B98(lbl_80540388);
    else p = lbl_8054DA18(0xc, 0);
    if (p) {
        FLD(p, 0, void*) = lbl_80497488;
        FLD(p, 4, unsigned long) = 0;
        FLD(p, 0, void*) = lbl_8049C9E0;
        FLD(p, 0, void*) = lbl_80499020;
        FLD(p, 8, void*) = r31;
    }
    *out = p;
    if (p) FLD(p, 4, unsigned long) = FLD(p, 4, unsigned long) + 1;
}

// ---- 0x803C68B8: 0xC-byte object, payload = word at src+0x24
extern "C" void fn_803C68B8(void** out, char* src) {
    void* p = (((unsigned char*)lbl_8053F348)[8]) ? fn_80400B98(lbl_8053F348) : lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned long v = FLD(src, 0x24, unsigned long);
        FLD(p, 0, void*) = lbl_80497488;
        FLD(p, 4, unsigned long) = 0;
        FLD(p, 0, void*) = lbl_8049C9E0;
        FLD(p, 0, void*) = lbl_80497260;
        FLD(p, 8, unsigned long) = v;
    }
    *out = p;
    if (p) FLD(p, 4, unsigned long) = FLD(p, 4, unsigned long) + 1;
}

// ---- 0x803C6970: 0xC-byte object, payload = word at src+0x28
extern "C" void fn_803C6970(void** out, char* src) {
    void* p = (((unsigned char*)lbl_8053F364)[8]) ? fn_80400B98(lbl_8053F364) : lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned long v = FLD(src, 0x28, unsigned long);
        FLD(p, 0, void*) = lbl_80497488;
        FLD(p, 4, unsigned long) = 0;
        FLD(p, 0, void*) = lbl_8049C9E0;
        FLD(p, 0, void*) = lbl_80497294;
        FLD(p, 8, unsigned long) = v;
    }
    *out = p;
    if (p) FLD(p, 4, unsigned long) = FLD(p, 4, unsigned long) + 1;
}

// ---- 0x803C6A28: 0xC-byte object, payload = bit 0x80 of src+0x38 (as a byte)
extern "C" void fn_803C6A28(void** out, char* src) {
    void* p;
    if (((unsigned char*)lbl_8053F428)[8]) p = fn_80400B98(lbl_8053F428);
    else p = lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned char v = ((WFlags*)(src + 0x38))->f7;
        FLD(p, 0, void*) = lbl_80497488;
        FLD(p, 4, unsigned long) = 0;
        FLD(p, 0, void*) = lbl_8049C9E0;
        FLD(p, 0, void*) = lbl_80497400;
        FLD(p, 8, unsigned char) = v;
    }
    *out = p;
    if (p) FLD(p, 4, unsigned long) = FLD(p, 4, unsigned long) + 1;
}

// ---- 0x803C6AE4: as fn_803C6A28, bit 0x40
extern "C" void fn_803C6AE4(void** out, char* src) {
    void* p;
    if (((unsigned char*)lbl_8053F428)[8]) p = fn_80400B98(lbl_8053F428);
    else p = lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned char v = ((WFlags*)(src + 0x38))->f6;
        FLD(p, 0, void*) = lbl_80497488;
        FLD(p, 4, unsigned long) = 0;
        FLD(p, 0, void*) = lbl_8049C9E0;
        FLD(p, 0, void*) = lbl_80497400;
        FLD(p, 8, unsigned char) = v;
    }
    *out = p;
    if (p) FLD(p, 4, unsigned long) = FLD(p, 4, unsigned long) + 1;
}

// ---- 0x803C6BA0: as fn_803C6A28, bit 0x20
extern "C" void fn_803C6BA0(void** out, char* src) {
    void* p;
    if (((unsigned char*)lbl_8053F428)[8]) p = fn_80400B98(lbl_8053F428);
    else p = lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned char v = ((WFlags*)(src + 0x38))->f5;
        FLD(p, 0, void*) = lbl_80497488;
        FLD(p, 4, unsigned long) = 0;
        FLD(p, 0, void*) = lbl_8049C9E0;
        FLD(p, 0, void*) = lbl_80497400;
        FLD(p, 8, unsigned char) = v;
    }
    *out = p;
    if (p) FLD(p, 4, unsigned long) = FLD(p, 4, unsigned long) + 1;
}

// ---- 0x803C6C5C: as fn_803C6A28, bit 0x10
extern "C" void fn_803C6C5C(void** out, char* src) {
    void* p;
    if (((unsigned char*)lbl_8053F428)[8]) p = fn_80400B98(lbl_8053F428);
    else p = lbl_8054DA18(0xc, 0);
    if (p) {
        unsigned char v = ((WFlags*)(src + 0x38))->f4;
        FLD(p, 0, void*) = lbl_80497488;
        FLD(p, 4, unsigned long) = 0;
        FLD(p, 0, void*) = lbl_8049C9E0;
        FLD(p, 0, void*) = lbl_80497400;
        FLD(p, 8, unsigned char) = v;
    }
    *out = p;
    if (p) FLD(p, 4, unsigned long) = FLD(p, 4, unsigned long) + 1;
}

// NONMATCHING: 96.6% the destination address is kept in r0 and copied to r3 (extra mr)
// ---- 0x803C6D18: init from the object returned by src's virtual slot 0x28 (sub-object copy), reset state
extern "C" void fn_803C6D18(char* self, char* src) {
    void* a = ((IVX*)src)->v8();
    void* arg = a;
    char* dst = self + 0x18;
    if (!arg) arg = (void*)lbl_80549184;
    fn_803B30B0(dst, arg);
    ((IVX*)self)->v43();
    FLD(self, 0x3a, short) = -1;
    FLD(self, 0x3c, short) = -1;
    FLD(self, 0x3e, short) = -1;
    fn_803C5BD0(self, 0, 1);
}

// ---- 0x803C6DA4: forwards a pair (word +8 of two objects) to the virtual slot 0xA8 of self
extern "C" void fn_803C6DA4(char* self, char* src) {
    void* a = ((IVX*)src)->v8();
    void* obj = *(void**)(!a ? (void*)&lbl_80551280 : a);
    void* r31;
    if (obj) r31 = ((IVX*)obj)->v1(lbl_805511A8);
    else r31 = 0;
    if (r31) {
        void* t = ((IVX*)r31)->v8();
        Pair8 tmp;
        unsigned long rb = FLD(r31, 8, unsigned long);
        tmp.a = FLD(t, 8, unsigned long);
        tmp.b = rb;
        ((IVX*)self)->v40(&tmp, 1);
    } else {
        Pair8 tmp;
        tmp.a = 0;
        tmp.b = 0;
        ((IVX*)self)->v40(&tmp, 1);
    }
}

// ---- 0x803C6E94: word at +0x24 from src's virtual slot 0x28 object (default lbl_80551264), reset state
extern "C" void fn_803C6E94(char* self, char* src) {
    void* p = ((IVX*)src)->v8();
    FLD(self, 0x24, unsigned long) = !p ? lbl_80551264 : FLD(p, 0, unsigned long);
    FLD(self, 0x3a, short) = -1;
    FLD(self, 0x3c, short) = -1;
    FLD(self, 0x3e, short) = -1;
}

// ---- 0x803C6EF8: word at +0x28 from src's virtual slot 0x28 object (default lbl_80551268)
extern "C" void fn_803C6EF8(char* self, char* src) {
    void* p = ((IVX*)src)->v8();
    FLD(self, 0x28, unsigned long) = !p ? lbl_80551268 : FLD(p, 0, unsigned long);
}

// ---- 0x803C6F4C: flag bit 0x80 of self+0x38 from src's slot-0x28 object (default lbl_8055128C), reset state
extern "C" void fn_803C6F4C(char* self, char* src) {
    void* p = ((IVX*)src)->v8();
    unsigned char v = !p ? lbl_8055128C : FLD(p, 0, unsigned char);
    ((WFlags*)(self + 0x38))->f7 = v;
    FLD(self, 0x3a, short) = -1;
    FLD(self, 0x3c, short) = -1;
    FLD(self, 0x3e, short) = -1;
}

// ---- 0x803C6FB8: flag bit 0x40 of self+0x38 (as fn_803C6F4C)
extern "C" void fn_803C6FB8(char* self, char* src) {
    void* p = ((IVX*)src)->v8();
    unsigned char v = !p ? lbl_8055128C : FLD(p, 0, unsigned char);
    ((WFlags*)(self + 0x38))->f6 = v;
    FLD(self, 0x3a, short) = -1;
    FLD(self, 0x3c, short) = -1;
    FLD(self, 0x3e, short) = -1;
}

// ---- 0x803C7024: flag bit 0x20 of self+0x38 (as fn_803C6F4C)
extern "C" void fn_803C7024(char* self, char* src) {
    void* p = ((IVX*)src)->v8();
    unsigned char v = !p ? lbl_8055128C : FLD(p, 0, unsigned char);
    ((WFlags*)(self + 0x38))->f5 = v;
    FLD(self, 0x3a, short) = -1;
    FLD(self, 0x3c, short) = -1;
    FLD(self, 0x3e, short) = -1;
}
