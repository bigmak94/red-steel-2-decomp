// SKL (skeleton) script natives and channel helpers, 0x800FB588-0x800FC3E8 (packet D0500).
// Layouts (raw offsets, from the asm):
//   SKL: +0x4 u32 flags (0x20000 always set by fn_800FBC9C, 0x10000 unless mode 3), +0x24 slot pointer array (stride
//        +0x28, count +0x30), +0x4C u16 channel count, +0x50 channel table (OBJ* per channel), +0x94 wrapper pointer.
//   wrapper (+0x94): +0x4 pointer to an object whose vtable pointer sits at +0x4 (calls at slots 0x10 and 0x34).
//   slot OBJ: +0x2A u8 (written by fn_800FC15C), +0x2C pool handle key for fn_80076DE4.
//   Script-VM globals at lbl_8054DDF0: pending state at +0x2380C (bit 0 = unresolved, bit 16 = universe pool,
//   otherwise the SKL slot pool at +0x23804), pending handle at +0x23810. Float stack (fn_8007F238 pop) and the
//   vector stack (lbl_8054DE18 base, lbl_8054DE1C pointer array, lbl_8054DE24 count, lbl_8054DE20 byte cursor).
// Every native takes the current SKL with the resolve-and-dequeue sequence (SKL_TAKE / SKL_DROP below).
#include "LyN/lyn.h"

#define U32(p, o)  (*(unsigned long*)((char*)(p) + (o)))
#define PTR(p, o)  (*(char**)((char*)(p) + (o)))

struct SKL {
    char p00[0x4];
    unsigned long u4;                    // 0x4: flags (see fn_800FBC9C)
    char p8[0x1C];
    char* p24;                           // 0x24: slot pointer array, byte stride u28
    unsigned long u28;                   // 0x28: stride
    char p2c[0x4];
    unsigned long u30;                   // 0x30: slot count
    char p34[0x18];
    unsigned short u4c;                  // 0x4C: channel count
    char p4e[0x2];
    char** p50;                          // 0x50: channel table (OBJ*)
    char p54[0x40];
    char* p94;                           // 0x94: wrapper (see header)
};

extern void* lbl_8054DDF0;               // script-VM globals (see header)
extern void* lbl_8054DD84;               // universe (ViD singleton)
extern char lbl_804A807C[0x480];         // engine heap
extern char lbl_804B297C[];              // TXT dialog global
extern long lbl_8054DE40;                // LOD enable flag

extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned long type, unsigned long index);
extern "C" long fn_8007E2C0();           // pop long
extern "C" float fn_8007F238();          // pop float
extern "C" void fn_8007E434(long v);     // push long
extern "C" void fn_8008059C(MTH_tt_Vector3* dst);   // pop vector from the vector stack
extern "C" void fn_800FB588(SKL* s, MTH_tt_Vector3* v);
extern "C" void fn_800FB6E8(SKL* s, MTH_tt_Vector3* v);
extern unsigned long lbl_8054DE18;       // vector stack base (integer address)
extern void** lbl_8054DE1C;              // vector stack: pointer array
extern unsigned long lbl_8054DE20;       // vector stack: byte cursor
extern unsigned long lbl_8054DE24;       // vector stack: count

// Resolve the pending handle (see header), then take the current handle and dequeue the pending one.
#define SKL_RESOLVE() { \
    char* s_ = (char*)lbl_8054DDF0; \
    unsigned long v_ = *(unsigned long*)(s_ + 0x2380c); \
    if (v_ & 1) { \
        if (v_ & 0x10000) { \
            unsigned short ix_ = (unsigned short)((v_ & 0xffff) >> 1); \
            unsigned long ty_ = (v_ & 0xffff0000) >> 17; \
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, ty_, ix_); \
        } else { \
            unsigned short ix_ = (unsigned short)((v_ & 0xffff) >> 1); \
            unsigned long ty_ = (v_ & 0xffff0000) >> 17; \
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x23804) + 0x2c, ty_, ix_); \
        } \
    } \
}
#define SKL_TAKE(dst) { SKL_RESOLVE(); dst = (SKL*)*(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c); *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); }
#define SKL_DROP() { SKL_RESOLVE(); U32(lbl_8054DDF0, 0x2380c) = U32(lbl_8054DDF0, 0x23810); }

// Virtual calls on the wrapper object: its vtable pointer is at +0x4, slot k at vtable + 8 + 4k.
#define SKL_VT4(o) (*(char**)((char*)(o) + 4))
#define SKL_VCALL4_1(o, off, a)    ((void (*)(void*, void*))(*(void**)(SKL_VT4(o) + (off))))((o), (a))
#define SKL_VCALL4_2(o, off, a, b) ((void (*)(void*, void*, void*))(*(void**)(SKL_VT4(o) + (off))))((o), (a), (b))

