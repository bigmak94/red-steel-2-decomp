// ZDE (volume / collision zone object) engine 0x8010C9D4-0x8010DC40 (packet D0475).
// Layout (raw offsets, from the asm):
//   +0x00 vptr (slot 0 = deleting destructor, called with 1 by p_Callback_LoadZDE)
//   +0x18 OBJ* owner, +0x20 SnP_Reference* (0 = not registered), +0x24 u8 SnP cell index,
//   +0x25 u8 shape mode (0 = sphere, 1 = box, 2 = box in a rotation-reset matrix, >= 3 = none),
//   +0x26 u8 flags (bit 0 inverts the matrix flag passed to MTH_ComputeAABox*), +0x27 u8,
//   +0x28 / +0x2C u32 copies, +0x30 u32 group id (matched against NET +0x48).
//   +0x34 box center (sphere center in sphere mode), +0x40 box lo (sphere radius in sphere mode), +0x4C box hi.
// Script-VM handle globals as in ACT_8008DB5C.cpp (lbl_8054DDF0 + 0x2380C / 0x23810 / 0x23804).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_tt_Matrix44, MTH_M_VecCopy

#define ZPTR(p, o)   ((char*)(p) + (o))
#define ZPTRAT(p, o) (*(char**)((char*)(p) + (o)))
#define ZU8(p, o)    (*(unsigned char*)((char*)(p) + (o)))
#define ZU16(p, o)   (*(unsigned short*)((char*)(p) + (o)))
#define ZU32(p, o)   (*(unsigned long*)((char*)(p) + (o)))
#define ZF32(p, o)   (*(float*)((char*)(p) + (o)))

struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };   // 0x24
struct MTH_tt_Sphere;
struct MTH_tt_TrMatrix { char m[0x90]; };
struct LOA_tt_Ref;
struct MDF;

// Engine objects used here (only the members this packet calls).
struct OBJ { char* pt_GetMatrixOld(); };
struct NET { void AddPathNode(OBJ*, MTH_tt_Box*); };
struct ViD { long b_OBJCanApply(OBJ*, unsigned char*); };
struct SnP_Reference {
    void SetAABBox(MTH_tt_Box*);
    void SetPosOffset(const MTH_tt_Vector3*);
    void SetOldPosOffset(const MTH_tt_Vector3*);
};
struct SnP {
    SnP_Reference* po_GetFreeReference();
    void DestroyRef(SnP_Reference*, unsigned long);
    void RefIsDirty(SnP_Reference*, unsigned long);
};
struct SnP_Manager {
    static SnP_Manager* po_GetManager();
    SnP* po_GetSnP(unsigned long) const;
};

// Script-VM message object: slot 6 (+0x20) is called with the popped value.
struct ZDE_Msg_ {
    virtual void vf0(); virtual void vf1(); virtual void vf2();
    virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void vf6(long);
};

struct ZDE {
    virtual void vfDelete(long);            // slot 0: deleting destructor
    long b_GetOOBox(MTH_tt_Box*);
    long b_GetAABox(MTH_tt_Box*, unsigned long);
    long u32_TestSpecific1(unsigned long, unsigned long, unsigned long);
    long RegisterToSnPIfApplyable();
    void ComputingPass();
    static ZDE* p_Callback_LoadZDE(LOA_tt_Ref*);
    static ZDE* spo_GetNewZDEInstance(OBJ*, unsigned long, MDF*);
};

struct ZDE_CbRec_ { void (*fn)(); long key; long pad; };

extern char* lbl_8054DD80;                  // loader
extern char* lbl_8054DD84;                  // ViD singleton (universe)
extern char* lbl_8054DDF0;                  // script-VM globals
extern char lbl_804B2904[0x28];             // callback registration table
extern float lbl_8054F0DC;                  // 0.5f
extern float lbl_8054F060;                  // 0.0f

extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" void fn_801109FC(void* ent, long a, long b);
extern "C" void* fn_8003101C(void* loader, void* ref, void* out, long a, long b, long c);
extern "C" void* fn_801216E8(void* zde, void* buf, unsigned long ref4);
extern "C" void fn_801217E8(void* zde, unsigned long ref4);
extern "C" long fn_800312A4(void* a, void* b, void* cb, unsigned long ul, unsigned long z);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);
extern "C" unsigned char fn_8002C964(void*, long, long);
extern "C" void fn_8002DD9C(void*, void*, unsigned char, const char*);
extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
extern "C" long fn_8007E2C0();              // pop long
extern "C" void fn_8007E434(long v);        // push long
extern "C" void fn_80025B18(void* table, long key, void* rec);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void* memset(void*, int, unsigned long);

