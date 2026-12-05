// ACT (morph/expression) engine 0x801A7C78 (packet D0406).
#include "LyN/lyn.h"

extern "C" void fn_800D196C(const char* fmt, ...);             // error report

// One morph context: stride 0x40C in MorphContext; the slot is at context + 8.
struct MorphSlot_ {
    char hdr[8];
    unsigned long count;                                        // +0x08 (<= 0x80)
    unsigned long values[0x80];                                 // +0x0C
    float weights[0x80];                                        // +0x20C
};

class MorphContext {
public:
    long b_AddExpression(unsigned long ctx, unsigned long value, float weight);
};

// ---- 0x801A7C78: MorphContext::b_AddExpression(unsigned long, unsigned long, float)
long MorphContext::b_AddExpression(unsigned long ctx, unsigned long value, float weight) {
    char* r = (char*)this;
    r += ctx * 0x40C;
    MorphSlot_* s = (MorphSlot_*)(r + 8);
    if (s->count == 0x80) {
        fn_800D196C("[ACT]ERR5007: Maximum number of expressions is reached.\n");
        return 0;
    }
    s->values[s->count] = value;
    s->weights[s->count] = weight;
    s->count = s->count + 1;
    return 1;
}
