// ACT current-item accessors and script natives (packet D0489): engine 0x8008EDD0-0x8008FBE8.
// Layouts (raw offsets, from the asm):
//   ACT: +0x30 current slot pointer; slots 0..4 are the consecutive pointers at +0x30 + 4*i.
//   slot: +0x40 owner pointer (owner +0x140 u8 = frame count), +0x44 record (u16 +0xA = signal bits),
//         +0x48 u16 / +0x4A u8 item fields, +0x4C float play speed, +0x17E u8 (bit 0x2 = usable layer),
//         +0x1B7 u8 blend duration, +0x1BC float blend time.
//   ACT +0xE8: segment table (fn_8008E254 lookup by key, value = segment list).
//   segment (6 bytes): u16 kind, u16 start, u16 len; segment list: +0x0 items, +0x4 count.
//   Script-VM globals and the "current ACT" handle queue: see ACT_8008DB5C.cpp.
#include "LyN/lyn.h"

#define U8AT(p, o)  (*(unsigned char*)((char*)(p) + (o)))
#define U16AT(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define PTRAT(p, o) (*(char**)((char*)(p) + (o)))
#define FLTAT(p, o) (*(float*)((char*)(p) + (o)))

struct ACT_Seg_ { unsigned short kind; unsigned short start; unsigned short len; };
struct ACT_SegList_ { ACT_Seg_** items; unsigned long count; };

extern void* lbl_8054DDF0;                  // script-VM globals (handle queue at +0x2380C, next at +0x23810)
extern void* lbl_8054DD84;                  // universe (ViD singleton)
extern float lbl_8054F060;                  // 0.0f

extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
extern "C" long fn_8007E2C0();              // pop long
extern "C" float fn_8007F238();             // pop float
extern "C" void* fn_8007E2EC();             // pop pointer
extern "C" void fn_8007E434(long v);        // push long
extern "C" void fn_8007F298(float v);       // push float

extern "C" unsigned long fn_80085200(unsigned short v, long mode, float t);
extern "C" void fn_800837F8(ACT*, long, float);
extern "C" void fn_80083A08(ACT*, unsigned long, unsigned char);
extern "C" void fn_80083A1C(ACT*, unsigned long, float);
extern "C" long fn_800865D8(ACT*, long);
extern "C" long fn_80087370(ACT*, long);
extern "C" long fn_8008CA54(ACT*, unsigned short, unsigned char);
extern "C" long fn_8008E254(char* table, unsigned long key, void** out);

// Takes the current ACT: the handle at lbl_8054DDF0 + 0x2380C is resolved when bit 0 is set (bit 16 selects the
// universe pool, otherwise the ACT slot pool at +0x23804); the pending handle at +0x23810 then becomes current.
#define ACT_TAKE(dst) { \
    unsigned long v_ = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c); \
    if (v_ & 1) { \
        if (v_ & 0x10000) { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xFFFF0000) >> 17, (v_ & 0xFFFF) >> 1); \
        } else { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (v_ & 0xFFFF0000) >> 17, (v_ & 0xFFFF) >> 1); \
        } \
    } \
    dst = (ACT*)*(char**)((char*)lbl_8054DDF0 + 0x2380c); \
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); \
}

// ---- 0x8008EDD0: u8 blend duration of the current slot
unsigned char ACT_CurBlendDurationGet_C(ACT* a) { return U8AT(PTRAT(a, 0x30), 0x1b7); }

// ---- 0x8008EDDC: native, pushes the blend duration of the current ACT
// NONMATCHING: 86% current-ACT take sequence: register allocation of the handle-queue base
extern "C" char* fn_8008EDDC(char* pc) {
    ACT* cur;
    ACT_TAKE(cur);
    fn_8007E434(ACT_CurBlendDurationGet_C(cur));
    return pc + 4;
}

// ---- 0x8008EEB0: u16 blend frame (blend time 0x1BC converted with mode 1, frame 60)
// NONMATCHING: 88% slot pointer copied to a second register before the call
unsigned short ACT_CurBlendFrameGet_C(ACT* a) {
    char* slot = PTRAT(a, 0x30);
    return (unsigned short)fn_80085200(60, 1, FLTAT(slot, 0x1bc));
}

// ---- 0x8008EEE4: native, pushes the blend frame of the current ACT
// NONMATCHING: 88% current-ACT take sequence: register allocation of the handle-queue base
extern "C" char* fn_8008EEE4(char* pc) {
    ACT* cur;
    ACT_TAKE(cur);
    fn_8007E434(ACT_CurBlendFrameGet_C(cur));
    return pc + 4;
}

// ---- 0x8008EFC8: sets the play speed (mode 0)
void ACT_CurPlaySpeedSet_C(ACT* a, float f) { fn_800837F8(a, 0, f); }

