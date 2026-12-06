// Script API: OBJ references and the BVO slot-pair natives (0x800F4674-0x800F4700 region).
#include "LyN/lyn.h"

struct Universe_ { char pad[0x0c]; void* x0c; };
struct OBJ_ { char pad[0x88]; OBJ* f88; };
struct ENG_ { char pad[0x23804]; OBJ* f23804; OBJ* f23808; unsigned long f2380c; unsigned long f23810; };

extern Universe_* lbl_8054DD84;                       // universe (pool owner)
extern ENG_* lbl_8054DDF0;                            // engine state pointer; the slot pairs are at +0x20000
extern "C" void fn_80070F10(void* universe, OBJ* o); // resolves an object reference
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);   // ViD::po_ModifierGetByType in R4
extern "C" long fn_8007E2C0();                        // pop long
extern "C" void fn_8007E434(long v);                  // push long

OBJ* OBJ_ObjRefGet_C(OBJ* o) {
    OBJ_* p = (OBJ_*)o;
    if (p->f88 == 0) fn_80070F10(lbl_8054DD84, o);
    return p->f88;
}

extern "C" char* fn_800F46B8(char* pc) {
    OBJ* o = lbl_8054DDF0->f23804;
    lbl_8054DDF0->f23804 = lbl_8054DDF0->f23808;
    fn_8007E434((long)OBJ_ObjRefGet_C(o));
    return pc + 4;
}

// Takes the current BVO of the slot pair at lbl_8054DDF0 + 0x2380C: a handle (bit 0) is resolved through one of two
// tables (bit 16 selects the universe table), then the pending slot (+0x23810) becomes current. Pops one argument
// and pushes 0.
extern "C" char* fn_800F4700(char* pc) {
    char* s_ = (char*)lbl_8054DDF0 + 0x20000;
    unsigned long v = *(unsigned long*)(s_ + 0x380c);
    if (v & 1) {
        if (v & 0x10000) {
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, (char*)lbl_8054DD84->x0c + 0x18, (v & 0xffff0000) >> 17, (unsigned short)((v & 0xffff) >> 1));
        } else {
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v & 0xffff0000) >> 17, (unsigned short)((v & 0xffff) >> 1));
        }
    }
    lbl_8054DDF0->f2380c = lbl_8054DDF0->f23810;
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

// Same body as fn_800F4700 (identical code in the original).
extern "C" char* fn_800F47D0(char* pc) {
    char* s_ = (char*)lbl_8054DDF0 + 0x20000;
    unsigned long v = *(unsigned long*)(s_ + 0x380c);
    if (v & 1) {
        if (v & 0x10000) {
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, (char*)lbl_8054DD84->x0c + 0x18, (v & 0xffff0000) >> 17, (unsigned short)((v & 0xffff) >> 1));
        } else {
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v & 0xffff0000) >> 17, (unsigned short)((v & 0xffff) >> 1));
        }
    }
    lbl_8054DDF0->f2380c = lbl_8054DDF0->f23810;
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}
