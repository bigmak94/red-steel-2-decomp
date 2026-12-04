// Script API: DYN (dynamics). Pilot: only some functions done.
#include "LyN/lyn.h"

struct DYN_Report { char pad[0xd0]; unsigned long flags; char pad2[0xe4 - 0xd4]; long next; };
struct DYN_ { char pad[0x24]; DYN_Report* reports; long active; char pad2[0x3c - 0x2c]; long wallFirst; };

long DYN_WallReportNumberGet_C(DYN* dyn) {
    DYN_* d = (DYN_*)dyn;
    long n = 0;
    if (!d->active) return 0;
    for (unsigned long i = d->wallFirst; i != 0xFFFFFFFF; i = d->reports[i].next)
        if (d->reports[i].flags & 1) n++;
    return n;
}
