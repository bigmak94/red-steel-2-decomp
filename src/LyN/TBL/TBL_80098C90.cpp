// TBO (table object) natives of the LyN engine: sound-variable lookup, TBO construction/destruction, shape
// model and render-tree helpers, the TBL handle stack and the LOA load callbacks. Address 0x80098C90-0x80099B5C.
#include "LyN/lyn.h"

struct MTH_tt_Box;
struct TBO { static MTH_tt_Box* b_GetAABox(MTH_tt_Box*, unsigned long); };

// Local layouts (real offsets, 32-bit pointers).
struct TBL_Map2 { char* base; unsigned long stride; char p8[4]; unsigned long count; char p10[4]; unsigned short* table; unsigned long tableCount; };
struct TBL_ItemM { unsigned short id; unsigned short p2; unsigned long mode; unsigned long key; };
struct TBL_GroupM { unsigned short kind; unsigned short p2; TBL_ItemM* items; unsigned long count; };
struct TBL_ShapeM { unsigned short type; unsigned short p2; TBL_GroupM* groups; unsigned short groupCount; unsigned short flags; };
struct TBL_Tree { char p0[0x24]; char* arr; unsigned long stride; unsigned long p2c; unsigned long count; char p34[0x18]; unsigned short count4c; unsigned short p4e; void** objs; unsigned long* tab; };
struct TBL_Node { void** vptr; char p4[6]; unsigned short kind; char pc[0xc]; void* parent; char p1c[4]; TBL_Map2* map; TBL_ShapeM* shape; unsigned long f28; unsigned long f2c; TBL_Tree* tree; };
struct TBL_ObjF { char p0[0x14]; unsigned long flags; };
struct TBL_PState { char p0[0x20]; long count; long top; };
struct TBL_LoaRef { unsigned long w0; unsigned long w4; void* p8; };

#define TBL_SND_MGR (*(void**)(lbl_8054E004 + 0x9cc))

extern void* lbl_8054DD84;
extern char* lbl_8054DD80;
extern void* lbl_8054DDF0;
extern char* lbl_8054E004;
extern void** lbl_8054DE1C;
extern long lbl_8054DE20;
extern long lbl_8054DE24;
extern char lbl_804A807C[0x480];
extern char lbl_8044A740[];

extern "C" long fn_8007E2C0(void);
extern "C" void fn_8007E434(long);
extern "C" void SetValue__27SLib_sound_variable_managerFPvUlUl(void* self, void* p, unsigned long a, unsigned long b);
extern "C" unsigned long u_GetValueKey__27SLib_sound_variable_managerFPCvUl(void* self, const void* p, unsigned long k);
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);   // ViD::po_ModifierGetByType
extern "C" void* fn_80097208(void* root, unsigned long i);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_801210A4(void* self);
extern "C" void fn_8012107C(void* self, unsigned long a, void* n, unsigned long b);
extern "C" void fn_801217E8(void* self, unsigned long a);
extern "C" void* fn_801216E8(void* self, void* cur, unsigned long size);
extern "C" void fn_800B32DC(void* map);
extern "C" void fn_800B349C(void);
extern "C" void fn_800312A4(unsigned long ul, void** pp, void (*cb)(void), void* obj, long extra);
extern "C" long fn_80031E0C(void* shape);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* owner);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned short fn_8002CC1C(void* cur, long kind, long flags);
extern "C" unsigned long fn_8002CCDC(void* cur, long kind, long flags, long pad);
extern "C" void fn_8002D720(void* a, void* cur, unsigned long size, unsigned long kind, unsigned long flags);
extern "C" void* fn_8003101C(char* loader, unsigned long handle, unsigned long* info, long a, long b, long c);
extern "C" void* memset(void* p, int v, unsigned long n);
extern "C" void memset_generic(void* p, long v, unsigned long n);
extern "C" void* fn_800852EC(void* tree, unsigned short id);
extern "C" void DelMergeModifiers__3OBJFv(void* o);
extern "C" void RestoreApplyRenderModifiers__3OBJFUl(void* o, unsigned long);
extern "C" void ResetRenderModifiers__3OBJFUl(void* o, unsigned long);
extern "C" void ResetApplyRenderModifiers__3OBJFUl(void* o, unsigned long);
extern "C" void MergeModifiers__3OBJFP3OBJUl(void* o, void* a, unsigned long);
extern "C" void ResetApplyRenderSameTypeModifiers__3OBJFP3OBJUl(void* o, void* a, unsigned long);
extern "C" void UpdateInheritRenderFlag__3OBJFv(void* o);
extern "C" void UpdateInheritApplyFlag__3OBJFv(void* o);
extern "C" void CleanIfOld__3OBJFUl(void* o, unsigned long);
extern "C" void fn_800F9F58(void* tree);
extern "C" void fn_800FA050(void* tree, unsigned long);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void fn_80099558(TBO* self, long a);

