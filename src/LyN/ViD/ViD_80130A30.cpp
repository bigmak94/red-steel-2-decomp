// Engine: TRG skidmarks (tire marks). Object layout: TRG+0x244 = skid data (TRG_tt_Skid_), links stride 0x54.
// Real names from the R4 hints: TRG::Skidmarks_*. Several helpers are still fn_ (not renamed yet).
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                                     // SCR_Pop_i32
extern "C" void fn_801309F0(void* head, long value);
extern "C" void* fn_80076DE4(void* universe, void* base, unsigned long hi, unsigned long lo);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);   // vector set
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80033584(void* d, const void* s);
extern "C" void fn_8003A7FC(void* d, const void* s);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* data);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long fn_8002CCDC(void** buf, long kind, long a, long b);
extern "C" float fn_8002CE54(void** buf, long kind, long a);
extern "C" void fn_800312A4(void* obj, void** slot, void* cb, void* ctx, long flag);
extern "C" unsigned long fn_80026B40(unsigned long v);
extern "C" void* fn_802CC540(long idx);
extern "C" unsigned long fn_802A61DC(float f);                     // __cvt_fp2unsigned
extern "C" void MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref(void* ref);
extern "C" void* fn_8028259C(void* k);
extern "C" void fn_802825BC(void* k, void* a);
extern "C" void fn_8028006C(void* k, void* a);
extern "C" float MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(const MTH_tt_Curve* c, float t);
extern "C" void MTH_CurveDestroyFile__FP12MTH_tt_Curve(MTH_tt_Curve* c);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void* memset(void* p, long c, unsigned long n);

extern char* lbl_8054DD84;      // universe pointer
extern void* lbl_8054DD80;      // context for curve loading
extern char* lbl_8054DDF0;      // manager base: the code adds 0x20000 to this value
extern void* lbl_804A807C;      // skidmark heap (0x480 bytes)
extern void* lbl_80424200;      // vector constant (0x10 bytes)
extern float lbl_8054F060;      // 0.0f
extern float lbl_8054F078;      // 1.0f
extern float lbl_8054F0DC;
extern float lbl_8054FA70;
extern float lbl_8054DBB8;      // per-link age step
extern double lbl_8054F058;
extern double lbl_8054F340;
extern float lbl_8054F1B0;
extern double lbl_8054FA78;

// Skidmark link (stride 0x54): one segment of the trail. Offsets verified against the asm.
struct TRG_tt_Skid_Link_ {
    MTH_tt_Vector3 p00;     // 0x00
    MTH_tt_Vector3 p0c;     // 0x0C
    MTH_tt_Vector3 p18;     // 0x18
    MTH_tt_Vector3 p24;     // 0x24
    float f30;              // 0x30
    unsigned long a34;      // 0x34
    short s38;              // 0x38
    char pad3a[2];          // 0x3A
    unsigned long a3c;      // 0x3C flags (bit 0x8 = active)
    float f40;              // 0x40
    unsigned long a44;      // 0x44
    unsigned long a48;      // 0x48 index of the next link
    unsigned long a4c;      // 0x4C state (1 = special)
    float f50;              // 0x50 age
};

// Skidmark data at TRG+0x244.
struct TRG_tt_Skid_ {
    unsigned long a00;      // 0x00 (set to 1 by the constructor path)
    unsigned long a04;      // 0x04 state (-1 = idle, 1 = start, 2 = running)
    float f08;              // 0x08
    char pad0c[0x18];       // 0x0C..0x23
    float f24;              // 0x24
    float f28;              // 0x28 threshold
    float f2c;              // 0x2C accumulator
    unsigned long a30;      // 0x30 index of the current link
    unsigned long a34;      // 0x34 capacity
    unsigned long a38;      // 0x38 active link count
    unsigned long a3c;      // 0x3C count (also used as the 64-byte record table pointer in fn_80130B08)
    unsigned long a40;      // 0x40
    unsigned long a44;      // 0x44 head index
    unsigned long a48;      // 0x48 tail/second index
    unsigned long a4c;      // 0x4C flag
    unsigned long a50;      // 0x50 flag (set at start, cleared by ComputeLink)
    unsigned long a54;      // 0x54
    unsigned long a58;      // 0x58 mask-able value
    MTH_tt_Vector3 v5c;     // 0x5C reference position
    MTH_tt_Vector3 v68;     // 0x68
    MTH_tt_Vector3 v74;     // 0x74
    unsigned long a80;      // 0x80
    unsigned long a84;      // 0x84
    MTH_tt_Curve* c88;      // 0x88
    MTH_tt_Curve* c8c;      // 0x8C
    TRG_tt_Skid_Link_* links; // 0x90
    char pad94[4];          // 0x94
    unsigned long a98;      // 0x98
    char pad9c[4];          // 0x9C
};

