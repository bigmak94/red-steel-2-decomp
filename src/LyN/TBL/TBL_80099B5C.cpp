// TBO (table object) load and shape-model resolve; handle-stack callbacks; AFX (effects) IFV accessors.
#include "LyN/lyn.h"

struct OBJ;
struct MDF;

struct TBL_Map { char* base; unsigned long stride; char pad8[4]; unsigned long count; char pad10[4]; unsigned short* table; };
struct TBL_Item { char pad0[8]; long value; };
struct TBL_Group { char pad0[4]; TBL_Item* items; unsigned long count; };
struct TBL_tt_ShapeModel { unsigned short type; unsigned short pad2; TBL_Group* groups; unsigned short groupCount; unsigned short flags; };
struct TBL_Obj { char pad0[0x18]; unsigned long flags; };
struct TBL_Reg { void* fn; unsigned long key; unsigned long extra; };

class TBO {
public:
    long Load(OBJ* obj, unsigned long ul, void** pp);
    void AfterLoadingShape(TBL_tt_ShapeModel* m);
    char pad0[0x20];
    TBL_Map* map;
    TBL_tt_ShapeModel* shape;
};

struct AFX_IFVEntry { char pad0[0x18]; void* data; };
struct AFX_IFVTable { char pad0[0x14]; AFX_IFVEntry* entries; unsigned long count; };

class AFX {
public:
    AFX();
    void IFVSeti(long id, long v);
    long IFVGeti(long id);
    static MDF* spo_GetNewAFXInstance(OBJ* obj, MDF* mdf);
    void* vptr_;
    char pad4[6];
    unsigned short size_a;
    char pad_c[0xc];
    void* owner18;
    char pad_1c[4];
    AFX_IFVTable* ifv20;
    unsigned short flag24;
    unsigned char flag26;
};

extern "C" void fn_800312A4(unsigned long, void**, void (*)(void), OBJ*, long);
extern "C" void fn_80099A0C(void);
extern "C" void fn_800B38E8(TBL_Map*, long);
extern "C" void fn_800B3878(TBL_Map*, long);
extern "C" long fn_80137B4C(char*, char*, unsigned long*, long, long);
extern "C" unsigned long fn_80076DE4(char*, char*, unsigned long, unsigned short);
extern "C" long fn_8007E2C0();
extern "C" void fn_80025B18(void*, TBL_Reg*);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_80099458(TBO*, unsigned short, long, long);
extern "C" long fn_80099518(TBO*, long);
extern "C" void fn_80099558(TBO*, long);
extern "C" void fn_800996E4(TBO*, long);
extern "C" void fn_80120F20(void*);
extern "C" unsigned long fn_802CC540(long);
extern "C" void* fn_800400DC(void*, long, void*);
extern "C" void* __ct__3AFXFv(void*);
extern "C" void* fn_8009A038(void*);
extern "C" void* fn_8009A114(void*);
extern "C" void* fn_8009A2FC(void*);
extern "C" void* fn_80099ECC(void*);
extern "C" void* fn_8009A1EC(void*);

extern char* lbl_8054DD84;
extern char* lbl_8054DD80;
extern char* lbl_8054DDF0;
extern char lbl_804B2904[0x28];
extern char lbl_804A807C[0x480];
extern char lbl_8044A838[];
extern float lbl_8054F060;

// Resolve the handle at the top of the stack (lbl_8054DDF0+0x380c), then pop it into obj_ and advance the head
// to +0x3810. Bit 0 set = unresolved handle; bit 16 selects the base table.
#define TBL_RESOLVE_TOP(obj_)                                                                          {                                                                                                        unsigned long x_ = *(unsigned long*)(lbl_8054DDF0 + 0x2380c);                                      if (x_ & 1) {                                                                                            if (x_ & 0x10000) {                                                                                      char* u_ = lbl_8054DD84;                                                                             *(unsigned long*)(lbl_8054DDF0 + 0x2380c) =                                                              fn_80076DE4(u_, *(char**)(u_ + 0xc) + 0x18, (x_ & 0xffff0000) >> 17,                                             (unsigned short)((x_ & 0xffff) >> 1));                                           } else {                                                                                                 char* b_ = *(char**)(lbl_8054DDF0 + 0x23804) + 0x2c;                                                 *(unsigned long*)(lbl_8054DDF0 + 0x2380c) =                                                              fn_80076DE4(lbl_8054DD84, b_, (x_ & 0xffff0000) >> 17,                                                           (unsigned short)((x_ & 0xffff) >> 1));                                           }                                                                                                }                                                                                                    obj_ = *(TBO**)(lbl_8054DDF0 + 0x2380c);                                                             *(unsigned long*)(lbl_8054DDF0 + 0x2380c) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);           }

// ---- TBO::Load (80099B5C)
long TBO::Load(OBJ* obj, unsigned long ul, void** pp) {
    fn_800312A4(ul, pp, fn_80099A0C, obj, 0);
    return 1;
}

