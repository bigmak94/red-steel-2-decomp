// Script API: DYN (dynamics). ZDM size/position/check natives, wall/ground report counts, uncol add/remove.
// Packet D0492, engine 0x800AB23C-0x800ABE00. Earlier packet D0479 covers 0x800AA2D0-0x800AB23C (DYN_800AA2D0.cpp).
#include "LyN/lyn.h"

#define U32AT(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTRAT(p, o) (*(char**)((char*)(p) + (o)))

struct DYN_Report { char pad[0xd0]; unsigned long flags; char pad2[0xe4 - 0xd4]; long next; };
struct DYN_ { char pad[0x24]; DYN_Report* reports; long active; char pad2[0x3c - 0x2c]; long wallFirst; };

// Non-virtual members used here (defined elsewhere). Only the offsets used here are declared.
struct DYN {
    char pad0[0x18];
    OBJ* link18;                         // +0x18: OBJ* handed to AddUncol of the second object
    void SetSize(long i, MTH_tt_Vector3* v);
    float f32_GetSize(long i);
    void ABBoxCoords();
    void AddUncol(OBJ* o);
    void RemoveUncol(OBJ* o);
};

extern char* lbl_8054DDF0;                  // script-VM globals (state word at +0x20000 + 0x380C)
extern char* lbl_8054DD84;                  // universe (ViD singleton)

// VM stack helpers
extern "C" long fn_8007E2C0();              // pop long
extern "C" float fn_8007F238();             // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();   // pop vector
extern "C" OBJ* fn_80090490();              // pop OBJ*
extern "C" void fn_8007E434(long);          // push long
extern "C" void fn_8007F298(float);         // push float
extern "C" void fn_8007F080(MTH_tt_Vector3* v);   // push vector

extern "C" void* fn_80076DE4(char*, char*, unsigned long, unsigned short);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);   // zero vector
extern "C" void fn_800A67BC(DYN* d, long i, MTH_tt_Vector3* out);
extern "C" long fn_800A6AB0(DYN* d, long i, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
extern "C" long fn_800A6D60(DYN* d, long i, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
extern "C" long fn_800A7014(DYN* d, long i);

// Resolve the pending request packed in the state word (common prologue of every native).
#define DYN_PENDING_RESOLVE() \
    { \
        char* s_ = lbl_8054DDF0 + 0x20000; \
        unsigned long v_ = U32AT(s_, 0x380C); \
        if (v_ & 1) { \
            if (v_ & 0x10000) { \
                U32AT(lbl_8054DDF0 + 0x20000, 0x380C) = (unsigned long)fn_80076DE4(lbl_8054DD84, PTRAT(lbl_8054DD84, 0xc) + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)(((unsigned long)(unsigned short)v_) >> 1)); \
            } else { \
                U32AT(lbl_8054DDF0 + 0x20000, 0x380C) = (unsigned long)fn_80076DE4(lbl_8054DD84, PTRAT(s_, 0x3804) + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)(((unsigned long)(unsigned short)v_) >> 1)); \
            } \
        } \
    }

// Dequeue the current DYN (the next one moves into its place).
#define DYN_DEQUEUE(dst) \
    { \
        (dst) = (DYN*)U32AT(lbl_8054DDF0 + 0x20000, 0x380C); \
        U32AT(lbl_8054DDF0 + 0x20000, 0x380C) = U32AT(lbl_8054DDF0 + 0x20000, 0x3810); \
    }

// Position natives: zero when out of range, otherwise a global-position query and a bounding-box refresh.
void DYN_ZDMGlobalPosGet_C(DYN* d, long i, MTH_tt_Vector3* out) {
    if (i >= (long)U32AT(d, 0x2B0)) {
        fn_8001594C(out);
        return;
    }
    fn_800A67BC(d, i, out);
    d->ABBoxCoords();
}

// NONMATCHING: 87.5% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AB288(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    long i = fn_8007E2C0();
    MTH_tt_Vector3 v;
    DYN_ZDMGlobalPosGet_C(d, i, &v);
    fn_8007F080(&v);
    return pc + 4;
}

void DYN_ZDMSizeSet_C(DYN* d, long i, MTH_tt_Vector3* v) {
    if (i < (long)U32AT(d, 0x2B0)) {
        d->SetSize(i, v);
        d->ABBoxCoords();
    }
}

// NONMATCHING: 88.5% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AB3AC(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    MTH_tt_Vector3* v = fn_8007E678();
    long i = fn_8007E2C0();
    DYN_ZDMSizeSet_C(d, i, v);
    return pc + 4;
}

// Byte table (stride 0x28, pointer at +0x2B4): -1 when out of range.
extern "C" long fn_800AB4A4(DYN* d, long i);

// NONMATCHING: 87.0% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AB4C8(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    long i = fn_8007E2C0();
    fn_8007E434(fn_800AB4A4(d, i));
    return pc + 4;
}