// ---- 80098C90
extern "C" void* fn_80098C90(TBO* self) {
    long pop1, pop2;
    pop1 = fn_8007E2C0();
    pop2 = fn_8007E2C0();
    unsigned long n;
    MTH_tt_Box* box = TBO::b_GetAABox((MTH_tt_Box*)pop2, n);
    SetValue__27SLib_sound_variable_managerFPvUlUl(TBL_SND_MGR, box, pop2, pop1);
    return (char*)self + 4;
}

// ---- b_GetAABox__3TBOFP10MTH_tt_BoxUl
MTH_tt_Box* TBO::b_GetAABox(MTH_tt_Box* unused, unsigned long unused2) {
    long bytes = lbl_8054DE20 - 4;
    lbl_8054DE20 = bytes;
    long cnt = lbl_8054DE24 - 1;
    lbl_8054DE24 = cnt;
    unsigned long x = *(unsigned long*)lbl_8054DE1C[cnt];
    if (x & 1) {
        if (x & 0x10000) {
            x = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (x & 0xffff0000) >> 17,
                            (unsigned short)((x & 0xffff) >> 1));
        } else {
            x = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (x & 0xffff0000) >> 17,
                            (unsigned short)((x & 0xffff) >> 1));
        }
    }
    return (MTH_tt_Box*)x;
}

// ---- 80098DA4
extern "C" void* fn_80098DA4(TBO* self) {
    long pop1 = fn_8007E2C0();
    unsigned long n;
    MTH_tt_Box* box = TBO::b_GetAABox((MTH_tt_Box*)pop1, n);
    fn_8007E434((long)u_GetValueKey__27SLib_sound_variable_managerFPCvUl(TBL_SND_MGR, box, pop1));
    return (char*)self + 4;
}

// Virtual interfaces as dummy classes: the calls reload the vptr each time, as the target does.
struct TBL_VIf { virtual void vf0(); virtual unsigned long vcount(); virtual void* vget(unsigned long j); virtual void vf3(); virtual void vrelease(); };
struct TBL_VClone { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void* vclone(unsigned long a, unsigned long c); };
struct TBL_VDtor { virtual void vdel(long del); };
struct TBL_VEl { virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vrelease(); };

// ---- 80098DF4
extern "C" void fn_80098DF4(void* self) {
    for (unsigned long i = 0; i < 3; i++) {
        TBL_VIf* it = (TBL_VIf*)fn_80097208(lbl_8054E004, i);
        for (unsigned long j = 0; j < it->vcount(); j++) {
            TBL_VEl* el = (TBL_VEl*)it->vget(j);
            if ((*(unsigned long*)((char*)el + 8) & 0x04000000) == 0) {
                el->vrelease();
            }
        }
    }
}

// ---- 80098E98
extern "C" void* fn_80098E98(TBO* self) {
    fn_80098DF4(self);
    return (char*)self + 4;
}

// ---- 80098EC8 / 80098F24 are defined at the end of the file (after their callers, so the callers do not inline them)
extern "C" void* fn_80098EC8(void* self);
extern "C" void* fn_80098F24(void* parent, void* obj);

// ---- 80098F94
extern "C" void* fn_80098F94(void* self, void* parent, void* obj) {
    return fn_80098F24(parent, obj);
}

// ---- 80098FA0 (free a shape model)
extern "C" void fn_80098FA0(TBL_ShapeM* shape) {
    if (shape != 0 && fn_80031E0C(shape) != 0) {
        if (shape->groupCount != 0) {
            for (unsigned short i = 0; i < shape->groupCount; i++) {
                TBL_GroupM* g = &shape->groups[i];
                if (g->items != 0) {
                    fn_800403C4(lbl_804A807C, g->items);
                }
            }
            fn_800403C4(lbl_804A807C, shape->groups);
        }
        fn_800403C4(lbl_804A807C, shape);
    }
}

