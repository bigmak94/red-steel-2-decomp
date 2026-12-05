// Engine OBJ / GRP list functions of packet D0434, main.dol 0x800B3458-0x800B4938: index search in a TOOarr, GRP list
// builders from an OBJ's child records, the TOOvector<Us,Ul,0> growth helpers, the GRP load/copy/bounds helpers.
// This file does not include lyn.h: TOOarr, TOOvector and GRP_tt_Struct are declared locally with the layouts used here.

// Not written yet (packet D0434): fn_800B3DCC (1432 bytes, bounding-box float code), fn_800B465C (364 bytes), fn_800B4364 (80 bytes, paired-single point transform).

struct MTH_tt_Box;
struct MTH_tt_Vector3 { float x, y, z; };

// TOOarr {data, stride, x8, count}: 16 bytes
struct TOOarr { void* data; unsigned long stride; unsigned long x8; unsigned long count; };

struct OBJHie { void* f0; };                  // OBJ hierarchy link: first word = owner OBJ*
struct OBJ {
    char pad0[8];
    OBJHie* hie8;                             // 0x08
    char pad1[0x0C];
    unsigned long f18;                        // 0x18 flags (bit 0x10, bit 0x80000000 used by the modifier walks)
    char pad2[0x10];
    void* f2C;                                // 0x2C: modifier list (TOOarray, see po_ModifierFindByID)
    char pad3[0x50];
    void* f80;                                // 0x80
    unsigned long f8C;                        // 0x8C parent
    void AfterLoading();
    void AfterLoadingPass2();
    void HieDestroy(unsigned long a, unsigned long b);
    void GetOOBox(MTH_tt_Box* box);
};

struct TOOarray;
struct ViD {
    void* po_ModifierFindByID(TOOarray* arr, unsigned short id, unsigned long index);
};
// Modifier record of the ViD pool: TOOarr of child OBJ* at 0x24 (data, stride, x8, count), flags at 0x20.
struct POMod {
    char pad0[0x20];
    unsigned long f20;
    TOOarr list;
};

// TOOarr {data, stride, x8, count}: 16 bytes

// TOOvector {data, count, maxSize}: 12 bytes
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    int SetMaxSize(U n);
};

// GRP_tt_Struct: TOOarr at 0x00, TOOvector<unsigned short, unsigned long, 0> at 0x14, two shorts at 0x20/0x22
struct GRP_tt_Struct {
    TOOarr arr;
    char pad0[4];
    TOOvector<unsigned short, unsigned long, 0> vec;
    unsigned short s20;
    unsigned short s22;
};

extern void* lbl_8054DD80;                    // loader context (fn_8003101C)
extern void* lbl_8054DD84;                    // universe (ViD)
extern char lbl_804A807C[0x480];              // engine heap

