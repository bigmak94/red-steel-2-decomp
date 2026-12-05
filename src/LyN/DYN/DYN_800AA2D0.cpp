// Dynamics (DYN) script API: report getters (V/F/I), wall/ground flags, the 0x2DC..0x2E4 float fields, shape
// count and the ZDM local position natives. Packet D0479, engine 0x800AA2D0-0x800AB23C.
// Script-VM handle: the current DYN* is resolved and dequeued from lbl_8054DDF0 (+0x2380C / +0x23810) exactly as in
// the ACT mixing natives (ACT_8008AFC4.cpp). Raw DYN offsets used here (from the asm):
//   +0x2B0 shape count (long), +0x34 report flags (bit 0 = wall report, bit 1 = ground report),
//   +0x2DC / +0x2E0 / +0x2E4 floats read and written by the natives.
#include "LyN/lyn.h"

#define U32AT(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTRAT(p, o) (*(char**)((char*)(p) + (o)))
#define FLTAT(p, o) (*(float*)((char*)(p) + (o)))

struct DYN {
    // Vtable slots: index N sits at 8 + 4*N. Slot 26 (offset 0x70) is called by DYN_ZDMLocalPosSet_C.
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();
    virtual void vf5();  virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26();
    void SetLocalPos(long i, MTH_tt_Vector3* v);
    void GetLocalPos(long i, MTH_tt_Vector3* out);
    void ABBoxCoords();
};

extern char* lbl_8054DDF0;                  // script-VM globals (see header)
extern char* lbl_8054DD84;                  // universe (ViD singleton)
extern void** lbl_8054DE1C;                 // pointer stack base
extern unsigned long lbl_8054DE20;          // pointer stack byte cursor
extern unsigned long lbl_8054DE24;          // pointer stack count

// VM stack helpers
extern "C" long fn_8007E2C0();              // pop long
extern "C" float fn_8007F238();             // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();   // pop vector
extern "C" void fn_8007E434(long);          // push long
extern "C" void fn_8007F298(float);         // push float
extern "C" void fn_8007F080(MTH_tt_Vector3* v);   // push vector

extern "C" void* fn_80076DE4(char*, char*, unsigned long, unsigned short);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);   // zero vector
extern "C" void fn_800A5BBC(DYN* d, long a, long b, long c, MTH_tt_Vector3* out, float* f, long* i);

// Resolve the pending request packed in the state word (common prologue of every native).
#define DYN_PENDING_RESOLVE()                                                                         {                                                                                                     char* s_ = lbl_8054DDF0 + 0x20000;                                                                unsigned long v_ = U32AT(s_, 0x380C);                                                             if (v_ & 1) {                                                                                         if (v_ & 0x10000) {                                                                                   U32AT(lbl_8054DDF0 + 0x20000, 0x380C) = (unsigned long)fn_80076DE4(lbl_8054DD84,                                   PTRAT(lbl_8054DD84, 0xc) + 0x18,                                                                  (v_ & 0xFFFF0000) >> 17,                                                                          (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));                 } else {                                                                                              U32AT(lbl_8054DDF0 + 0x20000, 0x380C) = (unsigned long)fn_80076DE4(lbl_8054DD84,                                   PTRAT(s_, 0x3804) + 0x2c,                                                                         (v_ & 0xFFFF0000) >> 17,                                                                          (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));                 }                                                                                             }                                                                                             }

// Dequeue the current DYN (the next one moves into its place).
#define DYN_DEQUEUE(dst)                                                                          \
    {                                                                                             \
        (dst) = (DYN*)U32AT(lbl_8054DDF0 + 0x20000, 0x380C);                                      \
        U32AT(lbl_8054DDF0 + 0x20000, 0x380C) = U32AT(lbl_8054DDF0 + 0x20000, 0x3810);            \
    }

// Pop one pointer from the pointer stack (ACT_PTR_POP_INLINE).
#define DYN_PTR_POP(dst)                                                                              {                                                                                                     unsigned long sp_ = lbl_8054DE20;                                                                 unsigned long n_ = lbl_8054DE24;                                                                  lbl_8054DE20 = sp_ - 4;                                                                           unsigned long m_ = n_ - 1;                                                                        lbl_8054DE24 = m_;                                                                                (dst) = lbl_8054DE1C[m_];                                                                     }

// Report getters (the _C functions are straight-line, so the natives below inline them).
void DYN_ReportGetV_C(DYN* d, long a, long b, long c, MTH_tt_Vector3* out) {
    float f;
    long i;
    fn_800A5BBC(d, a, b, c, out, &f, &i);
}

// NONMATCHING: 88.7% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AA2F8(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    long a, b, c;
    c = fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    MTH_tt_Vector3 v;
    float f;
    long i;
    fn_800A5BBC(d, a, b, c, &v, &f, &i);
    fn_8007F080(&v);
    return pc + 4;
}

// NONMATCHING: 89.0% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AA3FC(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    long a, b, c;
    c = fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    MTH_tt_Vector3 v;
    float f;
    long i;
    fn_800A5BBC(d, a, b, c, &v, &f, &i);
    fn_8007F298(f);
    return pc + 4;
}

long DYN_ReportGetI_C(DYN* d, long a, long b, long c) {
    MTH_tt_Vector3 v;
    float f;
    long i;
    fn_800A5BBC(d, a, b, c, &v, &f, &i);
    return i;
}

