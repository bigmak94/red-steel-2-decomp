// Engine: GZ (gravity-zone object of the CAM module) and the K3D GZone table it feeds, 0x800B4938-0x800B557C.
// GZ object (0x98 bytes, heap lbl_804A807C): +0x00 vtbl, +0x08 count (ushort), +0x0A (0x24 at construction),
//   +0x18 owner OBJ*, +0x20 kind (0..3, selects the zone shape), +0x24/+0x28 radii, +0x2C long (-1 at construction),
//   +0x30 bank (K3D zone bank, clamped to 0x1F), +0x34/+0x40/+0x4C/+0x58 four vectors, +0x64 flags (bit0 = animated),
//   +0x68, +0x6C float (current value), +0x70..+0x7C random ranges, +0x80 time left, +0x84 rate, +0x88 target,
//   +0x8C position vector.
// K3D zone table (K3D object at lbl_8054E178): bank stride 0xC80, zone stride 0x64, zone counts per bank at +0x19D54.
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix;
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixVec3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
struct LOA_tt_Ref { char p0[4]; void* f4; OBJ* f8; };

struct K3D_Zone {                 // 0x64 bytes
    long type;                    // +0x00 (0..3)
    float rad0;                   // +0x04
    float rad1;                   // +0x08
    long f2C;                     // +0x0C
    MTH_tt_Vector3 dir;           // +0x10
    MTH_tt_Vector3 pos;           // +0x1C
    MTH_tt_Vector3 vec1, vec2, vec3, vec4;   // +0x28 .. +0x57
    unsigned long flags[3];       // +0x58
};
struct K3D_Bank { K3D_Zone zones[0x20]; };   // 0xC80

class K3D {
public:
    char pad0[0xD54];
    K3D_Bank banks[0x20];         // +0xD54
    unsigned long counts[0x20];   // +0x19D54 zones in use per bank
    // Fourth zone vector (no symbol of its own: inlined into GZ::Apply). Written with the zone address spelled out
    // twice and the parameters held in registers across the call, like the original.
    inline __attribute__((always_inline)) void GZone_SetVec4(unsigned long b, unsigned long z, MTH_tt_TrMatrix* m, MTH_tt_Vector3* v) {
        MTH_TrMatrixVec3Transform(&banks[b].zones[z].vec4, m, v);
        MTH_Vec3AddEqual(&banks[b].zones[z].vec4, (const MTH_tt_Vector3*)((char*)m + 0x80));
    }
    void GZone_SetRadius(unsigned long bank, unsigned long zone, float r);
    void GZone_DirNormalize(unsigned long bank, unsigned long zone, MTH_tt_Vector3* v);
    void GZone_SetVec1(unsigned long bank, unsigned long zone, MTH_tt_TrMatrix* m, MTH_tt_Vector3* v);
    void GZone_SetVec2(unsigned long bank, unsigned long zone, MTH_tt_TrMatrix* m, MTH_tt_Vector3* v);
    void GZone_SetVec3(unsigned long bank, unsigned long zone, MTH_tt_TrMatrix* m, MTH_tt_Vector3* v);
};

class GZ {
public:
    void* vtbl;                       // +0x00
    char p04[4];
    unsigned short h08;               // +0x08
    short h0A;                        // +0x0A
    char p0C[0x0C];
    OBJ* owner;                       // +0x18
    char p1C[4];
    unsigned long kind;               // +0x20
    float rad0;                       // +0x24
    float rad1;                       // +0x28
    long f2C;                         // +0x2C
    unsigned long bank;               // +0x30
    MTH_tt_Vector3 v34, v40, v4C, v58; // +0x34 .. +0x63
    unsigned long flags;              // +0x64
    unsigned long f68;                // +0x68
    float f6C;                        // +0x6C
    float f70, f74, f78, f7C;         // +0x70 .. +0x7C
    float f80, f84, f88;              // +0x80 .. +0x88
    MTH_tt_Vector3 pos;               // +0x8C

