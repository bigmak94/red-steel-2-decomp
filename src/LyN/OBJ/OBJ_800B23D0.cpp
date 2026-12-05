// Engine OBJ / GRP functions of packet D0425: engine 0x800B23D0-0x800B3458 (script natives that take the
// BVO slot pair at lbl_8054DDF0 + 0x2380C, GRP element-matrix propagation, GRP_tt_Struct / TOOvector helpers).
#include "LyN/lyn.h"

// Paired-single vector math (12-byte MTH_tt_Vector3): d = a - b and d = a + b, written as asm like the target.
#define OBJ_M_VecSub(d, a, b) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _a = (a); register const MTH_tt_Vector3* _b = (b); asm { psq_l f3, 0(_a), 0, 0; psq_l f1, 0(_b), 0, 0; psq_l f0, 8(_b), 1, 0; psq_l f2, 8(_a), 1, 0; ps_sub f1, f3, f1; ps_sub f0, f2, f0; psq_st f1, 0(_d), 0, 0; psq_st f0, 8(_d), 1, 0 } }
#define OBJ_M_VecAdd(d, a, b) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _a = (a); register const MTH_tt_Vector3* _b = (b); asm { psq_l f0, 0(_a), 0, 0; psq_l f1, 0(_b), 0, 0; psq_l f2, 8(_a), 1, 0; psq_l f3, 8(_b), 1, 0; ps_add f1, f0, f1; ps_add f0, f2, f3; psq_st f1, 0(_d), 0, 0; psq_st f0, 8(_d), 1, 0 } }

// World matrix (0x90 bytes): translation at 0x80 (x, y) and 0x88 (z).
struct MTH_tt_TrMatrix {
    char pad0[0x80];
    MTH_tt_Vector3 pos;
    char pad1[4];
};

struct OBJ {
    char pad0[8];
    void* hie8;                          // 0x08: hierarchy link (nonzero = recompute local from global)
    void* hieC;                          // 0x0C: children (nonzero = unvalidate children)
    char pad1[4];
    unsigned long f14;                   // 0x14: bit 0x800 = matrix re-apply pending
    unsigned long f18;                   // 0x18: bit 0x1 = dirty
    void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
    void HieComputeLocalWithGlobal();
    void HieUnvalidateChildren(unsigned long a, unsigned long b);
};

// GRP: 0x18 OBJ* owner, 0x20 children list (0 = none). Child list (TOOarr) is {data, stride, x8, count}.
struct GRP_tt_Struct;
struct GRP {
    char pad0[0x18];
    OBJ* obj;                            // 0x18
    void* list;                          // 0x20
    static void DestroyContentGrpRefs(GRP_tt_Struct* s);
};

struct TOOarr { void* data; unsigned long stride; unsigned long x8; unsigned long count; };

// GRP_tt_Struct: TOOarr at 0, TOOvector<unsigned short, unsigned long, 0> at 0x14, two shorts at 0x20/0x22.
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    void Destroy();
};
struct GRP_tt_Struct {
    TOOarr arr;                          // 0x00
    char pad0[4];
    TOOvector<unsigned short, unsigned long, 0> vec;   // 0x14
    short s20;                           // 0x20
    short s22;                           // 0x22
};

extern char lbl_804A807C[0x480];                // engine heap
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long);

// TOOvector<Us,Ul,0>::Destroy: frees the element block when it was allocated.
template <>
void TOOvector<unsigned short, unsigned long, 0>::Destroy() {
    if (maxSize != 0) {
        if (count != 0) {
            count = 0;
        }
        data = (unsigned short*)fn_800404E8(lbl_804A807C, data, 0);
        maxSize = 0;
    }
    data = 0;
}

// Heap (engine heap lbl_804A807C) and VM stack helpers.

extern "C" void* memcpy(void*, const void*, unsigned long);
extern void* lbl_8054DD84;                      // universe (ViD)
extern void* lbl_8054DDF0;                      // engine state: BVO slots at +0x2380C (+0x20000 base)
extern char** lbl_8054DE1C;                     // pointer stack base
extern long lbl_8054DE20;                       // vector stack top (bytes)
extern long lbl_8054DE24;                       // pointer stack count

extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned long gen);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80025028(void*);             // TOOarr ctor
extern "C" void fn_80025044(void*, long);       // TOOarr dtor (delete flag)
extern "C" void fn_80025094(void*, unsigned long, unsigned long, unsigned long);   // TOOarr init
extern "C" void fn_80025120(void*);             // TOOarr clear
extern "C" void fn_80025170(void*);             // TOOarr free contents
extern "C" long fn_80031E0C();
extern "C" void fn_801117E4(void*, unsigned long, unsigned long);
extern "C" void* fn_8006D108(OBJ* obj, long, long);     // world matrix of an object
extern "C" void fn_800B22AC(void* bvo, void* ctx);
extern "C" void fn_800B44F0(void* grp, void* list, unsigned long);   // fill child list of a GRP
extern "C" void* fn_8007E678();                 // pop vector*
extern "C" OBJ* fn_80090490(void* ctx);         // pop OBJ*
extern "C" void fn_8007F080(MTH_tt_Vector3* v); // push vector
extern "C" void fn_800B249C(void*, MTH_tt_Vector3*);
extern "C" void fn_800B2BC0(void*, const MTH_tt_Vector3*, const MTH_tt_Vector3*);
extern "C" void fn_800B2714(void*, OBJ*);
extern "C" void fn_800B300C(void*, const MTH_tt_Vector3*, const MTH_tt_Vector3*);
extern "C" void fn_800B2D3C(void*, const MTH_tt_Vector3*, const MTH_tt_Vector3*);
extern "C" GRP_tt_Struct* fn_800B333C(GRP_tt_Struct* s, short del);
extern "C" GRP_tt_Struct* fn_800B33A8(TOOvector<unsigned short, unsigned long, 0>* v, short del);

void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
void OBJ_PosSet_C(OBJ* obj, const MTH_tt_Vector3* v);
void OBJ_HorizonGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_SightGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_BankingGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_SightSet_C(OBJ* obj, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void OBJ_BankingSet_C(OBJ* obj, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void OBJ_HorizonSet_C(OBJ* obj, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
long GRP_b_SkipElementDueToHierarchy(OBJ* child, GRP* grp);
void GRP_UpdateElementMatrix(MTH_tt_TrMatrix* a, MTH_tt_TrMatrix* b, GRP* grp);

// Takes the current BVO of the slot pair at lbl_8054DDF0 + 0x2380C: a handle (bit 0) is resolved through one of two
// pools (bit 16 selects the universe pool), then the pending slot (+0x3810) becomes current. Result in dst.
#define OBJ_SLOT_TAKE(dst) { \
    char* ep = (char*)lbl_8054DDF0 + 0x20000; \
    unsigned long v = *(unsigned long*)(ep + 0x380c); \
    if (v & 1) { \
        if (v & 0x10000) { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1); \
        } else { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(ep + 0x3804) + 0x2c, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1); \
        } \
    } \
    dst = *(void**)((char*)lbl_8054DDF0 + 0x2380c); \
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); \
}

// Script native: take the BVO (GRP) and pass it to fn_800B22AC with the state base.
// NONMATCHING: 80.2% OBJ slot-take prelude: ctx register and reload order differ
extern "C" char* fn_800B23D0(char* pc) {
    void* bvo;
    OBJ_SLOT_TAKE(bvo);
    fn_800B22AC(bvo, (char*)lbl_8054DDF0 + 0x20000);
    return pc + 4;
}

