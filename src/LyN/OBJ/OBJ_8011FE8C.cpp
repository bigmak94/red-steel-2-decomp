// Engine OBJ hierarchy-record list / MDF base / GRP child functions of packet D0442: main.dol 0x8011FE8C-0x80120FFC.
// Record list (0x20 bytes): OBJHieRec elements (12 bytes: OBJ*, u16 @4, u16 @6, u16 id @8, u16 @10), x14 = group
// table {count, elems}, x18 = processed flag, x1c = data blob. MDF base: vtable, flags @4, owner OBJ* @0x18, record
// list @0x20, children TOOarr @0x24, element table @0x38/0x3C/0x40/0x44.
// This file does not include lyn.h: OBJ, MDF, ViD and the list types are declared locally with the layouts used here.

struct MTH_tt_TrMatrix;
struct OBJ;
struct MDF;
struct ViD;

// TOOarr {data, stride, x8, count}: 16 bytes
struct TOOarr { void* data; unsigned long stride; unsigned long x8; unsigned long count; };

struct OBJHie { OBJ* owner; };                     // OBJ hierarchy link: first word = owner OBJ*

// Engine object (only the fields used by this packet).
struct OBJ {
    char p0[8];
    OBJHie* hie8;                                  // 0x08
    char p1[8];
    unsigned long f14;                             // 0x14
    unsigned long f18;                             // 0x18 flags
    char p2[0x3c];
    unsigned long f58;                             // 0x58
    char p3[0x19];
    unsigned char b75;                             // 0x75
    char p4[0x0a];
    OBJ* f80;                                      // 0x80
    void* f84;                                     // 0x84
    void AfterLoading();
    void HieDestroy(unsigned long a, unsigned long b);
    void HieCreate(OBJ* a, OBJ* b, unsigned long c);
    OBJ* po_Duplicate(unsigned long a, MTH_tt_TrMatrix* m, unsigned long b, unsigned long c);
};

// Element of a record list (12 bytes).
struct OBJHieRec {
    OBJ* obj;                                      // 0x00
    unsigned short a4;                             // 0x04
    unsigned short a6;                             // 0x06
    unsigned short id8;                            // 0x08
    unsigned short a10;                            // 0x0A
};

// Record list (0x20 bytes): TOOarr layout at +0, then the group table, processed flag and data blob.
struct OBJHieList {
    void* data;                                    // 0x00
    unsigned long stride;                          // 0x04
    unsigned long x8;                              // 0x08
    unsigned long count;                           // 0x0C
    unsigned long x10;                             // 0x10
    void* x14;                                     // 0x14 group table {count, elems}
    unsigned long x18;                             // 0x18 processed flag
    void* x1c;                                     // 0x1C data blob
};

// Holder whose first word points at a record list (used by fn_8011FED4).
struct OBJHieHolder { OBJHieList* list; };

// Element of the GRP group table (0x50 bytes): u16 @0, u16 flags @2, vector @4, 4x4 matrix @0x10.
struct OBJHieElem {
    unsigned short a0;
    unsigned short flags;
    float vec[3];
    float m[16];
};

// Local object of fn_80120624 / fn_801201B4 (0x80 bytes): three TOOarr members at 0x44, 0x58, 0x6C.
struct OBJHieAux {
    char p0[0x44];
    char a44[0x14];
    char a58[0x14];
    char a6c[0x14];
};

// MDF base object (vtable, flags, owner, record list, children).
struct MDF {
    void* vt;                                      // 0x00
    unsigned long f4;                              // 0x04
    unsigned short u8, ua, uc;                     // 0x08, 0x0A, 0x0C
    unsigned short u10, u12;                       // 0x10, 0x12
    unsigned long f14;                             // 0x14
    OBJ* owner;                                    // 0x18
    unsigned long f1c;                             // 0x1C
    OBJHieList* list;                              // 0x20
    TOOarr children;                               // 0x24
    char p34[4];
    void* x38;                                     // 0x38
    void* x3c;                                     // 0x3C
    void* x40;                                     // 0x40
    void* x44;                                     // 0x44
    long IsDying();
    void DelAllCallback();
};

struct ViD {
    unsigned long f4;
    void RegRefDel(MDF* m);
    void RegVariableTest(unsigned long a, unsigned long b);
    void OBJListInsert(OBJ* o);
};

struct HeapInfo { char p[0x24]; unsigned long flags; };

