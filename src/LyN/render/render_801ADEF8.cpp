// LRP (render-side effect objects) and their universe list, 0x801ADEF8-0x801AFA94.
// Not written (not attempted): fn_801AEF6C (member-pointer loop), fn_801AE498 (1956 bytes), fn_801AEFDC (1484 bytes).
// LRP instance: vptr at +0x00 (lbl_8044ECB0), flags at +0x04 (0x10000 = registered in the universe list),
// owner OBJ at +0x18, sub-object at +0x24, flags word at +0x664/+0x668, item array at +0x54 (count at +0x3D4).
// Universe list: TOOvector<LRP*,unsigned long,0> at universe (lbl_8054DD84) + 0x4BE4, dirty flag at +0x4BF0.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

class LRP;
extern void* lbl_8054DD84;                    // universe
extern char lbl_804A807C[0x480];              // render heap manager
extern char lbl_8044ECB0[];                   // LRP vtable

extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // realloc
extern "C" void fn_800403C4(void* heap, void* p);                        // free
extern "C" void* fn_80076B78(unsigned long size);                        // object alloc
extern "C" void* fn_80285840(void* p);                                   // sub-object ctor
extern "C" void fn_80120F20(void* self);                                 // base ctor
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);  // base destroy

template <class T, class U, int N>
struct TOOvector {
    T* data;                 // +0
    unsigned long count;     // +4
    unsigned long max;       // +8
    int SetMaxSize(U n);
};

typedef TOOvector<LRP*, unsigned long, 0> LRPList;

template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n == max) return 1;
    if (count > n) count = n;
    data = (T*)fn_800404E8(lbl_804A807C, data, n * 4);
    if (n != 0 && data == 0) return 0;
    max = n;
    return 1;
}

extern "C" void fn_80079810(void* universe);
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" void fn_801AC174(void* p);
extern "C" void fn_801AC364(void* p);
extern "C" LRP* __ct__3LRPFv(void* self);
extern "C" void* __dt__3LRPFv(void* self, short flag);
extern "C" long fn_801ADCCC(void* self, long a);
extern "C" void fn_801ADED0(void* self, long a, long b);
extern "C" void fn_801AE498(void* self);
extern "C" void fn_801AEFDC(void* self);
extern "C" void fn_801AECC4(void* self);
extern "C" void Render__10ROPeSystemFv(void* self);
extern "C" void ShapeAdd__3DYNFUlUl(void* dyn, unsigned long a, unsigned long b);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_801ADE24(void* self, long a, long b);
extern char lbl_8054D1A8[];
extern char lbl_8054D1AC[];

extern "C" void fn_801AE240(void* dst, const void* src);
extern "C" void fn_801AE370(void* self);
extern "C" void fn_801AF818(LRPList* v, unsigned long n);
extern "C" void fn_801AF78C(void* self);

extern MTH_tt_Vector3 lbl_80428570;   // zero vector

class LRP {
public:
    void Register(unsigned long arg);
    void Destroy(unsigned long a, unsigned long b);
    static LRP* spo_GetNewLRPInstance(OBJ* owner, MDF* mdf);
    LRP* po_GetNewInstance(OBJ* owner, MDF* mdf);
};

// Forwarder: f(this, a, c) = fn_801ADED0(this, fn_801ADCCC(this, a), c).
extern "C" void fn_801ADEF8(void* self, long a, long c) {
    long r = fn_801ADCCC(self, a);
    fn_801ADED0(self, r, c);
}

