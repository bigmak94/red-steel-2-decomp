// Script API: SCR destroy / reinit walkers and TOOvector helpers, main.dol 0x800CF580-0x800D0B2C (packet D0436).
#include "LyN/lyn.h"

struct SCR;
struct SCR_tt_Var_;
struct SCR_tt_DescElem_;
struct MTH_tt_Curve;
struct K3D_texture;

extern char lbl_804A807C[0x480];                  // engine heap
extern unsigned char lbl_8054D158;                // script destroy depth counter (byte)

extern "C" long fn_80031E0C(void* p);             // validity check, returns non-zero when the block is live
extern "C" void fn_800403C4(void* heap, void* p); // heap free
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // heap realloc
extern "C" unsigned long fn_800CED10(SCR_tt_Var_* v, SCR_tt_DescElem_* e); // byte offset of an element in the var buffer
extern "C" void fn_80193BA8(void* p);
extern "C" void fn_80120F5C(void* self, long a, long b);
extern "C" void fn_80025120(void* p);
extern "C" void fn_801A6498(void* p);
extern "C" void SCR2CPP_DestroyModel();
extern "C" void fn_801210A4(void* p);
extern "C" void fn_800D09A8(SCR* s, unsigned long x);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memset_generic(void* p, long c, unsigned long n);
extern unsigned long lbl_8054DE30;
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

void DestroyInsideVars(SCR_tt_Var_* v, unsigned char* buf);
void DestroyDescVars(SCR_tt_Var_* v);
void MTH_CurveDestroyFile(MTH_tt_Curve* c);

// script variable block: count + element descriptor table, byte buffer at +0x20
struct SCR_tt_Var_ {
    unsigned long count;             // +0x00
    unsigned long f4;                // +0x04 (base of the source window)
    unsigned long f8;                // +0x08
    char pad0C[4];
    unsigned long stride;            // +0x10 (stride of a sub-descriptor)
    char pad14[4];
    unsigned long f18;               // +0x18
    char pad1C[4];
    unsigned char* buf;              // +0x20
    SCR_tt_DescElem_* elems;         // +0x24
};

// element descriptor: 0x2C bytes
struct SCR_tt_DescElem_ {
    unsigned long tag;               // +0x00
    char pad4[4];
    unsigned long off;               // +0x08
    unsigned long size;              // +0x0C
    char pad10[0x0C];
    void* p1C;                       // +0x1C (freed by DestroyDescVars)
    unsigned short h20;              // +0x20 (bit 0x200: copied by fn_800D0AC0)
    unsigned char b22;               // +0x22 (flags)
    unsigned char b23;               // +0x23
    char pad24[4];
    SCR_tt_Var_* sub;                // +0x28
};

struct K3D_texture {
    static void DestroyJpeg(void* p);
    static void DestroyTga(void* p);
};

struct SCR_tt_Model_;
struct SCR_tt_Function_;
struct MDF {
    void ChangeControlRender(unsigned long a);
    void CallCallback(unsigned long id, void* p);
};
struct ViD {
    void DelCallback(MDF* m);
};
struct SCR_IADll {
    void ReInit(SCR* s);
};
struct SCR_RefObj_ { char pad0[0xA]; unsigned short h0a; char pad0c[0x10]; unsigned long w1c; };
struct SCR_RefElem18_ {          // 0x18 bytes, array at this->+0xE0 (count at +0xE4)
    unsigned long w0;            // +0x00 flags
    SCR_RefObj_* p4;             // +0x04
    unsigned long w8;            // +0x08 (copied from p4->+0x1C)
    float f12;                   // +0x0C
    char pad10[8];
};
extern void* lbl_8054DD84;                       // the ViD manager object (its +0x77A0 word gates the callbacks)
struct ViD_Mgr_ { char pad[0x77A0]; unsigned long f77a0; };

