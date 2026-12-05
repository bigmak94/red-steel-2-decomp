// Script API: SCR track-stop helpers (0x800F0B84 - 0x800F0BBC).
#include "LyN/lyn.h"

extern void* lbl_8054DDF0;                                       // script context: count at +0, records of stride 0x238

struct SCR_TrackRec { char pad0[4]; char* base; char pad1[0x1c]; long idx; };

void SCR_TrackCurStop_C();

extern "C" char* fn_800F0BBC(char* pc) {                         // native: call the tracker, return pc + 4
    SCR_TrackCurStop_C();
    return pc + 4;
}

// Defined after its caller on purpose: the target calls it out of line (bl), so it must not be inlined into fn_800F0BBC.
void SCR_TrackCurStop_C() {
    long cur = *(long*)lbl_8054DDF0;
    SCR_TrackRec* r = (SCR_TrackRec*)((char*)lbl_8054DDF0 + cur * 0x238);
    long idx = r->idx;
    long off = idx * 4;
    *(long*)(r->base + off + 0x28) = 0;
    *(long*)(r->base + off + 0x3C) = 0;
}
