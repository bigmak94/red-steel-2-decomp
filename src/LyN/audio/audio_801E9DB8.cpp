// SLib sound variables, category lists and the sound variable manager ctor/dtor/setters, engine 0x801E9DB8-0x801EAA3C (packet D0337).
// Layouts (raw offsets, from the asm):
//   SLib_category_manager (sound variable record): u16 key +0x00, u8* list +0x04, u8 count +0x08, u32 global flag +0x0C.
//   SLib_tt_Category (list of records): u32 +0x00, u16 +0x04, u16 +0x06, vtable +0x0C, u16 count +0x10, record** items +0x14.
//   SLib_sound_variable_manager: defs +0x00, gvals +0x04, gkeys +0x08, u16 gcount +0x0C, lowners +0x10, lvals +0x14,
//                                lkeys +0x18, u32 lcount +0x1C.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];          // engine heap (fn_800403C4 = free)
extern void* lbl_8054E004;                // SLib instance pointer (sda21)
extern char lbl_804501F8[];               // vtable of SLib_tt_Category

extern "C" void* fn_8001CBD8(void*, unsigned long);                  // heap alloc
extern "C" void* fn_800404E8(void*, void*, unsigned long);           // heap realloc
extern "C" void fn_800403C4(void*, void*);                           // heap free
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);       // read u32 from the cursor
extern "C" unsigned short fn_8002CC1C(void*, long, long);            // read u16
extern "C" unsigned char fn_8002C964(void*, long, long);            // read u8
extern "C" void fn_8002D720(void*, void*, unsigned long, long, long);
extern "C" void fn_8002DD9C(void*, void*, unsigned char, const char*);
extern "C" void* fn_8003101C(unsigned long, void*, unsigned long*, long, long, long);
extern "C" void** fn_80025A9C(void*, unsigned long, long);
extern "C" unsigned long fn_8002BE14();                              // clock
extern "C" void fn_8002C82C(long);                                   // wait
extern "C" void fn_801BD388(void*);
extern "C" void fn_801BCF10(void*, long);                            // base ctor
extern "C" void fn_801BCF34(void*, long);                            // base dtor (flag 0 = no delete)

class SLib_category_manager {
public:
    long po_GetCategInstanceList(unsigned long id) const;
    unsigned short key;                   // 0x00
    char p2[2];
    unsigned char* list;                  // 0x04
    unsigned char n8;                     // 0x08
    char p9[3];
    unsigned long global;                 // 0x0C
};

struct SLib_tt_Category {
    unsigned long x0;                     // 0x00
    unsigned short x4;                    // 0x04
    unsigned short x6;                    // 0x06
    char pad8[4];
    void* vt;                             // 0x0C
    unsigned short count;                 // 0x10
    char pad12[2];
    SLib_category_manager** items;        // 0x14
};

// View of an SLib_tt_Category through its vtable (vptr at +0xC, first virtual = deleting destructor at vtable +8).
struct SLib_tt_Category_Base_ { char pad[0xC]; };
struct SLib_tt_Category_V : SLib_tt_Category_Base_ {
    virtual void* vf0(long flag);
};

struct SLib_ref2_ { unsigned long a0; unsigned long a4; };

struct SLib_set_inst_ { char p0[0x9f4]; long x9f4; };

struct SLib_set_ {
    char p0[0x9ac];
    void* arr;                            // 0x9AC
    unsigned long stride;                 // 0x9B0
    char p1[4];
    unsigned long count;                  // 0x9B8
};

struct SLib_sound_variable_file;

class SLib_sound_variable_manager {
public:
    SLib_sound_variable_manager();
    ~SLib_sound_variable_manager();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void Destroy();
    void Reinit();
    void SetFile(SLib_sound_variable_file* f);
    void SetValue(void* owner, unsigned long key, unsigned long value);
    void Global_SetValue(unsigned long key, unsigned long value);
    void Local_SetValue(void* owner, unsigned long key, unsigned long value);

    void* defs;                           // 0x00
    unsigned char* gvals;                 // 0x04
    unsigned short* gkeys;                // 0x08
    unsigned short gcount;                // 0x0C
    char pad0e[2];
    const void** lowners;                 // 0x10
    unsigned char* lvals;                 // 0x14
    unsigned short* lkeys;                // 0x18
    unsigned long lcount;                 // 0x1C
};