extern "C" void* fn_8003101C(void* ctx, void* obj, unsigned long* count, unsigned long a, unsigned long b, long c);
extern "C" void fn_800312A4(unsigned long a, void* elem, void* fn, void* base, unsigned long c);
extern "C" void fn_80113E74();                // element callback (address only)
extern "C" void* fn_80076B78(unsigned long size);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void fn_80025028(void* arr);       // TOOarr ctor
extern "C" void fn_80025044(void* arr, long del);
extern "C" void fn_80025094(void* arr, unsigned long stride, unsigned long count, unsigned long flag);
extern "C" void fn_80025120(void* arr);       // TOOarr clear
extern "C" void fn_80025230(void* arr, void* elem);   // TOOarr push
extern "C" void fn_80025440(void* dst, void* src);    // TOOarr assign
extern "C" void fn_80025548(void* arr, unsigned long idx);   // TOOarr remove at
extern "C" void fn_80137B4C(void* a, void* b, void* elem, unsigned long c, unsigned long d);
extern "C" void fn_800B3188(GRP_tt_Struct* s);
extern "C" void fn_800B31CC(GRP_tt_Struct* s);
extern "C" GRP_tt_Struct* fn_800B333C(GRP_tt_Struct* s, short del);
extern "C" void fn_800B3744(TOOvector<unsigned short, unsigned long, 0>* v, unsigned long newCount);
extern "C" unsigned long fn_800B3458(TOOarr* a, unsigned long key);
extern "C" GRP_tt_Struct* fn_800B35C4(GRP_tt_Struct* g);
extern "C" void fn_800B3C54(GRP_tt_Struct* s);
extern "C" void fn_800B38E8(GRP_tt_Struct* s, unsigned long flag);
extern "C" void fn_800B3A6C(GRP_tt_Struct* dst, GRP_tt_Struct* src);
extern "C" long fn_800B3684(TOOvector<unsigned short, unsigned long, 0>* v, unsigned short* e);
extern "C" long fn_800B45C0(OBJ* o);
extern "C" void fn_800B43B4(OBJ* o, TOOarr* list, unsigned long flag);
extern "C" long fn_800B3DCC(TOOarr* list, MTH_tt_Box* box);
extern "C" void fn_8011D314(void* p);
extern "C" void fn_8011D2E8(void* p, OBJ* child);
extern "C" void fn_800B48B0(OBJ* owner, OBJ* child);
extern "C" void fn_800B47C8(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_800B44F0(POMod* m, TOOarr* list, unsigned long arg);

// Element search: index of the first element equal to key, or -1 (unsigned: the callers compare it with -1).
// NONMATCHING: 99.4% register allocation of the search loop
extern "C" unsigned long fn_800B3458(TOOarr* a, unsigned long key) {
    for (unsigned long i = 0; i < a->count; i++) {
        if (*(unsigned long*)((char*)a->data + i * a->stride) == key) {
            return i;
        }
    }
    return -1;
}

// Builds a GRP from the child records of an OBJ (12-byte records {element, -, short}), each element goes through
// fn_800312A4 with the base of the OBJ hierarchy.
// NONMATCHING: 99.6% register allocation of the record loop
extern "C" GRP_tt_Struct* fn_800B349C(OBJ* a) {
    unsigned long cnt;
    char* rec = (char*)fn_8003101C(lbl_8054DD80, a, &cnt, 1, 0, -1);
    if (rec == 0) {
        cnt = 0;
    }
    GRP_tt_Struct* g = (GRP_tt_Struct*)fn_80076B78(0x24);
    if (g != 0) {
        g = fn_800B35C4(g);
    }
    fn_80025094(g, 4, cnt, 1);
    g->arr.count = cnt;
    g->vec.SetMaxSize(cnt);
    g->s20 = 0;
    g->s22 = 0;
    void* base = *(void**)((char*)lbl_8054DD84 + 0xc);
    if (a->hie8 != 0) {
        base = a->hie8;
    }
    for (unsigned long i = 0; i < cnt; i++) {
        unsigned long* r = (unsigned long*)(rec + i * 12);
        fn_800312A4(r[0], (char*)g->arr.data + i * g->arr.stride, (void*)fn_80113E74, base, 0);
        unsigned short sv = (unsigned short)r[2];
        fn_800B3684(&g->vec, &sv);
    }
    return g;
}

// Returns a GRP_tt_Struct initialised with an empty array and an empty vector.
extern "C" GRP_tt_Struct* fn_800B35C4(GRP_tt_Struct* g) {
    fn_80025028(g);
    g->vec.data = 0;
    g->vec.count = 0;
    g->vec.maxSize = 0;
    return g;
}

// TOOvector<Us,Ul,0>::SetMaxSize: reserve n elements (the count is clamped), 0 on allocation failure.
template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != maxSize) {
        if (count > n) {
            count = n;
        }
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * 2);
        if (n != 0 && p == 0) {
            return 0;
        }
        data = p;
        maxSize = n;
    }
    return 1;
}

// TOOvector<Us,Ul,0>::push: appends *e, grows the storage when full, returns the index of the new element or -1.
extern "C" long fn_800B3684(TOOvector<unsigned short, unsigned long, 0>* v, unsigned short* e) {
    int ok;
    if (v->data == 0 || v->count == v->maxSize) {
        unsigned long nm = (v->maxSize * 3) / 2 + 4;
        if (nm > v->maxSize * 2) {
            nm = v->maxSize * 2;
        }
        if (nm < 4) {
            nm = 4;
        }
        ok = v->SetMaxSize(nm);
    } else {
        ok = 1;
    }
    if (ok == 0) {
        return -1;
    }
    v->data[v->count] = *e;
    fn_800B3744(v, v->count + 1);
    return v->count - 1;
}

// TOOvector<Us,Ul,0>::SetCount: grows the storage when needed, then sets the count.
extern "C" void fn_800B3744(TOOvector<unsigned short, unsigned long, 0>* v, unsigned long newCount) {
    if (newCount > v->maxSize) {
        v->SetMaxSize(newCount);
    }
    v->count = newCount;
}

