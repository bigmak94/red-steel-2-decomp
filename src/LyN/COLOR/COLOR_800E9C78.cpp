// Script API: COLOR (channel getters, colour interpolation, record fields, BVO slot take). Natives pop their
// arguments last first and push the result; each native returns pc + 4.
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                                 // pop long
extern "C" void fn_8007E434(long v);                           // push long

extern void* lbl_8054DD84;                                     // universe
extern void* lbl_8054DDF0;                                     // engine state pointer; the BVO slots are at +0x20000
extern long lbl_8054DE20;                                      // pointer-stack byte pointer
extern long lbl_8054DE24;                                      // pointer-stack count
extern float** lbl_8054DE1C;                                   // pointer-stack base (float* entries)

extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
unsigned long ABGR_u32_Interpol2Colors(unsigned long c1, unsigned long c2, float t);

// colour channels of an ABGR word (red in the low byte)
unsigned long COLOR_GetRed_C(unsigned long c) { return c & 0xFF; }

extern "C" char* fn_800E9C80(char* pc) {
    long c = fn_8007E2C0();
    fn_8007E434(COLOR_GetRed_C(c));
    return pc + 4;
}

unsigned long COLOR_GetGreen_C(unsigned long c) { return (c & 0xFF00) >> 8; }

extern "C" char* fn_800E9CC4(char* pc) {
    long c = fn_8007E2C0();
    fn_8007E434(COLOR_GetGreen_C(c));
    return pc + 4;
}

unsigned long COLOR_GetBlue_C(unsigned long c) { return (c & 0xFF0000) >> 16; }

extern "C" char* fn_800E9D0C(char* pc) {
    long c = fn_8007E2C0();
    fn_8007E434(COLOR_GetBlue_C(c));
    return pc + 4;
}

extern "C" char* fn_800E9D48(char* pc) {
    long c = fn_8007E2C0();
    fn_8007E434(((unsigned long)c & 0xFF000000) >> 24);
    return pc + 4;
}

extern "C" unsigned long fn_800E9D84(unsigned long c1, unsigned long c2, float t);

// interpolation between two colours: pops t (float) then the two colours
// NONMATCHING: 99% pointer-stack pop: the count-1 index is kept in another register
extern "C" char* fn_800E9DA8(char* pc) {
    float t;
    long a, b;
    long sp = lbl_8054DE20;
    long n = lbl_8054DE24;
    lbl_8054DE20 = sp - 4;
    float** base = lbl_8054DE1C;
    n = n - 1;
    lbl_8054DE24 = n;
    t = *base[n];
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_8007E434(fn_800E9D84(a, b, t));
    return pc + 4;
}

// clamps t to [0, 1] and interpolates (defined after its caller: the target calls it out of line)
extern "C" unsigned long fn_800E9D84(unsigned long c1, unsigned long c2, float t) {
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0) t = 1.0f;
    return ABGR_u32_Interpol2Colors(c1, c2, t);
}

extern "C" char* fn_800E9E34(char* pc) {
    fn_8007E434(-1);
    return pc + 4;
}

extern "C" char* fn_800E9E68(char* pc) {
    fn_8007E434(0xff000000);
    return pc + 4;
}

// record field at +0x0C (u16), 0 for a missing record
extern "C" unsigned long fn_800E9E9C(char* rec) {
    if (!rec) return 0;
    return *(unsigned short*)(rec + 0xc);
}

extern "C" char* fn_800E9EB4(char* pc) {
    long rec = fn_8007E2C0();
    fn_8007E434(fn_800E9E9C((char*)rec));
    return pc + 4;
}

// record field at +0x0E (u16), 0 for a missing record
extern "C" unsigned long fn_800E9EEC(char* rec) {
    if (!rec) return 0;
    return *(unsigned short*)(rec + 0xe);
}

extern "C" char* fn_800E9F04(char* pc) {
    long rec = fn_8007E2C0();
    fn_8007E434(fn_800E9EEC((char*)rec));
    return pc + 4;
}

// NONMATCHING: 63% the target lays out the non-null path before the return-0 path (bne); not reproduced
// 4-byte cell at rec + 0x12 + (x + y * width) * 4, width = u16 at +0x0C; 0 for a missing record
extern "C" unsigned long fn_800E9F3C(char* rec, long x, long y) {
    if (rec != 0) {
        unsigned short w = *(unsigned short*)(rec + 0xc);
        return *(unsigned long*)(rec + 0x12 + ((x + y * w) << 2));
    }
    return 0;
}

extern "C" char* fn_800E9F68(char* pc) {
    long x, y, rec;
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    rec = fn_8007E2C0();
    fn_8007E434(fn_800E9F3C((char*)rec, x, y));
    return pc + 4;
}

// stores the 4-byte cell (same addressing as fn_800E9F3C)
extern "C" void fn_800E9FB8(char* rec, long x, long y, unsigned long v) {
    if (!rec) return;
    unsigned short w = *(unsigned short*)(rec + 0xc);
    *(unsigned long*)(rec + 0x12 + ((x + y * w) << 2)) = v;
}

extern "C" char* fn_800E9FDC(char* pc) {
    long x, y, v, rec;
    v = fn_8007E2C0();
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    rec = fn_8007E2C0();
    fn_800E9FB8((char*)rec, x, y, v);
    return pc + 4;
}

// NONMATCHING: 85% ep and the universe pool pointer are in other registers
// BVO slot take: the current slot at lbl_8054DDF0 + 0x2380C (a handle, bit 0) is resolved through one of two
// pools (bit 16 selects the universe pool), then the pending slot (+0x23810) becomes current.
extern "C" char* fn_800EA034(char* pc) {
    char* ep = (char*)lbl_8054DDF0 + 0x20000;
    unsigned long v = *(unsigned long*)(ep + 0x380c);
    if (v & 1) {
        if (v & 0x10000) {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1);
        } else {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(ep + 0x3804) + 0x2c, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1);
        }
    }
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    return pc + 4;
}
