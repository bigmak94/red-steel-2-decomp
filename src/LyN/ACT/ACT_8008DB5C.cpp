// ACT script natives and current-item accessors (packet D0433): engine 0x8008DB5C-0x8008EDD0.
// Layouts (raw offsets, from the asm):
//   ACT: +0x30 slot pointer, +0x114 / +0x10C flag words read by the natives.
//   slot: +0x0 owner pointer, +0x1B4 u16, +0x1C0 float (time/ratio, reset to 0.0f by the setters), +0x44 record (u16 at +0xA).
//   owner: +0x8 flags (0x2 = has signal tracks), +0xC u8 scale, +0x10 EVE signal-track list (count at +0x4).
//   EVE_tt_SignalInterval (0x10): +0x4 u16 prev, +0x6 u16 start, +0xC u16 next, +0xE u16 end.
//   Segment (6 bytes): u16 kind, u16 start, u16 len; segment list: +0x0 Segment** items, +0x4 count.
//   Script-VM globals at lbl_8054DDF0: handle at +0x2380C (bit 0 = unresolved, bit 16 = universe pool), pending
//   handle at +0x23810, ACT slot pool at +0x23804. Pointer stack: lbl_8054DE1C base, lbl_8054DE24 count,
//   lbl_8054DE20 byte cursor (-4 per pop).
#include "LyN/lyn.h"

#define U8AT(p, o)  (*(unsigned char*)((char*)(p) + (o)))
#define U16AT(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U32AT(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTRAT(p, o) (*(char**)((char*)(p) + (o)))
#define FLTAT(p, o) (*(float*)((char*)(p) + (o)))

struct ACT_Seg_ { unsigned short kind; unsigned short start; unsigned short len; };
struct ACT_SegList_ { ACT_Seg_** items; unsigned long count; };
struct EVE_SignalInterval_ { unsigned long pad0; unsigned short a4; unsigned short c6; unsigned long pad8; unsigned short b12; unsigned short d14; };

extern void* lbl_8054DDF0;                  // script-VM globals (see header)
extern void* lbl_8054DD84;                  // universe (ViD singleton)
extern void** lbl_8054DE1C;                 // pointer stack base
extern unsigned long lbl_8054DE20;          // pointer stack byte cursor
extern unsigned long lbl_8054DE24;          // pointer stack count
extern float lbl_8054DBB8;                  // 0.0f

extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
extern "C" long fn_8007E2C0();              // pop long
extern "C" float fn_8007F238();             // pop float
extern "C" void* fn_8007E2EC();             // pop pointer
extern "C" void fn_8007E434(long v);        // push long
extern "C" void fn_8007F298(float v);       // push float
extern "C" void* pt_FindSignalTrack__3EVEFRC23EVE_tt_ListSignalTracksUl(void* list, unsigned long key);
extern "C" long b_GetSignalAtFrame__3EVEFRC18EVE_tt_SignalTrackUsRP13EVE_tt_Signal(void* track, unsigned short frame, void** out);
extern "C" long b_GetSignalsAroundFrame__3EVEFRC18EVE_tt_SignalTrackUsR21EVE_tt_SignalInterval(void* track, unsigned short frame, void* out);
extern "C" unsigned long fn_80196E1C(void* owner, void* seq, long mode);
extern "C" float fn_80196C68(void* owner, void* seq, long mode);
extern "C" float fn_80196B88(void* owner, long mode);
extern "C" long fn_80196410(void* track, unsigned short a, unsigned short b);
extern "C" unsigned short fn_80085200(unsigned short v, long mode);
extern "C" long fn_8008B5DC(void* self, long mode);
extern "C" float fn_80083F60(void* self, long mode);
extern "C" void fn_80083964(void* self, long mode, long l, float f);
extern "C" void fn_8008388C(void* self, long mode, long l, float f);
extern "C" void fn_80083814(void* self, long mode, unsigned short frame, long v);

// Takes the current ACT: the handle at lbl_8054DDF0 + 0x2380C is resolved when bit 0 is set (bit 16 selects the
// universe pool, otherwise the ACT slot pool at +0x23804); the pending handle at +0x23810 then becomes current.
#define ACT_TAKE_CUR(dst) { \
    unsigned long v = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c); \
    if (v & 1) { \
        if (v & 0x10000) { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1); \
        } else { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1); \
        } \
    } \
    dst = *(char**)((char*)lbl_8054DDF0 + 0x2380c); \
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); \
}

