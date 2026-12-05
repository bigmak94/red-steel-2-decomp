// Engine: TRG skidmark script natives (0x8012FCCC-0x801309F0). The natives pop a trail object from the
// context handle stack (lbl_8054DDF0: cur at +0x2380C, next at +0x23810; a cur with bit 0 set is an encoded
// handle, resolved through fn_80076DE4 first) and then update the trail state (TRG+0x244).
// Natives take pc and return pc + 4. Records of 0x40 bytes live at TRG_tt_Skid_.p3c.
#include "LyN/lyn.h"

struct TRG_Skid_ {
    unsigned long a00;      // 0x00
    unsigned long a04;      // 0x04 state (-1 idle, 1 start, 2 running)
    unsigned long a08;      // 0x08 record count
    char p0c[0x08];         // 0x0C
    unsigned long a14;      // 0x14
    char p18[0x04];         // 0x18
    unsigned long a1c;      // 0x1C flags (bit 1 = set by fn_80130148)
    char p20[0x0C];         // 0x20
    float f2c;              // 0x2C
    unsigned long a30;      // 0x30
    unsigned long a34;      // 0x34 link capacity
    unsigned long a38;      // 0x38
    char* p3c;              // 0x3C record table (0x40-byte records)
    char p40[0x04];         // 0x40
    unsigned long a44;      // 0x44
    unsigned long a48;      // 0x48
    char p4c[0x14];         // 0x4C
    unsigned long a60;      // 0x60
    char p64[0x1C];         // 0x64
    unsigned long a80;      // 0x80
    char p84[0x0C];         // 0x84
    void* links;            // 0x90
    char p94[0x04];         // 0x94
    unsigned long a98;      // 0x98
};

// one 0x40-byte record of the table at TRG_Skid_.p3c
struct TRG_Rec_ {
    char p00[0x04];
    float f04;              // 0x04
    MTH_tt_Vector3 v08;     // 0x08
    MTH_tt_Vector3 v14;     // 0x14
    unsigned long a20;      // 0x20
    char p24[0x1C];
};

struct TRG {
    char pad000[0x23C];
    unsigned long state;    // 0x23C (K3D DumObj state: 1 = start, 2 = running, 4 = records)
    char pad240[0x04];
    TRG_Skid_* skid;        // 0x244
    void Rectangles_Create();
};

extern char* lbl_8054DDF0;  // context handle stack (TRG_Ctx_)
extern char* lbl_8054DD84;  // universe
extern char* lbl_8054DE1C;  // pointer stack base
extern long lbl_8054DE20;   // pointer stack byte counter
extern long lbl_8054DE24;   // pointer stack index

extern "C" long fn_8007E2C0();                                              // SCR_Pop_i32
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" void fn_8008059C(MTH_tt_Vector3* v);                             // zero a vector
extern "C" void fn_8012EBD4(TRG* t, long v, long flag);
extern "C" void fn_8013119C(TRG* t);
extern "C" void fn_80130DC8(TRG* t);                                        // trail clear body (unnamed)
extern "C" void fn_80131BEC(TRG* t, unsigned long v);
extern "C" void fn_80130148(TRG* t, long v);
extern "C" void fn_8013025C(TRG* t, long v);
extern "C" void fn_80130368(TRG* t);
extern "C" void fn_80130548(TRG* t, unsigned long idx, MTH_tt_Vector3* v);
extern "C" void fn_80130668(TRG* t, unsigned long idx, MTH_tt_Vector3* v);
extern "C" void fn_80130794(TRG* t, unsigned long idx, float f);
extern "C" void fn_801308E4(TRG* t, unsigned long idx);
extern "C" void fn_801309F0(TRG* t, unsigned long idx);