// ---- 8009904C (TBO destructor body: flag = delete)
extern "C" void fn_8009904C(TBO* self, void* a, long del) {
    TBL_Node* n = (TBL_Node*)self;
    if (del == 0) {
        fn_80120F5C(self, (unsigned long)a, (unsigned long)del);
        if (n->map != 0) {
            fn_800B32DC(n->map);
        }
        fn_80098FA0(n->shape);
        if (a != 0 && self != 0) {
            ((TBL_VDtor*)self)->vdel(1);
        }
    }
}

// ---- 800990C4
extern "C" void* fn_800990C4(void* p, short n) {
    if (p != 0 && n > 0) {
        fn_800403C4(lbl_804A807C, p);
    }
    return p;
}

// ---- 80099114 (clone a TBO through virtual slot 0x6c, then fn_8012107C)
extern "C" void* fn_80099114(TBO* self, unsigned long a, unsigned long b, unsigned long c) {
    TBL_Node* src = (TBL_Node*)self;
    void* n = ((TBL_VClone*)self)->vclone(a, c);
    TBL_Node* dst = (TBL_Node*)n;
    dst->map = src->map;
    LOA_AddRefToAddress__FPvl(src->map, 1);
    dst->shape = src->shape;
    LOA_AddRefToAddress__FPvl(src->shape, 1);
    dst->f28 = src->f28;
    dst->f2c = src->f2c;
    fn_8012107C(self, a, n, b);
    return n;
}

// ---- 800991AC
extern "C" void fn_800991AC(TBO* self) {
    TBL_Node* n = (TBL_Node*)self;
    fn_801210A4(self);
    n->tree = (TBL_Tree*)fn_80076DE4(lbl_8054DD84, (char*)n->parent + 0x2c, 6, n->f2c);
    if (n->tree != 0) {
        void* o;
        unsigned short i = 0;
        for (; i < n->tree->count4c; i++) {
            o = n->tree->objs[i];
            if (o != 0) {
                DelMergeModifiers__3OBJFv(o);
                RestoreApplyRenderModifiers__3OBJFUl(o, 0);
            }
        }
        TBL_PState* st = (TBL_PState*)fn_80007368(lbl_804A807C);
        st->top = 1;
        long pc = st->count + 1;
        st->count = pc;
        ((long*)st)[pc] = 1;
        fn_80099558(self, n->f28);
        st = (TBL_PState*)fn_80007368(lbl_804A807C);
        long c = st->count;
        if (c == 0) {
            st->top = 0;
            st->count = -1;
            return;
        }
        long nc = c - 1;
        st->count = nc;
        st->top = ((long*)st)[nc];
    }
}

// ---- 800992B8
extern "C" void fn_800992B8(TBO* self, void* tree) {
    ((TBL_Node*)self)->tree = (TBL_Tree*)tree;
}

// ---- 800992C0 (apply/reset the render modifiers of one object according to mode)
extern "C" void fn_800992C0(TBO* self, void* o, void* a, unsigned long mode, long flag) {
    TBL_Node* n = (TBL_Node*)self;
    TBL_ObjF* of = (TBL_ObjF*)o;
    if (mode != 5 && mode != 6) {
        DelMergeModifiers__3OBJFv(o);
    }
    if (mode != 0) {
        if ((of->flags & 0x20) == 0) {
            of->flags = of->flags | 0x20;
            UpdateInheritRenderFlag__3OBJFv(o);
        }
        if ((of->flags & 0x8) == 0) {
            of->flags = of->flags | 0x8;
            UpdateInheritApplyFlag__3OBJFv(o);
        }
    }
    switch (mode) {
    case 0:
        ResetRenderModifiers__3OBJFUl(o, 1);
        break;
    case 1:
    case 5:
        ResetApplyRenderModifiers__3OBJFUl(o, 1);
        if (a != 0) {
            MergeModifiers__3OBJFP3OBJUl(o, a, 1);
        }
        break;
    case 2:
    case 6:
        RestoreApplyRenderModifiers__3OBJFUl(o, 1);
        if (a != 0) {
            MergeModifiers__3OBJFP3OBJUl(o, a, 1);
        }
        break;
    case 3:
        RestoreApplyRenderModifiers__3OBJFUl(o, 1);
        break;
    case 4:
        if (a != 0) {
            ResetApplyRenderSameTypeModifiers__3OBJFP3OBJUl(o, a, 1);
            MergeModifiers__3OBJFP3OBJUl(o, a, 1);
        }
        break;
    }
    if (flag != 0 && n->tree != 0) {
        fn_800FA050(n->tree, 0);
    }
    if (n->tree != 0) {
        fn_800F9F58(n->tree);
    }
}

