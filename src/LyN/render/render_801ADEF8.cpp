// LRP (render-side effect objects) and their universe list, 0x801ADEF8-0x801AFA94.
// fn_801AE498 and fn_801AEFDC: see their NONMATCHING notes (ptmf-literal address hoisting / register coloring).
// LRP instance: vptr at +0x00 (lbl_8044ECB0), flags at +0x04 (0x10000 = registered in the universe list),
// owner OBJ at +0x18, sub-object at +0x24, flags word at +0x664/+0x668, item array at +0x54 (count at +0x3D4).
// Universe list: TOOvector<LRP*,unsigned long,0> at universe (lbl_8054DD84) + 0x4BE4, dirty flag at +0x4BF0.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

class LRP;
extern void* lbl_8054DD84;                    // universe
extern char lbl_804A807C[0x480];              // render heap manager
extern char lbl_8044ECB0[];                   // LRP vtable

extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // realloc
extern "C" void fn_800403C4(void* heap, void* p);                        // free
extern "C" void* fn_80076B78(unsigned long size);                        // object alloc
extern "C" void* fn_80285840(void* p);                                   // sub-object ctor
extern "C" void fn_80120F20(void* self);                                 // base ctor
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);  // base destroy

template <class T, class U, int N>
struct TOOvector {
    T* data;                 // +0
    unsigned long count;     // +4
    unsigned long max;       // +8
    int SetMaxSize(U n);
};

typedef TOOvector<LRP*, unsigned long, 0> LRPList;

template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != max) {
        if (count > n) count = n;
        T* d = (T*)fn_800404E8(lbl_804A807C, data, n * 4);
        if (n != 0 && d == 0) return 0;
        data = d;
        max = n;
    }
    return 1;
}

extern "C" void fn_80079810(void* universe, void* p);
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" void fn_801AC174(void* p);
extern "C" void fn_801AC364(void* p);
extern "C" LRP* __ct__3LRPFv(void* self);
extern "C" void* __dt__3LRPFv(void* self, short flag);
extern "C" long fn_801ADCCC(void* self, long a);
extern "C" void fn_801ADED0(void* self, long a, long b);
extern "C" void fn_801AE498(void* self);
extern "C" void fn_801AEFDC(void* self);
extern "C" void fn_801AECC4(void* self);
extern "C" void Render__10ROPeSystemFv(void* self);
extern "C" void ShapeAdd__3DYNFUlUl(void* dyn, unsigned long a, unsigned long b);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_801ADE24(void* self, long a, long b);
extern long lbl_8054D1A8;                     // const 1 (sdata)
extern long lbl_8054D1AC;                     // const 1 (sdata)

extern "C" void fn_801AE240(void* dst, const void* src);
extern "C" void fn_801AE370(void* self);
extern "C" void fn_801AF818(LRPList* v, unsigned long n);
extern "C" void fn_801AF78C(void* self);

extern const MTH_tt_Vector3 lbl_80428570;   // zero vector

class LRP {
public:
    void Register(unsigned long arg);
    void Destroy(unsigned long a, unsigned long b);
    static LRP* spo_GetNewLRPInstance(OBJ* owner, MDF* mdf);
    LRP* po_GetNewInstance(OBJ* owner, MDF* mdf);
};

// Forwarder: f(this, a, c) = fn_801ADED0(this, fn_801ADCCC(this, a), c).
extern "C" void fn_801ADEF8(void* self, long a, long c) {
    long r = fn_801ADCCC(self, a);
    fn_801ADED0(self, r, c);
}

// Item record of the LRP render object: 16 records of 0x38 bytes at +0x54, count at +0x3D4.
struct LRPItem {
    void* src;              // +0x00 (self+0x54) source record (0 = synthesized centre item)
    char* obj;              // +0x04 (+0x58) universe object found for src (type 0x15), flags at +0x04
    long flag;              // +0x08 (+0x5C)
    void* data;             // +0x0C (+0x60) key: first word of src, or the 0x90-byte matrix block
    MTH_tt_Vector3* p10;    // +0x10 (+0x64) rope point driven by this item
    struct LRPConstraint* c14; // +0x14 (+0x68) first constraint of the segment that starts here
    MTH_tt_Vector3 v18;     // +0x18 (+0x6C) item matrix * rope local point
    MTH_tt_Vector3 v24;     // +0x24 (+0x78) v18 + item translation (anchor)
    float* w30;             // +0x30 (+0x84) weight of the rope point
    unsigned long flags;    // +0x34 (+0x88) 0x1, 0x2, 0x4 = has object
};
struct LRPItems {
    char pad0[0x54];
    LRPItem items[16];      // +0x054
    unsigned long count;    // +0x3D4
};

