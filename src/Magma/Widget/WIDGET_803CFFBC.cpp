// Magma widget TU (packet D0676), 0x803CFFBC-0x803D03B4, speed mode (default "magma" profile, no mode include).
// Zeroing helpers, pool-or-new object constructors (three vtables + fields), pointer-to-member thunks,
// a deleting destructor through the pool, float pair helpers.

struct PtmfObj;
typedef void* (PtmfObj::*PtmfFn2)(void*, void*);
struct PtmfHolderC { char pad[0xc]; PtmfFn2 pm; };
struct PtmfHolder18 { char pad[0x18]; PtmfFn2 pm; };

extern "C" {
void fn_803EFF80(void* self, long del);                  // base destructor
int fn_80400FC8(void* pool, void* obj);                  // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);                 // pool: release obj
void* fn_80400B98(void* pool);                           // pool allocator (new)
void fn_803E58C8(void* a);
void* fn_803D0548(void* a, void* b, void* c);
}

extern void* (*lbl_8054DA18)(unsigned long, long);       // Magma operator new hook (size, flags)
extern void (*lbl_8054DA1C)(void*);                      // Magma operator delete hook (called through a pointer)
extern char lbl_80543680[], lbl_80543658[], lbl_80543720[];   // pool objects (flag byte at +8)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_8049AF24[], lbl_8049AEF0[], lbl_8049B0A8[];   // vtables
extern char lbl_805436F0[], lbl_805436D8[];
extern float lbl_80549190[4];
extern float lbl_8054EE80[2];
extern unsigned long lbl_8054EEA8;
extern void* lbl_8054ED70;
extern unsigned long lbl_80551148;

// 0x803CFFBC: zero three words
extern "C" void fn_803CFFBC(void* self) {
    unsigned long* q = (unsigned long*)self;
    q[0] = 0; q[1] = 0; q[2] = 0;
}

// 0x803CFFD0: returns 0
extern "C" void* fn_803CFFD0() { return 0; }

// 0x803CFFD8: pool-or-new 0x18-byte object (three vtable stores, a 4-float block at +8)
extern "C" void fn_803CFFD8() {
    void* p;
    if (((unsigned char*)lbl_80543680)[8]) p = fn_80400B98(lbl_80543680);
    else p = lbl_8054DA18(0x18, 0);
    if (p) {
        *(void**)p = lbl_80497488;
        ((unsigned long*)p)[1] = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_8049AF24;
        float* f = (float*)p;
        f[2] = lbl_80549190[0];
        f[3] = lbl_80549190[1];
        f[4] = lbl_80549190[2];
        f[5] = lbl_80549190[3];
    }
}

// 0x803D0080 / 0x803D008C: address of the static block at lbl_805436F0
extern "C" void* fn_803D0080() { return lbl_805436F0; }
extern "C" void* fn_803D008C() { return lbl_805436F0; }

// 0x803D0098: zero three words
extern "C" void fn_803D0098(void* self) {
    unsigned long* q = (unsigned long*)self;
    q[0] = 0; q[1] = 0; q[2] = 0;
}

// 0x803D00AC: returns 0
extern "C" void* fn_803D00AC() { return 0; }

// 0x803D00B4: pool-or-new 0xc-byte object; field +8 from lbl_8054EEA8, then fn_803E58C8 if it is set
// NONMATCHING: 95% the field is re-read from memory into r4 (the compiler forwards r0)
extern "C" void* fn_803D00B4() {
    void* p;
    if (((unsigned char*)lbl_80543658)[8]) p = fn_80400B98(lbl_80543658);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        *(void**)p = lbl_80497488;
        ((unsigned long*)p)[1] = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_8049AEF0;
        ((volatile unsigned long*)p)[2] = lbl_8054EEA8;
        if (((volatile unsigned long*)p)[2]) fn_803E58C8(lbl_8054ED70);
    }
    return p;
}

// 0x803D0160 / 0x803D016C: address of the static block at lbl_805436D8
extern "C" void* fn_803D0160() { return lbl_805436D8; }
extern "C" void* fn_803D016C() { return lbl_805436D8; }

// 0x803D0178: zero three words
extern "C" void fn_803D0178(void* self) {
    unsigned long* q = (unsigned long*)self;
    q[0] = 0; q[1] = 0; q[2] = 0;
}

// 0x803D018C: returns 0
extern "C" void* fn_803D018C() { return 0; }

// 0x803D0194: pool-or-new 0x10-byte object (three vtables, two floats at +8)
extern "C" void fn_803D0194() {
    void* p;
    if (((unsigned char*)lbl_80543720)[8]) p = fn_80400B98(lbl_80543720);
    else p = lbl_8054DA18(0x10, 0);
    if (p) {
        *(void**)p = lbl_80497488;
        ((unsigned long*)p)[1] = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_8049B0A8;
        float* f = (float*)p;
        f[2] = lbl_8054EE80[0];
        f[3] = lbl_8054EE80[1];
    }
}

// 0x803D0228: byte flag at +0x24
extern "C" unsigned char fn_803D0228(char* self) { return (unsigned char)self[0x24]; }

// 0x803D0230: pointer-to-member call through the holder at +0xc (object = first argument)
// NONMATCHING: 99.6% the original calls fn_802A61B4 (a different pmf helper), not __ptmf_scall
extern "C" void* fn_803D0230(void* obj, PtmfHolderC* h, void* a, void* b) {
    return (((PtmfObj*)obj)->*(h->pm))(a, b);
}

// 0x803D0264: pointer-to-member call through the holder at +0x18 (object = second argument)
extern "C" void* fn_803D0264(PtmfHolder18* h, void* obj, void* a, void* b) {
    return (((PtmfObj*)obj)->*(h->pm))(a, b);
}

// 0x803D029C: deleting destructor (base destructor, pool release or delete hook)
extern "C" void* fn_803D029C(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80543720, self)) fn_80400E64(lbl_80543720, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803D0330: two-float equality (+8, +0xc of self against p[0], p[1])
extern "C" long fn_803D0330(char* self, float* p) {
    long r = 0;
    if (*(float*)(self + 8) == p[0]) {
        if (*(float*)(self + 0xc) == p[1]) r = 1;
    }
    return r;
}

// 0x803D0360: copy two floats into +8, +0xc
extern "C" void fn_803D0360(char* self, float* p) {
    *(float*)(self + 8) = p[0];
    *(float*)(self + 0xc) = p[1];
}

// 0x803D0374: address of +8
extern "C" void* fn_803D0374(char* self) { return self + 8; }

// 0x803D037C: global word
extern "C" unsigned long fn_803D037C() { return lbl_80551148; }

// 0x803D0384: forwards self+8 and p to fn_803D0548 through an 8-byte temporary
extern "C" void* fn_803D0384(char* self, void* p) {
    char tmp[8];
    return fn_803D0548(tmp, self + 8, p);
}
