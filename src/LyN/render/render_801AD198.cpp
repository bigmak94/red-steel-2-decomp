// Render-side LRP records and the render-state push/pop helpers, 0x801AD198-0x801ADEF8.
// Records are 0x38 bytes at self + idx*0x38, the key (OBJ*) at +0x54 (see render_801ADEF8.cpp), flags at +0x88.
// The context handle stack lives at lbl_8054DDF0 + 0x2380C (cur) / + 0x23810 (next); a handle with bit 0 set is
// resolved through fn_80076DE4 first (same scheme as CAM_800B5698 and PNP_RESOLVE_CUR).
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct UNI_ { char pad0[0xc]; char* p0c; };
struct CTX_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };

extern void* lbl_8054DD84;                       // universe
extern void* lbl_8054DDF0;                       // render context (handle stack)
extern char lbl_804A807C[0x480];                 // heap manager
extern char* lbl_8054DE18;                       // VM stack data
extern void* lbl_8054DE1C;                       // VM pointer stack
extern unsigned long lbl_8054DE20;               // VM stack byte offset
extern unsigned long lbl_8054DE24;               // VM pointer stack count
extern MTH_tt_Vector3 lbl_80428570;              // zero vector
extern MTH_tt_Vector3 lbl_8042857C;              // gravity-like constant vector
extern unsigned long lbl_8044EC50[3];            // default record triple
extern unsigned long lbl_8042DF28[3];            // zero triple (12 bytes)

extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" void* fn_80090490();                  // VM pop (OBJ*)
extern "C" long fn_8007E2C0();                   // VM pop (long)
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_801ACEB0(long flag);
extern "C" void fn_801AE498(void* self);
extern "C" void fn_802A5A10(void* self);
extern "C" void fn_801ADEF8(void* self, void* key, long* p);
extern "C" void ShapeAdd__3DYNFUlUl(void* dyn, unsigned long a, unsigned long b);
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" float fn_8002CE54(void** cur, long kind, long a);
extern "C" unsigned long fn_8002CCDC(void** cur, long kind, long a, long b);
extern "C" void fn_8002CE84(MTH_tt_Vector3* dst, void** cur, long kind, long flags);
extern "C" unsigned short fn_8002CC1C(void** cur, long kind, long flags);
extern "C" void fn_801AD448(char* self, void* key, MTH_tt_Vector3* out);
extern "C" void fn_801ADA88(char* self);
extern "C" long fn_801ADD10(char* self);
extern "C" long fn_801ADCCC(char* self, void* key);
extern "C" long fn_801ADDE0(char* self, void* key);
extern "C" long fn_801ADE8C(char* self, void* key);
extern "C" void fn_801ADE4C(char* self, void* key, long* p);
extern "C" void fn_801ADE24(char* self, long idx, long* p);
extern "C" void fn_801ADED0(char* self, long idx, long* p);

// Pop the current handle: resolve bit-0 handles, read cur into dst, then cur = next.
#define RPS_RESOLVE_POP(dst) do {                                                                  \
        unsigned long v_ = ((CTX_*)lbl_8054DDF0)->cur;                                             \
        if (v_ & 1) {                                                                              \
            if (v_ & 0x10000) {                                                                    \
                UNI_* u_ = (UNI_*)lbl_8054DD84;                                                    \
                ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(u_, u_->p0c + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); \
            } else {                                                                               \
                ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, ((CTX_*)lbl_8054DDF0)->p23804 + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); \
            }                                                                                      \
        }                                                                                          \
        dst = (char*)((CTX_*)lbl_8054DDF0)->cur;                                                   \
        ((CTX_*)lbl_8054DDF0)->cur = ((CTX_*)lbl_8054DDF0)->next;                                  \
    } while (0)

extern "C" char* fn_801AD198(char* self) {
    char* h;
    RPS_RESOLVE_POP(h);
    fn_801ACEB0(fn_801ADDE0(h + 0x22c, fn_80090490()) != 0);
    return self + 4;
}

