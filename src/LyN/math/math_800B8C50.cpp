// Engine: LIP (lip-sync / morph-lip object) of the math module, 0x800B8C50-0x800B989C.
// LIP object (0x7C bytes, heap lbl_804A807C): +0x00 vtbl, +0x0A short (0x1B at construction), +0x18 owner OBJ*,
//   +0x20 table pointer (LIP_Table, filled by fn_800B90E4 from the universe), +0x24 element of list A (freed in
//   Reinit/Destroy), +0x28..0x4B list A header (0x24 bytes; first word = owner copy after ReinitLips),
//   +0x4C short, +0x50 element of list B, +0x54..0x77 list B header (0x24 bytes), +0x78 long.
#include "LyN/lyn.h"

struct LOA_tt_Ref { char p0[4]; void* f4; OBJ* f8; };

// Table record filled by fn_80076DE4: base pointer +0x24, element stride +0x28, count +0x30.
struct LIP_Table { char p0[0x24]; char* base; unsigned long stride; char p2C[4]; unsigned long count; };

// Geometry list of a model: list head at +0x64, node next pointer at +0x08 of the node, vtable of the node
// with slot 6 (test, returns a type) and slot 7 (action on the MDF's +0x20 block).
class LIP_Node {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual long f4();                          // vtable word at +0x18: test, returns a type
    virtual void f5(void* block);               // vtable word at +0x1C: action on the MDF's +0x20 block
    char p4[4];
    LIP_Node* next;                             // +0x08
};
struct LIP_Geo { char p0[0x64]; LIP_Node* head; };

class MDF {
public:
    LIP_Geo* po_GetGeometric(long index);
};

// Element of +0x24: first word is the record table (stride 0x20, flags at +0x0A and +0x10).
struct LIP_Elem { char* recs; };

// Modifier of an OBJ: instance block at +0x20, visual pointer at +0xD8.
class LIP_Vis {
public:
    virtual void f0(); virtual void f1();
    virtual void* f2(long a);                   // vtable word at +0x10: geometry of the visual
};
struct LIP_Mod { char p0[0x20]; char p20[0xB8]; LIP_Vis* vis; };

struct TOOarray;
class K3D_VisualInstance;
class GOM_morph {
public:
    void* pt_SearchInstance(K3D_VisualInstance* inst, unsigned long* idx);
};
enum GOM_Type { GOM_Type_0 = 0 };
class K3D_geometric {
public:
    GOM_morph* po_GetGOM(GOM_Type type, unsigned long a);
};
class ViD {
public:
    LIP_Mod* po_ModifierFindByID(TOOarray* arr, unsigned short type, unsigned long idx);
};
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);

struct OBJ {
    char p0[0x2C];
    char* f2C;                        // modifier table base
    unsigned long f30;                // modifier table stride
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long start);
};

class LIP {
public:
    void* vtbl;                       // +0x00
    char p04[0x0A - 0x04];
    unsigned short h0A;               // +0x0A
    char p0C[0x18 - 0x0C];
    OBJ* owner;                       // +0x18
    char p1C[0x20 - 0x1C];
    LIP_Table* table;                 // +0x20
    void* f24;                        // +0x24
    OBJ* f28;                         // +0x28 (list A header: owner, then count/base below)
    char p2C[0x30 - 0x2C];
    unsigned long f30;                // +0x30 record count (list A)
    char* f34;                        // +0x34 second record table, stride 0x1C (list A)
    char p38[0x4C - 0x38];
    unsigned short h4C;               // +0x4C
    char p4E[0x50 - 0x4E];
    void* f50;                        // +0x50
    char p54[0x78 - 0x54];            // +0x54 (list B header)
    long f78;                         // +0x78

    LIP* po_Duplicate(OBJ* owner, unsigned long a, MDF* mdf);
    static LIP* p_Callback_LoadLIP(LOA_tt_Ref* ref);
    long Load(OBJ* obj, unsigned long a, void** pp);
    void* GetGomInstance(GOM_morph** out, OBJ* obj, unsigned long idx);
    void Destroy(unsigned long a, unsigned long b);
    static LIP* spo_GetNewLIPInstance(OBJ* owner, MDF* mdf);
    LIP* po_GetNewInstance(OBJ* owner, MDF* mdf);
    void ReinitMorph();
    void ReinitLips();
    void ReinitExpr();
};

