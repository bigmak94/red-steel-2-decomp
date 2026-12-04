// Script API: COLOR. Pilot: only some functions done.
#include "LyN/lyn.h"

unsigned long COLOR_SetRGBA_C(long r, long g, long b, long a) {
    unsigned long c = (unsigned char)a << 24;
    c |= (unsigned char)b << 16;
    c |= (unsigned char)g << 8;
    c |= (unsigned char)r;
    return c;
}
