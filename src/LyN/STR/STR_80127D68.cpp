// Packet D0224: ZON (zone) bind/unbind/destroy and CON (constraint) instance code, 80127D68..80128C7C.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];
extern unsigned long lbl_8054DD80;
extern unsigned long lbl_8054DD88;

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void fn_80251854(void* sub);
extern "C" void fn_802A5A10(unsigned long h);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void fn_801210A4(void* self);

// ---------------------------------------------------------------- ZON (zone)
class ZON_Zon;

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);

struct ZON_Item {                        // object pointed to by ZON_tt_Area::objs8
    virtual void fv0();
    virtual void fv1();
    virtual void fv2();
    virtual void* fv3(unsigned long a);
};

struct ZON_tt_Area {                     // 0x18 bytes, one entry of an area list
    unsigned long key;                   // 0x00 (compared by pt_GetArea / pt_GetBind; becomes a pointer after Bind)
    char pad04[2];                       // 0x04..0x05
    unsigned short cnt6;                 // 0x06 (count of objs8)
    void** objs8;                        // 0x08 (ZON_Item pointers, cloned by po_Duplicate)
    unsigned long n;                     // 0x0C (count of entries in arr)
    unsigned long* arr;                  // 0x10 (keys, or resolved pointers while bound)
    char pad14[4];                       // 0x14..0x17
};

struct ZON_Rec {                         // 0x14 bytes, one record per layer (2 layers)
    unsigned long nA;                    // 0x00
    ZON_tt_Area* A;                      // 0x04
    unsigned long nB;                    // 0x08
    ZON_tt_Area* B;                      // 0x0C
    unsigned long bound;                 // 0x10 (1 while bound)
};

struct ZON_Sub {                         // object at ZON+0x30 (virtual)
    virtual void fv0();
    virtual void fv1();
    virtual void fv2();
    virtual void fv3();
    virtual void fv4();
    virtual void fv5();
    virtual void fv6();
    virtual void fv7();
    virtual void fv8();
    virtual void fv9();
    virtual void fv10(unsigned long a);
    char pad04[0x7c];                    // 0x04..0x7F
    unsigned long m80;                   // 0x80
};

class ZON_Zon {
public:
    void Destroy();
    static void Delete(ZON_tt_Area* a);
    ZON_Zon(unsigned long a, unsigned long b, OBJ* o, void* p);
    void* operator new(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }
    ZON_tt_Area* pt_GetArea(unsigned long key, unsigned long layer);
    ZON_tt_Area* pt_GetBind(unsigned long key, unsigned long layer);
    void AfterLoading();
    void Bind();
    void Unbind();
    ZON_Zon* po_Duplicate(unsigned long a, OBJ* o, void* p);
    unsigned char* p_LoadFromBuffer(unsigned char* buf);
    static unsigned char* p_LoadFromBuffer(ZON_tt_Area* a, unsigned char* buf);

    ZON_Rec recs[2];                     // 0x00..0x27
    unsigned long f28;                   // 0x28 (ctor argument, copied as b)
    unsigned long f2c;                   // 0x2C (ctor argument, copied as a)
    ZON_Sub* sub30;                      // 0x30 (K3D visual, loaded by reference)
    MTH_tt_Matrix44 m34;                 // 0x34 (copy of m74 after loading)
    MTH_tt_Matrix44 m74;                 // 0x74 (loaded, orthonormalized)
    MTH_tt_Vector3 vb4;                  // 0xB4..0xBF
    char padC0[4];                       // 0xC0..0xC3 (the object is 0xC4 bytes: the allocation size of `new ZON_Zon`)
};

// (matches: no record pointer local, the CSE'd &recs[i] and the two loop counters declared at function scope)
void ZON_Zon::Destroy() {
    unsigned long i, k;
    for (i = 0; i < 2; i++) {
        for (k = 0; k < recs[i].nA; k++) {
            Delete(&recs[i].A[k]);
        }
        if (recs[i].A != 0) {
            fn_800403C4(lbl_804A807C, recs[i].A);
        }
        recs[i].A = 0;
        for (k = 0; k < recs[i].nB; k++) {
            Delete(&recs[i].B[k]);
        }
        if (recs[i].B != 0) {
            fn_800403C4(lbl_804A807C, recs[i].B);
        }
        recs[i].B = 0;
    }
    if (sub30 != 0) {
        sub30->fv7();
    }
    sub30 = 0;
    fn_800403C4(lbl_804A807C, this);
}

