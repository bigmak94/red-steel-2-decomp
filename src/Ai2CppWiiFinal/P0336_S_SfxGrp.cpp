#include "ai2cpp/scr2cpp.h"

// S_SfxGrp: 14 words (handle, mdf, type, count, members[10]). The original copy-assign is the
// compiler-generated one (4 scalar copies + a 5x2 word copy loop for the array).
struct S_SfxGrp {
    unsigned long handle;
    unsigned long mdf;
    unsigned long type;
    unsigned long count;
    unsigned long members[10];
};

// Forces emission of the implicit __as__8S_SfxGrpFRC8S_SfxGrp (not a target function).
void S_SfxGrp_CopyForEmit(S_SfxGrp& a, const S_SfxGrp& b) { a = b; }
