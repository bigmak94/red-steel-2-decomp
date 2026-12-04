// Script API: COB (collision) raycast-sensitivity flags on an MDF, and the script-VM native that drives them.
#include "LyN/lyn.h"

struct MDF_ { char pad0[4]; unsigned long flags; };
struct UNI_ { char pad0[0xc]; char* p0c; };
struct CTX_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };

extern void* lbl_8054DD84;                                     // universe
extern void* lbl_8054DDF0;                                     // collision context (fields at +0x23804..+0x23810)
extern "C" unsigned long fn_80076DE4(void* universe, char* base, unsigned long hi, unsigned long lo);
extern "C" long fn_8007E2C0();                                 // VM pop (long)

void COB_SetRaycastSensitive_C(MDF* m, long a, long b) {
    MDF_* d = (MDF_*)m;
    if (a == 0) {
        d->flags |= 0x10000;
        d->flags &= ~0x40000;
        return;
    }
    if (b != 0) {
        d->flags |= 0x40000;
        d->flags &= ~0x10000;
        return;
    }
    d->flags &= ~0x40000;
    d->flags &= ~0x10000;
}

// NONMATCHING: 83% register allocation and load order in the else branch
extern "C" char* fn_800827CC(char* pc) {
    char* ret = pc;
    unsigned long r;
    long pop1, pop2;
    CTX_* c = (CTX_*)lbl_8054DDF0;
    r = c->cur;
    if (r & 1) {
        if (r & 0x10000) {
            UNI_* u = (UNI_*)lbl_8054DD84;
            r = fn_80076DE4(u, u->p0c + 0x18, (r & 0xFFFF0000) >> 17, (unsigned short)((r & 0xFFFF) >> 1));
        } else {
            char* base = c->p23804 + 0x2c;
            r = fn_80076DE4(lbl_8054DD84, base, (r & 0xFFFF0000) >> 17, (unsigned short)((r & 0xFFFF) >> 1));
        }
    }
    c->cur = c->next;
    pop1 = fn_8007E2C0();
    pop2 = fn_8007E2C0();
    COB_SetRaycastSensitive_C((MDF*)r, pop2, pop1);
    return ret + 4;
}

extern "C" void fn_8008059C(MTH_tt_Vector3* v);
extern "C" void fn_800791FC(void* universe, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
extern "C" void fn_8006C02C(void* universe);

// NONMATCHING: 99.8% register allocation of the two local vectors
extern "C" char* fn_8008289C(char* pc) {
    MTH_tt_Vector3 a, b;
    fn_8008059C(&a);
    fn_8008059C(&b);
    fn_800791FC(lbl_8054DD84, &b, &a);
    fn_8006C02C(lbl_8054DD84);
    return pc + 4;
}
