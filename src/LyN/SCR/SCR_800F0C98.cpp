// Script API: SCR main actors, callback add/del, signal natives (packet D0480): engine 0x800F0C98-0x800F18B0.
// Script-VM globals: lbl_8054DDF0 is the context pointer; its word at +0 is the level (records of 0x238 bytes,
// MDF* at +4). The current/pending handle words are at ctx+0x2380C / ctx+0x23810 (same as SCR_800F18B0.cpp).
// Pointer/record stacks: lbl_8054DE1C base, lbl_8054DE20 byte cursor, lbl_8054DE24 item count.
#include "LyN/lyn.h"

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))

struct ViD_tt_EngCallback_;
struct SCR_tt_Signal_;
struct SCR_IADll;

struct ViD {
    void DelCallback(unsigned long);
    void CallCallback(unsigned long, void*);
    long u32_AddCallback(MDF* m, unsigned long, void (*cb)(ViD_tt_EngCallback_*, void*), unsigned long, unsigned long,
                         unsigned long, unsigned long, unsigned long, unsigned long);
};
struct MDF {
    void DelCallbackDelayed(unsigned long);
    void CallCallback(unsigned long, void*);
    long u32_AddCallback(void (*cb)(ViD_tt_EngCallback_*, void*), unsigned long, unsigned long, unsigned long,
                         unsigned long, unsigned long, unsigned long);
};
struct SCR {
    static void ApplyCallback(ViD_tt_EngCallback_*, void*);
};
struct SCR_IADll {
    long Apply();
};

extern char* lbl_8054DDF0;                       // script context pointer
extern char* lbl_8054DD84;                       // universe (ViD singleton)
extern char lbl_804A807C[];                      // heap arena (address passed to fn_800400DC)
extern OBJ* lbl_804B28E8[7];                     // main actor table
extern void** lbl_8054DE1C;                      // pointer / record stack base
extern unsigned long lbl_8054DE20;               // stack byte cursor
extern unsigned long lbl_8054DE24;               // stack item count

extern "C" long fn_8007E2C0();                   // pop long
extern "C" void fn_8007E434(long v);             // push long
extern "C" float fn_8007F238();                  // pop float
extern "C" void fn_8007F298(float v);            // push float
extern "C" MTH_tt_Vector3* fn_8007E678();        // pop vector pointer
extern "C" void* fn_800400DC(char* heap, unsigned long size, unsigned long align);
extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_800F0E20();                  // pop a 0x8C-byte stack item
extern "C" void* fn_800F0FC8();                  // pop a 0x54-byte stack item
extern "C" long fn_800F1238(char* cur, long a, long b);
long SCR_CBAdd_C(SCR* a, long b, SCR_tt_Signal_* sig);

// Resolve handle word v (bit 16 selects the universe pool) into dst; the caller tests bit 0.
#define SCR_RESOLVE(v_, dst) {                                                                  \
        if ((v_) & 0x10000) {                                                                   \
            dst = (char*)fn_80076DE4(lbl_8054DD84, PTR(lbl_8054DD84, 0xc) + 0x18,              \
                  ((v_) & 0xFFFF0000) >> 17, (unsigned short)(((v_) & 0xFFFF) >> 1));           \
        } else {                                                                                \
            dst = (char*)fn_80076DE4(lbl_8054DD84, PTR(lbl_8054DDF0, 0x23804) + 0x2c,           \
                  ((v_) & 0xFFFF0000) >> 17, (unsigned short)(((v_) & 0xFFFF) >> 1));           \
        }                                                                                       \
    }

// Current handle, form X: a resolved handle is stored back to the global (per branch) and re-read.
#define SCR_TAKE_X(dst) {                                                                       \
        unsigned long v_ = U32(lbl_8054DDF0, 0x2380C);                                          \
        if (v_ & 1) {                                                                           \
            if (v_ & 0x10000) {                                                                 \
                U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(lbl_8054DD84,           \
                    PTR(lbl_8054DD84, 0xc) + 0x18, (v_ & 0xFFFF0000) >> 17,                     \
                    (unsigned short)((v_ & 0xFFFF) >> 1));                                      \
            } else {                                                                            \
                U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(lbl_8054DD84,           \
                    PTR(lbl_8054DDF0, 0x23804) + 0x2c, (v_ & 0xFFFF0000) >> 17,                 \
                    (unsigned short)((v_ & 0xFFFF) >> 1));                                      \
            }                                                                                   \
        }                                                                                       \
        dst = PTR(lbl_8054DDF0, 0x2380C);                                                       \
        U32(lbl_8054DDF0, 0x2380C) = U32(lbl_8054DDF0, 0x23810);                                \
    }

