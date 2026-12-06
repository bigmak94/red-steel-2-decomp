// Ubisoft Wii system layer: NAND save/banner helpers (unnamed). Packet D0556, 0x8038B13C-0x8038B718.
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

class RVL_GameName {
public:
    static char* pszGetGameNandBannerComment();
    static char* pszGetGameNandBannerTitle();
};

extern "C" {
double ceil(double);
int sprintf(char*, const char*, ...);
void* memset(void*, int, unsigned long);
long fn_80388584(const char*, unsigned long*);
long fn_803890A8(long, long, unsigned long*);
long fn_803891EC(const char*, long*);
long fn_803892B8(const char*);
char* fn_8003C0BC(const char*, int);
void fn_8003C26C(char*, const char*, unsigned long);
void fn_80388454(char*);
long fn_80388460(void*, char*, char*, unsigned char);
long fn_803886E4(long, long, unsigned long, long);
long fn_80388720(long, long, unsigned long, long);
long fn_8038874C(long*);
long fn_80388C2C(long, long, long, long);
long fn_80388FA4(long);
}
char* STD_strcat(char*, const char*);

extern double lbl_80550DC0;
extern double lbl_8054F058;
extern char lbl_80446D70[];
extern float lbl_8054F280;
extern float lbl_8054F8A0;
extern char lbl_80550DC8;
extern char lbl_804A8028[0x48];
extern long lbl_8054D7C8;
extern char lbl_804A0ED0[0xA0];

struct NandEntry {
    long status;                    // 0x00: last result (written by most helpers)
    char dir[0x64];                 // 0x04: directory string, "%s/banner.bin" base
    unsigned char f68;              // 0x68
    char pad69[0x1F];
    unsigned char f88;              // 0x88
    unsigned char pad89[3];
    void* p8c;                      // 0x8C
    unsigned char f90;              // 0x90
    unsigned char f91;              // 0x91
};

// NONE OF THE BLOCK COUNTS BELOW ARE CONFIRMED BY A LINK: they compute ceil(size / 16384) (NAND block) and
// ceil(size / 131072) (NAND sector).
// NONMATCHING: 91.5% float subtract rounding (frsp) and operand order
extern "C" long fn_8038B13C(void* unused, unsigned long n) {
    union { unsigned long w[2]; double d; } u;
    u.w[1] = n;
    u.w[0] = 0x43300000;
    float q = u.d - lbl_8054F058;
    return (long)(float)ceil(q / lbl_8054F280);
}

// NONMATCHING: 91.5% float subtract rounding (frsp) and operand order
extern "C" long fn_8038B18C(void* unused, unsigned long n) {
    union { unsigned long w[2]; double d; } u;
    u.w[1] = n;
    u.w[0] = 0x43300000;
    float q = u.d - lbl_8054F058;
    return (long)(float)ceil(q / lbl_8054F8A0);
}

extern "C" long fn_8038B1DC(long* out, const char* path) {
    unsigned long tmp;
    long r = fn_80388584(path, &tmp);
    *out = r;
    if (r != 0) {
        return 0;
    }
    return tmp != 0;
}

// NONMATCHING: 97.6% early-return branch layout (beq + b to epilogue)
extern "C" void fn_8038B230(NandEntry* self, long a, long b) {
    char buf[0x80];
    unsigned long out;
    unsigned long tmp;
    long r;
    sprintf(buf, lbl_80446D70, self->dir);
    r = fn_80388584(buf, &tmp);
    self->status = r;
    if (r == 0) {
        if (tmp != 0) {
            long k = ((long)((long)(float)ceil(lbl_80550DC0) << 14)) / 16384;
            b -= 1;
            a -= k;
        }
        self->status = fn_803890A8(a, b, &out);
    }
}

