// SNL engine 0x8015D890-0x8015F168 (packet D0443): script natives of SNL (sound node link) with the SCR
// pending-pump, the SNL_Link entry tables, the loader callbacks and the SNL constructor / Reinit.
// Layouts (raw offsets, from the asm):
//   engine state lbl_8054DDF0: +0x2380C current SNL handle (bit 0 = busy, bit 16 = source A), +0x23810 next
//     handle, +0x23804 source B pointer (+0x2C used by the bit-16-clear path).
//   SNL: vptr +0x0, +0xA u16 type id (0x29), +0x20 / +0x24 loader count and slot, +0x24 SNL_Link*, +0x28..+0x3C
//     link fields, +0x44/+0x48/+0x4C (-1 at ctor), +0x50..+0x90 SLib instance slots (see Reinit).
//   SNL_Link (0x40 bytes): +0x0 u32, +0x4 entry count, +0x8 entry pointer array (16-byte entries: +0x0/+0x4
//     objects owned through the loader vtable, +0x8 heap array, +0xC key), +0xC TOOsarray (key -> index),
//     +0x28 curve count, +0x2C curve array (0x44-byte records), +0x30 child SNL_Link (chained), +0x34 frame count,
//     +0x38 / +0x3C heap arrays.
#include "LyN/lyn.h"

struct LOA_tt_Ref;
struct MDF;

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define U16(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))
#define FLT(p, o) (*(float*)((char*)(p) + (o)))

extern char* lbl_8054DDF0;                  // engine state (SCR handles at +0x2380C)
extern char* lbl_8054DD84;                  // universe
extern unsigned long lbl_8054DD80;          // loader handle
extern char lbl_804A807C[0x480];            // engine heap
extern char* lbl_8054E004;                  // SLib loader object (vtable calls)
extern char lbl_8044DA50[];                 // SNL vtable
extern float lbl_8054F060;                  // 0.0f
extern "C" char** lbl_8054DE1C;             // VM pointer stack
extern "C" long lbl_8054DE20;               // VM stack byte offset
extern "C" long lbl_8054DE24;               // VM stack slot count

extern "C" void fn_800403C4(void*, void*);
extern "C" void* fn_800404E8(void*, void*, unsigned long);
extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void* fn_80076DE4(void*, void*, unsigned long, unsigned long);
extern "C" void fn_8007E434(long v);                          // VM push (long)
extern "C" long fn_8003101C(void*, LOA_tt_Ref*, unsigned long*, long, long, long);
extern "C" void fn_800312A4(unsigned long, void*, void (*)(), void*, long);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);
extern "C" unsigned short fn_8002CC1C(void*, long, long);
extern "C" float fn_8002CE54(void*, long, long);
extern "C" void fn_8002D9B8(void*, void*, unsigned long, long, long);
extern "C" long fn_801216E8(void*, long, void*);
extern "C" void fn_801217E8(void*, void*);
extern "C" void fn_80120F20(void*);
extern "C" void fn_801210A4(void*);
extern "C" long fn_801C828C(void*, void*);
extern "C" long fn_80031E0C(void*);
extern "C" void fn_80025044(void*, long);
extern "C" void fn_80025120(void*);
extern "C" void fn_800258C0(void*, unsigned long, unsigned long, unsigned long);
extern "C" void fn_80025884(void*);
extern "C" void fn_80025B18(void*, long, void*);
extern "C" void* fn_80025A9C(void*, unsigned long, unsigned long);
extern "C" void* fn_801BD17C(void*);
extern "C" void fn_802AB9F8(void*, void*, unsigned long);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_8015F480(void*, void*);
extern "C" void fn_80161048(void*);
extern "C" void* fn_8015FF68(void*, long);
extern "C" long New__15SLib_InstanceIdFP13SLib_instance(void*);
extern "C" void PostRequest__13SLib_prefetchFPC9SLib_fileUlUlUl(void*, void*, unsigned long, unsigned long,
                                                                 unsigned long);
extern "C" void fn_801E98B0();
extern "C" void fn_8015DED8(char*);
extern "C" void fn_8015EC58(char*);
extern "C" void fn_8015E94C(char*);