// TOOvector {data, count, maxSize}: 12 bytes (layout as in CFG_800317FC.cpp)
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    int SetMaxSize(U n);
};
struct SCR {
    static void DestroyProcList(struct SCR_tt_ProcedureList_* l);
    static void DestroyDataSetList(struct SCR_tt_DataSetList_* l);
    static void DestroyRuleList(struct SCR_tt_RuleList_* l);
    static void DestroyVars(SCR_tt_Var_* v);
    static void DestroyAutoVars(struct SCR_tt_AutoVar_* v);
    static void DestroyModel(struct SCR_tt_Model_* m);
    static void DestroyFunction(struct SCR_tt_Function_* f);
    void DestroyCommon();
    void TaskDestroyAll();
    void ReinitByFlagBuf(unsigned long x, SCR_tt_Var_* v, void* a, void* b, unsigned long c, unsigned long d);
    virtual void VirtualStep(unsigned long a);
    void Destroy(unsigned long a, unsigned long b);
    void ChangeControlApply(unsigned long a, unsigned long b);
    void ChangeControlRender(unsigned long a);

    char pad0[0x1C];
    void* f20;
    SCR_tt_Model_* f24;                          // root model
    char pad28[0xA0];
    SCR_tt_Var_* f_c8;
    struct SCR_tt_AutoVar_* f_cc;
    void* f_d0;
    void* f_d4;
    void** f_d8;
    void** f_dc;
    void* f_e0;
    unsigned long f_e4;
    unsigned long f_e8;
    void* f_ec;
    unsigned long f_f0;
    char f_f4[0x7C];
    TOOvector<void**, unsigned long, 0> f170;
    void* f17c;
};

struct SCR_tt_Model_;
struct SCR_tt_Function_;
void SCR_VirtualKillCache(SCR_tt_Model_* m);

extern TOOvector<SCR_tt_Model_*, unsigned long, 0> lbl_804B292C;   // model registry
extern "C" int fn_800D08A8(TOOvector<void**, unsigned long, 0>* v, void** item);
extern "C" void fn_800D0968(TOOvector<void**, unsigned long, 0>* v, unsigned long n);

// model: the sub-model, function / procedure / rule / data-set / var tables (count, array) and the var block
struct SCR_tt_Model_ {
    SCR_tt_Model_* child;            // +0x00
    char pad4[0x14];
    void** functions;                // +0x18
    unsigned long nFunctions;        // +0x1C
    void** procs;                    // +0x20
    unsigned long nProcs;            // +0x24
    void** rules;                    // +0x28
    unsigned long nRules;            // +0x2C
    SCR_tt_Var_* vars;               // +0x30
    char pad34[0x10];
    unsigned long nDataSets;         // +0x44
    void** dataSets;                 // +0x48
};

// procedure list: count at +4 (u16), entries (0x14 stride) at +8, two pointers at +0x10 and +0x14
struct SCR_tt_ProcEntry_ {
    SCR_tt_Var_* vars;               // +0x00
    void* p4;                        // +0x04
    unsigned long f8;                // +0x08
    void* pC;                        // +0x0C
    unsigned long f10;               // +0x10
};
struct SCR_tt_ProcedureList_ {
    SCR_tt_Var_* vars;               // +0x00
    unsigned short count;            // +0x04
    char pad6[2];
    SCR_tt_ProcEntry_* entries;      // +0x08
    unsigned long f0C;               // +0x0C
    void** p10;                      // +0x10
    void** p14;                      // +0x14
};

// data set list: count (u32) at +0, entries (0x10 stride) at +4
struct SCR_tt_DataSetBuf_ {
    char pad0[4];
    void* b4;                        // +0x04 (reallocated to 0)
    unsigned long b8;                // +0x08 (cleared)
    void* bC;                        // +0x0C (cleared)
    unsigned long b10;               // +0x10
    unsigned long b14;               // +0x14
    unsigned long b18;               // +0x18
};
struct SCR_tt_DataSetEntry_ {
    void* p0;                        // +0x00 (freed)
    void* p4;                        // +0x04 (freed)
    SCR_tt_Var_* vars;               // +0x08
    SCR_tt_DataSetBuf_* buf;         // +0x0C
};
struct SCR_tt_DataSetList_ {
    unsigned long count;             // +0x00
    SCR_tt_DataSetEntry_* entries;   // +0x04
};