// NONMATCHING: 92.1% stack slot order and loop layout
extern "C" void fn_8038B2E8(long* out, unsigned long size) {
    long st = 1;
    unsigned long o;
    char buf[0x40];
    union { unsigned long w[2]; double d; } u;
    long count = 0;
    char* base = lbl_804A8028;
    if (base[4] != 0) {
        const char* p = base + 4;
        fn_80388454(buf);
        char* s;
        while ((s = fn_8003C0BC(p, '/')) != 0) {
            STD_strcat(buf, &lbl_80550DC8);
            fn_8003C26C(buf, p, (unsigned long)(s - p));
            long r = fn_803891EC(buf, &st);
            *out = r;
            if (r != 0) {
                return;
            }
            if (st == 0) {
                count++;
            }
            p = s + 1;
        }
        STD_strcat(buf, &lbl_80550DC8);
        STD_strcat(buf, p);
        long r = fn_803891EC(buf, &st);
        *out = r;
        if (r != 0) {
            return;
        }
        if (st == 0) {
            count++;
        }
    }
    u.w[1] = size;
    u.w[0] = 0x43300000;
    float q = u.d - lbl_8054F058;
    *out = fn_803890A8((long)(float)ceil(q / lbl_8054F280), count + 1, &o);
}

extern "C" long fn_8038B43C(long* p) {
    return *p;
}

extern "C" void fn_8038B444(long* p, long v) {
    *p = v;
}

// NONMATCHING: 94.9% store to status placed after the compare
extern "C" long fn_8038B44C(NandEntry* self) {
    char buf[0x80];
    unsigned long tmp;
    memset(buf, 0, 0x80);
    sprintf(buf, lbl_80446D70, self->dir);
    fn_80388584(buf, &tmp);
    if (tmp == 0) {
        char* comment = RVL_GameName::pszGetGameNandBannerComment();
        char* title = RVL_GameName::pszGetGameNandBannerTitle();
        return (self->status = fn_80388460(self->p8c, title, comment, self->f68)) == 0;
    }
    return 1;
}

extern "C" long fn_8038B4E8() {
    return lbl_8054D7C8 == 10;
}

// NONMATCHING: 89.5% store to *out scheduled after the compare
extern "C" long fn_8038B4FC(long* out, long a, long b, unsigned long n, long c) {
    return (*out = fn_803886E4(a, b, (n + 0x1f) & ~0x1fUL, c)) == 0;
}

// NONMATCHING: 89.5% store to *out scheduled after the compare
extern "C" long fn_8038B548(long* out, long a, long b, unsigned long n, long c) {
    long r = fn_80388720(a, b, (n + 0x1f) & ~0x1fUL, c);
    *out = r;
    return r == 0;
}

// NONMATCHING: 85.7% store to *out scheduled after the compare
extern "C" long fn_8038B594(long* out) {
    return (*out = fn_8038874C(out)) == 0;
}

// NONMATCHING: 88.9% store to *out scheduled after the compare
extern "C" long fn_8038B5CC(long* out, long a, long b, long c, long d) {
    long r = fn_80388C2C(a, b, c, d);
    *out = r;
    return r == 0;
}

// NONMATCHING: 86.7% store to *out scheduled after the compare
extern "C" long fn_8038B614(long* out, long a) {
    long r = fn_80388FA4(a);
    *out = r;
    return r == 0;
}

extern "C" long fn_8038B650(long* out, const char* path) {
    unsigned long tmp;
    long r = fn_803891EC(path, (long*)&tmp);
    *out = r;
    if (r != 0) {
        return 0;
    }
    if (tmp == 0) {
        r = fn_803892B8(path);
        *out = r;
        if (r != 0) {
            return 0;
        }
    }
    return 1;
}

extern "C" unsigned char fn_8038B6C8(NandEntry* self) {
    return self->f88;
}

extern "C" void fn_8038B6D0(NandEntry* self, unsigned char v) {
    self->f88 = v;
}

// NONMATCHING: 97.5% address arithmetic order (base + index, then offset)
extern "C" long fn_8038B6D8(void* unused, long i) {
    return *(unsigned long*)(lbl_804A0ED0 + ((unsigned long)i << 2) + 0x34) != 0;
}

extern "C" void fn_8038B6F8(NandEntry* self, unsigned char v) {
    self->f90 = v;
}

extern "C" unsigned char fn_8038B700(NandEntry* self) {
    return self->f90;
}

extern "C" void fn_8038B708(NandEntry* self, unsigned char v) {
    self->f91 = v;
}

extern "C" unsigned char fn_8038B710(NandEntry* self) {
    return self->f91;
}