extern "C" char* fn_801AD27C(char* self) {
    long v;
    char* h;
    RPS_RESOLVE_POP(h);
    v = fn_8007E2C0();
    void* key = fn_80090490();
    long slot = v;
    fn_801ADE4C(h + 0x22c, key, &slot);
    return self + 4;
}

extern "C" char* fn_801AD364(char* self) {
    char* h;
    RPS_RESOLVE_POP(h);
    fn_801ACEB0(fn_801ADE8C(h + 0x22c, fn_80090490()) != 0);
    return self + 4;
}

// With key 0 and sub-object mode 2, copies the vector at +0x290 of the last record (count at +0x600) to out.
extern "C" void fn_801AD448(char* self, void* key, MTH_tt_Vector3* out) {
    if (key == 0) {
        if (fn_801ADD10(self + 0x22c) == 2) {
            long n = FLD(long, self, 0x600);
            if (n != 0) {
                char* item = self + (n - 1) * 0x38;
                MTH_M_VecCopy(out, (MTH_tt_Vector3*)FLD(char*, item, 0x290));
            }
        }
    }
}

// Pushes the vector of record (key) onto the VM vector stack and its address onto the pointer stack.
// NONMATCHING: 99.4% register allocation of the VM stack push
extern "C" char* fn_801AD4C0(char* self) {
    char* h;
    RPS_RESOLVE_POP(h);
    void* key = fn_80090490();
    MTH_tt_Vector3 tmp;
    fn_801AD448(h, key, &tmp);
    char* dst = lbl_8054DE18 + lbl_8054DE20;
    MTH_M_VecCopy((MTH_tt_Vector3*)dst, &tmp);
    unsigned long n = lbl_8054DE24;
    ((char**)lbl_8054DE1C)[n] = dst;
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 = lbl_8054DE20 + 0xc;
    return self + 4;
}

extern "C" char* fn_801AD5E8(char* self) {
    long v;
    char* h;
    RPS_RESOLVE_POP(h);
    v = fn_8007E2C0();
    void* key = fn_80090490();
    long slot = v;
    fn_801ADEF8(h + 0x22c, key, &slot);
    return self + 4;
}

// Reads a 0x3C-byte render-state record from a stream handle; the optional fields depend on the count n.
extern "C" void fn_801AD6D0(char* self, void* src, unsigned long n) {
    void* hv = src;
    FLD(float, self, 0x0) = fn_8002CE54(&hv, 2, 0);
    FLD(float, self, 0x4) = fn_8002CE54(&hv, 2, 0);
    FLD(unsigned long, self, 0x8) = fn_8002CCDC(&hv, 2, 0, 0);
    FLD(float, self, 0xc) = fn_8002CE54(&hv, 2, 0);
    fn_8002CE84((MTH_tt_Vector3*)(self + 0x10), &hv, 2, 0);
    FLD(unsigned long, self, 0x1c) = fn_8002CCDC(&hv, 2, 0, 0);
    if (n >= 2) FLD(unsigned long, self, 0x20) = fn_8002CCDC(&hv, 2, 0, 0);
    if (n >= 3) FLD(float, self, 0x24) = fn_8002CE54(&hv, 2, 0);
    if (n >= 4) FLD(unsigned long, self, 0x28) = fn_8002CCDC(&hv, 2, 0, 0);
    if (n >= 5) FLD(unsigned long, self, 0x2c) = fn_8002CCDC(&hv, 2, 0, 0);
    if (n >= 6) {
        FLD(unsigned long, self, 0x30) = fn_8002CCDC(&hv, 2, 0, 0);
        FLD(unsigned long, self, 0x34) = fn_8002CCDC(&hv, 2, 0, 0);
        FLD(unsigned long, self, 0x38) = fn_8002CCDC(&hv, 2, 0, 0);
    }
    if (n >= 7) FLD(unsigned short, self, 0x3c) = fn_8002CC1C(&hv, 2, 0);
}