void MTH_SetDefaultBox(MTH_tt_Box* b);
void MTH_ComputeAABoxSphere(MTH_tt_Sphere*, MTH_tt_Box*, MTH_tt_TrMatrix*, unsigned long);
void MTH_ComputeAABoxBox(const MTH_tt_Box*, MTH_tt_Box*, const MTH_tt_TrMatrix*, unsigned long);
void MTH_TrMatrixResetRotation(MTH_tt_TrMatrix*);
void MTH_Vec3Add(MTH_tt_Vector3*, const MTH_tt_Vector3*, const MTH_tt_Vector3*);
void MTH_Matrix44Vec3TransformEqual(MTH_tt_Vector3*, const MTH_tt_Matrix44*);
unsigned char* MTH_pu8_LoadSphereFromBuffer(MTH_tt_Sphere*, unsigned char*);
unsigned char* MTH_pu8_LoadBoxFromBuffer(MTH_tt_Box*, unsigned char*);

// Callbacks registered in fn_8010D468 (defined later in other packets).
// NONMATCHING: 87.5% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8010DA78(char* pc);
// NONMATCHING: 87.5% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8010DB5C(char* pc);
extern "C" void fn_8010DC40(void);
extern "C" void fn_8010DD64(void);
extern "C" void fn_8010DE5C(void);
extern "C" void fn_8010DF34(void);
extern "C" void fn_8010E074(void);
extern "C" void fn_8010E16C(void);
extern "C" void fn_8010E274(void);
extern "C" void fn_8010E36C(void);
extern "C" void fn_8010E43C(void);
extern "C" void fn_8010E52C(void);
extern "C" void fn_8010E604(void);
extern "C" void fn_8010E708(void);
extern "C" void fn_8010E7F8(void);
extern "C" void fn_8010E8D4(void);
extern "C" void fn_8010E9B4(void);
extern "C" void fn_8010EB58(void);
extern "C" void fn_8010EC6C(void);
extern "C" void fn_8010EDBC(void);
extern "C" void fn_8010EEC8(void);
extern "C" void fn_8010EFF0(void);
extern "C" void fn_8010F108(void);
extern "C" void fn_8010F22C(void);
extern "C" void fn_8010F3A0(void);
extern "C" void fn_8010F508(void);
extern "C" void fn_8010F5E0(void);
extern "C" void fn_8010F6C4(void);
extern "C" void fn_8010F7D0(void);

// Forward declaration: fn_8010CC58 is called from fn_8010CCB4 (out of line), so it is defined after it.
extern "C" void fn_8010CC58(ZDE* self, MTH_tt_Vector3* out);

// ---- 0x8010C9D4: recomputes the world box (and the SnP reference) of the zone from its owner matrix
extern "C" void fn_8010C9D4(ZDE* self) {
    char* s = (char*)self;
    MTH_tt_Box box;
    MTH_tt_TrMatrix tm;
    long mode = ZU8(s, 0x25);
    switch (mode) {
    case 0: {
        unsigned long flag = (ZU8(s, 0x26) & 1) ? 0 : 1;
        char* m = fn_8006D108(ZPTRAT(s, 0x18), 1, 1);
        MTH_ComputeAABoxSphere((MTH_tt_Sphere*)ZPTR(s, 0x34), &box, (MTH_tt_TrMatrix*)m, flag);
        break;
    }
    case 1: {
        unsigned long flag = (ZU8(s, 0x26) & 1) ? 0 : 1;
        char* m = fn_8006D108(ZPTRAT(s, 0x18), 1, 1);
        MTH_ComputeAABoxBox((const MTH_tt_Box*)ZPTR(s, 0x34), &box, (const MTH_tt_TrMatrix*)m, flag);
        break;
    }
    case 2: {
        char* m = fn_8006D108(ZPTRAT(s, 0x18), 1, 1);
        if ((char*)&tm != m) memcpy(&tm, m, 0x90);
        MTH_TrMatrixResetRotation(&tm);
        MTH_ComputeAABoxBox((const MTH_tt_Box*)ZPTR(s, 0x34), &box, &tm, (ZU8(s, 0x26) & 1) ? 0 : 1);
        break;
    }
    }
    if (ZPTRAT(s, 0x20) != 0) {
        ((SnP_Reference*)ZPTRAT(s, 0x20))->SetAABBox(&box);
        SnP_Manager* mgr = SnP_Manager::po_GetManager();
        SnP* snp = mgr->po_GetSnP(ZU8(s, 0x24));
        snp->RefIsDirty((SnP_Reference*)ZPTRAT(s, 0x20), 1);
    }
}