// Pointer-stack pop written out where the target inlines it (same code as fn_8007E2EC).
#define ACT_PTR_POP_INLINE(dst) {     unsigned long sp = lbl_8054DE20;     unsigned long n = lbl_8054DE24;     lbl_8054DE20 = sp - 4;     lbl_8054DE24 = n - 1;     dst = lbl_8054DE1C[n - 1]; }

// ---- 0x8008DB5C: native, pushes the 32-bit word at +0x114 of the current ACT
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008DB5C(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007E434((long)U32AT(cur, 0x114));
    return pc + 4;
}

// ---- 0x8008DC2C: native, pushes bit 0 of the word at +0x10C of the current ACT
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008DC2C(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007E434((long)(U32AT(cur, 0x10c) & 1));
    return pc + 4;
}

// ---- 0x8008DD00: ACT_CurSignalGet_C(ACT*, long): frame of the signal found for key at the slot's frame (-1 if none)
// NONMATCHING: 87% branch layout of the early returns, slot reloaded per call
long ACT_CurSignalGet_C(ACT* self, long key) {
    char* owner = PTRAT(PTRAT(self, 0x30), 0);
    if (owner == 0 || (U32AT(owner, 8) & 2) == 0) return -1;
    if (U32AT(PTRAT(owner, 0x10), 4) == 0) return -1;
    void* track = pt_FindSignalTrack__3EVEFRC23EVE_tt_ListSignalTracksUl(PTRAT(owner, 0x10), key);
    if (track == 0) return -1;
    unsigned short frame = (unsigned short)fn_80196E1C(owner, PTRAT(self, 0x30) + 4, 0);
    void* sig = 0;
    if (!b_GetSignalAtFrame__3EVEFRC18EVE_tt_SignalTrackUsRP13EVE_tt_Signal(track, frame, &sig)) return -1;
    unsigned short id = U16AT(sig, 0);
    if (id == 0xffff) return -1;
    return id;
}

// ---- 0x8008DDD0: native, pops a key and pushes ACT_CurSignalGet_C(current ACT, key)
// NONMATCHING: 87% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008DDD0(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long key = fn_8007E2C0();
    fn_8007E434(ACT_CurSignalGet_C((ACT*)cur, key));
    return pc + 4;
}

// ---- 0x8008DEAC: finds the signals around the frame of the slot's track; writes the two signal frames and a blend
// ratio; returns 1 when both signal frames exist.
// NONMATCHING: 89% float schedule (magic-number conversions) and register use
extern "C" long fn_8008DEAC(ACT* self, unsigned long key, long* outA, long* outB, float* outC) {
    long a = -1;
    *outA = a;
    *outB = a;
    *outC = 1.0f;
    char* owner = PTRAT(PTRAT(self, 0x30), 0);
    if (owner == 0 || (U32AT(owner, 8) & 2) == 0) return 0;
    if (U32AT(PTRAT(owner, 0x10), 4) == 0) return 0;
    void* track = pt_FindSignalTrack__3EVEFRC23EVE_tt_ListSignalTracksUl(PTRAT(owner, 0x10), key);
    if (track == 0) return 0;
    float t = fn_80196C68(owner, PTRAT(PTRAT(self, 0x30), 0) + 4, 0);
    unsigned short frame = fn_80085200((unsigned short)U8AT(owner, 0xc), 1);
    EVE_SignalInterval_ iv;
    if (!b_GetSignalsAroundFrame__3EVEFRC18EVE_tt_SignalTrackUsR21EVE_tt_SignalInterval(track, frame, &iv)) return 0;
    if (iv.a4 < 0xffff) a = iv.a4;
    *outA = a;
    long b = -1;
    if (iv.b12 < 0xffff) b = iv.b12;
    *outB = b;
    if (iv.d14 != iv.c6) {
        float o = t - (float)iv.c6 / (float)U8AT(owner, 0xc);
        *outC = o;
        *outC = o / ((float)(unsigned short)(iv.d14 - iv.c6) / (float)U8AT(owner, 0xc));
    }
    if (*outA == -1) return 0;
    if (*outB != -1) return 1;
    return 0;
}