extern ViD* lbl_8054DD84;                          // ViD singleton
extern void* lbl_8054DD80;                         // stream / resource manager
extern char lbl_804A807C[0x480];                   // engine heap
extern char lbl_8044D260[];                        // MDF vtable
extern float lbl_8054F060;                         // 0.0f
extern float lbl_8054F078;                         // 1.0f

extern "C" void fn_80025028(void*);                // TOOarr ctor
extern "C" void fn_80025044(void*, long);          // TOOarr dtor (delete flag)
extern "C" void fn_80025094(void*, unsigned long, unsigned long, unsigned long);   // TOOarr init
extern "C" void fn_80025120(void*);                // TOOarr clear
extern "C" void fn_80025230(void*, const void*);   // TOOarr push_back
extern "C" void fn_80025368(void*, unsigned long, const void*);   // TOOarr insert
extern "C" void fn_80025440(void*, void*);         // TOOarr assign
extern "C" void fn_80025548(void*, unsigned long); // TOOarr remove at index
extern "C" void fn_8002517C(void*);
extern "C" void fn_800255A8(void*, unsigned long, unsigned long);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);
extern "C" unsigned short fn_8002CC1C(void*, long, long);
extern "C" void fn_8002CE84(void*, void*, unsigned long, unsigned long);
extern "C" void fn_8002D2B8(void*, void*, unsigned long, unsigned long);
extern "C" void fn_8002D720(void*, void*, unsigned long, unsigned long, unsigned long);
extern "C" void fn_8002DD9C(void*, void*, unsigned long, unsigned long);
extern "C" void fn_800312A4(unsigned long, void*, void*, void*, unsigned long);
extern "C" void* fn_8003101C(void*, void*, unsigned long*, long, long, long);
extern "C" long fn_80031E0C(void*);
extern "C" void* fn_80007368(void*);
extern "C" void* fn_800400DC(void*, unsigned long, unsigned long);
extern "C" void* fn_800401B0(void*, unsigned long, unsigned long, unsigned long);
extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void fn_8006D598(const char*, ...);
extern "C" void fn_8015D6C8(void*);
extern "C" void fn_80113E74();
extern "C" void fn_801117E4(OBJ*, unsigned long, long);
extern "C" long fn_80121004(long, void*, unsigned long);
extern "C" void fn_802A5A10(void*);
extern "C" void* memset_generic(void*, long, unsigned long);
extern "C" void* memset(void*, long, unsigned long);
long Priv_ReadDOEf32(float*, void**, unsigned char, const char*);
long BIG_b_IsBinaryData();
unsigned long LOA_u32_GetRefCount(void*);

// Functions of this packet that are called before their definition (address order).
extern "C" void fn_8011FFDC(OBJHieList* l, unsigned long b);
extern "C" void* fn_80120694(OBJHieList* self, void* stream);
extern "C" void* fn_80120624(OBJHieAux* self, short del);
extern "C" void fn_80120B88(OBJHieList* self);
extern "C" void fn_80120DFC(MDF* self);
extern "C" void fn_80120E50(MDF* self);

inline void* OBJ_Alloc(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, ((HeapInfo*)fn_80007368(lbl_804A807C))->flags);
}

inline OBJHieRec* OBJ_RecAt(OBJHieList* l, unsigned long i) {
    return (OBJHieRec*)((char*)l->data + i * l->stride);
}

// ---- 0x8011FE8C: init a record list (elements of 12 bytes, capacity 30), clear the tail fields.
extern "C" void fn_8011FE8C(OBJHieList* l) {
    fn_80025094(l, 0xc, 0x1e, 0);
    l->x14 = 0;
    l->x18 = 0;
    l->x1c = 0;
}

// ---- 0x8011FED4: holder->list operation (c != 0: fn_80121004 path, else fn_80031E0C path).
// NONMATCHING: 94.4% loop register allocation and reload order of the element walk (logic verified)
extern "C" void fn_8011FED4(OBJHieHolder* h, unsigned long b, long c) {
    long r = (c != 0) ? fn_80121004(c, h->list, b) : fn_80031E0C(h->list);
    if (r == 0) {
        OBJ* found = 0;
        long cleared = 0;
        for (unsigned long k = 0; k < h->list->count; k++) {
            OBJHieRec* e = OBJ_RecAt(h->list, k);
            OBJ* o = e->obj;
            if (o == 0) continue;
            OBJ* p = o->f80;
            if (p == 0) continue;
            if (found == 0) {
                found = p;
                cleared = (LOA_u32_GetRefCount(found) == 0);
            }
            if (cleared) o->f80 = 0;
        }
        h->list = 0;
    } else {
        fn_8011FFDC(h->list, b);
        if (b == 0) {
            fn_800403C4(lbl_804A807C, h->list);
            h->list = 0;
        }
    }
}

