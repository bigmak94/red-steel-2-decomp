// IO (BIG file / buffered stream reader, "Priv_Read*") engine functions, 0x8002CC1C-0x8002E0D0.
// Cursor = void** (the read pointer of the stream). lbl_8054DC34 is the reader mode: 0 = read straight from
// the cursor memory (little-endian values, byte-swapped with lhbrx/lwbrx), non-zero = fn_8002CA14 copies
// the bytes out of the live buffer. A NULL destination only skips (advances the cursor, or fn_8002C82C for
// the buffered mode). Mode 1 with lbl_8054DC34 > 1 and mode 3 with lbl_8054DC34 == 3 are no-ops.
#include "LyN/lyn.h"

struct MTH_tt_Vector4 { float x, y, z, w; };           // (R4 signature type; not in lyn.h yet)
struct MTH_tt_Quaternion { float x, y, z, w; };        // same layout as Vector4

extern unsigned long lbl_8054DC34;                     // reader mode (4 bytes)

extern "C" void fn_8002CA14(void* dst, unsigned long size);          // buffered copy of size bytes
extern "C" void fn_8002C82C(long size);                              // buffered skip of size bytes
extern "C" unsigned char fn_8002C964(void** cur, unsigned char mode, const char* name);   // read one byte
extern "C" unsigned long fn_8002CCDC(void** cur, unsigned char mode, const char* name, const char* type);

extern "C" unsigned short fn_8002CC1C(void** cur, unsigned char mode, const char* name) {
    unsigned short v = 0;
    unsigned short tmp;
    if (mode == 1) {
        long f = 0;
        if (lbl_8054DC34 > 1) {
            f = 1;
        }
        if (f != 0) {
            return 0;
        }
    }
    if (mode == 3 && lbl_8054DC34 == 3) {
        return 0;
    }
    if (lbl_8054DC34 != 0) {
        fn_8002CA14(&v, 2);
    } else if (cur != 0) {
        unsigned short* p = (unsigned short*)*cur;
        v = *p;
        *cur = (char*)p + 2;
    }
    tmp = v;
    return __lhbrx(&tmp, 0);
}

extern "C" unsigned long fn_8002CCDC(void** cur, unsigned char mode, const char* name, const char* type) {
    unsigned long v = 0;
    unsigned long tmp;
    if (mode == 1) {
        long f = 0;
        if (lbl_8054DC34 > 1) {
            f = 1;
        }
        if (f != 0) {
            return 0;
        }
    }
    if (mode == 3 && lbl_8054DC34 == 3) {
        return 0;
    }
    if (lbl_8054DC34 != 0) {
        fn_8002CA14(&v, 4);
    } else if (cur != 0) {
        unsigned long* p = (unsigned long*)*cur;
        v = *p;
        *cur = (char*)p + 4;
    }
    tmp = v;
    return __lwbrx(&tmp, 0);
}

extern "C" long fn_8002CD98(void** cur, unsigned char mode, const char* name) {
    unsigned long v = 0;
    unsigned long tmp;
    if (mode == 1) {
        long f = 0;
        if (lbl_8054DC34 > 1) {
            f = 1;
        }
        if (f != 0) {
            return 0;
        }
    }
    if (mode == 3 && lbl_8054DC34 == 3) {
        return 0;
    }
    if (lbl_8054DC34 != 0) {
        fn_8002CA14(&v, 4);
    } else if (cur != 0) {
        unsigned long* p = (unsigned long*)*cur;
        v = *p;
        *cur = (char*)p + 4;
    }
    tmp = v;
    return (long)__lwbrx(&tmp, 0);
}

extern "C" float fn_8002CE54(void** cur, unsigned char mode, const char* name) {
    unsigned long v = fn_8002CCDC(cur, mode, name, "float");
    return *(float*)&v;
}

// Skip of n bytes for a NULL destination (shared shape of the Priv_Read* skip branch). Mode 1 and 3 are the
// exceptions above; every other mode skips through fn_8002C82C (buffered reader) or advances the cursor.
#define PRIV_SKIP_N(cur, mode, n) \
    if (lbl_8054DC34 != 0) { \
        switch (mode) { \
        case 1: { \
            long f = 0; \
            if (lbl_8054DC34 > 1) { \
                f = 1; \
            } \
            if (f == 0) { \
                goto priv_skip_n; \
            } \
            return; \
        } \
        case 3: \
            if (lbl_8054DC34 == 3) { \
                return; \
            } \
        default: \
        priv_skip_n: \
            fn_8002C82C(n); \
            return; \
        } \
    } else { \
        *(cur) = (char*)*(cur) + (n); \
    }