// ---- 0x8008E080: native, pops two pointers and a key, pushes fn_8008DEAC(current ACT, key, ...)
// NONMATCHING: 80% pointer-stack pop order and register allocation
extern "C" char* fn_8008E080(char* pc) {
    long key;
    void* p30;
    void* p29;
    void* p28;
    ACT_PTR_POP_INLINE(p28);
    p29 = fn_8007E2EC();
    p30 = fn_8007E2EC();
    key = fn_8007E2C0();
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007E434(fn_8008DEAC((ACT*)cur, key, (long*)p30, (long*)p29, (float*)p28));
    return pc + 4;
}

// ---- 0x8008E19C: does any segment of the list for (key, kind) overlap [lo, hi]
extern "C" long fn_8008E254(char* table, unsigned long key, void** out);

// NONMATCHING: 91% loop shape of the segment scan
extern "C" long fn_8008E19C(char* self, unsigned long key, unsigned long kind, unsigned long lo, unsigned long hi) {
    void* list = 0;
    if (!fn_8008E254(self + 0xe8, key, &list)) return 0;
    ACT_SegList_* sl = (ACT_SegList_*)list;
    for (unsigned long i = 0; i < sl->count; i++) {
        ACT_Seg_* sg = sl->items[i];
        if (sg->kind != (unsigned short)kind) continue;
        if (sg->start > (unsigned short)hi) continue;
        if ((long)(sg->start + sg->len - 1) < (long)(unsigned short)lo) continue;
        return 1;
    }
    return 0;
}

// ---- 0x8008E254: hash-table lookup (open addressing, 8-byte entries: +0 value, +4 key); table: +0 empty key,
// +4 entries, +0x18 index mask. Returns 1 and the value when the key is present.
// NONMATCHING: 83% hash probe loop layout and register allocation
extern "C" long fn_8008E254(char* t, unsigned long key, void** out) {
    unsigned long h = ~key + (key << 15);
    h ^= h >> 12;
    h += h << 2;
    h ^= h >> 4;
    unsigned long h1 = (h << 11) + h;
    unsigned long h2 = (h << 3) + h1;
    h2 ^= h2 >> 16;
    unsigned long empty = U32AT(t, 0);
    char* entries = PTRAT(t, 4);
    unsigned long mask = U32AT(t, 0x18);
    unsigned long i = h2 & mask;
    char* e = entries + i * 8;
    unsigned long k = U32AT(e, 4);
    while (k != empty && k != key) {
        i = (i + 1) & mask;
        e = entries + i * 8;
        k = U32AT(e, 4);
    }
    char* found = e;
    if (k == empty) found = 0;
    if (found != 0) {
        *out = *(void**)found;
        return 1;
    }
    return 0;
}

// ---- 0x8008E30C: native, pops four values and pushes fn_8008E19C(current ACT, key, kind, lo, hi)
// NONMATCHING: 88% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008E30C(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long p1 = fn_8007E2C0();
    long p2 = fn_8007E2C0();
    long p3 = fn_8007E2C0();
    long p4 = fn_8007E2C0();
    fn_8007E434(fn_8008E19C(cur, p4, p3, p2, p1));
    return pc + 4;
}

// ---- 0x8008E40C: track lookup for key; returns fn_80196410(track, a, b) or 0
// NONMATCHING: 87% register allocation
extern "C" long fn_8008E40C(char* self, unsigned long key, unsigned long a, unsigned long b) {
    char* owner = PTRAT(PTRAT(self, 0x30), 0);
    if ((U32AT(owner, 8) & 2) == 0) return 0;
    if (U32AT(PTRAT(owner, 0x10), 4) == 0) return 0;
    void* track = pt_FindSignalTrack__3EVEFRC23EVE_tt_ListSignalTracksUl(PTRAT(owner, 0x10), key);
    if (track == 0) return 0;
    return fn_80196410(track, (unsigned short)a, (unsigned short)b);
}

// ---- 0x8008E490: native, pops three values and pushes fn_8008E40C(current ACT, key, a, b)
// NONMATCHING: 88% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008E490(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long pA = fn_8007E2C0();
    long pB = fn_8007E2C0();
    long pC = fn_8007E2C0();
    fn_8007E434(fn_8008E40C(cur, pC, pB, pA));
    return pc + 4;
}

// ---- 0x8008E584: native, pops a long and a float and calls fn_8008388C on the current ACT; resets the slot's float
// NONMATCHING: 88% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008E584(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long l = fn_8007E2C0();
    float f = fn_8007F238();
    fn_8008388C(cur, 0, l, f);
    FLTAT(PTRAT(cur, 0x30), 0x1c0) = lbl_8054DBB8;
    return pc + 4;
}

