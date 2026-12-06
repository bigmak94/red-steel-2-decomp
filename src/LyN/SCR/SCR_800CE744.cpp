// Script API: SCR global library load/destroy, SCR construction, var duplication walkers and SCR::po_Duplicate,
// 0x800CE744-0x800CF580 (part of a larger TU).
#include "LyN/lyn.h"

struct SCR;
struct SCR_tt_Var_;
struct SCR_tt_DescElem_;
struct SCR_tt_ProcedureList_;
struct SCR_tt_Function_;
struct SCR_IADll;
struct SCR_DS_;
struct LOA_tt_Ref;
struct BIG;
struct OBJ;
struct MDF;

extern char lbl_804A807C[0x480];                 // engine heap
extern char lbl_804B2768[0x180];                 // engine table (SCR_ApplyUniverse)
extern BIG* lbl_8054DD80;                        // BIG file (script data archive)
extern char lbl_80426FC0[];                      // "SCR_GlobalLibrary"

// global library: procedure list pointers (count at +4)
struct SCR_GlobalLib_ {
    SCR_tt_ProcedureList_** arr;                 // +0x00
    unsigned long count;                         // +0x04
};
extern SCR_GlobalLib_ lbl_8054DDE0;

struct i64_ {
    unsigned long hi;                            // +0
    unsigned long lo;                            // +4
};

struct BIG {
    void* pt_RefsReadFileTmpWPos(i64_ pos, unsigned long* outCount, unsigned long alloc);
};

// record of BIG::pt_RefsReadFileTmpWPos: 12 bytes
struct SCR_Ref_ {
    unsigned long w0;                            // +0x00 (pointer / handle, zero = empty)
    unsigned long w4;                            // +0x04 (bit 0x10000000 = skip)
    unsigned long w8;                            // +0x08 (-1 = global library entry)
};

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" i64_ fn_8002B628(void* self, unsigned long key);
extern "C" void fn_800312A4(unsigned long, void**, void (*)(LOA_tt_Ref*), OBJ*, long);
extern "C" void fn_800D87D4(LOA_tt_Ref* r);
extern "C" void fn_80025884(void* self);
extern "C" void fn_80025044(void* self, long flag);
extern "C" void fn_800258C0(void* self, unsigned long a, unsigned long b, long c);
extern "C" void fn_80025B18(void* self, void* entry, unsigned long* idx);
extern "C" void fn_80120F20(void* self);
extern "C" long fn_80165678();
extern "C" void fn_8012107C(void* self, void* o, void* n, unsigned long flags);
extern "C" void fn_800DD464(void* p);
extern "C" long fn_80031E0C(void* p);
extern "C" int fn_8003C0FC(const char* s);
extern "C" void fn_8003C134(char* dst, const char* src);
extern "C" void* __ct__9SCR_IADllFv(void* self);
long CFG_GetKey(const char* key, unsigned long* out);
void LOA_AddRefToAddress(void* p, long n);
void LOA_Resolve(BIG* b, unsigned long flags);
void MEM_M_PushExt(unsigned long v);
void MEM_M_PopExt();
void SCR_InitGlobalLibrary(SCR_tt_ProcedureList_* l);
inline void* operator new(unsigned long, void* p) { return p; }

// ---- TOOvector {data, count, max}: 12 bytes (dtor and SetMaxSize written out of line below) -------------------
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    ~TOOvector();
    int SetMaxSize(U n);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// ---- script variable block: count + element table at +0x24 (0x28 bytes) -------------------------------------
struct SCR_tt_Var_ {
    unsigned long count;             // +0x00
    unsigned long f04;               // +0x04
    unsigned long f08;               // +0x08
    unsigned long f0C;               // +0x0C
    unsigned long stride;            // +0x10 (stride of a sub-descriptor)
    unsigned long blobSize;          // +0x14
    char pad18[0x08];
    unsigned char* blob;             // +0x20
    SCR_tt_DescElem_* elems;         // +0x24
};

