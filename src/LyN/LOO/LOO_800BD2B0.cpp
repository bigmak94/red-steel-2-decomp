// LOO module (packet D0495): main.dol 0x800BD2B0-0x800BDD18. MSSG record-array natives: the slot pair at
// lbl_8054DDF0+0x2380C (current) / +0x23810 (next) is taken (a handle, bit 0, is resolved through fn_80076DE4
// first), then one field of the record at idx is read from the record array (base +0x20, stride +0x24) and pushed.
// The natives come first and the one-line accessors after them: the target calls the accessors out of line, so
// they must not be inlined into their callers (see the guide's pitfall on out-of-line callees).
#include "LyN/lyn.h"

struct LOO_Rec { char p0[0x20]; char* base; unsigned long stride; };     // record array (base, stride)
struct LOO_Universe { char pad[0x0c]; void* x0c; };

extern LOO_Universe* lbl_8054DD84;                 // universe
extern void* lbl_8054DDF0;                         // engine state pointer; slot pairs at +0x20000
extern "C" void* fn_80076DE4(LOO_Universe* u, void* pool, unsigned long index, unsigned long gen);   // resolves a handle
extern "C" long fn_8007E2C0();                     // pop long
extern "C" void fn_8007E434(long v);               // push long
extern "C" void fn_8007F298(float v);              // push float

// Takes the current slot of the pair (resolving a handle first) into dst and advances the pair.
#define LOO_SLOT_TAKE(dst) { \
    char* ep = (char*)lbl_8054DDF0 + 0x20000; \
    unsigned long v = *(unsigned long*)(ep + 0x380c); \
    if (v & 1) { \
        if (v & 0x10000) { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, (char*)lbl_8054DD84->x0c + 0x18, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1)); \
        } else { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(ep + 0x3804) + 0x2c, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1)); \
        } \
    } \
    dst = *(void**)((char*)lbl_8054DDF0 + 0x2380c); \
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); }

extern "C" float fn_800BD2B0(LOO_Rec* self, long idx);
extern "C" float fn_800BD3A4(LOO_Rec* self, long idx);
extern "C" float fn_800BD498(LOO_Rec* self, long idx);
extern "C" float fn_800BD58C(LOO_Rec* self, long idx);
extern "C" float fn_800BD680(LOO_Rec* self, long idx);
extern "C" long fn_800BD774(LOO_Rec* self, long idx);
extern "C" long fn_800BD868(LOO_Rec* self, long idx);
extern "C" long fn_800BD95C(LOO_Rec* self, long idx);
extern "C" long fn_800BDA50(LOO_Rec* self, long idx);
extern "C" long fn_800BDB44(LOO_Rec* self, long idx);

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BD2C8(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007F298(fn_800BD2B0((LOO_Rec*)cur, idx));
    return pc + 4;
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BD3BC(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007F298(fn_800BD3A4((LOO_Rec*)cur, idx));
    return pc + 4;
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BD4B0(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007F298(fn_800BD498((LOO_Rec*)cur, idx));
    return pc + 4;
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BD5A4(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007F298(fn_800BD58C((LOO_Rec*)cur, idx));
    return pc + 4;
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BD698(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007F298(fn_800BD680((LOO_Rec*)cur, idx));
    return pc + 4;
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BD78C(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BD774((LOO_Rec*)cur, idx));
    return pc + 4;
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BD880(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BD868((LOO_Rec*)cur, idx));
    return pc + 4;
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BD974(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BD95C((LOO_Rec*)cur, idx));
    return pc + 4;
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BDA68(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BDA50((LOO_Rec*)cur, idx));
    return pc + 4;
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BDB5C(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BDB44((LOO_Rec*)cur, idx));
    return pc + 4;
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
// 0x800BDC38: the record field (no offset) is read inline: *(long*)(base + idx * stride).
extern "C" char* fn_800BDC38(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    LOO_Rec* r = (LOO_Rec*)cur;
    fn_8007E434(*(long*)(r->base + idx * r->stride));
    return pc + 4;
}

// Record accessors (leaf functions, called out of line by the natives above).
extern "C" float fn_800BD2B0(LOO_Rec* self, long idx) {
    return *(float*)(self->base + idx * self->stride + 0x24);
}

extern "C" float fn_800BD3A4(LOO_Rec* self, long idx) {
    return *(float*)(self->base + idx * self->stride + 0x28);
}

extern "C" float fn_800BD498(LOO_Rec* self, long idx) {
    return *(float*)(self->base + idx * self->stride + 0x2c);
}

extern "C" float fn_800BD58C(LOO_Rec* self, long idx) {
    return *(float*)(self->base + idx * self->stride + 0x30);
}

extern "C" float fn_800BD680(LOO_Rec* self, long idx) {
    return *(float*)(self->base + idx * self->stride + 0x34);
}

extern "C" long fn_800BD774(LOO_Rec* self, long idx) {
    return *(long*)(self->base + idx * self->stride + 0x10);
}

extern "C" long fn_800BD868(LOO_Rec* self, long idx) {
    return *(long*)(self->base + idx * self->stride + 0x14);
}

extern "C" long fn_800BD95C(LOO_Rec* self, long idx) {
    return *(long*)(self->base + idx * self->stride + 0x18);
}

extern "C" long fn_800BDA50(LOO_Rec* self, long idx) {
    return *(long*)(self->base + idx * self->stride + 0x1c);
}

extern "C" long fn_800BDB44(LOO_Rec* self, long idx) {
    return *(long*)(self->base + idx * self->stride + 0x20);
}
