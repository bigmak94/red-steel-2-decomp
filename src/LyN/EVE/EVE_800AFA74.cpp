// Script API: EVE (event / cut-scene tracks), packet D0493: the script natives 0x800AFA74-0x800B0458
// (slot-pair shuffle + track flags / label stack / apply-slot natives) and EVE_IsTrackRunning_C.
#include "LyN/lyn.h"

extern "C" void fn_8007E434(long v);                 // VM push long
extern "C" long fn_8007E2C0();                       // VM pop long
extern "C" float fn_8007F238();                      // VM pop float
extern "C" void* fn_80076DE4(char* universe, char* pool, unsigned long index, unsigned short gen);
extern "C" void fn_80196B88(void* data, unsigned long i);
extern "C" void fn_80196F4C(void* data, void* sub, unsigned long i, long a, long b);
extern "C" void fn_801972F8(void* data, char* item, void* track);
extern "C" long fn_800AE500(long owner, void* src);
extern "C" void fn_800AE5F8(unsigned long idx, unsigned long item, long v);
typedef void (*EVE_Fn6)(void*, void*, unsigned long, long, long, float);   // fn_80196F4C with a float tail
#define EVE_CALL_F6 ((EVE_Fn6)fn_80196F4C)

extern char* lbl_8054DD84;                 // ViD singleton (+0x0c = pool base)
extern char* lbl_8054DDF0;                 // engine state pointer; slot pair at +0x2380C / +0x23810
extern char* lbl_8054DE18;                 // float stack base
extern unsigned long lbl_8054DE20;         // float stack offset (bytes)
extern unsigned long lbl_8054DE24;         // stack entry count
extern char** lbl_8054DE1C;                // stack of pointers into the float stack

struct EVE_LabelRec { float fl0; unsigned long label4; };     // stride 8 (EVE+0x4C list)
struct EVE_TrackL { char pad[6]; unsigned short flags; char pad2[0x1c - 8]; };   // stride 0x1C (EVE+0x34)
struct EVE_DataL { char* base; unsigned long trackCount; };   // EVE+0x24 (base: items of stride 0x20)

struct EVE {
    char pad0[0x24];
    EVE_DataL* data;                       // 0x24
    char pad28[0x34 - 0x28];               // 0x28 sub-object (its address is passed, eve+0x28)
    EVE_TrackL* tracks;                    // 0x34
    char pad38[0x4c - 0x38];
    EVE_LabelRec* f4c;                     // 0x4C
    unsigned long f50;                     // 0x50 (count of f4c)
};

// Slot-pair shuffle that every native of this packet starts with: rebuilds the pending EVE slot when its
// flag bit 0 is set, then pops it (slot = next slot). Leaves the popped EVE in `cur`.
#define EVE_SLOT_POP(cur) \
    unsigned long flags_ = *(unsigned long*)(lbl_8054DDF0 + 0x2380c); \
    if (flags_ & 1) { \
        if (flags_ & 0x10000) { \
            *(void**)(lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DD84 + 0x0c) + 0x18, (flags_ & 0xFFFF0000) >> 17, (unsigned short)((flags_ & 0xFFFF) >> 1)); \
        } else { \
            *(void**)(lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DDF0 + 0x23804) + 0x2c, (flags_ & 0xFFFF0000) >> 17, (unsigned short)((flags_ & 0xFFFF) >> 1)); \
        } \
    } \
    EVE* cur = *(EVE**)(lbl_8054DDF0 + 0x2380c); \
    *(unsigned long*)(lbl_8054DDF0 + 0x2380c) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);