// Moves a GRP to a new position: every child (not skipped by the hierarchy) keeps its offset from the owner.
// NONMATCHING: 98.5% register allocation of the 8-register save area
extern "C" void fn_800B249C(void* grp_, MTH_tt_Vector3* pos) {
    GRP* grp = (GRP*)grp_;
    TOOarr list;
    fn_80025028(&list);
    OBJ* owner = grp->obj;
    MTH_tt_TrMatrix* om = (MTH_tt_TrMatrix*)fn_8006D108(owner, 1, 1);
    MTH_tt_Vector3 delta;
    OBJ_M_VecSub(&delta, pos, &om->pos);
    fn_80025094(&list, 4, 0xA, 0);
    fn_800B44F0(grp, &list, 0);
    for (unsigned long i = 0; i < list.count; i++) {
        OBJ* child = *(OBJ**)((char*)list.data + i * list.stride);
        if (GRP_b_SkipElementDueToHierarchy(child, grp) == 0) {
            MTH_tt_TrMatrix copy;
            MTH_tt_TrMatrix* cm = (MTH_tt_TrMatrix*)fn_8006D108(child, 1, 1);
            if ((char*)&copy != (char*)cm) {
                memcpy(&copy, cm, 0x90);
            }
            OBJ_M_VecAdd(&copy.pos, &copy.pos, &delta);
            child->SetMatrix(&copy, 1, 1);
            if (child->f14 & 0x800) {
                child->f18 = child->f18 | 1;
            }
        }
    }
    fn_80025120(&list);
    OBJ_PosSet_C(owner, pos);
    fn_80025044(&list, -1);
}

// Script native: pop a vector (inline from the vector stack) and move the GRP to it.
// NONMATCHING: 87.5% OBJ slot-take prelude register allocation
extern "C" char* fn_800B2610(char* pc) {
    void* bvo;
    OBJ_SLOT_TAKE(bvo);
    MTH_tt_Vector3 v;
    long top = lbl_8054DE20;
    long count = lbl_8054DE24;
    lbl_8054DE20 = top - 0xC;
    unsigned long n = count - 1;
    lbl_8054DE24 = n;
    MTH_M_VecCopy(&v, (MTH_tt_Vector3*)lbl_8054DE1C[n]);
    fn_800B249C(bvo, &v);
    return pc + 4;
}

// Script native: pop an OBJ* and move the GRP's matrix to match it, children follow.
// NONMATCHING: 81.3% OBJ slot-take prelude register allocation
extern "C" char* fn_800B2854(char* pc) {
    void* bvo;
    OBJ_SLOT_TAKE(bvo);
    fn_800B2714(bvo, fn_80090490((char*)lbl_8054DDF0 + 0x20000));
    return pc + 4;
}

// Makes the GRP's matrix the matrix of another object, children follow with the same relative transform.
// NONMATCHING: 99.1% register allocation in the child loop
extern "C" void fn_800B2714(void* grp_, OBJ* other) {
    GRP* grp = (GRP*)grp_;
    TOOarr list;
    fn_80025028(&list);
    OBJ* owner = grp->obj;
    MTH_tt_TrMatrix inv;
    MTH_TrMatrixInvert(&inv, (MTH_tt_TrMatrix*)fn_8006D108(owner, 1, 1));
    fn_80025094(&list, 4, 0xA, 0);
    fn_800B44F0(grp, &list, 0);
    for (unsigned long i = 0; i < list.count; i++) {
        OBJ* child = *(OBJ**)((char*)list.data + i * list.stride);
        if (GRP_b_SkipElementDueToHierarchy(child, grp) == 0) {
            MTH_tt_TrMatrix t;
            MTH_TrMatrixMul(&t, (MTH_tt_TrMatrix*)fn_8006D108(child, 1, 1), &inv);
            MTH_tt_TrMatrix r;
            MTH_TrMatrixMul(&r, &t, (MTH_tt_TrMatrix*)fn_8006D108(other, 1, 1));
            child->SetMatrix(&r, 1, 1);
        }
    }
    fn_80025120(&list);
    owner->SetMatrix((MTH_tt_TrMatrix*)fn_8006D108(other, 1, 1), 1, 1);
    fn_80025044(&list, -1);
}

// Script native: OBJ_HorizonGet / SightGet / BankingGet of the GRP owner, pushed as a vector.
// NONMATCHING: 85.3% OBJ slot-take prelude register allocation; 8 bytes short
extern "C" char* fn_800B292C(char* pc) {
    void* bvo;
    OBJ_SLOT_TAKE(bvo);
    MTH_tt_Vector3 v;
    OBJ_HorizonGet_C(((GRP*)bvo)->obj, &v);
    fn_8007F080(&v);
    return pc + 4;
}

