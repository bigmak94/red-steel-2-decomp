// Dynamics (DYN) engine: shapes, report list, uncol list, SnP registration, load.
#include "LyN/lyn.h"

struct OBJ_Mat_ { char pad[0x80]; MTH_tt_Vector3 pos; };      // matrix record, translation at +0x80
struct MTH_tt_Box { MTH_tt_Vector3 a; MTH_tt_Vector3 min; MTH_tt_Vector3 max; };   // 0x24 bytes
struct MTH_tt_Sphere; struct MTH_tt_Ellipse; struct MTH_tt_TrMatrix; struct MDF;
struct DYN;

struct OBJ {
    OBJ_Mat_* m0;                                              // +0x00 matrix record
    char pad4[0x14];
    unsigned long flags;                                       // +0x18
    void SetMatrixTranslation(const MTH_tt_Vector3* v, unsigned long a, unsigned long b);
    OBJ_Mat_* pt_GetMatrixOld();
};

struct ViD { long b_OBJCanApply(OBJ* o, unsigned char* f); };

struct SnP_Reference {
    OBJ* obj;                                                  // +0
    DYN* dyn;                                                  // +4
    void SetPosOffset(const MTH_tt_Vector3* v);
    void SetOldPosOffset(const MTH_tt_Vector3* v);
    void SetAABBox(MTH_tt_Box* b);
};
struct SnP {
    SnP_Reference* po_GetFreeReference();
    void DestroyRef(SnP_Reference* r, unsigned long f);
    void RefIsDirty(SnP_Reference* r, unsigned long f);
};
struct SnP_Manager {
    static SnP_Manager* po_GetManager();
    SnP* po_GetSnP(unsigned long i) const;
};

// Element of the object's report list (size 0xE8).
struct DYN_Obj_ { virtual void vf0(long); virtual void vf1(); virtual long vf2(); };
struct DYN_tt_Report_ {
    DYN_Obj_* obj;                                             // +0x00
    char pad0[0x9c - 4];
    MTH_tt_Vector3 pos;                                        // +0x9C
    char pad1[0xd0 - 0xa8];
    unsigned long flags;                                       // +0xD0 (bit 31 tested)
    char pad2[0xe0 - 0xd4];
    long took;                                                 // +0xE0
    long next;                                                 // +0xE4
};

// Shape record (size 0x28): type, flags, then the geometry at +0x10.
struct DYN_Shape_ { unsigned char type; unsigned char flags; char pad[0xe]; float v[6]; };

// 0x48 bytes at +0x2D8: a[0] and a[3] kept over Reinit, gravity vector at +0x2F8.
struct DYN_Box_ { float a[8]; MTH_tt_Vector3 grav; float b[7]; };

struct DYN_LoadArg_ { unsigned long a0; unsigned long u4; OBJ* obj8; };

struct DYN {
    virtual void vf0(long);                                    // deleting-dtor slot (index 0)
    char pad4[4];
    unsigned short version;                                    // +0x08
    char pad0a[0x18 - 0x0a];
    OBJ* obj;                                                  // +0x18
    char pad1c[4];
    SnP_Reference* snpRef;                                     // +0x20
    DYN_tt_Report_* reports;                                   // +0x24
    long reportCount;                                          // +0x28
    long prevCount;                                            // +0x2C
    long reportCap;                                            // +0x30
    char pad34[4];
    long first;                                                // +0x38
    long head;                                                 // +0x3C
    long tookCount;                                            // +0x40
    char pad44[0x2b0 - 0x44];
    long nShapes;                                              // +0x2B0
    DYN_Shape_* shapes;                                        // +0x2B4
    OBJ** uncol;                                               // +0x2B8
    unsigned long uncolCount;                                  // +0x2BC
    float f2c0;                                                // +0x2C0
    float f2c4;                                                // +0x2C4
    char pad2c8[4];
    unsigned long u2cc;                                        // +0x2CC
    unsigned long u2d0;                                        // +0x2D0
    unsigned long u2d4;                                        // +0x2D4
    DYN_Box_ box;                                              // +0x2D8 .. +0x31F
    unsigned char maxPush;                                     // +0x320