// ---- 0x8010CB0C: ZDE::b_GetOOBox(MTH_tt_Box*): default box, always succeeds
long ZDE::b_GetOOBox(MTH_tt_Box* out) {
    MTH_SetDefaultBox(out);
    return 1;
}

// ---- 0x8010CB34: ZDE::b_GetAABox(MTH_tt_Box*, unsigned long): box from the SnP reference, moved by the owner position
inline const MTH_tt_Vector3* ZDE_OwnerPos80(char* m) { return (const MTH_tt_Vector3*)(m + 0x80); }
// NONMATCHING: 93.6% owner-matrix argument: target adds 0x80 straight to the call result, we copy it to a temporary first
long ZDE::b_GetAABox(MTH_tt_Box* out, unsigned long flag) {
    if (flag != 0) return 0;
    if (ZPTRAT((char*)this, 0x20) == 0) return 0;
    fn_8010C9D4(this);
    MTH_M_VecCopy(&out->lo, (const MTH_tt_Vector3*)(ZPTRAT((char*)this, 0x20) + 0x14));
    MTH_Vec3Add(&out->lo, &out->lo, ZDE_OwnerPos80(fn_8006D108(ZPTRAT((char*)this, 0x18), 1, 1)));
    MTH_M_VecCopy(&out->hi, (const MTH_tt_Vector3*)(ZPTRAT((char*)this, 0x20) + 0x20));
    MTH_Vec3Add(&out->hi, &out->hi, ZDE_OwnerPos80(fn_8006D108(ZPTRAT((char*)this, 0x18), 1, 1)));
    return 1;
}

// ---- 0x8010CBFC: copies a vector into the box/sphere center (+0x34), any shape mode 0..2
extern "C" void fn_8010CBFC(ZDE* self, const MTH_tt_Vector3* v) {
    char* s = (char*)self;
    switch (ZU8(s, 0x25)) {
    case 0:
        MTH_M_VecCopy((MTH_tt_Vector3*)ZPTR(s, 0x34), v);
        break;
    case 1:
        MTH_M_VecCopy((MTH_tt_Vector3*)ZPTR(s, 0x34), v);
        break;
    case 2:
        MTH_M_VecCopy((MTH_tt_Vector3*)ZPTR(s, 0x34), v);
        break;
    }
}

// ---- 0x8010CCB4: center in world space: the stored center, transformed by the owner matrix
// (the matrix is applied at +0x40 when the flag bit 0 is set and at +0 otherwise)
// NONMATCHING: 93% register allocation around the matrix/vector calls
extern "C" void fn_8010CCB4(ZDE* self, MTH_tt_Vector3* v) {
    char* s = (char*)self;
    fn_8010CC58(self, v);
    if (ZU8(s, 0x26) & 1) {
        char* m = fn_8006D108(ZPTRAT(s, 0x18), 1, 1);
        MTH_Matrix44Vec3TransformEqual(v, (const MTH_tt_Matrix44*)(m + 0x40));
        m = fn_8006D108(ZPTRAT(s, 0x18), 1, 1);
        MTH_Vec3Add(v, v, (const MTH_tt_Vector3*)(m + 0x80));
    } else {
        char* m = fn_8006D108(ZPTRAT(s, 0x18), 1, 1);
        MTH_Matrix44Vec3TransformEqual(v, (const MTH_tt_Matrix44*)m);
        MTH_Vec3Add(v, v, (const MTH_tt_Vector3*)(m + 0x80));
    }
}

