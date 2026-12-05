// Effects (EFF), packet D0103: constructor/destructor, instance factory, SetGfxType, duplication,
// and the Lightning effect (fractal sampling, pattern allocation, load).
#include "LyN/lyn.h"

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" float fn_8002CE54(void* cursor, long kind, long flags);
extern "C" void fn_8002CE84(MTH_tt_Vector3* dst, void* cursor, long kind, long flags);
extern "C" float f32_RandInter__Fff(float lo, float hi);
extern char lbl_804A807C[0x480];
extern float lbl_8054DBB8;

class K3D_GraphicInstance;
class K3D_Scene {
public:
    void RegisterInstanceVisibility(K3D_GraphicInstance* inst, const unsigned short* ids, unsigned short count);
};
struct K3D_Engine_ { char pad[0x10]; K3D_Scene* scene; };
extern K3D_Engine_* lbl_8054E090;

class K3D_EFFects {
public:
    K3D_EFFects();
    ~K3D_EFFects();
    void InitVisualInstance();
    void ReleaseContent();
    void Duplicate(K3D_EFFects* dst);
    char pad[0x4c];                       // 0x00..0x4B
};

struct EFF_LightImpl {                    // EFF+0x234 for type 3 (Lightning), 0x44 bytes
    float time;                           // 0x00 (advanced by lbl_8054DBB8 in Apply)
    unsigned long count;                  // 0x04
    void* items;                          // 0x08 (12-byte points)
    unsigned long cap;                    // 0x0C
    unsigned long u10;                    // 0x10 (-1 after FirstInit)
    unsigned long u14;                    // 0x14
    float f18;                            // 0x18 (amplitude, 2.0 after FirstInit)
    float f1c;                            // 0x1C (0.1 after FirstInit)
    MTH_tt_Vector3 v20;                   // 0x20
    MTH_tt_Vector3 v2c;                   // 0x2C
    MTH_tt_Vector3 v38;                   // 0x38
};

typedef MTH_tt_Vector3 LightPt;

// Base MDF (modifier) constructor is still unnamed (fn_80120F20): model it as an empty base whose
// inline constructor calls it, so it runs before EFF's vtable store.
struct MDF_Base { MDF_Base() { fn_80120F20(this); } };

class EFF : public MDF_Base {
public:
    EFF();
    virtual ~EFF();
    void* operator new(unsigned long size) { return fn_8001CBD8(lbl_804A807C, size); }
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();  virtual void vf5();
    virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();  virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void* vf25(void* a, void* b);

    EFF* spo_GetNewEFFInstance(OBJ* obj, MDF* mdf);
    EFF* po_GetNewInstance(OBJ* a, MDF* b);
    void Destroy(unsigned long a, unsigned long b);
    EFF* po_Duplicate(OBJ* o, unsigned long flags, MDF* m);
    void* po_GetMaterial(unsigned long n);
    void SetInfoToK3D();

    void Line_Destroy();
    void Line_FirstInit();
    void Lasso_Destroy();
    void Lasso_FirstInit();
    void Lasso_Duplicate(EFF* src);
    void Flare_Destroy();
    void Flare_FirstInit();

    void Lightning_Apply();
    void Lightning_Destroy();
    void Lightning_FirstInit();
    void Lightning_Duplicate(EFF* src);
    void Lightning_Prepare_K3DRender();
    void Lightning_SampleZero();
    void Lightning_SampleFractal();
    void Lightning_AllocPattern();
    unsigned long* Lightning_Load(unsigned long* p);

    char pad04[6];                        // 0x04..0x09
    unsigned short u0a;                   // 0x0A (0x12 after the constructor)
    char pad0c[0xc];                      // 0x0C..0x17
    void* desc;                           // 0x18 (owner, set by spo_GetNewEFFInstance)
    char pad1c[4];                        // 0x1C..0x1F
    K3D_EFFects sub20;                    // 0x20..0x6B (K3D effects instance)
    char pad6c[0xc0];                     // 0x6C..0x12B
    void* p12c;                           // 0x12C (material / table)
    char pad130[0xf8];                    // 0x130..0x227
    unsigned short type228;               // 0x228 (effect type: 2 Line, 3 Lightning, 4 Flare, 6 Lasso)
    unsigned short idx22a;                // 0x22A
    unsigned short f22c;                  // 0x22C (bit 0 selects the vector init path)
    char pad22e[6];                       // 0x22E..0x233
    void* impl234;                        // 0x234 (per-type implementation block)
};

EFF::EFF() {
    u0a = 0x12;
    type228 = 0;
    idx22a = 0;
    f22c = 0;
    impl234 = 0;
}