// rule list: count (u16) at +0, entries (0x34 stride) at +4, second table (0x14 stride, count u32 at +0x10) at +0xC
struct SCR_tt_RuleEntry_ {
    SCR_tt_Var_* vars;               // +0x00
    void* p4;                        // +0x04 (freed)
    char pad8[0x0C];
    void* p14;                       // +0x14 (freed)
    void* p18;                       // +0x18 (freed)
    void* p1C;                       // +0x1C (freed)
    char pad20[0x14];
};
struct SCR_tt_RuleEntry2_ {
    unsigned long f0;
    void* p4;                        // +0x04 (freed)
    char pad8[0x0C];
};
struct SCR_tt_RuleList_ {
    unsigned short count;            // +0x00
    char pad2[2];
    SCR_tt_RuleEntry_* entries;      // +0x04
    char pad8[4];
    SCR_tt_RuleEntry2_* entries2;    // +0x0C
    unsigned long count2;            // +0x10
};

// ---- SCR::DestroyProcList (0x800CF580) ----
void SCR::DestroyProcList(SCR_tt_ProcedureList_* l) {
    if (!l) return;
    if (!fn_80031E0C(l)) return;
    lbl_8054D158++;
    SCR::DestroyVars(l->vars);
    for (unsigned long i = 0; i < l->count; i++) {
        SCR::DestroyVars(l->entries[i].vars);
        fn_800403C4(lbl_804A807C, l->entries[i].pC);
        fn_800403C4(lbl_804A807C, l->entries[i].p4);
    }
    fn_800403C4(lbl_804A807C, l->entries);
    if (l->p14) {
        fn_800403C4(lbl_804A807C, *l->p14);
        fn_800403C4(lbl_804A807C, *l->p10);
        fn_800403C4(lbl_804A807C, l->p14);
        fn_800403C4(lbl_804A807C, l->p10);
    }
    fn_800403C4(lbl_804A807C, l);
}

// ---- SCR::DestroyDataSetList (0x800CF688) ----
void SCR::DestroyDataSetList(SCR_tt_DataSetList_* l) {
    if (!l) return;
    if (!fn_80031E0C(l)) return;
    for (unsigned long i = 0; i < l->count; i++) {
        SCR_tt_DataSetBuf_* b = l->entries[i].buf;
        if (b) {
            if (b->bC) {
                if (b->b8) b->b8 = 0;
                b->b4 = fn_800404E8(lbl_804A807C, b->b4, 0);
                b->bC = 0;
            }
            b->b4 = 0;
            b->b14 = 0;
            b->b18 = 0;
            b->b10 = 0;
            fn_800403C4(lbl_804A807C, l->entries[i].buf);
        }
        fn_800403C4(lbl_804A807C, l->entries[i].p4);
        fn_800403C4(lbl_804A807C, l->entries[i].p0);
        SCR::DestroyVars(l->entries[i].vars);
    }
    fn_800403C4(lbl_804A807C, l->entries);
    fn_800403C4(lbl_804A807C, l);
}

// ---- SCR::DestroyRuleList (0x800CF7BC) ----
void SCR::DestroyRuleList(SCR_tt_RuleList_* l) {
    if (!l) return;
    if (!fn_80031E0C(l)) return;
    for (unsigned long i = 0; i < l->count; i++) {
        SCR::DestroyVars(l->entries[i].vars);
        fn_800403C4(lbl_804A807C, l->entries[i].p4);
        fn_800403C4(lbl_804A807C, l->entries[i].p14);
        fn_800403C4(lbl_804A807C, l->entries[i].p18);
        fn_800403C4(lbl_804A807C, l->entries[i].p1C);
    }
    fn_800403C4(lbl_804A807C, l->entries);
    for (unsigned long i = 0; i < l->count2; i++) {
        fn_800403C4(lbl_804A807C, l->entries2[i].p4);
    }
    fn_800403C4(lbl_804A807C, l->entries2);
    fn_800403C4(lbl_804A807C, l);
}