// ---- 0x8010CD68: box mode sets lo/hi from center +- 0.5 * v; sphere mode sets the radius from v.x
// NONMATCHING: 78.8% half-size constant reloaded per use in the target scheduling
extern "C" void fn_8010CD68(ZDE* self, const MTH_tt_Vector3* v) {
    char* s = (char*)self;
    unsigned long mode = ZU8(s, 0x25);
    if (mode - 1 > 1) {
        if (mode == 0) ZF32(s, 0x40) = v->x;
    } else {
        float cx = ZF32(s, 0x34), cy = ZF32(s, 0x38), cz = ZF32(s, 0x3c);
        ZF32(s, 0x40) = cx - lbl_8054F0DC * v->x;
        ZF32(s, 0x44) = cy - lbl_8054F0DC * v->y;
        ZF32(s, 0x48) = cz - lbl_8054F0DC * v->z;
        ZF32(s, 0x4c) = cx + lbl_8054F0DC * v->x;
        ZF32(s, 0x50) = cy + lbl_8054F0DC * v->y;
        ZF32(s, 0x54) = cz + lbl_8054F0DC * v->z;
    }
}

// ---- 0x8010CDE8: float: largest box extent (box modes), the radius (sphere), or 0
extern "C" float fn_8010CDE8(ZDE* self) {
    char* s = (char*)self;
    unsigned long mode = ZU8(s, 0x25);
    float r = lbl_8054F060;
    if (mode - 1 > 1) {
        if (mode == 0) r = ZF32(s, 0x40);
        return r;
    }
    float dx = ZF32(s, 0x4c) - ZF32(s, 0x40);
    float dy = ZF32(s, 0x50) - ZF32(s, 0x44);
    float dz = ZF32(s, 0x54) - ZF32(s, 0x48);
    double t1 = __fsel(dx - dy, dx, dy);
    float m1 = (float)t1;
    r = (float)__fsel(m1 - dz, m1, dz);
    return r;
}

// ---- 0x8010CE4C: empty
extern "C" void fn_8010CE4C(void) {
}

// ---- 0x8010CE50: box modes store lo/hi; sphere mode stores the radius (a.x)
// NONMATCHING: 99.4% register choice for the sphere radius load
extern "C" void fn_8010CE50(ZDE* self, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    char* s = (char*)self;
    unsigned long mode = ZU8(s, 0x25);
    if (mode - 1 > 1) {
        if (mode == 0) ZF32(s, 0x40) = a->x;
    } else {
        MTH_M_VecCopy((MTH_tt_Vector3*)ZPTR(s, 0x40), a);
        MTH_M_VecCopy((MTH_tt_Vector3*)ZPTR(s, 0x4c), b);
    }
}

// ---- 0x8010CE98: out = lo (box modes), or (radius, 0, 0) for the sphere
// NONMATCHING: 98.7% constant load order in the sphere-radius fill
extern "C" void fn_8010CE98(ZDE* self, MTH_tt_Vector3* out) {
    char* s = (char*)self;
    unsigned long mode = ZU8(s, 0x25);
    if (mode - 1 > 1) {
        if (mode == 0) {
            float r = ZF32(s, 0x40);
            float z = lbl_8054F060;
            out->x = r;
            out->z = z;
            out->y = z;
        }
    } else {
        MTH_M_VecCopy(out, (const MTH_tt_Vector3*)ZPTR(s, 0x40));
    }
}

// ---- 0x8010CEDC: out = hi (box modes), or (radius, 0, 0) for the sphere
// NONMATCHING: 98.7% constant load order in the sphere-radius fill
extern "C" void fn_8010CEDC(ZDE* self, MTH_tt_Vector3* out) {
    char* s = (char*)self;
    unsigned long mode = ZU8(s, 0x25);
    if (mode - 1 > 1) {
        if (mode == 0) {
            float r = ZF32(s, 0x40);
            float z = lbl_8054F060;
            out->x = r;
            out->z = z;
            out->y = z;
        }
    } else {
        MTH_M_VecCopy(out, (const MTH_tt_Vector3*)ZPTR(s, 0x4c));
    }
}

// ---- 0x8010CF20: ZDE::u32_TestSpecific1(a, b, c): (flags & a) != 0 && (flags & b) == 0 (c unused)
long ZDE::u32_TestSpecific1(unsigned long a, unsigned long b, unsigned long c) {
    unsigned long flags = ZU32(this, 0x28);
    long r = 0;
    if ((flags & a) != 0) {
        if ((flags & b) == 0) r = 1;
    }
    return r;
}

