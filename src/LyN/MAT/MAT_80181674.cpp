// Script API: MAT natives (object pop, geometric lookup, morph weight set/get, value and grid pushes), 0x80181674-0x80182C58 (packet D0477).
// Natives pop their arguments right to left (the first pop is the last argument) and push one result.
// The shared prologue of every native is MAT_SLOT_POP (engine state slot pair) and MAT_FIND_GEOM (MDF geometric search).
// Helpers that the target calls out of line are defined AFTER their callers (see the comments) so they are not inlined.
#include "LyN/lyn.h"

struct K3D_VisualInstance;
struct Universe_ { char pad[0x0c]; void* x0c; };
extern Universe_* lbl_8054DD84;                                  // universe
extern void* lbl_8054DDF0;                                       // engine state; the object slot pair is at +0x2380C / +0x23810
extern char* lbl_8054DE18;                                       // value buffer base
extern long lbl_8054DE20;                                        // value buffer offset
extern long lbl_8054DE24;                                        // pointer-stack count
extern void** lbl_8054DE1C;                                      // pointer-stack base

extern "C" long fn_8007E2C0();                                   // pop long
extern "C" float fn_8007F238();                                  // pop float
extern "C" void fn_8007E434(long v);                             // push long
extern "C" void fn_8007F298(float v);                            // push float
extern "C" void* fn_80076DE4(Universe_* u, void* pool, unsigned long type, unsigned short index);
extern "C" long fn_80251254(void* self, void* g);

struct MDF { void* po_GetGeometric(long i); };
class GOM_morph { public: void* pt_SearchInstance(K3D_VisualInstance* vi, unsigned long* out); };

// Grid of 12-byte cells: dimensions at +0x10 / +0x11 / +0x12, cell array at +0x2c.
struct MAT_Grid_ { char pad0[0x10]; unsigned char n0; unsigned char n1; unsigned char n2; char pad1[0x19]; MTH_tt_Vector3* cells; };

extern "C" void fn_801819C0(void* obj, void* morph, float value);
extern "C" float fn_80181C70(void* obj, void* morph);
extern "C" void fn_80182480(void* obj, void* morph, long idx, long val, float value);
extern "C" unsigned char fn_8018289C(long unused, MAT_Grid_* g, long k);
// NONMATCHING: 90.4% cell index multiply order and zero-store register
extern "C" void fn_80182A3C(void* self, MAT_Grid_* g, long a, long b, long c, MTH_tt_Vector3* dst);

// Object pop: refill the slot from the universe pool when bit 0 is set, then pop the slot (slot[1] moves into slot[0]).
#define MAT_SLOT_POP(o)                                                                              \
    char* st = (char*)lbl_8054DDF0;                                                                  \
    unsigned long sv = *(unsigned long*)(st + 0x2380c);                                              \
    if (sv & 1) {                                                                                    \
        if (sv & 0x10000) {                                                                          \
            Universe_* su = lbl_8054DD84;                                                            \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(su, (char*)su->x0c + 0x18, (sv & 0xFFFF0000) >> 17, (unsigned short)((sv & 0xFFFF) >> 1)); \
        } else {                                                                                     \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(st + 0x23804) + 0x2c, (sv & 0xFFFF0000) >> 17, (unsigned short)((sv & 0xFFFF) >> 1)); \
        }                                                                                            \
    }                                                                                                \
    void* o = *(void**)((char*)lbl_8054DDF0 + 0x2380c);                                              \
    *(void**)((char*)lbl_8054DDF0 + 0x2380c) = *(void**)((char*)lbl_8054DDF0 + 0x23810);

// First MDF in 0..5 whose geometric i is found under the morph g (break on the match).
#define MAT_FIND_GEOM(o, g)                                                                          \
    for (unsigned long i = 0; i < 6; i++) {                                                          \
        if (((MDF*)(o))->po_GetGeometric(i)) {                                                       \
            if (fn_80251254(((MDF*)(o))->po_GetGeometric(i), (g))) break;                            \
        }                                                                                            \
    }