// ---- TBO::AfterLoadingShape (80099B9C)
// NONMATCHING: 93% loop shape of the two search/update loops (counter loop vs compare-and-branch)
void TBO::AfterLoadingShape(TBL_tt_ShapeModel* m) {
    if (m == 0) return;
    if (m->flags & 1) return;
    m->flags = m->flags | 1;
    for (unsigned long i = 0; i < m->groupCount; i++) {
        TBL_Group* g = (TBL_Group*)((char*)m->groups + i * 12);
        for (unsigned long j = 0; j < g->count; j++) {
            TBL_Item* it = (TBL_Item*)((char*)g->items + j * 12);
            if (m->type <= 1) {
                long v = it->value;
                it->value = -1;
                if (v) {
                    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (unsigned long*)&v, 0, 0);
                    unsigned long k;
                    for (k = 0; k < this->map->count; k++) {
                        if (*(unsigned long*)(this->map->base + k * this->map->stride) == (unsigned long)v) break;
                    }
                    if (k < this->map->count) it->value = this->map->table[k];
                }
            } else if (m->type == 2) {
                if ((unsigned long)it->value + 0x10000 != 0xffff) it->value = this->map->table[it->value];
            }
        }
    }
}

// ---- fn_80099CF8
extern "C" void fn_80099CF8(TBO* self) {
    if (self->map) {
        for (unsigned long i = 0; i < self->map->count; i++) {
            unsigned long e = *(unsigned long*)(self->map->base + i * self->map->stride);
            if (e) ((TBL_Obj*)e)->flags |= 0x04000000;
        }
        fn_800B38E8(self->map, 0);
        self->AfterLoadingShape(self->shape);
    }
}

// ---- fn_80099D84
extern "C" void fn_80099D84(TBO* self) {
    if (self->map) fn_800B3878(self->map, 0);
}

// ---- fn_80099D9C: registers five callbacks keyed by the flags word of m
// NONMATCHING: 97% register allocation of the five TBL_Reg temporaries
extern "C" void fn_80099D9C(TBL_tt_ShapeModel* m) {
    TBL_Reg r;
    memset(&r, 0, 12); r.fn = (void*)fn_8009A038; r.key = m->flags + 0x10000; fn_80025B18(lbl_804B2904, &r);
    memset(&r, 0, 12); r.fn = (void*)fn_8009A114; r.key = m->flags + 0x20000; fn_80025B18(lbl_804B2904, &r);
    memset(&r, 0, 12); r.fn = (void*)fn_8009A2FC; r.key = m->flags + 0x30000; fn_80025B18(lbl_804B2904, &r);
    memset(&r, 0, 12); r.fn = (void*)fn_80099ECC; r.key = m->flags + 0x40000; fn_80025B18(lbl_804B2904, &r);
    memset(&r, 0, 12); r.fn = (void*)fn_8009A1EC; r.key = m->flags + 0x50000; fn_80025B18(lbl_804B2904, &r);
}

// fn_80099ECC (8009 9ECC, 364 bytes): not written. It pops a record from the pointer stack (lbl_8054DE1C/DE20/DE24) and calls fn_800992B8; not decoded.
// ---- fn_8009A038: resolve top, then fn_80099558(obj, pop + 1); returns self + 4
// NONMATCHING: 87% handle-resolve block scheduling (resolve path and pop)
extern "C" void* fn_8009A038(void* self) {
    TBO* obj;
    TBL_RESOLVE_TOP(obj);
    fn_80099558(obj, fn_8007E2C0() + 1);
    return (char*)self + 4;
}

// ---- fn_8009A114: resolve top, then fn_800996E4(obj, pop); returns self + 4
// NONMATCHING: 87% handle-resolve block scheduling (resolve path and pop)
extern "C" void* fn_8009A114(void* self) {
    TBO* obj;
    TBL_RESOLVE_TOP(obj);
    fn_800996E4(obj, fn_8007E2C0());
    return (char*)self + 4;
}

// ---- fn_8009A1EC: three pops; idx = fn_80099518(obj, b); if (idx != -1) fn_80099458(obj, (u16)c, idx, a)
// NONMATCHING: 85% handle-resolve block scheduling and pop register allocation
extern "C" void* fn_8009A1EC(void* self) {
    TBO* obj;
    TBL_RESOLVE_TOP(obj);
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    long c = fn_8007E2C0();
    long idx = fn_80099518(obj, b);
    if (idx != -1) fn_80099458(obj, (unsigned short)c, idx, a);
    return (char*)self + 4;
}

// ---- TBL_SetShapeOneBone_C (8009A2F4): tail call with the second argument truncated to 16 bits
void TBL_SetShapeOneBone_C(TBO* t, long a, long b, long c) {
    fn_80099458(t, (unsigned short)a, b, c);
}