// ---- DestroyInsideVars (0x800CF8D8) ----
// NONMATCHING: 99.8% register allocation of the sub-descriptor loop counter (logic verified)
void DestroyInsideVars(SCR_tt_Var_* v, unsigned char* buf) {
    if (!buf) return;
    for (unsigned long i = 0; i < v->count; i++) {
        unsigned char* p = buf + fn_800CED10(v, &v->elems[i]);
        if (v->elems[i].tag == 0x4D0000) {
            if (*(void**)(p + 0x0C)) {
                fn_800403C4(lbl_804A807C, *(void**)(p + 0x0C));
                *(void**)(p + 0x0C) = 0;
            }
        }
        if (v->elems[i].tag == 0x2F0000 && v->elems[i].sub) {
            for (unsigned long j = 0; j < v->elems[i].size / v->elems[i].sub->stride; j++) {
                DestroyInsideVars(v->elems[i].sub, p + j * v->elems[i].sub->stride);
            }
        }
        if (v->elems[i].tag == 0x210000) {
            for (unsigned long k = 0; k < (v->elems[i].size >> 2); k++) {
                if (((MTH_tt_Curve**)p)[k]) MTH_CurveDestroyFile(((MTH_tt_Curve**)p)[k]);
            }
        }
        if (v->elems[i].tag == 0x690000) {
            for (unsigned long k = 0; k < (v->elems[i].size >> 2); k++) {
                if (((void**)p)[k]) K3D_texture::DestroyJpeg(((void**)p)[k]);
            }
        }
        if (v->elems[i].tag == 0x4C0000) {
            for (unsigned long k = 0; k < (v->elems[i].size >> 2); k++) {
                if (((void**)p)[k]) K3D_texture::DestroyTga(((void**)p)[k]);
            }
        }
        if (v->elems[i].tag == 0x370000 || v->elems[i].tag == 0x4A0000) {
            for (unsigned long k = 0; k < (v->elems[i].size >> 2); k++) {
                if (((void**)p)[k]) fn_80193BA8(((void**)p)[k]);
            }
        }
    }
}

// ---- DestroyDescVars (0x800CFB14) ----
void DestroyDescVars(SCR_tt_Var_* v) {
    if (!v) return;
    for (unsigned long i = 0; i < v->count; i++) {
        if (v->elems[i].sub) DestroyDescVars(v->elems[i].sub);
        if (v->elems[i].p1C) fn_800403C4(lbl_804A807C, v->elems[i].p1C);
    }
    fn_800403C4(lbl_804A807C, v->buf);
    fn_800403C4(lbl_804A807C, v->elems);
    fn_800403C4(lbl_804A807C, v);
}

// ---- SCR::DestroyVars (0x800CFBC4) ----
void SCR::DestroyVars(SCR_tt_Var_* v) {
    if (!v) return;
    DestroyInsideVars(v, v->buf);
    DestroyDescVars(v);
}

// ---- SCR::DestroyAutoVars (0x800CFC04) ----
struct SCR_tt_AutoVarEntry_ {        // 0x0C bytes
    unsigned long tag;               // +0x00
    unsigned long off;               // +0x04 (offset in the buffer)
    unsigned long size;              // +0x08 (bytes)
};
struct SCR_tt_AutoVar_ {
    unsigned long count;             // +0x00
    unsigned char* buf;              // +0x04
    SCR_tt_AutoVarEntry_* entries;   // +0x08
};

// NONMATCHING: 98.3% register allocation (a dead cmp/beq on the buffer pointer is not reproduced)
void SCR::DestroyAutoVars(SCR_tt_AutoVar_* v) {
    if (!v) return;
    unsigned char* buf = v->buf;
    for (unsigned long i = 0; i < v->count; i++) {
        SCR_tt_AutoVarEntry_* e = &v->entries[i];
        unsigned char* p = buf + e->off;
        switch (e->tag) {
        case 0x210000:
            for (unsigned long k = 0; k < (e->size >> 2); k++) {
                if (((MTH_tt_Curve**)p)[k]) MTH_CurveDestroyFile(((MTH_tt_Curve**)p)[k]);
            }
            break;
        case 0x690000:
            for (unsigned long k = 0; k < (e->size >> 2); k++) {
                if (((void**)p)[k]) K3D_texture::DestroyJpeg(((void**)p)[k]);
            }
            break;
        case 0x4C0000:
            for (unsigned long k = 0; k < (e->size >> 2); k++) {
                if (((void**)p)[k]) K3D_texture::DestroyTga(((void**)p)[k]);
            }
            break;
        case 0x370000:
        case 0x4A0000:
            for (unsigned long k = 0; k < (e->size >> 2); k++) {
                if (((void**)p)[k]) fn_80193BA8(((void**)p)[k]);
            }
            break;
        }
    }
    fn_800403C4(lbl_804A807C, v->buf);
    fn_800403C4(lbl_804A807C, v->entries);
    fn_800403C4(lbl_804A807C, v);
}

