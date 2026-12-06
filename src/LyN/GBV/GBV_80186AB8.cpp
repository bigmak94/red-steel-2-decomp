// GBV script natives and their helpers 0x80186AB8-0x80187400 (packet D0437).
// The natives take the pending GBV from the mix/script state (lbl_8054DDF0, +0x2380C current, +0x23810 next), resolve
// it like the ACT natives, pop their arguments and call into the GBV object (self +0x18 = OBJ-like owner, +0x28 = a
// vtabled helper object whose vptr is at +4).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_M_VecCopy, opaque GBV/OBJ

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))

struct BV_BoundingVolume;
struct OBJ { void UpdateBVChange(BV_BoundingVolume* bv); void UpdateSecto(); };
struct GBV_Reg { void* fn; unsigned long key; unsigned long pad8; };

extern char* lbl_8054DDF0;                  // script/mix state (pointer)
extern char* lbl_8054DD84;                  // universe (ViD singleton)
extern void** lbl_8054DE1C;                 // pointer stack base
extern unsigned long lbl_8054DE20;          // pointer stack byte cursor
extern unsigned long lbl_8054DE24;          // pointer stack count
extern float lbl_8054F0DC;                  // 0.5f
extern char lbl_804B2904[0x28];             // GBV native registry

extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);  // ViD::po_ModifierGetByType
extern "C" long fn_8007E2C0();              // pop long
extern "C" MTH_tt_Vector3* fn_8007E678();   // pop vector
extern "C" void fn_8007E434(long);          // push long
extern "C" void fn_801109FC(char* ent, long a, long b);
extern "C" void fn_800C4748(char* item, long idx);
extern "C" void fn_800865BC(MTH_tt_Vector3* v, float k);
extern "C" void fn_80025B18(void* reg, unsigned long key, void* msg);
extern "C" void* memset(void* p, int c, unsigned long n);
void MTH_Vec3Add(MTH_tt_Vector3*, const MTH_tt_Vector3*, const MTH_tt_Vector3*);
extern "C" char* fn_8018710C(char* pc);
extern "C" char* fn_8018720C(char* pc);
extern "C" char* fn_8018730C(char* pc);
extern "C" void fn_801871E4(char* self, long idx, MTH_tt_Vector3* v);

// Resolve the pending handle packed in the state word: bit 0 = pending, bit 16 = pool select, bits 1-15 and 17-31 = indices.
// Macros, not inline functions: CodeWarrior does not inline these (they contain branches), the target has them in place.
#define GBV_RESOLVE_PENDING() { char* s_ = (char*)lbl_8054DDF0 + 0x20000; unsigned long v_ = *(unsigned long*)(s_ + 0x380c);     if (v_ & 1) {         if (v_ & 0x10000) {             *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));         } else {             *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));         }     } }
// Dequeue the current GBV (the next one moves into its place).
#define GBV_DEQUEUE(item) char* item = (char*)U32(lbl_8054DDF0, 0x2380C);     U32(lbl_8054DDF0, 0x2380C) = U32(lbl_8054DDF0, 0x23810);

// Pop one pointer from the pointer stack.
#define GBV_POP_PTR(dst) { lbl_8054DE20 -= 12; lbl_8054DE24 -= 1; dst = (MTH_tt_Vector3*)lbl_8054DE1C[lbl_8054DE24]; }

// d = s - d (paired-single form of the target's subtract; a macro so the asm stays in the caller).
#define GBV_M_VecSubFrom(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); \
    register float c, b, a, e; \
    asm { psq_l a, 0(_s), 0, 0; psq_l b, 0(_d), 0, 0; psq_l c, 8(_d), 1, 0; ps_sub b, a, b; psq_st b, 0(_d), 0, 0; \
          psq_l e, 8(_s), 1, 0; ps_sub c, e, c; psq_st c, 8(_d), 1, 0 } }

// BV_BoundingVolume: a kind word at +0, then the vptr at +4 (slot = 8 + 4*index).
struct GBV_BVBase { unsigned long kind; };
struct GBV_BV : GBV_BVBase {
    virtual void v0(); virtual void v1(); virtual void Set(MTH_tt_Vector3* box);              // +0x10
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void Get(MTH_tt_Vector3* box);                                                     // +0x34
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19();
    virtual long Test(unsigned long key, MTH_tt_Vector3* v);                                   // +0x58
};
// The GBV object itself: vptr at +0.
struct GBV_Self {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16();
    virtual void Notify(long what);                                                           // +0x4C
};
#define GBV_HELPER(self) (*(GBV_BV**)((char*)(self) + 0x28))