ZON_tt_Area* ZON_Zon::pt_GetArea(unsigned long key, unsigned long layer) {
    ZON_Rec* r = &recs[layer];
    for (unsigned long k = 0; k < r->nA; k++) {
        if (r->A[k].key == key) {
            return &recs[layer].A[k];
        }
    }
    return 0;
}

ZON_tt_Area* ZON_Zon::pt_GetBind(unsigned long key, unsigned long layer) {
    ZON_Rec* r = &recs[layer];
    for (unsigned long k = 0; k < r->nB; k++) {
        if (r->B[k].key == key) {
            return &recs[layer].B[k];
        }
    }
    return 0;
}

void ZON_Zon::AfterLoading() {
    Bind();
    if (sub30 != 0) {
        sub30->fv10(lbl_8054DD80);
        if (sub30->m80 == 0) {
            fn_80251854(sub30);
        }
    }
}

extern "C" void fn_80127F68(void* self) {
}

// A real `new ZON_Zon(...)` (class operator new + the ctor `__ct__7ZON_ZonFUlUlP3OBJPv`, defined elsewhere) gives the target's
// register order for dst and the two record addresses; the hand-written alloc-then-ctor form stayed at 98.5%.
ZON_Zon* ZON_Zon::po_Duplicate(unsigned long a, OBJ* o, void* p) {
    ZON_Zon* dst;
    unsigned long k;
    unsigned long j;
    unsigned long i;
    dst = new ZON_Zon(f2c, f28, o, p);
    dst->sub30 = sub30;
    LOA_AddRefToAddress__FPvl(sub30, 1);
    Unbind();
    for (i = 0; i < 2; i++) {
        dst->recs[i].nB = recs[i].nB;
        if (recs[i].nB != 0) {
            dst->recs[i].B = (ZON_tt_Area*)fn_8001CBD8(lbl_804A807C, recs[i].nB * 0x18);
            memcpy(dst->recs[i].B, recs[i].B, recs[i].nB * 0x18);
            for (k = 0; k < recs[i].nB; k++) {
                dst->recs[i].B[k].arr = 0;
                dst->recs[i].B[k].n = 0;
                if (recs[i].B[k].cnt6 != 0) {
                    dst->recs[i].B[k].objs8 = (void**)fn_8001CBD8(lbl_804A807C, recs[i].B[k].cnt6 * 4);
                    for (j = 0; j < recs[i].B[k].cnt6; j++) {
                        dst->recs[i].B[k].objs8[j] = ((ZON_Item*)recs[i].B[k].objs8[j])->fv3(a);
                    }
                }
            }
        }
        dst->recs[i].nA = recs[i].nA;
        if (recs[i].nA != 0) {
            dst->recs[i].A = (ZON_tt_Area*)fn_8001CBD8(lbl_804A807C, recs[i].nA * 0x18);
            memcpy(dst->recs[i].A, recs[i].A, recs[i].nA * 0x18);
        }
    }
    Bind();
    dst->Bind();
    return dst;
}

// Matches only with a separate set of counters per list (A then B): the two loops get different saved registers
void ZON_Zon::Bind() {
    unsigned long ja;
    unsigned long kb;
    unsigned long ka;
    unsigned long jb;
    unsigned long layer;
    unsigned long cnta;
    unsigned long mb;
    unsigned long ma;
    unsigned long cntb;
    for (layer = 0; layer < 2; layer++) {
        if (recs[layer].bound != 0) {
            continue;
        }
        for (ka = 0; ka < recs[layer].nA; ka++) {
            cnta = (recs[layer].B != 0) ? recs[layer].A[ka].n : 0;
            ma = 0;
            for (ja = 0; ja < cnta; ja++) {
                recs[layer].A[ka].arr[ma] = (unsigned long)pt_GetBind(recs[layer].A[ka].arr[ja], layer);
                if (recs[layer].A[ka].arr[ma] != 0) {
                    ma++;
                }
            }
            recs[layer].A[ka].n = ma;
        }
        for (kb = 0; kb < recs[layer].nB; kb++) {
            cntb = (recs[layer].A != 0) ? recs[layer].B[kb].n : 0;
            mb = 0;
            for (jb = 0; jb < cntb; jb++) {
                recs[layer].B[kb].arr[mb] = (unsigned long)pt_GetArea(recs[layer].B[kb].arr[jb], layer);
                if (recs[layer].B[kb].arr[mb] != 0) {
                    mb++;
                }
            }
            recs[layer].B[kb].n = mb;
        }
        recs[layer].bound = 1;
    }
}