// ---- 0x8010CF48: constant 0x10
extern "C" unsigned long fn_8010CF48(void) {
    return 0x10;
}

// ---- 0x8010CF50: ZDE::RegisterToSnPIfApplyable(): registers the zone in the SnP when the owner is applicable
// NONMATCHING: 93.9% owner pointer in r29 (target r30); b_OBJCanApply gets an unset r5 in the target, passed as an uninitialized argument here
long ZDE::RegisterToSnPIfApplyable() {
    char* s = (char*)this;
    char* obj;
    long result = 0;
    unsigned char* unset;   // the target passes whatever r5 holds (never set in this function)
    long applies = ((ViD*)lbl_8054DD84)->b_OBJCanApply((OBJ*)ZPTRAT(s, 0x18), unset);
    if (applies && ZPTRAT(s, 0x20) == 0 && ZU8(s, 0x24) != 0) {
        SnP* snp = SnP_Manager::po_GetManager()->po_GetSnP(ZU8(s, 0x24));
        ZPTRAT(s, 0x20) = (char*)snp->po_GetFreeReference();
        obj = ZPTRAT(s, 0x18);
        if (ZU32(obj, 0x18) & 0x08000000) fn_801109FC(obj, 1, 1);
        ((SnP_Reference*)ZPTRAT(s, 0x20))->SetPosOffset((const MTH_tt_Vector3*)(*(char**)obj + 0x80));
        ((SnP_Reference*)ZPTRAT(s, 0x20))->SetOldPosOffset((const MTH_tt_Vector3*)(((OBJ*)ZPTRAT(s, 0x18))->pt_GetMatrixOld() + 0x80));
        char* ref = ZPTRAT(s, 0x20);
        *(char**)ref = ZPTRAT(s, 0x18);
        *((char**)ref + 1) = s;
        result = 1;
    }
    if (!applies) {
        SnP_Reference* ref = (SnP_Reference*)ZPTRAT(s, 0x20);
        if (ref != 0) {
            SnP* snp = SnP_Manager::po_GetManager()->po_GetSnP(ZU8(s, 0x24));
            snp->DestroyRef(ref, 0);
            ZPTRAT(s, 0x20) = 0;
        }
    }
    return result;
}

// ---- 0x8010D058: mirrors the box (modes 1, 2) or the sphere center (mode 0) by the axis bits of a ^ b
// NONMATCHING: 95.5% register allocation of the axis-swap temporaries
extern "C" long fn_8010D058(ZDE* self, unsigned long a, unsigned long b) {
    char* s = (char*)self;
    unsigned long mode = ZU8(s, 0x25);
    if (mode - 1 > 1) {
        if (mode == 0) {
            if ((a ^ (b & 0x10000000)) != 0) ZF32(s, 0x34) = -ZF32(s, 0x34);
            if ((a ^ (b & 0x20000000)) != 0) ZF32(s, 0x38) = -ZF32(s, 0x38);
            if ((a ^ (b & 0x40000000)) != 0) ZF32(s, 0x3c) = -ZF32(s, 0x3c);
        }
        return 1;
    }
    unsigned long t = a ^ b;
    if (t & 0x10000000) {
        float hi = ZF32(s, 0x4c), lo = ZF32(s, 0x40);
        ZF32(s, 0x40) = -hi;
        ZF32(s, 0x4c) = -lo;
    }
    if (t & 0x20000000) {
        float hi = ZF32(s, 0x50), lo = ZF32(s, 0x44);
        ZF32(s, 0x44) = -hi;
        ZF32(s, 0x50) = -lo;
    }
    if (t & 0x40000000) {
        float hi = ZF32(s, 0x54), lo = ZF32(s, 0x48);
        ZF32(s, 0x48) = -hi;
        ZF32(s, 0x54) = -lo;
    }
    return 1;
}

// ---- 0x8010D140: tail call of RegisterToSnPIfApplyable
extern "C" long fn_8010D140(ZDE* self) {
    return self->RegisterToSnPIfApplyable();
}