struct LRPConstraint;
typedef void (LRPConstraint::*LRPConstraintSolve)(float* k, float* h);
struct LRPConstraint {
    LRPConstraintSolve solve;   // +0x00 (12-byte member pointer)
    MTH_tt_Vector3* a;          // +0x0C point array A (one vector per rope point)
    MTH_tt_Vector3* b;          // +0x10 point array B
    float k14;                  // +0x14
    float* wa;                  // +0x18 weight of A
    float* wb;                  // +0x1C weight of B
    LRPConstraint* next;        // +0x20 next constraint of the chain (0 = last)
    void SolveA(float* k, float* h);   // = fn_801AED94 (see the forwarders at the end of the file)
    void SolveB(float* k, float* h);   // = fn_801AEEB0
};

// Rope body (the LRP render object seen by fn_801AE498..fn_801AF5A8).
struct LRPRope;
typedef void (LRPRope::*LRPRopeStep)();
struct LRPRope {
    char pad0[0x08];
    float k08;                  // +0x008 stiffness (fn_801AEF6C)
    unsigned long ptsPerSeg;    // +0x00C rope points per segment (between two items)
    float k10;                  // +0x010 constraint parameter copied to every constraint
    MTH_tt_Vector3 v14;         // +0x014 local point transformed by every item matrix
    unsigned long iterations;   // +0x020 solver iterations
    long mode;                  // +0x024 2 = anchored on the item matrices
    char pad28[0x2C - 0x28];
    long alt;                   // +0x02C alternate (bending) solvers
    long rigid;                 // +0x030 0 = rope points, else a rigid segment object (+0x3E0)
    char pad34[0x50 - 0x34];
    LRPConstraint* constraints; // +0x050
    LRPItem items[16];          // +0x054
    unsigned long count;        // +0x3D4 item count
    unsigned long nPoints;      // +0x3D8
    char pad3DC[0x3E0 - 0x3DC];
    char* body;                 // +0x3E0 rigid segment object (DYN at +0x2B4, OBJ at +0x18, speed at +0x310)
    MTH_tt_Vector3* pos;        // +0x3E4
    MTH_tt_Vector3* oldPos;     // +0x3E8
    float* weights;             // +0x3EC one weight per rope point
    long nConstraints;          // +0x3F0
    float dt;                   // +0x3F4
    LRPRopeStep step;           // +0x3F8 per-iteration solver (12-byte member pointer)
    void StepFn();              // = fn_801AEF6C
};

extern float lbl_8054DBB8;     // frame time

// Solver member pointers are real ptmf literals (&LRPConstraint::SolveA ...): the compiler pools them in one
// table (the original lbl_8044EC50: step = fn_801AEF6C, then A, B, A, B, B, A, B in order of use, 12 bytes each)
// and hoists the entry addresses. Needs #pragma pool_data on around fn_801AE498.
extern "C" void* fn_80040290(void* heap, unsigned long size);   // alloc
extern "C" void fn_80040488(void* heap, void* p);               // free
extern "C" void fn_801AD950(void* self, unsigned long nPoints);  // (re)allocate the point arrays
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(
    MTH_tt_Vector3* o, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
extern "C" void ModifierApply__3ViDFP3MDFP3OBJ(void* vid, void* mdf, void* obj);
extern "C" char* pt_GetMatrixOld__3OBJFv(void* obj);
extern "C" MTH_tt_Vector3* pt_GetTranslation__3OBJFUl(void* obj, unsigned long a);
extern "C" void fn_800A0D10(void* obj);
extern "C" float fn_801AF5A8(MTH_tt_Vector3* out, const MTH_tt_Vector3* v);


// Append an item; p == 0 adds a centre item whose 0x90-byte block holds identity scales and, at +0x80,
// the average of the +0x80 positions of all items. Returns the new item's index; flag 0 rebuilds (fn_801AE498).
extern "C" long fn_801ADF38(void* self, void* p, long flag) {
    LRPItems* s = (LRPItems*)self;
    if (flag != 2) fn_801AE370(self);
    unsigned long idx = s->count;
    s->items[idx].src = p;
    if (p == 0) {
        char* obj = (char*)fn_8001CBD8(lbl_804A807C, 0x90);
        memset(obj, 0, 0x90);
        FLD(float, obj, 0x7C) = 1.0f;
        FLD(float, obj, 0x68) = 1.0f;
        FLD(float, obj, 0x54) = 1.0f;
        FLD(float, obj, 0x40) = 1.0f;
        FLD(float, obj, 0x3C) = 1.0f;
        FLD(float, obj, 0x28) = 1.0f;
        FLD(float, obj, 0x14) = 1.0f;
        FLD(float, obj, 0x00) = 1.0f;
        s->items[s->count].data = obj;
        s->items[s->count].obj = 0;
        s->items[s->count].flags &= ~5ul;
        MTH_tt_Vector3 v8;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&v8, &lbl_80428570);
        for (unsigned long i = 0; i < s->count; i++) {
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(
                &v8, &v8, (const MTH_tt_Vector3*)((char*)s->items[i].data + 0x80));
        }
        fn_80015FD4(&v8, &v8, 1.0f / (float)s->count);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)(obj + 0x80), &v8);
    } else {
        s->items[s->count].data = *(void**)p;
        s->items[s->count].obj = (char*)fn_80076DE4(lbl_8054DD84, (char*)p + 0x2C, 0x15, 0);
        if (s->items[s->count].obj != 0) {
            FLD(unsigned long, s->items[s->count].obj, 0x04) &= ~0x2ul;
            s->items[s->count].flags |= 0x4;
        } else {
            s->items[s->count].flags &= ~0x4ul;
        }
    }
    s->items[s->count].flag = flag;
    unsigned long old = s->count;
    s->count = old + 1;
    fn_801ADE24(self, (long)old, (long)&lbl_8054D1A8);
    fn_801ADED0(self, (long)old, (long)&lbl_8054D1AC);
    if (flag != 0) return (long)idx;
    fn_801AE498(self);
    return (long)idx;
}

