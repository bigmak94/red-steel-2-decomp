// Script API: MAT material-animation natives and MATANIM helpers, 0x80183458-0x80183BC8 (packet D0380).
// Natives pop their arguments right to left (the first pop is the last argument) and push one result.
// Functions that the target calls out of line are defined after their callers (see the comments).
#include "LyN/lyn.h"

struct MTH_tt_Box;
struct Universe_ { char pad[0x0c]; void* x0c; };
extern Universe_* lbl_8054DD84;                                  // universe
extern void* lbl_8054DDF0;                                       // engine state; the anim slot pair is at +0x2380C
extern char lbl_804A807C[0x480];                                 // engine heap

extern "C" long fn_8007E2C0();                                   // pop long
extern "C" float fn_8007F238();                                  // pop float
extern "C" void fn_8007E434(long v);                             // push long
extern "C" void fn_8007F298(float v);                            // push float

extern "C" long fn_801833F4(long a, long b, long c);
extern "C" void* fn_800404E8(void* heap, void* ptr, unsigned long size);
extern "C" void fn_8022F37C(void* p);
extern "C" unsigned long fn_8022F514(void* p);
extern "C" void* fn_80267530(void* self, unsigned long key);
extern "C" long LOA_pt_KeySearchRealAddress__FUlUl(unsigned long key, unsigned long idx);
extern "C" void* fn_80076DE4(Universe_* u, void* pool, unsigned long index, unsigned long gen);

struct VIS;
struct TBO { void* b_GetAABox(MTH_tt_Box* box, unsigned long flags); };

// Virtual slots are at 8 + 4*index. Only the ones used by this file are typed.
class MAT_Node {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void* sub);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(void* other, long zero);
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual long v24(long mode);
    virtual void v25(long mode, unsigned char flag);
};

class K3D_material_atomic {
public:
    static K3D_material_atomic* spo_Copy(K3D_material_atomic* src);
    long i32_GetVarInt(unsigned long a, unsigned long b);
};

// A list object: count at +2, item array at +0xc.
struct MAT_Set_ { char pad0[2]; unsigned short count; char pad1[8]; MAT_Node** items; };
// A holder with its own item array at +0xc and a second list at +0x10.
struct MAT_Holder_ { char pad0[0xc]; MAT_Node** items; MAT_Set_* other; };
// Table of material templates: item array at +4.
struct MAT_Tab_ { char pad0[4]; K3D_material_atomic** items; };
// Template entry: cached instance copy at +0x10.
struct MAT_Ent_ { char pad0[0x10]; void* cur; };
// Instance copy: source at +0x10, owning sub-object at +0x14.
struct MAT_Inst_ { char pad0[0x10]; void* src; void* owner; };
// Group of material templates: item array at +4.
struct MAT_Grp_ { char pad0[4]; K3D_material_atomic** items; };
// Pair slot of the instance array: copy and animation index, 8 bytes each.
struct MAT_Slot_ { void* item; long idx; };
// Sub-object of VIS at +0x20.
struct MAT_Sub_ {
    char pad0[0x10];
    unsigned long flags;
    char pad1[0xa4];
    MAT_Node* obj_b8;
    char pad2[4];
    MAT_Grp_* grp;
    char pad3[0xb4];
    MAT_Slot_* arr;
    unsigned long cnt;
};

extern "C" MAT_Set_* fn_8010922C(void* obj, unsigned short id);
extern "C" void fn_801834A8(void* obj, long id, unsigned long k, long flag);
extern "C" char* fn_80183614(char* pc);
extern "C" char* fn_80183698(char* pc);
extern "C" void fn_80183A6C(MAT_Holder_* self);
extern "C" void fn_80183B14(MAT_Set_* self);

extern "C" char* fn_80183458(char* pc) {
    long c, b, a;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    fn_8007E434(fn_801833F4(c, b, a));
    return pc + 4;
}

extern "C" long fn_80183560(void* obj, long id, unsigned long k);

extern "C" char* fn_80183508(char* pc) {
    long d, c, b, a;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    d = fn_8007E2C0();
    fn_801834A8((void*)d, c, b, a);
    return pc + 4;
}

// Defined after its caller fn_80183508: the target calls it out of line (bl), it is not inlined.
extern "C" void fn_801834A8(void* obj, long id, unsigned long k, long flag) {
    MAT_Set_* s = fn_8010922C(obj, (unsigned short)id);
    if (s) s->items[k]->v25(3, (unsigned char)flag);
}

extern "C" char* fn_801835C4(char* pc) {
    long c, b, a;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    fn_8007E434(fn_80183560((void*)c, b, a));
    return pc + 4;
}

// Defined after its caller fn_801835C4: the target calls it out of line (bl).
extern "C" long fn_80183560(void* obj, long id, unsigned long k) {
    unsigned char r = 0xff;
    MAT_Set_* s = fn_8010922C(obj, (unsigned short)id);
    if (s) r = (unsigned char)s->items[k]->v24(3);
    return r;
}

// Tail-call alias of fn_80183614. Defined before its callee so the target's "b" is kept.
extern "C" char* fn_80183654(char* pc) { return fn_80183614(pc); }