// Builds a GRP from the child records of an OBJ, the elements are the record words themselves.
extern "C" GRP_tt_Struct* fn_800B3784(OBJ* a) {
    unsigned long cnt;
    char* rec = (char*)fn_8003101C(lbl_8054DD80, a, &cnt, 1, 0, -1);
    if (rec == 0) {
        cnt = 0;
    }
    GRP_tt_Struct* g = (GRP_tt_Struct*)fn_80076B78(0x24);
    if (g != 0) {
        g = fn_800B35C4(g);
    }
    fn_80025094(g, 4, cnt, 1);
    g->arr.count = cnt;
    g->vec.SetMaxSize(cnt);
    g->s20 = 0;
    g->s22 = 0;
    for (unsigned long i = 0; i < cnt; i++) {
        unsigned long* r = (unsigned long*)(rec + i * 12);
        ((unsigned long*)((char*)g->arr.data + i * g->arr.stride))[0] = r[0];
        unsigned short sv = (unsigned short)r[2];
        fn_800B3684(&g->vec, &sv);
    }
    return g;
}

// Sets the flag word (s22) and calls AfterLoadingPass2 on every element.
// NONMATCHING: 98.8% loop scheduling of the flag walk
extern "C" void fn_800B3878(GRP_tt_Struct* s) {
    if (s->s22 == 0) {
        s->s22 = 1;
        unsigned long n = s->arr.count;
        for (unsigned long i = 0; i < n; i++) {
            OBJ* e = *(OBJ**)((char*)s->arr.data + i * s->arr.stride);
            if (e != 0) {
                e->AfterLoadingPass2();
            }
        }
    }
}

// Removes the null elements of a GRP (swap with the last one), then AfterLoading on the rest; flag = also fn_800B3C54.
extern "C" void fn_800B38E8(GRP_tt_Struct* s, unsigned long flag) {
    if (s->s20 == 0) {
        s->s20 = 1;
        for (unsigned long i = 0; i < s->arr.count; i++) {
            if (*(OBJ**)((char*)s->arr.data + i * s->arr.stride) == 0) {
                if (i != s->vec.count - 1) {
                    memcpy((char*)s->vec.data + i * 2, (char*)s->vec.data + (s->vec.count - 1) * 2, 2);
                }
                fn_800B3744(&s->vec, s->vec.count - 1);
                fn_80025548(s, i);
                i--;
            }
        }
        unsigned long n = s->arr.count;
        for (unsigned long i = 0; i < n; i++) {
            OBJ* e = *(OBJ**)((char*)s->arr.data + i * s->arr.stride);
            if (e != 0) {
                e->AfterLoading();
            }
        }
        if (flag != 0) {
            fn_800B3C54(s);
        }
    }
}

// Calls fn_80137B4C on every element of a GRP, then fn_800B38E8 (which returns at once: s20 is already set).
// NONMATCHING: 99.0% register allocation of the element loop
extern "C" void fn_800B39E4(GRP_tt_Struct* s, unsigned long flag) {
    if (s->s20 == 0) {
        s->s20 = 1;
        unsigned long n = s->arr.count;
        for (unsigned long i = 0; i < n; i++) {
            fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (char*)s->arr.data + i * s->arr.stride, 0, 0);
        }
        fn_800B38E8(s, flag);
    }
}

