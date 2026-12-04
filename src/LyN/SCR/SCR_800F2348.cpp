// Script API: SCR strings. Pilot: only some functions done.
#include "LyN/lyn.h"

extern "C" long fn_8003C0FC(const char* s);                       // strlen
extern "C" char* fn_8003C164(char* d, const char* s, long n);       // strncpy

void SCR_strcat_C(long* dst, long* src, long max) {
    long n = fn_8003C0FC((char*)dst);
    long rem = max * 4 - n;
    if (rem >= 0) fn_8003C164((char*)dst + n, (char*)src, rem);
}