// NONMATCHING: 89.9% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_80181674(void* self) {
    MAT_SLOT_POP(o)
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    return (char*)self + 4;
}

// NONMATCHING: 89.8% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_80181790(void* self) {
    MAT_SLOT_POP(o)
    fn_8007E2C0();
    fn_8007E2C0();
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    return (char*)self + 4;
}

// NONMATCHING: 89.8% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_801818A8(void* self) {
    MAT_SLOT_POP(o)
    fn_8007E2C0();
    fn_8007E2C0();
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    return (char*)self + 4;
}

// NONMATCHING: 90.6% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_80181A08(void* self) {
    MAT_SLOT_POP(o)
    float value = fn_8007F238();
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    fn_801819C0(o, g, value);
    return (char*)self + 4;
}

// NONMATCHING: 90.8% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_80181B38(void* self) {
    MAT_SLOT_POP(o)
    float value = fn_8007F238();
    fn_8007E2C0();
    fn_8007E2C0();
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    fn_801819C0(o, g, value);
    return (char*)self + 4;
}

// Sets the float at +0x408 of the item found for obj's embedded instance (obj + 0x20) under the morph.
// Defined after its callers (fn_80181A08, fn_80181B38).
extern "C" void fn_801819C0(void* obj, void* morph, float value) {
    void* r = ((GOM_morph*)morph)->pt_SearchInstance((K3D_VisualInstance*)((char*)obj + 0x20), 0);
    if (r) *(float*)((char*)r + 0x408) = value;
}

// NONMATCHING: 90.1% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_80181CB4(void* self) {
    MAT_SLOT_POP(o)
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    fn_8007F298(fn_80181C70(o, g));
    return (char*)self + 4;
}

// NONMATCHING: 90.3% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_80181DD4(void* self) {
    MAT_SLOT_POP(o)
    fn_8007E2C0();
    fn_8007E2C0();
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    fn_8007F298(fn_80181C70(o, g));
    return (char*)self + 4;
}

// Float at +0x408 of the item found for obj's instance under the morph; 0.0f when nothing is found.
// Defined after its callers (fn_80181CB4, fn_80181DD4).
extern "C" float fn_80181C70(void* obj, void* morph) {
    void* r = ((GOM_morph*)morph)->pt_SearchInstance((K3D_VisualInstance*)((char*)obj + 0x20), 0);
    float f;
    if (r) f = *(float*)((char*)r + 0x408);
    else f = 0.0f;
    return f;
}

// NONMATCHING: 89.6% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_80181EFC(void* self) {
    MAT_SLOT_POP(o)
    fn_8007F238();
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    return (char*)self + 4;
}

// NONMATCHING: 89.8% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_80182010(void* self) {
    MAT_SLOT_POP(o)
    fn_8007F238();
    fn_8007E2C0();
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    return (char*)self + 4;
}

// NONMATCHING: 90.1% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_80182128(void* self) {
    MAT_SLOT_POP(o)
    fn_8007E2C0();
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    fn_8007F298(0.0f);
    return (char*)self + 4;
}

// Pushes the long at +0x10 of the popped morph.
// NONMATCHING: 89.8% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_8018224C(void* self) {
    MAT_SLOT_POP(o)
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    fn_8007E434(*(long*)((char*)g + 0x10));
    return (char*)self + 4;
}

// Tail call: the target is a branch to fn_8018224C.
extern "C" void* fn_80182364(void* self) {
    return fn_8018224C(self);
}

// NONMATCHING: 89.8% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_80182368(void* self) {
    MAT_SLOT_POP(o)
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    fn_8007E434(0);
    return (char*)self + 4;
}

// NONMATCHING: 91.0% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_801824E4(void* self) {
    MAT_SLOT_POP(o)
    float value = fn_8007F238();
    long val = fn_8007E2C0();
    long idx = fn_8007E2C0();
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    fn_80182480(o, g, idx, val, value);
    return (char*)self + 4;
}