void MTH_CurveDestroyFile(MTH_tt_Curve*);
void MTH_p_Callback_CurveLoad(LOA_tt_Ref*);

// Virtual-call shape of the SLib loader object (slot i at 8 + 4*i).
struct SNL_VT {
    virtual void v0(long);
    virtual void v1(long);
    virtual void v2(long);
    virtual void v3(long);
    virtual void v4(void*);
    virtual void v5(void*);
    virtual void v6(void*);
};

struct TOOsarray {
    char pad[0x1c];
    void SetFastMode(unsigned long);
};

struct SLib_instance;
struct SNL;
struct SNL_Link;

struct SNL {
    ~SNL();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    long i_GetStatus();
    void AfterLoading();
    long Load(OBJ* obj, unsigned long n, void** slot);
    void AutoDestroyInstance(SLib_instance* inst);
    static SNL* p_Callback_LoadSNL(LOA_tt_Ref* ref);
    static SNL* spo_GetNewSNLInstance(OBJ* obj, MDF* mdf);
};

struct SNL_Link {
    char pad0[0xc];
    TOOsarray tsa;
    void Destroy();
    void BuildEntriesLookup();
    long pu_GetEntryIdx(unsigned long key);
    static SNL_Link* p_Callback_Load(LOA_tt_Ref* ref);
};

// ---- Pump of the SCR handle queue (shared by fn_8015D890 / D984 / DA58 / DB48) -------------------------
// Re-evaluates the current handle (bit 0 = busy), then pops it: cur = handle, handle = next.
#define SNL_PUMP(cur)                                                                                           char* _b = (char*)lbl_8054DDF0; _b += 0x20000;                                                                   unsigned long _h = U32(_b, 0x380c);                                                                         if (_h & 1) {                                                                                                   if (_h & 0x10000) {                                                                                             char* _vid = lbl_8054DD84;                                                                                  unsigned long _lo = (_h & 0xffff) >> 1;                                                                     unsigned long _hi = (_h & 0xffff0000) >> 17;                                                                U32((char*)lbl_8054DDF0 + 0x20000, 0x380c) = (unsigned long)fn_80076DE4(_vid, PTR(_vid, 0xc) + 0x18, _hi, _lo);         } else {                                                                                                        char* _vid = lbl_8054DD84;                                                                                  unsigned long _lo = (_h & 0xffff) >> 1;                                                                     unsigned long _hi = (_h & 0xffff0000) >> 17;                                                                U32((char*)lbl_8054DDF0 + 0x20000, 0x380c) = (unsigned long)fn_80076DE4(_vid, PTR(_b, 0x3804) + 0x2c, _hi, _lo);         }                                                                                                       }                                                                                                           char* cur = (char*)U32((char*)lbl_8054DDF0 + 0x20000, 0x380c);                                              U32((char*)lbl_8054DDF0 + 0x20000, 0x380c) = U32((char*)lbl_8054DDF0 + 0x20000, 0x3810);

// NONMATCHING: 86.5% pump macro: base pointer register and argument order of the SCR handle update
extern "C" char* fn_8015D890(char* self) {
    SNL_PUMP(cur)
    lbl_8054DE20 -= 12;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    fn_8015F480(cur, lbl_8054DE1C[n]);
    return self + 4;
}

long SNL_StatusGet_C(SNL* s) { return s->i_GetStatus(); }

// NONMATCHING: 84.4% pump macro: base pointer register and argument order of the SCR handle update
extern "C" char* fn_8015D984(char* self) {
    SNL_PUMP(cur)
    fn_8007E434(((SNL*)cur)->i_GetStatus());
    return self + 4;
}

void SNL_Stop_C(SNL* s) { fn_80161048(s); }

// NONMATCHING: 84.1% pump macro: base pointer register and argument order of the SCR handle update
extern "C" char* fn_8015DA58(char* self) {
    SNL_PUMP(cur)
    fn_80161048(cur);
    return self + 4;
}

long SNL_Start_C(SNL* s, long id) {
    return New__15SLib_InstanceIdFP13SLib_instance(fn_8015FF68(s, id));
}

