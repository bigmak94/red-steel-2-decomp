// WOR modifier lookup natives (ViD world modifier by world id), engine 0x80121E80-0x80121F3C (packet D0402).
// Universe lbl_8054DD84 (ViD). ViD::po_ModifierFindByWorldID(unsigned short, unsigned long) is a member
// that takes the universe as this; fn_80076DE4 resolves a pool handle (index = world id, gen = modifier id).
#include "LyN/lyn.h"

extern void* lbl_8054DD84;                       // universe (ViD)

extern "C" long fn_8007E2C0();                   // pop long
extern "C" void fn_8007E434(long v);             // push long
extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned long gen);

struct ViD {
    void* po_ModifierFindByWorldID(unsigned short, unsigned long);
};

void* WOR_MDFGetByID_C(long id, long modifier) {
    return ((ViD*)lbl_8054DD84)->po_ModifierFindByWorldID((unsigned short)id, modifier);
}

// The world id is masked with `& 0xFFFF` (not an (unsigned short) cast): the mask is computed before the
// argument moves, which gives the target's clrlwi / mr order.
extern "C" char* fn_80121E94(char* pc) {
    long modifier = fn_8007E2C0();
    long id = fn_8007E2C0();
    fn_8007E434((long)((ViD*)lbl_8054DD84)->po_ModifierFindByWorldID(id & 0xFFFF, modifier));
    return pc + 4;
}

extern "C" char* fn_80121EE4(char* pc) {
    long modifier = fn_8007E2C0();
    long id = fn_8007E2C0();
    fn_8007E434((long)fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xC) + 0x18,
                                  (unsigned short)id, modifier));
    return pc + 4;
}