// Trail object. Only the fields used by this file are named; K3D DumObj at 0x228 (geometry at +0x10).
struct K3D_geometric { void SynchroniseITindex(); };
// DumObj at TRG+0x228 (18 bytes): geometry at +0x10 (TRG+0x238), state at +0x14 (TRG+0x23C).
struct K3D_tt_DumObj_ { char pad00[0x10]; K3D_geometric* geom; unsigned long state; };
struct K3D {
    void DO_NeedGeom(K3D_tt_DumObj_* d, unsigned long a, unsigned long b, unsigned long c);
    void DO_NeedElem(K3D_tt_DumObj_* d, unsigned long a, unsigned long b);
    void DrawCurrentMaskOr(unsigned long m);
};
extern K3D* lbl_8054E178;       // K3D render root
extern MTH_tt_Matrix44 MTH_gt_TrMatrixIdentity;

struct TRG {
    char pad000[0x04];
    char pad004[0x68];      // 0x04 (returned by fn_80130A30 as this+4)
    char m6c[0x10];         // 0x6C (address passed to the K3D matrix slot)
    unsigned long a7c;      // 0x7C
    char pad080[0xA4];      // 0x80..0x123
    void* p124;             // 0x124
    char pad128[4];
    void* p12c;             // 0x12C
    char pad130[0xEC];      // 0x130..0x21B
    void* p220;             // 0x220
    unsigned long a224;     // 0x224
    K3D_tt_DumObj_ dum228;  // 0x228..0x23F (state at 0x23C)
    char pad240[4];
    TRG_tt_Skid_* skid;     // 0x244
    void Skidmarks_AllocLink();
    void Skidmarks_ComputeLink(TRG_tt_Skid_Link_* a, TRG_tt_Skid_Link_* b, MTH_tt_Matrix44* out);
    void Skidmarks_Render();
    void Skidmarks_Duplicate(TRG* other);
    unsigned long* Skidmarks_LoadFromBuffer(unsigned long* buf, unsigned long count);
    void Skidmarks_IFVSeti(long id, long v);
    long Skidmarks_IFVGeti(long id);
    void Skidmarks_IFVSetf(long id, float v);
};

#define TRG_MGR ((char*)lbl_8054DDF0 + 0x20000)   // manager block: the code adds 0x20000 to the global's value
#define TRG_HEAP lbl_804A807C

// Pops a TRG from the manager's list (head at +0x380C, next at +0x3810) and hands it to 'fn' with the script value.
extern "C" void fn_80130B08(TRG* h, unsigned long idx);
extern "C" unsigned long fn_80130C14(TRG* h, unsigned long idx);
extern "C" void fn_80131308(TRG* t);
extern "C" void fn_80130F6C(TRG* t, TRG_tt_Skid_Link_* l);
extern "C" void fn_80131244(TRG* t, TRG_tt_Skid_Link_* l);

// NONMATCHING: 85% manager pop: register allocation of the base pointer and args differs
extern "C" void* fn_80130A30(TRG* t) {
    unsigned long w = *(unsigned long*)(TRG_MGR + 0x380C);
    if (w & 1) {
        if (w & 0x10000) {
            char* u = lbl_8054DD84;
            char* base = *(char**)(u + 0xC) + 0x18;
            *(void**)(TRG_MGR + 0x380C) = fn_80076DE4(u, base, (w & 0xFFFF0000) >> 17, (w & 0xFFFF) >> 1);
        } else {
            char* base = *(char**)(TRG_MGR + 0x3804) + 0x2C;
            *(void**)(TRG_MGR + 0x380C) = fn_80076DE4(lbl_8054DD84, base, (w & 0xFFFF0000) >> 17, (w & 0xFFFF) >> 1);
        }
    }
    void* head = *(void**)(TRG_MGR + 0x380C);
    *(void**)(TRG_MGR + 0x380C) = *(void**)(TRG_MGR + 0x3810);
    fn_801309F0(head, fn_8007E2C0());
    return (char*)t + 4;
}