// ---- SCR::DestroyModel (0x800CFDB4) ----
// NONMATCHING: 96.8% register allocation in the model registry search and swap-remove
void SCR::DestroyModel(SCR_tt_Model_* m) {
    if (!m) return;
    if (!fn_80031E0C(m)) return;
    long idx = -1;
    SCR_tt_Model_** begin = lbl_804B292C.data;
    SCR_tt_Model_** end = begin + lbl_804B292C.count;
    for (SCR_tt_Model_** p = begin; p < end; p++) {
        if (*p == m) {
            idx = p - begin;
            break;
        }
    }
    if ((unsigned long)idx != lbl_804B292C.count - 1) {
        memcpy(lbl_804B292C.data + idx, lbl_804B292C.data + (lbl_804B292C.count - 1), 4);
    }
    unsigned long n = lbl_804B292C.count - 1;
    if (n > lbl_804B292C.maxSize) lbl_804B292C.SetMaxSize(n);
    lbl_804B292C.count = n;
    SCR_VirtualKillCache(m);
    if (m->child) DestroyModel(m->child);
    for (unsigned long i = 0; i < m->nFunctions; i++) DestroyFunction((SCR_tt_Function_*)m->functions[i]);
    fn_800403C4(lbl_804A807C, m->functions);
    for (unsigned long i = 0; i < m->nProcs; i++) DestroyProcList((SCR_tt_ProcedureList_*)m->procs[i]);
    fn_800403C4(lbl_804A807C, m->procs);
    for (unsigned long i = 0; i < m->nRules; i++) DestroyRuleList((SCR_tt_RuleList_*)m->rules[i]);
    fn_800403C4(lbl_804A807C, m->rules);
    for (unsigned long i = 0; i < m->nDataSets; i++) DestroyDataSetList((SCR_tt_DataSetList_*)m->dataSets[i]);
    fn_800403C4(lbl_804A807C, m->dataSets);
    DestroyVars(m->vars);
    fn_800403C4(lbl_804A807C, m);
}

// ---- SCR::DestroyCommon (0x800CFFC4): tears down the instance (root model, vars, callbacks) ----
// NONMATCHING: 99.4% register allocation in the list-clear loops (logic verified)
void SCR::DestroyCommon() {
    fn_80120F5C(this, 1, 0);
    if (!f24) return;
    for (unsigned long i = 0; i < f170.count; i++) {
        if (*(void**)((void**)f170.data)[i]) fn_800403C4(lbl_804A807C, *(void**)((void**)f170.data)[i]);
    }
    f170.SetMaxSize(0);
    f170.data = 0;
    if (f20) fn_800403C4(lbl_804A807C, f20);
    f20 = 0;
    if (f_c8) DestroyVars(f_c8);
    if (f_cc) DestroyAutoVars(f_cc);
    SCR_tt_Model_* m = f24;
    if (m && f_dc && f_d8) {
        unsigned long idx = 0;
        for (; m; m = m->child) {
            for (unsigned long j = 0; j < m->nProcs; j++) {
                void** p = (void**)m->procs[j];
                if (p && *p && ((unsigned long*)*p)[4]) {
                    fn_800403C4(lbl_804A807C, f_d8[idx]);
                    fn_800403C4(lbl_804A807C, f_dc[idx]);
                    idx++;
                }
            }
        }
    }
    fn_800403C4(lbl_804A807C, f_d0);
    fn_800403C4(lbl_804A807C, f_d4);
    fn_800403C4(lbl_804A807C, f_d8);
    fn_800403C4(lbl_804A807C, f_dc);
    fn_800403C4(lbl_804A807C, f_e0);
    fn_800403C4(lbl_804A807C, f_ec);
    TaskDestroyAll();
    fn_80025120(f_f4);
    ((ViD*)lbl_8054DD84)->DelCallback((MDF*)this);
    if (f17c) {
        SCR2CPP_DestroyModel();
        f17c = 0;
    }
    if (f20) fn_801A6498(f20);
    if (f24) DestroyModel(f24);
    f24 = 0;
}

