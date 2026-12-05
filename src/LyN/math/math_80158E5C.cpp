// COB navigation layer script natives and helpers (COB = the navigation/collision object returned by
// fn_8010EA98(0x14)). Engine functions 0x80158E5C-0x80159838.
// COB: +0x70 COB_tt_Layer** layers, +0x78 entry table (u16 n @0, COB_tt_Ent_* ents @4).
// COB_tt_Layer: +0x84 u16 record array (stride 0x18), +0x98 record array (stride 0x304).
// COB_tt_Ent_ (0xE4 bytes): u16 id, u16 cnt, u32 flags, u16* sub list @0xA0, name string @0xA4.
#include "LyN/lyn.h"

struct COB_tt_Layer { char p0[0x84]; char* p84; char p88[0x98 - 0x88]; char* p98; };
struct COB_tt_Ent_ {
    unsigned short id;                 // +0x00
    unsigned short cnt;                // +0x02
    unsigned long flags;               // +0x04 bit flags (set by fn_801596D0, tested by fn_801597CC)
    char p8[0xA0 - 0x08];
    unsigned short* sub;               // +0xA0 u16 index list into the entry table
    char name[0x40];                   // +0xA4 string (strcpy target of fn_80159564)
};
struct COB_tt_Tbl_ { unsigned short n; char p2[2]; COB_tt_Ent_* ents; };

class COB {
public:
    char p0[0x70];
    COB_tt_Layer** layers;             // +0x70
    char p1[4];
    COB_tt_Tbl_* tbl;                  // +0x78
    char* NavNodeGet(COB_tt_Layer* layer, unsigned short idx);   // COB::NavNodeGet (0x8013FE8C)
};

extern "C" long fn_8007E2C0();                 // pop long
extern "C" void* fn_8007E2EC();                // pop pointer
extern "C" float fn_8007F238();                // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();      // pop vector pointer
extern "C" void fn_8007E434(long v);           // push long
extern "C" COB* fn_8010EA98(long id);          // engine object by id (0x14 = COB)
extern "C" long fn_80146094(long a, long b, void* c, void* d);
extern "C" unsigned long fn_801418D4(COB* self, COB_tt_Layer* layer, MTH_tt_Vector3* v, unsigned long old, float f);
extern "C" unsigned long fn_80076DE4(char* u, char* list, unsigned long a, unsigned long b);
extern "C" void fn_801586EC(COB* self, long layer, unsigned short idx);
extern "C" unsigned long fn_801592A4(COB* self, long layer, unsigned short idx);
extern "C" char* fn_8003C134(char* dst, const char* src);     // strcpy
extern char* lbl_8054DDF0;
extern char* lbl_8054DD84;
extern unsigned long lbl_8054DF18;
extern unsigned long lbl_8054DF1C;

// NONMATCHING: 98.7% register allocation of the four pops
extern "C" char* fn_80158E5C(char* pc) {
    void* a = fn_8007E2EC();
    void* b = fn_8007E2EC();
    long c = fn_8007E2C0();
    long d = fn_8007E2C0();
    fn_8007E434(fn_80146094(d, c, b, a));
    return pc + 4;
}

extern "C" char* fn_80158EB8(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" long fn_80158EEC(COB* self, long layer, long idx) {
    COB_tt_Layer* l = self->layers[layer];
    return *(long*)(l->p98 + idx * 0x304 + 0x14C);
}

// NONMATCHING: 99.0% register allocation
extern "C" char* fn_80158F0C(char* pc) {
    long idx = fn_8007E2C0();
    long layer = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_8007E434(fn_80158EEC(o, layer, idx));
    return pc + 4;
}

// NONMATCHING: 91.6% register allocation in the table-state branches
extern "C" unsigned long fn_80158F60(COB* self, long layer, MTH_tt_Vector3* v, float f) {
    unsigned long s = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);
    if (s & 1) {
        if (s & 0x10000) {
            char* u = lbl_8054DD84;
            *(unsigned long*)(lbl_8054DDF0 + 0x2380C) =
                fn_80076DE4(u, *(char**)(u + 0xC) + 0x18, (s & 0xFFFF0000UL) >> 17, (unsigned short)((unsigned short)s >> 1));
        } else {
            char* list = (char*)*(unsigned long*)(lbl_8054DDF0 + 0x23804) + 0x2C;
            *(unsigned long*)(lbl_8054DDF0 + 0x2380C) =
                fn_80076DE4(lbl_8054DD84, list, (s & 0xFFFF0000UL) >> 17, (unsigned short)((unsigned short)s >> 1));
        }
    }
    unsigned long old = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);
    *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);
    return (unsigned short)fn_801418D4(self, self->layers[layer], v, old, f);
}