// Current handle, form Y: the resolved pointer stays in a register (global is only advanced).
#define SCR_TAKE_Y(dst) {                                                                               char* sc_ = (char*)lbl_8054DDF0 + 0x20000;                                                      unsigned long v_ = *(unsigned long*)(sc_ + 0x380C);                                             dst = (char*)v_;                                                                                if (v_ & 1) {                                                                                       if (v_ & 0x10000) {                                                                                 dst = (char*)fn_80076DE4(lbl_8054DD84, PTR(lbl_8054DD84, 0xc) + 0x18,                                (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));                       } else {                                                                                            dst = (char*)fn_80076DE4(lbl_8054DD84, PTR(sc_, 0x3804) + 0x2c,                                       (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));                       }                                                                                           }                                                                                               U32(lbl_8054DDF0, 0x2380C) = U32(lbl_8054DDF0, 0x23810);                                    }

// Script API: main actor table getter (0x800F0D44).
OBJ* SCR_MainActorGet_C(long i) { return lbl_804B28E8[i]; }

// Native: main actor table set from a pointer popped off the pointer stack (0x800F0C98).
extern "C" char* fn_800F0C98(char* pc) {
    lbl_8054DE20 = lbl_8054DE20 - 4;
    lbl_8054DE24 = lbl_8054DE24 - 1;
    OBJ* o = *(OBJ**)lbl_8054DE1C[lbl_8054DE24];
    lbl_804B28E8[fn_8007E2C0()] = o;
    return pc + 4;
}

// Native: clear a main actor slot (0x800F0D00).
extern "C" char* fn_800F0D00(char* pc) {
    long i = fn_8007E2C0();
    lbl_804B28E8[i] = 0;
    return pc + 4;
}

// Native: push a main actor (0x800F0D58).
extern "C" char* fn_800F0D58(char* pc) {
    fn_8007E434((long)lbl_804B28E8[fn_8007E2C0()]);
    return pc + 4;
}

// Native: ViD::DelCallback (0x800F0D9C).
extern "C" char* fn_800F0D9C(char* pc) {
    unsigned long a = fn_8007E2C0();
    ((ViD*)lbl_8054DD84)->DelCallback(a);
    return pc + 4;
}

// Native: ViD::CallCallback with a 0x8C record (0x800F0DD8).
extern "C" char* fn_800F0DD8(char* pc) {
    void* p = fn_800F0E20();
    unsigned long a = fn_8007E2C0();
    ((ViD*)lbl_8054DD84)->CallCallback(a, p);
    return pc + 4;
}

// Script API: add a global callback for an SCR (0x800F0E48).
long SCR_CBGlobalAdd_C(SCR* a, long b, long c, SCR_tt_Signal_* sig) {
    void* p = fn_800400DC(lbl_804A807C, 0x54, 1);
    memcpy(p, sig, 0x54);
    char* rec = lbl_8054DDF0 + (*(long*)lbl_8054DDF0) * 0x238;
    unsigned long level = *(unsigned long*)(rec + 4);
    return ((ViD*)lbl_8054DD84)->u32_AddCallback((MDF*)a, b, SCR::ApplyCallback, c, level, (unsigned long)p,
                                                 (unsigned long)a, 0, 2);
}

// Native: add a global callback, current handle as the SCR (0x800F0EE8).
// NONMATCHING: 87.2% logic verified; base register of the global context and resolve argument registers differ
extern "C" char* fn_800F0EE8(char* pc) {
    char* cur;
    SCR_TAKE_Y(cur);
    long c;
    SCR_tt_Signal_* sig;
    sig = (SCR_tt_Signal_*)fn_800F0FC8();
    c = fn_8007E2C0();
    long b = fn_8007E2C0();
    fn_8007E434(SCR_CBGlobalAdd_C((SCR*)cur, b, c, sig));
    return pc + 4;
}

// Native: add a callback to the current MDF (0x800F107C).
// NONMATCHING: 86.5% logic verified; base register of the global context and resolve argument registers differ
extern "C" char* fn_800F107C(char* pc) {
    char* cur;
    SCR_TAKE_Y(cur);
    SCR_tt_Signal_* sig = (SCR_tt_Signal_*)fn_800F0FC8();
    long b = fn_8007E2C0();
    fn_8007E434(SCR_CBAdd_C((SCR*)cur, b, sig));
    return pc + 4;
}

// Defined after its callers on purpose: the target calls it out of line (bl) from fn_800F0EE8 / fn_800F107C.
extern "C" void* fn_800F0FC8() {
    lbl_8054DE20 = lbl_8054DE20 - 0x54;
    lbl_8054DE24 = lbl_8054DE24 - 1;
    return lbl_8054DE1C[lbl_8054DE24];
}

// Defined after its caller on purpose (bl from fn_800F107C).
long SCR_CBAdd_C(SCR* a, long b, SCR_tt_Signal_* sig) {
    void* p = fn_800400DC(lbl_804A807C, 0x54, 1);
    memcpy(p, sig, 0x54);
    char* rec = lbl_8054DDF0 + (*(long*)lbl_8054DDF0) * 0x238;
    unsigned long level = *(unsigned long*)(rec + 4);
    return ((MDF*)a)->u32_AddCallback(SCR::ApplyCallback, b, level, (unsigned long)p, (unsigned long)a, 0, 2);
}

