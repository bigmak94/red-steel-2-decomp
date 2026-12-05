// ZDE (zone) script natives and zone queries, engine 0x8010E9B4-0x8010F8EC (packet D0503).
// Layouts (raw offsets, from the asm):
//   ZDE: +0x20 list pointer (ZDE_List_: items at +0x6C, count at +0x70), +0x24 u8 SnP cell index.
//   SnP_Reference: +0x68 u32 flags (bit 0 = dirty, set means re-sort the cell).
// Script-VM handle globals as in ACT_8008DB5C.cpp (lbl_8054DDF0 + 0x2380C current / 0x23810 pending / 0x23804 pool).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_M_VecCopy

#define ZU32(p, o) (*(unsigned long*)((char*)(p) + (o)))

struct ZDE_List_ { char pad[0x6c]; char** items; long count; };   // list at ZDE +0x20

struct SnP_Reference;
struct SnP {
    void Sort();
    void SortRef(SnP_Reference*);
};
struct SnP_Manager {
    static SnP_Manager* po_GetManager();
    SnP* po_GetSnP(unsigned long) const;
};
struct TOOarray;
struct ViD { void ModifierApply(TOOarray*, OBJ*); };
struct OBJ { void Apply(); };

extern void* lbl_8054DD84;                  // universe (ViD singleton)
extern void* lbl_8054DDF0;                  // script-VM globals (see header)
extern void** lbl_8054DE1C;                 // pointer stack base
extern unsigned long lbl_8054DE20;          // pointer stack byte cursor
extern unsigned long lbl_8054DE24;          // pointer stack count

extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
extern "C" long fn_8007E2C0();              // pop long
extern "C" void* fn_8007E2EC();             // pop pointer
extern "C" MTH_tt_Vector3* fn_8007E678();   // pop vector
extern "C" void fn_8007E434(long v);        // push long
extern "C" void fn_8006C02C(void* universe);
extern "C" long fn_8010BCE8(void* zde, void* out, long a, long b);
extern "C" long fn_8010BE98(void* zde, void* out, long a, long b, long c, long d);
extern "C" long fn_8010B0FC(void* zde, MTH_tt_Vector3* p);
extern "C" long fn_8010B580(void* zde, void* ref, long flag);
extern "C" void fn_8010C9D4(void* zde);
extern "C" void* fn_8010EA98(long);
extern "C" long fn_8010EFD4(char* self, long);
extern "C" unsigned long fn_8010F0CC(char* self, long idx, long);
extern "C" unsigned long fn_8010F1F0(char* self, long idx, long);
extern "C" void fn_8010F314(void* self, long mask);
void ZDE_SortRef_C(ZDE* self, long mask);

// Takes the current handle: resolved when bit 0 is set (bit 16 selects the universe pool, otherwise the pool at
// +0x23804); the pending handle at +0x23810 then becomes current.
#define ZDE_TAKE_CUR(dst) { \
    char* g = (char*)lbl_8054DDF0 + 0x20000; \
    unsigned long v = *(unsigned long*)(g + 0x380c); \
    if (v & 1) { \
        if (v & 0x10000) { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1); \
        } else { \
            char* pool = *(char**)(g + 0x3804) + 0x2c; \
            unsigned long idx = (v & 0xFFFF0000) >> 17; \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, pool, idx, (v & 0xFFFF) >> 1); \
        } \
    } \
    dst = *(char**)((char*)lbl_8054DDF0 + 0x2380c); \
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); \
}

// ---- 0x8010E9B4: native, zone op with flag 0 on the taken zone; pushes the result
// NONMATCHING: 87.5% handle-take macro: base/pool register choice (r3 vs r4)
extern "C" char* fn_8010E9B4(char* pc) {
    char* cur;
    ZDE_TAKE_CUR(cur);
    void* ref = fn_8010EA98(0x13);
    fn_8007E434(fn_8010B580(cur, ref, 0));
    return pc + 4;
}

// ---- 0x8010EA98: pops a handle pointer from the VM pointer stack and resolves it (returns the raw word when unresolved)
// NONMATCHING: 94.3% pop-resolve: register choice of the resolved-result join
extern "C" void* fn_8010EA98(long) {
    unsigned long sp = lbl_8054DE20;
    unsigned long n = lbl_8054DE24;
    lbl_8054DE20 = sp - 4;
    n = n - 1;
    lbl_8054DE24 = n;
    unsigned long h = *(unsigned long*)lbl_8054DE1C[n];
    void* r = (void*)h;
    if (h & 1) {
        if (h & 0x10000) {
            r = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (h & 0xFFFF0000) >> 17, (h & 0xFFFF) >> 1);
        } else {
            r = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (h & 0xFFFF0000) >> 17, (h & 0xFFFF) >> 1);
        }
    }
    return r;
}

// ---- 0x8010EB54: ZDE::PosOverlap(MTH_tt_Vector3*) entry: tail call to the overlap test
long ZDE_ZdePosOverlap_C(ZDE* z, MTH_tt_Vector3* p) {
    return fn_8010B0FC(z, p);
}