// Engine functions of this packet (names kept as in the symbol table).
extern "C" void* fn_801E9F1C(void* p);
extern "C" void* fn_801E9F34(void* p, long flag);
extern "C" void fn_801E9FA0(void* dst, void* src);
extern "C" void* fn_801EA024(void* v, void* cur);
extern "C" long fn_801EA144(void* v);
extern "C" long fn_801EA150(void* v, unsigned long value);
extern "C" void fn_801EA224(void* v, unsigned long idx);
extern "C" unsigned long fn_801EA2D0(void* v);
extern "C" void* fn_801EA5A0(void* self, void* cur);
extern "C" void fn_801EA700(void* self, unsigned long idx);
extern "C" void* fn_801EA790(void* defs, unsigned long key);

// Stream reads go through fn_8002CCDC (u32), fn_8002CC1C (u16), fn_8002C964 (u8) on the cursor.
extern "C" void fn_801E9DB8(void* self) {
    SLib_set_* s = (SLib_set_*)self;
    for (unsigned long i = 0; i < s->count; i++) {
        if (((SLib_set_inst_*)lbl_8054E004)->x9f4) break;
        char* q = (char*)s->arr + i * s->stride + 4;
        void* p = q ? *(void**)q : 0;
        fn_801BD388(p);
    }
}

extern "C" void fn_801E9E34(void* self) {
    unsigned long n;
    void* cur = &n;
    n = fn_8002CCDC(&cur, 2, 0, 0);
    for (unsigned long i = 0; i < n; i++) {
        if (((SLib_set_inst_*)lbl_8054E004)->x9f4) break;
        unsigned long id = fn_8002CCDC(&cur, 2, 0, 0);
        void** r = fn_80025A9C((char*)self + 0x9AC, id, 0);
        void* p = r ? *r : 0;
        unsigned long x = fn_8002CCDC(&cur, 2, 0, 0);
        long t0 = fn_8002BE14();
        if (p) fn_801BD388(p);
        long t1 = fn_8002BE14();
        fn_8002C82C(x - (t1 - t0));
    }
}

extern "C" void* fn_801E9F1C(void* p) {
    SLib_category_manager* v = (SLib_category_manager*)p;
    v->key = 0;
    v->list = 0;
    v->n8 = 0;
    v->global = 0;
    return v;
}

extern "C" void* fn_801E9F34(void* p, long flag) {
    SLib_category_manager* v = (SLib_category_manager*)p;
    if (v) {
        if (v->list) fn_800403C4(lbl_804A807C, v->list);
        if ((short)flag > 0) fn_800403C4(lbl_804A807C, v);
    }
    return p;
}

// NONMATCHING: 93.9% key/global stores in the other order (target loads key then global, then stores key then global;
// ~40 variants of statement/declaration order, const and temporaries only move the loads)
extern "C" void fn_801E9FA0(void* dst, void* src) {
    SLib_category_manager* s = (SLib_category_manager*)src;
    unsigned short k = s->key;
    SLib_category_manager* d = (SLib_category_manager*)dst;
    d->global = s->global;
    d->key = k;
    while (d->n8 != 0) fn_801EA224(d, 0);
    for (unsigned long i = 0; i < s->n8; i++) fn_801EA150(d, s->list[i]);
    d->n8 = s->n8;
}

extern "C" void* fn_801EA024(void* vp, void* cur) {
    SLib_category_manager* self = (SLib_category_manager*)vp;
    if (fn_8002CCDC(&cur, 2, 0, 0) > 1) return 0;
    self->key = fn_8002CC1C(&cur, 2, 0);
    self->global = fn_8002CCDC(&cur, 2, 0, 0);
    self->n8 = fn_8002C964(&cur, 2, 0);
    fn_8002D720(0, &cur, 0x40, 1, 0);
    fn_8002DD9C(0, &cur, 1, 0);
    self->list = (unsigned char*)fn_8001CBD8(lbl_804A807C, self->n8 * 4);
    for (unsigned long i = 0; i < self->n8; i++) {
        self->list[i] = fn_8002C964(&cur, 2, 0);
        fn_8002D720(0, &cur, 0x40, 1, 0);
    }
    return cur;
}