// element descriptor: 0x2C bytes
struct SCR_tt_DescElem_ {
    unsigned long tag;               // +0x00 (0x2F0000 sub-descriptor, 0x210000 / 0x370000 / 0x4A0000 / 0x4C0000 /
                                     //        0x690000 pointer lists)
    char pad04[4];
    unsigned long off;               // +0x08
    unsigned long size;              // +0x0C (bytes)
    char pad10[0x0C];
    char* name;                      // +0x1C
    char pad20[2];
    unsigned char flags;             // +0x22
    char pad23[5];
    SCR_tt_Var_* sub;                // +0x28
};

// script function record
struct SCR_tt_Function_ {
    SCR_tt_Var_* vars;               // +0x00
    void* p4;                        // +0x04
};

// data set node (the list head is SCR+0x24): entries at +0x20, count at +0x24, model at +0x30, count at +0x3C
struct SCR_DSY_ { char pad[0x10]; unsigned long size; };   // entry target: size at +0x10
struct SCR_DSEnt_ { SCR_DSY_* y; };
struct SCR_DSM_ {
    char pad0[0x0C];
    unsigned long f0C;               // +0x0C
    char pad10[0x08];
    unsigned long f18;               // +0x18
    unsigned long f1C;               // +0x1C
    unsigned long f20;               // +0x20
};
struct SCR_DS_ {
    SCR_DS_* next;                   // +0x00
    char pad04[0x1C];
    SCR_DSEnt_** arr;                // +0x20
    unsigned long cnt;               // +0x24
    char pad28[0x08];
    SCR_DSM_* m;                     // +0x30
    char pad34[0x08];
    unsigned long n3C;               // +0x3C
    char pad40[0x400];
    void* (*cb440)(SCR*);            // +0x440
};

// SCR base: the base constructor is still unnamed (fn_80120F20)
struct SCR_Base_ { SCR_Base_() { fn_80120F20(this); } };

// +0xF4 member: a 0x6C-byte object whose dtor is fn_80025044(this, flag)
struct SCR_F4_ { char pad[0x6C]; };

// Script API: SCR class (0x180 bytes). The vtable has 60 slots: slot 0 = virtual dtor, 4, 25 (po_Duplicate's factory)
// and 52 are called from this file; the rest are unnamed fillers.
struct SCR : SCR_Base_ {
    virtual ~SCR();
    virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual SCR* v25(OBJ* o, MDF* m);
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();

    char p04[0x06];
    unsigned short h0A;              // +0x0A
    char p0C[0x0C];
    OBJ* owner18;                    // +0x18
    char p1C[0x04];
    SCR_IADll* iadll20;              // +0x20
    SCR_DS_* ds;                     // +0x24
    char a28[0x14];                  // +0x28
    char a3C[0x14];                  // +0x3C
    char p50[0x14];
    char a64[0x14];                  // +0x64
    char a78[0x14];                  // +0x78
    char p8C[0x3C];
    SCR_tt_Var_* vars;               // +0xC8
    unsigned long uCC;               // +0xCC
    void* D0;                        // +0xD0
    void* D4;                        // +0xD4
    void** D8;                       // +0xD8
    void** DC;                       // +0xDC
    unsigned long uE0;               // +0xE0
    unsigned long uE4;               // +0xE4
    unsigned long uE8;               // +0xE8
    unsigned long uEC;               // +0xEC
    unsigned long uF0;               // +0xF0
    char aF4[0x6C];                  // +0xF4 (fn_800258C0 array object)
    void* handle160;                 // +0x160
    unsigned long u164;              // +0x164
    unsigned long u168;              // +0x168
    unsigned long u16C;              // +0x16C
    char vec170raw[0x0C];           // +0x170: TOOvector<void**,Ul,0> storage (cast in the ctor and the dtor)
    void* res17C;                    // +0x17C