// NONMATCHING: 88.6% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AA538(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    long a, b, c;
    c = fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    MTH_tt_Vector3 v;
    float f;
    long i;
    fn_800A5BBC(d, a, b, c, &v, &f, &i);
    fn_8007E434(i);
    return pc + 4;
}

long DYN_HasWallReport_C(DYN* d) {
    return (U32AT(d, 0x34) & 1) != 0;
}

// NONMATCHING: 87.0% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AA650(char* pc) {
    DYN_PENDING_RESOLVE();
    DYN* d;
    DYN_DEQUEUE(d);
    fn_8007E434(DYN_HasWallReport_C(d));
    return pc + 4;
}

long DYN_HasGroundReport_C(DYN* d) {
    return (U32AT(d, 0x34) & 2) != 0;
}

// NONMATCHING: 87.0% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AA740(char* pc) {
    DYN_PENDING_RESOLVE();
    DYN* d;
    DYN_DEQUEUE(d);
    fn_8007E434(DYN_HasGroundReport_C(d));
    return pc + 4;
}

// NONMATCHING: 89.1% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AA81C(char* pc) {
    DYN_PENDING_RESOLVE();
    {
        U32AT(lbl_8054DDF0 + 0x20000, 0x380C) = U32AT(lbl_8054DDF0 + 0x20000, 0x3810);
    }
    void* p;
    DYN_PTR_POP(p);
    unsigned long w = *(unsigned long*)p;
    if (w & 1) {
        if (w & 0x10000) {
            fn_80076DE4(lbl_8054DD84, PTRAT(lbl_8054DD84, 0xc) + 0x18,
                        (w & 0xFFFF0000) >> 17,
                        (unsigned short)(((unsigned long)(unsigned short)w) >> 1));
        } else {
            fn_80076DE4(lbl_8054DD84, PTRAT(lbl_8054DDF0 + 0x20000, 0x3804) + 0x2c,
                        (w & 0xFFFF0000) >> 17,
                        (unsigned short)(((unsigned long)(unsigned short)w) >> 1));
        }
    }
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 85.7% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AA978(char* pc) {
    DYN_PENDING_RESOLVE();
    U32AT(lbl_8054DDF0 + 0x20000, 0x380C) = U32AT(lbl_8054DDF0 + 0x20000, 0x3810);
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 86.2% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AAA40(char* pc) {
    DYN_PENDING_RESOLVE();
    DYN* d;
    DYN_DEQUEUE(d);
    FLTAT(d, 0x2DC) = fn_8007F238();
    return pc + 4;
}

// NONMATCHING: 86.2% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AAB10(char* pc) {
    DYN_PENDING_RESOLVE();
    DYN* d;
    DYN_DEQUEUE(d);
    fn_8007F298(FLTAT(d, 0x2DC));
    return pc + 4;
}

// NONMATCHING: 86.2% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AABE0(char* pc) {
    DYN_PENDING_RESOLVE();
    DYN* d;
    DYN_DEQUEUE(d);
    FLTAT(d, 0x2E0) = fn_8007F238();
    return pc + 4;
}

// NONMATCHING: 86.2% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AACB0(char* pc) {
    DYN_PENDING_RESOLVE();
    DYN* d;
    DYN_DEQUEUE(d);
    fn_8007F298(FLTAT(d, 0x2E0));
    return pc + 4;
}

// NONMATCHING: 86.2% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AAD80(char* pc) {
    DYN_PENDING_RESOLVE();
    DYN* d;
    DYN_DEQUEUE(d);
    FLTAT(d, 0x2E4) = fn_8007F238();
    return pc + 4;
}

// NONMATCHING: 86.2% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AAE50(char* pc) {
    DYN_PENDING_RESOLVE();
    DYN* d;
    DYN_DEQUEUE(d);
    fn_8007F298(FLTAT(d, 0x2E4));
    return pc + 4;
}

// NONMATCHING: 86.2% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AAF20(char* pc) {
    DYN_PENDING_RESOLVE();
    DYN* d;
    DYN_DEQUEUE(d);
    fn_8007E434(U32AT(d, 0x2B0));
    return pc + 4;
}

void DYN_ZDMLocalPosSet_C(DYN* d, long i, MTH_tt_Vector3* v) {
    if (i < (long)U32AT(d, 0x2B0)) {
        d->SetLocalPos(i, v);
        d->vf26();
        d->ABBoxCoords();
    }
}

// NONMATCHING: 87.5% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AB044(char* pc) {
    DYN_PENDING_RESOLVE();
    DYN* d;
    DYN_DEQUEUE(d);
    MTH_tt_Vector3* v = fn_8007E678();
    long i = fn_8007E2C0();
    DYN_ZDMLocalPosSet_C(d, i, v);
    return pc + 4;
}

void DYN_ZDMLocalPosGet_C(DYN* d, long i, MTH_tt_Vector3* out) {
    if (i >= (long)U32AT(d, 0x2B0)) {
        fn_8001594C(out);
        return;
    }
    d->GetLocalPos(i, out);
}

// NONMATCHING: 88.7% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AB140(char* pc) {
    DYN_PENDING_RESOLVE();
    DYN* d;
    DYN_DEQUEUE(d);
    long i = fn_8007E2C0();
    MTH_tt_Vector3 v;
    if (i >= (long)U32AT(d, 0x2B0)) {
        fn_8001594C(&v);
    } else {
        d->GetLocalPos(i, &v);
    }
    fn_8007F080(&v);
    return pc + 4;
}
