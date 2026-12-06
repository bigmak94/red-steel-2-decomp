#include "mgm_mode_core.h"
// Magma core, packet D0591 (flags mode core = -O4,s + peephole + scheduling).
// 0x8039F18C-0x8039F77C: two class kits (base ctor + vtable store, deleting destructor), two message
// builders that send a "Target / Command / Int Param / Float Param" record through the ViD callback,
// and the static initialiser registering two global objects.

extern char lbl_80497B88[];                 // vtable of the first class kit
extern char lbl_80497C40[];                 // vtable of the second class kit
extern void (*lbl_8054DA1C)(void*);         // Magma delete hook (called through a pointer)
extern char lbl_80448980[], lbl_8044898C[], lbl_804489A4[], lbl_80448998[];   // "Int Param" / "Float Param" strings
extern char lbl_80550EF8[8], lbl_80550F00[8], lbl_80550F08[8], lbl_80550F10[8];   // "Command" / "Target" strings (small data)
extern char lbl_804489B0[];                 // static-init debug string
extern char lbl_8054EE20[8];                 // 8-byte small-data object (the string-table argument)
extern void* lbl_8054DD84;                  // universe / callback object (ViD)
extern void* lbl_80551178;                  // class-name pointer for the virtual lookup
extern float lbl_8054F060;                  // 0.0f

extern signed char lbl_8054EB9C, lbl_8054EBAE;   // static-init guard bytes
extern unsigned char lbl_8053F428[0x1c];        // registered object (0x1C bytes)
extern char lbl_8053F628[], lbl_8053F634[];     // __register_global_object chain nodes
extern unsigned char lbl_8054EB84;              // registered object (1 byte, small data)

extern "C" {
void* fn_8039F97C(void* self);                  // base-class constructor
void* fn_8039F9C0(void* self, short del);       // base-class deleting destructor
void fn_80393470(void* out, const char* name);  // string constructor from a literal
void fn_803933D8(void* p);                      // default constructor (0x8 bytes)
void fn_8038F8CC(void* s, long del);            // string destructor
void fn_804044E4(long* out, void* obj);         // object -> integer
void fn_80405A9C(void** self, void* name, long* out);
void fn_80405B9C(void** self, void* name, float* out);
void fn_80405C9C(void** self, void* name, void* obj);
void fn_80405DA4(void** self, void* name, void** out);
void fn_80405F74(void** self, void* name, void*** out);
void CallCallback__3ViDFUlPv(void* self, unsigned long id, void* data);
long fn_803C9EE4(void* obj, long a);
void fn_803C9874(void* obj, long a, long b, long c);
void fn_803F3404(void* self, long n, void* s);
void fn_803962D8(void* self, void* src);
void fn_803961F8(void* self, long n);
void fn_80397010(void* self, unsigned char* src);
void fn_803EFF80(void* self, long del);
void* fn_8039C70C(void* self, long a, long b, void* c);
void* fn_8039C75C(void* self, long del);
void* fn_8039D230(void* self);
void* fn_8039D274(void* self, long del);
void __register_global_object(void* obj, void* dtor, void* chain);
void* memset(void* p, long c, unsigned long n);
}

// 0x8039F18C: class kit constructor (base ctor, vtable)
extern "C" void* fn_8039F18C(void* self) {
    fn_8039F97C(self);
    *(void**)self = lbl_80497B88;
    return self;
}