// ---- 0x8010D144: static load callback: reads one zone record and creates the ZDE (0 on failure)
// NONMATCHING: 96.6% extra saved register for the cell-byte address (target 2 saved, we 3)
ZDE* ZDE::p_Callback_LoadZDE(LOA_tt_Ref* ref) {
    char* r = (char*)ref;
    char* buf;
    unsigned long tmp;
    buf = (char*)fn_8003101C(lbl_8054DD80, r, &tmp, 0, 0, -1);
    if (buf == 0) return 0;
    ZDE* z = spo_GetNewZDEInstance((OBJ*)ZPTRAT(r, 0x8), 1, 0);
    buf = (char*)fn_801216E8(z, buf, ZU32(r, 0x4));
    if (buf == 0) {
        if (z != 0) z->vfDelete(1);
        return 0;
    }
    if (ZU16(z, 0x8) >= 1) {
        unsigned long bits = fn_8002CCDC(&buf, 2, 0, 0);
        if ((unsigned char)bits != 0) {
            unsigned long i = 0;
            while ((bits & (1UL << i)) == 0) i++;
            ZU8(z, 0x24) = (unsigned char)i;
        } else {
            ZU8(z, 0x24) = 0;
        }
        if (!(ZU8(z, 0x24) < *(unsigned long*)SnP_Manager::po_GetManager())) ZU8(z, 0x24) = 1;
    }
    ZU8(z, 0x25) = fn_8002C964(&buf, 2, 0);
    if (ZU16(z, 0x8) == 1) {
        if (ZU8(z, 0x25) == 3) ZU8(z, 0x25) = 2;
        if (ZU8(z, 0x25) == 2) ZU8(z, 0x25) = 1;
    }
    ZU8(z, 0x26) = fn_8002C964(&buf, 2, 0);
    if (ZU16(z, 0x8) > 3) {
        ZU8(z, 0x27) = fn_8002C964(&buf, 2, 0);
    } else {
        ZU8(z, 0x27) = 0;
    }
    unsigned long v28 = fn_8002CCDC(&buf, 2, 0, 0);
    ZU32(z, 0x28) = v28;
    ZU32(z, 0x2c) = v28;
    if (ZU16(z, 0x8) > 2) fn_8002DD9C(0, &buf, 1, 0);
    unsigned long mode = ZU8(z, 0x25);
    if (mode - 1 > 1) {
        if (mode == 0) buf = (char*)MTH_pu8_LoadSphereFromBuffer((MTH_tt_Sphere*)ZPTR((char*)z, 0x34), (unsigned char*)buf);
    } else {
        buf = (char*)MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)ZPTR((char*)z, 0x34), (unsigned char*)buf);
    }
    ZU32(z, 0x30) = fn_8002CCDC(&buf, 2, 0, 0);
    fn_801217E8(z, ZU32(r, 0x4));
    return z;
}

// ---- 0x8010D394: ZDE::Load(OBJ*, unsigned long, void**): registers the loader callback, returns 1
// The target forwards a fourth register argument (r6) as well; the symbol is the 3-parameter mangled name, so it is
// defined as a C function with that exact symbol and the fourth argument read from r6.
extern "C" long Load__3ZDEFP3OBJUlPPv(OBJ* obj, unsigned long ul, void** pp, void* r6) {
    fn_800312A4((void*)pp, r6, (void*)ZDE::p_Callback_LoadZDE, ul, 0);
    return 1;
}

// ---- 0x8010D3D4: ZDE::ComputingPass(): feeds this zone's path nodes to every NET whose group matches
void ZDE::ComputingPass() {
    char* s = (char*)this;
    if (ZU32(s, 0x30) == 0) return;
    for (unsigned long i = 0; i < ZU32(ZPTRAT(lbl_8054DD84, 0xc), 0x24); i++) {
        char* list2 = ZPTRAT(lbl_8054DD84, 0xc);
        char* elem = *(char**)(ZPTRAT(list2, 0x18) + i * ZU32(list2, 0x1c));
        if (elem != 0 && ZU16(elem, 0xa) == 5 && ZU32(elem, 0x48) == ZU32(s, 0x30)) {
            ((NET*)elem)->AddPathNode((OBJ*)ZPTRAT(s, 0x18), (MTH_tt_Box*)ZPTR(s, 0x34));
        }
    }
}