    SCR();
    SCR* po_GetNewInstance(OBJ* o, MDF* m);
    static SCR* po_GetNewSCRInstance(OBJ* o, MDF* m);
    SCR_tt_Var_* pt_DuplicateVars(SCR_tt_Var_* v);
    SCR* po_Duplicate(OBJ* o, unsigned long flags, MDF* m);
    unsigned long GetModelVarAdress(unsigned long id, unsigned long);
    long b_CreateUniverseInstance(unsigned long id);
    static void DestroyProcList(SCR_tt_ProcedureList_* l);
    static void DestroyVars(SCR_tt_Var_* v);
    static void DestroyFunction(SCR_tt_Function_* f);
    static void p_Callback_LoadModel(LOA_tt_Ref* r);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct SCR_IADll {
    void Init(SCR* s);
};

// heap allocation with the heap's default pool word (heap info +0x24)
static inline void* SCR_HeapAlloc(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
}

// ---- 800CE744: SCR_ApplyUniverse() --------------------------------------------------------------------------
void SCR_ApplyUniverse() {
    fn_800DD464(lbl_804B2768);
}

// ---- 800CE750: SCR_LoadGlobalLibrary() ----------------------------------------------------------------------
// NONMATCHING: 99.7% register allocation of the record loops (logic verified)
void SCR_LoadGlobalLibrary() {
    lbl_8054DDE0.count = 0;
    lbl_8054DDE0.arr = 0;
    long key = CFG_GetKey(lbl_80426FC0, 0);
    if (key == 0) {
        return;
    }
    i64_ ret = fn_8002B628(lbl_8054DD80, key);
    i64_ pos = ret;
    if (pos.hi == 0xFFFFFFFF) {
        return;
    }
    unsigned long cnt;
    SCR_Ref_* recs = (SCR_Ref_*)lbl_8054DD80->pt_RefsReadFileTmpWPos(pos, &cnt, 0);
    if (recs == 0) {
        return;
    }
    for (unsigned long j = 0; j < cnt; j++) {
        if (recs[j].w0 != 0 && (recs[j].w4 & 0x10000000) == 0 && recs[j].w8 == 0xFFFFFFFF) {
            lbl_8054DDE0.count = lbl_8054DDE0.count + 1;
        }
    }
    if (lbl_8054DDE0.count != 0) {
        lbl_8054DDE0.arr = (SCR_tt_ProcedureList_**)fn_800400DC(lbl_804A807C, lbl_8054DDE0.count << 2, 1);
        unsigned long idx = 0;
        for (unsigned long j = 0; j < cnt; j++) {
            if (recs[j].w0 != 0 && (recs[j].w4 & 0x10000000) == 0 && recs[j].w8 == 0xFFFFFFFF) {
                unsigned long k = idx;
                idx = idx + 1;
                fn_800312A4(recs[j].w0, (void**)lbl_8054DDE0.arr + k, fn_800D87D4, 0, 0);
            }
        }
        LOA_Resolve(lbl_8054DD80, 0);
        for (unsigned long j = 0; j < lbl_8054DDE0.count; j++) {
            if (lbl_8054DDE0.arr[j] != 0) {
                SCR_InitGlobalLibrary(lbl_8054DDE0.arr[j]);
            }
        }
    }
}

// ---- 800CE924: SCR_DestroyGlobalLibrary() -------------------------------------------------------------------
void SCR_DestroyGlobalLibrary() {
    for (unsigned long j = 0; j < lbl_8054DDE0.count; j++) {
        SCR::DestroyProcList(lbl_8054DDE0.arr[j]);
    }
    fn_800403C4(lbl_804A807C, lbl_8054DDE0.arr);
    lbl_8054DDE0.count = 0;
    lbl_8054DDE0.arr = 0;
}

// ---- 800CE998: SCR_ReloadGlobalLibrary() --------------------------------------------------------------------
void SCR_ReloadGlobalLibrary() {
    SCR_DestroyGlobalLibrary();
    SCR_LoadGlobalLibrary();
}

// ---- 800CE9BC: SCR::SCR() -----------------------------------------------------------------------------------
SCR::SCR() {
    fn_80025884(aF4);
    TOOvector<void**, unsigned long, 0>* vv = (TOOvector<void**, unsigned long, 0>*)vec170raw;
    vv->data = 0;
    vv->count = 0;
    vv->maxSize = 0;
    h0A = 0;
    ds = 0;
    uE8 = 0;
    memset(a3C, 0, 0x14);
    memset(a28, 0, 0x14);
    memset(a78, 0, 0x14);
    vars = 0;
    uCC = 0;
    D0 = 0;
    D4 = 0;
    D8 = 0;
    DC = 0;
    uE0 = 0;
    uE4 = 0;
    uF0 = 0;
    uEC = 0;
    u164 = 0;
    u16C = 0;
    u168 = 0;
    memset(a64, 0, 0x14);
    iadll20 = 0;
    res17C = 0;
}

// ---- 800CEA98: TOOvector<void**,Ul,0>::~TOOvector (deleting when the flag is > 0) ---------------------------------
template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

// ---- 800CEAFC: TOOvector<void**,Ul,0>::SetMaxSize(n): resize the table to n entries -------------------------------
template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != maxSize) {
        if (count > n) {
            count = n;
        }
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) {
            return 0;
        }
        data = p;
        maxSize = n;
    }
    return 1;
}