// Constructor body: vptr-like owner pointer at +0, default render parameters, zeroed lists.
// NONMATCHING: 95.6% register order of the constant loads and the zeroed fields
extern "C" void fn_801AD868(char* self, void* owner) {
    unsigned long z = 0;
    unsigned long ten = 10;
    unsigned long three = 3;
    FLD(void*, self, 0x0) = owner;
    FLD(float, self, 0x4) = 10.0f;
    FLD(float, self, 0x8) = 0.97f;
    FLD(unsigned long, self, 0xc) = ten;
    FLD(float, self, 0x10) = 0.05f;
    FLD(float, self, 0x14) = 0.0f;
    FLD(float, self, 0x18) = 0.0f;
    FLD(float, self, 0x1c) = 0.4f;
    FLD(unsigned long, self, 0x20) = three;
    FLD(unsigned long, self, 0x24) = z;
    FLD(float, self, 0x28) = 1.0f;
    FLD(unsigned long, self, 0x2c) = 1;
    FLD(unsigned long, self, 0x30) = z;
    FLD(unsigned long, self, 0x34) = z;
    FLD(unsigned long, self, 0x38) = z;
    FLD(unsigned long, self, 0x3c) = z;
    FLD(unsigned short, self, 0x40) = z;
    FLD(unsigned long, self, 0x3d4) = z;
    FLD(unsigned long, self, 0x3d8) = z;
    FLD(unsigned long, self, 0x3dc) = z;
    FLD(unsigned long, self, 0x3f0) = z;
    unsigned long t0 = lbl_8042DF28[0];
    unsigned long t1 = lbl_8042DF28[1];
    FLD(unsigned long, self, 0x3fc) = t1;
    FLD(unsigned long, self, 0x3f8) = t0;
    FLD(unsigned long, self, 0x400) = lbl_8042DF28[2];
    FLD(unsigned long, self, 0xc) = z;
}

extern "C" void* fn_801AD90C(void* self, long n) {
    if (self != 0 && (short)n > 0) fn_802A5A10(self);
    return self;
}

// Allocates the per-record arrays (0x3DC: 0x18 per 0x3D8 entries, 0x50: 0x24 per 0x3F0 entries, 0x3EC: floats),
// then fills the float array with 1 / self->0x28.
extern "C" void fn_801AD950(char* self) {
    fn_801ADA88(self);
    FLD(void*, self, 0x3dc) = fn_8001CBD8(lbl_804A807C, FLD(unsigned long, self, 0x3d8) * 0x18);
    FLD(void*, self, 0x50) = fn_8001CBD8(lbl_804A807C, FLD(unsigned long, self, 0x3f0) * 0x24);
    unsigned long n1 = FLD(unsigned long, self, 0x3d8);
    FLD(void*, self, 0x3e4) = FLD(void*, self, 0x3dc);
    FLD(char*, self, 0x3e8) = FLD(char*, self, 0x3dc) + n1 * 0xc;
    FLD(void*, self, 0x3ec) = fn_8001CBD8(lbl_804A807C, n1 * 4);
    for (unsigned long i = 0; i < FLD(unsigned long, self, 0x3d8); i++) {
        ((float*)FLD(char*, self, 0x3ec))[i] = 1.0f / FLD(float, self, 0x28);
    }
    if (FLD(unsigned long, self, 0x30) != 0) {
        char* table = FLD(char*, FLD(char*, self, 0x0), 0x18) + 0x2c;
        char* e = (char*)fn_80076DE4(lbl_8054DD84, table, 0x15, 0);
        FLD(char*, self, 0x3e0) = e;
        if (e == 0) {
            FLD(unsigned long, self, 0x30) = 0;
        } else {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)(e + 0x2f8), &lbl_80428570);
            char* d = FLD(char*, self, 0x3e0);
            if (FLD(unsigned long, d, 0x2b4) == 0) ShapeAdd__3DYNFUlUl(d, 0, 0);
            FLD(unsigned char, FLD(char*, FLD(char*, self, 0x3e0), 0x2b4), 1) = 1;
        }
    }
}