// ---- 0x8010D468: registers the 30 script-VM callbacks in the table, keyed by the u16 at +0xA plus a group shift
extern "C" void fn_8010D468(ZDE* self) {
#define ZDE_REG(K, FN) { ZDE_CbRec_ rec; memset(&rec, 0, 0xC); rec.fn = (void (*)())(FN); \
    rec.key = (long)ZU16(self, 0xa) + (K); fn_80025B18(lbl_804B2904, rec.key, &rec); }
    ZDE_REG(0x10000, fn_8010DD64);
    ZDE_REG(0x20000, fn_8010DE5C);
    ZDE_REG(0x30000, fn_8010DF34);
    ZDE_REG(0x40000, fn_8010E074);
    ZDE_REG(0x50000, fn_8010E16C);
    ZDE_REG(0x60000, fn_8010E274);
    ZDE_REG(0x70000, fn_8010E36C);
    ZDE_REG(0x80000, fn_8010E604);
    ZDE_REG(0x90000, fn_8010E43C);
    ZDE_REG(0xA0000, fn_8010E52C);
    ZDE_REG(0xB0000, fn_8010E708);
    ZDE_REG(0xC0000, fn_8010E7F8);
    ZDE_REG(0xD0000, fn_8010E8D4);
    ZDE_REG(0xE0000, fn_8010F3A0);
    ZDE_REG(0xF0000, fn_8010F508);
    ZDE_REG(0x320000, fn_8010E9B4);
    ZDE_REG(0x330000, fn_8010EB58);
    ZDE_REG(0x340000, fn_8010EC6C);
    ZDE_REG(0x350000, fn_8010EDBC);
    ZDE_REG(0x360000, fn_8010EFF0);
    ZDE_REG(0x370000, fn_8010F108);
    ZDE_REG(0x380000, fn_8010F22C);
    ZDE_REG(0x390000, fn_8010EEC8);
    ZDE_REG(0x3A0000, fn_8010F5E0);
    ZDE_REG(0x3B0000, fn_8010F6C4);
    ZDE_REG(0x3C0000, fn_8010F7D0);
    ZDE_REG(0x3D0000, fn_8010DC40);
    ZDE_REG(0x3E0000, fn_8010DB5C);
    ZDE_REG(0x3F0000, fn_8010DA78);
#undef ZDE_REG
}

// Script-VM native: takes the current handle (see ACT_8008DB5C.cpp), pops a value and calls its slot 6.
#define ZDE_TAKE_CUR(dst) { \
    char* s_ = (char*)lbl_8054DDF0 + 0x20000; \
    unsigned long v = *(unsigned long*)(s_ + 0x380c); \
    if (v & 1) { \
        if (v & 0x10000) { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1)); \
        } else { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1)); \
        } \
    } \
    dst = *(char**)((char*)lbl_8054DDF0 + 0x2380c); \
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); \
}


// ---- 0x8010DA78: native, pops a value and calls the current message's slot 6 with it
// NONMATCHING: 87.5% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8010DA78(char* pc) {
    long v = fn_8007E2C0();
    char* cur;
    ZDE_TAKE_CUR(cur);
    ((ZDE_Msg_*)cur)->vf6(v);
    return pc + 4;
}

// ---- 0x8010DB5C: same body as fn_8010DA78 (identical code in the target)
// NONMATCHING: 87.5% register allocation and schedule of the inlined handle-take sequence
extern "C" char* fn_8010DB5C(char* pc) {
    long v = fn_8007E2C0();
    char* cur;
    ZDE_TAKE_CUR(cur);
    ((ZDE_Msg_*)cur)->vf6(v);
    return pc + 4;
}

// Defined after its caller fn_8010CCB4: the target calls it out of line (see docs/MAIN_DOL_GUIDE.md pitfalls).
// ---- 0x8010CC58: copies the center (+0x34) into out, any shape mode 0..2
extern "C" void fn_8010CC58(ZDE* self, MTH_tt_Vector3* out) {
    char* s = (char*)self;
    switch (ZU8(s, 0x25)) {
    case 0:
        MTH_M_VecCopy(out, (const MTH_tt_Vector3*)ZPTR(s, 0x34));
        break;
    case 1:
        MTH_M_VecCopy(out, (const MTH_tt_Vector3*)ZPTR(s, 0x34));
        break;
    case 2:
        MTH_M_VecCopy(out, (const MTH_tt_Vector3*)ZPTR(s, 0x34));
        break;
    }
}