// NONMATCHING: 85% manager pop: register allocation of the base pointer and args differs
extern "C" void* fn_80130B3C(TRG* t) {
    unsigned long w = *(unsigned long*)(TRG_MGR + 0x380C);
    if (w & 1) {
        if (w & 0x10000) {
            char* u = lbl_8054DD84;
            char* base = *(char**)(u + 0xC) + 0x18;
            *(void**)(TRG_MGR + 0x380C) = fn_80076DE4(u, base, (w & 0xFFFF0000) >> 17, (w & 0xFFFF) >> 1);
        } else {
            char* base = *(char**)(TRG_MGR + 0x3804) + 0x2C;
            *(void**)(TRG_MGR + 0x380C) = fn_80076DE4(lbl_8054DD84, base, (w & 0xFFFF0000) >> 17, (w & 0xFFFF) >> 1);
        }
    }
    void* head = *(void**)(TRG_MGR + 0x380C);
    *(void**)(TRG_MGR + 0x380C) = *(void**)(TRG_MGR + 0x3810);
    fn_80130B08((TRG*)head, fn_8007E2C0());
    return (char*)t + 4;
}

// Clears the active flag of record idx (64-byte records at skid+0x3C, count at skid+0x08). Defined after its caller.
// NONMATCHING: 99.8% one register differs in the record store
extern "C" void fn_80130B08(TRG* h, unsigned long idx) {
    if (h->dum228.state != 4) return;
    TRG_tt_Skid_* s = h->skid;
    if (idx >= *(unsigned long*)&s->f08) return;
    *(unsigned long*)((char*)s->a3c + (idx << 6) + 0x20) = 0;
}

// NONMATCHING: 85% manager pop: register allocation of the base pointer and args differs
extern "C" void* fn_80130C54(TRG* t) {
    unsigned long w = *(unsigned long*)(TRG_MGR + 0x380C);
    if (w & 1) {
        if (w & 0x10000) {
            char* u = lbl_8054DD84;
            char* base = *(char**)(u + 0xC) + 0x18;
            *(void**)(TRG_MGR + 0x380C) = fn_80076DE4(u, base, (w & 0xFFFF0000) >> 17, (w & 0xFFFF) >> 1);
        } else {
            char* base = *(char**)(TRG_MGR + 0x3804) + 0x2C;
            *(void**)(TRG_MGR + 0x380C) = fn_80076DE4(lbl_8054DD84, base, (w & 0xFFFF0000) >> 17, (w & 0xFFFF) >> 1);
        }
    }
    void* head = *(void**)(TRG_MGR + 0x380C);
    *(void**)(TRG_MGR + 0x380C) = *(void**)(TRG_MGR + 0x3810);
    fn_80130C14((TRG*)head, fn_8007E2C0());
    return (char*)t + 4;
}

// Reads record idx of the trail (0 when out of range). Defined after its caller.
// NONMATCHING: 99.9% one register differs in the record load
extern "C" unsigned long fn_80130C14(TRG* h, unsigned long idx) {
    if (h->dum228.state != 4) return 0;
    TRG_tt_Skid_* s = h->skid;
    if (idx >= *(unsigned long*)&s->f08) return 0;
    return *(unsigned long*)((char*)s->a3c + (idx << 6) + 0x20);
}

// Destroys the trail data of a TRG (curves, link table, skid block).
// NONMATCHING: 88.5% skid reloads and the curve/link free order
extern "C" void fn_80130D2C(TRG* t) {
    if (!t->skid) return;
    MTH_CurveDestroyFile__FP12MTH_tt_Curve(t->skid->c88);
    MTH_CurveDestroyFile__FP12MTH_tt_Curve(t->skid->c8c);
    if (t->skid->links) {
        fn_800403C4(TRG_HEAP, t->skid->links);
        t->skid->links = 0;
    }
    fn_800403C4(TRG_HEAP, t->skid);
    t->skid = 0;
}