    float f32_GetSize(long i);
    void DirtyPos();
    void ABBoxCoords();
    void Reinit();
    void InitSnP();
    void DestroyReportList();
    DYN_tt_Report_* FindAdjacentTookReport(DYN_tt_Report_* a, DYN_tt_Report_* b, DYN_tt_Report_* c);
    void CleanDyingCOBFromReportList();
    void AddUncol(OBJ* o);
    void RemoveUncol(OBJ* o);
    DYN_tt_Report_* pt_GetReport(unsigned long a, unsigned long b);
    long RegisterToSnPIfApplyable();
    long Load(OBJ* o, unsigned long flags, void** out);
    void GetLocalPos(long i, MTH_tt_Vector3* out);
    void SetSize(long i, MTH_tt_Vector3* v);
    void SetLocalPos(long i, MTH_tt_Vector3* v);
    void ShapeAdd(unsigned long type, unsigned long flag);
    static DYN* spo_GetNewDYNInstance(OBJ* o, MDF* m);
};

// Paired-single vector copy through a compiler-allocated temporary (the target keeps its own floats in f0).
#define DYN_M_VecCopyT(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t; asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_802AB9F8(void* d, void* s, unsigned long n);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80033584(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void fn_80015FD4(MTH_tt_Vector3* d, const MTH_tt_Vector3* s, float k);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" OBJ_Mat_* fn_8006D108(OBJ* o, long a, long b);
extern "C" void fn_801109FC(OBJ* o, long a, long b);
extern "C" void fn_801210A4(DYN* d);
extern "C" void fn_800A0D10(DYN* d);
extern "C" void fn_800A5568(DYN* d, long a, long b, unsigned long* flags);
extern "C" void* fn_8003101C(void* mgr, void* arg, long* out, long a, long b, long c);
extern "C" long fn_801216E8(DYN* d, unsigned char* cur, unsigned long u4);
extern "C" void fn_801217E8(DYN* d, unsigned long u4);
extern "C" unsigned char fn_8002C964(unsigned char** cur, long a, long b);
extern "C" float fn_8002CE54(unsigned char** cur, long a, long b);
extern "C" unsigned long fn_8002CCDC(unsigned char** cur, long a, long b, long c);
extern "C" void fn_800312A4(unsigned long, void**, DYN* (*cb)(DYN_LoadArg_*), OBJ* o, long);
void MTH_ComputeAABoxSphere(MTH_tt_Sphere* s, MTH_tt_Box* out, MTH_tt_TrMatrix* m, unsigned long f);
void MTH_ComputeAABoxEllipse(MTH_tt_Ellipse* e, MTH_tt_Box* out, MTH_tt_TrMatrix* m, unsigned long f);
void MTH_ComputeAABoxBox(const MTH_tt_Box* b, MTH_tt_Box* out, const MTH_tt_TrMatrix* m, unsigned long f);
unsigned char* MTH_pu8_LoadSphereFromBuffer(MTH_tt_Sphere* s, unsigned char* p);
unsigned char* MTH_pu8_LoadEllipseFromBuffer(MTH_tt_Ellipse* e, unsigned char* p);
unsigned char* MTH_pu8_LoadBoxFromBuffer(MTH_tt_Box* b, unsigned char* p);
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
inline MTH_tt_Vector3* OBJ_WorldPos(OBJ* o) { return &fn_8006D108(o, 1, 1)->pos; }
extern void* lbl_8054DD80;
extern ViD* lbl_8054DD84;
extern char lbl_804A807C[];                                    // DYN heap
extern float lbl_8054F158;                                     // FLT_MAX (initial minimum)

// ---------------------------------------------------------------------------------------------

