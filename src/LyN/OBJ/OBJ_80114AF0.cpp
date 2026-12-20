// Engine: OBJ (object tree: child list, render, bounds, sector update), 0x80114AF0-0x80117A50 (packet D0522).
// OBJ field layout (from the asm): +0x0C children (OBJ_List*), +0x14 flags, +0x18 flags, +0x1C flags,
//   +0x2C child list (items), +0x30 item stride, +0x38 item count, +0x64 u16 sector list (max 8), +0x74 u8 sector count,
//   +0x78 u8 sector mode, +0x79 u8 sector-edit count, +0x80 ptr, +0x84 ptr to a handle (its first word is an OBJ*),
//   +0x8C ptr, +0x90 BV_BoundingVolume* (current bounds), +0x94 OBJ_AABB* (bounds record), +0x98 u16 sector-edit ids.
// Virtual calls go through real classes (OBJ_Child, BV_BoundingVolume): slot N is at vtable + 8 + 4*N.
// Flag masks are the ones the asm tests (rlwinm masks decoded to values).
#include "LyN/lyn.h"

struct OBJ_List { OBJ** items; long count; };
struct OBJ_ { char pad[0xc]; OBJ_List* children; };

struct TOOarray;
struct TOOkdNode;
struct K3D_GizmosArray;
struct MTH_tt_Box;
// Bounding volume: kind word +0x00 (4 = infinite), vptr +0x04 (after the first data member), references +0x0C.
// Virtual slot +0x10 sets the box, +0x34 reads it.
class BV_BoundingVolume {
public:
    unsigned long type;           // 0x00
    virtual void vf0();
    virtual void vf1();
    virtual void SetBox(MTH_tt_Box* box);          // +0x10
    virtual void vf3();
    virtual void GetPoint(MTH_tt_Vector3* pt, char* desc);   // +0x18
    virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void GetBox(MTH_tt_Box* box);          // +0x34
    unsigned long p8;             // 0x08
    unsigned long refs;           // 0x0C
};
// Child modifier of an OBJ (items at +0x2C, stride +0x30). Virtual slot N is at 8 + 4*N.
class OBJ_Child {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15();
    virtual void SetGizmo(void* g);                                       // +0x48
    virtual void UpdateRenderState(unsigned char flag);                   // +0x4C
    virtual BV_BoundingVolume* UpdateBVChange(BV_BoundingVolume* bv);     // +0x50 (returns the child's new bounds)
    virtual void vf19();
    virtual void PropagateSecto(unsigned short* arr, unsigned char n);    // +0x58
    virtual void UpdateDisplayMatrix();                                   // +0x5C
    virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25(); virtual void vf26();
    virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual long TestF(float f, void* p, void* s);                        // +0x80
    virtual long TestP(void* a, void* b, void* s);                        // +0x84
    virtual long GetBounds(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* d);   // +0x88
};
struct BV_OOBox;
struct MTH_tt_TrMatrix;
struct MDF;

// Full field view of OBJ used by the functions of this packet (char padding up to real offsets).
struct OBJ_V {
    char p0[0x0C];
    void* f0C;                 // children (OBJ_List*)
    char p10[4];
    unsigned long f14;         // flags
    unsigned long f18;         // flags
    unsigned long f1C;         // flags
    char p20[0x0C];
    char* items;               // 0x2C
    unsigned long stride;      // 0x30
    unsigned long p34;
    unsigned long count;       // 0x38
    char p3C[0x28];
    unsigned short sec[8];     // 0x64
    unsigned char secCount;    // 0x74
    char p75[3];
    unsigned char mode;        // 0x78
    unsigned char secEdit;     // 0x79
    char p7A[6];
    void* f80;                 // 0x80
    void* f84;                 // 0x84
    char p88[4];
    void* f8C;                 // 0x8C
    void* f90;                 // 0x90 BV_BoundingVolume*
    void* f94;                 // 0x94 OBJ_AABB*
    unsigned short* f98;       // 0x98
};

// Bounds record of an OBJ (0x2C bytes, allocated in fn_80114CE0): min/max are the world box, lc the local centre.
struct OBJ_AABB {
    MTH_tt_Vector3 mn;         // 0x00
    float r;                   // 0x0C
    MTH_tt_Vector3 mx;         // 0x10
    MTH_tt_Vector3 lc;         // 0x1C
    unsigned long f28;         // 0x28
};

struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x24

struct ViD {
    long b_TestFilterModifier(void* m);
    void* po_ModifierGetByType(TOOarray* arr, unsigned short type, unsigned long index);
};

class K3D_Scene {
public:
    void ComputeSectorListFromPoint(unsigned char mode, const MTH_tt_Vector3& pt, unsigned long max, unsigned short* out, unsigned long& count);
    void ComputeSectorListFromBV(unsigned char mode, const MTH_tt_TrMatrix* m, const BV_BoundingVolume* bv, unsigned long max, unsigned short* out, unsigned long& count);
};
struct K3D_Engine_ { char pad[0x10]; K3D_Scene* scene; };

template <class T, class V, int N> struct TOOkdtree {
    void AddToTree(TOOkdNode* root, T* o, const V* a, const V* b);
};

template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long n;          // 0x04
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
    };
};
struct BVPool_ {
    void** data;                  // 0x00
    unsigned long count;          // 0x04
    unsigned long max;            // 0x08
    unsigned long n;              // 0x0C
    unsigned long align;          // 0x10
};

struct OBJ {
    void RenderVP();
    void SetGizmo(K3D_GizmosArray* g, MDF* m);
    void UpdateRenderState(unsigned char flag);
    void UpdateBVChange(BV_BoundingVolume* bv);
    void UpdateDisplayMatrix();
    void UpdateSecto();
    void PropagateSecto(unsigned short* arr, unsigned char n);
};

extern char* lbl_8054DD84;                 // universe (ViD singleton)
extern char* lbl_8054E090;                 // K3D engine (scene at +0x10, u16 at +0x2C0 = render gate)
extern char lbl_804A807C[0x480];           // engine heap
extern char lbl_804B2904[];                // handler registry
extern BVPool_* lbl_8054DB48;              // BV_OOBox pool
extern float lbl_8054F080;                 // -1.0f
extern float lbl_8054F078;                 // 1.0f

extern "C" long fn_80114CE0(OBJ* obj);

extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" void* fn_800817F0();
extern "C" long fn_8007E2C0();
extern "C" void* fn_8007E2EC();
extern "C" void fn_8007E434(long v);
extern "C" void* fn_800EB850();
extern "C" void fn_80080290(MTH_tt_Matrix44* m);
extern "C" void fn_8010FF28(OBJ* o, const MTH_tt_Matrix44* m, long a, long b);
extern "C" void fn_80036CC0(void* dst, const void* src);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);
extern "C" void MTH_Matrix44SetExtra__FP15MTH_tt_Matrix44(MTH_tt_Matrix44* m);
extern "C" void fn_80077540(void* self, TOOarray* arr, OBJ* o);
extern "C" void* fn_80076DE4(char* vid, char* table, unsigned long type, unsigned long index);
extern "C" long fn_8003BD54(const void* a, const void* b, unsigned long n);
extern "C" void fn_802AB9F8(void* dst, void* src, unsigned long n);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* owner);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* owner);
extern "C" unsigned long* fn_802CC540(long);
extern "C" long fn_800179D0(void* pool, unsigned long n);
extern "C" void* __ct__8BV_OOBoxFRC10MTH_tt_Box(void* self, const MTH_tt_Box* b);
extern "C" void Release__17BV_BoundingVolumeFv(void* bv);
extern "C" void fn_80025B18(void* registry, unsigned long id, void* entry);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* s, float f);
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Min(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Max(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// ---- 0x80114AF0: first child (in the modifier list of o) whose virtual slot 0x80 accepts (f, p, s).
extern "C" long fn_80114AF0(OBJ* obj, float f, void* p) {
    OBJ_V* o = (OBJ_V*)obj;
    unsigned long count = o->count;
    OBJ_Child* m;
    unsigned long i;
    for (i = 0; i < count; i++) {
        m = *(OBJ_Child**)(o->items + i * o->stride);
        if (m != 0 && ((ViD*)lbl_8054DD84)->b_TestFilterModifier(m) != 0) {
            void* s = fn_8006D108(obj, 1, 1);
            if (m->TestF(f, p, s) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

// ---- 0x80114BB0: same walk as fn_80114AF0 with virtual slot 0x84 taking (a1, a2, s).
extern "C" long fn_80114BB0(OBJ* obj, void* a1, void* a2) {
    OBJ_V* o = (OBJ_V*)obj;
    unsigned long count = o->count;
    OBJ_Child* m;
    unsigned long i;
    for (i = 0; i < count; i++) {
        m = *(OBJ_Child**)(o->items + i * o->stride);
        if (m != 0 && ((ViD*)lbl_8054DD84)->b_TestFilterModifier(m) != 0) {
            void* s = fn_8006D108(obj, 1, 1);
            if (m->TestP(a1, a2, s) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

// ---- 0x80114C68: (re)build the bounds record if missing and insert the object into the universe kd-tree.
extern "C" void fn_80114C68(OBJ* obj) {
    OBJ_V* o = (OBJ_V*)obj;
    if (o->f94 == 0) {
        fn_80114CE0(obj);
    }
    void* p = o->f94;
    if (p != 0) {
        TOOkdtree<OBJ, MTH_tt_Vector3, 0>* kd = (TOOkdtree<OBJ, MTH_tt_Vector3, 0>*)(lbl_8054DD84 + 0x6d28);
        kd->AddToTree(*(TOOkdNode**)kd, obj, p ? (const MTH_tt_Vector3*)p : 0, p ? (const MTH_tt_Vector3*)((char*)p + 0x10) : 0);
    }
}

#pragma push
#pragma always_inline on
// Paired-single vector copy (hand-written asm in the original), inlined.
inline void OBJ_VecCopy(register MTH_tt_Vector3* d, register MTH_tt_Vector3* a) {
    register float xy, z;
    asm {
        psq_l xy, 0x0(a), 0, 0
        psq_l z, 0x8(a), 1, 0
        psq_st xy, 0x0(d), 0, 0
        psq_st z, 0x8(d), 1, 0
    }
}
inline void OBJ_VecCopy1(register MTH_tt_Vector3* d, register MTH_tt_Vector3* a) {
    register float t;
    asm {
        psq_l t, 0x0(a), 0, 0
        psq_st t, 0x0(d), 0, 0
        psq_l t, 0x8(a), 1, 0
        psq_st t, 0x8(d), 1, 0
    }
}
inline void OBJ_VecScale(register MTH_tt_Vector3* v, register float k) {
    register float r, t;
    asm {
        psq_l t, 0x0(v), 0, 0
        ps_muls0 t, t, k
        psq_st t, 0x0(v), 0, 0
        psq_l t, 0x8(v), 1, 0
        ps_muls0 r, t, k
        psq_st r, 0x8(v), 1, 0
    }
}
inline void OBJ_VecSub(register MTH_tt_Vector3* d, register MTH_tt_Vector3* a, register MTH_tt_Vector3* b) {
    register float bz, az, bxy, axy;
    asm {
        psq_l axy, 0x0(a), 0, 0
        psq_l bxy, 0x0(b), 0, 0
        psq_l az, 0x8(a), 1, 0
        ps_sub bxy, axy, bxy
        psq_l bz, 0x8(b), 1, 0
        ps_sub axy, az, bz
        psq_st bxy, 0x0(d), 0, 0
        psq_st axy, 0x8(d), 1, 0
    }
}

// ---- 0x80114CE0: union of the bounds of the children (and of the modifier chain when flag 0x08000000 is set);
// allocates the OBJ_AABB record when at least one child reports bounds. Returns 1 when a record was built.
// Accumulators from the asm: mn1/mx1 give the local centre and the radius, mn2/mx2 the box (mn/mx).
// NONMATCHING: 99.6% scratch registers of the centre/radius pointers and one FPR of the difference
extern "C" long fn_80114CE0(OBJ* obj) {
    OBJ_V* o = (OBJ_V*)obj;
    unsigned long j;
    unsigned long n;
    unsigned long nmod;
    long has;
    OBJ_V* cur;
    void* mm;
    unsigned long k;
    MTH_tt_Vector3 mn1, mx1, c1, c2, mn2, mx2, c3, c4;
    has = 0;
    mm = 0;
    nmod = 1;

    if (o->f14 & 0x08000000) {
        mm = ((ViD*)lbl_8054DD84)->po_ModifierGetByType((TOOarray*)((char*)obj + 0x2c), 6, 0);
        if (mm != 0) {
            void* p = *(void**)((char*)mm + 0x20);
            if (p != 0) {
                nmod = *(unsigned long*)((char*)p + 0x0c) + 1;
            }
        }
    }
    cur = o;
    for (k = 0; k < nmod; k++) {
        if (k != 0) {
            cur = (OBJ_V*)*(void**)(*(char**)((char*)mm + 0x24) + (k - 1) * *(unsigned long*)((char*)mm + 0x28));
        }
        n = cur->count;
        for (j = 0; j < n; j++) {
            OBJ_Child* ch = *(OBJ_Child**)(cur->items + j * cur->stride);
            if (ch->GetBounds(&c1, &c2, &c3, &c4) != 0) {
                if (has) {
                    MTH_Vec3Min(&mn1, &mn1, &c1);
                    MTH_Vec3Max(&mx1, &mx1, &c2);
                    MTH_Vec3Min(&mn2, &mn2, &c3);
                    MTH_Vec3Max(&mx2, &mx2, &c4);
                } else {
                    OBJ_VecCopy(&mn1, &c1);
                    OBJ_VecCopy(&mx1, &c2);
                    OBJ_VecCopy(&mn2, &c3);
                    OBJ_VecCopy(&mx2, &c4);
                }
                has = 1;
            }
        }
    }
    if (has) {
        // heap user stack: push the owner, allocate the record, pop (as in the asm)
        char* hp = (char*)fn_80007368(lbl_804A807C);
        unsigned long id = 1;
        *(unsigned long*)(hp + 0x24) = id;
        unsigned long top = *(unsigned long*)(hp + 0x20) + 1;
        *(unsigned long*)(hp + 0x20) = top;
        *(unsigned long*)(hp + top * 4) = id;
        o->f94 = fn_800400DC(lbl_804A807C, 0x2c, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        char* hq = (char*)fn_80007368(lbl_804A807C);
        unsigned long t2 = *(unsigned long*)(hq + 0x20);
        if (t2 == 0) {
            *(long*)(hq + 0x24) = 0;
            *(long*)(hq + 0x20) = -1;
        } else {
            *(unsigned long*)(hq + 0x20) = t2 - 1;
            *(void**)(hq + 0x24) = *(void**)(hq + (t2 - 1) * 4);
        }
        OBJ_AABB* a = (OBJ_AABB*)o->f94;
        OBJ_VecCopy1(&a->mn, &mn2);
        OBJ_VecCopy1(&a->mx, &mx2);
        MTH_Vec3Add(&a->lc, &mn1, &mx1);
        OBJ_VecScale(&((OBJ_AABB*)o->f94)->lc, 0.5f);
        MTH_tt_Vector3 diff;
        OBJ_VecSub(&diff, &mn1, &mx1);
        ((OBJ_AABB*)o->f94)->r = 0.5f * PSVECMag(&diff);
        ((OBJ_AABB*)o->f94)->f28 = 0;
    }
    return has;
}

#pragma pop

// ---- 0x80114FCC: world bounds of the object from its matrix, the local centre and the radius.
// NONMATCHING: 99.8% register choice of the last ps_add/psq_st pair
extern "C" void fn_80114FCC(OBJ* obj) {
    OBJ_V* o = (OBJ_V*)obj;
    OBJ_AABB* a = (OBJ_AABB*)o->f94;
    float* d = (float*)fn_8006D108(obj, 1, 1);
    MTH_tt_Vector3 tmp;
    register char* dd = (char*)d;
    register char* aa = (char*)a;
    register MTH_tt_Vector3* tp = &tmp;
    asm {
        psq_l f4, 0x1c(aa), 0, 0
        psq_l f1, 0x0(dd), 0, 0
        psq_l f3, 0x24(aa), 1, 0
        ps_muls0 f0, f1, f4
        psq_l f1, 0x10(dd), 0, 0
        ps_madds1 f2, f1, f4, f0
        psq_l f1, 0x20(dd), 0, 0
        ps_madds0 f0, f1, f3, f2
        psq_st f0, 0x0(tp), 0, 0
        psq_l f2, 0x8(dd), 1, 0
        psq_l f0, 0x18(dd), 1, 0
        ps_merge00 f1, f2, f0
        psq_l f0, 0x28(dd), 1, 0
        ps_mul f2, f4, f1
        ps_mul f1, f3, f0
        ps_sum0 f0, f2, f0, f2
        ps_add f0, f1, f0
        psq_st f0, 0x8(tp), 1, 0
    }
    MTH_Vec3Add(&tmp, &tmp, (MTH_tt_Vector3*)((char*)d + 0x80));
    MTH_Vec3Add(&((OBJ_AABB*)o->f94)->mn, &tmp, -((OBJ_AABB*)o->f94)->r);
    MTH_Vec3Add(&((OBJ_AABB*)o->f94)->mx, &tmp, ((OBJ_AABB*)o->f94)->r);
}

// ---- 0x80115090: d = s + f on each component.
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* s, float f) {
    // f stays in f1 (the asm uses it directly): x,y packed with ps_merge00, z stored as a single.
    register MTH_tt_Vector3* _d = d;
    register const MTH_tt_Vector3* _s = s;
    asm {
        lfs f2, 0x4(_s)
        lfs f0, 0x0(_s)
        fadds f3, f2, f1
        lfs f2, 0x8(_s)
        fadds f0, f0, f1
        fadds f1, f2, f1
        ps_merge00 f0, f0, f3
        stfs f1, 0x8(_d)
        psq_st f0, 0x0(_d), 0, 0
    }
}

// ---- 0x801150B8: render the child list through the render-view walker.
void OBJ::RenderVP() {
    fn_80077540(lbl_8054DD84, (TOOarray*)((char*)this + 0x2c), this);
}

// ---- 0x801150C8: give the gizmo array to each child (the child equal to m is skipped and clears the filter).
void OBJ::SetGizmo(K3D_GizmosArray* g, MDF* m) {
    OBJ_V* o = (OBJ_V*)this;
    unsigned long count = o->count;
    if (m != 0) {
        unsigned long i;
        for (i = 0; i < count; i++) {
            OBJ_Child* e = *(OBJ_Child**)(o->items + i * o->stride);
            if (e == 0) {
                continue;
            }
            if (e == (void*)m) {
                m = 0;
                continue;
            }
            if (m == 0) {
                e->SetGizmo(g);
            }
        }
    } else {
        unsigned long i;
        for (i = 0; i < count; i++) {
            OBJ_Child* e = *(OBJ_Child**)(o->items + i * o->stride);
            if (e != 0) {
                e->SetGizmo(g);
            }
        }
    }
}

// ---- 0x801151A0: recompute the render state flags of this object and notify the children with flag.
// NONMATCHING: 99.7% register allocation of the flag tests
void OBJ::UpdateRenderState(unsigned char flag) {
    OBJ_V* o = (OBJ_V*)this;
    unsigned long f18 = o->f18;
    if (!(f18 & 0x00400000)) {
        if (*(unsigned short*)(lbl_8054E090 + 0x2c0) == 0) {
            return;
        }
    }
    void* a = o->f8C;
    void* fl = o->f80;
    unsigned long v1 = 1;
    unsigned long v2 = 1;
    unsigned long v3 = 0;
    if (a != 0) {
        unsigned long am = *(unsigned long*)((char*)a + 4);
        if (!(am & 0x8) || !(*(unsigned long*)((char*)*(void**)((char*)a + 0x18) + 0x18) & 0x1000)) {
            v1 = 0;
        }
        if (!(am & 0x8) || !(*(unsigned long*)((char*)*(void**)((char*)a + 0x18) + 0x18) & 0x800)) {
            v2 = 0;
        }
    }
    unsigned long f14 = o->f14;
    if (!(f14 & 0x20)) {
        if (!(*(unsigned long*)(lbl_8054DD84 + 4) & 0x4)) {
            v1 = 0;
            v2 = 0;
        }
    }
    if (f18 & 0x0000C000) {
        v1 = 0;
        v2 = 0;
    }
    if (f14 & 0x1000) {
        v3 = v2;
        v1 = 0;
        v2 = 0;
    }
    void* h = o->f84;
    if ((h ? *(void**)h : 0) != 0) {
        fl = ((OBJ_V*)(h ? *(void**)h : 0))->f80;
        if (!(*(unsigned long*)((char*)(h ? *(void**)h : 0) + 0x18) & 0x1000)) {
            v1 = 0;
        }
        if (!(*(unsigned long*)((char*)(h ? *(void**)h : 0) + 0x18) & 0x800)) {
            v2 = 0;
        }
        void* mod = fn_80076DE4(lbl_8054DD84, (char*)(h ? *(void**)h : 0) + 0x2c, 6, 0);
        if (mod != 0) {
            if (!(*(unsigned long*)((char*)mod + 4) & 0x8)) {
                v1 = 0;
                v2 = 0;
            }
        }
    }
    if (fl != 0) {
        if (*(unsigned long*)((char*)fl + 0x58) & 1) {
            v1 = 0;
            v2 = 0;
        }
    }
    if (v1) {
        o->f18 |= 0x1000;
    } else {
        o->f18 &= ~0x1000u;
    }
    if (v2) {
        o->f18 |= 0x800;
    } else {
        o->f18 &= ~0x800u;
    }
    if (v3) {
        o->f18 |= 0x00800000;
    } else {
        o->f18 &= ~0x00800000u;
    }
    if (flag != 0) {
        unsigned long i;
        unsigned long count = o->count;
        for (i = 0; i < count; i++) {
            OBJ_Child* e = *(OBJ_Child**)(o->items + i * o->stride);
            if (e != 0) {
                e->UpdateRenderState(flag);
            }
        }
    }
}

// fn_80185D1C (heap allocation with the owner of the current thread), inlined in the original.
inline void* OBJ_HeapAlloc(void* heap, unsigned long size, unsigned long align) {
    unsigned long* tbl = fn_802CC540(0);
    unsigned long idx;
    if (tbl != 0) {
        idx = tbl[*(unsigned long*)((char*)heap + 0x388)];
    } else {
        idx = 0;
    }
    void* owner = *(void**)((char*)heap + idx * 0x2c + 0x3c);
    return fn_800401B0(heap, size, align, owner);
}

// Paired-single component-wise min / max of two vectors (hand-written asm in the original).
// C equivalent: d->x = a->x < b->x ? a->x : b->x (min) / a->x >= b->x ? a->x : b->x (max), per component.
// The original inlines these asm helpers and the nested pool/heap allocators: `#pragma always_inline on` does that
// (the argument evaluation order, right to left, gives the target's hoisted address registers).
#pragma push
#pragma always_inline on
inline void OBJ_VecMin(register MTH_tt_Vector3* d, register MTH_tt_Vector3* a, register MTH_tt_Vector3* b) {
    register float axy, bxy, dxy, az, bz, dz;
    asm {
        psq_l axy, 0x0(a), 0, 0
        psq_l bxy, 0x0(b), 0, 0
        psq_l az, 0x8(a), 1, 0
        psq_l bz, 0x8(b), 1, 0
        ps_sub dxy, axy, bxy
        ps_sub dz, az, bz
        ps_sel dxy, dxy, bxy, axy
        ps_sel dz, dz, bz, az
        psq_st dxy, 0x0(d), 0, 0
        psq_st dz, 0x8(d), 1, 0
    }
}
inline void OBJ_VecMax(register MTH_tt_Vector3* d, register MTH_tt_Vector3* a, register MTH_tt_Vector3* b) {
    register float axy, bxy, dxy, az, bz, dz;
    asm {
        psq_l axy, 0x0(a), 0, 0
        psq_l bxy, 0x0(b), 0, 0
        psq_l az, 0x8(a), 1, 0
        psq_l bz, 0x8(b), 1, 0
        ps_sub dxy, axy, bxy
        ps_sub dz, az, bz
        ps_sel dxy, dxy, axy, bxy
        ps_sel dz, dz, az, bz
        psq_st dxy, 0x0(d), 0, 0
        psq_st dz, 0x8(d), 1, 0
    }
}

// TOOdynpool<BV_OOBox> allocation (inlined): a free item of an existing page, else a new page (header 0x10 + alignment
// pad + n items of 0x28, free list 0,1,..,n-1,-1) appended to the page vector (grown by 1.5x + 4, clamped to [4, 2x]).
inline void* OBJ_OOBoxAlloc(BVPool_* pool) {
    unsigned long k;
    for (k = 0; k < pool->count; k++) {
        void* it = ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[k])->po_AllocItem();
        if (it != 0) {
            return it;
        }
    }
    unsigned long align = pool->align;
    unsigned long rem = 0x10 % align;
    unsigned long pad = (rem != 0) ? align - rem : 0;
    unsigned long hdr = pad + 0x10;
    unsigned long size = hdr + pool->n * 0x28;
    char* page = (char*)OBJ_HeapAlloc(lbl_804A807C, size, align);
    if (page != 0) {
        TOOdynpool<BV_OOBox>::PoolHeader* ph = (TOOdynpool<BV_OOBox>::PoolHeader*)page;
        char* items;
        unsigned long cnt = pool->n;
        ph->freeHead = 0;
        ph->n = cnt;
        ph->used = 0;
        items = page + hdr;
        if (items != 0) {
            ph->items = items;
        } else {
            ph->items = page + 0x10;
        }
        unsigned long j;
        char* it = ph->items;
        for (j = 0; j < cnt - 1; j++) {
            *(unsigned long*)it = j + 1;
            it += 0x28;
        }
        *(long*)it = -1;
    }
    long ok;
    if (pool->data == 0 || pool->count == pool->max) {
        unsigned long mx = pool->max;
        unsigned long nc = ((mx * 3) >> 1) + 4;
        if (nc > mx * 2) {
            nc = mx * 2;
        }
        if (nc < 4) {
            nc = 4;
        }
        ok = fn_800179D0(pool, nc);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pool->data[pool->count] = page;
        unsigned long c = pool->count + 1;
        if (c > pool->max) {
            fn_800179D0(pool, c);
        }
        pool->count = c;
    }
    unsigned long last = pool->count - 1;
    return ((TOOdynpool<BV_OOBox>::PoolHeader*)pool->data[last])->po_AllocItem();
}

// ---- 0x80115454: the bounds of this object changed: rebuild/merge the current BV_OOBox.
// NONMATCHING: 93.3% logic verified block by block; the original keeps the heap address in r3 for the owner
// lookup (only `lis` hoisted) and hoists the -1 free-list end instead; pool/index registers swapped
void OBJ::UpdateBVChange(BV_BoundingVolume* bv) {
    OBJ_V* o = (OBJ_V*)this;
    BV_BoundingVolume* nb;
    long changed;
    changed = 0;
    if (!(o->f18 & 0x00400000)) {
        if (*(unsigned short*)(lbl_8054E090 + 0x2c0) == 0) {
            return;
        }
    }
    if (o->f18 & 0x20000000) {
        unsigned long i;
        unsigned long count = o->count;
        for (i = 0; i < count; i++) {
            OBJ_Child* e = *(OBJ_Child**)(o->items + i * o->stride);
            if (e != 0) {
                e->UpdateBVChange(bv);
            }
        }
        return;
    }
    if (o->f90 != 0) {
        Release__17BV_BoundingVolumeFv(o->f90);
        o->f90 = 0;
    }
    unsigned long count = o->count;
    unsigned long i;
    for (i = 0; i < count; i++) {
        OBJ_Child* e = *(OBJ_Child**)(o->items + i * o->stride);
        if (e == 0) {
            continue;
        }
        nb = e->UpdateBVChange(bv);
        if (nb == 0) {
            continue;
        }
        if (o->f90 == 0) {
            nb->refs++;
            o->f90 = nb;
            continue;
        }
        if (((BV_BoundingVolume*)o->f90)->type == 4) {
            continue;
        }
        if (nb->type == 4) {
            if (changed == 0) {
                continue;
            }
            Release__17BV_BoundingVolumeFv(o->f90);
            changed = 0;
            nb->refs++;
            o->f90 = nb;
            continue;
        }
        MTH_tt_Box oldb;
        MTH_tt_Box newb;
        ((BV_BoundingVolume*)o->f90)->GetBox(&oldb);
        nb->GetBox(&newb);
        MTH_tt_Box u;
        // u.lo = min(old.lo, new.lo), u.hi = max(old.hi, new.hi) (paired-single ps_sel); u.center is not set
        OBJ_VecMin(&u.lo, &oldb.lo, &newb.lo);
        OBJ_VecMax(&u.hi, &oldb.hi, &newb.hi);
        if (changed == 0) {
            Release__17BV_BoundingVolumeFv(o->f90);
            // inlined TOOdynpool<BV_OOBox> allocation: a free item of an existing page, else a new page
            // (owner from the heap's per-thread table) appended to the page vector
            void* item = OBJ_OOBoxAlloc(lbl_8054DB48);
            if (item != 0) {
                item = __ct__8BV_OOBoxFRC10MTH_tt_Box(item, &u);
            }
            o->f90 = item;
            changed = 1;
        } else {
            ((BV_BoundingVolume*)o->f90)->SetBox(&u);
        }
    }
}
#pragma pop

// ---- 0x80115878: refresh the display matrix of the children that ask for it (bit 0x08 of their flags).
void OBJ::UpdateDisplayMatrix() {
    OBJ_V* o = (OBJ_V*)this;
    if (!(o->f18 & 0x00400000)) {
        if (*(unsigned short*)(lbl_8054E090 + 0x2c0) == 0) {
            return;
        }
    }
    if (!(o->f14 & 0x2)) {
        return;
    }
    if (!(o->f14 & 0x20)) {
        return;
    }
    unsigned long i;
    unsigned long count = o->count;
    for (i = 0; i < count; i++) {
        OBJ_Child* e = *(OBJ_Child**)(o->items + i * o->stride);
        if (e != 0 && (*(unsigned long*)((char*)e + 4) & 0x8) != 0) {
            e->UpdateDisplayMatrix();
        }
    }
}

// ---- 0x8011592C: recompute the sector list of this object (point or bounds query on the K3D scene) and propagate it.
// NONMATCHING: 98.8% register allocation of the sector search loops
void OBJ::UpdateSecto() {
    unsigned long k;
    OBJ_V* o = (OBJ_V*)this;
    unsigned long off;
    unsigned long cnt = 0;
    unsigned short sec[8];
    MTH_tt_Vector3 pt;
    if (!(o->f18 & 0x00400000) || (o->f84 ? *(void**)o->f84 : 0) != 0) {
        if (*(unsigned short*)(lbl_8054E090 + 0x2c0) == 0) {
            return;
        }
    }
    if (o->mode != 0) {
        void* bv = o->f90;
        if (bv != 0 && !(o->f14 & 0x04000000)) {
            if (*(unsigned long*)bv != 4) {
                if (o->f14 & 0x00800000) {
                    char* desc = fn_8006D108(this, 1, 1);
                    ((BV_BoundingVolume*)o->f90)->GetPoint(&pt, desc);
                    ((K3D_Engine_*)lbl_8054E090)->scene->ComputeSectorListFromPoint(o->mode, pt, 8, sec, cnt);
                } else {
                    char* desc = fn_8006D108(this, 1, 1);
                    ((K3D_Engine_*)lbl_8054E090)->scene->ComputeSectorListFromBV(o->mode, (const MTH_tt_TrMatrix*)desc, (const BV_BoundingVolume*)bv, 8, sec, cnt);
                }
            }
        } else {
            char* desc = fn_8006D108(this, 1, 1);
            ((K3D_Engine_*)lbl_8054E090)->scene->ComputeSectorListFromPoint(o->mode, *(MTH_tt_Vector3*)(desc + 0x80), 8, sec, cnt);
        }
    }
    if (o->secEdit != 0) {
        off = 0;
        for (k = 0; k < o->secEdit; k++) {
            long id = *(short*)((char*)o->f98 + off);
            if (id < 0) {
                long want = -id;
                unsigned long j;
                for (j = 0; j < cnt; j++) {
                    if ((long)sec[j] == want) {
                        unsigned short* dst = &sec[j];
                        fn_802AB9F8(dst, dst + 1, (cnt - j - 1) * 2);
                        cnt--;
                        break;
                    }
                }
            } else {
                if (id > 0 && cnt < 8) {
                    unsigned long j;
                    for (j = 0; j < cnt; j++) {
                        if ((long)sec[j] == id) {
                            break;
                        }
                    }
                    if (j >= cnt) {
                        sec[cnt] = (unsigned short)id;
                        cnt++;
                    }
                }
            }
            off += 2;
        }
    }
    if (cnt == 0) {
        cnt = 1;
        sec[0] = 0;
    }
    if (o->secCount != (unsigned char)cnt || fn_8003BD54(sec, o->sec, cnt * 2) != 0) {
        memcpy(o->sec, sec, cnt * 2);
        memset((char*)o->sec + cnt * 2, 0, (8 - cnt) * 2);
        o->secCount = (unsigned char)cnt;
        o->f1C &= ~0x10000000u;
        unsigned long n = o->count;
        unsigned long i;
        for (i = 0; i < n; i++) {
            OBJ_Child* e = *(OBJ_Child**)(o->items + i * o->stride);
            if (e != 0) {
                e->PropagateSecto(o->sec, o->secCount);
            }
        }
        UpdateRenderState(2);
    }
}

// ---- 0x80115C68: copy (or reuse) the sector list and hand it to the children.
// arr == 0: reuse the object's own list (count = secCount); else copy arr into the object's list.
void OBJ::PropagateSecto(unsigned short* arr, unsigned char n) {
    OBJ_V* o = (OBJ_V*)this;
    if (arr == 0) {
        n = o->secCount;
        arr = o->sec;
    } else {
        memcpy(o->sec, arr, n * 2);
        unsigned long k = n;
        memset((char*)o->sec + k * 2, 0, (8 - k) * 2);
        o->secCount = n;
        o->f1C &= ~0x10000000u;
    }
    unsigned long i;
    unsigned long count = o->count;
    for (i = 0; i < count; i++) {
        OBJ_Child* e = *(OBJ_Child**)(o->items + i * o->stride);
        if (e != 0) {
            e->PropagateSecto(arr, n);
        }
    }
}

// Registration table of the engine handler registry (lbl_804B2904): one entry per handler, id = key.
struct OBJ_Reg { void (*fn)(); unsigned long id; unsigned long z; };
extern "C" void* memset(void* dst, int c, unsigned long n);

extern "C" void fn_80117C78();
extern "C" void fn_80117EDC();
extern "C" void fn_80117F20();
extern "C" void fn_801184D4();
extern "C" void fn_80118274();
extern "C" void fn_80118368();
extern "C" void fn_80118560();
extern "C" void fn_801185E4();
extern "C" void fn_80118668();
extern "C" void fn_801186E4();
extern "C" void fn_80118760();
extern "C" void fn_801187DC();
extern "C" void fn_801188B4();
extern "C" void fn_8011899C();
extern "C" void fn_80118A84();
extern "C" void fn_80118B28();
extern "C" void fn_80118BA8();
extern "C" void fn_80118C08();
extern "C" void fn_80118C94();
extern "C" void fn_80118AD4();
extern "C" void fn_80118CE0();
extern "C" void fn_80118D20();
extern "C" void fn_80118D5C();
extern "C" void fn_80118DF8();
extern "C" void fn_80118ED0();
extern "C" void fn_80118FC0();
extern "C" void fn_8011A764();
extern "C" void fn_8011A79C();
void OBJ_ControlApplySet(unsigned long*);
void OBJ_ControlRenderSet(unsigned long*);
extern "C" void fn_8011B1A0();
extern "C" void fn_8011ADD8();
extern "C" void fn_8011AE30();
extern "C" void fn_8011AF58();
extern "C" void fn_8011AFDC();
extern "C" void fn_8011BA44();
extern "C" void fn_8011B258();
void OBJ_Destroy(unsigned long*);
extern "C" void fn_8011B974();
extern "C" void fn_8011B9BC();
extern "C" void fn_8011BA10();
extern "C" void fn_8011B80C();
extern "C" void fn_8011B720();
extern "C" void fn_8011B774();
extern "C" void fn_80117DA0();
extern "C" void fn_80117E68();
extern "C" void fn_8011A55C();
extern "C" void fn_8011A5C0();
extern "C" void fn_8011A6D8();
extern "C" void fn_8011A720();
void OBJ_RotateLocal(unsigned long*);
void OBJ_RotateGlobal(unsigned long*);
extern "C" void fn_80119E08();
extern "C" void fn_80119FC0();
extern "C" void fn_8011A028();
extern "C" void fn_8011A0CC();
extern "C" void fn_80119AC8();
extern "C" void fn_80119B28();
void OBJ_RotateLocalZ(unsigned long*);
extern "C" void fn_80119BEC();
void OBJ_RotateGlobalY(unsigned long*);
extern "C" void fn_80119CB0();
void OBJ_ScaleSet(unsigned long*);
extern "C" void fn_80119594();
extern "C" void fn_801195DC();
extern "C" void fn_8011BAA4();
extern "C" void fn_80119614();
extern "C" char* fn_801178D0(char*);
extern "C" char* fn_80117940(char*);
extern "C" void fn_80117B2C();
extern "C" void fn_80117B7C();
extern "C" void fn_80119648();
extern "C" void fn_8011A47C();
extern "C" void fn_8011A4E4();
extern "C" void fn_80119380();
extern "C" void fn_8011BB9C();
extern "C" void fn_8011BC84();
extern "C" void fn_8011BBE0();
extern "C" void fn_8011BCC8();
extern "C" void fn_8011BD20();
extern "C" void fn_8011AB78();
extern "C" char* fn_8011777C(char*);
extern "C" void fn_80117CF4();
extern "C" void fn_8011AA6C();
extern "C" void fn_8011B92C();
extern "C" void fn_8011A7E4();
extern "C" void fn_8011A82C();
extern "C" void fn_8011BE08();
extern "C" void fn_8011BEAC();
extern "C" void fn_8011BF30();
extern "C" void fn_8011BFB4();
extern "C" void fn_8011C088();
extern "C" void fn_8011C108();
extern "C" void fn_80117BF4();
extern "C" void fn_801181DC();
extern "C" void fn_8011B514();
extern "C" void fn_8011B55C();
extern "C" void fn_8011B5DC();
extern "C" void fn_8011A678();
extern "C" void fn_8011A628();
extern "C" void fn_8011AEE4();
extern "C" void fn_8011C150();
extern "C" void fn_8011C1BC();
extern "C" void fn_8011C20C();
extern "C" void fn_8011C28C();
extern "C" void fn_80118058();
extern "C" void fn_80118144();
extern "C" void fn_8011A870();
extern "C" void fn_80118C5C();
extern "C" void fn_8011A8B8();
extern "C" void fn_8011ABD0();
extern "C" void fn_8011AC1C();
extern "C" void fn_8011AC78();
extern "C" void fn_8011ACD8();
extern "C" void fn_8011AD80();
extern "C" char* fn_8011783C(char*);
extern "C" char* fn_80117A10(char*);
extern "C" void fn_80117A94();
extern "C" void fn_8011C310();
extern "C" void fn_8011C388();
extern "C" void fn_8011C3BC();
extern "C" void fn_8011B344();
extern "C" void fn_8011B448();
extern "C" void fn_8011A8F0();
extern "C" void fn_8011A97C();
extern "C" void fn_8011AA10();
extern "C" void fn_8011A9C0();

// NONMATCHING: 98.5% 127 handler registrations in address order; register and stack slot use of the entries differ
extern "C" void fn_80115D34(void) {
    OBJ_Reg e;
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80117C78;
    e.id = 0x189CFFFF;
    fn_80025B18(lbl_804B2904, 0x189CFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80117EDC;
    e.id = 0x189DFFFF;
    fn_80025B18(lbl_804B2904, 0x189DFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80117F20;
    e.id = 0x189EFFFF;
    fn_80025B18(lbl_804B2904, 0x189EFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_801184D4;
    e.id = 0x189FFFFF;
    fn_80025B18(lbl_804B2904, 0x189FFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118274;
    e.id = 0x18A0FFFF;
    fn_80025B18(lbl_804B2904, 0x18A0FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118368;
    e.id = 0x18A1FFFF;
    fn_80025B18(lbl_804B2904, 0x18A1FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118560;
    e.id = 0x18A2FFFF;
    fn_80025B18(lbl_804B2904, 0x18A2FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_801185E4;
    e.id = 0x18A3FFFF;
    fn_80025B18(lbl_804B2904, 0x18A3FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118668;
    e.id = 0x18A4FFFF;
    fn_80025B18(lbl_804B2904, 0x18A4FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_801186E4;
    e.id = 0x18A5FFFF;
    fn_80025B18(lbl_804B2904, 0x18A5FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118760;
    e.id = 0x18A6FFFF;
    fn_80025B18(lbl_804B2904, 0x18A6FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_801187DC;
    e.id = 0x18A7FFFF;
    fn_80025B18(lbl_804B2904, 0x18A7FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_801188B4;
    e.id = 0x18A8FFFF;
    fn_80025B18(lbl_804B2904, 0x18A8FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011899C;
    e.id = 0x18A9FFFF;
    fn_80025B18(lbl_804B2904, 0x18A9FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118A84;
    e.id = 0x18AAFFFF;
    fn_80025B18(lbl_804B2904, 0x18AAFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118B28;
    e.id = 0x18ABFFFF;
    fn_80025B18(lbl_804B2904, 0x18ABFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118BA8;
    e.id = 0x18ACFFFF;
    fn_80025B18(lbl_804B2904, 0x18ACFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118C08;
    e.id = 0x18ADFFFF;
    fn_80025B18(lbl_804B2904, 0x18ADFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118C94;
    e.id = 0x18AEFFFF;
    fn_80025B18(lbl_804B2904, 0x18AEFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118AD4;
    e.id = 0x18AFFFFF;
    fn_80025B18(lbl_804B2904, 0x18AFFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118CE0;
    e.id = 0x18B0FFFF;
    fn_80025B18(lbl_804B2904, 0x18B0FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118D20;
    e.id = 0x18B1FFFF;
    fn_80025B18(lbl_804B2904, 0x18B1FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118D5C;
    e.id = 0x18B2FFFF;
    fn_80025B18(lbl_804B2904, 0x18B2FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118DF8;
    e.id = 0x18CEFFFF;
    fn_80025B18(lbl_804B2904, 0x18CEFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118ED0;
    e.id = 0x18CFFFFF;
    fn_80025B18(lbl_804B2904, 0x18CFFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118FC0;
    e.id = 0x18D0FFFF;
    fn_80025B18(lbl_804B2904, 0x18D0FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A764;
    e.id = 0x1900FFFF;
    fn_80025B18(lbl_804B2904, 0x1900FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A79C;
    e.id = 0x1901FFFF;
    fn_80025B18(lbl_804B2904, 0x1901FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())&OBJ_ControlApplySet;
    e.id = 0x1902FFFF;
    fn_80025B18(lbl_804B2904, 0x1902FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())&OBJ_ControlRenderSet;
    e.id = 0x1903FFFF;
    fn_80025B18(lbl_804B2904, 0x1903FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011B1A0;
    e.id = 0x1904FFFF;
    fn_80025B18(lbl_804B2904, 0x1904FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011ADD8;
    e.id = 0x1905FFFF;
    fn_80025B18(lbl_804B2904, 0x1905FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011AE30;
    e.id = 0x1906FFFF;
    fn_80025B18(lbl_804B2904, 0x1906FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011AF58;
    e.id = 0x1907FFFF;
    fn_80025B18(lbl_804B2904, 0x1907FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011AFDC;
    e.id = 0x1908FFFF;
    fn_80025B18(lbl_804B2904, 0x1908FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011BA44;
    e.id = 0x1964FFFF;
    fn_80025B18(lbl_804B2904, 0x1964FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011B258;
    e.id = 0x19C8FFFF;
    fn_80025B18(lbl_804B2904, 0x19C8FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())&OBJ_Destroy;
    e.id = 0x19C9FFFF;
    fn_80025B18(lbl_804B2904, 0x19C9FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011B974;
    e.id = 0x19CAFFFF;
    fn_80025B18(lbl_804B2904, 0x19CAFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011B9BC;
    e.id = 0x19CBFFFF;
    fn_80025B18(lbl_804B2904, 0x19CBFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011BA10;
    e.id = 0x19CCFFFF;
    fn_80025B18(lbl_804B2904, 0x19CCFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011B80C;
    e.id = 0x19CDFFFF;
    fn_80025B18(lbl_804B2904, 0x19CDFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011B720;
    e.id = 0x19CEFFFF;
    fn_80025B18(lbl_804B2904, 0x19CEFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011B774;
    e.id = 0x19CFFFFF;
    fn_80025B18(lbl_804B2904, 0x19CFFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80117DA0;
    e.id = 0x19D0FFFF;
    fn_80025B18(lbl_804B2904, 0x19D0FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80117E68;
    e.id = 0x19D1FFFF;
    fn_80025B18(lbl_804B2904, 0x19D1FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A55C;
    e.id = 0x1B58FFFF;
    fn_80025B18(lbl_804B2904, 0x1B58FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A5C0;
    e.id = 0x1B59FFFF;
    fn_80025B18(lbl_804B2904, 0x1B59FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A6D8;
    e.id = 0x1B5AFFFF;
    fn_80025B18(lbl_804B2904, 0x1B5AFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A720;
    e.id = 0x1B5BFFFF;
    fn_80025B18(lbl_804B2904, 0x1B5BFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())&OBJ_RotateLocal;
    e.id = 0x1BBCFFFF;
    fn_80025B18(lbl_804B2904, 0x1BBCFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())&OBJ_RotateGlobal;
    e.id = 0x1BBDFFFF;
    fn_80025B18(lbl_804B2904, 0x1BBDFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80119E08;
    e.id = 0x1BBEFFFF;
    fn_80025B18(lbl_804B2904, 0x1BBEFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80119FC0;
    e.id = 0x1BBFFFFF;
    fn_80025B18(lbl_804B2904, 0x1BBFFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A028;
    e.id = 0x1BC0FFFF;
    fn_80025B18(lbl_804B2904, 0x1BC0FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A0CC;
    e.id = 0x1BC1FFFF;
    fn_80025B18(lbl_804B2904, 0x1BC1FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80119AC8;
    e.id = 0x1BC2FFFF;
    fn_80025B18(lbl_804B2904, 0x1BC2FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80119B28;
    e.id = 0x1BC3FFFF;
    fn_80025B18(lbl_804B2904, 0x1BC3FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())&OBJ_RotateLocalZ;
    e.id = 0x1BC4FFFF;
    fn_80025B18(lbl_804B2904, 0x1BC4FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80119BEC;
    e.id = 0x1BC5FFFF;
    fn_80025B18(lbl_804B2904, 0x1BC5FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())&OBJ_RotateGlobalY;
    e.id = 0x1BC6FFFF;
    fn_80025B18(lbl_804B2904, 0x1BC6FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80119CB0;
    e.id = 0x1BC7FFFF;
    fn_80025B18(lbl_804B2904, 0x1BC7FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())&OBJ_ScaleSet;
    e.id = 0x1BC8FFFF;
    fn_80025B18(lbl_804B2904, 0x1BC8FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80119594;
    e.id = 0x1BC9FFFF;
    fn_80025B18(lbl_804B2904, 0x1BC9FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_801195DC;
    e.id = 0x1BCAFFFF;
    fn_80025B18(lbl_804B2904, 0x1BCAFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011BAA4;
    e.id = 0x1BCCFFFF;
    fn_80025B18(lbl_804B2904, 0x1BCCFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80119614;
    e.id = 0x1BCDFFFF;
    fn_80025B18(lbl_804B2904, 0x1BCDFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_801178D0;
    e.id = 0x1BCEFFFF;
    fn_80025B18(lbl_804B2904, 0x1BCEFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80117940;
    e.id = 0x1BCFFFFF;
    fn_80025B18(lbl_804B2904, 0x1BCFFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80117B2C;
    e.id = 0x1BD0FFFF;
    fn_80025B18(lbl_804B2904, 0x1BD0FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80117B7C;
    e.id = 0x1BD1FFFF;
    fn_80025B18(lbl_804B2904, 0x1BD1FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80119648;
    e.id = 0x1BD2FFFF;
    fn_80025B18(lbl_804B2904, 0x1BD2FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A47C;
    e.id = 0x1BD3FFFF;
    fn_80025B18(lbl_804B2904, 0x1BD3FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A4E4;
    e.id = 0x1BD4FFFF;
    fn_80025B18(lbl_804B2904, 0x1BD4FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80119380;
    e.id = 0x1BD5FFFF;
    fn_80025B18(lbl_804B2904, 0x1BD5FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011BB9C;
    e.id = 0x1BD6FFFF;
    fn_80025B18(lbl_804B2904, 0x1BD6FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011BC84;
    e.id = 0x1BD7FFFF;
    fn_80025B18(lbl_804B2904, 0x1BD7FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011BBE0;
    e.id = 0x1BD8FFFF;
    fn_80025B18(lbl_804B2904, 0x1BD8FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011BCC8;
    e.id = 0x1BD9FFFF;
    fn_80025B18(lbl_804B2904, 0x1BD9FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011BD20;
    e.id = 0x1BDAFFFF;
    fn_80025B18(lbl_804B2904, 0x1BDAFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011AB78;
    e.id = 0x1BDBFFFF;
    fn_80025B18(lbl_804B2904, 0x1BDBFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011777C;
    e.id = 0x1BDCFFFF;
    fn_80025B18(lbl_804B2904, 0x1BDCFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80117CF4;
    e.id = 0x1BDDFFFF;
    fn_80025B18(lbl_804B2904, 0x1BDDFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011AA6C;
    e.id = 0x1BDEFFFF;
    fn_80025B18(lbl_804B2904, 0x1BDEFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011B92C;
    e.id = 0x1BDFFFFF;
    fn_80025B18(lbl_804B2904, 0x1BDFFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A7E4;
    e.id = 0x1BE0FFFF;
    fn_80025B18(lbl_804B2904, 0x1BE0FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A82C;
    e.id = 0x1BE1FFFF;
    fn_80025B18(lbl_804B2904, 0x1BE1FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011BE08;
    e.id = 0x1BE2FFFF;
    fn_80025B18(lbl_804B2904, 0x1BE2FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011BEAC;
    e.id = 0x1BE3FFFF;
    fn_80025B18(lbl_804B2904, 0x1BE3FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011BF30;
    e.id = 0x1BE4FFFF;
    fn_80025B18(lbl_804B2904, 0x1BE4FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011BFB4;
    e.id = 0x1BE5FFFF;
    fn_80025B18(lbl_804B2904, 0x1BE5FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011C088;
    e.id = 0x1BE6FFFF;
    fn_80025B18(lbl_804B2904, 0x1BE6FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011C108;
    e.id = 0x1BE7FFFF;
    fn_80025B18(lbl_804B2904, 0x1BE7FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80117BF4;
    e.id = 0x1BE8FFFF;
    fn_80025B18(lbl_804B2904, 0x1BE8FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_801181DC;
    e.id = 0x1BE9FFFF;
    fn_80025B18(lbl_804B2904, 0x1BE9FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011B514;
    e.id = 0x1BEAFFFF;
    fn_80025B18(lbl_804B2904, 0x1BEAFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011B55C;
    e.id = 0x1BEBFFFF;
    fn_80025B18(lbl_804B2904, 0x1BEBFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011B5DC;
    e.id = 0x1BECFFFF;
    fn_80025B18(lbl_804B2904, 0x1BECFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A678;
    e.id = 0x1BEDFFFF;
    fn_80025B18(lbl_804B2904, 0x1BEDFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A628;
    e.id = 0x1BEEFFFF;
    fn_80025B18(lbl_804B2904, 0x1BEEFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011AEE4;
    e.id = 0x1BEFFFFF;
    fn_80025B18(lbl_804B2904, 0x1BEFFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011C150;
    e.id = 0x1BF0FFFF;
    fn_80025B18(lbl_804B2904, 0x1BF0FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011C1BC;
    e.id = 0x1BF1FFFF;
    fn_80025B18(lbl_804B2904, 0x1BF1FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011C20C;
    e.id = 0x1BF2FFFF;
    fn_80025B18(lbl_804B2904, 0x1BF2FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011C28C;
    e.id = 0x1BF3FFFF;
    fn_80025B18(lbl_804B2904, 0x1BF3FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118058;
    e.id = 0x1BF4FFFF;
    fn_80025B18(lbl_804B2904, 0x1BF4FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118144;
    e.id = 0x1BF5FFFF;
    fn_80025B18(lbl_804B2904, 0x1BF5FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A870;
    e.id = 0x1BF6FFFF;
    fn_80025B18(lbl_804B2904, 0x1BF6FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80118C5C;
    e.id = 0x1BF7FFFF;
    fn_80025B18(lbl_804B2904, 0x1BF7FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A8B8;
    e.id = 0x1BF8FFFF;
    fn_80025B18(lbl_804B2904, 0x1BF8FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011ABD0;
    e.id = 0x1BF9FFFF;
    fn_80025B18(lbl_804B2904, 0x1BF9FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011AC1C;
    e.id = 0x1BFAFFFF;
    fn_80025B18(lbl_804B2904, 0x1BFAFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011AC78;
    e.id = 0x1BFBFFFF;
    fn_80025B18(lbl_804B2904, 0x1BFBFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011ACD8;
    e.id = 0x1BFCFFFF;
    fn_80025B18(lbl_804B2904, 0x1BFCFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011AD80;
    e.id = 0x1BFDFFFF;
    fn_80025B18(lbl_804B2904, 0x1BFDFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011783C;
    e.id = 0x1BFEFFFF;
    fn_80025B18(lbl_804B2904, 0x1BFEFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80117A10;
    e.id = 0x1BFFFFFF;
    fn_80025B18(lbl_804B2904, 0x1BFFFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_80117A94;
    e.id = 0x1C00FFFF;
    fn_80025B18(lbl_804B2904, 0x1C00FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011C310;
    e.id = 0x1C20FFFF;
    fn_80025B18(lbl_804B2904, 0x1C20FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011C388;
    e.id = 0x1C21FFFF;
    fn_80025B18(lbl_804B2904, 0x1C21FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011C3BC;
    e.id = 0x1C22FFFF;
    fn_80025B18(lbl_804B2904, 0x1C22FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011B344;
    e.id = 0x1C23FFFF;
    fn_80025B18(lbl_804B2904, 0x1C23FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011B448;
    e.id = 0x1C24FFFF;
    fn_80025B18(lbl_804B2904, 0x1C24FFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A8F0;
    e.id = 0x1C2AFFFF;
    fn_80025B18(lbl_804B2904, 0x1C2AFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A97C;
    e.id = 0x1C2BFFFF;
    fn_80025B18(lbl_804B2904, 0x1C2BFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011AA10;
    e.id = 0x1C2CFFFF;
    fn_80025B18(lbl_804B2904, 0x1C2CFFFF, &e);
    memset(&e, 0, 0xC);
    e.fn = (void (*)())fn_8011A9C0;
    e.id = 0x1C2DFFFF;
    fn_80025B18(lbl_804B2904, 0x1C2DFFFF, &e);
}

// ---- 0x80117728: children of obj into out (at most max); the script native pushes the count.
long OBJ_ChildrenGet_C(OBJ* obj, OBJ** out, long max) {
    OBJ_* o = (OBJ_*)obj;
    if (o->children) {
        long n;
        for (n = 0; n < o->children->count && n < max; n++) out[n] = o->children->items[n];
        return n;
    }
    return 0;
}

// ---- 0x8011777C: script native OBJ_ChildrenGet (pops obj, out, max; pushes the count).
extern "C" char* fn_8011777C(char* pc) {
    OBJ* o = (OBJ*)fn_800817F0();
    long max = fn_8007E2C0();
    OBJ** out = (OBJ**)fn_8007E2EC();
    fn_8007E434(OBJ_ChildrenGet_C(o, out, max));
    return pc + 4;
}

extern "C" void fn_801177D0(OBJ* o, MTH_tt_Matrix44* out);
void OBJ_MatrixGetM44_C(OBJ* o, MTH_tt_Matrix44* out);

// ---- 0x8011783C: script native: pops the object, stores its matrix from fn_801177D0, pushes nothing.
extern "C" char* fn_8011783C(char* pc) {
    OBJ* o = (OBJ*)fn_800817F0();
    MTH_tt_Matrix44 tmp;
    fn_801177D0(o, &tmp);
    fn_80080290(&tmp);
    return pc + 4;
}

// ---- 0x8011787C: copy the rotation part (desc + 0x40) of the object into out, translation zeroed.
void OBJ_RotationGetM44_C(OBJ* o, MTH_tt_Matrix44* out) {
    char* d = fn_8006D108(o, 1, 1);
    fn_80036CC0(out, d + 0x40);
    fn_8001594C((MTH_tt_Vector3*)((char*)out + 0x30));
    MTH_Matrix44SetExtra__FP15MTH_tt_Matrix44(out);
}

// ---- 0x801178D0: script native: the object rotation matrix into the stack, then fn_80080290.
extern "C" char* fn_801178D0(char* pc) {
    OBJ* o = (OBJ*)fn_800817F0();
    MTH_tt_Matrix44 tmp;
    char* d = fn_8006D108(o, 1, 1);
    fn_80036CC0(&tmp, d + 0x40);
    fn_8001594C((MTH_tt_Vector3*)((char*)&tmp + 0x30));
    MTH_Matrix44SetExtra__FP15MTH_tt_Matrix44(&tmp);
    fn_80080290(&tmp);
    return pc + 4;
}

// ---- 0x80117934: set the rotation of o from m (both flags 1).
void OBJ_RotationSetM44_C(OBJ* o, MTH_tt_Matrix44* m) {
    fn_8010FF28(o, m, 1, 1);
}

// ---- 0x80117940: script native: pops the matrix and the object, sets the rotation.
extern "C" char* fn_80117940(char* pc) {
    OBJ* o = (OBJ*)fn_800817F0();
    MTH_tt_Matrix44* m = (MTH_tt_Matrix44*)fn_800EB850();
    fn_8010FF28(o, m, 1, 1);
    return pc + 4;
}

// ---- 0x80117A10: script native: the object matrix into the stack, then fn_80080290.
extern "C" char* fn_80117A10(char* pc) {
    OBJ* o = (OBJ*)fn_800817F0();
    MTH_tt_Matrix44 tmp;
    OBJ_MatrixGetM44_C(o, &tmp);
    fn_80080290(&tmp);
    return pc + 4;
}

// Callee of fn_8011783C (the target calls it, so it is defined after its caller; address order otherwise).
// ---- 0x801177D0: matrix of the object (desc + 0x40 is the world matrix, desc + 0x80 its position).
extern "C" void fn_801177D0(OBJ* o, MTH_tt_Matrix44* out) {
    char* d = fn_8006D108(o, 1, 1);
    fn_80036CC0(out, d);
    d = fn_8006D108(o, 1, 1);
    register char* s2 = d;
    register char* dd = (char*)out + 0x30;
    asm {
        psq_l f0, 0x80(s2), 0, 0
        psq_st f0, 0x0(dd), 0, 0
        psq_l f0, 0x88(s2), 1, 0
        psq_st f0, 0x8(dd), 1, 0
    }
}

// Callee of fn_80117A10 (defined after its caller for the same reason).
// ---- 0x8011798C: the object matrix from desc: rows 0-2 keep the 3x3 part, row 3 is the position (w = 1).
void OBJ_MatrixGetM44_C(OBJ* o, MTH_tt_Matrix44* out) {
    char* d = fn_8006D108(o, 1, 1);
    register char* src = d;
    register char* dst = (char*)out;
    asm {
        psq_l f1, 0x0(src), 0, 0
        psq_l f0, 0x8(src), 1, 0
        ps_sub f2, f1, f1
        psq_st f1, 0x0(dst), 0, 0
        ps_merge00 f0, f0, f2
        psq_st f0, 0x8(dst), 0, 0
        psq_l f0, 0x18(src), 1, 0
        psq_l f1, 0x10(src), 0, 0
        ps_merge00 f0, f0, f2
        psq_st f1, 0x10(dst), 0, 0
        psq_st f0, 0x18(dst), 0, 0
        psq_l f0, 0x28(src), 1, 0
        psq_l f1, 0x20(src), 0, 0
        ps_merge00 f0, f0, f2
        psq_st f1, 0x20(dst), 0, 0
        psq_st f0, 0x28(dst), 0, 0
        psq_l f0, 0x80(src), 0, 0
        psq_st f0, 0x30(dst), 0, 0
        psq_l f0, 0x88(src), 1, 0
        psq_st f0, 0x38(dst), 0, 0
    }
}