// Resets the trail: links cleared, state set up for a new run.
// NONMATCHING: 63.4% link loop reloads and stores not reproduced in full
extern "C" void fn_80130DB4(TRG* t) {
    t->p220 = t->skid;
    t->skid->a98 = 0;
    TRG_tt_Skid_* s = t->skid;
    s->f2c = lbl_8054F060;
    s->a30 = (unsigned long)-1;
    s->a44 = (unsigned long)-1;
    s->a48 = 0;
    s->a38 = 0;
    s->a3c = 0;
    s->a80 = 0;
    s->a04 = (unsigned long)-1;
    if (s->a34 == 0) return;
    if (s->links == 0) return;
    for (unsigned long i = 0; i < s->a34; ++i) {
        TRG_tt_Skid_Link_* L = &s->links[i];
        L->a3c &= ~0x8UL;
        L->f40 = lbl_8054F060;
        L->a48 = 0;
        L->a4c = 0;
        L->f50 = lbl_8054F060;
    }
    t->skid->a98 = 1;
}

// Initial values of a new trail.
// NONMATCHING: 75.9% float constant loads and vector setup order
extern "C" void fn_80130E90(TRG* t) {
    t->skid->links = 0;
    t->skid->a58 = (unsigned long)-1;
    t->skid->a54 = 0;
    t->skid->f24 = lbl_8054FA70;
    t->skid->a34 = 0;
    t->skid->f08 = lbl_8054F078;
    t->skid->f28 = lbl_8054F0DC;
    t->skid->a84 = 0;
    t->skid->a4c = 0;
    t->skid->c88 = 0;
    t->skid->c8c = 0;
    t->skid->a00 = 1;
    fn_80017540(&t->skid->v68, lbl_8054F060, lbl_8054F060, lbl_8054F078);
    fn_80017540(&t->skid->v74, lbl_8054F078, lbl_8054F060, lbl_8054F060);
    t->skid->a98 = 0;
}

// Per-frame update of the links: advances the age and recomputes the widths from the curves.
// NONMATCHING: 68% curve clamp (fsel) approximated, loop register use differs
extern "C" void fn_80130FFC(TRG* t) {
    float f27 = lbl_8054DBB8;
    for (unsigned long i = 0; i < t->skid->a38; ++i) {
        TRG_tt_Skid_* s = t->skid;
        TRG_tt_Skid_Link_* L = &s->links[i];
        if ((s->a4c & 1) && s->c88) {
            L->a44 = s->a58;
            L->a44 &= ~0xFFUL;
            float c = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(s->c88, L->f50);
            float x = (float)(unsigned char)(t->skid->a58) * c;
            float d = (x >= lbl_8054F060) ? x : lbl_8054F340;
            float y = lbl_8054F1B0 - d;
            float z = (y >= lbl_8054F060) ? d : (float)lbl_8054FA78;
            L->a44 |= (unsigned long)fn_802A61DC(z);
        }
        s = t->skid;
        if ((s->a4c & 4) && s->c8c) {
            float c = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(s->c8c, L->f50);
            L->f30 = s->f24 * c;
        }
        L->f50 = L->f50 + f27;
    }
}

// Trail state machine: state 2 with a fresh start builds or ends the trail.
// NONMATCHING: 99.9% one register differs in the state machine
extern "C" void fn_8013119C(TRG* t) {
    if (t->dum228.state != 2) return;
    TRG_tt_Skid_* s = t->skid;
    if (s->a04 == 1) {
        if (s->a80 == 0) {
            s->a80 = 1;
            fn_80131308(t);
            t->skid->a80 = 2;
        }
    } else if (s->a04 == 0) {
        if (s->a80 == 2) s->a80 = 0;
    } else {
        if (s->a80 == 2) fn_80131308(t);
    }
    t->skid->a04 = (unsigned long)-1;
}