extern "C" void fn_8002CE84(MTH_tt_Vector3* dst, void** cur, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, 12);
    } else {
        unsigned long bx, by, bz;
        bx = fn_8002CCDC(cur, mode, 0, "float");
        dst->x = *(float*)&bx;
        by = fn_8002CCDC(cur, mode, 0, "float");
        dst->y = *(float*)&by;
        bz = fn_8002CCDC(cur, mode, 0, "float");
        dst->z = *(float*)&bz;
    }
}

extern "C" void fn_8002CF88(MTH_tt_Vector4* dst, void** cur, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, 16);
    } else {
        unsigned long bx, by, bz, bw;
        bx = fn_8002CCDC(cur, mode, 0, "float");
        dst->x = *(float*)&bx;
        by = fn_8002CCDC(cur, mode, 0, "float");
        dst->y = *(float*)&by;
        bz = fn_8002CCDC(cur, mode, 0, "float");
        dst->z = *(float*)&bz;
        bw = fn_8002CCDC(cur, mode, 0, "float");
        dst->w = *(float*)&bw;
    }
}

extern "C" void fn_8002D0AC(MTH_tt_Quaternion* dst, void** cur, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, 16);
    } else {
        unsigned long bx, by, bz, bw;
        bx = fn_8002CCDC(cur, mode, 0, "float");
        dst->x = *(float*)&bx;
        by = fn_8002CCDC(cur, mode, 0, "float");
        dst->y = *(float*)&by;
        bz = fn_8002CCDC(cur, mode, 0, "float");
        dst->z = *(float*)&bz;
        bw = fn_8002CCDC(cur, mode, 0, "float");
        dst->w = *(float*)&bw;
    }
}

struct MTH_tt_Matrix33 { float m[3][3]; };                  // (not in lyn.h yet)
struct BIG_tt_Ref_ { unsigned long w[3]; };                 // 12-byte BIG file reference (3 words)
struct MTH_tt_TrMatrix {                                    // 0x90 bytes
    float m[4][4];                                          // +0x00 (read by Priv_Readm44)
    float m2[4][4];                                         // +0x40 (read by Priv_Readm44)
    MTH_tt_Vector3 pos;                                     // +0x80 (read by Priv_Readv3)
    unsigned long flags;                                    // +0x8C (Priv_Readu32)
};

// One float read (32-bit, byte-swapped by fn_8002CCDC) into a float lvalue.
#define PRIV_READF_TO(lv)                                   \
    {                                                       \
        unsigned long b_ = fn_8002CCDC(cur, mode, 0, "float"); \
        lv = *(float*)&b_;                                  \
    }

extern "C" void fn_8002D2B8(MTH_tt_Matrix44* dst, void** cur, unsigned char mode, const char* name);

extern "C" void fn_8002D1D0(MTH_tt_TrMatrix* dst, void** cur, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, 0x90);
    } else {
        fn_8002D2B8((MTH_tt_Matrix44*)&dst->m[0][0], cur, mode, 0);
        fn_8002D2B8((MTH_tt_Matrix44*)&dst->m2[0][0], cur, mode, 0);
        fn_8002CE84(&dst->pos, cur, mode, 0);
        dst->flags = fn_8002CCDC(cur, mode, 0, 0);
    }
}

extern "C" void fn_8002D2B8(MTH_tt_Matrix44* dst, void** cur, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, 0x40);
    } else {
        float* f = &dst->m[0][0];
        PRIV_READF_TO(f[0]);
        PRIV_READF_TO(f[1]);
        PRIV_READF_TO(f[2]);
        PRIV_READF_TO(f[3]);
        PRIV_READF_TO(f[4]);
        PRIV_READF_TO(f[5]);
        PRIV_READF_TO(f[6]);
        PRIV_READF_TO(f[7]);
        PRIV_READF_TO(f[8]);
        PRIV_READF_TO(f[9]);
        PRIV_READF_TO(f[10]);
        PRIV_READF_TO(f[11]);
        PRIV_READF_TO(f[12]);
        PRIV_READF_TO(f[13]);
        PRIV_READF_TO(f[14]);
        PRIV_READF_TO(f[15]);
    }
}

extern "C" void fn_8002D55C(MTH_tt_Matrix33* dst, void** cur, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, 0x24);
    } else {
        float* f = &dst->m[0][0];
        PRIV_READF_TO(f[0]);
        PRIV_READF_TO(f[1]);
        PRIV_READF_TO(f[2]);
        PRIV_READF_TO(f[3]);
        PRIV_READF_TO(f[4]);
        PRIV_READF_TO(f[5]);
        PRIV_READF_TO(f[6]);
        PRIV_READF_TO(f[7]);
        PRIV_READF_TO(f[8]);
    }
}

