// Magma core, packet D0586 (0x8039D3F4-0x8039D6D4): constant tests, tail calls to fn_80398B50, address getters of
// five 0x18-byte class-id objects, three "allocate a 12-byte node and init it from a global" helpers, and three
// counted loops (4, 27, 2 iterations) that build a 12-byte temporary from the loop counter and push it into self.
// Flags mode: core (-O4,s + peephole + scheduling).
#include "mgm_mode_core.h"

struct MgmTmp { unsigned long w[3]; };            // 12-byte temporary (zeroed by fn_80398B50, built by fn_80398B30)

extern char lbl_8053F478[0x18];
extern char lbl_8053F490[0x18];
extern char lbl_8053F4A8[0x18];
extern char lbl_8053F4C0[0x18];
extern char lbl_8053F4D8[0x18];
extern unsigned long lbl_8054EEAC;
extern unsigned long lbl_8055126C;
extern unsigned long lbl_80551254;
extern unsigned long lbl_80551258;

extern "C" {
void fn_80398B50(void* self);                     // zero the 12-byte temporary
void fn_80398B30(void* self, void* item);         // build the temporary from an item
void fn_803961F8(void* self, long n);             // release the temporary (n = -1)
void fn_8039DF64(void* self, void* item);         // push an item into the list at self
void* fn_8039B334(unsigned long size);            // allocation of 12 bytes (heap alloc)
void* fn_8039B308(unsigned long size);
void* fn_8039B2DC(unsigned long size);
void* fn_8039B2B0(unsigned long size);
void* fn_80397620(void* mem, void* src);          // placement init of a 12-byte node
void* fn_80396E70(void* mem, unsigned long* src);
void* fn_80396DA0(void* mem, unsigned long* src);
void* fn_80396CD0(void* mem, unsigned long* src);
}

// 0x8039D3F4: constant zero
extern "C" void* fn_8039D3F4(void) { return 0; }

// 0x8039D3FC: tail call of the temporary reset
extern "C" void fn_8039D3FC(void* self) { fn_80398B50(self); }

// 0x8039D400 / 0x8039D40C: address of the first class-id object
extern "C" void* fn_8039D400(void) { return lbl_8053F478; }
extern "C" void* fn_8039D40C(void) { return lbl_8053F478; }

// 0x8039D418: allocate a 12-byte node and init it from lbl_8054EEAC (no result)
extern "C" void fn_8039D418(void) {
    void* n = fn_8039B334(12);
    if (n) fn_80397620(n, &lbl_8054EEAC);
}

// 0x8039D44C: constant zero
extern "C" void* fn_8039D44C(void) { return 0; }

// 0x8039D454: tail call of the temporary reset
extern "C" void fn_8039D454(void* self) { fn_80398B50(self); }

// 0x8039D458 / 0x8039D464: address of the second class-id object
extern "C" void* fn_8039D458(void) { return lbl_8053F490; }
extern "C" void* fn_8039D464(void) { return lbl_8053F490; }

// 0x8039D470: allocate a 12-byte node and init it from lbl_8055126C (no result)
extern "C" void fn_8039D470(void) {
    void* n = fn_8039B308(12);
    if (n) fn_80396E70(n, &lbl_8055126C);
}

// 0x8039D4A4: constant true
extern "C" long fn_8039D4A4(void) { return 1; }

// 0x8039D4AC: for i in 0..3: build a temporary from alloc(12) initialised from i, push it, release it
// NONMATCHING: 99.8% stack slots of the counter (0xc) and the temporary (0x8) swapped
extern "C" void fn_8039D4AC(void* self) {
    void* p;
    long i;
    MgmTmp sp8;
    long v;
    fn_80398B50(self);
    i = 0;
    do {
        p = fn_8039B308(12);
        if (p != 0) {
            v = i;
            p = fn_80396E70(p, (unsigned long*)&v);
        }
        fn_80398B30(&sp8, p);
        fn_8039DF64(self, &sp8);
        fn_803961F8(&sp8, -1);
        i += 1;
    } while (i < 4);
}

// 0x8039D528 / 0x8039D534: address of the third class-id object
extern "C" void* fn_8039D528(void) { return lbl_8053F4A8; }
extern "C" void* fn_8039D534(void) { return lbl_8053F4A8; }

// 0x8039D540: allocate a 12-byte node and init it from lbl_80551254 (no result)
extern "C" void fn_8039D540(void) {
    void* n = fn_8039B2DC(12);
    if (n) fn_80396DA0(n, &lbl_80551254);
}

// 0x8039D574: constant true
extern "C" long fn_8039D574(void) { return 1; }

// 0x8039D57C: for i in 0..26: build a temporary from alloc(12) initialised from i, push it, release it
// NONMATCHING: 99.8% stack slots of the counter (0xc) and the temporary (0x8) swapped
extern "C" void fn_8039D57C(void* self) {
    void* p;
    long i;
    MgmTmp sp8;
    long v;
    fn_80398B50(self);
    i = 0;
    do {
        p = fn_8039B2DC(12);
        if (p != 0) {
            v = i;
            p = fn_80396DA0(p, (unsigned long*)&v);
        }
        fn_80398B30(&sp8, p);
        fn_8039DF64(self, &sp8);
        fn_803961F8(&sp8, -1);
        i += 1;
    } while (i < 27);
}

// 0x8039D5F8 / 0x8039D604: address of the fourth class-id object
extern "C" void* fn_8039D5F8(void) { return lbl_8053F4C0; }
extern "C" void* fn_8039D604(void) { return lbl_8053F4C0; }

// 0x8039D610: allocate a 12-byte node and init it from lbl_80551258 (no result)
extern "C" void fn_8039D610(void) {
    void* n = fn_8039B2B0(12);
    if (n) fn_80396CD0(n, &lbl_80551258);
}

// 0x8039D644: constant true
extern "C" long fn_8039D644(void) { return 1; }

// 0x8039D64C: for i in 0..1: build a temporary from alloc(12) initialised from i, push it, release it
// NONMATCHING: 99.8% stack slots of the counter (0xc) and the temporary (0x8) swapped
extern "C" void fn_8039D64C(void* self) {
    void* p;
    long i;
    MgmTmp sp8;
    long v;
    fn_80398B50(self);
    i = 0;
    do {
        p = fn_8039B2B0(12);
        if (p != 0) {
            v = i;
            p = fn_80396CD0(p, (unsigned long*)&v);
        }
        fn_80398B30(&sp8, p);
        fn_8039DF64(self, &sp8);
        fn_803961F8(&sp8, -1);
        i += 1;
    } while (i < 2);
}

// 0x8039D6C8: address of the fifth class-id object
extern "C" void* fn_8039D6C8(void) { return lbl_8053F4D8; }
