// LOO module (packet D0417): main.dol 0x800BE6B8-0x800BF14C. MSSG slot-pair natives: the pair at
// lbl_8054DDF0+0x2380C (current) / +0x23810 (next) is taken, a handle (bit 0) is resolved through fn_80076DE4 first.
#include "LyN/lyn.h"

struct MSSG { char p0[0x20]; char* base; unsigned long stride; char p28[4]; unsigned long count; };   // record array
struct MSSG_tt_Struct_ { char p0[8]; void* owner; char p10[0x9c - 0x0c]; };                          // 0x9C record
struct LOO_Universe { char pad[0x0c]; void* x0c; };

extern LOO_Universe* lbl_8054DD84;                 // universe
extern void* lbl_8054DDF0;                         // engine state pointer; slot pairs at +0x20000 (see BVO_8017DF88)
extern void* lbl_8054DE1C;                         // pointer stack base
extern long lbl_8054DE24;                          // pointer stack count
extern "C" void* fn_80076DE4(void* u, void* pool, unsigned long index, unsigned long gen);   // resolves a handle
extern "C" long fn_8007E2C0();                     // pop long
extern "C" void* fn_8007E2EC();                    // pop pointer
extern "C" void fn_8007E434(long v);               // push long
extern "C" void fn_800254D8(void* o, unsigned long idx);
extern "C" void fn_80025170(void* p);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" long LOA_pt_KeySearchRealAddress__FUlUl(unsigned long, unsigned long);
extern "C" long fn_800BE6A0(MSSG* self, long idx);
extern "C" long fn_800BE794(MSSG* self, long idx);
void* SCR_GetCurrentObj2();
void SCR_Push(const void* p, unsigned long n);
void MSSG_Push_C(MSSG* self, MSSG_tt_Struct_* st, long n);
void MSSG_PopFirst_C(MSSG* self, MSSG_tt_Struct_* out);

// Takes the current slot of the pair (resolving a handle first) into cur and advances the pair.
#define LOO_SLOT_TAKE(dst) {     char* ep = (char*)lbl_8054DDF0 + 0x20000;     unsigned long v = *(unsigned long*)(ep + 0x380c);     if (v & 1) {         if (v & 0x10000) {             *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, (char*)lbl_8054DD84->x0c + 0x18, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));         } else {             *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(ep + 0x3804) + 0x2c, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));         }     }     dst = *(void**)((char*)lbl_8054DDF0 + 0x2380c);     *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); }

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BE6B8(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BE6A0((MSSG*)cur, idx));
    return pc + 4;
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BE7AC(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BE794((MSSG*)cur, idx));
    return pc + 4;
}

// fn_800BE794 is defined after its caller fn_800BE7AC: the target calls it out of line (it would be inlined otherwise).
extern "C" long fn_800BE794(MSSG* self, long idx) {
    return *(long*)((char*)self->base + idx * self->stride + 0x5c);
}

extern "C" void fn_800BE888(MSSG* self, unsigned long idx, void* dst) {
    if (idx < self->count) {
        memcpy(dst, (char*)self->base + idx * self->stride, 0x9c);
    } else {
        memset(dst, 0, 0x9c);
    }
}

// NONMATCHING: 91.5% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BE8C4(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    MSSG_tt_Struct_ rec;
    long idx = fn_8007E2C0();
    fn_800BE888((MSSG*)cur, idx, &rec);
    SCR_Push(&rec, 0x9c);
    return pc + 4;
}

extern "C" void fn_800BE9AC(MSSG* self, unsigned long idx, void* dst) {
    if (idx < self->count) {
        memcpy(dst, (char*)self->base + idx * self->stride, 0x9c);
    } else {
        memset(dst, 0, 0x9c);
    }
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BE9E8(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    void* dst = fn_8007E2EC();
    long idx = fn_8007E2C0();
    fn_800BE9AC((MSSG*)cur, idx, dst);
    return pc + 4;
}

// NONMATCHING: 92% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BEACC(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    void* src = fn_8007E2EC();
    long idx = fn_8007E2C0();
    MSSG* m = (MSSG*)cur;
    memcpy((char*)m->base + idx * m->stride, src, 0x9c);
    return pc + 4;
}