// ---- 0x800AFA74: native, pushes the label4 of label-list entry (pop idx) of the popped EVE
// NONMATCHING: 87% slot-pair shuffle: state base in r3 instead of r4, pool-base load order
extern "C" char* fn_800AFA74(char* pc) {
    EVE_SLOT_POP(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(cur->f4c[idx].label4);
    return pc + 4;
}

// ---- 0x800AFB54: native, pushes the float time of label entry idx onto the float stack
// NONMATCHING: 86% slot-pair shuffle as above; float-stack push order
extern "C" char* fn_800AFB54(char* pc) {
    EVE_SLOT_POP(cur);
    long idx = fn_8007E2C0();
    *(float*)(lbl_8054DE18 + lbl_8054DE20) = cur->f4c[idx].fl0;
    unsigned long n = lbl_8054DE24;
    lbl_8054DE1C[n] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 = lbl_8054DE20 + 4;
    return pc + 4;
}

// ---- 0x800AFC70: native, sets flags bit 0 (play) of track idx
// NONMATCHING: 87% slot-pair shuffle as above
extern "C" char* fn_800AFC70(char* pc) {
    EVE_SLOT_POP(cur);
    long idx = fn_8007E2C0();
    cur->tracks[idx].flags |= 1;
    return pc + 4;
}

// ---- 0x800AFD54: native, clears flags bit 0 (play) of track idx
// NONMATCHING: 87% slot-pair shuffle as above
extern "C" char* fn_800AFD54(char* pc) {
    EVE_SLOT_POP(cur);
    long idx = fn_8007E2C0();
    cur->tracks[idx].flags = (unsigned short)(cur->tracks[idx].flags & ~1);
    return pc + 4;
}

// ---- 0x800AFE3C: tail call, forwards track idx to fn_801972F8 (item stride 0x20, track stride 0x1C)
// Defined after its caller (fn_800AFE60) so the caller does not inline it.
extern "C" void fn_800AFE3C(EVE* eve, unsigned long idx);

// ---- 0x800AFE60: native, pops idx and calls fn_800AFE3C on the popped EVE
// NONMATCHING: 87% slot-pair shuffle as above
extern "C" char* fn_800AFE60(char* pc) {
    EVE_SLOT_POP(cur);
    fn_800AFE3C(cur, fn_8007E2C0());
    return pc + 4;
}

extern "C" void fn_800AFE3C(EVE* eve, unsigned long idx) {
    EVE_DataL* d = eve->data;
    fn_801972F8(d, d->base + (idx << 5), &eve->tracks[idx]);
}

// ---- 0x800AFF38: EVE_IsTrackRunning_C(EVE*, long): flags bit 0 of track idx
long EVE_IsTrackRunning_C(EVE* eve, long idx) {
    return eve->tracks[idx].flags & 1;
}

// ---- 0x800AFF50: native, pushes the play flag of track idx
// NONMATCHING: 87% slot-pair shuffle as above
extern "C" char* fn_800AFF50(char* pc) {
    EVE_SLOT_POP(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(cur->tracks[idx].flags & 1);
    return pc + 4;
}

// ---- 0x800B0034: sets flags bit 1 of track idx, then fn_80196F4C with a 0.0f time
extern "C" void fn_800B0034(EVE* eve, unsigned long idx) {
    eve->tracks[idx].flags |= 2;
    EVE_CALL_F6(eve->data, (char*)eve + 0x28, idx, 1, 0, 0.0f);
}

// ---- 0x800B0068: native, pops idx, then fn_800B0034 on the popped EVE
// NONMATCHING: 87% slot-pair shuffle as above
extern "C" char* fn_800B0068(char* pc) {
    EVE_SLOT_POP(cur);
    fn_800B0034(cur, fn_8007E2C0());
    return pc + 4;
}

// ---- 0x800B0140: sets flags bit 1 of track idx, fn_80196B88, then fn_80196F4C (no float)
extern "C" void fn_800B0140(EVE* eve, unsigned long idx) {
    eve->tracks[idx].flags |= 2;
    fn_80196B88(eve->data, idx);
    fn_80196F4C(eve->data, (char*)eve + 0x28, idx, 1, 0);
}

// ---- 0x800B01A4: native, pops idx, then fn_800B0140 on the popped EVE
// NONMATCHING: 87% slot-pair shuffle as above
extern "C" char* fn_800B01A4(char* pc) {
    EVE_SLOT_POP(cur);
    fn_800B0140(cur, fn_8007E2C0());
    return pc + 4;
}

// ---- 0x800B027C: sets flags bit 1 of track idx, then fn_80196F4C with the incoming float (tail call)
extern "C" void fn_800B027C(EVE* eve, unsigned long idx, float t) {
    eve->tracks[idx].flags |= 2;
    EVE_CALL_F6(eve->data, (char*)eve + 0x28, idx, 1, 0, t);
}

// ---- 0x800B02AC: native, pops a float then idx, then fn_800B027C
// NONMATCHING: 88% slot-pair shuffle as above; float pop kept in f31
extern "C" char* fn_800B02AC(char* pc) {
    EVE_SLOT_POP(cur);
    float t = fn_8007F238();
    long idx = fn_8007E2C0();
    fn_800B027C(cur, idx, t);
    return pc + 4;
}

// ---- 0x800B0398: native, swaps the apply-slot pair (+0x23804 <- +0x23808) and pushes fn_800AE500(old, pop)
extern "C" char* fn_800B0398(char* pc) {
    long owner = *(long*)(lbl_8054DDF0 + 0x23804);
    *(long*)(lbl_8054DDF0 + 0x23804) = *(long*)(lbl_8054DDF0 + 0x23808);
    long r = fn_800AE500(owner, (void*)fn_8007E2C0());
    fn_8007E434(r);
    return pc + 4;
}

// ---- 0x800B03EC: native, pops item and idx, then fn_800AE5F8(idx, item, value on top of the stack)
// NONMATCHING: 98% float-stack pop: load order of the offset and count words
extern "C" char* fn_800B03EC(char* pc) {
    unsigned long off = lbl_8054DE20 - 4;
    unsigned long n = lbl_8054DE24;
    lbl_8054DE20 = off;
    n = n - 1;
    lbl_8054DE24 = n;
    unsigned long v = *(unsigned long*)lbl_8054DE1C[n];
    unsigned long item = fn_8007E2C0();
    unsigned long idx = fn_8007E2C0();
    fn_800AE5F8(idx, item, v);
    return pc + 4;
}

// ---- 0x800B0458: native, pushes 0
extern "C" char* fn_800B0458(char* pc) {
    fn_8007E434(0);
    return pc + 4;
}