// NONMATCHING: 85.3% OBJ slot-take prelude register allocation; 8 bytes short
extern "C" char* fn_800B2A08(char* pc) {
    void* bvo;
    OBJ_SLOT_TAKE(bvo);
    MTH_tt_Vector3 v;
    OBJ_SightGet_C(((GRP*)bvo)->obj, &v);
    fn_8007F080(&v);
    return pc + 4;
}

// NONMATCHING: 85.3% OBJ slot-take prelude register allocation; 8 bytes short
extern "C" char* fn_800B2AE4(char* pc) {
    void* bvo;
    OBJ_SLOT_TAKE(bvo);
    MTH_tt_Vector3 v;
    OBJ_BankingGet_C(((GRP*)bvo)->obj, &v);
    fn_8007F080(&v);
    return pc + 4;
}

// Sets the sight of the GRP owner; the owner's previous matrix is inverted first, children are re-expressed.
// NONMATCHING: 99.9% register allocation of the local matrices
extern "C" void fn_800B2BC0(void* grp_, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    GRP* grp = (GRP*)grp_;
    MTH_tt_TrMatrix inv;
    MTH_TrMatrixInvert(&inv, (MTH_tt_TrMatrix*)fn_8006D108(grp->obj, 1, 1));
    OBJ_SightSet_C(grp->obj, a, b);
    MTH_tt_TrMatrix now;
    MTH_tt_TrMatrix* cur = (MTH_tt_TrMatrix*)fn_8006D108(grp->obj, 1, 1);
    if ((char*)&now != (char*)cur) {
        memcpy(&now, cur, 0x90);
    }
    GRP_UpdateElementMatrix(&inv, &now, grp);
}

// NONMATCHING: 85.8% OBJ slot-take prelude register allocation; 8 bytes short
extern "C" char* fn_800B2C58(char* pc) {
    void* bvo;
    OBJ_SLOT_TAKE(bvo);
    MTH_tt_Vector3* second = (MTH_tt_Vector3*)fn_8007E678();
    MTH_tt_Vector3* first = (MTH_tt_Vector3*)fn_8007E678();
    fn_800B2BC0(bvo, first, second);
    return pc + 4;
}

// Banking set: same shape as the sight set.
// NONMATCHING: 99.9% register allocation of the local matrices
extern "C" void fn_800B2D3C(void* grp_, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    GRP* grp = (GRP*)grp_;
    MTH_tt_TrMatrix inv;
    MTH_TrMatrixInvert(&inv, (MTH_tt_TrMatrix*)fn_8006D108(grp->obj, 1, 1));
    OBJ_BankingSet_C(grp->obj, a, b);
    MTH_tt_TrMatrix now;
    MTH_tt_TrMatrix* cur = (MTH_tt_TrMatrix*)fn_8006D108(grp->obj, 1, 1);
    if ((char*)&now != (char*)cur) {
        memcpy(&now, cur, 0x90);
    }
    GRP_UpdateElementMatrix(&inv, &now, grp);
}

// NONMATCHING: 85.8% OBJ slot-take prelude register allocation; 8 bytes short
extern "C" char* fn_800B2DD4(char* pc) {
    void* bvo;
    OBJ_SLOT_TAKE(bvo);
    MTH_tt_Vector3* second = (MTH_tt_Vector3*)fn_8007E678();
    MTH_tt_Vector3* first = (MTH_tt_Vector3*)fn_8007E678();
    fn_800B2D3C(bvo, first, second);
    return pc + 4;
}

