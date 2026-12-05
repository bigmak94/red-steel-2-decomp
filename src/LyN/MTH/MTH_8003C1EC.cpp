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

int STD_strncmpi(const char* a, const char* b, int n) {
    if (n == 0) return 0;
    while (--n != 0 && *a != 0 && STD_toupper(*a) == STD_toupper(*b)) {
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
extern "C" char* fn_8003C4D4(const char* s, const char* sub) {
    const char* p = s;
    const char* q = sub;
    while (*p != 0) {
        s = p;
        sub = q;
        while (STD_toupper(*sub) == STD_toupper(*s)) {
            if (*sub == 0) return (char*)p;
            sub++;
            s++;
        }
        if (*sub == 0) return (char*)p;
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
unsigned long STD_HashString(char* s) {
    if (s == 0) return 0;
    if (lbl_8054D100 != 0) {
        lbl_8054D100 = 0;
        unsigned long c;
        int i;
        for (i = 0; i < 256; i++) {
            c = i;
            for (int k = 0; k < 8; k++) {
                if (c & 1) c = (c >> 1) ^ 0xEDB88320;
                else c >>= 1;
            }
            lbl_804A7B40[i] = c;
        }
    }
    unsigned long crc = 0xFFFFFFFF;
    int c;
    while ((c = *s++) != 0) {
        crc = (crc >> 8) ^ lbl_804A7B40[(crc ^ c) & 0xFF];
    }
    return crc ^ 0xFFFFFFFF;
}

extern "C" void* __va_arg(STD_va_list_struct* ap, int type);       // MSL: 1 = integer/pointer, 3 = double
extern "C" void fn_802AB9F8(char* d, const char* s, unsigned long n);   // memmove
extern "C" void fn_8003C164(char* d, const char* s, unsigned long n);   // bounded strncpy, always terminated
extern "C" unsigned long fn_8003C0FC(const char* s);                   // strlen wrapper
extern "C" int sprintf(char* s, const char* fmt, ...);
long STD_atoi(const char* s);
void STD_itoa(char* buf, long v, unsigned long base);
void STD_uitoa(char* buf, unsigned long v, unsigned long base);

// snprintf-like formatter: optional width (leading 0 = zero padding, %x/%X/%d/%i only), .precision for %f;
// %c %s %d %i %x %X %f; anything else is copied verbatim. Returns -1 when the buffer filled before the
// end of the format. Note: %c reads the FIRST byte of the int slot (va_arg(ap, char) on big-endian),
// i.e. the high byte, so it nearly always prints '.' (engine bug kept as is).
extern "C" int fn_8003C908(char* buf, unsigned long n, const char* fmt, ...) {
    STD_va_list ap;
    char tmp[64];
    char fmtbuf[64];
    const char* spec;
    long width;
    long zero;
    char* end;
    char* start;
    __builtin_va_info(&ap);
    start = buf;
    end = buf + n;
    while (*fmt != 0) {
        char c = *fmt++;
        if (c != '%') {
            *buf++ = c;
            if (buf >= end) goto done;
            continue;
        }
        spec = fmt;
        width = 0;
        zero = 0;
        if ((unsigned char)(*fmt - '0') <= 9) {
            if (*fmt == '0') zero = 1;
            width = STD_atoi(fmt);
            while (*fmt >= '0' && *fmt <= '9') fmt++;
        }
        switch (*fmt++) {
        case 'c':
            *buf = *(char*)__va_arg(ap, 1);
            if (*buf < 0x20) *buf = '.';
            buf++;
            if (buf >= end) goto done;
            continue;
        case 's': {
            char* s = *(char**)__va_arg(ap, 1);
            while (s != 0 && *s != 0 && buf < end) {
                *buf++ = *s++;
            }
            if (buf >= end) goto done;
            continue;
        }
        case 'x':
        case 'X': {
            STD_uitoa(buf, *(unsigned long*)__va_arg(ap, 1), 16);
            long len = fn_8003C0FC(buf);
            long vlen = len;
            if (width != 0) width -= len;
            if (width > 0) {
                long room = (end - buf) - width;
                if (len > room) vlen = room;
                if (room > 0) fn_802AB9F8(buf + width, buf, room);
                while (width-- != 0 && buf < end) {
                    *buf++ = zero ? '0' : ' ';
                }
                if (buf >= end) goto done;
            }
            buf += vlen;
            if (buf >= end) goto done;
            continue;
        }
        case 'i':
        case 'd': {
            STD_itoa(tmp, *(long*)__va_arg(ap, 1), 10);
            long len = fn_8003C0FC(tmp);
            if (width != 0) width -= len;
            if (width > 0) {
                while (width-- != 0 && buf < end) {
                    *buf++ = zero ? '0' : ' ';
                }
            }
            fn_8003C164(buf, tmp, end - buf);
            buf += len;
            if (buf >= end) goto done;
            continue;
        }
        case 'f': {
            float f = *(double*)__va_arg(ap, 3);
            sprintf(tmp, "%f", f);
            long len = fn_8003C0FC(tmp);
            if (width != 0) width -= len;
            if (width > 0) {
                while (width-- != 0 && buf < end) {
                    *buf++ = ' ';
                }
            }
            fn_8003C164(buf, tmp, end - buf);
            buf += len;
            if (buf >= end) goto done;
            continue;
        }
        case '.': {
            long prec = 0;
            while ((unsigned char)(*fmt - '0') <= 9) {
                long d = *fmt++ + prec * 10;
                prec = d - '0';
            }
            if (*fmt != 'f') continue;
            fmt++;
            float f = *(double*)__va_arg(ap, 3);
            sprintf(fmtbuf, "%%.%df", prec);
            sprintf(tmp, fmtbuf, f);
            long len = fn_8003C0FC(tmp);
            if (width != 0) width -= len;
            if (width > 0) {
                while (width-- != 0 && buf < end) {
                    *buf++ = ' ';
                }
            }
            fn_8003C164(buf, tmp, end - buf);
            buf += len;
            if (buf >= end) goto done;
            continue;
        }
        default:
            while (spec != fmt && buf < end) {
                *buf++ = *spec++;
            }
            if (buf >= end) goto done;
            continue;
        }
    }
done:
    if (*fmt != 0) return -1;
    if (end != buf) *buf = 0;
    return buf - start;
}
