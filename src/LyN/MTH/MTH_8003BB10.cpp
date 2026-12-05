// MTH / STD helpers (main.dol 0x8003BB10-0x8003C1EC): vector projections, string and buffer utilities.
#include "LyN/lyn.h"

extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);  // out = a - b
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);                          // normalize
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);                 // out = in * s
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

extern "C" char* strchr(const char* s, int c);
extern "C" char* strrchr(const char* s, int c);
extern "C" unsigned long strlen(const char* s);
extern "C" char* strcpy(char* d, const char* s);
extern "C" char* strncpy(char* d, const char* s, unsigned long n);
extern "C" char* fn_8003C134(char* d, const char* s);

// Projection of a point onto the plane through the origin with normal n: out = p - (p.n^) n^
void MTH_Vec3ProjSegmentOnPlan(MTH_tt_Vector3* out, const MTH_tt_Vector3* p, const MTH_tt_Vector3* n) {
    MTH_tt_Vector3 nn, t;
    fn_80033584(&nn, n);
    float d = MTH_f32_Vec3DotProduct(p, &nn);
    fn_80015FD4(&t, &nn, d);
    fn_80010CE0(out, p, &t);
}

// NONMATCHING: 97.7% temporaries and operand order of the line-projection sequence differ (logic verified)
// Projection of point p onto the line through a0 (dir a1 - a0): out = a0 + dir * dot(dir, p - a0)
void MTH_Vec3ProjPointOnLine(MTH_tt_Vector3* out, const MTH_tt_Vector3* p, const MTH_tt_Vector3* a0,
                             const MTH_tt_Vector3* a1) {
    MTH_tt_Vector3 dir, rel, t;
    fn_80010CE0(&dir, a1, a0);
    fn_80010CE0(&rel, p, a0);
    fn_80033584(&dir, &dir);
    float d = MTH_f32_Vec3DotProduct(&dir, &rel);
    fn_80015FD4(&t, &dir, d);
    MTH_Vec3Add(out, &t, a0);
}

// Plane normal through p, a, b: normalize((p - a) x (p - b))
extern "C" void fn_8003BBF0(MTH_tt_Vector3* out, const MTH_tt_Vector3* p, const MTH_tt_Vector3* a,
                            const MTH_tt_Vector3* b) {
    MTH_tt_Vector3 v1, v2;
    fn_80010CE0(&v1, p, a);
    fn_80010CE0(&v2, p, b);
    MTH_Vec3CrossProduct(out, &v1, &v2);
    fn_80033584(out, out);
}

// Copies a string of 32-bit words, byte-reversed per word, stopping at a zero byte; recursive tail call.
void STD_U32StringEndns(char* d, const char* s) {
    d[0] = s[3];
    if (*(volatile signed char*)d == 0) return;
    d[1] = s[2];
    if (*(volatile signed char*)(d + 1) == 0) return;
    d[2] = s[1];
    if (*(volatile signed char*)(d + 2) == 0) return;
    d[3] = s[0];
    if (*(volatile signed char*)(d + 3) == 0) return;
    STD_U32StringEndns(d + 4, s + 4);
}

// NONMATCHING: 89.6% lwbrx address and load register chosen differently (byte-reverse via stack slot, logic verified)
void STD_InvertU32BufferEndns(unsigned long* buf, unsigned long n) {
    unsigned long tmp;
    register unsigned long r;
    register unsigned long* a = &tmp;
    for (unsigned long i = 0; i < n; i++) {
        tmp = buf[i];
        asm { lwbrx r, 0, a }
        buf[i] = r;
    }
}

// NONMATCHING: 89.7% lhbrx address and load register chosen differently (byte-reverse via stack slot, logic verified)
void STD_InvertU16BufferEndns(unsigned short* buf, unsigned long n) {
    unsigned short tmp;
    register unsigned long r;
    register unsigned short* a = &tmp;
    for (unsigned long i = 0; i < n; i++) {
        tmp = buf[i];
        asm { lhbrx r, 0, a }
        buf[i] = (unsigned short)r;
    }
}

char* STD_GetConsolePath(const char* path, char* out) {
    return fn_8003C134(out, "./");
}

// NONMATCHING: 88.3% word and byte tail pointer reuse differs (register allocation, logic verified)
// memcmp-like: 0 when the n bytes are equal, 1 otherwise
extern "C" long fn_8003BD54(const void* a, const void* b, unsigned long n) {
    const unsigned long* pa = (const unsigned long*)a;
    const unsigned long* pb = (const unsigned long*)b;
    const unsigned long* pae = (const unsigned long*)((const char*)a + (n & ~3ul));
    while (pa != pae) {
        if (*pa++ != *pb++) return 1;
    }
    const unsigned char* ca = (const unsigned char*)pa;
    const unsigned char* cb = (const unsigned char*)pb;
    const unsigned char* ce = (const unsigned char*)a + n;
    while (ca != ce) {
        if (*ca++ != *cb++) return 1;
    }
    return 0;
}