// NONMATCHING: 99% search loop register choice (bdnz form)
extern "C" long fn_800BEBBC(MSSG* self, unsigned long key) {
    unsigned long i;
    for (i = 0; i < self->count; i++) {
        if (*(unsigned long*)((char*)self->base + i * self->stride) == key) return i;
    }
    return -1;
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BEC00(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long key = fn_8007E2C0();
    fn_8007E434(fn_800BEBBC((MSSG*)cur, key));
    return pc + 4;
}

extern "C" char* fn_800BECDC(char* pc) {
    memset(((void**)lbl_8054DE1C)[lbl_8054DE24 - 1], 0, 0x9c);
    return pc + 4;
}

extern "C" void fn_800BED28(long a, unsigned long key, unsigned long gen, MSSG_tt_Struct_* st, long extra) {
    if (a == -1) {
        char* p = (char*)LOA_pt_KeySearchRealAddress__FUlUl(key, 0);
        if (p) {
            MSSG* h = (MSSG*)fn_80076DE4(lbl_8054DD84, p + 0x2c, 2, gen);
            if (h) MSSG_Push_C(h, st, 0);
        }
    }
}

// NONMATCHING: 98% pop result register allocation
extern "C" char* fn_800BED9C(char* pc) {
    long p1 = fn_8007E2C0();
    void* p2 = fn_8007E2EC();
    long p3 = fn_8007E2C0();
    long p4 = fn_8007E2C0();
    long p5 = fn_8007E2C0();
    fn_800BED28(p5, p4, p3, (MSSG_tt_Struct_*)p2, p1);
    return pc + 4;
}

extern "C" char* fn_800BEE00(char* pc) {
    fn_8007E2C0();
    fn_8007E2EC();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" void fn_800BEE40(char* pool, long idx, unsigned long gen, MSSG_tt_Struct_* src, long extra) {
    MSSG_tt_Struct_ rec;
    memcpy(&rec, src, 0x9c);
    if (rec.owner == 0) rec.owner = SCR_GetCurrentObj2();
    if (idx == -1 && pool != 0) {
        MSSG* h = (MSSG*)fn_80076DE4(lbl_8054DD84, pool + 0x2c, 2, gen);
        if (h) MSSG_Push_C(h, &rec, 0);
    }
}

// NONMATCHING: 99% pool-stack pop register allocation
extern "C" char* fn_800BEECC(char* pc) {
    char* pool = *(char**)((char*)lbl_8054DDF0 + 0x23804);
    *(void**)((char*)lbl_8054DDF0 + 0x23804) = *(void**)((char*)lbl_8054DDF0 + 0x23808);
    long p1 = fn_8007E2C0();
    void* p2 = fn_8007E2EC();
    long p3 = fn_8007E2C0();
    long p4 = fn_8007E2C0();
    fn_800BEE40(pool, p4, p3, (MSSG_tt_Struct_*)p2, p1);
    return pc + 4;
}

void MSSG_PopFirst_C(MSSG* self, MSSG_tt_Struct_* out) {
    if (self->count != 0) {
        memcpy(out, self->base, 0x9c);
        fn_800254D8((char*)self + 0x20, 0);
    } else {
        memset(out, 0, 0x9c);
    }
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BEFA0(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    MSSG_tt_Struct_ rec;
    MSSG_PopFirst_C((MSSG*)cur, &rec);
    SCR_Push(&rec, 0x9c);
    return pc + 4;
}

// NONMATCHING: 90.5% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BF07C(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    fn_80025170((char*)cur + 0x20);
    return pc + 4;
}
