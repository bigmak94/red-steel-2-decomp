// Engine: TRG skidmarks (tire marks). Object layout: TRG+0x244 = skid data (TRG_tt_Skid_), links stride 0x54.
// Real names from the R4 hints: TRG::Skidmarks_*. Several helpers are still fn_ (not renamed yet).
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                                     // SCR_Pop_i32
extern "C" void fn_801309F0(void* head, long value);
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);   // vector set
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80033584(void* d, const void* s);
extern "C" void fn_8003A7FC(void* d, const void* s);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);   // out = in * s
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* data);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long fn_8002CCDC(void** buf, long kind, long a, long b);
extern "C" float fn_8002CE54(void** buf, long kind, long a);
extern "C" void fn_800312A4(void* obj, void** slot, void* cb, void* ctx, long flag);
extern "C" unsigned long fn_80026B40(unsigned long v);
extern "C" void* fn_802CC540(long idx);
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
extern char* lbl_8054DDF0;      // script-VM object context (CTX_ below)
extern char lbl_804A807C[0x480]; // skidmark heap (0x480 bytes)
extern MTH_tt_Vector3 lbl_80424200;      // world up (0, 0, 1)
extern float lbl_8054DBB8;      // per-link age step

// Skidmark link (stride 0x54): one segment of the trail. Offsets verified against the asm.
struct TRG_tt_Skid_Link_ {
    MTH_tt_Vector3 p00;     // 0x00
    MTH_tt_Vector3 p0c;     // 0x0C
    MTH_tt_Vector3 p18;     // 0x18
    MTH_tt_Vector3 p24;     // 0x24
    float f30;              // 0x30 half width
    unsigned long a34;      // 0x34 "use world up" flag
    short s38;              // 0x38
    char pad3a[2];          // 0x3A
    unsigned long a3c;      // 0x3C flags (bit 0x8 = active)
    float f40;              // 0x40 distance along the trail (texture V = f40 / skid f08)
    unsigned long a44;      // 0x44 colour (low byte = alpha)
    unsigned long a48;      // 0x48 index of the next link
    unsigned long a4c;      // 0x4C state (1 = segment start, 2 = segment end)
    float f50;              // 0x50 age
};

// Skidmark data at TRG+0x244.
struct TRG_tt_Skid_ {
    unsigned long a00;      // 0x00 (set to 1 by the constructor path)
    unsigned long a04;      // 0x04 state (-1 = idle, 1 = start, 2 = running)
    float f08;              // 0x08 texture length
    char pad0c[0x18];       // 0x0C..0x23
    float f24;              // 0x24 width
    float f28;              // 0x28 minimum link distance
    float f2c;              // 0x2C distance along the trail
    unsigned long a30;      // 0x30 index of the current link
    unsigned long a34;      // 0x34 capacity
    unsigned long a38;      // 0x38 active link count
    unsigned long a3c;      // 0x3C count (also used as the 64-byte record table pointer in fn_80130B08)
    unsigned long a40;      // 0x40
    unsigned long a44;      // 0x44 free-list head (-1 = empty)
    unsigned long a48;      // 0x48 oldest link
    unsigned long a4c;      // 0x4C flags (1 = alpha curve, 4 = width curve)
    unsigned long a50;      // 0x50 geometry dirty (cleared by fn_80131684)
    unsigned long a54;      // 0x54
    unsigned long a58;      // 0x58 colour
    MTH_tt_Vector3 v5c;     // 0x5C reference position
    MTH_tt_Vector3 v68;     // 0x68
    MTH_tt_Vector3 v74;     // 0x74
    unsigned long a80;      // 0x80 run state (0 idle, 1 starting, 2 running)
    unsigned long a84;      // 0x84
    MTH_tt_Curve* c88;      // 0x88 alpha over age
    MTH_tt_Curve* c8c;      // 0x8C width over age
    TRG_tt_Skid_Link_* links; // 0x90
    char pad94[4];          // 0x94
    unsigned long a98;      // 0x98
    char pad9c[4];          // 0x9C
};