// NONMATCHING: 80.5% item-append register allocation and block layout; logic per asm
extern "C" long fn_801ADF38(void* self, void* p, long flag) {
    char* s = (char*)self;
    if (flag != 2) fn_801AE370(self);
    unsigned long idx = FLD(unsigned long, s, 0x3D4);
    FLD(void*, s, idx * 0x38 + 0x54) = p;
    if (p == 0) {
        char* obj = (char*)fn_8001CBD8(lbl_804A807C, 0x90);
        memset(obj, 0, 0x90);
        FLD(float, obj, 0x7C) = 1.0f;
        FLD(float, obj, 0x68) = 1.0f;
        FLD(float, obj, 0x54) = 1.0f;
        FLD(float, obj, 0x40) = 1.0f;
        FLD(float, obj, 0x3C) = 1.0f;
        FLD(float, obj, 0x28) = 1.0f;
        FLD(float, obj, 0x14) = 1.0f;
        FLD(float, obj, 0x00) = 1.0f;
        FLD(void*, s, FLD(unsigned long, s, 0x3D4) * 0x38 + 0x60) = obj;
        FLD(void*, s, FLD(unsigned long, s, 0x3D4) * 0x38 + 0x58) = 0;
        FLD(unsigned long, s, FLD(unsigned long, s, 0x3D4) * 0x38 + 0x88) &= 0xFFFFFFFAul;
        MTH_tt_Vector3 v8;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&v8, &lbl_80428570);
        for (unsigned long i = 0; i < FLD(unsigned long, s, 0x3D4); i++) {
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(
                &v8, &v8, (const MTH_tt_Vector3*)((char*)FLD(void*, s, i * 0x38 + 0x60) + 0x80));
        }
        float inv = 1.0f / (float)FLD(unsigned long, s, 0x3D4);
        fn_80015FD4(&v8, &v8, inv);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)(obj + 0x80), &v8);
    } else {
        FLD(unsigned long, s, idx * 0x38 + 0x60) = *(unsigned long*)p;
        void* o = (void*)fn_80076DE4(lbl_8054DD84, (char*)p + 0x2C, 0x15, 0);
        FLD(void*, s, idx * 0x38 + 0x58) = o;
        if (o != 0) {
            FLD(unsigned long, o, 0x04) &= ~0x2ul;
            FLD(unsigned long, s, idx * 0x38 + 0x88) |= 0x4;
        } else {
            FLD(unsigned long, s, idx * 0x38 + 0x88) &= ~0x4ul;
        }
    }
    FLD(long, s, idx * 0x38 + 0x5C) = flag;
    unsigned long old = FLD(unsigned long, s, 0x3D4);
    FLD(unsigned long, s, 0x3D4) = old + 1;
    fn_801ADE24(self, (long)old, (long)lbl_8054D1A8);
    fn_801ADED0(self, (long)old, (long)lbl_8054D1AC);
    if (flag == 0) fn_801AE498(self);
    return (long)idx;
}

// Remove every item with key == key (set flag 2 on its +0x58 object), then rebuild and call fn_801AE498.
// NONMATCHING: 95.0% removal loop register allocation
extern "C" void fn_801AE174(void* self, unsigned long key) {
    char* s = (char*)self;
    fn_801AE370(self);
    unsigned long i = 0;
    while (i < FLD(unsigned long, s, 0x3D4)) {
        if (FLD(unsigned long, s, i * 0x38 + 0x60) == key) {
            char* obj = (char*)FLD(void*, s, i * 0x38 + 0x58);
            if (obj != 0) FLD(unsigned long, obj, 0x04) |= 0x2;
            FLD(unsigned long, s, 0x3D4) -= 1;
            unsigned long j = i;
            while (j < FLD(unsigned long, s, 0x3D4)) {
                fn_801AE240(s + j * 0x38 + 0x54, s + (j + 1) * 0x38 + 0x54);
                j++;
            }
            if (i != 0) i--;
        }
        i++;
    }
    fn_801AE498(self);
}

// NONMATCHING: 95.6% 14-word copy; the target allocates r27..r0 in address order
extern "C" void fn_801AE240(void* dst, const void* src) {
    const unsigned long* s = (const unsigned long*)src;
    unsigned long* d = (unsigned long*)dst;
    unsigned long w13 = s[13], w12 = s[12], w11 = s[11], w10 = s[10], w9 = s[9], w8 = s[8], w7 = s[7];
    unsigned long w6 = s[6], w5 = s[5], w4 = s[4], w3 = s[3], w2 = s[2], w1 = s[1], w0 = s[0];
    d[0] = w0; d[1] = w1; d[2] = w2; d[3] = w3; d[4] = w4; d[5] = w5; d[6] = w6;
    d[7] = w7; d[8] = w8; d[9] = w9; d[10] = w10; d[11] = w11; d[12] = w12; d[13] = w13;
}