// ---- 800CEB7C: SCR::~SCR() ----------------------------------------------------------------------------------
// NONMATCHING: 87.2% logic exact; only the vptr store at the top is extra. Diagnosis: CW omits the dtor vptr store only
// when the dtor body is EMPTY (verified: real TOOvector member + empty body drops it). The target's guarded
// fn_80025044(this+0xF4, 0) (null check + flag 0, member dtors get -1 and no check) is the compiler-generated call of a
// BASE-class dtor at offset 0xF4 (SCR : <polymorphic base 0..0xF4>, <array class 0x6C>). It can only match once
// fn_80025044 carries its real C++ dtor name (a lead rename); until then the explicit calls below keep the exact logic.
SCR::~SCR() {
    ((TOOvector<void**, unsigned long, 0>*)vec170raw)->~TOOvector();
    if (aF4 != 0) fn_80025044(aF4, 0);
}

// ---- 800CEBF0: SCR::po_GetNewSCRInstance(OBJ*, MDF*) --------------------------------------------------------
// NONMATCHING: 97.7% branch layout of the m == 0 test (target has beq + b)
SCR* SCR::po_GetNewSCRInstance(OBJ* o, MDF* m) {
    MEM_M_PushExt(1);
    SCR* s = (SCR*)m;
    if (m != 0) {
    } else {
        s = (SCR*)SCR_HeapAlloc(0x180);
        s = new (s) SCR();
        SCR_IADll* ia = (SCR_IADll*)SCR_HeapAlloc(0x10);
        if (ia != 0) {
            ia = (SCR_IADll*)__ct__9SCR_IADllFv(ia);
        }
        s->iadll20 = ia;
        s->iadll20->Init(s);
    }
    s->owner18 = o;
    MEM_M_PopExt();
    return s;
}

// ---- 800CECAC: SCR::po_GetNewInstance(OBJ*, MDF*) -----------------------------------------------------------
SCR* SCR::po_GetNewInstance(OBJ* o, MDF* m) {
    return po_GetNewSCRInstance(o, m);
}

// ---- 800CECB8: byte offset of an element in the var buffer (flag selects the base word) ----------------------------
extern "C" unsigned long fn_800CECB8(SCR_tt_Var_* v, SCR_tt_DescElem_* e) {
    if (e->flags & 0x20) {
        return e->off;
    }
    if (e->flags & 0x10) {
        return e->off;
    }
    if (e->flags & 0x40) {
        return e->off;
    }
    return e->off + (v->f04 - v->f08);
}

// ---- 800CED10: byte offset relative to the variable block base (flag selects the base word) -----------------------
extern "C" unsigned long fn_800CED10(SCR_tt_Var_* v, SCR_tt_DescElem_* e) {
    if (e->flags & 0x10) {
        return e->off - v->f0C;
    }
    if (e->flags & 0x20) {
        return e->off - v->f04;
    }
    if (e->flags & 0x40) {
        return e->off - v->f04;
    }
    return e->off - v->f08;
}