float DYN::f32_GetSize(long i) {
    if (i >= nShapes) return -1.0f;
    float dflt = -1.0f;
    switch (shapes[i].type) {
    case 0:
        return shapes[i].v[0];
    case 1: {
        float d0 = shapes[i].v[3] - shapes[i].v[0];
        float d1 = shapes[i].v[4] - shapes[i].v[1];
        float d2 = shapes[i].v[5] - shapes[i].v[2];
        double md = __fsel(d0 - d1, d0, d1);
        float m = (float)md;
        return (float)__fsel(m - d2, m, d2);
    }
    case 2: {
        double md = __fsel(shapes[i].v[0] - shapes[i].v[1], shapes[i].v[0], shapes[i].v[1]);
        float m = (float)md;
        return (float)__fsel(m - shapes[i].v[2], m, shapes[i].v[2]);
    }
    }
    return dflt;
}

void DYN::DirtyPos() {
    if (snpRef) ABBoxCoords();
}

extern "C" void fn_800A72BC(DYN* d) {
    fn_800A0D10(d);
}

extern "C" unsigned long fn_800A79C8() {
    return 0x50;
}

extern "C" long fn_800A79D0(DYN* d) {
    return d->RegisterToSnPIfApplyable();
}

// ---------------------------------------------------------------------------------------------

// NONMATCHING: 99.7% register numbers only: the loop-invariant constant 1 (r->took = 1) takes r28 and the report offset r27, the target the reverse
extern "C" long fn_800A6AB0(DYN* self, long idx, MTH_tt_Vector3* sizeV, MTH_tt_Vector3* posV) {
    MTH_tt_Vector3 oldPos;
    MTH_tt_Vector3 sizeAll;
    MTH_tt_Vector3 savedPos;
    float size = self->f32_GetSize(idx);
    fn_80017540(&sizeAll, size, size, size);
    self->GetLocalPos(idx, &oldPos);
    self->SetSize(idx, sizeV);
    self->SetLocalPos(idx, posV);
    float f31 = sizeV->x - size;
    OBJ_Mat_* m0 = fn_8006D108(self->obj, 1, 1);
    DYN_M_VecCopyT(&savedPos, &m0->pos);
    unsigned long n = 0;
    unsigned long flags = 0x10;
    while (n < self->maxPush) {
        self->prevCount = self->reportCount;
        fn_800A5568(self, 0, 0, &flags);
        long prev = self->prevCount;
        if ((unsigned long)self->reportCount == (unsigned long)prev) return 1;
        long off;
        DYN_tt_Report_* r;
        long best = -1;
        float bestD = lbl_8054F158;
        if (flags & 1) {
            off = prev * 0xe8;
            for (long k = prev; k < self->reportCount; k++, off += 0xe8) {
                if (((DYN_tt_Report_*)((char*)self->reports + off))->flags & 0x80000000) {
                    MTH_tt_Vector3 t;
                    fn_80010CE0(&t, &((DYN_tt_Report_*)((char*)self->reports + off))->pos, OBJ_WorldPos(self->obj));
                    float mag = PSVECMag(&t);
                    if (mag < bestD) {
                        bestD = mag;
                        best = k;
                    }
                }
            }
        }
        if (best == -1) return 1;
        r = &self->reports[best];
        MTH_tt_Vector3 d;
        fn_80010CE0(&d, &r->pos, OBJ_WorldPos(self->obj));
        fn_80033584(&d, &d);
        fn_80015FD4(&d, &d, f31);
        MTH_Vec3Add(&d, OBJ_WorldPos(self->obj), &d);
        self->obj->SetMatrixTranslation(&d, 1, 1);
        OBJ_Mat_* m = fn_8006D108(self->obj, 1, 1);
        DYN_M_VecCopyT(&self->obj->pt_GetMatrixOld()->pos, &m->pos);
        n += 1;
        r->took = 1;
    }
    self->obj->SetMatrixTranslation(&savedPos, 1, 1);
    self->SetSize(idx, &sizeAll);
    self->SetLocalPos(idx, &oldPos);
    return 0;
}

