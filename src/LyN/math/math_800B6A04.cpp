// 0x800B6A04: LIG::IFVGeti(long id). Id 1 returns +0xE0, ids 2 and 3 return +0xDC, others return 0.
#include "LyN/lyn.h"

struct LIG {
    virtual void fv0();  virtual void fv1();  virtual void fv2();  virtual void fv3();  virtual void fv4();
    virtual void fv5();  virtual void fv6();  virtual void fv7();  virtual void fv8();  virtual void fv9();
    virtual void fv10(); virtual void fv11(); virtual void fv12(); virtual void fv13(); virtual void fv14();
    virtual void fv15(); virtual void fv16(); virtual void fv17(long v);
    void IFVSeti(long id, long value);
    long IFVGeti(long id);
    char p4[0xD8];
    unsigned long flags;                                       // 0xDC
    long value_e0;                                             // 0xE0
};

long LIG::IFVGeti(long id) {
    switch (id) {
    case 1:
        return value_e0;
    case 2:
        return flags;
    case 3:
        return flags;
    }
    return 0;
}