// Clear the count, rebuild the item from the universe table (fn_80076DE4 with type 0x15).
// NONMATCHING: 95.0% register allocation around the 0x3E0 store
extern "C" void fn_801AE2C4(void* self) {
    char* s = (char*)self;
    fn_801AE370(self);
    unsigned long n = FLD(unsigned long, s, 0x30);
    FLD(unsigned long, s, 0x3D4) = 0;
    if (n != 0) {
        char* table = (char*)FLD(void*, *(void**)s, 0x18) + 0x2C;
        unsigned long o = fn_80076DE4(lbl_8054DD84, table, 0x15, 0);
        FLD(unsigned long, s, 0x3E0) = o;
        if (o == 0) {
            FLD(unsigned long, s, 0x30) = 0;
        } else {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)(o + 0x2F8), &lbl_80428570);
            char* obj = (char*)FLD(unsigned long, s, 0x3E0);
            if (FLD(unsigned long, obj, 0x2B4) == 0) ShapeAdd__3DYNFUlUl(obj, 0, 0);
            FLD(unsigned char, FLD(char*, obj, 0x2B4), 0x01) = 1;
        }
    }
}

// Remove every item with key 0x60 == 2 at the end, then compact duplicate keys.
// NONMATCHING: 90.3% compaction loop register allocation (24 bytes short); logic per asm
extern "C" void fn_801AE370(void* self) {
    char* s = (char*)self;
    if (FLD(unsigned long, s, 0x3D4) != 0) {
        char* p = s + FLD(unsigned long, s, 0x3D4) * 0x38;
        if (FLD(long, p, 0x24) == 2) {
            fn_800403C4(lbl_804A807C, FLD(void*, p, 0x28));
            p = s + FLD(unsigned long, s, 0x3D4) * 0x38;
            FLD(void*, p, 0x28) = 0;
            FLD(void*, p, 0x1C) = 0;
            FLD(void*, p, 0x24) = 0;
            FLD(unsigned long, s, 0x3D4) -= 1;
        }
    }
    unsigned long i = 0;
    unsigned long off = 0;
    while (i < FLD(unsigned long, s, 0x3D4)) {
        unsigned long key = FLD(unsigned long, s, off + 0x60);
        unsigned long j = i + 1;
        while (j < FLD(unsigned long, s, 0x3D4)) {
            if (FLD(unsigned long, s, j * 0x38 + 0x60) == key) {
                FLD(unsigned long, s, 0x3D4) -= 1;
                while (j < FLD(unsigned long, s, 0x3D4)) {
// NONMATCHING: 95.6% 14-word copy: register order differs
                    fn_801AE240(s + j * 0x38 + 0x54, s + (j + 1) * 0x38 + 0x54);
                    j++;
                }
            }
            j++;
        }
        i++;
        off += 0x38;
    }
}

// Clamp the step to 1/60 s, update the derived arrays, render the ROPe system when its flag is set.
// NONMATCHING: 92.6% float clamp scheduling
extern "C" void fn_801AEC3C(void* self, float* dt) {
    float f1 = *dt;
    if (f1 == 0.0f) return;
    if (FLD(long, self, 0x3D4) == 0) return;
    float f0 = (f1 <= 0.016666668f) ? f1 : 0.016666668f;
    FLD(float, self, 0x3F4) = f0;
    fn_801AECC4(self);
    fn_801AEFDC(self);
    if (FLD(unsigned long, *(void**)self, 0x664) != 0) Render__10ROPeSystemFv(self);
}

// Two arrays (+0x3E4 A, +0x3E8 B, count +0x3D8) updated per item: spring step with dt = +0x3F4.
// NONMATCHING: 87.6% vector temporaries and scheduling
extern "C" void fn_801AECC4(void* self) {
    char* s = (char*)self;
    float f0 = FLD(float, s, 0x3F4);
    MTH_tt_Vector3* A = FLD(MTH_tt_Vector3*, s, 0x3E4);
    MTH_tt_Vector3* B = FLD(MTH_tt_Vector3*, s, 0x3E8);
    MTH_tt_Vector3 t20;
    fn_80015FD4(&t20, (MTH_tt_Vector3*)(s + 0x44), f0 * f0);
    for (unsigned long i = 0; i < FLD(unsigned long, s, 0x3D8); i++) {
        MTH_tt_Vector3 v = *A;
        MTH_tt_Vector3 d;
        fn_80010CE0(&d, &v, B);
        fn_80015FD4(&d, &d, FLD(float, s, 0x08));
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&d, &d, &t20);
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(A, A, &d);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(B, &v);
        A++;
        B++;
    }
}