// ---- 80099458
extern "C" void fn_80099458(TBO* self, unsigned long a, unsigned long b, unsigned long c) {
    TBL_Node* n = (TBL_Node*)self;
    if (n->tree != 0) {
        void* obj = fn_800852EC(n->tree, (unsigned short)a);
        TBL_Map2* map = n->map;
        if (b < map->count) {
            unsigned long stride = map->stride;
            void* v = (void*)*(unsigned long*)(map->base + b * stride);
            if (obj != 0 && v != 0) {
                unsigned long* tab = n->tree->tab;
                unsigned long key = ((c & 0xffff) << 16) | (b & 0xffff);
                if (key != tab[(unsigned short)a]) {
                    tab[(unsigned short)a] = key;
                    fn_800992C0(self, obj, v, c, 1);
                }
            }
        }
    }
}

// ---- 80099518 (index of key in the map's ushort table, or -1)
extern "C" long fn_80099518(TBO* self, unsigned long key) {
    TBL_Map2* map = ((TBL_Node*)self)->map;
    for (unsigned long i = 0; i < map->tableCount; i++) {
        unsigned long v = map->table[i];
        if (v == key) {
            return i;
        }
    }
    return -1;
}

// ---- 80099558 (apply the shape group a to the render tree; a == 0 resets all)
extern "C" void fn_80099558(TBO* self, long a) {
    TBL_Node* n = (TBL_Node*)self;
    unsigned long j;   // one induction variable for both loops (same register in the target)
    if (n->tree != 0) {
        if (n->shape != 0 && n->shape->groups != 0) {
            if (a == 0 || n->shape->groups[a - 1].kind == 1) {
                for (j = 0; j < n->tree->count; j++) {
                    void* o = (void*)*(unsigned long*)(n->tree->arr + j * n->tree->stride);
                    if (o != 0) {
                        fn_800992C0(self, o, 0, 0, 0);
                    }
                }
            }
            if (a != 0) {
                if (n->tree->tab != 0) {
                    memset_generic(n->tree->tab, -1, n->tree->count4c * 4);
                }
                j = 0;
                TBL_GroupM* g = &n->shape->groups[a - 1];
                for (; j < g->count; j++) {
                    TBL_ItemM* it = &g->items[j];
                    void* obj = fn_800852EC(n->tree, it->id);
                    if (obj != 0) {
                        unsigned long v = 0;
                        if (it->key != 0xffffffff) {
                            unsigned long idx = fn_80099518(self, it->key);
                            if (idx != -1) {
                                v = *(unsigned long*)(n->map->base + idx * n->map->stride);
                            }
                        }
                        fn_800992C0(self, obj, (void*)v, it->mode, 0);
                    }
                }
            }
        }
        fn_800FA050(n->tree, 1);
    }
}

// ---- 800996E4
extern "C" void fn_800996E4(TBO* self, long a) {
    TBL_Node* n = (TBL_Node*)self;
    if (n->tree != 0) {
        unsigned long j = 0;
        TBL_GroupM* g = &n->shape->groups[a];
        for (; j < g->count; j++) {
            void* obj = fn_800852EC(n->tree, g->items[j].id);
            if (obj != 0) {
                DelMergeModifiers__3OBJFv(obj);
                RestoreApplyRenderModifiers__3OBJFUl(obj, 0);
            }
        }
    }
}

// ---- 80099774
extern "C" void fn_80099774(TBO* self, long b) {
    TBL_Node* n = (TBL_Node*)self;
    if (n->map != 0) {
        unsigned long i = 0;
        for (; i < n->map->count; i++) {
            void* e = (void*)*(unsigned long*)(n->map->base + i * n->map->stride);
            if (e != 0) {
                CleanIfOld__3OBJFUl(e, b);
            }
        }
    }
}