extern char lbl_8044B258[];                // LIP vtable
extern char lbl_804A807C[0x480];           // heap manager
extern void* lbl_8054DD84;                 // universe (ViD singleton)

extern "C" void fn_80120F20(void* self);                                   // base constructor
extern "C" void fn_80120F5C(void* self, unsigned long flag);                // base destroy
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void fn_801210A4(void* self);
extern "C" void fn_80193D5C(void* list, void* elem, long flag);
extern "C" void fn_80193BA8(void* p);
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void fn_80193CDC(void* list, void* elem, long a, long b);
extern "C" void* fn_8003101C(void* loader, void* src, unsigned long* out, long x, long y, long z);
extern "C" void fn_800312A4(unsigned long id, void** slot, void (*cb)(), void* a, long b);
extern "C" long fn_801216E8(void* node, long h, void* cur);
extern "C" void fn_801217E8(void* node, void* cur);
extern "C" void fn_80025B18(void* table, long key, void* entry);
extern "C" char* fn_800B95B0(char* pc);
extern "C" char* fn_800B969C(char* pc);
extern "C" char* fn_800B9794(char* pc);
extern "C" char* lbl_8054DE18;             // VM stack data
extern "C" char** lbl_8054DE1C;            // VM stack: pointer per slot
extern "C" long lbl_8054DE20;              // VM stack: byte offset of the top
extern "C" long lbl_8054DE24;              // VM stack: slot count
extern "C" long fn_8007E2C0();                 // VM pop long
extern "C" float fn_8007F238();                 // VM pop float
extern void* lbl_8054DDF0;                 // script context (cur at +0x2380C, next at +0x23810)
extern char lbl_804B2904[];                // callback table
extern void* lbl_8054DD80;                 // resource loader
extern "C" void fn_801944E0(void* owner, void* list, void* elem, long flag);

// Virtual slot 2 (vtable word at +8) of a LIP, called with a long argument.
class LIP_V {
public:
    virtual void f0(long arg);
    virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6();
    virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12();
    virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18();
    virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual LIP* f25(OBJ* owner, MDF* mdf);   // vtable word at +0x6C: duplicate
};
static inline void LIP_VCall0(LIP* self, long arg) {
    ((LIP_V*)self)->f0(arg);
}

// ---- LIP construction, lookup, destruction ----

extern "C" LIP* __ct__3LIPFv(LIP* self) {
    fn_80120F20(self);
    self->vtbl = lbl_8044B258;
    self->h0A = 0x1B;
    self->table = 0;
    self->f24 = 0;
    self->h4C = 0;
    memset(&self->f28, 0, 0x24);
    self->f50 = 0;
    self->f78 = 0;
    memset(self->p54, 0, 0x24);
    return self;
}

LIP* LIP::spo_GetNewLIPInstance(OBJ* owner, MDF* mdf) {
    LIP* p;
    if (mdf != 0) {
        p = (LIP*)mdf;
    } else {
        unsigned long* tab = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx = tab ? tab[*(unsigned long*)(heap + 0x388)] : 0;
        void* user = *(void**)(heap + idx * 0x2c + 0x3c);
        p = (LIP*)fn_800400DC(heap, 0x7C, user);
        if (p) p = __ct__3LIPFv(p);
    }
    p->owner = owner;
    return p;
}

LIP* LIP::po_GetNewInstance(OBJ* owner, MDF* mdf) {
    return spo_GetNewLIPInstance(owner, mdf);
}

void LIP::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        fn_80120F5C(this, a);
        if (f24 != 0) {
            fn_80193D5C(&f28, f24, 1);
            fn_80193BA8(f24);
            f24 = 0;
        }
        if (f50 != 0) {
            fn_80193D5C(p54, f50, 1);
            fn_80193BA8(f50);
            f50 = 0;
        }
        if (a != 0 && this != 0) {
            LIP_VCall0(this, 1);
        }
    }
}

