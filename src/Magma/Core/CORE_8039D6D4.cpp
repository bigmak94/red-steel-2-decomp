// Magma core, packet D0587 (0x8039D6D4-0x8039DA5C): address getters of five 0x18-byte class-id objects, constant-true
// tests, four "allocate a 12-byte node and init it from a global" helpers, and four counted loops (2, 7, 4, 3
// iterations) that build a 12-byte temporary from the loop counter and push it into the list at self.
// Flags mode: core (-O4,s + peephole + scheduling).
#include "mgm_mode_core.h"

struct MgmTmp { unsigned long w[3]; };            // 12-byte temporary (zeroed by fn_80398B50, built by fn_80398B30)

extern char lbl_8053F4D8[0x18];
extern char lbl_8053F4F0[0x18];
extern char lbl_8053F508[0x18];
extern char lbl_8053F520[0x18];
extern char lbl_8053F538[0x18];
extern unsigned long lbl_80551260;
extern unsigned long lbl_8055125C;
extern unsigned long lbl_80551264;
extern unsigned long lbl_80551268;
extern unsigned long lbl_8054EE90;

extern "C" {
void fn_80398B50(void* self);                     // zero the 12-byte temporary
void fn_80398B30(void* self, void* item);         // build the temporary from an item
void fn_803961F8(void* self, long n);             // release the temporary (n = -1)
void fn_8039DF64(void* self, void* item);         // push an item into the list at self
void* fn_8039B284(unsigned long size);            // allocation of 12 bytes (heap alloc)
void* fn_8039B258(unsigned long size);
void* fn_8039B22C(unsigned long size);
void* fn_8039B200(unsigned long size);
void* fn_80396C00(void* mem, unsigned long* src); // placement init of a 12-byte node
void* fn_80396B30(void* mem, unsigned long* src);
void* fn_80396A60(void* mem, unsigned long* src);
void* fn_80396990(void* mem, unsigned long* src);
void* fn_8039B1D4(unsigned long size);
void* fn_803968C0(void* mem, unsigned long* src);
}

// 0x8039D6D4 / 0x8039D7A4 / 0x8039D868 / 0x8039D874 / 0x8039D938 / 0x8039D944 / 0x8039DA08 / 0x8039DA14:
// address of the class-id object
extern "C" void* fn_8039D6D4(void) { return lbl_8053F4D8; }

// 0x8039D6E0: allocate a 12-byte node and init it from lbl_80551260 (no result)
extern "C" void fn_8039D6E0(void) {
    void* n = fn_8039B284(12);
    if (n) fn_80396C00(n, &lbl_80551260);
}

// 0x8039D714: constant true
extern "C" long fn_8039D714(void) { return 1; }

// 0x8039D71C: for i in 0..2: build a temporary from alloc(12) initialised from i, push it, release it
// NONMATCHING: 99.8% stack slots of the counter (0xc) and the temporary (0x8) swapped
extern "C" void fn_8039D71C(void* self) {
    void* p;
    long i;
    long v;
    MgmTmp sp8;
    fn_80398B50(self);
    i = 0;
    do {
        p = fn_8039B284(12);
        if (p != 0) {
            v = i;
            p = fn_80396C00(p, (unsigned long*)&v);
        }
        fn_80398B30(&sp8, p);
        fn_8039DF64(self, &sp8);
        fn_803961F8(&sp8, -1);
        i += 1;
    } while (i < 2);
}

// 0x8039D798: address of the second class-id object (first half of the pair)
extern "C" void* fn_8039D798(void) { return lbl_8053F4F0; }

// 0x8039D7A4: address of the second class-id object
extern "C" void* fn_8039D7A4(void) { return lbl_8053F4F0; }

// 0x8039D7B0: allocate a 12-byte node and init it from lbl_8055125C (no result)
extern "C" void fn_8039D7B0(void) {
    void* n = fn_8039B258(12);
    if (n) fn_80396B30(n, &lbl_8055125C);
}