// NONMATCHING: 99.7% register numbers only: the loop-invariant constant 1 (r->took = 1) takes r28 and the report offset r27, the target the reverse
extern "C" long fn_800A6D60(DYN* self, long idx, MTH_tt_Vector3* sizeV, MTH_tt_Vector3* posV) {
    MTH_tt_Vector3 oldPos;
    MTH_tt_Vector3 sizeAll;
    MTH_tt_Vector3 savedPos;
    float size = self->f32_GetSize(idx);
    fn_80017540(&sizeAll, size, size, size);
    self->GetLocalPos(idx, &oldPos);
    self->SetSize(idx, sizeV);
    self->SetLocalPos(idx, posV);
    float f31 = sizeV->x - size;
    OBJ_Mat_* m0 = fn_8006D108(self->obj, 1, 1);
    DYN_M_VecCopyT(&savedPos, &m0->pos);
    unsigned long n = 0;
    unsigned long flags = 0x10;
    self->reportCount = 0;
    while (n < self->maxPush) {
        self->prevCount = self->reportCount;
        fn_800A5568(self, 0, 0, &flags);
        long prev = self->prevCount;
        if ((unsigned long)self->reportCount == (unsigned long)prev) break;
        long off;
        DYN_tt_Report_* r;
        long best = -1;
        float bestD = lbl_8054F158;
        if (flags & 1) {
            off = prev * 0xe8;
            for (long k = prev; k < self->reportCount; k++, off += 0xe8) {
                if (((DYN_tt_Report_*)((char*)self->reports + off))->flags & 0x80000000) {
                    MTH_tt_Vector3 t;
                    fn_80010CE0(&t, &((DYN_tt_Report_*)((char*)self->reports + off))->pos, OBJ_WorldPos(self->obj));
                    float mag = PSVECMag(&t);
                    if (mag < bestD) {
                        bestD = mag;
                        best = k;
                    }
                }
            }
        }
        if (best == -1) break;
        r = &self->reports[best];
        MTH_tt_Vector3 d;
        fn_80010CE0(&d, &r->pos, OBJ_WorldPos(self->obj));
        fn_80033584(&d, &d);
        fn_80015FD4(&d, &d, f31);
        MTH_Vec3Add(&d, OBJ_WorldPos(self->obj), &d);
        self->obj->SetMatrixTranslation(&d, 1, 1);
        OBJ_Mat_* m = fn_8006D108(self->obj, 1, 1);
        DYN_M_VecCopyT(&self->obj->pt_GetMatrixOld()->pos, &m->pos);
        n += 1;
        r->took = 1;
    }
    self->obj->SetMatrixTranslation(&savedPos, 1, 1);
    self->SetSize(idx, &sizeAll);
    self->SetLocalPos(idx, &oldPos);
    return n != self->maxPush;
}

extern "C" long fn_800A7014(DYN* self) {
    OBJ_Mat_* m = fn_8006D108(self->obj, 1, 1);
    MTH_tt_Vector3 pos;
    {
        register char* _d = (char*)&pos;
        register char* _s = (char*)&m->pos;
        register float _q;
        register float _p;
        asm { psq_l _p, 0(_s), 0, 0; psq_st _p, 0(_d), 0, 0; psq_l _q, 8(_s), 1, 0; psq_st _q, 8(_d), 1, 0 }
    }
    self->prevCount = self->reportCount;
    unsigned long flags = 0x10;
    fn_800A5568(self, 0, 0, &flags);
    long prev = self->prevCount;
    if ((unsigned long)self->reportCount == (unsigned long)prev) return 0;
    long off;
    long best = -1;
    float bestD = lbl_8054F158;
    if (flags & 1) {
        off = prev * 0xe8;
        for (long k = prev; k < self->reportCount; k++, off += 0xe8) {
            if (((DYN_tt_Report_*)((char*)self->reports + off))->flags & 0x80000000) {
                MTH_tt_Vector3 t;
                fn_80010CE0(&t, &((DYN_tt_Report_*)((char*)self->reports + off))->pos, OBJ_WorldPos(self->obj));
                float mag = PSVECMag(&t);
                if (mag < bestD) {
                    bestD = mag;
                    best = k;
                }
            }
        }
    }
    if (best == -1) return 0;
    DYN_tt_Report_* rep = self->reports + best;
    rep->took = 1;
    self->tookCount += 1;
    if ((unsigned long)self->head == 0xFFFFFFFF) {
        self->head = rep - self->reports;
        self->first = rep - self->reports;
        rep->next = -1;
    } else {
        rep->next = self->head;
        self->head = rep - self->reports;
    }
    return 1;
}