// NONMATCHING: 87.0% tail loop shape differs; 8 bytes larger (logic verified)
long STD_is_memallzero(void* p, unsigned long n) {
    unsigned long* w = (unsigned long*)p;
    unsigned long* we = (unsigned long*)((char*)p + (n & ~3ul));
    while (w != we) {
        if (*w++ != 0) return 0;
    }
    char* c = (char*)we;
    char* ce = (char*)p + n;
    while (c != ce) {
        if (*c++ != 0) return 0;
    }
    return 1;
}

// NONMATCHING: 96.3% sign and digit register allocation differs (logic verified)
void STD_itoa(char* buf, long v, unsigned long base) {
    long neg = 0;
    char* p = buf;
    if (v < 0) {
        neg = 1;
        v = -v;
    }
    do {
        char d = (char)((unsigned long)v % base);
        v = (long)((unsigned long)v / base);
        if (d > 9) {
            *p++ = (char)(d + 0x37);
        } else {
            *p++ = (char)(d + 0x30);
        }
    } while (v > 0);
    if (neg) {
        *p++ = '-';
    }
    *p = 0;
    p--;
    while ((unsigned long)p > (unsigned long)buf) {
        char t = *buf;
        *buf++ = *p;
        *p-- = t;
    }
}

// NONMATCHING: 93.4% reverse-loop compare and register allocation differ (logic verified)
void STD_uitoa(char* buf, unsigned long v, unsigned long base) {
    char* p = buf;
    do {
        char d = (char)(v % base);
        v = v / base;
        if (d > 9) {
            *p++ = (char)(d + 0x37);
        } else {
            *p++ = (char)(d + 0x30);
        }
    } while (v != 0);
    *p = 0;
    p--;
    while ((unsigned long)p > (unsigned long)buf) {
        char t = *buf;
        *buf++ = *p;
        *p-- = t;
    }
}

// NONMATCHING: 90.7% sign-character register allocation differs (logic verified)
long STD_atoi(const char* s) {
    char first = *s;
    const char* p = s + 1;
    char c = first;
    if (c == '-' || c == '+') {
        c = *p++;
    }
    long acc = 0;
    while ((unsigned char)(c - 0x30) <= 9) {
        acc = acc * 10 + c - 0x30;
        c = *p++;
    }
    return first == '-' ? -acc : acc;
}

// NONMATCHING: 96.6% loop test/body layout differs; 4 bytes larger (logic verified)
long STD_atox(const char* s) {
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s += 2;
    char c = *s++;
    unsigned long acc = 0;
    while ((unsigned char)(c - 0x30) <= 9 || (unsigned char)(c - 0x61) <= 5 || (unsigned char)(c - 0x41) <= 5) {
        if ((unsigned char)(c - 0x30) <= 9) {
            acc = (acc << 4) + c - 0x30;
        } else {
            unsigned long t = (acc << 4) + c;
            acc = t - 0x37;
            if ((unsigned char)(c - 0x61) <= 25) acc = t - 0x57;
        }
        c = *s++;
    }
    return (long)acc;
}

char STD_toupper(char c) {
    if ((unsigned char)(c - 0x61) <= 25) return c - 0x20;
    return c;
}

unsigned short STD_toupperW(unsigned short c) {
    if ((unsigned long)c - 0x61 <= 25) return c - 0x20;
    return c;
}

extern "C" char* fn_8003C0BC(const char* s, char c) {
    return strchr(s, c);
}

unsigned short* STD_wcschr(const unsigned short* s, unsigned short c) {
    while (*s != 0 && *s != c) s++;
    return *s != 0 ? (unsigned short*)s : 0;
}

extern "C" char* fn_8003C0F4(const char* s, char c) {
    return strrchr(s, c);
}

extern "C" unsigned long fn_8003C0FC(const char* s) {
    return strlen(s);
}

extern "C" unsigned long fn_8003C100(const unsigned short* s) {
    if (!s) return 0;
    unsigned long n = 0;
    while (*s != 0) {
        s++;
        n++;
    }
    return n;
}

extern "C" char* fn_8003C134(char* d, const char* s) {
    return strcpy(d, s);
}

void STD_wcscpy(unsigned short* d, const unsigned short* s) {
    while (*s != 0) {
        *d++ = *s++;
    }
    *d = 0;
}

extern "C" void fn_8003C164(char* d, const char* s, unsigned long n) {
    strncpy(d, s, n - 1);
    d[n - 1] = 0;
}

// Wide to narrow copy of at most n-1 characters, always zero-terminated (no write when n == 0).
extern "C" void fn_8003C1A4(char* d, const unsigned short* s, unsigned long n) {
    if (n == 0) return;
    while (*s != 0 && --n != 0) {
        *d++ = (char)*s++;
    }
    *d = 0;
}