// Syncs the element list of dst to src: elements missing in dst are appended (with their short), elements of src
// whose owner is not in src are removed from src, and the hierarchy of the others is destroyed.
// NONMATCHING: 97.2% list sync: block layout and one extra byte of frame
extern "C" void fn_800B3A6C(GRP_tt_Struct* dst, GRP_tt_Struct* src) {
    fn_800B3188(dst);
    unsigned long i = 0;
    if (dst->arr.count != src->arr.count) {
        do {
            OBJ* e = *(OBJ**)((char*)src->arr.data + i * src->arr.stride);
            if (fn_800B3458(&dst->arr, (unsigned long)e) == -1) {
                unsigned short sv = ((unsigned short*)src->vec.data)[i];
                if (e->hie8 != 0 && e->hie8->f0 != 0) {
                    unsigned long idx2 = fn_800B3458(&src->arr, (unsigned long)e->hie8->f0);
                    if (idx2 == -1) {
                        fn_80025548(src, i);
                        if (i != src->vec.count - 1) {
                            memcpy((char*)src->vec.data + i * 2, (char*)src->vec.data + (src->vec.count - 1) * 2, 2);
                        }
                        fn_800B3744(&src->vec, src->vec.count - 1);
                        i--;
                        goto advance;
                    }
                    if (sv == 0) {
                        e->HieDestroy(1, 1);
                        continue;
                    }
                    if (fn_800B3458(&dst->arr, (unsigned long)e->hie8->f0) == -1) {
                        i = idx2;
                        continue;
                    }
                }
                fn_80025230(&dst->arr, &e);
                int ok;
                if (dst->vec.data == 0 || dst->vec.count == dst->vec.maxSize) {
                    unsigned long nm = (dst->vec.maxSize * 3) / 2 + 4;
                    if (nm > dst->vec.maxSize * 2) {
                        nm = dst->vec.maxSize * 2;
                    }
                    if (nm < 4) {
                        nm = 4;
                    }
                    ok = dst->vec.SetMaxSize(nm);
                } else {
                    ok = 1;
                }
                if (ok != 0) {
                    dst->vec.data[dst->vec.count] = sv;
                    fn_800B3744(&dst->vec, dst->vec.count + 1);
                }
            }
        advance:
            i++;
            if (i == src->arr.count) {
                i = 0;
            }
        } while (dst->arr.count != src->arr.count);
    }
}

// Replaces the content of s by a copy of its list (through fn_800B3A6C into a temporary GRP), then frees the temporary.
extern "C" void fn_800B3C54(GRP_tt_Struct* s) {
    GRP_tt_Struct tmp;
    fn_80025028(&tmp.arr);
    tmp.vec.data = 0;
    tmp.vec.count = 0;
    tmp.vec.maxSize = 0;
    if (s->arr.count != 0) {
        fn_800B3A6C(&tmp, s);
        fn_80025440(&s->arr, &tmp.arr);
        s->vec.SetMaxSize(0);
        s->vec.data = 0;
        s->vec.SetMaxSize(tmp.vec.maxSize);
        fn_800B3744(&s->vec, tmp.vec.count);
        if (tmp.vec.data != 0) {
            memcpy(s->vec.data, tmp.vec.data, s->vec.count * 2);
        }
        fn_800B31CC(&tmp);
    }
    fn_800B333C(&tmp, -1);
}

// Element bounds of one OBJ: its own OOBox when it has no children, otherwise the box of its child list (fn_800B3DCC).
// NONMATCHING: 99.9% register allocation of the list temp
extern "C" long fn_800B3D10(OBJ* o, MTH_tt_Box* box) {
    TOOarr list;
    fn_80025028(&list);
    long r;
    if (o->f8C == 0 && fn_800B45C0(o) != 0) {
        fn_80025094(&list, 4, 0xA, 0);
        fn_800B43B4(o, &list, 0);
        r = fn_800B3DCC(&list, box);
        fn_80025120(&list);
        fn_80025044(&list, -1);
        return r;
    }
    o->GetOOBox(box);
    fn_80025044(&list, -1);
    return 1;
}

// Child list of the OBJ owner at 0x24 is a TOOarr of OBJ*. Pushes the modifier children of the OBJ list at 0x2C.
static inline ViD* ViD_Get() { return (ViD*)lbl_8054DD84; }

// Walks the modifiers of self (pool id 4) and appends their children to list (flags: 1 = mark 0x10, 2 = mark bit 31).
// NONMATCHING: 88.4% modifier walk: branch layout of the flag tests (logic verified)
extern "C" void fn_800B43B4(OBJ* self, TOOarr* list, unsigned long flags) {
    unsigned long i = 0;
    POMod* m = (POMod*)ViD_Get()->po_ModifierFindByID((TOOarray*)((char*)self + 0x2c), 4, 0);
    while (m != 0) {
        for (unsigned long j = 0; j < m->list.count; j++) {
            OBJ* e = *(OBJ**)((char*)m->list.data + j * m->list.stride);
            if (e != 0) {
                if (flags & 1) {
                    if ((e->f18 & 0x10) == 0) {
                        fn_80025230(list, &e);
                        e->f18 |= 0x10;
                    }
                } else if (flags & 2) {
                    if ((e->f18 & 0x80000000) == 0) {
                        fn_80025230(list, &e);
                        e->f18 |= 0x80000000;
                    }
                } else {
                    fn_80025230(list, &e);
                }
                fn_800B43B4(e, list, flags);
            }
        }
        i++;
        m = (POMod*)ViD_Get()->po_ModifierFindByID((TOOarray*)((char*)self + 0x2c), 4, i);
    }
}

