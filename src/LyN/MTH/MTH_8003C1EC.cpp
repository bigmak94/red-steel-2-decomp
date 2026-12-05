// MTH / STD string helpers (main.dol 0x8003C1EC-0x8003C908): wide and narrow copy, compare, format, hash.
#include "LyN/lyn.h"

// CodeWarrior va_list (MSL stdarg.h layout) filled by the __builtin_va_info intrinsic.
struct STD_va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char* input_arg_area;
    char* reg_save_area;
};
typedef STD_va_list_struct STD_va_list[1];

extern "C" char* strcpy(char* d, const char* s);
extern "C" unsigned long strlen(const char* s);
extern "C" char* strncat(char* d, const char* s, unsigned long n);
extern "C" int vsprintf(char* s, const char* fmt, STD_va_list_struct* ap);
extern "C" int fn_802B3BF8(unsigned short* dst, unsigned long n, const unsigned short* fmt, STD_va_list_struct* ap);
extern "C" unsigned long fn_8003C100(const unsigned short* s);     // wide strlen
extern "C" void fn_800403C4(void* heap, void* p);                  // heap free
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);  // heap realloc
char STD_toupper(char c);
unsigned short STD_toupperW(unsigned short c);

extern char lbl_804A807C[0x480];                 // engine heap
extern unsigned long lbl_804A7B40[256];          // CRC-32 table
extern unsigned long lbl_8054D100;               // CRC table initialised flag
extern unsigned short* lbl_8054DCD0;             // wide conversion buffer
extern unsigned long lbl_8054DCD8;               // its capacity (characters)
extern char* lbl_8054DCD4;                       // narrow conversion buffer
extern unsigned long lbl_8054DCDC;               // its capacity (bytes)

void STD_wcsncpy(unsigned short* d, const unsigned short* s, unsigned long n) {
    if (n == 0) return;
    while (*s != 0 && --n != 0) {
        *d++ = *s++;
    }
    *d = 0;
}

void STD_strcat(char* d, const char* s) {
    strcpy(d + strlen(d), s);
}

extern "C" char* fn_8003C26C(char* d, const char* s, unsigned long n) {
    return strncat(d, s, n);
}

int STD_strcmpi(const char* a, const char* b) {
    char ca, cb;
    for (;;) {
        ca = STD_toupper(*a++);
        cb = STD_toupper(*b++);
        if (ca == 0 || ca != cb) break;
    }
    return ca - cb;
}

int STD_wcscmpi(const unsigned short* a, const char* b) {
    unsigned short ca;
    char cb;
    for (;;) {
        ca = STD_toupperW(*a++);
        cb = STD_toupper(*b++);
        if (ca == 0 || ca != (unsigned short)cb) break;
    }
    return ca - (unsigned short)cb;
}

int STD_strncmp(const char* a, const char* b, int n) {
    if (n == 0) return 0;
    while (--n != 0 && *a != 0 && *a == *b) {
        a++;
        b++;
    }
    return *a - *b;
}

// NONMATCHING: 96% loop-exit compare order and register allocation differ (logic verified)
int STD_strncmpi(const char* a, const char* b, int n) {
    if (n == 0) return 0;
    char cb;
    while (--n != 0 && *a != 0 && (cb = STD_toupper(*b), STD_toupper(*a) == cb)) {
        a++;
        b++;
    }
    int ca = STD_toupper(*a);
    return ca - STD_toupper(*b);
}

int STD_strcmp(const char* a, const char* b) {
    signed char c1, c2;
    for (;;) {
        c1 = *a++;
        c2 = *b++;
        if (c1 != 0 && c1 == c2) continue;
        break;
    }
    return c1 - c2;
}

int STD_wcscmp(const unsigned short* a, const char* b) {
    unsigned short ca;
    signed char cb;
    for (;;) {
        ca = *a++;
        cb = *b++;
        if (ca != 0 && ca == (unsigned short)cb) continue;
        break;
    }
    return ca - (unsigned short)cb;
}

// Case-insensitive substring search: returns the first match of sub in s, or 0.
// NONMATCHING: 62% outer/inner loop layout and register assignment differ (logic verified)
extern "C" char* fn_8003C4D4(const char* s, const char* sub) {
    const char* p = s;
    const char* q = sub;
    const char* a = s;
    const char* b = sub;
    while (*p != 0) {
        a = p;
        b = q;
        for (;;) {
            char hc = STD_toupper(*a);
            char nc = STD_toupper(*b);
            if (*b == 0) return (char*)p;
            if (nc != hc) break;
            a++;
            b++;
        }
        p++;
    }
    return 0;
}