EFF::~EFF() {
}

EFF* EFF::spo_GetNewEFFInstance(OBJ* obj, MDF* mdf) {
    EFF* inst;
    if (obj != 0) {
        inst = (EFF*)obj;
    } else {
        inst = new EFF;
    }
    inst->desc = (void*)this;
    inst->sub20.InitVisualInstance();
    return inst;
}

EFF* EFF::po_GetNewInstance(OBJ* a, MDF* b) {
    return ((EFF*)a)->spo_GetNewEFFInstance((OBJ*)b, b);
}

void EFF::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) {
        return;
    }
    lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)((char*)this + 0x6c), 0, 0);
    fn_80120F5C(this, a, b);
    switch (type228) {
    case 2:
        Line_Destroy();
        break;
    case 3:
        Lightning_Destroy();
        break;
    case 6:
        Lasso_Destroy();
        break;
    case 4:
        Flare_Destroy();
        break;
    }
    sub20.ReleaseContent();
    if (a != 0) {
        delete this;
    }
}

extern "C" void fn_800ACA24(EFF* self, unsigned short v);

EFF* EFF::po_Duplicate(OBJ* o, unsigned long flags, MDF* m) {
    EFF* dst = (EFF*)vf25(o, m);
    fn_8012107C(this, o, dst, flags);
    fn_800ACA24(dst, type228);
    dst->idx22a = idx22a;
    dst->f22c = f22c;
    switch (type228) {
    case 2:
        memcpy(dst->impl234, impl234, 0x2c);
        break;
    case 3:
        memcpy(dst->impl234, impl234, 0x44);
        dst->Lightning_Duplicate(this);
        break;
    case 6:
        memcpy(dst->impl234, impl234, 0x64);
        dst->Lasso_Duplicate(this);
        break;
    case 4:
        memcpy(dst->impl234, impl234, 0x40);
        break;
    }
    sub20.Duplicate(&dst->sub20);
    return dst;
}

void* EFF::po_GetMaterial(unsigned long n) {
    if (n != 0) {
        return 0;
    }
    return p12c;
}

extern "C" void fn_800ACA24(EFF* self, unsigned short v) {
    switch (self->type228) {
    case 2:
        if (self->impl234 != 0) self->Line_Destroy();
        break;
    case 3:
        if (self->impl234 != 0) self->Lightning_Destroy();
        break;
    case 6:
        if (self->impl234 != 0) self->Lasso_Destroy();
        break;
    case 4:
        if (self->impl234 != 0) self->Flare_Destroy();
        break;
    }
    self->type228 = v;
    switch (v) {
    case 2: {
        void* impl = fn_8001CBD8(lbl_804A807C, 0x2c);
        self->impl234 = impl;
        memset(impl, 0, 0x2c);
        self->Line_FirstInit();
        break;
    }
    case 3: {
        void* impl = fn_8001CBD8(lbl_804A807C, 0x44);
        self->impl234 = impl;
        memset(impl, 0, 0x44);
        self->Lightning_FirstInit();
        break;
    }
    case 6: {
        void* impl = fn_8001CBD8(lbl_804A807C, 0x64);
        self->impl234 = impl;
        memset(impl, 0, 0x64);
        self->Lasso_FirstInit();
        break;
    }
    case 4: {
        void* impl = fn_8001CBD8(lbl_804A807C, 0x40);
        self->impl234 = impl;
        memset(impl, 0, 0x40);
        self->Flare_FirstInit();
        break;
    }
    }
    self->SetInfoToK3D();
}

extern "C" void fn_800ACCB8(EFF* self) {
    self->sub20.InitVisualInstance();
}

extern "C" unsigned long fn_800ACCD8(EFF* self) {
    return 0xb0;
}

void EFF::Lightning_Apply() {
    ((EFF_LightImpl*)impl234)->time = ((EFF_LightImpl*)impl234)->time + lbl_8054DBB8;
    if (((EFF_LightImpl*)impl234)->count == 0) {
        return;
    }
    Lightning_SampleFractal();
}