// NONMATCHING: 85.2% pump macro: base pointer register and argument order of the SCR handle update
extern "C" char* fn_8015DB48(char* self) {
    SNL_PUMP(cur)
    lbl_8054DE20 -= 4;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    long id = *(long*)lbl_8054DE1C[n];
    fn_8007E434(SNL_Start_C((SNL*)cur, id));
    return self + 4;
}

// NONMATCHING: 99.9% one instruction differs (not analysed further)
SNL* SNL::p_Callback_LoadSNL(LOA_tt_Ref* ref) {
    unsigned long cursor;
    long h = fn_8003101C((void*)lbl_8054DD80, ref, &cursor, 0, 0, -1);
    if (h == 0) return 0;
    SNL* inst = spo_GetNewSNLInstance((OBJ*)U32(ref, 0x8), 0);
    h = fn_801216E8(inst, h, (void*)U32(ref, 0x4));
    if (h == 0) {
        if (inst) ((SNL_VT*)inst)->v0(1);
        return 0;
    }
    if (U16(inst, 0x8) == 0) fn_8002CCDC(&h, 2, 0, 0);
    U32(inst, 0x20) = fn_8002CCDC(&h, 2, 0, 0);
    if (U32(inst, 0x20) != 0) {
        fn_800312A4(U32(inst, 0x20), (char*)inst + 0x24, (void (*)())SNL_Link::p_Callback_Load, 0, 0);
    }
    fn_801217E8(inst, (void*)U32(ref, 0x4));
    return inst;
}

SNL::~SNL() {}

void SNL::AfterLoading() {
    SNL_Link* l = (SNL_Link*)U32(this, 0x24);
    if (l) fn_8015EC58((char*)l);
}

long SNL::Load(OBJ* obj, unsigned long n, void** slot) {
    fn_800312A4(n, slot, (void (*)())SNL::p_Callback_LoadSNL, obj, 0);
    return 1;
}

extern "C" long fn_8015DDF8() { return 0x10; }

// SNL_Link constructor body (unnamed in the map).
extern "C" char* fn_8015DE00(char* self) {
    fn_80025884(self + 0xc);
    U32(self, 0x0) = 0;
    U32(self, 0x4) = 0;
    U32(self, 0x8) = 0;
    U32(self, 0x28) = 0;
    U32(self, 0x2c) = 0;
    fn_800258C0(self + 0xc, 4, 10, 0);
    U32(self, 0x30) = 0;
    U32(self, 0x34) = 0;
    U32(self, 0x38) = 0;
    U32(self, 0x3c) = 0;
    return self;
}

void SNL_Link::Destroy() {
    if (fn_80031E0C(this)) {
        fn_8015DED8((char*)this);
        if (this) {
            char* tsa = (char*)this + 0xc;
            if (tsa) fn_80025044(tsa, 0);
            fn_800403C4(lbl_804A807C, this);
        }
    }
}

// SNL_Link contents teardown: child, the two heap arrays, entries, curves.
extern "C" void fn_8015DED8(char* self) {
    if (U32(self, 0x30)) ((SNL_Link*)U32(self, 0x30))->Destroy();
    void* p = (void*)U32(self, 0x38);
    U32(self, 0x30) = 0;
    if (p) fn_800403C4(lbl_804A807C, p);
    p = (void*)U32(self, 0x3c);
    U32(self, 0x38) = 0;
    if (p) fn_800403C4(lbl_804A807C, p);
    U32(self, 0x3c) = 0;
    for (unsigned long i = 0; i < U32(self, 0x4); i++) {
        if (U32(((char**)PTR(self, 0x8))[i], 0x0)) ((SNL_VT*)lbl_8054E004)->v6((void*)U32(((char**)PTR(self, 0x8))[i], 0x0));
        U32(((char**)PTR(self, 0x8))[i], 0x0) = 0;
        if (U32(((char**)PTR(self, 0x8))[i], 0x4)) ((SNL_VT*)lbl_8054E004)->v6((void*)U32(((char**)PTR(self, 0x8))[i], 0x4));
        U32(((char**)PTR(self, 0x8))[i], 0x4) = 0;
        if (U32(((char**)PTR(self, 0x8))[i], 0x8)) fn_800403C4(lbl_804A807C, (void*)U32(((char**)PTR(self, 0x8))[i], 0x8));
        U32(((char**)PTR(self, 0x8))[i], 0x8) = 0;
        fn_800403C4(lbl_804A807C, ((char**)PTR(self, 0x8))[i]);
    }
    void* arr = (void*)U32(self, 0x8);
    U32(self, 0x4) = 0;
    if (arr) fn_800403C4(lbl_804A807C, arr);
    U32(self, 0x8) = 0;
    for (unsigned long j = 0; j < U32(self, 0x28); j++) {
        char* c = ((char**)PTR(self, 0x2c))[j];
        if (c) {
            if (U32(c, 0xc)) MTH_CurveDestroyFile((MTH_tt_Curve*)U32(c, 0xc));
            U32(c, 0xc) = 0;
            if (U32(c, 0x24)) MTH_CurveDestroyFile((MTH_tt_Curve*)U32(c, 0x24));
            U32(c, 0x24) = 0;
            if (U32(c, 0x30)) MTH_CurveDestroyFile((MTH_tt_Curve*)U32(c, 0x30));
            U32(c, 0x30) = 0;
            if (U32(c, 0x3c)) ((SNL_VT*)lbl_8054E004)->v6((void*)U32(c, 0x3c));
            U32(c, 0x3c) = 0;
            fn_800403C4(lbl_804A807C, c);
        }
    }
    void* curves = (void*)U32(self, 0x2c);
    U32(self, 0x28) = 0;
    if (curves) fn_800403C4(lbl_804A807C, curves);
    U32(self, 0x2c) = 0;
    fn_80025120(self + 0xc);
}

