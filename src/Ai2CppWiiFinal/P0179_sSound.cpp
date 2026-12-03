#include "ai2cpp/scr2cpp.h"

// 16-byte sound slot used by Geea_Manager_libs (Sound priority arrays).
struct sSound {
    long id;      // 0x0 (-1 = free slot)
    long obj;     // 0x4
    float prio;   // 0x8
    long n;       // 0xC
    sSound& operator=(const sSound& o);
};

// __as__6sSoundFRC6sSound
sSound& sSound::operator=(const sSound& o) {
    id = o.id;
    obj = o.obj;
    prio = o.prio;
    n = o.n;
    return *this;
}