// NONMATCHING: 93% temporary vector stack slots differ (target frame 0x40), vptr reloaded per call
extern "C" void fn_800FB588(SKL* s, MTH_tt_Vector3* v) {
    char* w = s->p94;
    if (w) {
        char* o = PTR(w, 0x4);
        MTH_tt_Vector3 t1;
        MTH_tt_Vector3 t2;
        SKL_VCALL4_1(o, 0x34, &t1);
        MTH_M_VecCopy(&t2, v);
        SKL_VCALL4_2(o, 0x10, &t1, &t2);
    }
}

// NONMATCHING: 91% resolve block base register (addis r3 vs r4), arg order
extern "C" SKL* fn_800FB60C(SKL* s) {
    SKL* cur;
    SKL_TAKE(cur);
    MTH_tt_Vector3 t;
    fn_8008059C(&t);
    fn_800FB588(cur, &t);
    return (SKL*)((char*)s + 4);
}

// NONMATCHING: 93% temporary vector stack slots differ (target frame 0x40), vptr reloaded per call
extern "C" void fn_800FB6E8(SKL* s, MTH_tt_Vector3* v) {
    char* w = s->p94;
    if (w) {
        char* o = PTR(w, 0x4);
        MTH_tt_Vector3 t1;
        MTH_tt_Vector3 t2;
        SKL_VCALL4_1(o, 0x34, &t1);
        MTH_M_VecCopy(&t2, v);
        SKL_VCALL4_2(o, 0x10, &t1, &t2);
    }
}

// NONMATCHING: 91% resolve block base register (addis r3 vs r4), arg order
extern "C" SKL* fn_800FB76C(SKL* s) {
    SKL* cur;
    SKL_TAKE(cur);
    MTH_tt_Vector3 t;
    fn_8008059C(&t);
    fn_800FB6E8(cur, &t);
    return (SKL*)((char*)s + 4);
}

// SKL_ObjGetByChannel is called out of line by fn_800FB870, so it is defined after that caller (address order
// is broken on purpose: an earlier definition would be inlined into fn_800FB870).
char* SKL_ObjGetByChannel_C(SKL* s, long channel);

// NONMATCHING: 91% resolve block base register (addis r3 vs r4), arg order
extern "C" SKL* fn_800FB870(SKL* s) {
    SKL* cur;
    SKL_TAKE(cur);
    long ch = fn_8007E2C0();
    fn_8007E434((long)SKL_ObjGetByChannel_C(cur, ch));
    return (SKL*)((char*)s + 4);
}

char* SKL_ObjGetByChannel_C(SKL* s, long channel) {
    if ((unsigned short)channel >= s->u4c) return 0;
    return (char*)s->p50[(unsigned short)channel];
}

unsigned short SKL_GetNumChannels_C(SKL* s) { return s->u4c; }

// NONMATCHING: 90% resolve block base register (addis r3 vs r4), arg order
extern "C" SKL* fn_800FB954(SKL* s) {
    SKL* cur;
    SKL_TAKE(cur);
    fn_8007E434((long)SKL_GetNumChannels_C(cur));
    return (SKL*)((char*)s + 4);
}

// NONMATCHING: 92% resolve base register and vector-stack push scheduling
extern "C" SKL* fn_800FBA24(SKL* s) {
    MTH_tt_Vector3 v;                    // the target reads this frame slot without writing it first
    SKL_RESOLVE();
    register MTH_tt_Vector3* src = &v;
    register float f0_, f1_;
    asm {
        psq_l f0_, 0(src), 0, 0
        psq_l f1_, 8(src), 1, 0
    }
    U32(lbl_8054DDF0, 0x2380c) = U32(lbl_8054DDF0, 0x23810);
    register char* dst = (char*)(lbl_8054DE18 + lbl_8054DE20);
    asm {
        psq_st f0_, 0(dst), 0, 0
        psq_st f1_, 8(dst), 1, 0
    }
    lbl_8054DE1C[lbl_8054DE24++] = (void*)dst;
    lbl_8054DE20 += 0xC;
    return (SKL*)((char*)s + 4);
}

// Calls fn_80076DE4 for each slot's pool (index 0x1A) and runs the virtual at +0x40 on every match.
// NONMATCHING: 99% virtual call base register (lwz r4 vs r12)
extern "C" void fn_800FBB2C(SKL* s) {
    char* slot;
    unsigned long i;
    for (i = 0; i < s->u30; i++) {
        slot = *(char**)(s->p24 + i * s->u28);
        if (slot) {
            unsigned long gen = 1;
            char* it = (char*)fn_80076DE4(lbl_8054DD84, slot + 0x2c, 0x1a, 0);
            while (it) {
                ((void (*)(void*))(*(void**)(*(char**)it + 0x40)))(it);
                it = (char*)fn_80076DE4(lbl_8054DD84, slot + 0x2c, 0x1a, gen++);
            }
        }
    }
}

// NONMATCHING: 90% resolve block base register (addis r3 vs r4)
extern "C" SKL* fn_800FBBD0(SKL* s) {
    SKL* cur;
    SKL_TAKE(cur);
    fn_800FBB2C(cur);
    return (SKL*)((char*)s + 4);
}