// ---- 0x8008EFD0: native, pops a float and sets the play speed of the current ACT
// NONMATCHING: 87% current-ACT take sequence: register allocation of the handle-queue base
extern "C" char* fn_8008EFD0(char* pc) {
    ACT* cur;
    ACT_TAKE(cur);
    ACT_CurPlaySpeedSet_C(cur, fn_8007F238());
    return pc + 4;
}

// ---- 0x8008F0A8: play speed of the current slot
float ACT_CurPlaySpeedGet_C(ACT* a) { return FLTAT(PTRAT(a, 0x30), 0x4c); }

// ---- 0x8008F0B4: native, pushes the play speed of the current ACT
// NONMATCHING: 87% current-ACT take sequence: register allocation of the handle-queue base
extern "C" char* fn_8008F0B4(char* pc) {
    ACT* cur;
    ACT_TAKE(cur);
    fn_8007F298(ACT_CurPlaySpeedGet_C(cur));
    return pc + 4;
}

// ---- 0x8008F188: finished flag (mode 0)
long ACT_CurFinished_C(ACT* a) { return fn_800865D8(a, 0); }

// ---- 0x8008F190: native, pushes the finished flag of the current ACT
// NONMATCHING: 87% current-ACT take sequence: register allocation of the handle-queue base
extern "C" char* fn_8008F190(char* pc) {
    ACT* cur;
    ACT_TAKE(cur);
    fn_8007E434(ACT_CurFinished_C(cur));
    return pc + 4;
}

// ---- 0x8008F264: transition flag (mode 0)
long ACT_CurIsTransition_C(ACT* a) { return fn_80087370(a, 0); }

// ---- 0x8008F26C: native, pushes the transition flag of the current ACT
// NONMATCHING: 87% current-ACT take sequence: register allocation of the handle-queue base
extern "C" char* fn_8008F26C(char* pc) {
    ACT* cur;
    ACT_TAKE(cur);
    fn_8007E434(ACT_CurIsTransition_C(cur));
    return pc + 4;
}

// ---- 0x8008F340: number of frames of the current item (owner +0x140 - 1 while fn_800865D8 holds, else slot +0x4A)
long ACT_ItemCurFramesNbGet_C(ACT* a) {
    char* slot = PTRAT(a, 0x30);
    if (!U8AT(PTRAT(slot, 0x40), 0x140)) return 0;
    unsigned char n;
    if (fn_800865D8(a, 0)) {
        n = (unsigned char)(U8AT(PTRAT(slot, 0x40), 0x140) - 1);
    } else {
        n = U8AT(slot, 0x4a);
    }
    return fn_8008CA54(a, U16AT(slot, 0x48), n);
}

// ---- 0x8008F3B8: native, pushes the frame count of the current item
// NONMATCHING: 86% current-ACT take sequence: register allocation of the handle-queue base
extern "C" char* fn_8008F3B8(char* pc) {
    ACT* cur;
    ACT_TAKE(cur);
    fn_8007E434(ACT_ItemCurFramesNbGet_C(cur));
    return pc + 4;
}

// ---- 0x8008F488: does the segment list of (id) hold a segment of kind (key)?
// NONMATCHING: 91% extra saved register and loop register allocation
long ACT_CurHasSignal_C(ACT* a, long id, long key) {
    void* list = 0;
    if (!fn_8008E254((char*)a + 0xe8, id, &list)) return 0;
    ACT_SegList_* sl = (ACT_SegList_*)list;
    unsigned long n = 0;
    unsigned long off = 0;
    for (unsigned long i = 0; i < sl->count; i++) {
        ACT_Seg_* sg = *(ACT_Seg_**)((char*)sl->items + off);
        if (sg->kind == (unsigned short)key) break;
        n++;
        off += 4;
    }
    return n < sl->count;
}

// ---- 0x8008F518: native, pops key and id and pushes ACT_CurHasSignal_C(current, id, key)
// NONMATCHING: 88% current-ACT take sequence: register allocation of the handle-queue base
extern "C" char* fn_8008F518(char* pc) {
    ACT* cur;
    ACT_TAKE(cur);
    long key = fn_8007E2C0();
    long id = fn_8007E2C0();
    fn_8007E434(ACT_CurHasSignal_C(cur, id, key));
    return pc + 4;
}

// ---- 0x8008F600: copies the kinds of the segments of (id) that overlap [lo, hi] into out (at most maxn); returns the count
// NONMATCHING: 87% segment-copy loop: register allocation
extern "C" long fn_8008F600(ACT* a, long id, long lo, long hi, unsigned long* out, unsigned long maxn) {
    void* list = 0;
    unsigned long found = 0;
    unsigned long ioff = 0;
    unsigned long ooff = 0;
    if (!fn_8008E254((char*)a + 0xe8, id, &list)) return 0;
    ACT_SegList_* sl = (ACT_SegList_*)list;
    unsigned long n = (maxn < sl->count) ? maxn : sl->count;
    for (unsigned long i = 0; i < n; i++) {
        ACT_Seg_* sg = *(ACT_Seg_**)((char*)sl->items + ioff);
        if (sg->start <= (unsigned short)hi) {
            if ((long)(sg->start + sg->len - 1) >= (long)(unsigned short)lo) {
                found++;
                *(unsigned long*)((char*)out + ooff) = sg->kind;
                ooff += 4;
            }
        }
        ioff += 4;
    }
    return found;
}