// Loader callback for an SNL_Link record: header, entries, curve records, child link.
#define LE(i) (((char**)PTR(link, 0x8))[i])     // entry i
#define LRo(o) (*(char**)(PTR(link, 0x2c) + (o)))  // curve record at byte offset o
// NONMATCHING: 98.8% loop register order of the curve records (one instruction longer)
SNL_Link* SNL_Link::p_Callback_Load(LOA_tt_Ref* ref) {
    unsigned long out;                      // r1+0xc
    unsigned long cur;                      // r1+8: loader result, then the stream cursor
    cur = fn_8003101C((void*)U32(ref, 0x0), ref, &out, 0, 0, -1);
    if (cur == 0 || out == 0) return 0;
    char* link = (char*)fn_8001CBD8(lbl_804A807C, 0x40);
    if (link) link = fn_8015DE00(link);
    U32(link, 0x0) = U32(ref, 0x4);
    unsigned long version = fn_8002CCDC(&cur, 2, 0, 0);
    U32(link, 0x4) = fn_8002CCDC(&cur, 2, 0, 0);
    U32(link, 0x8) = (unsigned long)fn_8001CBD8(lbl_804A807C, U32(link, 0x4) * 4);
    memset(PTR(link, 0x8), 0, U32(link, 0x4) * 4);
    for (unsigned long i = 0; i < U32(link, 0x4); i++) {
        ((char**)PTR(link, 0x8))[i] = (char*)fn_8001CBD8(lbl_804A807C, 0x10);
        U32(LE(i), 0x0) = 0;
        U32(LE(i), 0x4) = 0;
        U32(LE(i), 0xc) = i;
        unsigned long v1 = fn_8002CCDC(&cur, 2, 0, 0);
        unsigned long v2 = fn_8002CCDC(&cur, 2, 0, 0);
        fn_800312A4(v2, LE(i), (void (*)())fn_801E98B0, (void*)v1, 0);
        if (version >= 5) {
            unsigned long v3 = fn_8002CCDC(&cur, 2, 0, 0);
            fn_800312A4(v3, LE(i) + 0x4, (void (*)())fn_801E98B0, (void*)5, 0);
        } else {
            U32(LE(i), 0x4) = 0;
        }
        if (version != 0) {
            U32(LE(i), 0xc) = fn_8002CCDC(&cur, 2, 0, 0);
        }
        U32(LE(i), 0x8) = (unsigned long)fn_8001CBD8(lbl_804A807C, U32(link, 0x4) * 4);
        fn_8002D9B8(PTR(LE(i), 0x8), &cur, U32(link, 0x4), 2, 0);
    }
    U32(link, 0x28) = fn_8002CCDC(&cur, 2, 0, 0);
    U32(link, 0x2c) = (unsigned long)fn_8001CBD8(lbl_804A807C, U32(link, 0x28) * 4);
    memset(PTR(link, 0x2c), 0, U32(link, 0x28) * 4);
    float zero = lbl_8054F060;
    for (unsigned long off = 0, j = 0; j < U32(link, 0x28); j++, off += 4) {
        LRo(off) = (char*)fn_8001CBD8(lbl_804A807C, 0x44);
        U32(LRo(off), 0x0) = fn_8002CCDC(&cur, 2, 0, 0);
        *(unsigned short*)(LRo(off) + 0x4) = fn_8002CC1C(&cur, 2, 0);
        *(unsigned short*)(LRo(off) + 0x6) = fn_8002CC1C(&cur, 2, 0);
        U32(LRo(off), 0x8) = fn_8002CCDC(&cur, 2, 0, 0);
        unsigned long vE = fn_8002CCDC(&cur, 2, 0, 0);
        fn_800312A4(vE, LRo(off) + 0xc, (void (*)())MTH_p_Callback_CurveLoad, (void*)U32(ref, 0x0), 0);
        if (version >= 4) {
            FLT(LRo(off), 0x14) = fn_8002CE54(&cur, 2, 0);
        } else {
            FLT(LRo(off), 0x14) = zero;
        }
        FLT(LRo(off), 0x10) = fn_8002CE54(&cur, 2, 0);
        FLT(LRo(off), 0x20) = fn_8002CE54(&cur, 2, 0);
        if (version >= 5) {
            FLT(LRo(off), 0x18) = fn_8002CE54(&cur, 2, 0);
            FLT(LRo(off), 0x1c) = fn_8002CE54(&cur, 2, 0);
        } else {
            FLT(LRo(off), 0x18) = zero;
            FLT(LRo(off), 0x1c) = zero;
        }
        unsigned long vF = fn_8002CCDC(&cur, 2, 0, 0);
        fn_800312A4(vF, LRo(off) + 0x24, (void (*)())MTH_p_Callback_CurveLoad, (void*)U32(ref, 0x0), 0);
        if (version >= 4) {
            FLT(LRo(off), 0x2c) = fn_8002CE54(&cur, 2, 0);
        } else {
            FLT(LRo(off), 0x2c) = zero;
        }
        FLT(LRo(off), 0x28) = fn_8002CE54(&cur, 2, 0);
        unsigned long vG = fn_8002CCDC(&cur, 2, 0, 0);
        fn_800312A4(vG, LRo(off) + 0x30, (void (*)())MTH_p_Callback_CurveLoad, (void*)U32(ref, 0x0), 0);
        if (version >= 4) {
            FLT(LRo(off), 0x38) = fn_8002CE54(&cur, 2, 0);
        } else {
            FLT(LRo(off), 0x38) = zero;
        }
        FLT(LRo(off), 0x34) = fn_8002CE54(&cur, 2, 0);
        unsigned long vH = fn_8002CCDC(&cur, 2, 0, 0);
        unsigned long vI = fn_8002CCDC(&cur, 2, 0, 0);
        fn_800312A4(vI, LRo(off) + 0x3c, (void (*)())fn_801E98B0, (void*)vH, 0);
        FLT(LRo(off), 0x40) = fn_8002CE54(&cur, 2, 0);
    }
    if (version < 2) {
        char* curves = PTR(link, 0x2c);
        if (curves) {
            fn_800403C4(lbl_804A807C, PTR(curves, 0x4));
            U32(curves, 0x4) = 0;
        }
    }
    if (version > 2) {
        unsigned long vJ = fn_8002CCDC(&cur, 2, 0, 0);
        if (vJ != 0) {
            fn_800312A4(vJ, link + 0x30, (void (*)())SNL_Link::p_Callback_Load, 0, 0);
            U32(link, 0x34) = fn_8002CCDC(&cur, 2, 0, 0);
            U32(link, 0x38) = (unsigned long)fn_8001CBD8(lbl_804A807C, U32(link, 0x34) * U32(link, 0x4) * 4);
            fn_8002D9B8(PTR(link, 0x38), &cur, U32(link, 0x34) * U32(link, 0x4), 2, 0);
            U32(link, 0x3c) = (unsigned long)fn_8001CBD8(lbl_804A807C, U32(link, 0x34) * U32(link, 0x4) * 4);
            fn_8002D9B8(PTR(link, 0x3c), &cur, U32(link, 0x34) * U32(link, 0x4), 2, 0);
        }
    }
    ((SNL_Link*)link)->BuildEntriesLookup();
    return (SNL_Link*)link;
}