void DYN::Reinit() {
    DestroyReportList();
    ABBoxCoords();
    float keep0 = box.a[0];
    float keep3 = box.a[3];
    memset(&box, 0, 0x48);
    fn_80017540(&box.grav, 0.0f, 0.0f, -9.81f);
    box.a[0] = keep0;
    box.a[3] = keep3;
    if (uncol) {
        fn_800403C4(lbl_804A807C, uncol);
        uncol = 0;
        uncolCount = 0;
    }
    fn_801210A4(this);
}

void DYN::InitSnP() {
    if (RegisterToSnPIfApplyable()) ABBoxCoords();
}

void DYN::ABBoxCoords() {
    MTH_tt_Box acc;
    MTH_tt_Box t;
    fn_80017540(&acc.a, 0.0f, 0.0f, 0.0f);
    if (nShapes == 0) {
        fn_80017540(&acc.min, -100.0f, -100.0f, -100.0f);
        fn_80017540(&acc.max, 100.0f, 100.0f, 100.0f);
    } else {
        fn_80017540(&acc.min, 100.0f, 100.0f, 100.0f);
        fn_80017540(&acc.max, -100.0f, -100.0f, -100.0f);
        for (unsigned long i = 0; i < (unsigned long)nShapes; i++) {
            switch (shapes[i].type) {
            case 0:
                MTH_ComputeAABoxSphere((MTH_tt_Sphere*)((char*)&shapes[i] + 4), &t, (MTH_tt_TrMatrix*)fn_8006D108(obj, 1, 1), (shapes[i].flags & 1) ? 0 : 1);
                break;
            case 2:
                MTH_ComputeAABoxEllipse((MTH_tt_Ellipse*)((char*)&shapes[i] + 4), &t, (MTH_tt_TrMatrix*)fn_8006D108(obj, 1, 1), (shapes[i].flags & 1) ? 0 : 1);
                break;
            case 1:
                MTH_ComputeAABoxBox((const MTH_tt_Box*)((char*)&shapes[i] + 4), &t, (const MTH_tt_TrMatrix*)fn_8006D108(obj, 1, 1), (shapes[i].flags & 1) ? 0 : 1);
                break;
            default:
                fn_80017540(&t.a, 0.0f, 0.0f, 0.0f);
                fn_80017540(&t.min, 0.0f, 0.0f, 0.0f);
                fn_80017540(&t.max, 0.0f, 0.0f, 0.0f);
                break;
            }
            if (t.max.x > acc.max.x) acc.max.x = t.max.x;
            if (t.min.x < acc.min.x) acc.min.x = t.min.x;
            if (t.max.y > acc.max.y) acc.max.y = t.max.y;
            if (t.min.y < acc.min.y) acc.min.y = t.min.y;
            if (t.max.z > acc.max.z) acc.max.z = t.max.z;
            if (t.min.z < acc.min.z) acc.min.z = t.min.z;
        }
    }
    if (snpRef) {
        snpRef->SetAABBox(&acc);
        SnP_Manager::po_GetManager()->po_GetSnP(0)->RefIsDirty(snpRef, 1);
    }
}

void DYN::DestroyReportList() {
    if (reports) fn_800403C4(lbl_804A807C, reports);
    memset(&reports, 0, 0x20);
}