// NONMATCHING: 99.6% logic verified; only segs and the M*12 temp swap r27/r28
void EFF::Lightning_SampleFractal() {
    long segs;
    long L;
    long j;
    long M;
    long step;
    long levels;
    float s;
    float bx;
    float by;
    float bz;
    float xm;
    float ym;
    float a;
    float ax;
    float ay;
    float az;
    EFF_LightImpl* imp = (EFF_LightImpl*)impl234;
    if (imp->count == 0) {
        return;
    }
    if (imp->count != imp->cap) {
        Lightning_AllocPattern();
    }
    // Midpoint displacement: level L refines 2^L segments; each midpoint is the average of its
    // neighbours plus a random offset (x: +-2pi/segs, y: 0..f18/segs), blended with its old value.
    levels = 0;
    for (long c = ((EFF_LightImpl*)impl234)->cap; c != 0; c >>= 1) {
        levels++;
    }
    for (L = 0; L < levels; L++) {
        step = 1 << (levels - 1 - L);
        segs = 1 << L;
        ax = 0.0f;
        ay = ax;
        az = ax;
        s = 1.0f / (float)step;
        a = 1.0f - s;
        M = -1;
        for (j = 0; j < segs; j++) {
            M += step;
            if ((long)((EFF_LightImpl*)impl234)->cap == M + step) {
                bx = 0.0f;
                by = bx;
                bz = 1.0f;
            } else {
                bx = ((LightPt*)((EFF_LightImpl*)impl234)->items)[M + step].x;
                by = ((LightPt*)((EFF_LightImpl*)impl234)->items)[M + step].y;
                bz = ((LightPt*)((EFF_LightImpl*)impl234)->items)[M + step].z;
            }
            xm = (ax + bx) / 2.0f;
            ym = (ay + by) / 2.0f;
            ((LightPt*)((EFF_LightImpl*)impl234)->items)[M].z = (az + bz) / 2.0f;
            xm += f32_RandInter__Fff(-6.2831855f * (1.0f / (float)segs), 6.2831855f * (1.0f / (float)segs));
            ym += f32_RandInter__Fff(0.0f, ((EFF_LightImpl*)impl234)->f18 * (1.0f / (float)segs));
            ((LightPt*)((EFF_LightImpl*)impl234)->items)[M].x = a * ((LightPt*)((EFF_LightImpl*)impl234)->items)[M].x + s * xm;
            ((LightPt*)((EFF_LightImpl*)impl234)->items)[M].y = a * ((LightPt*)((EFF_LightImpl*)impl234)->items)[M].y + s * ym;
            ax = bx;
            ay = by;
            az = bz;
            M += step;
        }
    }
}

#define LIMP ((EFF_LightImpl*)impl234)
// Same paired-single copy as MTH_M_VecCopy, with a compiler-allocated register instead of a named f0.
#define EFF_M_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
#define LPTS ((LightPt*)LIMP->items)

void EFF::Lightning_SampleZero() {
    EFF_LightImpl* imp = LIMP;
    if (imp->count == 0) {
        return;
    }
    if (imp->count != imp->cap) {
        Lightning_AllocPattern();
    }
    for (unsigned long i = 0; i < LIMP->cap; i++) {
        LPTS[i].x = 0.0f;
        LPTS[i].y = 0.0f;
        LPTS[i].z = (float)(i + 1) / (float)(LIMP->cap + 1);
    }
}

// NONMATCHING: 98.6% logic verified; this/size swap r30/r31 and volatile register numbering differ
void EFF::Lightning_AllocPattern() {
    EFF_LightImpl* imp = LIMP;
    unsigned long c = imp->cap;
    if (c == 0) {
        imp->count = 0;
        fn_800403C4(lbl_804A807C, LIMP->items);
        LIMP->items = 0;
        return;
    }
    // Round the point count to the nearest 2^n - 1 (a full binary subdivision).
    unsigned long n = 0;
    while (c != 0) {
        c >>= 1;
        n++;
    }
    unsigned long hi = (1 << n) - 1;
    unsigned long lo = (1 << (n - 1)) - 1;
    if (hi - LIMP->cap > LIMP->cap - lo) {
        LIMP->cap = lo;
    } else {
        LIMP->cap = hi;
    }
    unsigned long size = LIMP->cap * 12;
    if (LIMP->count != 0) {
        if (LIMP->cap < LIMP->count) {
            // Fewer points: keep every ratio-th point, then shrink the buffer.
            unsigned long ratio = (LIMP->count + 1) / (LIMP->cap + 1);
            unsigned long src = ratio - 1;
            for (unsigned long i = 0; i < LIMP->cap; i++) {
                MTH_M_VecCopy(&LPTS[i], &LPTS[src]);
                src += ratio;
            }
            LIMP->items = fn_800404E8(lbl_804A807C, LIMP->items, size);
        } else {
            // More points: grow the buffer, clear it and spread the old points out.
            LIMP->items = fn_800404E8(lbl_804A807C, LIMP->items, size);
            memset(LIMP->items, 0, size);
            unsigned long ratio = (LIMP->cap + 1) / (LIMP->count + 1);
            unsigned long dst = ratio - 1;
            for (unsigned long i = 0; i < LIMP->count; i++) {
                MTH_M_VecCopy(&LPTS[dst], &LPTS[i]);
                dst += ratio;
            }
        }
        LIMP->count = LIMP->cap;
    } else {
        unsigned long* t = fn_802CC540(0);
        unsigned long idx;
        if (t != 0) {
            idx = t[*(unsigned long*)(lbl_804A807C + 0x388)];
        } else {
            idx = 0;
        }
        LIMP->items = fn_800400DC(lbl_804A807C, size, *(void**)(lbl_804A807C + 0x3c + idx * 0x2c));
        LIMP->count = LIMP->cap;
        Lightning_SampleZero();
    }
}