// Trail object. Only the fields used by this file are named; K3D DumObj at 0x228 (geometry at +0x10).
struct K3D_geometric { void SynchroniseITindex(); };
// DumObj at TRG+0x228 (0x18 bytes): geometry at +0x10 (TRG+0x238), state at +0x14 (TRG+0x23C).
struct K3D_tt_DumObj_ { char pad00[0x10]; K3D_geometric* geom; unsigned long state; };
struct K3D {
    void DO_NeedGeom(K3D_tt_DumObj_* d, unsigned long a, unsigned long b, unsigned long c);
    void DO_NeedElem(K3D_tt_DumObj_* d, unsigned long a, unsigned long b);
    void DrawCurrentMaskOr(unsigned long m);
};
extern K3D* lbl_8054E178;       // K3D render root

// K3D geometry fields written by the trail builder.
struct K3D_Elem_ { unsigned long count; unsigned short a04; char pad06[2]; unsigned short* tris; };  // count = triangle records (6 shorts)
struct K3D_Colors_ { char pad00[0xc]; unsigned long* col; };
struct K3D_geometric_ {
    char pad00[0x24];
    unsigned long nVtx;     // 0x24
    MTH_tt_Vector3* pos;    // 0x28
    char pad2c[0x8];
    MTH_tt_Vector3* nrm;    // 0x34
    char pad38[0xc];
    unsigned long a44;      // 0x44
    K3D_Colors_* colors;    // 0x48
    unsigned long nUV;      // 0x4C
    float* uv;              // 0x50
    char pad54[0x8];
    unsigned long a5c;      // 0x5C
    K3D_Elem_* elem;        // 0x60
};
extern MTH_tt_Matrix44 MTH_gt_TrMatrixIdentity;

struct TRG {
    char pad000[0x04];
    char pad004[0x68];      // 0x04
    char m6c[0x10];         // 0x6C (address passed to the K3D matrix slot)
    unsigned long a7c;      // 0x7C
    char pad080[0xA4];      // 0x80..0x123
    void* p124;             // 0x124
    char pad128[4];
    void* p12c;             // 0x12C
    char pad130[0xF0];      // 0x130..0x21F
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

#define TRG_HEAP lbl_804A807C
// Skidmark heap layout used by the link allocation: per-tag records of 0x2C bytes at +0x3C, current index at +0x388.
struct TRG_HeapTag_ { void* p; char pad[0x28]; };
struct TRG_Heap_ { char pad0[0x3c]; TRG_HeapTag_ tags[19]; char pad380[8]; unsigned long cur; };

// Paired-single vector copy with a compiler-allocated FPR (MTH_M_VecCopy hard-codes f0).
#define TRG_M_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _f;     asm { psq_l _f, 0(_s), 0, 0; psq_st _f, 0(_d), 0, 0; psq_l _f, 8(_s), 1, 0; psq_st _f, 8(_d), 1, 0 } }
// Copies with fixed FPRs (f1/f0 and f2/f0), as the trail builder's frame copies are written.
#define TRG_M_VecCopyF1(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); asm { psq_l f1, 0(_s), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f1, 0(_d), 0, 0; psq_st f0, 8(_d), 1, 0 } }
#define TRG_M_VecCopyF2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); asm { psq_l f2, 0(_s), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f2, 0(_d), 0, 0; psq_st f0, 8(_d), 1, 0 } }
// Same with one compiler-allocated FPR per half (the trail builder's normal copies).
#define TRG_M_VecCopy2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _f0, _f1; asm { psq_l _f0, 0(_s), 0, 0; psq_st _f0, 0(_d), 0, 0; psq_l _f1, 8(_s), 1, 0; psq_st _f1, 8(_d), 1, 0 } }

// Script-VM object context (lbl_8054DDF0): encoded handle of the current object at +0x2380C, next at +0x23810.
struct UNI_ { char pad0[0xc]; char* p0c; };
struct CTX_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };

extern "C" void fn_80130B08(TRG* h, unsigned long idx);
extern "C" unsigned long fn_80130C14(TRG* h, unsigned long idx);
extern "C" void fn_80131308(TRG* t);
extern "C" void fn_80130F6C(TRG* t, TRG_tt_Skid_Link_* l);
extern "C" void fn_80131244(TRG* t, TRG_tt_Skid_Link_* l);