// Remove the item with key == key (set flag 2 on its +0x58 object), then rebuild and call fn_801AE498.
// After the shift loop i has advanced to the new count, so the scan ends after the first removal (keys are unique).
// NONMATCHING: 97.3% saved-register numbering (target: s r29, key r30, i r31, offset r28)
extern "C" void fn_801AE174(void* self, unsigned long key) {
    char* s = (char*)self;
    fn_801AE370(self);
    unsigned long i = 0;
    while (i < FLD(unsigned long, s, 0x3D4)) {
        if (*(unsigned long*)(s + i * 0x38 + 0x60) == key) {
            char* obj = *(char**)(s + i * 0x38 + 0x58);
            if (obj != 0) FLD(unsigned long, obj, 0x04) |= 0x2;
            FLD(unsigned long, s, 0x3D4) -= 1;
            while (i < FLD(unsigned long, s, 0x3D4)) {
                fn_801AE240(s + i * 0x38 + 0x54, s + (i + 1) * 0x38 + 0x54);
                i++;
            }
            if (i != 0) i--;
        }
        i++;
    }
    fn_801AE498(self);
}

// Copy of one 0x38-byte item record (14 words).
extern "C" void fn_801AE240(void* dst, const void* src) {
    const unsigned long* s = (const unsigned long*)src;
    unsigned long* d = (unsigned long*)dst;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[12] = s[12];
    d[13] = s[13];
}

// Clear the count, rebuild the item from the universe table (fn_80076DE4 with type 0x15).
extern "C" void fn_801AE2C4(void* self) {
    char* s = (char*)self;
    fn_801AE370(self);
    unsigned long n = FLD(unsigned long, s, 0x30);
    FLD(unsigned long, s, 0x3D4) = 0;
    if (n != 0) {
        char* table = (char*)FLD(void*, *(void**)s, 0x18) + 0x2C;
        unsigned long o = fn_80076DE4(lbl_8054DD84, table, 0x15, 0);
        FLD(unsigned long, s, 0x3E0) = o;
        if (o == 0) {
            FLD(unsigned long, s, 0x30) = 0;
        } else {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)(o + 0x2F8), &lbl_80428570);
            if (FLD(unsigned long, FLD(char*, s, 0x3E0), 0x2B4) == 0) ShapeAdd__3DYNFUlUl(FLD(char*, s, 0x3E0), 0, 0);
            FLD(unsigned char, FLD(char*, FLD(char*, s, 0x3E0), 0x2B4), 0x01) = 1;
        }
    }
}

// Free the trailing item when its +0x24 is 2, then compact items with duplicate keys (the inner shift loop
// advances j to the new count, which ends the scan for that key).
extern "C" void fn_801AE370(void* self) {
    char* s = (char*)self;
    if (FLD(unsigned long, s, 0x3D4) != 0) {
        char* p = s + FLD(unsigned long, s, 0x3D4) * 0x38;
        if (FLD(long, p, 0x24) == 2) {
            fn_800403C4(lbl_804A807C, FLD(void*, p, 0x28));
            *(void**)(s + FLD(unsigned long, s, 0x3D4) * 0x38 + 0x28) = 0;
            *(void**)(s + FLD(unsigned long, s, 0x3D4) * 0x38 + 0x1C) = 0;
            *(void**)(s + FLD(unsigned long, s, 0x3D4) * 0x38 + 0x24) = 0;
            FLD(unsigned long, s, 0x3D4) -= 1;
        }
    }
    unsigned long i = 0;
    while (i < FLD(unsigned long, s, 0x3D4)) {
        unsigned long key = *(unsigned long*)(s + i * 0x38 + 0x60);
        unsigned long j = i + 1;
        while (j < FLD(unsigned long, s, 0x3D4)) {
            if (*(unsigned long*)(s + j * 0x38 + 0x60) == key) {
                FLD(unsigned long, s, 0x3D4) -= 1;
                while (j < FLD(unsigned long, s, 0x3D4)) {
                    fn_801AE240(s + j * 0x38 + 0x54, s + (j + 1) * 0x38 + 0x54);
                    j++;
                }
            }
            j++;
        }
        i++;
    }
}