// Verlet-style step on two vectors (+0x0C, +0x10) with factors from +0x18, +0x1C, +0x14.
// NONMATCHING: 99.2% scheduling of the vector sums
extern "C" void fn_801AED94(void* self, float* p1, float* p2) {
    char* s = (char*)self;
    float f31 = *FLD(float*, s, 0x18);
    float f30 = *FLD(float*, s, 0x1C);
    MTH_tt_Vector3* r30 = FLD(MTH_tt_Vector3*, s, 0x10);
    MTH_tt_Vector3* r31 = FLD(MTH_tt_Vector3*, s, 0x0C);
    MTH_tt_Vector3 t20, t14, t8;
    fn_80010CE0(&t20, r30, r31);
    float dot = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t20, &t20);
    float f3 = FLD(float, s, 0x14);
    float k = (f3 * *p1) / ((dot + f3) * (f31 + f30));
    fn_80015FD4(&t14, &t20, k);
    fn_80015FD4(&t8, &t20, *p2);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t20, &t14, &t8);
    fn_80015FD4(&t14, &t20, f31);
    fn_80015FD4(&t8, &t20, f30);
    fn_80010CE0(r31, r31, &t14);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(r30, r30, &t8);
}

// Same shape as fn_801AED94 with the other factor order.
// NONMATCHING: 99.0% scheduling of the vector sums
extern "C" void fn_801AEEB0(void* self, float* p1, float* p2) {
    char* s = (char*)self;
    MTH_tt_Vector3* r31 = FLD(MTH_tt_Vector3*, s, 0x0C);
    MTH_tt_Vector3* r30 = FLD(MTH_tt_Vector3*, s, 0x10);
    MTH_tt_Vector3 t20, t14, t8;
    fn_80010CE0(&t20, r30, r31);
    float dot = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t20, &t20);
    float f2 = FLD(float, s, 0x14);
    float k = (f2 * *p1) / (dot + f2);
    fn_80015FD4(&t14, &t20, k);
    fn_80015FD4(&t8, &t20, *p2);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t20, &t14, &t8);
    fn_80010CE0(r31, r31, &t20);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(r30, r30, &t20);
}

// NONMATCHING: 70.6% length: paired-single dot matches the target; the sum register is f1 here, f31 in the target
// out = v * |v|; returns |v| (0 when v == 0).
// NONMATCHING: 70.6% codegen differs; logic per asm
extern "C" float fn_801AF5A8(MTH_tt_Vector3* out, const MTH_tt_Vector3* v) {
    register const MTH_tt_Vector3* pv = v;
    register float d;
    asm {
        psq_l f2, 0(pv), 0, 0
        lfs f1, 8(pv)
        ps_mul f2, f2, f2
        ps_madd f1, f1, f1, f2
        ps_sum0 d, f1, f2, f2
    }
    if (d == 0.0f) {
        out->z = 0.0f; out->y = 0.0f; out->x = 0.0f;
        return d;
    }
    register float fd = d;
    register float fe;
    asm { frsqrte fe, fd }
    float e = fe;
    float t = 3.0f - e * e * d;
    float r = t * (0.5f * e);
    float len = 1.0f / r;
    fn_80015FD4(out, v, len);
    return len;
}

// Append an item to the self item array (count +0x3D4, items at self + i*0x38): p is the source record (its first word
// is the key), or 0 for a freshly allocated 0x90-byte object. Returns the index of the new item.

// Two flag words at +0x664/+0x668 become (x == 0); then fn_801AC364 (if +0x668 == 0) or fn_801AC174.
// NONMATCHING: 92.1% flag write codegen
extern "C" void fn_801AF634(char** h) {
    char* y = *h;
    FLD(unsigned long, y, 0x668) = FLD(unsigned long, y, 0x668) == 0;
    FLD(unsigned long, y, 0x664) = FLD(unsigned long, y, 0x664) == 0;
    y = *h;
    if (FLD(unsigned long, y, 0x668) == 0) fn_801AC364(y);
    else fn_801AC174(y);
}