// Script native: pops the current object (context +0x2380C, next at +0x23810) and the script value.
extern "C" char* fn_80130A30(char* pc) {
    unsigned long v = ((CTX_*)lbl_8054DDF0)->cur;
    if (v & 1) {
        // encoded handle: resolve it in place
        if (v & 0x10000) {
            UNI_* u = (UNI_*)lbl_8054DD84;
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(u, u->p0c + 0x18, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        } else {
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, ((CTX_*)lbl_8054DDF0)->p23804 + 0x2c, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        }
    }
    unsigned long rec = ((CTX_*)lbl_8054DDF0)->cur;
    ((CTX_*)lbl_8054DDF0)->cur = ((CTX_*)lbl_8054DDF0)->next;
    fn_801309F0((void*)rec, fn_8007E2C0());
    return pc + 4;
}

// Script native: pops the current object (context +0x2380C, next at +0x23810) and the script value.
extern "C" char* fn_80130B3C(char* pc) {
    unsigned long v = ((CTX_*)lbl_8054DDF0)->cur;
    if (v & 1) {
        // encoded handle: resolve it in place
        if (v & 0x10000) {
            UNI_* u = (UNI_*)lbl_8054DD84;
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(u, u->p0c + 0x18, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        } else {
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, ((CTX_*)lbl_8054DDF0)->p23804 + 0x2c, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        }
    }
    unsigned long rec = ((CTX_*)lbl_8054DDF0)->cur;
    ((CTX_*)lbl_8054DDF0)->cur = ((CTX_*)lbl_8054DDF0)->next;
    fn_80130B08((TRG*)rec, fn_8007E2C0());
    return pc + 4;
}

// Clears the active flag of record idx (64-byte records at skid+0x3C, count at skid+0x08). Defined after its caller.
extern "C" void fn_80130B08(TRG* h, unsigned long idx) {
    if (h->dum228.state != 4) return;
    TRG_tt_Skid_* s = h->skid;
    if (idx >= *(unsigned long*)&s->f08) return;
    *(unsigned long*)((char*)s->a3c + (idx << 6) + 0x20) = 0;
}

// Script native: pops the current object (context +0x2380C, next at +0x23810) and the script value.
extern "C" char* fn_80130C54(char* pc) {
    unsigned long v = ((CTX_*)lbl_8054DDF0)->cur;
    if (v & 1) {
        // encoded handle: resolve it in place
        if (v & 0x10000) {
            UNI_* u = (UNI_*)lbl_8054DD84;
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(u, u->p0c + 0x18, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        } else {
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, ((CTX_*)lbl_8054DDF0)->p23804 + 0x2c, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        }
    }
    unsigned long rec = ((CTX_*)lbl_8054DDF0)->cur;
    ((CTX_*)lbl_8054DDF0)->cur = ((CTX_*)lbl_8054DDF0)->next;
    fn_80130C14((TRG*)rec, fn_8007E2C0());
    return pc + 4;
}

// Reads record idx of the trail (0 when out of range). Defined after its caller.
extern "C" unsigned long fn_80130C14(TRG* h, unsigned long idx) {
    if (h->dum228.state != 4) return 0;
    TRG_tt_Skid_* s = h->skid;
    if (idx >= *(unsigned long*)&s->f08) return 0;
    return *(unsigned long*)((char*)s->a3c + (idx << 6) + 0x20);
}

// Destroys the trail data of a TRG (curves, link table, skid block).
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

// Resets the trail: links cleared, state set up for a new run (a98 = "reset done").
// NONMATCHING: 96.1% logic verified. Symbol-table case: the target's fn_80130DB4 (0xDC bytes) is TWO functions: a
// 20-byte head (p220 = skid; a98 = 0; `b` to the next instruction) and the body at 0x80130DC8 (called directly from
// ViD_8012FCCC.cpp as fn_80130DC8). Compiled as two functions both halves are byte-exact; merged here they differ
// only by the `b` and the zero register of the head (li r0) vs the body (li r5).
#ifndef RS2_NATIVE
extern "C" void fn_80130DB4(TRG* t) {
    t->p220 = t->skid;
    t->skid->a98 = 0;
    if (t->skid->a98 != 0) return;
    t->skid->f2c = 0.0f;
    t->skid->a30 = (unsigned long)-1;
    t->skid->a44 = (unsigned long)-1;
    t->skid->a48 = 0;
    t->skid->a38 = 0;
    t->skid->a3c = 0;
    t->skid->a80 = 0;
    t->skid->a04 = (unsigned long)-1;
    if (t->skid->a34 == 0) return;
    if (t->skid->links == 0) return;
    for (unsigned long i = 0; i < t->skid->a34; i++) {
        TRG_tt_Skid_Link_* L = &t->skid->links[i];
        L->a3c &= ~0x8UL;
        L->f40 = 0.0f;
        L->a48 = 0;
        L->a4c = 0;
        L->f50 = 0.0f;
    }
    t->skid->a98 = 1;
}
#else
// Same code split as the two functions the binary really holds: the body is called directly by the
// ViD_8012FCCC.cpp natives (no reset of a98, so it does nothing on an already cleared trail).
extern "C" void fn_80130DC8(TRG* t) {
    if (t->skid->a98 != 0) return;
    t->skid->f2c = 0.0f;
    t->skid->a30 = (unsigned long)-1;
    t->skid->a44 = (unsigned long)-1;
    t->skid->a48 = 0;
    t->skid->a38 = 0;
    t->skid->a3c = 0;
    t->skid->a80 = 0;
    t->skid->a04 = (unsigned long)-1;
    if (t->skid->a34 == 0) return;
    if (t->skid->links == 0) return;
    for (unsigned long i = 0; i < t->skid->a34; i++) {
        TRG_tt_Skid_Link_* L = &t->skid->links[i];
        L->a3c &= ~0x8UL;
        L->f40 = 0.0f;
        L->a48 = 0;
        L->a4c = 0;
        L->f50 = 0.0f;
    }
    t->skid->a98 = 1;
}

extern "C" void fn_80130DB4(TRG* t) {
    t->p220 = t->skid;
    t->skid->a98 = 0;
    fn_80130DC8(t);
}
#endif

// Initial values of a new trail (R4 hint: TRG::Skidmarks_SetDefault).
extern "C" void fn_80130E90(TRG* t) {
    t->skid->links = 0;
    t->skid->a58 = (unsigned long)-1;
    t->skid->a54 = 0;
    t->skid->f24 = 0.15f;
    t->skid->a34 = 0;
    t->skid->f08 = 1.0f;
    t->skid->f28 = 0.5f;
    t->skid->a84 = 0;
    t->skid->a4c = 0;
    t->skid->c88 = 0;
    t->skid->c8c = 0;
    t->skid->a00 = 1;
    fn_80017540(&t->skid->v68, 0.0f, 0.0f, 1.0f);
    fn_80017540(&t->skid->v74, 1.0f, 0.0f, 0.0f);
    t->skid->a98 = 0;
}

// Per-frame update of the links: alpha (low byte of a44) and width (f30) follow the curves over the link age
// (f50), then the age advances by the frame step lbl_8054DBB8.
// EQUIVALENT: runtime helper not yet named (fn_802A61DC = __cvt_fp2unsigned)
extern "C" void fn_80130FFC(TRG* t) {
    float step = lbl_8054DBB8;
    for (unsigned long i = 0; i < t->skid->a38; i++) {
        TRG_tt_Skid_Link_* L = &t->skid->links[i];
        if ((t->skid->a4c & 1) && t->skid->c88) {
            L->a44 = t->skid->a58;
            L->a44 &= ~0xFFUL;
            float a = (float)(unsigned char)t->skid->a58 * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(t->skid->c88, L->f50);
            a = (float)__fsel(a, a, 0.0);
            a = (float)__fsel(255.0f - a, a, 255.0);
            L->a44 |= (unsigned long)a;
        }
        if ((t->skid->a4c & 4) && t->skid->c8c) {
            L->f30 = t->skid->f24 * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(t->skid->c8c, L->f50);
        }
        L->f50 = L->f50 + step;
    }
}

// Trail state machine: state 2 with a fresh start builds or ends the trail.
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

// Adds a trail point at the current position (skid+0x5C). A point closer than f28 to the last link only
// moves that link; otherwise a new link is taken from the free list (or appended; when the table is full
// the oldest link is recycled first) and chained after the previous one.
extern "C" void fn_80131308(TRG* t) {
    TRG_tt_Skid_Link_* L = 0;
    if (t->skid->a34 == 0) return;
    if (t->skid->links == 0) t->Skidmarks_AllocLink();
    t->skid->a98 = 0;
    t->skid->a50 = 1;
    long add = 1;
    TRG_tt_Skid_* s = t->skid;
    if (s->a80 == 1) {
        s->f2c = 0.0f;
    } else {
        MTH_tt_Vector3 d0, d1;
        L = &s->links[s->a30];
        fn_80010CE0(&d0, &L->p00, &s->v5c);
        float len0 = PSVECMag(&d0);
        fn_80010CE0(&d1, &L->p0c, &t->skid->v5c);
        float len1 = __fabsf(PSVECMag(&d1));
        s = t->skid;
        if (len1 < s->f28 && L->a4c != 1) {
            s->f2c = s->f2c + len0;
            add = 0;
        } else {
            s->f2c = s->f2c + len1;
        }
    }
    if (add) {
        if (t->skid->a3c == t->skid->a34) {
            fn_80131244(t, &t->skid->links[t->skid->a48]);
            t->skid->a50 = 1;
        }
        unsigned long next;
        s = t->skid;
        if (s->a44 != (unsigned long)-1) {
            L = &s->links[s->a44];
            s->a44 = *(unsigned long*)((char*)L + 4);
            s = t->skid;
            next = s->a48;
        } else {
            L = &s->links[s->a38++];
            s = t->skid;
            next = (s->a38 < s->a34) ? s->a38 : s->a48;
        }
        s->a3c++;
        memset(L, 0, sizeof(TRG_tt_Skid_Link_));
        fn_80130F6C(t, L);
        t->skid->a30 = L - t->skid->links;
        L->a48 = next;
        L->p0c.x = L->p00.x;
        L->p0c.y = L->p00.y;
        L->p0c.z = L->p00.z;
    } else {
        fn_80130F6C(t, L);
    }
}

// Copies the link frame from the skid block (vectors at 0x5C/0x68/0x74, scalars at 0x24/0x2C/0x54/0x58/0x80/0x4C).
// Defined after its caller (fn_80131308 calls it out of line).
extern "C" void fn_80130F6C(TRG* t, TRG_tt_Skid_Link_* l) {
    l->f30 = t->skid->f24;
    l->a44 = t->skid->a58;
    TRG_tt_Skid_* s = t->skid;
    TRG_M_VecCopy(&l->p18, &s->v68);
    TRG_M_VecCopy(&l->p00, &s->v5c);
    TRG_M_VecCopy(&l->p24, &s->v74);
    l->a34 = s->a54;
    l->s38 = 0;
    l->a3c = t->skid->a4c | 8;
    l->a4c = t->skid->a80;
    l->f40 = t->skid->f2c;
    l->f50 = 0.0f;
}

// Frees a link: unlinks it from the active chain and puts it on the free list (head at skid+0x44, the free
// link's first word = -1, second word = next free index).
extern "C" void fn_80131244(TRG* t, TRG_tt_Skid_Link_* l) {
    TRG_tt_Skid_* s = t->skid;
    unsigned long idx = l - s->links;
    if (idx == s->a48) s->a48 = l->a48;
    TRG_tt_Skid_Link_* nx = &t->skid->links[l->a48];
    if (l->a4c == 1) nx->a4c = l->a4c;
    if (idx == t->skid->a38 - 1) {
        t->skid->a38 = t->skid->a38 - 1;
        t->skid->a3c--;
    } else {
        *(long*)&l->p00 = -1;
        *(unsigned long*)((char*)l + 4) = t->skid->a44;
        t->skid->a44 = l - t->skid->links;
        t->skid->a3c--;
    }
    l->a3c &= ~0x8UL;
}

// Builds the frame of a segment from link a to link b into a 4x4 matrix: identity first, then row 2 = the
// normalised direction a->b, row 1 = the up vector (lbl_80424200 = (0,0,1) when a->a34 is set, else the link's
// own up a->p18), row 0 = row1 x row2, and the remaining row re-orthogonalised by a second cross product.
void TRG::Skidmarks_ComputeLink(TRG_tt_Skid_Link_* a, TRG_tt_Skid_Link_* b, MTH_tt_Matrix44* out) {
    MTH_tt_Vector3 dir;
    {
        // 4x4 identity with paired singles
        register MTH_tt_Matrix44* m = out;
        register float zo;
        register float zero = 0.0f;
        register float one = 1.0f;
        asm {
            psq_st zero, 0x8(m), 0, 0
            ps_merge00 zo, zero, one
            ps_merge00 one, one, zero
            psq_st zero, 0x18(m), 0, 0
            psq_st one, 0x0(m), 0, 0
            psq_st zo, 0x10(m), 0, 0
            psq_st zero, 0x20(m), 0, 0
            psq_st one, 0x28(m), 0, 0
            psq_st zero, 0x30(m), 0, 0
            psq_st zo, 0x38(m), 0, 0
        }
    }
#define ROW0 ((MTH_tt_Vector3*)out->m[0])
#define ROW1 ((MTH_tt_Vector3*)out->m[1])
#define ROW2 ((MTH_tt_Vector3*)out->m[2])
    fn_80010CE0(&dir, &b->p00, &a->p00);
    fn_80033584(&dir, &dir);
    if (a->a34 != 0) {
        fn_80033584(ROW2, &dir);
        fn_80033584(ROW1, &lbl_80424200);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(ROW0, ROW1, ROW2);
        fn_80033584(ROW0, ROW0);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(ROW1, ROW2, ROW0);
        fn_80033584(ROW1, ROW1);
        fn_8003A7FC(ROW2, ROW2);
    } else {
        fn_80033584(ROW2, &dir);
        fn_80033584(ROW1, &a->p18);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(ROW0, ROW1, ROW2);
        fn_80033584(ROW0, ROW0);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(ROW2, ROW1, ROW0);
        fn_80033584(ROW2, ROW2);
    }
#undef ROW0
#undef ROW1
#undef ROW2
}

// Builds the trail geometry from the link chain and returns the K3D geometry object.
// The chain starts at the first link marked 1 (a4c, "segment start") when the table is full, else at link 0.
// Pass 1 counts vertices/indices; pass 2 writes the index buffer (two 6-short triangle records per quad:
// {v, v+2, v+3 | v, v+2, v+3} and {v+3, v+1, v | v+3, v+1, v}); pass 3 writes vertices: for each active
// link (a3c bit 8) whose successor is not a start link, the frame from Skidmarks_ComputeLink gives the side
// vector (scaled by the link width f30) and the normal (frame row 1); a segment start emits 4 vertices
// (both ends), otherwise 2 vertices at the far end. UV = (1|0, distance f40 / texture length f08),
// colour = link a44.
// NONMATCHING: 95.5% logic verified block by block; callee-saved GPR assignment differs (target gives the
// pass-3 cursor/counter r29-r31 and the geometry r28) and one psq_st is scheduled one slot later
extern "C" K3D_geometric* fn_80131684(TRG* t) {
    TRG_tt_Skid_* s = t->skid;
    unsigned long nVtx;
    unsigned long nIdx = 0;
    unsigned long i;
    unsigned long start = 0;
    if (s->a3c == s->a34) {
        for (i = 0; i < s->a3c; i++) {

            if (s->links[i].a4c == 1) {
                start = i;
                break;
            }
        }
    }
    TRG_tt_Skid_Link_* links;
    TRG_tt_Skid_Link_* nx;
    TRG_tt_Skid_Link_* cur = s->links + start;
    nVtx = 0;
    for (unsigned long k = 0; k < s->a3c - 1; k++) {
        nx = s->links + cur->a48;
        if (nx->a4c != 1) {
            nIdx += 2;
            nVtx += 2;
        }
        if (cur->a4c == 1 && nx->a4c == 2) nVtx += 2;
        cur = nx;
    }
    K3D_tt_DumObj_* dum = &t->dum228;
    lbl_8054E178->DO_NeedGeom(dum, 1, nVtx, nVtx);
    lbl_8054E178->DO_NeedElem(dum, 0, nIdx);
    K3D_geometric_* g = (K3D_geometric_*)dum->geom;
    g->elem->a04 = 0;
    g->elem->count = 0;
    g->nVtx = nVtx;
    g->nUV = nVtx;
    g->a5c = 1;
    g->a44 = 1;
    K3D_Elem_* el = g->elem;
    links = t->skid->links;
    MTH_tt_Vector3* pos = g->pos;
    cur = links + start;
    MTH_tt_Vector3* nrm = g->nrm;
    unsigned long* col = g->colors->col;
    unsigned short* tri = el->tris + el->count * 6;
    float* uv = g->uv;
    unsigned short v = 0;
    for (unsigned long i = 0; i < t->skid->a3c - 1; i++) {
        TRG_tt_Skid_Link_* nx = links + cur->a48;
        if (nx->a4c != 1) {
            unsigned short v2 = v + 2;
            unsigned short v3 = v + 3;
            unsigned short v1 = v + 1;
            tri[0] = v;
            tri[1] = v2;
            tri[2] = v3;
            tri[3] = v;
            tri[4] = v2;
            tri[5] = v3;
            tri[6] = v3;
            tri[7] = v1;
            tri[8] = v;
            tri[9] = v3;
            tri[10] = v1;
            tri[11] = v;
            v = v2;
            tri += 12;
            el->count += 2;
        }
        if (cur->a4c == 2 && nx->a4c == 1) v += 2;
        cur = (links = t->skid->links) + cur->a48;
    }
    cur = links + start;
    long first = 0;
    for (unsigned long j = 0; j < t->skid->a38 - 1; j++) {
        MTH_tt_Matrix44 mtx;
        MTH_tt_Vector3 side;
        MTH_tt_Vector3 up;
        MTH_tt_Vector3 side2;
        MTH_tt_Vector3 a;
        MTH_tt_Vector3 b;
        MTH_M_VecCopy(&a, &cur->p00);
        if (!(cur->a3c & 8)) {
            cur = links + cur->a48;
            continue;
        }
        TRG_tt_Skid_Link_* nx = links + cur->a48;
        if (nx->a4c == 1) {
            cur = nx;
            continue;
        }
        if (cur->a4c == 1 && nx->a4c == 2) first = 1;
        t->Skidmarks_ComputeLink(cur, nx, &mtx);
        fn_8003A7FC(&side, (MTH_tt_Vector3*)&mtx);
        TRG_M_VecCopyF1(&side2, &side);
        TRG_M_VecCopyF2(&up, (MTH_tt_Vector3*)mtx.m[1]);
        fn_80015FD4(&side2, &side2, cur->f30);
        MTH_M_VecCopy(&b, &nx->p00);
        if (first) {
            TRG_M_VecCopy2(nrm++, &up);
            TRG_M_VecCopy2(nrm++, &up);
            TRG_M_VecCopy2(nrm++, &up);
            TRG_M_VecCopy2(nrm++, &up);
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&pos[0], &a, &side2);
            fn_80010CE0(&pos[1], &a, &side2);
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&pos[2], &b, &side2);
            fn_80010CE0(&pos[3], &b, &side2);
            pos += 4;
            first = 0;
            uv[0] = 1.0f;
            uv[1] = cur->f40 / t->skid->f08;
            uv[2] = 0.0f;
            uv[3] = cur->f40 / t->skid->f08;
            uv[4] = 1.0f;
            uv[5] = nx->f40 / t->skid->f08;
            uv[6] = 0.0f;
            uv[7] = nx->f40 / t->skid->f08;
            uv += 8;
            col[0] = cur->a44;
            col[1] = cur->a44;
            col[2] = cur->a44;
            col[3] = cur->a44;
            col += 4;
        } else {
            TRG_M_VecCopy2(nrm++, &up);
            TRG_M_VecCopy2(nrm++, &up);
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&pos[0], &b, &side2);
            fn_80010CE0(&pos[1], &b, &side2);
            pos += 2;
            uv[0] = 1.0f;
            uv[1] = nx->f40 / t->skid->f08;
            uv[2] = 0.0f;
            uv[3] = nx->f40 / t->skid->f08;
            uv += 4;
            col[0] = nx->a44;
            col[1] = nx->a44;
            col += 2;
        }
        cur = (links = t->skid->links) + cur->a48;
    }
    ((K3D_geometric*)g)->SynchroniseITindex();
    t->skid->a50 = 0;
    return (K3D_geometric*)g;
}

