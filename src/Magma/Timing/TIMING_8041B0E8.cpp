// Magma "MGM:Timing" packet D0786 (0x8041B0E8-0x8041B5C8). Speed mode = default "magma" profile, no extra header.
// Bit-field accessors of the timing object (word at 0x10: signed top byte; byte at 0x11: flags, MSB first; word at
// 0x14), a deleting destructor without a base call, a constant-address getter pair, and three reference-counted
// handle factories (pool or operator new hook, 12-byte object: vptr, refcount, one field at 0x8).

extern "C" {
void fn_802A5A10(void* p);                          // operator delete
void* fn_80400B98(void* pool);                      // pool allocator: new
}

extern char lbl_8054CBA0[];                         // static object (address only)
extern char lbl_80540388[], lbl_8053F2D8[], lbl_8053F428[];   // pool allocator objects (flag byte at +8)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80499020[], lbl_80497190[], lbl_80497400[];   // vtables
extern void* (*lbl_8054DA18)(unsigned long, long);  // Magma operator new hook (size, flags)

struct TopByte { signed long top : 8; unsigned long rest : 24; };     // word at 0x10, top byte signed
struct Flags11 {                                    // byte at 0x11, bit 0x80 first
    unsigned char f80 : 1; unsigned char f40 : 1; unsigned char f20 : 1; unsigned char f10 : 1;
    unsigned char f08 : 1; unsigned char f04 : 1; unsigned char rest : 2;
};

// handle object of the factories: vptr, refcount, one word at 0x8
struct Obj { void* vptr; unsigned long refs; unsigned long w8; };
// same with one byte at 0x8
struct ObjB { void* vptr; unsigned long refs; unsigned char b8; };

// 0x8041B0E8: top byte of the word at 0x10 (signed)
extern "C" long fn_8041B0E8(void* self) { return ((TopByte*)((char*)self + 0x10))->top; }

// 0x8041B0F4: store the top byte of the word at 0x10
extern "C" void fn_8041B0F4(void* self, long v) { ((TopByte*)((char*)self + 0x10))->top = v; }

// 0x8041B104 / 0x8041B110: bit 0x80 of the byte at 0x11
extern "C" unsigned long fn_8041B104(void* self) { return ((Flags11*)((char*)self + 0x11))->f80; }
extern "C" void fn_8041B110(void* self, unsigned char v) { ((Flags11*)((char*)self + 0x11))->f80 = v; }

// 0x8041B120 / 0x8041B12C: bit 0x40
extern "C" unsigned long fn_8041B120(void* self) { return ((Flags11*)((char*)self + 0x11))->f40; }
extern "C" void fn_8041B12C(void* self, unsigned char v) { ((Flags11*)((char*)self + 0x11))->f40 = v; }

// 0x8041B13C / 0x8041B148: bit 0x20
extern "C" unsigned long fn_8041B13C(void* self) { return ((Flags11*)((char*)self + 0x11))->f20; }
extern "C" void fn_8041B148(void* self, unsigned char v) { ((Flags11*)((char*)self + 0x11))->f20 = v; }

// 0x8041B158 / 0x8041B164: bit 0x10
extern "C" unsigned long fn_8041B158(void* self) { return ((Flags11*)((char*)self + 0x11))->f10; }
extern "C" void fn_8041B164(void* self, unsigned char v) { ((Flags11*)((char*)self + 0x11))->f10 = v; }

// 0x8041B174: stores the word at 0x14, then bit 0x08 = (1 <= v <= 4) and bit 0x04 = (5 <= v <= 8)
extern "C" void fn_8041B174(void* self, long v) {
    *(long*)((char*)self + 0x14) = v;
    Flags11* fl = (Flags11*)((char*)self + 0x11);
    fl->f08 = (unsigned long)(v - 1) <= 3;
    fl->f04 = (unsigned long)(v - 5) <= 3;
}

// 0x8041B1C4: deleting destructor of a class without a base destructor (delete when del > 0)
extern "C" void* fn_8041B1C4(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8041B208 / 0x8041B214: address of the static object lbl_8054CBA0
extern "C" void* fn_8041B208() { return lbl_8054CBA0; }
extern "C" void* fn_8041B214() { return lbl_8054CBA0; }

// 0x8041B220: handle factory: obj = new Obj (pool or hook), vptr chain, refs = 0, w8 = word at 0xc of src;
// *out = obj, obj->refs++ (the handle takes a reference)
extern "C" void fn_8041B220(void** out, void* src) {
    Obj* p;
    if (((unsigned char*)lbl_80540388)[8]) p = (Obj*)fn_80400B98(lbl_80540388);
    else p = (Obj*)lbl_8054DA18(12, 0);
    if (p) {
        p->vptr = lbl_80497488;
        p->refs = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80499020;
        p->w8 = *(unsigned long*)((char*)src + 0xc);
    }
    *out = p;
    if (p) p->refs++;
}

// 0x8041B2D8: handle factory from the top byte of the word at 0x10 of src (vptr chain ends at 80497190)
extern "C" void fn_8041B2D8(void** out, void* src) {
    Obj* p;
    if (((unsigned char*)lbl_8053F2D8)[8]) p = (Obj*)fn_80400B98(lbl_8053F2D8);
    else p = (Obj*)lbl_8054DA18(12, 0);
    if (p) {
        long t = ((TopByte*)((char*)src + 0x10))->top;
        p->vptr = lbl_80497488;
        p->refs = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80497190;
        p->w8 = t;
    }
    *out = p;
    if (p) p->refs++;
}

// 0x8041B394: handle factory from bit 0x80 of the byte at 0x11 of src
extern "C" void fn_8041B394(void** out, void* src) {
    ObjB* p;
    if (((unsigned char*)lbl_8053F428)[8]) p = (ObjB*)fn_80400B98(lbl_8053F428);
    else p = (ObjB*)lbl_8054DA18(12, 0);
    if (p) {
        unsigned char t = ((Flags11*)((char*)src + 0x11))->f80;
        p->vptr = lbl_80497488;
        p->refs = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80497400;
        p->b8 = t;
    }
    *out = p;
    if (p) p->refs++;
}

// 0x8041B450: handle factory from bit 0x40 of the byte at 0x11 of src
extern "C" void fn_8041B450(void** out, void* src) {
    ObjB* p;
    if (((unsigned char*)lbl_8053F428)[8]) p = (ObjB*)fn_80400B98(lbl_8053F428);
    else p = (ObjB*)lbl_8054DA18(12, 0);
    if (p) {
        unsigned char t = ((Flags11*)((char*)src + 0x11))->f40;
        p->vptr = lbl_80497488;
        p->refs = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80497400;
        p->b8 = t;
    }
    *out = p;
    if (p) p->refs++;
}

// 0x8041B50C: handle factory from bit 0x20 of the byte at 0x11 of src
extern "C" void fn_8041B50C(void** out, void* src) {
    ObjB* p;
    if (((unsigned char*)lbl_8053F428)[8]) p = (ObjB*)fn_80400B98(lbl_8053F428);
    else p = (ObjB*)lbl_8054DA18(12, 0);
    if (p) {
        unsigned char t = ((Flags11*)((char*)src + 0x11))->f20;
        p->vptr = lbl_80497488;
        p->refs = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80497400;
        p->b8 = t;
    }
    *out = p;
    if (p) p->refs++;
}