// Base ctor, vptr store, 0xE4-byte sub-object at +0x24, short type 0x41 at +0x0A, flag +0x3C, zeroed +0x2C..0x3B.
// NONMATCHING: 94.5% sub-object allocation order
extern "C" LRP* __ct__3LRPFv(void* self) {
    fn_80120F20(self);
    FLD(void*, self, 0x00) = lbl_8044ECB0;
    FLD(unsigned char, self, 0x3C) = 0;
    FLD(short, self, 0x0A) = 0x41;
    void* sub = fn_80076B78(0xE4);
    if (sub != 0) sub = fn_80285840(sub);
    FLD(void*, self, 0x24) = sub;
    fn_80079810(lbl_8054DD84);
    sub = FLD(void*, self, 0x24);
    FLD(unsigned char, sub, 0x01) = 0x10;
    FLD(float, self, 0x28) = 0.0f;
    memset((char*)self + 0x2C, 0, 0x10);
    return (LRP*)self;
}

// Deleting dtor: vptr, free the sub-object, free self when flag > 0.
extern "C" void* __dt__3LRPFv(void* self, short flag) {
    if (self != 0) {
        void* sub = FLD(void*, self, 0x24);
        FLD(void*, self, 0x00) = lbl_8044ECB0;
        if (sub != 0) {
            fn_800403C4(lbl_804A807C, sub);
            FLD(void*, self, 0x24) = 0;
        }
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// NONMATCHING: 91.3% loop shape (count from data/last pointers; compare placement)
// Remove this from the universe list (fn_801AF78C).
extern "C" void fn_801AF78C(void* self) {
    unsigned long flags = FLD(unsigned long, self, 0x04);
    if ((flags & 0x10000) == 0) return;
    FLD(unsigned long, self, 0x04) = flags & ~0x10000ul;
    LRPList* L = (LRPList*)((char*)lbl_8054DD84 + 0x4BE4);
    if (L->count == 0) return;
    LRP** data = L->data;
    LRP** last = data + (L->count - 1);
    if (data > last) return;
    unsigned long n = L->count;
    for (unsigned long i = 0; i < n; i++, data++) {
        if (*(void**)data == self) {
            if (data < last) *data = *last;
            fn_801AF818(L, L->count - 1);
            return;
        }
    }
}

// Set the count of a TOOvector (growing the capacity when needed).
extern "C" void fn_801AF818(LRPList* v, unsigned long n) {
    if (n > v->max) v->SetMaxSize(n);
    v->count = n;
}

// Put this into the universe list (flags |= 0x10000).
// NONMATCHING: 94.3% capacity-growth codegen
void LRP::Register(unsigned long arg) {
    if (FLD(unsigned long, this, 0x04) & 0x10000) {
        if (arg == 0) return;
        fn_801AF78C(this);
    }
    FLD(unsigned long, this, 0x04) |= 0x10000;
    LRPList* L = (LRPList*)((char*)lbl_8054DD84 + 0x4BE4);
    int ok = 1;
    if (L->data == 0 || L->count == L->max) {
        unsigned long m = L->max;
        unsigned long c = ((m * 3) >> 1) + 4;
        unsigned long c2 = m * 2;
        if (c > c2) c = c2;
        if (c < 4) c = 4;
        ok = L->SetMaxSize(c);
    }
    if (ok) {
        L->data[L->count] = this;
        fn_801AF818(L, L->count + 1);
    }
    FLD(long, lbl_8054DD84, 0x4BF0) = 1;
}

// Static: use mdf if given, else allocate and construct a new LRP; owner goes to +0x18.
// NONMATCHING: 95.0% owner store and allocation path codegen
LRP* LRP::spo_GetNewLRPInstance(OBJ* owner, MDF* mdf) {
    LRP* r = (LRP*)mdf;
    if (mdf == 0) {
        r = (LRP*)fn_80076B78(0x40);
        if (r != 0) r = __ct__3LRPFv(r);
    }
    FLD(OBJ*, r, 0x18) = owner;
    return r;
}

LRP* LRP::po_GetNewInstance(OBJ* owner, MDF* mdf) {
    return spo_GetNewLRPInstance(owner, mdf);
}

// NONMATCHING: 92.9% vtable load scheduling
void LRP::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
// NONMATCHING: 91.3% universe-list loop shape
        fn_801AF78C(this);
        fn_80120F5C(this, a, b);
        if (a != 0 && this != 0) {
            ((void (*)(void*, unsigned long))(*(void***)this)[2])(this, 1);
        }
    }
}


extern MTH_tt_Vector3 lbl_80428570;   // zero vector