// ---- 0x8011FFDC: clear a record list (unlink its objects unless b is set), free the data blob.
extern "C" void fn_8011FFDC(OBJHieList* l, unsigned long b) {
    for (unsigned long k = 0; k < l->count; k++) {
        OBJHieRec* e = OBJ_RecAt(l, k);
        if (e->obj) {
            fn_801117E4(e->obj, b, 0);
            e->obj = 0;
        }
    }
    fn_80025120(l);
    if (b == 0) {
        fn_8015D6C8(l);
        if (l->x1c) {
            fn_800403C4(lbl_804A807C, l->x1c);
            l->x1c = 0;
        }
    }
}

// ---- 0x80120084: index of the record whose object pointer equals key, or -1.
// NONMATCHING: 99.4% loop register allocation (logic verified)
extern "C" long fn_80120084(OBJHieList* l, unsigned long key) {
    for (unsigned long i = 0; i < l->count; i++) {
        if ((unsigned long)OBJ_RecAt(l, i)->obj == key) return (long)i;
    }
    return -1;
}

// ---- 0x801200C8: index of the record whose u16 id equals key (low 16 bits), or -1.
// NONMATCHING: 89.5% loop-index initialisation scheduled after the key mask (logic verified)
extern "C" long fn_801200C8(OBJHieList* l, unsigned long key) {
    unsigned long k16 = key & 0xffff;
    unsigned long i = 0;
    for (; i < l->count; i++) {
        if ((unsigned long)OBJ_RecAt(l, i)->id8 == k16) return (long)i;
    }
    return -1;
}

// ---- 0x80120114: record pointer whose u16 id equals key, or 0.
// NONMATCHING: 89.5% loop-index initialisation scheduled after the key mask (logic verified)
extern "C" OBJHieRec* fn_80120114(OBJHieList* l, unsigned long key) {
    unsigned long k16 = key & 0xffff;
    for (unsigned long i = 0; i < l->count; i++) {
        OBJHieRec* e = OBJ_RecAt(l, i);
        if (k16 == (unsigned long)e->id8) return e;
    }
    return 0;
}

// ---- 0x80120160: u16 @4 of the record whose u16 id equals key, or 0.
// NONMATCHING: 89.5% loop-index initialisation scheduled after the key mask (logic verified)
extern "C" unsigned short fn_80120160(OBJHieList* l, unsigned long key) {
    unsigned long k16 = key & 0xffff;
    for (unsigned long i = 0; i < l->count; i++) {
        OBJHieRec* e = OBJ_RecAt(l, i);
        if (k16 == (unsigned long)e->id8) return e->a4;
    }
    return 0;
}

// ---- 0x801201AC: data blob of a record list.
extern "C" void* fn_801201AC(OBJHieList* l) {
    return l->x1c;
}

