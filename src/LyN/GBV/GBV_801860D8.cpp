// GBV script natives and helpers 0x801860D8-0x801869E8 (packet D0505).
// Same scheme as GBV_80186AB8.cpp: the native resolves the pending GBV from the mix state (lbl_8054DDF0), dequeues it
// and reads or writes its fields (+0x20 float, +0x48 float, +0x18 OBJ owner, +0x28 vtabled helper object).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_M_VecCopy, opaque GBV

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))
#define VFN(p, off, slot) (*(void**)(PTR(p, off) + (slot)))

struct GBV;
extern char* lbl_8054DDF0;                  // script/mix state (pointer)
extern char* lbl_8054DD84;                  // universe (ViD singleton)
extern void** lbl_8054DE1C;                 // pointer stack base
extern unsigned long lbl_8054DE20;          // pointer stack byte cursor
extern unsigned long lbl_8054DE24;          // pointer stack count
extern float lbl_8054E0E8;                  // float constant (zero-initialised in the DOL, set at run time)

extern "C" void* fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);
extern "C" long fn_8007E2C0();              // pop long
extern "C" MTH_tt_Vector3* fn_8007E678();   // pop vector
extern "C" void fn_8007E434(long);          // push long
extern "C" void fn_8007F298(float);         // push float
extern "C" void fn_8007F080(MTH_tt_Vector3*);   // push vector
extern "C" long fn_80082B1C(void*, long, char*, char*, unsigned char*, float*);
extern "C" void fn_800865BC(MTH_tt_Vector3* v, float k);
void MTH_Vec3Add(MTH_tt_Vector3*, const MTH_tt_Vector3*, const MTH_tt_Vector3*);

typedef void (*GBV_FnVec)(char*, MTH_tt_Vector3*);

// Resolve the pending handle packed in the state word: bit 0 = pending, bit 16 = pool select, bits 1-15 and 17-31 = indices.
// Macros, not inline functions: CodeWarrior does not inline these (they contain branches), the target has them in place.
#define GBV_RESOLVE_PENDING() { unsigned long v = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);     if (v & 1) {         if (v & 0x10000) {             *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18,                                                                   (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));         } else {             *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c,                                                                   (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));         }     } }

// Dequeue the current GBV (the next one moves into its place).
#define GBV_DEQUEUE(item) char* item = (char*)U32(lbl_8054DDF0, 0x2380C);     U32(lbl_8054DDF0, 0x2380C) = U32(lbl_8054DDF0, 0x23810);

// Pop one pointer (4-byte stack entries) from the pointer stack.
#define GBV_POP_PTR(dst) { lbl_8054DE20 -= 4; lbl_8054DE24 -= 1; dst = lbl_8054DE1C[lbl_8054DE24]; }

// NONMATCHING: 90.5% resolve prologue and pool-select argument scheduling differ (shared GBV_RESOLVE_PENDING)
extern "C" char* fn_801860D8(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    fn_8007F298(*(float*)(item + 0x20));
    return pc + 4;
}

extern "C" void fn_801861A8(char* self, float f) {
    if (f < 0.0f) {
        *(float*)(self + 0x20) = 0.0f;
    } else {
        *(float*)(self + 0x20) = f;
    }
}

// NONMATCHING: 91.9% resolve prologue and pool-select argument scheduling differ (shared GBV_RESOLVE_PENDING)
extern "C" char* fn_801861C4(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    void* p;
    GBV_POP_PTR(p)
    fn_801861A8(item, *(float*)p);
    return pc + 4;
}

// NONMATCHING: 90.8% resolve prologue and pool-select argument scheduling differ (shared GBV_RESOLVE_PENDING)
extern "C" char* fn_801862B8(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    fn_8007F298(lbl_8054E0E8 - *(float*)(item + 0x48));
    return pc + 4;
}

// Defined after its caller below: the target calls it out of line and it is small enough to be inlined otherwise.
bool GBV_IsVisible_C(GBV* self);

