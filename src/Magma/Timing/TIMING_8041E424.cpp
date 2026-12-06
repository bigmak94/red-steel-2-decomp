#include "mgm_mode_core.h"

// Magma timing: lays out up to `count` 8-byte slots {size, offset} in `buf`; slot i gets a 16-byte aligned
// size and the running offset only when bit i of `mask` is set (slots with a clear bit stay zeroed).

struct MGM_TimingSlot {
    unsigned long size;
    unsigned long offset;
};

extern "C" void* memset(void* p, int c, unsigned long n);

extern "C" void fn_8041E424(MGM_TimingSlot* buf, unsigned long count, unsigned long mask, unsigned long size,
                            unsigned long offset) {
    MGM_TimingSlot* p;
    unsigned long aligned;
    unsigned long i;
    unsigned long bit;

    memset(buf, 0, 0x30);
    p = buf;
    aligned = (size + 0xF) & ~0xFUL;
    bit = 1;
    for (i = 0; i < count; i++) {
        if (mask & (bit << i)) {
            p->size = aligned;
            p->offset = offset;
            offset += aligned;
        }
        p++;
    }
}