// ---- SCR::Destroy (0x800D01F0) ----
// NONMATCHING: 99.9% register allocation of the vtable call block
void SCR::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        DestroyCommon();
        fn_80120F5C(this, a, b);
        if (f20) {
            fn_800403C4(lbl_804A807C, f20);
            f20 = 0;
        }
    }
    if (a && this) VirtualStep(1);
}

// ---- unnamed status function (0x800D0284) ----
extern "C" unsigned long fn_800D0284(unsigned long* pc) {
    return 3;
}

// ---- fn_800D028C (0x800D028C): SCR reinit (R4: SCR::Reinit, not renamed yet) ----
// NONMATCHING: 98.2% register allocation of the loop offsets (r3/r4/r5 vs ours); logic verified against the asm
extern "C" void fn_800D028C(SCR* self) {
    fn_801210A4(self);
    ((ViD*)lbl_8054DD84)->DelCallback((MDF*)self);
    if (!self->f24) return;
    memcpy((char*)self + 0x28, (char*)self->f24 + 4, 0x14);
    memset((char*)self + 0x50, 0, 0x14);
    memset((char*)self + 0x64, 0, 0x14);
    memset((char*)self + 0x78, 0, 0x14);
    memset((char*)self + 0x8C, 0, 0x14);
    memset((char*)self + 0xA0, 0, 0x14);
    memset((char*)self + 0xB4, 0, 0x14);
    unsigned long off;
    off = 0;
    for (unsigned long i = 0; i < 5; i++) {
        char* q = (char*)self + off;
        if (*(void**)(q + 0x28)) {
            *(unsigned long*)(q + 0x3C) = ((unsigned long*)*(void**)(q + 0x28))[1];
        }
        off += 4;
    }
    fn_800D09A8(self, 0);
    unsigned long i2 = 0;
    off = 0;
    for (; i2 < self->f_e4; i2++) {
        ((SCR_RefElem18_*)((char*)self->f_e0 + off))->w8 = ((SCR_RefElem18_*)((char*)self->f_e0 + off))->p4->w1c;
        ((SCR_RefElem18_*)((char*)self->f_e0 + off))->f12 = 0.0f;
        ((SCR_RefElem18_*)((char*)self->f_e0 + off))->w0 = 0;
        if (((SCR_RefElem18_*)((char*)self->f_e0 + off))->p4->h0a & 1) ((SCR_RefElem18_*)((char*)self->f_e0 + off))->w0 |= 2;
        off += 0x18;
    }
    off = 0;
    for (unsigned long j = 0; j < self->f_f0; j++) {
        *(long*)((char*)self->f_ec + off + 4) = -1;
        off += 8;
    }
    self->TaskDestroyAll();
    lbl_8054DE30 = 0;
    memset((char*)self + 0x110, 0, 0x10);
    memset((char*)self + 0x120, 0, 0x10);
    memset((char*)self + 0x130, 0, 0x30);
    if (self->f20) ((SCR_IADll*)self->f20)->ReInit(self);
}

// ---- SCR::ChangeControlApply (0x800D0474) ----
// NONMATCHING: 99.0% register allocation of the two callback calls (logic verified)
void SCR::ChangeControlApply(unsigned long a, unsigned long b) {
    if (((ViD_Mgr_*)lbl_8054DD84)->f77a0 == 0) return;
    if (b) {
        ((MDF*)this)->CallCallback(0x14FFFF, 0);
    } else {
        ((MDF*)this)->CallCallback(0x15FFFF, 0);
    }
}

// ---- SCR::ChangeControlRender (0x800D04B0) ----
void SCR::ChangeControlRender(unsigned long a) {
    ((MDF*)this)->ChangeControlRender(a);
    if (((ViD_Mgr_*)lbl_8054DD84)->f77a0) {
        if (a) {
            ((MDF*)this)->CallCallback(0x16FFFF, 0);
        } else {
            ((MDF*)this)->CallCallback(0x17FFFF, 0);
        }
    }
}