    GZ* po_Duplicate(OBJ* owner, unsigned long a, MDF* mdf);
    void Destroy(unsigned long a, unsigned long b);
    static GZ* spo_GetNewGZInstance(OBJ* owner, MDF* mdf);
    GZ* po_GetNewInstance(OBJ* owner, MDF* mdf);
    void ApplyForces();
    void Reinit();
    void Apply();
    static GZ* p_Callback_LoadGZ(LOA_tt_Ref* ref);
};

extern char lbl_8044AFF8[];                // GZ vtable
extern char lbl_804A807C[0x480];           // heap manager
extern void* lbl_8054DD80;                 // resource loader
extern K3D* lbl_8054E178;                  // K3D state object
extern float lbl_8054DBB8;                 // frame step (time delta)

extern "C" void fn_80120F20(void* self);                                  // base constructor
extern "C" void fn_80120F5C(void* self, unsigned long a);                              // base destroy
extern "C" void fn_8012107C(void* self, void* owner, void* node, unsigned long a);
extern "C" void fn_801217E8(void* node, void* cur);
extern "C" long fn_801216E8(void* node, long h, void* cur);
extern "C" unsigned long fn_8002CCDC(long* h, long n, long f, long g);
extern "C" float fn_8002CE54(long* h, long n, long f);
extern "C" void fn_8002CE84(MTH_tt_Vector3* v, long* h, long n, long f);
extern "C" long fn_8003101C(void* loader, void* src, long* out, long x, long y, long z);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* fn_8006D108(OBJ* o, long a, long b);                    // object matrix
extern "C" void fn_8001594C(void* v);                                     // zero a vector
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z); // set a vector
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" float f32_RandInter__Fff(float lo, float hi);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixVec3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);

// Virtual slot 0 (vtable word at +8) of a GZ, called with a long argument (dummy class: a cast function
// pointer would load the vptr into another register).
struct GZ_VT {
    virtual void Dispose(long arg);                    // vtable +0x08
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual GZ* New(OBJ* owner, MDF* mdf);             // vtable +0x6C (po_GetNewInstance)
};
static inline void GZ_VCall0(GZ* self, long arg) {
    ((GZ_VT*)self)->Dispose(arg);
}

// ---- GZ construction, lookup, destruction ----

extern "C" GZ* __ct__2GZFv(GZ* self) {
    fn_80120F20(self);
    self->vtbl = lbl_8044AFF8;
    self->h0A = 0x24;
    self->kind = 0;
    self->rad0 = 1.0f;
    self->rad1 = 2.0f;
    self->f2C = -1;
    memset(&self->flags, 0, 0xC);
    self->bank = 0;
    self->f70 = -0.1f;
    self->f74 = 0.1f;
    self->f78 = 0.5f;
    self->f7C = 1.0f;
    self->f80 = 0.0f;
    self->f84 = 1.0f;
    self->f88 = 0.0f;
    fn_8001594C(&self->pos);
    return self;
}

GZ* GZ::spo_GetNewGZInstance(OBJ* owner, MDF* mdf) {
    GZ* p;
    if (mdf != 0) {
        p = (GZ*)mdf;
    } else {
        unsigned long* tab = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx = tab ? tab[*(unsigned long*)(heap + 0x388)] : 0;
        void* user = *(void**)(heap + idx * 0x2c + 0x3c);
        p = (GZ*)fn_800400DC(heap, 0x98, user);
        if (p) p = __ct__2GZFv(p);
    }
    p->owner = owner;
    return p;
}

GZ* GZ::po_GetNewInstance(OBJ* owner, MDF* mdf) {
    return spo_GetNewGZInstance(owner, mdf);
}

void GZ::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        fn_80120F5C(this, a);
        if (a != 0 && this != 0) {
            GZ_VCall0(this, 1);
        }
    }
}