extern "C" long fn_80186AB8(char* self, MTH_tt_Vector3* v) {
    char* p = PTR(self, 0x18);
    if (U32(p, 0x18) & 0x08000000) {
        fn_801109FC(p, 1, 1);
    }
    return GBV_HELPER(self)->Test(U32(p, 0), v);
}

extern "C" char* fn_80186B24(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    MTH_tt_Vector3* v = fn_8007E678();
    fn_8007E434(fn_80186AB8(item, v));
    return pc + 4;
}

extern "C" void fn_80186C00(char* self, MTH_tt_Vector3* v) {
    MTH_tt_Vector3 a[3];
    GBV_HELPER(self)->Get(a);
    MTH_M_VecCopy(&a[1], v);
    GBV_HELPER(self)->Set(a);
}

extern "C" char* fn_80186C78(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    MTH_tt_Vector3* v = fn_8007E678();
    fn_80186C00(item, v);
    return pc + 4;
}

extern "C" void fn_80186D50(char* self, MTH_tt_Vector3* v) {
    MTH_tt_Vector3 a[3];
    GBV_HELPER(self)->Get(a);
    MTH_M_VecCopy(&a[2], v);
    GBV_HELPER(self)->Set(a);
}

extern "C" char* fn_80186DC8(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    MTH_tt_Vector3* v = fn_8007E678();
    fn_80186D50(item, v);
    return pc + 4;
}

extern "C" void fn_80186EA0(char* self, MTH_tt_Vector3* arg) {
    MTH_tt_Vector3 s[3];
    GBV_HELPER(self)->Get(s);
    MTH_tt_Vector3 t;
    MTH_Vec3Add(&t, &s[1], &s[2]);
    fn_800865BC(&t, lbl_8054F0DC);
    GBV_M_VecSubFrom(&t, arg);
    MTH_Vec3Add(&s[2], &s[2], &t);
    MTH_Vec3Add(&s[1], &s[1], &t);
    GBV_HELPER(self)->Set(s);
}

extern "C" char* fn_80186F64(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    MTH_tt_Vector3* v = fn_8007E678();
    fn_80186EA0(item, v);
    return pc + 4;
}

extern "C" unsigned long fn_8018703C() {
    return 0x20;
}

// Registers the three GBV natives with the script registry (key = u16 at +0xA plus 0x10000 / 0x20000 / 0x30000).
extern "C" void fn_80187044(char* self) {
    GBV_Reg a;
    memset(&a, 0, 12);
    a.fn = (void*)fn_8018710C;
    a.key = *(unsigned short*)(self + 0xa) + 0x10000;
    fn_80025B18(lbl_804B2904, a.key, &a);

    GBV_Reg b;
    memset(&b, 0, 12);
    b.fn = (void*)fn_8018720C;
    b.key = *(unsigned short*)(self + 0xa) + 0x20000;
    fn_80025B18(lbl_804B2904, b.key, &b);

    GBV_Reg c;
    memset(&c, 0, 12);
    c.fn = (void*)fn_8018730C;
    c.key = *(unsigned short*)(self + 0xa) + 0x30000;
    fn_80025B18(lbl_804B2904, c.key, &c);
}

extern "C" char* fn_8018710C(char* pc) {
    long idx = fn_8007E2C0();
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    fn_800C4748(item, idx);
    return pc + 4;
}

extern "C" void fn_801871E4(char* self, long idx, MTH_tt_Vector3* v) {
    MTH_tt_Vector3* d = (MTH_tt_Vector3*)(PTR(self, 0x20) + idx * 12);
    d->x = v->x;
    d->y = v->y;
    d->z = v->z;
}

// NONMATCHING: 99.7% logic verified; pc/vector registers swapped (r30/r29): the original inlines the pointer pop
// (fn_8007E678 body) through a helper whose temp is allocated after pc; inline helpers are not inlined here
extern "C" char* fn_8018720C(char* pc) {
    long idx;
    MTH_tt_Vector3* v;
    GBV_POP_PTR(v)
    idx = fn_8007E2C0();
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    fn_801871E4(item, idx, v);
    return pc + 4;
}

extern "C" char* fn_8018730C(char* pc) {
    GBV_RESOLVE_PENDING()
    GBV_DEQUEUE(item)
    ((OBJ*)PTR(item, 0x18))->UpdateBVChange(0);
    ((OBJ*)PTR(item, 0x18))->UpdateSecto();
    ((GBV_Self*)item)->Notify(2);
    return pc + 4;
}