// ---- SCR::ReinitByFlagBuf (0x800D0524): per-element copy / clear of a var block between two buffers ----
struct SCR_tt_StrBlock_ {
    unsigned long w0;                // +0x00
    unsigned long w4;                // +0x04
    unsigned long size;              // +0x08
    void* p;                         // +0x0C
};

// NONMATCHING: 96.2% register allocation (saves 18 GPRs, target 16) and one extra pointer induction in the 0x64 loop; logic verified against the asm (copy, clear, sub-descriptor recursion)
void SCR::ReinitByFlagBuf(unsigned long x, SCR_tt_Var_* var, void* a, void* b, unsigned long c, unsigned long d) {
    unsigned long sel = (unsigned char)d & 0x40;
    for (unsigned long m = 0; m < var->count; m++) {
        unsigned char flags = (unsigned char)(d | var->elems[m].b22);
        if (flags & 0x10) continue;
        unsigned char* dst;
        unsigned char* src;
        if (flags & 0x20) {
            dst = (unsigned char*)a + var->elems[m].off;
            src = dst;
        } else if (flags & 0x40) {
            dst = (unsigned char*)(sel ? b : a) + var->elems[m].off;
            if (var->buf) src = (unsigned char*)((unsigned long)var->buf + var->elems[m].off - var->f4);
            else src = 0;
        } else {
            dst = (unsigned char*)b + var->elems[m].off;
            src = (unsigned char*)((unsigned long)a + var->elems[m].off) + (var->f4 - var->f8);
        }
        if (src) {
            if (var->elems[m].tag == 0x2F0000) {
                if (!var->elems[m].sub || !var->elems[m].sub->stride) continue;
                for (unsigned long k = 0; k < var->elems[m].size / var->elems[m].sub->stride; k++) {
                    ReinitByFlagBuf(x, var->elems[m].sub, src + k * var->elems[m].sub->stride, dst + k * var->elems[m].sub->stride, var->elems[m].size, flags);
                }
                continue;
            }
            if (var->elems[m].tag == 0x640000) {
                unsigned long o = 0;
                for (unsigned long k = 0; k < var->elems[m].size / 8; k++, o += 8) {
                    if (x == 0 || (var->elems[m].h20 & 0x200)) {
                        void** slot = (void**)(dst + o);
                        if (*slot) {
                            fn_800403C4(lbl_804A807C, *slot);
                            *slot = 0;
                        }
                    }
                    void* tmp = dst + o;
                    fn_800D08A8(&f170, (void**)&tmp);
                }
                continue;
            }
            if (var->elems[m].tag == 0x6A0000) {
                unsigned long o = 0;
                for (unsigned long k = 0; k < var->elems[m].size / 12; k++, o += 12) {
                    if (x == 0 || (var->elems[m].h20 & 0x200)) {
                        void** slot = (void**)(dst + o);
                        if (slot[0]) {
                            fn_800403C4(lbl_804A807C, slot[0]);
                            slot[0] = 0;
                            slot[1] = 0;
                        }
                    }
                    void* tmp = dst + o;
                    fn_800D08A8(&f170, (void**)&tmp);
                }
                continue;
            }
            if (var->elems[m].tag == 0x4D0000) {
                if (flags & 0x20) continue;
                SCR_tt_StrBlock_* D = (SCR_tt_StrBlock_*)dst;
                SCR_tt_StrBlock_* S = (SCR_tt_StrBlock_*)src;
                if (x == 0 || (var->elems[m].h20 & 0x200)) {
                    D->w4 = S->w4;
                    D->w0 = S->w0;
                    D->p = fn_800404E8(lbl_804A807C, D->p, S->size);
                    memcpy(D->p, S->p, S->size);
                } else {
                    D->w4 = 0;
                    D->w0 = 0;
                    fn_800403C4(lbl_804A807C, D->p);
                    D->p = 0;
                }
                continue;
            }
            if (x && !(var->elems[m].h20 & 0x200)) continue;
            if (flags & 0x20) continue;
            memcpy(dst, src, var->elems[m].size);
        } else {
            if (x && !(var->elems[m].h20 & 0x200)) continue;
            if (flags & 0x20) continue;
            memset_generic(dst, 0, var->elems[m].size);
        }
    }
}
// ---- fn_800D08A8 (0x800D08A8): push a pointer onto a TOOvector, returns the new index or -1 ----
extern "C" int fn_800D08A8(TOOvector<void**, unsigned long, 0>* v, void** item) {
    int ok;
    if (!v->data || v->count == v->maxSize) {
        unsigned long n = (v->maxSize * 3) / 2 + 4;
        unsigned long cap = v->maxSize * 2;
        if (n > cap) n = cap;
        if (n < 4) n = 4;
        ok = v->SetMaxSize(n);
    } else {
        ok = 1;
    }
    if (!ok) return -1;
    v->data[v->count] = (void**)*item;
    fn_800D0968(v, v->count + 1);
    return (int)(v->count - 1);
}