// ---- fn_8009A2FC: three pops; fn_80099458(obj, (u16)c, b, a); returns self + 4
// NONMATCHING: 83% handle-resolve block scheduling; one extra instruction in the pop sequence
extern "C" void* fn_8009A2FC(void* self) {
    TBO* obj;
    TBL_RESOLVE_TOP(obj);
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    long c = fn_8007E2C0();
    fn_80099458(obj, (unsigned short)c, b, a);
    return (char*)self + 4;
}

// ---- fn_8009A3EC: default float getter (0.0f)
extern "C" float fn_8009A3EC(void) {
    return lbl_8054F060;
}

// ---- fn_8009A3F4: default void slot
extern "C" void fn_8009A3F4(void) {
}

// ---- fn_8009A3F8: default long slot (0)
extern "C" long fn_8009A3F8(void) {
    return 0;
}

// ---- AFX::IFVSeti (8009A400)
// NONMATCHING: 99% branch layout of the value test
void AFX::IFVSeti(long id, long v) {
    if (id != 0) return;
    if (v != 0) flag24 = 1;
    else flag24 = 0;
}

// ---- AFX::IFVGeti (8009A428)
long AFX::IFVGeti(long id) {
    if (id == 0) return flag24 != 0;
    return -1;
}

// ---- fn_8009A448: IFVSetf - store a float into the data slot of entry i
extern "C" void fn_8009A448(AFX* self, long i, float v) {
    AFX_IFVTable* t = self->ifv20;
    if (!t) return;
    AFX_IFVEntry* e = (AFX_IFVEntry*)t->entries;
    if (!e) return;
    if ((unsigned long)i >= t->count) return;
    void* d = ((AFX_IFVEntry*)((char*)e + i * 0x1c))->data;
    if (!d) return;
    if (d == (void*)-1) return;
    *(float*)d = v;
}

// ---- fn_8009A494: IFVGetf - load a float from the data slot of entry i (0.0f when absent)
// NONMATCHING: 95% the target leaves f1 untouched on its early returns (beqlr); 0.0f is returned here
extern "C" float fn_8009A494(AFX* self, long i) {
    AFX_IFVTable* t = self->ifv20;
    if (!t) return lbl_8054F060;
    AFX_IFVEntry* e = (AFX_IFVEntry*)t->entries;
    if (!e) return lbl_8054F060;
    if ((unsigned long)i >= t->count) return lbl_8054F060;
    void* d = ((AFX_IFVEntry*)((char*)e + i * 0x1c))->data;
    if (!d || d == (void*)-1) return lbl_8054F060;
    return *(float*)d;
}

// ---- fn_8009A500: IFVSetv - copy a vector into the data slot of entry i
extern "C" void fn_8009A500(AFX* self, long i, MTH_tt_Vector3* v) {
    AFX_IFVTable* t = self->ifv20;
    if (!t) return;
    AFX_IFVEntry* e = (AFX_IFVEntry*)t->entries;
    if (!e) return;
    if ((unsigned long)i >= t->count) return;
    void* d = ((AFX_IFVEntry*)((char*)e + i * 0x1c))->data;
    if (!d) return;
    if (d == (void*)-1) return;
    MTH_M_VecCopy((MTH_tt_Vector3*)d, v);
}

// ---- fn_8009A558: IFVGetv - pointer to the data slot of entry i (0 when absent)
extern "C" void* fn_8009A558(AFX* self, long i) {
    AFX_IFVTable* t = self->ifv20;
    if (!t) return 0;
    AFX_IFVEntry* e = (AFX_IFVEntry*)t->entries;
    if (!e) return 0;
    if ((unsigned long)i >= t->count) return 0;
    void* d = ((AFX_IFVEntry*)((char*)e + i * 0x1c))->data;
    if (d && d != (void*)-1) return d;
    return 0;
}

// ---- AFX::spo_GetNewAFXInstance (8009A610): reuse mdf, or allocate a new AFX from the table at lbl_804A807C
// NONMATCHING: 91% branch layout of the mdf==0 allocation path and table address scheduling
MDF* AFX::spo_GetNewAFXInstance(OBJ* obj, MDF* mdf) {
    AFX* a = (AFX*)mdf;
    if (mdf == 0) {
        unsigned long idx = fn_802CC540(0);
        unsigned long e;
        if (idx) {
            e = *(unsigned long*)(idx + (*(unsigned long*)(lbl_804A807C + 0x388) << 2));
        } else {
            e = 0;
        }
        void* p = *(void**)(lbl_804A807C + e * 0x2c + 0x3c);
        a = (AFX*)fn_800400DC(lbl_804A807C, 0x28, p);
        if (a) a = (AFX*)__ct__3AFXFv(a);
    }
    a->owner18 = obj;
    return (MDF*)a;
}

// ---- AFX::AFX (8009A5BC). Defined after its caller so the factory calls it out of line.
AFX::AFX() {
    fn_80120F20(this);
    this->vptr_ = (void*)lbl_8044A838;
    this->size_a = 0x1d;
    this->flag24 = 0;
    this->flag26 = 0xff;
}