// Rebuild the rope: point count from the mode (0/1 = segments of ptsPerSeg points between items,
// 2 = closed around a synthesized centre item), point arrays (fn_801AD950), constraint chain with its solver
// member pointers, item -> point/weight/constraint links, initial point positions (each point takes the
// position of the item that drives it, else the previous one), then 5 warm-up steps with the item flags
// 2 and 4 cleared, and fn_801AC174 on the owner.
// NONMATCHING: 99.4% logic per asm; only volatile-register numbering of the item-linking loop (target: items
// pointer/k/j in r6-r8, temporaries r3-r5) and the in-place accumulation of `prev` differ.
#pragma push
#pragma pool_data on
extern "C" void fn_801AE498(void* self) {
    // Entry 0 of the pooled ptmf table is the step literal first used in render_801AD198.cpp (same TU in the
    // original); naming it here keeps the table offsets of the entries used below.
    LRPRopeStep stepLit = &LRPRope::StepFn;
    LRPRope* s = (LRPRope*)self;
    fn_801AE370(self);
    if (s->count == 0) return;
    switch (s->mode) {
    case 0:
        s->nPoints = s->ptsPerSeg;
        if (s->count > 2) s->nPoints += (s->count - 2) * s->ptsPerSeg;
        break;
    case 1:
        s->nPoints = s->ptsPerSeg;
        if (s->count > 2) {
            fn_801ADF38(self, s->items[0].src, 1);
            s->nPoints += (s->count - 2) * s->ptsPerSeg;
        }
        break;
    case 2:
        s->nPoints = s->ptsPerSeg * s->count;
        fn_801ADF38(self, 0, 2);
        break;
    }
    s->nConstraints = s->nPoints - 1;
    fn_801AD950(self, s->nPoints);
    switch (s->mode) {
    case 0:
    case 1: {
        for (unsigned long i = 0; i < (unsigned long)s->nConstraints; i++) {
            s->constraints[i].a = &s->pos[i];
            s->constraints[i].b = &s->pos[i + 1];
            s->constraints[i].k14 = s->k10;
            s->constraints[i].wa = &s->weights[i];
            s->constraints[i].wb = &s->weights[i + 1];
            if (s->alt != 0) s->constraints[i].solve = &LRPConstraint::SolveA;
            else s->constraints[i].solve = &LRPConstraint::SolveB;
            if (i < (unsigned long)s->nConstraints - 1) s->constraints[i].next = &s->constraints[i] + 1;
            else s->constraints[i].next = 0;
        }
        LRPItem* it = s->items;
        unsigned long k = 0;
        for (unsigned long j = 0; j < s->count; j++) {
            LRPItem* cur = it;
            cur->w30 = &s->weights[k];
            cur->c14 = &s->constraints[k];
            it++;
            cur->p10 = &s->pos[k];
            k = k + s->ptsPerSeg - 1;
        }
        s->items[s->count - 1].c14 = 0;
        break;
    }
    case 2: {
        unsigned long k = 0;
        s->items[s->count - 1].p10 = s->pos;
        s->items[s->count - 1].w30 = s->weights;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(s->items[s->count - 1].p10,
                                                 (MTH_tt_Vector3*)((char*)s->items[s->count - 1].data + 0x80));
        LRPConstraint* prev = 0;
        s->items[s->count - 1].c14 = 0;
        unsigned long n1 = s->ptsPerSeg - 1;
        for (unsigned long j = 0; j < s->count - 1; j++) {
            s->items[j].c14 = &s->constraints[k];
            long toggle = 0;
            for (unsigned long m = 0; m < n1; m++) {
                s->constraints[k + m].a = &s->pos[m + k];
                s->constraints[k + m].b = &s->pos[m + k + 1];
                s->constraints[k + m].k14 = s->k10;
                s->constraints[k + m].wa = &s->weights[m + k];
                s->constraints[k + m].wb = &s->weights[m + k + 1];
                s->constraints[k + m].next = 0;
                if (prev != 0) prev->next = s->constraints + m + k;
                prev = s->constraints + m;
                prev += k;
                if (s->alt != 0) {
                    if (toggle != 0) prev->solve = &LRPConstraint::SolveA;
                    else prev->solve = &LRPConstraint::SolveB;
                    toggle = (toggle == 0);
                } else {
                    prev->solve = &LRPConstraint::SolveB;
                }
            }
            unsigned long cnt = s->count;
            if (j < cnt - 2) {
                unsigned long e = n1 + k + 1;
                s->constraints[k + n1].a = s->pos;
                s->constraints[k + n1].b = &s->pos[e];
                s->constraints[k + n1].k14 = s->k10;
                s->constraints[k + n1].wa = s->weights;
                s->constraints[k + n1].wb = &s->weights[e];
                s->constraints[k + n1].next = 0;
                prev = s->constraints + k + n1;
                if (j != 0) s->items[j].c14--;
                if (s->alt != 0) s->constraints[k + n1].solve = &LRPConstraint::SolveA;
                else s->constraints[k + n1].solve = &LRPConstraint::SolveB;
                k += s->ptsPerSeg;
                s->items[j].w30 = &s->weights[k - 1];
                s->items[j].p10 = &s->pos[k - 1];
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(s->items[j].p10, (MTH_tt_Vector3*)((char*)s->items[j].data + 0x80));
            } else if (j < cnt - 1) {
                if (j != 0) s->items[j].c14--;
                k += s->ptsPerSeg;
                s->items[j].w30 = &s->weights[k - 1];
                s->items[j].p10 = &s->pos[k - 1];
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(s->items[j].p10, (MTH_tt_Vector3*)((char*)s->items[j].data + 0x80));
            }
        }
        break;
    }
    }
    MTH_tt_Vector3 v = *(MTH_tt_Vector3*)((char*)s->items[0].data + 0x80);
    for (unsigned long i = 0; i < s->nPoints; i++) {
        for (unsigned long e = 0; e < s->count; e++) {
            if (s->items[e].p10 == &s->pos[i]) {
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&v, (MTH_tt_Vector3*)((char*)s->items[e].data + 0x80));
                break;
            }
        }
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&s->pos[i], &v);
    }
    memcpy(s->oldPos, s->pos, s->nPoints * sizeof(MTH_tt_Vector3));
    unsigned long* saved = (unsigned long*)fn_80040290(lbl_804A807C, s->count * 4);
    for (unsigned long i = 0; i < s->count; i++) {
        saved[i] = s->items[i].flags;
        s->items[i].flags &= ~6ul;
    }
    for (unsigned long i = 0; i < 5; i++) {
        fn_801AECC4(self);
        fn_801AEFDC(self);
    }
    for (unsigned long i = 0; i < s->count; i++) s->items[i].flags = saved[i];
    fn_80040488(lbl_804A807C, saved);
    fn_801AC174(*(void**)self);
}