// Trail rebuild: called when the skid is (re)started. Allocates links and writes the new link frame.
// NONMATCHING: 75.9% allocation path branch layout and free-list update order
extern "C" void fn_80131308(TRG* t) {
    TRG_tt_Skid_* s = t->skid;
    unsigned long d = 1;
    TRG_tt_Skid_Link_* L = 0;
    if (s->a34 == 0) return;
    if (s->links == 0) t->Skidmarks_AllocLink();
    s = t->skid;
    s->a98 = 0;
    s->a50 = 1;
    if (s->a80 == 1) {
        s->f2c = lbl_8054F060;
    } else {
        MTH_tt_Vector3 tmp1, tmp2;
        L = s->links + s->a30;
        fn_80010CE0(&tmp1, (const MTH_tt_Vector3*)L, &s->v5c);
        float m1 = PSVECMag(&tmp1);
        fn_80010CE0(&tmp2, &L->p0c, &s->v5c);
        float m2 = PSVECMag(&tmp2);
        if (m2 < 0.0f) m2 = -m2;
        if (m2 < s->f28 && L->a4c != 1) {
            s->f2c = s->f2c + m1;
            d = 0;
        } else {
            s->f2c = s->f2c + m2;
        }
    }
    if (d == 0) {
        fn_80130F6C(t, L);
        return;
    }
    s = t->skid;
    if (s->a3c == s->a34) {
        fn_80131244(t, s->links + s->a48);
        t->skid->a50 = 1;
    }
    s = t->skid;
    TRG_tt_Skid_Link_* N;
    unsigned long r29;
    if (s->a44 != (unsigned long)-1) {
        N = s->links + s->a44;
        s->a44 = *(unsigned long*)((char*)N + 4);
        r29 = s->a48;
    } else {
        unsigned long old = s->a38;
        s->a38 = old + 1;
        N = s->links + old;
        r29 = (s->a38 >= s->a34) ? s->a48 : s->a38;
    }
    s->a3c = s->a3c + 1;
    memset(N, 0, 0x54);
    fn_80130F6C(t, N);
    t->skid->a30 = (unsigned long)(N - t->skid->links);
    N->a48 = r29;
    N->p0c = N->p00;
}

// Copies the link frame from the skid block (vectors at 0x5C/0x68/0x74, scalars at 0x24/0x2C/0x54/0x58/0x80/0x4C).
// Defined after its caller (fn_80131308 calls it out of line).
// NONMATCHING: 75.5% link copy order and register use differ
extern "C" void fn_80130F6C(TRG* t, TRG_tt_Skid_Link_* l) {
    TRG_tt_Skid_* s = t->skid;
    l->f30 = s->f24;
    l->a44 = s->a58;
    MTH_M_VecCopy(&l->p00, &s->v5c);
    MTH_M_VecCopy(&l->p18, &s->v68);
    MTH_M_VecCopy(&l->p24, &s->v74);
    l->a34 = s->a54;
    l->s38 = 0;
    l->a3c = s->a4c | 8;
    l->a4c = s->a80;
    l->f40 = s->f2c;
    l->f50 = lbl_8054F060;
}

// Frees a link: unlinks it from the active chain and puts it on the free list (head at skid+0x44).
// NONMATCHING: 76.3% free-list relink order and register use differ
extern "C" void fn_80131244(TRG* t, TRG_tt_Skid_Link_* l) {
    TRG_tt_Skid_* s = t->skid;
    long idx = l - s->links;
    if ((unsigned long)idx == s->a48) s->a48 = l->a48;
    TRG_tt_Skid_Link_* nx = s->links + l->a48;
    if (l->a4c == 1) nx->a4c = l->a4c;
    unsigned long last = s->a38 - 1;
    if ((unsigned long)idx == last) {
        s->a38 = last;
        s->a3c = s->a3c - 1;
    } else {
        *(long*)&l->p00 = -1;
        *(unsigned long*)((char*)l + 4) = s->a44;
        s->a44 = (unsigned long)idx;
        s->a3c = s->a3c - 1;
    }
    l->a3c &= ~0x8UL;
}

