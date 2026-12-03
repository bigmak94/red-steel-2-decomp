// Emits the weak inline helpers from scr2cpp.h so their matches are tracked.
#include "ai2cpp/scr2cpp.h"
#pragma dont_inline on
static void force_emit(vector& a, const vector& b, float f) {
    a = b; vector c = a + b; vector d = a - b; vector e = -a;
    a += b; a -= b; a *= f; a /= f; bool n = a != b; object o;
}
void (*force_emit_ref)(vector&, const vector&, float) = force_emit;