// Propagates a changed owner matrix to the children: child = child_matrix * a * b (a = inverse of the old owner).
// NONMATCHING: 95.4% local matrix stack layout
void GRP_UpdateElementMatrix(MTH_tt_TrMatrix* a, MTH_tt_TrMatrix* b, GRP* grp) {
    TOOarr list;
    fn_80025028(&list);
    if (grp->list != 0) {
        fn_80025044(&list, -1);
        return;
    }
    fn_80025094(&list, 4, 0xA, 0);
    fn_800B44F0(grp, &list, 0);
    for (unsigned long i = 0; i < list.count; i++) {
        OBJ* child = *(OBJ**)((char*)list.data + i * list.stride);
        if (child != 0 && GRP_b_SkipElementDueToHierarchy(child, grp) == 0) {
            MTH_tt_TrMatrix out;
            MTH_tt_TrMatrix t;
            MTH_TrMatrixMul(&t, (MTH_tt_TrMatrix*)fn_8006D108(child, 1, 1), a);
            MTH_TrMatrixMul(&out, &t, b);
            child->SetMatrix(&out, 1, 1);
            if (child->hie8 != 0) {
                child->HieComputeLocalWithGlobal();
            }
            if (child->hieC != 0) {
                child->HieUnvalidateChildren(1, 0);
            }
        }
    }
    if (grp->list == 0) {
        fn_80025120(&list);
    }
    fn_80025044(&list, -1);
}

// NONMATCHING: 85.8% OBJ slot-take prelude register allocation; 8 bytes short
extern "C" char* fn_800B30A4(char* pc) {
    void* bvo;
    OBJ_SLOT_TAKE(bvo);
    MTH_tt_Vector3* second = (MTH_tt_Vector3*)fn_8007E678();
    MTH_tt_Vector3* first = (MTH_tt_Vector3*)fn_8007E678();
    fn_800B300C(bvo, first, second);
    return pc + 4;
}

// Horizon set (same as the sight set, through the horizon axis).
// NONMATCHING: 99.9% register allocation of the local matrices
extern "C" void fn_800B300C(void* grp_, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    GRP* grp = (GRP*)grp_;
    MTH_tt_TrMatrix inv;
    MTH_TrMatrixInvert(&inv, (MTH_tt_TrMatrix*)fn_8006D108(grp->obj, 1, 1));
    OBJ_HorizonSet_C(grp->obj, a, b);
    MTH_tt_TrMatrix now;
    MTH_tt_TrMatrix* cur = (MTH_tt_TrMatrix*)fn_8006D108(grp->obj, 1, 1);
    if ((char*)&now != (char*)cur) {
        memcpy(&now, cur, 0x90);
    }
    GRP_UpdateElementMatrix(&inv, &now, grp);
}

extern "C" void fn_800B3188(GRP_tt_Struct* s) {
    fn_80025094(s, 4, 0xA, 0);
    s->s20 = 0;
    s->s22 = 0;
}

extern "C" void fn_800B31CC(GRP_tt_Struct* s) {
    fn_80025120(s);
    s->vec.Destroy();
}

void GRP::DestroyContentGrpRefs(GRP_tt_Struct* s) {
    for (unsigned long i = 0; i < s->arr.count; i++) {
        void* e = *(void**)((char*)s->arr.data + i * s->arr.stride);
        if (e != 0) {
            fn_801117E4(e, 0, 0);
        }
    }
    fn_80025170(s);
}

extern "C" void fn_800B32DC(GRP_tt_Struct* s) {
    if (s != 0 && fn_80031E0C() != 0) {
        GRP::DestroyContentGrpRefs(s);
        fn_80025120(s);
        s->vec.Destroy();
        fn_800B333C(s, 1);
    }
}

extern "C" GRP_tt_Struct* fn_800B333C(GRP_tt_Struct* s, short del) {
    if (s != 0) {
        fn_800B33A8(&s->vec, -1);
        fn_80025044(s, -1);
        if (del > 0) {
            fn_800403C4(lbl_804A807C, s);
        }
    }
    return s;
}

extern "C" GRP_tt_Struct* fn_800B33A8(TOOvector<unsigned short, unsigned long, 0>* v, short del) {
    if (v != 0) {
        v->Destroy();
        if (del > 0) {
            fn_800403C4(lbl_804A807C, v);
        }
    }
    return (GRP_tt_Struct*)v;
}

extern "C" void fn_800B3400(GRP_tt_Struct* s) {
    if (fn_80031E0C() != 0) {
        fn_80025170(s);
        fn_80025120(s);
        s->vec.Destroy();
        fn_800B333C(s, 1);
    }
}
