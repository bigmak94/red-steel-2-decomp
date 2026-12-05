// BVO: TRG XMen trail loader and parameter access (0x8017DF88-0x8017E21C), then the BVO script callback table
// registration (0x8017E21C-0x8017E514) and the BVO script natives (0x8017E514-0x8017F02C). Packet D0334,
// part of a larger TU (BVO_8017C9A0.cpp has the XMen trail code, BVO_8017C1E4.cpp the WOL code).
#include "LyN/lyn.h"

extern "C" {
void* memset(void* d, int c, unsigned long n);
void fn_80025B18(void* table, unsigned long key, void* entry);   // callback table registration (lbl_804B2904)
unsigned long fn_80026B40(unsigned long v);                       // 32-bit byte swap
unsigned long fn_8002CCDC(void* stream, long a, long b, long c);  // read u32 from the stream
float fn_8002CE54(void* stream, long a, long b);                  // read float from the stream
void fn_8002CE84(void* dst, void* stream, long a, long b);        // read a vector from the stream
}

extern char lbl_804B2904[0x28];                                   // callback table (keyed by id + kind << 16)

// One trail point (memory entry): two vectors, stored in a ring per trail.
struct TRG_tt_XMen_Trail_Memory_ {
    MTH_tt_Vector3 v0;               // 0x00
    MTH_tt_Vector3 v1;               // 0x0C
};

// Trail header, 0x40 bytes per trail.
struct TRG_tt_XMen_Trail_ {
    unsigned long a00;               // 0x00
    float w04;                       // 0x04 width
    MTH_tt_Vector3 p08;              // 0x08 offset added to the bone position
    MTH_tt_Vector3 d14;              // 0x14 direction (normalised by GetBonePosFromNum)
    unsigned long state20;           // 0x20 0 idle, 1 fresh, 2 ready, 3 sampled
    MTH_tt_Vector3 c24;              // 0x24 current point
    MTH_tt_Vector3 c30;              // 0x30 current second point
    unsigned long ring3c;            // 0x3C ring index of the last sample
};

// XMen data block (0xC44 bytes), TRG+0x244.
struct TRG_XMen_ {
    unsigned long a00;               // 0x00 (zeroed by SetDefault, set by IFVSeti(0x1E))
    unsigned long flags04;           // 0x04 bit 0x10: smoothed / two-sided trail
    unsigned long count;             // 0x08 trail count
    unsigned long cur;               // 0x0C ring index (shared by all trails)
    char pad10[4];
    unsigned long mode;              // 0x14 bone axis mode (0..7), 3..6 use the cross-product frame
    unsigned long* u18;              // 0x18 u32 per slot, cleared by Reinit
    float thr1c;                     // 0x1C minimum sample interval (0.0005)
    float timer20;                   // 0x20 accumulated time since the last sample
    unsigned long a24;               // 0x24
    unsigned long last28;            // 0x28 frame of the last render
    unsigned long frame2c;           // 0x2C frame counter
    unsigned long shift30;           // 0x30 log2 of the ring length per trail (1..4)
    long neg34;                      // 0x34 (-1 by SetDefault)
    char pad38[4];
    TRG_tt_XMen_Trail_* hdr3c;       // 0x3C trail headers (count * 0x40)
    TRG_tt_XMen_Trail_Memory_* mem40;// 0x40 ring entries (count << shift) * 0x18
    char rest44[0xC44 - 0x44];
};

struct TRG {
    char pad00[0x18];
    OBJ* obj;                        // 0x18
    char pad1c[0x204];
    void* p220;                      // 0x220 cached XMen pointer
    char pad224[0x20];
    TRG_XMen_* xm;                   // 0x244

    void XMen_Destroy();
    void XMen_Clear();
    void XMen_Reinit();
    void XMen_SetDefault();
    void XMen_CreateTrail();
    void XMen_Duplicate(TRG* other);
    void XMen_Render();
    void XMen_LoadFromBuffer(unsigned long* buf, unsigned long n);
    void XMen_GetBonePosFromNum(TRG_tt_XMen_Trail_* h, MTH_tt_Vector3* out0, MTH_tt_Vector3* out1, MTH_tt_Vector3* out2);
    void XMen_IFVSeti(long id, long value);
    long XMen_IFVGeti(long id);
};

