#include "ai2cpp/scr2cpp.h"

class sRegisteredTarget {
public:
    unsigned long w0;       // 0x0
    unsigned long handle;   // 0x4
    unsigned long w8;       // 0x8
    unsigned long flags;    // 0xC
    unsigned long w10;      // 0x10
    unsigned long w14;      // 0x14
    unsigned long w18;      // 0x18
    sRegisteredTarget& operator=(const sRegisteredTarget& o);
};

sRegisteredTarget& sRegisteredTarget::operator=(const sRegisteredTarget& o) {
    w0 = o.w0; handle = o.handle; w8 = o.w8; flags = o.flags; w10 = o.w10; w14 = o.w14; w18 = o.w18;
    return *this;
}