// ---- 0x801201B4: load a record list (object references, group table, data blob) from the resource stream.
// NONMATCHING: 95.7% stack slot and register allocation of the loader locals (logic verified)
extern "C" OBJHieList* fn_801201B4(OBJ* self) {
    unsigned long dummy;
    unsigned long count;
    void* h = fn_8003101C(lbl_8054DD80, self, &count, 1, 0, -1);
    if (h == 0) return 0;

    OBJHieList* list = (OBJHieList*)OBJ_Alloc(0x20);
    fn_8011FE8C(list);
    fn_80025094(list, 0xc, count, 1);
    list->count = count;

    char* rec = (char*)h;
    for (unsigned long i = 0; i < count; i++, rec += 0xc) {
        OBJHieRec* e = OBJ_RecAt(list, i);
        fn_800312A4(*(unsigned long*)rec, e, (void*)fn_80113E74, self->hie8, 0);
        e->id8 = (unsigned short)*(unsigned long*)(rec + 8);
        e->a10 = 0xff;
        e->a4 = 1;
        e->a6 = 0;
    }
    if (count == 0) return list;

    void* cur = fn_8003101C(lbl_8054DD80, self, &dummy, 0, 0, -1);
    if (cur == 0) return list;
    unsigned long n27 = fn_8002CCDC(&cur, 2, 0, 0);
    unsigned long n28 = fn_8002CCDC(&cur, 2, 0, 0);

    for (unsigned long j = 0; j < n28; j++) {
        if (j >= count) {
            fn_8002CC1C(&cur, 2, 0);
            fn_8002CC1C(&cur, 2, 0);
            continue;
        }
        OBJHieRec* e = OBJ_RecAt(list, j);
        if (n27 >= 2) {
            e->a4 = fn_8002CC1C(&cur, 2, 0);
            if (n27 <= 4) e->a4 = 1;
        }
        e->a10 = fn_8002CC1C(&cur, 2, 0);
        if (n27 >= 3) {
            e->a6 = fn_8002CC1C(&cur, 2, 0);
            if (n27 == 3) fn_8002CC1C(&cur, 2, 0);
        } else {
            e->a6 = 0;
        }
        if (n27 >= 6) fn_8002CE84(0, &cur, 1, 0);
        if (n27 >= 9) Priv_ReadDOEf32(0, &cur, 1, 0);
    }

    if (n27 >= 4) {
        cur = fn_80120694(list, cur);
    }
    if (n27 >= 7) {
        OBJHieAux x2;
        fn_80025028(x2.a44);
        fn_80025028(x2.a58);
        fn_80025028(x2.a6c);
        unsigned long a = fn_8002CCDC(&cur, 2, 0, 0);
        for (unsigned long i = 0; i < a; i++) {
            fn_8002D720(0, &cur, 0x40, 1, 0);
            fn_8002DD9C(0, &cur, 1, 0);
            unsigned long b = fn_8002CCDC(&cur, 2, 0, 0);
            for (unsigned long k = 0; k < b; k++) {
                fn_8002DD9C(0, &cur, 1, 0);
                fn_8002DD9C(0, &cur, 1, 0);
                Priv_ReadDOEf32(0, &cur, 1, 0);
            }
        }
        fn_80120624(&x2, -1);
    }
    if (n27 >= 8) {
        if (BIG_b_IsBinaryData()) {
            unsigned long size = fn_8002CCDC(&cur, 2, 0, 0);
            list->x1c = fn_800401B0(lbl_804A807C, size, 0x10, ((HeapInfo*)fn_80007368(lbl_804A807C))->flags);
            fn_8002D720(list->x1c, &cur, size, 2, 0);
        } else {
            unsigned long skip = fn_8002CCDC(&cur, 2, 0, 0);
            fn_8002D720(0, &cur, skip, 1, 0);
            unsigned long size = fn_8002CCDC(&cur, 2, 0, 0);
            list->x1c = fn_800401B0(lbl_804A807C, size, 0x10, ((HeapInfo*)fn_80007368(lbl_804A807C))->flags);
            fn_8002D720(list->x1c, &cur, size, 2, 0);
        }
    }
    return list;
}