DYN_tt_Report_* DYN::FindAdjacentTookReport(DYN_tt_Report_* a, DYN_tt_Report_* b, DYN_tt_Report_* c) {
    DYN_tt_Report_* base = reports;
    DYN_tt_Report_* last = a + (reportCount - 1);
    DYN_tt_Report_* cur = a + 1;
    while (cur <= last && cur->took == 0) cur++;
    DYN_tt_Report_* prev = a - 1;
    while (prev >= base && prev->took == 0) prev--;
    return prev;
}

void DYN::CleanDyingCOBFromReportList() {
    DYN_tt_Report_* p;
    DYN_tt_Report_* base = reports;
    if (!base) return;
    DYN_tt_Report_* last = base + (reportCount - 1);
    for (p = last; p >= base; p--) {
        if (p->obj->vf2()) {
            if (p->took) {
                tookCount -= 1;
                FindAdjacentTookReport(p, 0, 0);
                head = -1;
                first = -1;
            }
            fn_802AB9F8(p, p + 1, (last - p) * 0xe8);
            memset(last, 0, 0x20);
            reportCount -= 1;
            last -= 1;
        }
    }
}

extern "C" DYN_tt_Report_* fn_800A76DC(DYN* self, DYN_tt_Report_* rep) {
    if (self->reports == 0) {
        self->reportCap = 10;
        self->reports = (DYN_tt_Report_*)fn_8001CBD8(lbl_804A807C, self->reportCap * 0xe8);
    } else if ((unsigned long)self->reportCount == (unsigned long)self->reportCap) {
        self->reportCap += 10;
        self->reports = (DYN_tt_Report_*)fn_800404E8(lbl_804A807C, self->reports, self->reportCap * 0xe8);
    }
    DYN_tt_Report_* dst = self->reports + self->reportCount;
    memcpy(dst, rep, 0xe8);
    self->reportCount += 1;
    return dst;
}

void DYN::AddUncol(OBJ* o) {
    if (!o) return;
    if (uncol == 0) {
        uncol = (OBJ**)fn_8001CBD8(lbl_804A807C, 0x14);
        uncolCount = 0;
    } else if (uncolCount % 5 == 0) {
        uncol = (OBJ**)fn_800404E8(lbl_804A807C, uncol, (uncolCount + 5) * 4);
    }
    uncol[uncolCount++] = o;
}

void DYN::RemoveUncol(OBJ* o) {
    unsigned long n;
    OBJ** list;
    if (o == 0 || (list = uncol) == 0) return;
    n = uncolCount;
    for (unsigned long k = 0; k < n; k++) {
        if (list[k] == o) {
            if (k != n - 1) list[k] = list[n - 1];
            uncolCount -= 1;
            return;
        }
    }
}

extern "C" long fn_800A78B8(DYN* self, OBJ* o) {
    OBJ** list;
    if (o == 0 || (list = self->uncol) == 0) return 0;
    unsigned long n = self->uncolCount;
    for (unsigned long i = 0; i < n; i++) {
        if (list[i] == o) return 1;
    }
    return 0;
}

DYN_tt_Report_* DYN::pt_GetReport(unsigned long a, unsigned long b) {
    if (!reports) return 0;
    unsigned long idx = head;
    if (idx == 0xFFFFFFFF) return 0;
    while (idx != 0xFFFFFFFF) {
        DYN_tt_Report_* r = &reports[idx];
        if (r->flags & b) {
            if (--a == 0xFFFFFFFF) {
                if (r->obj->vf2()) return 0;
                return r;
            }
        }
        idx = r->next;
    }
    return 0;
}

inline MTH_tt_Vector3* OBJ_OldPos(OBJ* o) { return &o->pt_GetMatrixOld()->pos; }