// NONMATCHING: 99% the original keeps a dead reload of the stream slot (lwz r3,8(r1)) before the epilogue
// Loads the XMen parameters and the trails from a buffer (a stream of big-endian fields read by fn_8002CCDC & co).
// Nothing is read when fewer than 8 words are available.
void TRG::XMen_LoadFromBuffer(unsigned long* buf, unsigned long n) {
    unsigned long* stream = buf;
    if (n < 8) {
        return;
    }
    xm->flags04 = fn_8002CCDC(&stream, 2, 0, 0);
    xm->thr1c = fn_8002CE54(&stream, 2, 0);
    xm->shift30 = fn_8002CCDC(&stream, 2, 0, 0);
    xm->count = fn_8002CCDC(&stream, 2, 0, 0);
    xm->mode = fn_8002CCDC(&stream, 2, 0, 0);
    xm->neg34 = fn_80026B40(fn_8002CCDC(&stream, 2, 0, 0));
    unsigned long v = 1;
    unsigned long sh = xm->shift30;
    if (sh > 1) {
        v = sh;
    }
    xm->shift30 = v;
    v = 4;
    sh = xm->shift30;
    if (sh <= 4) {
        v = sh;
    }
    xm->shift30 = v;
    if (xm->count != 0) {
        XMen_CreateTrail();
    }
    for (unsigned long k = 0; k < xm->count; k++) {
        unsigned long off = k * 0x40;
        ((TRG_tt_XMen_Trail_*)((char*)xm->hdr3c + off))->a00 = fn_8002CCDC(&stream, 2, 0, 0);
        ((TRG_tt_XMen_Trail_*)((char*)xm->hdr3c + off))->w04 = fn_8002CE54(&stream, 2, 0);
        if (n >= 9) {
            fn_8002CE84((char*)xm->hdr3c + off + 8, &stream, 2, 0);
            fn_8002CE84((char*)xm->hdr3c + off + 0x14, &stream, 2, 0);
        }
    }
}

// Writes one XMen parameter by id (0x1E a00, 0x1F mode, 0x04 neg34 through the byte swap).
void TRG::XMen_IFVSeti(long id, long value) {
    switch (id) {
    case 0x1E:
        xm->a00 = value;
        break;
    case 0x1F:
        xm->mode = value;
        break;
    case 0x04:
        xm->neg34 = fn_80026B40(value);
        break;
    }
}

// Reads one XMen parameter by id; unknown ids give 0.
long TRG::XMen_IFVGeti(long id) {
    switch (id) {
    case 0x1E:
        return xm->a00;
    case 0x1F:
        return xm->mode;
    case 0x04:
        return fn_80026B40(xm->neg34);
    }
    return 0;
}

// BVO instance fields used by the callback table (the object id is at +0x0A).
struct BVO_ { char pad0[0x0A]; unsigned short id; };

struct BVO {
    float GetCurrentFrame();
    float fGetLength();
};

struct Universe_ { char pad[0x0c]; void* x0c; };
extern Universe_* lbl_8054DD84;                                   // universe (pool owner)
extern void* lbl_8054DDF0;                                        // engine state pointer; the BVO slots are at +0x20000
extern "C" void* fn_80076DE4(Universe_* u, void* pool, unsigned long index, unsigned long gen);   // resolves a handle
extern "C" long fn_80175E04(void* self);
extern "C" long fn_80175E4C(void* self, long id);
extern "C" long fn_80175F34(void* self);
extern "C" long fn_80175F98(void* self, long id);
extern "C" long fn_8017602C(void* self, long id);
extern "C" long fn_801760A4(void* self);
extern "C" long fn_80176124(void* self);
extern "C" void fn_80175D30(void* self, long flag, float f);
extern "C" long fn_8007E2C0();                                    // pop long
extern "C" float fn_8007F238();                                   // pop float
extern "C" void fn_8007E434(long v);                              // push long
extern "C" void fn_8007F298(float v);                             // push float

