// MDF property natives and _C functions: ID get/set, control apply/render, Seti/Geti/Setf/Setv (packet D0458).
// Engine 0x80121F3C-0x80122984 (main.dol).
//
// Handle word at lbl_8054DDF0+0x2380C (next at +0x23810, consumed by every native). Bit 0 set = encoded
// reference (bit 16 selects the table base: universe+0x0C sub, or lbl_8054DDF0+0x23804 slot pool); bit 0 clear =
// a raw MDF pointer.
#include "LyN/lyn.h"

#define MDF_SLOT(n) virtual void s##n();
// Vtable slots: slot i is at vtable+0x08+4*i (no RTTI). Only the slots used here are typed.
struct MDF {
    MDF_SLOT(0) MDF_SLOT(1) MDF_SLOT(2) MDF_SLOT(3) MDF_SLOT(4) MDF_SLOT(5) MDF_SLOT(6) MDF_SLOT(7) MDF_SLOT(8) MDF_SLOT(9)
    MDF_SLOT(10) MDF_SLOT(11) MDF_SLOT(12) MDF_SLOT(13) MDF_SLOT(14) MDF_SLOT(15) MDF_SLOT(16) MDF_SLOT(17) MDF_SLOT(18) MDF_SLOT(19)
    MDF_SLOT(20) MDF_SLOT(21) MDF_SLOT(22) MDF_SLOT(23) MDF_SLOT(24) MDF_SLOT(25) MDF_SLOT(26) MDF_SLOT(27) MDF_SLOT(28) MDF_SLOT(29)
    MDF_SLOT(30) MDF_SLOT(31) MDF_SLOT(32) MDF_SLOT(33) MDF_SLOT(34)
    virtual void s35(long packed, long z);            // +0x94 Seti
    virtual void s36(long packed, float f);           // +0x98 Setf
    virtual void s37(long packed, MTH_tt_Vector3* v); // +0x9C Setv
    virtual long s38(long packed);                    // +0xA0 Geti
    virtual float s39(long packed);                   // +0xA4 Getf
    MDF_SLOT(40) MDF_SLOT(41)
    virtual void s42(long on, long zero);             // +0xB0 ControlApplySet
    virtual void s43(long on);                        // +0xB4 ControlRenderSet
    unsigned long flags;    // +0x04: bit 0x2 = apply, bit 0x8 = render
    char pad08[4];
    unsigned short id;      // +0x0C
    char pad0E[0xA];
    char* sub;              // +0x18: sub object, flags at +0x14 (0x40, 0x400)
};

extern char* lbl_8054DDF0;          // engine context
extern char* lbl_8054DD84;          // universe: +0x0C sub object, +0x18 table of object pointers
extern char* lbl_8054DE18;          // VM value buffer
extern char** lbl_8054DE1C;         // VM pointer stack
extern long lbl_8054DE20;           // VM stack byte cursor
extern long lbl_8054DE24;           // VM stack count

extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);  // ViD::po_ModifierGetByType
extern "C" long fn_8007E2C0();
extern "C" void fn_8007E434(long);

// Handle resolve (encoded or raw pointer) followed by the consume (next -> current).
#define MDF_RESOLVE_CONSUME(m) {                                                                       char* s_ = lbl_8054DDF0 + 0x20000;                                                                 unsigned long h_ = *(unsigned long*)(s_ + 0x380C);                                                 m = (MDF*)h_;                                                                                      if (h_ & 1) {                                                                                          if (h_ & 0x10000)                                                                                      m = (MDF*)fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DD84 + 0xC) + 0x18, (h_ & 0xffff0000) >> 17, (unsigned short)((h_ & 0xffff) >> 1));         else                                                                                                   m = (MDF*)fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2C, (h_ & 0xffff0000) >> 17, (unsigned short)((h_ & 0xffff) >> 1));     }                                                                                                  *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);         }

// Same, with the handle word in a caller-declared local (declared FIRST, it takes the register the resolved
// pointer ends up in; needed when three or more values stay live across the pops).
#define MDF_RESOLVE_CONSUME_H(h_, m) {                                                                     char* s_ = lbl_8054DDF0 + 0x20000;                                                                     h_ = *(unsigned long*)(s_ + 0x380C);                                                                   m = (MDF*)h_;                                                                                          if (h_ & 1) {                                                                                              if (h_ & 0x10000)                                                                                          m = (MDF*)fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DD84 + 0xC) + 0x18, (h_ & 0xffff0000) >> 17, (unsigned short)((h_ & 0xffff) >> 1));         else                                                                                                       m = (MDF*)fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2C, (h_ & 0xffff0000) >> 17, (unsigned short)((h_ & 0xffff) >> 1));     }                                                                                                      *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);         }