// ---- 0x8010EB58: native, overlap test of the taken zone against a popped position
// NONMATCHING: 87.0% handle-take macro: base/pool register choice (r3 vs r4)
extern "C" char* fn_8010EB58(char* pc) {
    char* cur;
    ZDE_TAKE_CUR(cur);
    MTH_tt_Vector3* p = fn_8007E678();
    fn_8007E434(fn_8010B0FC(cur, p));
    return pc + 4;
}

// ---- 0x8010EC34: collects the overlapping objects of a zone at a position
long ZDE_ZdePosGetAllOverlaps_C(ZDE* z, OBJ** out, long a, long b) {
    long r = fn_8010BCE8(z, out, a, b);
    fn_8006C02C(lbl_8054DD84);
    return r;
}

// ---- 0x8010EC6C: native, ZdePosGetAllOverlaps on the taken zone (out pointer, two longs popped)
// NONMATCHING: 88.8% handle-take macro: base/pool register choice (r3 vs r4)
extern "C" char* fn_8010EC6C(char* pc) {
    char* cur;
    ZDE_TAKE_CUR(cur);
    long b;
    long a = fn_8007E2C0();
    b = fn_8007E2C0();
    void* out = fn_8007E2EC();
    long r = fn_8010BCE8(cur, out, a, b);
    fn_8006C02C(lbl_8054DD84);
    fn_8007E434(r);
    return pc + 4;
}

// ---- 0x8010ED70: collects the overlapping objects of a zone for a modifier query
long ZDE_ZdeMdfGetAllOverlaps_C(ZDE* z, OBJ** out, long a, long b) {
    long r = fn_8010BE98(z, out, b, a, 0, 0);
    fn_8006C02C(lbl_8054DD84);
    return r;
}

// ---- 0x8010EDBC: native, ZdeMdfGetAllOverlaps with flags 0 / 0
// NONMATCHING: 89.2% handle-take macro: base/pool register choice (r3 vs r4)
extern "C" char* fn_8010EDBC(char* pc) {
    char* cur;
    ZDE_TAKE_CUR(cur);
    long b;
    long a = fn_8007E2C0();
    b = fn_8007E2C0();
    void* out = fn_8007E2EC();
    long r = fn_8010BE98(cur, out, a, b, 0, 0);
    fn_8006C02C(lbl_8054DD84);
    fn_8007E434(r);
    return pc + 4;
}

// ---- 0x8010EEC8: native, ZdeMdfGetAllOverlaps with flags 1 / 0
// NONMATCHING: 89.2% handle-take macro: base/pool register choice (r3 vs r4)
extern "C" char* fn_8010EEC8(char* pc) {
    char* cur;
    ZDE_TAKE_CUR(cur);
    long b;
    long a = fn_8007E2C0();
    b = fn_8007E2C0();
    void* out = fn_8007E2EC();
    long r = fn_8010BE98(cur, out, a, b, 1, 0);
    fn_8006C02C(lbl_8054DD84);
    fn_8007E434(r);
    return pc + 4;
}

// ---- 0x8010EFD4: number of entries in the zone's list (0 without a list); the second argument is unused
extern "C" long fn_8010EFD4(char* self, long) {
    ZDE_List_* list = *(ZDE_List_**)(self + 0x20);
    if (list == 0) {
        return 0;
    }
    return list->count;
}

// ---- 0x8010EFF0: native, pops an index and pushes the list count
// NONMATCHING: 87.0% handle-take macro: base/pool register choice (r3 vs r4)
extern "C" char* fn_8010EFF0(char* pc) {
    char* cur;
    ZDE_TAKE_CUR(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_8010EFD4(cur, idx));
    return pc + 4;
}

// ---- 0x8010F0CC: u32 word of list entry idx (0 when there is no list or idx is out of range)
extern "C" unsigned long fn_8010F0CC(char* self, long idx, long) {
    ZDE_List_* list = *(ZDE_List_**)(self + 0x20);
    if (list == 0) {
        return 0;
    }
    if (idx >= list->count) {
        return 0;
    }
    return *(unsigned long*)list->items[idx];
}

// ---- 0x8010F108: native, list entry word (second popped = index, first popped = unused third argument)
// NONMATCHING: 87.7% handle-take macro: base/pool register choice (r3 vs r4)
extern "C" char* fn_8010F108(char* pc) {
    char* cur;
    ZDE_TAKE_CUR(cur);
    long b;
    long a = fn_8007E2C0();
    b = fn_8007E2C0();
    fn_8007E434(fn_8010F0CC(cur, b, a));
    return pc + 4;
}

// ---- 0x8010F1F0: u32 word at +4 of list entry idx (0 when there is no list or idx is out of range)
extern "C" unsigned long fn_8010F1F0(char* self, long idx, long) {
    ZDE_List_* list = *(ZDE_List_**)(self + 0x20);
    if (list == 0) {
        return 0;
    }
    if (idx >= list->count) {
        return 0;
    }
    return *(unsigned long*)(list->items[idx] + 4);
}

