// 0x800B6968: LIG::IFVSeti(long id, long value). Id 1 stores the value at +0xE0. Ids 2 and 3 set or
// clear bit 0 of the flags word at +0xDC; when that bit changes, the virtual slot 17 is called with 0
// as a tail call. Other ids do nothing.
#include "LyN/lyn.h"

struct LIG_FlagBits { unsigned long rest : 31; unsigned long toggle : 1; };
union LIG_FlagWord { unsigned long w; LIG_FlagBits b; };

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

// NONMATCHING: 97.9% registers only (the target keeps the old flags in r6 and the new ones in r4); the toggle bit is a
// bitfield read, which keeps the two bits separate and compares them with xor like the original; logic verified
void LIG::IFVSeti(long id, long value) {
    switch (id) {
    case 1:
        value_e0 = value;
        break;
    case 2: {
        LIG_FlagWord o, n;
        o.w = flags;
        n.w = o.w | (value & 1);
        flags = n.w;
        if (o.b.toggle ^ n.b.toggle) fv17(0);
        break;
    }
    case 3: {
        LIG_FlagWord o, n;
        o.w = flags;
        n.w = o.w & ~(value & 1);
        flags = n.w;
        if (o.b.toggle ^ n.b.toggle) fv17(0);
        break;
    }
    }
}