void ZON_Zon::Unbind() {
    for (unsigned long i = 0; i < 2; i++) {
        ZON_Rec* r = &recs[i];
        if (r->bound == 0) {
            continue;
        }
        for (unsigned long k = 0; k < r->nA; k++) {
            for (unsigned long j = 0; j < r->A[k].n; j++) {
                r->A[k].arr[j] = *(unsigned long*)r->A[k].arr[j];
            }
        }
        for (unsigned long k = 0; k < r->nB; k++) {
            for (unsigned long j = 0; j < r->B[k].n; j++) {
                if (r->B[k].arr[j] != 0) {
                    r->B[k].arr[j] = *(unsigned long*)r->B[k].arr[j];
                } else {
                    r->B[k].arr[j] = (unsigned long)-1;
                }
            }
        }
        r->bound = 0;
    }
}

// fn_80128430 (ZON_Zon::pt_GetMatrix, 0x80128430) is defined after fn_8012878C below: fn_801286E0 calls it
// out of line, so it lived in another translation unit than its caller.
extern "C" void* fn_80128430(void* self);

struct LOA_tt_Ref;
class K3D_visual {
public:
    static void p_Callback_LoadVisual(LOA_tt_Ref* ref);
};
extern "C" unsigned long fn_8002CCDC(void** cur, unsigned char mode, const char* name, const char* type);
extern "C" void fn_8002D2B8(MTH_tt_Matrix44* dst, void** cur, unsigned char mode, const char* name);
extern "C" void fn_8002DB78(MTH_tt_Vector3* dst, void** cur, long count, unsigned char mode, const char* name);
extern "C" void fn_800312A4(unsigned long id, void** slot, void (*cb)(LOA_tt_Ref*), OBJ* o, long b);
extern "C" void* memset(void* d, int c, unsigned long n);
void MTH_Matrix44Orthonormalize(MTH_tt_Matrix44* m);

// Reads the zone from a load buffer: per layer (2 layers when the version word is non-zero, else 1) the bind
// list then the area list, then the visual reference, the matrix (+0x74, copied to +0x34) and the vector at +0xB4.
// Returns the advanced buffer, or 0 on failure. Engine bug kept: a failure while reading the AREA list frees the
// bind list (rec+0xC) again instead of the area list.
unsigned char* ZON_Zon::p_LoadFromBuffer(unsigned char* buf) {
    unsigned long layers = (fn_8002CCDC((void**)&buf, 2, 0, 0) >= 1) ? 2 : 1;
    for (unsigned long i = 0; i < layers; i++) {
        recs[i].nB = fn_8002CCDC((void**)&buf, 2, 0, 0);
        if (recs[i].nB != 0) {
            recs[i].B = (ZON_tt_Area*)fn_8001CBD8(lbl_804A807C, recs[i].nB * 0x18);
            for (unsigned long k = 0; k < recs[i].nB; k++) {
                if (buf == 0) break;
                buf = p_LoadFromBuffer(&recs[i].B[k], buf);
            }
        }
        if (buf == 0) {
            fn_800403C4(lbl_804A807C, recs[i].B);
            recs[i].B = 0;
            return 0;
        }
        recs[i].nA = fn_8002CCDC((void**)&buf, 2, 0, 0);
        if (recs[i].nA != 0) {
            recs[i].A = (ZON_tt_Area*)fn_8001CBD8(lbl_804A807C, recs[i].nA * 0x18);
            for (unsigned long k = 0; k < recs[i].nA; k++) {
                if (buf == 0) break;
                buf = p_LoadFromBuffer(&recs[i].A[k], buf);
            }
        }
        if (buf == 0) {
            fn_800403C4(lbl_804A807C, recs[i].B);
            recs[i].B = 0;
            return 0;
        }
    }
    unsigned long id = fn_8002CCDC((void**)&buf, 2, 0, 0);
    if (id != 0) {
        fn_800312A4(id, (void**)&sub30, K3D_visual::p_Callback_LoadVisual, 0, 0);
    }
    memset(&m34, 0, 0x90);
    m34.m[0][0] = m34.m[1][1] = m34.m[2][2] = m34.m[3][3] = m74.m[0][0] = m74.m[1][1] = m74.m[2][2] = m74.m[3][3] = 1.0f;
    fn_8002D2B8(&m74, (void**)&buf, 2, 0);
    fn_8002DB78(&vb4, (void**)&buf, 1, 2, 0);
    MTH_Matrix44Orthonormalize(&m74);
    {
        register MTH_tt_Matrix44* d = &m34;
        register MTH_tt_Matrix44* s = &m74;
        register float k, h, g, f, e, c, b, a;
        asm {
            psq_l a, 0x00(s), 0, 0
            psq_l b, 0x08(s), 0, 0
            psq_l c, 0x10(s), 0, 0
            psq_l e, 0x18(s), 0, 0
            psq_l f, 0x20(s), 0, 0
            psq_l g, 0x28(s), 0, 0
            psq_l h, 0x30(s), 0, 0
            psq_l k, 0x38(s), 0, 0
            psq_st a, 0x00(d), 0, 0
            psq_st b, 0x08(d), 0, 0
            psq_st c, 0x10(d), 0, 0
            psq_st e, 0x18(d), 0, 0
            psq_st f, 0x20(d), 0, 0
            psq_st g, 0x28(d), 0, 0
            psq_st h, 0x30(d), 0, 0
            psq_st k, 0x38(d), 0, 0
        }
    }
    return buf;
}