// Builds the orthonormal frame of a segment from its two endpoints (A, B) into a 4x4 matrix.
// NONMATCHING: 57.2% frame built from helper calls in a different order than the asm
void TRG::Skidmarks_ComputeLink(TRG_tt_Skid_Link_* a, TRG_tt_Skid_Link_* b, MTH_tt_Matrix44* out) {
    MTH_tt_Vector3 tmp;
    float* m = &out->m[0][0];
    m[0] = lbl_8054F078; m[1] = lbl_8054F060;
    m[2] = lbl_8054F060; m[3] = lbl_8054F060;
    fn_80010CE0(&tmp, (const MTH_tt_Vector3*)b, (const MTH_tt_Vector3*)a);
    fn_80033584(&tmp, &tmp);
    MTH_tt_Vector3* o0 = (MTH_tt_Vector3*)&out->m[0][0];
    MTH_tt_Vector3* o1 = (MTH_tt_Vector3*)&out->m[1][0];
    MTH_tt_Vector3* o2 = (MTH_tt_Vector3*)&out->m[2][0];
    if (a->a34 != 0) {
        fn_80033584(o2, &tmp);
        fn_80033584(o1, &lbl_80424200);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(o0, o1, o2);
        fn_80033584(o0, o0);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(o1, o2, o0);
        fn_80033584(o1, o1);
        fn_8003A7FC(o2, o2);
    } else {
        fn_80033584(o2, &tmp);
        fn_80033584(o1, &b->p18);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(o0, o1, o2);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(o2, o0, o1);
        fn_80033584(o2, o2);
        fn_8003A7FC(o1, o2);
    }
}

// Builds the trail geometry (vertex/index counts from the link chain) and returns the K3D geometry object.
// NONMATCHING: 18.7% only the counting and geometry allocation are written; the vertex and index fill loops are not
extern "C" K3D_geometric* fn_80131684(TRG* t) {
    TRG_tt_Skid_* s = t->skid;
    unsigned long n17 = 0, n18 = 0;
    unsigned long start = 0;
    if (s->a3c == s->a34) {
        for (unsigned long i = 0; i < s->a3c; ++i) {
            if (s->links[i].a4c == 1) { start = i; break; }
        }
    }
    TRG_tt_Skid_Link_* cur = s->links + start;
    unsigned long steps = s->a3c - 1;
    for (unsigned long k = 0; k < steps; ++k) {
        TRG_tt_Skid_Link_* nx = s->links + cur->a48;
        if (nx->a4c != 1) { n18 += 2; n17 += 2; }
        if (cur->a4c == 1 && nx->a4c == 2) n17 += 2;
        cur = nx;
    }
    lbl_8054E178->DO_NeedGeom(&t->dum228, 1, n17, n17);
    lbl_8054E178->DO_NeedElem(&t->dum228, 0, n18);
    K3D_geometric* g = t->dum228.geom;
    char* gb = (char*)g;
    *(unsigned long*)(gb + 0x24) = n17;
    *(unsigned long*)(gb + 0x4C) = n17;
    *(unsigned long*)(gb + 0x5C) = 1;
    *(unsigned long*)(gb + 0x44) = 1;
    return g;
}

// NONMATCHING: 99.7% one register differs
extern "C" void fn_80131BEC(TRG* t, unsigned long v) {
    t->skid->a04 = v;
}

// Draws the trail. Builds the geometry if needed and hands it to the K3D render state.
// NONMATCHING: 76.7% K3D state writes and matrix pointer order differ
void TRG::Skidmarks_Render() {
    if (skid->links == 0) Skidmarks_AllocLink();
    fn_80130FFC(this);
    TRG_tt_Skid_* s = skid;
    if (s->a34 == 0) return;
    if (s->a3c < 2) return;
    if (a224 != 0) return;
    K3D_geometric* geom;
    if (s->a50 != 0) {
        geom = fn_80131684(this);
        if (!geom) return;
    } else {
        geom = dum228.geom;
    }
    a7c = 0;
    if (p12c) {
        void* b = *(void**)((char*)p12c + 4);
        void* c = b ? *(void**)b : 0;
        if (c) a7c = *(unsigned long*)((char*)c + 0x18);
    }
    K3D* k = lbl_8054E178;
    fn_802825BC(k, fn_8028259C(k));
    k->DrawCurrentMaskOr(0x40000);
    fn_8028006C(k, p12c);
    char* kb = (char*)k;
    *(void**)(kb + 0x42C) = geom;
    *(void**)(kb + 0x440) = &MTH_gt_TrMatrixIdentity;
    *(void**)(kb + 0x430) = (void*)m6c;
    void* mat = *(void**)(kb + 0x430);
    *(unsigned long*)(kb + 0x428) = mat ? *(unsigned char*)((char*)mat + 0xCC) : 0;
    *(unsigned long*)(kb + 0x41C) &= 0xFFF9F7E3UL;
    p124 = geom;
}