// NONMATCHING: 90.5% resolve prologue and pool-select argument scheduling differ (shared GBV_RESOLVE_PENDING)
extern "C" char* fn_801863B8(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    fn_8007E434(GBV_IsVisible_C((GBV*)item));
    return pc + 4;
}

bool GBV_IsVisible_C(GBV* self) {
    return !((lbl_8054E0E8 - *(float*)((char*)self + 0x48)) > *(float*)((char*)self + 0x20));
}

// NONMATCHING: 91.8% resolve prologue and pool-select argument scheduling differ (shared GBV_RESOLVE_PENDING)
extern "C" char* fn_80186488(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    long idx = fn_8007E2C0();
    unsigned char b;
    fn_80082B1C(lbl_8054DD84, idx, item, PTR(item, 0x28), &b, 0);
    fn_8007E434(b);
    return pc + 4;
}

// NONMATCHING: 92.0% resolve prologue and pool-select argument scheduling differ (shared GBV_RESOLVE_PENDING)
extern "C" char* fn_80186578(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    long idx = fn_8007E2C0();
    float f;
    fn_80082B1C(lbl_8054DD84, idx, item, PTR(item, 0x28), 0, &f);
    fn_8007F298(f);
    return pc + 4;
}

// NONMATCHING: 99.2% vector copy and vtable call scheduling differ by a few instructions
extern "C" void fn_80186670(char* self, MTH_tt_Vector3* out);

// NONMATCHING: 90.8% resolve prologue and pool-select argument scheduling differ (shared GBV_RESOLVE_PENDING)
extern "C" char* fn_801866C4(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    MTH_tt_Vector3 v;
    fn_80186670(item, &v);
    fn_8007F080(&v);
    return pc + 4;
}

// Defined after its caller above (straight-line body, the target calls it out of line).
extern "C" void fn_80186670(char* self, MTH_tt_Vector3* out) {
    MTH_tt_Vector3 a[2];
    ((GBV_FnVec)VFN(PTR(self, 0x28), 4, 0x34))(PTR(self, 0x28), a);
    MTH_M_VecCopy(out, &a[1]);
}

// NONMATCHING: 99.5% vector copy and vtable call scheduling differ by a few instructions
extern "C" void fn_8018679C(char* self, MTH_tt_Vector3* out);

// NONMATCHING: 90.8% resolve prologue and pool-select argument scheduling differ (shared GBV_RESOLVE_PENDING)
extern "C" char* fn_801867F0(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    MTH_tt_Vector3 v;
    fn_8018679C(item, &v);
    fn_8007F080(&v);
    return pc + 4;
}

// Defined after its caller above (straight-line body, the target calls it out of line).
extern "C" void fn_8018679C(char* self, MTH_tt_Vector3* out) {
    MTH_tt_Vector3 a[3];
    ((GBV_FnVec)VFN(PTR(self, 0x28), 4, 0x34))(PTR(self, 0x28), a);
    MTH_M_VecCopy(out, &a[2]);
}

// NONMATCHING: 92.2% resolve prologue and pool-select argument scheduling differ (shared GBV_RESOLVE_PENDING)
extern "C" char* fn_801868C8(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    MTH_tt_Vector3 s[3];
    ((GBV_FnVec)VFN(PTR(item, 0x28), 4, 0x34))(PTR(item, 0x28), s);
    MTH_tt_Vector3 t;
    MTH_Vec3Add(&t, &s[1], &s[2]);
    fn_800865BC(&t, 0.5f);
    fn_8007F080(&t);
    return pc + 4;
}

extern "C" long fn_801869CC(char* self) {
    char* h = PTR(self, 0x28);
    if (h != 0) {
        return *(long*)h;
    }
    return 4;
}

// NONMATCHING: 90.5% resolve prologue and pool-select argument scheduling differ (shared GBV_RESOLVE_PENDING)
extern "C" char* fn_801869E8(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    fn_8007E434(fn_801869CC(item));
    return pc + 4;
}