// ---------------------------------------------------------------- SNF (sound zone) ray / hit queries
struct MTH_tt_TrMatrix;
struct INT_tt_RayCast {                  // ray-cast query/result (only the fields used here)
    char pad00[0x30];
    unsigned long u30;                   // 0x30 (out)
    unsigned long u34;                   // 0x34 (out)
    unsigned long u38;                   // 0x38 (cleared before the cast)
    unsigned long u3c;                   // 0x3C (cleared before the cast)
    char pad40[0x4c - 0x40];
    unsigned long u4c;                   // 0x4C (out)
    unsigned long u50;                   // 0x50 (out)
};
struct ZON_ASlot_SNDFxBind {
    char p0[0x54];
    MTH_tt_Vector3 pos54;                // 0x54 (reference point)
};
struct ViD_tt_RayCast {
    MTH_tt_Vector3 hit;                  // 0x00
    char pad0c[0x30 - 0x0c];
    unsigned long a30;                   // 0x30
    unsigned long a34;                   // 0x34
    char pad38[0x64 - 0x38];
};
class K3D_geometric {
public:
    unsigned long b_RayCast(MTH_tt_TrMatrix* m, MTH_tt_Vector3* a, MTH_tt_Vector3* b, INT_tt_RayCast* rc,
                            unsigned long* p30, unsigned long* p34, unsigned long* p4c, unsigned long* p50,
                            unsigned long (*f1)(unsigned long), unsigned long (*f2)(unsigned long), unsigned long n,
                            float f);
    unsigned short GMatID(unsigned long layer, unsigned long a, unsigned long b);
};
struct SNF_Zone_ {                       // the ZON_Zon seen from SNF (+0x24)
    ZON_Rec recs[2];                     // 0x00
    char pad28[8];
    K3D_geometric* geo;                  // 0x30
};
struct SNF_Hit_ {                        // 12-byte result record, one per layer
    void* owner;                         // 0x00 (the SNF, 0 = no hit)
    float dist;                          // 0x04
    unsigned short kind;                 // 0x08 (0 none, 1 geometry material, 2 bind zone)
    unsigned short id;                   // 0x0A (0xFFFF none)
};
struct SNF_Slot_ {                       // 0x90 bytes per layer
    char p0[0x58];
    unsigned long* idx;                  // 0x58
    char p5c[0x90 - 0x5c];
};
class SNF {
public:
    void LocalToGlobal(MTH_tt_Vector3* out, MTH_tt_Vector3* in);
    long b_GeometryHitTest(MTH_tt_Vector3* p, ViD_tt_RayCast* ray);
    long b_PointInBind(ZON_ASlot_SNDFxBind* bind);