// Native: MDF::CallCallback with a handle popped from the pointer stack (0x800F1150).
// NONMATCHING: 95.6% logic verified; base register of the global context and resolve argument registers differ
extern "C" char* fn_800F1150(char* pc) {
    void* p = fn_800F0E20();
    long a = fn_8007E2C0();
    lbl_8054DE20 = lbl_8054DE20 - 4;
    lbl_8054DE24 = lbl_8054DE24 - 1;
    unsigned long v = *(unsigned long*)lbl_8054DE1C[lbl_8054DE24];
    char* cur = (char*)v;
    if (v & 1) {
        SCR_RESOLVE(v, cur);
    }
    ((MDF*)cur)->CallCallback(a, p);
    return pc + 4;
}

// Native: call fn_800F1238 on the current handle with a 0x8C record and a long (0x800F1250).
// NONMATCHING: 86.5% logic verified; base register of the global context and resolve argument registers differ
extern "C" char* fn_800F1250(char* pc) {
    char* cur;
    SCR_TAKE_Y(cur);
    void* p = fn_800F0E20();
    long a = fn_8007E2C0();
    fn_8007E434(fn_800F1238(cur, a, (long)p));
    return pc + 4;
}

// Defined after its callers on purpose: the target calls it out of line (bl) from fn_800F0DD8 / fn_800F1150 / fn_800F1250.
extern "C" void* fn_800F0E20() {
    lbl_8054DE20 = lbl_8054DE20 - 0x8c;
    lbl_8054DE24 = lbl_8054DE24 - 1;
    return lbl_8054DE1C[lbl_8054DE24];
}

// Defined after its caller on purpose (bl from fn_800F1250): tail-calls SCR_IADll::Apply on the cur word at +0x20.
extern "C" long fn_800F1238(char* cur, long a, long b) {
    SCR_IADll* iad = *(SCR_IADll**)(cur + 0x20);
    if (iad) {
        return iad->Apply();
    }
    return -3;
}

// Script API: delete a callback on an MDF (tail call, 0x800F1324).
void SCR_CBDel_C(SCR* a, long b) { ((MDF*)a)->DelCallbackDelayed(b); }

// Native: delayed callback delete on the current handle (0x800F1328).
// NONMATCHING: 85.4% logic verified; base register of the global context and resolve argument registers differ
extern "C" char* fn_800F1328(char* pc) {
    char* cur;
    SCR_TAKE_Y(cur);
    ((MDF*)cur)->DelCallbackDelayed(fn_8007E2C0());
    return pc + 4;
}

// Native: push the context word at +0x23818 (0x800F13EC).
extern "C" char* fn_800F13EC(char* pc) {
    fn_8007E434(*(long*)(lbl_8054DDF0 + 0x23818));
    return pc + 4;
}

// Native: store a long into the current object's table at 0x110, index popped (0x800F1428).
// NONMATCHING: 87.2% logic verified; base register of the global context and resolve argument registers differ
extern "C" char* fn_800F1428(char* pc) {
    char* cur;
    SCR_TAKE_X(cur);
    long a = fn_8007E2C0();
    long i = fn_8007E2C0();
    *(long*)(cur + i * 4 + 0x110) = a;
    return pc + 4;
}

// Native: store a float into the current object's table at 0x120 (0x800F1508).
// NONMATCHING: 87.7% logic verified; base register of the global context and resolve argument registers differ
extern "C" char* fn_800F1508(char* pc) {
    char* cur;
    SCR_TAKE_X(cur);
    float v = fn_8007F238();
    long i = fn_8007E2C0();
    *(float*)(cur + i * 4 + 0x120) = v;
    return pc + 4;
}

// Vector record setter: 12-byte vectors at +0x130 of the object, indexed (0x800F15F0).
extern "C" void fn_800F15F0(char* obj, long idx, MTH_tt_Vector3* v) {
    MTH_M_VecCopy((MTH_tt_Vector3*)(obj + idx * 12 + 0x130), v);
}

// Native: store a vector record of the current object (0x800F160C).
// NONMATCHING: 87.1% logic verified; base register of the global context and resolve argument registers differ
extern "C" char* fn_800F160C(char* pc) {
    char* cur;
    SCR_TAKE_X(cur);
    MTH_tt_Vector3* v = fn_8007E678();
    long i = fn_8007E2C0();
    fn_800F15F0(cur, i, v);
    return pc + 4;
}

// Native: push the long at table +0x110 of the current object, index popped (0x800F16F0).
// NONMATCHING: 87.0% logic verified; base register of the global context and resolve argument registers differ
extern "C" char* fn_800F16F0(char* pc) {
    char* cur;
    SCR_TAKE_X(cur);
    long i = fn_8007E2C0();
    fn_8007E434(*(long*)(cur + i * 4 + 0x110));
    return pc + 4;
}

// Native: push the float at table +0x120 of the current object, index popped (0x800F17CC).
// NONMATCHING: 87.5% logic verified; base register of the global context and resolve argument registers differ
extern "C" char* fn_800F17CC(char* pc) {
    char* cur;
    SCR_TAKE_X(cur);
    long i = fn_8007E2C0();
    fn_8007F298(*(float*)(cur + i * 4 + 0x120));
    return pc + 4;
}