void EFF::Lightning_Destroy() {
    EFF_LightImpl* imp = (EFF_LightImpl*)impl234;
    if (imp->count != 0) {
        imp->count = 0;
        fn_800403C4(lbl_804A807C, ((EFF_LightImpl*)impl234)->items);
        ((EFF_LightImpl*)impl234)->items = 0;
    }
    fn_800403C4(lbl_804A807C, impl234);
    impl234 = 0;
}

void EFF::Lightning_FirstInit() {
    if (f22c & 1) {
        fn_80017540(&LIMP->v20, 0.0f, 0.0f, 0.0f);
        fn_80017540(&LIMP->v2c, 5.0f, 0.0f, 0.0f);
    } else {
        // Start at the owner's position, end 5 units along its X axis (matrix row at +0x40).
        register float s;
        char* d = fn_8006D108(desc, 1, 1);
        EFF_M_VecCopyR(&LIMP->v20, (MTH_tt_Vector3*)(d + 0x80));
        d = fn_8006D108(desc, 1, 1);
        EFF_M_VecCopyR(&LIMP->v2c, (MTH_tt_Vector3*)(d + 0x80));
        s = 5.0f;
        d = fn_8006D108(desc, 1, 1);
        {
            register MTH_tt_Vector3* src = (MTH_tt_Vector3*)(d + 0x40);
            register MTH_tt_Vector3* dst = &LIMP->v2c;
            register float sz, dz, sxy, dxy;
            asm {
                psq_l sxy, 0(src), 0, 0
                psq_l dxy, 0(dst), 0, 0
                lfs dz, 8(dst)
                lfs sz, 8(src)
                ps_madds0 dxy, sxy, s, dxy
                psq_st dxy, 0(dst), 0, 0
                fmadds dz, sz, s, dz
                stfs dz, 8(dst)
            }
        }
    }
    fn_80017540(&LIMP->v38, 0.0f, 0.0f, 1.0f);
    LIMP->f1c = 0.1f;
    LIMP->f18 = 2.0f;
    LIMP->cap = 0xf;
    LIMP->count = 0;
    LIMP->u10 = (unsigned long)-1;
    LIMP->time = 0.0f;
    LIMP->items = 0;
}

void EFF::Lightning_Duplicate(EFF* src) {
    ((EFF_LightImpl*)impl234)->count = 0;
    ((EFF_LightImpl*)impl234)->items = 0;
}

void EFF::Lightning_Prepare_K3DRender() {
    EFF_LightImpl* imp = (EFF_LightImpl*)impl234;
    if (imp->count == imp->cap) {
        return;
    }
    Lightning_AllocPattern();
}

extern "C" void fn_800AD4D8(EFF* self) {
    self->Lightning_SampleZero();
}

unsigned long* EFF::Lightning_Load(unsigned long* p) {
    void* cur = p;
    ((EFF_LightImpl*)impl234)->cap = fn_8002CCDC(&cur, 2, 0, 0);
    ((EFF_LightImpl*)impl234)->u10 = fn_8002CCDC(&cur, 2, 0, 0);
    ((EFF_LightImpl*)impl234)->u14 = fn_8002CCDC(&cur, 2, 0, 0);
    ((EFF_LightImpl*)impl234)->f18 = fn_8002CE54(&cur, 2, 0);
    ((EFF_LightImpl*)impl234)->f1c = fn_8002CE54(&cur, 2, 0);
    fn_8002CE84(&((EFF_LightImpl*)impl234)->v20, &cur, 2, 0);
    fn_8002CE84(&((EFF_LightImpl*)impl234)->v2c, &cur, 2, 0);
    fn_8002CE84(&((EFF_LightImpl*)impl234)->v38, &cur, 2, 0);
    return (unsigned long*)cur;
}
