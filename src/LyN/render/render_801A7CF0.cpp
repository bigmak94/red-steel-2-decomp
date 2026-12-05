// Render layer, 0x801A7CF0-0x801A80C8: a small text/timer object (0x40 bytes from the lbl_804A807C heap).
// Holds a narrow and a wide heap string, an inline wide buffer at +0x28 that is filtered against an
// allowed-character set (+0x1C), a 4-byte-per-entry array (+0x24, count at +0x00) and a timer (+0x0C)
// that resets when it passes 2.0 and sets a flag. The object is reached through lbl_8054DFB8.
#include "LyN/lyn.h"

struct REN_Obj_ {
    unsigned long n00;          // 0x00 count of 4-byte entries at p24
    long f04;                   // 0x04 flag, set to 1 by fn_801A7DD8
    long f08;                   // 0x08 timer running flag
    float f0C;                  // 0x0C timer value
    long f10;                   // 0x10 result of the last expiry
    char* s14;                  // 0x14 heap narrow string
    void* p18;                  // 0x18
    unsigned short* w1C;        // 0x1C heap wide string: allowed characters
    unsigned short* w20;        // 0x20 heap wide string
    void* p24;                  // 0x24 heap array of 4-byte entries
    char buf28[0x18];           // 0x28 inline wide buffer
};

extern char lbl_804A807C[0x480];        // heap manager
extern float lbl_8054DBB8;              // timer step
extern REN_Obj_* lbl_8054DFB8;          // the single object

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);          // alloc
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size); // realloc
extern "C" void fn_800403C4(void* heap, void* p);                      // free
extern "C" long fn_8003C0FC(const char* s);                            // strlen
extern "C" char* fn_8003C134(char* dst, const char* src);              // strcpy
extern "C" long fn_8003C100(const unsigned short* s);                  // wcslen
extern "C" void* memset(void* p, int c, unsigned long n);
extern unsigned short* STD_wcschr(const unsigned short* s, unsigned short c);
extern void STD_wcscpy(unsigned short* dst, const unsigned short* src);

extern "C" REN_Obj_* fn_801A7CF0(REN_Obj_* o);     // defined after its caller fn_801A7D8C (out of address order): inlined otherwise

extern "C" long fn_801A7DD8(REN_Obj_* o, long mode);

extern "C" void fn_801A7D28(REN_Obj_* o) {
    if (o->f08 != 0) {
        o->f0C = o->f0C + lbl_8054DBB8;
        if (o->f0C > 2.0f) {
            o->f0C = 0.0f;
            o->f10 = fn_801A7DD8(o, 1);
        }
    }
}

// NONMATCHING: 93.7% target keeps the global pointer in r3 and branches with beq/b; ours tests via r0 and bne
extern "C" void fn_801A7D8C() {
    REN_Obj_* p = lbl_8054DFB8;
    if (p == 0) {
        p = (REN_Obj_*)fn_8001CBD8(lbl_804A807C, 0x40);
        if (p != 0) p = fn_801A7CF0(p);
        lbl_8054DFB8 = p;
    }
}

// Address-order exception: fn_801A7D8C calls this with bl, so it must come after the caller.
extern "C" REN_Obj_* fn_801A7CF0(REN_Obj_* o) {
    o->f08 = 0;
    o->f0C = 0.0f;
    o->f10 = 1;
    o->s14 = 0;
    o->p18 = 0;
    o->p24 = 0;
    o->n00 = 0;
    o->w20 = 0;
    o->f04 = 0;
    o->w1C = 0;
    return o;
}

extern "C" long fn_801A7DD8(REN_Obj_* o, long mode) {
    o->f08 = 0;
    o->f10 = 0;
    o->f04 = 1;
    return 0;
}

extern "C" void fn_801A7DF4(REN_Obj_* o) {
    o->f04 = 0;
}

extern "C" long fn_801A7E00() {
    return 0;
}

extern "C" long fn_801A7E08(REN_Obj_* o) {
    if (o->f08 != 0) return 1;
    return o->f10;
}

extern "C" long fn_801A7E24() {
    return 0;
}

extern "C" long fn_801A7E2C(REN_Obj_* o, const char* s) {
    unsigned long n = fn_8003C0FC(s) + 1;
    o->s14 = (char*)fn_800404E8(lbl_804A807C, o->s14, n);
    fn_8003C134(o->s14, s);
    return 0;
}

extern "C" long fn_801A7E84(REN_Obj_* o, const unsigned short* s) {
    o->w20 = (unsigned short*)fn_800404E8(lbl_804A807C, o->w20, (fn_8003C100(s) + 1) * 2);
    STD_wcscpy(o->w20, s);
    return 0;
}

extern "C" long fn_801A7EE0() {
    return 0;
}

extern "C" void fn_801A7EE8() {
}

extern "C" long fn_801A7EEC() {
    return 0;
}

extern "C" void fn_801A7EF4(REN_Obj_* o) {
    o->f08 = 0;
    o->f04 = 0;
}

extern "C" long fn_801A7F04() {
    return 0;
}

extern "C" long fn_801A7F0C(REN_Obj_* o) {
    if (o->p24 == 0) {
        o->n00 = 0;
        void* p = fn_8001CBD8(lbl_804A807C, 0);
        o->p24 = p;
        memset(p, 0, o->n00 * 4);
    }
    return 0;
}

extern "C" void fn_801A7F70(REN_Obj_* o, const unsigned short* s) {
    if (o->w1C != 0) fn_800403C4(lbl_804A807C, o->w1C);
    unsigned long n = fn_8003C100(s);
    void* heap = lbl_804A807C;
    unsigned short* p = (unsigned short*)fn_8001CBD8(heap, (n + 1) * 2);
    o->w1C = p;
    STD_wcscpy(p, s);
}

extern "C" void fn_801A7FE0(REN_Obj_* o, unsigned short* s) {
    if (s != 0) {
        unsigned long n = fn_8003C100(s);
        for (unsigned long i = 0; i < n; i++) {
            if (STD_wcschr(o->w1C, s[i]) == 0) s[i] = 0x3F;
        }
    }
}

extern "C" long fn_801A8058() {
    return 0;
}

extern "C" long fn_801A8060() {
    return 0;
}

extern "C" long fn_801A8068() {
    return 0;
}

extern "C" long fn_801A8070(REN_Obj_* o, long mode, unsigned short** out) {
    *out = (unsigned short*)o->buf28;
    if (o->w1C != 0) fn_801A7FE0(o, (unsigned short*)o->buf28);
    return 0;
}

extern "C" long fn_801A80A8(REN_Obj_* o, long mode, char** out) {
    *out = o->s14;
    return 0;
}

extern "C" long fn_801A80B8(REN_Obj_* o, long mode, unsigned short** out) {
    *out = o->w20;
    return 0;
}