// VM stack pops (the body of fn_8007F238 / fn_8007E678 written out, as the target inlines them).
#define MDF_POP_F(dst) { lbl_8054DE20 -= 4; dst = *(float*)lbl_8054DE1C[--lbl_8054DE24]; }
#define MDF_POP_V(dst) { lbl_8054DE20 -= 12; dst = (MTH_tt_Vector3*)lbl_8054DE1C[--lbl_8054DE24]; }
// VM float push (the body of fn_8007F298 written out).
#define MDF_PUSH_F(v) { *(float*)(lbl_8054DE18 + lbl_8054DE20) = (v);                                  lbl_8054DE1C[lbl_8054DE24++] = lbl_8054DE18 + lbl_8054DE20; lbl_8054DE20 = lbl_8054DE20 + 4; }

unsigned short MDF_IDGet_C(MDF* m) { return m->id; }

extern "C" char* fn_80121F44(char* pc) {
    MDF* m;
    MDF_RESOLVE_CONSUME(m);
    fn_8007E434(MDF_IDGet_C(m));
    return pc + 4;
}

void MDF_IDSet_C(MDF* m, long id) { m->id = (unsigned short)id; }

extern "C" char* fn_8012200C(char* pc) {
    MDF* m;
    MDF_RESOLVE_CONSUME(m);
    MDF_IDSet_C(m, fn_8007E2C0());
    return pc + 4;
}

// Table lookup: universe slot idx (pointer at +0x18 + 4*idx), base = slot + 0x18.
extern "C" unsigned long fn_801220CC(long idx, unsigned long hi, unsigned long lo) {
    char* ent = *(char**)(lbl_8054DD84 + idx * 4 + 0x18);
    return fn_80076DE4(lbl_8054DD84, ent + 0x18, hi, lo);
}

extern "C" char* fn_801220F0(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    long c = fn_8007E2C0();
    long bu = (unsigned short)b;
    fn_8007E434(fn_801220CC(c, bu, a));
    return pc + 4;
}

void MDF_ControlApplySet_C(MDF* m, long on) {
    unsigned long old = m->flags;
    if (on) m->flags = old | 2;
    else m->flags = old & ~2UL;
    if ((m->flags & 0x40) || (*(unsigned long*)(m->sub + 0x14) & 0x400)) {
        if (!(old & 2) && (m->flags & 2)) m->s42(1, 0);
        else if ((old & 2) && !(m->flags & 2)) m->s42(0, 0);
    }
}

extern "C" char* fn_801221E4(char* pc) {
    MDF* m;
    MDF_RESOLVE_CONSUME(m);
    MDF_ControlApplySet_C(m, fn_8007E2C0());
    return pc + 4;
}

void MDF_ControlRenderSet_C(MDF* m, long on) {
    unsigned long old = m->flags;
    if (on) m->flags = old | 8;
    else m->flags = old & ~8UL;
    if (!(*(unsigned long*)(m->sub + 0x14) & 0x40)) return;
    unsigned long o8 = old & 8;
    if (o8 == 0 && (m->flags & 8)) { m->s43(1); return; }
    if (o8 == 0) return;
    if (m->flags & 8) return;
    m->s43(0);
}

extern "C" char* fn_8012233C(char* pc) {
    MDF* m;
    MDF_RESOLVE_CONSUME(m);
    MDF_ControlRenderSet_C(m, fn_8007E2C0());
    return pc + 4;
}

void MDF_Seti_C(MDF* m, long x, long y, long z) { m->s35((y << 16) | x, z); }

extern "C" char* fn_8012241C(char* pc) {
    unsigned long h;
    MDF* m;
    long x, y, z;
    MDF_RESOLVE_CONSUME_H(h, m);
    z = fn_8007E2C0();
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    MDF_Seti_C(m, x, y, z);
    return pc + 4;
}

long MDF_Geti_C(MDF* m, long x, long y) { return m->s38((y << 16) | x); }

extern "C" char* fn_80122520(char* pc) {
    MDF* m;
    long x, y;
    MDF_RESOLVE_CONSUME(m);
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    fn_8007E434(MDF_Geti_C(m, x, y));
    return pc + 4;
}

void MDF_Setf_C(MDF* m, long x, long y, float f) { m->s36((y << 16) | x, f); }

extern "C" char* fn_8012261C(char* pc) {
    MDF* m;
    long x, y;
    float f;
    MDF_RESOLVE_CONSUME(m);
    MDF_POP_F(f);
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    MDF_Setf_C(m, x, y, f);
    return pc + 4;
}

extern "C" char* fn_80122744(char* pc) {
    MDF* m;
    long x, y;
    MDF_RESOLVE_CONSUME(m);
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    float f = m->s39((y << 16) | x);
    MDF_PUSH_F(f);
    return pc + 4;
}

void MDF_Setv_C(MDF* m, long x, long y, MTH_tt_Vector3* v) { m->s37((y << 16) | x, v); }

extern "C" char* fn_8012287C(char* pc) {
    MDF* m;
    long x, y;
    MTH_tt_Vector3* v;
    MDF_RESOLVE_CONSUME(m);
    MDF_POP_V(v);
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    MDF_Setv_C(m, x, y, v);
    return pc + 4;
}