// ---- 800CED78: SCR_DuplicateInVars(SCR_tt_Var_*, unsigned char* base): register the references of the copy --------
#define SCR_ELEM(k) ((SCR_tt_DescElem_*)((char*)v->elems + (k)))
// NONMATCHING: 97.8% register allocation of the loop counters (logic verified)
void SCR_DuplicateInVars(SCR_tt_Var_* v, unsigned char* base) {
    unsigned long i = 0;
    unsigned long eo = 0;
    for (; i < v->count; i++, eo += 0x2C) {
        if (SCR_ELEM(eo)->tag == 0x2F0000) {
            unsigned char* dst = base + SCR_ELEM(eo)->off;
            if (SCR_ELEM(eo)->sub != 0) {
                unsigned long j = 0;
                for (; j < SCR_ELEM(eo)->size / SCR_ELEM(eo)->sub->stride; j++) {
                    SCR_DuplicateInVars(SCR_ELEM(eo)->sub, dst + j * SCR_ELEM(eo)->sub->stride);
                }
            }
        } else if (SCR_ELEM(eo)->tag == 0x210000 || SCR_ELEM(eo)->tag == 0x370000 ||
                   SCR_ELEM(eo)->tag == 0x4A0000 || SCR_ELEM(eo)->tag == 0x4C0000 ||
                   SCR_ELEM(eo)->tag == 0x690000) {
            void** p = (void**)(base + SCR_ELEM(eo)->off);
            unsigned long j = 0;
            for (; j < (SCR_ELEM(eo)->size >> 2); j++) {
                if (p[j] != 0) {
                    LOA_AddRefToAddress(p[j], 1);
                }
            }
        }
    }
}
#undef SCR_ELEM

// ---- 800CEEB4: SCR_DuplicateDescVars(SCR_tt_Var_*): deep copy of a variable descriptor -------------------------------
// NONMATCHING: 99.8% register allocation of the blob size
SCR_tt_Var_* SCR_DuplicateDescVars(SCR_tt_Var_* src) {
    if (src == 0) {
        return 0;
    }
    SCR_tt_Var_* d = (SCR_tt_Var_*)fn_800400DC(lbl_804A807C, 0x28, 1);
    memcpy(d, src, 0x28);
    if (d->blobSize != 0) {
        d->blob = (unsigned char*)SCR_HeapAlloc(d->blobSize);
        memcpy(d->blob, src->blob, d->blobSize);
    }
    d->elems = (SCR_tt_DescElem_*)SCR_HeapAlloc(d->count * 0x2C);
    for (unsigned long i = 0; i < d->count; i++) {
        memcpy(&d->elems[i], &src->elems[i], 0x2C);
        if (d->elems[i].tag == 0x2F0000) {
            d->elems[i].sub = SCR_DuplicateDescVars(src->elems[i].sub);
        }
        if (d->elems[i].name != 0) {
            unsigned long n = fn_8003C0FC(d->elems[i].name) + 1;
            d->elems[i].name = (char*)SCR_HeapAlloc(n);
            fn_8003C134(d->elems[i].name, src->elems[i].name);
        }
    }
    return d;
}

// ---- 800CF038: SCR::pt_DuplicateVars(SCR_tt_Var_*) ------------------------------------------------------------
SCR_tt_Var_* SCR::pt_DuplicateVars(SCR_tt_Var_* v) {
    if (v == 0) {
        return 0;
    }
    SCR_tt_Var_* r = SCR_DuplicateDescVars(v);
    SCR_DuplicateInVars(r, r->blob);
    return r;
}