#pragma pop

// Clamp the step to 1/60 s, update the derived arrays, render the ROPe system when its flag is set.
// (A named zero compared as `f1 == z` keeps the operand order of the target's fcmpu; `||` gives its branch layout.)
extern "C" void fn_801AEC3C(void* self, float* dt) {
    float z, f1;
    f1 = *dt;
    z = 0.0f;
    if (f1 == z || FLD(long, self, 0x3D4) == 0) return;
    float f0;
    if (f1 > 0.016666668f) f0 = 0.016666668f;
    else f0 = f1;
    FLD(float, self, 0x3F4) = f0;
    fn_801AECC4(self);
    fn_801AEFDC(self);
    if (FLD(unsigned long, *(void**)self, 0x664) != 0) Render__10ROPeSystemFv(self);
}

// Two arrays (+0x3E4 A, +0x3E8 B, count +0x3D8) updated per item: spring step with dt = +0x3F4.
extern "C" void fn_801AECC4(void* self) {
    char* s = (char*)self;
    float f0 = FLD(float, s, 0x3F4);
    MTH_tt_Vector3* A = FLD(MTH_tt_Vector3*, s, 0x3E4);
    MTH_tt_Vector3* B = FLD(MTH_tt_Vector3*, s, 0x3E8);
    MTH_tt_Vector3 t20;
    fn_80015FD4(&t20, (MTH_tt_Vector3*)(s + 0x44), f0 * f0);
    for (unsigned long i = 0; i < FLD(unsigned long, s, 0x3D8); i++) {
        MTH_tt_Vector3 v = *A;
        MTH_tt_Vector3 d;
        fn_80010CE0(&d, &v, B);
        fn_80015FD4(&d, &d, FLD(float, s, 0x08));
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&d, &d, &t20);
        MTH_tt_Vector3* a = A++;
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(a, a, &d);
        MTH_tt_Vector3* b = B++;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(b, &v);
    }
}

// Verlet-style step on two vectors (+0x0C, +0x10) with factors from +0x18, +0x1C, +0x14.
extern "C" void fn_801AED94(void* self, float* p1, float* p2) {
    char* s = (char*)self;
    float f31 = *FLD(float*, s, 0x18);
    float f30 = *FLD(float*, s, 0x1C);
    MTH_tt_Vector3* r31;
    MTH_tt_Vector3* r30;
    r30 = FLD(MTH_tt_Vector3*, s, 0x10);
    r31 = FLD(MTH_tt_Vector3*, s, 0x0C);
    MTH_tt_Vector3 t20, t14, t8;
    fn_80010CE0(&t20, r30, r31);
    float dot = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t20, &t20);
    float f3 = FLD(float, s, 0x14);
    float t = dot + f3;
    float k = (f3 * *p1) / (t * (f31 + f30));
    fn_80015FD4(&t14, &t20, k);
    fn_80015FD4(&t8, &t20, *p2);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t20, &t14, &t8);
    fn_80015FD4(&t14, &t20, f31);
    fn_80015FD4(&t8, &t20, f30);
    fn_80010CE0(r31, r31, &t14);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(r30, r30, &t8);
}