// Takes the current BVO of the slot pair at lbl_8054DDF0 + 0x2380C: a handle (bit 0) is resolved through one of two
// pools (bit 16 selects the universe pool), then the pending slot (+0x3810) becomes current. Result in dst.
#define BVO_SLOT_TAKE(dst) { \
    char* ep = (char*)lbl_8054DDF0 + 0x20000; \
    unsigned long v = *(unsigned long*)(ep + 0x380c); \
    if (v & 1) { \
        if (v & 0x10000) { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, (char*)lbl_8054DD84->x0c + 0x18, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1); \
        } else { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(ep + 0x3804) + 0x2c, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1); \
        } \
    } \
    dst = *(void**)((char*)lbl_8054DDF0 + 0x2380c); \
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); \
}

// Callback table entry as passed to fn_80025B18: function, key, pad.
struct BVO_CbEntry_ { void* fn; unsigned long key; unsigned long pad; };

extern "C" char* fn_8017E514(char* pc);
extern "C" char* fn_8017E5F0(char* pc);
extern "C" char* fn_8017E6D0(char* pc);
extern "C" char* fn_8017E7A4(char* pc);
extern "C" char* fn_8017E884(char* pc);
extern "C" char* fn_8017E960(char* pc);
extern "C" char* fn_8017EA30(char* pc);
extern "C" char* fn_8017EB00(char* pc);
extern "C" char* fn_8017EBD0(char* pc);
extern "C" char* fn_8017ECA0(char* pc);
extern "C" char* fn_8017ED98(char* pc);
extern "C" char* fn_8017EE88(char* pc);
extern "C" char* fn_8017EF5C(char* pc);

// Registers the 13 BVO script callbacks (kinds 1..13) in lbl_804B2904.
extern "C" void fn_8017E21C(BVO* self) {
    BVO_* o = (BVO_*)self;
#define BVO_REG(kind, fnp) { BVO_CbEntry_ e; memset(&e, 0, 0xC); e.fn = (void*)(fnp); unsigned long key = o->id + ((kind) << 16); e.key = key; fn_80025B18(lbl_804B2904, key, &e); }
    BVO_REG(1, fn_8017E514);
    BVO_REG(2, fn_8017E5F0);
    BVO_REG(3, fn_8017E6D0);
    BVO_REG(4, fn_8017E7A4);
    BVO_REG(5, fn_8017E884);
    BVO_REG(6, fn_8017E960);
    BVO_REG(7, fn_8017EA30);
    BVO_REG(8, fn_8017EB00);
    BVO_REG(9, fn_8017EBD0);
    BVO_REG(10, fn_8017ECA0);
    BVO_REG(11, fn_8017EE88);
    BVO_REG(12, fn_8017EF5C);
    BVO_REG(13, fn_8017ED98);
#undef BVO_REG
}

// BVO_IsRunning_C(self): nonzero while the BVO runs.
long BVO_IsRunning_C(BVO* self) {
    return fn_80175E04(self) != 0;
}

// IsRunning script native (no arguments).
// NONMATCHING: 85% register allocation and scheduling of the shared handle-resolve block (BVO_SLOT_TAKE)
extern "C" char* fn_8017E514(char* pc) {
    void* old;
    BVO_SLOT_TAKE(old);
    fn_8007E434(fn_80175E04(old) != 0);
    return pc + 4;
}

long BVO_Run_C(BVO* self, long l) {
    return fn_80175E4C(self, l);
}

// Run script native (pops the id).
// NONMATCHING: 84% register allocation and scheduling of the shared handle-resolve block (BVO_SLOT_TAKE)
extern "C" char* fn_8017E5F0(char* pc) {
    long id = fn_8007E2C0();
    void* old;
    BVO_SLOT_TAKE(old);
    fn_8007E434(fn_80175E4C(old, id));
    return pc + 4;
}

long BVO_Pause_C(BVO* self) {
    return fn_80175F34(self);
}

// Pause script native (no arguments).
// NONMATCHING: 84% register allocation and scheduling of the shared handle-resolve block (BVO_SLOT_TAKE)
extern "C" char* fn_8017E6D0(char* pc) {
    void* old;
    BVO_SLOT_TAKE(old);
    fn_8007E434(fn_80175F34(old));
    return pc + 4;
}

long BVO_Stop_C(BVO* self, long l) {
    return fn_80175F98(self, l);
}