// ---- 800997E8 (load a shape model from the handle; LOA callback)
extern "C" void* fn_800997E8(unsigned long handle) {
    void* spC;
    unsigned long sp8;
    spC = fn_8003101C(lbl_8054DD80, handle, &sp8, 0, 0, -1);
    if (spC == 0) {
        return 0;
    }
    TBL_ShapeM* p = (TBL_ShapeM*)fn_8001CBD8(lbl_804A807C, 0xc);
    p->groups = 0;
    p->type = 0;
    p->groupCount = fn_8002CC1C(&spC, 2, 0);
    if (p->groupCount == 0xc0de) {
        p->type = fn_8002CC1C(&spC, 2, 0);
        p->groupCount = fn_8002CC1C(&spC, 2, 0);
    }
    p->flags = fn_8002CC1C(&spC, 2, 0);
    p->flags = (unsigned short)(p->flags & ~1u);
    if (p->groupCount != 0) {
        p->groups = (TBL_GroupM*)fn_8001CBD8(lbl_804A807C, p->groupCount * 12);
        for (unsigned long i = 0; i < p->groupCount; i++) {
            unsigned long k;
            TBL_GroupM* g = &p->groups[i];
            memset(g, 0, 0xc);
            fn_8002D720(0, &spC, 0x40, 3, 0);
            g->kind = 0;
            if (p->type != 0) {
                g->kind = fn_8002CC1C(&spC, 2, 0);
            }
            g->count = fn_8002CCDC(&spC, 2, 0, 0);
            if (g->count != 0) {
                g->items = (TBL_ItemM*)fn_8001CBD8(lbl_804A807C, g->count * 12);
                for (k = 0; k < g->count; k++) {
                    TBL_ItemM* it = &g->items[k];
                    it->id = (unsigned short)fn_8002CCDC(&spC, 2, 0, 0);
                    it->mode = fn_8002CCDC(&spC, 2, 0, 0);
                    it->key = fn_8002CCDC(&spC, 2, 0, 0);
                }
            }
        }
    }
    return p;
}

// ---- 80099A0C (LOA callback: load a TBO from the ref)
extern "C" void* fn_80099A0C(TBL_LoaRef* ref) {
    void* spC;
    unsigned long sp8;
    spC = fn_8003101C(lbl_8054DD80, (unsigned long)ref, &sp8, 0, 0, -1);
    if (spC == 0) {
        return 0;
    }
    void* o = fn_80098F24(ref->p8, 0);
    spC = fn_801216E8(o, spC, ref->w4);
    if (spC == 0) {
        if (o != 0) {
            ((TBL_VDtor*)o)->vdel(1);
        }
        return 0;
    }
    unsigned long f = fn_8002CCDC(&spC, 2, 0, 0);
    if (f != 0) {
        fn_800312A4(f, (void**)((char*)o + 0x20), fn_800B349C, 0, 0);
    }
    f = fn_8002CCDC(&spC, 2, 0, 0);
    if (f != 0) {
        fn_800312A4(f, (void**)((char*)o + 0x24), (void (*)(void))fn_800997E8, 0, 0);
    }
    ((TBL_Node*)o)->f28 = fn_8002CCDC(&spC, 2, 0, 0);
    ((TBL_Node*)o)->f2c = fn_8002CCDC(&spC, 2, 0, 0);
    fn_801217E8(o, ref->w4);
    return o;
}

// ---- 80098EC8 (constructor)
extern "C" void* fn_80098EC8(void* self) {
    fn_80120F20(self);
    *(void**)self = (void*)lbl_8044A740;
    *(unsigned short*)((char*)self + 0xa) = 7;
    ((TBL_Node*)self)->f28 = 0;
    ((TBL_Node*)self)->f2c = 0;
    ((TBL_Node*)self)->map = 0;
    ((TBL_Node*)self)->shape = 0;
    ((TBL_Node*)self)->tree = 0;
    return self;
}

// ---- 80098F24
// The early return of the allocate-if-null step is inlined in the target (beq over a b to the store): a forced-inline helper.
inline __attribute__((always_inline)) void* TBL_GetNode(void* obj) {
    if (obj != 0) return obj;
    void* st = fn_80007368(lbl_804A807C);
    obj = fn_800400DC(lbl_804A807C, 0x34, *(void**)((char*)st + 0x24));
    if (obj != 0) {
        obj = fn_80098EC8(obj);
    }
    return obj;
}
extern "C" void* fn_80098F24(void* parent, void* obj) {
    obj = TBL_GetNode(obj);
    ((TBL_Node*)obj)->parent = parent;
    return obj;
}