// ---- fn_800D0968 (0x800D0968): TOOvector count setter (grows the capacity when needed) ----
extern "C" void fn_800D0968(TOOvector<void**, unsigned long, 0>* v, unsigned long n) {
    if (n > v->maxSize) v->SetMaxSize(n);
    v->count = n;
}

// ---- fn_800D09A8 (0x800D09A8): walks the model chain and re-initializes the var blocks by flag ----
// NONMATCHING: 98.6% register allocation of the model-chain loop variable
extern "C" void fn_800D09A8(SCR* self, unsigned long x) {
    fn_800D0968(&self->f170, 0);
    for (SCR_tt_Model_* m = self->f24; m; m = m->child) {
        if (m->vars) self->ReinitByFlagBuf(x, m->vars, self->f_d0, self->f_d4, 0, 0);
    }
    if (self->f_dc) {
        unsigned long j = 0;
        for (SCR_tt_Model_* m = self->f24; m; m = m->child) {
            for (unsigned long i = 0; i < m->nProcs; i++) {
                void** p = (void**)m->procs[i];
                if (p && *p && ((SCR_tt_Var_*)*p)->stride && self->f_dc[j]) {
                    self->ReinitByFlagBuf(x, (SCR_tt_Var_*)*p, self->f_d8[j], self->f_dc[j], ((SCR_tt_Var_*)*p)->f18, 0);
                    j++;
                }
            }
        }
    }
}

// ---- fn_800D0AC0 (0x800D0AC0): script runtime reset: copies the flagged var blocks of the table entries ----
struct SCR_tt_CopyEntry_ {
    SCR_tt_Var_* var;                // +0x00
    char pad4[0xC];
    unsigned char** src;             // +0x10
    unsigned char** dst;             // +0x14
};
struct SCR_tt_CopyTable_ {
    SCR_tt_CopyEntry_** data;        // +0x00
    unsigned long count;             // +0x04
};
extern SCR_tt_CopyTable_ lbl_8054DDE0;
extern char lbl_8054DDE8;
extern SCR lbl_804B2768;
extern char lbl_804B28E8[0x10];
extern char STR2_gt_Data[0x100];
struct STR2_tdst_Data_;
extern "C" void fn_800F50BC();
extern "C" void fn_80271430(void* p);
extern "C" void fn_801A9A44(long x);
void STR2_Reinit(STR2_tdst_Data_* d);

// NONMATCHING: 90.5% register allocation of the table walk (the target keeps the table block address in a register)
extern "C" void fn_800D0AC0() {
    lbl_8054D158++;
    fn_800F50BC();
    fn_80271430(&lbl_8054DDE8);
    fn_801A9A44(100);
    STR2_Reinit((STR2_tdst_Data_*)STR2_gt_Data);
    memset(lbl_804B28E8, 0, 0x10);
    if (lbl_804B2768.f24) fn_800D09A8(&lbl_804B2768, 1);
    SCR_tt_CopyTable_* tab = &lbl_8054DDE0;
    for (unsigned long i = 0; i < tab->count; i++) {
        SCR_tt_CopyEntry_* entry = tab->data[i];
        if (!entry) continue;
        SCR_tt_Var_* var = entry->var;
        if (!var || !var->count) continue;
        for (unsigned long j = 0; j < var->count; j++) {
            if (var->elems[j].h20 & 0x200) {
                memcpy((char*)*entry->dst + var->elems[j].off, (char*)*entry->src + var->elems[j].off, var->elems[j].size);
            }
        }
    }
}