// Finds the record of key (a, b) in the link chain; returns the curve record at index ids[b] of entry a.
extern "C" char* fn_8015E7DC(char* self, unsigned long a, unsigned long b) {
    char* child = PTR(self, 0x30);
    if (child && a < U32(child, 0x4) && b < U32(child, 0x4)) return fn_8015E7DC(child, a, b);
    if (a >= U32(self, 0x4)) return 0;
    if (b >= U32(self, 0x4)) return 0;
    if (a == b) return 0;
    unsigned long idx = ((unsigned long*)PTR(((char**)PTR(self, 0x8))[a], 0x8))[b];
    if (idx >= U32(self, 0x28)) return 0;
    return ((char**)PTR(self, 0x2c))[idx];
}

void SNL_Link::BuildEntriesLookup() {
    fn_80025120(&tsa);
    fn_800258C0(&tsa, 4, 10, 0);
    tsa.SetFastMode(1);
    for (unsigned long i = 0; i < U32(this, 0x4); i++) {
        fn_80025B18(&tsa, (long)U32(((char**)PTR(this, 0x8))[i], 0xc), &i);
    }
    tsa.SetFastMode(0);
}

long SNL_Link::pu_GetEntryIdx(unsigned long key) {
    unsigned long* p = (unsigned long*)fn_80025A9C((char*)this + 0xc, key, 0);
    if (p) return (long)*p;
    return -1;
}

