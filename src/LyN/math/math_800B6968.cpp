// 0x800B6968: LIG::IFVSeti(long id, long value). Id 1 stores the value at +0xE0. Ids 2 and 3 set or
// clear bit 0 of the flags word at +0xDC; when that bit changes, the virtual slot 17 is called with 0
// as a tail call. Other ids do nothing.
#include "LyN/lyn.h"

struct LIG {
    virtual void fv0();  virtual void fv1();  virtual void fv2();  virtual void fv3();  virtual void fv4();
    virtual void fv5();  virtual void fv6();  virtual void fv7();  virtual void fv8();  virtual void fv9();
    virtual void fv10(); virtual void fv11(); virtual void fv12(); virtual void fv13(); virtual void fv14();
    virtual void fv15(); virtual void fv16(); virtual void fv17(long v);
    void IFVSeti(long id, long value);
    long IFVGeti(long id);
    char p4[0xD8];
    unsigned long flags;                                       // 0xDC: bit 0 is a toggle flag
    long value_e0;                                             // 0xE0
};

// NONMATCHING: 90% the case 2/3 bit compare is xor-folded differently (extra clrlwi, cmplw) and r4/r5 are swapped
void LIG::IFVSeti(long id, long value) {
    switch (id) {
    case 1:
        value_e0 = value;
        break;
    case 2: {
        unsigned long nw, old, ob, nb;
        old = flags;
        nw = old | (value & 1);
        ob = old & 1;
        nb = nw & 1;
        flags = nw;
        if (ob != nb) fv17(0);
        break;
    }
    case 3: {
        unsigned long nw, old, ob, nb;
        old = flags;
        nw = old & ~(value & 1);
        ob = old & 1;
        nb = nw & 1;
        flags = nw;
        if (ob != nb) fv17(0);
        break;
    }
    }
}
