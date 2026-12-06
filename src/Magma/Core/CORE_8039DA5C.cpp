// Magma core, packet D0588 (0x8039DA5C-0x8039DE5C): small class helpers of the MGM core (address getters of five
// 0x18-byte class-id objects, conditional constructors, constant-true tests) and the five counted loops that fill a
// 12-byte temporary list. Flags mode: core (-O4,s + peephole + scheduling).
#include "mgm_mode_core.h"

struct MgmTmp { unsigned long w[3]; };            // 12-byte temporary (zeroed by fn_80398B50, built by fn_80398B30)

extern char lbl_8053F550[0x18];
extern char lbl_8053F568[0x18];
extern char lbl_8053F580[0x18];
extern char lbl_8053F598[0x18];
extern char lbl_8053F5B0[0x18];
extern long lbl_80551270;
extern long lbl_80551284;
extern long lbl_8055127C;
extern long lbl_80551288;

extern "C" {
void fn_80398B50(void* self);                     // zero the 12-byte temporary
void fn_80398B30(void* self, void* item);         // build the temporary from an item
void fn_803961F8(void* self, long n);             // release the temporary (n = -1)
void fn_8039DF64(void* self, void* item);         // push an item into the list at self
void* fn_8039B1D4(unsigned long size);
void* fn_8039B1A8(unsigned long size);
void* fn_8039B17C(unsigned long size);
void* fn_8039B150(unsigned long size);
void* fn_8039B124(unsigned long size);
void* fn_803967F0(void* self, void* src);
void* fn_80396720(void* self, void* src);
void* fn_80396650(void* self, void* src);
void* fn_80396568(void* self, void* src);
void* fn_803968C0(void* self, void* src);
unsigned long fn_803F73A4(long i);
unsigned long fn_803F73C0(long i);
}

// 0x8039DA5C: for i in 0..8: build a temporary from acquire(12) or from byte (fn_803F73A4(i) >> 24), push, release
// NONMATCHING: 99.8% stack slots of the byte/temporary swapped (spC/sp8 layout)
extern "C" void fn_8039DA5C(void* self) {
    void* p;
    long i;
    MgmTmp sp8;
    unsigned char b;
    fn_80398B50(self);
    i = 0;
    do {
        p = fn_8039B1D4(0xC);
        if (p != 0) {
            b = (unsigned char)(fn_803F73A4(i) >> 24);
            p = fn_803968C0(p, &b);
        }
        fn_80398B30(&sp8, p);
        fn_8039DF64(self, &sp8);
        fn_803961F8(&sp8, -1);
        i += 1;
    } while (i < 9);
}

// 0x8039DAF0 / 0x8039DAFC: address of lbl_8053F550
extern "C" void* fn_8039DAF0(void) { return lbl_8053F550; }
extern "C" void* fn_8039DAFC(void) { return lbl_8053F550; }

// 0x8039DB08: if (acquire(12)) construct lbl_80551270 in it
extern "C" void fn_8039DB08(void) {
    void* p = fn_8039B1A8(0xC);
    if (p != 0) fn_803967F0(p, &lbl_80551270);
}

// 0x8039DB3C: constant true
extern "C" long fn_8039DB3C(void) { return 1; }

// 0x8039DB44: for i in 0..1: build a temporary from acquire(12) or from i, push it into self, release it
// NONMATCHING: 99.8% temporary at 0x8 and int at 0xc in target; layout not reproduced
extern "C" void fn_8039DB44(void* self) {
    void* p;
    long spC;
    MgmTmp sp8;
    long i;
    fn_80398B50(self);
    i = 0;
    do {
        p = fn_8039B1A8(0xC);
        if (p != 0) {
            spC = i;
            p = fn_803967F0(p, &spC);
        }
        fn_80398B30(&sp8, p);
        fn_8039DF64(self, &sp8);
        fn_803961F8(&sp8, -1);
        i += 1;
    } while (i < 2);
}