extern "C" int fn_8003C590(char* buf, const char* fmt, ...) {
    STD_va_list ap;
    __builtin_va_info(&ap);
    return vsprintf(buf, fmt, ap);
}

extern "C" int fn_8003C61C(unsigned short* buf, const unsigned short* fmt, ...) {
    STD_va_list ap;
    __builtin_va_info(&ap);
    return fn_802B3BF8(buf, -1, fmt, ap);
}

extern "C" void fn_8003C6B4() {
    if (lbl_8054DCD0 != 0) {
        fn_800403C4(lbl_804A807C, lbl_8054DCD0);
        lbl_8054DCD0 = 0;
    }
    if (lbl_8054DCD4 != 0) {
        fn_800403C4(lbl_804A807C, lbl_8054DCD4);
        lbl_8054DCD4 = 0;
    }
}

unsigned short* STD_strtowcs(const char* s) {
    if (s == 0) return 0;
    unsigned long n = strlen(s) + 1;
    if (lbl_8054DCD0 == 0 || n > lbl_8054DCD8) {
        lbl_8054DCD0 = (unsigned short*)fn_800404E8(lbl_804A807C, lbl_8054DCD0, n * 2);
        lbl_8054DCD8 = n;
    }
    for (unsigned long i = 0; i < n; i++) {
        lbl_8054DCD0[i] = (unsigned short)(signed char)s[i];
    }
    return lbl_8054DCD0;
}

char* STD_wcstostr(const unsigned short* s) {
    if (s == 0) return 0;
    unsigned long n = fn_8003C100(s) + 1;
    if (lbl_8054DCD4 == 0 || n > lbl_8054DCDC) {
        lbl_8054DCD4 = (char*)fn_800404E8(lbl_804A807C, lbl_8054DCD4, n);
        lbl_8054DCDC = n;
    }
    for (unsigned long i = 0; i < n; i++) {
        lbl_8054DCD4[i] = (char)s[i];
    }
    return lbl_8054DCD4;
}

// CRC-32 (reflected, poly 0xEDB88320, init and final xor 0xFFFFFFFF). The table is built on first use.
// NONMATCHING: 94% table-init and CRC loop register allocation differ (logic verified)
unsigned long STD_HashString(char* s) {
    if (s == 0) return 0;
    if (lbl_8054D100 != 0) {
        lbl_8054D100 = 0;
        for (int i = 0; i < 256; i++) {
            unsigned long c = i;
            for (int k = 0; k < 8; k++) {
                unsigned long bit = c & 1;
                c >>= 1;
                if (bit) c ^= 0xEDB88320;
            }
            lbl_804A7B40[i] = c;
        }
    }
    unsigned long crc = 0xFFFFFFFF;
    char c;
    while ((c = *s++) != 0) {
        crc = (crc >> 8) ^ lbl_804A7B40[(crc ^ c) & 0xFF];
    }
    return crc ^ 0xFFFFFFFF;
}

// Reads the next variadic word/double from a CodeWarrior va_list: GPRs come from the register save area
// (4 bytes each), FPRs from the save area at offset 32 (8 bytes each); both spill to the overflow area.
static unsigned long STD_va_word(STD_va_list_struct* ap) {
    unsigned long v;
    if (ap->gpr < 8) {
        v = *(unsigned long*)(ap->reg_save_area + ap->gpr * 4);
        ap->gpr++;
    } else {
        v = *(unsigned long*)ap->input_arg_area;
        ap->input_arg_area += 4;
    }
    return v;
}

static double STD_va_double(STD_va_list_struct* ap) {
    double v;
    if (ap->fpr < 8) {
        v = *(double*)(ap->reg_save_area + 32 + ap->fpr * 8);
        ap->fpr++;
    } else {
        v = *(double*)ap->input_arg_area;
        ap->input_arg_area += 8;
    }
    return v;
}