// Stop script native (pops the id).
// NONMATCHING: 84% register allocation and scheduling of the shared handle-resolve block (BVO_SLOT_TAKE)
extern "C" char* fn_8017E7A4(char* pc) {
    long id = fn_8007E2C0();
    void* old;
    BVO_SLOT_TAKE(old);
    fn_8007E434(fn_80175F98(old, id));
    return pc + 4;
}

long BVO_Preload_C(BVO* self, long l) {
    return fn_8017602C(self, l);
}

// Preload script native (pops the id).
// NONMATCHING: 84% register allocation and scheduling of the shared handle-resolve block (BVO_SLOT_TAKE)
extern "C" char* fn_8017E884(char* pc) {
    long id = fn_8007E2C0();
    void* old;
    BVO_SLOT_TAKE(old);
    fn_8007E434(fn_8017602C(old, id));
    return pc + 4;
}

// Query native (no arguments).
// NONMATCHING: 84% register allocation and scheduling of the shared handle-resolve block (BVO_SLOT_TAKE)
extern "C" char* fn_8017E960(char* pc) {
    void* old;
    BVO_SLOT_TAKE(old);
    fn_8007E434(fn_801760A4(old));
    return pc + 4;
}

// Query native (no arguments).
// NONMATCHING: 84% register allocation and scheduling of the shared handle-resolve block (BVO_SLOT_TAKE)
extern "C" char* fn_8017EA30(char* pc) {
    void* old;
    BVO_SLOT_TAKE(old);
    fn_8007E434(fn_80176124(old));
    return pc + 4;
}

// Pushes the current frame of the BVO.
// NONMATCHING: 84% register allocation and scheduling of the shared handle-resolve block (BVO_SLOT_TAKE)
extern "C" char* fn_8017EB00(char* pc) {
    void* old;
    BVO_SLOT_TAKE(old);
    fn_8007F298(((BVO*)old)->GetCurrentFrame());
    return pc + 4;
}

// Pushes the length of the BVO.
// NONMATCHING: 84% register allocation and scheduling of the shared handle-resolve block (BVO_SLOT_TAKE)
extern "C" char* fn_8017EBD0(char* pc) {
    void* old;
    BVO_SLOT_TAKE(old);
    fn_8007F298(((BVO*)old)->fGetLength());
    return pc + 4;
}

// Native with two popped longs (discarded) and a float; sync call with flag 1.
// NONMATCHING: 86% register allocation and scheduling of the shared handle-resolve block (BVO_SLOT_TAKE)
extern "C" char* fn_8017ECA0(char* pc) {
    float f = fn_8007F238();
    fn_8007E2C0();
    fn_8007E2C0();
    void* old;
    BVO_SLOT_TAKE(old);
    fn_80175D30(old, 1, f);
    return pc + 4;
}

void BVO_SyncWithEve_C(BVO* self, long a, float f) {
    fn_80175D30(self, a != 0, f);
}

// SyncWithEve native: pops a float and a long flag.
// NONMATCHING: 86% register allocation and scheduling of the shared handle-resolve block (BVO_SLOT_TAKE)
extern "C" char* fn_8017ED98(char* pc) {
    float f = fn_8007F238();
    long a = fn_8007E2C0();
    void* old;
    BVO_SLOT_TAKE(old);
    fn_80175D30(old, a != 0, f);
    return pc + 4;
}

// Native without arguments: sync call with flag 0 and a zero float.
// NONMATCHING: 84% register allocation and scheduling of the shared handle-resolve block (BVO_SLOT_TAKE)
extern "C" char* fn_8017EE88(char* pc) {
    void* old;
    BVO_SLOT_TAKE(old);
    fn_80175D30(old, 0, 0.0f);
    return pc + 4;
}

// Pushes the 32-bit field at +0x58 of the BVO.
// NONMATCHING: 84% register allocation and scheduling of the shared handle-resolve block (BVO_SLOT_TAKE)
extern "C" char* fn_8017EF5C(char* pc) {
    void* old;
    BVO_SLOT_TAKE(old);
    fn_8007E434(*(long*)((char*)old + 0x58));
    return pc + 4;
}