// Frees the per-record arrays allocated by fn_801AD950.
extern "C" void fn_801ADA88(char* self) {
    if (FLD(void*, self, 0x3dc) != 0) {
        fn_800403C4(lbl_804A807C, FLD(void*, self, 0x3ec));
        FLD(void*, self, 0x3ec) = 0;
        fn_800403C4(lbl_804A807C, FLD(void*, self, 0x50));
        FLD(void*, self, 0x50) = 0;
        fn_800403C4(lbl_804A807C, FLD(void*, self, 0x3dc));
        FLD(void*, self, 0x3dc) = 0;
    }
}

// Copies a 0x40-byte render record from src into self, derives the 0x44 gravity-scaled vector and fills the lists.
// NONMATCHING: 59.1% load/store scheduling of the 0x40-byte record copy and the list fill (logic per asm)
extern "C" void fn_801ADAF4(char* self, char* src) {
    unsigned short a3c = FLD(unsigned short, src, 0x3c);
    unsigned long a38 = FLD(unsigned long, src, 0x38);
    unsigned long a34 = FLD(unsigned long, src, 0x34);
    unsigned long a30 = FLD(unsigned long, src, 0x30);
    unsigned long a2c = FLD(unsigned long, src, 0x2c);
    unsigned long a28 = FLD(unsigned long, src, 0x28);
    float a24 = FLD(float, src, 0x24);
    unsigned long a20 = FLD(unsigned long, src, 0x20);
    unsigned long a1c = FLD(unsigned long, src, 0x1c);
    unsigned long a18 = FLD(unsigned long, src, 0x18);
    unsigned long a14 = FLD(unsigned long, src, 0x14);
    unsigned long a10 = FLD(unsigned long, src, 0x10);
    float ac = FLD(float, src, 0xc);
    unsigned long a8 = FLD(unsigned long, src, 0x8);
    float a4 = FLD(float, src, 0x4);
    float a0 = FLD(float, src, 0x0);
    FLD(float, self, 0x4) = a0;
    FLD(float, self, 0x8) = a4;
    FLD(unsigned long, self, 0xc) = a8;
    FLD(float, self, 0x10) = ac;
    FLD(unsigned long, self, 0x14) = a10;
    FLD(unsigned long, self, 0x18) = a14;
    FLD(unsigned long, self, 0x1c) = a18;
    FLD(unsigned long, self, 0x20) = a1c;
    FLD(unsigned long, self, 0x24) = a20;
    FLD(float, self, 0x28) = a24;
    FLD(unsigned long, self, 0x2c) = a28;
    FLD(unsigned long, self, 0x30) = a2c;
    FLD(unsigned long, self, 0x34) = a30;
    FLD(unsigned long, self, 0x38) = a34;
    FLD(unsigned long, self, 0x3c) = a38;
    FLD(unsigned short, self, 0x40) = a3c;
    MTH_tt_Vector3 tmp = lbl_8042857C;
    fn_80015FD4((MTH_tt_Vector3*)(self + 0x44), &tmp, a0);
    unsigned long t0 = lbl_8044EC50[0];
    unsigned long t1 = lbl_8044EC50[1];
    unsigned long t2 = lbl_8044EC50[2];
    FLD(unsigned long, self, 0x3f8) = t0;
    FLD(unsigned long, self, 0x3fc) = t1;
    FLD(unsigned long, self, 0x400) = t2;
    if (FLD(void*, self, 0x3dc) != 0) {
        unsigned long off = 0;
        for (unsigned long i = 0; i < FLD(unsigned long, self, 0x3f0); i++) {
            FLD(float, FLD(char*, self, 0x50) + off, 0x14) = FLD(float, self, 0x10);
            off += 0x24;
        }
        fn_801AE498(self);
    }
}