// Rebuilds the entries of L from its child: the child's entries come first, L's own entries follow.
#define LEo(o) (*(char**)(PTR(L, 0x8) + (o)))                  // entry of L at byte offset o
#define CEo(o) (*(char**)(PTR(PTR(L, 0x30), 0x8) + (o)))       // entry of the child at byte offset o
// NONMATCHING: 91.5% one instruction short (size 776 vs 780), not analysed further
extern "C" void fn_8015E94C(char* L) {
    char* C = PTR(L, 0x30);
    if (C == 0) return;
    if (U32(C, 0x4) == 0) return;
    U32(L, 0x8) = (unsigned long)fn_800404E8(lbl_804A807C, PTR(L, 0x8), (U32(L, 0x4) + U32(C, 0x4)) * 4);
    fn_802AB9F8(PTR(L, 0x8) + U32(C, 0x4) * 4, PTR(L, 0x8), U32(L, 0x4) * 4);
    unsigned long i = 0, off = 0;
    for (; i < U32(PTR(L, 0x30), 0x4); i++, off += 4) {
        LEo(off) = (char*)fn_8001CBD8(lbl_804A807C, 0x10);
        U32(LEo(off), 0x0) = U32(CEo(off), 0x0) ? (unsigned long)fn_801BD17C((void*)U32(CEo(off), 0x0)) : 0;
        U32(LEo(off), 0x4) = U32(CEo(off), 0x4) ? (unsigned long)fn_801BD17C((void*)U32(CEo(off), 0x4)) : 0;
        U32(LEo(off), 0xc) = U32(CEo(off), 0xc);
        U32(LEo(off), 0x8) = (unsigned long)fn_8001CBD8(lbl_804A807C, (U32(PTR(L, 0x30), 0x4) + U32(L, 0x4)) * 4);
        memset(PTR(LEo(off), 0x8), 0, (U32(PTR(L, 0x30), 0x4) + U32(L, 0x4)) * 4);
        if (U32(L, 0x3c)) {
            unsigned long k;
            for (k = U32(PTR(L, 0x30), 0x4); k < U32(PTR(L, 0x30), 0x4) + U32(L, 0x4); k++) {
                ((unsigned long*)PTR(LEo(off), 0x8))[k] =
                    ((unsigned long*)PTR(L, 0x3c))[(k - U32(PTR(L, 0x30), 0x4)) + U32(L, 0x4) * i];
            }
        }
    }
    unsigned long total = U32(PTR(L, 0x30), 0x4) + U32(L, 0x4);
    for (; i < total; i++, off += 4) {
        U32(LEo(off), 0x8) = (unsigned long)fn_800404E8(lbl_804A807C, PTR(LEo(off), 0x8), total * 4);
        fn_802AB9F8(PTR(LEo(off), 0x8) + U32(PTR(L, 0x30), 0x4) * 4, PTR(LEo(off), 0x8), U32(L, 0x4) * 4);
        unsigned long k;
        for (k = 0; k < U32(PTR(L, 0x30), 0x4); k++) {
            unsigned long v = 0;
            if (PTR(L, 0x38)) {
                v = ((unsigned long*)PTR(L, 0x38))[(i - U32(PTR(L, 0x30), 0x4)) * U32(PTR(L, 0x30), 0x4) + k];
            }
            ((unsigned long*)PTR(LEo(off), 0x8))[k] = v;
        }
    }
    void* p3c = (void*)PTR(L, 0x3c);
    U32(L, 0x4) = total;
    if (p3c) fn_800403C4(lbl_804A807C, p3c);
    void* p38 = (void*)PTR(L, 0x38);
    U32(L, 0x3c) = 0;
    if (p38) fn_800403C4(lbl_804A807C, p38);
    U32(L, 0x38) = 0;
    U32(L, 0x34) = 0;
    ((SNL_Link*)L)->BuildEntriesLookup();
}