extern "C" void fn_802AB9F8(char* d, const char* s, unsigned long n);   // memmove
extern "C" void fn_8003C164(char* d, const char* s, unsigned long n);
extern "C" int sprintf(char* s, const char* fmt, ...);
long STD_atoi(const char* s);
void STD_itoa(char* buf, long v, unsigned long base);
void STD_uitoa(char* buf, unsigned long v, unsigned long base);

// snprintf-like formatter (flags: width, leading 0, .precision for %f; %c %s %d %i %x %X %f; others copied).
// NONMATCHING: 73% custom va_list reads and format loop layout differ; logic follows the asm
extern "C" int fn_8003C908(char* buf, unsigned long n, const char* fmt, ...) {
    STD_va_list ap;
    __builtin_va_info(&ap);
    char* start = buf;
    char* out = buf;
    char* end = buf + n;
    char sp78[64];
    char spB8[64];
    while (*fmt != 0) {
        char c = *fmt++;
        if (c != '%') {
            *out++ = c;
            if (out < end) continue;
            break;
        }
        const char* spec = fmt;
        long width = 0;
        int zero = 0;
        if ((unsigned char)(*fmt - 0x30) <= 9) {
            if (*fmt == '0') zero = 1;
            width = STD_atoi(fmt);
            while ((unsigned char)(*fmt - 0x30) <= 9) fmt++;
        }
        char conv = *fmt++;
        switch (conv) {
        case 'c':
            *out = (char)STD_va_word(ap);
            if ((signed char)*out < 0x20) *out = '.';
            out++;
            if (out < end) continue;
            break;
        case 's': {
            const char* s = (const char*)STD_va_word(ap);
            while (s != 0 && *s != 0 && out < end) {
                *out++ = *s++;
            }
            if (out < end) continue;
            break;
        }
        case 'x':
        case 'X': {
            STD_uitoa(out, STD_va_word(ap), 16);
            long len = strlen(out);
            long vlen = len;
            if (width != 0) width -= len;
            if (width > 0) {
                long room = (end - out) - width;
                if (len > room) vlen = room;
                if (room > 0) fn_802AB9F8(out + width, out, room);
                for (;;) {
                    int last = (width == 0);
                    width -= 1;
                    if (last || !(out < end)) break;
                    *out++ = zero ? '0' : ' ';
                }
                if (out < end) out += vlen;
            } else {
                out += vlen;
            }
            if (out < end) continue;
            break;
        }
        case 'i':
        case 'd': {
            STD_itoa(spB8, (long)STD_va_word(ap), 10);
            long len = strlen(spB8);
            if (width != 0) width -= len;
            if (width > 0) {
                for (;;) {
                    int last = (width == 0);
                    width -= 1;
                    if (last || !(out < end)) break;
                    *out++ = zero ? '0' : ' ';
                }
            }
            fn_8003C164(out, spB8, end - out);
            out += len;
            if (out < end) continue;
            break;
        }
        case 'f': {
            sprintf(spB8, "%f", (double)(float)STD_va_double(ap));
            long len = strlen(spB8);
            if (width != 0) width -= len;
            if (width > 0) {
                for (;;) {
                    int last = (width == 0);
                    width -= 1;
                    if (last || !(out < end)) break;
                    *out++ = ' ';
                }
            }
            fn_8003C164(out, spB8, end - out);
            out += len;
            if (out < end) continue;
            break;
        }
        case '.': {
            long prec = 0;
            for (;;) {
                char d = *fmt;
                if ((unsigned char)(d - 0x30) > 9) break;
                fmt++;
                prec = (d + prec * 10) - 0x30;
            }
            if (*fmt != 'f') continue;
            fmt++;
            sprintf(sp78, "%%.%df", (int)prec);
            sprintf(spB8, sp78, (double)(float)STD_va_double(ap));
            long len = strlen(spB8);
            if (width != 0) width -= len;
            if (width > 0) {
                for (;;) {
                    int last = (width == 0);
                    width -= 1;
                    if (last || !(out < end)) break;
                    *out++ = ' ';
                }
            }
            fn_8003C164(out, spB8, end - out);
            out += len;
            if (out < end) continue;
            break;
        }
        default:
            while (spec != fmt && out < end) {
                *out++ = *spec++;
            }
            if (out < end) continue;
            break;
        }
        break;
    }
    if (*fmt != 0) return -1;
    if (end != out) *out = 0;
    return (int)(out - start);
}
