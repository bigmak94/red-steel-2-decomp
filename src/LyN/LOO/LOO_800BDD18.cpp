// LOO module (packet D0496): main.dol 0x800BDD18-0x800BE6B8. MSSG slot-pair natives: the pair at
// lbl_8054DDF0+0x2380C (current) / +0x23810 (next) is taken, a handle (bit 0) is resolved through fn_80076DE4
// first, then a record field is read at idx from the MSSG record array (base 0x20, stride 0x24).
// Each native is defined BEFORE its tiny accessor: the target calls the accessor out of line, so it must not
// be inlined into the caller (see the guide's pitfall on out-of-line callees).
#include "LyN/lyn.h"

struct MSSG { char p0[0x20]; char* base; unsigned long stride; char p28[4]; unsigned long count; };   // record array
struct LOO_Universe { char pad[0x0c]; void* x0c; };

extern LOO_Universe* lbl_8054DD84;                 // universe
extern void* lbl_8054DDF0;                         // engine state pointer; slot pairs at +0x20000
extern "C" void* fn_80076DE4(void* u, void* pool, unsigned long index, unsigned long gen);   // resolves a handle
extern "C" long fn_8007E2C0();                     // pop long
extern "C" void fn_8007E434(long v);               // push long

// Takes the current slot of the pair (resolving a handle first) into dst and advances the pair.
#define LOO_SLOT_TAKE(dst) {     char* ep = (char*)lbl_8054DDF0 + 0x20000;     unsigned long v = *(unsigned long*)(ep + 0x380c);     if (v & 1) {         if (v & 0x10000) {             *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, (char*)lbl_8054DD84->x0c + 0x18, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));         } else {             *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(ep + 0x3804) + 0x2c, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));         }     }     dst = *(void**)((char*)lbl_8054DDF0 + 0x2380c);     *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); }

extern "C" long fn_800BDD18(MSSG* self, long idx);
extern "C" long fn_800BDE0C(MSSG* self, long idx);
extern "C" long fn_800BDF00(MSSG* self, long idx);
extern "C" long fn_800BDFF4(MSSG* self, long idx);
extern "C" long fn_800BE0E8(MSSG* self, long idx);
extern "C" long fn_800BE1DC(MSSG* self, long idx);
extern "C" long fn_800BE2D0(MSSG* self, long idx);
extern "C" long fn_800BE3C4(MSSG* self, long idx);
extern "C" long fn_800BE4B8(MSSG* self, long idx);
extern "C" long fn_800BE5AC(MSSG* self, long idx);
extern "C" long fn_800BE6A0(MSSG* self, long idx);

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BDD30(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BDD18((MSSG*)cur, idx));
    return pc + 4;
}

extern "C" long fn_800BDD18(MSSG* self, long idx) {
    return *(long*)((char*)self->base + idx * self->stride + 0x0c);
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BDE24(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BDE0C((MSSG*)cur, idx));
    return pc + 4;
}

extern "C" long fn_800BDE0C(MSSG* self, long idx) {
    return *(long*)((char*)self->base + idx * self->stride + 0x38);
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BDF18(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BDF00((MSSG*)cur, idx));
    return pc + 4;
}

extern "C" long fn_800BDF00(MSSG* self, long idx) {
    return *(long*)((char*)self->base + idx * self->stride + 0x3c);
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BE00C(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BDFF4((MSSG*)cur, idx));
    return pc + 4;
}

extern "C" long fn_800BDFF4(MSSG* self, long idx) {
    return *(long*)((char*)self->base + idx * self->stride + 0x40);
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BE100(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BE0E8((MSSG*)cur, idx));
    return pc + 4;
}

extern "C" long fn_800BE0E8(MSSG* self, long idx) {
    return *(long*)((char*)self->base + idx * self->stride + 0x44);
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BE1F4(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BE1DC((MSSG*)cur, idx));
    return pc + 4;
}

extern "C" long fn_800BE1DC(MSSG* self, long idx) {
    return *(long*)((char*)self->base + idx * self->stride + 0x48);
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BE2E8(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BE2D0((MSSG*)cur, idx));
    return pc + 4;
}

extern "C" long fn_800BE2D0(MSSG* self, long idx) {
    return *(long*)((char*)self->base + idx * self->stride + 0x08);
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BE3DC(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BE3C4((MSSG*)cur, idx));
    return pc + 4;
}

extern "C" long fn_800BE3C4(MSSG* self, long idx) {
    return *(long*)((char*)self->base + idx * self->stride + 0x4c);
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BE4D0(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BE4B8((MSSG*)cur, idx));
    return pc + 4;
}

extern "C" long fn_800BE4B8(MSSG* self, long idx) {
    return *(long*)((char*)self->base + idx * self->stride + 0x50);
}

// NONMATCHING: 91% slot-take block register/CSE order (logic verified)
extern "C" char* fn_800BE5C4(char* pc) {
    void* cur;
    LOO_SLOT_TAKE(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800BE5AC((MSSG*)cur, idx));
    return pc + 4;
}

extern "C" long fn_800BE5AC(MSSG* self, long idx) {
    return *(long*)((char*)self->base + idx * self->stride + 0x54);
}

extern "C" long fn_800BE6A0(MSSG* self, long idx) {
    return *(long*)((char*)self->base + idx * self->stride + 0x58);
}