// Re-syncs the frame table of L with its child, then posts the prefetch requests of its entries.
// NONMATCHING: 89.5% copy-loop layout of the grow path (field reloads, shared E94C call placement)
extern "C" void fn_8015EC58(char* L) {
    if (U32(L, 0x34) != 0 && PTR(L, 0x30) != 0) {
        unsigned long N = U32(L, 0x34);
        unsigned long Cc = U32(PTR(L, 0x30), 0x4);
        if (Cc == N) {
            fn_8015E94C(L);
        } else {
            if (Cc < N) {
                char* old38 = PTR(L, 0x38);
                U32(L, 0x38) = (unsigned long)fn_8001CBD8(lbl_804A807C, Cc * U32(L, 0x4) * 4);
                for (unsigned long k = 0; k < U32(L, 0x4); k++) {
                    for (unsigned long j = 0; j < U32(PTR(L, 0x30), 0x28); j++) {
                        ((unsigned long*)PTR(L, 0x38))[U32(PTR(L, 0x30), 0x4) * k + j] =
                            ((unsigned long*)old38)[U32(L, 0x34) * k + j];
                    }
                }
                fn_800403C4(lbl_804A807C, old38);
            } else {
                U32(L, 0x3c) = (unsigned long)fn_800404E8(lbl_804A807C, PTR(L, 0x3c), Cc * U32(L, 0x4) * 4);
                memset(PTR(L, 0x3c) + U32(L, 0x4) * N * 4, 0, U32(L, 0x4) * (Cc - N) * 4);
                char* old38 = PTR(L, 0x38);
                U32(L, 0x38) = (unsigned long)fn_8001CBD8(lbl_804A807C, Cc * U32(L, 0x4) * 4);
                for (unsigned long k = 0; k < U32(L, 0x4); k++) {
                    for (unsigned long j = 0; j < U32(L, 0x34); j++) {
                        ((unsigned long*)PTR(L, 0x38))[U32(PTR(L, 0x30), 0x4) * k + j] =
                            ((unsigned long*)old38)[U32(L, 0x34) * k + j];
                    }
                }
                fn_800403C4(lbl_804A807C, old38);
            }
            fn_8015E94C(L);
        }
    }
    for (unsigned long q = 0; q < U32(L, 0x4); q++) {
        char* e = ((char**)PTR(L, 0x8))[q];
        if (U32(e, 0x0)) {
            PostRequest__13SLib_prefetchFPC9SLib_fileUlUlUl((void*)PTR(lbl_8054E004, 0xa68), (void*)U32(e, 0x0), 0xff, 0, 0);
        }
    }
}