    SNF_Slot_ slots[2];                  // 0x00 (zone pointer overlaps slot 0 at +0x24)
    char p120[0x168 - 0x120];
    MTH_tt_Vector3 pos168;               // 0x168
    char p174[0x1b8 - 0x174];
    unsigned long cur1b8;                // 0x1B8
    unsigned long b1bc[2];               // 0x1BC
};
#define SNF_ZONE(self) (*(SNF_Zone_**)((char*)(self) + 0x24))

// Casts a ray against the zone geometry, in the zone matrix space; fills rc (+0x30/+0x34/+0x4C/+0x50 outputs).
extern "C" unsigned long fn_801286E0(SNF* self, MTH_tt_Vector3* a, MTH_tt_Vector3* b, INT_tt_RayCast* rc) {
    float f;                             // never set: the original passes whatever is in f1 (engine bug)
    SNF_Zone_* z = SNF_ZONE(self);
    if (z == 0) {
        return 0;
    }
    if (z->geo == 0) {
        return 0;
    }
    MTH_tt_TrMatrix* m = (MTH_tt_TrMatrix*)fn_80128430(z);
    rc->u3c = rc->u38 = 0;
    return SNF_ZONE(self)->geo->b_RayCast(m, a, b, rc, &rc->u30, &rc->u34, &rc->u4c, &rc->u50, 0, 0, 0, f);
}

// Per layer: the first bind zone containing the listener position (closer than the geometry hit, if any) gives
// kind 2 and the zone id; otherwise a geometry hit gives kind 1 and its material id. Returns 1 if anything hit.
extern "C" long fn_8012878C(SNF* self, SNF_Hit_* out) {
    SNF_Hit_* h;
    MTH_tt_Vector3 v;
    ViD_tt_RayCast ray;
    long result = 0;
    long hit = self->b_GeometryHitTest(&self->pos168, &ray);
    for (unsigned long k = 0; k < 2; k++) {
        self->cur1b8 = k;
        self->b1bc[k] = 0;
        h = &out[k];
        h->owner = 0;
        h->id = 0xFFFF;
        h->kind = 0;
        h->dist = 0.0f;
        for (unsigned long i = 0; i < SNF_ZONE(self)->recs[k].nB; i++) {
            unsigned long e = self->slots[k].idx[i];
            ZON_ASlot_SNDFxBind* bind = (ZON_ASlot_SNDFxBind*)SNF_ZONE(self)->recs[k].B[e].objs8[0];
            if (self->b_PointInBind(bind)) {
                self->LocalToGlobal(&v, &bind->pos54);
                if (hit != 0 && ray.hit.z >= v.z) break;
                h->owner = self;
                result = 1;
                h->id = (unsigned short)SNF_ZONE(self)->recs[k].B[e].key;
                h->kind = 2;
                h->dist = v.z;
                break;
            }
        }
        if (hit != 0 && h->kind == 0) {
            h->owner = self;
            h->id = SNF_ZONE(self)->geo->GMatID(k, ray.a30, ray.a34);
            h->kind = 1;
            result = 1;
            h->dist = ray.hit.z;
        }
    }
    return result;
}

// ---- 0x80128430 (moved here, see above)
extern "C" void* fn_80128430(void* self) {
    return (char*)self + 0x34;
}

// ---------------------------------------------------------------- CON (constraint)
struct CON_Sub {                         // object at CON+0x24 (virtual)
    virtual void fv0();
    virtual void fv1();
    virtual void fv2();
    char pad04[0x14];                    // 0x04..0x17
    void* m18;                           // 0x18
    void* m1c;                           // 0x1C
    char pad20[0x6c];                    // 0x20..0x8B
    unsigned long m8c;                   // 0x8C
};

// Base MDF (modifier) constructor is still unnamed (fn_80120F20): an empty base whose inline constructor calls
// it, so it runs before CON's vtable store (same as EFF in CAM_800AC808.cpp).
struct MDF_Base { MDF_Base() { fn_80120F20(this); } };