// Sets the float at +0x10 from *src and writes it to every 0x24-byte entry of the array at +0x50.
// NONMATCHING: 97.7% register allocation of the loop offset
extern "C" void fn_801ADC34(char* self, float* src) {
    FLD(float, self, 0x10) = *src;
    unsigned long off = 0;
    for (unsigned long i = 0; i < FLD(unsigned long, self, 0x3f0); i++) {
        FLD(float, FLD(char*, self, 0x50) + off, 0x14) = FLD(float, self, 0x10);
        off += 0x24;
    }
}

// Writes *src to the float at +0x14 of every node in the linked list at record(key)+0x68 (next at +0x20).
extern "C" void fn_801ADC70(char* self, void* key, float* src) {
    char* item = self + fn_801ADCCC(self, key) * 0x38;
    for (char* p = FLD(char*, item, 0x68); p != 0; p = FLD(char*, p, 0x20)) {
        FLD(float, p, 0x14) = *src;
    }
}

// Index of the record whose key (+0x54) equals key, or -1.
extern "C" long fn_801ADCCC(char* self, void* key) {
    unsigned long n = FLD(unsigned long, self, 0x3d4);
    char* p = self + 0x54;
    long i = 0;
    for (i = 0; i < n; i++) {
        if ((unsigned long)key == *(unsigned long*)p) return i;
        p += 0x38;
    }
    return -1;
}

extern "C" void fn_801ADD04(char* self, unsigned long* src) {
    FLD(unsigned long, self, 0x24) = *src;
    fn_801AE498(self);
}

extern "C" long fn_801ADD10(char* self) {
    return FLD(long, self, 0x24);
}

// Stores 1/v (or v when zero) through the pointer at record(key)+0x84.
// NONMATCHING: 99.3% operand order of the float compare
extern "C" void fn_801ADD18(char* self, void* key, float* src) {
    long idx = fn_801ADCCC(self, key);
    float v = *src;
    if (v != 0.0f) {
        *(float*)FLD(char*, self + idx * 0x38, 0x84) = 1.0f / v;
    } else {
        *(float*)FLD(char*, self + idx * 0x38, 0x84) = v;
    }
}

// Sets flag 0x4 of record(key) from *p.
extern "C" void fn_801ADD8C(char* self, void* key, long* p) {
    long idx = fn_801ADCCC(self, key);
    char* item = self + idx * 0x38;
    unsigned long f = FLD(unsigned long, item, 0x88);
    if (*p != 0) f |= 4;
    else f &= ~4u;
    FLD(unsigned long, item, 0x88) = f;
}

// Returns flag 0x4 of record(key).
extern "C" long fn_801ADDE0(char* self, void* key) {
    long idx = fn_801ADCCC(self, key);
    return (FLD(unsigned long, self + idx * 0x38, 0x88) & 4) != 0;
}

// Sets flag 0x2 of record idx from *p.
extern "C" void fn_801ADE24(char* self, long idx, long* p) {
    char* item = self + idx * 0x38;
    unsigned long f = FLD(unsigned long, item, 0x88);
    if (*p != 0) f |= 2;
    else f &= ~2u;
    FLD(unsigned long, item, 0x88) = f;
}

extern "C" void fn_801ADE4C(char* self, void* key, long* p) {
    long idx = fn_801ADCCC(self, key);
    fn_801ADE24(self, idx, p);
}

// Returns flag 0x2 of record(key).
extern "C" long fn_801ADE8C(char* self, void* key) {
    long idx = fn_801ADCCC(self, key);
    return (FLD(unsigned long, self + idx * 0x38, 0x88) & 2) != 0;
}

// Sets flag 0x8 of record idx from *p.
extern "C" void fn_801ADED0(char* self, long idx, long* p) {
    char* item = self + idx * 0x38;
    unsigned long f = FLD(unsigned long, item, 0x88);
    if (*p != 0) f |= 8;
    else f &= ~8u;
    FLD(unsigned long, item, 0x88) = f;
}