// Links this trail's data block to the other trail (adds a reference to its curves).
// NONMATCHING: 99.8% one register differs
void TRG::Skidmarks_Duplicate(TRG* other) {
    skid->links = 0;
    p220 = skid;
    LOA_AddRefToAddress__FPvl(skid->c88, 1);
    LOA_AddRefToAddress__FPvl(skid->c8c, 1);
}

// Loads a trail from a resource buffer (count = number of optional blocks present). Returns the advanced buffer.
// NONMATCHING: 89.9% resource load order and table entry lookup differ slightly
unsigned long* TRG::Skidmarks_LoadFromBuffer(unsigned long* buffer, unsigned long count) {
    void* buf = buffer;
    skid->a34 = fn_8002CCDC(&buf, 2, 0, 0);
    if (skid->a34 != 0) {
        unsigned long size = skid->a34 * 0x54;
        unsigned long idx = 0;
        void* tbl = fn_802CC540(0);
        if (tbl) idx = *(unsigned long*)((char*)tbl + (*(unsigned long*)((char*)TRG_HEAP + 0x388) << 2));
        void* entry = *(void**)((char*)TRG_HEAP + idx * 0x2c + 0x3c);
        skid->links = (TRG_tt_Skid_Link_*)fn_800400DC(TRG_HEAP, size, entry);
    }
    skid->f08 = fn_8002CE54(&buf, 2, 0);
    skid->f28 = fn_8002CE54(&buf, 2, 0);
    skid->f24 = fn_8002CE54(&buf, 2, 0);
    if (count > 2) {
        skid->a4c = fn_8002CCDC(&buf, 2, 0, 0);
    }
    if (count > 3) {
        skid->a84 = fn_8002CCDC(&buf, 2, 0, 0);
    }
    if (count > 4) {
        void* r = (void*)fn_8002CCDC(&buf, 2, 0, 0);
        if (r) fn_800312A4(r, (void**)&skid->c88, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    if (count > 5) {
        skid->a58 = fn_80026B40(fn_8002CCDC(&buf, 2, 0, 0));
    }
    if (count >= 0xb) {
        void* r = (void*)fn_8002CCDC(&buf, 2, 0, 0);
        if (r) fn_800312A4(r, (void**)&skid->c8c, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    return (unsigned long*)buf;
}

// Allocates (or frees) the link table of the trail on the skidmark heap.
// NONMATCHING: 30.6% heap call arguments and table size path differ
void TRG::Skidmarks_AllocLink() {
    if (skid->a34 != 0) {
        skid->links = (TRG_tt_Skid_Link_*)fn_800404E8(TRG_HEAP, skid->links, skid->a34 * 0x54);
    } else {
        if (skid->links) fn_800403C4(TRG_HEAP, skid->links);
        skid->links = 0;
    }
}

// Integer parameter setter: 0x16 = a54, 0x17 = a00, 0x15 = a04, 0x04 = a58 (through fn_80026B40).
// NONMATCHING: 58.9% branch layout of the id dispatch differs
void TRG::Skidmarks_IFVSeti(long id, long v) {
    if (id == 0x16) skid->a54 = v;
    else if (id == 0x17) skid->a00 = v;
    else if (id == 0x15) skid->a04 = v;
    else if (id == 4) skid->a58 = fn_80026B40(v);
}

// Integer parameter getter: 0x14 = a34, 0x15 = a04, 0x04 = fn_80026B40(f24 bits); otherwise 0.
// NONMATCHING: 49.3% tail call and float bit-read layout differ
long TRG::Skidmarks_IFVGeti(long id) {
    if (id == 0x14) return skid->a34;
    if (id == 0x15) return skid->a04;
    if (id == 4) return fn_80026B40(*(unsigned long*)&skid->f24);
    return 0;
}

// Float parameter setter: 0x14 = f24, 0x15 = f28.
// NONMATCHING: 53.5% branch layout of the id dispatch differs
void TRG::Skidmarks_IFVSetf(long id, float v) {
    if (id == 0x14) skid->f24 = v;
    else if (id == 0x15) skid->f28 = v;
}
