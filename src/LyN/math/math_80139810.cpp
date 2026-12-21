// COB (collision object) core: material list lookup, construction/destruction, SnP registration, bounding box,
// control apply. Engine functions 0x80139810-0x8013A614 (packet D0235).
// COB layout (from the asm): +0x00 vptr, +0x0A u16 (init 0x14), +0x18 OBJ*, +0x20 SnP_Reference*, +0x24 K3D_geometric*,
// +0x28 vtable object (released at +0x24), +0x34/+0x38 GMAT lists, +0x3C u16 type, +0x40/+0x44/+0x48 long,
// +0x4C/+0x50 float radii, +0x54 vector (12 bytes), +0x60/+0x64/+0x68 long (+0x68 = -1), +0x7C sub-table (0x8C stride).
// Virtual calls go through small dummy classes with filler virtuals (slot at vtable byte offset 8 + 4*N).
#include "LyN/lyn.h"

struct MTH_tt_Box { float v[9]; };             // 0x24 bytes: three vectors
// TrMatrix: current matrix (0x00), base rotation (0x40), position (0x80), flags (0x8C).
struct MTH_tt_TrMatrix {
    MTH_tt_Matrix44 m;
    MTH_tt_Matrix44 base;
    MTH_tt_Vector3 pos;
    unsigned long flags;
};
struct SnP_Reference;
struct K3D_geometric;
struct K3D_Scene;
struct MDF;

struct COB_tt_GameMaterial { unsigned long key; char pad[0x44]; };        // stride 0x48
struct COB_tt_GameMaterialList_ { COB_tt_GameMaterial* entries; unsigned long count; };

struct OBJ { char p0[0x14]; unsigned long flags14; unsigned long flags18; char* pt_GetMatrixOld(); };

struct SnP_Reference {
    void SetAABBox(MTH_tt_Box* box);
    void SetPosOffset(const MTH_tt_Vector3* v);
    void SetOldPosOffset(const MTH_tt_Vector3* v);
};
struct SnP {
    SnP_Reference* po_GetFreeReference();
    void DestroyRef(SnP_Reference* ref, unsigned long zero);
    void RefIsDirty(SnP_Reference* ref, unsigned long v);
};
struct SnP_Manager {
    static SnP_Manager* po_GetManager();
    SnP* po_GetSnP(unsigned long i) const;
};
// Virtual calls through the geometric's vtable: slot at 8 + 4*N (N filler virtuals before the called one).
struct K3D_geometric {
    virtual void s0(); virtual void Reinit(unsigned long a);              // +0x0C
    virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6();
    virtual void Release();                                               // +0x24
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void CleanData();                                             // +0x38
    virtual void CleanOld(unsigned long a);                               // +0x3C
    void AllocFaceNormals();
    void ComputeFaceNormals();
};
// Object released at COB+0x28 (same vtable slot +0x24).
struct COB_Obj28 {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6();
    virtual void Release();                                               // +0x24
};
// Bounding-box provider at shape+0x14: its vptr is at +4 (non-virtual base word first).
struct K3D_BoxProviderBase { long w0; };
struct K3D_BoxProvider : K3D_BoxProviderBase {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10();
    virtual void GetBox(void* out);                                       // +0x34
};
struct K3D_Scene {
    void DelSectorHashMesh(K3D_geometric* g);
};

struct COB {
    void* vptr;                                                       // +0x00
    unsigned long flags04;                                            // +0x04 (ctor sets 0x00700000)
    char p08[0x2];
    unsigned short u0a;                                               // +0x0A
    char p0c[0xc];
    OBJ* obj;                                                         // +0x18
    char p1c[0x4];
    SnP_Reference* ref;                                               // +0x20
    K3D_geometric* shape;                                             // +0x24
    COB_Obj28* l28;                                                   // +0x28
    unsigned long l2c, l30;
    void* l34;                                                        // +0x34
    void* l38;                                                        // +0x38
    unsigned short u3c;                                               // +0x3C
    char p3e[0x2];
    unsigned long l40, l44, l48;
    float f4c, f50;
    MTH_tt_Vector3 pos54;                                             // +0x54
    unsigned long l60;
    unsigned long l64;
    unsigned long l68;
    char p6c[0x10];
    char sub7c[0x8c];                                                 // +0x7C sub-table