extern "C" void* __dt__2GZFv(GZ* self, short del) {
    if (self != 0 && (long)del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

GZ* GZ::po_Duplicate(OBJ* owner, unsigned long a, MDF* mdf) {
    GZ* node = ((GZ_VT*)this)->New(owner, mdf);
    fn_8012107C(this, owner, node, a);
    node->kind = kind;
    node->rad0 = rad0;
    node->rad1 = rad1;
    node->f2C = f2C;
    node->bank = bank;
    memcpy(&node->v34, &v34, 0x30);
    memcpy(&node->flags, &flags, 0xC);
    node->f70 = f70;
    node->f74 = f74;
    node->f78 = f78;
    node->f7C = f7C;
    node->f84 = f84;
    node->f88 = f88;
    {
        register float t;
        register MTH_tt_Vector3* _d = &node->pos;
        register const MTH_tt_Vector3* _s = &pos;
        asm { psq_l t, 0(_s), 0, 0; psq_st t, 0(_d), 0, 0; psq_l t, 8(_s), 1, 0; psq_st t, 8(_d), 1, 0 }
    }
    return node;
}

// ---- per-frame update ----

void GZ::ApplyForces() {
    if (flags & 1) {
        f80 = f80 - lbl_8054DBB8;
        if (f80 <= 0.0f) {
            f88 = f32_RandInter__Fff(f70, f74);
            f80 = f32_RandInter__Fff(f78, f7C);
        }
        float cur = f6C;
        float tgt = f88;
        float d = f84 * lbl_8054DBB8;
        float r = __fsel(d - 1.0f, tgt, (1.0f - d) * cur + tgt * d);
        f6C = __fsel(d, r, cur);
    }
}

void GZ::Reinit() {
    f80 = 0.0f;
    float r = f32_RandInter__Fff(f70, f74);
    f88 = r;
    f6C = r;
}

// The three vectors v18/v24/v30 are the first elements of a four-vector array (stack layout of the original).
// NONMATCHING: 99.5% callee-saved register numbering of vpos and the case-2 CSE temporaries (r26-r29); logic verified
void GZ::Apply() {
    MTH_tt_Vector3 v8;
    MTH_tt_Vector3 va[4];
    char mat[0x90];
    K3D* k = lbl_8054E178;
    unsigned long zone;
    if (bank >= 0x20) zone = 0;
    else zone = k->counts[bank];
    if (zone >= 0x20) return;
    if (bank >= 0x20) bank = 0x1f;
    ApplyForces();
    MTH_TrMatrixVec3Transform(&v8, (MTH_tt_TrMatrix*)fn_8006D108(owner, 1, 1), &pos);
    const MTH_tt_Vector3* tr = (const MTH_tt_Vector3*)((char*)fn_8006D108(owner, 1, 1) + 0x80);
    MTH_Vec3AddEqual(&v8, tr);
    void* m2 = fn_8006D108(owner, 1, 1);
    if ((void*)mat != m2) memcpy(mat, m2, 0x90);
    MTH_tt_Vector3* vpos = (MTH_tt_Vector3*)(mat + 0x80);
    {
        register const MTH_tt_Vector3* s = &v8;
        register MTH_tt_Vector3* d = vpos;
        register float b, a;
        asm {
            psq_l a, 0(s), 0, 0
            psq_l b, 8(s), 1, 0
            psq_st a, 0(d), 0, 0
            psq_st b, 8(d), 1, 0
        }
    }

    switch (kind) {
    case 0:
        lbl_8054E178->banks[bank].zones[zone].type = 0;
        lbl_8054E178->GZone_SetRadius(bank, zone, rad0);
        lbl_8054E178->GZone_DirNormalize(bank, zone, (MTH_tt_Vector3*)((char*)fn_8006D108(owner, 1, 1) + 0x60));
        break;
    case 1:
        lbl_8054E178->banks[bank].zones[zone].type = 1;
        lbl_8054E178->GZone_SetRadius(bank, zone, rad0);
        lbl_8054E178->banks[bank].zones[zone].rad1 = rad1;
        lbl_8054E178->GZone_DirNormalize(bank, zone, (MTH_tt_Vector3*)((char*)fn_8006D108(owner, 1, 1) + 0x60));
        break;
    case 2:
        lbl_8054E178->banks[bank].zones[zone].type = 2;
        lbl_8054E178->GZone_SetVec1(bank, zone, (MTH_tt_TrMatrix*)mat, &v34);
        lbl_8054E178->GZone_SetVec2(bank, zone, (MTH_tt_TrMatrix*)mat, &v40);
        lbl_8054E178->GZone_SetVec3(bank, zone, (MTH_tt_TrMatrix*)mat, &v4C);
        lbl_8054E178->GZone_SetVec4(bank, zone, (MTH_tt_TrMatrix*)mat, &v58);
        break;
    case 3:
        lbl_8054E178->banks[bank].zones[zone].type = 3;
        fn_80017540(&va[0], v34.x, 0.0f, 0.0f);
        fn_80017540(&va[1], 0.0f, v34.y, 0.0f);
        fn_80017540(&va[2], 0.0f, 0.0f, v34.z);
        lbl_8054E178->GZone_SetVec1(bank, zone, (MTH_tt_TrMatrix*)mat, &va[0]);
        lbl_8054E178->GZone_SetVec2(bank, zone, (MTH_tt_TrMatrix*)mat, &va[1]);
        lbl_8054E178->GZone_SetVec3(bank, zone, (MTH_tt_TrMatrix*)mat, &va[2]);
        break;
    }

    lbl_8054E178->banks[bank].zones[zone].f2C = f2C;
    {
        register float t;
        register MTH_tt_Vector3* _d = &lbl_8054E178->banks[bank].zones[zone].pos;
        register const MTH_tt_Vector3* _s = &v8;
        asm { psq_l t, 0(_s), 0, 0; psq_st t, 0(_d), 0, 0; psq_l t, 8(_s), 1, 0; psq_st t, 8(_d), 1, 0 }
    }
    if (&flags != 0) memcpy(lbl_8054E178->banks[bank].zones[zone].flags, &flags, 0xC);
    else memset(lbl_8054E178->banks[bank].zones[zone].flags, 0, 0xC);
    lbl_8054E178->counts[bank] += 1;
}

// Transform by a TrMatrix: out = m * v (paired-single, verbatim: the W=1 loads supply the 1.0 terms).
void MTH_TrMatrixVec3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v) {
    register MTH_tt_Vector3* _o = out;
    register const float* _m = (const float*)m;
    register const MTH_tt_Vector3* _v = v;
    asm {
        psq_l f5, 0(_v), 0, 0
        psq_l f1, 0(_m), 0, 0
        psq_l f4, 8(_v), 1, 0
        ps_muls0 f3, f1, f5
        psq_l f1, 0x10(_m), 0, 0
        psq_l f0, 0x18(_m), 1, 0
        ps_madds1 f2, f1, f5, f3
        psq_l f1, 0x20(_m), 0, 0
        ps_madds0 f3, f1, f4, f2
        psq_l f2, 0x8(_m), 1, 0
        ps_merge00 f1, f2, f0
        psq_l f0, 0x28(_m), 1, 0
        psq_st f3, 0(_o), 0, 0
        ps_mul f2, f5, f1
        ps_mul f1, f4, f0
        ps_sum0 f0, f2, f0, f2
        ps_add f0, f1, f0
        psq_st f0, 8(_o), 1, 0
    }
}

// ---- K3D zone table: one zone's fields at zone = K3D + bank*0xC80 + zone*0x64 ----

void K3D::GZone_SetRadius(unsigned long bank, unsigned long zone, float r) {
    char* p = (char*)this + bank * 0xc80;
    p += zone * 0x64;
    *(float*)(p + 0xd58) = r;
}

// zone dir (+0xD64) = normalize(v) (one Newton step on frsqrte: y * 0.5 * (3 - y*y*l2)); zero vector if |v| == 0.
// Register binding follows declaration order of the asm register variables (t first -> f0, then f3/f4/f5).
void K3D::GZone_DirNormalize(unsigned long bank, unsigned long zone, MTH_tt_Vector3* v) {
    char* p = (char*)this + bank * 0xc80;
    p += zone * 0x64;
    register MTH_tt_Vector3* d = (MTH_tt_Vector3*)(p + 0xd64);
    register MTH_tt_Vector3* _v = v;
    register float t;
    register float c05;
    register float c3;
    register float l2;
    asm {
        psq_l f1, 0(_v), 0, 0
        ps_mul f1, f1, f1
        lfs f2, 8(_v)
        ps_madd f2, f2, f2, f1
        ps_sum0 l2, f2, f1, f1
    }
    if (0.0f != l2) {
        c05 = 0.5f;
        c3 = 3.0f;
        asm {
            frsqrte f1, l2
            fmuls f2, f1, f1
            fmuls f1, f1, c05
            fnmsubs f2, f2, l2, c3
            fmuls f1, f2, f1
            psq_l t, 0(_v), 0, 0
            ps_muls0 t, t, f1
            psq_st t, 0(d), 0, 0
            psq_l t, 8(_v), 1, 0
            ps_muls0 t, t, f1
            psq_st t, 8(d), 1, 0
        }
    } else {
        fn_8001594C(d);
    }
}

void K3D::GZone_SetVec1(unsigned long bank, unsigned long zone, MTH_tt_TrMatrix* m, MTH_tt_Vector3* v) {
    char* p = (char*)this + bank * 0xc80;
    p += zone * 0x64;
    MTH_tt_Vector3* d = (MTH_tt_Vector3*)(p + 0xd7c);
    MTH_TrMatrixVec3Transform(d, m, v);
    MTH_Vec3AddEqual(d, (const MTH_tt_Vector3*)((char*)m + 0x80));
}

void K3D::GZone_SetVec2(unsigned long bank, unsigned long zone, MTH_tt_TrMatrix* m, MTH_tt_Vector3* v) {
    char* p = (char*)this + bank * 0xc80;
    p += zone * 0x64;
    MTH_tt_Vector3* d = (MTH_tt_Vector3*)(p + 0xd88);
    MTH_TrMatrixVec3Transform(d, m, v);
    MTH_Vec3AddEqual(d, (const MTH_tt_Vector3*)((char*)m + 0x80));
}

void K3D::GZone_SetVec3(unsigned long bank, unsigned long zone, MTH_tt_TrMatrix* m, MTH_tt_Vector3* v) {
    char* p = (char*)this + bank * 0xc80;
    p += zone * 0x64;
    MTH_tt_Vector3* d = (MTH_tt_Vector3*)(p + 0xd94);
    MTH_TrMatrixVec3Transform(d, m, v);
    MTH_Vec3AddEqual(d, (const MTH_tt_Vector3*)((char*)m + 0x80));
}

extern "C" long fn_800B52E4() {
    return 0x10;
}

// ---- resource load callback ----

GZ* GZ::p_Callback_LoadGZ(LOA_tt_Ref* ref) {
    long cur;
    long h;
    cur = fn_8003101C(lbl_8054DD80, ref, &h, 0, 0, -1);
    if (cur == 0) return 0;
    GZ* node = spo_GetNewGZInstance(ref->f8, 0);
    cur = fn_801216E8(node, cur, ref->f4);
    if (cur == 0) {
        if (node != 0) GZ_VCall0(node, 1);
        return 0;
    }
    node->kind = fn_8002CCDC(&cur, 2, 0, 0);
    node->rad0 = fn_8002CE54(&cur, 2, 0);
    node->rad1 = fn_8002CE54(&cur, 2, 0);
    node->f2C = fn_8002CCDC(&cur, 2, 0, 0);
    if (node->h08 > 1) {
        fn_8002CE84(&node->v34, &cur, 2, 0);
        fn_8002CE84(&node->v40, &cur, 2, 0);
        fn_8002CE84(&node->v4C, &cur, 2, 0);
        fn_8002CE84(&node->v58, &cur, 2, 0);
    }
    if (node->h08 > 2) {
        node->bank = fn_8002CCDC(&cur, 2, 0, 0);
    }
    if (node->h08 > 4) {
        fn_8002CE84(&node->pos, &cur, 2, 0);
    }
    if (node->h08 > 3) {
        node->flags = fn_8002CCDC(&cur, 2, 0, 0);
        node->f68 = fn_8002CCDC(&cur, 2, 0, 0);
        node->f84 = fn_8002CE54(&cur, 2, 0);
        node->f70 = fn_8002CE54(&cur, 2, 0);
        node->f74 = fn_8002CE54(&cur, 2, 0);
        node->f78 = fn_8002CE54(&cur, 2, 0);
        node->f7C = fn_8002CE54(&cur, 2, 0);
    }
    if (node->h08 == 6) {
        fn_8002CE54(&cur, 2, 0);
        fn_8002CE54(&cur, 2, 0);
        fn_8002CCDC(&cur, 2, 0, 0);
    }
    fn_801217E8(node, ref->f4);
    return node;
}