extern "C" char* fn_80159058(char* pc) {
    long layer;
    float f = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    layer = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_8007E434(fn_80158F60(o, layer, v, f));
    return pc + 4;
}

// Same code as fn_80158F60 (the engine has two copies of this worker).
// NONMATCHING: 91.6% register allocation in the table-state branches (copy of fn_80158F60)
extern "C" unsigned long fn_801590C0(COB* self, long layer, MTH_tt_Vector3* v, float f) {
    unsigned long s = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);
    if (s & 1) {
        if (s & 0x10000) {
            char* u = lbl_8054DD84;
            *(unsigned long*)(lbl_8054DDF0 + 0x2380C) =
                fn_80076DE4(u, *(char**)(u + 0xC) + 0x18, (s & 0xFFFF0000UL) >> 17, (unsigned short)((unsigned short)s >> 1));
        } else {
            char* list = (char*)*(unsigned long*)(lbl_8054DDF0 + 0x23804) + 0x2C;
            *(unsigned long*)(lbl_8054DDF0 + 0x2380C) =
                fn_80076DE4(lbl_8054DD84, list, (s & 0xFFFF0000UL) >> 17, (unsigned short)((unsigned short)s >> 1));
        }
    }
    unsigned long old = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);
    *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);
    return (unsigned short)fn_801418D4(self, self->layers[layer], v, old, f);
}

extern "C" char* fn_801591B8(char* pc) {
    long layer;
    float f = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    layer = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_8007E434(fn_801590C0(o, layer, v, f));
    return pc + 4;
}

extern "C" unsigned long fn_80159220(COB* self, long layer, long idx) {
    char* p = self->layers[layer]->p84;
    return *(unsigned short*)(p + idx * 0x18);
}

extern "C" char* fn_8015923C(char* pc) {
    long idx = fn_8007E2C0();
    long layer = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_801586EC(o, layer, (unsigned short)idx);
    fn_8007E434(fn_80159220(o, layer, idx));
    return pc + 4;
}

// NONMATCHING: 96.6% layer index CSE differs
extern "C" char* fn_801592D8(char* pc) {
    COB* o;
    long layer;
    long idx = fn_8007E2C0();
    layer = fn_8007E2C0();
    o = fn_8010EA98(0x14);
    o->NavNodeGet(o->layers[layer], (unsigned short)idx);
    fn_8007E434(fn_801592A4(o, layer, idx));
    return pc + 4;
}

// Defined after its caller fn_801592D8 so that the caller keeps a bl (see guide pitfalls).
extern "C" unsigned long fn_801592A4(COB* self, long layer, unsigned short idx) {
    return *(unsigned long*)(self->NavNodeGet(self->layers[layer], idx) + 0x1C);
}

// NONMATCHING: 96.3% target recomputes layers[layer] for the second NavNodeGet (CSE)
extern "C" char* fn_80159348(char* pc) {
    long idx = fn_8007E2C0();
    long layer = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    o->NavNodeGet(o->layers[layer], (unsigned short)idx);
    fn_8007E434(*(long*)(o->NavNodeGet(o->layers[layer], (unsigned short)idx) + 0x18));
    return pc + 4;
}

// NONMATCHING: 91.1% loop register allocation
extern "C" long fn_801593C4(COB* self, long key, unsigned long cap, unsigned long* out) {
    COB_tt_Tbl_* t = self->tbl;
    if (t == 0) return -1;
    unsigned long off = 0;
    for (unsigned long i = 0; i < t->n; i++) {
        COB_tt_Ent_* e = (COB_tt_Ent_*)((char*)t->ents + off);
        if (key == e->id) {
            if (e->cnt < cap) cap = e->cnt;
            for (unsigned long u = 0; u < cap; u++) {
                char* ents = (char*)self->tbl->ents;
                unsigned short* sub = *(unsigned short**)(ents + off + 0xA0);
                out[u] = *(unsigned short*)(ents + sub[u] * 0xE4);
            }
            return cap;
        }
        off += 0xE4;
    }
    return -1;
}