// Same shape as fn_801AED94 with the other factor order.
extern "C" void fn_801AEEB0(void* self, float* p1, float* p2) {
    char* s = (char*)self;
    MTH_tt_Vector3* r31 = FLD(MTH_tt_Vector3*, s, 0x0C);
    MTH_tt_Vector3* r30 = FLD(MTH_tt_Vector3*, s, 0x10);
    MTH_tt_Vector3 t20, t14, t8;
    fn_80010CE0(&t20, r30, r31);
    float dot = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t20, &t20);
    float f2 = FLD(float, s, 0x14);
    float den = dot + f2;
    float k = (f2 * *p1) / den;
    fn_80015FD4(&t14, &t20, k);
    fn_80015FD4(&t8, &t20, *p2);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t20, &t14, &t8);
    fn_80010CE0(r31, r31, &t20);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(r30, r30, &t20);
}

// Constraint pass: every constraint record (stride 0x24 at +0x50, count +0x3F0, at least one) calls its own
// solver through the pointer-to-member at its +0x00 (fn_801AED94 / fn_801AEEB0) with (&self->k08, -0.5 * k08).
extern "C" void fn_801AEF6C(void* self) {
    char* s = (char*)self;
    float* k = (float*)(s + 0x08);
    float h = -0.5f * *k;
    LRPConstraint* c = FLD(LRPConstraint*, s, 0x50);
    long n = FLD(long, s, 0x3F0);
    do {
        LRPConstraint* cur = c;
        c++;
        (cur->*(cur->solve))(k, &h);
    } while (--n != 0);
}

// Per-frame rope update: item anchors (+0x18 = matrix * v14, +0x24 = +0x18 + matrix translation), solver
// iterations (pins anchored items, runs the +0x3F8 step), then writes the result back to the items
// (modifier objects get a velocity, flag 2 while ModifierApply runs) and, for a rigid segment, places
// the segment object between the two ends of every constraint.
// NONMATCHING: 96.9% logic per asm; register coloring only (self r27 vs r23, min height f31 vs f30; the lfs f31
// constants sit one instruction earlier). lbl_80428570 must be const so that the zero-vector words are hoisted
// into registers like the original; the unused `vzero` keeps the original's stack slot order.
extern "C" void fn_801AEFDC(void* self) {
    LRPRope* s = (LRPRope*)self;
    float m;
    LRPItem* it = s->items;
    if (s->mode == 2) {
        m = 0.0f;
        if (s->rigid == 0) {
            unsigned long n = s->count - 1;
            for (unsigned long i = 0; i < n; i++) {
                m += FLD(float, it->data, 0x88);
                it++;
            }
            m = m / (float)n;
            FLD(float, it->data, 0x88) = m;
            m = 3.4028235e38f;
        }
        it = s->items;
        for (unsigned long i = 0; i < s->count; i++) {
            MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(
                &it->v18, (const MTH_tt_Matrix44*)((char*)it->data + 0x40), &s->v14);
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&it->v24,
                &it->v18, (const MTH_tt_Vector3*)((char*)it->data + 0x80));
            if (s->rigid == 0 && m > FLD(float, it->data, 0x88)) m = FLD(float, it->data, 0x88);
            it++;
        }
        if (s->rigid == 0) {
            for (unsigned long i = 0; i < s->nPoints; i++) {
                MTH_tt_Vector3* v = &s->pos[i];
                if (v->z < m) v->z = m;
            }
            MTH_tt_Vector3* v = s->items[(long)s->count - 1].p10;
            if (v->z < m) v->z = m;
        }
    } else {
        for (unsigned long i = 0; i < s->count; i++) {
            MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(
                &it->v18, (const MTH_tt_Matrix44*)((char*)it->data + 0x40), &s->v14);
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&it->v24,
                &it->v18, (const MTH_tt_Vector3*)((char*)it->data + 0x80));
            it++;
        }
    }
    unsigned long iterations = s->iterations;
    for (unsigned long j = 0; j < iterations; j++) {
        LRPItem* p = s->items;
        for (unsigned long i = 0; i < s->count; i++) {
            if (p->src != 0 && (p->flags & 8)) {
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(p->p10,
                                                         &p->v24);
            }
            p++;
        }
        (s->*(s->step))();
    }
    LRPItem* q = s->items;
    for (unsigned long i = 0; i < s->count; i++) {
        if (!(q->flags & 2)) {
            if (q->flags & 4) {
                char* mdf = q->obj;
                FLD(unsigned long, mdf, 0x04) |= 2;
                ModifierApply__3ViDFP3MDFP3OBJ(lbl_8054DD84, mdf, q->src);
                FLD(unsigned long, mdf, 0x04) &= ~2ul;
            }
        } else {
            MTH_tt_Vector3 d;
            fn_80010CE0(&d, q->p10, &q->v18);
            if (q->flags & 4) {
                char* mdf = q->obj;
                MTH_tt_Vector3* speed = (MTH_tt_Vector3*)(mdf + 0x310);
                MTH_tt_Vector3 v;
                fn_80010CE0(&v, &d, (MTH_tt_Vector3*)((char*)q->data + 0x80));
                fn_80015FD4(&v, &v, (0.0f == lbl_8054DBB8) ? 0.0f : (float)__fres(lbl_8054DBB8));
                MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(speed, speed, &v);
                FLD(unsigned long, mdf, 0x04) |= 2;
                ModifierApply__3ViDFP3MDFP3OBJ(lbl_8054DD84, mdf, q->src);
                FLD(unsigned long, mdf, 0x04) &= ~2ul;
            } else {
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)((char*)q->data + 0x80), &d);
            }
        }
        q++;
    }
    if (s->rigid != 0) {
        for (unsigned long i = 0; i < s->count; i++) {
            LRPItem* r = &s->items[i];
            if (r->src != 0) {
                char* o = (char*)fn_80076DE4(lbl_8054DD84, (char*)r->src + 0x2C, 0x14, 0);
                if (o != 0) {
                    if (FLD(unsigned long, o, 0x04) & 2) r->flags |= 1;
                    else r->flags &= ~1ul;
                    FLD(unsigned long, o, 0x04) &= ~2ul;
                }
            }
        }
        LRPConstraint* c = s->constraints;
        long n = s->nConstraints;
        MTH_tt_Vector3 vzero = lbl_80428570;
        float half = 0.5f;
        do {
            LRPConstraint* cur = c;
            MTH_tt_Vector3* a = cur->a;
            c++;
            MTH_tt_Vector3* b = cur->b;
            MTH_tt_Vector3 dir;
            MTH_tt_Vector3 d;
            unsigned long k = s->nPoints;
            MTH_tt_Vector3* ak = a + k;
            fn_80010CE0(&d, b + k, ak);
            fn_80015FD4(&d, &dir, half * fn_801AF5A8(&dir, &d));
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&d, &d, ak);
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(
                (MTH_tt_Vector3*)(pt_GetMatrixOld__3OBJFv(FLD(void*, s->body, 0x18)) + 0x80), &d);
            fn_80010CE0(&d, b, a);
            float h = half * fn_801AF5A8(&dir, &d);
            fn_80015FD4(&d, &dir, h);
            FLD(float, FLD(char*, s->body, 0x2B4), 0x0C) = h;
            FLD(float, FLD(char*, s->body, 0x2B4), 0x10) = h;
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&dir, &d, a);
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(pt_GetTranslation__3OBJFUl(FLD(void*, s->body, 0x18), 1), &dir);
            MTH_tt_Vector3 t = lbl_80428570;
            MTH_M_VecCopy((MTH_tt_Vector3*)(s->body + 0x310), &t);
            fn_800A0D10(s->body);
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&dir, pt_GetTranslation__3OBJFUl(FLD(void*, s->body, 0x18), 1));
            fn_80010CE0(a, &dir, &d);
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(b, &dir, &d);
        } while (--n != 0);
        for (unsigned long i = 0; i < s->count; i++) {
            LRPItem* r = &s->items[i];
            if (r->flags & 1) {
                char* o = (char*)fn_80076DE4(lbl_8054DD84, (char*)r->src + 0x2C, 0x14, 0);
                FLD(unsigned long, o, 0x04) |= 2;
            }
        }
    }
}