extern "C" char* fn_80183614(char* pc) {
    fn_8007F238();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_80183658(char* pc) {
    fn_8007F238();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

// Tail-call alias of fn_80183698. Defined before its callee so the target's "b" is kept.
extern "C" char* fn_801836DC(char* pc) { return fn_80183698(pc); }

extern "C" char* fn_80183698(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007F298(0.0f);
    return pc + 4;
}

extern "C" char* fn_801836E0(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007F298(0.0f);
    return pc + 4;
}

// Four float pops and four long pops: the last long is the object, the box and flags are not set by the script.
extern "C" char* fn_80183724(char* pc) {
    MTH_tt_Box* box;                                     // not set by the script: the target passes what r4/r5 hold
    unsigned long flags;
    fn_8007F238();
    fn_8007F238();
    fn_8007F238();
    fn_8007F238();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    TBO* t = (TBO*)fn_8007E2C0();
    t->b_GetAABox(box, flags);
    return pc + 4;
}

extern "C" char* fn_80183774(char* pc) {
    MTH_tt_Box* box;                                     // not set by the script (see fn_80183724)
    unsigned long flags;
    fn_8007F238();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    TBO* t = (TBO*)fn_8007E2C0();
    t->b_GetAABox(box, flags);
    return pc + 4;
}

extern "C" char* fn_801837B8(char* pc) {
    MTH_tt_Box* box;                                     // not set by the script (see fn_80183724)
    unsigned long flags;
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    TBO* t = (TBO*)fn_8007E2C0();
    t->b_GetAABox(box, flags);
    return pc + 4;
}

// Defined after its caller fn_80183860: the target calls it out of line (bl).
K3D_material_atomic* MATANIM_CreateGlobalAnim_C(long key, long idx);

extern "C" char* fn_80183860(char* pc) {
    long idx = fn_8007E2C0();
    long key = fn_8007E2C0();
    fn_8007E434((long)MATANIM_CreateGlobalAnim_C(key, idx));
    return pc + 4;
}

K3D_material_atomic* MATANIM_CreateGlobalAnim_C(long key, long idx) {
    MAT_Tab_* t = (MAT_Tab_*)LOA_pt_KeySearchRealAddress__FUlUl(key, 0);
    MAT_Ent_* e = (MAT_Ent_*)t->items[idx];
    if (e->cur) {
        fn_8022F37C(e->cur);
        e->cur = 0;
    }
    e->cur = K3D_material_atomic::spo_Copy((K3D_material_atomic*)e);
    return (K3D_material_atomic*)e;
}

// Defined after its caller fn_80183990: the target calls it out of line (bl).
K3D_material_atomic* MATANIM_CreateInstanceAnim_C(VIS* vis, long idx);

// NONMATCHING: 91% register allocation (pc/idx and the lbl_8054DDF0 base); calls, slots and flags match
extern "C" char* fn_80183990(char* pc) {
    long idx = fn_8007E2C0();
    unsigned long v = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);
    if (v & 1) {
        if (v & 0x10000) {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, (char*)lbl_8054DD84->x0c + 0x18, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        } else {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x20000 + 0x3804) + 0x2c, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        }
    }
    VIS* cur = (VIS*)*(void**)((char*)lbl_8054DDF0 + 0x2380c);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    fn_8007E434((long)MATANIM_CreateInstanceAnim_C(cur, idx));
    return pc + 4;
}

K3D_material_atomic* MATANIM_CreateInstanceAnim_C(VIS* vis, long idx) {
    MAT_Sub_* sub = (MAT_Sub_*)((char*)vis + 0x20);
    if (sub->obj_b8) sub->obj_b8->v3(sub);
    K3D_material_atomic* copy;
    MAT_Grp_* g = sub->grp;
    void* existing = fn_80267530(sub, idx);
    if (existing) return (K3D_material_atomic*)existing;
    copy = K3D_material_atomic::spo_Copy(g->items[idx]);
    fn_8022F514(copy);
    MAT_Inst_* ins = (MAT_Inst_*)copy;
    ins->src = g->items[idx];
    ins->owner = sub;
    sub->arr = (MAT_Slot_*)fn_800404E8(lbl_804A807C, sub->arr, (sub->cnt + 1) << 3);
    sub->arr[sub->cnt].item = copy;
    sub->arr[sub->cnt].idx = idx;
    sub->cnt = sub->cnt + 1;
    sub->flags |= 0x80000000;
    return copy;
}

// Defined after its caller fn_80183AE0: the target calls it out of line (bl).
extern "C" char* fn_80183AE0(char* pc) {
    fn_80183A6C((MAT_Holder_*)fn_8007E2C0());
    return pc + 4;
}

extern "C" void fn_80183A6C(MAT_Holder_* self) {
    MAT_Set_* other = self->other;
    for (unsigned short i = 0; i < other->count; i++) self->items[i]->v13(other->items[i], 0);
}

// Defined after its caller fn_80183B80: the target calls it out of line (bl).
extern "C" char* fn_80183B80(char* pc) {
    fn_80183B14((MAT_Set_*)fn_8007E2C0());
    return pc + 4;
}

extern "C" void fn_80183B14(MAT_Set_* self) {
    if (self) {
        for (unsigned short i = 0; i < self->count; i++) self->items[i]->v10();
    }
}

long MATANIM_GetInt_C(long mat, long a, long b) {
    if (mat != 0) return ((K3D_material_atomic*)mat)->i32_GetVarInt(a, b);
    return -1;
}
