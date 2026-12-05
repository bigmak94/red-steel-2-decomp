// Script API: MAT material sub-sets and grid cells, 0x80182C58-0x80183458 (packet D0404).
// Natives pop their arguments right to left (the first pop is the last argument) and push one result.
#include "LyN/lyn.h"

struct Universe_ { char pad[0x0c]; void* x0c; };
extern Universe_* lbl_8054DD84;                                  // universe
extern void* lbl_8054DDF0;                                       // engine state; the anim slot pair is at +0x2380C
extern long lbl_8054DE20;                                        // pointer-stack byte pointer (12 bytes per entry)
extern long lbl_8054DE24;                                        // pointer-stack count
extern void** lbl_8054DE1C;                                      // pointer-stack base

extern "C" long fn_8007E2C0();                                   // pop long
extern "C" void fn_8007E434(long v);                             // push long
extern "C" void* fn_80076DE4(Universe_* u, void* pool, unsigned long type, unsigned short index);
extern "C" long fn_80251254(void* self, void* g);
extern "C" void* fn_8010922C(void* obj, unsigned short id);      // set lookup (MAT_Set_*)

struct MDF { void* po_GetGeometric(long i); };
unsigned long LOA_h_AddressSearchKey(const void* ptr, unsigned long* out);

// Grid of 12-byte cells: dimensions at +0x10 / +0x11 / +0x12, cell array at +0x2c.
struct MAT_Grid_ { char pad0[0x10]; unsigned char n0; unsigned char n1; unsigned char n2; char pad1[0x19]; MTH_tt_Vector3* cells; };

// Item of a set. Virtual slots are at 8 + 4*index; only 22..25 are typed. Flags word at +4.
class MAT_Node {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual long v22(long mode);
    virtual void v23(long mode, long value);
    virtual long v24(long mode);
    virtual void v25(long mode, unsigned char flag);
};
struct MAT_Flags_ { void* vt; unsigned long flags; };

// Set returned by fn_8010922C: count at +2, item array at +0xc, field at +0x24.
struct MAT_Set_ { char pad0[2]; unsigned short count; char pad1[8]; MAT_Node** items; char pad2[0x14]; long f24; };

// NONMATCHING: 75.8% the three range checks are early returns; the target keeps each one as a separate blr block, and the register choice for the cell address differs
extern "C" void fn_80182C58(void* self, MAT_Grid_* g, long a, long b, long c, MTH_tt_Vector3* src) {
    if (a < 0) return;
    if (a < g->n0) {
        if (b < 0) return;
        if (b < g->n1) {
            if (c < 0) return;
            if (c < g->n2) {
                MTH_tt_Vector3* dst = g->cells + (a * g->n1 + b) * g->n2 + c;
                MTH_M_VecCopy(dst, src);
            }
        }
    }
}

// NONMATCHING: 92.1% register choice for the state pointer and the universe load order in the slot-pop branch
extern "C" char* fn_80182CDC(char* pc) {
    unsigned long v = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);
    if (v & 1) {
        if (v & 0x10000) {
            Universe_* u = lbl_8054DD84;
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(u, (char*)u->x0c + 0x18, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        } else {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        }
    }
    MTH_tt_Vector3* src;
    void* o = *(void**)((char*)lbl_8054DDF0 + 0x2380c);
    *(void**)((char*)lbl_8054DDF0 + 0x2380c) = *(void**)((char*)lbl_8054DDF0 + 0x23810);
    lbl_8054DE20 = lbl_8054DE20 - 12;
    long cnt = lbl_8054DE24 - 1;
    lbl_8054DE24 = cnt;
    src = (MTH_tt_Vector3*)lbl_8054DE1C[cnt];
    long g, a, b, c;
    c = fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    g = fn_8007E2C0();
    unsigned long i;
    for (i = 0; i < 6; i++) {
        if (((MDF*)o)->po_GetGeometric(i)) {
            if (fn_80251254(((MDF*)o)->po_GetGeometric(i), (void*)g)) break;
        }
    }
    fn_80182C58(o, (MAT_Grid_*)g, a, b, c, src);
    return pc + 4;
}

extern "C" void fn_80182E44(void* obj, long id, long value) {
    MAT_Set_* s = (MAT_Set_*)fn_8010922C(obj, (unsigned short)id);
    if (s) s->items[0]->v23(1, value);
}

extern "C" char* fn_80182E9C(char* pc) {
    long id;
    long value;
    value = fn_8007E2C0();
    id = fn_8007E2C0();
    void* obj = (void*)fn_8007E2C0();
    fn_80182E44(obj, id, value);
    return pc + 4;
}

extern "C" long fn_80182EE8(void* obj, long id) {
    long r = 0;
    MAT_Set_* s = (MAT_Set_*)fn_8010922C(obj, (unsigned short)id);
    if (s) r = s->items[0]->v22(1);
    return r;
}

extern "C" char* fn_80182F44(char* pc) {
    long id = fn_8007E2C0();
    void* obj = (void*)fn_8007E2C0();
    fn_8007E434(fn_80182EE8(obj, id));
    return pc + 4;
}