// 0x8039F1C8: deleting destructor (base destructor, then delete when del > 0)
extern "C" void* fn_8039F1C8(void* self, long del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// Virtual slots used by this packet: slot n sits at byte offset 8 + 4n from the vptr (2 header words).
// Only the slots called here carry real signatures.
struct MgmV {
    virtual void v0();
    virtual long v1(void* a);            // 0x0C
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void* v8();                  // 0x28
    virtual void v9();
    virtual void v10();
    virtual void v11(void* a, void* b, long c);   // 0x34
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15(long a, long b);    // 0x44
};

// NONMATCHING: 99.0% the zero stored to the int and the pointer comes from r31 in the original (register choice only)
// 0x8039F228: builds a 0x8C-byte record {result, type 6, long, int, ..., float} from four named properties,
// asks the ViD callback 0x19FFFF for the index in 'result', then forwards the element through the virtuals
extern "C" long fn_8039F228(void** self, void* arg1) {
    long i14 = 0;
    float f10 = lbl_8054F060;
    void* pC = 0;
    long l8;
    long msg[0x8c / 4];
    char sa48[0xc], s3c[0xc], s30[0xc], s24[0xc], s18[0xc];
    long r31 = 0;

    memset(msg, 0, 0x8c);
    fn_803933D8(sa48);
    fn_80393470(s3c, lbl_80550EF8);                 // "Command"
    fn_80405C9C(self, s3c, sa48);
    fn_8038F8CC(s3c, 0);
    fn_80393470(s30, lbl_80448980);                 // "Int Param"
    fn_80405A9C(self, s30, &i14);
    fn_8038F8CC(s30, 0);
    fn_80393470(s24, lbl_8044898C);                 // "Float Param"
    fn_80405B9C(self, s24, &f10);
    fn_8038F8CC(s24, 0);
    fn_80393470(s18, lbl_80550F00);                 // "Target"
    fn_80405DA4(self, s18, &pC);
    fn_8038F8CC(s18, 0);
    msg[1] = 6;
    fn_804044E4(&l8, sa48);
    msg[2] = l8;
    msg[3] = i14;
    *(float*)&msg[6] = f10;
    fn_8038F8CC(sa48, 0);
    CallCallback__3ViDFUlPv(lbl_8054DD84, 0x19FFFF, msg);
    if (pC != 0) {
        long res = msg[0];
        if (arg1 != 0 && res == *(long*)((char*)arg1 + 0x14) / *(unsigned short*)((char*)pC + 0x18)) {
            void* t = ((MgmV*)self)->v8();
            if (t != 0) {
                r31 = ((MgmV*)t)->v1(lbl_80551178);
            }
            if (r31 != 0 && fn_803C9EE4(pC, r31) >= 0) {
                ((MgmV*)pC)->v15(0, 0);
            }
        }
        fn_803C9874(pC, res * *(unsigned short*)((char*)pC + 0x18), 1, 0);
        return 1;
    }
    return 0;
}

// 0x8039F438: class kit constructor (base ctor, vtable)
extern "C" void* fn_8039F438(void* self) {
    fn_8039F97C(self);
    *(void**)self = lbl_80497C40;
    return self;
}

// 0x8039F474: deleting destructor (base destructor, then delete when del > 0)
extern "C" void* fn_8039F474(void* self, long del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// NONMATCHING: 88.3% register allocation only (the original keeps the sub-message address in r31 across the calls and self/p14 in r30; ours rematerialises the address)
// 0x8039F4D4: same record as fn_8039F228 with type 7, then a sub-message sent to the object returned by the
// lookup (virtual slot 0x34) when the callback reported a non-zero result
extern "C" long fn_8039F4D4(void** self) {
    long i1c = 0;
    float f18 = lbl_8054F060;
    void** p14 = 0;
    long msg[0x8c / 4];
    long l10;
    unsigned char b8;
    void* pC;
    char sa70[0xc], s64[0xc], s58[0xc], s4c[0xc], s40[0xc];
    char s30[0x10], s20[0x10];

    memset(msg, 0, 0x8c);
    fn_803933D8(sa70);
    fn_80393470(s64, lbl_80550F08);                 // "Target"
    fn_80405F74(self, s64, &p14);
    fn_8038F8CC(s64, 0);
    fn_80393470(s58, lbl_80550F10);                 // "Command"
    fn_80405C9C(self, s58, sa70);
    fn_8038F8CC(s58, 0);
    fn_80393470(s4c, lbl_80448998);                 // "Int Param"
    fn_80405A9C(self, s4c, &i1c);
    fn_8038F8CC(s4c, 0);
    fn_80393470(s40, lbl_804489A4);                 // "Float Param"
    fn_80405B9C(self, s40, &f18);
    fn_8038F8CC(s40, 0);
    msg[1] = 7;
    fn_804044E4(&l10, sa70);
    msg[2] = l10;
    msg[3] = i1c;
    *(float*)&msg[6] = f18;
    fn_8038F8CC(sa70, 0);
    CallCallback__3ViDFUlPv(lbl_8054DD84, 0x19FFFF, msg);
    if (p14 != 0 && msg[0] != 0) {
        char* q = s30;
        b8 = msg[0] > 0;
        fn_803F3404(&pC, 0x39, lbl_8054EE20);
        fn_803962D8(q, &pC);
        fn_803961F8(&pC, -1);
        *(long*)(q + 4) = 0x39;
        *(long*)(q + 8) = -1;
        q[0xc] = 1;
        void** obj = p14;
        fn_80397010(s20, &b8);
        ((MgmV*)obj)->v11(q, s20, 0);
        fn_803EFF80(s20, 0);
        fn_803961F8(q, -1);
    }
    return 1;
}

// 0x8039F6DC: static initialiser registering two global objects
extern "C" void fn_8039F6DC() {
    if (!lbl_8054EB9C) {
        fn_8039C70C(lbl_8053F428, 0, 0x20, lbl_804489B0);
        __register_global_object(lbl_8053F428, (void*)fn_8039C75C, lbl_8053F628);
        lbl_8054EB9C = 1;
    }
    if (!lbl_8054EBAE) {
        fn_8039D230(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_8053F634);
        lbl_8054EBAE = 1;
    }
}