// NONMATCHING: 91.2% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_8018262C(void* self) {
    MAT_SLOT_POP(o)
    float value = fn_8007F238();
    long val = fn_8007E2C0();
    long idx = fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    fn_80182480(o, g, idx, val, value);
    return (char*)self + 4;
}

// Stores val at +4 and value at +0x204 of the entry idx (stride 4) of the item found for obj's instance under the morph.
// Defined after its callers (fn_801824E4, fn_8018262C).
extern "C" void fn_80182480(void* obj, void* morph, long idx, long val, float value) {
    char* r = (char*)((GOM_morph*)morph)->pt_SearchInstance((K3D_VisualInstance*)((char*)obj + 0x20), 0);
    if (r) {
        *(long*)(r + idx * 4 + 4) = val;
        *(float*)(r + idx * 4 + 0x204) = value;
    }
}

// NONMATCHING: 90.1% slot base pointer register (r3 vs r4) in the shared pop
extern "C" void* fn_8018277C(void* self) {
    MAT_SLOT_POP(o)
    fn_8007F238();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    void* g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    return (char*)self + 4;
}

// NONMATCHING: 81.4% loop result kept in r3 as the first argument; pointer-stack register order
extern "C" void* fn_801828D8(void* self) {
    MAT_SLOT_POP(o)
    long k = fn_8007E2C0();
    void* g = (void*)fn_8007E2C0();
    long hit = 0;
    for (unsigned long i = 0; i < 6; i++) {
        if (((MDF*)o)->po_GetGeometric(i)) {
            hit = fn_80251254(((MDF*)o)->po_GetGeometric(i), g);
            if (hit) break;
        }
    }
    long v = fn_8018289C(hit, (MAT_Grid_*)g, k);
    *(long*)(lbl_8054DE18 + lbl_8054DE20) = v;
    lbl_8054DE1C[lbl_8054DE24] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE24 = lbl_8054DE24 + 1;
    lbl_8054DE20 = lbl_8054DE20 + 4;
    return (char*)self + 4;
}

// Cell byte of the grid for k = 0, 1, 2 (dimension n0, n1, n2); 0 otherwise. The first argument is not read.
// Defined after its caller (fn_801828D8).
extern "C" unsigned char fn_8018289C(long unused, MAT_Grid_* g, long k) {
    switch (k) {
        case 0: return g->n0;
        case 1: return g->n1;
        case 2: return g->n2;
    }
    return 0;
}

// NONMATCHING: 88.5% slot pop register order and 12-byte copy temporaries
extern "C" void* fn_80182AC8(void* self) {
    MAT_SLOT_POP(o)
    long a, b, c;
    void* g;
    c = fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    g = (void*)fn_8007E2C0();
    MAT_FIND_GEOM(o, g)
    MTH_tt_Vector3 tmp;
    fn_80182A3C(o, (MAT_Grid_*)g, a, b, c, &tmp);
    MTH_tt_Vector3* dst = (MTH_tt_Vector3*)(lbl_8054DE18 + lbl_8054DE20);
    MTH_M_VecCopy(dst, &tmp);
    lbl_8054DE1C[lbl_8054DE24] = dst;
    lbl_8054DE24 = lbl_8054DE24 + 1;
    lbl_8054DE20 = lbl_8054DE20 + 12;
    return (char*)self + 4;
}

// Reads the cell (a, b, c) of the grid into dst; zero when out of range.
// Defined after its caller (fn_80182AC8).
// NONMATCHING: 90.4% cell index multiply order and zero-store register
extern "C" void fn_80182A3C(void* self, MAT_Grid_* g, long a, long b, long c, MTH_tt_Vector3* dst) {
    if (a < 0 || a >= g->n0 || b < 0 || b >= g->n1 || c < 0 || c >= g->n2) {
        dst->z = 0.0f;
        dst->y = 0.0f;
        dst->x = 0.0f;
    } else {
        MTH_tt_Vector3* src = g->cells + (a * g->n2) * g->n1 + b * g->n2 + c;
        MTH_M_VecCopy(dst, src);
    }
}
