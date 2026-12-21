// Flexi engine 0x80161948-0x80162638 (packet D0452): Flexi_Base object (vptr, type 0x0B, owner OBJ* at +0x18,
// kind at +0x20, record count at +0x24, FlexRec array at +0x28, aux block at +0x2C), IFV accessors, the
// kind-dispatched destructor / size / copy / loader callback, and the ponderation and matrix helpers.
// Layouts (raw offsets, from the asm):
//   Flexi_Base: +0x00 vptr (lbl_8044DB98), +0x0A u16 type (0x0B), +0x18 OBJ* root, +0x20 u32 kind (0..5),
//     +0x24 u32 n, +0x28 FlexRec* recs (stride 0x94: matrix at +0x00, OBJ id / pointer at +0x90), +0x2C aux.
//   aux by kind: kind 0 has a byte at +0x28 (IFV value); kind 1 has a u32 at +0x5C (size selector);
//     kind 2 / 5 (FlexArr, 0x14): u32 count +0x00, data +0x04, u32 +0x08, u8 +0x0C; kind 4 (ponderation): 4 bytes.
//   Virtual slot i of Flexi_Base is at vptr + 8 + 4*i (slot 0 = deleting destructor with flag, slot 25 = clone).
#include "LyN/lyn.h"

struct MDF;
struct OBJ;
struct OBJLink { char p0[4]; OBJ* p4; };
struct OBJ {
    char p0[8];
    OBJLink* link8;                                      // +0x08
    void SetLocalMatrixRotation(const MTH_tt_Matrix44* m);
};
struct LOA_tt_Ref { char p0[4]; unsigned long u4; OBJ* o8; };
struct MTH_tt_TrMatrix { char m[0x90]; };

struct Flexi_Base {
    void* vptr;                                          // +0x00
    char p4[6];
    unsigned short type;                                 // +0x0A
    char p0c[0x0C];
    OBJ* root;                                           // +0x18
    char p1c[4];
    unsigned long kind;                                  // +0x20
    unsigned long n;                                     // +0x24
    char* recs;                                          // +0x28
    char* aux;                                           // +0x2C
};

struct Flexi : Flexi_Base {
    Flexi_Base* SetFlexiEffect(Flexi_Base* e);
    Flexi_Base* po_GetNewInstance(OBJ* obj, MDF* mdf);
    void IFVSeti(long, long);
    long IFVGeti(long id);
};

struct Flexi_Ponderation {
    MDF* Duplicate(MDF* cur);
};

// Virtual-call shape of Flexi_Base (slot i at 8 + 4*i). Only the slots this file calls are named.
struct Flexi_VT {
    virtual void v0(long);
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual Flexi_Base* v25(void*, void*);
};

extern char lbl_804A807C[0x480];                         // engine heap
extern char lbl_8044DB98[];                              // Flexi_Base vtable
extern char* lbl_8054DD84;                               // universe
extern unsigned long lbl_8054DD80;                       // loader handle

extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* fn_800404E8(void*, void*, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* fn_8006D108(void*, long, long);
extern "C" void fn_80120F20(void*);
extern "C" void fn_80120F5C(void*, long);
extern "C" void fn_801210A4(void*);
extern "C" void fn_8012107C(void*, void*, void*, void*);
extern "C" void fn_801217E8(void*, void*);
extern "C" long fn_801216E8(void*, long, void*);
extern "C" long fn_8003101C(void*, LOA_tt_Ref*, unsigned long*, long, long, long);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);
extern "C" unsigned char fn_8002C964(void*, long, long);
extern "C" void fn_800312A4(unsigned long, void*, void (*)(), void*, long);
extern "C" long fn_80137B4C(void*, unsigned long, void*, long, long);
extern "C" void fn_800BAEF0(void*, const void*);
extern "C" void fn_80038654(void*, const void*, const void*);
extern "C" void fn_8010FF28(void*, void*, long, long);
extern "C" void* fn_80163DD4(void*);
extern "C" void fn_80164230(void*);
extern "C" void fn_80163084(void*);
extern "C" void fn_80164E00(void*);
extern "C" void fn_8017494C(void*);
extern "C" void fn_80164B44(void*);
extern "C" void fn_80163ED8(void*);
extern "C" void fn_80174BA4(void*);
extern "C" void fn_80164314(void*);
extern "C" void fn_801636BC(void*);
extern "C" void fn_801627D0(void*);
extern "C" void fn_80174C54(void*);
extern "C" void fn_80164E60(void*);
extern "C" long fn_80164C7C(void*, long);
extern "C" long fn_80163F9C(void*, long);
extern "C" long fn_80162F44(void*, long);
extern "C" long fn_801753C0(void*, long);
extern "C" long fn_801650DC(void*, long);
extern "C" void fn_80164AA0(void*, long);
extern "C" void fn_80163270(void*, long);
extern "C" void fn_801626E0(void*, long);
extern "C" void fn_80174A3C(void*, unsigned long);
extern "C" void fn_80164E5C(void*, unsigned long);
extern "C" void fn_80164284(void*, void*);
extern "C" void fn_80163148(void*, void*);
extern "C" void fn_80164E10(void*, void*);
extern "C" void fn_801749A0(void*, void*);
extern "C" void fn_801625D0(Flexi_Base* self);
extern "C" void fn_801621A0(Flexi_Base* self);
extern "C" void fn_801621B0(Flexi_Base* src, Flexi_Base* dst);
extern "C" void fn_80162624(Flexi_Base* src, Flexi_Base* dst);
extern "C" void fn_801621FC(Flexi_Base* self);
extern "C" Flexi_Base* fn_80161994(Flexi_Base* self);
extern "C" void fn_80161CFC(Flexi_Base* self, unsigned long n);