// Appends value to the byte list (max 255). Returns 0 and undoes the append when the value is already there.
extern "C" long fn_801EA150(void* vp, unsigned long value) {
    SLib_category_manager* self = (SLib_category_manager*)vp;
    unsigned char n = self->n8;
    if (n == 0xff) return 0;
    self->n8++;
    if (self->list == 0) self->list = (unsigned char*)fn_8001CBD8(lbl_804A807C, 4);
    else self->list = (unsigned char*)fn_800404E8(lbl_804A807C, self->list, (unsigned char)(n + 1) * 4);
    for (unsigned long i = 0; i < self->n8 - 1; i++) {
        if (self->list[i] == value) {
            fn_801EA224(self, self->n8 - 1);
            return 0;
        }
    }
    self->list[self->n8 - 1] = value;
    return 1;
}

// Removes entry idx of the byte list.
extern "C" void fn_801EA224(void* vp, unsigned long idx) {
    SLib_category_manager* self = (SLib_category_manager*)vp;
    self->n8--;
    for (unsigned long i = idx; i < self->n8; i++) self->list[i] = self->list[i + 1];
    self->list = (unsigned char*)fn_800404E8(lbl_804A807C, self->list, self->n8 * 4);
}

// Returns 1 when id is in the byte list of this object.
long SLib_category_manager::po_GetCategInstanceList(unsigned long id) const {
    for (unsigned long i = 0; i < n8; i++) {
        if (id == list[i]) return 1;
    }
    return 0;
}

extern "C" void* fn_801EA2DC(void* vp) {
    SLib_tt_Category* self = (SLib_tt_Category*)vp;
    fn_801BCF10(self, 0);
    self->vt = lbl_804501F8;
    self->items = 0;
    self->count = 0;
    self->x4 = 8;
    self->x0 = 0;
    return self;
}