extern "C" void fn_80131BEC(TRG* t, unsigned long v) {
    t->skid->a04 = v;
}

// Draws the trail: updates the links, rebuilds the geometry when the chain changed (a50), then fills the
// K3D draw state (geometry 0x42C, world matrix 0x440 = identity, material slot 0x430 = this+0x6C).
void TRG::Skidmarks_Render() {
    if (skid->links == 0) Skidmarks_AllocLink();
    fn_80130FFC(this);
    if (skid->a34 == 0) return;
    if (skid->a3c < 2) return;
    if (a224 != 0) return;
    K3D_geometric* geom;
    if (skid->a50 != 0) {
        geom = fn_80131684(this);
        if (!geom) return;
    } else {
        geom = dum228.geom;
    }
    void* c;
    if (p12c == 0 || (c = **(void***)((char*)p12c + 4)) == 0) {
        a7c = 0;
    } else {
        a7c = *(unsigned long*)((char*)c + 0x18);
    }
    fn_802825BC(lbl_8054E178, fn_8028259C(lbl_8054E178));
    lbl_8054E178->DrawCurrentMaskOr(0x40000);
    fn_8028006C(lbl_8054E178, p12c);
    *(void**)((char*)lbl_8054E178 + 0x42C) = geom;
    *(void**)((char*)lbl_8054E178 + 0x440) = &MTH_gt_TrMatrixIdentity;
    *(void**)((char*)lbl_8054E178 + 0x430) = (void*)m6c;
    void* mat;
    char* k = (char*)lbl_8054E178;
    mat = *(void**)(k + 0x430);
    *(unsigned long*)(k + 0x428) = mat ? *(unsigned char*)((char*)mat + 0xCC) : 0;
    *(unsigned long*)((char*)lbl_8054E178 + 0x41C) &= 0xFFF9F7E3UL;
    p124 = geom;
}