extern "C" void fn_800FBC9C(SKL* s, long mode) {
    fn_800FBB2C(s);
    s->u4 |= 0x20000;
    if (mode == 3) {
        s->u4 &= ~0x10000ul;
    } else {
        s->u4 |= 0x10000;
    }
}

// NONMATCHING: 91% resolve block base register (addis r3 vs r4)
extern "C" SKL* fn_800FBCF4(SKL* s) {
    SKL* cur;
    SKL_TAKE(cur);
    long mode = fn_8007E2C0();
    fn_800FBC9C(cur, mode);
    return (SKL*)((char*)s + 4);
}

void SKL_ActivateLOD_C(long v) {
    lbl_8054DE40 = (v != 0);
}

extern "C" SKL* fn_800FBDDC(SKL* s) {
    SKL_ActivateLOD_C(fn_8007E2C0());
    return (SKL*)((char*)s + 4);
}

// NONMATCHING: 91% resolve block base register (addis r3 vs r4)
extern "C" SKL* fn_800FBE18(SKL* s) {
    SKL_DROP();
    fn_8007F238();
    fn_8007F238();
    fn_8007F238();
    fn_8007E2C0();
    fn_8007E2C0();
    return (SKL*)((char*)s + 4);
}

// NONMATCHING: 90% resolve block base register (addis r3 vs r4)
extern "C" SKL* fn_800FBEF0(SKL* s) {
    SKL_DROP();
    fn_8007F238();
    fn_8007F238();
    fn_8007E2C0();
    return (SKL*)((char*)s + 4);
}

// NONMATCHING: 90% resolve block base register (addis r3 vs r4)
extern "C" SKL* fn_800FBFC0(SKL* s) {
    SKL_DROP();
    fn_8007E2C0();
    fn_8007E2C0();
    return (SKL*)((char*)s + 4);
}

// NONMATCHING: 90% resolve block base register (addis r3 vs r4)
extern "C" SKL* fn_800FC08C(SKL* s) {
    SKL_DROP();
    fn_8007F238();
    fn_8007E2C0();
    fn_8007E2C0();
    return (SKL*)((char*)s + 4);
}

// Writes the byte `v` into the OBJ of every slot from index 2 up to the count.
extern "C" void fn_800FC15C(SKL* s, unsigned long v) {
    char* slot;
    unsigned long i;
    for (i = 2; i < s->u30; i++) {
        slot = *(char**)(s->p24 + i * s->u28);
        if (slot) *(unsigned char*)(slot + 0x2A) = (unsigned char)v;
    }
}

// NONMATCHING: 91% resolve block base register (addis r3 vs r4)
extern "C" SKL* fn_800FC198(SKL* s) {
    SKL* cur;
    SKL_TAKE(cur);
    unsigned long v = (unsigned long)fn_8007E2C0();
    fn_800FC15C(cur, v);
    return (SKL*)((char*)s + 4);
}

extern "C" void fn_80025884(void* self);
extern "C" void fn_800258C0(void* self, long a, long b, long c);
extern "C" void fn_80025120(void* self);
extern "C" void fn_80025044(void* self, long flags);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80025B18(void* table, unsigned long key, void* item);
extern "C" long fn_800FC36C(char* self, unsigned long key);

struct TXT_tt_DialogItem_;

namespace TXT {
class DIAL_Context {
public:
    DIAL_Context();
    ~DIAL_Context();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    char p0[0x1C];
    unsigned long f1C;
    unsigned long f20;
    unsigned long f24;
    unsigned long f28;
    unsigned long f2C;
};
void GlobalSetDialogItem(TXT_tt_DialogItem_* item);
}

TXT::DIAL_Context::DIAL_Context() {
    fn_80025884(this);
    f1C = 0;
    f20 = 0;
    f24 = 0;
    f28 = 0;
    f2C = 0;
    fn_800258C0(this, 4, 10, 0);
}

// NONMATCHING: 92% base dtor call lacks the redundant null check, no trailing mr r3 return
TXT::DIAL_Context::~DIAL_Context() {
    fn_80025120(this);
    fn_80025044(this, 0);
}

void TXT::GlobalSetDialogItem(TXT_tt_DialogItem_* item) {
    TXT_tt_DialogItem_* p = item;
    fn_80025B18(lbl_804B297C, *(unsigned long*)item, &p);
}

// NONMATCHING: 95% inner loop register allocation (target reloads the slot pointer each pass)
extern "C" long fn_800FC36C(char* self, unsigned long key) {
    if (U32(self, 0x2c)) return 1;
    unsigned long n = U32(self, 0x28);
    for (unsigned long i = 0; i < n; i++) {
        char* e = *(char**)(PTR(self, 0x24) + i * 4);
        unsigned long m = U32(e, 0x4);
        for (unsigned long j = 0; j < m; j++) {
            if (key == U32(PTR(e, 0x8), j * 0xa0)) return 1;
        }
    }
    return 0;
}