void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v);
void MTH_Matrix44MakeRotUsingX(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44MakeRotUsingZ(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// ---- Flexi::IFVSeti / IFVGeti: kind-0 byte at aux+0x28, selected by id 10 --------------------------
void Flexi::IFVSeti(long, long v) {
    if (kind != 0) return;
    if (v != 10) return;
    *(unsigned char*)(aux + 0x28) = (unsigned char)v;
}

long Flexi::IFVGeti(long id) {
    if (kind == 0) {
        if (id == 10) return *(unsigned char*)(aux + 0x28);
    }
    return 0;
}

// Flexi_Base constructor body (unnamed in the map): base init, vptr, type 0x0B, cleared fields.
extern "C" Flexi_Base* fn_80161994(Flexi_Base* self) {
    fn_80120F20(self);
    self->vptr = lbl_8044DB98;
    self->type = 0x0B;
    self->n = 0;
    self->recs = 0;
    self->kind = 0;
    self->aux = 0;
    return self;
}

Flexi_Base* Flexi::po_GetNewInstance(OBJ* obj, MDF* mdf) {
    return ((Flexi*)obj)->SetFlexiEffect((Flexi_Base*)mdf);
}

// Virtual destructor body (vtable slot 0): tears down the records, the kind's aux block, and deletes via slot 0.
extern "C" void fn_80161A58(Flexi_Base* self, long del, long skip) {
    if (skip != 0) return;
    fn_80120F5C(self, del);
    if (self->recs != 0) fn_800403C4(lbl_804A807C, self->recs);
    switch (self->kind) {
    case 0: fn_80164230(self); break;
    case 1: fn_80163084(self); break;
    case 2: fn_801625D0(self); break;
    case 3: fn_80164E00(self); break;
    case 4: fn_801621A0(self); break;
    case 5: fn_8017494C(self); break;
    }
    if (del != 0) {
        if (self != 0) ((Flexi_VT*)self)->v0(1);
    }
}

// Heap free helper: frees p when n > 0 (deleting-destructor shape with a size argument).
extern "C" void* fn_80161B4C(void* self, short n) {
    if (self != 0) {
        if (n > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Clone: a new object from the virtual slot 25, copies the record array and aux by kind.
extern "C" Flexi_Base* fn_80161B9C(Flexi_Base* self, void* x, void* y, void* z) {
    Flexi_Base* r = ((Flexi_VT*)self)->v25(x, z);
    fn_8012107C(self, x, r, y);
    r->kind = self->kind;
    switch (self->kind) {
    case 0: fn_80164284(self, r); break;
    case 1: fn_80163148(self, r); break;
    case 2: fn_80162624(self, r); break;
    case 3: fn_80164E10(self, r); break;
    case 4: fn_801621B0(self, r); break;
    case 5: fn_801749A0(self, r); break;
    }
    if (self->n != 0) {
        fn_80161CFC(r, self->n);
        memcpy(r->recs, self->recs, self->n * 0x94);
    }
    return r;
}

// Replaces every record object id equal to id with obj.
extern "C" void fn_80161CC0(Flexi_Base* self, unsigned long id, unsigned long obj) {
    unsigned long off;
    unsigned long* p;
    unsigned long i;
    for (i = 0, off = 0; i < self->n; i++, off += 0x94) {
        p = (unsigned long*)(self->recs + off + 0x90);
        if (*p == id) *p = obj;
    }
}

// Resizes the record array to n (0x94 each), then the kind's own resize hook.
extern "C" void fn_80161CFC(Flexi_Base* self, unsigned long n) {
    if (n == 0) {
        fn_800403C4(lbl_804A807C, self->recs);
        self->recs = 0;
    } else {
        self->recs = (char*)fn_800404E8(lbl_804A807C, self->recs, n * 0x94);
        if (n > self->n) memset(self->recs + self->n * 0x94, 0, (n - self->n) * 0x94);
    }
    switch (self->kind) {
    case 0: fn_80164AA0(self, n); break;
    case 1: fn_80163270(self, n); break;
    case 2: fn_801626E0(self, n); break;
    case 5: fn_80174A3C(self, n); break;
    case 3: fn_80164E5C(self, n); break;
    }
    self->n = n;
}

// Kind dispatch (tail calls): 0 -> fn_80164314, 1 -> fn_801636BC, 2 -> fn_801627D0, 5 -> fn_80174C54,
// 3 -> fn_80164E60, 4 -> fn_801621FC.
extern "C" void fn_80161E08(Flexi_Base* self) {
    switch (self->kind) {
    case 0: fn_80164314(self); return;
    case 1: fn_801636BC(self); return;
    case 2: fn_801627D0(self); return;
    case 5: fn_80174C54(self); return;
    case 3: fn_80164E60(self); return;
    case 4: fn_801621FC(self); return;
    }
}

extern "C" void fn_80161E5C(Flexi_Base* self) {
    if (self->kind != 1) return;
    fn_80163DD4(self);
}

// Cleanup: base teardown, then the kind's hook when the record array exists.
extern "C" void fn_80161E70(Flexi_Base* self) {
    fn_801210A4(self);
    if (self->recs == 0) return;
    switch (self->kind) {
    case 0: fn_80164B44(self); break;
    case 1: fn_80163ED8(self); break;
    case 5: fn_80174BA4(self); break;
    }
}

// Byte size of the object: 0x90 for kind 1 when aux+0x5C is set, else 0x80.
extern "C" long fn_80161EE8(Flexi_Base* self) {
    if (self->kind == 1) {
        long r = 0x80;
        if (*(long*)(self->aux + 0x5C) != 0) r = 0x90;
        return r;
    }
    return 0x80;
}

// Loader callback (LOA ref): creates the Flexi, reads kind, the kind's payload, the records and the ids.
extern "C" Flexi_Base* fn_80161F18(LOA_tt_Ref* ref) {
    long h;
    unsigned long size;
    h = fn_8003101C((void*)lbl_8054DD80, ref, &size, 0, 0, -1);
    if (h == 0) return 0;
    Flexi_Base* F = ((Flexi*)ref->o8)->SetFlexiEffect(0);
    h = fn_801216E8(F, h, (void*)ref->u4);
    if (h == 0) {
        if (F != 0) ((Flexi_VT*)F)->v0(1);
        return 0;
    }
    F->kind = fn_8002CCDC(&h, 2, 0, 0);
    switch (F->kind) {
    case 0: h = fn_80164C7C(F, h); break;
    case 1: h = fn_80163F9C(F, h); break;
    case 2: h = fn_80162F44(F, h); break;
    case 5: h = fn_801753C0(F, h); break;
    case 3: h = fn_801650DC(F, h); break;
    case 4: h = (long)((Flexi_Ponderation*)F)->Duplicate((MDF*)h); break;
    }
    F->n = 0;
    unsigned long n = fn_8002CCDC(&h, 2, 0, 0);
    fn_80161CFC(F, n);
    for (unsigned long i = 0; i < F->n; i++) {
        unsigned long v = fn_8002CCDC(&h, 2, 0, 0);
        *(unsigned long*)(F->recs + i * 0x94 + 0x90) = v;
    }
    fn_801217E8(F, (void*)ref->u4);
    return F;
}

// Load entry: queues the loader callback for n entries.
extern "C" long fn_801620F8(void*, void* obj, unsigned long n, void** slot) {
    fn_800312A4(n, slot, (void (*)())fn_80161F18, obj, 0);
    return 1;
}

// After-loading: registers every record object with the loader.
extern "C" void fn_80162138(Flexi_Base* self) {
    for (unsigned long i = 0; i < self->n; i++) {
        fn_80137B4C(lbl_8054DD84, lbl_8054DD80, self->recs + i * 0x94 + 0x90, 0, 0);
    }
}

extern "C" void fn_801621A0(Flexi_Base* self) {
    fn_800403C4(lbl_804A807C, self->aux);
}

// Copies the 4-byte aux block from src to dst.
extern "C" void fn_801621B0(Flexi_Base* src, Flexi_Base* dst) {
    dst->aux = (char*)fn_8001CBD8(lbl_804A807C, 4);
    memcpy(dst->aux, src->aux, 4);
}

// Paired-single helpers of fn_801621FC (asm, as in the original): vector difference a - b (xyz), vector copy
// (xyz), vector negate (the z component is plain C `v[2] = -v[2]`, the original's compiler-scheduled fneg) and the matrix
// row copy. The temporaries are `register float` locals, never fixed f0/f1: naming f0-f2 in an asm block pushes the
// compiler's own floats (the z negate) up to f2.
#define FLEX_V_SUB(d, a, b) { register float* _d = (float*)(d); register const float* _a = (const float*)(a); register const float* _b = (const float*)(b); register float _y; register float _x;  asm { psq_l _x, 0(_a), 0, 0; psq_l _y, 0(_b), 0, 0; ps_sub _y, _x, _y; psq_st _y, 0(_d), 0, 0; psq_l _x, 8(_a), 1, 0; psq_l _y, 8(_b), 1, 0; ps_sub _y, _x, _y; psq_st _y, 8(_d), 1, 0; } }
#define FLEX_V_COPY(d, s) { register float* _d = (float*)(d); register const float* _s = (const float*)(s); register float _t;  asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0; } }
#define FLEX_V_NEG(v) { register float* _v = (float*)(v); register float _t;  asm { psq_l _t, 0(_v), 0, 0; ps_neg _t, _t; psq_st _t, 0(_v), 0, 0; } _v[2] = -_v[2]; }
// 64-byte copy of the matrix rows at s+0x40 into d (paired-single asm, unrolled as in the original).
#define FLEX_M_CopyRows(d, s) { register char* _d = (char*)(d); register const char* _s = (const char*)(s); register float _b; register float _a;     asm { \
    psq_l _a, 0x40(_s), 0, 0; \
    psq_l _b, 0x48(_s), 0, 0; \
    psq_st _b, 0x8(_d), 0, 0; \
    psq_st _a, 0x0(_d), 0, 0; \
    psq_l _a, 0x50(_s), 0, 0; \
    psq_l _b, 0x58(_s), 0, 0; \
    psq_st _b, 0x18(_d), 0, 0; \
    psq_st _a, 0x10(_d), 0, 0; \
    psq_l _a, 0x60(_s), 0, 0; \
    psq_l _b, 0x68(_s), 0, 0; \
    psq_st _b, 0x28(_d), 0, 0; \
    psq_st _a, 0x20(_d), 0, 0; \
    psq_l _a, 0x70(_s), 0, 0; \
    psq_l _b, 0x78(_s), 0, 0; \
    psq_st _b, 0x38(_d), 0, 0; \
    psq_st _a, 0x30(_d), 0, 0; \
    } }

// Matrix update of the first record's object relative to the root (aux bytes select the axis frame).
extern "C" void fn_801621FC(Flexi_Base* self) {
    OBJ* root = self->root;
    OBJLink* link = root->link8;
    long hasLink = (link != 0);
    MTH_tt_TrMatrix inv;
    unsigned long oid;
    MTH_tt_TrMatrix* M;
    if (hasLink) {
        M = *(MTH_tt_TrMatrix**)((char*)link + 0xc);
        MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)fn_8006D108(link->p4, 1, 1));
    } else {
        M = (MTH_tt_TrMatrix*)fn_8006D108(root, 1, 1);
    }
    MTH_tt_Matrix44 m;
    FLEX_M_CopyRows(&m, M);
    MTH_tt_TrMatrix* R = (MTH_tt_TrMatrix*)fn_8006D108(self->root, 1, 1);
    if (self->n == 0 || self->recs == 0) return;
    oid = *(unsigned long*)(self->recs + 0x90);
    if (oid == 0 || oid == (unsigned long)self->root) return;
    MTH_tt_TrMatrix* B = (MTH_tt_TrMatrix*)fn_8006D108((void*)oid, 1, 1);
    MTH_tt_TrMatrix* Bt = (MTH_tt_TrMatrix*)fn_8006D108((void*)oid, 1, 1);
    float* bt = (float*)((char*)Bt + 0x80);
    float* rt = (float*)((char*)R + 0x80);
    MTH_tt_Vector3 d;
    FLEX_V_SUB(&d, (char*)Bt + 0x80, (char*)R + 0x80);
    MTH_tt_Vector3 v8;
    FLEX_V_COPY(&v8, (char*)B + 0x60);
    if (hasLink) {
        fn_800BAEF0(&d, &inv);
        fn_800BAEF0(&v8, &inv);
    }
    if ((unsigned long)(((unsigned char*)self->aux)[1] - 3) <= 2) {
        FLEX_V_NEG(&d);
    }
    switch (((unsigned char*)self->aux)[0]) {
    case 0:
        switch (((unsigned char*)self->aux)[1]) {
        case 0:
        case 3:
            MTH_Vec3CrossProduct(((MTH_tt_Vector3*)&m.m[1][0]), ((MTH_tt_Vector3*)&m.m[2][0]), &d);
            MTH_Vec3NormalizeEqual(((MTH_tt_Vector3*)&m.m[1][0]));
            MTH_Vec3CrossProduct(((MTH_tt_Vector3*)&m), ((MTH_tt_Vector3*)&m.m[1][0]), ((MTH_tt_Vector3*)&m.m[2][0]));
            break;
        case 1:
        case 4:
            MTH_Vec3CrossProduct(((MTH_tt_Vector3*)&m), &d, ((MTH_tt_Vector3*)&m.m[2][0]));
            MTH_Vec3NormalizeEqual(((MTH_tt_Vector3*)&m));
            MTH_Vec3CrossProduct(((MTH_tt_Vector3*)&m.m[1][0]), ((MTH_tt_Vector3*)&m.m[2][0]), ((MTH_tt_Vector3*)&m));
            break;
        case 2:
        case 5:
            MTH_Vec3CrossProduct(((MTH_tt_Vector3*)&m), ((MTH_tt_Vector3*)&m.m[1][0]), &d);
            MTH_Vec3NormalizeEqual(((MTH_tt_Vector3*)&m));
            MTH_Vec3CrossProduct(((MTH_tt_Vector3*)&m.m[2][0]), ((MTH_tt_Vector3*)&m), ((MTH_tt_Vector3*)&m.m[1][0]));
            break;
        }
        break;
    case 1:
        switch (((unsigned char*)self->aux)[1]) {
        case 0:
        case 3:
            MTH_Matrix44MakeRotUsingX(&m, &d, &v8);
            break;
        case 1:
        case 4:
            fn_80038654(&m, &d, &v8);
            break;
        case 2:
        case 5:
            MTH_Matrix44MakeRotUsingZ(&m, &d, &v8);
            break;
        }
        break;
    }
    if (hasLink) {
        self->root->SetLocalMatrixRotation(&m);
    } else {
        fn_8010FF28(self->root, &m, 1, 1);
    }
}

// Ponderation copy: reads 4 bytes from the cursor into a new aux block; returns the advanced cursor.
MDF* Flexi_Ponderation::Duplicate(MDF* cur) {
    Flexi_Base* self = (Flexi_Base*)this;
    self->aux = (char*)fn_8001CBD8(lbl_804A807C, 4);
    unsigned char b0 = fn_8002C964(&cur, 2, 0);
    ((unsigned char*)self->aux)[0] = b0;
    unsigned char b1 = fn_8002C964(&cur, 2, 0);
    ((unsigned char*)self->aux)[1] = b1;
    unsigned char b2 = fn_8002C964(&cur, 2, 0);
    ((unsigned char*)self->aux)[2] = b2;
    unsigned char b3 = fn_8002C964(&cur, 2, 0);
    ((unsigned char*)self->aux)[3] = b3;
    return cur;
}

// Frees the aux block and its data array (kind 2 / 5 block).
extern "C" void fn_801625D0(Flexi_Base* self) {
    char* a = self->aux;
    if (*(void**)(a + 4) != 0) fn_800403C4(lbl_804A807C, *(void**)(a + 4));
    fn_800403C4(lbl_804A807C, self->aux);
}

// Copies the 0x14-byte aux block (count, data array, two words) from src to dst.
extern "C" void fn_80162624(Flexi_Base* src, Flexi_Base* dst) {
    dst->aux = (char*)fn_8001CBD8(lbl_804A807C, 0x14);
    *(unsigned long*)(dst->aux + 0x8) = *(unsigned long*)(src->aux + 0x8);
    dst->aux[0xc] = src->aux[0xc];
    *(unsigned long*)(dst->aux + 0x0) = *(unsigned long*)(src->aux + 0x0);
    if (*(unsigned long*)(src->aux + 0x0) != 0) {
        *(void**)(dst->aux + 0x4) = fn_8001CBD8(lbl_804A807C, *(unsigned long*)(src->aux + 0x0) * 0x14);
        memcpy(*(void**)(dst->aux + 0x4), *(void**)(src->aux + 0x4), *(unsigned long*)(src->aux + 0x0) * 0x14);
    } else {
        *(void**)(dst->aux + 0x4) = 0;
    }
}

// ---- 0x801619EC (address order: after fn_80161994, before po_GetNewInstance): defined here, AFTER its callers
// (po_GetNewInstance tail-calls it, fn_80161F18 calls it), because a small function defined earlier gets inlined into them.
// `new Flexi_Base` (heap alloc of 0x30 bytes + constructor fn_80161994, null-checked), forced inline into SetFlexiEffect.
static inline __attribute__((always_inline)) Flexi_Base* MakeFlexi() {
    Flexi_Base* e = (Flexi_Base*)fn_8001CBD8(lbl_804A807C, 0x30);
    if (e != 0) e = fn_80161994(e);
    return e;
}

// Creates (or adopts) a Flexi_Base and sets its owner (+0x18 = this).
// The ternary form `e = e ? e : new ...` gives the original's `beq alloc; b store` layout (an if (!e) gives `bne store`).
Flexi_Base* Flexi::SetFlexiEffect(Flexi_Base* e) {
    e = e ? e : MakeFlexi();
    e->root = (OBJ*)this;
    return e;
}
