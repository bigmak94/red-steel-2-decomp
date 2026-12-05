// Script API: COB (collision) raycast-sensitivity flags on an MDF, and the script-VM native that drives them.
#include "LyN/lyn.h"

struct MDF_ { char pad0[4]; unsigned long flags; };
struct UNI_ { char pad0[0xc]; char* p0c; };
struct CTX_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };

extern void* lbl_8054DD84;                                     // universe
extern void* lbl_8054DDF0;                                     // collision context (fields at +0x23804..+0x23810)
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index); // find modifier by (type, n-th)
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

// Script native: pops (b, a) and applies COB_SetRaycastSensitive_C to the MDF named by the current
// current object value. If bit0 is set it is an encoded handle, resolved through fn_80076DE4
// (bit16 picks the universe table vs the context table; bits 17..31 = type, bits 1..15 = index).
extern "C" char* fn_800827CC(char* pc) {
    unsigned long r = ((CTX_*)lbl_8054DDF0)->cur;
    if (r & 1) {
        if (r & 0x10000) {
            r = fn_80076DE4(lbl_8054DD84, ((UNI_*)lbl_8054DD84)->p0c + 0x18, (r & 0xFFFF0000) >> 17, (unsigned short)((r & 0xFFFF) >> 1));
        } else {
            r = fn_80076DE4(lbl_8054DD84, ((CTX_*)lbl_8054DDF0)->p23804 + 0x2c, (r & 0xFFFF0000) >> 17, (unsigned short)((r & 0xFFFF) >> 1));
        }
    }
    ((CTX_*)lbl_8054DDF0)->cur = ((CTX_*)lbl_8054DDF0)->next;
    long pop1 = fn_8007E2C0();
    long pop2 = fn_8007E2C0();
    COB_SetRaycastSensitive_C((MDF*)r, pop2, pop1);
    return pc + 4;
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