extern "C" long fn_800AB4A4(DYN* d, long i) {
    if (i >= (long)U32AT(d, 0x2B0)) return -1;
    return *(unsigned char*)(PTRAT(d, 0x2B4) + i * 0x28);
}

long DYN_ZDMCheckAndSet_C(DYN* d, long i, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    if (i >= (long)U32AT(d, 0x2B0)) return 0;
    long r = fn_800A6AB0(d, i, a, b);
    d->ABBoxCoords();
    return r;
}

// NONMATCHING: 88.3% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AB5F4(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    MTH_tt_Vector3* second;
    MTH_tt_Vector3* first;
    first = fn_8007E678();
    second = fn_8007E678();
    long i = fn_8007E2C0();
    fn_8007E434(DYN_ZDMCheckAndSet_C(d, i, second, first));
    return pc + 4;
}

extern "C" long fn_800AB6E8(DYN* d, long i, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    if (i >= (long)U32AT(d, 0x2B0)) return 0;
    long r = fn_800A6D60(d, i, a, b);
    d->ABBoxCoords();
    return r;
}

// NONMATCHING: 88.3% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AB738(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    MTH_tt_Vector3* second;
    MTH_tt_Vector3* first;
    first = fn_8007E678();
    second = fn_8007E678();
    long i = fn_8007E2C0();
    fn_8007E434(fn_800AB6E8(d, i, second, first));
    return pc + 4;
}

extern "C" long fn_800AB82C(DYN* d, long i);

// NONMATCHING: 87.0% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AB848(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    long i = fn_8007E2C0();
    fn_8007E434(fn_800AB82C(d, i));
    return pc + 4;
}

extern "C" long fn_800AB82C(DYN* d, long i) {
    if (i >= (long)U32AT(d, 0x2B0)) return 0;
    return fn_800A7014(d, i);
}

// Size getter: -1.0f (lbl_8054F080) when out of range.
float DYN_ZDMSizeGet_C(DYN* d, long i) {
    if (i >= (long)U32AT(d, 0x2B0)) return -1.0f;
    return d->f32_GetSize(i);
}

// NONMATCHING: 87.0% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800AB940(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    long i = fn_8007E2C0();
    fn_8007F298(DYN_ZDMSizeGet_C(d, i));
    return pc + 4;
}

// Walks the report list from wallFirst (next = -1 ends it) and counts reports with bit 0 set.
long DYN_WallReportNumberGet_C(DYN* dyn) {
    DYN_* d = (DYN_*)dyn;
    long n = 0;
    if (!d->active) return 0;
    for (unsigned long i = d->wallFirst; i != 0xFFFFFFFF; i = d->reports[i].next)
        if (d->reports[i].flags & 1) n++;
    return n;
}

// NONMATCHING: 86.2% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800ABA74(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    fn_8007E434(DYN_WallReportNumberGet_C(d));
    return pc + 4;
}

// Same walk as DYN_WallReportNumberGet_C, counting reports with bit 1 set.
long DYN_GroundReportNumberGet_C(DYN* dyn) {
    DYN_* d = (DYN_*)dyn;
    long n = 0;
    if (!d->active) return 0;
    for (unsigned long i = d->wallFirst; i != 0xFFFFFFFF; i = d->reports[i].next)
        if (d->reports[i].flags & 2) n++;
    return n;
}

// NONMATCHING: 86.2% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800ABB9C(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    fn_8007E434(DYN_GroundReportNumberGet_C(d));
    return pc + 4;
}

// Uncol add: the object joins d's list, and the object found at o+0x2C (type 0x15) gets d's link18 object.
void DYN_UnColAdd_C(DYN* d, OBJ* o) {
    if (o == 0) return;
    d->AddUncol(o);
    DYN* other = (DYN*)fn_80076DE4(lbl_8054DD84, (char*)o + 0x2c, 0x15, 0);
    if (other) other->AddUncol(d->link18);
}

// NONMATCHING: 86.8% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800ABCC8(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    DYN_UnColAdd_C(d, fn_80090490());
    return pc + 4;
}

void DYN_UnColRemove_C(DYN* d, OBJ* o) {
    if (o == 0) return;
    d->RemoveUncol(o);
    DYN* other = (DYN*)fn_80076DE4(lbl_8054DD84, (char*)o + 0x2c, 0x15, 0);
    if (other) other->RemoveUncol(d->link18);
}

// NONMATCHING: 86.8% handle-decode block register allocation differs (logic verified)
extern "C" char* fn_800ABDFC(char* pc) {
    DYN* d;
    DYN_PENDING_RESOLVE();
    DYN_DEQUEUE(d);
    DYN_UnColRemove_C(d, fn_80090490());
    return pc + 4;
}