// out = v / |v| (one Newton step on frsqrte); returns |v| (out = 0 and 0 returned when v == 0).
extern "C" float fn_801AF5A8(MTH_tt_Vector3* out, const MTH_tt_Vector3* v) {
    register const MTH_tt_Vector3* pv = v;
    register float d;
    register float l2;
    register float sq;
    asm {
        psq_l sq, 0(pv), 0, 0
        lfs l2, 8(pv)
        ps_mul sq, sq, sq
        ps_madd l2, l2, l2, sq
        ps_sum0 d, l2, sq, sq
    }
    if (0.0f != d) {
        register float c3 = 3.0f;
        register float c05 = 0.5f;
        register float inv, h, t, e;
        asm {
            frsqrte e, d
            fmuls t, e, e
            fmuls h, e, c05
            fnmsubs t, t, d, c3
            fmuls inv, t, h
        }
        d = 1.0f / inv;
        fn_80015FD4(out, v, inv);
    } else {
        out->z = 0.0f;
        out->y = 0.0f;
        out->x = 0.0f;
    }
    return d;
}

// Append an item to the self item array (count +0x3D4, items at self + i*0x38): p is the source record (its first word
// is the key), or 0 for a freshly allocated 0x90-byte object. Returns the index of the new item.

// Two flag words at +0x664/+0x668 become (x == 0); then fn_801AC174 (if +0x668 != 0) or fn_801AC364.
// (*h is re-read for each access: the stores may alias it.)
extern "C" void fn_801AF634(char** h) {
    FLD(unsigned long, *h, 0x668) = FLD(unsigned long, *h, 0x668) == 0;
    FLD(unsigned long, *h, 0x664) = FLD(unsigned long, *h, 0x664) == 0;
    if (FLD(unsigned long, *h, 0x668) != 0) fn_801AC174(*h);
    else fn_801AC364(*h);
}