    static COB_tt_GameMaterial* pt_SearchGameMaterial(COB_tt_GameMaterialList_* list, unsigned long key);
    static void DestroyGMATLib(COB_tt_GameMaterialList_* list);
    static COB* spo_GetNewCOBInstance(OBJ* o, MDF* m);
    COB* po_GetNewInstance(OBJ* o, MDF* m);
    void DestroyShape();
    void Destroy(unsigned long a, unsigned long b);
    void DestroyReferences();
    void DirtyPos();
    COB* po_Duplicate(OBJ* o, unsigned long a, MDF* m);
    void Reinit();
    void InitSnP();
    void AfterMatrixReAlloc();
    void ChangeControlApply(unsigned long a, unsigned long b);
    void ABBoxCoords();
    void ProcessGeom();
    void CleanGeometricData();
    void CleanIfOld(unsigned long a);
    long RegisterToSnPIfApplyable();
    void NavDynDataDel(unsigned long a);
    void NavDataDestroy(unsigned long a, unsigned long b);
    void NavDataInit();
    static void NavPathDataInit();
    void NavDynWallUpdate();
};

// COB's own vtable (vptr at +0): slot 0x08 is the deleting destructor, slot 0x6C the duplicate-instance method.
struct COB_VT {
    virtual void Dtor(long flag);                                          // +0x08
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10();
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual COB* Clone(OBJ* o, MDF* m);                                    // +0x6C
};

extern "C" void fn_80120F20(COB* self);
extern "C" void fn_80120F5C(COB* self, unsigned long a, unsigned long b);
extern "C" void fn_801210A4(COB* self);
extern "C" void fn_8012107C(COB* self, OBJ* o, COB* n, unsigned long a);
extern "C" void fn_80025044(void* p, long zero);
extern "C" void fn_80025120(void* p);
extern "C" void fn_80025170(void* p);
extern "C" void fn_80025884(void* p);
extern "C" void fn_800258C0(void* p, unsigned long size, unsigned long count, unsigned long zero);
extern "C" MTH_tt_Vector3* fn_80017540(void* v, float x, float y, float z);
extern "C" void fn_8015A200(void* v);
extern "C" long fn_80031E0C(COB_tt_GameMaterialList_* list);
extern "C" void* fn_802CC540(long a);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_80025A9C(void* p, unsigned long a, unsigned long zero);
extern "C" void* fn_80025B18(void* p, unsigned long key, void* payload);
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" unsigned long fn_80036ED0(char* m);
void LOA_AddRefToAddress(void* p, long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern char lbl_804A807C[0x480];                 // K3D heap
extern char lbl_8044D910[];                      // static "not found" material entry
extern char lbl_8044D958[];                      // COB vtable
extern char* lbl_8054E090;                       // K3D scene global (scene pointer at +0x10)
extern float lbl_8054F060;                       // 0.0f

void MTH_ComputeAABoxBox(const MTH_tt_Box* in, MTH_tt_Box* out, const MTH_tt_TrMatrix* m, unsigned long flags);
void MTH_ComputeAABoxCapsule(MTH_tt_Box* out, float r, float h, const MTH_tt_Vector3* c, const MTH_tt_TrMatrix* m, unsigned long flags);
void MTH_MergeBox(MTH_tt_Box* out, const MTH_tt_Box* a, const MTH_tt_Box* b);
extern "C" float fn_80016250(float x);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* v, float s);
extern "C" void fn_80010CE0(void* out, void* a, void* b);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// Static: binary search in the material list (sorted by key, stride 0x48); the static default when not found.
COB_tt_GameMaterial* COB::pt_SearchGameMaterial(COB_tt_GameMaterialList_* list, unsigned long key) {
    if (list == 0) return (COB_tt_GameMaterial*)lbl_8044D910;
    COB_tt_GameMaterial* base = list->entries;
    if (base == 0) return (COB_tt_GameMaterial*)lbl_8044D910;
    if (key == 0xFFFFFFFF) return (COB_tt_GameMaterial*)lbl_8044D910;
    unsigned long n = list->count;
    if (n == 0) return (COB_tt_GameMaterial*)lbl_8044D910;
    COB_tt_GameMaterial* end = base + (n - 1);
    while (base <= end) {
        unsigned long half = n >> 1;
        if (half != 0) {
            COB_tt_GameMaterial* mid = base + ((n & 1) ? half : half - 1);
            if (mid->key == key) return mid;
            if (mid->key > key) {
                end = mid - 1;
                n = (n & 1) ? half : half - 1;
            } else {
                base = mid + 1;
                n = half;
            }
        } else {
            if (n != 0) {
                if (base->key == key) return base;
                return (COB_tt_GameMaterial*)lbl_8044D910;
            }
        }
    }
    return (COB_tt_GameMaterial*)lbl_8044D910;
}