// Copy `size` bytes: 32-bit words byte-reversed back into memory (raw byte copy), then single bytes.
extern "C" void fn_8002D720(unsigned char* dst, void** cur, long size, unsigned char mode, const char* name) {
    long i = 0;
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, size);
    } else {
        for (; i < size - 4; i += 4) {
            unsigned long w = fn_8002CCDC(cur, mode, 0, 0);
            __stwbrx(w, dst, i);
        }
        {
            unsigned char* p = dst + i;
            while (i < size) {
                *p = fn_8002C964(cur, mode, 0);
                i++;
                p++;
            }
        }
    }
}

extern "C" void fn_8002D81C(unsigned char* dst, void** cur, long size, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, size);
    } else {
        long n = size;
        while (n != 0) {
            *dst = fn_8002C964(cur, mode, 0);
            dst++;
            n--;
        }
    }
}

extern "C" void fn_8002D8E4(unsigned short* dst, void** cur, long count, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, count * 2);
    } else {
        long i;
        for (i = 0; i < count; i++) {
            dst[i] = fn_8002CC1C(cur, mode, 0);
        }
    }
}

extern "C" void fn_8002D9B8(unsigned long* dst, void** cur, long count, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, count * 4);
    } else {
        long i;
        for (i = 0; i < count; i++) {
            dst[i] = fn_8002CCDC(cur, mode, 0, 0);
        }
    }
}

extern "C" void fn_8002DA90(float* dst, void** cur, long count, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, count * 4);
    } else {
        long i;
        for (i = 0; i < count; i++) {
            unsigned long b = fn_8002CCDC(cur, mode, 0, "float");
            dst[i] = *(float*)&b;
        }
    }
}

extern "C" void fn_8002DB78(MTH_tt_Vector3* dst, void** cur, long count, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, count * 12);
    } else {
        long i;
        for (i = 0; i < count; i++) {
            fn_8002CE84(dst + i, cur, mode, 0);
        }
    }
}

void Priv_ReadDOEu8(unsigned char* dst, void** cur, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, 1);
    } else {
        *dst = fn_8002C964(cur, mode, 0);
    }
}

void Priv_ReadDOEu16(unsigned short* dst, void** cur, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, 2);
    } else {
        *dst = fn_8002CC1C(cur, mode, 0);
    }
}

extern "C" void fn_8002DD9C(unsigned long* dst, void** cur, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, 4);
    } else {
        *dst = fn_8002CCDC(cur, mode, 0, 0);
    }
}

void Priv_ReadDOEi32(unsigned long* dst, void** cur, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, 4);
    } else {
        *dst = fn_8002CD98(cur, mode, name);
    }
}

void Priv_ReadDOEf32(float* dst, void** cur, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, 4);
    } else {
        unsigned long b = fn_8002CCDC(cur, mode, 0, "float");
        *dst = *(float*)&b;
    }
}

void Priv_Readref(BIG_tt_Ref_* dst, void** cur, unsigned char mode, const char* name) {
    if (dst == 0) {
        PRIV_SKIP_N(cur, mode, 0xC);
    } else {
        dst->w[0] = fn_8002CCDC(cur, mode, 0, 0);
        dst->w[1] = fn_8002CCDC(cur, mode, 0, 0);
        dst->w[2] = fn_8002CCDC(cur, mode, 0, 0);
    }
}

// Global table of words (lbl_804A57B4) owned by this unit: TOOvector<T,U,N> = data, count, max (12 bytes),
// storage from the K3D heap. Its construction plus __register_global_object(dtor) is the unit's static
// initializer __sinit_\BIG_read_buffer_cpp (0x8002E088); the ctor/dtor instances follow it at 0x8002E0D0/E4.
// NOTE: `check` scores the compiler's initializer (named __sinit_\IO_8002CC1C_cpp here) against the target
// __sinit_\BIG_read_buffer_cpp through tools/sinit_map.json: 99.4%, instruction-for-instruction identical; the only
// difference is the NAME of the compiler-made destructor-chain record (the dso handle: @895 here, lbl_804A57A8 in
// the target). With that one name applied to the target object the sinit is 100% exact (checked on a patched copy).
// [OK] __ct__18TOOvector<Ul,Ul,0>Fv, [OK] __dt__18TOOvector<Ul,Ul,0>Fv.
extern char lbl_804A807C[0x480];                      // K3D heap manager
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // heap realloc
extern "C" void fn_800403C4(void* heap, void* p);                        // heap free

template <class T, class U, int N>
class TOOvector {
public:
    TOOvector() {
        data = 0;
        count = 0;
        max = 0;
    }
    ~TOOvector();
    bool SetMaxSize(U n);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    T* data;                           // +0x00
    U count;                           // +0x04
    U max;                             // +0x08
};

template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

TOOvector<unsigned long, unsigned long, 0> lbl_804A57B4;