// 0x8039DBC0 / 0x8039DBCC: address of lbl_8053F568
extern "C" void* fn_8039DBC0(void) { return lbl_8053F568; }
extern "C" void* fn_8039DBCC(void) { return lbl_8053F568; }

// 0x8039DBD8: if (acquire(12)) construct lbl_80551284 in it
extern "C" void fn_8039DBD8(void) {
    void* p = fn_8039B17C(0xC);
    if (p != 0) fn_80396720(p, &lbl_80551284);
}

// 0x8039DC0C: constant true
extern "C" long fn_8039DC0C(void) { return 1; }

// 0x8039DC14: for i in 0..3: build a temporary from acquire(12) or from fn_803F73C0(i), push it into self, release it
// NONMATCHING: 99.7% same stack-slot swap as DB44
extern "C" void fn_8039DC14(void* self) {
    void* p;
    long i;
    MgmTmp sp8;
    unsigned long spC;
    fn_80398B50(self);
    i = 0;
    do {
        p = fn_8039B17C(0xC);
        if (p != 0) {
            spC = fn_803F73C0(i);
            p = fn_80396720(p, &spC);
        }
        fn_80398B30(&sp8, p);
        fn_8039DF64(self, &sp8);
        fn_803961F8(&sp8, -1);
        i += 1;
    } while (i < 4);
}

// 0x8039DCA4 / 0x8039DCB0: address of lbl_8053F580
extern "C" void* fn_8039DCA4(void) { return lbl_8053F580; }
extern "C" void* fn_8039DCB0(void) { return lbl_8053F580; }

// 0x8039DCBC: if (acquire(12)) construct lbl_8055127C in it
extern "C" void fn_8039DCBC(void) {
    void* p = fn_8039B150(0xC);
    if (p != 0) fn_80396650(p, &lbl_8055127C);
}

// 0x8039DCF0: constant true
extern "C" long fn_8039DCF0(void) { return 1; }

// 0x8039DCF8: for i in 0..3: build a temporary from acquire(12) or from i, push it into self, release it
// NONMATCHING: 99.8% same stack-slot swap as DB44
extern "C" void fn_8039DCF8(void* self) {
    void* p;
    long spC;
    MgmTmp sp8;
    long i;
    fn_80398B50(self);
    i = 0;
    do {
        p = fn_8039B150(0xC);
        if (p != 0) {
            spC = i;
            p = fn_80396650(p, &spC);
        }
        fn_80398B30(&sp8, p);
        fn_8039DF64(self, &sp8);
        fn_803961F8(&sp8, -1);
        i += 1;
    } while (i < 4);
}

// 0x8039DD74 / 0x8039DD80: address of lbl_8053F598
extern "C" void* fn_8039DD74(void) { return lbl_8053F598; }
extern "C" void* fn_8039DD80(void) { return lbl_8053F598; }

// 0x8039DD8C: if (acquire(12)) construct lbl_80551288 in it
extern "C" void fn_8039DD8C(void) {
    void* p = fn_8039B124(0xC);
    if (p != 0) fn_80396568(p, &lbl_80551288);
}

// 0x8039DDC0: constant true
extern "C" long fn_8039DDC0(void) { return 1; }

// 0x8039DDC8: for i in 0..1: build a temporary from acquire(12) or from i, push it into self, release it
// NONMATCHING: 99.8% same stack-slot swap as DB44
extern "C" void fn_8039DDC8(void* self) {
    void* p;
    long spC;
    MgmTmp sp8;
    long i;
    fn_80398B50(self);
    i = 0;
    do {
        p = fn_8039B124(0xC);
        if (p != 0) {
            spC = i;
            p = fn_80396568(p, &spC);
        }
        fn_80398B30(&sp8, p);
        fn_8039DF64(self, &sp8);
        fn_803961F8(&sp8, -1);
        i += 1;
    } while (i < 2);
}

// 0x8039DE44 / 0x8039DE50: address of lbl_8053F5B0
extern "C" void* fn_8039DE44(void) { return lbl_8053F5B0; }
extern "C" void* fn_8039DE50(void) { return lbl_8053F5B0; }
