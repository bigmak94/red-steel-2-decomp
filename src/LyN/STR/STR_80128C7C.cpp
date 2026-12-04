// Script API: STR (on-screen debug/text strings, wide chars). Pilot: only some functions done.
#include "LyN/lyn.h"

extern "C" int fn_8003C61C(wchar_t* buf, const wchar_t* fmt, ...);   // swprintf
extern "C" void fn_80279F00(long, long, wchar_t* text);

void STR_InsInt_C(long a, long b, long value) {
    wchar_t buf[64];
    fn_8003C61C(buf, L"%d", value);
    fn_80279F00(a, b, buf);
}