// ---- 0x8008F6CC: native, pops maxn, out pointer, hi, lo and id, pushes fn_8008F600(current, ...)
// NONMATCHING: 89% current-ACT take sequence and pop order register allocation
extern "C" char* fn_8008F6CC(char* pc) {
    ACT* cur;
    ACT_TAKE(cur);
    long maxn = fn_8007E2C0();
    unsigned long* out = (unsigned long*)fn_8007E2EC();
    long hi = fn_8007E2C0();
    long lo = fn_8007E2C0();
    long id = fn_8007E2C0();
    fn_8007E434(fn_8008F600(cur, id, lo, hi, out, maxn));
    return pc + 4;
}

// ---- 0x8008F7D8: copies the kinds of the segments of (id) into out (at most maxn); returns the count
// NONMATCHING: 90% segment-copy loop: list reload and register allocation
extern "C" long fn_8008F7D8(ACT* a, long id, unsigned long* out, unsigned long maxn) {
    void* list = 0;
    unsigned long ioff = 0;
    unsigned long written = 0;
    if (!fn_8008E254((char*)a + 0xe8, id, &list)) return 0;
    unsigned long n = (maxn < ((ACT_SegList_*)list)->count) ? maxn : ((ACT_SegList_*)list)->count;
    for (unsigned long i = 0; i < n; i++) {
        written++;
        *(unsigned long*)((char*)out + ioff) = (*(ACT_Seg_**)((char*)((ACT_SegList_*)list)->items + ioff))->kind;
        ioff += 4;
    }
    return written;
}

// ---- 0x8008F86C: native, pops maxn, out pointer and id, pushes fn_8008F7D8(current, id, out, maxn)
// NONMATCHING: 88% current-ACT take sequence: register allocation of the handle-queue base
extern "C" char* fn_8008F86C(char* pc) {
    ACT* cur;
    ACT_TAKE(cur);
    long maxn = fn_8007E2C0();
    unsigned long* out = (unsigned long*)fn_8007E2EC();
    long id = fn_8007E2C0();
    fn_8007E434(fn_8008F7D8(cur, id, out, maxn));
    return pc + 4;
}

// ---- 0x8008F960: OR of the signal bits (record +0xA) of the five layer slots; slot 0 always, the others when flag 0x2 is set
// NONMATCHING: 97% slot loop: register allocation of the OR accumulator
extern "C" unsigned long fn_8008F960(char* a) {
    unsigned long m = 0;
    for (unsigned long i = 0; i < 5; i++) {
        char* slot = PTRAT(a, 0x30 + i * 4);
        char* rec = PTRAT(slot, 0x44);
        if (rec == 0) continue;
        if (i >= 1 && !(U8AT(slot, 0x17e) & 0x2)) continue;
        m |= U16AT(rec, 0xa);
    }
    return m;
}

// ---- 0x8008F9BC: native, pushes fn_8008F960(current)
// NONMATCHING: 86% current-ACT take sequence: register allocation of the handle-queue base
extern "C" char* fn_8008F9BC(char* pc) {
    ACT* cur;
    ACT_TAKE(cur);
    fn_8007E434(fn_8008F960((char*)cur));
    return pc + 4;
}

// ---- 0x8008FA8C: OR of the signal bits of the five layer slots, masked with m
// NONMATCHING: 99% slot loop: base+index operand order
extern "C" unsigned long fn_8008FA8C(char* a, unsigned long mask) {
    unsigned long m = 0;
    for (unsigned long i = 0; i < 5; i++) {
        char* rec = PTRAT(PTRAT(a, 0x30 + i * 4), 0x44);
        if (rec != 0) m |= U16AT(rec, 0xa);
    }
    return m & mask;
}

// ---- 0x8008FAC8: native, pops a mask and pushes fn_8008FA8C(current, mask)
// NONMATCHING: 87% current-ACT take sequence: register allocation of the handle-queue base
extern "C" char* fn_8008FAC8(char* pc) {
    ACT* cur;
    ACT_TAKE(cur);
    unsigned long mask = fn_8007E2C0();
    fn_8007E434(fn_8008FA8C((char*)cur, mask));
    return pc + 4;
}

// ---- 0x8008FBA4: forces the blend of the ACT: fn_80083A08(a, 0, (u8)l) then fn_80083A1C(a, 0, 0.0f)
void ACT_ForceBlend_C(ACT* a, long l) {
    fn_80083A08(a, 0, (unsigned char)l);
    fn_80083A1C(a, 0, lbl_8054F060);
}