// Pops the current trail from the context handle stack into T: resolves an encoded handle first, then cur = next.
// Same macro shape as RPS_RESOLVE_POP in render_801AD198.cpp (u16 type parameter, universe local in the 0x10000 branch).
struct TRG_Uni_ { char pad0[0xC]; char* p0c; };
struct TRG_Ctx_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };
#define TRG_POP_HEAD(T)                                                                          \
    do {                                                                                         \
        unsigned long v_ = ((TRG_Ctx_*)lbl_8054DDF0)->cur;                                       \
        if (v_ & 1) {                                                                            \
            if (v_ & 0x10000) {                                                                  \
                TRG_Uni_* u_ = (TRG_Uni_*)lbl_8054DD84;                                          \
                ((TRG_Ctx_*)lbl_8054DDF0)->cur = fn_80076DE4(u_, u_->p0c + 0x18,                 \
                    (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));              \
            } else {                                                                             \
                ((TRG_Ctx_*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84,                       \
                    ((TRG_Ctx_*)lbl_8054DDF0)->p23804 + 0x2c,                                    \
                    (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));              \
            }                                                                                    \
        }                                                                                        \
        (T) = (TRG*)((TRG_Ctx_*)lbl_8054DDF0)->cur;                                              \
        ((TRG_Ctx_*)lbl_8054DDF0)->cur = ((TRG_Ctx_*)lbl_8054DDF0)->next;                        \
    } while (0)

// Pops one pointer from the pointer stack (P receives it).
#define TRG_POP_PTR(P)                                                \
    {                                                                 \
        lbl_8054DE20 = lbl_8054DE20 - 4;                              \
        lbl_8054DE24 = lbl_8054DE24 - 1;                              \
        (P) = ((void**)lbl_8054DE1C)[lbl_8054DE24];                   \
    }

extern "C" char* fn_8012FCCC(char* pc) {
    TRG* t;
    TRG_POP_HEAD(t);
    if (t->state == 2) fn_8013119C(t);
    return pc + 4;
}

// EQUIVALENT: the target calls 0x80130DC8, a label inside fn_80130DB4 (no symbol of its own in
// config/RD2E41/symbols.txt: fn_80130DB4 is two functions, the first tail-branching into the second).
void TRG_Skid_ClearAllPos_C(TRG* t) {
    if (t->state != 2) return;
    fn_80130DC8(t);
}

// EQUIVALENT: the target calls 0x80130DC8, a label inside fn_80130DB4 (no symbol of its own in
// config/RD2E41/symbols.txt: fn_80130DB4 is two functions, the first tail-branching into the second).
extern "C" char* fn_8012FDB8(char* pc) {
    TRG* t;
    TRG_POP_HEAD(t);
    if (t->state == 2) fn_80130DC8(t);
    return pc + 4;
}

extern "C" char* fn_8012FE90(char* pc) {
    TRG* t;
    TRG_POP_HEAD(t);
    if (t->state == 1) t->Rectangles_Create();
    return pc + 4;
}

extern "C" char* fn_8012FF68(char* pc) {
    TRG* t;
    TRG_POP_HEAD(t);
    long v = fn_8007E2C0();
    if (v >= 0 && t->state == 1) fn_8012EBD4(t, v, 1);
    return pc + 4;
}

extern "C" char* fn_80130058(char* pc) {
    TRG* t;
    TRG_POP_HEAD(t);
    long v = fn_8007E2C0();
    if (v >= 0 && t->state == 1) fn_8012EBD4(t, v, 0);
    return pc + 4;
}

extern "C" char* fn_80130184(char* pc) {
    TRG* t;
    TRG_POP_HEAD(t);
    long v = fn_8007E2C0();
    fn_80130148(t, v);
    return pc + 4;
}

// fn_80130148 is out of line in the original (called by fn_80130184): defined after its caller.
extern "C" void fn_80130148(TRG* t, long v) {
    if (t->state != 1) return;
    if (v != 0) {
        t->skid->a1c = t->skid->a1c | 2;
    } else {
        t->skid->a1c = t->skid->a1c & ~2UL;
    }
}

extern "C" char* fn_80130274(char* pc) {
    TRG* t;
    TRG_POP_HEAD(t);
    void* p;
    TRG_POP_PTR(p);
    fn_8013025C(t, *(long*)p);
    return pc + 4;
}

// fn_8013025C is out of line in the original (called by fn_80130274): defined after its caller.
extern "C" void fn_8013025C(TRG* t, long v) {
    if (t->state != 1) return;
    t->skid->a60 = v;
}

extern "C" char* fn_80130384(char* pc) {
    TRG* t;
    TRG_POP_HEAD(t);
    fn_80130368(t);
    return pc + 4;
}

// fn_80130368 is out of line in the original (called by fn_80130384): defined after its caller.
extern "C" void fn_80130368(TRG* t) {
    if (t->state != 1) return;
    t->skid->a60 = 0;
}

void TRG_Skid_StartStop_C(TRG* t, long v) {
    if (t->state != 2) return;
    fn_80131BEC(t, v);
}

extern "C" char* fn_80130464(char* pc) {
    TRG* t;
    TRG_POP_HEAD(t);
    long v = fn_8007E2C0();
    if (t->state == 2) fn_80131BEC(t, v);
    return pc + 4;
}

extern "C" char* fn_80130584(char* pc) {
    TRG* t;
    TRG_POP_HEAD(t);
    MTH_tt_Vector3 zero;
    fn_8008059C(&zero);
    unsigned long idx = fn_8007E2C0();
    fn_80130548(t, idx, &zero);
    return pc + 4;
}

// fn_80130548 is out of line in the original (called by fn_80130584): defined after its caller.
extern "C" void fn_80130548(TRG* t, unsigned long idx, MTH_tt_Vector3* v) {
    if (t->state != 4) return;
    TRG_Skid_* s = t->skid;
    if (idx >= s->a08) return;
    TRG_Rec_* r = (TRG_Rec_*)(s->p3c + idx * 0x40);
    MTH_M_VecCopy(&r->v08, v);
}

extern "C" char* fn_801306B0(char* pc) {
    TRG* t;
    TRG_POP_HEAD(t);
    MTH_tt_Vector3 zero;
    fn_8008059C(&zero);
    unsigned long idx = fn_8007E2C0();
    fn_80130668(t, idx, &zero);
    return pc + 4;
}

// fn_80130668 is out of line in the original (called by fn_801306B0): defined after its caller.
extern "C" void fn_80130668(TRG* t, unsigned long idx, MTH_tt_Vector3* v) {
    if (t->state != 4) return;
    if (idx >= t->skid->a08) return;
    t->skid->a14 = 7;
    TRG_Rec_* r = (TRG_Rec_*)(t->skid->p3c + idx * 0x40);
    MTH_M_VecCopy(&r->v14, v);
}

extern "C" char* fn_801307C4(char* pc) {
    TRG* t;
    TRG_POP_HEAD(t);
    void* p;
    TRG_POP_PTR(p);
    float f = *(float*)p;
    unsigned long idx = fn_8007E2C0();
    fn_80130794(t, idx, f);
    return pc + 4;
}

// fn_80130794 is out of line in the original (called by fn_801307C4): defined after its caller.
extern "C" void fn_80130794(TRG* t, unsigned long idx, float f) {
    if (t->state != 4) return;
    TRG_Skid_* s = t->skid;
    if (idx >= s->a08) return;
    TRG_Rec_* r = (TRG_Rec_*)(s->p3c + idx * 0x40);
    r->f04 = f;
}

extern "C" char* fn_80130918(char* pc) {
    TRG* t;
    TRG_POP_HEAD(t);
    unsigned long idx = fn_8007E2C0();
    fn_801308E4(t, idx);
    return pc + 4;
}

// fn_801308E4 is out of line in the original (called by fn_80130918): defined after its caller.
extern "C" void fn_801308E4(TRG* t, unsigned long idx) {
    if (t->state != 4) return;
    TRG_Skid_* s = t->skid;
    if (idx >= s->a08) return;
    TRG_Rec_* r = (TRG_Rec_*)(s->p3c + idx * 0x40);
    r->a20 = 1;
}

extern "C" void fn_801309F0(TRG* t, unsigned long idx) {
    if (t->state != 4) return;
    TRG_Skid_* s = t->skid;
    if (idx >= s->a08) return;
    TRG_Rec_* r = (TRG_Rec_*)(s->p3c + idx * 0x40);
    if (r->a20 == 1) r->a20 = 2;
}