// ---- 0x8008E67C: ACT_ItemCurTimeGet_C(ACT*)
float ACT_ItemCurTimeGet_C(ACT* self) {
    return fn_80083F60(self, 0);
}

// ---- 0x8008E684: native, pushes ACT_ItemCurTimeGet_C(current ACT)
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008E684(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007F298(ACT_ItemCurTimeGet_C((ACT*)cur));
    return pc + 4;
}

// ---- 0x8008E758: ACT_ItemCurTimeRatioSet_C(ACT*, float, long)
void ACT_ItemCurTimeRatioSet_C(ACT* self, float ratio, long l) {
    fn_80083964(self, 0, l, ratio);
    FLTAT(PTRAT(self, 0x30), 0x1c0) = lbl_8054DBB8;
}

// ---- 0x8008E798: native, pops a long and a float and calls ACT_ItemCurTimeRatioSet_C on the current ACT
// NONMATCHING: 88% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008E798(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long l = fn_8007E2C0();
    float f = fn_8007F238();
    ACT_ItemCurTimeRatioSet_C((ACT*)cur, f, l);
    return pc + 4;
}

// ---- 0x8008E890: ACT_ItemCurTimeRatioGet_C(ACT*): fn_80196C68 / fn_80196B88 of the slot's owner
float ACT_ItemCurTimeRatioGet_C(ACT* self) {
    char* slot = PTRAT(self, 0x30);
    float t = fn_80196C68(PTRAT(slot, 0), slot + 4, 0);
    float d = fn_80196B88(PTRAT(PTRAT(self, 0x30), 0), 0);
    return t / d;
}

// ---- 0x8008E8F8: native, pushes ACT_ItemCurTimeRatioGet_C(current ACT)
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008E8F8(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007F298(ACT_ItemCurTimeRatioGet_C((ACT*)cur));
    return pc + 4;
}

// ---- 0x8008E9C8: ACT_ItemCurFrameSet_C(ACT*, long, long)
void ACT_ItemCurFrameSet_C(ACT* self, long frame, long x) {
    fn_80083814(self, 0, (unsigned short)frame, x);
    FLTAT(PTRAT(self, 0x30), 0x1c0) = lbl_8054DBB8;
}

// ---- 0x8008EA10: native, pops frame and x and calls ACT_ItemCurFrameSet_C on the current ACT
// NONMATCHING: 83% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008EA10(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    long p1 = fn_8007E2C0();
    long p2 = fn_8007E2C0();
    ACT_ItemCurFrameSet_C((ACT*)cur, p2, p1);
    return pc + 4;
}

// ---- 0x8008EB0C: ACT_ItemCurFrameGet_C(ACT*)
unsigned short ACT_ItemCurFrameGet_C(ACT* self) {
    return (unsigned short)fn_8008B5DC(self, 0);
}

// ---- 0x8008EB34: native, pushes ACT_ItemCurFrameGet_C(current ACT)
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008EB34(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007E434(ACT_ItemCurFrameGet_C((ACT*)cur));
    return pc + 4;
}

// ---- 0x8008EC2C: native, pushes ACT_ItemCurCustomBitGet_C(current ACT)
// (ACT_ItemCurCustomBitGet_C is defined below this native: the target calls it instead of inlining it.)
unsigned short ACT_ItemCurCustomBitGet_C(ACT* self);
// NONMATCHING: 85% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008EC2C(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007E434(ACT_ItemCurCustomBitGet_C((ACT*)cur));
    return pc + 4;
}

// ---- 0x8008EC0C: ACT_ItemCurCustomBitGet_C(ACT*): u16 at +0xA of the slot's record at +0x44 (0 when none)
unsigned short ACT_ItemCurCustomBitGet_C(ACT* self) {
    char* rec = PTRAT(PTRAT(self, 0x30), 0x44);
    if (rec != 0) return U16AT(rec, 0xa);
    return 0;
}

// ---- 0x8008ECFC: native, pushes the u16 at +0x1B4 of the slot of the current ACT
// NONMATCHING: 86% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8008ECFC(char* pc) {
    char* cur;
    ACT_TAKE_CUR(cur);
    fn_8007E434((long)U16AT(PTRAT(cur, 0x30), 0x1b4));
    return pc + 4;
}