extern "C" void fn_80182F88(void* obj, long id, unsigned long k) {
    MAT_Set_* s = (MAT_Set_*)fn_8010922C(obj, (unsigned short)id);
    if (s) {
        MAT_Flags_* f = (MAT_Flags_*)s->items[k];
        f->flags &= ~1UL;
    }
}

extern "C" char* fn_80182FD8(char* pc) {
    long id;
    unsigned long k;
    k = fn_8007E2C0();
    id = fn_8007E2C0();
    void* obj = (void*)fn_8007E2C0();
    fn_80182F88(obj, id, k);
    return pc + 4;
}

extern "C" void fn_80183024(void* obj, long id, unsigned long k) {
    MAT_Set_* s = (MAT_Set_*)fn_8010922C(obj, (unsigned short)id);
    if (s) {
        MAT_Flags_* f = (MAT_Flags_*)s->items[k];
        f->flags |= 1;
    }
}

extern "C" char* fn_80183074(char* pc) {
    long id;
    unsigned long k;
    k = fn_8007E2C0();
    id = fn_8007E2C0();
    void* obj = (void*)fn_8007E2C0();
    fn_80183024(obj, id, k);
    return pc + 4;
}

// Called inline by fn_801830C8 in the target, so it is defined before its caller.
struct MAT_Count_ { char pad0[2]; unsigned short count; };
unsigned short MAT_SubCountGet_C(K3D_material* m) { return ((MAT_Count_*)m)->count; }

extern "C" char* fn_801830C8(char* pc) {
    K3D_material* m = (K3D_material*)fn_8007E2C0();
    fn_8007E434(MAT_SubCountGet_C(m));
    return pc + 4;
}

extern "C" long fn_80183100(void* obj, long id) {
    MAT_Set_* s = (MAT_Set_*)fn_8010922C(obj, (unsigned short)id);
    if (s) return s->count;
    return 0;
}

extern "C" char* fn_80183138(char* pc) {
    long id = fn_8007E2C0();
    void* obj = (void*)fn_8007E2C0();
    fn_8007E434(fn_80183100(obj, id));
    return pc + 4;
}

extern "C" long fn_8018317C(void* obj, long id) {
    MAT_Set_* s = (MAT_Set_*)fn_8010922C(obj, (unsigned short)id);
    if (s) return s->f24;
    return 0;
}

extern "C" char* fn_801831B4(char* pc) {
    long id = fn_8007E2C0();
    void* obj = (void*)fn_8007E2C0();
    fn_8007E434(fn_8018317C(obj, id));
    return pc + 4;
}

unsigned long MAT_KeyGet_C(K3D_material* m);

extern "C" char* fn_80183230(char* pc) {
    K3D_material* m = (K3D_material*)fn_8007E2C0();
    fn_8007E434(MAT_KeyGet_C(m));
    return pc + 4;
}

// Called out of line by fn_80183230 in the target, so it is defined after its caller.
unsigned long MAT_KeyGet_C(K3D_material* m) {
    unsigned long r = 0;
    if (m) r = LOA_h_AddressSearchKey(m, 0);
    return r;
}

// NONMATCHING: 91.8% the target computes ~clr into r0 before the item loads (nor, then and); this gives andc, and the item offset register differs
extern "C" void fn_80183268(void* obj, long id, unsigned long k, unsigned long set, unsigned long clr) {
    MAT_Set_* s = (MAT_Set_*)fn_8010922C(obj, (unsigned short)id);
    if (s) {
        unsigned long nclr = ~clr;
        ((MAT_Flags_*)s->items[k])->flags |= set;
        ((MAT_Flags_*)s->items[k])->flags &= nclr;
    }
}

extern "C" char* fn_801832D8(char* pc) {
    long id;
    unsigned long k;
    unsigned long set;
    unsigned long clr;
    clr = fn_8007E2C0();
    set = fn_8007E2C0();
    k = fn_8007E2C0();
    id = fn_8007E2C0();
    void* obj = (void*)fn_8007E2C0();
    fn_80183268(obj, id, k, set, clr);
    return pc + 4;
}

extern "C" void fn_8018333C(void* obj, long id, unsigned long k, long flag) {
    MAT_Set_* s = (MAT_Set_*)fn_8010922C(obj, (unsigned short)id);
    if (s) s->items[k]->v25(2, (unsigned char)flag);
}

extern "C" char* fn_8018339C(char* pc) {
    long id;
    unsigned long k;
    long flag;
    flag = fn_8007E2C0();
    k = fn_8007E2C0();
    id = fn_8007E2C0();
    void* obj = (void*)fn_8007E2C0();
    fn_8018333C(obj, id, k, flag);
    return pc + 4;
}

extern "C" long fn_801833F4(void* obj, long id, unsigned long k) {
    long r = 0xff;
    MAT_Set_* s = (MAT_Set_*)fn_8010922C(obj, (unsigned short)id);
    if (s) r = (unsigned char)s->items[k]->v24(2);
    return r;
}