extern "C" LIP* __dt__3LIPFv(LIP* self, short del) {
    if (self != 0 && (long)del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

LIP* LIP::po_Duplicate(OBJ* owner, unsigned long a, MDF* mdf) {
    LIP* node = ((LIP_V*)this)->f25(owner, mdf);
    fn_8012107C(this, owner, node, a);
    return node;
}

extern "C" void fn_800B90E4(LIP* self);

extern "C" void fn_800B8ECC(LIP* self) {
    fn_801210A4(self);
    fn_800B90E4(self);
    self->ReinitMorph();
    self->ReinitLips();
    self->ReinitExpr();
}

void LIP::ReinitMorph() {
    OBJ* obj;
    unsigned long i, m, k;
    MDF* mdf;
    LIP_Node* node;
    if (table != 0) {
        for (i = 0; i < table->count; i++) {
            obj = *(OBJ**)(table->base + i * table->stride);
            if (obj != 0) {
                m = obj->u32_ModifierFindByType(3, 0xFFFFFFFF);
                while (m != 0xFFFFFFFF) {
                    mdf = *(MDF**)(*(char**)((char*)obj + 0x2C) + m * *(unsigned long*)((char*)obj + 0x30));
                    for (k = 0; k < 6; k++) {
                        LIP_Geo* geo = mdf->po_GetGeometric(k);
                        if (geo != 0) {
                            node = geo->head;
                            while (node != 0) {
                                if (node->f4() == 3) {
                                    node->f5((char*)mdf + 0x20);
                                }
                                node = node->next;
                            }
                        }
                    }
                    m = obj->u32_ModifierFindByType(3, m);
                }
            }
        }
    }
}

void LIP::ReinitLips() {
    if (f24 != 0) {
        fn_80193D5C(&f28, f24, 1);
        fn_80193BA8(f24);
        f24 = 0;
    }
    h4C = 0;
    f28 = owner;
}

void LIP::ReinitExpr() {
    if (f50 != 0) {
        fn_80193D5C(p54, f50, 1);
        fn_80193BA8(f50);
        f50 = 0;
    }
}

extern "C" void fn_800B90E4(LIP* self) {
    self->table = (LIP_Table*)fn_80076DE4(lbl_8054DD84, (char*)self->owner + 0x2c, 6, 0);
}

void* LIP::GetGomInstance(GOM_morph** out, OBJ* obj, unsigned long idx) {
    LIP_Mod* mod = ((ViD*)lbl_8054DD84)->po_ModifierFindByID((TOOarray*)((char*)obj + 0x2C), 3, idx);
    if (mod == 0) return 0;
    void* geo;
    if (mod->vis != 0) {
        geo = mod->vis->f2(0);
    } else {
        geo = 0;
    }
    if (geo == 0) return 0;
    GOM_morph* gom = ((K3D_geometric*)geo)->po_GetGOM((GOM_Type)3, 0);
    *out = gom;
    if (gom != 0) {
        return gom->pt_SearchInstance((K3D_VisualInstance*)((char*)mod + 0x20), 0);
    }
    return 0;
}

extern "C" void* fn_800B91D8(void* self, long index) {
    return 0;
}

extern "C" void fn_800B9390(LIP* self);

extern "C" void fn_800B91E0(LIP* self, void* p, float f) {
    if (p == 0) {
        fn_800B9390(self);
    } else {
        self->f78 = 0;
        if (self->f50 != 0) {
            fn_80193D5C(self->p54, self->f50, 1);
            fn_80193BA8(self->f50);
        }
        self->f50 = p;
        if (p != 0) {
            LOA_AddRefToAddress__FPvl(p, 1);
            fn_80193CDC(self->p54, self->f50, 1, 0);
            fn_801944E0(self->owner, self->p54, self->f50, 1);
        }
    }
}

extern "C" void fn_800B9284(LIP* self, LIP_Elem* p, unsigned long flags, float f) {
    self->h4C = (unsigned short)flags;
    if (self->f24 != 0) {
        fn_80193D5C(&self->f28, self->f24, 1);
        fn_80193BA8(self->f24);
    }
    self->f24 = p;
    if (p != 0) {
        LOA_AddRefToAddress__FPvl(p, 1);
        fn_80193CDC(&self->f28, self->f24, 1, 0);
        fn_801944E0(self->owner, &self->f28, self->f24, 1);
        for (unsigned long i = 0; i < self->f30; i++) {
            *(unsigned short*)(((LIP_Elem*)self->f24)->recs + i * 0x20 + 0x0A) |= 0x320;
            *(unsigned long*)(((LIP_Elem*)self->f24)->recs + i * 0x20 + 0x10) |= (unsigned long)self->h4C << 1;
            *(unsigned short*)(self->f34 + i * 0x1C + 0x06) |= 1;
        }
    }
}

extern "C" void fn_800B9390(LIP* self) {
    if (self->f50 != 0) {
        self->ReinitMorph();
        fn_80193D5C(self->p54, self->f50, 1);
        fn_80193BA8(self->f50);
        self->f50 = 0;
    }
}

extern "C" long fn_800B93E8(void* self) {
    return 0x10;
}

// LOA load callback: creates the LIP for a loaded resource (called through the LOA callback slot).
LIP* LIP::p_Callback_LoadLIP(LOA_tt_Ref* ref) {
    unsigned long out;
    LIP* node;
    void* h = fn_8003101C(lbl_8054DD80, ref, &out, 0, 0, -1);
    if (h == 0) return 0;
    node = spo_GetNewLIPInstance(ref->f8, 0);
    if (fn_801216E8(node, (long)h, ref->f4) == 0) {
        if (node != 0) {
            LIP_VCall0(node, 1);
        }
        return 0;
    }
    fn_801217E8(node, ref->f4);
    return node;
}

long LIP::Load(OBJ* obj, unsigned long a, void** pp) {
    fn_800312A4(a, pp, (void (*)())p_Callback_LoadLIP, obj, 0);
    return 1;
}

extern "C" void fn_800B94E4(LIP* self) {
}

struct LIP_Entry { void (*cb)(); long key; long z; };

// Registers the three per-morph callbacks in the table lbl_804B2904, keyed by the LIP type (+0x0A) and a stage.
extern "C" void fn_800B94E8(LIP* self) {
    LIP_Entry e1;
    LIP_Entry e2;
    LIP_Entry e3;
    memset(&e1, 0, 0xC);
    e1.cb = (void (*)())fn_800B95B0;
    e1.key = (unsigned long)self->h0A + 0x10000;
    fn_80025B18(lbl_804B2904, e1.key, &e1);
    memset(&e2, 0, 0xC);
    e2.cb = (void (*)())fn_800B969C;
    e2.key = (unsigned long)self->h0A + 0x20000;
    fn_80025B18(lbl_804B2904, e2.key, &e2);
    memset(&e3, 0, 0xC);
    e3.cb = (void (*)())fn_800B9794;
    e3.key = (unsigned long)self->h0A + 0x30000;
    fn_80025B18(lbl_804B2904, e3.key, &e3);
}

// Script context step (macro: an inline helper with an if would not be inlined): takes the current record
// (cur) out of the context, resolving a handle first when the low bit is set.
#define LIP_TAKE_CUR(rec) {     char* s_ = (char*)lbl_8054DDF0 + 0x20000;     unsigned long v_ = *(unsigned long*)(s_ + 0x380c);     if (v_ & 1) {         if (v_ & 0x10000) {             *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));         } else {             *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));         }     }     (rec) = (LIP*)*(void**)((char*)lbl_8054DDF0 + 0x2380c);     *(void**)((char*)lbl_8054DDF0 + 0x2380c) = *(void**)((char*)lbl_8054DDF0 + 0x23810); }

// VM native: takes the current record out of the script context, pops a float and a long, and applies them.
extern "C" char* fn_800B95B0(char* pc) {
    LIP* rec;
    LIP_TAKE_CUR(rec);
    float f = fn_8007F238();
    long n = fn_8007E2C0();
    fn_800B91E0(rec, (void*)n, f);
    return pc + 4;
}

// VM native: takes the current record out of the script context, pops a long, a float and a long.
extern "C" char* fn_800B969C(char* pc) {
    LIP* rec;
    LIP_TAKE_CUR(rec);
    long flags = fn_8007E2C0();
    float f = fn_8007F238();
    long n = fn_8007E2C0();
    fn_800B9284(rec, (LIP_Elem*)n, (unsigned long)flags, f);
    return pc + 4;
}

// VM native: takes the current record out of the script context and pushes its +0x78 word (long).
extern "C" char* fn_800B9794(char* pc) {
    LIP* rec;
    LIP_TAKE_CUR(rec);
    long v = rec->f78;
    *(long*)(lbl_8054DE18 + lbl_8054DE20) = v;
    lbl_8054DE1C[lbl_8054DE24++] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE20 += 4;
    return pc + 4;
}