// 0x8039D7E4: constant true
extern "C" long fn_8039D7E4(void) { return 1; }

// 0x8039D7EC: for i in 0..7: build a temporary from alloc(12) initialised from i, push it, release it
// NONMATCHING: 99.8% stack slots of the counter (0xc) and the temporary (0x8) swapped
extern "C" void fn_8039D7EC(void* self) {
    void* p;
    long i;
    long v;
    MgmTmp sp8;
    fn_80398B50(self);
    i = 0;
    do {
        p = fn_8039B258(12);
        if (p != 0) {
            v = i;
            p = fn_80396B30(p, (unsigned long*)&v);
        }
        fn_80398B30(&sp8, p);
        fn_8039DF64(self, &sp8);
        fn_803961F8(&sp8, -1);
        i += 1;
    } while (i < 7);
}

// 0x8039D868 / 0x8039D874: address of the third class-id object
extern "C" void* fn_8039D868(void) { return lbl_8053F508; }
extern "C" void* fn_8039D874(void) { return lbl_8053F508; }

// 0x8039D880: allocate a 12-byte node and init it from lbl_80551264 (no result)
extern "C" void fn_8039D880(void) {
    void* n = fn_8039B22C(12);
    if (n) fn_80396A60(n, &lbl_80551264);
}

// 0x8039D8B4: constant true
extern "C" long fn_8039D8B4(void) { return 1; }

// 0x8039D8BC: for i in 0..4: build a temporary from alloc(12) initialised from i, push it, release it
// NONMATCHING: 99.8% stack slots of the counter (0xc) and the temporary (0x8) swapped
extern "C" void fn_8039D8BC(void* self) {
    void* p;
    long i;
    long v;
    MgmTmp sp8;
    fn_80398B50(self);
    i = 0;
    do {
        p = fn_8039B22C(12);
        if (p != 0) {
            v = i;
            p = fn_80396A60(p, (unsigned long*)&v);
        }
        fn_80398B30(&sp8, p);
        fn_8039DF64(self, &sp8);
        fn_803961F8(&sp8, -1);
        i += 1;
    } while (i < 4);
}

// 0x8039D938 / 0x8039D944: address of the fourth class-id object
extern "C" void* fn_8039D938(void) { return lbl_8053F520; }
extern "C" void* fn_8039D944(void) { return lbl_8053F520; }

// 0x8039D950: allocate a 12-byte node and init it from lbl_80551268 (no result)
extern "C" void fn_8039D950(void) {
    void* n = fn_8039B200(12);
    if (n) fn_80396990(n, &lbl_80551268);
}

// 0x8039D984: constant true
extern "C" long fn_8039D984(void) { return 1; }

// 0x8039D98C: for i in 0..3: build a temporary from alloc(12) initialised from i, push it, release it
// NONMATCHING: 99.8% stack slots of the counter (0xc) and the temporary (0x8) swapped
extern "C" void fn_8039D98C(void* self) {
    void* p;
    long i;
    long v;
    MgmTmp sp8;
    fn_80398B50(self);
    i = 0;
    do {
        p = fn_8039B200(12);
        if (p != 0) {
            v = i;
            p = fn_80396990(p, (unsigned long*)&v);
        }
        fn_80398B30(&sp8, p);
        fn_8039DF64(self, &sp8);
        fn_803961F8(&sp8, -1);
        i += 1;
    } while (i < 3);
}

// 0x8039DA08 / 0x8039DA14: address of the fifth class-id object
extern "C" void* fn_8039DA08(void) { return lbl_8053F538; }
extern "C" void* fn_8039DA14(void) { return lbl_8053F538; }

// 0x8039DA20: allocate a 12-byte node and init it from lbl_8054EE90 (no result)
extern "C" void fn_8039DA20(void) {
    void* n = fn_8039B1D4(12);
    if (n) fn_803968C0(n, &lbl_8054EE90);
}

// 0x8039DA54: constant true
extern "C" long fn_8039DA54(void) { return 1; }