// ---- 0x80120624: destructor of the 0x80-byte local record (three TOOarr members); deletes when del > 0.
extern "C" void* fn_80120624(OBJHieAux* self, short del) {
    if (self) {
        fn_80025044(self->a6c, -1);
        fn_80025044(self->a58, -1);
        fn_80025044(self->a44, -1);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// ---- 0x80120694: read the group table of a record list (count, then per group: count, elements of 0x50 bytes).
// NONMATCHING: 98.5% register allocation of the record loop temporaries (logic verified)
extern "C" void* fn_80120694(OBJHieList* self, void* stream) {
    void* cur = stream;
    unsigned long n = fn_8002CCDC(&cur, 2, 0, 0);
    if (n == 0) return cur;

    unsigned long* grp = (unsigned long*)OBJ_Alloc(8);
    self->x14 = grp;
    grp[0] = fn_8002CCDC(&cur, 2, 0, 0);
    grp[1] = (unsigned long)OBJ_Alloc(grp[0] * 8);

    float zero = lbl_8054F060;
    for (unsigned long i = 0; i < grp[0]; i++) {
        unsigned long* ent = (unsigned long*)((char*)grp[1] + i * 8);
        ent[0] = fn_8002CCDC(&cur, 2, 0, 0);
        ent[1] = (unsigned long)OBJ_Alloc(ent[0] * 0x50);
        for (unsigned long j = 0; j < ent[0]; j++) {
            OBJHieElem* e = (OBJHieElem*)((char*)ent[1] + j * 0x50);
            e->a0 = fn_8002CC1C(&cur, 2, 0);
            e->flags = fn_8002CC1C(&cur, 2, 0);
            if (e->flags & 1) {
                fn_8002CE84(e->vec, &cur, 2, 0);
            } else {
                e->vec[0] = zero;
                e->vec[1] = zero;
                e->vec[2] = zero;
            }
            if (e->flags & 2) {
                fn_8002D2B8(e->m, &cur, 2, 0);
            } else {
                // identity matrix as paired-single merges and stores (as in the target)
                register float* _m = e->m;
                register float _one = lbl_8054F078;
                register float _zero = zero;
                register float _t;
                asm {
                    ps_merge00 _t, _zero, _one
                    ps_merge00 _one, _one, _zero
                    psq_st _one, 0x0(_m), 0, 0
                    psq_st _zero, 0x8(_m), 0, 0
                    psq_st _t, 0x10(_m), 0, 0
                    psq_st _zero, 0x18(_m), 0, 0
                    psq_st _zero, 0x20(_m), 0, 0
                    psq_st _one, 0x28(_m), 0, 0
                    psq_st _zero, 0x30(_m), 0, 0
                    psq_st _t, 0x38(_m), 0, 0
                }
            }
        }
        fn_8002D720(0, &cur, 0x40, 3, 0);
    }
    return cur;
}

// ---- 0x801208C0: finish a record list after loading (mark objects, drop empty records, AfterLoading).
// NONMATCHING: 96.5% loop and branch layout of the mark/remove passes (logic verified)
extern "C" void fn_801208C0(OBJHieList* self) {
    if (self->x18 != 0) return;
    self->x18 = 1;
    for (unsigned long k = 0; k < self->count; k++) {
        OBJHieRec* e = OBJ_RecAt(self, k);
        if (e == 0 || e->obj == 0) {
            fn_80025548(self, k);
            k--;
        } else {
            e->obj->f18 |= 0x04000000;
        }
    }
    long idx = fn_801200C8(self, 0);
    if (idx != 0 && idx != -1) {
        fn_800255A8(self, (unsigned long)idx, 0);
        fn_8006D598("[SKL]WAR1003: MagicBox is not the first bone.\n");
    }
    unsigned long count = self->count;
    for (unsigned long k = 0; k < count; k++) {
        OBJHieRec* e = OBJ_RecAt(self, k);
        if (e != 0 && e->obj != 0) {
            e->obj->AfterLoading();
            e->obj->b75 = 3;
        }
    }
    fn_80120B88(self);
}

// ---- 0x801209EC: merge the records of src into dst, keeping the owner/child order.
// NONMATCHING: 99.0% register order of the loop index and record pointer (logic verified)
extern "C" void fn_801209EC(OBJHieList* dst, OBJHieList* src) {
    fn_8011FE8C(dst);
    unsigned long i = 0;
    for (;;) {
        if (dst->count == src->count) break;
        OBJHieRec* e = OBJ_RecAt(src, i);
        unsigned long k = fn_80120084(dst, (unsigned long)e->obj);
        if (k == 0xffffffff) {
            unsigned long pos = 0;
            if (e->obj->hie8 != 0 && e->obj->hie8->owner != 0) {
                OBJ* owner = e->obj->hie8->owner;
                unsigned long k2 = fn_80120084(src, (unsigned long)owner);
                if (k2 == 0xffffffff) {
                    fn_801117E4(e->obj, 0, 0);
                    fn_80025548(src, i);
                    i--;
                    goto advance;
                }
                if (e->id8 == 0) {
                    e->obj->HieDestroy(1, 1);
                    continue;
                }
                unsigned long k3 = fn_80120084(dst, (unsigned long)e->obj->hie8->owner);
                if (k3 == 0xffffffff) {
                    i = (unsigned long)k2;
                    continue;
                }
                pos = k3;
            }
            unsigned long p = pos + 1;
            unsigned long cnt = dst->count;
            for (; p < cnt; p++) {
                if (OBJ_RecAt(dst, p)->id8 > e->id8) break;
            }
            if (p < cnt) fn_80025368(dst, p, e);
            else fn_80025230(dst, e);
        }
    advance:
        i++;
        if (i == src->count) i = 0;
        if (dst->count == src->count) break;
    }
    fn_8002517C(dst);
}

// ---- 0x80120B88: rebuild a record list from itself through a temporary (dst = temp, then copy back).
extern "C" void fn_80120B88(OBJHieList* self) {
    OBJHieList local;
    fn_80025028(&local);
    if (self->count != 0) {
        fn_801209EC(&local, self);
        fn_80025440(self, &local);
        fn_80025120(&local);
    }
    fn_80025044(&local, -1);
}

// ---- 0x80120BF0: MDF/GRP children setup; duplicates the owner's children when the flag is clear.
// NONMATCHING: 96.5% register allocation and bit-clear order in the duplicate loop (logic verified)
extern "C" void fn_80120BF0(MDF* self) {
    unsigned long count = self->list->count;
    if (self->f4 & 0x100000) {
        unsigned long zero = 0;
        for (unsigned long k = 0; k < count; k++) {
            fn_80025230(&self->children, &zero);
        }
    } else {
        self->f4 |= 0x100000;
        for (unsigned long k = 0; k < count; k++) {
            OBJHieRec* rec = OBJ_RecAt(self->list, k);
            OBJ* dup = 0;
            if (rec != 0 && rec->obj != 0) {
                dup = rec->obj->po_Duplicate(1, 0, 0, 0);
                dup->f80 = self->owner->f80;
                dup->f14 &= ~0x1ul;
                dup->f14 &= ~0x02000000ul;
                dup->f14 &= ~0x00400000ul;
                dup->f14 &= ~0x2ul;
                dup->f14 &= ~0x2000ul;
                dup->f18 |= 0x20000000ul;
                dup->f84 = fn_8001CBD8(lbl_804A807C, 8);
                memset_generic(dup->f84, 0, 8);
                if (!(lbl_8054DD84->f4 & 0x10000)) lbl_8054DD84->OBJListInsert(dup);
            }
            fn_80025230(&self->children, &dup);
        }
        self->f4 &= ~0x100000ul;
    }
    fn_80120DFC(self);
    unsigned long n = (count >> 3) + 1;
    self->x3c = fn_8001CBD8(lbl_804A807C, n);
    memset_generic(self->x3c, 0, n);
    self->x40 = fn_8001CBD8(lbl_804A807C, n);
    memset_generic(self->x40, 0, n);
    self->x44 = fn_8001CBD8(lbl_804A807C, n);
    memset_generic(self->x44, 0, n);
}

// ---- 0x80120DFC: allocate the 0x408-byte table when the group table of the record list is present.
extern "C" void fn_80120DFC(MDF* self) {
    if (self->list->x14 != 0) {
        self->x38 = fn_8001CBD8(lbl_804A807C, 0x408);
        fn_80120E50(self);
    }
}

// ---- 0x80120E50: initialise the 0x408-byte table (0x200 bytes of -1, 0x200 bytes of 0, then two words).
extern "C" void fn_80120E50(MDF* self) {
    char* buf = (char*)self->x38;
    memset_generic(buf, -1, 0x200);
    memset(buf + 0x200, 0, 0x200);
    *(unsigned long*)(buf + 0x400) = 0;
    *(float*)(buf + 0x404) = lbl_8054F060;
}

// ---- 0x80120EA8: create the hierarchy links of the children that have none.
// NONMATCHING: 91.8% loop register allocation (logic verified)
extern "C" void fn_80120EA8(MDF* self, OBJ* owner) {
    for (unsigned long k = 0; k < self->children.count; k++) {
        OBJ* c = *(OBJ**)((char*)self->children.data + k * self->children.stride);
        if (c != 0 && c->hie8 == 0) {
            c->HieCreate(owner, owner, 1);
        }
    }
}

// ---- 0x80120F20: MDF base constructor (vtable, flags 0xF, cleared fields).
// NONMATCHING: 99.9% one store out of order in the constructor (logic verified)
extern "C" void fn_80120F20(MDF* self) {
    self->vt = lbl_8044D260;
    self->f4 = 0xf;
    self->u8 = 0;
    self->ua = 0;
    self->f1c = 0;
    self->uc = 0;
    self->u10 = 0;
    self->u12 = 0;
    self->f14 = 0;
    self->owner = 0;
}

// ---- 0x80120F5C: MDF base destructor (optional free, unregister from the ViD, delete callbacks).
extern "C" void fn_80120F5C(MDF* self, long flag) {
    if (flag != 0) fn_80031E0C(self);
    lbl_8054DD84->RegRefDel(self);
    lbl_8054DD84->RegVariableTest(1, (unsigned long)self);
    self->DelAllCallback();
}

// ---- 0x80120FB4: MDF::IsDying (flag 0x40 selects the owner's word 0x58, else its word 0x18; bit 0x2).
long MDF::IsDying() {
    if (f4 & 0x40) {
        if (owner) return owner->f58 & 2;
        return 0;
    }
    if (owner) return owner->f18 & 2;
    return 0;
}