void COB::DestroyGMATLib(COB_tt_GameMaterialList_* list) {
    if (list && fn_80031E0C(list)) {
        fn_800403C4(lbl_804A807C, list->entries);
        fn_800403C4(lbl_804A807C, list);
    }
}

extern "C" COB* __ct__3COBFv(COB* self) {
    fn_80120F20(self);
    *(void**)self = lbl_8044D958;
    fn_80025884(&self->sub7c);
    self->u0a = 0x14;
    self->l38 = 0;
    self->l34 = 0;
    self->shape = 0;
    self->l28 = 0;
    self->l2c = 0;
    self->l30 = 0;
    fn_800258C0(&self->sub7c, 0x8c, 0xa, 0);
    self->u3c = 0;
    self->l68 = (unsigned long)-1;
    self->l64 = 0;
    self->l60 = 0;
    self->f4c = 0.0f;
    self->f50 = 0.0f;
    MTH_tt_Vector3* v = fn_80017540(&self->pos54, 0.0f, 0.0f, 0.0f);
    self->l44 = 0;
    self->flags04 |= 0x00100000;
    self->flags04 |= 0x00200000;
    self->l48 = 0;
    self->flags04 |= 0x00400000;
    self->l40 = 0;
    self->ref = 0;
    fn_8015A200(v);
    self->NavDataInit();
    COB::NavPathDataInit();
    return self;
}

COB* COB::spo_GetNewCOBInstance(OBJ* o, MDF* m) {
    COB* c;
    if (m) {
        c = (COB*)m;
    } else {
        unsigned long* tab = (unsigned long*)fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx = tab ? tab[*(unsigned long*)(heap + 0x388)] : 0;
        void* user = *(void**)(heap + idx * 0x2c + 0x3c);
        c = (COB*)fn_800400DC(heap, 0x98, (unsigned long)user);
        if (c) c = __ct__3COBFv(c);
    }
    c->obj = o;
    c->ref = 0;
    return c;
}

COB* COB::po_GetNewInstance(OBJ* o, MDF* m) {
    return spo_GetNewCOBInstance(o, m);
}

void COB::DestroyShape() {
    if (shape) {
        if (u3c == 1) {
            K3D_Scene* scene = *(K3D_Scene**)(lbl_8054E090 + 0x10);
            scene->DelSectorHashMesh(shape);
        }
        shape->Release();
        shape = 0;
    }
}

void COB::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) {
        if (ref) {
            SnP_Manager::po_GetManager()->po_GetSnP(0)->DestroyRef(ref, 0);
            ref = 0;
        }
        return;
    }
    if (obj) {
        char* s = *(char**)((char*)obj + 0x80);
        if (s && *(COB**)(s + 0x54) == this) *(void**)(s + 0x54) = 0;
    }
    fn_80025120(&sub7c);
    DestroyReferences();
    if (u3c == 2) NavDataDestroy(1, 1);
    if (ref) {
        SnP_Manager::po_GetManager()->po_GetSnP(0)->DestroyRef(ref, 1);
        ref = 0;
    }
    fn_80120F5C(this, a, b);
    if (a && this) ((COB_VT*)this)->Dtor(1);
}