// NONMATCHING: 98.2% the target keeps the return flag and the cached obj pointer in separate saved registers
// (r29 / r30; ours shares one, so every register after r28 is shifted); b_OBJCanApply ignores its second argument:
// the original passes whatever r5 holds (never set), written here as an unset local.
long DYN::RegisterToSnPIfApplyable() {
    OBJ* o;
    SnP_Reference* r;
    long ret = 0;
    unsigned char* unset;
    long ok = lbl_8054DD84->b_OBJCanApply(obj, unset);
    if (ok && snpRef == 0) {
        snpRef = SnP_Manager::po_GetManager()->po_GetSnP(0)->po_GetFreeReference();
        o = obj;
        if (o->flags & 0x08000000) fn_801109FC(o, 1, 1);
        snpRef->SetPosOffset(&o->m0->pos);
        snpRef->SetOldPosOffset(OBJ_OldPos(obj));
        snpRef->obj = obj;
        snpRef->dyn = this;
        ret = 1;
    }
    if (!ok && snpRef) {
        r = snpRef;
        SnP_Manager::po_GetManager()->po_GetSnP(0)->DestroyRef(r, 0);
        snpRef = 0;
    }
    return ret;
}

// The declarations sit at function scope in this order (s, d, i, count, flag): that order gives the target's saved registers.
extern "C" DYN* fn_800A7AD0(DYN_LoadArg_* a) {
    unsigned char* cur;
    long outSize;
    DYN_Shape_* s;
    DYN* d;
    unsigned long i;
    unsigned long count;
    unsigned char flag;
    cur = (unsigned char*)fn_8003101C(lbl_8054DD80, a, &outSize, 0, 0, -1);
    if (!cur) return 0;
    d = DYN::spo_GetNewDYNInstance(a->obj8, 0);
    cur = (unsigned char*)fn_801216E8(d, cur, a->u4);
    if (!cur) {
        if (d) d->vf0(1);
        return 0;
    }
    if (d->version >= 1) fn_8002CCDC(&cur, 2, 0, 0);
    d->maxPush = fn_8002C964(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    d->f2c4 = fn_8002CE54(&cur, 2, 0);
    if (d->version >= 2) d->f2c0 = fn_8002CE54(&cur, 2, 0);
    else d->f2c0 = 0.0f;
    fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002CCDC(&cur, 2, 0, 0);
    if (d->version < 3) {
        d->ShapeAdd(fn_8002C964(&cur, 2, 0), 0);
        flag = fn_8002C964(&cur, 2, 0);
        s = d->shapes;
        switch (s->type) {
        case 0: cur = MTH_pu8_LoadSphereFromBuffer((MTH_tt_Sphere*)((char*)s + 4), cur); break;
        case 2: cur = MTH_pu8_LoadEllipseFromBuffer((MTH_tt_Ellipse*)((char*)s + 4), cur); break;
        case 1: cur = MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)((char*)s + 4), cur); break;
        }
        d->shapes->flags = flag;
    } else {
        count = fn_8002CCDC(&cur, 2, 0, 0);
        for (i = 0; i < count; i++) {
            d->ShapeAdd(fn_8002C964(&cur, 2, 0), 0);
            flag = fn_8002C964(&cur, 2, 0);
            s = &d->shapes[i];
            switch (s->type) {
            case 0: cur = MTH_pu8_LoadSphereFromBuffer((MTH_tt_Sphere*)((char*)s + 4), cur); break;
            case 2: cur = MTH_pu8_LoadEllipseFromBuffer((MTH_tt_Ellipse*)((char*)s + 4), cur); break;
            case 1: cur = MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)((char*)s + 4), cur); break;
            }
            d->shapes[i].flags = flag;
        }
    }
    if (d->version >= 4) d->u2cc = fn_8002CCDC(&cur, 2, 0, 0);
    if (d->version >= 5) {
        d->u2d0 = fn_8002CCDC(&cur, 2, 0, 0);
        d->u2d4 = fn_8002CCDC(&cur, 2, 0, 0);
    }
    fn_801217E8(d, a->u4);
    return d;
}

long DYN::Load(OBJ* o, unsigned long flags, void** out) {
    fn_800312A4(flags, out, fn_800A7AD0, o, 0);
    return 1;
}