// Links this trail's data block to the other trail (adds a reference to its curves).
void TRG::Skidmarks_Duplicate(TRG* other) {
    skid->links = 0;
    p220 = skid;
    LOA_AddRefToAddress__FPvl(skid->c88, 1);
    LOA_AddRefToAddress__FPvl(skid->c8c, 1);
}

// Loads a trail from a resource buffer (count = number of optional blocks present). Returns the advanced buffer.
unsigned long* TRG::Skidmarks_LoadFromBuffer(unsigned long* buffer, unsigned long count) {
    void* buf = buffer;
    skid->a34 = fn_8002CCDC(&buf, 2, 0, 0);
    if (skid->a34 != 0) {
        unsigned long size = skid->a34 * 0x54;
        unsigned long* tbl = (unsigned long*)fn_802CC540(0);
        // heap block tag of the current thread/context (0 when there is no table)
        TRG_Heap_* heap = (TRG_Heap_*)TRG_HEAP;
        skid->links = (TRG_tt_Skid_Link_*)fn_800400DC(heap, size, heap->tags[tbl ? tbl[heap->cur] : 0].p);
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
void TRG::Skidmarks_AllocLink() {
    if (skid->a34 == 0) {
        if (skid->links) fn_800403C4(TRG_HEAP, skid->links);
        skid->links = 0;
    } else {
        skid->links = (TRG_tt_Skid_Link_*)fn_800404E8(TRG_HEAP, skid->links, skid->a34 * 0x54);
    }
}

// Integer parameter setter: 0x16 = a54, 0x17 = a00, 0x15 = a04, 0x04 = a58 (through fn_80026B40).
void TRG::Skidmarks_IFVSeti(long id, long v) {
    switch (id) {
    case 0x16: skid->a54 = v; break;
    case 0x17: skid->a00 = v; break;
    case 0x15: skid->a04 = v; break;
    case 4: skid->a58 = fn_80026B40(v); break;
    }
}

// Integer parameter getter: 0x14 = a34, 0x15 = a04, 0x04 = fn_80026B40(bits of f24); otherwise 0.
long TRG::Skidmarks_IFVGeti(long id) {
    switch (id) {
    case 0x14: return skid->a34;
    case 0x15: return skid->a04;
    case 4: return fn_80026B40(*(unsigned long*)&skid->f24);
    }
    return 0;
}

// Float parameter setter: 0x14 = f24, 0x15 = f28.
void TRG::Skidmarks_IFVSetf(long id, float v) {
    switch (id) {
    case 0x14: skid->f24 = v; break;
    case 0x15: skid->f28 = v; break;
    }
}