// Pushes every child of the modifier m, and recursively the children of the modifiers of those children.
// NONMATCHING: 98.8% register allocation of the recursion
extern "C" void fn_800B44F0(POMod* m, TOOarr* list, unsigned long arg) {
    for (unsigned long i = 0; i < m->list.count; i++) {
        OBJ* e = *(OBJ**)((char*)m->list.data + i * m->list.stride);
        fn_80025230(list, &e);
        unsigned long k = 0;
        POMod* m2 = (POMod*)ViD_Get()->po_ModifierFindByID((TOOarray*)((char*)e + 0x2c), 4, 0);
        while (m2 != 0) {
            if (m2->f20 == 0 && m2->list.count != 0) {
                fn_800B44F0(m2, list, arg);
            }
            k++;
            m2 = (POMod*)ViD_Get()->po_ModifierFindByID((TOOarray*)((char*)e + 0x2c), 4, k);
        }
    }
}

// Non-zero when the OBJ has a parent, or one of its modifiers has children.
// NONMATCHING: 82.4% modifier walk: loop layout and early exits (logic verified)
extern "C" long fn_800B45C0(OBJ* self) {
    if (self->f8C != 0) {
        return 1;
    }
    unsigned long k = 0;
    POMod* m = (POMod*)ViD_Get()->po_ModifierFindByID((TOOarray*)((char*)self + 0x2c), 4, 0);
    while (m != 0) {
        if (m->f20 == 0 && m->list.count != 0) {
            return 1;
        }
        k++;
        m = (POMod*)ViD_Get()->po_ModifierFindByID((TOOarray*)((char*)self + 0x2c), 4, k);
    }
    return 0;
}

// a -= b (the paired-single subtraction of the min/max box corners).
#define GRP_M_VecSub(d, a, b) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _a = (a); register const MTH_tt_Vector3* _b = (b); asm { psq_l f3, 0(_a), 0, 0; psq_l f1, 0(_b), 0, 0; psq_l f2, 8(_a), 1, 0; psq_l f0, 8(_b), 1, 0; ps_sub f1, f3, f1; ps_sub f0, f2, f0; psq_st f1, 0(_d), 0, 0; psq_st f0, 8(_d), 1, 0 } }
extern "C" void fn_800B47C8(MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    GRP_M_VecSub(a, a, b);
}

// Attaches child to the owner: removes it from its old parent (fn_800B48B0), then pushes it on the owner's child list.
// NONMATCHING: 73.7% parent-chain walk: frame/temp layout differs (logic verified in part)
extern "C" void fn_800B47EC(OBJ* owner, OBJ* child) {
    OBJ* e = child;
    OBJ* p = e->f8C != 0 ? (OBJ*)e->f8C : 0;
    while (p != 0) {
        if (p == owner) {
            return;
        }
        e = (OBJ*)p->f18;
        p = (OBJ*)e->f8C;
    }
    TOOarr* children = (TOOarr*)((char*)owner + 0x24);
    for (unsigned long j = 0; j < children->count; j++) {
        if (*(OBJ**)((char*)children->data + j * children->stride) == e) {
            return;
        }
    }
    if (p != 0) {
        fn_800B48B0(p, e);
    }
    e->f8C = 0;
    fn_80025230(children, &e);
    e->f8C = (unsigned long)owner;
    if (e->f80 != 0) {
        fn_8011D314(e->f80);
    }
}

// Removes child from owner's child list (at 0x24), clears its parent and tells the owner's f80 hook.
// NONMATCHING: 81.6% child removal: loop layout (logic verified)
extern "C" void fn_800B48B0(OBJ* owner, OBJ* child) {
    TOOarr* children = (TOOarr*)((char*)owner + 0x24);
    for (unsigned long j = 0; j < children->count; j++) {
        if (*(OBJ**)((char*)children->data + j * children->stride) == child) {
            fn_80025548(children, j);
            child->f8C = 0;
            if (owner->f80 != 0) {
                fn_8011D2E8(owner->f80, child);
            }
            return;
        }
    }
}