class CON : public MDF_Base {
public:
    CON();
    virtual ~CON();
    static CON* spo_GetNewCONInstance(OBJ* o, long which, MDF* m);
    CON* po_GetNewInstance(OBJ* a, MDF* b);
    void Destroy(unsigned long a, unsigned long b);
    CON* po_Duplicate(OBJ* o, unsigned long flags, MDF* m);
    void ChangeControlApply(unsigned long a, unsigned long b);
    void ChangeReference(OBJ* o, OBJ* n);
    void* operator new(unsigned long, void* p) { return p; }
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    unsigned long flags4;                // 0x04
    char pad08[2];                       // 0x08..0x09
    unsigned short u0a;                  // 0x0A (0x1A after the constructor)
    char pad0c[0xc];                     // 0x0C..0x17
    OBJ* obj18;                          // 0x18 (owner, set by spo_GetNewCONInstance)
    char pad1c[4];                       // 0x1C..0x1F
    unsigned long f20;                   // 0x20
    CON_Sub* sub24;                      // 0x24
};

CON::CON() {
    u0a = 0x1a;
    sub24 = 0;
    flags4 |= 0x40000000;
}

CON::~CON() {
}

CON* CON::spo_GetNewCONInstance(OBJ* o, long which, MDF* m) {
    CON* c;
    if (m != 0) {
        c = (CON*)m;
    } else {
        // engine heap allocation with the owner of the current thread's table
        unsigned long* t = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx;
        if (t != 0) {
            idx = t[*(unsigned long*)(heap + 0x388)];
        } else {
            idx = 0;
        }
        c = new (fn_800400DC(heap, 0x28, *(void**)(heap + idx * 0x2c + 0x3c))) CON;
    }
    c->obj18 = o;
    c->sub24 = 0;
    return c;
}

CON* CON::po_GetNewInstance(OBJ* a, MDF* b) {
    return spo_GetNewCONInstance(a, 0, b);
}

void CON::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) {
        return;
    }
    if (lbl_8054DD88 == 1) {
        return;
    }
    fn_80120F5C(this, a, b);
    if (a != 0) {
        delete this;
    }
}

extern "C" void fn_80128B0C(void* self) {
}

// NONMATCHING: 84.5% logic verified; the target moves dst to r31 right after the call and stores through it,
// ours stores through r3 first (register allocation only). This exact source matches byte for byte under
// `#pragma optimization_level 1` (99.3% at level 2), so the -O3/-O4 optimizer is what folds dst into r3 here;
// no source form tried at -O4 (casts, inline helpers, MDF::Duplicate as a member call, reference/address-taken
// dst, bitfield flag, statement orders, multiple assignments) blocks it.
CON* CON::po_Duplicate(OBJ* o, unsigned long flags, MDF* m) {
    CON* dst = spo_GetNewCONInstance(o, 1, m);
    dst->flags4 |= 0x40000000;
    dst->f20 = f20;
    fn_8012107C(this, o, dst, flags);
    return dst;
}

// The body is empty in this build: only the tests remain (the work was compiled out). The two early-out tests must be
// ONE condition (two separate `if (...) return;` give `bnelr` for the second instead of `beq skip; blr`).
void CON::ChangeControlApply(unsigned long a, unsigned long b) {
    if ((b != 0 && (*(unsigned long*)((char*)obj18 + 0x14) & 0x400) == 0) ||
        (b == 0 && (*(unsigned long*)((char*)obj18 + 0x18) & 0x10000) != 0)) {
        return;
    }
    if ((flags4 & 0x40000000) == 0) {
        return;
    }
}

void CON::ChangeReference(OBJ* o, OBJ* n) {
    CON_Sub* s = sub24;
    if (s != 0 && s->m18 == (void*)o) {
        s->m18 = (void*)n;
    }
    s = sub24;
    if (s == 0) {
        return;
    }
    if (s->m1c == (void*)o) {
        s->m1c = (void*)n;
    }
}

extern "C" void fn_80128C08(CON* self) {
    CON_Sub* s = self->sub24;
    if (s != 0) {
        if (s->m8c != 0) {
            fn_802A5A10(s->m8c);
            self->sub24->m8c = 0;
        }
        self->sub24->fv2();
    }
    fn_801210A4(self);
}

extern "C" void fn_80128C74(void* self) {
}

extern "C" void fn_80128C78(void* self) {
}
