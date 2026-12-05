// Script API: SCR string natives (strappend / strformat / wide-string copy and length), 0x800F2930-0x800F2F9C.
#include "LyN/lyn.h"

extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_8007E434(long v);                          // VM push (long)
extern "C" long fn_8007E2C0();                                // VM pop (long)
extern "C" long fn_8007E2EC();                                // VM pop (long), pointer argument
extern "C" float fn_8007F238();                               // VM pop (float)
extern "C" long fn_8003C0FC(const char* s);                   // strlen
extern "C" long fn_8003C100(const unsigned short* s);         // wcslen
extern "C" int fn_8003C590(char* buf, const char* fmt, ...);  // sprintf
extern "C" int fn_8003C908(char* buf, long bytes, const char* fmt, ...); // bounded sprintf (byte limit)
extern "C" char* fn_8003C164(char* d, const char* s, long n); // strncpy
unsigned short* STD_wcsncpy(unsigned short* d, const unsigned short* s, unsigned long n);

// SCR_strappend_i_C: append "%d" to a string if the buffer has room (cap in longs).
void SCR_strappend_i_C(long* buf, long cap, long value);

extern "C" char* fn_800F2988(char* pc) {
    long value = fn_8007E2C0();
    long cap = fn_8007E2C0();
    long* buf = (long*)fn_8007E2EC();
    SCR_strappend_i_C(buf, cap, value);
    return pc + 4;
}

extern "C" void fn_800F29D4(long* buf, long cap, float v) {
    long len = fn_8003C0FC((const char*)buf);
    if (cap * 4 - len >= 0) {
        fn_8003C590((char*)buf + len, "%f", v);
    }
}

extern "C" char* fn_800F2A34(char* pc) {
    float v = fn_8007F238();
    long cap = fn_8007E2C0();
    long* buf = (long*)fn_8007E2EC();
    fn_800F29D4(buf, cap, v);
    return pc + 4;
}

void SCR_strappend_s_C(long* buf, long cap, char* s);

void SCR_strappend_i_C(long* buf, long cap, long value) {
    long len = fn_8003C0FC((const char*)buf);
    if (cap * 4 - len >= 0) {
        fn_8003C590((char*)buf + len, "%d", value);
    }
}

void SCR_strappend_s_C(long* buf, long cap, char* s) {
    long len = fn_8003C0FC((const char*)buf);
    if (cap * 4 - len >= 0) {
        fn_8003C590((char*)buf + len, "%s", s);
    }
}

extern "C" char* fn_800F2AE0(char* pc) {
    char* s = (char*)fn_8007E2C0();
    long cap = fn_8007E2C0();
    long* buf = (long*)fn_8007E2EC();
    SCR_strappend_s_C(buf, cap, s);
    return pc + 4;
}

void SCR_strformat_i_C(long* dst, long* fmt, long cap, long value) {
    fn_8003C908((char*)dst, cap * 4, (const char*)fmt, value);
}

extern "C" char* fn_800F2B40(char* pc) {
    char* dst;
    char* fmt;
    long cap;
    long value;
    value = fn_8007E2C0();
    cap = fn_8007E2C0();
    fmt = (char*)fn_8007E2EC();
    dst = (char*)fn_8007E2EC();
    fn_8003C908(dst, cap * 4, fmt, value);
    return pc + 4;
}

extern "C" char* fn_800F2B9C(char* pc) {
    float v = fn_8007F238();
    long cap = fn_8007E2C0();
    char* fmt = (char*)fn_8007E2EC();
    char* dst = (char*)fn_8007E2EC();
    fn_8003C908(dst, cap * 4, fmt, v);
    return pc + 4;
}

void SCR_unichar2string_C(long*) {
}

extern "C" char* fn_800F2C04(char* pc) {
    fn_8007E434(fn_8007E2EC());
    return pc + 4;
}

extern "C" char* fn_800F2C38(char* pc) {
    char* d;
    char* s;
    long n;
    n = fn_8007E2C0();
    s = (char*)fn_8007E2C0();
    d = (char*)fn_8007E2C0();
    fn_8003C164(d, s, n);
    return pc + 4;
}

extern "C" char* fn_800F2C84(char* pc) {
    unsigned short* d;
    unsigned short* s;
    long n;
    n = fn_8007E2C0();
    s = (unsigned short*)fn_8007E2C0();
    d = (unsigned short*)fn_8007E2C0();
    STD_wcsncpy(d, s, n);
    return pc + 4;
}

// NONMATCHING: 90% range checks folded into one unsigned compare (target keeps two signed compares); logic verified
// Lower-cases the leading run of ASCII letters of a wide string and returns the first two packed.
extern "C" long fn_800F2CD0(unsigned short* src, long n) {
    unsigned long acc;
    unsigned long pad;
    unsigned short buf[64] = {0};
    memset(buf, 0, 0x80);
    STD_wcsncpy(buf, src, n + 1);
    unsigned short* out = (unsigned short*)&acc;
    for (long i = 0; i < n; i++) {
        long c = buf[i];
        if (c >= 0x41) {
            if (c <= 0x5A) {
                *out = c + 0x20;
                out++;
                continue;
            }
        }
        if (c < 0x61) {
            break;
        }
        if (c > 0x7A) {
            break;
        }
        *out = c;
        out++;
    }
    return acc;
}

extern "C" char* fn_800F2D9C(char* pc) {
    long n = fn_8007E2C0();
    unsigned short* s = (unsigned short*)fn_8007E2C0();
    fn_8007E434(fn_800F2CD0(s, n));
    return pc + 4;
}

extern "C" char* fn_800F2DE0(char* pc) {
    fn_8007E434(fn_8007E2EC());
    return pc + 4;
}

void SCR_wstring2widechar_C(long* dst, unsigned short* src, long n) {
    STD_wcsncpy((unsigned short*)dst, src, n * 2);
}

extern "C" char* fn_800F2E1C(char* pc) {
    long n = fn_8007E2C0();
    long s = fn_8007E2C0();
    unsigned short* d = (unsigned short*)fn_8007E2EC();
    STD_wcsncpy(d, (const unsigned short*)s, n * 2);
    return pc + 4;
}

extern "C" char* fn_800F2E68(char* pc) {
    long n = fn_8007E2C0();
    unsigned short* s = (unsigned short*)fn_8007E2EC();
    unsigned short* d = (unsigned short*)fn_8007E2EC();
    STD_wcsncpy(d, s, n * 2);
    return pc + 4;
}

extern "C" char* fn_800F2EB4(char* pc) {
    fn_8007E434(fn_8003C100((const unsigned short*)fn_8007E2EC()));
    return pc + 4;
}

long SCR_wstrlen_C(unsigned short* s) {
    return fn_8003C100(s);
}

extern "C" char* fn_800F2EF0(char* pc) {
    fn_8007E434(fn_8003C100((const unsigned short*)fn_8007E2C0()));
    return pc + 4;
}

// Appends src (n characters) to dst if the buffer has room.
extern "C" void fn_800F2F28(unsigned short* dst, const unsigned short* src, long n) {
    long len = fn_8003C100(dst);
    long room = n * 2 - len;
    if (room >= 0) {
        STD_wcsncpy(dst + len, src, room);
    }
}

extern "C" char* fn_800F2F7C(char* pc) {
    unsigned short* d;
    unsigned short* s;
    long n;
    n = fn_8007E2C0();
    s = (unsigned short*)fn_8007E2EC();
    d = (unsigned short*)fn_8007E2EC();
    fn_800F2F28(d, s, n);
    return pc + 4;
}