// ---- 800CF084: SCR::po_Duplicate(OBJ*, unsigned long, MDF*): clone the script instance -----------------------------
// NONMATCHING: 96.2% register allocation of the accumulators and the list pointer (logic verified)
SCR* SCR::po_Duplicate(OBJ* o, unsigned long flags, MDF* m) {
    SCR* n = v25(o, m);
    n->ds = ds;
    LOA_AddRefToAddress(ds, 1);
    n->vars = pt_DuplicateVars(vars);
    n->D0 = D0;
    n->D4 = D4;
    unsigned long sz0 = 0;
    unsigned long sz4 = 0;
    for (SCR_DS_* nd = ds; nd != 0; nd = nd->next) {
        if (nd->m != 0) {
            sz0 += nd->m->f1C;
            sz4 += nd->m->f18;
        }
    }
    n->D0 = 0;
    n->D4 = 0;
    if (sz0 != 0) {
        n->D0 = SCR_HeapAlloc(sz0);
        memcpy(n->D0, D0, sz0);
    }
    if (sz4 != 0) {
        n->D4 = fn_800400DC(lbl_804A807C, sz4, 1);
        memset(n->D4, 0, sz4);
    }
    n->D8 = D8;
    n->DC = DC;
    if (D8 != 0) {
        unsigned long total = 0;
        for (SCR_DS_* nd = ds; nd != 0; nd = nd->next) {
            total += nd->n3C;
        }
        unsigned long bytes = total * 4;
        n->D8 = (void**)SCR_HeapAlloc(bytes);
        n->DC = (void**)fn_800400DC(lbl_804A807C, bytes, 1);
        memcpy(n->D8, D8, bytes);
        memcpy(n->DC, DC, bytes);
        fn_800258C0(n->aF4, 4, total, 1);
        unsigned long idx = 0;
        for (SCR_DS_* nd = ds; nd != 0; nd = nd->next) {
            for (unsigned long j = 0; j < nd->cnt; j++) {
                SCR_DSEnt_* e = nd->arr[j];
                if (e != 0 && e->y != 0 && e->y->size != 0) {
                    n->D8[idx] = 0;
                    n->DC[idx] = 0;
                    fn_80025B18(n->aF4, e, &idx);
                    n->D8[idx] = SCR_HeapAlloc(e->y->size);
                    n->DC[idx] = fn_800400DC(lbl_804A807C, e->y->size, 1);
                    memcpy(n->D8[idx], D8[idx], e->y->size);
                    memset(n->DC[idx], 0, e->y->size);
                    idx = idx + 1;
                }
            }
        }
    } else {
        fn_800258C0(n->aF4, 4, 0, 0);
    }
    n->res17C = 0;
    if (fn_80165678() != 0) {
        void* (*cb)(SCR*) = n->ds->cb440;
        if (cb != 0) {
            n->res17C = cb(n);
        }
    }
    fn_8012107C(this, o, n, flags);
    return n;
}

// ---- 800CF3F4: SCR::GetModelVarAdress(unsigned long id, unsigned long) ---------------------------------------------
unsigned long SCR::GetModelVarAdress(unsigned long id, unsigned long) {
    for (SCR_DS_* nd = ds; nd != 0; nd = nd->next) {
        SCR_DSM_* m = nd->m;
        if (m != 0 && m->f20 != 0 && m->f0C <= id) {
            return m->f20 + id - m->f0C;
        }
    }
    return 0;
}

// ---- 800CF440: SCR::b_CreateUniverseInstance(unsigned long) --------------------------------------------------------
long SCR::b_CreateUniverseInstance(unsigned long id) {
    if (id == 0) {
        return 1;
    }
    ds = 0;
    memset(a28, 0, 0x14);
    memset(a3C, 0, 0x14);
    vars = 0;
    uCC = 0;
    D0 = 0;
    D4 = 0;
    D8 = 0;
    DC = 0;
    fn_800312A4(id, (void**)&ds, &SCR::p_Callback_LoadModel, 0, 0);
    LOA_Resolve(lbl_8054DD80, 0);
    v52();
    v4();
    h0A = 0;
    return 1;
}

// ---- 800CF514: SCR::DestroyFunction(SCR_tt_Function_*) ------------------------------------------------------------
void SCR::DestroyFunction(SCR_tt_Function_* f) {
    if (f == 0) {
        return;
    }
    if (fn_80031E0C(f) == 0) {
        return;
    }
    DestroyVars(f->vars);
    if (f->p4 != 0) {
        fn_800403C4(lbl_804A807C, f->p4);
    }
    fn_800403C4(lbl_804A807C, f);
}
