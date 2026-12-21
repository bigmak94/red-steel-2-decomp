// Ubisoft Wii system layer: NAND save/banner helpers (unnamed). Packet D0556, 0x8038B13C-0x8038B718.
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

class RVL_GameName {
public:
    static const char* pszGetGameName();
    static char* pszGetGameNandBannerTitle();
    static char* pszGetGameNandBannerComment();
    static void Init();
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

extern char lbl_804A8028[0x48];
extern long lbl_8054D7C8;
struct NcdTable { long h; long f4[6]; long f1C[6]; long f34[6]; long f4C[6]; };
extern NcdTable lbl_804A0ED0;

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

// NAND space is checked in 16 KiB blocks and 128 KiB units.
static const long kBlockSize = 16384;
static const long kBannerSize = 0xF0A0;

static inline long blocksForBytes(unsigned long size) {
    return (long)(float)ceil((float)size / kBlockSize);
}

extern "C" long fn_8038B13C(void* unused, unsigned long n) {
    return blocksForBytes(n);
}

extern "C" long fn_8038B18C(void* unused, unsigned long n) {
    return (long)(float)ceil((float)n / 131072.0f);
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

extern "C" long fn_8038B230(NandEntry* self, long blocks, long entries) {
    char buf[0x80];
    unsigned long out;
    unsigned long tmp;
    long r;
    sprintf(buf, "%s/banner.bin", self->dir);
    r = fn_80388584(buf, &tmp);
    self->status = r;
    if (r != 0) {
        return r;
    }
    if (tmp != 0) {
        // An existing banner already accounts for one directory entry and its storage.
        long bannerBytes = blocksForBytes(kBannerSize) * kBlockSize;
        entries--;
        blocks -= bannerBytes / kBlockSize;
    }
    self->status = fn_803890A8(blocks, entries, &out);
    return self->status;
}

extern "C" long fn_8038B2E8(long* out, unsigned long size) {
    unsigned long o;
    long st = 1;
    char buf[0x40];
    long count = 0;
    char* base = lbl_804A8028;
    if (base[4] != 0) {
        fn_80388454(buf);
        const char* p = base + 4;
        char* s;
        while ((s = fn_8003C0BC(p, '/')) != 0) {
            STD_strcat(buf, "/");
            fn_8003C26C(buf, p, (unsigned long)(s - p));
            long r = fn_803891EC(buf, &st);
            *out = r;
            if (r != 0) {
                return r;
            }
            if (st == 0) {
                count++;
            }
            p = s + 1;
        }
        STD_strcat(buf, "/");
        STD_strcat(buf, p);
        long r = fn_803891EC(buf, &st);
        *out = r;
        if (r != 0) {
            return r;
        }
        if (st == 0) {
            count++;
        }
    }
    *out = fn_803890A8(blocksForBytes(size), count + 1, &o);
    return *out;
}

extern "C" long fn_8038B43C(long* p) {
    return *p;
}

extern "C" void fn_8038B444(long* p, long v) {
    *p = v;
}

extern "C" bool fn_8038B44C(NandEntry* self) {
    char buf[0x80];
    unsigned long tmp;
    memset(buf, 0, 0x80);
    sprintf(buf, "%s/banner.bin", self->dir);
    fn_80388584(buf, &tmp);
    if (tmp == 0) {
        char* comment = RVL_GameName::pszGetGameNandBannerComment();
        char* title = RVL_GameName::pszGetGameNandBannerTitle();
        self->status = fn_80388460(self->p8c, title, comment, self->f68);
        return self->status == 0;
    }
    return true;
}

extern "C" long fn_8038B4E8() {
    return lbl_8054D7C8 == 10;
}

extern "C" bool fn_8038B4FC(long* out, long a, long b, unsigned long n, long c) {
    return (*out = fn_803886E4(a, b, (n + 0x1f) & ~0x1fUL, c)) == 0;
}

extern "C" bool fn_8038B548(long* out, long a, long b, unsigned long n, long c) {
    long r = fn_80388720(a, b, (n + 0x1f) & ~0x1fUL, c);
    *out = r;
    return r == 0;
}

extern "C" bool fn_8038B594(long* out) {
    return (*out = fn_8038874C(out)) == 0;
}

extern "C" bool fn_8038B5CC(long* out, long a, long b, long c, long d) {
    long r = fn_80388C2C(a, b, c, d);
    *out = r;
    return r == 0;
}

extern "C" bool fn_8038B614(long* out, long a) {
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

extern "C" long fn_8038B6D8(void* unused, long i) {
    return lbl_804A0ED0.f34[i] != 0;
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