// Destructor: returns this (hand-written symbol with the compiler's destructor signature).
extern "C" COB* __dt__3COBFv(COB* self, short flag) {
    if (self) {
        if ((char*)&self->sub7c) fn_80025044(&self->sub7c, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

void COB::DestroyReferences() {
    DestroyShape();
    if (l28) {
        l28->Release();
        l28 = 0;
    }
    if (l34) {
        DestroyGMATLib((COB_tt_GameMaterialList_*)l34);
        l34 = 0;
    }
    if (l38) {
        DestroyGMATLib((COB_tt_GameMaterialList_*)l38);
        l38 = 0;
    }
}

void COB::DirtyPos() {
    if (ref) ABBoxCoords();
}

// fn_80139D84: the sub-table of this COB is released with the 0x7C sub-table helper (tail call).
extern "C" void* fn_80139D84(COB* self, unsigned long key, void* payload) {
    return fn_80025B18(&self->sub7c, key, payload);
}

// fn_80139D8C: copies the 0x8C-byte record of the sub-table into out; returns 1 when a record exists.
extern "C" long fn_80139D8C(COB* self, unsigned long a, void* out) {
    void* src = fn_80025A9C(&self->sub7c, a, 0);
    if (!src) return 0;
    memcpy(out, src, 0x8c);
    return 1;
}

COB* COB::po_Duplicate(OBJ* o, unsigned long a, MDF* m) {
    COB* n = ((COB_VT*)this)->Clone(o, m);
    if (n->RegisterToSnPIfApplyable()) n->ABBoxCoords();
    n->u3c = u3c;
    n->l40 = l40;
    n->l68 = l68;
    n->shape = shape;
    LOA_AddRefToAddress(shape, 1);
    n->l34 = l34;
    LOA_AddRefToAddress(l34, 1);
    n->l38 = l38;
    LOA_AddRefToAddress(l38, 1);
    n->l44 = l44;
    n->l48 = l48;
    n->f4c = f4c;
    n->f50 = f50;
    {
        register MTH_tt_Vector3* _d = &n->pos54;
        register const MTH_tt_Vector3* _s = &pos54;
        register float t;
        asm {
            psq_l t, 0(_s), 0, 0
            psq_st t, 0(_d), 0, 0
            psq_l t, 8(_s), 1, 0
            psq_st t, 8(_d), 1, 0
        }
    }
    n->l60 = l60;
    fn_8012107C(this, o, n, a);
    char* s = (char*)obj;
    s = *(char**)(s + 0x80);
    if (s && *(COB**)(s + 0x54) == this) *(COB**)(s + 0x54) = n;
    return n;
}

// Pure MTH_Vec3Copy: two paired-single loads and stores (the asm uses f0/f1, not the macro's single register).
void MTH_Vec3Copy(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src) {
    register const MTH_tt_Vector3* _s = src;
    register MTH_tt_Vector3* _d = dst;
    register float a, b;
    asm {
        psq_l a, 0(_s), 0, 0
        psq_l b, 8(_s), 1, 0
        psq_st a, 0(_d), 0, 0
        psq_st b, 8(_d), 1, 0
    }
}
void COB::Reinit() {
    fn_801210A4(this);
    if (shape) shape->Reinit(0);
    ABBoxCoords();
    fn_80025170(&sub7c);
    if (u3c == 2) NavDynDataDel(1);
}

void COB::InitSnP() {
    if (RegisterToSnPIfApplyable()) ABBoxCoords();
}

void COB::AfterMatrixReAlloc() {
    if (ref) {
        const MTH_tt_Vector3* a = (const MTH_tt_Vector3*)(fn_8006D108(obj, 1, 1) + 0x80);
        ref->SetPosOffset(a);
        const MTH_tt_Vector3* b = (const MTH_tt_Vector3*)(obj->pt_GetMatrixOld() + 0x80);
        ref->SetOldPosOffset(b);
    }
}

extern "C" void fn_8013A034(COB* self) {
    self->NavDynWallUpdate();
}

void COB::ChangeControlApply(unsigned long a, unsigned long b) {
    bool r30 = false;
    if ((b != 0 && !(obj->flags14 & 0x400)) || (b == 0 && (obj->flags18 & 0x10000))) return;
    if (a != 0) {
        if (ref == 0) {
            ref = SnP_Manager::po_GetManager()->po_GetSnP(0)->po_GetFreeReference();
            const MTH_tt_Vector3* pa = (const MTH_tt_Vector3*)(fn_8006D108(obj, 1, 1) + 0x80);
            ref->SetPosOffset(pa);
            const MTH_tt_Vector3* pb = (const MTH_tt_Vector3*)(obj->pt_GetMatrixOld() + 0x80);
            ref->SetOldPosOffset(pb);
            r30 = true;
            *(OBJ**)ref = obj;
            *(COB**)((char*)ref + 4) = this;
        }
    } else {
        if (ref) {
            SnP_Manager::po_GetManager()->po_GetSnP(0)->DestroyRef(ref, 0);
            ref = 0;
        }
    }
    if (r30) ABBoxCoords();
}

void COB::ABBoxCoords() {
    if (shape == 0 && l60 == 0) return;
    MTH_tt_Box boxA, boxB, boxC, boxD;
    MTH_tt_Box* r30 = 0;
    unsigned long r29 = fn_80036ED0(fn_8006D108(obj, 1, 1));
    if (shape) {
        K3D_BoxProvider* sub = *(K3D_BoxProvider**)((char*)shape + 0x14);
        sub->GetBox(&boxA);
        fn_80017540(&boxA, 0, 0, 0);
        MTH_ComputeAABoxBox(&boxA, &boxB, (const MTH_tt_TrMatrix*)fn_8006D108(obj, 1, 1), r29);
        r30 = &boxB;
    }
    if (l60) {
        MTH_ComputeAABoxCapsule(&boxC, f4c, f50, &pos54, (const MTH_tt_TrMatrix*)fn_8006D108(obj, 1, 1), r29);
        r30 = &boxC;
    }
    if (shape && l60) {
        MTH_MergeBox(&boxD, &boxB, &boxC);
        r30 = &boxD;
    }
    if (r30) {
        if (obj->flags14 & 0x10000000) {
            float a = r30->v[3];
            float c = r30->v[6];
            r30->v[6] = -a;
            r30->v[3] = -c;
        }
        if (obj->flags14 & 0x20000000) {
            float a = r30->v[4];
            float c = r30->v[7];
            r30->v[7] = -a;
            r30->v[4] = -c;
        }
        if (obj->flags14 & 0x40000000) {
            float a = r30->v[5];
            float c = r30->v[8];
            r30->v[8] = -a;
            r30->v[5] = -c;
        }
    }
    if (ref) {
        ref->SetAABBox(r30);
        SnP_Manager::po_GetManager()->po_GetSnP(0)->RefIsDirty(ref, 1);
    }
}

void COB::ProcessGeom() {
    if (shape) {
        shape->AllocFaceNormals();
        shape->ComputeFaceNormals();
    }
}

void COB::CleanGeometricData() {
    if (shape) shape->CleanData();
}

void COB::CleanIfOld(unsigned long a) {
    if (shape) shape->CleanOld(a);
}

// Mode 0 / 1 / other select the axis pair (x,y / y,z / x,z): x-or-y, and y-or-z.
inline float CAB_SelXY(const MTH_tt_Vector3* v, unsigned long m) { return m == 0 ? v->x : (m == 1 ? v->y : v->x); }
inline float CAB_SelYZ(const MTH_tt_Vector3* v, unsigned long m) { return m == 0 ? v->y : v->z; }

// Barycentric alpha (out) and beta (out) of point d-offset along a/b/c; returns 0 when outside.
long COB_ComputeAlphaBeta(
        MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* d,
        float* alpha, float* beta, unsigned long mode) {
    MTH_tt_Vector3 n;
    if (d) {
        // Paired-single vector copy with a compiler-allocated register (plain C: n = *d).
        register MTH_tt_Vector3* _d = &n;
        register const MTH_tt_Vector3* _s = d;
        register float t;
        asm {
            psq_l t, 0(_s), 0, 0
            psq_st t, 0(_d), 0, 0
            psq_l t, 8(_s), 1, 0
            psq_st t, 8(_d), 1, 0
        }
    } else {
        fn_80017540(&n, 0.0f, 0.0f, 0.0f);
    }
    *beta = -100000.0f;
    MTH_tt_Vector3* np = &n;
    float a_sel = CAB_SelXY(a, mode);
    float c_yz = CAB_SelYZ(c, mode);
    float a_yz = CAB_SelYZ(a, mode);
    float c_sel = CAB_SelXY(c, mode);
    float num;
    float t30;
    t30 = c_sel * a_yz - c_yz * a_sel;
    num = CAB_SelXY(c, mode) * (CAB_SelYZ(np, mode) - CAB_SelYZ(b, mode))
          - CAB_SelYZ(c, mode) * (CAB_SelXY(np, mode) - CAB_SelXY(b, mode));
    if (fn_80016250(t30) < 0.00001f) return 0;
    float al = num / t30;
    *alpha = al;
    if (al < -0.00001f || al > 1.00001f) return 0;
    MTH_tt_Vector3 p14;
    fn_80015FD4(&p14, a, al);
    MTH_Vec3AddEqual(&p14, b);
    MTH_tt_Vector3 p8;
    fn_80010CE0(&p8, &p14, np);
    *beta = MTH_f32_Vec3DotProduct(&p8, c);
    return 1;
}

void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
void MTH_TrMatrixVec3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
extern "C" void* memset(void* d, int c, unsigned long n);

// Builds the frame (axes u, v = w x u, w; origin o), inverts it and expresses the three triangle points
// (*pa, *pb, *pc) and two more points (q0, q1, without the translation) in that local frame.
// Paired-single copies with compiler-allocated registers (the target renames and forwards them).
#define COB_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s);     register float _b, _a;     asm { psq_l _a, 0(_s), 0, 0; psq_st _a, 0(_d), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _b, 8(_d), 1, 0 } }
#define COB_Mat44CopyR(d, s) { register MTH_tt_Matrix44* _d = (d); register const MTH_tt_Matrix44* _s = (s);     register float c7, c6, c5, c4, c3, c2, c1, c0;     asm { psq_l c0, 0x0(_s), 0, 0; psq_l c1, 0x8(_s), 0, 0; psq_l c2, 0x10(_s), 0, 0; psq_l c3, 0x18(_s), 0, 0;           psq_l c4, 0x20(_s), 0, 0; psq_l c5, 0x28(_s), 0, 0; psq_l c6, 0x30(_s), 0, 0; psq_l c7, 0x38(_s), 0, 0;           psq_st c0, 0x0(_d), 0, 0; psq_st c1, 0x8(_d), 0, 0; psq_st c2, 0x10(_d), 0, 0; psq_st c3, 0x18(_d), 0, 0;           psq_st c4, 0x20(_d), 0, 0; psq_st c5, 0x28(_d), 0, 0; psq_st c6, 0x30(_d), 0, 0; psq_st c7, 0x38(_d), 0, 0 } }

void COB_Mesh_BarycentricData(
        const MTH_tt_Vector3* o, MTH_tt_Vector3* u, MTH_tt_Vector3* v, MTH_tt_Vector3* w,
        MTH_tt_Vector3* la, MTH_tt_Vector3* lb, MTH_tt_Vector3* lc,
        MTH_tt_Vector3** pa, MTH_tt_Vector3** pb, MTH_tt_Vector3** pc,
        MTH_tt_Vector3* lq0, MTH_tt_Vector3* lq1, const MTH_tt_Vector3* q0, const MTH_tt_Vector3* q1) {
    MTH_tt_TrMatrix m;
    MTH_tt_TrMatrix inv;
    MTH_Vec3CrossProduct(v, w, u);
    memset(&m, 0, sizeof(m));
    m.base.m[3][3] = 1.0f;
    m.base.m[2][2] = 1.0f;
    m.base.m[1][1] = 1.0f;
    m.base.m[0][0] = 1.0f;
    m.m.m[3][3] = 1.0f;
    m.m.m[2][2] = 1.0f;
    m.m.m[1][1] = 1.0f;
    m.m.m[0][0] = 1.0f;
    COB_VecCopyR(&m.pos, o);
    COB_VecCopyR((MTH_tt_Vector3*)m.base.m[0], u);
    COB_VecCopyR((MTH_tt_Vector3*)m.base.m[1], v);
    COB_VecCopyR((MTH_tt_Vector3*)m.base.m[2], w);
    COB_Mat44CopyR(&m.m, &m.base);
    MTH_TrMatrixInvert(&inv, &m);
    MTH_TrMatrixVec3Transform(la, &inv, *pa);
    MTH_Vec3AddEqual(la, &inv.pos);
    MTH_TrMatrixVec3Transform(lb, &inv, *pb);
    MTH_Vec3AddEqual(lb, &inv.pos);
    MTH_TrMatrixVec3Transform(lc, &inv, *pc);
    MTH_Vec3AddEqual(lc, &inv.pos);
    MTH_TrMatrixVec3Transform(lq0, &inv, q0);
    MTH_TrMatrixVec3Transform(lq1, &inv, q1);
}