// Base ctor, vptr store, 0xE4-byte sub-object at +0x24, short type 0x41 at +0x0A, flag +0x3C, zeroed +0x2C..0x3B.
// fn_80079810 takes the sub-object as its second argument; the float at +0x28 starts at 1.0f (lbl_8054F078).
extern "C" LRP* __ct__3LRPFv(void* self) {
    fn_80120F20(self);
    FLD(void*, self, 0x00) = lbl_8044ECB0;
    FLD(unsigned char, self, 0x3C) = 0;
    FLD(short, self, 0x0A) = 0x41;
    void* sub = fn_80076B78(0xE4);
    if (sub != 0) sub = fn_80285840(sub);
    FLD(void*, self, 0x24) = sub;
    fn_80079810(lbl_8054DD84, sub);
    sub = FLD(void*, self, 0x24);
    FLD(unsigned char, sub, 0x01) = 0x10;
    FLD(float, self, 0x28) = 1.0f;
    memset((char*)self + 0x2C, 0, 0x10);
    return (LRP*)self;
}

// Deleting dtor: vptr, free the sub-object, free self when flag > 0.
extern "C" void* __dt__3LRPFv(void* self, short flag) {
    if (self != 0) {
        void* sub = FLD(void*, self, 0x24);
        FLD(void*, self, 0x00) = lbl_8044ECB0;
        if (sub != 0) {
            fn_800403C4(lbl_804A807C, sub);
            FLD(void*, self, 0x24) = 0;
        }
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Remove this from the universe list: swap-remove with the last entry (TOOvector::bFindRemove shape).
extern "C" void fn_801AF78C(void* self) {
    unsigned long flags = FLD(unsigned long, self, 0x04);
    if ((flags & 0x10000) == 0) return;
    FLD(unsigned long, self, 0x04) = flags & ~0x10000ul;
    LRPList* L = (LRPList*)((char*)lbl_8054DD84 + 0x4BE4);
    if (L->count == 0) return;
    LRP** last = L->data + (L->count - 1);
    LRP** p = L->data;
    for (; p <= last; p++) {
        if (*(void**)p == self) {
            if (p < last) *p = *last;
            fn_801AF818(L, L->count - 1);
            return;
        }
    }
}

// Set the count of a TOOvector (growing the capacity when needed).
extern "C" void fn_801AF818(LRPList* v, unsigned long n) {
    if (n > v->max) v->SetMaxSize(n);
    v->count = n;
}

// Put this into the universe list (flags |= 0x10000).
void LRP::Register(unsigned long arg) {
    if (FLD(unsigned long, this, 0x04) & 0x10000) {
        if (arg == 0) return;
        fn_801AF78C(this);
    }
    FLD(unsigned long, this, 0x04) |= 0x10000;
    LRPList* L = (LRPList*)((char*)lbl_8054DD84 + 0x4BE4);
    int ok;
    if (L->data == 0 || L->count == L->max) {
        unsigned long m = L->max;
        unsigned long c = ((m * 3) >> 1) + 4;
        unsigned long c2 = m * 2;
        if (c > c2) c = c2;
        if (c < 4) c = 4;
        ok = L->SetMaxSize(c);
    } else {
        ok = 1;
    }
    if (ok) {
        L->data[L->count] = this;
        fn_801AF818(L, L->count + 1);
    }
    FLD(long, lbl_8054DD84, 0x4BF0) = 1;
}

// Static: use mdf if given, else allocate and construct a new LRP; owner goes to +0x18.
LRP* LRP::spo_GetNewLRPInstance(OBJ* owner, MDF* mdf) {
    LRP* r;
    if (mdf != 0) {
        r = (LRP*)mdf;
    } else {
        r = (LRP*)fn_80076B78(0x40);
        if (r != 0) r = __ct__3LRPFv(r);
    }
    FLD(OBJ*, r, 0x18) = owner;
    return r;
}

LRP* LRP::po_GetNewInstance(OBJ* owner, MDF* mdf) {
    return spo_GetNewLRPInstance(owner, mdf);
}

struct LRPVirt { virtual void fdtor(long flag); };
void LRP::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        fn_801AF78C(this);
        fn_80120F5C(this, a, b);
        if (a != 0 && this != 0) {
            ((LRPVirt*)this)->fdtor(1);
        }
    }
}

// Member-function targets of the ptmf literals in fn_801AE498 (forwarders to the extern "C" bodies above; they exist
// so that the literals have real targets in a native build).
void LRPConstraint::SolveA(float* k, float* h) { fn_801AED94(this, k, h); }
void LRPConstraint::SolveB(float* k, float* h) { fn_801AEEB0(this, k, h); }
void LRPRope::StepFn() { fn_801AEF6C(this); }