// NONMATCHING: 99.2% register allocation
extern "C" char* fn_80159468(char* pc) {
    unsigned long* out = (unsigned long*)fn_8007E2EC();
    long cap = fn_8007E2C0();
    long key = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_8007E434(fn_801593C4(o, key, cap, out));
    return pc + 4;
}

// NONMATCHING: 69.7% table-pointer register allocation in the loop
extern "C" long fn_801594C8(COB* self, long key) {
    COB_tt_Tbl_* t = self->tbl;
    if (t == 0) return -1;
    unsigned long off = 0;
    for (unsigned long i = 0; i < t->n; i++) {
        if (key == *(unsigned short*)((char*)t->ents + off)) {
            return *(unsigned short*)((char*)t->ents + off + 2);
        }
        off += 0xE4;
    }
    return -1;
}

extern "C" char* fn_8015951C(char* pc) {
    long key = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_8007E434(fn_801594C8(o, key));
    return pc + 4;
}

// NONMATCHING: 99.0% register allocation
extern "C" void fn_80159564(COB* self, long key, char* src) {
    if (self->tbl == 0) return;
    unsigned long off = 0;
    for (unsigned long i = 0; i < self->tbl->n; i++) {
        COB_tt_Ent_* e = (COB_tt_Ent_*)((char*)self->tbl->ents + off);
        if (key == e->id) fn_8003C134(e->name, src);
        off += 0xE4;
    }
}

// NONMATCHING: 99.0% register allocation
extern "C" char* fn_801595E4(char* pc) {
    long src = fn_8007E2C0();
    long key = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_80159564(o, key, (char*)src);
    return pc + 4;
}

// NONMATCHING: 98.1% register allocation
extern "C" char* fn_80159634(COB* self, long key) {
    COB_tt_Tbl_* t = self->tbl;
    if (t == 0) return 0;
    unsigned long off = 0;
    for (unsigned long i = 0; i < t->n; i++) {
        COB_tt_Ent_* e = (COB_tt_Ent_*)((char*)t->ents + off);
        if (key == e->id) return e->name;
        off += 0xE4;
    }
    return 0;
}

extern "C" char* fn_80159688(char* pc) {
    long key = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_8007E434((long)fn_80159634(o, key));
    return pc + 4;
}

// NONMATCHING: 86.7% register allocation in the key==-1 and key loops
extern "C" void fn_801596D0(COB* self, unsigned long bit, long key) {
    lbl_8054DF18 = bit;
    lbl_8054DF1C = 1UL << bit;
    COB_tt_Tbl_* t = self->tbl;
    if (t == 0) return;
    if (key == -1) {
        unsigned long off = 0;
        for (unsigned long i = 0; i < self->tbl->n; i++) {
            char* ents = (char*)self->tbl->ents;
            *(unsigned long*)(ents + off + 4) |= lbl_8054DF1C;
            off += 0xE4;
        }
    } else {
        unsigned short k = (unsigned short)key;
        unsigned long off = 0;
        for (unsigned long i = 0; i < t->n; i++) {
            if (k == *(unsigned short*)((char*)t->ents + off)) {
                COB_tt_Ent_* e = (COB_tt_Ent_*)((char*)t->ents + off);
                e->flags |= lbl_8054DF1C;
                return;
            }
            off += 0xE4;
        }
    }
}

extern "C" char* fn_8015977C(char* pc) {
    long key = fn_8007E2C0();
    unsigned long bit = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_801596D0(o, bit, key);
    return pc + 4;
}

// NONMATCHING: 81.3% register allocation of mask and loop counters
extern "C" unsigned long fn_801597CC(COB* self, unsigned long bit, long key) {
    lbl_8054DF18 = bit;
    unsigned long mask = 1UL << bit;
    lbl_8054DF1C = mask;
    COB_tt_Tbl_* t = self->tbl;
    if (t == 0) return 1;
    unsigned long k = (unsigned short)key;
    unsigned long off = 0;
    for (unsigned long i = 0; i < t->n; i++) {
        COB_tt_Ent_* e = (COB_tt_Ent_*)((char*)t->ents + off);
        if (k == e->id) return mask & e->flags;
        off += 0xE4;
    }
    return 1;
}

extern "C" char* fn_80159838(char* pc) {
    long key = fn_8007E2C0();
    long bit = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_8007E434((long)fn_801597CC(o, bit, key));
    return pc + 4;
}