// ---- 0x8010F22C: native, list entry word at +4 (same argument layout as 0x8010F108)
// NONMATCHING: 87.7% handle-take macro: base/pool register choice (r3 vs r4)
extern "C" char* fn_8010F22C(char* pc) {
    char* cur;
    ZDE_TAKE_CUR(cur);
    long b;
    long a = fn_8007E2C0();
    b = fn_8007E2C0();
    fn_8007E434(fn_8010F1F0(cur, b, a));
    return pc + 4;
}

// ---- 0x8010F314: recomputes the zone box, then sorts the SnP cells selected by the mask (bit i = cell i)
extern "C" void fn_8010F314(void* self, long mask) {
    char* s = (char*)self;
    fn_8010C9D4(self);
    char* ref;
    unsigned long i;
    for (i = 0; i < 3; i++) {
        if ((mask & ((long)1 << i)) == 0) {
            continue;
        }
        ref = *(char**)(s + 0x20);
        if (ref == 0) {
            continue;
        }
        if (*(unsigned char*)(s + 0x24) != i) {
            continue;
        }
        if ((ZU32(ref, 0x68) & 1) == 0) {
            continue;
        }
        SnP* snp = SnP_Manager::po_GetManager()->po_GetSnP(i);
        snp->Sort();
    }
}

// ---- 0x8010F3A0: native, pops a mask and sorts the selected cells
// NONMATCHING: 86.8% handle-take macro: base/pool register choice (r3 vs r4)
extern "C" char* fn_8010F3A0(char* pc) {
    char* cur;
    ZDE_TAKE_CUR(cur);
    long m = fn_8007E2C0();
    fn_8010F314(cur, m);
    return pc + 4;
}

// ---- 0x8010F478: like 0x8010F314 but re-sorts each dirty reference of the selected cells (SnP::SortRef)
void ZDE_SortRef_C(ZDE* self, long mask) {
    char* s = (char*)self;
    fn_8010C9D4(self);
    char* ref;
    unsigned long i;
    for (i = 0; i < 3; i++) {
        if ((mask & ((long)1 << i)) == 0) {
            continue;
        }
        ref = *(char**)(s + 0x20);
        if (ref == 0) {
            continue;
        }
        if (*(unsigned char*)(s + 0x24) != i) {
            continue;
        }
        if ((ZU32(ref, 0x68) & 1) == 0) {
            continue;
        }
        SnP* snp = SnP_Manager::po_GetManager()->po_GetSnP(i);
        snp->SortRef((SnP_Reference*)ref);
    }
}

// ---- 0x8010F508: native, pops a mask and re-sorts the selected references
// NONMATCHING: 86.8% handle-take macro: base/pool register choice (r3 vs r4)
extern "C" char* fn_8010F508(char* pc) {
    char* cur;
    ZDE_TAKE_CUR(cur);
    long m = fn_8007E2C0();
    ZDE_SortRef_C((ZDE*)cur, m);
    return pc + 4;
}

// ---- 0x8010F5E0: native, zone op with flag 1 on the taken zone; pushes the result
// NONMATCHING: 87.5% handle-take macro: base/pool register choice (r3 vs r4)
extern "C" char* fn_8010F5E0(char* pc) {
    char* cur;
    ZDE_TAKE_CUR(cur);
    void* ref = fn_8010EA98(0x13);
    fn_8007E434(fn_8010B580(cur, ref, 1));
    return pc + 4;
}

// ---- 0x8010F6C4: native, ZdeMdfGetAllOverlaps with flags 0 / 1
// NONMATCHING: 89.2% handle-take macro: base/pool register choice (r3 vs r4)
extern "C" char* fn_8010F6C4(char* pc) {
    char* cur;
    ZDE_TAKE_CUR(cur);
    long b;
    long a = fn_8007E2C0();
    b = fn_8007E2C0();
    void* out = fn_8007E2EC();
    long r = fn_8010BE98(cur, out, a, b, 0, 1);
    fn_8006C02C(lbl_8054DD84);
    fn_8007E434(r);
    return pc + 4;
}

// ---- 0x8010F7D0: native, ZdeMdfGetAllOverlaps with flags 1 / 1
// NONMATCHING: 89.2% handle-take macro: base/pool register choice (r3 vs r4)
extern "C" char* fn_8010F7D0(char* pc) {
    char* cur;
    ZDE_TAKE_CUR(cur);
    long b;
    long a = fn_8007E2C0();
    b = fn_8007E2C0();
    void* out = fn_8007E2EC();
    long r = fn_8010BE98(cur, out, a, b, 1, 1);
    fn_8006C02C(lbl_8054DD84);
    fn_8007E434(r);
    return pc + 4;
}

// ---- 0x8010F8DC: OBJ::Apply(): tail call to the modifier apply on the universe
void OBJ::Apply() {
    ((ViD*)lbl_8054DD84)->ModifierApply((TOOarray*)((char*)this + 0x2c), this);
}