extern "C" void* fn_801EA334(void* vp, long flag) {
    SLib_tt_Category* self = (SLib_tt_Category*)vp;
    if (self) {
        self->vt = lbl_804501F8;
        for (unsigned long i = 0; i < self->count; i++) fn_801E9F34(self->items[i], 1);
        if (self->items) fn_800403C4(lbl_804A807C, self->items);
        fn_801BCF34(self, 0);
        if ((short)flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Copies category list b into a (b == 0 deletes a through its vtable).
extern "C" void fn_801EA3E8(void* ap, void* bp) {
    SLib_tt_Category* a = (SLib_tt_Category*)ap;
    SLib_tt_Category* b = (SLib_tt_Category*)bp;
    if (!b) {
        if (a) ((SLib_tt_Category_V*)a)->vf0(1);
        return;
    }
    a->x4 = b->x4;
    a->x6 = b->x6;
    while (a->count != 0) fn_801EA700(a, 0);
    if (b->count != 0) {
        if (a->items != 0) {
            if (b->count != a->count) a->items = (SLib_category_manager**)fn_800404E8(lbl_804A807C, a->items, b->count * 4);
        } else {
            a->items = (SLib_category_manager**)fn_8001CBD8(lbl_804A807C, b->count * 4);
        }
        for (unsigned long i = 0; i < b->count; i++) {
            SLib_category_manager* p = (SLib_category_manager*)fn_8001CBD8(lbl_804A807C, 0x10);
            if (p) p = (SLib_category_manager*)fn_801E9F1C(p);
            a->items[i] = p;
            fn_801E9FA0(a->items[i], b->items[i]);
        }
    } else {
        a->items = 0;
    }
    a->count = b->count;
}

extern "C" long fn_801EA520(void* self_, void* arg_) {
    SLib_tt_Category* self = (SLib_tt_Category*)self_;
    SLib_ref2_* arg = (SLib_ref2_*)arg_;
    self->x0 = arg->a4;
    unsigned long out;
    void* cur = fn_8003101C(arg->a0, arg, &out, 0, 0, -1);
    if (!cur) return 0;
    if (out == 0) return 1;
    return fn_801EA5A0(self, cur) != 0;
}

extern "C" void* fn_801EA5A0(void* vp, void* cur) {
    SLib_tt_Category* self = (SLib_tt_Category*)vp;
    if (fn_8002CCDC(&cur, 2, 0, 0) > 1) return 0;
    unsigned short n = fn_8002CC1C(&cur, 2, 0);
    self->count = n;
    self->items = (SLib_category_manager**)fn_8001CBD8(lbl_804A807C, n * 4);
    for (unsigned long i = 0; i < self->count; i++) {
        SLib_category_manager* p = (SLib_category_manager*)fn_8001CBD8(lbl_804A807C, 0x10);
        if (p) p = (SLib_category_manager*)fn_801E9F1C(p);
        self->items[i] = p;
        cur = fn_801EA024(self->items[i], cur);
        if (!cur) return 0;
    }
    fn_8002DD9C(0, &cur, 1, 0);
    return cur;
}

extern "C" long fn_801EA698(void* vp) {
    SLib_tt_Category* self = (SLib_tt_Category*)vp;
    unsigned long i;
    long size = self->count * 4 + 6;
    for (i = 0; i < self->count; i++) size += fn_801EA144(self->items[i]);
    return size;
}

// Defined after its caller fn_801EA698 (the target calls it out of line).
extern "C" long fn_801EA144(void* vp) {
    SLib_category_manager* v = (SLib_category_manager*)vp;
    return v->n8 + 11;
}

// Removes entry idx of the record list.
extern "C" void fn_801EA700(void* vp, unsigned long idx) {
    SLib_tt_Category* self = (SLib_tt_Category*)vp;
    fn_801E9F34(self->items[idx], 1);
    for (unsigned long i = idx; i < self->count - 1; i++) self->items[i] = self->items[i + 1];
    self->count--;
    self->items = (SLib_category_manager**)fn_800404E8(lbl_804A807C, self->items, (unsigned short)self->count * 4);
}

// Finds the record with this key (u16) in the list.
// NONMATCHING: 96.8% key and byte offset swapped in registers (target: off r5, hoisted key r6, element r4; the in-place
// hoisted cast gives off r6/key r4, an explicit local gives the right registers but clrlwi before li)
extern "C" void* fn_801EA790(void* dp, unsigned long key) {
    SLib_tt_Category* defs = (SLib_tt_Category*)dp;
    unsigned long off = 0;
    for (unsigned long i = 0; i < defs->count; i++) {
        SLib_category_manager* e = *(SLib_category_manager**)((char*)defs->items + off);
        if ((unsigned short)key == e->key) return e;
        off += 4;
    }
    return 0;
}

SLib_sound_variable_manager::SLib_sound_variable_manager() {
    defs = 0;
    gvals = 0;
    gkeys = 0;
    gcount = 0;
    lowners = 0;
    lvals = 0;
    lkeys = 0;
}

SLib_sound_variable_manager::~SLib_sound_variable_manager() {
    Destroy();
}

void SLib_sound_variable_manager::Destroy() {
    if (gvals) fn_800403C4(lbl_804A807C, gvals);
    gvals = 0;
    if (gkeys) fn_800403C4(lbl_804A807C, gkeys);
    gkeys = 0;
    gcount = 0;
    if (lvals) fn_800403C4(lbl_804A807C, lvals);
    lvals = 0;
    if (lowners) fn_800403C4(lbl_804A807C, lowners);
    lowners = 0;
    if (lkeys) fn_800403C4(lbl_804A807C, lkeys);
    lkeys = 0;
    lcount = 0;
    defs = 0;
}

void SLib_sound_variable_manager::Reinit() {
    void* d = defs;
    Destroy();
    defs = d;
}

void SLib_sound_variable_manager::SetFile(SLib_sound_variable_file* f) {
    Destroy();
    defs = f;
}

void SLib_sound_variable_manager::SetValue(void* owner, unsigned long key, unsigned long value) {
    if (defs) {
        SLib_category_manager* var = (SLib_category_manager*)fn_801EA790(defs, key);
        if (var) {
            if (!var->po_GetCategInstanceList(value)) value = fn_801EA2D0(var);
            if (var->global) Global_SetValue(key, value);
            else if (owner) Local_SetValue(owner, key, value);
        }
    }
}

// Defined after its caller SetValue (the target calls it out of line).
extern "C" unsigned long fn_801EA2D0(void* vp) {
    SLib_category_manager* v = (SLib_category_manager*)vp;
    return v->list[0];
}