// SNL constructor body.
// NONMATCHING: 86.9% constant scheduling of the constructor stores
extern "C" char* fn_8015EE78(char* self) {
    fn_80120F20(self);
    float z = lbl_8054F060;
    U16(self, 0xa) = 0x29;
    U32(self, 0x0) = (unsigned long)lbl_8044DA50;
    U32(self, 0x20) = 0;
    U32(self, 0x24) = 0;
    U32(self, 0x50) = 0;
    U32(self, 0x54) = 0;
    U32(self, 0x58) = 0;
    U32(self, 0x5c) = 0;
    U32(self, 0x60) = 0;
    U32(self, 0x64) = 0;
    U32(self, 0x68) = 0;
    U32(self, 0x70) = 0;
    U32(self, 0x80) = 0;
    U32(self, 0x88) = 0;
    U32(self, 0x8c) = 0;
    U32(self, 0x94) = 0;
    U32(self, 0x44) = 0xffffffff;
    U32(self, 0x48) = 0xffffffff;
    U32(self, 0x28) = 0;
    U32(self, 0x4c) = 0xffffffff;
    U32(self, 0x38) = 0;
    U32(self, 0x40) = 0;
    FLT(self, 0x30) = z;
    FLT(self, 0x34) = z;
    FLT(self, 0xa0) = z;
    FLT(self, 0x9c) = z;
    FLT(self, 0x98) = z;
    return self;
}

// SNL reinitialisation: releases the SLib instance slots and resets the fields.
extern "C" void fn_8015EF2C(char* self) {
    fn_801210A4(self);
    if (PTR(self, 0x50) && fn_801C828C((void*)lbl_8054E004, PTR(self, 0x50))) ((SNL_VT*)lbl_8054E004)->v4(PTR(self, 0x50));
    if (PTR(self, 0x5c) && fn_801C828C((void*)lbl_8054E004, PTR(self, 0x5c))) ((SNL_VT*)lbl_8054E004)->v4(PTR(self, 0x5c));
    if (PTR(self, 0x68) && fn_801C828C((void*)lbl_8054E004, PTR(self, 0x68))) ((SNL_VT*)lbl_8054E004)->v4(PTR(self, 0x68));
    if (PTR(self, 0x80) && fn_801C828C((void*)lbl_8054E004, PTR(self, 0x80))) ((SNL_VT*)lbl_8054E004)->v4(PTR(self, 0x80));
    if (PTR(self, 0x8c) && fn_801C828C((void*)lbl_8054E004, PTR(self, 0x8c))) ((SNL_VT*)lbl_8054E004)->v4(PTR(self, 0x8c));
    if (PTR(self, 0x54) && fn_801C828C((void*)lbl_8054E004, PTR(self, 0x54))) ((SNL*)self)->AutoDestroyInstance((SLib_instance*)PTR(self, 0x54));
    if (PTR(self, 0x60) && fn_801C828C((void*)lbl_8054E004, PTR(self, 0x60))) ((SNL*)self)->AutoDestroyInstance((SLib_instance*)PTR(self, 0x60));
    if (PTR(self, 0x6c) && fn_801C828C((void*)lbl_8054E004, PTR(self, 0x6c))) ((SNL*)self)->AutoDestroyInstance((SLib_instance*)PTR(self, 0x6c));
    if (PTR(self, 0x84) && fn_801C828C((void*)lbl_8054E004, PTR(self, 0x84))) ((SNL*)self)->AutoDestroyInstance((SLib_instance*)PTR(self, 0x84));
    if (PTR(self, 0x90) && fn_801C828C((void*)lbl_8054E004, PTR(self, 0x90))) ((SNL*)self)->AutoDestroyInstance((SLib_instance*)PTR(self, 0x90));
    U32(self, 0x50) = 0;
    U32(self, 0x5c) = 0;
    U32(self, 0x68) = 0;
    U32(self, 0x80) = 0;
    U32(self, 0x8c) = 0;
    U32(self, 0x54) = 0;
    U32(self, 0x60) = 0;
    U32(self, 0x6c) = 0;
    U32(self, 0x84) = 0;
    U32(self, 0x90) = 0;
    U32(self, 0x44) = 0xffffffff;
    U32(self, 0x48) = 0xffffffff;
    U32(self, 0x28) = 0;
    U32(self, 0x38) = 0;
    U32(self, 0x40) = 0;
}
